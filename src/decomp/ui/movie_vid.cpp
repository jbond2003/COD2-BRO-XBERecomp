// ui / movie_vid: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include "decomp/regs.h"

// ---- from movie_vid.cpp ----
// The movie decoder's motion compensation: a block of 8 or 16 by `rows` bytes copied (put) or averaged into the frame
// (avg) from the reference frame at a whole, half horizontal (x), half vertical (y) or half diagonal (xy) position,
// with the MMX of the game's code (pavgb rounding up), decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Every one is cdecl (dst, src, stride, rows): dst and src step by the stride each row; rows is at least 1.
namespace decomp {
namespace {

constexpr uint32_t kOnes = 0x008C0200;  // the diagonal rounding's low bit mask (eight bytes)

// pavgb, psubusb: the bytes of two quadwords averaged rounding up, and subtracted at 0
uint64_t Avg8(uint64_t a, uint64_t b) {
    uint64_t r = 0;
    for (int i = 0; i < 64; i += 8) r |= uint64_t((((a >> i) & 0xFF) + ((b >> i) & 0xFF) + 1) >> 1) << i;
    return r;
}
uint64_t SubUs8(uint64_t a, uint64_t b) {
    uint64_t r = 0;
    for (int i = 0; i < 64; i += 8) {
        const uint64_t x = (a >> i) & 0xFF, y = (b >> i) & 0xFF;
        r |= (x > y ? x - y : 0) << i;
    }
    return r;
}

uint64_t Q(uint32_t addr) { return title_global<uint64_t>(addr); }

enum class Half { None, X, Y, XY };

// one 8-byte column of a row: the reference's bytes at src (x: averaged with src + 1; y: with src + stride; xy: the
// four averaged with the MPEG rounding fix), then averaged with dst's when `avg`; mm the MMX registers it leaves
uint64_t Column(uint32_t dst, uint32_t src, uint32_t stride, Half half, bool avg, uint64_t mm[6]) {
    uint64_t v;
    switch (half) {
    case Half::None: v = Q(src); break;
    case Half::X: v = Avg8(Q(src), Q(src + 1)); break;
    case Half::Y: v = Avg8(Q(src), Q(src + stride)); break;
    default: {
        const uint64_t a = Q(src), b = Q(src + 1), c = Q(src + stride), d = Q(src + stride + 1);
        const uint64_t ab = Avg8(a, b), cd = Avg8(c, d);
        uint64_t fix = (c ^ d) | (a ^ b);
        mm[5] = ab ^ cd;
        fix &= mm[5];
        fix &= Q(kOnes);
        mm[1] = b, mm[2] = cd, mm[3] = d, mm[4] = fix;
        v = SubUs8(Avg8(ab, cd), fix);
        break;
    }
    }
    if (avg) v = Avg8(v, Q(dst));
    return v;
}

// a block: each row's columns worked out and stored (the 16-wide whole, x and y ones load both columns before
// storing; the xy ones store each column as it is done). Returns the source past the last row; mm the MMX
// registers it leaves
uint32_t MovieVid_Mc(uint32_t dst, uint32_t src, uint32_t stride, uint32_t rows, uint32_t width, Half half, bool avg,
                     uint64_t mm[6]) {
    do {
        if (half == Half::XY) {
            for (uint32_t c = 0; c < width; c += 8) {
                mm[0] = Column(dst + c, src + c, stride, half, avg, mm);
                title_global<uint64_t>(dst + c) = mm[0];
            }
        } else {
            uint64_t v[2];
            for (uint32_t c = 0; c < width; c += 8) v[c / 8] = Column(dst + c, src + c, stride, half, avg, mm);
            for (uint32_t c = 0; c < width; c += 8) title_global<uint64_t>(dst + c) = v[c / 8];
            mm[0] = v[0];
            if (width == 16) mm[1] = v[1];
        }
        src += stride;
        dst += stride;
    } while (--rows);
    return src;
}
}  // namespace
}  // namespace
namespace {
// the cdecl wrapper of each: ecx the source past the last row, edx the stride, the MMX registers as the game's code
// leaves them
void Mc(X86Context& ctx, uint32_t width, decomp::Half half, bool avg) {
    using decomp::Arg;
    uint64_t mm[6];
    for (int i = 0; i < 6; i++) mm[i] = ctx.mm[i];
    const uint32_t stride = Arg(ctx, 2);
    ctx.ecx = decomp::MovieVid_Mc(Arg(ctx, 0), Arg(ctx, 1), stride, Arg(ctx, 3), width, half, avg, mm);
    ctx.edx = stride;
    const int used = half == decomp::Half::XY ? 6 : width == 16 ? 2 : 1;
    for (int i = 0; i < used; i++) ctx.mm[i] = mm[i];
    decomp::ReturnCdecl(ctx);
}
}  // namespace

using decomp::Half;
namespace decomp {
namespace {

constexpr uint32_t kIdct = 0x000CFB20;  // the inverse transform of a block in place (cdecl (block); eax untouched)

}  // namespace

namespace {
}  // namespace


namespace {
}  // namespace

}  // namespace
namespace {
}  // namespace

namespace decomp {
namespace {

// the decoder's bit reader (+0x140 the read position, +0x14c the bits held, the next at the top, +0x150 the count of
// bits missing): two more bytes, each xor 0xa6, put in below the bits held while bits are missing
struct BitReader {
    uint32_t p, bits;
    int32_t missing;
    void Refill() {
        if (missing <= 0) return;
        bits |= Word() << (missing & 31);
        p += 2;
        missing -= 16;
    }
    uint32_t Word() const { return (uint32_t(at<uint8_t>(p, 0) ^ 0xA6) << 8) | uint32_t(at<uint8_t>(p, 1) ^ 0xA6); }
};

// the tables of codes (each entry three bytes: the run, the level, the length less one), by the top bits
struct CoeffTables {
    uint32_t first28;  // codes from 0x28000000 for the first coefficient (0: none, the next ones checked)
    uint32_t next28;   // codes from 0x28000000 after it (0: none)
    uint32_t from04;   // codes from 0x04000000, the escape among them (a run of 64 or more)
    uint32_t from02;   // codes from 0x02000000
    bool non_intra;    // the levels of a non-intra block: (2 * level + 1) * quantizer / 2
};

constexpr CoeffTables kIntraB14{0x007CEEC8, 0x007CEEC8, 0x007CEE58, 0x007CEE40, false};
constexpr CoeffTables kIntraB15{0, 0, 0x007CEF90, 0x007CEF74, false};
constexpr CoeffTables kNonIntra{0x007CEF20, 0x007CEEC8, 0x007CEE58, 0x007CEE40, true};
}  // namespace
}  // namespace

namespace decomp {

}  // namespace

// the movie file's read callback (error, bytes, unused; stdcall) for the movie's file (0x00920844)
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void MovieFile_ReadDone(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000CBB50 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 000CBB54 mov ecx, [esp+0x08]
    c.edx = R32(0x920844u);  // 000CBB58 mov edx, [0x00920844]
    Push(c, c.eax);  // 000CBB5E push eax
    Push(c, c.ecx);  // 000CBB5F push ecx
    Push(c, c.edx);  // 000CBB60 push edx
    CallAt(c, 0x000CB9B0, 0x000CBB66);  // 000CBB61 call 0x000CB9B0
    c.esp = c.esp + 0xCu;  // 000CBB66 add esp, 0x0C
    return Ret(c, 0xC);  // 000CBB69 ret 0x0C
}
}  // namespace decomp::exact
DECOMP_FUNC(000CBB50) { decomp::exact::MovieFile_ReadDone(ctx); }
namespace decomp {
namespace {

constexpr uint32_t kMcPut = 0x008C0208;  // the motion-compensation table that stores the prediction
constexpr uint32_t kMcAvg = 0x008C0228;  // the one that averages it in (a backward prediction after a forward one)

}  // namespace

}  // namespace
