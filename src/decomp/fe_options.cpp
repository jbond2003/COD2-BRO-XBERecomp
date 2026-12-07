// The front end's options and profile screens, decompiled: the options and gameplay screens' selection restored (with
// the background movie opened once), the advanced options' resume, the single player screen's update, an option
// item's next value, the create profile screen's select and finish, the autosave slot.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t X86Context::*kEax = &X86Context::eax;
constexpr uint32_t X86Context::*kEcx = &X86Context::ecx;
constexpr uint32_t X86Context::*kEdx = &X86Context::edx;
constexpr uint32_t X86Context::*kEbx = &X86Context::ebx;
constexpr uint32_t X86Context::*kEsi = &X86Context::esi;
constexpr uint32_t X86Context::*kEdi = &X86Context::edi;

constexpr uint32_t kRestoreSelection = 0x00314B20;  // UIMenu_RestoreSelection (ecx the menu)
constexpr uint32_t kMenuUpdate = 0x00314BA0;        // UIMenu_Update (ecx the menu, the time)
constexpr uint32_t kLoadingPump = 0x00331FB0;       // SCR_LoadingPump
constexpr uint32_t kMovieOpen = 0x00332030;         // Movie_Open (cdecl, the name; answers in al)
constexpr uint32_t kSetQuadRect = 0x0005DED0;       // nglSetQuadRect (cdecl: quad, x, y, w, h)
constexpr uint32_t kOn = 0x0082C550;                // the "on" text of an option
constexpr uint32_t kOff = 0x0082C540;               // the "off" text

uint32_t WithAl(uint32_t eax, uint8_t al) { return (eax & ~0xFFu) | al; }

// the game's stack depth below the entry esp for the life of the scope (its pushes and locals), so the calls run on
// the same stack addresses as in the game (some callees keep a stack address in a global)
struct Depth {
    uint32_t saved;
    explicit Depth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~Depth() { t_ctx->esp = saved; }
};

// a method of a UI object by its vtable slot (thiscall), the vtable in the given register
uint32_t Method(uint32_t object, uint32_t slot, std::initializer_list<uint32_t> args, uint32_t X86Context::*vt_reg) {
    const uint32_t vtable = at<uint32_t>(object, 0);
    return CallRegs(at<uint32_t>(vtable, slot), {{kEcx, object}, {vt_reg, vtable}}, args);
}

// the background movie ("Propgnda") opened once, full screen (0x95f91a its flag); eax as the game's code leaves it
uint32_t OpenBackgroundMovie(uint32_t eax) {
    eax = WithAl(eax, title_global<uint8_t>(0x0095F91A));
    if (eax & 0xFF) return eax;
    eax = Call(kMovieOpen, {0x0082CACC});
    if ((eax & 0xFF) == 0) return eax;
    eax = title_global<uint32_t>(0x0095F458);
    eax = Call(kSetQuadRect, {eax, 0, 0, 0x44200000, 0x43F00000});
    title_global<uint8_t>(0x0095F91A) = 1;
    return eax;
}

// an option's on or off text shown (the label's +0x6c), the vtable in edx and the text in eax
uint32_t ShowOnOff(uint32_t label, uint8_t on) {
    const uint32_t text = on ? kOn : kOff;
    const uint32_t vtable = at<uint32_t>(label, 0);
    return CallRegs(at<uint32_t>(vtable, 0x6C), {{kEcx, label}, {kEdx, vtable}, {kEax, text}}, {text});
}

// OptionsMenu_RestoreSelection: the selection restored, the remembered row (+0x3c) selected again (+0x88), the
// background movie opened
uint32_t OptionsMenu_RestoreSelection(uint32_t menu) {
    uint32_t eax;
    {
        Depth d(4);  // push esi
        CallRegs(kRestoreSelection, {{kEcx, menu}, {kEsi, menu}}, {});
        eax = Method(menu, 0x88, {at<uint32_t>(menu, 0x3C), 1}, kEax);
    }
    return OpenBackgroundMovie(eax);
}

// GameplayMenu_RestoreSelection: the selection restored, the background movie opened, the five gameplay switches
// copied from the settings (+0x7c..+0x80) and shown on or off (the first one only in language 0), the labels coloured
uint32_t GameplayMenu_RestoreSelection(uint32_t menu) {
    Depth d(12);  // push ebx, esi, edi
    uint32_t eax = CallRegs(kRestoreSelection, {{kEcx, menu}, {kEbx, menu}}, {});
    OpenBackgroundMovie(eax);
    at<uint8_t>(menu, 0x7C) = title_global<uint8_t>(0x008DCE68);
    at<uint8_t>(menu, 0x7E) = title_global<uint8_t>(0x008DCE6A);
    at<uint8_t>(menu, 0x7D) = title_global<uint8_t>(0x008DCE69);
    at<uint8_t>(menu, 0x7F) = title_global<uint32_t>(0x008DCE6C) != 0;
    at<uint8_t>(menu, 0x80) = title_global<uint8_t>(0x008DCE70);
    for (uint32_t i = 0; i < 5; i++) {
        if (title_global<uint32_t>(0x0095F5DC) != 0 && i == 0) continue;
        ShowOnOff(at<uint32_t>(menu, 0x3C + i * 4), at<uint8_t>(menu, 0x7C + i));
    }
    return CallRegs(0x0030E390, {{kEbx, menu}}, {});
}

// AdvancedOptionsMenu_ResumeGame: the advanced settings applied (0x331340), the pause flag 0x95f919 cleared, the
// bindings rebuilt (0x2b6ba0 with the table 0x95f4c4 in eax), the config written, the subtitle setting taken from
// the profile
uint32_t AdvancedOptionsMenu_ResumeGame(uint32_t menu) {
    Depth d(4);  // push esi
    CallRegs(0x00331340, {{kEcx, menu}, {kEsi, menu}}, {});
    title_global<uint8_t>(0x0095F919) = 0;
    CallRegs(0x002B6BA0, {{kEax, title_global<uint32_t>(0x0095F4C4)}, {kEsi, menu}}, {});
    Call(0x0029C030, {0x0082CA00, 0x0082E098, 1});
    const uint32_t profiles = title_global<uint32_t>(0x0095F8FC);
    const uint8_t subtitles = at<uint8_t>(at<uint32_t>(at<uint32_t>(profiles, 4), 0), 0x40);
    title_global<uint8_t>(0x008DCE69) = subtitles;
    return WithAl(profiles, subtitles);
}

// SinglePlayerMenu_Update: the loading pump run; unless the front end is shut (0x95f91e) the menu updated and its
// +0x44 flag cleared
uint32_t SinglePlayerMenu_Update(uint32_t menu, uint32_t time) {
    Depth d(4);  // push esi
    uint32_t eax = CallRegs(kLoadingPump, {{kEcx, menu}, {kEsi, menu}}, {});
    eax = WithAl(eax, title_global<uint8_t>(0x0095F91E));
    if (eax & 0xFF) return eax;
    eax = CallRegs(kMenuUpdate, {{kEcx, menu}, {kEsi, menu}}, {time});
    at<uint8_t>(menu, 0x44) = 0;
    return eax;
}

// UIOptionItem_Next: the option's index (+0x18) moved on, wrapping at the count (+0x1c), the select sound played,
// the text (+0x10, its +0x78) set to the value's name (+6 into the entry of the table +0x20) or none; ax -1
uint32_t UIOptionItem_Next(uint32_t item) {
    Depth d(4);  // push ebx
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

// CreateProfileMenu_HandleSelect: the type sound played; a key below 0x24 typed (0x325980, the key in ebx), else
// 0x24 to 0x27 through the game's jump table: backspace, the case switched, the name finished
uint32_t CreateProfileMenu_HandleSelect(uint32_t menu, uint32_t key) {
    Depth d(4);  // push esi
    CallRegs(0x0032D660, {{kEsi, menu}}, {});
    if (int32_t(key) <= 0x23) return CallRegs(0x00325980, {{kEax, key}, {kEsi, menu}}, {});
    const uint32_t i = key - 0x24;
    if (i > 3) return key;
    // the game's jump table (0x338c84): one of the targets above, read as the game reads it
    switch (title_global<uint32_t>(0x00338C84 + i * 4)) {
    case 0x00338C60: return CallRegs(0x00325980, {{kEax, key}, {kEsi, menu}, {kEcx, i}}, {});
    case 0x00338C69: return CallRegs(0x003258C0, {{kEax, key}, {kEsi, menu}, {kEcx, i}}, {});
    case 0x00338C72: return CallRegs(0x0030D4C0, {{kEax, key}, {kEsi, menu}, {kEcx, i}}, {});
    case 0x00338C7B: return CallRegs(0x00338B70, {{kEax, key}, {kEsi, menu}, {kEcx, i}}, {});
    default: return key;
    }
}


// CreateProfileMenu_Finish: the typed name (+0x198, length +0x1ac) stripped of trailing blanks and copied to the
// profile name 0x8dce30 (16 bytes), the keyboard closed (0x316320), the background movie opened (no flag check
// here); then the screen manager closed with 1 when the profile was made from the in-game menu (0x8dd1cf) or the
// screen asked so once (+0x34), else the dialog state set to 3 and the menu's owner closed with 15
uint32_t CreateProfileMenu_Finish(uint32_t menu) {
    X86Context& c = *t_ctx;
    int32_t n = int32_t(at<uint32_t>(menu, 0x1AC)) - 1;
    if (n > 0) {
        c.ecx = WithAl(c.ecx, 0x20);
        while (at<uint8_t>(menu, 0x198 + uint32_t(n)) == 0x20) {
            at<uint8_t>(menu, 0x198 + uint32_t(n)) = 0;
            if (--n <= 0) break;
        }
    }
    for (uint32_t i = 0; i < 0x10; i++) title_global<uint8_t>(0x008DCE30 + i) = at<uint8_t>(menu, 0x198 + i);
    Call(0x00316320, {0});
    if (Call(kMovieOpen, {0x0082CACC}) & 0xFF) {
        Call(kSetQuadRect, {title_global<uint32_t>(0x0095F458), 0, 0, 0x44200000, 0x43F00000});
        title_global<uint8_t>(0x0095F91A) = 1;
    }
    if (title_global<uint8_t>(0x008DD1CF) == 1) return Method(title_global<uint32_t>(0x0095F8F8), 0x0C, {1}, kEax);
    if (at<uint8_t>(menu, 0x34) != 0) {
        at<uint8_t>(menu, 0x34) = 0;
        return Method(title_global<uint32_t>(0x0095F8F8), 0x0C, {1}, kEdx);
    }
    const uint32_t screens = title_global<uint32_t>(0x0095F8F8);
    at<uint32_t>(at<uint32_t>(at<uint32_t>(screens, 4), 0x3C), 0x4C) = 3;
    return Method(at<uint32_t>(menu, 8), 0x0C, {0x0F}, kEax);
}

// AutosaveMenu_SelectSlot: when the save device has room (0x333e20) the slot taken (the profile's +0x11ec and the
// menu's +0x4c); with no device trouble (+0x36, +0x37) the save started (0x3334b0), else the overwrite dialog shown,
// its two buttons given their handlers and the first button selected and highlighted
uint32_t AutosaveMenu_SelectSlot(uint32_t menu, uint32_t slot) {
    Depth d(8);  // push esi, edi
    uint32_t eax = CallRegs(0x00333E20, {{kEsi, menu}, {kEdi, slot}}, {});
    if ((eax & 0xFF) == 0) return eax;
    at<uint32_t>(title_global<uint32_t>(0x0095F480), 0x11EC) = slot;
    at<uint32_t>(menu, 0x4C) = slot;
    if (at<uint8_t>(menu, 0x36) == 0 && at<uint8_t>(menu, 0x37) == 0) {
        at<uint8_t>(menu, 0x50) = 0;
        return CallRegs(0x003334B0, {{kEsi, menu}, {kEdi, slot}}, {});
    }
    at<uint8_t>(menu, 0x50) = 1;
    uint32_t mgr = title_global<uint32_t>(0x0095F900);
    CallRegs(0x003319E0, {{kEax, 0x0082AE6C}, {kEcx, mgr}, {kEsi, menu}, {kEdi, slot}}, {mgr, 0, 0, 0x0082DFEB, 1});
    mgr = title_global<uint32_t>(0x0095F900);
    CallRegs(0x00012320, {{kEax, mgr}, {kEsi, menu}, {kEdi, slot}}, {0x0082C8B8, 0x003335A0});
    mgr = title_global<uint32_t>(0x0095F900);
    CallRegs(0x00012320, {{kEax, mgr}, {kEsi, menu}, {kEdi, slot}}, {0x0082C8A8, 0x003125D0});
    mgr = title_global<uint32_t>(0x0095F900);
    const uint32_t button = at<uint32_t>(at<uint32_t>(mgr, 4), (at<uint32_t>(mgr, 0x0C) != 0 ? 1u : 0u) * 4);
    at<uint16_t>(button, 0x22) = 1;
    at<uint8_t>(button, 0x5A) = 1;
    mgr = title_global<uint32_t>(0x0095F900);
    const uint32_t index = at<uint32_t>(mgr, 0x0C) != 0 ? 1u : 0u;
    const uint32_t list = at<uint32_t>(mgr, 4);
    return CallRegs(0x0031F4B0, {{kEax, WithAl(mgr, 1)}, {kEcx, index}, {kEdx, list}, {kEsi, at<uint32_t>(mgr, 0x0C)},
                                 {kEdi, at<uint32_t>(list, index * 4)}}, {});
}

}  // namespace
}  // namespace decomp

// the menu in ecx
DECOMP_FUNC(00339110) {
    ctx.eax = decomp::OptionsMenu_RestoreSelection(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00339050) {
    ctx.eax = decomp::GameplayMenu_RestoreSelection(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the menu in ecx, one stack argument not read (ret 4)
DECOMP_FUNC(00331590) {
    ctx.eax = decomp::AdvancedOptionsMenu_ResumeGame(ctx.ecx);
    ctx.esp += 8;
}

// the menu in ecx, the time (ret 4)
DECOMP_FUNC(00336460) {
    ctx.eax = decomp::SinglePlayerMenu_Update(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the item in ecx
DECOMP_FUNC(0032E540) {
    ctx.eax = decomp::UIOptionItem_Next(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the menu in ecx, the key (ret 4)
DECOMP_FUNC(00338C40) {
    ctx.eax = decomp::CreateProfileMenu_HandleSelect(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the menu in esi
DECOMP_FUNC(00338B70) {
    ctx.eax = decomp::CreateProfileMenu_Finish(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the menu in ecx, the slot in eax
DECOMP_FUNC(00337F00) {
    ctx.eax = decomp::AutosaveMenu_SelectSlot(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}
