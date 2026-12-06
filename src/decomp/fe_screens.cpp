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
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kRestoreSelection = 0x00314B20;  // UIMenu_RestoreSelection (ecx the menu)
constexpr uint32_t kMissionText = 0x0082BCF4;       // the loading screens' mission text
constexpr uint32_t kChapter = 0x008DCE48;           // the chapter reached

constexpr uint32_t X86Context::*kEax = &X86Context::eax;
constexpr uint32_t X86Context::*kEcx = &X86Context::ecx;
constexpr uint32_t X86Context::*kEdx = &X86Context::edx;
constexpr uint32_t X86Context::*kEbx = &X86Context::ebx;
constexpr uint32_t X86Context::*kEsi = &X86Context::esi;
constexpr uint32_t X86Context::*kEdi = &X86Context::edi;

// the game's stack depth for the life of the scope with one register pushed there, as the game's push does
struct Pushed {
    uint32_t saved;
    explicit Pushed(uint32_t value) : saved(t_ctx->esp) {
        t_ctx->esp -= 4;
        kernel::W32(t_ctx->esp, value);
    }
    ~Pushed() { t_ctx->esp = saved; }
};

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

// the selection restored through the game's own call (ecx the menu, the given register the menu too)
uint32_t RestoreSelection(uint32_t menu, uint32_t X86Context::*reg) {
    return CallRegs(kRestoreSelection, {{kEcx, menu}, {reg, menu}}, {});
}

// Maubeuge's loading screen shown again: the selection restored, its flag (+0x38) cleared, the mission text set, the
// first picture (+0x44) shown and the next two (+0x48, +0x4c) hidden, the mission (+0x3c) 0
uint32_t LoadMaubeugeMenu_RestoreSelection(uint32_t menu) {
    Pushed esi(t_ctx->esi);
    uint32_t eax = RestoreSelection(menu, kEsi);
    at<uint8_t>(menu, 0x38) = 0;
    uint32_t o = at<uint32_t>(menu, 0x58);
    eax = CallRegs(Slot(o, 0x6C), {{kEcx, o}, {kEax, Vtable(o)}, {kEsi, menu}}, {kMissionText});
    o = at<uint32_t>(menu, 0x44);
    eax = CallRegs(Slot(o, 0x7C), {{kEcx, o}, {kEax, eax}, {kEdx, Vtable(o)}, {kEsi, menu}}, {0x3F800000});  // 1.0f
    o = at<uint32_t>(menu, 0x48);
    eax = CallRegs(Slot(o, 0x7C), {{kEcx, o}, {kEax, Vtable(o)}, {kEsi, menu}}, {0});
    o = at<uint32_t>(menu, 0x4C);
    eax = CallRegs(Slot(o, 0x7C), {{kEcx, o}, {kEax, eax}, {kEdx, Vtable(o)}, {kEsi, menu}}, {0});
    at<uint32_t>(menu, 0x3C) = 0;
    return eax;
}

// a loading screen's missions for the chapter reached: the first (+0x3c) and the count (+0x40); when the first is 1 or
// more, the missions before it shown (show: eax the first - 1, bl 1, edi the menu). The last entry matches its
// chapter and every later one when or_later
struct MissionRange {
    uint32_t chapter, first, last;
};
template <size_t N>
uint32_t LoadMenu_SetMissionRange(uint32_t menu, const MissionRange (&ranges)[N], bool or_later, uint32_t show) {
    Pushed edi(t_ctx->edi);
    const int32_t chapter = title_global<int32_t>(kChapter);
    uint32_t eax = 0;
    for (size_t i = 0; i < N; i++) {
        const bool last = i + 1 == N;
        if (last && or_later ? chapter >= int32_t(ranges[i].chapter) : chapter == int32_t(ranges[i].chapter)) {
            at<uint32_t>(menu, 0x3C) = ranges[i].first;
            eax = ranges[i].last;
            break;
        }
    }
    const uint32_t first = at<uint32_t>(menu, 0x3C);
    eax = eax - first + 1;
    at<uint32_t>(menu, 0x40) = eax;
    if (int32_t(first) < 1) return eax;
    Pushed ebx(t_ctx->ebx);
    const uint32_t bl = (t_ctx->ebx & ~0xFFu) | 1;
    return CallRegs(show, {{kEax, first - 1}, {kEcx, first}, {kEbx, bl}, {kEdi, menu}}, {});
}

// a loading screen with a mission list shown again: the selection restored, its flag (+0x38), count and first mission
// cleared, its elements hidden (clear, ebx the menu), the mission text (on text) set, then the chapter's missions
template <size_t N>
uint32_t LoadMenu_RestoreSelection(uint32_t menu, uint32_t clear, uint32_t text, const MissionRange (&ranges)[N],
                                   bool or_later, uint32_t show) {
    {
        Pushed ebx(t_ctx->ebx);
        RestoreSelection(menu, kEbx);
        at<uint8_t>(menu, 0x38) = 0;
        at<uint32_t>(menu, 0x40) = 0;
        at<uint32_t>(menu, 0x3C) = 0;
        CallRegs(clear, {{kEax, 0}, {kEbx, menu}}, {});
        const uint32_t o = at<uint32_t>(menu, text);
        CallRegs(Slot(o, 0x6C), {{kEcx, o}, {kEax, Vtable(o)}, {kEbx, menu}}, {kMissionText});
    }
    return LoadMenu_SetMissionRange(menu, ranges, or_later, show);
}

constexpr MissionRange kSicily[] = {{6, 0, 5}, {7, 6, 0x0B}, {8, 0x0C, 0x12}};
constexpr MissionRange kAfrica[] = {{1, 0, 0x0C}, {2, 0x0D, 0x1D}, {3, 0x1E, 0x22}, {4, 0x23, 0x26}, {5, 0x27, 0x2F}};
constexpr MissionRange kLoading[] = {{9, 0, 0x0A}, {0x0A, 0x0B, 0x1A}, {0x0B, 0x1B, 0x20}, {0x0C, 0x21, 0x26},
                                     {0x0D, 0x27, 0x29}};

// Sicily's (LoadSicilyMenu_ClearElements, text +0xa8, its missions shown by 0x313120)
uint32_t LoadSicilyMenu_RestoreSelection(uint32_t menu) {
    return LoadMenu_RestoreSelection(menu, 0x0030DE20, 0xA8, kSicily, false, 0x00313120);
}

// Africa's (LoadAfricaMenu_ClearElements, text +0x124, shown by 0x313360)
uint32_t LoadAfricaMenu_RestoreSelection(uint32_t menu) {
    return LoadMenu_RestoreSelection(menu, 0x0030DE90, 0x124, kAfrica, true, 0x00313360);
}

// the last campaign's (LoadingMenu_ClearElements, text +0x10c, shown by 0x313610)
uint32_t LoadingMenu_RestoreSelection(uint32_t menu) {
    return LoadMenu_RestoreSelection(menu, 0x0030DF00, 0x10C, kLoading, true, 0x00313610);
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

// the profile's mission totals (Profile_SumMissionStats): 17 counters of each mission record (0x48 bytes from list)
// summed over the missions played ([0x8dce44], all 14 when [0x8dce54] is set), an 18th 0, into out. The game counts
// the missions down in its own first argument's slot, which ends 0 when there were any. eax out
uint32_t Profile_SumMissionStats(uint32_t list, uint32_t out, uint32_t count_slot) {
    uint32_t sums[18] = {};
    const int32_t played = title_global<int32_t>(0x008DCE44);
    if (played >= 1) {
        const int32_t n = title_global<uint8_t>(0x008DCE54) != 0 ? 14 : played;
        if (n > 0) {
            for (int32_t m = 0; m < n; m++) {
                for (uint32_t k = 0; k < 17; k++) sums[k] += at<uint32_t>(list + uint32_t(m) * 0x48, k * 4);
            }
            kernel::W32(count_slot, 0);
        }
    }
    for (uint32_t k = 0; k < 18; k++) at<uint32_t>(out, k * 4) = sums[k];
    return out;
}

// the stored bests (0x8dce90..0x8dced0) copied into out in the game's order, an 18th 0; eax out
uint32_t FE_GetStoredBests(uint32_t out) {
    static constexpr uint32_t kFrom[17] = {0x008DCE90, 0x008DCE94, 0x008DCE98, 0x008DCE9C, 0x008DCEA0, 0x008DCEA4,
                                           0x008DCEA8, 0x008DCEAC, 0x008DCEB0, 0x008DCEB4, 0x008DCEB8, 0x008DCEBC,
                                           0x008DCEC8, 0x008DCEC4, 0x008DCEC0, 0x008DCECC, 0x008DCED0};
    uint32_t v[18];
    for (uint32_t k = 0; k < 17; k++) v[k] = title_global<uint32_t>(kFrom[k]);
    v[17] = 0;
    for (uint32_t k = 0; k < 18; k++) at<uint32_t>(out, k * 4) = v[k];
    return out;
}

// the bonus characters' locks (+0x60, one byte each of seven): a character past the number seen (the bests' 17th
// value, FE_GetStoredBests into the frame) that refuses selection (its +0x24) is locked. eax the last call's, else the
// frame's address
uint32_t FE_BonusCharacterLocks(uint32_t menu) {
    X86Context& c = *t_ctx;
    StackDepth frame(0x48);
    const uint32_t bests = c.esp;
    Pushed ebp(c.ebp);
    Pushed esi(c.esi);
    uint32_t eax = CallRegs(0x00312D60, {{kEax, bests}, {kEdi, menu}}, {});
    const int32_t seen = at<int32_t>(bests, 0x40);
    for (int32_t i = 0; i < 7; i++) {
        uint8_t locked = 0;
        if (seen <= i) {
            const uint32_t items = at<uint32_t>(menu, 4), item = at<uint32_t>(items, uint32_t(i) * 4);
            eax = CallRegs(Slot(item, 0x24),
                           {{kEcx, item}, {kEax, items}, {kEdx, Vtable(item)}, {kEsi, uint32_t(i)}, {kEdi, menu},
                            {&X86Context::ebp, uint32_t(seen)}},
                           {});
            locked = (eax & 0xFF) == 0;
        }
        at<uint8_t>(menu, 0x60 + uint32_t(i)) = locked;
    }
    return eax;
}

// a loading screen's elements hidden (alpha 0 through +0x7c, ebx the menu): its mission pictures from +0x48, its
// chapter pictures, then its text (+0x78) blanked. eax the last call's
uint32_t LoadMenu_ClearElements(uint32_t menu, uint32_t missions, uint32_t chapters, uint32_t chapter_count,
                                uint32_t text) {
    Pushed esi(t_ctx->esi);
    Pushed edi(t_ctx->edi);
    uint32_t eax = 0;
    for (uint32_t i = 0; i < missions; i++) {
        const uint32_t o = at<uint32_t>(menu, 0x48 + i * 4);
        eax = CallRegs(Slot(o, 0x7C), {{kEcx, o}, {kEax, Vtable(o)}, {kEbx, menu}}, {0});
    }
    for (uint32_t i = 0; i < chapter_count; i++) {
        const uint32_t o = at<uint32_t>(menu, chapters + i * 4);
        eax = CallRegs(Slot(o, 0x7C), {{kEcx, o}, {kEax, eax}, {kEdx, Vtable(o)}, {kEbx, menu}}, {0});
    }
    const uint32_t o = at<uint32_t>(menu, text);
    return CallRegs(Slot(o, 0x78), {{kEcx, o}, {kEax, Vtable(o)}, {kEbx, menu}}, {0x0082DFEB});
}

// a chapter picture of a loading screen: its field, the chapter from which it is shown, whether the game's code reads
// the chapter into eax before it and whether it calls through eax (else edx) holding the vtable
struct ChapterPicture {
    uint32_t field;
    int32_t from;
    bool loads_chapter, vtable_in_eax;
};

// a loading screen's missions up to first (eax, from 0) shown (alpha 1 through +0x7c) and, with bl, given the
// screen's color (+0x70: the 4 bytes before flag, set to 0x40 0x40 0x40 0xff once, bit 0 of flag); its chapter
// pictures shown from their chapters and, with bl, colored from the next one past. edi the menu; eax the last call's,
// the chapter or as given
template <size_t N>
uint32_t LoadMenu_ShowMissions(uint32_t menu, int32_t first, uint8_t bl, uint32_t flag,
                               const ChapterPicture (&pictures)[N]) {
    const uint32_t color = flag - 4;
    uint32_t eax = uint32_t(first);
    if (!(title_global<uint8_t>(flag) & 1)) {
        title_global<uint32_t>(flag) |= 1;
        title_global<uint8_t>(color) = 0x40;
        title_global<uint8_t>(color + 1) = 0x40;
        title_global<uint8_t>(color + 2) = 0x40;
        title_global<uint8_t>(color + 3) = 0xFF;
    }
    Pushed ebp(t_ctx->ebp);
    Pushed esi(t_ctx->esi);
    if (first >= 0) {
        for (int32_t i = 0; i <= first; i++) {
            const uint32_t o = at<uint32_t>(menu, 0x48 + uint32_t(i) * 4);
            eax = CallRegs(Slot(o, 0x7C), {{kEcx, o}, {kEax, Vtable(o)}, {kEdi, menu}}, {0x3F800000});  // 1.0f
            if (bl) {
                const uint32_t rgba = title_global<uint32_t>(color);
                eax = CallRegs(Slot(o, 0x70), {{kEcx, o}, {kEax, rgba}, {kEdx, Vtable(o)}, {kEdi, menu}}, {rgba});
            }
        }
    }
    for (const ChapterPicture& p : pictures) {
        if (p.loads_chapter) eax = title_global<uint32_t>(kChapter);
        if (title_global<int32_t>(kChapter) < p.from) continue;
        const uint32_t o = at<uint32_t>(menu, p.field);
        if (p.vtable_in_eax)
            eax = CallRegs(Slot(o, 0x7C), {{kEcx, o}, {kEax, Vtable(o)}, {kEdi, menu}}, {0x3F800000});
        else
            eax = CallRegs(Slot(o, 0x7C), {{kEcx, o}, {kEax, eax}, {kEdx, Vtable(o)}, {kEdi, menu}}, {0x3F800000});
    }
    if (!bl) return eax;
    for (const ChapterPicture& p : pictures) {
        if (title_global<int32_t>(kChapter) <= p.from + 1) continue;
        const uint32_t o = at<uint32_t>(menu, p.field), rgba = title_global<uint32_t>(color);
        eax = CallRegs(Slot(o, 0x70), {{kEcx, o}, {kEax, Vtable(o)}, {kEdx, rgba}, {kEdi, menu}}, {rgba});
    }
    return eax;
}

constexpr ChapterPicture kSicilyPictures[] = {{0x98, 6, false, false}, {0x9C, 7, true, true}, {0xA0, 8, true, false}};
constexpr ChapterPicture kAfricaPictures[] = {{0x10C, 1, false, false}, {0x110, 2, false, true},
                                              {0x114, 3, true, false}, {0x118, 4, false, true},
                                              {0x11C, 5, true, false}};
constexpr ChapterPicture kLoadingPictures[] = {{0xF4, 9, false, false}, {0xF8, 0x0A, false, true},
                                               {0xFC, 0x0B, false, false}, {0x100, 0x0C, true, true},
                                               {0x104, 0x0D, true, false}};

// a jmp to a method at the caller's own depth with the caller's one stack argument passed on (the method's ret 4 is
// the caller's): the call rewrites the dead return slot, which is put back after
uint32_t TailJumpArg(uint32_t fn, std::initializer_list<RegArg> regs) {
    X86Context& c = *t_ctx;
    const uint32_t return_slot = kernel::R32(c.esp), arg = kernel::R32(c.esp + 4);
    c.esp += 8;
    const uint32_t eax = CallRegs(fn, regs, {arg});
    c.esp -= 8;
    kernel::W32(c.esp, return_slot);
    return eax;
}

// a text set on an element (its vtable +0x6c), the vtable in edx and eax the text (as the game's code loads them)
uint32_t SetTextEdx(uint32_t o, uint32_t text, uint32_t menu) {
    return CallRegs(Slot(o, 0x6C), {{kEcx, o}, {kEax, text}, {kEdx, Vtable(o)}, {kEsi, menu}}, {text});
}

// the mission failed screen's texts: +0x40 the failed text, then a jmp to +0x44's text set with the caller's argument
uint32_t MissionSuccessFailMenu_SetFailedText(uint32_t menu) {
    const uint32_t o = at<uint32_t>(menu, 0x40);
    const uint32_t eax = CallRegs(Slot(o, 0x6C), {{kEcx, o}, {kEax, Vtable(o)}, {kEsi, menu}}, {0x0082AD18});
    const uint32_t o2 = at<uint32_t>(menu, 0x44);
    return TailJumpArg(Slot(o2, 0x6C), {{kEcx, o2}, {kEax, eax}, {kEdx, Vtable(o2)}});
}

// the first items' value (their +0x84 into a word on the stack) shown on labels (+0x90): item 0, 1 and 4 onto the
// controller screen's labels +0x3c, +0x40 and +0x44 (the menu in esi)
uint32_t ControllerConfigMenu_UpdateLabelColors(uint32_t menu) {
    X86Context& c = *t_ctx;
    Pushed slot(c.ecx);
    static constexpr uint32_t kPairs[3][2] = {{0, 0x3C}, {1, 0x40}, {4, 0x44}};
    uint32_t eax = 0;
    for (const auto& p : kPairs) {
        const uint32_t item = at<uint32_t>(at<uint32_t>(menu, 4), p[0] * 4);
        eax = CallRegs(Slot(item, 0x84), {{kEcx, item}, {kEax, c.esp}, {kEdx, Vtable(item)}, {kEsi, menu}}, {c.esp});
        const uint32_t value = at<uint32_t>(eax, 0), label = at<uint32_t>(menu, p[1]);
        eax = CallRegs(Slot(label, 0x90), {{kEcx, label}, {kEax, value}, {kEdx, Vtable(label)}, {kEsi, menu}},
                       {value});
    }
    return eax;
}

// a controller option's on or off text (0x82c550 on, 0x82c540 off) by its flag, on its label, then the labels'
// colors (the menu in eax)
uint32_t ControllerConfigMenu_UpdateOptionText(uint32_t menu, uint32_t flag, uint32_t label) {
    Pushed esi(t_ctx->esi);
    const uint32_t text = at<uint8_t>(menu, flag) ? 0x0082C550u : 0x0082C540u;
    const uint32_t eax = SetTextEdx(at<uint32_t>(menu, label), text, menu);
    return CallRegs(0x0030E080, {{kEax, eax}, {kEsi, menu}}, {});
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

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00314B20) {
    ctx.eax = decomp::UIMenu_RestoreSelection(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the loading screens shown again: the menu in ecx
DECOMP_FUNC(0031E050) {
    ctx.eax = decomp::LoadMaubeugeMenu_RestoreSelection(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0031E160) {
    ctx.eax = decomp::LoadSicilyMenu_RestoreSelection(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0031E270) {
    ctx.eax = decomp::LoadAfricaMenu_RestoreSelection(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0031E380) {
    ctx.eax = decomp::LoadingMenu_RestoreSelection(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the menu in ecx, the direction in eax
DECOMP_FUNC(0031A390) {
    ctx.eax = decomp::SpecialConceptMenu_StepPage(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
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

// the menu in eax
DECOMP_FUNC(0031D880) {
    ctx.eax = decomp::FE_BonusCharacterLabel(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the mission totals: stdcall (the list, out), ret 8
DECOMP_FUNC(00312E30) {
    ctx.eax = decomp::Profile_SumMissionStats(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp + 4);
    ctx.esp += 4 + 8;
}

// out in eax
DECOMP_FUNC(00312D60) {
    ctx.eax = decomp::FE_GetStoredBests(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the menu in edi
DECOMP_FUNC(0031D6B0) {
    ctx.eax = decomp::FE_BonusCharacterLocks(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the loading screens' elements hidden: the menu in ebx
DECOMP_FUNC(0030DE20) {
    ctx.eax = decomp::LoadMenu_ClearElements(ctx.ebx, 0x13, 0x98, 3, 0xA8);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0030DE90) {
    ctx.eax = decomp::LoadMenu_ClearElements(ctx.ebx, 0x30, 0x10C, 5, 0x124);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0030DF00) {
    ctx.eax = decomp::LoadMenu_ClearElements(ctx.ebx, 0x2A, 0xF4, 5, 0x10C);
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

DECOMP_FUNC(00313610) {
    ctx.eax = decomp::LoadMenu_ShowMissions(ctx.edi, int32_t(ctx.eax), uint8_t(ctx.ebx), 0x0098B830,
                                            decomp::kLoadingPictures);
    decomp::ReturnCdecl(ctx);
}

// the menu in esi, one stack argument passed on to the last text set (its ret 4)
DECOMP_FUNC(0030CFD0) {
    ctx.eax = decomp::MissionSuccessFailMenu_SetFailedText(ctx.esi);
    ctx.esp += 4 + 4;
}

// the menu in esi
DECOMP_FUNC(0030E080) {
    ctx.eax = decomp::ControllerConfigMenu_UpdateLabelColors(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the vibration (+0xcd on +0x40) and invert aim (+0xcc on +0x3c) texts: the menu in eax
DECOMP_FUNC(0030E2F0) {
    ctx.eax = decomp::ControllerConfigMenu_UpdateOptionText(ctx.eax, 0xCD, 0x40);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0030E320) {
    ctx.eax = decomp::ControllerConfigMenu_UpdateOptionText(ctx.eax, 0xCC, 0x3C);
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
