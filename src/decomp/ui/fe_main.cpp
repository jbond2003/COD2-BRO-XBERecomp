// ui / fe_main: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include <utility>
#include "decomp/regs.h"
#include <cstdio>
#include <cmath>

// ---- from core_small.cpp ----
// Small core helpers: the compiler's array constructor and destructor loops, scalar deleting destructors of a few
// classes, flag setters, the forwarding of a call through an object's vtable, a pointer table walk, a string copy
// and a sort comparison.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx and the SSE registers as the game leaves
// them, pushes land where the game's do, and calls are made at the game's stack depth with its return addresses.
namespace decomp {
namespace {

uint32_t Raw(uint32_t fn, std::initializer_list<uint32_t> args, uint32_t ret) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, ret);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

uint32_t R32_core_small(uint32_t a) { return kernel::R32(a); }
void W32_core_small(uint32_t a, uint32_t v) { kernel::W32(a, v); }
uint8_t R8_core_small(uint32_t a) { return kernel::G<uint8_t>(a); }
void W8_core_small(uint32_t a, uint8_t v) { kernel::G<uint8_t>(a) = v; }
void SetLow8_core_small(uint32_t& r, uint8_t v) { r = (r & 0xFFFFFF00u) | v; }

constexpr uint32_t kPoolFree = 0x00044910;  // a block given back to its pool (ecx the pool; the block, popped)

// a scalar deleting destructor's end: the object (esi) freed into the pool when bit 0 of the flags (the argument) is
// set; returns the object
void DeleteIfFlag(X86Context& c, uint32_t esp0, uint32_t pool, uint32_t ret) {
    if ((R8_core_small(esp0 + 4) & 1) != 0) {
        c.ecx = R32_core_small(pool);
        Raw(kPoolFree, {c.esi}, ret);
    }
    c.eax = c.esi;
}
}  // namespace

// UIElement_SetFlag4 (ecx the element; on, popped): bit 2 of +0x10 set or cleared
void UIElement_SetFlag4(X86Context& c) {
    const bool on = R8_core_small(c.esp + 4) != 0;
    uint8_t v = R8_core_small(c.ecx + 0x10);
    v = on ? uint8_t(v | 4) : uint8_t(v & 0xFB);
    SetLow8_core_small(c.eax, v);
    W8_core_small(c.ecx + 0x10, v);
    c.esp += 8;
}

// Flags_Set (ecx the object; bits, on; popped): the bits of +0x5c set or cleared
void Flags_Set(X86Context& c) {
    const uint8_t bits = R8_core_small(c.esp + 4);
    if (R8_core_small(c.esp + 8) != 0) {
        const uint8_t v = R8_core_small(c.ecx + 0x5C) | bits;
        SetLow8_core_small(c.edx, v);
        SetLow8_core_small(c.eax, bits);
        W8_core_small(c.ecx + 0x5C, v);
    } else {
        SetLow8_core_small(c.edx, uint8_t(~bits));
        const uint8_t v = R8_core_small(c.ecx + 0x5C) & uint8_t(~bits);
        SetLow8_core_small(c.eax, v);
        W8_core_small(c.ecx + 0x5C, v);
    }
    c.esp += 0xC;
}

// UIElement_ForwardRect (ecx the element; a, b; popped): its vtable's +0x48 with its position (+0x14, +0x18) and a, b
void UIElement_ForwardRect(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32_core_small(c.ecx);
    const uint32_t a = R32_core_small(esp0 + 4), b = R32_core_small(esp0 + 8);
    c.edx = R32_core_small(c.ecx + 0x14);
    Raw(R32_core_small(c.eax + 0x48), {c.edx, R32_core_small(c.ecx + 0x18), a, b}, 0x00011937);
    c.esp = esp0 + 0xC;
}

// UIElement_ForwardOffset (ecx the element; x, y; popped): its vtable's +0xb8 with x and y less its position
void UIElement_ForwardOffset(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.xmm[0].u[0] = R32_core_small(esp0 + 8);
    c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
    c.xmm[0].f[0] = c.xmm[0].f[0] - kernel::G<float>(c.ecx + 0x18);
    c.eax = R32_core_small(c.ecx);
    const uint32_t y = c.xmm[0].u[0];
    c.xmm[0].u[0] = R32_core_small(esp0 + 4);
    c.xmm[0].f[0] = c.xmm[0].f[0] - kernel::G<float>(c.ecx + 0x14);
    Raw(R32_core_small(c.eax + 0xB8), {c.xmm[0].u[0], y}, 0x000119FC);
    c.esp = esp0 + 0xC;
}

// UIElement_DeletingDtor (ecx the element; flags, popped): destroyed (0x316ec0) and, with bit 0, freed (0x428d0)
void UIElement_DeletingDtor(X86Context& c) {
    const uint32_t esp0 = c.esp, edi0 = c.edi;
    W32_core_small(esp0 - 4, c.edi);
    c.esp = esp0 - 4;
    c.edi = c.ecx;
    Raw(0x00316EC0, {}, 0x00011B68);
    if ((R8_core_small(esp0 + 4) & 1) != 0) Raw(0x000428D0, {c.edi}, 0x00011B75);
    c.eax = c.edi;
    c.edi = edi0;
    c.esp = esp0 + 8;
}

// ScrWaitBase_DeletingDtor (ecx the object; flags, popped): its vtable back to the base's (0x8317e4) and, with bit 0,
// freed into the pool at 0x95f494
void ScrWaitBase_DeletingDtor(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi;
    W32_core_small(esp0 - 4, c.esi);
    c.esp = esp0 - 4;
    c.esi = c.ecx;
    W32_core_small(c.esi, 0x008317E4);
    DeleteIfFlag(c, esp0, 0x0095F494, 0x00013D7C);
    c.esi = esi0;
    c.esp = esp0 + 8;
}

// ScrNotify_DeletingDtor (ecx the object; flags, popped): destroyed (0x2fc230) and, with bit 0, freed into the pool at
// 0x95f494
void ScrNotify_DeletingDtor(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi;
    W32_core_small(esp0 - 4, c.esi);
    c.esp = esp0 - 4;
    c.esi = c.ecx;
    Raw(0x002FC230, {}, 0x000142C8);
    DeleteIfFlag(c, esp0, 0x0095F494, 0x000142DB);
    c.esi = esi0;
    c.esp = esp0 + 8;
}

// ScrStringHolder_DeletingDtor (ecx the object; flags, popped): its string (+0x0c) released (0x11d640), its vtable
// back to the base's (0x7f48c4) and, with bit 0, freed into the pool at 0x95f574
void ScrStringHolder_DeletingDtor(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi;
    W32_core_small(esp0 - 4, c.esi);
    c.esp = esp0 - 4;
    c.esi = c.ecx;
    c.ecx = c.esi + 0x0C;
    Raw(0x0011D640, {}, 0x00014C5B);
    W32_core_small(c.esi, 0x007F48C4);
    DeleteIfFlag(c, esp0, 0x0095F574, 0x00014C74);
    c.esi = esi0;
    c.esp = esp0 + 8;
}

// Loader_Load (ecx the loader; name, popped): the loader's source (+4) loads the name (its vtable +8); when there is
// no source or it fails, the name goes to 0x28e610 with the zone list 0x95f630 (the name argument's low byte cleared
// first, as the game does)
void Loader_Load(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx;
    c.eax = R32_core_small(c.ecx + 4);
    W32_core_small(esp0 - 4, c.ebx);
    c.esp = esp0 - 4;
    c.ebx = R32_core_small(esp0 + 4);
    bool done = false;
    if (c.eax != 0) {
        c.ecx = c.eax;
        c.eax = R32_core_small(c.ecx);
        Raw(R32_core_small(c.eax + 8), {c.ebx}, 0x00025D04);
        done = c.eax != 0;
    }
    if (!done) {
        c.edx = R32_core_small(0x0095F630);
        W8_core_small(esp0 + 4, 0);
        c.ecx = R32_core_small(esp0 + 4);
        Raw(0x0028E610, {c.edx, c.ecx}, 0x00025D1E);
    }
    c.ebx = ebx0;
    c.esp = esp0 + 8;
}

// AnimRef_Clear (ecx the reference): emptied, its two handles (+0, +2) and +0x18 set to -1
void AnimRef_Clear(X86Context& c) {
    c.eax = 0;
    c.edx = 0xFFFFFFFFu;
    const uint32_t r = c.ecx;
    W32_core_small(r + 0x0C, 0);
    W32_core_small(r + 0x10, 0);
    kernel::G<uint16_t>(r + 0x16) = 0;
    kernel::G<uint16_t>(r) = 0xFFFF;
    kernel::G<uint16_t>(r + 2) = 0xFFFF;
    W32_core_small(r + 4, 0);
    W32_core_small(r + 8, 0);
    W32_core_small(r + 0x18, 0xFFFFFFFFu);
}

// String_OrEmpty (out, text): out gets the text, or the shared empty string 0x95f4dd when it is ""
void String_OrEmpty(X86Context& c) {
    c.eax = R32_core_small(c.esp + 8);
    if (R8_core_small(c.eax) == 0) {
        c.eax = R32_core_small(c.esp + 4);
        W32_core_small(c.eax, 0x0095F4DD);
    } else {
        c.ecx = R32_core_small(c.esp + 4);
        W32_core_small(c.ecx, c.eax);
    }
}
}  // namespace
DECOMP_FUNC(00011340) {
    decomp::UIElement_SetFlag4(ctx);
}
DECOMP_FUNC(000116B0) {
    decomp::Flags_Set(ctx);
}
DECOMP_FUNC(00011920) {
    decomp::UIElement_ForwardRect(ctx);
}
DECOMP_FUNC(000119D0) {
    decomp::UIElement_ForwardOffset(ctx);
}
DECOMP_FUNC(00011B60) {
    decomp::UIElement_DeletingDtor(ctx);
}
DECOMP_FUNC(00013D60) {
    decomp::ScrWaitBase_DeletingDtor(ctx);
}
DECOMP_FUNC(000142C0) {
    decomp::ScrNotify_DeletingDtor(ctx);
}
DECOMP_FUNC(00014C50) {
    decomp::ScrStringHolder_DeletingDtor(ctx);
}
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// Iter_Nop (a, b, c; popped): reads its arguments' targets and does nothing else (what is left of an inlined
// iterator check)
static void Iter_Nop(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 00022BC0 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 00022BC4 push esi
    c.esi = R32(c.eax);  // 00022BC5 mov esi, [eax]
    Push(c, c.edi);  // 00022BC7 push edi
    c.ecx = 0u;  // 00022BC8 xor ecx, ecx
    c.ecx = R32(c.esp + 0x10u);  // 00022BCA mov ecx, [esp+0x10]
    c.edi = R32(c.ecx);  // 00022BCE mov edi, [ecx]
    c.edi = Pop(c);  // 00022BD0 pop edi
    c.esi = Pop(c);  // 00022BD1 pop esi
    return Ret(c, 0xC);  // 00022BD2 ret 0x0C
}
}  // namespace decomp::exact
DECOMP_FUNC(00022BC0) { decomp::exact::Iter_Nop(ctx); }
DECOMP_FUNC(00025CF0) {
    decomp::Loader_Load(ctx);
}
DECOMP_FUNC(00029650) {
    decomp::AnimRef_Clear(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002B5E80) {
    decomp::String_OrEmpty(ctx);
    decomp::ReturnCdecl(ctx);
}

// ---- from fe.cpp ----
// The front end's small helpers, decompiled: play times split and formatted for the save screens, a button token
// matched in a text, a mesh list scaled for the screen's aspect, a panel's two triangles joined into a quad, the
// chapter table's start values, a quad placed and scaled about its center and a picture's bounds.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kVa = 0x002A93D0;         // va(format, ...): a formatted string in a rotating buffer
constexpr uint32_t kPlayTimeFormat = 0x0082ADB4;  // "%s%d:%s%d:%s%d"
constexpr uint32_t kEmpty = 0x0082DFEB;     // ""
constexpr uint32_t kZero = 0x0082E098;      // "0"

// a call that leaves eax, ecx and edx as the callee leaves them (the caller reads them on)
uint32_t CallLeave(uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}

// FE_FormatPlayTime: a save's play time as "h:mm:ss" (va): the hours are its days (+0x34) times 24 plus its hours
// (+0x30), at most 999 (the days and hours then set to 41 and 15); minutes (+0x2c) and seconds (+0x28) below 10 get
// a leading "0" (the hours too). eax the string, ecx and edx as va leaves them
uint32_t FE_FormatPlayTime(uint32_t time) {
    int32_t hours = Wrap(at<uint32_t>(time, 0x30) + at<uint32_t>(time, 0x34) * 24u);
    if (hours > 999) {
        hours = 999;
        at<uint32_t>(time, 0x34) = 0x29;
        at<uint32_t>(time, 0x30) = 0x0F;
    }
    const int32_t seconds = at<int32_t>(time, 0x28);
    const int32_t minutes = at<int32_t>(time, 0x2C);
    return CallLeave(kVa, {kPlayTimeFormat, hours > 9 ? kEmpty : kZero, uint32_t(hours), minutes > 9 ? kEmpty : kZero,
                           uint32_t(minutes), seconds > 9 ? kEmpty : kZero, uint32_t(seconds)});
}

// FE_SplitPlayTime: seconds of play (at most 359999) split into days, hours, minutes and seconds written through
// the four pointers. eax the seconds' pointer, ecx the seconds, edx the minutes' pointer
void FE_SplitPlayTime(int32_t total, uint32_t seconds_out, uint32_t minutes_out, uint32_t hours_out,
                      uint32_t days_out) {
    if (total > 0x57E3F) total = 0x57E3F;
    const int32_t in_day = total % 86400;
    kernel::W32(days_out, uint32_t(total / 86400));
    const int32_t in_hour = in_day % 3600;
    kernel::W32(hours_out, uint32_t(in_day / 3600));
    const int32_t seconds = in_hour % 60;
    kernel::W32(minutes_out, uint32_t(in_hour / 60));
    kernel::W32(seconds_out, uint32_t(seconds));
    t_ctx->eax = seconds_out;
    t_ctx->ecx = uint32_t(seconds);
    t_ctx->edx = minutes_out;
}

// UIQuad_PlaceScaled: a quad's four source corners (x, y at +0, +0xc, +0x18, +0x24 and +4, +0x10, +0x1c, +0x28)
// placed at (x, y) scaled by (sx, sy) about their center (the middle of their bounds, starting from 1000 and -1000):
// the corners at +0x40, +0x54, +0x68, +0x7c (x) and +0x44, +0x58, +0x6c, +0x80 (y). xmm0 to xmm7 as the game leaves
// them
void UIQuad_PlaceScaled(uint32_t quad, float x, float y, float sx, float sy) {
    X86Context& c = *t_ctx;
    float min_x = g(0x0083EB9C), min_y = min_x;
    float max_x = g(0x0083EC74), max_y = max_x;
    for (uint32_t o : {0x0u, 0xCu, 0x18u, 0x24u}) {
        const float vx = at<float>(quad, o), vy = at<float>(quad, o + 4);
        if (min_x > vx) min_x = vx;
        if (vx > max_x) max_x = vx;
        if (min_y > vy) min_y = vy;
        if (vy > max_y) max_y = vy;
    }
    const float half = g(0x0083EB24);
    float cx = max_x - min_x;
    float cy = max_y - min_y;
    cx = cx * half;
    cx = cx + min_x;
    cy = cy * half;
    cy = cy + min_y;
    float dx = 0.0f, dy = 0.0f, out_x = 0.0f, out_y = 0.0f, dy2 = 0.0f, out_y2 = 0.0f;
    for (uint32_t i = 0; i < 4; i++) {
        const uint32_t o = i * 0xC;
        dx = cx - at<float>(quad, o);
        dx = dx * sx;
        out_x = x - dx;
        at<float>(quad, 0x40 + i * 0x14) = out_x;
        dy2 = dy;
        out_y2 = out_y;
        dy = cy - at<float>(quad, o + 4);
        dy = dy * sy;
        out_y = y - dy;
        at<float>(quad, 0x44 + i * 0x14) = out_y;
    }
    const float regs[8] = {dx, dy, out_x, out_y, sx, sy, dy2, out_y2};
    for (int r = 0; r < 8; r++) {
        c.xmm[r] = {};
        c.xmm[r].f[0] = regs[r];
    }
}

// the smaller (or with max the larger) of two floats as the game's comiss picks it: the current one kept unless the
// other is strictly better (a NaN keeps the current one)
float Pick(float current, float other, bool max) {
    if (max) return other > current ? other : current;
    return current > other ? other : current;
}

// UIPicture_GetBounds (Min 0x32c200, Max 0x32c430): the picture's (eax: +0x20 its meshes, +0x28 their count) bounds
// corner in x and y over its meshes' four corners (+0x40/+0x44, +0x54/+0x58, +0x68/+0x6c, +0x7c/+0x80), z the
// global 0x922eb8, written to out. The game works through its frame; the result is the same. eax and ecx out, edx the
// y bits, xmm0 to xmm5 as the game leaves them
void UIPicture_GetBounds(uint32_t picture, uint32_t out, bool max) {
    X86Context& c = *t_ctx;
    const uint32_t meshes = at<uint32_t>(picture, 0x20);
    const float z = g(0x00922EB8);
    float x0 = 0, x1 = 0, x2 = 0, x3 = 0;
    auto corner = [&](uint32_t mesh, uint32_t o) {
        x0 = Pick(at<float>(mesh, 0x7C + o), at<float>(mesh, 0x68 + o), max);
        x1 = at<float>(mesh, 0x68 + o);
        x2 = Pick(at<float>(mesh, 0x54 + o), at<float>(mesh, 0x40 + o), max);
        x3 = at<float>(mesh, 0x40 + o);
        return Pick(x0, x2, max);
    };
    uint32_t mesh = at<uint32_t>(meshes, 0);
    float best_x = corner(mesh, 0);
    float best_y = corner(mesh, 4);
    float x4 = z;
    const uint32_t count = at<uint32_t>(picture, 0x28);
    if (count > 1) {
        for (uint32_t i = 1; i < count; i++) {
            mesh = at<uint32_t>(meshes, i * 4);
            const float mx = corner(mesh, 0);
            best_x = Pick(best_x, mx, max);
            const float my = corner(mesh, 4);
            best_y = Pick(best_y, my, max);
            x0 = my;
        }
        x4 = best_y;
        c.xmm[5] = {};
        c.xmm[5].f[0] = best_x;
    }
    at<float>(out, 0) = best_x;
    at<float>(out, 4) = best_y;
    at<float>(out, 8) = z;
    c.ecx = out;
    c.edx = Bits(best_y);
    const float regs[5] = {x0, x1, x2, x3, x4};
    for (int r = 0; r < 5; r++) {
        c.xmm[r] = {};
        c.xmm[r].f[0] = regs[r];
    }
}
}  // namespace
}  // namespace

// the time in eax; the two copies are the same code
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void FE_FormatPlayTime(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.eax + 0x34u);  // 0030CD70 mov ecx, [eax+0x34]
    c.edx = R32(c.eax + 0x30u);  // 0030CD73 mov edx, [eax+0x30]
    c.ecx = c.ecx + c.ecx * 2;  // 0030CD76 lea ecx, [ecx+ecx*2]
    c.edx = c.edx + c.ecx * 8;  // 0030CD79 lea edx, [edx+ecx*8]
    if (int32_t(c.edx) > int32_t(0x3E7u)) {  // 0030CD82 jle 0x0030CD97
        c.edx = 0x3E7u;  // 0030CD84 mov edx, 0x3E7
        W32(c.eax + 0x34u, 0x29u);  // 0030CD89 mov dword ptr [eax+0x34], 0x29
        W32(c.eax + 0x30u, 0xFu);  // 0030CD90 mov dword ptr [eax+0x30], 0x0F
    }
    Push(c, c.ebx);  // 0030CD97 push ebx
    Push(c, c.esi);  // 0030CD98 push esi
    c.esi = R32(c.eax + 0x28u);  // 0030CD99 mov esi, [eax+0x28]
    ua = c.esi; ub = 0x9u;
    Push(c, c.edi);  // 0030CD9F push edi
    c.ebx = 0x82DFEBu;  // 0030CDA0 mov ebx, 0x82DFEB
    if (int32_t(ua) <= int32_t(ub)) {  // 0030CDA5 jnle 0x0030CDAC
        c.ebx = 0x82E098u;  // 0030CDA7 mov ebx, 0x82E098
    }
    c.eax = R32(c.eax + 0x2Cu);  // 0030CDAC mov eax, [eax+0x2C]
    ua = c.eax; ub = 0x9u;
    c.edi = 0x82DFEBu;  // 0030CDB2 mov edi, 0x82DFEB
    if (int32_t(ua) <= int32_t(ub)) {  // 0030CDB7 jnle 0x0030CDBE
        c.edi = 0x82E098u;  // 0030CDB9 mov edi, 0x82E098
    }
    ua = c.edx; ub = 0x9u;
    c.ecx = 0x82DFEBu;  // 0030CDC1 mov ecx, 0x82DFEB
    if (int32_t(ua) <= int32_t(ub)) {  // 0030CDC6 jnle 0x0030CDCD
        c.ecx = 0x82E098u;  // 0030CDC8 mov ecx, 0x82E098
    }
    Push(c, c.esi);  // 0030CDCD push esi
    Push(c, c.ebx);  // 0030CDCE push ebx
    Push(c, c.eax);  // 0030CDCF push eax
    Push(c, c.edi);  // 0030CDD0 push edi
    Push(c, c.edx);  // 0030CDD1 push edx
    Push(c, c.ecx);  // 0030CDD2 push ecx
    Push(c, 0x82ADB4u);  // 0030CDD3 push 0x82ADB4
    CallAt(c, 0x002A93D0, 0x0030CDDD);  // 0030CDD8 call 0x002A93D0
    c.esp = c.esp + 0x1Cu;  // 0030CDDD add esp, 0x1C
    c.edi = Pop(c);  // 0030CDE0 pop edi
    c.esi = Pop(c);  // 0030CDE1 pop esi
    c.ebx = Pop(c);  // 0030CDE2 pop ebx
    return Ret(c);  // 0030CDE3 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0030CD70) { decomp::exact::FE_FormatPlayTime(ctx); }

DECOMP_FUNC(0030D0B0) {
    ctx.eax = decomp::FE_FormatPlayTime(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the seconds in eax, the four pointers on the stack (ret 0x10); the two copies are the same code
namespace decomp::exact {
static void FE_SplitPlayTime(X86Context& c) {
    Push(c, c.esi);  // 0030CDF0 push esi
    c.esi = c.eax;  // 0030CDF1 mov esi, eax
    if (int32_t(c.esi) > int32_t(0x57E3Fu)) {  // 0030CDF9 jle 0x0030CE00
        c.esi = 0x57E3Fu;  // 0030CDFB mov esi, 0x57E3F
    }
    c.eax = c.esi;  // 0030CE00 mov eax, esi
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0030CE02 cdq
    c.ecx = 0x15180u;  // 0030CE03 mov ecx, 0x15180
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x30CE08, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x30CE08, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x30CE08, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0030CE08 idiv ecx
    c.eax = 0xC22E4507u;  // 0030CE0A mov eax, 0xC22E4507
    c.ecx = c.edx;  // 0030CE0F mov ecx, edx
    c.esi = c.esi - c.ecx;  // 0030CE11 sub esi, ecx
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.esi); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0030CE13 imul esi
    c.edx = c.edx + c.esi;  // 0030CE15 add edx, esi
    c.edx = uint32_t(int32_t(c.edx) >> 16u);  // 0030CE17 sar edx, 0x10
    c.eax = c.edx;  // 0030CE1A mov eax, edx
    c.eax = c.eax >> 31u;  // 0030CE1C shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 0030CE1F add eax, edx
    c.edx = R32(c.esp + 0x14u);  // 0030CE21 mov edx, [esp+0x14]
    W32(c.edx, c.eax);  // 0030CE25 mov [edx], eax
    c.eax = c.ecx;  // 0030CE27 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0030CE29 cdq
    c.esi = 0xE10u;  // 0030CE2A mov esi, 0xE10
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x30CE2F, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x30CE2F, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x30CE2F, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0030CE2F idiv esi
    c.eax = 0x91A2B3C5u;  // 0030CE31 mov eax, 0x91A2B3C5
    c.esi = c.edx;  // 0030CE36 mov esi, edx
    c.ecx = c.ecx - c.esi;  // 0030CE38 sub ecx, esi
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0030CE3A imul ecx
    c.edx = c.edx + c.ecx;  // 0030CE3C add edx, ecx
    c.ecx = R32(c.esp + 0x10u);  // 0030CE3E mov ecx, [esp+0x10]
    c.edx = uint32_t(int32_t(c.edx) >> 11u);  // 0030CE42 sar edx, 0x0B
    c.eax = c.edx;  // 0030CE45 mov eax, edx
    c.eax = c.eax >> 31u;  // 0030CE47 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 0030CE4A add eax, edx
    W32(c.ecx, c.eax);  // 0030CE4C mov [ecx], eax
    c.eax = c.esi;  // 0030CE4E mov eax, esi
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0030CE50 cdq
    c.ecx = 0x3Cu;  // 0030CE51 mov ecx, 0x3C
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x30CE56, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x30CE56, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x30CE56, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0030CE56 idiv ecx
    c.eax = 0x88888889u;  // 0030CE58 mov eax, 0x88888889
    c.ecx = c.edx;  // 0030CE5D mov ecx, edx
    c.esi = c.esi - c.ecx;  // 0030CE5F sub esi, ecx
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.esi); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0030CE61 imul esi
    c.edx = c.edx + c.esi;  // 0030CE63 add edx, esi
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 0030CE65 sar edx, 0x05
    c.eax = c.edx;  // 0030CE68 mov eax, edx
    c.eax = c.eax >> 31u;  // 0030CE6A shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 0030CE6D add eax, edx
    c.edx = R32(c.esp + 0xCu);  // 0030CE6F mov edx, [esp+0x0C]
    W32(c.edx, c.eax);  // 0030CE73 mov [edx], eax
    c.eax = R32(c.esp + 0x8u);  // 0030CE75 mov eax, [esp+0x08]
    W32(c.eax, c.ecx);  // 0030CE79 mov [eax], ecx
    c.esi = Pop(c);  // 0030CE7B pop esi
    return Ret(c, 0x10);  // 0030CE7C ret 0x10
}
}  // namespace decomp::exact
DECOMP_FUNC(0030CDF0) { decomp::exact::FE_SplitPlayTime(ctx); }

DECOMP_FUNC(0030D140) {
    decomp::FE_SplitPlayTime(int32_t(ctx.eax), decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                             decomp::Arg(ctx, 3));
    ctx.esp += 4 + 0x10;
}

// the list in edi, wide in bl, the center in xmm0
namespace decomp::exact {
// UIMeshList_ScaleXForAspect: every mesh of the list (edi: +0 the meshes, +8 the count) scaled in x about center
// (xmm0) by the wide (bl set, 0x83eb58) or narrow (0x83eb80) factor: each part's (+0x20, +0x28 the count) four corner
// x's (+0x40, +0x54, +0x68, +0x7c) and the mesh's own x (+0x14). The registers as the game's loop leaves them
static void UIMeshList_ScaleXForAspect(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.edi + 0x8u);  // 003216E0 mov eax, [edi+0x08]
    Push(c, c.esi);  // 003216E3 push esi
    c.esi = 0u;  // 003216E4 xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_003217A8;  // 003216E8 jle 0x003217A8
    LoadSS(c, 2, R32(0x83EB58u));  // 003216EE movss xmm2, dword ptr [0x0083EB58]
    LoadSS(c, 3, R32(0x83EB80u));  // 003216F6 movss xmm3, dword ptr [0x0083EB80]
    c.edi = c.edi;  // 003216FE mov edi, edi
loc_00321700:
    ua = (c.ebx & 0xFF);
    c.eax = R32(c.edi);  // 00321702 mov eax, [edi]
    c.ecx = R32(c.eax + c.esi * 4);  // 00321704 mov ecx, [eax+esi*4]
    c.xmm[1] = c.xmm[2];  // 00321707 movaps xmm1, xmm2
    if (ua == 0) {  // 0032170A jnz 0x0032170F
        c.xmm[1] = c.xmm[3];  // 0032170C movaps xmm1, xmm3
    }
    c.eax = R32(c.ecx + 0x28u);  // 0032170F mov eax, [ecx+0x28]
    c.edx = 0u;  // 00321712 xor edx, edx
    if (int32_t(c.eax) == 0) goto loc_00321786;  // 00321716 jbe 0x00321786
    goto loc_00321720;  // 00321718 jmp 0x00321720
loc_00321720:
    c.eax = R32(c.ecx + 0x20u);  // 00321720 mov eax, [ecx+0x20]
    c.eax = R32(c.eax + c.edx * 4);  // 00321723 mov eax, [eax+edx*4]
    LoadSS(c, 4, R32(c.eax + 0x40u));  // 00321726 movss xmm4, dword ptr [eax+0x40]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 0032172B subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0032172F mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00321733 addss xmm4, xmm0
    W32(c.eax + 0x40u, c.xmm[4].u[0]);  // 00321737 movss [eax+0x40], xmm4
    LoadSS(c, 4, R32(c.eax + 0x54u));  // 0032173C movss xmm4, dword ptr [eax+0x54]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00321741 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00321745 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00321749 addss xmm4, xmm0
    W32(c.eax + 0x54u, c.xmm[4].u[0]);  // 0032174D movss [eax+0x54], xmm4
    LoadSS(c, 4, R32(c.eax + 0x68u));  // 00321752 movss xmm4, dword ptr [eax+0x68]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00321757 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0032175B mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 0032175F addss xmm4, xmm0
    W32(c.eax + 0x68u, c.xmm[4].u[0]);  // 00321763 movss [eax+0x68], xmm4
    LoadSS(c, 4, R32(c.eax + 0x7Cu));  // 00321768 movss xmm4, dword ptr [eax+0x7C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 0032176D subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00321771 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00321775 addss xmm4, xmm0
    W32(c.eax + 0x7Cu, c.xmm[4].u[0]);  // 00321779 movss [eax+0x7C], xmm4
    c.eax = R32(c.ecx + 0x28u);  // 0032177E mov eax, [ecx+0x28]
    c.edx = c.edx + 1u;  // 00321781 inc edx
    if (c.edx < c.eax) goto loc_00321720;  // 00321784 jb 0x00321720
loc_00321786:
    LoadSS(c, 4, R32(c.ecx + 0x14u));  // 00321786 movss xmm4, dword ptr [ecx+0x14]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 0032178B subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0032178F mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00321793 addss xmm4, xmm0
    W32(c.ecx + 0x14u, c.xmm[4].u[0]);  // 00321797 movss [ecx+0x14], xmm4
    c.eax = R32(c.edi + 0x8u);  // 0032179C mov eax, [edi+0x08]
    c.esi = c.esi + 1u;  // 0032179F inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_00321700;  // 003217A2 jl 0x00321700
loc_003217A8:
    c.esi = Pop(c);  // 003217A8 pop esi
    return Ret(c);  // 003217A9 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(003216E0) { decomp::exact::UIMeshList_ScaleXForAspect(ctx); }

// the quad in eax; x, y, sx and sy on the stack (ret 0x10)
DECOMP_FUNC(00310560) {
    decomp::UIQuad_PlaceScaled(ctx.eax, decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1), decomp::ArgF(ctx, 2),
                               decomp::ArgF(ctx, 3));
    ctx.esp += 4 + 0x10;
}

// the picture in eax, the bounds on the stack (ret 4); eax the bounds
DECOMP_FUNC(0032C200) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::UIPicture_GetBounds(ctx.eax, out, false);
    ctx.eax = out;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(0032C430) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::UIPicture_GetBounds(ctx.eax, out, true);
    ctx.eax = out;
    ctx.esp += 4 + 4;
}

// ---- from fe_construct.cpp ----
// The front end's menus built, decompiled: the base menu's and the grid menu's set-up, the screen manager's, and the
// constructors of the front end's menus (each a menu set up for its owner, its vtable and its own fields cleared),
// the dialog, the dialog manager and the front end's root. FrontEndMenu_Construct calls each constructor with the
// new object in ecx and its owner (the screen manager) in eax; the object comes back in eax.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t kAlloc16 = 0x00042C30;      // the same, 16-byte aligned (size)

// a virtual method with this in ecx and no arguments; its answer in eax
uint32_t Method(uint32_t self, uint32_t slot) {
    return CallReg(&X86Context::ecx, self, at<uint32_t>(at<uint32_t>(self, 0), slot), {});
}
}  // namespace
uint32_t UIMenu_Init(uint32_t self, int32_t count, uint32_t owner, uint32_t width, uint32_t height, uint16_t word,
                     uint32_t flags);
}  // namespace

// this in esi, the item count in edi; owner, width, height, word and flags on the stack (ret 0x14)
DECOMP_FUNC(00315210) {
    ctx.eax = decomp::UIMenu_Init(ctx.esi, int32_t(ctx.edi), decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                  uint16_t(decomp::Arg(ctx, 3)), decomp::Arg(ctx, 4));
    ctx.esp += 4 + 0x14;
}

// ---- from fe_dialogs.cpp ----
// The front end's message dialogs, decompiled: the save, load, format and delete messages of the profile and
// autosave screens, the pause menu's restart and quit questions, the mission end's retry question and the in-game
// Live questions, the dialog manager's own layout, close, button and update steps, and the bonus materials screen's
// selection.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The dialog manager (0x95f900) is a screen manager of two dialogs (+4; the second is current while +0xc is set),
// +0x1c the shared dialog contents (text panel, title). A dialog: +4 its button items, +0x22 the default button (a
// short), +0x34 the button count, +0x38 the buttons' callbacks (4 bytes each), +0x58 the button row's mode, +0x5a set
// when the default button must be selected again. A message is opened with UI_ShowDialog (its title text in eax), its
// buttons added, then laid out (Dialog_LayoutButtons, the flag in al and the dialog in edi).
namespace decomp {
namespace {
constexpr uint32_t kCvarSet = 0x0029C030;        // Cvar_Set2 (cdecl)
constexpr uint32_t kExecCommand = 0x002B1EB0;    // Cmd_ExecuteRegisteredCommand (eax the name)
constexpr uint32_t kReboot = 0x0082C894;         // "reboot"
constexpr uint32_t kReloading = 0x0082C89C;      // "g_reloading"
constexpr uint32_t kOne = 0x0082E058;            // "1"

// the game's stack depth for the life of the scope with its registers pushed, as the function's own pushes do, so
// that the calls made meanwhile run as deep as the game's own
struct Frame {
    uint32_t saved;
    Frame(std::initializer_list<uint32_t> values) : saved(t_ctx->esp) {
        for (const uint32_t v : values) {
            t_ctx->esp -= 4;
            kernel::W32(t_ctx->esp, v);
        }
    }
    ~Frame() { t_ctx->esp = saved; }
};

// a method of a game object by its vtable slot (thiscall: the object in ecx)
uint32_t VCall(uint32_t object, uint32_t slot, std::initializer_list<uint32_t> args = {}) {
    return CallReg(&X86Context::ecx, object, at<uint32_t>(at<uint32_t>(object, 0), slot), args);
}

// MissionSuccessFailMenu_ReloadCheckpoint: in the reload mode (0x8dd1cf) the same as a retry, al 1; else the front
// end's screen 7 put in mode 4, the game paused (0x95f919, cl_paused 1) and screen 7 opened (+0xc); al 0
uint32_t MissionSuccessFailMenu_ReloadCheckpoint() {
    if (title_global<uint8_t>(0x008DD1CF) == 1) {
        title_global<uint8_t>(0x0095EE08) = 1;
        Call(kCvarSet, {kReloading, kOne, 1});
        return (CallEax(kExecCommand, kReboot, {}) & ~0xFFu) | 1;
    }
    Frame frame({t_ctx->esi});
    at<uint32_t>(at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095F8FC), 4), 0x1C), 0x48) = 4;
    const uint32_t fe = title_global<uint32_t>(0x0095F8FC);
    title_global<uint8_t>(0x0095F919) = 1;
    Call(kCvarSet, {0x0082CA00, kOne, 1});  // "cl_paused"
    return VCall(fe, 0x0C, {7}) & ~0xFFu;
}
}  // namespace
}  // namespace

DECOMP_FUNC(003307A0) {
    ctx.eax = decomp::MissionSuccessFailMenu_ReloadCheckpoint();
    decomp::ReturnCdecl(ctx);
}

// ---- from fe_elements.cpp ----
// The front end's elements (texts, text lines and pictures): their destructors, setters and small getters, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The elements are C++ objects of the game (thiscall: the object in ecx; some of the game's own helpers take it in
// esi or edi). A UI element: +0 the vtable, +8 its depth. A UITextBase: +0x14 a block of its own, +0x1c its text
// (a script string), +0x2c its position (x, y, 0), +0x38 its scale (x, y, 0), +0x54 its name (a script string). A
// UIText adds +0x80 its lines (an array of 0x20-byte text lines, the count in the word before it). A text line: +0x14
// its text (a script string), +0x18 a block of its own. A UIPicture: +0x20 its quads (a pointer vector: data, capacity,
// count +0x28), +0x2c a block, +0x3c its name (a script string).
namespace decomp {
namespace {

constexpr uint32_t kFree = 0x000428D0;             // Z_Free (cdecl)
constexpr uint32_t kAlignedFree = 0x000939B0;      // Mem_AlignedFree (cdecl)
constexpr uint32_t kStringRelease = 0x0011D640;    // ScriptString_Release (thiscall: ecx the string)
constexpr uint32_t kStringCopy = 0x0011D5E0;       // ScriptString_Copy (thiscall: ecx the copy, the source on the stack)
constexpr uint32_t kPtrVectorResize = 0x00013970;  // a pointer vector resized (esi the vector, ebx the size)
constexpr uint32_t kReleaseTexture = 0x00063630;   // a texture released (cdecl)
constexpr uint32_t kLayoutLines = 0x003202E0;      // UIText_LayoutLines (esi the text)
constexpr uint32_t kLineHeight = 0x00321030;       // UIText_GetLineHeight (ecx the text; on the x87 stack)
constexpr uint32_t kSetQuadVertexPos = 0x0005DF30; // a quad's vertex position (quad, vertex, x, y; cdecl)
constexpr uint32_t kSetQuadVertexUV = 0x0005DF60;  // a quad's vertex uv (quad, vertex, u, v; cdecl)
constexpr uint32_t kSetQuadVertexColor = 0x0005DF90; // a quad's vertex color (quad, vertex, color; cdecl)
constexpr uint32_t kSetQuadDepth = 0x0005DF20;     // a quad's depth (quad, depth; cdecl)
constexpr uint32_t kSetQuadFlags = 0x0005DE30;     // a quad's flags (quad, flags; cdecl)
constexpr uint32_t kSetQuadTexture = 0x0005DE20;   // a quad's texture (quad, texture; cdecl)
constexpr uint32_t kFtol = 0x001F0BF4;             // _ftol (the x87 top popped into eax)
constexpr uint32_t kBoundsMin = 0x0032C200;        // UIPicture_GetBoundsMin (eax the picture, the out on the stack, ret 4)
constexpr uint32_t kTextExtent = 0x00065F00;     // nglGetTextExtent (font, string, &w, &h, sx, sy; cdecl)
constexpr uint32_t kStringInit = 0x0011D5D0;     // a script string made (thiscall: ecx the string, ret 4)
constexpr uint32_t kStringAssign = 0x0011DD20;   // a script string set from a C string (thiscall, ret 4)
constexpr uint32_t kProjectPoint = 0x00062DB0;   // nglProjectPointCopy (out, point; cdecl)
constexpr uint32_t kBoundsMax = 0x0032C430;        // UIPicture_GetBoundsMax (the same)

constexpr uint32_t kElementVtable = 0x00829244;   // UIElement
constexpr uint32_t kTextBaseVtable = 0x008298B8;  // UITextBase
constexpr uint32_t kTextVtable = 0x0082A450;      // UIText
constexpr uint32_t kPictureVtable = 0x0082A2C0;   // UIPicture
constexpr uint32_t kWorldPictureVtable = 0x00828DF8;  // UIWorldPicture

// a method of a game object by its vtable slot (thiscall: the object in ecx), eax as the game's code leaves it
uint32_t VCallEax(uint32_t object, uint32_t vtable, uint32_t slot, uint32_t eax, std::initializer_list<uint32_t> args = {}) {
    return CallRegs(at<uint32_t>(vtable, slot), {{&X86Context::ecx, object}, {&X86Context::eax, eax}}, args);
}

// the value a call left on the x87 stack, popped
double PopSt0() {
    X86Context& ctx = *t_ctx;
    const double v = X87_ST(0);
    x87_pop(ctx);
    return v;
}

// a free of a block the object owns at off, the pointer cleared after
void FreeOwned(uint32_t object, uint32_t off) {
    if (const uint32_t block = at<uint32_t>(object, off)) {
        Call(kFree, {block});
        at<uint32_t>(object, off) = 0;
    }
}

// a vector of 3 floats set to (x, y, 0), copied as bits
void SetXY0(uint32_t v, uint32_t x, uint32_t y) {
    at<uint32_t>(v, 0) = x;
    at<uint32_t>(v, 4) = y;
    at<uint32_t>(v, 8) = 0;
}
}  // namespace

// a text line's destructor: its block (+0x18) freed, its text (+0x14) released; eax the release's
uint32_t UITextLine_Dtor(uint32_t line) {
    FreeOwned(line, 0x18);
    return CallReg(&X86Context::ecx, line + 0x14, kStringRelease, {});
}

// the text lines' vector deleting destructor (the lines in eax): with flags bit 1 every line of the array (the count
// in the word before it) destroyed from the last, and the array (from its count) freed with bit 0; without it one
// line destroyed and freed with bit 0. Returns what was freed or would be
uint32_t UITextLine_VecDeletingDtor(uint32_t lines, uint8_t flags) {
    if (flags & 2) {
        const uint32_t block = lines - 4;
        for (int32_t i = Wrap(at<uint32_t>(block, 0) - 1u); i >= 0; i--) UITextLine_Dtor(lines + uint32_t(i) * 0x20);
        if (flags & 1) Call(kFree, {block});
        return block;
    }
    UITextLine_Dtor(lines);
    if (flags & 1) Call(kFree, {lines});
    return lines;
}

// UITextBase's destructor: its block (+0x14) freed, its name (+0x54) and text (+0x1c) released, then the element's
// vtable; eax the last release's
uint32_t UITextBase_Dtor(uint32_t text) {
    at<uint32_t>(text, 0) = kTextBaseVtable;
    FreeOwned(text, 0x14);
    CallReg(&X86Context::ecx, text + 0x54, kStringRelease, {});
    const uint32_t eax = CallReg(&X86Context::ecx, text + 0x1C, kStringRelease, {});
    at<uint32_t>(text, 0) = kElementVtable;
    return eax;
}

uint32_t UITextBase_DeletingDtor(uint32_t text, uint32_t flags) {
    UITextBase_Dtor(text);
    if (flags & 1) Call(kFree, {text});
    return text;
}

// UIText's destructor (the text in esi): its lines (+0x80) deleted as an array, then UITextBase's
uint32_t UIText_Dtor(uint32_t text) {
    at<uint32_t>(text, 0) = kTextVtable;
    if (const uint32_t lines = at<uint32_t>(text, 0x80)) {
        UITextLine_VecDeletingDtor(lines, 3);
        at<uint32_t>(text, 0x80) = 0;
    }
    return UITextBase_Dtor(text);
}

// UIPicture's destructor (the picture in edi): the first quad's texture (+0xa0) released, every quad freed and the
// vector cut to 0, its block (+0x2c) freed, its name (+0x3c) released, the vector's storage freed; eax that free's, or 0
uint32_t UIPicture_Dtor(uint32_t picture) {
    const uint32_t quads = picture + 0x20;
    at<uint32_t>(picture, 0) = kPictureVtable;
    if (const uint32_t texture = at<uint32_t>(at<uint32_t>(at<uint32_t>(quads, 0), 0), 0xA0)) Call(kReleaseTexture, {texture});
    for (int32_t i = 0; i < at<int32_t>(picture, 0x28); i++) Call(kFree, {at<uint32_t>(at<uint32_t>(quads, 0), uint32_t(i) * 4)});
    CallRegs(kPtrVectorResize, {{&X86Context::esi, quads}, {&X86Context::ebx, 0}}, {});
    Call(kFree, {at<uint32_t>(picture, 0x2C)});
    CallReg(&X86Context::ecx, picture + 0x3C, kStringRelease, {});
    uint32_t eax = at<uint32_t>(quads, 0);
    if (eax) {
        eax = Call(kAlignedFree, {eax});
        at<uint32_t>(quads, 0) = 0;
    }
    at<uint32_t>(picture, 0) = kElementVtable;
    return eax;
}

// an element's depth (+8)
void UIElement_SetDepth(uint32_t element, uint32_t depth) { at<uint32_t>(element, 8) = depth; }

// a text's scale (+0x38) set to (x, y, 0); eax the third word (0)
uint32_t UITextBase_SetScale(uint32_t text, uint32_t x, uint32_t y) {
    SetXY0(text + 0x38, x, y);
    return 0;
}

// a text's position (+0x2c) set to (x, y, 0); eax the third word (0)
uint32_t UITextBase_SetPosition(uint32_t text, uint32_t x, uint32_t y) {
    SetXY0(text + 0x2C, x, y);
    return 0;
}

// a copy of a text's name (+0x54) or text (+0x1c) into out; returns out
uint32_t UITextBase_CopyString(uint32_t text, uint32_t off, uint32_t out) {
    CallReg(&X86Context::ecx, out, kStringCopy, {text + off});
    return out;
}

// a text moved by (dx, dy): its position (vtable +0xc8 x, +0xcc y, on the x87 stack) plus the move, at the game's
// precision, set through +0x7c (x, y); y is computed and pushed first. eax the set's
uint32_t UITextBase_MoveBy(uint32_t text, float dx, float dy) {
    const uint32_t vtable = at<uint32_t>(text, 0);
    VCallEax(text, vtable, 0xCC, t_ctx->eax);
    const float y = float(X87(PopSt0() + double(dy)));
    // y stays in its argument slot (the game's push) while x is computed
    const uint32_t saved_esp = t_ctx->esp;
    t_ctx->esp -= 4;
    at<float>(t_ctx->esp, 0) = y;
    const uint32_t vtable2 = at<uint32_t>(text, 0);
    VCallEax(text, vtable2, 0xC8, vtable2);
    const float x = float(X87(PopSt0() + double(dx)));
    const uint32_t eax = VCallEax(text, vtable, 0x7C, vtable2, {std::bit_cast<uint32_t>(x)});
    t_ctx->esp = saved_esp;
    return eax;
}

// UITextBase's alignment: the mask's flags cleared through vtable +0xdc (flags, 0), the given one set (flags, 1) when
// it is one of the two; eax the set's, else the alignment
uint32_t UITextBase_SetAlign(uint32_t text, uint32_t align, uint32_t mask, uint32_t a, uint32_t b) {
    const uint32_t vtable = at<uint32_t>(text, 0);
    VCallEax(text, vtable, 0xDC, vtable, {mask, 0});
    if (align == a || align == b) return VCallEax(text, at<uint32_t>(text, 0), 0xDC, align, {align, 1});
    return align;
}

// a text's horizontal (mask 0x30: bits 0x10, 0x20) or vertical (mask 0xc0: bits 0x40, 0x80) alignment: the mask's
// flags cleared through vtable +0xdc (flags, 0), the given one set (flags, 1) when it is one of the two, then the
// lines laid out (UITextBase's, then the layout); eax the layout's
uint32_t UIText_SetAlign(uint32_t text, uint32_t align, uint32_t mask, uint32_t a, uint32_t b) {
    UITextBase_SetAlign(text, align, mask, a, b);
    return CallReg(&X86Context::esi, text, kLayoutLines, {});
}

// a text's scale (+0x38) set to (x, y, 0), then its lines laid out; eax the layout's
uint32_t UIText_SetScale(uint32_t text, uint32_t x, uint32_t y) {
    SetXY0(text + 0x38, x, y);
    return CallReg(&X86Context::esi, text, kLayoutLines, {});
}

// a picture's width (index 0) or height (index 1): its bounds' max minus min, at the game's precision, left on the
// x87 stack; eax the min's (the pointer to it). The bounds go where the game's frame has them (0x18 and 0xc below
// the return address), the calls at the game's depth
uint32_t UIPicture_GetSize(uint32_t picture, uint32_t index) {
    const uint32_t entry = t_ctx->esp;
    t_ctx->esp = entry - 0x20;
    const uint32_t max = CallEax(kBoundsMax, picture, {entry - 0x18});
    const uint32_t min = CallEax(kBoundsMin, picture, {entry - 0xC});
    t_ctx->esp = entry;
    x87_push(*t_ctx, X87(double(at<float>(max, index * 4)) - double(at<float>(min, index * 4))));
    return min;
}

// an element's alignment flags (+0x10, bits 6 and 7): both cleared, then 0x40 for 0, 0x80 for 2 (a short); eax the
// caller's with its low byte the flags
uint32_t UIElement_SetAlign(uint32_t element, uint16_t align, uint32_t eax) {
    uint8_t flags = at<uint8_t>(element, 0x10) & 0x3F;
    if (align == 0) flags |= 0x40;
    else if (align == 2) flags |= 0x80;
    at<uint8_t>(element, 0x10) = flags;
    return (eax & ~0xFFu) | flags;
}

// a picture's rectangle (x0, y0, x1, y1): its corners' x (x0, x1, x0, x1) and y (y0, y0, y1, y1) passed to vtable +0x88,
// both in the game's own frame (0x10 and 0x20 below the return address), the call at the game's depth; eax its
uint32_t UIPicture_SetRect(uint32_t picture, uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, ys = entry - 0x20, xs = entry - 0x10;
    for (uint32_t i = 0; i < 4; i++) {
        at<uint32_t>(xs, i * 4) = (i & 1) ? x1 : x0;
        at<uint32_t>(ys, i * 4) = (i & 2) ? y1 : y0;
    }
    const uint32_t regs[4] = {x0, y0, x1, y1};
    for (uint32_t r = 0; r < 4; r++) ctx.xmm[r] = {}, ctx.xmm[r].u[0] = regs[r];
    ctx.esp = ys;
    const uint32_t vtable = at<uint32_t>(picture, 0);
    const uint32_t eax = VCallEax(picture, vtable, 0x88, vtable, {xs, ys});
    ctx.esp = entry;
    return eax;
}

// a quad's 4 vertices (the engine quad at +0x40) moved by (dx, dy) from where they are (x +0, y +4, 0x14 a vertex);
// eax the last set's
uint32_t UIQuad_Translate(uint32_t quad, float dx, float dy) {
    uint32_t eax = 0;
    for (uint32_t i = 0; i < 4; i++) {
        const uint32_t v = quad + 0x40 + i * 0x14;
        const float y = at<float>(v, 4) + dy;
        const float x = at<float>(v, 0) + dx;
        eax = Call(kSetQuadVertexPos, {quad + 0x40, i, Bits(x), Bits(y)});
    }
    return eax;
}

// a quad's 4 vertices set from 4 points (x, y of each 12-byte vector) through set (position or uv); eax the last set's
uint32_t UIQuad_SetFromVectors(uint32_t quad, uint32_t points, uint32_t set) {
    uint32_t eax = 0;
    for (uint32_t i = 0; i < 4; i++)
        eax = Call(set, {quad + 0x40, i, at<uint32_t>(points, i * 12), at<uint32_t>(points, i * 12 + 4)});
    return eax;
}

// a quad's 4 vertices set from two arrays of 4 floats (xs, ys) through set (position or uv); eax the last set's
uint32_t UIQuad_SetFromArrays(uint32_t quad, uint32_t xs, uint32_t ys, uint32_t set) {
    uint32_t eax = 0;
    for (uint32_t i = 0; i < 4; i++) eax = Call(set, {quad + 0x40, i, at<uint32_t>(xs, i * 4), at<uint32_t>(ys, i * 4)});
    return eax;
}

// a vertex's color set (the quad in ecx, the vertex in eax): the color's red, green and blue with the vertex's own
// alpha (the top byte of its color, +0x50 + 0x14 a vertex); eax the set's
uint32_t UIQuad_SetVertexColor(uint32_t quad, uint32_t vertex, uint32_t color) {
    const uint32_t alpha = at<uint8_t>(quad + (vertex * 5 + 0x14) * 4, 3);
    return Call(kSetQuadVertexColor, {quad + 0x40, vertex, (alpha << 24) | (color & 0xFFFFFF)});
}

// a vertex's alpha set (the quad in eax, the vertex in esi): alpha times 255 (0x83eb8c) at the game's precision,
// truncated by _ftol, over the vertex's own color; eax the set's
uint32_t UIQuad_SetVertexAlpha(uint32_t quad, uint32_t vertex, float alpha) {
    x87_push(*t_ctx, X87(double(alpha) * double(g(0x0083EB8C))));
    const uint32_t a = Call(kFtol, {});
    const uint32_t color = at<uint32_t>(quad + (vertex * 5 + 0x14) * 4, 0);
    return Call(kSetQuadVertexColor, {quad + 0x40, vertex, ((a & 0xFF) << 24) | (color & 0xFFFFFF)});
}

// every quad of a picture (+0x20, count +0x28) given the same value through set (depth, flags or texture); eax the
// count
uint32_t UIPicture_ForEachQuad(uint32_t picture, uint32_t set, uint32_t value) {
    for (uint32_t i = 0; i < at<uint32_t>(picture, 0x28); i++)
        Call(set, {at<uint32_t>(at<uint32_t>(picture, 0x20), i * 4) + 0x40, value});
    return at<uint32_t>(picture, 0x28);
}

// a picture's depth (+8) and every quad's
uint32_t UIPicture_SetDepth(uint32_t picture, uint32_t depth) {
    at<uint32_t>(picture, 8) = depth;
    return UIPicture_ForEachQuad(picture, kSetQuadDepth, depth);
}

// a quad's corner minimum (min 1) or maximum (min 0) of its 4 vertices' x and y (the engine quad's at +0x40, 0x14 a
// vertex), z the constant at 0x922eb8, into out; compared as the game's code does, in pairs (3 with 2, 1 with 0) then
// the two winners, so a NaN falls through as it does there. xmm0 left with y's pair winner
void UIQuad_GetVertexExtent(uint32_t quad, uint32_t out, bool min) {
    float result[2];
    float winner = 0;
    for (uint32_t c = 0; c < 2; c++) {
        const float v0 = at<float>(quad, 0x40 + c * 4), v1 = at<float>(quad, 0x54 + c * 4);
        const float v2 = at<float>(quad, 0x68 + c * 4), v3 = at<float>(quad, 0x7C + c * 4);
        float a, b;
        if (min) {
            a = v3 > v2 ? v2 : v3;
            b = v1 > v0 ? v0 : v1;
            result[c] = a > b ? b : a;
        } else {
            a = v2 > v3 ? v2 : v3;
            b = v0 > v1 ? v0 : v1;
            result[c] = b > a ? b : a;
        }
        winner = a;
    }
    at<float>(out, 0) = result[0];
    at<float>(out, 4) = result[1];
    at<uint32_t>(out, 8) = title_global<uint32_t>(0x00922EB8);
    t_ctx->xmm[0].f[0] = winner;
}

// a text's line spacing (+0x68, copied to +0x6c): the given one, or with -1 the height of the string at 0x82d764 in
// the text's font (+0x18: none for 7 and 8, else the font table at 0x95f8d4) at its scale (+0x38, +0x3c), measured
// into the game's own frame (the width in its local, the height in the argument's slot) and stored unsigned as a
// float. eax the height or the spacing
uint32_t UIText_SetLineSpacing(uint32_t text, int32_t spacing) {
    X86Context& ctx = *t_ctx;
    if (spacing != -1) {
        const float f = float(spacing);
        ctx.xmm[0].f[0] = f;
        at<float>(text, 0x68) = f;
        at<uint32_t>(text, 0x6C) = at<uint32_t>(text, 0x68);
        return uint32_t(spacing);
    }
    const uint32_t index = at<uint32_t>(text, 0x18);
    const uint32_t font = index == 7 || index == 8 ? 0 : title_global<uint32_t>(0x0095F8D4 + index * 4);
    const uint32_t entry = ctx.esp;
    ctx.esp = entry - 8;
    Call(kTextExtent, {font, 0x0082D764, entry - 4, entry + 4, at<uint32_t>(text, 0x38), at<uint32_t>(text, 0x3C)});
    ctx.esp = entry;
    const int32_t height = at<int32_t>(entry + 4, 0);
    at<float>(text, 0x68) = height < 0 ? float(X87(double(height) + double(g(0x0083EB2C)))) : float(height);
    at<uint32_t>(text, 0x6C) = at<uint32_t>(text, 0x68);
    return uint32_t(height);
}

// a text line's constructor (the line in ecx): its text (+0x14) made and set to "" (0x82dfeb), its position (+4) set
// to the constant at 0x922eb8 and then (0, 0, 0), +0 to 8, its block (+0x18) cleared; returns the line
uint32_t UITextLine_Construct(uint32_t line) {
    const uint32_t c = title_global<uint32_t>(0x00922EB8);
    at<uint32_t>(line, 4) = c;
    at<uint32_t>(line, 8) = c;
    at<uint32_t>(line, 0xC) = c;
    CallReg(&X86Context::ecx, line + 0x14, kStringInit, {0});
    CallReg(&X86Context::ecx, line + 0x14, kStringAssign, {0x0082DFEB});
    t_ctx->xmm[0] = {};
    at<float>(line, 4) = 0.0f;
    at<float>(line, 8) = 0.0f;
    at<float>(line, 0xC) = 0.0f;
    at<uint32_t>(line, 0) = 8;
    at<uint32_t>(line, 0x18) = 0;
    return line;
}

// a text's line height: the height of its text (+0x1c, a script string; none for 0) in its font (+0x18: none for 7
// and 8, else the font table at 0x95f8d4) at its scale (+0x38, +0x3c), measured into the game's own frame (the
// height 8, the width 4 below the return address, the call 0xc below), left on the x87 stack as the game's fild
// (plus 2^32 at 0x83eb2c when negative, at the game's precision). eax the measure's
uint32_t UIText_GetLineHeight(uint32_t text) {
    X86Context& ctx = *t_ctx;
    const uint32_t string = at<uint32_t>(text, 0x1C);
    const uint32_t chars = string ? string + 6 : 0;
    const uint32_t index = at<uint32_t>(text, 0x18);
    const uint32_t font = index == 7 || index == 8 ? 0 : title_global<uint32_t>(0x0095F8D4 + index * 4);
    const uint32_t entry = ctx.esp;
    ctx.esp = entry - 0xC;
    const uint32_t eax = Call(kTextExtent, {font, chars, entry - 4, entry - 8, at<uint32_t>(text, 0x38), at<uint32_t>(text, 0x3C)});
    ctx.esp = entry;
    const int32_t height = at<int32_t>(entry - 8, 0);
    x87_push(ctx, height < 0 ? X87(double(height) + double(g(0x0083EB2C))) : double(height));
    return eax;
}

// a quad's largest u and v of its 4 vertices (+0x48, +0x4c, 0x14 a vertex), the first taken, each next one when
// greater (a NaN never is), z 0, into out. xmm0 left with the last vertex's v
void UIQuad_GetMaxUV(uint32_t quad, uint32_t out) {
    float u = at<float>(quad, 0x48), v = at<float>(quad, 0x4C);
    for (uint32_t i = 1; i < 4; i++) {
        const float nu = at<float>(quad, 0x48 + i * 0x14), nv = at<float>(quad, 0x4C + i * 0x14);
        if (nu > u) u = nu;
        if (nv > v) v = nv;
    }
    at<float>(out, 0) = u;
    at<float>(out, 4) = v;
    at<float>(out, 8) = 0.0f;
    t_ctx->xmm[0].f[0] = at<float>(quad, 0x88);
}

// a picture made (the picture in esi): its fade (+4) 1 (0x83eb20), flags (+0x10) 4, UIPicture's vtable, its quads'
// vector (+0x20) empty, its block (+0x2c) none, its name (+0x3c) made and set to the given one, its position (+0x14)
// the constant at 0x922eb8 and then (0, 0, 0), +0x30 0 and its scale (+0x34, +0x38) 1. Returns the picture
uint32_t UIPicture_Init(uint32_t picture, uint32_t name) {
    X86Context& ctx = *t_ctx;
    const float one = g(0x0083EB20);
    const uint32_t c = title_global<uint32_t>(0x00922EB8);
    at<float>(picture, 4) = one;
    at<uint8_t>(picture, 0x10) = 4;
    at<uint32_t>(picture, 0) = kPictureVtable;
    at<uint32_t>(picture, 0x14) = c;
    at<uint32_t>(picture, 0x18) = c;
    at<uint32_t>(picture, 0x1C) = c;
    at<uint32_t>(picture, 0x20) = 0;
    at<uint32_t>(picture, 0x24) = 0;
    at<uint32_t>(picture, 0x28) = 0;
    CallReg(&X86Context::ecx, picture + 0x3C, kStringInit, {0});
    CallReg(&X86Context::ecx, picture + 0x3C, kStringAssign, {name});
    at<float>(picture, 0x14) = 0.0f;
    at<float>(picture, 0x18) = 0.0f;
    at<uint32_t>(picture, 0x2C) = 0;
    at<float>(picture, 0x1C) = 0.0f;
    at<float>(picture, 0x30) = 0.0f;
    at<float>(picture, 0x34) = one;
    at<float>(picture, 0x38) = one;
    ctx.xmm[0] = {};
    ctx.xmm[1] = {};
    ctx.xmm[1].f[0] = one;
    return picture;
}

// a world picture made (the picture in ecx, its name in eax): a picture (UIPicture_Init), then its vtable 0x828df8
// and its world position (+0x40) the constant at 0x922eb8 and then (0, 0, 0). Returns the picture
uint32_t UIWorldPicture_Construct(uint32_t picture, uint32_t name) {
    UIPicture_Init(picture, name);
    const uint32_t c = title_global<uint32_t>(0x00922EB8);
    at<uint32_t>(picture, 0) = kWorldPictureVtable;
    at<uint32_t>(picture, 0x40) = c;
    at<uint32_t>(picture, 0x44) = c;
    at<uint32_t>(picture, 0x48) = c;
    t_ctx->xmm[0] = {};
    at<float>(picture, 0x40) = 0.0f;
    at<float>(picture, 0x44) = 0.0f;
    at<float>(picture, 0x48) = 0.0f;
    return picture;
}

// an element's fade (the element in ecx, dt on the stack), when it is shown (vtable +0x30): fading in (flag 0x10 of
// +0x10) its fade (+4) goes up by dt / its time (+0xc), at 1 (0x83eb20) held there and the fade flags (0x30) cleared;
// fading out (0x20) it goes down, at 0 held there and flags 0x34 cleared. eax the show test's with its low byte the
// flags as left
uint32_t UIElement_UpdateFade(uint32_t element, float dt) {
    X86Context& ctx = *t_ctx;
    const uint32_t shown = VCallEax(element, at<uint32_t>(element, 0), 0x30, at<uint32_t>(element, 0));
    if (!(shown & 0xFF)) return shown;
    uint8_t flags = at<uint8_t>(element, 0x10);
    const uint32_t high = shown & ~0xFFu;
    if (flags & 0x10) {
        const float step = dt / at<float>(element, 0xC);
        const float fade = step + at<float>(element, 4);
        const float one = g(0x0083EB20);
        ctx.xmm[0] = {};
        ctx.xmm[0].f[0] = fade;
        at<float>(element, 4) = fade;
        if (fade >= one) {
            flags &= 0xCF;
            at<float>(element, 4) = one;
            at<uint8_t>(element, 0x10) = flags;
        }
    } else if (flags & 0x20) {
        const float step = dt / at<float>(element, 0xC);
        const float fade = at<float>(element, 4) - step;
        ctx.xmm[0] = {};
        ctx.xmm[0].f[0] = fade;
        at<float>(element, 4) = fade;
        if (0.0f >= fade) {
            flags &= 0xCB;
            at<float>(element, 4) = 0.0f;
            at<uint8_t>(element, 0x10) = flags;
        }
    }
    return high | flags;
}

// a picture's x squeezed or stretched for the screen's aspect about a centre (xmm0): each quad's 4 vertex xs (+0x40,
// 0x14 a vertex) and the picture's x (+0x14) become (x - centre) * scale + centre, scale 0.75 (0x83eb58) when wide
// (al), else 4/3 (0x83eb80). eax the quad count, or the last quad's pointer
uint32_t UIPicture_ScaleXForAspect(uint32_t picture, bool wide, float centre) {
    X86Context& ctx = *t_ctx;
    const float scale = wide ? g(0x0083EB58) : g(0x0083EB80);
    auto squeeze = [&](uint32_t addr) {
        float x = at<float>(addr, 0) - centre;
        x = x * scale;
        x = x + centre;
        at<float>(addr, 0) = x;
        return x;
    };
    uint32_t eax = at<uint32_t>(picture, 0x28);
    for (uint32_t i = 0; i < at<uint32_t>(picture, 0x28); i++) {
        const uint32_t quad = at<uint32_t>(at<uint32_t>(picture, 0x20), i * 4);
        for (uint32_t k = 0; k < 4; k++) squeeze(quad + 0x40 + k * 0x14);
        eax = at<uint32_t>(picture, 0x28);
    }
    const float last = squeeze(picture + 0x14);
    ctx.xmm[1] = {};
    ctx.xmm[1].f[0] = scale;
    ctx.xmm[2] = {};
    ctx.xmm[2].f[0] = last;
    return eax;
}

// every vertex of every quad of a picture given a colour's red, green and blue (the colour on the stack) with the
// vertex's own alpha; the green byte is left in the colour's own argument slot, as the game's code does. eax the
// quad count, or 0
uint32_t UIPicture_SetColorRGB(uint32_t picture, uint32_t color, uint32_t color_slot) {
    if (!at<uint32_t>(picture, 0x28)) return 0;
    const uint32_t r = (color >> 16) & 0xFF, gr = (color >> 8) & 0xFF, b = color & 0xFF;
    at<uint32_t>(color_slot, 0) = gr;
    for (uint32_t i = 0; i < at<uint32_t>(picture, 0x28); i++) {
        const uint32_t quad = at<uint32_t>(at<uint32_t>(picture, 0x20), i * 4);
        for (uint32_t v = 0; v < 4; v++) {
            const uint32_t alpha = at<uint8_t>(quad, 0x50 + v * 0x14 + 3);
            Call(kSetQuadVertexColor, {quad + 0x40, v, (((alpha << 8 | r) << 8) | gr) << 8 | b});
        }
    }
    return at<uint32_t>(picture, 0x28);
}

// two colours multiplied byte by byte (each a * b / 255) into out (ecx); returns out
uint32_t Color_Modulate(uint32_t out, uint32_t a, uint32_t b) {
    for (uint32_t i = 0; i < 4; i++) {
        const int32_t product = int32_t(((a >> (i * 8)) & 0xFF) * ((b >> (i * 8)) & 0xFF));
        at<uint8_t>(out, i) = uint8_t(product / 255);
    }
    return out;
}
}  // namespace

// the line in ecx
DECOMP_FUNC(003158A0) {
    ctx.eax = decomp::UITextLine_Dtor(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the lines in eax, the flags on the stack (ret 4)
DECOMP_FUNC(00012480) {
    ctx.eax = decomp::UITextLine_VecDeletingDtor(ctx.eax, uint8_t(decomp::Arg(ctx, 0)));
    ctx.esp += 4 + 4;
}

// the deleting destructors: the object in ecx, the flags on the stack (ret 4); they return the object
DECOMP_FUNC(00011700) {
    ctx.eax = decomp::UITextBase_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the text in esi
DECOMP_FUNC(00320790) {
    ctx.eax = decomp::UIText_Dtor(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
static void UIText_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 00012460 push esi
    c.esi = c.ecx;  // 00012461 mov esi, ecx
    CallAt(c, 0x00320790, 0x00012468);  // 00012463 call 0x00320790
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0001246D jz 0x00012478
        Push(c, c.esi);  // 0001246F push esi
        CallAt(c, 0x000428D0, 0x00012475);  // 00012470 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012475 add esp, 0x04
    }
    c.eax = c.esi;  // 00012478 mov eax, esi
    c.esi = Pop(c);  // 0001247A pop esi
    return Ret(c, 0x4);  // 0001247B ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00012460) { decomp::exact::UIText_DeletingDtor(ctx); }

// the picture in edi
DECOMP_FUNC(00316EC0) {
    ctx.eax = decomp::UIPicture_Dtor(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the setters: the object in ecx, the values on the stack (ret 4 or 8)
DECOMP_FUNC(000112F0) {
    decomp::UIElement_SetDepth(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.xmm[0].u[0] = decomp::Arg(ctx, 0), ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000113F0) {
    ctx.xmm[0] = {};
    ctx.eax = decomp::UITextBase_SetScale(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 0));
    ctx.ecx += 0x38;
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00011430) {
    ctx.xmm[0] = {};
    ctx.eax = decomp::UITextBase_SetScale(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.ecx += 0x38;
    ctx.edx = decomp::Arg(ctx, 1);
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(00011540) {
    ctx.xmm[0] = {};
    ctx.eax = decomp::UITextBase_SetPosition(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.ecx += 0x2C;
    ctx.edx = decomp::Arg(ctx, 1);
    ctx.esp += 4 + 8;
}

// the name and the text: ecx the text, the out on the stack (ret 4)
DECOMP_FUNC(000115D0) {
    ctx.eax = decomp::UITextBase_CopyString(ctx.ecx, 0x54, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000115F0) {
    ctx.eax = decomp::UITextBase_CopyString(ctx.ecx, 0x1C, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// ecx the text, dx and dy on the stack (ret 8)
DECOMP_FUNC(000114C0) {
    ctx.eax = decomp::UITextBase_MoveBy(ctx.ecx, decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1));
    ctx.esp += 4 + 8;
}

// ecx the text, the alignment on the stack (ret 4)
DECOMP_FUNC(000117A0) {
    ctx.eax = decomp::UIText_SetAlign(ctx.ecx, decomp::Arg(ctx, 0), 0x30, 0x10, 0x20);
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000117E0) {
    ctx.eax = decomp::UIText_SetAlign(ctx.ecx, decomp::Arg(ctx, 0), 0xC0, 0x40, 0x80);
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00011820) {
    ctx.xmm[0] = {};
    ctx.eax = decomp::UIText_SetScale(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00011870) {
    ctx.xmm[0] = {};
    ctx.eax = decomp::UIText_SetScale(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// ecx the picture; the size on the x87 stack
DECOMP_FUNC(00011A90) {
    ctx.eax = decomp::UIPicture_GetSize(ctx.ecx, 0);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00011AC0) {
    ctx.eax = decomp::UIPicture_GetSize(ctx.ecx, 1);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0030FB60) {
    ctx.eax = decomp::UITextBase_SetAlign(ctx.ecx, decomp::Arg(ctx, 0), 0xC0, 0x40, 0x80);
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(0030FBA0) {
    ctx.eax = decomp::UITextBase_SetAlign(ctx.ecx, decomp::Arg(ctx, 0), 0x30, 0x10, 0x20);
    ctx.esp += 4 + 4;
}

// ecx the element, the alignment (a short) on the stack (ret 4)
DECOMP_FUNC(0030FC20) {
    ctx.eax = decomp::UIElement_SetAlign(ctx.ecx, uint16_t(decomp::Arg(ctx, 0)), ctx.eax);
    ctx.edx = (ctx.edx & 0xFFFF0000u) | (decomp::Arg(ctx, 0) & 0xFFFF);
    ctx.esp += 4 + 4;
}

// ecx the text, x and y on the stack (ret 8)
namespace decomp::exact {
// a text's position (+0x2c) set to (x, y, 0), then its lines laid out; eax the layout's
static void UIText_SetPosition(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00320570 sub esp, 0x0C
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00320573 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 00320579 movss [esp], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0032057E movss xmm0, dword ptr [esp+0x14]
    c.edx = R32(c.esp);  // 00320584 mov edx, [esp]
    c.eax = c.ecx + 0x2Cu;  // 00320587 lea eax, [ecx+0x2C]
    W32(c.eax, c.edx);  // 0032058A mov [eax], edx
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0032058C movss [esp+0x04], xmm0
    c.edx = R32(c.esp + 0x4u);  // 00320592 mov edx, [esp+0x04]
    c.xmm[0] = X86Xmm{};  // 00320596 xorps xmm0, xmm0
    W32(c.eax + 0x4u, c.edx);  // 00320599 mov [eax+0x04], edx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0032059C movss [esp+0x08], xmm0
    c.edx = R32(c.esp + 0x8u);  // 003205A2 mov edx, [esp+0x08]
    Push(c, c.esi);  // 003205A6 push esi
    c.esi = c.ecx;  // 003205A7 mov esi, ecx
    W32(c.eax + 0x8u, c.edx);  // 003205A9 mov [eax+0x08], edx
    CallAt(c, 0x003202E0, 0x003205B1);  // 003205AC call 0x003202E0
    c.esi = Pop(c);  // 003205B1 pop esi
    c.esp = c.esp + 0xCu;  // 003205B2 add esp, 0x0C
    return Ret(c, 0x8);  // 003205B5 ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(00320570) { decomp::exact::UIText_SetPosition(ctx); }

// ecx the text; the height on the x87 stack
namespace decomp::exact {
// st(i) of the x87 stack
[[maybe_unused]] static inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
[[maybe_unused]] static inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
// a text's height: its line height (UIText_GetLineHeight, stored as a float) plus (line count (vtable +0xc4) - 1)
// times its line spacing (+0x6c), at the game's precision, left on the x87 stack; eax the count - 1
static void UIText_GetTextHeight(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 0032BA80 sub esp, 0x08
    Push(c, c.esi);  // 0032BA83 push esi
    c.esi = c.ecx;  // 0032BA84 mov esi, ecx
    CallAt(c, 0x00321030, 0x0032BA8B);  // 0032BA86 call 0x00321030
    FstpF(c, c.esp + 0x8u);  // 0032BA8B fstp [esp+0x08]
    c.eax = R32(c.esi);  // 0032BA8F mov eax, [esi]
    c.ecx = c.esi;  // 0032BA91 mov ecx, esi
    CallAt(c, R32(c.eax + 0xC4u), 0x0032BA99);  // 0032BA93 call [eax+0xC4]
    c.eax = c.eax - 1u;  // 0032BA99 dec eax
    W32(c.esp + 0x4u, c.eax);  // 0032BA9A mov [esp+0x04], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0032BA9E fild [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esi + 0x6Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0032BAA2 fmul [esi+0x6C]
    c.esi = Pop(c);  // 0032BAA5 pop esi
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0032BAA6 fadd [esp+0x04]
    c.esp = c.esp + 0x8u;  // 0032BAAA add esp, 0x08
    return Ret(c);  // 0032BAAD ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0032BA80) { decomp::exact::UIText_GetTextHeight(ctx); }

// ecx the picture, the rectangle on the stack (ret 0x10)
DECOMP_FUNC(00310110) {
    ctx.eax = decomp::UIPicture_SetRect(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    ctx.esp += 4 + 0x10;
}

// the quad in eax, dx and dy on the stack (ret 8)
DECOMP_FUNC(00310400) {
    ctx.eax = decomp::UIQuad_Translate(ctx.eax, decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1));
    ctx.esp += 4 + 8;
}

// the quad in eax: its vertices back at its own corner positions (+0)
DECOMP_FUNC(00310450) {
    ctx.eax = decomp::UIQuad_SetFromVectors(ctx.eax, ctx.eax, decomp::kSetQuadVertexPos);
    decomp::ReturnCdecl(ctx);
}

// the quad in eax, the corner positions in ecx
DECOMP_FUNC(00310480) {
    ctx.eax = decomp::UIQuad_SetFromVectors(ctx.eax, ctx.ecx, decomp::kSetQuadVertexPos);
    decomp::ReturnCdecl(ctx);
}

// the xs in eax, the quad and the ys on the stack (ret 8)
DECOMP_FUNC(003104B0) {
    ctx.eax = decomp::UIQuad_SetFromArrays(decomp::Arg(ctx, 0), ctx.eax, decomp::Arg(ctx, 1), decomp::kSetQuadVertexPos);
    ctx.esp += 4 + 8;
}

// the quad in eax, the corner uvs in ecx
DECOMP_FUNC(003104F0) {
    ctx.eax = decomp::UIQuad_SetFromVectors(ctx.eax, ctx.ecx, decomp::kSetQuadVertexUV);
    decomp::ReturnCdecl(ctx);
}

// the us in eax, the vs in ecx, the quad on the stack (ret 4)
DECOMP_FUNC(00310520) {
    ctx.eax = decomp::UIQuad_SetFromArrays(decomp::Arg(ctx, 0), ctx.eax, ctx.ecx, decomp::kSetQuadVertexUV);
    ctx.esp += 4 + 4;
}

// ecx the quad, eax the vertex, the color on the stack (ret 4)
DECOMP_FUNC(00317350) {
    ctx.eax = decomp::UIQuad_SetVertexColor(ctx.ecx, ctx.eax, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// eax the quad, esi the vertex, the alpha on the stack (ret 4)
DECOMP_FUNC(003172F0) {
    ctx.eax = decomp::UIQuad_SetVertexAlpha(ctx.eax, ctx.esi, decomp::ArgF(ctx, 0));
    ctx.esp += 4 + 4;
}

// eax the quad, ecx the vertex, the scale on the stack (ret 4)
namespace decomp::exact {
// a vertex's alpha set to its scale (+0x30, a float a vertex) times the given one (the quad in eax, the vertex in ecx)
static void UIQuad_SetVertexAlphaScaled(X86Context& c) {
    Push(c, c.esi);  // 00322D10 push esi
    c.esi = c.ecx;  // 00322D11 mov esi, ecx
    LoadSS(c, 0, R32(c.eax + c.esi * 4 + 0x30u));  // 00322D13 movss xmm0, dword ptr [eax+esi*4+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x8u);  // 00322D19 mulss xmm0, [esp+0x08]
    Push(c, c.ecx);  // 00322D1F push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00322D20 movss [esp], xmm0
    CallAt(c, 0x003172F0, 0x00322D2A);  // 00322D25 call 0x003172F0
    c.esi = Pop(c);  // 00322D2A pop esi
    return Ret(c, 0x4);  // 00322D2B ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00322D10) { decomp::exact::UIQuad_SetVertexAlphaScaled(ctx); }

// ecx the picture, the value on the stack (ret 4); eax the quad count
DECOMP_FUNC(003169C0) {
    ctx.xmm[0] = {};
    ctx.xmm[0].u[0] = decomp::Arg(ctx, 0);
    ctx.eax = decomp::UIPicture_SetDepth(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00316A10) {
    ctx.eax = decomp::UIPicture_ForEachQuad(ctx.ecx, decomp::kSetQuadFlags, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00316A50) {
    ctx.eax = decomp::UIPicture_ForEachQuad(ctx.ecx, decomp::kSetQuadTexture, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the quad in ecx, the out in eax
DECOMP_FUNC(00322BD0) {
    decomp::UIQuad_GetVertexExtent(ctx.ecx, ctx.eax, true);
    ctx.ecx = ctx.eax;
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
static void UIQuad_GetVertexExtent(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0xCu;  // 00322C70 sub esp, 0x0C
    LoadSS(c, 0, R32(0x922EB8u));  // 00322C73 movss xmm0, dword ptr [0x00922EB8]
    LoadSS(c, 1, R32(c.ecx + 0x68u));  // 00322C7B movss xmm1, dword ptr [ecx+0x68]
    LoadSS(c, 2, R32(c.ecx + 0x54u));  // 00322C80 movss xmm2, dword ptr [ecx+0x54]
    LoadSS(c, 3, R32(c.ecx + 0x40u));  // 00322C85 movss xmm3, dword ptr [ecx+0x40]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00322C8A movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x7Cu));  // 00322C90 movss xmm0, dword ptr [ecx+0x7C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00322C98 jbe 0x00322C9D
        c.xmm[0] = c.xmm[1];  // 00322C9A movaps xmm0, xmm1
    }
    if (c.xmm[3].f[0] > c.xmm[2].f[0]) {  // 00322CA0 jbe 0x00322CA5
        c.xmm[2] = c.xmm[3];  // 00322CA2 movaps xmm2, xmm3
    }
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp, c.xmm[2].u[0]);  // 00322CA8 movss [esp], xmm2
    if (!(fa > fb)) {  // 00322CAD jnbe 0x00322CB4
        W32(c.esp, c.xmm[0].u[0]);  // 00322CAF movss [esp], xmm0
    }
    LoadSS(c, 0, R32(c.ecx + 0x80u));  // 00322CB4 movss xmm0, dword ptr [ecx+0x80]
    LoadSS(c, 1, R32(c.ecx + 0x6Cu));  // 00322CBC movss xmm1, dword ptr [ecx+0x6C]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 2, R32(c.ecx + 0x58u));  // 00322CC4 movss xmm2, dword ptr [ecx+0x58]
    LoadSS(c, 3, R32(c.ecx + 0x44u));  // 00322CC9 movss xmm3, dword ptr [ecx+0x44]
    if (fa > fb) {  // 00322CCE jbe 0x00322CD3
        c.xmm[0] = c.xmm[1];  // 00322CD0 movaps xmm0, xmm1
    }
    if (c.xmm[3].f[0] > c.xmm[2].f[0]) {  // 00322CD6 jbe 0x00322CDB
        c.xmm[2] = c.xmm[3];  // 00322CD8 movaps xmm2, xmm3
    }
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x4u, c.xmm[2].u[0]);  // 00322CDE movss [esp+0x04], xmm2
    if (!(fa > fb)) {  // 00322CE4 jnbe 0x00322CEC
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00322CE6 movss [esp+0x04], xmm0
    }
    c.edx = R32(c.esp);  // 00322CEC mov edx, [esp]
    c.ecx = c.eax;  // 00322CEF mov ecx, eax
    W32(c.ecx, c.edx);  // 00322CF1 mov [ecx], edx
    c.edx = R32(c.esp + 0x4u);  // 00322CF3 mov edx, [esp+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 00322CF7 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 00322CFA mov edx, [esp+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 00322CFE mov [ecx+0x08], edx
    c.esp = c.esp + 0xCu;  // 00322D01 add esp, 0x0C
    return Ret(c);  // 00322D04 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00322C70) { decomp::exact::UIQuad_GetVertexExtent(ctx); }

// ecx the text, the spacing on the stack (ret 4)
DECOMP_FUNC(0030F880) {
    ctx.eax = decomp::UIText_SetLineSpacing(ctx.ecx, int32_t(decomp::Arg(ctx, 0)));
    ctx.esp += 4 + 4;
}

// the line in ecx
DECOMP_FUNC(003158D0) {
    ctx.eax = decomp::UITextLine_Construct(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// ecx the text; the height on the x87 stack
namespace decomp::exact {
static void UIText_GetLineHeight(X86Context& c) {
    c.eax = R32(c.ecx + 0x1Cu);  // 00321030 mov eax, [ecx+0x1C]
    c.esp = c.esp - 0x8u;  // 00321033 sub esp, 0x08
    if (c.eax != 0) {  // 00321038 jz 0x0032103F
        c.edx = c.eax + 0x6u;  // 0032103A lea edx, [eax+0x06]
        goto loc_00321041;  // 0032103D jmp 0x00321041
    }
    c.edx = 0u;  // 0032103F xor edx, edx
loc_00321041:
    c.eax = R32(c.ecx + 0x18u);  // 00321041 mov eax, [ecx+0x18]
    if (c.eax == 0x7u) goto loc_00321057;  // 00321047 jz 0x00321057
    if (c.eax == 0x8u) goto loc_00321057;  // 0032104C jz 0x00321057
    c.eax = R32(c.eax * 4 + 0x95F8D4u);  // 0032104E mov eax, [eax*4+0x95F8D4]
    goto loc_00321059;  // 00321055 jmp 0x00321059
loc_00321057:
    c.eax = 0u;  // 00321057 xor eax, eax
loc_00321059:
    Push(c, c.esi);  // 00321059 push esi
    c.esi = R32(c.ecx + 0x3Cu);  // 0032105A mov esi, [ecx+0x3C]
    c.ecx = R32(c.ecx + 0x38u);  // 0032105D mov ecx, [ecx+0x38]
    Push(c, c.esi);  // 00321060 push esi
    Push(c, c.ecx);  // 00321061 push ecx
    c.ecx = c.esp + 0xCu;  // 00321062 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00321066 push ecx
    c.ecx = c.esp + 0x14u;  // 00321067 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0032106B push ecx
    Push(c, c.edx);  // 0032106C push edx
    Push(c, c.eax);  // 0032106D push eax
    CallAt(c, 0x00065F00, 0x00321073);  // 0032106E call 0x00065F00
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00321073 fild [esp+0x1C]
    c.edx = R32(c.esp + 0x1Cu);  // 00321077 mov edx, [esp+0x1C]
    c.esp = c.esp + 0x18u;  // 0032107B add esp, 0x18
    if (int32_t(c.edx) < 0) {  // 00321080 jnl 0x00321088
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00321082 fadd [0x0083EB2C]
    }
    c.esi = Pop(c);  // 00321088 pop esi
    c.esp = c.esp + 0x8u;  // 00321089 add esp, 0x08
    return Ret(c);  // 0032108C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00321030) { decomp::exact::UIText_GetLineHeight(ctx); }

// the quad in ecx, the out in eax
DECOMP_FUNC(00317240) {
    decomp::UIQuad_GetMaxUV(ctx.ecx, ctx.eax);
    ctx.ecx = ctx.eax;
    decomp::ReturnCdecl(ctx);
}

// the picture in esi, the name on the stack (ret 4)
DECOMP_FUNC(00317050) {
    ctx.eax = decomp::UIPicture_Init(ctx.esi, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the picture in ecx, the name in eax
DECOMP_FUNC(00321830) {
    ctx.eax = decomp::UIWorldPicture_Construct(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the picture in ecx
namespace decomp::exact {
// a world picture placed on screen: its world position (+0x40: x, y, z) projected (nglProjectPointCopy, from a copy
// (x, y, z, x) into it, both in the game's 16-aligned frame) and the screen x and y set through vtable +0x8c. eax
// the set's
static void UIWorldPicture_UpdateScreenPos(X86Context& c) {
    Push(c, c.ebp);  // 0032C190 push ebp
    c.ebp = c.esp;  // 0032C191 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0032C193 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2Cu;  // 0032C196 sub esp, 0x2C
    Push(c, c.esi);  // 0032C199 push esi
    c.esi = c.ecx;  // 0032C19A mov esi, ecx
    LoadSS(c, 1, R32(c.esi + 0x48u));  // 0032C19C movss xmm1, dword ptr [esi+0x48]
    LoadSS(c, 0, R32(c.esi + 0x40u));  // 0032C1A1 movss xmm0, dword ptr [esi+0x40]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0032C1A6 movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.esi + 0x44u));  // 0032C1AC movss xmm1, dword ptr [esi+0x44]
    c.eax = c.esp + 0x20u;  // 0032C1B1 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0032C1B5 push eax
    c.ecx = c.esp + 0x14u;  // 0032C1B6 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0032C1BA movss [esp+0x20], xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0032C1C0 movss [esp+0x18], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0032C1C6 movss [esp+0x14], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0032C1CC movaps xmm0, [esp+0x14]
    Push(c, c.ecx);  // 0032C1D1 push ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0032C1D2 movaps [esp+0x28], xmm0
    CallAt(c, 0x00062DB0, 0x0032C1DC);  // 0032C1D7 call 0x00062DB0
    c.eax = R32(c.esp + 0x1Cu);  // 0032C1DC mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x18u);  // 0032C1E0 mov ecx, [esp+0x18]
    c.edx = R32(c.esi);  // 0032C1E4 mov edx, [esi]
    c.esp = c.esp + 0x8u;  // 0032C1E6 add esp, 0x08
    Push(c, c.eax);  // 0032C1E9 push eax
    Push(c, c.ecx);  // 0032C1EA push ecx
    c.ecx = c.esi;  // 0032C1EB mov ecx, esi
    CallAt(c, R32(c.edx + 0x8Cu), 0x0032C1F3);  // 0032C1ED call [edx+0x8C]
    c.esi = Pop(c);  // 0032C1F3 pop esi
    c.esp = c.ebp;  // 0032C1F4 mov esp, ebp
    c.ebp = Pop(c);  // 0032C1F6 pop ebp
    return Ret(c);  // 0032C1F7 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0032C190) { decomp::exact::UIWorldPicture_UpdateScreenPos(ctx); }

// the element in ecx, dt on the stack (ret 4)
DECOMP_FUNC(00315E70) {
    ctx.eax = decomp::UIElement_UpdateFade(ctx.ecx, decomp::ArgF(ctx, 0));
    ctx.esp += 4 + 4;
}

// the picture in edx, wide in al, the centre in xmm0
DECOMP_FUNC(003166A0) {
    ctx.eax = decomp::UIPicture_ScaleXForAspect(ctx.edx, (ctx.eax & 0xFF) != 0, ctx.xmm[0].f[0]);
    decomp::ReturnCdecl(ctx);
}

// the picture in ecx, the colour on the stack (ret 4)
DECOMP_FUNC(00321940) {
    ctx.eax = decomp::UIPicture_SetColorRGB(ctx.ecx, decomp::Arg(ctx, 0), ctx.esp + 4);
    ctx.esp += 4 + 4;
}

// the picture in ecx, the alpha on the stack (ret 4)
namespace decomp::exact {
// every vertex of every quad of a picture given an alpha (times 255 (0x83eb8c) at the game's precision, truncated by
// _ftol) over its own colour. eax the quad count
static void UIPicture_SetAlpha(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00321890 sub esp, 0x08
    Push(c, c.edi);  // 00321893 push edi
    c.edi = c.ecx;  // 00321894 mov edi, ecx
    c.eax = R32(c.edi + 0x28u);  // 00321896 mov eax, [edi+0x28]
    ua = c.eax;
    W32(c.esp + 0x8u, c.edi);  // 0032189B mov [esp+0x08], edi
    W32(c.esp + 0x4u, 0x0u);  // 0032189F mov dword ptr [esp+0x04], 0x00
    if (int32_t(ua) == 0) goto loc_0032192D;  // 003218A7 jbe 0x0032192D
    x87_push(c, double(F(c.esp + 0x10u)));  // 003218AD fld [esp+0x10]
    Push(c, c.ebx);  // 003218B1 push ebx
    { uint32_t ea = (uint32_t)(0x83EB8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 003218B2 fmul [0x0083EB8C]
    Push(c, c.ebp);  // 003218B8 push ebp
    Push(c, c.esi);  // 003218B9 push esi
    CallAt(c, 0x001F0BF4, 0x003218BF);  // 003218BA call 0x001F0BF4
    c.ebp = (c.eax & 0xFF);  // 003218BF movzx ebp, al
    c.ebp = c.ebp << 8u;  // 003218C2 shl ebp, 0x08
loc_003218C5:
    c.ebx = 0u;  // 003218C5 xor ebx, ebx
    c.esi = 0x50u;  // 003218C7 mov esi, 0x50
    c.esp = c.esp;  // 003218CC lea esp, [esp]
loc_003218D0:
    c.eax = R32(c.edi + 0x20u);  // 003218D0 mov eax, [edi+0x20]
    c.ecx = R32(c.esp + 0x10u);  // 003218D3 mov ecx, [esp+0x10]
    c.edi = R32(c.eax + c.ecx * 4);  // 003218D7 mov edi, [eax+ecx*4]
    c.eax = R32(c.esi + c.edi * 1);  // 003218DA mov eax, [esi+edi*1]
    c.edx = c.eax;  // 003218DD mov edx, eax
    c.edx = c.edx >> 16u;  // 003218DF shr edx, 0x10
    c.edx = (c.edx & 0xFF);  // 003218E2 movzx edx, dl
    c.ecx = c.eax;  // 003218E5 mov ecx, eax
    c.edx = c.edx | c.ebp;  // 003218E7 or edx, ebp
    c.ecx = c.ecx >> 8u;  // 003218E9 shr ecx, 0x08
    c.edx = c.edx << 8u;  // 003218EC shl edx, 0x08
    c.ecx = (c.ecx & 0xFF);  // 003218EF movzx ecx, cl
    c.edx = c.edx | c.ecx;  // 003218F2 or edx, ecx
    c.eax = (c.eax & 0xFF);  // 003218F4 movzx eax, al
    c.edx = c.edx << 8u;  // 003218F7 shl edx, 0x08
    c.edx = c.edx | c.eax;  // 003218FA or edx, eax
    Push(c, c.edx);  // 003218FC push edx
    Push(c, c.ebx);  // 003218FD push ebx
    c.edi = c.edi + 0x40u;  // 003218FE add edi, 0x40
    Push(c, c.edi);  // 00321901 push edi
    CallAt(c, 0x0005DF90, 0x00321907);  // 00321902 call 0x0005DF90
    c.edi = R32(c.esp + 0x20u);  // 00321907 mov edi, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 0032190B add esp, 0x0C
    c.esi = c.esi + 0x14u;  // 0032190E add esi, 0x14
    c.ebx = c.ebx + 1u;  // 00321911 inc ebx
    if (int32_t(c.esi) < int32_t(0xA0u)) goto loc_003218D0;  // 00321918 jl 0x003218D0
    c.eax = R32(c.esp + 0x10u);  // 0032191A mov eax, [esp+0x10]
    c.ecx = R32(c.edi + 0x28u);  // 0032191E mov ecx, [edi+0x28]
    c.eax = c.eax + 1u;  // 00321921 inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 00321924 mov [esp+0x10], eax
    if (ua < ub) goto loc_003218C5;  // 00321928 jb 0x003218C5
    c.esi = Pop(c);  // 0032192A pop esi
    c.ebp = Pop(c);  // 0032192B pop ebp
    c.ebx = Pop(c);  // 0032192C pop ebx
loc_0032192D:
    c.edi = Pop(c);  // 0032192D pop edi
    c.esp = c.esp + 0x8u;  // 0032192E add esp, 0x08
    return Ret(c, 0x4);  // 00321931 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00321890) { decomp::exact::UIPicture_SetAlpha(ctx); }

// the out in ecx, the two colours on the stack
DECOMP_FUNC(00316E20) {
    ctx.eax = decomp::Color_Modulate(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}
namespace decomp {
namespace {

constexpr uint32_t X86Context::*kRegEax = &X86Context::eax;
constexpr uint32_t X86Context::*kRegEcx = &X86Context::ecx;
constexpr uint32_t X86Context::*kRegEdx = &X86Context::edx;

// a virtual method of an element (thiscall), the vtable in the register the game loads it into
uint32_t Virtual(uint32_t object, uint32_t slot, uint32_t X86Context::*vtable_reg, std::initializer_list<uint32_t> args,
                 std::initializer_list<RegArg> more = {}) {
    X86Context& c = *t_ctx;
    const uint32_t vtable = at<uint32_t>(object, 0);
    const uint32_t saved_eax = c.eax, saved_edx = c.edx;
    for (const RegArg& r : more) c.*r.reg = r.value;
    const uint32_t eax = c.eax, edx = c.edx;
    const uint32_t result = CallRegs(at<uint32_t>(vtable, slot),
                                     {{kRegEcx, object}, {kRegEax, vtable_reg == kRegEax ? vtable : eax},
                                      {kRegEdx, vtable_reg == kRegEdx ? vtable : edx}},
                                     args);
    c.eax = saved_eax, c.edx = saved_edx;
    return result;
}

// a method that leaves its float result on the x87 stack, taken as the game's fstp to a float takes it
float VirtualFloat(uint32_t object, uint32_t slot, uint32_t X86Context::*vtable_reg) {
    X86Context& ctx = *t_ctx;
    Virtual(object, slot, vtable_reg, {});
    const float v = float(X87_ST(0));
    x87_pop(ctx);
    return v;
}

// UIText_ScrollBy: a scrolling text (+0x94 set) moved by delta: its offset (+0x90) clamped between minus the text's
// height (its line count +0x78 times the line height +0x6c, less the box height +0x84 and at least it, or plus twice
// the box height when it wraps, +0x95) and 0 (the box height when it wraps); the lines moved by the change (vtable
// +0x70: 0, dy); the first (+0x88) and last (+0x8c) visible lines worked out again. eax the first line, or the flag
uint32_t UIText_ScrollBy(uint32_t text, float delta, uint32_t eax) {
    if (at<uint8_t>(text, 0x94) == 0) return eax & ~0xFFu;
    const float old = at<float>(text, 0x90);
    const bool wrap = at<uint8_t>(text, 0x95) != 0;
    const float pos = delta + old;
    at<float>(text, 0x90) = pos;
    float height = float(at<int32_t>(text, 0x78)) * at<float>(text, 0x6C);
    const int32_t box = at<int32_t>(text, 0x84);
    if (wrap) {
        const float twice = float(Wrap(uint32_t(box) * 2));
        height = height + twice;
    } else {
        const float b = float(box);
        height = height - b;
        if (b > height) height = b;
    }
    const float top = wrap ? float(box) : 0.0f;
    if (pos > top) at<float>(text, 0x90) = top;
    const float bottom = 0.0f - height;
    if (bottom > at<float>(text, 0x90)) at<float>(text, 0x90) = bottom;
    const float moved = at<float>(text, 0x90) - old;
    Virtual(text, 0x70, kRegEax, {0, Bits(moved)});
    const float one = g(0x0083EB20);
    const float inv = one / at<float>(text, 0x6C);
    const float scrolled = inv * at<float>(text, 0x90);
    const int32_t first = sse_cvtt(0.0f - scrolled);
    float last = float(at<int32_t>(text, 0x84)) * inv;
    last = last + float(first);
    last = last + one;
    at<int32_t>(text, 0x88) = first;
    at<int32_t>(text, 0x8C) = sse_cvtt(last);
    return uint32_t(first);
}

// UITextBase_ApplyAlignOffset: a point (x and y pointers) moved by the text's size for its alignment: by the whole
// width (vtable +0xd0) when right aligned (flag 0x20, vtable +0xd8), by half of it (0x83eb24) unless left aligned
// (0x10); the same for y by the height (vtable +0xd4) with 0x80 and 0x40. The script string passed by value (its
// argument slot) released at the end. eax the release's
uint32_t UITextBase_ApplyAlignOffset(uint32_t text, uint32_t x, uint32_t y, uint32_t string_slot) {
    const float height = VirtualFloat(text, 0xD4, kRegEax);
    const float width = VirtualFloat(text, 0xD0, kRegEdx);
    if (Virtual(text, 0xD8, kRegEax, {0x20}) & 0xFF) {
        at<float>(x, 0) = at<float>(x, 0) - width;
    } else if (!(Virtual(text, 0xD8, kRegEdx, {0x10}) & 0xFF)) {
        const float half = width * g(0x0083EB24);
        at<float>(x, 0) = at<float>(x, 0) - half;
    }
    if (Virtual(text, 0xD8, kRegEax, {0x80}) & 0xFF) {
        at<float>(y, 0) = at<float>(y, 0) - height;
    } else if (!(Virtual(text, 0xD8, kRegEdx, {0x40}) & 0xFF)) {
        const float half = height * g(0x0083EB24);
        at<float>(y, 0) = at<float>(y, 0) - half;
    }
    return CallRegs(kStringRelease, {{kRegEcx, string_slot}}, {});
}

// UIPicture_SetVertexScaledAlpha: every vertex of every quad given the alpha scale times its own alpha (the quad's
// +0x30, one float per vertex) times 255 (0x83eb8c) at the x87's precision, truncated by _ftol, over its colour.
// The game's frame at its depth for the call (entry the esp at entry). eax the quad count reached, or 0
uint32_t UIPicture_SetVertexScaledAlpha(uint32_t picture, float scale, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    uint32_t i = 0;
    if (!at<uint32_t>(picture, 0x28)) return 0;
    do {
        for (uint32_t v = 0; v < 4; v++) {
            const uint32_t quad = at<uint32_t>(at<uint32_t>(picture, 0x20), i * 4);
            const uint32_t color = at<uint32_t>(quad, 0x50 + v * 0x14);
            double a = X87(double(scale) * double(at<float>(quad, 0x30 + v * 4)));
            a = X87(a * double(g(0x0083EB8C)));
            x87_push(ctx, a);
            ctx.esp = entry - 0x20;
            const uint32_t alpha = Call(kFtol, {}) & 0xFF;
            ctx.esp = entry;
            Call(kSetQuadVertexColor, {quad + 0x40, v, (alpha << 24) | (color & 0xFFFFFF)});
        }
        i++;
    } while (i < at<uint32_t>(picture, 0x28));
    return i;
}

// UIPicture_ResetTransform: every quad's four vertices put back at their own positions (the quad's first 12 bytes per
// vertex: x, y), the centre (+0x14) set to the middle of the picture's bounds (UIPicture_GetBoundsMin and Max: min +
// (max - min) * 0.5, 0x83eb24), the scale (+0x34, +0x38) to 1 (0x83eb20) and the rotation (+0x30) to 0. eax the
// centre's address
uint32_t UIPicture_ResetTransform(uint32_t picture) {
    for (uint32_t i = 0; i < at<uint32_t>(picture, 0x28); i++) {
        const uint32_t quad = at<uint32_t>(at<uint32_t>(picture, 0x20), i * 4);
        for (uint32_t v = 0; v < 4; v++)
            Call(kSetQuadVertexPos, {quad + 0x40, v, at<uint32_t>(quad, v * 0xC), at<uint32_t>(quad, v * 0xC + 4)});
    }
    GuestArray<float, 8> buf({});
    const uint32_t lo = buf.addr(), hi = buf.addr() + 0x10;
    CallReg(kRegEax, picture, 0x0032C200, {lo});
    CallReg(kRegEax, picture, 0x0032C430, {hi});
    const float half = g(0x0083EB24);
    float c[3];
    for (uint32_t k = 0; k < 3; k++) {
        const float a = at<float>(lo, k * 4);
        float d = at<float>(hi, k * 4) - a;
        d = d * half;
        c[k] = d + a;
    }
    at<float>(picture, 0x14) = c[0];
    at<float>(picture, 0x34) = g(0x0083EB20);
    at<float>(picture, 0x38) = g(0x0083EB20);
    at<float>(picture, 0x18) = c[1];
    at<float>(picture, 0x30) = 0.0f;
    at<float>(picture, 0x1C) = c[2];
    return picture + 0x14;
}


// UIPicture_SetTransform: every quad placed by the parent's matrix (0x332b90: ecx the matrix, the quad and the
// relative flag on the stack, xmm2 the picture's depth +8), then the alpha (vtable +0x7c) its own (+4) times the
// parent's when relative (flag bit 0 of +0x10), else the parent's; the flag's bit 0 set afterwards. eax the alpha
// call's with its low byte the new flags
uint32_t UIPicture_SetTransform(uint32_t picture, uint32_t m, float alpha) {
    X86Context& ctx = *t_ctx;
    for (uint32_t i = 0; i < at<uint32_t>(picture, 0x28); i++) {
        const uint32_t quad = at<uint32_t>(at<uint32_t>(picture, 0x20), i * 4);
        ctx.xmm[2] = {};
        ctx.xmm[2].f[0] = at<float>(picture, 8);
        CallRegs(0x00332B90, {{kRegEcx, m}, {kRegEdx, quad}, {kRegEax, at<uint8_t>(picture, 0x10) & 1u}},
                 {quad, at<uint8_t>(picture, 0x10) & 1u});
    }
    uint32_t eax;
    if (at<uint8_t>(picture, 0x10) & 1) {
        const float a = at<float>(picture, 4) * alpha;
        eax = Virtual(picture, 0x7C, kRegEax, {Bits(a)});
    } else {
        eax = Virtual(picture, 0x7C, kRegEdx, {Bits(alpha)}, {{kRegEax, Bits(alpha)}});
    }
    const uint8_t flags = at<uint8_t>(picture, 0x10) | 1;
    at<uint8_t>(picture, 0x10) = flags;
    return (eax & ~0xFFu) | flags;
}

}  // namespace
}  // namespace

// thiscall: the text in ecx, the delta on the stack (ret 4)
DECOMP_FUNC(0030F730) {
    ctx.eax = decomp::UIText_ScrollBy(ctx.ecx, decomp::ArgF(ctx, 0), ctx.eax);
    ctx.esp += 4 + 4;
}

// thiscall: the text in ecx; x, y and the string (by value) on the stack (ret 0xc)
DECOMP_FUNC(0030FA60) {
    ctx.eax = decomp::UITextBase_ApplyAlignOffset(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp + 12);
    ctx.esp += 4 + 12;
}

// thiscall: the picture in ecx, the scale on the stack (ret 4)
DECOMP_FUNC(0032CAD0) {
    ctx.eax = decomp::UIPicture_SetVertexScaledAlpha(ctx.ecx, decomp::ArgF(ctx, 0), ctx.esp);
    ctx.esp += 4 + 4;
}

// thiscall: the picture in ecx
DECOMP_FUNC(0032C660) {
    ctx.eax = decomp::UIPicture_ResetTransform(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// thiscall: the text in ecx; the matrix and the alpha on the stack (ret 8)
namespace decomp::exact {
// UITextBase_SetTransform: a text placed by a parent's matrix (m) and alpha. Relative (flag bit 0 of +0x10): its
// position (+0x2c, +0x30) moved by the matrix's translation (m +0x30, +0x34), its scale (+0x38, +0x3c) times the
// matrix's (m +0, +0x14), its alpha (vtable +0x88) its own (+4) times the parent's. Else its position the matrix's
// translation plus its base (+0x20, +0x24), its scale the matrix's times its base scale (+0x44, +0x48), its alpha the
// parent's
static void UITextBase_SetTransform(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0032BC00 push ebp
    c.ebp = c.esp;  // 0032BC01 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0032BC03 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 0032BC06 sub esp, 0x10
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x10u)));  // 0032BC09 mov dl, byte ptr [ecx+0x10]
    SetLow8(c.edx, (c.edx & 0xFF) & 0x1u);  // 0032BC0C and dl, 0x01
    ua = (c.edx & 0xFF);
    c.eax = R32(c.ebp + 0x8u);  // 0032BC0F mov eax, [ebp+0x08]
    if (ua != 0) {  // 0032BC12 jz 0x0032BC2F
        LoadSS(c, 0, R32(c.eax + 0x30u));  // 0032BC14 movss xmm0, dword ptr [eax+0x30]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x2Cu);  // 0032BC19 addss xmm0, [ecx+0x2C]
        W32(c.ecx + 0x2Cu, c.xmm[0].u[0]);  // 0032BC1E movss [ecx+0x2C], xmm0
        LoadSS(c, 0, R32(c.eax + 0x34u));  // 0032BC23 movss xmm0, dword ptr [eax+0x34]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x30u);  // 0032BC28 addss xmm0, [ecx+0x30]
        goto loc_0032BC6E;  // 0032BC2D jmp 0x0032BC6E
    }
    LoadSS(c, 0, R32(c.ecx + 0x20u));  // 0032BC2F movss xmm0, dword ptr [ecx+0x20]
    { uint32_t ea = (uint32_t)(c.eax + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0032BC34 movaps xmm1, [eax+0x30]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0032BC38 shufps xmm0, xmm0, 0x00
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 0032BC3C addss xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0032BC40 movaps [esp], xmm1
    LoadSS(c, 0, R32(c.esp));  // 0032BC44 movss xmm0, dword ptr [esp]
    W32(c.ecx + 0x2Cu, c.xmm[0].u[0]);  // 0032BC49 movss [ecx+0x2C], xmm0
    { uint32_t ea = (uint32_t)(c.eax + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0032BC4E movaps xmm0, [eax+0x30]
    c.xmm[1] = c.xmm[0];  // 0032BC52 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0032BC55 shufps xmm1, xmm0, 0x55
    LoadSS(c, 0, R32(c.ecx + 0x24u));  // 0032BC59 movss xmm0, dword ptr [ecx+0x24]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0032BC5E shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0032BC62 addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0032BC65 movaps [esp], xmm0
    LoadSS(c, 0, R32(c.esp));  // 0032BC69 movss xmm0, dword ptr [esp]
loc_0032BC6E:
    ua = (c.edx & 0xFF);
    W32(c.ecx + 0x30u, c.xmm[0].u[0]);  // 0032BC70 movss [ecx+0x30], xmm0
    if (ua != 0) {  // 0032BC75 jz 0x0032BCB2
        LoadSS(c, 0, R32(c.eax));  // 0032BC77 movss xmm0, dword ptr [eax]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x38u);  // 0032BC7B mulss xmm0, [ecx+0x38]
        W32(c.ecx + 0x38u, c.xmm[0].u[0]);  // 0032BC80 movss [ecx+0x38], xmm0
        LoadSS(c, 0, R32(c.eax + 0x14u));  // 0032BC85 movss xmm0, dword ptr [eax+0x14]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x3Cu);  // 0032BC8A mulss xmm0, [ecx+0x3C]
        c.eax = R32(c.ecx);  // 0032BC8F mov eax, [ecx]
        W32(c.ecx + 0x3Cu, c.xmm[0].u[0]);  // 0032BC91 movss [ecx+0x3C], xmm0
        LoadSS(c, 0, R32(c.ecx + 0x4u));  // 0032BC96 movss xmm0, dword ptr [ecx+0x04]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebp + 0xCu);  // 0032BC9B mulss xmm0, [ebp+0x0C]
        Push(c, c.ecx);  // 0032BCA0 push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 0032BCA1 movss [esp], xmm0
        CallAt(c, R32(c.eax + 0x88u), 0x0032BCAC);  // 0032BCA6 call [eax+0x88]
        c.esp = c.ebp;  // 0032BCAC mov esp, ebp
        c.ebp = Pop(c);  // 0032BCAE pop ebp
        return Ret(c, 0x8);  // 0032BCAF ret 0x08
    }
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0032BCB2 movaps xmm1, [eax]
    LoadSS(c, 0, R32(c.ecx + 0x44u));  // 0032BCB5 movss xmm0, dword ptr [ecx+0x44]
    c.edx = R32(c.ecx);  // 0032BCBA mov edx, [ecx]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0032BCBC shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0032BCC0 mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0032BCC3 movaps [esp], xmm1
    LoadSS(c, 0, R32(c.esp));  // 0032BCC7 movss xmm0, dword ptr [esp]
    W32(c.ecx + 0x38u, c.xmm[0].u[0]);  // 0032BCCC movss [ecx+0x38], xmm0
    { uint32_t ea = (uint32_t)(c.eax + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0032BCD1 movaps xmm1, [eax+0x10]
    LoadSS(c, 0, R32(c.ecx + 0x48u));  // 0032BCD5 movss xmm0, dword ptr [ecx+0x48]
    c.eax = R32(c.ebp + 0xCu);  // 0032BCDA mov eax, [ebp+0x0C]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0032BCDD shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0032BCE1 mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0032BCE4 movaps [esp], xmm1
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 0032BCE8 movss xmm0, dword ptr [esp+0x04]
    Push(c, c.eax);  // 0032BCEE push eax
    W32(c.ecx + 0x3Cu, c.xmm[0].u[0]);  // 0032BCEF movss [ecx+0x3C], xmm0
    CallAt(c, R32(c.edx + 0x88u), 0x0032BCFA);  // 0032BCF4 call [edx+0x88]
    c.esp = c.ebp;  // 0032BCFA mov esp, ebp
    c.ebp = Pop(c);  // 0032BCFC pop ebp
    return Ret(c, 0x8);  // 0032BCFD ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(0032BC00) { decomp::exact::UITextBase_SetTransform(ctx); }

// thiscall: the picture in ecx; the matrix and the alpha on the stack (ret 8)
DECOMP_FUNC(00337460) {
    ctx.eax = decomp::UIPicture_SetTransform(ctx.ecx, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1));
    ctx.esp += 4 + 8;
}

// thiscall: the text in ecx; the matrix and the alpha on the stack (ret 8)
namespace decomp::exact {
// UIText_SetTransform: as UITextBase_SetTransform for a text of lines, its y scale the matrix's with the sign flipped
// (0x82e0b4): relative (flag bit 0 of +0x10), its position moved and its scale multiplied; else its position the
// matrix's translation plus its base (+0x20, +0x24) and its scale the matrix's (z 0); its line height (+0x6c) its
// spacing (+0x68) times the y scale, the alpha set (vtable +0x88) and the lines laid out again (UIText_LayoutLines,
// esi the text). eax the layout's
static void UIText_SetTransform(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0032AF10 push ebp
    c.ebp = c.esp;  // 0032AF11 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0032AF13 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x38u;  // 0032AF16 sub esp, 0x38
    c.eax = R32(c.ebp + 0x8u);  // 0032AF19 mov eax, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.eax + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0032AF1C movaps xmm0, [eax+0x30]
    Push(c, c.esi);  // 0032AF20 push esi
    c.esi = c.ecx;  // 0032AF21 mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x10u)));  // 0032AF23 mov cl, byte ptr [esi+0x10]
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x1u);  // 0032AF26 and cl, 0x01
    ua = (c.ecx & 0xFF);
    c.xmm[1] = c.xmm[0];  // 0032AF29 movaps xmm1, xmm0
    Push(c, c.edi);  // 0032AF2C push edi
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0032AF2D shufps xmm1, xmm0, 0x55
    if (ua != 0) {  // 0032AF31 jz 0x0032AF92
        LoadSS(c, 0, R32(c.esi + 0x30u));  // 0032AF33 movss xmm0, dword ptr [esi+0x30]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0032AF38 shufps xmm0, xmm0, 0x00
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0032AF3C addps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.eax + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0032AF3F movaps xmm1, [eax+0x30]
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0032AF43 movaps [esp+0x20], xmm0
        LoadSS(c, 0, R32(c.esi + 0x2Cu));  // 0032AF48 movss xmm0, dword ptr [esi+0x2C]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0032AF4D shufps xmm0, xmm0, 0x00
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 0032AF51 addss xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0032AF55 movaps [esp+0x10], xmm1
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 0032AF5A movss xmm0, dword ptr [esp+0x10]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0032AF60 movss [esp+0x10], xmm0
        c.edx = R32(c.esp + 0x10u);  // 0032AF66 mov edx, [esp+0x10]
        LoadSS(c, 0, R32(c.esp + 0x20u));  // 0032AF6A movss xmm0, dword ptr [esp+0x20]
        W32(c.esi + 0x2Cu, c.edx);  // 0032AF70 mov [esi+0x2C], edx
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0032AF73 movss [esp+0x14], xmm0
        c.edx = R32(c.esp + 0x14u);  // 0032AF79 mov edx, [esp+0x14]
        c.xmm[0] = X86Xmm{};  // 0032AF7D xorps xmm0, xmm0
        W32(c.esi + 0x30u, c.edx);  // 0032AF80 mov [esi+0x30], edx
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0032AF83 movss [esp+0x18], xmm0
        c.edx = R32(c.esp + 0x18u);  // 0032AF89 mov edx, [esp+0x18]
        W32(c.esi + 0x34u, c.edx);  // 0032AF8D mov [esi+0x34], edx
        goto loc_0032AFF1;  // 0032AF90 jmp 0x0032AFF1
    }
    LoadSS(c, 0, R32(c.esi + 0x24u));  // 0032AF92 movss xmm0, dword ptr [esi+0x24]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0032AF97 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0032AF9B addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.eax + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0032AF9E movaps xmm1, [eax+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0032AFA2 movaps [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esi + 0x20u));  // 0032AFA7 movss xmm0, dword ptr [esi+0x20]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0032AFAC shufps xmm0, xmm0, 0x00
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 0032AFB0 addss xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0032AFB4 movaps [esp+0x20], xmm1
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0032AFB9 movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0032AFBF movss [esp+0x10], xmm0
    c.edi = R32(c.esp + 0x10u);  // 0032AFC5 mov edi, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0032AFC9 movss xmm0, dword ptr [esp+0x30]
    c.edx = c.esi + 0x2Cu;  // 0032AFCF lea edx, [esi+0x2C]
    W32(c.edx, c.edi);  // 0032AFD2 mov [edx], edi
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0032AFD4 movss [esp+0x14], xmm0
    c.edi = R32(c.esp + 0x14u);  // 0032AFDA mov edi, [esp+0x14]
    c.xmm[0] = X86Xmm{};  // 0032AFDE xorps xmm0, xmm0
    W32(c.edx + 0x4u, c.edi);  // 0032AFE1 mov [edx+0x04], edi
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0032AFE4 movss [esp+0x18], xmm0
    c.edi = R32(c.esp + 0x18u);  // 0032AFEA mov edi, [esp+0x18]
    W32(c.edx + 0x8u, c.edi);  // 0032AFEE mov [edx+0x08], edi
loc_0032AFF1:
    if ((c.ecx & 0xFF) != 0) {  // 0032AFF3 jz 0x0032B028
        LoadSS(c, 0, R32(c.eax));  // 0032AFF5 movss xmm0, dword ptr [eax]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x38u);  // 0032AFF9 mulss xmm0, [esi+0x38]
        W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 0032AFFE movss [esi+0x38], xmm0
        { uint32_t ea = (uint32_t)(c.eax + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0032B003 movaps xmm0, [eax+0x10]
        { uint32_t ea = (uint32_t)(0x82E0B0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0032B007 movaps xmm1, [0x0082E0B0]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 0032B00E xorps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0032B011 movaps [esp+0x30], xmm1
        LoadSS(c, 0, R32(c.esp + 0x34u));  // 0032B016 movss xmm0, dword ptr [esp+0x34]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x3Cu);  // 0032B01C mulss xmm0, [esi+0x3C]
        W32(c.esi + 0x3Cu, c.xmm[0].u[0]);  // 0032B021 movss [esi+0x3C], xmm0
        goto loc_0032B06E;  // 0032B026 jmp 0x0032B06E
    }
    { uint32_t ea = (uint32_t)(c.eax + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0032B028 movaps xmm1, [eax+0x10]
    { uint32_t ea = (uint32_t)(0x82E0B0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0032B02C movaps xmm2, [0x0082E0B0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = a ^ b; } }  // 0032B033 xorps xmm2, xmm1
    LoadSS(c, 1, R32(c.eax));  // 0032B036 movss xmm1, dword ptr [eax]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 0032B03A movss [esp+0x10], xmm1
    c.edx = R32(c.esp + 0x10u);  // 0032B040 mov edx, [esp+0x10]
    c.eax = c.esi + 0x38u;  // 0032B044 lea eax, [esi+0x38]
    W32(c.eax, c.edx);  // 0032B047 mov [eax], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0032B049 movaps [esp+0x30], xmm2
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 0032B04E movss xmm1, dword ptr [esp+0x34]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0032B054 movss [esp+0x14], xmm1
    c.edx = R32(c.esp + 0x14u);  // 0032B05A mov edx, [esp+0x14]
    W32(c.eax + 0x4u, c.edx);  // 0032B05E mov [eax+0x04], edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0032B061 movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 0032B067 mov edx, [esp+0x18]
    W32(c.eax + 0x8u, c.edx);  // 0032B06B mov [eax+0x08], edx
loc_0032B06E:
    ua = (c.ecx & 0xFF);
    LoadSS(c, 0, R32(c.esi + 0x68u));  // 0032B070 movss xmm0, dword ptr [esi+0x68]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x3Cu);  // 0032B075 mulss xmm0, [esi+0x3C]
    W32(c.esi + 0x6Cu, c.xmm[0].u[0]);  // 0032B07A movss [esi+0x6C], xmm0
    if (ua != 0) {  // 0032B07F jz 0x0032B0A8
        LoadSS(c, 0, R32(c.esi + 0x4u));  // 0032B081 movss xmm0, dword ptr [esi+0x04]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebp + 0xCu);  // 0032B086 mulss xmm0, [ebp+0x0C]
        c.eax = R32(c.esi);  // 0032B08B mov eax, [esi]
        Push(c, c.ecx);  // 0032B08D push ecx
        c.ecx = c.esi;  // 0032B08E mov ecx, esi
        W32(c.esp, c.xmm[0].u[0]);  // 0032B090 movss [esp], xmm0
        CallAt(c, R32(c.eax + 0x88u), 0x0032B09B);  // 0032B095 call [eax+0x88]
        CallAt(c, 0x003202E0, 0x0032B0A0);  // 0032B09B call 0x003202E0
        c.edi = Pop(c);  // 0032B0A0 pop edi
        c.esi = Pop(c);  // 0032B0A1 pop esi
        c.esp = c.ebp;  // 0032B0A2 mov esp, ebp
        c.ebp = Pop(c);  // 0032B0A4 pop ebp
        return Ret(c, 0x8);  // 0032B0A5 ret 0x08
    }
    c.eax = R32(c.ebp + 0xCu);  // 0032B0A8 mov eax, [ebp+0x0C]
    c.edx = R32(c.esi);  // 0032B0AB mov edx, [esi]
    Push(c, c.eax);  // 0032B0AD push eax
    c.ecx = c.esi;  // 0032B0AE mov ecx, esi
    CallAt(c, R32(c.edx + 0x88u), 0x0032B0B6);  // 0032B0B0 call [edx+0x88]
    CallAt(c, 0x003202E0, 0x0032B0BB);  // 0032B0B6 call 0x003202E0
    c.edi = Pop(c);  // 0032B0BB pop edi
    c.esi = Pop(c);  // 0032B0BC pop esi
    c.esp = c.ebp;  // 0032B0BD mov esp, ebp
    c.ebp = Pop(c);  // 0032B0BF pop ebp
    return Ret(c, 0x8);  // 0032B0C0 ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(0032AF10) { decomp::exact::UIText_SetTransform(ctx); }
namespace decomp {
namespace {

// UIText_DrawLines (thiscall: the text; the first line and the end, ret 8): when the text is shown (its +0x30 method)
// the lines from first (at least 0) to end (at most the count +0x78) drawn, each but a hidden one (+0 type 8) or an
// empty one (its text +0x14 against "", 0x11d7c0) by UITextLine_Draw (0x320ce0, esi the line): the depth (the
// element's +0x28 method, on the x87 stack), the colour (+0x50, through 0x315cd0 when flag 8 of +0x5c is set; its
// alpha times the fade +4), the button colour +0x60, the scale +0x38, +0x3c, the button scale +0x64 and drop +0x70.
// The game keeps the line's offset (32 per line) and the lines left in its two argument slots, and the colours in its
// frame
uint32_t UIText_DrawLines(uint32_t text) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t first_slot = entry + 4, end_slot = entry + 8;
    const uint32_t colour_local = entry - 0x0C, alpha_local = entry - 8;
    ctx.esp = entry - 0x10;  // sub esp 0xc, push edi
    auto done = [&](uint32_t eax) {
        ctx.esp = entry;
        return eax;
    };
    uint32_t vtable = at<uint32_t>(text, 0);
    uint32_t eax = CallRegs(at<uint32_t>(vtable, 0x30), {{&X86Context::ecx, text}, {&X86Context::eax, vtable}, {&X86Context::edi, text}}, {});
    if ((eax & 0xFF) == 0) return done(eax);
    if (int32_t(kernel::R32(first_slot)) < 0) kernel::W32(first_slot, 0);
    eax = at<uint32_t>(text, 0x78);
    if (int32_t(kernel::R32(end_slot)) > int32_t(eax)) kernel::W32(end_slot, eax);
    const uint32_t base_colour = at<uint32_t>(text, 0x50);
    ctx.esp = entry - 0x14;  // push esi
    kernel::W32(colour_local, base_colour);
    if (at<uint8_t>(text, 0x5C) & 8) {
        const uint32_t p = CallRegs(0x00315CD0, {{&X86Context::eax, at<uint32_t>(text, 0x14)}, {&X86Context::ecx, base_colour},
                                                 {&X86Context::edx, base_colour}, {&X86Context::esi, alpha_local},
                                                 {&X86Context::edi, text}}, {base_colour});
        kernel::W32(colour_local, kernel::R32(p));
    }
    const uint32_t alpha = kernel::R32(colour_local) >> 24;
    kernel::W32(alpha_local, alpha);
    ctx.esp = entry - 0x1C;  // push ebx, ebp
    x87_push(ctx, X87(double(int32_t(alpha)) * double(at<float>(text, 4))));
    const uint32_t faded = CallRegs(kFtol, {{&X86Context::ecx, alpha}, {&X86Context::edi, text}}, {});
    const uint32_t colour = ((faded & 0xFF) << 24) | (kernel::R32(colour_local) & 0x00FFFFFFu);
    const uint32_t button = at<uint32_t>(text, 0x60);
    kernel::W32(alpha_local, button);
    const uint32_t first = kernel::R32(first_slot);
    eax = kernel::R32(end_slot);
    if (int32_t(first) >= int32_t(eax)) return done(eax);
    uint32_t offset = first << 5;
    uint32_t left = eax - first;
    kernel::W32(first_slot, offset);
    kernel::W32(end_slot, left);
    do {
        const uint32_t line = at<uint32_t>(text, 0x80) + offset;
        if (at<uint32_t>(line, 0) != 8) {
            const uint32_t same = CallRegs(0x0011D7C0, {{&X86Context::eax, line + 0x14}, {&X86Context::ecx, at<uint32_t>(line, 0)},
                                                        {&X86Context::ebx, colour}, {&X86Context::esi, offset},
                                                        {&X86Context::edi, text}, {&X86Context::ebp, button}},
                                           {line + 0x14, 0x0082DFEB});
            if ((same & 0xFF) == 0) {
                const uint32_t drop = at<uint32_t>(text, 0x70), scale = at<uint32_t>(text, 0x64);
                const uint32_t sy = at<uint32_t>(text, 0x3C), sx = at<uint32_t>(text, 0x38);
                ctx.esp = entry - 0x34;  // the six arguments of UITextLine_Draw pushed before the depth is read
                kernel::W32(entry - 0x20, drop);
                kernel::W32(entry - 0x24, scale);
                kernel::W32(entry - 0x28, sy);
                kernel::W32(entry - 0x2C, sx);
                kernel::W32(entry - 0x30, button);
                kernel::W32(entry - 0x34, colour);
                vtable = at<uint32_t>(text, 0);
                CallRegs(at<uint32_t>(vtable, 0x28), {{&X86Context::ecx, text}, {&X86Context::edx, vtable}, {&X86Context::eax, sy},
                                                       {&X86Context::ebx, colour}, {&X86Context::esi, offset},
                                                       {&X86Context::edi, text}, {&X86Context::ebp, button}}, {});
                const float depth = float(PopSt0());
                ctx.esp = entry - 0x1C;
                CallRegs(0x00320CE0, {{&X86Context::eax, kernel::R32(first_slot)}, {&X86Context::ebx, colour},
                                      {&X86Context::esi, at<uint32_t>(text, 0x80) + kernel::R32(first_slot)},
                                      {&X86Context::edi, text}, {&X86Context::ebp, button}},
                         {std::bit_cast<uint32_t>(depth), colour, button, sx, sy, scale, drop});
                offset = kernel::R32(first_slot);
            }
        }
        left = kernel::R32(end_slot) - 1;
        offset += 0x20;
        kernel::W32(first_slot, offset);
        kernel::W32(end_slot, left);
    } while (left != 0);
    return done(left);
}
}  // namespace
}  // namespace

// thiscall: the text in ecx; the first line and the end (ret 8)
DECOMP_FUNC(0032BAB0) {
    ctx.eax = decomp::UIText_DrawLines(ctx.ecx);
    ctx.esp += 4 + 8;
}

// ---- from fe_hud_r22.cpp ----
// Front end and HUD screen functions (agent 1, round 22): the HUD components' setups (use hint, tank icon, health),
// the led pulse and a component's show/hide, a profile slot made current, the save space check, a localized texture
// lookup, the tween of an element, the bonus viewer's close, the pause menu's resume, restart and reboot, and the
// screens' entry, exit, update, command and message functions around them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses (methods
// through their vtables, as the game does), and the branches are the game's.
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Profile_SelectSlot (00324E40): the profile slot ebx of the manager (stack argument, ret 4) made current: when the slot is in use (+0x11e7 + slot), its data (+0x11c0[slot] + 0x3cd, +0x11dc bytes) copied into the work buffer (+0x11bc, allocated by 0x42c30 when missing) twice (the second copy from the data's second half), its flag byte (+0x3cc) to +0x11e6, +0x11e5 set, +0x11e4 cleared and the slot kept at +0x11e0: 0; else -10 (0xfffffff6). The flag 0x8d50dd cleared either way
void Profile_SelectSlot(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00324E40 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 00324E41 mov ebp, [esp+0x08]
    SetLow8(c.eax, uint32_t(R8(c.ebx + c.ebp * 1 + 0x11E7u)));  // 00324E45 mov al, byte ptr [ebx+ebp*1+0x11E7]
    ua = (c.eax & 0xFF);
    W8(0x8D50DDu, uint8_t(0x0u));  // 00324E4E mov byte ptr [0x008D50DD], 0x00
    if (ua != 0) {  // 00324E55 jz 0x00324F20
        c.eax = R32(c.ebp + 0x11BCu);  // 00324E5B mov eax, [ebp+0x11BC]
        ua = c.eax;
        W8(c.ebp + 0x11E4u, uint8_t(0x0u));  // 00324E63 mov byte ptr [ebp+0x11E4], 0x00
        if (ua == 0) {  // 00324E6A jnz 0x00324E81
            c.eax = R32(c.ebp + 0x11DCu);  // 00324E6C mov eax, [ebp+0x11DC]
            Push(c, c.eax);  // 00324E72 push eax
            CallAt(c, 0x00042C30, 0x00324E78);  // 00324E73 call 0x00042C30
            c.esp = c.esp + 0x4u;  // 00324E78 add esp, 0x04
            W32(c.ebp + 0x11BCu, c.eax);  // 00324E7B mov [ebp+0x11BC], eax
        }
        c.eax = R32(c.ebp + c.ebx * 4 + 0x11C0u);  // 00324E81 mov eax, [ebp+ebx*4+0x11C0]
        SetLow8(c.ecx, uint32_t(R8(c.eax + 0x3CCu)));  // 00324E88 mov cl, byte ptr [eax+0x3CC]
        c.eax = R32(c.ebp + 0x11BCu);  // 00324E8E mov eax, [ebp+0x11BC]
        ua = c.eax;
        W8(c.ebp + 0x11E6u, uint8_t((c.ecx & 0xFF)));  // 00324E96 mov byte ptr [ebp+0x11E6], cl
        if (ua == 0) {  // 00324E9C jnz 0x00324EB3
            c.eax = R32(c.ebp + 0x11DCu);  // 00324E9E mov eax, [ebp+0x11DC]
            Push(c, c.eax);  // 00324EA4 push eax
            CallAt(c, 0x00042C30, 0x00324EAA);  // 00324EA5 call 0x00042C30
            c.esp = c.esp + 0x4u;  // 00324EAA add esp, 0x04
            W32(c.ebp + 0x11BCu, c.eax);  // 00324EAD mov [ebp+0x11BC], eax
        }
        c.ecx = R32(c.ebp + 0x11DCu);  // 00324EB3 mov ecx, [ebp+0x11DC]
        Push(c, c.esi);  // 00324EB9 push esi
        c.esi = R32(c.ebp + c.ebx * 4 + 0x11C0u);  // 00324EBA mov esi, [ebp+ebx*4+0x11C0]
        c.edx = c.ecx;  // 00324EC1 mov edx, ecx
        c.ecx = c.ecx >> 2u;  // 00324EC3 shr ecx, 0x02
        Push(c, c.edi);  // 00324EC6 push edi
        c.edi = R32(c.ebp + 0x11BCu);  // 00324EC7 mov edi, [ebp+0x11BC]
        c.esi = c.esi + 0x3CDu;  // 00324ECD add esi, 0x3CD
        x86_rep_movs(c, kernel::g_base, 4);  // 00324ED3 rep movsd
        c.ecx = c.edx;  // 00324ED5 mov ecx, edx
        c.ecx = c.ecx & 0x3u;  // 00324ED7 and ecx, 0x03
        x86_rep_movs(c, kernel::g_base, 1);  // 00324EDA rep movsb
        c.eax = R32(c.ebp + c.ebx * 4 + 0x11C0u);  // 00324EDC mov eax, [ebp+ebx*4+0x11C0]
        c.ecx = R32(c.ebp + 0x11DCu);  // 00324EE3 mov ecx, [ebp+0x11DC]
        c.edi = R32(c.ebp + 0x11BCu);  // 00324EE9 mov edi, [ebp+0x11BC]
        c.esi = c.ecx + c.eax * 1 + 0x3CDu;  // 00324EEF lea esi, [ecx+eax*1+0x3CD]
        c.edx = c.ecx;  // 00324EF6 mov edx, ecx
        c.ecx = c.ecx >> 2u;  // 00324EF8 shr ecx, 0x02
        x86_rep_movs(c, kernel::g_base, 4);  // 00324EFB rep movsd
        c.ecx = c.edx;  // 00324EFD mov ecx, edx
        c.ecx = c.ecx & 0x3u;  // 00324EFF and ecx, 0x03
        x86_rep_movs(c, kernel::g_base, 1);  // 00324F02 rep movsb
        c.edi = Pop(c);  // 00324F04 pop edi
        c.esi = Pop(c);  // 00324F05 pop esi
        W8(c.ebp + 0x11E5u, uint8_t(0x1u));  // 00324F06 mov byte ptr [ebp+0x11E5], 0x01
        W8(c.ebp + 0x11E4u, uint8_t(0x0u));  // 00324F0D mov byte ptr [ebp+0x11E4], 0x00
        W32(c.ebp + 0x11E0u, c.ebx);  // 00324F14 mov [ebp+0x11E0], ebx
        c.eax = 0u;  // 00324F1A xor eax, eax
        c.ebp = Pop(c);  // 00324F1C pop ebp
        return Ret(c, 0x4);  // 00324F1D ret 0x04
    }
    c.eax = 0xFFFFFFF6u;  // 00324F20 mov eax, 0xFFFFFFF6
    c.ebp = Pop(c);  // 00324F25 pop ebp
    return Ret(c, 0x4);  // 00324F26 ret 0x04
}

// FE_FindLocalizedTexture (00322B30): a texture by name (esi) for the game's language (0x95f5dc: 1 de_, 2 fr_, 3 es_, 4 it_, by the game's jump table; else no prefix): the prefixed name made with sprintf("%s%s") into a frame string (0x11060) and found (nglFindTexture 0x63530); not found, the plain name
void FE_FindLocalizedTexture(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x95F5DCu);  // 00322B30 mov ecx, [0x0095F5DC]
    c.esp = c.esp - 0x120u;  // 00322B36 sub esp, 0x120
    c.ecx = c.ecx - 1u;  // 00322B3C dec ecx
    ua = c.ecx; ub = 0x3u;
    c.eax = 0x82DFEBu;  // 00322B40 mov eax, 0x82DFEB
    if (ua > ub) goto loc_00322B68;  // 00322B45 jnbe 0x00322B68
    // 00322B47 jmp [ecx*4+0x322BB8]: the game's table of the four prefixes
    switch (R32(c.ecx * 4 + 0x322BB8u)) {
        case 0x322B4Eu: c.eax = 0x82D814u; break;  // 00322B4E mov eax, 0x82D814
        case 0x322B55u: c.eax = 0x82D810u; break;  // 00322B55 mov eax, 0x82D810
        case 0x322B5Cu: c.eax = 0x82D80Cu; break;  // 00322B5C mov eax, 0x82D80C
        case 0x322B63u: c.eax = 0x82D808u; break;  // 00322B63 mov eax, 0x82D808
        default: return Jump(c, R32(c.ecx * 4 + 0x322BB8u));
    }
loc_00322B68:
    Push(c, c.esi);  // 00322B68 push esi
    Push(c, c.eax);  // 00322B69 push eax
    c.eax = c.esp + 0x28u;  // 00322B6A lea eax, [esp+0x28]
    Push(c, 0x82D800u);  // 00322B6E push 0x82D800
    Push(c, c.eax);  // 00322B73 push eax
    CallAt(c, 0x001EE901, 0x00322B79);  // 00322B74 call 0x001EE901
    c.esp = c.esp + 0x10u;  // 00322B79 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 00322B7C lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00322B80 push ecx
    c.ecx = c.esp + 0x4u;  // 00322B81 lea ecx, [esp+0x04]
    CallAt(c, 0x00011060, 0x00322B8A);  // 00322B85 call 0x00011060
    c.edx = c.esp;  // 00322B8A lea edx, [esp]
    Push(c, c.edx);  // 00322B8D push edx
    CallAt(c, 0x00063530, 0x00322B93);  // 00322B8E call 0x00063530
    c.esp = c.esp + 0x4u;  // 00322B93 add esp, 0x04
    if (c.eax == 0) {  // 00322B98 jnz 0x00322BB0
        Push(c, c.esi);  // 00322B9A push esi
        c.ecx = c.esp + 0x4u;  // 00322B9B lea ecx, [esp+0x04]
        CallAt(c, 0x00011060, 0x00322BA4);  // 00322B9F call 0x00011060
        c.eax = c.esp;  // 00322BA4 lea eax, [esp]
        Push(c, c.eax);  // 00322BA7 push eax
        CallAt(c, 0x00063530, 0x00322BAD);  // 00322BA8 call 0x00063530
        c.esp = c.esp + 0x4u;  // 00322BAD add esp, 0x04
    }
    c.esp = c.esp + 0x120u;  // 00322BB0 add esp, 0x120
    return Ret(c);  // 00322BB6 ret
}

// UIElement_SetTween (003210F0): an element's (ecx) tween: +0x50 the first argument, flags +0x5c |= 9, and its 0x10-byte tween record (+0x14, made when missing: {second argument, 0, 0, third}) given the second argument at +0 and the third (a float) at +0xc (ret 0xc)
void UIElement_SetTween(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 003210F0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 003210F4 push esi
    c.esi = c.ecx;  // 003210F5 mov esi, ecx
    W32(c.esi + 0x50u, c.eax);  // 003210F7 mov [esi+0x50], eax
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x5Cu)));  // 003210FA mov dl, byte ptr [esi+0x5C]
    c.eax = R32(c.esi + 0x14u);  // 003210FD mov eax, [esi+0x14]
    SetLow8(c.edx, (c.edx & 0xFF) | 0x9u);  // 00321100 or dl, 0x09
    ua = c.eax;
    W8(c.esi + 0x5Cu, uint8_t((c.edx & 0xFF)));  // 00321105 mov byte ptr [esi+0x5C], dl
    if (ua == 0) {  // 00321108 jnz 0x00321146
        Push(c, 0x10u);  // 0032110A push 0x10
        CallAt(c, 0x00042C10, 0x00321111);  // 0032110C call 0x00042C10
        c.esp = c.esp + 0x4u;  // 00321111 add esp, 0x04
        if (c.eax != 0) {  // 00321116 jz 0x0032113D
            LoadSS(c, 0, R32(c.esp + 0x10u));  // 00321118 movss xmm0, dword ptr [esp+0x10]
            c.ecx = R32(c.esp + 0xCu);  // 0032111E mov ecx, [esp+0x0C]
            W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 00321122 movss [eax+0x0C], xmm0
            c.xmm[0] = X86Xmm{};  // 00321127 xorps xmm0, xmm0
            W32(c.eax, c.ecx);  // 0032112A mov [eax], ecx
            W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0032112C movss [eax+0x04], xmm0
            W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00321131 movss [eax+0x08], xmm0
            W32(c.esi + 0x14u, c.eax);  // 00321136 mov [esi+0x14], eax
            c.esi = Pop(c);  // 00321139 pop esi
            return Ret(c, 0xC);  // 0032113A ret 0x0C
        }
        c.eax = 0u;  // 0032113D xor eax, eax
        W32(c.esi + 0x14u, c.eax);  // 0032113F mov [esi+0x14], eax
        c.esi = Pop(c);  // 00321142 pop esi
        return Ret(c, 0xC);  // 00321143 ret 0x0C
    }
    c.edx = R32(c.esp + 0xCu);  // 00321146 mov edx, [esp+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0032114A movss xmm0, dword ptr [esp+0x10]
    W32(c.eax, c.edx);  // 00321150 mov [eax], edx
    c.eax = R32(c.esi + 0x14u);  // 00321152 mov eax, [esi+0x14]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 00321155 movss [eax+0x0C], xmm0
    c.esi = Pop(c);  // 0032115A pop esi
    return Ret(c, 0xC);  // 0032115B ret 0x0C
}

// UIScreen_UpdateFlash (0031F370): a screen's (ecx) update (dt on the stack, ret 4): the base update (0x314ba0), then while the flash timer +0xb8 runs and the item +0xb0 is 0 to 6, the timer run down by dt; reaching 0, the item's two elements (+0x54/+0x58 + item * 8) given +0xb4 (their vtable +0x70, the second jumped to)
void UIScreen_UpdateFlash(X86Context& c) {
    float fa = 0, fb = 0;
    c.eax = R32(c.esp + 0x4u);  // 0031F370 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0031F374 push esi
    Push(c, c.eax);  // 0031F375 push eax
    c.esi = c.ecx;  // 0031F376 mov esi, ecx
    CallAt(c, 0x00314BA0, 0x0031F37D);  // 0031F378 call 0x00314BA0
    LoadSS(c, 0, R32(c.esi + 0xB8u));  // 0031F37D movss xmm0, dword ptr [esi+0xB8]
    c.xmm[1] = X86Xmm{};  // 0031F385 xorps xmm1, xmm1
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_0031F3D9;  // 0031F38B jbe 0x0031F3D9
    c.eax = R32(c.esi + 0xB0u);  // 0031F38D mov eax, [esi+0xB0]
    if (int32_t(c.eax) < 0) goto loc_0031F3D9;  // 0031F395 jl 0x0031F3D9
    if (int32_t(c.eax) >= int32_t(0x7u)) goto loc_0031F3D9;  // 0031F39A jnl 0x0031F3D9
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x8u);  // 0031F39C subss xmm0, [esp+0x08]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esi + 0xB8u, c.xmm[0].u[0]);  // 0031F3A5 movss [esi+0xB8], xmm0
    if (!(fa >= fb)) goto loc_0031F3D9;  // 0031F3AD jb 0x0031F3D9
    c.ecx = R32(c.esi + c.eax * 8 + 0x54u);  // 0031F3AF mov ecx, [esi+eax*8+0x54]
    c.eax = R32(c.esi + 0xB4u);  // 0031F3B3 mov eax, [esi+0xB4]
    c.edx = R32(c.ecx);  // 0031F3B9 mov edx, [ecx]
    Push(c, c.eax);  // 0031F3BB push eax
    CallAt(c, R32(c.edx + 0x70u), 0x0031F3BF);  // 0031F3BC call [edx+0x70]
    c.ecx = R32(c.esi + 0xB0u);  // 0031F3BF mov ecx, [esi+0xB0]
    c.ecx = R32(c.esi + c.ecx * 8 + 0x58u);  // 0031F3C5 mov ecx, [esi+ecx*8+0x58]
    c.eax = R32(c.esi + 0xB4u);  // 0031F3C9 mov eax, [esi+0xB4]
    c.edx = R32(c.ecx);  // 0031F3CF mov edx, [ecx]
    c.esi = Pop(c);  // 0031F3D1 pop esi
    W32(c.esp + 0x4u, c.eax);  // 0031F3D2 mov [esp+0x04], eax
    return Jump(c, R32(c.edx + 0x70u));  // 0031F3D6 jmp [edx+0x70]
loc_0031F3D9:
    c.esi = Pop(c);  // 0031F3D9 pop esi
    return Ret(c, 0x4);  // 0031F3DA ret 0x04
}

// UIScreen_ExitA (0031EC90): a screen's (ecx) exit: unless 0x95f91e is set, its two panels hidden (+0x34 by 0x310010, +0x38 by its vtable +0x3c) and the base exit (0x314c30); then unless 0x95f916 is set, the background movie (0x95f454) restarted: its vtable +8, 0x30fca0, the frame (0xcf100) into the player 0x95f458 +0x60 and 0x5e270 on it
void UIScreen_ExitA(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 0031EC90 mov al, byte ptr [0x0095F91E]
    ua = (c.eax & 0xFF);
    Push(c, c.edi);  // 0031EC97 push edi
    c.edi = c.ecx;  // 0031EC98 mov edi, ecx
    if (ua == 0) {  // 0031EC9A jnz 0x0031ECBF
        Push(c, c.esi);  // 0031EC9C push esi
        c.esi = R32(c.edi + 0x34u);  // 0031EC9D mov esi, [edi+0x34]
        if (c.esi != 0) {  // 0031ECA2 jz 0x0031ECA9
            CallAt(c, 0x00310010, 0x0031ECA9);  // 0031ECA4 call 0x00310010
        }
        c.eax = R32(c.edi + 0x38u);  // 0031ECA9 mov eax, [edi+0x38]
        ua = c.eax;
        c.esi = Pop(c);  // 0031ECAE pop esi
        if (ua != 0) {  // 0031ECAF jz 0x0031ECB8
            c.ecx = c.eax;  // 0031ECB1 mov ecx, eax
            c.eax = R32(c.ecx);  // 0031ECB3 mov eax, [ecx]
            CallAt(c, R32(c.eax + 0x3Cu), 0x0031ECB8);  // 0031ECB5 call [eax+0x3C]
        }
        c.ecx = c.edi;  // 0031ECB8 mov ecx, edi
        CallAt(c, 0x00314C30, 0x0031ECBF);  // 0031ECBA call 0x00314C30
    }
    SetLow8(c.eax, uint32_t(R8(0x95F916u)));  // 0031ECBF mov al, byte ptr [0x0095F916]
    ua = (c.eax & 0xFF);
    c.edi = Pop(c);  // 0031ECC6 pop edi
    if (ua != 0) goto loc_0031ECF8;  // 0031ECC7 jnz 0x0031ECF8
    c.ecx = R32(0x95F454u);  // 0031ECC9 mov ecx, [0x0095F454]
    if (c.ecx == 0) goto loc_0031ECF8;  // 0031ECD1 jz 0x0031ECF8
    c.edx = R32(c.ecx);  // 0031ECD3 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x8u), 0x0031ECD8);  // 0031ECD5 call [edx+0x08]
    CallAt(c, 0x0030FCA0, 0x0031ECDD);  // 0031ECD8 call 0x0030FCA0
    c.ecx = R32(0x95F454u);  // 0031ECDD mov ecx, [0x0095F454]
    CallAt(c, 0x000CF100, 0x0031ECE8);  // 0031ECE3 call 0x000CF100
    c.ecx = R32(0x95F458u);  // 0031ECE8 mov ecx, [0x0095F458]
    Push(c, c.ecx);  // 0031ECEE push ecx
    W32(c.ecx + 0x60u, c.eax);  // 0031ECEF mov [ecx+0x60], eax
    CallAt(c, 0x0005E270, 0x0031ECF7);  // 0031ECF2 call 0x0005E270
    c.ecx = Pop(c);  // 0031ECF7 pop ecx
loc_0031ECF8:
    return Ret(c);  // 0031ECF8 ret
}

// UIScreen_ExitB (0031ED50): the same exit with the panels the other way round: +0x38 hidden by 0x310010, the base exit, then +0x34 by its vtable +0x3c; the movie restart as UIScreen_ExitA
void UIScreen_ExitB(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 0031ED50 mov al, byte ptr [0x0095F91E]
    ua = (c.eax & 0xFF);
    Push(c, c.edi);  // 0031ED57 push edi
    c.edi = c.ecx;  // 0031ED58 mov edi, ecx
    if (ua != 0) goto loc_0031ED7F;  // 0031ED5A jnz 0x0031ED7F
    Push(c, c.esi);  // 0031ED5C push esi
    c.esi = R32(c.edi + 0x38u);  // 0031ED5D mov esi, [edi+0x38]
    if (c.esi != 0) {  // 0031ED62 jz 0x0031ED69
        CallAt(c, 0x00310010, 0x0031ED69);  // 0031ED64 call 0x00310010
    }
    c.ecx = c.edi;  // 0031ED69 mov ecx, edi
    CallAt(c, 0x00314C30, 0x0031ED70);  // 0031ED6B call 0x00314C30
    c.eax = R32(c.edi + 0x34u);  // 0031ED70 mov eax, [edi+0x34]
    ua = c.eax;
    c.esi = Pop(c);  // 0031ED75 pop esi
    if (ua == 0) goto loc_0031ED7F;  // 0031ED76 jz 0x0031ED7F
    c.ecx = c.eax;  // 0031ED78 mov ecx, eax
    c.eax = R32(c.ecx);  // 0031ED7A mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x3Cu), 0x0031ED7F);  // 0031ED7C call [eax+0x3C]
loc_0031ED7F:
    SetLow8(c.eax, uint32_t(R8(0x95F916u)));  // 0031ED7F mov al, byte ptr [0x0095F916]
    ua = (c.eax & 0xFF);
    c.edi = Pop(c);  // 0031ED86 pop edi
    if (ua != 0) goto loc_0031EDB8;  // 0031ED87 jnz 0x0031EDB8
    c.ecx = R32(0x95F454u);  // 0031ED89 mov ecx, [0x0095F454]
    if (c.ecx == 0) goto loc_0031EDB8;  // 0031ED91 jz 0x0031EDB8
    c.edx = R32(c.ecx);  // 0031ED93 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x8u), 0x0031ED98);  // 0031ED95 call [edx+0x08]
    CallAt(c, 0x0030FCA0, 0x0031ED9D);  // 0031ED98 call 0x0030FCA0
    c.ecx = R32(0x95F454u);  // 0031ED9D mov ecx, [0x0095F454]
    CallAt(c, 0x000CF100, 0x0031EDA8);  // 0031EDA3 call 0x000CF100
    c.ecx = R32(0x95F458u);  // 0031EDA8 mov ecx, [0x0095F458]
    Push(c, c.ecx);  // 0031EDAE push ecx
    W32(c.ecx + 0x60u, c.eax);  // 0031EDAF mov [ecx+0x60], eax
    CallAt(c, 0x0005E270, 0x0031EDB7);  // 0031EDB2 call 0x0005E270
    c.ecx = Pop(c);  // 0031EDB7 pop ecx
loc_0031EDB8:
    return Ret(c);  // 0031EDB8 ret
}

// UIScreen_UpdateFade (0031E630): a fade step: 0x8dce88 (an int) times 0x830670 given to 0x2bd140 (eax 0x95f4cc), the result clamped to 0..1 (0x83eb20) at 0x95f4c4 +0x6018, and 1 - (1 - v)^2 passed to 0xc6490; then the screen 0x95f8f8 shown in mode 3 (its vtable +0xc, jumped to)
void UIScreen_UpdateFade(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ecx);  // 0031E630 push ecx
    c.xmm[0].f[0] = float(int32_t(R32(0x8DCE88u)));  // 0031E631 cvtsi2ss xmm0, [0x008DCE88]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x830670u);  // 0031E639 mulss xmm0, [0x00830670]
    c.eax = R32(0x95F4CCu);  // 0031E641 mov eax, [0x0095F4CC]
    W32(c.esp, c.xmm[0].u[0]);  // 0031E646 movss [esp], xmm0
    CallAt(c, 0x002BD140, 0x0031E650);  // 0031E64B call 0x002BD140
    LoadSS(c, 0, R32(c.esp));  // 0031E650 movss xmm0, dword ptr [esp]
    c.eax = R32(0x95F4C4u);  // 0031E655 mov eax, [0x0095F4C4]
    c.xmm[1] = X86Xmm{};  // 0031E65A xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.eax + 0x6018u, c.xmm[0].u[0]);  // 0031E660 movss [eax+0x6018], xmm0
    if (fa >= fb) {  // 0031E668 jb 0x0031E672
        W32(c.eax + 0x6018u, c.xmm[1].u[0]);  // 0031E66A movss [eax+0x6018], xmm1
    }
    LoadSS(c, 0, R32(c.eax + 0x6018u));  // 0031E672 movss xmm0, dword ptr [eax+0x6018]
    LoadSS(c, 1, R32(0x83EB20u));  // 0031E67A movss xmm1, dword ptr [0x0083EB20]
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) {  // 0031E685 jb 0x0031E68F
        W32(c.eax + 0x6018u, c.xmm[1].u[0]);  // 0031E687 movss [eax+0x6018], xmm1
    }
    c.xmm[0] = c.xmm[1];  // 0031E68F movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x6018u);  // 0031E692 subss xmm0, [eax+0x6018]
    c.xmm[2] = c.xmm[0];  // 0031E69A movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0031E69D mulss xmm2, xmm0
    Push(c, c.ecx);  // 0031E6A1 push ecx
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0031E6A2 subss xmm1, xmm2
    W32(c.esp, c.xmm[1].u[0]);  // 0031E6A6 movss [esp], xmm1
    CallAt(c, 0x000C6490, 0x0031E6B0);  // 0031E6AB call 0x000C6490
    c.ecx = R32(0x95F8F8u);  // 0031E6B0 mov ecx, [0x0095F8F8]
    c.eax = R32(c.ecx);  // 0031E6B6 mov eax, [ecx]
    c.esp = c.esp + 0x8u;  // 0031E6B8 add esp, 0x08
    W32(c.esp + 0x4u, 0x3u);  // 0031E6BB mov dword ptr [esp+0x04], 0x03
    return Jump(c, R32(c.eax + 0xCu));  // 0031E6C3 jmp [eax+0x0C]
}

// UIScreen_ExitC (0031DD90): UIScreen_ExitA's exit with the list +0x94 cleared (0x5e270) before the base exit
void UIScreen_ExitC(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 0031DD90 mov al, byte ptr [0x0095F91E]
    ua = (c.eax & 0xFF);
    Push(c, c.edi);  // 0031DD97 push edi
    c.edi = c.ecx;  // 0031DD98 mov edi, ecx
    if (ua == 0) {  // 0031DD9A jnz 0x0031DDCE
        Push(c, c.esi);  // 0031DD9C push esi
        c.esi = R32(c.edi + 0x34u);  // 0031DD9D mov esi, [edi+0x34]
        if (c.esi != 0) {  // 0031DDA2 jz 0x0031DDA9
            CallAt(c, 0x00310010, 0x0031DDA9);  // 0031DDA4 call 0x00310010
        }
        c.eax = R32(c.edi + 0x38u);  // 0031DDA9 mov eax, [edi+0x38]
        ua = c.eax;
        c.esi = Pop(c);  // 0031DDAE pop esi
        if (ua != 0) {  // 0031DDAF jz 0x0031DDB8
            c.ecx = c.eax;  // 0031DDB1 mov ecx, eax
            c.eax = R32(c.ecx);  // 0031DDB3 mov eax, [ecx]
            CallAt(c, R32(c.eax + 0x3Cu), 0x0031DDB8);  // 0031DDB5 call [eax+0x3C]
        }
        c.ecx = c.edi + 0x94u;  // 0031DDB8 lea ecx, [edi+0x94]
        Push(c, c.ecx);  // 0031DDBE push ecx
        CallAt(c, 0x0005E270, 0x0031DDC4);  // 0031DDBF call 0x0005E270
        c.esp = c.esp + 0x4u;  // 0031DDC4 add esp, 0x04
        c.ecx = c.edi;  // 0031DDC7 mov ecx, edi
        CallAt(c, 0x00314C30, 0x0031DDCE);  // 0031DDC9 call 0x00314C30
    }
    SetLow8(c.eax, uint32_t(R8(0x95F916u)));  // 0031DDCE mov al, byte ptr [0x0095F916]
    ua = (c.eax & 0xFF);
    c.edi = Pop(c);  // 0031DDD5 pop edi
    if (ua != 0) goto loc_0031DE07;  // 0031DDD6 jnz 0x0031DE07
    c.ecx = R32(0x95F454u);  // 0031DDD8 mov ecx, [0x0095F454]
    if (c.ecx == 0) goto loc_0031DE07;  // 0031DDE0 jz 0x0031DE07
    c.edx = R32(c.ecx);  // 0031DDE2 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x8u), 0x0031DDE7);  // 0031DDE4 call [edx+0x08]
    CallAt(c, 0x0030FCA0, 0x0031DDEC);  // 0031DDE7 call 0x0030FCA0
    c.ecx = R32(0x95F454u);  // 0031DDEC mov ecx, [0x0095F454]
    CallAt(c, 0x000CF100, 0x0031DDF7);  // 0031DDF2 call 0x000CF100
    c.ecx = R32(0x95F458u);  // 0031DDF7 mov ecx, [0x0095F458]
    Push(c, c.ecx);  // 0031DDFD push ecx
    W32(c.ecx + 0x60u, c.eax);  // 0031DDFE mov [ecx+0x60], eax
    CallAt(c, 0x0005E270, 0x0031DE06);  // 0031DE01 call 0x0005E270
    c.ecx = Pop(c);  // 0031DE06 pop ecx
loc_0031DE07:
    return Ret(c);  // 0031DE07 ret
}

// UIScreen_EnterOptions (0031DF90): a screen's (ecx) entry: the base entry (0x316320 with 0), 0x95f91a cleared, its two pictures (+0x68, +0x6c) hidden (vtable +0x7c with 0) and two texts (+0x70, +0x74) emptied (vtable +0x78 with ""), its items refreshed (0x31de10, 0x31d9d0 with the screen in eax, 0x314b20) and the item +0x80 selected (vtable +0x88 with 1)
void UIScreen_EnterOptions(X86Context& c) {
    Push(c, c.esi);  // 0031DF90 push esi
    Push(c, 0x0u);  // 0031DF91 push 0x00
    c.esi = c.ecx;  // 0031DF93 mov esi, ecx
    CallAt(c, 0x00316320, 0x0031DF9A);  // 0031DF95 call 0x00316320
    W8(0x95F91Au, uint8_t(0x0u));  // 0031DF9A mov byte ptr [0x0095F91A], 0x00
    c.ecx = R32(c.esi + 0x68u);  // 0031DFA1 mov ecx, [esi+0x68]
    c.eax = R32(c.ecx);  // 0031DFA4 mov eax, [ecx]
    c.esp = c.esp + 0x4u;  // 0031DFA6 add esp, 0x04
    Push(c, 0x0u);  // 0031DFA9 push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x0031DFAE);  // 0031DFAB call [eax+0x7C]
    c.ecx = R32(c.esi + 0x6Cu);  // 0031DFAE mov ecx, [esi+0x6C]
    c.edx = R32(c.ecx);  // 0031DFB1 mov edx, [ecx]
    Push(c, 0x0u);  // 0031DFB3 push 0x00
    CallAt(c, R32(c.edx + 0x7Cu), 0x0031DFB8);  // 0031DFB5 call [edx+0x7C]
    c.ecx = R32(c.esi + 0x70u);  // 0031DFB8 mov ecx, [esi+0x70]
    c.eax = R32(c.ecx);  // 0031DFBB mov eax, [ecx]
    Push(c, 0x82DFEBu);  // 0031DFBD push 0x82DFEB
    CallAt(c, R32(c.eax + 0x78u), 0x0031DFC5);  // 0031DFC2 call [eax+0x78]
    c.ecx = R32(c.esi + 0x74u);  // 0031DFC5 mov ecx, [esi+0x74]
    c.edx = R32(c.ecx);  // 0031DFC8 mov edx, [ecx]
    Push(c, 0x82DFEBu);  // 0031DFCA push 0x82DFEB
    CallAt(c, R32(c.edx + 0x78u), 0x0031DFD2);  // 0031DFCF call [edx+0x78]
    c.eax = c.esi;  // 0031DFD2 mov eax, esi
    CallAt(c, 0x0031DE10, 0x0031DFD9);  // 0031DFD4 call 0x0031DE10
    c.eax = c.esi;  // 0031DFD9 mov eax, esi
    CallAt(c, 0x0031D9D0, 0x0031DFE0);  // 0031DFDB call 0x0031D9D0
    c.ecx = c.esi;  // 0031DFE0 mov ecx, esi
    CallAt(c, 0x00314B20, 0x0031DFE7);  // 0031DFE2 call 0x00314B20
    c.ecx = R32(c.esi + 0x80u);  // 0031DFE7 mov ecx, [esi+0x80]
    c.eax = R32(c.esi);  // 0031DFED mov eax, [esi]
    Push(c, 0x1u);  // 0031DFEF push 0x01
    Push(c, c.ecx);  // 0031DFF1 push ecx
    c.ecx = c.esi;  // 0031DFF2 mov ecx, esi
    CallAt(c, R32(c.eax + 0x88u), 0x0031DFFA);  // 0031DFF4 call [eax+0x88]
    c.esi = Pop(c);  // 0031DFFA pop esi
    return Ret(c);  // 0031DFFB ret
}

// UIScreenCaption_Construct (003308A0): a screen object (ecx; eax its argument): the base constructor (0x315210 with eax, 0, 0, 8, 0), vtables 0x829e10 and (the member at +0x34) 0x829e0c, the member's string set up (0xd0cc0), +0x38 and the bytes +0x3c, +0x3d, +0x40, +0x41 cleared. Returns the object
void UIScreenCaption_Construct(X86Context& c) {
    Push(c, c.ebx);  // 003308A0 push ebx
    Push(c, c.esi);  // 003308A1 push esi
    Push(c, c.edi);  // 003308A2 push edi
    c.ebx = 0u;  // 003308A3 xor ebx, ebx
    Push(c, c.ebx);  // 003308A5 push ebx
    Push(c, 0x8u);  // 003308A6 push 0x08
    Push(c, c.ebx);  // 003308A8 push ebx
    Push(c, c.ebx);  // 003308A9 push ebx
    c.esi = c.ecx;  // 003308AA mov esi, ecx
    Push(c, c.eax);  // 003308AC push eax
    c.edi = 0u;  // 003308AD xor edi, edi
    CallAt(c, 0x00315210, 0x003308B4);  // 003308AF call 0x00315210
    c.eax = c.esi + 0x34u;  // 003308B4 lea eax, [esi+0x34]
    W32(c.eax, 0x829AB4u);  // 003308B7 mov dword ptr [eax], 0x829AB4
    Push(c, c.eax);  // 003308BD push eax
    W32(c.esi, 0x829E10u);  // 003308BE mov dword ptr [esi], 0x829E10
    W32(c.eax, 0x829E0Cu);  // 003308C4 mov dword ptr [eax], 0x829E0C
    CallAt(c, 0x000D0CC0, 0x003308CF);  // 003308CA call 0x000D0CC0
    c.esp = c.esp + 0x4u;  // 003308CF add esp, 0x04
    c.edi = Pop(c);  // 003308D2 pop edi
    W32(c.esi + 0x38u, c.ebx);  // 003308D3 mov [esi+0x38], ebx
    W8(c.esi + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 003308D6 mov byte ptr [esi+0x3C], bl
    W8(c.esi + 0x3Du, uint8_t((c.ebx & 0xFF)));  // 003308D9 mov byte ptr [esi+0x3D], bl
    W8(c.esi + 0x40u, uint8_t((c.ebx & 0xFF)));  // 003308DC mov byte ptr [esi+0x40], bl
    W8(c.esi + 0x41u, uint8_t((c.ebx & 0xFF)));  // 003308DF mov byte ptr [esi+0x41], bl
    c.eax = c.esi;  // 003308E2 mov eax, esi
    c.esi = Pop(c);  // 003308E4 pop esi
    c.ebx = Pop(c);  // 003308E5 pop ebx
    return Ret(c);  // 003308E6 ret
}

// FE_RestartMission (0032DC70): the restart: 0x95f919 cleared, the game paused state ended (0x2c8d60, 0x298b20 with 0x95f5c4, 0xc3700), cl_paused set to 0 (Cvar_Set 0x29c030 forced), 0x95f470/0x95f474 cleared, the in-game screen's text emptied and its alpha +0x60 set (0x83eb34), 0x8dce69 from the profile, and map_restart run (0x2b1eb0). al 1
void FE_RestartMission(X86Context& c) {
    Push(c, c.ebx);  // 0032DC70 push ebx
    c.ebx = R32(0x95F4C4u);  // 0032DC71 mov ebx, [0x0095F4C4]
    Push(c, c.esi);  // 0032DC77 push esi
    W8(0x95F919u, uint8_t(0x0u));  // 0032DC78 mov byte ptr [0x0095F919], 0x00
    CallAt(c, 0x002C8D60, 0x0032DC84);  // 0032DC7F call 0x002C8D60
    c.eax = R32(0x95F5C4u);  // 0032DC84 mov eax, [0x0095F5C4]
    CallAt(c, 0x00298B20, 0x0032DC8E);  // 0032DC89 call 0x00298B20
    CallAt(c, 0x000C3700, 0x0032DC93);  // 0032DC8E call 0x000C3700
    Push(c, 0x1u);  // 0032DC93 push 0x01
    Push(c, 0x82E098u);  // 0032DC95 push 0x82E098
    Push(c, 0x82CA00u);  // 0032DC9A push 0x82CA00
    CallAt(c, 0x0029C030, 0x0032DCA4);  // 0032DC9F call 0x0029C030
    c.eax = 0u;  // 0032DCA4 xor eax, eax
    W32(0x95F470u, c.eax);  // 0032DCA6 mov [0x0095F470], eax
    W32(0x95F474u, c.eax);  // 0032DCAB mov [0x0095F474], eax
    c.eax = R32(0x95F8F0u);  // 0032DCB0 mov eax, [0x0095F8F0]
    c.ecx = R32(c.eax + 0x3Cu);  // 0032DCB5 mov ecx, [eax+0x3C]
    c.esp = c.esp + 0xCu;  // 0032DCB8 add esp, 0x0C
    c.esi = c.eax;  // 0032DCBB mov esi, eax
    c.eax = R32(c.ecx);  // 0032DCBD mov eax, [ecx]
    Push(c, 0x82DFEBu);  // 0032DCBF push 0x82DFEB
    CallAt(c, R32(c.eax + 0x78u), 0x0032DCC7);  // 0032DCC4 call [eax+0x78]
    LoadSS(c, 0, R32(0x83EB34u));  // 0032DCC7 movss xmm0, dword ptr [0x0083EB34]
    W32(c.esi + 0x60u, c.xmm[0].u[0]);  // 0032DCCF movss [esi+0x60], xmm0
    c.ecx = R32(0x95F8FCu);  // 0032DCD4 mov ecx, [0x0095F8FC]
    c.edx = R32(c.ecx + 0x4u);  // 0032DCDA mov edx, [ecx+0x04]
    c.eax = R32(c.edx);  // 0032DCDD mov eax, [edx]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x40u)));  // 0032DCDF mov cl, byte ptr [eax+0x40]
    c.eax = 0x82C874u;  // 0032DCE2 mov eax, 0x82C874
    W8(0x8DCE69u, uint8_t((c.ecx & 0xFF)));  // 0032DCE7 mov byte ptr [0x008DCE69], cl
    CallAt(c, 0x002B1EB0, 0x0032DCF2);  // 0032DCED call 0x002B1EB0
    c.esi = Pop(c);  // 0032DCF2 pop esi
    SetLow8(c.eax, 0x1u);  // 0032DCF3 mov al, 0x01
    c.ebx = Pop(c);  // 0032DCF5 pop ebx
    return Ret(c);  // 0032DCF6 ret
}

// UIList_SelectPrev (0032E590): a list (ecx): the selection +0x18 moved back (wrapping to count +0x1c - 1), refreshed (0x32e310), and the text element +0x10 given the entry's name (entry +6) or nothing (its vtable +0x78); ax 0xffff
void UIList_SelectPrev(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0032E590 push ebx
    c.ebx = c.ecx;  // 0032E591 mov ebx, ecx
    W16(c.ebx + 0x18u, uint16_t(uint32_t(R16(c.ebx + 0x18u)) - 1u));  // 0032E593 dec word ptr [ebx+0x18]
    ua = uint32_t(R16(c.ebx + 0x18u));
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x18u)));  // 0032E597 mov ax, word ptr [ebx+0x18]
    if (int16_t(ua) < 0) {  // 0032E59B jns 0x0032E5A7
        SetLow16(c.eax, uint32_t(R16(c.ebx + 0x1Cu)));  // 0032E59D mov ax, word ptr [ebx+0x1C]
        SetLow16(c.eax, (c.eax & 0xFFFF) - 1u);  // 0032E5A1 dec ax
        W16(c.ebx + 0x18u, uint16_t((c.eax & 0xFFFF)));  // 0032E5A3 mov word ptr [ebx+0x18], ax
    }
    CallAt(c, 0x0032E310, 0x0032E5AC);  // 0032E5A7 call 0x0032E310
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x18u)))));  // 0032E5AC movsx ecx, word ptr [ebx+0x18]
    c.edx = R32(c.ebx + 0x20u);  // 0032E5B0 mov edx, [ebx+0x20]
    c.eax = c.edx + c.ecx * 4;  // 0032E5B3 lea eax, [edx+ecx*4]
    c.eax = R32(c.eax);  // 0032E5B6 mov eax, [eax]
    if (c.eax != 0) {  // 0032E5BA jz 0x0032E5CE
        c.ecx = R32(c.ebx + 0x10u);  // 0032E5BC mov ecx, [ebx+0x10]
        c.edx = R32(c.ecx);  // 0032E5BF mov edx, [ecx]
        c.eax = c.eax + 0x6u;  // 0032E5C1 add eax, 0x06
        Push(c, c.eax);  // 0032E5C4 push eax
        CallAt(c, R32(c.edx + 0x78u), 0x0032E5C8);  // 0032E5C5 call [edx+0x78]
        SetLow16(c.eax, (c.eax & 0xFFFF) | 0xFFFFu);  // 0032E5C8 or ax, 0xFFFF
        c.ebx = Pop(c);  // 0032E5CC pop ebx
        return Ret(c);  // 0032E5CD ret
    }
    c.ecx = R32(c.ebx + 0x10u);  // 0032E5CE mov ecx, [ebx+0x10]
    c.edx = R32(c.ecx);  // 0032E5D1 mov edx, [ecx]
    c.eax = 0u;  // 0032E5D3 xor eax, eax
    Push(c, c.eax);  // 0032E5D5 push eax
    CallAt(c, R32(c.edx + 0x78u), 0x0032E5D9);  // 0032E5D6 call [edx+0x78]
    SetLow16(c.eax, (c.eax & 0xFFFF) | 0xFFFFu);  // 0032E5D9 or ax, 0xFFFF
    c.ebx = Pop(c);  // 0032E5DD pop ebx
    return Ret(c);  // 0032E5DE ret
}

// UIScreen_ShowControllerDisconnected (0032D710): a screen's (ecx) controller message: with its text +0x38, the localized CGAME_XBOX_CONTROLLER_DISCONNECTED1 and 2 (0x24440 hash, 0x2984f0 lookup in 0x95f5d8, NO STRING when missing) and the port number (0x8d50d8 + 1) put together ("%s %d %s"), widened (0x11eb50, 0x30f4d0) and set on the text (0x11d5e0, its vtable +0x144), the text shown (+0x3c), the panel +0x34 hidden (0x310010) and the base exit (0x314c30)
void UIScreen_ShowControllerDisconnected(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x204u;  // 0032D710 sub esp, 0x204
    Push(c, c.ebx);  // 0032D716 push ebx
    Push(c, c.ebp);  // 0032D717 push ebp
    c.ebx = c.ecx;  // 0032D718 mov ebx, ecx
    c.eax = R32(c.ebx + 0x38u);  // 0032D71A mov eax, [ebx+0x38]
    ua = c.eax;
    Push(c, c.esi);  // 0032D71F push esi
    Push(c, c.edi);  // 0032D720 push edi
    if (ua == 0) goto loc_0032D7F5;  // 0032D721 jz 0x0032D7F5
    c.esi = R32(0x95F5D8u);  // 0032D727 mov esi, [0x0095F5D8]
    c.edi = 0x82B1F8u;  // 0032D72D mov edi, 0x82B1F8
    c.eax = c.edi;  // 0032D732 mov eax, edi
    CallAt(c, 0x00024440, 0x0032D739);  // 0032D734 call 0x00024440
    Push(c, c.eax);  // 0032D739 push eax
    c.eax = c.esi;  // 0032D73A mov eax, esi
    CallAt(c, 0x002984F0, 0x0032D741);  // 0032D73C call 0x002984F0
    if (c.eax == 0) goto loc_0032D751;  // 0032D743 jz 0x0032D751
    c.edi = R32(c.eax + 0x8u);  // 0032D745 mov edi, [eax+0x08]
    if (c.edi != 0) goto loc_0032D751;  // 0032D74A jnz 0x0032D751
    c.edi = 0x8379B4u;  // 0032D74C mov edi, 0x8379B4
loc_0032D751:
    c.ebp = R32(0x95F5D8u);  // 0032D751 mov ebp, [0x0095F5D8]
    c.esi = 0x82B1D4u;  // 0032D757 mov esi, 0x82B1D4
    c.eax = c.esi;  // 0032D75C mov eax, esi
    CallAt(c, 0x00024440, 0x0032D763);  // 0032D75E call 0x00024440
    Push(c, c.eax);  // 0032D763 push eax
    c.eax = c.ebp;  // 0032D764 mov eax, ebp
    CallAt(c, 0x002984F0, 0x0032D76B);  // 0032D766 call 0x002984F0
    if (c.eax == 0) goto loc_0032D77B;  // 0032D76D jz 0x0032D77B
    c.esi = R32(c.eax + 0x8u);  // 0032D76F mov esi, [eax+0x08]
    if (c.esi != 0) goto loc_0032D77B;  // 0032D774 jnz 0x0032D77B
    c.esi = 0x8379B4u;  // 0032D776 mov esi, 0x8379B4
loc_0032D77B:
    c.eax = R32(0x8D50D8u);  // 0032D77B mov eax, [0x008D50D8]
    Push(c, c.esi);  // 0032D780 push esi
    c.eax = c.eax + 1u;  // 0032D781 inc eax
    Push(c, c.eax);  // 0032D782 push eax
    Push(c, c.edi);  // 0032D783 push edi
    c.ecx = c.esp + 0x20u;  // 0032D784 lea ecx, [esp+0x20]
    Push(c, 0x82B1C8u);  // 0032D788 push 0x82B1C8
    Push(c, c.ecx);  // 0032D78D push ecx
    CallAt(c, 0x001EE901, 0x0032D793);  // 0032D78E call 0x001EE901
    c.esp = c.esp + 0x10u;  // 0032D793 add esp, 0x10
    c.edx = c.esp + 0x18u;  // 0032D796 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0032D79A mov ecx, esp
    Push(c, c.edx);  // 0032D79C push edx
    CallAt(c, 0x0011EB50, 0x0032D7A2);  // 0032D79D call 0x0011EB50
    c.edi = c.esp + 0x14u;  // 0032D7A2 lea edi, [esp+0x14]
    CallAt(c, 0x0030F4D0, 0x0032D7AB);  // 0032D7A6 call 0x0030F4D0
    c.eax = R32(c.ebx + 0x38u);  // 0032D7AB mov eax, [ebx+0x38]
    c.esi = R32(c.eax);  // 0032D7AE mov esi, [eax]
    c.esp = c.esp + 0x4u;  // 0032D7B0 add esp, 0x04
    Push(c, 0xBF800000u);  // 0032D7B3 push 0xBF800000
    Push(c, 0x104u);  // 0032D7B8 push 0x104
    Push(c, c.ecx);  // 0032D7BD push ecx
    c.edx = c.edi;  // 0032D7BE mov edx, edi
    c.ecx = c.esp;  // 0032D7C0 mov ecx, esp
    Push(c, c.edx);  // 0032D7C2 push edx
    CallAt(c, 0x0011D5E0, 0x0032D7C8);  // 0032D7C3 call 0x0011D5E0
    c.ecx = R32(c.ebx + 0x38u);  // 0032D7C8 mov ecx, [ebx+0x38]
    CallAt(c, R32(c.esi + 0x144u), 0x0032D7D1);  // 0032D7CB call [esi+0x144]
    c.ecx = R32(c.ebx + 0x38u);  // 0032D7D1 mov ecx, [ebx+0x38]
    c.eax = R32(c.ecx);  // 0032D7D4 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x3Cu), 0x0032D7D9);  // 0032D7D6 call [eax+0x3C]
    c.esi = R32(c.ebx + 0x34u);  // 0032D7D9 mov esi, [ebx+0x34]
    if (c.esi != 0) {  // 0032D7DE jz 0x0032D7E5
        CallAt(c, 0x00310010, 0x0032D7E5);  // 0032D7E0 call 0x00310010
    }
    c.ecx = c.ebx;  // 0032D7E5 mov ecx, ebx
    CallAt(c, 0x00314C30, 0x0032D7EC);  // 0032D7E7 call 0x00314C30
    c.ecx = c.esp + 0x10u;  // 0032D7EC lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x0032D7F5);  // 0032D7F0 call 0x0011D640
loc_0032D7F5:
    c.edi = Pop(c);  // 0032D7F5 pop edi
    c.esi = Pop(c);  // 0032D7F6 pop esi
    c.ebp = Pop(c);  // 0032D7F7 pop ebp
    c.ebx = Pop(c);  // 0032D7F8 pop ebx
    c.esp = c.esp + 0x204u;  // 0032D7F9 add esp, 0x204
    return Ret(c);  // 0032D7FF ret
}

// UIScreen_ExitWhenActive (0031B0E0): a screen's (ecx) exit, only while 0x95f91e is clear and its state +0x44 is 1: its panels hidden (+0x3c by 0x310010, +0x40 by its vtable +0x3c), then the base exit (0x314c30, jumped to)
void UIScreen_ExitWhenActive(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 0031B0E0 mov al, byte ptr [0x0095F91E]
    ua = (c.eax & 0xFF);
    Push(c, c.edi);  // 0031B0E7 push edi
    c.edi = c.ecx;  // 0031B0E8 mov edi, ecx
    if (ua != 0) goto loc_0031B116;  // 0031B0EA jnz 0x0031B116
    if (R32(c.edi + 0x44u) != 0x1u) goto loc_0031B116;  // 0031B0F0 jnz 0x0031B116
    Push(c, c.esi);  // 0031B0F2 push esi
    c.esi = R32(c.edi + 0x3Cu);  // 0031B0F3 mov esi, [edi+0x3C]
    if (c.esi != 0) {  // 0031B0F8 jz 0x0031B0FF
        CallAt(c, 0x00310010, 0x0031B0FF);  // 0031B0FA call 0x00310010
    }
    c.eax = R32(c.edi + 0x40u);  // 0031B0FF mov eax, [edi+0x40]
    ua = c.eax;
    c.esi = Pop(c);  // 0031B104 pop esi
    if (ua != 0) {  // 0031B105 jz 0x0031B10E
        c.ecx = c.eax;  // 0031B107 mov ecx, eax
        c.eax = R32(c.ecx);  // 0031B109 mov eax, [ecx]
        CallAt(c, R32(c.eax + 0x3Cu), 0x0031B10E);  // 0031B10B call [eax+0x3C]
    }
    c.ecx = c.edi;  // 0031B10E mov ecx, edi
    c.edi = Pop(c);  // 0031B110 pop edi
    return Jump(c, 0x00314C30);  // 0031B111 jmp 0x00314C30
loc_0031B116:
    c.edi = Pop(c);  // 0031B116 pop edi
    return Ret(c);  // 0031B117 ret
}

// UIScreen_ExitOrClose (0031BB50): a screen's (ecx) exit while not closing (+0xc0 clear): its panels hidden, the list +0xd0 cleared (0x5e270) and the base exit (jumped to); closing: the lists +0x198 and +0x134 cleared and the panel +0x38 hidden (its vtable +0x3c, jumped to)
void UIScreen_ExitOrClose(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 0031BB50 push edi
    c.edi = c.ecx;  // 0031BB51 mov edi, ecx
    SetLow8(c.eax, uint32_t(R8(c.edi + 0xC0u)));  // 0031BB53 mov al, byte ptr [edi+0xC0]
    if ((c.eax & 0xFF) == 0) {  // 0031BB5B jnz 0x0031BB90
        Push(c, c.esi);  // 0031BB5D push esi
        c.esi = R32(c.edi + 0x34u);  // 0031BB5E mov esi, [edi+0x34]
        if (c.esi != 0) {  // 0031BB63 jz 0x0031BB6A
            CallAt(c, 0x00310010, 0x0031BB6A);  // 0031BB65 call 0x00310010
        }
        c.eax = R32(c.edi + 0x38u);  // 0031BB6A mov eax, [edi+0x38]
        ua = c.eax;
        c.esi = Pop(c);  // 0031BB6F pop esi
        if (ua != 0) {  // 0031BB70 jz 0x0031BB79
            c.ecx = c.eax;  // 0031BB72 mov ecx, eax
            c.eax = R32(c.ecx);  // 0031BB74 mov eax, [ecx]
            CallAt(c, R32(c.eax + 0x3Cu), 0x0031BB79);  // 0031BB76 call [eax+0x3C]
        }
        c.ecx = c.edi + 0xD0u;  // 0031BB79 lea ecx, [edi+0xD0]
        Push(c, c.ecx);  // 0031BB7F push ecx
        CallAt(c, 0x0005E270, 0x0031BB85);  // 0031BB80 call 0x0005E270
        c.esp = c.esp + 0x4u;  // 0031BB85 add esp, 0x04
        c.ecx = c.edi;  // 0031BB88 mov ecx, edi
        c.edi = Pop(c);  // 0031BB8A pop edi
        return Jump(c, 0x00314C30);  // 0031BB8B jmp 0x00314C30
    }
    c.edx = c.edi + 0x198u;  // 0031BB90 lea edx, [edi+0x198]
    Push(c, c.edx);  // 0031BB96 push edx
    CallAt(c, 0x0005E270, 0x0031BB9C);  // 0031BB97 call 0x0005E270
    c.eax = c.edi + 0x134u;  // 0031BB9C lea eax, [edi+0x134]
    Push(c, c.eax);  // 0031BBA2 push eax
    CallAt(c, 0x0005E270, 0x0031BBA8);  // 0031BBA3 call 0x0005E270
    c.eax = R32(c.edi + 0x38u);  // 0031BBA8 mov eax, [edi+0x38]
    c.esp = c.esp + 0x8u;  // 0031BBAB add esp, 0x08
    if (c.eax != 0) {  // 0031BBB0 jz 0x0031BBBA
        c.ecx = c.eax;  // 0031BBB2 mov ecx, eax
        c.edx = R32(c.ecx);  // 0031BBB4 mov edx, [ecx]
        c.edi = Pop(c);  // 0031BBB6 pop edi
        return Jump(c, R32(c.edx + 0x3Cu));  // 0031BBB7 jmp [edx+0x3C]
    }
    c.edi = Pop(c);  // 0031BBBA pop edi
    return Ret(c);  // 0031BBBB ret
}

// UIScreen_EnterList (0031BC10): a screen's (ecx) entry: item 0 selected (vtable +0x88 with 0, 1), +0x22 cleared, +0x8c set to 1, +0xc0 cleared, then 0x312bd0, 0x31b730 (the screen in eax) and the base entry (0x314b20, jumped to)
void UIScreen_EnterList(X86Context& c) {
    Push(c, c.edi);  // 0031BC10 push edi
    c.edi = c.ecx;  // 0031BC11 mov edi, ecx
    c.eax = R32(c.edi);  // 0031BC13 mov eax, [edi]
    Push(c, 0x1u);  // 0031BC15 push 0x01
    Push(c, 0x0u);  // 0031BC17 push 0x00
    W16(c.edi + 0x22u, uint16_t(0x0u));  // 0031BC19 mov word ptr [edi+0x22], 0x00
    CallAt(c, R32(c.eax + 0x88u), 0x0031BC25);  // 0031BC1F call [eax+0x88]
    W32(c.edi + 0x8Cu, 0x1u);  // 0031BC25 mov dword ptr [edi+0x8C], 0x01
    W8(c.edi + 0xC0u, uint8_t(0x0u));  // 0031BC2F mov byte ptr [edi+0xC0], 0x00
    CallAt(c, 0x00312BD0, 0x0031BC3B);  // 0031BC36 call 0x00312BD0
    c.eax = c.edi;  // 0031BC3B mov eax, edi
    CallAt(c, 0x0031B730, 0x0031BC42);  // 0031BC3D call 0x0031B730
    c.ecx = c.edi;  // 0031BC42 mov ecx, edi
    c.edi = Pop(c);  // 0031BC44 pop edi
    return Jump(c, 0x00314B20);  // 0031BC45 jmp 0x00314B20
}

// UIScreen_ExitClearList (0031AAE0): UIScreen_ExitA's exit with the list +0x68 cleared before the base exit
void UIScreen_ExitClearList(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 0031AAE0 mov al, byte ptr [0x0095F91E]
    ua = (c.eax & 0xFF);
    Push(c, c.edi);  // 0031AAE7 push edi
    c.edi = c.ecx;  // 0031AAE8 mov edi, ecx
    if (ua == 0) {  // 0031AAEA jnz 0x0031AB1B
        Push(c, c.esi);  // 0031AAEC push esi
        c.esi = R32(c.edi + 0x34u);  // 0031AAED mov esi, [edi+0x34]
        if (c.esi != 0) {  // 0031AAF2 jz 0x0031AAF9
            CallAt(c, 0x00310010, 0x0031AAF9);  // 0031AAF4 call 0x00310010
        }
        c.eax = R32(c.edi + 0x38u);  // 0031AAF9 mov eax, [edi+0x38]
        ua = c.eax;
        c.esi = Pop(c);  // 0031AAFE pop esi
        if (ua != 0) {  // 0031AAFF jz 0x0031AB08
            c.ecx = c.eax;  // 0031AB01 mov ecx, eax
            c.eax = R32(c.ecx);  // 0031AB03 mov eax, [ecx]
            CallAt(c, R32(c.eax + 0x3Cu), 0x0031AB08);  // 0031AB05 call [eax+0x3C]
        }
        c.ecx = c.edi + 0x68u;  // 0031AB08 lea ecx, [edi+0x68]
        Push(c, c.ecx);  // 0031AB0B push ecx
        CallAt(c, 0x0005E270, 0x0031AB11);  // 0031AB0C call 0x0005E270
        c.esp = c.esp + 0x4u;  // 0031AB11 add esp, 0x04
        c.ecx = c.edi;  // 0031AB14 mov ecx, edi
        CallAt(c, 0x00314C30, 0x0031AB1B);  // 0031AB16 call 0x00314C30
    }
    SetLow8(c.eax, uint32_t(R8(0x95F916u)));  // 0031AB1B mov al, byte ptr [0x0095F916]
    ua = (c.eax & 0xFF);
    c.edi = Pop(c);  // 0031AB22 pop edi
    if (ua != 0) goto loc_0031AB54;  // 0031AB23 jnz 0x0031AB54
    c.ecx = R32(0x95F454u);  // 0031AB25 mov ecx, [0x0095F454]
    if (c.ecx == 0) goto loc_0031AB54;  // 0031AB2D jz 0x0031AB54
    c.edx = R32(c.ecx);  // 0031AB2F mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x8u), 0x0031AB34);  // 0031AB31 call [edx+0x08]
    CallAt(c, 0x0030FCA0, 0x0031AB39);  // 0031AB34 call 0x0030FCA0
    c.ecx = R32(0x95F454u);  // 0031AB39 mov ecx, [0x0095F454]
    CallAt(c, 0x000CF100, 0x0031AB44);  // 0031AB3F call 0x000CF100
    c.ecx = R32(0x95F458u);  // 0031AB44 mov ecx, [0x0095F458]
    Push(c, c.ecx);  // 0031AB4A push ecx
    W32(c.ecx + 0x60u, c.eax);  // 0031AB4B mov [ecx+0x60], eax
    CallAt(c, 0x0005E270, 0x0031AB53);  // 0031AB4E call 0x0005E270
    c.ecx = Pop(c);  // 0031AB53 pop ecx
loc_0031AB54:
    return Ret(c);  // 0031AB54 ret
}

// UIScreen_EnterBonus (0031AB60): a screen's (ecx) entry: the base entry (0x316320 with 0), 0x95f91a cleared, +0x48 cleared, two texts (+0x4c, +0x50) emptied and two pictures (+0x54, +0x58) hidden, then 0x30c130, 0x31a900 (the screen in eax), 0x314b20 and the item +0x40 selected (vtable +0x88 with 1)
void UIScreen_EnterBonus(X86Context& c) {
    Push(c, c.esi);  // 0031AB60 push esi
    Push(c, 0x0u);  // 0031AB61 push 0x00
    c.esi = c.ecx;  // 0031AB63 mov esi, ecx
    CallAt(c, 0x00316320, 0x0031AB6A);  // 0031AB65 call 0x00316320
    W8(0x95F91Au, uint8_t(0x0u));  // 0031AB6A mov byte ptr [0x0095F91A], 0x00
    c.ecx = R32(c.esi + 0x4Cu);  // 0031AB71 mov ecx, [esi+0x4C]
    c.esp = c.esp + 0x4u;  // 0031AB74 add esp, 0x04
    W32(c.esi + 0x48u, 0x0u);  // 0031AB77 mov dword ptr [esi+0x48], 0x00
    c.eax = R32(c.ecx);  // 0031AB7E mov eax, [ecx]
    Push(c, 0x82DFEBu);  // 0031AB80 push 0x82DFEB
    CallAt(c, R32(c.eax + 0x78u), 0x0031AB88);  // 0031AB85 call [eax+0x78]
    c.ecx = R32(c.esi + 0x50u);  // 0031AB88 mov ecx, [esi+0x50]
    c.edx = R32(c.ecx);  // 0031AB8B mov edx, [ecx]
    Push(c, 0x82DFEBu);  // 0031AB8D push 0x82DFEB
    CallAt(c, R32(c.edx + 0x78u), 0x0031AB95);  // 0031AB92 call [edx+0x78]
    c.ecx = R32(c.esi + 0x54u);  // 0031AB95 mov ecx, [esi+0x54]
    c.eax = R32(c.ecx);  // 0031AB98 mov eax, [ecx]
    Push(c, 0x0u);  // 0031AB9A push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x0031AB9F);  // 0031AB9C call [eax+0x7C]
    c.ecx = R32(c.esi + 0x58u);  // 0031AB9F mov ecx, [esi+0x58]
    c.edx = R32(c.ecx);  // 0031ABA2 mov edx, [ecx]
    Push(c, 0x0u);  // 0031ABA4 push 0x00
    CallAt(c, R32(c.edx + 0x7Cu), 0x0031ABA9);  // 0031ABA6 call [edx+0x7C]
    CallAt(c, 0x0030C130, 0x0031ABAE);  // 0031ABA9 call 0x0030C130
    c.eax = c.esi;  // 0031ABAE mov eax, esi
    CallAt(c, 0x0031A900, 0x0031ABB5);  // 0031ABB0 call 0x0031A900
    c.ecx = c.esi;  // 0031ABB5 mov ecx, esi
    CallAt(c, 0x00314B20, 0x0031ABBC);  // 0031ABB7 call 0x00314B20
    c.ecx = R32(c.esi + 0x40u);  // 0031ABBC mov ecx, [esi+0x40]
    c.eax = R32(c.esi);  // 0031ABBF mov eax, [esi]
    Push(c, 0x1u);  // 0031ABC1 push 0x01
    Push(c, c.ecx);  // 0031ABC3 push ecx
    c.ecx = c.esi;  // 0031ABC4 mov ecx, esi
    CallAt(c, R32(c.eax + 0x88u), 0x0031ABCC);  // 0031ABC6 call [eax+0x88]
    c.esi = Pop(c);  // 0031ABCC pop esi
    return Ret(c);  // 0031ABCD ret
}

// Save_HasFreeSpace (0031AC10): the save space check: the blocks needed (0xd1e10 with 0x400, times 4, plus two 0xd1ec0 sizes weighted 2 and 5) less those in use (0xd1b40 into a frame buffer, its first word), given to 0xd1610 as a 64-bit count; its result, or 1 when that is 0 or less
void Save_HasFreeSpace(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x20u;  // 0031AC10 sub esp, 0x20
    Push(c, c.esi);  // 0031AC13 push esi
    Push(c, 0x400u);  // 0031AC14 push 0x400
    CallAt(c, 0x000D1E10, 0x0031AC1E);  // 0031AC19 call 0x000D1E10
    c.esi = c.eax;  // 0031AC1E mov esi, eax
    c.esi = c.esi << 2u;  // 0031AC20 shl esi, 0x02
    CallAt(c, 0x000D1EC0, 0x0031AC28);  // 0031AC23 call 0x000D1EC0
    c.esi = c.esi + c.eax * 2;  // 0031AC28 lea esi, [esi+eax*2]
    CallAt(c, 0x000D1EC0, 0x0031AC30);  // 0031AC2B call 0x000D1EC0
    c.esi = c.esi + c.eax * 4;  // 0031AC30 lea esi, [esi+eax*4]
    c.esi = c.esi + c.eax;  // 0031AC33 add esi, eax
    c.eax = c.esp + 0x8u;  // 0031AC35 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0031AC39 push eax
    CallAt(c, 0x000D1B40, 0x0031AC3F);  // 0031AC3A call 0x000D1B40
    c.esi = c.esi - R32(c.esp + 0xCu);  // 0031AC3F sub esi, [esp+0x0C]
    c.eax = c.esi;  // 0031AC43 mov eax, esi
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0031AC45 cdq
    Push(c, c.edx);  // 0031AC46 push edx
    Push(c, c.eax);  // 0031AC47 push eax
    CallAt(c, 0x000D1610, 0x0031AC4D);  // 0031AC48 call 0x000D1610
    c.esp = c.esp + 0x10u;  // 0031AC4D add esp, 0x10
    ua = c.eax;
    c.esi = Pop(c);  // 0031AC52 pop esi
    if (int32_t(ua) <= 0) {  // 0031AC53 jnle 0x0031AC5A
        c.eax = 0x1u;  // 0031AC55 mov eax, 0x01
    }
    c.esp = c.esp + 0x20u;  // 0031AC5A add esp, 0x20
    return Ret(c);  // 0031AC5D ret
}

// UIScreen_ExitOrCloseB (0031A860): UIScreen_ExitOrClose with the flag at +0x40, the list +0x50 cleared on exit and +0xb4 on closing
void UIScreen_ExitOrCloseB(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 0031A860 push edi
    c.edi = c.ecx;  // 0031A861 mov edi, ecx
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x40u)));  // 0031A863 mov al, byte ptr [edi+0x40]
    if ((c.eax & 0xFF) == 0) {  // 0031A868 jnz 0x0031A89A
        Push(c, c.esi);  // 0031A86A push esi
        c.esi = R32(c.edi + 0x34u);  // 0031A86B mov esi, [edi+0x34]
        if (c.esi != 0) {  // 0031A870 jz 0x0031A877
            CallAt(c, 0x00310010, 0x0031A877);  // 0031A872 call 0x00310010
        }
        c.eax = R32(c.edi + 0x38u);  // 0031A877 mov eax, [edi+0x38]
        ua = c.eax;
        c.esi = Pop(c);  // 0031A87C pop esi
        if (ua != 0) {  // 0031A87D jz 0x0031A886
            c.ecx = c.eax;  // 0031A87F mov ecx, eax
            c.eax = R32(c.ecx);  // 0031A881 mov eax, [ecx]
            CallAt(c, R32(c.eax + 0x3Cu), 0x0031A886);  // 0031A883 call [eax+0x3C]
        }
        c.ecx = c.edi + 0x50u;  // 0031A886 lea ecx, [edi+0x50]
        Push(c, c.ecx);  // 0031A889 push ecx
        CallAt(c, 0x0005E270, 0x0031A88F);  // 0031A88A call 0x0005E270
        c.esp = c.esp + 0x4u;  // 0031A88F add esp, 0x04
        c.ecx = c.edi;  // 0031A892 mov ecx, edi
        c.edi = Pop(c);  // 0031A894 pop edi
        return Jump(c, 0x00314C30);  // 0031A895 jmp 0x00314C30
    }
    c.edx = c.edi + 0xB4u;  // 0031A89A lea edx, [edi+0xB4]
    Push(c, c.edx);  // 0031A8A0 push edx
    CallAt(c, 0x0005E270, 0x0031A8A6);  // 0031A8A1 call 0x0005E270
    c.eax = R32(c.edi + 0x38u);  // 0031A8A6 mov eax, [edi+0x38]
    c.esp = c.esp + 0x4u;  // 0031A8A9 add esp, 0x04
    if (c.eax != 0) {  // 0031A8AE jz 0x0031A8B8
        c.ecx = c.eax;  // 0031A8B0 mov ecx, eax
        c.eax = R32(c.ecx);  // 0031A8B2 mov eax, [ecx]
        c.edi = Pop(c);  // 0031A8B4 pop edi
        return Jump(c, R32(c.eax + 0x3Cu));  // 0031A8B5 jmp [eax+0x3C]
    }
    c.edi = Pop(c);  // 0031A8B8 pop edi
    return Ret(c);  // 0031A8B9 ret
}

// BonusViewer_Close (0031A6B0): the bonus viewer (esi) closed: the helpbar text set back to BONUS_HELPBAR_FULLSCREEN (+0x38, vtable +0x6c), +0x40 cleared, 0x64660, its texture +0x4c released (0x63630) and cleared, its movie +0x44 (unless -1) stopped (0xcac90) with its buffer +0x48 freed (0x939b0), +0x48 cleared, then 0x31a490 (jumped to, the viewer in eax)
void BonusViewer_Close(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esi + 0x38u);  // 0031A6B0 mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 0031A6B3 mov eax, [ecx]
    Push(c, 0x82B618u);  // 0031A6B5 push 0x82B618
    CallAt(c, R32(c.eax + 0x6Cu), 0x0031A6BD);  // 0031A6BA call [eax+0x6C]
    W8(c.esi + 0x40u, uint8_t(0x0u));  // 0031A6BD mov byte ptr [esi+0x40], 0x00
    CallAt(c, 0x00064660, 0x0031A6C6);  // 0031A6C1 call 0x00064660
    c.eax = R32(c.esi + 0x4Cu);  // 0031A6C6 mov eax, [esi+0x4C]
    if (c.eax != 0) {  // 0031A6CB jz 0x0031A6D6
        Push(c, c.eax);  // 0031A6CD push eax
        CallAt(c, 0x00063630, 0x0031A6D3);  // 0031A6CE call 0x00063630
        c.esp = c.esp + 0x4u;  // 0031A6D3 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x44u);  // 0031A6D6 mov eax, [esi+0x44]
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esi + 0x4Cu, 0x0u);  // 0031A6DC mov dword ptr [esi+0x4C], 0x00
    if (ua == ub) goto loc_0031A6FE;  // 0031A6E3 jz 0x0031A6FE
    Push(c, c.eax);  // 0031A6E5 push eax
    CallAt(c, 0x000CAC90, 0x0031A6EB);  // 0031A6E6 call 0x000CAC90
    c.eax = R32(c.esi + 0x48u);  // 0031A6EB mov eax, [esi+0x48]
    c.esp = c.esp + 0x4u;  // 0031A6EE add esp, 0x04
    if (c.eax == 0) goto loc_0031A6FE;  // 0031A6F3 jz 0x0031A6FE
    Push(c, c.eax);  // 0031A6F5 push eax
    CallAt(c, 0x000939B0, 0x0031A6FB);  // 0031A6F6 call 0x000939B0
    c.esp = c.esp + 0x4u;  // 0031A6FB add esp, 0x04
loc_0031A6FE:
    W32(c.esi + 0x48u, 0x0u);  // 0031A6FE mov dword ptr [esi+0x48], 0x00
    c.eax = c.esi;  // 0031A705 mov eax, esi
    return Jump(c, 0x0031A490);  // 0031A707 jmp 0x0031A490
}

// FE_ResumeGame (0032DD30): the game resumed from the pause menu (ecx; an argument, ret 4): 0x2b6ba0 (eax 0x95f4c4), cl_paused set to 0 (Cvar_Set 0x29c030 forced), 0x95f919 cleared, 0x8dce69 from +0x40
void FE_ResumeGame(X86Context& c) {
    c.eax = R32(0x95F4C4u);  // 0032DD30 mov eax, [0x0095F4C4]
    Push(c, c.esi);  // 0032DD35 push esi
    c.esi = c.ecx;  // 0032DD36 mov esi, ecx
    CallAt(c, 0x002B6BA0, 0x0032DD3D);  // 0032DD38 call 0x002B6BA0
    Push(c, 0x1u);  // 0032DD3D push 0x01
    Push(c, 0x82E098u);  // 0032DD3F push 0x82E098
    Push(c, 0x82CA00u);  // 0032DD44 push 0x82CA00
    CallAt(c, 0x0029C030, 0x0032DD4E);  // 0032DD49 call 0x0029C030
    W8(0x95F919u, uint8_t(0x0u));  // 0032DD4E mov byte ptr [0x0095F919], 0x00
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x40u)));  // 0032DD55 mov al, byte ptr [esi+0x40]
    c.esp = c.esp + 0xCu;  // 0032DD58 add esp, 0x0C
    W8(0x8DCE69u, uint8_t((c.eax & 0xFF)));  // 0032DD5B mov byte ptr [0x008DCE69], al
    c.esi = Pop(c);  // 0032DD60 pop esi
    return Ret(c, 0x4);  // 0032DD61 ret 0x04
}

// FE_ResumeGameB (0032DD70): the same with 0x95f919 cleared first
void FE_ResumeGameB(X86Context& c) {
    c.eax = R32(0x95F4C4u);  // 0032DD70 mov eax, [0x0095F4C4]
    Push(c, c.esi);  // 0032DD75 push esi
    c.esi = c.ecx;  // 0032DD76 mov esi, ecx
    W8(0x95F919u, uint8_t(0x0u));  // 0032DD78 mov byte ptr [0x0095F919], 0x00
    CallAt(c, 0x002B6BA0, 0x0032DD84);  // 0032DD7F call 0x002B6BA0
    Push(c, 0x1u);  // 0032DD84 push 0x01
    Push(c, 0x82E098u);  // 0032DD86 push 0x82E098
    Push(c, 0x82CA00u);  // 0032DD8B push 0x82CA00
    CallAt(c, 0x0029C030, 0x0032DD95);  // 0032DD90 call 0x0029C030
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x40u)));  // 0032DD95 mov al, byte ptr [esi+0x40]
    c.esp = c.esp + 0xCu;  // 0032DD98 add esp, 0x0C
    W8(0x8DCE69u, uint8_t((c.eax & 0xFF)));  // 0032DD9B mov byte ptr [0x008DCE69], al
    c.esi = Pop(c);  // 0032DDA0 pop esi
    return Ret(c, 0x4);  // 0032DDA1 ret 0x04
}

// FE_Reboot (0032DD00): g_reloading set to 1 (Cvar_Set forced), 0x95ee08 set, and reboot run (0x2b1eb0). al 1
void FE_Reboot(X86Context& c) {
    Push(c, 0x1u);  // 0032DD00 push 0x01
    Push(c, 0x82E058u);  // 0032DD02 push 0x82E058
    Push(c, 0x82C89Cu);  // 0032DD07 push 0x82C89C
    W8(0x95EE08u, uint8_t(0x1u));  // 0032DD0C mov byte ptr [0x0095EE08], 0x01
    CallAt(c, 0x0029C030, 0x0032DD18);  // 0032DD13 call 0x0029C030
    c.esp = c.esp + 0xCu;  // 0032DD18 add esp, 0x0C
    c.eax = 0x82C894u;  // 0032DD1B mov eax, 0x82C894
    CallAt(c, 0x002B1EB0, 0x0032DD25);  // 0032DD20 call 0x002B1EB0
    SetLow8(c.eax, 0x1u);  // 0032DD25 mov al, 0x01
    return Ret(c);  // 0032DD27 ret
}

// UIScreen_EnterWithSound (0031F480): a screen's (ecx) entry (0x314b20), the sound 0xe of the bank 0x8dcf18 played (0x55e40, 0x56720 on it), and 0x95f6fc +0x4474 set
void UIScreen_EnterWithSound(X86Context& c) {
    CallAt(c, 0x00314B20, 0x0031F485);  // 0031F480 call 0x00314B20
    c.eax = R32(0x8DCF18u);  // 0031F485 mov eax, [0x008DCF18]
    Push(c, 0xEu);  // 0031F48A push 0x0E
    Push(c, c.eax);  // 0031F48C push eax
    CallAt(c, 0x00055E40, 0x0031F492);  // 0031F48D call 0x00055E40
    c.ecx = c.eax;  // 0031F492 mov ecx, eax
    CallAt(c, 0x00056720, 0x0031F499);  // 0031F494 call 0x00056720
    c.ecx = R32(0x95F6FCu);  // 0031F499 mov ecx, [0x0095F6FC]
    W8(c.ecx + 0x4474u, uint8_t(0x1u));  // 0031F49F mov byte ptr [ecx+0x4474], 0x01
    return Ret(c);  // 0031F4A6 ret
}

// UIScreen_OnCommand (00331550): a screen's (ecx) command (the argument, ret 4): 10 runs 0x329330; 11 runs 0x331340 and shows the screen 0x95f8fc with 0 (its vtable +0xc, jumped to); others nothing
void UIScreen_OnCommand(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 00331550 mov eax, [esp+0x04]
    ua = c.eax; ub = 0xAu;
    c.eax = c.eax - 0xAu;  // 00331554 sub eax, 0x0A
    Push(c, c.esi);  // 00331557 push esi
    c.esi = c.ecx;  // 00331558 mov esi, ecx
    if (ua != ub) {  // 0033155A jz 0x00331578
        c.eax = c.eax - 1u;  // 0033155C dec eax
        if (c.eax != 0) goto loc_0033157D;  // 0033155D jnz 0x0033157D
        CallAt(c, 0x00331340, 0x00331564);  // 0033155F call 0x00331340
        c.ecx = R32(0x95F8FCu);  // 00331564 mov ecx, [0x0095F8FC]
        c.eax = R32(c.ecx);  // 0033156A mov eax, [ecx]
        c.esi = Pop(c);  // 0033156C pop esi
        W32(c.esp + 0x4u, 0x0u);  // 0033156D mov dword ptr [esp+0x04], 0x00
        return Jump(c, R32(c.eax + 0xCu));  // 00331575 jmp [eax+0x0C]
    }
    CallAt(c, 0x00329330, 0x0033157D);  // 00331578 call 0x00329330
loc_0033157D:
    c.esi = Pop(c);  // 0033157D pop esi
    return Ret(c, 0x4);  // 0033157E ret 0x04
}

// UIScreen_BackToMenu (003310B0): 0x331030 with the screen's +0xd4 in esi, then the screen 0x95f8f8 shown in mode 3 (its vtable +0xc, jumped to)
void UIScreen_BackToMenu(X86Context& c) {
    Push(c, c.esi);  // 003310B0 push esi
    c.esi = R32(c.ecx + 0xD4u);  // 003310B1 mov esi, [ecx+0xD4]
    CallAt(c, 0x00331030, 0x003310BC);  // 003310B7 call 0x00331030
    c.ecx = R32(0x95F8F8u);  // 003310BC mov ecx, [0x0095F8F8]
    c.eax = R32(c.ecx);  // 003310C2 mov eax, [ecx]
    c.esi = Pop(c);  // 003310C4 pop esi
    W32(c.esp + 0x4u, 0x3u);  // 003310C5 mov dword ptr [esp+0x04], 0x03
    return Jump(c, R32(c.eax + 0xCu));  // 003310CD jmp [eax+0x0C]
}
}  // namespace
DECOMP_FUNC(00324E40) { decomp::Profile_SelectSlot(ctx); }
DECOMP_FUNC(00322B30) { decomp::FE_FindLocalizedTexture(ctx); }
DECOMP_FUNC(003210F0) { decomp::UIElement_SetTween(ctx); }
DECOMP_FUNC(0031F370) { decomp::UIScreen_UpdateFlash(ctx); }
DECOMP_FUNC(0031EC90) { decomp::UIScreen_ExitA(ctx); }
DECOMP_FUNC(0031ED50) { decomp::UIScreen_ExitB(ctx); }
DECOMP_FUNC(0031E630) { decomp::UIScreen_UpdateFade(ctx); }
DECOMP_FUNC(0031DD90) { decomp::UIScreen_ExitC(ctx); }
DECOMP_FUNC(0031DF90) { decomp::UIScreen_EnterOptions(ctx); }
DECOMP_FUNC(003308A0) { decomp::UIScreenCaption_Construct(ctx); }
DECOMP_FUNC(0032DC70) { decomp::FE_RestartMission(ctx); }
DECOMP_FUNC(0032E590) { decomp::UIList_SelectPrev(ctx); }
DECOMP_FUNC(0032D710) { decomp::UIScreen_ShowControllerDisconnected(ctx); }
DECOMP_FUNC(0031B0E0) { decomp::UIScreen_ExitWhenActive(ctx); }
DECOMP_FUNC(0031BB50) { decomp::UIScreen_ExitOrClose(ctx); }
DECOMP_FUNC(0031BC10) { decomp::UIScreen_EnterList(ctx); }
DECOMP_FUNC(0031AAE0) { decomp::UIScreen_ExitClearList(ctx); }
DECOMP_FUNC(0031AB60) { decomp::UIScreen_EnterBonus(ctx); }
DECOMP_FUNC(0031AC10) { decomp::Save_HasFreeSpace(ctx); }
DECOMP_FUNC(0031A860) { decomp::UIScreen_ExitOrCloseB(ctx); }
DECOMP_FUNC(0031A6B0) { decomp::BonusViewer_Close(ctx); }
DECOMP_FUNC(0032DD30) { decomp::FE_ResumeGame(ctx); }
DECOMP_FUNC(0032DD70) { decomp::FE_ResumeGameB(ctx); }
DECOMP_FUNC(0032DD00) { decomp::FE_Reboot(ctx); }
DECOMP_FUNC(0031F480) { decomp::UIScreen_EnterWithSound(ctx); }
DECOMP_FUNC(00331550) { decomp::UIScreen_OnCommand(ctx); }
DECOMP_FUNC(003310B0) { decomp::UIScreen_BackToMenu(ctx); }

// ---- from fe_input.cpp ----
// The front end's menus answering the pad: up, down, left, right, A and back on the bonus, special, gameplay,
// controller, pause and advanced options screens, what each does when it is left or shown again (its selection
// restored), and the small helpers that drop a bonus screen's loaded picture, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Every screen is a UIMenu (ui_menu.cpp, fe_draw.cpp): +8 its screen manager, +0x22 the selected item (16-bit), +0x38
// its help bar. Its vtable: +0x10 refresh, +0x88 select (index, flag), +0xb0 / +0xb4 the previous / next item; the
// handlers sit at +0x40 (shown again), +0x44 (left), +0x50 up, +0x54 down, +0x58 left, +0x5c right, +0x60 A, +0x64
// back, each thiscall taking one stack argument it does not read. A bonus screen streams one picture at a time from
// the disc: a texture, the open file's handle and its buffer, which the release helpers drop (the bound textures
// reset first). The screens' own helpers take the menu in a register (eax, esi, ebx or edi, as the game's code
// passes it); every method gets the vtable in the register the game's code loads it into.
namespace decomp {
namespace {

constexpr uint32_t kResetBindings = 0x00064660;  // nglResetDeviceBindings
constexpr uint32_t kCloseFile = 0x000CAC90;      // a pack file closed (cdecl)

// the game's stack depth for the life of the scope with one register pushed there, as the game's push does
struct Pushed {
    uint32_t saved;
    explicit Pushed(uint32_t value) : saved(t_ctx->esp) {
        t_ctx->esp -= 4;
        kernel::W32(t_ctx->esp, value);
    }
    ~Pushed() { t_ctx->esp = saved; }
};

// a bonus picture dropped: the bound textures reset, the texture released (the pointer cleared when clear_texture),
// the file closed and its buffer freed when one is open, the buffer pointer cleared; eax the last call's or value read
uint32_t ReleaseImage(uint32_t menu, uint32_t texture, uint32_t file, uint32_t buffer, bool clear_texture) {
    uint32_t eax = Call(kResetBindings, {});
    eax = at<uint32_t>(menu, texture);
    if (eax != 0) eax = Call(kReleaseTexture, {eax});
    eax = at<uint32_t>(menu, file);
    if (clear_texture) at<uint32_t>(menu, texture) = 0;
    if (eax != 0xFFFFFFFFu) {
        eax = Call(kCloseFile, {eax});
        eax = at<uint32_t>(menu, buffer);
        if (eax != 0) eax = Call(kAlignedFree, {eax});
    }
    at<uint32_t>(menu, buffer) = 0;
    return eax;
}
}  // namespace
uint32_t FE_BonusVehicleReleaseImage(uint32_t menu);
uint32_t FE_BonusConceptReleaseImage(uint32_t menu);
uint32_t FE_BonusWeaponReleaseImage(uint32_t menu);

// the bonus materials' picture dropped (texture +0x90 left as it is, file +0x88, buffer +0x8c)
uint32_t FE_BonusMainReleaseImage(uint32_t menu) { return ReleaseImage(menu, 0x90, 0x88, 0x8C, false); }
}  // namespace

// the release helpers: the menu in esi
DECOMP_FUNC(0030DB00) {
    ctx.eax = decomp::FE_BonusVehicleReleaseImage(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0030DAA0) {
    ctx.eax = decomp::FE_BonusConceptReleaseImage(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0030DB60) {
    ctx.eax = decomp::FE_BonusWeaponReleaseImage(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// the special concept's picture dropped (texture +0x4c cleared, file +0x44, buffer +0x48)
static void FE_BonusCEReleaseImage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.edi);  // 0030C010 push edi
    CallAt(c, 0x00064660, 0x0030C016);  // 0030C011 call 0x00064660
    c.eax = R32(c.esi + 0x4Cu);  // 0030C016 mov eax, [esi+0x4C]
    c.edi = 0u;  // 0030C019 xor edi, edi
    if (c.eax != c.edi) {  // 0030C01D jz 0x0030C028
        Push(c, c.eax);  // 0030C01F push eax
        CallAt(c, 0x00063630, 0x0030C025);  // 0030C020 call 0x00063630
        c.esp = c.esp + 0x4u;  // 0030C025 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x44u);  // 0030C028 mov eax, [esi+0x44]
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esi + 0x4Cu, c.edi);  // 0030C02E mov [esi+0x4C], edi
    if (ua == ub) goto loc_0030C04C;  // 0030C031 jz 0x0030C04C
    Push(c, c.eax);  // 0030C033 push eax
    CallAt(c, 0x000CAC90, 0x0030C039);  // 0030C034 call 0x000CAC90
    c.eax = R32(c.esi + 0x48u);  // 0030C039 mov eax, [esi+0x48]
    c.esp = c.esp + 0x4u;  // 0030C03C add esp, 0x04
    if (c.eax == c.edi) goto loc_0030C04C;  // 0030C041 jz 0x0030C04C
    Push(c, c.eax);  // 0030C043 push eax
    CallAt(c, 0x000939B0, 0x0030C049);  // 0030C044 call 0x000939B0
    c.esp = c.esp + 0x4u;  // 0030C049 add esp, 0x04
loc_0030C04C:
    W32(c.esi + 0x48u, c.edi);  // 0030C04C mov [esi+0x48], edi
    c.edi = Pop(c);  // 0030C04F pop edi
    return Ret(c);  // 0030C050 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0030C010) { decomp::exact::FE_BonusCEReleaseImage(ctx); }

DECOMP_FUNC(0030DCC0) {
    ctx.eax = decomp::FE_BonusMainReleaseImage(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// ---- from fe_items.cpp ----
// Front-end drawing helpers, decompiled: a menu item's colour set from its state, the dialog manager's backdrop and
// panel drawn, the pause overlay's fades and colours updated, a text element set up and the difficulty menu's
// pictures shown.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The UI elements are C++ objects of the game (thiscall: the object in ecx): vtable +0x3c draws a text, +0x44 a
// picture, +0x7c places an element (x, y) or sets a picture's alpha, +0x90 sets a colour (one packed word),
// +0xa0 gets a text's string (into a script string the caller releases with 0x11D640).
namespace decomp {
namespace {

// the game's stack depth for the life of the scope (the calls made meanwhile run as deep as the game's own)
struct Depth {
    uint32_t saved;
    explicit Depth(uint32_t esp) : saved(t_ctx->esp) { t_ctx->esp = esp; }
    ~Depth() { t_ctx->esp = saved; }
};
}  // namespace

// UIText_Init: a text element set up in place (vtable 0x8298B8): its strings (+0x1c the text from text, +0x54 empty),
// its id (+0x18), position (+0x2c, +0x30), scales (+0x38.. from scale, the others 0x922EB8), font flags (+0x50),
// its style (+0x5c: the two flag bytes and 4, 1 more with +0x53), alpha 1, layer 4; a fade (+0x24 vtable, the time
// clamped to 0..0x83EB9C plus seconds * 1000, by 0x83EC68) unless the style is 8 (then +8 the raw time)
uint32_t UIText_Init(uint32_t self, uint32_t id, uint32_t text, uint32_t x, uint32_t y, int32_t time, int32_t seconds,
                     uint32_t scale, uint8_t flags_a, uint8_t flags_b, uint32_t font) {
    at<uint8_t>(self, 0x10) = 4;
    at<uint32_t>(self, 4) = Bits(g(0x0083EB20));
    at<uint32_t>(self, 0) = 0x008298B8;
    CallReg(&X86Context::ecx, self + 0x1C, 0x0011D5D0, {0});
    const uint32_t dflt = title_global<uint32_t>(0x00922EB8);
    for (uint32_t k = 0x20; k <= 0x4C; k += 4) at<uint32_t>(self, k) = dflt;
    at<uint32_t>(self, 0x50) = 0;
    CallReg(&X86Context::ecx, self + 0x54, 0x0011D5D0, {0});
    at<uint32_t>(self, 0x18) = id;
    CallReg(&X86Context::ecx, self + 0x1C, 0x0011DD20, {text});
    at<uint32_t>(self, 0x2C) = x;
    at<uint32_t>(self, 0x30) = y;
    at<uint32_t>(self, 0x34) = 0;
    float t = float(time);
    if (seconds == 8) {
        at<float>(self, 8) = t;
    } else {
        if (0.0f > t) t = 0.0f;
        else if (t > g(0x0083EB9C)) t = g(0x0083EB9C);
        float fade = float(Wrap(uint32_t(seconds) * 1000u));
        fade = fade + t;
        fade = fade * g(0x0083EC68);
        VCall(self, 0x24, {Bits(fade)});
    }
    at<uint32_t>(self, 0x38) = scale;
    at<uint32_t>(self, 0x3C) = scale;
    at<uint32_t>(self, 0x40) = 0;
    at<uint32_t>(self, 0x44) = scale;
    at<uint32_t>(self, 0x48) = scale;
    at<uint32_t>(self, 0x4C) = 0;
    at<uint32_t>(self, 0x58) = 0xFFFFFFFF;
    at<uint32_t>(self, 0x50) = font;
    CallReg(&X86Context::ecx, self + 0x54, 0x0011DD20, {kEmpty});
    const uint8_t style = uint8_t(flags_b | flags_a | 4);
    at<uint32_t>(self, 0x14) = 0;
    at<uint8_t>(self, 0x5C) = style;
    if (at<uint8_t>(self, 0x53) != 0) at<uint8_t>(self, 0x5C) = style | 1;
    return self;
}

}  // namespace

// the text in esi, ten arguments (ret 0x28); eax the text
DECOMP_FUNC(00315B10) {
    using decomp::Arg;
    ctx.eax = decomp::UIText_Init(ctx.esi, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), int32_t(Arg(ctx, 4)),
                                  int32_t(Arg(ctx, 5)), Arg(ctx, 6), uint8_t(Arg(ctx, 7)), uint8_t(Arg(ctx, 8)),
                                  Arg(ctx, 9));
    ctx.esp += 4 + 0x28;
}

// the menu in edi, the selected one on the stack (ret 4)
namespace decomp::exact {
// FE_SetDifficultyPicture: the difficulty menu's three pictures (named by 0x82B24C and the number, found in the
// panel +0x34 by 0x321650 and then by their place in its list; not found reads the slot before the list) shown for
// selected and hidden for the others; the menu's two arrows (+0x3c, +0x40) by its selection (+0x22: first, last or
// between)
static void FE_SetDifficultyPicture(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 00325D60 sub esp, 0x0C
    Push(c, c.ebx);  // 00325D63 push ebx
    Push(c, c.ebp);  // 00325D64 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 00325D65 mov ebp, [esp+0x18]
    Push(c, c.esi);  // 00325D69 push esi
    c.ebx = 0u;  // 00325D6A xor ebx, ebx
    c.esp = c.esp;  // 00325D6C lea esp, [esp]
loc_00325D70:
    Push(c, c.ebx);  // 00325D70 push ebx
    c.eax = c.esp + 0x10u;  // 00325D71 lea eax, [esp+0x10]
    Push(c, 0x82B24Cu);  // 00325D75 push 0x82B24C
    Push(c, c.eax);  // 00325D7A push eax
    CallAt(c, 0x001EE901, 0x00325D80);  // 00325D7B call 0x001EE901
    c.esi = R32(c.edi + 0x34u);  // 00325D80 mov esi, [edi+0x34]
    c.esp = c.esp + 0xCu;  // 00325D83 add esp, 0x0C
    if (c.ebx != c.ebp) goto loc_00325DBF;  // 00325D88 jnz 0x00325DBF
    c.ecx = c.esp + 0xCu;  // 00325D8A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00325D8E push ecx
    c.eax = c.esi;  // 00325D8F mov eax, esi
    CallAt(c, 0x00321650, 0x00325D96);  // 00325D91 call 0x00321650
    c.edx = R32(c.esi);  // 00325D96 mov edx, [esi]
    c.esi = R32(c.esi + 0x8u);  // 00325D98 mov esi, [esi+0x08]
    c.ecx = c.edx;  // 00325D9B mov ecx, edx
    c.esi = c.edx + c.esi * 4;  // 00325D9D lea esi, [edx+esi*4]
    if (c.ecx == c.esi) goto loc_00325DAF;  // 00325DA2 jz 0x00325DAF
loc_00325DA4:
    if (c.eax == R32(c.ecx)) goto loc_00325DB6;  // 00325DA6 jz 0x00325DB6
    c.ecx = c.ecx + 0x4u;  // 00325DA8 add ecx, 0x04
    if (c.ecx != c.esi) goto loc_00325DA4;  // 00325DAD jnz 0x00325DA4
loc_00325DAF:
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 00325DAF or ecx, 0xFFFFFFFF
    Push(c, 0x1u);  // 00325DB2 push 0x01
    goto loc_00325DF0;  // 00325DB4 jmp 0x00325DF0
loc_00325DB6:
    c.ecx = c.ecx - c.edx;  // 00325DB6 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 00325DB8 sar ecx, 0x02
    Push(c, 0x1u);  // 00325DBB push 0x01
    goto loc_00325DF0;  // 00325DBD jmp 0x00325DF0
loc_00325DBF:
    c.eax = c.esp + 0xCu;  // 00325DBF lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00325DC3 push eax
    c.eax = c.esi;  // 00325DC4 mov eax, esi
    CallAt(c, 0x00321650, 0x00325DCB);  // 00325DC6 call 0x00321650
    c.edx = R32(c.esi);  // 00325DCB mov edx, [esi]
    c.esi = R32(c.esi + 0x8u);  // 00325DCD mov esi, [esi+0x08]
    c.ecx = c.edx;  // 00325DD0 mov ecx, edx
    c.esi = c.edx + c.esi * 4;  // 00325DD2 lea esi, [edx+esi*4]
    if (c.ecx == c.esi) goto loc_00325DEB;  // 00325DD7 jz 0x00325DEB
    c.esp = c.esp;  // 00325DD9 lea esp, [esp]
loc_00325DE0:
    if (c.eax == R32(c.ecx)) goto loc_00325E2B;  // 00325DE2 jz 0x00325E2B
    c.ecx = c.ecx + 0x4u;  // 00325DE4 add ecx, 0x04
    if (c.ecx != c.esi) goto loc_00325DE0;  // 00325DE9 jnz 0x00325DE0
loc_00325DEB:
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 00325DEB or ecx, 0xFFFFFFFF
loc_00325DEE:
    Push(c, 0x0u);  // 00325DEE push 0x00
loc_00325DF0:
    c.ecx = R32(c.edx + c.ecx * 4);  // 00325DF0 mov ecx, [edx+ecx*4]
    c.edx = R32(c.ecx);  // 00325DF3 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x34u), 0x00325DF8);  // 00325DF5 call [edx+0x34]
    c.ebx = c.ebx + 1u;  // 00325DF8 inc ebx
    if (int32_t(c.ebx) < int32_t(0x3u)) goto loc_00325D70;  // 00325DFC jl 0x00325D70
    SetLow16(c.eax, uint32_t(R16(c.edi + 0x22u)));  // 00325E02 mov ax, word ptr [edi+0x22]
    ua = (c.eax & 0xFFFF);
    c.ecx = R32(c.edi + 0x3Cu);  // 00325E09 mov ecx, [edi+0x3C]
    c.esi = Pop(c);  // 00325E0C pop esi
    c.ebp = Pop(c);  // 00325E0D pop ebp
    c.ebx = Pop(c);  // 00325E0E pop ebx
    if (ua != 0) goto loc_00325E32;  // 00325E0F jnz 0x00325E32
    c.eax = R32(c.ecx);  // 00325E11 mov eax, [ecx]
    Push(c, 0x0u);  // 00325E13 push 0x00
loc_00325E15:
    CallAt(c, R32(c.eax + 0x7Cu), 0x00325E18);  // 00325E15 call [eax+0x7C]
    c.ecx = R32(c.edi + 0x40u);  // 00325E18 mov ecx, [edi+0x40]
    c.edx = R32(c.ecx);  // 00325E1B mov edx, [ecx]
    Push(c, 0x3F800000u);  // 00325E1D push 0x3F800000
    CallAt(c, R32(c.edx + 0x7Cu), 0x00325E25);  // 00325E22 call [edx+0x7C]
    c.esp = c.esp + 0xCu;  // 00325E25 add esp, 0x0C
    return Ret(c, 0x4);  // 00325E28 ret 0x04
loc_00325E2B:
    c.ecx = c.ecx - c.edx;  // 00325E2B sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 00325E2D sar ecx, 0x02
    goto loc_00325DEE;  // 00325E30 jmp 0x00325DEE
loc_00325E32:
    ua = (c.eax & 0xFFFF); ub = 0x1u;
    c.eax = R32(c.ecx);  // 00325E36 mov eax, [ecx]
    Push(c, 0x3F800000u);  // 00325E38 push 0x3F800000
    if (ua == ub) goto loc_00325E15;  // 00325E3D jz 0x00325E15
    CallAt(c, R32(c.eax + 0x7Cu), 0x00325E42);  // 00325E3F call [eax+0x7C]
    c.ecx = R32(c.edi + 0x40u);  // 00325E42 mov ecx, [edi+0x40]
    c.edx = R32(c.ecx);  // 00325E45 mov edx, [ecx]
    Push(c, 0x0u);  // 00325E47 push 0x00
    CallAt(c, R32(c.edx + 0x7Cu), 0x00325E4C);  // 00325E49 call [edx+0x7C]
    c.esp = c.esp + 0xCu;  // 00325E4C add esp, 0x0C
    return Ret(c, 0x4);  // 00325E4F ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00325D60) { decomp::exact::FE_SetDifficultyPicture(ctx); }

// ---- from fe_misc.cpp ----
// Front-end leftovers, decompiled: the memory unit's "not enough blocks" message and the three free space checks that
// show it, the profile keyboard's backspace, the HUD weapon name's construction, a save slot's (and every slot's) set
// up, a profile's defaults, the profile menu's choice of a save slot and its slot texts, the autosave menu's slots
// read, and the difficulty menu's set up.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t X86Context::*kEax = &X86Context::eax;
constexpr uint32_t X86Context::*kEcx = &X86Context::ecx;
constexpr uint32_t X86Context::*kEdx = &X86Context::edx;
constexpr uint32_t X86Context::*kEbx = &X86Context::ebx;
constexpr uint32_t X86Context::*kEsi = &X86Context::esi;

// FE_CheckStartupStorage (the screen, ret 4): at start up the save device checked: the profile's devices read
// (0x31acf0), the device 8 selected (0xd0c90) and its free space read into the game's frame (0xd1b40, 8 words, the
// device flag the seventh); without a device (MemDlg_CheckSaveDevice) the dialog's screen manager refreshed
// (0x31f6e0) and the screens (0x95f8f8) told (+0xc with 0); then with room (MemDlg_CheckFreeSpace, the screen, al the
// flag) the profile's +0x11e4 cleared and the same refresh
uint32_t FE_CheckStartupStorage(uint32_t screen) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    const uint32_t local = entry - 0x40;
    c.esp = entry - 0x48;  // sub esp 0x40, push esi, edi
    title_global<uint8_t>(0x008D50DD) = 0;
    CallRegs(0x0031ACF0, {{kEax, title_global<uint32_t>(0x0095F480)}}, {});
    for (uint32_t i = 0; i < 8; i++) kernel::W32(local + i * 4, 0);
    for (uint32_t i = 0; i < 8; i++) kernel::W32(local + 0x20 + i * 4, 0);
    Call(0x000D0C90, {8});
    c.esp = entry - 0x4C;  // the 8 stays on the stack
    const uint32_t status = Call(0x000D1B40, {local + 0x20});
    c.esp = entry - 0x48;
    uint32_t eax = CallRegs(0x003345D0, {{kEax, status}}, {kernel::R32(local + 0x38) != 0 ? 1u : 0u});
    c.esp = entry - 0x40;
    if ((eax & 0xFF) == 0) {
        CallRegs(0x0031F6E0, {{kEax, title_global<uint32_t>(0x0095F900)}}, {});
        const uint32_t screens = title_global<uint32_t>(0x0095F8F8);
        eax = CallRegs(at<uint32_t>(at<uint32_t>(screens, 0), 0x0C), {{kEcx, screens}, {kEax, at<uint32_t>(screens, 0)}}, {0});
    }
    eax = (eax & ~0xFFu) | (kernel::R32(local + 0x38) != 0 ? 1u : 0u);
    eax = CallRegs(0x003344E0, {{kEcx, screen}, {kEax, eax}}, {});
    if (eax & 0xFF) {
        at<uint8_t>(title_global<uint32_t>(0x0095F480), 0x11E4) = 0;
        CallRegs(0x0031F6E0, {{kEax, title_global<uint32_t>(0x0095F900)}}, {});
        const uint32_t screens = title_global<uint32_t>(0x0095F8F8);
        eax = CallRegs(at<uint32_t>(at<uint32_t>(screens, 0), 0x0C), {{kEcx, screens}, {kEdx, at<uint32_t>(screens, 0)}}, {0});
    }
    c.esp = entry;
    return eax;
}

// FE_ProfileSelect (eax the save slot; the profile menu, ret 4): the menu's +0x34 cleared; with room
// (MemDlg_CheckFreeSpace2) the slot made current (g_saves +0x11ec); a used slot (the menu's +0x6c + 12 slot) asks
// first: the overwrite question (0x82ae6c) with its yes (0x82c8b8: 0x334c70) and no (0x82c8a8: 0x30d2f0) buttons, the
// second selected (+0x22 1, +0x5a 1) and laid out (0x31f4b0); an empty one is taken at once: +0x54 cleared, for a new
// profile (+0x4c 3) a default profile made in the frame (0x32cf50, its +0 0 and +0xe8 -1), copied into the profile
// 0x8dce30 (0x311f90) and applied (0x332e20), then the menu's save started (0x334b70)
uint32_t FE_ProfileSelect(uint32_t slot, uint32_t menu) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    c.esp = entry - 0x3AC;  // sub esp 0x3a4, push ebp, esi
    at<uint8_t>(menu, 0x34) = 0;
    uint32_t eax = CallRegs(0x00335460, {{kEax, slot}, {kEsi, slot}, {&X86Context::ebp, menu}}, {});
    if ((eax & 0xFF) == 0) {
        c.esp = entry;
        return eax;
    }
    const uint32_t saves = title_global<uint32_t>(0x0095F480);
    at<uint32_t>(saves, 0x11EC) = slot;
    const uint32_t ecx = slot * 3 + 0x1B;
    c.esp = entry - 0x3B0;  // push edi
    if (at<uint8_t>(menu, ecx * 4) != 0) {
        at<uint8_t>(menu, 0x54) = 0;
        if (at<uint32_t>(menu, 0x4C) == 3) {
            const uint32_t profile = entry - 0x3A4;
            title_global<uint8_t>(profile) = 0;
            kernel::W32(profile + 0xE8, 0xFFFFFFFFu);
            CallRegs(0x0032CF50, {{kEax, saves}, {kEcx, ecx}, {kEsi, profile}, {&X86Context::ebp, menu}}, {});
            const uint32_t copy = CallRegs(0x00311F90, {{kEax, 0x008DCE30}, {kEcx, profile}, {kEsi, profile}, {&X86Context::ebp, menu}}, {});
            CallRegs(0x00332E20, {{kEax, copy}, {kEsi, profile}, {&X86Context::edi, copy}, {&X86Context::ebp, menu}}, {});
        }
        eax = CallRegs(0x00334B70, {{kEsi, menu}, {&X86Context::ebp, menu}}, {});
        c.esp = entry;
        return eax;
    }
    uint32_t mgr = title_global<uint32_t>(0x0095F900);
    CallRegs(0x003319E0, {{kEax, 0x0082AE6C}, {kEcx, ecx}, {kEdx, mgr}, {kEsi, slot}, {&X86Context::ebp, menu}},
             {mgr, 0, 0, 0x0082DFEB, 1});
    CallRegs(0x00012320, {{kEax, title_global<uint32_t>(0x0095F900)}, {kEsi, slot}, {&X86Context::ebp, menu}}, {0x0082C8B8, 0x00334C70});
    CallRegs(0x00012320, {{kEax, title_global<uint32_t>(0x0095F900)}, {kEsi, slot}, {&X86Context::ebp, menu}}, {0x0082C8A8, 0x0030D2F0});
    mgr = title_global<uint32_t>(0x0095F900);
    uint32_t dialog = at<uint32_t>(at<uint32_t>(mgr, 4), (at<uint32_t>(mgr, 0x0C) != 0 ? 1u : 0u) * 4);
    at<uint16_t>(dialog, 0x22) = 1;
    at<uint8_t>(dialog, 0x5A) = 1;
    mgr = title_global<uint32_t>(0x0095F900);
    const uint32_t index = at<uint32_t>(mgr, 0x0C) != 0 ? 1u : 0u;
    const uint32_t list = at<uint32_t>(mgr, 4);
    dialog = at<uint32_t>(list, index * 4);
    eax = CallRegs(0x0031F4B0, {{kEax, (mgr & ~0xFFu) | 1}, {kEcx, index}, {kEdx, list}, {kEsi, at<uint32_t>(mgr, 0x0C)},
                                {&X86Context::edi, dialog}, {&X86Context::ebp, menu}}, {});
    c.esp = entry;
    return eax;
}

// FE_DifficultyMenu_Init (thiscall: the difficulty menu): its three difficulty pictures (named by 0x82b24c with 0..2
// in the game's 12-byte frame, found in the panel +0x34 by 0x321650) hidden (their +0x34 method with 0; the
// panel's element list searched for each, -1 when it is not there, as the game does), the menu refreshed (0x314b20),
// the background movie opened once (0x332030 of 0x82cacc, then its quad 0x95f458 set full screen by 0x5ded0 and
// 0x95f91a set), +0x50 1, the first difficulty shown (0x325d60 of 1) and selected (+0x22 1)
uint32_t FE_DifficultyMenu_Init(uint32_t menu) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    const uint32_t name = entry - 0x0C;
    c.esp = entry - 0x18;  // sub esp 0xc, push ebx, edi, esi
    for (uint32_t i = 0; i < 3; i++) {
        Call(0x001EE901, {name, 0x0082B24C, i});
        const uint32_t panel = at<uint32_t>(menu, 0x34);
        const uint32_t picture = CallRegs(0x00321650, {{kEax, panel}, {kEcx, name}, {kEbx, i}, {kEsi, panel}, {&X86Context::edi, menu}}, {name});
        const uint32_t list = at<uint32_t>(panel, 0), end = list + at<uint32_t>(panel, 8) * 4;
        uint32_t index = 0xFFFFFFFFu;
        for (uint32_t p = list; p != end; p += 4)
            if (at<uint32_t>(p, 0) == picture) {
                index = uint32_t(int32_t(p - list) >> 2);
                break;
            }
        const uint32_t element = at<uint32_t>(list, index * 4), vtable = at<uint32_t>(element, 0);
        CallRegs(at<uint32_t>(vtable, 0x34), {{kEax, picture}, {kEcx, element}, {kEdx, vtable}, {kEbx, i}, {kEsi, end},
                                              {&X86Context::edi, menu}}, {0});
    }
    uint32_t eax = CallRegs(0x00314B20, {{kEcx, menu}, {kEbx, 3}, {&X86Context::edi, menu}}, {});
    c.esp = entry - 0x14;  // pop esi
    eax = (eax & ~0xFFu) | title_global<uint8_t>(0x0095F91A);
    if ((eax & 0xFF) == 0) {
        eax = CallRegs(0x00332030, {{kEax, eax}, {kEbx, 1}, {&X86Context::edi, menu}}, {0x0082CACC});  // it may set only al
        if (eax & 0xFF) {
            eax = Call(0x0005DED0, {title_global<uint32_t>(0x0095F458), 0, 0, 0x44200000, 0x43F00000});
            title_global<uint8_t>(0x0095F91A) = 1;
        }
    }
    at<uint32_t>(menu, 0x50) = 1;
    eax = CallRegs(0x00325D60, {{kEax, eax}, {kEbx, 1}, {&X86Context::edi, menu}}, {1});
    at<uint16_t>(menu, 0x22) = 1;
    c.esp = entry;
    return eax;
}

// FE_SaveSlotsUpdateText (esi the save slots menu): with no device (+0x36) all four slot items show the "no device"
// text 0x82ada0 (their +0x30 method); else each slot item (+4: four items) shows "empty" (0x82ad90) when its slot is
// free (the slot's flag +0x6c, 12 bytes apart) or its name (+0x64, by its +0x34 method); the help text (+0x40, its
// +0x6c method) is 0x82c37c in mode +0x4c or on a free slot under the selection (+0x22), else 0x82b10c
uint32_t FE_SaveSlotsUpdateText(uint32_t menu, uint32_t eax) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    if (at<uint8_t>(menu, 0x36) != 0) {
        c.esp = entry - 4;  // push edi
        for (uint32_t k = 0; k < 0x10; k += 4) {
            const uint32_t items = at<uint32_t>(menu, 4), item = at<uint32_t>(items, k), vtable = at<uint32_t>(item, 0);
            eax = CallRegs(at<uint32_t>(vtable, 0x30), {{kEax, items}, {kEcx, item}, {kEdx, vtable}, {kEsi, menu}, {&X86Context::edi, k}},
                           {0x0082ADA0});
        }
        c.esp = entry;
        return eax;
    }
    for (uint32_t i = 0; i < 4; i++) {
        const uint32_t items = at<uint32_t>(menu, 4), item = at<uint32_t>(items, i * 4), vtable = at<uint32_t>(item, 0);
        if (at<uint8_t>(menu, 0x6C + i * 12) != 0)
            eax = CallRegs(at<uint32_t>(vtable, 0x30), {{kEax, items}, {kEcx, item}, {kEdx, vtable}, {kEsi, menu}}, {0x0082AD90});
        else
            eax = CallRegs(at<uint32_t>(vtable, 0x34), {{kEax, at<uint32_t>(menu, 0x64 + i * 12)}, {kEcx, item}, {kEdx, vtable}, {kEsi, menu}},
                           {at<uint32_t>(menu, 0x64 + i * 12)});
    }
    const uint32_t help = at<uint32_t>(menu, 0x40), vtable = at<uint32_t>(help, 0);
    uint32_t text = 0x0082C37C;
    if (at<uint32_t>(menu, 0x4C) == 0) {
        const uint32_t index = uint32_t(int32_t(at<int16_t>(menu, 0x22)));
        if (at<uint8_t>(menu, (index + 9) * 12) != 1) text = 0x0082B10C;
    }
    return CallRegs(at<uint32_t>(vtable, 0x6C), {{kEcx, help}, {kEdx, vtable}, {kEsi, menu}}, {text});
}
}  // namespace
}  // namespace

// the screen (ret 4)
DECOMP_FUNC(003346E0) {
    ctx.eax = decomp::FE_CheckStartupStorage(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the slot in eax; the profile menu (ret 4)
DECOMP_FUNC(00338710) {
    ctx.eax = decomp::FE_ProfileSelect(ctx.eax, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the profile in esi
namespace decomp::exact {
// Profile_SetDefaults (esi the profile): unless the profiles are locked (0x95ee09; then al that byte) a profile's
// settings set to their defaults: the volumes 25, the controls and options (+0x10..+0x42), +0x41 set when the cvar
// 0x929c0c's value (+0x1c) is below 0, +0x4c from the cvar 0x82e084 (default 0x82e098, flag 1; its integer +0x20),
// +0x50.. +0x5d, the progress words +0x60..+0xdc cleared, +0x2f0..+0x3a0. Answers the cvar's integer
static void Profile_SetDefaults(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.eax, uint32_t(R8(0x95EE09u)));  // 0032CF50 mov al, byte ptr [0x0095EE09]
    Push(c, c.ebx);  // 0032CF55 push ebx
    c.ebx = 0u;  // 0032CF56 xor ebx, ebx
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) goto loc_0032D0E7;  // 0032CF5A jnz 0x0032D0E7
    c.eax = 0x19u;  // 0032CF60 mov eax, 0x19
    W32(c.esi + 0x44u, c.eax);  // 0032CF65 mov [esi+0x44], eax
    W32(c.esi + 0x48u, c.eax);  // 0032CF68 mov [esi+0x48], eax
    c.eax = R32(0x929C0Cu);  // 0032CF6B mov eax, [0x00929C0C]
    ua = c.eax; ub = c.ebx;
    W32(c.esi + 0x10u, c.ebx);  // 0032CF72 mov [esi+0x10], ebx
    W32(c.esi + 0x14u, 0xFFFFFFFFu);  // 0032CF75 mov dword ptr [esi+0x14], 0xFFFFFFFF
    W32(c.esi + 0x18u, c.ebx);  // 0032CF7C mov [esi+0x18], ebx
    W32(c.esi + 0x1Cu, c.ebx);  // 0032CF7F mov [esi+0x1C], ebx
    W32(c.esi + 0x20u, 0x1u);  // 0032CF82 mov dword ptr [esi+0x20], 0x01
    W8(c.esi + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0032CF89 mov byte ptr [esi+0x24], bl
    W8(c.esi + 0x25u, uint8_t((c.ebx & 0xFF)));  // 0032CF8C mov byte ptr [esi+0x25], bl
    W32(c.esi + 0x28u, c.ebx);  // 0032CF8F mov [esi+0x28], ebx
    W32(c.esi + 0x2Cu, c.ebx);  // 0032CF92 mov [esi+0x2C], ebx
    W32(c.esi + 0x30u, c.ebx);  // 0032CF95 mov [esi+0x30], ebx
    W32(c.esi + 0x34u, c.ebx);  // 0032CF98 mov [esi+0x34], ebx
    W8(c.esi + 0xE0u, uint8_t((c.ebx & 0xFF)));  // 0032CF9B mov byte ptr [esi+0xE0], bl
    W32(c.esi + 0xE4u, c.ebx);  // 0032CFA1 mov [esi+0xE4], ebx
    W8(c.esi + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0032CFA7 mov byte ptr [esi+0x38], bl
    W8(c.esi + 0x39u, uint8_t(0x1u));  // 0032CFAA mov byte ptr [esi+0x39], 0x01
    W8(c.esi + 0x3Au, uint8_t(0x1u));  // 0032CFAE mov byte ptr [esi+0x3A], 0x01
    W32(c.esi + 0x3Cu, c.ebx);  // 0032CFB2 mov [esi+0x3C], ebx
    W8(c.esi + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0032CFB5 mov byte ptr [esi+0x40], bl
    W8(c.esi + 0x41u, uint8_t((c.ebx & 0xFF)));  // 0032CFB8 mov byte ptr [esi+0x41], bl
    W8(c.esi + 0x42u, uint8_t(0x1u));  // 0032CFBB mov byte ptr [esi+0x42], 0x01
    if (ua == ub) goto loc_0032CFD6;  // 0032CFBF jz 0x0032CFD6
    c.xmm[0] = X86Xmm{};  // 0032CFC1 xorps xmm0, xmm0
    if (c.xmm[0].f[0] > F(c.eax + 0x1Cu)) {  // 0032CFC8 jbe 0x0032CFD1
        c.eax = 0x1u;  // 0032CFCA mov eax, 0x01
        goto loc_0032CFD3;  // 0032CFCF jmp 0x0032CFD3
    }
    c.eax = 0u;  // 0032CFD1 xor eax, eax
loc_0032CFD3:
    W8(c.esi + 0x41u, uint8_t((c.eax & 0xFF)));  // 0032CFD3 mov byte ptr [esi+0x41], al
loc_0032CFD6:
    Push(c, 0x1u);  // 0032CFD6 push 0x01
    Push(c, 0x82E098u);  // 0032CFD8 push 0x82E098
    Push(c, 0x82E084u);  // 0032CFDD push 0x82E084
    CallAt(c, 0x0029C2D0, 0x0032CFE7);  // 0032CFE2 call 0x0029C2D0
    c.eax = R32(c.eax + 0x20u);  // 0032CFE7 mov eax, [eax+0x20]
    W32(c.esi + 0x4Cu, c.eax);  // 0032CFEA mov [esi+0x4C], eax
    W8(c.esi + 0x50u, uint8_t(0x1u));  // 0032CFED mov byte ptr [esi+0x50], 0x01
    W32(c.esi + 0x54u, 0x1u);  // 0032CFF1 mov dword ptr [esi+0x54], 0x01
    W32(c.esi + 0x58u, 0x32u);  // 0032CFF8 mov dword ptr [esi+0x58], 0x32
    W8(c.esi + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0032CFFF mov byte ptr [esi+0x5C], bl
    W8(c.esi + 0x5Du, uint8_t((c.ebx & 0xFF)));  // 0032D002 mov byte ptr [esi+0x5D], bl
    W32(c.esi + 0x60u, c.ebx);  // 0032D005 mov [esi+0x60], ebx
    W32(c.esi + 0x64u, c.ebx);  // 0032D008 mov [esi+0x64], ebx
    W32(c.esi + 0x68u, c.ebx);  // 0032D00B mov [esi+0x68], ebx
    W32(c.esi + 0x6Cu, c.ebx);  // 0032D00E mov [esi+0x6C], ebx
    W32(c.esi + 0x70u, c.ebx);  // 0032D011 mov [esi+0x70], ebx
    W32(c.esi + 0x74u, c.ebx);  // 0032D014 mov [esi+0x74], ebx
    W32(c.esi + 0x78u, c.ebx);  // 0032D017 mov [esi+0x78], ebx
    W32(c.esi + 0x7Cu, c.ebx);  // 0032D01A mov [esi+0x7C], ebx
    W32(c.esi + 0x80u, c.ebx);  // 0032D01D mov [esi+0x80], ebx
    W32(c.esi + 0x84u, c.ebx);  // 0032D023 mov [esi+0x84], ebx
    W32(c.esi + 0x88u, c.ebx);  // 0032D029 mov [esi+0x88], ebx
    W32(c.esi + 0x8Cu, c.ebx);  // 0032D02F mov [esi+0x8C], ebx
    W32(c.esi + 0x90u, c.ebx);  // 0032D035 mov [esi+0x90], ebx
    W32(c.esi + 0x94u, c.ebx);  // 0032D03B mov [esi+0x94], ebx
    W32(c.esi + 0x98u, c.ebx);  // 0032D041 mov [esi+0x98], ebx
    W32(c.esi + 0x9Cu, c.ebx);  // 0032D047 mov [esi+0x9C], ebx
    W32(c.esi + 0xA0u, c.ebx);  // 0032D04D mov [esi+0xA0], ebx
    c.esp = c.esp + 0xCu;  // 0032D053 add esp, 0x0C
    c.ecx = 0u;  // 0032D056 xor ecx, ecx
    W32(c.esi + 0xA4u, c.ecx);  // 0032D058 mov [esi+0xA4], ecx
    W32(c.esi + 0xA8u, c.ecx);  // 0032D05E mov [esi+0xA8], ecx
    W32(c.esi + 0xACu, c.ecx);  // 0032D064 mov [esi+0xAC], ecx
    W32(c.esi + 0xB0u, c.ecx);  // 0032D06A mov [esi+0xB0], ecx
    W32(c.esi + 0xB4u, c.ecx);  // 0032D070 mov [esi+0xB4], ecx
    W32(c.esi + 0xB8u, c.ecx);  // 0032D076 mov [esi+0xB8], ecx
    W32(c.esi + 0xBCu, c.ecx);  // 0032D07C mov [esi+0xBC], ecx
    W32(c.esi + 0xC0u, c.ecx);  // 0032D082 mov [esi+0xC0], ecx
    W32(c.esi + 0xC4u, c.ecx);  // 0032D088 mov [esi+0xC4], ecx
    W32(c.esi + 0xC8u, c.ecx);  // 0032D08E mov [esi+0xC8], ecx
    W32(c.esi + 0xCCu, c.ecx);  // 0032D094 mov [esi+0xCC], ecx
    W32(c.esi + 0xD0u, c.ecx);  // 0032D09A mov [esi+0xD0], ecx
    W32(c.esi + 0xD4u, c.ecx);  // 0032D0A0 mov [esi+0xD4], ecx
    W32(c.esi + 0xD8u, c.ecx);  // 0032D0A6 mov [esi+0xD8], ecx
    W32(c.esi + 0xDCu, c.ebx);  // 0032D0AC mov [esi+0xDC], ebx
    W32(c.esi + 0x2F8u, c.ebx);  // 0032D0B2 mov [esi+0x2F8], ebx
    W32(c.esi + 0x2FCu, c.ebx);  // 0032D0B8 mov [esi+0x2FC], ebx
    W8(c.esi + 0x39Cu, uint8_t((c.ebx & 0xFF)));  // 0032D0BE mov byte ptr [esi+0x39C], bl
    W8(c.esi + 0x2F0u, uint8_t((c.ebx & 0xFF)));  // 0032D0C4 mov byte ptr [esi+0x2F0], bl
    W32(c.esi + 0x2F4u, 0x7FFFFFFFu);  // 0032D0CA mov dword ptr [esi+0x2F4], 0x7FFFFFFF
    W8(c.esi + 0x39Du, uint8_t(0x1u));  // 0032D0D4 mov byte ptr [esi+0x39D], 0x01
    W8(c.esi + 0x39Eu, uint8_t((c.ebx & 0xFF)));  // 0032D0DB mov byte ptr [esi+0x39E], bl
    W8(c.esi + 0x3A0u, uint8_t((c.ebx & 0xFF)));  // 0032D0E1 mov byte ptr [esi+0x3A0], bl
loc_0032D0E7:
    c.ebx = Pop(c);  // 0032D0E7 pop ebx
    return Ret(c);  // 0032D0E8 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0032CF50) { decomp::exact::Profile_SetDefaults(ctx); }

// thiscall: the difficulty menu in ecx
DECOMP_FUNC(00338D70) {
    ctx.eax = decomp::FE_DifficultyMenu_Init(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the save slots menu in esi
DECOMP_FUNC(00312690) {
    ctx.eax = decomp::FE_SaveSlotsUpdateText(ctx.esi, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// ---- from fe_panels.cpp ----
// Front-end panels and texts, decompiled: a panel file's elements loaded into a new panel, a panel's text element made
// from the file, a text made and measured, texts and pictures copied, a text's lines made, and the bonus screens' item
// texts (characters, vehicles, weapons).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {
constexpr uint32_t X86Context::*kEdi = &X86Context::edi;

constexpr uint32_t kSprintf = 0x001EE901;   // sprintf (cdecl; keeps a stack address, so called at the game's esp)
constexpr uint32_t kAlloc = 0x00042C10;     // Z_Malloc (cdecl, the size)

// FE_LoadPanel (the name and the panel file's data): a panel made (0x60 bytes: cleared, +0x18 -1), the file's
// elements loaded into it (Panel_Load), and the panel registered by its name (0x32a910: eax the panel, edx the name;
// the panel list 0x95f8d0)
uint32_t FE_LoadPanel(uint32_t name, uint32_t data) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    ctx.esp = entry - 0x0C;  // push ebx, esi, edi
    uint32_t panel = Call(kAlloc, {0x60});
    if (panel != 0) {
        for (uint32_t k = 0; k < 0x18; k += 4) at<uint32_t>(panel, k) = 0;
        at<uint32_t>(panel, 0x18) = 0xFFFFFFFFu;
        at<uint8_t>(panel, 0x1C) = 0;
    }
    CallRegs(0x00337380, {{kEax, panel}, {kEcx, 0}, {kEbx, name}, {kEsi, data}, {kEdi, panel}}, {name});
    const uint32_t result = CallRegs(0x0032A910, {{kEax, panel}, {kEdx, name}, {kEbx, name}, {kEsi, data}, {kEdi, panel}}, {0x0095F8D0});
    ctx.esp = entry;
    return result;
}
}  // namespace

// UIText_Construct (the text and seven stack words, ecx and edx too; ret 0x20): the text base made (0x315b10, esi the
// text: the first word, "" (0x82dfeb), words two to six, edx, ecx and the last word), then as a UIText (vtable
// 0x82a450): no lines (+0x78..+0x80), +0x84..+0x96 cleared, the button colour white (+0x60), the button scale 1 (+0x64),
// drop 0 (+0x70), +0x74 -1; its line height measured (nglGetTextExtent 0x65f00 of "W" (0x82d764) in its font, by
// its scale; the font from 0x95f8d4 by the type +0x18, none for 7 and 8) into +0x68 and +0x6c. The game builds the
// colour in its first argument's slot and has the extent written into its first and last
uint32_t UIText_Construct(uint32_t ecx, uint32_t edx) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t text = Arg(ctx, 0);
    uint32_t w[8];
    for (uint32_t i = 0; i < 8; i++) w[i] = Arg(ctx, i);
    ctx.esp = entry - 4;  // push esi
    CallRegs(0x00315B10, {{kEax, w[3]}, {kEcx, w[2]}, {kEdx, w[1]}, {kEsi, text}},
             {w[1], 0x0082DFEB, w[2], w[3], w[4], w[5], w[6], edx, ecx, w[7]});
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0, ctx.xmm[1].u[i] = 0;
    ctx.xmm[1].f[0] = g(0x0083EB20);
    at<uint32_t>(text, 0) = 0x0082A450;
    kernel::W32(entry + 4, 0xFFFFFFFFu);
    for (const uint32_t o : {0x78u, 0x7Cu, 0x80u, 0x84u, 0x88u, 0x8Cu, 0x90u}) at<uint32_t>(text, o) = 0;
    for (const uint32_t o : {0x94u, 0x95u, 0x96u}) at<uint8_t>(text, o) = 0;
    at<float>(text, 0x64) = g(0x0083EB20);
    at<uint32_t>(text, 0x70) = 0;
    at<uint32_t>(text, 0x60) = 0xFFFFFFFFu;
    const uint32_t type = at<uint32_t>(text, 0x18);
    at<uint32_t>(text, 0x74) = 0xFFFFFFFFu;
    const uint32_t font = (type == 7 || type == 8) ? 0 : title_global<uint32_t>(type * 4 + 0x0095F8D4);
    CallRegs(0x00065F00, {{kEax, font}, {kEcx, entry + 0x20}, {kEdx, entry + 4}, {kEsi, text}},
             {font, 0x0082D764, entry + 0x20, entry + 4, at<uint32_t>(text, 0x38), at<uint32_t>(text, 0x3C)});
    const int32_t height = int32_t(kernel::R32(entry + 4));
    double h = double(height);
    if (height < 0) h = X87(h + double(g(0x0083EB2C)));
    at<float>(text, 0x68) = float(h);
    at<float>(text, 0x6C) = float(h);
    ctx.esp = entry;
    return text;
}
namespace {

// a bonus screen's item texts (esi the menu; the item is its +0x22): its title "%d"-style text (the item number and
// name, the names at names) into the text +0x3c, its description into the text +0x44 (its +0x140 method: width 300,
// no limit), and its count line into the text +0x40: the name and the item's number read from the bonus stats
// (0x312e30 of 0x95f924 into the frame), picked by the game's jump table (cases up to max; 0 past it). The text is
// printed into the game's 0x68-byte frame, at its esp (sprintf)
uint32_t BonusItemSetText(uint32_t menu, uint32_t names, uint32_t title, uint32_t description, uint32_t max, uint32_t table,
                          std::initializer_list<std::pair<uint32_t, uint32_t>> cases) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t buffer = entry - 0x68, stats = entry - 0x48;
    ctx.esp = buffer;
    auto item = [&] { return uint32_t(int32_t(at<int16_t>(menu, 0x22))); };
    uint32_t i = item();
    Call(kSprintf, {buffer, title, i + 1, at<uint32_t>(menu, i * 4 + names)});
    uint32_t object = at<uint32_t>(menu, 0x3C), vtable = at<uint32_t>(object, 0);
    CallRegs(at<uint32_t>(vtable, 0x6C), {{kEax, vtable}, {kEcx, object}, {kEdx, buffer}, {kEsi, menu}}, {buffer});
    i = item();
    Call(kSprintf, {buffer, description, i + 1, at<uint32_t>(menu, i * 4 + names)});
    object = at<uint32_t>(menu, 0x44), vtable = at<uint32_t>(object, 0);
    CallRegs(at<uint32_t>(vtable, 0x140), {{kEax, vtable}, {kEcx, object}, {kEdx, buffer}, {kEsi, menu}}, {buffer, 0x12C, 0xBF800000});
    CallRegs(0x00312E30, {{kEax, stats}, {kEsi, menu}}, {0x0095F924, stats});
    i = item();
    uint32_t value = 0;
    if (i <= max) {
        const uint32_t target = at<uint32_t>(table, i * 4);
        for (const auto& [address, field] : cases)
            if (address == target) value = kernel::R32(stats + field);
    }
    Call(kSprintf, {buffer, 0x0082BB5C, at<uint32_t>(menu, i * 4 + names), value});
    object = at<uint32_t>(menu, 0x40), vtable = at<uint32_t>(object, 0);
    const uint32_t eax = CallRegs(at<uint32_t>(vtable, 0x6C), {{kEax, vtable}, {kEcx, object}, {kEdx, buffer}, {kEsi, menu}}, {buffer});
    ctx.esp = entry;
    return eax;
}

// FE_BonusCharacterSetText (esi the menu): the character's three texts, each the item number printed into the game's
// 0x20-byte frame: its name (0x82b7b4) into the text +0x68, its two descriptions (0x82b7a0, 0x82b78c) into the texts
// +0x6c and +0x70 by their +0x140 method (width 300, no limit)
uint32_t FE_BonusCharacterSetText(uint32_t menu) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t buffer = entry - 0x20;
    ctx.esp = buffer;
    uint32_t n = uint32_t(int32_t(at<int16_t>(menu, 0x22))) + 1;
    Call(kSprintf, {buffer, 0x0082B7B4, n});
    uint32_t object = at<uint32_t>(menu, 0x68), vtable = at<uint32_t>(object, 0);
    CallRegs(at<uint32_t>(vtable, 0x6C), {{kEax, buffer}, {kEcx, object}, {kEdx, vtable}, {kEsi, menu}}, {buffer});
    n = uint32_t(int32_t(at<int16_t>(menu, 0x22))) + 1;
    Call(kSprintf, {buffer, 0x0082B7A0, n});
    object = at<uint32_t>(menu, 0x6C), vtable = at<uint32_t>(object, 0);
    CallRegs(at<uint32_t>(vtable, 0x140), {{kEax, vtable}, {kEcx, object}, {kEdx, buffer}, {kEsi, menu}}, {buffer, 0x12C, 0xBF800000});
    n = uint32_t(int32_t(at<int16_t>(menu, 0x22))) + 1;
    Call(kSprintf, {buffer, 0x0082B78C, n});
    object = at<uint32_t>(menu, 0x70), vtable = at<uint32_t>(object, 0);
    const uint32_t eax = CallRegs(at<uint32_t>(vtable, 0x140), {{kEax, buffer}, {kEcx, object}, {kEdx, vtable}, {kEsi, menu}},
                                  {buffer, 0x12C, 0xBF800000});
    ctx.esp = entry;
    return eax;
}

// UITextBase_CopyFrom (thiscall: the text; the source, ret 4): the element's fields (+4..+0x10) copied, the text's
// own block (+0x14, 16 bytes) freed and copied anew, the type (+0x18), the text (+0x1c, a script string assigned by
// 0x11d600), the position, scale and the vectors at +0x2c..+0x4c, +0x50, the name (+0x54), +0x58 and +0x5c copied
uint32_t UITextBase_CopyFrom(uint32_t text, uint32_t source) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    ctx.esp = entry - 0x0C;  // push ebx, esi, edi
    for (const uint32_t o : {4u, 8u, 0x0Cu}) at<uint32_t>(text, o) = at<uint32_t>(source, o);
    at<uint8_t>(text, 0x10) = at<uint8_t>(source, 0x10);
    if (const uint32_t block = at<uint32_t>(text, 0x14)) {
        CallRegs(0x000428D0, {{kEbx, 0}, {kEsi, text}, {kEdi, source}}, {block});
        at<uint32_t>(text, 0x14) = 0;
    }
    if (at<uint32_t>(source, 0x14) != 0) {
        const uint32_t copy = CallRegs(kAlloc, {{kEbx, 0}, {kEsi, text}, {kEdi, source}}, {0x10});
        if (copy != 0) {
            const uint32_t from = at<uint32_t>(source, 0x14);
            for (uint32_t k = 0; k < 0x10; k += 4) at<uint32_t>(copy, k) = at<uint32_t>(from, k);
        }
        at<uint32_t>(text, 0x14) = copy;
    } else {
        at<uint32_t>(text, 0x14) = 0;
    }
    at<uint32_t>(text, 0x18) = at<uint32_t>(source, 0x18);
    CallRegs(0x0011D600, {{kEax, source + 0x1C}, {kEcx, text + 0x1C}, {kEsi, text}, {kEdi, source}}, {source + 0x1C});
    for (uint32_t k = 0x20; k < 0x50; k += 4) at<uint32_t>(text, k) = at<uint32_t>(source, k);
    at<uint32_t>(text, 0x50) = at<uint32_t>(source, 0x50);
    const uint32_t eax = CallRegs(0x0011D600, {{kEax, source + 0x54}, {kEcx, text + 0x54}, {kEsi, text}, {kEdi, source}}, {source + 0x54});
    at<uint8_t>(text, 0x5C) = at<uint8_t>(source, 0x5C);
    at<uint32_t>(text, 0x58) = at<uint32_t>(source, 0x58);
    ctx.esp = entry;
    return eax;
}

// UIPicture_CopyFrom (thiscall: the picture; the source, ret 4): the element's fields (+4..+0x10) copied, the name
// (+0x3c, assigned by 0x11d600), +0x30..+0x38, the block +0x2c (0x34 bytes) copied anew, each quad (0xa8 bytes) copied
// anew and added to the quads (+0x20, 0x138c0; the game keeps each copy in its argument's slot), the scale (+0x14,
// +0x18) copied and +0x1c 0
uint32_t UIPicture_CopyFrom(uint32_t picture, uint32_t source) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t slot = entry + 4;
    ctx.esp = entry - 0x20;  // sub esp 0x10, push ebx, ebp, esi, edi
    for (const uint32_t o : {4u, 8u, 0x0Cu}) at<uint32_t>(picture, o) = at<uint32_t>(source, o);
    at<uint8_t>(picture, 0x10) = at<uint8_t>(source, 0x10);
    CallRegs(0x0011D600, {{kEcx, picture + 0x3C}, {kEbx, source}, {&X86Context::ebp, picture}}, {source + 0x3C});
    for (const uint32_t o : {0x30u, 0x34u, 0x38u}) at<uint32_t>(picture, o) = at<uint32_t>(source, o);
    if (at<uint32_t>(source, 0x2C) != 0) {
        const uint32_t copy = CallRegs(kAlloc, {{kEbx, source}, {&X86Context::ebp, picture}}, {0x34});
        if (copy != 0) {
            const uint32_t from = at<uint32_t>(source, 0x2C);
            for (uint32_t k = 0; k < 0x34; k += 4) at<uint32_t>(copy, k) = at<uint32_t>(from, k);
        }
        at<uint32_t>(picture, 0x2C) = copy;
    } else {
        at<uint32_t>(picture, 0x2C) = 0;
    }
    kernel::W32(entry - 0x10, 0);
    for (uint32_t i = 0; int32_t(i) < int32_t(at<uint32_t>(source, 0x28)); i++) {
        const uint32_t quad = CallRegs(kAlloc, {{kEbx, source}, {&X86Context::ebp, picture}, {kEdi, i}}, {0xA8});
        if (quad != 0) {
            const uint32_t from = at<uint32_t>(at<uint32_t>(source, 0x20), i * 4);
            for (uint32_t k = 0; k < 0xA8; k += 4) at<uint32_t>(quad, k) = at<uint32_t>(from, k);
        }
        kernel::W32(slot, quad);
        CallRegs(0x000138C0, {{kEax, slot}, {kEbx, source}, {&X86Context::ebp, picture}, {kEsi, picture + 0x20}, {kEdi, i}}, {slot});
        kernel::W32(entry - 0x10, i + 1);
    }
    at<uint32_t>(picture, 0x14) = at<uint32_t>(source, 0x14);
    at<uint32_t>(picture, 0x18) = at<uint32_t>(source, 0x18);
    at<uint32_t>(picture, 0x1C) = 0;
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;
    ctx.esp = entry;
    return 0;
}

// UIText_AllocLines (thiscall: the text; the line count, ret 4): the count kept (+0x7c), no lines used (+0x78); the
// old lines (+0x80, their count in the word before them) released from the last (each line's block +0x18 freed,
// its text +0x14 released) and freed; room for count lines allocated (16-aligned, the count first), each line made
// empty: type 8, its text "" (made by 0x11d5d0, set by 0x11dd20), its position 0 (after 0x922eb8 briefly), no block.
// The game keeps the new lines in its argument's slot
uint32_t UIText_AllocLines(uint32_t text, uint32_t count) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    ctx.esp = entry - 0x20;  // sub esp 0x10, push ebx, ebp, esi, edi
    at<uint32_t>(text, 0x7C) = count;
    at<uint32_t>(text, 0x78) = 0;
    if (const uint32_t lines = at<uint32_t>(text, 0x80)) {
        const uint32_t n = at<uint32_t>(lines - 4, 0);
        if (int32_t(n - 1) >= 0) {
            for (uint32_t i = n; i != 0; i--) {
                const uint32_t line = lines + (i - 1) * 0x20;
                if (const uint32_t block = at<uint32_t>(line, 0x18)) {
                    Call(0x000428D0, {block});
                    at<uint32_t>(line, 0x18) = 0;
                }
                CallRegs(0x0011D640, {{kEcx, line + 0x14}, {kEbx, text}, {kEsi, line + 0x18}, {kEdi, i}, {&X86Context::ebp, lines - 4}}, {});
            }
        }
        Call(0x000428D0, {lines - 4});
    }
    count = at<uint32_t>(text, 0x7C);
    const uint32_t block = Call(0x00042C30, {count * 32 + 4});
    if (block == 0) {
        at<uint32_t>(text, 0x80) = 0;
        ctx.esp = entry;
        return 0;
    }
    at<uint32_t>(block, 0) = count;
    const uint32_t lines = block + 4;
    kernel::W32(entry + 4, lines);
    uint32_t eax = count - 1;
    if (int32_t(eax) >= 0) {
        kernel::W32(entry - 0x0C, 0);
        kernel::W32(entry - 4, 0);
        for (uint32_t i = 0; i < count; i++) {
            const uint32_t line = lines + i * 0x20;
            for (int k = 0; k < 4; k++) ctx.xmm[0].u[k] = 0;
            ctx.xmm[0].f[0] = g(0x00922EB8);
            for (uint32_t k = 4; k <= 0x0C; k += 4) at<float>(line, k) = ctx.xmm[0].f[0];
            CallRegs(0x0011D5D0, {{kEcx, line + 0x14}, {kEbx, count - i}, {kEsi, line + 0x14}, {kEdi, line}, {&X86Context::ebp, 0}}, {0});
            CallRegs(0x0011DD20, {{kEcx, line + 0x14}, {kEbx, count - i}, {kEsi, line + 0x14}, {kEdi, line}, {&X86Context::ebp, 0}},
                     {0x0082DFEB});
            for (uint32_t k = 4; k <= 0x0C; k += 4) at<uint32_t>(line, k) = 0;
            at<uint32_t>(line, 0) = 8;
            at<uint32_t>(line, 0x18) = 0;
        }
        eax = 0;
    }
    at<uint32_t>(text, 0x80) = kernel::R32(entry + 4);
    ctx.esp = entry;
    return eax;
}
}  // namespace
}  // namespace

// the name and the data (cdecl)
DECOMP_FUNC(003393F0) {
    ctx.eax = decomp::FE_LoadPanel(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the text and seven words on the stack, ecx and edx (ret 0x20)
namespace decomp::exact {
static void UIText_Construct(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x20u);  // 00320690 mov eax, [esp+0x20]
    Push(c, c.esi);  // 00320694 push esi
    c.esi = R32(c.esp + 0x8u);  // 00320695 mov esi, [esp+0x08]
    Push(c, c.eax);  // 00320699 push eax
    c.eax = R32(c.esp + 0x24u);  // 0032069A mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0032069E push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0032069F mov ecx, [esp+0x24]
    Push(c, c.edx);  // 003206A3 push edx
    c.edx = R32(c.esp + 0x24u);  // 003206A4 mov edx, [esp+0x24]
    Push(c, c.eax);  // 003206A8 push eax
    c.eax = R32(c.esp + 0x24u);  // 003206A9 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 003206AD push ecx
    c.ecx = R32(c.esp + 0x24u);  // 003206AE mov ecx, [esp+0x24]
    Push(c, c.edx);  // 003206B2 push edx
    c.edx = R32(c.esp + 0x24u);  // 003206B3 mov edx, [esp+0x24]
    Push(c, c.eax);  // 003206B7 push eax
    Push(c, c.ecx);  // 003206B8 push ecx
    Push(c, 0x82DFEBu);  // 003206B9 push 0x82DFEB
    Push(c, c.edx);  // 003206BE push edx
    CallAt(c, 0x00315B10, 0x003206C4);  // 003206BF call 0x00315B10
    c.xmm[0] = X86Xmm{};  // 003206C4 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB20u));  // 003206C7 movss xmm1, dword ptr [0x0083EB20]
    c.eax = 0u;  // 003206CF xor eax, eax
    SetLow8(c.ecx, 0xFFu);  // 003206D1 mov cl, 0xFF
    W32(c.esi, 0x82A450u);  // 003206D3 mov dword ptr [esi], 0x82A450
    W32(c.esi + 0x60u, c.eax);  // 003206D9 mov [esi+0x60], eax
    W8(c.esp + 0x8u, uint8_t((c.ecx & 0xFF)));  // 003206DC mov byte ptr [esp+0x08], cl
    W8(c.esp + 0x9u, uint8_t((c.ecx & 0xFF)));  // 003206E0 mov byte ptr [esp+0x09], cl
    W8(c.esp + 0xAu, uint8_t((c.ecx & 0xFF)));  // 003206E4 mov byte ptr [esp+0x0A], cl
    W8(c.esp + 0xBu, uint8_t((c.ecx & 0xFF)));  // 003206E8 mov byte ptr [esp+0x0B], cl
    c.ecx = R32(c.esp + 0x8u);  // 003206EC mov ecx, [esp+0x08]
    W32(c.esi + 0x78u, c.eax);  // 003206F0 mov [esi+0x78], eax
    W32(c.esi + 0x7Cu, c.eax);  // 003206F3 mov [esi+0x7C], eax
    W32(c.esi + 0x80u, c.eax);  // 003206F6 mov [esi+0x80], eax
    W8(c.esi + 0x94u, uint8_t((c.eax & 0xFF)));  // 003206FC mov byte ptr [esi+0x94], al
    W8(c.esi + 0x95u, uint8_t((c.eax & 0xFF)));  // 00320702 mov byte ptr [esi+0x95], al
    W32(c.esi + 0x84u, c.eax);  // 00320708 mov [esi+0x84], eax
    W32(c.esi + 0x88u, c.eax);  // 0032070E mov [esi+0x88], eax
    W32(c.esi + 0x8Cu, c.eax);  // 00320714 mov [esi+0x8C], eax
    W32(c.esi + 0x90u, c.xmm[0].u[0]);  // 0032071A movss [esi+0x90], xmm0
    W8(c.esi + 0x96u, uint8_t((c.eax & 0xFF)));  // 00320722 mov byte ptr [esi+0x96], al
    W32(c.esi + 0x64u, c.xmm[1].u[0]);  // 00320728 movss [esi+0x64], xmm1
    W32(c.esi + 0x70u, c.xmm[0].u[0]);  // 0032072D movss [esi+0x70], xmm0
    W32(c.esi + 0x60u, c.ecx);  // 00320732 mov [esi+0x60], ecx
    c.ecx = R32(c.esi + 0x18u);  // 00320735 mov ecx, [esi+0x18]
    ua = c.ecx; ub = 0x7u;
    W32(c.esi + 0x74u, 0xFFFFFFFFu);  // 0032073B mov dword ptr [esi+0x74], 0xFFFFFFFF
    if (ua == ub) goto loc_00320750;  // 00320742 jz 0x00320750
    if (c.ecx == 0x8u) goto loc_00320750;  // 00320747 jz 0x00320750
    c.eax = R32(c.ecx * 4 + 0x95F8D4u);  // 00320749 mov eax, [ecx*4+0x95F8D4]
loc_00320750:
    c.edx = R32(c.esi + 0x3Cu);  // 00320750 mov edx, [esi+0x3C]
    c.ecx = R32(c.esi + 0x38u);  // 00320753 mov ecx, [esi+0x38]
    Push(c, c.edx);  // 00320756 push edx
    Push(c, c.ecx);  // 00320757 push ecx
    c.edx = c.esp + 0x10u;  // 00320758 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0032075C push edx
    c.ecx = c.esp + 0x30u;  // 0032075D lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00320761 push ecx
    Push(c, 0x82D764u);  // 00320762 push 0x82D764
    Push(c, c.eax);  // 00320767 push eax
    CallAt(c, 0x00065F00, 0x0032076D);  // 00320768 call 0x00065F00
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0032076D fild [esp+0x20]
    c.edx = R32(c.esp + 0x20u);  // 00320771 mov edx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 00320775 add esp, 0x18
    if (int32_t(c.edx) < 0) {  // 0032077A jnl 0x00320782
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0032077C fadd [0x0083EB2C]
    }
    { uint32_t ea = (uint32_t)(c.esi + 0x68u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 00320782 fst [esi+0x68]
    c.eax = c.esi;  // 00320785 mov eax, esi
    FstpF(c, c.esi + 0x6Cu);  // 00320787 fstp [esi+0x6C]
    c.esi = Pop(c);  // 0032078A pop esi
    return Ret(c, 0x20);  // 0032078B ret 0x20
}
}  // namespace decomp::exact
DECOMP_FUNC(00320690) { decomp::exact::UIText_Construct(ctx); }

// the menu in esi
DECOMP_FUNC(0030DBC0) {
    ctx.eax = decomp::FE_BonusCharacterSetText(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the menu in esi: the vehicle's names at +0x70, the stats' six counts by the jump table 0x31bf50
DECOMP_FUNC(0031BE80) {
    ctx.eax = decomp::BonusItemSetText(ctx.esi, 0x70, 0x0082B3E0, 0x0082B3C8, 5, 0x0031BF50,
                                       {{0x0031BF02, 0x28}, {0x0031BF08, 0x2C}, {0x0031BF0E, 0x38}, {0x0031BF14, 0x34},
                                        {0x0031BF1A, 0x30}, {0x0031BF20, 0x3C}});
    decomp::ReturnCdecl(ctx);
}

// the menu in esi: the weapon's names at +0x84, the stats' ten counts by the jump table 0x31cd24
DECOMP_FUNC(0031CC30) {
    ctx.eax = decomp::BonusItemSetText(ctx.esi, 0x84, 0x0082B564, 0x0082B54C, 9, 0x0031CD24,
                                       {{0x0031CCB8, 0x00}, {0x0031CCBE, 0x04}, {0x0031CCC4, 0x08}, {0x0031CCCA, 0x0C},
                                        {0x0031CCD0, 0x10}, {0x0031CCD6, 0x14}, {0x0031CCDC, 0x18}, {0x0031CCE2, 0x1C},
                                        {0x0031CCE8, 0x20}, {0x0031CCEE, 0x24}});
    decomp::ReturnCdecl(ctx);
}

// thiscall: the text in ecx; the source (ret 4)
DECOMP_FUNC(003159C0) {
    ctx.eax = decomp::UITextBase_CopyFrom(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// thiscall: the picture in ecx; the source (ret 4)
DECOMP_FUNC(00316F40) {
    ctx.eax = decomp::UIPicture_CopyFrom(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// thiscall: the text in ecx; the line count (ret 4)
DECOMP_FUNC(0032B940) {
    ctx.eax = decomp::UIText_AllocLines(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// ---- from fe_screens.cpp ----
// The front end's screens shown again (their selection restored): the generic UIMenu one, the mission loading
// screens with their mission ranges, the bonus characters' labels, the special concept art's pages and the chapter
// menu's left and right, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Every screen is a UIMenu (ui_menu.cpp): +0 the vtable, +4 its items, +0x22 the selected item and +0x24 the one to
// fall back to (16-bit, -1 none), +0x2a flags, +0x32 a byte reset to 0xff. Menu vtable: +0x10 refresh, +0x1c, +0x34
// (nothing selectable), +0x88 select (index, flag), +0x8c. Item vtable: +0x20 enable (flag), +0x24 whether it refuses
// selection (al), +0x30 text, +0x6c text, +0x7c alpha, +0x9c a float. Every call gets the registers the game's code
// leaves at it (the vtable in eax or edx, the object in ecx, the menu in esi, edi or ebx as the game keeps it).
namespace decomp {
namespace {

// the game's stack depth for the life of the scope (its sub esp)
struct StackDepth {
    uint32_t saved;
    explicit StackDepth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~StackDepth() { t_ctx->esp = saved; }
};

uint32_t Vtable(uint32_t object) { return at<uint32_t>(object, 0); }
uint32_t Slot(uint32_t object, uint32_t slot) { return at<uint32_t>(Vtable(object), slot); }

// the game's jmp to another method at the caller's own depth: the call puts its return address in the dead return
// slot, which is put back after
uint32_t TailJump(uint32_t fn, std::initializer_list<RegArg> regs) {
    X86Context& c = *t_ctx;
    const uint32_t return_slot = kernel::R32(c.esp);
    c.esp += 4;
    const uint32_t eax = CallRegs(fn, regs, {});
    c.esp -= 4;
    kernel::W32(c.esp, return_slot);
    return eax;
}

// the special concept art's page of the selected category (+0x130, one per category) stepped: forward (dir 1, up to
// each category's last page, the six categories only), back (dir 2, not below 1), else set to 1 when 0; a changed
// page refreshes the menu (a jmp to its +0x10). eax the call's, the page's address or value, or the category
uint32_t SpecialConceptMenu_StepPage(uint32_t menu, uint32_t dir) {
    static constexpr int32_t kLast[6] = {0x26, 0x0F, 0x0F, 3, 9, 0x0B};
    const int32_t category = at<int16_t>(menu, 0x22);
    if (dir == 1) {
        if (uint32_t(category) > 5) return uint32_t(category);
        const uint32_t page = at<uint32_t>(menu, 0x130 + uint32_t(category) * 4);
        if (int32_t(page) >= kLast[category]) return page;
        at<uint32_t>(menu, 0x130 + uint32_t(category) * 4) = page + 1;
        const uint32_t vt = Vtable(menu);
        if (category & 1) return TailJump(at<uint32_t>(vt, 0x10), {{kEcx, menu}, {kEax, page + 1}, {kEdx, vt}});
        return TailJump(at<uint32_t>(vt, 0x10), {{kEcx, menu}, {kEax, vt}});
    }
    const uint32_t page = menu + 0x130 + uint32_t(category) * 4;
    if (dir == 2) {
        const uint32_t n = at<uint32_t>(page, 0);
        if (int32_t(n) <= 1) return page;
        at<uint32_t>(page, 0) = n - 1;
        const uint32_t vt = Vtable(menu);
        return TailJump(at<uint32_t>(vt, 0x10), {{kEcx, menu}, {kEax, page}, {kEdx, vt}});
    }
    if (at<uint32_t>(page, 0) == 0) at<uint32_t>(page, 0) = 1;
    return page;
}

// the bonus characters' labels: the profile's mission totals summed (Profile_SumMissionStats into the frame), the
// seven characters enabled up to the number seen (+0x40 of the totals), their names set, a locked text on each one
// that refuses selection, the locks noted (0x31d6b0, edi the menu); the help offset (+0x3c) and flag (+0x40) reset
uint32_t FE_BonusCharacterLabel(uint32_t menu) {
    X86Context& c = *t_ctx;
    static constexpr uint32_t kNames[7] = {0x0082B9A8, 0x0082B994, 0x0082B980, 0x0082B96C,
                                           0x0082B958, 0x0082B944, 0x0082B930};
    uint32_t eax;
    {
        StackDepth frame(0x48);
        const uint32_t totals = c.esp;
        Pushed ebx(c.ebx);
        Pushed esi(c.esi);
        Pushed edi(c.edi);
        CallRegs(0x00312E30, {{kEax, totals}, {kEdi, menu}}, {0x0095F924, totals});
        const int32_t seen = at<int32_t>(totals, 0x40);
        for (int32_t i = 0; i < 7; i++) {
            const uint32_t item = at<uint32_t>(at<uint32_t>(menu, 4), uint32_t(i) * 4);
            CallRegs(Slot(item, 0x20),
                     {{kEcx, item}, {kEax, item}, {kEdx, Vtable(item)}, {kEsi, uint32_t(i + 1)}, {kEdi, menu},
                      {kEbx, uint32_t(seen)}},
                     {seen < i + 1 ? 1u : 0u});
        }
        for (uint32_t i = 0; i < 7; i++) {
            const uint32_t items = at<uint32_t>(menu, 4), item = at<uint32_t>(items, i * 4);
            CallRegs(Slot(item, 0x30),
                     {{kEcx, item}, {kEax, items}, {kEdx, Vtable(item)}, {kEsi, uint32_t(i + 1)}, {kEdi, menu},
                      {kEbx, uint32_t(seen)}},
                     {kNames[i]});
        }
        for (uint32_t i = 0; i < 7; i++) {
            uint32_t items = at<uint32_t>(menu, 4), item = at<uint32_t>(items, i * 4);
            eax = CallRegs(Slot(item, 0x24),
                           {{kEcx, item}, {kEax, items}, {kEdx, Vtable(item)}, {kEsi, i * 4}, {kEdi, menu},
                            {kEbx, uint32_t(seen)}},
                           {});
            if ((eax & 0xFF) == 1) {
                items = at<uint32_t>(menu, 4), item = at<uint32_t>(items, i * 4);
                eax = CallRegs(Slot(item, 0x30),
                               {{kEcx, item}, {kEax, items}, {kEdx, Vtable(item)}, {kEsi, i * 4}, {kEdi, menu},
                                {kEbx, uint32_t(seen)}},
                               {0x0082BB8C});
            }
        }
        eax = CallRegs(0x0031D6B0, {{kEax, eax}, {kEsi, 0x1C}, {kEdi, menu}, {kEbx, uint32_t(seen)}}, {});
    }
    // movss through xmm0, which the game's code leaves holding the value
    X86Xmm& x0 = c.xmm[0];
    x0.u[0] = title_global<uint32_t>(0x0083EB20);
    x0.u[1] = x0.u[2] = x0.u[3] = 0;
    at<uint32_t>(menu, 0x3C) = x0.u[0];
    at<uint8_t>(menu, 0x40) = 0;
    return eax;
}

// a text set on an element (its vtable +0x6c), the vtable in edx and eax the text (as the game's code loads them)
uint32_t SetTextEdx(uint32_t o, uint32_t text, uint32_t menu) {
    return CallRegs(Slot(o, 0x6C), {{kEcx, o}, {kEax, text}, {kEdx, Vtable(o)}, {kEsi, menu}}, {text});
}

// the aspect option's text (widescreen +0x50: 0x82bd44, else 0x82bd34) on +0x3c, then item 0's value (its +0x84 into
// a word on the stack) shown there (+0x90); the menu in esi
uint32_t FE_AspectOptionLabel(uint32_t menu) {
    X86Context& c = *t_ctx;
    Pushed slot(c.ecx);
    const uint32_t text = at<uint8_t>(menu, 0x50) ? 0x0082BD44u : 0x0082BD34u;
    SetTextEdx(at<uint32_t>(menu, 0x3C), text, menu);
    const uint32_t item = at<uint32_t>(at<uint32_t>(menu, 4), 0);
    uint32_t eax = CallRegs(Slot(item, 0x84), {{kEcx, item}, {kEax, c.esp}, {kEdx, Vtable(item)}, {kEsi, menu}},
                            {c.esp});
    const uint32_t value = at<uint32_t>(eax, 0), label = at<uint32_t>(menu, 0x3C);
    return CallRegs(Slot(label, 0x90), {{kEcx, label}, {kEax, value}, {kEdx, Vtable(label)}, {kEsi, menu}}, {value});
}

}  // namespace
}  // namespace

// the menu in ecx, the direction in eax
DECOMP_FUNC(0031A390) {
    ctx.eax = decomp::SpecialConceptMenu_StepPage(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the menu in eax
DECOMP_FUNC(0031D880) {
    ctx.eax = decomp::FE_BonusCharacterLabel(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the menu in esi
DECOMP_FUNC(0030DFD0) {
    ctx.eax = decomp::FE_AspectOptionLabel(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
// the bonus movies' five names, the movie flag (+0x3c) cleared, the selection (+0x22) set to the kept one (+0x40)
static void FE_BonusMovieLabel(X86Context& c) {
    c.eax = R32(c.esi + 0x4u);  // 0030C130 mov eax, [esi+0x04]
    c.ecx = R32(c.eax);  // 0030C133 mov ecx, [eax]
    c.edx = R32(c.ecx);  // 0030C135 mov edx, [ecx]
    Push(c, 0x82AA8Cu);  // 0030C137 push 0x82AA8C
    CallAt(c, R32(c.edx + 0x30u), 0x0030C13F);  // 0030C13C call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 0030C13F mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 0030C142 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 0030C145 mov edx, [ecx]
    Push(c, 0x82AA7Cu);  // 0030C147 push 0x82AA7C
    CallAt(c, R32(c.edx + 0x30u), 0x0030C14F);  // 0030C14C call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 0030C14F mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 0030C152 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 0030C155 mov edx, [ecx]
    Push(c, 0x82AA6Cu);  // 0030C157 push 0x82AA6C
    CallAt(c, R32(c.edx + 0x30u), 0x0030C15F);  // 0030C15C call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 0030C15F mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0xCu);  // 0030C162 mov ecx, [eax+0x0C]
    c.edx = R32(c.ecx);  // 0030C165 mov edx, [ecx]
    Push(c, 0x82AA5Cu);  // 0030C167 push 0x82AA5C
    CallAt(c, R32(c.edx + 0x30u), 0x0030C16F);  // 0030C16C call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 0030C16F mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x10u);  // 0030C172 mov ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 0030C175 mov edx, [ecx]
    Push(c, 0x82AA4Cu);  // 0030C177 push 0x82AA4C
    CallAt(c, R32(c.edx + 0x30u), 0x0030C17F);  // 0030C17C call [edx+0x30]
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x40u)));  // 0030C17F mov ax, word ptr [esi+0x40]
    W8(c.esi + 0x3Cu, uint8_t(0x0u));  // 0030C183 mov byte ptr [esi+0x3C], 0x00
    W16(c.esi + 0x22u, uint16_t((c.eax & 0xFFFF)));  // 0030C187 mov word ptr [esi+0x22], ax
    return Ret(c);  // 0030C18B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0030C130) { decomp::exact::FE_BonusMovieLabel(ctx); }

namespace decomp::exact {
// the special concept art's six category names
static void FE_BonusArtCategoryLabel(X86Context& c) {
    c.eax = R32(c.esi + 0x4u);  // 0030C070 mov eax, [esi+0x04]
    c.ecx = R32(c.eax);  // 0030C073 mov ecx, [eax]
    c.edx = R32(c.ecx);  // 0030C075 mov edx, [ecx]
    Push(c, 0x82A928u);  // 0030C077 push 0x82A928
    CallAt(c, R32(c.edx + 0x30u), 0x0030C07F);  // 0030C07C call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 0030C07F mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 0030C082 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 0030C085 mov edx, [ecx]
    Push(c, 0x82A914u);  // 0030C087 push 0x82A914
    CallAt(c, R32(c.edx + 0x30u), 0x0030C08F);  // 0030C08C call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 0030C08F mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 0030C092 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 0030C095 mov edx, [ecx]
    Push(c, 0x82A900u);  // 0030C097 push 0x82A900
    CallAt(c, R32(c.edx + 0x30u), 0x0030C09F);  // 0030C09C call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 0030C09F mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0xCu);  // 0030C0A2 mov ecx, [eax+0x0C]
    c.edx = R32(c.ecx);  // 0030C0A5 mov edx, [ecx]
    Push(c, 0x82A8F0u);  // 0030C0A7 push 0x82A8F0
    CallAt(c, R32(c.edx + 0x30u), 0x0030C0AF);  // 0030C0AC call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 0030C0AF mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x10u);  // 0030C0B2 mov ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 0030C0B5 mov edx, [ecx]
    Push(c, 0x82A8E0u);  // 0030C0B7 push 0x82A8E0
    CallAt(c, R32(c.edx + 0x30u), 0x0030C0BF);  // 0030C0BC call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 0030C0BF mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x14u);  // 0030C0C2 mov ecx, [eax+0x14]
    c.edx = R32(c.ecx);  // 0030C0C5 mov edx, [ecx]
    Push(c, 0x82A8D0u);  // 0030C0C7 push 0x82A8D0
    CallAt(c, R32(c.edx + 0x30u), 0x0030C0CF);  // 0030C0CC call [edx+0x30]
    return Ret(c);  // 0030C0CF ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0030C070) { decomp::exact::FE_BonusArtCategoryLabel(ctx); }

namespace decomp::exact {
// the bonus concepts' page text: the category's page (+0x8c) of the pages unlocked (+0x44 of the next mission's record,
// 0x95f968: every one when all are open ([0x8dce54]), else only below the missions played, 0 past them)
static void FE_BonusConceptSetText(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 00312AD0 movsx ecx, word ptr [esi+0x22]
    SetLow8(c.edx, uint32_t(R8(0x8DCE54u)));  // 00312AD4 mov dl, byte ptr [0x008DCE54]
    c.esp = c.esp - 0x20u;  // 00312ADA sub esp, 0x20
    ua = (c.edx & 0xFF);
    c.eax = c.ecx + 0x1u;  // 00312ADF lea eax, [ecx+0x01]
    if (ua != 0) {  // 00312AE2 jz 0x00312AF0
        c.eax = c.eax + c.eax * 8;  // 00312AE4 lea eax, [eax+eax*8]
        c.eax = R32(c.eax * 8 + 0x95F968u);  // 00312AE7 mov eax, [eax*8+0x95F968]
        goto loc_00312B06;  // 00312AEE jmp 0x00312B06
    }
    if (int32_t(R32(0x8DCE44u)) <= int32_t(c.eax)) {  // 00312AF6 jnle 0x00312AFC
        c.eax = 0u;  // 00312AF8 xor eax, eax
        goto loc_00312B06;  // 00312AFA jmp 0x00312B06
    }
    c.edx = c.eax + c.eax * 8;  // 00312AFC lea edx, [eax+eax*8]
    c.eax = R32(c.edx * 8 + 0x95F968u);  // 00312AFF mov eax, [edx*8+0x95F968]
loc_00312B06:
    Push(c, c.eax);  // 00312B06 push eax
    c.eax = R32(c.esi + c.ecx * 4 + 0x8Cu);  // 00312B07 mov eax, [esi+ecx*4+0x8C]
    Push(c, c.eax);  // 00312B0E push eax
    c.ecx = c.esp + 0x8u;  // 00312B0F lea ecx, [esp+0x08]
    Push(c, 0x82BB5Cu);  // 00312B13 push 0x82BB5C
    Push(c, c.ecx);  // 00312B18 push ecx
    CallAt(c, 0x001EE901, 0x00312B1E);  // 00312B19 call 0x001EE901
    c.ecx = R32(c.esi + 0x3Cu);  // 00312B1E mov ecx, [esi+0x3C]
    c.edx = R32(c.ecx);  // 00312B21 mov edx, [ecx]
    c.esp = c.esp + 0x10u;  // 00312B23 add esp, 0x10
    c.eax = c.esp;  // 00312B26 lea eax, [esp]
    Push(c, c.eax);  // 00312B29 push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x00312B2D);  // 00312B2A call [edx+0x6C]
    c.esp = c.esp + 0x20u;  // 00312B2D add esp, 0x20
    return Ret(c);  // 00312B30 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00312AD0) { decomp::exact::FE_BonusConceptSetText(ctx); }

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// the special concept art's page text: the category's page (+0x130) of its pages (38, 15, 15, 3, 9, 11; 0 past them)
static void FE_BonusCESetText(X86Context& c) {
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0030BF90 movsx ecx, word ptr [esi+0x22]
    c.esp = c.esp - 0x20u;  // 0030BF94 sub esp, 0x20
    if (c.ecx > 0x5u) goto loc_0030BFC6;  // 0030BF9A jnbe 0x0030BFC6
    switch (R32(c.ecx * 4 + 0x30BFF4u)) {  // 0030BF9C jmp [ecx*4+0x30BFF4]
    case 0x30BFA3u: goto loc_0030BFA3;
    case 0x30BFAAu: goto loc_0030BFAA;
    case 0x30BFB1u: goto loc_0030BFB1;
    case 0x30BFB8u: goto loc_0030BFB8;
    case 0x30BFBFu: goto loc_0030BFBF;
    default: return Jump(c, R32(c.ecx * 4 + 0x30BFF4u));
    }
loc_0030BFA3:
    c.eax = 0x26u;  // 0030BFA3 mov eax, 0x26
    goto loc_0030BFC8;  // 0030BFA8 jmp 0x0030BFC8
loc_0030BFAA:
    c.eax = 0xFu;  // 0030BFAA mov eax, 0x0F
    goto loc_0030BFC8;  // 0030BFAF jmp 0x0030BFC8
loc_0030BFB1:
    c.eax = 0x3u;  // 0030BFB1 mov eax, 0x03
    goto loc_0030BFC8;  // 0030BFB6 jmp 0x0030BFC8
loc_0030BFB8:
    c.eax = 0x9u;  // 0030BFB8 mov eax, 0x09
    goto loc_0030BFC8;  // 0030BFBD jmp 0x0030BFC8
loc_0030BFBF:
    c.eax = 0xBu;  // 0030BFBF mov eax, 0x0B
    goto loc_0030BFC8;  // 0030BFC4 jmp 0x0030BFC8
loc_0030BFC6:
    c.eax = 0u;  // 0030BFC6 xor eax, eax
loc_0030BFC8:
    Push(c, c.eax);  // 0030BFC8 push eax
    c.eax = R32(c.esi + c.ecx * 4 + 0x130u);  // 0030BFC9 mov eax, [esi+ecx*4+0x130]
    Push(c, c.eax);  // 0030BFD0 push eax
    c.ecx = c.esp + 0x8u;  // 0030BFD1 lea ecx, [esp+0x08]
    Push(c, 0x82BB5Cu);  // 0030BFD5 push 0x82BB5C
    Push(c, c.ecx);  // 0030BFDA push ecx
    CallAt(c, 0x001EE901, 0x0030BFE0);  // 0030BFDB call 0x001EE901
    c.ecx = R32(c.esi + 0x3Cu);  // 0030BFE0 mov ecx, [esi+0x3C]
    c.edx = R32(c.ecx);  // 0030BFE3 mov edx, [ecx]
    c.esp = c.esp + 0x10u;  // 0030BFE5 add esp, 0x10
    c.eax = c.esp;  // 0030BFE8 lea eax, [esp]
    Push(c, c.eax);  // 0030BFEB push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x0030BFEF);  // 0030BFEC call [edx+0x6C]
    c.esp = c.esp + 0x20u;  // 0030BFEF add esp, 0x20
    return Ret(c);  // 0030BFF2 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0030BF90) { decomp::exact::FE_BonusCESetText(ctx); }

// ---- from fe_setup.cpp ----
// The front end's menu setup functions (FE_Setup*Menu): each finds the pictures and texts of its panel by name and
// keeps them in its menu object, and makes the copies of text items it needs (a1).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses (the
// element methods are called through their vtables, as the game does), and the branches are the game's.
// Callees: Panel_FindPicture 0x321650 and Panel_FindText 0x3215C0 (a name in ebx or on the stack), Heap_AllocAligned
// 0x42C10, UIText_Construct 0x320690 (a copy of a text item), Panel_SetLayer 0x310070, sprintf 0x1EE901.
namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// FE_SetupChapterMenu: the chapter select menu (stack argument; its panel in eax, kept at +0x34, nothing done without one): the background, each chapter's pictures (chapter%i, chapter%iD, lock%i) and texts (chaptername%i, title%i, quote%i), names made with sprintf, and a copy of the Helpbar text (0x98 bytes, UIText_Construct)
void FE_SetupChapterMenu(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;  // 00324F70 sub esp, 0x1C
    Push(c, c.ebp);  // 00324F73 push ebp
    c.ebp = R32(c.esp + 0x24u);  // 00324F74 mov ebp, [esp+0x24]
    Push(c, c.edi);  // 00324F78 push edi
    c.edi = c.eax;  // 00324F79 mov edi, eax
    ua = c.edi;
    W32(c.ebp + 0x34u, c.edi);  // 00324F7D mov [ebp+0x34], edi
    if (ua == 0) goto loc_003251FB;  // 00324F80 jz 0x003251FB
    Push(c, c.esi);  // 00324F86 push esi
    Push(c, 0x2u);  // 00324F87 push 0x02
    CallAt(c, 0x00310070, 0x00324F8E);  // 00324F89 call 0x00310070
    c.eax = R32(c.ebp + 0x34u);  // 00324F8E mov eax, [ebp+0x34]
    Push(c, 0x82AB54u);  // 00324F91 push 0x82AB54
    CallAt(c, 0x00321650, 0x00324F9B);  // 00324F96 call 0x00321650
    W32(c.ebp + 0x18Cu, c.eax);  // 00324F9B mov [ebp+0x18C], eax
    c.eax = 0xFFFFFEE4u;  // 00324FA1 mov eax, 0xFFFFFEE4
    c.eax = c.eax - c.ebp;  // 00324FA6 sub eax, ebp
    W32(c.esp + 0x2Cu, 0x0u);  // 00324FA8 mov dword ptr [esp+0x2C], 0x00
    W8(c.esp + 0xCu, uint8_t(0x19u));  // 00324FB0 mov byte ptr [esp+0x0C], 0x19
    W8(c.esp + 0xDu, uint8_t(0x21u));  // 00324FB5 mov byte ptr [esp+0x0D], 0x21
    W8(c.esp + 0xEu, uint8_t(0x28u));  // 00324FBA mov byte ptr [esp+0x0E], 0x28
    W8(c.esp + 0xFu, uint8_t(0xFFu));  // 00324FBF mov byte ptr [esp+0x0F], 0xFF
    c.esi = c.ebp + 0x11Cu;  // 00324FC4 lea esi, [ebp+0x11C]
    W32(c.esp + 0x10u, c.eax);  // 00324FCA mov [esp+0x10], eax
    Push(c, c.ebx);  // 00324FCE push ebx
loc_00324FD0:
    c.edi = R32(c.esp + 0x30u);  // 00324FD0 mov edi, [esp+0x30]
    c.edi = c.edi + 1u;  // 00324FD4 inc edi
    Push(c, c.edi);  // 00324FD5 push edi
    c.eax = c.esp + 0x1Cu;  // 00324FD6 lea eax, [esp+0x1C]
    Push(c, 0x82AB4Cu);  // 00324FDA push 0x82AB4C
    Push(c, c.eax);  // 00324FDF push eax
    CallAt(c, 0x001EE901, 0x00324FE5);  // 00324FE0 call 0x001EE901
    c.eax = R32(c.ebp + 0x34u);  // 00324FE5 mov eax, [ebp+0x34]
    c.esp = c.esp + 0xCu;  // 00324FE8 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 00324FEB lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00324FEF push ecx
    CallAt(c, 0x00321650, 0x00324FF5);  // 00324FF0 call 0x00321650
    W32(c.esi - 0xE0u, c.eax);  // 00324FF5 mov [esi-0xE0], eax
    c.edx = R32(c.eax);  // 00324FFB mov edx, [eax]
    Push(c, 0x0u);  // 00324FFD push 0x00
    c.ecx = c.eax;  // 00324FFF mov ecx, eax
    CallAt(c, R32(c.edx + 0x7Cu), 0x00325004);  // 00325001 call [edx+0x7C]
    Push(c, c.edi);  // 00325004 push edi
    c.eax = c.esp + 0x1Cu;  // 00325005 lea eax, [esp+0x1C]
    Push(c, 0x82AB40u);  // 00325009 push 0x82AB40
    Push(c, c.eax);  // 0032500E push eax
    CallAt(c, 0x001EE901, 0x00325014);  // 0032500F call 0x001EE901
    c.eax = R32(c.ebp + 0x34u);  // 00325014 mov eax, [ebp+0x34]
    c.esp = c.esp + 0xCu;  // 00325017 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 0032501A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0032501E push ecx
    CallAt(c, 0x00321650, 0x00325024);  // 0032501F call 0x00321650
    Push(c, c.edi);  // 00325024 push edi
    c.edx = c.esp + 0x1Cu;  // 00325025 lea edx, [esp+0x1C]
    Push(c, 0x82AB34u);  // 00325029 push 0x82AB34
    Push(c, c.edx);  // 0032502E push edx
    W32(c.esi - 0xA8u, c.eax);  // 0032502F mov [esi-0xA8], eax
    CallAt(c, 0x001EE901, 0x0032503A);  // 00325035 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0032503A add esp, 0x0C
    c.eax = c.esp + 0x18u;  // 0032503D lea eax, [esp+0x18]
    Push(c, c.eax);  // 00325041 push eax
    c.eax = R32(c.ebp + 0x34u);  // 00325042 mov eax, [ebp+0x34]
    CallAt(c, 0x00321650, 0x0032504A);  // 00325045 call 0x00321650
    W32(c.esi - 0x70u, c.eax);  // 0032504A mov [esi-0x70], eax
    c.edx = R32(c.eax);  // 0032504D mov edx, [eax]
    Push(c, 0x0u);  // 0032504F push 0x00
    c.ecx = c.eax;  // 00325051 mov ecx, eax
    CallAt(c, R32(c.edx + 0x7Cu), 0x00325056);  // 00325053 call [edx+0x7C]
    Push(c, c.edi);  // 00325056 push edi
    c.eax = c.esp + 0x1Cu;  // 00325057 lea eax, [esp+0x1C]
    Push(c, 0x82AB24u);  // 0032505B push 0x82AB24
    Push(c, c.eax);  // 00325060 push eax
    CallAt(c, 0x001EE901, 0x00325066);  // 00325061 call 0x001EE901
    c.ecx = R32(c.ebp + 0x34u);  // 00325066 mov ecx, [ebp+0x34]
    c.esp = c.esp + 0xCu;  // 00325069 add esp, 0x0C
    Push(c, c.ecx);  // 0032506C push ecx
    c.ebx = c.esp + 0x1Cu;  // 0032506D lea ebx, [esp+0x1C]
    CallAt(c, 0x003215C0, 0x00325076);  // 00325071 call 0x003215C0
    Push(c, c.edi);  // 00325076 push edi
    c.edx = c.ebx;  // 00325077 mov edx, ebx
    Push(c, 0x82AB1Cu);  // 00325079 push 0x82AB1C
    Push(c, c.edx);  // 0032507E push edx
    W32(c.esi - 0x38u, c.eax);  // 0032507F mov [esi-0x38], eax
    CallAt(c, 0x001EE901, 0x00325087);  // 00325082 call 0x001EE901
    c.eax = R32(c.ebp + 0x34u);  // 00325087 mov eax, [ebp+0x34]
    c.esp = c.esp + 0xCu;  // 0032508A add esp, 0x0C
    Push(c, c.eax);  // 0032508D push eax
    CallAt(c, 0x003215C0, 0x00325093);  // 0032508E call 0x003215C0
    Push(c, c.edi);  // 00325093 push edi
    c.ecx = c.ebx;  // 00325094 mov ecx, ebx
    Push(c, 0x82AB14u);  // 00325096 push 0x82AB14
    Push(c, c.ecx);  // 0032509B push ecx
    W32(c.esi, c.eax);  // 0032509C mov [esi], eax
    CallAt(c, 0x001EE901, 0x003250A3);  // 0032509E call 0x001EE901
    c.edx = R32(c.ebp + 0x34u);  // 003250A3 mov edx, [ebp+0x34]
    c.esp = c.esp + 0xCu;  // 003250A6 add esp, 0x0C
    Push(c, c.edx);  // 003250A9 push edx
    CallAt(c, 0x003215C0, 0x003250AF);  // 003250AA call 0x003215C0
    c.ecx = R32(c.esi - 0x38u);  // 003250AF mov ecx, [esi-0x38]
    c.edx = R32(c.esp + 0x30u);  // 003250B2 mov edx, [esp+0x30]
    Push(c, 0x0u);  // 003250B6 push 0x00
    Push(c, c.ecx);  // 003250B8 push ecx
    W32(c.esi + 0x38u, c.eax);  // 003250B9 mov [esi+0x38], eax
    c.eax = R32(c.ebp);  // 003250BC mov eax, [ebp]
    Push(c, c.edx);  // 003250BF push edx
    c.ecx = c.ebp;  // 003250C0 mov ecx, ebp
    CallAt(c, R32(c.eax + 0x4u), 0x003250C5);  // 003250C2 call [eax+0x04]
    Push(c, c.edi);  // 003250C5 push edi
    c.eax = c.ebx;  // 003250C6 mov eax, ebx
    Push(c, 0x82AB74u);  // 003250C8 push 0x82AB74
    Push(c, c.eax);  // 003250CD push eax
    CallAt(c, 0x001EE901, 0x003250D3);  // 003250CE call 0x001EE901
    c.ecx = R32(c.esp + 0x20u);  // 003250D3 mov ecx, [esp+0x20]
    c.edx = R32(c.ebp + 0x4u);  // 003250D7 mov edx, [ebp+0x04]
    c.ebx = c.ecx + c.esi * 1;  // 003250DA lea ebx, [ecx+esi*1]
    c.ecx = R32(c.ebx + c.edx * 1);  // 003250DD mov ecx, [ebx+edx*1]
    c.eax = R32(c.ecx);  // 003250E0 mov eax, [ecx]
    c.esp = c.esp + 0xCu;  // 003250E2 add esp, 0x0C
    c.edx = c.esp + 0x18u;  // 003250E5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 003250E9 push edx
    CallAt(c, R32(c.eax + 0x30u), 0x003250ED);  // 003250EA call [eax+0x30]
    c.eax = R32(c.esp + 0x30u);  // 003250ED mov eax, [esp+0x30]
    Push(c, c.eax);  // 003250F1 push eax
    c.ecx = c.esp + 0x1Cu;  // 003250F2 lea ecx, [esp+0x1C]
    Push(c, 0x82AB60u);  // 003250F6 push 0x82AB60
    Push(c, c.ecx);  // 003250FB push ecx
    CallAt(c, 0x001EE901, 0x00325101);  // 003250FC call 0x001EE901
    c.ecx = R32(c.esi);  // 00325101 mov ecx, [esi]
    c.edx = R32(c.ecx);  // 00325103 mov edx, [ecx]
    c.esp = c.esp + 0xCu;  // 00325105 add esp, 0x0C
    c.eax = c.esp + 0x18u;  // 00325108 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0032510C push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x00325110);  // 0032510D call [edx+0x6C]
    c.ecx = R32(c.esi);  // 00325110 mov ecx, [esi]
    c.eax = R32(c.esp + 0x10u);  // 00325112 mov eax, [esp+0x10]
    c.edx = R32(c.ecx);  // 00325116 mov edx, [ecx]
    Push(c, c.eax);  // 00325118 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x0032511F);  // 00325119 call [edx+0x90]
    c.ecx = R32(c.esi + 0x38u);  // 0032511F mov ecx, [esi+0x38]
    c.edx = R32(c.ecx);  // 00325122 mov edx, [ecx]
    Push(c, 0x82DFEBu);  // 00325124 push 0x82DFEB
    CallAt(c, R32(c.edx + 0x78u), 0x0032512C);  // 00325129 call [edx+0x78]
    c.eax = R32(c.esp + 0x30u);  // 0032512C mov eax, [esp+0x30]
    if (c.eax != 0xDu) {  // 00325133 jz 0x00325142
        c.edx = R32(c.ebp + 0x4u);  // 00325135 mov edx, [ebp+0x04]
        c.edx = R32(c.ebx + c.edx * 1);  // 00325138 mov edx, [ebx+edx*1]
        c.ecx = c.eax + 0x1u;  // 0032513B lea ecx, [eax+0x01]
        W16(c.edx + 0xEu, uint16_t((c.ecx & 0xFFFF)));  // 0032513E mov word ptr [edx+0x0E], cx
    }
    if (c.eax != 0) {  // 00325144 jz 0x00325151
        c.ecx = R32(c.ebp + 0x4u);  // 00325146 mov ecx, [ebp+0x04]
        c.edx = R32(c.ebx + c.ecx * 1);  // 00325149 mov edx, [ebx+ecx*1]
        c.eax = c.eax - 1u;  // 0032514C dec eax
        W16(c.edx + 0xCu, uint16_t((c.eax & 0xFFFF)));  // 0032514D mov word ptr [edx+0x0C], ax
    }
    c.esi = c.esi + 0x4u;  // 00325151 add esi, 0x04
    ua = c.edi; ub = 0xEu;
    W32(c.esp + 0x30u, c.edi);  // 00325157 mov [esp+0x30], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_00324FD0;  // 0032515B jl 0x00324FD0
    c.eax = R32(c.ebp + 0x34u);  // 00325161 mov eax, [ebp+0x34]
    Push(c, c.eax);  // 00325164 push eax
    c.ebx = 0x82CBD0u;  // 00325165 mov ebx, 0x82CBD0
    CallAt(c, 0x003215C0, 0x0032516F);  // 0032516A call 0x003215C0
    Push(c, 0x98u);  // 0032516F push 0x98
    c.esi = c.eax;  // 00325174 mov esi, eax
    CallAt(c, 0x00042C10, 0x0032517B);  // 00325176 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0032517B add esp, 0x04
    c.edi = c.eax;  // 0032517E mov edi, eax
    ua = c.edi;
    c.ebx = Pop(c);  // 00325182 pop ebx
    if (ua != 0) {  // 00325183 jz 0x003251DC
        c.edx = R32(c.esi);  // 00325185 mov edx, [esi]
        c.eax = c.esp + 0x2Cu;  // 00325187 lea eax, [esp+0x2C]
        Push(c, c.eax);  // 0032518B push eax
        c.ecx = c.esi;  // 0032518C mov ecx, esi
        CallAt(c, R32(c.edx + 0xB4u), 0x00325194);  // 0032518E call [edx+0xB4]
        c.ecx = R32(c.eax);  // 00325194 mov ecx, [eax]
        c.edx = R32(c.esi);  // 00325196 mov edx, [esi]
        Push(c, c.ecx);  // 00325198 push ecx
        c.ecx = c.esi;  // 00325199 mov ecx, esi
        CallAt(c, R32(c.edx + 0xA4u), 0x003251A1);  // 0032519B call [edx+0xA4]
        c.eax = R32(c.esi);  // 003251A1 mov eax, [esi]
        Push(c, c.ecx);  // 003251A3 push ecx
        FstpF(c, c.esp);  // 003251A4 fstp [esp]
        Push(c, 0x0u);  // 003251A7 push 0x00
        Push(c, 0x0u);  // 003251A9 push 0x00
        c.ecx = c.esi;  // 003251AB mov ecx, esi
        CallAt(c, R32(c.eax + 0xCCu), 0x003251B3);  // 003251AD call [eax+0xCC]
        c.edx = R32(c.esi);  // 003251B3 mov edx, [esi]
        Push(c, c.ecx);  // 003251B5 push ecx
        c.ecx = c.esi;  // 003251B6 mov ecx, esi
        FstpF(c, c.esp);  // 003251B8 fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x003251C1);  // 003251BB call [edx+0xC8]
        c.eax = R32(c.esi);  // 003251C1 mov eax, [esi]
        Push(c, c.ecx);  // 003251C3 push ecx
        c.ecx = c.esi;  // 003251C4 mov ecx, esi
        FstpF(c, c.esp);  // 003251C6 fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x003251CF);  // 003251C9 call [eax+0xB0]
        Push(c, c.eax);  // 003251CF push eax
        Push(c, c.edi);  // 003251D0 push edi
        c.ecx = 0u;  // 003251D1 xor ecx, ecx
        c.edx = 0u;  // 003251D3 xor edx, edx
        CallAt(c, 0x00320690, 0x003251DA);  // 003251D5 call 0x00320690
        goto loc_003251DE;  // 003251DA jmp 0x003251DE
    }
    c.eax = 0u;  // 003251DC xor eax, eax
loc_003251DE:
    W32(c.ebp + 0x38u, c.eax);  // 003251DE mov [ebp+0x38], eax
    c.edx = R32(c.eax);  // 003251E1 mov edx, [eax]
    Push(c, 0x1u);  // 003251E3 push 0x01
    c.ecx = c.eax;  // 003251E5 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x003251ED);  // 003251E7 call [edx+0x13C]
    c.ecx = R32(c.ebp + 0x38u);  // 003251ED mov ecx, [ebp+0x38]
    c.eax = R32(c.ecx);  // 003251F0 mov eax, [ecx]
    Push(c, 0x82C37Cu);  // 003251F2 push 0x82C37C
    CallAt(c, R32(c.eax + 0x6Cu), 0x003251FA);  // 003251F7 call [eax+0x6C]
    c.esi = Pop(c);  // 003251FA pop esi
loc_003251FB:
    c.edi = Pop(c);  // 003251FB pop edi
    c.ebp = Pop(c);  // 003251FC pop ebp
    c.esp = c.esp + 0x1Cu;  // 003251FD add esp, 0x1C
    return Ret(c, 0x4);  // 00325200 ret 0x04
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(00324F70) { FE_SetupChapterMenu(ctx); }

// ---- from fe_small.cpp ----
// Small methods of the front end's and the HUD's C++ objects (elements, texts, menu items, menus, dialogs, HUD
// components): getters and setters of single fields, the forwarding of a call to an owned object's vtable, alignment
// and focus setters, and a few wrappers that pass their arguments on.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction: every register the game's code sets is set the same way, pushes land where the
// game's do, calls are made at the game's stack depth with its return addresses, and tail jumps stay tail jumps (the
// callee returns straight to the caller). The objects are thiscall (ecx); a few of the game's helpers take the object
// in esi, eax or edi.
namespace decomp {
namespace {

uint32_t R32_fe_small(uint32_t a) { return kernel::R32(a); }
void W32_fe_small(uint32_t a, uint32_t v) { kernel::W32(a, v); }
uint8_t R8_fe_small(uint32_t a) { return kernel::G<uint8_t>(a); }
void W8_fe_small(uint32_t a, uint8_t v) { kernel::G<uint8_t>(a) = v; }
float RF(uint32_t a) { return kernel::G<float>(a); }
void SetLow8_fe_small(uint32_t& r, uint8_t v) { r = (r & 0xFFFFFF00u) | v; }

void Push_fe_small(X86Context& c, uint32_t v) {
    c.esp -= 4;
    W32_fe_small(c.esp, v);
}
uint32_t Pop_fe_small(X86Context& c) {
    const uint32_t v = R32_fe_small(c.esp);
    c.esp += 4;
    return v;
}

// a call: the return address pushed, the function run; esp as the callee leaves it
void CallAt_fe_small(X86Context& c, uint32_t fn, uint32_t ret) {
    Push_fe_small(c, ret);
    X86GuestFp guest_fp(c);
    x86_icall(c, kernel::g_base, fn);
}

// a tail jump: the function run on the caller's return address (it returns straight to the caller)
void Jump_fe_small(X86Context& c, uint32_t fn) {
    X86GuestFp guest_fp(c);
    x86_icall(c, kernel::g_base, fn);
}

// movss from memory: the low lane loaded, the others cleared
void LoadSS_fe_small(X86Context& c, int x, uint32_t a) {
    c.xmm[x].u[0] = R32_fe_small(a);
    c.xmm[x].u[1] = c.xmm[x].u[2] = c.xmm[x].u[3] = 0;
}

// comiss a, b: true when a > b (ordered), as jbe falls through
bool Above(float a, float b) { return !(a != a || b != b) && a > b; }

// a script string (ecx) made empty (ScriptString_Init with 0)
void ScriptString_InitEmpty(X86Context& c) {
    Push_fe_small(c, 0);
    CallAt_fe_small(c, 0x0011D5D0, 0x00011277);
    c.esp += 4;
}

// UIElement_GetDepth: +8 on the x87 stack
void UIElement_GetDepth(X86Context& c) {
    x87_push(c, double(RF(c.ecx + 8)));
    c.esp += 4;
}

// UIElement_IsFlag4: bit 2 of +0x10
void UIElement_IsFlag4(X86Context& c) {
    c.eax = (uint32_t(R8_fe_small(c.ecx + 0x10)) >> 2) & 1;
    c.esp += 4;
}

// UIElement_SetFlag2 (on): vtable +0xdc with (2, on)
void UIElement_SetFlag2(X86Context& c) {
    c.edx = R32_fe_small(c.esp + 4);
    c.eax = R32_fe_small(c.ecx);
    Push_fe_small(c, c.edx);
    Push_fe_small(c, 2);
    CallAt_fe_small(c, R32_fe_small(c.eax + 0xDC), 0x0001138F);
    c.esp += 8;
}

// UIElement_IsFlag2: vtable +0xd8 with 2
void UIElement_IsFlag2(X86Context& c) {
    c.eax = R32_fe_small(c.ecx);
    Push_fe_small(c, 2);
    CallAt_fe_small(c, R32_fe_small(c.eax + 0xD8), 0x000113AA);
    c.esp += 4;
}

// a word at +0x18 set (ret 4); eax the value
void UIElement_Set18(X86Context& c) {
    c.eax = R32_fe_small(c.esp + 4);
    W32_fe_small(c.ecx + 0x18, c.eax);
    c.esp += 8;
}

// UITextBase_SetName / UITextBase_SetText: the script string at off set from a C string (a tail jump)
void UITextBase_AssignString(X86Context& c, uint32_t off) {
    c.ecx += off;
    Jump_fe_small(c, 0x0011DD20);
}

// a float at off set from the argument (movss through xmm0; ret 4)
void SetFloatField(X86Context& c, uint32_t off) {
    LoadSS_fe_small(c, 0, c.esp + 4);
    W32_fe_small(c.ecx + off, c.xmm[0].u[0]);
    c.esp += 8;
}

// UITextBase_SetAlpha (alpha): alpha * 255 (x87, the game's precision) truncated by _ftol into the byte +0x53
void UITextBase_SetAlpha(X86Context& c) {
    const uint32_t esp0 = c.esp;
    x87_push(c, double(RF(esp0 + 4)));
    Push_fe_small(c, c.esi);
    c.st[c.top] = x87_prec(c, c.st[c.top] * double(RF(0x0083EB8C)));
    c.esi = c.ecx;
    CallAt_fe_small(c, 0x001F0BF4, 0x000115B2);
    W8_fe_small(c.esi + 0x53, uint8_t(c.eax));
    c.esi = Pop_fe_small(c);
    c.esp += 8;
}

// a word set at off (ret 4); eax the value
void SetWordField(X86Context& c, uint32_t off) {
    c.eax = R32_fe_small(c.esp + 4);
    W32_fe_small(c.ecx + off, c.eax);
    c.esp += 8;
}

// a float field on the x87 stack
void GetFloatField(X86Context& c, uint32_t off) {
    x87_push(c, double(RF(c.ecx + off)));
    c.esp += 4;
}

// a word field in eax
void GetWordField(X86Context& c, uint32_t off) {
    c.eax = R32_fe_small(c.ecx + off);
    c.esp += 4;
}

// UITextBase_GetColor (out): the word +0x50 into out (ecx ends the color)
void UITextBase_GetColor(X86Context& c) {
    c.ecx = R32_fe_small(c.ecx + 0x50);
    c.eax = R32_fe_small(c.esp + 4);
    W32_fe_small(c.eax, c.ecx);
    c.esp += 8;
}

// UITextBase_HasFlags (bits): the sign-extended flag byte +0x5c tested against bits; al 1 when any is set
void UITextBase_HasFlags(X86Context& c) {
    c.eax = uint32_t(int32_t(int8_t(R8_fe_small(c.ecx + 0x5C))));
    const bool nz = (R32_fe_small(c.esp + 4) & c.eax) != 0;
    SetLow8_fe_small(c.eax, nz ? 1 : 0);
    c.esp += 8;
}

// a pair of words (a handle) cleared; eax the object
void Handle_Clear(X86Context& c) {
    c.eax = c.ecx;
    kernel::G<uint16_t>(c.eax) = 0;
    kernel::G<uint16_t>(c.eax + 2) = 0;
    c.esp += 4;
}

// UIElement_SetRectOf (a, b): vtable +0x50 with its position (+0x14, +0x18), a, a and b (ret 8)
void UIElement_SetRectSquare(X86Context& c) {
    c.eax = R32_fe_small(c.esp + 8);
    c.edx = R32_fe_small(c.ecx);
    Push_fe_small(c, c.eax);
    c.eax = R32_fe_small(c.esp + 8);
    Push_fe_small(c, c.eax);
    Push_fe_small(c, c.eax);
    c.eax = R32_fe_small(c.ecx + 0x18);
    Push_fe_small(c, c.eax);
    c.eax = R32_fe_small(c.ecx + 0x14);
    Push_fe_small(c, c.eax);
    CallAt_fe_small(c, R32_fe_small(c.edx + 0x50), 0x00011958);
    c.esp += 12;
}

// UIPicture_GetColor (out): the first quad's color (+0x50) written to out byte by byte
void UIPicture_GetColor(X86Context& c) {
    c.eax = R32_fe_small(c.ecx + 0x20);
    c.ecx = R32_fe_small(c.eax);
    c.ecx = R32_fe_small(c.ecx + 0x50);
    c.eax = R32_fe_small(c.esp + 4);
    c.edx = c.ecx >> 8;
    W8_fe_small(c.eax + 1, uint8_t(c.edx));
    c.edx = c.ecx;
    W8_fe_small(c.eax, uint8_t(c.ecx));
    c.edx >>= 16;
    c.ecx >>= 24;
    W8_fe_small(c.eax + 2, uint8_t(c.edx));
    W8_fe_small(c.eax + 3, uint8_t(c.ecx));
    c.esp += 8;
}

// UITextBase_SetFadeTime (t, n): t clamped to [0, 0x83eb9c], then (n * 1000 + t) * 0x83ec68 to vtable +0x24 (ret 8)
void UITextBase_SetFadeTime(X86Context& c) {
    c.xmm[1].u[0] = c.xmm[1].u[1] = c.xmm[1].u[2] = c.xmm[1].u[3] = 0;
    LoadSS_fe_small(c, 0, c.esp + 4);
    bool take = Above(c.xmm[1].f[0], c.xmm[0].f[0]);
    if (!take) {
        LoadSS_fe_small(c, 1, 0x0083EB9C);
        take = Above(c.xmm[0].f[0], c.xmm[1].f[0]);
    }
    if (take) c.xmm[0] = c.xmm[1];
    c.edx = R32_fe_small(c.esp + 8);
    c.eax = R32_fe_small(c.ecx);
    c.edx = c.edx * 0x3E8u;
    c.xmm[1].f[0] = float(int32_t(c.edx));
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * RF(0x0083EC68);
    Push_fe_small(c, c.ecx);
    W32_fe_small(c.esp, c.xmm[1].u[0]);
    CallAt_fe_small(c, R32_fe_small(c.eax + 0x24), 0x0030FC13);
    c.esp += 0xC;
}

// UITextLine_SetColor (color): +0x50 set, bit 3 of the flags (+0x5c) cleared and bit 0 set (ret 4)
void UITextLine_SetColor(X86Context& c) {
    c.eax = R32_fe_small(c.esp + 4);
    W32_fe_small(c.ecx + 0x50, c.eax);
    SetLow8_fe_small(c.edx, uint8_t((R8_fe_small(c.ecx + 0x5C) & 0xF7) | 1));
    W8_fe_small(c.ecx + 0x5C, uint8_t(c.edx));
    c.esp += 8;
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(00011270) { ScriptString_InitEmpty(ctx); }
DECOMP_FUNC(00011300) { UIElement_GetDepth(ctx); }
DECOMP_FUNC(00011330) { UIElement_IsFlag4(ctx); }
DECOMP_FUNC(00011380) { UIElement_SetFlag2(ctx); }
DECOMP_FUNC(000113A0) { UIElement_IsFlag2(ctx); }
DECOMP_FUNC(000113C0) { UIElement_Set18(ctx); }
DECOMP_FUNC(000114B0) { UITextBase_AssignString(ctx, 0x54); }
DECOMP_FUNC(00011530) { UITextBase_AssignString(ctx, 0x1C); }
DECOMP_FUNC(00011580) { SetFloatField(ctx, 0x2C); }
DECOMP_FUNC(000115A0) { UITextBase_SetAlpha(ctx); }
DECOMP_FUNC(000115C0) { SetWordField(ctx, 0x58); }
DECOMP_FUNC(00011610) { GetFloatField(ctx, 0x38); }
DECOMP_FUNC(00011640) { GetWordField(ctx, 0x18); }
DECOMP_FUNC(00011650) { UITextBase_GetColor(ctx); }
DECOMP_FUNC(00011690) { GetFloatField(ctx, 0x2C); }
DECOMP_FUNC(000116A0) { UITextBase_HasFlags(ctx); }
DECOMP_FUNC(00011750) { Handle_Clear(ctx); }
DECOMP_FUNC(00011760) { GetWordField(ctx, 0x78); }
DECOMP_FUNC(000118C0) { SetFloatField(ctx, 0x64); }
DECOMP_FUNC(00011940) { UIElement_SetRectSquare(ctx); }
DECOMP_FUNC(00011A20) { GetFloatField(ctx, 0x14); }
DECOMP_FUNC(00011A30) { GetFloatField(ctx, 0x18); }
DECOMP_FUNC(00011A50) { GetFloatField(ctx, 0x30); }
DECOMP_FUNC(00011A60) { UIPicture_GetColor(ctx); }
DECOMP_FUNC(0030FBD0) { UITextBase_SetFadeTime(ctx); }
DECOMP_FUNC(003159A0) { UITextLine_SetColor(ctx); }

// ---- from game_mid.cpp ----
// Middle-sized game and front-end functions: weapons, dialogue, waits, spawns and orientation of entities, the
// entity method table, HUD layout and scaling, text lines and wrapping, pictures and panels.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// UITextLine_Draw: a text line drawn: each character's glyph (by its font in 0x95f8d4, 0x95f8dc) drawn (0x661c0) from the line's substrings (0x11e290)
void UITextLine_Draw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00320CE0 push ecx
    c.eax = R32(c.esi + 0x1Cu);  // 00320CE1 mov eax, [esi+0x1C]
    if (int32_t(c.eax) <= 0) goto loc_00320EC5;  // 00320CE6 jle 0x00320EC5
    c.eax = R32(c.esi + 0x18u);  // 00320CEC mov eax, [esi+0x18]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax)))));  // 00320CEF movsx eax, word ptr [eax]
    Push(c, c.eax);  // 00320CF2 push eax
    Push(c, 0x0u);  // 00320CF3 push 0x00
    c.edx = c.esp + 0x8u;  // 00320CF5 lea edx, [esp+0x08]
    c.ecx = c.esi + 0x14u;  // 00320CF9 lea ecx, [esi+0x14]
    Push(c, c.edx);  // 00320CFC push edx
    CallAt(c, 0x0011E290, 0x00320D02);  // 00320CFD call 0x0011E290
    c.eax = R32(c.eax);  // 00320D02 mov eax, [eax]
    if (c.eax != 0) {  // 00320D06 jz 0x00320D0D
        c.ecx = c.eax + 0x6u;  // 00320D08 lea ecx, [eax+0x06]
        goto loc_00320D0F;  // 00320D0B jmp 0x00320D0F
    }
    c.ecx = 0u;  // 00320D0D xor ecx, ecx
loc_00320D0F:
    c.eax = R32(c.esi);  // 00320D0F mov eax, [esi]
    if (c.eax == 0x7u) goto loc_00320D24;  // 00320D14 jz 0x00320D24
    if (c.eax == 0x8u) goto loc_00320D24;  // 00320D19 jz 0x00320D24
    c.eax = R32(c.eax * 4 + 0x95F8D4u);  // 00320D1B mov eax, [eax*4+0x95F8D4]
    goto loc_00320D26;  // 00320D22 jmp 0x00320D26
loc_00320D24:
    c.eax = 0u;  // 00320D24 xor eax, eax
loc_00320D26:
    c.edx = R32(c.esp + 0x18u);  // 00320D26 mov edx, [esp+0x18]
    Push(c, c.ebp);  // 00320D2A push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00320D2B mov ebp, [esp+0x0C]
    Push(c, c.edi);  // 00320D2F push edi
    Push(c, c.edx);  // 00320D30 push edx
    c.edx = R32(c.esp + 0x20u);  // 00320D31 mov edx, [esp+0x20]
    Push(c, c.edx);  // 00320D35 push edx
    c.edx = R32(c.esp + 0x1Cu);  // 00320D36 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 00320D3A push edx
    c.edx = R32(c.esi + 0x8u);  // 00320D3B mov edx, [esi+0x08]
    Push(c, c.ebp);  // 00320D3E push ebp
    Push(c, c.edx);  // 00320D3F push edx
    c.edx = R32(c.esi + 0x4u);  // 00320D40 mov edx, [esi+0x04]
    Push(c, c.edx);  // 00320D43 push edx
    Push(c, c.ecx);  // 00320D44 push ecx
    Push(c, c.eax);  // 00320D45 push eax
    CallAt(c, 0x000661C0, 0x00320D4B);  // 00320D46 call 0x000661C0
    c.esp = c.esp + 0x20u;  // 00320D4B add esp, 0x20
    c.ecx = c.esp + 0x8u;  // 00320D4E lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x00320D57);  // 00320D52 call 0x0011D640
    c.ecx = R32(c.esi + 0x1Cu);  // 00320D57 mov ecx, [esi+0x1C]
    c.eax = c.ecx + 0x1u;  // 00320D5A lea eax, [ecx+0x01]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00320D5D cdq
    c.eax = c.eax - c.edx;  // 00320D5E sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 00320D60 sar eax, 0x01
    c.edi = 0u;  // 00320D62 xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_00320EBF;  // 00320D66 jle 0x00320EBF
    Push(c, c.ebx);  // 00320D6C push ebx
    c.ebx = 0u;  // 00320D6D xor ebx, ebx
loc_00320D70:
    c.eax = R32(c.esi + 0x18u);  // 00320D70 mov eax, [esi+0x18]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + c.edi * 8)))));  // 00320D73 movsx edx, word ptr [eax+edi*8]
    c.ecx = c.ecx - 1u;  // 00320D77 dec ecx
    ua = c.ebx; ub = c.ecx;
    c.eax = c.eax + c.edi * 8;  // 00320D7A lea eax, [eax+edi*8]
    if (ua == ub) {  // 00320D7D jnz 0x00320D90
        c.eax = R32(c.esi + 0x14u);  // 00320D7F mov eax, [esi+0x14]
        if (c.eax != 0) {  // 00320D84 jz 0x00320D8C
            c.eax = uint32_t(R16(c.eax + 0x2u));  // 00320D86 movzx eax, word ptr [eax+0x02]
            goto loc_00320D94;  // 00320D8A jmp 0x00320D94
        }
        c.eax = 0u;  // 00320D8C xor eax, eax
        goto loc_00320D94;  // 00320D8E jmp 0x00320D94
    }
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x4u)))));  // 00320D90 movsx eax, word ptr [eax+0x04]
loc_00320D94:
    c.eax = c.eax - c.edx;  // 00320D94 sub eax, edx
    Push(c, c.eax);  // 00320D96 push eax
    Push(c, c.edx);  // 00320D97 push edx
    c.ecx = c.esp + 0x1Cu;  // 00320D98 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00320D9C push ecx
    c.ecx = c.esi + 0x14u;  // 00320D9D lea ecx, [esi+0x14]
    CallAt(c, 0x0011E290, 0x00320DA5);  // 00320DA0 call 0x0011E290
    c.eax = R32(c.eax);  // 00320DA5 mov eax, [eax]
    if (c.eax != 0) {  // 00320DA9 jz 0x00320DB0
        c.ecx = c.eax + 0x6u;  // 00320DAB lea ecx, [eax+0x06]
        goto loc_00320DB2;  // 00320DAE jmp 0x00320DB2
    }
    c.ecx = 0u;  // 00320DB0 xor ecx, ecx
loc_00320DB2:
    c.edx = R32(c.esp + 0x28u);  // 00320DB2 mov edx, [esp+0x28]
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 00320DB6 movss xmm0, dword ptr [esi+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x2Cu);  // 00320DBB subss xmm0, [esp+0x2C]
    c.eax = R32(0x95F8DCu);  // 00320DC1 mov eax, [0x0095F8DC]
    Push(c, c.edx);  // 00320DC6 push edx
    Push(c, c.edx);  // 00320DC7 push edx
    c.edx = R32(c.esp + 0x24u);  // 00320DC8 mov edx, [esp+0x24]
    Push(c, c.edx);  // 00320DCC push edx
    c.edx = R32(c.esi + 0x18u);  // 00320DCD mov edx, [esi+0x18]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + c.edi * 8 + 0x2u)))));  // 00320DD0 movsx edx, word ptr [edx+edi*8+0x02]
    Push(c, c.ebp);  // 00320DD5 push ebp
    c.esp = c.esp - 0x8u;  // 00320DD6 sub esp, 0x08
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00320DD9 movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00320DDF cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x4u);  // 00320DE3 addss xmm0, [esi+0x04]
    W32(c.esp, c.xmm[0].u[0]);  // 00320DE8 movss [esp], xmm0
    Push(c, c.ecx);  // 00320DED push ecx
    Push(c, c.eax);  // 00320DEE push eax
    CallAt(c, 0x000661C0, 0x00320DF4);  // 00320DEF call 0x000661C0
    c.esp = c.esp + 0x20u;  // 00320DF4 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 00320DF7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x00320E00);  // 00320DFB call 0x0011D640
    c.eax = R32(c.esi + 0x1Cu);  // 00320E00 mov eax, [esi+0x1C]
    c.ecx = c.eax - 0x1u;  // 00320E03 lea ecx, [eax-0x01]
    if (int32_t(c.ebx) >= int32_t(c.ecx)) goto loc_00320EA7;  // 00320E08 jnl 0x00320EA7
    c.edx = R32(c.esi + 0x18u);  // 00320E0E mov edx, [esi+0x18]
    c.ecx = c.edx + c.edi * 8;  // 00320E11 lea ecx, [edx+edi*8]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x4u)))));  // 00320E14 movsx edx, word ptr [ecx+0x04]
    c.eax = c.eax + 0xFFFFFFFEu;  // 00320E18 add eax, 0xFFFFFFFE
    if (c.ebx == c.eax) {  // 00320E1D jnz 0x00320E30
        c.eax = R32(c.esi + 0x14u);  // 00320E1F mov eax, [esi+0x14]
        if (c.eax != 0) {  // 00320E24 jz 0x00320E2C
            c.eax = uint32_t(R16(c.eax + 0x2u));  // 00320E26 movzx eax, word ptr [eax+0x02]
            goto loc_00320E34;  // 00320E2A jmp 0x00320E34
        }
        c.eax = 0u;  // 00320E2C xor eax, eax
        goto loc_00320E34;  // 00320E2E jmp 0x00320E34
    }
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x8u)))));  // 00320E30 movsx eax, word ptr [ecx+0x08]
loc_00320E34:
    c.eax = c.eax - c.edx;  // 00320E34 sub eax, edx
    Push(c, c.eax);  // 00320E36 push eax
    Push(c, c.edx);  // 00320E37 push edx
    c.eax = c.esp + 0x14u;  // 00320E38 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00320E3C push eax
    c.ecx = c.esi + 0x14u;  // 00320E3D lea ecx, [esi+0x14]
    CallAt(c, 0x0011E290, 0x00320E45);  // 00320E40 call 0x0011E290
    c.eax = R32(c.eax);  // 00320E45 mov eax, [eax]
    if (c.eax != 0) {  // 00320E49 jz 0x00320E50
        c.ecx = c.eax + 0x6u;  // 00320E4B lea ecx, [eax+0x06]
        goto loc_00320E52;  // 00320E4E jmp 0x00320E52
    }
    c.ecx = 0u;  // 00320E50 xor ecx, ecx
loc_00320E52:
    c.eax = R32(c.esi);  // 00320E52 mov eax, [esi]
    if (c.eax == 0x7u) goto loc_00320E67;  // 00320E57 jz 0x00320E67
    if (c.eax == 0x8u) goto loc_00320E67;  // 00320E5C jz 0x00320E67
    c.eax = R32(c.eax * 4 + 0x95F8D4u);  // 00320E5E mov eax, [eax*4+0x95F8D4]
    goto loc_00320E69;  // 00320E65 jmp 0x00320E69
loc_00320E67:
    c.eax = 0u;  // 00320E67 xor eax, eax
loc_00320E69:
    c.edx = R32(c.esp + 0x24u);  // 00320E69 mov edx, [esp+0x24]
    Push(c, c.edx);  // 00320E6D push edx
    c.edx = R32(c.esp + 0x24u);  // 00320E6E mov edx, [esp+0x24]
    Push(c, c.edx);  // 00320E72 push edx
    c.edx = R32(c.esp + 0x20u);  // 00320E73 mov edx, [esp+0x20]
    Push(c, c.edx);  // 00320E77 push edx
    c.edx = R32(c.esi + 0x8u);  // 00320E78 mov edx, [esi+0x08]
    Push(c, c.ebp);  // 00320E7B push ebp
    Push(c, c.edx);  // 00320E7C push edx
    c.edx = R32(c.esi + 0x18u);  // 00320E7D mov edx, [esi+0x18]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + c.edi * 8 + 0x6u)))));  // 00320E80 movsx edx, word ptr [edx+edi*8+0x06]
    Push(c, c.ecx);  // 00320E85 push ecx
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00320E86 cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x4u);  // 00320E8A addss xmm0, [esi+0x04]
    W32(c.esp, c.xmm[0].u[0]);  // 00320E8F movss [esp], xmm0
    Push(c, c.ecx);  // 00320E94 push ecx
    Push(c, c.eax);  // 00320E95 push eax
    CallAt(c, 0x000661C0, 0x00320E9B);  // 00320E96 call 0x000661C0
    c.esp = c.esp + 0x20u;  // 00320E9B add esp, 0x20
    c.ecx = c.esp + 0xCu;  // 00320E9E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D640, 0x00320EA7);  // 00320EA2 call 0x0011D640
loc_00320EA7:
    c.ecx = R32(c.esi + 0x1Cu);  // 00320EA7 mov ecx, [esi+0x1C]
    c.eax = c.ecx + 0x1u;  // 00320EAA lea eax, [ecx+0x01]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00320EAD cdq
    c.eax = c.eax - c.edx;  // 00320EAE sub eax, edx
    c.edi = c.edi + 1u;  // 00320EB0 inc edi
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 00320EB1 sar eax, 0x01
    c.ebx = c.ebx + 0x2u;  // 00320EB3 add ebx, 0x02
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_00320D70;  // 00320EB8 jl 0x00320D70
    c.ebx = Pop(c);  // 00320EBE pop ebx
loc_00320EBF:
    c.edi = Pop(c);  // 00320EBF pop edi
    c.ebp = Pop(c);  // 00320EC0 pop ebp
    c.ecx = Pop(c);  // 00320EC1 pop ecx
    return Ret(c, 0x1C);  // 00320EC2 ret 0x1C
loc_00320EC5:
    c.eax = R32(c.esi + 0x14u);  // 00320EC5 mov eax, [esi+0x14]
    if (c.eax != 0) {  // 00320ECA jz 0x00320ED1
        c.ecx = c.eax + 0x6u;  // 00320ECC lea ecx, [eax+0x06]
        goto loc_00320ED3;  // 00320ECF jmp 0x00320ED3
    }
    c.ecx = 0u;  // 00320ED1 xor ecx, ecx
loc_00320ED3:
    c.eax = R32(c.esi);  // 00320ED3 mov eax, [esi]
    if (c.eax == 0x7u) goto loc_00320EE8;  // 00320ED8 jz 0x00320EE8
    if (c.eax == 0x8u) goto loc_00320EE8;  // 00320EDD jz 0x00320EE8
    c.eax = R32(c.eax * 4 + 0x95F8D4u);  // 00320EDF mov eax, [eax*4+0x95F8D4]
    goto loc_00320EEA;  // 00320EE6 jmp 0x00320EEA
loc_00320EE8:
    c.eax = 0u;  // 00320EE8 xor eax, eax
loc_00320EEA:
    c.edx = R32(c.esp + 0x18u);  // 00320EEA mov edx, [esp+0x18]
    Push(c, c.edx);  // 00320EEE push edx
    c.edx = R32(c.esp + 0x18u);  // 00320EEF mov edx, [esp+0x18]
    Push(c, c.edx);  // 00320EF3 push edx
    c.edx = R32(c.esp + 0x14u);  // 00320EF4 mov edx, [esp+0x14]
    Push(c, c.edx);  // 00320EF8 push edx
    c.edx = R32(c.esp + 0x14u);  // 00320EF9 mov edx, [esp+0x14]
    Push(c, c.edx);  // 00320EFD push edx
    c.edx = R32(c.esi + 0x8u);  // 00320EFE mov edx, [esi+0x08]
    Push(c, c.edx);  // 00320F01 push edx
    c.edx = R32(c.esi + 0x4u);  // 00320F02 mov edx, [esi+0x04]
    Push(c, c.edx);  // 00320F05 push edx
    Push(c, c.ecx);  // 00320F06 push ecx
    Push(c, c.eax);  // 00320F07 push eax
    CallAt(c, 0x000661C0, 0x00320F0D);  // 00320F08 call 0x000661C0
    c.esp = c.esp + 0x20u;  // 00320F0D add esp, 0x20
    c.ecx = Pop(c);  // 00320F10 pop ecx
    return Ret(c, 0x1C);  // 00320F11 ret 0x1C
}

// UIText_WrapLines: a text split into lines that fit the width: words measured (0x320b00), each line trimmed (0x11ed20, 0x11edf0) and laid out (0x320f20)
void UIText_WrapLines(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.esp + 0x4u);  // 0032B0D0 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x18u);  // 0032B0D4 mov ecx, [eax+0x18]
    c.esp = c.esp - 0x118u;  // 0032B0D7 sub esp, 0x118
    if (c.ecx == 0x8u) {  // 0032B0E0 jnz 0x0032B0ED
        c.eax = 0u;  // 0032B0E2 xor eax, eax
        c.esp = c.esp + 0x118u;  // 0032B0E4 add esp, 0x118
        return Ret(c, 0x10);  // 0032B0EA ret 0x10
    }
    c.xmm[0] = X86Xmm{};  // 0032B0ED xorps xmm0, xmm0
    Push(c, c.ebx);  // 0032B0F0 push ebx
    Push(c, c.ebp);  // 0032B0F1 push ebp
    c.ebp = 0u;  // 0032B0F2 xor ebp, ebp
    Push(c, 0x82DFEBu);  // 0032B0F4 push 0x82DFEB
    c.ecx = c.esp + 0xCu;  // 0032B0F9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.ebp);  // 0032B0FD mov [esp+0x10], ebp
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0032B101 movss [esp+0x18], xmm0
    CallAt(c, 0x0011EB50, 0x0032B10C);  // 0032B107 call 0x0011EB50
    c.ebx = R32(c.esp + 0x128u);  // 0032B10C mov ebx, [esp+0x128]
    if (uint32_t(R8(c.ebx)) == 0x0u) goto loc_0032B3FA;  // 0032B116 jz 0x0032B3FA
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x12Cu)));  // 0032B11C cvtsi2ss xmm0, [esp+0x12C]
    Push(c, c.esi);  // 0032B125 push esi
    Push(c, c.edi);  // 0032B126 push edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0032B127 movss [esp+0x24], xmm0
    W32(c.esp + 0x18u, c.ebp);  // 0032B12D mov [esp+0x18], ebp
    goto loc_0032B140;  // 0032B131 jmp 0x0032B140
loc_0032B133:
    c.ebx = R32(c.esp + 0x130u);  // 0032B133 mov ebx, [esp+0x130]
    c.ebx = c.ebx;  // 0032B13A lea ebx, [ebx]
loc_0032B140:
    c.edi = c.ebx + c.ebp * 1;  // 0032B140 lea edi, [ebx+ebp*1]
    Push(c, 0x82D280u);  // 0032B143 push 0x82D280
    Push(c, c.edi);  // 0032B148 push edi
    CallAt(c, 0x001EF010, 0x0032B14E);  // 0032B149 call 0x001EF010
    c.esi = c.eax;  // 0032B14E mov esi, eax
    Push(c, c.esi);  // 0032B150 push esi
    c.ecx = c.esp + 0x34u;  // 0032B151 lea ecx, [esp+0x34]
    Push(c, c.edi);  // 0032B155 push edi
    c.ebp = c.ebp + c.esi;  // 0032B156 add ebp, esi
    SetLow8(c.ebx, uint32_t(R8(c.ebx + c.ebp * 1)));  // 0032B158 mov bl, byte ptr [ebx+ebp*1]
    Push(c, c.ecx);  // 0032B15B push ecx
    CallAt(c, 0x001EED80, 0x0032B161);  // 0032B15C call 0x001EED80
    c.esp = c.esp + 0x14u;  // 0032B161 add esp, 0x14
    ua = (c.ebx & 0xFF);
    W8(c.esp + c.esi * 1 + 0x28u, uint8_t(0x0u));  // 0032B166 mov byte ptr [esp+esi*1+0x28], 0x00
    if (ua == 0) goto loc_0032B192;  // 0032B16B jz 0x0032B192
    c.ebp = c.ebp + 1u;  // 0032B16D inc ebp
    if ((c.ebx & 0xFF) != 0x2Du) goto loc_0032B253;  // 0032B171 jnz 0x0032B253
    c.edi = c.esp + 0x28u;  // 0032B177 lea edi, [esp+0x28]
    c.edi = c.edi - 1u;  // 0032B17B dec edi
    c.esp = c.esp;  // 0032B17C lea esp, [esp]
loc_0032B180:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x1u)));  // 0032B180 mov al, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 0032B183 inc edi
    if ((c.eax & 0xFF) != 0) goto loc_0032B180;  // 0032B186 jnz 0x0032B180
    SetLow16(c.edx, uint32_t(R16(0x82D720u)));  // 0032B188 mov dx, word ptr [0x0082D720]
    W16(c.edi, uint16_t((c.edx & 0xFFFF)));  // 0032B18F mov word ptr [edi], dx
loc_0032B192:
    c.edi = R32(c.esp + 0x12Cu);  // 0032B192 mov edi, [esp+0x12C]
loc_0032B199:
    Push(c, 0x2u);  // 0032B199 push 0x02
    c.eax = c.esp + 0x2Cu;  // 0032B19B lea eax, [esp+0x2C]
    Push(c, 0x82D27Cu);  // 0032B19F push 0x82D27C
    Push(c, c.eax);  // 0032B1A4 push eax
    CallAt(c, 0x001EEAF0, 0x0032B1AA);  // 0032B1A5 call 0x001EEAF0
    c.esp = c.esp + 0xCu;  // 0032B1AA add esp, 0x0C
    if (c.eax != 0) goto loc_0032B1CF;  // 0032B1AF jnz 0x0032B1CF
    c.ecx = c.esp + 0x2Au;  // 0032B1B1 lea ecx, [esp+0x2A]
    Push(c, c.ecx);  // 0032B1B5 push ecx
    CallAt(c, 0x001EEB81, 0x0032B1BB);  // 0032B1B6 call 0x001EEB81
    W32(c.edi + 0x18u, c.eax);  // 0032B1BB mov [edi+0x18], eax
    c.esp = c.esp + 0x4u;  // 0032B1BE add esp, 0x04
    c.eax = c.esp + 0x2Cu;  // 0032B1C1 lea eax, [esp+0x2C]
loc_0032B1C5:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0032B1C5 mov cl, byte ptr [eax]
    W8(c.eax - 0x4u, uint8_t((c.ecx & 0xFF)));  // 0032B1C7 mov byte ptr [eax-0x04], cl
    c.eax = c.eax + 1u;  // 0032B1CA inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0032B1C5;  // 0032B1CD jnz 0x0032B1C5
loc_0032B1CF:
    c.edx = R32(c.edi + 0x64u);  // 0032B1CF mov edx, [edi+0x64]
    c.eax = R32(c.edi + 0x38u);  // 0032B1D2 mov eax, [edi+0x38]
    c.ecx = R32(c.edi + 0x18u);  // 0032B1D5 mov ecx, [edi+0x18]
    Push(c, c.edx);  // 0032B1D8 push edx
    Push(c, c.eax);  // 0032B1D9 push eax
    Push(c, c.ecx);  // 0032B1DA push ecx
    c.eax = c.esp + 0x34u;  // 0032B1DB lea eax, [esp+0x34]
    CallAt(c, 0x00320B00, 0x0032B1E4);  // 0032B1DF call 0x00320B00
    c.xmm[1] = c.xmm[0];  // 0032B1E4 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esp + 0x28u);  // 0032B1E7 addss xmm1, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 0032B1ED add esp, 0x0C
    fa = c.xmm[1].f[0]; fb = F(c.esp + 0x24u);
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0032B1F5 movss [esp+0x20], xmm1
    c.ecx = c.esp + 0x10u;  // 0032B1FB lea ecx, [esp+0x10]
    if (!(fa > fb)) goto loc_0032B353;  // 0032B1FF jbe 0x0032B353
    Push(c, 0x82E09Cu);  // 0032B205 push 0x82E09C
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0032B20A movss [esp+0x20], xmm0
    CallAt(c, 0x0011ED20, 0x0032B215);  // 0032B210 call 0x0011ED20
    Push(c, 0x82E09Cu);  // 0032B215 push 0x82E09C
    c.ecx = c.esp + 0x14u;  // 0032B21A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EDF0, 0x0032B223);  // 0032B21E call 0x0011EDF0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x138u)));  // 0032B223 mov al, byte ptr [esp+0x138]
    if ((c.eax & 0xFF) == 0) goto loc_0032B32F;  // 0032B22C jz 0x0032B32F
    c.edx = R32(c.esp + 0x14u);  // 0032B232 mov edx, [esp+0x14]
    if (int32_t(c.edx) >= int32_t(R32(c.edi + 0x7Cu))) goto loc_0032B32F;  // 0032B239 jnl 0x0032B32F
    c.eax = R32(c.esp + 0x10u);  // 0032B23F mov eax, [esp+0x10]
    if (c.eax == 0) goto loc_0032B312;  // 0032B245 jz 0x0032B312
    c.eax = c.eax + 0x6u;  // 0032B24B add eax, 0x06
    goto loc_0032B314;  // 0032B24E jmp 0x0032B314
loc_0032B253:
    if ((c.ebx & 0xFF) != 0x20u) goto loc_0032B276;  // 0032B256 jnz 0x0032B276
    c.edi = c.esp + 0x28u;  // 0032B258 lea edi, [esp+0x28]
    c.edi = c.edi - 1u;  // 0032B25C dec edi
    c.ecx = c.ecx;  // 0032B25D lea ecx, [ecx]
loc_0032B260:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x1u)));  // 0032B260 mov al, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 0032B263 inc edi
    if ((c.eax & 0xFF) != 0) goto loc_0032B260;  // 0032B266 jnz 0x0032B260
    SetLow16(c.eax, uint32_t(R16(0x82D6E4u)));  // 0032B268 mov ax, word ptr [0x0082D6E4]
    W16(c.edi, uint16_t((c.eax & 0xFFFF)));  // 0032B26E mov word ptr [edi], ax
    goto loc_0032B192;  // 0032B271 jmp 0x0032B192
loc_0032B276:
    if ((c.ebx & 0xFF) != 0xAu) goto loc_0032B192;  // 0032B279 jnz 0x0032B192
    c.xmm[0] = X86Xmm{};  // 0032B27F xorps xmm0, xmm0
    Push(c, 0x82E09Cu);  // 0032B282 push 0x82E09C
    c.ecx = c.esp + 0x14u;  // 0032B287 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0032B28B movss [esp+0x20], xmm0
    CallAt(c, 0x0011ED20, 0x0032B296);  // 0032B291 call 0x0011ED20
    Push(c, 0x82E09Cu);  // 0032B296 push 0x82E09C
    c.ecx = c.esp + 0x14u;  // 0032B29B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EDF0, 0x0032B2A4);  // 0032B29F call 0x0011EDF0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x138u)));  // 0032B2A4 mov al, byte ptr [esp+0x138]
    ua = (c.eax & 0xFF);
    c.edi = R32(c.esp + 0x12Cu);  // 0032B2AD mov edi, [esp+0x12C]
    if (ua == 0) goto loc_0032B2EB;  // 0032B2B4 jz 0x0032B2EB
    c.ecx = R32(c.esp + 0x14u);  // 0032B2B6 mov ecx, [esp+0x14]
    if (int32_t(c.ecx) >= int32_t(R32(c.edi + 0x7Cu))) goto loc_0032B2EB;  // 0032B2BD jnl 0x0032B2EB
    c.eax = R32(c.esp + 0x10u);  // 0032B2BF mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0032B2C5 jz 0x0032B2CC
        c.eax = c.eax + 0x6u;  // 0032B2C7 add eax, 0x06
        goto loc_0032B2CE;  // 0032B2CA jmp 0x0032B2CE
    }
    c.eax = 0u;  // 0032B2CC xor eax, eax
loc_0032B2CE:
    c.edx = R32(c.edi + 0x64u);  // 0032B2CE mov edx, [edi+0x64]
    c.ecx = R32(c.edi + 0x38u);  // 0032B2D1 mov ecx, [edi+0x38]
    c.esi = R32(c.edi + 0x80u);  // 0032B2D4 mov esi, [edi+0x80]
    Push(c, c.edx);  // 0032B2DA push edx
    c.edx = R32(c.edi + 0x18u);  // 0032B2DB mov edx, [edi+0x18]
    Push(c, c.ecx);  // 0032B2DE push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0032B2DF mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0032B2E3 push edx
    c.esi = c.esi + c.ecx;  // 0032B2E4 add esi, ecx
    CallAt(c, 0x00320F20, 0x0032B2EB);  // 0032B2E6 call 0x00320F20
loc_0032B2EB:
    Push(c, 0x82DFEBu);  // 0032B2EB push 0x82DFEB
    c.ecx = c.esp + 0x14u;  // 0032B2F0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x0032B2F9);  // 0032B2F4 call 0x0011DD20
    c.ecx = R32(c.esp + 0x14u);  // 0032B2F9 mov ecx, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 0032B2FD mov eax, [esp+0x18]
    c.ecx = c.ecx + 1u;  // 0032B301 inc ecx
    c.eax = c.eax + 0x20u;  // 0032B302 add eax, 0x20
    W32(c.esp + 0x14u, c.ecx);  // 0032B305 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.eax);  // 0032B309 mov [esp+0x18], eax
    goto loc_0032B199;  // 0032B30D jmp 0x0032B199
loc_0032B312:
    c.eax = 0u;  // 0032B312 xor eax, eax
loc_0032B314:
    c.ecx = R32(c.edi + 0x64u);  // 0032B314 mov ecx, [edi+0x64]
    c.edx = R32(c.edi + 0x38u);  // 0032B317 mov edx, [edi+0x38]
    c.esi = R32(c.edi + 0x80u);  // 0032B31A mov esi, [edi+0x80]
    Push(c, c.ecx);  // 0032B320 push ecx
    c.ecx = R32(c.edi + 0x18u);  // 0032B321 mov ecx, [edi+0x18]
    Push(c, c.edx);  // 0032B324 push edx
    Push(c, c.ecx);  // 0032B325 push ecx
    c.esi = c.esi + R32(c.esp + 0x24u);  // 0032B326 add esi, [esp+0x24]
    CallAt(c, 0x00320F20, 0x0032B32F);  // 0032B32A call 0x00320F20
loc_0032B32F:
    c.edx = c.esp + 0x28u;  // 0032B32F lea edx, [esp+0x28]
    Push(c, c.edx);  // 0032B333 push edx
    c.ecx = c.esp + 0x14u;  // 0032B334 lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x0032B33D);  // 0032B338 call 0x0011DD20
    c.ecx = R32(c.esp + 0x14u);  // 0032B33D mov ecx, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 0032B341 mov eax, [esp+0x18]
    c.ecx = c.ecx + 1u;  // 0032B345 inc ecx
    c.eax = c.eax + 0x20u;  // 0032B346 add eax, 0x20
    W32(c.esp + 0x14u, c.ecx);  // 0032B349 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.eax);  // 0032B34D mov [esp+0x18], eax
    goto loc_0032B369;  // 0032B351 jmp 0x0032B369
loc_0032B353:
    c.eax = c.esp + 0x28u;  // 0032B353 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0032B357 push eax
    CallAt(c, 0x0011EBC0, 0x0032B35D);  // 0032B358 call 0x0011EBC0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0032B35D movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0032B363 movss [esp+0x1C], xmm0
loc_0032B369:
    c.ebx = R32(c.esp + 0x130u);  // 0032B369 mov ebx, [esp+0x130]
    if (uint32_t(R8(c.ebx + c.ebp * 1)) != 0x0u) goto loc_0032B133;  // 0032B374 jnz 0x0032B133
    Push(c, 0x82E09Cu);  // 0032B37A push 0x82E09C
    c.ecx = c.esp + 0x14u;  // 0032B37F lea ecx, [esp+0x14]
    CallAt(c, 0x0011ED20, 0x0032B388);  // 0032B383 call 0x0011ED20
    Push(c, 0x82E09Cu);  // 0032B388 push 0x82E09C
    c.ecx = c.esp + 0x14u;  // 0032B38D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EDF0, 0x0032B396);  // 0032B391 call 0x0011EDF0
    c.eax = R32(c.esp + 0x10u);  // 0032B396 mov eax, [esp+0x10]
    if (c.eax == 0) goto loc_0032B3EE;  // 0032B39C jz 0x0032B3EE
    c.ecx = uint32_t(R16(c.eax + 0x2u));  // 0032B39E movzx ecx, word ptr [eax+0x02]
    if (int32_t(c.ecx) == 0) goto loc_0032B3EE;  // 0032B3A4 jbe 0x0032B3EE
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x138u)));  // 0032B3A6 mov cl, byte ptr [esp+0x138]
    if ((c.ecx & 0xFF) == 0) goto loc_0032B3DA;  // 0032B3AF jz 0x0032B3DA
    c.ecx = R32(c.esp + 0x14u);  // 0032B3B1 mov ecx, [esp+0x14]
    if (int32_t(c.ecx) >= int32_t(R32(c.edi + 0x7Cu))) goto loc_0032B3DA;  // 0032B3B8 jnl 0x0032B3DA
    c.edx = R32(c.edi + 0x64u);  // 0032B3BA mov edx, [edi+0x64]
    c.ecx = R32(c.edi + 0x38u);  // 0032B3BD mov ecx, [edi+0x38]
    c.esi = R32(c.edi + 0x80u);  // 0032B3C0 mov esi, [edi+0x80]
    Push(c, c.edx);  // 0032B3C6 push edx
    c.edx = R32(c.edi + 0x18u);  // 0032B3C7 mov edx, [edi+0x18]
    Push(c, c.ecx);  // 0032B3CA push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0032B3CB mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0032B3CF push edx
    c.eax = c.eax + 0x6u;  // 0032B3D0 add eax, 0x06
    c.esi = c.esi + c.ecx;  // 0032B3D3 add esi, ecx
    CallAt(c, 0x00320F20, 0x0032B3DA);  // 0032B3D5 call 0x00320F20
loc_0032B3DA:
    c.ecx = R32(c.esp + 0x14u);  // 0032B3DA mov ecx, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 0032B3DE mov eax, [esp+0x18]
    c.ecx = c.ecx + 1u;  // 0032B3E2 inc ecx
    c.eax = c.eax + 0x20u;  // 0032B3E3 add eax, 0x20
    W32(c.esp + 0x14u, c.ecx);  // 0032B3E6 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.eax);  // 0032B3EA mov [esp+0x18], eax
loc_0032B3EE:
    if (uint32_t(R8(c.ebx + c.ebp * 1)) != 0x0u) goto loc_0032B133;  // 0032B3F2 jnz 0x0032B133
    c.edi = Pop(c);  // 0032B3F8 pop edi
    c.esi = Pop(c);  // 0032B3F9 pop esi
loc_0032B3FA:
    c.ecx = c.esp + 0x8u;  // 0032B3FA lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x0032B403);  // 0032B3FE call 0x0011D640
    c.eax = R32(c.esp + 0xCu);  // 0032B403 mov eax, [esp+0x0C]
    c.ebp = Pop(c);  // 0032B407 pop ebp
    c.ebx = Pop(c);  // 0032B408 pop ebx
    c.esp = c.esp + 0x118u;  // 0032B409 add esp, 0x118
    return Ret(c, 0x10);  // 0032B40F ret 0x10
}

// UIPicture_SetQuadCorners: a picture's quad corners set from its bounds (0x3104b0, 0x32c430, 0x32c200), each vertex placed (0x5df30)
void UIPicture_SetQuadCorners(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x44u;  // 0032C770 sub esp, 0x44
    Push(c, c.ebx);  // 0032C773 push ebx
    c.ebx = c.ecx;  // 0032C774 mov ebx, ecx
    c.ecx = R32(c.esp + 0x50u);  // 0032C776 mov ecx, [esp+0x50]
    LoadSS(c, 0, R32(c.ecx + 0xCu));  // 0032C77A movss xmm0, dword ptr [ecx+0x0C]
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 0032C77F movss xmm1, dword ptr [ecx+0x08]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 2, R32(c.ecx + 0x4u));  // 0032C787 movss xmm2, dword ptr [ecx+0x04]
    LoadSS(c, 3, R32(c.ecx));  // 0032C78C movss xmm3, dword ptr [ecx]
    Push(c, c.esi);  // 0032C790 push esi
    if (fa > fb) {  // 0032C791 jbe 0x0032C796
        c.xmm[0] = c.xmm[1];  // 0032C793 movaps xmm0, xmm1
    }
    if (c.xmm[3].f[0] > c.xmm[2].f[0]) {  // 0032C799 jbe 0x0032C79E
        c.xmm[2] = c.xmm[3];  // 0032C79B movaps xmm2, xmm3
    }
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 0032C7A1 movss [esp+0x08], xmm2
    if (!(fa > fb)) {  // 0032C7A7 jnbe 0x0032C7AF
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0032C7A9 movss [esp+0x08], xmm0
    }
    c.eax = R32(c.esp + 0x50u);  // 0032C7AF mov eax, [esp+0x50]
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 0032C7B3 movss xmm0, dword ptr [eax+0x0C]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 0032C7B8 movss xmm1, dword ptr [eax+0x08]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 0032C7C0 movss xmm2, dword ptr [eax+0x04]
    LoadSS(c, 3, R32(c.eax));  // 0032C7C5 movss xmm3, dword ptr [eax]
    if (fa > fb) {  // 0032C7C9 jbe 0x0032C7CE
        c.xmm[0] = c.xmm[1];  // 0032C7CB movaps xmm0, xmm1
    }
    if (c.xmm[3].f[0] > c.xmm[2].f[0]) {  // 0032C7D1 jbe 0x0032C7D6
        c.xmm[2] = c.xmm[3];  // 0032C7D3 movaps xmm2, xmm3
    }
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 0032C7D9 movss [esp+0x0C], xmm2
    if (!(fa > fb)) {  // 0032C7DF jnbe 0x0032C7E7
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0032C7E1 movss [esp+0x0C], xmm0
    }
    LoadSS(c, 0, R32(c.ecx + 0xCu));  // 0032C7E7 movss xmm0, dword ptr [ecx+0x0C]
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 0032C7EC movss xmm1, dword ptr [ecx+0x08]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    LoadSS(c, 2, R32(c.ecx + 0x4u));  // 0032C7F4 movss xmm2, dword ptr [ecx+0x04]
    LoadSS(c, 7, R32(c.ecx));  // 0032C7F9 movss xmm7, dword ptr [ecx]
    if (fa > fb) {  // 0032C7FD jbe 0x0032C802
        c.xmm[0] = c.xmm[1];  // 0032C7FF movaps xmm0, xmm1
    }
    if (!(c.xmm[2].f[0] > c.xmm[7].f[0])) {  // 0032C805 jnbe 0x0032C80A
        c.xmm[7] = c.xmm[2];  // 0032C807 movaps xmm7, xmm2
    }
    if (c.xmm[0].f[0] > c.xmm[7].f[0]) {  // 0032C80D jbe 0x0032C817
        W32(c.esp + 0x50u, c.xmm[7].u[0]);  // 0032C80F movss [esp+0x50], xmm7
        goto loc_0032C820;  // 0032C815 jmp 0x0032C820
    }
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0032C817 movss [esp+0x50], xmm0
    c.xmm[7] = c.xmm[0];  // 0032C81D movaps xmm7, xmm0
loc_0032C820:
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 0032C820 movss xmm0, dword ptr [eax+0x0C]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 0032C825 movss xmm1, dword ptr [eax+0x08]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 0032C82D movss xmm2, dword ptr [eax+0x04]
    LoadSS(c, 6, R32(c.eax));  // 0032C832 movss xmm6, dword ptr [eax]
    if (fa > fb) {  // 0032C836 jbe 0x0032C83B
        c.xmm[0] = c.xmm[1];  // 0032C838 movaps xmm0, xmm1
    }
    if (!(c.xmm[2].f[0] > c.xmm[6].f[0])) {  // 0032C83E jnbe 0x0032C843
        c.xmm[6] = c.xmm[2];  // 0032C840 movaps xmm6, xmm2
    }
    if (c.xmm[0].f[0] > c.xmm[6].f[0]) {  // 0032C846 jbe 0x0032C850
        W32(c.esp + 0x54u, c.xmm[6].u[0]);  // 0032C848 movss [esp+0x54], xmm6
        goto loc_0032C859;  // 0032C84E jmp 0x0032C859
    }
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0032C850 movss [esp+0x54], xmm0
    c.xmm[6] = c.xmm[0];  // 0032C856 movaps xmm6, xmm0
loc_0032C859:
    c.esi = R32(c.ebx + 0x28u);  // 0032C859 mov esi, [ebx+0x28]
    if (c.esi == 0x1u) {  // 0032C85F jnz 0x0032C88A
        Push(c, c.ecx);  // 0032C861 push ecx
        c.ecx = R32(c.ebx + 0x20u);  // 0032C862 mov ecx, [ebx+0x20]
        c.edx = R32(c.ecx);  // 0032C865 mov edx, [ecx]
        Push(c, c.edx);  // 0032C867 push edx
        CallAt(c, 0x003104B0, 0x0032C86D);  // 0032C868 call 0x003104B0
        LoadSS(c, 6, R32(c.esp + 0x54u));  // 0032C86D movss xmm6, dword ptr [esp+0x54]
        LoadSS(c, 7, R32(c.esp + 0x50u));  // 0032C873 movss xmm7, dword ptr [esp+0x50]
        LoadSS(c, 4, R32(c.esp + 0x8u));  // 0032C879 movss xmm4, dword ptr [esp+0x08]
        LoadSS(c, 2, R32(c.esp + 0xCu));  // 0032C87F movss xmm2, dword ptr [esp+0x0C]
        goto loc_0032CA70;  // 0032C885 jmp 0x0032CA70
    }
    Push(c, c.ebp);  // 0032C88A push ebp
    c.eax = c.esp + 0x30u;  // 0032C88B lea eax, [esp+0x30]
    Push(c, c.eax);  // 0032C88F push eax
    c.eax = c.ebx;  // 0032C890 mov eax, ebx
    CallAt(c, 0x0032C430, 0x0032C897);  // 0032C892 call 0x0032C430
    c.ecx = c.esp + 0x24u;  // 0032C897 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0032C89B push ecx
    c.eax = c.ebx;  // 0032C89C mov eax, ebx
    CallAt(c, 0x0032C200, 0x0032C8A3);  // 0032C89E call 0x0032C200
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 0032C8A3 movss xmm1, dword ptr [esp+0x34]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x28u);  // 0032C8A9 subss xmm1, [esp+0x28]
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 0032C8AF movss xmm2, dword ptr [esp+0x10]
    LoadSS(c, 4, R32(c.esp + 0xCu));  // 0032C8B5 movss xmm4, dword ptr [esp+0x0C]
    LoadSS(c, 5, R32(c.esp + 0x30u));  // 0032C8BB movss xmm5, dword ptr [esp+0x30]
    LoadSS(c, 3, R32(c.esp + 0x24u));  // 0032C8C1 movss xmm3, dword ptr [esp+0x24]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0032C8C7 movss [esp+0x14], xmm1
    c.xmm[0] = c.xmm[2];  // 0032C8CD movaps xmm0, xmm2
    c.xmm[1] = c.xmm[4];  // 0032C8D0 movaps xmm1, xmm4
    c.ebp = 0u;  // 0032C8D3 xor ebp, ebp
    ua = c.esi;
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[6].f[0];  // 0032C8D7 subss xmm0, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[7].f[0];  // 0032C8DB subss xmm1, xmm7
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[3].f[0];  // 0032C8DF subss xmm5, xmm3
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0032C8E3 movss [esp+0x18], xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0032C8E9 movss [esp+0x20], xmm1
    if (int32_t(ua) == 0) goto loc_0032CA6F;  // 0032C8EF jbe 0x0032CA6F
    LoadSS(c, 4, R32(0x83EB20u));  // 0032C8F5 movss xmm4, dword ptr [0x0083EB20]
    c.xmm[2] = c.xmm[4];  // 0032C8FD movaps xmm2, xmm4
    c.xmm[4].f[0] = c.xmm[4].f[0] / F(c.esp + 0x14u);  // 0032C900 divss xmm4, [esp+0x14]
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[5].f[0];  // 0032C906 divss xmm2, xmm5
    Push(c, c.edi);  // 0032C90A push edi
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 0032C90B movss [esp+0x20], xmm2
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 0032C911 movss [esp+0x18], xmm4
    goto loc_0032C931;  // 0032C917 jmp 0x0032C931
loc_0032C919:
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0032C919 movss xmm0, dword ptr [esp+0x1C]
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 0032C91F movss xmm2, dword ptr [esp+0x20]
    LoadSS(c, 3, R32(c.esp + 0x28u));  // 0032C925 movss xmm3, dword ptr [esp+0x28]
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 0032C92B movss xmm1, dword ptr [esp+0x24]
loc_0032C931:
    c.edx = R32(c.ebx + 0x20u);  // 0032C931 mov edx, [ebx+0x20]
    c.eax = R32(c.edx + c.ebp * 4);  // 0032C934 mov eax, [edx+ebp*4]
    LoadSS(c, 4, R32(c.eax + 0x40u));  // 0032C937 movss xmm4, dword ptr [eax+0x40]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[3].f[0];  // 0032C93C subss xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 0032C940 mulss xmm4, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 0032C944 mulss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[6].f[0];  // 0032C948 addss xmm4, xmm6
    W32(c.esp + 0x44u, c.xmm[4].u[0]);  // 0032C94C movss [esp+0x44], xmm4
    LoadSS(c, 4, R32(c.eax + 0x44u));  // 0032C952 movss xmm4, dword ptr [eax+0x44]
    c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.esp + 0x2Cu);  // 0032C957 subss xmm4, [esp+0x2C]
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.esp + 0x18u);  // 0032C95D mulss xmm4, [esp+0x18]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0032C963 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[7].f[0];  // 0032C967 addss xmm4, xmm7
    c.ecx = c.edx + c.ebp * 4;  // 0032C96B lea ecx, [edx+ebp*4]
    W32(c.esp + 0x34u, c.xmm[4].u[0]);  // 0032C96E movss [esp+0x34], xmm4
    LoadSS(c, 4, R32(c.eax + 0x54u));  // 0032C974 movss xmm4, dword ptr [eax+0x54]
    LoadSS(c, 5, R32(c.eax + 0x6Cu));  // 0032C979 movss xmm5, dword ptr [eax+0x6C]
    c.xmm[5].f[0] = c.xmm[5].f[0] - F(c.esp + 0x2Cu);  // 0032C97E subss xmm5, [esp+0x2C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[3].f[0];  // 0032C984 subss xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 0032C988 mulss xmm4, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 0032C98C mulss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[6].f[0];  // 0032C990 addss xmm4, xmm6
    W32(c.esp + 0x48u, c.xmm[4].u[0]);  // 0032C994 movss [esp+0x48], xmm4
    LoadSS(c, 4, R32(c.eax + 0x58u));  // 0032C99A movss xmm4, dword ptr [eax+0x58]
    c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.esp + 0x2Cu);  // 0032C99F subss xmm4, [esp+0x2C]
    c.xmm[4].f[0] = c.xmm[4].f[0] * F(c.esp + 0x18u);  // 0032C9A5 mulss xmm4, [esp+0x18]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0032C9AB mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[7].f[0];  // 0032C9AF addss xmm4, xmm7
    W32(c.esp + 0x38u, c.xmm[4].u[0]);  // 0032C9B3 movss [esp+0x38], xmm4
    LoadSS(c, 4, R32(c.eax + 0x68u));  // 0032C9B9 movss xmm4, dword ptr [eax+0x68]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[3].f[0];  // 0032C9BE subss xmm4, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 0032C9C2 mulss xmm4, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 0032C9C6 mulss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[6].f[0];  // 0032C9CA addss xmm4, xmm6
    W32(c.esp + 0x4Cu, c.xmm[4].u[0]);  // 0032C9CE movss [esp+0x4C], xmm4
    LoadSS(c, 4, R32(c.esp + 0x18u));  // 0032C9D4 movss xmm4, dword ptr [esp+0x18]
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];  // 0032C9DA mulss xmm5, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[1].f[0];  // 0032C9DE mulss xmm5, xmm1
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[7].f[0];  // 0032C9E2 addss xmm5, xmm7
    W32(c.esp + 0x3Cu, c.xmm[5].u[0]);  // 0032C9E6 movss [esp+0x3C], xmm5
    LoadSS(c, 5, R32(c.eax + 0x7Cu));  // 0032C9EC movss xmm5, dword ptr [eax+0x7C]
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[3].f[0];  // 0032C9F1 subss xmm5, xmm3
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[2].f[0];  // 0032C9F5 mulss xmm5, xmm2
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[0].f[0];  // 0032C9F9 mulss xmm5, xmm0
    LoadSS(c, 0, R32(c.eax + 0x80u));  // 0032C9FD movss xmm0, dword ptr [eax+0x80]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x2Cu);  // 0032CA05 subss xmm0, [esp+0x2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 0032CA0B mulss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0032CA0F mulss xmm0, xmm1
    c.ecx = c.eax;  // 0032CA13 mov ecx, eax
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];  // 0032CA15 addss xmm5, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[7].f[0];  // 0032CA19 addss xmm0, xmm7
    W32(c.esp + 0x50u, c.xmm[5].u[0]);  // 0032CA1D movss [esp+0x50], xmm5
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0032CA23 movss [esp+0x40], xmm0
    c.esi = 0u;  // 0032CA29 xor esi, esi
    c.edi = c.ecx + 0x40u;  // 0032CA2B lea edi, [ecx+0x40]
    c.edi = c.edi;  // 0032CA2E mov edi, edi
loc_0032CA30:
    c.eax = R32(c.esp + c.esi * 4 + 0x34u);  // 0032CA30 mov eax, [esp+esi*4+0x34]
    c.ecx = R32(c.esp + c.esi * 4 + 0x44u);  // 0032CA34 mov ecx, [esp+esi*4+0x44]
    Push(c, c.eax);  // 0032CA38 push eax
    Push(c, c.ecx);  // 0032CA39 push ecx
    Push(c, c.esi);  // 0032CA3A push esi
    Push(c, c.edi);  // 0032CA3B push edi
    CallAt(c, 0x0005DF30, 0x0032CA41);  // 0032CA3C call 0x0005DF30
    c.esp = c.esp + 0x10u;  // 0032CA41 add esp, 0x10
    c.esi = c.esi + 1u;  // 0032CA44 inc esi
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_0032CA30;  // 0032CA48 jl 0x0032CA30
    c.eax = R32(c.ebx + 0x28u);  // 0032CA4A mov eax, [ebx+0x28]
    LoadSS(c, 7, R32(c.esp + 0x58u));  // 0032CA4D movss xmm7, dword ptr [esp+0x58]
    LoadSS(c, 6, R32(c.esp + 0x5Cu));  // 0032CA53 movss xmm6, dword ptr [esp+0x5C]
    c.ebp = c.ebp + 1u;  // 0032CA59 inc ebp
    if (c.ebp < c.eax) goto loc_0032C919;  // 0032CA5C jb 0x0032C919
    LoadSS(c, 4, R32(c.esp + 0x10u));  // 0032CA62 movss xmm4, dword ptr [esp+0x10]
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 0032CA68 movss xmm2, dword ptr [esp+0x14]
    c.edi = Pop(c);  // 0032CA6E pop edi
loc_0032CA6F:
    c.ebp = Pop(c);  // 0032CA6F pop ebp
loc_0032CA70:
    LoadSS(c, 0, R32(0x83EB24u));  // 0032CA70 movss xmm0, dword ptr [0x0083EB24]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[6].f[0];  // 0032CA78 subss xmm2, xmm6
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0032CA7C mulss xmm2, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[7].f[0];  // 0032CA80 subss xmm4, xmm7
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 0032CA84 mulss xmm4, xmm0
    c.xmm[0] = X86Xmm{};  // 0032CA88 xorps xmm0, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[6].f[0];  // 0032CA8B addss xmm2, xmm6
    c.ebx = c.ebx + 0x14u;  // 0032CA8F add ebx, 0x14
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 0032CA92 movss [esp+0x20], xmm2
    c.edx = R32(c.esp + 0x20u);  // 0032CA98 mov edx, [esp+0x20]
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[7].f[0];  // 0032CA9C addss xmm4, xmm7
    W32(c.ebx, c.edx);  // 0032CAA0 mov [ebx], edx
    W32(c.esp + 0x24u, c.xmm[4].u[0]);  // 0032CAA2 movss [esp+0x24], xmm4
    c.eax = R32(c.esp + 0x24u);  // 0032CAA8 mov eax, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0032CAAC movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 0032CAB2 mov ecx, [esp+0x28]
    W32(c.ebx + 0x4u, c.eax);  // 0032CAB6 mov [ebx+0x04], eax
    c.esi = Pop(c);  // 0032CAB9 pop esi
    W32(c.ebx + 0x8u, c.ecx);  // 0032CABA mov [ebx+0x08], ecx
    c.ebx = Pop(c);  // 0032CABD pop ebx
    c.esp = c.esp + 0x44u;  // 0032CABE add esp, 0x44
    return Ret(c, 0x8);  // 0032CAC1 ret 0x08
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(00320CE0) { UITextLine_Draw(ctx); }
DECOMP_FUNC(0032B0D0) { UIText_WrapLines(ctx); }
DECOMP_FUNC(0032C770) { UIPicture_SetQuadCorners(ctx); }

// ---- from game_ui_small.cpp ----
// Small game script builtins (entities, actors, hud elements) and UI text and hud component functions (a1).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;
// ucomiss a, b then lahf: ah from the compare's flags (zf 0x40, pf 4, cf 1; bit 1 is always set, sf and af clear)
inline void UcomissLahf(X86Context& c, float a, float b) {
    const bool un = a != a || b != b;
    SetHigh8(c.eax, ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u));
}

// UIText_GetLineHeight_game_ui_small: a text element's height in its font (the font table 0x95f8d4 by its kind +0x18, none for kinds 7 and 8) at its scale (+0x38, +0x3c), measured by 0x65f00 on its string (+0x1c, from the 7th character), as a float on the x87 stack (2^32 added for a negative count)
void UIText_GetLineHeight_game_ui_small(X86Context& c) {
    c.eax = R32(c.ecx + 0x1Cu);  // 00321090 mov eax, [ecx+0x1C]
    c.esp = c.esp - 0x8u;  // 00321093 sub esp, 0x08
    if (c.eax != 0) {  // 00321098 jz 0x0032109F
        c.edx = c.eax + 0x6u;  // 0032109A lea edx, [eax+0x06]
        goto loc_003210A1;  // 0032109D jmp 0x003210A1
    }
    c.edx = 0u;  // 0032109F xor edx, edx
loc_003210A1:
    c.eax = R32(c.ecx + 0x18u);  // 003210A1 mov eax, [ecx+0x18]
    if (c.eax == 0x7u) goto loc_003210B7;  // 003210A7 jz 0x003210B7
    if (c.eax == 0x8u) goto loc_003210B7;  // 003210AC jz 0x003210B7
    c.eax = R32(c.eax * 4 + 0x95F8D4u);  // 003210AE mov eax, [eax*4+0x95F8D4]
    goto loc_003210B9;  // 003210B5 jmp 0x003210B9
loc_003210B7:
    c.eax = 0u;  // 003210B7 xor eax, eax
loc_003210B9:
    Push(c, c.esi);  // 003210B9 push esi
    c.esi = R32(c.ecx + 0x3Cu);  // 003210BA mov esi, [ecx+0x3C]
    c.ecx = R32(c.ecx + 0x38u);  // 003210BD mov ecx, [ecx+0x38]
    Push(c, c.esi);  // 003210C0 push esi
    Push(c, c.ecx);  // 003210C1 push ecx
    c.ecx = c.esp + 0x10u;  // 003210C2 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 003210C6 push ecx
    c.ecx = c.esp + 0x10u;  // 003210C7 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 003210CB push ecx
    Push(c, c.edx);  // 003210CC push edx
    Push(c, c.eax);  // 003210CD push eax
    CallAt(c, 0x00065F00, 0x003210D3);  // 003210CE call 0x00065F00
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 003210D3 fild [esp+0x1C]
    c.edx = R32(c.esp + 0x1Cu);  // 003210D7 mov edx, [esp+0x1C]
    c.esp = c.esp + 0x18u;  // 003210DB add esp, 0x18
    if (int32_t(c.edx) < 0) {  // 003210E0 jnl 0x003210E8
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 003210E2 fadd [0x0083EB2C]
    }
    c.esi = Pop(c);  // 003210E8 pop esi
    c.esp = c.esp + 0x8u;  // 003210E9 add esp, 0x08
    return Ret(c);  // 003210EC ret
}

// UIText_GetWidth: the width of the text in edx in the font of kind eax (the font table 0x95f8d4; none for kind 7) at the scale given, measured by 0x65f00, on the x87 stack (2^32 added for a negative count); the constant at 0x83eafc for no text or kind 8
void UIText_GetWidth(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 0030F950 sub esp, 0x08
    if (c.edx == 0) goto loc_0030F99C;  // 0030F955 jz 0x0030F99C
    if (c.eax == 0x8u) goto loc_0030F99C;  // 0030F95A jz 0x0030F99C
    if (c.eax != 0x7u) {  // 0030F95F jz 0x0030F96A
        c.eax = R32(c.eax * 4 + 0x95F8D4u);  // 0030F961 mov eax, [eax*4+0x95F8D4]
        goto loc_0030F96C;  // 0030F968 jmp 0x0030F96C
    }
    c.eax = 0u;  // 0030F96A xor eax, eax
loc_0030F96C:
    c.ecx = R32(c.esp + 0xCu);  // 0030F96C mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0030F970 push ecx
    Push(c, c.ecx);  // 0030F971 push ecx
    c.ecx = c.esp + 0xCu;  // 0030F972 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0030F976 push ecx
    c.ecx = c.esp + 0xCu;  // 0030F977 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0030F97B push ecx
    Push(c, c.edx);  // 0030F97C push edx
    Push(c, c.eax);  // 0030F97D push eax
    CallAt(c, 0x00065F00, 0x0030F983);  // 0030F97E call 0x00065F00
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0030F983 fild [esp+0x18]
    c.edx = R32(c.esp + 0x18u);  // 0030F987 mov edx, [esp+0x18]
    c.esp = c.esp + 0x18u;  // 0030F98B add esp, 0x18
    if (int32_t(c.edx) >= 0) goto loc_0030F9A2;  // 0030F990 jnl 0x0030F9A2
    { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0030F992 fadd [0x0083EB2C]
    c.esp = c.esp + 0x8u;  // 0030F998 add esp, 0x08
    return Ret(c);  // 0030F99B ret
loc_0030F99C:
    x87_push(c, double(F(0x83EAFCu)));  // 0030F99C fld [0x0083EAFC]
loc_0030F9A2:
    c.esp = c.esp + 0x8u;  // 0030F9A2 add esp, 0x08
    return Ret(c);  // 0030F9A5 ret
}

// UIText_LayoutLines: a text element's lines laid out: the font's line height (0x65f00, 0x82d6e4), then each line (+0x80 array, +0x78 count) placed from the element's position by its alignment and the line widths (its own +0xd8 and +0xc8 methods)
void UIText_LayoutLines(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esi + 0x18u);  // 003202E0 mov eax, [esi+0x18]
    c.esp = c.esp - 0x20u;  // 003202E3 sub esp, 0x20
    if (c.eax == 0x7u) goto loc_003202F9;  // 003202E9 jz 0x003202F9
    if (c.eax == 0x8u) goto loc_003202F9;  // 003202EE jz 0x003202F9
    c.eax = R32(c.eax * 4 + 0x95F8D4u);  // 003202F0 mov eax, [eax*4+0x95F8D4]
    goto loc_003202FB;  // 003202F7 jmp 0x003202FB
loc_003202F9:
    c.eax = 0u;  // 003202F9 xor eax, eax
loc_003202FB:
    c.ecx = R32(c.esi + 0x3Cu);  // 003202FB mov ecx, [esi+0x3C]
    c.edx = R32(c.esi + 0x38u);  // 003202FE mov edx, [esi+0x38]
    Push(c, c.ebx);  // 00320301 push ebx
    Push(c, c.ebp);  // 00320302 push ebp
    Push(c, c.edi);  // 00320303 push edi
    Push(c, c.ecx);  // 00320304 push ecx
    Push(c, c.edx);  // 00320305 push edx
    c.ecx = c.esp + 0x20u;  // 00320306 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0032030A push ecx
    c.edx = c.esp + 0x28u;  // 0032030B lea edx, [esp+0x28]
    Push(c, c.edx);  // 0032030F push edx
    Push(c, 0x82D6E4u);  // 00320310 push 0x82D6E4
    Push(c, c.eax);  // 00320315 push eax
    CallAt(c, 0x00065F00, 0x0032031B);  // 00320316 call 0x00065F00
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0032031B fild [esp+0x30]
    c.eax = R32(c.esp + 0x30u);  // 0032031F mov eax, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 00320323 add esp, 0x18
    if (int32_t(c.eax) < 0) {  // 00320328 jnl 0x00320330
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0032032A fadd [0x0083EB2C]
    }
    c.eax = R32(c.esi + 0x78u);  // 00320330 mov eax, [esi+0x78]
    FstpF(c, c.esp + 0x14u);  // 00320333 fstp [esp+0x14]
    c.edi = 0u;  // 00320337 xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_0032046F;  // 0032033B jle 0x0032046F
    c.xmm[0] = X86Xmm{};  // 00320341 xorps xmm0, xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00320344 movss [esp+0x28], xmm0
    c.ebp = R32(c.esp + 0x28u);  // 0032034A mov ebp, [esp+0x28]
    c.ebx = 0u;  // 0032034E xor ebx, ebx
loc_00320350:
    c.ecx = R32(c.esi + 0x80u);  // 00320350 mov ecx, [esi+0x80]
    LoadSS(c, 0, R32(c.ebx + c.ecx * 1 + 0x10u));  // 00320356 movss xmm0, dword ptr [ebx+ecx*1+0x10]
    c.edx = R32(c.esi);  // 0032035C mov edx, [esi]
    Push(c, 0x10u);  // 0032035E push 0x10
    c.ecx = c.esi;  // 00320360 mov ecx, esi
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00320362 movss [esp+0x14], xmm0
    CallAt(c, R32(c.edx + 0xD8u), 0x0032036E);  // 00320368 call [edx+0xD8]
    if ((c.eax & 0xFF) != 0) {  // 00320370 jz 0x00320379
        LoadSS(c, 0, R32(c.esi + 0x2Cu));  // 00320372 movss xmm0, dword ptr [esi+0x2C]
        goto loc_003203A8;  // 00320377 jmp 0x003203A8
    }
    c.eax = R32(c.esi);  // 00320379 mov eax, [esi]
    Push(c, 0x20u);  // 0032037B push 0x20
    c.ecx = c.esi;  // 0032037D mov ecx, esi
    CallAt(c, R32(c.eax + 0xD8u), 0x00320385);  // 0032037F call [eax+0xD8]
    ua = (c.eax & 0xFF);
    LoadSS(c, 0, R32(c.esi + 0x2Cu));  // 00320387 movss xmm0, dword ptr [esi+0x2C]
    if (ua != 0) {  // 0032038C jz 0x00320396
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x10u);  // 0032038E subss xmm0, [esp+0x10]
        goto loc_003203A8;  // 00320394 jmp 0x003203A8
    }
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00320396 movss xmm1, dword ptr [esp+0x10]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB24u);  // 0032039C mulss xmm1, [0x0083EB24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 003203A4 subss xmm0, xmm1
loc_003203A8:
    c.edx = R32(c.esi);  // 003203A8 mov edx, [esi]
    Push(c, 0x40u);  // 003203AA push 0x40
    c.ecx = c.esi;  // 003203AC mov ecx, esi
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 003203AE movss [esp+0x10], xmm0
    CallAt(c, R32(c.edx + 0xD8u), 0x003203BA);  // 003203B4 call [edx+0xD8]
    if ((c.eax & 0xFF) != 0) {  // 003203BC jz 0x003203CE
        c.xmm[0].f[0] = float(int32_t(c.edi));  // 003203BE cvtsi2ss xmm0, edi
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x6Cu);  // 003203C2 mulss xmm0, [esi+0x6C]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x30u);  // 003203C7 addss xmm0, [esi+0x30]
        goto loc_00320434;  // 003203CC jmp 0x00320434
    }
    c.eax = R32(c.esi);  // 003203CE mov eax, [esi]
    Push(c, 0x80u);  // 003203D0 push 0x80
    c.ecx = c.esi;  // 003203D5 mov ecx, esi
    CallAt(c, R32(c.eax + 0xD8u), 0x003203DD);  // 003203D7 call [eax+0xD8]
    if ((c.eax & 0xFF) != 0) {  // 003203DF jz 0x003203FF
        c.edx = R32(c.esi + 0x78u);  // 003203E1 mov edx, [esi+0x78]
        c.ecx = c.edi;  // 003203E4 mov ecx, edi
        c.ecx = c.ecx - c.edx;  // 003203E6 sub ecx, edx
        c.ecx = c.ecx + 1u;  // 003203E8 inc ecx
        c.xmm[0].f[0] = float(int32_t(c.ecx));  // 003203E9 cvtsi2ss xmm0, ecx
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x6Cu);  // 003203ED mulss xmm0, [esi+0x6C]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x30u);  // 003203F2 addss xmm0, [esi+0x30]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 003203F7 subss xmm0, [esp+0x14]
        goto loc_00320434;  // 003203FD jmp 0x00320434
    }
    LoadSS(c, 1, R32(0x83EB24u));  // 003203FF movss xmm1, dword ptr [0x0083EB24]
    c.xmm[2].f[0] = float(int32_t(R32(c.esi + 0x78u)));  // 00320407 cvtsi2ss xmm2, [esi+0x78]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0032040C mulss xmm2, xmm1
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 00320410 cvtsi2ss xmm0, edi
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00320414 addss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00320418 subss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x6Cu);  // 0032041C mulss xmm0, [esi+0x6C]
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 00320421 movss xmm2, dword ptr [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x30u);  // 00320427 addss xmm0, [esi+0x30]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0032042C mulss xmm2, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00320430 subss xmm0, xmm2
loc_00320434:
    c.edx = R32(c.esi + 0x80u);  // 00320434 mov edx, [esi+0x80]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 0032043A movss xmm1, dword ptr [esp+0x0C]
    c.eax = c.ebx + c.edx * 1 + 0x4u;  // 00320440 lea eax, [ebx+edx*1+0x04]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 00320444 movss [esp+0x20], xmm1
    c.ecx = R32(c.esp + 0x20u);  // 0032044A mov ecx, [esp+0x20]
    W32(c.eax, c.ecx);  // 0032044E mov [eax], ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00320450 movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 00320456 mov edx, [esp+0x24]
    W32(c.eax + 0x4u, c.edx);  // 0032045A mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ebp);  // 0032045D mov [eax+0x08], ebp
    c.eax = R32(c.esi + 0x78u);  // 00320460 mov eax, [esi+0x78]
    c.edi = c.edi + 1u;  // 00320463 inc edi
    c.ebx = c.ebx + 0x20u;  // 00320464 add ebx, 0x20
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_00320350;  // 00320469 jl 0x00320350
loc_0032046F:
    c.eax = R32(c.esi + 0x18u);  // 0032046F mov eax, [esi+0x18]
    if (c.eax == 0x7u) goto loc_00320485;  // 00320475 jz 0x00320485
    if (c.eax == 0x8u) goto loc_00320485;  // 0032047A jz 0x00320485
    c.ecx = R32(c.eax * 4 + 0x95F8D4u);  // 0032047C mov ecx, [eax*4+0x95F8D4]
    goto loc_00320487;  // 00320483 jmp 0x00320487
loc_00320485:
    c.ecx = 0u;  // 00320485 xor ecx, ecx
loc_00320487:
    c.ebp = R32(c.ecx + 0x38u);  // 00320487 mov ebp, [ecx+0x38]
    c.ebx = R32(c.ecx + 0x28u);  // 0032048A mov ebx, [ecx+0x28]
    c.ecx = R32(0x95F8DCu);  // 0032048D mov ecx, [0x0095F8DC]
    c.edi = R32(c.ecx + 0x38u);  // 00320493 mov edi, [ecx+0x38]
    LoadSS(c, 1, R32(0x83EB24u));  // 00320496 movss xmm1, dword ptr [0x0083EB24]
    c.edx = R32(c.ecx + 0x28u);  // 0032049E mov edx, [ecx+0x28]
    c.eax = 0x41u;  // 003204A1 mov eax, 0x41
    c.eax = c.eax - c.ebp;  // 003204A6 sub eax, ebp
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x1Cu));  // 003204A8 imul eax, eax, 0x1C
    c.xmm[2].f[0] = float(int32_t(R32(c.eax + c.ebx * 1 + 0x14u)));  // 003204AB cvtsi2ss xmm2, [eax+ebx*1+0x14]
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + c.ebx * 1 + 0xCu)));  // 003204B1 cvtsi2ss xmm0, [eax+ebx*1+0x0C]
    c.eax = c.eax + c.ebx;  // 003204B7 add eax, ebx
    c.eax = 0x21u;  // 003204B9 mov eax, 0x21
    c.eax = c.eax - c.edi;  // 003204BE sub eax, edi
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x1Cu));  // 003204C0 imul eax, eax, 0x1C
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 003204C3 mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 003204C7 addss xmm0, xmm2
    c.xmm[2].f[0] = float(int32_t(R32(c.eax + c.edx * 1 + 0xCu)));  // 003204CB cvtsi2ss xmm2, [eax+edx*1+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x3Cu);  // 003204D1 mulss xmm0, [esi+0x3C]
    c.eax = c.eax + c.edx;  // 003204D6 add eax, edx
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 003204D8 mulss xmm2, xmm1
    c.xmm[1].f[0] = float(int32_t(R32(c.eax + 0x14u)));  // 003204DC cvtsi2ss xmm1, [eax+0x14]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];  // 003204E1 addss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esi + 0x64u);  // 003204E5 mulss xmm2, [esi+0x64]
    c.edi = Pop(c);  // 003204EA pop edi
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 003204EB subss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(0x83EB20u);  // 003204EF addss xmm2, [0x0083EB20]
    c.ebp = Pop(c);  // 003204F7 pop ebp
    W32(c.esi + 0x70u, c.xmm[2].u[0]);  // 003204F8 movss [esi+0x70], xmm2
    c.ebx = Pop(c);  // 003204FD pop ebx
    c.esp = c.esp + 0x20u;  // 003204FE add esp, 0x20
    return Ret(c);  // 00320501 ret
}

// UIText_SetWrappedTextString: a text element's string set from the script string given (its +0x134 method, kept with 0x11dd20) and wrapped (0x32b0d0) to the element's width; the scale (+0x38, +0x3c) taken as it is and the line count updated
void UIText_SetWrappedTextString(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0032B760 mov eax, [esp+0x04]
    ua = c.eax;
    Push(c, c.esi);  // 0032B766 push esi
    c.esi = c.ecx;  // 0032B767 mov esi, ecx
    if (ua != 0) {  // 0032B769 jz 0x0032B770
        c.eax = c.eax + 0x6u;  // 0032B76B add eax, 0x06
        goto loc_0032B772;  // 0032B76E jmp 0x0032B772
    }
    c.eax = 0u;  // 0032B770 xor eax, eax
loc_0032B772:
    c.edx = R32(c.esi);  // 0032B772 mov edx, [esi]
    Push(c, c.eax);  // 0032B774 push eax
    c.ecx = c.esi;  // 0032B775 mov ecx, esi
    CallAt(c, R32(c.edx + 0x134u), 0x0032B77D);  // 0032B777 call [edx+0x134]
    Push(c, c.eax);  // 0032B77D push eax
    c.ecx = c.esp + 0xCu;  // 0032B77E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011DD20, 0x0032B787);  // 0032B782 call 0x0011DD20
    c.ecx = R32(c.esp + 0xCu);  // 0032B787 mov ecx, [esp+0x0C]
    LoadSS(c, 0, R32(c.esi + 0x38u));  // 0032B78B movss xmm0, dword ptr [esi+0x38]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0032B790 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x3Cu));  // 0032B796 movss xmm0, dword ptr [esi+0x3C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0032B79B movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0032B7A1 movss xmm0, dword ptr [esp+0x10]
    UcomissLahf(c, c.xmm[0].f[0], F(0x83EB34u));  // 0032B7A7 ucomiss xmm0, [0x0083EB34] / 0032B7AE lahf
    W32(c.esi + 0x74u, c.ecx);  // 0032B7B2 mov [esi+0x74], ecx
    if (((c.eax >> 8) & 0x44u) == 0x40u) goto loc_0032B7C3;  // 0032B7AF test ah, 0x44 / 0032B7B5 jnp 0x0032B7C3
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0032B7B7 movss [esp+0x0C], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0032B7BD movss [esp+0x0C], xmm0
loc_0032B7C3:
    c.eax = R32(c.esp + 0x8u);  // 0032B7C3 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0032B7C9 jz 0x0032B7D8
        c.edx = uint32_t(R16(c.eax + 0x2u));  // 0032B7CB movzx edx, word ptr [eax+0x02]
        W32(c.esp + 0xCu, c.edx);  // 0032B7CF mov [esp+0x0C], edx
        c.eax = c.eax + 0x6u;  // 0032B7D3 add eax, 0x06
        goto loc_0032B7E2;  // 0032B7D6 jmp 0x0032B7E2
    }
    W32(c.esp + 0xCu, 0x0u);  // 0032B7D8 mov dword ptr [esp+0x0C], 0x00
    c.eax = 0u;  // 0032B7E0 xor eax, eax
loc_0032B7E2:
    Push(c, 0x1u);  // 0032B7E2 push 0x01
    Push(c, c.ecx);  // 0032B7E4 push ecx
    Push(c, c.eax);  // 0032B7E5 push eax
    Push(c, c.esi);  // 0032B7E6 push esi
    CallAt(c, 0x0032B0D0, 0x0032B7EC);  // 0032B7E7 call 0x0032B0D0
    c.ecx = R32(c.esi + 0x7Cu);  // 0032B7EC mov ecx, [esi+0x7C]
    c.edx = c.eax - 0x1u;  // 0032B7EF lea edx, [eax-0x01]
    if (int32_t(c.edx) < int32_t(c.ecx)) {  // 0032B7F4 jnl 0x0032B7FB
        W32(c.esi + 0x78u, c.eax);  // 0032B7F6 mov [esi+0x78], eax
        goto loc_0032B7FE;  // 0032B7F9 jmp 0x0032B7FE
    }
    W32(c.esi + 0x78u, c.ecx);  // 0032B7FB mov [esi+0x78], ecx
loc_0032B7FE:
    c.eax = R32(c.esi + 0x80u);  // 0032B7FE mov eax, [esi+0x80]
    c.eax = c.eax + 0x14u;  // 0032B804 add eax, 0x14
    c.eax = R32(c.eax);  // 0032B807 mov eax, [eax]
    if (c.eax != 0) {  // 0032B80B jz 0x0032B812
        c.eax = c.eax + 0x6u;  // 0032B80D add eax, 0x06
        goto loc_0032B814;  // 0032B810 jmp 0x0032B814
    }
    c.eax = 0u;  // 0032B812 xor eax, eax
loc_0032B814:
    Push(c, c.eax);  // 0032B814 push eax
    c.ecx = c.esi + 0x1Cu;  // 0032B815 lea ecx, [esi+0x1C]
    CallAt(c, 0x0011DD20, 0x0032B81D);  // 0032B818 call 0x0011DD20
    CallAt(c, 0x003202E0, 0x0032B822);  // 0032B81D call 0x003202E0
    c.ecx = c.esp + 0x8u;  // 0032B822 lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x0032B82B);  // 0032B826 call 0x0011D640
    c.esi = Pop(c);  // 0032B82B pop esi
    return Ret(c, 0xC);  // 0032B82C ret 0x0C
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(0030F950) { UIText_GetWidth(ctx); }
DECOMP_FUNC(003202E0) { UIText_LayoutLines(ctx); }
DECOMP_FUNC(00321090) { UIText_GetLineHeight_game_ui_small(ctx); }
DECOMP_FUNC(0032B760) { UIText_SetWrappedTextString(ctx); }

// ---- from mixed_small6.cpp ----
// Small free functions of the engine (ngl matrices and lights, particle actions, bounds), game script builtins, hud
// components and the CRT qsort (a1).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// UIPanel_BuildTransform: a panel node's transform (four rows) from its position, size and the zero vector at 0x922eb8, each row through 0x316480
void UIPanel_BuildTransform(X86Context& c) {
    Push(c, c.ebp);  // 00321430 push ebp
    c.ebp = c.esp;  // 00321431 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00321433 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 00321436 sub esp, 0x28
    LoadSS(c, 0, R32(0x922EB8u));  // 00321439 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebx);  // 00321441 push ebx
    c.ebx = R32(c.ebp + 0xCu);  // 00321442 mov ebx, [ebp+0x0C]
    Push(c, c.edi);  // 00321445 push edi
    c.ecx = c.esi;  // 00321446 mov ecx, esi
    c.eax = c.ebx;  // 00321448 mov eax, ebx
    c.edi = c.esp + 0x14u;  // 0032144A lea edi, [esp+0x14]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0032144E movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00321454 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0032145A movss [esp+0x1C], xmm0
    CallAt(c, 0x00316480, 0x00321465);  // 00321460 call 0x00316480
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 00321465 movss xmm1, dword ptr [esp+0x1C]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0032146B movss xmm0, dword ptr [esp+0x14]
    c.eax = R32(c.ebp + 0x8u);  // 00321471 mov eax, [ebp+0x08]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00321474 movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0032147A movss xmm1, dword ptr [esp+0x18]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00321480 movss [esp+0x2C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00321486 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0032148C movss [esp+0x24], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00321492 movaps xmm0, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00321497 movups [eax], xmm0
    c.ecx = c.esi;  // 0032149A mov ecx, esi
    c.eax = c.ebx;  // 0032149C mov eax, ebx
    CallAt(c, 0x00316480, 0x003214A3);  // 0032149E call 0x00316480
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 003214A3 movss xmm1, dword ptr [esp+0x1C]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 003214A9 movss xmm0, dword ptr [esp+0x14]
    c.ecx = R32(c.ebp + 0x8u);  // 003214AF mov ecx, [ebp+0x08]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 003214B2 movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 003214B8 movss xmm1, dword ptr [esp+0x18]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 003214BE movss [esp+0x2C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 003214C4 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 003214CA movss [esp+0x24], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 003214D0 movaps xmm0, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 003214D5 movaps [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 003214DA mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x24u);  // 003214DE mov eax, [esp+0x24]
    c.ecx = c.ecx + 0x10u;  // 003214E2 add ecx, 0x10
    W32(c.ecx, c.edx);  // 003214E5 mov [ecx], edx
    c.edx = R32(c.esp + 0x28u);  // 003214E7 mov edx, [esp+0x28]
    W32(c.ecx + 0x4u, c.eax);  // 003214EB mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x2Cu);  // 003214EE mov eax, [esp+0x2C]
    W32(c.ecx + 0x8u, c.edx);  // 003214F2 mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 003214F5 mov [ecx+0x0C], eax
    c.ecx = c.esi;  // 003214F8 mov ecx, esi
    c.eax = c.ebx;  // 003214FA mov eax, ebx
    CallAt(c, 0x00316480, 0x00321501);  // 003214FC call 0x00316480
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 00321501 movss xmm1, dword ptr [esp+0x1C]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00321507 movss xmm0, dword ptr [esp+0x14]
    c.ecx = R32(c.ebp + 0x8u);  // 0032150D mov ecx, [ebp+0x08]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00321510 movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00321516 movss xmm1, dword ptr [esp+0x18]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0032151C movss [esp+0x2C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00321522 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00321528 movss [esp+0x24], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0032152E movaps xmm0, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00321533 movaps [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 00321538 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x24u);  // 0032153C mov eax, [esp+0x24]
    c.ecx = c.ecx + 0x20u;  // 00321540 add ecx, 0x20
    W32(c.ecx, c.edx);  // 00321543 mov [ecx], edx
    c.edx = R32(c.esp + 0x28u);  // 00321545 mov edx, [esp+0x28]
    W32(c.ecx + 0x4u, c.eax);  // 00321549 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x2Cu);  // 0032154C mov eax, [esp+0x2C]
    W32(c.ecx + 0x8u, c.edx);  // 00321550 mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 00321553 mov [ecx+0x0C], eax
    c.ecx = c.esi;  // 00321556 mov ecx, esi
    c.eax = c.ebx;  // 00321558 mov eax, ebx
    CallAt(c, 0x00316480, 0x0032155F);  // 0032155A call 0x00316480
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0032155F movss xmm1, dword ptr [esp+0x1C]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00321565 movss xmm0, dword ptr [esp+0x14]
    c.ecx = R32(c.ebp + 0x8u);  // 0032156B mov ecx, [ebp+0x08]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0032156E movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00321574 movss xmm1, dword ptr [esp+0x18]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0032157A movss [esp+0x2C], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00321580 movss [esp+0x24], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00321586 movss [esp+0x20], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0032158C movaps xmm0, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00321591 movaps [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 00321596 mov edx, [esp+0x20]
    c.ecx = c.ecx + 0x30u;  // 0032159A add ecx, 0x30
    W32(c.ecx, c.edx);  // 0032159D mov [ecx], edx
    c.eax = R32(c.esp + 0x24u);  // 0032159F mov eax, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 003215A3 mov edx, [esp+0x28]
    W32(c.ecx + 0x4u, c.eax);  // 003215A7 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x2Cu);  // 003215AA mov eax, [esp+0x2C]
    W32(c.ecx + 0x8u, c.edx);  // 003215AE mov [ecx+0x08], edx
    c.edi = Pop(c);  // 003215B1 pop edi
    W32(c.ecx + 0xCu, c.eax);  // 003215B2 mov [ecx+0x0C], eax
    c.ebx = Pop(c);  // 003215B5 pop ebx
    c.esp = c.ebp;  // 003215B6 mov esp, ebp
    c.ebp = Pop(c);  // 003215B8 pop ebp
    return Ret(c);  // 003215B9 ret
}

// UIText_MeasureWord: a word's width (word in eax; kind, scale and button scale on the stack; result in xmm0) with its button tokens: its text (0x11eb50, 0x11d700, 0x11e290) measured in the kind's font (0x95f8d4, 0x65f00) and each '~' token (0x315620) as glyphs in the button font (0x95f8dc) at the button scale, x87 (2^32 added for a negative count)
void UIText_MeasureWord(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00320B00 mov cl, byte ptr [eax]
    c.xmm[0] = X86Xmm{};  // 00320B02 xorps xmm0, xmm0
    c.esp = c.esp - 0x24u;  // 00320B05 sub esp, 0x24
    if ((c.ecx & 0xFF) == 0) goto loc_00320CD3;  // 00320B0A jz 0x00320CD3
    Push(c, c.ebx);  // 00320B10 push ebx
    Push(c, c.ebp);  // 00320B11 push ebp
    Push(c, c.esi);  // 00320B12 push esi
    Push(c, c.edi);  // 00320B13 push edi
    Push(c, c.eax);  // 00320B14 push eax
    c.ecx = c.esp + 0x18u;  // 00320B15 lea ecx, [esp+0x18]
    c.esi = 0u;  // 00320B19 xor esi, esi
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00320B1B movss [esp+0x14], xmm0
    CallAt(c, 0x0011EB50, 0x00320B26);  // 00320B21 call 0x0011EB50
loc_00320B26:
    Push(c, 0x7Eu);  // 00320B26 push 0x7E
    Push(c, c.esi);  // 00320B28 push esi
    c.ecx = c.esp + 0x1Cu;  // 00320B29 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D700, 0x00320B32);  // 00320B2D call 0x0011D700
    c.ebx = c.eax;  // 00320B32 mov ebx, eax
    if (c.ebx == 0xFFFFFFFFu) goto loc_00320C45;  // 00320B37 jz 0x00320C45
    c.eax = c.eax - c.esi;  // 00320B3D sub eax, esi
    Push(c, c.eax);  // 00320B3F push eax
    Push(c, c.esi);  // 00320B40 push esi
    c.ecx = c.esp + 0x28u;  // 00320B41 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00320B45 push ecx
    c.ecx = c.esp + 0x20u;  // 00320B46 lea ecx, [esp+0x20]
    CallAt(c, 0x0011E290, 0x00320B4F);  // 00320B4A call 0x0011E290
    c.eax = R32(c.eax);  // 00320B4F mov eax, [eax]
    if (c.eax == 0) goto loc_00320BAB;  // 00320B53 jz 0x00320BAB
    c.eax = c.eax + 0x6u;  // 00320B55 add eax, 0x06
    if (c.eax == 0) goto loc_00320BAB;  // 00320B58 jz 0x00320BAB
    c.ecx = R32(c.esp + 0x38u);  // 00320B5A mov ecx, [esp+0x38]
    if (c.ecx == 0x8u) goto loc_00320BAB;  // 00320B61 jz 0x00320BAB
    if (c.ecx != 0x7u) {  // 00320B66 jz 0x00320B71
        c.ecx = R32(c.ecx * 4 + 0x95F8D4u);  // 00320B68 mov ecx, [ecx*4+0x95F8D4]
        goto loc_00320B73;  // 00320B6F jmp 0x00320B73
    }
    c.ecx = 0u;  // 00320B71 xor ecx, ecx
loc_00320B73:
    c.edx = R32(c.esp + 0x3Cu);  // 00320B73 mov edx, [esp+0x3C]
    Push(c, c.edx);  // 00320B77 push edx
    Push(c, c.edx);  // 00320B78 push edx
    c.edx = c.esp + 0x34u;  // 00320B79 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00320B7D push edx
    c.edx = c.esp + 0x24u;  // 00320B7E lea edx, [esp+0x24]
    Push(c, c.edx);  // 00320B82 push edx
    Push(c, c.eax);  // 00320B83 push eax
    Push(c, c.ecx);  // 00320B84 push ecx
    CallAt(c, 0x00065F00, 0x00320B8A);  // 00320B85 call 0x00065F00
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00320B8A fild [esp+0x30]
    c.eax = R32(c.esp + 0x30u);  // 00320B8E mov eax, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 00320B92 add esp, 0x18
    if (int32_t(c.eax) < 0) {  // 00320B97 jnl 0x00320B9F
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00320B99 fadd [0x0083EB2C]
    }
    FstpF(c, c.esp + 0x1Cu);  // 00320B9F fstp [esp+0x1C]
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00320BA3 movss xmm0, dword ptr [esp+0x1C]
    goto loc_00320BAE;  // 00320BA9 jmp 0x00320BAE
loc_00320BAB:
    c.xmm[0] = X86Xmm{};  // 00320BAB xorps xmm0, xmm0
loc_00320BAE:
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x10u);  // 00320BAE addss xmm0, [esp+0x10]
    c.ecx = c.esp + 0x20u;  // 00320BB4 lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00320BB8 movss [esp+0x10], xmm0
    CallAt(c, 0x0011D640, 0x00320BC3);  // 00320BBE call 0x0011D640
    c.ebp = R32(c.esp + 0x14u);  // 00320BC3 mov ebp, [esp+0x14]
    if (c.ebp != 0) {  // 00320BC9 jz 0x00320BD0
        c.eax = c.ebp + 0x6u;  // 00320BCB lea eax, [ebp+0x06]
        goto loc_00320BD2;  // 00320BCE jmp 0x00320BD2
    }
    c.eax = 0u;  // 00320BD0 xor eax, eax
loc_00320BD2:
    c.edi = c.eax + c.ebx * 1;  // 00320BD2 lea edi, [eax+ebx*1]
    c.esi = c.esp + 0x24u;  // 00320BD5 lea esi, [esp+0x24]
    CallAt(c, 0x00315620, 0x00320BDE);  // 00320BD9 call 0x00315620
    c.esi = c.eax;  // 00320BDE mov esi, eax
    c.eax = R32(c.esp + 0x24u);  // 00320BE0 mov eax, [esp+0x24]
    c.esi = c.esi + c.ebx;  // 00320BE4 add esi, ebx
    if (c.eax != 0) {  // 00320BE8 jz 0x00320C2C
        c.edx = R32(c.esp + 0x40u);  // 00320BEA mov edx, [esp+0x40]
        c.ecx = R32(0x95F8DCu);  // 00320BEE mov ecx, [0x0095F8DC]
        Push(c, c.edx);  // 00320BF4 push edx
        Push(c, c.edx);  // 00320BF5 push edx
        c.edx = c.esp + 0x38u;  // 00320BF6 lea edx, [esp+0x38]
        Push(c, c.edx);  // 00320BFA push edx
        c.edx = c.esp + 0x34u;  // 00320BFB lea edx, [esp+0x34]
        Push(c, c.edx);  // 00320BFF push edx
        Push(c, c.eax);  // 00320C00 push eax
        Push(c, c.ecx);  // 00320C01 push ecx
        CallAt(c, 0x00065F00, 0x00320C07);  // 00320C02 call 0x00065F00
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00320C07 fild [esp+0x40]
        c.eax = R32(c.esp + 0x40u);  // 00320C0B mov eax, [esp+0x40]
        c.esp = c.esp + 0x18u;  // 00320C0F add esp, 0x18
        if (int32_t(c.eax) < 0) {  // 00320C14 jnl 0x00320C1C
            { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00320C16 fadd [0x0083EB2C]
        }
        c.ebp = R32(c.esp + 0x14u);  // 00320C1C mov ebp, [esp+0x14]
        FstpF(c, c.esp + 0x1Cu);  // 00320C20 fstp [esp+0x1C]
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00320C24 movss xmm0, dword ptr [esp+0x1C]
        goto loc_00320C2F;  // 00320C2A jmp 0x00320C2F
    }
    c.xmm[0] = X86Xmm{};  // 00320C2C xorps xmm0, xmm0
loc_00320C2F:
    ua = c.esi;
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x10u);  // 00320C31 addss xmm0, [esp+0x10]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00320C37 movss [esp+0x10], xmm0
    if (int32_t(ua) >= 0) goto loc_00320B26;  // 00320C3D jnl 0x00320B26
    goto loc_00320C49;  // 00320C43 jmp 0x00320C49
loc_00320C45:
    c.ebp = R32(c.esp + 0x14u);  // 00320C45 mov ebp, [esp+0x14]
loc_00320C49:
    if (c.esi == 0) goto loc_00320C9C;  // 00320C4B jz 0x00320C9C
    if (c.ebp != 0) {  // 00320C4F jz 0x00320C57
        c.eax = uint32_t(R16(c.ebp + 0x2u));  // 00320C51 movzx eax, word ptr [ebp+0x02]
        goto loc_00320C59;  // 00320C55 jmp 0x00320C59
    }
    c.eax = 0u;  // 00320C57 xor eax, eax
loc_00320C59:
    c.eax = c.eax - c.esi;  // 00320C59 sub eax, esi
    Push(c, c.eax);  // 00320C5B push eax
    Push(c, c.esi);  // 00320C5C push esi
    c.ecx = c.esp + 0x30u;  // 00320C5D lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00320C61 push ecx
    c.ecx = c.esp + 0x20u;  // 00320C62 lea ecx, [esp+0x20]
    CallAt(c, 0x0011E290, 0x00320C6B);  // 00320C66 call 0x0011E290
    c.eax = R32(c.eax);  // 00320C6B mov eax, [eax]
    if (c.eax != 0) {  // 00320C6F jz 0x00320C76
        c.edx = c.eax + 0x6u;  // 00320C71 lea edx, [eax+0x06]
        goto loc_00320C78;  // 00320C74 jmp 0x00320C78
    }
    c.edx = 0u;  // 00320C76 xor edx, edx
loc_00320C78:
    c.eax = R32(c.esp + 0x3Cu);  // 00320C78 mov eax, [esp+0x3C]
    Push(c, c.eax);  // 00320C7C push eax
    c.eax = R32(c.esp + 0x3Cu);  // 00320C7D mov eax, [esp+0x3C]
    CallAt(c, 0x0030F950, 0x00320C86);  // 00320C81 call 0x0030F950
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00320C86 fadd [esp+0x14]
    c.esp = c.esp + 0x4u;  // 00320C8A add esp, 0x04
    c.ecx = c.esp + 0x28u;  // 00320C8D lea ecx, [esp+0x28]
    FstpF(c, c.esp + 0x10u);  // 00320C91 fstp [esp+0x10]
    CallAt(c, 0x0011D640, 0x00320C9A);  // 00320C95 call 0x0011D640
    goto loc_00320CC0;  // 00320C9A jmp 0x00320CC0
loc_00320C9C:
    if (c.ebp != 0) {  // 00320C9E jz 0x00320CA5
        c.edx = c.ebp + 0x6u;  // 00320CA0 lea edx, [ebp+0x06]
        goto loc_00320CA7;  // 00320CA3 jmp 0x00320CA7
    }
    c.edx = 0u;  // 00320CA5 xor edx, edx
loc_00320CA7:
    c.ecx = R32(c.esp + 0x3Cu);  // 00320CA7 mov ecx, [esp+0x3C]
    c.eax = R32(c.esp + 0x38u);  // 00320CAB mov eax, [esp+0x38]
    Push(c, c.ecx);  // 00320CAF push ecx
    CallAt(c, 0x0030F950, 0x00320CB5);  // 00320CB0 call 0x0030F950
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00320CB5 fadd [esp+0x14]
    c.esp = c.esp + 0x4u;  // 00320CB9 add esp, 0x04
    FstpF(c, c.esp + 0x10u);  // 00320CBC fstp [esp+0x10]
loc_00320CC0:
    c.ecx = c.esp + 0x14u;  // 00320CC0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x00320CC9);  // 00320CC4 call 0x0011D640
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00320CC9 movss xmm0, dword ptr [esp+0x10]
    c.edi = Pop(c);  // 00320CCF pop edi
    c.esi = Pop(c);  // 00320CD0 pop esi
    c.ebp = Pop(c);  // 00320CD1 pop ebp
    c.ebx = Pop(c);  // 00320CD2 pop ebx
loc_00320CD3:
    c.esp = c.esp + 0x24u;  // 00320CD3 add esp, 0x24
    return Ret(c);  // 00320CD6 ret
}

// FE_ScaleCrossIcons: the cross icons' (ten groups from +8 of the object, each item's +0x20 list of +0x28 count) corner coordinates (+0x40, +0x54, +0x68, ...) scaled about the centre given by one of the two factors at 0x83eb58 / 0x83eb80 (by the flag argument), when the object has its +0x30 set (ret 8)
void FE_ScaleCrossIcons(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.ecx + 0x30u);  // 003176F0 mov eax, [ecx+0x30]
    if (c.eax == 0) goto loc_00317ABC;  // 003176F5 jz 0x00317ABC
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 003176FB movss xmm0, dword ptr [esp+0x08]
    LoadSS(c, 2, R32(0x83EB58u));  // 00317701 movss xmm2, dword ptr [0x0083EB58]
    LoadSS(c, 3, R32(0x83EB80u));  // 00317709 movss xmm3, dword ptr [0x0083EB80]
    Push(c, c.ebx);  // 00317711 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x8u)));  // 00317712 mov bl, byte ptr [esp+0x08]
    Push(c, c.ebp);  // 00317716 push ebp
    Push(c, c.esi);  // 00317717 push esi
    Push(c, c.edi);  // 00317718 push edi
    c.edi = c.ecx + 0x8u;  // 00317719 lea edi, [ecx+0x08]
    c.ebp = 0xAu;  // 0031771C mov ebp, 0x0A
loc_00317721:
    ua = (c.ebx & 0xFF);
    c.edx = R32(c.edi);  // 00317723 mov edx, [edi]
    c.xmm[1] = c.xmm[2];  // 00317725 movaps xmm1, xmm2
    if (ua == 0) {  // 00317728 jnz 0x0031772D
        c.xmm[1] = c.xmm[3];  // 0031772A movaps xmm1, xmm3
    }
    c.eax = R32(c.edx + 0x28u);  // 0031772D mov eax, [edx+0x28]
    c.esi = 0u;  // 00317730 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_003177A6;  // 00317734 jbe 0x003177A6
    goto loc_00317740;  // 00317736 jmp 0x00317740
loc_00317740:
    c.eax = R32(c.edx + 0x20u);  // 00317740 mov eax, [edx+0x20]
    c.eax = R32(c.eax + c.esi * 4);  // 00317743 mov eax, [eax+esi*4]
    LoadSS(c, 4, R32(c.eax + 0x40u));  // 00317746 movss xmm4, dword ptr [eax+0x40]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 0031774B subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0031774F mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00317753 addss xmm4, xmm0
    W32(c.eax + 0x40u, c.xmm[4].u[0]);  // 00317757 movss [eax+0x40], xmm4
    LoadSS(c, 4, R32(c.eax + 0x54u));  // 0031775C movss xmm4, dword ptr [eax+0x54]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00317761 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00317765 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00317769 addss xmm4, xmm0
    W32(c.eax + 0x54u, c.xmm[4].u[0]);  // 0031776D movss [eax+0x54], xmm4
    LoadSS(c, 4, R32(c.eax + 0x68u));  // 00317772 movss xmm4, dword ptr [eax+0x68]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00317777 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0031777B mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 0031777F addss xmm4, xmm0
    W32(c.eax + 0x68u, c.xmm[4].u[0]);  // 00317783 movss [eax+0x68], xmm4
    LoadSS(c, 4, R32(c.eax + 0x7Cu));  // 00317788 movss xmm4, dword ptr [eax+0x7C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 0031778D subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00317791 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00317795 addss xmm4, xmm0
    W32(c.eax + 0x7Cu, c.xmm[4].u[0]);  // 00317799 movss [eax+0x7C], xmm4
    c.eax = R32(c.edx + 0x28u);  // 0031779E mov eax, [edx+0x28]
    c.esi = c.esi + 1u;  // 003177A1 inc esi
    if (c.esi < c.eax) goto loc_00317740;  // 003177A4 jb 0x00317740
loc_003177A6:
    LoadSS(c, 4, R32(c.edx + 0x14u));  // 003177A6 movss xmm4, dword ptr [edx+0x14]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 003177AB subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 003177AF mulss xmm4, xmm1
    c.edi = c.edi + 0x4u;  // 003177B3 add edi, 0x04
    c.ebp = c.ebp - 1u;  // 003177B6 dec ebp
    ua = c.ebp;
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 003177B7 addss xmm4, xmm0
    W32(c.edx + 0x14u, c.xmm[4].u[0]);  // 003177BB movss [edx+0x14], xmm4
    if (ua != 0) goto loc_00317721;  // 003177C0 jnz 0x00317721
    ua = (c.ebx & 0xFF);
    c.edx = R32(c.ecx + 0x30u);  // 003177C8 mov edx, [ecx+0x30]
    c.xmm[1] = c.xmm[2];  // 003177CB movaps xmm1, xmm2
    if (ua == 0) {  // 003177CE jnz 0x003177D3
        c.xmm[1] = c.xmm[3];  // 003177D0 movaps xmm1, xmm3
    }
    c.eax = R32(c.edx + 0x28u);  // 003177D3 mov eax, [edx+0x28]
    c.esi = 0u;  // 003177D6 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_00317846;  // 003177DA jbe 0x00317846
    c.esp = c.esp;  // 003177DC lea esp, [esp]
loc_003177E0:
    c.eax = R32(c.edx + 0x20u);  // 003177E0 mov eax, [edx+0x20]
    c.eax = R32(c.eax + c.esi * 4);  // 003177E3 mov eax, [eax+esi*4]
    LoadSS(c, 4, R32(c.eax + 0x40u));  // 003177E6 movss xmm4, dword ptr [eax+0x40]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 003177EB subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 003177EF mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 003177F3 addss xmm4, xmm0
    W32(c.eax + 0x40u, c.xmm[4].u[0]);  // 003177F7 movss [eax+0x40], xmm4
    LoadSS(c, 4, R32(c.eax + 0x54u));  // 003177FC movss xmm4, dword ptr [eax+0x54]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00317801 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00317805 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00317809 addss xmm4, xmm0
    W32(c.eax + 0x54u, c.xmm[4].u[0]);  // 0031780D movss [eax+0x54], xmm4
    LoadSS(c, 4, R32(c.eax + 0x68u));  // 00317812 movss xmm4, dword ptr [eax+0x68]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00317817 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0031781B mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 0031781F addss xmm4, xmm0
    W32(c.eax + 0x68u, c.xmm[4].u[0]);  // 00317823 movss [eax+0x68], xmm4
    LoadSS(c, 4, R32(c.eax + 0x7Cu));  // 00317828 movss xmm4, dword ptr [eax+0x7C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 0031782D subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00317831 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00317835 addss xmm4, xmm0
    W32(c.eax + 0x7Cu, c.xmm[4].u[0]);  // 00317839 movss [eax+0x7C], xmm4
    c.eax = R32(c.edx + 0x28u);  // 0031783E mov eax, [edx+0x28]
    c.esi = c.esi + 1u;  // 00317841 inc esi
    if (c.esi < c.eax) goto loc_003177E0;  // 00317844 jb 0x003177E0
loc_00317846:
    ua = (c.ebx & 0xFF);
    LoadSS(c, 4, R32(c.edx + 0x14u));  // 00317848 movss xmm4, dword ptr [edx+0x14]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 0031784D subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00317851 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00317855 addss xmm4, xmm0
    W32(c.edx + 0x14u, c.xmm[4].u[0]);  // 00317859 movss [edx+0x14], xmm4
    c.edx = R32(c.ecx + 0x34u);  // 0031785E mov edx, [ecx+0x34]
    c.xmm[1] = c.xmm[2];  // 00317861 movaps xmm1, xmm2
    if (ua == 0) {  // 00317864 jnz 0x00317869
        c.xmm[1] = c.xmm[3];  // 00317866 movaps xmm1, xmm3
    }
    c.eax = R32(c.edx + 0x28u);  // 00317869 mov eax, [edx+0x28]
    c.esi = 0u;  // 0031786C xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_003178D8;  // 00317870 jbe 0x003178D8
loc_00317872:
    c.eax = R32(c.edx + 0x20u);  // 00317872 mov eax, [edx+0x20]
    c.eax = R32(c.eax + c.esi * 4);  // 00317875 mov eax, [eax+esi*4]
    LoadSS(c, 4, R32(c.eax + 0x40u));  // 00317878 movss xmm4, dword ptr [eax+0x40]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 0031787D subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00317881 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00317885 addss xmm4, xmm0
    W32(c.eax + 0x40u, c.xmm[4].u[0]);  // 00317889 movss [eax+0x40], xmm4
    LoadSS(c, 4, R32(c.eax + 0x54u));  // 0031788E movss xmm4, dword ptr [eax+0x54]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00317893 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00317897 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 0031789B addss xmm4, xmm0
    W32(c.eax + 0x54u, c.xmm[4].u[0]);  // 0031789F movss [eax+0x54], xmm4
    LoadSS(c, 4, R32(c.eax + 0x68u));  // 003178A4 movss xmm4, dword ptr [eax+0x68]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 003178A9 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 003178AD mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 003178B1 addss xmm4, xmm0
    W32(c.eax + 0x68u, c.xmm[4].u[0]);  // 003178B5 movss [eax+0x68], xmm4
    LoadSS(c, 4, R32(c.eax + 0x7Cu));  // 003178BA movss xmm4, dword ptr [eax+0x7C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 003178BF subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 003178C3 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 003178C7 addss xmm4, xmm0
    W32(c.eax + 0x7Cu, c.xmm[4].u[0]);  // 003178CB movss [eax+0x7C], xmm4
    c.eax = R32(c.edx + 0x28u);  // 003178D0 mov eax, [edx+0x28]
    c.esi = c.esi + 1u;  // 003178D3 inc esi
    if (c.esi < c.eax) goto loc_00317872;  // 003178D6 jb 0x00317872
loc_003178D8:
    ua = (c.ebx & 0xFF);
    LoadSS(c, 4, R32(c.edx + 0x14u));  // 003178DA movss xmm4, dword ptr [edx+0x14]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 003178DF subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 003178E3 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 003178E7 addss xmm4, xmm0
    W32(c.edx + 0x14u, c.xmm[4].u[0]);  // 003178EB movss [edx+0x14], xmm4
    c.edx = R32(c.ecx + 0x38u);  // 003178F0 mov edx, [ecx+0x38]
    c.xmm[1] = c.xmm[2];  // 003178F3 movaps xmm1, xmm2
    if (ua == 0) {  // 003178F6 jnz 0x003178FB
        c.xmm[1] = c.xmm[3];  // 003178F8 movaps xmm1, xmm3
    }
    c.eax = R32(c.edx + 0x28u);  // 003178FB mov eax, [edx+0x28]
    c.esi = 0u;  // 003178FE xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_0031796A;  // 00317902 jbe 0x0031796A
loc_00317904:
    c.eax = R32(c.edx + 0x20u);  // 00317904 mov eax, [edx+0x20]
    c.eax = R32(c.eax + c.esi * 4);  // 00317907 mov eax, [eax+esi*4]
    LoadSS(c, 4, R32(c.eax + 0x40u));  // 0031790A movss xmm4, dword ptr [eax+0x40]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 0031790F subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00317913 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00317917 addss xmm4, xmm0
    W32(c.eax + 0x40u, c.xmm[4].u[0]);  // 0031791B movss [eax+0x40], xmm4
    LoadSS(c, 4, R32(c.eax + 0x54u));  // 00317920 movss xmm4, dword ptr [eax+0x54]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00317925 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00317929 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 0031792D addss xmm4, xmm0
    W32(c.eax + 0x54u, c.xmm[4].u[0]);  // 00317931 movss [eax+0x54], xmm4
    LoadSS(c, 4, R32(c.eax + 0x68u));  // 00317936 movss xmm4, dword ptr [eax+0x68]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 0031793B subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0031793F mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00317943 addss xmm4, xmm0
    W32(c.eax + 0x68u, c.xmm[4].u[0]);  // 00317947 movss [eax+0x68], xmm4
    LoadSS(c, 4, R32(c.eax + 0x7Cu));  // 0031794C movss xmm4, dword ptr [eax+0x7C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00317951 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00317955 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00317959 addss xmm4, xmm0
    W32(c.eax + 0x7Cu, c.xmm[4].u[0]);  // 0031795D movss [eax+0x7C], xmm4
    c.eax = R32(c.edx + 0x28u);  // 00317962 mov eax, [edx+0x28]
    c.esi = c.esi + 1u;  // 00317965 inc esi
    if (c.esi < c.eax) goto loc_00317904;  // 00317968 jb 0x00317904
loc_0031796A:
    ua = (c.ebx & 0xFF);
    LoadSS(c, 4, R32(c.edx + 0x14u));  // 0031796C movss xmm4, dword ptr [edx+0x14]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00317971 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00317975 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00317979 addss xmm4, xmm0
    W32(c.edx + 0x14u, c.xmm[4].u[0]);  // 0031797D movss [edx+0x14], xmm4
    c.edx = R32(c.ecx + 0x3Cu);  // 00317982 mov edx, [ecx+0x3C]
    c.xmm[1] = c.xmm[2];  // 00317985 movaps xmm1, xmm2
    if (ua == 0) {  // 00317988 jnz 0x0031798D
        c.xmm[1] = c.xmm[3];  // 0031798A movaps xmm1, xmm3
    }
    c.eax = R32(c.edx + 0x28u);  // 0031798D mov eax, [edx+0x28]
    c.esi = 0u;  // 00317990 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_00317A06;  // 00317994 jbe 0x00317A06
    goto loc_003179A0;  // 00317996 jmp 0x003179A0
loc_003179A0:
    c.eax = R32(c.edx + 0x20u);  // 003179A0 mov eax, [edx+0x20]
    c.eax = R32(c.eax + c.esi * 4);  // 003179A3 mov eax, [eax+esi*4]
    LoadSS(c, 4, R32(c.eax + 0x40u));  // 003179A6 movss xmm4, dword ptr [eax+0x40]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 003179AB subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 003179AF mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 003179B3 addss xmm4, xmm0
    W32(c.eax + 0x40u, c.xmm[4].u[0]);  // 003179B7 movss [eax+0x40], xmm4
    LoadSS(c, 4, R32(c.eax + 0x54u));  // 003179BC movss xmm4, dword ptr [eax+0x54]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 003179C1 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 003179C5 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 003179C9 addss xmm4, xmm0
    W32(c.eax + 0x54u, c.xmm[4].u[0]);  // 003179CD movss [eax+0x54], xmm4
    LoadSS(c, 4, R32(c.eax + 0x68u));  // 003179D2 movss xmm4, dword ptr [eax+0x68]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 003179D7 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 003179DB mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 003179DF addss xmm4, xmm0
    W32(c.eax + 0x68u, c.xmm[4].u[0]);  // 003179E3 movss [eax+0x68], xmm4
    LoadSS(c, 4, R32(c.eax + 0x7Cu));  // 003179E8 movss xmm4, dword ptr [eax+0x7C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 003179ED subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 003179F1 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 003179F5 addss xmm4, xmm0
    W32(c.eax + 0x7Cu, c.xmm[4].u[0]);  // 003179F9 movss [eax+0x7C], xmm4
    c.eax = R32(c.edx + 0x28u);  // 003179FE mov eax, [edx+0x28]
    c.esi = c.esi + 1u;  // 00317A01 inc esi
    if (c.esi < c.eax) goto loc_003179A0;  // 00317A04 jb 0x003179A0
loc_00317A06:
    LoadSS(c, 4, R32(c.edx + 0x14u));  // 00317A06 movss xmm4, dword ptr [edx+0x14]
    c.edi = Pop(c);  // 00317A0B pop edi
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00317A0C subss xmm4, xmm0
    c.esi = Pop(c);  // 00317A10 pop esi
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00317A11 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00317A15 addss xmm4, xmm0
    c.ebp = Pop(c);  // 00317A19 pop ebp
    W32(c.edx + 0x14u, c.xmm[4].u[0]);  // 00317A1A movss [edx+0x14], xmm4
    c.ecx = R32(c.ecx + 0x40u);  // 00317A1F mov ecx, [ecx+0x40]
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 00317A24 pop ebx
    c.xmm[1] = c.xmm[2];  // 00317A25 movaps xmm1, xmm2
    if (ua == 0) {  // 00317A28 jnz 0x00317A2D
        c.xmm[1] = c.xmm[3];  // 00317A2A movaps xmm1, xmm3
    }
    c.eax = R32(c.ecx + 0x28u);  // 00317A2D mov eax, [ecx+0x28]
    c.edx = 0u;  // 00317A30 xor edx, edx
    if (int32_t(c.eax) == 0) goto loc_00317AA6;  // 00317A34 jbe 0x00317AA6
    goto loc_00317A40;  // 00317A36 jmp 0x00317A40
loc_00317A40:
    c.eax = R32(c.ecx + 0x20u);  // 00317A40 mov eax, [ecx+0x20]
    c.eax = R32(c.eax + c.edx * 4);  // 00317A43 mov eax, [eax+edx*4]
    LoadSS(c, 2, R32(c.eax + 0x40u));  // 00317A46 movss xmm2, dword ptr [eax+0x40]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00317A4B subss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00317A4F mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 00317A53 addss xmm2, xmm0
    W32(c.eax + 0x40u, c.xmm[2].u[0]);  // 00317A57 movss [eax+0x40], xmm2
    LoadSS(c, 2, R32(c.eax + 0x54u));  // 00317A5C movss xmm2, dword ptr [eax+0x54]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00317A61 subss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00317A65 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 00317A69 addss xmm2, xmm0
    W32(c.eax + 0x54u, c.xmm[2].u[0]);  // 00317A6D movss [eax+0x54], xmm2
    LoadSS(c, 2, R32(c.eax + 0x68u));  // 00317A72 movss xmm2, dword ptr [eax+0x68]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00317A77 subss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00317A7B mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 00317A7F addss xmm2, xmm0
    W32(c.eax + 0x68u, c.xmm[2].u[0]);  // 00317A83 movss [eax+0x68], xmm2
    LoadSS(c, 2, R32(c.eax + 0x7Cu));  // 00317A88 movss xmm2, dword ptr [eax+0x7C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00317A8D subss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00317A91 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 00317A95 addss xmm2, xmm0
    W32(c.eax + 0x7Cu, c.xmm[2].u[0]);  // 00317A99 movss [eax+0x7C], xmm2
    c.eax = R32(c.ecx + 0x28u);  // 00317A9E mov eax, [ecx+0x28]
    c.edx = c.edx + 1u;  // 00317AA1 inc edx
    if (c.edx < c.eax) goto loc_00317A40;  // 00317AA4 jb 0x00317A40
loc_00317AA6:
    LoadSS(c, 2, R32(c.ecx + 0x14u));  // 00317AA6 movss xmm2, dword ptr [ecx+0x14]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00317AAB subss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00317AAF mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 00317AB3 addss xmm2, xmm0
    W32(c.ecx + 0x14u, c.xmm[2].u[0]);  // 00317AB7 movss [ecx+0x14], xmm2
loc_00317ABC:
    return Ret(c, 0x8);  // 00317ABC ret 0x08
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(003176F0) { FE_ScaleCrossIcons(ctx); }
DECOMP_FUNC(00320B00) { UIText_MeasureWord(ctx); }
DECOMP_FUNC(00321430) { UIPanel_BuildTransform(ctx); }

// ---- from qcom_small5.cpp ----
// Small memory context, stream, common, math and cvar helpers in 0x28C000-0x29FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/qcom_small5.h, autotest.py) and in play.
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

// UI_SetItemFlag8 (00296A60): bit 3 of the item's (+0x8D20) +0x20C set or cleared by cl (in: EAX, ECX)
void UI_SetItemFlag8(X86Context& c) {
    c.eax = R32(c.eax + 0x8D20u);
    c.eax = c.eax + 0x20Cu;
    if ((c.ecx & 0xFF) != 0) {
        W8(c.eax, uint8_t(uint32_t(R8(c.eax)) | 0x8u));
        return Ret(c);
    }
    W8(c.eax, uint8_t(uint32_t(R8(c.eax)) & 0xF7u));
    return Ret(c);
}

// UI_SetItemColor (00298E40): bit 0 of the item's (+0x8D20) +0x20C set and its colour +0x1D0 copied from edx (in:
// ECX, EDX)
void UI_SetItemColor(X86Context& c) {
    c.eax = R32(c.ecx + 0x8D20u);
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x1u));
    c.eax = c.eax + 0x20Cu;
    c.eax = R32(c.ecx + 0x8D20u);
    Push(c, c.esi);
    c.esi = R32(c.edx);
    W32(c.eax + 0x1D0u, c.esi);
    c.esi = R32(c.edx + 0x4u);
    c.eax = R32(c.ecx + 0x8D20u);
    W32(c.eax + 0x1D4u, c.esi);
    c.ecx = R32(c.ecx + 0x8D20u);
    c.edx = R32(c.edx + 0x8u);
    W32(c.ecx + 0x1D8u, c.edx);
    c.esi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
namespace decomp::exact {
// UI_SetItemWord20E (00293240): the item's (+0x8D20) short +0x20E from the argument (ret 4) (in: EAX, EDX)
static void UI_SetItemWord20E(X86Context& c) {
    c.ecx = R32(c.eax + 0x8D20u);  // 00293240 mov ecx, [eax+0x8D20]
    SetLow16(c.edx, uint32_t(R16(c.esp + 0x4u)));  // 00293246 mov dx, word ptr [esp+0x04]
    W16(c.ecx + 0x20Eu, uint16_t((c.edx & 0xFFFF)));  // 0029324B mov word ptr [ecx+0x20E], dx
    return Ret(c, 0x4);  // 00293252 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00293240) { decomp::exact::UI_SetItemWord20E(ctx); }
namespace decomp::exact {
// UI_SetItemField208 (00293260): the item's (+0x8D20) +0x208 set to edx (in: EAX, EDX)
static void UI_SetItemField208(X86Context& c) {
    c.ecx = R32(c.eax + 0x8D20u);  // 00293260 mov ecx, [eax+0x8D20]
    W32(c.ecx + 0x208u, c.edx);  // 00293266 mov [ecx+0x208], edx
    return Ret(c);  // 0029326C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293260) { decomp::exact::UI_SetItemField208(ctx); }
namespace decomp::exact {
// UI_SetItemField200 (00293270): the item's (+0x8D20) +0x200 set to edx (in: EAX, EDX)
static void UI_SetItemField200(X86Context& c) {
    c.ecx = R32(c.eax + 0x8D20u);  // 00293270 mov ecx, [eax+0x8D20]
    W32(c.ecx + 0x200u, c.edx);  // 00293276 mov [ecx+0x200], edx
    return Ret(c);  // 0029327C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293270) { decomp::exact::UI_SetItemField200(ctx); }
namespace decomp::exact {
// UI_SetItemString (00293280): the item's (+0x8D20) script string +0x1FC set from the argument and the argument's
// string released (ret 4) (in: ECX)
static void UI_SetItemString(X86Context& c) {
    c.ecx = R32(c.ecx + 0x8D20u);  // 00293280 mov ecx, [ecx+0x8D20]
    c.eax = c.esp + 0x4u;  // 00293286 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0029328A push eax
    c.ecx = c.ecx + 0x1FCu;  // 0029328B add ecx, 0x1FC
    CallAt(c, 0x0011D600, 0x00293296);  // 00293291 call 0x0011D600
    c.ecx = c.esp + 0x4u;  // 00293296 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D640, 0x0029329F);  // 0029329A call 0x0011D640
    return Ret(c, 0x4);  // 0029329F ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00293280) { decomp::exact::UI_SetItemString(ctx); }
namespace decomp::exact {
// UI_SetItemFlag2 (002932B0): with al set, bit 1 of the argument item's (+0x8D20) +0x20C set (ret 4) (in: EAX)
static void UI_SetItemFlag2(X86Context& c) {
    if ((c.eax & 0xFF) != 0) {  // 002932B2 jz 0x002932C6
        c.eax = R32(c.esp + 0x4u);  // 002932B4 mov eax, [esp+0x04]
        c.eax = R32(c.eax + 0x8D20u);  // 002932B8 mov eax, [eax+0x8D20]
        c.eax = c.eax + 0x20Cu;  // 002932BE add eax, 0x20C
        W8(c.eax, uint8_t(uint32_t(R8(c.eax)) | 0x2u));  // 002932C3 or byte ptr [eax], 0x02
    }
    return Ret(c, 0x4);  // 002932C6 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(002932B0) { decomp::exact::UI_SetItemFlag2(ctx); }
namespace decomp::exact {
// UI_SetItemField204 (002932D0): the item's (+0x8D20) +0x204 set to edx (in: EAX, EDX)
static void UI_SetItemField204(X86Context& c) {
    c.ecx = R32(c.eax + 0x8D20u);  // 002932D0 mov ecx, [eax+0x8D20]
    W32(c.ecx + 0x204u, c.edx);  // 002932D6 mov [ecx+0x204], edx
    return Ret(c);  // 002932DC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002932D0) { decomp::exact::UI_SetItemField204(ctx); }
DECOMP_FUNC(00296A60) { decomp::UI_SetItemFlag8(ctx); }
DECOMP_FUNC(00298E40) { decomp::UI_SetItemColor(ctx); }

// ---- from save.cpp ----
// The save system's in-memory state: the last result, the path prefix, the port (memory unit) in use, the listeners,
// the save buffer, the drive names per port, a save request's file list (up to 8 files of a name and two words), the
// device errors turned into the game's own codes, a size in bytes turned into 16 KB blocks and a port into its
// controller and slot. Nothing here touches a file.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
int32_t Save_FirstPort();
}  // namespace

using decomp::Arg;

// Save_FirstPort
DECOMP_FUNC(000D13C0) {
    ctx.eax = uint32_t(decomp::Save_FirstPort());
    decomp::ReturnCdecl(ctx);
}

// ---- from scr_regs.cpp ----
// Script-side helpers written register for register: field getters that hand a team's, a class's or a state's name
// to a script string, a free name slot filled with a name's hash, the script entity pool's allocation, a signed
// name hash, an anim tree lookup by name, the scripted entities' handle tests (an entity's script object, its
// sentient, its vehicle), the notify waits' checks and their list walks, a script string's field index, the game type
// and weapon name getters, small calls with a global in a register, a level sound alias, a string table lookup, a
// wait's constructor, the script threads' creation and the scripted anim calls.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx and edx as the game leaves them, pushes land where
// the game's do, and calls are made at the game's stack depth with its return addresses.
namespace decomp {
namespace {

uint32_t R32_scr_regs(uint32_t a) { return kernel::R32(a); }
void W32_scr_regs(uint32_t a, uint32_t v) { kernel::W32(a, v); }

// Profile_ScrCall (value in eax): 0x32ced0 with the profile (0x95f8f0) in esi
void Profile_ScrCall(X86Context& c) {
    const uint32_t esp0 = c.esp, esi0 = c.esi;
    c.eax = R32_scr_regs(esp0 + 4);
    W32_scr_regs(esp0 - 4, c.esi);
    c.esi = R32_scr_regs(0x0095F8F0);
    c.esp = esp0 - 4;
    Raw(0x0032CED0, {}, 0x002FEF90);
    c.esi = esi0;
    c.esp = esp0;
}
}  // namespace
}  // namespace
DECOMP_FUNC(002FEF80) {
    decomp::Profile_ScrCall(ctx);
    decomp::ReturnCdecl(ctx);
}

// ---- from sys_small.cpp ----
// Small system functions: collision pools and trace settings, physics resets, the sound system, the file system and
// its requests, the save device, and the script VM's import calls and string helpers (its result setters, which
// suspend the script thread, are left to the recompiled code).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (ifs and loops where it jumps).
namespace decomp {
namespace {
using namespace regs;

// Save_GetFileTime: the file time of a save (third argument) converted and copied out
void Save_GetFileTime(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 000D1500 mov eax, [esp+0x10]
    c.esp = c.esp - 0x14u;  // 000D1504 sub esp, 0x14
    // test eax, eax
    if (c.eax != 0) {  // 000D1509 jz 0x000D1511
        W32(c.eax, 0x14u);  // 000D150B mov dword ptr [eax], 0x14
    }
    Push(c, c.esi);  // 000D1511 push esi
    c.esi = R32(c.esp + 0x24u);  // 000D1512 mov esi, [esp+0x24]
    // test esi, esi
    if (c.esi != 0) {  // 000D1518 jz 0x000D1562
        Push(c, c.edi);  // 000D151A push edi
        Push(c, 0x0u);  // 000D151B push 0x00
        CallAt(c, 0x001E8AC7, 0x000D1522);  // 000D151D call 0x001E8AC7
        c.ecx = R32(c.esp + 0x20u);  // 000D1522 mov ecx, [esp+0x20]
        c.edi = c.eax;  // 000D1526 mov edi, eax
        c.eax = R32(c.esp + 0x24u);  // 000D1528 mov eax, [esp+0x24]
        Push(c, c.eax);  // 000D152C push eax
        Push(c, c.ecx);  // 000D152D push ecx
        Push(c, c.edi);  // 000D152E push edi
        CallAt(c, 0x001E8ADB, 0x000D1534);  // 000D152F call 0x001E8ADB
        c.edx = c.esp + 0x8u;  // 000D1534 lea edx, [esp+0x08]
        Push(c, c.edx);  // 000D1538 push edx
        Push(c, c.edi);  // 000D1539 push edi
        CallAt(c, 0x001E8B29, 0x000D153F);  // 000D153A call 0x001E8B29
        c.eax = R32(c.esp + 0x8u);  // 000D153F mov eax, [esp+0x08]
        c.ecx = R32(c.esp + 0xCu);  // 000D1543 mov ecx, [esp+0x0C]
        c.edx = R32(c.esp + 0x10u);  // 000D1547 mov edx, [esp+0x10]
        W32(c.esi, c.eax);  // 000D154B mov [esi], eax
        c.eax = R32(c.esp + 0x14u);  // 000D154D mov eax, [esp+0x14]
        W32(c.esi + 0x4u, c.ecx);  // 000D1551 mov [esi+0x04], ecx
        c.ecx = R32(c.esp + 0x18u);  // 000D1554 mov ecx, [esp+0x18]
        W32(c.esi + 0x8u, c.edx);  // 000D1558 mov [esi+0x08], edx
        W32(c.esi + 0xCu, c.eax);  // 000D155B mov [esi+0x0C], eax
        W32(c.esi + 0x10u, c.ecx);  // 000D155E mov [esi+0x10], ecx
        c.edi = Pop(c);  // 000D1561 pop edi
    }
    c.esi = Pop(c);  // 000D1562 pop esi
    c.esp = c.esp + 0x14u;  // 000D1563 add esp, 0x14
    return Ret(c);  // 000D1566 ret
}

// Save_MountDevice: the memory unit mounted; 0, -1, -0x11 or -3 by the result
void Save_MountDevice(X86Context& c) {
    c.esp = c.esp - 0x80u;  // 000D17B0 sub esp, 0x80
    c.ecx = R32(c.esp + 0x84u);  // 000D17B6 mov ecx, [esp+0x84]
    Push(c, 0x3Fu);  // 000D17BD push 0x3F
    c.eax = c.esp + 0x4u;  // 000D17BF lea eax, [esp+0x04]
    Push(c, c.eax);  // 000D17C3 push eax
    Push(c, 0xFFFFFFFFu);  // 000D17C4 push 0xFFFFFFFF
    Push(c, c.ecx);  // 000D17C6 push ecx
    Push(c, 0x0u);  // 000D17C7 push 0x00
    Push(c, 0x0u);  // 000D17C9 push 0x00
    W16(c.esp + 0x18u, uint16_t(0x0u));  // 000D17CB mov word ptr [esp+0x18], 0x00
    CallAt(c, 0x001E96A4, 0x000D17D7);  // 000D17D2 call 0x001E96A4
    SetLow8(c.edx, uint32_t(R8(0x8C02D4u)));  // 000D17D7 mov dl, [0x008C02D4]
    Push(c, 0x103u);  // 000D17DD push 0x103
    Push(c, 0x920DA8u);  // 000D17E2 push 0x920DA8
    Push(c, 0x0u);  // 000D17E7 push 0x00
    Push(c, 0x4u);  // 000D17E9 push 0x04
    c.eax = c.esp + 0x10u;  // 000D17EB lea eax, [esp+0x10]
    Push(c, c.eax);  // 000D17EF push eax
    Push(c, 0x8C02D8u);  // 000D17F0 push 0x8C02D8
    W8(0x8C02D8u, uint8_t((c.edx & 0xFF)));  // 000D17F5 mov [0x008C02D8], dl
    CallAt(c, 0x001E8FBC, 0x000D1800);  // 000D17FB call 0x001E8FBC
    // cmp eax, 0x70
    if (int32_t(c.eax) <= int32_t(0x70u)) {  // 000D1803 jnle 0x000D1831
        if (c.eax != 0x70u) {  // 000D1805 jz 0x000D1825
            // test eax, eax
            if (c.eax != 0) {  // 000D1809 jz 0x000D181C
                // cmp eax, 0x55
                if (c.eax != 0x55u) {  // 000D180E jnz 0x000D1838
                    c.eax = c.eax | 0xFFFFFFFFu;  // 000D1838 or eax, 0xFFFFFFFF
                    c.esp = c.esp + 0x80u;  // 000D183B add esp, 0x80
                    return Ret(c);  // 000D1841 ret
                }
                c.eax = 0xFFFFFFEFu;  // 000D1810 mov eax, 0xFFFFFFEF
                c.esp = c.esp + 0x80u;  // 000D1815 add esp, 0x80
                return Ret(c);  // 000D181B ret
            }
            c.eax = 0u;  // 000D181C xor eax, eax
            c.esp = c.esp + 0x80u;  // 000D181E add esp, 0x80
            return Ret(c);  // 000D1824 ret
        }
        c.eax = 0xFFFFFFFDu;  // 000D1825 mov eax, 0xFFFFFFFD
        c.esp = c.esp + 0x80u;  // 000D182A add esp, 0x80
        return Ret(c);  // 000D1830 ret
    }
    // cmp eax, 0x48F
    if (c.eax != 0x48Fu) {  // 000D1836 jz 0x000D1842
        c.eax = c.eax | 0xFFFFFFFFu;  // 000D1838 or eax, 0xFFFFFFFF
        c.esp = c.esp + 0x80u;  // 000D183B add esp, 0x80
        return Ret(c);  // 000D1841 ret
    }
    c.eax = 0xFFFFFFF6u;  // 000D1842 mov eax, 0xFFFFFFF6
    c.esp = c.esp + 0x80u;  // 000D1847 add esp, 0x80
    return Ret(c);  // 000D184D ret
}

// Save_OpenDevice: the save device opened: its handles made, the device mounted, and the handles closed again on failure
void Save_OpenDevice(X86Context& c) {
    uint32_t flags_a = 0;
    Push(c, c.esi);  // 000D2140 push esi
    c.esi = 0u;  // 000D2141 xor esi, esi
    Push(c, c.esi);  // 000D2143 push esi
    Push(c, c.esi);  // 000D2144 push esi
    Push(c, 0x1u);  // 000D2145 push 0x01
    Push(c, c.esi);  // 000D2147 push esi
    W32(0x920EB0u, 0xD1F90u);  // 000D2148 mov dword ptr [0x00920EB0], 0xD1F90
    W32(0x920DA0u, c.esi);  // 000D2152 mov [0x00920DA0], esi
    W32(0x920D90u, c.esi);  // 000D2158 mov [0x00920D90], esi
    W32(0x920D94u, c.esi);  // 000D215E mov [0x00920D94], esi
    W32(0x920D98u, c.esi);  // 000D2164 mov [0x00920D98], esi
    W32(0x920D9Cu, c.esi);  // 000D216A mov [0x00920D9C], esi
    CallAt(c, 0x001E851C, 0x000D2175);  // 000D2170 call 0x001E851C
    Push(c, 0x920D90u);  // 000D2175 push 0x920D90
    W32(0x920DA0u, c.eax);  // 000D217A mov [0x00920DA0], eax
    SetLow8(c.eax, uint32_t(R8(0x8C02D4u)));  // 000D217F mov al, [0x008C02D4]
    Push(c, c.esi);  // 000D2184 push esi
    Push(c, 0x8C02D8u);  // 000D2185 push 0x8C02D8
    W8(0x8C02D8u, uint8_t((c.eax & 0xFF)));  // 000D218A mov [0x008C02D8], al
    CallAt(c, 0x001E9D67, 0x000D2194);  // 000D218F call 0x001E9D67
    Push(c, c.eax);  // 000D2194 push eax
    CallAt(c, 0x000D0CF0, 0x000D219A);  // 000D2195 call 0x000D0CF0
    c.ecx = R32(0x920EACu);  // 000D219A mov ecx, [0x00920EAC]
    Push(c, c.eax);  // 000D21A0 push eax
    Push(c, c.ecx);  // 000D21A1 push ecx
    CallAt(c, 0x001E7F2A, 0x000D21A7);  // 000D21A2 call 0x001E7F2A
    flags_a = c.eax;  // 000D21A7 test eax, eax
    c.esi = Pop(c);  // 000D21A9 pop esi
    if (flags_a == 0) {  // 000D21AA jnz 0x000D21BB
        CallAt(c, 0x001E7C84, 0x000D21B1);  // 000D21AC call 0x001E7C84
        // cmp eax, 0x26
        if (c.eax != 0x26u) {  // 000D21B4 jnz 0x000D21BB
            c.eax = 0u;  // 000D21BB xor eax, eax
            return Ret(c);  // 000D21BD ret
        }
        CallAt(c, 0x000D12C0, 0x000D21BB);  // 000D21B6 call 0x000D12C0
    }
    c.eax = 0u;  // 000D21BB xor eax, eax
    return Ret(c);  // 000D21BD ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(000D1500) { Save_GetFileTime(ctx); }
DECOMP_FUNC(000D17B0) { Save_MountDevice(ctx); }
DECOMP_FUNC(000D2140) { Save_OpenDevice(ctx); }

// ---- from ui_menu.cpp ----
// The front end's menus, dialogs and screen managers: their destructors, updates and small helpers, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The menus are C++ objects of the game (thiscall: the object in ecx, some of the game's own helpers take it in eax or
// esi). A UIMenu: +0 the vtable, +4 its items (an array of pointers), +0x22 the selected item (a short), +0x26 the
// item count (a short), +0x2c the handle of its select sound. A screen manager: +4 its screens, +0xc the active one,
// +0x14 their count. Slot 0 of every vtable is the deleting destructor (flags on the stack, bit 0 frees).
namespace decomp {
namespace {
constexpr uint32_t kStopChannel = 0x002C3400;      // S_StopChannel (edi the channel)

// an object's deleting destructor (vtable slot 0) with flags 1: destroyed and freed
uint32_t Delete(uint32_t object) { return VCall(object, 0, {1}); }

// the sound table's channel of a handle (0x962860: {channel, generation} per slot), 0 when the handle is stale
uint32_t LiveChannel(uint32_t handle) {
    const uint32_t slot = handle & 0xFFF;
    if (slot >= 0x200 || (handle >> 12) != title_global<uint32_t>(0x00962864 + slot * 8)) return 0;
    return title_global<uint32_t>(0x00962860 + slot * 8);
}
}  // namespace
uint32_t UIMenu_FreeItems(uint32_t menu);
}  // namespace

// the menu in esi
DECOMP_FUNC(0032EA00) {
    ctx.eax = decomp::UIMenu_FreeItems(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// ---- from ui_panel.cpp ----
// The front end's panels (the pictures and texts loaded from a panel file): lookups by name, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A panel: +0 its pictures (a pointer vector: data, capacity, count +8), +0xc its texts (the same, count +0x14). A
// picture's name is a script string at +0x3c; a text hands a copy of its name out through vtable +0x9c. A script
// string is a pointer to a block whose characters start at +6.
namespace decomp {
namespace {
constexpr uint32_t kDefaultPicture = 0x00320170;     // Panel_GetDefaultPicture (edi the UI's default panel)
constexpr uint32_t kDefaultPanel = 0x0095F8D0;       // the UI's default panel

}  // namespace

}  // namespace

// the panel on the stack, the name in ebx (ret 4)
namespace decomp::exact {
// the text of a panel whose name (a copy through vtable +0x9c into the argument's own slot, released after each
// compare) is the given one (ebx); 0 when none. The calls go at the game's depth (3 registers pushed)
static void Panel_FindText(X86Context& c) {
    uint32_t ub = 0;
    Push(c, c.ebp);  // 003215C0 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 003215C1 mov ebp, [esp+0x08]
    c.eax = R32(c.ebp + 0x14u);  // 003215C5 mov eax, [ebp+0x14]
    Push(c, c.esi);  // 003215C8 push esi
    Push(c, c.edi);  // 003215C9 push edi
    c.edi = 0u;  // 003215CA xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_00321630;  // 003215CE jbe 0x00321630
loc_003215D0:
    c.eax = R32(c.ebp + 0xCu);  // 003215D0 mov eax, [ebp+0x0C]
    c.ecx = R32(c.eax + c.edi * 4);  // 003215D3 mov ecx, [eax+edi*4]
    c.edx = R32(c.ecx);  // 003215D6 mov edx, [ecx]
    c.eax = c.esp + 0x10u;  // 003215D8 lea eax, [esp+0x10]
    Push(c, c.eax);  // 003215DC push eax
    CallAt(c, R32(c.edx + 0x9Cu), 0x003215E3);  // 003215DD call [edx+0x9C]
    c.eax = R32(c.eax);  // 003215E3 mov eax, [eax]
    if (c.eax != 0) {  // 003215E7 jz 0x003215EE
        c.eax = c.eax + 0x6u;  // 003215E9 add eax, 0x06
        goto loc_003215F0;  // 003215EC jmp 0x003215F0
    }
    c.eax = 0u;  // 003215EE xor eax, eax
loc_003215F0:
    c.esi = c.ebx;  // 003215F0 mov esi, ebx
loc_003215F2:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 003215F2 mov dl, byte ptr [eax]
    SetLow8(c.ecx, (c.edx & 0xFF));  // 003215F4 mov cl, dl
    ub = uint32_t(R8(c.esi));
    if ((c.edx & 0xFF) != ub) goto loc_00321616;  // 003215F8 jnz 0x00321616
    if ((c.ecx & 0xFF) != 0) {  // 003215FC jz 0x00321612
        SetLow8(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 003215FE mov dl, byte ptr [eax+0x01]
        SetLow8(c.ecx, (c.edx & 0xFF));  // 00321601 mov cl, dl
        ub = uint32_t(R8(c.esi + 0x1u));
        if ((c.edx & 0xFF) != ub) goto loc_00321616;  // 00321606 jnz 0x00321616
        c.eax = c.eax + 0x2u;  // 00321608 add eax, 0x02
        c.esi = c.esi + 0x2u;  // 0032160B add esi, 0x02
        if ((c.ecx & 0xFF) != 0) goto loc_003215F2;  // 00321610 jnz 0x003215F2
    }
    c.esi = 0u;  // 00321612 xor esi, esi
    goto loc_0032161B;  // 00321614 jmp 0x0032161B
loc_00321616:
    c.esi = (c.edx & 0xFF) < ub ? 0xFFFFFFFFu : 1u;  // sbb esi, esi; sbb esi, 0xFFFFFFFF
loc_0032161B:
    c.ecx = c.esp + 0x10u;  // 0032161B lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x00321624);  // 0032161F call 0x0011D640
    if (c.esi == 0) goto loc_00321638;  // 00321626 jz 0x00321638
    c.eax = R32(c.ebp + 0x14u);  // 00321628 mov eax, [ebp+0x14]
    c.edi = c.edi + 1u;  // 0032162B inc edi
    if (c.edi < c.eax) goto loc_003215D0;  // 0032162E jb 0x003215D0
loc_00321630:
    c.edi = Pop(c);  // 00321630 pop edi
    c.esi = Pop(c);  // 00321631 pop esi
    c.eax = 0u;  // 00321632 xor eax, eax
    c.ebp = Pop(c);  // 00321634 pop ebp
    return Ret(c, 0x4);  // 00321635 ret 0x04
loc_00321638:
    c.eax = R32(c.ebp + 0xCu);  // 00321638 mov eax, [ebp+0x0C]
    c.eax = R32(c.eax + c.edi * 4);  // 0032163B mov eax, [eax+edi*4]
    c.edi = Pop(c);  // 0032163E pop edi
    c.esi = Pop(c);  // 0032163F pop esi
    c.ebp = Pop(c);  // 00321640 pop ebp
    return Ret(c, 0x4);  // 00321641 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(003215C0) { decomp::exact::Panel_FindText(ctx); }

// the list in eax, the name on the stack (ret 4)
namespace decomp::exact {
// the picture in a list (+0 the pictures, +8 their count) whose name (+0x3c) is the given one; when none, the UI's
// default picture (Panel_GetDefaultPicture on 0x95f8d0, at the game's depth: 5 registers pushed)
static void Panel_FindPicture(X86Context& c) {
    uint32_t ub = 0;
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00321650 push ecx
    c.edx = R32(c.eax + 0x8u);  // 00321651 mov edx, [eax+0x08]
    Push(c, c.ebx);  // 00321654 push ebx
    Push(c, c.ebp);  // 00321655 push ebp
    Push(c, c.esi);  // 00321656 push esi
    c.ebp = 0u;  // 00321657 xor ebp, ebp
    ua = c.edx;
    Push(c, c.edi);  // 0032165B push edi
    if (int32_t(ua) == 0) goto loc_003216B5;  // 0032165C jbe 0x003216B5
    c.eax = R32(c.eax);  // 0032165E mov eax, [eax]
    W32(c.esp + 0x10u, c.eax);  // 00321660 mov [esp+0x10], eax
    c.edi = c.eax;  // 00321664 mov edi, eax
loc_00321666:
    c.eax = R32(c.edi);  // 00321666 mov eax, [edi]
    c.eax = c.eax + 0x3Cu;  // 00321668 add eax, 0x3C
    c.eax = R32(c.eax);  // 0032166B mov eax, [eax]
    if (c.eax != 0) {  // 0032166F jz 0x00321676
        c.eax = c.eax + 0x6u;  // 00321671 add eax, 0x06
        goto loc_00321678;  // 00321674 jmp 0x00321678
    }
    c.eax = 0u;  // 00321676 xor eax, eax
loc_00321678:
    c.esi = R32(c.esp + 0x18u);  // 00321678 mov esi, [esp+0x18]
    c.esp = c.esp;  // 0032167C lea esp, [esp]
loc_00321680:
    SetLow8(c.ebx, uint32_t(R8(c.eax)));  // 00321680 mov bl, byte ptr [eax]
    SetLow8(c.ecx, (c.ebx & 0xFF));  // 00321682 mov cl, bl
    ub = uint32_t(R8(c.esi));
    if ((c.ebx & 0xFF) != ub) goto loc_003216A4;  // 00321686 jnz 0x003216A4
    if ((c.ecx & 0xFF) != 0) {  // 0032168A jz 0x003216A0
        SetLow8(c.ebx, uint32_t(R8(c.eax + 0x1u)));  // 0032168C mov bl, byte ptr [eax+0x01]
        SetLow8(c.ecx, (c.ebx & 0xFF));  // 0032168F mov cl, bl
        ub = uint32_t(R8(c.esi + 0x1u));
        if ((c.ebx & 0xFF) != ub) goto loc_003216A4;  // 00321694 jnz 0x003216A4
        c.eax = c.eax + 0x2u;  // 00321696 add eax, 0x02
        c.esi = c.esi + 0x2u;  // 00321699 add esi, 0x02
        if ((c.ecx & 0xFF) != 0) goto loc_00321680;  // 0032169E jnz 0x00321680
    }
    c.eax = 0u;  // 003216A0 xor eax, eax
    goto loc_003216A9;  // 003216A2 jmp 0x003216A9
loc_003216A4:
    c.eax = (c.ebx & 0xFF) < ub ? 0xFFFFFFFFu : 1u;  // sbb eax, eax; sbb eax, 0xFFFFFFFF
loc_003216A9:
    if (c.eax == 0) goto loc_003216C7;  // 003216AB jz 0x003216C7
    c.ebp = c.ebp + 1u;  // 003216AD inc ebp
    c.edi = c.edi + 0x4u;  // 003216AE add edi, 0x04
    if (c.ebp < c.edx) goto loc_00321666;  // 003216B3 jb 0x00321666
loc_003216B5:
    c.edi = 0x95F8D0u;  // 003216B5 mov edi, 0x95F8D0
    CallAt(c, 0x00320170, 0x003216BF);  // 003216BA call 0x00320170
    c.edi = Pop(c);  // 003216BF pop edi
    c.esi = Pop(c);  // 003216C0 pop esi
    c.ebp = Pop(c);  // 003216C1 pop ebp
    c.ebx = Pop(c);  // 003216C2 pop ebx
    c.ecx = Pop(c);  // 003216C3 pop ecx
    return Ret(c, 0x4);  // 003216C4 ret 0x04
loc_003216C7:
    c.eax = R32(c.esp + 0x10u);  // 003216C7 mov eax, [esp+0x10]
    c.eax = R32(c.eax + c.ebp * 4);  // 003216CB mov eax, [eax+ebp*4]
    c.edi = Pop(c);  // 003216CE pop edi
    c.esi = Pop(c);  // 003216CF pop esi
    c.ebp = Pop(c);  // 003216D0 pop ebp
    c.ebx = Pop(c);  // 003216D1 pop ebx
    c.ecx = Pop(c);  // 003216D2 pop ecx
    return Ret(c, 0x4);  // 003216D3 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00321650) { decomp::exact::Panel_FindPicture(ctx); }

// ---- from ui_small.cpp ----
// Small front-end functions: menu movie panels, pictures and quads, HUD compass and weapon name, chapter menu, dialogs,
// menu items and localized text.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// UIPicture_ResetQuads: each quad of a picture (ecx, +0x20 table, +0x28 count) has its positions copied from its source corners (+0x40.. to +0..)
void UIPicture_ResetQuads(X86Context& c) {
    c.eax = R32(c.ecx + 0x28u);  // 00316740 mov eax, [ecx+0x28]
    c.edx = 0u;  // 00316743 xor edx, edx
    if (int32_t(c.eax) == 0) goto loc_00316791;  // 00316747 jbe 0x00316791
    Push(c, c.esi);  // 00316749 push esi
    c.ebx = c.ebx;  // 0031674A lea ebx, [ebx]
loc_00316750:
    c.eax = R32(c.ecx + 0x20u);  // 00316750 mov eax, [ecx+0x20]
    c.eax = R32(c.eax + c.edx * 4);  // 00316753 mov eax, [eax+edx*4]
    c.esi = R32(c.eax + 0x40u);  // 00316756 mov esi, [eax+0x40]
    W32(c.eax, c.esi);  // 00316759 mov [eax], esi
    c.esi = R32(c.eax + 0x44u);  // 0031675B mov esi, [eax+0x44]
    W32(c.eax + 0x4u, c.esi);  // 0031675E mov [eax+0x04], esi
    c.esi = R32(c.eax + 0x54u);  // 00316761 mov esi, [eax+0x54]
    W32(c.eax + 0xCu, c.esi);  // 00316764 mov [eax+0x0C], esi
    c.esi = R32(c.eax + 0x58u);  // 00316767 mov esi, [eax+0x58]
    W32(c.eax + 0x10u, c.esi);  // 0031676A mov [eax+0x10], esi
    c.esi = R32(c.eax + 0x68u);  // 0031676D mov esi, [eax+0x68]
    W32(c.eax + 0x18u, c.esi);  // 00316770 mov [eax+0x18], esi
    c.esi = R32(c.eax + 0x6Cu);  // 00316773 mov esi, [eax+0x6C]
    W32(c.eax + 0x1Cu, c.esi);  // 00316776 mov [eax+0x1C], esi
    c.esi = R32(c.eax + 0x7Cu);  // 00316779 mov esi, [eax+0x7C]
    W32(c.eax + 0x24u, c.esi);  // 0031677C mov [eax+0x24], esi
    c.esi = R32(c.eax + 0x80u);  // 0031677F mov esi, [eax+0x80]
    W32(c.eax + 0x28u, c.esi);  // 00316785 mov [eax+0x28], esi
    c.eax = R32(c.ecx + 0x28u);  // 00316788 mov eax, [ecx+0x28]
    c.edx = c.edx + 1u;  // 0031678B inc edx
    if (c.edx < c.eax) goto loc_00316750;  // 0031678E jb 0x00316750
    c.esi = Pop(c);  // 00316790 pop esi
loc_00316791:
    return Ret(c);  // 00316791 ret
}

// UIPicture_MoveBy: every vertex of each quad of a picture moved by the x and y given (0x5df30), the picture's position (+0x14, +0x18) and its child's (+0x2c) moved with it (ret 8)
void UIPicture_MoveBy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00316880 push ecx
    Push(c, c.ebp);  // 00316881 push ebp
    c.ebp = c.ecx;  // 00316882 mov ebp, ecx
    c.eax = R32(c.ebp + 0x28u);  // 00316884 mov eax, [ebp+0x28]
    ua = c.eax;
    W32(c.esp + 0x4u, 0x0u);  // 00316889 mov dword ptr [esp+0x04], 0x00
    if (int32_t(ua) == 0) goto loc_003168F9;  // 00316891 jbe 0x003168F9
    Push(c, c.ebx);  // 00316893 push ebx
    Push(c, c.esi);  // 00316894 push esi
    Push(c, c.edi);  // 00316895 push edi
loc_00316896:
    c.eax = R32(c.ebp + 0x20u);  // 00316896 mov eax, [ebp+0x20]
    c.ecx = R32(c.esp + 0x10u);  // 00316899 mov ecx, [esp+0x10]
    c.ebx = R32(c.eax + c.ecx * 4);  // 0031689D mov ebx, [eax+ecx*4]
    c.esi = 0u;  // 003168A0 xor esi, esi
    c.ebx = c.ebx + 0x40u;  // 003168A2 add ebx, 0x40
    c.edi = c.ebx;  // 003168A5 mov edi, ebx
    goto loc_003168B0;  // 003168A7 jmp 0x003168B0
loc_003168B0:
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 003168B0 movss xmm0, dword ptr [edi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x1Cu);  // 003168B5 addss xmm0, [esp+0x1C]
    c.esp = c.esp - 0x8u;  // 003168BB sub esp, 0x08
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 003168BE movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.edi));  // 003168C4 movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x20u);  // 003168C8 addss xmm0, [esp+0x20]
    W32(c.esp, c.xmm[0].u[0]);  // 003168CE movss [esp], xmm0
    Push(c, c.esi);  // 003168D3 push esi
    Push(c, c.ebx);  // 003168D4 push ebx
    CallAt(c, 0x0005DF30, 0x003168DA);  // 003168D5 call 0x0005DF30
    c.esp = c.esp + 0x10u;  // 003168DA add esp, 0x10
    c.esi = c.esi + 1u;  // 003168DD inc esi
    c.edi = c.edi + 0x14u;  // 003168DE add edi, 0x14
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_003168B0;  // 003168E4 jl 0x003168B0
    c.eax = R32(c.esp + 0x10u);  // 003168E6 mov eax, [esp+0x10]
    c.ecx = R32(c.ebp + 0x28u);  // 003168EA mov ecx, [ebp+0x28]
    c.eax = c.eax + 1u;  // 003168ED inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 003168F0 mov [esp+0x10], eax
    if (ua < ub) goto loc_00316896;  // 003168F4 jb 0x00316896
    c.edi = Pop(c);  // 003168F6 pop edi
    c.esi = Pop(c);  // 003168F7 pop esi
    c.ebx = Pop(c);  // 003168F8 pop ebx
loc_003168F9:
    LoadSS(c, 0, R32(c.ebp + 0x14u));  // 003168F9 movss xmm0, dword ptr [ebp+0x14]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 003168FE movss xmm1, dword ptr [esp+0x0C]
    LoadSS(c, 2, R32(c.ebp + 0x18u));  // 00316904 movss xmm2, dword ptr [ebp+0x18]
    c.eax = R32(c.ebp + 0x2Cu);  // 00316909 mov eax, [ebp+0x2C]
    ua = c.eax;
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0031690E addss xmm0, xmm1
    W32(c.ebp + 0x14u, c.xmm[0].u[0]);  // 00316912 movss [ebp+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00316917 movss xmm0, dword ptr [esp+0x10]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 0031691D addss xmm2, xmm0
    W32(c.ebp + 0x18u, c.xmm[2].u[0]);  // 00316921 movss [ebp+0x18], xmm2
    if (ua != 0) {  // 00316926 jz 0x00316941
        LoadSS(c, 2, R32(c.eax));  // 00316928 movss xmm2, dword ptr [eax]
        c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];  // 0031692C addss xmm2, xmm1
        W32(c.eax, c.xmm[2].u[0]);  // 00316930 movss [eax], xmm2
        c.ebp = R32(c.ebp + 0x2Cu);  // 00316934 mov ebp, [ebp+0x2C]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebp + 0x4u);  // 00316937 addss xmm0, [ebp+0x04]
        W32(c.ebp + 0x4u, c.xmm[0].u[0]);  // 0031693C movss [ebp+0x04], xmm0
    }
    c.ebp = Pop(c);  // 00316941 pop ebp
    c.ecx = Pop(c);  // 00316942 pop ecx
    return Ret(c, 0x8);  // 00316943 ret 0x08
}

// UIPicture_Rotate: each quad of a picture rotated (0x5dfb0) about the point given by the angle (relative to +0x30 when asked), the new angle kept (ret 0x10)
void UIPicture_Rotate(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x10u)));  // 00316CE0 mov al, byte ptr [esp+0x10]
    ua = (c.eax & 0xFF);
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00316CE6 movss xmm0, dword ptr [esp+0x0C]
    Push(c, c.esi);  // 00316CEC push esi
    Push(c, c.edi);  // 00316CED push edi
    c.edi = c.ecx;  // 00316CEE mov edi, ecx
    if (ua != 0) {  // 00316CF0 jz 0x00316CFF
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x30u);  // 00316CF2 subss xmm0, [edi+0x30]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00316CF7 movss [esp+0x18], xmm0
        goto loc_00316D05;  // 00316CFD jmp 0x00316D05
    }
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00316CFF movss [esp+0x18], xmm0
loc_00316D05:
    c.eax = R32(c.edi + 0x28u);  // 00316D05 mov eax, [edi+0x28]
    c.esi = 0u;  // 00316D08 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_00316D49;  // 00316D0C jbe 0x00316D49
    Push(c, c.ebx);  // 00316D0E push ebx
    c.ebx = R32(c.esp + 0x14u);  // 00316D0F mov ebx, [esp+0x14]
    Push(c, c.ebp);  // 00316D13 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 00316D14 mov ebp, [esp+0x14]
    goto loc_00316D20;  // 00316D18 jmp 0x00316D20
loc_00316D20:
    c.eax = R32(c.esp + 0x20u);  // 00316D20 mov eax, [esp+0x20]
    c.ecx = R32(c.edi + 0x20u);  // 00316D24 mov ecx, [edi+0x20]
    c.edx = R32(c.ecx + c.esi * 4);  // 00316D27 mov edx, [ecx+esi*4]
    Push(c, c.eax);  // 00316D2A push eax
    Push(c, c.ebx);  // 00316D2B push ebx
    c.edx = c.edx + 0x40u;  // 00316D2C add edx, 0x40
    Push(c, c.ebp);  // 00316D2F push ebp
    Push(c, c.edx);  // 00316D30 push edx
    CallAt(c, 0x0005DFB0, 0x00316D36);  // 00316D31 call 0x0005DFB0
    c.eax = R32(c.edi + 0x28u);  // 00316D36 mov eax, [edi+0x28]
    c.esp = c.esp + 0x10u;  // 00316D39 add esp, 0x10
    c.esi = c.esi + 1u;  // 00316D3C inc esi
    if (c.esi < c.eax) goto loc_00316D20;  // 00316D3F jb 0x00316D20
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00316D41 movss xmm0, dword ptr [esp+0x20]
    c.ebp = Pop(c);  // 00316D47 pop ebp
    c.ebx = Pop(c);  // 00316D48 pop ebx
loc_00316D49:
    LoadSS(c, 1, R32(c.edi + 0x30u));  // 00316D49 movss xmm1, dword ptr [edi+0x30]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00316D4E addss xmm1, xmm0
    W32(c.edi + 0x30u, c.xmm[1].u[0]);  // 00316D52 movss [edi+0x30], xmm1
    c.edi = Pop(c);  // 00316D57 pop edi
    c.esi = Pop(c);  // 00316D58 pop esi
    return Ret(c, 0x10);  // 00316D59 ret 0x10
}

// UIQuad_Setup: a quad's four vertices set from the positions, texture coordinates and colours given (0x5df30, 0x5df60, 0x5df90, colours turned from ARGB to ABGR), its texture (0x5df20) and flags 0xc2 (0x5de30) set; the alpha of each kept as a float (ret 0xc)
void UIQuad_Setup(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 003173E0 sub esp, 0x10
    c.edx = R32(c.esp + 0x14u);  // 003173E3 mov edx, [esp+0x14]
    Push(c, c.ebx);  // 003173E7 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 003173E8 mov ebx, [esp+0x18]
    Push(c, c.ebp);  // 003173EC push ebp
    Push(c, c.esi);  // 003173ED push esi
    Push(c, c.edi);  // 003173EE push edi
    c.edi = c.ecx;  // 003173EF mov edi, ecx
    c.ecx = c.eax + 0x30u;  // 003173F1 lea ecx, [eax+0x30]
    W32(c.esp + 0x10u, c.ecx);  // 003173F4 mov [esp+0x10], ecx
    c.ecx = c.edi;  // 003173F8 mov ecx, edi
    c.ecx = c.ecx - c.edx;  // 003173FA sub ecx, edx
    c.esi = 0u;  // 003173FC xor esi, esi
    c.ebp = c.eax + 0x40u;  // 003173FE lea ebp, [eax+0x40]
    c.ebx = c.ebx + 0x4u;  // 00317401 add ebx, 0x04
    c.eax = c.eax - c.edi;  // 00317404 sub eax, edi
    W32(c.esp + 0x14u, c.ecx);  // 00317406 mov [esp+0x14], ecx
    W32(c.esp + 0x24u, c.eax);  // 0031740A mov [esp+0x24], eax
    goto loc_00317420;  // 0031740E jmp 0x00317420
loc_00317410:
    c.eax = R32(c.esp + 0x24u);  // 00317410 mov eax, [esp+0x24]
    goto loc_00317420;  // 00317414 jmp 0x00317420
loc_00317420:
    c.edx = R32(c.esp + 0x28u);  // 00317420 mov edx, [esp+0x28]
    c.ecx = uint32_t(R8(c.edx + c.esi * 4 + 0x3u));  // 00317424 movzx ecx, byte ptr [edx+esi*4+0x03]
    c.edx = R32(c.esp + 0x10u);  // 00317429 mov edx, [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0031742D cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB30u);  // 00317431 mulss xmm0, [0x0083EB30]
    W32(c.edx, c.xmm[0].u[0]);  // 00317439 movss [edx], xmm0
    c.eax = c.eax + c.edi;  // 0031743D add eax, edi
    c.ecx = c.edi;  // 0031743F mov ecx, edi
    c.edx = R32(c.ecx);  // 00317441 mov edx, [ecx]
    W32(c.eax, c.edx);  // 00317443 mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 00317445 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00317448 mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 0031744B mov ecx, [ecx+0x08]
    c.edx = R32(c.esp + 0x14u);  // 0031744E mov edx, [esp+0x14]
    W32(c.eax + 0x8u, c.ecx);  // 00317452 mov [eax+0x08], ecx
    c.eax = R32(c.edx + c.ebx * 1);  // 00317455 mov eax, [edx+ebx*1]
    c.ecx = R32(c.edi);  // 00317458 mov ecx, [edi]
    Push(c, c.eax);  // 0031745A push eax
    Push(c, c.ecx);  // 0031745B push ecx
    Push(c, c.esi);  // 0031745C push esi
    Push(c, c.ebp);  // 0031745D push ebp
    CallAt(c, 0x0005DF30, 0x00317463);  // 0031745E call 0x0005DF30
    c.edx = R32(c.ebx);  // 00317463 mov edx, [ebx]
    c.eax = R32(c.ebx - 0x4u);  // 00317465 mov eax, [ebx-0x04]
    Push(c, c.edx);  // 00317468 push edx
    Push(c, c.eax);  // 00317469 push eax
    Push(c, c.esi);  // 0031746A push esi
    Push(c, c.ebp);  // 0031746B push ebp
    CallAt(c, 0x0005DF60, 0x00317471);  // 0031746C call 0x0005DF60
    c.ecx = R32(c.esp + 0x48u);  // 00317471 mov ecx, [esp+0x48]
    c.eax = R32(c.ecx + c.esi * 4);  // 00317475 mov eax, [ecx+esi*4]
    c.ecx = c.eax;  // 00317478 mov ecx, eax
    c.ecx = c.ecx >> 16u;  // 0031747A shr ecx, 0x10
    c.edx = ((c.ecx >> 8) & 0xFF);  // 0031747D movzx edx, ch
    c.edx = c.edx << 8u;  // 00317480 shl edx, 0x08
    c.ecx = (c.ecx & 0xFF);  // 00317483 movzx ecx, cl
    c.edx = c.edx | c.ecx;  // 00317486 or edx, ecx
    c.ecx = ((c.eax >> 8) & 0xFF);  // 00317488 movzx ecx, ah
    c.edx = c.edx << 8u;  // 0031748B shl edx, 0x08
    W32(c.esp + 0x38u, c.eax);  // 0031748E mov [esp+0x38], eax
    c.edx = c.edx | c.ecx;  // 00317492 or edx, ecx
    c.eax = (c.eax & 0xFF);  // 00317494 movzx eax, al
    c.edx = c.edx << 8u;  // 00317497 shl edx, 0x08
    c.edx = c.edx | c.eax;  // 0031749A or edx, eax
    Push(c, c.edx);  // 0031749C push edx
    Push(c, c.esi);  // 0031749D push esi
    Push(c, c.ebp);  // 0031749E push ebp
    CallAt(c, 0x0005DF90, 0x003174A4);  // 0031749F call 0x0005DF90
    c.ecx = R32(c.esp + 0x3Cu);  // 003174A4 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x2Cu;  // 003174A8 add esp, 0x2C
    c.esi = c.esi + 1u;  // 003174AB inc esi
    c.ecx = c.ecx + 0x4u;  // 003174AC add ecx, 0x04
    c.edi = c.edi + 0xCu;  // 003174AF add edi, 0x0C
    c.ebx = c.ebx + 0xCu;  // 003174B2 add ebx, 0x0C
    ua = c.esi; ub = 0x4u;
    W32(c.esp + 0x10u, c.ecx);  // 003174B8 mov [esp+0x10], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_00317410;  // 003174BC jl 0x00317410
    c.ecx = R32(c.esp + 0x2Cu);  // 003174C2 mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 003174C6 push ecx
    Push(c, c.ebp);  // 003174C7 push ebp
    CallAt(c, 0x0005DF20, 0x003174CD);  // 003174C8 call 0x0005DF20
    Push(c, 0xC2u);  // 003174CD push 0xC2
    Push(c, c.ebp);  // 003174D2 push ebp
    CallAt(c, 0x0005DE30, 0x003174D8);  // 003174D3 call 0x0005DE30
    c.esp = c.esp + 0x10u;  // 003174D8 add esp, 0x10
    c.edi = Pop(c);  // 003174DB pop edi
    c.esi = Pop(c);  // 003174DC pop esi
    c.ebp = Pop(c);  // 003174DD pop ebp
    c.ebx = Pop(c);  // 003174DE pop ebx
    c.esp = c.esp + 0x10u;  // 003174DF add esp, 0x10
    return Ret(c, 0xC);  // 003174E2 ret 0x0C
}

// ChapterMenu_Draw: the chapter menu drawn: its background (0x5e270), panels (0x310010) and buttons (+0x3c methods) as its flags allow, then the menu (0x314c30)
void ChapterMenu_Draw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.edi);  // 0031B120 push edi
    c.edi = c.ecx;  // 0031B121 mov edi, ecx
    c.eax = R32(c.edi + 0x58u);  // 0031B123 mov eax, [edi+0x58]
    if (c.eax != 0x1u) {  // 0031B129 jz 0x0031B130
        if (c.eax != 0x2u) goto loc_0031B13C;  // 0031B12E jnz 0x0031B13C
    }
    c.eax = c.edi + 0x60u;  // 0031B130 lea eax, [edi+0x60]
    Push(c, c.eax);  // 0031B133 push eax
    CallAt(c, 0x0005E270, 0x0031B139);  // 0031B134 call 0x0005E270
    c.esp = c.esp + 0x4u;  // 0031B139 add esp, 0x04
loc_0031B13C:
    Push(c, c.esi);  // 0031B13C push esi
    c.esi = R32(c.edi + 0x34u);  // 0031B13D mov esi, [edi+0x34]
    if (c.esi != 0) {  // 0031B142 jz 0x0031B149
        CallAt(c, 0x00310010, 0x0031B149);  // 0031B144 call 0x00310010
    }
    ua = R32(c.edi + 0x58u); ub = 0x2u;
    c.esi = Pop(c);  // 0031B14D pop esi
    if (ua == ub) goto loc_0031B15E;  // 0031B14E jz 0x0031B15E
    c.eax = R32(c.edi + 0x38u);  // 0031B150 mov eax, [edi+0x38]
    if (c.eax == 0) goto loc_0031B15E;  // 0031B155 jz 0x0031B15E
    c.ecx = c.eax;  // 0031B157 mov ecx, eax
    c.edx = R32(c.ecx);  // 0031B159 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x3Cu), 0x0031B15E);  // 0031B15B call [edx+0x3C]
loc_0031B15E:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x54u)));  // 0031B15E mov al, byte ptr [edi+0x54]
    if ((c.eax & 0xFF) == 0) goto loc_0031B173;  // 0031B163 jz 0x0031B173
    c.eax = R32(c.edi + 0x3Cu);  // 0031B165 mov eax, [edi+0x3C]
    if (c.eax == 0) goto loc_0031B173;  // 0031B16A jz 0x0031B173
    c.ecx = c.eax;  // 0031B16C mov ecx, eax
    c.eax = R32(c.ecx);  // 0031B16E mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x3Cu), 0x0031B173);  // 0031B170 call [eax+0x3C]
loc_0031B173:
    c.eax = R32(c.edi + 0x4Cu);  // 0031B173 mov eax, [edi+0x4C]
    if (c.eax != 0) {  // 0031B178 jz 0x0031B181
        c.ecx = c.eax;  // 0031B17A mov ecx, eax
        c.edx = R32(c.ecx);  // 0031B17C mov edx, [ecx]
        CallAt(c, R32(c.edx + 0x3Cu), 0x0031B181);  // 0031B17E call [edx+0x3C]
    }
    c.ecx = c.edi;  // 0031B181 mov ecx, edi
    c.edi = Pop(c);  // 0031B183 pop edi
    return Jump(c, 0x00314C30);  // 0031B184 jmp 0x00314C30
}

// UIPicture_SetColor: each vertex of each quad of a picture given the colour (ARGB turned to ABGR, 0x5df90) (ret 4)
void UIPicture_SetColor(X86Context& c) {
    Push(c, c.ebx);  // 003219D0 push ebx
    Push(c, c.ebp);  // 003219D1 push ebp
    c.ebp = c.ecx;  // 003219D2 mov ebp, ecx
    c.eax = R32(c.ebp + 0x28u);  // 003219D4 mov eax, [ebp+0x28]
    c.ebx = 0u;  // 003219D7 xor ebx, ebx
    if (int32_t(c.eax) == 0) goto loc_00321A36;  // 003219DB jbe 0x00321A36
    c.eax = R32(c.esp + 0xCu);  // 003219DD mov eax, [esp+0x0C]
    Push(c, c.esi);  // 003219E1 push esi
    Push(c, c.edi);  // 003219E2 push edi
    c.edi = R32(c.esp + 0x14u);  // 003219E3 mov edi, [esp+0x14]
    c.edi = c.edi >> 24u;  // 003219E7 shr edi, 0x18
    c.eax = c.eax >> 16u;  // 003219EA shr eax, 0x10
    c.edi = c.edi << 8u;  // 003219ED shl edi, 0x08
    c.eax = (c.eax & 0xFF);  // 003219F0 movzx eax, al
    c.edi = c.edi | c.eax;  // 003219F3 or edi, eax
    c.eax = R32(c.esp + 0x14u);  // 003219F5 mov eax, [esp+0x14]
    c.edi = c.edi << 8u;  // 003219F9 shl edi, 0x08
    c.ecx = ((c.eax >> 8) & 0xFF);  // 003219FC movzx ecx, ah
    c.edi = c.edi | c.ecx;  // 003219FF or edi, ecx
    c.edx = (c.eax & 0xFF);  // 00321A01 movzx edx, al
    c.edi = c.edi << 8u;  // 00321A04 shl edi, 0x08
    c.edi = c.edi | c.edx;  // 00321A07 or edi, edx
    c.esp = c.esp;  // 00321A09 lea esp, [esp]
loc_00321A10:
    c.esi = 0u;  // 00321A10 xor esi, esi
loc_00321A12:
    c.eax = R32(c.ebp + 0x20u);  // 00321A12 mov eax, [ebp+0x20]
    c.ecx = R32(c.eax + c.ebx * 4);  // 00321A15 mov ecx, [eax+ebx*4]
    Push(c, c.edi);  // 00321A18 push edi
    c.ecx = c.ecx + 0x40u;  // 00321A19 add ecx, 0x40
    Push(c, c.esi);  // 00321A1C push esi
    Push(c, c.ecx);  // 00321A1D push ecx
    CallAt(c, 0x0005DF90, 0x00321A23);  // 00321A1E call 0x0005DF90
    c.esp = c.esp + 0xCu;  // 00321A23 add esp, 0x0C
    c.esi = c.esi + 1u;  // 00321A26 inc esi
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_00321A12;  // 00321A2A jl 0x00321A12
    c.eax = R32(c.ebp + 0x28u);  // 00321A2C mov eax, [ebp+0x28]
    c.ebx = c.ebx + 1u;  // 00321A2F inc ebx
    if (c.ebx < c.eax) goto loc_00321A10;  // 00321A32 jb 0x00321A10
    c.edi = Pop(c);  // 00321A34 pop edi
    c.esi = Pop(c);  // 00321A35 pop esi
loc_00321A36:
    c.ebp = Pop(c);  // 00321A36 pop ebp
    c.ebx = Pop(c);  // 00321A37 pop ebx
    return Ret(c, 0x4);  // 00321A38 ret 0x04
}

// UIText_SetWrappedText: a text object's string split at its line breaks (0x82d288) into lines laid out in turn (0x320f20), the count kept (+0x78, at most +0x7c), the text set and the lines laid out (0x3202e0) (ret 4)
void UIText_SetWrappedText(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x108u;  // 0032B830 sub esp, 0x108
    Push(c, c.esi);  // 0032B836 push esi
    Push(c, c.edi);  // 0032B837 push edi
    c.edi = c.ecx;  // 0032B838 mov edi, ecx
    c.ecx = R32(c.esp + 0x114u);  // 0032B83A mov ecx, [esp+0x114]
    c.eax = R32(c.edi);  // 0032B841 mov eax, [edi]
    Push(c, c.ecx);  // 0032B843 push ecx
    c.ecx = c.edi;  // 0032B844 mov ecx, edi
    CallAt(c, R32(c.eax + 0x134u), 0x0032B84C);  // 0032B846 call [eax+0x134]
    c.ecx = c.eax;  // 0032B84C mov ecx, eax
    W32(c.esp + 0x114u, c.eax);  // 0032B84E mov [esp+0x114], eax
    c.esi = c.ecx + 0x1u;  // 0032B855 lea esi, [ecx+0x01]
loc_0032B858:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 0032B858 mov dl, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 0032B85A inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_0032B858;  // 0032B85D jnz 0x0032B858
    Push(c, c.ebx);  // 0032B85F push ebx
    Push(c, c.ebp);  // 0032B860 push ebp
    c.ecx = c.ecx - c.esi;  // 0032B861 sub ecx, esi
    c.ebp = 0u;  // 0032B863 xor ebp, ebp
    c.edx = 0u;  // 0032B865 xor edx, edx
    ua = c.ecx; ub = c.ebp;
    c.esi = 0x1u;  // 0032B869 mov esi, 0x01
    if (int32_t(ua) <= int32_t(ub)) goto loc_0032B87C;  // 0032B86E jle 0x0032B87C
loc_0032B870:
    if (uint32_t(R8(c.edx + c.eax * 1)) == 0xAu) {  // 0032B874 jnz 0x0032B877
        c.esi = c.esi + 1u;  // 0032B876 inc esi
    }
    c.edx = c.edx + 1u;  // 0032B877 inc edx
    if (int32_t(c.edx) < int32_t(c.ecx)) goto loc_0032B870;  // 0032B87A jl 0x0032B870
loc_0032B87C:
    c.ecx = R32(c.edi + 0x7Cu);  // 0032B87C mov ecx, [edi+0x7C]
    c.edx = c.esi - 0x1u;  // 0032B87F lea edx, [esi-0x01]
    if (int32_t(c.edx) < int32_t(c.ecx)) {  // 0032B884 jnl 0x0032B88B
        W32(c.edi + 0x78u, c.esi);  // 0032B886 mov [edi+0x78], esi
        goto loc_0032B88E;  // 0032B889 jmp 0x0032B88E
    }
    W32(c.edi + 0x78u, c.ecx);  // 0032B88B mov [edi+0x78], ecx
loc_0032B88E:
    ua = R32(c.edi + 0x78u); ub = c.ebp;
    W32(c.esp + 0x14u, c.ebp);  // 0032B891 mov [esp+0x14], ebp
    if (int32_t(ua) <= int32_t(ub)) goto loc_0032B904;  // 0032B895 jle 0x0032B904
    W32(c.esp + 0x10u, c.ebp);  // 0032B897 mov [esp+0x10], ebp
    goto loc_0032B8A4;  // 0032B89B jmp 0x0032B8A4
loc_0032B89D:
    c.eax = R32(c.esp + 0x11Cu);  // 0032B89D mov eax, [esp+0x11C]
loc_0032B8A4:
    c.ebx = c.eax + c.ebp * 1;  // 0032B8A4 lea ebx, [eax+ebp*1]
    Push(c, 0x82D288u);  // 0032B8A7 push 0x82D288
    Push(c, c.ebx);  // 0032B8AC push ebx
    CallAt(c, 0x001EF010, 0x0032B8B2);  // 0032B8AD call 0x001EF010
    c.esi = c.eax;  // 0032B8B2 mov esi, eax
    Push(c, c.esi);  // 0032B8B4 push esi
    c.eax = c.esp + 0x24u;  // 0032B8B5 lea eax, [esp+0x24]
    Push(c, c.ebx);  // 0032B8B9 push ebx
    Push(c, c.eax);  // 0032B8BA push eax
    CallAt(c, 0x001EED80, 0x0032B8C0);  // 0032B8BB call 0x001EED80
    c.ecx = R32(c.edi + 0x64u);  // 0032B8C0 mov ecx, [edi+0x64]
    c.edx = R32(c.edi + 0x38u);  // 0032B8C3 mov edx, [edi+0x38]
    c.eax = R32(c.edi + 0x18u);  // 0032B8C6 mov eax, [edi+0x18]
    c.ebx = R32(c.esp + 0x24u);  // 0032B8C9 mov ebx, [esp+0x24]
    c.esp = c.esp + 0x14u;  // 0032B8CD add esp, 0x14
    Push(c, c.ecx);  // 0032B8D0 push ecx
    W8(c.esp + c.esi * 1 + 0x1Cu, uint8_t(0x0u));  // 0032B8D1 mov byte ptr [esp+esi*1+0x1C], 0x00
    c.ebp = c.esi + c.ebp * 1 + 0x1u;  // 0032B8D6 lea ebp, [esi+ebp*1+0x01]
    c.esi = R32(c.edi + 0x80u);  // 0032B8DA mov esi, [edi+0x80]
    Push(c, c.edx);  // 0032B8E0 push edx
    Push(c, c.eax);  // 0032B8E1 push eax
    c.esi = c.esi + c.ebx;  // 0032B8E2 add esi, ebx
    c.eax = c.esp + 0x24u;  // 0032B8E4 lea eax, [esp+0x24]
    CallAt(c, 0x00320F20, 0x0032B8ED);  // 0032B8E8 call 0x00320F20
    c.eax = R32(c.esp + 0x14u);  // 0032B8ED mov eax, [esp+0x14]
    c.ecx = R32(c.edi + 0x78u);  // 0032B8F1 mov ecx, [edi+0x78]
    c.eax = c.eax + 1u;  // 0032B8F4 inc eax
    c.ebx = c.ebx + 0x20u;  // 0032B8F5 add ebx, 0x20
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x14u, c.eax);  // 0032B8FA mov [esp+0x14], eax
    W32(c.esp + 0x10u, c.ebx);  // 0032B8FE mov [esp+0x10], ebx
    if (int32_t(ua) < int32_t(ub)) goto loc_0032B89D;  // 0032B902 jl 0x0032B89D
loc_0032B904:
    c.eax = R32(c.edi + 0x80u);  // 0032B904 mov eax, [edi+0x80]
    c.eax = c.eax + 0x14u;  // 0032B90A add eax, 0x14
    c.eax = R32(c.eax);  // 0032B90D mov eax, [eax]
    ua = c.eax;
    c.ebp = Pop(c);  // 0032B911 pop ebp
    c.ebx = Pop(c);  // 0032B912 pop ebx
    if (ua != 0) {  // 0032B913 jz 0x0032B91A
        c.eax = c.eax + 0x6u;  // 0032B915 add eax, 0x06
        goto loc_0032B91C;  // 0032B918 jmp 0x0032B91C
    }
    c.eax = 0u;  // 0032B91A xor eax, eax
loc_0032B91C:
    Push(c, c.eax);  // 0032B91C push eax
    c.ecx = c.edi + 0x1Cu;  // 0032B91D lea ecx, [edi+0x1C]
    CallAt(c, 0x0011DD20, 0x0032B925);  // 0032B920 call 0x0011DD20
    c.esi = c.edi;  // 0032B925 mov esi, edi
    CallAt(c, 0x003202E0, 0x0032B92C);  // 0032B927 call 0x003202E0
    c.edi = Pop(c);  // 0032B92C pop edi
    c.esi = Pop(c);  // 0032B92D pop esi
    c.esp = c.esp + 0x108u;  // 0032B92E add esp, 0x108
    return Ret(c, 0x4);  // 0032B934 ret 0x04
}

// UIPicture_AddQuad: a quad (0xa8 bytes) added to a picture: set up (0x3173e0) from the positions and colours given, pushed on the picture's list, and the picture's centre (+0x14) set halfway between its bounds (ret 0x14)
void UIPicture_AddQuad(X86Context& c) {
    c.esp = c.esp - 0x48u;  // 0032CBA0 sub esp, 0x48
    c.edx = R32(c.esp + 0x58u);  // 0032CBA3 mov edx, [esp+0x58]
    Push(c, c.esi);  // 0032CBA7 push esi
    Push(c, c.edi);  // 0032CBA8 push edi
    c.edi = c.ecx;  // 0032CBA9 mov edi, ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 0032CBAB mov ecx, [esp+0x5C]
    c.eax = R32(c.edi);  // 0032CBAF mov eax, [edi]
    Push(c, c.ecx);  // 0032CBB1 push ecx
    Push(c, c.edx);  // 0032CBB2 push edx
    c.ecx = c.edi;  // 0032CBB3 mov ecx, edi
    CallAt(c, R32(c.eax + 0x1Cu), 0x0032CBB8);  // 0032CBB5 call [eax+0x1C]
    c.xmm[0] = X86Xmm{};  // 0032CBB8 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB20u));  // 0032CBBB movss xmm1, dword ptr [0x0083EB20]
    Push(c, 0xA8u);  // 0032CBC3 push 0xA8
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0032CBC8 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0032CBCE movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0032CBD4 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0032CBDA movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0032CBE0 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0032CBE6 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0032CBEC movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0032CBF2 movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0032CBF8 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0032CBFE movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 0032CC04 movss [esp+0x4C], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0032CC0A movss [esp+0x50], xmm0
    CallAt(c, 0x00042C10, 0x0032CC15);  // 0032CC10 call 0x00042C10
    c.esi = c.eax;  // 0032CC15 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0032CC17 add esp, 0x04
    if (c.esi != 0) {  // 0032CC1C jz 0x0032CC7E
        LoadSS(c, 0, R32(0x922EB8u));  // 0032CC1E movss xmm0, dword ptr [0x00922EB8]
        c.eax = c.esi + 0xCu;  // 0032CC26 lea eax, [esi+0x0C]
        W32(c.esi, c.xmm[0].u[0]);  // 0032CC29 movss [esi], xmm0
        W32(c.eax, c.xmm[0].u[0]);  // 0032CC2D movss [eax], xmm0
        W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 0032CC31 movss [esi+0x04], xmm0
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0032CC36 movss [eax+0x04], xmm0
        W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 0032CC3B movss [esi+0x08], xmm0
        W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0032CC40 movss [eax+0x08], xmm0
        c.eax = c.eax + 0xCu;  // 0032CC45 add eax, 0x0C
        W32(c.eax, c.xmm[0].u[0]);  // 0032CC48 movss [eax], xmm0
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0032CC4C movss [eax+0x04], xmm0
        W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0032CC51 movss [eax+0x08], xmm0
        c.eax = c.eax + 0xCu;  // 0032CC56 add eax, 0x0C
        W32(c.eax, c.xmm[0].u[0]);  // 0032CC59 movss [eax], xmm0
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0032CC5D movss [eax+0x04], xmm0
        W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0032CC62 movss [eax+0x08], xmm0
        c.eax = c.esi + 0x40u;  // 0032CC67 lea eax, [esi+0x40]
        Push(c, c.eax);  // 0032CC6A push eax
        CallAt(c, 0x0005DDB0, 0x0032CC70);  // 0032CC6B call 0x0005DDB0
        c.esp = c.esp + 0x4u;  // 0032CC70 add esp, 0x04
        W8(c.esi + 0xA4u, uint8_t(0x1u));  // 0032CC73 mov byte ptr [esi+0xA4], 0x01
        c.eax = c.esi;  // 0032CC7A mov eax, esi
        goto loc_0032CC80;  // 0032CC7C jmp 0x0032CC80
    }
    c.eax = 0u;  // 0032CC7E xor eax, eax
loc_0032CC80:
    c.ecx = R32(c.edi + 0x8u);  // 0032CC80 mov ecx, [edi+0x08]
    c.edx = R32(c.esp + 0x58u);  // 0032CC83 mov edx, [esp+0x58]
    Push(c, c.ecx);  // 0032CC87 push ecx
    Push(c, c.edx);  // 0032CC88 push edx
    c.ecx = c.esp + 0x28u;  // 0032CC89 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0032CC8D push ecx
    c.ecx = R32(c.esp + 0x60u);  // 0032CC8E mov ecx, [esp+0x60]
    W32(c.esp + 0x68u, c.eax);  // 0032CC92 mov [esp+0x68], eax
    CallAt(c, 0x003173E0, 0x0032CC9B);  // 0032CC96 call 0x003173E0
    c.edx = c.esp + 0x5Cu;  // 0032CC9B lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0032CC9F push edx
    c.esi = c.edi + 0x20u;  // 0032CCA0 lea esi, [edi+0x20]
    CallAt(c, 0x000138C0, 0x0032CCA8);  // 0032CCA3 call 0x000138C0
    c.esi = R32(c.esp + 0x64u);  // 0032CCA8 mov esi, [esp+0x64]
    if (c.esi == 0) goto loc_0032CCC4;  // 0032CCAE jz 0x0032CCC4
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_0032CCC4;  // 0032CCB3 jz 0x0032CCC4
    Push(c, c.ebx);  // 0032CCB5 push ebx
    c.ebx = R32(c.edi);  // 0032CCB6 mov ebx, [edi]
    CallAt(c, 0x00322B30, 0x0032CCBD);  // 0032CCB8 call 0x00322B30
    Push(c, c.eax);  // 0032CCBD push eax
    c.ecx = c.edi;  // 0032CCBE mov ecx, edi
    CallAt(c, R32(c.ebx + 0x68u), 0x0032CCC3);  // 0032CCC0 call [ebx+0x68]
    c.ebx = Pop(c);  // 0032CCC3 pop ebx
loc_0032CCC4:
    c.eax = c.esp + 0x8u;  // 0032CCC4 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0032CCC8 push eax
    c.eax = c.edi;  // 0032CCC9 mov eax, edi
    CallAt(c, 0x0032C200, 0x0032CCD0);  // 0032CCCB call 0x0032C200
    c.ecx = c.esp + 0x14u;  // 0032CCD0 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0032CCD4 push ecx
    c.eax = c.edi;  // 0032CCD5 mov eax, edi
    CallAt(c, 0x0032C430, 0x0032CCDC);  // 0032CCD7 call 0x0032C430
    LoadSS(c, 0, R32(c.eax));  // 0032CCDC movss xmm0, dword ptr [eax]
    LoadSS(c, 4, R32(c.esp + 0x8u));  // 0032CCE0 movss xmm4, dword ptr [esp+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 0032CCE6 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 3, R32(0x83EB24u));  // 0032CCEB movss xmm3, dword ptr [0x0083EB24]
    LoadSS(c, 5, R32(c.esp + 0xCu));  // 0032CCF3 movss xmm5, dword ptr [esp+0x0C]
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 0032CCF9 movss xmm2, dword ptr [eax+0x08]
    LoadSS(c, 6, R32(c.esp + 0x10u));  // 0032CCFE movss xmm6, dword ptr [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 0032CD04 subss xmm0, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[5].f[0];  // 0032CD08 subss xmm1, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 0032CD0C mulss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 0032CD10 addss xmm0, xmm4
    c.edi = c.edi + 0x14u;  // 0032CD14 add edi, 0x14
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[6].f[0];  // 0032CD17 subss xmm2, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 0032CD1B mulss xmm1, xmm3
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0032CD1F movss [esp+0x08], xmm0
    c.edx = R32(c.esp + 0x8u);  // 0032CD25 mov edx, [esp+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[5].f[0];  // 0032CD29 addss xmm1, xmm5
    W32(c.edi, c.edx);  // 0032CD2D mov [edi], edx
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 0032CD2F mulss xmm2, xmm3
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0032CD33 movss [esp+0x0C], xmm1
    c.eax = R32(c.esp + 0xCu);  // 0032CD39 mov eax, [esp+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[6].f[0];  // 0032CD3D addss xmm2, xmm6
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0032CD41 movss [esp+0x10], xmm2
    c.ecx = R32(c.esp + 0x10u);  // 0032CD47 mov ecx, [esp+0x10]
    W32(c.edi + 0x4u, c.eax);  // 0032CD4B mov [edi+0x04], eax
    W32(c.edi + 0x8u, c.ecx);  // 0032CD4E mov [edi+0x08], ecx
    c.edi = Pop(c);  // 0032CD51 pop edi
    c.esi = Pop(c);  // 0032CD52 pop esi
    c.esp = c.esp + 0x48u;  // 0032CD53 add esp, 0x48
    return Ret(c, 0x14);  // 0032CD56 ret 0x14
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(00316740) { UIPicture_ResetQuads(ctx); }
DECOMP_FUNC(00316880) { UIPicture_MoveBy(ctx); }
DECOMP_FUNC(00316CE0) { UIPicture_Rotate(ctx); }
DECOMP_FUNC(003173E0) { UIQuad_Setup(ctx); }
DECOMP_FUNC(0031B120) { ChapterMenu_Draw(ctx); }
DECOMP_FUNC(003219D0) { UIPicture_SetColor(ctx); }
DECOMP_FUNC(0032B830) { UIText_SetWrappedText(ctx); }
DECOMP_FUNC(0032CBA0) { UIPicture_AddQuad(ctx); }

// ---- from ui_sounds.cpp ----
// The front end's sounds, decompiled: a menu's selection sound, its option item's, the keyboard's typing sound, the
// screen manager's screen change with its sound, and an effect's sound resumed.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A sound handle: its low 12 bits index the handle table 0x962860 (8 bytes each: the sound's entry, the generation),
// the bits above its generation. The sounds are played by SoundSystem_Play (0x2c30a0, ecx the sound system
// 0x95f4c4; the handle out, three words, the colour and position vectors, four -1.0) after the sound's id is looked up
// by name (0xc5810), the id in eax.
namespace decomp {
namespace {

constexpr uint32_t kSoundByName = 0x000C5810;  // the sound's id by its name (cdecl), -1 when none
constexpr uint32_t kPlay = 0x002C30A0;         // SoundSystem_Play (thiscall, ret 0x28)
constexpr uint32_t kMinusOne = 0xBF800000;     // -1.0f

}  // namespace
}  // namespace

namespace decomp::exact {
// UI_PlayTypeSound: the keyboard's typing sound (0x82b1b0) played; answers SoundSystem_Play's eax, or -1 without the
// sound
static void UI_PlayTypeSound(X86Context& c) {
    Push(c, c.ebp);  // 0032D660 push ebp
    c.ebp = c.esp;  // 0032D661 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0032D663 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 0032D666 sub esp, 0x28
    c.eax = R32(0x82E110u);  // 0032D669 mov eax, [0x0082E110]
    c.ecx = R32(0x82E114u);  // 0032D66E mov ecx, [0x0082E114]
    c.edx = R32(0x82E118u);  // 0032D674 mov edx, [0x0082E118]
    W32(c.esp + 0x8u, c.eax);  // 0032D67A mov [esp+0x08], eax
    c.eax = R32(0x82E11Cu);  // 0032D67E mov eax, [0x0082E11C]
    W32(c.esp + 0xCu, c.ecx);  // 0032D683 mov [esp+0x0C], ecx
    c.ecx = R32(0x82E290u);  // 0032D687 mov ecx, [0x0082E290]
    Push(c, c.esi);  // 0032D68D push esi
    Push(c, c.edi);  // 0032D68E push edi
    c.edi = R32(0x95F4C4u);  // 0032D68F mov edi, [0x0095F4C4]
    W32(c.esp + 0x18u, c.edx);  // 0032D695 mov [esp+0x18], edx
    c.edx = R32(0x82E294u);  // 0032D699 mov edx, [0x0082E294]
    W32(c.esp + 0x1Cu, c.eax);  // 0032D69F mov [esp+0x1C], eax
    c.eax = R32(0x82E298u);  // 0032D6A3 mov eax, [0x0082E298]
    W32(c.esp + 0x20u, c.ecx);  // 0032D6A8 mov [esp+0x20], ecx
    c.ecx = R32(0x82E29Cu);  // 0032D6AC mov ecx, [0x0082E29C]
    Push(c, 0x82B1B0u);  // 0032D6B2 push 0x82B1B0
    W32(c.esp + 0x28u, c.edx);  // 0032D6B7 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 0032D6BB mov [esp+0x2C], eax
    W32(c.esp + 0x30u, c.ecx);  // 0032D6BF mov [esp+0x30], ecx
    c.esi = 0u;  // 0032D6C3 xor esi, esi
    CallAt(c, 0x000C5810, 0x0032D6CA);  // 0032D6C5 call 0x000C5810
    c.esp = c.esp + 0x4u;  // 0032D6CA add esp, 0x04
    if (c.eax != 0xFFFFFFFFu) {  // 0032D6D0 jz 0x0032D6FF
        Push(c, 0xBF800000u);  // 0032D6D2 push 0xBF800000
        Push(c, 0xBF800000u);  // 0032D6D7 push 0xBF800000
        Push(c, 0xBF800000u);  // 0032D6DC push 0xBF800000
        Push(c, 0xBF800000u);  // 0032D6E1 push 0xBF800000
        c.edx = c.esp + 0x20u;  // 0032D6E6 lea edx, [esp+0x20]
        Push(c, c.edx);  // 0032D6EA push edx
        c.ecx = c.esp + 0x34u;  // 0032D6EB lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 0032D6EF push ecx
        Push(c, c.esi);  // 0032D6F0 push esi
        Push(c, c.esi);  // 0032D6F1 push esi
        Push(c, c.esi);  // 0032D6F2 push esi
        c.edx = c.esp + 0x30u;  // 0032D6F3 lea edx, [esp+0x30]
        Push(c, c.edx);  // 0032D6F7 push edx
        c.ecx = c.edi;  // 0032D6F8 mov ecx, edi
        CallAt(c, 0x002C30A0, 0x0032D6FF);  // 0032D6FA call 0x002C30A0
    }
    c.edi = Pop(c);  // 0032D6FF pop edi
    c.esi = Pop(c);  // 0032D700 pop esi
    c.esp = c.ebp;  // 0032D701 mov esp, ebp
    c.ebp = Pop(c);  // 0032D703 pop ebp
    return Ret(c);  // 0032D704 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0032D660) { decomp::exact::UI_PlayTypeSound(ctx); }

// ---- from a1_r25.cpp ----
// Agent 1, round 25: more of the game's script interface functions (the table filled at 0x309xxx, after those of
// scr_misc_api.cpp): entity links to tags, bad places, box and item spawns, rotations and moves along one axis,
// cached tag matrices, anim deltas and start origins, actor grenades, turrets, prone, melee, visibility and cover,
// doors' paths, sounds, radius damage, magic bullets and actor spawners.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
// Script strings hold a pointer to their rep, whose text starts at +6.
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Mission_IndexInCampaign (0030BD30): edx a mission record: eax the mission's place (+0x130 by its campaign +0x22) within its campaign's chapter, by the game's fixed ranges; 0 for campaigns 3 to 5
void Mission_IndexInCampaign(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow16(c.ecx, uint32_t(R16(c.edx + 0x22u)));  // 0030BD30 mov cx, word ptr [edx+0x22]
    ua = (c.ecx & 0xFFFF); ub = 0x3u;
    c.eax = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));  // 0030BD38 movsx eax, cx
    c.eax = R32(c.edx + c.eax * 4 + 0x130u);  // 0030BD3B mov eax, [edx+eax*4+0x130]
    if (ua == ub) goto loc_0030BE4E;  // 0030BD42 jz 0x0030BE4E
    if ((c.ecx & 0xFFFF) == 0x4u) goto loc_0030BE4E;  // 0030BD4C jz 0x0030BE4E
    if ((c.ecx & 0xFFFF) == 0x5u) goto loc_0030BE4E;  // 0030BD56 jz 0x0030BE4E
    if ((c.ecx & 0xFFFF) != 0) goto loc_0030BDAB;  // 0030BD5F jnz 0x0030BDAB
    if (int32_t(c.eax) >= int32_t(0x1u)) {  // 0030BD64 jl 0x0030BD6F
        if (int32_t(c.eax) <= int32_t(0x3u)) goto loc_0030BE50;  // 0030BD69 jle 0x0030BE50
    }
    if (int32_t(c.eax) < int32_t(0x4u)) goto loc_0030BD7D;  // 0030BD72 jl 0x0030BD7D
    if (int32_t(c.eax) > int32_t(0xBu)) goto loc_0030BD7D;  // 0030BD77 jnle 0x0030BD7D
    c.eax = c.eax + 0xFFFFFFFDu;  // 0030BD79 add eax, 0xFFFFFFFD
    return Ret(c);  // 0030BD7C ret
loc_0030BD7D:
    if (int32_t(c.eax) < int32_t(0xCu)) goto loc_0030BD8B;  // 0030BD80 jl 0x0030BD8B
    if (int32_t(c.eax) > int32_t(0x12u)) goto loc_0030BD8B;  // 0030BD85 jnle 0x0030BD8B
loc_0030BD87:
    c.eax = c.eax + 0xFFFFFFF5u;  // 0030BD87 add eax, 0xFFFFFFF5
    return Ret(c);  // 0030BD8A ret
loc_0030BD8B:
    if (int32_t(c.eax) < int32_t(0x13u)) goto loc_0030BD99;  // 0030BD8E jl 0x0030BD99
    if (int32_t(c.eax) > int32_t(0x1Au)) goto loc_0030BD99;  // 0030BD93 jnle 0x0030BD99
    c.eax = c.eax + 0xFFFFFFEEu;  // 0030BD95 add eax, 0xFFFFFFEE
    return Ret(c);  // 0030BD98 ret
loc_0030BD99:
    if (int32_t(c.eax) < int32_t(0x1Bu)) goto loc_0030BDA7;  // 0030BD9C jl 0x0030BDA7
    if (int32_t(c.eax) > int32_t(0x21u)) goto loc_0030BDA7;  // 0030BDA1 jnle 0x0030BDA7
    c.eax = c.eax + 0xFFFFFFE6u;  // 0030BDA3 add eax, 0xFFFFFFE6
    return Ret(c);  // 0030BDA6 ret
loc_0030BDA7:
    c.eax = c.eax + 0xFFFFFFDFu;  // 0030BDA7 add eax, 0xFFFFFFDF
    return Ret(c);  // 0030BDAA ret
loc_0030BDAB:
    if ((c.ecx & 0xFFFF) != 0x1u) goto loc_0030BE10;  // 0030BDAF jnz 0x0030BE10
    if (int32_t(c.eax) >= int32_t(0x1u)) {  // 0030BDB4 jl 0x0030BDBF
        if (int32_t(c.eax) <= int32_t(0x2u)) goto loc_0030BE50;  // 0030BDB9 jle 0x0030BE50
    }
    if (int32_t(c.eax) < int32_t(0x3u)) goto loc_0030BDCD;  // 0030BDC2 jl 0x0030BDCD
    if (int32_t(c.eax) > int32_t(0x4u)) goto loc_0030BDCD;  // 0030BDC7 jnle 0x0030BDCD
    c.eax = c.eax + 0xFFFFFFFEu;  // 0030BDC9 add eax, 0xFFFFFFFE
    return Ret(c);  // 0030BDCC ret
loc_0030BDCD:
    if (int32_t(c.eax) < int32_t(0x5u)) goto loc_0030BDDB;  // 0030BDD0 jl 0x0030BDDB
    if (int32_t(c.eax) > int32_t(0x7u)) goto loc_0030BDDB;  // 0030BDD5 jnle 0x0030BDDB
loc_0030BDD7:
    c.eax = c.eax + 0xFFFFFFFCu;  // 0030BDD7 add eax, 0xFFFFFFFC
    return Ret(c);  // 0030BDDA ret
loc_0030BDDB:
    if (int32_t(c.eax) < int32_t(0x8u)) goto loc_0030BDE9;  // 0030BDDE jl 0x0030BDE9
    if (int32_t(c.eax) > int32_t(0x9u)) goto loc_0030BDE9;  // 0030BDE3 jnle 0x0030BDE9
    c.eax = c.eax + 0xFFFFFFF9u;  // 0030BDE5 add eax, 0xFFFFFFF9
    return Ret(c);  // 0030BDE8 ret
loc_0030BDE9:
    if (int32_t(c.eax) < int32_t(0xAu)) goto loc_0030BDF7;  // 0030BDEC jl 0x0030BDF7
    if (int32_t(c.eax) > int32_t(0xBu)) goto loc_0030BDF7;  // 0030BDF1 jnle 0x0030BDF7
    c.eax = c.eax + 0xFFFFFFF7u;  // 0030BDF3 add eax, 0xFFFFFFF7
    return Ret(c);  // 0030BDF6 ret
loc_0030BDF7:
    if (int32_t(c.eax) >= int32_t(0xCu)) {  // 0030BDFA jl 0x0030BE01
        if (int32_t(c.eax) <= int32_t(0xDu)) goto loc_0030BD87;  // 0030BDFF jle 0x0030BD87
    }
    if (c.eax != 0xEu) goto loc_0030BE0C;  // 0030BE04 jnz 0x0030BE0C
loc_0030BE06:
    c.eax = 0x1u;  // 0030BE06 mov eax, 0x01
    return Ret(c);  // 0030BE0B ret
loc_0030BE0C:
    c.eax = c.eax + 0xFFFFFFF2u;  // 0030BE0C add eax, 0xFFFFFFF2
    return Ret(c);  // 0030BE0F ret
loc_0030BE10:
    if (int32_t(c.eax) >= int32_t(0x1u)) {  // 0030BE13 jl 0x0030BE1A
        if (int32_t(c.eax) <= int32_t(0x2u)) goto loc_0030BE50;  // 0030BE18 jle 0x0030BE50
    }
    if (c.eax == 0x3u) goto loc_0030BE06;  // 0030BE1D jz 0x0030BE06
    if (c.eax == 0x4u) goto loc_0030BE06;  // 0030BE22 jz 0x0030BE06
    if (int32_t(c.eax) >= int32_t(0x5u)) {  // 0030BE27 jl 0x0030BE2E
        if (int32_t(c.eax) <= int32_t(0x8u)) goto loc_0030BDD7;  // 0030BE2C jle 0x0030BDD7
    }
    if (int32_t(c.eax) < int32_t(0x9u)) goto loc_0030BE3C;  // 0030BE31 jl 0x0030BE3C
    if (int32_t(c.eax) > int32_t(0xBu)) goto loc_0030BE3C;  // 0030BE36 jnle 0x0030BE3C
    c.eax = c.eax + 0xFFFFFFF8u;  // 0030BE38 add eax, 0xFFFFFFF8
    return Ret(c);  // 0030BE3B ret
loc_0030BE3C:
    if (int32_t(c.eax) >= int32_t(0xCu)) {  // 0030BE3F jl 0x0030BE4A
        if (int32_t(c.eax) <= int32_t(0xDu)) goto loc_0030BD87;  // 0030BE44 jle 0x0030BD87
    }
    c.eax = c.eax + 0xFFFFFFF3u;  // 0030BE4A add eax, 0xFFFFFFF3
    return Ret(c);  // 0030BE4D ret
loc_0030BE4E:
    c.eax = 0u;  // 0030BE4E xor eax, eax
loc_0030BE50:
    return Ret(c);  // 0030BE50 ret
}
}  // namespace
DECOMP_FUNC(0030BD30) { decomp::Mission_IndexInCampaign(ctx); }

// ---- from a1_r26.cpp ----
// Agent 1, round 26: small front end functions (0x30BE60-0x338960): menu and dialog callbacks, save and profile
// storage checks, bonus image loaders, UI text, picture and HUD element methods, pause screen unpausing and the
// launch loading screen.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0) where
// it names them; the others are named from what the code does. The code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Methods take their object in ecx (thiscall)
// unless a comment says otherwise; menu objects hang off the screens at [0x95F8F8]+4 (+0x3C, +0x40) and
// [0x95F8FC]+4 (+0x1C), and the dialog manager is [0x95F900].
//
namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST_a1_r26(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
}  // namespace

// FE_BonusChapterImageIndex (0030BE60): maps a chapter number to its bonus image index (FE_BonusCELoadImage)
void FE_BonusChapterImageIndex(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow16(c.ecx, uint32_t(R16(c.edx + 0x22u)));  // 0030BE60 mov cx, word ptr [edx+0x22]
    ua = (c.ecx & 0xFFFF); ub = 0x3u;
    c.eax = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));  // 0030BE68 movsx eax, cx
    c.eax = R32(c.edx + c.eax * 4 + 0x130u);  // 0030BE6B mov eax, [edx+eax*4+0x130]
    if (ua == ub) goto loc_0030BF86;  // 0030BE72 jz 0x0030BF86
    if ((c.ecx & 0xFFFF) == 0x4u) goto loc_0030BF86;  // 0030BE7C jz 0x0030BF86
    if ((c.ecx & 0xFFFF) == 0x5u) goto loc_0030BF86;  // 0030BE86 jz 0x0030BF86
    if ((c.ecx & 0xFFFF) != 0) goto loc_0030BEE7;  // 0030BE8F jnz 0x0030BEE7
    if (int32_t(c.eax) < int32_t(0x1u)) goto loc_0030BEA1;  // 0030BE94 jl 0x0030BEA1
    if (int32_t(c.eax) > int32_t(0x3u)) goto loc_0030BEA1;  // 0030BE99 jnle 0x0030BEA1
loc_0030BE9B:
    c.eax = 0x1u;  // 0030BE9B mov eax, 0x01
    return Ret(c);  // 0030BEA0 ret
loc_0030BEA1:
    if (int32_t(c.eax) < int32_t(0x4u)) goto loc_0030BEB1;  // 0030BEA4 jl 0x0030BEB1
    if (int32_t(c.eax) > int32_t(0xBu)) goto loc_0030BEB1;  // 0030BEA9 jnle 0x0030BEB1
loc_0030BEAB:
    c.eax = 0x2u;  // 0030BEAB mov eax, 0x02
    return Ret(c);  // 0030BEB0 ret
loc_0030BEB1:
    if (int32_t(c.eax) < int32_t(0xCu)) goto loc_0030BEC1;  // 0030BEB4 jl 0x0030BEC1
    if (int32_t(c.eax) > int32_t(0x12u)) goto loc_0030BEC1;  // 0030BEB9 jnle 0x0030BEC1
loc_0030BEBB:
    c.eax = 0x3u;  // 0030BEBB mov eax, 0x03
    return Ret(c);  // 0030BEC0 ret
loc_0030BEC1:
    if (int32_t(c.eax) < int32_t(0x13u)) goto loc_0030BED1;  // 0030BEC4 jl 0x0030BED1
    if (int32_t(c.eax) > int32_t(0x1Au)) goto loc_0030BED1;  // 0030BEC9 jnle 0x0030BED1
loc_0030BECB:
    c.eax = 0x4u;  // 0030BECB mov eax, 0x04
    return Ret(c);  // 0030BED0 ret
loc_0030BED1:
    if (int32_t(c.eax) < int32_t(0x1Bu)) goto loc_0030BEE1;  // 0030BED4 jl 0x0030BEE1
    if (int32_t(c.eax) > int32_t(0x21u)) goto loc_0030BEE1;  // 0030BED9 jnle 0x0030BEE1
loc_0030BEDB:
    c.eax = 0x5u;  // 0030BEDB mov eax, 0x05
    return Ret(c);  // 0030BEE0 ret
loc_0030BEE1:
    c.eax = 0x6u;  // 0030BEE1 mov eax, 0x06
    return Ret(c);  // 0030BEE6 ret
loc_0030BEE7:
    if ((c.ecx & 0xFFFF) == 0x1u) {  // 0030BEEB jnz 0x0030BF37
        if (int32_t(c.eax) >= int32_t(0x1u)) {  // 0030BEF0 jl 0x0030BEF7
            if (int32_t(c.eax) <= int32_t(0x2u)) goto loc_0030BE9B;  // 0030BEF5 jle 0x0030BE9B
        }
        if (int32_t(c.eax) >= int32_t(0x3u)) {  // 0030BEFA jl 0x0030BF01
            if (int32_t(c.eax) <= int32_t(0x4u)) goto loc_0030BEAB;  // 0030BEFF jle 0x0030BEAB
        }
        if (int32_t(c.eax) >= int32_t(0x5u)) {  // 0030BF04 jl 0x0030BF0B
            if (int32_t(c.eax) <= int32_t(0x7u)) goto loc_0030BEBB;  // 0030BF09 jle 0x0030BEBB
        }
        if (int32_t(c.eax) >= int32_t(0x8u)) {  // 0030BF0E jl 0x0030BF15
            if (int32_t(c.eax) <= int32_t(0x9u)) goto loc_0030BECB;  // 0030BF13 jle 0x0030BECB
        }
        if (int32_t(c.eax) >= int32_t(0xAu)) {  // 0030BF18 jl 0x0030BF1F
            if (int32_t(c.eax) <= int32_t(0xBu)) goto loc_0030BEDB;  // 0030BF1D jle 0x0030BEDB
        }
        if (int32_t(c.eax) >= int32_t(0xCu)) {  // 0030BF22 jl 0x0030BF29
            if (int32_t(c.eax) <= int32_t(0xDu)) goto loc_0030BEE1;  // 0030BF27 jle 0x0030BEE1
        }
        c.ecx = 0u;  // 0030BF29 xor ecx, ecx
        SetLow8(c.ecx, (c.eax != 0xEu) ? 1u : 0u);  // 0030BF2E setnz cl
        c.ecx = c.ecx + 0x7u;  // 0030BF31 add ecx, 0x07
        c.eax = c.ecx;  // 0030BF34 mov eax, ecx
        return Ret(c);  // 0030BF36 ret
    }
    if (int32_t(c.eax) >= int32_t(0x1u)) {  // 0030BF3A jl 0x0030BF45
        if (int32_t(c.eax) <= int32_t(0x2u)) goto loc_0030BE9B;  // 0030BF3F jle 0x0030BE9B
    }
    if (c.eax == 0x3u) goto loc_0030BEAB;  // 0030BF48 jz 0x0030BEAB
    if (c.eax == 0x4u) goto loc_0030BEBB;  // 0030BF51 jz 0x0030BEBB
    if (int32_t(c.eax) >= int32_t(0x5u)) {  // 0030BF5A jl 0x0030BF65
        if (int32_t(c.eax) <= int32_t(0x8u)) goto loc_0030BECB;  // 0030BF5F jle 0x0030BECB
    }
    if (int32_t(c.eax) >= int32_t(0x9u)) {  // 0030BF68 jl 0x0030BF73
        if (int32_t(c.eax) <= int32_t(0xBu)) goto loc_0030BEDB;  // 0030BF6D jle 0x0030BEDB
    }
    if (int32_t(c.eax) >= int32_t(0xCu)) {  // 0030BF76 jl 0x0030BF81
        if (int32_t(c.eax) <= int32_t(0xDu)) goto loc_0030BEE1;  // 0030BF7B jle 0x0030BEE1
    }
    c.eax = 0x7u;  // 0030BF81 mov eax, 0x07
loc_0030BF86:
    return Ret(c);  // 0030BF86 ret
}

// Profile_StoreMissionStats (0030C1A0): sums the four mission counters, keeps the remainder of fifty, copies the 0xE9-dword stats block into the current profile record
void Profile_StoreMissionStats(X86Context& c) {
    c.edx = R32(0x8DCE64u);  // 0030C1A0 mov edx, [0x008DCE64]
    c.eax = R32(0x8DCE60u);  // 0030C1A6 mov eax, [0x008DCE60]
    Push(c, c.esi);  // 0030C1AB push esi
    c.esi = R32(0x8DCE5Cu);  // 0030C1AC mov esi, [0x008DCE5C]
    c.eax = c.eax + c.edx;  // 0030C1B2 add eax, edx
    c.edx = R32(0x8DCE58u);  // 0030C1B4 mov edx, [0x008DCE58]
    c.eax = c.eax + c.esi;  // 0030C1BA add eax, esi
    c.eax = c.eax + c.edx;  // 0030C1BC add eax, edx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0030C1BE cdq
    c.esi = 0x32u;  // 0030C1BF mov esi, 0x32
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x30C1C4, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x30C1C4, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x30C1C4, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0030C1C4 idiv esi
    W8(0x8DCF10u, uint8_t(0x1u));  // 0030C1C6 mov byte ptr [0x008DCF10], 0x01
    Push(c, c.edi);  // 0030C1CD push edi
    c.esi = 0x8DCE30u;  // 0030C1CE mov esi, 0x8DCE30
    W32(0x8DCF14u, c.edx);  // 0030C1D3 mov [0x008DCF14], edx
    c.eax = R32(c.ecx + 0x11ECu);  // 0030C1D9 mov eax, [ecx+0x11EC]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3CCu));  // 0030C1DF imul eax, eax, 0x3CC
    c.edi = c.eax + c.ecx * 1 + 0x2A8u;  // 0030C1E5 lea edi, [eax+ecx*1+0x2A8]
    c.ecx = 0xE9u;  // 0030C1EC mov ecx, 0xE9
    x86_rep_movs(c, kernel::g_base, 4);  // 0030C1F1 rep movsd
    c.edi = Pop(c);  // 0030C1F3 pop edi
    c.esi = Pop(c);  // 0030C1F4 pop esi
    return Ret(c);  // 0030C1F5 ret
}

// AutosaveDlg_ReturnFalse_30CEE0 (0030CEE0): dialog button callback that returns false
void AutosaveDlg_ReturnFalse_30CEE0(X86Context& c) {
    SetLow8(c.eax, 0u);  // 0030CEE0 xor al, al
    return Ret(c);  // 0030CEE2 ret
}

// ProfileDlg_ReturnTrue_30D130 (0030D130): dialog button callback that returns true
void ProfileDlg_ReturnTrue_30D130(X86Context& c) {
    SetLow8(c.eax, 0x1u);  // 0030D130 mov al, 0x01
    return Ret(c);  // 0030D132 ret
}

// ProfileDlg_ReturnFalse_30D2E0 (0030D2E0): dialog button callback that returns false
void ProfileDlg_ReturnFalse_30D2E0(X86Context& c) {
    SetLow8(c.eax, 0u);  // 0030D2E0 xor al, al
    return Ret(c);  // 0030D2E2 ret
}

// UIScreenMgr_PushScreen (0030EF00): appends a screen to the manager's array and bumps its count
void UIScreenMgr_PushScreen(X86Context& c) {
    c.eax = R32(c.ecx + 0x14u);  // 0030EF00 mov eax, [ecx+0x14]
    c.edx = R32(c.ecx + 0x4u);  // 0030EF03 mov edx, [ecx+0x04]
    Push(c, c.esi);  // 0030EF06 push esi
    c.esi = R32(c.esp + 0x8u);  // 0030EF07 mov esi, [esp+0x08]
    W32(c.edx + c.eax * 4, c.esi);  // 0030EF0B mov [edx+eax*4], esi
    W32(c.ecx + 0x14u, R32(c.ecx + 0x14u) + 1u);  // 0030EF0E inc [ecx+0x14]
    c.esi = Pop(c);  // 0030EF11 pop esi
    return Ret(c, 0x4);  // 0030EF12 ret 0x04
}

// UIProgress_GetFraction (0030F620): returns the progress bar's filled fraction on st0
void UIProgress_GetFraction(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ecx);  // 0030F620 push ecx
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x94u)));  // 0030F621 mov al, byte ptr [ecx+0x94]
    ua = (c.eax & 0xFF);
    c.xmm[1] = X86Xmm{};  // 0030F629 xorps xmm1, xmm1
    W32(c.esp, c.xmm[1].u[0]);  // 0030F62C movss [esp], xmm1
    if (ua == 0) goto loc_0030F6A3;  // 0030F631 jz 0x0030F6A3
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x95u)));  // 0030F633 mov al, byte ptr [ecx+0x95]
    ua = (c.eax & 0xFF);
    c.xmm[0].f[0] = float(int32_t(R32(c.ecx + 0x78u)));  // 0030F63B cvtsi2ss xmm0, [ecx+0x78]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x6Cu);  // 0030F640 mulss xmm0, [ecx+0x6C]
    if (ua == 0) {  // 0030F645 jnz 0x0030F653
        c.xmm[2].f[0] = float(int32_t(R32(c.ecx + 0x84u)));  // 0030F647 cvtsi2ss xmm2, [ecx+0x84]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0030F64F subss xmm0, xmm2
    }
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 0030F656 jbe 0x0030F687
        LoadSS(c, 2, R32(c.ecx + 0x90u));  // 0030F658 movss xmm2, dword ptr [ecx+0x90]
        c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[0].f[0];  // 0030F660 divss xmm2, xmm0
        c.xmm[0] = c.xmm[1];  // 0030F664 movaps xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0030F667 subss xmm0, xmm2
        LoadSS(c, 2, R32(0x83EB20u));  // 0030F66B movss xmm2, dword ptr [0x0083EB20]
        fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
        W32(c.esp, c.xmm[0].u[0]);  // 0030F676 movss [esp], xmm0
        if (!(fa > fb)) goto loc_0030F699;  // 0030F67B jbe 0x0030F699
        W32(c.esp, c.xmm[2].u[0]);  // 0030F67D movss [esp], xmm2
        x87_push(c, double(F(c.esp)));  // 0030F682 fld [esp]
        c.ecx = Pop(c);  // 0030F685 pop ecx
        return Ret(c);  // 0030F686 ret
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 0030F687 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp, c.xmm[0].u[0]);  // 0030F68F movss [esp], xmm0
    x87_push(c, double(F(c.esp)));  // 0030F694 fld [esp]
    c.ecx = Pop(c);  // 0030F697 pop ecx
    return Ret(c);  // 0030F698 ret
loc_0030F699:
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0030F6A3;  // 0030F69C jbe 0x0030F6A3
    W32(c.esp, c.xmm[1].u[0]);  // 0030F69E movss [esp], xmm1
loc_0030F6A3:
    x87_push(c, double(F(c.esp)));  // 0030F6A3 fld [esp]
    c.ecx = Pop(c);  // 0030F6A6 pop ecx
    return Ret(c);  // 0030F6A7 ret
}

// UIText_SetAllLineColors (0030F830): stores a color and copies it into every text line
void UIText_SetAllLineColors(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0030F830 mov eax, [esp+0x04]
    c.edx = R32(c.ecx + 0x78u);  // 0030F834 mov edx, [ecx+0x78]
    W32(c.ecx + 0x18u, c.eax);  // 0030F837 mov [ecx+0x18], eax
    c.eax = 0u;  // 0030F83A xor eax, eax
    if (int32_t(c.edx) <= 0) goto loc_0030F85D;  // 0030F83E jle 0x0030F85D
    Push(c, c.esi);  // 0030F840 push esi
    c.edx = 0u;  // 0030F841 xor edx, edx
    Push(c, c.edi);  // 0030F843 push edi
loc_0030F844:
    c.esi = R32(c.ecx + 0x80u);  // 0030F844 mov esi, [ecx+0x80]
    c.edi = R32(c.ecx + 0x18u);  // 0030F84A mov edi, [ecx+0x18]
    W32(c.edx + c.esi * 1, c.edi);  // 0030F84D mov [edx+esi*1], edi
    c.esi = R32(c.ecx + 0x78u);  // 0030F850 mov esi, [ecx+0x78]
    c.eax = c.eax + 1u;  // 0030F853 inc eax
    c.edx = c.edx + 0x20u;  // 0030F854 add edx, 0x20
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_0030F844;  // 0030F859 jl 0x0030F844
    c.edi = Pop(c);  // 0030F85B pop edi
    c.esi = Pop(c);  // 0030F85C pop esi
loc_0030F85D:
    return Ret(c, 0x4);  // 0030F85D ret 0x04
}

// UIText_SetLineColor (0030F860): stores a color into one text line
void UIText_SetLineColor(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0030F860 mov eax, [esp+0x04]
    c.ecx = R32(c.ecx + 0x80u);  // 0030F864 mov ecx, [ecx+0x80]
    c.edx = R32(c.esp + 0x8u);  // 0030F86A mov edx, [esp+0x08]
    c.eax = c.eax << 5u;  // 0030F86E shl eax, 0x05
    W32(c.eax + c.ecx * 1, c.edx);  // 0030F871 mov [eax+ecx*1], edx
    return Ret(c, 0x8);  // 0030F874 ret 0x08
}

// UIElement_ClearTweenFlags (0030FB50): clears flags 0x01 and 0x08 of the element's +0x5C byte
void UIElement_ClearTweenFlags(X86Context& c) {
    W8(c.ecx + 0x5Cu, uint8_t(uint32_t(R8(c.ecx + 0x5Cu)) & 0xF6u));  // 0030FB50 and byte ptr [ecx+0x5C], 0xF6
    return Ret(c);  // 0030FB54 ret
}

// UIElement_CopyRect (0030FC50): copies the rect fields +4..+0xC and the +0x10 byte from another element
void UIElement_CopyRect(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0030FC50 mov eax, [esp+0x04]
    c.edx = R32(c.eax + 0x4u);  // 0030FC54 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0030FC57 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 0030FC5A mov edx, [eax+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0030FC5D mov [ecx+0x08], edx
    c.edx = R32(c.eax + 0xCu);  // 0030FC60 mov edx, [eax+0x0C]
    W32(c.ecx + 0xCu, c.edx);  // 0030FC63 mov [ecx+0x0C], edx
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x10u)));  // 0030FC66 mov al, byte ptr [eax+0x10]
    W8(c.ecx + 0x10u, uint8_t((c.eax & 0xFF)));  // 0030FC69 mov byte ptr [ecx+0x10], al
    return Ret(c, 0x4);  // 0030FC6C ret 0x04
}

// UI_SetFullscreenQuadRect (0030FDC0): sets the shared fullscreen quad's rectangle
void UI_SetFullscreenQuadRect(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 0030FDC0 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 0030FDC4 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 0030FDC8 mov edx, [esp+0x08]
    Push(c, c.eax);  // 0030FDCC push eax
    c.eax = R32(c.esp + 0x8u);  // 0030FDCD mov eax, [esp+0x08]
    Push(c, c.ecx);  // 0030FDD1 push ecx
    c.ecx = R32(0x95F458u);  // 0030FDD2 mov ecx, [0x0095F458]
    Push(c, c.edx);  // 0030FDD8 push edx
    Push(c, c.eax);  // 0030FDD9 push eax
    Push(c, c.ecx);  // 0030FDDA push ecx
    CallAt(c, 0x0005DED0, 0x0030FDE0);  // 0030FDDB call 0x0005DED0
    c.esp = c.esp + 0x14u;  // 0030FDE0 add esp, 0x14
    return Ret(c);  // 0030FDE3 ret
}

// AutosaveDlg_ConfirmReboot (003125D0): records whether the dialog state is 4 and runs the "reboot" command
void AutosaveDlg_ConfirmReboot(X86Context& c) {
    c.eax = R32(0x95F8FCu);  // 003125D0 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 003125D5 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x1Cu);  // 003125D8 mov edx, [ecx+0x1C]
    SetLow8(c.eax, (R32(c.edx + 0x48u) == 0x4u) ? 1u : 0u);  // 003125DF setz al
    W8(0x95EE08u, uint8_t((c.eax & 0xFF)));  // 003125E2 mov byte ptr [0x0095EE08], al
    c.eax = 0x82C894u;  // 003125E7 mov eax, 0x82C894
    CallAt(c, 0x002B1EB0, 0x003125F1);  // 003125EC call 0x002B1EB0
    SetLow8(c.eax, 0x1u);  // 003125F1 mov al, 0x01
    return Ret(c);  // 003125F3 ret
}

// SaveMenu_OnDialogButton (00312620): sets the save or profile menu's yes/no result flags from a dialog button
void SaveMenu_OnDialogButton(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x95F8F8u);  // 00312620 mov eax, [0x0095F8F8]
    c.edx = 0u;  // 00312625 xor edx, edx
    if (c.eax != c.edx) {  // 00312629 jz 0x0031265D
        if (R32(c.eax + 0xCu) != 0xFu) goto loc_0031268C;  // 0031262F jnz 0x0031268C
        c.ecx = R32(c.esp + 0x4u);  // 00312631 mov ecx, [esp+0x04]
        ua = c.ecx; ub = c.edx;
        c.ecx = c.ecx - c.edx;  // 00312635 sub ecx, edx
        c.eax = R32(c.eax + 0x4u);  // 00312637 mov eax, [eax+0x04]
        c.eax = R32(c.eax + 0x3Cu);  // 0031263A mov eax, [eax+0x3C]
        if (ua != ub) {  // 0031263D jz 0x00312650
            c.ecx = c.ecx - 1u;  // 0031263F dec ecx
            if (c.ecx != 0) goto loc_0031268C;  // 00312640 jnz 0x0031268C
            SetLow8(c.ecx, 0x1u);  // 00312642 mov cl, 0x01
            W8(c.eax + 0x95u, uint8_t((c.ecx & 0xFF)));  // 00312644 mov byte ptr [eax+0x95], cl
            W8(c.eax + 0x61u, uint8_t((c.ecx & 0xFF)));  // 0031264A mov byte ptr [eax+0x61], cl
            return Ret(c, 0x8);  // 0031264D ret 0x08
        }
        W8(c.eax + 0x96u, uint8_t(0x1u));  // 00312650 mov byte ptr [eax+0x96], 0x01
        W8(c.eax + 0x61u, uint8_t((c.edx & 0xFF)));  // 00312657 mov byte ptr [eax+0x61], dl
        return Ret(c, 0x8);  // 0031265A ret 0x08
    }
    c.ecx = R32(0x95F8FCu);  // 0031265D mov ecx, [0x0095F8FC]
    c.eax = R32(c.ecx + 0x4u);  // 00312663 mov eax, [ecx+0x04]
    c.ecx = R32(c.esp + 0x4u);  // 00312666 mov ecx, [esp+0x04]
    ua = c.ecx; ub = c.edx;
    c.ecx = c.ecx - c.edx;  // 0031266A sub ecx, edx
    c.eax = R32(c.eax + 0x1Cu);  // 0031266C mov eax, [eax+0x1C]
    if (ua != ub) {  // 0031266F jz 0x00312682
        c.ecx = c.ecx - 1u;  // 00312671 dec ecx
        if (c.ecx != 0) goto loc_0031268C;  // 00312672 jnz 0x0031268C
        SetLow8(c.ecx, 0x1u);  // 00312674 mov cl, 0x01
        W8(c.eax + 0x84u, uint8_t((c.ecx & 0xFF)));  // 00312676 mov byte ptr [eax+0x84], cl
        W8(c.eax + 0x52u, uint8_t((c.ecx & 0xFF)));  // 0031267C mov byte ptr [eax+0x52], cl
        return Ret(c, 0x8);  // 0031267F ret 0x08
    }
    W8(c.eax + 0x85u, uint8_t(0x1u));  // 00312682 mov byte ptr [eax+0x85], 0x01
    W8(c.eax + 0x52u, uint8_t((c.edx & 0xFF)));  // 00312689 mov byte ptr [eax+0x52], dl
loc_0031268C:
    return Ret(c, 0x8);  // 0031268C ret 0x08
}

// ProfileMenu_ResetSlotsAndRefresh (00312850): marks the four profile slots dirty and refreshes the save slot texts
void ProfileMenu_ResetSlotsAndRefresh(X86Context& c) {
    Push(c, c.esi);  // 00312850 push esi
    c.esi = c.eax;  // 00312851 mov esi, eax
    c.eax = c.esi + 0x6Cu;  // 00312853 lea eax, [esi+0x6C]
    c.ecx = 0x4u;  // 00312856 mov ecx, 0x04
    goto loc_00312860;  // 0031285B jmp 0x00312860
loc_00312860:
    W8(c.eax, uint8_t(0x1u));  // 00312860 mov byte ptr [eax], 0x01
    c.eax = c.eax + 0xCu;  // 00312863 add eax, 0x0C
    c.ecx = c.ecx - 1u;  // 00312866 dec ecx
    if (c.ecx != 0) goto loc_00312860;  // 00312867 jnz 0x00312860
    CallAt(c, 0x00312690, 0x0031286E);  // 00312869 call 0x00312690
    c.esi = Pop(c);  // 0031286E pop esi
    return Ret(c);  // 0031286F ret
}

// UIText_GetMaxLineWidth (003155E0): largest line width as an integer, returned on st0
void UIText_GetMaxLineWidth(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 003155E0 push ecx
    c.edx = R32(c.ecx + 0x78u);  // 003155E1 mov edx, [ecx+0x78]
    Push(c, c.esi);  // 003155E4 push esi
    c.esi = 0u;  // 003155E5 xor esi, esi
    ua = c.edx;
    W32(c.esp + 0x4u, c.esi);  // 003155E9 mov [esp+0x04], esi
    if (int32_t(ua) <= 0) goto loc_0031560C;  // 003155ED jle 0x0031560C
    c.eax = R32(c.ecx + 0x80u);  // 003155EF mov eax, [ecx+0x80]
    c.eax = c.eax + 0x10u;  // 003155F5 add eax, 0x10
loc_003155F8:
    c.ecx = uint32_t(sse_cvtt(F(c.eax)));  // 003155F8 cvttss2si ecx, [eax]
    if (int32_t(c.ecx) > int32_t(c.esi)) {  // 003155FE jle 0x00315606
        c.esi = c.ecx;  // 00315600 mov esi, ecx
        W32(c.esp + 0x4u, c.esi);  // 00315602 mov [esp+0x04], esi
    }
    c.eax = c.eax + 0x20u;  // 00315606 add eax, 0x20
    c.edx = c.edx - 1u;  // 00315609 dec edx
    if (c.edx != 0) goto loc_003155F8;  // 0031560A jnz 0x003155F8
loc_0031560C:
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0031560C fild [esp+0x04]
    c.esi = Pop(c);  // 00315610 pop esi
    c.ecx = Pop(c);  // 00315611 pop ecx
    return Ret(c);  // 00315612 ret
}

// Color_Lerp (00315CD0): blends two packed colors by a fraction
void Color_Lerp(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00315CD0 sub esp, 0x10
    c.edx = R32(c.esp + 0x14u);  // 00315CD3 mov edx, [esp+0x14]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00315CD7 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB24u);  // 00315CDC addss xmm0, [0x0083EB24]
    c.edx = c.edx >> 16u;  // 00315CE4 shr edx, 0x10
    c.ecx = (c.edx & 0xFF);  // 00315CE7 movzx ecx, dl
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 00315CEA cvtsi2ss xmm2, ecx
    Push(c, c.ebx);  // 00315CEE push ebx
    Push(c, c.edi);  // 00315CEF push edi
    c.edi = uint32_t(R8(c.eax + 0x2u));  // 00315CF0 movzx edi, byte ptr [eax+0x02]
    c.edi = c.edi - c.ecx;  // 00315CF4 sub edi, ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00315CF6 mov ecx, [esp+0x1C]
    c.ecx = c.ecx >> 8u;  // 00315CFA shr ecx, 0x08
    c.ecx = (c.ecx & 0xFF);  // 00315CFD movzx ecx, cl
    c.xmm[1].f[0] = float(int32_t(c.edi));  // 00315D00 cvtsi2ss xmm1, edi
    c.edi = uint32_t(R8(c.eax + 0x1u));  // 00315D04 movzx edi, byte ptr [eax+0x01]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00315D08 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 00315D0C addss xmm1, xmm2
    c.ebx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 00315D10 cvttss2si ebx, xmm1
    c.edi = c.edi - c.ecx;  // 00315D14 sub edi, ecx
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 00315D16 cvtsi2ss xmm2, ecx
    c.xmm[1].f[0] = float(int32_t(c.edi));  // 00315D1A cvtsi2ss xmm1, edi
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00315D1E mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 00315D22 addss xmm1, xmm2
    c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 00315D26 cvttss2si ecx, xmm1
    W32(c.esp + 0x10u, c.ecx);  // 00315D2A mov [esp+0x10], ecx
    c.ecx = ((c.edx >> 8) & 0xFF);  // 00315D2E movzx ecx, dh
    c.edx = uint32_t(R8(c.eax + 0x3u));  // 00315D31 movzx edx, byte ptr [eax+0x03]
    c.edx = c.edx - c.ecx;  // 00315D35 sub edx, ecx
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 00315D37 cvtsi2ss xmm1, edx
    c.edx = uint32_t(R8(c.eax));  // 00315D3B movzx edx, byte ptr [eax]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00315D3E movss [esp+0x08], xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00315D44 mulss xmm1, xmm0
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00315D48 cvtsi2ss xmm0, ecx
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00315D4C addss xmm1, xmm0
    c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 00315D50 cvttss2si ecx, xmm1
    W32(c.esp + 0x14u, c.ecx);  // 00315D54 mov [esp+0x14], ecx
    c.ecx = uint32_t(R8(c.esp + 0x1Cu));  // 00315D58 movzx ecx, byte ptr [esp+0x1C]
    c.edx = c.edx - c.ecx;  // 00315D5D sub edx, ecx
    W32(c.esp + 0x1Cu, c.edx);  // 00315D5F mov [esp+0x1C], edx
    W32(c.esp + 0xCu, c.ecx);  // 00315D63 mov [esp+0x0C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00315D67 fild [esp+0x1C]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r26(c, 0); ST_a1_r26(c, 0) = x87_prec(c, (d * s)); }  // 00315D6B fmul [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)(int32_t)kernel::G<uint32_t>(ea); double d = ST_a1_r26(c, 0); ST_a1_r26(c, 0) = x87_prec(c, (d + s)); }  // 00315D6F fiadd [esp+0x0C]
    CallAt(c, 0x001F0BF4, 0x00315D78);  // 00315D73 call 0x001F0BF4
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x14u)));  // 00315D78 mov cl, byte ptr [esp+0x14]
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00315D7C mov byte ptr [esi], al
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x10u)));  // 00315D7E mov al, byte ptr [esp+0x10]
    c.edi = Pop(c);  // 00315D82 pop edi
    W8(c.esi + 0x1u, uint8_t((c.eax & 0xFF)));  // 00315D83 mov byte ptr [esi+0x01], al
    W8(c.esi + 0x2u, uint8_t((c.ebx & 0xFF)));  // 00315D86 mov byte ptr [esi+0x02], bl
    W8(c.esi + 0x3u, uint8_t((c.ecx & 0xFF)));  // 00315D89 mov byte ptr [esi+0x03], cl
    c.eax = c.esi;  // 00315D8C mov eax, esi
    c.ebx = Pop(c);  // 00315D8E pop ebx
    c.esp = c.esp + 0x10u;  // 00315D8F add esp, 0x10
    return Ret(c, 0x4);  // 00315D92 ret 0x04
}

// UIElement_SetFade (00315DF0): starts a fade in or out with a duration and updates the fade flags
void UIElement_SetFade(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 00315DF0 mov al, byte ptr [esp+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_00315E62;  // 00315DF6 jz 0x00315E62
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8u)));  // 00315DF8 mov al, byte ptr [esp+0x08]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00315DFC movss xmm0, dword ptr [esp+0x0C]
    ua = (c.eax & 0xFF);
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x10u)));  // 00315E04 mov al, byte ptr [ecx+0x10]
    W32(c.ecx + 0xCu, c.xmm[0].u[0]);  // 00315E07 movss [ecx+0x0C], xmm0
    if (ua == 0) goto loc_00315E41;  // 00315E0C jz 0x00315E41
    Push(c, c.esi);  // 00315E0E push esi
    c.esi = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 00315E0F movsx esi, al
    c.edx = c.esi;  // 00315E12 mov edx, esi
    c.edx = c.edx >> 4u;  // 00315E14 shr edx, 0x04
    if (((c.edx & 0xFF) & 0x1u) != 0) goto loc_00315E3D;  // 00315E1A jnz 0x00315E3D
    c.edx = c.esi;  // 00315E1C mov edx, esi
    c.edx = c.edx >> 2u;  // 00315E1E shr edx, 0x02
    if (((c.edx & 0xFF) & 0x1u) != 0) {  // 00315E24 jz 0x00315E30
        c.edx = c.esi;  // 00315E26 mov edx, esi
        c.edx = c.edx >> 5u;  // 00315E28 shr edx, 0x05
        if (((c.edx & 0xFF) & 0x1u) == 0) goto loc_00315E3D;  // 00315E2E jz 0x00315E3D
    }
    c.xmm[0] = X86Xmm{};  // 00315E30 xorps xmm0, xmm0
    SetLow8(c.eax, (c.eax & 0xFF) | 0x14u);  // 00315E33 or al, 0x14
    W8(c.ecx + 0x10u, uint8_t((c.eax & 0xFF)));  // 00315E35 mov byte ptr [ecx+0x10], al
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 00315E38 movss [ecx+0x04], xmm0
loc_00315E3D:
    c.esi = Pop(c);  // 00315E3D pop esi
loc_00315E3E:
    return Ret(c, 0xC);  // 00315E3E ret 0x0C
loc_00315E41:
    c.edx = 0u;  // 00315E41 xor edx, edx
    SetLow8(c.edx, (c.eax & 0xFF));  // 00315E43 mov dl, al
    c.edx = c.edx >> 5u;  // 00315E45 shr edx, 0x05
    if (((c.edx & 0xFF) & 0x1u) != 0) goto loc_00315E3E;  // 00315E4B jnz 0x00315E3E
    LoadSS(c, 0, R32(0x83EB20u));  // 00315E4D movss xmm0, dword ptr [0x0083EB20]
    SetLow8(c.eax, (c.eax & 0xFF) | 0x20u);  // 00315E55 or al, 0x20
    W8(c.ecx + 0x10u, uint8_t((c.eax & 0xFF)));  // 00315E57 mov byte ptr [ecx+0x10], al
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 00315E5A movss [ecx+0x04], xmm0
    return Ret(c, 0xC);  // 00315E5F ret 0x0C
loc_00315E62:
    W8(c.ecx + 0x10u, uint8_t(uint32_t(R8(c.ecx + 0x10u)) & 0xCFu));  // 00315E62 and byte ptr [ecx+0x10], 0xCF
    return Ret(c, 0xC);  // 00315E66 ret 0x0C
}

// UIPicture_SetQuadColor (003167A0): sets the color of the picture's quad
void UIPicture_SetQuadColor(X86Context& c) {
    c.eax = R32(c.ecx + 0x28u);  // 003167A0 mov eax, [ecx+0x28]
    c.edx = 0u;  // 003167A3 xor edx, edx
    if (int32_t(c.eax) == 0) goto loc_003167D0;  // 003167A7 jbe 0x003167D0
    Push(c, c.esi);  // 003167A9 push esi
    c.esi = R32(c.esp + 0x8u);  // 003167AA mov esi, [esp+0x08]
    Push(c, c.edi);  // 003167AE push edi
loc_003167B0:
    c.eax = R32(c.ecx + 0x20u);  // 003167B0 mov eax, [ecx+0x20]
    c.eax = R32(c.eax + c.edx * 4);  // 003167B3 mov eax, [eax+edx*4]
    c.eax = c.eax + 0x30u;  // 003167B6 add eax, 0x30
    c.edi = c.esi;  // 003167B9 mov edi, esi
    W32(c.eax, c.edi);  // 003167BB mov [eax], edi
    W32(c.eax + 0x4u, c.edi);  // 003167BD mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.edi);  // 003167C0 mov [eax+0x08], edi
    W32(c.eax + 0xCu, c.edi);  // 003167C3 mov [eax+0x0C], edi
    c.eax = R32(c.ecx + 0x28u);  // 003167C6 mov eax, [ecx+0x28]
    c.edx = c.edx + 1u;  // 003167C9 inc edx
    if (c.edx < c.eax) goto loc_003167B0;  // 003167CC jb 0x003167B0
    c.edi = Pop(c);  // 003167CE pop edi
    c.esi = Pop(c);  // 003167CF pop esi
loc_003167D0:
    return Ret(c, 0x4);  // 003167D0 ret 0x04
}

// UIPicture_MoveQuadBy (003167E0): moves the picture's quad by an offset
void UIPicture_MoveQuadBy(X86Context& c) {
    c.eax = R32(c.ecx + 0x28u);  // 003167E0 mov eax, [ecx+0x28]
    c.edx = 0u;  // 003167E3 xor edx, edx
    if (int32_t(c.eax) == 0) goto loc_00316877;  // 003167E7 jbe 0x00316877
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 003167ED movss xmm0, dword ptr [esp+0x08]
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 003167F3 movss xmm1, dword ptr [esp+0x04]
    c.esp = c.esp;  // 003167F9 lea esp, [esp]
loc_00316800:
    c.eax = R32(c.ecx + 0x20u);  // 00316800 mov eax, [ecx+0x20]
    c.eax = R32(c.eax + c.edx * 4);  // 00316803 mov eax, [eax+edx*4]
    LoadSS(c, 2, R32(c.eax));  // 00316806 movss xmm2, dword ptr [eax]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];  // 0031680A addss xmm2, xmm1
    W32(c.eax, c.xmm[2].u[0]);  // 0031680E movss [eax], xmm2
    c.xmm[2] = c.xmm[0];  // 00316812 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax + 0x4u);  // 00316815 addss xmm2, [eax+0x04]
    W32(c.eax + 0x4u, c.xmm[2].u[0]);  // 0031681A movss [eax+0x04], xmm2
    c.xmm[2] = c.xmm[1];  // 0031681F movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax + 0xCu);  // 00316822 addss xmm2, [eax+0x0C]
    W32(c.eax + 0xCu, c.xmm[2].u[0]);  // 00316827 movss [eax+0x0C], xmm2
    c.xmm[2] = c.xmm[0];  // 0031682C movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax + 0x10u);  // 0031682F addss xmm2, [eax+0x10]
    W32(c.eax + 0x10u, c.xmm[2].u[0]);  // 00316834 movss [eax+0x10], xmm2
    LoadSS(c, 2, R32(c.eax + 0x18u));  // 00316839 movss xmm2, dword ptr [eax+0x18]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];  // 0031683E addss xmm2, xmm1
    W32(c.eax + 0x18u, c.xmm[2].u[0]);  // 00316842 movss [eax+0x18], xmm2
    LoadSS(c, 2, R32(c.eax + 0x1Cu));  // 00316847 movss xmm2, dword ptr [eax+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 0031684C addss xmm2, xmm0
    W32(c.eax + 0x1Cu, c.xmm[2].u[0]);  // 00316850 movss [eax+0x1C], xmm2
    c.xmm[2] = c.xmm[1];  // 00316855 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax + 0x24u);  // 00316858 addss xmm2, [eax+0x24]
    W32(c.eax + 0x24u, c.xmm[2].u[0]);  // 0031685D movss [eax+0x24], xmm2
    c.xmm[2] = c.xmm[0];  // 00316862 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.eax + 0x28u);  // 00316865 addss xmm2, [eax+0x28]
    W32(c.eax + 0x28u, c.xmm[2].u[0]);  // 0031686A movss [eax+0x28], xmm2
    c.eax = R32(c.ecx + 0x28u);  // 0031686F mov eax, [ecx+0x28]
    c.edx = c.edx + 1u;  // 00316872 inc edx
    if (c.edx < c.eax) goto loc_00316800;  // 00316875 jb 0x00316800
loc_00316877:
    return Ret(c, 0x8);  // 00316877 ret 0x08
}

// UIPicture_GetQuadCorners (00316950): reads the picture's quad corners
void UIPicture_GetQuadCorners(X86Context& c) {
    c.eax = R32(c.ecx + 0x20u);  // 00316950 mov eax, [ecx+0x20]
    c.edx = R32(c.eax);  // 00316953 mov edx, [eax]
    c.edx = R32(c.edx + 0x40u);  // 00316955 mov edx, [edx+0x40]
    c.eax = R32(c.esp + 0x4u);  // 00316958 mov eax, [esp+0x04]
    W32(c.eax, c.edx);  // 0031695C mov [eax], edx
    c.edx = R32(c.ecx + 0x20u);  // 0031695E mov edx, [ecx+0x20]
    c.edx = R32(c.edx);  // 00316961 mov edx, [edx]
    Push(c, c.esi);  // 00316963 push esi
    c.esi = R32(c.edx + 0x44u);  // 00316964 mov esi, [edx+0x44]
    c.edx = R32(c.esp + 0xCu);  // 00316967 mov edx, [esp+0x0C]
    W32(c.edx, c.esi);  // 0031696B mov [edx], esi
    c.esi = R32(c.ecx + 0x20u);  // 0031696D mov esi, [ecx+0x20]
    c.esi = R32(c.esi);  // 00316970 mov esi, [esi]
    c.esi = R32(c.esi + 0x54u);  // 00316972 mov esi, [esi+0x54]
    W32(c.eax + 0x4u, c.esi);  // 00316975 mov [eax+0x04], esi
    c.esi = R32(c.ecx + 0x20u);  // 00316978 mov esi, [ecx+0x20]
    c.esi = R32(c.esi);  // 0031697B mov esi, [esi]
    c.esi = R32(c.esi + 0x58u);  // 0031697D mov esi, [esi+0x58]
    W32(c.edx + 0x4u, c.esi);  // 00316980 mov [edx+0x04], esi
    c.esi = R32(c.ecx + 0x20u);  // 00316983 mov esi, [ecx+0x20]
    c.esi = R32(c.esi);  // 00316986 mov esi, [esi]
    c.esi = R32(c.esi + 0x68u);  // 00316988 mov esi, [esi+0x68]
    W32(c.eax + 0x8u, c.esi);  // 0031698B mov [eax+0x08], esi
    c.esi = R32(c.ecx + 0x20u);  // 0031698E mov esi, [ecx+0x20]
    c.esi = R32(c.esi);  // 00316991 mov esi, [esi]
    c.esi = R32(c.esi + 0x6Cu);  // 00316993 mov esi, [esi+0x6C]
    W32(c.edx + 0x8u, c.esi);  // 00316996 mov [edx+0x08], esi
    c.esi = R32(c.ecx + 0x20u);  // 00316999 mov esi, [ecx+0x20]
    c.esi = R32(c.esi);  // 0031699C mov esi, [esi]
    c.esi = R32(c.esi + 0x7Cu);  // 0031699E mov esi, [esi+0x7C]
    W32(c.eax + 0xCu, c.esi);  // 003169A1 mov [eax+0x0C], esi
    c.eax = R32(c.ecx + 0x20u);  // 003169A4 mov eax, [ecx+0x20]
    c.ecx = R32(c.eax);  // 003169A7 mov ecx, [eax]
    c.eax = R32(c.ecx + 0x80u);  // 003169A9 mov eax, [ecx+0x80]
    W32(c.edx + 0xCu, c.eax);  // 003169AF mov [edx+0x0C], eax
    c.esi = Pop(c);  // 003169B2 pop esi
    return Ret(c, 0x8);  // 003169B3 ret 0x08
}

// UIPicture_ScaleQuad (00316A90): scales the picture's quad
void UIPicture_ScaleQuad(X86Context& c) {
    uint32_t ua = 0;
    LoadSS(c, 3, R32(c.esp + 0x4u));  // 00316A90 movss xmm3, dword ptr [esp+0x04]
    c.xmm[4] = X86Xmm{};  // 00316A96 xorps xmm4, xmm4
    LoadSS(c, 0, R32(0x83EB94u));  // 00316A99 movss xmm0, dword ptr [0x0083EB94]
    c.esp = c.esp - 0x8u;  // 00316AA1 sub esp, 0x08
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[4].f[0]));  // 00316AA7 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00316AAB jp 0x00316AB6
        c.xmm[3] = c.xmm[0];  // 00316AAD movaps xmm3, xmm0
        W32(c.esp + 0xCu, c.xmm[3].u[0]);  // 00316AB0 movss [esp+0x0C], xmm3
    }
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 00316AB6 movss xmm2, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[4].f[0]));  // 00316ABF lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00316AC3 jp 0x00316ACE
        c.xmm[2] = c.xmm[0];  // 00316AC5 movaps xmm2, xmm0
        W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 00316AC8 movss [esp+0x10], xmm2
    }
    c.eax = R32(c.ecx + 0x28u);  // 00316ACE mov eax, [ecx+0x28]
    c.xmm[0] = c.xmm[3];  // 00316AD1 movaps xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.ecx + 0x34u);  // 00316AD4 divss xmm0, [ecx+0x34]
    c.xmm[1] = c.xmm[2];  // 00316AD9 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.ecx + 0x38u);  // 00316ADC divss xmm1, [ecx+0x38]
    c.edx = 0u;  // 00316AE1 xor edx, edx
    ua = c.eax;
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00316AE5 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[1].u[0]);  // 00316AEB movss [esp], xmm1
    W32(c.ecx + 0x34u, c.xmm[3].u[0]);  // 00316AF0 movss [ecx+0x34], xmm3
    W32(c.ecx + 0x38u, c.xmm[2].u[0]);  // 00316AF5 movss [ecx+0x38], xmm2
    if (int32_t(ua) == 0) goto loc_00316B34;  // 00316AFA jbe 0x00316B34
    Push(c, c.esi);  // 00316AFC push esi
    c.esi = R32(c.esp + 0x14u);  // 00316AFD mov esi, [esp+0x14]
    Push(c, c.edi);  // 00316B01 push edi
    c.edi = R32(c.esp + 0x14u);  // 00316B02 mov edi, [esp+0x14]
loc_00316B06:
    c.eax = R32(c.ecx + 0x18u);  // 00316B06 mov eax, [ecx+0x18]
    Push(c, c.esi);  // 00316B09 push esi
    Push(c, c.edi);  // 00316B0A push edi
    Push(c, c.eax);  // 00316B0B push eax
    c.eax = R32(c.ecx + 0x14u);  // 00316B0C mov eax, [ecx+0x14]
    Push(c, c.eax);  // 00316B0F push eax
    c.eax = R32(c.ecx + 0x20u);  // 00316B10 mov eax, [ecx+0x20]
    c.eax = R32(c.eax + c.edx * 4);  // 00316B13 mov eax, [eax+edx*4]
    CallAt(c, 0x00310560, 0x00316B1B);  // 00316B16 call 0x00310560
    c.eax = R32(c.ecx + 0x28u);  // 00316B1B mov eax, [ecx+0x28]
    c.edx = c.edx + 1u;  // 00316B1E inc edx
    if (c.edx < c.eax) goto loc_00316B06;  // 00316B21 jb 0x00316B06
    c.xmm[4] = X86Xmm{};  // 00316B23 xorps xmm4, xmm4
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 00316B26 movss xmm1, dword ptr [esp+0x08]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00316B2C movss xmm0, dword ptr [esp+0x0C]
    c.edi = Pop(c);  // 00316B32 pop edi
    c.esi = Pop(c);  // 00316B33 pop esi
loc_00316B34:
    c.eax = R32(c.ecx + 0x2Cu);  // 00316B34 mov eax, [ecx+0x2C]
    if (c.eax != 0) {  // 00316B39 jz 0x00316B5A
        LoadSS(c, 2, R32(c.eax + 0x18u));  // 00316B3B movss xmm2, dword ptr [eax+0x18]
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 00316B40 mulss xmm2, xmm0
        W32(c.eax + 0x18u, c.xmm[2].u[0]);  // 00316B44 movss [eax+0x18], xmm2
        c.eax = R32(c.ecx + 0x2Cu);  // 00316B49 mov eax, [ecx+0x2C]
        LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 00316B4C movss xmm0, dword ptr [eax+0x1C]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00316B51 mulss xmm0, xmm1
        W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 00316B55 movss [eax+0x1C], xmm0
    }
    W32(c.ecx + 0x30u, c.xmm[4].u[0]);  // 00316B5A movss [ecx+0x30], xmm4
    c.esp = c.esp + 0x8u;  // 00316B5F add esp, 0x08
    return Ret(c, 0x8);  // 00316B62 ret 0x08
}

// FE_BonusCEMainLoadImage (0031A900): loads the selected special materials image into the menu quad
void FE_BonusCEMainLoadImage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x40u;  // 0031A900 sub esp, 0x40
    Push(c, c.esi);  // 0031A903 push esi
    c.esi = c.eax;  // 0031A904 mov esi, eax
    c.eax = R32(c.esi + 0x60u);  // 0031A906 mov eax, [esi+0x60]
    if (c.eax == 0) goto loc_0031A94A;  // 0031A90B jz 0x0031A94A
    CallAt(c, 0x00064660, 0x0031A912);  // 0031A90D call 0x00064660
    c.eax = R32(c.esi + 0x64u);  // 0031A912 mov eax, [esi+0x64]
    if (c.eax != 0) {  // 0031A917 jz 0x0031A922
        Push(c, c.eax);  // 0031A919 push eax
        CallAt(c, 0x00063630, 0x0031A91F);  // 0031A91A call 0x00063630
        c.esp = c.esp + 0x4u;  // 0031A91F add esp, 0x04
    }
    c.eax = R32(c.esi + 0x5Cu);  // 0031A922 mov eax, [esi+0x5C]
    if (c.eax == 0xFFFFFFFFu) goto loc_0031A943;  // 0031A928 jz 0x0031A943
    Push(c, c.eax);  // 0031A92A push eax
    CallAt(c, 0x000CAC90, 0x0031A930);  // 0031A92B call 0x000CAC90
    c.eax = R32(c.esi + 0x60u);  // 0031A930 mov eax, [esi+0x60]
    c.esp = c.esp + 0x4u;  // 0031A933 add esp, 0x04
    if (c.eax == 0) goto loc_0031A943;  // 0031A938 jz 0x0031A943
    Push(c, c.eax);  // 0031A93A push eax
    CallAt(c, 0x000939B0, 0x0031A940);  // 0031A93B call 0x000939B0
    c.esp = c.esp + 0x4u;  // 0031A940 add esp, 0x04
loc_0031A943:
    W32(c.esi + 0x60u, 0x0u);  // 0031A943 mov dword ptr [esi+0x60], 0x00
loc_0031A94A:
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x22u)));  // 0031A94A mov ax, word ptr [esi+0x22]
    if ((c.eax & 0xFFFF) == 0x2u) {  // 0031A952 jnz 0x0031A96F
        c.eax = R32(c.esi + 0x48u);  // 0031A954 mov eax, [esi+0x48]
        c.eax = c.eax + 1u;  // 0031A957 inc eax
        Push(c, c.eax);  // 0031A958 push eax
        Push(c, 0x3u);  // 0031A959 push 0x03
        c.ecx = c.esp + 0xCu;  // 0031A95B lea ecx, [esp+0x0C]
        Push(c, 0x82A950u);  // 0031A95F push 0x82A950
        Push(c, c.ecx);  // 0031A964 push ecx
        CallAt(c, 0x001EE901, 0x0031A96A);  // 0031A965 call 0x001EE901
        c.esp = c.esp + 0x10u;  // 0031A96A add esp, 0x10
        goto loc_0031A986;  // 0031A96D jmp 0x0031A986
    }
    c.edx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0031A96F movsx edx, ax
    c.edx = c.edx + 1u;  // 0031A972 inc edx
    Push(c, c.edx);  // 0031A973 push edx
    c.eax = c.esp + 0x8u;  // 0031A974 lea eax, [esp+0x08]
    Push(c, 0x82A938u);  // 0031A978 push 0x82A938
    Push(c, c.eax);  // 0031A97D push eax
    CallAt(c, 0x001EE901, 0x0031A983);  // 0031A97E call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0031A983 add esp, 0x0C
loc_0031A986:
    c.edx = R32(0x95F6F4u);  // 0031A986 mov edx, [0x0095F6F4]
    c.ecx = c.esp + 0x4u;  // 0031A98C lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0031A990 push ecx
    Push(c, c.edx);  // 0031A991 push edx
    CallAt(c, 0x000C9D40, 0x0031A997);  // 0031A992 call 0x000C9D40
    c.esp = c.esp + 0x8u;  // 0031A997 add esp, 0x08
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esi + 0x5Cu, c.eax);  // 0031A99D mov [esi+0x5C], eax
    if (ua != ub) {  // 0031A9A0 jz 0x0031AA0C
        Push(c, c.ebx);  // 0031A9A2 push ebx
        Push(c, c.edi);  // 0031A9A3 push edi
        Push(c, c.eax);  // 0031A9A4 push eax
        CallAt(c, 0x000C9D10, 0x0031A9AA);  // 0031A9A5 call 0x000C9D10
        c.ebx = c.eax;  // 0031A9AA mov ebx, eax
        Push(c, 0x30000u);  // 0031A9AC push 0x30000
        c.edi = c.ebx + 0x7FFFu;  // 0031A9B1 lea edi, [ebx+0x7FFF]
        c.edi = c.edi & 0xFFFF8000u;  // 0031A9B7 and edi, 0xFFFF8000
        Push(c, 0x80u);  // 0031A9BD push 0x80
        Push(c, c.edi);  // 0031A9C2 push edi
        CallAt(c, 0x00093950, 0x0031A9C8);  // 0031A9C3 call 0x00093950
        Push(c, c.edi);  // 0031A9C8 push edi
        Push(c, c.eax);  // 0031A9C9 push eax
        W32(c.esi + 0x60u, c.eax);  // 0031A9CA mov [esi+0x60], eax
        c.eax = R32(c.esi + 0x5Cu);  // 0031A9CD mov eax, [esi+0x5C]
        Push(c, 0x0u);  // 0031A9D0 push 0x00
        Push(c, c.eax);  // 0031A9D2 push eax
        CallAt(c, 0x000CAFF0, 0x0031A9D8);  // 0031A9D3 call 0x000CAFF0
        c.esp = c.esp + 0x20u;  // 0031A9D8 add esp, 0x20
        c.ecx = c.esp + 0xCu;  // 0031A9DB lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0031A9DF push ecx
        c.ecx = c.esp + 0x30u;  // 0031A9E0 lea ecx, [esp+0x30]
        CallAt(c, 0x00011060, 0x0031A9E9);  // 0031A9E4 call 0x00011060
        c.edx = R32(c.esi + 0x60u);  // 0031A9E9 mov edx, [esi+0x60]
        Push(c, c.ebx);  // 0031A9EC push ebx
        Push(c, c.edx);  // 0031A9ED push edx
        c.eax = c.esp + 0x34u;  // 0031A9EE lea eax, [esp+0x34]
        Push(c, 0x0u);  // 0031A9F2 push 0x00
        Push(c, c.eax);  // 0031A9F4 push eax
        CallAt(c, 0x000635A0, 0x0031A9FA);  // 0031A9F5 call 0x000635A0
        W32(c.esi + 0x64u, c.eax);  // 0031A9FA mov [esi+0x64], eax
        Push(c, c.eax);  // 0031A9FD push eax
        c.esi = c.esi + 0x68u;  // 0031A9FE add esi, 0x68
        Push(c, c.esi);  // 0031AA01 push esi
        CallAt(c, 0x0005DE20, 0x0031AA07);  // 0031AA02 call 0x0005DE20
        c.esp = c.esp + 0x18u;  // 0031AA07 add esp, 0x18
        c.edi = Pop(c);  // 0031AA0A pop edi
        c.ebx = Pop(c);  // 0031AA0B pop ebx
    }
    c.esi = Pop(c);  // 0031AA0C pop esi
    c.esp = c.esp + 0x40u;  // 0031AA0D add esp, 0x40
    return Ret(c);  // 0031AA10 ret
}

// Save_HasEnoughSpace (0031AC60): checks the free blocks against the size a save needs
void Save_HasEnoughSpace(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 0031AC60 sub esp, 0x20
    Push(c, c.esi);  // 0031AC63 push esi
    c.eax = c.esp + 0x4u;  // 0031AC64 lea eax, [esp+0x04]
    Push(c, c.edi);  // 0031AC68 push edi
    Push(c, c.eax);  // 0031AC69 push eax
    CallAt(c, 0x000D1B40, 0x0031AC6F);  // 0031AC6A call 0x000D1B40
    Push(c, 0x400u);  // 0031AC6F push 0x400
    c.edi = c.eax;  // 0031AC74 mov edi, eax
    CallAt(c, 0x000D1E10, 0x0031AC7B);  // 0031AC76 call 0x000D1E10
    c.esi = c.eax;  // 0031AC7B mov esi, eax
    c.esi = c.esi << 2u;  // 0031AC7D shl esi, 0x02
    CallAt(c, 0x000D1EC0, 0x0031AC85);  // 0031AC80 call 0x000D1EC0
    c.esi = c.esi + c.eax * 2;  // 0031AC85 lea esi, [esi+eax*2]
    CallAt(c, 0x000D1EC0, 0x0031AC8D);  // 0031AC88 call 0x000D1EC0
    c.ecx = c.eax + c.esi * 1;  // 0031AC8D lea ecx, [eax+esi*1]
    c.eax = c.ecx + c.eax * 4;  // 0031AC90 lea eax, [ecx+eax*4]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0031AC93 cdq
    Push(c, c.edx);  // 0031AC94 push edx
    Push(c, c.eax);  // 0031AC95 push eax
    CallAt(c, 0x000D1610, 0x0031AC9B);  // 0031AC96 call 0x000D1610
    c.edx = R32(c.esp + 0x1Cu);  // 0031AC9B mov edx, [esp+0x1C]
    c.esi = c.eax;  // 0031AC9F mov esi, eax
    c.eax = R32(c.esp + 0x18u);  // 0031ACA1 mov eax, [esp+0x18]
    Push(c, c.edx);  // 0031ACA5 push edx
    Push(c, c.eax);  // 0031ACA6 push eax
    CallAt(c, 0x000D1610, 0x0031ACAC);  // 0031ACA7 call 0x000D1610
    c.esp = c.esp + 0x18u;  // 0031ACAC add esp, 0x18
    if (c.edi != 0) goto loc_0031ACBF;  // 0031ACB1 jnz 0x0031ACBF
    if (int32_t(c.esi) > int32_t(c.eax)) goto loc_0031ACC4;  // 0031ACB5 jnle 0x0031ACC4
loc_0031ACB7:
    c.edi = Pop(c);  // 0031ACB7 pop edi
    SetLow8(c.eax, 0x1u);  // 0031ACB8 mov al, 0x01
    c.esi = Pop(c);  // 0031ACBA pop esi
    c.esp = c.esp + 0x20u;  // 0031ACBB add esp, 0x20
    return Ret(c);  // 0031ACBE ret
loc_0031ACBF:
    if (c.edi == 0xFFFFFFF6u) goto loc_0031ACB7;  // 0031ACC2 jz 0x0031ACB7
loc_0031ACC4:
    c.edi = Pop(c);  // 0031ACC4 pop edi
    SetLow8(c.eax, 0u);  // 0031ACC5 xor al, al
    c.esi = Pop(c);  // 0031ACC7 pop esi
    c.esp = c.esp + 0x20u;  // 0031ACC8 add esp, 0x20
    return Ret(c);  // 0031ACCB ret
}

// Save_SetupRequest (0031ACF0): fills the save request with the four save files
void Save_SetupRequest(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10Cu;  // 0031ACF0 sub esp, 0x10C
    Push(c, c.ebx);  // 0031ACF6 push ebx
    Push(c, c.ebp);  // 0031ACF7 push ebp
    Push(c, c.esi);  // 0031ACF8 push esi
    c.esi = c.eax;  // 0031ACF9 mov esi, eax
    Push(c, c.edi);  // 0031ACFB push edi
    c.ecx = c.esi + 0x4u;  // 0031ACFC lea ecx, [esi+0x04]
    Push(c, 0x82AAECu);  // 0031ACFF push 0x82AAEC
    W32(c.esp + 0x1Cu, c.ecx);  // 0031AD04 mov [esp+0x1C], ecx
    CallAt(c, 0x000D0D10, 0x0031AD0D);  // 0031AD08 call 0x000D0D10
    Push(c, 0x400u);  // 0031AD0D push 0x400
    CallAt(c, 0x000D1E10, 0x0031AD17);  // 0031AD12 call 0x000D1E10
    c.esp = c.esp + 0x4u;  // 0031AD17 add esp, 0x04
    Push(c, 0x82AAECu);  // 0031AD1A push 0x82AAEC
    c.ebp = c.eax;  // 0031AD1F mov ebp, eax
    CallAt(c, 0x000D0C80, 0x0031AD26);  // 0031AD21 call 0x000D0C80
    Push(c, c.eax);  // 0031AD26 push eax
    c.ecx = c.esp + 0x18u;  // 0031AD27 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0031AD30);  // 0031AD2B call 0x0011EB50
    Push(c, c.eax);  // 0031AD30 push eax
    c.eax = c.esp + 0x1Cu;  // 0031AD31 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0031AD35 push eax
    CallAt(c, 0x0011EEC0, 0x0031AD3B);  // 0031AD36 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 0031AD3B add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0031AD3E lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x0031AD47);  // 0031AD42 call 0x0011D640
    c.ebx = 0u;  // 0031AD47 xor ebx, ebx
    W32(c.esi + 0x11E7u, c.ebx);  // 0031AD49 mov [esi+0x11E7], ebx
    c.esi = c.esi + 0x11C0u;  // 0031AD4F add esi, 0x11C0
    W32(c.esp + 0x10u, c.esi);  // 0031AD55 mov [esp+0x10], esi
    goto loc_0031AD60;  // 0031AD59 jmp 0x0031AD60
loc_0031AD5B:
    c.esi = R32(c.esp + 0x10u);  // 0031AD5B mov esi, [esp+0x10]
loc_0031AD60:
    if (R32(c.esi) == 0x0u) {  // 0031AD63 jnz 0x0031AD72
        Push(c, c.ebp);  // 0031AD65 push ebp
        Push(c, 0x20u);  // 0031AD66 push 0x20
        CallAt(c, 0x00042C50, 0x0031AD6D);  // 0031AD68 call 0x00042C50
        c.esp = c.esp + 0x8u;  // 0031AD6D add esp, 0x08
        W32(c.esi, c.eax);  // 0031AD70 mov [esi], eax
    }
    c.edi = R32(c.esi);  // 0031AD72 mov edi, [esi]
    c.ecx = c.ebp;  // 0031AD74 mov ecx, ebp
    c.edx = c.ecx;  // 0031AD76 mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 0031AD78 shr ecx, 0x02
    c.eax = 0u;  // 0031AD7B xor eax, eax
    x86_rep_stos(c, kernel::g_base, 4);  // 0031AD7D rep stosd
    c.ecx = c.edx;  // 0031AD7F mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 0031AD81 and ecx, 0x03
    ua = c.ebx;
    x86_rep_stos(c, kernel::g_base, 1);  // 0031AD86 rep stosb
    c.eax = R32(c.esp + 0x14u);  // 0031AD88 mov eax, [esp+0x14]
    c.edi = R32(c.esi);  // 0031AD8C mov edi, [esi]
    if (int32_t(ua) > 0) {  // 0031AD8E jle 0x0031ADB3
        if (c.eax != 0) {  // 0031AD92 jz 0x0031ADA4
            Push(c, c.ebx);  // 0031AD94 push ebx
            c.eax = c.eax + 0x6u;  // 0031AD95 add eax, 0x06
            Push(c, c.eax);  // 0031AD98 push eax
            Push(c, 0x82AAE4u);  // 0031AD99 push 0x82AAE4
            c.esi = c.esp + 0x28u;  // 0031AD9E lea esi, [esp+0x28]
            goto loc_0031ADCC;  // 0031ADA2 jmp 0x0031ADCC
        }
        Push(c, c.ebx);  // 0031ADA4 push ebx
        c.eax = 0u;  // 0031ADA5 xor eax, eax
        Push(c, c.eax);  // 0031ADA7 push eax
        Push(c, 0x82AAE4u);  // 0031ADA8 push 0x82AAE4
        c.esi = c.esp + 0x28u;  // 0031ADAD lea esi, [esp+0x28]
        goto loc_0031ADCC;  // 0031ADB1 jmp 0x0031ADCC
    }
    if (c.eax != 0) {  // 0031ADB5 jz 0x0031ADBC
        c.eax = c.eax + 0x6u;  // 0031ADB7 add eax, 0x06
        goto loc_0031ADBE;  // 0031ADBA jmp 0x0031ADBE
    }
    c.eax = 0u;  // 0031ADBC xor eax, eax
loc_0031ADBE:
    Push(c, c.ebx);  // 0031ADBE push ebx
    Push(c, c.eax);  // 0031ADBF push eax
    Push(c, 0x82DDD4u);  // 0031ADC0 push 0x82DDD4
    c.esi = c.esp + 0xA8u;  // 0031ADC5 lea esi, [esp+0xA8]
loc_0031ADCC:
    CallAt(c, 0x00013940, 0x0031ADD1);  // 0031ADCC call 0x00013940
    c.ecx = R32(c.esp + 0x24u);  // 0031ADD1 mov ecx, [esp+0x24]
    c.esp = c.esp + 0xCu;  // 0031ADD5 add esp, 0x0C
    Push(c, c.ebp);  // 0031ADD8 push ebp
    Push(c, c.edi);  // 0031ADD9 push edi
    Push(c, c.eax);  // 0031ADDA push eax
    CallAt(c, 0x000D0D50, 0x0031ADE0);  // 0031ADDB call 0x000D0D50
    c.ecx = R32(c.esp + 0x10u);  // 0031ADE0 mov ecx, [esp+0x10]
    c.ebx = c.ebx + 1u;  // 0031ADE4 inc ebx
    c.ecx = c.ecx + 0x4u;  // 0031ADE5 add ecx, 0x04
    ua = c.ebx; ub = 0x4u;
    W32(c.esp + 0x10u, c.ecx);  // 0031ADEB mov [esp+0x10], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_0031AD5B;  // 0031ADEF jl 0x0031AD5B
    c.ecx = c.esp + 0x14u;  // 0031ADF5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x0031ADFE);  // 0031ADF9 call 0x0011D640
    c.edi = Pop(c);  // 0031ADFE pop edi
    c.esi = Pop(c);  // 0031ADFF pop esi
    c.ebp = Pop(c);  // 0031AE00 pop ebp
    c.ebx = Pop(c);  // 0031AE01 pop ebx
    c.esp = c.esp + 0x10Cu;  // 0031AE02 add esp, 0x10C
    return Ret(c);  // 0031AE08 ret
}

// ChapterMenu_StopMovieIfIdle (0031B0C0): stops the movie unless one is being kept
void ChapterMenu_StopMovieIfIdle(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x95F91Au)));  // 0031B0C0 mov al, byte ptr [0x0095F91A]
    if ((c.eax & 0xFF) == 0) {  // 0031B0C7 jnz 0x0031B0D1
        Push(c, 0x0u);  // 0031B0C9 push 0x00
        CallAt(c, 0x00316320, 0x0031B0D0);  // 0031B0CB call 0x00316320
        c.ecx = Pop(c);  // 0031B0D0 pop ecx
    }
    return Ret(c, 0x4);  // 0031B0D1 ret 0x04
}

// LevelMenu_RestoreSelection (0031B6A0): tail jump to UIMenu_RestoreSelection
void LevelMenu_RestoreSelection(X86Context& c) {
    return Jump(c, 0x00314B20);  // 0031B6A0 jmp 0x00314B20
}

// FE_BonusConceptLoadImage (0031B730): loads the selected concept art image into the menu quad
void FE_BonusConceptLoadImage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x40u;  // 0031B730 sub esp, 0x40
    Push(c, c.ebx);  // 0031B733 push ebx
    Push(c, c.esi);  // 0031B734 push esi
    c.esi = c.eax;  // 0031B735 mov esi, eax
    c.eax = R32(c.esi + 0xC8u);  // 0031B737 mov eax, [esi+0xC8]
    if (c.eax != 0) {  // 0031B73F jz 0x0031B746
        CallAt(c, 0x0030DAA0, 0x0031B746);  // 0031B741 call 0x0030DAA0
    }
    CallAt(c, 0x00312AD0, 0x0031B74B);  // 0031B746 call 0x00312AD0
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031B74B movsx eax, word ptr [esi+0x22]
    SetLow8(c.ebx, uint32_t(R8(c.esi + 0xC0u)));  // 0031B74F mov bl, byte ptr [esi+0xC0]
    c.ecx = c.eax + 0x1u;  // 0031B755 lea ecx, [eax+0x01]
    c.eax = R32(c.esi + c.eax * 4 + 0x8Cu);  // 0031B758 mov eax, [esi+eax*4+0x8C]
    c.edx = 0u;  // 0031B75F xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(0x7u)) ? 1u : 0u);  // 0031B764 setnle dl
    Push(c, c.eax);  // 0031B767 push eax
    Push(c, c.ecx);  // 0031B768 push ecx
    c.ecx = c.esp + 0x10u;  // 0031B769 lea ecx, [esp+0x10]
    c.edx = c.edx + 1u;  // 0031B76D inc edx
    ua = (c.ebx & 0xFF);
    Push(c, c.edx);  // 0031B770 push edx
    if (ua != 0) {  // 0031B771 jz 0x0031B77A
        Push(c, 0x82B28Cu);  // 0031B773 push 0x82B28C
        goto loc_0031B77F;  // 0031B778 jmp 0x0031B77F
    }
    Push(c, 0x82B270u);  // 0031B77A push 0x82B270
loc_0031B77F:
    Push(c, c.ecx);  // 0031B77F push ecx
    CallAt(c, 0x001EE901, 0x0031B785);  // 0031B780 call 0x001EE901
    c.eax = R32(0x95F6F4u);  // 0031B785 mov eax, [0x0095F6F4]
    c.esp = c.esp + 0x14u;  // 0031B78A add esp, 0x14
    c.edx = c.esp + 0x8u;  // 0031B78D lea edx, [esp+0x08]
    Push(c, c.edx);  // 0031B791 push edx
    Push(c, c.eax);  // 0031B792 push eax
    CallAt(c, 0x000C9D40, 0x0031B798);  // 0031B793 call 0x000C9D40
    c.esp = c.esp + 0x8u;  // 0031B798 add esp, 0x08
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esi + 0xC4u, c.eax);  // 0031B79E mov [esi+0xC4], eax
    if (ua == ub) goto loc_0031B875;  // 0031B7A4 jz 0x0031B875
    Push(c, c.edi);  // 0031B7AA push edi
    Push(c, c.eax);  // 0031B7AB push eax
    CallAt(c, 0x000C9D10, 0x0031B7B1);  // 0031B7AC call 0x000C9D10
    c.ebx = c.eax;  // 0031B7B1 mov ebx, eax
    Push(c, 0x30000u);  // 0031B7B3 push 0x30000
    c.edi = c.ebx + 0x7FFFu;  // 0031B7B8 lea edi, [ebx+0x7FFF]
    c.edi = c.edi & 0xFFFF8000u;  // 0031B7BE and edi, 0xFFFF8000
    Push(c, 0x80u);  // 0031B7C4 push 0x80
    Push(c, c.edi);  // 0031B7C9 push edi
    CallAt(c, 0x00093950, 0x0031B7CF);  // 0031B7CA call 0x00093950
    c.ecx = R32(c.esi + 0xC4u);  // 0031B7CF mov ecx, [esi+0xC4]
    Push(c, c.edi);  // 0031B7D5 push edi
    Push(c, c.eax);  // 0031B7D6 push eax
    Push(c, 0x0u);  // 0031B7D7 push 0x00
    Push(c, c.ecx);  // 0031B7D9 push ecx
    W32(c.esi + 0xC8u, c.eax);  // 0031B7DA mov [esi+0xC8], eax
    CallAt(c, 0x000CAFF0, 0x0031B7E5);  // 0031B7E0 call 0x000CAFF0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xC0u)));  // 0031B7E5 mov al, byte ptr [esi+0xC0]
    c.esp = c.esp + 0x20u;  // 0031B7EB add esp, 0x20
    ua = (c.eax & 0xFF);
    c.edi = Pop(c);  // 0031B7F0 pop edi
    c.ecx = c.esp + 0x28u;  // 0031B7F1 lea ecx, [esp+0x28]
    if (ua != 0) {  // 0031B7F5 jz 0x0031B812
        Push(c, 0x82B264u);  // 0031B7F7 push 0x82B264
        CallAt(c, 0x00011060, 0x0031B801);  // 0031B7FC call 0x00011060
        c.edx = R32(c.esi + 0xC8u);  // 0031B801 mov edx, [esi+0xC8]
        Push(c, c.ebx);  // 0031B807 push ebx
        Push(c, c.edx);  // 0031B808 push edx
        Push(c, 0x0u);  // 0031B809 push 0x00
        c.eax = c.esp + 0x34u;  // 0031B80B lea eax, [esp+0x34]
        Push(c, c.eax);  // 0031B80F push eax
        goto loc_0031B82B;  // 0031B810 jmp 0x0031B82B
    }
    Push(c, 0x82B25Cu);  // 0031B812 push 0x82B25C
    CallAt(c, 0x00011060, 0x0031B81C);  // 0031B817 call 0x00011060
    c.ecx = R32(c.esi + 0xC8u);  // 0031B81C mov ecx, [esi+0xC8]
    Push(c, c.ebx);  // 0031B822 push ebx
    Push(c, c.ecx);  // 0031B823 push ecx
    Push(c, 0x0u);  // 0031B824 push 0x00
    c.edx = c.esp + 0x34u;  // 0031B826 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0031B82A push edx
loc_0031B82B:
    CallAt(c, 0x000635A0, 0x0031B830);  // 0031B82B call 0x000635A0
    W32(c.esi + 0xCCu, c.eax);  // 0031B830 mov [esi+0xCC], eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xC0u)));  // 0031B836 mov al, byte ptr [esi+0xC0]
    c.esp = c.esp + 0x10u;  // 0031B83C add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 0031B841 jz 0x0031B85F
        c.eax = R32(c.esi + 0xCCu);  // 0031B843 mov eax, [esi+0xCC]
        Push(c, c.eax);  // 0031B849 push eax
        c.esi = c.esi + 0x134u;  // 0031B84A add esi, 0x134
        Push(c, c.esi);  // 0031B850 push esi
        CallAt(c, 0x0005DE20, 0x0031B856);  // 0031B851 call 0x0005DE20
        c.esp = c.esp + 0x8u;  // 0031B856 add esp, 0x08
        c.esi = Pop(c);  // 0031B859 pop esi
        c.ebx = Pop(c);  // 0031B85A pop ebx
        c.esp = c.esp + 0x40u;  // 0031B85B add esp, 0x40
        return Ret(c);  // 0031B85E ret
    }
    c.ecx = R32(c.esi + 0xCCu);  // 0031B85F mov ecx, [esi+0xCC]
    Push(c, c.ecx);  // 0031B865 push ecx
    c.esi = c.esi + 0xD0u;  // 0031B866 add esi, 0xD0
    Push(c, c.esi);  // 0031B86C push esi
    CallAt(c, 0x0005DE20, 0x0031B872);  // 0031B86D call 0x0005DE20
    c.esp = c.esp + 0x8u;  // 0031B872 add esp, 0x08
loc_0031B875:
    c.esi = Pop(c);  // 0031B875 pop esi
    c.ebx = Pop(c);  // 0031B876 pop ebx
    c.esp = c.esp + 0x40u;  // 0031B877 add esp, 0x40
    return Ret(c);  // 0031B87A ret
}

// FE_BonusWeaponLoadImage (0031CD50): loads the selected weapon image into the menu quad
void FE_BonusWeaponLoadImage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x40u;  // 0031CD50 sub esp, 0x40
    Push(c, c.ebx);  // 0031CD53 push ebx
    Push(c, c.esi);  // 0031CD54 push esi
    c.esi = c.eax;  // 0031CD55 mov esi, eax
    c.eax = R32(c.esi + 0xB4u);  // 0031CD57 mov eax, [esi+0xB4]
    if (c.eax != 0) {  // 0031CD5F jz 0x0031CD66
        CallAt(c, 0x0030DB60, 0x0031CD66);  // 0031CD61 call 0x0030DB60
    }
    CallAt(c, 0x0031CC30, 0x0031CD6B);  // 0031CD66 call 0x0031CC30
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031CD6B movsx ecx, word ptr [esi+0x22]
    c.eax = c.ecx + 0x1u;  // 0031CD6F lea eax, [ecx+0x01]
    if (int32_t(c.eax) <= int32_t(0x2u)) {  // 0031CD75 jnle 0x0031CD7E
        c.edx = 0x1u;  // 0031CD77 mov edx, 0x01
        goto loc_0031CD89;  // 0031CD7C jmp 0x0031CD89
    }
    c.edx = 0u;  // 0031CD7E xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(0x5u)) ? 1u : 0u);  // 0031CD83 setnle dl
    c.edx = c.edx + 0x2u;  // 0031CD86 add edx, 0x02
loc_0031CD89:
    c.ecx = R32(c.esi + c.ecx * 4 + 0x84u);  // 0031CD89 mov ecx, [esi+ecx*4+0x84]
    SetLow8(c.ebx, uint32_t(R8(c.esi + 0xACu)));  // 0031CD90 mov bl, byte ptr [esi+0xAC]
    ua = (c.ebx & 0xFF);
    Push(c, c.ecx);  // 0031CD98 push ecx
    Push(c, c.eax);  // 0031CD99 push eax
    Push(c, c.edx);  // 0031CD9A push edx
    c.edx = c.esp + 0x14u;  // 0031CD9B lea edx, [esp+0x14]
    if (ua != 0) {  // 0031CD9F jz 0x0031CDA8
        Push(c, 0x82B5B4u);  // 0031CDA1 push 0x82B5B4
        goto loc_0031CDAD;  // 0031CDA6 jmp 0x0031CDAD
    }
    Push(c, 0x82B598u);  // 0031CDA8 push 0x82B598
loc_0031CDAD:
    Push(c, c.edx);  // 0031CDAD push edx
    CallAt(c, 0x001EE901, 0x0031CDB3);  // 0031CDAE call 0x001EE901
    c.ecx = R32(0x95F6F4u);  // 0031CDB3 mov ecx, [0x0095F6F4]
    c.esp = c.esp + 0x14u;  // 0031CDB9 add esp, 0x14
    c.eax = c.esp + 0x8u;  // 0031CDBC lea eax, [esp+0x08]
    Push(c, c.eax);  // 0031CDC0 push eax
    Push(c, c.ecx);  // 0031CDC1 push ecx
    CallAt(c, 0x000C9D40, 0x0031CDC7);  // 0031CDC2 call 0x000C9D40
    c.esp = c.esp + 0x8u;  // 0031CDC7 add esp, 0x08
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esi + 0xB0u, c.eax);  // 0031CDCD mov [esi+0xB0], eax
    if (ua == ub) goto loc_0031CEA4;  // 0031CDD3 jz 0x0031CEA4
    Push(c, c.edi);  // 0031CDD9 push edi
    Push(c, c.eax);  // 0031CDDA push eax
    CallAt(c, 0x000C9D10, 0x0031CDE0);  // 0031CDDB call 0x000C9D10
    c.ebx = c.eax;  // 0031CDE0 mov ebx, eax
    Push(c, 0x30000u);  // 0031CDE2 push 0x30000
    c.edi = c.ebx + 0x7FFFu;  // 0031CDE7 lea edi, [ebx+0x7FFF]
    c.edi = c.edi & 0xFFFF8000u;  // 0031CDED and edi, 0xFFFF8000
    Push(c, 0x80u);  // 0031CDF3 push 0x80
    Push(c, c.edi);  // 0031CDF8 push edi
    CallAt(c, 0x00093950, 0x0031CDFE);  // 0031CDF9 call 0x00093950
    c.edx = R32(c.esi + 0xB0u);  // 0031CDFE mov edx, [esi+0xB0]
    Push(c, c.edi);  // 0031CE04 push edi
    Push(c, c.eax);  // 0031CE05 push eax
    Push(c, 0x0u);  // 0031CE06 push 0x00
    Push(c, c.edx);  // 0031CE08 push edx
    W32(c.esi + 0xB4u, c.eax);  // 0031CE09 mov [esi+0xB4], eax
    CallAt(c, 0x000CAFF0, 0x0031CE14);  // 0031CE0F call 0x000CAFF0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xACu)));  // 0031CE14 mov al, byte ptr [esi+0xAC]
    c.esp = c.esp + 0x20u;  // 0031CE1A add esp, 0x20
    ua = (c.eax & 0xFF);
    c.edi = Pop(c);  // 0031CE1F pop edi
    c.ecx = c.esp + 0x28u;  // 0031CE20 lea ecx, [esp+0x28]
    if (ua != 0) {  // 0031CE24 jz 0x0031CE41
        Push(c, 0x82B588u);  // 0031CE26 push 0x82B588
        CallAt(c, 0x00011060, 0x0031CE30);  // 0031CE2B call 0x00011060
        c.eax = R32(c.esi + 0xB4u);  // 0031CE30 mov eax, [esi+0xB4]
        Push(c, c.ebx);  // 0031CE36 push ebx
        Push(c, c.eax);  // 0031CE37 push eax
        Push(c, 0x0u);  // 0031CE38 push 0x00
        c.ecx = c.esp + 0x34u;  // 0031CE3A lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 0031CE3E push ecx
        goto loc_0031CE5A;  // 0031CE3F jmp 0x0031CE5A
    }
    Push(c, 0x82B57Cu);  // 0031CE41 push 0x82B57C
    CallAt(c, 0x00011060, 0x0031CE4B);  // 0031CE46 call 0x00011060
    c.edx = R32(c.esi + 0xB4u);  // 0031CE4B mov edx, [esi+0xB4]
    Push(c, c.ebx);  // 0031CE51 push ebx
    Push(c, c.edx);  // 0031CE52 push edx
    Push(c, 0x0u);  // 0031CE53 push 0x00
    c.eax = c.esp + 0x34u;  // 0031CE55 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0031CE59 push eax
loc_0031CE5A:
    CallAt(c, 0x000635A0, 0x0031CE5F);  // 0031CE5A call 0x000635A0
    W32(c.esi + 0xB8u, c.eax);  // 0031CE5F mov [esi+0xB8], eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xACu)));  // 0031CE65 mov al, byte ptr [esi+0xAC]
    c.esp = c.esp + 0x10u;  // 0031CE6B add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 0031CE70 jz 0x0031CE8E
        c.ecx = R32(c.esi + 0xB8u);  // 0031CE72 mov ecx, [esi+0xB8]
        Push(c, c.ecx);  // 0031CE78 push ecx
        c.esi = c.esi + 0x120u;  // 0031CE79 add esi, 0x120
        Push(c, c.esi);  // 0031CE7F push esi
        CallAt(c, 0x0005DE20, 0x0031CE85);  // 0031CE80 call 0x0005DE20
        c.esp = c.esp + 0x8u;  // 0031CE85 add esp, 0x08
        c.esi = Pop(c);  // 0031CE88 pop esi
        c.ebx = Pop(c);  // 0031CE89 pop ebx
        c.esp = c.esp + 0x40u;  // 0031CE8A add esp, 0x40
        return Ret(c);  // 0031CE8D ret
    }
    c.edx = R32(c.esi + 0xB8u);  // 0031CE8E mov edx, [esi+0xB8]
    Push(c, c.edx);  // 0031CE94 push edx
    c.esi = c.esi + 0xBCu;  // 0031CE95 add esi, 0xBC
    Push(c, c.esi);  // 0031CE9B push esi
    CallAt(c, 0x0005DE20, 0x0031CEA1);  // 0031CE9C call 0x0005DE20
    c.esp = c.esp + 0x8u;  // 0031CEA1 add esp, 0x08
loc_0031CEA4:
    c.esi = Pop(c);  // 0031CEA4 pop esi
    c.ebx = Pop(c);  // 0031CEA5 pop ebx
    c.esp = c.esp + 0x40u;  // 0031CEA6 add esp, 0x40
    return Ret(c);  // 0031CEA9 ret
}

// FE_BonusCharacterLoadImage (0031D5B0): loads the selected character image into the menu quad
void FE_BonusCharacterLoadImage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x40u;  // 0031D5B0 sub esp, 0x40
    Push(c, c.esi);  // 0031D5B3 push esi
    c.esi = c.eax;  // 0031D5B4 mov esi, eax
    c.eax = R32(c.esi + 0x78u);  // 0031D5B6 mov eax, [esi+0x78]
    if (c.eax == 0) goto loc_0031D5FA;  // 0031D5BB jz 0x0031D5FA
    CallAt(c, 0x00064660, 0x0031D5C2);  // 0031D5BD call 0x00064660
    c.eax = R32(c.esi + 0x7Cu);  // 0031D5C2 mov eax, [esi+0x7C]
    if (c.eax != 0) {  // 0031D5C7 jz 0x0031D5D2
        Push(c, c.eax);  // 0031D5C9 push eax
        CallAt(c, 0x00063630, 0x0031D5CF);  // 0031D5CA call 0x00063630
        c.esp = c.esp + 0x4u;  // 0031D5CF add esp, 0x04
    }
    c.eax = R32(c.esi + 0x74u);  // 0031D5D2 mov eax, [esi+0x74]
    if (c.eax == 0xFFFFFFFFu) goto loc_0031D5F3;  // 0031D5D8 jz 0x0031D5F3
    Push(c, c.eax);  // 0031D5DA push eax
    CallAt(c, 0x000CAC90, 0x0031D5E0);  // 0031D5DB call 0x000CAC90
    c.eax = R32(c.esi + 0x78u);  // 0031D5E0 mov eax, [esi+0x78]
    c.esp = c.esp + 0x4u;  // 0031D5E3 add esp, 0x04
    if (c.eax == 0) goto loc_0031D5F3;  // 0031D5E8 jz 0x0031D5F3
    Push(c, c.eax);  // 0031D5EA push eax
    CallAt(c, 0x000939B0, 0x0031D5F0);  // 0031D5EB call 0x000939B0
    c.esp = c.esp + 0x4u;  // 0031D5F0 add esp, 0x04
loc_0031D5F3:
    W32(c.esi + 0x78u, 0x0u);  // 0031D5F3 mov dword ptr [esi+0x78], 0x00
loc_0031D5FA:
    CallAt(c, 0x0030DBC0, 0x0031D5FF);  // 0031D5FA call 0x0030DBC0
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031D5FF movsx eax, word ptr [esi+0x22]
    c.eax = c.eax + 1u;  // 0031D603 inc eax
    Push(c, c.eax);  // 0031D604 push eax
    c.ecx = c.esp + 0x8u;  // 0031D605 lea ecx, [esp+0x08]
    Push(c, 0x82B7D0u);  // 0031D609 push 0x82B7D0
    Push(c, c.ecx);  // 0031D60E push ecx
    CallAt(c, 0x001EE901, 0x0031D614);  // 0031D60F call 0x001EE901
    c.eax = R32(0x95F6F4u);  // 0031D614 mov eax, [0x0095F6F4]
    c.edx = c.esp + 0x10u;  // 0031D619 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0031D61D push edx
    Push(c, c.eax);  // 0031D61E push eax
    CallAt(c, 0x000C9D40, 0x0031D624);  // 0031D61F call 0x000C9D40
    c.esp = c.esp + 0x14u;  // 0031D624 add esp, 0x14
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esi + 0x74u, c.eax);  // 0031D62A mov [esi+0x74], eax
    if (ua != ub) {  // 0031D62D jz 0x0031D69C
        Push(c, c.ebx);  // 0031D62F push ebx
        Push(c, c.edi);  // 0031D630 push edi
        Push(c, c.eax);  // 0031D631 push eax
        CallAt(c, 0x000C9D10, 0x0031D637);  // 0031D632 call 0x000C9D10
        c.ebx = c.eax;  // 0031D637 mov ebx, eax
        Push(c, 0x30000u);  // 0031D639 push 0x30000
        c.edi = c.ebx + 0x7FFFu;  // 0031D63E lea edi, [ebx+0x7FFF]
        c.edi = c.edi & 0xFFFF8000u;  // 0031D644 and edi, 0xFFFF8000
        Push(c, 0x80u);  // 0031D64A push 0x80
        Push(c, c.edi);  // 0031D64F push edi
        CallAt(c, 0x00093950, 0x0031D655);  // 0031D650 call 0x00093950
        c.ecx = R32(c.esi + 0x74u);  // 0031D655 mov ecx, [esi+0x74]
        Push(c, c.edi);  // 0031D658 push edi
        Push(c, c.eax);  // 0031D659 push eax
        Push(c, 0x0u);  // 0031D65A push 0x00
        Push(c, c.ecx);  // 0031D65C push ecx
        W32(c.esi + 0x78u, c.eax);  // 0031D65D mov [esi+0x78], eax
        CallAt(c, 0x000CAFF0, 0x0031D665);  // 0031D660 call 0x000CAFF0
        c.esp = c.esp + 0x20u;  // 0031D665 add esp, 0x20
        Push(c, 0x82B7C8u);  // 0031D668 push 0x82B7C8
        c.ecx = c.esp + 0x30u;  // 0031D66D lea ecx, [esp+0x30]
        CallAt(c, 0x00011060, 0x0031D676);  // 0031D671 call 0x00011060
        c.edx = R32(c.esi + 0x78u);  // 0031D676 mov edx, [esi+0x78]
        Push(c, c.ebx);  // 0031D679 push ebx
        Push(c, c.edx);  // 0031D67A push edx
        c.eax = c.esp + 0x34u;  // 0031D67B lea eax, [esp+0x34]
        Push(c, 0x0u);  // 0031D67F push 0x00
        Push(c, c.eax);  // 0031D681 push eax
        CallAt(c, 0x000635A0, 0x0031D687);  // 0031D682 call 0x000635A0
        W32(c.esi + 0x7Cu, c.eax);  // 0031D687 mov [esi+0x7C], eax
        Push(c, c.eax);  // 0031D68A push eax
        c.esi = c.esi + 0x80u;  // 0031D68B add esi, 0x80
        Push(c, c.esi);  // 0031D691 push esi
        CallAt(c, 0x0005DE20, 0x0031D697);  // 0031D692 call 0x0005DE20
        c.esp = c.esp + 0x18u;  // 0031D697 add esp, 0x18
        c.edi = Pop(c);  // 0031D69A pop edi
        c.ebx = Pop(c);  // 0031D69B pop ebx
    }
    c.esi = Pop(c);  // 0031D69C pop esi
    c.esp = c.esp + 0x40u;  // 0031D69D add esp, 0x40
    return Ret(c);  // 0031D6A0 ret
}

// FE_BonusMainLoadImage (0031D9D0): loads the selected bonus materials image into the menu quad
void FE_BonusMainLoadImage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x40u;  // 0031D9D0 sub esp, 0x40
    Push(c, c.esi);  // 0031D9D3 push esi
    c.esi = c.eax;  // 0031D9D4 mov esi, eax
    c.eax = R32(c.esi + 0x8Cu);  // 0031D9D6 mov eax, [esi+0x8C]
    if (c.eax != 0) {  // 0031D9DE jz 0x0031D9E5
        CallAt(c, 0x0030DCC0, 0x0031D9E5);  // 0031D9E0 call 0x0030DCC0
    }
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x22u)));  // 0031D9E5 mov ax, word ptr [esi+0x22]
    if ((c.eax & 0xFFFF) != 0x1u) goto loc_0031DA55;  // 0031D9ED jnz 0x0031DA55
    c.ecx = R32(0x95F5DCu);  // 0031D9EF mov ecx, [0x0095F5DC]
    if (c.ecx == 0) {  // 0031D9F7 jnz 0x0031DA02
        SetLow8(c.eax, uint32_t(R8(0x95EE00u)));  // 0031D9F9 mov al, byte ptr [0x0095EE00]
        if ((c.eax & 0xFF) == 0) goto loc_0031DA23;  // 0031DA00 jz 0x0031DA23
    }
    ua = c.ecx; ub = 0x1u;
    c.eax = 0x2u;  // 0031DA05 mov eax, 0x02
    if (ua == ub) {  // 0031DA0A jnz 0x0031DA11
        c.eax = 0x3u;  // 0031DA0C mov eax, 0x03
    }
    c.ecx = R32(c.esi + 0x7Cu);  // 0031DA11 mov ecx, [esi+0x7C]
    c.ecx = c.ecx + c.eax;  // 0031DA14 add ecx, eax
    Push(c, c.ecx);  // 0031DA16 push ecx
    Push(c, 0x82B9DCu);  // 0031DA17 push 0x82B9DC
    c.edx = c.esp + 0xCu;  // 0031DA1C lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0031DA20 push edx
    goto loc_0031DA64;  // 0031DA21 jmp 0x0031DA64
loc_0031DA23:
    c.eax = R32(c.esi + 0x7Cu);  // 0031DA23 mov eax, [esi+0x7C]
    c.eax = c.eax + 1u;  // 0031DA26 inc eax
    if (c.eax == 0x1u) {  // 0031DA2A jnz 0x0031DA3E
        c.eax = 0x2u;  // 0031DA2C mov eax, 0x02
        Push(c, c.eax);  // 0031DA31 push eax
        Push(c, 0x82B9DCu);  // 0031DA32 push 0x82B9DC
        c.eax = c.esp + 0xCu;  // 0031DA37 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0031DA3B push eax
        goto loc_0031DA64;  // 0031DA3C jmp 0x0031DA64
    }
    if (c.eax == 0x2u) {  // 0031DA41 jnz 0x0031DA48
        c.eax = 0x1u;  // 0031DA43 mov eax, 0x01
    }
    Push(c, c.eax);  // 0031DA48 push eax
    Push(c, 0x82B9DCu);  // 0031DA49 push 0x82B9DC
    c.eax = c.esp + 0xCu;  // 0031DA4E lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0031DA52 push eax
    goto loc_0031DA64;  // 0031DA53 jmp 0x0031DA64
loc_0031DA55:
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0031DA55 movsx eax, ax
    c.eax = c.eax + 1u;  // 0031DA58 inc eax
    Push(c, c.eax);  // 0031DA59 push eax
    Push(c, 0x82B9C4u);  // 0031DA5A push 0x82B9C4
    c.ecx = c.esp + 0xCu;  // 0031DA5F lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0031DA63 push ecx
loc_0031DA64:
    CallAt(c, 0x001EE901, 0x0031DA69);  // 0031DA64 call 0x001EE901
    c.eax = R32(0x95F6F4u);  // 0031DA69 mov eax, [0x0095F6F4]
    c.esp = c.esp + 0xCu;  // 0031DA6E add esp, 0x0C
    c.edx = c.esp + 0x4u;  // 0031DA71 lea edx, [esp+0x04]
    Push(c, c.edx);  // 0031DA75 push edx
    Push(c, c.eax);  // 0031DA76 push eax
    CallAt(c, 0x000C9D40, 0x0031DA7C);  // 0031DA77 call 0x000C9D40
    c.esp = c.esp + 0x8u;  // 0031DA7C add esp, 0x08
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esi + 0x88u, c.eax);  // 0031DA82 mov [esi+0x88], eax
    if (ua != ub) {  // 0031DA88 jz 0x0031DB03
        Push(c, c.ebx);  // 0031DA8A push ebx
        Push(c, c.edi);  // 0031DA8B push edi
        Push(c, c.eax);  // 0031DA8C push eax
        CallAt(c, 0x000C9D10, 0x0031DA92);  // 0031DA8D call 0x000C9D10
        c.ebx = c.eax;  // 0031DA92 mov ebx, eax
        Push(c, 0x30000u);  // 0031DA94 push 0x30000
        c.edi = c.ebx + 0x7FFFu;  // 0031DA99 lea edi, [ebx+0x7FFF]
        c.edi = c.edi & 0xFFFF8000u;  // 0031DA9F and edi, 0xFFFF8000
        Push(c, 0x80u);  // 0031DAA5 push 0x80
        Push(c, c.edi);  // 0031DAAA push edi
        CallAt(c, 0x00093950, 0x0031DAB0);  // 0031DAAB call 0x00093950
        c.ecx = R32(c.esi + 0x88u);  // 0031DAB0 mov ecx, [esi+0x88]
        Push(c, c.edi);  // 0031DAB6 push edi
        Push(c, c.eax);  // 0031DAB7 push eax
        Push(c, 0x0u);  // 0031DAB8 push 0x00
        Push(c, c.ecx);  // 0031DABA push ecx
        W32(c.esi + 0x8Cu, c.eax);  // 0031DABB mov [esi+0x8C], eax
        CallAt(c, 0x000CAFF0, 0x0031DAC6);  // 0031DAC1 call 0x000CAFF0
        c.esp = c.esp + 0x20u;  // 0031DAC6 add esp, 0x20
        Push(c, 0x82B9BCu);  // 0031DAC9 push 0x82B9BC
        c.ecx = c.esp + 0x30u;  // 0031DACE lea ecx, [esp+0x30]
        CallAt(c, 0x00011060, 0x0031DAD7);  // 0031DAD2 call 0x00011060
        c.edx = R32(c.esi + 0x8Cu);  // 0031DAD7 mov edx, [esi+0x8C]
        Push(c, c.ebx);  // 0031DADD push ebx
        Push(c, c.edx);  // 0031DADE push edx
        c.eax = c.esp + 0x34u;  // 0031DADF lea eax, [esp+0x34]
        Push(c, 0x0u);  // 0031DAE3 push 0x00
        Push(c, c.eax);  // 0031DAE5 push eax
        CallAt(c, 0x000635A0, 0x0031DAEB);  // 0031DAE6 call 0x000635A0
        W32(c.esi + 0x90u, c.eax);  // 0031DAEB mov [esi+0x90], eax
        Push(c, c.eax);  // 0031DAF1 push eax
        c.esi = c.esi + 0x94u;  // 0031DAF2 add esi, 0x94
        Push(c, c.esi);  // 0031DAF8 push esi
        CallAt(c, 0x0005DE20, 0x0031DAFE);  // 0031DAF9 call 0x0005DE20
        c.esp = c.esp + 0x18u;  // 0031DAFE add esp, 0x18
        c.edi = Pop(c);  // 0031DB01 pop edi
        c.ebx = Pop(c);  // 0031DB02 pop ebx
    }
    c.esi = Pop(c);  // 0031DB03 pop esi
    c.esp = c.esp + 0x40u;  // 0031DB04 add esp, 0x40
    return Ret(c);  // 0031DB07 ret
}

// UIText_MoveLinesBy (00320510): moves every text line by an offset
void UIText_MoveLinesBy(X86Context& c) {
    c.eax = R32(c.ecx + 0x78u);  // 00320510 mov eax, [ecx+0x78]
    c.edx = 0u;  // 00320513 xor edx, edx
    if (int32_t(c.eax) <= 0) goto loc_0032056A;  // 00320517 jle 0x0032056A
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00320519 movss xmm0, dword ptr [esp+0x08]
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 0032051F movss xmm1, dword ptr [esp+0x04]
    Push(c, c.esi);  // 00320525 push esi
    Push(c, c.edi);  // 00320526 push edi
    c.esi = 0u;  // 00320527 xor esi, esi
    c.esp = c.esp;  // 00320529 lea esp, [esp]
loc_00320530:
    c.eax = R32(c.ecx + 0x80u);  // 00320530 mov eax, [ecx+0x80]
    LoadSS(c, 2, R32(c.esi + c.eax * 1 + 0x4u));  // 00320536 movss xmm2, dword ptr [esi+eax*1+0x04]
    c.edi = R32(c.esi + c.eax * 1 + 0xCu);  // 0032053C mov edi, [esi+eax*1+0x0C]
    c.eax = c.esi + c.eax * 1 + 0x4u;  // 00320540 lea eax, [esi+eax*1+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];  // 00320544 addss xmm2, xmm1
    W32(c.eax, c.xmm[2].u[0]);  // 00320548 movss [eax], xmm2
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 0032054C movss xmm2, dword ptr [eax+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 00320551 addss xmm2, xmm0
    W32(c.eax + 0x4u, c.xmm[2].u[0]);  // 00320555 movss [eax+0x04], xmm2
    W32(c.eax + 0x8u, c.edi);  // 0032055A mov [eax+0x08], edi
    c.eax = R32(c.ecx + 0x78u);  // 0032055D mov eax, [ecx+0x78]
    c.edx = c.edx + 1u;  // 00320560 inc edx
    c.esi = c.esi + 0x20u;  // 00320561 add esi, 0x20
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_00320530;  // 00320566 jl 0x00320530
    c.edi = Pop(c);  // 00320568 pop edi
    c.esi = Pop(c);  // 00320569 pop esi
loc_0032056A:
    return Ret(c, 0x8);  // 0032056A ret 0x08
}

// UIText_SetScale (003205C0): sets the text scale, rescales every glyph advance and lays the lines out again
void UIText_SetScale(X86Context& c) {
    uint32_t ua = 0;
    LoadSS(c, 0, R32(c.ecx + 0x38u));  // 003205C0 movss xmm0, dword ptr [ecx+0x38]
    c.xmm[2] = X86Xmm{};  // 003205C5 xorps xmm2, xmm2
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 003205C8 movss xmm1, dword ptr [esp+0x04]
    c.esp = c.esp - 0xCu;  // 003205CE sub esp, 0x0C
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 003205D4 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 003205D8 jp 0x003205E4
        LoadSS(c, 0, R32(0x83EB20u));  // 003205DA movss xmm0, dword ptr [0x0083EB20]
        goto loc_003205EC;  // 003205E2 jmp 0x003205EC
    }
    c.xmm[0] = c.xmm[1];  // 003205E4 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.ecx + 0x38u);  // 003205E7 divss xmm0, [ecx+0x38]
loc_003205EC:
    W32(c.esp, c.xmm[1].u[0]);  // 003205EC movss [esp], xmm1
    c.eax = R32(c.esp);  // 003205F1 mov eax, [esp]
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 003205F4 movss xmm1, dword ptr [esp+0x14]
    W32(c.ecx + 0x38u, c.eax);  // 003205FA mov [ecx+0x38], eax
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 003205FD movss [esp+0x04], xmm1
    c.edx = R32(c.esp + 0x4u);  // 00320603 mov edx, [esp+0x04]
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 00320607 movss [esp+0x08], xmm2
    c.eax = R32(c.esp + 0x8u);  // 0032060D mov eax, [esp+0x08]
    W32(c.ecx + 0x3Cu, c.edx);  // 00320611 mov [ecx+0x3C], edx
    Push(c, c.ebx);  // 00320614 push ebx
    W32(c.ecx + 0x40u, c.eax);  // 00320615 mov [ecx+0x40], eax
    c.eax = R32(c.ecx + 0x78u);  // 00320618 mov eax, [ecx+0x78]
    c.ebx = 0u;  // 0032061B xor ebx, ebx
    ua = c.eax;
    Push(c, c.esi);  // 0032061F push esi
    if (int32_t(ua) <= 0) goto loc_00320672;  // 00320620 jle 0x00320672
    Push(c, c.ebp);  // 00320622 push ebp
    c.esi = 0u;  // 00320623 xor esi, esi
    Push(c, c.edi);  // 00320625 push edi
    goto loc_00320630;  // 00320626 jmp 0x00320630
loc_00320630:
    c.eax = R32(c.ecx + 0x80u);  // 00320630 mov eax, [ecx+0x80]
    c.edi = R32(c.eax + c.esi * 1 + 0x1Cu);  // 00320636 mov edi, [eax+esi*1+0x1C]
    c.eax = c.eax + c.esi;  // 0032063A add eax, esi
    c.edx = 0u;  // 0032063C xor edx, edx
    if (int32_t(c.edi) <= 0) goto loc_00320665;  // 00320640 jle 0x00320665
loc_00320642:
    c.edi = R32(c.eax + 0x18u);  // 00320642 mov edi, [eax+0x18]
    c.ebp = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + c.edx * 4 + 0x2u)))));  // 00320645 movsx ebp, word ptr [edi+edx*4+0x02]
    c.edi = c.edi + c.edx * 4 + 0x2u;  // 0032064A lea edi, [edi+edx*4+0x02]
    c.xmm[1].f[0] = float(int32_t(c.ebp));  // 0032064E cvtsi2ss xmm1, ebp
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00320652 mulss xmm1, xmm0
    c.ebp = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 00320656 cvttss2si ebp, xmm1
    W16(c.edi, uint16_t((c.ebp & 0xFFFF)));  // 0032065A mov word ptr [edi], bp
    c.edi = R32(c.eax + 0x1Cu);  // 0032065D mov edi, [eax+0x1C]
    c.edx = c.edx + 1u;  // 00320660 inc edx
    if (int32_t(c.edx) < int32_t(c.edi)) goto loc_00320642;  // 00320663 jl 0x00320642
loc_00320665:
    c.eax = R32(c.ecx + 0x78u);  // 00320665 mov eax, [ecx+0x78]
    c.ebx = c.ebx + 1u;  // 00320668 inc ebx
    c.esi = c.esi + 0x20u;  // 00320669 add esi, 0x20
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_00320630;  // 0032066E jl 0x00320630
    c.edi = Pop(c);  // 00320670 pop edi
    c.ebp = Pop(c);  // 00320671 pop ebp
loc_00320672:
    c.esi = c.ecx;  // 00320672 mov esi, ecx
    CallAt(c, 0x003202E0, 0x00320679);  // 00320674 call 0x003202E0
    c.esi = Pop(c);  // 00320679 pop esi
    c.ebx = Pop(c);  // 0032067A pop ebx
    c.esp = c.esp + 0xCu;  // 0032067B add esp, 0x0C
    return Ret(c, 0x8);  // 0032067E ret 0x08
}

// FE_SetDifficulty (0032D800): sets the skill level from the difficulty menu choice, stops sounds and the movie, stores the chosen chapter
void FE_SetDifficulty(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 0032D800 sub eax, 0x00
    Push(c, c.ebx);  // 0032D803 push ebx
    c.ebx = 0x1u;  // 0032D804 mov ebx, 0x01
    if (ua != ub) {  // 0032D809 jz 0x0032D82F
        c.eax = c.eax - 1u;  // 0032D80B dec eax
        if (c.eax != 0) {  // 0032D80C jz 0x0032D822
            c.eax = c.eax - 1u;  // 0032D80E dec eax
            if (c.eax != 0) goto loc_0032D881;  // 0032D80F jnz 0x0032D881
            CallAt(c, 0x002C5140, 0x0032D816);  // 0032D811 call 0x002C5140
            W32(0x8DCE50u, 0x2u);  // 0032D816 mov dword ptr [0x008DCE50], 0x02
            goto loc_0032D83E;  // 0032D820 jmp 0x0032D83E
        }
        CallAt(c, 0x002C51A0, 0x0032D827);  // 0032D822 call 0x002C51A0
        W32(0x8DCE50u, c.ebx);  // 0032D827 mov [0x008DCE50], ebx
        goto loc_0032D83E;  // 0032D82D jmp 0x0032D83E
    }
    CallAt(c, 0x002C5200, 0x0032D834);  // 0032D82F call 0x002C5200
    W32(0x8DCE50u, 0x0u);  // 0032D834 mov dword ptr [0x008DCE50], 0x00
loc_0032D83E:
    W8(0x940178u, uint8_t((c.ebx & 0xFF)));  // 0032D83E mov byte ptr [0x00940178], bl
    c.ebx = R32(0x95F4C4u);  // 0032D844 mov ebx, [0x0095F4C4]
    CallAt(c, 0x002C8D60, 0x0032D84F);  // 0032D84A call 0x002C8D60
    Push(c, 0x0u);  // 0032D84F push 0x00
    CallAt(c, 0x00316320, 0x0032D856);  // 0032D851 call 0x00316320
    c.eax = R32(c.esi + 0x48u);  // 0032D856 mov eax, [esi+0x48]
    W32(0x95F920u, c.eax);  // 0032D859 mov [0x0095F920], eax
    c.eax = R32(c.esi + 0x48u);  // 0032D85E mov eax, [esi+0x48]
    c.esp = c.esp + 0x4u;  // 0032D861 add esp, 0x04
    ua = c.eax;
    W32(0x8DCE48u, c.eax);  // 0032D866 mov [0x008DCE48], eax
    if (int32_t(ua) < 0) {  // 0032D86B jnl 0x0032D874
        c.eax = 0u;  // 0032D86D xor eax, eax
        W32(0x8DCE48u, c.eax);  // 0032D86F mov [0x008DCE48], eax
    }
    if (int32_t(R32(0x8DCE44u)) >= int32_t(c.eax)) goto loc_0032D881;  // 0032D87A jnl 0x0032D881
    W32(0x8DCE44u, c.eax);  // 0032D87C mov [0x008DCE44], eax
loc_0032D881:
    c.ebx = Pop(c);  // 0032D881 pop ebx
    return Ret(c);  // 0032D882 ret
}

// SpecialMaterialsMenu_PlayMovie (00333060): stops audio and the old movie, frees the image, plays a movie, reloads the image
void SpecialMaterialsMenu_PlayMovie(X86Context& c) {
    Push(c, c.esi);  // 00333060 push esi
    c.esi = R32(0x95F4CCu);  // 00333061 mov esi, [0x0095F4CC]
    CallAt(c, 0x002C8BC0, 0x0033306C);  // 00333067 call 0x002C8BC0
    CallAt(c, 0x000C3700, 0x00333071);  // 0033306C call 0x000C3700
    Push(c, 0x1u);  // 00333071 push 0x01
    CallAt(c, 0x00316320, 0x00333078);  // 00333073 call 0x00316320
    c.esp = c.esp + 0x4u;  // 00333078 add esp, 0x04
    CallAt(c, 0x00064660, 0x00333080);  // 0033307B call 0x00064660
    c.eax = R32(c.edi + 0x64u);  // 00333080 mov eax, [edi+0x64]
    if (c.eax != 0) {  // 00333085 jz 0x00333090
        Push(c, c.eax);  // 00333087 push eax
        CallAt(c, 0x00063630, 0x0033308D);  // 00333088 call 0x00063630
        c.esp = c.esp + 0x4u;  // 0033308D add esp, 0x04
    }
    c.eax = R32(c.edi + 0x5Cu);  // 00333090 mov eax, [edi+0x5C]
    if (c.eax == 0xFFFFFFFFu) goto loc_003330B1;  // 00333096 jz 0x003330B1
    Push(c, c.eax);  // 00333098 push eax
    CallAt(c, 0x000CAC90, 0x0033309E);  // 00333099 call 0x000CAC90
    c.eax = R32(c.edi + 0x60u);  // 0033309E mov eax, [edi+0x60]
    c.esp = c.esp + 0x4u;  // 003330A1 add esp, 0x04
    if (c.eax == 0) goto loc_003330B1;  // 003330A6 jz 0x003330B1
    Push(c, c.eax);  // 003330A8 push eax
    CallAt(c, 0x000939B0, 0x003330AE);  // 003330A9 call 0x000939B0
    c.esp = c.esp + 0x4u;  // 003330AE add esp, 0x04
loc_003330B1:
    c.esi = R32(c.esp + 0x8u);  // 003330B1 mov esi, [esp+0x08]
    W32(c.edi + 0x60u, 0x0u);  // 003330B5 mov dword ptr [edi+0x60], 0x00
    W8(c.edi + 0x3Cu, uint8_t(0x1u));  // 003330BC mov byte ptr [edi+0x3C], 0x01
    Push(c, 0x82DFEBu);  // 003330C0 push 0x82DFEB
    W8(0x8DCE8Du, uint8_t(0x1u));  // 003330C5 mov byte ptr [0x008DCE8D], 0x01
    CallAt(c, 0x00332230, 0x003330D1);  // 003330CC call 0x00332230
    c.esp = c.esp + 0x4u;  // 003330D1 add esp, 0x04
    c.eax = c.edi;  // 003330D4 mov eax, edi
    W32(c.edi + 0x44u, 0x5u);  // 003330D6 mov dword ptr [edi+0x44], 0x05
    W8(c.edi + 0x3Cu, uint8_t(0x0u));  // 003330DD mov byte ptr [edi+0x3C], 0x00
    CallAt(c, 0x0031A900, 0x003330E6);  // 003330E1 call 0x0031A900
    c.esi = Pop(c);  // 003330E6 pop esi
    return Ret(c, 0x4);  // 003330E7 ret 0x04
}

// ProfileDlg_ShowDeleteWarning (003348F0): shows MEM_XBOX_DELETE_WARNING and rescans the save slots for the profile menu
void ProfileDlg_ShowDeleteWarning(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F900u);  // 003348F0 mov eax, [0x0095F900]
    Push(c, c.edi);  // 003348F5 push edi
    Push(c, 0x1u);  // 003348F6 push 0x01
    Push(c, 0x82DFEBu);  // 003348F8 push 0x82DFEB
    Push(c, 0x0u);  // 003348FD push 0x00
    Push(c, 0x0u);  // 003348FF push 0x00
    Push(c, c.eax);  // 00334901 push eax
    c.eax = 0x82ADC4u;  // 00334902 mov eax, 0x82ADC4
    CallAt(c, 0x003319E0, 0x0033490C);  // 00334907 call 0x003319E0
    c.eax = R32(0x95F900u);  // 0033490C mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00334911 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00334914 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 00334918 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0033491B setnz cl
    SetLow8(c.eax, 0x1u);  // 0033491E mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 00334920 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00334928);  // 00334923 call 0x0031F4B0
    c.eax = R32(0x95F8F8u);  // 00334928 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0033492D mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x3Cu);  // 00334930 mov edx, [ecx+0x3C]
    W32(c.edx + 0x48u, 0x2u);  // 00334933 mov dword ptr [edx+0x48], 0x02
    c.eax = R32(0x95F8F8u);  // 0033493A mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 0033493F mov ecx, [eax+0x04]
    c.eax = R32(0x95F480u);  // 00334942 mov eax, [0x0095F480]
    c.edx = R32(c.ecx + 0x3Cu);  // 00334947 mov edx, [ecx+0x3C]
    Push(c, c.eax);  // 0033494A push eax
    W8(c.edx + 0x34u, uint8_t(0x1u));  // 0033494B mov byte ptr [edx+0x34], 0x01
    CallAt(c, 0x0032D200, 0x00334954);  // 0033494F call 0x0032D200
    SetLow8(c.eax, 0u);  // 00334954 xor al, al
    c.edi = Pop(c);  // 00334956 pop edi
    return Ret(c);  // 00334957 ret
}

// FE_CheckLoadStorage (00334B10): sets up the save request and shows MEM_XBOX_LOAD_WARNING when the storage check fails
void FE_CheckLoadStorage(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F480u);  // 00334B10 mov eax, [0x0095F480]
    Push(c, c.esi);  // 00334B15 push esi
    c.esi = c.eax;  // 00334B16 mov esi, eax
    W8(0x8D50DDu, uint8_t(0x0u));  // 00334B18 mov byte ptr [0x008D50DD], 0x00
    CallAt(c, 0x0031ACF0, 0x00334B24);  // 00334B1F call 0x0031ACF0
    c.esi = c.esi + 0x4u;  // 00334B24 add esi, 0x04
    Push(c, c.esi);  // 00334B27 push esi
    CallAt(c, 0x000D26F0, 0x00334B2D);  // 00334B28 call 0x000D26F0
    c.esp = c.esp + 0x4u;  // 00334B2D add esp, 0x04
    ua = c.eax;
    c.esi = Pop(c);  // 00334B32 pop esi
    if (ua == 0) {  // 00334B33 jnz 0x00334B6C
        Push(c, c.edi);  // 00334B35 push edi
        Push(c, 0x1u);  // 00334B36 push 0x01
        Push(c, 0x82DFEBu);  // 00334B38 push 0x82DFEB
        Push(c, c.eax);  // 00334B3D push eax
        Push(c, c.eax);  // 00334B3E push eax
        c.eax = R32(0x95F900u);  // 00334B3F mov eax, [0x0095F900]
        Push(c, c.eax);  // 00334B44 push eax
        c.eax = 0x82ADF4u;  // 00334B45 mov eax, 0x82ADF4
        CallAt(c, 0x003319E0, 0x00334B4F);  // 00334B4A call 0x003319E0
        c.eax = R32(0x95F900u);  // 00334B4F mov eax, [0x0095F900]
        c.edx = R32(c.eax + 0xCu);  // 00334B54 mov edx, [eax+0x0C]
        c.ecx = 0u;  // 00334B57 xor ecx, ecx
        ua = c.edx;
        c.edx = R32(c.eax + 0x4u);  // 00334B5B mov edx, [eax+0x04]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00334B5E setnz cl
        SetLow8(c.eax, 0x1u);  // 00334B61 mov al, 0x01
        c.edi = R32(c.edx + c.ecx * 4);  // 00334B63 mov edi, [edx+ecx*4]
        CallAt(c, 0x0031F4B0, 0x00334B6B);  // 00334B66 call 0x0031F4B0
        c.edi = Pop(c);  // 00334B6B pop edi
    }
    return Ret(c);  // 00334B6C ret
}

// PauseMenu_UnpauseA (00335B10): unpauses from a pause screen: fade in, cl_paused and cg_norender to 0, resume sounds, clear keys
void PauseMenu_UnpauseA(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x38u)));  // 00335B10 mov al, byte ptr [ecx+0x38]
    if ((c.eax & 0xFF) != 0) {  // 00335B15 jz 0x00335B79
        W8(0x9403F4u, uint8_t(0x0u));  // 00335B17 mov byte ptr [0x009403F4], 0x00
        CallAt(c, 0x0032D890, 0x00335B23);  // 00335B1E call 0x0032D890
        Push(c, 0x1u);  // 00335B23 push 0x01
        Push(c, 0x82E098u);  // 00335B25 push 0x82E098
        Push(c, 0x82CA00u);  // 00335B2A push 0x82CA00
        CallAt(c, 0x0029C030, 0x00335B34);  // 00335B2F call 0x0029C030
        c.eax = 0x82BC74u;  // 00335B34 mov eax, 0x82BC74
        CallAt(c, 0x002AABB0, 0x00335B3E);  // 00335B39 call 0x002AABB0
        Push(c, 0x1u);  // 00335B3E push 0x01
        Push(c, 0x82E098u);  // 00335B40 push 0x82E098
        Push(c, 0x82BC68u);  // 00335B45 push 0x82BC68
        CallAt(c, 0x0029C030, 0x00335B4F);  // 00335B4A call 0x0029C030
        c.eax = R32(0x95F4C4u);  // 00335B4F mov eax, [0x0095F4C4]
        c.esp = c.esp + 0x18u;  // 00335B54 add esp, 0x18
        W8(0x95F919u, uint8_t(0x0u));  // 00335B57 mov byte ptr [0x0095F919], 0x00
        CallAt(c, 0x002C8D30, 0x00335B63);  // 00335B5E call 0x002C8D30
        c.eax = R32(0x95F4C4u);  // 00335B63 mov eax, [0x0095F4C4]
        CallAt(c, 0x002B6BA0, 0x00335B6D);  // 00335B68 call 0x002B6BA0
        W32(0x92BDF4u, R32(0x92BDF4u) & 0xFFFFFFFDu);  // 00335B6D and dword ptr [0x0092BDF4], 0xFFFFFFFD
        CallAt(c, 0x002D57C0, 0x00335B79);  // 00335B74 call 0x002D57C0
    }
    return Ret(c, 0x4);  // 00335B79 ret 0x04
}

// PauseMenu_UnpauseB (00335B80): unpauses from a pause screen: fade in, cl_paused and cg_norender to 0, resume sounds, clear keys
void PauseMenu_UnpauseB(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x38u)));  // 00335B80 mov al, byte ptr [ecx+0x38]
    if ((c.eax & 0xFF) != 0) {  // 00335B85 jz 0x00335BE9
        W8(0x9403F4u, uint8_t(0x0u));  // 00335B87 mov byte ptr [0x009403F4], 0x00
        CallAt(c, 0x0032D890, 0x00335B93);  // 00335B8E call 0x0032D890
        Push(c, 0x1u);  // 00335B93 push 0x01
        Push(c, 0x82E098u);  // 00335B95 push 0x82E098
        Push(c, 0x82CA00u);  // 00335B9A push 0x82CA00
        CallAt(c, 0x0029C030, 0x00335BA4);  // 00335B9F call 0x0029C030
        c.eax = 0x82BC74u;  // 00335BA4 mov eax, 0x82BC74
        CallAt(c, 0x002AABB0, 0x00335BAE);  // 00335BA9 call 0x002AABB0
        Push(c, 0x1u);  // 00335BAE push 0x01
        Push(c, 0x82E098u);  // 00335BB0 push 0x82E098
        Push(c, 0x82BC68u);  // 00335BB5 push 0x82BC68
        CallAt(c, 0x0029C030, 0x00335BBF);  // 00335BBA call 0x0029C030
        c.eax = R32(0x95F4C4u);  // 00335BBF mov eax, [0x0095F4C4]
        c.esp = c.esp + 0x18u;  // 00335BC4 add esp, 0x18
        W8(0x95F919u, uint8_t(0x0u));  // 00335BC7 mov byte ptr [0x0095F919], 0x00
        CallAt(c, 0x002C8D30, 0x00335BD3);  // 00335BCE call 0x002C8D30
        c.eax = R32(0x95F4C4u);  // 00335BD3 mov eax, [0x0095F4C4]
        CallAt(c, 0x002B6BA0, 0x00335BDD);  // 00335BD8 call 0x002B6BA0
        W32(0x92BDF4u, R32(0x92BDF4u) & 0xFFFFFFFDu);  // 00335BDD and dword ptr [0x0092BDF4], 0xFFFFFFFD
        CallAt(c, 0x002D57C0, 0x00335BE9);  // 00335BE4 call 0x002D57C0
    }
    return Ret(c, 0x4);  // 00335BE9 ret 0x04
}

// PauseMenu_UnpauseC (00335BF0): unpauses from a pause screen: fade in, cl_paused and cg_norender to 0, resume sounds, clear keys
void PauseMenu_UnpauseC(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x38u)));  // 00335BF0 mov al, byte ptr [ecx+0x38]
    if ((c.eax & 0xFF) != 0) {  // 00335BF5 jz 0x00335C59
        W8(0x9403F4u, uint8_t(0x0u));  // 00335BF7 mov byte ptr [0x009403F4], 0x00
        CallAt(c, 0x0032D890, 0x00335C03);  // 00335BFE call 0x0032D890
        Push(c, 0x1u);  // 00335C03 push 0x01
        Push(c, 0x82E098u);  // 00335C05 push 0x82E098
        Push(c, 0x82CA00u);  // 00335C0A push 0x82CA00
        CallAt(c, 0x0029C030, 0x00335C14);  // 00335C0F call 0x0029C030
        c.eax = 0x82BC74u;  // 00335C14 mov eax, 0x82BC74
        CallAt(c, 0x002AABB0, 0x00335C1E);  // 00335C19 call 0x002AABB0
        Push(c, 0x1u);  // 00335C1E push 0x01
        Push(c, 0x82E098u);  // 00335C20 push 0x82E098
        Push(c, 0x82BC68u);  // 00335C25 push 0x82BC68
        CallAt(c, 0x0029C030, 0x00335C2F);  // 00335C2A call 0x0029C030
        c.eax = R32(0x95F4C4u);  // 00335C2F mov eax, [0x0095F4C4]
        c.esp = c.esp + 0x18u;  // 00335C34 add esp, 0x18
        W8(0x95F919u, uint8_t(0x0u));  // 00335C37 mov byte ptr [0x0095F919], 0x00
        CallAt(c, 0x002C8D30, 0x00335C43);  // 00335C3E call 0x002C8D30
        c.eax = R32(0x95F4C4u);  // 00335C43 mov eax, [0x0095F4C4]
        CallAt(c, 0x002B6BA0, 0x00335C4D);  // 00335C48 call 0x002B6BA0
        W32(0x92BDF4u, R32(0x92BDF4u) & 0xFFFFFFFDu);  // 00335C4D and dword ptr [0x0092BDF4], 0xFFFFFFFD
        CallAt(c, 0x002D57C0, 0x00335C59);  // 00335C54 call 0x002D57C0
    }
    return Ret(c, 0x4);  // 00335C59 ret 0x04
}

// PauseMenu_UnpauseD (00335C60): unpauses from a pause screen: fade in, cl_paused and cg_norender to 0, resume sounds, clear keys
void PauseMenu_UnpauseD(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x38u)));  // 00335C60 mov al, byte ptr [ecx+0x38]
    if ((c.eax & 0xFF) != 0) {  // 00335C65 jz 0x00335CC9
        W8(0x9403F4u, uint8_t(0x0u));  // 00335C67 mov byte ptr [0x009403F4], 0x00
        CallAt(c, 0x0032D890, 0x00335C73);  // 00335C6E call 0x0032D890
        Push(c, 0x1u);  // 00335C73 push 0x01
        Push(c, 0x82E098u);  // 00335C75 push 0x82E098
        Push(c, 0x82CA00u);  // 00335C7A push 0x82CA00
        CallAt(c, 0x0029C030, 0x00335C84);  // 00335C7F call 0x0029C030
        c.eax = 0x82BC74u;  // 00335C84 mov eax, 0x82BC74
        CallAt(c, 0x002AABB0, 0x00335C8E);  // 00335C89 call 0x002AABB0
        Push(c, 0x1u);  // 00335C8E push 0x01
        Push(c, 0x82E098u);  // 00335C90 push 0x82E098
        Push(c, 0x82BC68u);  // 00335C95 push 0x82BC68
        CallAt(c, 0x0029C030, 0x00335C9F);  // 00335C9A call 0x0029C030
        c.eax = R32(0x95F4C4u);  // 00335C9F mov eax, [0x0095F4C4]
        c.esp = c.esp + 0x18u;  // 00335CA4 add esp, 0x18
        W8(0x95F919u, uint8_t(0x0u));  // 00335CA7 mov byte ptr [0x0095F919], 0x00
        CallAt(c, 0x002C8D30, 0x00335CB3);  // 00335CAE call 0x002C8D30
        c.eax = R32(0x95F4C4u);  // 00335CB3 mov eax, [0x0095F4C4]
        CallAt(c, 0x002B6BA0, 0x00335CBD);  // 00335CB8 call 0x002B6BA0
        W32(0x92BDF4u, R32(0x92BDF4u) & 0xFFFFFFFDu);  // 00335CBD and dword ptr [0x0092BDF4], 0xFFFFFFFD
        CallAt(c, 0x002D57C0, 0x00335CC9);  // 00335CC4 call 0x002D57C0
    }
    return Ret(c, 0x4);  // 00335CC9 ret 0x04
}

// LoadMenu_Update (00335CD0): updates the menu unless a load is pending, then pumps the loading screen
void LoadMenu_Update(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 00335CD0 mov al, byte ptr [0x0095F91E]
    if ((c.eax & 0xFF) == 0) {  // 00335CD7 jnz 0x00335CE3
        c.eax = R32(c.esp + 0x4u);  // 00335CD9 mov eax, [esp+0x04]
        Push(c, c.eax);  // 00335CDD push eax
        CallAt(c, 0x00314BA0, 0x00335CE3);  // 00335CDE call 0x00314BA0
    }
    CallAt(c, 0x00331FB0, 0x00335CE8);  // 00335CE3 call 0x00331FB0
    return Ret(c, 0x4);  // 00335CE8 ret 0x04
}

// MainMenu_UpdateAttract (00336FC0): counts down to the Attract movie and restarts music_mainmenu, or stops the sound after the idle timeout
void MainMenu_UpdateAttract(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 00336FC0 push edi
    c.edi = c.ecx;  // 00336FC1 mov edi, ecx
    W8(c.edi + 0x3Cu, uint8_t(0x0u));  // 00336FC3 mov byte ptr [edi+0x3C], 0x00
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 00336FC7 mov al, byte ptr [0x0095F91E]
    if ((c.eax & 0xFF) != 0) goto loc_00337048;  // 00336FCE jnz 0x00337048
    c.eax = R32(c.edi + 0x40u);  // 00336FD0 mov eax, [edi+0x40]
    ua = c.eax;
    Push(c, c.esi);  // 00336FD5 push esi
    if (int32_t(ua) > 0) {  // 00336FD6 jle 0x0033701B
        c.eax = c.eax - 1u;  // 00336FD8 dec eax
        ua = c.eax;
        W32(c.edi + 0x40u, c.eax);  // 00336FD9 mov [edi+0x40], eax
        if (ua != 0) goto loc_00337047;  // 00336FDC jnz 0x00337047
        SetLow8(c.eax, 0x1u);  // 00336FDE mov al, 0x01
        Push(c, 0x82DFEBu);  // 00336FE0 push 0x82DFEB
        c.esi = 0x82CBD8u;  // 00336FE5 mov esi, 0x82CBD8
        W8(c.edi + 0x3Cu, uint8_t((c.eax & 0xFF)));  // 00336FEA mov byte ptr [edi+0x3C], al
        W8(0x95F46Du, uint8_t((c.eax & 0xFF)));  // 00336FED mov byte ptr [0x0095F46D], al
        CallAt(c, 0x00332230, 0x00336FF7);  // 00336FF2 call 0x00332230
        c.eax = R32(0x95F4CCu);  // 00336FF7 mov eax, [0x0095F4CC]
        c.esp = c.esp + 0x4u;  // 00336FFC add esp, 0x04
        Push(c, 0x82CBE0u);  // 00336FFF push 0x82CBE0
        CallAt(c, 0x002CE520, 0x00337009);  // 00337004 call 0x002CE520
        LoadSS(c, 0, R32(0x8DDAA8u));  // 00337009 movss xmm0, dword ptr [0x008DDAA8]
        c.esi = Pop(c);  // 00337011 pop esi
        W32(c.edi + 0x38u, c.xmm[0].u[0]);  // 00337012 movss [edi+0x38], xmm0
        c.edi = Pop(c);  // 00337017 pop edi
        return Ret(c, 0x4);  // 00337018 ret 0x04
    }
    LoadSS(c, 0, R32(c.edi + 0x38u));  // 0033701B movss xmm0, dword ptr [edi+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EE38u);  // 00337020 addss xmm0, [0x0083EE38]
    LoadSS(c, 1, R32(0x8DDAA8u));  // 00337028 movss xmm1, dword ptr [0x008DDAA8]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00337047;  // 00337033 jbe 0x00337047
    c.esi = R32(0x95F4CCu);  // 00337035 mov esi, [0x0095F4CC]
    W32(c.edi + 0x40u, 0x5u);  // 0033703B mov dword ptr [edi+0x40], 0x05
    CallAt(c, 0x002C8BC0, 0x00337047);  // 00337042 call 0x002C8BC0
loc_00337047:
    c.esi = Pop(c);  // 00337047 pop esi
loc_00337048:
    c.edi = Pop(c);  // 00337048 pop edi
    return Ret(c, 0x4);  // 00337049 ret 0x04
}

// SaveDlg_ShowCheckWarningAndRetry (00338470): shows MEM_PS2_CHECK_WARNING and checks the startup storage again
void SaveDlg_ShowCheckWarningAndRetry(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F8F8u);  // 00338470 mov eax, [0x0095F8F8]
    if (c.eax != 0) {  // 00338477 jz 0x00338481
        c.eax = R32(c.eax + 0x4u);  // 00338479 mov eax, [eax+0x04]
        c.eax = R32(c.eax + 0x40u);  // 0033847C mov eax, [eax+0x40]
        goto loc_0033848D;  // 0033847F jmp 0x0033848D
    }
    c.ecx = R32(0x95F8FCu);  // 00338481 mov ecx, [0x0095F8FC]
    c.edx = R32(c.ecx + 0x4u);  // 00338487 mov edx, [ecx+0x04]
    c.eax = R32(c.edx + 0x1Cu);  // 0033848A mov eax, [edx+0x1C]
loc_0033848D:
    Push(c, c.edi);  // 0033848D push edi
    Push(c, 0x1u);  // 0033848E push 0x01
    Push(c, 0x82DFEBu);  // 00338490 push 0x82DFEB
    Push(c, 0x0u);  // 00338495 push 0x00
    W8(c.eax + 0x41u, uint8_t(0x0u));  // 00338497 mov byte ptr [eax+0x41], 0x00
    c.eax = R32(0x95F900u);  // 0033849B mov eax, [0x0095F900]
    Push(c, 0x0u);  // 003384A0 push 0x00
    Push(c, c.eax);  // 003384A2 push eax
    c.eax = 0x82AD30u;  // 003384A3 mov eax, 0x82AD30
    CallAt(c, 0x003319E0, 0x003384AD);  // 003384A8 call 0x003319E0
    c.eax = R32(0x95F900u);  // 003384AD mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 003384B2 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 003384B5 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 003384B9 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 003384BC setnz cl
    SetLow8(c.eax, 0x1u);  // 003384BF mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 003384C1 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x003384C9);  // 003384C4 call 0x0031F4B0
    c.eax = R32(0x95F8F8u);  // 003384C9 mov eax, [0x0095F8F8]
    ua = c.eax;
    c.edi = Pop(c);  // 003384D0 pop edi
    if (ua != 0) {  // 003384D1 jz 0x003384DB
        c.eax = R32(c.eax + 0x4u);  // 003384D3 mov eax, [eax+0x04]
        c.eax = R32(c.eax + 0x40u);  // 003384D6 mov eax, [eax+0x40]
        goto loc_003384E7;  // 003384D9 jmp 0x003384E7
    }
    c.ecx = R32(0x95F8FCu);  // 003384DB mov ecx, [0x0095F8FC]
    c.edx = R32(c.ecx + 0x4u);  // 003384E1 mov edx, [ecx+0x04]
    c.eax = R32(c.edx + 0x1Cu);  // 003384E4 mov eax, [edx+0x1C]
loc_003384E7:
    Push(c, c.eax);  // 003384E7 push eax
    CallAt(c, 0x003346E0, 0x003384ED);  // 003384E8 call 0x003346E0
    c.eax = R32(0x95F8F8u);  // 003384ED mov eax, [0x0095F8F8]
    if (c.eax != 0) {  // 003384F4 jz 0x00338503
        c.eax = R32(c.eax + 0x4u);  // 003384F6 mov eax, [eax+0x04]
        c.eax = R32(c.eax + 0x40u);  // 003384F9 mov eax, [eax+0x40]
        W8(c.eax + 0x3Cu, uint8_t(0x0u));  // 003384FC mov byte ptr [eax+0x3C], 0x00
        SetLow8(c.eax, 0u);  // 00338500 xor al, al
        return Ret(c);  // 00338502 ret
    }
    c.ecx = R32(0x95F8FCu);  // 00338503 mov ecx, [0x0095F8FC]
    c.edx = R32(c.ecx + 0x4u);  // 00338509 mov edx, [ecx+0x04]
    c.eax = R32(c.edx + 0x1Cu);  // 0033850C mov eax, [edx+0x1C]
    W8(c.eax + 0x3Cu, uint8_t(0x0u));  // 0033850F mov byte ptr [eax+0x3C], 0x00
    SetLow8(c.eax, 0u);  // 00338513 xor al, al
    return Ret(c);  // 00338515 ret
}
}  // namespace

DECOMP_FUNC(0030BE60) { decomp::FE_BonusChapterImageIndex(ctx); }
DECOMP_FUNC(0030C1A0) { decomp::Profile_StoreMissionStats(ctx); }
DECOMP_FUNC(0030CEE0) { decomp::AutosaveDlg_ReturnFalse_30CEE0(ctx); }
DECOMP_FUNC(0030D130) { decomp::ProfileDlg_ReturnTrue_30D130(ctx); }
DECOMP_FUNC(0030D2E0) { decomp::ProfileDlg_ReturnFalse_30D2E0(ctx); }
DECOMP_FUNC(0030EF00) { decomp::UIScreenMgr_PushScreen(ctx); }
DECOMP_FUNC(0030F620) { decomp::UIProgress_GetFraction(ctx); }
DECOMP_FUNC(0030F830) { decomp::UIText_SetAllLineColors(ctx); }
DECOMP_FUNC(0030F860) { decomp::UIText_SetLineColor(ctx); }
DECOMP_FUNC(0030FB50) { decomp::UIElement_ClearTweenFlags(ctx); }
DECOMP_FUNC(0030FC50) { decomp::UIElement_CopyRect(ctx); }
DECOMP_FUNC(0030FDC0) { decomp::UI_SetFullscreenQuadRect(ctx); }
DECOMP_FUNC(003125D0) { decomp::AutosaveDlg_ConfirmReboot(ctx); }
DECOMP_FUNC(00312620) { decomp::SaveMenu_OnDialogButton(ctx); }
DECOMP_FUNC(00312850) { decomp::ProfileMenu_ResetSlotsAndRefresh(ctx); }
namespace decomp::exact {
// BonusConcepts_UpdateUnlockCount (003129E0): recounts the unlocked bonus concepts
static void BonusConcepts_UpdateUnlockCount(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0x1u;
    Push(c, c.ebp);  // 003129E3 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 003129E4 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 003129E8 push esi
    if (ua != ub) goto loc_00312A4F;  // 003129E9 jnz 0x00312A4F
    Push(c, c.ebx);  // 003129EB push ebx
    Push(c, c.edi);  // 003129EC push edi
    c.ebx = 0x8DCE4Cu;  // 003129ED mov ebx, 0x8DCE4C
    c.edi = 0u;  // 003129F2 xor edi, edi
    c.eax = c.ebp + 0x8Cu;  // 003129F4 lea eax, [ebp+0x8C]
    c.esi = 0x95F9B0u;  // 003129FA mov esi, 0x95F9B0
    c.ebx = c.ebx - c.ebp;  // 003129FF sub ebx, ebp
loc_00312A01:
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + 0x22u)))));  // 00312A01 movsx ecx, word ptr [ebp+0x22]
    if (c.edi != c.ecx) goto loc_00312A2F;  // 00312A07 jnz 0x00312A2F
    SetLow8(c.ecx, uint32_t(R8(0x8DCE54u)));  // 00312A09 mov cl, byte ptr [0x008DCE54]
    if ((c.ecx & 0xFF) != 0) goto loc_00312A24;  // 00312A11 jnz 0x00312A24
    c.ecx = R32(0x8DCE44u);  // 00312A13 mov ecx, [0x008DCE44]
    c.edx = c.edi + 0x1u;  // 00312A19 lea edx, [edi+0x01]
    if (int32_t(c.ecx) > int32_t(c.edx)) goto loc_00312A24;  // 00312A1E jnle 0x00312A24
    c.edx = 0u;  // 00312A20 xor edx, edx
    goto loc_00312A26;  // 00312A22 jmp 0x00312A26
loc_00312A24:
    c.edx = R32(c.esi);  // 00312A24 mov edx, [esi]
loc_00312A26:
    c.ecx = R32(c.eax);  // 00312A26 mov ecx, [eax]
    if (int32_t(c.edx) <= int32_t(c.ecx)) goto loc_00312A2F;  // 00312A2A jle 0x00312A2F
    c.ecx = c.ecx + 1u;  // 00312A2C inc ecx
    W32(c.eax, c.ecx);  // 00312A2D mov [eax], ecx
loc_00312A2F:
    c.ecx = R32(c.eax);  // 00312A2F mov ecx, [eax]
    if (int32_t(R32(c.ebx + c.eax * 1)) < int32_t(c.ecx)) {  // 00312A34 jnl 0x00312A39
        W32(c.ebx + c.eax * 1, c.ecx);  // 00312A36 mov [ebx+eax*1], ecx
    }
    c.esi = c.esi + 0x48u;  // 00312A39 add esi, 0x48
    c.edi = c.edi + 1u;  // 00312A3C inc edi
    c.eax = c.eax + 0x4u;  // 00312A3D add eax, 0x04
    if (int32_t(c.esi) < int32_t(0x95FD58u)) goto loc_00312A01;  // 00312A46 jl 0x00312A01
    c.edi = Pop(c);  // 00312A48 pop edi
    c.ebx = Pop(c);  // 00312A49 pop ebx
    c.esi = Pop(c);  // 00312A4A pop esi
    c.ebp = Pop(c);  // 00312A4B pop ebp
    return Ret(c, 0x4);  // 00312A4C ret 0x04
loc_00312A4F:
    if (c.eax != 0x2u) goto loc_00312A80;  // 00312A52 jnz 0x00312A80
    c.ecx = 0u;  // 00312A54 xor ecx, ecx
    c.eax = c.ebp + 0x8Cu;  // 00312A56 lea eax, [ebp+0x8C]
    c.esp = c.esp;  // 00312A5C lea esp, [esp]
loc_00312A60:
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + 0x22u)))));  // 00312A60 movsx edx, word ptr [ebp+0x22]
    if (c.ecx != c.edx) goto loc_00312A72;  // 00312A66 jnz 0x00312A72
    c.edx = R32(c.eax);  // 00312A68 mov edx, [eax]
    if (int32_t(c.edx) <= int32_t(0x1u)) goto loc_00312A72;  // 00312A6D jle 0x00312A72
    c.edx = c.edx - 1u;  // 00312A6F dec edx
    W32(c.eax, c.edx);  // 00312A70 mov [eax], edx
loc_00312A72:
    c.ecx = c.ecx + 1u;  // 00312A72 inc ecx
    c.eax = c.eax + 0x4u;  // 00312A73 add eax, 0x04
    if (int32_t(c.ecx) < int32_t(0xDu)) goto loc_00312A60;  // 00312A79 jl 0x00312A60
    c.esi = Pop(c);  // 00312A7B pop esi
    c.ebp = Pop(c);  // 00312A7C pop ebp
    return Ret(c, 0x4);  // 00312A7D ret 0x04
loc_00312A80:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + 0x22u)))));  // 00312A80 movsx eax, word ptr [ebp+0x22]
    c.ecx = R32(c.ebp + c.eax * 4 + 0x8Cu);  // 00312A84 mov ecx, [ebp+eax*4+0x8C]
    ua = c.ecx;
    c.eax = c.ebp + c.eax * 4 + 0x8Cu;  // 00312A8D lea eax, [ebp+eax*4+0x8C]
    if (ua == 0) {  // 00312A94 jnz 0x00312A9C
        W32(c.eax, 0x1u);  // 00312A96 mov dword ptr [eax], 0x01
    }
    c.eax = 0x8DCED8u;  // 00312A9C mov eax, 0x8DCED8
    c.edx = c.ebp + 0x8Cu;  // 00312AA1 lea edx, [ebp+0x8C]
loc_00312AA7:
    c.ecx = R32(c.edx);  // 00312AA7 mov ecx, [edx]
    if (int32_t(R32(c.eax)) < int32_t(c.ecx)) {  // 00312AAB jnl 0x00312AAF
        W32(c.eax, c.ecx);  // 00312AAD mov [eax], ecx
    }
    c.eax = c.eax + 0x4u;  // 00312AAF add eax, 0x04
    c.edx = c.edx + 0x4u;  // 00312AB2 add edx, 0x04
    if (int32_t(c.eax) < int32_t(0x8DCF0Cu)) goto loc_00312AA7;  // 00312ABA jl 0x00312AA7
    c.esi = Pop(c);  // 00312ABC pop esi
    c.ebp = Pop(c);  // 00312ABD pop ebp
    return Ret(c, 0x4);  // 00312ABE ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(003129E0) { decomp::exact::BonusConcepts_UpdateUnlockCount(ctx); }
DECOMP_FUNC(003155E0) { decomp::UIText_GetMaxLineWidth(ctx); }
DECOMP_FUNC(00315CD0) { decomp::Color_Lerp(ctx); }
DECOMP_FUNC(00315DF0) { decomp::UIElement_SetFade(ctx); }
DECOMP_FUNC(003167A0) { decomp::UIPicture_SetQuadColor(ctx); }
DECOMP_FUNC(003167E0) { decomp::UIPicture_MoveQuadBy(ctx); }
DECOMP_FUNC(00316950) { decomp::UIPicture_GetQuadCorners(ctx); }
DECOMP_FUNC(00316A90) { decomp::UIPicture_ScaleQuad(ctx); }
DECOMP_FUNC(0031A900) { decomp::FE_BonusCEMainLoadImage(ctx); }
DECOMP_FUNC(0031AC60) { decomp::Save_HasEnoughSpace(ctx); }
DECOMP_FUNC(0031ACF0) { decomp::Save_SetupRequest(ctx); }
DECOMP_FUNC(0031B0C0) { decomp::ChapterMenu_StopMovieIfIdle(ctx); }
DECOMP_FUNC(0031B6A0) { decomp::LevelMenu_RestoreSelection(ctx); }
DECOMP_FUNC(0031B730) { decomp::FE_BonusConceptLoadImage(ctx); }
DECOMP_FUNC(0031CD50) { decomp::FE_BonusWeaponLoadImage(ctx); }
DECOMP_FUNC(0031D5B0) { decomp::FE_BonusCharacterLoadImage(ctx); }
DECOMP_FUNC(0031D9D0) { decomp::FE_BonusMainLoadImage(ctx); }
DECOMP_FUNC(00320510) { decomp::UIText_MoveLinesBy(ctx); }
DECOMP_FUNC(003205C0) { decomp::UIText_SetScale(ctx); }
DECOMP_FUNC(0032D800) { decomp::FE_SetDifficulty(ctx); }
DECOMP_FUNC(00333060) { decomp::SpecialMaterialsMenu_PlayMovie(ctx); }
DECOMP_FUNC(003348F0) { decomp::ProfileDlg_ShowDeleteWarning(ctx); }
DECOMP_FUNC(00334B10) { decomp::FE_CheckLoadStorage(ctx); }
DECOMP_FUNC(00335B10) { decomp::PauseMenu_UnpauseA(ctx); }
DECOMP_FUNC(00335B80) { decomp::PauseMenu_UnpauseB(ctx); }
DECOMP_FUNC(00335BF0) { decomp::PauseMenu_UnpauseC(ctx); }
DECOMP_FUNC(00335C60) { decomp::PauseMenu_UnpauseD(ctx); }
DECOMP_FUNC(00335CD0) { decomp::LoadMenu_Update(ctx); }
DECOMP_FUNC(00336FC0) { decomp::MainMenu_UpdateAttract(ctx); }
DECOMP_FUNC(00338470) { decomp::SaveDlg_ShowCheckWarningAndRetry(ctx); }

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

// UI_EmptyUnused_2AB950 (002AB950)
void UI_EmptyUnused_2AB950(X86Context& c) {
    return Ret(c);
}

// UI_EmptyUnused_2AC400 (002AC400)
void UI_EmptyUnused_2AC400(X86Context& c) {
    return Ret(c);
}

// UI_EmptyUnused_2AC410 (002AC410)
void UI_EmptyUnused_2AC410(X86Context& c) {
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002AB950) { decomp::UI_EmptyUnused_2AB950(ctx); }
DECOMP_FUNC(002AC400) { decomp::UI_EmptyUnused_2AC400(ctx); }
DECOMP_FUNC(002AC410) { decomp::UI_EmptyUnused_2AC410(ctx); }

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

// UI_VMGetString (002AB920): the UI VM (0x93F7F8) asked (VM_Call 0x0C) with eax, ecx and the argument; without it
// ecx and eax get the strings 0x8344D0 and empty, and 0
void UI_VMGetString(X86Context& c) {
    c.edx = R32(0x93F7F8u);
    if (c.edx != 0) {
        Push(c, c.eax);
        c.eax = R32(c.esp + 0x8u);
        Push(c, c.ecx);
        Push(c, c.eax);
        Push(c, 0xCu);
        CallAt(c, 0x002A84E0, 0x002AB938);
        c.esp = c.esp + 0x10u;
        return Ret(c);
    }
    W32(c.ecx, 0x8344D0u);
    W32(c.eax, 0x82DFEBu);
    c.eax = 0u;
    return Ret(c);
}

// UI_VMCall13 (002AC120): the UI VM (0x93F7F8) called (VM_Call 0x13) with eax
void UI_VMCall13(X86Context& c) {
    c.edx = R32(0x93F7F8u);
    Push(c, c.eax);
    Push(c, 0x13u);
    CallAt(c, 0x002A84E0, 0x002AC12E);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// UI_VMCall10 (002AC140): the UI VM (0x93F7F8) called (VM_Call 0x10)
void UI_VMCall10(X86Context& c) {
    c.edx = R32(0x93F7F8u);
    Push(c, 0x10u);
    CallAt(c, 0x002A84E0, 0x002AC14D);
    c.ecx = Pop(c);
    return Ret(c);
}

// UI_VMCall0F (002AC150): the UI VM (0x93F7F8) called (VM_Call 0x0F)
void UI_VMCall0F(X86Context& c) {
    c.edx = R32(0x93F7F8u);
    Push(c, 0xFu);
    CallAt(c, 0x002A84E0, 0x002AC15D);
    c.ecx = Pop(c);
    return Ret(c);
}

// UI_VMCall0E (002AC160): the UI VM (0x93F7F8) called (VM_Call 0x0E)
void UI_VMCall0E(X86Context& c) {
    c.edx = R32(0x93F7F8u);
    Push(c, 0xEu);
    CallAt(c, 0x002A84E0, 0x002AC16D);
    c.ecx = Pop(c);
    return Ret(c);
}

// UI_VMCall0D (002AC170): the UI VM (0x93F7F8) called (VM_Call 0x0D)
void UI_VMCall0D(X86Context& c) {
    c.edx = R32(0x93F7F8u);
    Push(c, 0xDu);
    CallAt(c, 0x002A84E0, 0x002AC17D);
    c.ecx = Pop(c);
    return Ret(c);
}

// UI_VMCall02IfLoaded (002AC1E0): when the UI VM (0x93F7F8) is loaded it is called (VM_Call 2); else 0
void UI_VMCall02IfLoaded(X86Context& c) {
    c.edx = R32(0x93F7F8u);
    if (c.edx == 0) {
        c.eax = 0u;
        return Ret(c);
    }
    Push(c, 0x2u);
    CallAt(c, 0x002A84E0, 0x002AC1F4);
    c.esp = c.esp + 0x4u;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002AB920) { decomp::UI_VMGetString(ctx); }
DECOMP_FUNC(002AC120) { decomp::UI_VMCall13(ctx); }
DECOMP_FUNC(002AC140) { decomp::UI_VMCall10(ctx); }
DECOMP_FUNC(002AC150) { decomp::UI_VMCall0F(ctx); }
DECOMP_FUNC(002AC160) { decomp::UI_VMCall0E(ctx); }
DECOMP_FUNC(002AC170) { decomp::UI_VMCall0D(ctx); }
DECOMP_FUNC(002AC1E0) { decomp::UI_VMCall02IfLoaded(ctx); }

// ---- a3 round 2 ----
// Agent 3, round 2: small functions of 0x1E0000 and above: a panel picture shown by name.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r2.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Panel_SetPictureVisibleByName (003217B0): finds a picture of a panel by name (Panel_FindPicture) among its items and jumps to its set-visible (vtable +0x34); the item before the list when it is not found
void Panel_SetPictureVisibleByName(X86Context& c) {
    Push(c, c.esi);  // 003217B0 push esi
    c.esi = c.ecx;  // 003217B1 mov esi, ecx
    Push(c, c.eax);  // 003217B3 push eax
    c.eax = c.esi;  // 003217B4 mov eax, esi
    CallAt(c, 0x00321650, 0x003217BB);  // 003217B6 call 0x00321650
    c.edx = R32(c.esi);  // 003217BB mov edx, [esi]
    c.esi = R32(c.esi + 0x8u);  // 003217BD mov esi, [esi+0x08]
    c.ecx = c.edx;  // 003217C0 mov ecx, edx
    c.esi = c.edx + c.esi * 4;  // 003217C2 lea esi, [edx+esi*4]
    if (c.ecx == c.esi) goto loc_003217DB;  // 003217C7 jz 0x003217DB
    c.esp = c.esp;  // 003217C9 lea esp, [esp]
loc_003217D0:
    if (c.eax == R32(c.ecx)) goto loc_003217E7;  // 003217D2 jz 0x003217E7
    c.ecx = c.ecx + 0x4u;  // 003217D4 add ecx, 0x04
    if (c.ecx != c.esi) goto loc_003217D0;  // 003217D9 jnz 0x003217D0
loc_003217DB:
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 003217DB or ecx, 0xFFFFFFFF
loc_003217DE:
    c.ecx = R32(c.edx + c.ecx * 4);  // 003217DE mov ecx, [edx+ecx*4]
    c.edx = R32(c.ecx);  // 003217E1 mov edx, [ecx]
    c.esi = Pop(c);  // 003217E3 pop esi
    return Jump(c, R32(c.edx + 0x34u));  // 003217E4 jmp [edx+0x34]
loc_003217E7:
    c.ecx = c.ecx - c.edx;  // 003217E7 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 003217E9 sar ecx, 0x02
    goto loc_003217DE;  // 003217EC jmp 0x003217DE
}
}  // namespace decomp

DECOMP_FUNC(003217B0) { decomp::Panel_SetPictureVisibleByName(ctx); }

// ---- a3 round 3 ----
// Agent 3, round 3: game functions of 0x1E0000 and above: front end menus: bonus unlocks, label colours, launch info and dialogs.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r3.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// SaveMenu_UpdateLabelColors (0030CCB0): the colours of a menu's four labels: all disabled when locked (+0x35), else each the highlight or its own
void SaveMenu_UpdateLabelColors(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x35u)));  // 0030CCB0 mov al, byte ptr [esi+0x35]
    if ((c.eax & 0xFF) == 0) goto loc_0030CCDA;  // 0030CCB5 jz 0x0030CCDA
    Push(c, c.edi);  // 0030CCB7 push edi
    c.edi = 0u;  // 0030CCB8 xor edi, edi
    c.ebx = c.ebx;  // 0030CCBA lea ebx, [ebx]
loc_0030CCC0:
    c.eax = R32(c.esi + 0x4u);  // 0030CCC0 mov eax, [esi+0x04]
    c.ecx = R32(c.edi + c.eax * 1);  // 0030CCC3 mov ecx, [edi+eax*1]
    c.edx = R32(c.ecx);  // 0030CCC6 mov edx, [ecx]
    Push(c, 0x82ADA0u);  // 0030CCC8 push 0x82ADA0
    CallAt(c, R32(c.edx + 0x30u), 0x0030CCD0);  // 0030CCCD call [edx+0x30]
    c.edi = c.edi + 0x4u;  // 0030CCD0 add edi, 0x04
    if (int32_t(c.edi) < int32_t(0x10u)) goto loc_0030CCC0;  // 0030CCD6 jl 0x0030CCC0
    c.edi = Pop(c);  // 0030CCD8 pop edi
    return Ret(c);  // 0030CCD9 ret
loc_0030CCDA:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x5Cu)));  // 0030CCDA mov al, byte ptr [esi+0x5C]
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esi + 0x4u);  // 0030CCDF mov eax, [esi+0x04]
    c.ecx = R32(c.eax);  // 0030CCE2 mov ecx, [eax]
    c.edx = R32(c.ecx);  // 0030CCE4 mov edx, [ecx]
    if (ua != 0) {  // 0030CCE6 jz 0x0030CCEF
        Push(c, 0x82AD90u);  // 0030CCE8 push 0x82AD90
        goto loc_0030CCF3;  // 0030CCED jmp 0x0030CCF3
    }
    c.eax = R32(c.esi + 0x54u);  // 0030CCEF mov eax, [esi+0x54]
    Push(c, c.eax);  // 0030CCF2 push eax
loc_0030CCF3:
    CallAt(c, R32(c.edx + 0x30u), 0x0030CCF6);  // 0030CCF3 call [edx+0x30]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x68u)));  // 0030CCF6 mov al, byte ptr [esi+0x68]
    if ((c.eax & 0xFF) != 0) {  // 0030CCFB jz 0x0030CD0A
        c.ecx = R32(c.esi + 0x4u);  // 0030CCFD mov ecx, [esi+0x04]
        c.ecx = R32(c.ecx + 0x4u);  // 0030CD00 mov ecx, [ecx+0x04]
        Push(c, 0x82AD90u);  // 0030CD03 push 0x82AD90
        goto loc_0030CD14;  // 0030CD08 jmp 0x0030CD14
    }
    c.eax = R32(c.esi + 0x4u);  // 0030CD0A mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 0030CD0D mov ecx, [eax+0x04]
    c.eax = R32(c.esi + 0x60u);  // 0030CD10 mov eax, [esi+0x60]
    Push(c, c.eax);  // 0030CD13 push eax
loc_0030CD14:
    c.edx = R32(c.ecx);  // 0030CD14 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x0030CD19);  // 0030CD16 call [edx+0x30]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x74u)));  // 0030CD19 mov al, byte ptr [esi+0x74]
    if ((c.eax & 0xFF) != 0) {  // 0030CD1E jz 0x0030CD2D
        c.ecx = R32(c.esi + 0x4u);  // 0030CD20 mov ecx, [esi+0x04]
        c.ecx = R32(c.ecx + 0x8u);  // 0030CD23 mov ecx, [ecx+0x08]
        Push(c, 0x82AD90u);  // 0030CD26 push 0x82AD90
        goto loc_0030CD37;  // 0030CD2B jmp 0x0030CD37
    }
    c.eax = R32(c.esi + 0x4u);  // 0030CD2D mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 0030CD30 mov ecx, [eax+0x08]
    c.eax = R32(c.esi + 0x6Cu);  // 0030CD33 mov eax, [esi+0x6C]
    Push(c, c.eax);  // 0030CD36 push eax
loc_0030CD37:
    c.edx = R32(c.ecx);  // 0030CD37 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x0030CD3C);  // 0030CD39 call [edx+0x30]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x80u)));  // 0030CD3C mov al, byte ptr [esi+0x80]
    if ((c.eax & 0xFF) != 0) {  // 0030CD44 jz 0x0030CD57
        c.ecx = R32(c.esi + 0x4u);  // 0030CD46 mov ecx, [esi+0x04]
        c.ecx = R32(c.ecx + 0xCu);  // 0030CD49 mov ecx, [ecx+0x0C]
        c.edx = R32(c.ecx);  // 0030CD4C mov edx, [ecx]
        Push(c, 0x82AD90u);  // 0030CD4E push 0x82AD90
        CallAt(c, R32(c.edx + 0x30u), 0x0030CD56);  // 0030CD53 call [edx+0x30]
        return Ret(c);  // 0030CD56 ret
    }
    c.eax = R32(c.esi + 0x4u);  // 0030CD57 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0xCu);  // 0030CD5A mov ecx, [eax+0x0C]
    c.eax = R32(c.esi + 0x78u);  // 0030CD5D mov eax, [esi+0x78]
    c.edx = R32(c.ecx);  // 0030CD60 mov edx, [ecx]
    Push(c, c.eax);  // 0030CD62 push eax
    CallAt(c, R32(c.edx + 0x30u), 0x0030CD66);  // 0030CD63 call [edx+0x30]
    return Ret(c);  // 0030CD66 ret
}

// Menu_ShowSelectedItem (0030D3E0): shows the selected item's picture (alpha 1, the others 0) and refreshes the menu's panels
void Menu_ShowSelectedItem(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0030D3E0 push ebx
    Push(c, c.edi);  // 0030D3E1 push edi
    c.ebx = 0u;  // 0030D3E2 xor ebx, ebx
    c.edi = c.esi + 0x44u;  // 0030D3E4 lea edi, [esi+0x44]
loc_0030D3E7:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0030D3E7 movsx eax, word ptr [esi+0x22]
    ua = c.ebx; ub = c.eax;
    c.ecx = R32(c.edi);  // 0030D3ED mov ecx, [edi]
    if (ua == ub) {  // 0030D3EF jnz 0x0030D3FD
        c.edx = R32(c.ecx);  // 0030D3F1 mov edx, [ecx]
        Push(c, 0x3F800000u);  // 0030D3F3 push 0x3F800000
        CallAt(c, R32(c.edx + 0x7Cu), 0x0030D3FB);  // 0030D3F8 call [edx+0x7C]
        goto loc_0030D404;  // 0030D3FB jmp 0x0030D404
    }
    c.eax = R32(c.ecx);  // 0030D3FD mov eax, [ecx]
    Push(c, 0x0u);  // 0030D3FF push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x0030D404);  // 0030D401 call [eax+0x7C]
loc_0030D404:
    c.ebx = c.ebx + 1u;  // 0030D404 inc ebx
    c.edi = c.edi + 0x4u;  // 0030D405 add edi, 0x04
    if (int32_t(c.ebx) < int32_t(0x28u)) goto loc_0030D3E7;  // 0030D40B jl 0x0030D3E7
    c.ecx = R32(c.esi + 0x4u);  // 0030D40D mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x94u);  // 0030D410 mov ecx, [ecx+0x94]
    c.edx = R32(c.ecx);  // 0030D416 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x0030D41B);  // 0030D418 call [edx+0x24]
    ua = (c.eax & 0xFF);
    c.ecx = R32(c.esi + 0x184u);  // 0030D41D mov ecx, [esi+0x184]
    c.edi = Pop(c);  // 0030D423 pop edi
    c.ebx = Pop(c);  // 0030D424 pop ebx
    if (ua != 0) {  // 0030D425 jz 0x0030D433
        c.eax = R32(c.ecx);  // 0030D427 mov eax, [ecx]
        Push(c, 0x3F800000u);  // 0030D429 push 0x3F800000
        CallAt(c, R32(c.eax + 0x7Cu), 0x0030D431);  // 0030D42E call [eax+0x7C]
        goto loc_0030D43A;  // 0030D431 jmp 0x0030D43A
    }
    c.edx = R32(c.ecx);  // 0030D433 mov edx, [ecx]
    Push(c, 0x0u);  // 0030D435 push 0x00
    CallAt(c, R32(c.edx + 0x7Cu), 0x0030D43A);  // 0030D437 call [edx+0x7C]
loc_0030D43A:
    c.eax = R32(c.esi + 0x4u);  // 0030D43A mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x90u);  // 0030D43D mov ecx, [eax+0x90]
    c.edx = R32(c.ecx);  // 0030D443 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x0030D448);  // 0030D445 call [edx+0x24]
    ua = (c.eax & 0xFF);
    c.ecx = R32(c.esi + 0x188u);  // 0030D44A mov ecx, [esi+0x188]
    if (ua != 0) {  // 0030D450 jz 0x0030D45E
        c.eax = R32(c.ecx);  // 0030D452 mov eax, [ecx]
        Push(c, 0x3F800000u);  // 0030D454 push 0x3F800000
        CallAt(c, R32(c.eax + 0x7Cu), 0x0030D45C);  // 0030D459 call [eax+0x7C]
        goto loc_0030D465;  // 0030D45C jmp 0x0030D465
    }
    c.edx = R32(c.ecx);  // 0030D45E mov edx, [ecx]
    Push(c, 0x0u);  // 0030D460 push 0x00
    CallAt(c, R32(c.edx + 0x7Cu), 0x0030D465);  // 0030D462 call [edx+0x7C]
loc_0030D465:
    c.eax = R32(c.esi + 0x4u);  // 0030D465 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x98u);  // 0030D468 mov ecx, [eax+0x98]
    c.edx = R32(c.ecx);  // 0030D46E mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x0030D473);  // 0030D470 call [edx+0x24]
    ua = (c.eax & 0xFF);
    c.ecx = R32(c.esi + 0x18Cu);  // 0030D475 mov ecx, [esi+0x18C]
    if (ua != 0) {  // 0030D47B jz 0x0030D489
        c.eax = R32(c.ecx);  // 0030D47D mov eax, [ecx]
        Push(c, 0x3F800000u);  // 0030D47F push 0x3F800000
        CallAt(c, R32(c.eax + 0x7Cu), 0x0030D487);  // 0030D484 call [eax+0x7C]
        goto loc_0030D490;  // 0030D487 jmp 0x0030D490
    }
    c.edx = R32(c.ecx);  // 0030D489 mov edx, [ecx]
    Push(c, 0x0u);  // 0030D48B push 0x00
    CallAt(c, R32(c.edx + 0x7Cu), 0x0030D490);  // 0030D48D call [edx+0x7C]
loc_0030D490:
    c.eax = R32(c.esi + 0x4u);  // 0030D490 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x9Cu);  // 0030D493 mov ecx, [eax+0x9C]
    c.edx = R32(c.ecx);  // 0030D499 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x0030D49E);  // 0030D49B call [edx+0x24]
    ua = (c.eax & 0xFF);
    c.ecx = R32(c.esi + 0x190u);  // 0030D4A0 mov ecx, [esi+0x190]
    if (ua != 0) {  // 0030D4A6 jz 0x0030D4B3
        c.eax = R32(c.ecx);  // 0030D4A8 mov eax, [ecx]
        Push(c, 0x3F800000u);  // 0030D4AA push 0x3F800000
        CallAt(c, R32(c.eax + 0x7Cu), 0x0030D4B2);  // 0030D4AF call [eax+0x7C]
        return Ret(c);  // 0030D4B2 ret
    }
    c.edx = R32(c.ecx);  // 0030D4B3 mov edx, [ecx]
    Push(c, 0x0u);  // 0030D4B5 push 0x00
    CallAt(c, R32(c.edx + 0x7Cu), 0x0030D4BA);  // 0030D4B7 call [edx+0x7C]
    return Ret(c);  // 0030D4BA ret
}

// FE_ProcessLaunchInfo (00312870): once: reads the launch info (0x8DD130) and takes the signed-in pads from it, then starts the Live feature and the screen manager's next screen
void FE_ProcessLaunchInfo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.eax, uint32_t(R8(0x98AD10u)));  // 00312870 mov al, byte ptr [0x0098AD10]
    c.esp = c.esp - 0x8u;  // 00312875 sub esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00312956;  // 0031287A jnz 0x00312956
    Push(c, c.ebx);  // 00312880 push ebx
    Push(c, c.esi);  // 00312881 push esi
    Push(c, c.edi);  // 00312882 push edi
    SetLow8(c.ebx, 0x1u);  // 00312883 mov bl, 0x01
    c.eax = 0u;  // 00312885 xor eax, eax
    W8(0x8DD1D0u, uint8_t((c.ebx & 0xFF)));  // 00312887 mov byte ptr [0x008DD1D0], bl
    c.ecx = 0x27u;  // 0031288D mov ecx, 0x27
    c.edi = 0x8DD130u;  // 00312892 mov edi, 0x8DD130
    Push(c, 0x8DD130u);  // 00312897 push 0x8DD130
    W8(0x98AD10u, uint8_t((c.ebx & 0xFF)));  // 0031289C mov byte ptr [0x0098AD10], bl
    x86_rep_stos(c, kernel::g_base, 4);  // 003128A2 rep stosd
    CallAt(c, 0x00379FF3, 0x003128A9);  // 003128A4 call 0x00379FF3
    if (c.eax != 0) goto loc_00312935;  // 003128AB jnz 0x00312935
    c.edx = 0u;  // 003128B1 xor edx, edx
    W8(0x8DD1CEu, uint8_t((c.ebx & 0xFF)));  // 003128B3 mov byte ptr [0x008DD1CE], bl
    c.ecx = 0u;  // 003128B9 xor ecx, ecx
    W32(c.esp + 0x10u, c.edx);  // 003128BB mov [esp+0x10], edx
    c.eax = 0x8DD19Cu;  // 003128BF mov eax, 0x8DD19C
loc_003128C4:
    c.esi = R32(c.eax);  // 003128C4 mov esi, [eax]
    if (c.esi != R32(0x8DD188u)) goto loc_003128E0;  // 003128CC jnz 0x003128E0
    c.esi = R32(c.eax + 0x4u);  // 003128CE mov esi, [eax+0x04]
    if (c.esi != R32(0x8DD18Cu)) goto loc_003128E0;  // 003128D7 jnz 0x003128E0
    c.ecx = R32(c.eax + 0x8u);  // 003128D9 mov ecx, [eax+0x08]
    W32(c.esp + 0x10u, c.edx);  // 003128DC mov [esp+0x10], edx
loc_003128E0:
    c.esi = 0u;  // 003128E0 xor esi, esi
    c.edi = c.eax;  // 003128E2 mov edi, eax
    W32(c.edi, c.esi);  // 003128E4 mov [edi], esi
    c.eax = c.eax + 0xCu;  // 003128E6 add eax, 0x0C
    ua = c.eax; ub = 0x8DD1CCu;
    W32(c.edi + 0x4u, c.esi);  // 003128EE mov [edi+0x04], esi
    W32(c.edi + 0x8u, c.esi);  // 003128F1 mov [edi+0x08], esi
    if (int32_t(ua) < int32_t(ub)) goto loc_003128C4;  // 003128F4 jl 0x003128C4
    c.eax = R32(0x8DCF18u);  // 003128F6 mov eax, [0x008DCF18]
    c.eax = c.eax + c.eax * 2;  // 003128FB lea eax, [eax+eax*2]
    c.edx = c.eax * 4 + 0x8DD19Cu;  // 003128FE lea edx, [eax*4+0x8DD19C]
    c.eax = R32(0x8DD188u);  // 00312905 mov eax, [0x008DD188]
    W32(c.edx, c.eax);  // 0031290A mov [edx], eax
    c.eax = R32(0x8DD18Cu);  // 0031290C mov eax, [0x008DD18C]
    W32(c.edx + 0x4u, c.eax);  // 00312911 mov [edx+0x04], eax
    c.eax = R32(0x8DD190u);  // 00312914 mov eax, [0x008DD190]
    W32(c.edx + 0x8u, c.eax);  // 00312919 mov [edx+0x08], eax
    c.eax = R32(0x8DCF18u);  // 0031291C mov eax, [0x008DCF18]
    c.edx = c.eax + c.eax * 2;  // 00312921 lea edx, [eax+eax*2]
    c.eax = 0x82C51Cu;  // 00312924 mov eax, 0x82C51C
    W32(c.edx * 4 + 0x8DD1A4u, c.ecx);  // 00312929 mov [edx*4+0x8DD1A4], ecx
    CallAt(c, 0x002B1EB0, 0x00312935);  // 00312930 call 0x002B1EB0
loc_00312935:
    c.esi = R32(0x95F6FCu);  // 00312935 mov esi, [0x0095F6FC]
    c.ebx = 0x40140u;  // 0031293B mov ebx, 0x40140
    CallAt(c, 0x00221FC0, 0x00312945);  // 00312940 call 0x00221FC0
    c.ecx = R32(0x95F6FCu);  // 00312945 mov ecx, [0x0095F6FC]
    c.eax = R32(c.ecx);  // 0031294B mov eax, [ecx]
    c.edi = Pop(c);  // 0031294D pop edi
    c.esi = Pop(c);  // 0031294E pop esi
    c.ebx = Pop(c);  // 0031294F pop ebx
    c.esp = c.esp + 0x8u;  // 00312950 add esp, 0x08
    return Jump(c, R32(c.eax + 0x1Cu));  // 00312953 jmp [eax+0x1C]
loc_00312956:
    c.esp = c.esp + 0x8u;  // 00312956 add esp, 0x08
    return Ret(c);  // 00312959 ret
}

// FE_UpdateBonusLevelsUnlocked (00312B40): whether each of the 13 bonus levels is unlocked (+0x7C): by the cheat, the progress (0x8DCE44) or the save flags (0x95F9B0)
void FE_UpdateBonusLevelsUnlocked(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00312B40 push ecx
    Push(c, c.ebx);  // 00312B41 push ebx
    Push(c, c.ebp);  // 00312B42 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 00312B43 mov ebp, [esp+0x10]
    Push(c, c.esi);  // 00312B47 push esi
    Push(c, c.edi);  // 00312B48 push edi
    c.eax = 0xFFFFFF85u;  // 00312B49 mov eax, 0xFFFFFF85
    c.edi = 0u;  // 00312B4E xor edi, edi
    c.eax = c.eax - c.ebp;  // 00312B50 sub eax, ebp
    c.esi = c.ebp + 0x7Cu;  // 00312B52 lea esi, [ebp+0x7C]
    c.ebx = 0x95F9B0u;  // 00312B55 mov ebx, 0x95F9B0
    W32(c.esp + 0x10u, c.eax);  // 00312B5A mov [esp+0x10], eax
    W32(c.esp + 0x18u, 0xDu);  // 00312B5E mov dword ptr [esp+0x18], 0x0D
    goto loc_00312B70;  // 00312B66 jmp 0x00312B70
loc_00312B68:
    c.eax = R32(c.esp + 0x10u);  // 00312B68 mov eax, [esp+0x10]
    c.esp = c.esp;  // 00312B6C lea esp, [esp]
loc_00312B70:
    W8(c.esi, uint8_t(0x0u));  // 00312B70 mov byte ptr [esi], 0x00
    SetLow8(c.ecx, uint32_t(R8(0x8DCE54u)));  // 00312B73 mov cl, byte ptr [0x008DCE54]
    if ((c.ecx & 0xFF) != 0) goto loc_00312B8D;  // 00312B7B jnz 0x00312B8D
    c.ecx = R32(0x8DCE44u);  // 00312B7D mov ecx, [0x008DCE44]
    c.eax = c.eax + c.esi;  // 00312B83 add eax, esi
    if (int32_t(c.ecx) > int32_t(c.eax)) goto loc_00312B8D;  // 00312B87 jnle 0x00312B8D
    c.eax = 0u;  // 00312B89 xor eax, eax
    goto loc_00312B8F;  // 00312B8B jmp 0x00312B8F
loc_00312B8D:
    c.eax = R32(c.ebx);  // 00312B8D mov eax, [ebx]
loc_00312B8F:
    if (int32_t(c.eax) > int32_t(R32(c.edi + 0x8DCED8u))) {  // 00312B95 jle 0x00312B9A
        W8(c.esi, uint8_t(0x1u));  // 00312B97 mov byte ptr [esi], 0x01
    }
    c.eax = R32(c.ebp + 0x4u);  // 00312B9A mov eax, [ebp+0x04]
    c.ecx = R32(c.edi + c.eax * 1);  // 00312B9D mov ecx, [edi+eax*1]
    c.edx = R32(c.ecx);  // 00312BA0 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x00312BA5);  // 00312BA2 call [edx+0x24]
    if ((c.eax & 0xFF) == 0x1u) {  // 00312BA7 jnz 0x00312BAC
        W8(c.esi, uint8_t(0x0u));  // 00312BA9 mov byte ptr [esi], 0x00
    }
    c.eax = R32(c.esp + 0x18u);  // 00312BAC mov eax, [esp+0x18]
    c.ebx = c.ebx + 0x48u;  // 00312BB0 add ebx, 0x48
    c.edi = c.edi + 0x4u;  // 00312BB3 add edi, 0x04
    c.esi = c.esi + 1u;  // 00312BB6 inc esi
    c.eax = c.eax - 1u;  // 00312BB7 dec eax
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 00312BB8 mov [esp+0x18], eax
    if (ua != 0) goto loc_00312B68;  // 00312BBC jnz 0x00312B68
    c.edi = Pop(c);  // 00312BBE pop edi
    c.esi = Pop(c);  // 00312BBF pop esi
    c.ebp = Pop(c);  // 00312BC0 pop ebp
    c.ebx = Pop(c);  // 00312BC1 pop ebx
    c.ecx = Pop(c);  // 00312BC2 pop ecx
    return Ret(c, 0x4);  // 00312BC3 ret 0x04
}

// FE_LiberatorCreateCrossIcons (003175B0): creates the Liberator menu's cross icons (UIPicture)
void FE_LiberatorCreateCrossIcons(X86Context& c) {
    c.esp = c.esp - 0x40u;  // 003175B0 sub esp, 0x40
    c.xmm[0] = X86Xmm{};  // 003175B3 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EDD4u));  // 003175B6 movss xmm1, dword ptr [0x0083EDD4]
    SetLow8(c.eax, 0xFFu);  // 003175BE mov al, 0xFF
    Push(c, c.esi);  // 003175C0 push esi
    Push(c, 0x40u);  // 003175C1 push 0x40
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 003175C3 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 003175C9 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 003175CF movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 003175D5 movss [esp+0x24], xmm1
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 003175DB movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 003175E1 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 003175E7 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 003175ED movss [esp+0x34], xmm1
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 003175F3 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 003175F9 movss [esp+0x3C], xmm1
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 003175FF movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00317605 movss [esp+0x44], xmm0
    W8(c.esp + 0x8u, uint8_t((c.eax & 0xFF)));  // 0031760B mov byte ptr [esp+0x08], al
    W8(c.esp + 0x9u, uint8_t((c.eax & 0xFF)));  // 0031760F mov byte ptr [esp+0x09], al
    W8(c.esp + 0xAu, uint8_t((c.eax & 0xFF)));  // 00317613 mov byte ptr [esp+0x0A], al
    W8(c.esp + 0xBu, uint8_t((c.eax & 0xFF)));  // 00317617 mov byte ptr [esp+0x0B], al
    W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 0031761B mov byte ptr [esp+0x0C], al
    W8(c.esp + 0xDu, uint8_t((c.eax & 0xFF)));  // 0031761F mov byte ptr [esp+0x0D], al
    W8(c.esp + 0xEu, uint8_t((c.eax & 0xFF)));  // 00317623 mov byte ptr [esp+0x0E], al
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 00317627 mov byte ptr [esp+0x0F], al
    W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 0031762B mov byte ptr [esp+0x10], al
    W8(c.esp + 0x11u, uint8_t((c.eax & 0xFF)));  // 0031762F mov byte ptr [esp+0x11], al
    W8(c.esp + 0x12u, uint8_t((c.eax & 0xFF)));  // 00317633 mov byte ptr [esp+0x12], al
    W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 00317637 mov byte ptr [esp+0x13], al
    W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 0031763B mov byte ptr [esp+0x14], al
    W8(c.esp + 0x15u, uint8_t((c.eax & 0xFF)));  // 0031763F mov byte ptr [esp+0x15], al
    W8(c.esp + 0x16u, uint8_t((c.eax & 0xFF)));  // 00317643 mov byte ptr [esp+0x16], al
    W8(c.esp + 0x17u, uint8_t((c.eax & 0xFF)));  // 00317647 mov byte ptr [esp+0x17], al
    CallAt(c, 0x00042C10, 0x00317650);  // 0031764B call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00317650 add esp, 0x04
    if (c.eax != 0) {  // 00317655 jz 0x00317665
        Push(c, 0x82D844u);  // 00317657 push 0x82D844
        c.esi = c.eax;  // 0031765C mov esi, eax
        CallAt(c, 0x00317050, 0x00317663);  // 0031765E call 0x00317050
        goto loc_00317667;  // 00317663 jmp 0x00317667
    }
    c.eax = 0u;  // 00317665 xor eax, eax
loc_00317667:
    Push(c, 0x82D834u);  // 00317667 push 0x82D834
    Push(c, 0x42C80000u);  // 0031766C push 0x42C80000
    Push(c, 0x7u);  // 00317671 push 0x07
    c.ecx = c.esp + 0x10u;  // 00317673 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00317677 push ecx
    c.ecx = c.esp + 0x24u;  // 00317678 lea ecx, [esp+0x24]
    W32(c.edi + 0x8u, c.eax);  // 0031767C mov [edi+0x08], eax
    c.edx = R32(c.eax);  // 0031767F mov edx, [eax]
    Push(c, c.ecx);  // 00317681 push ecx
    c.ecx = c.eax;  // 00317682 mov ecx, eax
    CallAt(c, R32(c.edx + 0x3Cu), 0x00317687);  // 00317684 call [edx+0x3C]
    Push(c, 0x40u);  // 00317687 push 0x40
    CallAt(c, 0x00042C10, 0x0031768E);  // 00317689 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0031768E add esp, 0x04
    if (c.eax != 0) {  // 00317693 jz 0x003176A3
        Push(c, 0x82D828u);  // 00317695 push 0x82D828
        c.esi = c.eax;  // 0031769A mov esi, eax
        CallAt(c, 0x00317050, 0x003176A1);  // 0031769C call 0x00317050
        goto loc_003176A5;  // 003176A1 jmp 0x003176A5
    }
    c.eax = 0u;  // 003176A3 xor eax, eax
loc_003176A5:
    Push(c, 0x82D818u);  // 003176A5 push 0x82D818
    Push(c, 0x42C80000u);  // 003176AA push 0x42C80000
    Push(c, 0x7u);  // 003176AF push 0x07
    c.ecx = c.esp + 0x10u;  // 003176B1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 003176B5 push ecx
    c.ecx = c.esp + 0x24u;  // 003176B6 lea ecx, [esp+0x24]
    W32(c.edi + 0xCu, c.eax);  // 003176BA mov [edi+0x0C], eax
    c.edx = R32(c.eax);  // 003176BD mov edx, [eax]
    Push(c, c.ecx);  // 003176BF push ecx
    c.ecx = c.eax;  // 003176C0 mov ecx, eax
    CallAt(c, R32(c.edx + 0x3Cu), 0x003176C5);  // 003176C2 call [edx+0x3C]
    c.esi = Pop(c);  // 003176C5 pop esi
    c.esp = c.esp + 0x40u;  // 003176C6 add esp, 0x40
    return Ret(c);  // 003176C9 ret
}

// FE_UpdateBonusVehiclesUnlocked (0031C0E0): whether each bonus vehicle category is unlocked, by the save's counts and the items' availability
void FE_UpdateBonusVehiclesUnlocked(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x90u;  // 0031C0E0 sub esp, 0x90
    Push(c, c.ebx);  // 0031C0E6 push ebx
    Push(c, c.ebp);  // 0031C0E7 push ebp
    c.ebp = R32(c.esp + 0x9Cu);  // 0031C0E8 mov ebp, [esp+0x9C]
    Push(c, c.esi);  // 0031C0EF push esi
    Push(c, c.edi);  // 0031C0F0 push edi
    c.eax = c.esp + 0x10u;  // 0031C0F1 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0031C0F5 push eax
    Push(c, 0x95F924u);  // 0031C0F6 push 0x95F924
    CallAt(c, 0x00312E30, 0x0031C100);  // 0031C0FB call 0x00312E30
    c.eax = c.esp + 0x58u;  // 0031C100 lea eax, [esp+0x58]
    CallAt(c, 0x00312D60, 0x0031C109);  // 0031C104 call 0x00312D60
    c.eax = R32(c.esp + 0x38u);  // 0031C109 mov eax, [esp+0x38]
    c.edi = c.ebp + 0x68u;  // 0031C10D lea edi, [ebp+0x68]
    c.ecx = 0u;  // 0031C110 xor ecx, ecx
    c.edx = c.edi;  // 0031C112 mov edx, edi
    W32(c.edx, c.ecx);  // 0031C114 mov [edx], ecx
    W16(c.edx + 0x4u, uint16_t((c.ecx & 0xFFFF)));  // 0031C116 mov word ptr [edx+0x04], cx
    ua = c.eax; ub = R32(c.esp + 0x80u);
    SetLow8(c.ebx, 0x1u);  // 0031C121 mov bl, 0x01
    if (int32_t(ua) > int32_t(ub)) {  // 0031C123 jle 0x0031C127
        W8(c.edi, uint8_t((c.ebx & 0xFF)));  // 0031C125 mov byte ptr [edi], bl
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 0031C127 mov ecx, [esp+0x3C]
    if (int32_t(c.ecx) > int32_t(R32(c.esp + 0x84u))) {  // 0031C132 jle 0x0031C137
        W8(c.ebp + 0x69u, uint8_t((c.ebx & 0xFF)));  // 0031C134 mov byte ptr [ebp+0x69], bl
    }
    c.edx = R32(c.esp + 0x48u);  // 0031C137 mov edx, [esp+0x48]
    if (int32_t(c.edx) > int32_t(R32(c.esp + 0x90u))) {  // 0031C142 jle 0x0031C147
        W8(c.ebp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 0031C144 mov byte ptr [ebp+0x6C], bl
    }
    c.eax = R32(c.esp + 0x44u);  // 0031C147 mov eax, [esp+0x44]
    if (int32_t(c.eax) > int32_t(R32(c.esp + 0x8Cu))) {  // 0031C152 jle 0x0031C157
        W8(c.ebp + 0x6Bu, uint8_t((c.ebx & 0xFF)));  // 0031C154 mov byte ptr [ebp+0x6B], bl
    }
    c.ecx = R32(c.esp + 0x40u);  // 0031C157 mov ecx, [esp+0x40]
    if (int32_t(c.ecx) > int32_t(R32(c.esp + 0x88u))) {  // 0031C162 jle 0x0031C167
        W8(c.ebp + 0x6Au, uint8_t((c.ebx & 0xFF)));  // 0031C164 mov byte ptr [ebp+0x6A], bl
    }
    c.edx = R32(c.esp + 0x4Cu);  // 0031C167 mov edx, [esp+0x4C]
    if (int32_t(c.edx) > int32_t(R32(c.esp + 0x94u))) {  // 0031C172 jle 0x0031C177
        W8(c.ebp + 0x6Du, uint8_t((c.ebx & 0xFF)));  // 0031C174 mov byte ptr [ebp+0x6D], bl
    }
    c.esi = 0u;  // 0031C177 xor esi, esi
    c.esp = c.esp;  // 0031C179 lea esp, [esp]
loc_0031C180:
    c.eax = R32(c.ebp + 0x4u);  // 0031C180 mov eax, [ebp+0x04]
    c.ecx = R32(c.esi + c.eax * 1);  // 0031C183 mov ecx, [esi+eax*1]
    c.edx = R32(c.ecx);  // 0031C186 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x0031C18B);  // 0031C188 call [edx+0x24]
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) {  // 0031C18D jnz 0x0031C192
        W8(c.edi, uint8_t(0x0u));  // 0031C18F mov byte ptr [edi], 0x00
    }
    c.esi = c.esi + 0x4u;  // 0031C192 add esi, 0x04
    c.edi = c.edi + 1u;  // 0031C195 inc edi
    if (int32_t(c.esi) < int32_t(0x18u)) goto loc_0031C180;  // 0031C199 jl 0x0031C180
    c.edi = Pop(c);  // 0031C19B pop edi
    c.esi = Pop(c);  // 0031C19C pop esi
    c.ebp = Pop(c);  // 0031C19D pop ebp
    c.ebx = Pop(c);  // 0031C19E pop ebx
    c.esp = c.esp + 0x90u;  // 0031C19F add esp, 0x90
    return Ret(c, 0x4);  // 0031C1A5 ret 0x04
}

// FE_UpdateBonusWeaponsUnlocked (0031CEB0): whether each bonus weapon category is unlocked, by the save's counts and the items' availability
void FE_UpdateBonusWeaponsUnlocked(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x90u;  // 0031CEB0 sub esp, 0x90
    Push(c, c.ebx);  // 0031CEB6 push ebx
    Push(c, c.ebp);  // 0031CEB7 push ebp
    Push(c, c.esi);  // 0031CEB8 push esi
    c.eax = c.esp + 0xCu;  // 0031CEB9 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0031CEBD push eax
    Push(c, 0x95F924u);  // 0031CEBE push 0x95F924
    CallAt(c, 0x00312E30, 0x0031CEC8);  // 0031CEC3 call 0x00312E30
    c.eax = c.esp + 0x54u;  // 0031CEC8 lea eax, [esp+0x54]
    CallAt(c, 0x00312D60, 0x0031CED1);  // 0031CECC call 0x00312D60
    c.eax = R32(c.esp + 0xCu);  // 0031CED1 mov eax, [esp+0x0C]
    c.ecx = 0u;  // 0031CED5 xor ecx, ecx
    c.ebp = c.edi + 0x78u;  // 0031CED7 lea ebp, [edi+0x78]
    c.edx = c.ebp;  // 0031CEDA mov edx, ebp
    W32(c.edx, c.ecx);  // 0031CEDC mov [edx], ecx
    W32(c.edx + 0x4u, c.ecx);  // 0031CEDE mov [edx+0x04], ecx
    W16(c.edx + 0x8u, uint16_t((c.ecx & 0xFFFF)));  // 0031CEE1 mov word ptr [edx+0x08], cx
    ua = c.eax; ub = R32(c.esp + 0x54u);
    SetLow8(c.ebx, 0x1u);  // 0031CEE9 mov bl, 0x01
    if (int32_t(ua) > int32_t(ub)) {  // 0031CEEB jle 0x0031CEF0
        W8(c.ebp, uint8_t((c.ebx & 0xFF)));  // 0031CEED mov byte ptr [ebp], bl
    }
    c.ecx = R32(c.esp + 0x10u);  // 0031CEF0 mov ecx, [esp+0x10]
    if (int32_t(c.ecx) > int32_t(R32(c.esp + 0x58u))) {  // 0031CEF8 jle 0x0031CEFD
        W8(c.edi + 0x79u, uint8_t((c.ebx & 0xFF)));  // 0031CEFA mov byte ptr [edi+0x79], bl
    }
    c.edx = R32(c.esp + 0x14u);  // 0031CEFD mov edx, [esp+0x14]
    if (int32_t(c.edx) > int32_t(R32(c.esp + 0x5Cu))) {  // 0031CF05 jle 0x0031CF0A
        W8(c.edi + 0x7Au, uint8_t((c.ebx & 0xFF)));  // 0031CF07 mov byte ptr [edi+0x7A], bl
    }
    c.eax = R32(c.esp + 0x18u);  // 0031CF0A mov eax, [esp+0x18]
    if (int32_t(c.eax) > int32_t(R32(c.esp + 0x60u))) {  // 0031CF12 jle 0x0031CF17
        W8(c.edi + 0x7Bu, uint8_t((c.ebx & 0xFF)));  // 0031CF14 mov byte ptr [edi+0x7B], bl
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0031CF17 mov ecx, [esp+0x1C]
    if (int32_t(c.ecx) > int32_t(R32(c.esp + 0x64u))) {  // 0031CF1F jle 0x0031CF24
        W8(c.edi + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 0031CF21 mov byte ptr [edi+0x7C], bl
    }
    c.edx = R32(c.esp + 0x20u);  // 0031CF24 mov edx, [esp+0x20]
    if (int32_t(c.edx) > int32_t(R32(c.esp + 0x68u))) {  // 0031CF2C jle 0x0031CF31
        W8(c.edi + 0x7Du, uint8_t((c.ebx & 0xFF)));  // 0031CF2E mov byte ptr [edi+0x7D], bl
    }
    c.eax = R32(c.esp + 0x24u);  // 0031CF31 mov eax, [esp+0x24]
    if (int32_t(c.eax) > int32_t(R32(c.esp + 0x6Cu))) {  // 0031CF39 jle 0x0031CF3E
        W8(c.edi + 0x7Eu, uint8_t((c.ebx & 0xFF)));  // 0031CF3B mov byte ptr [edi+0x7E], bl
    }
    c.ecx = R32(c.esp + 0x28u);  // 0031CF3E mov ecx, [esp+0x28]
    if (int32_t(c.ecx) > int32_t(R32(c.esp + 0x70u))) {  // 0031CF46 jle 0x0031CF4B
        W8(c.edi + 0x7Fu, uint8_t((c.ebx & 0xFF)));  // 0031CF48 mov byte ptr [edi+0x7F], bl
    }
    c.edx = R32(c.esp + 0x2Cu);  // 0031CF4B mov edx, [esp+0x2C]
    if (int32_t(c.edx) > int32_t(R32(c.esp + 0x74u))) {  // 0031CF53 jle 0x0031CF5B
        W8(c.edi + 0x80u, uint8_t((c.ebx & 0xFF)));  // 0031CF55 mov byte ptr [edi+0x80], bl
    }
    c.eax = R32(c.esp + 0x30u);  // 0031CF5B mov eax, [esp+0x30]
    if (int32_t(c.eax) > int32_t(R32(c.esp + 0x78u))) {  // 0031CF63 jle 0x0031CF6B
        W8(c.edi + 0x81u, uint8_t((c.ebx & 0xFF)));  // 0031CF65 mov byte ptr [edi+0x81], bl
    }
    c.esi = 0u;  // 0031CF6B xor esi, esi
    c.ecx = c.ecx;  // 0031CF6D lea ecx, [ecx]
loc_0031CF70:
    c.ecx = R32(c.edi + 0x4u);  // 0031CF70 mov ecx, [edi+0x04]
    c.ecx = R32(c.esi + c.ecx * 1);  // 0031CF73 mov ecx, [esi+ecx*1]
    c.edx = R32(c.ecx);  // 0031CF76 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x0031CF7B);  // 0031CF78 call [edx+0x24]
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) {  // 0031CF7D jnz 0x0031CF83
        W8(c.ebp, uint8_t(0x0u));  // 0031CF7F mov byte ptr [ebp], 0x00
    }
    c.esi = c.esi + 0x4u;  // 0031CF83 add esi, 0x04
    c.ebp = c.ebp + 1u;  // 0031CF86 inc ebp
    if (int32_t(c.esi) < int32_t(0x28u)) goto loc_0031CF70;  // 0031CF8A jl 0x0031CF70
    c.esi = Pop(c);  // 0031CF8C pop esi
    c.ebp = Pop(c);  // 0031CF8D pop ebp
    c.ebx = Pop(c);  // 0031CF8E pop ebx
    c.esp = c.esp + 0x90u;  // 0031CF8F add esp, 0x90
    return Ret(c);  // 0031CF95 ret
}

// Matrix4_SetRotationZ (003212F0): a 4x4 matrix at eax: the rotation about z by an angle (fsin, fcos)
void Matrix4_SetRotationZ(X86Context& c) {
    Push(c, c.ebp);  // 003212F0 push ebp
    c.ebp = c.esp;  // 003212F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 003212F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 003212F6 sub esp, 0x20
    x87_push(c, double(F(c.ebp + 0x8u)));  // 003212F9 fld [ebp+0x08]
    c.ecx = c.eax + 0x10u;  // 003212FC lea ecx, [eax+0x10]
    { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 003212FF fsin
    FstpF(c, c.esp + 0xCu);  // 00321301 fstp [esp+0x0C]
    x87_push(c, double(F(c.ebp + 0x8u)));  // 00321305 fld [ebp+0x08]
    { ST(c, 0) = std::cos(ST(c, 0)); c.fsw &= ~0x400; }  // 00321308 fcos
    FstpF(c, c.esp + 0x8u);  // 0032130A fstp [esp+0x08]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0032130E movss xmm0, dword ptr [esp+0x08]
    LoadSS(c, 2, R32(c.esp + 0x8u));  // 00321314 movss xmm2, dword ptr [esp+0x08]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0032131A movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EAFCu));  // 00321320 movss xmm0, dword ptr [0x0083EAFC]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00321328 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0032132E movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00321334 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0032133A movss xmm0, dword ptr [esp+0x08]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00321340 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00321346 movaps xmm0, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0032134B movups [eax], xmm0
    c.xmm[0] = X86Xmm{};  // 0032134E xorps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 00321351 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xCu);  // 00321354 subss xmm1, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0032135A movss [esp+0x1C], xmm1
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00321360 movss [esp+0x10], xmm1
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00321366 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 0032136C movss [esp+0x14], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00321372 movaps xmm1, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00321377 movaps [esp+0x10], xmm1
    c.edx = R32(c.esp + 0x10u);  // 0032137C mov edx, [esp+0x10]
    LoadSS(c, 1, R32(0x83EB20u));  // 00321380 movss xmm1, dword ptr [0x0083EB20]
    W32(c.ecx, c.edx);  // 00321388 mov [ecx], edx
    c.edx = R32(c.esp + 0x14u);  // 0032138A mov edx, [esp+0x14]
    W32(c.ecx + 0x4u, c.edx);  // 0032138E mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x18u);  // 00321391 mov edx, [esp+0x18]
    W32(c.ecx + 0x8u, c.edx);  // 00321395 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x1Cu);  // 00321398 mov edx, [esp+0x1C]
    W32(c.ecx + 0xCu, c.edx);  // 0032139C mov [ecx+0x0C], edx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0032139F movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 003213A5 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 003213AB movss [esp+0x10], xmm0
    c.ecx = c.eax + 0x20u;  // 003213B1 lea ecx, [eax+0x20]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 003213B4 movss [esp+0x18], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 003213BA movaps xmm1, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 003213BF movaps [esp+0x10], xmm1
    c.edx = R32(c.esp + 0x10u);  // 003213C4 mov edx, [esp+0x10]
    W32(c.ecx, c.edx);  // 003213C8 mov [ecx], edx
    c.edx = R32(c.esp + 0x14u);  // 003213CA mov edx, [esp+0x14]
    W32(c.ecx + 0x4u, c.edx);  // 003213CE mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x18u);  // 003213D1 mov edx, [esp+0x18]
    W32(c.ecx + 0x8u, c.edx);  // 003213D5 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x1Cu);  // 003213D8 mov edx, [esp+0x1C]
    W32(c.ecx + 0xCu, c.edx);  // 003213DC mov [ecx+0x0C], edx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 003213DF movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 003213E5 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 003213EB movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 003213F1 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 003213F7 movaps xmm0, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 003213FC movaps [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 00321401 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 00321405 mov edx, [esp+0x14]
    c.eax = c.eax + 0x30u;  // 00321409 add eax, 0x30
    W32(c.eax, c.ecx);  // 0032140C mov [eax], ecx
    c.ecx = R32(c.esp + 0x18u);  // 0032140E mov ecx, [esp+0x18]
    W32(c.eax + 0x4u, c.edx);  // 00321412 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x1Cu);  // 00321415 mov edx, [esp+0x1C]
    W32(c.eax + 0x8u, c.ecx);  // 00321419 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 0032141C mov [eax+0x0C], edx
    c.esp = c.ebp;  // 0032141F mov esp, ebp
    c.ebp = Pop(c);  // 00321421 pop ebp
    return Ret(c);  // 00321422 ret
}

}  // namespace decomp

DECOMP_FUNC(0030CCB0) { decomp::SaveMenu_UpdateLabelColors(ctx); }
DECOMP_FUNC(0030D3E0) { decomp::Menu_ShowSelectedItem(ctx); }
DECOMP_FUNC(00312870) { decomp::FE_ProcessLaunchInfo(ctx); }
DECOMP_FUNC(00312B40) { decomp::FE_UpdateBonusLevelsUnlocked(ctx); }
DECOMP_FUNC(003175B0) { decomp::FE_LiberatorCreateCrossIcons(ctx); }
DECOMP_FUNC(0031C0E0) { decomp::FE_UpdateBonusVehiclesUnlocked(ctx); }
DECOMP_FUNC(0031CEB0) { decomp::FE_UpdateBonusWeaponsUnlocked(ctx); }
DECOMP_FUNC(003212F0) { decomp::Matrix4_SetRotationZ(ctx); }

// ---- a3 round 4 ----
// Agent 3, round 4: game functions of 0x1E0000 and above: front end quads, profile copies, bonus menus and text.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r4.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// UIQuad_SetWipe (00310820): sets a quad's wipe: its vertex positions and UVs cut at the wipe fraction
void UIQuad_SetWipe(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x20u;  // 00310820 sub esp, 0x20
    Push(c, c.ebp);  // 00310823 push ebp
    c.ebp = R32(c.esp + 0x2Cu);  // 00310824 mov ebp, [esp+0x2C]
    if (c.ebp == 0) goto loc_00310AAE;  // 0031082A jz 0x00310AAE
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00310830 movss xmm1, dword ptr [esp+0x28]
    if (c.xmm[1].f[0] > F(0x83EB20u)) {  // 0031083D jbe 0x00310854
        LoadSS(c, 0, R32(0x83EBA8u));  // 0031083F movss xmm0, dword ptr [0x0083EBA8]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00310847 subss xmm0, xmm1
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0031084B movss [esp+0x28], xmm0
        c.xmm[1] = c.xmm[0];  // 00310851 movaps xmm1, xmm0
    }
    if (c.ebp == 0x1u) goto loc_0031086A;  // 00310857 jz 0x0031086A
    if (c.ebp == 0x2u) goto loc_0031086A;  // 0031085C jz 0x0031086A
    LoadSS(c, 0, R32(c.edi + 0x28u));  // 0031085E movss xmm0, dword ptr [edi+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x4u);  // 00310863 subss xmm0, [edi+0x04]
    goto loc_00310873;  // 00310868 jmp 0x00310873
loc_0031086A:
    LoadSS(c, 0, R32(c.edi + 0x24u));  // 0031086A movss xmm0, dword ptr [edi+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi);  // 0031086F subss xmm0, [edi]
loc_00310873:
    ua = c.ebp; ub = 0x1u;
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x34u);  // 00310876 mulss xmm0, [esp+0x34]
    if (ua != ub) goto loc_0031090F;  // 0031087C jnz 0x0031090F
    LoadSS(c, 5, R32(c.edi + 0x7Cu));  // 00310882 movss xmm5, dword ptr [edi+0x7C]
    c.xmm[2] = c.xmm[0];  // 00310887 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0031088A mulss xmm2, xmm1
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[2].f[0];  // 0031088E subss xmm5, xmm2
    W32(c.esp + 0x14u, c.xmm[5].u[0]);  // 00310892 movss [esp+0x14], xmm5
loc_00310898:
    ua = c.ebp; ub = 0x4u;
    LoadSS(c, 3, R32(c.edi + 0x7Cu));  // 0031089B movss xmm3, dword ptr [edi+0x7C]
    W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 003108A0 movss [esp+0x20], xmm3
    if (ua != ub) goto loc_00310934;  // 003108A6 jnz 0x00310934
    LoadSS(c, 4, R32(c.edi + 0x80u));  // 003108AC movss xmm4, dword ptr [edi+0x80]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 003108B4 mulss xmm0, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 003108B8 subss xmm4, xmm0
    W32(c.esp + 0x4u, c.xmm[4].u[0]);  // 003108BC movss [esp+0x04], xmm4
loc_003108C2:
    LoadSS(c, 0, R32(c.edi + 0x80u));  // 003108C2 movss xmm0, dword ptr [edi+0x80]
loc_003108CA:
    LoadSS(c, 1, R32(c.edi + 0x5Cu));  // 003108CA movss xmm1, dword ptr [edi+0x5C]
    LoadSS(c, 2, R32(c.edi + 0x48u));  // 003108CF movss xmm2, dword ptr [edi+0x48]
    fa = c.xmm[2].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 003108D7 movss [esp+0x10], xmm0
    if (!(fa >= fb)) goto loc_00310955;  // 003108DD jb 0x00310955
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 003108DF subss xmm2, xmm1
    LoadSS(c, 1, R32(0x83EB4Cu));  // 003108E3 movss xmm1, dword ptr [0x0083EB4C]
    if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_00310966;  // 003108EE jbe 0x00310966
loc_003108F0:
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 003108F0 mov byte ptr [esp+0x2C], 0x01
    W32(c.esp + 0x18u, c.xmm[5].u[0]);  // 003108F5 movss [esp+0x18], xmm5
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 003108FB movss [esp+0x1C], xmm3
    W32(c.esp + 0xCu, c.xmm[4].u[0]);  // 00310901 movss [esp+0x0C], xmm4
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00310907 movss [esp+0x08], xmm0
    goto loc_00310983;  // 0031090D jmp 0x00310983
loc_0031090F:
    ua = c.ebp; ub = 0x2u;
    LoadSS(c, 5, R32(c.edi + 0x40u));  // 00310912 movss xmm5, dword ptr [edi+0x40]
    W32(c.esp + 0x14u, c.xmm[5].u[0]);  // 00310917 movss [esp+0x14], xmm5
    if (ua != ub) goto loc_00310898;  // 0031091D jnz 0x00310898
    c.xmm[3] = c.xmm[0];  // 00310923 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];  // 00310926 mulss xmm3, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[5].f[0];  // 0031092A addss xmm3, xmm5
    W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 0031092E movss [esp+0x20], xmm3
loc_00310934:
    ua = c.ebp; ub = 0x3u;
    LoadSS(c, 4, R32(c.edi + 0x44u));  // 00310937 movss xmm4, dword ptr [edi+0x44]
    W32(c.esp + 0x4u, c.xmm[4].u[0]);  // 0031093C movss [esp+0x04], xmm4
    if (ua != ub) goto loc_003108C2;  // 00310942 jnz 0x003108C2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00310948 mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 0031094C addss xmm0, xmm4
    goto loc_003108CA;  // 00310950 jmp 0x003108CA
loc_00310955:
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00310955 subss xmm1, xmm2
    LoadSS(c, 2, R32(0x83EB4Cu));  // 00310959 movss xmm2, dword ptr [0x0083EB4C]
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) goto loc_003108F0;  // 00310964 jnbe 0x003108F0
loc_00310966:
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 00310966 mov byte ptr [esp+0x2C], 0x00
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 0031096B movss [esp+0x18], xmm3
    W32(c.esp + 0x1Cu, c.xmm[5].u[0]);  // 00310971 movss [esp+0x1C], xmm5
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00310977 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[4].u[0]);  // 0031097D movss [esp+0x08], xmm4
loc_00310983:
    Push(c, c.ebx);  // 00310983 push ebx
    Push(c, c.esi);  // 00310984 push esi
    c.esi = 0u;  // 00310985 xor esi, esi
    c.ebx = c.edi + 0x40u;  // 00310987 lea ebx, [edi+0x40]
    c.ebx = c.ebx;  // 0031098A lea ebx, [ebx]
loc_00310990:
    c.eax = R32(c.esp + c.esi * 4 + 0xCu);  // 00310990 mov eax, [esp+esi*4+0x0C]
    c.ecx = R32(c.esp + c.esi * 4 + 0x1Cu);  // 00310994 mov ecx, [esp+esi*4+0x1C]
    Push(c, c.eax);  // 00310998 push eax
    Push(c, c.ecx);  // 00310999 push ecx
    Push(c, c.esi);  // 0031099A push esi
    Push(c, c.ebx);  // 0031099B push ebx
    CallAt(c, 0x0005DF30, 0x003109A1);  // 0031099C call 0x0005DF30
    c.esp = c.esp + 0x10u;  // 003109A1 add esp, 0x10
    c.esi = c.esi + 1u;  // 003109A4 inc esi
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_00310990;  // 003109A8 jl 0x00310990
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 003109AA movss xmm1, dword ptr [esp+0x38]
    if (!(c.xmm[1].f[0] > F(0x83EAFCu))) goto loc_00310AAC;  // 003109B7 jbe 0x00310AAC
    ua = c.ebp; ub = 0x1u;
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 003109C0 movss xmm0, dword ptr [esp+0x30]
    if (ua != ub) goto loc_00310A3A;  // 003109C6 jnz 0x00310A3A
    LoadSS(c, 4, R32(c.edi + 0x84u));  // 003109C8 movss xmm4, dword ptr [edi+0x84]
    c.xmm[2] = c.xmm[0];  // 003109D0 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 003109D3 mulss xmm2, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 003109D7 subss xmm4, xmm2
    W32(c.esp + 0xCu, c.xmm[4].u[0]);  // 003109DB movss [esp+0x0C], xmm4
loc_003109E1:
    ua = c.ebp; ub = 0x4u;
    LoadSS(c, 2, R32(c.edi + 0x84u));  // 003109E4 movss xmm2, dword ptr [edi+0x84]
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 003109EC movss [esp+0x18], xmm2
    if (ua != ub) goto loc_00310A5E;  // 003109F2 jnz 0x00310A5E
    LoadSS(c, 3, R32(c.edi + 0x88u));  // 003109F4 movss xmm3, dword ptr [edi+0x88]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 003109FC mulss xmm0, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 00310A00 subss xmm3, xmm0
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 00310A04 movss [esp+0x1C], xmm3
loc_00310A0A:
    LoadSS(c, 0, R32(c.edi + 0x88u));  // 00310A0A movss xmm0, dword ptr [edi+0x88]
loc_00310A12:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x34u)));  // 00310A12 mov al, byte ptr [esp+0x34]
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00310A18 movss [esp+0x28], xmm0
    if (ua == 0) goto loc_00310A78;  // 00310A1E jz 0x00310A78
    W32(c.esp + 0x10u, c.xmm[4].u[0]);  // 00310A20 movss [esp+0x10], xmm4
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 00310A26 movss [esp+0x14], xmm2
    W32(c.esp + 0x24u, c.xmm[3].u[0]);  // 00310A2C movss [esp+0x24], xmm3
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00310A32 movss [esp+0x20], xmm0
    goto loc_00310A90;  // 00310A38 jmp 0x00310A90
loc_00310A3A:
    ua = c.ebp; ub = 0x2u;
    LoadSS(c, 4, R32(c.edi + 0x48u));  // 00310A3D movss xmm4, dword ptr [edi+0x48]
    W32(c.esp + 0xCu, c.xmm[4].u[0]);  // 00310A42 movss [esp+0x0C], xmm4
    if (ua != ub) goto loc_003109E1;  // 00310A48 jnz 0x003109E1
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 00310A4A movss xmm2, dword ptr [esp+0x30]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00310A50 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[4].f[0];  // 00310A54 addss xmm2, xmm4
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 00310A58 movss [esp+0x18], xmm2
loc_00310A5E:
    ua = c.ebp; ub = 0x3u;
    LoadSS(c, 3, R32(c.edi + 0x4Cu));  // 00310A61 movss xmm3, dword ptr [edi+0x4C]
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 00310A66 movss [esp+0x1C], xmm3
    if (ua != ub) goto loc_00310A0A;  // 00310A6C jnz 0x00310A0A
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00310A6E mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 00310A72 addss xmm0, xmm3
    goto loc_00310A12;  // 00310A76 jmp 0x00310A12
loc_00310A78:
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 00310A78 movss [esp+0x10], xmm2
    W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 00310A7E movss [esp+0x14], xmm4
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00310A84 movss [esp+0x24], xmm0
    W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 00310A8A movss [esp+0x20], xmm3
loc_00310A90:
    c.esi = 0u;  // 00310A90 xor esi, esi
loc_00310A92:
    c.edx = R32(c.esp + c.esi * 4 + 0x1Cu);  // 00310A92 mov edx, [esp+esi*4+0x1C]
    c.eax = R32(c.esp + c.esi * 4 + 0xCu);  // 00310A96 mov eax, [esp+esi*4+0x0C]
    Push(c, c.edx);  // 00310A9A push edx
    Push(c, c.eax);  // 00310A9B push eax
    Push(c, c.esi);  // 00310A9C push esi
    Push(c, c.ebx);  // 00310A9D push ebx
    CallAt(c, 0x0005DF60, 0x00310AA3);  // 00310A9E call 0x0005DF60
    c.esp = c.esp + 0x10u;  // 00310AA3 add esp, 0x10
    c.esi = c.esi + 1u;  // 00310AA6 inc esi
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_00310A92;  // 00310AAA jl 0x00310A92
loc_00310AAC:
    c.esi = Pop(c);  // 00310AAC pop esi
    c.ebx = Pop(c);  // 00310AAD pop ebx
loc_00310AAE:
    c.ebp = Pop(c);  // 00310AAE pop ebp
    c.esp = c.esp + 0x20u;  // 00310AAF add esp, 0x20
    return Ret(c, 0x10);  // 00310AB2 ret 0x10
}

// ProfileSettings_Copy (00311F90): copies a profile's settings block (ecx to eax), field by field
void ProfileSettings_Copy(X86Context& c) {
    Push(c, c.ebx);  // 00311F90 push ebx
    Push(c, c.esi);  // 00311F91 push esi
    Push(c, c.edi);  // 00311F92 push edi
    c.edx = R32(c.ecx + 0x10u);  // 00311F93 mov edx, [ecx+0x10]
    W32(c.eax + 0x10u, c.edx);  // 00311F96 mov [eax+0x10], edx
    c.edx = R32(c.ecx + 0x14u);  // 00311F99 mov edx, [ecx+0x14]
    W32(c.eax + 0x14u, c.edx);  // 00311F9C mov [eax+0x14], edx
    c.edx = R32(c.ecx + 0x18u);  // 00311F9F mov edx, [ecx+0x18]
    W32(c.eax + 0x18u, c.edx);  // 00311FA2 mov [eax+0x18], edx
    c.edx = R32(c.ecx + 0x1Cu);  // 00311FA5 mov edx, [ecx+0x1C]
    W32(c.eax + 0x1Cu, c.edx);  // 00311FA8 mov [eax+0x1C], edx
    c.edx = R32(c.ecx + 0x20u);  // 00311FAB mov edx, [ecx+0x20]
    W32(c.eax + 0x20u, c.edx);  // 00311FAE mov [eax+0x20], edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x24u)));  // 00311FB1 mov dl, byte ptr [ecx+0x24]
    W8(c.eax + 0x24u, uint8_t((c.edx & 0xFF)));  // 00311FB4 mov byte ptr [eax+0x24], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x25u)));  // 00311FB7 mov dl, byte ptr [ecx+0x25]
    W8(c.eax + 0x25u, uint8_t((c.edx & 0xFF)));  // 00311FBA mov byte ptr [eax+0x25], dl
    c.edx = R32(c.ecx + 0x28u);  // 00311FBD mov edx, [ecx+0x28]
    W32(c.eax + 0x28u, c.edx);  // 00311FC0 mov [eax+0x28], edx
    c.edx = R32(c.ecx + 0x2Cu);  // 00311FC3 mov edx, [ecx+0x2C]
    W32(c.eax + 0x2Cu, c.edx);  // 00311FC6 mov [eax+0x2C], edx
    c.edx = R32(c.ecx + 0x30u);  // 00311FC9 mov edx, [ecx+0x30]
    W32(c.eax + 0x30u, c.edx);  // 00311FCC mov [eax+0x30], edx
    c.edx = R32(c.ecx + 0x34u);  // 00311FCF mov edx, [ecx+0x34]
    W32(c.eax + 0x34u, c.edx);  // 00311FD2 mov [eax+0x34], edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x38u)));  // 00311FD5 mov dl, byte ptr [ecx+0x38]
    W8(c.eax + 0x38u, uint8_t((c.edx & 0xFF)));  // 00311FD8 mov byte ptr [eax+0x38], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x39u)));  // 00311FDB mov dl, byte ptr [ecx+0x39]
    W8(c.eax + 0x39u, uint8_t((c.edx & 0xFF)));  // 00311FDE mov byte ptr [eax+0x39], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x3Au)));  // 00311FE1 mov dl, byte ptr [ecx+0x3A]
    W8(c.eax + 0x3Au, uint8_t((c.edx & 0xFF)));  // 00311FE4 mov byte ptr [eax+0x3A], dl
    c.edx = R32(c.ecx + 0x3Cu);  // 00311FE7 mov edx, [ecx+0x3C]
    W32(c.eax + 0x3Cu, c.edx);  // 00311FEA mov [eax+0x3C], edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x40u)));  // 00311FED mov dl, byte ptr [ecx+0x40]
    W8(c.eax + 0x40u, uint8_t((c.edx & 0xFF)));  // 00311FF0 mov byte ptr [eax+0x40], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x41u)));  // 00311FF3 mov dl, byte ptr [ecx+0x41]
    W8(c.eax + 0x41u, uint8_t((c.edx & 0xFF)));  // 00311FF6 mov byte ptr [eax+0x41], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x42u)));  // 00311FF9 mov dl, byte ptr [ecx+0x42]
    W8(c.eax + 0x42u, uint8_t((c.edx & 0xFF)));  // 00311FFC mov byte ptr [eax+0x42], dl
    c.edx = R32(c.ecx + 0x44u);  // 00311FFF mov edx, [ecx+0x44]
    W32(c.eax + 0x44u, c.edx);  // 00312002 mov [eax+0x44], edx
    c.edx = R32(c.ecx + 0x48u);  // 00312005 mov edx, [ecx+0x48]
    W32(c.eax + 0x48u, c.edx);  // 00312008 mov [eax+0x48], edx
    c.edx = R32(c.ecx + 0x4Cu);  // 0031200B mov edx, [ecx+0x4C]
    W32(c.eax + 0x4Cu, c.edx);  // 0031200E mov [eax+0x4C], edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x50u)));  // 00312011 mov dl, byte ptr [ecx+0x50]
    W8(c.eax + 0x50u, uint8_t((c.edx & 0xFF)));  // 00312014 mov byte ptr [eax+0x50], dl
    c.edx = R32(c.ecx + 0x54u);  // 00312017 mov edx, [ecx+0x54]
    W32(c.eax + 0x54u, c.edx);  // 0031201A mov [eax+0x54], edx
    c.edx = R32(c.ecx + 0x58u);  // 0031201D mov edx, [ecx+0x58]
    W32(c.eax + 0x58u, c.edx);  // 00312020 mov [eax+0x58], edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x5Cu)));  // 00312023 mov dl, byte ptr [ecx+0x5C]
    W8(c.eax + 0x5Cu, uint8_t((c.edx & 0xFF)));  // 00312026 mov byte ptr [eax+0x5C], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x5Du)));  // 00312029 mov dl, byte ptr [ecx+0x5D]
    W8(c.eax + 0x5Du, uint8_t((c.edx & 0xFF)));  // 0031202C mov byte ptr [eax+0x5D], dl
    c.edx = R32(c.ecx + 0x60u);  // 0031202F mov edx, [ecx+0x60]
    W32(c.eax + 0x60u, c.edx);  // 00312032 mov [eax+0x60], edx
    c.edx = R32(c.ecx + 0x64u);  // 00312035 mov edx, [ecx+0x64]
    W32(c.eax + 0x64u, c.edx);  // 00312038 mov [eax+0x64], edx
    c.edx = R32(c.ecx + 0x68u);  // 0031203B mov edx, [ecx+0x68]
    W32(c.eax + 0x68u, c.edx);  // 0031203E mov [eax+0x68], edx
    c.edx = R32(c.ecx + 0x6Cu);  // 00312041 mov edx, [ecx+0x6C]
    W32(c.eax + 0x6Cu, c.edx);  // 00312044 mov [eax+0x6C], edx
    c.edx = R32(c.ecx + 0x70u);  // 00312047 mov edx, [ecx+0x70]
    W32(c.eax + 0x70u, c.edx);  // 0031204A mov [eax+0x70], edx
    c.edx = R32(c.ecx + 0x74u);  // 0031204D mov edx, [ecx+0x74]
    W32(c.eax + 0x74u, c.edx);  // 00312050 mov [eax+0x74], edx
    c.edx = R32(c.ecx + 0x78u);  // 00312053 mov edx, [ecx+0x78]
    W32(c.eax + 0x78u, c.edx);  // 00312056 mov [eax+0x78], edx
    c.edx = R32(c.ecx + 0x7Cu);  // 00312059 mov edx, [ecx+0x7C]
    W32(c.eax + 0x7Cu, c.edx);  // 0031205C mov [eax+0x7C], edx
    c.edx = R32(c.ecx + 0x80u);  // 0031205F mov edx, [ecx+0x80]
    W32(c.eax + 0x80u, c.edx);  // 00312065 mov [eax+0x80], edx
    c.edx = R32(c.ecx + 0x84u);  // 0031206B mov edx, [ecx+0x84]
    W32(c.eax + 0x84u, c.edx);  // 00312071 mov [eax+0x84], edx
    c.edx = R32(c.ecx + 0x88u);  // 00312077 mov edx, [ecx+0x88]
    W32(c.eax + 0x88u, c.edx);  // 0031207D mov [eax+0x88], edx
    c.edx = R32(c.ecx + 0x8Cu);  // 00312083 mov edx, [ecx+0x8C]
    W32(c.eax + 0x8Cu, c.edx);  // 00312089 mov [eax+0x8C], edx
    c.edx = R32(c.ecx + 0x90u);  // 0031208F mov edx, [ecx+0x90]
    W32(c.eax + 0x90u, c.edx);  // 00312095 mov [eax+0x90], edx
    c.edx = R32(c.ecx + 0x94u);  // 0031209B mov edx, [ecx+0x94]
    W32(c.eax + 0x94u, c.edx);  // 003120A1 mov [eax+0x94], edx
    c.edx = R32(c.ecx + 0x98u);  // 003120A7 mov edx, [ecx+0x98]
    W32(c.eax + 0x98u, c.edx);  // 003120AD mov [eax+0x98], edx
    c.edx = R32(c.ecx + 0x9Cu);  // 003120B3 mov edx, [ecx+0x9C]
    W32(c.eax + 0x9Cu, c.edx);  // 003120B9 mov [eax+0x9C], edx
    c.edx = R32(c.ecx + 0xA0u);  // 003120BF mov edx, [ecx+0xA0]
    W32(c.eax + 0xA0u, c.edx);  // 003120C5 mov [eax+0xA0], edx
    c.edx = R32(c.ecx + 0xDCu);  // 003120CB mov edx, [ecx+0xDC]
    c.esi = c.ecx;  // 003120D1 mov esi, ecx
    W32(c.eax + 0xDCu, c.edx);  // 003120D3 mov [eax+0xDC], edx
    c.edx = c.eax + 0xA4u;  // 003120D9 lea edx, [eax+0xA4]
    c.esi = c.esi - c.eax;  // 003120DF sub esi, eax
    c.edi = 0xEu;  // 003120E1 mov edi, 0x0E
loc_003120E6:
    c.ebx = R32(c.esi + c.edx * 1);  // 003120E6 mov ebx, [esi+edx*1]
    W32(c.edx, c.ebx);  // 003120E9 mov [edx], ebx
    c.edx = c.edx + 0x4u;  // 003120EB add edx, 0x04
    c.edi = c.edi - 1u;  // 003120EE dec edi
    if (c.edi != 0) goto loc_003120E6;  // 003120EF jnz 0x003120E6
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0xE0u)));  // 003120F1 mov dl, byte ptr [ecx+0xE0]
    W8(c.eax + 0xE0u, uint8_t((c.edx & 0xFF)));  // 003120F7 mov byte ptr [eax+0xE0], dl
    c.edx = R32(c.ecx + 0xE4u);  // 003120FD mov edx, [ecx+0xE4]
    W32(c.eax + 0xE4u, c.edx);  // 00312103 mov [eax+0xE4], edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x39Cu)));  // 00312109 mov dl, byte ptr [ecx+0x39C]
    c.edi = Pop(c);  // 0031210F pop edi
    W8(c.eax + 0x39Cu, uint8_t((c.edx & 0xFF)));  // 00312110 mov byte ptr [eax+0x39C], dl
    SetLow8(c.ecx, uint32_t(R8(c.ecx + 0x39Fu)));  // 00312116 mov cl, byte ptr [ecx+0x39F]
    c.esi = Pop(c);  // 0031211C pop esi
    W8(c.eax + 0x39Fu, uint8_t((c.ecx & 0xFF)));  // 0031211D mov byte ptr [eax+0x39F], cl
    c.ebx = Pop(c);  // 00312123 pop ebx
    return Ret(c);  // 00312124 ret
}

// FE_UpdateBonusMenuUnlocked (0031DB10): whether each bonus menu item is unlocked: by the cheat, the progress (0x8DCE44) or the mission stats
void FE_UpdateBonusMenuUnlocked(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.ecx, uint32_t(R8(0x8DCE8Du)));  // 0031DB10 mov cl, byte ptr [0x008DCE8D]
    c.esp = c.esp - 0x90u;  // 0031DB16 sub esp, 0x90
    Push(c, c.ebx);  // 0031DB1C push ebx
    c.ebx = 0u;  // 0031DB1D xor ebx, ebx
    SetLow8(c.eax, ((c.ecx & 0xFF) == (c.ebx & 0xFF)) ? 1u : 0u);  // 0031DB21 setz al
    W8(c.edi + 0x60u, uint8_t((c.eax & 0xFF)));  // 0031DB24 mov byte ptr [edi+0x60], al
    c.ecx = R32(0x8DCF0Cu);  // 0031DB27 mov ecx, [0x008DCF0C]
    c.eax = R32(c.edi + 0x78u);  // 0031DB2D mov eax, [edi+0x78]
    Push(c, c.ebp);  // 0031DB30 push ebp
    ua = c.ecx; ub = c.eax;
    Push(c, c.esi);  // 0031DB33 push esi
    c.eax = c.esp + 0x54u;  // 0031DB34 lea eax, [esp+0x54]
    Push(c, c.eax);  // 0031DB38 push eax
    SetLow8(c.edx, (int32_t(ua) < int32_t(ub)) ? 1u : 0u);  // 0031DB39 setl dl
    Push(c, 0x95F924u);  // 0031DB3C push 0x95F924
    W8(c.edi + 0x61u, uint8_t((c.edx & 0xFF)));  // 0031DB41 mov byte ptr [edi+0x61], dl
    CallAt(c, 0x00312E30, 0x0031DB49);  // 0031DB44 call 0x00312E30
    c.eax = c.esp + 0xCu;  // 0031DB49 lea eax, [esp+0x0C]
    CallAt(c, 0x00312D60, 0x0031DB52);  // 0031DB4D call 0x00312D60
    c.ecx = R32(c.esp + 0x4Cu);  // 0031DB52 mov ecx, [esp+0x4C]
    c.edx = R32(c.esp + 0x94u);  // 0031DB56 mov edx, [esp+0x94]
    c.eax = R32(c.esp + 0xCu);  // 0031DB5D mov eax, [esp+0x0C]
    ua = c.ecx; ub = c.edx;
    c.ecx = R32(c.esp + 0x54u);  // 0031DB63 mov ecx, [esp+0x54]
    SetLow8(c.edx, (ua != ub) ? 1u : 0u);  // 0031DB67 setnz dl
    ua = c.eax; ub = c.ecx;
    W8(c.edi + 0x62u, uint8_t((c.edx & 0xFF)));  // 0031DB6C mov byte ptr [edi+0x62], dl
    SetLow8(c.edx, 0x1u);  // 0031DB6F mov dl, 0x01
    if (ua != ub) goto loc_0031DBD2;  // 0031DB71 jnz 0x0031DBD2
    c.ecx = R32(c.esp + 0x10u);  // 0031DB73 mov ecx, [esp+0x10]
    if (c.ecx != R32(c.esp + 0x58u)) goto loc_0031DBD2;  // 0031DB7B jnz 0x0031DBD2
    c.eax = R32(c.esp + 0x14u);  // 0031DB7D mov eax, [esp+0x14]
    if (c.eax != R32(c.esp + 0x5Cu)) goto loc_0031DBD2;  // 0031DB85 jnz 0x0031DBD2
    c.ecx = R32(c.esp + 0x18u);  // 0031DB87 mov ecx, [esp+0x18]
    if (c.ecx != R32(c.esp + 0x60u)) goto loc_0031DBD2;  // 0031DB8F jnz 0x0031DBD2
    c.eax = R32(c.esp + 0x1Cu);  // 0031DB91 mov eax, [esp+0x1C]
    if (c.eax != R32(c.esp + 0x64u)) goto loc_0031DBD2;  // 0031DB99 jnz 0x0031DBD2
    c.ecx = R32(c.esp + 0x20u);  // 0031DB9B mov ecx, [esp+0x20]
    if (c.ecx != R32(c.esp + 0x68u)) goto loc_0031DBD2;  // 0031DBA3 jnz 0x0031DBD2
    c.eax = R32(c.esp + 0x24u);  // 0031DBA5 mov eax, [esp+0x24]
    if (c.eax != R32(c.esp + 0x6Cu)) goto loc_0031DBD2;  // 0031DBAD jnz 0x0031DBD2
    c.ecx = R32(c.esp + 0x28u);  // 0031DBAF mov ecx, [esp+0x28]
    if (c.ecx != R32(c.esp + 0x70u)) goto loc_0031DBD2;  // 0031DBB7 jnz 0x0031DBD2
    c.eax = R32(c.esp + 0x2Cu);  // 0031DBB9 mov eax, [esp+0x2C]
    if (c.eax != R32(c.esp + 0x74u)) goto loc_0031DBD2;  // 0031DBC1 jnz 0x0031DBD2
    c.ecx = R32(c.esp + 0x30u);  // 0031DBC3 mov ecx, [esp+0x30]
    if (c.ecx != R32(c.esp + 0x78u)) goto loc_0031DBD2;  // 0031DBCB jnz 0x0031DBD2
    W8(c.edi + 0x63u, uint8_t((c.ebx & 0xFF)));  // 0031DBCD mov byte ptr [edi+0x63], bl
    goto loc_0031DBD5;  // 0031DBD0 jmp 0x0031DBD5
loc_0031DBD2:
    W8(c.edi + 0x63u, uint8_t((c.edx & 0xFF)));  // 0031DBD2 mov byte ptr [edi+0x63], dl
loc_0031DBD5:
    c.eax = R32(c.esp + 0x34u);  // 0031DBD5 mov eax, [esp+0x34]
    if (c.eax != R32(c.esp + 0x7Cu)) goto loc_0031DC25;  // 0031DBDD jnz 0x0031DC25
    c.ecx = R32(c.esp + 0x38u);  // 0031DBDF mov ecx, [esp+0x38]
    if (c.ecx != R32(c.esp + 0x80u)) goto loc_0031DC25;  // 0031DBEA jnz 0x0031DC25
    c.eax = R32(c.esp + 0x44u);  // 0031DBEC mov eax, [esp+0x44]
    if (c.eax != R32(c.esp + 0x8Cu)) goto loc_0031DC25;  // 0031DBF7 jnz 0x0031DC25
    c.ecx = R32(c.esp + 0x40u);  // 0031DBF9 mov ecx, [esp+0x40]
    if (c.ecx != R32(c.esp + 0x88u)) goto loc_0031DC25;  // 0031DC04 jnz 0x0031DC25
    c.eax = R32(c.esp + 0x3Cu);  // 0031DC06 mov eax, [esp+0x3C]
    if (c.eax != R32(c.esp + 0x84u)) goto loc_0031DC25;  // 0031DC11 jnz 0x0031DC25
    c.ecx = R32(c.esp + 0x48u);  // 0031DC13 mov ecx, [esp+0x48]
    if (c.ecx != R32(c.esp + 0x90u)) goto loc_0031DC25;  // 0031DC1E jnz 0x0031DC25
    W8(c.edi + 0x64u, uint8_t((c.ebx & 0xFF)));  // 0031DC20 mov byte ptr [edi+0x64], bl
    goto loc_0031DC28;  // 0031DC23 jmp 0x0031DC28
loc_0031DC25:
    W8(c.edi + 0x64u, uint8_t((c.edx & 0xFF)));  // 0031DC25 mov byte ptr [edi+0x64], dl
loc_0031DC28:
    W8(c.edi + 0x65u, uint8_t((c.ebx & 0xFF)));  // 0031DC28 mov byte ptr [edi+0x65], bl
    c.ebp = R32(0x8DCE44u);  // 0031DC2B mov ebp, [0x008DCE44]
    c.esi = 0u;  // 0031DC31 xor esi, esi
    c.ecx = 0x95F9B0u;  // 0031DC33 mov ecx, 0x95F9B0
loc_0031DC38:
    c.eax = c.ebp - 0x1u;  // 0031DC38 lea eax, [ebp-0x01]
    if (int32_t(c.esi) > int32_t(c.eax)) goto loc_0031DC65;  // 0031DC3D jnle 0x0031DC65
    SetLow8(c.eax, uint32_t(R8(0x8DCE54u)));  // 0031DC3F mov al, byte ptr [0x008DCE54]
    if ((c.eax & 0xFF) != 0) goto loc_0031DC50;  // 0031DC46 jnz 0x0031DC50
    if (int32_t(c.ebp) > int32_t(c.esi)) goto loc_0031DC50;  // 0031DC4A jnle 0x0031DC50
    c.eax = 0u;  // 0031DC4C xor eax, eax
    goto loc_0031DC53;  // 0031DC4E jmp 0x0031DC53
loc_0031DC50:
    c.eax = R32(c.ecx - 0x48u);  // 0031DC50 mov eax, [ecx-0x48]
loc_0031DC53:
    if (int32_t(c.eax) <= int32_t(R32(c.esi * 4 + 0x8DCED4u))) goto loc_0031DC65;  // 0031DC5A jle 0x0031DC65
    W8(c.edi + 0x65u, uint8_t((c.edx & 0xFF)));  // 0031DC5C mov byte ptr [edi+0x65], dl
    c.ebp = R32(0x8DCE44u);  // 0031DC5F mov ebp, [0x008DCE44]
loc_0031DC65:
    c.eax = c.esi + 0x1u;  // 0031DC65 lea eax, [esi+0x01]
    c.ebx = c.ebp - 0x1u;  // 0031DC68 lea ebx, [ebp-0x01]
    if (int32_t(c.eax) > int32_t(c.ebx)) goto loc_0031DC95;  // 0031DC6D jnle 0x0031DC95
    SetLow8(c.ebx, uint32_t(R8(0x8DCE54u)));  // 0031DC6F mov bl, byte ptr [0x008DCE54]
    if ((c.ebx & 0xFF) != 0) goto loc_0031DC81;  // 0031DC77 jnz 0x0031DC81
    if (int32_t(c.ebp) > int32_t(c.eax)) goto loc_0031DC81;  // 0031DC7B jnle 0x0031DC81
    c.eax = 0u;  // 0031DC7D xor eax, eax
    goto loc_0031DC83;  // 0031DC7F jmp 0x0031DC83
loc_0031DC81:
    c.eax = R32(c.ecx);  // 0031DC81 mov eax, [ecx]
loc_0031DC83:
    if (int32_t(c.eax) <= int32_t(R32(c.esi * 4 + 0x8DCED8u))) goto loc_0031DC95;  // 0031DC8A jle 0x0031DC95
    W8(c.edi + 0x65u, uint8_t((c.edx & 0xFF)));  // 0031DC8C mov byte ptr [edi+0x65], dl
    c.ebp = R32(0x8DCE44u);  // 0031DC8F mov ebp, [0x008DCE44]
loc_0031DC95:
    c.ecx = c.ecx + 0x90u;  // 0031DC95 add ecx, 0x90
    c.esi = c.esi + 0x2u;  // 0031DC9B add esi, 0x02
    if (int32_t(c.ecx) < int32_t(0x95FDA0u)) goto loc_0031DC38;  // 0031DCA4 jl 0x0031DC38
    c.esi = Pop(c);  // 0031DCA6 pop esi
    c.ebp = Pop(c);  // 0031DCA7 pop ebp
    c.ebx = Pop(c);  // 0031DCA8 pop ebx
    c.esp = c.esp + 0x90u;  // 0031DCA9 add esp, 0x90
    return Ret(c);  // 0031DCAF ret
}

// UIText_SetWrappedText_2 (0032B420): sets a text widget's string: wrapped into lines and laid out
void UIText_SetWrappedText_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 0032B420 sub esp, 0x10
    Push(c, c.ebp);  // 0032B423 push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 0032B424 mov ebp, [esp+0x1C]
    Push(c, c.esi);  // 0032B428 push esi
    c.esi = c.ecx;  // 0032B429 mov esi, ecx
    LoadSS(c, 0, R32(c.esi + 0x38u));  // 0032B42B movss xmm0, dword ptr [esi+0x38]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0032B430 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.esi + 0x3Cu));  // 0032B436 movss xmm0, dword ptr [esi+0x3C]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0032B43B movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0032B441 movss xmm0, dword ptr [esp+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB34u)));  // 0032B44E lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esi + 0x74u, c.ebp);  // 0032B452 mov [esi+0x74], ebp
    if (EvenParity(ua & ub)) {  // 0032B455 jnp 0x0032B463
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0032B457 movss [esp+0x08], xmm0
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0032B45D movss [esp+0x08], xmm0
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0032B463 mov eax, [esp+0x1C]
    Push(c, c.ebx);  // 0032B467 push ebx
    c.ebx = 0u;  // 0032B468 xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.edi);  // 0032B46C push edi
    if (ua != ub) {  // 0032B46D jz 0x0032B47C
        c.ecx = uint32_t(R16(c.eax + 0x2u));  // 0032B46F movzx ecx, word ptr [eax+0x02]
        W32(c.esp + 0x2Cu, c.ecx);  // 0032B473 mov [esp+0x2C], ecx
        c.eax = c.eax + 0x6u;  // 0032B477 add eax, 0x06
        goto loc_0032B482;  // 0032B47A jmp 0x0032B482
    }
    W32(c.esp + 0x2Cu, c.ebx);  // 0032B47C mov [esp+0x2C], ebx
    c.eax = 0u;  // 0032B480 xor eax, eax
loc_0032B482:
    Push(c, c.ebx);  // 0032B482 push ebx
    Push(c, c.ebp);  // 0032B483 push ebp
    Push(c, c.eax);  // 0032B484 push eax
    Push(c, c.esi);  // 0032B485 push esi
    CallAt(c, 0x0032B0D0, 0x0032B48B);  // 0032B486 call 0x0032B0D0
    W32(c.esi + 0x78u, c.eax);  // 0032B48B mov [esi+0x78], eax
    c.eax = R32(c.esi + 0x80u);  // 0032B48E mov eax, [esi+0x80]
    if (c.eax != c.ebx) {  // 0032B496 jz 0x0032B49F
        Push(c, 0x3u);  // 0032B498 push 0x03
        CallAt(c, 0x00012480, 0x0032B49F);  // 0032B49A call 0x00012480
    }
    c.edi = R32(c.esi + 0x78u);  // 0032B49F mov edi, [esi+0x78]
    c.edx = c.edi;  // 0032B4A2 mov edx, edi
    c.edx = c.edx << 5u;  // 0032B4A4 shl edx, 0x05
    c.edx = c.edx + 0x4u;  // 0032B4A7 add edx, 0x04
    Push(c, c.edx);  // 0032B4AA push edx
    CallAt(c, 0x00042C30, 0x0032B4B0);  // 0032B4AB call 0x00042C30
    c.esp = c.esp + 0x4u;  // 0032B4B0 add esp, 0x04
    if (c.eax == c.ebx) goto loc_0032B54F;  // 0032B4B5 jz 0x0032B54F
    c.ebx = c.eax + 0x4u;  // 0032B4BB lea ebx, [eax+0x04]
    W32(c.eax, c.edi);  // 0032B4BE mov [eax], edi
    c.eax = c.edi - 0x1u;  // 0032B4C0 lea eax, [edi-0x01]
    ua = c.eax;
    W32(c.esp + 0x2Cu, c.ebx);  // 0032B4C5 mov [esp+0x2C], ebx
    if (int32_t(ua) < 0) goto loc_0032B54F;  // 0032B4C9 jl 0x0032B54F
    c.xmm[0] = X86Xmm{};  // 0032B4CF xorps xmm0, xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0032B4D2 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0032B4D8 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0032B4DE movss [esp+0x1C], xmm0
    c.edi = c.ebx + 0x14u;  // 0032B4E4 lea edi, [ebx+0x14]
    c.ebp = c.eax + 0x1u;  // 0032B4E7 lea ebp, [eax+0x01]
    c.ebx = c.ebx;  // 0032B4EA lea ebx, [ebx]
loc_0032B4F0:
    LoadSS(c, 0, R32(0x922EB8u));  // 0032B4F0 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x0u);  // 0032B4F8 push 0x00
    c.ecx = c.edi;  // 0032B4FA mov ecx, edi
    W32(c.edi - 0x10u, c.xmm[0].u[0]);  // 0032B4FC movss [edi-0x10], xmm0
    W32(c.edi - 0xCu, c.xmm[0].u[0]);  // 0032B501 movss [edi-0x0C], xmm0
    W32(c.edi - 0x8u, c.xmm[0].u[0]);  // 0032B506 movss [edi-0x08], xmm0
    CallAt(c, 0x0011D5D0, 0x0032B510);  // 0032B50B call 0x0011D5D0
    Push(c, 0x82DFEBu);  // 0032B510 push 0x82DFEB
    c.ecx = c.edi;  // 0032B515 mov ecx, edi
    CallAt(c, 0x0011DD20, 0x0032B51C);  // 0032B517 call 0x0011DD20
    c.eax = R32(c.esp + 0x14u);  // 0032B51C mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x18u);  // 0032B520 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 0032B524 mov edx, [esp+0x1C]
    W32(c.edi - 0x10u, c.eax);  // 0032B528 mov [edi-0x10], eax
    W32(c.edi - 0xCu, c.ecx);  // 0032B52B mov [edi-0x0C], ecx
    W32(c.edi - 0x8u, c.edx);  // 0032B52E mov [edi-0x08], edx
    W32(c.ebx, 0x8u);  // 0032B531 mov dword ptr [ebx], 0x08
    W32(c.edi + 0x4u, 0x0u);  // 0032B537 mov dword ptr [edi+0x04], 0x00
    c.ebx = c.ebx + 0x20u;  // 0032B53E add ebx, 0x20
    c.edi = c.edi + 0x20u;  // 0032B541 add edi, 0x20
    c.ebp = c.ebp - 1u;  // 0032B544 dec ebp
    if (c.ebp != 0) goto loc_0032B4F0;  // 0032B545 jnz 0x0032B4F0
    c.ebx = R32(c.esp + 0x2Cu);  // 0032B547 mov ebx, [esp+0x2C]
    c.ebp = R32(c.esp + 0x28u);  // 0032B54B mov ebp, [esp+0x28]
loc_0032B54F:
    c.eax = R32(c.esi + 0x78u);  // 0032B54F mov eax, [esi+0x78]
    W32(c.esi + 0x7Cu, c.eax);  // 0032B552 mov [esi+0x7C], eax
    c.eax = R32(c.esp + 0x24u);  // 0032B555 mov eax, [esp+0x24]
    ua = c.eax;
    c.edi = Pop(c);  // 0032B55B pop edi
    W32(c.esi + 0x80u, c.ebx);  // 0032B55C mov [esi+0x80], ebx
    c.ebx = Pop(c);  // 0032B562 pop ebx
    if (ua != 0) {  // 0032B563 jz 0x0032B572
        c.ecx = uint32_t(R16(c.eax + 0x2u));  // 0032B565 movzx ecx, word ptr [eax+0x02]
        W32(c.esp + 0x20u, c.ecx);  // 0032B569 mov [esp+0x20], ecx
        c.eax = c.eax + 0x6u;  // 0032B56D add eax, 0x06
        goto loc_0032B57C;  // 0032B570 jmp 0x0032B57C
    }
    W32(c.esp + 0x20u, 0x0u);  // 0032B572 mov dword ptr [esp+0x20], 0x00
    c.eax = 0u;  // 0032B57A xor eax, eax
loc_0032B57C:
    Push(c, 0x1u);  // 0032B57C push 0x01
    Push(c, c.ebp);  // 0032B57E push ebp
    Push(c, c.eax);  // 0032B57F push eax
    Push(c, c.esi);  // 0032B580 push esi
    CallAt(c, 0x0032B0D0, 0x0032B586);  // 0032B581 call 0x0032B0D0
    c.eax = R32(c.esi + 0x80u);  // 0032B586 mov eax, [esi+0x80]
    c.eax = c.eax + 0x14u;  // 0032B58C add eax, 0x14
    c.eax = R32(c.eax);  // 0032B58F mov eax, [eax]
    if (c.eax != 0) {  // 0032B593 jz 0x0032B59A
        c.eax = c.eax + 0x6u;  // 0032B595 add eax, 0x06
        goto loc_0032B59C;  // 0032B598 jmp 0x0032B59C
    }
    c.eax = 0u;  // 0032B59A xor eax, eax
loc_0032B59C:
    Push(c, c.eax);  // 0032B59C push eax
    c.ecx = c.esi + 0x1Cu;  // 0032B59D lea ecx, [esi+0x1C]
    CallAt(c, 0x0011DD20, 0x0032B5A5);  // 0032B5A0 call 0x0011DD20
    CallAt(c, 0x003202E0, 0x0032B5AA);  // 0032B5A5 call 0x003202E0
    c.ecx = c.esp + 0x1Cu;  // 0032B5AA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D640, 0x0032B5B3);  // 0032B5AE call 0x0011D640
    c.esi = Pop(c);  // 0032B5B3 pop esi
    c.ebp = Pop(c);  // 0032B5B4 pop ebp
    c.esp = c.esp + 0x10u;  // 0032B5B5 add esp, 0x10
    return Ret(c, 0xC);  // 0032B5B8 ret 0x0C
}

// UIQuad_ApplyMatrix (00332B90): moves a quad's four vertices by a matrix
void UIQuad_ApplyMatrix(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00332B90 push ebp
    c.ebp = c.esp;  // 00332B91 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00332B93 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xD4u;  // 00332B96 sub esp, 0xD4
    Push(c, c.ebx);  // 00332B9C push ebx
    Push(c, c.esi);  // 00332B9D push esi
    c.esi = R32(c.ebp + 0x8u);  // 00332B9E mov esi, [ebp+0x08]
    Push(c, c.edi);  // 00332BA1 push edi
    c.edi = c.esi;  // 00332BA2 mov edi, esi
    c.esi = c.esi + 0x44u;  // 00332BA4 add esi, 0x44
    c.eax = 0u;  // 00332BA7 xor eax, eax
    c.esp = c.esp;  // 00332BA9 lea esp, [esp]
loc_00332BB0:
    SetLow8(c.edx, uint32_t(R8(c.ebp + 0xCu)));  // 00332BB0 mov dl, byte ptr [ebp+0x0C]
    ua = (c.edx & 0xFF);
    c.edx = c.ecx;  // 00332BB5 mov edx, ecx
    c.ebx = R32(c.edx);  // 00332BB7 mov ebx, [edx]
    if (ua != 0) {  // 00332BB9 jz 0x00332CC4
        W32(c.esp + 0xA0u, c.ebx);  // 00332BBF mov [esp+0xA0], ebx
        c.ebx = R32(c.edx + 0x4u);  // 00332BC6 mov ebx, [edx+0x04]
        W32(c.esp + 0xA4u, c.ebx);  // 00332BC9 mov [esp+0xA4], ebx
        c.ebx = R32(c.edx + 0x8u);  // 00332BD0 mov ebx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 00332BD3 mov edx, [edx+0x0C]
        W32(c.esp + 0xACu, c.edx);  // 00332BD6 mov [esp+0xAC], edx
        W32(c.esp + 0xA8u, c.ebx);  // 00332BDD mov [esp+0xA8], ebx
        LoadSS(c, 0, R32(c.esi - 0x4u));  // 00332BE4 movss xmm0, dword ptr [esi-0x04]
        LoadSS(c, 1, R32(c.esi));  // 00332BE9 movss xmm1, dword ptr [esi]
        c.edx = c.ecx + 0x10u;  // 00332BED lea edx, [ecx+0x10]
        c.ebx = R32(c.edx);  // 00332BF0 mov ebx, [edx]
        W32(c.esp + 0x60u, c.ebx);  // 00332BF2 mov [esp+0x60], ebx
        c.ebx = R32(c.edx + 0x4u);  // 00332BF6 mov ebx, [edx+0x04]
        W32(c.esp + 0x64u, c.ebx);  // 00332BF9 mov [esp+0x64], ebx
        c.ebx = R32(c.edx + 0x8u);  // 00332BFD mov ebx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 00332C00 mov edx, [edx+0x0C]
        W32(c.esp + 0x6Cu, c.edx);  // 00332C03 mov [esp+0x6C], edx
        { uint32_t ea = (uint32_t)(c.esp + 0xA0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00332C07 movaps xmm3, [esp+0xA0]
        W32(c.esp + 0x68u, c.ebx);  // 00332C0F mov [esp+0x68], ebx
        { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 00332C13 movaps xmm4, [esp+0x60]
        c.edx = c.ecx + 0x20u;  // 00332C18 lea edx, [ecx+0x20]
        c.ebx = R32(c.edx);  // 00332C1B mov ebx, [edx]
        W32(c.esp + 0x90u, c.ebx);  // 00332C1D mov [esp+0x90], ebx
        c.ebx = R32(c.edx + 0x4u);  // 00332C24 mov ebx, [edx+0x04]
        W32(c.esp + 0x94u, c.ebx);  // 00332C27 mov [esp+0x94], ebx
        c.ebx = R32(c.edx + 0x8u);  // 00332C2E mov ebx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 00332C31 mov edx, [edx+0x0C]
        W32(c.esp + 0x9Cu, c.edx);  // 00332C34 mov [esp+0x9C], edx
        W32(c.esp + 0x98u, c.ebx);  // 00332C3B mov [esp+0x98], ebx
        c.edx = c.ecx + 0x30u;  // 00332C42 lea edx, [ecx+0x30]
        c.ebx = R32(c.edx);  // 00332C45 mov ebx, [edx]
        W32(c.esp + 0x10u, c.ebx);  // 00332C47 mov [esp+0x10], ebx
        c.ebx = R32(c.edx + 0x4u);  // 00332C4B mov ebx, [edx+0x04]
        W32(c.esp + 0x84u, c.xmm[1].u[0]);  // 00332C4E movss [esp+0x84], xmm1
        W32(c.esp + 0x14u, c.ebx);  // 00332C57 mov [esp+0x14], ebx
        c.ebx = R32(c.edx + 0x8u);  // 00332C5B mov ebx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 00332C5E mov edx, [edx+0x0C]
        W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 00332C61 movss [esp+0x8C], xmm0
        W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 00332C6A movss [esp+0x80], xmm0
        W32(c.esp + 0x88u, c.xmm[2].u[0]);  // 00332C73 movss [esp+0x88], xmm2
        { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00332C7C movaps xmm0, [esp+0x80]
        c.xmm[1] = c.xmm[0];  // 00332C84 movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00332C87 shufps xmm1, xmm0, 0x00
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00332C8B mulps xmm3, xmm1
        W32(c.esp + 0x18u, c.ebx);  // 00332C8E mov [esp+0x18], ebx
        W32(c.esp + 0x1Cu, c.edx);  // 00332C92 mov [esp+0x1C], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00332C96 movaps xmm1, [esp+0x10]
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00332C9B addps xmm1, xmm3
        c.xmm[3] = c.xmm[0];  // 00332C9E movaps xmm3, xmm0
        { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 00332CA1 shufps xmm3, xmm0, 0x55
        { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 00332CA5 mulps xmm4, xmm3
        c.xmm[3] = c.xmm[0];  // 00332CA8 movaps xmm3, xmm0
        { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00332CAB addps xmm1, xmm4
        { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 00332CAE shufps xmm3, xmm0, 0xAA
        { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00332CB2 movaps xmm0, [esp+0x90]
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00332CBA movaps [esp+0x10], xmm1
        goto loc_00332D97;  // 00332CBF jmp 0x00332D97
    }
    W32(c.esp + 0x40u, c.ebx);  // 00332CC4 mov [esp+0x40], ebx
    c.ebx = R32(c.edx + 0x4u);  // 00332CC8 mov ebx, [edx+0x04]
    W32(c.esp + 0x44u, c.ebx);  // 00332CCB mov [esp+0x44], ebx
    c.ebx = R32(c.edx + 0x8u);  // 00332CCF mov ebx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00332CD2 mov edx, [edx+0x0C]
    W32(c.esp + 0x4Cu, c.edx);  // 00332CD5 mov [esp+0x4C], edx
    W32(c.esp + 0x48u, c.ebx);  // 00332CD9 mov [esp+0x48], ebx
    LoadSS(c, 0, R32(c.edi));  // 00332CDD movss xmm0, dword ptr [edi]
    LoadSS(c, 1, R32(c.edi + 0x4u));  // 00332CE1 movss xmm1, dword ptr [edi+0x04]
    c.edx = c.ecx + 0x10u;  // 00332CE6 lea edx, [ecx+0x10]
    c.ebx = R32(c.edx);  // 00332CE9 mov ebx, [edx]
    W32(c.esp + 0x50u, c.ebx);  // 00332CEB mov [esp+0x50], ebx
    c.ebx = R32(c.edx + 0x4u);  // 00332CEF mov ebx, [edx+0x04]
    W32(c.esp + 0x54u, c.ebx);  // 00332CF2 mov [esp+0x54], ebx
    c.ebx = R32(c.edx + 0x8u);  // 00332CF6 mov ebx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00332CF9 mov edx, [edx+0x0C]
    W32(c.esp + 0x5Cu, c.edx);  // 00332CFC mov [esp+0x5C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00332D00 movaps xmm3, [esp+0x40]
    W32(c.esp + 0x58u, c.ebx);  // 00332D05 mov [esp+0x58], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 00332D09 movaps xmm4, [esp+0x50]
    c.edx = c.ecx + 0x20u;  // 00332D0E lea edx, [ecx+0x20]
    c.ebx = R32(c.edx);  // 00332D11 mov ebx, [edx]
    W32(c.esp + 0x70u, c.ebx);  // 00332D13 mov [esp+0x70], ebx
    c.ebx = R32(c.edx + 0x4u);  // 00332D17 mov ebx, [edx+0x04]
    W32(c.esp + 0x74u, c.ebx);  // 00332D1A mov [esp+0x74], ebx
    c.ebx = R32(c.edx + 0x8u);  // 00332D1E mov ebx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00332D21 mov edx, [edx+0x0C]
    W32(c.esp + 0x7Cu, c.edx);  // 00332D24 mov [esp+0x7C], edx
    W32(c.esp + 0x78u, c.ebx);  // 00332D28 mov [esp+0x78], ebx
    c.edx = c.ecx + 0x30u;  // 00332D2C lea edx, [ecx+0x30]
    c.ebx = R32(c.edx);  // 00332D2F mov ebx, [edx]
    W32(c.esp + 0x20u, c.ebx);  // 00332D31 mov [esp+0x20], ebx
    c.ebx = R32(c.edx + 0x4u);  // 00332D35 mov ebx, [edx+0x04]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 00332D38 movss [esp+0x34], xmm1
    W32(c.esp + 0x24u, c.ebx);  // 00332D3E mov [esp+0x24], ebx
    c.ebx = R32(c.edx + 0x8u);  // 00332D42 mov ebx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00332D45 mov edx, [edx+0x0C]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00332D48 movss [esp+0x3C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00332D4E movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 00332D54 movss [esp+0x38], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00332D5A movaps xmm0, [esp+0x30]
    c.xmm[1] = c.xmm[0];  // 00332D5F movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00332D62 shufps xmm1, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00332D66 mulps xmm3, xmm1
    W32(c.esp + 0x28u, c.ebx);  // 00332D69 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.edx);  // 00332D6D mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00332D71 movaps xmm1, [esp+0x20]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00332D76 addps xmm1, xmm3
    c.xmm[3] = c.xmm[0];  // 00332D79 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 00332D7C shufps xmm3, xmm0, 0x55
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 00332D80 mulps xmm4, xmm3
    c.xmm[3] = c.xmm[0];  // 00332D83 movaps xmm3, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00332D86 addps xmm1, xmm4
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 00332D89 shufps xmm3, xmm0, 0xAA
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00332D8D movaps xmm0, [esp+0x70]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00332D92 movaps [esp+0x20], xmm1
loc_00332D97:
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00332D97 mulps xmm0, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00332D9A addps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00332D9D movaps [esp+0xB0], xmm1
    LoadSS(c, 0, R32(c.esp + 0xB0u));  // 00332DA5 movss xmm0, dword ptr [esp+0xB0]
    W32(c.esp + c.eax * 1 + 0xD0u, c.xmm[0].u[0]);  // 00332DAE movss [esp+eax*1+0xD0], xmm0
    LoadSS(c, 0, R32(c.esp + 0xB4u));  // 00332DB7 movss xmm0, dword ptr [esp+0xB4]
    W32(c.esp + c.eax * 1 + 0xC0u, c.xmm[0].u[0]);  // 00332DC0 movss [esp+eax*1+0xC0], xmm0
    c.eax = c.eax + 0x4u;  // 00332DC9 add eax, 0x04
    c.esi = c.esi + 0x14u;  // 00332DCC add esi, 0x14
    c.edi = c.edi + 0xCu;  // 00332DCF add edi, 0x0C
    if (int32_t(c.eax) < int32_t(0x10u)) goto loc_00332BB0;  // 00332DD5 jl 0x00332BB0
    c.edi = R32(c.ebp + 0x8u);  // 00332DDB mov edi, [ebp+0x08]
    c.esi = 0u;  // 00332DDE xor esi, esi
    c.edi = c.edi + 0x40u;  // 00332DE0 add edi, 0x40
    goto loc_00332DF0;  // 00332DE3 jmp 0x00332DF0
loc_00332DF0:
    c.eax = R32(c.esp + c.esi * 4 + 0xC0u);  // 00332DF0 mov eax, [esp+esi*4+0xC0]
    c.ecx = R32(c.esp + c.esi * 4 + 0xD0u);  // 00332DF7 mov ecx, [esp+esi*4+0xD0]
    Push(c, c.eax);  // 00332DFE push eax
    Push(c, c.ecx);  // 00332DFF push ecx
    Push(c, c.esi);  // 00332E00 push esi
    Push(c, c.edi);  // 00332E01 push edi
    CallAt(c, 0x0005DF30, 0x00332E07);  // 00332E02 call 0x0005DF30
    c.esp = c.esp + 0x10u;  // 00332E07 add esp, 0x10
    c.esi = c.esi + 1u;  // 00332E0A inc esi
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_00332DF0;  // 00332E0E jl 0x00332DF0
    c.edi = Pop(c);  // 00332E10 pop edi
    c.esi = Pop(c);  // 00332E11 pop esi
    c.ebx = Pop(c);  // 00332E12 pop ebx
    c.esp = c.ebp;  // 00332E13 mov esp, ebp
    c.ebp = Pop(c);  // 00332E15 pop ebp
    return Ret(c, 0x8);  // 00332E16 ret 0x08
}
}  // namespace decomp

DECOMP_FUNC(00310820) { decomp::UIQuad_SetWipe(ctx); }
DECOMP_FUNC(00311F90) { decomp::ProfileSettings_Copy(ctx); }
DECOMP_FUNC(0031DB10) { decomp::FE_UpdateBonusMenuUnlocked(ctx); }
DECOMP_FUNC(0032B420) { decomp::UIText_SetWrappedText_2(ctx); }
DECOMP_FUNC(00332B90) { decomp::UIQuad_ApplyMatrix(ctx); }

// ---- a3 round 5 ----
// Agent 3, round 5: game functions of 0x1E0000 and above: bonus vehicle and weapon labels and the liberator menu.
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

// FE_SetupLiberatorMenu (00323160): sets up the liberator menu's meter and cross icons
void FE_SetupLiberatorMenu(X86Context& c) {
    Push(c, c.ebx);  // 00323160 push ebx
    Push(c, c.esi);  // 00323161 push esi
    Push(c, c.edi);  // 00323162 push edi
    c.esi = c.ecx;  // 00323163 mov esi, ecx
    Push(c, 0x82DAA4u);  // 00323165 push 0x82DAA4
    W32(c.esi + 0x8u, c.eax);  // 0032316A mov [esi+0x08], eax
    CallAt(c, 0x00321650, 0x00323172);  // 0032316D call 0x00321650
    W32(c.esi + 0xCu, c.eax);  // 00323172 mov [esi+0x0C], eax
    c.eax = R32(c.esi + 0x8u);  // 00323175 mov eax, [esi+0x08]
    Push(c, 0x82DA98u);  // 00323178 push 0x82DA98
    CallAt(c, 0x00321650, 0x00323182);  // 0032317D call 0x00321650
    W32(c.esi + 0x14u, c.eax);  // 00323182 mov [esi+0x14], eax
    c.eax = R32(c.esi + 0x8u);  // 00323185 mov eax, [esi+0x08]
    Push(c, 0x82DA8Cu);  // 00323188 push 0x82DA8C
    CallAt(c, 0x00321650, 0x00323192);  // 0032318D call 0x00321650
    W32(c.esi + 0x1Cu, c.eax);  // 00323192 mov [esi+0x1C], eax
    c.eax = R32(c.esi + 0x8u);  // 00323195 mov eax, [esi+0x08]
    Push(c, 0x82DA80u);  // 00323198 push 0x82DA80
    CallAt(c, 0x00321650, 0x003231A2);  // 0032319D call 0x00321650
    W32(c.esi + 0x24u, c.eax);  // 003231A2 mov [esi+0x24], eax
    c.eax = R32(c.esi + 0x8u);  // 003231A5 mov eax, [esi+0x08]
    Push(c, 0x82DA74u);  // 003231A8 push 0x82DA74
    CallAt(c, 0x00321650, 0x003231B2);  // 003231AD call 0x00321650
    W32(c.esi + 0x2Cu, c.eax);  // 003231B2 mov [esi+0x2C], eax
    c.eax = R32(c.esi + 0x8u);  // 003231B5 mov eax, [esi+0x08]
    Push(c, 0x82DA68u);  // 003231B8 push 0x82DA68
    CallAt(c, 0x00321650, 0x003231C2);  // 003231BD call 0x00321650
    W32(c.esi + 0x34u, c.eax);  // 003231C2 mov [esi+0x34], eax
    c.eax = R32(c.esi + 0x8u);  // 003231C5 mov eax, [esi+0x08]
    Push(c, 0x82DA5Cu);  // 003231C8 push 0x82DA5C
    CallAt(c, 0x00321650, 0x003231D2);  // 003231CD call 0x00321650
    W32(c.esi + 0x3Cu, c.eax);  // 003231D2 mov [esi+0x3C], eax
    c.eax = R32(c.esi + 0x8u);  // 003231D5 mov eax, [esi+0x08]
    Push(c, 0x82DA50u);  // 003231D8 push 0x82DA50
    CallAt(c, 0x00321650, 0x003231E2);  // 003231DD call 0x00321650
    W32(c.esi + 0x44u, c.eax);  // 003231E2 mov [esi+0x44], eax
    c.eax = R32(c.esi + 0x8u);  // 003231E5 mov eax, [esi+0x08]
    Push(c, 0x82DA44u);  // 003231E8 push 0x82DA44
    CallAt(c, 0x00321650, 0x003231F2);  // 003231ED call 0x00321650
    W32(c.esi + 0x4Cu, c.eax);  // 003231F2 mov [esi+0x4C], eax
    c.eax = R32(c.esi + 0x8u);  // 003231F5 mov eax, [esi+0x08]
    Push(c, 0x82DA38u);  // 003231F8 push 0x82DA38
    CallAt(c, 0x00321650, 0x00323202);  // 003231FD call 0x00321650
    W32(c.esi + 0x54u, c.eax);  // 00323202 mov [esi+0x54], eax
    c.eax = R32(c.esi + 0x8u);  // 00323205 mov eax, [esi+0x08]
    Push(c, 0x82DA2Cu);  // 00323208 push 0x82DA2C
    CallAt(c, 0x00321650, 0x00323212);  // 0032320D call 0x00321650
    W32(c.esi + 0x5Cu, c.eax);  // 00323212 mov [esi+0x5C], eax
    c.eax = R32(c.esi + 0x8u);  // 00323215 mov eax, [esi+0x08]
    Push(c, 0x82DA20u);  // 00323218 push 0x82DA20
    CallAt(c, 0x00321650, 0x00323222);  // 0032321D call 0x00321650
    W32(c.esi + 0x64u, c.eax);  // 00323222 mov [esi+0x64], eax
    c.eax = R32(c.esi + 0x8u);  // 00323225 mov eax, [esi+0x08]
    Push(c, 0x82DA14u);  // 00323228 push 0x82DA14
    CallAt(c, 0x00321650, 0x00323232);  // 0032322D call 0x00321650
    W32(c.esi + 0x10u, c.eax);  // 00323232 mov [esi+0x10], eax
    c.eax = R32(c.esi + 0x8u);  // 00323235 mov eax, [esi+0x08]
    Push(c, 0x82DA08u);  // 00323238 push 0x82DA08
    CallAt(c, 0x00321650, 0x00323242);  // 0032323D call 0x00321650
    W32(c.esi + 0x18u, c.eax);  // 00323242 mov [esi+0x18], eax
    c.eax = R32(c.esi + 0x8u);  // 00323245 mov eax, [esi+0x08]
    Push(c, 0x82D9FCu);  // 00323248 push 0x82D9FC
    CallAt(c, 0x00321650, 0x00323252);  // 0032324D call 0x00321650
    W32(c.esi + 0x20u, c.eax);  // 00323252 mov [esi+0x20], eax
    c.eax = R32(c.esi + 0x8u);  // 00323255 mov eax, [esi+0x08]
    Push(c, 0x82D9F0u);  // 00323258 push 0x82D9F0
    CallAt(c, 0x00321650, 0x00323262);  // 0032325D call 0x00321650
    W32(c.esi + 0x28u, c.eax);  // 00323262 mov [esi+0x28], eax
    c.eax = R32(c.esi + 0x8u);  // 00323265 mov eax, [esi+0x08]
    Push(c, 0x82D9E4u);  // 00323268 push 0x82D9E4
    CallAt(c, 0x00321650, 0x00323272);  // 0032326D call 0x00321650
    W32(c.esi + 0x30u, c.eax);  // 00323272 mov [esi+0x30], eax
    c.eax = R32(c.esi + 0x8u);  // 00323275 mov eax, [esi+0x08]
    Push(c, 0x82D9D8u);  // 00323278 push 0x82D9D8
    CallAt(c, 0x00321650, 0x00323282);  // 0032327D call 0x00321650
    W32(c.esi + 0x38u, c.eax);  // 00323282 mov [esi+0x38], eax
    c.eax = R32(c.esi + 0x8u);  // 00323285 mov eax, [esi+0x08]
    Push(c, 0x82D9CCu);  // 00323288 push 0x82D9CC
    CallAt(c, 0x00321650, 0x00323292);  // 0032328D call 0x00321650
    W32(c.esi + 0x40u, c.eax);  // 00323292 mov [esi+0x40], eax
    Push(c, 0x82D9C0u);  // 00323295 push 0x82D9C0
    c.eax = R32(c.esi + 0x8u);  // 0032329A mov eax, [esi+0x08]
    CallAt(c, 0x00321650, 0x003232A2);  // 0032329D call 0x00321650
    W32(c.esi + 0x48u, c.eax);  // 003232A2 mov [esi+0x48], eax
    c.eax = R32(c.esi + 0x8u);  // 003232A5 mov eax, [esi+0x08]
    Push(c, 0x82D9B4u);  // 003232A8 push 0x82D9B4
    CallAt(c, 0x00321650, 0x003232B2);  // 003232AD call 0x00321650
    W32(c.esi + 0x50u, c.eax);  // 003232B2 mov [esi+0x50], eax
    c.eax = R32(c.esi + 0x8u);  // 003232B5 mov eax, [esi+0x08]
    Push(c, 0x82D9A8u);  // 003232B8 push 0x82D9A8
    CallAt(c, 0x00321650, 0x003232C2);  // 003232BD call 0x00321650
    W32(c.esi + 0x58u, c.eax);  // 003232C2 mov [esi+0x58], eax
    c.eax = R32(c.esi + 0x8u);  // 003232C5 mov eax, [esi+0x08]
    Push(c, 0x82D99Cu);  // 003232C8 push 0x82D99C
    CallAt(c, 0x00321650, 0x003232D2);  // 003232CD call 0x00321650
    W32(c.esi + 0x60u, c.eax);  // 003232D2 mov [esi+0x60], eax
    c.eax = R32(c.esi + 0x8u);  // 003232D5 mov eax, [esi+0x08]
    Push(c, 0x82D990u);  // 003232D8 push 0x82D990
    CallAt(c, 0x00321650, 0x003232E2);  // 003232DD call 0x00321650
    W32(c.esi + 0x68u, c.eax);  // 003232E2 mov [esi+0x68], eax
    c.eax = R32(c.esi + 0x8u);  // 003232E5 mov eax, [esi+0x08]
    Push(c, 0x82D984u);  // 003232E8 push 0x82D984
    c.edi = c.esi + 0x6Cu;  // 003232ED lea edi, [esi+0x6C]
    CallAt(c, 0x00321650, 0x003232F5);  // 003232F0 call 0x00321650
    W32(c.edi, c.eax);  // 003232F5 mov [edi], eax
    c.eax = R32(c.esi + 0x8u);  // 003232F7 mov eax, [esi+0x08]
    Push(c, 0x82D97Cu);  // 003232FA push 0x82D97C
    CallAt(c, 0x00321650, 0x00323304);  // 003232FF call 0x00321650
    W32(c.esi + 0x70u, c.eax);  // 00323304 mov [esi+0x70], eax
    c.eax = R32(c.esi + 0x8u);  // 00323307 mov eax, [esi+0x08]
    Push(c, 0x82D970u);  // 0032330A push 0x82D970
    CallAt(c, 0x00321650, 0x00323314);  // 0032330F call 0x00321650
    W32(c.esi + 0x74u, c.eax);  // 00323314 mov [esi+0x74], eax
    c.eax = R32(c.esi + 0x8u);  // 00323317 mov eax, [esi+0x08]
    Push(c, 0x82D968u);  // 0032331A push 0x82D968
    CallAt(c, 0x00321650, 0x00323324);  // 0032331F call 0x00321650
    W32(c.esi + 0x78u, c.eax);  // 00323324 mov [esi+0x78], eax
    c.eax = R32(c.esi + 0x8u);  // 00323327 mov eax, [esi+0x08]
    Push(c, 0x82D960u);  // 0032332A push 0x82D960
    CallAt(c, 0x00321650, 0x00323334);  // 0032332F call 0x00321650
    W32(c.esi + 0x7Cu, c.eax);  // 00323334 mov [esi+0x7C], eax
    c.eax = R32(c.esi + 0x8u);  // 00323337 mov eax, [esi+0x08]
    Push(c, 0x82D958u);  // 0032333A push 0x82D958
    CallAt(c, 0x00321650, 0x00323344);  // 0032333F call 0x00321650
    W32(c.esi + 0x80u, c.eax);  // 00323344 mov [esi+0x80], eax
    c.eax = R32(c.esi + 0x8u);  // 0032334A mov eax, [esi+0x08]
    c.ebx = 0u;  // 0032334D xor ebx, ebx
    if (c.eax == c.ebx) goto loc_0032336F;  // 00323351 jz 0x0032336F
    Push(c, c.ebp);  // 00323353 push ebp
    c.ebp = 0x6u;  // 00323354 mov ebp, 0x06
    c.esp = c.esp;  // 00323359 lea esp, [esp]
loc_00323360:
    c.ecx = R32(c.edi);  // 00323360 mov ecx, [edi]
    c.eax = R32(c.ecx);  // 00323362 mov eax, [ecx]
    Push(c, c.ebx);  // 00323364 push ebx
    CallAt(c, R32(c.eax + 0x34u), 0x00323368);  // 00323365 call [eax+0x34]
    c.edi = c.edi + 0x4u;  // 00323368 add edi, 0x04
    c.ebp = c.ebp - 1u;  // 0032336B dec ebp
    if (c.ebp != 0) goto loc_00323360;  // 0032336C jnz 0x00323360
    c.ebp = Pop(c);  // 0032336E pop ebp
loc_0032336F:
    c.eax = R32(c.esi + 0x8u);  // 0032336F mov eax, [esi+0x08]
    Push(c, 0x82D94Cu);  // 00323372 push 0x82D94C
    CallAt(c, 0x00321650, 0x0032337C);  // 00323377 call 0x00321650
    c.edx = R32(c.eax);  // 0032337C mov edx, [eax]
    Push(c, c.ebx);  // 0032337E push ebx
    c.ecx = c.eax;  // 0032337F mov ecx, eax
    CallAt(c, R32(c.edx + 0x34u), 0x00323384);  // 00323381 call [edx+0x34]
    c.eax = R32(c.esi + 0x8u);  // 00323384 mov eax, [esi+0x08]
    Push(c, 0x82D944u);  // 00323387 push 0x82D944
    CallAt(c, 0x00321650, 0x00323391);  // 0032338C call 0x00321650
    c.edx = R32(c.eax);  // 00323391 mov edx, [eax]
    Push(c, c.ebx);  // 00323393 push ebx
    c.ecx = c.eax;  // 00323394 mov ecx, eax
    CallAt(c, R32(c.edx + 0x34u), 0x00323399);  // 00323396 call [edx+0x34]
    c.eax = R32(c.esi + 0x8u);  // 00323399 mov eax, [esi+0x08]
    Push(c, 0x82D93Cu);  // 0032339C push 0x82D93C
    CallAt(c, 0x00321650, 0x003233A6);  // 003233A1 call 0x00321650
    c.edx = R32(c.eax);  // 003233A6 mov edx, [eax]
    Push(c, c.ebx);  // 003233A8 push ebx
    c.ecx = c.eax;  // 003233A9 mov ecx, eax
    CallAt(c, R32(c.edx + 0x34u), 0x003233AE);  // 003233AB call [edx+0x34]
    c.eax = R32(c.esi + 0x8u);  // 003233AE mov eax, [esi+0x08]
    Push(c, 0x82D934u);  // 003233B1 push 0x82D934
    CallAt(c, 0x00321650, 0x003233BB);  // 003233B6 call 0x00321650
    c.edx = R32(c.eax);  // 003233BB mov edx, [eax]
    Push(c, c.ebx);  // 003233BD push ebx
    c.ecx = c.eax;  // 003233BE mov ecx, eax
    CallAt(c, R32(c.edx + 0x34u), 0x003233C3);  // 003233C0 call [edx+0x34]
    c.eax = R32(c.esi + 0x8u);  // 003233C3 mov eax, [esi+0x08]
    Push(c, 0x82D928u);  // 003233C6 push 0x82D928
    CallAt(c, 0x00321650, 0x003233D0);  // 003233CB call 0x00321650
    c.edx = R32(c.eax);  // 003233D0 mov edx, [eax]
    Push(c, c.ebx);  // 003233D2 push ebx
    c.ecx = c.eax;  // 003233D3 mov ecx, eax
    CallAt(c, R32(c.edx + 0x34u), 0x003233D8);  // 003233D5 call [edx+0x34]
    c.eax = R32(c.esi + 0x8u);  // 003233D8 mov eax, [esi+0x08]
    Push(c, 0x82D920u);  // 003233DB push 0x82D920
    CallAt(c, 0x00321650, 0x003233E5);  // 003233E0 call 0x00321650
    c.edx = R32(c.eax);  // 003233E5 mov edx, [eax]
    Push(c, c.ebx);  // 003233E7 push ebx
    c.ecx = c.eax;  // 003233E8 mov ecx, eax
    CallAt(c, R32(c.edx + 0x34u), 0x003233ED);  // 003233EA call [edx+0x34]
    c.eax = R32(c.esi + 0x8u);  // 003233ED mov eax, [esi+0x08]
    Push(c, 0x82D918u);  // 003233F0 push 0x82D918
    CallAt(c, 0x00321650, 0x003233FA);  // 003233F5 call 0x00321650
    c.edx = R32(c.eax);  // 003233FA mov edx, [eax]
    Push(c, c.ebx);  // 003233FC push ebx
    c.ecx = c.eax;  // 003233FD mov ecx, eax
    CallAt(c, R32(c.edx + 0x34u), 0x00323402);  // 003233FF call [edx+0x34]
    c.eax = R32(c.esi + 0x8u);  // 00323402 mov eax, [esi+0x08]
    Push(c, 0x82D910u);  // 00323405 push 0x82D910
    CallAt(c, 0x00321650, 0x0032340F);  // 0032340A call 0x00321650
    c.edx = R32(c.eax);  // 0032340F mov edx, [eax]
    Push(c, c.ebx);  // 00323411 push ebx
    c.ecx = c.eax;  // 00323412 mov ecx, eax
    CallAt(c, R32(c.edx + 0x34u), 0x00323417);  // 00323414 call [edx+0x34]
    c.eax = R32(c.esi + 0x8u);  // 00323417 mov eax, [esi+0x08]
    Push(c, 0x82D904u);  // 0032341A push 0x82D904
    CallAt(c, 0x00321650, 0x00323424);  // 0032341F call 0x00321650
    c.edx = R32(c.eax);  // 00323424 mov edx, [eax]
    Push(c, c.ebx);  // 00323426 push ebx
    c.ecx = c.eax;  // 00323427 mov ecx, eax
    CallAt(c, R32(c.edx + 0x34u), 0x0032342C);  // 00323429 call [edx+0x34]
    c.eax = R32(c.esi + 0x8u);  // 0032342C mov eax, [esi+0x08]
    Push(c, 0x82DADCu);  // 0032342F push 0x82DADC
    CallAt(c, 0x00321650, 0x00323439);  // 00323434 call 0x00321650
    c.edi = c.eax;  // 00323439 mov edi, eax
    c.eax = R32(c.edi);  // 0032343B mov eax, [edi]
    c.ecx = c.edi;  // 0032343D mov ecx, edi
    CallAt(c, R32(c.eax + 0x9Cu), 0x00323445);  // 0032343F call [eax+0x9C]
    FstpF(c, c.esi + 0x84u);  // 00323445 fstp [esi+0x84]
    c.edx = R32(c.edi);  // 0032344B mov edx, [edi]
    c.ecx = c.edi;  // 0032344D mov ecx, edi
    CallAt(c, R32(c.edx + 0xA0u), 0x00323455);  // 0032344F call [edx+0xA0]
    FstpF(c, c.esi + 0x94u);  // 00323455 fstp [esi+0x94]
    c.eax = R32(c.esi + 0x8u);  // 0032345B mov eax, [esi+0x08]
    Push(c, 0x82DACCu);  // 0032345E push 0x82DACC
    CallAt(c, 0x00321650, 0x00323468);  // 00323463 call 0x00321650
    c.edi = c.eax;  // 00323468 mov edi, eax
    c.eax = R32(c.edi);  // 0032346A mov eax, [edi]
    c.ecx = c.edi;  // 0032346C mov ecx, edi
    CallAt(c, R32(c.eax + 0x9Cu), 0x00323474);  // 0032346E call [eax+0x9C]
    FstpF(c, c.esi + 0x88u);  // 00323474 fstp [esi+0x88]
    c.edx = R32(c.edi);  // 0032347A mov edx, [edi]
    c.ecx = c.edi;  // 0032347C mov ecx, edi
    CallAt(c, R32(c.edx + 0xA0u), 0x00323484);  // 0032347E call [edx+0xA0]
    FstpF(c, c.esi + 0x98u);  // 00323484 fstp [esi+0x98]
    c.eax = R32(c.esi + 0x8u);  // 0032348A mov eax, [esi+0x08]
    Push(c, 0x82DABCu);  // 0032348D push 0x82DABC
    CallAt(c, 0x00321650, 0x00323497);  // 00323492 call 0x00321650
    c.edi = c.eax;  // 00323497 mov edi, eax
    c.eax = R32(c.edi);  // 00323499 mov eax, [edi]
    c.ecx = c.edi;  // 0032349B mov ecx, edi
    CallAt(c, R32(c.eax + 0x9Cu), 0x003234A3);  // 0032349D call [eax+0x9C]
    FstpF(c, c.esi + 0x8Cu);  // 003234A3 fstp [esi+0x8C]
    c.edx = R32(c.edi);  // 003234A9 mov edx, [edi]
    c.ecx = c.edi;  // 003234AB mov ecx, edi
    CallAt(c, R32(c.edx + 0xA0u), 0x003234B3);  // 003234AD call [edx+0xA0]
    FstpF(c, c.esi + 0x9Cu);  // 003234B3 fstp [esi+0x9C]
    c.eax = R32(c.esi + 0x8u);  // 003234B9 mov eax, [esi+0x08]
    Push(c, 0x82DAB0u);  // 003234BC push 0x82DAB0
    CallAt(c, 0x00321650, 0x003234C6);  // 003234C1 call 0x00321650
    c.edi = c.eax;  // 003234C6 mov edi, eax
    c.eax = R32(c.edi);  // 003234C8 mov eax, [edi]
    c.ecx = c.edi;  // 003234CA mov ecx, edi
    CallAt(c, R32(c.eax + 0x9Cu), 0x003234D2);  // 003234CC call [eax+0x9C]
    FstpF(c, c.esi + 0x90u);  // 003234D2 fstp [esi+0x90]
    c.edx = R32(c.edi);  // 003234D8 mov edx, [edi]
    c.ecx = c.edi;  // 003234DA mov ecx, edi
    CallAt(c, R32(c.edx + 0xA0u), 0x003234E2);  // 003234DC call [edx+0xA0]
    FstpF(c, c.esi + 0xA0u);  // 003234E2 fstp [esi+0xA0]
    c.eax = R32(c.esi + 0x8u);  // 003234E8 mov eax, [esi+0x08]
    Push(c, 0x82DAECu);  // 003234EB push 0x82DAEC
    CallAt(c, 0x00321650, 0x003234F5);  // 003234F0 call 0x00321650
    c.edx = R32(c.eax);  // 003234F5 mov edx, [eax]
    Push(c, c.ebx);  // 003234F7 push ebx
    c.ecx = c.eax;  // 003234F8 mov ecx, eax
    CallAt(c, R32(c.edx + 0x34u), 0x003234FD);  // 003234FA call [edx+0x34]
    Push(c, c.ebx);  // 003234FD push ebx
    c.eax = c.esi;  // 003234FE mov eax, esi
    W32(c.esi + 0xE4u, c.ebx);  // 00323500 mov [esi+0xE4], ebx
    W32(c.esi + 0xE8u, c.ebx);  // 00323506 mov [esi+0xE8], ebx
    W8(c.esi + 0xE0u, uint8_t(0x1u));  // 0032350C mov byte ptr [esi+0xE0], 0x01
    CallAt(c, 0x00311090, 0x00323518);  // 00323513 call 0x00311090
    c.xmm[0] = X86Xmm{};  // 00323518 xorps xmm0, xmm0
    W32(c.esi + 0xECu, c.xmm[0].u[0]);  // 0032351B movss [esi+0xEC], xmm0
    c.eax = R32(0x95F8F0u);  // 00323523 mov eax, [0x0095F8F0]
    c.edi = R32(c.eax + 0x20u);  // 00323528 mov edi, [eax+0x20]
    c.esi = R32(c.esi + 0x8u);  // 0032352B mov esi, [esi+0x08]
    c.ebx = c.eax;  // 0032352E mov ebx, eax
    CallAt(c, 0x003175B0, 0x00323535);  // 00323530 call 0x003175B0
    c.ecx = R32(c.ebx + 0x1Cu);  // 00323535 mov ecx, [ebx+0x1C]
    c.eax = R32(c.ecx);  // 00323538 mov eax, [ecx]
    Push(c, c.esi);  // 0032353A push esi
    CallAt(c, R32(c.eax + 0x4u), 0x0032353E);  // 0032353B call [eax+0x04]
    c.edi = Pop(c);  // 0032353E pop edi
    c.esi = Pop(c);  // 0032353F pop esi
    c.ebx = Pop(c);  // 00323540 pop ebx
    return Ret(c);  // 00323541 ret
}
}  // namespace decomp

DECOMP_FUNC(00323160) { decomp::FE_SetupLiberatorMenu(ctx); }

// ---- a3 round 6 ----
// Agent 3, round 6: game functions of 0x1E0000 and above: bonus menu labels.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// The branch search found no cases for these (its made-up pointers fault or call through unknown pointers), so they
// are checked with hand-written cases (tools/decomp/tests/a3_r6.h) that build the objects they read.
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// FE_BonusVehicleCategoryLabel (0031C5D0): picks a bonus vehicle category's label from the mission stats
void FE_BonusVehicleCategoryLabel(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x90u;  // 0031C5D0 sub esp, 0x90
    Push(c, c.edi);  // 0031C5D6 push edi
    c.eax = c.esp + 0x4u;  // 0031C5D7 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0031C5DB push eax
    Push(c, 0x95F924u);  // 0031C5DC push 0x95F924
    CallAt(c, 0x00312E30, 0x0031C5E6);  // 0031C5E1 call 0x00312E30
    c.eax = c.esp + 0x4Cu;  // 0031C5E6 lea eax, [esp+0x4C]
    CallAt(c, 0x00312D60, 0x0031C5EF);  // 0031C5EA call 0x00312D60
    c.edi = 0u;  // 0031C5EF xor edi, edi
loc_0031C5F1:
    c.ecx = R32(c.esi + 0x4u);  // 0031C5F1 mov ecx, [esi+0x04]
    c.ecx = R32(c.edi + c.ecx * 1);  // 0031C5F4 mov ecx, [edi+ecx*1]
    c.edx = R32(c.ecx);  // 0031C5F7 mov edx, [ecx]
    Push(c, 0x0u);  // 0031C5F9 push 0x00
    CallAt(c, R32(c.edx + 0x20u), 0x0031C5FE);  // 0031C5FB call [edx+0x20]
    c.edi = c.edi + 0x4u;  // 0031C5FE add edi, 0x04
    if (int32_t(c.edi) < int32_t(0x18u)) goto loc_0031C5F1;  // 0031C604 jl 0x0031C5F1
    c.edi = R32(c.esp + 0x2Cu);  // 0031C606 mov edi, [esp+0x2C]
    if (c.edi == 0) {  // 0031C60C jnz 0x0031C61A
        c.eax = R32(c.esi + 0x4u);  // 0031C60E mov eax, [esi+0x04]
        c.ecx = R32(c.eax);  // 0031C611 mov ecx, [eax]
        c.edx = R32(c.ecx);  // 0031C613 mov edx, [ecx]
        Push(c, 0x1u);  // 0031C615 push 0x01
        CallAt(c, R32(c.edx + 0x20u), 0x0031C61A);  // 0031C617 call [edx+0x20]
    }
    Push(c, c.ebx);  // 0031C61A push ebx
    c.ebx = R32(c.esp + 0x34u);  // 0031C61B mov ebx, [esp+0x34]
    ua = c.ebx;
    Push(c, c.ebp);  // 0031C621 push ebp
    if (ua == 0) {  // 0031C622 jnz 0x0031C631
        c.eax = R32(c.esi + 0x4u);  // 0031C624 mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x4u);  // 0031C627 mov ecx, [eax+0x04]
        c.edx = R32(c.ecx);  // 0031C62A mov edx, [ecx]
        Push(c, 0x1u);  // 0031C62C push 0x01
        CallAt(c, R32(c.edx + 0x20u), 0x0031C631);  // 0031C62E call [edx+0x20]
    }
    c.ebp = R32(c.esp + 0x44u);  // 0031C631 mov ebp, [esp+0x44]
    if (c.ebp == 0) {  // 0031C637 jnz 0x0031C646
        c.eax = R32(c.esi + 0x4u);  // 0031C639 mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x10u);  // 0031C63C mov ecx, [eax+0x10]
        c.edx = R32(c.ecx);  // 0031C63F mov edx, [ecx]
        Push(c, 0x1u);  // 0031C641 push 0x01
        CallAt(c, R32(c.edx + 0x20u), 0x0031C646);  // 0031C643 call [edx+0x20]
    }
    c.eax = R32(c.esp + 0x40u);  // 0031C646 mov eax, [esp+0x40]
    if (c.eax == 0) {  // 0031C64C jnz 0x0031C65B
        c.eax = R32(c.esi + 0x4u);  // 0031C64E mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0xCu);  // 0031C651 mov ecx, [eax+0x0C]
        c.edx = R32(c.ecx);  // 0031C654 mov edx, [ecx]
        Push(c, 0x1u);  // 0031C656 push 0x01
        CallAt(c, R32(c.edx + 0x20u), 0x0031C65B);  // 0031C658 call [edx+0x20]
    }
    c.eax = R32(c.esp + 0x3Cu);  // 0031C65B mov eax, [esp+0x3C]
    if (c.eax == 0) {  // 0031C661 jnz 0x0031C670
        c.eax = R32(c.esi + 0x4u);  // 0031C663 mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x8u);  // 0031C666 mov ecx, [eax+0x08]
        c.edx = R32(c.ecx);  // 0031C669 mov edx, [ecx]
        Push(c, 0x1u);  // 0031C66B push 0x01
        CallAt(c, R32(c.edx + 0x20u), 0x0031C670);  // 0031C66D call [edx+0x20]
    }
    c.eax = R32(c.esp + 0x48u);  // 0031C670 mov eax, [esp+0x48]
    if (c.eax == 0) {  // 0031C676 jnz 0x0031C685
        c.eax = R32(c.esi + 0x4u);  // 0031C678 mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x14u);  // 0031C67B mov ecx, [eax+0x14]
        c.edx = R32(c.ecx);  // 0031C67E mov edx, [ecx]
        Push(c, 0x1u);  // 0031C680 push 0x01
        CallAt(c, R32(c.edx + 0x20u), 0x0031C685);  // 0031C682 call [edx+0x20]
    }
    c.eax = R32(c.esp + 0x7Cu);  // 0031C685 mov eax, [esp+0x7C]
    if (int32_t(c.edi) <= int32_t(c.eax)) goto loc_0031C695;  // 0031C68B jle 0x0031C695
    if (int32_t(c.eax) <= 0) goto loc_0031C695;  // 0031C68F jle 0x0031C695
    c.eax = c.eax + 1u;  // 0031C691 inc eax
    W32(c.esi + 0x70u, c.eax);  // 0031C692 mov [esi+0x70], eax
loc_0031C695:
    c.eax = R32(c.esp + 0x80u);  // 0031C695 mov eax, [esp+0x80]
    if (int32_t(c.ebx) <= int32_t(c.eax)) goto loc_0031C6A8;  // 0031C69E jle 0x0031C6A8
    if (int32_t(c.eax) <= 0) goto loc_0031C6A8;  // 0031C6A2 jle 0x0031C6A8
    c.eax = c.eax + 1u;  // 0031C6A4 inc eax
    W32(c.esi + 0x74u, c.eax);  // 0031C6A5 mov [esi+0x74], eax
loc_0031C6A8:
    c.eax = R32(c.esp + 0x8Cu);  // 0031C6A8 mov eax, [esp+0x8C]
    ua = c.ebp; ub = c.eax;
    c.ebp = Pop(c);  // 0031C6B1 pop ebp
    c.ebx = Pop(c);  // 0031C6B2 pop ebx
    if (int32_t(ua) <= int32_t(ub)) goto loc_0031C6C0;  // 0031C6B3 jle 0x0031C6C0
    if (int32_t(c.eax) <= 0) goto loc_0031C6C0;  // 0031C6B7 jle 0x0031C6C0
    c.eax = c.eax + 1u;  // 0031C6B9 inc eax
    W32(c.esi + 0x80u, c.eax);  // 0031C6BA mov [esi+0x80], eax
loc_0031C6C0:
    c.eax = R32(c.esp + 0x80u);  // 0031C6C0 mov eax, [esp+0x80]
    if (int32_t(R32(c.esp + 0x38u)) <= int32_t(c.eax)) goto loc_0031C6D5;  // 0031C6CB jle 0x0031C6D5
    if (int32_t(c.eax) <= 0) goto loc_0031C6D5;  // 0031C6CF jle 0x0031C6D5
    c.eax = c.eax + 1u;  // 0031C6D1 inc eax
    W32(c.esi + 0x7Cu, c.eax);  // 0031C6D2 mov [esi+0x7C], eax
loc_0031C6D5:
    c.eax = R32(c.esp + 0x7Cu);  // 0031C6D5 mov eax, [esp+0x7C]
    if (int32_t(R32(c.esp + 0x34u)) <= int32_t(c.eax)) goto loc_0031C6E7;  // 0031C6DD jle 0x0031C6E7
    if (int32_t(c.eax) <= 0) goto loc_0031C6E7;  // 0031C6E1 jle 0x0031C6E7
    c.eax = c.eax + 1u;  // 0031C6E3 inc eax
    W32(c.esi + 0x78u, c.eax);  // 0031C6E4 mov [esi+0x78], eax
loc_0031C6E7:
    c.eax = R32(c.esp + 0x88u);  // 0031C6E7 mov eax, [esp+0x88]
    if (int32_t(R32(c.esp + 0x40u)) <= int32_t(c.eax)) goto loc_0031C6FF;  // 0031C6F2 jle 0x0031C6FF
    if (int32_t(c.eax) <= 0) goto loc_0031C6FF;  // 0031C6F6 jle 0x0031C6FF
    c.eax = c.eax + 1u;  // 0031C6F8 inc eax
    W32(c.esi + 0x84u, c.eax);  // 0031C6F9 mov [esi+0x84], eax
loc_0031C6FF:
    c.eax = R32(c.esi + 0x4u);  // 0031C6FF mov eax, [esi+0x04]
    c.ecx = R32(c.eax);  // 0031C702 mov ecx, [eax]
    c.edx = R32(c.ecx);  // 0031C704 mov edx, [ecx]
    Push(c, 0x82B538u);  // 0031C706 push 0x82B538
    CallAt(c, R32(c.edx + 0x30u), 0x0031C70E);  // 0031C70B call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 0031C70E mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 0031C711 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 0031C714 mov edx, [ecx]
    Push(c, 0x82B528u);  // 0031C716 push 0x82B528
    CallAt(c, R32(c.edx + 0x30u), 0x0031C71E);  // 0031C71B call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 0031C71E mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x10u);  // 0031C721 mov ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 0031C724 mov edx, [ecx]
    Push(c, 0x82B518u);  // 0031C726 push 0x82B518
    CallAt(c, R32(c.edx + 0x30u), 0x0031C72E);  // 0031C72B call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 0031C72E mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0xCu);  // 0031C731 mov ecx, [eax+0x0C]
    c.edx = R32(c.ecx);  // 0031C734 mov edx, [ecx]
    Push(c, 0x82B500u);  // 0031C736 push 0x82B500
    CallAt(c, R32(c.edx + 0x30u), 0x0031C73E);  // 0031C73B call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 0031C73E mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 0031C741 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 0031C744 mov edx, [ecx]
    Push(c, 0x82B4E8u);  // 0031C746 push 0x82B4E8
    CallAt(c, R32(c.edx + 0x30u), 0x0031C74E);  // 0031C74B call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 0031C74E mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x14u);  // 0031C751 mov ecx, [eax+0x14]
    c.edx = R32(c.ecx);  // 0031C754 mov edx, [ecx]
    Push(c, 0x82B4D4u);  // 0031C756 push 0x82B4D4
    CallAt(c, R32(c.edx + 0x30u), 0x0031C75E);  // 0031C75B call [edx+0x30]
    c.edi = 0u;  // 0031C75E xor edi, edi
loc_0031C760:
    c.eax = R32(c.esi + 0x4u);  // 0031C760 mov eax, [esi+0x04]
    c.ecx = R32(c.edi + c.eax * 1);  // 0031C763 mov ecx, [edi+eax*1]
    c.edx = R32(c.ecx);  // 0031C766 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x0031C76B);  // 0031C768 call [edx+0x24]
    if ((c.eax & 0xFF) == 0x1u) {  // 0031C76D jnz 0x0031C77F
        c.eax = R32(c.esi + 0x4u);  // 0031C76F mov eax, [esi+0x04]
        c.ecx = R32(c.edi + c.eax * 1);  // 0031C772 mov ecx, [edi+eax*1]
        c.edx = R32(c.ecx);  // 0031C775 mov edx, [ecx]
        Push(c, 0x82BB8Cu);  // 0031C777 push 0x82BB8C
        CallAt(c, R32(c.edx + 0x30u), 0x0031C77F);  // 0031C77C call [edx+0x30]
    }
    c.edi = c.edi + 0x4u;  // 0031C77F add edi, 0x04
    if (int32_t(c.edi) < int32_t(0x18u)) goto loc_0031C760;  // 0031C785 jl 0x0031C760
    Push(c, c.esi);  // 0031C787 push esi
    CallAt(c, 0x0031C0E0, 0x0031C78D);  // 0031C788 call 0x0031C0E0
    LoadSS(c, 0, R32(0x83EB20u));  // 0031C78D movss xmm0, dword ptr [0x0083EB20]
    W32(c.esi + 0x48u, c.xmm[0].u[0]);  // 0031C795 movss [esi+0x48], xmm0
    W8(c.esi + 0x4Cu, uint8_t(0x0u));  // 0031C79A mov byte ptr [esi+0x4C], 0x00
    c.edi = Pop(c);  // 0031C79E pop edi
    c.esp = c.esp + 0x90u;  // 0031C79F add esp, 0x90
    return Ret(c);  // 0031C7A5 ret
}

// FE_BonusWeaponCategoryLabel (0031D250): picks a bonus weapon category's label from the mission stats
void FE_BonusWeaponCategoryLabel(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x90u;  // 0031D250 sub esp, 0x90
    Push(c, c.esi);  // 0031D256 push esi
    Push(c, c.edi);  // 0031D257 push edi
    c.edi = c.eax;  // 0031D258 mov edi, eax
    c.eax = c.esp + 0x8u;  // 0031D25A lea eax, [esp+0x08]
    Push(c, c.eax);  // 0031D25E push eax
    Push(c, 0x95F924u);  // 0031D25F push 0x95F924
    CallAt(c, 0x00312E30, 0x0031D269);  // 0031D264 call 0x00312E30
    c.eax = c.esp + 0x50u;  // 0031D269 lea eax, [esp+0x50]
    CallAt(c, 0x00312D60, 0x0031D272);  // 0031D26D call 0x00312D60
    c.esi = 0u;  // 0031D272 xor esi, esi
loc_0031D274:
    c.ecx = R32(c.edi + 0x4u);  // 0031D274 mov ecx, [edi+0x04]
    c.ecx = R32(c.esi + c.ecx * 1);  // 0031D277 mov ecx, [esi+ecx*1]
    c.edx = R32(c.ecx);  // 0031D27A mov edx, [ecx]
    Push(c, 0x0u);  // 0031D27C push 0x00
    CallAt(c, R32(c.edx + 0x20u), 0x0031D281);  // 0031D27E call [edx+0x20]
    c.esi = c.esi + 0x4u;  // 0031D281 add esi, 0x04
    if (int32_t(c.esi) < int32_t(0x28u)) goto loc_0031D274;  // 0031D287 jl 0x0031D274
    c.esi = R32(c.esp + 0x8u);  // 0031D289 mov esi, [esp+0x08]
    if (c.esi == 0) {  // 0031D28F jnz 0x0031D29D
        c.eax = R32(c.edi + 0x4u);  // 0031D291 mov eax, [edi+0x04]
        c.ecx = R32(c.eax);  // 0031D294 mov ecx, [eax]
        c.edx = R32(c.ecx);  // 0031D296 mov edx, [ecx]
        Push(c, 0x1u);  // 0031D298 push 0x01
        CallAt(c, R32(c.edx + 0x20u), 0x0031D29D);  // 0031D29A call [edx+0x20]
    }
    Push(c, c.ebx);  // 0031D29D push ebx
    c.ebx = R32(c.esp + 0x10u);  // 0031D29E mov ebx, [esp+0x10]
    ua = c.ebx;
    Push(c, c.ebp);  // 0031D2A4 push ebp
    if (ua == 0) {  // 0031D2A5 jnz 0x0031D2B4
        c.eax = R32(c.edi + 0x4u);  // 0031D2A7 mov eax, [edi+0x04]
        c.ecx = R32(c.eax + 0x4u);  // 0031D2AA mov ecx, [eax+0x04]
        c.edx = R32(c.ecx);  // 0031D2AD mov edx, [ecx]
        Push(c, 0x1u);  // 0031D2AF push 0x01
        CallAt(c, R32(c.edx + 0x20u), 0x0031D2B4);  // 0031D2B1 call [edx+0x20]
    }
    c.ebp = R32(c.esp + 0x18u);  // 0031D2B4 mov ebp, [esp+0x18]
    if (c.ebp == 0) {  // 0031D2BA jnz 0x0031D2C9
        c.eax = R32(c.edi + 0x4u);  // 0031D2BC mov eax, [edi+0x04]
        c.ecx = R32(c.eax + 0x8u);  // 0031D2BF mov ecx, [eax+0x08]
        c.edx = R32(c.ecx);  // 0031D2C2 mov edx, [ecx]
        Push(c, 0x1u);  // 0031D2C4 push 0x01
        CallAt(c, R32(c.edx + 0x20u), 0x0031D2C9);  // 0031D2C6 call [edx+0x20]
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0031D2C9 mov eax, [esp+0x1C]
    if (c.eax == 0) {  // 0031D2CF jnz 0x0031D2DE
        c.eax = R32(c.edi + 0x4u);  // 0031D2D1 mov eax, [edi+0x04]
        c.ecx = R32(c.eax + 0xCu);  // 0031D2D4 mov ecx, [eax+0x0C]
        c.edx = R32(c.ecx);  // 0031D2D7 mov edx, [ecx]
        Push(c, 0x1u);  // 0031D2D9 push 0x01
        CallAt(c, R32(c.edx + 0x20u), 0x0031D2DE);  // 0031D2DB call [edx+0x20]
    }
    c.eax = R32(c.esp + 0x20u);  // 0031D2DE mov eax, [esp+0x20]
    if (c.eax == 0) {  // 0031D2E4 jnz 0x0031D2F3
        c.eax = R32(c.edi + 0x4u);  // 0031D2E6 mov eax, [edi+0x04]
        c.ecx = R32(c.eax + 0x10u);  // 0031D2E9 mov ecx, [eax+0x10]
        c.edx = R32(c.ecx);  // 0031D2EC mov edx, [ecx]
        Push(c, 0x1u);  // 0031D2EE push 0x01
        CallAt(c, R32(c.edx + 0x20u), 0x0031D2F3);  // 0031D2F0 call [edx+0x20]
    }
    c.eax = R32(c.esp + 0x24u);  // 0031D2F3 mov eax, [esp+0x24]
    if (c.eax == 0) {  // 0031D2F9 jnz 0x0031D308
        c.eax = R32(c.edi + 0x4u);  // 0031D2FB mov eax, [edi+0x04]
        c.ecx = R32(c.eax + 0x14u);  // 0031D2FE mov ecx, [eax+0x14]
        c.edx = R32(c.ecx);  // 0031D301 mov edx, [ecx]
        Push(c, 0x1u);  // 0031D303 push 0x01
        CallAt(c, R32(c.edx + 0x20u), 0x0031D308);  // 0031D305 call [edx+0x20]
    }
    c.eax = R32(c.esp + 0x28u);  // 0031D308 mov eax, [esp+0x28]
    if (c.eax == 0) {  // 0031D30E jnz 0x0031D31D
        c.eax = R32(c.edi + 0x4u);  // 0031D310 mov eax, [edi+0x04]
        c.ecx = R32(c.eax + 0x18u);  // 0031D313 mov ecx, [eax+0x18]
        c.edx = R32(c.ecx);  // 0031D316 mov edx, [ecx]
        Push(c, 0x1u);  // 0031D318 push 0x01
        CallAt(c, R32(c.edx + 0x20u), 0x0031D31D);  // 0031D31A call [edx+0x20]
    }
    c.eax = R32(c.esp + 0x2Cu);  // 0031D31D mov eax, [esp+0x2C]
    if (c.eax == 0) {  // 0031D323 jnz 0x0031D332
        c.eax = R32(c.edi + 0x4u);  // 0031D325 mov eax, [edi+0x04]
        c.ecx = R32(c.eax + 0x1Cu);  // 0031D328 mov ecx, [eax+0x1C]
        c.edx = R32(c.ecx);  // 0031D32B mov edx, [ecx]
        Push(c, 0x1u);  // 0031D32D push 0x01
        CallAt(c, R32(c.edx + 0x20u), 0x0031D332);  // 0031D32F call [edx+0x20]
    }
    c.eax = R32(c.esp + 0x30u);  // 0031D332 mov eax, [esp+0x30]
    if (c.eax == 0) {  // 0031D338 jnz 0x0031D347
        c.eax = R32(c.edi + 0x4u);  // 0031D33A mov eax, [edi+0x04]
        c.ecx = R32(c.eax + 0x20u);  // 0031D33D mov ecx, [eax+0x20]
        c.edx = R32(c.ecx);  // 0031D340 mov edx, [ecx]
        Push(c, 0x1u);  // 0031D342 push 0x01
        CallAt(c, R32(c.edx + 0x20u), 0x0031D347);  // 0031D344 call [edx+0x20]
    }
    c.eax = R32(c.esp + 0x34u);  // 0031D347 mov eax, [esp+0x34]
    if (c.eax == 0) {  // 0031D34D jnz 0x0031D35C
        c.eax = R32(c.edi + 0x4u);  // 0031D34F mov eax, [edi+0x04]
        c.ecx = R32(c.eax + 0x24u);  // 0031D352 mov ecx, [eax+0x24]
        c.edx = R32(c.ecx);  // 0031D355 mov edx, [ecx]
        Push(c, 0x1u);  // 0031D357 push 0x01
        CallAt(c, R32(c.edx + 0x20u), 0x0031D35C);  // 0031D359 call [edx+0x20]
    }
    c.eax = R32(c.esp + 0x58u);  // 0031D35C mov eax, [esp+0x58]
    if (int32_t(c.esi) <= int32_t(c.eax)) goto loc_0031D36F;  // 0031D362 jle 0x0031D36F
    if (int32_t(c.eax) <= 0) goto loc_0031D36F;  // 0031D366 jle 0x0031D36F
    c.eax = c.eax + 1u;  // 0031D368 inc eax
    W32(c.edi + 0x84u, c.eax);  // 0031D369 mov [edi+0x84], eax
loc_0031D36F:
    c.eax = R32(c.esp + 0x5Cu);  // 0031D36F mov eax, [esp+0x5C]
    if (int32_t(c.ebx) <= int32_t(c.eax)) goto loc_0031D382;  // 0031D375 jle 0x0031D382
    if (int32_t(c.eax) <= 0) goto loc_0031D382;  // 0031D379 jle 0x0031D382
    c.eax = c.eax + 1u;  // 0031D37B inc eax
    W32(c.edi + 0x88u, c.eax);  // 0031D37C mov [edi+0x88], eax
loc_0031D382:
    c.eax = R32(c.esp + 0x60u);  // 0031D382 mov eax, [esp+0x60]
    ua = c.ebp; ub = c.eax;
    c.ebp = Pop(c);  // 0031D388 pop ebp
    c.ebx = Pop(c);  // 0031D389 pop ebx
    if (int32_t(ua) <= int32_t(ub)) goto loc_0031D397;  // 0031D38A jle 0x0031D397
    if (int32_t(c.eax) <= 0) goto loc_0031D397;  // 0031D38E jle 0x0031D397
    c.eax = c.eax + 1u;  // 0031D390 inc eax
    W32(c.edi + 0x8Cu, c.eax);  // 0031D391 mov [edi+0x8C], eax
loc_0031D397:
    c.eax = R32(c.esp + 0x5Cu);  // 0031D397 mov eax, [esp+0x5C]
    if (int32_t(R32(c.esp + 0x14u)) <= int32_t(c.eax)) goto loc_0031D3AC;  // 0031D39F jle 0x0031D3AC
    if (int32_t(c.eax) <= 0) goto loc_0031D3AC;  // 0031D3A3 jle 0x0031D3AC
    c.eax = c.eax + 1u;  // 0031D3A5 inc eax
    W32(c.edi + 0x90u, c.eax);  // 0031D3A6 mov [edi+0x90], eax
loc_0031D3AC:
    c.eax = R32(c.esp + 0x60u);  // 0031D3AC mov eax, [esp+0x60]
    if (int32_t(R32(c.esp + 0x18u)) <= int32_t(c.eax)) goto loc_0031D3C1;  // 0031D3B4 jle 0x0031D3C1
    if (int32_t(c.eax) <= 0) goto loc_0031D3C1;  // 0031D3B8 jle 0x0031D3C1
    c.eax = c.eax + 1u;  // 0031D3BA inc eax
    W32(c.edi + 0x94u, c.eax);  // 0031D3BB mov [edi+0x94], eax
loc_0031D3C1:
    c.eax = R32(c.esp + 0x64u);  // 0031D3C1 mov eax, [esp+0x64]
    if (int32_t(R32(c.esp + 0x1Cu)) <= int32_t(c.eax)) goto loc_0031D3D6;  // 0031D3C9 jle 0x0031D3D6
    if (int32_t(c.eax) <= 0) goto loc_0031D3D6;  // 0031D3CD jle 0x0031D3D6
    c.eax = c.eax + 1u;  // 0031D3CF inc eax
    W32(c.edi + 0x98u, c.eax);  // 0031D3D0 mov [edi+0x98], eax
loc_0031D3D6:
    c.eax = R32(c.esp + 0x68u);  // 0031D3D6 mov eax, [esp+0x68]
    if (int32_t(R32(c.esp + 0x20u)) <= int32_t(c.eax)) goto loc_0031D3EB;  // 0031D3DE jle 0x0031D3EB
    if (int32_t(c.eax) <= 0) goto loc_0031D3EB;  // 0031D3E2 jle 0x0031D3EB
    c.eax = c.eax + 1u;  // 0031D3E4 inc eax
    W32(c.edi + 0x9Cu, c.eax);  // 0031D3E5 mov [edi+0x9C], eax
loc_0031D3EB:
    c.eax = R32(c.esp + 0x6Cu);  // 0031D3EB mov eax, [esp+0x6C]
    if (int32_t(R32(c.esp + 0x24u)) <= int32_t(c.eax)) goto loc_0031D400;  // 0031D3F3 jle 0x0031D400
    if (int32_t(c.eax) <= 0) goto loc_0031D400;  // 0031D3F7 jle 0x0031D400
    c.eax = c.eax + 1u;  // 0031D3F9 inc eax
    W32(c.edi + 0xA0u, c.eax);  // 0031D3FA mov [edi+0xA0], eax
loc_0031D400:
    c.eax = R32(c.esp + 0x70u);  // 0031D400 mov eax, [esp+0x70]
    if (int32_t(R32(c.esp + 0x28u)) <= int32_t(c.eax)) goto loc_0031D415;  // 0031D408 jle 0x0031D415
    if (int32_t(c.eax) <= 0) goto loc_0031D415;  // 0031D40C jle 0x0031D415
    c.eax = c.eax + 1u;  // 0031D40E inc eax
    W32(c.edi + 0xA4u, c.eax);  // 0031D40F mov [edi+0xA4], eax
loc_0031D415:
    c.eax = R32(c.esp + 0x74u);  // 0031D415 mov eax, [esp+0x74]
    if (int32_t(R32(c.esp + 0x2Cu)) <= int32_t(c.eax)) goto loc_0031D42A;  // 0031D41D jle 0x0031D42A
    if (int32_t(c.eax) <= 0) goto loc_0031D42A;  // 0031D421 jle 0x0031D42A
    c.eax = c.eax + 1u;  // 0031D423 inc eax
    W32(c.edi + 0xA8u, c.eax);  // 0031D424 mov [edi+0xA8], eax
loc_0031D42A:
    c.eax = R32(c.edi + 0x4u);  // 0031D42A mov eax, [edi+0x04]
    c.ecx = R32(c.eax);  // 0031D42D mov ecx, [eax]
    c.edx = R32(c.ecx);  // 0031D42F mov edx, [ecx]
    Push(c, 0x82B77Cu);  // 0031D431 push 0x82B77C
    CallAt(c, R32(c.edx + 0x30u), 0x0031D439);  // 0031D436 call [edx+0x30]
    c.eax = R32(c.edi + 0x4u);  // 0031D439 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 0031D43C mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 0031D43F mov edx, [ecx]
    Push(c, 0x82B768u);  // 0031D441 push 0x82B768
    CallAt(c, R32(c.edx + 0x30u), 0x0031D449);  // 0031D446 call [edx+0x30]
    c.eax = R32(c.edi + 0x4u);  // 0031D449 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 0031D44C mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 0031D44F mov edx, [ecx]
    Push(c, 0x82B758u);  // 0031D451 push 0x82B758
    CallAt(c, R32(c.edx + 0x30u), 0x0031D459);  // 0031D456 call [edx+0x30]
    c.eax = R32(c.edi + 0x4u);  // 0031D459 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0xCu);  // 0031D45C mov ecx, [eax+0x0C]
    c.edx = R32(c.ecx);  // 0031D45F mov edx, [ecx]
    Push(c, 0x82B744u);  // 0031D461 push 0x82B744
    CallAt(c, R32(c.edx + 0x30u), 0x0031D469);  // 0031D466 call [edx+0x30]
    c.eax = R32(c.edi + 0x4u);  // 0031D469 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x10u);  // 0031D46C mov ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 0031D46F mov edx, [ecx]
    Push(c, 0x82B730u);  // 0031D471 push 0x82B730
    CallAt(c, R32(c.edx + 0x30u), 0x0031D479);  // 0031D476 call [edx+0x30]
    c.eax = R32(c.edi + 0x4u);  // 0031D479 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x14u);  // 0031D47C mov ecx, [eax+0x14]
    c.edx = R32(c.ecx);  // 0031D47F mov edx, [ecx]
    Push(c, 0x82B71Cu);  // 0031D481 push 0x82B71C
    CallAt(c, R32(c.edx + 0x30u), 0x0031D489);  // 0031D486 call [edx+0x30]
    c.eax = R32(c.edi + 0x4u);  // 0031D489 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x18u);  // 0031D48C mov ecx, [eax+0x18]
    c.edx = R32(c.ecx);  // 0031D48F mov edx, [ecx]
    Push(c, 0x82B708u);  // 0031D491 push 0x82B708
    CallAt(c, R32(c.edx + 0x30u), 0x0031D499);  // 0031D496 call [edx+0x30]
    c.eax = R32(c.edi + 0x4u);  // 0031D499 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x1Cu);  // 0031D49C mov ecx, [eax+0x1C]
    c.edx = R32(c.ecx);  // 0031D49F mov edx, [ecx]
    Push(c, 0x82B6F0u);  // 0031D4A1 push 0x82B6F0
    CallAt(c, R32(c.edx + 0x30u), 0x0031D4A9);  // 0031D4A6 call [edx+0x30]
    c.eax = R32(c.edi + 0x4u);  // 0031D4A9 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x20u);  // 0031D4AC mov ecx, [eax+0x20]
    c.edx = R32(c.ecx);  // 0031D4AF mov edx, [ecx]
    Push(c, 0x82B6D8u);  // 0031D4B1 push 0x82B6D8
    CallAt(c, R32(c.edx + 0x30u), 0x0031D4B9);  // 0031D4B6 call [edx+0x30]
    c.eax = R32(c.edi + 0x4u);  // 0031D4B9 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x24u);  // 0031D4BC mov ecx, [eax+0x24]
    c.edx = R32(c.ecx);  // 0031D4BF mov edx, [ecx]
    Push(c, 0x82B6C0u);  // 0031D4C1 push 0x82B6C0
    CallAt(c, R32(c.edx + 0x30u), 0x0031D4C9);  // 0031D4C6 call [edx+0x30]
    c.esi = 0u;  // 0031D4C9 xor esi, esi
    goto loc_0031D4D0;  // 0031D4CB jmp 0x0031D4D0
loc_0031D4D0:
    c.eax = R32(c.edi + 0x4u);  // 0031D4D0 mov eax, [edi+0x04]
    c.ecx = R32(c.esi + c.eax * 1);  // 0031D4D3 mov ecx, [esi+eax*1]
    c.edx = R32(c.ecx);  // 0031D4D6 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x0031D4DB);  // 0031D4D8 call [edx+0x24]
    if ((c.eax & 0xFF) == 0x1u) {  // 0031D4DD jnz 0x0031D4EF
        c.eax = R32(c.edi + 0x4u);  // 0031D4DF mov eax, [edi+0x04]
        c.ecx = R32(c.esi + c.eax * 1);  // 0031D4E2 mov ecx, [esi+eax*1]
        c.edx = R32(c.ecx);  // 0031D4E5 mov edx, [ecx]
        Push(c, 0x82BB8Cu);  // 0031D4E7 push 0x82BB8C
        CallAt(c, R32(c.edx + 0x30u), 0x0031D4EF);  // 0031D4EC call [edx+0x30]
    }
    c.esi = c.esi + 0x4u;  // 0031D4EF add esi, 0x04
    if (int32_t(c.esi) < int32_t(0x28u)) goto loc_0031D4D0;  // 0031D4F5 jl 0x0031D4D0
    CallAt(c, 0x0031CEB0, 0x0031D4FC);  // 0031D4F7 call 0x0031CEB0
    LoadSS(c, 0, R32(0x83EB20u));  // 0031D4FC movss xmm0, dword ptr [0x0083EB20]
    W32(c.edi + 0x48u, c.xmm[0].u[0]);  // 0031D504 movss [edi+0x48], xmm0
    W8(c.edi + 0x4Cu, uint8_t(0x0u));  // 0031D509 mov byte ptr [edi+0x4C], 0x00
    c.edi = Pop(c);  // 0031D50D pop edi
    c.esi = Pop(c);  // 0031D50E pop esi
    c.esp = c.esp + 0x90u;  // 0031D50F add esp, 0x90
    return Ret(c);  // 0031D515 ret
}

// FE_BonusMenuLabel (0031DE10): sets the bonus menu's labels' text and colours by whether each is unlocked
void FE_BonusMenuLabel(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0031DE10 push ecx
    Push(c, c.esi);  // 0031DE11 push esi
    Push(c, c.edi);  // 0031DE12 push edi
    c.edi = c.eax;  // 0031DE13 mov edi, eax
    W32(c.edi + 0x7Cu, 0x0u);  // 0031DE15 mov dword ptr [edi+0x7C], 0x00
    SetLow8(c.eax, uint32_t(R8(0x8DCE54u)));  // 0031DE1C mov al, byte ptr [0x008DCE54]
    ua = (c.eax & 0xFF);
    c.esi = 0x2u;  // 0031DE23 mov esi, 0x02
    if (ua != 0) {  // 0031DE28 jz 0x0031DE33
        W32(c.edi + 0x78u, 0x6u);  // 0031DE2A mov dword ptr [edi+0x78], 0x06
        goto loc_0031DE65;  // 0031DE31 jmp 0x0031DE65
    }
    c.eax = R32(0x8DCE44u);  // 0031DE33 mov eax, [0x008DCE44]
    if (int32_t(c.eax) >= int32_t(0x9u)) {  // 0031DE3B jl 0x0031DE46
        W32(c.edi + 0x78u, 0x5u);  // 0031DE3D mov dword ptr [edi+0x78], 0x05
        goto loc_0031DE65;  // 0031DE44 jmp 0x0031DE65
    }
    if (int32_t(c.eax) >= int32_t(0x6u)) {  // 0031DE49 jl 0x0031DE54
        W32(c.edi + 0x78u, 0x4u);  // 0031DE4B mov dword ptr [edi+0x78], 0x04
        goto loc_0031DE65;  // 0031DE52 jmp 0x0031DE65
    }
    if (int32_t(c.eax) >= int32_t(0x1u)) {  // 0031DE57 jl 0x0031DE62
        W32(c.edi + 0x78u, 0x3u);  // 0031DE59 mov dword ptr [edi+0x78], 0x03
        goto loc_0031DE65;  // 0031DE60 jmp 0x0031DE65
    }
    W32(c.edi + 0x78u, c.esi);  // 0031DE62 mov [edi+0x78], esi
loc_0031DE65:
    c.ecx = R32(0x95F5DCu);  // 0031DE65 mov ecx, [0x0095F5DC]
    ua = c.ecx;
    Push(c, c.ebp);  // 0031DE6D push ebp
    if (ua == 0) {  // 0031DE6E jnz 0x0031DE79
        SetLow8(c.eax, uint32_t(R8(0x95EE00u)));  // 0031DE70 mov al, byte ptr [0x0095EE00]
        if ((c.eax & 0xFF) == 0) goto loc_0031DE8B;  // 0031DE77 jz 0x0031DE8B
    }
    c.ebp = R32(c.edi + 0x78u);  // 0031DE79 mov ebp, [edi+0x78]
    c.ebp = c.ebp - 1u;  // 0031DE7C dec ebp
    ua = c.ecx; ub = 0x1u;
    W32(c.edi + 0x78u, c.ebp);  // 0031DE80 mov [edi+0x78], ebp
    c.eax = c.ebp;  // 0031DE83 mov eax, ebp
    if (ua != ub) goto loc_0031DE8B;  // 0031DE85 jnz 0x0031DE8B
    c.eax = c.eax - 1u;  // 0031DE87 dec eax
    W32(c.edi + 0x78u, c.eax);  // 0031DE88 mov [edi+0x78], eax
loc_0031DE8B:
    c.eax = R32(c.edi + 0x78u);  // 0031DE8B mov eax, [edi+0x78]
    ua = c.eax;
    c.eax = R32(c.edi + 0x4u);  // 0031DE90 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 0031DE93 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 0031DE96 mov edx, [ecx]
    if (int32_t(ua) > 0) {  // 0031DE98 jle 0x0031DE9E
        Push(c, 0x0u);  // 0031DE9A push 0x00
        goto loc_0031DEA0;  // 0031DE9C jmp 0x0031DEA0
    }
    Push(c, 0x1u);  // 0031DE9E push 0x01
loc_0031DEA0:
    CallAt(c, R32(c.edx + 0x20u), 0x0031DEA3);  // 0031DEA0 call [edx+0x20]
    c.eax = R32(0x8DCF0Cu);  // 0031DEA3 mov eax, [0x008DCF0C]
    SetLow8(c.ecx, (c.eax != R32(c.edi + 0x78u)) ? 1u : 0u);  // 0031DEAB setnz cl
    W8(c.edi + 0x61u, uint8_t((c.ecx & 0xFF)));  // 0031DEAE mov byte ptr [edi+0x61], cl
    SetLow8(c.edx, (int32_t(R32(0x8DCE44u)) < int32_t(c.esi)) ? 1u : 0u);  // 0031DEB7 setl dl
    W8(c.esp + 0xCu, uint8_t((c.edx & 0xFF)));  // 0031DEBA mov byte ptr [esp+0x0C], dl
    c.ebp = R32(c.esp + 0xCu);  // 0031DEBE mov ebp, [esp+0x0C]
    c.esi = 0x8u;  // 0031DEC2 mov esi, 0x08
loc_0031DEC7:
    c.eax = R32(c.edi + 0x4u);  // 0031DEC7 mov eax, [edi+0x04]
    c.ecx = R32(c.esi + c.eax * 1);  // 0031DECA mov ecx, [esi+eax*1]
    c.edx = R32(c.ecx);  // 0031DECD mov edx, [ecx]
    Push(c, c.ebp);  // 0031DECF push ebp
    CallAt(c, R32(c.edx + 0x20u), 0x0031DED3);  // 0031DED0 call [edx+0x20]
    c.esi = c.esi + 0x4u;  // 0031DED3 add esi, 0x04
    if (int32_t(c.esi) < int32_t(0x18u)) goto loc_0031DEC7;  // 0031DED9 jl 0x0031DEC7
    c.eax = R32(c.edi + 0x4u);  // 0031DEDB mov eax, [edi+0x04]
    c.ecx = R32(c.eax);  // 0031DEDE mov ecx, [eax]
    c.edx = R32(c.ecx);  // 0031DEE0 mov edx, [ecx]
    Push(c, 0x82BBECu);  // 0031DEE2 push 0x82BBEC
    CallAt(c, R32(c.edx + 0x30u), 0x0031DEEA);  // 0031DEE7 call [edx+0x30]
    c.eax = R32(c.edi + 0x4u);  // 0031DEEA mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 0031DEED mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 0031DEF0 mov edx, [ecx]
    Push(c, 0x82BBDCu);  // 0031DEF2 push 0x82BBDC
    CallAt(c, R32(c.edx + 0x30u), 0x0031DEFA);  // 0031DEF7 call [edx+0x30]
    c.eax = R32(c.edi + 0x4u);  // 0031DEFA mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 0031DEFD mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 0031DF00 mov edx, [ecx]
    Push(c, 0x82BBC8u);  // 0031DF02 push 0x82BBC8
    CallAt(c, R32(c.edx + 0x30u), 0x0031DF0A);  // 0031DF07 call [edx+0x30]
    c.eax = R32(c.edi + 0x4u);  // 0031DF0A mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0xCu);  // 0031DF0D mov ecx, [eax+0x0C]
    c.edx = R32(c.ecx);  // 0031DF10 mov edx, [ecx]
    Push(c, 0x82BBB8u);  // 0031DF12 push 0x82BBB8
    CallAt(c, R32(c.edx + 0x30u), 0x0031DF1A);  // 0031DF17 call [edx+0x30]
    c.eax = R32(c.edi + 0x4u);  // 0031DF1A mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x10u);  // 0031DF1D mov ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 0031DF20 mov edx, [ecx]
    Push(c, 0x82BBA8u);  // 0031DF22 push 0x82BBA8
    CallAt(c, R32(c.edx + 0x30u), 0x0031DF2A);  // 0031DF27 call [edx+0x30]
    c.eax = R32(c.edi + 0x4u);  // 0031DF2A mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x14u);  // 0031DF2D mov ecx, [eax+0x14]
    c.edx = R32(c.ecx);  // 0031DF30 mov edx, [ecx]
    Push(c, 0x82BB9Cu);  // 0031DF32 push 0x82BB9C
    CallAt(c, R32(c.edx + 0x30u), 0x0031DF3A);  // 0031DF37 call [edx+0x30]
    c.esi = 0u;  // 0031DF3A xor esi, esi
    c.ebp = Pop(c);  // 0031DF3C pop ebp
    c.ecx = c.ecx;  // 0031DF3D lea ecx, [ecx]
loc_0031DF40:
    c.eax = R32(c.edi + 0x4u);  // 0031DF40 mov eax, [edi+0x04]
    c.ecx = R32(c.esi + c.eax * 1);  // 0031DF43 mov ecx, [esi+eax*1]
    c.edx = R32(c.ecx);  // 0031DF46 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x0031DF4B);  // 0031DF48 call [edx+0x24]
    if ((c.eax & 0xFF) == 0x1u) {  // 0031DF4D jnz 0x0031DF5F
        c.eax = R32(c.edi + 0x4u);  // 0031DF4F mov eax, [edi+0x04]
        c.ecx = R32(c.esi + c.eax * 1);  // 0031DF52 mov ecx, [esi+eax*1]
        c.edx = R32(c.ecx);  // 0031DF55 mov edx, [ecx]
        Push(c, 0x82BB8Cu);  // 0031DF57 push 0x82BB8C
        CallAt(c, R32(c.edx + 0x30u), 0x0031DF5F);  // 0031DF5C call [edx+0x30]
    }
    c.esi = c.esi + 0x4u;  // 0031DF5F add esi, 0x04
    if (int32_t(c.esi) < int32_t(0x18u)) goto loc_0031DF40;  // 0031DF65 jl 0x0031DF40
    CallAt(c, 0x0031DB10, 0x0031DF6C);  // 0031DF67 call 0x0031DB10
    SetLow16(c.eax, uint32_t(R16(c.edi + 0x80u)));  // 0031DF6C mov ax, word ptr [edi+0x80]
    LoadSS(c, 0, R32(0x83EB20u));  // 0031DF73 movss xmm0, dword ptr [0x0083EB20]
    W8(c.edi + 0x3Cu, uint8_t(0x0u));  // 0031DF7B mov byte ptr [edi+0x3C], 0x00
    W32(c.edi + 0x40u, c.xmm[0].u[0]);  // 0031DF7F movss [edi+0x40], xmm0
    W8(c.edi + 0x44u, uint8_t(0x0u));  // 0031DF84 mov byte ptr [edi+0x44], 0x00
    W16(c.edi + 0x22u, uint16_t((c.eax & 0xFFFF)));  // 0031DF88 mov word ptr [edi+0x22], ax
    c.edi = Pop(c);  // 0031DF8C pop edi
    c.esi = Pop(c);  // 0031DF8D pop esi
    c.ecx = Pop(c);  // 0031DF8E pop ecx
    return Ret(c);  // 0031DF8F ret
}
}  // namespace decomp

DECOMP_FUNC(0031C5D0) { decomp::FE_BonusVehicleCategoryLabel(ctx); }
DECOMP_FUNC(0031D250) { decomp::FE_BonusWeaponCategoryLabel(ctx); }
DECOMP_FUNC(0031DE10) { decomp::FE_BonusMenuLabel(ctx); }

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

// GScr_SetHudMode (002FEFA0): the HUD's mode (the argument) set on the HUD manager 0x95f8f0 (+0x5c) when it changes: 0 the default layout, 1 all hidden, 2 the second layout, 3 the default layout with its seven parts shown or hidden (method +0x14)
void GScr_SetHudMode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x95F8F0u);  // 002FEFA0 mov eax, [0x0095F8F0]
    c.ecx = R32(c.esp + 0x4u);  // 002FEFA5 mov ecx, [esp+0x04]
    ua = c.ecx; ub = R32(c.eax + 0x5Cu);
    Push(c, c.esi);  // 002FEFAC push esi
    c.esi = c.eax;  // 002FEFAD mov esi, eax
    if (ua == ub) goto loc_002FEFC5;  // 002FEFAF jz 0x002FEFC5
    ua = c.ecx; ub = 0x3u;
    W32(c.eax + 0x5Cu, c.ecx);  // 002FEFB4 mov [eax+0x5C], ecx
    if (ua > ub) goto loc_002FEFC5;  // 002FEFB7 jnbe 0x002FEFC5
    switch (R32(c.ecx * 4 + 0x2FEFE0u)) {  // 002FEFB9 jmp [ecx*4+0x2FEFE0]
    case 0x2FEFC0u: goto loc_002FEFC0;
    case 0x2FEFC7u: goto loc_002FEFC7;
    case 0x2FEFCEu: goto loc_002FEFCE;
    case 0x2FEFD5u: goto loc_002FEFD5;
    default: return Jump(c, R32(c.ecx * 4 + 0x2FEFE0u));
    }
loc_002FEFC0:
    CallAt(c, 0x00319D50, 0x002FEFC5);  // 002FEFC0 call 0x00319D50
loc_002FEFC5:
    c.esi = Pop(c);  // 002FEFC5 pop esi
    return Ret(c);  // 002FEFC6 ret
loc_002FEFC7:
    CallAt(c, 0x00319CB0, 0x002FEFCC);  // 002FEFC7 call 0x00319CB0
    c.esi = Pop(c);  // 002FEFCC pop esi
    return Ret(c);  // 002FEFCD ret
loc_002FEFCE:
    CallAt(c, 0x00319C20, 0x002FEFD3);  // 002FEFCE call 0x00319C20
    c.esi = Pop(c);  // 002FEFD3 pop esi
    return Ret(c);  // 002FEFD4 ret
loc_002FEFD5:
    c.eax = c.esi;  // 002FEFD5 mov eax, esi
    c.esi = Pop(c);  // 002FEFD7 pop esi
    goto loc_003246C0;  // 002FEFD8 jmp 0x003246C0
loc_003246C0:
    Push(c, c.esi);  // 003246C0 push esi
    c.esi = c.eax;  // 003246C1 mov esi, eax
    CallAt(c, 0x00319D50, 0x003246C8);  // 003246C3 call 0x00319D50
    c.ecx = R32(c.esi + 0x8u);  // 003246C8 mov ecx, [esi+0x08]
    c.eax = R32(c.ecx);  // 003246CB mov eax, [ecx]
    Push(c, 0x0u);  // 003246CD push 0x00
    CallAt(c, R32(c.eax + 0x14u), 0x003246D2);  // 003246CF call [eax+0x14]
    c.ecx = R32(c.esi + 0xCu);  // 003246D2 mov ecx, [esi+0x0C]
    c.edx = R32(c.ecx);  // 003246D5 mov edx, [ecx]
    Push(c, 0x0u);  // 003246D7 push 0x00
    CallAt(c, R32(c.edx + 0x14u), 0x003246DC);  // 003246D9 call [edx+0x14]
    c.ecx = R32(c.esi + 0x28u);  // 003246DC mov ecx, [esi+0x28]
    c.eax = R32(c.ecx);  // 003246DF mov eax, [ecx]
    Push(c, 0x1u);  // 003246E1 push 0x01
    CallAt(c, R32(c.eax + 0x14u), 0x003246E6);  // 003246E3 call [eax+0x14]
    c.ecx = R32(c.esi + 0x2Cu);  // 003246E6 mov ecx, [esi+0x2C]
    c.edx = R32(c.ecx);  // 003246E9 mov edx, [ecx]
    Push(c, 0x1u);  // 003246EB push 0x01
    CallAt(c, R32(c.edx + 0x14u), 0x003246F0);  // 003246ED call [edx+0x14]
    c.ecx = R32(c.esi + 0x30u);  // 003246F0 mov ecx, [esi+0x30]
    c.eax = R32(c.ecx);  // 003246F3 mov eax, [ecx]
    Push(c, 0x0u);  // 003246F5 push 0x00
    CallAt(c, R32(c.eax + 0x14u), 0x003246FA);  // 003246F7 call [eax+0x14]
    c.ecx = R32(c.esi + 0x34u);  // 003246FA mov ecx, [esi+0x34]
    c.edx = R32(c.ecx);  // 003246FD mov edx, [ecx]
    Push(c, 0x0u);  // 003246FF push 0x00
    CallAt(c, R32(c.edx + 0x14u), 0x00324704);  // 00324701 call [edx+0x14]
    c.ecx = R32(c.esi + 0x38u);  // 00324704 mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 00324707 mov eax, [ecx]
    Push(c, 0x1u);  // 00324709 push 0x01
    CallAt(c, R32(c.eax + 0x14u), 0x0032470E);  // 0032470B call [eax+0x14]
    c.esi = Pop(c);  // 0032470E pop esi
    return Ret(c);  // 0032470F ret
}

// Movie_Stop (00316320): the playing movie (0x95f454, unless 0x95f916) stopped: its pending reads pumped (File_PumpRequests), its stream memory moved back (StreamMem_MoveSlots), its file closed and resources freed, its buffer (0x95f458) freed and the movie object deleted; with the argument set, two black frames drawn
void Movie_Stop(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F916u)));  // 00316320 mov al, byte ptr [0x0095F916]
    if ((c.eax & 0xFF) != 0) goto loc_003163EE;  // 00316327 jnz 0x003163EE
    c.ecx = R32(0x95F454u);  // 0031632D mov ecx, [0x0095F454]
    if (c.ecx == 0) goto loc_003163EE;  // 00316335 jz 0x003163EE
    CallAt(c, 0x000CF140, 0x00316340);  // 0031633B call 0x000CF140
    if ((c.eax & 0xFF) == 0) goto loc_00316358;  // 00316342 jz 0x00316358
loc_00316344:
    CallAt(c, 0x000CA690, 0x00316349);  // 00316344 call 0x000CA690
    c.ecx = R32(0x95F454u);  // 00316349 mov ecx, [0x0095F454]
    CallAt(c, 0x000CF140, 0x00316354);  // 0031634F call 0x000CF140
    if ((c.eax & 0xFF) != 0) goto loc_00316344;  // 00316356 jnz 0x00316344
loc_00316358:
    c.eax = R32(0x95F62Cu);  // 00316358 mov eax, [0x0095F62C]
    Push(c, 0xFFFFFFFFu);  // 0031635D push 0xFFFFFFFF
    Push(c, c.eax);  // 0031635F push eax
    c.edx = 0x95FD18u;  // 00316360 mov edx, 0x95FD18
    CallAt(c, 0x0028D4C0, 0x0031636A);  // 00316365 call 0x0028D4C0
    c.ecx = R32(0x95F454u);  // 0031636A mov ecx, [0x0095F454]
    CallAt(c, 0x000CF010, 0x00316375);  // 00316370 call 0x000CF010
    Push(c, c.eax);  // 00316375 push eax
    CallAt(c, 0x000CAC90, 0x0031637B);  // 00316376 call 0x000CAC90
    c.ecx = R32(0x95F458u);  // 0031637B mov ecx, [0x0095F458]
    Push(c, c.ecx);  // 00316381 push ecx
    W32(0x95F470u, 0x0u);  // 00316382 mov dword ptr [0x0095F470], 0x00
    W32(0x95F474u, 0x0u);  // 0031638C mov dword ptr [0x0095F474], 0x00
    CallAt(c, 0x000428D0, 0x0031639B);  // 00316396 call 0x000428D0
    c.ecx = R32(0x95F454u);  // 0031639B mov ecx, [0x0095F454]
    c.esp = c.esp + 0x8u;  // 003163A1 add esp, 0x08
    if (c.ecx != 0) {  // 003163A6 jz 0x003163AE
        c.edx = R32(c.ecx);  // 003163A8 mov edx, [ecx]
        Push(c, 0x1u);  // 003163AA push 0x01
        CallAt(c, R32(c.edx), 0x003163AE);  // 003163AC call [edx]
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4u)));  // 003163AE mov al, byte ptr [esp+0x04]
    ua = (c.eax & 0xFF);
    W32(0x95F454u, 0x0u);  // 003163B4 mov dword ptr [0x0095F454], 0x00
    if (ua == 0) goto loc_003163EE;  // 003163BE jz 0x003163EE
    Push(c, c.esi);  // 003163C0 push esi
    c.esi = 0x2u;  // 003163C1 mov esi, 0x02
loc_003163C6:
    CallAt(c, 0x00064690, 0x003163CB);  // 003163C6 call 0x00064690
    Push(c, 0xF3u);  // 003163CB push 0xF3
    CallAt(c, 0x0005E430, 0x003163D5);  // 003163D0 call 0x0005E430
    Push(c, 0x0u);  // 003163D5 push 0x00
    Push(c, 0x0u);  // 003163D7 push 0x00
    Push(c, 0x0u);  // 003163D9 push 0x00
    Push(c, 0x0u);  // 003163DB push 0x00
    CallAt(c, 0x0005EAA0, 0x003163E2);  // 003163DD call 0x0005EAA0
    c.esp = c.esp + 0x14u;  // 003163E2 add esp, 0x14
    CallAt(c, 0x00064EC0, 0x003163EA);  // 003163E5 call 0x00064EC0
    c.esi = c.esi - 1u;  // 003163EA dec esi
    if (c.esi != 0) goto loc_003163C6;  // 003163EB jnz 0x003163C6
    c.esi = Pop(c);  // 003163ED pop esi
loc_003163EE:
    return Ret(c);  // 003163EE ret
}

// SpecialMaterialsMenu_HandleSelect (003330F0): the special materials menu ecx's item eax selected (unless busy, +0x3c; the current item +0x22 kept at +0x40): one of its movies played (Bringing, TheMen, MPKass/MPMaub/MPTroina by the page +0x48, Behind) or, for the last, the menu 0x13 opened (0x95f8f8, method +0xc)
void SpecialMaterialsMenu_HandleSelect(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.edi);  // 003330F0 push edi
    c.edi = c.ecx;  // 003330F1 mov edi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x3Cu)));  // 003330F3 mov cl, byte ptr [edi+0x3C]
    if ((c.ecx & 0xFF) != 0) goto loc_0033316E;  // 003330F8 jnz 0x0033316E
    ua = c.eax; ub = 0x4u;
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x22u)))));  // 003330FD movsx ecx, word ptr [edi+0x22]
    W32(c.edi + 0x40u, c.ecx);  // 00333101 mov [edi+0x40], ecx
    if (ua > ub) goto loc_0033316E;  // 00333104 jnbe 0x0033316E
    switch (R32(c.eax * 4 + 0x333170u)) {  // 00333106 jmp [eax*4+0x333170]
    case 0x33310Du: goto loc_0033310D;
    case 0x333119u: goto loc_00333119;
    case 0x333125u: goto loc_00333125;
    case 0x333155u: goto loc_00333155;
    case 0x333161u: goto loc_00333161;
    default: return Jump(c, R32(c.eax * 4 + 0x333170u));
    }
loc_0033310D:
    Push(c, 0x82A998u);  // 0033310D push 0x82A998
    CallAt(c, 0x00333060, 0x00333117);  // 00333112 call 0x00333060
    c.edi = Pop(c);  // 00333117 pop edi
    return Ret(c);  // 00333118 ret
loc_00333119:
    Push(c, 0x82A990u);  // 00333119 push 0x82A990
    CallAt(c, 0x00333060, 0x00333123);  // 0033311E call 0x00333060
    c.edi = Pop(c);  // 00333123 pop edi
    return Ret(c);  // 00333124 ret
loc_00333125:
    c.eax = R32(c.edi + 0x48u);  // 00333125 mov eax, [edi+0x48]
    if (c.eax == 0) {  // 0033312A jnz 0x00333138
        Push(c, 0x82A988u);  // 0033312C push 0x82A988
        CallAt(c, 0x00333060, 0x00333136);  // 00333131 call 0x00333060
        c.edi = Pop(c);  // 00333136 pop edi
        return Ret(c);  // 00333137 ret
    }
    if (c.eax == 0x1u) {  // 0033313B jnz 0x00333149
        Push(c, 0x82A980u);  // 0033313D push 0x82A980
        CallAt(c, 0x00333060, 0x00333147);  // 00333142 call 0x00333060
        c.edi = Pop(c);  // 00333147 pop edi
        return Ret(c);  // 00333148 ret
    }
    Push(c, 0x82A974u);  // 00333149 push 0x82A974
    CallAt(c, 0x00333060, 0x00333153);  // 0033314E call 0x00333060
    c.edi = Pop(c);  // 00333153 pop edi
    return Ret(c);  // 00333154 ret
loc_00333155:
    Push(c, 0x82A96Cu);  // 00333155 push 0x82A96C
    CallAt(c, 0x00333060, 0x0033315F);  // 0033315A call 0x00333060
    c.edi = Pop(c);  // 0033315F pop edi
    return Ret(c);  // 00333160 ret
loc_00333161:
    c.ecx = R32(0x95F8F8u);  // 00333161 mov ecx, [0x0095F8F8]
    c.edx = R32(c.ecx);  // 00333167 mov edx, [ecx]
    Push(c, 0x13u);  // 00333169 push 0x13
    CallAt(c, R32(c.edx + 0xCu), 0x0033316E);  // 0033316B call [edx+0x0C]
loc_0033316E:
    c.edi = Pop(c);  // 0033316E pop edi
    return Ret(c);  // 0033316F ret
}

// FE_CreateMenus (00337050): the front end's menus (esi): the menu object (0xf8 bytes, FrontEndMenu_Construct) at +0x28, its first screen opened (method +0xc: 0 normally, 1 when 0x95ee09 is set; from the attract state 0x8dd1ce, 0 and that cleared; nothing when 0x95ee01) and the dialog manager (0x24 bytes, DialogMgr_Construct) at +0x30
void FE_CreateMenus(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xF8u);  // 00337050 push 0xF8
    CallAt(c, 0x00042C10, 0x0033705A);  // 00337055 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0033705A add esp, 0x04
    if (c.eax != 0) {  // 0033705F jz 0x0033706B
        Push(c, c.eax);  // 00337061 push eax
        CallAt(c, 0x00336AD0, 0x00337067);  // 00337062 call 0x00336AD0
        c.ecx = c.eax;  // 00337067 mov ecx, eax
        goto loc_0033706D;  // 00337069 jmp 0x0033706D
    }
    c.ecx = 0u;  // 0033706B xor ecx, ecx
loc_0033706D:
    SetLow8(c.eax, uint32_t(R8(0x95EE01u)));  // 0033706D mov al, byte ptr [0x0095EE01]
    ua = (c.eax & 0xFF);
    W32(c.esi + 0x28u, c.ecx);  // 00337074 mov [esi+0x28], ecx
    if (ua != 0) goto loc_003370AB;  // 00337077 jnz 0x003370AB
    SetLow8(c.eax, uint32_t(R8(0x8DD1CEu)));  // 00337079 mov al, byte ptr [0x008DD1CE]
    if ((c.eax & 0xFF) != 0) {  // 00337080 jz 0x00337092
        c.eax = R32(c.ecx);  // 00337082 mov eax, [ecx]
        Push(c, 0x0u);  // 00337084 push 0x00
        CallAt(c, R32(c.eax + 0xCu), 0x00337089);  // 00337086 call [eax+0x0C]
        W8(0x8DD1CEu, uint8_t(0x0u));  // 00337089 mov byte ptr [0x008DD1CE], 0x00
        goto loc_003370AB;  // 00337090 jmp 0x003370AB
    }
    SetLow8(c.eax, uint32_t(R8(0x95EE09u)));  // 00337092 mov al, byte ptr [0x0095EE09]
    if ((c.eax & 0xFF) == 0) {  // 00337099 jnz 0x003370A4
        c.edx = R32(c.ecx);  // 0033709B mov edx, [ecx]
        Push(c, 0x0u);  // 0033709D push 0x00
        CallAt(c, R32(c.edx + 0xCu), 0x003370A2);  // 0033709F call [edx+0x0C]
        goto loc_003370AB;  // 003370A2 jmp 0x003370AB
    }
    c.eax = R32(c.ecx);  // 003370A4 mov eax, [ecx]
    Push(c, 0x1u);  // 003370A6 push 0x01
    CallAt(c, R32(c.eax + 0xCu), 0x003370AB);  // 003370A8 call [eax+0x0C]
loc_003370AB:
    Push(c, 0x24u);  // 003370AB push 0x24
    CallAt(c, 0x00042C10, 0x003370B2);  // 003370AD call 0x00042C10
    c.esp = c.esp + 0x4u;  // 003370B2 add esp, 0x04
    if (c.eax != 0) {  // 003370B7 jz 0x003370C2
        CallAt(c, 0x00331CB0, 0x003370BE);  // 003370B9 call 0x00331CB0
        W32(c.esi + 0x30u, c.eax);  // 003370BE mov [esi+0x30], eax
        return Ret(c);  // 003370C1 ret
    }
    c.eax = 0u;  // 003370C2 xor eax, eax
    W32(c.esi + 0x30u, c.eax);  // 003370C4 mov [esi+0x30], eax
    return Ret(c);  // 003370C7 ret
}
}  // namespace decomp

DECOMP_FUNC(002FEFA0) { decomp::GScr_SetHudMode(ctx); }
DECOMP_FUNC(00316320) { decomp::Movie_Stop(ctx); }
DECOMP_FUNC(003330F0) { decomp::SpecialMaterialsMenu_HandleSelect(ctx); }
DECOMP_FUNC(00337050) { decomp::FE_CreateMenus(ctx); }

// ---- a3 round 8 ----
// Agent 3, round 8: game, client, Live, stream, front end and file functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n8.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// FE_BonusLevelLabel (00312BD0): sets a bonus level menu item's label and lock state
void FE_BonusLevelLabel(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x30u;  // 00312BD0 sub esp, 0x30
    Push(c, c.ebx);  // 00312BD3 push ebx
    Push(c, c.ebp);  // 00312BD4 push ebp
    c.eax = c.edi + 0x8Cu;  // 00312BD5 lea eax, [edi+0x8C]
    c.ebx = 0x95F9B0u;  // 00312BDB mov ebx, 0x95F9B0
    Push(c, c.esi);  // 00312BE0 push esi
    c.esi = 0u;  // 00312BE1 xor esi, esi
    W32(c.esp + 0xCu, 0x1u);  // 00312BE3 mov dword ptr [esp+0x0C], 0x01
    W32(c.esp + 0x14u, c.eax);  // 00312BEB mov [esp+0x14], eax
    W32(c.esp + 0x10u, c.ebx);  // 00312BEF mov [esp+0x10], ebx
    W32(c.esp + 0x18u, 0xDu);  // 00312BF3 mov dword ptr [esp+0x18], 0x0D
    goto loc_00312C01;  // 00312BFB jmp 0x00312C01
loc_00312BFD:
    c.ebx = R32(c.esp + 0x10u);  // 00312BFD mov ebx, [esp+0x10]
loc_00312C01:
    c.ecx = R32(c.edi + 0x4u);  // 00312C01 mov ecx, [edi+0x04]
    c.ecx = R32(c.esi + c.ecx * 1);  // 00312C04 mov ecx, [esi+ecx*1]
    c.edx = R32(c.ecx);  // 00312C07 mov edx, [ecx]
    Push(c, 0x0u);  // 00312C09 push 0x00
    CallAt(c, R32(c.edx + 0x20u), 0x00312C0E);  // 00312C0B call [edx+0x20]
    SetLow8(c.eax, uint32_t(R8(0x8DCE54u)));  // 00312C0E mov al, byte ptr [0x008DCE54]
    if ((c.eax & 0xFF) != 0) goto loc_00312C27;  // 00312C15 jnz 0x00312C27
    c.eax = R32(c.esp + 0xCu);  // 00312C17 mov eax, [esp+0x0C]
    if (int32_t(R32(0x8DCE44u)) > int32_t(c.eax)) goto loc_00312C27;  // 00312C21 jnle 0x00312C27
    c.ebx = 0u;  // 00312C23 xor ebx, ebx
    goto loc_00312C29;  // 00312C25 jmp 0x00312C29
loc_00312C27:
    c.ebx = R32(c.ebx);  // 00312C27 mov ebx, [ebx]
loc_00312C29:
    ua = c.ebx;
    c.ebp = R32(c.esi + 0x8DCED8u);  // 00312C2B mov ebp, [esi+0x8DCED8]
    if (ua == 0) {  // 00312C31 jnz 0x00312C40
        c.ecx = R32(c.edi + 0x4u);  // 00312C33 mov ecx, [edi+0x04]
        c.ecx = R32(c.esi + c.ecx * 1);  // 00312C36 mov ecx, [esi+ecx*1]
        c.edx = R32(c.ecx);  // 00312C39 mov edx, [ecx]
        Push(c, 0x1u);  // 00312C3B push 0x01
        CallAt(c, R32(c.edx + 0x20u), 0x00312C40);  // 00312C3D call [edx+0x20]
    }
    if (int32_t(c.ebx) <= int32_t(c.ebp)) goto loc_00312C4F;  // 00312C42 jle 0x00312C4F
    if (int32_t(c.ebp) <= 0) goto loc_00312C4F;  // 00312C46 jle 0x00312C4F
    c.eax = R32(c.esp + 0x14u);  // 00312C48 mov eax, [esp+0x14]
    c.ebp = c.ebp + 1u;  // 00312C4C inc ebp
    W32(c.eax, c.ebp);  // 00312C4D mov [eax], ebp
loc_00312C4F:
    c.ecx = R32(c.esp + 0xCu);  // 00312C4F mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00312C53 push ecx
    c.edx = c.esp + 0x20u;  // 00312C54 lea edx, [esp+0x20]
    Push(c, 0x82B3B0u);  // 00312C58 push 0x82B3B0
    Push(c, c.edx);  // 00312C5D push edx
    CallAt(c, 0x001EE901, 0x00312C63);  // 00312C5E call 0x001EE901
    c.eax = R32(c.edi + 0x4u);  // 00312C63 mov eax, [edi+0x04]
    c.ecx = R32(c.esi + c.eax * 1);  // 00312C66 mov ecx, [esi+eax*1]
    c.edx = R32(c.ecx);  // 00312C69 mov edx, [ecx]
    c.esp = c.esp + 0xCu;  // 00312C6B add esp, 0x0C
    c.eax = c.esp + 0x1Cu;  // 00312C6E lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00312C72 push eax
    CallAt(c, R32(c.edx + 0x30u), 0x00312C76);  // 00312C73 call [edx+0x30]
    c.ecx = R32(c.edi + 0x4u);  // 00312C76 mov ecx, [edi+0x04]
    c.ecx = R32(c.esi + c.ecx * 1);  // 00312C79 mov ecx, [esi+ecx*1]
    c.edx = R32(c.ecx);  // 00312C7C mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x24u), 0x00312C81);  // 00312C7E call [edx+0x24]
    if ((c.eax & 0xFF) == 0x1u) {  // 00312C83 jnz 0x00312C95
        c.eax = R32(c.edi + 0x4u);  // 00312C85 mov eax, [edi+0x04]
        c.ecx = R32(c.esi + c.eax * 1);  // 00312C88 mov ecx, [esi+eax*1]
        c.edx = R32(c.ecx);  // 00312C8B mov edx, [ecx]
        Push(c, 0x82BB8Cu);  // 00312C8D push 0x82BB8C
        CallAt(c, R32(c.edx + 0x30u), 0x00312C95);  // 00312C92 call [edx+0x30]
    }
    c.ebp = R32(c.esp + 0x10u);  // 00312C95 mov ebp, [esp+0x10]
    c.ebx = R32(c.esp + 0xCu);  // 00312C99 mov ebx, [esp+0x0C]
    c.ecx = R32(c.esp + 0x14u);  // 00312C9D mov ecx, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 00312CA1 mov eax, [esp+0x18]
    c.ebp = c.ebp + 0x48u;  // 00312CA5 add ebp, 0x48
    c.ebx = c.ebx + 1u;  // 00312CA8 inc ebx
    c.ecx = c.ecx + 0x4u;  // 00312CA9 add ecx, 0x04
    c.esi = c.esi + 0x4u;  // 00312CAC add esi, 0x04
    c.eax = c.eax - 1u;  // 00312CAF dec eax
    ua = c.eax;
    W32(c.esp + 0x10u, c.ebp);  // 00312CB0 mov [esp+0x10], ebp
    W32(c.esp + 0xCu, c.ebx);  // 00312CB4 mov [esp+0x0C], ebx
    W32(c.esp + 0x14u, c.ecx);  // 00312CB8 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.eax);  // 00312CBC mov [esp+0x18], eax
    if (ua != 0) goto loc_00312BFD;  // 00312CC0 jnz 0x00312BFD
    Push(c, c.edi);  // 00312CC6 push edi
    CallAt(c, 0x00312B40, 0x00312CCC);  // 00312CC7 call 0x00312B40
    LoadSS(c, 0, R32(0x83EB20u));  // 00312CCC movss xmm0, dword ptr [0x0083EB20]
    c.esi = Pop(c);  // 00312CD4 pop esi
    c.ebp = Pop(c);  // 00312CD5 pop ebp
    W32(c.edi + 0x40u, c.xmm[0].u[0]);  // 00312CD6 movss [edi+0x40], xmm0
    W8(c.edi + 0x44u, uint8_t(0x0u));  // 00312CDB mov byte ptr [edi+0x44], 0x00
    c.ebx = Pop(c);  // 00312CDF pop ebx
    c.esp = c.esp + 0x30u;  // 00312CE0 add esp, 0x30
    return Ret(c);  // 00312CE3 ret
}

// Movie_Load (00315F00): opens a movie file, starts the read and sets up stream memory
void Movie_Load(X86Context& c) {
    c.edx = R32(0x95F6F4u);  // 00315F00 mov edx, [0x0095F6F4]
    c.esp = c.esp - 0x24u;  // 00315F06 sub esp, 0x24
    Push(c, c.edi);  // 00315F09 push edi
    c.eax = c.esp + 0x4u;  // 00315F0A lea eax, [esp+0x04]
    Push(c, c.eax);  // 00315F0E push eax
    Push(c, c.ecx);  // 00315F0F push ecx
    Push(c, c.edx);  // 00315F10 push edx
    CallAt(c, 0x000C9D60, 0x00315F16);  // 00315F11 call 0x000C9D60
    c.esp = c.esp + 0xCu;  // 00315F16 add esp, 0x0C
    if (c.eax != 0xFFFFFFFFu) {  // 00315F1C jz 0x00315F37
        c.ecx = R32(c.esp + 0x4u);  // 00315F1E mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 00315F22 push ecx
        c.ecx = R32(0x95F454u);  // 00315F23 mov ecx, [0x0095F454]
        Push(c, 0x0u);  // 00315F29 push 0x00
        Push(c, 0x1u);  // 00315F2B push 0x01
        Push(c, c.eax);  // 00315F2D push eax
        CallAt(c, 0x000CBCE0, 0x00315F33);  // 00315F2E call 0x000CBCE0
        if (c.eax == 0) goto loc_00315F3E;  // 00315F35 jz 0x00315F3E
    }
    SetLow8(c.eax, 0u);  // 00315F37 xor al, al
    c.edi = Pop(c);  // 00315F39 pop edi
    c.esp = c.esp + 0x24u;  // 00315F3A add esp, 0x24
    return Ret(c);  // 00315F3D ret
loc_00315F3E:
    LoadSS(c, 0, R32(0x83ED78u));  // 00315F3E movss xmm0, dword ptr [0x0083ED78]
    c.esp = c.esp - 0x10u;  // 00315F46 sub esp, 0x10
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00315F49 movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 00315F4F mov eax, [esp+0x18]
    c.edx = c.esp;  // 00315F53 mov edx, esp
    W32(c.edx, c.eax);  // 00315F55 mov [edx], eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00315F57 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 00315F5D mov ecx, [esp+0x1C]
    W32(c.edx + 0x4u, c.ecx);  // 00315F61 mov [edx+0x04], ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00315F64 movss [esp+0x20], xmm0
    c.xmm[0] = X86Xmm{};  // 00315F6A xorps xmm0, xmm0
    c.eax = R32(c.esp + 0x20u);  // 00315F6D mov eax, [esp+0x20]
    W32(c.edx + 0x8u, c.eax);  // 00315F71 mov [edx+0x08], eax
    c.eax = R32(0x95F62Cu);  // 00315F74 mov eax, [0x0095F62C]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00315F79 movss [esp+0x24], xmm0
    c.ecx = R32(c.esp + 0x24u);  // 00315F7F mov ecx, [esp+0x24]
    W32(c.edx + 0xCu, c.ecx);  // 00315F83 mov [edx+0x0C], ecx
    c.edx = c.esp + 0x28u;  // 00315F86 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00315F8A push edx
    CallAt(c, 0x0028D5E0, 0x00315F90);  // 00315F8B call 0x0028D5E0
    c.ecx = R32(c.eax);  // 00315F90 mov ecx, [eax]
    W32(0x95FD18u, c.ecx);  // 00315F92 mov [0x0095FD18], ecx
    c.edx = R32(c.eax + 0x4u);  // 00315F98 mov edx, [eax+0x04]
    W32(0x95FD1Cu, c.edx);  // 00315F9B mov [0x0095FD1C], edx
    c.ecx = R32(c.eax + 0x8u);  // 00315FA1 mov ecx, [eax+0x08]
    W32(0x95FD20u, c.ecx);  // 00315FA4 mov [0x0095FD20], ecx
    c.edx = R32(c.eax + 0xCu);  // 00315FAA mov edx, [eax+0x0C]
    c.ecx = R32(0x95F62Cu);  // 00315FAD mov ecx, [0x0095F62C]
    Push(c, 0x0u);  // 00315FB3 push 0x00
    c.eax = c.esp + 0xCu;  // 00315FB5 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00315FB9 push eax
    Push(c, c.ecx);  // 00315FBA push ecx
    c.edi = 0x95FD18u;  // 00315FBB mov edi, 0x95FD18
    W32(0x95FD24u, c.edx);  // 00315FC0 mov [0x0095FD24], edx
    CallAt(c, 0x0028D390, 0x00315FCB);  // 00315FC6 call 0x0028D390
    c.ecx = R32(0x95F454u);  // 00315FCB mov ecx, [0x0095F454]
    c.edx = R32(c.esp + 0x8u);  // 00315FD1 mov edx, [esp+0x08]
    c.eax = R32(c.ecx + 0xCu);  // 00315FD5 mov eax, [ecx+0x0C]
    c.edi = R32(c.ecx + 0x10u);  // 00315FD8 mov edi, [ecx+0x10]
    c.eax = c.eax + c.edx;  // 00315FDB add eax, edx
    W32(c.ecx + 0x1Cu, c.eax);  // 00315FDD mov [ecx+0x1C], eax
    W32(c.ecx + 0x18u, c.edx);  // 00315FE0 mov [ecx+0x18], edx
    c.edx = R32(c.ecx + 0x14u);  // 00315FE3 mov edx, [ecx+0x14]
    c.eax = c.eax + c.edi;  // 00315FE6 add eax, edi
    W32(c.ecx + 0x20u, c.eax);  // 00315FE8 mov [ecx+0x20], eax
    c.eax = c.eax + c.edx;  // 00315FEB add eax, edx
    W32(c.ecx + 0x24u, c.eax);  // 00315FED mov [ecx+0x24], eax
    c.eax = c.eax + c.edx;  // 00315FF0 add eax, edx
    c.edx = c.edx + c.eax;  // 00315FF2 add edx, eax
    W32(c.ecx + 0x2Cu, c.edx);  // 00315FF4 mov [ecx+0x2C], edx
    c.edx = R32(c.ecx);  // 00315FF7 mov edx, [ecx]
    W32(c.ecx + 0x28u, c.eax);  // 00315FF9 mov [ecx+0x28], eax
    CallAt(c, R32(c.edx + 0x4u), 0x00315FFF);  // 00315FFC call [edx+0x04]
    SetLow8(c.eax, 0x1u);  // 00315FFF mov al, 0x01
    c.edi = Pop(c);  // 00316001 pop edi
    c.esp = c.esp + 0x24u;  // 00316002 add esp, 0x24
    return Ret(c);  // 00316005 ret
}

// FE_ShowUnsavedLoadConfirm (00338610): the unsaved-load confirm dialog (eax the menu; when its +0x4c is 1 the storage check 0x334b10 instead): MEM_UNSAVED_LOAD_CONFIRM shown (UI_ShowDialog) with MEM_DIALOG_YES (0x13300) and MEM_DIALOG_NO (0x338520) buttons added to the dialog's page, its first item selected and the buttons laid out
void FE_ShowUnsavedLoadConfirm(X86Context& c) {
    uint32_t ua = 0;
    if (R32(c.eax + 0x4Cu) == 0x1u) {  // 00338614 jnz 0x0033861B
        return Jump(c, 0x00334B10);  // 00338616 jmp 0x00334B10
    }
    c.ecx = R32(0x95F900u);  // 0033861B mov ecx, [0x0095F900]
    Push(c, c.esi);  // 00338621 push esi
    Push(c, c.edi);  // 00338622 push edi
    Push(c, 0x1u);  // 00338623 push 0x01
    Push(c, 0x82DFEBu);  // 00338625 push 0x82DFEB
    Push(c, 0x0u);  // 0033862A push 0x00
    Push(c, 0x0u);  // 0033862C push 0x00
    Push(c, c.ecx);  // 0033862E push ecx
    c.eax = 0x82AE50u;  // 0033862F mov eax, 0x82AE50
    CallAt(c, 0x003319E0, 0x00338639);  // 00338634 call 0x003319E0
    c.eax = R32(0x95F900u);  // 00338639 mov eax, [0x0095F900]
    c.esi = R32(c.eax + 0xCu);  // 0033863E mov esi, [eax+0x0C]
    c.eax = R32(c.eax + 0x4u);  // 00338641 mov eax, [eax+0x04]
    c.edx = 0u;  // 00338644 xor edx, edx
    SetLow8(c.edx, (c.esi != 0) ? 1u : 0u);  // 00338648 setnz dl
    Push(c, 0x82C8B8u);  // 0033864B push 0x82C8B8
    c.esi = R32(c.eax + c.edx * 4);  // 00338650 mov esi, [eax+edx*4]
    c.ecx = R32(c.esi + 0x34u);  // 00338653 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 00338656 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 00338659 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 0033865C mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x30u), 0x00338661);  // 0033865E call [eax+0x30]
    c.ecx = R32(c.esi + 0x34u);  // 00338661 mov ecx, [esi+0x34]
    W32(c.esi + c.ecx * 4 + 0x38u, 0x13300u);  // 00338664 mov dword ptr [esi+ecx*4+0x38], 0x13300
    c.edx = R32(c.esi + 0x34u);  // 0033866C mov edx, [esi+0x34]
    c.eax = R32(c.esi + 0x4u);  // 0033866F mov eax, [esi+0x04]
    c.ecx = R32(c.eax + c.edx * 4);  // 00338672 mov ecx, [eax+edx*4]
    c.edx = R32(c.ecx);  // 00338675 mov edx, [ecx]
    Push(c, 0x0u);  // 00338677 push 0x00
    CallAt(c, R32(c.edx + 0x20u), 0x0033867C);  // 00338679 call [edx+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 0033867C inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 0033867F mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 00338684 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 00338687 xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 0033868B mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0033868E setnz cl
    Push(c, 0x82C8A8u);  // 00338691 push 0x82C8A8
    c.esi = R32(c.edx + c.ecx * 4);  // 00338696 mov esi, [edx+ecx*4]
    c.eax = R32(c.esi + 0x34u);  // 00338699 mov eax, [esi+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 0033869C mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + c.eax * 4);  // 0033869F mov ecx, [ecx+eax*4]
    c.edx = R32(c.ecx);  // 003386A2 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x003386A7);  // 003386A4 call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 003386A7 mov eax, [esi+0x34]
    W32(c.esi + c.eax * 4 + 0x38u, 0x338520u);  // 003386AA mov dword ptr [esi+eax*4+0x38], 0x338520
    c.ecx = R32(c.esi + 0x34u);  // 003386B2 mov ecx, [esi+0x34]
    c.edx = R32(c.esi + 0x4u);  // 003386B5 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.ecx * 4);  // 003386B8 mov ecx, [edx+ecx*4]
    c.eax = R32(c.ecx);  // 003386BB mov eax, [ecx]
    Push(c, 0x0u);  // 003386BD push 0x00
    CallAt(c, R32(c.eax + 0x20u), 0x003386C2);  // 003386BF call [eax+0x20]
    W32(c.esi + 0x34u, R32(c.esi + 0x34u) + 1u);  // 003386C2 inc [esi+0x34]
    c.eax = R32(0x95F900u);  // 003386C5 mov eax, [0x0095F900]
    c.esi = R32(c.eax + 0xCu);  // 003386CA mov esi, [eax+0x0C]
    c.edx = R32(c.eax + 0x4u);  // 003386CD mov edx, [eax+0x04]
    c.ecx = 0u;  // 003386D0 xor ecx, ecx
    SetLow8(c.ecx, (c.esi != 0) ? 1u : 0u);  // 003386D4 setnz cl
    c.eax = R32(c.edx + c.ecx * 4);  // 003386D7 mov eax, [edx+ecx*4]
    W16(c.eax + 0x22u, uint16_t(0x1u));  // 003386DA mov word ptr [eax+0x22], 0x01
    W8(c.eax + 0x5Au, uint8_t(0x1u));  // 003386E0 mov byte ptr [eax+0x5A], 0x01
    c.eax = R32(0x95F900u);  // 003386E4 mov eax, [0x0095F900]
    c.edx = R32(c.eax + 0xCu);  // 003386E9 mov edx, [eax+0x0C]
    c.ecx = 0u;  // 003386EC xor ecx, ecx
    ua = c.edx;
    c.edx = R32(c.eax + 0x4u);  // 003386F0 mov edx, [eax+0x04]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 003386F3 setnz cl
    SetLow8(c.eax, 0x1u);  // 003386F6 mov al, 0x01
    c.edi = R32(c.edx + c.ecx * 4);  // 003386F8 mov edi, [edx+ecx*4]
    CallAt(c, 0x0031F4B0, 0x00338700);  // 003386FB call 0x0031F4B0
    c.edi = Pop(c);  // 00338700 pop edi
    c.esi = Pop(c);  // 00338701 pop esi
    return Ret(c);  // 00338702 ret
}
}  // namespace decomp

DECOMP_FUNC(00312BD0) { decomp::FE_BonusLevelLabel(ctx); }
DECOMP_FUNC(00315F00) { decomp::Movie_Load(ctx); }
DECOMP_FUNC(00338610) { decomp::FE_ShowUnsavedLoadConfirm(ctx); }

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

// BonusVehiclesMenu_UpdateUnlocks (0031BC50): works out which bonus vehicles are unlocked from the mission stats
void BonusVehiclesMenu_UpdateUnlocks(X86Context& c) {
    c.esp = c.esp - 0x48u;  // 0031BC50 sub esp, 0x48
    Push(c, c.esi);  // 0031BC53 push esi
    c.esi = c.eax;  // 0031BC54 mov esi, eax
    c.eax = c.esp + 0x4u;  // 0031BC56 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0031BC5A push eax
    Push(c, 0x95F924u);  // 0031BC5B push 0x95F924
    CallAt(c, 0x00312E30, 0x0031BC65);  // 0031BC60 call 0x00312E30
    if (c.edi != 0x1u) goto loc_0031BD12;  // 0031BC68 jnz 0x0031BD12
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031BC6E movsx eax, word ptr [esi+0x22]
    if (c.eax > 0x5u) goto loc_0031BDCC;  // 0031BC75 jnbe 0x0031BDCC
    switch (R32(c.eax * 4 + 0x31BE44u)) {  // 0031BC7B jmp [eax*4+0x31BE44]
    case 0x31BC82u: goto loc_0031BC82;
    case 0x31BC98u: goto loc_0031BC98;
    case 0x31BCE0u: goto loc_0031BCE0;
    case 0x31BCCAu: goto loc_0031BCCA;
    case 0x31BCAEu: goto loc_0031BCAE;
    case 0x31BCF6u: goto loc_0031BCF6;
    default: return Jump(c, R32(c.eax * 4 + 0x31BE44u));
    }
loc_0031BC82:
    c.eax = R32(c.esi + 0x70u);  // 0031BC82 mov eax, [esi+0x70]
    if (int32_t(R32(c.esp + 0x2Cu)) <= int32_t(c.eax)) goto loc_0031BDCC;  // 0031BC89 jle 0x0031BDCC
    c.eax = c.eax + 1u;  // 0031BC8F inc eax
    W32(c.esi + 0x70u, c.eax);  // 0031BC90 mov [esi+0x70], eax
    goto loc_0031BDCC;  // 0031BC93 jmp 0x0031BDCC
loc_0031BC98:
    c.eax = R32(c.esi + 0x74u);  // 0031BC98 mov eax, [esi+0x74]
    if (int32_t(R32(c.esp + 0x30u)) <= int32_t(c.eax)) goto loc_0031BDCC;  // 0031BC9F jle 0x0031BDCC
    c.eax = c.eax + 1u;  // 0031BCA5 inc eax
    W32(c.esi + 0x74u, c.eax);  // 0031BCA6 mov [esi+0x74], eax
    goto loc_0031BDCC;  // 0031BCA9 jmp 0x0031BDCC
loc_0031BCAE:
    c.eax = R32(c.esi + 0x80u);  // 0031BCAE mov eax, [esi+0x80]
    if (int32_t(R32(c.esp + 0x3Cu)) <= int32_t(c.eax)) goto loc_0031BDCC;  // 0031BCB8 jle 0x0031BDCC
    c.eax = c.eax + 1u;  // 0031BCBE inc eax
    W32(c.esi + 0x80u, c.eax);  // 0031BCBF mov [esi+0x80], eax
    goto loc_0031BDCC;  // 0031BCC5 jmp 0x0031BDCC
loc_0031BCCA:
    c.eax = R32(c.esi + 0x7Cu);  // 0031BCCA mov eax, [esi+0x7C]
    if (int32_t(R32(c.esp + 0x38u)) <= int32_t(c.eax)) goto loc_0031BDCC;  // 0031BCD1 jle 0x0031BDCC
    c.eax = c.eax + 1u;  // 0031BCD7 inc eax
    W32(c.esi + 0x7Cu, c.eax);  // 0031BCD8 mov [esi+0x7C], eax
    goto loc_0031BDCC;  // 0031BCDB jmp 0x0031BDCC
loc_0031BCE0:
    c.eax = R32(c.esi + 0x78u);  // 0031BCE0 mov eax, [esi+0x78]
    if (int32_t(R32(c.esp + 0x34u)) <= int32_t(c.eax)) goto loc_0031BDCC;  // 0031BCE7 jle 0x0031BDCC
    c.eax = c.eax + 1u;  // 0031BCED inc eax
    W32(c.esi + 0x78u, c.eax);  // 0031BCEE mov [esi+0x78], eax
    goto loc_0031BDCC;  // 0031BCF1 jmp 0x0031BDCC
loc_0031BCF6:
    c.eax = R32(c.esi + 0x84u);  // 0031BCF6 mov eax, [esi+0x84]
    if (int32_t(R32(c.esp + 0x40u)) <= int32_t(c.eax)) goto loc_0031BDCC;  // 0031BD00 jle 0x0031BDCC
    c.eax = c.eax + 1u;  // 0031BD06 inc eax
    W32(c.esi + 0x84u, c.eax);  // 0031BD07 mov [esi+0x84], eax
    goto loc_0031BDCC;  // 0031BD0D jmp 0x0031BDCC
loc_0031BD12:
    if (c.edi != 0x2u) goto loc_0031BDB9;  // 0031BD15 jnz 0x0031BDB9
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031BD1B movsx eax, word ptr [esi+0x22]
    if (c.eax > 0x5u) goto loc_0031BE3E;  // 0031BD22 jnbe 0x0031BE3E
    switch (R32(c.eax * 4 + 0x31BE5Cu)) {  // 0031BD28 jmp [eax*4+0x31BE5C]
    case 0x31BD2Fu: goto loc_0031BD2F;
    case 0x31BD44u: goto loc_0031BD44;
    case 0x31BD89u: goto loc_0031BD89;
    case 0x31BD74u: goto loc_0031BD74;
    case 0x31BD59u: goto loc_0031BD59;
    case 0x31BD9Eu: goto loc_0031BD9E;
    default: return Jump(c, R32(c.eax * 4 + 0x31BE5Cu));
    }
loc_0031BD2F:
    c.eax = R32(c.esi + 0x70u);  // 0031BD2F mov eax, [esi+0x70]
    if (int32_t(c.eax) <= int32_t(0x1u)) goto loc_0031BE3E;  // 0031BD35 jle 0x0031BE3E
    c.eax = c.eax - 1u;  // 0031BD3B dec eax
    W32(c.esi + 0x70u, c.eax);  // 0031BD3C mov [esi+0x70], eax
    c.esi = Pop(c);  // 0031BD3F pop esi
    c.esp = c.esp + 0x48u;  // 0031BD40 add esp, 0x48
    return Ret(c);  // 0031BD43 ret
loc_0031BD44:
    c.eax = R32(c.esi + 0x74u);  // 0031BD44 mov eax, [esi+0x74]
    if (int32_t(c.eax) <= int32_t(0x1u)) goto loc_0031BE3E;  // 0031BD4A jle 0x0031BE3E
    c.eax = c.eax - 1u;  // 0031BD50 dec eax
    W32(c.esi + 0x74u, c.eax);  // 0031BD51 mov [esi+0x74], eax
    c.esi = Pop(c);  // 0031BD54 pop esi
    c.esp = c.esp + 0x48u;  // 0031BD55 add esp, 0x48
    return Ret(c);  // 0031BD58 ret
loc_0031BD59:
    c.eax = R32(c.esi + 0x80u);  // 0031BD59 mov eax, [esi+0x80]
    if (int32_t(c.eax) <= int32_t(0x1u)) goto loc_0031BE3E;  // 0031BD62 jle 0x0031BE3E
    c.eax = c.eax - 1u;  // 0031BD68 dec eax
    W32(c.esi + 0x80u, c.eax);  // 0031BD69 mov [esi+0x80], eax
    c.esi = Pop(c);  // 0031BD6F pop esi
    c.esp = c.esp + 0x48u;  // 0031BD70 add esp, 0x48
    return Ret(c);  // 0031BD73 ret
loc_0031BD74:
    c.eax = R32(c.esi + 0x7Cu);  // 0031BD74 mov eax, [esi+0x7C]
    if (int32_t(c.eax) <= int32_t(0x1u)) goto loc_0031BE3E;  // 0031BD7A jle 0x0031BE3E
    c.eax = c.eax - 1u;  // 0031BD80 dec eax
    W32(c.esi + 0x7Cu, c.eax);  // 0031BD81 mov [esi+0x7C], eax
    c.esi = Pop(c);  // 0031BD84 pop esi
    c.esp = c.esp + 0x48u;  // 0031BD85 add esp, 0x48
    return Ret(c);  // 0031BD88 ret
loc_0031BD89:
    c.eax = R32(c.esi + 0x78u);  // 0031BD89 mov eax, [esi+0x78]
    if (int32_t(c.eax) <= int32_t(0x1u)) goto loc_0031BE3E;  // 0031BD8F jle 0x0031BE3E
    c.eax = c.eax - 1u;  // 0031BD95 dec eax
    W32(c.esi + 0x78u, c.eax);  // 0031BD96 mov [esi+0x78], eax
    c.esi = Pop(c);  // 0031BD99 pop esi
    c.esp = c.esp + 0x48u;  // 0031BD9A add esp, 0x48
    return Ret(c);  // 0031BD9D ret
loc_0031BD9E:
    c.eax = R32(c.esi + 0x84u);  // 0031BD9E mov eax, [esi+0x84]
    if (int32_t(c.eax) <= int32_t(0x1u)) goto loc_0031BE3E;  // 0031BDA7 jle 0x0031BE3E
    c.eax = c.eax - 1u;  // 0031BDAD dec eax
    W32(c.esi + 0x84u, c.eax);  // 0031BDAE mov [esi+0x84], eax
    c.esi = Pop(c);  // 0031BDB4 pop esi
    c.esp = c.esp + 0x48u;  // 0031BDB5 add esp, 0x48
    return Ret(c);  // 0031BDB8 ret
loc_0031BDB9:
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031BDB9 movsx ecx, word ptr [esi+0x22]
    c.eax = c.esi + c.ecx * 4 + 0x70u;  // 0031BDBD lea eax, [esi+ecx*4+0x70]
    if (R32(c.eax) != 0x0u) goto loc_0031BDCC;  // 0031BDC4 jnz 0x0031BDCC
    W32(c.eax, 0x1u);  // 0031BDC6 mov dword ptr [eax], 0x01
loc_0031BDCC:
    c.ecx = R32(0x8DCEB8u);  // 0031BDCC mov ecx, [0x008DCEB8]
    c.eax = R32(c.esi + 0x70u);  // 0031BDD2 mov eax, [esi+0x70]
    if (int32_t(c.ecx) < int32_t(c.eax)) {  // 0031BDD7 jnl 0x0031BDDE
        W32(0x8DCEB8u, c.eax);  // 0031BDD9 mov [0x008DCEB8], eax
    }
    c.ecx = R32(0x8DCEBCu);  // 0031BDDE mov ecx, [0x008DCEBC]
    c.eax = R32(c.esi + 0x74u);  // 0031BDE4 mov eax, [esi+0x74]
    if (int32_t(c.ecx) < int32_t(c.eax)) {  // 0031BDE9 jnl 0x0031BDF0
        W32(0x8DCEBCu, c.eax);  // 0031BDEB mov [0x008DCEBC], eax
    }
    c.ecx = R32(0x8DCEC0u);  // 0031BDF0 mov ecx, [0x008DCEC0]
    c.eax = R32(c.esi + 0x80u);  // 0031BDF6 mov eax, [esi+0x80]
    if (int32_t(c.ecx) < int32_t(c.eax)) {  // 0031BDFE jnl 0x0031BE05
        W32(0x8DCEC0u, c.eax);  // 0031BE00 mov [0x008DCEC0], eax
    }
    c.ecx = R32(0x8DCEC4u);  // 0031BE05 mov ecx, [0x008DCEC4]
    c.eax = R32(c.esi + 0x7Cu);  // 0031BE0B mov eax, [esi+0x7C]
    if (int32_t(c.ecx) < int32_t(c.eax)) {  // 0031BE10 jnl 0x0031BE17
        W32(0x8DCEC4u, c.eax);  // 0031BE12 mov [0x008DCEC4], eax
    }
    c.ecx = R32(0x8DCEC8u);  // 0031BE17 mov ecx, [0x008DCEC8]
    c.eax = R32(c.esi + 0x78u);  // 0031BE1D mov eax, [esi+0x78]
    if (int32_t(c.ecx) < int32_t(c.eax)) {  // 0031BE22 jnl 0x0031BE29
        W32(0x8DCEC8u, c.eax);  // 0031BE24 mov [0x008DCEC8], eax
    }
    c.eax = R32(0x8DCECCu);  // 0031BE29 mov eax, [0x008DCECC]
    c.esi = R32(c.esi + 0x84u);  // 0031BE2E mov esi, [esi+0x84]
    if (int32_t(c.eax) >= int32_t(c.esi)) goto loc_0031BE3E;  // 0031BE36 jnl 0x0031BE3E
    W32(0x8DCECCu, c.esi);  // 0031BE38 mov [0x008DCECC], esi
loc_0031BE3E:
    c.esi = Pop(c);  // 0031BE3E pop esi
    c.esp = c.esp + 0x48u;  // 0031BE3F add esp, 0x48
    return Ret(c);  // 0031BE42 ret
}

// FE_BonusVehicleLoadImage (0031BF70): loads the image of a bonus vehicle
void FE_BonusVehicleLoadImage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x40u;  // 0031BF70 sub esp, 0x40
    Push(c, c.ebx);  // 0031BF73 push ebx
    Push(c, c.esi);  // 0031BF74 push esi
    c.esi = c.eax;  // 0031BF75 mov esi, eax
    c.eax = R32(c.esi + 0x90u);  // 0031BF77 mov eax, [esi+0x90]
    if (c.eax != 0) {  // 0031BF7F jz 0x0031BF86
        CallAt(c, 0x0030DB00, 0x0031BF86);  // 0031BF81 call 0x0030DB00
    }
    CallAt(c, 0x0031BE80, 0x0031BF8B);  // 0031BF86 call 0x0031BE80
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 0031BF8B movsx ecx, word ptr [esi+0x22]
    c.eax = c.ecx + 0x1u;  // 0031BF8F lea eax, [ecx+0x01]
    if (c.eax != 0x1u) goto loc_0031BFAE;  // 0031BF95 jnz 0x0031BFAE
    if (int32_t(R32(c.esi + c.ecx * 4 + 0x70u)) <= int32_t(0xDu)) {  // 0031BF9C jnle 0x0031BFA2
        c.edx = c.eax;  // 0031BF9E mov edx, eax
        goto loc_0031BFB9;  // 0031BFA0 jmp 0x0031BFB9
    }
    if (c.eax != 0x1u) goto loc_0031BFAE;  // 0031BFA5 jnz 0x0031BFAE
    c.edx = 0x2u;  // 0031BFA7 mov edx, 0x02
    goto loc_0031BFB9;  // 0031BFAC jmp 0x0031BFB9
loc_0031BFAE:
    c.edx = 0u;  // 0031BFAE xor edx, edx
    SetLow8(c.edx, (c.eax != 0x2u) ? 1u : 0u);  // 0031BFB3 setnz dl
    c.edx = c.edx + 0x3u;  // 0031BFB6 add edx, 0x03
loc_0031BFB9:
    c.ecx = R32(c.esi + c.ecx * 4 + 0x70u);  // 0031BFB9 mov ecx, [esi+ecx*4+0x70]
    SetLow8(c.ebx, uint32_t(R8(c.esi + 0x88u)));  // 0031BFBD mov bl, byte ptr [esi+0x88]
    ua = (c.ebx & 0xFF);
    Push(c, c.ecx);  // 0031BFC5 push ecx
    Push(c, c.eax);  // 0031BFC6 push eax
    Push(c, c.edx);  // 0031BFC7 push edx
    c.edx = c.esp + 0x14u;  // 0031BFC8 lea edx, [esp+0x14]
    if (ua != 0) {  // 0031BFCC jz 0x0031BFD5
        Push(c, 0x82B430u);  // 0031BFCE push 0x82B430
        goto loc_0031BFDA;  // 0031BFD3 jmp 0x0031BFDA
    }
    Push(c, 0x82B414u);  // 0031BFD5 push 0x82B414
loc_0031BFDA:
    Push(c, c.edx);  // 0031BFDA push edx
    CallAt(c, 0x001EE901, 0x0031BFE0);  // 0031BFDB call 0x001EE901
    c.ecx = R32(0x95F6F4u);  // 0031BFE0 mov ecx, [0x0095F6F4]
    c.esp = c.esp + 0x14u;  // 0031BFE6 add esp, 0x14
    c.eax = c.esp + 0x8u;  // 0031BFE9 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0031BFED push eax
    Push(c, c.ecx);  // 0031BFEE push ecx
    CallAt(c, 0x000C9D40, 0x0031BFF4);  // 0031BFEF call 0x000C9D40
    c.esp = c.esp + 0x8u;  // 0031BFF4 add esp, 0x08
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esi + 0x8Cu, c.eax);  // 0031BFFA mov [esi+0x8C], eax
    if (ua == ub) goto loc_0031C0D1;  // 0031C000 jz 0x0031C0D1
    Push(c, c.edi);  // 0031C006 push edi
    Push(c, c.eax);  // 0031C007 push eax
    CallAt(c, 0x000C9D10, 0x0031C00D);  // 0031C008 call 0x000C9D10
    c.ebx = c.eax;  // 0031C00D mov ebx, eax
    Push(c, 0x30000u);  // 0031C00F push 0x30000
    c.edi = c.ebx + 0x7FFFu;  // 0031C014 lea edi, [ebx+0x7FFF]
    c.edi = c.edi & 0xFFFF8000u;  // 0031C01A and edi, 0xFFFF8000
    Push(c, 0x80u);  // 0031C020 push 0x80
    Push(c, c.edi);  // 0031C025 push edi
    CallAt(c, 0x00093950, 0x0031C02B);  // 0031C026 call 0x00093950
    c.edx = R32(c.esi + 0x8Cu);  // 0031C02B mov edx, [esi+0x8C]
    Push(c, c.edi);  // 0031C031 push edi
    Push(c, c.eax);  // 0031C032 push eax
    Push(c, 0x0u);  // 0031C033 push 0x00
    Push(c, c.edx);  // 0031C035 push edx
    W32(c.esi + 0x90u, c.eax);  // 0031C036 mov [esi+0x90], eax
    CallAt(c, 0x000CAFF0, 0x0031C041);  // 0031C03C call 0x000CAFF0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x88u)));  // 0031C041 mov al, byte ptr [esi+0x88]
    c.esp = c.esp + 0x20u;  // 0031C047 add esp, 0x20
    ua = (c.eax & 0xFF);
    c.edi = Pop(c);  // 0031C04C pop edi
    c.ecx = c.esp + 0x28u;  // 0031C04D lea ecx, [esp+0x28]
    if (ua != 0) {  // 0031C051 jz 0x0031C06E
        Push(c, 0x82B404u);  // 0031C053 push 0x82B404
        CallAt(c, 0x00011060, 0x0031C05D);  // 0031C058 call 0x00011060
        c.eax = R32(c.esi + 0x90u);  // 0031C05D mov eax, [esi+0x90]
        Push(c, c.ebx);  // 0031C063 push ebx
        Push(c, c.eax);  // 0031C064 push eax
        Push(c, 0x0u);  // 0031C065 push 0x00
        c.ecx = c.esp + 0x34u;  // 0031C067 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 0031C06B push ecx
        goto loc_0031C087;  // 0031C06C jmp 0x0031C087
    }
    Push(c, 0x82B3F8u);  // 0031C06E push 0x82B3F8
    CallAt(c, 0x00011060, 0x0031C078);  // 0031C073 call 0x00011060
    c.edx = R32(c.esi + 0x90u);  // 0031C078 mov edx, [esi+0x90]
    Push(c, c.ebx);  // 0031C07E push ebx
    Push(c, c.edx);  // 0031C07F push edx
    Push(c, 0x0u);  // 0031C080 push 0x00
    c.eax = c.esp + 0x34u;  // 0031C082 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0031C086 push eax
loc_0031C087:
    CallAt(c, 0x000635A0, 0x0031C08C);  // 0031C087 call 0x000635A0
    W32(c.esi + 0x94u, c.eax);  // 0031C08C mov [esi+0x94], eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x88u)));  // 0031C092 mov al, byte ptr [esi+0x88]
    c.esp = c.esp + 0x10u;  // 0031C098 add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 0031C09D jz 0x0031C0BB
        c.ecx = R32(c.esi + 0x94u);  // 0031C09F mov ecx, [esi+0x94]
        Push(c, c.ecx);  // 0031C0A5 push ecx
        c.esi = c.esi + 0xFCu;  // 0031C0A6 add esi, 0xFC
        Push(c, c.esi);  // 0031C0AC push esi
        CallAt(c, 0x0005DE20, 0x0031C0B2);  // 0031C0AD call 0x0005DE20
        c.esp = c.esp + 0x8u;  // 0031C0B2 add esp, 0x08
        c.esi = Pop(c);  // 0031C0B5 pop esi
        c.ebx = Pop(c);  // 0031C0B6 pop ebx
        c.esp = c.esp + 0x40u;  // 0031C0B7 add esp, 0x40
        return Ret(c);  // 0031C0BA ret
    }
    c.edx = R32(c.esi + 0x94u);  // 0031C0BB mov edx, [esi+0x94]
    Push(c, c.edx);  // 0031C0C1 push edx
    c.esi = c.esi + 0x98u;  // 0031C0C2 add esi, 0x98
    Push(c, c.esi);  // 0031C0C8 push esi
    CallAt(c, 0x0005DE20, 0x0031C0CE);  // 0031C0C9 call 0x0005DE20
    c.esp = c.esp + 0x8u;  // 0031C0CE add esp, 0x08
loc_0031C0D1:
    c.esi = Pop(c);  // 0031C0D1 pop esi
    c.ebx = Pop(c);  // 0031C0D2 pop ebx
    c.esp = c.esp + 0x40u;  // 0031C0D3 add esp, 0x40
    return Ret(c);  // 0031C0D6 ret
}
}  // namespace decomp

DECOMP_FUNC(0031BC50) { decomp::BonusVehiclesMenu_UpdateUnlocks(ctx); }
DECOMP_FUNC(0031BF70) { decomp::FE_BonusVehicleLoadImage(ctx); }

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

// CL_CgameSystemCalls (002AC200): the cgame system call dispatcher
void CL_CgameSystemCalls(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002AC200 mov eax, [esp+0x04]
    c.edx = R32(c.eax);  // 002AC204 mov edx, [eax]
    c.ecx = c.edx - 0x2Eu;  // 002AC206 lea ecx, [edx-0x2E]
    if (c.ecx > 0x26u) goto loc_002AC36B;  // 002AC20C jnbe 0x002AC36B
    c.ecx = uint32_t(R8(c.ecx + 0x2AC3B4u));  // 002AC212 movzx ecx, byte ptr [ecx+0x2AC3B4]
    switch (R32(c.ecx * 4 + 0x2AC380u)) {  // 002AC219 jmp [ecx*4+0x2AC380]
    case 0x2AC220u: goto loc_002AC220;
    case 0x2AC244u: goto loc_002AC244;
    case 0x2AC260u: goto loc_002AC260;
    case 0x2AC272u: goto loc_002AC272;
    case 0x2AC2A2u: goto loc_002AC2A2;
    case 0x2AC2DAu: goto loc_002AC2DA;
    case 0x2AC2E3u: goto loc_002AC2E3;
    case 0x2AC2FBu: goto loc_002AC2FB;
    case 0x2AC31Bu: goto loc_002AC31B;
    case 0x2AC32Bu: goto loc_002AC32B;
    case 0x2AC33Bu: goto loc_002AC33B;
    case 0x2AC232u: goto loc_002AC232;
    case 0x2AC36Bu: goto loc_002AC36B;
    default: return Jump(c, R32(c.ecx * 4 + 0x2AC380u));
    }
loc_002AC220:
    c.edx = R32(c.eax + 0x8u);  // 002AC220 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0x4u);  // 002AC223 mov eax, [eax+0x04]
    Push(c, c.edx);  // 002AC226 push edx
    Push(c, c.eax);  // 002AC227 push eax
    CallAt(c, R32(0x9284F4u), 0x002AC22E);  // 002AC228 call [0x009284F4]
    c.esp = c.esp + 0x8u;  // 002AC22E add esp, 0x08
    return Ret(c);  // 002AC231 ret
loc_002AC232:
    c.ecx = R32(c.eax + 0x8u);  // 002AC232 mov ecx, [eax+0x08]
    c.edx = R32(c.eax + 0x4u);  // 002AC235 mov edx, [eax+0x04]
    Push(c, c.ecx);  // 002AC238 push ecx
    Push(c, c.edx);  // 002AC239 push edx
    CallAt(c, R32(0x9284F8u), 0x002AC240);  // 002AC23A call [0x009284F8]
    c.esp = c.esp + 0x8u;  // 002AC240 add esp, 0x08
    return Ret(c);  // 002AC243 ret
loc_002AC244:
    c.ecx = R32(c.eax + 0x10u);  // 002AC244 mov ecx, [eax+0x10]
    c.edx = R32(c.eax + 0xCu);  // 002AC247 mov edx, [eax+0x0C]
    Push(c, c.ecx);  // 002AC24A push ecx
    c.ecx = R32(c.eax + 0x8u);  // 002AC24B mov ecx, [eax+0x08]
    Push(c, 0x0u);  // 002AC24E push 0x00
    Push(c, c.edx);  // 002AC250 push edx
    c.edx = R32(c.eax + 0x4u);  // 002AC251 mov edx, [eax+0x04]
    Push(c, c.ecx);  // 002AC254 push ecx
    Push(c, c.edx);  // 002AC255 push edx
    CallAt(c, R32(0x928570u), 0x002AC25C);  // 002AC256 call [0x00928570]
    c.esp = c.esp + 0x14u;  // 002AC25C add esp, 0x14
    return Ret(c);  // 002AC25F ret
loc_002AC260:
    c.ecx = R32(c.eax + 0x8u);  // 002AC260 mov ecx, [eax+0x08]
    c.edx = R32(c.eax + 0x4u);  // 002AC263 mov edx, [eax+0x04]
    Push(c, c.ecx);  // 002AC266 push ecx
    Push(c, c.edx);  // 002AC267 push edx
    CallAt(c, R32(0x928574u), 0x002AC26E);  // 002AC268 call [0x00928574]
    c.esp = c.esp + 0x8u;  // 002AC26E add esp, 0x08
    return Ret(c);  // 002AC271 ret
loc_002AC272:
    c.ecx = R32(c.eax + 0x24u);  // 002AC272 mov ecx, [eax+0x24]
    c.edx = R32(c.eax + 0x20u);  // 002AC275 mov edx, [eax+0x20]
    Push(c, c.ecx);  // 002AC278 push ecx
    c.ecx = R32(c.eax + 0x1Cu);  // 002AC279 mov ecx, [eax+0x1C]
    Push(c, c.edx);  // 002AC27C push edx
    c.edx = R32(c.eax + 0x18u);  // 002AC27D mov edx, [eax+0x18]
    Push(c, c.ecx);  // 002AC280 push ecx
    c.ecx = R32(c.eax + 0x14u);  // 002AC281 mov ecx, [eax+0x14]
    Push(c, c.edx);  // 002AC284 push edx
    c.edx = R32(c.eax + 0x10u);  // 002AC285 mov edx, [eax+0x10]
    Push(c, c.ecx);  // 002AC288 push ecx
    c.ecx = R32(c.eax + 0xCu);  // 002AC289 mov ecx, [eax+0x0C]
    Push(c, c.edx);  // 002AC28C push edx
    c.edx = R32(c.eax + 0x8u);  // 002AC28D mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0x4u);  // 002AC290 mov eax, [eax+0x04]
    Push(c, c.ecx);  // 002AC293 push ecx
    Push(c, c.edx);  // 002AC294 push edx
    Push(c, c.eax);  // 002AC295 push eax
    CallAt(c, R32(0x928578u), 0x002AC29C);  // 002AC296 call [0x00928578]
    c.esp = c.esp + 0x24u;  // 002AC29C add esp, 0x24
    c.eax = 0u;  // 002AC29F xor eax, eax
    return Ret(c);  // 002AC2A1 ret
loc_002AC2A2:
    c.ecx = R32(c.eax + 0x28u);  // 002AC2A2 mov ecx, [eax+0x28]
    c.edx = R32(c.eax + 0x24u);  // 002AC2A5 mov edx, [eax+0x24]
    Push(c, c.ecx);  // 002AC2A8 push ecx
    Push(c, c.edx);  // 002AC2A9 push edx
    c.edx = R32(c.eax + 0x1Cu);  // 002AC2AA mov edx, [eax+0x1C]
    c.ecx = 0u;  // 002AC2AD xor ecx, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x20u)));  // 002AC2AF mov cl, byte ptr [eax+0x20]
    Push(c, 0x0u);  // 002AC2B2 push 0x00
    Push(c, c.ecx);  // 002AC2B4 push ecx
    c.ecx = R32(c.eax + 0x18u);  // 002AC2B5 mov ecx, [eax+0x18]
    Push(c, c.edx);  // 002AC2B8 push edx
    c.edx = R32(c.eax + 0x14u);  // 002AC2B9 mov edx, [eax+0x14]
    Push(c, c.ecx);  // 002AC2BC push ecx
    c.ecx = R32(c.eax + 0x10u);  // 002AC2BD mov ecx, [eax+0x10]
    Push(c, c.edx);  // 002AC2C0 push edx
    c.edx = R32(c.eax + 0xCu);  // 002AC2C1 mov edx, [eax+0x0C]
    Push(c, c.ecx);  // 002AC2C4 push ecx
    c.ecx = R32(c.eax + 0x8u);  // 002AC2C5 mov ecx, [eax+0x08]
    Push(c, c.edx);  // 002AC2C8 push edx
    c.edx = R32(c.eax + 0x4u);  // 002AC2C9 mov edx, [eax+0x04]
    Push(c, c.ecx);  // 002AC2CC push ecx
    Push(c, c.edx);  // 002AC2CD push edx
    CallAt(c, R32(0x928584u), 0x002AC2D4);  // 002AC2CE call [0x00928584]
    c.esp = c.esp + 0x2Cu;  // 002AC2D4 add esp, 0x2C
    c.eax = 0u;  // 002AC2D7 xor eax, eax
    return Ret(c);  // 002AC2D9 ret
loc_002AC2DA:
    CallAt(c, R32(0x928514u), 0x002AC2E0);  // 002AC2DA call [0x00928514]
    c.eax = 0u;  // 002AC2E0 xor eax, eax
    return Ret(c);  // 002AC2E2 ret
loc_002AC2E3:
    c.ecx = R32(c.eax + 0xCu);  // 002AC2E3 mov ecx, [eax+0x0C]
    c.edx = R32(c.eax + 0x8u);  // 002AC2E6 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0x4u);  // 002AC2E9 mov eax, [eax+0x04]
    Push(c, c.ecx);  // 002AC2EC push ecx
    Push(c, c.edx);  // 002AC2ED push edx
    Push(c, c.eax);  // 002AC2EE push eax
    CallAt(c, R32(0x928518u), 0x002AC2F5);  // 002AC2EF call [0x00928518]
    c.esp = c.esp + 0xCu;  // 002AC2F5 add esp, 0x0C
    c.eax = 0u;  // 002AC2F8 xor eax, eax
    return Ret(c);  // 002AC2FA ret
loc_002AC2FB:
    c.ecx = R32(c.eax + 0x14u);  // 002AC2FB mov ecx, [eax+0x14]
    c.edx = R32(c.eax + 0x10u);  // 002AC2FE mov edx, [eax+0x10]
    Push(c, c.ecx);  // 002AC301 push ecx
    c.ecx = R32(c.eax + 0xCu);  // 002AC302 mov ecx, [eax+0x0C]
    Push(c, c.edx);  // 002AC305 push edx
    c.edx = R32(c.eax + 0x8u);  // 002AC306 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0x4u);  // 002AC309 mov eax, [eax+0x04]
    Push(c, c.ecx);  // 002AC30C push ecx
    Push(c, c.edx);  // 002AC30D push edx
    Push(c, c.eax);  // 002AC30E push eax
    CallAt(c, R32(0x92851Cu), 0x002AC315);  // 002AC30F call [0x0092851C]
    c.esp = c.esp + 0x14u;  // 002AC315 add esp, 0x14
    c.eax = 0u;  // 002AC318 xor eax, eax
    return Ret(c);  // 002AC31A ret
loc_002AC31B:
    c.ecx = R32(c.eax + 0x4u);  // 002AC31B mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 002AC31E push ecx
    CallAt(c, R32(0x928524u), 0x002AC325);  // 002AC31F call [0x00928524]
    c.esp = c.esp + 0x4u;  // 002AC325 add esp, 0x04
    c.eax = 0u;  // 002AC328 xor eax, eax
    return Ret(c);  // 002AC32A ret
loc_002AC32B:
    c.edx = R32(c.eax + 0x4u);  // 002AC32B mov edx, [eax+0x04]
    Push(c, c.edx);  // 002AC32E push edx
    CallAt(c, R32(0x92852Cu), 0x002AC335);  // 002AC32F call [0x0092852C]
    c.esp = c.esp + 0x4u;  // 002AC335 add esp, 0x04
    c.eax = 0u;  // 002AC338 xor eax, eax
    return Ret(c);  // 002AC33A ret
loc_002AC33B:
    c.ecx = R32(c.eax + 0x24u);  // 002AC33B mov ecx, [eax+0x24]
    c.edx = R32(c.eax + 0x20u);  // 002AC33E mov edx, [eax+0x20]
    Push(c, c.ecx);  // 002AC341 push ecx
    c.ecx = R32(c.eax + 0x1Cu);  // 002AC342 mov ecx, [eax+0x1C]
    Push(c, c.edx);  // 002AC345 push edx
    c.edx = R32(c.eax + 0x18u);  // 002AC346 mov edx, [eax+0x18]
    Push(c, c.ecx);  // 002AC349 push ecx
    c.ecx = R32(c.eax + 0x14u);  // 002AC34A mov ecx, [eax+0x14]
    Push(c, c.edx);  // 002AC34D push edx
    c.edx = R32(c.eax + 0x10u);  // 002AC34E mov edx, [eax+0x10]
    Push(c, c.ecx);  // 002AC351 push ecx
    c.ecx = R32(c.eax + 0xCu);  // 002AC352 mov ecx, [eax+0x0C]
    Push(c, c.edx);  // 002AC355 push edx
    c.edx = R32(c.eax + 0x8u);  // 002AC356 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0x4u);  // 002AC359 mov eax, [eax+0x04]
    Push(c, c.ecx);  // 002AC35C push ecx
    Push(c, c.edx);  // 002AC35D push edx
    Push(c, c.eax);  // 002AC35E push eax
    CallAt(c, R32(0x928530u), 0x002AC365);  // 002AC35F call [0x00928530]
    c.esp = c.esp + 0x24u;  // 002AC365 add esp, 0x24
    c.eax = 0u;  // 002AC368 xor eax, eax
    return Ret(c);  // 002AC36A ret
loc_002AC36B:
    Push(c, c.edx);  // 002AC36B push edx
    Push(c, 0x835248u);  // 002AC36C push 0x835248
    Push(c, 0x1u);  // 002AC371 push 0x01
    CallAt(c, 0x002938F0, 0x002AC378);  // 002AC373 call 0x002938F0
    c.esp = c.esp + 0xCu;  // 002AC378 add esp, 0x0C
    c.eax = 0u;  // 002AC37B xor eax, eax
    return Ret(c);  // 002AC37D ret
}

// FE_BonusCELoadImage (0031A490): loads an image of the bonus concept art
void FE_BonusCELoadImage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x40u;  // 0031A490 sub esp, 0x40
    Push(c, c.ebx);  // 0031A493 push ebx
    Push(c, c.esi);  // 0031A494 push esi
    c.esi = c.eax;  // 0031A495 mov esi, eax
    c.eax = R32(c.esi + 0x48u);  // 0031A497 mov eax, [esi+0x48]
    ua = c.eax;
    Push(c, c.edi);  // 0031A49C push edi
    if (ua != 0) {  // 0031A49D jz 0x0031A4A4
        CallAt(c, 0x0030C010, 0x0031A4A4);  // 0031A49F call 0x0030C010
    }
    CallAt(c, 0x0030BF90, 0x0031A4A9);  // 0031A4A4 call 0x0030BF90
    c.edx = c.esi;  // 0031A4A9 mov edx, esi
    CallAt(c, 0x0030BE60, 0x0031A4B0);  // 0031A4AB call 0x0030BE60
    c.ebx = c.eax;  // 0031A4B0 mov ebx, eax
    CallAt(c, 0x0030BD30, 0x0031A4B7);  // 0031A4B2 call 0x0030BD30
    SetLow16(c.ecx, uint32_t(R16(c.esi + 0x22u)));  // 0031A4B7 mov cx, word ptr [esi+0x22]
    if ((c.ecx & 0xFFFF) != 0) goto loc_0031A507;  // 0031A4BE jnz 0x0031A507
    if (int32_t(c.ebx) >= int32_t(0x3u)) {  // 0031A4C3 jl 0x0031A4CC
        if (c.ebx != 0x3u) goto loc_0031A4E0;  // 0031A4C5 jnz 0x0031A4E0
        if (c.eax != 0x1u) goto loc_0031A4E5;  // 0031A4CA jnz 0x0031A4E5
    }
    c.ecx = 0x1u;  // 0031A4CC mov ecx, 0x01
    c.edx = 0x82A894u;  // 0031A4D1 mov edx, 0x82A894
    c.edi = 0x82A88Cu;  // 0031A4D6 mov edi, 0x82A88C
    goto loc_0031A56D;  // 0031A4DB jmp 0x0031A56D
loc_0031A4E0:
    if (int32_t(c.ebx) >= int32_t(0x5u)) goto loc_0031A4F6;  // 0031A4E3 jnl 0x0031A4F6
loc_0031A4E5:
    c.ecx = 0x2u;  // 0031A4E5 mov ecx, 0x02
    c.edx = 0x82A894u;  // 0031A4EA mov edx, 0x82A894
    c.edi = 0x82A88Cu;  // 0031A4EF mov edi, 0x82A88C
    goto loc_0031A56D;  // 0031A4F4 jmp 0x0031A56D
loc_0031A4F6:
    c.ecx = 0x3u;  // 0031A4F6 mov ecx, 0x03
    c.edx = 0x82A894u;  // 0031A4FB mov edx, 0x82A894
    c.edi = 0x82A88Cu;  // 0031A500 mov edi, 0x82A88C
    goto loc_0031A56D;  // 0031A505 jmp 0x0031A56D
loc_0031A507:
    if ((c.ecx & 0xFFFF) == 0x1u) {  // 0031A50B jnz 0x0031A51F
        c.ecx = 0u;  // 0031A50D xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.ebx) >= int32_t(0x4u)) ? 1u : 0u);  // 0031A512 setnl cl
        c.edx = 0x82A884u;  // 0031A515 mov edx, 0x82A884
        c.edi = c.edx;  // 0031A51A mov edi, edx
        c.ecx = c.ecx + 1u;  // 0031A51C inc ecx
        goto loc_0031A56D;  // 0031A51D jmp 0x0031A56D
    }
    if ((c.ecx & 0xFFFF) == 0x2u) {  // 0031A523 jnz 0x0031A53A
        c.ecx = 0u;  // 0031A525 xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.ebx) >= int32_t(0x5u)) ? 1u : 0u);  // 0031A52A setnl cl
        c.edx = 0x82A87Cu;  // 0031A52D mov edx, 0x82A87C
        c.edi = 0x82A878u;  // 0031A532 mov edi, 0x82A878
        c.ecx = c.ecx + 1u;  // 0031A537 inc ecx
        goto loc_0031A56D;  // 0031A538 jmp 0x0031A56D
    }
    if ((c.ecx & 0xFFFF) == 0x3u) {  // 0031A53E jnz 0x0031A54C
        c.edx = 0x82A870u;  // 0031A540 mov edx, 0x82A870
        c.edi = 0x82A868u;  // 0031A545 mov edi, 0x82A868
        goto loc_0031A568;  // 0031A54A jmp 0x0031A568
    }
    if ((c.ecx & 0xFFFF) == 0x4u) {  // 0031A550 jnz 0x0031A55E
        c.edx = 0x82A860u;  // 0031A552 mov edx, 0x82A860
        c.edi = 0x82A858u;  // 0031A557 mov edi, 0x82A858
        goto loc_0031A568;  // 0031A55C jmp 0x0031A568
    }
    c.edx = 0x82A850u;  // 0031A55E mov edx, 0x82A850
    c.edi = 0x82A848u;  // 0031A563 mov edi, 0x82A848
loc_0031A568:
    c.ecx = 0x1u;  // 0031A568 mov ecx, 0x01
loc_0031A56D:
    if (uint32_t(R8(c.esi + 0x40u)) != 0x0u) {  // 0031A571 jz 0x0031A5A0
        if (c.eax != 0) {  // 0031A575 jz 0x0031A590
            Push(c, c.eax);  // 0031A577 push eax
            Push(c, c.ebx);  // 0031A578 push ebx
            Push(c, c.edi);  // 0031A579 push edi
            Push(c, c.ecx);  // 0031A57A push ecx
            Push(c, c.edx);  // 0031A57B push edx
            c.eax = c.esp + 0x20u;  // 0031A57C lea eax, [esp+0x20]
            Push(c, 0x82A82Cu);  // 0031A580 push 0x82A82C
            Push(c, c.eax);  // 0031A585 push eax
            CallAt(c, 0x001EE901, 0x0031A58B);  // 0031A586 call 0x001EE901
            c.esp = c.esp + 0x1Cu;  // 0031A58B add esp, 0x1C
            goto loc_0031A5D3;  // 0031A58E jmp 0x0031A5D3
        }
        Push(c, c.ebx);  // 0031A590 push ebx
        Push(c, c.edi);  // 0031A591 push edi
        Push(c, c.ecx);  // 0031A592 push ecx
        Push(c, c.edx);  // 0031A593 push edx
        Push(c, 0x82A814u);  // 0031A594 push 0x82A814
        c.ecx = c.esp + 0x20u;  // 0031A599 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0031A59D push ecx
        goto loc_0031A5CB;  // 0031A59E jmp 0x0031A5CB
    }
    if (c.eax != 0) {  // 0031A5A2 jz 0x0031A5BD
        Push(c, c.eax);  // 0031A5A4 push eax
        Push(c, c.ebx);  // 0031A5A5 push ebx
        Push(c, c.edi);  // 0031A5A6 push edi
        Push(c, c.ecx);  // 0031A5A7 push ecx
        Push(c, c.edx);  // 0031A5A8 push edx
        c.edx = c.esp + 0x20u;  // 0031A5A9 lea edx, [esp+0x20]
        Push(c, 0x82A7F8u);  // 0031A5AD push 0x82A7F8
        Push(c, c.edx);  // 0031A5B2 push edx
        CallAt(c, 0x001EE901, 0x0031A5B8);  // 0031A5B3 call 0x001EE901
        c.esp = c.esp + 0x1Cu;  // 0031A5B8 add esp, 0x1C
        goto loc_0031A5D3;  // 0031A5BB jmp 0x0031A5D3
    }
    Push(c, c.ebx);  // 0031A5BD push ebx
    Push(c, c.edi);  // 0031A5BE push edi
    Push(c, c.ecx);  // 0031A5BF push ecx
    Push(c, c.edx);  // 0031A5C0 push edx
    Push(c, 0x82A7E0u);  // 0031A5C1 push 0x82A7E0
    c.eax = c.esp + 0x20u;  // 0031A5C6 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0031A5CA push eax
loc_0031A5CB:
    CallAt(c, 0x001EE901, 0x0031A5D0);  // 0031A5CB call 0x001EE901
    c.esp = c.esp + 0x18u;  // 0031A5D0 add esp, 0x18
loc_0031A5D3:
    c.edx = R32(0x95F6F4u);  // 0031A5D3 mov edx, [0x0095F6F4]
    c.ecx = c.esp + 0xCu;  // 0031A5D9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0031A5DD push ecx
    Push(c, c.edx);  // 0031A5DE push edx
    CallAt(c, 0x000C9D40, 0x0031A5E4);  // 0031A5DF call 0x000C9D40
    c.esp = c.esp + 0x8u;  // 0031A5E4 add esp, 0x08
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esi + 0x44u, c.eax);  // 0031A5EA mov [esi+0x44], eax
    if (ua == ub) goto loc_0031A69F;  // 0031A5ED jz 0x0031A69F
    Push(c, c.eax);  // 0031A5F3 push eax
    CallAt(c, 0x000C9D10, 0x0031A5F9);  // 0031A5F4 call 0x000C9D10
    c.ebx = c.eax;  // 0031A5F9 mov ebx, eax
    Push(c, 0x30000u);  // 0031A5FB push 0x30000
    c.edi = c.ebx + 0x7FFFu;  // 0031A600 lea edi, [ebx+0x7FFF]
    c.edi = c.edi & 0xFFFF8000u;  // 0031A606 and edi, 0xFFFF8000
    Push(c, 0x80u);  // 0031A60C push 0x80
    Push(c, c.edi);  // 0031A611 push edi
    CallAt(c, 0x00093950, 0x0031A617);  // 0031A612 call 0x00093950
    Push(c, c.edi);  // 0031A617 push edi
    Push(c, c.eax);  // 0031A618 push eax
    W32(c.esi + 0x48u, c.eax);  // 0031A619 mov [esi+0x48], eax
    c.eax = R32(c.esi + 0x44u);  // 0031A61C mov eax, [esi+0x44]
    Push(c, 0x0u);  // 0031A61F push 0x00
    Push(c, c.eax);  // 0031A621 push eax
    CallAt(c, 0x000CAFF0, 0x0031A627);  // 0031A622 call 0x000CAFF0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x40u)));  // 0031A627 mov al, byte ptr [esi+0x40]
    c.esp = c.esp + 0x20u;  // 0031A62A add esp, 0x20
    ua = (c.eax & 0xFF);
    c.ecx = c.esp + 0x2Cu;  // 0031A62F lea ecx, [esp+0x2C]
    if (ua != 0) {  // 0031A633 jz 0x0031A64D
        Push(c, 0x82A7D4u);  // 0031A635 push 0x82A7D4
        CallAt(c, 0x00011060, 0x0031A63F);  // 0031A63A call 0x00011060
        c.ecx = R32(c.esi + 0x48u);  // 0031A63F mov ecx, [esi+0x48]
        Push(c, c.ebx);  // 0031A642 push ebx
        Push(c, c.ecx);  // 0031A643 push ecx
        Push(c, 0x0u);  // 0031A644 push 0x00
        c.edx = c.esp + 0x38u;  // 0031A646 lea edx, [esp+0x38]
        Push(c, c.edx);  // 0031A64A push edx
        goto loc_0031A663;  // 0031A64B jmp 0x0031A663
    }
    Push(c, 0x82A7CCu);  // 0031A64D push 0x82A7CC
    CallAt(c, 0x00011060, 0x0031A657);  // 0031A652 call 0x00011060
    c.eax = R32(c.esi + 0x48u);  // 0031A657 mov eax, [esi+0x48]
    Push(c, c.ebx);  // 0031A65A push ebx
    Push(c, c.eax);  // 0031A65B push eax
    Push(c, 0x0u);  // 0031A65C push 0x00
    c.ecx = c.esp + 0x38u;  // 0031A65E lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0031A662 push ecx
loc_0031A663:
    CallAt(c, 0x000635A0, 0x0031A668);  // 0031A663 call 0x000635A0
    W32(c.esi + 0x4Cu, c.eax);  // 0031A668 mov [esi+0x4C], eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x40u)));  // 0031A66B mov al, byte ptr [esi+0x40]
    c.esp = c.esp + 0x10u;  // 0031A66E add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 0031A673 jz 0x0031A68F
        c.edx = R32(c.esi + 0x4Cu);  // 0031A675 mov edx, [esi+0x4C]
        Push(c, c.edx);  // 0031A678 push edx
        c.esi = c.esi + 0xB4u;  // 0031A679 add esi, 0xB4
        Push(c, c.esi);  // 0031A67F push esi
        CallAt(c, 0x0005DE20, 0x0031A685);  // 0031A680 call 0x0005DE20
        c.esp = c.esp + 0x8u;  // 0031A685 add esp, 0x08
        c.edi = Pop(c);  // 0031A688 pop edi
        c.esi = Pop(c);  // 0031A689 pop esi
        c.ebx = Pop(c);  // 0031A68A pop ebx
        c.esp = c.esp + 0x40u;  // 0031A68B add esp, 0x40
        return Ret(c);  // 0031A68E ret
    }
    c.eax = R32(c.esi + 0x4Cu);  // 0031A68F mov eax, [esi+0x4C]
    Push(c, c.eax);  // 0031A692 push eax
    c.esi = c.esi + 0x50u;  // 0031A693 add esi, 0x50
    Push(c, c.esi);  // 0031A696 push esi
    CallAt(c, 0x0005DE20, 0x0031A69C);  // 0031A697 call 0x0005DE20
    c.esp = c.esp + 0x8u;  // 0031A69C add esp, 0x08
loc_0031A69F:
    c.edi = Pop(c);  // 0031A69F pop edi
    c.esi = Pop(c);  // 0031A6A0 pop esi
    c.ebx = Pop(c);  // 0031A6A1 pop ebx
    c.esp = c.esp + 0x40u;  // 0031A6A2 add esp, 0x40
    return Ret(c);  // 0031A6A5 ret
}

// Panel_LoadNode_r (003370D0): loads a panel node, recursing into children
void Panel_LoadNode_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 003370D0 push ebp
    c.ebp = c.esp;  // 003370D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 003370D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xC4u;  // 003370D6 sub esp, 0xC4
    Push(c, c.ebx);  // 003370DC push ebx
    Push(c, c.esi);  // 003370DD push esi
    c.esi = R32(c.ebp + 0xCu);  // 003370DE mov esi, [ebp+0x0C]
    c.eax = R32(c.esi);  // 003370E1 mov eax, [esi]
    Push(c, c.edi);  // 003370E3 push edi
    c.edi = R32(c.ebp + 0x8u);  // 003370E4 mov edi, [ebp+0x08]
    c.ebx = c.ecx;  // 003370E7 mov ebx, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.edi * 1)));  // 003370E9 mov cl, byte ptr [eax+edi*1]
    c.eax = c.eax + 1u;  // 003370EC inc eax
    W32(c.esi, c.eax);  // 003370ED mov [esi], eax
    W8(c.esp + 0x13u, uint8_t((c.ecx & 0xFF)));  // 003370EF mov byte ptr [esp+0x13], cl
    c.eax = c.esi;  // 003370F3 mov eax, esi
    c.ecx = c.edi;  // 003370F5 mov ecx, edi
    CallAt(c, 0x00316530, 0x003370FC);  // 003370F7 call 0x00316530
    c.edx = c.esp + 0x90u;  // 003370FC lea edx, [esp+0x90]
    Push(c, c.edi);  // 00337103 push edi
    Push(c, c.edx);  // 00337104 push edx
    W32(c.esp + 0x24u, c.eax);  // 00337105 mov [esp+0x24], eax
    CallAt(c, 0x00321430, 0x0033710E);  // 00337109 call 0x00321430
    c.eax = R32(c.ebp + 0x10u);  // 0033710E mov eax, [ebp+0x10]
    c.ecx = c.eax;  // 00337111 mov ecx, eax
    c.edx = R32(c.ecx);  // 00337113 mov edx, [ecx]
    W32(c.esp + 0x28u, c.edx);  // 00337115 mov [esp+0x28], edx
    c.edx = R32(c.ecx + 0x4u);  // 00337119 mov edx, [ecx+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0033711C mov [esp+0x2C], edx
    c.edx = R32(c.ecx + 0x8u);  // 00337120 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00337123 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x30u, c.edx);  // 00337126 mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.ecx);  // 0033712A mov [esp+0x34], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0033712E movaps xmm0, [esp+0x28]
    c.xmm[1] = c.xmm[0];  // 00337133 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 00337136 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[1];  // 0033713A movaps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0xB8u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0033713D movaps xmm1, [esp+0xB8]
    c.edx = c.eax + 0x10u;  // 00337145 lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 00337148 mov ecx, [edx]
    W32(c.esp + 0x48u, c.ecx);  // 0033714A mov [esp+0x48], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0033714E mov ecx, [edx+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 00337151 mov [esp+0x4C], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00337155 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00337158 mov edx, [edx+0x0C]
    c.xmm[3] = c.xmm[1];  // 0033715B movaps xmm3, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0033715E mulps xmm3, xmm2
    c.xmm[4] = c.xmm[3];  // 00337161 movaps xmm4, xmm3
    c.xmm[2] = c.xmm[0];  // 00337164 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 00337167 shufps xmm2, xmm0, 0x55
    c.xmm[3] = c.xmm[2];  // 0033716B movaps xmm3, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0xA8u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0033716E movaps xmm2, [esp+0xA8]
    W32(c.esp + 0x50u, c.ecx);  // 00337176 mov [esp+0x50], ecx
    c.xmm[5] = c.xmm[2];  // 0033717A movaps xmm5, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 0033717D mulps xmm5, xmm3
    c.xmm[3] = c.xmm[0];  // 00337180 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 00337183 shufps xmm3, xmm0, 0x00
    W32(c.esp + 0x54u, c.edx);  // 00337187 mov [esp+0x54], edx
    c.xmm[0] = c.xmm[3];  // 0033718B movaps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x98u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0033718E movaps xmm3, [esp+0x98]
    c.ecx = c.eax + 0x20u;  // 00337196 lea ecx, [eax+0x20]
    c.edx = R32(c.ecx);  // 00337199 mov edx, [ecx]
    c.xmm[6] = c.xmm[3];  // 0033719B movaps xmm6, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 0033719E mulps xmm6, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 003371A1 movaps xmm0, [esp+0x48]
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a + b; } }  // 003371A6 addps xmm6, xmm5
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a + b; } }  // 003371A9 addps xmm6, xmm4
    W32(c.esp + 0x38u, c.edx);  // 003371AC mov [esp+0x38], edx
    c.edx = R32(c.ecx + 0x4u);  // 003371B0 mov edx, [ecx+0x04]
    c.xmm[4] = c.xmm[0];  // 003371B3 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 003371B6 shufps xmm4, xmm0, 0xAA
    W32(c.esp + 0x3Cu, c.edx);  // 003371BA mov [esp+0x3C], edx
    c.edx = R32(c.ecx + 0x8u);  // 003371BE mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 003371C1 mov ecx, [ecx+0x0C]
    c.xmm[5] = c.xmm[1];  // 003371C4 movaps xmm5, xmm1
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 003371C7 mulps xmm5, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[6]; }  // 003371CA movaps [esp+0x28], xmm6
    c.xmm[4] = c.xmm[0];  // 003371CF movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 003371D2 shufps xmm4, xmm0, 0x55
    c.xmm[6] = c.xmm[2];  // 003371D6 movaps xmm6, xmm2
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 003371D9 mulps xmm6, xmm4
    c.esp = c.esp + 0x8u;  // 003371DC add esp, 0x08
    W32(c.esp + 0x38u, c.edx);  // 003371DF mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.ecx);  // 003371E3 mov [esp+0x3C], ecx
    c.xmm[4] = c.xmm[0];  // 003371E7 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 003371EA shufps xmm4, xmm0, 0x00
    c.edx = R32(c.esp + 0x20u);  // 003371EE mov edx, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 003371F2 mov ecx, [esp+0x24]
    W32(c.esp + 0x54u, c.ecx);  // 003371F6 mov [esp+0x54], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 003371FA mov ecx, [esp+0x2C]
    W32(c.esp + 0x50u, c.edx);  // 003371FE mov [esp+0x50], edx
    c.edx = R32(c.esp + 0x28u);  // 00337202 mov edx, [esp+0x28]
    W32(c.esp + 0x5Cu, c.ecx);  // 00337206 mov [esp+0x5C], ecx
    c.xmm[0] = c.xmm[3];  // 0033720A movaps xmm0, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0033720D mulps xmm0, xmm4
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00337210 addps xmm0, xmm6
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00337213 addps xmm0, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00337216 movaps [esp+0x40], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0033721B movaps xmm0, [esp+0x30]
    c.ecx = R32(c.esp + 0x44u);  // 00337220 mov ecx, [esp+0x44]
    c.xmm[4] = c.xmm[0];  // 00337224 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 00337227 shufps xmm4, xmm0, 0xAA
    W32(c.esp + 0x58u, c.edx);  // 0033722B mov [esp+0x58], edx
    c.edx = R32(c.esp + 0x40u);  // 0033722F mov edx, [esp+0x40]
    W32(c.esp + 0x64u, c.ecx);  // 00337233 mov [esp+0x64], ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 00337237 mov ecx, [esp+0x4C]
    c.xmm[5] = c.xmm[1];  // 0033723B movaps xmm5, xmm1
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 0033723E mulps xmm5, xmm4
    c.xmm[4] = c.xmm[0];  // 00337241 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 00337244 shufps xmm4, xmm0, 0x55
    W32(c.esp + 0x60u, c.edx);  // 00337248 mov [esp+0x60], edx
    c.edx = R32(c.esp + 0x48u);  // 0033724C mov edx, [esp+0x48]
    W32(c.esp + 0x6Cu, c.ecx);  // 00337250 mov [esp+0x6C], ecx
    c.xmm[6] = c.xmm[2];  // 00337254 movaps xmm6, xmm2
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 00337257 mulps xmm6, xmm4
    c.xmm[4] = c.xmm[0];  // 0033725A movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 0033725D shufps xmm4, xmm0, 0x00
    W32(c.esp + 0x68u, c.edx);  // 00337261 mov [esp+0x68], edx
    c.xmm[0] = c.xmm[3];  // 00337265 movaps xmm0, xmm3
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00337268 mulps xmm0, xmm4
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0033726B addps xmm0, xmm6
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0033726E addps xmm0, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00337271 movaps [esp+0x30], xmm0
    c.edx = R32(c.esp + 0x30u);  // 00337276 mov edx, [esp+0x30]
    c.ecx = R32(c.esp + 0x34u);  // 0033727A mov ecx, [esp+0x34]
    W32(c.esp + 0x74u, c.ecx);  // 0033727E mov [esp+0x74], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00337282 mov ecx, [esp+0x3C]
    W32(c.esp + 0x70u, c.edx);  // 00337286 mov [esp+0x70], edx
    c.edx = R32(c.esp + 0x38u);  // 0033728A mov edx, [esp+0x38]
    W32(c.esp + 0x7Cu, c.ecx);  // 0033728E mov [esp+0x7C], ecx
    W32(c.esp + 0x78u, c.edx);  // 00337292 mov [esp+0x78], edx
    { uint32_t ea = (uint32_t)(c.eax + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00337296 movaps xmm0, [eax+0x30]
    c.eax = R32(c.esi);  // 0033729A mov eax, [esi]
    c.xmm[4] = c.xmm[0];  // 0033729C movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 0033729F shufps xmm4, xmm0, 0xAA
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 003372A3 mulps xmm1, xmm4
    c.xmm[4] = c.xmm[0];  // 003372A6 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 003372A9 shufps xmm4, xmm0, 0x55
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 003372AD mulps xmm2, xmm4
    c.xmm[4] = c.xmm[0];  // 003372B0 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 003372B3 shufps xmm4, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 003372B7 movaps xmm0, [esp+0xC0]
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 003372BF mulps xmm3, xmm4
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 003372C2 addps xmm0, xmm3
    c.eax = c.eax + 1u;  // 003372C5 inc eax
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 003372C6 addps xmm0, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 003372C9 addps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 003372CC movaps [esp+0x80], xmm0
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.edi * 1 - 0x1u)));  // 003372D4 mov cl, byte ptr [eax+edi*1-0x01]
    SetLow16(c.edx, (c.ecx & 0xFF));  // 003372D8 movzx dx, cl
    c.ecx = 0u;  // 003372DC xor ecx, ecx
    W32(c.esi, c.eax);  // 003372DE mov [esi], eax
    SetHigh8(c.ecx, uint32_t(R8(c.eax + c.edi * 1 + 0x3u)));  // 003372E0 mov ch, byte ptr [eax+edi*1+0x03]
    W16(c.esp + 0x18u, uint16_t((c.edx & 0xFFFF)));  // 003372E4 mov word ptr [esp+0x18], dx
    c.edx = uint32_t(R8(c.eax + c.edi * 1 + 0x1u));  // 003372E9 movzx edx, byte ptr [eax+edi*1+0x01]
    c.eax = c.eax + 0x4u;  // 003372EE lea eax, [eax+0x04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.edi * 1 - 0x2u)));  // 003372F1 mov cl, byte ptr [eax+edi*1-0x02]
    c.ecx = c.ecx << 8u;  // 003372F5 shl ecx, 0x08
    c.ecx = c.ecx | c.edx;  // 003372F8 or ecx, edx
    c.edx = uint32_t(R8(c.eax + c.edi * 1 - 0x4u));  // 003372FA movzx edx, byte ptr [eax+edi*1-0x04]
    c.ecx = c.ecx << 8u;  // 003372FF shl ecx, 0x08
    c.ecx = c.ecx | c.edx;  // 00337302 or ecx, edx
    ua = c.ecx;
    W32(c.esi, c.eax);  // 00337304 mov [esi], eax
    if (int32_t(ua) <= 0) goto loc_00337324;  // 00337306 jle 0x00337324
    W32(c.esp + 0x14u, c.ecx);  // 00337308 mov [esp+0x14], ecx
    c.esp = c.esp;  // 0033730C lea esp, [esp]
loc_00337310:
    c.eax = c.esp + 0x50u;  // 00337310 lea eax, [esp+0x50]
    Push(c, c.eax);  // 00337314 push eax
    Push(c, c.esi);  // 00337315 push esi
    Push(c, c.edi);  // 00337316 push edi
    c.ecx = c.ebx;  // 00337317 mov ecx, ebx
    CallAt(c, 0x003370D0, 0x0033731E);  // 00337319 call 0x003370D0
    W32(c.esp + 0x14u, R32(c.esp + 0x14u) - 1u);  // 0033731E dec [esp+0x14]
    if (R32(c.esp + 0x14u) != 0) goto loc_00337310;  // 00337322 jnz 0x00337310
loc_00337324:
    c.eax = uint32_t(R8(c.esp + 0x13u));  // 00337324 movzx eax, byte ptr [esp+0x13]
    ua = c.eax; ub = 0x91u;
    c.eax = c.eax - 0x91u;  // 00337329 sub eax, 0x91
    if (ua != ub) {  // 0033732E jz 0x00337356
        ua = c.eax; ub = 0x3u;
        c.eax = c.eax - 0x3u;  // 00337330 sub eax, 0x03
        if (ua != ub) goto loc_0033736E;  // 00337333 jnz 0x0033736E
        c.ecx = R32(c.esp + 0x18u);  // 00337335 mov ecx, [esp+0x18]
        c.edx = R32(c.esp + 0x1Cu);  // 00337339 mov edx, [esp+0x1C]
        Push(c, c.ecx);  // 0033733D push ecx
        Push(c, c.edx);  // 0033733E push edx
        c.eax = c.esp + 0x58u;  // 0033733F lea eax, [esp+0x58]
        Push(c, c.eax);  // 00337343 push eax
        Push(c, c.edi);  // 00337344 push edi
        Push(c, c.ebx);  // 00337345 push ebx
        c.eax = c.esi;  // 00337346 mov eax, esi
        CallAt(c, 0x0032BD00, 0x0033734D);  // 00337348 call 0x0032BD00
        c.edi = Pop(c);  // 0033734D pop edi
        c.esi = Pop(c);  // 0033734E pop esi
        c.ebx = Pop(c);  // 0033734F pop ebx
        c.esp = c.ebp;  // 00337350 mov esp, ebp
        c.ebp = Pop(c);  // 00337352 pop ebp
        return Ret(c, 0xC);  // 00337353 ret 0x0C
    }
    c.ecx = R32(c.esp + 0x18u);  // 00337356 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 0033735A mov edx, [esp+0x1C]
    Push(c, c.ecx);  // 0033735E push ecx
    Push(c, c.edx);  // 0033735F push edx
    c.eax = c.esp + 0x58u;  // 00337360 lea eax, [esp+0x58]
    Push(c, c.eax);  // 00337364 push eax
    Push(c, c.edi);  // 00337365 push edi
    Push(c, c.ebx);  // 00337366 push ebx
    c.eax = c.esi;  // 00337367 mov eax, esi
    CallAt(c, 0x0032FBD0, 0x0033736E);  // 00337369 call 0x0032FBD0
loc_0033736E:
    c.edi = Pop(c);  // 0033736E pop edi
    c.esi = Pop(c);  // 0033736F pop esi
    c.ebx = Pop(c);  // 00337370 pop ebx
    c.esp = c.ebp;  // 00337371 mov esp, ebp
    c.ebp = Pop(c);  // 00337373 pop ebp
    return Ret(c, 0xC);  // 00337374 ret 0x0C
}
}  // namespace decomp

DECOMP_FUNC(002AC200) { decomp::CL_CgameSystemCalls(ctx); }
DECOMP_FUNC(0031A490) { decomp::FE_BonusCELoadImage(ctx); }
DECOMP_FUNC(003370D0) { decomp::Panel_LoadNode_r(ctx); }
