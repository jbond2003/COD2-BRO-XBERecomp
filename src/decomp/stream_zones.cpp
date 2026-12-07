// The streaming system's zone lists: the zones a search starts from collected (each zone, the zones it reaches,
// cached as a bit set), every asset of those zones whose name starts with a prefix handed to a callback, the zones'
// distances worked out again from the view's volumes and flags.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// These functions are written register for register: their callers and callees see eax, ecx and edx (and the stack)
// exactly as the game leaves them, so each keeps the registers the game would and puts the ones it saves back.
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {
namespace {

constexpr uint32_t kPak = 0x0095F638;            // the stream system (its zone stack count +0x374, ids from +0x378)
constexpr uint32_t kListSearchZones = 0x0028FB10;      // Stream_ListSearchZones(edx zone, esi list)
constexpr uint32_t kStrncmp = 0x001EEAF0;              // strncmp(a, b, n)
constexpr uint32_t kGetZoneContext = 0x0028E550;       // the stream system's (ecx) context of a zone id
constexpr uint32_t kZoneAlloc16 = 0x0001B960;          // MemContext_AllocOrHeap16(eax zone, esi size)
constexpr uint32_t kResetZoneDistances = 0x0028CA90;   // Pak_ResetZoneDistances(esi system, flag)
constexpr uint32_t kSetDistancesFromMask = 0x0028FD00;  // Stream_SetZoneDistancesFromMask(ebx selector, 3 words)
constexpr uint32_t kZoneSetDistance = 0x0028CA10;      // Zone_SetDistance_r(ecx system, zone id, distance, force)
constexpr uint32_t kCvarGet = 0x0029C2D0;              // Cvar_Get(name, default, flags)

// a call into recompiled code from the game's esp, every register as the game has it and left as the callee leaves
// it; the arguments it pushes are taken off again (by the caller or by the callee's ret n alike)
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
void Wr(uint32_t a, uint32_t v) { kernel::W32(a, v); }

// the registers a function saves and puts back
struct Saved {
    X86Context& c;
    uint32_t ebx, esi, edi, ebp;
    explicit Saved(X86Context& c_) : c(c_), ebx(c_.ebx), esi(c_.esi), edi(c_.edi), ebp(c_.ebp) {}
    ~Saved() { c.ebx = ebx, c.esi = esi, c.edi = edi, c.ebp = ebp; }
};

// an id added to a list of zone ids (count +0, at most 32 from +4) when there is room; eax the count
void AppendId(X86Context& c, uint32_t list, uint32_t id) {
    c.eax = R(list);
    if (int32_t(c.eax) >= 0x20) return;
    Wr(list + 4 + c.eax * 4, id);
    Wr(list, R(list) + 1);
}

// an index into a vector (count, items) as the game guards it: past the end reads the first
uint32_t Guard(uint32_t i, uint32_t count) { return i < count ? i : 0; }

}  // namespace

// Stream_CollectSearchZones_r: a zone id (stack) added to a list and its bit to a seen set, then the zones its
// context reaches: from the context's cached bit set (+0x44) the 99 ids not yet seen; without one, every child
// zone's (+0x20, count +0x1c; its id +0x28) zones collected into a local list and set, the set kept in a 16-byte
// block from the context's zone (+0x28) as the cache, and the local ids not yet seen added. ecx the system.
void Stream_CollectSearchZones_r(X86Context& c) {
    Saved saved(c);
    const uint32_t esp0 = c.esp;
    const uint32_t id = R(esp0 + 4), out = R(esp0 + 8), seen = R(esp0 + 12);
    const uint32_t frame = esp0 - 0x9C;  // +0 context, +4 local seen set, +0x14 system, +0x18 local list
    c.edx = id;
    c.esi = c.ecx;
    Wr(frame + 0x14, c.esi);
    if (id == 0xFFFFFFFFu) {
        c.esp = esp0 + 0x10;
        return;
    }
    c.ebx = out;
    AppendId(c, out, id);
    c.ecx = id & 0x1F;
    c.ebp = 1u << c.ecx;
    c.eax = uint32_t(int32_t(id) >> 5);
    c.edi = seen;
    Wr(seen + c.eax * 4, R(seen + c.eax * 4) | c.ebp);
    c.eax = R(c.esi + 0x18);
    c.ebp = 0;
    c.esp = esp0 - 0xAC;
    if (c.eax != 0) {
        c.ecx = c.esi;
        c.esi = Raw(kGetZoneContext, {c.edx});
        const uint32_t context = c.esi;
        Wr(frame, context);
        if (context != 0) {
            if (R(context + 0x44) != 0) {
                // the cached set: each id of 0..98 in it and not yet seen, three at a time as the game unrolls it
                c.ebp = 2;
                do {
                    for (uint32_t k = 0; k < 3; k++) {
                        const uint32_t i = c.ebp - 2 + k;
                        if (k < 2) c.esi = i;
                        c.ecx = i & 0x1F;
                        c.edx = 1u << c.ecx;
                        c.ecx = R(context + 0x44);
                        c.eax = uint32_t(int32_t(i) >> 5);
                        if ((R(c.ecx + c.eax * 4) & c.edx) == 0) continue;
                        c.ecx = R(c.edi + c.eax * 4);
                        if ((c.edx & c.ecx) != 0) continue;
                        if (k < 2) {
                            c.ecx |= c.edx;
                            Wr(c.edi + c.eax * 4, c.ecx);
                        } else {
                            c.esi = c.ecx | c.edx;
                            Wr(c.edi + c.eax * 4, c.esi);
                        }
                        AppendId(c, c.ebx, i);
                    }
                    c.ebp += 3;
                    c.edx = c.ebp - 2;
                } while (int32_t(c.edx) < 0x63);
                c.esp = esp0 + 0x10;
                return;
            }
            // no cache: the children's zones collected into a local list and set
            const uint32_t local_seen = frame + 4, local = frame + 0x18;
            for (uint32_t i = 0; i < 16; i += 4) Wr(local_seen + i, c.ebp);
            Wr(local, c.ebp);
            for (c.eax = R(c.esi + 0x1C); c.eax != 0 && c.ebp < c.eax;) {
                c.eax = Guard(c.ebp, R(c.esi + 0x1C));
                c.ecx = R(c.esi + 0x20);
                c.edx = R(c.ecx + c.eax * 4);
                c.eax = R(c.edx + 0x28);
                c.ecx = c.eax & 0x1F;
                c.edx = 1u << c.ecx;
                c.ecx = uint32_t(int32_t(c.eax) >> 5);
                if ((R(local_seen + c.ecx * 4) & c.edx) == 0) {
                    c.edx = local_seen;
                    c.ecx = R(frame + 0x14);
                    Raw(0x0028F850, {c.eax, local, local_seen});
                }
                c.eax = R(c.esi + 0x1C);
                c.ebp++;
            }
            c.esi = R(c.esi + 0x28);
            if (c.esi != 0) {
                c.eax = c.esi;
                c.esi = 0x10;
                Raw(kZoneAlloc16, {});
                c.ecx = 0;
                if (c.eax != 0) {
                    Wr(c.eax + 0x0C, 0);
                    Wr(c.eax + 0x08, 0);
                    Wr(c.eax + 0x04, 0);
                    Wr(c.eax, 0);
                } else {
                    c.eax = 0;
                }
                // the local set kept as the context's cache (a failed allocation writes through null, as the game)
                c.ecx = R(local_seen);
                c.edx = R(frame);
                Wr(c.edx + 0x44, c.eax);
                Wr(c.eax, c.ecx);
                c.edx = R(local_seen + 4);
                Wr(c.eax + 4, c.edx);
                c.ecx = R(local_seen + 8);
                Wr(c.eax + 8, c.ecx);
                c.edx = R(local_seen + 12);
                Wr(c.eax + 12, c.edx);
            }
            // the local ids added where not yet seen
            c.eax = R(local);
            for (c.esi = 0; int32_t(c.esi) < int32_t(c.eax);) {
                c.edx = R(local + 4 + c.esi * 4);
                c.ecx = c.edx & 0x1F;
                c.eax = 1u << c.ecx;
                c.ecx = uint32_t(int32_t(c.edx) >> 5);
                if ((R(local_seen + c.ecx * 4) & c.eax) != 0) {
                    c.ecx = c.edx & 0x1F;
                    c.eax = 1u << c.ecx;
                    c.ecx = uint32_t(int32_t(c.edx) >> 5);
                    if ((R(c.edi + c.ecx * 4) & c.eax) == 0) {
                        c.ecx = c.edx & 0x1F;
                        c.eax = uint32_t(int32_t(c.edx) >> 5);
                        c.ebp = R(c.edi + c.eax * 4);
                        c.edx = 1u << c.ecx;
                        c.ebp |= c.edx;
                        Wr(c.edi + c.eax * 4, c.ebp);
                        c.eax = R(c.ebx);
                        if (int32_t(c.eax) < 0x20) {
                            c.ecx = R(local + 4 + c.esi * 4);
                            Wr(c.ebx + 4 + c.eax * 4, c.ecx);
                            Wr(c.ebx, R(c.ebx) + 1);
                        }
                    }
                }
                c.eax = R(local);
                c.esi++;
            }
        }
    }
    c.esp = esp0 + 0x10;
}

// Stream_ForEachAssetWithPrefix: the zones to search from a zone (edx) listed, and for each asset of each listed zone
// (the zone table's entry +4 by id; assets +0x14, count +0x10) whose name starts with the prefix (its length on the
// stack), the callback called with the name past the prefix and its separator, and the asset. *out set to 0 and
// returned. The game pops its 6 arguments.
void Stream_ForEachAssetWithPrefix(X86Context& c) {
    Saved saved(c);
    const uint32_t esp0 = c.esp;
    const uint32_t zones = R(esp0 + 4), out = R(esp0 + 8), prefix = R(esp0 + 12), length = R(esp0 + 16),
                   callback = R(esp0 + 20);
    const uint32_t list = esp0 - 0x84;  // the game's local list (count, 32 ids), its loop index just below
    c.esp = esp0 - 0x8C;
    c.esi = list;
    Wr(list, 0);
    Raw(kListSearchZones, {});
    c.eax = R(list);
    c.ecx = 0;
    if (c.eax != 0) {
        c.ebp = length;
        c.esp = esp0 - 0x98;
        uint32_t i = 0;
        do {
            c.eax = R(list + 4 + c.ecx * 4);
            if (c.eax != 0xFFFFFFFFu) {
                c.edx = zones;
                c.edi = R(c.edx + c.eax * 4 + 4);
                if (c.edi != 0) {
                    c.eax = R(c.edi + 0x10);
                    c.ebx = 0;
                    if (c.eax != 0) {
                        do {
                            c.eax = Guard(c.ebx, R(c.edi + 0x10));
                            c.ecx = R(c.edi + 0x14);
                            c.esi = R(c.ecx + c.eax * 4);
                            c.edx = prefix;
                            c.eax = R(c.esi);
                            if (Raw(kStrncmp, {c.eax, c.edx, c.ebp}) == 0) {
                                c.eax = R(c.esi);
                                c.ecx = c.eax + c.ebp + 1;
                                Raw(callback, {c.ecx, c.esi});
                            }
                            c.eax = R(c.edi + 0x10);
                            c.ebx++;
                        } while (c.ebx < c.eax);
                        c.ecx = i;
                    }
                }
            }
            c.eax = R(list);
            i = ++c.ecx;
        } while (c.ecx < c.eax);
    }
    c.eax = out;
    Wr(out, 0);
    c.esp = esp0 + 0x1C;
}

// Stream_UpdateZoneDistances: the stream system's zone distances reset, then for each of the manager's selectors
// (first +0x1cc, each next +0x3c, by index into the manager's table +4): the distances of its picked volume point
// (+0x44), and for each of its flags (+0x38, count +0x34) that is set, the flag's distances, then each of its links
// (+0x20, count +0x1c, 12 bytes: zone +4, distance +8; a distance of 1 with a nonzero cvar at 0x833a4c) lowering its
// zone's distance (+0x30) and the zone's own ids (+0x20, count +0x1c) set to it (0 meaning FLT_MAX). Pops its argument.
void Stream_UpdateZoneDistances(X86Context& c) {
    Saved saved(c);
    const uint32_t esp0 = c.esp;
    const uint32_t manager = R(esp0 + 4);
    c.esp = esp0 - 0x24;
    c.esi = title_global<uint32_t>(kPak);
    Raw(kResetZoneDistances, {0});
    c.eax = manager;
    c.ebp = R(c.eax + 0x1CC);
    uint32_t index = c.ebp;
    if (c.ebp != 0xFFFFFFFFu) {
        c.esp = esp0 - 0x2C;
        for (;;) {
            c.ecx = manager;
            c.edi = R(c.ecx + c.ebp * 4 + 4);
            const uint32_t selector = c.edi;
            c.eax = R(c.edi + 0x44);
            if (c.eax != 0) {
                c.ecx = R(c.eax + 0x1C);
                c.edx = c.eax + 0x20;
                const uint32_t a2 = c.edx;
                c.edx = R(c.eax + 0x18);
                c.ebx = c.edi;
                Raw(kSetDistancesFromMask, {c.edx, c.ecx, a2});
            }
            c.eax = R(c.edi + 0x34);
            c.esi = 0;
            if (c.eax != 0) {
                uint32_t j = 0;
                do {
                    c.eax = Guard(c.esi, R(c.edi + 0x34));
                    c.ecx = R(c.edi + 0x38);
                    c.ebp = R(c.ecx + c.eax * 4);
                    const uint32_t flag = c.ebp;
                    if (R(c.ebp) != 0) {
                        c.eax = R(c.ebp + 0x10);
                        c.ecx = R(c.ebp + 0x0C);
                        c.edx = c.ebp + 0x14;
                        c.ebx = c.edi;
                        Raw(kSetDistancesFromMask, {c.ecx, c.eax, c.edx});
                        c.ecx = R(c.ebp + 0x1C);
                        c.ebx = 0;
                        if (c.ecx != 0) {
                            uint32_t m = 0;
                            do {
                                c.eax = Guard(c.ebx, c.ecx);
                                c.edx = c.eax * 3;
                                c.eax = R(c.ebp + 0x20);
                                const float listed = at<float>(c.eax + c.edx * 4, 8);
                                c.esi = R(c.eax + c.edx * 4 + 4);
                                c.eax = c.eax + c.edx * 4;
                                c.xmm[0].f[0] = listed;
                                Raw(kCvarGet, {0x00833A4C, 0x0082E098, 0});
                                c.ecx = R(c.eax + 0x20);
                                float value = g(0x0083EB20);
                                if (c.ecx == 0) value = listed;
                                c.xmm[0].f[0] = value;
                                const float current = at<float>(c.esi, 0x30);
                                if (!(value > current)) {
                                    if (value > current) value = current;  // the game's second COMISS
                                    // ucomiss/lahf: equal to the constant at 0x83eb34 (not unordered) means FLT_MAX
                                    const float zero = g(0x0083EB34);
                                    const bool unordered = std::isnan(value) || std::isnan(zero);
                                    const bool equal = !unordered && value == zero;
                                    c.eax = (c.eax & 0xFFFF00FFu) |
                                            ((uint32_t(unordered || equal) << 6 | uint32_t(unordered) << 2 | 2u |
                                              uint32_t(unordered || value < zero))
                                             << 8);
                                    at<float>(c.esi, 0x30) = value;
                                    if (equal) c.xmm[0].f[0] = g(0x0082EED0);
                                    else c.xmm[0].f[0] = value;
                                    const uint32_t distance = c.xmm[0].u[0];
                                    c.eax = R(c.esi + 0x1C);
                                    c.edi = 0;
                                    if (c.eax != 0) {
                                        c.ebx = distance;
                                        c.ebp = title_global<uint32_t>(kPak);
                                        do {
                                            c.eax = Guard(c.edi, R(c.esi + 0x1C));
                                            c.ecx = R(c.esi + 0x20);
                                            c.edx = R(c.ecx + c.eax * 4);
                                            c.ecx = c.ebp;
                                            Raw(kZoneSetDistance, {c.edx, c.ebx, 0});
                                            c.eax = R(c.esi + 0x1C);
                                            c.edi++;
                                        } while (c.edi < c.eax);
                                        c.ebx = m;
                                        c.ebp = flag;
                                    }
                                    c.edi = selector;
                                }
                                c.ecx = R(c.ebp + 0x1C);
                                m = ++c.ebx;
                            } while (c.ebx < c.ecx);
                            c.esi = j;
                        }
                    }
                    c.eax = R(c.edi + 0x34);
                    j = ++c.esi;
                } while (c.esi < c.eax);
                c.ebp = index;
            }
            c.eax = manager;
            c.ecx = R(c.eax + c.ebp * 4 + 4);
            c.eax = R(c.ecx + 0x3C);
            index = c.eax;
            if (c.eax == 0xFFFFFFFFu) break;
            c.ebp = index;
        }
    }
    c.esp = esp0 + 8;
}

}  // namespace decomp

// the zone id, the list and the seen set on the stack, the system in ecx (the function pops its arguments)
DECOMP_FUNC(0028F850) { decomp::Stream_CollectSearchZones_r(ctx); }

// the zone in edx, six arguments on the stack (the function pops them)
DECOMP_FUNC(00024820) { decomp::Stream_ForEachAssetWithPrefix(ctx); }

// the manager on the stack (the function pops it)
DECOMP_FUNC(0028FDB0) { decomp::Stream_UpdateZoneDistances(ctx); }

