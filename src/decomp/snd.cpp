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
