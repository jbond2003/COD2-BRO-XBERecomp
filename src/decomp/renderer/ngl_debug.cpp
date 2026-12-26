// renderer / ngl_debug: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include "decomp/regs.h"

// ---- from ngl_debug.cpp ----
// The renderer's debug drawing: a debug triangle's corners filled in, the debug line and triangle queues (growing
// arrays of 0x30-byte records: +0 the records, +4 the room, +8 the count) and their adds when debug drawing is on,
// decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

// a debug triangle (three corners of four words) from its corners: a at +0, b at +0x10, c at +0x20, copied word by
// word in that order
void DebugDraw_MakeTriangle(uint32_t out, uint32_t a, uint32_t b, uint32_t c) {
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, i) = at<uint32_t>(a, i);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, 0x10 + i) = at<uint32_t>(b, i);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, 0x20 + i) = at<uint32_t>(c, i);
}
namespace {
constexpr uint32_t kAlloc = 0x00093950;  // the ngl heap's allocation (size, align, flags)
constexpr uint32_t kFree = 0x000939B0;   // and its free

// a full queue given room for more records (count + 4 past three, else count + 1): the first `words` words of each
// record copied over, the old records freed. Lines also clear +0x10 of the first count + 1 new records
void DebugQueue_Grow(uint32_t queue, uint32_t words, bool clear) {
    const uint32_t count = at<uint32_t>(queue, 8);
    const uint32_t room = Wrap(count) > 3 ? count + 4 : count + 1;
    const uint32_t records = Call(kAlloc, {room * 0x30, 4, 0});
    if (clear) {
        const uint32_t end = records + (count * 3 + 3) * 0x10;
        for (uint32_t p = records; p != end; p += 0x30)
            if (p) at<float>(p, 0x10) = 0.0f;
    }
    for (int32_t i = 0; i < Wrap(at<uint32_t>(queue, 8)); i++) {
        const uint32_t src = at<uint32_t>(queue, 0) + uint32_t(i) * 0x30, dst = records + uint32_t(i) * 0x30;
        for (uint32_t w = 0; w < words; w++) at<uint32_t>(dst, w * 4) = at<uint32_t>(src, w * 4);
    }
    const uint32_t old = at<uint32_t>(queue, 0);
    if (old) {
        Call(kFree, {old});
        at<uint32_t>(queue, 0) = 0;
    }
    at<uint32_t>(queue, 4) = room;
    at<uint32_t>(queue, 0) = records;
}

// a record put last on a queue (grown when full), its first `words` words copied; the record's address
uint32_t DebugQueue_Add(uint32_t queue, uint32_t record, uint32_t words, bool clear) {
    if (Wrap(at<uint32_t>(queue, 8)) >= Wrap(at<uint32_t>(queue, 4))) DebugQueue_Grow(queue, words, clear);
    const uint32_t count = at<uint32_t>(queue, 8);
    const uint32_t dst = at<uint32_t>(queue, 0) + count * 0x30;
    at<uint32_t>(queue, 8) = count + 1;
    for (uint32_t w = 0; w < words; w++) at<uint32_t>(dst, w * 4) = at<uint32_t>(record, w * 4);
    return dst;
}
}  // namespace

// DebugDraw_QueueLine: a debug line (two points of four words and a float between: 9 words) put on the queue
uint32_t DebugDraw_QueueLine(uint32_t queue, uint32_t line) { return DebugQueue_Add(queue, line, 9, true); }

// DebugDraw_QueueTriangle: a debug triangle (three corners of four words) put on the queue
uint32_t DebugDraw_QueueTriangle(uint32_t queue, uint32_t tri) { return DebugQueue_Add(queue, tri, 12, false); }
namespace {
constexpr uint32_t kZAlloc = 0x00042C10;  // the zone's allocation
constexpr uint32_t kMemset = 0x002971A0;  // Com_Memset
uint32_t ZeroAlloc(uint32_t size) {
    const uint32_t p = Call(kZAlloc, {size});
    Call(kMemset, {p, 0, size});
    return p;
}
}  // namespace

// DebugDraw_AddLine: a line from a to b (ebx) in a colour with a width, living `life` frames (fading over them when
// fade is set and life is not 0), up to 0x400 lines, the arrays made on first use. eax the life (or the count/0 when
// not added)
uint32_t DebugDraw_AddLine(uint32_t b, uint32_t a, uint32_t color, uint32_t width, uint32_t life, uint32_t keep,
                           uint32_t fade) {
    if (!title_global<uint32_t>(0x0092BE80)) return 0;
    uint32_t n = title_global<uint32_t>(0x0092BF74);
    title_global<uint32_t>(0x0092BF70) = 0x400;
    if (Wrap(n + 1) > 0x400) return n;
    const uint8_t tag = keep ? title_global<uint8_t>(0x0092BF88) : 2;
    if (!title_global<uint32_t>(0x0092BF78)) {
        title_global<uint32_t>(0x0092BF78) = ZeroAlloc(0xB000);
        title_global<uint32_t>(0x0092BF7C) = ZeroAlloc(title_global<uint32_t>(0x0092BF70));
        title_global<uint32_t>(0x0092BF80) = ZeroAlloc(title_global<uint32_t>(0x0092BF70) << 2);
        title_global<uint32_t>(0x0092BF84) = ZeroAlloc(title_global<uint32_t>(0x0092BF70) << 2);
        n = 0;
        title_global<uint32_t>(0x0092BF74) = 0;
    }
    const uint32_t rec = n * 0x2C + title_global<uint32_t>(0x0092BF78);
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(rec, i * 4) = at<uint32_t>(a, i * 4);
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(rec, 0xC + i * 4) = at<uint32_t>(b, i * 4);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(rec, 0x18 + i * 4) = at<uint32_t>(color, i * 4);
    at<uint32_t>(rec, 0x28) = width;
    const uint32_t k = title_global<uint32_t>(0x0092BF74);
    t_ctx->xmm[0] = X86Xmm{};
    if (fade && life) {
        const float f = float(int32_t(life));
        t_ctx->xmm[0].f[0] = f;
        at<float>(title_global<uint32_t>(0x0092BF84), k * 4) = g(0x0083EB20) / f;
    } else {
        at<float>(title_global<uint32_t>(0x0092BF84), k * 4) = 0.0f;
    }
    at<uint8_t>(title_global<uint32_t>(0x0092BF7C), title_global<uint32_t>(0x0092BF74)) = tag;
    at<uint32_t>(title_global<uint32_t>(0x0092BF80), title_global<uint32_t>(0x0092BF74) * 4) = life;
    title_global<uint32_t>(0x0092BF74) += 1;
    return life;
}

// DebugDraw_AddString: a string at a position in a colour (edi) and scale, up to 0x100 strings, the arrays made on
// first use. eax the new count (the count + 1 when full, 0 when off)
uint32_t DebugDraw_AddString(uint32_t color, uint32_t pos, uint32_t scale, uint32_t text, uint32_t keep) {
    if (!title_global<uint32_t>(0x0092BE80)) return 0;
    uint32_t n = title_global<uint32_t>(0x0092BF64);
    title_global<uint32_t>(0x0092BF60) = 0x100;
    if (Wrap(n + 1) > 0x100) return n + 1;
    const uint8_t tag = keep ? title_global<uint8_t>(0x0092BF88) : 2;
    if (!title_global<uint32_t>(0x0092BF68)) {
        title_global<uint32_t>(0x0092BF68) = ZeroAlloc(0x8400);
        title_global<uint32_t>(0x0092BF6C) = ZeroAlloc(title_global<uint32_t>(0x0092BF60));
        n = 0;
        title_global<uint32_t>(0x0092BF64) = 0;
    }
    const uint32_t rec = n * 0x84 + title_global<uint32_t>(0x0092BF68);
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(rec, i * 4) = at<uint32_t>(pos, i * 4);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(rec, 0xC + i * 4) = at<uint32_t>(color, i * 4);
    at<uint32_t>(rec, 0x1C) = scale;
    Call(0x001EED80, {rec + 0x20, text, 0x5F});  // strncpy
    at<uint8_t>(rec, 0x7F) = 0;
    at<uint32_t>(rec, 0x80) = 0;
    at<uint8_t>(title_global<uint32_t>(0x0092BF6C), title_global<uint32_t>(0x0092BF64)) = tag;
    const uint32_t count = title_global<uint32_t>(0x0092BF64) + 1;
    title_global<uint32_t>(0x0092BF64) = count;
    return count;
}

// DebugDraw_Flush: with flip set the frame parity flipped and this frame's tag the new parity, else the one-frame
// tag 2. Strings with the tag removed (the last moved into the gap) and the rest handed to the renderer
// (0x928568); lines with the tag lose a frame of life and fade their alpha (+0x24), those dead removed the same way,
// and the rest handed to the renderer (0x92856c). eax the line call's result, else 0
uint32_t DebugDraw_Flush(uint32_t flip) {
    if (!title_global<uint32_t>(0x0092BE80)) return 0;
    uint8_t tag = 2;
    if (flip) {
        tag = title_global<uint8_t>(0x0092BF88) == 0;
        title_global<uint8_t>(0x0092BF88) = tag;
    }
    if (title_global<uint32_t>(0x0092BF68)) {
        int32_t n = Wrap(title_global<uint32_t>(0x0092BF64));
        for (int32_t i = 0; i < n;) {
            const uint32_t tags = title_global<uint32_t>(0x0092BF6C);
            if (at<uint8_t>(tags, uint32_t(i)) != tag) {
                i++;
                continue;
            }
            n--;
            title_global<uint32_t>(0x0092BF64) = uint32_t(n);
            at<uint8_t>(tags, uint32_t(i)) = at<uint8_t>(tags, uint32_t(n));
            const uint32_t recs = title_global<uint32_t>(0x0092BF68);
            const uint32_t last = uint32_t(title_global<int32_t>(0x0092BF64)) * 0x84 + recs;
            for (uint32_t w = 0; w < 0x84; w += 4) at<uint32_t>(recs + uint32_t(i) * 0x84, w) = at<uint32_t>(last, w);
            n = Wrap(title_global<uint32_t>(0x0092BF64));
        }
        Call(title_global<uint32_t>(0x00928568), {title_global<uint32_t>(0x0092BF68), uint32_t(n)});
    }
    if (!title_global<uint32_t>(0x0092BF78)) return 0;
    for (int32_t i = 0; i < Wrap(title_global<uint32_t>(0x0092BF74));) {
        if (at<uint8_t>(title_global<uint32_t>(0x0092BF7C), uint32_t(i)) != tag) {
            i++;
            continue;
        }
        at<uint32_t>(title_global<uint32_t>(0x0092BF80), uint32_t(i) * 4) -= 1;
        const uint32_t recs = title_global<uint32_t>(0x0092BF78);
        const float alpha = at<float>(recs + uint32_t(i) * 0x2C, 0x24) - at<float>(title_global<uint32_t>(0x0092BF84), uint32_t(i) * 4);
        at<float>(recs + uint32_t(i) * 0x2C, 0x24) = alpha;
        if (Wrap(at<uint32_t>(title_global<uint32_t>(0x0092BF80), uint32_t(i) * 4)) > 0) {
            i++;
            continue;
        }
        const uint32_t n = title_global<uint32_t>(0x0092BF74) - 1;
        title_global<uint32_t>(0x0092BF74) = n;
        const uint32_t tags = title_global<uint32_t>(0x0092BF7C);
        at<uint8_t>(tags, uint32_t(i)) = at<uint8_t>(tags, n);
        const uint32_t lives = title_global<uint32_t>(0x0092BF80);
        at<uint32_t>(lives, uint32_t(i) * 4) = at<uint32_t>(lives, title_global<uint32_t>(0x0092BF74) * 4);
        const uint32_t fades = title_global<uint32_t>(0x0092BF84);
        at<uint32_t>(fades, uint32_t(i) * 4) = at<uint32_t>(fades, title_global<uint32_t>(0x0092BF74) * 4);
        const uint32_t lines = title_global<uint32_t>(0x0092BF78);
        const uint32_t last = title_global<uint32_t>(0x0092BF74) * 0x2C + lines;
        for (uint32_t w = 0; w < 0x2C; w += 4) at<uint32_t>(lines + uint32_t(i) * 0x2C, w) = at<uint32_t>(last, w);
    }
    return Call(title_global<uint32_t>(0x0092856C), {title_global<uint32_t>(0x0092BF78), title_global<uint32_t>(0x0092BF74)});
}
}  // namespace

// DebugDraw_MakeTriangle (out, a; edx b, ecx c; ret 8): eax out, ecx c's last word, edx its third
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void DebugDraw_MakeTriangle(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00027D60 mov eax, [esp+0x04]
    Push(c, c.ebx);  // 00027D64 push ebx
    Push(c, c.esi);  // 00027D65 push esi
    c.esi = R32(c.esp + 0x10u);  // 00027D66 mov esi, [esp+0x10]
    c.ebx = R32(c.esi);  // 00027D6A mov ebx, [esi]
    Push(c, c.edi);  // 00027D6C push edi
    c.edi = c.eax;  // 00027D6D mov edi, eax
    W32(c.edi, c.ebx);  // 00027D6F mov [edi], ebx
    c.ebx = R32(c.esi + 0x4u);  // 00027D71 mov ebx, [esi+0x04]
    W32(c.edi + 0x4u, c.ebx);  // 00027D74 mov [edi+0x04], ebx
    c.ebx = R32(c.esi + 0x8u);  // 00027D77 mov ebx, [esi+0x08]
    W32(c.edi + 0x8u, c.ebx);  // 00027D7A mov [edi+0x08], ebx
    c.esi = R32(c.esi + 0xCu);  // 00027D7D mov esi, [esi+0x0C]
    W32(c.edi + 0xCu, c.esi);  // 00027D80 mov [edi+0x0C], esi
    c.edi = R32(c.edx);  // 00027D83 mov edi, [edx]
    c.esi = c.eax + 0x10u;  // 00027D85 lea esi, [eax+0x10]
    W32(c.esi, c.edi);  // 00027D88 mov [esi], edi
    c.edi = R32(c.edx + 0x4u);  // 00027D8A mov edi, [edx+0x04]
    W32(c.esi + 0x4u, c.edi);  // 00027D8D mov [esi+0x04], edi
    c.edi = R32(c.edx + 0x8u);  // 00027D90 mov edi, [edx+0x08]
    W32(c.esi + 0x8u, c.edi);  // 00027D93 mov [esi+0x08], edi
    c.edx = R32(c.edx + 0xCu);  // 00027D96 mov edx, [edx+0x0C]
    W32(c.esi + 0xCu, c.edx);  // 00027D99 mov [esi+0x0C], edx
    c.edx = R32(c.ecx);  // 00027D9C mov edx, [ecx]
    W32(c.eax + 0x20u, c.edx);  // 00027D9E mov [eax+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 00027DA1 mov edx, [ecx+0x04]
    W32(c.eax + 0x24u, c.edx);  // 00027DA4 mov [eax+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 00027DA7 mov edx, [ecx+0x08]
    c.edi = Pop(c);  // 00027DAA pop edi
    W32(c.eax + 0x28u, c.edx);  // 00027DAB mov [eax+0x28], edx
    c.ecx = R32(c.ecx + 0xCu);  // 00027DAE mov ecx, [ecx+0x0C]
    c.esi = Pop(c);  // 00027DB1 pop esi
    W32(c.eax + 0x2Cu, c.ecx);  // 00027DB2 mov [eax+0x2C], ecx
    c.ebx = Pop(c);  // 00027DB5 pop ebx
    return Ret(c, 0x8);  // 00027DB6 ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(00027D60) { decomp::exact::DebugDraw_MakeTriangle(ctx); }

// DebugDraw_QueueLine (eax the queue; the line; ret 4): eax the record
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void DebugDraw_QueueLine(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 00028160 sub esp, 0x0C
    Push(c, c.ebx);  // 00028163 push ebx
    Push(c, c.esi);  // 00028164 push esi
    c.esi = c.eax;  // 00028165 mov esi, eax
    c.ebx = R32(c.esi + 0x8u);  // 00028167 mov ebx, [esi+0x08]
    ua = c.ebx; ub = R32(c.esi + 0x4u);
    Push(c, c.edi);  // 0002816D push edi
    if (int32_t(ua) < int32_t(ub)) goto loc_0002824C;  // 0002816E jl 0x0002824C
    ua = c.ebx; ub = 0x3u;
    Push(c, c.ebp);  // 00028177 push ebp
    c.ebp = c.ebx + 0x4u;  // 00028178 lea ebp, [ebx+0x04]
    if (int32_t(ua) <= int32_t(ub)) {  // 0002817B jnle 0x00028180
        c.ebp = c.ebx + 0x1u;  // 0002817D lea ebp, [ebx+0x01]
    }
    Push(c, 0x0u);  // 00028180 push 0x00
    c.eax = c.ebp + c.ebp * 2;  // 00028182 lea eax, [ebp+ebp*2]
    c.eax = c.eax << 4u;  // 00028186 shl eax, 0x04
    Push(c, 0x4u);  // 00028189 push 0x04
    Push(c, c.eax);  // 0002818B push eax
    W32(c.esp + 0x1Cu, c.ebp);  // 0002818C mov [esp+0x1C], ebp
    CallAt(c, 0x00093950, 0x00028195);  // 00028190 call 0x00093950
    c.edi = c.eax;  // 00028195 mov edi, eax
    c.eax = c.ebx + c.ebx * 2 + 0x3u;  // 00028197 lea eax, [ebx+ebx*2+0x03]
    c.eax = c.eax << 4u;  // 0002819B shl eax, 0x04
    c.eax = c.eax + c.edi;  // 0002819E add eax, edi
    c.esp = c.esp + 0xCu;  // 000281A0 add esp, 0x0C
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x18u, c.edi);  // 000281A5 mov [esp+0x18], edi
    c.ecx = c.edi;  // 000281A9 mov ecx, edi
    if (ua == ub) goto loc_000281C0;  // 000281AB jz 0x000281C0
    c.xmm[0] = X86Xmm{};  // 000281AD xorps xmm0, xmm0
loc_000281B0:
    if (c.ecx != 0) {  // 000281B2 jz 0x000281B9
        W32(c.ecx + 0x10u, c.xmm[0].u[0]);  // 000281B4 movss [ecx+0x10], xmm0
    }
    c.ecx = c.ecx + 0x30u;  // 000281B9 add ecx, 0x30
    if (c.ecx != c.eax) goto loc_000281B0;  // 000281BE jnz 0x000281B0
loc_000281C0:
    c.eax = R32(c.esi + 0x8u);  // 000281C0 mov eax, [esi+0x08]
    c.edx = 0u;  // 000281C3 xor edx, edx
    if (int32_t(c.eax) <= 0) goto loc_00028231;  // 000281C7 jle 0x00028231
    c.eax = 0xFFFFFFE4u;  // 000281C9 mov eax, 0xFFFFFFE4
    c.eax = c.eax - c.edi;  // 000281CE sub eax, edi
    c.ecx = c.edi + 0x1Cu;  // 000281D0 lea ecx, [edi+0x1C]
    W32(c.esp + 0x14u, c.eax);  // 000281D3 mov [esp+0x14], eax
    goto loc_000281E0;  // 000281D7 jmp 0x000281E0
loc_000281D9:
    c.eax = R32(c.esp + 0x14u);  // 000281D9 mov eax, [esp+0x14]
    c.ecx = c.ecx;  // 000281DD lea ecx, [ecx]
loc_000281E0:
    c.ebp = R32(c.esi);  // 000281E0 mov ebp, [esi]
    c.eax = c.eax + c.ecx;  // 000281E2 add eax, ecx
    c.eax = c.eax + c.ebp;  // 000281E4 add eax, ebp
    c.ebx = c.eax;  // 000281E6 mov ebx, eax
    c.ebp = R32(c.ebx);  // 000281E8 mov ebp, [ebx]
    c.edi = c.ecx - 0x1Cu;  // 000281EA lea edi, [ecx-0x1C]
    W32(c.edi, c.ebp);  // 000281ED mov [edi], ebp
    c.ebp = R32(c.ebx + 0x4u);  // 000281EF mov ebp, [ebx+0x04]
    W32(c.edi + 0x4u, c.ebp);  // 000281F2 mov [edi+0x04], ebp
    c.ebp = R32(c.ebx + 0x8u);  // 000281F5 mov ebp, [ebx+0x08]
    W32(c.edi + 0x8u, c.ebp);  // 000281F8 mov [edi+0x08], ebp
    c.ebx = R32(c.ebx + 0xCu);  // 000281FB mov ebx, [ebx+0x0C]
    W32(c.edi + 0xCu, c.ebx);  // 000281FE mov [edi+0x0C], ebx
    c.edi = R32(c.eax + 0x10u);  // 00028201 mov edi, [eax+0x10]
    W32(c.ecx - 0xCu, c.edi);  // 00028204 mov [ecx-0x0C], edi
    c.edi = R32(c.eax + 0x14u);  // 00028207 mov edi, [eax+0x14]
    W32(c.ecx - 0x8u, c.edi);  // 0002820A mov [ecx-0x08], edi
    c.edi = R32(c.eax + 0x18u);  // 0002820D mov edi, [eax+0x18]
    W32(c.ecx - 0x4u, c.edi);  // 00028210 mov [ecx-0x04], edi
    c.edi = R32(c.eax + 0x1Cu);  // 00028213 mov edi, [eax+0x1C]
    W32(c.ecx, c.edi);  // 00028216 mov [ecx], edi
    c.eax = R32(c.eax + 0x20u);  // 00028218 mov eax, [eax+0x20]
    W32(c.ecx + 0x4u, c.eax);  // 0002821B mov [ecx+0x04], eax
    c.eax = R32(c.esi + 0x8u);  // 0002821E mov eax, [esi+0x08]
    c.edx = c.edx + 1u;  // 00028221 inc edx
    c.ecx = c.ecx + 0x30u;  // 00028222 add ecx, 0x30
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_000281D9;  // 00028227 jl 0x000281D9
    c.edi = R32(c.esp + 0x18u);  // 00028229 mov edi, [esp+0x18]
    c.ebp = R32(c.esp + 0x10u);  // 0002822D mov ebp, [esp+0x10]
loc_00028231:
    c.eax = R32(c.esi);  // 00028231 mov eax, [esi]
    if (c.eax != 0) {  // 00028235 jz 0x00028246
        Push(c, c.eax);  // 00028237 push eax
        CallAt(c, 0x000939B0, 0x0002823D);  // 00028238 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0002823D add esp, 0x04
        W32(c.esi, 0x0u);  // 00028240 mov dword ptr [esi], 0x00
    }
    W32(c.esi + 0x4u, c.ebp);  // 00028246 mov [esi+0x04], ebp
    W32(c.esi, c.edi);  // 00028249 mov [esi], edi
    c.ebp = Pop(c);  // 0002824B pop ebp
loc_0002824C:
    c.ecx = R32(c.esi + 0x8u);  // 0002824C mov ecx, [esi+0x08]
    c.edx = R32(c.esi);  // 0002824F mov edx, [esi]
    c.eax = c.ecx + c.ecx * 2;  // 00028251 lea eax, [ecx+ecx*2]
    c.eax = c.eax << 4u;  // 00028254 shl eax, 0x04
    c.eax = c.eax + c.edx;  // 00028257 add eax, edx
    c.ecx = c.ecx + 1u;  // 00028259 inc ecx
    W32(c.esi + 0x8u, c.ecx);  // 0002825A mov [esi+0x08], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0002825D mov ecx, [esp+0x1C]
    c.edx = c.ecx;  // 00028261 mov edx, ecx
    c.edi = R32(c.edx);  // 00028263 mov edi, [edx]
    c.esi = c.eax;  // 00028265 mov esi, eax
    W32(c.esi, c.edi);  // 00028267 mov [esi], edi
    c.edi = R32(c.edx + 0x4u);  // 00028269 mov edi, [edx+0x04]
    W32(c.esi + 0x4u, c.edi);  // 0002826C mov [esi+0x04], edi
    c.edi = R32(c.edx + 0x8u);  // 0002826F mov edi, [edx+0x08]
    W32(c.esi + 0x8u, c.edi);  // 00028272 mov [esi+0x08], edi
    c.edx = R32(c.edx + 0xCu);  // 00028275 mov edx, [edx+0x0C]
    W32(c.esi + 0xCu, c.edx);  // 00028278 mov [esi+0x0C], edx
    c.edx = R32(c.ecx + 0x10u);  // 0002827B mov edx, [ecx+0x10]
    W32(c.eax + 0x10u, c.edx);  // 0002827E mov [eax+0x10], edx
    c.edx = R32(c.ecx + 0x14u);  // 00028281 mov edx, [ecx+0x14]
    W32(c.eax + 0x14u, c.edx);  // 00028284 mov [eax+0x14], edx
    c.edx = R32(c.ecx + 0x18u);  // 00028287 mov edx, [ecx+0x18]
    W32(c.eax + 0x18u, c.edx);  // 0002828A mov [eax+0x18], edx
    c.edx = R32(c.ecx + 0x1Cu);  // 0002828D mov edx, [ecx+0x1C]
    c.edi = Pop(c);  // 00028290 pop edi
    W32(c.eax + 0x1Cu, c.edx);  // 00028291 mov [eax+0x1C], edx
    c.ecx = R32(c.ecx + 0x20u);  // 00028294 mov ecx, [ecx+0x20]
    c.esi = Pop(c);  // 00028297 pop esi
    W32(c.eax + 0x20u, c.ecx);  // 00028298 mov [eax+0x20], ecx
    c.ebx = Pop(c);  // 0002829B pop ebx
    c.esp = c.esp + 0xCu;  // 0002829C add esp, 0x0C
    return Ret(c, 0x4);  // 0002829F ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00028160) { decomp::exact::DebugDraw_QueueLine(ctx); }

// DebugDraw_QueueTriangle (eax the queue; the triangle; ret 4): eax the record
namespace decomp::exact {
static void DebugDraw_QueueTriangle(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 000282B0 sub esp, 0x0C
    Push(c, c.esi);  // 000282B3 push esi
    c.esi = c.eax;  // 000282B4 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 000282B6 mov eax, [esi+0x08]
    ua = c.eax; ub = R32(c.esi + 0x4u);
    Push(c, c.edi);  // 000282BC push edi
    c.edi = R32(c.esp + 0x18u);  // 000282BD mov edi, [esp+0x18]
    if (int32_t(ua) < int32_t(ub)) goto loc_00028399;  // 000282C1 jl 0x00028399
    ua = c.eax; ub = 0x3u;
    Push(c, c.ebx);  // 000282CA push ebx
    Push(c, c.ebp);  // 000282CB push ebp
    c.ebx = c.eax + 0x4u;  // 000282CC lea ebx, [eax+0x04]
    if (int32_t(ua) <= int32_t(ub)) {  // 000282CF jnle 0x000282D4
        c.ebx = c.eax + 0x1u;  // 000282D1 lea ebx, [eax+0x01]
    }
    Push(c, 0x0u);  // 000282D4 push 0x00
    c.eax = c.ebx + c.ebx * 2;  // 000282D6 lea eax, [ebx+ebx*2]
    c.eax = c.eax << 4u;  // 000282D9 shl eax, 0x04
    Push(c, 0x4u);  // 000282DC push 0x04
    Push(c, c.eax);  // 000282DE push eax
    W32(c.esp + 0x1Cu, c.ebx);  // 000282DF mov [esp+0x1C], ebx
    CallAt(c, 0x00093950, 0x000282E8);  // 000282E3 call 0x00093950
    c.ebp = c.eax;  // 000282E8 mov ebp, eax
    c.eax = R32(c.esi + 0x8u);  // 000282EA mov eax, [esi+0x08]
    c.esp = c.esp + 0xCu;  // 000282ED add esp, 0x0C
    c.edx = 0u;  // 000282F0 xor edx, edx
    ua = c.eax;
    W32(c.esp + 0x18u, c.ebp);  // 000282F4 mov [esp+0x18], ebp
    if (int32_t(ua) <= 0) goto loc_0002837D;  // 000282F8 jle 0x0002837D
    c.eax = 0xFFFFFFD8u;  // 000282FE mov eax, 0xFFFFFFD8
    c.eax = c.eax - c.ebp;  // 00028303 sub eax, ebp
    c.ecx = c.ebp + 0x28u;  // 00028305 lea ecx, [ebp+0x28]
    W32(c.esp + 0x14u, c.eax);  // 00028308 mov [esp+0x14], eax
    goto loc_00028312;  // 0002830C jmp 0x00028312
loc_0002830E:
    c.eax = R32(c.esp + 0x14u);  // 0002830E mov eax, [esp+0x14]
loc_00028312:
    c.ebp = R32(c.esi);  // 00028312 mov ebp, [esi]
    c.eax = c.eax + c.ecx;  // 00028314 add eax, ecx
    c.eax = c.eax + c.ebp;  // 00028316 add eax, ebp
    c.ebx = c.eax;  // 00028318 mov ebx, eax
    c.ebp = R32(c.ebx);  // 0002831A mov ebp, [ebx]
    c.edi = c.ecx - 0x28u;  // 0002831C lea edi, [ecx-0x28]
    W32(c.edi, c.ebp);  // 0002831F mov [edi], ebp
    c.ebp = R32(c.ebx + 0x4u);  // 00028321 mov ebp, [ebx+0x04]
    W32(c.edi + 0x4u, c.ebp);  // 00028324 mov [edi+0x04], ebp
    c.ebp = R32(c.ebx + 0x8u);  // 00028327 mov ebp, [ebx+0x08]
    W32(c.edi + 0x8u, c.ebp);  // 0002832A mov [edi+0x08], ebp
    c.ebx = R32(c.ebx + 0xCu);  // 0002832D mov ebx, [ebx+0x0C]
    W32(c.edi + 0xCu, c.ebx);  // 00028330 mov [edi+0x0C], ebx
    c.edi = c.eax + 0x10u;  // 00028333 lea edi, [eax+0x10]
    c.ebp = R32(c.edi);  // 00028336 mov ebp, [edi]
    c.ebx = c.ecx - 0x18u;  // 00028338 lea ebx, [ecx-0x18]
    W32(c.ebx, c.ebp);  // 0002833B mov [ebx], ebp
    c.ebp = R32(c.edi + 0x4u);  // 0002833D mov ebp, [edi+0x04]
    W32(c.ebx + 0x4u, c.ebp);  // 00028340 mov [ebx+0x04], ebp
    c.ebp = R32(c.edi + 0x8u);  // 00028343 mov ebp, [edi+0x08]
    W32(c.ebx + 0x8u, c.ebp);  // 00028346 mov [ebx+0x08], ebp
    c.edi = R32(c.edi + 0xCu);  // 00028349 mov edi, [edi+0x0C]
    W32(c.ebx + 0xCu, c.edi);  // 0002834C mov [ebx+0x0C], edi
    c.edi = R32(c.eax + 0x20u);  // 0002834F mov edi, [eax+0x20]
    W32(c.ecx - 0x8u, c.edi);  // 00028352 mov [ecx-0x08], edi
    c.edi = R32(c.eax + 0x24u);  // 00028355 mov edi, [eax+0x24]
    W32(c.ecx - 0x4u, c.edi);  // 00028358 mov [ecx-0x04], edi
    c.edi = R32(c.eax + 0x28u);  // 0002835B mov edi, [eax+0x28]
    W32(c.ecx, c.edi);  // 0002835E mov [ecx], edi
    c.eax = R32(c.eax + 0x2Cu);  // 00028360 mov eax, [eax+0x2C]
    W32(c.ecx + 0x4u, c.eax);  // 00028363 mov [ecx+0x04], eax
    c.eax = R32(c.esi + 0x8u);  // 00028366 mov eax, [esi+0x08]
    c.edx = c.edx + 1u;  // 00028369 inc edx
    c.ecx = c.ecx + 0x30u;  // 0002836A add ecx, 0x30
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_0002830E;  // 0002836F jl 0x0002830E
    c.ebx = R32(c.esp + 0x10u);  // 00028371 mov ebx, [esp+0x10]
    c.ebp = R32(c.esp + 0x18u);  // 00028375 mov ebp, [esp+0x18]
    c.edi = R32(c.esp + 0x20u);  // 00028379 mov edi, [esp+0x20]
loc_0002837D:
    c.eax = R32(c.esi);  // 0002837D mov eax, [esi]
    if (c.eax != 0) {  // 00028381 jz 0x00028392
        Push(c, c.eax);  // 00028383 push eax
        CallAt(c, 0x000939B0, 0x00028389);  // 00028384 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00028389 add esp, 0x04
        W32(c.esi, 0x0u);  // 0002838C mov dword ptr [esi], 0x00
    }
    W32(c.esi, c.ebp);  // 00028392 mov [esi], ebp
    c.ebp = Pop(c);  // 00028394 pop ebp
    W32(c.esi + 0x4u, c.ebx);  // 00028395 mov [esi+0x04], ebx
    c.ebx = Pop(c);  // 00028398 pop ebx
loc_00028399:
    c.ecx = R32(c.esi + 0x8u);  // 00028399 mov ecx, [esi+0x08]
    c.edx = R32(c.esi);  // 0002839C mov edx, [esi]
    c.eax = c.ecx + c.ecx * 2;  // 0002839E lea eax, [ecx+ecx*2]
    c.eax = c.eax << 4u;  // 000283A1 shl eax, 0x04
    c.eax = c.eax + c.edx;  // 000283A4 add eax, edx
    c.ecx = c.ecx + 1u;  // 000283A6 inc ecx
    W32(c.esi + 0x8u, c.ecx);  // 000283A7 mov [esi+0x08], ecx
    c.ecx = c.edi;  // 000283AA mov ecx, edi
    c.esi = R32(c.ecx);  // 000283AC mov esi, [ecx]
    c.edx = c.eax;  // 000283AE mov edx, eax
    W32(c.edx, c.esi);  // 000283B0 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 000283B2 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 000283B5 mov [edx+0x04], esi
    c.esi = R32(c.ecx + 0x8u);  // 000283B8 mov esi, [ecx+0x08]
    W32(c.edx + 0x8u, c.esi);  // 000283BB mov [edx+0x08], esi
    c.ecx = R32(c.ecx + 0xCu);  // 000283BE mov ecx, [ecx+0x0C]
    W32(c.edx + 0xCu, c.ecx);  // 000283C1 mov [edx+0x0C], ecx
    c.edx = c.edi + 0x10u;  // 000283C4 lea edx, [edi+0x10]
    c.esi = R32(c.edx);  // 000283C7 mov esi, [edx]
    c.ecx = c.eax + 0x10u;  // 000283C9 lea ecx, [eax+0x10]
    W32(c.ecx, c.esi);  // 000283CC mov [ecx], esi
    c.esi = R32(c.edx + 0x4u);  // 000283CE mov esi, [edx+0x04]
    W32(c.ecx + 0x4u, c.esi);  // 000283D1 mov [ecx+0x04], esi
    c.esi = R32(c.edx + 0x8u);  // 000283D4 mov esi, [edx+0x08]
    W32(c.ecx + 0x8u, c.esi);  // 000283D7 mov [ecx+0x08], esi
    c.edx = R32(c.edx + 0xCu);  // 000283DA mov edx, [edx+0x0C]
    W32(c.ecx + 0xCu, c.edx);  // 000283DD mov [ecx+0x0C], edx
    c.ecx = R32(c.edi + 0x20u);  // 000283E0 mov ecx, [edi+0x20]
    W32(c.eax + 0x20u, c.ecx);  // 000283E3 mov [eax+0x20], ecx
    c.edx = R32(c.edi + 0x24u);  // 000283E6 mov edx, [edi+0x24]
    W32(c.eax + 0x24u, c.edx);  // 000283E9 mov [eax+0x24], edx
    c.ecx = R32(c.edi + 0x28u);  // 000283EC mov ecx, [edi+0x28]
    W32(c.eax + 0x28u, c.ecx);  // 000283EF mov [eax+0x28], ecx
    c.edx = R32(c.edi + 0x2Cu);  // 000283F2 mov edx, [edi+0x2C]
    c.edi = Pop(c);  // 000283F5 pop edi
    W32(c.eax + 0x2Cu, c.edx);  // 000283F6 mov [eax+0x2C], edx
    c.esi = Pop(c);  // 000283F9 pop esi
    c.esp = c.esp + 0xCu;  // 000283FA add esp, 0x0C
    return Ret(c, 0x4);  // 000283FD ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(000282B0) { decomp::exact::DebugDraw_QueueTriangle(ctx); }

// DebugDraw_AddTriangleIfEnabled (a, c; edx b; cdecl): with debug drawing on (0x95f688) the triangle made and put on
// the triangle queue (0x97a8b0); eax the record
DECOMP_FUNC(0024F790) {
    if (decomp::title_global<uint8_t>(0x0095F688)) {
        const uint32_t a = decomp::Arg(ctx, 0), c = decomp::Arg(ctx, 1);  // read before the array moves esp
        decomp::GuestArray<uint32_t, 12> tri({});
        decomp::DebugDraw_MakeTriangle(tri.addr(), a, ctx.edx, c);
        ctx.eax = decomp::DebugDraw_QueueTriangle(0x0097A8B0, tri.addr());
    } else {
        ctx.eax &= 0xFFFFFF00u;  // al the flag read, 0
    }
    decomp::ReturnCdecl(ctx);
}

// DebugDraw_AddLineIfEnabled (ecx a, eax b, xmm0 the float between; cdecl): with debug drawing on the line put on
// the line queue (0x984ce0); eax the record, xmm0 b's last word
DECOMP_FUNC(0024F7D0) {
    if (decomp::title_global<uint8_t>(0x0095F688)) {
        decomp::GuestArray<uint32_t, 9> line({});
        const uint32_t a = ctx.ecx, b = ctx.eax;
        for (uint32_t i = 0; i < 4; i++) decomp::at<uint32_t>(line.addr(), i * 4) = decomp::at<uint32_t>(a, i * 4);
        decomp::at<uint32_t>(line.addr(), 0x10) = ctx.xmm[0].u[0];
        for (uint32_t i = 0; i < 4; i++) decomp::at<uint32_t>(line.addr(), 0x14 + i * 4) = decomp::at<uint32_t>(b, i * 4);
        ctx.xmm[0].u[0] = decomp::at<uint32_t>(b, 0xC), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
        ctx.eax = decomp::DebugDraw_QueueLine(0x00984CE0, line.addr());
    }
    decomp::ReturnCdecl(ctx);
}

// DebugDraw_AddLine (ebx b; a, colour, width, life, keep, fade; cdecl)
DECOMP_FUNC(002B2F20) {
    using decomp::Arg;
    ctx.eax = decomp::DebugDraw_AddLine(ctx.eax, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4),
                                        Arg(ctx, 5));
    decomp::ReturnCdecl(ctx);
}

// DebugDraw_AddString (edi the colour; position, scale, text, keep; cdecl)
DECOMP_FUNC(002B30D0) {
    using decomp::Arg;
    ctx.eax = decomp::DebugDraw_AddString(ctx.edi, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// DebugDraw_Flush (flip; cdecl)
DECOMP_FUNC(002AB560) {
    ctx.eax = decomp::DebugDraw_Flush(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// ---- from ngl_debugbox.cpp ----
// nglDebugMesh_AddBox: the 24 corners of a box (six faces of four) appended to a debug mesh, decompiled. The game
// builds its debug meshes (the solid unit box and the wire box's edges) once, in nglInitDebugMeshes.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// a sign vector of the game's: its four lanes built in the frame by movss
struct Signs {
    float v[4];
};

// one corner, its four lanes as the game's mulps and addps leave them
struct Corner {
    X86Xmm product;  // half * signs (mulps, the half size first)
    X86Xmm sum;      // centre + product (addps, the centre first)
};

// a corner: the centre (its four dwords read again for every corner) plus the half size times the signs, its x, y
// and z written to the writer's next vertex (the material's section [+4]: vertices at [+0x54] + [+0x44], 12 bytes
// each), then the writer's vertex count one up. dst and base are the vertex address and the section's vertex base
Corner AddCorner(uint32_t writer, uint32_t center, const X86Xmm& half, const Signs& signs, uint32_t& dst,
                 uint32_t& base) {
    Corner c;
    X86Xmm centre;
    for (int i = 0; i < 4; i++) centre.u[i] = at<uint32_t>(center, i * 4);
    const uint32_t section = at<uint32_t>(at<uint32_t>(writer, 4), 4);
    const uint32_t index = at<uint32_t>(writer, 8);
    base = at<uint32_t>(section, 0x54) + at<uint32_t>(section, 0x44);
    dst = base + index * 12;
    for (int i = 0; i < 4; i++) {
        const float h = half.f[i];
        c.product.f[i] = h * signs.v[i];
    }
    for (int i = 0; i < 4; i++) {
        const float p = centre.f[i];
        c.sum.f[i] = p + c.product.f[i];
    }
    at<uint32_t>(dst, 0) = c.sum.u[0];
    at<uint32_t>(dst, 4) = c.sum.u[1];
    at<uint32_t>(dst, 8) = c.sum.u[2];
    at<uint32_t>(writer, 8) = at<uint32_t>(writer, 8) + 1;
    return c;
}
}  // namespace

// nglDebugMesh_AddBox (size in eax, 16-byte aligned; writer in esi: [+4] its material, [+8] its vertex count; centre
// in edi): twice, with s = 1 and then s = 1 * -1, the faces y = s, x = s and z = s, each a strip of four
// (nglMeshBuilder_AddStrip(4, 12)) and its four corners centre + size/2 * signs (the w lane of each sign vector is
// its x lane, the face's s on the x = s face). Registers as the game leaves them: eax the last vertex, ecx the vertex
// count, edx the section's vertex base, xmm0-5 those of the last two corners
void nglDebugMesh_AddBox(X86Context& ctx, uint32_t size, uint32_t writer, uint32_t center) {
    const float k = g(0x0083EB24);  // 0.5
    X86Xmm half;
    for (int i = 0; i < 4; i++) {
        const float v = at<float>(size, i * 4);
        half.f[i] = v * k;
    }
    float s = g(0x0083EB20);  // 1
    float minus = 0.0f;
    Corner c3{}, c4{};
    uint32_t dst = 0, base = 0;
    for (int side = 0; side < 2; side++) {
        Call(0x0001D280, {4, 0x0C});
        float one = g(0x0083EB20), neg = g(0x0083EB34);  // 1, -1
        AddCorner(writer, center, half, {{neg, s, one, neg}}, dst, base);
        AddCorner(writer, center, half, {{one, s, one, one}}, dst, base);
        AddCorner(writer, center, half, {{neg, s, neg, neg}}, dst, base);
        AddCorner(writer, center, half, {{one, s, neg, one}}, dst, base);

        Call(0x0001D280, {4, 0x0C});
        one = g(0x0083EB20), neg = g(0x0083EB34);
        AddCorner(writer, center, half, {{s, neg, one, s}}, dst, base);
        AddCorner(writer, center, half, {{s, one, one, s}}, dst, base);
        AddCorner(writer, center, half, {{s, neg, neg, s}}, dst, base);
        AddCorner(writer, center, half, {{s, one, neg, s}}, dst, base);

        Call(0x0001D280, {4, 0x0C});
        neg = g(0x0083EB34), one = g(0x0083EB20);
        AddCorner(writer, center, half, {{neg, one, s, neg}}, dst, base);
        AddCorner(writer, center, half, {{one, one, s, one}}, dst, base);
        c3 = AddCorner(writer, center, half, {{neg, neg, s, neg}}, dst, base);
        c4 = AddCorner(writer, center, half, {{one, neg, s, one}}, dst, base);
        minus = neg;
        s = s * minus;
    }
    ctx.eax = dst;
    ctx.ecx = at<uint32_t>(writer, 8);
    ctx.edx = base;
    ctx.xmm[0] = X86Xmm{};
    ctx.xmm[0].f[0] = minus;
    ctx.xmm[1] = X86Xmm{};
    ctx.xmm[1].u[0] = c4.sum.u[2];
    ctx.xmm[2] = X86Xmm{};
    ctx.xmm[2].f[0] = s;
    ctx.xmm[3] = c4.product;
    ctx.xmm[4] = X86Xmm{};
    ctx.xmm[4].u[0] = c3.sum.u[2];
    ctx.xmm[5] = c3.sum;
}
}  // namespace

// the size in eax, the writer in esi, the centre in edi
DECOMP_FUNC(0006C2B0) {
    decomp::nglDebugMesh_AddBox(ctx, ctx.eax, ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// ---- from ngl_mesh.cpp ----
// The mesh builder's index strips, a mesh's level of detail by its view depth, a mesh matrix with its scale taken
// out and a mesh section's bone matrix palette, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
uint32_t nglNode_GetWorldInverse(uint32_t node, uint32_t out);                       // ngl_matrix.cpp
namespace {
struct Row {
    float v[4];
};
}  // namespace

}  // namespace

// nglBuildBoneMatrixPalette (out, node, section; cdecl; no caller in the game): eax as the game leaves it
namespace decomp::exact {
// nglBuildBoneMatrixPalette: a mesh section's (third argument; +8 its bone count, +0xc its 16-bit bone indices, both
// read again for each bone) bone palette, one 4x4 matrix per bone into out, by the node's instance (+0x90) flags (its
// first word): 0x10 the instance matrices (+8) copied; 0x8 each bone's bind matrix (the node's model +0x88, its
// +0x14) through its instance matrix; 0x4 that through the node's world inverse too; else identities (the rows at
// 0x7bdd90 times 0x7bdd70's x, the last row 0x7bdec0). Rows 0-2 are written before row 3 is read. eax as the game
// leaves it: the bones done (0x10, 0x8), the count (0x4), the last row's end past out (identities; 0 with no bones)
static void nglBuildBoneMatrixPalette(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00068F70 push ebp
    c.ebp = c.esp;  // 00068F71 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00068F73 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1C4u;  // 00068F76 sub esp, 0x1C4
    c.ecx = R32(c.ebp + 0xCu);  // 00068F7C mov ecx, [ebp+0x0C]
    c.eax = R32(c.ecx + 0x90u);  // 00068F7F mov eax, [ecx+0x90]
    c.edx = R32(c.eax);  // 00068F85 mov edx, [eax]
    ua = (c.edx & 0xFF); ub = 0x10u;
    Push(c, c.ebx);  // 00068F8A push ebx
    Push(c, c.esi);  // 00068F8B push esi
    Push(c, c.edi);  // 00068F8C push edi
    if ((ua & ub) == 0) goto loc_00068FDB;  // 00068F8D jz 0x00068FDB
    c.eax = R32(c.eax + 0x8u);  // 00068F8F mov eax, [eax+0x08]
    c.edx = R32(c.ebp + 0x10u);  // 00068F92 mov edx, [ebp+0x10]
    c.ecx = R32(c.edx + 0x8u);  // 00068F95 mov ecx, [edx+0x08]
    W32(c.esp + 0xCu, c.eax);  // 00068F98 mov [esp+0x0C], eax
    c.eax = 0u;  // 00068F9C xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_00069AE8;  // 00068FA0 jbe 0x00069AE8
    c.ebx = R32(c.ebp + 0x8u);  // 00068FA6 mov ebx, [ebp+0x08]
    c.esp = c.esp;  // 00068FA9 lea esp, [esp]
loc_00068FB0:
    c.ecx = R32(c.edx + 0xCu);  // 00068FB0 mov ecx, [edx+0x0C]
    c.esi = uint32_t(R16(c.ecx + c.eax * 2));  // 00068FB3 movzx esi, word ptr [ecx+eax*2]
    c.ecx = R32(c.esp + 0xCu);  // 00068FB7 mov ecx, [esp+0x0C]
    c.esi = c.esi << 6u;  // 00068FBB shl esi, 0x06
    c.esi = c.esi + c.ecx;  // 00068FBE add esi, ecx
    c.edi = c.ebx;  // 00068FC0 mov edi, ebx
    c.ecx = 0x10u;  // 00068FC2 mov ecx, 0x10
    x86_rep_movs(c, kernel::g_base, 4);  // 00068FC7 rep movsd
    c.ecx = R32(c.edx + 0x8u);  // 00068FC9 mov ecx, [edx+0x08]
    c.eax = c.eax + 1u;  // 00068FCC inc eax
    c.ebx = c.ebx + 0x40u;  // 00068FCD add ebx, 0x40
    if (c.eax < c.ecx) goto loc_00068FB0;  // 00068FD2 jb 0x00068FB0
    c.edi = Pop(c);  // 00068FD4 pop edi
    c.esi = Pop(c);  // 00068FD5 pop esi
    c.ebx = Pop(c);  // 00068FD6 pop ebx
    c.esp = c.ebp;  // 00068FD7 mov esp, ebp
    c.ebp = Pop(c);  // 00068FD9 pop ebp
    return Ret(c);  // 00068FDA ret
loc_00068FDB:
    if (((c.edx & 0xFF) & 0x8u) == 0) goto loc_00069491;  // 00068FDE jz 0x00069491
    c.edx = R32(c.eax + 0x8u);  // 00068FE4 mov edx, [eax+0x08]
    c.eax = R32(c.ecx + 0x88u);  // 00068FE7 mov eax, [ecx+0x88]
    c.ecx = R32(c.eax + 0x14u);  // 00068FED mov ecx, [eax+0x14]
    W32(c.esp + 0x1Cu, c.edx);  // 00068FF0 mov [esp+0x1C], edx
    c.edx = R32(c.ebp + 0x10u);  // 00068FF4 mov edx, [ebp+0x10]
    c.eax = R32(c.edx + 0x8u);  // 00068FF7 mov eax, [edx+0x08]
    ua = c.eax;
    W32(c.esp + 0x10u, c.ecx);  // 00068FFC mov [esp+0x10], ecx
    W32(c.esp + 0x14u, 0x0u);  // 00069000 mov dword ptr [esp+0x14], 0x00
    if (int32_t(ua) == 0) goto loc_00069AE8;  // 00069008 jbe 0x00069AE8
    c.eax = R32(c.ebp + 0x8u);  // 0006900E mov eax, [ebp+0x08]
    W32(c.esp + 0xCu, c.eax);  // 00069011 mov [esp+0x0C], eax
loc_00069015:
    c.ecx = R32(c.ebp + 0x10u);  // 00069015 mov ecx, [ebp+0x10]
    c.edx = R32(c.ecx + 0xCu);  // 00069018 mov edx, [ecx+0x0C]
    c.eax = R32(c.esp + 0x14u);  // 0006901B mov eax, [esp+0x14]
    c.eax = uint32_t(R16(c.edx + c.eax * 2));  // 0006901F movzx eax, word ptr [edx+eax*2]
    c.ecx = R32(c.esp + 0x10u);  // 00069023 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x1Cu);  // 00069027 mov edx, [esp+0x1C]
    c.eax = c.eax << 6u;  // 0006902B shl eax, 0x06
    c.ecx = c.ecx + c.eax;  // 0006902E add ecx, eax
    c.eax = c.eax + c.edx;  // 00069030 add eax, edx
    c.edx = c.ecx;  // 00069032 mov edx, ecx
    c.esi = R32(c.edx);  // 00069034 mov esi, [edx]
    W32(c.esp + 0x40u, c.esi);  // 00069036 mov [esp+0x40], esi
    c.esi = R32(c.edx + 0x4u);  // 0006903A mov esi, [edx+0x04]
    W32(c.esp + 0x44u, c.esi);  // 0006903D mov [esp+0x44], esi
    c.esi = R32(c.edx + 0x8u);  // 00069041 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00069044 mov edx, [edx+0x0C]
    W32(c.esp + 0x4Cu, c.edx);  // 00069047 mov [esp+0x4C], edx
    c.edx = c.ecx + 0x10u;  // 0006904B lea edx, [ecx+0x10]
    W32(c.esp + 0x48u, c.esi);  // 0006904E mov [esp+0x48], esi
    c.esi = R32(c.edx);  // 00069052 mov esi, [edx]
    W32(c.esp + 0x188u, c.ecx);  // 00069054 mov [esp+0x188], ecx
    c.ecx = c.ecx + 0x20u;  // 0006905B add ecx, 0x20
    W32(c.esp + 0x80u, c.esi);  // 0006905E mov [esp+0x80], esi
    c.esi = R32(c.edx + 0x4u);  // 00069065 mov esi, [edx+0x04]
    W32(c.esp + 0x84u, c.esi);  // 00069068 mov [esp+0x84], esi
    c.esi = R32(c.edx + 0x8u);  // 0006906F mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00069072 mov edx, [edx+0x0C]
    W32(c.esp + 0x8Cu, c.edx);  // 00069075 mov [esp+0x8C], edx
    c.edx = R32(c.ecx);  // 0006907C mov edx, [ecx]
    W32(c.esp + 0xC0u, c.edx);  // 0006907E mov [esp+0xC0], edx
    c.edx = R32(c.ecx + 0x4u);  // 00069085 mov edx, [ecx+0x04]
    W32(c.esp + 0xC4u, c.edx);  // 00069088 mov [esp+0xC4], edx
    c.edx = R32(c.ecx + 0x8u);  // 0006908F mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00069092 mov ecx, [ecx+0x0C]
    W32(c.esp + 0xCCu, c.ecx);  // 00069095 mov [esp+0xCC], ecx
    W32(c.esp + 0xC8u, c.edx);  // 0006909C mov [esp+0xC8], edx
    c.edx = c.eax;  // 000690A3 mov edx, eax
    c.ecx = R32(c.edx);  // 000690A5 mov ecx, [edx]
    W32(c.esp + 0x140u, c.ecx);  // 000690A7 mov [esp+0x140], ecx
    c.ecx = R32(c.edx + 0x4u);  // 000690AE mov ecx, [edx+0x04]
    W32(c.esp + 0x144u, c.ecx);  // 000690B1 mov [esp+0x144], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000690B8 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000690BB mov edx, [edx+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000690BE movaps xmm0, [esp+0x40]
    W32(c.esp + 0x148u, c.ecx);  // 000690C3 mov [esp+0x148], ecx
    W32(c.esp + 0x88u, c.esi);  // 000690CA mov [esp+0x88], esi
    W32(c.esp + 0x14Cu, c.edx);  // 000690D1 mov [esp+0x14C], edx
    c.edx = c.eax + 0x10u;  // 000690D8 lea edx, [eax+0x10]
    c.ecx = c.edx;  // 000690DB mov ecx, edx
    c.esi = R32(c.ecx);  // 000690DD mov esi, [ecx]
    W32(c.esp + 0x60u, c.esi);  // 000690DF mov [esp+0x60], esi
    c.esi = R32(c.ecx + 0x4u);  // 000690E3 mov esi, [ecx+0x04]
    W32(c.esp + 0x64u, c.esi);  // 000690E6 mov [esp+0x64], esi
    c.esi = R32(c.ecx + 0x8u);  // 000690EA mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000690ED mov ecx, [ecx+0x0C]
    W32(c.esp + 0x6Cu, c.ecx);  // 000690F0 mov [esp+0x6C], ecx
    W32(c.esp + 0x68u, c.esi);  // 000690F4 mov [esp+0x68], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000690F8 movaps xmm3, [esp+0x60]
    c.ebx = c.eax + 0x20u;  // 000690FD lea ebx, [eax+0x20]
    c.ecx = c.ebx;  // 00069100 mov ecx, ebx
    c.esi = R32(c.ecx);  // 00069102 mov esi, [ecx]
    W32(c.esp + 0xE0u, c.esi);  // 00069104 mov [esp+0xE0], esi
    c.esi = R32(c.ecx + 0x4u);  // 0006910B mov esi, [ecx+0x04]
    W32(c.esp + 0xE4u, c.esi);  // 0006910E mov [esp+0xE4], esi
    c.esi = R32(c.ecx + 0x8u);  // 00069115 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00069118 mov ecx, [ecx+0x0C]
    c.xmm[1] = c.xmm[0];  // 0006911B movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0006911E shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0xE8u, c.esi);  // 00069122 mov [esp+0xE8], esi
    W32(c.esp + 0xECu, c.ecx);  // 00069129 mov [esp+0xEC], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0xE0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00069130 movaps xmm2, [esp+0xE0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00069138 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 0006913B movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0006913E shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00069142 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 00069145 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00069148 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x140u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006914C movaps xmm0, [esp+0x140]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00069154 mulps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00069157 addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0006915A addps xmm0, xmm2
    c.ecx = c.eax;  // 0006915D mov ecx, eax
    c.esi = R32(c.ecx);  // 0006915F mov esi, [ecx]
    W32(c.esp + 0x20u, c.esi);  // 00069161 mov [esp+0x20], esi
    c.esi = R32(c.ecx + 0x4u);  // 00069165 mov esi, [ecx+0x04]
    W32(c.esp + 0x24u, c.esi);  // 00069168 mov [esp+0x24], esi
    c.esi = R32(c.ecx + 0x8u);  // 0006916C mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0006916F mov ecx, [ecx+0x0C]
    W32(c.esp + 0x2Cu, c.ecx);  // 00069172 mov [esp+0x2C], ecx
    W32(c.esp + 0x28u, c.esi);  // 00069176 mov [esp+0x28], esi
    c.ecx = c.edx;  // 0006917A mov ecx, edx
    c.esi = R32(c.ecx);  // 0006917C mov esi, [ecx]
    W32(c.esp + 0xA0u, c.esi);  // 0006917E mov [esp+0xA0], esi
    c.esi = R32(c.ecx + 0x4u);  // 00069185 mov esi, [ecx+0x04]
    W32(c.esp + 0xA4u, c.esi);  // 00069188 mov [esp+0xA4], esi
    c.esi = R32(c.ecx + 0x8u);  // 0006918F mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00069192 mov ecx, [ecx+0x0C]
    W32(c.esp + 0xACu, c.ecx);  // 00069195 mov [esp+0xAC], ecx
    W32(c.esp + 0xA8u, c.esi);  // 0006919C mov [esp+0xA8], esi
    c.ecx = c.ebx;  // 000691A3 mov ecx, ebx
    c.esi = R32(c.ecx);  // 000691A5 mov esi, [ecx]
    W32(c.esp + 0x100u, c.esi);  // 000691A7 mov [esp+0x100], esi
    c.esi = R32(c.ecx + 0x4u);  // 000691AE mov esi, [ecx+0x04]
    W32(c.esp + 0x104u, c.esi);  // 000691B1 mov [esp+0x104], esi
    c.esi = R32(c.ecx + 0x8u);  // 000691B8 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000691BB mov ecx, [ecx+0x0C]
    W32(c.esp + 0x10Cu, c.ecx);  // 000691BE mov [esp+0x10C], ecx
    W32(c.esp + 0x108u, c.esi);  // 000691C5 mov [esp+0x108], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x100u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000691CC movaps xmm2, [esp+0x100]
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000691D4 movaps xmm3, [esp+0xA0]
    c.ecx = c.eax;  // 000691DC mov ecx, eax
    c.esi = R32(c.ecx);  // 000691DE mov esi, [ecx]
    W32(c.esp + 0x50u, c.esi);  // 000691E0 mov [esp+0x50], esi
    c.esi = R32(c.ecx + 0x4u);  // 000691E4 mov esi, [ecx+0x04]
    W32(c.esp + 0x54u, c.esi);  // 000691E7 mov [esp+0x54], esi
    c.esi = R32(c.ecx + 0x8u);  // 000691EB mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000691EE mov ecx, [ecx+0x0C]
    W32(c.esp + 0x5Cu, c.ecx);  // 000691F1 mov [esp+0x5C], ecx
    W32(c.esp + 0x58u, c.esi);  // 000691F5 mov [esp+0x58], esi
    c.ecx = c.edx;  // 000691F9 mov ecx, edx
    c.esi = R32(c.ecx);  // 000691FB mov esi, [ecx]
    W32(c.esp + 0x30u, c.esi);  // 000691FD mov [esp+0x30], esi
    c.esi = R32(c.ecx + 0x4u);  // 00069201 mov esi, [ecx+0x04]
    W32(c.esp + 0x34u, c.esi);  // 00069204 mov [esp+0x34], esi
    c.esi = R32(c.ecx + 0x8u);  // 00069208 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0006920B mov ecx, [ecx+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0006920E movaps [esp+0x70], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x80u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00069213 movaps xmm0, [esp+0x80]
    c.xmm[1] = c.xmm[0];  // 0006921B movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0006921E shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00069222 mulps xmm2, xmm1
    W32(c.esp + 0x3Cu, c.ecx);  // 00069225 mov [esp+0x3C], ecx
    c.xmm[1] = c.xmm[0];  // 00069229 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0006922C shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00069230 mulps xmm3, xmm1
    W32(c.esp + 0x38u, c.esi);  // 00069233 mov [esp+0x38], esi
    c.xmm[1] = c.xmm[0];  // 00069237 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0006923A shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006923E movaps xmm0, [esp+0x20]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00069243 mulps xmm0, xmm1
    c.ecx = c.ebx;  // 00069246 mov ecx, ebx
    c.esi = R32(c.ecx);  // 00069248 mov esi, [ecx]
    W32(c.esp + 0x120u, c.esi);  // 0006924A mov [esp+0x120], esi
    c.esi = R32(c.ecx + 0x4u);  // 00069251 mov esi, [ecx+0x04]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00069254 addps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00069257 movaps xmm3, [esp+0x30]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0006925C addps xmm0, xmm2
    W32(c.esp + 0x124u, c.esi);  // 0006925F mov [esp+0x124], esi
    c.esi = R32(c.ecx + 0x8u);  // 00069266 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00069269 mov ecx, [ecx+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0006926C movaps [esp+0x90], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00069274 movaps xmm0, [esp+0xC0]
    W32(c.esp + 0x128u, c.esi);  // 0006927C mov [esp+0x128], esi
    W32(c.esp + 0x12Cu, c.ecx);  // 00069283 mov [esp+0x12C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x120u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0006928A movaps xmm2, [esp+0x120]
    c.xmm[1] = c.xmm[0];  // 00069292 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 00069295 shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00069299 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 0006929C movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0006929F shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000692A3 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 000692A6 movaps xmm1, xmm0
    c.ecx = R32(c.esp + 0x70u);  // 000692A9 mov ecx, [esp+0x70]
    W32(c.esp + 0x150u, c.ecx);  // 000692AD mov [esp+0x150], ecx
    c.ecx = R32(c.esp + 0x74u);  // 000692B4 mov ecx, [esp+0x74]
    W32(c.esp + 0x154u, c.ecx);  // 000692B8 mov [esp+0x154], ecx
    c.ecx = R32(c.esp + 0x78u);  // 000692BF mov ecx, [esp+0x78]
    W32(c.esp + 0x158u, c.ecx);  // 000692C3 mov [esp+0x158], ecx
    c.ecx = R32(c.esp + 0x7Cu);  // 000692CA mov ecx, [esp+0x7C]
    W32(c.esp + 0x15Cu, c.ecx);  // 000692CE mov [esp+0x15C], ecx
    c.ecx = R32(c.esp + 0x90u);  // 000692D5 mov ecx, [esp+0x90]
    W32(c.esp + 0x160u, c.ecx);  // 000692DC mov [esp+0x160], ecx
    c.ecx = R32(c.esp + 0x94u);  // 000692E3 mov ecx, [esp+0x94]
    W32(c.esp + 0x164u, c.ecx);  // 000692EA mov [esp+0x164], ecx
    c.ecx = R32(c.esp + 0x98u);  // 000692F1 mov ecx, [esp+0x98]
    W32(c.esp + 0x168u, c.ecx);  // 000692F8 mov [esp+0x168], ecx
    c.ecx = R32(c.esp + 0x9Cu);  // 000692FF mov ecx, [esp+0x9C]
    c.edi = R32(c.esp + 0xCu);  // 00069306 mov edi, [esp+0x0C]
    W32(c.esp + 0x16Cu, c.ecx);  // 0006930A mov [esp+0x16C], ecx
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00069311 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00069315 movaps xmm0, [esp+0x50]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0006931A mulps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0006931D addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00069320 addps xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00069323 movaps [esp+0xB0], xmm0
    c.ecx = R32(c.esp + 0xB0u);  // 0006932B mov ecx, [esp+0xB0]
    W32(c.esp + 0x170u, c.ecx);  // 00069332 mov [esp+0x170], ecx
    c.ecx = R32(c.esp + 0xB4u);  // 00069339 mov ecx, [esp+0xB4]
    W32(c.esp + 0x174u, c.ecx);  // 00069340 mov [esp+0x174], ecx
    c.ecx = R32(c.esp + 0xB8u);  // 00069347 mov ecx, [esp+0xB8]
    W32(c.esp + 0x178u, c.ecx);  // 0006934E mov [esp+0x178], ecx
    c.ecx = R32(c.esp + 0xBCu);  // 00069355 mov ecx, [esp+0xBC]
    W32(c.esp + 0x17Cu, c.ecx);  // 0006935C mov [esp+0x17C], ecx
    c.ecx = 0xCu;  // 00069363 mov ecx, 0x0C
    c.esi = c.esp + 0x150u;  // 00069368 lea esi, [esp+0x150]
    x86_rep_movs(c, kernel::g_base, 4);  // 0006936F rep movsd
    c.ecx = c.eax;  // 00069371 mov ecx, eax
    c.esi = R32(c.ecx);  // 00069373 mov esi, [ecx]
    W32(c.esp + 0x110u, c.esi);  // 00069375 mov [esp+0x110], esi
    c.esi = R32(c.ecx + 0x4u);  // 0006937C mov esi, [ecx+0x04]
    W32(c.esp + 0x114u, c.esi);  // 0006937F mov [esp+0x114], esi
    c.esi = R32(c.ecx + 0x8u);  // 00069386 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00069389 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x11Cu, c.ecx);  // 0006938C mov [esp+0x11C], ecx
    c.ecx = R32(c.edx);  // 00069393 mov ecx, [edx]
    W32(c.esp + 0xF0u, c.ecx);  // 00069395 mov [esp+0xF0], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0006939C mov ecx, [edx+0x04]
    W32(c.esp + 0xF4u, c.ecx);  // 0006939F mov [esp+0xF4], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000693A6 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000693A9 mov edx, [edx+0x0C]
    W32(c.esp + 0xF8u, c.ecx);  // 000693AC mov [esp+0xF8], ecx
    c.ecx = R32(c.ebx);  // 000693B3 mov ecx, [ebx]
    W32(c.esp + 0xFCu, c.edx);  // 000693B5 mov [esp+0xFC], edx
    c.edx = R32(c.ebx + 0x4u);  // 000693BC mov edx, [ebx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0xF0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000693BF movaps xmm3, [esp+0xF0]
    W32(c.esp + 0xD0u, c.ecx);  // 000693C7 mov [esp+0xD0], ecx
    c.ecx = R32(c.ebx + 0x8u);  // 000693CE mov ecx, [ebx+0x08]
    W32(c.esp + 0xD4u, c.edx);  // 000693D1 mov [esp+0xD4], edx
    c.edx = R32(c.ebx + 0xCu);  // 000693D8 mov edx, [ebx+0x0C]
    c.eax = c.eax + 0x30u;  // 000693DB add eax, 0x30
    W32(c.esp + 0xD8u, c.ecx);  // 000693DE mov [esp+0xD8], ecx
    c.ecx = R32(c.eax);  // 000693E5 mov ecx, [eax]
    W32(c.esp + 0xDCu, c.edx);  // 000693E7 mov [esp+0xDC], edx
    c.edx = R32(c.eax + 0x4u);  // 000693EE mov edx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0xD0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000693F1 movaps xmm2, [esp+0xD0]
    W32(c.esp + 0x130u, c.ecx);  // 000693F9 mov [esp+0x130], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00069400 mov ecx, [eax+0x08]
    W32(c.esp + 0x134u, c.edx);  // 00069403 mov [esp+0x134], edx
    c.edx = R32(c.eax + 0xCu);  // 0006940A mov edx, [eax+0x0C]
    c.eax = R32(c.esp + 0x188u);  // 0006940D mov eax, [esp+0x188]
    { uint32_t ea = (uint32_t)(c.eax + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00069414 movaps xmm0, [eax+0x30]
    c.xmm[1] = c.xmm[0];  // 00069418 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0006941B shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0006941F mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00069422 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 00069425 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00069429 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 0006942C movaps xmm1, xmm0
    W32(c.esp + 0x118u, c.esi);  // 0006942F mov [esp+0x118], esi
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00069436 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x110u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006943A movaps xmm0, [esp+0x110]
    W32(c.esp + 0x138u, c.ecx);  // 00069442 mov [esp+0x138], ecx
    W32(c.esp + 0x13Cu, c.edx);  // 00069449 mov [esp+0x13C], edx
    c.ecx = R32(c.esp + 0xCu);  // 00069450 mov ecx, [esp+0x0C]
    c.eax = R32(c.esp + 0x14u);  // 00069454 mov eax, [esp+0x14]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00069458 mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x130u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0006945B movaps xmm1, [esp+0x130]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00069463 addps xmm1, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00069466 addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00069469 addps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.ecx + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0006946C movups [ecx+0x30], xmm1
    c.ecx = c.ecx + 0x40u;  // 00069470 add ecx, 0x40
    W32(c.esp + 0xCu, c.ecx);  // 00069473 mov [esp+0x0C], ecx
    c.ecx = R32(c.ebp + 0x10u);  // 00069477 mov ecx, [ebp+0x10]
    c.edx = R32(c.ecx + 0x8u);  // 0006947A mov edx, [ecx+0x08]
    c.eax = c.eax + 1u;  // 0006947D inc eax
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x14u, c.eax);  // 00069480 mov [esp+0x14], eax
    if (ua < ub) goto loc_00069015;  // 00069484 jb 0x00069015
    c.edi = Pop(c);  // 0006948A pop edi
    c.esi = Pop(c);  // 0006948B pop esi
    c.ebx = Pop(c);  // 0006948C pop ebx
    c.esp = c.ebp;  // 0006948D mov esp, ebp
    c.ebp = Pop(c);  // 0006948F pop ebp
    return Ret(c);  // 00069490 ret
loc_00069491:
    if (((c.edx & 0xFF) & 0x4u) == 0) goto loc_00069A47;  // 00069494 jz 0x00069A47
    c.edx = R32(c.eax + 0x8u);  // 0006949A mov edx, [eax+0x08]
    c.eax = R32(c.ecx + 0x88u);  // 0006949D mov eax, [ecx+0x88]
    W32(c.esp + 0x10u, c.edx);  // 000694A3 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x14u);  // 000694A7 mov edx, [eax+0x14]
    c.eax = c.esp + 0x190u;  // 000694AA lea eax, [esp+0x190]
    Push(c, c.eax);  // 000694B1 push eax
    W32(c.esp + 0x20u, c.edx);  // 000694B2 mov [esp+0x20], edx
    CallAt(c, 0x00049750, 0x000694BB);  // 000694B6 call 0x00049750
    c.ecx = R32(c.ebp + 0x10u);  // 000694BB mov ecx, [ebp+0x10]
    c.eax = R32(c.ecx + 0x8u);  // 000694BE mov eax, [ecx+0x08]
    c.ebx = 0u;  // 000694C1 xor ebx, ebx
    if (int32_t(c.eax) == 0) goto loc_00069AE8;  // 000694C5 jbe 0x00069AE8
    c.edx = R32(c.ebp + 0x8u);  // 000694CB mov edx, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x1A0u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 000694CE movaps xmm4, [esp+0x1A0]
    { uint32_t ea = (uint32_t)(c.esp + 0x1B0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000694D6 movaps xmm3, [esp+0x1B0]
    W32(c.esp + 0xCu, c.edx);  // 000694DE mov [esp+0x0C], edx
loc_000694E2:
    c.eax = R32(c.ebp + 0x10u);  // 000694E2 mov eax, [ebp+0x10]
    c.ecx = R32(c.eax + 0xCu);  // 000694E5 mov ecx, [eax+0x0C]
    c.eax = uint32_t(R16(c.ecx + c.ebx * 2));  // 000694E8 movzx eax, word ptr [ecx+ebx*2]
    c.edx = R32(c.esp + 0x1Cu);  // 000694EC mov edx, [esp+0x1C]
    c.eax = c.eax << 6u;  // 000694F0 shl eax, 0x06
    c.ecx = c.eax + c.edx * 1;  // 000694F3 lea ecx, [eax+edx*1]
    c.edx = R32(c.esp + 0x10u);  // 000694F6 mov edx, [esp+0x10]
    c.eax = c.eax + c.edx;  // 000694FA add eax, edx
    W32(c.esp + 0x14u, c.ecx);  // 000694FC mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.eax);  // 00069500 mov [esp+0x18], eax
    c.edx = c.ecx;  // 00069504 mov edx, ecx
    c.esi = R32(c.edx);  // 00069506 mov esi, [edx]
    W32(c.esp + 0x130u, c.esi);  // 00069508 mov [esp+0x130], esi
    c.esi = R32(c.edx + 0x4u);  // 0006950F mov esi, [edx+0x04]
    W32(c.esp + 0x134u, c.esi);  // 00069512 mov [esp+0x134], esi
    c.esi = R32(c.edx + 0x8u);  // 00069519 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0006951C mov edx, [edx+0x0C]
    W32(c.esp + 0x13Cu, c.edx);  // 0006951F mov [esp+0x13C], edx
    W32(c.esp + 0x138u, c.esi);  // 00069526 mov [esp+0x138], esi
    c.edx = c.ecx + 0x10u;  // 0006952D lea edx, [ecx+0x10]
    c.esi = R32(c.edx);  // 00069530 mov esi, [edx]
    W32(c.esp + 0xB0u, c.esi);  // 00069532 mov [esp+0xB0], esi
    c.esi = R32(c.edx + 0x4u);  // 00069539 mov esi, [edx+0x04]
    W32(c.esp + 0xB4u, c.esi);  // 0006953C mov [esp+0xB4], esi
    c.esi = R32(c.edx + 0x8u);  // 00069543 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00069546 mov edx, [edx+0x0C]
    W32(c.esp + 0xBCu, c.edx);  // 00069549 mov [esp+0xBC], edx
    c.ecx = c.ecx + 0x20u;  // 00069550 add ecx, 0x20
    c.edx = R32(c.ecx);  // 00069553 mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 00069555 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 00069559 mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0006955C mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 00069560 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00069563 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 00069566 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.ecx);  // 0006956A mov [esp+0x3C], ecx
    c.edx = c.eax;  // 0006956E mov edx, eax
    c.ecx = R32(c.edx);  // 00069570 mov ecx, [edx]
    W32(c.esp + 0xD0u, c.ecx);  // 00069572 mov [esp+0xD0], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00069579 mov ecx, [edx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x130u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006957C movaps xmm0, [esp+0x130]
    W32(c.esp + 0xD4u, c.ecx);  // 00069584 mov [esp+0xD4], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0006958B mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0006958E mov edx, [edx+0x0C]
    W32(c.esp + 0xDCu, c.edx);  // 00069591 mov [esp+0xDC], edx
    W32(c.esp + 0xB8u, c.esi);  // 00069598 mov [esp+0xB8], esi
    W32(c.esp + 0xD8u, c.ecx);  // 0006959F mov [esp+0xD8], ecx
    c.ecx = c.eax + 0x10u;  // 000695A6 lea ecx, [eax+0x10]
    c.edx = c.ecx;  // 000695A9 mov edx, ecx
    c.esi = R32(c.edx);  // 000695AB mov esi, [edx]
    W32(c.esp + 0xF0u, c.esi);  // 000695AD mov [esp+0xF0], esi
    c.esi = R32(c.edx + 0x4u);  // 000695B4 mov esi, [edx+0x04]
    W32(c.esp + 0xF4u, c.esi);  // 000695B7 mov [esp+0xF4], esi
    c.esi = R32(c.edx + 0x8u);  // 000695BE mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000695C1 mov edx, [edx+0x0C]
    W32(c.esp + 0xF8u, c.esi);  // 000695C4 mov [esp+0xF8], esi
    W32(c.esp + 0xFCu, c.edx);  // 000695CB mov [esp+0xFC], edx
    { uint32_t ea = (uint32_t)(c.esp + 0xF0u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000695D2 movaps xmm5, [esp+0xF0]
    c.edx = c.eax + 0x20u;  // 000695DA lea edx, [eax+0x20]
    c.esi = c.edx;  // 000695DD mov esi, edx
    c.edi = R32(c.esi);  // 000695DF mov edi, [esi]
    W32(c.esp + 0x110u, c.edi);  // 000695E1 mov [esp+0x110], edi
    c.edi = R32(c.esi + 0x4u);  // 000695E8 mov edi, [esi+0x04]
    W32(c.esp + 0x114u, c.edi);  // 000695EB mov [esp+0x114], edi
    c.edi = R32(c.esi + 0x8u);  // 000695F2 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 000695F5 mov esi, [esi+0x0C]
    c.xmm[1] = c.xmm[0];  // 000695F8 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000695FB shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x118u, c.edi);  // 000695FF mov [esp+0x118], edi
    W32(c.esp + 0x11Cu, c.esi);  // 00069606 mov [esp+0x11C], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x110u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0006960D movaps xmm2, [esp+0x110]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00069615 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00069618 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0006961B shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 0006961F mulps xmm5, xmm1
    c.xmm[1] = c.xmm[0];  // 00069622 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00069625 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0xD0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00069629 movaps xmm0, [esp+0xD0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00069631 mulps xmm0, xmm1
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00069634 addps xmm0, xmm5
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00069637 addps xmm0, xmm2
    c.esi = c.eax;  // 0006963A mov esi, eax
    c.edi = R32(c.esi);  // 0006963C mov edi, [esi]
    W32(c.esp + 0x50u, c.edi);  // 0006963E mov [esp+0x50], edi
    c.edi = R32(c.esi + 0x4u);  // 00069642 mov edi, [esi+0x04]
    W32(c.esp + 0x54u, c.edi);  // 00069645 mov [esp+0x54], edi
    c.edi = R32(c.esi + 0x8u);  // 00069649 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 0006964C mov esi, [esi+0x0C]
    W32(c.esp + 0x5Cu, c.esi);  // 0006964F mov [esp+0x5C], esi
    W32(c.esp + 0x58u, c.edi);  // 00069653 mov [esp+0x58], edi
    c.esi = c.ecx;  // 00069657 mov esi, ecx
    c.edi = R32(c.esi);  // 00069659 mov edi, [esi]
    W32(c.esp + 0x70u, c.edi);  // 0006965B mov [esp+0x70], edi
    c.edi = R32(c.esi + 0x4u);  // 0006965F mov edi, [esi+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00069662 movaps xmm1, [esp+0xB0]
    W32(c.esp + 0x74u, c.edi);  // 0006966A mov [esp+0x74], edi
    c.edi = R32(c.esi + 0x8u);  // 0006966E mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 00069671 mov esi, [esi+0x0C]
    W32(c.esp + 0x7Cu, c.esi);  // 00069674 mov [esp+0x7C], esi
    W32(c.esp + 0x78u, c.edi);  // 00069678 mov [esp+0x78], edi
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); c.xmm[6] = kernel::G<X86Xmm>(ea); }  // 0006967C movaps xmm6, [esp+0x70]
    c.esi = c.edx;  // 00069681 mov esi, edx
    c.edi = R32(c.esi);  // 00069683 mov edi, [esi]
    W32(c.esp + 0x90u, c.edi);  // 00069685 mov [esp+0x90], edi
    c.edi = R32(c.esi + 0x4u);  // 0006968C mov edi, [esi+0x04]
    W32(c.esp + 0x94u, c.edi);  // 0006968F mov [esp+0x94], edi
    c.edi = R32(c.esi + 0x8u);  // 00069696 mov edi, [esi+0x08]
    c.esi = R32(c.esi + 0xCu);  // 00069699 mov esi, [esi+0x0C]
    W32(c.esp + 0x9Cu, c.esi);  // 0006969C mov [esp+0x9C], esi
    c.esi = R32(c.eax);  // 000696A3 mov esi, [eax]
    W32(c.esp + 0x20u, c.esi);  // 000696A5 mov [esp+0x20], esi
    c.esi = R32(c.eax + 0x4u);  // 000696A9 mov esi, [eax+0x04]
    W32(c.esp + 0x24u, c.esi);  // 000696AC mov [esp+0x24], esi
    c.esi = R32(c.eax + 0x8u);  // 000696B0 mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000696B3 mov eax, [eax+0x0C]
    W32(c.esp + 0x2Cu, c.eax);  // 000696B6 mov [esp+0x2C], eax
    c.eax = R32(c.ecx);  // 000696BA mov eax, [ecx]
    W32(c.esp + 0xC0u, c.eax);  // 000696BC mov [esp+0xC0], eax
    c.eax = R32(c.ecx + 0x4u);  // 000696C3 mov eax, [ecx+0x04]
    c.xmm[2] = c.xmm[1];  // 000696C6 movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000696C9 shufps xmm2, xmm1, 0xAA
    W32(c.esp + 0xC4u, c.eax);  // 000696CD mov [esp+0xC4], eax
    c.eax = R32(c.ecx + 0x8u);  // 000696D4 mov eax, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000696D7 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x98u, c.edi);  // 000696DA mov [esp+0x98], edi
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 000696E1 movaps xmm5, [esp+0x90]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 000696E9 mulps xmm5, xmm2
    c.xmm[2] = c.xmm[1];  // 000696EC movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000696EF shufps xmm2, xmm1, 0x55
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 000696F3 mulps xmm6, xmm2
    c.xmm[2] = c.xmm[1];  // 000696F6 movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 000696F9 shufps xmm2, xmm1, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000696FD movaps xmm1, [esp+0x50]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 00069702 mulps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00069705 movaps xmm2, [esp+0x30]
    W32(c.esp + 0xC8u, c.eax);  // 0006970A mov [esp+0xC8], eax
    c.eax = R32(c.edx);  // 00069711 mov eax, [edx]
    W32(c.esp + 0xCCu, c.ecx);  // 00069713 mov [esp+0xCC], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0006971A mov ecx, [edx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0xC0u); c.xmm[7] = kernel::G<X86Xmm>(ea); }  // 0006971D movaps xmm7, [esp+0xC0]
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00069725 addps xmm1, xmm6
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00069728 addps xmm1, xmm5
    W32(c.esp + 0x120u, c.eax);  // 0006972B mov [esp+0x120], eax
    c.eax = R32(c.edx + 0x8u);  // 00069732 mov eax, [edx+0x08]
    W32(c.esp + 0x124u, c.ecx);  // 00069735 mov [esp+0x124], ecx
    c.ecx = R32(c.edx + 0xCu);  // 0006973C mov ecx, [edx+0x0C]
    c.xmm[5] = c.xmm[2];  // 0006973F movaps xmm5, xmm2
    { X86Xmm a = c.xmm[5], b = c.xmm[2]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[2]; }  // 00069742 shufps xmm5, xmm2, 0xAA
    W32(c.esp + 0x128u, c.eax);  // 00069746 mov [esp+0x128], eax
    W32(c.esp + 0x12Cu, c.ecx);  // 0006974D mov [esp+0x12C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x120u); c.xmm[6] = kernel::G<X86Xmm>(ea); }  // 00069754 movaps xmm6, [esp+0x120]
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 0006975C mulps xmm6, xmm5
    c.xmm[5] = c.xmm[2];  // 0006975F movaps xmm5, xmm2
    { X86Xmm a = c.xmm[5], b = c.xmm[2]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 00069762 shufps xmm5, xmm2, 0x55
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = a * b; } }  // 00069766 mulps xmm7, xmm5
    c.xmm[5] = c.xmm[2];  // 00069769 movaps xmm5, xmm2
    { X86Xmm a = c.xmm[5], b = c.xmm[2]; c.xmm[5].u[0] = a.u[0]; c.xmm[5].u[1] = a.u[0]; c.xmm[5].u[2] = b.u[0]; c.xmm[5].u[3] = b.u[0]; }  // 0006976C shufps xmm5, xmm2, 0x00
    W32(c.esp + 0x28u, c.esi);  // 00069770 mov [esp+0x28], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00069774 movaps xmm2, [esp+0x20]
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00069779 mulps xmm2, xmm5
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 0006977C addps xmm2, xmm7
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 0006977F addps xmm2, xmm6
    c.xmm[5] = c.xmm[0];  // 00069782 movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[2]; }  // 00069785 shufps xmm5, xmm0, 0xAA
    c.xmm[6] = c.xmm[3];  // 00069789 movaps xmm6, xmm3
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 0006978C mulps xmm6, xmm5
    c.xmm[5] = c.xmm[0];  // 0006978F movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 00069792 shufps xmm5, xmm0, 0x55
    c.xmm[7] = c.xmm[4];  // 00069796 movaps xmm7, xmm4
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = a * b; } }  // 00069799 mulps xmm7, xmm5
    c.xmm[5] = c.xmm[0];  // 0006979C movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[0]; c.xmm[5].u[1] = a.u[0]; c.xmm[5].u[2] = b.u[0]; c.xmm[5].u[3] = b.u[0]; }  // 0006979F shufps xmm5, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x190u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000697A3 movaps xmm0, [esp+0x190]
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000697AB mulps xmm0, xmm5
    { X86Xmm v = c.xmm[7]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000697AE addps xmm0, xmm7
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000697B1 addps xmm0, xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000697B4 movaps [esp+0xA0], xmm0
    c.xmm[0] = c.xmm[1];  // 000697BC movaps xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[2]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[2]; c.xmm[0].u[3] = b.u[2]; }  // 000697BF shufps xmm0, xmm1, 0xAA
    c.xmm[5] = c.xmm[3];  // 000697C3 movaps xmm5, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 000697C6 mulps xmm5, xmm0
    c.xmm[0] = c.xmm[1];  // 000697C9 movaps xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 000697CC shufps xmm0, xmm1, 0x55
    c.xmm[6] = c.xmm[4];  // 000697D0 movaps xmm6, xmm4
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 000697D3 mulps xmm6, xmm0
    c.xmm[0] = c.xmm[1];  // 000697D6 movaps xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000697D9 shufps xmm0, xmm1, 0x00
    c.xmm[1] = c.xmm[0];  // 000697DD movaps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x190u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000697E0 movaps xmm0, [esp+0x190]
    c.xmm[7] = c.xmm[0];  // 000697E8 movaps xmm7, xmm0
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = a * b; } }  // 000697EB mulps xmm7, xmm1
    c.xmm[1] = c.xmm[2];  // 000697EE movaps xmm1, xmm2
    { X86Xmm a = c.xmm[1], b = c.xmm[2]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000697F1 shufps xmm1, xmm2, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000697F5 mulps xmm3, xmm1
    Push(c, 0x1B920u);  // 000697F8 push 0x1B920
    c.xmm[1] = c.xmm[2];  // 000697FD movaps xmm1, xmm2
    { X86Xmm a = c.xmm[1], b = c.xmm[2]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 00069800 shufps xmm1, xmm2, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 00069804 mulps xmm4, xmm1
    Push(c, 0x3u);  // 00069807 push 0x03
    c.xmm[1] = c.xmm[2];  // 00069809 movaps xmm1, xmm2
    { X86Xmm a = c.xmm[1], b = c.xmm[2]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0006980C shufps xmm1, xmm2, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00069810 mulps xmm0, xmm1
    Push(c, 0x10u);  // 00069813 push 0x10
    c.edx = c.esp + 0x15Cu;  // 00069815 lea edx, [esp+0x15C]
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = a + b; } }  // 0006981C addps xmm7, xmm6
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0006981F addps xmm0, xmm4
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[7].f[i], b = v.f[i]; (void)a; c.xmm[7].f[i] = a + b; } }  // 00069822 addps xmm7, xmm5
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00069825 addps xmm0, xmm3
    Push(c, c.edx);  // 00069828 push edx
    { uint32_t ea = (uint32_t)(c.esp + 0x110u); kernel::G<X86Xmm>(ea) = c.xmm[7]; }  // 00069829 movaps [esp+0x110], xmm7
    { uint32_t ea = (uint32_t)(c.esp + 0x90u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00069831 movaps [esp+0x90], xmm0
    CallAt(c, 0x00011240, 0x0006983E);  // 00069839 call 0x00011240
    c.edx = R32(c.esp + 0xA8u);  // 0006983E mov edx, [esp+0xA8]
    c.ecx = R32(c.esp + 0xA4u);  // 00069845 mov ecx, [esp+0xA4]
    c.eax = R32(c.esp + 0xA0u);  // 0006984C mov eax, [esp+0xA0]
    W32(c.esp + 0x158u, c.edx);  // 00069853 mov [esp+0x158], edx
    c.edx = R32(c.esp + 0x104u);  // 0006985A mov edx, [esp+0x104]
    W32(c.esp + 0x154u, c.ecx);  // 00069861 mov [esp+0x154], ecx
    c.ecx = R32(c.esp + 0x100u);  // 00069868 mov ecx, [esp+0x100]
    W32(c.esp + 0x150u, c.eax);  // 0006986F mov [esp+0x150], eax
    c.eax = R32(c.esp + 0xACu);  // 00069876 mov eax, [esp+0xAC]
    W32(c.esp + 0x164u, c.edx);  // 0006987D mov [esp+0x164], edx
    c.edx = R32(c.esp + 0x80u);  // 00069884 mov edx, [esp+0x80]
    W32(c.esp + 0x160u, c.ecx);  // 0006988B mov [esp+0x160], ecx
    c.ecx = R32(c.esp + 0x10Cu);  // 00069892 mov ecx, [esp+0x10C]
    W32(c.esp + 0x15Cu, c.eax);  // 00069899 mov [esp+0x15C], eax
    c.eax = R32(c.esp + 0x108u);  // 000698A0 mov eax, [esp+0x108]
    W32(c.esp + 0x170u, c.edx);  // 000698A7 mov [esp+0x170], edx
    c.edx = R32(c.esp + 0x8Cu);  // 000698AE mov edx, [esp+0x8C]
    W32(c.esp + 0x16Cu, c.ecx);  // 000698B5 mov [esp+0x16C], ecx
    c.ecx = R32(c.esp + 0x88u);  // 000698BC mov ecx, [esp+0x88]
    W32(c.esp + 0x168u, c.eax);  // 000698C3 mov [esp+0x168], eax
    c.eax = R32(c.esp + 0x84u);  // 000698CA mov eax, [esp+0x84]
    W32(c.esp + 0x17Cu, c.edx);  // 000698D1 mov [esp+0x17C], edx
    c.edx = R32(c.esp + 0xCu);  // 000698D8 mov edx, [esp+0x0C]
    W32(c.esp + 0x178u, c.ecx);  // 000698DC mov [esp+0x178], ecx
    W32(c.esp + 0x174u, c.eax);  // 000698E3 mov [esp+0x174], eax
    c.eax = R32(c.esp + 0x18u);  // 000698EA mov eax, [esp+0x18]
    c.ecx = 0xCu;  // 000698EE mov ecx, 0x0C
    c.esi = c.esp + 0x150u;  // 000698F3 lea esi, [esp+0x150]
    c.edi = c.edx;  // 000698FA mov edi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 000698FC rep movsd
    c.ecx = c.eax;  // 000698FE mov ecx, eax
    c.esi = R32(c.ecx);  // 00069900 mov esi, [ecx]
    W32(c.esp + 0xE0u, c.esi);  // 00069902 mov [esp+0xE0], esi
    c.esi = R32(c.ecx + 0x4u);  // 00069909 mov esi, [ecx+0x04]
    W32(c.esp + 0xE4u, c.esi);  // 0006990C mov [esp+0xE4], esi
    c.esi = R32(c.ecx + 0x8u);  // 00069913 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00069916 mov ecx, [ecx+0x0C]
    W32(c.esp + 0xECu, c.ecx);  // 00069919 mov [esp+0xEC], ecx
    c.ecx = c.eax + 0x10u;  // 00069920 lea ecx, [eax+0x10]
    W32(c.esp + 0xE8u, c.esi);  // 00069923 mov [esp+0xE8], esi
    c.esi = R32(c.ecx);  // 0006992A mov esi, [ecx]
    W32(c.esp + 0x60u, c.esi);  // 0006992C mov [esp+0x60], esi
    c.esi = R32(c.ecx + 0x4u);  // 00069930 mov esi, [ecx+0x04]
    W32(c.esp + 0x64u, c.esi);  // 00069933 mov [esp+0x64], esi
    c.esi = R32(c.ecx + 0x8u);  // 00069937 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0006993A mov ecx, [ecx+0x0C]
    W32(c.esp + 0x6Cu, c.ecx);  // 0006993D mov [esp+0x6C], ecx
    c.ecx = c.eax + 0x20u;  // 00069941 lea ecx, [eax+0x20]
    W32(c.esp + 0x68u, c.esi);  // 00069944 mov [esp+0x68], esi
    c.esi = R32(c.ecx);  // 00069948 mov esi, [ecx]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0006994A movaps xmm3, [esp+0x60]
    W32(c.esp + 0x140u, c.esi);  // 0006994F mov [esp+0x140], esi
    c.esi = R32(c.ecx + 0x4u);  // 00069956 mov esi, [ecx+0x04]
    c.eax = c.eax + 0x30u;  // 00069959 add eax, 0x30
    W32(c.esp + 0x144u, c.esi);  // 0006995C mov [esp+0x144], esi
    c.esi = R32(c.ecx + 0x8u);  // 00069963 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00069966 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x14Cu, c.ecx);  // 00069969 mov [esp+0x14C], ecx
    c.ecx = R32(c.eax);  // 00069970 mov ecx, [eax]
    { uint32_t ea = (uint32_t)(c.esp + 0x1A0u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 00069972 movaps xmm4, [esp+0x1A0]
    W32(c.esp + 0x40u, c.ecx);  // 0006997A mov [esp+0x40], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0006997E mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 00069981 mov [esp+0x44], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00069985 mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00069988 mov eax, [eax+0x0C]
    W32(c.esp + 0x48u, c.ecx);  // 0006998B mov [esp+0x48], ecx
    c.ecx = R32(c.esp + 0x14u);  // 0006998F mov ecx, [esp+0x14]
    { uint32_t ea = (uint32_t)(c.ecx + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00069993 movaps xmm0, [ecx+0x30]
    c.xmm[1] = c.xmm[0];  // 00069997 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0006999A shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x148u, c.esi);  // 0006999E mov [esp+0x148], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x140u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000699A5 movaps xmm2, [esp+0x140]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000699AD mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000699B0 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 000699B3 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000699B7 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 000699BA movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000699BD shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0xE0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000699C1 movaps xmm0, [esp+0xE0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000699C9 mulps xmm0, xmm1
    W32(c.esp + 0x4Cu, c.eax);  // 000699CC mov [esp+0x4C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000699D0 movaps xmm1, [esp+0x40]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000699D5 addps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 000699D8 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000699DB addps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x1B0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000699DE movaps xmm3, [esp+0x1B0]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000699E6 addps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 000699E9 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000699EC shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[3];  // 000699F0 movaps xmm2, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000699F3 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000699F6 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 000699F9 shufps xmm1, xmm0, 0x55
    c.xmm[5] = c.xmm[4];  // 000699FD movaps xmm5, xmm4
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a * b; } }  // 00069A00 mulps xmm5, xmm1
    c.xmm[1] = c.xmm[0];  // 00069A03 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00069A06 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x190u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00069A0A movaps xmm0, [esp+0x190]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00069A12 mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x1C0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00069A15 movaps xmm1, [esp+0x1C0]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00069A1D addps xmm1, xmm0
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00069A20 addps xmm1, xmm5
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00069A23 addps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.edx + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00069A26 movups [edx+0x30], xmm1
    c.edx = c.edx + 0x40u;  // 00069A2A add edx, 0x40
    W32(c.esp + 0xCu, c.edx);  // 00069A2D mov [esp+0x0C], edx
    c.edx = R32(c.ebp + 0x10u);  // 00069A31 mov edx, [ebp+0x10]
    c.eax = R32(c.edx + 0x8u);  // 00069A34 mov eax, [edx+0x08]
    c.ebx = c.ebx + 1u;  // 00069A37 inc ebx
    if (c.ebx < c.eax) goto loc_000694E2;  // 00069A3A jb 0x000694E2
    c.edi = Pop(c);  // 00069A40 pop edi
    c.esi = Pop(c);  // 00069A41 pop esi
    c.ebx = Pop(c);  // 00069A42 pop ebx
    c.esp = c.ebp;  // 00069A43 mov esp, ebp
    c.ebp = Pop(c);  // 00069A45 pop ebp
    return Ret(c);  // 00069A46 ret
loc_00069A47:
    c.edx = R32(c.ebp + 0x10u);  // 00069A47 mov edx, [ebp+0x10]
    c.eax = R32(c.edx + 0x8u);  // 00069A4A mov eax, [edx+0x08]
    c.ecx = 0u;  // 00069A4D xor ecx, ecx
    if (int32_t(c.eax) == 0) goto loc_00069AE8;  // 00069A51 jbe 0x00069AE8
    c.eax = R32(c.ebp + 0x8u);  // 00069A57 mov eax, [ebp+0x08]
    c.eax = c.eax + 0x20u;  // 00069A5A add eax, 0x20
    c.ecx = c.ecx;  // 00069A5D lea ecx, [ecx]
loc_00069A60:
    { uint32_t ea = (uint32_t)(0x7BDD70u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00069A60 movaps xmm0, [0x007BDD70]
    c.xmm[1] = c.xmm[0];  // 00069A67 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00069A6A shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(0x7BDD90u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00069A6E movaps xmm0, [0x007BDD90]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00069A75 mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFE0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00069A78 movups [eax-0x20], xmm0
    { uint32_t ea = (uint32_t)(0x7BDD70u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00069A7C movaps xmm0, [0x007BDD70]
    c.xmm[1] = c.xmm[0];  // 00069A83 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00069A86 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(0x7BDDA0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00069A8A movaps xmm0, [0x007BDDA0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00069A91 mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFF0u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00069A94 movups [eax-0x10], xmm0
    { uint32_t ea = (uint32_t)(0x7BDD70u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00069A98 movaps xmm0, [0x007BDD70]
    c.xmm[1] = c.xmm[0];  // 00069A9F movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00069AA2 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(0x7BDDB0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00069AA6 movaps xmm0, [0x007BDDB0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00069AAD mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00069AB0 movups [eax], xmm0
    c.edi = R32(0x7BDEC0u);  // 00069AB3 mov edi, [0x007BDEC0]
    c.esi = c.eax + 0x10u;  // 00069AB9 lea esi, [eax+0x10]
    W32(c.esi, c.edi);  // 00069ABC mov [esi], edi
    c.edi = R32(0x7BDEC4u);  // 00069ABE mov edi, [0x007BDEC4]
    W32(c.esi + 0x4u, c.edi);  // 00069AC4 mov [esi+0x04], edi
    c.edi = R32(0x7BDEC8u);  // 00069AC7 mov edi, [0x007BDEC8]
    W32(c.esi + 0x8u, c.edi);  // 00069ACD mov [esi+0x08], edi
    c.edi = R32(0x7BDECCu);  // 00069AD0 mov edi, [0x007BDECC]
    W32(c.esi + 0xCu, c.edi);  // 00069AD6 mov [esi+0x0C], edi
    c.esi = R32(c.edx + 0x8u);  // 00069AD9 mov esi, [edx+0x08]
    c.ecx = c.ecx + 1u;  // 00069ADC inc ecx
    c.eax = c.eax + 0x40u;  // 00069ADD add eax, 0x40
    if (c.ecx < c.esi) goto loc_00069A60;  // 00069AE2 jb 0x00069A60
loc_00069AE8:
    c.edi = Pop(c);  // 00069AE8 pop edi
    c.esi = Pop(c);  // 00069AE9 pop esi
    c.ebx = Pop(c);  // 00069AEA pop ebx
    c.esp = c.ebp;  // 00069AEB mov esp, ebp
    c.ebp = Pop(c);  // 00069AED pop ebp
    return Ret(c);  // 00069AEE ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00068F70) { decomp::exact::nglBuildBoneMatrixPalette(ctx); }

// ---- from a3_r10.cpp ----
// Small common, client, server and winding helpers in 0x2A0000-0x2F3FFF (batch r10),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r10.h, autotest.py) and in play where reached.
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
// DebugDraw_Shutdown (002B2E80): the debug draw queues' six arrays freed (Z_Free) and their state block (0x92BF60,
// 11 words) cleared
static void DebugDraw_Shutdown(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x92BF78u);  // 002B2E80 mov eax, [0x0092BF78]
    Push(c, c.esi);  // 002B2E85 push esi
    c.esi = 0u;  // 002B2E86 xor esi, esi
    if (c.eax != c.esi) {  // 002B2E8A jz 0x002B2E9B
        Push(c, c.eax);  // 002B2E8C push eax
        CallAt(c, 0x000428D0, 0x002B2E92);  // 002B2E8D call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002B2E92 add esp, 0x04
        W32(0x92BF78u, c.esi);  // 002B2E95 mov [0x0092BF78], esi
    }
    c.eax = R32(0x92BF7Cu);  // 002B2E9B mov eax, [0x0092BF7C]
    if (c.eax != c.esi) {  // 002B2EA2 jz 0x002B2EB3
        Push(c, c.eax);  // 002B2EA4 push eax
        CallAt(c, 0x000428D0, 0x002B2EAA);  // 002B2EA5 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002B2EAA add esp, 0x04
        W32(0x92BF7Cu, c.esi);  // 002B2EAD mov [0x0092BF7C], esi
    }
    c.eax = R32(0x92BF80u);  // 002B2EB3 mov eax, [0x0092BF80]
    if (c.eax != c.esi) {  // 002B2EBA jz 0x002B2ECB
        Push(c, c.eax);  // 002B2EBC push eax
        CallAt(c, 0x000428D0, 0x002B2EC2);  // 002B2EBD call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002B2EC2 add esp, 0x04
        W32(0x92BF80u, c.esi);  // 002B2EC5 mov [0x0092BF80], esi
    }
    c.eax = R32(0x92BF84u);  // 002B2ECB mov eax, [0x0092BF84]
    if (c.eax != c.esi) {  // 002B2ED2 jz 0x002B2EE3
        Push(c, c.eax);  // 002B2ED4 push eax
        CallAt(c, 0x000428D0, 0x002B2EDA);  // 002B2ED5 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002B2EDA add esp, 0x04
        W32(0x92BF84u, c.esi);  // 002B2EDD mov [0x0092BF84], esi
    }
    c.eax = R32(0x92BF68u);  // 002B2EE3 mov eax, [0x0092BF68]
    if (c.eax != c.esi) {  // 002B2EEA jz 0x002B2EFB
        Push(c, c.eax);  // 002B2EEC push eax
        CallAt(c, 0x000428D0, 0x002B2EF2);  // 002B2EED call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002B2EF2 add esp, 0x04
        W32(0x92BF68u, c.esi);  // 002B2EF5 mov [0x0092BF68], esi
    }
    c.eax = R32(0x92BF6Cu);  // 002B2EFB mov eax, [0x0092BF6C]
    ua = c.eax; ub = c.esi;
    c.esi = Pop(c);  // 002B2F02 pop esi
    if (ua != ub) {  // 002B2F03 jz 0x002B2F0E
        Push(c, c.eax);  // 002B2F05 push eax
        CallAt(c, 0x000428D0, 0x002B2F0B);  // 002B2F06 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002B2F0B add esp, 0x04
    }
    Push(c, c.edi);  // 002B2F0E push edi
    c.ecx = 0xBu;  // 002B2F0F mov ecx, 0x0B
    c.eax = 0u;  // 002B2F14 xor eax, eax
    c.edi = 0x92BF60u;  // 002B2F16 mov edi, 0x92BF60
    x86_rep_stos(c, kernel::g_base, 4);  // 002B2F1B rep stosd
    c.edi = Pop(c);  // 002B2F1D pop edi
    return Ret(c);  // 002B2F1E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B2E80) { decomp::exact::DebugDraw_Shutdown(ctx); }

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

}  // namespace
}  // namespace
namespace decomp::exact {
// SCR_EmptyUnused_2AB4F0 (002AB4F0)
static void SCR_EmptyUnused_2AB4F0(X86Context& c) {
    return Ret(c);  // 002AB4F0 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AB4F0) { decomp::exact::SCR_EmptyUnused_2AB4F0(ctx); }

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
// st(i) of the x87 stack
[[maybe_unused]] static inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// SP_props_skyportal (0024F9A0): the props_skyportal spawn function: the fov (default 90), fog color, fog near and
// fog far spawn keys read and formatted ("%.2f %.2f %.2f %.1f %i ...") into a config string (in: ECX)
static void SP_props_skyportal(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0024F9A0 push ebp
    c.ebp = c.esp;  // 0024F9A1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0024F9A3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x24u;  // 0024F9A6 sub esp, 0x24
    SetLow8(c.ecx, uint32_t(R8(0x98BC94u)));  // 0024F9A9 mov cl, byte ptr [0x0098BC94]
    Push(c, c.ebx);  // 0024F9AF push ebx
    c.eax = 0x1u;  // 0024F9B0 mov eax, 0x01
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    Push(c, c.esi);  // 0024F9B7 push esi
    Push(c, c.edi);  // 0024F9B8 push edi
    if ((ua & ub) == 0) {  // 0024F9B9 jnz 0x0024F9D8
        c.ecx = R32(0x98BC94u);  // 0024F9BB mov ecx, [0x0098BC94]
        c.ecx = c.ecx | c.eax;  // 0024F9C1 or ecx, eax
        c.edx = 0x83AF3Cu;  // 0024F9C3 mov edx, 0x83AF3C
        W32(0x98BC94u, c.ecx);  // 0024F9C8 mov [0x0098BC94], ecx
        CallAt(c, 0x00292FE0, 0x0024F9D3);  // 0024F9CE call 0x00292FE0
        W32(0x98BC90u, c.eax);  // 0024F9D3 mov [0x0098BC90], eax
    }
    c.edx = R32(0x98BC90u);  // 0024F9D8 mov edx, [0x0098BC90]
    c.eax = c.esp + 0x14u;  // 0024F9DE lea eax, [esp+0x14]
    Push(c, c.eax);  // 0024F9E2 push eax
    Push(c, 0x42B40000u);  // 0024F9E3 push 0x42B40000
    CallAt(c, 0x00249DA0, 0x0024F9ED);  // 0024F9E8 call 0x00249DA0
    c.xmm[0] = X86Xmm{};  // 0024F9ED xorps xmm0, xmm0
    c.ebx = R32(0x98BC94u);  // 0024F9F0 mov ebx, [0x0098BC94]
    c.esp = c.esp + 0x8u;  // 0024F9F6 add esp, 0x08
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0024F9FC movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0024FA02 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0024FA08 movss [esp+0x20], xmm0
    if ((ua & ub) == 0) {  // 0024FA0E jnz 0x0024FA28
        c.ebx = c.ebx | 0x2u;  // 0024FA10 or ebx, 0x02
        c.edx = 0x83AF30u;  // 0024FA13 mov edx, 0x83AF30
        W32(0x98BC94u, c.ebx);  // 0024FA18 mov [0x0098BC94], ebx
        CallAt(c, 0x00292FE0, 0x0024FA23);  // 0024FA1E call 0x00292FE0
        W32(0x98BC8Cu, c.eax);  // 0024FA23 mov [0x0098BC8C], eax
    }
    if (((c.ebx & 0xFF) & 0x4u) == 0) {  // 0024FA2B jnz 0x0024FA45
        c.ebx = c.ebx | 0x4u;  // 0024FA2D or ebx, 0x04
        c.edx = 0x83AF28u;  // 0024FA30 mov edx, 0x83AF28
        W32(0x98BC94u, c.ebx);  // 0024FA35 mov [0x0098BC94], ebx
        CallAt(c, 0x00292FE0, 0x0024FA40);  // 0024FA3B call 0x00292FE0
        W32(0x98BC88u, c.eax);  // 0024FA40 mov [0x0098BC88], eax
    }
    if (((c.ebx & 0xFF) & 0x8u) == 0) {  // 0024FA48 jnz 0x0024FA62
        c.ebx = c.ebx | 0x8u;  // 0024FA4A or ebx, 0x08
        c.edx = 0x83AF20u;  // 0024FA4D mov edx, 0x83AF20
        W32(0x98BC94u, c.ebx);  // 0024FA52 mov [0x0098BC94], ebx
        CallAt(c, 0x00292FE0, 0x0024FA5D);  // 0024FA58 call 0x00292FE0
        W32(0x98BC84u, c.eax);  // 0024FA5D mov [0x0098BC84], eax
    }
    c.eax = R32(0x98BC8Cu);  // 0024FA62 mov eax, [0x0098BC8C]
    c.ecx = c.esp + 0x24u;  // 0024FA67 lea ecx, [esp+0x24]
    c.edi = c.esp + 0x18u;  // 0024FA6B lea edi, [esp+0x18]
    CallAt(c, 0x00249CD0, 0x0024FA74);  // 0024FA6F call 0x00249CD0
    c.edx = R32(0x98BC88u);  // 0024FA74 mov edx, [0x0098BC88]
    Push(c, 0x0u);  // 0024FA7A push 0x00
    c.edi = c.esp + 0x14u;  // 0024FA7C lea edi, [esp+0x14]
    c.esi = c.eax;  // 0024FA80 mov esi, eax
    CallAt(c, 0x00249D40, 0x0024FA87);  // 0024FA82 call 0x00249D40
    c.edx = R32(0x98BC84u);  // 0024FA87 mov edx, [0x0098BC84]
    Push(c, 0x12Cu);  // 0024FA8D push 0x12C
    c.edi = c.esp + 0x14u;  // 0024FA92 lea edi, [esp+0x14]
    c.esi = c.esi + c.eax;  // 0024FA96 add esi, eax
    CallAt(c, 0x00249D40, 0x0024FA9D);  // 0024FA98 call 0x00249D40
    x87_push(c, double(F(c.esp + 0x34u)));  // 0024FA9D fld [esp+0x34]
    c.ecx = R32(c.esp + 0x14u);  // 0024FAA1 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x18u);  // 0024FAA5 mov edx, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 0024FAA9 add esp, 0x08
    Push(c, c.ecx);  // 0024FAAC push ecx
    Push(c, c.edx);  // 0024FAAD push edx
    c.esp = c.esp - 0x18u;  // 0024FAAE sub esp, 0x18
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0024FAB1 fstp [esp+0x10]
    c.esi = c.esi + c.eax;  // 0024FAB5 add esi, eax
    x87_push(c, double(F(c.esp + 0x48u)));  // 0024FAB7 fld [esp+0x48]
    c.eax = R32(c.ebp + 0x8u);  // 0024FABB mov eax, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0024FABE fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x44u)));  // 0024FAC2 fld [esp+0x44]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0024FAC6 fstp [esp]
    Push(c, c.esi);  // 0024FAC9 push esi
    x87_push(c, double(F(c.esp + 0x38u)));  // 0024FACA fld [esp+0x38]
    c.esp = c.esp - 0x20u;  // 0024FACE sub esp, 0x20
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0024FAD1 fstp [esp+0x18]
    x87_push(c, double(F(c.eax + 0x148u)));  // 0024FAD5 fld [eax+0x148]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0024FADB fstp [esp+0x10]
    x87_push(c, double(F(c.eax + 0x144u)));  // 0024FADF fld [eax+0x144]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0024FAE5 fstp [esp+0x08]
    x87_push(c, double(F(c.eax + 0x140u)));  // 0024FAE9 fld [eax+0x140]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0024FAEF fstp [esp]
    Push(c, 0x83AEF4u);  // 0024FAF2 push 0x83AEF4
    CallAt(c, 0x002A93D0, 0x0024FAFC);  // 0024FAF7 call 0x002A93D0
    Push(c, c.eax);  // 0024FAFC push eax
    Push(c, 0xAu);  // 0024FAFD push 0x0A
    CallAt(c, 0x002BFD80, 0x0024FB04);  // 0024FAFF call 0x002BFD80
    c.esp = c.esp + 0x50u;  // 0024FB04 add esp, 0x50
    c.edi = Pop(c);  // 0024FB07 pop edi
    c.esi = Pop(c);  // 0024FB08 pop esi
    c.ebx = Pop(c);  // 0024FB09 pop ebx
    c.esp = c.ebp;  // 0024FB0A mov esp, ebp
    c.ebp = Pop(c);  // 0024FB0C pop ebp
    return Ret(c);  // 0024FB0D ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0024F9A0) { decomp::exact::SP_props_skyportal(ctx); }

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

}  // namespace
}  // namespace
namespace decomp::exact {
// Netchan_ProcessThunk (002B2E40): a jump to Netchan_Process
static void Netchan_ProcessThunk(X86Context& c) {
    return Jump(c, 0x002B13B0);  // 002B2E40 jmp 0x002B13B0
}
}  // namespace decomp::exact
DECOMP_FUNC(002B2E40) { decomp::exact::Netchan_ProcessThunk(ctx); }
namespace decomp::exact {
// Netchan_SendByte3 (002B2E50): the byte 3 appended to the message (eax) and the message sent (Netchan_Transmit) on
// the argument's channel (in: EAX)
static void Netchan_SendByte3(X86Context& c) {
    c.ecx = R32(c.eax + 0x4u);  // 002B2E50 mov ecx, [eax+0x04]
    c.edx = R32(c.eax + 0xCu);  // 002B2E53 mov edx, [eax+0x0C]
    W8(c.ecx + c.edx * 1, uint8_t(0x3u));  // 002B2E56 mov byte ptr [ecx+edx*1], 0x03
    c.ecx = R32(c.eax + 0xCu);  // 002B2E5A mov ecx, [eax+0x0C]
    c.ecx = c.ecx + 1u;  // 002B2E5D inc ecx
    W32(c.eax + 0xCu, c.ecx);  // 002B2E5E mov [eax+0x0C], ecx
    c.eax = R32(c.eax + 0x4u);  // 002B2E61 mov eax, [eax+0x04]
    Push(c, c.eax);  // 002B2E64 push eax
    c.eax = R32(c.esp + 0x8u);  // 002B2E65 mov eax, [esp+0x08]
    Push(c, c.ecx);  // 002B2E69 push ecx
    CallAt(c, 0x002B1480, 0x002B2E6F);  // 002B2E6A call 0x002B1480
    c.esp = c.esp + 0x8u;  // 002B2E6F add esp, 0x08
    return Ret(c);  // 002B2E72 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B2E50) { decomp::exact::Netchan_SendByte3(ctx); }

// ---- a3 round 1 ----
// Agent 3, round 1: small functions of 0x1E0000 and above: the at-exit frees of the debug draw buffers.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r1.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// AtExit_FreeAligned_984ce0 (00379BD0): at exit: the debug line buffer 0x984CE0 freed (Mem_AlignedFree) and cleared
void AtExit_FreeAligned_984ce0(X86Context& c) {
    c.eax = R32(0x984CE0u);  // 00379BD0 mov eax, [0x00984CE0]
    if (c.eax != 0) {  // 00379BD7 jz 0x00379BEC
        Push(c, c.eax);  // 00379BD9 push eax
        CallAt(c, 0x000939B0, 0x00379BDF);  // 00379BDA call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00379BDF add esp, 0x04
        W32(0x984CE0u, 0x0u);  // 00379BE2 mov dword ptr [0x00984CE0], 0x00
    }
    return Ret(c);  // 00379BEC ret
}

// AtExit_FreeAligned_97a8b0 (00379BF0): at exit: the debug triangle buffer 0x97A8B0 freed (Mem_AlignedFree) and cleared
void AtExit_FreeAligned_97a8b0(X86Context& c) {
    c.eax = R32(0x97A8B0u);  // 00379BF0 mov eax, [0x0097A8B0]
    if (c.eax != 0) {  // 00379BF7 jz 0x00379C0C
        Push(c, c.eax);  // 00379BF9 push eax
        CallAt(c, 0x000939B0, 0x00379BFF);  // 00379BFA call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00379BFF add esp, 0x04
        W32(0x97A8B0u, 0x0u);  // 00379C02 mov dword ptr [0x0097A8B0], 0x00
    }
    return Ret(c);  // 00379C0C ret
}
}  // namespace decomp

DECOMP_FUNC(00379BD0) { decomp::AtExit_FreeAligned_984ce0(ctx); }
DECOMP_FUNC(00379BF0) { decomp::AtExit_FreeAligned_97a8b0(ctx); }

// ---- a1 round 9 ----
// Agent 1, round 9: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// nglDebugDrawSphereMesh (0006CB80): a debug sphere queued: a node mask made on the scene arena and the sphere mesh added with the given matrix and colour
void nglDebugDrawSphereMesh(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0006CB80 push ebp
    c.ebp = c.esp;  // 0006CB81 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0006CB83 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x3Cu;  // 0006CB86 sub esp, 0x3C
    c.eax = R32(0x9025A8u);  // 0006CB89 mov eax, [0x009025A8]
    c.ecx = R32(0x902904u);  // 0006CB8E mov ecx, [0x00902904]
    c.eax = c.eax + 0x7u;  // 0006CB94 add eax, 0x07
    c.eax = c.eax & 0xFFFFFFF8u;  // 0006CB97 and eax, 0xFFFFFFF8
    c.edx = c.eax + c.ecx * 4 + 0x8u;  // 0006CB9A lea edx, [eax+ecx*4+0x08]
    W32(c.esp + 0x8u, c.eax);  // 0006CB9E mov [esp+0x08], eax
    W32(0x9025A8u, c.edx);  // 0006CBA2 mov [0x009025A8], edx
    W32(c.eax, 0x0u);  // 0006CBA8 mov dword ptr [eax], 0x00
    W32(c.eax + 0x4u, 0x0u);  // 0006CBAE mov dword ptr [eax+0x04], 0x00
    c.eax = R32(0x9025A8u);  // 0006CBB5 mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 0006CBBA add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 0006CBBD and eax, 0xFFFFFFF0
    ua = c.eax;
    c.ecx = c.eax + 0x10u;  // 0006CBC0 lea ecx, [eax+0x10]
    Push(c, c.edi);  // 0006CBC3 push edi
    W32(0x9025A8u, c.ecx);  // 0006CBC4 mov [0x009025A8], ecx
    if (ua != 0) {  // 0006CBCA jz 0x0006CBDB
        c.edx = R32(c.ebp + 0x10u);  // 0006CBCC mov edx, [ebp+0x10]
        Push(c, c.edx);  // 0006CBCF push edx
        Push(c, c.eax);  // 0006CBD0 push eax
        CallAt(c, 0x0006E780, 0x0006CBD6);  // 0006CBD1 call 0x0006E780
        c.esp = c.esp + 0x8u;  // 0006CBD6 add esp, 0x08
        goto loc_0006CBDD;  // 0006CBD9 jmp 0x0006CBDD
    }
    c.eax = 0u;  // 0006CBDB xor eax, eax
loc_0006CBDD:
    c.ecx = R32(0x902908u);  // 0006CBDD mov ecx, [0x00902908]
    c.edx = c.ecx;  // 0006CBE3 mov edx, ecx
    c.edi = 0x1u;  // 0006CBE5 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 0006CBEA shl edi, cl
    c.ecx = R32(c.esp + 0xCu);  // 0006CBEC mov ecx, [esp+0x0C]
    W32(c.ecx, R32(c.ecx) | c.edi);  // 0006CBF0 or [ecx], edi
    c.ecx = R32(c.esp + 0xCu);  // 0006CBF2 mov ecx, [esp+0x0C]
    c.edi = R32(c.ecx + 0x4u);  // 0006CBF6 mov edi, [ecx+0x04]
    W32(c.ecx + 0x4u, c.edi);  // 0006CBF9 mov [ecx+0x04], edi
    c.ecx = R32(c.esp + 0xCu);  // 0006CBFC mov ecx, [esp+0x0C]
    W32(c.ecx + c.edx * 4 + 0x8u, c.eax);  // 0006CC00 mov [ecx+edx*4+0x08], eax
    c.edx = R32(c.ebp + 0xCu);  // 0006CC04 mov edx, [ebp+0x0C]
    c.eax = R32(c.edx);  // 0006CC07 mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 0006CC09 mov ecx, [edx+0x04]
    W32(c.esp + 0x20u, c.eax);  // 0006CC0C mov [esp+0x20], eax
    c.eax = R32(c.edx + 0x8u);  // 0006CC10 mov eax, [edx+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 0006CC13 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0xCu);  // 0006CC17 mov ecx, [edx+0x0C]
    c.edx = c.esp + 0xCu;  // 0006CC1A lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0006CC1E push edx
    c.edx = R32(0x902C98u);  // 0006CC1F mov edx, [0x00902C98]
    W32(c.esp + 0x2Cu, c.eax);  // 0006CC25 mov [esp+0x2C], eax
    c.eax = c.esp + 0x14u;  // 0006CC29 lea eax, [esp+0x14]
    W32(c.esp + 0x30u, c.ecx);  // 0006CC2D mov [esp+0x30], ecx
    c.ecx = R32(c.ebp + 0x8u);  // 0006CC31 mov ecx, [ebp+0x08]
    Push(c, c.eax);  // 0006CC34 push eax
    Push(c, c.ecx);  // 0006CC35 push ecx
    Push(c, c.edx);  // 0006CC36 push edx
    W32(c.esp + 0x20u, 0x2u);  // 0006CC37 mov dword ptr [esp+0x20], 0x02
    CallAt(c, 0x00068850, 0x0006CC44);  // 0006CC3F call 0x00068850
    c.esp = c.esp + 0x10u;  // 0006CC44 add esp, 0x10
    c.edi = Pop(c);  // 0006CC47 pop edi
    c.esp = c.ebp;  // 0006CC48 mov esp, ebp
    c.ebp = Pop(c);  // 0006CC4A pop ebp
    return Ret(c);  // 0006CC4B ret
}

// nglDebugDrawPyramidMesh (0006CD30): a debug pyramid queued: a node mask made on the scene arena and the pyramid mesh added with the given matrix and colour
void nglDebugDrawPyramidMesh(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0006CD30 push ebp
    c.ebp = c.esp;  // 0006CD31 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0006CD33 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x3Cu;  // 0006CD36 sub esp, 0x3C
    c.eax = R32(0x9025A8u);  // 0006CD39 mov eax, [0x009025A8]
    c.ecx = R32(0x902904u);  // 0006CD3E mov ecx, [0x00902904]
    c.eax = c.eax + 0x7u;  // 0006CD44 add eax, 0x07
    c.eax = c.eax & 0xFFFFFFF8u;  // 0006CD47 and eax, 0xFFFFFFF8
    c.edx = c.eax + c.ecx * 4 + 0x8u;  // 0006CD4A lea edx, [eax+ecx*4+0x08]
    W32(c.esp + 0x8u, c.eax);  // 0006CD4E mov [esp+0x08], eax
    W32(0x9025A8u, c.edx);  // 0006CD52 mov [0x009025A8], edx
    W32(c.eax, 0x0u);  // 0006CD58 mov dword ptr [eax], 0x00
    W32(c.eax + 0x4u, 0x0u);  // 0006CD5E mov dword ptr [eax+0x04], 0x00
    c.eax = R32(0x9025A8u);  // 0006CD65 mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 0006CD6A add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 0006CD6D and eax, 0xFFFFFFF0
    ua = c.eax;
    c.ecx = c.eax + 0x10u;  // 0006CD70 lea ecx, [eax+0x10]
    Push(c, c.edi);  // 0006CD73 push edi
    W32(0x9025A8u, c.ecx);  // 0006CD74 mov [0x009025A8], ecx
    if (ua != 0) {  // 0006CD7A jz 0x0006CD8B
        c.edx = R32(c.ebp + 0x10u);  // 0006CD7C mov edx, [ebp+0x10]
        Push(c, c.edx);  // 0006CD7F push edx
        Push(c, c.eax);  // 0006CD80 push eax
        CallAt(c, 0x0006E780, 0x0006CD86);  // 0006CD81 call 0x0006E780
        c.esp = c.esp + 0x8u;  // 0006CD86 add esp, 0x08
        goto loc_0006CD8D;  // 0006CD89 jmp 0x0006CD8D
    }
    c.eax = 0u;  // 0006CD8B xor eax, eax
loc_0006CD8D:
    c.ecx = R32(0x902908u);  // 0006CD8D mov ecx, [0x00902908]
    c.edx = c.ecx;  // 0006CD93 mov edx, ecx
    c.edi = 0x1u;  // 0006CD95 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 0006CD9A shl edi, cl
    c.ecx = R32(c.esp + 0xCu);  // 0006CD9C mov ecx, [esp+0x0C]
    W32(c.ecx, R32(c.ecx) | c.edi);  // 0006CDA0 or [ecx], edi
    c.ecx = R32(c.esp + 0xCu);  // 0006CDA2 mov ecx, [esp+0x0C]
    c.edi = R32(c.ecx + 0x4u);  // 0006CDA6 mov edi, [ecx+0x04]
    W32(c.ecx + 0x4u, c.edi);  // 0006CDA9 mov [ecx+0x04], edi
    c.ecx = R32(c.esp + 0xCu);  // 0006CDAC mov ecx, [esp+0x0C]
    W32(c.ecx + c.edx * 4 + 0x8u, c.eax);  // 0006CDB0 mov [ecx+edx*4+0x08], eax
    c.edx = R32(c.ebp + 0xCu);  // 0006CDB4 mov edx, [ebp+0x0C]
    c.eax = R32(c.edx);  // 0006CDB7 mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 0006CDB9 mov ecx, [edx+0x04]
    W32(c.esp + 0x20u, c.eax);  // 0006CDBC mov [esp+0x20], eax
    c.eax = R32(c.edx + 0x8u);  // 0006CDC0 mov eax, [edx+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 0006CDC3 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0xCu);  // 0006CDC7 mov ecx, [edx+0x0C]
    c.edx = c.esp + 0xCu;  // 0006CDCA lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0006CDCE push edx
    c.edx = R32(0x902C9Cu);  // 0006CDCF mov edx, [0x00902C9C]
    W32(c.esp + 0x2Cu, c.eax);  // 0006CDD5 mov [esp+0x2C], eax
    c.eax = c.esp + 0x14u;  // 0006CDD9 lea eax, [esp+0x14]
    W32(c.esp + 0x30u, c.ecx);  // 0006CDDD mov [esp+0x30], ecx
    c.ecx = R32(c.ebp + 0x8u);  // 0006CDE1 mov ecx, [ebp+0x08]
    Push(c, c.eax);  // 0006CDE4 push eax
    Push(c, c.ecx);  // 0006CDE5 push ecx
    Push(c, c.edx);  // 0006CDE6 push edx
    W32(c.esp + 0x20u, 0x2u);  // 0006CDE7 mov dword ptr [esp+0x20], 0x02
    CallAt(c, 0x00068850, 0x0006CDF4);  // 0006CDEF call 0x00068850
    c.esp = c.esp + 0x10u;  // 0006CDF4 add esp, 0x10
    c.edi = Pop(c);  // 0006CDF7 pop edi
    c.esp = c.ebp;  // 0006CDF8 mov esp, ebp
    c.ebp = Pop(c);  // 0006CDFA pop ebp
    return Ret(c);  // 0006CDFB ret
}

// nglDebugDrawAxes (0006D240): a matrix's three axes drawn as debug lines from its origin, each scaled by the length and given its own colour
void nglDebugDrawAxes(X86Context& c) {
    Push(c, c.ebp);  // 0006D240 push ebp
    c.ebp = c.esp;  // 0006D241 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0006D243 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 0006D246 sub esp, 0x28
    LoadSS(c, 0, R32(c.ebp + 0xCu));  // 0006D249 movss xmm0, dword ptr [ebp+0x0C]
    Push(c, c.esi);  // 0006D24E push esi
    Push(c, c.edi);  // 0006D24F push edi
    c.edi = R32(c.ebp + 0x8u);  // 0006D250 mov edi, [ebp+0x08]
    c.eax = c.edi;  // 0006D253 mov eax, edi
    c.ecx = R32(c.eax);  // 0006D255 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0006D257 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0006D25A mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0006D25E mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 0006D261 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 0006D265 mov edx, [eax+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 0006D268 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 0006D26C mov [esp+0x1C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0006D270 movaps xmm1, [esp+0x10]
    c.esi = c.edi + 0x30u;  // 0006D275 lea esi, [edi+0x30]
    c.eax = c.esi;  // 0006D278 mov eax, esi
    c.ecx = R32(c.eax);  // 0006D27A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0006D27C mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0006D27F mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0006D283 mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 0006D286 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 0006D28A mov edx, [eax+0x0C]
    c.eax = R32(c.ebp + 0x10u);  // 0006D28D mov eax, [ebp+0x10]
    W32(c.esp + 0x18u, c.ecx);  // 0006D290 mov [esp+0x18], ecx
    Push(c, 0x1u);  // 0006D294 push 0x01
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0006D296 shufps xmm0, xmm0, 0x00
    Push(c, c.eax);  // 0006D29A push eax
    c.ecx = c.esp + 0x18u;  // 0006D29B lea ecx, [esp+0x18]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0006D29F movaps [esp+0x28], xmm0
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0006D2A4 mulps xmm1, xmm0
    W32(c.esp + 0x24u, c.edx);  // 0006D2A7 mov [esp+0x24], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006D2AB movaps xmm0, [esp+0x18]
    Push(c, c.ecx);  // 0006D2B0 push ecx
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0006D2B1 addps xmm0, xmm1
    Push(c, c.esi);  // 0006D2B4 push esi
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0006D2B5 movaps [esp+0x20], xmm0
    CallAt(c, 0x0006CE00, 0x0006D2BF);  // 0006D2BA call 0x0006CE00
    c.edx = c.edi + 0x10u;  // 0006D2BF lea edx, [edi+0x10]
    c.eax = R32(c.edx);  // 0006D2C2 mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 0006D2C4 mov ecx, [edx+0x04]
    W32(c.esp + 0x20u, c.eax);  // 0006D2C7 mov [esp+0x20], eax
    c.eax = R32(c.edx + 0x8u);  // 0006D2CB mov eax, [edx+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 0006D2CE mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0xCu);  // 0006D2D2 mov ecx, [edx+0x0C]
    W32(c.esp + 0x28u, c.eax);  // 0006D2D5 mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.ecx);  // 0006D2D9 mov [esp+0x2C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006D2DD movaps xmm0, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0006D2E2 mulps xmm0, [esp+0x30]
    c.edx = c.esi;  // 0006D2E7 mov edx, esi
    c.eax = R32(c.edx);  // 0006D2E9 mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 0006D2EB mov ecx, [edx+0x04]
    W32(c.esp + 0x20u, c.eax);  // 0006D2EE mov [esp+0x20], eax
    c.eax = R32(c.edx + 0x8u);  // 0006D2F2 mov eax, [edx+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 0006D2F5 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0xCu);  // 0006D2F9 mov ecx, [edx+0x0C]
    c.edx = R32(c.ebp + 0x14u);  // 0006D2FC mov edx, [ebp+0x14]
    W32(c.esp + 0x28u, c.eax);  // 0006D2FF mov [esp+0x28], eax
    Push(c, 0x1u);  // 0006D303 push 0x01
    Push(c, c.edx);  // 0006D305 push edx
    c.eax = c.esp + 0x28u;  // 0006D306 lea eax, [esp+0x28]
    W32(c.esp + 0x34u, c.ecx);  // 0006D30A mov [esp+0x34], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0006D30E movaps xmm1, [esp+0x28]
    Push(c, c.eax);  // 0006D313 push eax
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0006D314 addps xmm1, xmm0
    Push(c, c.esi);  // 0006D317 push esi
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0006D318 movaps [esp+0x30], xmm1
    CallAt(c, 0x0006CE00, 0x0006D322);  // 0006D31D call 0x0006CE00
    c.edi = c.edi + 0x20u;  // 0006D322 add edi, 0x20
    c.ecx = R32(c.edi);  // 0006D325 mov ecx, [edi]
    c.edx = R32(c.edi + 0x4u);  // 0006D327 mov edx, [edi+0x04]
    c.eax = R32(c.edi + 0x8u);  // 0006D32A mov eax, [edi+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 0006D32D mov [esp+0x30], ecx
    c.ecx = R32(c.edi + 0xCu);  // 0006D331 mov ecx, [edi+0x0C]
    W32(c.esp + 0x34u, c.edx);  // 0006D334 mov [esp+0x34], edx
    W32(c.esp + 0x38u, c.eax);  // 0006D338 mov [esp+0x38], eax
    c.edx = c.esi;  // 0006D33C mov edx, esi
    c.eax = R32(c.edx);  // 0006D33E mov eax, [edx]
    W32(c.esp + 0x3Cu, c.ecx);  // 0006D340 mov [esp+0x3C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006D344 movaps xmm0, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); X86Xmm v = kernel::G<X86Xmm>(ea); for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0006D349 mulps xmm0, [esp+0x40]
    W32(c.esp + 0x30u, c.eax);  // 0006D34E mov [esp+0x30], eax
    c.ecx = R32(c.edx + 0x4u);  // 0006D352 mov ecx, [edx+0x04]
    c.eax = R32(c.edx + 0x8u);  // 0006D355 mov eax, [edx+0x08]
    W32(c.esp + 0x34u, c.ecx);  // 0006D358 mov [esp+0x34], ecx
    c.ecx = R32(c.edx + 0xCu);  // 0006D35C mov ecx, [edx+0x0C]
    c.edx = R32(c.ebp + 0x18u);  // 0006D35F mov edx, [ebp+0x18]
    Push(c, 0x1u);  // 0006D362 push 0x01
    W32(c.esp + 0x3Cu, c.eax);  // 0006D364 mov [esp+0x3C], eax
    Push(c, c.edx);  // 0006D368 push edx
    c.eax = c.esp + 0x48u;  // 0006D369 lea eax, [esp+0x48]
    W32(c.esp + 0x44u, c.ecx);  // 0006D36D mov [esp+0x44], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0006D371 movaps xmm1, [esp+0x38]
    Push(c, c.eax);  // 0006D376 push eax
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0006D377 addps xmm1, xmm0
    Push(c, c.esi);  // 0006D37A push esi
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0006D37B movaps [esp+0x50], xmm1
    CallAt(c, 0x0006CE00, 0x0006D385);  // 0006D380 call 0x0006CE00
    c.esp = c.esp + 0x30u;  // 0006D385 add esp, 0x30
    c.edi = Pop(c);  // 0006D388 pop edi
    c.esi = Pop(c);  // 0006D389 pop esi
    c.esp = c.ebp;  // 0006D38A mov esp, ebp
    c.ebp = Pop(c);  // 0006D38C pop ebp
    return Ret(c);  // 0006D38D ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(0006CB80) { decomp::nglDebugDrawSphereMesh(ctx); }
DECOMP_FUNC(0006CD30) { decomp::nglDebugDrawPyramidMesh(ctx); }
DECOMP_FUNC(0006D240) { decomp::nglDebugDrawAxes(ctx); }

// ---- a3 round 11 ----
// Agent 3, round 11: ngl renderer functions: frames, scenes, fonts, text, meshes, skip lists, textures and debug draws.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n11.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
inline uint32_t LahfOf_a3r11(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity_a3r11(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return (v & 1) == 0;
}
}  // namespace

// nglDebugDrawLine (0006CE00): draws a debug line as a box with an arrow head
void nglDebugDrawLine(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 0006CE00 push ebp
    c.ebp = c.esp;  // 0006CE01 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0006CE03 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x84u;  // 0006CE06 sub esp, 0x84
    c.ecx = R32(c.ebp + 0x8u);  // 0006CE0C mov ecx, [ebp+0x08]
    c.eax = R32(c.ebp + 0xCu);  // 0006CE0F mov eax, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006CE12 movaps xmm0, [ecx]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0006CE15 movaps xmm1, [eax]
    { uint32_t ea = (uint32_t)(0x7BE580u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 0006CE18 movaps xmm4, [0x007BE580]
    { uint32_t ea = (uint32_t)(0x7BE590u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 0006CE1F movaps xmm5, [0x007BE590]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 0006CE26 subps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 0006CE29 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0006CE2C mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 0006CE2F movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 0006CE32 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 0006CE35 shufps xmm2, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 0006CE39 shufps xmm3, xmm0, 0x55
    Push(c, c.ebx);  // 0006CE3D push ebx
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0006CE3E addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0006CE42 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(0x7BE5A0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0006CE46 movaps xmm2, [0x007BE5A0]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    Push(c, c.esi);  // 0006CE50 push esi
    Push(c, c.edi);  // 0006CE51 push edi
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0006CE52 movaps [esp+0x20], xmm0
    if (!((fa < fb || fa > fb))) {  // 0006CE57 jnz 0x0006CE7B
        c.edx = R32(c.esp + 0x20u);  // 0006CE59 mov edx, [esp+0x20]
        c.eax = R32(c.esp + 0x24u);  // 0006CE5D mov eax, [esp+0x24]
        W32(c.esp + 0x10u, c.edx);  // 0006CE61 mov [esp+0x10], edx
        c.edx = R32(c.esp + 0x28u);  // 0006CE65 mov edx, [esp+0x28]
        W32(c.esp + 0x14u, c.eax);  // 0006CE69 mov [esp+0x14], eax
        c.eax = R32(c.esp + 0x2Cu);  // 0006CE6D mov eax, [esp+0x2C]
        W32(c.esp + 0x18u, c.edx);  // 0006CE71 mov [esp+0x18], edx
        W32(c.esp + 0x1Cu, c.eax);  // 0006CE75 mov [esp+0x1C], eax
        goto loc_0006CEAE;  // 0006CE79 jmp 0x0006CEAE
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0006CE7B movaps [esp+0x40], xmm0
    { float a = c.xmm[2].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[2].f[0] = 1.0f / std::sqrt(b); }  // 0006CE80 rsqrtss xmm2, xmm0
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 0006CE84 movss [esp+0x40], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0006CE8A movaps xmm2, [esp+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 0006CE8F mulss xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 0006CE93 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 0006CE96 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[4];  // 0006CE9A movaps xmm2, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 0006CE9D subss xmm2, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0006CEA1 mulss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[5].f[0];  // 0006CEA5 mulss xmm2, xmm5
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0006CEA9 movaps [esp+0x10], xmm2
loc_0006CEAE:
    LoadSS(c, 0, R32(0x83EB4Cu));  // 0006CEAE movss xmm0, dword ptr [0x0083EB4C]
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) goto loc_0006D1F4;  // 0006CEBB jnbe 0x0006D1F4
    c.xmm[0] = c.xmm[1];  // 0006CEC1 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0006CEC4 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 0006CEC7 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 0006CECA movaps xmm3, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 0006CECD shufps xmm2, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 0006CED1 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0006CED5 addss xmm0, xmm3
    { uint32_t ea = (uint32_t)(0x7BE540u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0006CED9 movaps xmm3, [0x007BE540]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0006CEE0 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0006CEE4 movaps [esp+0x40], xmm0
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 0006CEE9 movss xmm2, dword ptr [esp+0x40]
    SetHigh8(c.eax, LahfOf_a3r11(c.xmm[2].f[0], F(0x83EAFCu)));  // 0006CEF6 lahf
    if (EvenParity_a3r11(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0006CEFA jnp 0x0006CF3B
        c.xmm[2] = c.xmm[3];  // 0006CEFC movaps xmm2, xmm3
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = ~a & b; } }  // 0006CEFF andnps xmm2, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0006CF02 movaps [esp+0x40], xmm2
        { float a = c.xmm[0].f[0], b = c.xmm[2].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 0006CF07 rsqrtss xmm0, xmm2
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0006CF0B movss [esp+0x40], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006CF11 movaps xmm0, [esp+0x40]
        c.xmm[6] = c.xmm[0];  // 0006CF16 movaps xmm6, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[0].f[0];  // 0006CF19 mulss xmm6, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[2].f[0];  // 0006CF1D mulss xmm6, xmm2
        c.xmm[2] = c.xmm[4];  // 0006CF21 movaps xmm2, xmm4
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[6].f[0];  // 0006CF24 subss xmm2, xmm6
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 0006CF28 mulss xmm2, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[5].f[0];  // 0006CF2C mulss xmm2, xmm5
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0006CF30 movaps [esp+0x40], xmm2
        c.eax = c.esp + 0x40u;  // 0006CF35 lea eax, [esp+0x40]
        goto loc_0006CF40;  // 0006CF39 jmp 0x0006CF40
    }
    c.eax = 0x7BE5C0u;  // 0006CF3B mov eax, 0x7BE5C0
loc_0006CF40:
    c.edx = R32(c.eax);  // 0006CF40 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 0006CF42 mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x4u);  // 0006CF46 mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0006CF49 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 0006CF4D mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0006CF50 mov eax, [eax+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 0006CF53 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 0006CF57 mov [esp+0x2C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006CF5B movaps xmm0, [esp+0x20]
    c.xmm[2] = c.xmm[0];  // 0006CF60 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 0006CF63 shufps xmm2, xmm0, 0x00
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0006CF67 mulps xmm1, xmm2
    c.xmm[0] = c.xmm[1];  // 0006CF6A movaps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0006CF6D movaps [esp+0x20], xmm0
    c.esi = R32(c.esp + 0x24u);  // 0006CF72 mov esi, [esp+0x24]
    c.edx = R32(c.esp + 0x20u);  // 0006CF76 mov edx, [esp+0x20]
    c.edi = R32(c.esp + 0x28u);  // 0006CF7A mov edi, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 0006CF7E mov eax, [esp+0x2C]
    W32(c.esp + 0x34u, c.esi);  // 0006CF82 mov [esp+0x34], esi
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 0006CF86 movss xmm1, dword ptr [esp+0x34]
    fa = c.xmm[1].f[0]; fb = F(0x83EC18u);
    W32(c.esp + 0x30u, c.edx);  // 0006CF93 mov [esp+0x30], edx
    W32(c.esp + 0x38u, c.edi);  // 0006CF97 mov [esp+0x38], edi
    W32(c.esp + 0x3Cu, c.eax);  // 0006CF9B mov [esp+0x3C], eax
    c.xmm[1] = c.xmm[0];  // 0006CF9F movaps xmm1, xmm0
    if (fa > fb) {  // 0006CFA2 jbe 0x0006CFB1
        { uint32_t ea = (uint32_t)(0x7BE730u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0006CFA4 movaps xmm2, [0x007BE730]
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[3]; }  // 0006CFAB shufps xmm1, xmm0, 0xD8
        goto loc_0006CFBC;  // 0006CFAF jmp 0x0006CFBC
    }
    { uint32_t ea = (uint32_t)(0x7BE740u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0006CFB1 movaps xmm2, [0x007BE740]
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[3]; }  // 0006CFB8 shufps xmm1, xmm0, 0xC6
loc_0006CFBC:
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0006CFBC mulps xmm1, xmm2
    c.xmm[2] = c.xmm[1];  // 0006CFBF movaps xmm2, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0006CFC2 mulps xmm2, xmm1
    c.xmm[6] = c.xmm[2];  // 0006CFC5 movaps xmm6, xmm2
    c.xmm[7] = c.xmm[2];  // 0006CFC8 movaps xmm7, xmm2
    { X86Xmm a = c.xmm[6], b = c.xmm[2]; c.xmm[6].u[0] = a.u[2]; c.xmm[6].u[1] = a.u[2]; c.xmm[6].u[2] = b.u[2]; c.xmm[6].u[3] = b.u[2]; }  // 0006CFCB shufps xmm6, xmm2, 0xAA
    { X86Xmm a = c.xmm[7], b = c.xmm[2]; c.xmm[7].u[0] = a.u[1]; c.xmm[7].u[1] = a.u[1]; c.xmm[7].u[2] = b.u[1]; c.xmm[7].u[3] = b.u[1]; }  // 0006CFCF shufps xmm7, xmm2, 0x55
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[7].f[0];  // 0006CFD3 addss xmm2, xmm7
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[6].f[0];  // 0006CFD7 addss xmm2, xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0006CFDB movaps [esp+0x40], xmm2
    LoadSS(c, 6, R32(c.esp + 0x40u));  // 0006CFE0 movss xmm6, dword ptr [esp+0x40]
    SetHigh8(c.eax, LahfOf_a3r11(c.xmm[6].f[0], F(0x83EAFCu)));  // 0006CFED lahf
    if (EvenParity_a3r11(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0006CFF1 jnp 0x0006D02F
        { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = ~a & b; } }  // 0006CFF3 andnps xmm3, xmm2
        c.xmm[2] = c.xmm[3];  // 0006CFF6 movaps xmm2, xmm3
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0006CFF9 movaps [esp+0x40], xmm2
        { float a = c.xmm[3].f[0], b = c.xmm[2].f[0]; (void)a; c.xmm[3].f[0] = 1.0f / std::sqrt(b); }  // 0006CFFE rsqrtss xmm3, xmm2
        W32(c.esp + 0x40u, c.xmm[3].u[0]);  // 0006D002 movss [esp+0x40], xmm3
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0006D008 movaps xmm3, [esp+0x40]
        c.xmm[6] = c.xmm[3];  // 0006D00D movaps xmm6, xmm3
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[3].f[0];  // 0006D010 mulss xmm6, xmm3
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[2].f[0];  // 0006D014 mulss xmm6, xmm2
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[6].f[0];  // 0006D018 subss xmm4, xmm6
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 0006D01C mulss xmm4, xmm3
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[5].f[0];  // 0006D020 mulss xmm4, xmm5
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[4]; }  // 0006D024 movaps [esp+0x40], xmm4
        c.eax = c.esp + 0x40u;  // 0006D029 lea eax, [esp+0x40]
        goto loc_0006D034;  // 0006D02D jmp 0x0006D034
    }
    c.eax = 0x7BE5C0u;  // 0006D02F mov eax, 0x7BE5C0
loc_0006D034:
    c.ebx = R32(c.eax);  // 0006D034 mov ebx, [eax]
    W32(c.esp + 0x30u, c.ebx);  // 0006D036 mov [esp+0x30], ebx
    c.ebx = R32(c.eax + 0x4u);  // 0006D03A mov ebx, [eax+0x04]
    W32(c.esp + 0x34u, c.ebx);  // 0006D03D mov [esp+0x34], ebx
    c.ebx = R32(c.eax + 0x8u);  // 0006D041 mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0006D044 mov eax, [eax+0x0C]
    W32(c.esp + 0x3Cu, c.eax);  // 0006D047 mov [esp+0x3C], eax
    W32(c.esp + 0x38u, c.ebx);  // 0006D04B mov [esp+0x38], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0006D04F movaps xmm2, [esp+0x30]
    c.xmm[3] = c.xmm[2];  // 0006D054 movaps xmm3, xmm2
    { X86Xmm a = c.xmm[3], b = c.xmm[2]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0006D057 shufps xmm3, xmm2, 0x00
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0006D05B mulps xmm1, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0006D05E movaps [esp+0x30], xmm1
    c.eax = R32(c.esp + 0x30u);  // 0006D063 mov eax, [esp+0x30]
    W32(c.esp + 0x50u, c.eax);  // 0006D067 mov [esp+0x50], eax
    c.eax = R32(c.esp + 0x34u);  // 0006D06B mov eax, [esp+0x34]
    W32(c.esp + 0x54u, c.eax);  // 0006D06F mov [esp+0x54], eax
    c.eax = R32(c.esp + 0x38u);  // 0006D073 mov eax, [esp+0x38]
    W32(c.esp + 0x58u, c.eax);  // 0006D077 mov [esp+0x58], eax
    c.eax = R32(c.esp + 0x3Cu);  // 0006D07B mov eax, [esp+0x3C]
    c.xmm[2] = c.xmm[0];  // 0006D07F movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 0006D082 shufps xmm2, xmm0, 0xC9
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0006D086 mulps xmm2, xmm1
    c.xmm[3] = c.xmm[1];  // 0006D089 movaps xmm3, xmm1
    W32(c.esp + 0x5Cu, c.eax);  // 0006D08C mov [esp+0x5C], eax
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[3]; }  // 0006D090 shufps xmm3, xmm1, 0xC9
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0006D094 mulps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0006D097 subps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 0006D09A movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[3]; }  // 0006D09D shufps xmm1, xmm0, 0xC9
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0006D0A1 movaps [esp+0x40], xmm1
    c.eax = R32(c.esp + 0x40u);  // 0006D0A6 mov eax, [esp+0x40]
    W32(c.esp + 0x60u, c.eax);  // 0006D0AA mov [esp+0x60], eax
    c.eax = R32(c.esp + 0x44u);  // 0006D0AE mov eax, [esp+0x44]
    W32(c.esp + 0x64u, c.eax);  // 0006D0B2 mov [esp+0x64], eax
    c.eax = R32(c.esp + 0x48u);  // 0006D0B6 mov eax, [esp+0x48]
    LoadSS(c, 0, R32(0x83EB24u));  // 0006D0BA movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x68u, c.eax);  // 0006D0C2 mov [esp+0x68], eax
    c.eax = R32(c.esp + 0x4Cu);  // 0006D0C6 mov eax, [esp+0x4C]
    W32(c.esp + 0x6Cu, c.eax);  // 0006D0CA mov [esp+0x6C], eax
    W32(c.esp + 0x70u, c.edx);  // 0006D0CE mov [esp+0x70], edx
    c.edx = R32(c.esp + 0x2Cu);  // 0006D0D2 mov edx, [esp+0x2C]
    W32(c.esp + 0x74u, c.esi);  // 0006D0D6 mov [esp+0x74], esi
    c.esi = R32(c.ebp + 0xCu);  // 0006D0DA mov esi, [ebp+0x0C]
    W32(c.esp + 0x7Cu, c.edx);  // 0006D0DD mov [esp+0x7C], edx
    c.eax = c.esi;  // 0006D0E1 mov eax, esi
    c.edx = R32(c.eax);  // 0006D0E3 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 0006D0E5 mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x4u);  // 0006D0E9 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 0006D0EC mov [esp+0x44], edx
    c.edx = R32(c.eax + 0x8u);  // 0006D0F0 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0006D0F3 mov eax, [eax+0x0C]
    W32(c.esp + 0x48u, c.edx);  // 0006D0F6 mov [esp+0x48], edx
    c.edx = R32(c.ecx);  // 0006D0FA mov edx, [ecx]
    W32(c.esp + 0x4Cu, c.eax);  // 0006D0FC mov [esp+0x4C], eax
    c.eax = R32(c.ecx + 0x4u);  // 0006D100 mov eax, [ecx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0006D103 movaps xmm1, [esp+0x40]
    W32(c.esp + 0x30u, c.edx);  // 0006D108 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x8u);  // 0006D10C mov edx, [ecx+0x08]
    W32(c.esp + 0x34u, c.eax);  // 0006D10F mov [esp+0x34], eax
    c.eax = R32(c.ecx + 0xCu);  // 0006D113 mov eax, [ecx+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 0006D116 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 0006D11A mov [esp+0x3C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0006D11E movaps xmm2, [esp+0x30]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0006D123 shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a + b; } }  // 0006D127 addps xmm2, xmm1
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 0006D12A movss xmm1, dword ptr [esp+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0006D130 mulps xmm2, xmm0
    LoadSS(c, 0, R32(0x8A2F04u));  // 0006D133 movss xmm0, dword ptr [0x008A2F04]
    W32(c.esp + 0x78u, c.edi);  // 0006D13B mov [esp+0x78], edi
    c.edi = R32(c.ebp + 0x10u);  // 0006D13F mov edi, [ebp+0x10]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0006D142 movss [esp+0x4C], xmm0
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0006D148 movss [esp+0x48], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0006D14E movss [esp+0x44], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0006D154 movss [esp+0x40], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006D15A movaps xmm0, [esp+0x40]
    Push(c, 0x1u);  // 0006D15F push 0x01
    { uint32_t ea = (uint32_t)(c.esp + 0x84u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0006D161 movaps [esp+0x84], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0006D169 movaps [esp+0x34], xmm0
    Push(c, c.edi);  // 0006D16E push edi
    c.ecx = c.esp + 0x38u;  // 0006D16F lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0006D173 push ecx
    c.edx = c.esp + 0x5Cu;  // 0006D174 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0006D178 push edx
    CallAt(c, 0x0006CC50, 0x0006D17E);  // 0006D179 call 0x0006CC50
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x14u)));  // 0006D17E mov al, byte ptr [ebp+0x14]
    c.esp = c.esp + 0x10u;  // 0006D181 add esp, 0x10
    if ((c.eax & 0xFF) == 0) goto loc_0006D1F4;  // 0006D186 jz 0x0006D1F4
    c.ecx = R32(c.esi + 0x4u);  // 0006D188 mov ecx, [esi+0x04]
    c.edx = R32(c.esi + 0x8u);  // 0006D18B mov edx, [esi+0x08]
    c.eax = R32(c.esi);  // 0006D18E mov eax, [esi]
    LoadSS(c, 0, R32(0x8A2F04u));  // 0006D190 movss xmm0, dword ptr [0x008A2F04]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBA8u);  // 0006D198 mulss xmm0, [0x0083EBA8]
    W32(c.esp + 0x84u, c.ecx);  // 0006D1A0 mov [esp+0x84], ecx
    Push(c, c.edi);  // 0006D1A7 push edi
    c.ecx = c.esp + 0x34u;  // 0006D1A8 lea ecx, [esp+0x34]
    W32(c.esp + 0x8Cu, c.edx);  // 0006D1AC mov [esp+0x8C], edx
    W32(c.esp + 0x84u, c.eax);  // 0006D1B3 mov [esp+0x84], eax
    c.eax = R32(c.esi + 0xCu);  // 0006D1BA mov eax, [esi+0x0C]
    Push(c, c.ecx);  // 0006D1BD push ecx
    c.edx = c.esp + 0x58u;  // 0006D1BE lea edx, [esp+0x58]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0006D1C2 movss [esp+0x54], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0006D1C8 movss [esp+0x50], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0006D1CE movss [esp+0x4C], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0006D1D4 movss [esp+0x48], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0006D1DA movaps xmm0, [esp+0x48]
    Push(c, c.edx);  // 0006D1DF push edx
    W32(c.esp + 0x98u, c.eax);  // 0006D1E0 mov [esp+0x98], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x3Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0006D1E7 movaps [esp+0x3C], xmm0
    CallAt(c, 0x0006CD30, 0x0006D1F1);  // 0006D1EC call 0x0006CD30
    c.esp = c.esp + 0xCu;  // 0006D1F1 add esp, 0x0C
loc_0006D1F4:
    c.edi = Pop(c);  // 0006D1F4 pop edi
    c.esi = Pop(c);  // 0006D1F5 pop esi
    c.ebx = Pop(c);  // 0006D1F6 pop ebx
    c.esp = c.ebp;  // 0006D1F7 mov esp, ebp
    c.ebp = Pop(c);  // 0006D1F9 pop ebp
    return Ret(c);  // 0006D1FA ret
}

// nglDebugDrawLineNoArrow (0006D200): draws a debug line without an arrow
void nglDebugDrawLineNoArrow(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 0006D200 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 0006D204 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 0006D208 mov edx, [esp+0x04]
    Push(c, 0x0u);  // 0006D20C push 0x00
    Push(c, c.eax);  // 0006D20E push eax
    Push(c, c.ecx);  // 0006D20F push ecx
    Push(c, c.edx);  // 0006D210 push edx
    CallAt(c, 0x0006CE00, 0x0006D216);  // 0006D211 call 0x0006CE00
    c.esp = c.esp + 0x10u;  // 0006D216 add esp, 0x10
    return Ret(c);  // 0006D219 ret
}

// nglDebugDrawArrow (0006D220): draws a debug line with an arrow
void nglDebugDrawArrow(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 0006D220 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 0006D224 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 0006D228 mov edx, [esp+0x04]
    Push(c, 0x1u);  // 0006D22C push 0x01
    Push(c, c.eax);  // 0006D22E push eax
    Push(c, c.ecx);  // 0006D22F push ecx
    Push(c, c.edx);  // 0006D230 push edx
    CallAt(c, 0x0006CE00, 0x0006D236);  // 0006D231 call 0x0006CE00
    c.esp = c.esp + 0x10u;  // 0006D236 add esp, 0x10
    return Ret(c);  // 0006D239 ret
}
}  // namespace decomp

DECOMP_FUNC(0006CE00) { decomp::nglDebugDrawLine(ctx); }
DECOMP_FUNC(0006D200) { decomp::nglDebugDrawLineNoArrow(ctx); }
DECOMP_FUNC(0006D220) { decomp::nglDebugDrawArrow(ctx); }
