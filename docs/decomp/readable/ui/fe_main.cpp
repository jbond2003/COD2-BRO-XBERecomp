// Reference only, not compiled: the readable versions of functions of src/decomp/ui/fe_main.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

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

DECOMP_FUNC(00011340) {
    decomp::UIElement_SetFlag4(ctx);
}

DECOMP_FUNC(000116B0) {
    decomp::Flags_Set(ctx);
}

DECOMP_FUNC(002B5E80) {
    decomp::String_OrEmpty(ctx);
    decomp::ReturnCdecl(ctx);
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

// the list in edi, wide in bl, the center in xmm0
DECOMP_FUNC(003216E0) {
    decomp::UIMeshList_ScaleXForAspect(ctx.edi, (ctx.ebx & 0xFF) != 0, ctx.xmm[0].f[0]);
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

// this in esi, the item count in edi; owner, width, height, word and flags on the stack (ret 0x14)
DECOMP_FUNC(00315210) {
    ctx.eax = decomp::UIMenu_Init(ctx.esi, int32_t(ctx.edi), decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                  uint16_t(decomp::Arg(ctx, 3)), decomp::Arg(ctx, 4));
    ctx.esp += 4 + 0x14;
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

DECOMP_FUNC(003307A0) {
    ctx.eax = decomp::MissionSuccessFailMenu_ReloadCheckpoint();
    decomp::ReturnCdecl(ctx);
}

// a vector of 3 floats set to (x, y, 0), copied as bits
void SetXY0(uint32_t v, uint32_t x, uint32_t y) {
    at<uint32_t>(v, 0) = x;
    at<uint32_t>(v, 4) = y;
    at<uint32_t>(v, 8) = 0;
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

uint32_t UIText_DeletingDtor(uint32_t text, uint32_t flags) {
    UIText_Dtor(text);
    if (flags & 1) Call(kFree, {text});
    return text;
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

// a text's horizontal (mask 0x30: bits 0x10, 0x20) or vertical (mask 0xc0: bits 0x40, 0x80) alignment: the mask's
// flags cleared through vtable +0xdc (flags, 0), the given one set (flags, 1) when it is one of the two, then the
// lines laid out (UITextBase's, then the layout); eax the layout's
uint32_t UIText_SetAlign(uint32_t text, uint32_t align, uint32_t mask, uint32_t a, uint32_t b) {
    UITextBase_SetAlign(text, align, mask, a, b);
    return CallReg(&X86Context::esi, text, kLayoutLines, {});
}

// a text's position (+0x2c) set to (x, y, 0), then its lines laid out; eax the layout's
uint32_t UIText_SetPosition(uint32_t text, uint32_t x, uint32_t y) {
    SetXY0(text + 0x2C, x, y);
    return CallReg(&X86Context::esi, text, kLayoutLines, {});
}

// a text's height: its line height (UIText_GetLineHeight, stored as a float) plus (line count (vtable +0xc4) - 1)
// times its line spacing (+0x6c), at the game's precision, left on the x87 stack; eax the count - 1
uint32_t UIText_GetTextHeight(uint32_t text) {
    CallReg(&X86Context::ecx, text, kLineHeight, {});
    const float line = float(PopSt0());
    const uint32_t vtable = at<uint32_t>(text, 0);
    const uint32_t n = VCallEax(text, vtable, 0xC4, vtable) - 1u;
    const double rows = X87(double(int32_t(n)) * double(at<float>(text, 0x6C)));
    x87_push(*t_ctx, X87(rows + double(line)));
    return n;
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

// a vertex's color set (the quad in ecx, the vertex in eax): the color's red, green and blue with the vertex's own
// alpha (the top byte of its color, +0x50 + 0x14 a vertex); eax the set's
uint32_t UIQuad_SetVertexColor(uint32_t quad, uint32_t vertex, uint32_t color) {
    const uint32_t alpha = at<uint8_t>(quad + (vertex * 5 + 0x14) * 4, 3);
    return Call(kSetQuadVertexColor, {quad + 0x40, vertex, (alpha << 24) | (color & 0xFFFFFF)});
}

// a vertex's alpha set to its scale (+0x30, a float a vertex) times the given one (the quad in eax, the vertex in ecx)
uint32_t UIQuad_SetVertexAlphaScaled(uint32_t quad, uint32_t vertex, float scale) {
    const float alpha = at<float>(quad + vertex * 4, 0x30) * scale;
    t_ctx->xmm[0].f[0] = alpha;
    return UIQuad_SetVertexAlpha(quad, vertex, alpha);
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

// a world picture placed on screen: its world position (+0x40: x, y, z) projected (nglProjectPointCopy, from a copy
// (x, y, z, x) into it, both in the game's 16-aligned frame) and the screen x and y set through vtable +0x8c. eax
// the set's
uint32_t UIWorldPicture_UpdateScreenPos(uint32_t picture) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t frame = ((entry - 4) & ~15u) - 0x30;  // the game's esp after its pushes
    const uint32_t x = at<uint32_t>(picture, 0x40), y = at<uint32_t>(picture, 0x44), z = at<uint32_t>(picture, 0x48);
    const uint32_t point = frame + 0x10, copy = frame + 0x20;
    const uint32_t v[4] = {x, y, z, x};
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(point, i * 4) = v[i], at<uint32_t>(copy, i * 4) = v[i];
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].u[i] = v[i];
    ctx.xmm[1] = {};
    ctx.xmm[1].u[0] = y;
    ctx.esp = frame;
    Call(kProjectPoint, {point, copy});
    const uint32_t sy = at<uint32_t>(point, 4);
    const uint32_t eax = VCallEax(picture, at<uint32_t>(picture, 0), 0x8C, sy, {at<uint32_t>(point, 0), sy});
    ctx.esp = entry;
    return eax;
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

// every vertex of every quad of a picture given an alpha (times 255 (0x83eb8c) at the game's precision, truncated by
// _ftol) over its own colour. eax the quad count
uint32_t UIPicture_SetAlpha(uint32_t picture, float alpha) {
    X86Context& ctx = *t_ctx;
    uint32_t i = 0;
    if (!at<uint32_t>(picture, 0x28)) return 0;
    x87_push(ctx, X87(double(alpha) * double(g(0x0083EB8C))));
    const uint32_t entry = ctx.esp;
    ctx.esp = entry - 0x18;
    const uint32_t a = Call(kFtol, {}) & 0xFF;
    ctx.esp = entry;
    do {
        const uint32_t quad = at<uint32_t>(at<uint32_t>(picture, 0x20), i * 4);
        for (uint32_t v = 0; v < 4; v++) {
            const uint32_t color = at<uint32_t>(quad, 0x50 + v * 0x14);
            Call(kSetQuadVertexColor, {quad + 0x40, v, (a << 24) | (color & 0xFFFFFF)});
        }
        i++;
    } while (i < at<uint32_t>(picture, 0x28));
    return i;
}

// two colours multiplied byte by byte (each a * b / 255) into out (ecx); returns out
uint32_t Color_Modulate(uint32_t out, uint32_t a, uint32_t b) {
    for (uint32_t i = 0; i < 4; i++) {
        const int32_t product = int32_t(((a >> (i * 8)) & 0xFF) * ((b >> (i * 8)) & 0xFF));
        at<uint8_t>(out, i) = uint8_t(product / 255);
    }
    return out;
}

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

DECOMP_FUNC(00012460) {
    ctx.eax = decomp::UIText_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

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
DECOMP_FUNC(00320570) {
    ctx.xmm[0] = {};
    ctx.eax = decomp::UIText_SetPosition(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// ecx the text; the height on the x87 stack
DECOMP_FUNC(0032BA80) {
    ctx.eax = decomp::UIText_GetTextHeight(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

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
DECOMP_FUNC(00322D10) {
    ctx.xmm[0] = {};
    ctx.eax = decomp::UIQuad_SetVertexAlphaScaled(ctx.eax, ctx.ecx, decomp::ArgF(ctx, 0));
    ctx.esp += 4 + 4;
}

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

DECOMP_FUNC(00322C70) {
    decomp::UIQuad_GetVertexExtent(ctx.ecx, ctx.eax, false);
    ctx.ecx = ctx.eax;
    decomp::ReturnCdecl(ctx);
}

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
DECOMP_FUNC(00321030) {
    ctx.eax = decomp::UIText_GetLineHeight(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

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
DECOMP_FUNC(0032C190) {
    ctx.eax = decomp::UIWorldPicture_UpdateScreenPos(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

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
DECOMP_FUNC(00321890) {
    ctx.eax = decomp::UIPicture_SetAlpha(ctx.ecx, decomp::ArgF(ctx, 0));
    ctx.esp += 4 + 4;
}

// the out in ecx, the two colours on the stack
DECOMP_FUNC(00316E20) {
    ctx.eax = decomp::Color_Modulate(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// a method that leaves its float result on the x87 stack, taken as the game's fstp to a float takes it
float VirtualFloat(uint32_t object, uint32_t slot, uint32_t X86Context::*vtable_reg) {
    X86Context& ctx = *t_ctx;
    Virtual(object, slot, vtable_reg, {});
    const float v = float(X87_ST(0));
    x87_pop(ctx);
    return v;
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

// UITextBase_SetTransform: a text placed by a parent's matrix (m) and alpha. Relative (flag bit 0 of +0x10): its
// position (+0x2c, +0x30) moved by the matrix's translation (m +0x30, +0x34), its scale (+0x38, +0x3c) times the
// matrix's (m +0, +0x14), its alpha (vtable +0x88) its own (+4) times the parent's. Else its position the matrix's
// translation plus its base (+0x20, +0x24), its scale the matrix's times its base scale (+0x44, +0x48), its alpha the
// parent's
uint32_t UITextBase_SetTransform(uint32_t text, uint32_t m, float alpha) {
    const bool relative = at<uint8_t>(text, 0x10) & 1;
    if (relative) {
        at<float>(text, 0x2C) = at<float>(m, 0x30) + at<float>(text, 0x2C);
        at<float>(text, 0x30) = at<float>(m, 0x34) + at<float>(text, 0x30);
        at<float>(text, 0x38) = at<float>(m, 0) * at<float>(text, 0x38);
        at<float>(text, 0x3C) = at<float>(m, 0x14) * at<float>(text, 0x3C);
        const float a = at<float>(text, 4) * alpha;
        return Virtual(text, 0x88, kRegEax, {Bits(a)});
    }
    at<float>(text, 0x2C) = at<float>(m, 0x30) + at<float>(text, 0x20);
    at<float>(text, 0x30) = at<float>(text, 0x24) + at<float>(m, 0x34);
    at<float>(text, 0x38) = at<float>(m, 0) * at<float>(text, 0x44);
    at<float>(text, 0x3C) = at<float>(m, 0x14) * at<float>(text, 0x48);
    return Virtual(text, 0x88, kRegEdx, {Bits(alpha)}, {{kRegEax, Bits(alpha)}});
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

// UIText_SetTransform: as UITextBase_SetTransform for a text of lines, its y scale the matrix's with the sign flipped
// (0x82e0b4): relative (flag bit 0 of +0x10), its position moved and its scale multiplied; else its position the
// matrix's translation plus its base (+0x20, +0x24) and its scale the matrix's (z 0); its line height (+0x6c) its
// spacing (+0x68) times the y scale, the alpha set (vtable +0x88) and the lines laid out again (UIText_LayoutLines,
// esi the text). eax the layout's
uint32_t UIText_SetTransform(uint32_t text, uint32_t m, float alpha) {
    const bool relative = at<uint8_t>(text, 0x10) & 1;
    const float flipped = std::bit_cast<float>(title_global<uint32_t>(0x0082E0B4) ^ at<uint32_t>(m, 0x14));
    if (relative) {
        const float y = at<float>(text, 0x30) + at<float>(m, 0x34);
        at<float>(text, 0x2C) = at<float>(m, 0x30) + at<float>(text, 0x2C);
        at<float>(text, 0x30) = y;
        at<float>(text, 0x34) = 0.0f;
        at<float>(text, 0x38) = at<float>(m, 0) * at<float>(text, 0x38);
        at<float>(text, 0x3C) = flipped * at<float>(text, 0x3C);
    } else {
        const float y = at<float>(text, 0x24) + at<float>(m, 0x34);
        at<float>(text, 0x2C) = at<float>(m, 0x30) + at<float>(text, 0x20);
        at<float>(text, 0x30) = y;
        at<float>(text, 0x34) = 0.0f;
        at<float>(text, 0x38) = at<float>(m, 0);
        at<float>(text, 0x3C) = flipped;
        at<float>(text, 0x40) = 0.0f;
    }
    at<float>(text, 0x6C) = at<float>(text, 0x68) * at<float>(text, 0x3C);
    uint32_t eax;
    if (relative) {
        const float a = at<float>(text, 4) * alpha;
        eax = Virtual(text, 0x88, kRegEax, {Bits(a)});
    } else {
        eax = Virtual(text, 0x88, kRegEdx, {Bits(alpha)}, {{kRegEax, Bits(alpha)}});
    }
    return CallRegs(kLayoutLines, {{&X86Context::esi, text}, {kRegEax, eax}}, {});
}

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
DECOMP_FUNC(0032BC00) {
    ctx.eax = decomp::UITextBase_SetTransform(ctx.ecx, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1));
    ctx.esp += 4 + 8;
}

// thiscall: the picture in ecx; the matrix and the alpha on the stack (ret 8)
DECOMP_FUNC(00337460) {
    ctx.eax = decomp::UIPicture_SetTransform(ctx.ecx, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1));
    ctx.esp += 4 + 8;
}

// thiscall: the text in ecx; the matrix and the alpha on the stack (ret 8)
DECOMP_FUNC(0032AF10) {
    ctx.eax = decomp::UIText_SetTransform(ctx.ecx, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1));
    ctx.esp += 4 + 8;
}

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

// thiscall: the text in ecx; the first line and the end (ret 8)
DECOMP_FUNC(0032BAB0) {
    ctx.eax = decomp::UIText_DrawLines(ctx.ecx);
    ctx.esp += 4 + 8;
}

uint32_t FE_BonusVehicleReleaseImage(uint32_t menu);

uint32_t FE_BonusConceptReleaseImage(uint32_t menu);

uint32_t FE_BonusWeaponReleaseImage(uint32_t menu);

// the special concept's picture dropped (texture +0x4c cleared, file +0x44, buffer +0x48)
uint32_t FE_BonusCEReleaseImage(uint32_t menu) {
    Pushed edi(t_ctx->edi);
    return ReleaseImage(menu, 0x4C, 0x44, 0x48, true);
}

// the bonus materials' picture dropped (texture +0x90 left as it is, file +0x88, buffer +0x8c)
uint32_t FE_BonusMainReleaseImage(uint32_t menu) { return ReleaseImage(menu, 0x90, 0x88, 0x8C, false); }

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

DECOMP_FUNC(0030C010) {
    ctx.eax = decomp::FE_BonusCEReleaseImage(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0030DCC0) {
    ctx.eax = decomp::FE_BonusMainReleaseImage(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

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

// FE_SetDifficultyPicture: the difficulty menu's three pictures (named by 0x82B24C and the number, found in the
// panel +0x34 by 0x321650 and then by their place in its list; not found reads the slot before the list) shown for
// selected and hidden for the others; the menu's two arrows (+0x3c, +0x40) by its selection (+0x22: first, last or
// between)
void FE_SetDifficultyPicture(uint32_t menu, int32_t selected) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    const uint32_t name = entry - 0xC;  // the game's 12-byte frame buffer
    Depth frame(entry - 0x18);
    for (int32_t i = 0; i < 3; i++) {
        Call(0x001EE901, {name, 0x0082B24C, uint32_t(i)});
        const uint32_t panel = at<uint32_t>(menu, 0x34);
        const uint32_t found = CallEax(0x00321650, panel, {name});
        const uint32_t list = at<uint32_t>(panel, 0);
        const uint32_t end = list + at<uint32_t>(panel, 8) * 4;
        int32_t index = -1;
        for (uint32_t p = list; p != end; p += 4) {
            if (kernel::R32(p) == found) {
                index = int32_t((p - list) >> 2);
                break;
            }
        }
        VCall(kernel::R32(list + uint32_t(index) * 4), 0x34, {i == selected ? 1u : 0u});
    }
    const int16_t selection = at<int16_t>(menu, 0x22);
    const uint32_t first = selection == 0 ? 0u : 0x3F800000u;
    const uint32_t second = selection == 0 || selection == 1 ? 0x3F800000u : 0u;
    VCall(at<uint32_t>(menu, 0x3C), 0x7C, {first});
    VCall(at<uint32_t>(menu, 0x40), 0x7C, {second});
}

// the text in esi, ten arguments (ret 0x28); eax the text
DECOMP_FUNC(00315B10) {
    using decomp::Arg;
    ctx.eax = decomp::UIText_Init(ctx.esi, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), int32_t(Arg(ctx, 4)),
                                  int32_t(Arg(ctx, 5)), Arg(ctx, 6), uint8_t(Arg(ctx, 7)), uint8_t(Arg(ctx, 8)),
                                  Arg(ctx, 9));
    ctx.esp += 4 + 0x28;
}

// the menu in edi, the selected one on the stack (ret 4)
DECOMP_FUNC(00325D60) {
    decomp::FE_SetDifficultyPicture(ctx.edi, int32_t(decomp::Arg(ctx, 0)));
    ctx.esp += 4 + 4;
}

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
DECOMP_FUNC(0032CF50) {
    ctx.eax = decomp::Profile_SetDefaults(ctx.esi, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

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

// the name and the data (cdecl)
DECOMP_FUNC(003393F0) {
    ctx.eax = decomp::FE_LoadPanel(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the text and seven words on the stack, ecx and edx (ret 0x20)
DECOMP_FUNC(00320690) {
    ctx.eax = decomp::UIText_Construct(ctx.ecx, ctx.edx);
    ctx.esp += 4 + 0x20;
}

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

// the first items' names (their +0x30, eax the items, edx the vtable); the menu in esi
uint32_t SetItemNames(uint32_t menu, std::initializer_list<uint32_t> names) {
    uint32_t eax = 0, i = 0;
    for (uint32_t name : names) {
        const uint32_t items = at<uint32_t>(menu, 4), item = at<uint32_t>(items, i++ * 4);
        eax = CallRegs(Slot(item, 0x30), {{kEcx, item}, {kEax, items}, {kEdx, Vtable(item)}, {kEsi, menu}}, {name});
    }
    return eax;
}

// the bonus movies' five names, the movie flag (+0x3c) cleared, the selection (+0x22) set to the kept one (+0x40)
uint32_t FE_BonusMovieLabel(uint32_t menu) {
    uint32_t eax = SetItemNames(menu, {0x0082AA8C, 0x0082AA7C, 0x0082AA6C, 0x0082AA5C, 0x0082AA4C});
    eax = (eax & 0xFFFF0000u) | at<uint16_t>(menu, 0x40);
    at<uint8_t>(menu, 0x3C) = 0;
    at<uint16_t>(menu, 0x22) = uint16_t(eax);
    return eax;
}

// the special concept art's six category names
uint32_t FE_BonusArtCategoryLabel(uint32_t menu) {
    return SetItemNames(menu, {0x0082A928, 0x0082A914, 0x0082A900, 0x0082A8F0, 0x0082A8E0, 0x0082A8D0});
}

// "page / pages" ("%i / %i" at 0x82bb5c) printed into a 32-byte frame and set on +0x3c (the menu in esi)
uint32_t SetPageText(uint32_t menu, uint32_t page, uint32_t pages) {
    X86Context& c = *t_ctx;
    StackDepth frame(0x20);
    const uint32_t text = c.esp;
    Call(0x001EE901, {text, 0x0082BB5C, page, pages});  // sprintf
    const uint32_t o = at<uint32_t>(menu, 0x3C);
    return CallRegs(Slot(o, 0x6C), {{kEcx, o}, {kEax, text}, {kEdx, Vtable(o)}, {kEsi, menu}}, {text});
}

// the bonus concepts' page text: the category's page (+0x8c) of the pages unlocked (+0x44 of the next mission's record,
// 0x95f968: every one when all are open ([0x8dce54]), else only below the missions played, 0 past them)
uint32_t FE_BonusConceptSetText(uint32_t menu) {
    const int32_t category = at<int16_t>(menu, 0x22);
    const uint32_t next = uint32_t(category + 1);
    uint32_t pages;
    if (title_global<uint8_t>(0x008DCE54) != 0 || title_global<int32_t>(0x008DCE44) > int32_t(next))
        pages = title_global<uint32_t>(0x0095F968 + next * 0x48);
    else
        pages = 0;
    return SetPageText(menu, at<uint32_t>(menu, 0x8C + uint32_t(category) * 4), pages);
}

// the special concept art's page text: the category's page (+0x130) of its pages (38, 15, 15, 3, 9, 11; 0 past them)
uint32_t FE_BonusCESetText(uint32_t menu) {
    static constexpr uint32_t kPages[6] = {0x26, 0x0F, 0x0F, 3, 9, 0x0B};
    const int32_t category = at<int16_t>(menu, 0x22);
    const uint32_t pages = uint32_t(category) <= 5 ? kPages[category] : 0;
    return SetPageText(menu, at<uint32_t>(menu, 0x130 + uint32_t(category) * 4), pages);
}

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

DECOMP_FUNC(0030C130) {
    ctx.eax = decomp::FE_BonusMovieLabel(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0030C070) {
    ctx.eax = decomp::FE_BonusArtCategoryLabel(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00312AD0) {
    ctx.eax = decomp::FE_BonusConceptSetText(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0030BF90) {
    ctx.eax = decomp::FE_BonusCESetText(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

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

// a float field on the x87 stack
void GetFloatField(X86Context& c, uint32_t off) {
    x87_push(c, double(RF(c.ecx + off)));
    c.esp += 4;
}

DECOMP_FUNC(00011270) { ScriptString_InitEmpty(ctx); }

DECOMP_FUNC(00011300) { UIElement_GetDepth(ctx); }

DECOMP_FUNC(000114B0) { UITextBase_AssignString(ctx, 0x54); }

DECOMP_FUNC(00011530) { UITextBase_AssignString(ctx, 0x1C); }

DECOMP_FUNC(00011580) { SetFloatField(ctx, 0x2C); }

DECOMP_FUNC(000115C0) { SetWordField(ctx, 0x58); }

DECOMP_FUNC(00011610) { GetFloatField(ctx, 0x38); }

DECOMP_FUNC(00011640) { GetWordField(ctx, 0x18); }

DECOMP_FUNC(00011690) { GetFloatField(ctx, 0x2C); }

DECOMP_FUNC(00011760) { GetWordField(ctx, 0x78); }

DECOMP_FUNC(000118C0) { SetFloatField(ctx, 0x64); }

int32_t Save_FirstPort();

// Save_FirstPort
DECOMP_FUNC(000D13C0) {
    ctx.eax = uint32_t(decomp::Save_FirstPort());
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002FEF80) {
    decomp::Profile_ScrCall(ctx);
    decomp::ReturnCdecl(ctx);
}

// the menu in esi
DECOMP_FUNC(0032EA00) {
    ctx.eax = decomp::UIMenu_FreeItems(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the characters of a script string's block (0 for none, as the game's code reads them)
uint32_t StringChars(uint32_t block) { return block ? block + 6 : 0; }

// whether two C strings in game memory are the same (the game's inline strcmp, only its equality used)
bool SameString(uint32_t a, uint32_t b) {
    for (uint32_t i = 0;; i++) {
        const uint8_t c = at<uint8_t>(a, i);
        if (c != at<uint8_t>(b, i)) return false;
        if (!c) return true;
    }
}

// the text of a panel whose name (a copy through vtable +0x9c into the argument's own slot, released after each
// compare) is the given one (ebx); 0 when none. The calls go at the game's depth (3 registers pushed)
uint32_t Panel_FindText(uint32_t panel, uint32_t name, uint32_t slot) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    ctx.esp = entry - 0xC;
    uint32_t found = 0;
    for (uint32_t i = 0; i < at<uint32_t>(panel, 0x14); i++) {
        const uint32_t text = at<uint32_t>(at<uint32_t>(panel, 0xC), i * 4);
        const uint32_t copy = CallRegs(at<uint32_t>(at<uint32_t>(text, 0), 0x9C),
                                       {{&X86Context::ecx, text}, {&X86Context::eax, slot}}, {slot});
        const bool same = SameString(StringChars(at<uint32_t>(copy, 0)), name);
        CallReg(&X86Context::ecx, slot, kStringRelease, {});
        if (same) {
            found = at<uint32_t>(at<uint32_t>(panel, 0xC), i * 4);
            break;
        }
    }
    ctx.esp = entry;
    return found;
}

// the picture in a list (+0 the pictures, +8 their count) whose name (+0x3c) is the given one; when none, the UI's
// default picture (Panel_GetDefaultPicture on 0x95f8d0, at the game's depth: 5 registers pushed)
uint32_t Panel_FindPicture(uint32_t list, uint32_t name) {
    const uint32_t count = at<uint32_t>(list, 8);
    const uint32_t pictures = at<uint32_t>(list, 0);
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t picture = at<uint32_t>(pictures, i * 4);
        if (SameString(StringChars(at<uint32_t>(picture, 0x3C)), name)) return picture;
    }
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    ctx.esp = entry - 0x14;
    const uint32_t picture = CallReg(&X86Context::edi, kDefaultPanel, kDefaultPicture, {});
    ctx.esp = entry;
    return picture;
}

// the panel on the stack, the name in ebx (ret 4)
DECOMP_FUNC(003215C0) {
    ctx.eax = decomp::Panel_FindText(decomp::Arg(ctx, 0), ctx.ebx, ctx.esp + 4);
    ctx.esp += 4 + 4;
}

// the list in eax, the name on the stack (ret 4)
DECOMP_FUNC(00321650) {
    ctx.eax = decomp::Panel_FindPicture(ctx.eax, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// UI_PlayTypeSound: the keyboard's typing sound (0x82b1b0) played; answers SoundSystem_Play's eax, or -1 without the
// sound
uint32_t UI_PlayTypeSound() {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t a = AlignedFrame(entry, 0x28);
    const uint32_t out = a + 4;
    const uint32_t system = title_global<uint32_t>(0x0095F4C4);
    ctx.esp = a - 8;  // push esi, edi
    SoundVectors(out);
    uint32_t eax = CallRegs(kSoundByName, {{kEsi, 0}, {kEdi, system}}, {0x0082B1B0});
    if (eax != 0xFFFFFFFFu) eax = Play(eax, out, 0, {{kEsi, 0}, {kEdi, system}});
    ctx.esp = entry;
    return eax;
}

DECOMP_FUNC(0032D660) {
    ctx.eax = decomp::UI_PlayTypeSound();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(003205C0) { decomp::UIText_SetScale(ctx); }
