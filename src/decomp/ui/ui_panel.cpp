// ui / ui_panel: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include <utility>
#include "decomp/regs.h"

// ---- from fe.cpp ----
// The front end's small helpers, decompiled: play times split and formatted for the save screens, a button token
// matched in a text, a mesh list scaled for the screen's aspect, a panel's two triangles joined into a quad, the
// chapter table's start values, a quad placed and scaled about its center and a picture's bounds.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

uint32_t Low8(uint32_t reg, uint8_t v) { return (reg & ~0xFFu) | v; }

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
}  // namespace
}  // namespace

// triangle a in edi; the indices, triangle b and the quad on the stack
DECOMP_FUNC(003101D0) {
    ctx.eax = decomp::Panel_TrianglePairToQuad(decomp::Arg(ctx, 0), ctx.edi, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// ---- from fe_draw.cpp ----
// The front end's menus drawn and updated: the menu's items (all, or a scrolling window of them), a panel's pictures
// and texts, the dialog, the background movie's frame and each screen's own draw (the loading screens, pause, the
// options screens, bonus characters, the Live menus), decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A UIMenu (ui_menu.cpp): +4 its items (an array of pointers), +0x1c a timer, +0x20 its first shown item, +0x22 the
// selected one, +0x26 the item count, +0x28 how many are shown at once (all 16-bit), +0x2a its flags (bit 0 a
// scrolling window, bit 1 the window wraps, bit 6 hidden items skipped, bit 7 the timer runs, bit 8 a short timer),
// +0x32 a byte (0xff: the timer stopped), +0x34 its panel. An item: vtable +0x0c draw, +0x10 update (the time),
// +0x24 whether hidden (al). A panel: +0 its pictures, +8 their count, +0xc its texts, +0x14 their count, +0x18 a
// picture not drawn, +0x1c texts hidden. UI objects: vtable +0x3c draw, +0x44 draw (a text; al whether it drew
// nothing), +0x58 set layer, +0x6c set label, +0x7c set alpha. Every method is thiscall; the vtable goes to the
// callee in the register the game's code loads it into.
namespace decomp {
namespace {
uint32_t MethodEdx(uint32_t object, uint32_t slot, uint32_t eax, std::initializer_list<uint32_t> args = {}) {
    const uint32_t vtable = at<uint32_t>(object, 0);
    return CallRegs(at<uint32_t>(vtable, slot), {{&X86Context::ecx, object}, {&X86Context::eax, eax}, {&X86Context::edx, vtable}}, args);
}

// the game's stack depth for the calls made in a scope (the registers its code pushed)
struct Depth {
    uint32_t entry;
    explicit Depth(uint32_t bytes) : entry(t_ctx->esp) { t_ctx->esp = entry - bytes; }
    ~Depth() { t_ctx->esp = entry; }
};
}  // namespace
uint32_t Panel_Draw(uint32_t panel);
}  // namespace

// the panel in esi
DECOMP_FUNC(00310010) {
    ctx.eax = decomp::Panel_Draw(ctx.esi);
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

constexpr uint32_t X86Context::*kEax = &X86Context::eax;
constexpr uint32_t X86Context::*kEcx = &X86Context::ecx;
constexpr uint32_t X86Context::*kEdx = &X86Context::edx;
constexpr uint32_t X86Context::*kEbx = &X86Context::ebx;
constexpr uint32_t X86Context::*kEsi = &X86Context::esi;
constexpr uint32_t X86Context::*kEdi = &X86Context::edi;
constexpr uint32_t kStrncpy = 0x001EED80;   // strncpy (cdecl)
constexpr uint32_t kAlloc = 0x00042C10;     // Z_Malloc (cdecl, the size)

// Panel_Load (esi the panel file's data, edi the panel; the name, ret 4): false (al 0) without data; else the name
// copied into the panel (+0x1d, 0x40 bytes), the element defaults made in the 16-aligned frame (the three vectors
// 0x82e160, 0x82e170, 0x82e180 scaled by 0x82e140, the colour words 0x82e290..0x82e29c) and each element of the file
// (a little-endian count first) read by Panel_ParseElement (0x3370d0: ecx the panel; the data, the read offset, the
// defaults); true (al 1)
uint32_t Panel_Load(uint32_t data, uint32_t panel, uint32_t name, uint32_t eax) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t a = ((entry - 4) & ~15u) - 0x4C;  // push ebp, the aligned frame
    ctx.esp = a - 4;                                 // push ebx
    const uint32_t offset = a + 8, defaults = a + 0x0C;
    kernel::W32(offset, 0);
    if (data == 0) {
        ctx.esp = entry;
        return eax & ~0xFFu;
    }
    Call(kStrncpy, {panel + 0x1D, name, 0x40});
    const float scale = g(0x0082E140);
    for (int i = 0; i < 4; i++) ctx.xmm[0].f[i] = scale;
    for (uint32_t v = 0; v < 3; v++)
        for (uint32_t i = 0; i < 4; i++) {
            ctx.xmm[1].f[i] = at<float>(0x0082E160 + v * 0x10, i * 4) * scale;
            title_global<float>(defaults + v * 0x10 + i * 4) = ctx.xmm[1].f[i];
        }
    for (uint32_t i = 0; i < 4; i++) kernel::W32(defaults + 0x30 + i * 4, title_global<uint32_t>(0x0082E290 + i * 4));
    const uint32_t read = kernel::R32(offset);
    const uint32_t count = uint32_t(title_global<uint8_t>(data + read)) | uint32_t(title_global<uint8_t>(data + read + 1)) << 8 |
                           uint32_t(title_global<uint8_t>(data + read + 2)) << 16 | uint32_t(title_global<uint8_t>(data + read + 3)) << 24;
    eax = read + 4;
    kernel::W32(offset, eax);
    for (int32_t n = int32_t(count); n > 0; n--)
        eax = CallRegs(0x003370D0, {{kEax, defaults}, {kEcx, panel}, {kEbx, uint32_t(n)}, {kEsi, data}, {kEdi, panel}},
                       {data, offset, defaults});
    ctx.esp = entry;
    return (eax & ~0xFFu) | 1;
}
}  // namespace
uint32_t UIText_Construct(uint32_t ecx, uint32_t edx);
namespace {

// Panel_CreateText (eax the read offset's address; the panel, the panel file's data, the element defaults, the name
// and the visibility, ret 0x14): a text element read from the file at the offset: its font's name (0x316580 into a
// script string made by 0x11d5d0 in the frame), its colour (four bytes, kept as b2 b1 b0 b3), its alignment byte, its
// wrap width (kept twice), its scale, its line count (a 16-bit word), its id and two vectors (0x316480: its position,
// then its size). The font's name is looked up among the fonts (0x30f2b0, eax the name past the string's 6-byte header
// or 0: its index at 0x95f7e8, 8 for none); the alignment's low two bits make the horizontal flag (0: 0x10, 3: 0x20,
// else 0) and bits 2-3 the vertical one (0: 0x40, 0xc: 0x80, else 0); the position moves left/right by the width and
// up/down by the height for those flags, its depth 0, and the defaults' vector (+0x30) is added lane by lane in the
// 16-aligned frame (x, y, and the depth truncated). One line makes a plain text base (0x60 bytes, 0x315b10, esi the
// text), more or none a UIText (0x98 bytes, UIText_Construct, ecx the vertical flag, edx the horizontal) given its
// lines (+0x13c, UIText_AllocLines), +0x96 1 (+0x130), the wrap width divided by the scale unless the scale is 0
// (0x83eafc; +0xe4) and the width times 2 (0x83eba8; +0x11c). Then the name (+0x68), the visibility (+0x18), the moved
// position (+0x20), the id (+0x8c), the text added to the panel's elements (+0xc, 0x138c0, from the frame slot) and
// the script string released (0x11d640, its eax returned). Allocation failures are not checked past the allocation
uint32_t Panel_CreateText(uint32_t offset_ptr, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t panel = kernel::R32(entry + 4), data = kernel::R32(entry + 8), defaults = kernel::R32(entry + 0x0C);
    const uint32_t name = kernel::R32(entry + 0x10), visibility = kernel::R32(entry + 0x14);
    const uint32_t saved[4] = {ctx.ebx, ctx.esi, ctx.edi, ctx.ebp};
    ctx.ebp = entry - 4;                               // push ebp; mov ebp, esp
    const uint32_t s = ((entry - 4) & ~15u) - 0x80;    // the aligned frame, after sub 0x74 and push ebx, esi, edi
    ctx.esp = s;
    ctx.ebx = data;
    ctx.esi = offset_ptr;
    const uint32_t str = s + 0x1C;  // the font's name
    CallRegs(0x0011D5D0, {{kEcx, str}}, {0});
    CallRegs(0x00316580, {{kEax, str}, {kEcx, str}, {kEdi, data}}, {str});
    auto byte = [&](uint32_t o) { return uint32_t(title_global<uint8_t>(data + o)); };
    auto le32 = [&](uint32_t o) { return byte(o) | byte(o + 1) << 8 | byte(o + 2) << 16 | byte(o + 3) << 24; };
    const uint32_t off = kernel::R32(offset_ptr);
    title_global<uint8_t>(s + 0x14) = uint8_t(byte(off + 2));
    title_global<uint8_t>(s + 0x16) = uint8_t(byte(off));
    title_global<uint8_t>(s + 0x15) = uint8_t(byte(off + 1));
    title_global<uint8_t>(s + 0x13) = uint8_t(byte(off + 4));  // the alignment
    title_global<uint8_t>(s + 0x17) = uint8_t(byte(off + 3));
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;
    ctx.xmm[0].f[0] = g(0x00922EB8);
    for (const uint32_t o : {0x54u, 0x58u, 0x5Cu, 0x48u, 0x4Cu}) kernel::W32(s + o, ctx.xmm[0].u[0]);
    const uint32_t wrap = le32(off + 5);
    kernel::W32(s + 0x24, wrap);
    kernel::W32(s + 0x28, wrap);
    kernel::W32(s + 0x18, le32(off + 9));  // the scale
    kernel::W32(s + 0x20, uint32_t(int32_t(int16_t(uint16_t(byte(off + 13) | byte(off + 14) << 8)))));  // the lines
    const uint32_t id = le32(off + 15);
    kernel::W32(offset_ptr, off + 19);
    kernel::W32(s + 0x2C, id);
    CallRegs(0x00316480, {{kEax, data}, {kEcx, offset_ptr}, {kEdx, id}, {kEdi, s + 0x54}}, {});
    CallRegs(0x00316480, {{kEax, data}, {kEcx, offset_ptr}, {kEdi, s + 0x48}}, {});
    const uint32_t handle = kernel::R32(str);
    const uint32_t type = CallRegs(0x0030F2B0, {{kEax, handle ? handle + 6 : 0}, {kEdi, s + 0x48}}, {0});
    const uint32_t align = title_global<uint8_t>(s + 0x13);
    uint32_t halign = 0, valign = 0;
    switch (align & 3) {
    case 0: halign = 0x10; break;
    case 3: halign = 0x20; break;
    default: break;
    }
    switch (align & 0x0C) {
    case 0: valign = 0x40; break;
    case 0x0C: valign = 0x80; break;
    default: break;
    }
    ctx.ebx = type;
    ctx.esi = halign;
    ctx.edi = valign;
    for (const uint32_t o : {0u, 4u, 8u}) kernel::W32(s + 0x30 + o, kernel::R32(s + 0x54 + o));
    for (int i = 0; i < 4; i++) ctx.xmm[1].u[i] = 0;
    ctx.xmm[1].u[0] = kernel::R32(s + 0x30);
    if (halign == 0x10) ctx.xmm[1].f[0] = ctx.xmm[1].f[0] - title_global<float>(s + 0x48);
    else if (halign == 0x20) ctx.xmm[1].f[0] = ctx.xmm[1].f[0] + title_global<float>(s + 0x48);
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;
    ctx.xmm[0].u[0] = kernel::R32(s + 0x34);
    if (valign == 0x40) ctx.xmm[0].f[0] = ctx.xmm[0].f[0] - title_global<float>(s + 0x4C);
    else if (valign == 0x80) ctx.xmm[0].f[0] = ctx.xmm[0].f[0] + title_global<float>(s + 0x4C);
    const float x = ctx.xmm[1].f[0], y = ctx.xmm[0].f[0];
    title_global<float>(s + 0x54) = x;
    title_global<float>(s + 0x58) = y;
    kernel::W32(s + 0x5C, 0);
    // the defaults' vector added to the position, lane by lane: x into +0x70, y into +0x60, the depth into +0x30
    const X86Xmm d = at<X86Xmm>(defaults, 0x30);
    X86Xmm v = d;
    v.f[0] = v.f[0] + x;
    at<X86Xmm>(s, 0x70) = v;
    for (int i = 0; i < 4; i++) ctx.xmm[0].f[i] = y + d.f[1];
    at<X86Xmm>(s, 0x60) = ctx.xmm[0];
    for (int i = 0; i < 4; i++) ctx.xmm[2].f[i] = d.f[1];
    const float z = title_global<float>(s + 0x38);
    for (int i = 0; i < 4; i++) ctx.xmm[1].f[i] = d.f[2];
    for (int i = 0; i < 4; i++) ctx.xmm[0].f[i] = z + d.f[2];
    at<X86Xmm>(s, 0x30) = ctx.xmm[0];
    const uint32_t colour = kernel::R32(s + 0x14), scale = kernel::R32(s + 0x18);
    const uint32_t px = kernel::R32(s + 0x70), py = kernel::R32(s + 0x60);
    const uint32_t depth = uint32_t(sse_cvtt(title_global<float>(s + 0x30)));
    uint32_t object = 0;
    if (kernel::R32(s + 0x20) == 1) {
        if (const uint32_t mem = Call(kAlloc, {0x60}))
            object = CallRegs(0x00315B10, {{kEax, mem}, {kEcx, px}, {kEdx, py}, {kEsi, mem}},
                              {type, 0x0082DFEB, px, py, depth, 8, scale, halign, valign, colour});
    } else {
        if (const uint32_t mem = Call(kAlloc, {0x98})) {
            const uint32_t args[8] = {mem, type, px, py, depth, 8, scale, colour};
            for (uint32_t i = 0; i < 8; i++) kernel::W32(s - 0x20 + i * 4, args[i]);
            kernel::W32(s - 0x24, 0x0032BFD7);
            ctx.esp = s - 0x24;
            const uint32_t eax = ctx.eax;
            ctx.eax = mem;
            object = UIText_Construct(valign, halign);
            ctx.eax = eax;
            ctx.esp = s;
        }
        uint32_t vt = at<uint32_t>(object, 0);
        CallRegs(at<uint32_t>(vt, 0x13C), {{kEax, vt}, {kEcx, object}, {kEsi, object}}, {kernel::R32(s + 0x20)});
        vt = at<uint32_t>(object, 0);
        CallRegs(at<uint32_t>(vt, 0x130), {{kEcx, object}, {kEdx, vt}, {kEsi, object}}, {1});
        for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;
        ctx.xmm[0].u[0] = kernel::R32(s + 0x18);
        uint32_t wrapped;
        if (ctx.xmm[0].f[0] == g(0x0083EAFC)) {
            wrapped = kernel::R32(s + 0x28);
        } else {
            ctx.xmm[1].f[0] = float(int32_t(kernel::R32(s + 0x24)));
            ctx.xmm[1].f[0] = ctx.xmm[1].f[0] / ctx.xmm[0].f[0];
            wrapped = uint32_t(sse_cvtt(ctx.xmm[1].f[0]));
        }
        vt = at<uint32_t>(object, 0);
        CallRegs(at<uint32_t>(vt, 0xE4), {{kEax, wrapped}, {kEcx, object}, {kEdx, vt}, {kEsi, object}}, {wrapped});
        for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;
        ctx.xmm[0].f[0] = title_global<float>(s + 0x48) * g(0x0083EBA8);
        vt = at<uint32_t>(object, 0);
        const uint32_t width = uint32_t(sse_cvtt(ctx.xmm[0].f[0]));
        CallRegs(at<uint32_t>(vt, 0x11C), {{kEax, vt}, {kEcx, object}, {kEsi, object}}, {width});
    }
    ctx.esi = object;
    kernel::W32(s + 0x18, object);
    uint32_t vt = at<uint32_t>(object, 0);
    CallRegs(at<uint32_t>(vt, 0x68), {{kEax, name}, {kEcx, object}, {kEdx, vt}}, {name});
    vt = at<uint32_t>(object, 0);
    CallRegs(at<uint32_t>(vt, 0x18), {{kEax, visibility}, {kEcx, object}, {kEdx, vt}}, {visibility});
    for (const uint32_t o : {0u, 4u, 8u}) at<uint32_t>(object, 0x20 + o) = kernel::R32(s + 0x54 + o);
    vt = at<uint32_t>(object, 0);
    CallRegs(at<uint32_t>(vt, 0x8C), {{kEax, vt}, {kEcx, object}, {kEdx, kernel::R32(s + 0x5C)}}, {kernel::R32(s + 0x2C)});
    CallRegs(0x000138C0, {{kEdx, s + 0x18}, {kEsi, panel + 0x0C}}, {s + 0x18});
    const uint32_t eax = CallRegs(0x0011D640, {{kEcx, str}, {kEsi, panel + 0x0C}}, {});
    ctx.ebx = saved[0], ctx.esi = saved[1], ctx.edi = saved[2], ctx.ebp = saved[3];
    ctx.esp = entry;
    return eax;
}
}  // namespace
}  // namespace

// the panel file's data in esi, the panel in edi; the name (ret 4); al the answer
DECOMP_FUNC(00337380) {
    ctx.eax = decomp::Panel_Load(ctx.esi, ctx.edi, decomp::Arg(ctx, 0), ctx.eax);
    ctx.esp += 4 + 4;
}

// eax the read offset's address; the panel, the data, the defaults, the name and the visibility (ret 0x14)
DECOMP_FUNC(0032BD00) {
    ctx.eax = decomp::Panel_CreateText(ctx.eax, ctx.esp);
    ctx.esp += 4 + 0x14;
}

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

// Panel_CreatePicture: a panel picture made from its text description (0x32c0b0): the object (vtable 0x82a2c0) set up, its text and methods run and pushed on the panel's list (0x138c0)
void Panel_CreatePicture(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0032FBD0 sub esp, 0x08
    Push(c, c.ebx);  // 0032FBD3 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0032FBD4 mov ebx, [esp+0x14]
    Push(c, c.ebp);  // 0032FBD8 push ebp
    Push(c, c.esi);  // 0032FBD9 push esi
    Push(c, c.edi);  // 0032FBDA push edi
    c.edi = c.eax;  // 0032FBDB mov edi, eax
    c.eax = R32(c.edi);  // 0032FBDD mov eax, [edi]
    c.ecx = 0u;  // 0032FBDF xor ecx, ecx
    SetHigh8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1 + 0x1u)));  // 0032FBE1 mov ch, byte ptr [eax+ebx*1+0x01]
    c.eax = c.eax + 0x2u;  // 0032FBE5 add eax, 0x02
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1 - 0x2u)));  // 0032FBE8 mov cl, byte ptr [eax+ebx*1-0x02]
    W32(c.edi, c.eax);  // 0032FBEC mov [edi], eax
    c.esi = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));  // 0032FBEE movsx esi, cx
    c.eax = c.esi;  // 0032FBF1 mov eax, esi
    c.eax = c.eax << 4u;  // 0032FBF3 shl eax, 0x04
    c.eax = c.eax + 0x4u;  // 0032FBF6 add eax, 0x04
    Push(c, c.eax);  // 0032FBF9 push eax
    CallAt(c, 0x00042C30, 0x0032FBFF);  // 0032FBFA call 0x00042C30
    c.ebp = 0u;  // 0032FBFF xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 0032FC01 add esp, 0x04
    if (c.eax == c.ebp) goto loc_0032FC2A;  // 0032FC06 jz 0x0032FC2A
    W32(c.eax, c.esi);  // 0032FC08 mov [eax], esi
    c.eax = c.eax + 0x4u;  // 0032FC0A add eax, 0x04
    c.edx = c.esi - 0x1u;  // 0032FC0D lea edx, [esi-0x01]
    ua = c.edx; ub = c.ebp;
    c.ecx = c.eax;  // 0032FC12 mov ecx, eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0032FC22;  // 0032FC14 jl 0x0032FC22
    c.edx = c.edx + 1u;  // 0032FC16 inc edx
loc_0032FC17:
    W32(c.ecx + 0x8u, c.ebp);  // 0032FC17 mov [ecx+0x08], ebp
    W32(c.ecx, c.ebp);  // 0032FC1A mov [ecx], ebp
    c.ecx = c.ecx + 0x10u;  // 0032FC1C add ecx, 0x10
    c.edx = c.edx - 1u;  // 0032FC1F dec edx
    if (c.edx != 0) goto loc_0032FC17;  // 0032FC20 jnz 0x0032FC17
loc_0032FC22:
    c.ebp = c.eax;  // 0032FC22 mov ebp, eax
    W32(c.esp + 0x20u, c.ebp);  // 0032FC24 mov [esp+0x20], ebp
    goto loc_0032FC2E;  // 0032FC28 jmp 0x0032FC2E
loc_0032FC2A:
    W32(c.esp + 0x20u, c.ebp);  // 0032FC2A mov [esp+0x20], ebp
loc_0032FC2E:
    if (int32_t(c.esi) <= 0) goto loc_0032FC4B;  // 0032FC30 jle 0x0032FC4B
loc_0032FC32:
    Push(c, c.ebp);  // 0032FC32 push ebp
    c.eax = c.ebx;  // 0032FC33 mov eax, ebx
    W32(c.ebp, 0x0u);  // 0032FC35 mov dword ptr [ebp], 0x00
    CallAt(c, 0x0032C0B0, 0x0032FC41);  // 0032FC3C call 0x0032C0B0
    c.ebp = c.ebp + 0x10u;  // 0032FC41 add ebp, 0x10
    c.esi = c.esi - 1u;  // 0032FC44 dec esi
    if (c.esi != 0) goto loc_0032FC32;  // 0032FC45 jnz 0x0032FC32
    c.ebp = R32(c.esp + 0x20u);  // 0032FC47 mov ebp, [esp+0x20]
loc_0032FC4B:
    c.eax = R32(c.edi);  // 0032FC4B mov eax, [edi]
    c.ecx = 0u;  // 0032FC4D xor ecx, ecx
    SetHigh8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1 + 0x1u)));  // 0032FC4F mov ch, byte ptr [eax+ebx*1+0x01]
    c.eax = c.eax + 0x2u;  // 0032FC53 add eax, 0x02
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1 - 0x2u)));  // 0032FC56 mov cl, byte ptr [eax+ebx*1-0x02]
    W32(c.edi, c.eax);  // 0032FC5A mov [edi], eax
    c.eax = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));  // 0032FC5C movsx eax, cx
    if (int32_t(c.eax) <= 0) goto loc_0032FD32;  // 0032FC61 jle 0x0032FD32
    W32(c.esp + 0x14u, c.eax);  // 0032FC67 mov [esp+0x14], eax
    goto loc_0032FC70;  // 0032FC6B jmp 0x0032FC70
loc_0032FC70:
    Push(c, 0x40u);  // 0032FC70 push 0x40
    CallAt(c, 0x00042C10, 0x0032FC77);  // 0032FC72 call 0x00042C10
    c.ebp = c.eax;  // 0032FC77 mov ebp, eax
    c.esi = 0u;  // 0032FC79 xor esi, esi
    c.esp = c.esp + 0x4u;  // 0032FC7B add esp, 0x04
    if (c.ebp != c.esi) {  // 0032FC80 jz 0x0032FCE2
        LoadSS(c, 0, R32(0x83EB20u));  // 0032FC82 movss xmm0, dword ptr [0x0083EB20]
        W32(c.ebp + 0x4u, c.xmm[0].u[0]);  // 0032FC8A movss [ebp+0x04], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0032FC8F movss xmm0, dword ptr [0x00922EB8]
        W8(c.ebp + 0x10u, uint8_t(0x4u));  // 0032FC97 mov byte ptr [ebp+0x10], 0x04
        W32(c.ebp, 0x82A2C0u);  // 0032FC9B mov dword ptr [ebp], 0x82A2C0
        W32(c.ebp + 0x14u, c.xmm[0].u[0]);  // 0032FCA2 movss [ebp+0x14], xmm0
        W32(c.ebp + 0x18u, c.xmm[0].u[0]);  // 0032FCA7 movss [ebp+0x18], xmm0
        W32(c.ebp + 0x1Cu, c.xmm[0].u[0]);  // 0032FCAC movss [ebp+0x1C], xmm0
        Push(c, c.esi);  // 0032FCB1 push esi
        c.ecx = c.ebp + 0x3Cu;  // 0032FCB2 lea ecx, [ebp+0x3C]
        W32(c.ebp + 0x20u, c.esi);  // 0032FCB5 mov [ebp+0x20], esi
        W32(c.ebp + 0x24u, c.esi);  // 0032FCB8 mov [ebp+0x24], esi
        W32(c.ebp + 0x28u, c.esi);  // 0032FCBB mov [ebp+0x28], esi
        CallAt(c, 0x0011D5D0, 0x0032FCC3);  // 0032FCBE call 0x0011D5D0
        c.xmm[0] = X86Xmm{};  // 0032FCC3 xorps xmm0, xmm0
        W32(c.ebp + 0x30u, c.xmm[0].u[0]);  // 0032FCC6 movss [ebp+0x30], xmm0
        LoadSS(c, 0, R32(0x83EB20u));  // 0032FCCB movss xmm0, dword ptr [0x0083EB20]
        W32(c.ebp + 0x34u, c.xmm[0].u[0]);  // 0032FCD3 movss [ebp+0x34], xmm0
        W32(c.ebp + 0x38u, c.xmm[0].u[0]);  // 0032FCD8 movss [ebp+0x38], xmm0
        W32(c.ebp + 0x2Cu, c.esi);  // 0032FCDD mov [ebp+0x2C], esi
        goto loc_0032FCE4;  // 0032FCE0 jmp 0x0032FCE4
    }
    c.ebp = 0u;  // 0032FCE2 xor ebp, ebp
loc_0032FCE4:
    c.ecx = R32(c.esp + 0x28u);  // 0032FCE4 mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 0032FCE8 push ecx
    c.ecx = c.ebp + 0x3Cu;  // 0032FCE9 lea ecx, [ebp+0x3C]
    W32(c.esp + 0x14u, c.ebp);  // 0032FCEC mov [esp+0x14], ebp
    CallAt(c, 0x0011DD20, 0x0032FCF5);  // 0032FCF0 call 0x0011DD20
    c.eax = R32(c.esp + 0x2Cu);  // 0032FCF5 mov eax, [esp+0x2C]
    c.edx = R32(c.ebp);  // 0032FCF9 mov edx, [ebp]
    Push(c, c.eax);  // 0032FCFC push eax
    c.ecx = c.ebp;  // 0032FCFD mov ecx, ebp
    CallAt(c, R32(c.edx + 0x18u), 0x0032FD02);  // 0032FCFF call [edx+0x18]
    c.eax = R32(c.esp + 0x24u);  // 0032FD02 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 0032FD06 mov ecx, [esp+0x20]
    c.edx = R32(c.ebp);  // 0032FD0A mov edx, [ebp]
    Push(c, c.eax);  // 0032FD0D push eax
    Push(c, c.edi);  // 0032FD0E push edi
    Push(c, c.ebx);  // 0032FD0F push ebx
    Push(c, c.ecx);  // 0032FD10 push ecx
    c.ecx = c.ebp;  // 0032FD11 mov ecx, ebp
    CallAt(c, R32(c.edx + 0x40u), 0x0032FD16);  // 0032FD13 call [edx+0x40]
    c.esi = R32(c.esp + 0x1Cu);  // 0032FD16 mov esi, [esp+0x1C]
    c.edx = c.esp + 0x10u;  // 0032FD1A lea edx, [esp+0x10]
    Push(c, c.edx);  // 0032FD1E push edx
    CallAt(c, 0x000138C0, 0x0032FD24);  // 0032FD1F call 0x000138C0
    W32(c.esp + 0x14u, R32(c.esp + 0x14u) - 1u);  // 0032FD24 dec [esp+0x14]
    if (R32(c.esp + 0x14u) != 0) goto loc_0032FC70;  // 0032FD28 jnz 0x0032FC70
    c.ebp = R32(c.esp + 0x20u);  // 0032FD2E mov ebp, [esp+0x20]
loc_0032FD32:
    if (c.ebp == 0) goto loc_0032FD6F;  // 0032FD34 jz 0x0032FD6F
    c.eax = R32(c.ebp - 0x4u);  // 0032FD36 mov eax, [ebp-0x04]
    c.edi = c.ebp - 0x4u;  // 0032FD39 lea edi, [ebp-0x04]
    c.esi = c.eax;  // 0032FD3C mov esi, eax
    c.esi = c.esi << 4u;  // 0032FD3E shl esi, 0x04
    c.esi = c.esi + c.ebp;  // 0032FD41 add esi, ebp
    c.eax = c.eax - 1u;  // 0032FD43 dec eax
    if (int32_t(c.eax) < 0) goto loc_0032FD66;  // 0032FD44 js 0x0032FD66
    c.ebx = c.eax + 0x1u;  // 0032FD46 lea ebx, [eax+0x01]
    c.esp = c.esp;  // 0032FD49 lea esp, [esp]
loc_0032FD50:
    c.eax = R32(c.esi - 0x10u);  // 0032FD50 mov eax, [esi-0x10]
    c.esi = c.esi - 0x10u;  // 0032FD53 sub esi, 0x10
    if (c.eax != 0) {  // 0032FD58 jz 0x0032FD63
        Push(c, c.eax);  // 0032FD5A push eax
        CallAt(c, 0x00063630, 0x0032FD60);  // 0032FD5B call 0x00063630
        c.esp = c.esp + 0x4u;  // 0032FD60 add esp, 0x04
    }
    c.ebx = c.ebx - 1u;  // 0032FD63 dec ebx
    if (c.ebx != 0) goto loc_0032FD50;  // 0032FD64 jnz 0x0032FD50
loc_0032FD66:
    Push(c, c.edi);  // 0032FD66 push edi
    CallAt(c, 0x000428D0, 0x0032FD6C);  // 0032FD67 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 0032FD6C add esp, 0x04
loc_0032FD6F:
    c.edi = Pop(c);  // 0032FD6F pop edi
    c.esi = Pop(c);  // 0032FD70 pop esi
    c.ebp = Pop(c);  // 0032FD71 pop ebp
    c.ebx = Pop(c);  // 0032FD72 pop ebx
    c.esp = c.esp + 0x8u;  // 0032FD73 add esp, 0x08
    return Ret(c, 0x14);  // 0032FD76 ret 0x14
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(0032FBD0) { Panel_CreatePicture(ctx); }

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

constexpr uint32_t kFree = 0x000428D0;             // Z_Free (cdecl)
constexpr uint32_t kAlignedFree = 0x000939B0;      // Mem_AlignedFree (cdecl)
constexpr uint32_t kPtrVectorResize = 0x00013970;  // a pointer vector resized (esi the vector, ebx the size)

// a method of a game object by its vtable slot (thiscall: the object in ecx)
uint32_t VCall(uint32_t object, uint32_t slot, std::initializer_list<uint32_t> args = {}) {
    return CallReg(&X86Context::ecx, object, at<uint32_t>(at<uint32_t>(object, 0), slot), args);
}

// an object's deleting destructor (vtable slot 0) with flags 1: destroyed and freed
uint32_t Delete(uint32_t object) { return VCall(object, 0, {1}); }
}  // namespace
uint32_t Panel_FreeElements(uint32_t panel);
uint32_t Panel_Clear(uint32_t panel);

// Panel's deleting destructor (the panel in esi): cleared, freed with flags bit 0; returns the panel
uint32_t Panel_DeletingDtor(uint32_t panel, uint32_t flags) {
    Panel_Clear(panel);
    if (flags & 1) Call(kFree, {panel});
    return panel;
}
}  // namespace

// the panel in eax
DECOMP_FUNC(00316620) {
    ctx.eax = decomp::Panel_FreeElements(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the panel in esi, the flags on the stack (ret 4)
DECOMP_FUNC(000121D0) {
    ctx.eax = decomp::Panel_DeletingDtor(ctx.esi, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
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
constexpr uint32_t kStringAppend = 0x0011EB90;       // a character appended to a string (thiscall, ret 4)

// the value a call left on the x87 stack, popped
double PopSt0() {
    X86Context& ctx = *t_ctx;
    const double v = X87_ST(0);
    x87_pop(ctx);
    return v;
}
}  // namespace

// a string read from a panel file (the data at base, the read offset at *cursor): a 16-bit length, then that many
// characters appended one by one to out, the offset moved past each before its append. Each character goes out as
// the game's local holds it: its low byte over the ecx the function was given (pushed there). The appends run at
// the game's depth (3 registers pushed). eax the last append's, or the length
uint32_t Panel_ReadString(uint32_t cursor, uint32_t base, uint32_t out, uint32_t ecx) {
    X86Context& ctx = *t_ctx;
    const uint32_t start = at<uint32_t>(cursor, 0);
    const int32_t length = int16_t(at<uint8_t>(start + base, 0) | at<uint8_t>(start + base, 1) << 8);
    at<uint32_t>(cursor, 0) = start + 2;
    if (length <= 0) return uint32_t(length);
    const uint32_t entry = ctx.esp;
    ctx.esp = entry - 0xC;
    uint32_t eax = 0;
    for (int32_t i = 0; i < length; i++) {
        const uint32_t offset = at<uint32_t>(cursor, 0);
        const uint32_t c = at<uint8_t>(offset + base, 0);
        at<uint32_t>(cursor, 0) = offset + 1;
        eax = CallReg(&X86Context::ecx, out, kStringAppend, {(ecx & ~0xFFu) | c});
    }
    ctx.esp = entry;
    return eax;
}

// a panel's layer set (the panel in edi, the layer on the stack): every picture (+0, count +8), then every text
// (+0xc, count +0x14) given its own depth (vtable +0x28, on the x87 stack, as a float) at that layer (+0x1c, (depth,
// layer)). eax the text count
uint32_t Panel_SetLayer(uint32_t panel, uint32_t layer) {
    for (uint32_t list : {0u, 0xCu}) {
        for (uint32_t i = 0; i < at<uint32_t>(panel, list + 8); i++) {
            const uint32_t element = at<uint32_t>(at<uint32_t>(panel, list), i * 4);
            const uint32_t vtable = at<uint32_t>(element, 0);
            const uint32_t eax = CallRegs(at<uint32_t>(vtable, 0x28), {{&X86Context::ecx, element}, {&X86Context::eax, at<uint32_t>(panel, list)}}, {});
            const float depth = float(PopSt0());
            CallRegs(at<uint32_t>(vtable, 0x1C), {{&X86Context::ecx, element}, {&X86Context::eax, eax}}, {Bits(depth), layer});
        }
    }
    return at<uint32_t>(panel, 0x14);
}
}  // namespace

// the cursor in esi, the data in edi, the out on the stack
DECOMP_FUNC(00316580) {
    ctx.eax = decomp::Panel_ReadString(ctx.esi, ctx.edi, decomp::Arg(ctx, 0), ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the panel in edi, the layer on the stack (ret 4)
DECOMP_FUNC(00310070) {
    ctx.eax = decomp::Panel_SetLayer(ctx.edi, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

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

// HudCompass_Update: the compass's needle set (+8's +0x4c method) from the yaw (+0x294 of the actor of the player's entity found by the script method at 0x95f49c+0x84) when it is shown (ret 4)
void HudCompass_Update(X86Context& c) {
    Push(c, c.ecx);  // 003184D0 push ecx
    Push(c, c.edi);  // 003184D1 push edi
    c.edi = c.ecx;  // 003184D2 mov edi, ecx
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x4u)));  // 003184D4 mov al, byte ptr [edi+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_00318569;  // 003184D9 jz 0x00318569
    Push(c, c.esi);  // 003184DF push esi
    Push(c, 0x82DD9Cu);  // 003184E0 push 0x82DD9C
    c.ecx = c.esp + 0xCu;  // 003184E5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x003184EE);  // 003184E9 call 0x0011EB50
    c.eax = R32(0x95F8C8u);  // 003184EE mov eax, [0x0095F8C8]
    c.edx = R32(0x95F49Cu);  // 003184F3 mov edx, [0x0095F49C]
    Push(c, 0x0u);  // 003184F9 push 0x00
    Push(c, 0x0u);  // 003184FB push 0x00
    Push(c, 0x0u);  // 003184FD push 0x00
    Push(c, c.eax);  // 003184FF push eax
    c.ecx = c.esp + 0x18u;  // 00318500 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00318504 push ecx
    CallAt(c, R32(c.edx + 0x84u), 0x0031850B);  // 00318505 call [edx+0x84]
    c.esp = c.esp + 0x14u;  // 0031850B add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0031850E lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00318512 mov esi, eax
    CallAt(c, 0x0011D640, 0x00318519);  // 00318514 call 0x0011D640
    if (c.esi == 0) goto loc_00318568;  // 0031851B jz 0x00318568
    c.eax = c.esi;  // 0031851D mov eax, esi
    c.eax = c.eax & 0xFFFu;  // 0031851F and eax, 0xFFF
    c.edx = 0u;  // 00318524 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00318542;  // 0031852B jnl 0x00318542
    c.ecx = R32(c.eax * 8 + 0x97A96Cu);  // 0031852D mov ecx, [eax*8+0x97A96C]
    c.esi = c.esi >> 12u;  // 00318534 shr esi, 0x0C
    if (c.esi != c.ecx) goto loc_00318542;  // 00318539 jnz 0x00318542
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 0031853B mov edx, [eax*8+0x97A968]
loc_00318542:
    c.ecx = R32(c.edi + 0x8u);  // 00318542 mov ecx, [edi+0x08]
    c.edx = R32(c.edx + 0x248u);  // 00318545 mov edx, [edx+0x248]
    LoadSS(c, 0, R32(c.edx + 0x294u));  // 0031854B movss xmm0, dword ptr [edx+0x294]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EDD8u);  // 00318553 mulss xmm0, [0x0083EDD8]
    c.eax = R32(c.ecx);  // 0031855B mov eax, [ecx]
    Push(c, 0x1u);  // 0031855D push 0x01
    Push(c, c.ecx);  // 0031855F push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00318560 movss [esp], xmm0
    CallAt(c, R32(c.eax + 0x4Cu), 0x00318568);  // 00318565 call [eax+0x4C]
loc_00318568:
    c.esi = Pop(c);  // 00318568 pop esi
loc_00318569:
    c.edi = Pop(c);  // 00318569 pop edi
    c.ecx = Pop(c);  // 0031856A pop ecx
    return Ret(c, 0x4);  // 0031856B ret 0x04
}

// Panel_GetDefaultPicture: a panel's picture (+0x34 of edi) made on first use: a 0x40-byte picture (0x317050) with a grey quad over the unit square
void Panel_GetDefaultPicture(X86Context& c) {
    c.eax = R32(c.edi + 0x34u);  // 00320170 mov eax, [edi+0x34]
    c.esp = c.esp - 0x50u;  // 00320173 sub esp, 0x50
    if (c.eax != 0) goto loc_003202D4;  // 00320178 jnz 0x003202D4
    Push(c, 0x40u);  // 0032017E push 0x40
    CallAt(c, 0x00042C10, 0x00320185);  // 00320180 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00320185 add esp, 0x04
    if (c.eax != 0) {  // 0032018A jz 0x0032019C
        Push(c, c.esi);  // 0032018C push esi
        Push(c, 0x82D26Cu);  // 0032018D push 0x82D26C
        c.esi = c.eax;  // 00320192 mov esi, eax
        CallAt(c, 0x00317050, 0x00320199);  // 00320194 call 0x00317050
        c.esi = Pop(c);  // 00320199 pop esi
        goto loc_0032019E;  // 0032019A jmp 0x0032019E
    }
    c.eax = 0u;  // 0032019C xor eax, eax
loc_0032019E:
    c.xmm[0] = X86Xmm{};  // 0032019E xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB90u));  // 003201A1 movss xmm1, dword ptr [0x0083EB90]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 003201A9 movss [esp+0x08], xmm0
    c.edx = R32(c.esp + 0x8u);  // 003201AF mov edx, [esp+0x08]
    W32(c.esp + 0x24u, c.edx);  // 003201B3 mov [esp+0x24], edx
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 003201B7 movss [esp+0x04], xmm0
    c.ecx = R32(c.esp + 0x4u);  // 003201BD mov ecx, [esp+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 003201C1 mov [esp+0x20], ecx
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 003201C5 movss [esp+0x04], xmm1
    c.edx = R32(c.esp + 0x4u);  // 003201CB mov edx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 003201CF mov [esp+0x2C], edx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 003201D3 movss [esp+0x0C], xmm0
    c.ecx = R32(c.esp + 0xCu);  // 003201D9 mov ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.ecx);  // 003201DD mov [esp+0x28], ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 003201E1 movss [esp+0x0C], xmm0
    c.edx = R32(c.esp + 0xCu);  // 003201E7 mov edx, [esp+0x0C]
    W32(c.esp + 0x34u, c.edx);  // 003201EB mov [esp+0x34], edx
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 003201EF movss [esp+0x08], xmm0
    c.ecx = R32(c.esp + 0x8u);  // 003201F5 mov ecx, [esp+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 003201F9 mov [esp+0x30], ecx
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 003201FD movss [esp+0x08], xmm1
    c.edx = R32(c.esp + 0x8u);  // 00320203 mov edx, [esp+0x08]
    W32(c.esp + 0x3Cu, c.edx);  // 00320207 mov [esp+0x3C], edx
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 0032020B movss [esp+0x04], xmm1
    c.ecx = R32(c.esp + 0x4u);  // 00320211 mov ecx, [esp+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 00320215 mov [esp+0x38], ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00320219 movss [esp+0x0C], xmm0
    c.ecx = R32(c.esp + 0xCu);  // 0032021F mov ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.ecx);  // 00320223 mov [esp+0x40], ecx
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00320227 movss [esp+0x04], xmm0
    c.edx = R32(c.esp + 0x4u);  // 0032022D mov edx, [esp+0x04]
    W32(c.esp + 0x44u, c.edx);  // 00320231 mov [esp+0x44], edx
    Push(c, c.ebx);  // 00320235 push ebx
    SetLow8(c.ebx, 0x80u);  // 00320236 mov bl, 0x80
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00320238 movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 0032023E mov edx, [esp+0x10]
    W32(c.esp + 0x50u, c.edx);  // 00320242 mov [esp+0x50], edx
    SetLow8(c.edx, 0xFFu);  // 00320246 mov dl, 0xFF
    W8(c.esp + 0x5u, uint8_t((c.edx & 0xFF)));  // 00320248 mov byte ptr [esp+0x05], dl
    W8(c.esp + 0x7u, uint8_t((c.edx & 0xFF)));  // 0032024C mov byte ptr [esp+0x07], dl
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00320250 movss [esp+0x0C], xmm1
    c.ecx = R32(c.esp + 0xCu);  // 00320256 mov ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.ecx);  // 0032025A mov [esp+0x4C], ecx
    W8(c.esp + 0x4u, uint8_t((c.ebx & 0xFF)));  // 0032025E mov byte ptr [esp+0x04], bl
    W8(c.esp + 0x6u, uint8_t((c.ebx & 0xFF)));  // 00320262 mov byte ptr [esp+0x06], bl
    c.ecx = R32(c.esp + 0x4u);  // 00320266 mov ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 0032026A mov [esp+0x14], ecx
    W8(c.esp + 0x5u, uint8_t((c.edx & 0xFF)));  // 0032026E mov byte ptr [esp+0x05], dl
    W8(c.esp + 0x7u, uint8_t((c.edx & 0xFF)));  // 00320272 mov byte ptr [esp+0x07], dl
    W8(c.esp + 0x4u, uint8_t((c.ebx & 0xFF)));  // 00320276 mov byte ptr [esp+0x04], bl
    W8(c.esp + 0x6u, uint8_t((c.ebx & 0xFF)));  // 0032027A mov byte ptr [esp+0x06], bl
    c.ecx = R32(c.esp + 0x4u);  // 0032027E mov ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 00320282 mov [esp+0x18], ecx
    W8(c.esp + 0x5u, uint8_t((c.edx & 0xFF)));  // 00320286 mov byte ptr [esp+0x05], dl
    W8(c.esp + 0x7u, uint8_t((c.edx & 0xFF)));  // 0032028A mov byte ptr [esp+0x07], dl
    Push(c, 0x82DFEBu);  // 0032028E push 0x82DFEB
    W8(c.esp + 0x8u, uint8_t((c.ebx & 0xFF)));  // 00320293 mov byte ptr [esp+0x08], bl
    W8(c.esp + 0xAu, uint8_t((c.ebx & 0xFF)));  // 00320297 mov byte ptr [esp+0x0A], bl
    c.ecx = R32(c.esp + 0x8u);  // 0032029B mov ecx, [esp+0x08]
    W32(c.esp + 0x20u, c.ecx);  // 0032029F mov [esp+0x20], ecx
    Push(c, 0x0u);  // 003202A3 push 0x00
    Push(c, 0x0u);  // 003202A5 push 0x00
    c.ecx = c.esp + 0x20u;  // 003202A7 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 003202AB push ecx
    W8(c.esp + 0x15u, uint8_t((c.edx & 0xFF)));  // 003202AC mov byte ptr [esp+0x15], dl
    W8(c.esp + 0x17u, uint8_t((c.edx & 0xFF)));  // 003202B0 mov byte ptr [esp+0x17], dl
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));  // 003202B4 mov byte ptr [esp+0x14], bl
    W8(c.esp + 0x16u, uint8_t((c.ebx & 0xFF)));  // 003202B8 mov byte ptr [esp+0x16], bl
    c.edx = R32(c.esp + 0x14u);  // 003202BC mov edx, [esp+0x14]
    c.ecx = c.esp + 0x34u;  // 003202C0 lea ecx, [esp+0x34]
    W32(c.edi + 0x34u, c.eax);  // 003202C4 mov [edi+0x34], eax
    W32(c.esp + 0x30u, c.edx);  // 003202C7 mov [esp+0x30], edx
    c.edx = R32(c.eax);  // 003202CB mov edx, [eax]
    Push(c, c.ecx);  // 003202CD push ecx
    c.ecx = c.eax;  // 003202CE mov ecx, eax
    CallAt(c, R32(c.edx + 0x3Cu), 0x003202D3);  // 003202D0 call [edx+0x3C]
    c.ebx = Pop(c);  // 003202D3 pop ebx
loc_003202D4:
    c.eax = R32(c.edi + 0x34u);  // 003202D4 mov eax, [edi+0x34]
    c.esp = c.esp + 0x50u;  // 003202D7 add esp, 0x50
    return Ret(c);  // 003202DA ret
}

// FE_SetupWeaponPictures: the weapon pictures of a menu panel looked up by the weapons' names with '_' for spaces (0x321650), then the 0x84 pictures after them made opaque white (+0x70 method) (ret 4)
void FE_SetupWeaponPictures(X86Context& c) {
    c.esp = c.esp - 0x84u;  // 00323870 sub esp, 0x84
    Push(c, c.ebp);  // 00323876 push ebp
    c.ebp = R32(c.esp + 0x8Cu);  // 00323877 mov ebp, [esp+0x8C]
    Push(c, c.esi);  // 0032387E push esi
    c.esi = c.eax;  // 0032387F mov esi, eax
    c.eax = R32(c.esi + 0x18u);  // 00323881 mov eax, [esi+0x18]
    if (c.eax != 0) goto loc_00323960;  // 00323886 jnz 0x00323960
    c.eax = R32(0x95F4D4u);  // 0032388C mov eax, [0x0095F4D4]
    Push(c, c.ebx);  // 00323891 push ebx
    Push(c, c.edi);  // 00323892 push edi
    c.edi = 0x1u;  // 00323893 mov edi, 0x01
    if (int32_t(c.eax) < int32_t(c.edi)) goto loc_0032392C;  // 0032389A jl 0x0032392C
    SetLow8(c.ebx, 0x5Fu);  // 003238A0 mov bl, 0x5F
loc_003238A2:
    c.eax = R32(0x95F4D8u);  // 003238A2 mov eax, [0x0095F4D8]
    c.eax = R32(c.eax + c.edi * 4);  // 003238A7 mov eax, [eax+edi*4]
    c.edx = R32(c.eax + 0x584u);  // 003238AA mov edx, [eax+0x584]
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_0032391E;  // 003238B3 jz 0x0032391E
    c.eax = 0u;  // 003238B5 xor eax, eax
loc_003238B7:
    SetLow8(c.ecx, uint32_t(R8(c.edx + c.eax * 1)));  // 003238B7 mov cl, byte ptr [edx+eax*1]
    if ((c.ecx & 0xFF) == 0) goto loc_003238D5;  // 003238BC jz 0x003238D5
    if ((c.ecx & 0xFF) == 0x24u) {  // 003238C1 jnz 0x003238C9
        W8(c.esp + c.eax * 1 + 0x14u, uint8_t((c.ebx & 0xFF)));  // 003238C3 mov byte ptr [esp+eax*1+0x14], bl
        goto loc_003238CD;  // 003238C7 jmp 0x003238CD
    }
    W8(c.esp + c.eax * 1 + 0x14u, uint8_t((c.ecx & 0xFF)));  // 003238C9 mov byte ptr [esp+eax*1+0x14], cl
loc_003238CD:
    c.eax = c.eax + 1u;  // 003238CD inc eax
    if (int32_t(c.eax) < int32_t(0x7Cu)) goto loc_003238B7;  // 003238D1 jl 0x003238B7
    goto loc_003238DA;  // 003238D3 jmp 0x003238DA
loc_003238D5:
    W8(c.esp + c.eax * 1 + 0x14u, uint8_t(0x0u));  // 003238D5 mov byte ptr [esp+eax*1+0x14], 0x00
loc_003238DA:
    c.eax = c.esp + 0x14u;  // 003238DA lea eax, [esp+0x14]
    c.edx = c.eax + 0x1u;  // 003238DE lea edx, [eax+0x01]
loc_003238E1:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 003238E1 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 003238E3 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_003238E1;  // 003238E6 jnz 0x003238E1
    c.eax = c.eax - c.edx;  // 003238E8 sub eax, edx
    c.edx = R32(0x82DC0Cu);  // 003238EA mov edx, [0x0082DC0C]
    c.ecx = c.esp + c.eax * 1 + 0x14u;  // 003238F0 lea ecx, [esp+eax*1+0x14]
    SetLow8(c.eax, uint32_t(R8(0x82DC10u)));  // 003238F4 mov al, byte ptr [0x0082DC10]
    W32(c.ecx, c.edx);  // 003238F9 mov [ecx], edx
    W8(c.ecx + 0x4u, uint8_t((c.eax & 0xFF)));  // 003238FB mov byte ptr [ecx+0x04], al
    c.ecx = c.esp + 0x14u;  // 003238FE lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00323902 push ecx
    c.eax = c.ebp;  // 00323903 mov eax, ebp
    CallAt(c, 0x00321650, 0x0032390A);  // 00323905 call 0x00321650
    W32(c.esi + c.edi * 4 + 0x18u, c.eax);  // 0032390A mov [esi+edi*4+0x18], eax
    if (c.eax != R32(0x95F904u)) goto loc_0032391E;  // 00323914 jnz 0x0032391E
    W32(c.esi + c.edi * 4 + 0x18u, 0x0u);  // 00323916 mov dword ptr [esi+edi*4+0x18], 0x00
loc_0032391E:
    c.eax = R32(0x95F4D4u);  // 0032391E mov eax, [0x0095F4D4]
    c.edi = c.edi + 1u;  // 00323923 inc edi
    if (int32_t(c.edi) <= int32_t(c.eax)) goto loc_003238A2;  // 00323926 jle 0x003238A2
loc_0032392C:
    c.esi = c.esi + 0x8u;  // 0032392C add esi, 0x08
    c.edi = 0x84u;  // 0032392F mov edi, 0x84
    SetLow8(c.ebx, 0xFFu);  // 00323934 mov bl, 0xFF
loc_00323936:
    c.eax = R32(c.esi);  // 00323936 mov eax, [esi]
    if (c.eax != 0) {  // 0032393A jz 0x00323958
        c.ecx = c.eax;  // 0032393C mov ecx, eax
        c.edx = R32(c.ecx);  // 0032393E mov edx, [ecx]
        W8(c.esp + 0x10u, uint8_t((c.ebx & 0xFF)));  // 00323940 mov byte ptr [esp+0x10], bl
        W8(c.esp + 0x11u, uint8_t((c.ebx & 0xFF)));  // 00323944 mov byte ptr [esp+0x11], bl
        W8(c.esp + 0x12u, uint8_t((c.ebx & 0xFF)));  // 00323948 mov byte ptr [esp+0x12], bl
        W8(c.esp + 0x13u, uint8_t((c.ebx & 0xFF)));  // 0032394C mov byte ptr [esp+0x13], bl
        c.eax = R32(c.esp + 0x10u);  // 00323950 mov eax, [esp+0x10]
        Push(c, c.eax);  // 00323954 push eax
        CallAt(c, R32(c.edx + 0x70u), 0x00323958);  // 00323955 call [edx+0x70]
    }
    c.esi = c.esi + 0x4u;  // 00323958 add esi, 0x04
    c.edi = c.edi - 1u;  // 0032395B dec edi
    if (c.edi != 0) goto loc_00323936;  // 0032395C jnz 0x00323936
    c.edi = Pop(c);  // 0032395E pop edi
    c.ebx = Pop(c);  // 0032395F pop ebx
loc_00323960:
    c.esi = Pop(c);  // 00323960 pop esi
    c.ebp = Pop(c);  // 00323961 pop ebp
    c.esp = c.esp + 0x84u;  // 00323962 add esp, 0x84
    return Ret(c, 0x4);  // 00323968 ret 0x04
}

// UIText_SetLocalized: a text object's string set (+0x144 method) from a localized string (0x2984f0, the missing string 0x8379b4 when absent) or the text itself, with the width given (ret 0xc)
void UIText_SetLocalized(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0032EE50 mov eax, [esp+0x04]
    ua = c.eax;
    Push(c, c.ebx);  // 0032EE56 push ebx
    Push(c, c.esi);  // 0032EE57 push esi
    Push(c, c.edi);  // 0032EE58 push edi
    c.edi = R32(0x95F5D8u);  // 0032EE59 mov edi, [0x0095F5D8]
    c.ebx = c.ecx;  // 0032EE5F mov ebx, ecx
    c.esi = c.eax;  // 0032EE61 mov esi, eax
    if (ua == 0) goto loc_0032EEA5;  // 0032EE63 jz 0x0032EEA5
    CallAt(c, 0x00024440, 0x0032EE6A);  // 0032EE65 call 0x00024440
    Push(c, c.eax);  // 0032EE6A push eax
    c.eax = c.edi;  // 0032EE6B mov eax, edi
    CallAt(c, 0x002984F0, 0x0032EE72);  // 0032EE6D call 0x002984F0
    if (c.eax == 0) goto loc_0032EE82;  // 0032EE74 jz 0x0032EE82
    c.esi = R32(c.eax + 0x8u);  // 0032EE76 mov esi, [eax+0x08]
    if (c.esi != 0) goto loc_0032EE82;  // 0032EE7B jnz 0x0032EE82
    c.esi = 0x8379B4u;  // 0032EE7D mov esi, 0x8379B4
loc_0032EE82:
    c.eax = R32(c.esp + 0x18u);  // 0032EE82 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x14u);  // 0032EE86 mov ecx, [esp+0x14]
    c.edi = R32(c.ebx);  // 0032EE8A mov edi, [ebx]
    Push(c, c.eax);  // 0032EE8C push eax
    Push(c, c.ecx);  // 0032EE8D push ecx
    Push(c, c.ecx);  // 0032EE8E push ecx
    c.ecx = c.esp;  // 0032EE8F mov ecx, esp
    Push(c, c.esi);  // 0032EE91 push esi
    CallAt(c, 0x0011EB50, 0x0032EE97);  // 0032EE92 call 0x0011EB50
    c.ecx = c.ebx;  // 0032EE97 mov ecx, ebx
    CallAt(c, R32(c.edi + 0x144u), 0x0032EE9F);  // 0032EE99 call [edi+0x144]
    c.edi = Pop(c);  // 0032EE9F pop edi
    c.esi = Pop(c);  // 0032EEA0 pop esi
    c.ebx = Pop(c);  // 0032EEA1 pop ebx
    return Ret(c, 0xC);  // 0032EEA2 ret 0x0C
loc_0032EEA5:
    c.edx = R32(c.esp + 0x18u);  // 0032EEA5 mov edx, [esp+0x18]
    c.esi = R32(c.ebx);  // 0032EEA9 mov esi, [ebx]
    Push(c, c.edx);  // 0032EEAB push edx
    Push(c, 0x280u);  // 0032EEAC push 0x280
    Push(c, c.ecx);  // 0032EEB1 push ecx
    c.ecx = c.esp;  // 0032EEB2 mov ecx, esp
    Push(c, c.eax);  // 0032EEB4 push eax
    CallAt(c, 0x0011EB50, 0x0032EEBA);  // 0032EEB5 call 0x0011EB50
    c.ecx = c.ebx;  // 0032EEBA mov ecx, ebx
    CallAt(c, R32(c.esi + 0x144u), 0x0032EEC2);  // 0032EEBC call [esi+0x144]
    c.edi = Pop(c);  // 0032EEC2 pop edi
    c.esi = Pop(c);  // 0032EEC3 pop esi
    c.ebx = Pop(c);  // 0032EEC4 pop ebx
    return Ret(c, 0xC);  // 0032EEC5 ret 0x0C
}

// UIText_SetLocalizedLabel: the same through the +0x78 method (ret 4)
void UIText_SetLocalizedLabel(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0032F5B0 mov eax, [esp+0x04]
    ua = c.eax;
    Push(c, c.ebx);  // 0032F5B6 push ebx
    Push(c, c.esi);  // 0032F5B7 push esi
    Push(c, c.edi);  // 0032F5B8 push edi
    c.edi = R32(0x95F5D8u);  // 0032F5B9 mov edi, [0x0095F5D8]
    c.ebx = c.ecx;  // 0032F5BF mov ebx, ecx
    c.esi = c.eax;  // 0032F5C1 mov esi, eax
    if (ua == 0) goto loc_0032F5F0;  // 0032F5C3 jz 0x0032F5F0
    CallAt(c, 0x00024440, 0x0032F5CA);  // 0032F5C5 call 0x00024440
    Push(c, c.eax);  // 0032F5CA push eax
    c.eax = c.edi;  // 0032F5CB mov eax, edi
    CallAt(c, 0x002984F0, 0x0032F5D2);  // 0032F5CD call 0x002984F0
    if (c.eax == 0) goto loc_0032F5E2;  // 0032F5D4 jz 0x0032F5E2
    c.esi = R32(c.eax + 0x8u);  // 0032F5D6 mov esi, [eax+0x08]
    if (c.esi != 0) goto loc_0032F5E2;  // 0032F5DB jnz 0x0032F5E2
    c.esi = 0x8379B4u;  // 0032F5DD mov esi, 0x8379B4
loc_0032F5E2:
    c.eax = R32(c.ebx);  // 0032F5E2 mov eax, [ebx]
    Push(c, c.esi);  // 0032F5E4 push esi
    c.ecx = c.ebx;  // 0032F5E5 mov ecx, ebx
    CallAt(c, R32(c.eax + 0x78u), 0x0032F5EA);  // 0032F5E7 call [eax+0x78]
    c.edi = Pop(c);  // 0032F5EA pop edi
    c.esi = Pop(c);  // 0032F5EB pop esi
    c.ebx = Pop(c);  // 0032F5EC pop ebx
    return Ret(c, 0x4);  // 0032F5ED ret 0x04
loc_0032F5F0:
    c.edx = R32(c.ebx);  // 0032F5F0 mov edx, [ebx]
    Push(c, c.eax);  // 0032F5F2 push eax
    c.ecx = c.ebx;  // 0032F5F3 mov ecx, ebx
    CallAt(c, R32(c.edx + 0x78u), 0x0032F5F8);  // 0032F5F5 call [edx+0x78]
    c.edi = Pop(c);  // 0032F5F8 pop edi
    c.esi = Pop(c);  // 0032F5F9 pop esi
    c.ebx = Pop(c);  // 0032F5FA pop ebx
    return Ret(c, 0x4);  // 0032F5FB ret 0x04
}

// UIText_SetLocalizedLabel2: the same as UIText_SetLocalizedLabel, a second copy (ret 4)
void UIText_SetLocalizedLabel2(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0032F600 mov eax, [esp+0x04]
    ua = c.eax;
    Push(c, c.ebx);  // 0032F606 push ebx
    Push(c, c.esi);  // 0032F607 push esi
    Push(c, c.edi);  // 0032F608 push edi
    c.edi = R32(0x95F5D8u);  // 0032F609 mov edi, [0x0095F5D8]
    c.ebx = c.ecx;  // 0032F60F mov ebx, ecx
    c.esi = c.eax;  // 0032F611 mov esi, eax
    if (ua == 0) goto loc_0032F640;  // 0032F613 jz 0x0032F640
    CallAt(c, 0x00024440, 0x0032F61A);  // 0032F615 call 0x00024440
    Push(c, c.eax);  // 0032F61A push eax
    c.eax = c.edi;  // 0032F61B mov eax, edi
    CallAt(c, 0x002984F0, 0x0032F622);  // 0032F61D call 0x002984F0
    if (c.eax == 0) goto loc_0032F632;  // 0032F624 jz 0x0032F632
    c.esi = R32(c.eax + 0x8u);  // 0032F626 mov esi, [eax+0x08]
    if (c.esi != 0) goto loc_0032F632;  // 0032F62B jnz 0x0032F632
    c.esi = 0x8379B4u;  // 0032F62D mov esi, 0x8379B4
loc_0032F632:
    c.eax = R32(c.ebx);  // 0032F632 mov eax, [ebx]
    Push(c, c.esi);  // 0032F634 push esi
    c.ecx = c.ebx;  // 0032F635 mov ecx, ebx
    CallAt(c, R32(c.eax + 0x78u), 0x0032F63A);  // 0032F637 call [eax+0x78]
    c.edi = Pop(c);  // 0032F63A pop edi
    c.esi = Pop(c);  // 0032F63B pop esi
    c.ebx = Pop(c);  // 0032F63C pop ebx
    return Ret(c, 0x4);  // 0032F63D ret 0x04
loc_0032F640:
    c.edx = R32(c.ebx);  // 0032F640 mov edx, [ebx]
    Push(c, c.eax);  // 0032F642 push eax
    c.ecx = c.ebx;  // 0032F643 mov ecx, ebx
    CallAt(c, R32(c.edx + 0x78u), 0x0032F648);  // 0032F645 call [edx+0x78]
    c.edi = Pop(c);  // 0032F648 pop edi
    c.esi = Pop(c);  // 0032F649 pop esi
    c.ebx = Pop(c);  // 0032F64A pop ebx
    return Ret(c, 0x4);  // 0032F64B ret 0x04
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(003184D0) { HudCompass_Update(ctx); }
DECOMP_FUNC(00320170) { Panel_GetDefaultPicture(ctx); }
DECOMP_FUNC(00323870) { FE_SetupWeaponPictures(ctx); }
DECOMP_FUNC(0032EE50) { UIText_SetLocalized(ctx); }
DECOMP_FUNC(0032F5B0) { UIText_SetLocalizedLabel(ctx); }
DECOMP_FUNC(0032F600) { UIText_SetLocalizedLabel2(ctx); }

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
inline double& ST_a3r10(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF_a3r10(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3r10(c, 0));
    x87_pop(c);
}
}  // namespace

// HudManager_Setup (00330350): sets up the HUD panels
void HudManager_Setup(X86Context& c) {
    Push(c, c.ebx);  // 00330350 push ebx
    Push(c, c.esi);  // 00330351 push esi
    Push(c, c.edi);  // 00330352 push edi
    c.edi = R32(c.esp + 0x10u);  // 00330353 mov edi, [esp+0x10]
    c.esi = c.ecx;  // 00330357 mov esi, ecx
    Push(c, 0x7u);  // 00330359 push 0x07
    W32(c.esi + 0x44u, c.edi);  // 0033035B mov [esi+0x44], edi
    CallAt(c, 0x00310070, 0x00330363);  // 0033035E call 0x00310070
    c.ecx = R32(c.esi + 0x4u);  // 00330363 mov ecx, [esi+0x04]
    if (c.ecx != 0) {  // 00330368 jz 0x00330373
        c.edx = R32(c.esi + 0x44u);  // 0033036A mov edx, [esi+0x44]
        c.eax = R32(c.ecx);  // 0033036D mov eax, [ecx]
        Push(c, c.edx);  // 0033036F push edx
        CallAt(c, R32(c.eax + 0x4u), 0x00330373);  // 00330370 call [eax+0x04]
    }
    c.ecx = R32(c.esi + 0x8u);  // 00330373 mov ecx, [esi+0x08]
    if (c.ecx != 0) {  // 00330378 jz 0x00330383
        c.edx = R32(c.esi + 0x44u);  // 0033037A mov edx, [esi+0x44]
        c.eax = R32(c.ecx);  // 0033037D mov eax, [ecx]
        Push(c, c.edx);  // 0033037F push edx
        CallAt(c, R32(c.eax + 0x4u), 0x00330383);  // 00330380 call [eax+0x04]
    }
    c.ecx = R32(c.esi + 0xCu);  // 00330383 mov ecx, [esi+0x0C]
    if (c.ecx != 0) {  // 00330388 jz 0x00330393
        c.edx = R32(c.esi + 0x44u);  // 0033038A mov edx, [esi+0x44]
        c.eax = R32(c.ecx);  // 0033038D mov eax, [ecx]
        Push(c, c.edx);  // 0033038F push edx
        CallAt(c, R32(c.eax + 0x4u), 0x00330393);  // 00330390 call [eax+0x04]
    }
    c.ecx = R32(c.esi + 0x10u);  // 00330393 mov ecx, [esi+0x10]
    if (c.ecx != 0) {  // 00330398 jz 0x003303A3
        c.edx = R32(c.esi + 0x44u);  // 0033039A mov edx, [esi+0x44]
        c.eax = R32(c.ecx);  // 0033039D mov eax, [ecx]
        Push(c, c.edx);  // 0033039F push edx
        CallAt(c, R32(c.eax + 0x4u), 0x003303A3);  // 003303A0 call [eax+0x04]
    }
    c.ecx = R32(c.esi + 0x14u);  // 003303A3 mov ecx, [esi+0x14]
    if (c.ecx != 0) {  // 003303A8 jz 0x003303B3
        c.edx = R32(c.esi + 0x44u);  // 003303AA mov edx, [esi+0x44]
        c.eax = R32(c.ecx);  // 003303AD mov eax, [ecx]
        Push(c, c.edx);  // 003303AF push edx
        CallAt(c, R32(c.eax + 0x4u), 0x003303B3);  // 003303B0 call [eax+0x04]
    }
    c.ecx = R32(c.esi + 0x18u);  // 003303B3 mov ecx, [esi+0x18]
    if (c.ecx != 0) {  // 003303B8 jz 0x003303C3
        c.edx = R32(c.esi + 0x44u);  // 003303BA mov edx, [esi+0x44]
        c.eax = R32(c.ecx);  // 003303BD mov eax, [ecx]
        Push(c, c.edx);  // 003303BF push edx
        CallAt(c, R32(c.eax + 0x4u), 0x003303C3);  // 003303C0 call [eax+0x04]
    }
    c.ecx = R32(c.esi + 0x28u);  // 003303C3 mov ecx, [esi+0x28]
    if (c.ecx != 0) {  // 003303C8 jz 0x003303D3
        c.edx = R32(c.esi + 0x44u);  // 003303CA mov edx, [esi+0x44]
        c.eax = R32(c.ecx);  // 003303CD mov eax, [ecx]
        Push(c, c.edx);  // 003303CF push edx
        CallAt(c, R32(c.eax + 0x4u), 0x003303D3);  // 003303D0 call [eax+0x04]
    }
    c.ecx = R32(c.esi + 0x2Cu);  // 003303D3 mov ecx, [esi+0x2C]
    if (c.ecx != 0) {  // 003303D8 jz 0x003303E3
        c.edx = R32(c.esi + 0x44u);  // 003303DA mov edx, [esi+0x44]
        c.eax = R32(c.ecx);  // 003303DD mov eax, [ecx]
        Push(c, c.edx);  // 003303DF push edx
        CallAt(c, R32(c.eax + 0x4u), 0x003303E3);  // 003303E0 call [eax+0x04]
    }
    c.ecx = R32(c.esi + 0x34u);  // 003303E3 mov ecx, [esi+0x34]
    if (c.ecx != 0) {  // 003303E8 jz 0x003303F3
        c.edx = R32(c.esi + 0x44u);  // 003303EA mov edx, [esi+0x44]
        c.eax = R32(c.ecx);  // 003303ED mov eax, [ecx]
        Push(c, c.edx);  // 003303EF push edx
        CallAt(c, R32(c.eax + 0x4u), 0x003303F3);  // 003303F0 call [eax+0x04]
    }
    c.ecx = R32(c.esi + 0x30u);  // 003303F3 mov ecx, [esi+0x30]
    if (c.ecx != 0) {  // 003303F8 jz 0x00330403
        c.edx = R32(c.esi + 0x44u);  // 003303FA mov edx, [esi+0x44]
        c.eax = R32(c.ecx);  // 003303FD mov eax, [ecx]
        Push(c, c.edx);  // 003303FF push edx
        CallAt(c, R32(c.eax + 0x4u), 0x00330403);  // 00330400 call [eax+0x04]
    }
    c.ecx = R32(c.esi + 0x38u);  // 00330403 mov ecx, [esi+0x38]
    if (c.ecx != 0) {  // 00330408 jz 0x00330413
        c.edx = R32(c.esi + 0x44u);  // 0033040A mov edx, [esi+0x44]
        c.eax = R32(c.ecx);  // 0033040D mov eax, [ecx]
        Push(c, c.edx);  // 0033040F push edx
        CallAt(c, R32(c.eax + 0x4u), 0x00330413);  // 00330410 call [eax+0x04]
    }
    c.ecx = R32(c.esi + 0x40u);  // 00330413 mov ecx, [esi+0x40]
    if (c.ecx != 0) {  // 00330418 jz 0x00330423
        c.edx = R32(c.esi + 0x44u);  // 0033041A mov edx, [esi+0x44]
        c.eax = R32(c.ecx);  // 0033041D mov eax, [ecx]
        Push(c, c.edx);  // 0033041F push edx
        CallAt(c, R32(c.eax + 0x4u), 0x00330423);  // 00330420 call [eax+0x04]
    }
    c.eax = R32(c.esi + 0x44u);  // 00330423 mov eax, [esi+0x44]
    Push(c, c.eax);  // 00330426 push eax
    c.ebx = 0x82DFE0u;  // 00330427 mov ebx, 0x82DFE0
    CallAt(c, 0x003215C0, 0x00330431);  // 0033042C call 0x003215C0
    Push(c, 0x98u);  // 00330431 push 0x98
    c.edi = c.eax;  // 00330436 mov edi, eax
    CallAt(c, 0x00042C10, 0x0033043D);  // 00330438 call 0x00042C10
    c.ebx = c.eax;  // 0033043D mov ebx, eax
    c.esp = c.esp + 0x4u;  // 0033043F add esp, 0x04
    if (c.ebx != 0) {  // 00330444 jz 0x0033049D
        c.edx = R32(c.edi);  // 00330446 mov edx, [edi]
        c.eax = c.esp + 0x10u;  // 00330448 lea eax, [esp+0x10]
        Push(c, c.eax);  // 0033044C push eax
        c.ecx = c.edi;  // 0033044D mov ecx, edi
        CallAt(c, R32(c.edx + 0xB4u), 0x00330455);  // 0033044F call [edx+0xB4]
        c.ecx = R32(c.eax);  // 00330455 mov ecx, [eax]
        c.edx = R32(c.edi);  // 00330457 mov edx, [edi]
        Push(c, c.ecx);  // 00330459 push ecx
        c.ecx = c.edi;  // 0033045A mov ecx, edi
        CallAt(c, R32(c.edx + 0xA4u), 0x00330462);  // 0033045C call [edx+0xA4]
        c.eax = R32(c.edi);  // 00330462 mov eax, [edi]
        Push(c, c.ecx);  // 00330464 push ecx
        FstpF_a3r10(c, c.esp);  // 00330465 fstp [esp]
        Push(c, 0x0u);  // 00330468 push 0x00
        Push(c, 0x0u);  // 0033046A push 0x00
        c.ecx = c.edi;  // 0033046C mov ecx, edi
        CallAt(c, R32(c.eax + 0xCCu), 0x00330474);  // 0033046E call [eax+0xCC]
        c.edx = R32(c.edi);  // 00330474 mov edx, [edi]
        Push(c, c.ecx);  // 00330476 push ecx
        c.ecx = c.edi;  // 00330477 mov ecx, edi
        FstpF_a3r10(c, c.esp);  // 00330479 fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x00330482);  // 0033047C call [edx+0xC8]
        c.eax = R32(c.edi);  // 00330482 mov eax, [edi]
        Push(c, c.ecx);  // 00330484 push ecx
        c.ecx = c.edi;  // 00330485 mov ecx, edi
        FstpF_a3r10(c, c.esp);  // 00330487 fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x00330490);  // 0033048A call [eax+0xB0]
        Push(c, c.eax);  // 00330490 push eax
        Push(c, c.ebx);  // 00330491 push ebx
        c.ecx = 0u;  // 00330492 xor ecx, ecx
        c.edx = 0u;  // 00330494 xor edx, edx
        CallAt(c, 0x00320690, 0x0033049B);  // 00330496 call 0x00320690
        goto loc_0033049F;  // 0033049B jmp 0x0033049F
    }
    c.eax = 0u;  // 0033049D xor eax, eax
loc_0033049F:
    W32(c.esi + 0x3Cu, c.eax);  // 0033049F mov [esi+0x3C], eax
    c.edx = R32(c.eax);  // 003304A2 mov edx, [eax]
    Push(c, 0x2u);  // 003304A4 push 0x02
    c.ecx = c.eax;  // 003304A6 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x003304AE);  // 003304A8 call [edx+0x13C]
    c.ecx = R32(c.esi + 0x3Cu);  // 003304AE mov ecx, [esi+0x3C]
    SetLow8(c.eax, 0xFFu);  // 003304B1 mov al, 0xFF
    W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 003304B3 mov byte ptr [esp+0x10], al
    W8(c.esp + 0x11u, uint8_t((c.eax & 0xFF)));  // 003304B7 mov byte ptr [esp+0x11], al
    W8(c.esp + 0x12u, uint8_t((c.eax & 0xFF)));  // 003304BB mov byte ptr [esp+0x12], al
    W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 003304BF mov byte ptr [esp+0x13], al
    c.edx = R32(c.esp + 0x10u);  // 003304C3 mov edx, [esp+0x10]
    c.eax = R32(c.ecx);  // 003304C7 mov eax, [ecx]
    Push(c, c.edx);  // 003304C9 push edx
    CallAt(c, R32(c.eax + 0x90u), 0x003304D0);  // 003304CA call [eax+0x90]
    c.eax = R32(0x95F900u);  // 003304D0 mov eax, [0x0095F900]
    c.edi = R32(c.eax + 0x1Cu);  // 003304D5 mov edi, [eax+0x1C]
    CallAt(c, 0x0032A0E0, 0x003304DD);  // 003304D8 call 0x0032A0E0
    c.edi = Pop(c);  // 003304DD pop edi
    c.esi = Pop(c);  // 003304DE pop esi
    c.ebx = Pop(c);  // 003304DF pop ebx
    return Ret(c, 0x4);  // 003304E0 ret 0x04
}
}  // namespace decomp

DECOMP_FUNC(00330350) { decomp::HudManager_Setup(ctx); }
