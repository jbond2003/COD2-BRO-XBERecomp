// The front end's small helpers, decompiled: play times split and formatted for the save screens, a button token
// matched in a text, a mesh list scaled for the screen's aspect, a panel's two triangles joined into a quad, the
// chapter table's start values, a quad placed and scaled about its center and a picture's bounds.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kVa = 0x002A93D0;         // va(format, ...): a formatted string in a rotating buffer
constexpr uint32_t kPlayTimeFormat = 0x0082ADB4;  // "%s%d:%s%d:%s%d"
constexpr uint32_t kEmpty = 0x0082DFEB;     // ""
constexpr uint32_t kZero = 0x0082E098;      // "0"

uint32_t Low8(uint32_t reg, uint8_t v) { return (reg & ~0xFFu) | v; }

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

// UI_MatchButtonToken: whether text starts with token (eax), an upper case letter of the text matching its lower
// case in the token: then *value_out = value and *length_out = the token's length. al the answer over the length in
// eax; ecx and edx as the game's compare leaves them
void UI_MatchButtonToken(uint32_t token, uint32_t text, uint32_t value_out, uint32_t value, uint32_t length_out) {
    X86Context& c = *t_ctx;
    uint32_t length = 0;
    while (kernel::G<uint8_t>(token + length) != 0) length++;
    uint32_t ecx = text, edx = token + 1;
    for (uint32_t i = 0; int32_t(i) < int32_t(length); i++) {
        const uint8_t a = kernel::G<uint8_t>(text + i);
        const uint8_t b = kernel::G<uint8_t>(token + i);
        ecx = Low8(ecx, a);
        edx = Low8(edx, b);
        if (a == b) {
            if (a == 0 && b == 0) break;
            continue;
        }
        if (a >= 0x41 && a <= 0x5A) {
            ecx = uint32_t(int32_t(int8_t(a))) + 0x20;
            edx = uint32_t(int32_t(int8_t(b)));
            if (edx == ecx) continue;
        }
        c.eax = length & ~0xFFu;
        c.ecx = ecx;
        c.edx = edx;
        return;
    }
    kernel::W32(value_out, value);
    kernel::W32(length_out, length);
    c.eax = Low8(length, 1);
    c.ecx = value;
    c.edx = value_out;
}

// UIMeshList_ScaleXForAspect: every mesh of the list (edi: +0 the meshes, +8 the count) scaled in x about center
// (xmm0) by the wide (bl set, 0x83eb58) or narrow (0x83eb80) factor: each part's (+0x20, +0x28 the count) four corner
// x's (+0x40, +0x54, +0x68, +0x7c) and the mesh's own x (+0x14). The registers as the game's loop leaves them
void UIMeshList_ScaleXForAspect(uint32_t list, bool wide, float center) {
    X86Context& c = *t_ctx;
    const int32_t count = at<int32_t>(list, 8);
    c.eax = uint32_t(count);
    if (count <= 0) return;
    const float wide_scale = g(0x0083EB58);
    const float narrow_scale = g(0x0083EB80);
    const float scale = wide ? wide_scale : narrow_scale;
    float x = 0.0f;
    uint32_t mesh = 0, part_index = 0;
    for (int32_t i = 0; i < at<int32_t>(list, 8); i++) {
        mesh = at<uint32_t>(at<uint32_t>(list, 0), uint32_t(i) * 4);
        part_index = 0;
        for (; part_index < at<uint32_t>(mesh, 0x28); part_index++) {
            const uint32_t part = at<uint32_t>(at<uint32_t>(mesh, 0x20), part_index * 4);
            for (uint32_t o : {0x40u, 0x54u, 0x68u, 0x7Cu}) {
                x = at<float>(part, o) - center;
                x = x * scale;
                x = x + center;
                at<float>(part, o) = x;
            }
        }
        x = at<float>(mesh, 0x14) - center;
        x = x * scale;
        x = x + center;
        at<float>(mesh, 0x14) = x;
    }
    c.eax = uint32_t(at<int32_t>(list, 8));
    c.ecx = mesh;
    c.edx = part_index;
    c.xmm[1] = {};
    c.xmm[1].f[0] = scale;
    c.xmm[2] = {};
    c.xmm[2].f[0] = wide_scale;
    c.xmm[3] = {};
    c.xmm[3].f[0] = narrow_scale;
    c.xmm[4] = {};
    c.xmm[4].f[0] = x;
}

// Panel_TrianglePairToQuad: triangle a (edi) and triangle b of an index list (16-bit, three per triangle) joined
// into a quad (out, four ints): a's corner that b does not share at out[0], the shared ones after it (in b's order of
// finding), b's corner that a does not share at out[3]. eax the number shared, ecx out, edx as the game leaves it
uint32_t Panel_TrianglePairToQuad(uint32_t indices, uint32_t a, uint32_t b, uint32_t out) {
    X86Context& c = *t_ctx;
    bool used[3] = {false, false, false};
    uint32_t count = 0;
    uint32_t edx = 0;
    for (uint32_t j = 0; j < 3; j++) {
        bool found = false;
        for (uint32_t i = 0; i < 3; i++) {
            if (used[i]) continue;
            const int16_t corner = kernel::G<int16_t>(indices + (a * 3 + j) * 2);
            if (corner == kernel::G<int16_t>(indices + (b * 3 + i) * 2)) {
                found = true;
                count++;
                used[i] = true;
                kernel::W32(out + count * 4, uint32_t(int32_t(corner)));
            }
        }
        if (!found) kernel::W32(out, uint32_t(int32_t(kernel::G<int16_t>(indices + (a * 3 + j) * 2))));
        edx = j + 1;
    }
    for (uint32_t i = 0; i < 3; i++) {
        edx = Low8(edx, used[i]);
        if (!used[i]) {
            edx = uint32_t(int32_t(kernel::G<int16_t>(indices + (b * 3 + i) * 2)));
            kernel::W32(out + 0xC, edx);
        }
    }
    c.ecx = out;
    c.edx = edx;
    return count;
}

// UIRoot_InitChapterTable: the chapter table (eax, 14 rows of 0x48 bytes) cleared, then each chapter's start values
// set. ecx 1, edx 2
void UIRoot_InitChapterTable(uint32_t table) {
    for (uint32_t o = 0; o < 14 * 0x48; o += 4) at<uint32_t>(table, o) = 0;
    static constexpr struct {
        uint16_t offset;
        uint8_t value;
    } kStart[] = {
        {0xB8, 3},  {0x148, 3}, {0x48, 2},  {0x4C, 2},  {0x54, 1},  {0x58, 2},  {0x5C, 1},  {0x60, 1},  {0x64, 2},
        {0x70, 2},  {0x74, 2},  {0x78, 1},  {0x88, 4},  {0x8C, 2},  {0xBC, 1},  {0xC4, 1},  {0xD4, 2},  {0xD8, 1},
        {0xEC, 1},  {0xF0, 1},  {0xF4, 1},  {0x100, 6}, {0x11C, 2}, {0x164, 2}, {0x174, 1}, {0x194, 4}, {0x1AC, 2},
        {0x1B0, 1}, {0x1B4, 1}, {0x1B8, 1}, {0x1D0, 1}, {0x1D8, 1}, {0x1DC, 2}, {0x1E8, 2}, {0x1F4, 2}, {0x1FC, 1},
        {0x20C, 1}, {0x220, 1}, {0x23C, 2}, {0x248, 1}, {0x24C, 1}, {0x264, 1}, {0x268, 1}, {0x284, 2}, {0x29C, 1},
        {0x2A8, 1}, {0x2B0, 1}, {0x2C0, 1}, {0x2C8, 1}, {0x2CC, 2}, {0x2FC, 1}, {0x310, 1}, {0x314, 2}, {0x31C, 1},
        {0x338, 1}, {0x35C, 2}, {0x3A0, 1}, {0x3A4, 2}, {0x3CC, 1}, {0x3E4, 1}, {0x3EC, 2},
    };
    for (const auto& s : kStart) at<uint32_t>(table, s.offset) = s.value;
    t_ctx->ecx = 1;
    t_ctx->edx = 2;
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
}  // namespace decomp

// the time in eax; the two copies are the same code
DECOMP_FUNC(0030CD70) {
    ctx.eax = decomp::FE_FormatPlayTime(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0030D0B0) {
    ctx.eax = decomp::FE_FormatPlayTime(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the seconds in eax, the four pointers on the stack (ret 0x10); the two copies are the same code
DECOMP_FUNC(0030CDF0) {
    decomp::FE_SplitPlayTime(int32_t(ctx.eax), decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                             decomp::Arg(ctx, 3));
    ctx.esp += 4 + 0x10;
}

DECOMP_FUNC(0030D140) {
    decomp::FE_SplitPlayTime(int32_t(ctx.eax), decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                             decomp::Arg(ctx, 3));
    ctx.esp += 4 + 0x10;
}

// the token in eax, the text in ecx, then the value's pointer, the value and the length's pointer on the stack
DECOMP_FUNC(0030F9B0) {
    decomp::UI_MatchButtonToken(ctx.eax, ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the list in edi, wide in bl, the center in xmm0
DECOMP_FUNC(003216E0) {
    decomp::UIMeshList_ScaleXForAspect(ctx.edi, (ctx.ebx & 0xFF) != 0, ctx.xmm[0].f[0]);
    decomp::ReturnCdecl(ctx);
}

// triangle a in edi; the indices, triangle b and the quad on the stack
DECOMP_FUNC(003101D0) {
    ctx.eax = decomp::Panel_TrianglePairToQuad(decomp::Arg(ctx, 0), ctx.edi, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the table in eax
DECOMP_FUNC(00312F60) {
    decomp::UIRoot_InitChapterTable(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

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
