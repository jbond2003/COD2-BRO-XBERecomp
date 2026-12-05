// The client game's view and drawing helpers, decompiled. Adapted from cgame.cpp of SmokeDoggy044's CoD2 BRO custom
// engine (GPL-2.0-or-later, used here under GPL-3.0); names and addresses are his. Each function was checked against
// the game's own code; where his version adds a feature of his engine, this one keeps the game's behaviour.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kVa = 0x002A93D0;          // va(format, ...)
constexpr uint32_t kCvarSet2 = 0x0029C030;    // Cvar_Set2(name, value, force)
constexpr uint32_t kCvarUpdate = 0x00296EC0;  // the cgame's cvar copy update (ebx: the vmCvar)
constexpr uint32_t kSetColor = 0x0092852C;    // the renderer's SetColor, a function pointer
constexpr uint32_t kStretchPic = 0x00928530;  // the renderer's DrawStretchPic, a function pointer

constexpr uint32_t kInfoValueForKey = 0x002B8F50;  // Info_ValueForKey(ecx string, edi key)
constexpr uint32_t kAtol = 0x001EEB81;
constexpr uint32_t kStrncpy = 0x001EED80;
constexpr uint32_t kSscanf = 0x001F07E1;
constexpr uint32_t kScriptStringEquals = 0x0011D7C0;  // (string, text)
constexpr uint32_t kScriptStringAssign = 0x0011DD20;  // thiscall (ecx string, text)

constexpr uint32_t kStricmp = 0x001F1443;          // _stricmp
constexpr uint32_t kTranslateString = 0x0027B9F0;  // CG_TranslateString(eax text, context)
constexpr uint32_t kComError = 0x002938F0;         // Com_Error(code, format, ...)

constexpr uint32_t kSinCos = 0x000110F0;          // SinCos(eax sin, ecx cos, radians)
constexpr uint32_t kDrawQuadFn = 0x0092853C;       // the renderer's quad draw (vertices, texture corners, material)

// the game's stack depth for the life of the scope, so that the calls made meanwhile run as deep as the game's own
struct StackDepth {
    uint32_t saved;
    explicit StackDepth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~StackDepth() { t_ctx->esp = saved; }
};

constexpr uint32_t kViewSize = 0x0094C1A0;  // vmCvar cg_viewsize: handle +0, integer +0xC

void SetViewSize(int32_t delta) {
    const uint32_t text = Call(kVa, {0x0082DED4, uint32_t(title_global<int32_t>(kViewSize + 0xC) + delta)});  // "%i"
    Call(kCvarSet2, {0x0083428C, text, 1});  // "cg_viewsize"
}

}  // namespace

// "sizedown" / "sizeup": cg_viewsize 10 smaller or bigger
void CG_SizeDown_f() { SetViewSize(-10); }
void CG_SizeUp_f() { SetViewSize(10); }

// Q3's CG_CalcVrect: cg_viewsize kept in 30..100 (the cvar set back and its copy updated), the refdef that percentage
// of the screen (0x0097589c x 0x009758a0), centred; its height times 0.85 ([0x0083f008]) while letterboxed
// (0x0094ad64); even sizes.
void CG_CalcVrect() {
    int32_t size = title_global<int32_t>(kViewSize + 0xC);
    const auto clamp_to = [](uint32_t text, int32_t value) {
        const uint32_t name = title_global<uint32_t>(0x00940A10 + title_global<uint32_t>(kViewSize) * 0x2C);
        Call(kCvarSet2, {name, text, 1});
        CallReg(&X86Context::ebx, kViewSize, kCvarUpdate, {});
        return value;
    };
    if (size < 30)
        size = clamp_to(0x00838A60, 30);  // "30"
    else if (size > 100)
        size = clamp_to(0x00834298, 100);  // "100"
    int32_t height_size = size;
    if (title_global<uint32_t>(0x0094AD64)) height_size = sse_cvtt(float(size) * g(0x0083F008));
    const int32_t width = title_global<int32_t>(0x0097589C), height = title_global<int32_t>(0x009758A0);
    const int32_t w = (width * size / 100) & ~1;
    const int32_t h = (height * height_size / 100) & ~1;
    title_global<int32_t>(0x00972B90) = (width - w) / 2;
    title_global<int32_t>(0x00972B94) = (height - h) / 2;
    title_global<int32_t>(0x00972B98) = w;
    title_global<int32_t>(0x00972B9C) = h;
}

// a rectangle of one colour in 640x480 HUD units, scaled to the screen by 0x009758b8 / 0x009758bc
void CG_FillRect(uint32_t color, float x, float y, float w, float h) {
    const uint32_t set_color = title_global<uint32_t>(kSetColor);
    Call(set_color, {color});
    const float sx = g(0x009758B8), sy = g(0x009758BC);
    Call(title_global<uint32_t>(kStretchPic), {Bits(x * sx), Bits(y * sy), Bits(w * sx), Bits(h * sy), 0, 0, 0,
                                               Bits(1.0f), title_global<uint32_t>(0x00975C3C)});  // white
    Call(set_color, {0});
}

// the black-out (cg.blackout alpha 0x00972f70, over 0x0083ed20) over the whole screen while 0x00971aa8 is set
void CG_DrawScreenBlackout() {
    const float alpha = g(0x00972F70);
    if (g(0x0083ED20) >= alpha || !title_global<uint32_t>(0x00971AA8)) return;
    GuestArray<float, 4> color({0.0f, 0.0f, 0.0f, alpha});
    CG_FillRect(color.addr(), 0.0f, 0.0f, 640.0f, 480.0f);
}

// the script's screen fade: from the colour 0x00972e8c to the colour 0x00972e9c, at rate 0x00972e88 per millisecond
// left until 0x00972e84 (cg.time 0x0097253c); at the end the fade colour stays, or the fade stops if it is clear
void CG_ScreenFade() {
    CG_DrawScreenBlackout();
    const float rate = g(0x00972E88);
    if (rate == 0.0f) return;
    float* current = &title_global<float>(0x00972E8C);
    const float* target = &title_global<float>(0x00972E9C);
    const int32_t left = Wrap(title_global<uint32_t>(0x00972E84) - title_global<uint32_t>(0x0097253C));
    if (left <= 0) {
        for (int i = 0; i < 4; i++) current[i] = target[i];
        if (current[3] == 0.0f) {
            title_global<float>(0x00972E88) = 0.0f;
            return;
        }
        CG_FillRect(0x00972E8C, 0.0f, 0.0f, 640.0f, 480.0f);
        return;
    }
    const float f = float(left) * rate;
    const float inv = g(0x0083EB20) - f;
    float color[4];
    for (int i = 0; i < 4; i++) {
        const float to = target[i] * inv;  // two steps, as the game rounds them (never fused)
        const float from = current[i] * f;
        color[i] = to + from;
    }
    if (color[3] == 0.0f) return;
    GuestArray<float, 4> c({color[0], color[1], color[2], color[3]});
    CG_FillRect(c.addr(), 0.0f, 0.0f, g(0x0083EC0C), g(0x0083EC08));  // 640 x 480
}

// the objective message (the ScriptString 0x00975810) shown for 3 s ([0x0083ec9c], timer 0x0095f65c); the same text
// while it still shows does not start it again
void CG_SetObjectiveMessage(uint32_t text) {
    float& timer = title_global<float>(0x0095F65C);
    if (!(0.0f >= timer) && (Call(kScriptStringEquals, {0x00975810, text}) & 0xFF)) return;
    timer = g(0x0083EC9C);
    CallReg(&X86Context::ecx, 0x00975810, kScriptStringAssign, {text});
}

// objective configstring index into the objective record 0x00972748 + index * 0x98: "state" (+0; turning 4 stamps
// +0x10 with cg.time), "str" (+0x18, up to 0x7f characters), "org" (+4, three floats) and "ring" (+0x14; a change
// stamps +0x10); an empty string or state 0 clears the record (+0x10 = -1)
void CG_ParseObjective(int32_t index) {
    uint32_t text = 0;  // an index out of range reads address 0, as the game does
    if (index >= 0 && index < 0x400) {
        const uint32_t string = title_global<uint32_t>(0x009606B8 + uint32_t(index) * 4);
        if (string) text = string + 6;
    }
    const uint32_t objective = 0x00972748 + uint32_t(index) * 0x98;
    int32_t& state = at<int32_t>(objective, 0);
    const auto value_for = [text](uint32_t key) {
        return CallRegs(kInfoValueForKey, {{&X86Context::ecx, text}, {&X86Context::edi, key}}, {});
    };
    const auto number = [](uint32_t v) { return at<char>(v, 0) ? int32_t(Call(kAtol, {v})) : 0; };
    bool clear;
    if (!at<char>(text, 0)) {
        state = 0;
        clear = true;
    } else {
        const int32_t old_state = state;
        state = number(value_for(0x00831B30));  // "state"
        if (old_state != 4 && state == 4) at<int32_t>(objective, 0x10) = title_global<int32_t>(0x0097253C);
        clear = state == 0;
    }
    if (clear) {
        at<float>(objective, 0x0C) = 0.0f;
        at<float>(objective, 0x08) = 0.0f;
        at<float>(objective, 0x04) = 0.0f;
        at<uint8_t>(objective, 0x18) = 0;
        at<int32_t>(objective, 0x10) = -1;
        at<int32_t>(objective, 0x14) = 0;
        return;
    }
    uint32_t v = value_for(0x00831A78);  // "str"
    if (!at<char>(v, 0)) {
        at<uint8_t>(objective, 0x18) = 0;
    } else {
        Call(kStrncpy, {objective + 0x18, v, 0x7F});
        at<uint8_t>(objective, 0x18 + 0x7F) = 0;
    }
    v = value_for(0x00831A2C);  // "org"
    if (!at<char>(v, 0)) {
        at<float>(objective, 0x0C) = 0.0f;
        at<float>(objective, 0x08) = 0.0f;
        at<float>(objective, 0x04) = 0.0f;
    } else {
        Call(kSscanf, {v, 0x00838C70, objective + 4, objective + 8, objective + 0x0C});  // "%f %f %f"
    }
    const int32_t old_ring = at<int32_t>(objective, 0x14);
    const int32_t ring = number(value_for(0x00831A24));  // "ring"
    at<int32_t>(objective, 0x14) = ring;
    if (old_ring != ring) at<int32_t>(objective, 0x10) = title_global<int32_t>(0x0097253C);
}


// whether the player has the weapon: its bit in the weapon bits 0x972940 (the index's sign kept in the word index)
uint32_t CG_HasWeapon(int32_t weapon) {
    return (title_global<uint32_t>(0x00972940 + uint32_t(weapon >> 5) * 4) & (1u << (weapon & 0x1F))) != 0 ? 1 : 0;
}

// the weapon slot (0..6) whose name (the table 0x8d23a8) the text is, ignoring case; 0 when none is
uint32_t CG_WeaponSlotFromName(uint32_t name) {
    for (uint32_t slot = 0; slot < 7; slot++)
        if (Call(kStricmp, {name, title_global<uint32_t>(0x008D23A8 + slot * 4)}) == 0) return slot;
    return 0;
}

// a HUD element's text: "" for index 0, else its config string (0x293 on, the text past its 6-byte header; address 0
// when out of range or unset) translated (0x27b9f0, eax the text, with the context 0x838cfc)
uint32_t CG_GetHudElemText(int32_t index) {
    if (index == 0) return 0x0082DFEB;
    const int32_t slot = Wrap(uint32_t(index) + 0x293);
    uint32_t text = 0;
    if (slot >= 0 && slot < 0x400) {
        const uint32_t string = title_global<uint32_t>(0x009606B8 + uint32_t(slot) * 4);
        if (string != 0) text = string + 6;
    }
    return CallEax(kTranslateString, text, {0x00838CFC});
}

// every weapon in use (bg_lastWeaponIndex 0x95f4d4 of them, 0xc4 bytes each from 0x97606c, +0x84 set) must have its
// view model's anim tree (+0): a Com_Error (ERR_DROP) otherwise
void CG_SaveViewModelAnimTrees() {
    const int32_t count = title_global<int32_t>(0x0095F4D4);
    if (count < 1) return;
    uint32_t model = 0x0097606C;
    for (int32_t i = count; i != 0; i--, model += 0xC4)
        if (at<uint8_t>(model, 0x84) && at<uint32_t>(model, 0) == 0) Call(kComError, {1, 0x008387F8});
}

// CG_DrawRotatedPic (xmm0: the angle in degrees): the rectangle x, y, w, h (640x480 units, scaled to the screen by
// 0x9758b8 / 0x9758bc) turned about its centre (sine and cosine from 0x110f0 of the angle x 0x83ed00 x 0x83ecfc) and
// drawn by the renderer's quad (0x92853c) with the texture corners 0x839a3c. The locals sit where the game has them.
uint32_t CG_DrawRotatedPic(float x, float y, float w, float h, uint32_t shader, float angle_deg) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t L = entry - 0x44;  // the game's esp after its sub esp, 0x40 and push ecx
    const float a0 = angle_deg * g(0x0083ED00);
    const float angle = a0 * g(0x0083ECFC);
    {
        StackDepth frame(0x40);  // the pushed ecx is the angle argument
        CallRegs(kSinCos, {{&X86Context::ecx, L + 4}, {&X86Context::eax, L + 8}}, {Bits(angle)});
    }
    const float sx = g(0x009758B8), sy = g(0x009758BC), half = g(0x0083EB24);
    const float s = at<float>(L, 8), c = at<float>(L, 4);
    const float sxw = sx * w;
    const float hw = sxw * half;
    const float sxx = sx * x;
    const float cx = sxx + hw;
    const float syh = sy * h;
    const float hh = syh * half;
    const float syy = sy * y;
    const float cy = syy + hh;
    const float ws = hw * s;
    const float wc = hw * c;
    const float hs = hh * s;
    const float hc = hh * c;
    const float m1 = g(0x0083EB34);
    const float wc1 = wc * g(0x0083EB20);
    const float left = cx - wc1;
    const float wsn = ws * m1;
    const float right = wc + cx;
    const float hcn = hc * m1;
    const float hsn = hs * m1;
    at<float>(L, 0x0C) = cx;
    at<float>(L, 0x18) = ws;
    at<float>(L, 0x20) = hc;
    const float v1a = hsn + hcn;
    const float v3a = hs + hcn;
    const float v5a = hc + hs;
    const float v7a = hc + hsn;
    at<float>(L, 0x24) = left - wsn;
    at<float>(L, 0x28) = v1a + cy;
    at<float>(L, 0x2C) = right - wsn;
    at<float>(L, 0x30) = v3a + cy;
    at<float>(L, 0x34) = right - ws;
    at<float>(L, 0x38) = v5a + cy;
    at<float>(L, 0x3C) = left - ws;
    const float last = v7a + cy;
    at<float>(L, 0x40) = last;
    ctx.xmm[0].u[0] = Bits(last), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    StackDepth frame(0x44);
    return CallEax(title_global<uint32_t>(kDrawQuadFn), shader, {L + 0x24, 0x00839A3C, shader});
}

}  // namespace decomp

// the text in esi
DECOMP_FUNC(002775F0) {
    decomp::CG_SetObjectiveMessage(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the index in eax
DECOMP_FUNC(0027ADE0) {
    decomp::CG_ParseObjective(int32_t(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00277E70) {
    decomp::CG_DrawScreenBlackout();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00277ED0) {
    decomp::CG_ScreenFade();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027BF50) {
    decomp::CG_SizeDown_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027BF80) {
    decomp::CG_SizeUp_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027C3F0) {
    decomp::CG_CalcVrect();
    decomp::ReturnCdecl(ctx);
}

// colour in eax, then x, y, w, h
DECOMP_FUNC(00277BD0) {
    decomp::CG_FillRect(ctx.eax, decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1), decomp::ArgF(ctx, 2), decomp::ArgF(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// the weapon in edx; the answer in eax
DECOMP_FUNC(00276900) {
    ctx.eax = decomp::CG_HasWeapon(int32_t(ctx.edx));
    decomp::ReturnCdecl(ctx);
}

// the name in edi; the slot in eax
DECOMP_FUNC(002ACB40) {
    ctx.eax = decomp::CG_WeaponSlotFromName(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the index in eax; the text in eax
DECOMP_FUNC(0027CC80) {
    ctx.eax = decomp::CG_GetHudElemText(int32_t(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00276B90) {
    decomp::CG_SaveViewModelAnimTrees();
    decomp::ReturnCdecl(ctx);
}

// x, y, w, h and the material on the stack, the angle in xmm0; eax as the renderer's quad left it
DECOMP_FUNC(0027CF40) {
    ctx.eax = decomp::CG_DrawRotatedPic(decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1), decomp::ArgF(ctx, 2),
                                        decomp::ArgF(ctx, 3), decomp::Arg(ctx, 4), ctx.xmm[0].f[0]);
    decomp::ReturnCdecl(ctx);
}
