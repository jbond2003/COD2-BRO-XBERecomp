// Reference only, not compiled: the readable versions of functions of src/decomp/ui/ui_menu.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

// UI_DrawPillarboxBars (a menu on the stack, ret 4): two black bars, 0 to 80 and 560 to 640, the full height, their
// alpha the menu's picture's (+0xc, vtable +0x28, on the x87 stack) less 100
uint32_t UI_DrawPillarboxBars(uint32_t menu) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t quad = entry - 0x64;
    ctx.esp = quad;
    Call(kQuadInit, {quad});
    const uint32_t picture = at<uint32_t>(menu, 0xC);
    CallReg(&X86Context::ecx, picture, at<uint32_t>(at<uint32_t>(picture, 0), 0x28), {});
    X87_ST(0) = x87_prec(ctx, X87_ST(0) - double(g(0x0083EB90)));
    const float alpha = float(X87_ST(0));
    x87_pop(ctx);
    Call(kQuadAlpha, {quad, Bits(alpha)});
    Call(kQuadRect, {quad, 0, 0, 0x42A00000, 0x43F00000});
    Call(kQuadColor, {quad, 0xFF000000});
    Call(kQuadDraw, {quad});
    Call(kQuadRect, {quad, 0x440C0000, 0, 0x44200000, 0x43F00000});
    const uint32_t r = Call(kQuadDraw, {quad});
    ctx.esp = entry;
    return r;
}

// the menu on the stack (ret 4)
DECOMP_FUNC(00310E10) {
    ctx.eax = decomp::UI_DrawPillarboxBars(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

uint32_t Low8(uint32_t reg, uint8_t v) { return (reg & ~0xFFu) | v; }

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

// the token in eax, the text in ecx, then the value's pointer, the value and the length's pointer on the stack
DECOMP_FUNC(0030F9B0) {
    decomp::UI_MatchButtonToken(ctx.eax, ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the table in eax
DECOMP_FUNC(00312F60) {
    decomp::UIRoot_InitChapterTable(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// UIGridMenu_Init: as UIMenu_Init for a grid menu (vtable 0x008294d8): no size, +0x28 1, every field cleared first;
// the owner's +0x24 method is asked without a check for none
uint32_t UIGridMenu_Init(uint32_t self, int32_t count, uint32_t owner, uint32_t flags) {
    at<uint32_t>(self, 0x2C) = 0;
    at<uint16_t>(self, 0x28) = 1;
    at<uint8_t>(self, 0x31) = 1;
    Zero32(self, {0x0C, 0x10, 0x14, 0x18, 0x04, 0x08});
    at<uint16_t>(self, 0x26) = 0;
    at<uint16_t>(self, 0x2A) = 0;
    at<uint16_t>(self, 0x20) = 0;
    at<uint16_t>(self, 0x22) = 0xFFFF;
    at<uint16_t>(self, 0x24) = 0xFFFF;
    at<uint8_t>(self, 0x30) = 0;
    at<uint32_t>(self, 0) = 0x008294D8;
    at<uint32_t>(self, 4) = Call(kAlloc16, {uint32_t(count) * 4});
    for (int32_t i = 0; i < count; i++) at<uint32_t>(at<uint32_t>(self, 4), uint32_t(i) * 4) = 0;
    at<uint16_t>(self, 0x20) = 0;
    at<uint16_t>(self, 0x22) = 0xFFFF;
    at<uint32_t>(self, 8) = owner;
    at<uint16_t>(self, 0x2A) = uint16_t(flags & 0xFFFFFDFF);
    at<uint16_t>(self, 0x26) = uint16_t(count);
    at<uint32_t>(self, 0x14) = 0x1C;
    at<uint32_t>(self, 0x18) = 0;
    at<uint8_t>(self, 0x33) = uint8_t(Method(owner, 0x24));
    return self;
}

// UIScreenMgr_Init: a screen manager (vtable 0x0082a5f8) with room for count screens, its +0x08, no screen active
// (+0x0c -1); its +0x18 method adds the screens, then each screen's +0x1c method runs
uint32_t UIScreenMgr_Init(uint32_t self, uint32_t count, uint32_t arg) {
    at<uint32_t>(self, 0x10) = count;
    at<uint32_t>(self, 0) = 0x0082A5F8;
    at<uint32_t>(self, 4) = Call(kAlloc16, {count << 2});
    at<uint32_t>(self, 0x14) = 0;
    at<uint32_t>(self, 8) = arg;
    at<uint32_t>(self, 0xC) = 0xFFFFFFFF;
    at<uint8_t>(self, 0x1A) = 0;
    Method(self, 0x18);
    for (int32_t i = 0; i < at<int32_t>(self, 0x14); i++) Method(at<uint32_t>(at<uint32_t>(self, 4), uint32_t(i) * 4), 0x1C);
    return self;
}

uint32_t ScreenMenu_Construct(uint32_t self, uint32_t owner);

uint32_t CreateProfileMenu_Construct(uint32_t self, uint32_t owner);

// the single-player and main menus (5 items): vtable 0x00829410 or 0x00829b80
uint32_t MainMenu_Construct(uint32_t self, uint32_t owner, uint32_t vtable) {
    MenuInit(self, owner, 5);
    Zero32(self, {0x34, 0x38, 0x3C, 0x48});
    at<uint8_t>(self, 0x44) = 0;
    at<uint32_t>(self, 0) = vtable;
    at<uint8_t>(self, 0x33) = 5;
    at<float>(self, 0x40) = 0.0f;
    SetXmm0(0.0f);
    return self;
}

uint32_t SpecialMaterialsMenu_Construct(uint32_t self, uint32_t owner);

uint32_t GameplayMenu_Construct(uint32_t self, uint32_t owner);

uint32_t ChapterMenu_Construct(uint32_t self, uint32_t owner);

uint32_t ControllerConfigMenu_Construct(uint32_t self, uint32_t owner);

uint32_t SpecialConceptMenu_Construct(uint32_t self, uint32_t owner);

uint32_t BonusMenu_Construct(uint32_t self, uint32_t owner, const BonusLayout& l);

uint32_t ProfileMenu_Construct(uint32_t self, uint32_t owner);

// DialogMgr_Construct: a screen manager of 2 (vtable 0x0082881c, +0x1a on) with its cleared 0x48-byte state (+0x1c)
// and two dialogs added
uint32_t DialogMgr_Construct(uint32_t self) {
    UIScreenMgr_Init(self, 2, 0);
    at<uint32_t>(self, 0) = 0x0082881C;
    at<uint8_t>(self, 0x1A) = 1;
    const uint32_t state = Call(kAlloc, {0x48});
    if (state != 0) {
        Zero32(state, {0, 4, 8, 0x0C});
        at<float>(state, 0x3C) = 0.0f;
        at<float>(state, 0x40) = 0.0f;
        Zero32(state, {0x30, 0x10, 0x14, 0x24, 0x28, 0x2C, 0x1C, 0x20});
        Zero8(state, {0x44, 0x45});
        SetXmm0(0.0f);
    }
    at<uint32_t>(self, 0x1C) = state;
    for (int k = 0; k < 2; k++) {
        const uint32_t mem = Call(kAlloc, {0x5C});
        const uint32_t dialog = mem != 0 ? UIDialog_Construct(mem, self) : 0;
        at<uint32_t>(at<uint32_t>(self, 4), at<uint32_t>(self, 0x14) * 4) = dialog;
        at<uint32_t>(self, 0x14) += 1;
    }
    at<uint8_t>(self, 0x20) = 0;
    return self;
}

// UIRoot_Construct (vtable 0x0082a5f4): its table at +0x54 set up (0x00312f60), every field cleared, +0x47 on,
// +0x50 -1, and its 0x3c-byte empty menu (vtable 0x00829280) made at +0x24
uint32_t UIRoot_Construct(uint32_t self) {
    at<uint32_t>(self, 0) = 0x0082A5F4;
    CallEax(0x00312F60, self + 0x54, {});
    Zero32(self, {0x28, 0x2C, 0x30, 0x34});
    at<uint8_t>(self, 0x43) = 0;
    at<float>(self, 0x38) = 0.0f;
    Zero8(self, {0x48, 0x49});
    at<float>(self, 0x444) = 0.0f;
    Zero8(self, {0x45, 0x44, 0x4A, 0x4B, 0x4C, 0x4D, 0x46, 0x4F, 0x4E});
    at<uint8_t>(self, 0x47) = 1;
    at<uint32_t>(self, 0x50) = 0xFFFFFFFF;
    for (uint32_t i = 0; i < 7; i++) {
        at<uint32_t>(self, 4 + i * 4) = 0;
        at<uint8_t>(self, 0x3C + i) = 0;
    }
    SetXmm0(0.0f);
    const uint32_t menu = Call(kAlloc, {0x3C});
    if (menu != 0) {
        Zero32(menu, {0x2C, 0x0C, 0x10, 0x14, 0x18, 0x04, 0x08, 0x34, 0x38});
        at<uint16_t>(menu, 0x26) = 0;
        at<uint16_t>(menu, 0x2A) = 0;
        at<uint16_t>(menu, 0x20) = 0;
        Zero8(menu, {0x30, 0x33});
        at<uint16_t>(menu, 0x28) = 1;
        at<uint16_t>(menu, 0x22) = 0xFFFF;
        at<uint16_t>(menu, 0x24) = 0xFFFF;
        at<uint8_t>(menu, 0x31) = 1;
        at<uint32_t>(menu, 0) = 0x00829280;
    }
    at<uint32_t>(self, 0x24) = menu;
    return self;
}

// a virtual method of obj with one argument, the vtable in vreg as the game's call has it (more registers optional)
void ScrollMethod(uint32_t obj, uint32_t X86Context::*vreg, uint32_t slot, uint32_t arg) {
    const uint32_t vt = at<uint32_t>(obj, 0);
    CallRegs(at<uint32_t>(vt, slot), {{vreg, vt}, {kEcx, obj}}, {arg});
}

// one of the scroll bar's texts: a UIText (0x98 bytes) at (x, y), depth 0, 1, scale 0.6, the colour 0 and both
// alignments 0, its arguments pushed below the frame (esp) as the game's call at ret has them
uint32_t ScrollText(uint32_t frame, uint32_t x, uint32_t y, uint32_t ret) {
    X86Context& ctx = *t_ctx;
    uint32_t text = Call(kAlloc, {0x98});
    if (text == 0) return 0;
    at<uint32_t>(frame, 0) = 0;
    const uint32_t args[8] = {text, 0, x, y, 0, 1, 0x3F19999A, 0};
    for (uint32_t i = 0; i < 8; i++) kernel::W32(frame - 0x20 + i * 4, args[i]);
    kernel::W32(frame - 0x24, ret);
    const uint32_t eax = ctx.eax, ecx = ctx.ecx, edx = ctx.edx;
    ctx.esp = frame - 0x24;
    ctx.eax = text, ctx.ecx = 0, ctx.edx = 0;
    text = UIText_Construct(0, 0);
    ctx.eax = eax, ctx.ecx = ecx, ctx.edx = edx;
    ctx.esp = frame;
    return text;
}

// the text's set-up: its +0x50 method given 0x40, its colour (+0x90) black and opaque (the dword at the frame's
// base), its +0xe4 method 0x14, then the last method (with the vtable in edx) and its argument
void ScrollTextSetup(uint32_t self, uint32_t slot, uint32_t frame, uint32_t last, uint32_t arg) {
    uint32_t text = at<uint32_t>(self, slot);
    uint32_t vt = at<uint32_t>(text, 0);
    CallRegs(at<uint32_t>(vt, 0x50), {{kEax, text}, {kEcx, text}, {kEdx, vt}}, {0x40});
    text = at<uint32_t>(self, slot);
    vt = at<uint32_t>(text, 0);
    at<uint8_t>(frame, 0) = 0;
    at<uint8_t>(frame, 1) = 0;
    at<uint8_t>(frame, 2) = 0;
    at<uint8_t>(frame, 3) = 0xFF;
    const uint32_t colour = at<uint32_t>(frame, 0);
    CallRegs(at<uint32_t>(vt, 0x90), {{kEax, vt}, {kEcx, text}, {kEdx, colour}}, {colour});
    ScrollMethod(at<uint32_t>(self, slot), kEax, 0xE4, 0x14);
    ScrollMethod(at<uint32_t>(self, slot), kEdx, last, arg);
}

// a quad's four corners (x, y, 0) at the address, x and y from the constants' addresses
void ScrollCorners(uint32_t quad, const uint32_t (&xy)[8]) {
    for (uint32_t i = 0; i < 4; i++) {
        at<float>(quad, i * 12) = g(xy[i * 2]);
        at<float>(quad, i * 12 + 4) = g(xy[i * 2 + 1]);
        at<float>(quad, i * 12 + 8) = 0.0f;
    }
}

// the colour c8 c8 c8 ff at the four corners, at the address
void ScrollColours(uint32_t colours) {
    for (uint32_t i = 0; i < 16; i++) at<uint8_t>(colours, i) = (i & 3) == 3 ? 0xFF : 0xC8;
}

// the xmm registers as the game leaves them before a picture's allocation: xmm0 0, xmm1 up from the constants
// (an address 0 leaves the register as it is)
void ScrollXmm(uint32_t x1, uint32_t x2, uint32_t x3) {
    X86Context& ctx = *t_ctx;
    const uint32_t v[4] = {0, x1, x2, x3};
    for (int r = 0; r < 4; r++) {
        if (r > 0 && v[r] == 0) continue;
        for (int i = 0; i < 4; i++) ctx.xmm[r].u[i] = 0;
        if (v[r] != 0) ctx.xmm[r].f[0] = g(v[r]);
    }
}

// one of the scroll bar's pictures (0x40 bytes) of the given name, stored in the slot, its +0x3c method given the
// quad, the colours, 1, the size and the empty string (its answer returned). The picture stays in esi as in the game
uint32_t ScrollPicture(uint32_t self, uint32_t slot, uint32_t name, uint32_t quad, uint32_t colours, uint32_t size) {
    X86Context& ctx = *t_ctx;
    uint32_t picture = Call(kAlloc, {0x40});
    if (picture != 0) {
        kernel::W32(ctx.esp - 4, name);
        ctx.esi = picture;
        const uint32_t eax = ctx.eax;
        ctx.eax = picture;
        picture = UIPicture_Init(picture, name);
        ctx.eax = eax;
    }
    at<uint32_t>(self, slot) = picture;
    const uint32_t vt = at<uint32_t>(picture, 0);
    return CallRegs(at<uint32_t>(vt, 0x3C), {{kEax, picture}, {kEcx, picture}, {kEdx, vt}}, {quad, colours, 1, size, 0x0082DFEB});
}

// UIScrollBar_Construct: the front end's scroll bar (this in edi): two texts, at (0, 0) (+0x28, its +0x13c method
// 3) and at (-40, -40) (+0x2c, its +0x110 method 0.8), then its four pictures, each four corners in screen space with
// the colour c8 c8 c8 ff at each: scroll_back (+0x08, x 471..475, y 132..348, size 80), scroll_arrow_top (+0x00, a
// triangle: the tip (472.5, 125) twice, the base 467.5..477.5 at y 130), scroll_arrow_bottom (+0x04, the base at y
// 350, the tip (472.5, 355) twice) and scroll_indicator (+0x0c, x 467.5..477.5, y 130..135, size 50); +0x34 472.5
// (xmm0 too). The corners and colours are built in the game's own stack frame; eax is left as the last picture's
// method answered
uint32_t UIScrollBar_Construct(uint32_t self) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t frame = entry - 0xE4;  // sub esp, 0xe4
    ctx.esp = frame;
    at<uint32_t>(self, 0x28) = ScrollText(frame, 0, 0, 0x0032A127);
    ScrollTextSetup(self, 0x28, frame, 0x13C, 3);
    const uint32_t text = ScrollText(frame, 0xC2200000, 0xC2200000, 0x0032A1BA);
    const uint32_t ebx = ctx.ebx, esi = ctx.esi;
    kernel::W32(frame - 4, ebx);  // push ebx
    kernel::W32(frame - 8, esi);  // push esi
    ctx.esp = frame - 8;
    at<uint32_t>(self, 0x2C) = text;
    ScrollTextSetup(self, 0x2C, frame, 0x110, 0x3F4CCCCD);
    ctx.ebx = (ebx & 0xFFFFFF00u) | 0xC8;  // mov bl, 0xc8

    ScrollCorners(frame + 0x24, {0x0083EF5C, 0x0083EF58, 0x0083EF54, 0x0083EF58, 0x0083EF5C, 0x0083EF50, 0x0083EF54, 0x0083EF50});
    ScrollColours(frame + 4);
    ScrollXmm(0x0083EF50, 0x0083EF58, 0x0083EF54);
    ScrollPicture(self, 0x08, 0x0082CA98, frame + 0x24, frame + 4, 0x42A00000);
    ScrollCorners(frame + 0x84, {0x0083EF48, 0x0083EF4C, 0x0083EF48, 0x0083EF4C, 0x0083EF44, 0x0083EF3C, 0x0083EF40, 0x0083EF3C});
    ScrollXmm(0x0083EF3C, 0x0083EF40, 0);
    ScrollPicture(self, 0x00, 0x0082CA84, frame + 0x84, frame + 4, 0x42A00000);
    ScrollCorners(frame + 0x54, {0x0083EF44, 0x0083EF38, 0x0083EF40, 0x0083EF38, 0x0083EF48, 0x0083EF34, 0x0083EF48, 0x0083EF34});
    ScrollXmm(0x0083EF34, 0x0083EF48, 0);
    ScrollPicture(self, 0x04, 0x0082CA70, frame + 0x54, frame + 4, 0x42A00000);
    ScrollCorners(frame + 0xB4, {0x0083EF44, 0x0083EF3C, 0x0083EF40, 0x0083EF3C, 0x0083EF44, 0x0083EF30, 0x0083EF40, 0x0083EF30});
    ScrollColours(frame + 0x14);
    ScrollXmm(0x0083EF30, 0x0083EF3C, 0x0083EF40);
    const uint32_t result = ScrollPicture(self, 0x0C, 0x0082CA5C, frame + 0xB4, frame + 0x14, 0x42480000);

    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;
    ctx.xmm[0].f[0] = g(0x0083EF48);
    at<float>(self, 0x34) = ctx.xmm[0].f[0];
    ctx.esi = esi;  // pop esi
    ctx.ebx = ebx;  // pop ebx
    ctx.esp = entry;
    return result;
}

// a screen added to the manager's table at its count (read after it was built), and the count up by one
void AddScreen(uint32_t self, uint32_t screen) {
    at<uint32_t>(at<uint32_t>(self, 4), at<uint32_t>(self, 0x14) * 4) = screen;
    at<uint32_t>(self, 0x14) += 1;
}

// a screen allocated and built by its constructor (this in ecx, the owner in eax), or none if the allocation failed
uint32_t NewScreen(uint32_t self, uint32_t size, uint32_t (*construct)(uint32_t, uint32_t)) {
    const uint32_t screen = Call(kAlloc, {size});
    return screen != 0 ? construct(screen, self) : 0;
}

uint32_t NewScreenAt(uint32_t self, uint32_t size, uint32_t fn) {
    const uint32_t screen = Call(kAlloc, {size});
    return screen != 0 ? CallRegs(fn, {{&X86Context::ecx, screen}, {&X86Context::eax, self}}, {}) : 0;
}

// FrontEndMenu_Construct: the front end's screen manager (vtable 0x0082905c, room for 21 screens) and its screens: a
// blank menu (vtable 0x008297f0), the two main menus, an options menu (0x00829348), the gameplay, controller, screen,
// sound, bonus, profile and chapter menus, a grid menu (0x00828c50), the special and live menus, each added in turn;
// two full-screen quads (the left and right halves of 640 by 480) at depth 300, its fields cleared, its +0x18 method
// run, then each screen's +0x1c method
uint32_t FrontEndMenu_Construct(uint32_t self) {
    UIScreenMgr_Init(self, 0x15, 0);
    at<uint32_t>(self, 0) = 0x0082905C;

    uint32_t screen = Call(kAlloc, {0x44});
    if (screen != 0) {
        MenuInit(screen, self, 0);
        SetXmm0(0.0f);
        at<uint8_t>(screen, 0x2A) |= 0x40;
        at<uint32_t>(screen, 0) = 0x008297F0;
        at<uint8_t>(screen, 0x33) = 0;
        at<float>(screen, 0x38) = 0.0f;
        at<uint8_t>(screen, 0x3C) = 0;
        Zero32(screen, {0x40, 0x34});
    }
    AddScreen(self, screen);
    AddScreen(self, NewScreen(self, 0x4C, [](uint32_t s, uint32_t o) { return MainMenu_Construct(s, o, 0x00829B80); }));
    AddScreen(self, NewScreen(self, 0x4C, [](uint32_t s, uint32_t o) { return MainMenu_Construct(s, o, 0x00829410); }));

    screen = Call(kAlloc, {0x40});
    if (screen != 0) {
        MenuInit(screen, self, 3);
        at<uint8_t>(screen, 0x2A) |= 0x80;
        at<uint32_t>(screen, 0) = 0x00829348;
        at<uint8_t>(screen, 0x33) = 7;
        Zero32(screen, {0x34, 0x38, 0x3C});
    }
    AddScreen(self, screen);
    AddScreen(self, NewScreen(self, 0x8C, GameplayMenu_Construct));
    AddScreen(self, NewScreen(self, 0xD8, ControllerConfigMenu_Construct));
    AddScreen(self, NewScreen(self, 0x5C, ScreenMenu_Construct));
    AddScreen(self, NewScreenAt(self, 0x44, 0x00330F80));  // SoundMenu_Construct
    AddScreen(self, NewScreen(self, 0x108, [](uint32_t s, uint32_t o) { return BonusMenu_Construct(s, o, kBonusMaterials); }));
    AddScreen(self, NewScreen(self, 0xF4, [](uint32_t s, uint32_t o) { return BonusMenu_Construct(s, o, kBonusCharacters); }));
    AddScreen(self, NewScreen(self, 0x194, [](uint32_t s, uint32_t o) { return BonusMenu_Construct(s, o, kBonusWeapons); }));
    AddScreen(self, NewScreen(self, 0x1D4, [](uint32_t s, uint32_t o) { return BonusMenu_Construct(s, o, kBonusVehicles); }));
    AddScreen(self, NewScreen(self, 0x20C, [](uint32_t s, uint32_t o) { return BonusMenu_Construct(s, o, kBonusConcepts); }));

    screen = Call(kAlloc, {0x54});
    if (screen != 0) {
        UIGridMenu_Init(screen, 3, self, 0);
        at<uint32_t>(screen, 0) = 0x00828C50;
        at<uint8_t>(screen, 0x33) = 0;
        Zero32(screen, {0x34, 0x38});
        at<uint32_t>(screen, 0x48) = 0xFFFFFFFF;
        at<uint32_t>(screen, 0x50) = 1;
    }
    AddScreen(self, screen);
    AddScreen(self, NewScreen(self, 0x1B4, CreateProfileMenu_Construct));
    AddScreen(self, NewScreen(self, 0x9C, ProfileMenu_Construct));
    AddScreen(self, NewScreenAt(self, 0x44, 0x003308A0));
    AddScreen(self, NewScreen(self, 0x1B8, ChapterMenu_Construct));
    AddScreen(self, NewScreen(self, 0xDC, SpecialMaterialsMenu_Construct));
    AddScreen(self, NewScreen(self, 0x148, SpecialConceptMenu_Construct));
    AddScreen(self, NewScreen(self, 0x4C, [](uint32_t s, uint32_t o) { return LiveMenu_Construct(s, o, 0x0083C7E0, 5, true); }));

    const uint32_t left = self + 0x20, right = self + 0x84;
    Call(kQuadInit, {left});
    Call(kQuadInit, {right});
    Call(kQuadRect, {left, 0, 0, 0x44200000, 0x43A00000});
    Call(kQuadRect, {right, 0, 0x43A00000, 0x44200000, 0x43F00000});
    at<uint8_t>(self, 0xE8) = 0;
    at<uint8_t>(self, 0xF5) = 1;
    at<uint8_t>(self, 0xF4) = 0;
    Zero32(self, {0xF0, 0xEC, 0x1C});
    at<uint32_t>(self, 0x0C) = 0xFFFFFFFF;
    Method(self, 0x18);
    for (int32_t i = 0; i < at<int32_t>(self, 0x14); i++) Method(at<uint32_t>(at<uint32_t>(self, 4), uint32_t(i) * 4), 0x1C);
    Call(kQuadDepth, {left, 0x43960000});
    Call(kQuadDepth, {right, 0x43960000});
    return self;
}

// this in esi, the item count in edi; owner and flags on the stack (ret 8)
DECOMP_FUNC(00331DC0) {
    ctx.eax = decomp::UIGridMenu_Init(ctx.esi, int32_t(ctx.edi), decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// this in esi, the count in eax; one stack argument (ret 4)
DECOMP_FUNC(003147D0) {
    ctx.eax = decomp::UIScreenMgr_Init(ctx.esi, ctx.eax, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

MENU_CTOR(003312F0, decomp::MainMenu_Construct(self, owner, 0x00829B80))
MENU_CTOR(00331920, decomp::UIDialog_Construct(self, owner))

// the dialog manager in eax
DECOMP_FUNC(00331CB0) {
    ctx.eax = decomp::DialogMgr_Construct(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the root in esi
DECOMP_FUNC(00331E90) {
    ctx.eax = decomp::UIRoot_Construct(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the scroll bar in edi
DECOMP_FUNC(0032A0E0) {
    ctx.eax = decomp::UIScrollBar_Construct(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the manager on the stack (ret 4)
DECOMP_FUNC(00336AD0) {
    ctx.eax = decomp::FrontEndMenu_Construct(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// DialogMgr_Update (thiscall; the time on the stack, ret 4): the current dialog updated (+0x30), the manager's own
// update (+0x14), the contents' pause overlay (CL_UpdatePauseOverlay, esi the contents), then the manager drawn
// (+0x20) with 1 while the front end (0x95f8f8) exists, else 4; eax that call's
uint32_t DialogMgr_Update(uint32_t mgr, uint32_t time) {
    X86Context& c = *t_ctx;
    Frame frame({c.esi, c.edi});
    const int32_t current = at<int32_t>(mgr, 0xC);
    if (current >= 0 && at<uint32_t>(at<uint32_t>(mgr, 4), uint32_t(current) * 4) != 0)
        VCall(at<uint32_t>(at<uint32_t>(mgr, 4), uint32_t(current) * 4), 0x30, {time});
    VCall(mgr, 0x14);
    CallReg(&X86Context::esi, at<uint32_t>(mgr, 0x1C), kPauseOverlay, {time});
    const uint32_t fe = title_global<uint32_t>(0x0095F8F8);
    // eax at the call: the front end, else the manager's vtable (the method sets al only)
    return CallRegs(at<uint32_t>(at<uint32_t>(mgr, 0), 0x20), {{&X86Context::ecx, mgr}, {&X86Context::eax, fe != 0 ? fe : at<uint32_t>(mgr, 0)}},
                    {fe != 0 ? 1u : 4u});
}

// the flag in al, the dialog in edi
DECOMP_FUNC(0031F4B0) {
    ctx.eax = decomp::Dialog_LayoutButtons(ctx.edi, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the manager in eax
DECOMP_FUNC(0031F6E0) {
    ctx.eax = decomp::DialogMgr_CloseDialog(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the manager in ecx; the button and the pad on the stack (ret 8)
DECOMP_FUNC(0031F770) {
    decomp::DialogMgr_OnButtonUp(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the manager in ecx; the time on the stack (ret 4)
DECOMP_FUNC(00331C50) {
    ctx.eax = decomp::DialogMgr_Update(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// a menu's update (the time on the stack): when its timer runs (flag bit 7, +0x32 not 0xff) the time is taken off it,
// and once it is used up (0 or less) the menu's timer method (+0xc0) runs and the timer starts again (0x83ebf8, or
// 0x83edd0 with flag bit 8); then every item updated (+0x10, the time). xmm0 and eax as the game's code leaves them
uint32_t UIMenu_Update(uint32_t menu, uint32_t time, uint32_t eax) {
    X86Context& ctx = *t_ctx;
    Depth depth(8);
    eax = uint32_t(at<uint8_t>(menu, 0x2A)) >> 7;
    if ((eax & 1) && at<uint8_t>(menu, 0x32) != 0xFF) {
        const float left = at<float>(menu, 0x1C) - std::bit_cast<float>(time);
        ctx.xmm[0] = {};
        ctx.xmm[0].f[0] = left;
        ctx.xmm[1] = {};
        at<float>(menu, 0x1C) = left;
        if (left <= 0.0f) {
            MethodEdx(menu, 0xC0, eax);
            ctx.xmm[0] = {};
            ctx.xmm[0].u[0] = title_global<uint32_t>(0x0083EBF8);
            eax = uint32_t(at<uint16_t>(menu, 0x2A)) >> 8;
            at<uint32_t>(menu, 0x1C) = title_global<uint32_t>(0x0083EBF8);
            if (eax & 1) {
                ctx.xmm[0].u[0] = title_global<uint32_t>(0x0083EDD0);
                at<uint32_t>(menu, 0x1C) = title_global<uint32_t>(0x0083EDD0);
            }
        }
    }
    if (at<int16_t>(menu, 0x26) <= 0) return eax;
    Depth more(4);
    for (int32_t i = 0; i < at<int16_t>(menu, 0x26); i++) {
        MethodEdx(at<uint32_t>(at<uint32_t>(menu, 4), uint32_t(i) * 4), 0x10, eax, {time});
        eax = uint32_t(int32_t(at<int16_t>(menu, 0x26)));
    }
    return eax;
}

// the dialog drawn: its three buttons' layer (+0x58: 3 while a dialog is up at 0x95f8f8, else 4), then, when the
// dialog manager's dialog (+0x1c) is shown (its alpha +0x40 at least 0x83eafc), its items. xmm0 that alpha
uint32_t UIDialog_Draw(uint32_t dialog) {
    {
        Depth depth(8);
        for (uint32_t i = 0; i < 3; i++) {
            const uint32_t layer = title_global<uint32_t>(0x0095F8F8) ? 3 : 4;
            MethodEdx(at<uint32_t>(at<uint32_t>(dialog, 4), i * 4), 0x58, at<uint32_t>(dialog, 4), {layer});
        }
    }
    const uint32_t manager = title_global<uint32_t>(0x0095F900);
    const float alpha = at<float>(at<uint32_t>(manager, 0x1C), 0x40);
    t_ctx->xmm[0] = {};
    t_ctx->xmm[0].f[0] = alpha;
    if (!(alpha >= g(0x0083EAFC))) return manager;
    return UIMenu_Draw(dialog, manager);
}

// the menu in ecx
DECOMP_FUNC(00314C30) {
    ctx.eax = decomp::UIMenu_Draw(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the menu in ecx, the time on the stack (ret 4)
DECOMP_FUNC(00314BA0) {
    ctx.eax = decomp::UIMenu_Update(ctx.ecx, decomp::Arg(ctx, 0), ctx.eax);
    ctx.esp += 4 + 4;
}

// the draws: the menu (or dialog) in ecx
DECOMP_FUNC(0031F690) {
    ctx.eax = decomp::UIDialog_Draw(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// UIMenu_ScrollTo: the menu's first shown item (+0x20) set and its rows (+0x28) placed from it: hidden items (vtable
// +0x24, when the menu skips them, flag 0x40 of +0x2a) skipped, wrapping to item 0 past the count (+0x26) when the
// menu wraps (flag 2); each row at x +0xc and y +0x10 + row * the spacing (+0x14), less the margin (+0x18, twice it
// with flag 0x800) unless flag 0x400 (vtable +0x2c: x, y). eax the row count, or as given
uint32_t UIMenu_ScrollTo(uint32_t menu, uint32_t first, uint32_t eax) {
    int32_t item = int32_t(first);
    at<uint16_t>(menu, 0x20) = uint16_t(first);
    if (at<int16_t>(menu, 0x28) <= 0) return eax;
    int32_t row = 0;
    do {
        for (;;) {
            if (item < at<int16_t>(menu, 0x26)) {
                if (!((at<uint8_t>(menu, 0x2A) >> 6) & 1)) break;
                const uint32_t items = at<uint32_t>(menu, 4);
                const uint32_t it = at<uint32_t>(items, uint32_t(item) * 4);
                if (!(Virtual(it, 0x24, kRegEax, {}, {{kRegEdx, items}}) & 0xFF)) break;
            }
            item++;
            if (item < at<int16_t>(menu, 0x26)) continue;
            if (!((at<uint8_t>(menu, 0x2A) >> 1) & 1)) break;
            item = 0;
        }
        const uint32_t flags = uint32_t(int32_t(at<int16_t>(menu, 0x2A)));
        uint32_t y;
        if ((flags >> 10) & 1) {
            y = at<uint32_t>(menu, 0x14) * uint32_t(row);
        } else {
            uint32_t margin = at<uint32_t>(menu, 0x18);
            if ((flags >> 11) & 1) margin <<= 1;
            y = at<uint32_t>(menu, 0x14) * uint32_t(row) - margin;
        }
        y += at<uint32_t>(menu, 0x10);
        const uint32_t it = at<uint32_t>(at<uint32_t>(menu, 4), uint32_t(item) * 4);
        Virtual(it, 0x2C, kRegEdx, {Bits(float(at<int32_t>(menu, 0x0C))), Bits(float(int32_t(y)))}, {{kRegEax, y}});
        row++;
        item++;
    } while (row < at<int16_t>(menu, 0x28));
    return uint32_t(int32_t(at<int16_t>(menu, 0x28)));
}

// thiscall: the menu in ecx, the first item on the stack (ret 4)
DECOMP_FUNC(00314E70) {
    ctx.eax = decomp::UIMenu_ScrollTo(ctx.ecx, decomp::Arg(ctx, 0), ctx.eax);
    ctx.esp += 4 + 4;
}

void SetDrawStates() { DrawStates states; }

// a text's string not empty: its string fetched into the scratch script string tmp, compared with "" (0x11D7C0)
// and released
bool HasText(uint32_t text, uint32_t tmp) {
    const uint32_t s = VCall(text, 0xA0, {tmp});
    const bool has = (Call(0x0011D7C0, {s, kEmpty}) & 0xFF) == 0;
    CallReg(&X86Context::ecx, tmp, 0x0011D640, {});
    return has;
}

// UIMenuItem_UpdateColor: a menu item's element (+0x10) coloured by its state (+0x14): state 11 takes the element's
// own colour (+0xb4) through the item's alpha (+0x90; 0x8c, then 0xff for the second), the others the colour table
// 0x95FD30 (16 bytes a state: two colours, a third, and a "no fade" byte). A selected item (+0x15) of a menu
// (+4, its flags +0x2a) blinks between the two (+0x94, 0.4) unless the menu has flag 0x10 or the state no fade;
// highlighted (+0x16, with menu flag 8) it is the first colour at alpha 0x64, else the second (the first with menu
// flag 0x20). An item not selected takes the first colour (at alpha 0x64 when highlighted)
void UIMenuItem_UpdateColor(uint32_t item) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    Depth_fe_items frame(entry - 0x18);
    const uint32_t tmp_a = entry - 8, tmp_b = entry - 4;
    const uint8_t state = at<uint8_t>(item, 0x14);
    uint32_t first, second, third = 0;
    bool no_fade;
    if (state == 0x0B) {
        no_fade = true;
        uint32_t color = kernel::R32(VCall(at<uint32_t>(item, 0x10), 0xB4, {tmp_a}));
        first = kernel::R32(VCall(item, 0x90, {tmp_b, color, 0x8C}));
        color = kernel::R32(VCall(at<uint32_t>(item, 0x10), 0xB4, {tmp_b}));
        second = kernel::R32(VCall(item, 0x90, {tmp_a, color, 0xFF}));
        third = second;
    } else {
        const uint32_t row = 0x0095FD30 + uint32_t(int32_t(int8_t(state)) * 16);
        no_fade = title_global<uint8_t>(row + 0xC) == 0;
        first = title_global<uint32_t>(row);
        second = title_global<uint32_t>(row + 4);
        third = title_global<uint32_t>(row + 8);
    }
    const uint32_t element = at<uint32_t>(item, 0x10);
    if (at<uint8_t>(item, 0x15) != 0) {
        const int32_t flags = at<int16_t>(at<uint32_t>(item, 4), 0x2A);
        if (((flags >> 3) & 1) && at<uint8_t>(item, 0x16) != 0) {
            const uint32_t dim = kernel::R32(VCall(item, 0x90, {tmp_b, first, 0x64}));
            VCall(at<uint32_t>(item, 0x10), 0x90, {dim});
            return;
        }
        if (!((flags >> 4) & 1) && !no_fade) {
            VCall(element, 0x94, {second, third, 0x3ECCCCCD});
            return;
        }
        VCall(element, 0x90, {((flags >> 5) & 1) ? first : second});
        return;
    }
    if (element == 0) return;
    if (at<uint8_t>(item, 0x16) != 0) {
        const uint32_t dim = kernel::R32(VCall(item, 0x90, {tmp_b, first, 0x64}));
        VCall(at<uint32_t>(item, 0x10), 0x90, {dim});
        return;
    }
    VCall(element, 0x90, {first});
}

// DialogMgr_DrawBackground: a dialog's backdrop: over a game (0x95F8F8) its frame (+0x30) has +0x18 = -1 and only
// its own picture (+0x10, alpha 1; +0x14 hidden) is drawn; else the picture hidden and either the two wide pictures
// (+0x1c, +0x20; with +0x45) or the normal one (+0x14) shown and drawn; then the border (+0x18) and, while the top
// screen of the dialog manager has items (+0x34), the title text (+0x24)
void DialogMgr_DrawBackground(uint32_t dialog) {
    Depth_fe_items pushed(t_ctx->esp - 4);  // under its push of ecx
    SetDrawStates();
    const uint32_t frame = at<uint32_t>(dialog, 0x30);
    const uint32_t one = Bits(g(0x0083EB20));
    if (title_global<uint32_t>(kInGame) != 0) {
        at<uint32_t>(frame, 0x18) = 0xFFFFFFFF;
        if (at<uint32_t>(dialog, 0x10) != 0) VCall(at<uint32_t>(dialog, 0x10), 0x7C, {0x3F800000});
        if (at<uint32_t>(dialog, 0x14) != 0) VCall(at<uint32_t>(dialog, 0x14), 0x7C, {0});
        VCall(at<uint32_t>(dialog, 0x10), 0x44);
    } else {
        at<uint32_t>(frame, 0x18) = 0;
        const bool wide = at<uint8_t>(dialog, 0x45) != 0;
        if (at<uint32_t>(dialog, 0x10) != 0) VCall(at<uint32_t>(dialog, 0x10), 0x7C, {0});
        if (at<uint32_t>(dialog, 0x14) != 0) VCall(at<uint32_t>(dialog, 0x14), 0x7C, {wide ? 0u : one});
        if (at<uint32_t>(dialog, 0x1C) != 0) VCall(at<uint32_t>(dialog, 0x1C), 0x7C, {wide ? one : 0u});
        if (at<uint32_t>(dialog, 0x20) != 0) VCall(at<uint32_t>(dialog, 0x20), 0x7C, {wide ? one : 0u});
        if (at<uint8_t>(dialog, 0x45) != 0) {
            VCall(at<uint32_t>(dialog, 0x1C), 0x44);
            VCall(at<uint32_t>(dialog, 0x20), 0x44);
        } else {
            VCall(at<uint32_t>(dialog, 0x14), 0x44);
        }
    }
    VCall(at<uint32_t>(dialog, 0x18), 0x44);
    Call(kFlush, {});
    const uint32_t mgr = title_global<uint32_t>(kDialogMgr);
    const uint32_t top = at<uint32_t>(at<uint32_t>(mgr, 4), at<uint32_t>(mgr, 0xC) != 0 ? 4 : 0);
    if (at<int32_t>(top, 0x34) <= 0) return;
    SetDrawStates();
    VCall(at<uint32_t>(dialog, 0x24), 0x3C);
    Call(kFlush, {});
}

// DialogMgr_Draw: the selected button (+4 by +0xc, none below 0) drawn (+0x28), then the dialog (+0x1c, the inlined
// 0x314340): its backdrop; a normal dialog (+0x44 bit 2 clear) its body text (+0x2c) and its title (+0x28) when that
// has a string; a scrolling one, clipped to 180,140..460,340, its title placed at 320 and the scroll (+0x3c) plus
// 0x83EDCC, the body 0x8c below plus 20 a title line (+0xc4), and the body's window (+0x100) from the scroll
// (0x83EDC8) less the title's lines
void DialogMgr_Draw(uint32_t mgr) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    const int32_t button = at<int32_t>(mgr, 0xC);
    uint32_t ecx = mgr;  // ecx as the head leaves it: the manager, or what the button's draw leaves
    if (button >= 0) {
        Depth_fe_items head(entry - 4);  // under its push of esi
        const uint32_t object = at<uint32_t>(at<uint32_t>(mgr, 4), uint32_t(button) * 4);
        ecx = VCallEcx(object, 0x28);
    }
    // the body's pushes (ecx, ebx, esi): its scratch string slot starts as the pushed ecx
    kernel::W32(entry - 4, ecx);
    kernel::W32(entry - 8, c.ebx);
    kernel::W32(entry - 0xC, c.esi);
    const uint32_t dialog = at<uint32_t>(mgr, 0x1C);
    const uint32_t tmp = entry - 4;
    Depth_fe_items frame(entry - 0xC);
    CallReg(&X86Context::esi, dialog, 0x003141C0, {});
    if (!((at<uint8_t>(dialog, 0x44) >> 2) & 1)) {
        SetDrawStates();
        VCall(at<uint32_t>(dialog, 0x2C), 0x3C);
        if (HasText(at<uint32_t>(dialog, 0x28), tmp)) VCall(at<uint32_t>(dialog, 0x28), 0x3C);
        Call(kFlush, {});
    }
    if (!((at<uint8_t>(dialog, 0x44) >> 2) & 1)) return;
    Depth_fe_items inner(entry - 0x10);
    {
        DrawStates states;
        Call(0x00061B70, {0x43340000, 0x430C0000, 0x43E60000, 0x43AA0000});
    }
    int32_t y = 0;
    if (HasText(at<uint32_t>(dialog, 0x28), tmp)) y = Wrap((VCall(at<uint32_t>(dialog, 0x28), 0xC4) + 1) * 20);
    float title_y = at<float>(dialog, 0x3C);
    title_y = title_y + g(0x0083EDCC);
    VCall(at<uint32_t>(dialog, 0x28), 0x7C, {0x43A00000, Bits(title_y)});
    y += 0x8C;
    float body_y = float(y);
    body_y = body_y + at<float>(dialog, 0x3C);
    VCall(at<uint32_t>(dialog, 0x2C), 0x7C, {0x43A00000, Bits(body_y)});
    const float scroll = at<float>(dialog, 0x3C) * g(0x0083EDC8);
    int32_t top = Wrap(0xFFFFFFFFu - uint32_t(sse_cvtt(scroll)));
    if (HasText(at<uint32_t>(dialog, 0x28), tmp)) {
        VCall(at<uint32_t>(dialog, 0x28), 0x3C);
        top = Wrap(uint32_t(top) - VCall(at<uint32_t>(dialog, 0x28), 0xC4));
    }
    VCall(at<uint32_t>(dialog, 0x2C), 0x100, {uint32_t(top), uint32_t(top + 0xC)});
    Call(kFlush, {});
}

// the item in ecx
DECOMP_FUNC(0031FD80) {
    decomp::UIMenuItem_UpdateColor(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the dialog in esi
DECOMP_FUNC(003141C0) {
    decomp::DialogMgr_DrawBackground(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the manager in ecx
DECOMP_FUNC(0031F890) {
    decomp::DialogMgr_Draw(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// a localized string: the text's hash (0x24440, the text in eax) looked up in the string table 0x95f5d8 (0x2984f0,
// the table in eax); the entry's text, or 0x8379b4 for an entry without one, or the key itself when there is none
uint32_t Localize(uint32_t text) {
    const uint32_t hash = CallRegs(0x00024440, {{kEax, text}}, {});
    const uint32_t entry = CallRegs(0x002984F0, {{kEax, title_global<uint32_t>(0x0095F5D8)}}, {hash});
    if (entry == 0) return text;
    const uint32_t s = at<uint32_t>(entry, 8);
    return s != 0 ? s : 0x008379B4;
}

// MemDlg_FormatNotEnoughBlocks (two stack arguments, the first unused; ret 8): the save device's free blocks read
// (0xd1e10 with 0x400, then 0xd1ec0 twice), the message (0x82aabc) and the blocks unit (0x82aa9c) localized, and
// "%s %d"-style text 0x82b1c8 printed into the buffer with the message and the blocks needed (0x31ac10 of the unit)
uint32_t MemDlg_FormatNotEnoughBlocks(uint32_t buffer) {
    Depth_fe_misc d(8);  // push esi, edi
    Call(0x000D1E10, {0x400});
    Call(0x000D1EC0, {});
    Call(0x000D1EC0, {});
    const uint32_t message = Localize(0x0082AABC);
    uint32_t unit;
    {
        Depth_fe_misc ebx(4);  // push ebx
        unit = Localize(0x0082AA9C);
    }
    const uint32_t blocks = Call(0x0031AC10, {unit});
    Depth_fe_misc arg(4);  // the argument of 0x31ac10 left on the stack
    return Call(0x001EE901, {buffer, 0x0082B1C8, message, blocks});
}

// SaveSlot_Init (ebx the save list; the slot and a keep flag, ret 8): the slot's (0x3cc bytes each) name set to the
// new or the old default (0x82ab00 / 0x82aaf8 by 0x95e7f8, 0x19 bytes at +0x28c) and its device (+0x64c) to 0x920aa8;
// marked used (+0x11e7 + slot); without the flag the list's totals redone (0x30c1a0); the slot's save buffer
// (+0x11c0 + 4 slot) cleared (its size from 0xd1e10) and given the 0xf3 words from +0x28c, its byte +0x3cc the
// list's +0x11e6; the profile written (0xd2620 with the list's +4) and the slot made current (+0x11e0)
uint32_t SaveSlot_Init(uint32_t list, uint32_t slot, uint8_t keep) {
    Depth_fe_misc d(12);  // push ebp, esi, edi
    title_global<uint8_t>(0x008D50DD) = 0;
    const uint32_t base = slot * 0x3CC + list;
    const uint32_t name = base + 0x28C;
    Call(kStrncpy, {name, title_global<uint8_t>(0x0095E7F8) != 0 ? 0x0082AB00u : 0x0082AAF8u, 0x19});
    uint32_t device;
    {
        Depth_fe_misc arg(4);  // push 0xc, the strncpy's count, before the call that answers the source
        device = Call(0x000D0C80, {});
    }
    Call(kStrncpy, {base + 0x64C, device, 0x0C});
    at<uint8_t>(list, slot + 0x11E7) = 1;
    if (keep == 0) CallRegs(0x0030C1A0, {{kEcx, list}, {kEbx, list}}, {});
    const uint32_t size = Call(0x000D1E10, {0x400});
    Depth_fe_misc arg(4);  // the 0x400 left on the stack
    const uint32_t buffer = at<uint32_t>(list, slot * 4 + 0x11C0);
    for (uint32_t i = 0; i < size; i++) kernel::G<uint8_t>(buffer + i) = 0;
    for (uint32_t i = 0; i < 0xF3; i++) at<uint32_t>(buffer, i * 4) = at<uint32_t>(name, i * 4);
    at<uint8_t>(buffer, 0x3CC) = at<uint8_t>(list, 0x11E6);
    const uint32_t eax = CallRegs(0x000D2620, {{kEbx, list}}, {list + 4});
    at<uint32_t>(list, 0x11E0) = slot;
    return eax;
}

// MemDlg_CheckFreeSpace3: true (al 1) when a save already exists (0x30c300) or the device has room (0x31ac60); else
// the "not enough blocks" dialog shown with its continue button (0x82b0f4: 0x3125d0) and false
uint32_t MemDlg_CheckFreeSpace3() {
    const uint32_t entry = t_ctx->esp;
    Depth_fe_misc d(0x200);
    uint32_t eax = Call(0x0030C300, {});
    if (eax & 0xFF) return (eax & ~0xFFu) | 1;
    eax = Call(0x0031AC60, {});
    if (eax & 0xFF) return (eax & ~0xFFu) | 1;
    return NotEnoughBlocksDialog(entry, 0, {0x0082B0F4, 0x003125D0});
}

// MemDlg_CheckFreeSpace2: with room (as above) the save menu's warning (0x312870) shown unless 0x8dd1d0, and true;
// else the dialog with its continue (0x31b2e0) and back (0x82b0d8: 0x335410) buttons, and false
uint32_t MemDlg_CheckFreeSpace2() {
    const uint32_t entry = t_ctx->esp;
    Depth_fe_misc d(0x200);
    uint32_t eax = Call(0x0030C300, {});
    if ((eax & 0xFF) == 0) {
        eax = Call(0x0031AC60, {});
        if ((eax & 0xFF) == 0) return NotEnoughBlocksDialog(entry, 0, {0x0082B0F4, 0x0031B2E0, 0x0082B0D8, 0x00335410});
    }
    eax = (eax & ~0xFFu) | title_global<uint8_t>(0x008DD1D0);
    if ((eax & 0xFF) == 0) eax = CallRegs(0x00312870, {{kEax, eax}}, {});  // it sets only al
    return (eax & ~0xFFu) | 1;
}

// MemDlg_CheckFreeSpace (ecx the screen, al whether to check): true unless asked to check and there is no room; then
// the dialog with its continue (0x334410) and back (0x30d040) buttons, the blocks kept in the screen's +0x38 and its
// +0x41 set, and false
uint32_t MemDlg_CheckFreeSpace(uint32_t screen, uint32_t eax) {
    const uint32_t entry = t_ctx->esp;
    if ((eax & 0xFF) == 0) return eax | 1;
    Depth_fe_misc d(0x204);  // sub esp 0x200, push edi
    eax = CallRegs(0x0030C300, {{&X86Context::edi, screen}}, {});
    if (eax & 0xFF) return (eax & ~0xFFu) | 1;
    eax = CallRegs(0x0031AC60, {{&X86Context::edi, screen}}, {});
    if (eax & 0xFF) return (eax & ~0xFFu) | 1;
    return NotEnoughBlocksDialog(entry, screen, {0x0082B0F4, 0x00334410, 0x0082B0D8, 0x0030D040});
}

// a button added to the open dialog (the screen manager's top screen): its text (+0x30) set, its handler kept at
// +0x38 + 4 n, the button enabled (+0x20 with 0) and the count (+0x34) moved on; answers the dialog
uint32_t DialogAddButton(uint32_t text, uint32_t handler) {
    const uint32_t mgr = title_global<uint32_t>(0x0095F900);
    const uint32_t dialog = at<uint32_t>(at<uint32_t>(mgr, 4), (at<uint32_t>(mgr, 0x0C) != 0 ? 1u : 0u) * 4);
    uint32_t n = at<uint32_t>(dialog, 0x34);
    uint32_t button = at<uint32_t>(at<uint32_t>(dialog, 4), n * 4);
    uint32_t vtable = at<uint32_t>(button, 0);
    CallRegs(at<uint32_t>(vtable, 0x30), {{kEcx, button}, {kEdx, vtable}, {kEax, n}, {kEsi, dialog}}, {text});
    n = at<uint32_t>(dialog, 0x34);
    at<uint32_t>(dialog, n * 4 + 0x38) = handler;
    n = at<uint32_t>(dialog, 0x34);
    button = at<uint32_t>(at<uint32_t>(dialog, 4), n * 4);
    vtable = at<uint32_t>(button, 0);
    CallRegs(at<uint32_t>(vtable, 0x20), {{kEcx, button}, {kEax, vtable}, {kEdx, at<uint32_t>(dialog, 4)}, {kEsi, dialog}}, {0});
    at<uint32_t>(dialog, 0x34) += 1;
    return dialog;
}

// MemDlg_CheckSaveDevice (eax the device status; the "device found" flag, ret 4): true (al 1) unless the status is
// -2 or no device was found; then the "no storage" dialog (0x82ad74) shown with its continue (0x334410) and retry
// (0x82af70: 0x338470) buttons, the first selected, and false
uint32_t MemDlg_CheckSaveDevice(uint32_t status, uint8_t found) {
    if (status != 0xFFFFFFFEu) {
        if (found != 0) return (status & ~0xFFu) | 1;
    }
    Depth_fe_misc d(8);  // push esi, edi
    uint32_t mgr = title_global<uint32_t>(0x0095F900);
    CallRegs(0x003319E0, {{kEax, 0x0082AD74}}, {mgr, 0, 0, 0x0082DFEB, 1});
    DialogAddButton(0x0082B0F4, 0x00334410);
    const uint32_t dialog = DialogAddButton(0x0082AF70, 0x00338470);
    mgr = title_global<uint32_t>(0x0095F900);
    const uint32_t index = at<uint32_t>(mgr, 0x0C) != 0 ? 1u : 0u;
    const uint32_t list = at<uint32_t>(mgr, 4);
    const uint32_t eax = CallRegs(0x0031F4B0, {{kEax, (mgr & ~0xFFu) | 1}, {kEcx, index}, {kEdx, list}, {kEsi, dialog},
                                               {&X86Context::edi, at<uint32_t>(list, index * 4)}}, {});
    return eax & ~0xFFu;
}

// two stack arguments, the buffer second (ret 8)
DECOMP_FUNC(0032D130) {
    ctx.eax = decomp::MemDlg_FormatNotEnoughBlocks(decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the list in ebx; the slot and the keep flag (ret 8)
DECOMP_FUNC(0030C4D0) {
    ctx.eax = decomp::SaveSlot_Init(ctx.ebx, decomp::Arg(ctx, 0), uint8_t(decomp::Arg(ctx, 1)));
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(00333E20) {
    ctx.eax = decomp::MemDlg_CheckFreeSpace3();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00335460) {
    ctx.eax = decomp::MemDlg_CheckFreeSpace2();
    decomp::ReturnCdecl(ctx);
}

// the screen in ecx, the check flag in al
DECOMP_FUNC(003344E0) {
    ctx.eax = decomp::MemDlg_CheckFreeSpace(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the device status in eax; the found flag (ret 4)
DECOMP_FUNC(003345D0) {
    ctx.eax = decomp::MemDlg_CheckSaveDevice(ctx.eax, uint8_t(decomp::Arg(ctx, 0)));
    ctx.esp += 4 + 4;
}

// the save list (ret 4)
DECOMP_FUNC(0032D200) {
    ctx.eax = decomp::SaveSlot_InitAll(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// UIOptionItem_Next: the option's index (+0x18) moved on, wrapping at the count (+0x1c), the select sound played,
// the text (+0x10, its +0x78) set to the value's name (+6 into the entry of the table +0x20) or none; ax -1
uint32_t UIOptionItem_Next(uint32_t item) {
    Depth_fe_options d(4);  // push ebx
    at<int16_t>(item, 0x18) = int16_t(at<uint16_t>(item, 0x18) + 1);
    if (!(at<int16_t>(item, 0x18) < at<int16_t>(item, 0x1C))) at<int16_t>(item, 0x18) = 0;
    CallRegs(0x0032E310, {{kEbx, item}}, {});
    uint32_t entry = at<uint32_t>(at<uint32_t>(item, 0x20), uint32_t(int32_t(at<int16_t>(item, 0x18))) * 4);
    const uint32_t text = at<uint32_t>(item, 0x10);
    const uint32_t vtable = at<uint32_t>(text, 0);
    if (entry != 0) entry += 6;
    const uint32_t eax = CallRegs(at<uint32_t>(vtable, 0x78), {{kEcx, text}, {kEdx, vtable}, {kEbx, item}, {kEax, entry}}, {entry});
    return eax | 0xFFFF;
}

// the item in ecx
DECOMP_FUNC(0032E540) {
    ctx.eax = decomp::UIOptionItem_Next(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the selection put back: the fallback (+0x24) when there is none; a selection whose item takes it is selected again
// (+0x88 with the index, 0), else the menu's +0x34; +0x32 reset; then by the flags (+0x2a) bit 0 the menu's +0x8c with
// the index, or bit 6 a jmp to its +0x1c. eax the last call's, or the caller's with the selection in ax
uint32_t UIMenu_RestoreSelection(uint32_t menu, uint32_t eax) {
    uint8_t flags;
    {
        Pushed esi(t_ctx->esi);
        if (at<uint16_t>(menu, 0x22) == 0xFFFF) {
            eax = (eax & 0xFFFF0000u) | at<uint16_t>(menu, 0x24);
            at<uint16_t>(menu, 0x22) = uint16_t(eax);
        }
        eax = (eax & 0xFFFF0000u) | at<uint16_t>(menu, 0x22);
        bool refused = true;
        if (uint16_t(eax) != 0xFFFF) {
            const uint32_t items = at<uint32_t>(menu, 4);
            const uint32_t item = at<uint32_t>(items, uint32_t(int32_t(int16_t(eax))) * 4);
            const uint32_t ivt = Vtable(item);
            eax = CallRegs(at<uint32_t>(ivt, 0x24), {{kEcx, item}, {kEax, ivt}, {kEdx, items}, {kEsi, menu}}, {});
            refused = (eax & 0xFF) != 0;
        }
        if (!refused) {
            const uint32_t selected = uint32_t(int32_t(at<int16_t>(menu, 0x22)));
            const uint32_t vt = Vtable(menu);
            eax = CallRegs(at<uint32_t>(vt, 0x88), {{kEcx, menu}, {kEax, selected}, {kEdx, vt}, {kEsi, menu}},
                           {selected, 0});
        } else {
            const uint32_t vt = Vtable(menu);
            eax = CallRegs(at<uint32_t>(vt, 0x34), {{kEcx, menu}, {kEax, eax}, {kEdx, vt}, {kEsi, menu}}, {});
        }
        flags = at<uint8_t>(menu, 0x2A);
        at<uint8_t>(menu, 0x32) = 0xFF;
        if (flags & 1) {
            const uint32_t selected = uint32_t(int32_t(at<int16_t>(menu, 0x22)));
            const uint32_t vt = Vtable(menu);
            return CallRegs(at<uint32_t>(vt, 0x8C), {{kEcx, menu}, {kEax, vt}, {kEsi, menu}}, {selected});
        }
        if (!((flags >> 6) & 1)) return eax;
    }
    const uint32_t vt = Vtable(menu);
    return TailJump(at<uint32_t>(vt, 0x1C), {{kEcx, menu}, {kEax, vt}, {kEdx, uint32_t(flags >> 6)}});
}

DECOMP_FUNC(00314B20) {
    ctx.eax = decomp::UIMenu_RestoreSelection(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the loading screens' missions shown: the first in eax, the color flag in bl, the menu in edi
DECOMP_FUNC(00313120) {
    ctx.eax = decomp::LoadMenu_ShowMissions(ctx.edi, int32_t(ctx.eax), uint8_t(ctx.ebx), 0x0098B810,
                                            decomp::kSicilyPictures);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00313360) {
    ctx.eax = decomp::LoadMenu_ShowMissions(ctx.edi, int32_t(ctx.eax), uint8_t(ctx.ebx), 0x0098B820,
                                            decomp::kAfricaPictures);
    decomp::ReturnCdecl(ctx);
}

uint32_t UIMenu_DeletingDtor(uint32_t menu, uint32_t flags) {
    UIMenu_Dtor(menu);
    if (flags & 1) Call(kFree, {menu});
    return menu;
}

// a dialog: its two strings (+0x50, +0x4c) released, then a menu's destruction
uint32_t UIDialog_DeletingDtor(uint32_t dialog, uint32_t flags) {
    at<uint32_t>(dialog, 0) = 0x00829D48;
    CallReg(&X86Context::ecx, dialog + 0x50, kStringRelease, {});
    CallReg(&X86Context::ecx, dialog + 0x4C, kStringRelease, {});
    UIMenu_Dtor(dialog);
    if (flags & 1) Call(kFree, {dialog});
    return dialog;
}

// a menu item: its sub-element (+0x10) deleted when it owns it (+0x17)
uint32_t UIMenuItem_DeletingDtor(uint32_t item, uint32_t flags) {
    at<uint32_t>(item, 0) = kMenuItemVtable;
    if (at<uint8_t>(item, 0x17) && at<uint32_t>(item, 0x10)) Delete(at<uint32_t>(item, 0x10));
    if (flags & 1) Call(kFree, {item});
    return item;
}

// an option item (stdcall): its choice strings released (an array at +0x20, its count in the word before it, from the
// last) and the array freed, its sound (+0x24) stopped while it plays, then a menu item's destruction. eax: the
// sub-element's delete, else the sound's result with its low byte the owns flag (+0x17). The delete is the game's tail
// jump, which first writes its flags 1 over the item's own argument slot (arg_slot, when the caller passed one there)
uint32_t UIOptionItem_Dtor(uint32_t item, uint32_t arg_slot) {
    at<uint32_t>(item, 0) = kOptionVtable;
    if (const uint32_t strings = at<uint32_t>(item, 0x20)) {
        const int32_t count = at<int32_t>(strings, uint32_t(-4));
        for (int32_t i = count - 1; i >= 0; i--) CallReg(&X86Context::ecx, strings + uint32_t(i) * 4, kStringRelease, {});
        Call(kFree, {strings - 4});
    }
    const uint32_t handle = at<uint32_t>(item, 0x24);
    uint32_t eax = handle & 0xFFF;
    if (const uint32_t channel = LiveChannel(handle)) eax = CallReg(&X86Context::edi, channel, kStopChannel, {});
    const uint8_t owns = at<uint8_t>(item, 0x17);
    eax = (eax & ~0xFFu) | owns;
    at<uint32_t>(item, 0) = kMenuItemVtable;
    if (owns && at<uint32_t>(item, 0x10)) {
        if (arg_slot) kernel::W32(arg_slot, 1);
        eax = Delete(at<uint32_t>(item, 0x10));
    }
    return eax;
}

uint32_t UIOptionItem_DeletingDtor(uint32_t item, uint32_t flags) {
    UIOptionItem_Dtor(item, 0);
    if (flags & 1) Call(kFree, {item});
    return item;
}

uint32_t UIScreenMgr_DeletingDtor(uint32_t mgr, uint32_t flags) {
    UIScreenMgr_Dtor(mgr);
    if (flags & 1) Call(kFree, {mgr});
    return mgr;
}

// the in-game screens: a screen manager with its own vtable
uint32_t InGameScreens_DeletingDtor(uint32_t mgr, uint32_t flags) {
    at<uint32_t>(mgr, 0) = 0x008286CC;
    UIScreenMgr_Dtor(mgr);
    if (flags & 1) Call(kFree, {mgr});
    return mgr;
}

// the root menu: its panel (+0x34) and its child (+0x38) deleted, then a menu's destruction; the menu in eax
uint32_t UIRootMenu_Dtor(uint32_t menu) {
    at<uint32_t>(menu, 0) = 0x00829280;
    if (const uint32_t panel = at<uint32_t>(menu, 0x34)) Panel_Delete(panel);
    if (const uint32_t child = at<uint32_t>(menu, 0x38)) Delete(child);
    return UIMenu_Dtor(menu);
}

uint32_t UIRootMenu_DeletingDtor(uint32_t menu, uint32_t flags) {
    UIRootMenu_Dtor(menu);
    if (flags & 1) Call(kFree, {menu});
    return menu;
}

// the title menu: its panel (+0x34) deleted, then a menu's destruction; the menu in eax
uint32_t TitleMenu_Dtor(uint32_t menu) {
    at<uint32_t>(menu, 0) = 0x008297F0;
    if (const uint32_t panel = at<uint32_t>(menu, 0x34)) Panel_Delete(panel);
    return UIMenu_Dtor(menu);
}

uint32_t TitleMenu_DeletingDtor(uint32_t menu, uint32_t flags) {
    TitleMenu_Dtor(menu);
    if (flags & 1) Call(kFree, {menu});
    return menu;
}

// the main menu: its panel (+0x38) and its child (+0x34) deleted, then a menu's destruction; the menu in eax
uint32_t MainMenu_Dtor(uint32_t menu) {
    at<uint32_t>(menu, 0) = 0x00829B80;
    if (const uint32_t panel = at<uint32_t>(menu, 0x38)) Panel_Delete(panel);
    if (const uint32_t child = at<uint32_t>(menu, 0x34)) Delete(child);
    return UIMenu_Dtor(menu);
}

uint32_t MainMenu_DeletingDtor(uint32_t menu, uint32_t flags) {
    MainMenu_Dtor(menu);
    if (flags & 1) Call(kFree, {menu});
    return menu;
}

uint32_t UIRoot_DeletingDtor(uint32_t root, uint32_t flags, uint32_t eax) {
    UIRoot_Dtor(root, eax);
    if (flags & 1) Call(kFree, {root});
    return root;
}

uint32_t DialogMgr_DeletingDtor(uint32_t mgr, uint32_t flags, uint32_t eax) {
    DialogMgr_Dtor(mgr, eax);
    if (flags & 1) Call(kFree, {mgr});
    return mgr;
}

// the dialog manager's current dialog (+4, the second while +0xc is set): its default button (+0x22) set and its
// layout marked dirty (+0x5a); the manager in eax; returns the dialog
uint32_t UI_DialogSetDefaultButton(uint32_t mgr, uint16_t button) {
    const uint32_t dialog = at<uint32_t>(at<uint32_t>(mgr, 4), at<uint32_t>(mgr, 0xC) != 0 ? 4 : 0);
    at<uint16_t>(dialog, 0x22) = button;
    at<uint8_t>(dialog, 0x5A) = 1;
    return dialog;
}

// the current dialog's buttons laid out (Dialog_LayoutButtons: the flag in al, the dialog in edi); the manager in eax
uint32_t UI_DialogLayoutButtons(uint32_t mgr, uint8_t flag) {
    const uint32_t dialog = at<uint32_t>(at<uint32_t>(mgr, 4), at<uint32_t>(mgr, 0xC) != 0 ? 4 : 0);
    return CallRegs(kLayoutButtons, {{&X86Context::eax, (mgr & ~0xFFu) | flag}, {&X86Context::edi, dialog}}, {});
}

// the first item that does not refuse selection (vtable +0x24 returning 0 stops the walk) selected through the
// menu's +0x88 (index, 0); eax the last call's, the count, or the caller's
uint32_t UIMenu_SelectFirst(uint32_t menu, uint32_t eax) {
    int32_t i = 0;
    for (; i < at<int16_t>(menu, 0x26); i++) {
        eax = VCallEax(MenuItem(menu, i), 0x24, at<uint32_t>(menu, 4));
        if (!(eax & 0xFF)) break;
        eax = uint32_t(int32_t(at<int16_t>(menu, 0x26)));
    }
    if (i < at<int16_t>(menu, 0x26)) eax = VCallEax(menu, 0x88, eax, {uint32_t(i), 0});
    return eax;
}

// the manager's layout (vtable +0x18), then each screen's (+0x1c); eax the count
uint32_t UIScreenMgr_LayoutAll(uint32_t mgr) {
    VCallEax(mgr, 0x18, at<uint32_t>(mgr, 0));
    for (int32_t i = 0; i < at<int32_t>(mgr, 0x14); i++)
        VCallEax(at<uint32_t>(at<uint32_t>(mgr, 4), uint32_t(i) * 4), 0x1C, uint32_t(at<int32_t>(mgr, 0x14)));
    return uint32_t(at<int32_t>(mgr, 0x14));
}

// the stick's UI directions (bits 4 to 32) read into the manager's held bits (+0x18, a short); eax the last read's,
// or the last bit's mask
uint32_t UIScreenMgr_ReadStickDirections(uint32_t mgr) {
    uint32_t eax = 0;
    for (uint32_t bit = 4; bit <= 0x20; bit <<= 1) {
        eax = Call(kStickHeld, {bit});
        if (eax & 0xFF) {
            at<uint16_t>(mgr, 0x18) |= uint16_t(bit);
        } else {
            eax = ~bit;
            at<uint16_t>(mgr, 0x18) &= uint16_t(eax);
        }
    }
    return eax;
}

// the same on the UI's own font table (ui_fonts 0x95f8d4, ui_fontLoaded 0x95f90c)
uint32_t UI_SetFontByName(uint32_t name, uint32_t font) {
    const uint32_t index = FontIndex(name);
    if (index == 8) return index;
    title_global<uint32_t>(0x0095F8D4 + index * 4) = font;
    title_global<uint8_t>(0x0095F90C + index) = font != 0;
    return index;
}

// a grid menu's move: the neighbour (a short at off of the selected item: +8 up, +0xa down, +0xc left, +0xe right),
// then, unless flag 3 of +0x2a is set, past every item whose vtable +0x24 says so (hidden) along the same direction
// until back at the selection (+0x22, then nothing done); a neighbour found is selected with sound (vtable +0x88,
// (index, 1)). eax the select's, else the selection or the flag byte shifted as the game's code leaves them
uint32_t UIGridMenu_Move(uint32_t menu, uint32_t off) {
    int32_t index = at<int16_t>(MenuItem(menu, at<int16_t>(menu, 0x22)), off);
    uint32_t eax = uint32_t(at<uint8_t>(menu, 0x2A)) >> 3;
    if (!(eax & 1)) {
        while (index >= 0) {
            if (!(VCallEax(MenuItem(menu, index), 0x24, eax) & 0xFF)) break;
            eax = uint32_t(int32_t(at<int16_t>(menu, 0x22)));
            if (index == int32_t(eax)) break;
            index = at<int16_t>(MenuItem(menu, index), off);
        }
        eax = uint32_t(int32_t(at<int16_t>(menu, 0x22)));
        if (index == int32_t(eax)) return eax;
    }
    if (index >= 0) eax = VCallEax(menu, 0x88, eax, {uint32_t(index), 1});
    return eax;
}

// the UI button of a pad bit (eax): 1 -> 15, 4 -> 3, 8 -> 1, 0x10 -> 0, 0x20 -> 2, 0x40 -> 5, 0x80 -> 6, 0x100 -> 4,
// 0x200 -> 7, 0x400 -> 9, 0x800 -> 8, 0x1000 -> 11, 0x2000 -> 10, anything else 14
uint32_t UIScreenMgr_PadBitToButton(int32_t bit) {
    switch (bit) {
        case 1: return 15;
        case 4: return 3;
        case 8: return 1;
        case 0x10: return 0;
        case 0x20: return 2;
        case 0x40: return 5;
        case 0x80: return 6;
        case 0x100: return 4;
        case 0x200: return 7;
        case 0x400: return 9;
        case 0x800: return 8;
        case 0x1000: return 11;
        case 0x2000: return 10;
        default: return 14;
    }
}

// a menu's selection set (ecx the menu, the index on the stack; the second argument is not read): unless the menu is
// locked (+0x30), every item (+4, count +0x26 a short) told whether it is the selected one (vtable +0x1c,
// (selected, 1)) and recoloured (+0x94), then the index stored (+0x22). eax the last recolour's, else the caller's
// with its low byte the lock
uint32_t UIMenu_SetSelection(uint32_t menu, int32_t index, uint32_t eax) {
    const uint8_t locked = at<uint8_t>(menu, 0x30);
    eax = (eax & ~0xFFu) | locked;
    if (locked) return eax;
    for (int16_t i = 0; i < at<int16_t>(menu, 0x26); i++) {
        VCallEax(MenuItem(menu, i), 0x1C, at<uint32_t>(menu, 4), {int32_t(i) == index ? 1u : 0u, 1});
        eax = VCallEax(MenuItem(menu, i), 0x94, at<uint32_t>(menu, 4));
    }
    at<int16_t>(menu, 0x22) = int16_t(index);
    return eax;
}

// a menu item made (the item in esi): UIMenuItem's vtable, its text (+0x10, edi) and menu (+4, ecx), the menu's flag
// from its vtable +0xa4 at +0x14, +0x15 and its hidden flag (+0x16) cleared, its four neighbours (+8 .. +0xe)
// -1; its text told (vtable +0x40, 1) when there is one, then its colour updated (+0x94), and whether it owns its
// text (+0x17) set. Returns the item
uint32_t UIMenuItem_Ctor(uint32_t item, uint32_t text, uint32_t menu, uint8_t owns) {
    at<uint32_t>(item, 0) = kMenuItemVtable;
    at<uint32_t>(item, 0x10) = text;
    at<uint32_t>(item, 4) = menu;
    const uint32_t flag = VCallEax(menu, 0xA4, at<uint32_t>(menu, 0));
    at<uint8_t>(item, 0x14) = uint8_t(flag);
    at<uint8_t>(item, 0x15) = 0;
    at<uint8_t>(item, 0x16) = 0;
    for (uint32_t d = 0; d < 4; d++) at<int16_t>(item, 8 + d * 2) = -1;
    if (text) VCallEax(text, 0x40, 0xFFFFFFFFu, {1});
    VCallEax(item, 0x94, at<uint32_t>(item, 0));
    at<uint8_t>(item, 0x17) = owns;
    return item;
}

// a font of the UI's font names (0x95f7e8, 32 bytes a name; the index in edi) loaded into a font table (+4, 4 bytes
// a font): the name hashed into a fixed string in the game's frame (0x20 below the return address), its texture
// looked up (nglFindTexture), then hashed again and the font found with a reference (nglFindFontAddRef); the calls
// at the game's depth. eax the font
uint32_t UIFontTable_AcquireFont(uint32_t index, uint32_t table) {
    X86Context& ctx = *t_ctx;
    const uint32_t name = 0x0095F7E8 + index * 32;
    const uint32_t entry = ctx.esp, fixed = entry - 0x20;
    ctx.esp = entry - 0x24;
    CallReg(&X86Context::ecx, fixed, kFixedString, {name});
    Call(kFindTexture, {fixed});
    CallReg(&X86Context::ecx, fixed, kFixedString, {name});
    const uint32_t font = Call(kFindFontAddRef, {fixed});
    ctx.esp = entry;
    at<uint32_t>(table, index * 4 + 4) = font;
    return font;
}

DECOMP_FUNC(0032EAB0) {
    ctx.eax = decomp::UIMenu_Dtor(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the deleting destructors: the object in ecx, the flags on the stack (ret 4); they return the object
DECOMP_FUNC(00013690) {
    ctx.eax = decomp::UIMenu_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000122E0) {
    ctx.eax = decomp::UIDialog_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00011E70) {
    ctx.eax = decomp::UIMenuItem_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// stdcall: the item on the stack (ret 4)
DECOMP_FUNC(0032E5E0) {
    ctx.eax = decomp::UIOptionItem_Dtor(decomp::Arg(ctx, 0), ctx.esp + 4);
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000136C0) {
    ctx.eax = decomp::UIOptionItem_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00314790) {
    ctx.eax = decomp::UIScreenMgr_Dtor(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00011F90) {
    ctx.eax = decomp::UIScreenMgr_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000122B0) {
    ctx.eax = decomp::InGameScreens_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the menu in eax
DECOMP_FUNC(00012140) {
    ctx.eax = decomp::UIRootMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000121B0) {
    ctx.eax = decomp::UIRootMenu_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the menu in eax
DECOMP_FUNC(00012220) {
    ctx.eax = decomp::TitleMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00012290) {
    ctx.eax = decomp::TitleMenu_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the menu in eax
DECOMP_FUNC(00012520) {
    ctx.eax = decomp::MainMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00012590) {
    ctx.eax = decomp::MainMenu_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(0030F470) {
    ctx.eax = decomp::UIRoot_Dtor(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00013670) {
    ctx.eax = decomp::UIRoot_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), ctx.eax);
    ctx.esp += 4 + 4;
}

// the manager's data in edi
DECOMP_FUNC(0032A5C0) {
    ctx.eax = decomp::DialogMgr_DestroyContents(ctx.edi, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0032DF40) {
    ctx.eax = decomp::DialogMgr_Dtor(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000137A0) {
    ctx.eax = decomp::DialogMgr_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), ctx.eax);
    ctx.esp += 4 + 4;
}

// the manager in eax, the button on the stack (ret 4)
DECOMP_FUNC(00012370) {
    ctx.eax = decomp::UI_DialogSetDefaultButton(ctx.eax, uint16_t(decomp::Arg(ctx, 0)));
    ctx.esp += 4 + 4;
}

// the manager in eax, the flag on the stack (ret 4)
DECOMP_FUNC(00012390) {
    ctx.eax = decomp::UI_DialogLayoutButtons(ctx.eax, uint8_t(decomp::Arg(ctx, 0)));
    ctx.esp += 4 + 4;
}

// the menu in ecx, one unused stack argument (ret 4)
DECOMP_FUNC(0030EF20) {
    ctx.eax = decomp::UIMenu_OnAccept(ctx.ecx, ctx.eax);
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(0030EF50) {
    ctx.eax = decomp::UIMenu_SelectFirst(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the menu in ecx, two stack arguments (ret 8)
DECOMP_FUNC(0030EF90) {
    ctx.eax = decomp::UIMenu_SetItemsLayer(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.eax);
    ctx.esp += 4 + 8;
}

// the menu in ecx, the scale on the stack (ret 4)
DECOMP_FUNC(0030EFD0) {
    ctx.eax = decomp::UIMenu_SetItemsScale(ctx.ecx, decomp::Arg(ctx, 0), ctx.eax);
    ctx.esp += 4 + 4;
}

// the manager in ecx, the argument on the stack (ret 4)
DECOMP_FUNC(0030EEA0) {
    ctx.eax = decomp::UIScreenMgr_Update(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00313CE0) {
    ctx.eax = decomp::UIScreenMgr_Update(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(0030EED0) {
    ctx.eax = decomp::UIScreenMgr_LayoutAll(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00314750) {
    ctx.eax = decomp::UIScreenMgr_ReadStickDirections(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the table in edi, the name in eax, the font in esi
DECOMP_FUNC(0030F380) {
    ctx.eax = decomp::UIFontTable_SetByName(ctx.edi, ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the name in eax, the font in esi
DECOMP_FUNC(00315360) {
    ctx.eax = decomp::UI_SetFontByName(ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the grid moves: the menu in ecx
DECOMP_FUNC(003148B0) {
    ctx.eax = decomp::UIGridMenu_Move(ctx.ecx, 0xE);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00314920) {
    ctx.eax = decomp::UIGridMenu_Move(ctx.ecx, 0xC);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00314990) {
    ctx.eax = decomp::UIGridMenu_Move(ctx.ecx, 0xA);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00314A00) {
    ctx.eax = decomp::UIGridMenu_Move(ctx.ecx, 0x8);
    decomp::ReturnCdecl(ctx);
}

// the bit in eax
DECOMP_FUNC(0030EB40) {
    ctx.eax = decomp::UIScreenMgr_PadBitToButton(int32_t(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

// the menu in ecx, the index and a flag on the stack (ret 8)
DECOMP_FUNC(0030F020) {
    ctx.eax = decomp::UIMenu_SetSelection(ctx.ecx, int32_t(decomp::Arg(ctx, 0)), ctx.eax);
    ctx.esp += 4 + 8;
}

// the item in esi, its text in edi, its menu in ecx, whether it owns the text on the stack (ret 4)
DECOMP_FUNC(00011BA0) {
    ctx.eax = decomp::UIMenuItem_Ctor(ctx.esi, ctx.edi, ctx.ecx, uint8_t(decomp::Arg(ctx, 0)));
    ctx.ecx = (ctx.ecx & ~0xFFu) | (decomp::Arg(ctx, 0) & 0xFF);
    ctx.esp += 4 + 4;
}

// the manager in eax, the text and the callback on the stack (ret 8)
DECOMP_FUNC(00012320) {
    ctx.eax = decomp::UI_DialogAddButton(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the index in edi, the table on the stack (ret 4)
DECOMP_FUNC(00320120) {
    ctx.eax = decomp::UIFontTable_AcquireFont(ctx.edi, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// UIMenu_PlaySelectSound (thiscall: the menu): the selection sound (0x82cc00) played once, its handle kept at +0x2c
// (0 when there is no such sound)
uint32_t UIMenu_PlaySelectSound(uint32_t menu) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t a = AlignedFrame(entry, 0x24);
    const uint32_t out = a;
    const uint32_t system = title_global<uint32_t>(0x0095F4C4);
    ctx.esp = a - 0x0C;  // push ebx, esi, edi
    SoundVectors(out);
    const uint32_t id = CallRegs(kSoundByName, {{kEbx, system}, {kEsi, menu}}, {0x0082CC00});
    uint32_t eax = 0;
    if (id != 0xFFFFFFFFu) {
        Play(id, out, 1, {{kEbx, system}, {kEsi, menu}, {kEdi, 0}});
        eax = kernel::R32(out);
    }
    at<uint32_t>(menu, 0x2C) = eax;
    ctx.esp = entry;
    return eax;
}

// UIMenu_PlaySelectSoundIfIdle (thiscall: the menu): the same unless the sound of the handle +0x2c is still going
uint32_t UIMenu_PlaySelectSoundIfIdle(uint32_t menu) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t a = AlignedFrame(entry, 0x24);
    const uint32_t out = a;
    ctx.esp = a - 0x0C;  // push ebx, esi, edi
    uint32_t eax = 0;
    if (StillPlaying(at<uint32_t>(menu, 0x2C), eax)) {
        ctx.esp = entry;
        return eax;
    }
    const uint32_t system = title_global<uint32_t>(0x0095F4C4);
    SoundVectors(out);
    const uint32_t id = CallRegs(kSoundByName, {{kEbx, menu}, {kEdi, system}}, {0x0082CC00});
    eax = 0;
    if (id != 0xFFFFFFFFu) {
        Play(id, out, 1, {{kEbx, menu}, {kEsi, 0}, {kEdi, system}});
        eax = kernel::R32(out);
    }
    at<uint32_t>(menu, 0x2C) = eax;
    ctx.esp = entry;
    return eax;
}

// UIOptionItem_PlaySelectSound (ebx the option item): with its sound flag (+0x28) the selection sound played unless
// the sound of the handle +0x24 is still going; the handle kept at +0x24. eax as the game leaves it
uint32_t UIOptionItem_PlaySelectSound(uint32_t item, uint32_t eax) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t a = AlignedFrame(entry, 0x28);
    const uint32_t out = a + 4;
    ctx.esp = a - 8;  // push esi, edi
    eax = (eax & ~0xFFu) | at<uint8_t>(item, 0x28);
    if ((eax & 0xFF) == 0 || StillPlaying(at<uint32_t>(item, 0x24), eax)) {
        ctx.esp = entry;
        return eax;
    }
    const uint32_t system = title_global<uint32_t>(0x0095F4C4);
    SoundVectors(out);
    const uint32_t id = CallRegs(kSoundByName, {{kEbx, item}, {kEdi, system}}, {0x0082CC00});
    eax = 0;
    if (id != 0xFFFFFFFFu) {
        Play(id, out, 1, {{kEbx, item}, {kEsi, 0}, {kEdi, system}});
        eax = kernel::R32(out);
    }
    at<uint32_t>(item, 0x24) = eax;
    ctx.esp = entry;
    return eax;
}

// UIScreenMgr_SetActiveScreen (thiscall: the screen manager; the screen's index, ret 4): the open screen (+0xc, -1 for
// none) told it is left (its +0x44 method with the new screen, none for a negative index); with a screen the new one
// told it is entered (its +0x3c method with the old index) and the screen change sound (0x82cbf0) played; the
// manager's +0x18 method then, and the index kept at +0xc
uint32_t UIScreenMgr_SetActiveScreen(uint32_t mgr, uint32_t index) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t a = AlignedFrame(entry, 0x24);
    const uint32_t out = a;
    ctx.esp = a - 0x0C;  // push ebx, esi, edi
    uint32_t eax = at<uint32_t>(mgr, 0x0C);
    if (eax != 0xFFFFFFFFu) {
        const uint32_t next = int32_t(index) >= 0 ? at<uint32_t>(at<uint32_t>(mgr, 4), index * 4) : 0;
        const uint32_t screen = at<uint32_t>(at<uint32_t>(mgr, 4), eax * 4);
        const uint32_t vtable = at<uint32_t>(screen, 0);
        CallRegs(at<uint32_t>(vtable, 0x44), {{kEax, vtable}, {kEcx, screen}, {kEdx, next}, {kEsi, mgr}, {kEdi, index}}, {next});
    }
    eax = at<uint32_t>(mgr, 0x0C);
    at<uint32_t>(mgr, 0x0C) = index;
    if (int32_t(index) >= 0) {
        const uint32_t screen = at<uint32_t>(at<uint32_t>(mgr, 4), index * 4);
        const uint32_t vtable = at<uint32_t>(screen, 0);
        CallRegs(at<uint32_t>(vtable, 0x3C), {{kEax, eax}, {kEcx, screen}, {kEdx, vtable}, {kEsi, mgr}, {kEdi, index}}, {eax});
        SoundVectors(out);
        const uint32_t system = title_global<uint32_t>(0x0095F4C4);
        kernel::W32(out, system);
        const uint32_t id = CallRegs(kSoundByName, {{kEbx, 0}, {kEsi, mgr}, {kEdi, index}}, {0x0082CBF0});
        if (id != 0xFFFFFFFFu) Play(id, out, 1, {{kEbx, 0}, {kEsi, mgr}, {kEdi, index}});
    }
    const uint32_t vtable = at<uint32_t>(mgr, 0);
    eax = CallRegs(at<uint32_t>(vtable, 0x18), {{kEcx, mgr}, {kEdx, vtable}, {kEsi, mgr}, {kEdi, index}}, {});
    at<uint32_t>(mgr, 0x0C) = index;
    ctx.esp = entry;
    return eax;
}

// thiscall: the menu in ecx
DECOMP_FUNC(0032E8F0) {
    ctx.eax = decomp::UIMenu_PlaySelectSound(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// thiscall: the menu in ecx
DECOMP_FUNC(0032E7A0) {
    ctx.eax = decomp::UIMenu_PlaySelectSoundIfIdle(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the option item in ebx
DECOMP_FUNC(0032E310) {
    ctx.eax = decomp::UIOptionItem_PlaySelectSound(ctx.ebx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// thiscall: the screen manager in ecx; the index (ret 4)
DECOMP_FUNC(0032E6A0) {
    ctx.eax = decomp::UIScreenMgr_SetActiveScreen(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}
