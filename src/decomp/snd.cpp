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
