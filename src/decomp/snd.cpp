// The sound system: the voice table (0x90a8e0, 0xf8 bytes a voice, found by handle through 0x90a8b4), the hardware
// slots (0x911548, 0xe0 bytes each, their count 0x8bed00), the sound banks, the listener and the master volume, and the
// game's sound references and channels (0x200 channels of 0x30 bytes, their voice handle +0, paused +8).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {
namespace {

// the game's stack depth for the life of the scope (its pushes, or a call's return address)
struct StackDepth {
    uint32_t saved;
    explicit StackDepth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~StackDepth() { t_ctx->esp = saved; }
};

constexpr uint32_t kVoiceFind = 0x000CB440;     // a voice's index from its handle (handle table, handle), or -1
constexpr uint32_t kVoiceHandles = 0x0090A8B4;  // the voice handle table
constexpr uint32_t kVoices = 0x0090A8E0;        // the voices (0xf8 bytes each)
constexpr uint32_t kForEachVoice = 0x000C40C0;  // SndVoice_ForEach(function)
constexpr uint32_t kGetSound = 0x000C58B0;      // SndBank_GetSoundEntry(id)
constexpr uint32_t kVoiceState = 0x000C4400;    // SndVoice_GetState(handle)
constexpr uint32_t kFindGroup = 0x000C62E0;     // a volume group by name
constexpr uint32_t kMasterGroup = 0x007CE5CC;   // the master group's name

// a voice by handle: its address (0 when the table is empty there), or -1 when the handle is unknown; edx the table
uint32_t VoiceByHandle(uint32_t handle) {
    const uint32_t i = Call(kVoiceFind, {kVoiceHandles, handle});
    if (i == 0xFFFFFFFFu) return i;
    t_ctx->edx = title_global<uint32_t>(kVoices);
    return i * 0xF8 + t_ctx->edx;
}

}  // namespace

// the sound mixer's state and its volume groups
uint32_t Snd_GetMixState() { return 0x008BDA18; }
uint32_t Snd_GetGroups() { return 0x008BD8F0; }

// the sound memory's base and size (0x91f648, 0x91f64c), and the hardware slot count (0x8bed00)
uint32_t SndMem_GetBase() { return title_global<uint32_t>(0x0091F648); }
uint32_t SndMem_GetSize() { return title_global<uint32_t>(0x0091F64C); }
uint32_t SndVoice_GetCount() { return title_global<uint32_t>(0x008BED00); }

// a hardware slot by index
uint32_t SndVoice_Get(uint32_t index) { return index * 0xE0 + 0x00911548; }

// the speaker mode: the master attenuation's (0x8bd650) size; edx its sign
uint32_t Snd_GetSpeakerMode() {
    const uint32_t v = title_global<uint32_t>(0x008BD650);
    t_ctx->edx = uint32_t(int32_t(v) >> 31);
    return (v ^ t_ctx->edx) - t_ctx->edx;
}

// the master attenuation set to minus the size of `value`
uint32_t S_SetMasterAttenuation(uint32_t value) {
    const uint32_t sign = uint32_t(int32_t(value) >> 31);
    const uint32_t r = 0u - ((value ^ sign) - sign);
    t_ctx->edx = sign;
    title_global<uint32_t>(0x008BD650) = r;
    return r;
}

// the voices' volume scale (0x8bd768) set and applied to every voice (0xc5270, through the caller's argument slot)
uint32_t Snd_SetVoiceVolumeScale(uint32_t scale_bits) {
    X86Context& ctx = *t_ctx;
    ctx.xmm[0].u[0] = scale_bits;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    title_global<uint32_t>(0x008BD768) = scale_bits;
    kernel::W32(ctx.esp + 4, 0x000C5270);
    return Call(kForEachVoice, {0x000C5270});
}

// every voice's attenuation cleared (SndVoice_ClearAttenuation on each); ecx the function
uint32_t S_ClearVoiceAttenuation() {
    const uint32_t r = Call(kForEachVoice, {0x000C52B0});
    t_ctx->ecx = 0x000C52B0;
    return r;
}

// the sound arena emptied (its stub, then its three words); eax 0
uint32_t SndArena_Reset() {
    Call(0x000C7010, {});
    title_global<uint32_t>(0x0090A890) = 0;
    title_global<uint32_t>(0x0090A894) = 0;
    title_global<uint32_t>(0x0090A898) = 0;
    return 0;
}

// a sound reference's (eax) parameter 0 or 0x1a (SndVoice_GetParam of its voice +4, default 1)
uint32_t SoundRef_GetParam(uint32_t ref, uint32_t param) {
    t_ctx->ecx = at<uint32_t>(ref, 4);
    return CallRegs(0x000C59B0, {{&X86Context::ecx, at<uint32_t>(ref, 4)}}, {at<uint32_t>(ref, 4), param, 0x3F800000});
}

// 64-byte aligned bank memory (0x93950)
uint32_t SndBank_AllocAligned64(uint32_t size) { return Call(0x00093950, {size, 0x40, 0}); }

// a sound entry's alias name (+0), group name (+0x10 +0x108) and flag 3 (bit 3 of +5); 0 for an unknown sound
uint32_t Snd_GetAliasName(uint32_t id) {
    const uint32_t e = Call(kGetSound, {id});
    return e != 0 ? at<uint32_t>(e, 0) : 0;
}
uint32_t SndBank_GetEntryGroupName(uint32_t id) {
    const uint32_t e = Call(kGetSound, {id});
    return e != 0 ? at<uint32_t>(e, 0x10) + 0x108 : 0;
}
uint32_t SndBank_GetEntryFlag3(uint32_t id) {
    const uint32_t e = Call(kGetSound, {id});
    return e != 0 ? (at<uint8_t>(e, 5) >> 3) & 1 : 0;
}

// a bank load request with no callback slot (-1)
uint32_t SndBank_LoadFromFile(uint32_t a, uint32_t b, uint32_t c) {
    return Call(0x000C5B90, {a, b, c, 0xFFFFFFFFu});
}

// the listener's origin (0x8bda6c) set and the mixer's listener flags (0x380000 in 0x8bda18) raised; eax the origin's
// z, ecx the mixer's next word, edx its y
uint32_t Snd_SetListenerOrigin(uint32_t origin) {
    X86Context& ctx = *t_ctx;
    title_global<uint32_t>(0x008BDA6C) = at<uint32_t>(origin, 0);
    ctx.edx = at<uint32_t>(origin, 4);
    ctx.ecx = title_global<uint32_t>(0x008BDA1C);
    title_global<uint32_t>(0x008BDA70) = ctx.edx;
    const uint32_t z = at<uint32_t>(origin, 8);
    title_global<uint32_t>(0x008BDA74) = z;
    title_global<uint32_t>(0x008BDA18) |= 0x380000;
    title_global<uint32_t>(0x008BDA1C) = ctx.ecx;
    return z;
}

// the sound menu (ecx) destroyed (0x12950 with eax), given back to the heap (0x428d0) when `flags` bit 0 is set
uint32_t SoundMenu_DeletingDtor(uint32_t menu, uint32_t flags) {
    StackDepth push_esi(4);
    CallRegs(0x00012950, {{&X86Context::eax, menu}, {&X86Context::ecx, menu}, {&X86Context::esi, menu}}, {});
    if (flags & 1) CallRegs(0x000428D0, {{&X86Context::esi, menu}}, {menu});
    return menu;
}

// the sound bank manager (ecx) destroyed (0x2b6d60), given back to the heap (0x428d0) when `flags` bit 0 is set
uint32_t SoundBankManager_DeletingDtor(uint32_t manager, uint32_t flags) {
    StackDepth push_esi(4);
    CallRegs(0x002B6D60, {{&X86Context::ecx, manager}, {&X86Context::esi, manager}}, {manager});
    if (flags & 1) CallRegs(0x000428D0, {{&X86Context::esi, manager}}, {manager});
    return manager;
}

// the master group's volume (+8), 0 without the group; on the x87 stack (through a local), ecx its bits, eax the group
void Snd_GetMasterGroupVolume() {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    StackDepth push_ecx(4);
    const uint32_t group = Call(kFindGroup, {kMasterGroup});
    const uint32_t v = group != 0 ? at<uint32_t>(group, 8) : 0;
    ctx.xmm[0].u[0] = v;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    kernel::W32(entry - 4, v);
    x87_push(ctx, double(std::bit_cast<float>(v)));
    ctx.ecx = v;
    ctx.eax = group;
}

// whether a sound reference's (eax) voice (+0) is in state 3; al 0 with eax's other bytes -1 for no voice
uint32_t SoundRef_IsState3(uint32_t ref) {
    const uint32_t voice = at<uint32_t>(ref, 0);
    if (voice == 0xFFFFFFFFu) return 0xFFFFFF00u;
    return Call(kVoiceState, {voice}) == 3 ? 1 : 0;
}

// a voice (by handle) queued (flag 1 of +0xd6), played (flags 3), its attenuation (+0xf4) cleared; eax the voice, or
// -1 for an unknown handle
uint32_t SndVoice_Queue(uint32_t handle) {
    const uint32_t v = VoiceByHandle(handle);
    if (v != 0xFFFFFFFFu && v != 0) at<uint8_t>(v, 0xD6) |= 1;
    return v;
}
uint32_t SndVoice_Play(uint32_t handle) {
    const uint32_t v = VoiceByHandle(handle);
    if (v != 0xFFFFFFFFu && v != 0) at<uint8_t>(v, 0xD6) |= 3;
    return v;
}
uint32_t SndVoice_ClearAttenuation(uint32_t handle) {
    const uint32_t v = VoiceByHandle(handle);
    if (v != 0xFFFFFFFFu && v != 0) at<uint32_t>(v, 0xF4) = 0;
    return v;
}

// a voice's sound entry (SndBank_GetSoundEntry of its +0xc8, through the caller's argument slot); eax the voice or -1
// when there is none
uint32_t SndVoice_GetSound(uint32_t handle) {
    const uint32_t v = VoiceByHandle(handle);
    if (v == 0xFFFFFFFFu || v == 0) return v;
    const uint32_t id = at<uint32_t>(v, 0xC8);
    t_ctx->ecx = id;
    kernel::W32(t_ctx->esp + 4, id);
    return Call(kGetSound, {id});
}

// a voice's hardware slot (+0xd0, a word, -1 for none) released (SndHw_ReleaseSlot) and cleared; eax as the code
// leaves it
uint32_t SndVoice_ReleaseHwSlot(uint32_t handle) {
    const uint32_t v = VoiceByHandle(handle);
    if (v == 0xFFFFFFFFu) return v;
    StackDepth push_esi(4);
    if (v == 0) return 0;
    const uint16_t slot = at<uint16_t>(v, 0xD0);
    if (slot == 0xFFFF) return (v & 0xFFFF0000u) | slot;
    const uint32_t r = CallRegs(0x000C8580, {{&X86Context::esi, v}}, {uint32_t(int32_t(int16_t(slot)))});
    at<uint16_t>(v, 0xD0) = 0xFFFF;
    return r;
}

// a sound reference's (esi) volume scale: its voice (+0, -1 for none) given its base volume (+0x1c) times `scale` as
// parameter 0 (SndVoice_SetParam, through a local), and the scale kept at +0x10
void SoundRef_SetVolumeScale(uint32_t ref, uint32_t scale_bits) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t voice = at<uint32_t>(ref, 0);
    ctx.eax = voice;
    if (voice == 0xFFFFFFFFu) return;
    float v = at<float>(ref, 0x1C);
    v = v * std::bit_cast<float>(scale_bits);
    ctx.xmm[0].f[0] = v;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    kernel::W32(entry - 4, std::bit_cast<uint32_t>(v));
    StackDepth push_ecx(4);
    ctx.eax = CallRegs(0x000C44F0, {{&X86Context::eax, voice}}, {voice, 0, std::bit_cast<uint32_t>(v)});
    const uint32_t s = kernel::R32(entry + 4);
    ctx.xmm[0].u[0] = s;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<uint32_t>(ref, 0x10) = s;
}

// the master group's volume set (flag 1 of +0, +8) and the master attenuation set again from the speaker mode
// (through the caller's argument slot)
uint32_t S_SetMasterVolume(uint32_t volume_bits) {
    X86Context& ctx = *t_ctx;
    const uint32_t group = Call(kFindGroup, {kMasterGroup});
    if (group != 0) {
        at<uint32_t>(group, 0) |= 1;
        at<uint32_t>(group, 4) = at<uint32_t>(group, 4);
        ctx.xmm[0].u[0] = volume_bits;
        ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
        at<uint32_t>(group, 8) = volume_bits;
    }
    const uint32_t mode = Call(0x000C34F0, {});
    kernel::W32(ctx.esp + 4, mode);
    return Call(0x000C3500, {mode});
}

// a hardware slot released: its sound (+0xc8) to -1, and its state (+0xc0) 1 back to 0, or any other nonzero state
// flagged 8 in +0xc1. eax the slot (the index when out of range), cl the state
uint32_t SndHw_ReleaseSlot(uint32_t index) {
    if (index >= title_global<uint32_t>(0x008BED00)) return index;
    const uint32_t s = index * 0xE0 + 0x00911548;
    const uint8_t state = at<uint8_t>(s, 0xC0);
    t_ctx->ecx = (t_ctx->ecx & 0xFFFFFF00u) | state;
    at<uint32_t>(s, 0xC8) = 0xFFFFFFFFu;
    if (state == 0) return s;
    if (state == 1) at<uint8_t>(s, 0xC0) = 0;
    else at<uint8_t>(s, 0xC1) |= 8;
    return s;
}

}  // namespace decomp

DECOMP_FUNC(000C6390) {
    ctx.eax = decomp::Snd_GetMixState();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000C63A0) {
    ctx.eax = decomp::Snd_GetGroups();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000C8300) {
    ctx.eax = decomp::SndMem_GetBase();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000C8310) {
    ctx.eax = decomp::SndMem_GetSize();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000C8450) {
    ctx.eax = decomp::SndVoice_GetCount();
    decomp::ReturnCdecl(ctx);
}

// cdecl: the index
DECOMP_FUNC(000C8470) {
    ctx.eax = decomp::SndVoice_Get(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000C34F0) {
    ctx.eax = decomp::Snd_GetSpeakerMode();
    decomp::ReturnCdecl(ctx);
}

// cdecl: the value
DECOMP_FUNC(000C3500) {
    ctx.eax = decomp::S_SetMasterAttenuation(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the scale (a float)
DECOMP_FUNC(000C5390) {
    ctx.eax = decomp::Snd_SetVoiceVolumeScale(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000C53B0) {
    ctx.eax = decomp::S_ClearVoiceAttenuation();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000C36E0) {
    ctx.eax = decomp::SndArena_Reset();
    decomp::ReturnCdecl(ctx);
}

// the reference in eax (SoundRef_GetParam0)
DECOMP_FUNC(0001C340) {
    ctx.eax = decomp::SoundRef_GetParam(ctx.eax, 0);
    decomp::ReturnCdecl(ctx);
}

// the reference in eax (SoundRef_GetParam1a)
DECOMP_FUNC(00023E50) {
    ctx.eax = decomp::SoundRef_GetParam(ctx.eax, 0x1A);
    decomp::ReturnCdecl(ctx);
}

// cdecl: the size
DECOMP_FUNC(000C37F0) {
    ctx.eax = decomp::SndBank_AllocAligned64(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the sound id
DECOMP_FUNC(000C5970) {
    ctx.eax = decomp::Snd_GetAliasName(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the sound id
DECOMP_FUNC(000C5990) {
    ctx.eax = decomp::SndBank_GetEntryGroupName(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the sound id
DECOMP_FUNC(000C5A80) {
    ctx.eax = decomp::SndBank_GetEntryFlag3(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// cdecl: three arguments passed on
DECOMP_FUNC(000C6180) {
    ctx.eax = decomp::SndBank_LoadFromFile(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the origin
DECOMP_FUNC(000C65C0) {
    ctx.eax = decomp::Snd_SetListenerOrigin(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the menu in ecx, the flags on the stack (ret 4)
DECOMP_FUNC(00012A60) {
    ctx.eax = decomp::SoundMenu_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the manager in ecx, the flags on the stack (ret 4)
DECOMP_FUNC(0001C320) {
    ctx.eax = decomp::SoundBankManager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the volume on the x87 stack
DECOMP_FUNC(000C64D0) {
    decomp::Snd_GetMasterGroupVolume();
    decomp::ReturnCdecl(ctx);
}

// the reference in eax
DECOMP_FUNC(002ADD40) {
    ctx.eax = decomp::SoundRef_IsState3(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// cdecl: the voice handle
DECOMP_FUNC(000C3FB0) {
    ctx.eax = decomp::SndVoice_Queue(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the voice handle
DECOMP_FUNC(000C3FF0) {
    ctx.eax = decomp::SndVoice_Play(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the voice handle
DECOMP_FUNC(000C52B0) {
    ctx.eax = decomp::SndVoice_ClearAttenuation(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the voice handle
DECOMP_FUNC(000C5400) {
    ctx.eax = decomp::SndVoice_GetSound(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the voice handle
DECOMP_FUNC(000C3F00) {
    ctx.eax = decomp::SndVoice_ReleaseHwSlot(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the reference in esi, the scale on the stack (ret 4)
DECOMP_FUNC(002ADEA0) {
    decomp::SoundRef_SetVolumeScale(ctx.esi, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// cdecl: the volume (a float)
DECOMP_FUNC(000C6490) {
    ctx.eax = decomp::S_SetMasterVolume(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the slot index
DECOMP_FUNC(000C8580) {
    ctx.eax = decomp::SndHw_ReleaseSlot(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}
