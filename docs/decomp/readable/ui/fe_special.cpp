// Reference only, not compiled: the readable versions of functions of src/decomp/ui/fe_special.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

uint32_t UIGridMenu_Init(uint32_t self, int32_t count, uint32_t owner, uint32_t flags);

uint32_t MainMenu_Construct(uint32_t self, uint32_t owner, uint32_t vtable);

// SpecialMaterialsMenu_Construct (5 items, vtable 0x00828ac0)
uint32_t SpecialMaterialsMenu_Construct(uint32_t self, uint32_t owner) {
    MenuInit(self, owner, 5);
    Zero32(self, {0x34, 0x38, 0x4C, 0x50, 0x54, 0x58, 0x40, 0x44, 0x48, 0x60, 0x64});
    at<uint32_t>(self, 0) = 0x00828AC0;
    at<uint8_t>(self, 0x33) = 5;
    at<uint32_t>(self, 0x5C) = 0xFFFFFFFF;
    return self;
}

// ChapterMenu_Construct (a grid of 14, vtable 0x008299f0; flag 0x80; three floats from 0x0083066c, 0x0083ec64,
// 0x00830f60)
uint32_t ChapterMenu_Construct(uint32_t self, uint32_t owner) {
    UIGridMenu_Init(self, 0x0E, owner, 0);
    at<uint8_t>(self, 0x2A) |= 0x80;
    at<float>(self, 0x19C) = g(0x0083066C);
    at<float>(self, 0x1A0) = g(0x0083EC64);
    Zero32(self, {0x38, 0x34, 0x18C, 0x190, 0x194, 0x1AC, 0x1B4});
    Zero8(self, {0x1A8, 0x1B0});
    at<uint32_t>(self, 0) = 0x008299F0;
    at<uint8_t>(self, 0x33) = 5;
    at<float>(self, 0x1A4) = g(0x00830F60);
    SetXmm0(g(0x00830F60));
    return self;
}

// SpecialConceptMenu_Construct (6 items, vtable 0x00829ed8)
uint32_t SpecialConceptMenu_Construct(uint32_t self, uint32_t owner) {
    MenuInit(self, owner, 6);
    Zero32(self, {0x34, 0x38, 0x3C, 0x128, 0x12C, 0x48, 0x4C});
    at<uint8_t>(self, 0x40) = 0;
    at<uint32_t>(self, 0) = 0x00829ED8;
    at<uint8_t>(self, 0x33) = 5;
    at<uint32_t>(self, 0x44) = 0xFFFFFFFF;
    Zero32(self, {0x130, 0x134, 0x138, 0x13C, 0x140, 0x144});
    return self;
}

MENU_CTOR(00223ED0, decomp::LiveMenu_Construct(self, owner, 0x0083C7E0, 5, true))
MENU_CTOR(00331210, decomp::MainMenu_Construct(self, owner, 0x00829410))
MENU_CTOR(003305E0, decomp::SpecialMaterialsMenu_Construct(self, owner))
MENU_CTOR(00333380, decomp::ChapterMenu_Construct(self, owner))
MENU_CTOR(00330560, decomp::SpecialConceptMenu_Construct(self, owner))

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

uint32_t LiveMenu_Draw(uint32_t menu, uint32_t eax);

DECOMP_FUNC(00222750) {
    ctx.eax = decomp::LiveMenu_Draw(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the special materials' third row (+0x22 == 2) pages its picture (+0x48, 0 to 2), loaded again and refreshed
uint32_t SpecialMaterialsMenu_Page(uint32_t menu, int32_t step, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    if (at<int16_t>(menu, 0x22) != 2) return eax;
    eax = at<uint32_t>(menu, 0x48);
    if (step > 0 ? int32_t(eax) >= 2 : int32_t(eax) <= 0) return eax;
    at<uint32_t>(menu, 0x48) = eax + uint32_t(step);
    Helper(0x0031A900, menu);  // FE_BonusCEMainLoadImage
    return Method_fe_input(menu, 0x10);
}

// the special materials' list moved, the main picture loaded again (FE_BonusCEMainLoadImage) when it changed
uint32_t SpecialMaterialsMenu_OnUp(uint32_t menu) { return MoveThenLoad(menu, 0xB0, 0x0031A900); }

uint32_t SpecialMaterialsMenu_OnDown(uint32_t menu) { return MoveThenLoad(menu, 0xB4, 0x0031A900); }

uint32_t SpecialMaterialsMenu_OnLeft(uint32_t menu, uint32_t eax) { return SpecialMaterialsMenu_Page(menu, -1, eax); }

uint32_t SpecialMaterialsMenu_OnRight(uint32_t menu, uint32_t eax) { return SpecialMaterialsMenu_Page(menu, 1, eax); }

// leaving the special materials: their picture dropped (texture +0x64 kept, file +0x5c, buffer +0x60)
uint32_t SpecialMaterialsMenu_OnLeave(uint32_t menu) {
    Pushed esi(t_ctx->esi);
    return ReleaseImage(menu, 0x64, 0x5C, 0x60, false);
}

// the special concept art moved up or down unless a picture is shown; a newly selected category starts at page 1
// (+0x130, one per category), the picture loaded (FE_BonusCELoadImage)
uint32_t SpecialConceptMenu_Move(uint32_t menu, uint32_t slot, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    eax = WithAl(eax, at<uint8_t>(menu, 0x40));
    if (eax & 0xFF) return eax;
    {
        Pushed edi(t_ctx->edi);
        const int32_t old = Selected(menu);
        Method_fe_input(menu, slot);
        eax = uint32_t(Selected(menu));
        if (int32_t(eax) == old) return eax;
    }
    const uint32_t page = menu + 0x130 + eax * 4;
    if (at<uint32_t>(page, 0) == 0) at<uint32_t>(page, 0) = 1;
    return Helper(0x0031A490, menu);
}

uint32_t SpecialConceptMenu_OnUp(uint32_t menu, uint32_t eax) { return SpecialConceptMenu_Move(menu, 0xB0, eax); }

uint32_t SpecialConceptMenu_OnDown(uint32_t menu, uint32_t eax) { return SpecialConceptMenu_Move(menu, 0xB4, eax); }

// right: the category's page forward (0x31a390, eax 1, ecx the menu), the picture loaded
uint32_t SpecialConceptMenu_OnRight(uint32_t menu, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    eax = WithAl(eax, at<uint8_t>(menu, 0x40));
    if (eax & 0xFF) return eax;
    CallRegs(0x0031A390, {{kEax, 1}, {kEcx, menu}, {kEsi, menu}}, {});
    return Helper(0x0031A490, menu);
}

// left: the category's page back by one, not below 1 (refreshed when it moved), the picture loaded
uint32_t SpecialConceptMenu_OnLeft(uint32_t menu, uint32_t eax) {
    Pushed esi(t_ctx->esi);
    eax = WithAl(eax, at<uint8_t>(menu, 0x40));
    if (eax & 0xFF) return eax;
    const uint32_t page = menu + 0x130 + uint32_t(Selected(menu)) * 4;
    if (int32_t(at<uint32_t>(page, 0)) > 1) {
        at<uint32_t>(page, 0) -= 1;
        MethodEdx_fe_input(menu, 0x10, page);
    }
    return Helper(0x0031A490, menu);
}

// A: the picture shown (flag +0x40, FE_BonusCELoadImage)
uint32_t SpecialConceptMenu_OnA(uint32_t menu) { return BonusMenu_ShowPicture(menu, 0x40, false, 0x0031A490); }

// leaving the special concept art: the picture dropped (texture +0x4c cleared, file +0x44, buffer +0x48), the first
// item selected
uint32_t SpecialConceptMenu_OnLeave(uint32_t menu) {
    Pushed esi(t_ctx->esi);
    ReleaseImage(menu, 0x4C, 0x44, 0x48, true);
    return Method_fe_input(menu, 0x88, {0, 1});
}

// the special concept art shown again: the first item selected at page 1, no picture, the category texts
// (FE_BonusArtCategoryLabel, the menu in esi) and the picture loaded, the selection restored
uint32_t SpecialConceptMenu_RestoreSelection(uint32_t menu) {
    uint32_t eax;
    {
        Pushed esi(t_ctx->esi);
        const uint32_t vtable = at<uint32_t>(menu, 0);
        at<int16_t>(menu, 0x22) = 0;
        at<uint32_t>(menu, 0x130) = 1;
        eax = CallRegs(at<uint32_t>(vtable, 0x88), {{kEcx, menu}, {kEax, vtable}}, {0, 1});
        at<uint8_t>(menu, 0x40) = 0;
        eax = HelperEsi(0x0030C070, menu, eax);
        eax = Helper(0x0031A490, menu);
    }
    return CallRegs(kRestoreSelection, {{kEcx, menu}, {kEsi, menu}, {kEax, eax}}, {});
}

    DECOMP_FUNC(addr) {              \
        ctx.eax = decomp::call;      \
        ctx.esp += 4 + 4;            \
    }

FE_HANDLER(0031AAB0, SpecialMaterialsMenu_OnUp(ctx.ecx))
FE_HANDLER(0031AA80, SpecialMaterialsMenu_OnDown(ctx.ecx))
FE_HANDLER(0031AA50, SpecialMaterialsMenu_OnLeft(ctx.ecx, ctx.eax))
FE_HANDLER(0031AA20, SpecialMaterialsMenu_OnRight(ctx.ecx, ctx.eax))
FE_HANDLER(00312340, SpecialMaterialsMenu_OnLeave(ctx.ecx))
FE_HANDLER(0031A800, SpecialConceptMenu_OnUp(ctx.ecx, ctx.eax))
FE_HANDLER(0031A7B0, SpecialConceptMenu_OnDown(ctx.ecx, ctx.eax))
FE_HANDLER(0031A770, SpecialConceptMenu_OnLeft(ctx.ecx, ctx.eax))
FE_HANDLER(0031A750, SpecialConceptMenu_OnRight(ctx.ecx, ctx.eax))
FE_HANDLER(00013630, SpecialConceptMenu_OnA(ctx.ecx))
FE_HANDLER(003122E0, SpecialConceptMenu_OnLeave(ctx.ecx))

DECOMP_FUNC(0031A8C0) {
    ctx.eax = decomp::SpecialConceptMenu_RestoreSelection(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// panel +0x38, child +0x34
uint32_t SinglePlayerMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00829410, 0x38, false, {{0x34, false}}); }

// panel +0x34, child +0x38
uint32_t DifficultyMenu_Dtor(uint32_t menu) { return FrontEndMenu_Dtor(menu, 0x00828C50, 0x34, false, {{0x38, false}}); }

// the destructors: the menu in eax
DECOMP_FUNC(000125B0) {
    ctx.eax = decomp::SinglePlayerMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00012EA0) {
    ctx.eax = decomp::DifficultyMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00013460) {
    ctx.eax = decomp::ChapterMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000134E0) {
    ctx.eax = decomp::SpecialMaterialsMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00013580) {
    ctx.eax = decomp::SpecialConceptMenu_Dtor(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the deleting destructors: the menu in ecx, the flags on the stack (ret 4); they return the menu
DECOMP_FUNC(00012620) {
    const uint32_t menu = ctx.ecx;
    decomp::SinglePlayerMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00012F60) {
    const uint32_t menu = ctx.ecx;
    decomp::DifficultyMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000134C0) {
    const uint32_t menu = ctx.ecx;
    decomp::ChapterMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00013560) {
    const uint32_t menu = ctx.ecx;
    decomp::SpecialMaterialsMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00013650) {
    const uint32_t menu = ctx.ecx;
    decomp::SpecialConceptMenu_Dtor(menu);
    if (decomp::Arg(ctx, 0) & 1) decomp::Call(0x000428D0, {menu});
    ctx.eax = menu;
    ctx.esp += 4 + 4;
}

// SinglePlayerMenu_Update: the loading pump run; unless the front end is shut (0x95f91e) the menu updated and its
// +0x44 flag cleared
uint32_t SinglePlayerMenu_Update(uint32_t menu, uint32_t time) {
    Depth_fe_options d(4);  // push esi
    uint32_t eax = CallRegs(kLoadingPump, {{kEcx, menu}, {kEsi, menu}}, {});
    eax = WithAl(eax, title_global<uint8_t>(0x0095F91E));
    if (eax & 0xFF) return eax;
    eax = CallRegs(kMenuUpdate, {{kEcx, menu}, {kEsi, menu}}, {time});
    at<uint8_t>(menu, 0x44) = 0;
    return eax;
}

// the menu in ecx, the time (ret 4)
DECOMP_FUNC(00336460) {
    ctx.eax = decomp::SinglePlayerMenu_Update(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the chapter menu moved right or left: with its intro on (+0x1b0) the intro step (+0x1b4) advances past the given
// steps; unless at the edge item, the grid moved (move, edi the old item) and on a change the old and new items kept
// (+0x194, +0x190), the slide flag (+0x1a8) set, the new item's +0x9c value (x87) stored at +0x198 and the menu
// refreshed. eax the last call's, or the caller's with the intro step or the selection in it
uint32_t ChapterMenu_Move(uint32_t menu, uint32_t eax, std::initializer_list<uint32_t> steps, int16_t edge,
                          uint32_t move) {
    X86Context& ctx = *t_ctx;
    Pushed esi(ctx.esi);
    const uint8_t intro = at<uint8_t>(menu, 0x1B0);
    eax = (eax & ~0xFFu) | intro;
    if (intro) {
        eax = at<uint32_t>(menu, 0x1B4);
        for (uint32_t s : steps) {
            if (eax == s) {
                at<uint32_t>(menu, 0x1B4) = ++eax;
                break;
            }
        }
    }
    eax = (eax & 0xFFFF0000u) | at<uint16_t>(menu, 0x22);
    if (int16_t(eax) == edge) return eax;
    Pushed edi(ctx.edi);
    const uint32_t old = uint32_t(int32_t(int16_t(eax)));
    CallRegs(move, {{kEcx, menu}, {kEax, eax}, {kEsi, menu}, {kEdi, old}}, {});
    const uint32_t now = uint32_t(int32_t(at<int16_t>(menu, 0x22)));
    if (now == old) return now;
    at<uint32_t>(menu, 0x190) = now;
    at<uint32_t>(menu, 0x194) = old;
    at<uint8_t>(menu, 0x1A8) = 1;
    const uint32_t item = at<uint32_t>(menu + now * 4, 0x74);
    CallRegs(Slot(item, 0x9C), {{kEcx, item}, {kEax, item}, {kEdx, Vtable(item)}, {kEsi, menu}, {kEdi, old}}, {});
    const float value = float(X87_ST(0));
    x87_pop(ctx);
    at<float>(menu, 0x198) = value;
    const uint32_t vt = Vtable(menu);
    return CallRegs(at<uint32_t>(vt, 0x10), {{kEcx, menu}, {kEax, vt}, {kEsi, menu}, {kEdi, old}}, {});
}

// right: the intro steps 6, 7, 9 and 11 advance, the last item 13 (UIGridMenu_MoveRight)
uint32_t ChapterMenu_OnRight(uint32_t menu, uint32_t eax) {
    return ChapterMenu_Move(menu, eax, {6, 7, 9, 0x0B}, 0x0D, 0x003148B0);
}

// left: the intro steps 4 and 5 advance, the first item 0 (UIGridMenu_MoveLeft)
uint32_t ChapterMenu_OnLeft(uint32_t menu, uint32_t eax) {
    return ChapterMenu_Move(menu, eax, {4, 5}, 0, 0x00314920);
}

// the chapter menu's handlers: the menu in ecx, one stack argument not read (ret 4)
DECOMP_FUNC(0031AE10) {
    ctx.eax = decomp::ChapterMenu_OnRight(ctx.ecx, ctx.eax);
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(0031AE90) {
    ctx.eax = decomp::ChapterMenu_OnLeft(ctx.ecx, ctx.eax);
    ctx.esp += 4 + 4;
}

// the menu in ecx, the button on the stack (ret 4)
DECOMP_FUNC(0030CC20) {
    decomp::ChapterMenu_OnButton100(ctx.ecx);
    ctx.esp += 4 + 4;
}
