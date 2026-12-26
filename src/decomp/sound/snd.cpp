// sound / snd: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/regs.h"
#include "decomp/decomp.h"
#include <cmath>

// ---- from ai_live_small4.cpp ----
// Small actor, path, sentient and Live/voice helpers in 0x200000-0x224FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/ai_live_small4.h) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Voice_ClearTalker (002213D0): (ECX talker): its fields cleared, state 2 (in: ECX)
void Voice_ClearTalker(X86Context& c) {
    c.eax = 0u;
    c.edx = c.ecx + 0x4u;
    W32(c.edx, c.eax);
    W32(c.edx + 0x4u, c.eax);
    W32(c.edx + 0x8u, c.eax);
    c.edx = c.ecx + 0x10u;
    W32(c.edx, c.eax);
    W32(c.edx + 0x4u, c.eax);
    W32(c.edx + 0x8u, c.eax);
    W32(c.edx + 0xCu, c.eax);
    W32(c.edx + 0x10u, c.eax);
    W32(c.edx + 0x14u, c.eax);
    W32(c.edx + 0x18u, c.eax);
    W32(c.edx + 0x1Cu, c.eax);
    W8(c.ecx + 0x30u, uint8_t((c.eax & 0xFF)));
    W32(c.ecx + 0x34u, 0x2u);
    W32(c.ecx + 0x3Cu, c.eax);
    W32(c.ecx + 0x38u, c.eax);
    W8(c.ecx + 0x40u, uint8_t((c.eax & 0xFF)));
    W32(c.ecx + 0x44u, c.eax);
    return Ret(c);
}

// Voice_ClearRemoteTalker (00221410): (ECX talker): its fields cleared, state 2 (the word at +0x40 cleared whole)
// (in: ECX)
void Voice_ClearRemoteTalker(X86Context& c) {
    c.eax = 0u;
    c.edx = c.ecx + 0x4u;
    W32(c.edx, c.eax);
    W32(c.edx + 0x4u, c.eax);
    W32(c.edx + 0x8u, c.eax);
    c.edx = c.ecx + 0x10u;
    W32(c.edx, c.eax);
    W32(c.edx + 0x4u, c.eax);
    W32(c.edx + 0x8u, c.eax);
    W32(c.edx + 0xCu, c.eax);
    W32(c.edx + 0x10u, c.eax);
    W32(c.edx + 0x14u, c.eax);
    W32(c.edx + 0x18u, c.eax);
    W32(c.edx + 0x1Cu, c.eax);
    W8(c.ecx + 0x30u, uint8_t((c.eax & 0xFF)));
    W32(c.ecx + 0x34u, 0x2u);
    W32(c.ecx + 0x3Cu, c.eax);
    W32(c.ecx + 0x38u, c.eax);
    W32(c.ecx + 0x40u, c.eax);
    W32(c.ecx + 0x44u, c.eax);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002213D0) { decomp::Voice_ClearTalker(ctx); }
DECOMP_FUNC(00221410) { decomp::Voice_ClearRemoteTalker(ctx); }

// ---- from eng_small4.cpp ----
// Small stream, zone, FX/sound component, network, path node, entity and client helpers in 0x270000-0x2F3FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small4.h) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

}  // namespace
}  // namespace
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// SoundComponent_IsDone (0029D740): (ECX sound component): whether it has finished: inactive, its entity gone, its
// delay passed or its sound done (in: ECX, EBX, EAX)
static void SoundComponent_IsDone(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0029D740 push ebx
    SetLow16(c.ebx, uint32_t(R16(c.ecx + 0x2Au)));  // 0029D741 mov bx, word ptr [ecx+0x2A]
    SetLow8(c.eax, (c.ebx & 0xFF));  // 0029D745 mov al, bl
    SetLow8(c.eax, (c.eax & 0xFF) >> 1u);  // 0029D747 shr al, 0x01
    if (((c.eax & 0xFF) & 0x1u) == 0) {  // 0029D74B jnz 0x0029D751
        SetLow8(c.eax, 0u);  // 0029D74D xor al, al
        c.ebx = Pop(c);  // 0029D74F pop ebx
        return Ret(c);  // 0029D750 ret
    }
    c.edx = R32(c.ecx + 0xCu);  // 0029D751 mov edx, [ecx+0x0C]
    c.eax = c.edx;  // 0029D754 mov eax, edx
    c.eax = c.eax & 0xFFFu;  // 0029D756 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 0029D760 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0029D77C;  // 0029D761 jnl 0x0029D77C
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 0029D763 mov esi, [eax*8+0x97A96C]
    c.edx = c.edx >> 12u;  // 0029D76A shr edx, 0x0C
    if (c.edx != c.esi) goto loc_0029D77C;  // 0029D76F jnz 0x0029D77C
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 0029D771 mov edx, [eax*8+0x97A968]
    if (c.edx != 0) goto loc_0029D782;  // 0029D77A jnz 0x0029D782
loc_0029D77C:
    if ((uint32_t(R8(c.ecx + 0x10u)) & 0x1u) == 0) goto loc_0029D7BA;  // 0029D780 jz 0x0029D7BA
loc_0029D782:
    if ((uint32_t(R8(c.ecx + 0x2Au)) & 0x1u) != 0) {  // 0029D786 jz 0x0029D791
        c.xmm[0] = X86Xmm{};  // 0029D788 xorps xmm0, xmm0
        if (c.xmm[0].f[0] >= F(c.ecx + 0x1Cu)) goto loc_0029D7BA;  // 0029D78F jnb 0x0029D7BA
    }
    SetLow8(c.ebx, (c.ebx & 0xFF) >> 5u);  // 0029D791 shr bl, 0x05
    if (((c.ebx & 0xFF) & 0x1u) != 0) {  // 0029D797 jz 0x0029D79E
        c.esi = Pop(c);  // 0029D799 pop esi
        SetLow8(c.eax, 0u);  // 0029D79A xor al, al
        c.ebx = Pop(c);  // 0029D79C pop ebx
        return Ret(c);  // 0029D79D ret
    }
    c.esi = c.ecx + 0x64u;  // 0029D79E lea esi, [ecx+0x64]
    c.eax = c.esi;  // 0029D7A1 mov eax, esi
    CallAt(c, 0x00013890, 0x0029D7A8);  // 0029D7A3 call 0x00013890
    if (c.eax == 0) goto loc_0029D7BA;  // 0029D7AA jz 0x0029D7BA
    c.eax = c.esi;  // 0029D7AC mov eax, esi
    CallAt(c, 0x00013890, 0x0029D7B3);  // 0029D7AE call 0x00013890
    c.esi = Pop(c);  // 0029D7B3 pop esi
    c.ebx = Pop(c);  // 0029D7B4 pop ebx
    return Jump(c, 0x002B6CD0);  // 0029D7B5 jmp 0x002B6CD0
loc_0029D7BA:
    c.esi = Pop(c);  // 0029D7BA pop esi
    SetLow8(c.eax, 0x1u);  // 0029D7BB mov al, 0x01
    c.ebx = Pop(c);  // 0029D7BD pop ebx
    return Ret(c);  // 0029D7BE ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029D740) { decomp::exact::SoundComponent_IsDone(ctx); }

// ---- from eng_small5.cpp ----
// Small engine helpers (messages, parsing, keys, client, script, animation and text) in 0x2A0000-0x2F3FFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small5.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Snd_GetChannelVolume (002AD990): 1.0 for every channel name (compared with "SFX" and "MUSIC" first; a small number
// counts as "SFX") (in: EAX)
void Snd_GetChannelVolume(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    if (c.esi < 0x10000u) {
        c.esi = 0x83755Cu;
    }
    Push(c, 0x83755Cu);
    Push(c, c.esi);
    CallAt(c, 0x001F1443, 0x002AD9AB);
    c.esp = c.esp + 0x8u;
    if (c.eax != 0) {
        Push(c, 0x837554u);
        Push(c, c.esi);
        CallAt(c, 0x001F1443, 0x002AD9BD);
        c.esp = c.esp + 0x8u;
    }
    LoadSS(c, 0, R32(0x83EB20u));
    c.esi = Pop(c);
    return Ret(c);
}

// SoundParams_Init (002B6D10): a sound parameter record set to its defaults: -1 ids, flags 0 and 1, volume and pitch
// 1.0, radius 50 to 1500 (in: EAX)
void SoundParams_Init(X86Context& c) {
    LoadSS(c, 1, R32(0x83EC30u));
    LoadSS(c, 0, R32(0x83EB20u));
    c.ecx = 0u;
    W32(c.eax + 0x14u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x83EDB0u));
    W32(c.eax, 0xFFFFFFFFu);
    W32(c.eax + 0x4u, 0xFFFFFFFFu);
    W8(c.eax + 0x8u, uint8_t((c.ecx & 0xFF)));
    W8(c.eax + 0x9u, uint8_t(0x1u));
    W32(c.eax + 0xCu, c.xmm[0].u[0]);
    W32(c.eax + 0x10u, c.xmm[0].u[0]);
    W32(c.eax + 0x18u, c.xmm[1].u[0]);
    W32(c.eax + 0x1Cu, c.xmm[0].u[0]);
    W32(c.eax + 0x2Cu, c.ecx);
    W32(c.eax + 0x28u, c.ecx);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002AD990) { decomp::Snd_GetChannelVolume(ctx); }
DECOMP_FUNC(002B6D10) { decomp::SoundParams_Init(ctx); }

// ---- from fx.cpp ----
// The effects system: effect definitions and systems, their emitters and particle pools, random numbers and the
// effects the game plays.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

// an effect command of type 2 at an origin (eax: the command, its 16 bytes at +0x20): a local of the origin and the
// default vector (0x82e290) and the argument (the entity) in an aligned ebp frame, given to 0x2a6ab0. eax and xmm0
// as that leaves them; stdcall
uint32_t FXCmd_Type2AtOrigin(uint32_t cmd, uint32_t arg) {
    X86Context& ctx = *t_ctx;
    const uint32_t E = ctx.esp;
    const uint32_t saved_ebp = ctx.ebp;
    const uint32_t F = E - 4;
    kernel::W32(F, saved_ebp);
    ctx.ebp = F;
    const uint32_t L = (F & ~15u) - 0x30;
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(L + 0x10 + i, title_global<uint32_t>(0x0082E290 + i));
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = at<uint32_t>(cmd, 0x20 + i * 4);
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(L + i, ctx.xmm[0].u[i / 4]);
    kernel::W32(L + 0x20, arg);
    ctx.esp = L;
    const uint32_t eax = CallRegs(0x002A6AB0, {{&X86Context::eax, cmd}, {&X86Context::ecx, arg}, {&X86Context::edx, L}}, {L});
    ctx.esp = E;
    ctx.ebp = saved_ebp;
    return eax;
}
}  // namespace

// the handle's address in eax; the sound in eax
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// a sound handle (at eax: index in the low 12 bits, serial above) resolved in the sound table (0x962860, 0x200
// entries of the sound and its serial); 0 when stale
static void SoundHandle_Resolve(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.eax);  // 00013890 mov edx, [eax]
    c.ecx = c.edx;  // 00013892 mov ecx, edx
    c.ecx = c.ecx & 0xFFFu;  // 00013894 and ecx, 0xFFF
    c.eax = 0u;  // 0001389A xor eax, eax
    if (int32_t(c.ecx) >= int32_t(0x200u)) goto loc_000138BB;  // 000138A2 jnl 0x000138BB
    Push(c, c.esi);  // 000138A4 push esi
    c.esi = R32(c.ecx * 8 + 0x962864u);  // 000138A5 mov esi, [ecx*8+0x962864]
    c.edx = c.edx >> 12u;  // 000138AC shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 000138B1 pop esi
    if (ua != ub) goto loc_000138BB;  // 000138B2 jnz 0x000138BB
    c.eax = R32(c.ecx * 8 + 0x962860u);  // 000138B4 mov eax, [ecx*8+0x962860]
loc_000138BB:
    return Ret(c);  // 000138BB ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00013890) { decomp::exact::SoundHandle_Resolve(ctx); }

// the command in eax, the entity (ret 4)
DECOMP_FUNC(002EC280) {
    ctx.eax = decomp::FXCmd_Type2AtOrigin(ctx.eax, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// ---- from snd.cpp ----
// The sound system: the voice table (0x90a8e0, 0xf8 bytes a voice, found by handle through 0x90a8b4), the hardware
// slots (0x911548, 0xe0 bytes each, their count 0x8bed00), the sound banks, the listener and the master volume, and the
// game's sound references and channels (0x200 channels of 0x30 bytes, their voice handle +0, paused +8).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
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

// the sound bank manager (ecx) destroyed (0x2b6d60), given back to the heap (0x428d0) when `flags` bit 0 is set
uint32_t SoundBankManager_DeletingDtor(uint32_t manager, uint32_t flags) {
    StackDepth push_esi(4);
    CallRegs(0x002B6D60, {{&X86Context::ecx, manager}, {&X86Context::esi, manager}}, {manager});
    if (flags & 1) CallRegs(0x000428D0, {{&X86Context::esi, manager}}, {manager});
    return manager;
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

// the channels (eax) that are not paused stopped (S_StopChannel with the channel in edi); eax as the code leaves it
uint32_t S_StopUnpausedChannels(uint32_t channels) {
    StackDepth pushes(8);  // esi, edi
    uint32_t eax = channels;
    uint32_t ch = channels;
    for (uint32_t n = 0x200; n != 0; n--, ch += 0x30) {
        eax = (eax & 0xFFFFFF00u) | at<uint8_t>(ch, 8);
        if ((eax & 0xFF) == 0)
            eax = CallRegs(0x002C3400, {{&X86Context::eax, eax}, {&X86Context::esi, n}, {&X86Context::edi, ch}}, {});
    }
    return eax;
}

// every channel (eax) with a voice resumed (SndVoice_Resume) and marked running, or paused (SndVoice_Pause) and marked
// paused (+8); eax as the code leaves it
uint32_t S_SetAllChannelsPaused(uint32_t channels, bool pause) {
    StackDepth pushes(8);  // esi, edi
    uint32_t eax = channels;
    uint32_t ch = channels;
    for (uint32_t n = 0x200; n != 0; n--, ch += 0x30) {
        eax = at<uint32_t>(ch, 0);
        if (eax == 0xFFFFFFFFu) continue;
        eax = CallRegs(pause ? 0x000C41B0 : 0x000C4220, {{&X86Context::esi, ch}, {&X86Context::edi, n}}, {eax});
        at<uint8_t>(ch, 8) = pause ? 1 : 0;
    }
    return eax;
}

// whether a sound reference (eax) is done: not paused (+8) and its voice (+0) gone or in none of the states 2 to 5;
// al the answer, the other bytes of eax as the code leaves them
uint32_t SoundRef_IsDone(uint32_t ref) {
    const uint8_t paused = at<uint8_t>(ref, 8);
    t_ctx->ecx = (t_ctx->ecx & 0xFFFFFF00u) | paused;
    if (paused != 0) return ref & 0xFFFFFF00u;
    const uint32_t voice = at<uint32_t>(ref, 0);
    if (voice == 0xFFFFFFFFu) return 0xFFFFFF01u;
    const uint32_t s = Call(kVoiceState, {voice});
    if (s == 4 || s == 2 || s == 3 || s == 5) return s & 0xFFFFFF00u;
    return (s & 0xFFFFFF00u) | 1;
}

// the sound reference's (ecx) source (eax) kept (+0x28) and its origin (+0x30, through a local) given to the voice
// (SndVoice_SetOrigin)
uint32_t SoundRef_SetSource(uint32_t ref, uint32_t source) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    at<uint32_t>(ref, 0x28) = source;
    const uint32_t voice = at<uint32_t>(ref, 0);
    ctx.ecx = voice;
    if (voice == 0xFFFFFFFFu) return source;
    StackDepth locals(0xC);
    const uint32_t L = entry - 0xC;
    for (uint32_t i = 0; i < 12; i += 4) kernel::W32(L + i, at<uint32_t>(source, 0x30 + i));
    ctx.xmm[0].u[0] = at<uint32_t>(source, 0x38);
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    return CallRegs(0x000C4690, {{&X86Context::eax, L}, {&X86Context::ecx, voice}}, {voice, L});
}

// the sound memory's base and size from two sizes, each a whole number of 0x240-byte blocks (rounded up, and the
// second less one block, both by the code's multiply by 0x38e38e39), and the bank allocator's words (0x8bed04 0x40,
// 0x8bed08 -1); eax the multiply's low half, ecx the second size less 0x240, edx the second result
uint32_t SndMem_Init(uint32_t a, uint32_t b) {
    auto blocks = [](uint32_t x) {
        const uint32_t hi = uint32_t((uint64_t(x) * 0x38E38E39u) >> 32) >> 7;
        return (hi * 9) << 6;
    };
    title_global<uint32_t>(0x0091F648) = blocks(a + 0x23F);
    const uint32_t r = blocks(b - 0x240);
    const uint32_t low = (b - 0x240) * 0x38E38E39u;
    title_global<uint32_t>(0x0091F64C) = r;
    title_global<uint32_t>(0x008BED04) = 0x40;
    title_global<uint32_t>(0x008BED08) = 0xFFFFFFFFu;
    t_ctx->ecx = b - 0x240;
    t_ctx->edx = r;
    return low;
}

// an effect by id in a list (esi: count +0, effects +4) whose id (+0x4c) is `id` (edi); 0 when none
uint32_t FX_FindEffectById(uint32_t list, uint32_t id) {
    X86Context& ctx = *t_ctx;
    const uint32_t n = at<uint32_t>(list, 0);
    ctx.ecx = n;
    for (uint32_t i = 0; i < n; i++) {
        ctx.edx = list + 4 + i * 4;
        if (at<uint32_t>(at<uint32_t>(ctx.edx, 0), 0x4C) == id) return at<uint32_t>(list + i * 4, 4);
    }
    if (n != 0) ctx.edx = list + 4 + n * 4;
    return 0;
}

// a bank load request's state by handle (its slot (handle >> 16) % 12 of 0x8bd770, 0x20 bytes each): 1 while its
// state (+4) is not 3, 0 once it is, -1 for a stale handle
uint32_t SndBank_IsLoading(uint32_t handle) {
    X86Context& ctx = *t_ctx;
    const uint32_t slot = ((handle >> 16) % 12) * 32 + 0x008BD770;
    ctx.edx = slot;
    if (at<uint32_t>(slot, 0) != handle) {
        ctx.ecx = handle;
        return 0xFFFFFFFFu;
    }
    ctx.edx = at<uint32_t>(slot, 4);
    ctx.ecx = ctx.edx != 3 ? 1 : 0;
    return ctx.ecx;
}

// a sound menu (ecx) built on the menu base (0x315210, 3 items, 0x140 x 0xf0, its owner in eax): flags 0x180 of +0x2a,
// its vtable, 5 sliders (+0x33), no bank or list (+0x34, +0x38, +0x3c) and the volume at 50 (+0x40); eax the menu
uint32_t SoundMenu_Construct(uint32_t menu, uint32_t owner) {
    StackDepth pushes(8);  // esi, edi
    CallRegs(0x00315210, {{&X86Context::eax, owner}, {&X86Context::ecx, menu}, {&X86Context::esi, menu}, {&X86Context::edi, 3}},
             {owner, 0x140, 0xF0, 8, 0});
    at<uint16_t>(menu, 0x2A) |= 0x180;
    at<uint32_t>(menu, 0) = 0x00829FA0;
    at<uint8_t>(menu, 0x33) = 5;
    at<uint32_t>(menu, 0x34) = 0;
    at<uint32_t>(menu, 0x38) = 0;
    at<uint32_t>(menu, 0x40) = 0x32;
    at<uint32_t>(menu, 0x3C) = 0;
    return menu;
}

// a sound format's (eax) channel count: the bits set in its channel mask (+6), 1 for no mask, 0 for no format
uint32_t SndFormat_GetChannelCount(uint32_t fmt) {
    if (fmt == 0) return 0;
    const uint8_t mask = at<uint8_t>(fmt, 6);
    if (mask == 0) return 1;
    uint8_t al = uint8_t(((mask >> 1) & 0x55) + (mask & 0x55));
    const uint32_t c = uint8_t(((al >> 2) & 0x33) + (al & 0x33));
    return (c >> 4) + (c & 0xF);
}

// a sound menu (ecx) shown again: its selection put back (0x314b20), the menu's backdrop drawn once (0x95f91a, when
// 0x332030 says so), the volume (+0x40) from the game's setting (0x8dce88), and its sliders updated (a tail jump)
uint32_t SoundMenu_RestoreSelection(uint32_t menu) {
    {
        StackDepth push_esi(4);
        CallRegs(0x00314B20, {{&X86Context::ecx, menu}, {&X86Context::esi, menu}}, {});
        if (title_global<uint8_t>(0x0095F91A) == 0 &&
            (CallRegs(0x00332030, {{&X86Context::esi, menu}}, {0x0082CACC}) & 0xFF) != 0) {
            CallRegs(0x0005DED0, {{&X86Context::esi, menu}},
                     {title_global<uint32_t>(0x0095F458), 0, 0, 0x44200000, 0x43F00000});
            title_global<uint8_t>(0x0095F91A) = 1;
        }
    }
    const uint32_t volume = title_global<uint32_t>(0x008DCE88);
    at<uint32_t>(menu, 0x40) = volume;
    return CallRegs(0x0031E3B0, {{&X86Context::eax, menu}, {&X86Context::ecx, volume}}, {});
}

// a voice (by handle) freed: its hardware slot released (SndHw_ReleaseSlot) and its handle given back (0xcb580)
uint32_t SndVoice_Free(uint32_t handle) {
    StackDepth push_esi(4);
    const uint32_t v = VoiceByHandle(handle);
    if (v == 0xFFFFFFFFu || v == 0) return v;
    const uint16_t slot = at<uint16_t>(v, 0xD0);
    if (slot != 0xFFFF) Call(0x000C8580, {uint32_t(int32_t(int16_t(slot)))});
    return Call(0x000CB580, {kVoiceHandles, handle});
}

// a voice's (by handle) origin (+0x5c) or velocity (+0x68) set from a vector, and its dirty bits (+8) marked; eax the
// voice, or -1 for an unknown handle
uint32_t SndVoice_SetVector(uint32_t handle, uint32_t vec, uint32_t off, uint32_t dirty) {
    const uint32_t v = VoiceByHandle(handle);
    if (v == 0xFFFFFFFFu || v == 0) return v;
    StackDepth push_esi(4);
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(v, off + i) = at<uint32_t>(vec, i);
    at<uint32_t>(v, 8) |= dirty;
    at<uint32_t>(v, 0xC) = at<uint32_t>(v, 0xC);
    return v;
}

// the listener's forward (0x8bdad8) and up (0x8bdae4) axes set and normalized (0xc6240), and the listener's dirty bits
// (0x8bda1c) marked; eax the dirty word
uint32_t Snd_SetListenerOrientation(uint32_t forward, uint32_t up) {
    for (uint32_t i = 0; i < 12; i += 4) title_global<uint32_t>(0x008BDAE4 + i) = at<uint32_t>(up, i);
    for (uint32_t i = 0; i < 12; i += 4) title_global<uint32_t>(0x008BDAD8 + i) = at<uint32_t>(forward, i);
    CallRegs(0x000C6240, {{&X86Context::eax, 0x008BDAD8}, {&X86Context::ecx, 0x008BDAD8}}, {});
    CallRegs(0x000C6240, {{&X86Context::eax, 0x008BDAE4}, {&X86Context::ecx, 0x008BDAE4}}, {});
    const uint32_t dirty = title_global<uint32_t>(0x008BDA1C) | 0xFC000;
    title_global<uint32_t>(0x008BDA18) = title_global<uint32_t>(0x008BDA18);
    title_global<uint32_t>(0x008BDA1C) = dirty;
    return dirty;
}

// a sound menu's (ecx) volume (+0x40) stepped by `step` unless an item is selected (+0x22): clamped to 0..50, or, when
// in range, its change handler (vtable +0x14) told; the sliders then updated (0x31e3b0). eax as the code leaves it
uint32_t SoundMenu_Step(uint32_t menu, int32_t step) {
    X86Context& ctx = *t_ctx;
    StackDepth push_esi(4);
    if (at<uint16_t>(menu, 0x22) != 0) return ctx.eax;
    const int32_t v = int32_t(at<uint32_t>(menu, 0x40) + uint32_t(step));
    at<uint32_t>(menu, 0x40) = uint32_t(v);
    if (v < 0) {
        at<uint32_t>(menu, 0x40) = 0;
    } else if (v > 0x32) {
        at<uint32_t>(menu, 0x40) = 0x32;
    } else {
        const uint32_t vtbl = at<uint32_t>(menu, 0);
        CallRegs(at<uint32_t>(vtbl, 0x14), {{&X86Context::eax, vtbl}, {&X86Context::ecx, menu}, {&X86Context::esi, menu}},
                 {});
    }
    return CallRegs(0x0031E3B0, {{&X86Context::eax, menu}, {&X86Context::ecx, menu}, {&X86Context::esi, menu}}, {});
}

// `size` bytes of the sound arena (used 0x90a894 past its base 0x90a890, limit 0x90a898) taken at an `align` (ecx)
// boundary: eax the aligned offset, 0 when past the limit, 1 while the arena has no base. The used size grows by
// size + align - 1 as the code does
uint32_t SndArena_Alloc(uint32_t align, uint32_t size) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // esi, edi
    const uint32_t used = title_global<uint32_t>(0x0090A894);
    const uint32_t base = title_global<uint32_t>(0x0090A890);
    const uint32_t q = (used + base + align - 1) / align;
    ctx.edx = size + align;
    const uint32_t off = q * align;
    const uint32_t end = used + ctx.edx - 1;
    title_global<uint32_t>(0x0090A894) = end;
    if (base == 0) {
        ctx.ecx = end;
        return 1;
    }
    ctx.ecx = title_global<uint32_t>(0x0090A898) < end ? 0 : off;
    return ctx.ecx;
}

// whether a sound reference (esi) is busy: its voice playing (states 2 to 5) or the reference paused (+8), and its
// sound (+4) flagged 3 (SndBank_GetEntryFlag3)
uint32_t SoundRef_IsBusy(uint32_t ref) {
    const uint32_t voice = at<uint32_t>(ref, 0);
    bool playing = false;
    if (voice != 0xFFFFFFFFu) {
        const uint32_t s = Call(kVoiceState, {voice});
        playing = s == 4 || s == 2 || s == 3 || s == 5;
    }
    if (!playing && at<uint8_t>(ref, 8) == 0) return 0;
    return Call(0x000C5A80, {at<uint32_t>(ref, 4)}) != 0 ? 1 : 0;
}

// a sound handle (at esi) stopped: when its slot (low 12 bits, below 0x200) is live with the handle's generation and
// a channel (0x962860 + slot*8), the channel stopped (S_StopChannel, edi) and the handle cleared
uint32_t S_StopSoundHandle(uint32_t ptr) {
    const uint32_t h = at<uint32_t>(ptr, 0);
    const uint32_t slot = h & 0xFFF;
    if (int32_t(slot) >= 0x200) return slot;
    StackDepth push_edi(4);
    const uint32_t gen = title_global<uint32_t>(slot * 8 + 0x00962864);
    if (h >> 12 != gen) return slot;
    const uint32_t ch = title_global<uint32_t>(slot * 8 + 0x00962860);
    if (ch == 0) return 0;
    const uint32_t r = CallRegs(0x002C3400,
                                {{&X86Context::eax, slot}, {&X86Context::ecx, h >> 12}, {&X86Context::edx, gen},
                                 {&X86Context::esi, ptr}, {&X86Context::edi, ch}},
                                {});
    at<uint32_t>(ptr, 0) = 0;
    return r;
}

// a voice's (by handle) parameter `index` (below 0x2e) set (+0x10 + index*4) and marked dirty (bit `index` of the
// 64-bit word +8); eax the dirty word's high half, or the voice (-1, 0) when nothing was set
uint32_t SndVoice_SetParam(uint32_t handle, uint32_t index, uint32_t value_bits) {
    X86Context& ctx = *t_ctx;
    const uint32_t v = VoiceByHandle(handle);
    if (v == 0xFFFFFFFFu) return v;
    StackDepth push_esi(4);
    if (v == 0) return 0;
    StackDepth push_edi(4);
    if (index >= 0x2E) return v;
    const uint64_t bit = uint64_t(1) << index;
    ctx.ecx = at<uint32_t>(v, 8) | uint32_t(bit);
    const uint32_t hi = at<uint32_t>(v, 0xC) | uint32_t(bit >> 32);
    ctx.edx = uint32_t(bit >> 32);
    ctx.xmm[0].u[0] = value_bits;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<uint32_t>(v, 8) = ctx.ecx;
    at<uint32_t>(v, 0xC) = hi;
    at<uint32_t>(v, 0x10 + index * 4) = value_bits;
    return hi;
}

// a voice's (by handle) state: 0 none, 5 stopping (+0xd4 5) or paused (bit 1 of +0xd7), 4 playing (bit 1 of +0xd6),
// 2 or 3 queued (bit 0 of +0xd6; 3 when +0xd4 is 3), otherwise +0xd4
uint32_t SndVoice_GetState(uint32_t handle) {
    const uint32_t v = VoiceByHandle(handle);
    if (v == 0xFFFFFFFFu || v == 0) return 0;
    const uint8_t s = at<uint8_t>(v, 0xD4);
    if (s == 5 || (at<uint8_t>(v, 0xD7) & 2) != 0) return 5;
    const uint8_t f = at<uint8_t>(v, 0xD6);
    if (f & 2) return 4;
    if (f & 1) return (s == 3 ? 1 : 0) + 2;
    return s;
}

// a sound entry by id: its bank's load request ((id >> 16) % 12 of 0x8bd770, matching id | 0xffff and loaded, state
// 3), then entry (id & 0xffff) of the bank (+0x18: count +0x40, 0x28-byte entries +0x44, the count itself let
// through); 0 otherwise
uint32_t SndBank_GetSoundEntry(uint32_t id) {
    StackDepth pushes(8);  // esi, edi
    const uint32_t index = id & 0xFFFF;
    const uint32_t key = id | 0xFFFF;
    const uint32_t slot = ((key >> 16) % 12) * 32 + 0x008BD770;
    const uint32_t req = at<uint32_t>(slot, 0) != key ? 0 : slot;
    if (req == 0 || at<uint32_t>(req, 4) != 3) return 0;
    const uint32_t bank = at<uint32_t>(req, 0x18);
    if (index > at<uint32_t>(bank, 0x40)) return 0;
    return at<uint32_t>(bank, 0x44) + index * 40;
}

// a voice (by handle) whose sound is loaded resumed: its pause count (+0xd2) lowered, and on the last resume the voice
// marked to start (+0xd4 5: bit 2 of +0xd7) or unpaused (bit 1 of +0xd7 cleared). eax as the code leaves it
uint32_t SndVoice_Resume(uint32_t handle) {
    const uint32_t v = VoiceByHandle(handle);
    if (v == 0xFFFFFFFFu) return v;
    StackDepth push_esi(4);
    if (v == 0) return 0;
    if (Call(kGetSound, {at<uint32_t>(v, 0xC8)}) == 0) return 0;
    const uint16_t n = at<uint16_t>(v, 0xD2);
    if (n == 0) return 0;
    const uint32_t left = uint32_t(n) - 1;
    at<uint16_t>(v, 0xD2) = uint16_t(left);
    if (left != 0) return left;
    uint8_t f = at<uint8_t>(v, 0xD7);
    if (at<uint8_t>(v, 0xD4) == 5) f |= 4;
    else f &= 0xFD;
    at<uint8_t>(v, 0xD7) = f;
    return f;
}

// a sound bank manager destroyed (stdcall): every loaded bank of each of its sets (+8 sets of 0x84 bytes, 6 banks
// from +0x78, their files 0x18 before) freed (SndBank_Free, 0xcac90) and cleared, then the base (0x28d7d0)
uint32_t SoundBankManager_Dtor(uint32_t manager) {
    X86Context& ctx = *t_ctx;
    StackDepth push_ebp(4);
    at<uint32_t>(manager, 0) = 0x008327A8;
    uint32_t i = 0;
    if (int32_t(at<uint32_t>(manager, 8)) > 0) {
        StackDepth pushes(12);  // ebx, esi, edi
        for (; int32_t(i) < int32_t(at<uint32_t>(manager, 8)); i++) {
            for (uint32_t j = 0; j < 6; j++) {
                const uint32_t p = manager + 0x78 + i * 0x84 + j * 4;
                const uint32_t bank = at<uint32_t>(p, 0);
                if (bank == 0xFFFFFFFFu) continue;
                {
                    StackDepth arg(4);
                    kernel::W32(ctx.esp, bank);
                    Call(0x000C5CA0, {});
                }
                Call(0x000CAC90, {at<uint32_t>(p - 0x18, 0), kernel::R32(ctx.esp - 4)});
                at<uint32_t>(p, 0) = 0xFFFFFFFFu;
                at<uint32_t>(p - 0x18, 0) = 0xFFFFFFFFu;
            }
        }
    }
    return CallRegs(0x0028D7D0,
                    {{&X86Context::eax, at<uint32_t>(manager, 8)}, {&X86Context::ecx, manager}, {&X86Context::ebp, i}},
                    {});
}

// a sound's (by id) parameter `index` from its parameter set (+0x14: SndParams_Find 0xc56b0 of the index's bit, the
// values +8), else `def`; on the x87 stack (through a local), xmm0 the value. eax as the code leaves it
void SndVoice_GetParam(uint32_t id, uint32_t index, uint32_t def_bits) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    StackDepth push_ecx(4);
    const uint32_t e = Call(kGetSound, {id});
    ctx.eax = e;
    uint32_t v = def_bits;
    if (e != 0 && index < 0x2E) {
        StackDepth push_esi(4);
        const uint32_t params = at<uint32_t>(e, 0x14);
        if (params != 0) {
            const uint64_t bit = uint64_t(1) << index;
            const uint32_t k = CallRegs(0x000C56B0, {{&X86Context::eax, params}, {&X86Context::esi, params}},
                                        {uint32_t(bit), uint32_t(bit >> 32)});
            ctx.eax = k;
            if (k != 0xFFFFFFFFu) v = at<uint32_t>(params + k * 4, 8);
        }
    }
    ctx.xmm[0].u[0] = v;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    kernel::W32(entry - 4, v);
    x87_push(ctx, double(std::bit_cast<float>(v)));
}

// a vector (ecx) normalized into `out` (eax): its length on the x87 stack (kept as a float in a local), the vector
// scaled by 1 / length (SSE), or zeroed when the length is not above 0x7ce5c8 (FLT_EPSILON); copied first, so `out`
// may be the vector itself
void Snd_NormalizeVector(uint32_t v, uint32_t out) {
    X86Context& ctx = *t_ctx;
    const uint32_t local = ctx.esp - 4;
    const double x = at<float>(v, 0);
    const double y = at<float>(v, 4);
    const double z = at<float>(v, 8);
    double s = X87(x * x);
    const double yy = X87(y * y);
    s = X87(s + yy);
    const double zz = X87(z * z);
    s = X87(s + zz);
    const double len = X87(std::sqrt(s));
    const float lenf = float(len);
    kernel::W32(local, Bits(lenf));
    if (double(g(0x007CE5C8)) >= len) {
        ctx.xmm[0].u[0] = ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
        at<uint32_t>(out, 0) = 0;
        at<uint32_t>(out, 4) = 0;
        at<uint32_t>(out, 8) = 0;
        return;
    }
    at<uint32_t>(out, 0) = at<uint32_t>(v, 0);
    const float inv = g(0x0083EB20) / lenf;
    ctx.xmm[0].f[0] = inv;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.edx = at<uint32_t>(v, 4);
    float r = at<float>(out, 0) * inv;
    at<uint32_t>(out, 4) = ctx.edx;
    ctx.ecx = at<uint32_t>(v, 8);
    at<float>(out, 0) = r;
    r = inv * at<float>(out, 4);
    at<uint32_t>(out, 8) = ctx.ecx;
    at<float>(out, 4) = r;
    r = at<float>(out, 8) * inv;
    at<float>(out, 8) = r;
    ctx.xmm[1].f[0] = r;
}

// a sound format's (by pointer) voice type: 2 for type 6 (+4), else from its flags (+5) and channel count: 1 for 6
// channels, 7 or 8 for stereo above or not above 24000 Hz (+0x20), else 3 or 4 (bit 0) for flag 2, 5 or 6 without it;
// al only, the other bytes as the code leaves them
uint32_t SndFormat_GetVoiceType(uint32_t fmt) {
    X86Context& ctx = *t_ctx;
    StackDepth push_esi(4);
    if (at<uint8_t>(fmt, 4) == 6) return (ctx.eax & 0xFFFFFF00u) | 2;
    const uint8_t flags = at<uint8_t>(fmt, 5);
    ctx.edx = (ctx.edx & 0xFFFFFF00u) | flags;
    if ((flags & 2) == 0) {
        ctx.edx = (flags & 1) != 0 ? 5 : 6;
        return (ctx.eax & 0xFFFFFF00u) | ctx.edx;
    }
    if (CallEax(0x000C6710, fmt, {}) == 6) return 1;
    const uint32_t n = CallEax(0x000C6710, fmt, {});
    if (n == 2) return 0x5DC0 < at<uint16_t>(fmt, 0x20) ? 7 : 8;
    ctx.edx = (flags & 1) != 0 ? 3 : 4;
    return (n & 0xFFFFFF00u) | ctx.edx;
}

// every sound source (list 0x90a8e4, sources of 0xc8 bytes from 0x90a910) given its pending dirty bits (+8, +0xc)
// into its dirty word (+0, +4), the pending ones cleared; eax the last source, -1 for none
uint32_t SndSource_CommitDirty() {
    StackDepth push_esi(4);
    uint32_t h = Call(0x000CB5E0, {0x0090A8E4});
    if (h == 0xFFFFFFFFu) return h;
    StackDepth pushes(8);  // ebx, edi
    uint32_t s = 0;
    while (h != 0xFFFFFFFFu) {
        const uint32_t cur = h;
        h = Call(0x000CB600, {0x0090A8E4, cur});
        const uint32_t i = Call(kVoiceFind, {0x0090A8E4, cur});
        s = i != 0xFFFFFFFFu ? i * 0xC8 + title_global<uint32_t>(0x0090A910) : 0;
        at<uint32_t>(s, 0) |= at<uint32_t>(s, 8);
        at<uint32_t>(s, 4) |= at<uint32_t>(s, 0xC);
        at<uint32_t>(s, 8) = 0;
        at<uint32_t>(s, 0xC) = 0;
    }
    return s;
}

// every voice (handle list 0x90a8b4) given to `fn` (when there is one) by handle; eax the smallest state (+0xd4) of
// the voices and 0, which is 0
uint32_t SndVoice_ForEach(uint32_t fn) {
    StackDepth pushes(8);  // ebp, esi
    uint32_t least = 0;
    uint32_t h = Call(0x000CB5E0, {kVoiceHandles});
    if (h == 0xFFFFFFFFu) return least;
    StackDepth more(8);  // ebx, edi
    while (h != 0xFFFFFFFFu) {
        const uint32_t cur = h;
        h = Call(0x000CB600, {kVoiceHandles, cur});
        const uint32_t i = Call(kVoiceFind, {kVoiceHandles, cur});
        const uint32_t v = i != 0xFFFFFFFFu ? i * 0xF8 + title_global<uint32_t>(kVoices) : 0;
        if (fn != 0)
            CallRegs(fn, {{&X86Context::eax, fn}, {&X86Context::ebx, v}, {&X86Context::esi, h}, {&X86Context::edi, cur},
                          {&X86Context::ebp, least}},
                     {cur});
        const uint32_t st = at<uint8_t>(v, 0xD4);
        if (least > st) least = st;
    }
    return least;
}

// a bank load request added for `file` (-1: eax -1) in the first free slot of the 12 at 0x8bd770: its handle the
// slot's next generation (a multiple of 12 above the old one, plus the slot) << 16 | 0xffff, the owner, file, offset
// and callback kept, the request number from 0x90a93c, state 1; eax the handle, -1 when no slot is free
uint32_t SndBank_AddLoadRequest(uint32_t owner, uint32_t file, uint32_t offset, uint32_t callback) {
    X86Context& ctx = *t_ctx;
    StackDepth push_edi(4);
    if (file == 0xFFFFFFFFu) return ctx.eax | file;
    StackDepth push_esi(4);
    uint32_t s = 0x008BD770, i = 0;
    for (; s < 0x008BD8F0; s += 0x20, i++)
        if (at<uint32_t>(s, 4) == 0) break;
    if (s >= 0x008BD8F0) {
        ctx.ecx = s;
        return 0xFFFFFFFFu;
    }
    const uint32_t gen = at<uint16_t>(s, 2);
    const uint32_t next = gen / 12 + 1;
    uint32_t handle = ((next * 3) << 18) & 0x7FFF0000u;
    at<uint32_t>(s, 8) = owner;
    at<uint32_t>(s, 0x10) = offset;
    handle = (handle + (i << 16)) | 0xFFFF;
    const uint32_t n = title_global<uint32_t>(0x0090A93C);
    at<uint32_t>(s, 0x14) = n;
    title_global<uint32_t>(0x0090A93C) = n + 1;
    at<uint32_t>(s, 0xC) = file;
    at<uint32_t>(s, 0) = handle;
    at<uint32_t>(s, 4) = 1;
    at<uint32_t>(s, 0x18) = 0;
    at<uint32_t>(s, 0x1C) = callback;
    ctx.ecx = s;
    ctx.edx = callback;
    return handle;
}

// the number of bits set in a 64-bit value (lo, hi), by the code's pairwise sums; eax the count
uint32_t Snd_PopCount64(uint32_t lo, uint32_t hi) {
    StackDepth pushes(8);  // esi, edi
    uint64_t v = uint64_t(hi) << 32 | lo;
    v = ((v >> 1) & 0x5555555555555555ull) + (v & 0x5555555555555555ull);
    v = ((v >> 2) & 0x3333333333333333ull) + (v & 0x3333333333333333ull);
    v = ((v >> 4) & 0x0F0F0F0F0F0F0F0Full) + (v & 0x0F0F0F0F0F0F0F0Full);
    v = ((v >> 8) & 0x00FF00FF00FF00FFull) + (v & 0x00FF00FF00FF00FFull);
    v = ((v >> 16) & 0x0000FFFF0000FFFFull) + (v & 0x0000FFFF0000FFFFull);
    t_ctx->ecx = uint32_t(v);
    return uint32_t(v >> 32) + uint32_t(v);
}

// a volume group by name (0 for no name): one of the groups at 0x8bd8f0 (0x128 bytes each, their count 0x8beb70, the
// name +0x108, compared on 32 characters), or a new one (no ids +0, +4, both volumes 1.0 +8 +0xc) while there are
// fewer than 15; 0 when they are full
uint32_t SndGroup_FindByName(uint32_t name) {
    X86Context& ctx = *t_ctx;
    StackDepth push_ebx(4);
    if (name == 0) return 0;
    StackDepth pushes(8);  // esi, edi
    int32_t n = int32_t(title_global<uint32_t>(0x008BEB70));
    for (int32_t i = 0; i < n; i++) {
        const uint32_t grp = 0x008BD8F0 + uint32_t(i) * 0x128;
        if (Call(0x001F1486, {name, grp + 0x108, 0x20}) == 0) return grp;
        n = int32_t(title_global<uint32_t>(0x008BEB70));
    }
    if (n == 0x0F) return 0;
    const uint32_t grp = uint32_t(n) * 0x128 + 0x008BD8F0;
    ctx.xmm[0].u[0] = title_global<uint32_t>(0x0083EB20);
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    title_global<uint32_t>(0x008BEB70) = uint32_t(n + 1);
    at<uint32_t>(grp, 0) = 0xFFFFFFFFu;
    at<uint32_t>(grp, 4) = 0xFFFFFFFFu;
    at<uint32_t>(grp, 8) = ctx.xmm[0].u[0];
    at<uint32_t>(grp, 0xC) = ctx.xmm[0].u[0];
    Call(0x001EED80, {grp + 0x108, name, 0x20});
    return grp;
}

// all channels (ebx, 0x200 of 0x30 bytes) stopped (S_StopChannel), the music handle (at 0x95f4cc) stopped and its
// fade (+0x14, +0x18, +0x1c 2) reset, then the channels updated (S_UpdateChannels)
uint32_t S_StopAllSounds(uint32_t channels) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // esi, edi
    uint32_t eax = ctx.eax;
    uint32_t ch = channels;
    for (uint32_t n = 0x200; n != 0; n--, ch += 0x30)
        eax = CallRegs(0x002C3400, {{&X86Context::eax, eax}, {&X86Context::esi, n}, {&X86Context::edi, ch}}, {});
    uint32_t music = title_global<uint32_t>(0x0095F4CC);
    const uint32_t ptr = music;
    const uint32_t h = at<uint32_t>(ptr, 0);
    const uint32_t slot = h & 0xFFF;
    eax = slot;
    if (int32_t(slot) < 0x200 && h >> 12 == title_global<uint32_t>(slot * 8 + 0x00962864)) {
        const uint32_t ent = title_global<uint32_t>(slot * 8 + 0x00962860);
        eax = ent;
        if (ent != 0) {
            eax = CallRegs(0x002C3400,
                           {{&X86Context::eax, slot}, {&X86Context::ecx, h >> 12},
                            {&X86Context::edx, title_global<uint32_t>(slot * 8 + 0x00962864)}, {&X86Context::esi, ptr},
                            {&X86Context::edi, ent}},
                           {});
            music = title_global<uint32_t>(0x0095F4CC);
            at<uint32_t>(ptr, 0) = 0;
        }
    }
    ctx.xmm[0].u[0] = ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<uint32_t>(music, 0x1C) = 2;
    at<uint32_t>(music, 0x14) = 0;
    at<uint32_t>(music, 0x18) = 0;
    return CallRegs(0x002C8C20, {{&X86Context::eax, eax}, {&X86Context::edx, music}, {&X86Context::esi, ptr}}, {channels});
}

// the level's sounds freed (eax the sound state): all sounds stopped, its bank (+0x6014) freed, the arena emptied, its
// buffer (+0x6000) freed, and every channel's (+0x20 handle in the 0x540 pool at 0x97a968) object given its +0x2c
// (0x2b75c0, esi the object); eax as the code leaves it
uint32_t S_FreeLevelSounds(uint32_t state) {
    StackDepth pushes(12);  // ebx, esi, edi
    uint32_t eax = CallRegs(0x002C8D60, {{&X86Context::eax, state}, {&X86Context::ebx, state}}, {});
    if (at<uint32_t>(state, 0x6014) != 0xFFFFFFFFu) Call(0x000C5CA0, {at<uint32_t>(state, 0x6014)});
    Call(0x000C36E0, {});
    Call(0x000428D0, {at<uint32_t>(state, 0x6000)});
    at<uint32_t>(state, 0x6000) = 0;
    uint32_t p = state + 0x602C;
    for (uint32_t n = 0x200; n != 0; n--) {
        const uint32_t h = at<uint32_t>(p - 0x3C, 0);
        p -= 0x30;
        eax = h & 0xFFF;
        if (int32_t(eax) >= 0x540) continue;
        const uint32_t gen = title_global<uint32_t>(eax * 8 + 0x0097A96C);
        if (h >> 12 != gen) continue;
        eax = title_global<uint32_t>(eax * 8 + 0x0097A968);
        if (eax == 0) continue;
        const uint32_t arg = at<uint32_t>(p, 0);
        if (arg == 0) continue;
        eax = CallRegs(0x002B75C0,
                       {{&X86Context::eax, eax}, {&X86Context::ecx, arg}, {&X86Context::edx, gen}, {&X86Context::ebx, n},
                        {&X86Context::esi, eax}, {&X86Context::edi, p}},
                       {arg});
    }
    return eax;
}

// the wave bank sets of a manager (edi: count +8, 0x84 bytes each, six states from +0x30) waited for: the notifies
// checked (0x2c8f60, stdcall) until no state is 1 or 3; eax as the code leaves it
uint32_t S_WaitForWaveBanks(uint32_t manager) {
    X86Context& ctx = *t_ctx;
    StackDepth push_esi(4);
    uint32_t esi = ctx.esi;
    for (;;) {
        const uint32_t r = CallRegs(0x002C8F60, {{&X86Context::esi, esi}, {&X86Context::edi, manager}}, {manager});
        const int32_t n = int32_t(at<uint32_t>(manager, 8));
        if (n <= 0) return r;
        bool done = true;
        uint32_t p = manager + 0x34;
        for (int32_t i = 0; i < n; i++, p += 0x84)
            for (uint32_t j = 0; j < 6; j++) {
                const uint32_t s = at<uint32_t>(p - 4 + j * 4, 0);
                if (s == 1 || s == 3) done = false;
            }
        esi = 0;
        if (done) return p;
    }
}

// a sound handle stopped (S_StopChannel) when it is live: its slot (low 12 bits, below 0x200) has the handle's
// generation (0x962864) and a channel (0x962860); eax the slot, or S_StopChannel's result
uint32_t StopHandleIfLive(uint32_t h, uint32_t esi_gen, uint32_t ptr) {
    const uint32_t slot = h & 0xFFF;
    if (int32_t(slot) >= 0x200) return slot;
    const uint32_t gen = title_global<uint32_t>(slot * 8 + 0x00962864);
    if (h >> 12 != gen) return slot;
    const uint32_t ent = title_global<uint32_t>(slot * 8 + 0x00962860);
    if (ent == 0) return slot;
    return CallRegs(0x002C3400,
                    {{&X86Context::eax, slot}, {&X86Context::ecx, h >> 12}, {&X86Context::edx, gen},
                     {&X86Context::esi, esi_gen ? gen : ptr}, {&X86Context::edi, ent}},
                    {});
}

// the two crossfade handles (eax: +0, +4) stopped when live; eax as the code leaves it
uint32_t S_StopCrossfadeChannels(uint32_t pair) {
    StackDepth pushes(8);  // esi, edi
    StopHandleIfLive(at<uint32_t>(pair, 0), 0, pair);
    return StopHandleIfLive(at<uint32_t>(pair, 4), 1, pair);
}

// a free channel (its voice +0 -1) of the 0x200 at `channels` (ecx) given a new sound handle (+0x24, from the pool at
// 0x962820 by 0x1ee70; the old one given back first, the pool's entry pointed at the channel); eax its index, -1 when
// none is free
uint32_t S_AllocChannelHandle(uint32_t channels) {
    X86Context& ctx = *t_ctx;
    const uint32_t local = ctx.esp - 4;
    kernel::W32(local, channels);
    StackDepth pushes(8);  // ecx, edi
    uint32_t i = 0, ch = channels;
    for (; i < 0x200; i++, ch += 0x30)
        if (at<uint32_t>(ch, 0) == 0xFFFFFFFFu) break;
    if (i == 0x200) return 0xFFFFFFFFu;
    StackDepth more(8);  // ebx, esi
    const uint32_t old = at<uint32_t>(ch, 0x24);
    if (old != 0) {
        const uint32_t slot = old & 0xFFF;
        if (int32_t(slot) < 0x200 && title_global<uint32_t>(slot * 8 + 0x00962864) == old >> 12) {
            title_global<uint32_t>((uint32_t(int32_t(slot) >> 5)) * 4 + 0x00962820) |= 1u << (slot & 0x1F);
            title_global<uint32_t>(slot * 8 + 0x00962864) += 1;
            title_global<uint32_t>(slot * 8 + 0x00962860) = 0;
        }
    }
    const uint32_t p = CallRegs(0x0001EE70,
                                {{&X86Context::eax, 0x00962820}, {&X86Context::ebx, local}, {&X86Context::esi, ch},
                                 {&X86Context::edi, i}},
                                {});
    const uint32_t h = at<uint32_t>(p, 0);
    at<uint32_t>(ch, 0x24) = h;
    if (int32_t(h & 0xFFF) < 0x200) title_global<uint32_t>((h & 0xFFF) * 8 + 0x00962860) = ch;
    return i;
}

// the sound memory's block table (0x91f548, 64 sizes, bit 31 freed) tidied: freed blocks dropped from the top of the
// low stack (0x8bed08, last used index) and the bottom of the high stack (0x8bed04, first used index); `low` gets the
// low blocks' total, `high` the memory size less the high blocks; eax (and 0x91f650) the space between
uint32_t SndMem_Compact(uint32_t low, uint32_t high) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(12);  // ebx, esi, edi
    const uint32_t T = 0x0091F548;
    int32_t top = int32_t(title_global<uint32_t>(0x008BED08));
    uint32_t free_end = title_global<uint32_t>(0x0091F64C);
    uint32_t used = 0;
    while (top >= 0 && (at<uint32_t>(T + uint32_t(top) * 4, 0) & 0x80000000u) != 0) {
        top--;
        at<uint32_t>(T + uint32_t(top) * 4, 4) = 0;
    }
    title_global<uint32_t>(0x008BED08) = uint32_t(top);
    for (int32_t i = top; i >= 0; i--) used += at<uint32_t>(T + uint32_t(i) * 4, 0) & 0x7FFFFFFFu;
    int32_t bottom = int32_t(title_global<uint32_t>(0x008BED04));
    while (bottom < 0x40 && (at<uint32_t>(T + uint32_t(bottom) * 4, 0) & 0x80000000u) != 0) {
        at<uint32_t>(T + uint32_t(bottom) * 4, 0) = 0;
        bottom++;
    }
    title_global<uint32_t>(0x008BED04) = uint32_t(bottom);
    for (int32_t i = bottom; i < 0x40; i++) free_end -= at<uint32_t>(T + uint32_t(i) * 4, 0) & 0x7FFFFFFFu;
    if (low != 0) at<uint32_t>(low, 0) = used;
    if (high != 0) at<uint32_t>(high, 0) = free_end;
    ctx.edx = used;
    const uint32_t space = free_end - used;
    ctx.ecx = space;
    title_global<uint32_t>(0x0091F650) = space;
    return space;
}

// a sound's id by name (0: -1) in any loaded bank (the 12 requests at 0x8bd770, state 3, binary search as
// SndBank_FindSound with the key in a local): the request's handle's high half with the index
uint32_t S_FindSoundByHash(uint32_t name) {
    X86Context& ctx = *t_ctx;
    const uint32_t E = ctx.esp;
    StackDepth locals(0x2C);  // the key, ebx
    if (name == 0) return 0xFFFFFFFFu;
    StackDepth pushes(12);  // ebp, edi, esi
    for (uint32_t n = 0; n < 12; n++) {
        const uint32_t req = 0x008BD770 + n * 0x20;
        if (at<uint32_t>(req, 4) != 3) continue;
        const uint32_t bank = at<uint32_t>(req, 0x18);
        kernel::W32(E - 0x28, name);
        const uint32_t found =
            Call(0x001F123F, {E - 0x28, at<uint32_t>(bank, 0x44), at<uint32_t>(bank, 0x40), 0x28, 0x000C5790});
        if (found == 0) continue;
        const uint32_t idx = uint32_t(int32_t(found - at<uint32_t>(bank, 0x44)) / 40);
        if (idx == 0xFFFFFFFFu) continue;
        return (at<uint32_t>(req, 0) & 0xFFFF0000u) | idx;
    }
    return 0xFFFFFFFFu;
}

// `size` bytes of sound memory (whole 0x240-byte blocks) taken from the high end (flags bit 0) or the low end of the
// block table (SndMem_Compact first, its high figure written over the size argument); eax the address, 0 when there
// is no room or no table slot
uint32_t SndMem_Alloc(uint32_t flags, uint32_t size) {
    X86Context& ctx = *t_ctx;
    const uint32_t E = ctx.esp;
    const uint32_t q = uint32_t(int32_t(size + 0x23F) / 0x240);
    const uint32_t bytes = (q * 9) << 6;
    StackDepth pushes(8);  // ecx (the low figure), esi
    const uint32_t space = Call(0x000C8180, {E - 4, E + 8});
    if (space < bytes) return 0;
    const uint32_t next = title_global<uint32_t>(0x008BED08) + 1;
    const uint32_t bottom = title_global<uint32_t>(0x008BED04);
    if (int32_t(next) >= int32_t(bottom)) return 0;
    StackDepth push_edi(4);
    uint32_t addr;
    if (flags & 1) {
        const uint32_t i = bottom - 1;
        title_global<uint32_t>(0x008BED04) = i;
        title_global<uint32_t>(i * 4 + 0x0091F548) = bytes;
        addr = title_global<uint32_t>(0x0091F648) - bytes + kernel::R32(E + 8);
    } else {
        title_global<uint32_t>(0x008BED08) = next;
        title_global<uint32_t>(next * 4 + 0x0091F548) = bytes;
        addr = title_global<uint32_t>(0x0091F648) + kernel::R32(E - 4);
    }
    Call(0x000C8180, {0, 0});
    return addr;
}

// whether the wave bank set named by `key` (8 words) of a manager (eax: count +8, 0x84-byte sets from +0xc, the key
// first, six states from +0x24) is loaded: al 0 when its states hold a 1 or 3, else 1 (also for no such set); the
// other bytes of eax as the code leaves them. stdcall
uint32_t SndBankList_IsLoaded(uint32_t manager, uint32_t key) {
    StackDepth pushes(16);  // ebx, ebp, esi, edi
    const int32_t n = int32_t(at<uint32_t>(manager, 8));
    uint32_t eax = manager;
    for (int32_t i = 0; i < n; i++) {
        const uint32_t set = manager + 0xC + uint32_t(i) * 0x84;
        eax = key;
        uint32_t j = 0;
        for (; j < 8; j++, eax += 4)
            if (at<uint32_t>(set + j * 4, 0) != at<uint32_t>(key + j * 4, 0)) break;
        if (j < 8) continue;
        for (uint32_t s = 0; s < 6; s++) {
            const uint32_t v = at<uint32_t>(set + 0x24 + s * 4, 0);
            if (s < 5) eax = v;
            if (v == 1 || v == 3) return eax & 0xFFFFFF00u;
        }
        return (eax & 0xFFFFFF00u) | 1;
    }
    return (eax & 0xFFFFFF00u) | 1;
}

// a channel (edi) stopped: its voice (+0, -1 for none) released (its handle +0x24 given back to 0x962820, 0xc4140,
// SndVoice_Free), its owner's (+0x20, a handle in the 0x540 pool at 0x97a968) pending sound event (+0x3c4, for this
// alias's name hash +0x3c8) and the channel's own (+0x2c) sent (0x2b75c0), and the channel reset (no alias, volumes
// 1.0, +0x14 and +0x18 from 0x83ec30 and 0x83edb0, flag +9 set). eax as the code leaves it, xmm0 1.0
uint32_t S_StopChannel(uint32_t ch) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // ebx, esi
    uint32_t eax = at<uint32_t>(ch, 0);
    if (eax != 0xFFFFFFFFu) {
        Call(0x000C5970, {at<uint32_t>(ch, 4)});
        CallRegs(0x0001EEE0, {{&X86Context::ebx, 0}, {&X86Context::esi, 0x00962820}, {&X86Context::edi, ch}},
                 {at<uint32_t>(ch, 0x24)});
        at<uint32_t>(ch, 0x24) = 0;
        Call(0x000C4140, {at<uint32_t>(ch, 0)});
        {
            StackDepth arg(4);
            eax = Call(0x000C3F50, {at<uint32_t>(ch, 0)});
        }
        at<uint32_t>(ch, 0) = 0xFFFFFFFFu;
    }
    const uint32_t h = at<uint32_t>(ch, 0x20);
    const uint32_t slot = h & 0xFFF;
    eax = slot;
    if (int32_t(slot) < 0x540 && h >> 12 == title_global<uint32_t>(slot * 8 + 0x0097A96C)) {
        const uint32_t owner = title_global<uint32_t>(slot * 8 + 0x0097A968);
        if (owner != 0) {
            const uint32_t name = Call(0x000C5970, {at<uint32_t>(ch, 4)});
            const uint32_t hash = CallRegs(0x00292FE0,
                                           {{&X86Context::edx, name}, {&X86Context::ebx, 0}, {&X86Context::esi, owner},
                                            {&X86Context::edi, ch}},
                                           {});
            eax = hash;
            const uint32_t ev = at<uint32_t>(owner, 0x3C4);
            if (ev != 0 && at<uint32_t>(owner, 0x3C8) == hash) {
                CallRegs(0x002B75C0, {{&X86Context::eax, hash}, {&X86Context::ecx, ev}, {&X86Context::ebx, 0},
                                      {&X86Context::esi, owner}, {&X86Context::edi, ch}},
                         {ev});
                at<uint32_t>(owner, 0x3C4) = 0;
                at<uint32_t>(owner, 0x3C8) = 0;
            }
            eax = at<uint32_t>(ch, 0x2C);
            if (eax != 0)
                eax = CallRegs(0x002B75C0, {{&X86Context::eax, eax}, {&X86Context::ecx, eax}, {&X86Context::ebx, 0},
                                            {&X86Context::esi, owner}, {&X86Context::edi, ch}},
                               {eax});
        }
    }
    ctx.xmm[0].u[0] = title_global<uint32_t>(0x0083EB20);
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<uint32_t>(ch, 0x14) = title_global<uint32_t>(0x0083EC30);
    at<uint8_t>(ch, 8) = 0;
    at<uint32_t>(ch, 0x2C) = 0;
    at<uint32_t>(ch, 0x28) = 0;
    at<uint32_t>(ch, 0) = 0xFFFFFFFFu;
    at<uint32_t>(ch, 4) = 0xFFFFFFFFu;
    at<uint8_t>(ch, 9) = 1;
    at<uint32_t>(ch, 0xC) = ctx.xmm[0].u[0];
    at<uint32_t>(ch, 0x10) = ctx.xmm[0].u[0];
    at<uint32_t>(ch, 0x18) = title_global<uint32_t>(0x0083EDB0);
    at<uint32_t>(ch, 0x1C) = ctx.xmm[0].u[0];
    return eax;
}

// the wave bank set named by `key` (8 words) of a manager (edi) unloaded: each of its six banks that is loaded
// (state 2, +0x24) freed (SndBank_Free of +0x6c, its file +0x54 closed by 0xcac90) and marked 3, and unless `async`
// waited for (0x2c8f60) while SndBank_IsLoading says so; the manager's flag (+4) set when a bank was not loaded or no
// set matched. eax as the code leaves it; stdcall
uint32_t S_UnloadSoundBank(uint32_t manager, uint32_t key, uint32_t async) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(12);  // ebx, ebp, esi
    uint32_t eax = at<uint32_t>(manager, 8);
    for (int32_t i = 0; i < int32_t(eax); i++) {
        const uint32_t set = manager + 0xC + uint32_t(i) * 0x84;
        uint32_t j = 0;
        for (; j < 8; j++)
            if (at<uint32_t>(set + j * 4, 0) != at<uint32_t>(key + j * 4, 0)) break;
        if (j < 8) {
            eax = at<uint32_t>(manager, 8);
            continue;
        }
        eax = key + 32;
        for (uint32_t b = 0; b < 6; b++) {
            const uint32_t p = set + 0x54 + b * 4;
            if (at<uint32_t>(p - 0x30, 0) != 2) {
                at<uint8_t>(manager, 4) = 1;
                continue;
            }
            {
                StackDepth arg(4);
                kernel::W32(ctx.esp, at<uint32_t>(p + 0x18, 0));
                Call(0x000C5CA0, {});
            }
            eax = Call(0x000CAC90, {at<uint32_t>(p, 0), kernel::R32(ctx.esp - 4)});
            at<uint32_t>(p - 0x30, 0) = 3;
            at<uint32_t>(p, 0) = 0xFFFFFFFFu;
            if ((async & 0xFF) != 0) continue;
            eax = Call(0x000C5C20, {at<uint32_t>(p + 0x18, 0)});
            while (int32_t(eax) >= 0) {
                CallRegs(0x002C8F60, {{&X86Context::ebp, 6 - b}, {&X86Context::esi, p}, {&X86Context::edi, manager}},
                         {manager});
                eax = Call(0x000C5C20, {at<uint32_t>(p + 0x18, 0)});
            }
        }
        return eax;
    }
    at<uint8_t>(manager, 4) = 1;
    return eax;
}

// the channels (0x200 at `channels`, stdcall) updated after the sound system (0xc3700): with no solo owner (0x8ddA84
// -1) a channel marked to start (+9) whose voice is not playing (states 2-5) and not paused (+8) is stopped; one whose
// voice plays or is paused has its parameters applied again (0x2c31a0, eax), and one whose voice stopped is stopped.
// With a solo owner, only that owner's (+0x20) channels are kept and updated, the others stopped. eax as the code
// leaves it
uint32_t S_UpdateChannels(uint32_t channels) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // esi, edi
    uint32_t eax = Call(0x000C3700, {});
    auto playing = [](uint32_t s) { return s == 4 || s == 2 || s == 3 || s == 5; };
    auto stop = [&](uint32_t ch, uint32_t n) {
        return CallRegs(0x002C3400, {{&X86Context::eax, eax}, {&X86Context::esi, n}, {&X86Context::edi, ch}}, {});
    };
    auto reapply = [&](uint32_t ch, uint32_t n) {
        return CallRegs(0x002C31A0, {{&X86Context::eax, ch}, {&X86Context::esi, n}, {&X86Context::edi, ch}}, {});
    };
    uint32_t ch = channels;
    for (uint32_t n = 0x200; n != 0; n--, ch += 0x30) {
        const uint32_t solo = title_global<uint32_t>(0x008DDA84);
        eax = solo;
        if (solo != 0xFFFFFFFFu) {
            if (at<uint32_t>(ch, 0x20) == solo) {
                eax = at<uint32_t>(ch, 0);
                if (eax == 0xFFFFFFFFu) continue;
                ctx.ecx = (ctx.ecx & 0xFFFFFF00u) | at<uint8_t>(ch, 8);
                bool keep = at<uint8_t>(ch, 8) != 0;
                if (!keep) {
                    eax = Call(kVoiceState, {eax});
                    keep = playing(eax);
                }
                if (keep) {
                    eax = reapply(ch, n);
                    continue;
                }
            }
            if (at<uint32_t>(ch, 0) != 0xFFFFFFFFu) eax = stop(ch, n);
            continue;
        }
        eax = (eax & 0xFFFFFF00u) | at<uint8_t>(ch, 9);
        if (at<uint8_t>(ch, 9) != 0) {
            eax = at<uint32_t>(ch, 0);
            if (eax == 0xFFFFFFFFu) continue;
            if (at<uint8_t>(ch, 8) == 0) {
                eax = Call(kVoiceState, {eax});
                if (!playing(eax)) eax = stop(ch, n);
            }
        }
        eax = at<uint32_t>(ch, 0);
        if (eax == 0xFFFFFFFFu) continue;
        bool keep = at<uint8_t>(ch, 8) != 0;
        if (!keep) {
            eax = Call(kVoiceState, {eax});
            keep = playing(eax);
        }
        if (keep) eax = reapply(ch, n);
        eax = at<uint32_t>(ch, 0);
        if (eax == 0xFFFFFFFFu || at<uint8_t>(ch, 8) != 0) continue;
        eax = Call(kVoiceState, {eax});
        if (playing(eax)) continue;
        eax = stop(ch, n);
    }
    return eax;
}

// a wave bank manager's (stdcall) notifies: the file pump (0xca690) and the sound system (0xc3700) run, the pending
// "loaded" (+4) and "unloaded" (+5) events sent to the listener (0x95f534 +8, by name hash, 0x2b75c0) and cleared, then
// each bank (+0x78 of each 0x84-byte set, six) polled (SndBank_IsLoading): a loading one (state +0x30 1) becomes
// loaded (2) or, on failure, is cleared and its file closed; an unloading one (3) is cleared once gone; each sends its
// event. eax the number of sets
uint32_t S_CheckWaveBankNotifies(uint32_t manager) {
    X86Context& ctx = *t_ctx;
    const uint32_t E = ctx.esp;
    StackDepth pushes(16);  // locals, esi, edi
    Call(0x000CA690, {});
    Call(0x000C3700, {});
    auto notify = [&](uint32_t name) {
        const uint32_t listener = at<uint32_t>(title_global<uint32_t>(0x0095F534), 8);
        if (listener == 0) return;
        const uint32_t h = CallRegs(0x00292FE0, {{&X86Context::edx, name}, {&X86Context::esi, listener}}, {});
        CallRegs(0x002B75C0, {{&X86Context::eax, h}, {&X86Context::edx, name}, {&X86Context::esi, listener}}, {h});
    };
    if (at<uint8_t>(manager, 4) != 0) notify(0x00837560);
    if (at<uint8_t>(manager, 5) != 0) notify(0x00837570);
    const uint32_t n = at<uint32_t>(manager, 8);
    at<uint8_t>(manager, 4) = 0;
    at<uint8_t>(manager, 5) = 0;
    kernel::W32(E - 8, 0);
    if (int32_t(n) <= 0) return n;
    StackDepth more(8);  // ebx, ebp
    uint32_t i = 0;
    uint32_t set = manager + 0x30;
    do {
        kernel::W32(E - 4, set);
        for (uint32_t j = 0; j < 6; j++) {
            const uint32_t p = set + j * 4;
            const uint32_t bank = at<uint32_t>(p, 0x48);
            if (bank == 0xFFFFFFFFu) continue;
            const uint32_t r = Call(0x000C5C20, {bank});
            const uint32_t st = at<uint32_t>(p, 0);
            if (st == 1) {
                if (r == 0) {
                    at<uint32_t>(p, 0) = 2;
                    notify(0x00837570);
                } else if (r == 0xFFFFFFFFu) {
                    at<uint32_t>(p, 0) = 0;
                    Call(0x000CAC90, {at<uint32_t>(p, 0x30)});
                    at<uint32_t>(p, 0x30) = 0xFFFFFFFFu;
                    at<uint32_t>(p, 0x48) = 0xFFFFFFFFu;
                    notify(0x00837570);
                }
            } else if (st == 3 && r == 0xFFFFFFFFu) {
                at<uint32_t>(p, 0) = 0;
                at<uint32_t>(p, 0x48) = 0xFFFFFFFFu;
                notify(0x00837560);
            }
        }
        i++;
        set += 0x84;
        kernel::W32(E - 8, i);
    } while (int32_t(i) < int32_t(at<uint32_t>(manager, 8)));
    kernel::W32(E - 4, set);
    return i;
}

// one handle of a sound reference given its volume: the handle's (at ref+`h_off`) live channel's alias parameter 0
// (SndVoice_GetParam, default 1.0, on the x87 stack) times the scale (+`scale_off`) times the volume (+8), as a
// float in the caller's local; the channel's voice given its base volume (+0x1c) times that as parameter 0 and the
// channel's volume (+0x10) set to it. eax as the code leaves it
uint32_t SetHandleVolumePart(uint32_t ref, uint32_t h_off, uint32_t scale_off, uint32_t local) {
    X86Context& ctx = *t_ctx;
    uint32_t h = at<uint32_t>(ref, h_off);
    const uint32_t slot = h & 0xFFF;
    if (int32_t(slot) >= 0x200 || h >> 12 != title_global<uint32_t>(slot * 8 + 0x00962864) ||
        title_global<uint32_t>(slot * 8 + 0x00962860) == 0)
        return slot;
    const uint32_t ent = title_global<uint32_t>(slot * 8 + 0x00962860);
    Call(0x000C59B0, {at<uint32_t>(ent, 4), 0, 0x3F800000});
    double v = X87_ST(0);
    v = X87(v * double(at<float>(ref, scale_off)));
    v = X87(v * double(at<float>(ref, 8)));
    x87_pop(ctx);
    const float vol = float(v);
    kernel::W32(local, Bits(vol));
    h = at<uint32_t>(ref, h_off);
    const uint32_t s2 = h & 0xFFF;
    uint32_t ch = 0;
    if (int32_t(s2) < 0x200 && h >> 12 == title_global<uint32_t>(s2 * 8 + 0x00962864))
        ch = title_global<uint32_t>(s2 * 8 + 0x00962860);
    const uint32_t voice = at<uint32_t>(ch, 0);
    if (voice == 0xFFFFFFFFu) return voice;
    float x = at<float>(ch, 0x1C);
    x = x * vol;
    const uint32_t r = Call(0x000C44F0, {voice, 0, Bits(x)});
    ctx.xmm[0].u[0] = kernel::R32(local);
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<uint32_t>(ch, 0x10) = ctx.xmm[0].u[0];
    return r;
}

// a sound reference's (eax: two handles +0, +4 with scales +0xc, +0x10) volume (xmm0, kept +8) given to both its
// channels. eax as the code leaves it
uint32_t S_SetHandleVolume(uint32_t ref) {
    X86Context& ctx = *t_ctx;
    const uint32_t local = ctx.esp - 4;
    StackDepth pushes(12);  // ecx, esi, edi
    at<uint32_t>(ref, 8) = ctx.xmm[0].u[0];
    SetHandleVolumePart(ref, 0, 0xC, local);
    return SetHandleVolumePart(ref, 4, 0x10, local);
}

// the music (a sound reference in eax) started by name, unless music is off (0x96d968): the old music stopped, the
// name played as a local alias on the music channels (0x95f4c4; S_PlaySoundAlias, two default vectors in locals of an
// aligned ebp frame) into the reference, and its volume applied (SoundHandle_Resolve, the alias's parameter 0 times
// +0xc and +8, through a local). eax as the code leaves it; stdcall
uint32_t Music_Play(uint32_t ref, uint32_t name) {
    X86Context& ctx = *t_ctx;
    const uint32_t E = ctx.esp;
    const uint32_t saved_ebp = ctx.ebp;
    const uint32_t F = E - 4;
    kernel::W32(F, saved_ebp);
    ctx.ebp = F;
    const uint32_t L = (F & ~15u) - 0x24;
    ctx.esp = L - 12;  // ebx, esi, edi
    auto done = [&](uint32_t eax) {
        ctx.esp = E;
        ctx.ebp = saved_ebp;
        return eax;
    };
    uint32_t eax = title_global<uint32_t>(0x0096D968);
    if (eax != 0) return done(eax);
    if (name == 0) return done(0);
    {
        const uint32_t h = at<uint32_t>(ref, 0);
        const uint32_t slot = h & 0xFFF;
        if (int32_t(slot) < 0x200 && h >> 12 == title_global<uint32_t>(slot * 8 + 0x00962864)) {
            const uint32_t ent = title_global<uint32_t>(slot * 8 + 0x00962860);
            if (ent != 0)
                CallRegs(0x002C8BC0, {{&X86Context::eax, slot}, {&X86Context::ecx, ent}, {&X86Context::edx, h >> 12},
                                      {&X86Context::esi, ref}},
                         {});
        }
    }
    for (uint32_t i = 0; i < 16; i += 4) {
        kernel::W32(L + 4 + i, title_global<uint32_t>(0x0082E110 + i));
        kernel::W32(L + 0x14 + i, title_global<uint32_t>(0x0082E290 + i));
    }
    const uint32_t channels = title_global<uint32_t>(0x0095F4C4);
    const uint32_t id = Call(0x000C5810, {name});
    uint32_t h = 0;
    if (id != 0xFFFFFFFFu) {
        CallRegs(0x002C30A0,
                 {{&X86Context::eax, id}, {&X86Context::ecx, channels}, {&X86Context::ebx, channels},
                  {&X86Context::esi, ref}, {&X86Context::edi, 0}},
                 {L, 0, 1, 0, L + 0x14, L + 4, 0xBF800000, 0xBF800000, 0xBF800000, 0xBF800000});
        h = kernel::R32(L);
    }
    at<uint32_t>(ref, 0) = h;
    const uint32_t slot = h & 0xFFF;
    eax = slot;
    if (int32_t(slot) >= 0x200 || h >> 12 != title_global<uint32_t>(slot * 8 + 0x00962864) ||
        title_global<uint32_t>(slot * 8 + 0x00962860) == 0)
        return done(eax);
    const uint32_t ent = CallEax(0x00013890, ref, {});
    Call(0x000C59B0, {at<uint32_t>(ent, 4), 0, 0x3F800000});
    double v = X87_ST(0);
    v = X87(v * double(at<float>(ref, 0xC)));
    v = X87(v * double(at<float>(ref, 8)));
    x87_pop(ctx);
    const float vol = float(v);
    kernel::W32(L, Bits(vol));
    const uint32_t ch = CallEax(0x00013890, ref, {});
    const uint32_t voice = at<uint32_t>(ch, 0);
    if (voice == 0xFFFFFFFFu) return done(voice);
    float x = at<float>(ch, 0x1C);
    x = x * vol;
    eax = Call(0x000C44F0, {voice, 0, Bits(x)});
    ctx.xmm[0].u[0] = kernel::R32(L);
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<uint32_t>(ch, 0x10) = ctx.xmm[0].u[0];
    return done(eax);
}

// a sound menu's (eax) volume slider updated: the volume (+0x40, 0..50) as a fraction (times 0x830670, clamped to
// 0..1 for the slider; the knob's quad (slider +0x3c, its +0x20 -> quad) moved along the track by the slider's
// length (+0x34), its corners (0x5df30) and texture coordinates (0x5df60) set the way round the track runs; then the
// music volume (S_SetHandleVolume on 0x95f4cc, unclamped), the game's music level (0x95f4c4 +0x6018, clamped) and
// the master volume (S_SetMasterVolume, 1 - (1 - level)^2). eax as S_SetMasterVolume leaves it
uint32_t SoundMenu_UpdateSliders(uint32_t menu) {
    X86Context& ctx = *t_ctx;
    const uint32_t E = ctx.esp;
    StackDepth locals(0x28);
    const float one = g(0x0083EB20);
    float v = float(int32_t(at<uint32_t>(menu, 0x40)));
    v = v * g(0x00830670);
    float vc = v;
    if (0.0f > v) vc = 0.0f;
    else if (v > one) vc = one;
    kernel::W32(E - 0x24, Bits(v));
    const uint32_t slider = at<uint32_t>(menu, 0x3C);
    const float len = at<float>(slider, 0x34);
    const uint32_t Q = at<uint32_t>(at<uint32_t>(slider, 0x20), 0);
    bool flip;
    {
    StackDepth pushes(16);  // ebx, ebp, esi, edi
    float k = vc;
    if (vc > one) k = g(0x0083EBA8) - vc;
    kernel::W32(E - 0x28, Bits(k));
    auto q = [&](uint32_t off) { return at<float>(Q, off); };
    float pos = q(0x24) - q(0);
    const float q40 = q(0x40), q48 = q(0x48), q44 = q(0x44), q80 = q(0x80), q5c = q(0x5C);
    pos = pos * len;
    pos = pos * k;
    pos = pos + q40;
    auto W = [&](uint32_t off, float f) { kernel::W32(E - off, Bits(f)); };
    W(0x10, q40);
    W(4, pos);
    W(0x20, q44);
    W(0x14, q80);
    float d;
    if (q48 < q5c || q48 != q48 || q5c != q5c) {
        d = q5c - q48;
        flip = g(0x0083EB4C) > d;
    } else {
        d = q48 - q5c;
        flip = g(0x0083EB4C) > d;
    }
    if (flip) {
        W(0xC, q40);
        W(8, pos);
        W(0x18, q44);
        W(0x1C, q80);
    } else {
        W(0xC, pos);
        W(8, q40);
        W(0x18, q80);
        W(0x1C, q44);
    }
    for (uint32_t i = 0; i < 4; i++)
        Call(0x0005DF30, {Q + 0x40, i, kernel::R32(E - 0x10 + i * 4), kernel::R32(E - 0x20 + i * 4)});
    const float r48 = q(0x48), r4c = q(0x4C), r88 = q(0x88);
    float kk = k + r48;
    W(0x20, r48);
    W(0x14, kk);
    W(0x10, r4c);
    W(4, r88);
    if (flip) {
        W(0x1C, r48);
        W(0x18, kk);
        W(8, r4c);
        W(0xC, r88);
    } else {
        W(0x1C, kk);
        W(0x18, r48);
        W(8, r88);
        W(0xC, r4c);
    }
    for (uint32_t i = 0; i < 4; i++)
        Call(0x0005DF60, {Q + 0x40, i, kernel::R32(E - 0x20 + i * 4), kernel::R32(E - 0x10 + i * 4)});
    ctx.xmm[0].u[0] = kernel::R32(E - 0x24);
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    CallRegs(0x002BD140, {{&X86Context::eax, title_global<uint32_t>(0x0095F4CC)}, {&X86Context::ebp, Q + 0x40},
                          {&X86Context::edi, Q}, {&X86Context::esi, 4}, {&X86Context::ebx, flip ? 1u : 0u}},
             {});
    }
    const uint32_t music = title_global<uint32_t>(0x0095F4C4);
    float m = std::bit_cast<float>(kernel::R32(E - 0x24));
    at<float>(music, 0x6018) = m;
    if (!(0.0f < m)) at<float>(music, 0x6018) = 0.0f;
    if (!(at<float>(music, 0x6018) < one)) at<float>(music, 0x6018) = one;
    float t = one - at<float>(music, 0x6018);
    ctx.xmm[0].f[0] = t;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    float t2 = t * t;
    t = one - t2;
    return Call(0x000C6490, {Bits(t)});
}

// empty sound system stubs (a lone ret)
void SndArena_EmptyStub() {}
void SndSys_EmptyStub() {}
void Snd_Printf() {}

// the sound menu (ecx) drawn: its slider list (+0x34, esi) updated (0x310010), its title (+0x38, vtable +0x6c) set to
// the sound or the music string by the selection (+0x22 below 1), the title drawn (+0x3c), the menu's items drawn
// (0x314c30); then, unless the menu is hidden (0x95f916), the menu background (0x95f454, vtable +8) and the cursor
// (0x30fca0) drawn and the background's colour (+0x30, 0xcf100) given to the overlay (0x95f458 +0x60) queued with
// 0x5e270. eax as the code leaves it
uint32_t SoundMenu_Draw(uint32_t menu) {
    X86Context& ctx = *t_ctx;
    using R = X86Context;
    uint32_t eax = ctx.eax;  // carried through the callees that leave it
    {
        StackDepth pushes(8);  // esi, edi
        const uint32_t list = at<uint32_t>(menu, 0x34);
        if (list != 0) eax = CallRegs(0x00310010, {{&R::eax, eax}, {&R::ecx, menu}, {&R::esi, list}, {&R::edi, menu}}, {});
        const uint32_t title = at<uint32_t>(menu, 0x38);
        const uint32_t vt = at<uint32_t>(title, 0);
        uint32_t str = 0x0082C37C;
        if (int16_t(at<uint16_t>(menu, 0x22)) < 1) {
            str = 0x0082C560;
            eax = vt;
        }
        eax = CallRegs(at<uint32_t>(vt, 0x6C), {{&R::eax, eax}, {&R::ecx, title}, {&R::esi, list}, {&R::edi, menu}}, {str});
        const uint32_t t2 = at<uint32_t>(menu, 0x38);
        const uint32_t vt2 = at<uint32_t>(t2, 0);
        eax = CallRegs(at<uint32_t>(vt2, 0x3C), {{&R::eax, vt2}, {&R::ecx, t2}, {&R::esi, list}, {&R::edi, menu}}, {});
        eax = CallRegs(0x00314C30, {{&R::eax, eax}, {&R::ecx, menu}, {&R::esi, list}, {&R::edi, menu}}, {});
    }
    const uint8_t hidden = title_global<uint8_t>(0x0095F916);
    eax = (eax & ~0xFFu) | hidden;
    if (hidden != 0) return eax;
    const uint32_t bg = title_global<uint32_t>(0x0095F454);
    if (bg == 0) return eax;
    eax = CallRegs(at<uint32_t>(at<uint32_t>(bg, 0), 8), {{&R::eax, eax}, {&R::ecx, bg}}, {});
    CallEax(0x0030FCA0, eax, {});
    const uint32_t colour = CallReg(&R::ecx, title_global<uint32_t>(0x0095F454), 0x000CF100, {});
    const uint32_t ov = title_global<uint32_t>(0x0095F458);
    at<uint32_t>(ov, 0x60) = colour;
    return CallEax(0x0005E270, colour, {ov});
}

// the sound clock (0x92082c, ms) set from the system time in ms (0x1f12cb), through a 64-bit multiply and divide by
// 1000: the multiply signed, the divide not, so a time with its top bit set does not stay as it is; eax the time
uint32_t Snd_UpdateTime() {
    const uint32_t ms = Call(0x001F12CB, {});
    const uint64_t v = uint64_t(int64_t(int32_t(ms)) * 1000) / 1000;
    title_global<uint32_t>(0x0092082C) = uint32_t(v);
    t_ctx->edx = uint32_t(v >> 32);
    return uint32_t(v);
}

// the voice pools carved out of the sound arena (0x90a890 base, 0x90a894 used, 0x90a898 size): the voice and slot
// counts (0x8bd654, 0x8bd658) and two more words set from `counts` when given, then the voice handle table (12 bytes
// a voice, 0x90a8dc), the voices (0xf8, 0x90a8e0), the slot handle table (12 bytes a slot, 0x90a90c), the slots (0xc8,
// 0x90a910) and 16 bytes at 0x90a8a0, after the aligned arena start at 0x90a89c. -1 when the arena is in use already
// or (with an arena) out of room; else the arena's use (0x1f before the allocations: the reserved bytes)
uint32_t SndVoice_AllocPools(uint32_t counts) {
    if (title_global<uint32_t>(0x0090A894) != 0) return 0xFFFFFFFFu;
    uint32_t voices, slots;
    if (counts != 0) {
        voices = at<uint32_t>(counts, 0);
        title_global<uint32_t>(0x008BD654) = voices;
        slots = at<uint32_t>(counts, 4);
        title_global<uint32_t>(0x008BD658) = slots;
        title_global<uint32_t>(0x008BD65C) = at<uint32_t>(counts, 8);
        title_global<uint32_t>(0x008BD660) = at<uint32_t>(counts, 0xC);
    } else {
        slots = title_global<uint32_t>(0x008BD658);
        voices = title_global<uint32_t>(0x008BD654);
    }
    const uint32_t arena = title_global<uint32_t>(0x0090A890);
    const uint32_t aligned = (arena + 0xF) & ~0xFu;
    title_global<uint32_t>(0x0090A894) = 0x1F;
    bool ok = false;
    do {
        if (arena == 0) title_global<uint32_t>(0x0090A89C) = 1;
        else {
            const uint32_t start = title_global<uint32_t>(0x0090A898) < 0x1F ? 0 : aligned;
            title_global<uint32_t>(0x0090A89C) = start;
            if (start == 0) break;
        }
        if ((title_global<uint32_t>(0x0090A8DC) = SndArena_Alloc(8, voices * 12)) == 0) break;
        if ((title_global<uint32_t>(0x0090A8E0) = SndArena_Alloc(8, voices * 0xF8)) == 0) break;
        if ((title_global<uint32_t>(0x0090A90C) = SndArena_Alloc(8, slots * 12)) == 0) break;
        if ((title_global<uint32_t>(0x0090A910) = SndArena_Alloc(8, slots * 0xC8)) == 0) break;
        if ((title_global<uint32_t>(0x0090A8A0) = SndArena_Alloc(0x10, 0x10)) == 0) break;
        ok = true;
    } while (false);
    if (!ok && arena != 0) return 0xFFFFFFFFu;
    return title_global<uint32_t>(0x0090A894);
}

namespace {
// a sound channel handle (0x962860 table: entry, generation) still live
bool ChannelLive(uint32_t h) {
    const uint32_t slot = h & 0xFFF;
    return int32_t(slot) < 0x200 && h >> 12 == title_global<uint32_t>(slot * 8 + 0x00962864) &&
           title_global<uint32_t>(slot * 8 + 0x00962860) != 0;
}
}  // namespace

// the ambient track (`fade`, eax: handle +4, volume +8, level +0x10, target +0x14, time +0x18, state +0x1c) started
// as the alias `name` (edx) fading in over `time`: an old track still playing is set fading out (state 2), the alias
// started on the music channel (0x95f4c4, 0x2c30a0) with no origin, and its voice volume set to the alias volume
// (0xc59b0, param 0) times the track's volume and level (x87), times the voice's own scale (+0x1c, 0xc44f0). Nothing
// while ambients are off (0x96d968) or with no name. eax as the code leaves it
uint32_t S_AmbientPlay(uint32_t fade, uint32_t name, float time) {
    X86Context& ctx = *t_ctx;
    using R = X86Context;
    if (title_global<uint32_t>(0x0096D968) != 0) return title_global<uint32_t>(0x0096D968);
    if (name == 0) return 0;
    const uint32_t handle_ref = fade + 4;
    if (ChannelLive(at<uint32_t>(fade, 4))) {
        at<uint32_t>(fade, 0x1C) = 2;
        at<float>(fade, 0x14) = 0.0f;
        at<float>(fade, 0x18) = 0.0f;
    }
    // the start parameters: the out handle (in: the channel), origin (0x82e110) and velocity (0x82e290)
    GuestArray<uint32_t, 9> p({title_global<uint32_t>(0x0095F4C4), title_global<uint32_t>(0x0082E110), title_global<uint32_t>(0x0082E114),
                               title_global<uint32_t>(0x0082E118), title_global<uint32_t>(0x0082E11C), title_global<uint32_t>(0x0082E290),
                               title_global<uint32_t>(0x0082E294), title_global<uint32_t>(0x0082E298), title_global<uint32_t>(0x0082E29C)});
    const uint32_t local = p.addr();
    const uint32_t alias = Call(0x000C5810, {name});
    uint32_t h = 0;
    if (alias != 0xFFFFFFFFu) {
        CallRegs(0x002C30A0, {{&R::eax, alias}, {&R::ecx, kernel::R32(local)}, {&R::ebx, 0}},
                 {local, 0, 1, 0, local + 0x14, local + 4, 0xBF800000, 0xBF800000, 0xBF800000, 0xBF800000});
        h = kernel::R32(local);
    }
    at<uint32_t>(fade, 4) = h;
    at<float>(fade, 0x10) = 0.0f;
    at<uint32_t>(fade, 0x1C) = 1;
    at<float>(fade, 0x14) = time;
    at<float>(fade, 0x18) = 0.0f;
    if (!ChannelLive(h)) return h & 0xFFF;
    const uint32_t ch = CallEax(0x00013890, handle_ref, {});
    Call(0x000C59B0, {at<uint32_t>(ch, 4), 0, 0x3F800000});
    double v = X87_ST(0);
    v = X87(v * double(at<float>(fade, 8)));
    v = X87(v * double(at<float>(fade, 0x10)));
    x87_pop(ctx);
    const float level = float(v);
    const uint32_t ch2 = CallEax(0x00013890, handle_ref, {});
    if (at<uint32_t>(ch2, 0) == 0xFFFFFFFFu) return 0xFFFFFFFFu;
    const float vol = at<float>(ch2, 0x1C) * level;
    const uint32_t r = Call(0x000C44F0, {at<uint32_t>(ch2, 0), 0, Bits(vol)});
    at<float>(ch2, 0x10) = level;
    return r;
}
namespace {
// a crossfade track's channel (handle at fade + off) set to the alias volume (0xc59b0, param 0) times the fade's
// volume (+8) and the track's level (fade + level, x87), stored in the caller's argument slot `slot`, times the
// voice's scale (+0x1c, 0xc44f0): nothing when the handle is dead. `call` finds the channel with 0x13890 instead of
// the inline table walk. eax as the code leaves it
uint32_t CrossfadeApply(uint32_t fade, uint32_t off, uint32_t level, uint32_t slot, bool call) {
    X86Context& ctx = *t_ctx;
    const uint32_t h = at<uint32_t>(fade, off);
    if (!ChannelLive(h)) return h & 0xFFF;
    auto lookup = [&]() -> uint32_t {
        if (call) return CallEax(0x00013890, fade + off, {});
        const uint32_t hh = at<uint32_t>(fade, off);
        const uint32_t i = hh & 0xFFF;
        return int32_t(i) < 0x200 && hh >> 12 == title_global<uint32_t>(i * 8 + 0x00962864) ? title_global<uint32_t>(i * 8 + 0x00962860) : 0;
    };
    const uint32_t ch = lookup();
    Call(0x000C59B0, {at<uint32_t>(ch, 4), 0, 0x3F800000});
    double v = X87_ST(0);
    v = X87(v * double(at<float>(fade, 8)));
    v = X87(v * double(at<float>(fade, level)));
    x87_pop(ctx);
    const float vol = float(v);
    kernel::W32(slot, Bits(vol));
    const uint32_t ch2 = lookup();
    if (at<uint32_t>(ch2, 0) == 0xFFFFFFFFu) return 0xFFFFFFFFu;
    const float scaled = at<float>(ch2, 0x1C) * vol;
    const uint32_t r = Call(0x000C44F0, {at<uint32_t>(ch2, 0), 0, Bits(scaled)});
    at<float>(ch2, 0x10) = vol;
    return r;
}
}  // namespace

// the music crossfade (`fade`, eax: old track handle +0, new track handle +4, volume +8, the two levels +0xc and
// +0x10, length +0x14, time +0x18, state +0x1c) moved on by `dt`: state 1 fades the old track in (+0xc falls to 0
// as +0x10 rises to 1), state 2 the other way, and when the time reaches the length the state ends (0) with the
// levels at their ends, and in state 2 the new track's sound stopped (0x2c3400) and its handle cleared. Both tracks'
// voices then set to their levels. Other states do nothing. `slot` is the caller's argument slot of dt, which the
// code reuses for the levels; eax as the code leaves it
uint32_t S_UpdateCrossfade(uint32_t fade, uint32_t slot) {
    const uint32_t state = at<uint32_t>(fade, 0x1C);
    if (state != 1 && state != 2) return state;
    const float one = g(0x0083EB20);
    const float t = std::bit_cast<float>(kernel::R32(slot)) + at<float>(fade, 0x18);
    const float len = at<float>(fade, 0x14);
    const float up = t / len;
    const float down = one - up;
    at<float>(fade, 0x18) = t;
    const bool running = t < len || std::isnan(t) || std::isnan(len);
    if (state == 1) {
        at<float>(fade, 0x10) = up;
        at<float>(fade, 0x0C) = down;
        if (!running) {
            at<float>(fade, 0x10) = one;
            at<float>(fade, 0x0C) = 0.0f;
            at<uint32_t>(fade, 0x1C) = 0;
        }
        CrossfadeApply(fade, 0, 0x0C, slot, false);
        return CrossfadeApply(fade, 4, 0x10, slot, false);
    }
    at<float>(fade, 0x0C) = up;
    at<float>(fade, 0x10) = down;
    if (!running) {
        at<float>(fade, 0x10) = 0.0f;
        at<float>(fade, 0x0C) = one;
        at<uint32_t>(fade, 0x1C) = 0;
        StackDepth push_ebx(4);
        using R = X86Context;
        if (CallRegs(0x00013890, {{&R::eax, fade + 4}, {&R::ebx, fade + 4}, {&R::esi, fade}}, {}) != 0) {
            const uint32_t ch = CallRegs(0x00013890, {{&R::eax, fade + 4}, {&R::ebx, fade + 4}, {&R::esi, fade}}, {});
            CallRegs(0x002C3400, {{&R::eax, ch}, {&R::ebx, fade + 4}, {&R::esi, fade}, {&R::edi, ch}}, {});
            at<uint32_t>(fade, 4) = 0;
        }
    }
    CrossfadeApply(fade, 0, 0x0C, slot, true);
    return CrossfadeApply(fade, 4, 0x10, slot, true);
}
namespace {
// a voice parameter's value for a start: the given one when above 0 (0x83eafc), else the alias's own (0xc59b0 of
// `param` with `fallback`, x87, stored as a float)
uint32_t StartParam(float given, uint32_t alias, uint32_t param, uint32_t fallback) {
    X86Context& ctx = *t_ctx;
    if (given > g(0x0083EAFC)) return Bits(given);
    Call(0x000C59B0, {alias, param, fallback});
    const float v = float(X87_ST(0));
    x87_pop(ctx);
    return Bits(v);
}
}  // namespace

// a sound alias (edi) started on the channel `ch` (esi: voice handle +0, alias +4, flag byte +9 from al, the voice
// parameters 1 +0xc, 0 +0x10, 0x19 +0x14, 0x1a +0x18, scale +0x1c, owner +0x20): a voice made (SndVoice_Create, any
// slot from the last argument) and given its owner (0xc3fb0, ebx); the alias's group name looked at against "SFX" and
// "MUSIC" (unused); the scale set to 1; the volume (param 0, times the scale), pitch (1), the distances 0x19 and 0x1a
// (defaults 50 and 1500) and 0x1c = 4 set from the arguments or the alias; the origin and velocity copied to the
// voice (0xc4690, 0xc47d0) and the voice played (0xc5400). The code keeps the parameters in the argument slots of
// the last argument (E+0x20) and the origin (E+0x14); eax the owner, or -1 when no voice was free
uint32_t S_StartAliasVoice2(uint32_t E, uint8_t flag, uint32_t ch, uint32_t alias, uint32_t owner_ebx) {
    const float volume = std::bit_cast<float>(kernel::R32(E + 4));
    const float pitch = std::bit_cast<float>(kernel::R32(E + 8));
    const float near_d = std::bit_cast<float>(kernel::R32(E + 0xC));
    const float far_d = std::bit_cast<float>(kernel::R32(E + 0x10));
    const uint32_t origin = kernel::R32(E + 0x14);
    const uint32_t velocity = kernel::R32(E + 0x18);
    const uint32_t owner = kernel::R32(E + 0x1C);
    const uint32_t any_slot = kernel::R32(E + 0x20) & 0xFF;
    at<uint32_t>(ch, 4) = alias;
    at<uint8_t>(ch, 9) = flag;
    const uint32_t voice = Call(0x000C3D00, {alias, any_slot});
    at<uint32_t>(ch, 0) = voice;
    if (voice == 0xFFFFFFFFu) return voice;
    Call(0x000C3FB0, {voice, owner_ebx});
    uint32_t group = Call(0x000C5990, {alias});
    if (group < 0x10000) group = 0x0083755C;
    if (Call(0x001F1443, {group, 0x0083755C}) != 0) Call(0x001F1443, {group, 0x00837554});
    at<float>(ch, 0x1C) = g(0x0083EB20);
    uint32_t v = StartParam(volume, alias, 0, 0x3F800000);
    kernel::W32(E + 0x20, v);
    if (at<uint32_t>(ch, 0) != 0xFFFFFFFFu) {
        const float scaled = at<float>(ch, 0x1C) * std::bit_cast<float>(v);
        Call(0x000C44F0, {at<uint32_t>(ch, 0), 0, Bits(scaled)});
        at<uint32_t>(ch, 0x10) = kernel::R32(E + 0x20);
    }
    v = StartParam(pitch, alias, 1, 0x3F800000);
    kernel::W32(E + 0x20, v);
    if (at<uint32_t>(ch, 0) != 0xFFFFFFFFu) {
        Call(0x000C44F0, {at<uint32_t>(ch, 0), 1, v});
        at<uint32_t>(ch, 0xC) = kernel::R32(E + 0x20);
    }
    const uint32_t far_v = StartParam(far_d, alias, 0x1A, 0x44BB8000);
    kernel::W32(E + 0x14, far_v);
    const uint32_t near_v = StartParam(near_d, alias, 0x19, 0x42480000);
    kernel::W32(E + 0x20, near_v);
    if (at<uint32_t>(ch, 0) != 0xFFFFFFFFu) {
        Call(0x000C44F0, {at<uint32_t>(ch, 0), 0x19, near_v});
        Call(0x000C44F0, {at<uint32_t>(ch, 0), 0x1A, far_v});
        Call(0x000C44F0, {at<uint32_t>(ch, 0), 0x1C, 0x40800000});
        at<uint32_t>(ch, 0x14) = near_v;
        at<uint32_t>(ch, 0x18) = far_v;
        if (at<uint32_t>(ch, 0) != 0xFFFFFFFFu) {
            GuestArray<uint32_t, 3> vec({at<uint32_t>(origin, 0), at<uint32_t>(origin, 4), at<uint32_t>(origin, 8)});
            Call(0x000C4690, {at<uint32_t>(ch, 0), vec.addr()});
            if (at<uint32_t>(ch, 0) != 0xFFFFFFFFu) {
                for (uint32_t i = 0; i < 3; i++) at<uint32_t>(vec.addr(), i * 4) = at<uint32_t>(velocity, i * 4);
                Call(0x000C47D0, {at<uint32_t>(ch, 0), vec.addr()});
            }
        }
    }
    Call(0x000C5400, {at<uint32_t>(ch, 0)});
    at<uint32_t>(ch, 0x20) = owner;
    return owner;
}
}  // namespace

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

namespace decomp::exact {
static void SndVoice_GetCount(X86Context& c) {
    c.eax = R32(0x8BED00u);  // 000C8450 mov eax, [0x008BED00]
    return Ret(c);  // 000C8455 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000C8450) { decomp::exact::SndVoice_GetCount(ctx); }

// cdecl: the index
namespace decomp::exact {
static void SndVoice_Get(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C8470 mov eax, [esp+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xE0u));  // 000C8474 imul eax, eax, 0xE0
    c.eax = c.eax + 0x911548u;  // 000C847A add eax, 0x911548
    return Ret(c);  // 000C847F ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000C8470) { decomp::exact::SndVoice_Get(ctx); }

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

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// the sound arena emptied (its stub, then its three words); eax 0
static void SndArena_Reset(X86Context& c) {
    CallAt(c, 0x000C7010, 0x000C36E5);  // 000C36E0 call 0x000C7010
    c.eax = 0u;  // 000C36E5 xor eax, eax
    W32(0x90A890u, c.eax);  // 000C36E7 mov [0x0090A890], eax
    W32(0x90A894u, c.eax);  // 000C36EC mov [0x0090A894], eax
    W32(0x90A898u, c.eax);  // 000C36F1 mov [0x0090A898], eax
    return Ret(c);  // 000C36F6 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000C36E0) { decomp::exact::SndArena_Reset(ctx); }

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
namespace decomp::exact {
// the sound menu (ecx) destroyed (0x12950 with eax), given back to the heap (0x428d0) when `flags` bit 0 is set
static void SoundMenu_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 00012A60 push esi
    c.esi = c.ecx;  // 00012A61 mov esi, ecx
    c.eax = c.esi;  // 00012A63 mov eax, esi
    CallAt(c, 0x00012950, 0x00012A6A);  // 00012A65 call 0x00012950
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00012A6F jz 0x00012A7A
        Push(c, c.esi);  // 00012A71 push esi
        CallAt(c, 0x000428D0, 0x00012A77);  // 00012A72 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012A77 add esp, 0x04
    }
    c.eax = c.esi;  // 00012A7A mov eax, esi
    c.esi = Pop(c);  // 00012A7C pop esi
    return Ret(c, 0x4);  // 00012A7D ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00012A60) { decomp::exact::SoundMenu_DeletingDtor(ctx); }

// the manager in ecx, the flags on the stack (ret 4)
DECOMP_FUNC(0001C320) {
    ctx.eax = decomp::SoundBankManager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the volume on the x87 stack
namespace decomp::exact {
// the master group's volume (+8), 0 without the group; on the x87 stack (through a local), ecx its bits, eax the group
static void Snd_GetMasterGroupVolume(X86Context& c) {
    Push(c, c.ecx);  // 000C64D0 push ecx
    Push(c, 0x7CE5CCu);  // 000C64D1 push 0x7CE5CC
    CallAt(c, 0x000C62E0, 0x000C64DB);  // 000C64D6 call 0x000C62E0
    c.xmm[0] = X86Xmm{};  // 000C64DB xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 000C64DE add esp, 0x04
    if (c.eax != 0) {  // 000C64E3 jz 0x000C64EA
        LoadSS(c, 0, R32(c.eax + 0x8u));  // 000C64E5 movss xmm0, dword ptr [eax+0x08]
    }
    W32(c.esp, c.xmm[0].u[0]);  // 000C64EA movss [esp], xmm0
    x87_push(c, double(F(c.esp)));  // 000C64EF fld [esp]
    c.ecx = Pop(c);  // 000C64F2 pop ecx
    return Ret(c);  // 000C64F3 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000C64D0) { decomp::exact::Snd_GetMasterGroupVolume(ctx); }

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
namespace decomp::exact {
// a hardware slot released: its sound (+0xc8) to -1, and its state (+0xc0) 1 back to 0, or any other nonzero state
// flagged 8 in +0xc1. eax the slot (the index when out of range), cl the state
static void SndHw_ReleaseSlot(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 000C8580 mov eax, [esp+0x04]
    if (c.eax >= R32(0x8BED00u)) goto loc_000C85BF;  // 000C858A jnb 0x000C85BF
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xE0u));  // 000C858C imul eax, eax, 0xE0
    c.eax = c.eax + 0x911548u;  // 000C8592 add eax, 0x911548
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xC0u)));  // 000C8597 mov cl, byte ptr [eax+0xC0]
    ua = (c.ecx & 0xFF);
    W32(c.eax + 0xC8u, 0xFFFFFFFFu);  // 000C859F mov dword ptr [eax+0xC8], 0xFFFFFFFF
    if (ua == 0) goto loc_000C85BF;  // 000C85A9 jz 0x000C85BF
    if ((c.ecx & 0xFF) == 0x1u) {  // 000C85AE jnz 0x000C85B8
        W8(c.eax + 0xC0u, uint8_t(0x0u));  // 000C85B0 mov byte ptr [eax+0xC0], 0x00
        return Ret(c);  // 000C85B7 ret
    }
    W8(c.eax + 0xC1u, uint8_t(uint32_t(R8(c.eax + 0xC1u)) | 0x8u));  // 000C85B8 or byte ptr [eax+0xC1], 0x08
loc_000C85BF:
    return Ret(c);  // 000C85BF ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000C8580) { decomp::exact::SndHw_ReleaseSlot(ctx); }

// the channels in eax
DECOMP_FUNC(002C8D30) {
    ctx.eax = decomp::S_StopUnpausedChannels(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the channels in eax (S_ResumeAllChannels)
DECOMP_FUNC(002B6BA0) {
    ctx.eax = decomp::S_SetAllChannelsPaused(ctx.eax, false);
    decomp::ReturnCdecl(ctx);
}

// the channels in eax (S_PauseAllChannels)
DECOMP_FUNC(002B6BE0) {
    ctx.eax = decomp::S_SetAllChannelsPaused(ctx.eax, true);
    decomp::ReturnCdecl(ctx);
}

// the reference in eax
DECOMP_FUNC(002B6CD0) {
    ctx.eax = decomp::SoundRef_IsDone(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the reference in ecx, the source in eax
DECOMP_FUNC(002BD4E0) {
    ctx.eax = decomp::SoundRef_SetSource(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// cdecl: the two sizes
DECOMP_HOOKED_FUNC(000C8320) {
    ctx.eax = decomp::SndMem_Init(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the list in esi, the id in edi
DECOMP_FUNC(00296A80) {
    ctx.eax = decomp::FX_FindEffectById(ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the manager in esi, the handle on the stack (ret 4)
namespace decomp::exact {
// a sound handle (slot in the low 12 bits, generation above) given back to its manager (esi): when the slot is below
// 0x200 and its generation (+0x44 + slot*8) matches, its free bit set (+0 bitmap), the generation raised and its
// entry (+0x40) cleared. eax as the code leaves it
static void SoundHandle_Free(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0001EEE0 mov eax, [esp+0x04]
    if (c.eax == 0) goto loc_0001EF25;  // 0001EEE6 jz 0x0001EF25
    c.edx = c.eax;  // 0001EEE8 mov edx, eax
    c.edx = c.edx & 0xFFFu;  // 0001EEEA and edx, 0xFFF
    if (int32_t(c.edx) >= int32_t(0x200u)) goto loc_0001EF25;  // 0001EEF6 jnl 0x0001EF25
    c.ecx = R32(c.esi + c.edx * 8 + 0x44u);  // 0001EEF8 mov ecx, [esi+edx*8+0x44]
    c.eax = c.eax >> 12u;  // 0001EEFC shr eax, 0x0C
    if (c.ecx != c.eax) goto loc_0001EF25;  // 0001EF01 jnz 0x0001EF25
    Push(c, c.edi);  // 0001EF03 push edi
    c.ecx = c.edx;  // 0001EF04 mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 0001EF06 and ecx, 0x1F
    c.edi = 0x1u;  // 0001EF09 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 0001EF0E shl edi, cl
    c.eax = c.edx;  // 0001EF10 mov eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0001EF12 sar eax, 0x05
    W32(c.esi + c.eax * 4, R32(c.esi + c.eax * 4) | c.edi);  // 0001EF15 or [esi+eax*4], edi
    W32(c.esi + c.edx * 8 + 0x44u, R32(c.esi + c.edx * 8 + 0x44u) + 1u);  // 0001EF18 inc [esi+edx*8+0x44]
    W32(c.esi + c.edx * 8 + 0x40u, 0x0u);  // 0001EF1C mov dword ptr [esi+edx*8+0x40], 0x00
    c.edi = Pop(c);  // 0001EF24 pop edi
loc_0001EF25:
    return Ret(c, 0x4);  // 0001EF25 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(0001EEE0) { decomp::exact::SoundHandle_Free(ctx); }

// cdecl: the request handle
DECOMP_FUNC(000C5C20) {
    ctx.eax = decomp::SndBank_IsLoading(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the menu in ecx, its owner in eax
DECOMP_FUNC(00330F80) {
    ctx.eax = decomp::SoundMenu_Construct(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// cdecl: the request, its file, two offsets, its slot
namespace decomp::exact {
// a load request set up: its file (+4, flag 2 when it has a slot), offsets (+0x10, +0x14), no handles (+8, +0xc), the
// shared 4 KB buffer (0x91f780, +0x18, filled with 0xbf) and its slot (+0x20); its state (+0) 0. eax the fill word
static void Snd_InitRequest(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 000C8D80 mov edx, [esp+0x04]
    c.ecx = R32(c.esp + 0x10u);  // 000C8D84 mov ecx, [esp+0x10]
    c.eax = R32(c.esp + 0xCu);  // 000C8D88 mov eax, [esp+0x0C]
    W32(c.edx + 0x14u, c.ecx);  // 000C8D8C mov [edx+0x14], ecx
    c.ecx = R32(c.esp + 0x14u);  // 000C8D8F mov ecx, [esp+0x14]
    ua = c.ecx; ub = 0xFFFFFFFFu;
    Push(c, c.edi);  // 000C8D96 push edi
    W32(c.edx + 0x10u, c.eax);  // 000C8D97 mov [edx+0x10], eax
    c.eax = R32(c.esp + 0xCu);  // 000C8D9A mov eax, [esp+0x0C]
    c.edi = 0x91F780u;  // 000C8D9E mov edi, 0x91F780
    W32(c.edx + 0x8u, 0xFFFFFFFFu);  // 000C8DA3 mov dword ptr [edx+0x08], 0xFFFFFFFF
    W32(c.edx + 0xCu, 0xFFFFFFFFu);  // 000C8DAA mov dword ptr [edx+0x0C], 0xFFFFFFFF
    W32(c.edx + 0x18u, c.edi);  // 000C8DB1 mov [edx+0x18], edi
    W32(c.edx + 0x4u, c.eax);  // 000C8DB4 mov [edx+0x04], eax
    W32(c.edx + 0x20u, c.ecx);  // 000C8DB7 mov [edx+0x20], ecx
    if (ua != ub) {  // 000C8DBA jz 0x000C8DC2
        c.eax = c.eax | 0x2u;  // 000C8DBC or eax, 0x02
        W32(c.edx + 0x4u, c.eax);  // 000C8DBF mov [edx+0x04], eax
    }
    c.ecx = 0x400u;  // 000C8DC2 mov ecx, 0x400
    c.eax = 0xBFBFBFBFu;  // 000C8DC7 mov eax, 0xBFBFBFBF
    x86_rep_stos(c, kernel::g_base, 4);  // 000C8DCC rep stosd
    W32(c.edx, 0x0u);  // 000C8DCE mov dword ptr [edx], 0x00
    c.edi = Pop(c);  // 000C8DD4 pop edi
    return Ret(c);  // 000C8DD5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000C8D80) { decomp::exact::Snd_InitRequest(ctx); }

// the format in eax
DECOMP_FUNC(000C6710) {
    ctx.eax = decomp::SndFormat_GetChannelCount(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the menu in ecx
DECOMP_FUNC(00338E40) {
    ctx.eax = decomp::SoundMenu_RestoreSelection(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// cdecl: the voice handle
DECOMP_FUNC(000C3F50) {
    ctx.eax = decomp::SndVoice_Free(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the voice handle, the origin
DECOMP_FUNC(000C4690) {
    ctx.eax = decomp::SndVoice_SetVector(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x5C, 0x380000);
    decomp::ReturnCdecl(ctx);
}

// cdecl: the voice handle, the velocity
DECOMP_FUNC(000C47D0) {
    ctx.eax = decomp::SndVoice_SetVector(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x68, 0x1C00000);
    decomp::ReturnCdecl(ctx);
}

// cdecl: the forward and up axes
DECOMP_FUNC(000C6640) {
    ctx.eax = decomp::Snd_SetListenerOrientation(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
// how many hardware slots' voices (+0xcc) are in a state other than 0 (SndVoice_GetState)
static void Snd_CountBusyVoices(X86Context& c) {
    Push(c, c.ebx);  // 00293310 push ebx
    Push(c, c.esi);  // 00293311 push esi
    Push(c, c.edi);  // 00293312 push edi
    CallAt(c, 0x000C8450, 0x00293318);  // 00293313 call 0x000C8450
    c.edi = c.eax;  // 00293318 mov edi, eax
    c.ebx = 0u;  // 0029331A xor ebx, ebx
    c.esi = 0u;  // 0029331C xor esi, esi
    if (int32_t(c.edi) == 0) goto loc_00293341;  // 00293320 jbe 0x00293341
loc_00293322:
    Push(c, c.esi);  // 00293322 push esi
    CallAt(c, 0x000C8470, 0x00293328);  // 00293323 call 0x000C8470
    c.eax = R32(c.eax + 0xCCu);  // 00293328 mov eax, [eax+0xCC]
    Push(c, c.eax);  // 0029332E push eax
    CallAt(c, 0x000C4400, 0x00293334);  // 0029332F call 0x000C4400
    c.esp = c.esp + 0x8u;  // 00293334 add esp, 0x08
    if (c.eax != 0) {  // 00293339 jz 0x0029333C
        c.ebx = c.ebx + 1u;  // 0029333B inc ebx
    }
    c.esi = c.esi + 1u;  // 0029333C inc esi
    if (c.esi < c.edi) goto loc_00293322;  // 0029333F jb 0x00293322
loc_00293341:
    c.edi = Pop(c);  // 00293341 pop edi
    c.esi = Pop(c);  // 00293342 pop esi
    c.eax = c.ebx;  // 00293343 mov eax, ebx
    c.ebx = Pop(c);  // 00293345 pop ebx
    return Ret(c);  // 00293346 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293310) { decomp::exact::Snd_CountBusyVoices(ctx); }

// the menu in ecx, one stack argument (unused), ret 4
DECOMP_FUNC(000129C0) {
    ctx.eax = decomp::SoundMenu_Step(ctx.ecx, -1);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00012A10) {
    ctx.eax = decomp::SoundMenu_Step(ctx.ecx, 1);
    ctx.esp += 4 + 4;
}

// the alignment in ecx; cdecl: the size
namespace decomp::exact {
static void SndArena_Alloc(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 000C3550 push esi
    c.esi = R32(0x90A894u);  // 000C3551 mov esi, [0x0090A894]
    Push(c, c.edi);  // 000C3557 push edi
    c.edi = R32(0x90A890u);  // 000C3558 mov edi, [0x0090A890]
    c.edx = 0u;  // 000C355E xor edx, edx
    c.eax = c.esi + c.edi * 1;  // 000C3560 lea eax, [esi+edi*1]
    c.eax = c.eax + c.ecx * 1 - 0x1u;  // 000C3563 lea eax, [eax+ecx*1-0x01]
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.ecx; if (!d) x86_trap(c, 0xC3567, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0xC3567, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000C3567 div ecx
    c.edx = R32(c.esp + 0xCu);  // 000C3569 mov edx, [esp+0x0C]
    c.edx = c.edx + c.ecx;  // 000C356D add edx, ecx
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ecx));  // 000C356F imul eax, ecx
    ua = c.edi;
    c.ecx = c.esi + c.edx * 1 - 0x1u;  // 000C3574 lea ecx, [esi+edx*1-0x01]
    W32(0x90A894u, c.ecx);  // 000C3578 mov [0x0090A894], ecx
    if (ua != 0) {  // 000C357E jz 0x000C3591
        c.ecx = (R32(0x90A898u) < c.ecx) ? 0xFFFFFFFFu : 0u;  // 000C3586 sbb ecx, ecx
        c.ecx = ~c.ecx;  // 000C3588 not ecx
        c.ecx = c.ecx & c.eax;  // 000C358A and ecx, eax
        c.edi = Pop(c);  // 000C358C pop edi
        c.eax = c.ecx;  // 000C358D mov eax, ecx
        c.esi = Pop(c);  // 000C358F pop esi
        return Ret(c);  // 000C3590 ret
    }
    c.edi = Pop(c);  // 000C3591 pop edi
    c.eax = 0x1u;  // 000C3592 mov eax, 0x01
    c.esi = Pop(c);  // 000C3597 pop esi
    return Ret(c);  // 000C3598 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000C3550) { decomp::exact::SndArena_Alloc(ctx); }

// cdecl: the voice handle
namespace decomp::exact {
// a voice (by handle) paused: its pause count (+0xd2) raised, and on the first pause the voice marked to stop when
// stopping (+0xd4 5: bit 2 of +0xd7 cleared) or paused (bit 1 of +0xd7). eax the voice, or -1
static void SndVoice_Pause(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 000C41B0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C41B4 push eax
    Push(c, 0x90A8B4u);  // 000C41B5 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C41BF);  // 000C41BA call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C41BF add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C4213;  // 000C41C5 jz 0x000C4213
    c.edx = R32(0x90A8E0u);  // 000C41C7 mov edx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C41CD imul eax, eax, 0xF8
    c.eax = c.eax + c.edx;  // 000C41D3 add eax, edx
    if (c.eax == 0) goto loc_000C4213;  // 000C41D7 jz 0x000C4213
    c.ecx = 0u;  // 000C41D9 xor ecx, ecx
    SetLow16(c.ecx, uint32_t(R16(c.eax + 0xD2u)));  // 000C41DB mov cx, word ptr [eax+0xD2]
    ua = (c.ecx & 0xFFFF);
    c.edx = c.ecx + 0x1u;  // 000C41E5 lea edx, [ecx+0x01]
    W16(c.eax + 0xD2u, uint16_t((c.edx & 0xFFFF)));  // 000C41E8 mov word ptr [eax+0xD2], dx
    if (ua != 0) goto loc_000C4213;  // 000C41EF jnz 0x000C4213
    ua = uint32_t(R8(c.eax + 0xD4u)); ub = 0x5u;
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xD7u)));  // 000C41F8 mov cl, byte ptr [eax+0xD7]
    if (ua == ub) {  // 000C41FE jnz 0x000C420A
        SetLow8(c.ecx, (c.ecx & 0xFF) & 0xFBu);  // 000C4200 and cl, 0xFB
        W8(c.eax + 0xD7u, uint8_t((c.ecx & 0xFF)));  // 000C4203 mov byte ptr [eax+0xD7], cl
        return Ret(c);  // 000C4209 ret
    }
    SetLow8(c.ecx, (c.ecx & 0xFF) | 0x2u);  // 000C420A or cl, 0x02
    W8(c.eax + 0xD7u, uint8_t((c.ecx & 0xFF)));  // 000C420D mov byte ptr [eax+0xD7], cl
loc_000C4213:
    return Ret(c);  // 000C4213 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000C41B0) { decomp::exact::SndVoice_Pause(ctx); }

// the reference in esi
DECOMP_FUNC(002B6C80) {
    ctx.eax = decomp::SoundRef_IsBusy(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the handle's address in esi
DECOMP_FUNC(002C8BC0) {
    ctx.eax = decomp::S_StopSoundHandle(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the name in eax, the bank in esi
namespace decomp::exact {
// a sound's index by name (eax, "" for none) in a bank (esi: count +0x40, entries of 0x28 bytes +0x44), by binary
// search (0x1f123f with the name compare 0xc5790); -1 when it is missing
static void SndBank_FindSound(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x28u;  // 000C57B0 sub esp, 0x28
    ua = c.eax;
    W32(c.esp, c.eax);  // 000C57B5 mov [esp], eax
    if (ua == 0) {  // 000C57B8 jnz 0x000C57C1
        W32(c.esp, 0x82DFEBu);  // 000C57BA mov dword ptr [esp], 0x82DFEB
    }
    c.eax = R32(c.esi + 0x40u);  // 000C57C1 mov eax, [esi+0x40]
    c.ecx = R32(c.esi + 0x44u);  // 000C57C4 mov ecx, [esi+0x44]
    Push(c, 0xC5790u);  // 000C57C7 push 0xC5790
    Push(c, 0x28u);  // 000C57CC push 0x28
    Push(c, c.eax);  // 000C57CE push eax
    Push(c, c.ecx);  // 000C57CF push ecx
    c.edx = c.esp + 0x10u;  // 000C57D0 lea edx, [esp+0x10]
    Push(c, c.edx);  // 000C57D4 push edx
    CallAt(c, 0x001F123F, 0x000C57DA);  // 000C57D5 call 0x001F123F
    c.esp = c.esp + 0x14u;  // 000C57DA add esp, 0x14
    if (c.eax != 0) {  // 000C57DF jz 0x000C57FB
        c.eax = c.eax - R32(c.esi + 0x44u);  // 000C57E1 sub eax, [esi+0x44]
        c.ecx = c.eax;  // 000C57E4 mov ecx, eax
        c.eax = 0x66666667u;  // 000C57E6 mov eax, 0x66666667
        { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 000C57EB imul ecx
        c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 000C57ED sar edx, 0x04
        c.eax = c.edx;  // 000C57F0 mov eax, edx
        c.eax = c.eax >> 31u;  // 000C57F2 shr eax, 0x1F
        c.eax = c.eax + c.edx;  // 000C57F5 add eax, edx
        c.esp = c.esp + 0x28u;  // 000C57F7 add esp, 0x28
        return Ret(c);  // 000C57FA ret
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C57FB or eax, 0xFFFFFFFF
    c.esp = c.esp + 0x28u;  // 000C57FE add esp, 0x28
    return Ret(c);  // 000C5801 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000C57B0) { decomp::exact::SndBank_FindSound(ctx); }

// cdecl: the voice handle, the index, the value (a float)
DECOMP_FUNC(000C44F0) {
    ctx.eax = decomp::SndVoice_SetParam(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the voice handle
DECOMP_FUNC(000C4400) {
    ctx.eax = decomp::SndVoice_GetState(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the sound id
DECOMP_FUNC(000C58B0) {
    ctx.eax = decomp::SndBank_GetSoundEntry(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the menu in eax
namespace decomp::exact {
// a sound menu (eax) destroyed: its bank list (+0x34: its two buffers +0xc and +0, then itself) freed, its slider
// object (+0x38) destroyed (vtable +0, flag 1), then the menu base (vtable 0x82a628, 0x32ea00)
static void SoundMenu_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00012950 push esi
    c.esi = c.eax;  // 00012951 mov esi, eax
    Push(c, c.edi);  // 00012953 push edi
    c.edi = R32(c.esi + 0x34u);  // 00012954 mov edi, [esi+0x34]
    ua = c.edi;
    W32(c.esi, 0x829FA0u);  // 00012959 mov dword ptr [esi], 0x829FA0
    if (ua != 0) {  // 0001295F jz 0x0001299D
        c.eax = c.edi;  // 00012961 mov eax, edi
        CallAt(c, 0x00316620, 0x00012968);  // 00012963 call 0x00316620
        c.eax = R32(c.edi + 0xCu);  // 00012968 mov eax, [edi+0x0C]
        if (c.eax != 0) {  // 0001296D jz 0x0001297F
            Push(c, c.eax);  // 0001296F push eax
            CallAt(c, 0x000939B0, 0x00012975);  // 00012970 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 00012975 add esp, 0x04
            W32(c.edi + 0xCu, 0x0u);  // 00012978 mov dword ptr [edi+0x0C], 0x00
        }
        c.eax = R32(c.edi);  // 0001297F mov eax, [edi]
        if (c.eax != 0) {  // 00012983 jz 0x00012994
            Push(c, c.eax);  // 00012985 push eax
            CallAt(c, 0x000939B0, 0x0001298B);  // 00012986 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 0001298B add esp, 0x04
            W32(c.edi, 0x0u);  // 0001298E mov dword ptr [edi], 0x00
        }
        Push(c, c.edi);  // 00012994 push edi
        CallAt(c, 0x000428D0, 0x0001299A);  // 00012995 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001299A add esp, 0x04
    }
    c.ecx = R32(c.esi + 0x38u);  // 0001299D mov ecx, [esi+0x38]
    if (c.ecx != 0) {  // 000129A2 jz 0x000129AA
        c.eax = R32(c.ecx);  // 000129A4 mov eax, [ecx]
        Push(c, 0x1u);  // 000129A6 push 0x01
        CallAt(c, R32(c.eax), 0x000129AA);  // 000129A8 call [eax]
    }
    W32(c.esi, 0x82A628u);  // 000129AA mov dword ptr [esi], 0x82A628
    CallAt(c, 0x0032EA00, 0x000129B5);  // 000129B0 call 0x0032EA00
    c.edi = Pop(c);  // 000129B5 pop edi
    c.esi = Pop(c);  // 000129B6 pop esi
    return Ret(c);  // 000129B7 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00012950) { decomp::exact::SoundMenu_Dtor(ctx); }

// cdecl: the voice handle
DECOMP_FUNC(000C4220) {
    ctx.eax = decomp::SndVoice_Resume(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the set in eax; cdecl: the mask's low and high halves
namespace decomp::exact {
// the index of a 64-bit mask's (lo, hi) lowest bit among the bits of a 64-bit set (eax), counted by population
// (0xc8c10) below it; -1 when the mask is not all in the set
static void Snd_MaskBitIndex64(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 000C8D30 mov edx, [esp+0x04]
    Push(c, c.ebx);  // 000C8D34 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 000C8D35 mov ebx, [esp+0x0C]
    Push(c, c.esi);  // 000C8D39 push esi
    c.esi = R32(c.eax);  // 000C8D3A mov esi, [eax]
    Push(c, c.edi);  // 000C8D3C push edi
    c.edi = R32(c.eax + 0x4u);  // 000C8D3D mov edi, [eax+0x04]
    c.eax = c.esi;  // 000C8D40 mov eax, esi
    c.ecx = c.edi;  // 000C8D42 mov ecx, edi
    c.eax = c.eax & c.edx;  // 000C8D44 and eax, edx
    c.ecx = c.ecx & c.ebx;  // 000C8D46 and ecx, ebx
    if (c.eax != c.edx) goto loc_000C8D74;  // 000C8D4A jnz 0x000C8D74
    if (c.ecx != c.ebx) goto loc_000C8D74;  // 000C8D4E jnz 0x000C8D74
    Push(c, 0x0u);  // 000C8D50 push 0x00
    Push(c, 0x2u);  // 000C8D52 push 0x02
    Push(c, c.ebx);  // 000C8D54 push ebx
    Push(c, c.edx);  // 000C8D55 push edx
    CallAt(c, 0x001F1170, 0x000C8D5B);  // 000C8D56 call 0x001F1170
    c.eax = c.eax + 0xFFFFFFFFu;  // 000C8D5B add eax, 0xFFFFFFFF
    c.edx = c.edx - (c.eax == 0xFFFFFFFFu ? 1u : 0u);  // adc edx, 0xFFFFFFFF
    c.edx = c.edx & c.edi;  // 000C8D61 and edx, edi
    c.eax = c.eax & c.esi;  // 000C8D63 and eax, esi
    Push(c, c.edx);  // 000C8D65 push edx
    Push(c, c.eax);  // 000C8D66 push eax
    CallAt(c, 0x000C8C10, 0x000C8D6C);  // 000C8D67 call 0x000C8C10
    c.esp = c.esp + 0x8u;  // 000C8D6C add esp, 0x08
    c.edi = Pop(c);  // 000C8D6F pop edi
    c.esi = Pop(c);  // 000C8D70 pop esi
    c.eax = c.eax - 1u;  // 000C8D71 dec eax
    c.ebx = Pop(c);  // 000C8D72 pop ebx
    return Ret(c);  // 000C8D73 ret
loc_000C8D74:
    c.edi = Pop(c);  // 000C8D74 pop edi
    c.esi = Pop(c);  // 000C8D75 pop esi
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C8D76 or eax, 0xFFFFFFFF
    c.ebx = Pop(c);  // 000C8D79 pop ebx
    return Ret(c);  // 000C8D7A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000C8D30) { decomp::exact::Snd_MaskBitIndex64(ctx); }

// stdcall: the manager
DECOMP_FUNC(002B6D60) {
    ctx.eax = decomp::SoundBankManager_Dtor(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// cdecl: the sound id, the index, the default (a float); the value on the x87 stack
DECOMP_FUNC(000C59B0) {
    decomp::SndVoice_GetParam(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the vector in ecx, the result in eax (two copies of the same code)
DECOMP_FUNC(000C6240) {
    decomp::Snd_NormalizeVector(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000C7EA0) {
    decomp::Snd_NormalizeVector(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// cdecl: the format
DECOMP_FUNC(000C6FB0) {
    ctx.eax = decomp::SndFormat_GetVoiceType(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000C5100) {
    ctx.eax = decomp::SndSource_CommitDirty();
    decomp::ReturnCdecl(ctx);
}

// cdecl: the function (or 0)
DECOMP_FUNC(000C40C0) {
    ctx.eax = decomp::SndVoice_ForEach(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the alias in eax, the channels in ecx; stdcall: the handle's address and nine more (ret 0x28)
namespace decomp::exact {
// a sound alias (eax) started on a free channel of `channels` (ecx; 0x2bd3b0 finds it and its handle) by `start`
// (0x2bd520 or 0x2bd770, stdcall, al a byte argument, esi the channel); the channel's handle (+0x24) written to `out`,
// 0 when no channel is free (0x42460 told), the alias is -1, or (`check_paused`) 0x92bdf0 is 1. eax `out`; the ten
// arguments are removed (ret 0x28)
static void S_PlaySoundAliasOn(X86Context& c) {
    Push(c, c.ebx);  // 002C30A0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 002C30A1 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 002C30A5 push esi
    Push(c, c.edi);  // 002C30A6 push edi
    c.edi = c.eax;  // 002C30A7 mov edi, eax
    c.esi = c.ecx;  // 002C30A9 mov esi, ecx
    CallAt(c, 0x002BD3B0, 0x002C30B0);  // 002C30AB call 0x002BD3B0
    if (int32_t(c.eax) >= 0) goto loc_002C30C7;  // 002C30B2 jnl 0x002C30C7
    CallAt(c, 0x00042460, 0x002C30B9);  // 002C30B4 call 0x00042460
loc_002C30B9:
    c.edi = Pop(c);  // 002C30B9 pop edi
    c.esi = Pop(c);  // 002C30BA pop esi
    W32(c.ebx, 0x0u);  // 002C30BB mov dword ptr [ebx], 0x00
    c.eax = c.ebx;  // 002C30C1 mov eax, ebx
    c.ebx = Pop(c);  // 002C30C3 pop ebx
    return Ret(c, 0x28);  // 002C30C4 ret 0x28
loc_002C30C7:
    if (c.edi == 0xFFFFFFFFu) goto loc_002C30B9;  // 002C30CA jz 0x002C30B9
    if (R32(0x92BDF0u) == 0x1u) goto loc_002C30B9;  // 002C30D3 jz 0x002C30B9
    c.ecx = R32(c.esp + 0x18u);  // 002C30D5 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 002C30D9 mov edx, [esp+0x14]
    Push(c, c.ecx);  // 002C30DD push ecx
    c.ecx = R32(c.esp + 0x24u);  // 002C30DE mov ecx, [esp+0x24]
    c.eax = c.eax + c.eax * 2;  // 002C30E2 lea eax, [eax+eax*2]
    Push(c, c.edx);  // 002C30E5 push edx
    c.edx = R32(c.esp + 0x3Cu);  // 002C30E6 mov edx, [esp+0x3C]
    c.eax = c.eax << 4u;  // 002C30EA shl eax, 0x04
    c.esi = c.esi + c.eax;  // 002C30ED add esi, eax
    c.eax = R32(c.esp + 0x2Cu);  // 002C30EF mov eax, [esp+0x2C]
    Push(c, c.eax);  // 002C30F3 push eax
    c.eax = R32(c.esp + 0x3Cu);  // 002C30F4 mov eax, [esp+0x3C]
    Push(c, c.ecx);  // 002C30F8 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 002C30F9 mov ecx, [esp+0x3C]
    Push(c, c.edx);  // 002C30FD push edx
    c.edx = R32(c.esp + 0x3Cu);  // 002C30FE mov edx, [esp+0x3C]
    Push(c, c.eax);  // 002C3102 push eax
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x34u)));  // 002C3103 mov al, byte ptr [esp+0x34]
    Push(c, c.ecx);  // 002C3107 push ecx
    Push(c, c.edx);  // 002C3108 push edx
    CallAt(c, 0x002BD520, 0x002C310E);  // 002C3109 call 0x002BD520
    c.eax = R32(c.esi + 0x24u);  // 002C310E mov eax, [esi+0x24]
    c.edi = Pop(c);  // 002C3111 pop edi
    W32(c.ebx, c.eax);  // 002C3112 mov [ebx], eax
    c.esi = Pop(c);  // 002C3114 pop esi
    c.eax = c.ebx;  // 002C3115 mov eax, ebx
    c.ebx = Pop(c);  // 002C3117 pop ebx
    return Ret(c, 0x28);  // 002C3118 ret 0x28
}
}  // namespace decomp::exact
DECOMP_FUNC(002C30A0) { decomp::exact::S_PlaySoundAliasOn(ctx); }
namespace decomp::exact {
static void S_PlaySoundAliasOn_002C3120(X86Context& c) {
    Push(c, c.ebx);  // 002C3120 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 002C3121 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 002C3125 push esi
    Push(c, c.edi);  // 002C3126 push edi
    c.edi = c.eax;  // 002C3127 mov edi, eax
    c.esi = c.ecx;  // 002C3129 mov esi, ecx
    CallAt(c, 0x002BD3B0, 0x002C3130);  // 002C312B call 0x002BD3B0
    if (int32_t(c.eax) >= 0) goto loc_002C3147;  // 002C3132 jnl 0x002C3147
    CallAt(c, 0x00042460, 0x002C3139);  // 002C3134 call 0x00042460
loc_002C3139:
    c.edi = Pop(c);  // 002C3139 pop edi
    c.esi = Pop(c);  // 002C313A pop esi
    W32(c.ebx, 0x0u);  // 002C313B mov dword ptr [ebx], 0x00
    c.eax = c.ebx;  // 002C3141 mov eax, ebx
    c.ebx = Pop(c);  // 002C3143 pop ebx
    return Ret(c, 0x28);  // 002C3144 ret 0x28
loc_002C3147:
    if (c.edi == 0xFFFFFFFFu) goto loc_002C3139;  // 002C314A jz 0x002C3139
    c.ecx = R32(c.esp + 0x18u);  // 002C314C mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 002C3150 mov edx, [esp+0x14]
    Push(c, c.ecx);  // 002C3154 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 002C3155 mov ecx, [esp+0x24]
    c.eax = c.eax + c.eax * 2;  // 002C3159 lea eax, [eax+eax*2]
    Push(c, c.edx);  // 002C315C push edx
    c.edx = R32(c.esp + 0x3Cu);  // 002C315D mov edx, [esp+0x3C]
    c.eax = c.eax << 4u;  // 002C3161 shl eax, 0x04
    c.esi = c.esi + c.eax;  // 002C3164 add esi, eax
    c.eax = R32(c.esp + 0x2Cu);  // 002C3166 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 002C316A push eax
    c.eax = R32(c.esp + 0x3Cu);  // 002C316B mov eax, [esp+0x3C]
    Push(c, c.ecx);  // 002C316F push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 002C3170 mov ecx, [esp+0x3C]
    Push(c, c.edx);  // 002C3174 push edx
    c.edx = R32(c.esp + 0x3Cu);  // 002C3175 mov edx, [esp+0x3C]
    Push(c, c.eax);  // 002C3179 push eax
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x34u)));  // 002C317A mov al, byte ptr [esp+0x34]
    Push(c, c.ecx);  // 002C317E push ecx
    Push(c, c.edx);  // 002C317F push edx
    CallAt(c, 0x002BD770, 0x002C3185);  // 002C3180 call 0x002BD770
    c.eax = R32(c.esi + 0x24u);  // 002C3185 mov eax, [esi+0x24]
    c.edi = Pop(c);  // 002C3188 pop edi
    W32(c.ebx, c.eax);  // 002C3189 mov [ebx], eax
    c.esi = Pop(c);  // 002C318B pop esi
    c.eax = c.ebx;  // 002C318C mov eax, ebx
    c.ebx = Pop(c);  // 002C318E pop ebx
    return Ret(c, 0x28);  // 002C318F ret 0x28
}
}  // namespace decomp::exact
DECOMP_FUNC(002C3120) { decomp::exact::S_PlaySoundAliasOn_002C3120(ctx); }

// cdecl: the owner, the file, the offset, the callback
DECOMP_FUNC(000C5B90) {
    ctx.eax = decomp::SndBank_AddLoadRequest(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                             decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the value's low and high halves (three copies of the same code)
DECOMP_FUNC(000C39A0) {
    ctx.eax = decomp::Snd_PopCount64(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000C5560) {
    ctx.eax = decomp::Snd_PopCount64(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}
namespace decomp::exact {
static void Snd_PopCount64(X86Context& c) {
    Push(c, c.esi);  // 000C8C10 push esi
    Push(c, c.edi);  // 000C8C11 push edi
    c.edx = R32(c.esp + 0xCu);  // 000C8C12 mov edx, [esp+0x0C]
    c.esi = R32(c.esp + 0x10u);  // 000C8C16 mov esi, [esp+0x10]
    c.ecx = c.esi;  // 000C8C1A mov ecx, esi
    c.eax = c.edx;  // 000C8C1C mov eax, edx
    { uint32_t a = c.eax, b = c.ecx; uint32_t c_ = (uint32_t)(0x1u) & 31; if (c_) { uint32_t r = (uint32_t)((((uint64_t)b << 32) | a) >> c_); c.eax = (uint32_t)(r); } }  // 000C8C1E shrd eax, ecx, 0x01
    c.esi = c.esi & 0x55555555u;  // 000C8C22 and esi, 0x55555555
    c.ecx = c.ecx >> 1u;  // 000C8C28 shr ecx, 0x01
    c.eax = c.eax & 0x55555555u;  // 000C8C2A and eax, 0x55555555
    c.ecx = c.ecx & 0x55555555u;  // 000C8C2F and ecx, 0x55555555
    c.edx = c.edx & 0x55555555u;  // 000C8C35 and edx, 0x55555555
    c.eax = c.eax + c.edx;  // 000C8C3B add eax, edx
    c.ecx = c.ecx + c.esi + (c.eax < c.edx ? 1u : 0u);  // adc ecx, esi
    c.edx = c.eax;  // 000C8C3F mov edx, eax
    c.esi = c.ecx;  // 000C8C41 mov esi, ecx
    { uint32_t a = c.edx, b = c.esi; uint32_t c_ = (uint32_t)(0x2u) & 31; if (c_) { uint32_t r = (uint32_t)((((uint64_t)b << 32) | a) >> c_); c.edx = (uint32_t)(r); } }  // 000C8C43 shrd edx, esi, 0x02
    c.esi = c.esi >> 2u;  // 000C8C47 shr esi, 0x02
    c.eax = c.eax & 0x33333333u;  // 000C8C4A and eax, 0x33333333
    c.esi = c.esi & 0x33333333u;  // 000C8C4F and esi, 0x33333333
    c.ecx = c.ecx & 0x33333333u;  // 000C8C55 and ecx, 0x33333333
    c.edx = c.edx & 0x33333333u;  // 000C8C5B and edx, 0x33333333
    c.edx = c.edx + c.eax;  // 000C8C61 add edx, eax
    c.esi = c.esi + c.ecx + (c.edx < c.eax ? 1u : 0u);  // adc esi, ecx
    c.ecx = c.esi;  // 000C8C65 mov ecx, esi
    c.eax = c.edx;  // 000C8C67 mov eax, edx
    { uint32_t a = c.eax, b = c.ecx; uint32_t c_ = (uint32_t)(0x4u) & 31; if (c_) { uint32_t r = (uint32_t)((((uint64_t)b << 32) | a) >> c_); c.eax = (uint32_t)(r); } }  // 000C8C69 shrd eax, ecx, 0x04
    c.eax = c.eax & 0xF0F0F0Fu;  // 000C8C6D and eax, 0xF0F0F0F
    c.esi = c.esi & 0xF0F0F0Fu;  // 000C8C72 and esi, 0xF0F0F0F
    c.ecx = c.ecx >> 4u;  // 000C8C78 shr ecx, 0x04
    c.edx = c.edx & 0xF0F0F0Fu;  // 000C8C7B and edx, 0xF0F0F0F
    c.ecx = c.ecx & 0xF0F0F0Fu;  // 000C8C81 and ecx, 0xF0F0F0F
    c.eax = c.eax + c.edx;  // 000C8C87 add eax, edx
    c.ecx = c.ecx + c.esi + (c.eax < c.edx ? 1u : 0u);  // adc ecx, esi
    c.edx = c.eax;  // 000C8C8B mov edx, eax
    c.esi = c.ecx;  // 000C8C8D mov esi, ecx
    { uint32_t a = c.edx, b = c.esi; uint32_t c_ = (uint32_t)(0x8u) & 31; if (c_) { uint32_t r = (uint32_t)((((uint64_t)b << 32) | a) >> c_); c.edx = (uint32_t)(r); } }  // 000C8C8F shrd edx, esi, 0x08
    c.eax = c.eax & 0xFF00FFu;  // 000C8C93 and eax, 0xFF00FF
    c.esi = c.esi >> 8u;  // 000C8C98 shr esi, 0x08
    c.esi = c.esi & 0xFF00FFu;  // 000C8C9B and esi, 0xFF00FF
    c.ecx = c.ecx & 0xFF00FFu;  // 000C8CA1 and ecx, 0xFF00FF
    c.edx = c.edx & 0xFF00FFu;  // 000C8CA7 and edx, 0xFF00FF
    c.edx = c.edx + c.eax;  // 000C8CAD add edx, eax
    c.esi = c.esi + c.ecx + (c.edx < c.eax ? 1u : 0u);  // adc esi, ecx
    c.edi = c.esi;  // 000C8CB1 mov edi, esi
    c.eax = c.edx;  // 000C8CB3 mov eax, edx
    { uint32_t a = c.eax, b = c.edi; uint32_t c_ = (uint32_t)(0x10u) & 31; if (c_) { uint32_t r = (uint32_t)((((uint64_t)b << 32) | a) >> c_); c.eax = (uint32_t)(r); } }  // 000C8CB5 shrd eax, edi, 0x10
    c.ecx = c.eax;  // 000C8CB9 mov ecx, eax
    c.edi = c.edi >> 16u;  // 000C8CBB shr edi, 0x10
    c.eax = c.edi;  // 000C8CBE mov eax, edi
    c.eax = c.eax & 0xFFFFu;  // 000C8CC0 and eax, 0xFFFF
    c.esi = c.esi & 0xFFFFu;  // 000C8CC5 and esi, 0xFFFF
    c.ecx = c.ecx & 0xFFFFu;  // 000C8CCB and ecx, 0xFFFF
    c.edx = c.edx & 0xFFFFu;  // 000C8CD1 and edx, 0xFFFF
    c.ecx = c.ecx + c.edx;  // 000C8CD7 add ecx, edx
    c.eax = c.eax + c.esi + (c.ecx < c.edx ? 1u : 0u);  // adc eax, esi
    c.edi = Pop(c);  // 000C8CDB pop edi
    c.eax = c.eax + c.ecx;  // 000C8CDC add eax, ecx
    c.esi = Pop(c);  // 000C8CDE pop esi
    return Ret(c);  // 000C8CDF ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000C8C10) { decomp::exact::Snd_PopCount64(ctx); }

// cdecl: the name
DECOMP_FUNC(000C62E0) {
    ctx.eax = decomp::SndGroup_FindByName(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the channels in ebx
DECOMP_FUNC(002C8D60) {
    ctx.eax = decomp::S_StopAllSounds(ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the sound state in eax
DECOMP_FUNC(002C8ED0) {
    ctx.eax = decomp::S_FreeLevelSounds(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the manager in edi
DECOMP_FUNC(002CE9C0) {
    ctx.eax = decomp::S_WaitForWaveBanks(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the handle pair in eax
DECOMP_FUNC(002CE6A0) {
    ctx.eax = decomp::S_StopCrossfadeChannels(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// x in xmm0, y in xmm1; the angle in xmm0
namespace decomp::exact {
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
[[maybe_unused]] static inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
[[maybe_unused]] static inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
// an angle from x (xmm0) and y (xmm1) by the ratio of the smaller to the larger, in eighths of a turn scaled by
// 0x83eea0 (0 for the origin); xmm0 the angle, ah the flags of the last zero test (lahf)
static void Snd_ApproxAngle2D(X86Context& c) {
    float fa = 0, fb = 0;
    c.xmm[2] = X86Xmm{};  // 000C8090 xorps xmm2, xmm2
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 000C8096 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000C809A jp 0x000C80A9
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 000C809F lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_000C8148;  // 000C80A3 jnp 0x000C8148
    }
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_000C80F3;  // 000C80AC jbe 0x000C80F3
    if (!(c.xmm[1].f[0] > c.xmm[2].f[0])) goto loc_000C80D5;  // 000C80B1 jbe 0x000C80D5
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_000C815D;  // 000C80B6 jnbe 0x000C815D
loc_000C80BC:
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 000C80BC divss xmm1, xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 000C80C0 movss xmm0, dword ptr [0x0083EBA8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000C80C8 subss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EEA0u);  // 000C80CC mulss xmm0, [0x0083EEA0]
    return Ret(c);  // 000C80D4 ret
loc_000C80D5:
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 000C80D5 subss xmm2, xmm1
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_000C80BC;  // 000C80DC jnbe 0x000C80BC
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 000C80DE divss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x7BD0C8u);  // 000C80E2 addss xmm0, [0x007BD0C8]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EEA0u);  // 000C80EA mulss xmm0, [0x0083EEA0]
    return Ret(c);  // 000C80F2 ret
loc_000C80F3:
    fa = c.xmm[2].f[0]; fb = c.xmm[1].f[0];
    c.xmm[3] = c.xmm[2];  // 000C80F6 movaps xmm3, xmm2
    if (!(fa > fb)) goto loc_000C8136;  // 000C80F9 jbe 0x000C8136
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 000C80FB subss xmm3, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 000C80FF subss xmm2, xmm0
    if (!(c.xmm[3].f[0] > c.xmm[2].f[0])) goto loc_000C811D;  // 000C8106 jbe 0x000C811D
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 000C8108 divss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x7BD0C8u);  // 000C810C subss xmm0, [0x007BD0C8]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EEA0u);  // 000C8114 mulss xmm0, [0x0083EEA0]
    return Ret(c);  // 000C811C ret
loc_000C811D:
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 000C811D divss xmm1, xmm0
    LoadSS(c, 0, R32(0x83EC5Cu));  // 000C8121 movss xmm0, dword ptr [0x0083EC5C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000C8129 subss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EEA0u);  // 000C812D mulss xmm0, [0x0083EEA0]
    return Ret(c);  // 000C8135 ret
loc_000C8136:
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 000C8136 subss xmm3, xmm0
    if (!(c.xmm[3].f[0] > c.xmm[1].f[0])) goto loc_000C8154;  // 000C813D jbe 0x000C8154
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 000C8142 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_000C811D;  // 000C8146 jp 0x000C811D
loc_000C8148:
    c.xmm[0] = c.xmm[2];  // 000C8148 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EEA0u);  // 000C814B mulss xmm0, [0x0083EEA0]
    return Ret(c);  // 000C8153 ret
loc_000C8154:
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 000C8157 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_000C8148;  // 000C815B jnp 0x000C8148
loc_000C815D:
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 000C815D divss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EEA0u);  // 000C8161 mulss xmm0, [0x0083EEA0]
    return Ret(c);  // 000C8169 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000C8090) { decomp::exact::Snd_ApproxAngle2D(ctx); }

// the channels in ecx
DECOMP_FUNC(002BD3B0) {
    ctx.eax = decomp::S_AllocChannelHandle(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// cdecl: where the low and high figures go (each may be 0)
DECOMP_FUNC(000C8180) {
    ctx.eax = decomp::SndMem_Compact(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the name
DECOMP_FUNC(000C5810) {
    ctx.eax = decomp::S_FindSoundByHash(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the flags, the size
DECOMP_FUNC(000C8250) {
    ctx.eax = decomp::SndMem_Alloc(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the address
namespace decomp::exact {
// sound memory given back: the low block starting at the address, else the high block (searched down from the top),
// marked freed (bit 31) and the table tidied (SndMem_Compact). eax as the code leaves it
static void SndMem_Free(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C8380 mov eax, [esp+0x04]
    if (c.eax == 0) goto loc_000C844B;  // 000C8386 jz 0x000C844B
    c.eax = c.eax - R32(0x91F648u);  // 000C838C sub eax, [0x0091F648]
    c.ecx = R32(0x91F64Cu);  // 000C8392 mov ecx, [0x0091F64C]
    Push(c, c.edi);  // 000C8398 push edi
    c.edi = c.eax;  // 000C8399 mov edi, eax
    if (c.edi >= c.ecx) goto loc_000C844A;  // 000C839D jnb 0x000C844A
    Push(c, c.ebx);  // 000C83A3 push ebx
    Push(c, c.esi);  // 000C83A4 push esi
    c.esi = R32(0x8BED08u);  // 000C83A5 mov esi, [0x008BED08]
    c.edx = 0u;  // 000C83AB xor edx, edx
    c.eax = 0u;  // 000C83AD xor eax, eax
    if (int32_t(c.esi) < 0) goto loc_000C83CB;  // 000C83B1 jl 0x000C83CB
loc_000C83B3:
    if (c.edx == c.edi) goto loc_000C83FC;  // 000C83B5 jz 0x000C83FC
    c.ebx = R32(c.eax * 4 + 0x91F548u);  // 000C83B7 mov ebx, [eax*4+0x91F548]
    c.ebx = c.ebx & 0x7FFFFFFFu;  // 000C83BE and ebx, 0x7FFFFFFF
    c.edx = c.edx + c.ebx;  // 000C83C4 add edx, ebx
    c.eax = c.eax + 1u;  // 000C83C6 inc eax
    if (int32_t(c.eax) <= int32_t(c.esi)) goto loc_000C83B3;  // 000C83C9 jle 0x000C83B3
loc_000C83CB:
    c.edx = R32(0x8BED04u);  // 000C83CB mov edx, [0x008BED04]
    c.eax = 0x3Fu;  // 000C83D1 mov eax, 0x3F
    if (int32_t(c.edx) > int32_t(c.eax)) goto loc_000C8448;  // 000C83D8 jnle 0x000C8448
    c.ebx = c.ebx;  // 000C83DA lea ebx, [ebx]
loc_000C83E0:
    c.esi = R32(c.eax * 4 + 0x91F548u);  // 000C83E0 mov esi, [eax*4+0x91F548]
    c.esi = c.esi & 0x7FFFFFFFu;  // 000C83E7 and esi, 0x7FFFFFFF
    c.ecx = c.ecx - c.esi;  // 000C83ED sub ecx, esi
    if (c.ecx == c.edi) goto loc_000C8424;  // 000C83F1 jz 0x000C8424
    c.eax = c.eax - 1u;  // 000C83F3 dec eax
    if (int32_t(c.eax) >= int32_t(c.edx)) goto loc_000C83E0;  // 000C83F6 jnl 0x000C83E0
    c.esi = Pop(c);  // 000C83F8 pop esi
    c.ebx = Pop(c);  // 000C83F9 pop ebx
    c.edi = Pop(c);  // 000C83FA pop edi
    return Ret(c);  // 000C83FB ret
loc_000C83FC:
    c.edx = R32(c.eax * 4 + 0x91F548u);  // 000C83FC mov edx, [eax*4+0x91F548]
    if (int32_t(c.edx) < 0) goto loc_000C83CB;  // 000C8405 js 0x000C83CB
    c.edx = c.edx | 0x80000000u;  // 000C8407 or edx, 0x80000000
    Push(c, 0x0u);  // 000C840D push 0x00
    Push(c, 0x0u);  // 000C840F push 0x00
    W32(c.eax * 4 + 0x91F548u, c.edx);  // 000C8411 mov [eax*4+0x91F548], edx
    CallAt(c, 0x000C8180, 0x000C841D);  // 000C8418 call 0x000C8180
    c.esp = c.esp + 0x8u;  // 000C841D add esp, 0x08
    c.esi = Pop(c);  // 000C8420 pop esi
    c.ebx = Pop(c);  // 000C8421 pop ebx
    c.edi = Pop(c);  // 000C8422 pop edi
    return Ret(c);  // 000C8423 ret
loc_000C8424:
    c.ecx = R32(c.eax * 4 + 0x91F548u);  // 000C8424 mov ecx, [eax*4+0x91F548]
    if (int32_t(c.ecx) < 0) goto loc_000C8448;  // 000C842D js 0x000C8448
    c.ecx = c.ecx | 0x80000000u;  // 000C842F or ecx, 0x80000000
    Push(c, 0x0u);  // 000C8435 push 0x00
    Push(c, 0x0u);  // 000C8437 push 0x00
    W32(c.eax * 4 + 0x91F548u, c.ecx);  // 000C8439 mov [eax*4+0x91F548], ecx
    CallAt(c, 0x000C8180, 0x000C8445);  // 000C8440 call 0x000C8180
    c.esp = c.esp + 0x8u;  // 000C8445 add esp, 0x08
loc_000C8448:
    c.esi = Pop(c);  // 000C8448 pop esi
    c.ebx = Pop(c);  // 000C8449 pop ebx
loc_000C844A:
    c.edi = Pop(c);  // 000C844A pop edi
loc_000C844B:
    return Ret(c);  // 000C844B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000C8380) { decomp::exact::SndMem_Free(ctx); }

// cdecl: the bank handle
namespace decomp::exact {
// a sound bank unloaded by handle (its request (handle >> 16) % 12 of 0x8bd770): while it loads (state 2) the current
// load (0x90a914) is cancelled instead (the code's tail jump into SndBank_CancelLoad, through the caller's argument
// slot: its file +8 closed by 0xca0e0 unless done, then marked 0x100); once loaded (3) its bank memory (+0x88, when
// owned +0x8c) and bank (+0x18, 0xc3830) freed; the request's generation raised (+0x0c0000) and its state cleared
static void SndBank_Free(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 000C5CA0 mov ecx, [esp+0x04]
    c.edx = 0u;  // 000C5CA4 xor edx, edx
    Push(c, c.esi);  // 000C5CA6 push esi
    c.eax = c.ecx;  // 000C5CA7 mov eax, ecx
    c.eax = c.eax >> 16u;  // 000C5CA9 shr eax, 0x10
    c.esi = 0xCu;  // 000C5CAC mov esi, 0x0C
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.esi; if (!d) x86_trap(c, 0xC5CB1, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0xC5CB1, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000C5CB1 div esi
    c.eax = 0u;  // 000C5CB3 xor eax, eax
    c.edx = c.edx << 5u;  // 000C5CB5 shl edx, 0x05
    c.edx = c.edx + 0x8BD770u;  // 000C5CB8 add edx, 0x8BD770
    SetLow8(c.eax, (R32(c.edx) != c.ecx) ? 1u : 0u);  // 000C5CC0 setnz al
    c.eax = c.eax - 1u;  // 000C5CC3 dec eax
    c.eax = c.eax & c.edx;  // 000C5CC4 and eax, edx
    ua = c.eax;
    c.esi = c.eax;  // 000C5CC6 mov esi, eax
    if (ua == 0) goto loc_000C5D33;  // 000C5CC8 jz 0x000C5D33
    c.eax = R32(c.esi + 0x4u);  // 000C5CCA mov eax, [esi+0x04]
    ua = c.eax; ub = 0x2u;
    c.eax = c.eax - 0x2u;  // 000C5CCD sub eax, 0x02
    if (ua == ub) goto loc_000C5D35;  // 000C5CD0 jz 0x000C5D35
    c.eax = c.eax - 1u;  // 000C5CD2 dec eax
    if (c.eax != 0) goto loc_000C5D26;  // 000C5CD3 jnz 0x000C5D26
    c.eax = R32(c.esi + 0x18u);  // 000C5CD5 mov eax, [esi+0x18]
    if (c.eax == 0) goto loc_000C5D26;  // 000C5CDA jz 0x000C5D26
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8Cu)));  // 000C5CDC mov cl, byte ptr [eax+0x8C]
    if ((c.ecx & 0xFF) != 0) {  // 000C5CE4 jz 0x000C5CF5
        c.ecx = R32(c.eax + 0x88u);  // 000C5CE6 mov ecx, [eax+0x88]
        Push(c, c.ecx);  // 000C5CEC push ecx
        CallAt(c, 0x000C8380, 0x000C5CF2);  // 000C5CED call 0x000C8380
        c.esp = c.esp + 0x4u;  // 000C5CF2 add esp, 0x04
    }
    c.edx = R32(c.esi + 0x18u);  // 000C5CF5 mov edx, [esi+0x18]
    W32(c.edx + 0x88u, 0x0u);  // 000C5CF8 mov dword ptr [edx+0x88], 0x00
    c.eax = R32(c.esi + 0x18u);  // 000C5D02 mov eax, [esi+0x18]
    W8(c.eax + 0x8Cu, uint8_t(0x1u));  // 000C5D05 mov byte ptr [eax+0x8C], 0x01
    c.eax = R32(c.esi + 0x18u);  // 000C5D0C mov eax, [esi+0x18]
    W32(c.eax + 0x8u, R32(c.eax + 0x8u) & 0xFFFFFFFDu);  // 000C5D0F and dword ptr [eax+0x08], 0xFFFFFFFD
    c.ecx = R32(c.esi + 0x18u);  // 000C5D13 mov ecx, [esi+0x18]
    Push(c, c.ecx);  // 000C5D16 push ecx
    CallAt(c, 0x000C3830, 0x000C5D1C);  // 000C5D17 call 0x000C3830
    c.esp = c.esp + 0x4u;  // 000C5D1C add esp, 0x04
    W32(c.esi + 0x18u, 0x0u);  // 000C5D1F mov dword ptr [esi+0x18], 0x00
loc_000C5D26:
    W32(c.esi, R32(c.esi) + 0xC0000u);  // 000C5D26 add dword ptr [esi], 0xC0000
    W32(c.esi + 0x4u, 0x0u);  // 000C5D2C mov dword ptr [esi+0x04], 0x00
loc_000C5D33:
    c.esi = Pop(c);  // 000C5D33 pop esi
    return Ret(c);  // 000C5D34 ret
loc_000C5D35:
    c.esi = Pop(c);  // 000C5D35 pop esi
    W32(c.esp + 0x4u, 0x90A914u);  // 000C5D36 mov dword ptr [esp+0x04], 0x90A914
    goto loc_000C91E0;  // 000C5D3E jmp 0x000C91E0
loc_000C91E0:
    Push(c, c.esi);  // 000C91E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 000C91E1 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 000C91E5 mov eax, [esi]
    if (c.eax == 0xFFFFFFFFu) goto loc_000C920A;  // 000C91EA jz 0x000C920A
    if (c.eax == 0x100u) goto loc_000C920A;  // 000C91F1 jz 0x000C920A
    c.eax = R32(c.esi + 0x8u);  // 000C91F3 mov eax, [esi+0x08]
    if (c.eax != 0xFFFFFFFFu) {  // 000C91F9 jz 0x000C9204
        Push(c, c.eax);  // 000C91FB push eax
        CallAt(c, 0x000CA0E0, 0x000C9201);  // 000C91FC call 0x000CA0E0
        c.esp = c.esp + 0x4u;  // 000C9201 add esp, 0x04
    }
    W32(c.esi, 0x100u);  // 000C9204 mov dword ptr [esi], 0x100
loc_000C920A:
    c.esi = Pop(c);  // 000C920A pop esi
    return Ret(c);  // 000C920B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000C5CA0) { decomp::exact::SndBank_Free(ctx); }

// the manager in eax; stdcall: the set's key (ret 4)
DECOMP_FUNC(002BDBD0) {
    ctx.eax = decomp::SndBankList_IsLoaded(ctx.eax, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the channels in eax; stdcall: the handle's address, the name, two more (ret 0x10)
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// a sound by name started as a local (unplaced) sound on a free channel of `channels` (eax) by 0x2bd520's twin
// 0x2bd770 (stdcall, al 0): four -1.0 values, two default vectors from 0x82e290 and 0x82e110 (locals in an aligned
// ebp frame), and the two extra arguments; the channel's handle (+0x24) to `out`, 0 when no channel is free (0x42460
// told) or the name is unknown. eax `out`; the four arguments are removed (ret 0x10)
static void S_PlayLocalSoundByHash(X86Context& c) {
    Push(c, c.ebp);  // 00025F70 push ebp
    c.ebp = c.esp;  // 00025F71 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00025F73 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 00025F76 sub esp, 0x24
    c.edx = R32(0x82E118u);  // 00025F79 mov edx, [0x0082E118]
    c.ecx = R32(0x82E114u);  // 00025F7F mov ecx, [0x0082E114]
    Push(c, c.ebx);  // 00025F85 push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 00025F86 mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 00025F89 push esi
    c.esi = c.eax;  // 00025F8A mov esi, eax
    c.eax = R32(0x82E110u);  // 00025F8C mov eax, [0x0082E110]
    W32(c.esp + 0x14u, c.edx);  // 00025F91 mov [esp+0x14], edx
    c.edx = R32(0x82E294u);  // 00025F95 mov edx, [0x0082E294]
    W32(c.esp + 0xCu, c.eax);  // 00025F9B mov [esp+0x0C], eax
    c.eax = R32(0x82E11Cu);  // 00025F9F mov eax, [0x0082E11C]
    W32(c.esp + 0x10u, c.ecx);  // 00025FA4 mov [esp+0x10], ecx
    c.ecx = R32(0x82E290u);  // 00025FA8 mov ecx, [0x0082E290]
    W32(c.esp + 0x20u, c.edx);  // 00025FAE mov [esp+0x20], edx
    c.edx = R32(c.ebp + 0xCu);  // 00025FB2 mov edx, [ebp+0x0C]
    W32(c.esp + 0x18u, c.eax);  // 00025FB5 mov [esp+0x18], eax
    c.eax = R32(0x82E298u);  // 00025FB9 mov eax, [0x0082E298]
    W32(c.esp + 0x1Cu, c.ecx);  // 00025FBE mov [esp+0x1C], ecx
    c.ecx = R32(0x82E29Cu);  // 00025FC2 mov ecx, [0x0082E29C]
    Push(c, c.edi);  // 00025FC8 push edi
    Push(c, c.edx);  // 00025FC9 push edx
    W32(c.esp + 0x2Cu, c.eax);  // 00025FCA mov [esp+0x2C], eax
    W32(c.esp + 0x30u, c.ecx);  // 00025FCE mov [esp+0x30], ecx
    CallAt(c, 0x000C5810, 0x00025FD7);  // 00025FD2 call 0x000C5810
    c.esp = c.esp + 0x4u;  // 00025FD7 add esp, 0x04
    c.ecx = c.esi;  // 00025FDA mov ecx, esi
    c.edi = c.eax;  // 00025FDC mov edi, eax
    CallAt(c, 0x002BD3B0, 0x00025FE3);  // 00025FDE call 0x002BD3B0
    if (int32_t(c.eax) >= 0) goto loc_00025FFD;  // 00025FE5 jnl 0x00025FFD
    CallAt(c, 0x00042460, 0x00025FEC);  // 00025FE7 call 0x00042460
loc_00025FEC:
    W32(c.ebx, 0x0u);  // 00025FEC mov dword ptr [ebx], 0x00
    c.eax = c.ebx;  // 00025FF2 mov eax, ebx
    c.edi = Pop(c);  // 00025FF4 pop edi
    c.esi = Pop(c);  // 00025FF5 pop esi
    c.ebx = Pop(c);  // 00025FF6 pop ebx
    c.esp = c.ebp;  // 00025FF7 mov esp, ebp
    c.ebp = Pop(c);  // 00025FF9 pop ebp
    return Ret(c, 0x10);  // 00025FFA ret 0x10
loc_00025FFD:
    if (c.edi == 0xFFFFFFFFu) goto loc_00025FEC;  // 00026000 jz 0x00025FEC
    c.ecx = R32(c.ebp + 0x14u);  // 00026002 mov ecx, [ebp+0x14]
    c.edx = R32(c.ebp + 0x10u);  // 00026005 mov edx, [ebp+0x10]
    Push(c, c.ecx);  // 00026008 push ecx
    c.eax = c.eax + c.eax * 2;  // 00026009 lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 0002600C shl eax, 0x04
    Push(c, c.edx);  // 0002600F push edx
    c.esi = c.esi + c.eax;  // 00026010 add esi, eax
    c.eax = c.esp + 0x18u;  // 00026012 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00026016 push eax
    c.ecx = c.esp + 0x2Cu;  // 00026017 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0002601B push ecx
    Push(c, 0xBF800000u);  // 0002601C push 0xBF800000
    Push(c, 0xBF800000u);  // 00026021 push 0xBF800000
    Push(c, 0xBF800000u);  // 00026026 push 0xBF800000
    Push(c, 0xBF800000u);  // 0002602B push 0xBF800000
    SetLow8(c.eax, 0u);  // 00026030 xor al, al
    CallAt(c, 0x002BD770, 0x00026037);  // 00026032 call 0x002BD770
    c.edx = R32(c.esi + 0x24u);  // 00026037 mov edx, [esi+0x24]
    c.edi = Pop(c);  // 0002603A pop edi
    c.esi = Pop(c);  // 0002603B pop esi
    W32(c.ebx, c.edx);  // 0002603C mov [ebx], edx
    c.eax = c.ebx;  // 0002603E mov eax, ebx
    c.ebx = Pop(c);  // 00026040 pop ebx
    c.esp = c.ebp;  // 00026041 mov esp, ebp
    c.ebp = Pop(c);  // 00026043 pop ebp
    return Ret(c, 0x10);  // 00026044 ret 0x10
}
}  // namespace decomp::exact
DECOMP_FUNC(00025F70) { decomp::exact::S_PlayLocalSoundByHash(ctx); }

// the channel in edi
namespace decomp::exact {
static void S_StopChannel(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.edi);  // 002C3400 mov eax, [edi]
    Push(c, c.ebx);  // 002C3402 push ebx
    c.ebx = 0u;  // 002C3403 xor ebx, ebx
    ua = c.eax; ub = 0xFFFFFFFFu;
    Push(c, c.esi);  // 002C3408 push esi
    if (ua != ub) {  // 002C3409 jz 0x002C3441
        c.eax = R32(c.edi + 0x4u);  // 002C340B mov eax, [edi+0x04]
        Push(c, c.eax);  // 002C340E push eax
        CallAt(c, 0x000C5970, 0x002C3414);  // 002C340F call 0x000C5970
        c.eax = R32(c.edi + 0x24u);  // 002C3414 mov eax, [edi+0x24]
        c.esp = c.esp + 0x4u;  // 002C3417 add esp, 0x04
        Push(c, c.eax);  // 002C341A push eax
        c.esi = 0x962820u;  // 002C341B mov esi, 0x962820
        CallAt(c, 0x0001EEE0, 0x002C3425);  // 002C3420 call 0x0001EEE0
        W32(c.edi + 0x24u, c.ebx);  // 002C3425 mov [edi+0x24], ebx
        c.ecx = R32(c.edi);  // 002C3428 mov ecx, [edi]
        Push(c, c.ecx);  // 002C342A push ecx
        CallAt(c, 0x000C4140, 0x002C3430);  // 002C342B call 0x000C4140
        c.edx = R32(c.edi);  // 002C3430 mov edx, [edi]
        Push(c, c.edx);  // 002C3432 push edx
        CallAt(c, 0x000C3F50, 0x002C3438);  // 002C3433 call 0x000C3F50
        c.esp = c.esp + 0x8u;  // 002C3438 add esp, 0x08
        W32(c.edi, 0xFFFFFFFFu);  // 002C343B mov dword ptr [edi], 0xFFFFFFFF
    }
    c.ecx = R32(c.edi + 0x20u);  // 002C3441 mov ecx, [edi+0x20]
    c.eax = c.ecx;  // 002C3444 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002C3446 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002C34B1;  // 002C3450 jnl 0x002C34B1
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002C3452 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002C3459 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002C34B1;  // 002C345E jnz 0x002C34B1
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002C3460 mov esi, [eax*8+0x97A968]
    if (c.esi == c.ebx) goto loc_002C34B1;  // 002C3469 jz 0x002C34B1
    c.eax = R32(c.edi + 0x4u);  // 002C346B mov eax, [edi+0x04]
    Push(c, c.eax);  // 002C346E push eax
    CallAt(c, 0x000C5970, 0x002C3474);  // 002C346F call 0x000C5970
    c.esp = c.esp + 0x4u;  // 002C3474 add esp, 0x04
    c.edx = c.eax;  // 002C3477 mov edx, eax
    CallAt(c, 0x00292FE0, 0x002C347E);  // 002C3479 call 0x00292FE0
    c.ecx = R32(c.esi + 0x3C4u);  // 002C347E mov ecx, [esi+0x3C4]
    if (c.ecx == c.ebx) goto loc_002C34A2;  // 002C3486 jz 0x002C34A2
    if (R32(c.esi + 0x3C8u) != c.eax) goto loc_002C34A2;  // 002C348E jnz 0x002C34A2
    Push(c, c.ecx);  // 002C3490 push ecx
    CallAt(c, 0x002B75C0, 0x002C3496);  // 002C3491 call 0x002B75C0
    W32(c.esi + 0x3C4u, c.ebx);  // 002C3496 mov [esi+0x3C4], ebx
    W32(c.esi + 0x3C8u, c.ebx);  // 002C349C mov [esi+0x3C8], ebx
loc_002C34A2:
    c.eax = R32(c.edi + 0x2Cu);  // 002C34A2 mov eax, [edi+0x2C]
    if (c.eax == c.ebx) goto loc_002C34B1;  // 002C34A7 jz 0x002C34B1
    c.ecx = c.eax;  // 002C34A9 mov ecx, eax
    Push(c, c.ecx);  // 002C34AB push ecx
    CallAt(c, 0x002B75C0, 0x002C34B1);  // 002C34AC call 0x002B75C0
loc_002C34B1:
    LoadSS(c, 1, R32(0x83EC30u));  // 002C34B1 movss xmm1, dword ptr [0x0083EC30]
    LoadSS(c, 0, R32(0x83EB20u));  // 002C34B9 movss xmm0, dword ptr [0x0083EB20]
    W32(c.edi + 0x14u, c.xmm[1].u[0]);  // 002C34C1 movss [edi+0x14], xmm1
    LoadSS(c, 1, R32(0x83EDB0u));  // 002C34C6 movss xmm1, dword ptr [0x0083EDB0]
    c.esi = Pop(c);  // 002C34CE pop esi
    W8(c.edi + 0x8u, uint8_t((c.ebx & 0xFF)));  // 002C34CF mov byte ptr [edi+0x08], bl
    W32(c.edi + 0x2Cu, c.ebx);  // 002C34D2 mov [edi+0x2C], ebx
    W32(c.edi + 0x28u, c.ebx);  // 002C34D5 mov [edi+0x28], ebx
    W32(c.edi, 0xFFFFFFFFu);  // 002C34D8 mov dword ptr [edi], 0xFFFFFFFF
    W32(c.edi + 0x4u, 0xFFFFFFFFu);  // 002C34DE mov dword ptr [edi+0x04], 0xFFFFFFFF
    W8(c.edi + 0x9u, uint8_t(0x1u));  // 002C34E5 mov byte ptr [edi+0x09], 0x01
    W32(c.edi + 0xCu, c.xmm[0].u[0]);  // 002C34E9 movss [edi+0x0C], xmm0
    W32(c.edi + 0x10u, c.xmm[0].u[0]);  // 002C34EE movss [edi+0x10], xmm0
    W32(c.edi + 0x18u, c.xmm[1].u[0]);  // 002C34F3 movss [edi+0x18], xmm1
    W32(c.edi + 0x1Cu, c.xmm[0].u[0]);  // 002C34F8 movss [edi+0x1C], xmm0
    c.ebx = Pop(c);  // 002C34FD pop ebx
    return Ret(c);  // 002C34FE ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C3400) { decomp::exact::S_StopChannel(ctx); }

// the manager in edi; stdcall: the set's key, async (ret 8)
DECOMP_FUNC(002CE760) {
    ctx.eax = decomp::S_UnloadSoundBank(ctx.edi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// cdecl: the sound id, the owner, whether slots 0 and 1 may be used
namespace decomp::exact {
// a hardware slot for a sound (by id) found: the first free one (state +0xc0 0) of its voice type (+0xc2, by
// SndFormat_GetVoiceType; the type's byte kept in a local), slots 0 and 1 only when `any`; cleared and set up (sound
// +0xc8, owner +0xcc, state 1, flags 0x40, the sound's +5 and +6) and the type's last slot (0x91f678) noted. eax its
// index, -1 when none is free
static void SndHw_AllocSlot(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 000C84B0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 000C84B1 mov eax, [esp+0x08]
    Push(c, c.ebx);  // 000C84B5 push ebx
    Push(c, c.ebp);  // 000C84B6 push ebp
    Push(c, c.esi);  // 000C84B7 push esi
    Push(c, c.edi);  // 000C84B8 push edi
    Push(c, c.eax);  // 000C84B9 push eax
    CallAt(c, 0x000C58B0, 0x000C84BF);  // 000C84BA call 0x000C58B0
    c.ebp = c.eax;  // 000C84BF mov ebp, eax
    Push(c, c.ebp);  // 000C84C1 push ebp
    CallAt(c, 0x000C6FB0, 0x000C84C7);  // 000C84C2 call 0x000C6FB0
    c.esi = R32(0x8BED00u);  // 000C84C7 mov esi, [0x008BED00]
    c.esp = c.esp + 0x8u;  // 000C84CD add esp, 0x08
    c.edi = 0u;  // 000C84D0 xor edi, edi
    c.ebx = 0u;  // 000C84D2 xor ebx, ebx
    c.esi = c.esi - 1u;  // 000C84D4 dec esi
    ua = c.esi;
    W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 000C84D7 mov byte ptr [esp+0x13], al
    if (int32_t(ua) <= 0) goto loc_000C8519;  // 000C84DB jle 0x000C8519
    c.ecx = R32(c.esp + 0x20u);  // 000C84DD mov ecx, [esp+0x20]
loc_000C84E1:
    if (int32_t(c.ebx) >= int32_t(c.esi)) {  // 000C84E3 jl 0x000C84E7
        c.ebx = 0u;  // 000C84E5 xor ebx, ebx
    }
    c.edx = c.ebx;  // 000C84E7 mov edx, ebx
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0xE0u));  // 000C84E9 imul edx, edx, 0xE0
    c.edx = c.edx + 0x911548u;  // 000C84EF add edx, 0x911548
    if (c.ecx != 0) goto loc_000C8502;  // 000C84F7 jnz 0x000C8502
    if (int32_t(c.ebx) < 0) goto loc_000C8502;  // 000C84FB jl 0x000C8502
    if (int32_t(c.ebx) <= int32_t(0x1u)) goto loc_000C8513;  // 000C8500 jle 0x000C8513
loc_000C8502:
    if (uint32_t(R8(c.edx + 0xC2u)) != (c.eax & 0xFF)) goto loc_000C8513;  // 000C8508 jnz 0x000C8513
    if (uint32_t(R8(c.edx + 0xC0u)) == 0x0u) goto loc_000C8522;  // 000C8511 jz 0x000C8522
loc_000C8513:
    c.edi = c.edi + 1u;  // 000C8513 inc edi
    c.ebx = c.ebx + 1u;  // 000C8514 inc ebx
    if (int32_t(c.edi) < int32_t(c.esi)) goto loc_000C84E1;  // 000C8517 jl 0x000C84E1
loc_000C8519:
    c.edi = Pop(c);  // 000C8519 pop edi
    c.esi = Pop(c);  // 000C851A pop esi
    c.ebp = Pop(c);  // 000C851B pop ebp
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C851C or eax, 0xFFFFFFFF
    c.ebx = Pop(c);  // 000C851F pop ebx
    c.ecx = Pop(c);  // 000C8520 pop ecx
    return Ret(c);  // 000C8521 ret
loc_000C8522:
    c.eax = 0u;  // 000C8522 xor eax, eax
    c.edi = c.edx;  // 000C8524 mov edi, edx
    c.ecx = 0x38u;  // 000C8526 mov ecx, 0x38
    x86_rep_stos(c, kernel::g_base, 4);  // 000C852B rep stosd
    c.ecx = R32(c.esp + 0x18u);  // 000C852D mov ecx, [esp+0x18]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 000C8531 mov al, byte ptr [esp+0x13]
    W32(c.edx + 0xC8u, c.ecx);  // 000C8535 mov [edx+0xC8], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 000C853B mov ecx, [esp+0x1C]
    W8(c.edx + 0xC2u, uint8_t((c.eax & 0xFF)));  // 000C853F mov byte ptr [edx+0xC2], al
    W8(c.edx + 0xC0u, uint8_t(0x1u));  // 000C8545 mov byte ptr [edx+0xC0], 0x01
    W8(c.edx + 0xC1u, uint8_t(0x40u));  // 000C854C mov byte ptr [edx+0xC1], 0x40
    W32(c.edx + 0xCCu, c.ecx);  // 000C8553 mov [edx+0xCC], ecx
    SetLow8(c.ecx, uint32_t(R8(c.ebp + 0x5u)));  // 000C8559 mov cl, byte ptr [ebp+0x05]
    W8(c.edx + 0xC3u, uint8_t((c.ecx & 0xFF)));  // 000C855C mov byte ptr [edx+0xC3], cl
    SetLow8(c.ecx, uint32_t(R8(c.ebp + 0x6u)));  // 000C8562 mov cl, byte ptr [ebp+0x06]
    W8(c.edx + 0xC4u, uint8_t((c.ecx & 0xFF)));  // 000C8565 mov byte ptr [edx+0xC4], cl
    c.edi = Pop(c);  // 000C856B pop edi
    SetLow8(c.edx, (c.ebx & 0xFF));  // 000C856C mov dl, bl
    c.eax = (c.eax & 0xFF);  // 000C856E movzx eax, al
    c.esi = Pop(c);  // 000C8571 pop esi
    SetLow8(c.edx, (c.edx & 0xFF) + 1u);  // 000C8572 inc dl
    W8(c.eax + 0x91F678u, uint8_t((c.edx & 0xFF)));  // 000C8574 mov byte ptr [eax+0x91F678], dl
    c.ebp = Pop(c);  // 000C857A pop ebp
    c.eax = c.ebx;  // 000C857B mov eax, ebx
    c.ebx = Pop(c);  // 000C857D pop ebx
    c.ecx = Pop(c);  // 000C857E pop ecx
    return Ret(c);  // 000C857F ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000C84B0) { decomp::exact::SndHw_AllocSlot(ctx); }

namespace decomp::exact {
// the bank load requests advanced: a loading one (state 2) polled (0xc8fa0 on the current load 0x90a914): done (1)
// gives it its bank (0x90a92c, the sounds sorted by name with 0x1ef880) and state 3, failed (negative) frees it
// (SndBank_Free after state 3); either way the current load ends. Then, with no current load, the waiting request
// (state 1) with the lowest number (+0x14) is started (state 2, Snd_InitRequest, polled once). eax as the code leaves
// it
static void SndBank_UpdateLoads(X86Context& c) {
    Push(c, c.ebx);  // 000C6080 push ebx
    Push(c, c.ebp);  // 000C6081 push ebp
    Push(c, c.esi);  // 000C6082 push esi
    Push(c, c.edi);  // 000C6083 push edi
    c.edi = c.edi | 0xFFFFFFFFu;  // 000C6084 or edi, 0xFFFFFFFF
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 000C6087 or ebp, 0xFFFFFFFF
    c.ebx = 0u;  // 000C608A xor ebx, ebx
    c.esi = 0x8BD774u;  // 000C608C mov esi, 0x8BD774
loc_000C6091:
    c.eax = R32(c.esi);  // 000C6091 mov eax, [esi]
    if (c.eax == 0) goto loc_000C611B;  // 000C6095 jz 0x000C611B
    if (c.eax == 0x3u) goto loc_000C611B;  // 000C609E jz 0x000C611B
    if (c.eax == 0x1u) {  // 000C60A3 jnz 0x000C60B2
        c.eax = R32(c.esi + 0x10u);  // 000C60A5 mov eax, [esi+0x10]
        if (c.ebp <= c.eax) goto loc_000C611B;  // 000C60AA jbe 0x000C611B
        c.ebp = c.eax;  // 000C60AC mov ebp, eax
        c.edi = c.ebx;  // 000C60AE mov edi, ebx
        goto loc_000C611B;  // 000C60B0 jmp 0x000C611B
    }
    if (c.eax != 0x2u) goto loc_000C611B;  // 000C60B5 jnz 0x000C611B
    Push(c, 0x90A914u);  // 000C60B7 push 0x90A914
    CallAt(c, 0x000C8FA0, 0x000C60C1);  // 000C60BC call 0x000C8FA0
    c.esp = c.esp + 0x4u;  // 000C60C1 add esp, 0x04
    if (c.eax == 0x1u) {  // 000C60C7 jnz 0x000C60F0
        c.eax = R32(0x90A92Cu);  // 000C60C9 mov eax, [0x0090A92C]
        Push(c, 0xC5790u);  // 000C60CE push 0xC5790
        W32(c.esi + 0x14u, c.eax);  // 000C60D3 mov [esi+0x14], eax
        W32(c.esi, 0x3u);  // 000C60D6 mov dword ptr [esi], 0x03
        c.ecx = R32(c.eax + 0x40u);  // 000C60DC mov ecx, [eax+0x40]
        c.edx = R32(c.eax + 0x44u);  // 000C60DF mov edx, [eax+0x44]
        Push(c, 0x28u);  // 000C60E2 push 0x28
        Push(c, c.ecx);  // 000C60E4 push ecx
        Push(c, c.edx);  // 000C60E5 push edx
        CallAt(c, 0x001EF880, 0x000C60EB);  // 000C60E6 call 0x001EF880
        c.esp = c.esp + 0x10u;  // 000C60EB add esp, 0x10
        goto loc_000C6111;  // 000C60EE jmp 0x000C6111
    }
    if (c.eax == 0xFFFFFFFFu) {  // 000C60F3 jnz 0x000C60FB
        c.eax = R32(c.esi - 0x4u);  // 000C60F5 mov eax, [esi-0x04]
        Push(c, c.eax);  // 000C60F8 push eax
        goto loc_000C6103;  // 000C60F9 jmp 0x000C6103
    }
    if (int32_t(c.eax) >= 0) goto loc_000C611B;  // 000C60FD jnl 0x000C611B
    c.ecx = R32(c.esi - 0x4u);  // 000C60FF mov ecx, [esi-0x04]
    Push(c, c.ecx);  // 000C6102 push ecx
loc_000C6103:
    W32(c.esi, 0x3u);  // 000C6103 mov dword ptr [esi], 0x03
    CallAt(c, 0x000C5CA0, 0x000C610E);  // 000C6109 call 0x000C5CA0
    c.esp = c.esp + 0x4u;  // 000C610E add esp, 0x04
loc_000C6111:
    W32(0x90A914u, 0x0u);  // 000C6111 mov dword ptr [0x0090A914], 0x00
loc_000C611B:
    c.esi = c.esi + 0x20u;  // 000C611B add esi, 0x20
    c.ebx = c.ebx + 1u;  // 000C611E inc ebx
    if (int32_t(c.esi) < int32_t(0x8BD8F4u)) goto loc_000C6091;  // 000C6125 jl 0x000C6091
    if (c.edi == 0xFFFFFFFFu) goto loc_000C6172;  // 000C612E jz 0x000C6172
    c.eax = R32(0x90A914u);  // 000C6130 mov eax, [0x0090A914]
    if (c.eax != 0) goto loc_000C6172;  // 000C6137 jnz 0x000C6172
    c.edi = c.edi << 5u;  // 000C6139 shl edi, 0x05
    c.edi = c.edi + 0x8BD770u;  // 000C613C add edi, 0x8BD770
    c.eax = c.edi;  // 000C6142 mov eax, edi
    c.edx = R32(c.eax + 0x1Cu);  // 000C6144 mov edx, [eax+0x1C]
    c.ecx = R32(c.eax + 0x10u);  // 000C6147 mov ecx, [eax+0x10]
    Push(c, c.edx);  // 000C614A push edx
    c.edx = R32(c.eax + 0xCu);  // 000C614B mov edx, [eax+0x0C]
    Push(c, c.ecx);  // 000C614E push ecx
    W32(c.eax + 0x4u, 0x2u);  // 000C614F mov dword ptr [eax+0x04], 0x02
    c.eax = R32(c.eax + 0x8u);  // 000C6156 mov eax, [eax+0x08]
    Push(c, c.edx);  // 000C6159 push edx
    Push(c, c.eax);  // 000C615A push eax
    Push(c, 0x90A914u);  // 000C615B push 0x90A914
    CallAt(c, 0x000C8D80, 0x000C6165);  // 000C6160 call 0x000C8D80
    Push(c, 0x90A914u);  // 000C6165 push 0x90A914
    CallAt(c, 0x000C8FA0, 0x000C616F);  // 000C616A call 0x000C8FA0
    c.esp = c.esp + 0x18u;  // 000C616F add esp, 0x18
loc_000C6172:
    c.edi = Pop(c);  // 000C6172 pop edi
    c.esi = Pop(c);  // 000C6173 pop esi
    c.ebp = Pop(c);  // 000C6174 pop ebp
    c.ebx = Pop(c);  // 000C6175 pop ebx
    return Ret(c);  // 000C6176 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000C6080) { decomp::exact::SndBank_UpdateLoads(ctx); }

// cdecl: the voice handle, the source handle
namespace decomp::exact {
// a voice (by handle) given a sound source (by handle in 0x90a8e4, 0xc8-byte sources from 0x90a910): the source kept
// (+0xcc, -1 for an unknown one), its set and pending parameter bits (+0/+8, +4/+0xc) added to the voice's dirty word
// (+8, +0xc) and each such parameter copied (+0x10 + 4 * bit). eax as the code leaves it
static void SndVoice_SetSource(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 000C4910 sub esp, 0x08
    Push(c, c.ebp);  // 000C4913 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 000C4914 mov ebp, [esp+0x14]
    Push(c, c.esi);  // 000C4918 push esi
    Push(c, c.ebp);  // 000C4919 push ebp
    Push(c, 0x90A8E4u);  // 000C491A push 0x90A8E4
    CallAt(c, 0x000CB440, 0x000C4924);  // 000C491F call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C4924 add esp, 0x08
    if (c.eax != 0xFFFFFFFFu) {  // 000C492A jz 0x000C493E
        c.ecx = R32(0x90A910u);  // 000C492C mov ecx, [0x0090A910]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xC8u));  // 000C4932 imul eax, eax, 0xC8
        c.eax = c.eax + c.ecx;  // 000C4938 add eax, ecx
        c.esi = c.eax;  // 000C493A mov esi, eax
        goto loc_000C4940;  // 000C493C jmp 0x000C4940
    }
    c.esi = 0u;  // 000C493E xor esi, esi
loc_000C4940:
    c.eax = R32(c.esp + 0x14u);  // 000C4940 mov eax, [esp+0x14]
    Push(c, c.eax);  // 000C4944 push eax
    Push(c, 0x90A8B4u);  // 000C4945 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C494F);  // 000C494A call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C494F add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C4A0E;  // 000C4955 jz 0x000C4A0E
    c.edx = R32(0x90A8E0u);  // 000C495B mov edx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C4961 imul eax, eax, 0xF8
    c.eax = c.eax + c.edx;  // 000C4967 add eax, edx
    if (c.eax == 0) goto loc_000C4A0E;  // 000C496B jz 0x000C4A0E
    if (c.esi == 0) {  // 000C4973 jnz 0x000C4985
        c.esi = Pop(c);  // 000C4975 pop esi
        W32(c.eax + 0xCCu, 0xFFFFFFFFu);  // 000C4976 mov dword ptr [eax+0xCC], 0xFFFFFFFF
        c.ebp = Pop(c);  // 000C4980 pop ebp
        c.esp = c.esp + 0x8u;  // 000C4981 add esp, 0x08
        return Ret(c);  // 000C4984 ret
    }
    Push(c, c.ebx);  // 000C4985 push ebx
    c.ebx = R32(c.esi);  // 000C4986 mov ebx, [esi]
    Push(c, c.edi);  // 000C4988 push edi
    c.edi = R32(c.esi + 0x8u);  // 000C4989 mov edi, [esi+0x08]
    c.edi = c.edi | c.ebx;  // 000C498C or edi, ebx
    c.ebx = R32(c.esi + 0xCu);  // 000C498E mov ebx, [esi+0x0C]
    c.ebx = c.ebx | R32(c.esi + 0x4u);  // 000C4991 or ebx, [esi+0x04]
    c.edx = c.esi + 0x10u;  // 000C4994 lea edx, [esi+0x10]
    c.esi = R32(c.eax + 0xCu);  // 000C4997 mov esi, [eax+0x0C]
    W32(c.eax + 0xCCu, c.ebp);  // 000C499A mov [eax+0xCC], ebp
    c.ebp = R32(c.eax + 0x8u);  // 000C49A0 mov ebp, [eax+0x08]
    c.esi = c.esi | c.ebx;  // 000C49A3 or esi, ebx
    c.ecx = c.eax + 0x10u;  // 000C49A5 lea ecx, [eax+0x10]
    c.ebp = c.ebp | c.edi;  // 000C49A8 or ebp, edi
    W32(c.eax + 0xCu, c.esi);  // 000C49AA mov [eax+0x0C], esi
    W32(c.esp + 0x10u, c.edx);  // 000C49AD mov [esp+0x10], edx
    c.esi = 0u;  // 000C49B1 xor esi, esi
    c.edx = c.edx - c.ecx;  // 000C49B3 sub edx, ecx
    W32(c.eax + 0x8u, c.ebp);  // 000C49B5 mov [eax+0x08], ebp
    c.ebp = c.ecx + 0x4u;  // 000C49B8 lea ebp, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 000C49BB mov [esp+0x14], edx
loc_000C49C0:
    c.eax = 0x1u;  // 000C49C0 mov eax, 0x01
    c.edx = 0u;  // 000C49C5 xor edx, edx
    c.ecx = c.esi;  // 000C49C7 mov ecx, esi
    CallAt(c, 0x001F1220, 0x000C49CE);  // 000C49C9 call 0x001F1220
    c.eax = c.eax & c.edi;  // 000C49CE and eax, edi
    c.edx = c.edx & c.ebx;  // 000C49D0 and edx, ebx
    c.eax = c.eax | c.edx;  // 000C49D2 or eax, edx
    if (c.eax != 0) {  // 000C49D4 jz 0x000C49E0
        c.ecx = R32(c.esp + 0x10u);  // 000C49D6 mov ecx, [esp+0x10]
        c.edx = R32(c.ecx + c.esi * 4);  // 000C49DA mov edx, [ecx+esi*4]
        W32(c.ebp - 0x4u, c.edx);  // 000C49DD mov [ebp-0x04], edx
    }
    c.ecx = c.esi + 0x1u;  // 000C49E0 lea ecx, [esi+0x01]
    c.eax = 0x1u;  // 000C49E3 mov eax, 0x01
    c.edx = 0u;  // 000C49E8 xor edx, edx
    CallAt(c, 0x001F1220, 0x000C49EF);  // 000C49EA call 0x001F1220
    c.eax = c.eax & c.edi;  // 000C49EF and eax, edi
    c.edx = c.edx & c.ebx;  // 000C49F1 and edx, ebx
    c.eax = c.eax | c.edx;  // 000C49F3 or eax, edx
    if (c.eax != 0) {  // 000C49F5 jz 0x000C4A01
        c.eax = R32(c.esp + 0x14u);  // 000C49F7 mov eax, [esp+0x14]
        c.ecx = R32(c.eax + c.ebp * 1);  // 000C49FB mov ecx, [eax+ebp*1]
        W32(c.ebp, c.ecx);  // 000C49FE mov [ebp], ecx
    }
    c.esi = c.esi + 0x2u;  // 000C4A01 add esi, 0x02
    c.ebp = c.ebp + 0x8u;  // 000C4A04 add ebp, 0x08
    if (int32_t(c.esi) < int32_t(0x2Eu)) goto loc_000C49C0;  // 000C4A0A jl 0x000C49C0
    c.edi = Pop(c);  // 000C4A0C pop edi
    c.ebx = Pop(c);  // 000C4A0D pop ebx
loc_000C4A0E:
    c.esi = Pop(c);  // 000C4A0E pop esi
    c.ebp = Pop(c);  // 000C4A0F pop ebp
    c.esp = c.esp + 0x8u;  // 000C4A10 add esp, 0x08
    return Ret(c);  // 000C4A13 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000C4910) { decomp::exact::SndVoice_SetSource(ctx); }

// stdcall: the channels (ret 4)
DECOMP_FUNC(002C8C20) {
    ctx.eax = decomp::S_UpdateChannels(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// stdcall: the manager (ret 4)
DECOMP_FUNC(002C8F60) {
    ctx.eax = decomp::S_CheckWaveBankNotifies(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the reference in eax, the volume in xmm0
DECOMP_FUNC(002BD140) {
    ctx.eax = decomp::S_SetHandleVolume(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the channel in eax
namespace decomp::exact {
// a channel's (eax) parameters given to its voice again: volume (+0x10 times the base +0x1c, parameter 0), pitch
// (+0xc, 1), the distances (+0x14, +0x18 as 0x19 and 0x1a) and 4.0 as 0x1c (that one also with no voice), then its
// position: the source's (+0x28) origin (+0x30) or else its owner's (+0x20 in the 0x540 pool at 0x97a968; +0x140),
// and a velocity from 0x82e110, all through locals of an aligned ebp frame. eax as the code leaves it
static void S_ReapplyChannelParams(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002C31A0 push ebp
    c.ebp = c.esp;  // 002C31A1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002C31A3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 002C31A6 sub esp, 0x28
    Push(c, c.esi);  // 002C31A9 push esi
    c.esi = c.eax;  // 002C31AA mov esi, eax
    c.eax = R32(c.esi);  // 002C31AC mov eax, [esi]
    ua = c.eax; ub = 0xFFFFFFFFu;
    Push(c, c.edi);  // 002C31B1 push edi
    if (ua == ub) goto loc_002C33F3;  // 002C31B2 jz 0x002C33F3
    LoadSS(c, 0, R32(c.esi + 0x10u));  // 002C31B8 movss xmm0, dword ptr [esi+0x10]
    LoadSS(c, 1, R32(c.esi + 0x1Cu));  // 002C31BD movss xmm1, dword ptr [esi+0x1C]
    Push(c, c.ecx);  // 002C31C2 push ecx
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002C31C3 mulss xmm1, xmm0
    W32(c.esp, c.xmm[1].u[0]);  // 002C31C7 movss [esp], xmm1
    Push(c, 0x0u);  // 002C31CC push 0x00
    Push(c, c.eax);  // 002C31CE push eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002C31CF movss [esp+0x1C], xmm0
    CallAt(c, 0x000C44F0, 0x002C31DA);  // 002C31D5 call 0x000C44F0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 002C31DA movss xmm0, dword ptr [esp+0x1C]
    c.eax = R32(c.esi);  // 002C31E0 mov eax, [esi]
    c.esp = c.esp + 0xCu;  // 002C31E2 add esp, 0x0C
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esi + 0x10u, c.xmm[0].u[0]);  // 002C31E8 movss [esi+0x10], xmm0
    LoadSS(c, 0, R32(c.esi + 0xCu));  // 002C31ED movss xmm0, dword ptr [esi+0x0C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002C31F2 movss [esp+0x0C], xmm0
    if (ua != ub) {  // 002C31F8 jz 0x002C3215
        c.ecx = R32(c.esp + 0xCu);  // 002C31FA mov ecx, [esp+0x0C]
        Push(c, c.ecx);  // 002C31FE push ecx
        Push(c, 0x1u);  // 002C31FF push 0x01
        Push(c, c.eax);  // 002C3201 push eax
        CallAt(c, 0x000C44F0, 0x002C3207);  // 002C3202 call 0x000C44F0
        LoadSS(c, 0, R32(c.esp + 0x18u));  // 002C3207 movss xmm0, dword ptr [esp+0x18]
        c.esp = c.esp + 0xCu;  // 002C320D add esp, 0x0C
        W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 002C3210 movss [esi+0x0C], xmm0
    }
    LoadSS(c, 0, R32(c.esi + 0x18u));  // 002C3215 movss xmm0, dword ptr [esi+0x18]
    c.eax = R32(c.esi);  // 002C321A mov eax, [esi]
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002C321F movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esi + 0x14u));  // 002C3225 movss xmm0, dword ptr [esi+0x14]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002C322A movss [esp+0x0C], xmm0
    if (ua != ub) {  // 002C3230 jz 0x002C3276
        c.edx = R32(c.esp + 0xCu);  // 002C3232 mov edx, [esp+0x0C]
        Push(c, c.edx);  // 002C3236 push edx
        Push(c, 0x19u);  // 002C3237 push 0x19
        Push(c, c.eax);  // 002C3239 push eax
        CallAt(c, 0x000C44F0, 0x002C323F);  // 002C323A call 0x000C44F0
        c.eax = R32(c.esp + 0x1Cu);  // 002C323F mov eax, [esp+0x1C]
        c.ecx = R32(c.esi);  // 002C3243 mov ecx, [esi]
        Push(c, c.eax);  // 002C3245 push eax
        Push(c, 0x1Au);  // 002C3246 push 0x1A
        Push(c, c.ecx);  // 002C3248 push ecx
        CallAt(c, 0x000C44F0, 0x002C324E);  // 002C3249 call 0x000C44F0
        c.edx = R32(c.esi);  // 002C324E mov edx, [esi]
        Push(c, 0x40800000u);  // 002C3250 push 0x40800000
        Push(c, 0x1Cu);  // 002C3255 push 0x1C
        Push(c, c.edx);  // 002C3257 push edx
        CallAt(c, 0x000C44F0, 0x002C325D);  // 002C3258 call 0x000C44F0
        LoadSS(c, 0, R32(c.esp + 0x30u));  // 002C325D movss xmm0, dword ptr [esp+0x30]
        W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 002C3263 movss [esi+0x14], xmm0
        LoadSS(c, 0, R32(c.esp + 0x34u));  // 002C3268 movss xmm0, dword ptr [esp+0x34]
        c.esp = c.esp + 0x24u;  // 002C326E add esp, 0x24
        W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 002C3271 movss [esi+0x18], xmm0
    }
    c.eax = R32(c.esi);  // 002C3276 mov eax, [esi]
    Push(c, 0x40800000u);  // 002C3278 push 0x40800000
    Push(c, 0x1Cu);  // 002C327D push 0x1C
    Push(c, c.eax);  // 002C327F push eax
    CallAt(c, 0x000C44F0, 0x002C3285);  // 002C3280 call 0x000C44F0
    c.ecx = R32(c.esi + 0x20u);  // 002C3285 mov ecx, [esi+0x20]
    c.eax = c.ecx;  // 002C3288 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002C328A and eax, 0xFFF
    c.esp = c.esp + 0xCu;  // 002C328F add esp, 0x0C
    c.edx = 0u;  // 002C3292 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002C32B0;  // 002C3299 jnl 0x002C32B0
    c.edi = R32(c.eax * 8 + 0x97A96Cu);  // 002C329B mov edi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002C32A2 shr ecx, 0x0C
    if (c.ecx != c.edi) goto loc_002C32B0;  // 002C32A7 jnz 0x002C32B0
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 002C32A9 mov edx, [eax*8+0x97A968]
loc_002C32B0:
    c.eax = R32(c.esi + 0x28u);  // 002C32B0 mov eax, [esi+0x28]
    if (c.eax == 0) {  // 002C32B5 jnz 0x002C335E
        if (c.edx != 0) {  // 002C32BD jz 0x002C3356
            c.edx = c.edx + 0x140u;  // 002C32C3 add edx, 0x140
            c.ecx = R32(c.edx);  // 002C32C9 mov ecx, [edx]
            c.eax = R32(c.edx + 0x4u);  // 002C32CB mov eax, [edx+0x04]
            W32(c.esp + 0x20u, c.ecx);  // 002C32CE mov [esp+0x20], ecx
            c.ecx = R32(c.edx + 0x8u);  // 002C32D2 mov ecx, [edx+0x08]
            c.edx = R32(c.edx + 0xCu);  // 002C32D5 mov edx, [edx+0x0C]
            W32(c.esp + 0x24u, c.eax);  // 002C32D8 mov [esp+0x24], eax
            c.eax = R32(c.esi);  // 002C32DC mov eax, [esi]
            ua = c.eax; ub = 0xFFFFFFFFu;
            W32(c.esp + 0x28u, c.ecx);  // 002C32E1 mov [esp+0x28], ecx
            W32(c.esp + 0x2Cu, c.edx);  // 002C32E5 mov [esp+0x2C], edx
            if (ua != ub) {  // 002C32E9 jz 0x002C331D
                LoadSS(c, 0, R32(c.esp + 0x20u));  // 002C32EB movss xmm0, dword ptr [esp+0x20]
                W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002C32F1 movss [esp+0x14], xmm0
                LoadSS(c, 0, R32(c.esp + 0x24u));  // 002C32F7 movss xmm0, dword ptr [esp+0x24]
                c.ecx = c.esp + 0x14u;  // 002C32FD lea ecx, [esp+0x14]
                Push(c, c.ecx);  // 002C3301 push ecx
                W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002C3302 movss [esp+0x1C], xmm0
                LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 002C3308 movss xmm0, dword ptr [esp+0x2C]
                Push(c, c.eax);  // 002C330E push eax
                W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002C330F movss [esp+0x24], xmm0
                CallAt(c, 0x000C4690, 0x002C331A);  // 002C3315 call 0x000C4690
                c.esp = c.esp + 0x8u;  // 002C331A add esp, 0x08
            }
            c.edx = R32(0x82E110u);  // 002C331D mov edx, [0x0082E110]
            c.esi = R32(c.esi);  // 002C3323 mov esi, [esi]
            ua = c.esi; ub = 0xFFFFFFFFu;
            c.eax = R32(0x82E114u);  // 002C3328 mov eax, [0x0082E114]
            c.ecx = R32(0x82E118u);  // 002C332D mov ecx, [0x0082E118]
            W32(c.esp + 0x20u, c.edx);  // 002C3333 mov [esp+0x20], edx
            c.edx = R32(0x82E11Cu);  // 002C3337 mov edx, [0x0082E11C]
            W32(c.esp + 0x24u, c.eax);  // 002C333D mov [esp+0x24], eax
            W32(c.esp + 0x28u, c.ecx);  // 002C3341 mov [esp+0x28], ecx
            W32(c.esp + 0x2Cu, c.edx);  // 002C3345 mov [esp+0x2C], edx
            if (ua == ub) goto loc_002C33F3;  // 002C3349 jz 0x002C33F3
            c.eax = c.esp + 0x14u;  // 002C334F lea eax, [esp+0x14]
            Push(c, c.eax);  // 002C3353 push eax
            goto loc_002C33C6;  // 002C3354 jmp 0x002C33C6
        }
        if (c.eax == 0) goto loc_002C33F3;  // 002C3358 jz 0x002C33F3
    }
    c.ecx = R32(c.esi);  // 002C335E mov ecx, [esi]
    if (c.ecx != 0xFFFFFFFFu) {  // 002C3363 jz 0x002C3394
        LoadSS(c, 0, R32(c.eax + 0x30u));  // 002C3365 movss xmm0, dword ptr [eax+0x30]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002C336A movss [esp+0x14], xmm0
        LoadSS(c, 0, R32(c.eax + 0x34u));  // 002C3370 movss xmm0, dword ptr [eax+0x34]
        c.edx = c.esp + 0x14u;  // 002C3375 lea edx, [esp+0x14]
        Push(c, c.edx);  // 002C3379 push edx
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002C337A movss [esp+0x1C], xmm0
        LoadSS(c, 0, R32(c.eax + 0x38u));  // 002C3380 movss xmm0, dword ptr [eax+0x38]
        Push(c, c.ecx);  // 002C3385 push ecx
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002C3386 movss [esp+0x24], xmm0
        CallAt(c, 0x000C4690, 0x002C3391);  // 002C338C call 0x000C4690
        c.esp = c.esp + 0x8u;  // 002C3391 add esp, 0x08
    }
    c.eax = R32(0x82E110u);  // 002C3394 mov eax, [0x0082E110]
    c.esi = R32(c.esi);  // 002C3399 mov esi, [esi]
    ua = c.esi; ub = 0xFFFFFFFFu;
    c.ecx = R32(0x82E114u);  // 002C339E mov ecx, [0x0082E114]
    c.edx = R32(0x82E118u);  // 002C33A4 mov edx, [0x0082E118]
    W32(c.esp + 0x20u, c.eax);  // 002C33AA mov [esp+0x20], eax
    c.eax = R32(0x82E11Cu);  // 002C33AE mov eax, [0x0082E11C]
    W32(c.esp + 0x24u, c.ecx);  // 002C33B3 mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.edx);  // 002C33B7 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 002C33BB mov [esp+0x2C], eax
    if (ua == ub) goto loc_002C33F3;  // 002C33BF jz 0x002C33F3
    c.ecx = c.esp + 0x14u;  // 002C33C1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 002C33C5 push ecx
loc_002C33C6:
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 002C33C6 movss xmm0, dword ptr [esp+0x24]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002C33CC movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002C33D2 movss xmm0, dword ptr [esp+0x28]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002C33D8 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 002C33DE movss xmm0, dword ptr [esp+0x2C]
    Push(c, c.esi);  // 002C33E4 push esi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002C33E5 movss [esp+0x24], xmm0
    CallAt(c, 0x000C47D0, 0x002C33F0);  // 002C33EB call 0x000C47D0
    c.esp = c.esp + 0x8u;  // 002C33F0 add esp, 0x08
loc_002C33F3:
    c.edi = Pop(c);  // 002C33F3 pop edi
    c.esi = Pop(c);  // 002C33F4 pop esi
    c.esp = c.ebp;  // 002C33F5 mov esp, ebp
    c.ebp = Pop(c);  // 002C33F7 pop ebp
    return Ret(c);  // 002C33F8 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C31A0) { decomp::exact::S_ReapplyChannelParams(ctx); }

// the reference in eax; stdcall: the name (ret 4)
DECOMP_FUNC(002CE520) {
    ctx.eax = decomp::Music_Play(ctx.eax, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

namespace decomp::exact {
// the listener's axes rebuilt from its forward (mix state +0xc0) and up (+0xcc) vectors: right = up x forward, then
// up' = right x forward... each normalized (Snd_NormalizeVector) into 0x91f654 (right), 0x91f660, 0x91f66c, and the
// two speaker direction vectors (0x8bd668, 0x8bd688) put into listener space (0x8bd678, 0x8bd698). eax 0x91f66c, xmm0
// as the code leaves it
static void Snd_UpdateListenerAxis(X86Context& c) {
    Push(c, c.esi);  // 000C85C0 push esi
    CallAt(c, 0x000C6390, 0x000C85C6);  // 000C85C1 call 0x000C6390
    c.esi = c.eax;  // 000C85C6 mov esi, eax
    LoadSS(c, 0, R32(c.esi + 0xD0u));  // 000C85C8 movss xmm0, dword ptr [esi+0xD0]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0xC8u);  // 000C85D0 mulss xmm0, [esi+0xC8]
    LoadSS(c, 1, R32(c.esi + 0xD4u));  // 000C85D8 movss xmm1, dword ptr [esi+0xD4]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi + 0xC4u);  // 000C85E0 mulss xmm1, [esi+0xC4]
    c.esi = c.esi + 0x8u;  // 000C85E8 add esi, 0x08
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000C85EB subss xmm0, xmm1
    W32(0x91F654u, c.xmm[0].u[0]);  // 000C85EF movss [0x0091F654], xmm0
    LoadSS(c, 0, R32(c.esi + 0xCCu));  // 000C85F7 movss xmm0, dword ptr [esi+0xCC]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0xB8u);  // 000C85FF mulss xmm0, [esi+0xB8]
    LoadSS(c, 1, R32(c.esi + 0xC0u));  // 000C8607 movss xmm1, dword ptr [esi+0xC0]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi + 0xC4u);  // 000C860F mulss xmm1, [esi+0xC4]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000C8617 subss xmm0, xmm1
    W32(0x91F658u, c.xmm[0].u[0]);  // 000C861B movss [0x0091F658], xmm0
    LoadSS(c, 0, R32(c.esi + 0xC4u));  // 000C8623 movss xmm0, dword ptr [esi+0xC4]
    LoadSS(c, 1, R32(c.esi + 0xC8u));  // 000C862B movss xmm1, dword ptr [esi+0xC8]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0xBCu);  // 000C8633 mulss xmm0, [esi+0xBC]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi + 0xB8u);  // 000C863B mulss xmm1, [esi+0xB8]
    c.ecx = 0x91F654u;  // 000C8643 mov ecx, 0x91F654
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000C8648 subss xmm0, xmm1
    c.eax = c.ecx;  // 000C864C mov eax, ecx
    W32(0x91F65Cu, c.xmm[0].u[0]);  // 000C864E movss [0x0091F65C], xmm0
    CallAt(c, 0x000C7EA0, 0x000C865B);  // 000C8656 call 0x000C7EA0
    LoadSS(c, 1, R32(0x91F65Cu));  // 000C865B movss xmm1, dword ptr [0x0091F65C]
    LoadSS(c, 2, R32(0x91F658u));  // 000C8663 movss xmm2, dword ptr [0x0091F658]
    c.xmm[0] = c.xmm[1];  // 000C866B movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0xBCu);  // 000C866E mulss xmm0, [esi+0xBC]
    c.xmm[3] = c.xmm[2];  // 000C8676 movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.esi + 0xC0u);  // 000C8679 mulss xmm3, [esi+0xC0]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 000C8681 subss xmm0, xmm3
    W32(0x91F660u, c.xmm[0].u[0]);  // 000C8685 movss [0x0091F660], xmm0
    LoadSS(c, 0, R32(0x91F654u));  // 000C868D movss xmm0, dword ptr [0x0091F654]
    LoadSS(c, 4, R32(c.esi + 0xB8u));  // 000C8695 movss xmm4, dword ptr [esi+0xB8]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 000C869D mulss xmm4, xmm1
    c.xmm[3] = c.xmm[0];  // 000C86A1 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.esi + 0xC0u);  // 000C86A4 mulss xmm3, [esi+0xC0]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 000C86AC subss xmm3, xmm4
    W32(0x91F664u, c.xmm[3].u[0]);  // 000C86B0 movss [0x0091F664], xmm3
    LoadSS(c, 1, R32(c.esi + 0xB8u));  // 000C86B8 movss xmm1, dword ptr [esi+0xB8]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0xBCu);  // 000C86C0 mulss xmm0, [esi+0xBC]
    c.ecx = 0x91F660u;  // 000C86C8 mov ecx, 0x91F660
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 000C86CD mulss xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000C86D1 subss xmm1, xmm0
    c.eax = c.ecx;  // 000C86D5 mov eax, ecx
    W32(0x91F668u, c.xmm[1].u[0]);  // 000C86D7 movss [0x0091F668], xmm1
    CallAt(c, 0x000C7EA0, 0x000C86E4);  // 000C86DF call 0x000C7EA0
    LoadSS(c, 1, R32(0x91F668u));  // 000C86E4 movss xmm1, dword ptr [0x0091F668]
    LoadSS(c, 0, R32(0x91F664u));  // 000C86EC movss xmm0, dword ptr [0x0091F664]
    LoadSS(c, 4, R32(0x91F65Cu));  // 000C86F4 movss xmm4, dword ptr [0x0091F65C]
    LoadSS(c, 3, R32(0x91F658u));  // 000C86FC movss xmm3, dword ptr [0x0091F658]
    c.xmm[5] = c.xmm[0];  // 000C8704 movaps xmm5, xmm0
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];  // 000C8707 mulss xmm5, xmm4
    c.xmm[2] = c.xmm[1];  // 000C870B movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 000C870E mulss xmm2, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[5].f[0];  // 000C8712 subss xmm2, xmm5
    W32(0x91F66Cu, c.xmm[2].u[0]);  // 000C8716 movss [0x0091F66C], xmm2
    LoadSS(c, 2, R32(0x91F660u));  // 000C871E movss xmm2, dword ptr [0x0091F660]
    c.xmm[5] = c.xmm[2];  // 000C8726 movaps xmm5, xmm2
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];  // 000C8729 mulss xmm5, xmm4
    LoadSS(c, 4, R32(0x91F654u));  // 000C872D movss xmm4, dword ptr [0x0091F654]
    c.ecx = 0x91F66Cu;  // 000C8735 mov ecx, 0x91F66C
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];  // 000C873A mulss xmm1, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 000C873E mulss xmm0, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[1].f[0];  // 000C8742 subss xmm5, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 000C8746 mulss xmm2, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 000C874A subss xmm0, xmm2
    c.eax = c.ecx;  // 000C874E mov eax, ecx
    W32(0x91F670u, c.xmm[5].u[0]);  // 000C8750 movss [0x0091F670], xmm5
    W32(0x91F674u, c.xmm[0].u[0]);  // 000C8758 movss [0x0091F674], xmm0
    CallAt(c, 0x000C7EA0, 0x000C8765);  // 000C8760 call 0x000C7EA0
    LoadSS(c, 0, R32(0x91F66Cu));  // 000C8765 movss xmm0, dword ptr [0x0091F66C]
    LoadSS(c, 6, R32(0x91F660u));  // 000C876D movss xmm6, dword ptr [0x0091F660]
    LoadSS(c, 4, R32(0x8BD66Cu));  // 000C8775 movss xmm4, dword ptr [0x008BD66C]
    LoadSS(c, 5, R32(0x8BD670u));  // 000C877D movss xmm5, dword ptr [0x008BD670]
    LoadSS(c, 3, R32(0x8BD668u));  // 000C8785 movss xmm3, dword ptr [0x008BD668]
    c.xmm[1] = c.xmm[0];  // 000C878D movaps xmm1, xmm0
    c.xmm[2] = c.xmm[6];  // 000C8790 movaps xmm2, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[5].f[0];  // 000C8793 mulss xmm1, xmm5
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 000C8797 mulss xmm2, xmm4
    LoadSS(c, 7, R32(0x91F664u));  // 000C879B movss xmm7, dword ptr [0x0091F664]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 000C87A3 addss xmm1, xmm2
    LoadSS(c, 2, R32(0x91F654u));  // 000C87A7 movss xmm2, dword ptr [0x0091F654]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 000C87AF mulss xmm2, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 000C87B3 addss xmm1, xmm2
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[4].f[0];  // 000C87B7 mulss xmm7, xmm4
    W32(0x8BD678u, c.xmm[1].u[0]);  // 000C87BB movss [0x008BD678], xmm1
    LoadSS(c, 1, R32(0x91F670u));  // 000C87C3 movss xmm1, dword ptr [0x0091F670]
    c.xmm[2] = c.xmm[1];  // 000C87CB movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[5].f[0];  // 000C87CE mulss xmm2, xmm5
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[7].f[0];  // 000C87D2 addss xmm2, xmm7
    LoadSS(c, 7, R32(0x91F658u));  // 000C87D6 movss xmm7, dword ptr [0x0091F658]
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[3].f[0];  // 000C87DE mulss xmm7, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[7].f[0];  // 000C87E2 addss xmm2, xmm7
    W32(0x8BD67Cu, c.xmm[2].u[0]);  // 000C87E6 movss [0x008BD67C], xmm2
    LoadSS(c, 2, R32(0x91F674u));  // 000C87EE movss xmm2, dword ptr [0x0091F674]
    c.xmm[7] = c.xmm[2];  // 000C87F6 movaps xmm7, xmm2
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[5].f[0];  // 000C87F9 mulss xmm7, xmm5
    LoadSS(c, 5, R32(0x91F668u));  // 000C87FD movss xmm5, dword ptr [0x0091F668]
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];  // 000C8805 mulss xmm5, xmm4
    LoadSS(c, 4, R32(0x91F65Cu));  // 000C8809 movss xmm4, dword ptr [0x0091F65C]
    c.xmm[7].f[0] = c.xmm[7].f[0] + c.xmm[5].f[0];  // 000C8811 addss xmm7, xmm5
    c.xmm[5] = c.xmm[4];  // 000C8815 movaps xmm5, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[3].f[0];  // 000C8818 mulss xmm5, xmm3
    LoadSS(c, 3, R32(0x8BD688u));  // 000C881C movss xmm3, dword ptr [0x008BD688]
    c.xmm[7].f[0] = c.xmm[7].f[0] + c.xmm[5].f[0];  // 000C8824 addss xmm7, xmm5
    LoadSS(c, 5, R32(0x8BD68Cu));  // 000C8828 movss xmm5, dword ptr [0x008BD68C]
    W32(0x8BD680u, c.xmm[7].u[0]);  // 000C8830 movss [0x008BD680], xmm7
    LoadSS(c, 7, R32(0x8BD690u));  // 000C8838 movss xmm7, dword ptr [0x008BD690]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[7].f[0];  // 000C8840 mulss xmm0, xmm7
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[5].f[0];  // 000C8844 mulss xmm6, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 000C8848 addss xmm0, xmm6
    LoadSS(c, 6, R32(0x91F654u));  // 000C884C movss xmm6, dword ptr [0x0091F654]
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[3].f[0];  // 000C8854 mulss xmm6, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[6].f[0];  // 000C8858 addss xmm0, xmm6
    W32(0x8BD698u, c.xmm[0].u[0]);  // 000C885C movss [0x008BD698], xmm0
    LoadSS(c, 0, R32(0x91F664u));  // 000C8864 movss xmm0, dword ptr [0x0091F664]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[5].f[0];  // 000C886C mulss xmm0, xmm5
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[7].f[0];  // 000C8870 mulss xmm1, xmm7
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 000C8874 addss xmm1, xmm0
    LoadSS(c, 0, R32(0x91F658u));  // 000C8878 movss xmm0, dword ptr [0x0091F658]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 000C8880 mulss xmm0, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 000C8884 addss xmm1, xmm0
    LoadSS(c, 0, R32(0x91F668u));  // 000C8888 movss xmm0, dword ptr [0x0091F668]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[7].f[0];  // 000C8890 mulss xmm2, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[5].f[0];  // 000C8894 mulss xmm0, xmm5
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 000C8898 addss xmm2, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 000C889C mulss xmm4, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[4].f[0];  // 000C88A0 addss xmm2, xmm4
    W32(0x8BD69Cu, c.xmm[1].u[0]);  // 000C88A4 movss [0x008BD69C], xmm1
    W32(0x8BD6A0u, c.xmm[2].u[0]);  // 000C88AC movss [0x008BD6A0], xmm2
    c.esi = Pop(c);  // 000C88B4 pop esi
    return Ret(c);  // 000C88B5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000C85C0) { decomp::exact::Snd_UpdateListenerAxis(ctx); }

// the menu in eax
DECOMP_FUNC(0031E3B0) {
    ctx.eax = decomp::SoundMenu_UpdateSliders(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
static void SndArena_EmptyStub(X86Context& c) {
    return Ret(c);  // 000C7010 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000C7010) { decomp::exact::SndArena_EmptyStub(ctx); }

DECOMP_FUNC(000C72F0) {
    decomp::SndSys_EmptyStub();
    decomp::ReturnCdecl(ctx);
}

// cdecl, arguments ignored
DECOMP_FUNC(000CB0F0) {
    decomp::Snd_Printf();
    decomp::ReturnCdecl(ctx);
}

// thiscall: the menu in ecx
DECOMP_FUNC(0031E710) {
    ctx.eax = decomp::SoundMenu_Draw(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000CB200) {
    ctx.eax = decomp::Snd_UpdateTime();
    decomp::ReturnCdecl(ctx);
}

// cdecl: the counts (or 0)
DECOMP_FUNC(000C35A0) {
    ctx.eax = decomp::SndVoice_AllocPools(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the load request
namespace decomp::exact {
// a loaded sound bank relocated (the load request's bank at +0x18): the request's base, data base (+0x14) and stream
// base (+0x20) kept in the bank (+0x80, +0x84, +0x88), its not-streamed flag (+0x8c, from bit 1 of +4); the bank's
// entry, offset, name and string tables (+0x44, +0x54, +0x5c, +0x64) made pointers (-1 is none); its two data
// offsets (+0x10, +0x18) moved to the data base. Each entry (0x28 bytes, +0x40 of them): the base (+0x24), its group
// found by name (+0x10), its name (+0), its parameter set (+0x14) and names (+0x18) made pointers, its data offset
// (+0x1c) moved to the data or stream base (bit 1 of +5), its looping flag (bit 0) dropped for a one-shot (+6); when
// the volume scaling is on (0x8bed10), each new parameter set's volume (mask bit 0) scaled by 0x8bed0c. The request
// argument slot is the loop counter; eax as the code leaves it
static void SndBank_Relocate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 000C8DE0 sub esp, 0x0C
    c.eax = R32(0x8BED10u);  // 000C8DE3 mov eax, [0x008BED10]
    LoadSS(c, 0, R32(0x8BED0Cu));  // 000C8DE8 movss xmm0, dword ptr [0x008BED0C]
    Push(c, c.ebp);  // 000C8DF0 push ebp
    W32(c.esp + 0x8u, c.eax);  // 000C8DF1 mov [esp+0x08], eax
    c.eax = R32(c.esp + 0x14u);  // 000C8DF5 mov eax, [esp+0x14]
    c.ecx = R32(c.eax + 0x10u);  // 000C8DF9 mov ecx, [eax+0x10]
    Push(c, c.esi);  // 000C8DFC push esi
    c.esi = R32(c.eax + 0x18u);  // 000C8DFD mov esi, [eax+0x18]
    W32(c.esi + 0x80u, c.ecx);  // 000C8E00 mov [esi+0x80], ecx
    c.edx = R32(c.eax + 0x14u);  // 000C8E06 mov edx, [eax+0x14]
    W32(c.esi + 0x84u, c.edx);  // 000C8E09 mov [esi+0x84], edx
    c.ecx = R32(c.eax + 0x20u);  // 000C8E0F mov ecx, [eax+0x20]
    W32(c.esi + 0x88u, c.ecx);  // 000C8E12 mov [esi+0x88], ecx
    c.edx = R32(c.eax + 0x4u);  // 000C8E18 mov edx, [eax+0x04]
    c.eax = R32(c.esi + 0x44u);  // 000C8E1B mov eax, [esi+0x44]
    c.edx = c.edx >> 1u;  // 000C8E1E shr edx, 0x01
    SetLow8(c.edx, ~(c.edx & 0xFF));  // 000C8E20 not dl
    c.ebp = 0u;  // 000C8E22 xor ebp, ebp
    SetLow8(c.edx, (c.edx & 0xFF) & 0x1u);  // 000C8E24 and dl, 0x01
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000C8E2A movss [esp+0x10], xmm0
    W32(c.esp + 0x8u, c.ebp);  // 000C8E30 mov [esp+0x08], ebp
    W8(c.esi + 0x8Cu, uint8_t((c.edx & 0xFF)));  // 000C8E34 mov byte ptr [esi+0x8C], dl
    if (ua != ub) {  // 000C8E3A jz 0x000C8E40
        c.eax = c.eax + c.esi;  // 000C8E3C add eax, esi
        goto loc_000C8E42;  // 000C8E3E jmp 0x000C8E42
    }
    c.eax = 0u;  // 000C8E40 xor eax, eax
loc_000C8E42:
    W32(c.esi + 0x44u, c.eax);  // 000C8E42 mov [esi+0x44], eax
    c.eax = R32(c.esi + 0x54u);  // 000C8E45 mov eax, [esi+0x54]
    if (c.eax != 0xFFFFFFFFu) {  // 000C8E4B jz 0x000C8E51
        c.eax = c.eax + c.esi;  // 000C8E4D add eax, esi
        goto loc_000C8E53;  // 000C8E4F jmp 0x000C8E53
    }
    c.eax = 0u;  // 000C8E51 xor eax, eax
loc_000C8E53:
    W32(c.esi + 0x54u, c.eax);  // 000C8E53 mov [esi+0x54], eax
    c.eax = R32(c.esi + 0x5Cu);  // 000C8E56 mov eax, [esi+0x5C]
    if (c.eax != 0xFFFFFFFFu) {  // 000C8E5C jz 0x000C8E62
        c.eax = c.eax + c.esi;  // 000C8E5E add eax, esi
        goto loc_000C8E64;  // 000C8E60 jmp 0x000C8E64
    }
    c.eax = 0u;  // 000C8E62 xor eax, eax
loc_000C8E64:
    W32(c.esi + 0x5Cu, c.eax);  // 000C8E64 mov [esi+0x5C], eax
    c.eax = R32(c.esi + 0x64u);  // 000C8E67 mov eax, [esi+0x64]
    if (c.eax != 0xFFFFFFFFu) {  // 000C8E6D jz 0x000C8E73
        c.eax = c.eax + c.esi;  // 000C8E6F add eax, esi
        goto loc_000C8E75;  // 000C8E71 jmp 0x000C8E75
    }
    c.eax = 0u;  // 000C8E73 xor eax, eax
loc_000C8E75:
    c.edx = R32(c.esi + 0x18u);  // 000C8E75 mov edx, [esi+0x18]
    c.ecx = R32(c.esi + 0x10u);  // 000C8E78 mov ecx, [esi+0x10]
    W32(c.esi + 0x64u, c.eax);  // 000C8E7B mov [esi+0x64], eax
    c.eax = R32(c.esi + 0x84u);  // 000C8E7E mov eax, [esi+0x84]
    c.edx = c.edx + c.eax;  // 000C8E84 add edx, eax
    c.ecx = c.ecx + c.eax;  // 000C8E86 add ecx, eax
    ua = R32(c.esi + 0x40u); ub = c.ebp;
    W32(c.esi + 0x18u, c.edx);  // 000C8E8B mov [esi+0x18], edx
    W32(c.esi + 0x10u, c.ecx);  // 000C8E8E mov [esi+0x10], ecx
    W32(c.esp + 0x18u, c.ebp);  // 000C8E91 mov [esp+0x18], ebp
    if (int32_t(ua) <= int32_t(ub)) goto loc_000C8F99;  // 000C8E95 jle 0x000C8F99
    Push(c, c.ebx);  // 000C8E9B push ebx
    Push(c, c.edi);  // 000C8E9C push edi
    c.ecx = c.ecx;  // 000C8E9D lea ecx, [ecx]
loc_000C8EA0:
    c.edi = R32(c.esi + 0x44u);  // 000C8EA0 mov edi, [esi+0x44]
    c.eax = R32(c.esi + 0x80u);  // 000C8EA3 mov eax, [esi+0x80]
    c.edi = c.edi + c.ebp;  // 000C8EA9 add edi, ebp
    W32(c.edi + 0x24u, c.eax);  // 000C8EAB mov [edi+0x24], eax
    c.eax = R32(c.esi + 0x64u);  // 000C8EAE mov eax, [esi+0x64]
    if (c.eax == 0) goto loc_000C8ECC;  // 000C8EB3 jz 0x000C8ECC
    c.ecx = R32(c.edi + 0x10u);  // 000C8EB5 mov ecx, [edi+0x10]
    if (c.ecx == 0xFFFFFFFFu) goto loc_000C8ECC;  // 000C8EBB jz 0x000C8ECC
    c.eax = c.eax + c.ecx;  // 000C8EBD add eax, ecx
    if (c.eax == 0) goto loc_000C8ECC;  // 000C8EBF jz 0x000C8ECC
    Push(c, c.eax);  // 000C8EC1 push eax
    CallAt(c, 0x000C62E0, 0x000C8EC7);  // 000C8EC2 call 0x000C62E0
    c.esp = c.esp + 0x4u;  // 000C8EC7 add esp, 0x04
    goto loc_000C8ECE;  // 000C8ECA jmp 0x000C8ECE
loc_000C8ECC:
    c.eax = 0u;  // 000C8ECC xor eax, eax
loc_000C8ECE:
    W32(c.edi + 0x10u, c.eax);  // 000C8ECE mov [edi+0x10], eax
    c.eax = R32(c.esi + 0x64u);  // 000C8ED1 mov eax, [esi+0x64]
    if (c.eax == 0) goto loc_000C8EE3;  // 000C8ED6 jz 0x000C8EE3
    c.ecx = R32(c.edi);  // 000C8ED8 mov ecx, [edi]
    if (c.ecx == 0xFFFFFFFFu) goto loc_000C8EE3;  // 000C8EDD jz 0x000C8EE3
    c.eax = c.eax + c.ecx;  // 000C8EDF add eax, ecx
    goto loc_000C8EE5;  // 000C8EE1 jmp 0x000C8EE5
loc_000C8EE3:
    c.eax = 0u;  // 000C8EE3 xor eax, eax
loc_000C8EE5:
    W32(c.edi, c.eax);  // 000C8EE5 mov [edi], eax
    c.eax = R32(c.esi + 0x54u);  // 000C8EE7 mov eax, [esi+0x54]
    if (c.eax == 0) goto loc_000C8EFA;  // 000C8EEC jz 0x000C8EFA
    c.ebx = R32(c.edi + 0x14u);  // 000C8EEE mov ebx, [edi+0x14]
    if (c.ebx == 0xFFFFFFFFu) goto loc_000C8EFA;  // 000C8EF4 jz 0x000C8EFA
    c.ebx = c.ebx + c.eax;  // 000C8EF6 add ebx, eax
    goto loc_000C8EFC;  // 000C8EF8 jmp 0x000C8EFC
loc_000C8EFA:
    c.ebx = 0u;  // 000C8EFA xor ebx, ebx
loc_000C8EFC:
    W32(c.edi + 0x14u, c.ebx);  // 000C8EFC mov [edi+0x14], ebx
    c.eax = R32(c.esi + 0x5Cu);  // 000C8EFF mov eax, [esi+0x5C]
    if (c.eax == 0) goto loc_000C8F12;  // 000C8F04 jz 0x000C8F12
    c.ecx = R32(c.edi + 0x18u);  // 000C8F06 mov ecx, [edi+0x18]
    if (c.ecx == 0xFFFFFFFFu) goto loc_000C8F12;  // 000C8F0C jz 0x000C8F12
    c.eax = c.eax + c.ecx;  // 000C8F0E add eax, ecx
    goto loc_000C8F14;  // 000C8F10 jmp 0x000C8F14
loc_000C8F12:
    c.eax = 0u;  // 000C8F12 xor eax, eax
loc_000C8F14:
    W32(c.edi + 0x18u, c.eax);  // 000C8F14 mov [edi+0x18], eax
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x5u)));  // 000C8F17 mov al, byte ptr [edi+0x05]
    if (((c.eax & 0xFF) & 0x2u) != 0) {  // 000C8F1C jz 0x000C8F29
        c.ecx = R32(c.esi + 0x84u);  // 000C8F1E mov ecx, [esi+0x84]
        W32(c.edi + 0x1Cu, R32(c.edi + 0x1Cu) + c.ecx);  // 000C8F24 add [edi+0x1C], ecx
        goto loc_000C8F32;  // 000C8F27 jmp 0x000C8F32
    }
    c.edx = R32(c.esi + 0x88u);  // 000C8F29 mov edx, [esi+0x88]
    W32(c.edi + 0x1Cu, R32(c.edi + 0x1Cu) + c.edx);  // 000C8F2F add [edi+0x1C], edx
loc_000C8F32:
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x6u)));  // 000C8F32 mov cl, byte ptr [edi+0x06]
    if ((c.ecx & 0xFF) == 0) goto loc_000C8F42;  // 000C8F37 jz 0x000C8F42
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_000C8F42;  // 000C8F3B jz 0x000C8F42
    SetLow8(c.eax, (c.eax & 0xFF) & 0xFEu);  // 000C8F3D and al, 0xFE
    W8(c.edi + 0x5u, uint8_t((c.eax & 0xFF)));  // 000C8F3F mov byte ptr [edi+0x05], al
loc_000C8F42:
    if (R32(c.esp + 0x10u) >= c.ebx) goto loc_000C8F80;  // 000C8F46 jnb 0x000C8F80
    c.eax = R32(c.esp + 0x14u);  // 000C8F48 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_000C8F79;  // 000C8F4E jz 0x000C8F79
    if (c.ebx == 0) goto loc_000C8F79;  // 000C8F52 jz 0x000C8F79
    Push(c, 0x0u);  // 000C8F54 push 0x00
    Push(c, 0x1u);  // 000C8F56 push 0x01
    c.eax = c.ebx;  // 000C8F58 mov eax, ebx
    CallAt(c, 0x000C8D30, 0x000C8F5F);  // 000C8F5A call 0x000C8D30
    c.esp = c.esp + 0x8u;  // 000C8F5F add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C8F79;  // 000C8F65 jz 0x000C8F79
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 000C8F67 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebx + c.eax * 4 + 0x8u);  // 000C8F6D mulss xmm0, [ebx+eax*4+0x08]
    W32(c.ebx + c.eax * 4 + 0x8u, c.xmm[0].u[0]);  // 000C8F73 movss [ebx+eax*4+0x08], xmm0
loc_000C8F79:
    c.eax = R32(c.edi + 0x14u);  // 000C8F79 mov eax, [edi+0x14]
    W32(c.esp + 0x10u, c.eax);  // 000C8F7C mov [esp+0x10], eax
loc_000C8F80:
    c.eax = R32(c.esp + 0x20u);  // 000C8F80 mov eax, [esp+0x20]
    c.ecx = R32(c.esi + 0x40u);  // 000C8F84 mov ecx, [esi+0x40]
    c.eax = c.eax + 1u;  // 000C8F87 inc eax
    c.ebp = c.ebp + 0x28u;  // 000C8F88 add ebp, 0x28
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x20u, c.eax);  // 000C8F8D mov [esp+0x20], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_000C8EA0;  // 000C8F91 jl 0x000C8EA0
    c.edi = Pop(c);  // 000C8F97 pop edi
    c.ebx = Pop(c);  // 000C8F98 pop ebx
loc_000C8F99:
    c.esi = Pop(c);  // 000C8F99 pop esi
    c.ebp = Pop(c);  // 000C8F9A pop ebp
    c.esp = c.esp + 0xCu;  // 000C8F9B add esp, 0x0C
    return Ret(c);  // 000C8F9E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000C8DE0) { decomp::exact::SndBank_Relocate(ctx); }

// the track in eax, the alias name in edx; stdcall: the fade time
DECOMP_FUNC(002CE370) {
    ctx.eax = decomp::S_AmbientPlay(ctx.eax, ctx.edx, decomp::ArgF(ctx, 0));
    ctx.esp += 4 + 4;
}

// the crossfade in eax; stdcall: the frame time
DECOMP_FUNC(002C8830) {
    ctx.eax = decomp::S_UpdateCrossfade(ctx.eax, ctx.esp + 4);
    ctx.esp += 4 + 4;
}

// the flag in al, the owner handle in ebx, the channel in esi, the alias in edi; stdcall: volume, pitch, the two
// distances, origin, velocity, owner, any slot
DECOMP_FUNC(002BD770) {
    ctx.eax = decomp::S_StartAliasVoice2(ctx.esp, uint8_t(ctx.eax), ctx.esi, ctx.edi, ctx.ebx);
    ctx.esp += 4 + 0x20;
}

// ---- from snd_ambient.cpp ----
// The level's ambient sound emitters: S_UpdateAmbientEmitters, each emitter's state machine run once a frame (its
// first delay, the sound alias started as an effect, the trigger it waits for, the random wait between repeats) and
// the running effect's components given the emitter.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The function is written register for register: its callees take their inputs in registers (the owner entity in
// ecx, the effect list in esi, the id in edi, the range in xmm0 and xmm1), the effect components' update is a call
// through a vtable, and the frame's five locals and the leftover registers reach the callees and the caller as the
// game leaves them, so the code below works on the thread's registers and the guest stack in the game's order.
namespace decomp {
namespace {

using namespace decomp::regs;

constexpr uint32_t kViewEnt = 0x0095F534;     // the view's entity record: its owner entity at +8
constexpr uint32_t kEffectList = 0x0095F5B4;  // the running effects: {count, effect pointers...}
constexpr uint32_t kOne = 0x0083EB20;         // 1.0f, the first delay's step
constexpr uint32_t kHundredth = 0x0083EB94;   // 0.01f, the random wait's bounds are in hundredths of a second

constexpr uint32_t kPlaySoundAlias = 0x002A6990;  // FXCmd_PlaySoundAlias(ecx owner; alias, 0, group, 0) -> id
constexpr uint32_t kFreeEffects = 0x0029B620;     // FX_FreeEffectsById(esi list; id), ret 4
constexpr uint32_t kRandomBetween = 0x00293E10;   // flrand(xmm0 high, xmm1 low) -> xmm0
constexpr uint32_t kFindEffect = 0x00296A80;      // FX_FindEffectById(esi list, edi id) -> eax

constexpr uint32_t kGroups = 99;  // the level's emitter groups, pointers at level +4

// the emitter (0x60 bytes): +0x40 the sound alias, +0x44 the trigger (its key until resolved, then its 12-byte entry
// in level +0x190's table; its +8 nonzero = on), +0x48 bit 0 repeat, +0x4c / +0x4e the shortest and longest wait in
// hundredths, +0x50 the running effect's id, +0x54 the state, +0x58 the time left
enum State : uint32_t { kFirstDelay = 0, kStarted = 1, kRunning = 2, kWaiting = 3, kTriggerOff = 4, kDone = 5 };

// ucomiss a, b; lahf: the flags of the compare in ah (sf 0, zf, pf, the fixed bit 1, cf)
void LahfUcomiss(X86Context& c, float a, float b) {
    const bool u = a != a || b != b;
    const uint32_t zf = u || a == b, pf = u, cf = u || a < b;
    SetHigh8(c.eax, zf << 6 | pf << 2 | 2u | cf);
}

// cvtsi2ss xmm, r32: the low lane only
void CvtSi(X86Context& c, int r, uint32_t v) { c.xmm[r].f[0] = float(int32_t(v)); }

// FXCmd_PlaySoundAlias for the emitter in ebp, from the frame at esp (the group number at +0x10, the owner at +0x14):
// the game's pushes, ecx the owner, eax the alias; the caller pops the four arguments
void PlayAlias(X86Context& c, uint32_t ret, bool set_running) {
    c.ecx = R32(c.esp + 0x10);
    c.eax = R32(c.ebp + 0x40);
    Push(c, 0);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x1C);  // +0x14 before the two pushes: the owner
    Push(c, 0);
    Push(c, c.eax);
    if (set_running) W32(c.ebp + 0x54, kRunning);
    CallAt(c, kPlaySoundAlias, ret);
}
}  // namespace

// S_UpdateAmbientEmitters(level, frame time), stdcall. Nothing with a frame time of 0. Else clears level +0x198 and
// +0x19c and, for each of the 99 groups (level +4) with emitters (+0x30 the count, +0x34 the 0x60-byte emitters),
// each emitter not done: finds its running effect by id; then by state
//   0: counts the first delay down by 1.0 a frame; at or below 0 resolves the trigger key into its entry (none found:
//      no trigger), and with the trigger off goes to 4, else starts the alias, keeps the id and goes to 1;
//   1: with the effect running goes to 2, else is done (5);
//   2: running with the trigger off, frees the effect and goes to 4; stopped with the trigger off goes to 4; stopped
//      with it on, repeats (bit 0 of +0x48) after a random wait between +0x4c and +0x4e hundredths (state 3), or at
//      once with a wait of 0, or is done without the repeat bit;
//   3: counts the wait down by the frame time and at or below 0 starts the alias again (state 2);
//   4: with the trigger on, goes to 2.
// A running effect then hands the emitter to each of its components (vtable +0x24).
void S_UpdateAmbientEmitters(X86Context& c) {
    c.xmm[3] = {};
    LoadSS(c, 0, R32(c.esp + 8));
    c.esp -= 0x14;
    LahfUcomiss(c, c.xmm[0].f[0], c.xmm[3].f[0]);
    if (c.xmm[0].f[0] == c.xmm[3].f[0]) {  // test ah, 0x44; jnp: equal and ordered
        c.esp += 0x14;
        return;
    }
    c.eax = R32(c.esp + 0x18);  // level
    c.edx = R32(kViewEnt);
    Push(c, c.ebx);
    c.ecx = 0;
    Push(c, c.ebp);
    W32(c.eax + 0x198, 0);
    W32(c.eax + 0x19C, 0);
    c.edx = R32(c.edx + 8);
    Push(c, c.esi);
    c.esi = R32(kEffectList);
    c.eax += 4;
    Push(c, c.edi);
    // the frame at esp: +0x10 the group number, +0x14 the owner entity, +0x18 the emitter number, +0x1c the group's
    // slot, +0x20 the group; +0x28 the level and +0x2c the frame time (the arguments)
    W32(c.esp + 0x14, c.edx);
    W32(c.esp + 0x10, 0);
    W32(c.esp + 0x1C, c.eax);

    do {
        c.eax = R32(c.eax);  // the group
        W32(c.esp + 0x20, c.eax);
        if (c.eax != 0) {
            c.ecx = R32(c.eax + 0x30);
            c.ebp = 0;
            W32(c.esp + 0x18, 0);
            if (c.ecx != 0) {
                do {
                    // the emitter (number 0 when past the count)
                    if (!(c.ebp < R32(c.eax + 0x30))) c.ebp = 0;
                    c.edx = R32(c.eax + 0x34);
                    c.ebp = c.ebp * 0x60;
                    c.eax = R32(c.ebp + c.edx + 0x54);
                    c.ebp += c.edx;
                    if (c.eax != kDone) {
                        // FX_FindEffectById inline: the running effect with the emitter's id, in ebx (or 0)
                        c.edx = R32(c.esi);
                        c.eax = 0;
                        bool found = false;
                        if (c.edx != 0) {
                            c.edi = R32(c.ebp + 0x50);
                            c.ecx = c.esi + 4;
                            do {
                                c.ebx = R32(c.ecx);
                                if (R32(c.ebx + 0x4C) == c.edi) {
                                    c.ebx = R32(c.esi + c.eax * 4 + 4);
                                    found = true;
                                    break;
                                }
                                c.eax++;
                                c.ecx += 4;
                            } while (c.eax < c.edx);
                        }
                        if (!found) c.ebx = 0;

                        bool next = false;  // straight to the next emitter, past the components' update
                        c.eax = R32(c.ebp + 0x54);
                        switch (c.eax) {
                        case kFirstDelay: {
                            LoadSS(c, 0, R32(c.ebp + 0x58));
                            c.xmm[0].f[0] = c.xmm[0].f[0] - F(kOne);
                            const bool waiting = c.xmm[0].f[0] > c.xmm[3].f[0];  // comiss; jnbe
                            W32(c.ebp + 0x58, c.xmm[0].u[0]);
                            if (waiting) {
                                next = true;
                                break;
                            }
                            // the trigger's key resolved into its entry of level +0x190's table
                            c.edi = R32(c.ebp + 0x44);
                            c.eax = 0;
                            if (c.edi != 0) {
                                c.ecx = R32(c.esp + 0x28);
                                W32(c.ebp + 0x44, c.eax);
                                c.edx = R32(c.ecx + 0x190);
                                if (R32(c.edx) > c.eax) {
                                    for (;;) {
                                        c.ecx = c.eax < R32(c.edx) ? c.eax : 0;
                                        c.esi = R32(c.edx + 4);
                                        c.ecx = c.ecx * 3;
                                        if (R32(c.esi + c.ecx * 4 + 4) == c.edi) {
                                            if (!(c.eax < R32(c.edx))) c.eax = 0;
                                            c.ecx = R32(c.edx + 4);
                                            c.eax = c.eax * 3;
                                            c.edx = c.ecx + c.eax * 4;
                                            W32(c.ebp + 0x44, c.edx);
                                            break;
                                        }
                                        c.ecx = R32(c.esp + 0x28);
                                        c.ecx = R32(c.ecx + 0x190);
                                        c.esi = R32(c.ecx);
                                        c.eax++;
                                        if (!(c.eax < c.esi)) break;
                                    }
                                    c.esi = R32(kEffectList);
                                }
                            }
                            c.eax = R32(c.ebp + 0x44);
                            if (c.eax != 0) {
                                c.ecx = R32(c.eax + 8);
                                if (c.ecx == 0) {  // the trigger is off
                                    W32(c.ebp + 0x54, kTriggerOff);
                                    break;
                                }
                            }
                            PlayAlias(c, 0x002EA65F, false);
                            c.esi = R32(kEffectList);
                            W32(c.ebp + 0x50, c.eax);
                            c.edx = R32(c.esi);
                            c.esp += 0x10;
                            // FX_FindEffectById inline for the new id
                            c.ecx = 0;
                            found = false;
                            if (c.edx != 0) {
                                c.edi = c.esi + 4;
                                do {
                                    c.ebx = R32(c.edi);
                                    if (R32(c.ebx + 0x4C) == c.eax) {
                                        c.ebx = R32(c.esi + c.ecx * 4 + 4);
                                        found = true;
                                        break;
                                    }
                                    c.ecx++;
                                    c.edi += 4;
                                } while (c.ecx < c.edx);
                            }
                            if (!found) c.ebx = 0;
                            W32(c.ebp + 0x54, kStarted);
                            break;
                        }
                        case kStarted:
                            if (c.ebx != 0) {
                                W32(c.ebp + 0x54, kRunning);
                            } else {
                                W32(c.ebp + 0x54, kDone);
                                next = true;
                            }
                            break;
                        case kRunning: {
                            c.eax = R32(c.ebp + 0x44);
                            c.eax = c.eax != 0 ? R32(c.eax + 8) : 1;  // no trigger: on
                            SetLow8(c.eax, c.eax != 0);
                            const bool on = (c.eax & 0xFF) != 0;
                            next = true;
                            if (c.ebx != 0) {
                                if (on) {
                                    next = false;
                                    break;
                                }
                                // running with the trigger off: freed
                                c.edx = R32(c.ebp + 0x50);
                                Push(c, c.edx);
                                CallAt(c, kFreeEffects, 0x002EA72B);
                                c.esi = R32(kEffectList);
                                W32(c.ebp + 0x50, 0);
                                W32(c.ebp + 0x54, kTriggerOff);
                            } else if (!on) {
                                W32(c.ebp + 0x54, kTriggerOff);
                            } else if (!(R8(c.ebp + 0x48) & 1)) {
                                W32(c.ebp + 0x54, kDone);
                            } else {
                                // the random wait before the repeat
                                c.edx = R16(c.ebp + 0x4C);
                                c.eax = R16(c.ebp + 0x4E);
                                LoadSS(c, 2, R32(kHundredth));
                                CvtSi(c, 0, c.eax);
                                CvtSi(c, 1, c.edx);
                                c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];
                                c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
                                CallAt(c, kRandomBetween, 0x002EA700);
                                LahfUcomiss(c, c.xmm[0].f[0], c.xmm[3].f[0]);
                                if (!(c.xmm[0].f[0] == c.xmm[3].f[0])) {
                                    W32(c.ebp + 0x54, kWaiting);
                                    W32(c.ebp + 0x58, c.xmm[0].u[0]);
                                } else {
                                    // a wait of 0: started again at once
                                    PlayAlias(c, 0x002EA776, true);
                                    c.esi = R32(kEffectList);
                                    c.esp += 0x10;
                                    c.edi = c.eax;
                                    W32(c.ebp + 0x50, c.eax);
                                    CallAt(c, kFindEffect, 0x002EA789);
                                    c.ebx = c.eax;
                                    next = false;
                                }
                            }
                            break;
                        }
                        case kWaiting: {
                            LoadSS(c, 0, R32(c.ebp + 0x58));
                            c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x2C);
                            const float zero = c.xmm[3].f[0], left = c.xmm[0].f[0];
                            const bool waiting = zero != zero || left != left || zero < left;  // comiss; jb
                            W32(c.ebp + 0x58, c.xmm[0].u[0]);
                            if (waiting) break;
                            PlayAlias(c, 0x002EA776, true);
                            c.esi = R32(kEffectList);
                            c.esp += 0x10;
                            c.edi = c.eax;
                            W32(c.ebp + 0x50, c.eax);
                            CallAt(c, kFindEffect, 0x002EA789);
                            c.ebx = c.eax;
                            break;
                        }
                        case kTriggerOff:
                            c.eax = R32(c.ebp + 0x44);
                            if (c.eax != 0) {
                                c.ecx = R32(c.eax + 8);
                                if (c.ecx != 0) W32(c.ebp + 0x54, kRunning);
                            }
                            break;
                        default:  // above 4
                            break;
                        }

                        // the running effect's components get the emitter: component->vtable[0x24 / 4](emitter)
                        if (!next && c.ebx != 0) {
                            c.eax = R32(c.ebx);
                            c.edi = 0;
                            if (c.eax != 0) {
                                c.esi = c.ebx + 4;
                                do {
                                    c.ecx = R32(c.esi);
                                    c.edx = R32(c.ecx);
                                    Push(c, c.ebp);
                                    CallAt(c, R32(c.edx + 0x24), 0x002EA7B9);
                                    c.eax = R32(c.ebx);
                                    c.edi++;
                                    c.esi += 4;
                                } while (c.edi < c.eax);
                                c.esi = R32(kEffectList);
                            }
                        }
                    }
                    // the next emitter
                    c.ebp = R32(c.esp + 0x18);
                    c.eax = R32(c.esp + 0x20);
                    c.ecx = R32(c.eax + 0x30);
                    c.xmm[3] = {};
                    c.ebp++;
                    W32(c.esp + 0x18, c.ebp);
                } while (c.ebp < c.ecx);
            }
        }
        // the next group
        c.ecx = R32(c.esp + 0x10) + 1;
        c.eax = R32(c.esp + 0x1C) + 4;
        W32(c.esp + 0x10, c.ecx);
        W32(c.esp + 0x1C, c.eax);
    } while (int32_t(c.ecx) < int32_t(kGroups));
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp += 0x14;
}
}  // namespace

// stdcall (level, frame time): ret 8
DECOMP_FUNC(002EA4F0) {
    decomp::S_UpdateAmbientEmitters(ctx);
    decomp::regs::Ret(ctx, 8);
}

// ---- from sys_small.cpp ----
// Small system functions: collision pools and trace settings, physics resets, the sound system, the file system and
// its requests, the save device, and the script VM's import calls and string helpers (its result setters, which
// suspend the script thread, are left to the recompiled code).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (ifs and loops where it jumps).
namespace decomp {
namespace {
using namespace regs;

// SndSource_AddRef: the sound source of the handle (pool 0x90a8b4, 0xf8 bytes each) has its count (+0xf4) raised while it is not negative
void SndSource_AddRef(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C5270 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C5274 push eax
    Push(c, 0x90A8B4u);  // 000C5275 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C527F);  // 000C527A call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C527F add esp, 0x08
    // cmp eax, 0xFFFFFFFF
    if (c.eax != 0xFFFFFFFFu) {  // 000C5285 jz 0x000C52AB
        c.edx = R32(0x90A8E0u);  // 000C5287 mov edx, [0x0090A8E0]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C528D imul eax, eax, 0xF8
        c.eax = c.eax + c.edx;  // 000C5293 add eax, edx
        // test eax, eax
        if (c.eax == 0) {  // 000C5297 jz 0x000C52AB
            return Ret(c);  // 000C52AB ret
        }
        c.ecx = R32(c.eax + 0xF4u);  // 000C5299 mov ecx, [eax+0xF4]
        // cmp ecx, 0x01
        if (int32_t(c.ecx) >= int32_t(0x1u)) {  // 000C52A2 jnl 0x000C52AB
            return Ret(c);  // 000C52AB ret
        }
        c.ecx = c.ecx + 1u;  // 000C52A4 inc ecx
        W32(c.eax + 0xF4u, c.ecx);  // 000C52A5 mov [eax+0xF4], ecx
    }
    return Ret(c);  // 000C52AB ret
}

// SndStream_ReadPacket: the next packet of a sound stream read: its file range worked out and the read queued
void SndStream_ReadPacket(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    flags_a = c.esp; c.esp = c.esp - 0x18u;  // 000C7220 sub esp, 0x18
    c.eax = 0u;  // 000C7223 xor eax, eax
    W32(c.esp + 0x4u, c.eax);  // 000C7225 mov [esp+0x04], eax
    Push(c, c.ebx);  // 000C7229 push ebx
    W32(c.esp + 0xCu, c.eax);  // 000C722A mov [esp+0x0C], eax
    W32(c.esp + 0x10u, c.eax);  // 000C722E mov [esp+0x10], eax
    Push(c, c.ebp);  // 000C7232 push ebp
    W32(c.esp + 0x18u, c.eax);  // 000C7233 mov [esp+0x18], eax
    Push(c, c.esi);  // 000C7237 push esi
    c.esi = c.ecx;  // 000C7238 mov esi, ecx
    c.ebx = R32(c.esi + 0x34u);  // 000C723A mov ebx, [esi+0x34]
    W32(c.esp + 0x20u, c.eax);  // 000C723D mov [esp+0x20], eax
    c.eax = R32(c.esi + 0x60u);  // 000C7241 mov eax, [esi+0x60]
    Push(c, c.edi);  // 000C7244 push edi
    c.edi = R32(c.esp + 0x2Cu);  // 000C7245 mov edi, [esp+0x2C]
    c.ecx = c.eax;  // 000C7249 mov ecx, eax
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(c.edi));  // 000C724B imul ecx, edi
    c.ecx = c.ecx + c.ebx;  // 000C724E add ecx, ebx
    W32(c.esp + 0x10u, c.ecx);  // 000C7250 mov [esp+0x10], ecx
    c.ecx = c.eax;  // 000C7254 mov ecx, eax
    c.eax = R32(c.esi + 0x58u);  // 000C7256 mov eax, [esi+0x58]
    flags_a = c.eax; flags_b = c.ecx;  // 000C7259 cmp eax, ecx
    W32(c.esp + 0x14u, c.ecx);  // 000C725B mov [esp+0x14], ecx
    if (flags_a < flags_b) {  // 000C725F jnb 0x000C7277
        c.edx = c.edi + c.edi * 2;  // 000C7261 lea edx, [edi+edi*2]
        W32(c.esi + c.edx * 4 + 0x40u, c.eax);  // 000C7264 mov [esi+edx*4+0x40], eax
        c.eax = c.eax + 0xFFFu;  // 000C7268 add eax, 0xFFF
        c.eax = c.eax >> 0xCu;  // 000C726D shr eax, 0x0C
        c.eax = c.eax << 0xCu;  // 000C7270 shl eax, 0x0C
        W32(c.esp + 0x14u, c.eax);  // 000C7273 mov [esp+0x14], eax
    }
    c.eax = c.edi + c.edi * 2;  // 000C7277 lea eax, [edi+edi*2]
    c.ebx = c.esi + c.eax * 4;  // 000C727A lea ebx, [esi+eax*4]
    c.ecx = c.edi + c.edi * 2 + 0xFu;  // 000C727D lea ecx, [edi+edi*2+0x0F]
    c.eax = c.esi + c.ecx * 4;  // 000C7281 lea eax, [esi+ecx*4]
    c.ecx = c.esp + 0x10u;  // 000C7284 lea ecx, [esp+0x10]
    W32(c.eax, 0x0u);  // 000C7288 mov dword ptr [eax], 0x00
    Push(c, c.ecx);  // 000C728E push ecx
    W32(c.esp + 0x30u, c.eax);  // 000C728F mov [esp+0x30], eax
    c.eax = R32(c.esi + 0x2Cu);  // 000C7293 mov eax, [esi+0x2C]
    c.ebp = c.ebx + 0x38u;  // 000C7296 lea ebp, [ebx+0x38]
    Push(c, 0x0u);  // 000C7299 push 0x00
    W32(c.esp + 0x24u, c.ebp);  // 000C729B mov [esp+0x24], ebp
    c.edx = R32(c.eax);  // 000C729F mov edx, [eax]
    Push(c, c.eax);  // 000C72A1 push eax
    CallAt(c, R32(c.edx + 0x10u), 0x000C72A5);  // 000C72A2 call [edx+0x10]
    c.edx = R32(c.ebx + 0x40u);  // 000C72A5 mov edx, [ebx+0x40]
    W32(c.esi + 0x58u, R32(c.esi + 0x58u) - c.edx);  // 000C72A8 sub [esi+0x58], edx
    if (int32_t(R32(c.esi + 0x58u)) == 0) {  // 000C72AB jnz 0x000C72BC
        W32(c.esi + 0x5Cu, c.edi);  // 000C72AD mov [esi+0x5C], edi
        c.edi = Pop(c);  // 000C72B0 pop edi
        c.esi = Pop(c);  // 000C72B1 pop esi
        c.ebp = Pop(c);  // 000C72B2 pop ebp
        c.eax = 0u;  // 000C72B3 xor eax, eax
        c.ebx = Pop(c);  // 000C72B5 pop ebx
        c.esp = c.esp + 0x18u;  // 000C72B6 add esp, 0x18
        return Ret(c, 0x4);  // 000C72B9 ret 0x04
    }
    // test eax, eax
    if (int32_t(c.eax) < 0) {  // 000C72BE jnl 0x000C72DE
        // cmp eax, 0x8000000A
        if (c.eax == 0x8000000Au) {  // 000C72C5 jz 0x000C72DE
            c.edi = Pop(c);  // 000C72DE pop edi
            c.esi = Pop(c);  // 000C72DF pop esi
            c.ebp = Pop(c);  // 000C72E0 pop ebp
            c.eax = 0u;  // 000C72E1 xor eax, eax
            c.ebx = Pop(c);  // 000C72E3 pop ebx
            c.esp = c.esp + 0x18u;  // 000C72E4 add esp, 0x18
            return Ret(c, 0x4);  // 000C72E7 ret 0x04
        }
        c.eax = R32(c.esp + 0x2Cu);  // 000C72C7 mov eax, [esp+0x2C]
        W32(c.eax, 0x1u);  // 000C72CB mov dword ptr [eax], 0x01
        W32(c.ebp, 0x0u);  // 000C72D1 mov dword ptr [ebp], 0x00
        c.ecx = R32(c.esi + 0x60u);  // 000C72D8 mov ecx, [esi+0x60]
        W32(c.ebx + 0x40u, c.ecx);  // 000C72DB mov [ebx+0x40], ecx
    }
    c.edi = Pop(c);  // 000C72DE pop edi
    c.esi = Pop(c);  // 000C72DF pop esi
    c.ebp = Pop(c);  // 000C72E0 pop ebp
    c.eax = 0u;  // 000C72E1 xor eax, eax
    c.ebx = Pop(c);  // 000C72E3 pop ebx
    c.esp = c.esp + 0x18u;  // 000C72E4 add esp, 0x18
    return Ret(c, 0x4);  // 000C72E7 ret 0x04
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(000C5270) { SndSource_AddRef(ctx); }
DECOMP_FUNC(000C7220) { SndStream_ReadPacket(ctx); }

// ---- from tiny.cpp ----
// Tiny functions the game calls from many places: empty functions, constant results (type ids, the effect actions'
// four-character ids), this returned, single stores, and thunks that jump to another function
// (ScriptString_Release, SndVoice_Free, Com_HashKeyNoCase, FX_StopEffectById).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from); a jump stays a jump (the callee
// returns to the caller).
namespace decomp {
namespace {
using namespace regs;

// SndVoice_FreeThunk: a jump to SndVoice_Free
void SndVoice_FreeThunk(X86Context& c) {
    Jump(c, 0x000C3F50);  // 000C4140 jmp 0x000C3F50
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(000C4140) { SndVoice_FreeThunk(ctx); }

// ---- from a1_r27.cpp ----
// Agent 1, round 27: small functions from 0x2F4550 to 0x302210: the game interface entries the tables at
// [0x95F49C] and 0x8D20EC..0x8D2170 point at (setters of globals, script field accessors, empty and constant entries),
// checkpoint values, HUD message and meter calls, script waits and threads, objectives, turrets, teams, hints,
// weapon slots and ammo, actor angles, and the load command.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0) where
// it names them; the others are named from what the code does. The code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
// Script strings hold a pointer to their rep, whose text starts at +6.
//
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Sound_SetFadeTarget (002F6200): sets the sound system's +0x14 target, +0x18 to 0 and +0x1c to 2
void Sound_SetFadeTarget(X86Context& c) {
    c.eax = R32(0x95F4CCu);  // 002F6200 mov eax, [0x0095F4CC]
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 002F6205 movss xmm0, dword ptr [esp+0x04]
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 002F620B movss [eax+0x14], xmm0
    c.xmm[0] = X86Xmm{};  // 002F6210 xorps xmm0, xmm0
    W32(c.eax + 0x1Cu, 0x2u);  // 002F6213 mov dword ptr [eax+0x1C], 0x02
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 002F621A movss [eax+0x18], xmm0
    return Ret(c);  // 002F621F ret
}
}  // namespace
DECOMP_FUNC(002F6200) { decomp::Sound_SetFadeTarget(ctx); }

// ---- from a3_r11.cpp ----
// Empty functions (ret only) that nothing in the game refers to, in 0x220000-0x2F3FFF (batch r11),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r11.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
//
// Every function here is a bare ret: an empty function that nothing in the game's code or data refers to (no call,
// no jump, no table entry holds its address), left over from the libraries and source files linked in. Its role
// cannot be told, so each is named by its module (from the decompiled functions around it) and its address.
namespace decomp {
namespace {

using namespace decomp::regs;

// Snd_EmptyUnused_2AD8F0 (002AD8F0)
void Snd_EmptyUnused_2AD8F0(X86Context& c) {
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002AD8F0) { decomp::Snd_EmptyUnused_2AD8F0(ctx); }

// ---- from a3_r13.cpp ----
// AI path and sight, spawn, vehicle, math, file and console functions (batch r13),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r13.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

}  // namespace
}  // namespace
namespace decomp::exact {
// S_SetListenerFromViewEntity (002DDD70): the sound listener placed at the view entity's (0x95F534) origin with the
// axes of its angles (AnglesToAxis, 0xC65C0, 0xC6640)
static void S_SetListenerFromViewEntity(X86Context& c) {
    Push(c, c.ebp);  // 002DDD70 push ebp
    c.ebp = c.esp;  // 002DDD71 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002DDD73 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x88u;  // 002DDD76 sub esp, 0x88
    c.eax = R32(0x95F534u);  // 002DDD7C mov eax, [0x0095F534]
    c.eax = R32(c.eax + 0x4u);  // 002DDD81 mov eax, [eax+0x04]
    c.ecx = c.eax + 0x140u;  // 002DDD84 lea ecx, [eax+0x140]
    c.edx = R32(c.ecx);  // 002DDD8A mov edx, [ecx]
    W32(c.esp + 0x48u, c.edx);  // 002DDD8C mov [esp+0x48], edx
    c.edx = R32(c.ecx + 0x4u);  // 002DDD90 mov edx, [ecx+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 002DDD93 mov [esp+0x4C], edx
    c.edx = R32(c.ecx + 0x8u);  // 002DDD97 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 002DDD9A mov ecx, [ecx+0x0C]
    Push(c, c.esi);  // 002DDD9D push esi
    Push(c, c.edi);  // 002DDD9E push edi
    W32(c.esp + 0x58u, c.edx);  // 002DDD9F mov [esp+0x58], edx
    c.edx = c.esp + 0x6Cu;  // 002DDDA3 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 002DDDA7 push edx
    c.eax = c.eax + 0x150u;  // 002DDDA8 add eax, 0x150
    Push(c, c.eax);  // 002DDDAD push eax
    c.esi = c.esp + 0x8Cu;  // 002DDDAE lea esi, [esp+0x8C]
    c.edi = c.esp + 0x18u;  // 002DDDB5 lea edi, [esp+0x18]
    W32(c.esp + 0x64u, c.ecx);  // 002DDDB9 mov [esp+0x64], ecx
    CallAt(c, 0x002A2AF0, 0x002DDDC2);  // 002DDDBD call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 002DDDC2 xorps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002DDDC5 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x18u);  // 002DDDC8 subss xmm1, [esp+0x18]
    W32(c.esp + 0x80u, c.xmm[1].u[0]);  // 002DDDCE movss [esp+0x80], xmm1
    c.xmm[1] = c.xmm[0];  // 002DDDD7 movaps xmm1, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);  // 002DDDDA subss xmm0, [esp+0x20]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x1Cu);  // 002DDDE0 subss xmm1, [esp+0x1C]
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 002DDDE6 movss [esp+0x88], xmm0
    W32(c.esp + 0x84u, c.xmm[1].u[0]);  // 002DDDEF movss [esp+0x84], xmm1
    c.eax = c.esp + 0x80u;  // 002DDDF8 lea eax, [esp+0x80]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DDDFF movups xmm0, [eax]
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DDE02 movaps [esp+0x38], xmm0
    c.ecx = c.esi;  // 002DDE07 mov ecx, esi
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002DDE09 movups xmm0, [ecx]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002DDE0C movaps [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 002DDE11 movss xmm0, dword ptr [esp+0x58]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002DDE17 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 002DDE1D movss xmm0, dword ptr [esp+0x5C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002DDE23 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 002DDE29 movss xmm0, dword ptr [esp+0x60]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002DDE2F movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 002DDE35 movss xmm0, dword ptr [esp+0x38]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 002DDE3B movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 002DDE41 movss xmm0, dword ptr [esp+0x3C]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 002DDE47 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 002DDE4D movss xmm0, dword ptr [esp+0x40]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 002DDE53 movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002DDE59 movss xmm0, dword ptr [esp+0x18]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002DDE5F movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 002DDE65 movss xmm0, dword ptr [esp+0x1C]
    c.edx = c.esp + 0x2Cu;  // 002DDE6B lea edx, [esp+0x2C]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002DDE6F movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002DDE75 movss xmm0, dword ptr [esp+0x20]
    Push(c, c.edx);  // 002DDE7B push edx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 002DDE7C movss [esp+0x44], xmm0
    CallAt(c, 0x000C65C0, 0x002DDE87);  // 002DDE82 call 0x000C65C0
    c.eax = c.esp + 0x3Cu;  // 002DDE87 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 002DDE8B push eax
    c.ecx = c.esp + 0x54u;  // 002DDE8C lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 002DDE90 push ecx
    CallAt(c, 0x000C6640, 0x002DDE96);  // 002DDE91 call 0x000C6640
    c.esp = c.esp + 0x14u;  // 002DDE96 add esp, 0x14
    c.edi = Pop(c);  // 002DDE99 pop edi
    c.esi = Pop(c);  // 002DDE9A pop esi
    c.esp = c.ebp;  // 002DDE9B mov esp, ebp
    c.ebp = Pop(c);  // 002DDE9D pop ebp
    return Ret(c);  // 002DDE9E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002DDD70) { decomp::exact::S_SetListenerFromViewEntity(ctx); }

// ---- from a3_r16.cpp ----
// agent 3, batch r16: vehicle spawn, stream, file system, sound, script and server reload functions,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r16.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Snd_RegisterSurfaceSounds (002B6B20): best name from what it does: for each of the 22 surface types (table
// 0x8D4D08: "bark" to "opaqueglass", "default" for the first) the sound named "prefix_surface" (prefix the argument,
// Com_sprintf "%s_%s") looked up (0xC5810) and its handle stored in the array (edi) (in: EAX)
void Snd_RegisterSurfaceSounds(X86Context& c) {
    c.esp = c.esp - 0x100u;
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x10Cu);
    Push(c, c.esi);
    c.esi = 0x8D4D18u;
    Push(c, c.edi);
    c.edi = c.eax;
    c.esi = c.esi - 0x10u;
    c.ebx = 0x8D4D18u;
loc_002B6B40:
    if (int32_t(c.ebx) <= int32_t(0x8D4D18u)) goto loc_002B6B54;
    if (int32_t(c.esi) >= int32_t(0x8D4E78u)) goto loc_002B6B54;
    c.eax = R32(c.esi);
    goto loc_002B6B59;
loc_002B6B54:
    c.eax = 0x831F70u;
loc_002B6B59:
    Push(c, c.eax);
    Push(c, c.ebp);
    c.eax = c.esp + 0x18u;
    Push(c, 0x82D7D0u);
    Push(c, c.eax);
    CallAt(c, 0x001EE901, 0x002B6B6A);
    c.ecx = c.esp + 0x20u;
    Push(c, c.ecx);
    CallAt(c, 0x000C5810, 0x002B6B74);
    W32(c.edi, c.eax);
    c.esi = c.esi + 0x10u;
    c.esp = c.esp + 0x14u;
    c.ebx = c.ebx + 0x10u;
    c.edi = c.edi + 0x4u;
    if (int32_t(c.esi) < int32_t(0x8D4E78u)) goto loc_002B6B40;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x100u;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002B6B20) { decomp::Snd_RegisterSurfaceSounds(ctx); }

// ---- from eng_small6.cpp ----
// Small engine helpers (messages, parsing, keys, client, script, animation and text) in 0x2A0000-0x2F3FFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small6.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// Snd_IsAliasDefault (002A8290): whether the alias of slot eax in ecx is missing or has default values (volume range
// at 0x965D00 + 0x30 each, volume 1, distance range) (in: EAX, ECX, EDX)
void Snd_IsAliasDefault(X86Context& c) {
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.eax * 2 + 0x18u)));
    if ((c.eax & 0xFFFF) == 0) goto loc_002A82D1;
    c.eax = (c.eax & 0xFFFF);
    c.ecx = c.eax + c.eax * 2;
    c.ecx = c.ecx << 4u;
    c.ecx = c.ecx + 0x965D00u;
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    if (c.xmm[0].f[0] > F(c.ecx)) goto loc_002A82D1;
    LoadSS(c, 0, R32(c.ecx));
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002A82D1;
    SetLow16(c.edx, uint32_t(R16(c.ecx + 0x8u)));
    if (int16_t((c.edx & 0xFFFF)) > int16_t(uint32_t(R16(c.ecx + 0xAu)))) goto loc_002A82D1;
    c.eax = 0u;
    return Ret(c);
loc_002A82D1:
    c.eax = 0x1u;
    return Ret(c);
}

// Snd_SetFadeTarget (002A8DF0): the fade target at ecx+0x1A0 set from xmm0: 0 kept when 0x83EB34 is given and it is
// already 0, 0x83EBEC when 1 is given, else 0 (in: XMM0, ECX)
void Snd_SetFadeTarget(X86Context& c) {
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB34u)));
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {
        LoadSS(c, 1, R32(c.ecx + 0x1A0u));
        c.xmm[0] = X86Xmm{};
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002A8E27;
        W32(c.ecx + 0x1A0u, c.xmm[0].u[0]);
        return Ret(c);
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002A8E2F;
loc_002A8E27:
    LoadSS(c, 0, R32(0x83EBECu));
loc_002A8E2F:
    W32(c.ecx + 0x1A0u, c.xmm[0].u[0]);
    return Ret(c);
}

// S_ClearVoiceAttenuationThunk (002ADC10): a jump to S_ClearVoiceAttenuation
void S_ClearVoiceAttenuationThunk(X86Context& c) {
    return Jump(c, 0x000C53B0);
}

// Snd_SetVoiceVolumeScaleThunk (002ADC20): Snd_SetVoiceVolumeScale of the argument (ret 4)
void Snd_SetVoiceVolumeScaleThunk(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.eax);
    CallAt(c, 0x000C5390, 0x002ADC2A);
    c.ecx = Pop(c);
    return Ret(c, 0x4);
}

// Snd_IsReady (002ADC30): whether the sound system is up (0xC5B10) and its state (0xC5B40) is at least 2
void Snd_IsReady(X86Context& c) {
    CallAt(c, 0x000C5B10, 0x002ADC35);
    if (c.eax == 0) {
        SetLow8(c.eax, 0u);
        return Ret(c);
    }
    CallAt(c, 0x000C5B40, 0x002ADC41);
    SetLow8(c.eax, (int32_t(c.eax) >= int32_t(0x2u)) ? 1u : 0u);
    return Ret(c);
}

// Snd_SetMasterVolumeClamped (002ADC70): the master volume (xmm0) clamped to 0..1 at eax+0x6018 and set
// (S_SetMasterVolume) as 1 - (1 - v)^2 (in: XMM0, EAX)
void Snd_SetMasterVolumeClamped(X86Context& c) {
    float fa = 0, fb = 0;
    c.xmm[1] = X86Xmm{};
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.eax + 0x6018u, c.xmm[0].u[0]);
    if (fa >= fb) {
        W32(c.eax + 0x6018u, c.xmm[1].u[0]);
    }
    LoadSS(c, 0, R32(c.eax + 0x6018u));
    LoadSS(c, 1, R32(0x83EB20u));
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) {
        W32(c.eax + 0x6018u, c.xmm[1].u[0]);
    }
    c.xmm[0] = c.xmm[1];
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x6018u);
    c.xmm[2] = c.xmm[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    Push(c, c.ecx);
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    W32(c.esp, c.xmm[1].u[0]);
    CallAt(c, 0x000C6490, 0x002ADCC6);
    c.ecx = Pop(c);
    return Ret(c);
}

// SndVoice_GetPosition (002ADCD0): a voice's (the handle at eax) position as an unsigned number on the x87 stack
// (0xC43C0), or 0 without a voice (in: EAX)
void SndVoice_GetPosition(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);
    c.eax = R32(c.eax);
    if (c.eax == 0xFFFFFFFFu) {
        x87_push(c, double(F(0x83EAFCu)));
        c.ecx = Pop(c);
        return Ret(c);
    }
    Push(c, c.eax);
    CallAt(c, 0x000C43C0, 0x002ADCE6);
    c.esp = c.esp + 0x4u;
    ua = c.eax;
    W32(c.esp, c.eax);
    { uint32_t ea = (uint32_t)(c.esp); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }
    if (int32_t(ua) < 0) {
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }
    }
    c.ecx = Pop(c);
    return Ret(c);
}

// SndVoice_GetPaused (002ADD00): the byte at eax+8 (in: EAX)
void SndVoice_GetPaused(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x8u)));
    return Ret(c);
}

// SndVoice_IsPlaying (002ADD10): whether a voice (the handle at eax) is in state 2, 3, 4 or 5 (SndVoice_GetState)
// (in: EAX)
void SndVoice_IsPlaying(X86Context& c) {
    c.eax = R32(c.eax);
    if (c.eax == 0xFFFFFFFFu) {
        SetLow8(c.eax, 0u);
        return Ret(c);
    }
    Push(c, c.eax);
    CallAt(c, 0x000C4400, 0x002ADD20);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0x4u) goto loc_002ADD3A;
    if (c.eax == 0x2u) goto loc_002ADD3A;
    if (c.eax == 0x3u) goto loc_002ADD3A;
    if (c.eax == 0x5u) goto loc_002ADD3A;
    c.eax = 0u;
    return Ret(c);
loc_002ADD3A:
    c.eax = 0x1u;
    return Ret(c);
}

// SndVoice_StopHandle (002ADD80): a voice (the handle at eax) stopped (0xC52F0) when set (in: EAX)
void SndVoice_StopHandle(X86Context& c) {
    c.eax = R32(c.eax);
    if (c.eax != 0xFFFFFFFFu) {
        Push(c, c.eax);
        CallAt(c, 0x000C52F0, 0x002ADD8D);
        c.ecx = Pop(c);
    }
    return Ret(c);
}

// SndVoice_ResumeHandle (002ADD90): a voice (the handle at esi) resumed (SndVoice_Resume) when set, its paused flag
// (+8) cleared (in: ESI)
void SndVoice_ResumeHandle(X86Context& c) {
    c.eax = R32(c.esi);
    if (c.eax != 0xFFFFFFFFu) {
        Push(c, c.eax);
        CallAt(c, 0x000C4220, 0x002ADD9D);
        c.esp = c.esp + 0x4u;
        W8(c.esi + 0x8u, uint8_t(0x0u));
    }
    return Ret(c);
}

// SndVoice_PauseHandle (002ADDB0): a voice (the handle at esi) paused (SndVoice_Pause) when set, its paused flag
// (+8) set (in: ESI)
void SndVoice_PauseHandle(X86Context& c) {
    c.eax = R32(c.esi);
    if (c.eax != 0xFFFFFFFFu) {
        Push(c, c.eax);
        CallAt(c, 0x000C41B0, 0x002ADDBD);
        c.esp = c.esp + 0x4u;
        W8(c.esi + 0x8u, uint8_t(0x1u));
    }
    return Ret(c);
}

// SndVoice_PlayHandle (002ADDD0): a voice (the handle at eax) played (SndVoice_Play) when set (in: EAX)
void SndVoice_PlayHandle(X86Context& c) {
    c.eax = R32(c.eax);
    if (c.eax != 0xFFFFFFFFu) {
        Push(c, c.eax);
        CallAt(c, 0x000C3FF0, 0x002ADDDD);
        c.ecx = Pop(c);
    }
    return Ret(c);
}

// SndVoice_SetDistances (002ADDE0): a voice's (the handle at esi) parameters 0x19, 0x1A and 0x1C (4.0) set
// (SndVoice_SetParam) and the two distances kept at +0x14/+0x18 (ret 8) (in: ESI)
void SndVoice_SetDistances(X86Context& c) {
    c.eax = R32(c.esi);
    if (c.eax != 0xFFFFFFFFu) {
        c.ecx = R32(c.esp + 0x4u);
        Push(c, c.ecx);
        Push(c, 0x19u);
        Push(c, c.eax);
        CallAt(c, 0x000C44F0, 0x002ADDF4);
        c.edx = R32(c.esp + 0x14u);
        c.eax = R32(c.esi);
        Push(c, c.edx);
        Push(c, 0x1Au);
        Push(c, c.eax);
        CallAt(c, 0x000C44F0, 0x002ADE03);
        c.ecx = R32(c.esi);
        Push(c, 0x40800000u);
        Push(c, 0x1Cu);
        Push(c, c.ecx);
        CallAt(c, 0x000C44F0, 0x002ADE12);
        LoadSS(c, 0, R32(c.esp + 0x28u));
        W32(c.esi + 0x14u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x2Cu));
        c.esp = c.esp + 0x24u;
        W32(c.esi + 0x18u, c.xmm[0].u[0]);
    }
    return Ret(c, 0x8);
}

// SndVoice_SetVolume (002ADE30): a voice's (the handle at esi) parameter 1 set (SndVoice_SetParam) and kept at +0xC
// (ret 4) (in: ESI)
void SndVoice_SetVolume(X86Context& c) {
    c.eax = R32(c.esi);
    if (c.eax != 0xFFFFFFFFu) {
        c.ecx = R32(c.esp + 0x4u);
        Push(c, c.ecx);
        Push(c, 0x1u);
        Push(c, c.eax);
        CallAt(c, 0x000C44F0, 0x002ADE44);
        LoadSS(c, 0, R32(c.esp + 0x10u));
        c.esp = c.esp + 0xCu;
        W32(c.esi + 0xCu, c.xmm[0].u[0]);
    }
    return Ret(c, 0x4);
}

// SndVoice_GetLength (002ADE60): a voice's (the handle at eax) length (0xC4320), or 0 (in: EAX)
void SndVoice_GetLength(X86Context& c) {
    c.eax = R32(c.eax);
    if (c.eax == 0xFFFFFFFFu) {
        c.eax = 0u;
        return Ret(c);
    }
    Push(c, c.eax);
    CallAt(c, 0x000C4320, 0x002ADE70);
    c.esp = c.esp + 0x4u;
    return Ret(c);
}

// SndVoice_GetParamFloat (002ADE80): a voice's (the handle at eax) parameter 0 (0xC45D0 with -1.0), or 0x83EC5C on
// the x87 stack without a voice (in: EAX)
void SndVoice_GetParamFloat(X86Context& c) {
    c.eax = R32(c.eax);
    if (c.eax == 0xFFFFFFFFu) {
        x87_push(c, double(F(0x83EC5Cu)));
        return Ret(c);
    }
    Push(c, 0xBF800000u);
    Push(c, 0x0u);
    Push(c, c.eax);
    CallAt(c, 0x000C45D0, 0x002ADE9B);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// SndVoice_GetSoundHandle (002ADEE0): a voice's (the handle at eax) sound (SndVoice_GetSound, or 0xC5440 when cl is
// 0) when set (in: EAX, ECX)
void SndVoice_GetSoundHandle(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.eax);
    if (c.eax != 0xFFFFFFFFu) {
        ua = (c.ecx & 0xFF);
        Push(c, c.eax);
        if (ua != 0) {
            CallAt(c, 0x000C5400, 0x002ADEF1);
            c.esp = c.esp + 0x4u;
            return Ret(c);
        }
        CallAt(c, 0x000C5440, 0x002ADEFA);
        c.ecx = Pop(c);
    }
    return Ret(c);
}

// Snd_ReturnZeroFloat (002ADF00): returns 0.0 in xmm0
void Snd_ReturnZeroFloat(X86Context& c) {
    c.xmm[0] = X86Xmm{};
    return Ret(c);
}

// Snd_GetCountFloat (002ADF10): 0xC5A30 of eax as a float in xmm0
void Snd_GetCountFloat(X86Context& c) {
    Push(c, c.eax);
    CallAt(c, 0x000C5A30, 0x002ADF16);
    c.esp = c.esp + 0x4u;
    c.xmm[0].f[0] = float(int32_t(c.eax));
    return Ret(c);
}

// S_FindSoundByHashThunk (002ADF20): S_FindSoundByHash of eax
void S_FindSoundByHashThunk(X86Context& c) {
    Push(c, c.eax);
    CallAt(c, 0x000C5810, 0x002ADF26);
    c.esp = c.esp + 0x4u;
    return Ret(c);
}

// Snd_FindAliasByName (002AE160): the name (edx) hashed (Com_HashKeyNoCase) and looked up (0x2AE080) with the
// argument (ret 4)
void Snd_FindAliasByName(X86Context& c) {
    CallAt(c, 0x00292FE0, 0x002AE165);
    c.edx = R32(c.esp + 0x4u);
    Push(c, c.eax);
    CallAt(c, 0x002AE080, 0x002AE16F);
    return Ret(c, 0x4);
}

// SndVoice_HandleValid (002BD110): whether a handle (at eax) names a live entry of the table at 0x962860 (index
// below 0x200, serial matching) (in: EAX)
void SndVoice_HandleValid(X86Context& c) {
    c.ecx = R32(c.eax);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002BD13C;
    c.edx = R32(c.eax * 8 + 0x962864u);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_002BD13C;
    c.ecx = R32(c.eax * 8 + 0x962860u);
    if (c.ecx == 0) goto loc_002BD13C;
    SetLow8(c.eax, 0x1u);
    return Ret(c);
loc_002BD13C:
    SetLow8(c.eax, 0u);
    return Ret(c);
}

// Snd_InitParams (002BD2F0): a parameter record (eax) set to its defaults: 0, 0, 1, 1, 1, 1, 0, 0 (in: EAX)
void Snd_InitParams(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB20u));
    c.ecx = 0u;
    W32(c.eax, c.ecx);
    W32(c.eax + 0x4u, c.ecx);
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    W32(c.eax + 0x10u, c.xmm[0].u[0]);
    W32(c.eax + 0xCu, c.xmm[0].u[0]);
    W32(c.eax + 0x14u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    W32(c.eax + 0x18u, c.xmm[0].u[0]);
    W32(c.eax + 0x1Cu, c.ecx);
    return Ret(c);
}

// SndVoice_SetVelocityHandle (002BD460): a voice's (the handle at eax) velocity set from the vector at ecx
// (SndVoice_SetVelocity) (in: EAX, ECX)
void SndVoice_SetVelocityHandle(X86Context& c) {
    c.eax = R32(c.eax);
    c.esp = c.esp - 0xCu;
    if (c.eax != 0xFFFFFFFFu) {
        LoadSS(c, 0, R32(c.ecx));
        W32(c.esp, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.ecx + 0x4u));
        W32(c.esp + 0x4u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.ecx + 0x8u));
        c.ecx = c.esp;
        Push(c, c.ecx);
        Push(c, c.eax);
        W32(c.esp + 0x10u, c.xmm[0].u[0]);
        CallAt(c, 0x000C47D0, 0x002BD493);
        c.esp = c.esp + 0x8u;
    }
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// SndVoice_SetOriginHandle (002BD4A0): a voice's (the handle at eax) origin set from the vector at ecx
// (SndVoice_SetOrigin) (in: EAX, ECX)
void SndVoice_SetOriginHandle(X86Context& c) {
    c.eax = R32(c.eax);
    c.esp = c.esp - 0xCu;
    if (c.eax != 0xFFFFFFFFu) {
        LoadSS(c, 0, R32(c.ecx));
        W32(c.esp, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.ecx + 0x4u));
        W32(c.esp + 0x4u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.ecx + 0x8u));
        c.ecx = c.esp;
        Push(c, c.ecx);
        Push(c, c.eax);
        W32(c.esp + 0x10u, c.xmm[0].u[0]);
        CallAt(c, 0x000C4690, 0x002BD4D3);
        c.esp = c.esp + 0x8u;
    }
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Snd_InitVoiceRecord (002BDA00): a voice record (ecx) set to its defaults: handles -1, flags, volumes 1, ranges
// 0x83EC30 and 0x83EDB0 (in: ECX)
void Snd_InitVoiceRecord(X86Context& c) {
    LoadSS(c, 1, R32(0x83EC30u));
    LoadSS(c, 0, R32(0x83EB20u));
    c.eax = c.ecx;
    c.ecx = 0u;
    W32(c.eax + 0x20u, c.ecx);
    W32(c.eax + 0x24u, c.ecx);
    W32(c.eax + 0x2Cu, c.ecx);
    W32(c.eax + 0x14u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x83EDB0u));
    W32(c.eax, 0xFFFFFFFFu);
    W32(c.eax + 0x4u, 0xFFFFFFFFu);
    W8(c.eax + 0x8u, uint8_t((c.ecx & 0xFF)));
    W8(c.eax + 0x9u, uint8_t(0x1u));
    W32(c.eax + 0xCu, c.xmm[0].u[0]);
    W32(c.eax + 0x10u, c.xmm[0].u[0]);
    W32(c.eax + 0x18u, c.xmm[1].u[0]);
    W32(c.eax + 0x1Cu, c.xmm[0].u[0]);
    W32(c.eax + 0x2Cu, c.ecx);
    W32(c.eax + 0x28u, c.ecx);
    return Ret(c);
}

// S_StopChannelByHandle (002C8E10): the channel of a sound handle (the argument, serial checked against 0x962860)
// stopped (S_StopChannel) (ret 4)
void S_StopChannelByHandle(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002C8E5B;
    c.edx = R32(c.eax * 8 + 0x962864u);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_002C8E5B;
    c.edx = R32(c.eax * 8 + 0x962860u);
    if (c.edx == 0) goto loc_002C8E5B;
    Push(c, c.edi);
    c.edi = 0u;
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002C8E55;
    if (c.ecx != R32(c.eax * 8 + 0x962864u)) goto loc_002C8E55;
    c.edi = R32(c.eax * 8 + 0x962860u);
loc_002C8E55:
    CallAt(c, 0x002C3400, 0x002C8E5A);
    c.edi = Pop(c);
loc_002C8E5B:
    return Ret(c, 0x4);
}

// S_StopChannelThunk (002C8E60): a jump to S_StopChannel
void S_StopChannelThunk(X86Context& c) {
    return Jump(c, 0x002C3400);
}

// S_PlaySoundByHash (002C8E70): a sound by its hash (S_FindSoundByHash) played (S_PlaySoundAlias) with the ten
// arguments into esi, or esi's handle cleared when it is not found (ret 0x28) (in: EAX, ESI)
void S_PlaySoundByHash(X86Context& c) {
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000C5810, 0x002C8E7A);
        c.esp = c.esp + 0x4u;
        if (c.eax != 0xFFFFFFFFu) goto loc_002C8E8D;
    }
    W32(c.esi, 0x0u);
    c.eax = c.esi;
    return Ret(c, 0x28);
loc_002C8E8D:
    c.ecx = R32(c.esp + 0x28u);
    c.edx = R32(c.esp + 0x24u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x24u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x24u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x24u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x24u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x24u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x24u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x24u);
    Push(c, c.edx);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x28u);
    Push(c, c.esi);
    CallAt(c, 0x002C30A0, 0x002C8EC4);
    c.eax = c.esi;
    return Ret(c, 0x28);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002A8290) { decomp::Snd_IsAliasDefault(ctx); }
DECOMP_FUNC(002A8DF0) { decomp::Snd_SetFadeTarget(ctx); }
DECOMP_FUNC(002ADC10) { decomp::S_ClearVoiceAttenuationThunk(ctx); }
DECOMP_FUNC(002ADC20) { decomp::Snd_SetVoiceVolumeScaleThunk(ctx); }
DECOMP_FUNC(002ADC30) { decomp::Snd_IsReady(ctx); }
DECOMP_FUNC(002ADC70) { decomp::Snd_SetMasterVolumeClamped(ctx); }
DECOMP_FUNC(002ADCD0) { decomp::SndVoice_GetPosition(ctx); }
DECOMP_FUNC(002ADD00) { decomp::SndVoice_GetPaused(ctx); }
DECOMP_FUNC(002ADD10) { decomp::SndVoice_IsPlaying(ctx); }
DECOMP_FUNC(002ADD80) { decomp::SndVoice_StopHandle(ctx); }
DECOMP_FUNC(002ADD90) { decomp::SndVoice_ResumeHandle(ctx); }
DECOMP_FUNC(002ADDB0) { decomp::SndVoice_PauseHandle(ctx); }
DECOMP_FUNC(002ADDD0) { decomp::SndVoice_PlayHandle(ctx); }
DECOMP_FUNC(002ADDE0) { decomp::SndVoice_SetDistances(ctx); }
DECOMP_FUNC(002ADE30) { decomp::SndVoice_SetVolume(ctx); }
DECOMP_FUNC(002ADE60) { decomp::SndVoice_GetLength(ctx); }
DECOMP_FUNC(002ADE80) { decomp::SndVoice_GetParamFloat(ctx); }
DECOMP_FUNC(002ADEE0) { decomp::SndVoice_GetSoundHandle(ctx); }
DECOMP_FUNC(002ADF00) { decomp::Snd_ReturnZeroFloat(ctx); }
DECOMP_FUNC(002ADF10) { decomp::Snd_GetCountFloat(ctx); }
DECOMP_FUNC(002ADF20) { decomp::S_FindSoundByHashThunk(ctx); }
DECOMP_FUNC(002AE160) { decomp::Snd_FindAliasByName(ctx); }
DECOMP_FUNC(002BD110) { decomp::SndVoice_HandleValid(ctx); }
DECOMP_FUNC(002BD2F0) { decomp::Snd_InitParams(ctx); }
DECOMP_FUNC(002BD460) { decomp::SndVoice_SetVelocityHandle(ctx); }
DECOMP_FUNC(002BD4A0) { decomp::SndVoice_SetOriginHandle(ctx); }
DECOMP_FUNC(002BDA00) { decomp::Snd_InitVoiceRecord(ctx); }
namespace decomp::exact {
// SoundBank_Construct (002C36D0): a sound bank resource (esi) registered, its two flags cleared, its vtable set to
// 0x8327A8 and its table set up (SoundBankTable_Init); returned (in: ESI)
static void SoundBank_Construct(X86Context& c) {
    W32(c.esi, 0x838220u);  // 002C36D0 mov dword ptr [esi], 0x838220
    c.eax = R32(0x9719F8u);  // 002C36D6 mov eax, [0x009719F8]
    if (int32_t(c.eax) < int32_t(0x14u)) {  // 002C36DE jnl 0x002C36ED
        W32(c.eax * 4 + 0x9719FCu, c.esi);  // 002C36E0 mov [eax*4+0x9719FC], esi
        W32(0x9719F8u, R32(0x9719F8u) + 1u);  // 002C36E7 inc [0x009719F8]
    }
    SetLow8(c.eax, 0u);  // 002C36ED xor al, al
    W8(c.esi + 0x4u, uint8_t((c.eax & 0xFF)));  // 002C36EF mov byte ptr [esi+0x04], al
    W8(c.esi + 0x5u, uint8_t((c.eax & 0xFF)));  // 002C36F2 mov byte ptr [esi+0x05], al
    c.eax = c.esi + 0x8u;  // 002C36F5 lea eax, [esi+0x08]
    W32(c.esi, 0x8327A8u);  // 002C36F8 mov dword ptr [esi], 0x8327A8
    CallAt(c, 0x0001ED50, 0x002C3703);  // 002C36FE call 0x0001ED50
    c.eax = c.esi;  // 002C3703 mov eax, esi
    return Ret(c);  // 002C3705 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C36D0) { decomp::exact::SoundBank_Construct(ctx); }
DECOMP_FUNC(002C8E10) { decomp::S_StopChannelByHandle(ctx); }
DECOMP_FUNC(002C8E60) { decomp::S_StopChannelThunk(ctx); }
DECOMP_FUNC(002C8E70) { decomp::S_PlaySoundByHash(ctx); }

// ---- from scr_misc_api.cpp ----
// Game script interface functions (agent 1, round 24): weapons by name, level changes, client names, queued
// script events and waits on entities, objectives, noclip, players' ammo and teleport, shakes and rumbles, hud
// timers, key bindings, hint strings, tracers, game messages, sounds, entity anims (goal weights, knobs, blends),
// models, bounds, contents and links, from the table the game's script interface fills at 0x302xxx-0x30bxxx (after
// those of scr_game_api.cpp and scr_ent_api.cpp).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
// Script strings hold a pointer to their rep, whose text starts at +6.
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Sound_UnloadBankByName (003006D0): a script string: the sound bank of that name unloaded (0x2ce760)
void Sound_UnloadBankByName(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 003006D0 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 003006D4 mov eax, [eax]
    c.esp = c.esp - 0x20u;  // 003006D6 sub esp, 0x20
    if (c.eax != 0) {  // 003006DB jz 0x003006E2
        c.eax = c.eax + 0x6u;  // 003006DD add eax, 0x06
        goto loc_003006E4;  // 003006E0 jmp 0x003006E4
    }
    c.eax = 0u;  // 003006E2 xor eax, eax
loc_003006E4:
    Push(c, c.edi);  // 003006E4 push edi
    Push(c, c.eax);  // 003006E5 push eax
    c.ecx = c.esp + 0x8u;  // 003006E6 lea ecx, [esp+0x08]
    CallAt(c, 0x00011060, 0x003006EF);  // 003006EA call 0x00011060
    c.edi = R32(0x95F4C0u);  // 003006EF mov edi, [0x0095F4C0]
    Push(c, 0x1u);  // 003006F5 push 0x01
    c.ecx = c.esp + 0x8u;  // 003006F7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 003006FB push ecx
    CallAt(c, 0x002CE760, 0x00300701);  // 003006FC call 0x002CE760
    c.edi = Pop(c);  // 00300701 pop edi
    c.esp = c.esp + 0x20u;  // 00300702 add esp, 0x20
    return Ret(c);  // 00300705 ret
}

// Sound_LoadBankByName (00300710): a script string: the sound bank of that name loaded (0x2ce8f0)
void Sound_LoadBankByName(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00300710 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 00300714 mov eax, [eax]
    c.esp = c.esp - 0x20u;  // 00300716 sub esp, 0x20
    if (c.eax != 0) {  // 0030071B jz 0x00300722
        c.eax = c.eax + 0x6u;  // 0030071D add eax, 0x06
        goto loc_00300724;  // 00300720 jmp 0x00300724
    }
    c.eax = 0u;  // 00300722 xor eax, eax
loc_00300724:
    Push(c, c.eax);  // 00300724 push eax
    c.ecx = c.esp + 0x4u;  // 00300725 lea ecx, [esp+0x04]
    CallAt(c, 0x00011060, 0x0030072E);  // 00300729 call 0x00011060
    c.edx = R32(0x95F4C0u);  // 0030072E mov edx, [0x0095F4C0]
    Push(c, 0x1u);  // 00300734 push 0x01
    c.ecx = c.esp + 0x4u;  // 00300736 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0030073A push ecx
    Push(c, c.edx);  // 0030073B push edx
    CallAt(c, 0x002CE8F0, 0x00300741);  // 0030073C call 0x002CE8F0
    c.esp = c.esp + 0x20u;  // 00300741 add esp, 0x20
    return Ret(c);  // 00300744 ret
}
}  // namespace
DECOMP_FUNC(003006D0) { decomp::Sound_UnloadBankByName(ctx); }
DECOMP_FUNC(00300710) { decomp::Sound_LoadBankByName(ctx); }

// ---- a3 round 3 ----
// Agent 3, round 3: game functions of 0x1E0000 and above: a random sound variant.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r3.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Spg_FindRandomVariant (002AE080): a random variant of a sound by its key (UintMap_Find, rand)
void Spg_FindRandomVariant(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002AE080 mov ecx, [esp+0x04]
    c.eax = 0u;  // 002AE084 xor eax, eax
    if (c.ecx == c.eax) {  // 002AE088 jnz 0x002AE095
        W32(c.ebx, c.eax);  // 002AE08A mov [ebx], eax
        W32(c.ebx + 0x4u, c.eax);  // 002AE08C mov [ebx+0x04], eax
        W32(c.ebx + 0x8u, c.eax);  // 002AE08F mov [ebx+0x08], eax
        return Ret(c, 0x4);  // 002AE092 ret 0x04
    }
    Push(c, c.ebp);  // 002AE095 push ebp
    Push(c, c.edi);  // 002AE096 push edi
    c.edi = c.edx;  // 002AE097 mov edi, edx
    c.ebp = 0u;  // 002AE099 xor ebp, ebp
    c.edi = c.edi + 0xCu;  // 002AE09B add edi, 0x0C
    Push(c, c.esi);  // 002AE09E push esi
loc_002AE0A0:
    if (R32(c.edi - 0x8u) != 0xFFFFFFFFu) {  // 002AE0A4 jz 0x002AE0CF
        c.esi = R32(c.edi);  // 002AE0A6 mov esi, [edi]
        c.eax = c.esp + 0x10u;  // 002AE0A8 lea eax, [esp+0x10]
        Push(c, c.eax);  // 002AE0AC push eax
        c.ecx = c.esi + 0x8u;  // 002AE0AD lea ecx, [esi+0x08]
        Push(c, c.ecx);  // 002AE0B0 push ecx
        CallAt(c, 0x000231F0, 0x002AE0B6);  // 002AE0B1 call 0x000231F0
        if (c.eax != 0) {  // 002AE0B8 jz 0x002AE0CD
            c.eax = R32(c.eax);  // 002AE0BA mov eax, [eax]
            if (c.eax >= R32(c.esi + 0x10u)) {  // 002AE0BF jb 0x002AE0C3
                c.eax = 0u;  // 002AE0C1 xor eax, eax
            }
            c.edx = R32(c.esi + 0x14u);  // 002AE0C3 mov edx, [esi+0x14]
            c.eax = R32(c.edx + c.eax * 4);  // 002AE0C6 mov eax, [edx+eax*4]
            if (c.eax != 0) goto loc_002AE0E6;  // 002AE0CB jnz 0x002AE0E6
        }
        c.eax = 0u;  // 002AE0CD xor eax, eax
    }
    c.ebp = c.ebp + 1u;  // 002AE0CF inc ebp
    c.edi = c.edi + 0xCu;  // 002AE0D0 add edi, 0x0C
    if (int32_t(c.ebp) < int32_t(0x20u)) goto loc_002AE0A0;  // 002AE0D6 jl 0x002AE0A0
loc_002AE0D8:
    c.esi = Pop(c);  // 002AE0D8 pop esi
    c.edi = Pop(c);  // 002AE0D9 pop edi
    W32(c.ebx, c.eax);  // 002AE0DA mov [ebx], eax
    W32(c.ebx + 0x4u, c.eax);  // 002AE0DC mov [ebx+0x04], eax
    c.ebp = Pop(c);  // 002AE0DF pop ebp
    W32(c.ebx + 0x8u, c.eax);  // 002AE0E0 mov [ebx+0x08], eax
    return Ret(c, 0x4);  // 002AE0E3 ret 0x04
loc_002AE0E6:
    c.esi = R32(c.eax + 0x4u);  // 002AE0E6 mov esi, [eax+0x04]
    c.eax = R32(c.esi);  // 002AE0E9 mov eax, [esi]
    c.esi = c.esi + 0x4u;  // 002AE0EB add esi, 0x04
    if (c.eax != 0x1u) {  // 002AE0F1 jz 0x002AE103
        c.esi = Pop(c);  // 002AE0F3 pop esi
        c.eax = 0u;  // 002AE0F4 xor eax, eax
        c.edi = Pop(c);  // 002AE0F6 pop edi
        W32(c.ebx, c.eax);  // 002AE0F7 mov [ebx], eax
        W32(c.ebx + 0x4u, c.eax);  // 002AE0F9 mov [ebx+0x04], eax
        c.ebp = Pop(c);  // 002AE0FC pop ebp
        W32(c.ebx + 0x8u, c.eax);  // 002AE0FD mov [ebx+0x08], eax
        return Ret(c, 0x4);  // 002AE100 ret 0x04
    }
    c.edi = R32(c.esi);  // 002AE103 mov edi, [esi]
    c.eax = 0u;  // 002AE105 xor eax, eax
    c.esi = c.esi + 0x4u;  // 002AE107 add esi, 0x04
    if (c.edi == c.eax) goto loc_002AE0D8;  // 002AE10C jz 0x002AE0D8
    CallAt(c, 0x001EFCC0, 0x002AE113);  // 002AE10E call 0x001EFCC0
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002AE113 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.edi; if (!d) x86_trap(c, 0x2AE114, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2AE114, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2AE114, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002AE114 idiv edi
    c.eax = R32(c.esi);  // 002AE116 mov eax, [esi]
    if (c.eax == 0xFFFFFFFFu) goto loc_002AE127;  // 002AE11B jz 0x002AE127
    if (c.edx != c.eax) goto loc_002AE127;  // 002AE11F jnz 0x002AE127
    c.eax = c.edx + 0x1u;  // 002AE121 lea eax, [edx+0x01]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002AE124 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.edi; if (!d) x86_trap(c, 0x2AE125, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2AE125, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2AE125, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002AE125 idiv edi
loc_002AE127:
    W32(c.esi, c.edx);  // 002AE127 mov [esi], edx
    c.esi = c.esi + 0x4u;  // 002AE129 add esi, 0x04
    c.eax = c.edx + c.edx * 2;  // 002AE12C lea eax, [edx+edx*2]
    c.edx = R32(c.esi + c.eax * 4);  // 002AE12F mov edx, [esi+eax*4]
    c.ebp = R32(c.esi + c.eax * 4 + 0x4u);  // 002AE132 mov ebp, [esi+eax*4+0x04]
    c.eax = c.esi + c.eax * 4;  // 002AE136 lea eax, [esi+eax*4]
    c.eax = R32(c.eax + 0x8u);  // 002AE139 mov eax, [eax+0x08]
    c.ecx = c.edi + c.edi * 2;  // 002AE13C lea ecx, [edi+edi*2]
    c.ecx = c.esi + c.ecx * 4;  // 002AE13F lea ecx, [esi+ecx*4]
    c.esi = Pop(c);  // 002AE142 pop esi
    c.ebp = c.ebp + c.ecx;  // 002AE143 add ebp, ecx
    c.edx = c.edx + c.ecx;  // 002AE145 add edx, ecx
    c.eax = c.eax + c.ecx;  // 002AE147 add eax, ecx
    c.edi = Pop(c);  // 002AE149 pop edi
    W32(c.ebx + 0x4u, c.ebp);  // 002AE14A mov [ebx+0x04], ebp
    W32(c.ebx, c.edx);  // 002AE14D mov [ebx], edx
    c.ebp = Pop(c);  // 002AE14F pop ebp
    W32(c.ebx + 0x8u, c.eax);  // 002AE150 mov [ebx+0x08], eax
    return Ret(c, 0x4);  // 002AE153 ret 0x04
}
}  // namespace decomp

DECOMP_FUNC(002AE080) { decomp::Spg_FindRandomVariant(ctx); }

// ---- a3 round 7 ----
// Agent 3, round 7: game functions of 0x209000-0x373400 (Live and voice, streaming and file system, loading screens, menus, actors, doors, ragdolls, renderer and client init).
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n7.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// S_OpenWaveBank (002CE830): the wave bank esi of the sound set edi opened (File_OpenRead of eax into +0x54) and its bank loaded (SndBank_LoadFromFile into +0x6c, +0x24 set); with the first argument (+5) set on failure; unless the second argument is set, waited for (SndBank_IsLoading, S_CheckWaveBankNotifies) and the load progress reported (ret 8)
void S_OpenWaveBank(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x95F6F4u);  // 002CE830 mov ecx, [0x0095F6F4]
    Push(c, c.ebx);  // 002CE836 push ebx
    c.ebx = R32(c.edi + c.esi * 4 + 0x3Cu);  // 002CE837 mov ebx, [edi+esi*4+0x3C]
    Push(c, c.ebp);  // 002CE83B push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002CE83C mov ebp, [esp+0x0C]
    Push(c, c.eax);  // 002CE840 push eax
    Push(c, c.ecx);  // 002CE841 push ecx
    CallAt(c, 0x000C9D40, 0x002CE847);  // 002CE842 call 0x000C9D40
    c.esp = c.esp + 0x8u;  // 002CE847 add esp, 0x08
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.edi + c.esi * 4 + 0x54u, c.eax);  // 002CE84D mov [edi+esi*4+0x54], eax
    if (ua == ub) goto loc_002CE8DD;  // 002CE851 jz 0x002CE8DD
    if (R32(c.edi + c.esi * 4 + 0x6Cu) != 0xFFFFFFFFu) goto loc_002CE8DD;  // 002CE85C jnz 0x002CE8DD
    Push(c, c.ebx);  // 002CE862 push ebx
    Push(c, c.eax);  // 002CE863 push eax
    Push(c, 0x0u);  // 002CE864 push 0x00
    CallAt(c, 0x000C6180, 0x002CE86B);  // 002CE866 call 0x000C6180
    c.esp = c.esp + 0xCu;  // 002CE86B add esp, 0x0C
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.ebx = 0x1u;  // 002CE871 mov ebx, 0x01
    W32(c.edi + c.esi * 4 + 0x6Cu, c.eax);  // 002CE876 mov [edi+esi*4+0x6C], eax
    W32(c.edi + c.esi * 4 + 0x24u, c.ebx);  // 002CE87A mov [edi+esi*4+0x24], ebx
    if (ua == ub) {  // 002CE87E jnz 0x002CE89D
        W8(c.ebp + 0x5u, uint8_t((c.ebx & 0xFF)));  // 002CE880 mov byte ptr [ebp+0x05], bl
        c.edx = R32(c.edi + c.esi * 4 + 0x54u);  // 002CE883 mov edx, [edi+esi*4+0x54]
        Push(c, c.edx);  // 002CE887 push edx
        CallAt(c, 0x000CAC90, 0x002CE88D);  // 002CE888 call 0x000CAC90
        c.esp = c.esp + 0x4u;  // 002CE88D add esp, 0x04
        c.ebp = Pop(c);  // 002CE890 pop ebp
        W32(c.edi + c.esi * 4 + 0x54u, 0xFFFFFFFFu);  // 002CE891 mov dword ptr [edi+esi*4+0x54], 0xFFFFFFFF
        c.ebx = Pop(c);  // 002CE899 pop ebx
        return Ret(c, 0x8);  // 002CE89A ret 0x08
    }
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x10u)));  // 002CE89D mov cl, byte ptr [esp+0x10]
    if ((c.ecx & 0xFF) != 0) goto loc_002CE8E1;  // 002CE8A3 jnz 0x002CE8E1
    Push(c, c.eax);  // 002CE8A5 push eax
    CallAt(c, 0x000C5C20, 0x002CE8AB);  // 002CE8A6 call 0x000C5C20
    c.esp = c.esp + 0x4u;  // 002CE8AB add esp, 0x04
    if (c.eax != c.ebx) goto loc_002CE8C9;  // 002CE8B0 jnz 0x002CE8C9
loc_002CE8B2:
    Push(c, c.ebp);  // 002CE8B2 push ebp
    CallAt(c, 0x002C8F60, 0x002CE8B8);  // 002CE8B3 call 0x002C8F60
    c.eax = R32(c.edi + c.esi * 4 + 0x6Cu);  // 002CE8B8 mov eax, [edi+esi*4+0x6C]
    Push(c, c.eax);  // 002CE8BC push eax
    CallAt(c, 0x000C5C20, 0x002CE8C2);  // 002CE8BD call 0x000C5C20
    c.esp = c.esp + 0x4u;  // 002CE8C2 add esp, 0x04
    if (c.eax == c.ebx) goto loc_002CE8B2;  // 002CE8C7 jz 0x002CE8B2
loc_002CE8C9:
    c.eax = R32(0x95F638u);  // 002CE8C9 mov eax, [0x0095F638]
    Push(c, 0x3F800000u);  // 002CE8CE push 0x3F800000
    CallAt(c, 0x0028BD30, 0x002CE8D8);  // 002CE8D3 call 0x0028BD30
    c.ebp = Pop(c);  // 002CE8D8 pop ebp
    c.ebx = Pop(c);  // 002CE8D9 pop ebx
    return Ret(c, 0x8);  // 002CE8DA ret 0x08
loc_002CE8DD:
    W8(c.ebp + 0x5u, uint8_t(0x1u));  // 002CE8DD mov byte ptr [ebp+0x05], 0x01
loc_002CE8E1:
    c.ebp = Pop(c);  // 002CE8E1 pop ebp
    c.ebx = Pop(c);  // 002CE8E2 pop ebx
    return Ret(c, 0x8);  // 002CE8E3 ret 0x08
}
}  // namespace decomp

DECOMP_FUNC(002CE830) { decomp::S_OpenWaveBank(ctx); }

// ---- a3 round 8 ----
// Agent 3, round 8: game, client, Live, stream, front end and file functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n8.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Snd_SetReverbPreset (002AD9D0): picks one of five reverb presets and sends its I3DL2 parameters
void Snd_SetReverbPreset(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 002AD9D0 sub esp, 0x30
    if (c.eax > 0x4u) goto loc_002ADBEA;  // 002AD9D6 jnbe 0x002ADBEA
    switch (R32(c.eax * 4 + 0x2ADBF0u)) {  // 002AD9DC jmp [eax*4+0x2ADBF0]
    case 0x2AD9E3u: goto loc_002AD9E3;
    case 0x2ADADFu: goto loc_002ADADF;
    case 0x2ADB5Bu: goto loc_002ADB5B;
    case 0x2ADA23u: goto loc_002ADA23;
    case 0x2ADA83u: goto loc_002ADA83;
    default: return Jump(c, R32(c.eax * 4 + 0x2ADBF0u));
    }
loc_002AD9E3:
    c.xmm[0] = X86Xmm{};  // 002AD9E3 xorps xmm0, xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002AD9E6 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x83EC58u));  // 002AD9EC movss xmm0, dword ptr [0x0083EC58]
    c.eax = c.esp;  // 002AD9F4 lea eax, [esp]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002AD9F7 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x83EC54u));  // 002AD9FD movss xmm0, dword ptr [0x0083EC54]
    W32(c.esp + 0x4u, 0xFFFFFF9Cu);  // 002ADA05 mov dword ptr [esp+0x04], 0xFFFFFF9C
    W32(c.esp + 0x14u, 0xFFFFF5D6u);  // 002ADA0D mov dword ptr [esp+0x14], 0xFFFFF5D6
    W32(c.esp + 0x1Cu, 0xC8u);  // 002ADA15 mov dword ptr [esp+0x1C], 0xC8
    Push(c, c.eax);  // 002ADA1D push eax
    goto loc_002ADB96;  // 002ADA1E jmp 0x002ADB96
loc_002ADA23:
    c.xmm[0] = X86Xmm{};  // 002ADA23 xorps xmm0, xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002ADA26 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x83EC50u));  // 002ADA2C movss xmm0, dword ptr [0x0083EC50]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002ADA34 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x83EC4Cu));  // 002ADA3A movss xmm0, dword ptr [0x0083EC4C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002ADA42 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x830670u));  // 002ADA48 movss xmm0, dword ptr [0x00830670]
    c.eax = 0xFFFFFC18u;  // 002ADA50 mov eax, 0xFFFFFC18
    c.ecx = c.esp;  // 002ADA55 lea ecx, [esp]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002ADA58 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EC48u));  // 002ADA5E movss xmm0, dword ptr [0x0083EC48]
    W32(c.esp, c.eax);  // 002ADA66 mov [esp], eax
    W32(c.esp + 0x4u, c.eax);  // 002ADA69 mov [esp+0x04], eax
    W32(c.esp + 0x14u, 0xFFFFFDA6u);  // 002ADA6D mov dword ptr [esp+0x14], 0xFFFFFDA6
    W32(c.esp + 0x1Cu, 0xC6u);  // 002ADA75 mov dword ptr [esp+0x1C], 0xC6
    Push(c, c.ecx);  // 002ADA7D push ecx
    goto loc_002ADBBA;  // 002ADA7E jmp 0x002ADBBA
loc_002ADA83:
    c.xmm[0] = X86Xmm{};  // 002ADA83 xorps xmm0, xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002ADA86 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x83EC44u));  // 002ADA8C movss xmm0, dword ptr [0x0083EC44]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002ADA94 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x83EC54u));  // 002ADA9A movss xmm0, dword ptr [0x0083EC54]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002ADAA2 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x83EC1Cu));  // 002ADAA8 movss xmm0, dword ptr [0x0083EC1C]
    c.edx = c.esp;  // 002ADAB0 lea edx, [esp]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002ADAB3 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EC40u));  // 002ADAB9 movss xmm0, dword ptr [0x0083EC40]
    W32(c.esp + 0x4u, 0xFFFFFE3Au);  // 002ADAC1 mov dword ptr [esp+0x04], 0xFFFFFE3A
    W32(c.esp + 0x14u, 0xFFFFF992u);  // 002ADAC9 mov dword ptr [esp+0x14], 0xFFFFF992
    W32(c.esp + 0x1Cu, 0x35u);  // 002ADAD1 mov dword ptr [esp+0x1C], 0x35
    Push(c, c.edx);  // 002ADAD9 push edx
    goto loc_002ADBB2;  // 002ADADA jmp 0x002ADBB2
loc_002ADADF:
    c.xmm[0] = X86Xmm{};  // 002ADADF xorps xmm0, xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002ADAE2 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x83EC58u));  // 002ADAE8 movss xmm0, dword ptr [0x0083EC58]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002ADAF0 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x83EC3Cu));  // 002ADAF6 movss xmm0, dword ptr [0x0083EC3C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002ADAFE movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x83EC38u));  // 002ADB04 movss xmm0, dword ptr [0x0083EC38]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002ADB0C movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EC34u));  // 002ADB12 movss xmm0, dword ptr [0x0083EC34]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002ADB1A movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83EC30u));  // 002ADB20 movss xmm0, dword ptr [0x0083EC30]
    c.eax = c.esp;  // 002ADB28 lea eax, [esp]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002ADB2B movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83EB90u));  // 002ADB31 movss xmm0, dword ptr [0x0083EB90]
    W32(c.esp, 0xFFFFFC18u);  // 002ADB39 mov dword ptr [esp], 0xFFFFFC18
    W32(c.esp + 0x4u, 0xFFFFFCE0u);  // 002ADB40 mov dword ptr [esp+0x04], 0xFFFFFCE0
    W32(c.esp + 0x14u, 0xFFFFF71Fu);  // 002ADB48 mov dword ptr [esp+0x14], 0xFFFFF71F
    W32(c.esp + 0x1Cu, 0xFFFFF757u);  // 002ADB50 mov dword ptr [esp+0x1C], 0xFFFFF757
    Push(c, c.eax);  // 002ADB58 push eax
    goto loc_002ADBCE;  // 002ADB59 jmp 0x002ADBCE
loc_002ADB5B:
    c.xmm[0] = X86Xmm{};  // 002ADB5B xorps xmm0, xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002ADB5E movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x83EC58u));  // 002ADB64 movss xmm0, dword ptr [0x0083EC58]
    c.ecx = c.esp;  // 002ADB6C lea ecx, [esp]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002ADB6F movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x83EC2Cu));  // 002ADB75 movss xmm0, dword ptr [0x0083EC2C]
    W32(c.esp + 0x4u, 0xFFFFFEF2u);  // 002ADB7D mov dword ptr [esp+0x04], 0xFFFFFEF2
    W32(c.esp + 0x14u, 0xFFFFFB4Cu);  // 002ADB85 mov dword ptr [esp+0x14], 0xFFFFFB4C
    W32(c.esp + 0x1Cu, 0xFFFFFFFCu);  // 002ADB8D mov dword ptr [esp+0x1C], 0xFFFFFFFC
    Push(c, c.ecx);  // 002ADB95 push ecx
loc_002ADB96:
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002ADB96 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x83EC38u));  // 002ADB9C movss xmm0, dword ptr [0x0083EC38]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002ADBA4 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EC34u));  // 002ADBAA movss xmm0, dword ptr [0x0083EC34]
loc_002ADBB2:
    W32(c.esp + 0x4u, 0xFFFFFC18u);  // 002ADBB2 mov dword ptr [esp+0x04], 0xFFFFFC18
loc_002ADBBA:
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002ADBBA movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83EB90u));  // 002ADBC0 movss xmm0, dword ptr [0x0083EB90]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002ADBC8 movss [esp+0x28], xmm0
loc_002ADBCE:
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002ADBCE movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x83EC28u));  // 002ADBD4 movss xmm0, dword ptr [0x0083EC28]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002ADBDC movss [esp+0x30], xmm0
    CallAt(c, 0x000C72F0, 0x002ADBE7);  // 002ADBE2 call 0x000C72F0
    c.esp = c.esp + 0x4u;  // 002ADBE7 add esp, 0x04
loc_002ADBEA:
    c.esp = c.esp + 0x30u;  // 002ADBEA add esp, 0x30
    return Ret(c);  // 002ADBED ret
}

// SoundManager_Ctor (002BDA60): the sound manager esi made: its 512 voice slots (48 bytes) reset, its update function (0x1b9a0) registered in 0x988780 (to 32), the voice pools allocated (SndVoice_AllocPools, Z_Malloc into +0x6000), the sound system started (SndSys_Init, attenuation 2, volume 1, voice attenuation cleared) with its listener defaults, and +0x6014, +0x6018 reset; returns esi
void SoundManager_Ctor(X86Context& c) {
    LoadSS(c, 1, R32(0x83EC30u));  // 002BDA60 movss xmm1, dword ptr [0x0083EC30]
    LoadSS(c, 2, R32(0x83EDB0u));  // 002BDA68 movss xmm2, dword ptr [0x0083EDB0]
    c.esp = c.esp - 0x30u;  // 002BDA70 sub esp, 0x30
    Push(c, c.edi);  // 002BDA73 push edi
    c.ecx = 0u;  // 002BDA74 xor ecx, ecx
    c.eax = c.esi + 0x24u;  // 002BDA76 lea eax, [esi+0x24]
    c.edx = 0x200u;  // 002BDA79 mov edx, 0x200
    c.edi = c.edi | 0xFFFFFFFFu;  // 002BDA7E or edi, 0xFFFFFFFF
loc_002BDA81:
    LoadSS(c, 0, R32(0x83EB20u));  // 002BDA81 movss xmm0, dword ptr [0x0083EB20]
    W32(c.eax - 0x4u, c.ecx);  // 002BDA89 mov [eax-0x04], ecx
    W32(c.eax, c.ecx);  // 002BDA8C mov [eax], ecx
    W32(c.eax + 0x8u, c.ecx);  // 002BDA8E mov [eax+0x08], ecx
    W32(c.eax - 0x24u, c.edi);  // 002BDA91 mov [eax-0x24], edi
    W32(c.eax - 0x20u, c.edi);  // 002BDA94 mov [eax-0x20], edi
    W8(c.eax - 0x1Cu, uint8_t((c.ecx & 0xFF)));  // 002BDA97 mov byte ptr [eax-0x1C], cl
    W8(c.eax - 0x1Bu, uint8_t(0x1u));  // 002BDA9A mov byte ptr [eax-0x1B], 0x01
    W32(c.eax - 0x18u, c.xmm[0].u[0]);  // 002BDA9E movss [eax-0x18], xmm0
    W32(c.eax - 0x14u, c.xmm[0].u[0]);  // 002BDAA3 movss [eax-0x14], xmm0
    W32(c.eax - 0x10u, c.xmm[1].u[0]);  // 002BDAA8 movss [eax-0x10], xmm1
    W32(c.eax - 0xCu, c.xmm[2].u[0]);  // 002BDAAD movss [eax-0x0C], xmm2
    W32(c.eax - 0x8u, c.xmm[0].u[0]);  // 002BDAB2 movss [eax-0x08], xmm0
    W32(c.eax + 0x8u, c.ecx);  // 002BDAB7 mov [eax+0x08], ecx
    W32(c.eax + 0x4u, c.ecx);  // 002BDABA mov [eax+0x04], ecx
    c.eax = c.eax + 0x30u;  // 002BDABD add eax, 0x30
    c.edx = c.edx - 1u;  // 002BDAC0 dec edx
    if (c.edx != 0) goto loc_002BDA81;  // 002BDAC1 jnz 0x002BDA81
    c.eax = R32(0x988780u);  // 002BDAC3 mov eax, [0x00988780]
    if (int32_t(c.eax) < int32_t(0x20u)) {  // 002BDACB jnl 0x002BDADE
        W32(c.eax * 4 + 0x988784u, 0x1B9A0u);  // 002BDACD mov dword ptr [eax*4+0x988784], 0x1B9A0
        W32(0x988780u, R32(0x988780u) + 1u);  // 002BDAD8 inc [0x00988780]
    }
    c.eax = c.esi + 0x6004u;  // 002BDADE lea eax, [esi+0x6004]
    Push(c, c.eax);  // 002BDAE4 push eax
    W32(c.eax, 0x200u);  // 002BDAE5 mov dword ptr [eax], 0x200
    W32(c.esi + 0x6008u, 0x1u);  // 002BDAEB mov dword ptr [esi+0x6008], 0x01
    CallAt(c, 0x000C35A0, 0x002BDAFA);  // 002BDAF5 call 0x000C35A0
    Push(c, c.eax);  // 002BDAFA push eax
    CallAt(c, 0x00042C10, 0x002BDB00);  // 002BDAFB call 0x00042C10
    Push(c, c.eax);  // 002BDB00 push eax
    W32(c.esi + 0x6000u, c.eax);  // 002BDB01 mov [esi+0x6000], eax
    CallAt(c, 0x000C3850, 0x002BDB0C);  // 002BDB07 call 0x000C3850
    Push(c, 0x2u);  // 002BDB0C push 0x02
    CallAt(c, 0x000C3500, 0x002BDB13);  // 002BDB0E call 0x000C3500
    Push(c, 0x3F800000u);  // 002BDB13 push 0x3F800000
    CallAt(c, 0x000C6490, 0x002BDB1D);  // 002BDB18 call 0x000C6490
    CallAt(c, 0x000C53B0, 0x002BDB22);  // 002BDB1D call 0x000C53B0
    c.xmm[0] = X86Xmm{};  // 002BDB22 xorps xmm0, xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002BDB25 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83EC58u));  // 002BDB2B movss xmm0, dword ptr [0x0083EC58]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002BDB33 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83EC54u));  // 002BDB39 movss xmm0, dword ptr [0x0083EC54]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002BDB41 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x83EC38u));  // 002BDB47 movss xmm0, dword ptr [0x0083EC38]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002BDB4F movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83EC34u));  // 002BDB55 movss xmm0, dword ptr [0x0083EC34]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002BDB5D movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EB90u));  // 002BDB63 movss xmm0, dword ptr [0x0083EB90]
    c.eax = c.esp + 0x18u;  // 002BDB6B lea eax, [esp+0x18]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002BDB6F movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 002BDB75 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EC28u));  // 002BDB7B movss xmm0, dword ptr [0x0083EC28]
    Push(c, c.eax);  // 002BDB83 push eax
    W32(c.esp + 0x1Cu, 0xFFFFFC18u);  // 002BDB84 mov dword ptr [esp+0x1C], 0xFFFFFC18
    W32(c.esp + 0x20u, 0xFFFFFF9Cu);  // 002BDB8C mov dword ptr [esp+0x20], 0xFFFFFF9C
    W32(c.esp + 0x30u, 0xFFFFF5D6u);  // 002BDB94 mov dword ptr [esp+0x30], 0xFFFFF5D6
    W32(c.esp + 0x38u, 0xC8u);  // 002BDB9C mov dword ptr [esp+0x38], 0xC8
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 002BDBA4 movss [esp+0x48], xmm0
    CallAt(c, 0x000C72F0, 0x002BDBAF);  // 002BDBAA call 0x000C72F0
    LoadSS(c, 0, R32(0x83EB20u));  // 002BDBAF movss xmm0, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x18u;  // 002BDBB7 add esp, 0x18
    W32(c.esi + 0x6014u, c.edi);  // 002BDBBA mov [esi+0x6014], edi
    W32(c.esi + 0x6018u, c.xmm[0].u[0]);  // 002BDBC0 movss [esi+0x6018], xmm0
    c.eax = c.esi;  // 002BDBC8 mov eax, esi
    c.edi = Pop(c);  // 002BDBCA pop edi
    c.esp = c.esp + 0x30u;  // 002BDBCB add esp, 0x30
    return Ret(c);  // 002BDBCE ret
}

// S_LoadSoundBank (002CE8F0): the sound bank named by the 32-byte key in the first argument found among the zone's banks (+8 count, 0x84 bytes each from +0xc) and its wave banks opened (S_OpenWaveBank: the streamed one +0x50, then the language's +0x3c), from the zone's memory context (0x95f638, slot +0x20); a debug break when it has neither; not found, +5 set (ret 0xc)
void S_LoadSoundBank(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 002CE8F0 push ebx
    Push(c, c.ebp);  // 002CE8F1 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002CE8F2 mov ebp, [esp+0x0C]
    c.eax = R32(c.ebp + 0x8u);  // 002CE8F6 mov eax, [ebp+0x08]
    Push(c, c.esi);  // 002CE8F9 push esi
    c.esi = 0u;  // 002CE8FA xor esi, esi
    ua = c.eax;
    Push(c, c.edi);  // 002CE8FE push edi
    if (int32_t(ua) <= 0) goto loc_002CE952;  // 002CE8FF jle 0x002CE952
    c.ecx = R32(c.esp + 0x18u);  // 002CE901 mov ecx, [esp+0x18]
    c.edx = c.ebp;  // 002CE905 mov edx, ebp
    c.edx = c.edx - c.ecx;  // 002CE907 sub edx, ecx
    c.edi = c.ebp + 0xCu;  // 002CE909 lea edi, [ebp+0x0C]
    c.edx = c.edx + 0xCu;  // 002CE90C add edx, 0x0C
loc_002CE910:
    c.eax = R32(c.esp + 0x18u);  // 002CE910 mov eax, [esp+0x18]
    c.ecx = 0u;  // 002CE914 xor ecx, ecx
loc_002CE916:
    c.ebx = R32(c.edx + c.eax * 1);  // 002CE916 mov ebx, [edx+eax*1]
    if (c.ebx == R32(c.eax)) {  // 002CE91B jnz 0x002CE93E
        c.ecx = c.ecx + 1u;  // 002CE91D inc ecx
        c.eax = c.eax + 0x4u;  // 002CE91E add eax, 0x04
        if (int32_t(c.ecx) < int32_t(0x8u)) goto loc_002CE916;  // 002CE924 jl 0x002CE916
        c.eax = R32(c.edi + 0x20u);  // 002CE926 mov eax, [edi+0x20]
        if (int32_t(c.eax) < 0) goto loc_002CE95D;  // 002CE92B jl 0x002CE95D
        if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_002CE95D;  // 002CE930 jnl 0x002CE95D
        c.ecx = R32(0x95F638u);  // 002CE932 mov ecx, [0x0095F638]
        c.eax = R32(c.ecx + c.eax * 4 + 0x38u);  // 002CE938 mov eax, [ecx+eax*4+0x38]
        goto loc_002CE95F;  // 002CE93C jmp 0x002CE95F
    }
    c.eax = R32(c.ebp + 0x8u);  // 002CE93E mov eax, [ebp+0x08]
    c.esi = c.esi + 1u;  // 002CE941 inc esi
    c.edi = c.edi + 0x84u;  // 002CE942 add edi, 0x84
    c.edx = c.edx + 0x84u;  // 002CE948 add edx, 0x84
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_002CE910;  // 002CE950 jl 0x002CE910
loc_002CE952:
    W8(c.ebp + 0x5u, uint8_t(0x1u));  // 002CE952 mov byte ptr [ebp+0x05], 0x01
loc_002CE956:
    c.edi = Pop(c);  // 002CE956 pop edi
    c.esi = Pop(c);  // 002CE957 pop esi
    c.ebp = Pop(c);  // 002CE958 pop ebp
    c.ebx = Pop(c);  // 002CE959 pop ebx
    return Ret(c, 0xC);  // 002CE95A ret 0x0C
loc_002CE95D:
    c.eax = 0u;  // 002CE95D xor eax, eax
loc_002CE95F:
    c.ebx = c.eax + 0x8u;  // 002CE95F lea ebx, [eax+0x08]
    c.eax = R32(c.edi + 0x50u);  // 002CE962 mov eax, [edi+0x50]
    if (c.eax != 0) {  // 002CE967 jz 0x002CE97B
        c.edx = R32(c.esp + 0x1Cu);  // 002CE969 mov edx, [esp+0x1C]
        Push(c, c.edx);  // 002CE96D push edx
        Push(c, c.ebp);  // 002CE96E push ebp
        c.esi = 0x5u;  // 002CE96F mov esi, 0x05
        c.eax = c.ebx;  // 002CE974 mov eax, ebx
        CallAt(c, 0x002CE830, 0x002CE97B);  // 002CE976 call 0x002CE830
    }
    c.esi = R32(0x95F5DCu);  // 002CE97B mov esi, [0x0095F5DC]
    c.eax = R32(c.edi + c.esi * 4 + 0x3Cu);  // 002CE981 mov eax, [edi+esi*4+0x3C]
    if (c.eax != 0) {  // 002CE987 jz 0x002CE9A4
        c.eax = R32(c.esp + 0x1Cu);  // 002CE989 mov eax, [esp+0x1C]
        Push(c, c.eax);  // 002CE98D push eax
        Push(c, c.ebp);  // 002CE98E push ebp
        c.eax = c.ebx;  // 002CE98F mov eax, ebx
        CallAt(c, 0x002CE830, 0x002CE996);  // 002CE991 call 0x002CE830
        c.esi = R32(0x95F5DCu);  // 002CE996 mov esi, [0x0095F5DC]
        c.eax = R32(c.edi + c.esi * 4 + 0x3Cu);  // 002CE99C mov eax, [edi+esi*4+0x3C]
        if (c.eax != 0) goto loc_002CE956;  // 002CE9A2 jnz 0x002CE956
    }
    c.eax = R32(c.edi + 0x50u);  // 002CE9A4 mov eax, [edi+0x50]
    if (c.eax != 0) goto loc_002CE956;  // 002CE9A9 jnz 0x002CE956
    CallAt(c, 0x00042460, 0x002CE9B0);  // 002CE9AB call 0x00042460
    c.edi = Pop(c);  // 002CE9B0 pop edi
    c.esi = Pop(c);  // 002CE9B1 pop esi
    c.ebp = Pop(c);  // 002CE9B2 pop ebp
    c.ebx = Pop(c);  // 002CE9B3 pop ebx
    return Ret(c, 0xC);  // 002CE9B4 ret 0x0C
}
}  // namespace decomp

DECOMP_FUNC(002AD9D0) { decomp::Snd_SetReverbPreset(ctx); }
DECOMP_FUNC(002BDA60) { decomp::SoundManager_Ctor(ctx); }
DECOMP_HOOKED_FUNC(002CE8F0) { decomp::S_LoadSoundBank(ctx); }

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

// S_StartAliasVoice (002BD520): starts a voice playing a sound alias
void S_StartAliasVoice(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.ecx = uint32_t(R8(c.esp + 0x20u));  // 002BD520 movzx ecx, byte ptr [esp+0x20]
    c.esp = c.esp - 0xCu;  // 002BD525 sub esp, 0x0C
    Push(c, c.ebp);  // 002BD528 push ebp
    c.ebp = R32(c.esp + 0x24u);  // 002BD529 mov ebp, [esp+0x24]
    Push(c, c.ecx);  // 002BD52D push ecx
    Push(c, c.edi);  // 002BD52E push edi
    W32(c.esi + 0x4u, c.edi);  // 002BD52F mov [esi+0x04], edi
    W8(c.esi + 0x9u, uint8_t((c.eax & 0xFF)));  // 002BD532 mov byte ptr [esi+0x09], al
    CallAt(c, 0x000C3D00, 0x002BD53A);  // 002BD535 call 0x000C3D00
    c.esp = c.esp + 0x8u;  // 002BD53A add esp, 0x08
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esi, c.eax);  // 002BD540 mov [esi], eax
    if (ua == ub) goto loc_002BD763;  // 002BD542 jz 0x002BD763
    Push(c, c.ebx);  // 002BD548 push ebx
    Push(c, c.edi);  // 002BD549 push edi
    CallAt(c, 0x000C5990, 0x002BD54F);  // 002BD54A call 0x000C5990
    c.ebx = c.eax;  // 002BD54F mov ebx, eax
    c.esp = c.esp + 0x4u;  // 002BD551 add esp, 0x04
    if (c.ebx < 0x10000u) {  // 002BD55A jnb 0x002BD561
        c.ebx = 0x83755Cu;  // 002BD55C mov ebx, 0x83755C
    }
    Push(c, 0x83755Cu);  // 002BD561 push 0x83755C
    Push(c, c.ebx);  // 002BD566 push ebx
    CallAt(c, 0x001F1443, 0x002BD56C);  // 002BD567 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002BD56C add esp, 0x08
    if (c.eax != 0) {  // 002BD571 jz 0x002BD581
        Push(c, 0x837554u);  // 002BD573 push 0x837554
        Push(c, c.ebx);  // 002BD578 push ebx
        CallAt(c, 0x001F1443, 0x002BD57E);  // 002BD579 call 0x001F1443
        c.esp = c.esp + 0x8u;  // 002BD57E add esp, 0x08
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 002BD581 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 002BD589 movss [esi+0x1C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002BD58E movss xmm0, dword ptr [esp+0x18]
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    c.ebx = Pop(c);  // 002BD59B pop ebx
    if (fa > fb) {  // 002BD59C jbe 0x002BD5A6
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002BD59E movss [esp+0x30], xmm0
        goto loc_002BD5BA;  // 002BD5A4 jmp 0x002BD5BA
    }
    Push(c, 0x3F800000u);  // 002BD5A6 push 0x3F800000
    Push(c, 0x0u);  // 002BD5AB push 0x00
    Push(c, c.edi);  // 002BD5AD push edi
    CallAt(c, 0x000C59B0, 0x002BD5B3);  // 002BD5AE call 0x000C59B0
    FstpF_a3r10(c, c.esp + 0x3Cu);  // 002BD5B3 fstp [esp+0x3C]
    c.esp = c.esp + 0xCu;  // 002BD5B7 add esp, 0x0C
loc_002BD5BA:
    c.eax = R32(c.esi);  // 002BD5BA mov eax, [esi]
    if (c.eax != 0xFFFFFFFFu) {  // 002BD5BF jz 0x002BD5E8
        LoadSS(c, 0, R32(c.esi + 0x1Cu));  // 002BD5C1 movss xmm0, dword ptr [esi+0x1C]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x30u);  // 002BD5C6 mulss xmm0, [esp+0x30]
        Push(c, c.ecx);  // 002BD5CC push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 002BD5CD movss [esp], xmm0
        Push(c, 0x0u);  // 002BD5D2 push 0x00
        Push(c, c.eax);  // 002BD5D4 push eax
        CallAt(c, 0x000C44F0, 0x002BD5DA);  // 002BD5D5 call 0x000C44F0
        LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 002BD5DA movss xmm0, dword ptr [esp+0x3C]
        c.esp = c.esp + 0xCu;  // 002BD5E0 add esp, 0x0C
        W32(c.esi + 0x10u, c.xmm[0].u[0]);  // 002BD5E3 movss [esi+0x10], xmm0
    }
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002BD5E8 movss xmm0, dword ptr [esp+0x18]
    if (c.xmm[0].f[0] > F(0x83EAFCu)) {  // 002BD5F5 jbe 0x002BD5FF
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002BD5F7 movss [esp+0x30], xmm0
        goto loc_002BD613;  // 002BD5FD jmp 0x002BD613
    }
    Push(c, 0x3F800000u);  // 002BD5FF push 0x3F800000
    Push(c, 0x1u);  // 002BD604 push 0x01
    Push(c, c.edi);  // 002BD606 push edi
    CallAt(c, 0x000C59B0, 0x002BD60C);  // 002BD607 call 0x000C59B0
    FstpF_a3r10(c, c.esp + 0x3Cu);  // 002BD60C fstp [esp+0x3C]
    c.esp = c.esp + 0xCu;  // 002BD610 add esp, 0x0C
loc_002BD613:
    c.eax = R32(c.esi);  // 002BD613 mov eax, [esi]
    if (c.eax != 0xFFFFFFFFu) {  // 002BD618 jz 0x002BD635
        c.edx = R32(c.esp + 0x30u);  // 002BD61A mov edx, [esp+0x30]
        Push(c, c.edx);  // 002BD61E push edx
        Push(c, 0x1u);  // 002BD61F push 0x01
        Push(c, c.eax);  // 002BD621 push eax
        CallAt(c, 0x000C44F0, 0x002BD627);  // 002BD622 call 0x000C44F0
        LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 002BD627 movss xmm0, dword ptr [esp+0x3C]
        c.esp = c.esp + 0xCu;  // 002BD62D add esp, 0x0C
        W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 002BD630 movss [esi+0x0C], xmm0
    }
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002BD635 movss xmm0, dword ptr [esp+0x20]
    if (c.xmm[0].f[0] > F(0x83EAFCu)) {  // 002BD642 jbe 0x002BD64C
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002BD644 movss [esp+0x24], xmm0
        goto loc_002BD660;  // 002BD64A jmp 0x002BD660
    }
    Push(c, 0x44BB8000u);  // 002BD64C push 0x44BB8000
    Push(c, 0x1Au);  // 002BD651 push 0x1A
    Push(c, c.edi);  // 002BD653 push edi
    CallAt(c, 0x000C59B0, 0x002BD659);  // 002BD654 call 0x000C59B0
    FstpF_a3r10(c, c.esp + 0x30u);  // 002BD659 fstp [esp+0x30]
    c.esp = c.esp + 0xCu;  // 002BD65D add esp, 0x0C
loc_002BD660:
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 002BD660 movss xmm0, dword ptr [esp+0x1C]
    if (c.xmm[0].f[0] > F(0x83EAFCu)) {  // 002BD66D jbe 0x002BD677
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002BD66F movss [esp+0x30], xmm0
        goto loc_002BD68B;  // 002BD675 jmp 0x002BD68B
    }
    Push(c, 0x42480000u);  // 002BD677 push 0x42480000
    Push(c, 0x19u);  // 002BD67C push 0x19
    Push(c, c.edi);  // 002BD67E push edi
    CallAt(c, 0x000C59B0, 0x002BD684);  // 002BD67F call 0x000C59B0
    FstpF_a3r10(c, c.esp + 0x3Cu);  // 002BD684 fstp [esp+0x3C]
    c.esp = c.esp + 0xCu;  // 002BD688 add esp, 0x0C
loc_002BD68B:
    c.eax = R32(c.esi);  // 002BD68B mov eax, [esi]
    if (c.eax == 0xFFFFFFFFu) goto loc_002BD749;  // 002BD690 jz 0x002BD749
    c.ecx = R32(c.esp + 0x30u);  // 002BD696 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 002BD69A push ecx
    Push(c, 0x19u);  // 002BD69B push 0x19
    Push(c, c.eax);  // 002BD69D push eax
    CallAt(c, 0x000C44F0, 0x002BD6A3);  // 002BD69E call 0x000C44F0
    c.edx = R32(c.esp + 0x30u);  // 002BD6A3 mov edx, [esp+0x30]
    c.eax = R32(c.esi);  // 002BD6A7 mov eax, [esi]
    Push(c, c.edx);  // 002BD6A9 push edx
    Push(c, 0x1Au);  // 002BD6AA push 0x1A
    Push(c, c.eax);  // 002BD6AC push eax
    CallAt(c, 0x000C44F0, 0x002BD6B2);  // 002BD6AD call 0x000C44F0
    c.ecx = R32(c.esi);  // 002BD6B2 mov ecx, [esi]
    Push(c, 0x40800000u);  // 002BD6B4 push 0x40800000
    Push(c, 0x1Cu);  // 002BD6B9 push 0x1C
    Push(c, c.ecx);  // 002BD6BB push ecx
    CallAt(c, 0x000C44F0, 0x002BD6C1);  // 002BD6BC call 0x000C44F0
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 002BD6C1 movss xmm0, dword ptr [esp+0x54]
    c.eax = R32(c.esi);  // 002BD6C7 mov eax, [esi]
    c.esp = c.esp + 0x24u;  // 002BD6C9 add esp, 0x24
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 002BD6CF movss [esi+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 002BD6D4 movss xmm0, dword ptr [esp+0x24]
    W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 002BD6DA movss [esi+0x18], xmm0
    if (ua == ub) goto loc_002BD749;  // 002BD6DF jz 0x002BD749
    LoadSS(c, 0, R32(c.ebp));  // 002BD6E1 movss xmm0, dword ptr [ebp]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002BD6E6 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x4u));  // 002BD6EC movss xmm0, dword ptr [ebp+0x04]
    c.edx = c.esp + 0x4u;  // 002BD6F1 lea edx, [esp+0x04]
    Push(c, c.edx);  // 002BD6F5 push edx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002BD6F6 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x8u));  // 002BD6FC movss xmm0, dword ptr [ebp+0x08]
    Push(c, c.eax);  // 002BD701 push eax
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002BD702 movss [esp+0x14], xmm0
    CallAt(c, 0x000C4690, 0x002BD70D);  // 002BD708 call 0x000C4690
    c.eax = R32(c.esi);  // 002BD70D mov eax, [esi]
    c.esp = c.esp + 0x8u;  // 002BD70F add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_002BD749;  // 002BD715 jz 0x002BD749
    c.ecx = R32(c.esp + 0x28u);  // 002BD717 mov ecx, [esp+0x28]
    LoadSS(c, 0, R32(c.ecx));  // 002BD71B movss xmm0, dword ptr [ecx]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002BD71F movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 002BD725 movss xmm0, dword ptr [ecx+0x04]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002BD72A movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 002BD730 movss xmm0, dword ptr [ecx+0x08]
    c.ecx = c.esp + 0x4u;  // 002BD735 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 002BD739 push ecx
    Push(c, c.eax);  // 002BD73A push eax
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002BD73B movss [esp+0x14], xmm0
    CallAt(c, 0x000C47D0, 0x002BD746);  // 002BD741 call 0x000C47D0
    c.esp = c.esp + 0x8u;  // 002BD746 add esp, 0x08
loc_002BD749:
    c.edx = R32(c.esi);  // 002BD749 mov edx, [esi]
    Push(c, c.edx);  // 002BD74B push edx
    CallAt(c, 0x000C5400, 0x002BD751);  // 002BD74C call 0x000C5400
    c.eax = R32(c.esi);  // 002BD751 mov eax, [esi]
    Push(c, c.eax);  // 002BD753 push eax
    CallAt(c, 0x000C3FF0, 0x002BD759);  // 002BD754 call 0x000C3FF0
    c.ecx = R32(c.esp + 0x34u);  // 002BD759 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 002BD75D add esp, 0x08
    W32(c.esi + 0x20u, c.ecx);  // 002BD760 mov [esi+0x20], ecx
loc_002BD763:
    c.ebp = Pop(c);  // 002BD763 pop ebp
    c.esp = c.esp + 0xCu;  // 002BD764 add esp, 0x0C
    return Ret(c, 0x20);  // 002BD767 ret 0x20
}
}  // namespace decomp

DECOMP_FUNC(002BD520) { decomp::S_StartAliasVoice(ctx); }
