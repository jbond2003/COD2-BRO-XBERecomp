// Console variables: a string copied into the zone, a cvar got (made with its value and flags, or an existing one's
// flags and reset value updated), the cheat cvars put back to their reset values, and the "toggle" and "reset"
// commands.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx and edx (and the stack) as the game leaves them.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kCvarVars = 0x0093FCEC;       // the sorted cvar list (each next at +0x24)
constexpr uint32_t kCvarCount = 0x009476F8;      // cvars made so far (0x262 at most)
constexpr uint32_t kCvarIndexes = 0x00940A10;    // the cvar array, 0x2c bytes each
constexpr uint32_t kCvarHashTable = 0x009472F8;  // the hash chains (each next at +0x28)
constexpr uint32_t kCvarModified = 0x009403EC;   // cvar_modifiedFlags
constexpr uint32_t kCheatsCvar = 0x00940358;     // sv_cheats (its integer +0x20)
constexpr uint32_t kArgc = 0x00934248;           // cmd_argc
constexpr uint32_t kArgv = 0x0092DF90;           // cmd_argv
constexpr uint32_t kEmpty = 0x0082DFEB;          // ""
constexpr uint32_t kZMalloc = 0x00042C10;
constexpr uint32_t kZFree = 0x000428D0;
constexpr uint32_t kMemset = 0x002971A0;
constexpr uint32_t kComError = 0x002938F0;  // Com_Error(code, text)
constexpr uint32_t kVa = 0x002A93D0;
constexpr uint32_t kStrchr = 0x001EF5E0;
constexpr uint32_t kAtof = 0x001EF056;
constexpr uint32_t kAtoi = 0x001EEB81;
constexpr uint32_t kStricmp = 0x001F1443;
constexpr uint32_t kHashName = 0x00296F60;    // the hash of a name (eax)
constexpr uint32_t kCvarFindVar = 0x00299710;
constexpr uint32_t kCvarSet2 = 0x0029C030;    // Cvar_Set2(name, value, force)
constexpr uint32_t kCopyString = 0x00299C80;  // CopyString(ebx text)

// a call into recompiled code from the game's esp, every register as the game has it and left as the callee leaves
// it; the arguments it pushes are taken off again
uint32_t Raw(uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);  // calls return through the host stack
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

uint32_t R(uint32_t a) { return kernel::R32(a); }
uint8_t R8(uint32_t a) { return kernel::G<uint8_t>(a); }
void Wr(uint32_t a, uint32_t v) { kernel::W32(a, v); }
void Low(uint32_t& r, uint8_t v) { r = (r & 0xFFFFFF00u) | v; }

struct Saved {
    X86Context& c;
    uint32_t ebx, esi, edi, ebp;
    explicit Saved(X86Context& c_) : c(c_), ebx(c_.ebx), esi(c_.esi), edi(c_.edi), ebp(c_.ebp) {}
    ~Saved() { c.ebx = ebx, c.esi = esi, c.edi = edi, c.ebp = ebp; }
};

// the compiler's inline strcmp of eax's text against q's, two bytes a loop, each byte through the low bytes of a and
// of ecx; eax the result (0, or -1 / 1 by the first differing byte)
void InlineStrcmp(X86Context& c, uint32_t X86Context::*q, uint32_t X86Context::*a) {
    for (;;) {
        uint8_t v = R8(c.eax);
        Low(c.*a, v);
        Low(c.ecx, v);
        if (v != R8(c.*q)) {
            c.eax = v < R8(c.*q) ? 0xFFFFFFFFu : 1u;
            return;
        }
        if (v == 0) break;
        v = R8(c.eax + 1);
        Low(c.*a, v);
        Low(c.ecx, v);
        if (v != R8(c.*q + 1)) {
            c.eax = v < R8(c.*q + 1) ? 0xFFFFFFFFu : 1u;
            return;
        }
        c.eax += 2;
        c.*q += 2;
        if (v == 0) break;
    }
    c.eax = 0;
}

// cmd_argv(i) as the game inlines it: "" past the arguments
uint32_t Argv(uint32_t i) { return i < R(kArgc) ? R(kArgv + i * 4) : kEmpty; }

}  // namespace

// CopyString: a text (ebx) copied into a zeroed zone block of its length; the copy in eax
void CopyString(X86Context& c) {
    const uint32_t esp0 = c.esp, esi = c.esi, edi = c.edi;
    c.eax = c.ebx;
    c.edx = c.eax + 1;
    uint8_t ch;
    do {
        ch = R8(c.eax);
        Low(c.ecx, ch);
        c.eax++;
    } while (ch != 0);
    c.eax -= c.edx;
    c.esi = c.eax + 1;
    c.esp = esp0 - 8;
    Raw(kZMalloc, {c.esi});
    c.edi = c.eax;
    c.esp = esp0 - 0xC;  // Z_Malloc's argument still on the stack
    Raw(kMemset, {c.edi, 0, c.esi});
    c.ecx = c.edi - c.ebx;
    c.eax = c.ebx;
    do {
        ch = R8(c.eax);
        Low(c.edx, ch);
        kernel::G<uint8_t>(c.ecx + c.eax) = ch;
        c.eax++;
    } while (ch != 0);
    c.eax = c.edi;
    c.esi = esi, c.edi = edi;
    c.esp = esp0 + 4;
}

// Cvar_Get: the cvar of a name, made when there is none (its name, value, reset value, float and integer, flags,
// put in the sorted list and its hash chain); for one there is: a user-made or unsafe one given these flags its value
// as reset value, the flags added, an empty reset value set, a latched value applied, and the value set when the
// flags ask (0x40, or a cheat cvar while cheats are off). A null or bad name is an error. Returns it in eax.
void Cvar_Get(X86Context& c) {
    Saved saved(c);
    const uint32_t esp0 = c.esp;
    const uint32_t name = R(esp0 + 4), value = R(esp0 + 8), flags = R(esp0 + 12);
    c.ebx = name;
    c.ebp = value;
    c.esp = esp0 - 0x10;
    if (c.ebx == 0 || c.ebp == 0) Raw(kComError, {0, 0x00837B40});  // "Cvar_Get: NULL parameter"
    if (c.ebx != 0 && (Raw(kStrchr, {c.ebx, 0x5C}) != 0 || Raw(kStrchr, {c.ebx, 0x22}) != 0 ||
                       Raw(kStrchr, {c.ebx, 0x3B}) != 0)) {
        // "invalid cvar name string: %s"
        const uint32_t text = Raw(kVa, {0x00837B20, c.ebx});
        c.esp -= 8;  // va's arguments stay on the stack
        Raw(kComError, {0, text});
        c.esp += 8;
    }
    c.esi = Raw(kCvarFindVar, {c.ebx});
    if (c.esi != 0) {
        const uint32_t var = c.esi;
        c.eax = R(var + 0x10);
        if ((c.eax & 0x1080) != 0) {
            c.ecx = flags;
            if ((c.ecx & 0x1080) == 0 && (R8(c.ebp) != 0 || (c.ecx & 0x200) != 0)) {
                // a user-made or unsafe cvar now made by the game: the value becomes its reset value
                c.eax &= 0xFFFFEF7Fu;
                Wr(var + 0x10, c.eax);
                c.eax = R(var + 8);
                Raw(kZFree, {c.eax});
                c.ebx = c.ebp;
                Raw(kCopyString, {});
                c.ecx = flags;
                Wr(var + 8, c.eax);
                Wr(kCvarModified, R(kCvarModified) | c.ecx);
            }
        }
        c.edi = R(var + 0x10);
        c.edx = flags;
        c.eax = R(var + 8);
        c.edi |= c.edx;
        Wr(var + 0x10, c.edi);
        if (R8(c.eax) == 0) {
            Raw(kZFree, {c.eax});
            c.ebx = c.ebp;
            Raw(kCopyString, {});
            Wr(var + 8, c.eax);
        }
        // a latched value applied
        c.edi = R(var + 0xC);
        c.ebx = name;
        if (c.edi != 0) {
            Wr(var + 0xC, 0);
            Raw(kCvarSet2, {c.ebx, c.edi, 1});
            c.esp -= 0xC;  // popped together with Z_Free's
            Raw(kZFree, {c.edi});
            c.esp += 0xC;
        }
        if ((flags & 0x40) != 0) Raw(kCvarSet2, {c.ebx, c.ebp, 1});
        c.eax = R(var + 0x10);
        if ((c.eax & 0x200) != 0) {
            c.eax = title_global<uint32_t>(kCheatsCvar);
            if (c.eax != 0) {
                c.ecx = R(c.eax + 0x20);
                if (c.ecx == 0) Raw(kCvarSet2, {c.ebx, c.ebp, 1});
            }
        }
        c.eax = var;
        c.esp = esp0 + 4;
        return;
    }
    // a new cvar
    c.eax = title_global<uint32_t>(kCvarCount);
    if (int32_t(c.eax) >= 0x262) Raw(kComError, {0, 0x00837B14});  // "MAX_CVARS"
    c.esi = c.eax * 0x2C + kCvarIndexes;
    const uint32_t var = c.esi;
    c.eax++;
    title_global<uint32_t>(kCvarCount) = c.eax;
    Raw(kCopyString, {});
    c.ebx = c.ebp;
    Wr(var, c.eax);
    Raw(kCopyString, {});
    c.ecx = 1;
    Wr(var + 4, c.eax);
    Wr(var + 0x14, c.ecx);
    Wr(var + 0x18, c.ecx);
    Raw(kAtof, {c.eax});
    {
        X86Context& ctx = c;
        at<float>(var, 0x1C) = float(X87_ST(0));
        x87_pop(ctx);
    }
    c.eax = R(var + 4);
    c.esp -= 4;  // atof's argument stays until after atoi
    Raw(kAtoi, {c.eax});
    c.esp += 4;
    Wr(var + 0x20, c.eax);
    Raw(kCopyString, {});
    Wr(var + 8, c.eax);
    // put in the sorted list before the first name it sorts before
    c.eax = title_global<uint32_t>(kCvarVars);
    c.edi = kCvarVars;
    if (c.eax != 0) {
        do {
            c.ecx = R(c.edi);
            c.edx = R(c.ecx);
            c.eax = R(var);
            if (int32_t(Raw(kStricmp, {c.eax, c.edx})) < 0) break;
            c.edi = R(c.edi);
            c.eax = R(c.edi + 0x24);
            c.edi += 0x24;
        } while (c.eax != 0);
    }
    c.ecx = R(c.edi);
    c.edx = flags;
    c.eax = name;
    Wr(var + 0x24, c.ecx);
    Wr(c.edi, var);
    Wr(var + 0x10, c.edx);
    Raw(kHashName, {});
    c.ecx = R(c.eax * 4 + kCvarHashTable);
    Wr(var + 0x28, c.ecx);
    Wr(c.eax * 4 + kCvarHashTable, var);
    c.eax = var;
    c.esp = esp0 + 4;
}

// Cvar_SetCheatState: every cheat cvar (flag 0x200) whose value is not its reset value set back to it
void Cvar_SetCheatState(X86Context& c) {
    Saved saved(c);
    const uint32_t esp0 = c.esp;
    c.edi = title_global<uint32_t>(kCvarVars);
    c.esp = esp0 - 0xC;
    for (; c.edi != 0; c.edi = R(c.edi + 0x24)) {
        c.eax = R(c.edi + 0x10);
        if ((c.eax & 0x200) == 0) continue;
        c.ebp = R(c.edi + 8);
        c.esi = R(c.edi + 4);
        c.eax = c.ebp;
        InlineStrcmp(c, &X86Context::esi, &X86Context::edx);
        if (c.eax == 0) continue;
        c.eax = R(c.edi);
        Raw(kCvarSet2, {c.eax, c.ebp, 1});
    }
    c.esp = esp0 + 4;
}

// Cvar_Toggle_f: "toggle <cvar>" sets it to 1 when its integer is 0, else 0 ("%i"); "toggle <cvar> <a> <b> ..." sets
// it to the value after the one it has, or to the first listed when it has none of them (the last listed has none
// after it: "", as the game reads past the arguments). Nothing with no cvar named. The game keeps the cvar's text in
// ecx's pushed slot, so ecx comes back as that text (or as it came in, with one or no arguments).
void Cvar_Toggle_f(X86Context& c) {
    Saved saved(c);
    const uint32_t esp0 = c.esp;
    const uint32_t slot = esp0 - 4;
    Wr(slot, c.ecx);
    c.eax = R(kArgc);
    if (int32_t(c.eax) < 2) {
        c.ecx = R(slot);
        c.esp = esp0 + 4;
        return;
    }
    c.esp = esp0 - 8;
    if (c.eax == 2) {
        c.eax = R(kArgv + 4);
        const uint32_t var = Raw(kCvarFindVar, {c.eax});
        c.xmm[0].u[0] = c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
        if (var != 0) c.xmm[0].f[0] = at<float>(var, 0x1C);
        c.ecx = R(kArgc);
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
        c.eax = c.eax == 0 ? 1 : 0;
        c.esi = c.ecx > 1 ? R(kArgv + 4) : kEmpty;
        c.esp -= 4;
        Wr(c.esp, 0);  // va's last argument, left as Cvar_Set2's force
        const uint32_t text = Raw(kVa, {0x0082DED4, c.eax});  // "%i"
        Raw(kCvarSet2, {c.esi, text});
        c.esp += 4;
        c.ecx = R(slot);
        c.esp = esp0 + 4;
        return;
    }
    c.eax = c.eax > 1 ? R(kArgv + 4) : kEmpty;
    Raw(kCvarFindVar, {c.eax});
    Wr(slot, c.eax == 0 ? kEmpty : (c.ecx = R(c.eax + 4)));
    c.ebp = R(kArgc);
    c.edi = 2;
    c.edx = c.ebp - 1;
    c.esp = esp0 - 0x14;
    if (int32_t(c.edx) > int32_t(c.edi)) {
        do {
            c.esi = c.edi < c.ebp ? R(c.edi * 4 + kArgv) : kEmpty;
            c.eax = R(slot);
            InlineStrcmp(c, &X86Context::esi, &X86Context::ebx);
            if (c.eax == 0) {
                // the value after the one it has
                c.eax = c.edi + 1;
                c.eax = c.eax < c.ebp ? R(c.eax * 4 + kArgv) : kEmpty;
                c.ecx = c.ebp > 1 ? R(kArgv + 4) : kEmpty;
                Raw(kCvarSet2, {c.ecx, c.eax, 0});
                c.ecx = R(slot);
                c.esp = esp0 + 4;
                return;
            }
            c.edi++;
        } while (int32_t(c.edi) < int32_t(c.edx));
    }
    c.ecx = c.ebp > 2 ? R(kArgv + 8) : kEmpty;
    c.eax = c.ebp > 1 ? R(kArgv + 4) : kEmpty;
    Raw(kCvarSet2, {c.eax, c.ecx, 0});
    c.ecx = R(slot);
    c.esp = esp0 + 4;
}

}  // namespace decomp

// the text in ebx
DECOMP_FUNC(00299C80) { decomp::CopyString(ctx); }

// name, value, flags on the stack
DECOMP_FUNC(0029C2D0) { decomp::Cvar_Get(ctx); }

DECOMP_FUNC(0029FD60) { decomp::Cvar_SetCheatState(ctx); }

DECOMP_FUNC(0029E4D0) { decomp::Cvar_Toggle_f(ctx); }

// Cvar_Reset_f: "reset <cvar>" (exactly one argument) sets it back to its reset value (Cvar_Set2 with no value)
DECOMP_FUNC(0029FCC0) {
    if (kernel::R32(0x00934248) == 2) {
        ctx.eax = kernel::R32(0x0092DF94);
        decomp::Raw(0x0029C030, {ctx.eax, 0, 0});
    }
    decomp::ReturnCdecl(ctx);
}
