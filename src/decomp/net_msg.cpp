// The common engine's messages and addresses (Q3's msg.c and net_chan.c): a string written into a message, a user
// command written and read against the one before it, a reliable command put into a client's command buffer, and an
// address turned into text, and an out of band text packet sent over the loopback.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kMsgReadLong = 0x002AA5B0;   // MSG_ReadLong(eax msg)
constexpr uint32_t kMsgReadFloat = 0x002AA560;  // MSG_ReadFloat(eax msg): the value in xmm0, eax kept
constexpr uint32_t kComSprintf = 0x002A9460;    // Com_sprintf(edi buffer, esi size; format, ...)
constexpr uint32_t kNtohs = 0x0092F138;         // the address of the network library's ntohs
constexpr uint32_t kAdrString = 0x0098B388;     // NET_AdrToString's static buffer (0x40 bytes)

// a call into recompiled code with registers set for it, leaving eax, ecx and edx as the callee leaves them (the
// caller's ebx, esi, edi, ebp and esp kept)
uint32_t CallScratch(uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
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
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}

// the game's esp for calls made below the registers it saved
struct GameEsp {
    uint32_t saved;
    explicit GameEsp(uint32_t esp) : saved(t_ctx->esp) { t_ctx->esp = esp; }
    ~GameEsp() { t_ctx->esp = saved; }
    GameEsp(const GameEsp&) = delete;
    GameEsp& operator=(const GameEsp&) = delete;
};

}  // namespace

// MSG_WriteString: a string written into a message (data +4, its size so far +0xc) with its terminating 0, as the
// game does it: no string writes only the 0, and one of 0x100 characters or more writes only the 0 too; no check of
// the message's room. eax, ecx and edx as the game leaves them (edx past the copy in the game's own frame, from
// the entry esp)
void MSG_WriteString(uint32_t msg, uint32_t s, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t data = at<uint32_t>(msg, 4);
    if (!s) {
        const uint32_t size = at<uint32_t>(msg, 0xC);
        at<uint8_t>(data + size, 0) = 0;
        at<uint32_t>(msg, 0xC) = size + 1;
        ctx.eax = data, ctx.ecx = size;
        return;
    }
    uint32_t len = 0;
    while (at<uint8_t>(s + len, 0)) len++;
    ctx.ecx &= ~0xFFu;
    if (int32_t(len) >= 0x100) {
        const uint32_t size = at<uint32_t>(msg, 0xC);
        at<uint8_t>(data + size, 0) = 0;
        at<uint32_t>(msg, 0xC) = size + 1;
        ctx.eax = size, ctx.edx = data;
        return;
    }
    // the game copies the string into its frame first; its copy's end is left in edx
    const uint32_t buf = ((entry - 4) & ~7u) - 0x100;
    const uint32_t size = at<uint32_t>(msg, 0xC);
    for (uint32_t i = 0; i < len; i++) at<uint8_t>(buf + i, 0) = at<uint8_t>(s + i, 0);
    at<uint8_t>(buf + len, 0) = 0;
    for (uint32_t i = 0; i <= len; i++) at<uint8_t>(data + size + i, 0) = at<uint8_t>(buf + i, 0);
    at<uint32_t>(msg, 0xC) = size + len + 1;
    ctx.eax = len + 1, ctx.ecx = size + len + 1, ctx.edx = buf + len + 1;
}

// MSG_ReadDeltaUsercmd: a user command read from a message (data +4, size +0xc, read count +0x10) against the one
// before it: the server time (+0) as a byte's delta when a flag byte is set, else a long; then a flag byte: without
// it everything else is the old command's; with it the three angles (+8, +0xc, +0x10) as shorts (-1 when the read
// runs past the end), the moves +0x14, +0x15, +0x16 and the buttons +4, +5, +6 as bytes (0xff past the end) and five
// floats from +0x18. The game reads each angle's two bytes into the slot it saved ecx in, so ecx comes back as the
// last angle's bytes over the caller's ecx; eax and edx as the last read leaves them
void MSG_ReadDeltaUsercmd(uint32_t from, uint32_t msg, uint32_t to) {
    X86Context& ctx = *t_ctx;
    uint32_t slot = ctx.ecx;  // the word the game pushed ecx into
    const uint32_t data = at<uint32_t>(msg, 4);
    auto next = [&]() {
        const uint32_t rc = at<uint32_t>(msg, 0x10);
        at<uint32_t>(msg, 0x10) = rc + 1;
        return at<uint8_t>(data + rc, 0);
    };
    auto past_end = [&]() { return int32_t(at<uint32_t>(msg, 0x10)) > int32_t(at<uint32_t>(msg, 0xC)); };
    if (next()) {
        uint8_t b = next();
        if (past_end()) b = 0xFF;
        at<uint32_t>(to, 0) = uint32_t(b) + at<uint32_t>(from, 0);
    } else {
        at<uint32_t>(to, 0) = CallScratch(kMsgReadLong, {{&X86Context::eax, msg}}, {});
    }
    if (!next()) {
        at<uint32_t>(to, 8) = at<uint32_t>(from, 8);
        at<uint32_t>(to, 0xC) = at<uint32_t>(from, 0xC);
        at<uint32_t>(to, 0x10) = at<uint32_t>(from, 0x10);
        for (uint32_t i = 0x14; i <= 0x16; i++) at<uint8_t>(to, i) = at<uint8_t>(from, i);
        for (uint32_t i = 4; i <= 6; i++) at<uint8_t>(to, i) = at<uint8_t>(from, i);
        for (uint32_t i = 0x18; i <= 0x28; i += 4) at<uint32_t>(to, i) = at<uint32_t>(from, i);
        ctx.eax = at<uint32_t>(from, 0x24), ctx.edx = at<uint32_t>(from, 0x20);
        ctx.ecx = slot;
        return;
    }
    for (uint32_t i = 0; i < 3; i++) {
        const uint8_t lo = next();
        const uint8_t hi = next();
        slot = (slot & 0xFFFF0000u) | (uint32_t(hi) << 8) | lo;
        if (past_end()) slot = 0xFFFFFFFFu;
        at<int32_t>(to, 8 + i * 4) = int16_t(uint16_t(slot));
    }
    for (uint32_t i = 0x14; i <= 0x16; i++) {
        uint8_t b = next();
        if (past_end()) b = 0xFF;
        at<uint8_t>(to, i) = b;
    }
    for (uint32_t i = 4; i <= 6; i++) {
        uint8_t b = next();
        if (past_end()) b = 0xFF;
        at<uint8_t>(to, i) = b;
    }
    ctx.eax = msg, ctx.edx = at<uint32_t>(msg, 0xC);
    for (uint32_t i = 0x18; i <= 0x28; i += 4) {
        CallScratch(kMsgReadFloat, {}, {});
        at<float>(to, i) = ctx.xmm[0].f[0];
    }
    ctx.ecx = slot;
}

// MSG_WriteDeltaUsercmd: a user command written into a message (data +4, size +0xc) against the one before it, a
// byte at a time with no check of the message's room: the server time (+0) as a flag byte 1 and its low byte's delta
// when the new one is less than 0x100 past the old (signed), else a flag byte 0 and the whole long; then a flag byte:
// 0 when nothing else changed (the angles +8, +0xc, +0x10, the moves +0x14..+0x16, the buttons +4..+6 and five floats
// from +0x18, compared as floats: a NaN always counts as changed), else 1 and the angles as shorts, the moves and the
// buttons as bytes and the floats' four bytes each. eax comes back as the message's size, ecx the message; edx its
// data when nothing changed, else the last float's high half; xmm0 the last float the comparison or the write loaded
// (the game's own frame, below the entry esp, keeps ebx, esi and edi and the last long written through it)
void MSG_WriteDeltaUsercmd(uint32_t from, uint32_t to, uint32_t msg, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t slot = entry - 8;
    at<uint32_t>(entry - 0xC, 0) = ctx.ebx;  // the registers the game saves in its frame
    at<uint32_t>(entry - 0x10, 0) = ctx.esi;
    at<uint32_t>(entry - 0x14, 0) = ctx.edi;
    auto put = [&](uint8_t b) {
        const uint32_t size = at<uint32_t>(msg, 0xC);
        at<uint8_t>(at<uint32_t>(msg, 4) + size, 0) = b;
        at<uint32_t>(msg, 0xC) = size + 1;
    };
    auto put_bytes = [&](uint32_t v, int n) {
        for (int i = 0; i < n; i++) put(uint8_t(v >> (i * 8)));
    };
    auto load_xmm0 = [&](uint32_t bits) {
        ctx.xmm[0].u[0] = bits, ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    };
    if (int32_t(at<uint32_t>(to, 0) - at<uint32_t>(from, 0)) < 0x100) {
        put(1);
        put(uint8_t(at<uint8_t>(to, 0) - at<uint8_t>(from, 0)));
    } else {
        put(0);
        const uint32_t to_time = at<uint32_t>(to, 0);
        at<uint32_t>(slot, 0) = to_time;
        put_bytes(to_time, 4);
    }
    bool same = at<uint32_t>(from, 8) == at<uint32_t>(to, 8) && at<uint32_t>(from, 0xC) == at<uint32_t>(to, 0xC) &&
                at<uint32_t>(from, 0x10) == at<uint32_t>(to, 0x10);
    for (uint32_t i : {0x14u, 0x15u, 0x16u, 4u, 5u, 6u}) same = same && at<uint8_t>(from, i) == at<uint8_t>(to, i);
    for (uint32_t i = 0x18; same && i <= 0x28; i += 4) {
        load_xmm0(at<uint32_t>(from, i));
        same = at<float>(from, i) == at<float>(to, i);
    }
    if (same) {
        ctx.edx = at<uint32_t>(msg, 4);
        put(0);
        ctx.eax = at<uint32_t>(msg, 0xC), ctx.ecx = msg;
        return;
    }
    put(1);
    for (uint32_t i = 8; i <= 0x10; i += 4) put_bytes(at<uint32_t>(to, i), 2);
    for (uint32_t i : {0x14u, 0x15u, 0x16u, 4u, 5u, 6u}) put(at<uint8_t>(to, i));
    uint32_t bits = 0;
    for (uint32_t i = 0x18; i <= 0x28; i += 4) {
        bits = at<uint32_t>(to, i);
        load_xmm0(bits);
        at<uint32_t>(slot, 0) = bits;
        put_bytes(bits, 4);
    }
    ctx.eax = at<uint32_t>(msg, 0xC), ctx.ecx = msg, ctx.edx = bits >> 16;
}

// SV_AddServerCommand: a reliable command's text put into a client's command buffer (buffer: its size +4, base +8,
// the slots' text pointers +0xc and lengths +0x10, the write cursor +0x14) for slot: the cursor goes back to the
// base when the text would run past the end; when the bytes there are not all free (0), the first run of len + 1
// free bytes (at the base or after a 0) is searched from the base, an overflow error (Com_Error 1, 0x00832d10) when
// none is found (and for a buffer of size 0); the text is copied with each '%' made '.', then a 0, and the cursor
// moved past it. ecx comes back as the length (the game keeps it in the slot it saved ecx in), edx the text pointers
void SV_AddServerCommand(uint32_t buffer, uint32_t slot, uint32_t text) {
    X86Context& ctx = *t_ctx;
    if (!at<uint32_t>(buffer, 4)) CallScratch(0x002938F0, {}, {1, 0x00832D10});
    uint32_t len = 0;
    while (at<uint8_t>(text + len, 0)) len++;
    const uint32_t base = at<uint32_t>(buffer, 8);
    if (int32_t(len - base + at<uint32_t>(buffer, 0x14) + 1) >= int32_t(at<uint32_t>(buffer, 4)))
        at<uint32_t>(buffer, 0x14) = base;
    if (len) {
        uint32_t p = at<uint32_t>(buffer, 0x14), left = len;
        while (left && !at<uint8_t>(p, 0)) left--, p++;
        if (left && int32_t(at<uint32_t>(buffer, 4)) > 0) {
            int32_t i = 0;
            uint32_t q = base;
            do {
                if (!at<uint8_t>(q, 0) && (i == 0 || !at<uint8_t>(q - 1, 0))) {
                    const int32_t last = int32_t(at<uint32_t>(buffer, 4)) - 1;
                    uint32_t run = 0;
                    while (i < last && int32_t(run) < int32_t(len + 1) && !at<uint8_t>(q + run, 0)) {
                        i++, run++;
                        if (!(i < int32_t(at<uint32_t>(buffer, 4)) - 1)) break;
                    }
                    if (run == len + 1) {
                        at<uint32_t>(buffer, 0x14) = q;
                        break;
                    }
                    if (i == last) CallScratch(0x002938F0, {}, {1, 0x00832D10});
                    q = at<uint32_t>(buffer, 8) + uint32_t(i);
                }
                i++, q++;
            } while (i < int32_t(at<uint32_t>(buffer, 4)));
        }
    }
    at<uint32_t>(at<uint32_t>(buffer, 0xC) + slot * 4, 0) = at<uint32_t>(buffer, 0x14);
    at<uint32_t>(at<uint32_t>(buffer, 0x10) + slot * 4, 0) = len;
    for (uint32_t i = 0; i < len; i++) {
        const uint32_t dst = at<uint32_t>(at<uint32_t>(buffer, 0xC) + slot * 4, 0) + i;
        const uint8_t c = at<uint8_t>(text + i, 0);
        at<uint8_t>(dst, 0) = c;
        if (c == '%') at<uint8_t>(dst, 0) = '.';
    }
    at<uint8_t>(at<uint32_t>(at<uint32_t>(buffer, 0xC) + slot * 4, 0) + len, 0) = 0;
    at<uint32_t>(buffer, 0x14) = at<uint32_t>(buffer, 0x14) + len + 1;
    ctx.eax = buffer, ctx.ecx = len, ctx.edx = at<uint32_t>(buffer, 0xC);
}

// NET_AdrToString: an address (passed by value: its type +0, IP +4, IPX network +8 and node +0xc, port +0x12) as text
// in the static buffer 0x0098b388 through Com_sprintf: "loopback" (0x00833c00) for type 2; the IP and port
// (0x00833bf0) for type 4; else the IPX address (0x00833bc0). The port through the network library's ntohs, taken
// as a signed short. The buffer is returned; the calls go at the game's esp (below its two saved registers, and the
// argument it gave ntohs, which stays pushed), from the entry esp
uint32_t NET_AdrToString(uint32_t adr, uint32_t entry) {
    GameEsp esp(entry - 8);
    const uint32_t type = at<uint32_t>(adr, 0);
    auto sprintf = [&](std::initializer_list<uint32_t> args) {
        CallScratch(kComSprintf, {{&X86Context::esi, 0x40}, {&X86Context::edi, kAdrString}}, args);
    };
    if (type == 2) {
        sprintf({0x00833C00});
        return kAdrString;
    }
    const uint32_t port_raw = Call(title_global<uint32_t>(kNtohs), {at<uint32_t>(adr, 0x12)});
    at<uint32_t>(entry - 0xC, 0) = at<uint32_t>(adr, 0x12);
    GameEsp below(entry - 0xC);
    const uint32_t port = uint32_t(int32_t(int16_t(uint16_t(port_raw))));
    auto b = [&](uint32_t off) { return uint32_t(at<uint8_t>(adr, off)); };
    if (type == 4) {
        sprintf({0x00833BF0, b(4), b(5), b(6), b(7), port});
    } else {
        sprintf({0x00833BC0, b(8), b(9), b(0xA), b(0xB), b(0xC), b(0xD), b(0xE), b(0xF), b(0x10), b(0x11), port});
    }
    return kAdrString;
}


// NET_OutOfBandPrint: an out of band text packet sent over the loopback: 0xffffffff then the text printed from the
// format and its arguments (the C library's vsprintf 0x1eea95) in a 0x800-byte buffer on the frame, copied whole
// into the other side's loopback message (0x928590 + (sock ^ 1) * 0x93c: its send count +0x938 stepped, the data at
// +0, its length +0x930). The address is not read. eax the length, ecx 0, edx the message
void NET_OutOfBandPrint(uint32_t sock, uint32_t format, uint32_t args, uint32_t entry) {
    X86Context& c = *t_ctx;
    const uint32_t buf = entry - 0x800;
    for (uint32_t i = 0; i < 4; i++) at<uint8_t>(buf, i) = 0xFF;
    {
        GameEsp game(entry - 0x80C);
        CallScratch(0x001EEA95, {}, {buf + 4, format, args});
    }
    uint32_t len = 0;
    while (at<uint8_t>(buf, len)) len++;
    const uint32_t msg = (sock ^ 1) * 0x93C + 0x00928590;
    at<uint32_t>(msg, 0x938) += 1;
    for (uint32_t i = 0; i < len; i++) at<uint8_t>(msg, i) = at<uint8_t>(buf, i);
    at<uint32_t>(msg, 0x930) = len;
    c.eax = len, c.ecx = 0, c.edx = msg;
}

}  // namespace decomp

// the message in ebx, the string in eax
DECOMP_FUNC(002B1B60) {
    decomp::MSG_WriteString(ctx.ebx, ctx.eax, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the old command in eax, the message in esi, the new command in edi
DECOMP_FUNC(002B1570) {
    decomp::MSG_ReadDeltaUsercmd(ctx.eax, ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the old command in eax, the message in ecx, the new command in edx
DECOMP_FUNC(002B1780) {
    decomp::MSG_WriteDeltaUsercmd(ctx.eax, ctx.edx, ctx.ecx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the buffer in eax; the slot and the text on the stack
DECOMP_FUNC(002AF3D0) {
    decomp::SV_AddServerCommand(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the address by value on the stack; the text in eax
DECOMP_FUNC(002AA2F0) {
    ctx.eax = decomp::NET_AdrToString(ctx.esp + 4, ctx.esp);
    decomp::ReturnCdecl(ctx);
}


// the socket in eax; the address (five words), the format and its arguments on the stack
DECOMP_FUNC(002BA530) {
    decomp::NET_OutOfBandPrint(ctx.eax, decomp::Arg(ctx, 5), ctx.esp + 0x1C, ctx.esp);
    decomp::ReturnCdecl(ctx);
}
