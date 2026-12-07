// The front end's sounds, decompiled: a menu's selection sound, its option item's, the keyboard's typing sound, the
// screen manager's screen change with its sound, and an effect's sound resumed.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A sound handle: its low 12 bits index the handle table 0x962860 (8 bytes each: the sound's entry, the generation),
// the bits above its generation. The sounds are played by SoundSystem_Play (0x2c30a0, ecx the sound system
// 0x95f4c4; the handle out, three words, the colour and position vectors, four -1.0) after the sound's id is looked up
// by name (0xc5810), the id in eax.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t X86Context::*kEax = &X86Context::eax;
constexpr uint32_t X86Context::*kEcx = &X86Context::ecx;
constexpr uint32_t X86Context::*kEdx = &X86Context::edx;
constexpr uint32_t X86Context::*kEbx = &X86Context::ebx;
constexpr uint32_t X86Context::*kEsi = &X86Context::esi;
constexpr uint32_t X86Context::*kEdi = &X86Context::edi;

constexpr uint32_t kSoundByName = 0x000C5810;  // the sound's id by its name (cdecl), -1 when none
constexpr uint32_t kSoundStatus = 0x000C4400;  // a sound's status by its id (cdecl)
constexpr uint32_t kPlay = 0x002C30A0;         // SoundSystem_Play (thiscall, ret 0x28)
constexpr uint32_t kMinusOne = 0xBF800000;     // -1.0f

// the frame of a function aligned to 16 below its push ebp, less size
uint32_t AlignedFrame(uint32_t entry, uint32_t size) { return ((entry - 4) & ~15u) - size; }

// the sound's table entry for a handle, 0 when the handle is stale
uint32_t HandleEntry(uint32_t handle) {
    const uint32_t index = handle & 0xFFF;
    if (int32_t(index) >= 0x200) return 0;
    if ((handle >> 12) != title_global<uint32_t>(index * 8 + 0x00962864)) return 0;
    return title_global<uint32_t>(index * 8 + 0x00962860);
}

// whether the handle's sound is still going (its status 2, 3, 4 or 5), the status in eax
bool StillPlaying(uint32_t handle, uint32_t& eax) {
    const uint32_t entry = HandleEntry(handle);
    if (entry == 0) return false;
    const uint32_t id = at<uint32_t>(entry, 0);
    if (id == 0xFFFFFFFFu) return false;
    eax = Call(kSoundStatus, {id});
    return eax == 4 || eax == 2 || eax == 3 || eax == 5;
}

// the default colour (0x82e110) and position (0x82e290) vectors put in the frame after the handle out
void SoundVectors(uint32_t out) {
    for (uint32_t i = 0; i < 4; i++) {
        kernel::W32(out + 4 + i * 4, title_global<uint32_t>(0x0082E110 + i * 4));
        kernel::W32(out + 0x14 + i * 4, title_global<uint32_t>(0x0082E290 + i * 4));
    }
}

// SoundSystem_Play at the game's esp (after its pushes the call's own) of the sound id (eax): the handle into out;
// regs as the game has them
uint32_t Play(uint32_t id, uint32_t out, uint32_t loops, std::initializer_list<RegArg> regs) {
    X86Context& c = *t_ctx;
    const uint32_t saved[7] = {c.eax, c.ecx, c.edx, c.ebx, c.esi, c.edi, c.ebp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
    c.eax = id;
    c.ecx = title_global<uint32_t>(0x0095F4C4);
    const uint32_t eax = kernel::CallGuest(c, kPlay, {out, 0, loops, 0, out + 0x14, out + 4, kMinusOne, kMinusOne, kMinusOne, kMinusOne});
    c.eax = saved[0], c.ecx = saved[1], c.edx = saved[2], c.ebx = saved[3], c.esi = saved[4], c.edi = saved[5], c.ebp = saved[6];
    return eax;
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

// FxSoundComponent_Resume (thiscall: the component): when the sound of its handle (+0x64) is paused (status 3) it is
// resumed (0xc3ff0 of its id), and with a pause count (+0x60) the effects' pause dropped (0x32f650 of 0)
uint32_t FxSoundComponent_Resume(uint32_t component, uint32_t eax) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    ctx.esp = entry - 8;  // push esi, edi
    const uint32_t handle = at<uint32_t>(component, 0x64);
    if (int32_t(handle & 0xFFF) >= 0x200) {
        ctx.esp = entry;
        return handle & 0xFFF;
    }
    const uint32_t entry0 = HandleEntry(handle);
    if (entry0 == 0) {
        ctx.esp = entry;
        return (handle >> 12) == title_global<uint32_t>((handle & 0xFFF) * 8 + 0x00962864) ? 0 : handle & 0xFFF;
    }
    const uint32_t id = at<uint32_t>(entry0, 0);
    if (id == 0xFFFFFFFFu) {
        ctx.esp = entry;
        return handle & 0xFFF;
    }
    eax = Call(kSoundStatus, {id});
    eax = (eax & ~0xFFu) | (eax == 3 ? 1u : 0u);
    if (eax & 0xFF) {
        const uint32_t again = HandleEntry(at<uint32_t>(component, 0x64));
        const uint32_t id2 = at<uint32_t>(again, 0);
        eax = at<uint32_t>(component, 0x64) & 0xFFF;
        if (id2 != 0xFFFFFFFFu) eax = Call(0x000C3FF0, {id2});
        eax = at<uint32_t>(component, 0x60);
        if (eax != 0) eax = CallRegs(0x0032F650, {{kEax, eax}}, {0});  // it sets only al on its early way out
    }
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

}  // namespace
}  // namespace decomp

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

DECOMP_FUNC(0032D660) {
    ctx.eax = decomp::UI_PlayTypeSound();
    decomp::ReturnCdecl(ctx);
}

// thiscall: the component in ecx
DECOMP_FUNC(0029ED60) {
    ctx.eax = decomp::FxSoundComponent_Resume(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// thiscall: the screen manager in ecx; the index (ret 4)
DECOMP_FUNC(0032E6A0) {
    ctx.eax = decomp::UIScreenMgr_SetActiveScreen(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}
