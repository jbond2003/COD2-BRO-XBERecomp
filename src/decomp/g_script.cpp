// The server game's script entity helpers: an entity's script object, the spawn functions that only free the entity,
// an entity's think and outright kill, the trigger pairs of a frame, the script-string fields' hashes, clearing an
// entity's references, the level script modules, the move direction of angles and an entity's matrix.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

// an xmm register as a movss or movaps leaves it
void SetXmm(uint32_t i, uint32_t a, uint32_t b = 0, uint32_t c = 0, uint32_t d = 0) {
    X86Xmm& x = t_ctx->xmm[i];
    x.u[0] = a, x.u[1] = b, x.u[2] = c, x.u[3] = d;
}

constexpr uint32_t kSinCos = 0x000110F0;      // SinCos(eax sin, ecx cos, radians)
constexpr uint32_t kHashName = 0x00292FE0;    // the game's lower-case name hash (edx name)
constexpr uint32_t kStricmp = 0x001F1443;     // _stricmp
constexpr uint32_t kLevelTime = 0x0098540C;   // level.time
constexpr uint32_t kTriggerCount = 0x0098706C;  // this frame's trigger pairs (256 at most), 16 bytes each
constexpr uint32_t kTriggers = 0x0098606C;

// a word pushed on the guest stack (the game's push), kept until the scope ends
class Pushed {
public:
    explicit Pushed(uint32_t value) {
        t_ctx->esp -= 4;
        title_global<uint32_t>(t_ctx->esp) = value;
    }
    ~Pushed() { t_ctx->esp += 4; }
    Pushed(const Pushed&) = delete;
    Pushed& operator=(const Pushed&) = delete;
};

// the guest stack lowered by size for the life of the scope (the game's sub esp); base() is its lowest word
class Frame {
public:
    explicit Frame(uint32_t size) : entry_(t_ctx->esp) { t_ctx->esp -= size; base_ = t_ctx->esp; }
    ~Frame() { t_ctx->esp = entry_; }
    Frame(const Frame&) = delete;
    Frame& operator=(const Frame&) = delete;
    uint32_t base() const { return base_; }

private:
    uint32_t entry_, base_;
};

}  // namespace

// the entity's script object (0x0011db20 of its first word), or the empty key table 0x00922e94 when it has none
uint32_t Scr_GetEntObjectOrEmpty(uint32_t entity) {
    const uint32_t object = Call(0x0011DB20, {at<uint32_t>(entity, 0)});
    return object != 0 ? object : 0x00922E94;
}

// a spawn function that frees the entity (G_FreeEntity, 0x002be420)
uint32_t SP_FreeEntity(uint32_t ent) { return Call(0x002BE420, {ent, 0}); }

// Q3's G_RunThink: unless +0x2a4 has 0x4000000, a think time (+0x328) that is due (above 0, not past level.time) is
// cleared and the think (+0x32c, table 0x008da788; G_Error when there is none) runs with the entity and word
void G_RunThink(uint32_t ent, uint32_t word) {
    if (at<uint32_t>(ent, 0x2A4) & 0x4000000) return;
    const int32_t time = at<int32_t>(ent, 0x328);
    if (time <= 0) return;
    if (time > title_global<int32_t>(kLevelTime)) return;
    const uint32_t think = at<uint32_t>(ent, 0x32C);
    at<uint32_t>(ent, 0x328) = 0;
    if (think == 0) Call(0x00248AF0, {0x0083B31C});
    const uint32_t index = at<uint32_t>(ent, 0x32C);
    CallRegs(title_global<uint32_t>(0x008DA788 + index * 4), {{&X86Context::eax, index}, {&X86Context::ecx, word}}, {ent, word});
}

// kills the entity through its die callback (+0x344, table 0x008da88c): health + 1 damage from the world entity, at
// its origin (+0x140), direction {0, 0, 1}, its health then -1; the direction in the game's frame
void G_KillEntityOutright(uint32_t ent) {
    X86Context& ctx = *t_ctx;
    const uint32_t die = at<uint32_t>(ent, 0x344);
    if (die == 0) return;
    Frame frame(0x0C);
    const uint32_t dir = frame.base();
    Pushed esi(ctx.esi);
    Pushed edi(ctx.edi);
    const uint32_t health = at<uint32_t>(ent, 0x350);
    const uint32_t damage = health + 1;
    at<uint32_t>(ent, 0x350) = health - damage;
    const uint32_t world = at<uint32_t>(title_global<uint32_t>(0x0095F534), 4);
    title_global<float>(dir) = 0.0f;
    title_global<float>(dir + 4) = 0.0f;
    title_global<float>(dir + 8) = g(0x0083EB20);
    SetXmm(0, title_global<uint32_t>(0x0083EB20));
    CallRegs(title_global<uint32_t>(0x008DA88C + die * 4),
             {{&X86Context::eax, world}, {&X86Context::ecx, ent}, {&X86Context::edx, damage}, {&X86Context::esi, die},
              {&X86Context::edi, ent + 0x140}},
             {ent, world, world, damage, 0, 0, ent + 0x140, dir, 0});
}

// records the trigger pair (self, other: their numbers +0x224 and +0xc4 words) for this frame, once; with 256 pairs
// already, notifies the self entity "trigger" (0x0097a818) with other at once (G_NotifyWithEntity, edi self)
void G_Trigger(uint32_t self, uint32_t other) {
    X86Context& ctx = *t_ctx;
    const int32_t count = title_global<int32_t>(kTriggerCount);
    for (int32_t i = 0; i < count; i++) {
        const uint32_t pair = kTriggers + uint32_t(i) * 16;
        if (title_global<uint32_t>(pair) == at<uint32_t>(self, 0x224) && title_global<uint32_t>(pair + 4) == at<uint32_t>(other, 0x224))
            return;
    }
    if (count == 0x100) {
        Frame local(4);
        Pushed ebx(ctx.ebx);
        Pushed ebp(ctx.ebp);
        Pushed esi(ctx.esi);
        Pushed edi(ctx.edi);
        title_global<uint32_t>(local.base()) = at<uint32_t>(other, 0x224);
        CallReg(&X86Context::edi, self, 0x000265A0, {title_global<uint32_t>(0x0097A818), local.base()});
        return;
    }
    const uint32_t pair = kTriggers + uint32_t(count) * 16;
    title_global<int32_t>(kTriggerCount) = count + 1;
    title_global<uint32_t>(pair) = at<uint32_t>(self, 0x224);
    title_global<uint32_t>(pair + 4) = at<uint32_t>(other, 0x224);
    title_global<uint32_t>(pair + 8) = at<uint32_t>(self, 0xC4);
    title_global<uint32_t>(pair + 0x0C) = at<uint32_t>(other, 0xC4);
}

// the six script-string fields' name hashes (each hash in the word after it, its text at the string + 6); the last
// in eax
uint32_t G_UpdateEntityStringHashes(uint32_t ent) {
    static constexpr uint32_t kFields[6] = {0x25C, 0x274, 0x264, 0x26C, 0x27C, 0x284};
    uint32_t hash = 0;
    for (uint32_t field : kFields) {
        const uint32_t string = at<uint32_t>(ent, field);
        hash = CallReg(&X86Context::edx, string != 0 ? string + 6 : 0, kHashName, {});
        at<uint32_t>(ent, field + 4) = hash;
    }
    return hash;
}

// clears references to the entity: the actors' (0x00985380, 0x84 bytes each up to 0x2940: +8 and +0xc, and +0x4c
// against its +0x244), the 32 clients' of 0x00985384 (+0x7c8 / +0x7cc while +0x1360 is not negative), 0x00985370's
// +0x5f4, the vehicles' (Vehicle_ClearEntityRefs) and the 32 entity numbers at 0x00985e30
void G_ClearEntityReferences(uint32_t ent) {
    if (title_global<uint32_t>(0x00985380) != 0) {
        for (uint32_t off = 0; off < 0x2940; off += 0x84) {
            if (at<uint32_t>(title_global<uint32_t>(0x00985380), off + 8) == ent)
                at<uint32_t>(title_global<uint32_t>(0x00985380), off + 8) = 0;
            if (at<uint32_t>(title_global<uint32_t>(0x00985380), off + 0x0C) == ent)
                at<uint32_t>(title_global<uint32_t>(0x00985380), off + 0x0C) = 0;
            if (at<uint32_t>(title_global<uint32_t>(0x00985380), off + 0x4C) == at<uint32_t>(ent, 0x244))
                at<uint32_t>(title_global<uint32_t>(0x00985380), off + 0x4C) = 0;
        }
    }
    for (uint32_t slot = 0x00985384; slot < 0x00985404; slot += 4) {
        const uint32_t client = title_global<uint32_t>(slot);
        if (client == 0 || at<int32_t>(client, 0x1360) < 0 || at<uint32_t>(client, 0x7CC) != ent) continue;
        at<uint32_t>(client, 0x7C8) = 0;
        at<uint32_t>(client, 0x7CC) = 0;
    }
    const uint32_t p = title_global<uint32_t>(0x00985370);
    if (p != 0 && at<uint32_t>(p, 0x5F4) == ent) at<uint32_t>(p, 0x5F4) = 0;
    CallReg(&X86Context::edx, ent, 0x0024BC00, {});
    for (uint32_t i = 0; i < 0x20; i++) {
        if (title_global<uint32_t>(0x00985E30 + i * 4) == at<uint32_t>(ent, 0x224)) title_global<uint32_t>(0x00985E30 + i * 4) = 0;
    }
}

// the level script module entry for a level name (_stricmp against each level's name), 0 when none
uint32_t G_FindLevelScriptModule(uint32_t name) {
    static constexpr uint32_t kModules[15][2] = {
        {0x008325D0, 0x004588D0}, {0x0082BC60, 0x004AF780}, {0x0082BC58, 0x004E8F30}, {0x0082BC48, 0x0052B580},
        {0x0082BC3C, 0x00564950}, {0x0082CC0C, 0x005B3DC0}, {0x0082BC34, 0x00601E40}, {0x0082BC28, 0x0065F680},
        {0x0082BC20, 0x00690340}, {0x0082BCC0, 0x006D04E0}, {0x0082BCB8, 0x00739560}, {0x0082BCAC, 0x0075E7C0},
        {0x0082BCA0, 0x0078A010}, {0x0082BC90, 0x007A8AE0}, {0, 0}};
    for (uint32_t i = 0; kModules[i][0] != 0; i++) {
        if (Call(kStricmp, {name, kModules[i][0]}) == 0) return kModules[i][1];
    }
    return 0;
}

// the move direction of the angles: straight up (0x008feefc) and down (0x008feee4) angles give their fixed
// directions, others the forward vector of pitch and yaw (cos p cos y, cos p sin y, -sin p); the angles then cleared.
// The sines and cosines land in the game's own stack places.
void G_SetMovedir(uint32_t angles, uint32_t movedir) {
    X86Context& ctx = *t_ctx;
    const auto equals = [&](uint32_t v) {
        return at<float>(angles, 0) == g(v) && at<float>(angles, 4) == g(v + 4) && at<float>(angles, 8) == g(v + 8);
    };
    const auto fixed = [&](uint32_t v) {
        for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(movedir, i) = title_global<uint32_t>(v + i);
        at<float>(angles, 8) = 0.0f;
        at<float>(angles, 4) = 0.0f;
        at<float>(angles, 0) = 0.0f;
        SetXmm(0, title_global<uint32_t>(v + 8));
        SetXmm(3, 0);
    };
    if (equals(0x008FEEFC)) return fixed(0x008FEEF0);
    if (equals(0x008FEEE4)) return fixed(0x008FEED8);
    Frame locals(0x10);
    const uint32_t l = locals.base();
    Pushed radians(ctx.ecx);
    title_global<float>(ctx.esp) = at<float>(angles, 4) * g(0x0083EDD8);
    CallRegs(kSinCos, {{&X86Context::eax, l + 8}, {&X86Context::ecx, l + 4}}, {});
    title_global<float>(ctx.esp) = at<float>(angles, 0) * g(0x0083EDD8);
    CallRegs(kSinCos, {{&X86Context::eax, l + 0x0C}, {&X86Context::ecx, l}}, {});
    const float cp = g(l);
    at<float>(movedir, 0) = cp * g(l + 4);
    at<float>(movedir, 4) = cp * g(l + 8);
    at<float>(movedir, 8) = 0.0f - g(l + 0x0C);
    SetXmm(0, at<uint32_t>(movedir, 4));
    SetXmm(1, at<uint32_t>(movedir, 0));
    SetXmm(2, at<uint32_t>(movedir, 8));
    SetXmm(3, 0);
    at<float>(angles, 8) = 0.0f;
    at<float>(angles, 4) = 0.0f;
    at<float>(angles, 0) = 0.0f;
}

// the entity's 4x4 matrix (+0x160: forward, -right, up, origin, each row's fourth word its first) from its angles
// (+0x150, AngleVectors in the game's aligned frame), copied to out; out in eax
uint32_t G_GetEntityMatrix(uint32_t ent, uint32_t out) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, entry_ebp = ctx.ebp;
    ctx.esp -= 4;
    title_global<uint32_t>(ctx.esp) = ctx.ebp;
    ctx.ebp = ctx.esp;
    ctx.esp = (ctx.esp & ~15u) - 0x44;
    ctx.esp -= 4;
    title_global<uint32_t>(ctx.esp) = ctx.ebx;
    ctx.esp -= 4;
    title_global<uint32_t>(ctx.esp) = ctx.esi;
    ctx.esp -= 4;
    title_global<uint32_t>(ctx.esp) = ctx.edi;
    const uint32_t s = ctx.esp;
    const uint32_t forward = s + 0x2C, right = s + 0x10, up = s + 0x44;
    CallRegs(0x002A2AF0, {{&X86Context::esi, up}, {&X86Context::edi, right}, {&X86Context::eax, forward},
                          {&X86Context::ecx, ent + 0x150}},
             {ent + 0x150, forward});
    const float r0 = 0.0f - g(right), r2 = 0.0f - g(right + 8), r1 = 0.0f - g(right + 4);
    const uint32_t rows[4][4] = {
        {title_global<uint32_t>(forward), title_global<uint32_t>(forward + 4), title_global<uint32_t>(forward + 8), title_global<uint32_t>(forward)},
        {Bits(r0), Bits(r1), Bits(r2), Bits(r0)},
        {title_global<uint32_t>(up), title_global<uint32_t>(up + 4), title_global<uint32_t>(up + 8), title_global<uint32_t>(up)},
        {at<uint32_t>(ent, 0x140), at<uint32_t>(ent, 0x144), at<uint32_t>(ent, 0x148), at<uint32_t>(ent, 0x140)}};
    for (uint32_t r = 0; r < 4; r++)
        for (uint32_t c = 0; c < 4; c++) at<uint32_t>(ent, 0x160 + r * 16 + c * 4) = rows[r][c];
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(out, i) = at<uint32_t>(ent, 0x160 + i);
    SetXmm(0, rows[3][0], rows[3][1], rows[3][2], rows[3][3]);
    SetXmm(1, rows[3][2]);
    SetXmm(2, rows[3][1]);
    SetXmm(3, rows[0][0], rows[0][1], rows[0][2], rows[0][3]);
    SetXmm(4, rows[0][1]);
    ctx.esp = entry;
    ctx.ebp = entry_ebp;
    return out;
}

}  // namespace decomp

// the entity in ecx; the object in eax
DECOMP_FUNC(0011C170) {
    ctx.eax = decomp::Scr_GetEntObjectOrEmpty(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// SP_corona, SP_misc_model, SP_light and SP_info_null: the entity on the stack, freed
DECOMP_FUNC(0024FDD0) {
    ctx.eax = decomp::SP_FreeEntity(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0024FDE0) {
    ctx.eax = decomp::SP_FreeEntity(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0024FDF0) {
    ctx.eax = decomp::SP_FreeEntity(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0024FE00) {
    ctx.eax = decomp::SP_FreeEntity(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the entity in esi, the word it passes on on the stack
DECOMP_FUNC(0024AC50) {
    decomp::G_RunThink(ctx.esi, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the entity in ecx
DECOMP_FUNC(00225B30) {
    decomp::G_KillEntityOutright(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// self in eax, other on the stack
DECOMP_FUNC(00250CF0) {
    decomp::G_Trigger(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the entity in esi; the last hash in eax
DECOMP_FUNC(002FB310) {
    ctx.eax = decomp::G_UpdateEntityStringHashes(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the entity in edx
DECOMP_FUNC(002B7780) {
    decomp::G_ClearEntityReferences(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the name in esi; the module in eax
DECOMP_FUNC(002F54C0) {
    ctx.eax = decomp::G_FindLevelScriptModule(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the angles in esi, the move direction in edi
DECOMP_FUNC(002D70A0) {
    decomp::G_SetMovedir(ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the entity and out on the stack (the function pops them); out in eax
DECOMP_FUNC(002DE120) {
    ctx.eax = decomp::G_GetEntityMatrix(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}
