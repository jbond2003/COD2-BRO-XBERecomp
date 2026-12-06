// The client game's view and drawing helpers, decompiled. Adapted from cgame.cpp of SmokeDoggy044's CoD2 BRO custom
// engine (GPL-2.0-or-later, used here under GPL-3.0); names and addresses are his. Each function was checked against
// the game's own code; where his version adds a feature of his engine, this one keeps the game's behaviour.
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {
namespace {

constexpr uint32_t kVa = 0x002A93D0;          // va(format, ...)

// a call that leaves eax, ecx and edx as the callee leaves them (the caller reads them on); the regs set first
uint32_t CallLeave(uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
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

namespace {

constexpr uint32_t kSnapshot = 0x00971AA8;      // cg.snap
constexpr uint32_t kTime = 0x0097253C;          // cg.time
constexpr uint32_t kWeaponDefs = 0x0095F4D8;    // bg_weaponDefs (pointers)
constexpr uint32_t kHudElems = 0x0094CC88;      // the 16 client HUD elements, 0x7c bytes each
constexpr uint32_t kSelectWeapon = 0x002CDE20;  // CG_SelectWeapon(esi weapon)
constexpr uint32_t kCycleWeapon = 0x0027DCB0;   // CG_CycleWeapon(forward, 0)
constexpr uint32_t kSetVmCvar = 0x0029FE40;     // the vmCvar (argument) set to the text in eax
constexpr uint32_t kArgv = 0x002794B0;          // CG_Argv(eax index)

// whether a weapon command may run: a snapshot, no 0x4000 in ps flags (0x0097257c) and none of mask in the weapon
// state (0x00972610)
bool WeaponCommandAllowed(uint32_t mask) {
    if (title_global<uint32_t>(kSnapshot) == 0) return false;
    if (title_global<uint32_t>(0x0097257C) & 0x4000) return false;
    return (title_global<uint32_t>(0x00972610) & mask) == 0;
}

// weapon switches wait cg_weaponCycleDelay (0x0094abb4) since the last one (the vmCvar 0x0094c230, its value +0xc)
bool WeaponCycleReady() {
    return Wrap(uint32_t(title_global<int32_t>(kTime)) - title_global<uint32_t>(0x0094C23C)) >=
           title_global<int32_t>(0x0094ABB4);
}

// "prevweap" / "nextweap"
void CycleCommand(uint32_t forward) {
    if (!WeaponCommandAllowed(0x100000) || !WeaponCycleReady()) return;
    const uint32_t text = Call(kVa, {0x0082DED4, uint32_t(title_global<int32_t>(kTime))});  // "%i"
    CallEax(kSetVmCvar, text, {0x0094C230});
    Call(kCycleWeapon, {forward, 0});
}

}  // namespace

void CG_PrevWeapon_f() { CycleCommand(0); }
void CG_NextWeapon_f() { CycleCommand(1); }

// "weapon <name or number>": the weapon of that name (its hash looked up), else the number, selected
void CG_Weapon_f() {
    if (!WeaponCommandAllowed(0x100000)) return;
    const uint32_t name = CallEax(kArgv, 1, {});
    uint32_t weapon = 0;
    if (name != 0 && at<uint8_t>(name, 0) != 0) {
        const uint32_t hash = CallReg(&X86Context::edx, name, 0x00292FE0, {});  // Com_HashKeyNoCase
        weapon = CallReg(&X86Context::esi, hash, 0x002ACB00, {}) & 0xFF;        // BG_FindWeaponIndexForHash
    }
    if (weapon == 0) {
        weapon = Call(kAtol, {CallEax(kArgv, 1, {})});
        if (weapon == 0) return;
    }
    CallReg(&X86Context::esi, weapon, kSelectWeapon, {});
}

// "weapalt": the current weapon's (0x00947fa4) alternate (def +0x718) if the player has it; without one a message
void CG_AltWeapon_f() {
    if (!WeaponCommandAllowed(0x106000) || !WeaponCycleReady()) return;
    const uint32_t def = at<uint32_t>(title_global<uint32_t>(kWeaponDefs), title_global<uint32_t>(0x00947FA4) * 4);
    const uint32_t alternate = at<uint32_t>(def, 0x718);
    if (alternate == 0) {
        Call(0x002D03C0, {0x00838794, 0x00838B84, 0});  // SEH_LocalizeTextMessage
        return;
    }
    if (CG_HasWeapon(int32_t(alternate))) CallReg(&X86Context::esi, alternate, kSelectWeapon, {});
}

// the grenades the player carries: clip (0x009727d0 by def +0x5a0) and stock (0x00972660 by def +0x598) of each
// weapon he has whose class (def +0x98) is 5
uint32_t CG_GetGrenadeAmmoCount() {
    uint32_t total = 0;
    const int32_t last = title_global<int32_t>(0x0095F4D4);
    const uint32_t defs = title_global<uint32_t>(kWeaponDefs);
    for (int32_t weapon = 1; weapon <= last; weapon++) {
        if (!CG_HasWeapon(weapon)) continue;
        const uint32_t def = at<uint32_t>(defs, uint32_t(weapon) * 4);
        if (at<int32_t>(def, 0x98) != 5) continue;
        total += title_global<uint32_t>(0x009727D0 + at<uint32_t>(def, 0x5A0) * 4) +
                 title_global<uint32_t>(0x00972660 + at<uint32_t>(def, 0x598) * 4);
    }
    return total;
}

// whether the view weapon's anims 4..22 (the tree's anim indices, esi +0x18) are all done and the ADS fraction
// (0x009725d8) is not between 0.01 and 0.99: an anim (0x00965d00 + index * 0x30) still runs when its time +0 has not
// passed +4, is not 1 and its frame +8 is not past +0xa. Not done: the weapon's +0x80 (edi) set to -1. eax: the
// last anim index read with the answer in its low byte (as the game's code leaves it); ecx and edx as well
uint32_t CG_ViewWeaponAnimsFinished(uint32_t tree, uint32_t weapon, uint32_t& ecx, uint32_t& edx) {
    const float one = g(0x0083EB20);
    uint32_t eax = 0;
    for (edx = 4; edx < 0x17; edx++) {
        eax = at<uint16_t>(tree, 0x18 + edx * 2);
        if (eax == 0) continue;
        ecx = 0x00965D00 + eax * 0x30;
        const float now = at<float>(ecx, 0);
        if (at<float>(ecx, 4) > now) continue;
        if (now == one) {
            eax = (eax & 0xFFFF00FFu) | 0x4200;  // lahf after ucomiss: equal
            continue;
        }
        eax = at<uint16_t>(ecx, 8);
        if (at<int16_t>(ecx, 8) <= at<int16_t>(ecx, 0xA)) {
            at<int32_t>(weapon, 0x80) = -1;
            return eax & ~0xFFu;
        }
    }
    const float ads = g(0x009725D8);
    if (ads > g(0x0083EB94) && g(0x0083ED08) > ads) {
        at<int32_t>(weapon, 0x80) = -1;
        return eax & ~0xFFu;
    }
    return (eax & ~0xFFu) | 1;
}

// the weapon def of what the player holds: in a vehicle or turret (weapon state 0x6000) the def of the entity
// (handle 0x009729b8 into the entity table 0x0097a968, 0x540 of them) and its weapon byte +3; on a turret
// (0x100000) the turret's entity (0x0095f534 +4 +0x1a0, a handle); else the weapon 0x009725d0. 0 without an entity
uint32_t CG_GetCurrentWeaponDef() {
    const uint32_t flags = title_global<uint32_t>(0x00972610);
    uint32_t ent;
    if (flags & 0x6000) {
        const uint32_t handle = title_global<uint32_t>(0x009729B8);
        const uint32_t index = handle & 0xFFF;
        if (int32_t(index) >= 0x540) return 0;
        if ((handle >> 12) != title_global<uint32_t>(0x0097A96C + index * 8)) return 0;
        ent = title_global<uint32_t>(0x0097A968 + index * 8);
    } else if (flags & 0x100000) {
        const uint32_t turret = at<uint32_t>(title_global<uint32_t>(0x0095F534), 4);
        if (turret == 0) return 0;
        ent = CallEax(0x00013860, turret + 0x1A0, {});  // G_EntHandleToEnt
    } else {
        return at<uint32_t>(title_global<uint32_t>(kWeaponDefs), title_global<uint32_t>(0x009725D0) * 4);
    }
    if (ent == 0) return 0;
    return at<uint32_t>(title_global<uint32_t>(kWeaponDefs), uint32_t(at<uint8_t>(ent, 3)) * 4);
}

// how far the ADS overlay shows (into *out): the ADS fraction (0x009725d8) past the weapon's (0x00972acc) overlay
// start, over its length (+0x62c zoomed in 0x00972a74, else +0x630); 1 when that is over 0.01. Only for a weapon
// with an overlay (+0x634 text or +0x638 material) and while aiming
uint32_t CG_GetAdsOverlayFraction(uint32_t out) {
    float f = g(0x009725D8);
    at<float>(out, 0) = 0.0f;
    const uint32_t weapon = title_global<uint32_t>(0x00972ACC);
    if (at<uint8_t>(at<uint32_t>(weapon, 0x634), 0) == 0 && at<uint32_t>(weapon, 0x638) == 0) return 0;
    if (f == 0.0f) return 0;
    const uint32_t field = title_global<uint32_t>(0x00972A74) != 0 ? 0x62C : 0x630;
    float start = g(0x0083EB20);
    start = start - at<float>(weapon, field);
    f = f - start;
    at<float>(out, 0) = f;
    if (f > 0.0f) {
        f = f / at<float>(title_global<uint32_t>(0x00972ACC), field);
        at<float>(out, 0) = f;
    }
    return !(g(0x0083EB94) >= at<float>(out, 0)) ? 1 : 0;
}

// a HUD element's defaults: in use, colour white (+0xc 1.0), font -1 (+0x1c), everything else that is drawn cleared
void HudElem_SetDefaults(uint32_t elem) {
    at<uint32_t>(elem, 0x0C) = title_global<uint32_t>(0x0083EB20);
    at<uint32_t>(elem, 0x00) = 1;
    for (uint32_t off : {0x04u, 0x08u, 0x10u, 0x14u, 0x18u}) at<uint32_t>(elem, off) = 0;
    at<int32_t>(elem, 0x1C) = -1;
    for (uint32_t off = 0x20; off <= 0x48; off += 4) at<uint32_t>(elem, off) = 0;
    at<float>(elem, 0x6C) = 0.0f;
    at<uint32_t>(elem, 0x5C) = 0;
    at<uint32_t>(elem, 0x60) = 0;
    at<float>(elem, 0x64) = 0.0f;
    at<uint32_t>(elem, 0x68) = 0;
}

// the first free client HUD element set to its defaults: its index, -1 when all 16 are in use
int32_t HudElem_Alloc() {
    for (int32_t i = 0; i < 16; i++) {
        const uint32_t elem = kHudElems + uint32_t(i) * 0x7C;
        if (at<uint32_t>(elem, 0) == 0) {
            HudElem_SetDefaults(elem);
            return i;
        }
    }
    return -1;
}

// every client HUD element freed and cleared
void HudElem_ClearAll() {
    for (uint32_t i = 0; i < 16; i++)
        if (at<uint32_t>(kHudElems, i * 0x7C) != 0) at<uint32_t>(kHudElems, i * 0x7C) = 0;
    std::memset(&title_global<uint8_t>(kHudElems), 0, 16 * 0x7C);
}

// the client HUD elements in use, sorted (qsort by 0x00275ab0, on the stack as the game's) and drawn in that order.
// eax: as the last call left it (each draw gets the one before's)
uint32_t CG_DrawHudElems() {
    GuestArray<uint32_t, 16> elems({});
    uint32_t n = 0;
    for (uint32_t elem = kHudElems; elem < kHudElems + 16 * 0x7C; elem += 0x7C)
        if (at<uint32_t>(elem, 0) != 0) at<uint32_t>(elems.addr(), n++ * 4) = elem;
    uint32_t eax = Call(0x001EF880, {elems.addr(), n, 4, 0x00275AB0});
    for (uint32_t i = 0; i < n; i++)
        eax = CallRegs(0x002820F0, {{&X86Context::eax, eax}, {&X86Context::ecx, at<uint32_t>(elems.addr(), i * 4)}}, {});
    return eax;
}

// whether the rumble with that id plays on either motor: the two lists of the rumble system (rumble +8 + 16 * motor,
// the end sentinel 4 past the head; each node +0 next, +8 id). eax with the answer in its low byte, ecx and edx as
// the game's code leaves them
uint32_t Rumble_IsActive(uint32_t rumble, uint32_t id, uint32_t& ecx, uint32_t& edx) {
    uint32_t eax = 0;
    edx = rumble + 8;
    for (int motor = 0; motor < 2; motor++, edx += 0x10) {
        ecx = at<uint32_t>(edx, 0);
        eax = ecx != 0 ? at<uint32_t>(ecx, 0) : 0;
        if (ecx == edx + 4 || eax == 0) continue;
        do {
            if (at<uint32_t>(ecx, 8) == id) return (eax & ~0xFFu) | 1;
            ecx = eax;
            eax = at<uint32_t>(eax, 0);
        } while (eax != 0);
    }
    return eax & ~0xFFu;
}

// CG_SelectWeapon: unless weapon changes are locked (0x0095f91f), cg_weaponCycleDelay's stamp (the vmCvar 0x0094c230)
// set to cg.time; then, for a weapon other than the current one (0x00947fa4), the weapon vmCvar (0x00947f98) set to
// it and, unless it is the current weapon's alternate (def +0x718), the vmCvar 0x0094a3b8 set to "0". eax: 1 when it
// was selected
uint32_t CG_SelectWeapon(uint32_t weapon) {
    if (title_global<uint8_t>(0x0095F91F) != 0) return 0;
    const auto set_vm_cvar = [](uint32_t vm, uint32_t text) {
        Call(kCvarSet2, {title_global<uint32_t>(0x00940A10 + title_global<uint32_t>(vm) * 0x2C), text, 1});
        CallReg(&X86Context::ebx, vm, kCvarUpdate, {});
    };
    set_vm_cvar(0x0094C230, Call(kVa, {0x0082DED4, uint32_t(title_global<int32_t>(kTime))}));  // "%i"
    const uint32_t current = title_global<uint32_t>(0x00947FA4);
    if (current == weapon) return 0;
    const bool alternate =
        weapon != 0 && weapon == at<uint32_t>(at<uint32_t>(title_global<uint32_t>(kWeaponDefs), current * 4), 0x718);
    set_vm_cvar(0x00947F98, Call(kVa, {0x0082DED4, weapon}));
    if (!alternate) set_vm_cvar(0x0094A3B8, 0x0082E058);  // "0"
    return 1;
}

// whether none of the view weapon's four blend anims (the tree's indices +0x2a, +0x2c, +0x30, +0x2e) has weight
// (anim +0x14, 0x00965d00 + index * 0x30). eax: as the game's code leaves it, the answer in its low byte (the high word
// from the eax it was given until an index is read, lahf's flags in its second byte); xmm1 the last weight read
uint32_t CG_ViewWeaponAnimsInactive(uint32_t tree, uint32_t eax, uint32_t& ecx, uint32_t& edx, X86Xmm& xmm1) {
    static constexpr uint32_t kSlots[4] = {0x2A, 0x2C, 0x30, 0x2E};
    for (int i = 0; i < 4; i++) {
        const uint32_t index = at<uint16_t>(tree, kSlots[i]);
        eax = (eax & 0xFFFF0000u) | index;
        if (index == 0) continue;
        const uint32_t anim = index * 0x30;
        if (i == 0 || i == 2) eax = anim;
        else eax = index;
        if (i == 1) edx = anim;
        if (i == 3) ecx = anim;
        const float weight = title_global<float>(0x00965D14 + anim);
        xmm1 = X86Xmm{};
        xmm1.f[0] = weight;
        const uint32_t ah = std::isnan(weight) ? 0x47 : weight < 0.0f ? 0x03 : weight > 0.0f ? 0x02 : 0x42;
        eax = (eax & 0xFFFF00FFu) | (ah << 8);
        if (ah != 0x42) return eax & ~0xFFu;
    }
    return (eax & ~0xFFu) | 1;
}

// "weaponslot <name or 1..6>": the weapon in that inventory slot (0x00972948), if the player has it
void CG_WeaponSlot_f() {
    if (!WeaponCommandAllowed(0x100000) || !WeaponCycleReady()) return;
    const uint32_t text = Call(kVa, {0x0082DED4, uint32_t(title_global<int32_t>(kTime))});  // "%i"
    CallEax(kSetVmCvar, text, {0x0094C230});
    int32_t slot = int32_t(CG_WeaponSlotFromName(CallEax(kArgv, 1, {})));
    if (slot == 0) slot = int32_t(Call(kAtol, {CallEax(kArgv, 1, {})}));
    if (slot <= 0 || slot >= 7) return;
    const int32_t weapon = title_global<int8_t>(0x00972948 + uint32_t(slot));
    if (weapon == 0) return;
    if (CG_HasWeapon(weapon)) CG_SelectWeapon(uint32_t(weapon));
}

// the next inventory slot's weapon (forward from slot 1, else back from 6) selected: a slot with a weapon, not slot 4
// when the 0x00929cd0 setting (+0x20) is on, and with ammo (clip + stock) when need_ammo. eax: 1 when one was
uint32_t CG_CycleWeaponSlot(uint32_t forward, uint32_t need_ammo) {
    const int32_t step = forward != 0 ? 1 : -1;
    int32_t slot = forward != 0 ? 1 : 6;
    const uint32_t setting = title_global<uint32_t>(0x00929CD0);
    const uint32_t defs = title_global<uint32_t>(kWeaponDefs);
    for (;;) {
        const int8_t weapon = title_global<int8_t>(0x00972948 + uint32_t(slot));
        if (weapon != 0 && !(at<uint32_t>(setting, 0x20) != 0 && slot == 4)) {
            bool take = need_ammo == 0;
            if (!take) {
                const uint32_t def = at<uint32_t>(defs, uint32_t(int32_t(weapon)) * 4);
                take = title_global<uint32_t>(0x009727D0 + at<uint32_t>(def, 0x5A0) * 4) +
                           title_global<uint32_t>(0x00972660 + at<uint32_t>(def, 0x598) * 4) != 0;
            }
            if (take) {
                CG_SelectWeapon(uint32_t(int32_t(title_global<int8_t>(0x00972948 + uint32_t(slot)))));
                return 1;
            }
        }
        slot += step;
        if (slot == 0 || slot == 7) return 0;
    }
}

// the view model anim trees of every weapon in use (0x0097606c, 0xc4 bytes each, +0x84 set) registered (0x002832b0)
// and started (0x002c3ae0 of the tree's first word); a weapon without one is a Com_Error (ERR_DROP). eax: the weapon
// count as last read
uint32_t CG_LoadViewModelAnimTrees() {
    uint32_t count = title_global<uint32_t>(0x0095F4D4);
    uint32_t info = 0x0097606C;
    for (int32_t weapon = 1; weapon <= int32_t(count); weapon++, info += 0xC4) {
        if (at<uint8_t>(info, 0x84) != 0) {
            Call(0x002832B0, {uint32_t(weapon)});
            if (at<uint32_t>(info, 0) == 0) Call(kComError, {1, 0x008387C4});
            Call(0x002C3AE0, {at<uint32_t>(at<uint32_t>(info, 0), 0), 0});
        }
        count = title_global<uint32_t>(0x0095F4D4);
    }
    return count;
}

// the DObj handle of a weapon's model (cg_weaponInfo 0x00975fa8, 0xc4 bytes each: +0x00 the weapon's model data, its
// handle at +0x8c) into out; 0 for a weapon without one. ecx: the handle (the caller hands eax and ecx on as they are)
uint32_t WeaponModel_GetDObjHandle(uint32_t weapon, uint32_t out) {
    uint32_t handle = title_global<uint32_t>(0x00975FA8 + weapon * 0xC4);
    if (handle != 0) handle = at<uint32_t>(handle, 0x8C);
    title_global<uint32_t>(out) = handle;
    return handle;
}

// seconds as whole milliseconds the game's way: x87 seconds * 1000 (0x83eb9c) at the game's precision, the CRT's
// rounding (0x1ef3fd) on the double, then _ftol
int32_t HudElem_SecondsToMs(float seconds) {
    const double ms = X87(double(seconds) * double(g(0x0083EB9C)));
    const uint64_t b = std::bit_cast<uint64_t>(ms);
    CallLeave(0x001EF3FD, {}, {uint32_t(b), uint32_t(b >> 32)});
    return int32_t(CallLeave(0x001F0BF4, {}, {}));
}

// HudElem_SetTimerKind: hud element index (0x94cc88, 0x7c bytes each) becomes a timer of a kind running for seconds:
// its fields cleared, the kind at +0, its time (+0x5c) cg.time 0x98540c plus the milliseconds. A time not above 0
// formats "time %g should be > 0" (unless kind 5) and goes on. The game keeps the milliseconds in its kind argument's
// slot (kind_slot). eax the time, ecx and edx as the calls leave them
void HudElem_SetTimerKind(uint32_t index, int32_t kind, float seconds, uint32_t kind_slot) {
    const uint32_t e = 0x0094CC88 + index * 0x7C;
    const int32_t ms = HudElem_SecondsToMs(seconds);
    kernel::W32(kind_slot, uint32_t(ms));
    if (ms <= 0 && kind != 5) {
        const double s = X87(double(ms) * double(g(0x0083EB4C)));
        const uint64_t b = std::bit_cast<uint64_t>(s);
        CallLeave(kVa, {}, {0x008323F4, uint32_t(b), uint32_t(b >> 32)});
    }
    for (uint32_t o : {0x30u, 0x34u, 0x38u, 0x3Cu, 0x40u, 0x44u, 0x48u, 0x60u, 0x68u}) at<uint32_t>(e, o) = 0;
    at<int32_t>(e, 0) = kind;
    at<float>(e, 0x64) = 0.0f;
    const uint32_t time = title_global<uint32_t>(0x0098540C) + uint32_t(ms);
    at<uint32_t>(e, 0x5C) = time;
    t_ctx->eax = time;
}

// HudElem_SetShaderTimer: hud element index becomes a timer of a kind drawn with a shader (RE_RegisterShader of name,
// +0x38) of width and height (+0x30, +0x34): it runs for seconds (its time +0x5c, cg.time 0x98540c plus them) and
// fades over fade seconds (+0x60); its other fields cleared. eax, ecx, edx and xmm0 as the game leaves them
void HudElem_SetShaderTimer(uint32_t index, int32_t kind, uint32_t name, float seconds, float fade, uint32_t width,
                            uint32_t height) {
    const uint32_t e = 0x0094CC88 + index * 0x7C;
    const int32_t ms = HudElem_SecondsToMs(seconds);
    const int32_t fade_ms = HudElem_SecondsToMs(fade);
    const uint32_t shader = CallReg(&X86Context::edx, name, 0x0023EC30, {});
    for (uint32_t o : {0x3Cu, 0x40u, 0x44u, 0x48u, 0x68u}) at<uint32_t>(e, o) = 0;
    at<int32_t>(e, 0) = kind;
    at<uint32_t>(e, 0x38) = shader;
    at<int32_t>(e, 0x60) = fade_ms;
    at<float>(e, 0x64) = 0.0f;
    const uint32_t time = title_global<uint32_t>(0x0098540C) + uint32_t(ms);
    at<uint32_t>(e, 0x5C) = time;
    at<uint32_t>(e, 0x30) = width;
    at<uint32_t>(e, 0x34) = height;
    X86Context& c = *t_ctx;
    c.eax = width, c.ecx = height, c.edx = time;
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0;
}

// CG_CycleOwnedWeapon: the next weapon the player owns (the bits 0x972940) and can use (not BG_PlayerHasWeapon's
// refusal 0x2b5400 with 1, not 0x2b52b0; the player state 0x972550), forward from weapon 1 (eax set) or back from the
// last (0x95f4d4); with need_ammo set it must also have ammo (clip 0x9727d0 plus reserve 0x972660 by the weapon def's
// +0x5a0 and +0x598; the game tries the same weapon again while it has none). It is selected (0x2cde20, esi) and 1
// returned; 0 when the walk ends
uint32_t CG_CycleOwnedWeapon(uint32_t forward, uint32_t need_ammo) {
    int32_t step;
    uint32_t w;
    if (forward != 0) step = 1, w = 1;
    else step = -1, w = title_global<uint32_t>(0x0095F4D4);
    for (;;) {
        const bool owned = (title_global<uint32_t>(0x00972940 + uint32_t(int32_t(w) >> 5) * 4) & (1u << (w & 0x1F))) != 0;
        if (owned && CallReg(&X86Context::edi, 0x00972550, 0x002B5400, {w, 1}) == 0 &&
            CallRegs(0x002B52B0, {{&X86Context::ecx, w}, {&X86Context::esi, 0x00972550}}, {}) == 0) {
            bool usable = need_ammo == 0;
            if (!usable) {
                const uint32_t def = at<uint32_t>(title_global<uint32_t>(0x0095F4D8), w * 4);
                usable = title_global<uint32_t>(0x009727D0 + at<uint32_t>(def, 0x5A0) * 4) +
                             title_global<uint32_t>(0x00972660 + at<uint32_t>(def, 0x598) * 4) != 0;
            }
            if (usable) {
                CallReg(&X86Context::esi, w, 0x002CDE20, {});
                return 1;
            }
            continue;
        }
        w += uint32_t(step);
        if (w == 0 || w == title_global<uint32_t>(0x0095F4D4)) return 0;
    }
}

// HudElem_SubstituteLabel: a hud element's label (layout edi: +0x10 the text, +0x18 the value text) with its value put
// in place of the first "%s", into buffer (at most size - 1 characters, edx); the value text becomes the buffer, the
// text "", and the label's x offset (+0x14) is added into +0x1c and cleared. eax the length, ecx where the text was
// left off, xmm0 zero
uint32_t HudElem_SubstituteLabel(uint32_t size, uint32_t layout, uint32_t buffer) {
    const int32_t max = int32_t(size - 1);
    int32_t n = 0;
    uint32_t src = 0;
    if (max > 0) {
        for (;;) {
            const uint32_t text = at<uint32_t>(layout, 0x10);
            const uint8_t ch = at<uint8_t>(text, src);
            if (ch == 0) break;
            if (ch == '%' && at<uint8_t>(text, src + 1) == 's') {
                src += 2;
                break;
            }
            n++;
            at<uint8_t>(buffer, src) = ch;
            src++;
            if (n >= max) break;
        }
    }
    if (n < max) {
        for (uint32_t i = 0; n < max; i++) {
            const uint8_t ch = at<uint8_t>(at<uint32_t>(layout, 0x18), i);
            if (ch == 0) break;
            at<uint8_t>(buffer, uint32_t(n)) = ch;
            n++;
        }
        while (n < max) {
            const uint8_t ch = at<uint8_t>(at<uint32_t>(layout, 0x10), src);
            if (ch == 0) break;
            at<uint8_t>(buffer, uint32_t(n)) = ch;
            n++;
            src++;
        }
    }
    at<uint8_t>(buffer, uint32_t(n)) = 0;
    const float x = at<float>(layout, 0x1C) + at<float>(layout, 0x14);
    at<uint32_t>(layout, 0x18) = buffer;
    at<float>(layout, 0x1C) = x;
    at<uint32_t>(layout, 0x10) = 0x0082DFEB;
    at<float>(layout, 0x14) = 0.0f;
    X86Context& ctx = *t_ctx;
    ctx.ecx = src;
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;
    return uint32_t(n);
}

// CG_CheckAmmo: the low ammo warning state (0x972eb4) from the player state (0x971aa8): the reserve ammo (+0x120 by
// each owned weapon's def +0x598; the weapons +0x400) of weapons 1 to the count (0x95f4d4) summed, 1000 each: 0 at 5000
// or more, 1 for some, 2 for none. The game skips it all when no weapon is owned, +0x404 is 0 and two words of its
// stack (a local never written and its return address) are 0, so in practice never: stack is the entry esp
void CG_CheckAmmo(uint32_t stack) {
    const uint32_t ps = title_global<uint32_t>(0x00971AA8);
    const uint32_t weapons = at<uint32_t>(ps, 0x400);
    if (weapons == 0 && at<uint32_t>(ps, 0x404) == 0 && kernel::R32(stack - 4) == 0 && kernel::R32(stack) == 0) return;
    const int32_t count = title_global<int32_t>(0x0095F4D4);
    uint32_t sum = 0;
    for (int32_t i = 1; i < count; i++) {
        if (!(weapons & (1u << (i & 31)))) continue;
        const uint32_t def = at<uint32_t>(title_global<uint32_t>(0x0095F4D8), uint32_t(i) * 4);
        sum += at<uint32_t>(ps, 0x120 + at<uint32_t>(def, 0x598) * 4) * 1000u;
        if (Wrap(sum) >= 5000) {
            title_global<uint32_t>(0x00972EB4) = 0;
            return;
        }
    }
    title_global<uint32_t>(0x00972EB4) = sum != 0 ? 1 : 2;
}

// CG_DrawHudElemAlignedText: a hud element's text drawn (the renderer's text draw 0x928578) unless paused (0x95f919):
// the layout (eax: +0 x, +4 the left edge, +0xc the width, +0x20 font, +0x24 scale, +0x28 y base, +0x2c its last
// argument, +0x30 the colour) placed by the element's alignment (+0x18: 0 left, 1 centred, 2 right) from its +0x28
void CG_DrawHudElemAlignedText(uint32_t layout, uint32_t text, uint32_t elem) {
    if (title_global<uint8_t>(0x0095F919) != 0) return;
    const float base = at<float>(layout, 0x28);
    float offset;
    switch (at<uint32_t>(elem, 0x18)) {
    case 0: offset = at<float>(layout, 4); break;
    case 1:
        offset = at<float>(layout, 0x0C) - base;
        offset = offset * g(0x0083EB24);
        offset = offset + at<float>(layout, 4);
        break;
    case 2:
        offset = at<float>(layout, 0x0C) + at<float>(layout, 4);
        offset = offset - base;
        break;
    default: offset = 0.0f; break;
    }
    const float y = at<float>(layout, 0x28) + offset;
    t_ctx->eax = Call(title_global<uint32_t>(0x00928578),
                      {at<uint32_t>(layout, 0), Bits(y), at<uint32_t>(layout, 0x20), at<uint32_t>(layout, 0x24), layout + 0x30,
                       text, at<uint32_t>(layout, 0x2C), 0, 3});
}

// CG_ShareWeaponTagBModels: a weapon model's (esi) tags (+0x10 the count, +0x14 12-byte entries, the name first) and
// their brush models (+0x28 the count, +0x2c the models): the model of the last tag named "tag_b" (_stricmp) is given
// to every tag whose name starts with "tag_b" (_strnicmp, 5) and has none. An index past either count reads entry 0.
// eax the tag count
uint32_t CG_ShareWeaponTagBModels(uint32_t info) {
    const auto tag_name = [info](uint32_t i) {
        return at<uint32_t>(at<uint32_t>(info, 0x14), (i < at<uint32_t>(info, 0x10) ? i : 0) * 12);
    };
    const auto bmodel = [info](uint32_t i) -> uint32_t& {
        return at<uint32_t>(at<uint32_t>(info, 0x2C), (i < at<uint32_t>(info, 0x28) ? i : 0) * 4);
    };
    uint32_t shared = 0;
    for (int32_t i = 0; i < at<int32_t>(info, 0x10); i++) {
        if (Call(kStricmp, {tag_name(uint32_t(i)), 0x0083898C}) == 0) shared = bmodel(uint32_t(i));
    }
    if (shared == 0) return at<uint32_t>(info, 0x10);
    for (int32_t i = 0; i < at<int32_t>(info, 0x10); i++) {
        if (Call(0x001F1486, {tag_name(uint32_t(i)), 0x0083898C, 5}) != 0) continue;
        if (bmodel(uint32_t(i)) == 0) bmodel(uint32_t(i)) = shared;
    }
    return at<uint32_t>(info, 0x10);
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

DECOMP_FUNC(0027E0D0) {
    decomp::CG_PrevWeapon_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027E130) {
    decomp::CG_NextWeapon_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027C220) {
    decomp::CG_Weapon_f();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027E190) {
    decomp::CG_AltWeapon_f();
    decomp::ReturnCdecl(ctx);
}

// the count in eax
DECOMP_FUNC(0027A240) {
    ctx.eax = decomp::CG_GetGrenadeAmmoCount();
    decomp::ReturnCdecl(ctx);
}

// the anim tree in esi, the weapon in edi; the answer in al
DECOMP_FUNC(00276C70) {
    ctx.eax = decomp::CG_ViewWeaponAnimsFinished(ctx.esi, ctx.edi, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the def in eax
DECOMP_FUNC(002BC750) {
    ctx.eax = decomp::CG_GetCurrentWeaponDef();
    decomp::ReturnCdecl(ctx);
}

// the fraction's float in ecx; the answer in eax
DECOMP_FUNC(002765F0) {
    ctx.eax = decomp::CG_GetAdsOverlayFraction(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the element in eax (ecx 0 and xmm0 cleared after, as the game's code leaves them)
DECOMP_FUNC(002F6080) {
    decomp::HudElem_SetDefaults(ctx.eax);
    ctx.ecx = 0;
    ctx.xmm[0] = X86Xmm{};
    decomp::ReturnCdecl(ctx);
}

// the index in eax (ecx the element or past the last, edx 0, xmm0 cleared when one was found)
DECOMP_FUNC(002F6160) {
    const int32_t index = decomp::HudElem_Alloc();
    ctx.eax = uint32_t(index), ctx.edx = 0;
    if (index >= 0) {
        ctx.ecx = 0x0094CC88 + uint32_t(index) * 0x7C;
        ctx.xmm[0] = X86Xmm{};
    } else {
        ctx.ecx = 16 * 0x7C;
    }
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0024AD30) {
    decomp::HudElem_ClearAll();
    ctx.eax = 0, ctx.ecx = 0;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00284B90) {
    ctx.eax = decomp::CG_DrawHudElems();
    decomp::ReturnCdecl(ctx);
}

// the rumble system in edx, the id on the stack (ret 4); the answer in al
DECOMP_FUNC(00298C50) {
    ctx.eax = decomp::Rumble_IsActive(ctx.edx, decomp::Arg(ctx, 0), ctx.ecx, ctx.edx);
    ctx.esp += 4 + 4;
}

// the weapon in esi; eax 1 when selected
DECOMP_FUNC(002CDE20) {
    ctx.eax = decomp::CG_SelectWeapon(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the anim tree in ecx; the answer in al
DECOMP_FUNC(00276BD0) {
    ctx.eax = decomp::CG_ViewWeaponAnimsInactive(ctx.ecx, ctx.eax, ctx.ecx, ctx.edx, ctx.xmm[1]);
    ctx.xmm[0] = X86Xmm{};
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0027C170) {
    decomp::CG_WeaponSlot_f();
    decomp::ReturnCdecl(ctx);
}

// forward in eax, need_ammo in ebx; eax 1 when a weapon was selected
DECOMP_FUNC(0027C060) {
    ctx.eax = decomp::CG_CycleWeaponSlot(ctx.eax, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00285DA0) {
    ctx.eax = decomp::CG_LoadViewModelAnimTrees();
    decomp::ReturnCdecl(ctx);
}

// the weapon in ecx, out in eax
DECOMP_FUNC(00278E30) {
    ctx.ecx = decomp::WeaponModel_GetDObjHandle(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the index in eax; kind and seconds on the stack
DECOMP_FUNC(002FB500) {
    decomp::HudElem_SetTimerKind(ctx.eax, int32_t(decomp::Arg(ctx, 0)), decomp::ArgF(ctx, 1), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// the index in eax; kind, name, seconds, fade, width and height on the stack
DECOMP_FUNC(00301D30) {
    using decomp::Arg;
    decomp::HudElem_SetShaderTimer(ctx.eax, int32_t(Arg(ctx, 0)), Arg(ctx, 1), decomp::ArgF(ctx, 2), decomp::ArgF(ctx, 3),
                                   Arg(ctx, 4), Arg(ctx, 5));
    decomp::ReturnCdecl(ctx);
}

// forward in eax; need ammo on the stack
DECOMP_FUNC(0027BFB0) {
    ctx.eax = decomp::CG_CycleOwnedWeapon(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the size in edx, the layout in edi, the buffer on the stack
DECOMP_FUNC(00275B60) {
    ctx.eax = decomp::HudElem_SubstituteLabel(ctx.edx, ctx.edi, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// no arguments (the game reads two words of its stack, see above)
DECOMP_FUNC(002793F0) {
    decomp::CG_CheckAmmo(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the layout in eax; the text and the element on the stack
DECOMP_FUNC(00277700) {
    decomp::CG_DrawHudElemAlignedText(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the weapon model in esi
DECOMP_FUNC(00278D80) {
    ctx.eax = decomp::CG_ShareWeaponTagBModels(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// AtExit_ReleaseScriptString_975810: at exit, the HUD's objective message (a script string at 0x975810) released by
// the game's jmp to ScriptString_Release (ecx the string), at the caller's depth: its return address in the dead
// return slot, put back after; eax, ecx and edx as the release leaves them
DECOMP_FUNC(00379B20) {
    const uint32_t return_slot = kernel::R32(ctx.esp);
    ctx.esp += 4;
    decomp::CallLeave(0x0011D640, {{&X86Context::ecx, 0x00975810}}, {});
    ctx.esp -= 4;
    kernel::W32(ctx.esp, return_slot);
    decomp::ReturnCdecl(ctx);
}
