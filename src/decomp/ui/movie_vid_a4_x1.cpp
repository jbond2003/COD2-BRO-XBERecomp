// ui/movie_vid: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// pavgb: each byte the two's average, rounded up
inline void PavgB(uint64_t& a, uint64_t b) {
    uint64_t r = 0;
    for (int i = 0; i < 64; i += 8) r |= (((a >> i & 0xFF) + (b >> i & 0xFF) + 1) >> 1) << i;
    a = r;
}

// psubusb: each byte less the other's, not below 0
inline void PsubusB(uint64_t& a, uint64_t b) {
    uint64_t r = 0;
    for (int i = 0; i < 64; i += 8) {
        const uint64_t x = a >> i & 0xFF, y = b >> i & 0xFF;
        r |= (x > y ? x - y : 0) << i;
    }
    a = r;
}

// paddusb: each byte the two's sum, not above 255
inline void PaddusB(uint64_t& a, uint64_t b) {
    uint64_t r = 0;
    for (int i = 0; i < 64; i += 8) {
        const uint64_t x = (a >> i & 0xFF) + (b >> i & 0xFF);
        r |= (x > 0xFF ? 0xFF : x) << i;
    }
    a = r;
}

// paddsw: each signed word the two's sum, held within int16_t
inline void PaddsW(uint64_t& a, uint64_t b) {
    uint64_t r = 0;
    for (int i = 0; i < 64; i += 16) {
        int32_t x = int32_t(int16_t(a >> i)) + int32_t(int16_t(b >> i));
        x = x > 32767 ? 32767 : x < -32768 ? -32768 : x;
        r |= uint64_t(uint16_t(x)) << i;
    }
    a = r;
}

// psubsw: each signed word the two's difference, held within int16_t
inline void PsubsW(uint64_t& a, uint64_t b) {
    uint64_t r = 0;
    for (int i = 0; i < 64; i += 16) {
        int32_t x = int32_t(int16_t(a >> i)) - int32_t(int16_t(b >> i));
        x = x > 32767 ? 32767 : x < -32768 ? -32768 : x;
        r |= uint64_t(uint16_t(x)) << i;
    }
    a = r;
}

// MovieFile_ReadDone (000CB9B0)
// a movie file read finished (`file` the reader: +0x40 its state, +0x44 whether to copy, +0x14 the buffer (its +0x10
// the data), +0x18 the buffer's file offset, +0x28 the read's offset, +0x34 the copy's destination, +0x38 its room,
// +0x1c the bytes read): a read pending (1) is failed (5) on an error, else done (2) with its bytes, copied first
// when asked (as many as were read past the buffer's start, at most the room); a cancel pending (3) is cancelled
// (4). Returns what the game leaves in ecx and edx
void MovieFile_ReadDone(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 000CB9B0 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x40u);  // 000CB9B4 mov ecx, [eax+0x40]
    c.ecx = c.ecx - 1u;  // 000CB9B7 dec ecx
    if (c.ecx != 0) {  // 000CB9B8 jz 0x000CB9C7
        ua = c.ecx; ub = 0x2u;
        c.ecx = c.ecx - 0x2u;  // 000CB9BA sub ecx, 0x02
        if (ua != ub) goto loc_000CBA2E;  // 000CB9BD jnz 0x000CBA2E
        W32(c.eax + 0x40u, 0x4u);  // 000CB9BF mov dword ptr [eax+0x40], 0x04
        return Ret(c);  // 000CB9C6 ret
    }
    c.ecx = R32(c.esp + 0xCu);  // 000CB9C7 mov ecx, [esp+0x0C]
    if (c.ecx != 0) {  // 000CB9CD jz 0x000CB9D7
        W32(c.eax + 0x40u, 0x5u);  // 000CB9CF mov dword ptr [eax+0x40], 0x05
        return Ret(c);  // 000CB9D6 ret
    }
    c.ecx = R32(c.eax + 0x44u);  // 000CB9D7 mov ecx, [eax+0x44]
    if (c.ecx != 0) {  // 000CB9DC jz 0x000CBA20
        c.ecx = R32(c.eax + 0x18u);  // 000CB9DE mov ecx, [eax+0x18]
        c.edx = R32(c.esp + 0x8u);  // 000CB9E1 mov edx, [esp+0x08]
        Push(c, c.ebx);  // 000CB9E5 push ebx
        Push(c, c.esi);  // 000CB9E6 push esi
        c.esi = R32(c.eax + 0x14u);  // 000CB9E7 mov esi, [eax+0x14]
        c.esi = R32(c.esi + 0x10u);  // 000CB9EA mov esi, [esi+0x10]
        Push(c, c.edi);  // 000CB9ED push edi
        c.edi = R32(c.eax + 0x28u);  // 000CB9EE mov edi, [eax+0x28]
        c.edi = c.edi - c.ecx;  // 000CB9F1 sub edi, ecx
        c.ecx = R32(c.eax + 0x38u);  // 000CB9F3 mov ecx, [eax+0x38]
        c.edx = c.edx - c.edi;  // 000CB9F6 sub edx, edi
        if (c.edx > c.ecx) c.edx = c.ecx;  // 000CB9FA cmovnbe edx, ecx
        c.esi = c.esi + c.edi;  // 000CB9FD add esi, edi
        c.edi = R32(c.eax + 0x34u);  // 000CB9FF mov edi, [eax+0x34]
        c.ecx = c.edx;  // 000CBA02 mov ecx, edx
        c.ebx = c.ecx;  // 000CBA04 mov ebx, ecx
        c.ecx = c.ecx >> 2u;  // 000CBA06 shr ecx, 0x02
        x86_rep_movs(c, kernel::g_base, 4);  // 000CBA09 rep movsd
        c.ecx = c.ebx;  // 000CBA0B mov ecx, ebx
        c.ecx = c.ecx & 0x3u;  // 000CBA0D and ecx, 0x03
        x86_rep_movs(c, kernel::g_base, 1);  // 000CBA10 rep movsb
        c.edi = Pop(c);  // 000CBA12 pop edi
        c.esi = Pop(c);  // 000CBA13 pop esi
        W32(c.eax + 0x1Cu, c.edx);  // 000CBA14 mov [eax+0x1C], edx
        c.ebx = Pop(c);  // 000CBA17 pop ebx
        W32(c.eax + 0x40u, 0x2u);  // 000CBA18 mov dword ptr [eax+0x40], 0x02
        return Ret(c);  // 000CBA1F ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 000CBA20 mov ecx, [esp+0x08]
    W32(c.eax + 0x1Cu, c.ecx);  // 000CBA24 mov [eax+0x1C], ecx
    W32(c.eax + 0x40u, 0x2u);  // 000CBA27 mov dword ptr [eax+0x40], 0x02
loc_000CBA2E:
    return Ret(c);  // 000CBA2E ret
}

// MovieVid_ReadCoeffs (000CBF60)
// MovieVid_Read*Coeffs: the block's (+0x154) coefficients until the end of block, each code's run stepping through
// the scan order (+0x2240, 64 bytes) and its level times the quantizer word of the coefficient (`quant`), an escape
// a run of six bits and a level of twelve; the levels' parity, from the block's first word (intra) or -1, flips the
// last word's bit 4. Returns the last run; `parity` the parity's bit 4, `bits` the bits held at the end
void MovieVid_ReadCoeffs(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x14u;  // 000CBF60 sub esp, 0x14
    c.eax = c.ecx;  // 000CBF63 mov eax, ecx
    c.ecx = R32(c.eax + 0x2240u);  // 000CBF65 mov ecx, [eax+0x2240]
    Push(c, c.ebx);  // 000CBF6B push ebx
    c.ebx = R32(c.eax + 0x140u);  // 000CBF6C mov ebx, [eax+0x140]
    W32(c.esp + 0x8u, c.ecx);  // 000CBF72 mov [esp+0x08], ecx
    c.ecx = R32(c.eax + 0x154u);  // 000CBF76 mov ecx, [eax+0x154]
    Push(c, c.ebp);  // 000CBF7C push ebp
    W32(c.esp + 0x14u, c.ecx);  // 000CBF7D mov [esp+0x14], ecx
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx)))));  // 000CBF81 movsx ecx, word ptr [ecx]
    Push(c, c.esi);  // 000CBF84 push esi
    c.esi = R32(c.eax + 0x14Cu);  // 000CBF85 mov esi, [eax+0x14C]
    Push(c, c.edi);  // 000CBF8B push edi
    c.edi = R32(c.eax + 0x150u);  // 000CBF8C mov edi, [eax+0x150]
    c.ebp = 0u;  // 000CBF92 xor ebp, ebp
    c.ecx = ~c.ecx;  // 000CBF96 not ecx
    W32(c.esp + 0x18u, c.eax);  // 000CBF98 mov [esp+0x18], eax
    W32(c.esp + 0x10u, c.ecx);  // 000CBF9C mov [esp+0x10], ecx
    if (int32_t(c.edi) <= 0) goto loc_000CBFD0;  // 000CBFA0 jle 0x000CBFD0
    c.edx = uint32_t(R8(c.ebx));  // 000CBFA2 movzx edx, byte ptr [ebx]
    c.ecx = uint32_t(R8(c.ebx + 0x1u));  // 000CBFA5 movzx ecx, byte ptr [ebx+0x01]
    c.edx = c.edx ^ 0xA6u;  // 000CBFA9 xor edx, 0xA6
    c.edx = c.edx << 8u;  // 000CBFAF shl edx, 0x08
    c.ecx = c.ecx ^ 0xA6u;  // 000CBFB2 xor ecx, 0xA6
    c.edx = c.edx | c.ecx;  // 000CBFB8 or edx, ecx
    c.ecx = c.edi;  // 000CBFBA mov ecx, edi
    c.edx = c.edx << (c.ecx & 31);  // 000CBFBC shl edx, cl
    c.ebx = c.ebx + 0x2u;  // 000CBFBE add ebx, 0x02
    c.esi = c.esi | c.edx;  // 000CBFC1 or esi, edx
    c.edi = c.edi - 0x10u;  // 000CBFC3 sub edi, 0x10
    goto loc_000CBFD0;  // 000CBFC6 jmp 0x000CBFD0
loc_000CBFC8:
    c.eax = R32(c.esp + 0x18u);  // 000CBFC8 mov eax, [esp+0x18]
    // 000CBFCC lea esp, [esp] (filler)
loc_000CBFD0:
    ua = c.esi; ub = 0x28000000u;
    c.edx = c.esi;  // 000CBFD6 mov edx, esi
    if (ua >= ub) {  // 000CBFD8 jb 0x000CBFFF
        c.edx = c.edx >> 27u;  // 000CBFDA shr edx, 0x1B
        c.edx = c.edx - 0x5u;  // 000CBFDD sub edx, 0x05
        c.ecx = uint32_t(R8(c.edx + c.edx * 2 + 0x7CEEC8u));  // 000CBFE0 movzx ecx, byte ptr [edx+edx*2+0x7CEEC8]
        c.edx = c.edx + c.edx * 2 + 0x7CEEC8u;  // 000CBFE8 lea edx, [edx+edx*2+0x7CEEC8]
        c.ebp = c.ebp + c.ecx;  // 000CBFEF add ebp, ecx
        if (int32_t(c.ebp) >= int32_t(0x40u)) goto loc_000CC217;  // 000CBFF4 jnl 0x000CC217
        goto loc_000CC1AD;  // 000CBFFA jmp 0x000CC1AD
    }
    if (c.esi < 0x4000000u) goto loc_000CC0F4;  // 000CC005 jb 0x000CC0F4
    c.edx = c.edx >> 24u;  // 000CC00B shr edx, 0x18
    c.edx = c.edx - 0x4u;  // 000CC00E sub edx, 0x04
    c.ecx = uint32_t(R8(c.edx + c.edx * 2 + 0x7CEE58u));  // 000CC011 movzx ecx, byte ptr [edx+edx*2+0x7CEE58]
    c.edx = c.edx + c.edx * 2 + 0x7CEE58u;  // 000CC019 lea edx, [edx+edx*2+0x7CEE58]
    c.ebp = c.ebp + c.ecx;  // 000CC020 add ebp, ecx
    if (int32_t(c.ebp) < int32_t(0x40u)) goto loc_000CC1AD;  // 000CC025 jl 0x000CC1AD
    c.edx = c.esi;  // 000CC02B mov edx, esi
    c.edx = c.edx >> 20u;  // 000CC02D shr edx, 0x14
    c.edx = c.edx & 0x3Fu;  // 000CC030 and edx, 0x3F
    c.ebp = c.edx + c.ebp * 1 - 0x40u;  // 000CC033 lea ebp, [edx+ebp*1-0x40]
    if (int32_t(c.ebp) >= int32_t(0x40u)) goto loc_000CC217;  // 000CC03A jnl 0x000CC217
    c.eax = R32(c.esp + 0x14u);  // 000CC040 mov eax, [esp+0x14]
    c.eax = uint32_t(R8(c.eax + c.ebp * 1));  // 000CC044 movzx eax, byte ptr [eax+ebp*1]
    c.edi = c.edi + 0xCu;  // 000CC048 add edi, 0x0C
    c.esi = c.esi << 12u;  // 000CC04B shl esi, 0x0C
    if (int32_t(c.edi) > 0) {  // 000CC050 jle 0x000CC076
        c.edx = uint32_t(R8(c.ebx));  // 000CC052 movzx edx, byte ptr [ebx]
        c.ecx = uint32_t(R8(c.ebx + 0x1u));  // 000CC055 movzx ecx, byte ptr [ebx+0x01]
        c.edx = c.edx ^ 0xA6u;  // 000CC059 xor edx, 0xA6
        c.edx = c.edx << 8u;  // 000CC05F shl edx, 0x08
        c.ecx = c.ecx ^ 0xA6u;  // 000CC062 xor ecx, 0xA6
        c.edx = c.edx | c.ecx;  // 000CC068 or edx, ecx
        c.ecx = c.edi;  // 000CC06A mov ecx, edi
        c.edx = c.edx << (c.ecx & 31);  // 000CC06C shl edx, cl
        c.ebx = c.ebx + 0x2u;  // 000CC06E add ebx, 0x02
        c.esi = c.esi | c.edx;  // 000CC071 or esi, edx
        c.edi = c.edi - 0x10u;  // 000CC073 sub edi, 0x10
    }
    c.edx = R32(c.esp + 0x28u);  // 000CC076 mov edx, [esp+0x28]
    c.eax = uint32_t(R16(c.edx + c.eax * 2));  // 000CC07A movzx eax, word ptr [edx+eax*2]
    c.ecx = c.esi;  // 000CC07E mov ecx, esi
    c.ecx = uint32_t(int32_t(c.ecx) >> 20u);  // 000CC080 sar ecx, 0x14
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ecx));  // 000CC083 imul eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000CC086 cdq
    c.edx = c.edx & 0xFu;  // 000CC087 and edx, 0x0F
    c.eax = c.eax + c.edx;  // 000CC08A add eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 4u);  // 000CC08C sar eax, 0x04
    c.eax = c.eax << 4u;  // 000CC08F shl eax, 0x04
    c.edx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 000CC092 movsx edx, ax
    if (c.eax != c.edx) {  // 000CC097 jz 0x000CC0A4
        c.eax = uint32_t(int32_t(c.eax) >> 27u);  // 000CC099 sar eax, 0x1B
        c.eax = c.eax & 0xFFFFFFF0u;  // 000CC09C and eax, 0xFFFFFFF0
        c.eax = c.eax ^ 0x7FF0u;  // 000CC09F xor eax, 0x7FF0
    }
    c.ecx = R32(c.esp + 0x14u);  // 000CC0A4 mov ecx, [esp+0x14]
    c.ecx = uint32_t(R8(c.ecx + c.ebp * 1));  // 000CC0A8 movzx ecx, byte ptr [ecx+ebp*1]
    c.edx = R32(c.esp + 0x1Cu);  // 000CC0AC mov edx, [esp+0x1C]
    W16(c.edx + c.ecx * 2, uint16_t((c.eax & 0xFFFF)));  // 000CC0B0 mov word ptr [edx+ecx*2], ax
    c.ecx = R32(c.esp + 0x10u);  // 000CC0B4 mov ecx, [esp+0x10]
    c.ecx = c.ecx ^ c.eax;  // 000CC0B8 xor ecx, eax
    c.esi = c.esi << 12u;  // 000CC0BA shl esi, 0x0C
    W32(c.esp + 0x10u, c.ecx);  // 000CC0BD mov [esp+0x10], ecx
    c.edi = c.edi + 0xCu;  // 000CC0C1 add edi, 0x0C
loc_000CC0C4:
    if (int32_t(c.edi) <= 0) goto loc_000CBFC8;  // 000CC0C6 jle 0x000CBFC8
    c.eax = uint32_t(R8(c.ebx));  // 000CC0CC movzx eax, byte ptr [ebx]
    c.ecx = uint32_t(R8(c.ebx + 0x1u));  // 000CC0CF movzx ecx, byte ptr [ebx+0x01]
    c.eax = c.eax ^ 0xA6u;  // 000CC0D3 xor eax, 0xA6
    c.eax = c.eax << 8u;  // 000CC0D8 shl eax, 0x08
    c.ecx = c.ecx ^ 0xA6u;  // 000CC0DB xor ecx, 0xA6
    c.eax = c.eax | c.ecx;  // 000CC0E1 or eax, ecx
    c.ecx = c.edi;  // 000CC0E3 mov ecx, edi
    c.eax = c.eax << (c.ecx & 31);  // 000CC0E5 shl eax, cl
    c.ebx = c.ebx + 0x2u;  // 000CC0E7 add ebx, 0x02
    c.esi = c.esi | c.eax;  // 000CC0EA or esi, eax
    c.edi = c.edi - 0x10u;  // 000CC0EC sub edi, 0x10
    goto loc_000CBFC8;  // 000CC0EF jmp 0x000CBFC8
loc_000CC0F4:
    if (c.esi >= 0x2000000u) {  // 000CC0FA jb 0x000CC121
        c.edx = c.edx >> 22u;  // 000CC0FC shr edx, 0x16
        c.edx = c.edx - 0x8u;  // 000CC0FF sub edx, 0x08
        c.ecx = uint32_t(R8(c.edx + c.edx * 2 + 0x7CEE40u));  // 000CC102 movzx ecx, byte ptr [edx+edx*2+0x7CEE40]
        c.edx = c.edx + c.edx * 2 + 0x7CEE40u;  // 000CC10A lea edx, [edx+edx*2+0x7CEE40]
        c.ebp = c.ebp + c.ecx;  // 000CC111 add ebp, ecx
        if (int32_t(c.ebp) >= int32_t(0x40u)) goto loc_000CC217;  // 000CC116 jnl 0x000CC217
        goto loc_000CC1AD;  // 000CC11C jmp 0x000CC1AD
    }
    if (c.esi >= 0x800000u) {  // 000CC127 jb 0x000CC14B
        c.edx = c.edx >> 19u;  // 000CC129 shr edx, 0x13
        c.edx = c.edx - 0x10u;  // 000CC12C sub edx, 0x10
        c.ecx = uint32_t(R8(c.edx + c.edx * 2 + 0x7CEDB0u));  // 000CC12F movzx ecx, byte ptr [edx+edx*2+0x7CEDB0]
        c.edx = c.edx + c.edx * 2 + 0x7CEDB0u;  // 000CC137 lea edx, [edx+edx*2+0x7CEDB0]
        c.ebp = c.ebp + c.ecx;  // 000CC13E add ebp, ecx
        if (int32_t(c.ebp) >= int32_t(0x40u)) goto loc_000CC217;  // 000CC143 jnl 0x000CC217
        goto loc_000CC1AD;  // 000CC149 jmp 0x000CC1AD
    }
    if (c.esi >= 0x200000u) {  // 000CC151 jb 0x000CC175
        c.edx = c.edx >> 17u;  // 000CC153 shr edx, 0x11
        c.edx = c.edx - 0x10u;  // 000CC156 sub edx, 0x10
        c.ecx = uint32_t(R8(c.edx + c.edx * 2 + 0x7CED20u));  // 000CC159 movzx ecx, byte ptr [edx+edx*2+0x7CED20]
        c.edx = c.edx + c.edx * 2 + 0x7CED20u;  // 000CC161 lea edx, [edx+edx*2+0x7CED20]
        c.ebp = c.ebp + c.ecx;  // 000CC168 add ebp, ecx
        if (int32_t(c.ebp) >= int32_t(0x40u)) goto loc_000CC217;  // 000CC16D jnl 0x000CC217
        goto loc_000CC1AD;  // 000CC173 jmp 0x000CC1AD
    }
    c.eax = uint32_t(R8(c.ebx));  // 000CC175 movzx eax, byte ptr [ebx]
    c.ecx = uint32_t(R8(c.ebx + 0x1u));  // 000CC178 movzx ecx, byte ptr [ebx+0x01]
    c.eax = c.eax ^ 0xA6u;  // 000CC17C xor eax, 0xA6
    c.eax = c.eax << 8u;  // 000CC181 shl eax, 0x08
    c.ecx = c.ecx ^ 0xA6u;  // 000CC184 xor ecx, 0xA6
    c.eax = c.eax | c.ecx;  // 000CC18A or eax, ecx
    c.ecx = c.edi + 0x10u;  // 000CC18C lea ecx, [edi+0x10]
    c.eax = c.eax << (c.ecx & 31);  // 000CC18F shl eax, cl
    c.edx = c.edx >> 16u;  // 000CC191 shr edx, 0x10
    c.esi = c.esi << 16u;  // 000CC194 shl esi, 0x10
    c.edx = c.edx + c.edx * 2 + 0x7CECC0u;  // 000CC197 lea edx, [edx+edx*2+0x7CECC0]
    c.esi = c.esi | c.eax;  // 000CC19E or esi, eax
    c.eax = uint32_t(R8(c.edx));  // 000CC1A0 movzx eax, byte ptr [edx]
    c.ebp = c.ebp + c.eax;  // 000CC1A3 add ebp, eax
    c.ebx = c.ebx + 0x2u;  // 000CC1A5 add ebx, 0x02
    if (int32_t(c.ebp) >= int32_t(0x40u)) goto loc_000CC213;  // 000CC1AB jnl 0x000CC213
loc_000CC1AD:
    c.ecx = R32(c.esp + 0x14u);  // 000CC1AD mov ecx, [esp+0x14]
    c.eax = uint32_t(R8(c.ecx + c.ebp * 1));  // 000CC1B1 movzx eax, byte ptr [ecx+ebp*1]
    c.ecx = uint32_t(R8(c.edx + 0x2u));  // 000CC1B5 movzx ecx, byte ptr [edx+0x02]
    c.esi = c.esi << (c.ecx & 31);  // 000CC1B9 shl esi, cl
    c.edi = c.edi + c.ecx * 1 + 0x1u;  // 000CC1BB lea edi, [edi+ecx*1+0x01]
    c.ecx = R32(c.esp + 0x28u);  // 000CC1BF mov ecx, [esp+0x28]
    W32(c.esp + 0x20u, c.eax);  // 000CC1C3 mov [esp+0x20], eax
    c.eax = uint32_t(R16(c.ecx + c.eax * 2));  // 000CC1C7 movzx eax, word ptr [ecx+eax*2]
    c.ecx = uint32_t(R8(c.edx + 0x1u));  // 000CC1CB movzx ecx, byte ptr [edx+0x01]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ecx));  // 000CC1CF imul eax, ecx
    c.edx = c.esi;  // 000CC1D2 mov edx, esi
    c.edx = uint32_t(int32_t(c.edx) >> 27u);  // 000CC1D4 sar edx, 0x1B
    c.eax = c.eax ^ c.edx;  // 000CC1D7 xor eax, edx
    c.ecx = c.esi;  // 000CC1D9 mov ecx, esi
    c.ecx = uint32_t(int32_t(c.ecx) >> 31u);  // 000CC1DB sar ecx, 0x1F
    c.eax = c.eax & 0xFFFFFFF0u;  // 000CC1DE and eax, 0xFFFFFFF0
    c.ecx = c.ecx << 4u;  // 000CC1E1 shl ecx, 0x04
    c.eax = c.eax - c.ecx;  // 000CC1E4 sub eax, ecx
    c.edx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 000CC1E6 movsx edx, ax
    if (c.eax != c.edx) {  // 000CC1EB jz 0x000CC1F8
        c.eax = uint32_t(int32_t(c.eax) >> 27u);  // 000CC1ED sar eax, 0x1B
        c.eax = c.eax & 0xFFFFFFF0u;  // 000CC1F0 and eax, 0xFFFFFFF0
        c.eax = c.eax ^ 0x7FF0u;  // 000CC1F3 xor eax, 0x7FF0
    }
    c.ecx = R32(c.esp + 0x14u);  // 000CC1F8 mov ecx, [esp+0x14]
    c.ecx = uint32_t(R8(c.ecx + c.ebp * 1));  // 000CC1FC movzx ecx, byte ptr [ecx+ebp*1]
    c.edx = R32(c.esp + 0x1Cu);  // 000CC200 mov edx, [esp+0x1C]
    W16(c.edx + c.ecx * 2, uint16_t((c.eax & 0xFFFF)));  // 000CC204 mov word ptr [edx+ecx*2], ax
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) ^ c.eax);  // 000CC208 xor [esp+0x10], eax
    c.esi = c.esi << 1u;  // 000CC20C shl esi, 0x01
    goto loc_000CC0C4;  // 000CC20E jmp 0x000CC0C4
loc_000CC213:
    c.eax = R32(c.esp + 0x18u);  // 000CC213 mov eax, [esp+0x18]
loc_000CC217:
    c.ecx = R32(c.esp + 0x10u);  // 000CC217 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x1Cu);  // 000CC21B mov edx, [esp+0x1C]
    c.ecx = c.ecx & 0x10u;  // 000CC21F and ecx, 0x10
    W16(c.edx + 0x7Eu, uint16_t(uint32_t(R16(c.edx + 0x7Eu)) ^ (c.ecx & 0xFFFF)));  // 000CC222 xor word ptr [edx+0x7E], cx
    c.edi = c.edi + 0x2u;  // 000CC226 add edi, 0x02
    W32(c.eax + 0x150u, c.edi);  // 000CC229 mov [eax+0x150], edi
    c.edi = Pop(c);  // 000CC22F pop edi
    c.edx = c.esi * 4;  // 000CC230 lea edx, [esi*4]
    c.esi = Pop(c);  // 000CC237 pop esi
    c.ebp = Pop(c);  // 000CC238 pop ebp
    W32(c.eax + 0x140u, c.ebx);  // 000CC239 mov [eax+0x140], ebx
    W32(c.eax + 0x14Cu, c.edx);  // 000CC23F mov [eax+0x14C], edx
    c.ebx = Pop(c);  // 000CC245 pop ebx
    c.esp = c.esp + 0x14u;  // 000CC246 add esp, 0x14
    return Ret(c, 0x4);  // 000CC249 ret 0x04
}

// MovieVid_ReadCoeffs_000CC250 (000CC250)
// MovieVid_Read*Coeffs: the block's (+0x154) coefficients until the end of block, each code's run stepping through
// the scan order (+0x2240, 64 bytes) and its level times the quantizer word of the coefficient (`quant`), an escape
// a run of six bits and a level of twelve; the levels' parity, from the block's first word (intra) or -1, flips the
// last word's bit 4. Returns the last run; `parity` the parity's bit 4, `bits` the bits held at the end
void MovieVid_ReadCoeffs_000CC250(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x14u;  // 000CC250 sub esp, 0x14
    c.eax = c.ecx;  // 000CC253 mov eax, ecx
    c.ecx = R32(c.eax + 0x2240u);  // 000CC255 mov ecx, [eax+0x2240]
    Push(c, c.ebx);  // 000CC25B push ebx
    c.ebx = R32(c.eax + 0x140u);  // 000CC25C mov ebx, [eax+0x140]
    W32(c.esp + 0x8u, c.ecx);  // 000CC262 mov [esp+0x08], ecx
    c.ecx = R32(c.eax + 0x154u);  // 000CC266 mov ecx, [eax+0x154]
    Push(c, c.ebp);  // 000CC26C push ebp
    W32(c.esp + 0x14u, c.ecx);  // 000CC26D mov [esp+0x14], ecx
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx)))));  // 000CC271 movsx ecx, word ptr [ecx]
    Push(c, c.esi);  // 000CC274 push esi
    c.esi = R32(c.eax + 0x14Cu);  // 000CC275 mov esi, [eax+0x14C]
    Push(c, c.edi);  // 000CC27B push edi
    c.edi = R32(c.eax + 0x150u);  // 000CC27C mov edi, [eax+0x150]
    c.ebp = 0u;  // 000CC282 xor ebp, ebp
    c.ecx = ~c.ecx;  // 000CC286 not ecx
    W32(c.esp + 0x18u, c.eax);  // 000CC288 mov [esp+0x18], eax
    W32(c.esp + 0x10u, c.ecx);  // 000CC28C mov [esp+0x10], ecx
    if (int32_t(c.edi) <= 0) goto loc_000CC2C0;  // 000CC290 jle 0x000CC2C0
    c.edx = uint32_t(R8(c.ebx));  // 000CC292 movzx edx, byte ptr [ebx]
    c.ecx = uint32_t(R8(c.ebx + 0x1u));  // 000CC295 movzx ecx, byte ptr [ebx+0x01]
    c.edx = c.edx ^ 0xA6u;  // 000CC299 xor edx, 0xA6
    c.edx = c.edx << 8u;  // 000CC29F shl edx, 0x08
    c.ecx = c.ecx ^ 0xA6u;  // 000CC2A2 xor ecx, 0xA6
    c.edx = c.edx | c.ecx;  // 000CC2A8 or edx, ecx
    c.ecx = c.edi;  // 000CC2AA mov ecx, edi
    c.edx = c.edx << (c.ecx & 31);  // 000CC2AC shl edx, cl
    c.ebx = c.ebx + 0x2u;  // 000CC2AE add ebx, 0x02
    c.esi = c.esi | c.edx;  // 000CC2B1 or esi, edx
    c.edi = c.edi - 0x10u;  // 000CC2B3 sub edi, 0x10
    goto loc_000CC2C0;  // 000CC2B6 jmp 0x000CC2C0
loc_000CC2B8:
    c.eax = R32(c.esp + 0x18u);  // 000CC2B8 mov eax, [esp+0x18]
    // 000CC2BC lea esp, [esp] (filler)
loc_000CC2C0:
    ua = c.esi; ub = 0x4000000u;
    c.edx = c.esi;  // 000CC2C6 mov edx, esi
    if (ua < ub) goto loc_000CC3B7;  // 000CC2C8 jb 0x000CC3B7
    c.edx = c.edx >> 24u;  // 000CC2CE shr edx, 0x18
    c.edx = c.edx - 0x4u;  // 000CC2D1 sub edx, 0x04
    c.ecx = uint32_t(R8(c.edx + c.edx * 2 + 0x7CEF90u));  // 000CC2D4 movzx ecx, byte ptr [edx+edx*2+0x7CEF90]
    c.edx = c.edx + c.edx * 2 + 0x7CEF90u;  // 000CC2DC lea edx, [edx+edx*2+0x7CEF90]
    c.ebp = c.ebp + c.ecx;  // 000CC2E3 add ebp, ecx
    if (int32_t(c.ebp) < int32_t(0x40u)) goto loc_000CC470;  // 000CC2E8 jl 0x000CC470
    c.edx = c.esi;  // 000CC2EE mov edx, esi
    c.edx = c.edx >> 20u;  // 000CC2F0 shr edx, 0x14
    c.edx = c.edx & 0x3Fu;  // 000CC2F3 and edx, 0x3F
    c.ebp = c.edx + c.ebp * 1 - 0x40u;  // 000CC2F6 lea ebp, [edx+ebp*1-0x40]
    if (int32_t(c.ebp) >= int32_t(0x40u)) goto loc_000CC4DA;  // 000CC2FD jnl 0x000CC4DA
    c.eax = R32(c.esp + 0x14u);  // 000CC303 mov eax, [esp+0x14]
    c.eax = uint32_t(R8(c.eax + c.ebp * 1));  // 000CC307 movzx eax, byte ptr [eax+ebp*1]
    c.edi = c.edi + 0xCu;  // 000CC30B add edi, 0x0C
    c.esi = c.esi << 12u;  // 000CC30E shl esi, 0x0C
    if (int32_t(c.edi) > 0) {  // 000CC313 jle 0x000CC339
        c.edx = uint32_t(R8(c.ebx));  // 000CC315 movzx edx, byte ptr [ebx]
        c.ecx = uint32_t(R8(c.ebx + 0x1u));  // 000CC318 movzx ecx, byte ptr [ebx+0x01]
        c.edx = c.edx ^ 0xA6u;  // 000CC31C xor edx, 0xA6
        c.edx = c.edx << 8u;  // 000CC322 shl edx, 0x08
        c.ecx = c.ecx ^ 0xA6u;  // 000CC325 xor ecx, 0xA6
        c.edx = c.edx | c.ecx;  // 000CC32B or edx, ecx
        c.ecx = c.edi;  // 000CC32D mov ecx, edi
        c.edx = c.edx << (c.ecx & 31);  // 000CC32F shl edx, cl
        c.ebx = c.ebx + 0x2u;  // 000CC331 add ebx, 0x02
        c.esi = c.esi | c.edx;  // 000CC334 or esi, edx
        c.edi = c.edi - 0x10u;  // 000CC336 sub edi, 0x10
    }
    c.edx = R32(c.esp + 0x28u);  // 000CC339 mov edx, [esp+0x28]
    c.eax = uint32_t(R16(c.edx + c.eax * 2));  // 000CC33D movzx eax, word ptr [edx+eax*2]
    c.ecx = c.esi;  // 000CC341 mov ecx, esi
    c.ecx = uint32_t(int32_t(c.ecx) >> 20u);  // 000CC343 sar ecx, 0x14
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ecx));  // 000CC346 imul eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000CC349 cdq
    c.edx = c.edx & 0xFu;  // 000CC34A and edx, 0x0F
    c.eax = c.eax + c.edx;  // 000CC34D add eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 4u);  // 000CC34F sar eax, 0x04
    c.eax = c.eax << 4u;  // 000CC352 shl eax, 0x04
    c.edx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 000CC355 movsx edx, ax
    if (c.eax != c.edx) {  // 000CC35A jz 0x000CC367
        c.eax = uint32_t(int32_t(c.eax) >> 27u);  // 000CC35C sar eax, 0x1B
        c.eax = c.eax & 0xFFFFFFF0u;  // 000CC35F and eax, 0xFFFFFFF0
        c.eax = c.eax ^ 0x7FF0u;  // 000CC362 xor eax, 0x7FF0
    }
    c.ecx = R32(c.esp + 0x14u);  // 000CC367 mov ecx, [esp+0x14]
    c.ecx = uint32_t(R8(c.ecx + c.ebp * 1));  // 000CC36B movzx ecx, byte ptr [ecx+ebp*1]
    c.edx = R32(c.esp + 0x1Cu);  // 000CC36F mov edx, [esp+0x1C]
    W16(c.edx + c.ecx * 2, uint16_t((c.eax & 0xFFFF)));  // 000CC373 mov word ptr [edx+ecx*2], ax
    c.ecx = R32(c.esp + 0x10u);  // 000CC377 mov ecx, [esp+0x10]
    c.ecx = c.ecx ^ c.eax;  // 000CC37B xor ecx, eax
    c.esi = c.esi << 12u;  // 000CC37D shl esi, 0x0C
    W32(c.esp + 0x10u, c.ecx);  // 000CC380 mov [esp+0x10], ecx
    c.edi = c.edi + 0xCu;  // 000CC384 add edi, 0x0C
loc_000CC387:
    if (int32_t(c.edi) <= 0) goto loc_000CC2B8;  // 000CC389 jle 0x000CC2B8
    c.eax = uint32_t(R8(c.ebx));  // 000CC38F movzx eax, byte ptr [ebx]
    c.ecx = uint32_t(R8(c.ebx + 0x1u));  // 000CC392 movzx ecx, byte ptr [ebx+0x01]
    c.eax = c.eax ^ 0xA6u;  // 000CC396 xor eax, 0xA6
    c.eax = c.eax << 8u;  // 000CC39B shl eax, 0x08
    c.ecx = c.ecx ^ 0xA6u;  // 000CC39E xor ecx, 0xA6
    c.eax = c.eax | c.ecx;  // 000CC3A4 or eax, ecx
    c.ecx = c.edi;  // 000CC3A6 mov ecx, edi
    c.eax = c.eax << (c.ecx & 31);  // 000CC3A8 shl eax, cl
    c.ebx = c.ebx + 0x2u;  // 000CC3AA add ebx, 0x02
    c.esi = c.esi | c.eax;  // 000CC3AD or esi, eax
    c.edi = c.edi - 0x10u;  // 000CC3AF sub edi, 0x10
    goto loc_000CC2B8;  // 000CC3B2 jmp 0x000CC2B8
loc_000CC3B7:
    if (c.esi >= 0x2000000u) {  // 000CC3BD jb 0x000CC3E4
        c.edx = c.edx >> 22u;  // 000CC3BF shr edx, 0x16
        c.edx = c.edx - 0x8u;  // 000CC3C2 sub edx, 0x08
        c.ecx = uint32_t(R8(c.edx + c.edx * 2 + 0x7CEF74u));  // 000CC3C5 movzx ecx, byte ptr [edx+edx*2+0x7CEF74]
        c.edx = c.edx + c.edx * 2 + 0x7CEF74u;  // 000CC3CD lea edx, [edx+edx*2+0x7CEF74]
        c.ebp = c.ebp + c.ecx;  // 000CC3D4 add ebp, ecx
        if (int32_t(c.ebp) >= int32_t(0x40u)) goto loc_000CC4DA;  // 000CC3D9 jnl 0x000CC4DA
        goto loc_000CC470;  // 000CC3DF jmp 0x000CC470
    }
    if (c.esi >= 0x800000u) {  // 000CC3EA jb 0x000CC40E
        c.edx = c.edx >> 19u;  // 000CC3EC shr edx, 0x13
        c.edx = c.edx - 0x10u;  // 000CC3EF sub edx, 0x10
        c.ecx = uint32_t(R8(c.edx + c.edx * 2 + 0x7CEDB0u));  // 000CC3F2 movzx ecx, byte ptr [edx+edx*2+0x7CEDB0]
        c.edx = c.edx + c.edx * 2 + 0x7CEDB0u;  // 000CC3FA lea edx, [edx+edx*2+0x7CEDB0]
        c.ebp = c.ebp + c.ecx;  // 000CC401 add ebp, ecx
        if (int32_t(c.ebp) >= int32_t(0x40u)) goto loc_000CC4DA;  // 000CC406 jnl 0x000CC4DA
        goto loc_000CC470;  // 000CC40C jmp 0x000CC470
    }
    if (c.esi >= 0x200000u) {  // 000CC414 jb 0x000CC438
        c.edx = c.edx >> 17u;  // 000CC416 shr edx, 0x11
        c.edx = c.edx - 0x10u;  // 000CC419 sub edx, 0x10
        c.ecx = uint32_t(R8(c.edx + c.edx * 2 + 0x7CED20u));  // 000CC41C movzx ecx, byte ptr [edx+edx*2+0x7CED20]
        c.edx = c.edx + c.edx * 2 + 0x7CED20u;  // 000CC424 lea edx, [edx+edx*2+0x7CED20]
        c.ebp = c.ebp + c.ecx;  // 000CC42B add ebp, ecx
        if (int32_t(c.ebp) >= int32_t(0x40u)) goto loc_000CC4DA;  // 000CC430 jnl 0x000CC4DA
        goto loc_000CC470;  // 000CC436 jmp 0x000CC470
    }
    c.eax = uint32_t(R8(c.ebx));  // 000CC438 movzx eax, byte ptr [ebx]
    c.ecx = uint32_t(R8(c.ebx + 0x1u));  // 000CC43B movzx ecx, byte ptr [ebx+0x01]
    c.eax = c.eax ^ 0xA6u;  // 000CC43F xor eax, 0xA6
    c.eax = c.eax << 8u;  // 000CC444 shl eax, 0x08
    c.ecx = c.ecx ^ 0xA6u;  // 000CC447 xor ecx, 0xA6
    c.eax = c.eax | c.ecx;  // 000CC44D or eax, ecx
    c.ecx = c.edi + 0x10u;  // 000CC44F lea ecx, [edi+0x10]
    c.eax = c.eax << (c.ecx & 31);  // 000CC452 shl eax, cl
    c.edx = c.edx >> 16u;  // 000CC454 shr edx, 0x10
    c.esi = c.esi << 16u;  // 000CC457 shl esi, 0x10
    c.edx = c.edx + c.edx * 2 + 0x7CECC0u;  // 000CC45A lea edx, [edx+edx*2+0x7CECC0]
    c.esi = c.esi | c.eax;  // 000CC461 or esi, eax
    c.eax = uint32_t(R8(c.edx));  // 000CC463 movzx eax, byte ptr [edx]
    c.ebp = c.ebp + c.eax;  // 000CC466 add ebp, eax
    c.ebx = c.ebx + 0x2u;  // 000CC468 add ebx, 0x02
    if (int32_t(c.ebp) >= int32_t(0x40u)) goto loc_000CC4D6;  // 000CC46E jnl 0x000CC4D6
loc_000CC470:
    c.ecx = R32(c.esp + 0x14u);  // 000CC470 mov ecx, [esp+0x14]
    c.eax = uint32_t(R8(c.ecx + c.ebp * 1));  // 000CC474 movzx eax, byte ptr [ecx+ebp*1]
    c.ecx = uint32_t(R8(c.edx + 0x2u));  // 000CC478 movzx ecx, byte ptr [edx+0x02]
    c.esi = c.esi << (c.ecx & 31);  // 000CC47C shl esi, cl
    c.edi = c.edi + c.ecx * 1 + 0x1u;  // 000CC47E lea edi, [edi+ecx*1+0x01]
    c.ecx = R32(c.esp + 0x28u);  // 000CC482 mov ecx, [esp+0x28]
    W32(c.esp + 0x20u, c.eax);  // 000CC486 mov [esp+0x20], eax
    c.eax = uint32_t(R16(c.ecx + c.eax * 2));  // 000CC48A movzx eax, word ptr [ecx+eax*2]
    c.ecx = uint32_t(R8(c.edx + 0x1u));  // 000CC48E movzx ecx, byte ptr [edx+0x01]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ecx));  // 000CC492 imul eax, ecx
    c.edx = c.esi;  // 000CC495 mov edx, esi
    c.edx = uint32_t(int32_t(c.edx) >> 27u);  // 000CC497 sar edx, 0x1B
    c.eax = c.eax ^ c.edx;  // 000CC49A xor eax, edx
    c.ecx = c.esi;  // 000CC49C mov ecx, esi
    c.ecx = uint32_t(int32_t(c.ecx) >> 31u);  // 000CC49E sar ecx, 0x1F
    c.eax = c.eax & 0xFFFFFFF0u;  // 000CC4A1 and eax, 0xFFFFFFF0
    c.ecx = c.ecx << 4u;  // 000CC4A4 shl ecx, 0x04
    c.eax = c.eax - c.ecx;  // 000CC4A7 sub eax, ecx
    c.edx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 000CC4A9 movsx edx, ax
    if (c.eax != c.edx) {  // 000CC4AE jz 0x000CC4BB
        c.eax = uint32_t(int32_t(c.eax) >> 27u);  // 000CC4B0 sar eax, 0x1B
        c.eax = c.eax & 0xFFFFFFF0u;  // 000CC4B3 and eax, 0xFFFFFFF0
        c.eax = c.eax ^ 0x7FF0u;  // 000CC4B6 xor eax, 0x7FF0
    }
    c.ecx = R32(c.esp + 0x14u);  // 000CC4BB mov ecx, [esp+0x14]
    c.ecx = uint32_t(R8(c.ecx + c.ebp * 1));  // 000CC4BF movzx ecx, byte ptr [ecx+ebp*1]
    c.edx = R32(c.esp + 0x1Cu);  // 000CC4C3 mov edx, [esp+0x1C]
    W16(c.edx + c.ecx * 2, uint16_t((c.eax & 0xFFFF)));  // 000CC4C7 mov word ptr [edx+ecx*2], ax
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) ^ c.eax);  // 000CC4CB xor [esp+0x10], eax
    c.esi = c.esi << 1u;  // 000CC4CF shl esi, 0x01
    goto loc_000CC387;  // 000CC4D1 jmp 0x000CC387
loc_000CC4D6:
    c.eax = R32(c.esp + 0x18u);  // 000CC4D6 mov eax, [esp+0x18]
loc_000CC4DA:
    c.ecx = R32(c.esp + 0x10u);  // 000CC4DA mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x1Cu);  // 000CC4DE mov edx, [esp+0x1C]
    c.ecx = c.ecx & 0x10u;  // 000CC4E2 and ecx, 0x10
    W16(c.edx + 0x7Eu, uint16_t(uint32_t(R16(c.edx + 0x7Eu)) ^ (c.ecx & 0xFFFF)));  // 000CC4E5 xor word ptr [edx+0x7E], cx
    c.esi = c.esi << 4u;  // 000CC4E9 shl esi, 0x04
    c.edi = c.edi + 0x4u;  // 000CC4EC add edi, 0x04
    W32(c.eax + 0x150u, c.edi);  // 000CC4EF mov [eax+0x150], edi
    c.edi = Pop(c);  // 000CC4F5 pop edi
    W32(c.eax + 0x14Cu, c.esi);  // 000CC4F6 mov [eax+0x14C], esi
    c.esi = Pop(c);  // 000CC4FC pop esi
    c.ebp = Pop(c);  // 000CC4FD pop ebp
    W32(c.eax + 0x140u, c.ebx);  // 000CC4FE mov [eax+0x140], ebx
    c.ebx = Pop(c);  // 000CC504 pop ebx
    c.esp = c.esp + 0x14u;  // 000CC505 add esp, 0x14
    return Ret(c, 0x4);  // 000CC508 ret 0x04
}

// MovieVid_ReadCoeffs_000CC510 (000CC510)
// MovieVid_Read*Coeffs: the block's (+0x154) coefficients until the end of block, each code's run stepping through
// the scan order (+0x2240, 64 bytes) and its level times the quantizer word of the coefficient (`quant`), an escape
// a run of six bits and a level of twelve; the levels' parity, from the block's first word (intra) or -1, flips the
// last word's bit 4. Returns the last run; `parity` the parity's bit 4, `bits` the bits held at the end
void MovieVid_ReadCoeffs_000CC510(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 000CC510 sub esp, 0x10
    Push(c, c.ebx);  // 000CC513 push ebx
    Push(c, c.ebp);  // 000CC514 push ebp
    c.edx = c.ecx;  // 000CC515 mov edx, ecx
    c.eax = R32(c.edx + 0x2240u);  // 000CC517 mov eax, [edx+0x2240]
    c.ecx = R32(c.edx + 0x154u);  // 000CC51D mov ecx, [edx+0x154]
    c.ebx = R32(c.edx + 0x140u);  // 000CC523 mov ebx, [edx+0x140]
    Push(c, c.esi);  // 000CC529 push esi
    c.esi = R32(c.edx + 0x14Cu);  // 000CC52A mov esi, [edx+0x14C]
    Push(c, c.edi);  // 000CC530 push edi
    c.edi = R32(c.edx + 0x150u);  // 000CC531 mov edi, [edx+0x150]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 000CC537 or ebp, 0xFFFFFFFF
    ua = c.edi;
    W32(c.esp + 0x18u, c.edx);  // 000CC53C mov [esp+0x18], edx
    W32(c.esp + 0x14u, c.eax);  // 000CC540 mov [esp+0x14], eax
    W32(c.esp + 0x1Cu, c.ecx);  // 000CC544 mov [esp+0x1C], ecx
    W32(c.esp + 0x10u, c.ebp);  // 000CC548 mov [esp+0x10], ebp
    if (int32_t(ua) > 0) {  // 000CC54C jle 0x000CC571
        c.eax = uint32_t(R8(c.ebx));  // 000CC54E movzx eax, byte ptr [ebx]
        c.ecx = uint32_t(R8(c.ebx + 0x1u));  // 000CC551 movzx ecx, byte ptr [ebx+0x01]
        c.eax = c.eax ^ 0xA6u;  // 000CC555 xor eax, 0xA6
        c.eax = c.eax << 8u;  // 000CC55A shl eax, 0x08
        c.ecx = c.ecx ^ 0xA6u;  // 000CC55D xor ecx, 0xA6
        c.eax = c.eax | c.ecx;  // 000CC563 or eax, ecx
        c.ecx = c.edi;  // 000CC565 mov ecx, edi
        c.eax = c.eax << (c.ecx & 31);  // 000CC567 shl eax, cl
        c.ebx = c.ebx + 0x2u;  // 000CC569 add ebx, 0x02
        c.esi = c.esi | c.eax;  // 000CC56C or esi, eax
        c.edi = c.edi - 0x10u;  // 000CC56E sub edi, 0x10
    }
    if (c.esi < 0x28000000u) goto loc_000CC58D;  // 000CC577 jb 0x000CC58D
    c.eax = c.esi;  // 000CC579 mov eax, esi
    c.eax = c.eax >> 27u;  // 000CC57B shr eax, 0x1B
    c.eax = c.eax - 0x5u;  // 000CC57E sub eax, 0x05
    c.eax = c.eax + c.eax * 2 + 0x7CEF20u;  // 000CC581 lea eax, [eax+eax*2+0x7CEF20]
    goto loc_000CC7ED;  // 000CC588 jmp 0x000CC7ED
loc_000CC58D:
    ua = c.esi; ub = 0x4000000u;
    c.eax = c.esi;  // 000CC593 mov eax, esi
    if (ua >= ub) {  // 000CC595 jb 0x000CC688
        c.eax = c.eax >> 24u;  // 000CC59B shr eax, 0x18
        c.eax = c.eax - 0x4u;  // 000CC59E sub eax, 0x04
        c.ecx = uint32_t(R8(c.eax + c.eax * 2 + 0x7CEE58u));  // 000CC5A1 movzx ecx, byte ptr [eax+eax*2+0x7CEE58]
        c.eax = c.eax + c.eax * 2 + 0x7CEE58u;  // 000CC5A9 lea eax, [eax+eax*2+0x7CEE58]
        c.ebp = c.ebp + c.ecx;  // 000CC5B0 add ebp, ecx
        if (int32_t(c.ebp) < int32_t(0x40u)) goto loc_000CC746;  // 000CC5B5 jl 0x000CC746
        c.eax = c.esi;  // 000CC5BB mov eax, esi
        c.eax = c.eax >> 20u;  // 000CC5BD shr eax, 0x14
        c.eax = c.eax & 0x3Fu;  // 000CC5C0 and eax, 0x3F
        c.ebp = c.eax + c.ebp * 1 - 0x40u;  // 000CC5C3 lea ebp, [eax+ebp*1-0x40]
        if (int32_t(c.ebp) >= int32_t(0x40u)) goto loc_000CC801;  // 000CC5CA jnl 0x000CC801
        c.ecx = R32(c.esp + 0x14u);  // 000CC5D0 mov ecx, [esp+0x14]
        c.edx = uint32_t(R8(c.ecx + c.ebp * 1));  // 000CC5D4 movzx edx, byte ptr [ecx+ebp*1]
        c.edi = c.edi + 0xCu;  // 000CC5D8 add edi, 0x0C
        c.esi = c.esi << 12u;  // 000CC5DB shl esi, 0x0C
        if (int32_t(c.edi) > 0) {  // 000CC5E0 jle 0x000CC605
            c.eax = uint32_t(R8(c.ebx));  // 000CC5E2 movzx eax, byte ptr [ebx]
            c.ecx = uint32_t(R8(c.ebx + 0x1u));  // 000CC5E5 movzx ecx, byte ptr [ebx+0x01]
            c.eax = c.eax ^ 0xA6u;  // 000CC5E9 xor eax, 0xA6
            c.eax = c.eax << 8u;  // 000CC5EE shl eax, 0x08
            c.ecx = c.ecx ^ 0xA6u;  // 000CC5F1 xor ecx, 0xA6
            c.eax = c.eax | c.ecx;  // 000CC5F7 or eax, ecx
            c.ecx = c.edi;  // 000CC5F9 mov ecx, edi
            c.eax = c.eax << (c.ecx & 31);  // 000CC5FB shl eax, cl
            c.ebx = c.ebx + 0x2u;  // 000CC5FD add ebx, 0x02
            c.esi = c.esi | c.eax;  // 000CC600 or esi, eax
            c.edi = c.edi - 0x10u;  // 000CC602 sub edi, 0x10
        }
        c.eax = c.esi;  // 000CC605 mov eax, esi
        c.eax = uint32_t(int32_t(c.eax) >> 31u);  // 000CC607 sar eax, 0x1F
        c.ecx = c.esi;  // 000CC60A mov ecx, esi
        c.ecx = uint32_t(int32_t(c.ecx) >> 20u);  // 000CC60C sar ecx, 0x14
        c.eax = c.eax + c.ecx;  // 000CC60F add eax, ecx
        c.ecx = R32(c.esp + 0x24u);  // 000CC611 mov ecx, [esp+0x24]
        c.edx = uint32_t(R16(c.ecx + c.edx * 2));  // 000CC615 movzx edx, word ptr [ecx+edx*2]
        c.eax = c.eax + c.eax * 1 + 0x1u;  // 000CC619 lea eax, [eax+eax*1+0x01]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.edx));  // 000CC61D imul eax, edx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000CC620 cdq
        c.edx = c.edx & 0x1Fu;  // 000CC621 and edx, 0x1F
        c.eax = c.eax + c.edx;  // 000CC624 add eax, edx
        c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 000CC626 sar eax, 0x05
        c.eax = c.eax << 4u;  // 000CC629 shl eax, 0x04
        c.ecx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 000CC62C movsx ecx, ax
        if (c.eax != c.ecx) {  // 000CC631 jz 0x000CC63E
            c.eax = uint32_t(int32_t(c.eax) >> 27u);  // 000CC633 sar eax, 0x1B
            c.eax = c.eax & 0xFFFFFFF0u;  // 000CC636 and eax, 0xFFFFFFF0
            c.eax = c.eax ^ 0x7FF0u;  // 000CC639 xor eax, 0x7FF0
        }
        c.edx = R32(c.esp + 0x14u);  // 000CC63E mov edx, [esp+0x14]
        c.ecx = uint32_t(R8(c.edx + c.ebp * 1));  // 000CC642 movzx ecx, byte ptr [edx+ebp*1]
        c.edx = R32(c.esp + 0x1Cu);  // 000CC646 mov edx, [esp+0x1C]
        W16(c.edx + c.ecx * 2, uint16_t((c.eax & 0xFFFF)));  // 000CC64A mov word ptr [edx+ecx*2], ax
        c.ecx = R32(c.esp + 0x10u);  // 000CC64E mov ecx, [esp+0x10]
        c.ecx = c.ecx ^ c.eax;  // 000CC652 xor ecx, eax
        c.edi = c.edi + 0xCu;  // 000CC654 add edi, 0x0C
        c.esi = c.esi << 12u;  // 000CC657 shl esi, 0x0C
        ua = c.edi;
        W32(c.esp + 0x10u, c.ecx);  // 000CC65C mov [esp+0x10], ecx
        if (int32_t(ua) <= 0) goto loc_000CC7CE;  // 000CC660 jle 0x000CC7CE
        c.eax = uint32_t(R8(c.ebx));  // 000CC666 movzx eax, byte ptr [ebx]
        c.ecx = uint32_t(R8(c.ebx + 0x1u));  // 000CC669 movzx ecx, byte ptr [ebx+0x01]
        c.eax = c.eax ^ 0xA6u;  // 000CC66D xor eax, 0xA6
        c.eax = c.eax << 8u;  // 000CC672 shl eax, 0x08
        c.ecx = c.ecx ^ 0xA6u;  // 000CC675 xor ecx, 0xA6
        c.eax = c.eax | c.ecx;  // 000CC67B or eax, ecx
        c.ecx = c.edi;  // 000CC67D mov ecx, edi
        c.eax = c.eax << (c.ecx & 31);  // 000CC67F shl eax, cl
        c.esi = c.esi | c.eax;  // 000CC681 or esi, eax
        goto loc_000CC7C8;  // 000CC683 jmp 0x000CC7C8
    }
    if (c.esi >= 0x2000000u) {  // 000CC68E jb 0x000CC6B5
        c.eax = c.eax >> 22u;  // 000CC690 shr eax, 0x16
        c.eax = c.eax - 0x8u;  // 000CC693 sub eax, 0x08
        c.ecx = uint32_t(R8(c.eax + c.eax * 2 + 0x7CEE40u));  // 000CC696 movzx ecx, byte ptr [eax+eax*2+0x7CEE40]
        c.eax = c.eax + c.eax * 2 + 0x7CEE40u;  // 000CC69E lea eax, [eax+eax*2+0x7CEE40]
        c.ebp = c.ebp + c.ecx;  // 000CC6A5 add ebp, ecx
        if (int32_t(c.ebp) >= int32_t(0x40u)) goto loc_000CC801;  // 000CC6AA jnl 0x000CC801
        goto loc_000CC746;  // 000CC6B0 jmp 0x000CC746
    }
    if (c.esi >= 0x800000u) {  // 000CC6BB jb 0x000CC6DF
        c.eax = c.eax >> 19u;  // 000CC6BD shr eax, 0x13
        c.eax = c.eax - 0x10u;  // 000CC6C0 sub eax, 0x10
        c.ecx = uint32_t(R8(c.eax + c.eax * 2 + 0x7CEDB0u));  // 000CC6C3 movzx ecx, byte ptr [eax+eax*2+0x7CEDB0]
        c.eax = c.eax + c.eax * 2 + 0x7CEDB0u;  // 000CC6CB lea eax, [eax+eax*2+0x7CEDB0]
        c.ebp = c.ebp + c.ecx;  // 000CC6D2 add ebp, ecx
        if (int32_t(c.ebp) >= int32_t(0x40u)) goto loc_000CC801;  // 000CC6D7 jnl 0x000CC801
        goto loc_000CC746;  // 000CC6DD jmp 0x000CC746
    }
    if (c.esi >= 0x200000u) {  // 000CC6E5 jb 0x000CC709
        c.eax = c.eax >> 17u;  // 000CC6E7 shr eax, 0x11
        c.eax = c.eax - 0x10u;  // 000CC6EA sub eax, 0x10
        c.ecx = uint32_t(R8(c.eax + c.eax * 2 + 0x7CED20u));  // 000CC6ED movzx ecx, byte ptr [eax+eax*2+0x7CED20]
        c.eax = c.eax + c.eax * 2 + 0x7CED20u;  // 000CC6F5 lea eax, [eax+eax*2+0x7CED20]
        c.ebp = c.ebp + c.ecx;  // 000CC6FC add ebp, ecx
        if (int32_t(c.ebp) >= int32_t(0x40u)) goto loc_000CC801;  // 000CC701 jnl 0x000CC801
        goto loc_000CC746;  // 000CC707 jmp 0x000CC746
    }
    c.edx = uint32_t(R8(c.ebx));  // 000CC709 movzx edx, byte ptr [ebx]
    c.ecx = uint32_t(R8(c.ebx + 0x1u));  // 000CC70C movzx ecx, byte ptr [ebx+0x01]
    c.edx = c.edx ^ 0xA6u;  // 000CC710 xor edx, 0xA6
    c.edx = c.edx << 8u;  // 000CC716 shl edx, 0x08
    c.ecx = c.ecx ^ 0xA6u;  // 000CC719 xor ecx, 0xA6
    c.edx = c.edx | c.ecx;  // 000CC71F or edx, ecx
    c.ecx = c.edi + 0x10u;  // 000CC721 lea ecx, [edi+0x10]
    c.edx = c.edx << (c.ecx & 31);  // 000CC724 shl edx, cl
    c.eax = c.eax >> 16u;  // 000CC726 shr eax, 0x10
    c.esi = c.esi << 16u;  // 000CC729 shl esi, 0x10
    c.eax = c.eax + c.eax * 2 + 0x7CECC0u;  // 000CC72C lea eax, [eax+eax*2+0x7CECC0]
    c.esi = c.esi | c.edx;  // 000CC733 or esi, edx
    c.edx = uint32_t(R8(c.eax));  // 000CC735 movzx edx, byte ptr [eax]
    c.ebp = c.ebp + c.edx;  // 000CC738 add ebp, edx
    c.ebx = c.ebx + 0x2u;  // 000CC73A add ebx, 0x02
    if (int32_t(c.ebp) >= int32_t(0x40u)) goto loc_000CC7FD;  // 000CC740 jnl 0x000CC7FD
loc_000CC746:
    c.ecx = R32(c.esp + 0x14u);  // 000CC746 mov ecx, [esp+0x14]
    c.edx = uint32_t(R8(c.ecx + c.ebp * 1));  // 000CC74A movzx edx, byte ptr [ecx+ebp*1]
    c.ecx = uint32_t(R8(c.eax + 0x2u));  // 000CC74E movzx ecx, byte ptr [eax+0x02]
    c.eax = uint32_t(R8(c.eax + 0x1u));  // 000CC752 movzx eax, byte ptr [eax+0x01]
    c.esi = c.esi << (c.ecx & 31);  // 000CC756 shl esi, cl
    c.edi = c.edi + c.ecx * 1 + 0x1u;  // 000CC758 lea edi, [edi+ecx*1+0x01]
    c.ecx = R32(c.esp + 0x24u);  // 000CC75C mov ecx, [esp+0x24]
    c.ecx = uint32_t(R16(c.ecx + c.edx * 2));  // 000CC760 movzx ecx, word ptr [ecx+edx*2]
    c.eax = c.eax + c.eax * 1 + 0x1u;  // 000CC764 lea eax, [eax+eax*1+0x01]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ecx));  // 000CC768 imul eax, ecx
    c.ecx = c.esi;  // 000CC76B mov ecx, esi
    c.ecx = uint32_t(int32_t(c.ecx) >> 26u);  // 000CC76D sar ecx, 0x1A
    c.eax = c.eax ^ c.ecx;  // 000CC770 xor eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 000CC772 sar eax, 0x01
    c.ecx = c.esi;  // 000CC774 mov ecx, esi
    c.ecx = uint32_t(int32_t(c.ecx) >> 31u);  // 000CC776 sar ecx, 0x1F
    c.ecx = c.ecx << 4u;  // 000CC779 shl ecx, 0x04
    c.eax = c.eax & 0xFFFFFFF0u;  // 000CC77C and eax, 0xFFFFFFF0
    c.eax = c.eax - c.ecx;  // 000CC77F sub eax, ecx
    c.ecx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 000CC781 movsx ecx, ax
    if (c.eax != c.ecx) {  // 000CC786 jz 0x000CC793
        c.eax = uint32_t(int32_t(c.eax) >> 27u);  // 000CC788 sar eax, 0x1B
        c.eax = c.eax & 0xFFFFFFF0u;  // 000CC78B and eax, 0xFFFFFFF0
        c.eax = c.eax ^ 0x7FF0u;  // 000CC78E xor eax, 0x7FF0
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 000CC793 mov ecx, [esp+0x1C]
    W16(c.ecx + c.edx * 2, uint16_t((c.eax & 0xFFFF)));  // 000CC797 mov word ptr [ecx+edx*2], ax
    c.edx = R32(c.esp + 0x10u);  // 000CC79B mov edx, [esp+0x10]
    c.edx = c.edx ^ c.eax;  // 000CC79F xor edx, eax
    c.esi = c.esi << 1u;  // 000CC7A1 shl esi, 0x01
    ua = c.edi;
    W32(c.esp + 0x10u, c.edx);  // 000CC7A5 mov [esp+0x10], edx
    if (int32_t(ua) <= 0) goto loc_000CC7CE;  // 000CC7A9 jle 0x000CC7CE
    c.edx = uint32_t(R8(c.ebx));  // 000CC7AB movzx edx, byte ptr [ebx]
    c.eax = uint32_t(R8(c.ebx + 0x1u));  // 000CC7AE movzx eax, byte ptr [ebx+0x01]
    c.edx = c.edx ^ 0xA6u;  // 000CC7B2 xor edx, 0xA6
    c.edx = c.edx << 8u;  // 000CC7B8 shl edx, 0x08
    c.eax = c.eax ^ 0xA6u;  // 000CC7BB xor eax, 0xA6
    c.edx = c.edx | c.eax;  // 000CC7C0 or edx, eax
    c.ecx = c.edi;  // 000CC7C2 mov ecx, edi
    c.edx = c.edx << (c.ecx & 31);  // 000CC7C4 shl edx, cl
    c.esi = c.esi | c.edx;  // 000CC7C6 or esi, edx
loc_000CC7C8:
    c.ebx = c.ebx + 0x2u;  // 000CC7C8 add ebx, 0x02
    c.edi = c.edi - 0x10u;  // 000CC7CB sub edi, 0x10
loc_000CC7CE:
    ua = c.esi; ub = 0x28000000u;
    c.edx = R32(c.esp + 0x18u);  // 000CC7D4 mov edx, [esp+0x18]
    if (ua < ub) goto loc_000CC58D;  // 000CC7D8 jb 0x000CC58D
    c.eax = c.esi;  // 000CC7DE mov eax, esi
    c.eax = c.eax >> 27u;  // 000CC7E0 shr eax, 0x1B
    c.eax = c.eax - 0x5u;  // 000CC7E3 sub eax, 0x05
    c.eax = c.eax + c.eax * 2 + 0x7CEEC8u;  // 000CC7E6 lea eax, [eax+eax*2+0x7CEEC8]
loc_000CC7ED:
    c.ecx = uint32_t(R8(c.eax));  // 000CC7ED movzx ecx, byte ptr [eax]
    c.ebp = c.ebp + c.ecx;  // 000CC7F0 add ebp, ecx
    if (int32_t(c.ebp) < int32_t(0x40u)) goto loc_000CC746;  // 000CC7F5 jl 0x000CC746
    goto loc_000CC801;  // 000CC7FB jmp 0x000CC801
loc_000CC7FD:
    c.edx = R32(c.esp + 0x18u);  // 000CC7FD mov edx, [esp+0x18]
loc_000CC801:
    c.eax = R32(c.esp + 0x10u);  // 000CC801 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x1Cu);  // 000CC805 mov ecx, [esp+0x1C]
    c.eax = c.eax & 0x10u;  // 000CC809 and eax, 0x10
    W16(c.ecx + 0x7Eu, uint16_t(uint32_t(R16(c.ecx + 0x7Eu)) ^ (c.eax & 0xFFFF)));  // 000CC80C xor word ptr [ecx+0x7E], ax
    c.edi = c.edi + 0x2u;  // 000CC810 add edi, 0x02
    c.eax = c.esi * 4;  // 000CC813 lea eax, [esi*4]
    W32(c.edx + 0x150u, c.edi);  // 000CC81A mov [edx+0x150], edi
    c.edi = Pop(c);  // 000CC820 pop edi
    c.esi = Pop(c);  // 000CC821 pop esi
    W32(c.edx + 0x14Cu, c.eax);  // 000CC822 mov [edx+0x14C], eax
    c.eax = c.ebp;  // 000CC828 mov eax, ebp
    c.ebp = Pop(c);  // 000CC82A pop ebp
    W32(c.edx + 0x140u, c.ebx);  // 000CC82B mov [edx+0x140], ebx
    c.ebx = Pop(c);  // 000CC831 pop ebx
    c.esp = c.esp + 0x10u;  // 000CC832 add esp, 0x10
    return Ret(c, 0x4);  // 000CC835 ret 0x04
}

// MovieVid_PredictFrameMotion (000CC840)
// MovieVid_PredictFrameMotion: a frame macroblock's motion read and predicted: the horizontal then vertical motion
// deltas (MovieVid_ReadMotionDelta 0xcea00, each with its f-code +0x30, +0x34; the bit reader refilled before each)
// added to the motion's vectors and wrapped to 5 + f-code bits (+0x20 and +0x28 x, +0x24 and +0x2c y), then the
// macroblock predicted from them as MovieVid_PredictLastMotion does. The motion argument's slot ends as the chroma's
// vertical vector, as the game's code leaves it
void MovieVid_PredictFrameMotion(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 000CC840 sub esp, 0x08
    Push(c, c.ebx);  // 000CC843 push ebx
    Push(c, c.ebp);  // 000CC844 push ebp
    Push(c, c.esi);  // 000CC845 push esi
    c.esi = c.ecx;  // 000CC846 mov esi, ecx
    c.ecx = R32(c.esi + 0x150u);  // 000CC848 mov ecx, [esi+0x150]
    ua = c.ecx;
    Push(c, c.edi);  // 000CC850 push edi
    if (int32_t(ua) > 0) {  // 000CC851 jle 0x000CC893
        c.eax = R32(c.esi + 0x140u);  // 000CC853 mov eax, [esi+0x140]
        c.edx = uint32_t(R8(c.eax));  // 000CC859 movzx edx, byte ptr [eax]
        c.edi = uint32_t(R8(c.eax + 0x1u));  // 000CC85C movzx edi, byte ptr [eax+0x01]
        c.edx = c.edx ^ 0xA6u;  // 000CC860 xor edx, 0xA6
        c.edi = c.edi ^ 0xA6u;  // 000CC866 xor edi, 0xA6
        c.edx = c.edx << 8u;  // 000CC86C shl edx, 0x08
        c.edx = c.edx | c.edi;  // 000CC86F or edx, edi
        c.edi = R32(c.esi + 0x14Cu);  // 000CC871 mov edi, [esi+0x14C]
        c.edx = c.edx << (c.ecx & 31);  // 000CC877 shl edx, cl
        c.eax = c.eax + 0x2u;  // 000CC879 add eax, 0x02
        W32(c.esi + 0x140u, c.eax);  // 000CC87C mov [esi+0x140], eax
        c.edi = c.edi | c.edx;  // 000CC882 or edi, edx
        c.ecx = c.ecx + 0xFFFFFFF0u;  // 000CC884 add ecx, 0xFFFFFFF0
        W32(c.esi + 0x14Cu, c.edi);  // 000CC887 mov [esi+0x14C], edi
        W32(c.esi + 0x150u, c.ecx);  // 000CC88D mov [esi+0x150], ecx
    }
    c.edi = R32(c.esp + 0x1Cu);  // 000CC893 mov edi, [esp+0x1C]
    c.eax = R32(c.edi + 0x30u);  // 000CC897 mov eax, [edi+0x30]
    Push(c, c.eax);  // 000CC89A push eax
    c.ecx = c.esi;  // 000CC89B mov ecx, esi
    CallAt(c, 0x000CEA00, 0x000CC8A2);  // 000CC89D call 0x000CEA00
    c.ecx = R32(c.edi + 0x20u);  // 000CC8A2 mov ecx, [edi+0x20]
    c.edx = R32(c.edi + 0x30u);  // 000CC8A5 mov edx, [edi+0x30]
    c.eax = c.eax + c.ecx;  // 000CC8A8 add eax, ecx
    c.ecx = 0x1Bu;  // 000CC8AA mov ecx, 0x1B
    c.ecx = c.ecx - c.edx;  // 000CC8AF sub ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 000CC8B1 shl eax, cl
    c.eax = uint32_t(int32_t(c.eax) >> (c.ecx & 31));  // 000CC8B3 sar eax, cl
    c.ebx = c.eax;  // 000CC8B5 mov ebx, eax
    W32(c.edi + 0x20u, c.ebx);  // 000CC8B7 mov [edi+0x20], ebx
    W32(c.edi + 0x28u, c.ebx);  // 000CC8BA mov [edi+0x28], ebx
    c.ecx = R32(c.esi + 0x150u);  // 000CC8BD mov ecx, [esi+0x150]
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.ebx);  // 000CC8C5 mov [esp+0x1C], ebx
    if (int32_t(ua) > 0) {  // 000CC8C9 jle 0x000CC90B
        c.eax = R32(c.esi + 0x140u);  // 000CC8CB mov eax, [esi+0x140]
        c.edx = uint32_t(R8(c.eax));  // 000CC8D1 movzx edx, byte ptr [eax]
        c.ebp = uint32_t(R8(c.eax + 0x1u));  // 000CC8D4 movzx ebp, byte ptr [eax+0x01]
        c.edx = c.edx ^ 0xA6u;  // 000CC8D8 xor edx, 0xA6
        c.ebp = c.ebp ^ 0xA6u;  // 000CC8DE xor ebp, 0xA6
        c.edx = c.edx << 8u;  // 000CC8E4 shl edx, 0x08
        c.edx = c.edx | c.ebp;  // 000CC8E7 or edx, ebp
        c.ebp = R32(c.esi + 0x14Cu);  // 000CC8E9 mov ebp, [esi+0x14C]
        c.edx = c.edx << (c.ecx & 31);  // 000CC8EF shl edx, cl
        c.eax = c.eax + 0x2u;  // 000CC8F1 add eax, 0x02
        W32(c.esi + 0x140u, c.eax);  // 000CC8F4 mov [esi+0x140], eax
        c.ebp = c.ebp | c.edx;  // 000CC8FA or ebp, edx
        c.ecx = c.ecx + 0xFFFFFFF0u;  // 000CC8FC add ecx, 0xFFFFFFF0
        W32(c.esi + 0x14Cu, c.ebp);  // 000CC8FF mov [esi+0x14C], ebp
        W32(c.esi + 0x150u, c.ecx);  // 000CC905 mov [esi+0x150], ecx
    }
    c.eax = R32(c.edi + 0x34u);  // 000CC90B mov eax, [edi+0x34]
    Push(c, c.eax);  // 000CC90E push eax
    c.ecx = c.esi;  // 000CC90F mov ecx, esi
    CallAt(c, 0x000CEA00, 0x000CC916);  // 000CC911 call 0x000CEA00
    c.ecx = R32(c.edi + 0x24u);  // 000CC916 mov ecx, [edi+0x24]
    c.edx = R32(c.edi + 0x34u);  // 000CC919 mov edx, [edi+0x34]
    c.eax = c.eax + c.ecx;  // 000CC91C add eax, ecx
    c.ecx = 0x1Bu;  // 000CC91E mov ecx, 0x1B
    c.ecx = c.ecx - c.edx;  // 000CC923 sub ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 000CC925 shl eax, cl
    c.eax = uint32_t(int32_t(c.eax) >> (c.ecx & 31));  // 000CC927 sar eax, cl
    c.ebp = c.eax;  // 000CC929 mov ebp, eax
    W32(c.edi + 0x24u, c.ebp);  // 000CC92B mov [edi+0x24], ebp
    W32(c.edi + 0x2Cu, c.ebp);  // 000CC92E mov [edi+0x2C], ebp
    c.eax = R32(c.esi + 0x21F4u);  // 000CC931 mov eax, [esi+0x21F4]
    c.edx = R32(c.esi + 0x2218u);  // 000CC937 mov edx, [esi+0x2218]
    c.ecx = c.eax + c.eax * 1;  // 000CC93D lea ecx, [eax+eax*1]
    W32(c.esp + 0x10u, c.ecx);  // 000CC940 mov [esp+0x10], ecx
    c.ecx = c.ecx + c.ebx;  // 000CC944 add ecx, ebx
    c.ebx = R32(c.esi + 0x2208u);  // 000CC946 mov ebx, [esi+0x2208]
    c.edx = c.edx << 1u;  // 000CC94C shl edx, 0x01
    ua = c.ecx; ub = c.ebx;
    W32(c.esp + 0x14u, c.edx);  // 000CC950 mov [esp+0x14], edx
    c.eax = c.edx + c.ebp * 1;  // 000CC954 lea eax, [edx+ebp*1]
    if (int32_t(ua) > int32_t(ub)) {  // 000CC957 jle 0x000CC973
        c.edx = 0u;  // 000CC959 xor edx, edx
        SetLow8(c.edx, (int32_t(c.ecx) < 0) ? 1u : 0u);  // 000CC95D setl dl
        c.edx = c.edx - 1u;  // 000CC960 dec edx
        c.edx = c.edx & c.ebx;  // 000CC961 and edx, ebx
        c.ebx = R32(c.esp + 0x10u);  // 000CC963 mov ebx, [esp+0x10]
        c.ecx = c.edx;  // 000CC967 mov ecx, edx
        c.edx = c.edx - c.ebx;  // 000CC969 sub edx, ebx
        W32(c.esp + 0x1Cu, c.edx);  // 000CC96B mov [esp+0x1C], edx
        c.edx = R32(c.esp + 0x14u);  // 000CC96F mov edx, [esp+0x14]
    }
    if (int32_t(c.eax) > int32_t(R32(c.esi + 0x2214u))) {  // 000CC979 jle 0x000CC991
        c.ebp = R32(c.esi + 0x2214u);  // 000CC97B mov ebp, [esi+0x2214]
        c.ebx = 0u;  // 000CC981 xor ebx, ebx
        SetLow8(c.ebx, (int32_t(c.eax) < 0) ? 1u : 0u);  // 000CC985 setl bl
        c.ebx = c.ebx - 1u;  // 000CC988 dec ebx
        c.ebx = c.ebx & c.ebp;  // 000CC989 and ebx, ebp
        c.eax = c.ebx;  // 000CC98B mov eax, ebx
        c.ebp = c.eax;  // 000CC98D mov ebp, eax
        c.ebp = c.ebp - c.edx;  // 000CC98F sub ebp, edx
    }
    c.ebx = c.eax;  // 000CC991 mov ebx, eax
    c.edx = c.ecx;  // 000CC993 mov edx, ecx
    c.edx = c.edx & 0x1u;  // 000CC995 and edx, 0x01
    c.ebx = c.ebx & 0x1u;  // 000CC998 and ebx, 0x01
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 000CC99B sar eax, 0x01
    c.ebx = c.ebx << 1u;  // 000CC99D shl ebx, 0x01
    c.ebx = c.ebx | c.edx;  // 000CC99F or ebx, edx
    c.edx = R32(c.esi + 0x21F8u);  // 000CC9A1 mov edx, [esi+0x21F8]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.edx));  // 000CC9A7 imul eax, edx
    Push(c, 0x10u);  // 000CC9AA push 0x10
    Push(c, c.edx);  // 000CC9AC push edx
    c.edx = R32(c.edi);  // 000CC9AD mov edx, [edi]
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CC9AF sar ecx, 0x01
    c.eax = c.eax + c.ecx;  // 000CC9B1 add eax, ecx
    c.ecx = R32(c.esp + 0x28u);  // 000CC9B3 mov ecx, [esp+0x28]
    c.eax = c.eax + c.edx;  // 000CC9B7 add eax, edx
    c.edx = R32(c.esi + 0x21F4u);  // 000CC9B9 mov edx, [esi+0x21F4]
    Push(c, c.eax);  // 000CC9BF push eax
    c.eax = R32(c.esi + 0x221Cu);  // 000CC9C0 mov eax, [esi+0x221C]
    c.eax = c.eax + c.edx;  // 000CC9C6 add eax, edx
    Push(c, c.eax);  // 000CC9C8 push eax
    CallAt(c, R32(c.ecx + c.ebx * 4), 0x000CC9CC);  // 000CC9C9 call [ecx+ebx*4]
    c.eax = R32(c.esp + 0x2Cu);  // 000CC9CC mov eax, [esp+0x2C]
    c.ebx = R32(c.esi + 0x2218u);  // 000CC9D0 mov ebx, [esi+0x2218]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000CC9D6 cdq
    c.eax = c.eax - c.edx;  // 000CC9D7 sub eax, edx
    c.ecx = c.eax;  // 000CC9D9 mov ecx, eax
    c.eax = c.ebp;  // 000CC9DB mov eax, ebp
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000CC9DD cdq
    c.eax = c.eax - c.edx;  // 000CC9DE sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 000CC9E0 sar eax, 0x01
    W32(c.esp + 0x2Cu, c.eax);  // 000CC9E2 mov [esp+0x2C], eax
    c.ebx = c.ebx + R32(c.esp + 0x2Cu);  // 000CC9E6 add ebx, [esp+0x2C]
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CC9EA sar ecx, 0x01
    c.ebp = c.eax;  // 000CC9EC mov ebp, eax
    c.eax = R32(c.esi + 0x21FCu);  // 000CC9EE mov eax, [esi+0x21FC]
    c.edx = c.ecx;  // 000CC9F4 mov edx, ecx
    c.ebx = uint32_t(int32_t(c.ebx) >> 1u);  // 000CC9F6 sar ebx, 0x01
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(c.eax));  // 000CC9F8 imul ebx, eax
    c.edx = c.edx & 0x1u;  // 000CC9FB and edx, 0x01
    c.ebp = c.ebp & 0x1u;  // 000CC9FE and ebp, 0x01
    c.ebp = c.ebp << 1u;  // 000CCA01 shl ebp, 0x01
    c.ebp = c.ebp | c.edx;  // 000CCA03 or ebp, edx
    c.edx = R32(c.esi + 0x21F4u);  // 000CCA05 mov edx, [esi+0x21F4]
    c.ecx = c.ecx + c.edx;  // 000CCA0B add ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CCA0D sar ecx, 0x01
    Push(c, 0x8u);  // 000CCA0F push 0x08
    Push(c, c.eax);  // 000CCA11 push eax
    c.eax = R32(c.edi + 0x4u);  // 000CCA12 mov eax, [edi+0x04]
    c.ebx = c.ebx + c.ecx;  // 000CCA15 add ebx, ecx
    c.ecx = R32(c.esi + 0x2220u);  // 000CCA17 mov ecx, [esi+0x2220]
    c.eax = c.eax + c.ebx;  // 000CCA1D add eax, ebx
    c.edx = uint32_t(int32_t(c.edx) >> 1u);  // 000CCA1F sar edx, 0x01
    c.edx = c.edx + c.ecx;  // 000CCA21 add edx, ecx
    c.ecx = R32(c.esp + 0x38u);  // 000CCA23 mov ecx, [esp+0x38]
    Push(c, c.eax);  // 000CCA27 push eax
    Push(c, c.edx);  // 000CCA28 push edx
    CallAt(c, R32(c.ecx + c.ebp * 4 + 0x10u), 0x000CCA2D);  // 000CCA29 call [ecx+ebp*4+0x10]
    c.edx = R32(c.esi + 0x21FCu);  // 000CCA2D mov edx, [esi+0x21FC]
    c.eax = R32(c.edi + 0x8u);  // 000CCA33 mov eax, [edi+0x08]
    c.ecx = R32(c.esi + 0x21F4u);  // 000CCA36 mov ecx, [esi+0x21F4]
    c.edi = R32(c.esi + 0x2224u);  // 000CCA3C mov edi, [esi+0x2224]
    Push(c, 0x8u);  // 000CCA42 push 0x08
    Push(c, c.edx);  // 000CCA44 push edx
    c.edx = R32(c.esp + 0x48u);  // 000CCA45 mov edx, [esp+0x48]
    c.eax = c.eax + c.ebx;  // 000CCA49 add eax, ebx
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CCA4B sar ecx, 0x01
    Push(c, c.eax);  // 000CCA4D push eax
    c.ecx = c.ecx + c.edi;  // 000CCA4E add ecx, edi
    Push(c, c.ecx);  // 000CCA50 push ecx
    CallAt(c, R32(c.edx + c.ebp * 4 + 0x10u), 0x000CCA55);  // 000CCA51 call [edx+ebp*4+0x10]
    c.esp = c.esp + 0x30u;  // 000CCA55 add esp, 0x30
    c.edi = Pop(c);  // 000CCA58 pop edi
    c.esi = Pop(c);  // 000CCA59 pop esi
    c.ebp = Pop(c);  // 000CCA5A pop ebp
    c.ebx = Pop(c);  // 000CCA5B pop ebx
    c.esp = c.esp + 0x8u;  // 000CCA5C add esp, 0x08
    return Ret(c, 0x8);  // 000CCA5F ret 0x08
}

// MovieVid_PredictFieldMotion (000CCA70)
// MovieVid_PredictFieldMotion: a frame macroblock predicted from two field vectors: for each field (the first one's
// vectors +0x20 x and +0x24 y, the second's +0x28 and +0x2c) the bit reader refilled and the field-select bit taken,
// the horizontal delta (MovieVid_ReadMotionDelta 0xcea00, f-code +0x30) added and wrapped to 5 + f-code bits, then
// (refilled again) the vertical delta (f-code +0x34) added to half the stored vector, which keeps twice the result. The
// position, in field lines vertically, is clamped to the picture (+0x2208, +0x220c; a negative one to 0); the field's
// eight luma rows come from the selected reference field (every other row: twice the stride) into its own rows (the
// second field one row down), the chroma's four rows at half the vector (rounded toward 0) likewise. The motion
// argument's slot ends as the second field's chroma x vector, as the game's code leaves it
void MovieVid_PredictFieldMotion(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 000CCA70 sub esp, 0x08
    Push(c, c.ebx);  // 000CCA73 push ebx
    Push(c, c.ebp);  // 000CCA74 push ebp
    Push(c, c.esi);  // 000CCA75 push esi
    c.esi = c.ecx;  // 000CCA76 mov esi, ecx
    c.ecx = R32(c.esi + 0x150u);  // 000CCA78 mov ecx, [esi+0x150]
    ua = c.ecx;
    Push(c, c.edi);  // 000CCA80 push edi
    if (int32_t(ua) > 0) {  // 000CCA81 jle 0x000CCAC3
        c.eax = R32(c.esi + 0x140u);  // 000CCA83 mov eax, [esi+0x140]
        c.edi = uint32_t(R8(c.eax));  // 000CCA89 movzx edi, byte ptr [eax]
        c.edx = uint32_t(R8(c.eax + 0x1u));  // 000CCA8C movzx edx, byte ptr [eax+0x01]
        c.edi = c.edi ^ 0xA6u;  // 000CCA90 xor edi, 0xA6
        c.edi = c.edi << 8u;  // 000CCA96 shl edi, 0x08
        c.edx = c.edx ^ 0xA6u;  // 000CCA99 xor edx, 0xA6
        c.edx = c.edx | c.edi;  // 000CCA9F or edx, edi
        c.edi = R32(c.esi + 0x14Cu);  // 000CCAA1 mov edi, [esi+0x14C]
        c.edx = c.edx << (c.ecx & 31);  // 000CCAA7 shl edx, cl
        c.eax = c.eax + 0x2u;  // 000CCAA9 add eax, 0x02
        W32(c.esi + 0x140u, c.eax);  // 000CCAAC mov [esi+0x140], eax
        c.edi = c.edi | c.edx;  // 000CCAB2 or edi, edx
        c.ecx = c.ecx + 0xFFFFFFF0u;  // 000CCAB4 add ecx, 0xFFFFFFF0
        W32(c.esi + 0x14Cu, c.edi);  // 000CCAB7 mov [esi+0x14C], edi
        W32(c.esi + 0x150u, c.ecx);  // 000CCABD mov [esi+0x150], ecx
    }
    c.eax = R32(c.esi + 0x14Cu);  // 000CCAC3 mov eax, [esi+0x14C]
    c.edi = R32(c.esi + 0x150u);  // 000CCAC9 mov edi, [esi+0x150]
    c.ecx = c.eax;  // 000CCACF mov ecx, eax
    c.ecx = c.ecx >> 31u;  // 000CCAD1 shr ecx, 0x1F
    c.eax = c.eax + c.eax;  // 000CCAD4 add eax, eax
    c.edi = c.edi + 1u;  // 000CCAD6 inc edi
    W32(c.esi + 0x150u, c.edi);  // 000CCAD7 mov [esi+0x150], edi
    c.edi = R32(c.esp + 0x1Cu);  // 000CCADD mov edi, [esp+0x1C]
    W32(c.esp + 0x10u, c.ecx);  // 000CCAE1 mov [esp+0x10], ecx
    W32(c.esi + 0x14Cu, c.eax);  // 000CCAE5 mov [esi+0x14C], eax
    c.ecx = R32(c.edi + 0x30u);  // 000CCAEB mov ecx, [edi+0x30]
    Push(c, c.ecx);  // 000CCAEE push ecx
    c.ecx = c.esi;  // 000CCAEF mov ecx, esi
    CallAt(c, 0x000CEA00, 0x000CCAF6);  // 000CCAF1 call 0x000CEA00
    c.ecx = R32(c.edi + 0x20u);  // 000CCAF6 mov ecx, [edi+0x20]
    c.edx = R32(c.edi + 0x30u);  // 000CCAF9 mov edx, [edi+0x30]
    c.eax = c.eax + c.ecx;  // 000CCAFC add eax, ecx
    c.ecx = 0x1Bu;  // 000CCAFE mov ecx, 0x1B
    c.ecx = c.ecx - c.edx;  // 000CCB03 sub ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 000CCB05 shl eax, cl
    c.eax = uint32_t(int32_t(c.eax) >> (c.ecx & 31));  // 000CCB07 sar eax, cl
    c.ebx = c.eax;  // 000CCB09 mov ebx, eax
    W32(c.edi + 0x20u, c.ebx);  // 000CCB0B mov [edi+0x20], ebx
    c.ecx = R32(c.esi + 0x150u);  // 000CCB0E mov ecx, [esi+0x150]
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.ebx);  // 000CCB16 mov [esp+0x1C], ebx
    if (int32_t(ua) > 0) {  // 000CCB1A jle 0x000CCB5C
        c.eax = R32(c.esi + 0x140u);  // 000CCB1C mov eax, [esi+0x140]
        c.ebp = uint32_t(R8(c.eax));  // 000CCB22 movzx ebp, byte ptr [eax]
        c.edx = uint32_t(R8(c.eax + 0x1u));  // 000CCB25 movzx edx, byte ptr [eax+0x01]
        c.ebp = c.ebp ^ 0xA6u;  // 000CCB29 xor ebp, 0xA6
        c.ebp = c.ebp << 8u;  // 000CCB2F shl ebp, 0x08
        c.edx = c.edx ^ 0xA6u;  // 000CCB32 xor edx, 0xA6
        c.edx = c.edx | c.ebp;  // 000CCB38 or edx, ebp
        c.ebp = R32(c.esi + 0x14Cu);  // 000CCB3A mov ebp, [esi+0x14C]
        c.edx = c.edx << (c.ecx & 31);  // 000CCB40 shl edx, cl
        c.eax = c.eax + 0x2u;  // 000CCB42 add eax, 0x02
        W32(c.esi + 0x140u, c.eax);  // 000CCB45 mov [esi+0x140], eax
        c.ebp = c.ebp | c.edx;  // 000CCB4B or ebp, edx
        c.ecx = c.ecx + 0xFFFFFFF0u;  // 000CCB4D add ecx, 0xFFFFFFF0
        W32(c.esi + 0x14Cu, c.ebp);  // 000CCB50 mov [esi+0x14C], ebp
        W32(c.esi + 0x150u, c.ecx);  // 000CCB56 mov [esi+0x150], ecx
    }
    c.eax = R32(c.edi + 0x34u);  // 000CCB5C mov eax, [edi+0x34]
    Push(c, c.eax);  // 000CCB5F push eax
    c.ecx = c.esi;  // 000CCB60 mov ecx, esi
    CallAt(c, 0x000CEA00, 0x000CCB67);  // 000CCB62 call 0x000CEA00
    c.ecx = R32(c.edi + 0x24u);  // 000CCB67 mov ecx, [edi+0x24]
    c.ebp = c.eax;  // 000CCB6A mov ebp, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CCB6C sar ecx, 0x01
    c.ebp = c.ebp + c.ecx;  // 000CCB6E add ebp, ecx
    c.edx = c.ebp + c.ebp * 1;  // 000CCB70 lea edx, [ebp+ebp*1]
    W32(c.edi + 0x24u, c.edx);  // 000CCB74 mov [edi+0x24], edx
    c.eax = R32(c.esi + 0x21F4u);  // 000CCB77 mov eax, [esi+0x21F4]
    c.edx = c.eax + c.eax * 1;  // 000CCB7D lea edx, [eax+eax*1]
    c.eax = R32(c.esi + 0x2218u);  // 000CCB80 mov eax, [esi+0x2218]
    c.ecx = c.edx + c.ebx * 1;  // 000CCB86 lea ecx, [edx+ebx*1]
    c.ebx = R32(c.esi + 0x2208u);  // 000CCB89 mov ebx, [esi+0x2208]
    c.eax = c.eax + c.ebp;  // 000CCB8F add eax, ebp
    if (int32_t(c.ecx) > int32_t(c.ebx)) {  // 000CCB93 jle 0x000CCBAD
        c.ebx = 0u;  // 000CCB95 xor ebx, ebx
        ua = c.ecx;
        c.ecx = R32(c.esi + 0x2208u);  // 000CCB99 mov ecx, [esi+0x2208]
        SetLow8(c.ebx, (int32_t(ua) < 0) ? 1u : 0u);  // 000CCB9F setl bl
        c.ebx = c.ebx - 1u;  // 000CCBA2 dec ebx
        c.ecx = c.ecx & c.ebx;  // 000CCBA3 and ecx, ebx
        c.ebx = c.ecx;  // 000CCBA5 mov ebx, ecx
        c.ebx = c.ebx - c.edx;  // 000CCBA7 sub ebx, edx
        W32(c.esp + 0x1Cu, c.ebx);  // 000CCBA9 mov [esp+0x1C], ebx
    }
    c.edx = R32(c.esi + 0x220Cu);  // 000CCBAD mov edx, [esi+0x220C]
    if (int32_t(c.eax) > int32_t(c.edx)) {  // 000CCBB5 jle 0x000CCBCD
        c.ebx = 0u;  // 000CCBB7 xor ebx, ebx
        SetLow8(c.ebx, (int32_t(c.eax) < 0) ? 1u : 0u);  // 000CCBBB setl bl
        c.ebx = c.ebx - 1u;  // 000CCBBE dec ebx
        c.ebx = c.ebx & c.edx;  // 000CCBBF and ebx, edx
        c.edx = R32(c.esi + 0x2218u);  // 000CCBC1 mov edx, [esi+0x2218]
        c.eax = c.ebx;  // 000CCBC7 mov eax, ebx
        c.ebp = c.eax;  // 000CCBC9 mov ebp, eax
        c.ebp = c.ebp - c.edx;  // 000CCBCB sub ebp, edx
    }
    c.ebx = c.eax;  // 000CCBCD mov ebx, eax
    c.edx = c.ecx;  // 000CCBCF mov edx, ecx
    c.edx = c.edx & 0x1u;  // 000CCBD1 and edx, 0x01
    c.ebx = c.ebx & 0x1u;  // 000CCBD4 and ebx, 0x01
    c.ebx = c.ebx << 1u;  // 000CCBD7 shl ebx, 0x01
    c.ebx = c.ebx | c.edx;  // 000CCBD9 or ebx, edx
    c.edx = R32(c.esi + 0x21F8u);  // 000CCBDB mov edx, [esi+0x21F8]
    c.edx = c.edx + c.edx;  // 000CCBE1 add edx, edx
    c.eax = c.eax & 0xFFFFFFFEu;  // 000CCBE3 and eax, 0xFFFFFFFE
    Push(c, 0x8u);  // 000CCBE6 push 0x08
    Push(c, c.edx);  // 000CCBE8 push edx
    c.eax = c.eax + R32(c.esp + 0x18u);  // 000CCBE9 add eax, [esp+0x18]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esi + 0x21F8u)));  // 000CCBED imul eax, [esi+0x21F8]
    c.edx = R32(c.edi);  // 000CCBF4 mov edx, [edi]
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CCBF6 sar ecx, 0x01
    c.eax = c.eax + c.ecx;  // 000CCBF8 add eax, ecx
    c.ecx = R32(c.esp + 0x28u);  // 000CCBFA mov ecx, [esp+0x28]
    c.eax = c.eax + c.edx;  // 000CCBFE add eax, edx
    c.edx = R32(c.esi + 0x21F4u);  // 000CCC00 mov edx, [esi+0x21F4]
    Push(c, c.eax);  // 000CCC06 push eax
    c.eax = R32(c.esi + 0x221Cu);  // 000CCC07 mov eax, [esi+0x221C]
    c.eax = c.eax + c.edx;  // 000CCC0D add eax, edx
    Push(c, c.eax);  // 000CCC0F push eax
    CallAt(c, R32(c.ecx + c.ebx * 4), 0x000CCC13);  // 000CCC10 call [ecx+ebx*4]
    c.eax = R32(c.esp + 0x2Cu);  // 000CCC13 mov eax, [esp+0x2C]
    c.ebx = R32(c.esi + 0x2218u);  // 000CCC17 mov ebx, [esi+0x2218]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000CCC1D cdq
    c.eax = c.eax - c.edx;  // 000CCC1E sub eax, edx
    c.ecx = c.eax;  // 000CCC20 mov ecx, eax
    c.eax = c.ebp;  // 000CCC22 mov eax, ebp
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000CCC24 cdq
    c.eax = c.eax - c.edx;  // 000CCC25 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 000CCC27 sar eax, 0x01
    c.ebp = c.eax;  // 000CCC29 mov ebp, eax
    c.eax = c.eax & 0xFFFFFFFEu;  // 000CCC2B and eax, 0xFFFFFFFE
    c.eax = c.eax + R32(c.esp + 0x20u);  // 000CCC2E add eax, [esp+0x20]
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CCC32 sar ecx, 0x01
    c.ebx = uint32_t(int32_t(c.ebx) >> 1u);  // 000CCC34 sar ebx, 0x01
    c.ebx = c.ebx + c.eax;  // 000CCC36 add ebx, eax
    c.eax = R32(c.esi + 0x21FCu);  // 000CCC38 mov eax, [esi+0x21FC]
    c.edx = c.ecx;  // 000CCC3E mov edx, ecx
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(c.eax));  // 000CCC40 imul ebx, eax
    c.edx = c.edx & 0x1u;  // 000CCC43 and edx, 0x01
    c.ebp = c.ebp & 0x1u;  // 000CCC46 and ebp, 0x01
    c.ebp = c.ebp << 1u;  // 000CCC49 shl ebp, 0x01
    c.ebp = c.ebp | c.edx;  // 000CCC4B or ebp, edx
    c.edx = R32(c.esi + 0x21F4u);  // 000CCC4D mov edx, [esi+0x21F4]
    c.ecx = c.ecx + c.edx;  // 000CCC53 add ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CCC55 sar ecx, 0x01
    c.ebx = c.ebx + c.ecx;  // 000CCC57 add ebx, ecx
    c.ecx = R32(c.edi + 0x4u);  // 000CCC59 mov ecx, [edi+0x04]
    Push(c, 0x4u);  // 000CCC5C push 0x04
    c.eax = c.eax + c.eax;  // 000CCC5E add eax, eax
    Push(c, c.eax);  // 000CCC60 push eax
    c.ecx = c.ecx + c.ebx;  // 000CCC61 add ecx, ebx
    Push(c, c.ecx);  // 000CCC63 push ecx
    c.ecx = R32(c.esi + 0x2220u);  // 000CCC64 mov ecx, [esi+0x2220]
    c.edx = uint32_t(int32_t(c.edx) >> 1u);  // 000CCC6A sar edx, 0x01
    c.edx = c.edx + c.ecx;  // 000CCC6C add edx, ecx
    Push(c, c.edx);  // 000CCC6E push edx
    c.edx = R32(c.esp + 0x40u);  // 000CCC6F mov edx, [esp+0x40]
    CallAt(c, R32(c.edx + c.ebp * 4 + 0x10u), 0x000CCC77);  // 000CCC73 call [edx+ebp*4+0x10]
    c.eax = R32(c.esi + 0x21FCu);  // 000CCC77 mov eax, [esi+0x21FC]
    c.ecx = R32(c.edi + 0x8u);  // 000CCC7D mov ecx, [edi+0x08]
    c.edx = R32(c.esi + 0x21F4u);  // 000CCC80 mov edx, [esi+0x21F4]
    c.eax = c.eax << 1u;  // 000CCC86 shl eax, 0x01
    Push(c, 0x4u);  // 000CCC88 push 0x04
    Push(c, c.eax);  // 000CCC8A push eax
    c.eax = R32(c.esi + 0x2224u);  // 000CCC8B mov eax, [esi+0x2224]
    c.ecx = c.ecx + c.ebx;  // 000CCC91 add ecx, ebx
    c.edx = uint32_t(int32_t(c.edx) >> 1u);  // 000CCC93 sar edx, 0x01
    c.edx = c.edx + c.eax;  // 000CCC95 add edx, eax
    c.eax = R32(c.esp + 0x48u);  // 000CCC97 mov eax, [esp+0x48]
    Push(c, c.ecx);  // 000CCC9B push ecx
    Push(c, c.edx);  // 000CCC9C push edx
    CallAt(c, R32(c.eax + c.ebp * 4 + 0x10u), 0x000CCCA1);  // 000CCC9D call [eax+ebp*4+0x10]
    c.ecx = R32(c.esi + 0x150u);  // 000CCCA1 mov ecx, [esi+0x150]
    c.esp = c.esp + 0x30u;  // 000CCCA7 add esp, 0x30
    if (int32_t(c.ecx) > 0) {  // 000CCCAC jle 0x000CCCEE
        c.eax = R32(c.esi + 0x140u);  // 000CCCAE mov eax, [esi+0x140]
        c.ebx = uint32_t(R8(c.eax));  // 000CCCB4 movzx ebx, byte ptr [eax]
        c.edx = uint32_t(R8(c.eax + 0x1u));  // 000CCCB7 movzx edx, byte ptr [eax+0x01]
        c.ebx = c.ebx ^ 0xA6u;  // 000CCCBB xor ebx, 0xA6
        c.ebx = c.ebx << 8u;  // 000CCCC1 shl ebx, 0x08
        c.edx = c.edx ^ 0xA6u;  // 000CCCC4 xor edx, 0xA6
        c.edx = c.edx | c.ebx;  // 000CCCCA or edx, ebx
        c.ebx = R32(c.esi + 0x14Cu);  // 000CCCCC mov ebx, [esi+0x14C]
        c.edx = c.edx << (c.ecx & 31);  // 000CCCD2 shl edx, cl
        c.eax = c.eax + 0x2u;  // 000CCCD4 add eax, 0x02
        W32(c.esi + 0x140u, c.eax);  // 000CCCD7 mov [esi+0x140], eax
        c.ebx = c.ebx | c.edx;  // 000CCCDD or ebx, edx
        c.ecx = c.ecx + 0xFFFFFFF0u;  // 000CCCDF add ecx, 0xFFFFFFF0
        W32(c.esi + 0x14Cu, c.ebx);  // 000CCCE2 mov [esi+0x14C], ebx
        W32(c.esi + 0x150u, c.ecx);  // 000CCCE8 mov [esi+0x150], ecx
    }
    c.eax = R32(c.esi + 0x14Cu);  // 000CCCEE mov eax, [esi+0x14C]
    c.ebx = R32(c.esi + 0x150u);  // 000CCCF4 mov ebx, [esi+0x150]
    c.ecx = c.eax;  // 000CCCFA mov ecx, eax
    c.ecx = c.ecx >> 31u;  // 000CCCFC shr ecx, 0x1F
    c.eax = c.eax + c.eax;  // 000CCCFF add eax, eax
    W32(c.esp + 0x10u, c.ecx);  // 000CCD01 mov [esp+0x10], ecx
    c.ebx = c.ebx + 1u;  // 000CCD05 inc ebx
    W32(c.esi + 0x14Cu, c.eax);  // 000CCD06 mov [esi+0x14C], eax
    W32(c.esi + 0x150u, c.ebx);  // 000CCD0C mov [esi+0x150], ebx
    c.ecx = R32(c.edi + 0x30u);  // 000CCD12 mov ecx, [edi+0x30]
    Push(c, c.ecx);  // 000CCD15 push ecx
    c.ecx = c.esi;  // 000CCD16 mov ecx, esi
    CallAt(c, 0x000CEA00, 0x000CCD1D);  // 000CCD18 call 0x000CEA00
    c.ecx = R32(c.edi + 0x28u);  // 000CCD1D mov ecx, [edi+0x28]
    c.edx = R32(c.edi + 0x30u);  // 000CCD20 mov edx, [edi+0x30]
    c.eax = c.eax + c.ecx;  // 000CCD23 add eax, ecx
    c.ecx = 0x1Bu;  // 000CCD25 mov ecx, 0x1B
    c.ecx = c.ecx - c.edx;  // 000CCD2A sub ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 000CCD2C shl eax, cl
    c.eax = uint32_t(int32_t(c.eax) >> (c.ecx & 31));  // 000CCD2E sar eax, cl
    c.ebx = c.eax;  // 000CCD30 mov ebx, eax
    W32(c.edi + 0x28u, c.ebx);  // 000CCD32 mov [edi+0x28], ebx
    c.ecx = R32(c.esi + 0x150u);  // 000CCD35 mov ecx, [esi+0x150]
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.ebx);  // 000CCD3D mov [esp+0x1C], ebx
    if (int32_t(ua) > 0) {  // 000CCD41 jle 0x000CCD83
        c.eax = R32(c.esi + 0x140u);  // 000CCD43 mov eax, [esi+0x140]
        c.ebp = uint32_t(R8(c.eax));  // 000CCD49 movzx ebp, byte ptr [eax]
        c.edx = uint32_t(R8(c.eax + 0x1u));  // 000CCD4C movzx edx, byte ptr [eax+0x01]
        c.ebp = c.ebp ^ 0xA6u;  // 000CCD50 xor ebp, 0xA6
        c.ebp = c.ebp << 8u;  // 000CCD56 shl ebp, 0x08
        c.edx = c.edx ^ 0xA6u;  // 000CCD59 xor edx, 0xA6
        c.edx = c.edx | c.ebp;  // 000CCD5F or edx, ebp
        c.ebp = R32(c.esi + 0x14Cu);  // 000CCD61 mov ebp, [esi+0x14C]
        c.edx = c.edx << (c.ecx & 31);  // 000CCD67 shl edx, cl
        c.eax = c.eax + 0x2u;  // 000CCD69 add eax, 0x02
        W32(c.esi + 0x140u, c.eax);  // 000CCD6C mov [esi+0x140], eax
        c.ebp = c.ebp | c.edx;  // 000CCD72 or ebp, edx
        c.ecx = c.ecx + 0xFFFFFFF0u;  // 000CCD74 add ecx, 0xFFFFFFF0
        W32(c.esi + 0x14Cu, c.ebp);  // 000CCD77 mov [esi+0x14C], ebp
        W32(c.esi + 0x150u, c.ecx);  // 000CCD7D mov [esi+0x150], ecx
    }
    c.eax = R32(c.edi + 0x34u);  // 000CCD83 mov eax, [edi+0x34]
    Push(c, c.eax);  // 000CCD86 push eax
    c.ecx = c.esi;  // 000CCD87 mov ecx, esi
    CallAt(c, 0x000CEA00, 0x000CCD8E);  // 000CCD89 call 0x000CEA00
    c.ecx = R32(c.edi + 0x2Cu);  // 000CCD8E mov ecx, [edi+0x2C]
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CCD91 sar ecx, 0x01
    c.eax = c.eax + c.ecx;  // 000CCD93 add eax, ecx
    c.edx = c.eax + c.eax * 1;  // 000CCD95 lea edx, [eax+eax*1]
    W32(c.edi + 0x2Cu, c.edx);  // 000CCD98 mov [edi+0x2C], edx
    c.ecx = R32(c.esi + 0x21F4u);  // 000CCD9B mov ecx, [esi+0x21F4]
    c.edx = R32(c.esi + 0x2218u);  // 000CCDA1 mov edx, [esi+0x2218]
    W32(c.esp + 0x14u, c.eax);  // 000CCDA7 mov [esp+0x14], eax
    c.ebp = c.ecx + c.ecx * 1;  // 000CCDAB lea ebp, [ecx+ecx*1]
    c.eax = c.eax + c.edx;  // 000CCDAE add eax, edx
    c.edx = R32(c.esi + 0x2208u);  // 000CCDB0 mov edx, [esi+0x2208]
    c.ecx = c.ebx + c.ebp * 1;  // 000CCDB6 lea ecx, [ebx+ebp*1]
    if (int32_t(c.ecx) > int32_t(c.edx)) {  // 000CCDBB jle 0x000CCDD1
        c.ebx = 0u;  // 000CCDBD xor ebx, ebx
        SetLow8(c.ebx, (int32_t(c.ecx) < 0) ? 1u : 0u);  // 000CCDC1 setl bl
        c.ebx = c.ebx - 1u;  // 000CCDC4 dec ebx
        c.ebx = c.ebx & c.edx;  // 000CCDC5 and ebx, edx
        c.ecx = c.ebx;  // 000CCDC7 mov ecx, ebx
        c.edx = c.ecx;  // 000CCDC9 mov edx, ecx
        c.edx = c.edx - c.ebp;  // 000CCDCB sub edx, ebp
        W32(c.esp + 0x1Cu, c.edx);  // 000CCDCD mov [esp+0x1C], edx
    }
    c.ebp = R32(c.esi + 0x220Cu);  // 000CCDD1 mov ebp, [esi+0x220C]
    if (int32_t(c.eax) > int32_t(c.ebp)) {  // 000CCDD9 jle 0x000CCDF3
        c.ebx = R32(c.esi + 0x2218u);  // 000CCDDB mov ebx, [esi+0x2218]
        c.edx = 0u;  // 000CCDE1 xor edx, edx
        SetLow8(c.edx, (int32_t(c.eax) < 0) ? 1u : 0u);  // 000CCDE5 setl dl
        c.edx = c.edx - 1u;  // 000CCDE8 dec edx
        c.edx = c.edx & c.ebp;  // 000CCDE9 and edx, ebp
        c.eax = c.edx;  // 000CCDEB mov eax, edx
        c.edx = c.edx - c.ebx;  // 000CCDED sub edx, ebx
        W32(c.esp + 0x14u, c.edx);  // 000CCDEF mov [esp+0x14], edx
    }
    c.edx = R32(c.esi + 0x21F8u);  // 000CCDF3 mov edx, [esi+0x21F8]
    c.ebx = c.eax;  // 000CCDF9 mov ebx, eax
    c.ebp = c.ecx;  // 000CCDFB mov ebp, ecx
    c.ebx = c.ebx & 0x1u;  // 000CCDFD and ebx, 0x01
    c.ebp = c.ebp & 0x1u;  // 000CCE00 and ebp, 0x01
    c.eax = c.eax & 0xFFFFFFFEu;  // 000CCE03 and eax, 0xFFFFFFFE
    c.ebx = c.ebx << 1u;  // 000CCE06 shl ebx, 0x01
    c.ebx = c.ebx | c.ebp;  // 000CCE08 or ebx, ebp
    c.ebp = c.edx + c.edx * 1;  // 000CCE0A lea ebp, [edx+edx*1]
    Push(c, 0x8u);  // 000CCE0D push 0x08
    Push(c, c.ebp);  // 000CCE0F push ebp
    c.eax = c.eax + R32(c.esp + 0x18u);  // 000CCE10 add eax, [esp+0x18]
    c.ebp = R32(c.edi);  // 000CCE14 mov ebp, [edi]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.edx));  // 000CCE16 imul eax, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CCE19 sar ecx, 0x01
    c.eax = c.eax + c.ecx;  // 000CCE1B add eax, ecx
    c.eax = c.eax + c.ebp;  // 000CCE1D add eax, ebp
    Push(c, c.eax);  // 000CCE1F push eax
    c.eax = R32(c.esi + 0x21F4u);  // 000CCE20 mov eax, [esi+0x21F4]
    c.edx = c.edx + c.eax;  // 000CCE26 add edx, eax
    c.edx = c.edx + R32(c.esi + 0x221Cu);  // 000CCE28 add edx, [esi+0x221C]
    c.eax = R32(c.esp + 0x2Cu);  // 000CCE2E mov eax, [esp+0x2C]
    Push(c, c.edx);  // 000CCE32 push edx
    CallAt(c, R32(c.eax + c.ebx * 4), 0x000CCE36);  // 000CCE33 call [eax+ebx*4]
    c.eax = R32(c.esp + 0x2Cu);  // 000CCE36 mov eax, [esp+0x2C]
    c.ebx = R32(c.esi + 0x2218u);  // 000CCE3A mov ebx, [esi+0x2218]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000CCE40 cdq
    c.eax = c.eax - c.edx;  // 000CCE41 sub eax, edx
    c.ecx = c.eax;  // 000CCE43 mov ecx, eax
    c.eax = R32(c.esp + 0x24u);  // 000CCE45 mov eax, [esp+0x24]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000CCE49 cdq
    c.eax = c.eax - c.edx;  // 000CCE4A sub eax, edx
    c.edx = R32(c.esp + 0x20u);  // 000CCE4C mov edx, [esp+0x20]
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 000CCE50 sar eax, 0x01
    c.ebp = c.eax;  // 000CCE52 mov ebp, eax
    c.eax = c.eax & 0xFFFFFFFEu;  // 000CCE54 and eax, 0xFFFFFFFE
    c.eax = c.eax + c.edx;  // 000CCE57 add eax, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CCE59 sar ecx, 0x01
    c.ebx = uint32_t(int32_t(c.ebx) >> 1u);  // 000CCE5B sar ebx, 0x01
    c.ebx = c.ebx + c.eax;  // 000CCE5D add ebx, eax
    c.eax = R32(c.esi + 0x21FCu);  // 000CCE5F mov eax, [esi+0x21FC]
    W32(c.esp + 0x2Cu, c.ecx);  // 000CCE65 mov [esp+0x2C], ecx
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(c.eax));  // 000CCE69 imul ebx, eax
    c.edx = R32(c.esp + 0x2Cu);  // 000CCE6C mov edx, [esp+0x2C]
    c.ecx = c.ecx & 0x1u;  // 000CCE70 and ecx, 0x01
    c.ebp = c.ebp & 0x1u;  // 000CCE73 and ebp, 0x01
    c.ebp = c.ebp << 1u;  // 000CCE76 shl ebp, 0x01
    c.ebp = c.ebp | c.ecx;  // 000CCE78 or ebp, ecx
    c.ecx = R32(c.esi + 0x21F4u);  // 000CCE7A mov ecx, [esi+0x21F4]
    c.edx = c.edx + c.ecx;  // 000CCE80 add edx, ecx
    c.edx = uint32_t(int32_t(c.edx) >> 1u);  // 000CCE82 sar edx, 0x01
    c.ebx = c.ebx + c.edx;  // 000CCE84 add ebx, edx
    c.edx = c.eax + c.eax * 1;  // 000CCE86 lea edx, [eax+eax*1]
    Push(c, 0x4u);  // 000CCE89 push 0x04
    Push(c, c.edx);  // 000CCE8B push edx
    c.edx = R32(c.edi + 0x4u);  // 000CCE8C mov edx, [edi+0x04]
    c.edx = c.edx + c.ebx;  // 000CCE8F add edx, ebx
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CCE91 sar ecx, 0x01
    Push(c, c.edx);  // 000CCE93 push edx
    c.edx = R32(c.esi + 0x2220u);  // 000CCE94 mov edx, [esi+0x2220]
    c.ecx = c.ecx + c.eax;  // 000CCE9A add ecx, eax
    c.eax = R32(c.esp + 0x3Cu);  // 000CCE9C mov eax, [esp+0x3C]
    c.ecx = c.ecx + c.edx;  // 000CCEA0 add ecx, edx
    Push(c, c.ecx);  // 000CCEA2 push ecx
    CallAt(c, R32(c.eax + c.ebp * 4 + 0x10u), 0x000CCEA7);  // 000CCEA3 call [eax+ebp*4+0x10]
    c.eax = R32(c.esi + 0x21FCu);  // 000CCEA7 mov eax, [esi+0x21FC]
    c.edx = R32(c.edi + 0x8u);  // 000CCEAD mov edx, [edi+0x08]
    c.edi = R32(c.esi + 0x2224u);  // 000CCEB0 mov edi, [esi+0x2224]
    Push(c, 0x4u);  // 000CCEB6 push 0x04
    c.ecx = c.eax + c.eax * 1;  // 000CCEB8 lea ecx, [eax+eax*1]
    Push(c, c.ecx);  // 000CCEBB push ecx
    c.ecx = R32(c.esi + 0x21F4u);  // 000CCEBC mov ecx, [esi+0x21F4]
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CCEC2 sar ecx, 0x01
    c.edx = c.edx + c.ebx;  // 000CCEC4 add edx, ebx
    c.ecx = c.ecx + c.eax;  // 000CCEC6 add ecx, eax
    Push(c, c.edx);  // 000CCEC8 push edx
    c.edx = R32(c.esp + 0x4Cu);  // 000CCEC9 mov edx, [esp+0x4C]
    c.ecx = c.ecx + c.edi;  // 000CCECD add ecx, edi
    Push(c, c.ecx);  // 000CCECF push ecx
    CallAt(c, R32(c.edx + c.ebp * 4 + 0x10u), 0x000CCED4);  // 000CCED0 call [edx+ebp*4+0x10]
    c.esp = c.esp + 0x30u;  // 000CCED4 add esp, 0x30
    c.edi = Pop(c);  // 000CCED7 pop edi
    c.esi = Pop(c);  // 000CCED8 pop esi
    c.ebp = Pop(c);  // 000CCED9 pop ebp
    c.ebx = Pop(c);  // 000CCEDA pop ebx
    c.esp = c.esp + 0x8u;  // 000CCEDB add esp, 0x08
    return Ret(c, 0x8);  // 000CCEDE ret 0x08
}

// MovieVid_PredictDualPrime (000CCEF0)
// MovieVid_PredictDualPrime: a frame macroblock predicted by dual prime: the bit reader refilled, the horizontal
// delta (MovieVid_ReadMotionDelta 0xcea00, f-code +0x30) added to the motion's x (+0x20) and wrapped to 5 + f-code
// bits (+0x20 and +0x28 keep it), refilled again, the differential x (TakeDmv), the vertical delta (f-code +0x34) added
// to half the stored y (+0x24 and +0x2c keep twice the result) and the differential y. The vectors are in field lines
// vertically; each position is clamped to the picture (+0x2208, +0x220c; a negative one to 0). First the top field's
// eight luma rows are put (the fixed put table 0x008c0208, every other row: twice the stride) from the bottom
// reference field at the vector scaled by 3/2 (rounded up for a positive one) plus the differential, the vertical one
// less 1, then the bottom field's rows from the top reference field at half the vector plus the differential (the
// vertical one plus 1); the chroma's four rows each at half its vector (rounded toward 0) likewise (entries 4..7).
// Then both fields are averaged (the table 0x008c0228) with the prediction from their own reference field at the
// vector itself, luma and chroma. The table argument is not read; the motion argument's slot ends as the last luma
// rows' offset into the reference, as the game's code leaves it
void MovieVid_PredictDualPrime(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x18u;  // 000CCEF0 sub esp, 0x18
    Push(c, c.ebx);  // 000CCEF3 push ebx
    Push(c, c.ebp);  // 000CCEF4 push ebp
    Push(c, c.esi);  // 000CCEF5 push esi
    c.esi = c.ecx;  // 000CCEF6 mov esi, ecx
    c.ecx = R32(c.esi + 0x150u);  // 000CCEF8 mov ecx, [esi+0x150]
    ua = c.ecx;
    Push(c, c.edi);  // 000CCF00 push edi
    if (int32_t(ua) > 0) {  // 000CCF01 jle 0x000CCF43
        c.eax = R32(c.esi + 0x140u);  // 000CCF03 mov eax, [esi+0x140]
        c.edi = uint32_t(R8(c.eax));  // 000CCF09 movzx edi, byte ptr [eax]
        c.edx = uint32_t(R8(c.eax + 0x1u));  // 000CCF0C movzx edx, byte ptr [eax+0x01]
        c.edi = c.edi ^ 0xA6u;  // 000CCF10 xor edi, 0xA6
        c.edi = c.edi << 8u;  // 000CCF16 shl edi, 0x08
        c.edx = c.edx ^ 0xA6u;  // 000CCF19 xor edx, 0xA6
        c.edx = c.edx | c.edi;  // 000CCF1F or edx, edi
        c.edi = R32(c.esi + 0x14Cu);  // 000CCF21 mov edi, [esi+0x14C]
        c.edx = c.edx << (c.ecx & 31);  // 000CCF27 shl edx, cl
        c.eax = c.eax + 0x2u;  // 000CCF29 add eax, 0x02
        W32(c.esi + 0x140u, c.eax);  // 000CCF2C mov [esi+0x140], eax
        c.edi = c.edi | c.edx;  // 000CCF32 or edi, edx
        c.ecx = c.ecx + 0xFFFFFFF0u;  // 000CCF34 add ecx, 0xFFFFFFF0
        W32(c.esi + 0x14Cu, c.edi);  // 000CCF37 mov [esi+0x14C], edi
        W32(c.esi + 0x150u, c.ecx);  // 000CCF3D mov [esi+0x150], ecx
    }
    c.edi = R32(c.esp + 0x2Cu);  // 000CCF43 mov edi, [esp+0x2C]
    c.eax = R32(c.edi + 0x30u);  // 000CCF47 mov eax, [edi+0x30]
    Push(c, c.eax);  // 000CCF4A push eax
    c.ecx = c.esi;  // 000CCF4B mov ecx, esi
    CallAt(c, 0x000CEA00, 0x000CCF52);  // 000CCF4D call 0x000CEA00
    c.ecx = R32(c.edi + 0x20u);  // 000CCF52 mov ecx, [edi+0x20]
    c.edx = R32(c.edi + 0x30u);  // 000CCF55 mov edx, [edi+0x30]
    c.eax = c.eax + c.ecx;  // 000CCF58 add eax, ecx
    c.ecx = 0x1Bu;  // 000CCF5A mov ecx, 0x1B
    c.ecx = c.ecx - c.edx;  // 000CCF5F sub ecx, edx
    c.eax = c.eax << (c.ecx & 31);  // 000CCF61 shl eax, cl
    c.eax = uint32_t(int32_t(c.eax) >> (c.ecx & 31));  // 000CCF63 sar eax, cl
    c.ebx = c.eax;  // 000CCF65 mov ebx, eax
    W32(c.edi + 0x20u, c.ebx);  // 000CCF67 mov [edi+0x20], ebx
    W32(c.edi + 0x28u, c.ebx);  // 000CCF6A mov [edi+0x28], ebx
    c.ecx = R32(c.esi + 0x150u);  // 000CCF6D mov ecx, [esi+0x150]
    ua = c.ecx;
    W32(c.esp + 0x14u, c.ebx);  // 000CCF75 mov [esp+0x14], ebx
    if (int32_t(ua) > 0) {  // 000CCF79 jle 0x000CCFBB
        c.eax = R32(c.esi + 0x140u);  // 000CCF7B mov eax, [esi+0x140]
        c.ebp = uint32_t(R8(c.eax));  // 000CCF81 movzx ebp, byte ptr [eax]
        c.edx = uint32_t(R8(c.eax + 0x1u));  // 000CCF84 movzx edx, byte ptr [eax+0x01]
        c.ebp = c.ebp ^ 0xA6u;  // 000CCF88 xor ebp, 0xA6
        c.ebp = c.ebp << 8u;  // 000CCF8E shl ebp, 0x08
        c.edx = c.edx ^ 0xA6u;  // 000CCF91 xor edx, 0xA6
        c.edx = c.edx | c.ebp;  // 000CCF97 or edx, ebp
        c.ebp = R32(c.esi + 0x14Cu);  // 000CCF99 mov ebp, [esi+0x14C]
        c.edx = c.edx << (c.ecx & 31);  // 000CCF9F shl edx, cl
        c.eax = c.eax + 0x2u;  // 000CCFA1 add eax, 0x02
        W32(c.esi + 0x140u, c.eax);  // 000CCFA4 mov [esi+0x140], eax
        c.ebp = c.ebp | c.edx;  // 000CCFAA or ebp, edx
        c.ecx = c.ecx + 0xFFFFFFF0u;  // 000CCFAC add ecx, 0xFFFFFFF0
        W32(c.esi + 0x14Cu, c.ebp);  // 000CCFAF mov [esi+0x14C], ebp
        W32(c.esi + 0x150u, c.ecx);  // 000CCFB5 mov [esi+0x150], ecx
    }
    c.eax = R32(c.esi + 0x14Cu);  // 000CCFBB mov eax, [esi+0x14C]
    c.ecx = c.eax;  // 000CCFC1 mov ecx, eax
    c.ecx = c.ecx >> 30u;  // 000CCFC3 shr ecx, 0x1E
    c.edx = c.ecx * 2 + 0x7CEA98u;  // 000CCFC6 lea edx, [ecx*2+0x7CEA98]
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x1u)));  // 000CCFCD mov cl, byte ptr [edx+0x01]
    c.eax = c.eax << (c.ecx & 31);  // 000CCFD0 shl eax, cl
    c.ecx = R32(c.esi + 0x150u);  // 000CCFD2 mov ecx, [esi+0x150]
    W32(c.esi + 0x14Cu, c.eax);  // 000CCFD8 mov [esi+0x14C], eax
    c.eax = uint32_t(R8(c.edx + 0x1u));  // 000CCFDE movzx eax, byte ptr [edx+0x01]
    c.ecx = c.ecx + c.eax;  // 000CCFE2 add ecx, eax
    W32(c.esi + 0x150u, c.ecx);  // 000CCFE4 mov [esi+0x150], ecx
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.edx)))));  // 000CCFEA movsx ecx, byte ptr [edx]
    c.edx = R32(c.edi + 0x34u);  // 000CCFED mov edx, [edi+0x34]
    W32(c.esp + 0x18u, c.ecx);  // 000CCFF0 mov [esp+0x18], ecx
    Push(c, c.edx);  // 000CCFF4 push edx
    c.ecx = c.esi;  // 000CCFF5 mov ecx, esi
    CallAt(c, 0x000CEA00, 0x000CCFFC);  // 000CCFF7 call 0x000CEA00
    c.ebp = c.eax;  // 000CCFFC mov ebp, eax
    c.eax = R32(c.edi + 0x24u);  // 000CCFFE mov eax, [edi+0x24]
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 000CD001 sar eax, 0x01
    c.ebp = c.ebp + c.eax;  // 000CD003 add ebp, eax
    c.eax = c.ebp + c.ebp * 1;  // 000CD005 lea eax, [ebp+ebp*1]
    W32(c.edi + 0x24u, c.eax);  // 000CD009 mov [edi+0x24], eax
    W32(c.edi + 0x2Cu, c.eax);  // 000CD00C mov [edi+0x2C], eax
    c.eax = R32(c.esi + 0x14Cu);  // 000CD00F mov eax, [esi+0x14C]
    c.ecx = c.eax;  // 000CD015 mov ecx, eax
    c.ecx = c.ecx >> 30u;  // 000CD017 shr ecx, 0x1E
    c.edx = c.ecx * 2 + 0x7CEA98u;  // 000CD01A lea edx, [ecx*2+0x7CEA98]
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x1u)));  // 000CD021 mov cl, byte ptr [edx+0x01]
    c.eax = c.eax << (c.ecx & 31);  // 000CD024 shl eax, cl
    c.ecx = R32(c.esi + 0x150u);  // 000CD026 mov ecx, [esi+0x150]
    W32(c.esi + 0x14Cu, c.eax);  // 000CD02C mov [esi+0x14C], eax
    c.eax = uint32_t(R8(c.edx + 0x1u));  // 000CD032 movzx eax, byte ptr [edx+0x01]
    c.ecx = c.ecx + c.eax;  // 000CD036 add ecx, eax
    c.eax = 0u;  // 000CD038 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 000CD03C setnle al
    W32(c.esi + 0x150u, c.ecx);  // 000CD03F mov [esi+0x150], ecx
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.edx)))));  // 000CD045 movsx ecx, byte ptr [edx]
    c.edx = R32(c.esp + 0x18u);  // 000CD048 mov edx, [esp+0x18]
    W32(c.esp + 0x24u, c.ecx);  // 000CD04C mov [esp+0x24], ecx
    W32(c.esp + 0x1Cu, c.eax);  // 000CD050 mov [esp+0x1C], eax
    c.eax = c.eax + c.ebx * 2;  // 000CD054 lea eax, [eax+ebx*2]
    c.eax = c.eax + c.ebx;  // 000CD057 add eax, ebx
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 000CD059 sar eax, 0x01
    c.eax = c.eax + c.edx;  // 000CD05B add eax, edx
    c.edx = 0u;  // 000CD05D xor edx, edx
    SetLow8(c.edx, (int32_t(c.ebp) > 0) ? 1u : 0u);  // 000CD061 setnle dl
    W32(c.esp + 0x10u, c.eax);  // 000CD064 mov [esp+0x10], eax
    W32(c.esp + 0x20u, c.edx);  // 000CD068 mov [esp+0x20], edx
    c.edx = c.edx + c.ebp * 2;  // 000CD06C lea edx, [edx+ebp*2]
    c.edx = c.edx + c.ebp;  // 000CD06F add edx, ebp
    c.edx = uint32_t(int32_t(c.edx) >> 1u);  // 000CD071 sar edx, 0x01
    c.ebx = c.edx + c.ecx * 1 - 0x1u;  // 000CD073 lea ebx, [edx+ecx*1-0x01]
    c.ecx = R32(c.esi + 0x21F4u);  // 000CD077 mov ecx, [esi+0x21F4]
    c.edx = c.ecx + c.ecx * 1;  // 000CD07D lea edx, [ecx+ecx*1]
    c.ecx = c.edx + c.eax * 1;  // 000CD080 lea ecx, [edx+eax*1]
    c.eax = R32(c.esi + 0x2218u);  // 000CD083 mov eax, [esi+0x2218]
    c.eax = c.eax + c.ebx;  // 000CD089 add eax, ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 000CD08B mov [esp+0x2C], ebx
    if (int32_t(c.ecx) > int32_t(R32(c.esi + 0x2208u))) {  // 000CD095 jle 0x000CD0AF
        c.ebx = 0u;  // 000CD097 xor ebx, ebx
        ua = c.ecx;
        c.ecx = R32(c.esi + 0x2208u);  // 000CD09B mov ecx, [esi+0x2208]
        SetLow8(c.ebx, (int32_t(ua) < 0) ? 1u : 0u);  // 000CD0A1 setl bl
        c.ebx = c.ebx - 1u;  // 000CD0A4 dec ebx
        c.ecx = c.ecx & c.ebx;  // 000CD0A5 and ecx, ebx
        c.ebx = c.ecx;  // 000CD0A7 mov ebx, ecx
        c.ebx = c.ebx - c.edx;  // 000CD0A9 sub ebx, edx
        W32(c.esp + 0x10u, c.ebx);  // 000CD0AB mov [esp+0x10], ebx
    }
    c.edx = R32(c.esi + 0x220Cu);  // 000CD0AF mov edx, [esi+0x220C]
    if (int32_t(c.eax) > int32_t(c.edx)) {  // 000CD0B7 jle 0x000CD0D3
        c.ebx = 0u;  // 000CD0B9 xor ebx, ebx
        SetLow8(c.ebx, (int32_t(c.eax) < 0) ? 1u : 0u);  // 000CD0BD setl bl
        c.ebx = c.ebx - 1u;  // 000CD0C0 dec ebx
        c.ebx = c.ebx & c.edx;  // 000CD0C1 and ebx, edx
        c.eax = c.ebx;  // 000CD0C3 mov eax, ebx
        c.ebx = R32(c.esi + 0x2218u);  // 000CD0C5 mov ebx, [esi+0x2218]
        c.edx = c.eax;  // 000CD0CB mov edx, eax
        c.edx = c.edx - c.ebx;  // 000CD0CD sub edx, ebx
        W32(c.esp + 0x2Cu, c.edx);  // 000CD0CF mov [esp+0x2C], edx
    }
    c.ebx = c.eax;  // 000CD0D3 mov ebx, eax
    c.eax = c.eax | 0x1u;  // 000CD0D5 or eax, 0x01
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esi + 0x21F8u)));  // 000CD0D8 imul eax, [esi+0x21F8]
    c.edx = c.ecx;  // 000CD0DF mov edx, ecx
    c.edx = c.edx & 0x1u;  // 000CD0E1 and edx, 0x01
    c.ebx = c.ebx & 0x1u;  // 000CD0E4 and ebx, 0x01
    c.ebx = c.ebx << 1u;  // 000CD0E7 shl ebx, 0x01
    c.ebx = c.ebx | c.edx;  // 000CD0E9 or ebx, edx
    c.edx = R32(c.esi + 0x21F8u);  // 000CD0EB mov edx, [esi+0x21F8]
    c.edx = c.edx + c.edx;  // 000CD0F1 add edx, edx
    Push(c, 0x8u);  // 000CD0F3 push 0x08
    Push(c, c.edx);  // 000CD0F5 push edx
    c.edx = R32(c.edi);  // 000CD0F6 mov edx, [edi]
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CD0F8 sar ecx, 0x01
    c.eax = c.eax + c.ecx;  // 000CD0FA add eax, ecx
    c.eax = c.eax + c.edx;  // 000CD0FC add eax, edx
    c.edx = R32(c.esi + 0x21F4u);  // 000CD0FE mov edx, [esi+0x21F4]
    Push(c, c.eax);  // 000CD104 push eax
    c.eax = R32(c.esi + 0x221Cu);  // 000CD105 mov eax, [esi+0x221C]
    c.eax = c.eax + c.edx;  // 000CD10B add eax, edx
    Push(c, c.eax);  // 000CD10D push eax
    CallAt(c, R32(c.ebx * 4 + 0x8C0208u), 0x000CD115);  // 000CD10E call [ebx*4+0x8C0208]
    c.eax = R32(c.esp + 0x20u);  // 000CD115 mov eax, [esp+0x20]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000CD119 cdq
    c.eax = c.eax - c.edx;  // 000CD11A sub eax, edx
    c.ecx = c.eax;  // 000CD11C mov ecx, eax
    c.eax = R32(c.esp + 0x3Cu);  // 000CD11E mov eax, [esp+0x3C]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000CD122 cdq
    c.eax = c.eax - c.edx;  // 000CD123 sub eax, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CD125 sar ecx, 0x01
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 000CD127 sar eax, 0x01
    c.edx = c.eax;  // 000CD129 mov edx, eax
    c.edx = c.edx & 0x1u;  // 000CD12B and edx, 0x01
    c.ebx = c.ecx;  // 000CD12E mov ebx, ecx
    c.edx = c.edx << 1u;  // 000CD130 shl edx, 0x01
    c.ebx = c.ebx & 0x1u;  // 000CD132 and ebx, 0x01
    c.edx = c.edx | c.ebx;  // 000CD135 or edx, ebx
    c.ebx = R32(c.esi + 0x2218u);  // 000CD137 mov ebx, [esi+0x2218]
    c.eax = c.eax | 0x1u;  // 000CD13D or eax, 0x01
    c.ebx = uint32_t(int32_t(c.ebx) >> 1u);  // 000CD140 sar ebx, 0x01
    c.ebx = c.ebx + c.eax;  // 000CD142 add ebx, eax
    c.eax = R32(c.esi + 0x21FCu);  // 000CD144 mov eax, [esi+0x21FC]
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(c.eax));  // 000CD14A imul ebx, eax
    W32(c.esp + 0x3Cu, c.edx);  // 000CD14D mov [esp+0x3C], edx
    c.edx = R32(c.esi + 0x21F4u);  // 000CD151 mov edx, [esi+0x21F4]
    c.ecx = c.ecx + c.edx;  // 000CD157 add ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CD159 sar ecx, 0x01
    c.ebx = c.ebx + c.ecx;  // 000CD15B add ebx, ecx
    c.ecx = R32(c.edi + 0x4u);  // 000CD15D mov ecx, [edi+0x04]
    Push(c, 0x4u);  // 000CD160 push 0x04
    c.eax = c.eax + c.eax;  // 000CD162 add eax, eax
    Push(c, c.eax);  // 000CD164 push eax
    c.ecx = c.ecx + c.ebx;  // 000CD165 add ecx, ebx
    Push(c, c.ecx);  // 000CD167 push ecx
    c.ecx = R32(c.esi + 0x2220u);  // 000CD168 mov ecx, [esi+0x2220]
    c.edx = uint32_t(int32_t(c.edx) >> 1u);  // 000CD16E sar edx, 0x01
    c.edx = c.edx + c.ecx;  // 000CD170 add edx, ecx
    Push(c, c.edx);  // 000CD172 push edx
    c.edx = R32(c.esp + 0x4Cu);  // 000CD173 mov edx, [esp+0x4C]
    CallAt(c, R32(c.edx * 4 + 0x8C0218u), 0x000CD17E);  // 000CD177 call [edx*4+0x8C0218]
    c.eax = R32(c.esi + 0x21FCu);  // 000CD17E mov eax, [esi+0x21FC]
    c.ecx = R32(c.edi + 0x8u);  // 000CD184 mov ecx, [edi+0x08]
    c.edx = R32(c.esi + 0x21F4u);  // 000CD187 mov edx, [esi+0x21F4]
    c.eax = c.eax << 1u;  // 000CD18D shl eax, 0x01
    Push(c, 0x4u);  // 000CD18F push 0x04
    Push(c, c.eax);  // 000CD191 push eax
    c.eax = R32(c.esi + 0x2224u);  // 000CD192 mov eax, [esi+0x2224]
    c.ecx = c.ecx + c.ebx;  // 000CD198 add ecx, ebx
    c.edx = uint32_t(int32_t(c.edx) >> 1u);  // 000CD19A sar edx, 0x01
    c.edx = c.edx + c.eax;  // 000CD19C add edx, eax
    c.eax = R32(c.esp + 0x54u);  // 000CD19E mov eax, [esp+0x54]
    Push(c, c.ecx);  // 000CD1A2 push ecx
    Push(c, c.edx);  // 000CD1A3 push edx
    CallAt(c, R32(c.eax * 4 + 0x8C0218u), 0x000CD1AB);  // 000CD1A4 call [eax*4+0x8C0218]
    c.edx = R32(c.esp + 0x44u);  // 000CD1AB mov edx, [esp+0x44]
    c.ecx = R32(c.esp + 0x4Cu);  // 000CD1AF mov ecx, [esp+0x4C]
    c.ebx = c.ecx + c.edx * 1;  // 000CD1B3 lea ebx, [ecx+edx*1]
    c.edx = R32(c.esp + 0x48u);  // 000CD1B6 mov edx, [esp+0x48]
    c.ebx = uint32_t(int32_t(c.ebx) >> 1u);  // 000CD1BA sar ebx, 0x01
    c.esp = c.esp + 0x30u;  // 000CD1BC add esp, 0x30
    c.ebx = c.ebx + c.edx;  // 000CD1BF add ebx, edx
    c.eax = R32(c.esp + 0x20u);  // 000CD1C1 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 000CD1C5 mov ecx, [esp+0x24]
    c.eax = c.eax + c.ebp;  // 000CD1C9 add eax, ebp
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 000CD1CB sar eax, 0x01
    c.edx = c.eax + c.ecx * 1 + 0x1u;  // 000CD1CD lea edx, [eax+ecx*1+0x01]
    c.eax = R32(c.esi + 0x21F4u);  // 000CD1D1 mov eax, [esi+0x21F4]
    c.eax = c.eax + c.eax;  // 000CD1D7 add eax, eax
    c.ecx = c.eax + c.ebx * 1;  // 000CD1D9 lea ecx, [eax+ebx*1]
    W32(c.esp + 0x24u, c.eax);  // 000CD1DC mov [esp+0x24], eax
    c.eax = R32(c.esi + 0x2218u);  // 000CD1E0 mov eax, [esi+0x2218]
    c.eax = c.eax + c.edx;  // 000CD1E6 add eax, edx
    W32(c.esp + 0x2Cu, c.edx);  // 000CD1E8 mov [esp+0x2C], edx
    c.edx = R32(c.esi + 0x2208u);  // 000CD1EC mov edx, [esi+0x2208]
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0x10u, c.ecx);  // 000CD1F4 mov [esp+0x10], ecx
    if (int32_t(ua) > int32_t(ub)) {  // 000CD1F8 jle 0x000CD210
        c.ebx = 0u;  // 000CD1FA xor ebx, ebx
        SetLow8(c.ebx, (int32_t(c.ecx) < 0) ? 1u : 0u);  // 000CD1FE setl bl
        c.ebx = c.ebx - 1u;  // 000CD201 dec ebx
        c.ebx = c.ebx & c.edx;  // 000CD202 and ebx, edx
        c.edx = R32(c.esp + 0x24u);  // 000CD204 mov edx, [esp+0x24]
        c.ecx = c.ebx;  // 000CD208 mov ecx, ebx
        W32(c.esp + 0x10u, c.ecx);  // 000CD20A mov [esp+0x10], ecx
        c.ebx = c.ebx - c.edx;  // 000CD20E sub ebx, edx
    }
    c.edx = R32(c.esi + 0x220Cu);  // 000CD210 mov edx, [esi+0x220C]
    if (int32_t(c.eax) > int32_t(c.edx)) {  // 000CD218 jle 0x000CD236
        c.ecx = 0u;  // 000CD21A xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.eax) < 0) ? 1u : 0u);  // 000CD21E setl cl
        c.ecx = c.ecx - 1u;  // 000CD221 dec ecx
        c.ecx = c.ecx & c.edx;  // 000CD222 and ecx, edx
        c.edx = R32(c.esi + 0x2218u);  // 000CD224 mov edx, [esi+0x2218]
        c.eax = c.ecx;  // 000CD22A mov eax, ecx
        c.ecx = c.ecx - c.edx;  // 000CD22C sub ecx, edx
        W32(c.esp + 0x2Cu, c.ecx);  // 000CD22E mov [esp+0x2C], ecx
        c.ecx = R32(c.esp + 0x10u);  // 000CD232 mov ecx, [esp+0x10]
    }
    c.edx = c.eax;  // 000CD236 mov edx, eax
    c.ecx = c.ecx & 0x1u;  // 000CD238 and ecx, 0x01
    c.eax = c.eax & 0xFFFFFFFEu;  // 000CD23B and eax, 0xFFFFFFFE
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esi + 0x21F8u)));  // 000CD23E imul eax, [esi+0x21F8]
    c.edx = c.edx & 0x1u;  // 000CD245 and edx, 0x01
    c.edx = c.edx << 1u;  // 000CD248 shl edx, 0x01
    c.edx = c.edx | c.ecx;  // 000CD24A or edx, ecx
    c.ecx = R32(c.esi + 0x21F8u);  // 000CD24C mov ecx, [esi+0x21F8]
    c.ecx = c.ecx + c.ecx;  // 000CD252 add ecx, ecx
    Push(c, 0x8u);  // 000CD254 push 0x08
    Push(c, c.ecx);  // 000CD256 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 000CD257 mov ecx, [esp+0x18]
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CD25B sar ecx, 0x01
    c.eax = c.eax + c.ecx;  // 000CD25D add eax, ecx
    c.eax = c.eax + R32(c.edi);  // 000CD25F add eax, [edi]
    c.ecx = R32(c.esi + 0x21F4u);  // 000CD261 mov ecx, [esi+0x21F4]
    Push(c, c.eax);  // 000CD267 push eax
    c.eax = R32(c.esi + 0x21F8u);  // 000CD268 mov eax, [esi+0x21F8]
    c.eax = c.eax + c.ecx;  // 000CD26E add eax, ecx
    c.eax = c.eax + R32(c.esi + 0x221Cu);  // 000CD270 add eax, [esi+0x221C]
    Push(c, c.eax);  // 000CD276 push eax
    CallAt(c, R32(c.edx * 4 + 0x8C0208u), 0x000CD27E);  // 000CD277 call [edx*4+0x8C0208]
    c.eax = c.ebx;  // 000CD27E mov eax, ebx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000CD280 cdq
    c.eax = c.eax - c.edx;  // 000CD281 sub eax, edx
    c.ebx = c.eax;  // 000CD283 mov ebx, eax
    c.eax = R32(c.esp + 0x3Cu);  // 000CD285 mov eax, [esp+0x3C]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000CD289 cdq
    c.eax = c.eax - c.edx;  // 000CD28A sub eax, edx
    c.edx = R32(c.esi + 0x21F4u);  // 000CD28C mov edx, [esi+0x21F4]
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 000CD292 sar eax, 0x01
    c.ecx = c.eax;  // 000CD294 mov ecx, eax
    c.ebx = uint32_t(int32_t(c.ebx) >> 1u);  // 000CD296 sar ebx, 0x01
    W32(c.esp + 0x20u, c.ebx);  // 000CD298 mov [esp+0x20], ebx
    c.ebx = c.ebx & 0x1u;  // 000CD29C and ebx, 0x01
    c.eax = c.eax & 0xFFFFFFFEu;  // 000CD29F and eax, 0xFFFFFFFE
    c.ecx = c.ecx & 0x1u;  // 000CD2A2 and ecx, 0x01
    c.ecx = c.ecx << 1u;  // 000CD2A5 shl ecx, 0x01
    c.ecx = c.ecx | c.ebx;  // 000CD2A7 or ecx, ebx
    c.ebx = R32(c.esi + 0x2218u);  // 000CD2A9 mov ebx, [esi+0x2218]
    c.ebx = uint32_t(int32_t(c.ebx) >> 1u);  // 000CD2AF sar ebx, 0x01
    c.ebx = c.ebx + c.eax;  // 000CD2B1 add ebx, eax
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(R32(c.esi + 0x21FCu)));  // 000CD2B3 imul ebx, [esi+0x21FC]
    c.eax = R32(c.esp + 0x20u);  // 000CD2BA mov eax, [esp+0x20]
    c.eax = c.eax + c.edx;  // 000CD2BE add eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 000CD2C0 sar eax, 0x01
    c.ebx = c.ebx + c.eax;  // 000CD2C2 add ebx, eax
    c.eax = R32(c.esi + 0x21FCu);  // 000CD2C4 mov eax, [esi+0x21FC]
    c.eax = c.eax + c.eax;  // 000CD2CA add eax, eax
    Push(c, 0x4u);  // 000CD2CC push 0x04
    Push(c, c.eax);  // 000CD2CE push eax
    c.eax = R32(c.edi + 0x4u);  // 000CD2CF mov eax, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 000CD2D2 add eax, ebx
    Push(c, c.eax);  // 000CD2D4 push eax
    c.eax = R32(c.esi + 0x21FCu);  // 000CD2D5 mov eax, [esi+0x21FC]
    c.edx = uint32_t(int32_t(c.edx) >> 1u);  // 000CD2DB sar edx, 0x01
    c.edx = c.edx + c.eax;  // 000CD2DD add edx, eax
    c.edx = c.edx + R32(c.esi + 0x2220u);  // 000CD2DF add edx, [esi+0x2220]
    Push(c, c.edx);  // 000CD2E5 push edx
    W32(c.esp + 0x4Cu, c.ecx);  // 000CD2E6 mov [esp+0x4C], ecx
    CallAt(c, R32(c.ecx * 4 + 0x8C0218u), 0x000CD2F1);  // 000CD2EA call [ecx*4+0x8C0218]
    c.eax = R32(c.esi + 0x21FCu);  // 000CD2F1 mov eax, [esi+0x21FC]
    c.edx = R32(c.edi + 0x8u);  // 000CD2F7 mov edx, [edi+0x08]
    Push(c, 0x4u);  // 000CD2FA push 0x04
    c.ecx = c.eax + c.eax * 1;  // 000CD2FC lea ecx, [eax+eax*1]
    Push(c, c.ecx);  // 000CD2FF push ecx
    c.ecx = R32(c.esi + 0x21F4u);  // 000CD300 mov ecx, [esi+0x21F4]
    c.edx = c.edx + c.ebx;  // 000CD306 add edx, ebx
    c.ebx = R32(c.esi + 0x2224u);  // 000CD308 mov ebx, [esi+0x2224]
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CD30E sar ecx, 0x01
    c.ecx = c.ecx + c.eax;  // 000CD310 add ecx, eax
    Push(c, c.edx);  // 000CD312 push edx
    c.edx = R32(c.esp + 0x58u);  // 000CD313 mov edx, [esp+0x58]
    c.ecx = c.ecx + c.ebx;  // 000CD317 add ecx, ebx
    Push(c, c.ecx);  // 000CD319 push ecx
    CallAt(c, R32(c.edx * 4 + 0x8C0218u), 0x000CD321);  // 000CD31A call [edx*4+0x8C0218]
    c.eax = R32(c.esi + 0x21F4u);  // 000CD321 mov eax, [esi+0x21F4]
    c.esp = c.esp + 0x30u;  // 000CD327 add esp, 0x30
    c.ebx = R32(c.esi + 0x2208u);  // 000CD32A mov ebx, [esi+0x2208]
    c.edx = c.eax + c.eax * 1;  // 000CD330 lea edx, [eax+eax*1]
    c.eax = R32(c.esp + 0x14u);  // 000CD333 mov eax, [esp+0x14]
    c.ecx = c.edx + c.eax * 1;  // 000CD337 lea ecx, [edx+eax*1]
    c.eax = R32(c.esi + 0x2218u);  // 000CD33A mov eax, [esi+0x2218]
    c.eax = c.eax + c.ebp;  // 000CD340 add eax, ebp
    if (int32_t(c.ecx) > int32_t(c.ebx)) {  // 000CD344 jle 0x000CD35E
        c.ebx = 0u;  // 000CD346 xor ebx, ebx
        ua = c.ecx;
        c.ecx = R32(c.esi + 0x2208u);  // 000CD34A mov ecx, [esi+0x2208]
        SetLow8(c.ebx, (int32_t(ua) < 0) ? 1u : 0u);  // 000CD350 setl bl
        c.ebx = c.ebx - 1u;  // 000CD353 dec ebx
        c.ecx = c.ecx & c.ebx;  // 000CD354 and ecx, ebx
        c.ebx = c.ecx;  // 000CD356 mov ebx, ecx
        c.ebx = c.ebx - c.edx;  // 000CD358 sub ebx, edx
        W32(c.esp + 0x14u, c.ebx);  // 000CD35A mov [esp+0x14], ebx
    }
    c.edx = R32(c.esi + 0x220Cu);  // 000CD35E mov edx, [esi+0x220C]
    if (int32_t(c.eax) > int32_t(c.edx)) {  // 000CD366 jle 0x000CD37E
        c.ebx = 0u;  // 000CD368 xor ebx, ebx
        SetLow8(c.ebx, (int32_t(c.eax) < 0) ? 1u : 0u);  // 000CD36C setl bl
        c.ebx = c.ebx - 1u;  // 000CD36F dec ebx
        c.ebx = c.ebx & c.edx;  // 000CD370 and ebx, edx
        c.edx = R32(c.esi + 0x2218u);  // 000CD372 mov edx, [esi+0x2218]
        c.eax = c.ebx;  // 000CD378 mov eax, ebx
        c.ebp = c.eax;  // 000CD37A mov ebp, eax
        c.ebp = c.ebp - c.edx;  // 000CD37C sub ebp, edx
    }
    c.ebx = c.eax;  // 000CD37E mov ebx, eax
    c.edx = c.ecx;  // 000CD380 mov edx, ecx
    c.edx = c.edx & 0x1u;  // 000CD382 and edx, 0x01
    c.ebx = c.ebx & 0x1u;  // 000CD385 and ebx, 0x01
    c.eax = c.eax & 0xFFFFFFFEu;  // 000CD388 and eax, 0xFFFFFFFE
    c.ebx = c.ebx << 1u;  // 000CD38B shl ebx, 0x01
    c.ebx = c.ebx | c.edx;  // 000CD38D or ebx, edx
    c.edx = R32(c.esi + 0x21F8u);  // 000CD38F mov edx, [esi+0x21F8]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.edx));  // 000CD395 imul eax, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CD398 sar ecx, 0x01
    c.eax = c.eax + c.ecx;  // 000CD39A add eax, ecx
    c.ecx = c.edx + c.edx * 1;  // 000CD39C lea ecx, [edx+edx*1]
    c.edx = R32(c.edi);  // 000CD39F mov edx, [edi]
    Push(c, 0x8u);  // 000CD3A1 push 0x08
    c.edx = c.edx + c.eax;  // 000CD3A3 add edx, eax
    Push(c, c.ecx);  // 000CD3A5 push ecx
    W32(c.esp + 0x34u, c.eax);  // 000CD3A6 mov [esp+0x34], eax
    c.eax = R32(c.esi + 0x221Cu);  // 000CD3AA mov eax, [esi+0x221C]
    Push(c, c.edx);  // 000CD3B0 push edx
    c.eax = c.eax + R32(c.esi + 0x21F4u);  // 000CD3B1 add eax, [esi+0x21F4]
    Push(c, c.eax);  // 000CD3B7 push eax
    CallAt(c, R32(c.ebx * 4 + 0x8C0228u), 0x000CD3BF);  // 000CD3B8 call [ebx*4+0x8C0228]
    c.eax = R32(c.esi + 0x21F8u);  // 000CD3BF mov eax, [esi+0x21F8]
    c.edx = R32(c.edi);  // 000CD3C5 mov edx, [edi]
    Push(c, 0x8u);  // 000CD3C7 push 0x08
    c.ecx = c.eax + c.eax * 1;  // 000CD3C9 lea ecx, [eax+eax*1]
    Push(c, c.ecx);  // 000CD3CC push ecx
    c.ecx = R32(c.esp + 0x44u);  // 000CD3CD mov ecx, [esp+0x44]
    c.edx = c.edx + c.eax;  // 000CD3D1 add edx, eax
    c.edx = c.edx + c.ecx;  // 000CD3D3 add edx, ecx
    c.ecx = R32(c.esi + 0x221Cu);  // 000CD3D5 mov ecx, [esi+0x221C]
    Push(c, c.edx);  // 000CD3DB push edx
    c.edx = R32(c.esi + 0x21F4u);  // 000CD3DC mov edx, [esi+0x21F4]
    c.ecx = c.ecx + c.eax;  // 000CD3E2 add ecx, eax
    c.ecx = c.ecx + c.edx;  // 000CD3E4 add ecx, edx
    Push(c, c.ecx);  // 000CD3E6 push ecx
    CallAt(c, R32(c.ebx * 4 + 0x8C0228u), 0x000CD3EE);  // 000CD3E7 call [ebx*4+0x8C0228]
    c.eax = R32(c.esp + 0x34u);  // 000CD3EE mov eax, [esp+0x34]
    c.ebx = R32(c.esi + 0x2218u);  // 000CD3F2 mov ebx, [esi+0x2218]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000CD3F8 cdq
    c.eax = c.eax - c.edx;  // 000CD3F9 sub eax, edx
    c.ecx = c.eax;  // 000CD3FB mov ecx, eax
    c.eax = c.ebp;  // 000CD3FD mov eax, ebp
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000CD3FF cdq
    c.eax = c.eax - c.edx;  // 000CD400 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 000CD402 sar eax, 0x01
    c.ebp = c.eax;  // 000CD404 mov ebp, eax
    c.eax = c.eax & 0xFFFFFFFEu;  // 000CD406 and eax, 0xFFFFFFFE
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CD409 sar ecx, 0x01
    c.ebx = uint32_t(int32_t(c.ebx) >> 1u);  // 000CD40B sar ebx, 0x01
    c.ebx = c.ebx + c.eax;  // 000CD40D add ebx, eax
    c.eax = R32(c.esi + 0x21FCu);  // 000CD40F mov eax, [esi+0x21FC]
    c.edx = c.ecx;  // 000CD415 mov edx, ecx
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(c.eax));  // 000CD417 imul ebx, eax
    c.edx = c.edx & 0x1u;  // 000CD41A and edx, 0x01
    c.ebp = c.ebp & 0x1u;  // 000CD41D and ebp, 0x01
    c.ebp = c.ebp << 1u;  // 000CD420 shl ebp, 0x01
    c.ebp = c.ebp | c.edx;  // 000CD422 or ebp, edx
    c.edx = R32(c.esi + 0x21F4u);  // 000CD424 mov edx, [esi+0x21F4]
    c.ecx = c.ecx + c.edx;  // 000CD42A add ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CD42C sar ecx, 0x01
    c.ebx = c.ebx + c.ecx;  // 000CD42E add ebx, ecx
    c.ecx = R32(c.edi + 0x4u);  // 000CD430 mov ecx, [edi+0x04]
    Push(c, 0x4u);  // 000CD433 push 0x04
    c.eax = c.eax + c.eax;  // 000CD435 add eax, eax
    Push(c, c.eax);  // 000CD437 push eax
    c.eax = R32(c.esi + 0x2220u);  // 000CD438 mov eax, [esi+0x2220]
    c.ecx = c.ecx + c.ebx;  // 000CD43E add ecx, ebx
    c.edx = uint32_t(int32_t(c.edx) >> 1u);  // 000CD440 sar edx, 0x01
    Push(c, c.ecx);  // 000CD442 push ecx
    c.edx = c.edx + c.eax;  // 000CD443 add edx, eax
    Push(c, c.edx);  // 000CD445 push edx
    CallAt(c, R32(c.ebp * 4 + 0x8C0238u), 0x000CD44D);  // 000CD446 call [ebp*4+0x8C0238]
    c.eax = R32(c.esi + 0x21FCu);  // 000CD44D mov eax, [esi+0x21FC]
    c.ecx = R32(c.edi + 0x4u);  // 000CD453 mov ecx, [edi+0x04]
    Push(c, 0x4u);  // 000CD456 push 0x04
    c.edx = c.eax + c.eax * 1;  // 000CD458 lea edx, [eax+eax*1]
    c.ecx = c.ecx + c.eax;  // 000CD45B add ecx, eax
    Push(c, c.edx);  // 000CD45D push edx
    c.ecx = c.ecx + c.ebx;  // 000CD45E add ecx, ebx
    c.edx = R32(c.esi + 0x21F4u);  // 000CD460 mov edx, [esi+0x21F4]
    c.edx = uint32_t(int32_t(c.edx) >> 1u);  // 000CD466 sar edx, 0x01
    Push(c, c.ecx);  // 000CD468 push ecx
    c.ecx = R32(c.esi + 0x2220u);  // 000CD469 mov ecx, [esi+0x2220]
    c.edx = c.edx + c.eax;  // 000CD46F add edx, eax
    c.edx = c.edx + c.ecx;  // 000CD471 add edx, ecx
    Push(c, c.edx);  // 000CD473 push edx
    CallAt(c, R32(c.ebp * 4 + 0x8C0238u), 0x000CD47B);  // 000CD474 call [ebp*4+0x8C0238]
    c.eax = R32(c.esi + 0x21FCu);  // 000CD47B mov eax, [esi+0x21FC]
    c.ecx = R32(c.edi + 0x8u);  // 000CD481 mov ecx, [edi+0x08]
    c.edx = R32(c.esi + 0x21F4u);  // 000CD484 mov edx, [esi+0x21F4]
    c.esp = c.esp + 0x40u;  // 000CD48A add esp, 0x40
    Push(c, 0x4u);  // 000CD48D push 0x04
    c.eax = c.eax << 1u;  // 000CD48F shl eax, 0x01
    Push(c, c.eax);  // 000CD491 push eax
    c.ecx = c.ecx + c.ebx;  // 000CD492 add ecx, ebx
    Push(c, c.ecx);  // 000CD494 push ecx
    c.ecx = R32(c.esi + 0x2224u);  // 000CD495 mov ecx, [esi+0x2224]
    c.edx = uint32_t(int32_t(c.edx) >> 1u);  // 000CD49B sar edx, 0x01
    c.edx = c.edx + c.ecx;  // 000CD49D add edx, ecx
    Push(c, c.edx);  // 000CD49F push edx
    CallAt(c, R32(c.ebp * 4 + 0x8C0238u), 0x000CD4A7);  // 000CD4A0 call [ebp*4+0x8C0238]
    c.eax = R32(c.esi + 0x21FCu);  // 000CD4A7 mov eax, [esi+0x21FC]
    c.edx = R32(c.edi + 0x8u);  // 000CD4AD mov edx, [edi+0x08]
    c.edi = R32(c.esi + 0x2224u);  // 000CD4B0 mov edi, [esi+0x2224]
    Push(c, 0x4u);  // 000CD4B6 push 0x04
    c.ecx = c.eax + c.eax * 1;  // 000CD4B8 lea ecx, [eax+eax*1]
    Push(c, c.ecx);  // 000CD4BB push ecx
    c.ecx = R32(c.esi + 0x21F4u);  // 000CD4BC mov ecx, [esi+0x21F4]
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CD4C2 sar ecx, 0x01
    c.edx = c.edx + c.eax;  // 000CD4C4 add edx, eax
    c.edx = c.edx + c.ebx;  // 000CD4C6 add edx, ebx
    c.ecx = c.ecx + c.eax;  // 000CD4C8 add ecx, eax
    Push(c, c.edx);  // 000CD4CA push edx
    c.ecx = c.ecx + c.edi;  // 000CD4CB add ecx, edi
    Push(c, c.ecx);  // 000CD4CD push ecx
    CallAt(c, R32(c.ebp * 4 + 0x8C0238u), 0x000CD4D5);  // 000CD4CE call [ebp*4+0x8C0238]
    c.esp = c.esp + 0x20u;  // 000CD4D5 add esp, 0x20
    c.edi = Pop(c);  // 000CD4D8 pop edi
    c.esi = Pop(c);  // 000CD4D9 pop esi
    c.ebp = Pop(c);  // 000CD4DA pop ebp
    c.ebx = Pop(c);  // 000CD4DB pop ebx
    c.esp = c.esp + 0x18u;  // 000CD4DC add esp, 0x18
    return Ret(c, 0x8);  // 000CD4DF ret 0x08
}

// MovieVid_PredictLastMotion (000CD4F0)
// MovieVid_PredictLastMotion: a macroblock predicted from the reference by the motion's vector (+0x20 x, +0x24 y,
// half pixels), the position clamped to the picture (+0x2208, +0x2214; a negative one to 0); the luma by the table's
// entry for its half-pixel bits, the chroma at half the vector (rounded toward 0) by entries 4..7
void MovieVid_PredictLastMotion(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 000CD4F0 push ecx
    Push(c, c.ebx);  // 000CD4F1 push ebx
    Push(c, c.ebp);  // 000CD4F2 push ebp
    Push(c, c.esi);  // 000CD4F3 push esi
    c.esi = c.ecx;  // 000CD4F4 mov esi, ecx
    c.ecx = R32(c.esp + 0x14u);  // 000CD4F6 mov ecx, [esp+0x14]
    c.eax = R32(c.ecx + 0x20u);  // 000CD4FA mov eax, [ecx+0x20]
    c.ebp = R32(c.esi + 0x2218u);  // 000CD4FD mov ebp, [esi+0x2218]
    c.ebx = R32(c.esi + 0x2208u);  // 000CD503 mov ebx, [esi+0x2208]
    Push(c, c.edi);  // 000CD509 push edi
    c.edi = R32(c.ecx + 0x24u);  // 000CD50A mov edi, [ecx+0x24]
    c.ecx = R32(c.esi + 0x21F4u);  // 000CD50D mov ecx, [esi+0x21F4]
    c.edx = c.ecx + c.ecx * 1;  // 000CD513 lea edx, [ecx+ecx*1]
    c.ecx = c.edx + c.eax * 1;  // 000CD516 lea ecx, [edx+eax*1]
    c.ebp = c.ebp << 1u;  // 000CD519 shl ebp, 0x01
    ua = c.ecx; ub = c.ebx;
    W32(c.esp + 0x10u, c.eax);  // 000CD51D mov [esp+0x10], eax
    c.eax = c.edi + c.ebp * 1;  // 000CD521 lea eax, [edi+ebp*1]
    if (int32_t(ua) > int32_t(ub)) {  // 000CD524 jle 0x000CD53E
        c.ebx = 0u;  // 000CD526 xor ebx, ebx
        ua = c.ecx;
        c.ecx = R32(c.esi + 0x2208u);  // 000CD52A mov ecx, [esi+0x2208]
        SetLow8(c.ebx, (int32_t(ua) < 0) ? 1u : 0u);  // 000CD530 setl bl
        c.ebx = c.ebx - 1u;  // 000CD533 dec ebx
        c.ecx = c.ecx & c.ebx;  // 000CD534 and ecx, ebx
        c.ebx = c.ecx;  // 000CD536 mov ebx, ecx
        c.ebx = c.ebx - c.edx;  // 000CD538 sub ebx, edx
        W32(c.esp + 0x10u, c.ebx);  // 000CD53A mov [esp+0x10], ebx
    }
    c.edx = R32(c.esi + 0x2214u);  // 000CD53E mov edx, [esi+0x2214]
    if (int32_t(c.eax) > int32_t(c.edx)) {  // 000CD546 jle 0x000CD558
        c.ebx = 0u;  // 000CD548 xor ebx, ebx
        SetLow8(c.ebx, (int32_t(c.eax) < 0) ? 1u : 0u);  // 000CD54C setl bl
        c.ebx = c.ebx - 1u;  // 000CD54F dec ebx
        c.ebx = c.ebx & c.edx;  // 000CD550 and ebx, edx
        c.eax = c.ebx;  // 000CD552 mov eax, ebx
        c.edi = c.eax;  // 000CD554 mov edi, eax
        c.edi = c.edi - c.ebp;  // 000CD556 sub edi, ebp
    }
    c.edx = R32(c.esi + 0x21F8u);  // 000CD558 mov edx, [esi+0x21F8]
    c.ebx = c.eax;  // 000CD55E mov ebx, eax
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 000CD560 sar eax, 0x01
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.edx));  // 000CD562 imul eax, edx
    c.ebp = c.ecx;  // 000CD565 mov ebp, ecx
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CD567 sar ecx, 0x01
    c.eax = c.eax + c.ecx;  // 000CD569 add eax, ecx
    c.ecx = R32(c.esp + 0x18u);  // 000CD56B mov ecx, [esp+0x18]
    Push(c, 0x10u);  // 000CD56F push 0x10
    Push(c, c.edx);  // 000CD571 push edx
    c.eax = c.eax + R32(c.ecx);  // 000CD572 add eax, [ecx]
    c.edx = R32(c.esi + 0x221Cu);  // 000CD574 mov edx, [esi+0x221C]
    Push(c, c.eax);  // 000CD57A push eax
    c.eax = R32(c.esi + 0x21F4u);  // 000CD57B mov eax, [esi+0x21F4]
    c.ebx = c.ebx & 0x1u;  // 000CD581 and ebx, 0x01
    c.edx = c.edx + c.eax;  // 000CD584 add edx, eax
    c.eax = R32(c.esp + 0x28u);  // 000CD586 mov eax, [esp+0x28]
    c.ebx = c.ebx << 1u;  // 000CD58A shl ebx, 0x01
    c.ebp = c.ebp & 0x1u;  // 000CD58C and ebp, 0x01
    c.ebx = c.ebx | c.ebp;  // 000CD58F or ebx, ebp
    Push(c, c.edx);  // 000CD591 push edx
    CallAt(c, R32(c.eax + c.ebx * 4), 0x000CD595);  // 000CD592 call [eax+ebx*4]
    c.eax = R32(c.esp + 0x20u);  // 000CD595 mov eax, [esp+0x20]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000CD599 cdq
    c.eax = c.eax - c.edx;  // 000CD59A sub eax, edx
    c.ebp = c.eax;  // 000CD59C mov ebp, eax
    c.eax = c.edi;  // 000CD59E mov eax, edi
    c.edi = R32(c.esi + 0x2218u);  // 000CD5A0 mov edi, [esi+0x2218]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000CD5A6 cdq
    c.eax = c.eax - c.edx;  // 000CD5A7 sub eax, edx
    c.edx = R32(c.esi + 0x21FCu);  // 000CD5A9 mov edx, [esi+0x21FC]
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 000CD5AF sar eax, 0x01
    c.edi = c.edi + c.eax;  // 000CD5B1 add edi, eax
    c.ebx = c.eax;  // 000CD5B3 mov ebx, eax
    c.ebp = uint32_t(int32_t(c.ebp) >> 1u);  // 000CD5B5 sar ebp, 0x01
    c.edi = uint32_t(int32_t(c.edi) >> 1u);  // 000CD5B7 sar edi, 0x01
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(c.edx));  // 000CD5B9 imul edi, edx
    c.ebx = c.ebx & 0x1u;  // 000CD5BC and ebx, 0x01
    c.ecx = c.ebp;  // 000CD5BF mov ecx, ebp
    c.ecx = c.ecx & 0x1u;  // 000CD5C1 and ecx, 0x01
    c.ebx = c.ebx << 1u;  // 000CD5C4 shl ebx, 0x01
    c.ebx = c.ebx | c.ecx;  // 000CD5C6 or ebx, ecx
    c.ecx = R32(c.esi + 0x21F4u);  // 000CD5C8 mov ecx, [esi+0x21F4]
    c.eax = c.ecx + c.ebp * 1;  // 000CD5CE lea eax, [ecx+ebp*1]
    c.ebp = R32(c.esp + 0x2Cu);  // 000CD5D1 mov ebp, [esp+0x2C]
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 000CD5D5 sar eax, 0x01
    Push(c, 0x8u);  // 000CD5D7 push 0x08
    Push(c, c.edx);  // 000CD5D9 push edx
    c.edx = R32(c.esp + 0x30u);  // 000CD5DA mov edx, [esp+0x30]
    c.edi = c.edi + c.eax;  // 000CD5DE add edi, eax
    c.eax = R32(c.edx + 0x4u);  // 000CD5E0 mov eax, [edx+0x04]
    c.eax = c.eax + c.edi;  // 000CD5E3 add eax, edi
    Push(c, c.eax);  // 000CD5E5 push eax
    c.eax = R32(c.esi + 0x2220u);  // 000CD5E6 mov eax, [esi+0x2220]
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CD5EC sar ecx, 0x01
    c.ecx = c.ecx + c.eax;  // 000CD5EE add ecx, eax
    Push(c, c.ecx);  // 000CD5F0 push ecx
    CallAt(c, R32(c.ebp + c.ebx * 4 + 0x10u), 0x000CD5F5);  // 000CD5F1 call [ebp+ebx*4+0x10]
    c.ecx = R32(c.esi + 0x21FCu);  // 000CD5F5 mov ecx, [esi+0x21FC]
    c.edx = R32(c.esp + 0x38u);  // 000CD5FB mov edx, [esp+0x38]
    c.eax = R32(c.edx + 0x8u);  // 000CD5FF mov eax, [edx+0x08]
    Push(c, 0x8u);  // 000CD602 push 0x08
    Push(c, c.ecx);  // 000CD604 push ecx
    c.ecx = R32(c.esi + 0x21F4u);  // 000CD605 mov ecx, [esi+0x21F4]
    c.eax = c.eax + c.edi;  // 000CD60B add eax, edi
    c.edi = R32(c.esi + 0x2224u);  // 000CD60D mov edi, [esi+0x2224]
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000CD613 sar ecx, 0x01
    Push(c, c.eax);  // 000CD615 push eax
    c.ecx = c.ecx + c.edi;  // 000CD616 add ecx, edi
    Push(c, c.ecx);  // 000CD618 push ecx
    CallAt(c, R32(c.ebp + c.ebx * 4 + 0x10u), 0x000CD61D);  // 000CD619 call [ebp+ebx*4+0x10]
    c.esp = c.esp + 0x30u;  // 000CD61D add esp, 0x30
    c.edi = Pop(c);  // 000CD620 pop edi
    c.esi = Pop(c);  // 000CD621 pop esi
    c.ebp = Pop(c);  // 000CD622 pop ebp
    c.ebx = Pop(c);  // 000CD623 pop ebx
    c.ecx = Pop(c);  // 000CD624 pop ecx
    return Ret(c, 0x8);  // 000CD625 ret 0x08
}

// MovieVid_PredictZeroMotion (000CD630)
// MovieVid_PredictZeroMotion: a macroblock predicted with no motion: the motion's vectors (+0x20..+0x2c) cleared,
// then the macroblock's luma (16 rows) and both chroma planes (8 rows, half the offsets) copied from the reference
// planes (the motion's +0, +4, +8) by the motion-compensation table's first and fifth entries. The decoder: +0x21f4
// the macroblock's x, +0x2218 its y, +0x21f8 the luma stride, +0x21fc the chroma stride, +0x221c..+0x2224 the
// destination planes
void MovieVid_PredictZeroMotion(X86Context& c) {
    Push(c, c.ebx);  // 000CD630 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 000CD631 mov ebx, [esp+0x08]
    Push(c, c.ebp);  // 000CD635 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 000CD636 mov ebp, [esp+0x10]
    c.eax = 0u;  // 000CD63A xor eax, eax
    Push(c, c.esi);  // 000CD63C push esi
    W32(c.ebx + 0x24u, c.eax);  // 000CD63D mov [ebx+0x24], eax
    W32(c.ebx + 0x20u, c.eax);  // 000CD640 mov [ebx+0x20], eax
    W32(c.ebx + 0x2Cu, c.eax);  // 000CD643 mov [ebx+0x2C], eax
    W32(c.ebx + 0x28u, c.eax);  // 000CD646 mov [ebx+0x28], eax
    c.esi = c.ecx;  // 000CD649 mov esi, ecx
    c.eax = R32(c.esi + 0x21F8u);  // 000CD64B mov eax, [esi+0x21F8]
    c.edx = R32(c.esi + 0x2218u);  // 000CD651 mov edx, [esi+0x2218]
    c.ecx = R32(c.esi + 0x21F4u);  // 000CD657 mov ecx, [esi+0x21F4]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(c.eax));  // 000CD65D imul edx, eax
    Push(c, c.edi);  // 000CD660 push edi
    Push(c, 0x10u);  // 000CD661 push 0x10
    Push(c, c.eax);  // 000CD663 push eax
    c.edx = c.edx + R32(c.ebx);  // 000CD664 add edx, [ebx]
    c.eax = R32(c.esi + 0x221Cu);  // 000CD666 mov eax, [esi+0x221C]
    c.edx = c.edx + c.ecx;  // 000CD66C add edx, ecx
    Push(c, c.edx);  // 000CD66E push edx
    c.eax = c.eax + c.ecx;  // 000CD66F add eax, ecx
    Push(c, c.eax);  // 000CD671 push eax
    CallAt(c, R32(c.ebp), 0x000CD675);  // 000CD672 call [ebp]
    c.ecx = R32(c.esi + 0x21FCu);  // 000CD675 mov ecx, [esi+0x21FC]
    c.edi = R32(c.esi + 0x2218u);  // 000CD67B mov edi, [esi+0x2218]
    c.eax = R32(c.esi + 0x21F4u);  // 000CD681 mov eax, [esi+0x21F4]
    c.edx = R32(c.esi + 0x2220u);  // 000CD687 mov edx, [esi+0x2220]
    c.edi = uint32_t(int32_t(c.edi) >> 1u);  // 000CD68D sar edi, 0x01
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(c.ecx));  // 000CD68F imul edi, ecx
    Push(c, 0x8u);  // 000CD692 push 0x08
    Push(c, c.ecx);  // 000CD694 push ecx
    c.ecx = R32(c.ebx + 0x4u);  // 000CD695 mov ecx, [ebx+0x04]
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 000CD698 sar eax, 0x01
    c.edi = c.edi + c.eax;  // 000CD69A add edi, eax
    c.ecx = c.ecx + c.edi;  // 000CD69C add ecx, edi
    Push(c, c.ecx);  // 000CD69E push ecx
    c.edx = c.edx + c.eax;  // 000CD69F add edx, eax
    Push(c, c.edx);  // 000CD6A1 push edx
    CallAt(c, R32(c.ebp + 0x10u), 0x000CD6A5);  // 000CD6A2 call [ebp+0x10]
    c.ecx = R32(c.ebx + 0x8u);  // 000CD6A5 mov ecx, [ebx+0x08]
    c.eax = R32(c.esi + 0x21FCu);  // 000CD6A8 mov eax, [esi+0x21FC]
    c.edx = R32(c.esi + 0x21F4u);  // 000CD6AE mov edx, [esi+0x21F4]
    Push(c, 0x8u);  // 000CD6B4 push 0x08
    c.ecx = c.ecx + c.edi;  // 000CD6B6 add ecx, edi
    c.edi = R32(c.esi + 0x2224u);  // 000CD6B8 mov edi, [esi+0x2224]
    Push(c, c.eax);  // 000CD6BE push eax
    c.edx = uint32_t(int32_t(c.edx) >> 1u);  // 000CD6BF sar edx, 0x01
    Push(c, c.ecx);  // 000CD6C1 push ecx
    c.edx = c.edx + c.edi;  // 000CD6C2 add edx, edi
    Push(c, c.edx);  // 000CD6C4 push edx
    CallAt(c, R32(c.ebp + 0x10u), 0x000CD6C8);  // 000CD6C5 call [ebp+0x10]
    c.esp = c.esp + 0x30u;  // 000CD6C8 add esp, 0x30
    c.edi = Pop(c);  // 000CD6CB pop edi
    c.esi = Pop(c);  // 000CD6CC pop esi
    c.ebp = Pop(c);  // 000CD6CD pop ebp
    c.ebx = Pop(c);  // 000CD6CE pop ebx
    return Ret(c, 0x8);  // 000CD6CF ret 0x08
}

// MovieVid_DecodeMacroblocks (000CD6E0)
// MovieVid_DecodeMacroblocks: a slice of the decoder's (ecx) picture: its first four bytes (+0x140, xor 0xa6) read
// into the bit reader, the DC predictors reset, the quantizer scale taken, the vectors
// cleared and the extra slice information skipped; the first macroblock address increment places it (+0x21f4 x,
// +0x2218 y, a row down per width +0x4). Then each macroblock: its type (MovieVid_ReadMacroblockType; 0x10 a new
// quantizer scale); intra (1) the vectors cleared and its six blocks decoded (MovieVid_DecodeIntraBlock: four luma
// in 8 by 8, by rows of the field (0x20) or of the frame, two chroma); otherwise its forward (8) and backward (4)
// predictions by the motion type (bits 6 and 7), the coded blocks (2) by their pattern added in, and the DC
// predictors reset. After each, the next across; the address increment's skipped macroblocks predicted as the last
// one (P pictures +0x2164 == 2 with no motion, others by the last vectors and directions). Returns 1 for a slice
// that does not start in the picture or whose first increment is not a code; 0 at the picture's end (+0x2230 set) or
// at a later increment that is not a code (the slice's end)
void MovieVid_DecodeMacroblocks(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 000CD6E0 sub esp, 0x0C
    Push(c, c.ebx);  // 000CD6E3 push ebx
    Push(c, c.ebp);  // 000CD6E4 push ebp
    Push(c, c.esi);  // 000CD6E5 push esi
    c.esi = c.ecx;  // 000CD6E6 mov esi, ecx
    c.eax = R32(c.esi + 0x140u);  // 000CD6E8 mov eax, [esi+0x140]
    c.ecx = uint32_t(R8(c.eax + 0x1u));  // 000CD6EE movzx ecx, byte ptr [eax+0x01]
    SetHigh8(c.ecx, uint32_t(R8(c.eax)));  // 000CD6F2 mov ch, byte ptr [eax]
    c.edx = uint32_t(R8(c.eax + 0x2u));  // 000CD6F4 movzx edx, byte ptr [eax+0x02]
    c.eax = c.eax + 0x4u;  // 000CD6F8 add eax, 0x04
    Push(c, c.edi);  // 000CD6FB push edi
    c.edi = 0u;  // 000CD6FC xor edi, edi
    c.ecx = c.ecx << 8u;  // 000CD6FE shl ecx, 0x08
    c.ecx = c.ecx | c.edx;  // 000CD701 or ecx, edx
    c.edx = uint32_t(R8(c.eax - 0x1u));  // 000CD703 movzx edx, byte ptr [eax-0x01]
    c.ecx = c.ecx << 8u;  // 000CD707 shl ecx, 0x08
    c.ecx = c.ecx | c.edx;  // 000CD70A or ecx, edx
    W32(c.esi + 0x140u, c.eax);  // 000CD70C mov [esi+0x140], eax
    c.eax = 0x4000u;  // 000CD712 mov eax, 0x4000
    W32(c.esi + 0x14Cu, c.ecx);  // 000CD717 mov [esi+0x14C], ecx
    W16(c.esi + 0x21F0u, uint16_t((c.eax & 0xFFFF)));  // 000CD71D mov word ptr [esi+0x21F0], ax
    W16(c.esi + 0x21EEu, uint16_t((c.eax & 0xFFFF)));  // 000CD724 mov word ptr [esi+0x21EE], ax
    W16(c.esi + 0x21ECu, uint16_t((c.eax & 0xFFFF)));  // 000CD72B mov word ptr [esi+0x21EC], ax
    c.ecx = c.ecx ^ 0xA6A6A6A6u;  // 000CD732 xor ecx, 0xA6A6A6A6
    c.eax = c.ecx;  // 000CD738 mov eax, ecx
    c.eax = c.eax >> 27u;  // 000CD73A shr eax, 0x1B
    c.eax = c.eax << 7u;  // 000CD73D shl eax, 0x07
    c.eax = c.eax + c.esi;  // 000CD740 add eax, esi
    c.ecx = c.ecx << 5u;  // 000CD742 shl ecx, 0x05
    c.edx = c.eax + 0x160u;  // 000CD745 lea edx, [eax+0x160]
    c.eax = c.eax + 0x1160u;  // 000CD74B add eax, 0x1160
    ua = c.ecx;
    W32(c.esi + 0x218Cu, c.edi);  // 000CD752 mov [esi+0x218C], edi
    W32(c.esi + 0x2188u, c.edi);  // 000CD758 mov [esi+0x2188], edi
    W32(c.esi + 0x2194u, c.edi);  // 000CD75E mov [esi+0x2194], edi
    W32(c.esi + 0x2190u, c.edi);  // 000CD764 mov [esi+0x2190], edi
    W32(c.esi + 0x21C4u, c.edi);  // 000CD76A mov [esi+0x21C4], edi
    W32(c.esi + 0x21C0u, c.edi);  // 000CD770 mov [esi+0x21C0], edi
    W32(c.esi + 0x21CCu, c.edi);  // 000CD776 mov [esi+0x21CC], edi
    W32(c.esi + 0x21C8u, c.edi);  // 000CD77C mov [esi+0x21C8], edi
    W32(c.esi + 0x14Cu, c.ecx);  // 000CD782 mov [esi+0x14C], ecx
    W32(c.esi + 0x150u, 0xFFFFFFF5u);  // 000CD788 mov dword ptr [esi+0x150], 0xFFFFFFF5
    W32(c.esi + 0x158u, c.edx);  // 000CD792 mov [esi+0x158], edx
    W32(c.esi + 0x15Cu, c.eax);  // 000CD798 mov [esi+0x15C], eax
    if (int32_t(ua) >= 0) goto loc_000CD806;  // 000CD79E jns 0x000CD806
loc_000CD7A0:
    c.ecx = R32(c.esi + 0x150u);  // 000CD7A0 mov ecx, [esi+0x150]
    c.edx = R32(c.esi + 0x14Cu);  // 000CD7A6 mov edx, [esi+0x14C]
    c.ecx = c.ecx + 0x9u;  // 000CD7AC add ecx, 0x09
    c.edx = c.edx << 9u;  // 000CD7AF shl edx, 0x09
    ua = c.ecx; ub = c.edi;
    W32(c.esi + 0x14Cu, c.edx);  // 000CD7B4 mov [esi+0x14C], edx
    W32(c.esi + 0x150u, c.ecx);  // 000CD7BA mov [esi+0x150], ecx
    if (int32_t(ua) > int32_t(ub)) {  // 000CD7C0 jle 0x000CD7FC
        c.eax = R32(c.esi + 0x140u);  // 000CD7C2 mov eax, [esi+0x140]
        c.ebp = uint32_t(R8(c.eax));  // 000CD7C8 movzx ebp, byte ptr [eax]
        c.ebx = uint32_t(R8(c.eax + 0x1u));  // 000CD7CB movzx ebx, byte ptr [eax+0x01]
        c.ebx = c.ebx ^ 0xA6u;  // 000CD7CF xor ebx, 0xA6
        c.ebp = c.ebp ^ 0xA6u;  // 000CD7D5 xor ebp, 0xA6
        c.ebp = c.ebp << 8u;  // 000CD7DB shl ebp, 0x08
        c.ebx = c.ebx | c.ebp;  // 000CD7DE or ebx, ebp
        c.ebx = c.ebx << (c.ecx & 31);  // 000CD7E0 shl ebx, cl
        c.eax = c.eax + 0x2u;  // 000CD7E2 add eax, 0x02
        W32(c.esi + 0x140u, c.eax);  // 000CD7E5 mov [esi+0x140], eax
        c.ebx = c.ebx | c.edx;  // 000CD7EB or ebx, edx
        c.ecx = c.ecx + 0xFFFFFFF0u;  // 000CD7ED add ecx, 0xFFFFFFF0
        W32(c.esi + 0x14Cu, c.ebx);  // 000CD7F0 mov [esi+0x14C], ebx
        W32(c.esi + 0x150u, c.ecx);  // 000CD7F6 mov [esi+0x150], ecx
    }
    c.eax = R32(c.esi + 0x14Cu);  // 000CD7FC mov eax, [esi+0x14C]
    if (int32_t(c.eax) < 0) goto loc_000CD7A0;  // 000CD804 js 0x000CD7A0
loc_000CD806:
    ua = R32(c.esi + 0x14Cu); ub = 0x8000000u;
    W32(c.esp + 0x10u, c.edi);  // 000CD810 mov [esp+0x10], edi
    if (ua >= ub) goto loc_000CD8B8;  // 000CD814 jnb 0x000CD8B8
    // 000CD81A lea ebx, [ebx] (filler)
loc_000CD820:
    c.eax = R32(c.esi + 0x14Cu);  // 000CD820 mov eax, [esi+0x14C]
    if (c.eax >= 0x1800000u) goto loc_000CD8CC;  // 000CD82B jnb 0x000CD8CC
    c.ecx = c.eax;  // 000CD831 mov ecx, eax
    c.ecx = c.ecx & 0xFFF00000u;  // 000CD833 and ecx, 0xFFF00000
    if (c.ecx != 0x800000u) goto loc_000CE047;  // 000CD83F jnz 0x000CE047
    c.ecx = R32(c.esp + 0x10u);  // 000CD845 mov ecx, [esp+0x10]
    c.ebx = R32(c.esi + 0x150u);  // 000CD849 mov ebx, [esi+0x150]
    c.ecx = c.ecx + 0x21u;  // 000CD84F add ecx, 0x21
    c.ebx = c.ebx + 0xBu;  // 000CD852 add ebx, 0x0B
    W32(c.esp + 0x10u, c.ecx);  // 000CD855 mov [esp+0x10], ecx
    c.eax = c.eax << 11u;  // 000CD859 shl eax, 0x0B
    c.ecx = c.ebx;  // 000CD85C mov ecx, ebx
    ua = c.ecx; ub = c.edi;
    W32(c.esi + 0x14Cu, c.eax);  // 000CD860 mov [esi+0x14C], eax
    W32(c.esi + 0x150u, c.ebx);  // 000CD866 mov [esi+0x150], ebx
    if (int32_t(ua) > int32_t(ub)) {  // 000CD86C jle 0x000CD8A8
        c.edx = R32(c.esi + 0x140u);  // 000CD86E mov edx, [esi+0x140]
        c.ebp = uint32_t(R8(c.edx));  // 000CD874 movzx ebp, byte ptr [edx]
        c.ebx = uint32_t(R8(c.edx + 0x1u));  // 000CD877 movzx ebx, byte ptr [edx+0x01]
        c.ebx = c.ebx ^ 0xA6u;  // 000CD87B xor ebx, 0xA6
        c.ebp = c.ebp ^ 0xA6u;  // 000CD881 xor ebp, 0xA6
        c.ebp = c.ebp << 8u;  // 000CD887 shl ebp, 0x08
        c.ebx = c.ebx | c.ebp;  // 000CD88A or ebx, ebp
        c.ebx = c.ebx << (c.ecx & 31);  // 000CD88C shl ebx, cl
        c.edx = c.edx + 0x2u;  // 000CD88E add edx, 0x02
        W32(c.esi + 0x140u, c.edx);  // 000CD891 mov [esi+0x140], edx
        c.ebx = c.ebx | c.eax;  // 000CD897 or ebx, eax
        c.ecx = c.ecx + 0xFFFFFFF0u;  // 000CD899 add ecx, 0xFFFFFFF0
        W32(c.esi + 0x14Cu, c.ebx);  // 000CD89C mov [esi+0x14C], ebx
        W32(c.esi + 0x150u, c.ecx);  // 000CD8A2 mov [esi+0x150], ecx
    }
    if (R32(c.esi + 0x14Cu) < 0x8000000u) goto loc_000CD820;  // 000CD8B2 jb 0x000CD820
loc_000CD8B8:
    c.eax = R32(c.esi + 0x14Cu);  // 000CD8B8 mov eax, [esi+0x14C]
    c.edx = c.eax;  // 000CD8BE mov edx, eax
    c.edx = c.edx >> 26u;  // 000CD8C0 shr edx, 0x1A
    c.edx = c.edx * 2 + 0x7CF280u;  // 000CD8C3 lea edx, [edx*2+0x7CF280]
    goto loc_000CD8DE;  // 000CD8CA jmp 0x000CD8DE
loc_000CD8CC:
    c.eax = R32(c.esi + 0x14Cu);  // 000CD8CC mov eax, [esi+0x14C]
    c.ecx = c.eax;  // 000CD8D2 mov ecx, eax
    c.ecx = c.ecx >> 20u;  // 000CD8D4 shr ecx, 0x14
    c.edx = c.ecx * 2 + 0x7CF290u;  // 000CD8D7 lea edx, [ecx*2+0x7CF290]
loc_000CD8DE:
    c.ebp = R32(c.esi + 0x150u);  // 000CD8DE mov ebp, [esi+0x150]
    c.ecx = 0u;  // 000CD8E4 xor ecx, ecx
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x1u)));  // 000CD8E6 mov cl, byte ptr [edx+0x01]
    c.ebx = R32(c.esp + 0x10u);  // 000CD8E9 mov ebx, [esp+0x10]
    c.ecx = c.ecx + 1u;  // 000CD8ED inc ecx
    c.eax = c.eax << (c.ecx & 31);  // 000CD8EE shl eax, cl
    c.ecx = R32(c.esi + 0x4u);  // 000CD8F0 mov ecx, [esi+0x04]
    W32(c.esi + 0x14Cu, c.eax);  // 000CD8F3 mov [esi+0x14C], eax
    c.eax = uint32_t(R8(c.edx + 0x1u));  // 000CD8F9 movzx eax, byte ptr [edx+0x01]
    c.eax = c.eax + 1u;  // 000CD8FD inc eax
    c.ebp = c.ebp + c.eax;  // 000CD8FE add ebp, eax
    W32(c.esi + 0x150u, c.ebp);  // 000CD900 mov [esi+0x150], ebp
    c.eax = uint32_t(R8(c.edx));  // 000CD906 movzx eax, byte ptr [edx]
    c.eax = c.eax + c.ebx;  // 000CD909 add eax, ebx
    c.eax = c.eax << 4u;  // 000CD90B shl eax, 0x04
    W32(c.esi + 0x21F4u, c.eax);  // 000CD90E mov [esi+0x21F4], eax
    ua = c.eax; ub = c.ecx;
    c.eax = c.eax - c.ecx;  // 000CD914 sub eax, ecx
    c.eax = 0x10u;  // 000CD916 mov eax, 0x10
    if (int32_t(ua - ub) < 0) goto loc_000CD945;  // 000CD91B js 0x000CD945
    // 000CD91D lea ecx, [ecx] (filler)
loc_000CD920:
    c.ebp = R32(c.esi + 0x21F4u);  // 000CD920 mov ebp, [esi+0x21F4]
    c.ebx = R32(c.esi + 0x2218u);  // 000CD926 mov ebx, [esi+0x2218]
    c.ebp = c.ebp - c.ecx;  // 000CD92C sub ebp, ecx
    c.ebx = c.ebx + c.eax;  // 000CD92E add ebx, eax
    W32(c.esi + 0x21F4u, c.ebp);  // 000CD930 mov [esi+0x21F4], ebp
    W32(c.esi + 0x2218u, c.ebx);  // 000CD936 mov [esi+0x2218], ebx
    c.edi = R32(c.esi + 0x4u);  // 000CD93C mov edi, [esi+0x04]
    c.edx = c.ebp;  // 000CD93F mov edx, ebp
    ua = c.edx; ub = c.edi;
    c.edx = c.edx - c.edi;  // 000CD941 sub edx, edi
    if (int32_t(ua - ub) >= 0) goto loc_000CD920;  // 000CD943 jns 0x000CD920
loc_000CD945:
    c.eax = R32(c.esi + 0x2218u);  // 000CD945 mov eax, [esi+0x2218]
    if (int32_t(c.eax) > int32_t(R32(c.esi + 0x220Cu))) goto loc_000CE047;  // 000CD951 jnle 0x000CE047
    goto loc_000CD960;  // 000CD957 jmp 0x000CD960
loc_000CD960:
    c.ecx = R32(c.esi + 0x150u);  // 000CD960 mov ecx, [esi+0x150]
    c.ebp = 0u;  // 000CD966 xor ebp, ebp
    if (int32_t(c.ecx) > int32_t(c.ebp)) {  // 000CD96A jle 0x000CD9AC
        c.eax = R32(c.esi + 0x140u);  // 000CD96C mov eax, [esi+0x140]
        c.edi = uint32_t(R8(c.eax));  // 000CD972 movzx edi, byte ptr [eax]
        c.edx = uint32_t(R8(c.eax + 0x1u));  // 000CD975 movzx edx, byte ptr [eax+0x01]
        c.edi = c.edi ^ 0xA6u;  // 000CD979 xor edi, 0xA6
        c.edi = c.edi << 8u;  // 000CD97F shl edi, 0x08
        c.edx = c.edx ^ 0xA6u;  // 000CD982 xor edx, 0xA6
        c.edx = c.edx | c.edi;  // 000CD988 or edx, edi
        c.edi = R32(c.esi + 0x14Cu);  // 000CD98A mov edi, [esi+0x14C]
        c.edx = c.edx << (c.ecx & 31);  // 000CD990 shl edx, cl
        c.eax = c.eax + 0x2u;  // 000CD992 add eax, 0x02
        W32(c.esi + 0x140u, c.eax);  // 000CD995 mov [esi+0x140], eax
        c.edi = c.edi | c.edx;  // 000CD99B or edi, edx
        c.ecx = c.ecx + 0xFFFFFFF0u;  // 000CD99D add ecx, 0xFFFFFFF0
        W32(c.esi + 0x14Cu, c.edi);  // 000CD9A0 mov [esi+0x14C], edi
        W32(c.esi + 0x150u, c.ecx);  // 000CD9A6 mov [esi+0x150], ecx
    }
    c.ecx = c.esi;  // 000CD9AC mov ecx, esi
    CallAt(c, 0x000CE850, 0x000CD9B3);  // 000CD9AE call 0x000CE850
    c.ebx = c.eax;  // 000CD9B3 mov ebx, eax
    ua = (c.ebx & 0xFF); ub = 0x10u;
    W32(c.esp + 0x18u, c.ebx);  // 000CD9B8 mov [esp+0x18], ebx
    if ((ua & ub) != 0) {  // 000CD9BC jz 0x000CD9FD
        c.ecx = R32(c.esi + 0x14Cu);  // 000CD9BE mov ecx, [esi+0x14C]
        c.edx = R32(c.esi + 0x150u);  // 000CD9C4 mov edx, [esi+0x150]
        c.eax = c.ecx;  // 000CD9CA mov eax, ecx
        c.eax = c.eax >> 27u;  // 000CD9CC shr eax, 0x1B
        c.ecx = c.ecx << 5u;  // 000CD9CF shl ecx, 0x05
        c.eax = c.eax << 7u;  // 000CD9D2 shl eax, 0x07
        c.eax = c.eax + c.esi;  // 000CD9D5 add eax, esi
        W32(c.esi + 0x14Cu, c.ecx);  // 000CD9D7 mov [esi+0x14C], ecx
        c.edx = c.edx + 0x5u;  // 000CD9DD add edx, 0x05
        c.ecx = c.eax + 0x160u;  // 000CD9E0 lea ecx, [eax+0x160]
        c.eax = c.eax + 0x1160u;  // 000CD9E6 add eax, 0x1160
        W32(c.esi + 0x150u, c.edx);  // 000CD9EB mov [esi+0x150], edx
        W32(c.esi + 0x158u, c.ecx);  // 000CD9F1 mov [esi+0x158], ecx
        W32(c.esi + 0x15Cu, c.eax);  // 000CD9F7 mov [esi+0x15C], eax
    }
    if (((c.ebx & 0xFF) & 0x1u) == 0) goto loc_000CDADC;  // 000CDA00 jz 0x000CDADC
    ua = (c.ebx & 0xFF); ub = 0x20u;
    W32(c.esi + 0x218Cu, c.ebp);  // 000CDA09 mov [esi+0x218C], ebp
    W32(c.esi + 0x2188u, c.ebp);  // 000CDA0F mov [esi+0x2188], ebp
    W32(c.esi + 0x2194u, c.ebp);  // 000CDA15 mov [esi+0x2194], ebp
    W32(c.esi + 0x2190u, c.ebp);  // 000CDA1B mov [esi+0x2190], ebp
    W32(c.esi + 0x21C4u, c.ebp);  // 000CDA21 mov [esi+0x21C4], ebp
    W32(c.esi + 0x21C0u, c.ebp);  // 000CDA27 mov [esi+0x21C0], ebp
    W32(c.esi + 0x21CCu, c.ebp);  // 000CDA2D mov [esi+0x21CC], ebp
    W32(c.esi + 0x21C8u, c.ebp);  // 000CDA33 mov [esi+0x21C8], ebp
    if ((ua & ub) != 0) {  // 000CDA39 jz 0x000CDA4A
        c.eax = R32(c.esi + 0x21F8u);  // 000CDA3B mov eax, [esi+0x21F8]
        W32(c.esp + 0x14u, c.eax);  // 000CDA41 mov [esp+0x14], eax
        c.ebp = c.eax + c.eax * 1;  // 000CDA45 lea ebp, [eax+eax*1]
        goto loc_000CDA5B;  // 000CDA48 jmp 0x000CDA5B
    }
    c.ebp = R32(c.esi + 0x21F8u);  // 000CDA4A mov ebp, [esi+0x21F8]
    c.edx = c.ebp * 8;  // 000CDA50 lea edx, [ebp*8]
    W32(c.esp + 0x14u, c.edx);  // 000CDA57 mov [esp+0x14], edx
loc_000CDA5B:
    c.ebx = R32(c.esi + 0x21F4u);  // 000CDA5B mov ebx, [esi+0x21F4]
    c.edi = R32(c.esi + 0x221Cu);  // 000CDA61 mov edi, [esi+0x221C]
    Push(c, c.ebp);  // 000CDA67 push ebp
    c.edi = c.edi + c.ebx;  // 000CDA68 add edi, ebx
    Push(c, c.edi);  // 000CDA6A push edi
    Push(c, 0x0u);  // 000CDA6B push 0x00
    c.ecx = c.esi;  // 000CDA6D mov ecx, esi
    CallAt(c, 0x000CEEF0, 0x000CDA74);  // 000CDA6F call 0x000CEEF0
    Push(c, c.ebp);  // 000CDA74 push ebp
    c.eax = c.edi + 0x8u;  // 000CDA75 lea eax, [edi+0x08]
    Push(c, c.eax);  // 000CDA78 push eax
    Push(c, 0x0u);  // 000CDA79 push 0x00
    c.ecx = c.esi;  // 000CDA7B mov ecx, esi
    CallAt(c, 0x000CEEF0, 0x000CDA82);  // 000CDA7D call 0x000CEEF0
    c.ecx = R32(c.esp + 0x14u);  // 000CDA82 mov ecx, [esp+0x14]
    c.edi = c.edi + c.ecx;  // 000CDA86 add edi, ecx
    Push(c, c.ebp);  // 000CDA88 push ebp
    Push(c, c.edi);  // 000CDA89 push edi
    Push(c, 0x0u);  // 000CDA8A push 0x00
    c.ecx = c.esi;  // 000CDA8C mov ecx, esi
    CallAt(c, 0x000CEEF0, 0x000CDA93);  // 000CDA8E call 0x000CEEF0
    Push(c, c.ebp);  // 000CDA93 push ebp
    c.edi = c.edi + 0x8u;  // 000CDA94 add edi, 0x08
    Push(c, c.edi);  // 000CDA97 push edi
    Push(c, 0x0u);  // 000CDA98 push 0x00
    c.ecx = c.esi;  // 000CDA9A mov ecx, esi
    CallAt(c, 0x000CEEF0, 0x000CDAA1);  // 000CDA9C call 0x000CEEF0
    c.edx = R32(c.esi + 0x21FCu);  // 000CDAA1 mov edx, [esi+0x21FC]
    c.eax = R32(c.esi + 0x2220u);  // 000CDAA7 mov eax, [esi+0x2220]
    c.edi = c.ebx;  // 000CDAAD mov edi, ebx
    c.edi = uint32_t(int32_t(c.edi) >> 1u);  // 000CDAAF sar edi, 0x01
    Push(c, c.edx);  // 000CDAB1 push edx
    c.eax = c.eax + c.edi;  // 000CDAB2 add eax, edi
    Push(c, c.eax);  // 000CDAB4 push eax
    Push(c, 0x1u);  // 000CDAB5 push 0x01
    c.ecx = c.esi;  // 000CDAB7 mov ecx, esi
    CallAt(c, 0x000CEEF0, 0x000CDABE);  // 000CDAB9 call 0x000CEEF0
    c.ecx = R32(c.esi + 0x21FCu);  // 000CDABE mov ecx, [esi+0x21FC]
    c.edx = R32(c.esi + 0x2224u);  // 000CDAC4 mov edx, [esi+0x2224]
    Push(c, c.ecx);  // 000CDACA push ecx
    c.edx = c.edx + c.edi;  // 000CDACB add edx, edi
    Push(c, c.edx);  // 000CDACD push edx
    Push(c, 0x2u);  // 000CDACE push 0x02
    c.ecx = c.esi;  // 000CDAD0 mov ecx, esi
    CallAt(c, 0x000CEEF0, 0x000CDAD7);  // 000CDAD2 call 0x000CEEF0
    goto loc_000CDDB8;  // 000CDAD7 jmp 0x000CDDB8
loc_000CDADC:
    c.eax = c.ebx;  // 000CDADC mov eax, ebx
    c.eax = uint32_t(int32_t(c.eax) >> 6u);  // 000CDADE sar eax, 0x06
    if (c.eax > 0x4u) goto loc_000CDC37;  // 000CDAE4 jnbe 0x000CDC37
    switch (R32(c.eax * 4 + 0xCE054u)) {  // 000CDAEA jmp [eax*4+0xCE054]
    case 0xCDAF1u: goto loc_000CDAF1;
    case 0xCDB36u: goto loc_000CDB36;
    case 0xCDB7Bu: goto loc_000CDB7B;
    case 0xCDBBDu: goto loc_000CDBBD;
    case 0xCDBFBu: goto loc_000CDBFB;
    default: return Jump(c, R32(c.eax * 4 + 0xCE054u));
    }
loc_000CDAF1:
    c.edi = c.ebx;  // 000CDAF1 mov edi, ebx
    c.edi = c.edi & 0x8u;  // 000CDAF3 and edi, 0x08
    if (c.edi != 0) {  // 000CDAF6 jz 0x000CDB0B
        Push(c, 0x8C0208u);  // 000CDAF8 push 0x8C0208
        c.eax = c.esi + 0x2168u;  // 000CDAFD lea eax, [esi+0x2168]
        Push(c, c.eax);  // 000CDB03 push eax
        c.ecx = c.esi;  // 000CDB04 mov ecx, esi
        CallAt(c, 0x000CD630, 0x000CDB0B);  // 000CDB06 call 0x000CD630
    }
    if (((c.ebx & 0xFF) & 0x4u) == 0) goto loc_000CDC37;  // 000CDB0E jz 0x000CDC37
    ua = c.edi; ub = c.ebp;
    c.eax = 0x8C0228u;  // 000CDB16 mov eax, 0x8C0228
    if (ua == ub) {  // 000CDB1B jnz 0x000CDB22
        c.eax = 0x8C0208u;  // 000CDB1D mov eax, 0x8C0208
    }
    Push(c, c.eax);  // 000CDB22 push eax
    c.ecx = c.esi + 0x21A0u;  // 000CDB23 lea ecx, [esi+0x21A0]
    Push(c, c.ecx);  // 000CDB29 push ecx
    c.ecx = c.esi;  // 000CDB2A mov ecx, esi
    CallAt(c, 0x000CD630, 0x000CDB31);  // 000CDB2C call 0x000CD630
    goto loc_000CDC37;  // 000CDB31 jmp 0x000CDC37
loc_000CDB36:
    c.edi = c.ebx;  // 000CDB36 mov edi, ebx
    c.edi = c.edi & 0x8u;  // 000CDB38 and edi, 0x08
    if (c.edi != 0) {  // 000CDB3B jz 0x000CDB50
        Push(c, 0x8C0208u);  // 000CDB3D push 0x8C0208
        c.edx = c.esi + 0x2168u;  // 000CDB42 lea edx, [esi+0x2168]
        Push(c, c.edx);  // 000CDB48 push edx
        c.ecx = c.esi;  // 000CDB49 mov ecx, esi
        CallAt(c, 0x000CCA70, 0x000CDB50);  // 000CDB4B call 0x000CCA70
    }
    if (((c.ebx & 0xFF) & 0x4u) == 0) goto loc_000CDC37;  // 000CDB53 jz 0x000CDC37
    ua = c.edi; ub = c.ebp;
    c.eax = 0x8C0228u;  // 000CDB5B mov eax, 0x8C0228
    if (ua == ub) {  // 000CDB60 jnz 0x000CDB67
        c.eax = 0x8C0208u;  // 000CDB62 mov eax, 0x8C0208
    }
    Push(c, c.eax);  // 000CDB67 push eax
    c.eax = c.esi + 0x21A0u;  // 000CDB68 lea eax, [esi+0x21A0]
    Push(c, c.eax);  // 000CDB6E push eax
    c.ecx = c.esi;  // 000CDB6F mov ecx, esi
    CallAt(c, 0x000CCA70, 0x000CDB76);  // 000CDB71 call 0x000CCA70
    goto loc_000CDC37;  // 000CDB76 jmp 0x000CDC37
loc_000CDB7B:
    c.edi = c.ebx;  // 000CDB7B mov edi, ebx
    c.edi = c.edi & 0x8u;  // 000CDB7D and edi, 0x08
    if (c.edi != 0) {  // 000CDB80 jz 0x000CDB95
        Push(c, 0x8C0208u);  // 000CDB82 push 0x8C0208
        c.ecx = c.esi + 0x2168u;  // 000CDB87 lea ecx, [esi+0x2168]
        Push(c, c.ecx);  // 000CDB8D push ecx
        c.ecx = c.esi;  // 000CDB8E mov ecx, esi
        CallAt(c, 0x000CC840, 0x000CDB95);  // 000CDB90 call 0x000CC840
    }
    if (((c.ebx & 0xFF) & 0x4u) == 0) goto loc_000CDC37;  // 000CDB98 jz 0x000CDC37
    ua = c.edi; ub = c.ebp;
    c.eax = 0x8C0228u;  // 000CDBA0 mov eax, 0x8C0228
    if (ua == ub) {  // 000CDBA5 jnz 0x000CDBAC
        c.eax = 0x8C0208u;  // 000CDBA7 mov eax, 0x8C0208
    }
    Push(c, c.eax);  // 000CDBAC push eax
    c.edx = c.esi + 0x21A0u;  // 000CDBAD lea edx, [esi+0x21A0]
    Push(c, c.edx);  // 000CDBB3 push edx
    c.ecx = c.esi;  // 000CDBB4 mov ecx, esi
    CallAt(c, 0x000CC840, 0x000CDBBB);  // 000CDBB6 call 0x000CC840
    goto loc_000CDC37;  // 000CDBBB jmp 0x000CDC37
loc_000CDBBD:
    c.edi = c.ebx;  // 000CDBBD mov edi, ebx
    c.edi = c.edi & 0x8u;  // 000CDBBF and edi, 0x08
    if (c.edi != 0) {  // 000CDBC2 jz 0x000CDBD7
        Push(c, 0x8C0208u);  // 000CDBC4 push 0x8C0208
        c.eax = c.esi + 0x2168u;  // 000CDBC9 lea eax, [esi+0x2168]
        Push(c, c.eax);  // 000CDBCF push eax
        c.ecx = c.esi;  // 000CDBD0 mov ecx, esi
        CallAt(c, 0x000CCEF0, 0x000CDBD7);  // 000CDBD2 call 0x000CCEF0
    }
    if (((c.ebx & 0xFF) & 0x4u) == 0) goto loc_000CDC37;  // 000CDBDA jz 0x000CDC37
    ua = c.edi; ub = c.ebp;
    c.eax = 0x8C0228u;  // 000CDBDE mov eax, 0x8C0228
    if (ua == ub) {  // 000CDBE3 jnz 0x000CDBEA
        c.eax = 0x8C0208u;  // 000CDBE5 mov eax, 0x8C0208
    }
    Push(c, c.eax);  // 000CDBEA push eax
    c.ecx = c.esi + 0x21A0u;  // 000CDBEB lea ecx, [esi+0x21A0]
    Push(c, c.ecx);  // 000CDBF1 push ecx
    c.ecx = c.esi;  // 000CDBF2 mov ecx, esi
    CallAt(c, 0x000CCEF0, 0x000CDBF9);  // 000CDBF4 call 0x000CCEF0
    goto loc_000CDC37;  // 000CDBF9 jmp 0x000CDC37
loc_000CDBFB:
    c.edi = c.ebx;  // 000CDBFB mov edi, ebx
    c.edi = c.edi & 0x8u;  // 000CDBFD and edi, 0x08
    if (c.edi != 0) {  // 000CDC00 jz 0x000CDC15
        Push(c, 0x8C0208u);  // 000CDC02 push 0x8C0208
        c.edx = c.esi + 0x2168u;  // 000CDC07 lea edx, [esi+0x2168]
        Push(c, c.edx);  // 000CDC0D push edx
        c.ecx = c.esi;  // 000CDC0E mov ecx, esi
        CallAt(c, 0x000CD4F0, 0x000CDC15);  // 000CDC10 call 0x000CD4F0
    }
    if (((c.ebx & 0xFF) & 0x4u) == 0) goto loc_000CDC37;  // 000CDC18 jz 0x000CDC37
    ua = c.edi; ub = c.ebp;
    c.eax = 0x8C0228u;  // 000CDC1C mov eax, 0x8C0228
    if (ua == ub) {  // 000CDC21 jnz 0x000CDC28
        c.eax = 0x8C0208u;  // 000CDC23 mov eax, 0x8C0208
    }
    Push(c, c.eax);  // 000CDC28 push eax
    c.eax = c.esi + 0x21A0u;  // 000CDC29 lea eax, [esi+0x21A0]
    Push(c, c.eax);  // 000CDC2F push eax
    c.ecx = c.esi;  // 000CDC30 mov ecx, esi
    CallAt(c, 0x000CD4F0, 0x000CDC37);  // 000CDC32 call 0x000CD4F0
loc_000CDC37:
    if (((c.ebx & 0xFF) & 0x2u) == 0) goto loc_000CDD9E;  // 000CDC3A jz 0x000CDD9E
    if (((c.ebx & 0xFF) & 0x20u) != 0) {  // 000CDC43 jz 0x000CDC54
        c.eax = R32(c.esi + 0x21F8u);  // 000CDC45 mov eax, [esi+0x21F8]
        W32(c.esp + 0x14u, c.eax);  // 000CDC4B mov [esp+0x14], eax
        c.ebx = c.eax + c.eax * 1;  // 000CDC4F lea ebx, [eax+eax*1]
        goto loc_000CDC65;  // 000CDC52 jmp 0x000CDC65
    }
    c.ebx = R32(c.esi + 0x21F8u);  // 000CDC54 mov ebx, [esi+0x21F8]
    c.ecx = c.ebx * 8;  // 000CDC5A lea ecx, [ebx*8]
    W32(c.esp + 0x14u, c.ecx);  // 000CDC61 mov [esp+0x14], ecx
loc_000CDC65:
    c.ecx = c.esi;  // 000CDC65 mov ecx, esi
    CallAt(c, 0x000CEB80, 0x000CDC6C);  // 000CDC67 call 0x000CEB80
    c.ebp = R32(c.esi + 0x21F4u);  // 000CDC6C mov ebp, [esi+0x21F4]
    c.edi = R32(c.esi + 0x221Cu);  // 000CDC72 mov edi, [esi+0x221C]
    c.edi = c.edi + c.ebp;  // 000CDC78 add edi, ebp
    ua = (c.eax & 0xFF); ub = 0x1u;
    W32(c.esp + 0x10u, c.eax);  // 000CDC7C mov [esp+0x10], eax
    if ((ua & ub) != 0) {  // 000CDC80 jz 0x000CDCA6
        c.edx = R32(c.esi + 0x15Cu);  // 000CDC82 mov edx, [esi+0x15C]
        Push(c, c.edx);  // 000CDC88 push edx
        c.ecx = c.esi;  // 000CDC89 mov ecx, esi
        CallAt(c, 0x000CC510, 0x000CDC90);  // 000CDC8B call 0x000CC510
        c.ecx = R32(c.esi + 0x154u);  // 000CDC90 mov ecx, [esi+0x154]
        Push(c, c.ebx);  // 000CDC96 push ebx
        Push(c, c.edi);  // 000CDC97 push edi
        Push(c, c.ecx);  // 000CDC98 push ecx
        Push(c, c.eax);  // 000CDC99 push eax
        CallAt(c, 0x000D0330, 0x000CDC9F);  // 000CDC9A call 0x000D0330
        c.eax = R32(c.esp + 0x20u);  // 000CDC9F mov eax, [esp+0x20]
        c.esp = c.esp + 0x10u;  // 000CDCA3 add esp, 0x10
    }
    if (((c.eax & 0xFF) & 0x2u) != 0) {  // 000CDCA8 jz 0x000CDCD1
        c.edx = R32(c.esi + 0x15Cu);  // 000CDCAA mov edx, [esi+0x15C]
        Push(c, c.edx);  // 000CDCB0 push edx
        c.ecx = c.esi;  // 000CDCB1 mov ecx, esi
        CallAt(c, 0x000CC510, 0x000CDCB8);  // 000CDCB3 call 0x000CC510
        c.edx = R32(c.esi + 0x154u);  // 000CDCB8 mov edx, [esi+0x154]
        Push(c, c.ebx);  // 000CDCBE push ebx
        c.ecx = c.edi + 0x8u;  // 000CDCBF lea ecx, [edi+0x08]
        Push(c, c.ecx);  // 000CDCC2 push ecx
        Push(c, c.edx);  // 000CDCC3 push edx
        Push(c, c.eax);  // 000CDCC4 push eax
        CallAt(c, 0x000D0330, 0x000CDCCA);  // 000CDCC5 call 0x000D0330
        c.eax = R32(c.esp + 0x20u);  // 000CDCCA mov eax, [esp+0x20]
        c.esp = c.esp + 0x10u;  // 000CDCCE add esp, 0x10
    }
    if (((c.eax & 0xFF) & 0x4u) != 0) {  // 000CDCD3 jz 0x000CDD00
        c.eax = R32(c.esi + 0x15Cu);  // 000CDCD5 mov eax, [esi+0x15C]
        Push(c, c.eax);  // 000CDCDB push eax
        c.ecx = c.esi;  // 000CDCDC mov ecx, esi
        CallAt(c, 0x000CC510, 0x000CDCE3);  // 000CDCDE call 0x000CC510
        c.ecx = R32(c.esp + 0x14u);  // 000CDCE3 mov ecx, [esp+0x14]
        Push(c, c.ebx);  // 000CDCE7 push ebx
        c.edx = c.edi + c.ecx * 1;  // 000CDCE8 lea edx, [edi+ecx*1]
        c.ecx = R32(c.esi + 0x154u);  // 000CDCEB mov ecx, [esi+0x154]
        Push(c, c.edx);  // 000CDCF1 push edx
        Push(c, c.ecx);  // 000CDCF2 push ecx
        Push(c, c.eax);  // 000CDCF3 push eax
        CallAt(c, 0x000D0330, 0x000CDCF9);  // 000CDCF4 call 0x000D0330
        c.eax = R32(c.esp + 0x20u);  // 000CDCF9 mov eax, [esp+0x20]
        c.esp = c.esp + 0x10u;  // 000CDCFD add esp, 0x10
    }
    if (((c.eax & 0xFF) & 0x8u) != 0) {  // 000CDD02 jz 0x000CDD30
        c.edx = R32(c.esi + 0x15Cu);  // 000CDD04 mov edx, [esi+0x15C]
        Push(c, c.edx);  // 000CDD0A push edx
        c.ecx = c.esi;  // 000CDD0B mov ecx, esi
        CallAt(c, 0x000CC510, 0x000CDD12);  // 000CDD0D call 0x000CC510
        c.ecx = R32(c.esp + 0x14u);  // 000CDD12 mov ecx, [esp+0x14]
        Push(c, c.ebx);  // 000CDD16 push ebx
        c.edx = c.edi + c.ecx * 1 + 0x8u;  // 000CDD17 lea edx, [edi+ecx*1+0x08]
        c.ecx = R32(c.esi + 0x154u);  // 000CDD1B mov ecx, [esi+0x154]
        Push(c, c.edx);  // 000CDD21 push edx
        Push(c, c.ecx);  // 000CDD22 push ecx
        Push(c, c.eax);  // 000CDD23 push eax
        CallAt(c, 0x000D0330, 0x000CDD29);  // 000CDD24 call 0x000D0330
        c.eax = R32(c.esp + 0x20u);  // 000CDD29 mov eax, [esp+0x20]
        c.esp = c.esp + 0x10u;  // 000CDD2D add esp, 0x10
    }
    if (((c.eax & 0xFF) & 0x10u) != 0) {  // 000CDD32 jz 0x000CDD6A
        c.ecx = R32(c.esi + 0x2220u);  // 000CDD34 mov ecx, [esi+0x2220]
        c.edx = R32(c.esi + 0x15Cu);  // 000CDD3A mov edx, [esi+0x15C]
        c.ebx = R32(c.esi + 0x21FCu);  // 000CDD40 mov ebx, [esi+0x21FC]
        c.edi = c.ebp;  // 000CDD46 mov edi, ebp
        c.edi = uint32_t(int32_t(c.edi) >> 1u);  // 000CDD48 sar edi, 0x01
        c.edi = c.edi + c.ecx;  // 000CDD4A add edi, ecx
        Push(c, c.edx);  // 000CDD4C push edx
        c.ecx = c.esi;  // 000CDD4D mov ecx, esi
        CallAt(c, 0x000CC510, 0x000CDD54);  // 000CDD4F call 0x000CC510
        c.ecx = R32(c.esi + 0x154u);  // 000CDD54 mov ecx, [esi+0x154]
        Push(c, c.ebx);  // 000CDD5A push ebx
        Push(c, c.edi);  // 000CDD5B push edi
        Push(c, c.ecx);  // 000CDD5C push ecx
        Push(c, c.eax);  // 000CDD5D push eax
        CallAt(c, 0x000D0330, 0x000CDD63);  // 000CDD5E call 0x000D0330
        c.eax = R32(c.esp + 0x20u);  // 000CDD63 mov eax, [esp+0x20]
        c.esp = c.esp + 0x10u;  // 000CDD67 add esp, 0x10
    }
    if (((c.eax & 0xFF) & 0x20u) == 0) goto loc_000CDD9E;  // 000CDD6C jz 0x000CDD9E
    c.ecx = R32(c.esi + 0x2224u);  // 000CDD6E mov ecx, [esi+0x2224]
    c.edx = R32(c.esi + 0x15Cu);  // 000CDD74 mov edx, [esi+0x15C]
    c.edi = R32(c.esi + 0x21FCu);  // 000CDD7A mov edi, [esi+0x21FC]
    c.ebp = uint32_t(int32_t(c.ebp) >> 1u);  // 000CDD80 sar ebp, 0x01
    c.ebp = c.ebp + c.ecx;  // 000CDD82 add ebp, ecx
    Push(c, c.edx);  // 000CDD84 push edx
    c.ecx = c.esi;  // 000CDD85 mov ecx, esi
    CallAt(c, 0x000CC510, 0x000CDD8C);  // 000CDD87 call 0x000CC510
    c.ecx = R32(c.esi + 0x154u);  // 000CDD8C mov ecx, [esi+0x154]
    Push(c, c.edi);  // 000CDD92 push edi
    Push(c, c.ebp);  // 000CDD93 push ebp
    Push(c, c.ecx);  // 000CDD94 push ecx
    Push(c, c.eax);  // 000CDD95 push eax
    CallAt(c, 0x000D0330, 0x000CDD9B);  // 000CDD96 call 0x000D0330
    c.esp = c.esp + 0x10u;  // 000CDD9B add esp, 0x10
loc_000CDD9E:
    c.eax = 0x4000u;  // 000CDD9E mov eax, 0x4000
    W16(c.esi + 0x21F0u, uint16_t((c.eax & 0xFFFF)));  // 000CDDA3 mov word ptr [esi+0x21F0], ax
    W16(c.esi + 0x21EEu, uint16_t((c.eax & 0xFFFF)));  // 000CDDAA mov word ptr [esi+0x21EE], ax
    W16(c.esi + 0x21ECu, uint16_t((c.eax & 0xFFFF)));  // 000CDDB1 mov word ptr [esi+0x21EC], ax
loc_000CDDB8:
    c.edx = R32(c.esi + 0x21F4u);  // 000CDDB8 mov edx, [esi+0x21F4]
    c.ecx = R32(c.esi + 0x4u);  // 000CDDBE mov ecx, [esi+0x04]
    c.edx = c.edx + 0x10u;  // 000CDDC1 add edx, 0x10
    c.eax = c.edx;  // 000CDDC4 mov eax, edx
    ua = c.eax; ub = c.ecx;
    W32(c.esi + 0x21F4u, c.edx);  // 000CDDC8 mov [esi+0x21F4], edx
    if (ua == ub) {  // 000CDDCE jnz 0x000CDDEC
        c.edx = R32(c.esi + 0x2218u);  // 000CDDD0 mov edx, [esi+0x2218]
        if (int32_t(c.edx) >= int32_t(R32(c.esi + 0x220Cu))) goto loc_000CE025;  // 000CDDDC jnl 0x000CE025
        W32(c.esi + 0x21F4u, 0x0u);  // 000CDDE2 mov dword ptr [esi+0x21F4], 0x00
    }
    c.ecx = R32(c.esi + 0x150u);  // 000CDDEC mov ecx, [esi+0x150]
    if (int32_t(c.ecx) > 0) {  // 000CDDF4 jle 0x000CDE36
        c.eax = R32(c.esi + 0x140u);  // 000CDDF6 mov eax, [esi+0x140]
        c.edi = uint32_t(R8(c.eax));  // 000CDDFC movzx edi, byte ptr [eax]
        c.edx = uint32_t(R8(c.eax + 0x1u));  // 000CDDFF movzx edx, byte ptr [eax+0x01]
        c.edi = c.edi ^ 0xA6u;  // 000CDE03 xor edi, 0xA6
        c.edi = c.edi << 8u;  // 000CDE09 shl edi, 0x08
        c.edx = c.edx ^ 0xA6u;  // 000CDE0C xor edx, 0xA6
        c.edx = c.edx | c.edi;  // 000CDE12 or edx, edi
        c.edi = R32(c.esi + 0x14Cu);  // 000CDE14 mov edi, [esi+0x14C]
        c.edx = c.edx << (c.ecx & 31);  // 000CDE1A shl edx, cl
        c.eax = c.eax + 0x2u;  // 000CDE1C add eax, 0x02
        W32(c.esi + 0x140u, c.eax);  // 000CDE1F mov [esi+0x140], eax
        c.edi = c.edi | c.edx;  // 000CDE25 or edi, edx
        c.ecx = c.ecx + 0xFFFFFFF0u;  // 000CDE27 add ecx, 0xFFFFFFF0
        W32(c.esi + 0x14Cu, c.edi);  // 000CDE2A mov [esi+0x14C], edi
        W32(c.esi + 0x150u, c.ecx);  // 000CDE30 mov [esi+0x150], ecx
    }
    c.eax = R32(c.esi + 0x14Cu);  // 000CDE36 mov eax, [esi+0x14C]
    c.ebx = 0u;  // 000CDE3C xor ebx, ebx
    if (c.eax >= 0x10000000u) goto loc_000CDEE0;  // 000CDE43 jnb 0x000CDEE0
    // 000CDE49 lea esp, [esp] (filler)
loc_000CDE50:
    c.eax = R32(c.esi + 0x14Cu);  // 000CDE50 mov eax, [esi+0x14C]
    if (c.eax >= 0x3000000u) goto loc_000CDEF4;  // 000CDE5B jnb 0x000CDEF4
    c.ecx = c.eax;  // 000CDE61 mov ecx, eax
    c.ecx = c.ecx & 0xFFE00000u;  // 000CDE63 and ecx, 0xFFE00000
    if (c.ecx != 0x1000000u) goto loc_000CE03B;  // 000CDE6F jnz 0x000CE03B
    c.edi = R32(c.esi + 0x150u);  // 000CDE75 mov edi, [esi+0x150]
    c.edi = c.edi + 0xBu;  // 000CDE7B add edi, 0x0B
    c.eax = c.eax << 11u;  // 000CDE7E shl eax, 0x0B
    c.ecx = c.edi;  // 000CDE81 mov ecx, edi
    c.ebx = c.ebx + 0x21u;  // 000CDE83 add ebx, 0x21
    ua = c.ecx;
    W32(c.esi + 0x14Cu, c.eax);  // 000CDE88 mov [esi+0x14C], eax
    W32(c.esi + 0x150u, c.edi);  // 000CDE8E mov [esi+0x150], edi
    if (int32_t(ua) > 0) {  // 000CDE94 jle 0x000CDED0
        c.edx = R32(c.esi + 0x140u);  // 000CDE96 mov edx, [esi+0x140]
        c.ebp = uint32_t(R8(c.edx));  // 000CDE9C movzx ebp, byte ptr [edx]
        c.edi = uint32_t(R8(c.edx + 0x1u));  // 000CDE9F movzx edi, byte ptr [edx+0x01]
        c.edi = c.edi ^ 0xA6u;  // 000CDEA3 xor edi, 0xA6
        c.ebp = c.ebp ^ 0xA6u;  // 000CDEA9 xor ebp, 0xA6
        c.ebp = c.ebp << 8u;  // 000CDEAF shl ebp, 0x08
        c.edi = c.edi | c.ebp;  // 000CDEB2 or edi, ebp
        c.edi = c.edi << (c.ecx & 31);  // 000CDEB4 shl edi, cl
        c.edx = c.edx + 0x2u;  // 000CDEB6 add edx, 0x02
        W32(c.esi + 0x140u, c.edx);  // 000CDEB9 mov [esi+0x140], edx
        c.edi = c.edi | c.eax;  // 000CDEBF or edi, eax
        c.ecx = c.ecx + 0xFFFFFFF0u;  // 000CDEC1 add ecx, 0xFFFFFFF0
        W32(c.esi + 0x14Cu, c.edi);  // 000CDEC4 mov [esi+0x14C], edi
        W32(c.esi + 0x150u, c.ecx);  // 000CDECA mov [esi+0x150], ecx
    }
    if (R32(c.esi + 0x14Cu) < 0x10000000u) goto loc_000CDE50;  // 000CDEDA jb 0x000CDE50
loc_000CDEE0:
    c.eax = R32(c.esi + 0x14Cu);  // 000CDEE0 mov eax, [esi+0x14C]
    c.edx = c.eax;  // 000CDEE6 mov edx, eax
    c.edx = c.edx >> 27u;  // 000CDEE8 shr edx, 0x1B
    c.edx = c.edx * 2 + 0x7CF280u;  // 000CDEEB lea edx, [edx*2+0x7CF280]
    goto loc_000CDF06;  // 000CDEF2 jmp 0x000CDF06
loc_000CDEF4:
    c.eax = R32(c.esi + 0x14Cu);  // 000CDEF4 mov eax, [esi+0x14C]
    c.ecx = c.eax;  // 000CDEFA mov ecx, eax
    c.ecx = c.ecx >> 21u;  // 000CDEFC shr ecx, 0x15
    c.edx = c.ecx * 2 + 0x7CF290u;  // 000CDEFF lea edx, [ecx*2+0x7CF290]
loc_000CDF06:
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x1u)));  // 000CDF06 mov cl, byte ptr [edx+0x01]
    c.eax = c.eax << (c.ecx & 31);  // 000CDF09 shl eax, cl
    c.ecx = R32(c.esi + 0x150u);  // 000CDF0B mov ecx, [esi+0x150]
    W32(c.esi + 0x14Cu, c.eax);  // 000CDF11 mov [esi+0x14C], eax
    c.eax = uint32_t(R8(c.edx + 0x1u));  // 000CDF17 movzx eax, byte ptr [edx+0x01]
    c.ecx = c.ecx + c.eax;  // 000CDF1B add ecx, eax
    W32(c.esi + 0x150u, c.ecx);  // 000CDF1D mov [esi+0x150], ecx
    c.ecx = uint32_t(R8(c.edx));  // 000CDF23 movzx ecx, byte ptr [edx]
    c.ebx = c.ebx + c.ecx;  // 000CDF26 add ebx, ecx
    ua = c.ebx;
    W32(c.esp + 0x14u, c.ebx);  // 000CDF28 mov [esp+0x14], ebx
    if (ua == 0) goto loc_000CD960;  // 000CDF2C jz 0x000CD960
    c.eax = 0x4000u;  // 000CDF32 mov eax, 0x4000
    W16(c.esi + 0x21F0u, uint16_t((c.eax & 0xFFFF)));  // 000CDF37 mov word ptr [esi+0x21F0], ax
    W16(c.esi + 0x21EEu, uint16_t((c.eax & 0xFFFF)));  // 000CDF3E mov word ptr [esi+0x21EE], ax
    W16(c.esi + 0x21ECu, uint16_t((c.eax & 0xFFFF)));  // 000CDF45 mov word ptr [esi+0x21EC], ax
    if (R32(c.esi + 0x2164u) != 0x2u) goto loc_000CDFA9;  // 000CDF53 jnz 0x000CDFA9
    c.edi = c.esi + 0x2168u;  // 000CDF55 lea edi, [esi+0x2168]
    c.ebp = 0u;  // 000CDF5B xor ebp, ebp
    c.ebx = 0x10u;  // 000CDF5D mov ebx, 0x10
loc_000CDF62:
    Push(c, 0x8C0208u);  // 000CDF62 push 0x8C0208
    Push(c, c.edi);  // 000CDF67 push edi
    c.ecx = c.esi;  // 000CDF68 mov ecx, esi
    CallAt(c, 0x000CD630, 0x000CDF6F);  // 000CDF6A call 0x000CD630
    c.edx = R32(c.esi + 0x21F4u);  // 000CDF6F mov edx, [esi+0x21F4]
    c.ecx = R32(c.esi + 0x4u);  // 000CDF75 mov ecx, [esi+0x04]
    c.edx = c.edx + c.ebx;  // 000CDF78 add edx, ebx
    c.eax = c.edx;  // 000CDF7A mov eax, edx
    ua = c.eax; ub = c.ecx;
    W32(c.esi + 0x21F4u, c.edx);  // 000CDF7E mov [esi+0x21F4], edx
    if (ua == ub) {  // 000CDF84 jnz 0x000CDF9E
        c.edx = R32(c.esi + 0x2218u);  // 000CDF86 mov edx, [esi+0x2218]
        if (int32_t(c.edx) >= int32_t(R32(c.esi + 0x220Cu))) goto loc_000CE025;  // 000CDF92 jnl 0x000CE025
        W32(c.esi + 0x21F4u, c.ebp);  // 000CDF98 mov [esi+0x21F4], ebp
    }
    W32(c.esp + 0x14u, R32(c.esp + 0x14u) - 1u);  // 000CDF9E dec [esp+0x14]
    if (R32(c.esp + 0x14u) != 0) goto loc_000CDF62;  // 000CDFA2 jnz 0x000CDF62
    goto loc_000CD960;  // 000CDFA4 jmp 0x000CD960
loc_000CDFA9:
    c.edi = R32(c.esp + 0x18u);  // 000CDFA9 mov edi, [esp+0x18]
    c.ebp = c.edi;  // 000CDFAD mov ebp, edi
    c.ebp = c.ebp & 0x4u;  // 000CDFAF and ebp, 0x04
    c.edi = c.edi & 0x8u;  // 000CDFB2 and edi, 0x08
loc_000CDFB5:
    if (c.edi != 0) {  // 000CDFB7 jz 0x000CDFCC
        Push(c, 0x8C0208u);  // 000CDFB9 push 0x8C0208
        c.eax = c.esi + 0x2168u;  // 000CDFBE lea eax, [esi+0x2168]
        Push(c, c.eax);  // 000CDFC4 push eax
        c.ecx = c.esi;  // 000CDFC5 mov ecx, esi
        CallAt(c, 0x000CD4F0, 0x000CDFCC);  // 000CDFC7 call 0x000CD4F0
    }
    if (c.ebp != 0) {  // 000CDFCE jz 0x000CDFED
        ua = c.edi;
        c.eax = 0x8C0228u;  // 000CDFD2 mov eax, 0x8C0228
        if (ua == 0) {  // 000CDFD7 jnz 0x000CDFDE
            c.eax = 0x8C0208u;  // 000CDFD9 mov eax, 0x8C0208
        }
        Push(c, c.eax);  // 000CDFDE push eax
        c.ecx = c.esi + 0x21A0u;  // 000CDFDF lea ecx, [esi+0x21A0]
        Push(c, c.ecx);  // 000CDFE5 push ecx
        c.ecx = c.esi;  // 000CDFE6 mov ecx, esi
        CallAt(c, 0x000CD4F0, 0x000CDFED);  // 000CDFE8 call 0x000CD4F0
    }
    c.edx = R32(c.esi + 0x21F4u);  // 000CDFED mov edx, [esi+0x21F4]
    c.ecx = R32(c.esi + 0x4u);  // 000CDFF3 mov ecx, [esi+0x04]
    c.edx = c.edx + 0x10u;  // 000CDFF6 add edx, 0x10
    c.eax = c.edx;  // 000CDFF9 mov eax, edx
    ua = c.eax; ub = c.ecx;
    W32(c.esi + 0x21F4u, c.edx);  // 000CDFFD mov [esi+0x21F4], edx
    if (ua == ub) {  // 000CE003 jnz 0x000CE01D
        c.edx = R32(c.esi + 0x2218u);  // 000CE005 mov edx, [esi+0x2218]
        if (int32_t(c.edx) >= int32_t(R32(c.esi + 0x220Cu))) goto loc_000CE025;  // 000CE011 jnl 0x000CE025
        W32(c.esi + 0x21F4u, 0x0u);  // 000CE013 mov dword ptr [esi+0x21F4], 0x00
    }
    c.ebx = c.ebx - 1u;  // 000CE01D dec ebx
    if (c.ebx != 0) goto loc_000CDFB5;  // 000CE01E jnz 0x000CDFB5
    goto loc_000CD960;  // 000CE020 jmp 0x000CD960
loc_000CE025:
    c.edi = Pop(c);  // 000CE027 pop edi
    W32(c.esi + 0x2230u, 0x1u);  // 000CE028 mov dword ptr [esi+0x2230], 0x01
    c.esi = Pop(c);  // 000CE032 pop esi
    c.ebp = Pop(c);  // 000CE033 pop ebp
    c.eax = 0u;  // 000CE034 xor eax, eax
    c.ebx = Pop(c);  // 000CE036 pop ebx
    c.esp = c.esp + 0xCu;  // 000CE037 add esp, 0x0C
    return Ret(c);  // 000CE03A ret
loc_000CE03B:
    c.edi = Pop(c);  // 000CE03D pop edi
    c.esi = Pop(c);  // 000CE03E pop esi
    c.ebp = Pop(c);  // 000CE03F pop ebp
    c.eax = 0u;  // 000CE040 xor eax, eax
    c.ebx = Pop(c);  // 000CE042 pop ebx
    c.esp = c.esp + 0xCu;  // 000CE043 add esp, 0x0C
    return Ret(c);  // 000CE046 ret
loc_000CE047:
    c.edi = Pop(c);  // 000CE047 pop edi
    c.esi = Pop(c);  // 000CE048 pop esi
    c.ebp = Pop(c);  // 000CE049 pop ebp
    c.eax = 0x1u;  // 000CE04A mov eax, 0x01
    c.ebx = Pop(c);  // 000CE04F pop ebx
    c.esp = c.esp + 0xCu;  // 000CE050 add esp, 0x0C
    return Ret(c);  // 000CE053 ret
}

// MovieVid_BuildQuantTables (000CE7D0)
// the decoder's (ecx) quantizer tables for matrix `which` (0 or 1) worked out again when the scale type (+0x2246)
// differs from the one they were made for (+0x2244 + which): for each of the 32 quantizer scales (the table at
// 0x008bffd0 for the non-linear type, twice the scale otherwise) the matrix's 64 bytes (+0x98 + which * 0x40) times
// the scale, as words (+0x160 + which * 0x1000). Returns whether they were made
void MovieVid_BuildQuantTables(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000CE7D0 mov eax, [esp+0x04]
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x2246u)));  // 000CE7D4 mov dl, byte ptr [ecx+0x2246]
    Push(c, c.ebx);  // 000CE7DA push ebx
    if (uint32_t(R8(c.eax + c.ecx * 1 + 0x2244u)) == (c.edx & 0xFF)) goto loc_000CE83E;  // 000CE7E2 jz 0x000CE83E
    W8(c.eax + c.ecx * 1 + 0x2244u, uint8_t((c.edx & 0xFF)));  // 000CE7E4 mov byte ptr [eax+ecx*1+0x2244], dl
    Push(c, c.ebp);  // 000CE7EB push ebp
    c.edx = c.eax;  // 000CE7EC mov edx, eax
    c.edx = c.edx << 6u;  // 000CE7EE shl edx, 0x06
    Push(c, c.esi);  // 000CE7F1 push esi
    c.ebx = 0u;  // 000CE7F2 xor ebx, ebx
    Push(c, c.edi);  // 000CE7F4 push edi
    c.eax = c.eax << 12u;  // 000CE7F5 shl eax, 0x0C
    c.edi = c.edx + c.ecx * 1 + 0x98u;  // 000CE7F8 lea edi, [edx+ecx*1+0x98]
    c.edx = c.eax + c.ecx * 1 + 0x160u;  // 000CE7FF lea edx, [eax+ecx*1+0x160]
loc_000CE806:
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x2246u)));  // 000CE806 mov al, byte ptr [ecx+0x2246]
    if ((c.eax & 0xFF) != 0) {  // 000CE80E jz 0x000CE819
        c.esi = R32(c.ebx * 4 + 0x8BFFD0u);  // 000CE810 mov esi, [ebx*4+0x8BFFD0]
        goto loc_000CE81C;  // 000CE817 jmp 0x000CE81C
    }
    c.esi = c.ebx + c.ebx * 1;  // 000CE819 lea esi, [ebx+ebx*1]
loc_000CE81C:
    c.eax = 0u;  // 000CE81C xor eax, eax
    // 000CE81E mov edi, edi (filler)
loc_000CE820:
    SetLow16(c.ebp, uint32_t(R8(c.edi + c.eax * 1)));  // 000CE820 movzx bp, byte ptr [edi+eax*1]
    c.edx = c.edx + 0x2u;  // 000CE825 add edx, 0x02
    c.ebp = uint32_t(uint32_t(c.ebp) * uint32_t(c.esi));  // 000CE828 imul ebp, esi
    W16(c.edx - 0x2u, uint16_t((c.ebp & 0xFFFF)));  // 000CE82B mov word ptr [edx-0x02], bp
    c.eax = c.eax + 1u;  // 000CE82F inc eax
    if (int32_t(c.eax) < int32_t(0x40u)) goto loc_000CE820;  // 000CE833 jl 0x000CE820
    c.ebx = c.ebx + 1u;  // 000CE835 inc ebx
    if (int32_t(c.ebx) < int32_t(0x20u)) goto loc_000CE806;  // 000CE839 jl 0x000CE806
    c.edi = Pop(c);  // 000CE83B pop edi
    c.esi = Pop(c);  // 000CE83C pop esi
    c.ebp = Pop(c);  // 000CE83D pop ebp
loc_000CE83E:
    c.ebx = Pop(c);  // 000CE83E pop ebx
    return Ret(c, 0x4);  // 000CE83F ret 0x04
}

// MovieVid_ReadMacroblockType (000CE850)
// MovieVid_ReadMacroblockType: a macroblock's type for the picture type (+0x2164: 1 I, 2 P, 3 B; 0 for any other)
// from its table (0x007ce960, 0x007ce968, 0x007ce9a8), then, unless the frame-only flag (+0x2238) is set, the motion
// type (P with motion, B not intra) and the DCT type (I; P and B coded or intra). With the flag, P and B get bit 7
// (P only with motion). P types always get bit 3 (forward motion)
void MovieVid_ReadMacroblockType(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = c.ecx;  // 000CE850 mov edx, ecx
    c.eax = R32(c.edx + 0x2164u);  // 000CE852 mov eax, [edx+0x2164]
    c.eax = c.eax - 1u;  // 000CE858 dec eax
    ua = c.eax;
    Push(c, c.esi);  // 000CE859 push esi
    if (ua != 0) {  // 000CE85A jz 0x000CE998
        c.eax = c.eax - 1u;  // 000CE860 dec eax
        if (c.eax != 0) {  // 000CE861 jz 0x000CE8F1
            c.eax = c.eax - 1u;  // 000CE867 dec eax
            if (c.eax != 0) {  // 000CE868 jz 0x000CE86E
                c.eax = 0u;  // 000CE86A xor eax, eax
                c.esi = Pop(c);  // 000CE86C pop esi
                return Ret(c);  // 000CE86D ret
            }
            c.eax = R32(c.edx + 0x14Cu);  // 000CE86E mov eax, [edx+0x14C]
            c.ecx = c.eax;  // 000CE874 mov ecx, eax
            c.ecx = c.ecx >> 26u;  // 000CE876 shr ecx, 0x1A
            c.esi = c.ecx * 2 + 0x7CE9A8u;  // 000CE879 lea esi, [ecx*2+0x7CE9A8]
            SetLow8(c.ecx, uint32_t(R8(c.esi + 0x1u)));  // 000CE880 mov cl, byte ptr [esi+0x01]
            c.eax = c.eax << (c.ecx & 31);  // 000CE883 shl eax, cl
            c.ecx = R32(c.edx + 0x150u);  // 000CE885 mov ecx, [edx+0x150]
            W32(c.edx + 0x14Cu, c.eax);  // 000CE88B mov [edx+0x14C], eax
            c.eax = uint32_t(R8(c.esi + 0x1u));  // 000CE891 movzx eax, byte ptr [esi+0x01]
            c.ecx = c.ecx + c.eax;  // 000CE895 add ecx, eax
            W32(c.edx + 0x150u, c.ecx);  // 000CE897 mov [edx+0x150], ecx
            c.ecx = R32(c.edx + 0x2238u);  // 000CE89D mov ecx, [edx+0x2238]
            ua = c.ecx;
            c.eax = uint32_t(R8(c.esi));  // 000CE8A5 movzx eax, byte ptr [esi]
            if (ua != 0) {  // 000CE8A8 jz 0x000CE8B1
                c.eax = c.eax | 0x80u;  // 000CE8AA or eax, 0x80
                c.esi = Pop(c);  // 000CE8AF pop esi
                return Ret(c);  // 000CE8B0 ret
            }
            if (((c.eax & 0xFF) & 0x1u) != 0) goto loc_000CE9D4;  // 000CE8B3 jnz 0x000CE9D4
            c.ecx = R32(c.edx + 0x14Cu);  // 000CE8B9 mov ecx, [edx+0x14C]
            c.esi = c.ecx;  // 000CE8BF mov esi, ecx
            c.esi = c.esi >> 24u;  // 000CE8C1 shr esi, 0x18
            c.esi = c.esi & 0xC0u;  // 000CE8C4 and esi, 0xC0
            c.eax = c.eax | c.esi;  // 000CE8CA or eax, esi
            c.esi = R32(c.edx + 0x150u);  // 000CE8CC mov esi, [edx+0x150]
            c.ecx = c.ecx << 2u;  // 000CE8D2 shl ecx, 0x02
            c.esi = c.esi + 0x2u;  // 000CE8D5 add esi, 0x02
            ua = (c.eax & 0xFF); ub = 0x3u;
            W32(c.edx + 0x14Cu, c.ecx);  // 000CE8DA mov [edx+0x14C], ecx
            W32(c.edx + 0x150u, c.esi);  // 000CE8E0 mov [edx+0x150], esi
            if ((ua & ub) == 0) goto loc_000CE9F9;  // 000CE8E6 jz 0x000CE9F9
            goto loc_000CE9D4;  // 000CE8EC jmp 0x000CE9D4
        }
        c.eax = R32(c.edx + 0x14Cu);  // 000CE8F1 mov eax, [edx+0x14C]
        c.ecx = c.eax;  // 000CE8F7 mov ecx, eax
        c.ecx = c.ecx >> 27u;  // 000CE8F9 shr ecx, 0x1B
        c.esi = c.ecx * 2 + 0x7CE968u;  // 000CE8FC lea esi, [ecx*2+0x7CE968]
        SetLow8(c.ecx, uint32_t(R8(c.esi + 0x1u)));  // 000CE903 mov cl, byte ptr [esi+0x01]
        c.eax = c.eax << (c.ecx & 31);  // 000CE906 shl eax, cl
        c.ecx = R32(c.edx + 0x150u);  // 000CE908 mov ecx, [edx+0x150]
        W32(c.edx + 0x14Cu, c.eax);  // 000CE90E mov [edx+0x14C], eax
        c.eax = uint32_t(R8(c.esi + 0x1u));  // 000CE914 movzx eax, byte ptr [esi+0x01]
        c.ecx = c.ecx + c.eax;  // 000CE918 add ecx, eax
        W32(c.edx + 0x150u, c.ecx);  // 000CE91A mov [edx+0x150], ecx
        c.ecx = R32(c.edx + 0x2238u);  // 000CE920 mov ecx, [edx+0x2238]
        ua = c.ecx;
        c.eax = uint32_t(R8(c.esi));  // 000CE928 movzx eax, byte ptr [esi]
        if (ua != 0) {  // 000CE92B jz 0x000CE93B
            if (((c.eax & 0xFF) & 0x8u) != 0) {  // 000CE92F jz 0x000CE936
                c.eax = c.eax | 0x80u;  // 000CE931 or eax, 0x80
            }
            c.eax = c.eax | 0x8u;  // 000CE936 or eax, 0x08
            c.esi = Pop(c);  // 000CE939 pop esi
            return Ret(c);  // 000CE93A ret
        }
        if (((c.eax & 0xFF) & 0x8u) != 0) {  // 000CE93D jz 0x000CE96A
            c.ecx = R32(c.edx + 0x14Cu);  // 000CE93F mov ecx, [edx+0x14C]
            c.esi = c.ecx;  // 000CE945 mov esi, ecx
            c.ecx = c.ecx << 2u;  // 000CE947 shl ecx, 0x02
            c.esi = c.esi >> 24u;  // 000CE94A shr esi, 0x18
            c.esi = c.esi & 0xC0u;  // 000CE94D and esi, 0xC0
            W32(c.edx + 0x14Cu, c.ecx);  // 000CE953 mov [edx+0x14C], ecx
            c.ecx = R32(c.edx + 0x150u);  // 000CE959 mov ecx, [edx+0x150]
            c.eax = c.eax | c.esi;  // 000CE95F or eax, esi
            c.ecx = c.ecx + 0x2u;  // 000CE961 add ecx, 0x02
            W32(c.edx + 0x150u, c.ecx);  // 000CE964 mov [edx+0x150], ecx
        }
        if (((c.eax & 0xFF) & 0x3u) != 0) {  // 000CE96C jz 0x000CE993
            c.ecx = R32(c.edx + 0x14Cu);  // 000CE96E mov ecx, [edx+0x14C]
            c.esi = c.ecx;  // 000CE974 mov esi, ecx
            c.ecx = c.ecx + c.ecx;  // 000CE976 add ecx, ecx
            c.esi = c.esi >> 31u;  // 000CE978 shr esi, 0x1F
            c.esi = c.esi << 5u;  // 000CE97B shl esi, 0x05
            W32(c.edx + 0x14Cu, c.ecx);  // 000CE97E mov [edx+0x14C], ecx
            c.ecx = R32(c.edx + 0x150u);  // 000CE984 mov ecx, [edx+0x150]
            c.eax = c.eax | c.esi;  // 000CE98A or eax, esi
            c.ecx = c.ecx + 1u;  // 000CE98C inc ecx
            W32(c.edx + 0x150u, c.ecx);  // 000CE98D mov [edx+0x150], ecx
        }
        c.eax = c.eax | 0x8u;  // 000CE993 or eax, 0x08
        c.esi = Pop(c);  // 000CE996 pop esi
        return Ret(c);  // 000CE997 ret
    }
    c.eax = R32(c.edx + 0x14Cu);  // 000CE998 mov eax, [edx+0x14C]
    c.ecx = c.eax;  // 000CE99E mov ecx, eax
    c.ecx = c.ecx >> 31u;  // 000CE9A0 shr ecx, 0x1F
    c.esi = c.ecx * 2 + 0x7CE960u;  // 000CE9A3 lea esi, [ecx*2+0x7CE960]
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x1u)));  // 000CE9AA mov cl, byte ptr [esi+0x01]
    c.eax = c.eax << (c.ecx & 31);  // 000CE9AD shl eax, cl
    c.ecx = R32(c.edx + 0x150u);  // 000CE9AF mov ecx, [edx+0x150]
    W32(c.edx + 0x14Cu, c.eax);  // 000CE9B5 mov [edx+0x14C], eax
    c.eax = uint32_t(R8(c.esi + 0x1u));  // 000CE9BB movzx eax, byte ptr [esi+0x01]
    c.ecx = c.ecx + c.eax;  // 000CE9BF add ecx, eax
    W32(c.edx + 0x150u, c.ecx);  // 000CE9C1 mov [edx+0x150], ecx
    c.ecx = R32(c.edx + 0x2238u);  // 000CE9C7 mov ecx, [edx+0x2238]
    ua = c.ecx;
    c.eax = uint32_t(R8(c.esi));  // 000CE9CF movzx eax, byte ptr [esi]
    if (ua != 0) goto loc_000CE9F9;  // 000CE9D2 jnz 0x000CE9F9
loc_000CE9D4:
    c.ecx = R32(c.edx + 0x14Cu);  // 000CE9D4 mov ecx, [edx+0x14C]
    c.esi = c.ecx;  // 000CE9DA mov esi, ecx
    c.ecx = c.ecx + c.ecx;  // 000CE9DC add ecx, ecx
    c.esi = c.esi >> 31u;  // 000CE9DE shr esi, 0x1F
    W32(c.edx + 0x14Cu, c.ecx);  // 000CE9E1 mov [edx+0x14C], ecx
    c.ecx = R32(c.edx + 0x150u);  // 000CE9E7 mov ecx, [edx+0x150]
    c.esi = c.esi << 5u;  // 000CE9ED shl esi, 0x05
    c.eax = c.eax | c.esi;  // 000CE9F0 or eax, esi
    c.ecx = c.ecx + 1u;  // 000CE9F2 inc ecx
    W32(c.edx + 0x150u, c.ecx);  // 000CE9F3 mov [edx+0x150], ecx
loc_000CE9F9:
    c.esi = Pop(c);  // 000CE9F9 pop esi
    return Ret(c);  // 000CE9FA ret
}

// MovieVid_ReadCodedBlockPattern (000CEB80)
// the next coded block pattern from the decoder's (ecx) bit reader: +0x14c the bit buffer (the next bits at its top),
// +0x150 the count of bits missing (above 0: two more bytes read from +0x140, each xor 0xa6, put in below the bits
// held), then a code looked up (a long code's table 0x007ceb80 by the top 9 bits, a short one's 0x007cea80 by the top
// 7; each entry the value and its length) and its bits taken. Returns the value; `length` the code's length
void MovieVid_ReadCodedBlockPattern(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = c.ecx;  // 000CEB80 mov eax, ecx
    c.ecx = R32(c.eax + 0x150u);  // 000CEB82 mov ecx, [eax+0x150]
    ua = c.ecx;
    Push(c, c.esi);  // 000CEB8A push esi
    if (int32_t(ua) > 0) {  // 000CEB8B jle 0x000CEBCF
        c.edx = R32(c.eax + 0x140u);  // 000CEB8D mov edx, [eax+0x140]
        c.esi = uint32_t(R8(c.edx));  // 000CEB93 movzx esi, byte ptr [edx]
        Push(c, c.edi);  // 000CEB96 push edi
        c.edi = uint32_t(R8(c.edx + 0x1u));  // 000CEB97 movzx edi, byte ptr [edx+0x01]
        c.esi = c.esi ^ 0xA6u;  // 000CEB9B xor esi, 0xA6
        c.edi = c.edi ^ 0xA6u;  // 000CEBA1 xor edi, 0xA6
        c.esi = c.esi << 8u;  // 000CEBA7 shl esi, 0x08
        c.esi = c.esi | c.edi;  // 000CEBAA or esi, edi
        c.edi = R32(c.eax + 0x14Cu);  // 000CEBAC mov edi, [eax+0x14C]
        c.esi = c.esi << (c.ecx & 31);  // 000CEBB2 shl esi, cl
        c.edx = c.edx + 0x2u;  // 000CEBB4 add edx, 0x02
        W32(c.eax + 0x140u, c.edx);  // 000CEBB7 mov [eax+0x140], edx
        c.edi = c.edi | c.esi;  // 000CEBBD or edi, esi
        c.ecx = c.ecx + 0xFFFFFFF0u;  // 000CEBBF add ecx, 0xFFFFFFF0
        W32(c.eax + 0x14Cu, c.edi);  // 000CEBC2 mov [eax+0x14C], edi
        W32(c.eax + 0x150u, c.ecx);  // 000CEBC8 mov [eax+0x150], ecx
        c.edi = Pop(c);  // 000CEBCE pop edi
    }
    c.edx = R32(c.eax + 0x14Cu);  // 000CEBCF mov edx, [eax+0x14C]
    ua = c.edx; ub = 0x20000000u;
    c.ecx = c.edx;  // 000CEBDB mov ecx, edx
    if (ua >= ub) {  // 000CEBDD jb 0x000CEBEB
        c.ecx = c.ecx >> 25u;  // 000CEBDF shr ecx, 0x19
        c.esi = c.ecx * 2 + 0x7CEA80u;  // 000CEBE2 lea esi, [ecx*2+0x7CEA80]
        goto loc_000CEBF5;  // 000CEBE9 jmp 0x000CEBF5
    }
    c.ecx = c.ecx >> 23u;  // 000CEBEB shr ecx, 0x17
    c.esi = c.ecx * 2 + 0x7CEB80u;  // 000CEBEE lea esi, [ecx*2+0x7CEB80]
loc_000CEBF5:
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x1u)));  // 000CEBF5 mov cl, byte ptr [esi+0x01]
    c.edx = c.edx << (c.ecx & 31);  // 000CEBF8 shl edx, cl
    c.ecx = R32(c.eax + 0x150u);  // 000CEBFA mov ecx, [eax+0x150]
    W32(c.eax + 0x14Cu, c.edx);  // 000CEC00 mov [eax+0x14C], edx
    c.edx = uint32_t(R8(c.esi + 0x1u));  // 000CEC06 movzx edx, byte ptr [esi+0x01]
    c.ecx = c.ecx + c.edx;  // 000CEC0A add ecx, edx
    W32(c.eax + 0x150u, c.ecx);  // 000CEC0C mov [eax+0x150], ecx
    c.eax = uint32_t(R8(c.esi));  // 000CEC12 movzx eax, byte ptr [esi]
    c.esi = Pop(c);  // 000CEC15 pop esi
    return Ret(c);  // 000CEC16 ret
}

// MovieVid_ReadDCDiff (000CEC20)
// A DC difference (MPEG-2 dct_dc_differential) from the decoder's bit reader: the size code looked up by the top five
// bits in `short_table` (a size of 0 takes `zero_bits` bits and gives 0; this path does not refill), else by the top
// `32 - long_shift` bits in `long_table` (its length plus `len_add`; the reader refilled after it), then `size` bits
// read as a signed difference (a leading 0 bit a negative one) and shifted up by the intra DC precision (+0x2234).
// Returns the difference; `ecx` as the game leaves it
void MovieVid_ReadDCDiff(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 000CEC20 push ebx
    c.edx = c.ecx;  // 000CEC21 mov edx, ecx
    c.eax = R32(c.edx + 0x14Cu);  // 000CEC23 mov eax, [edx+0x14C]
    ua = c.eax; ub = 0xF8000000u;
    Push(c, c.esi);  // 000CEC2E push esi
    Push(c, c.edi);  // 000CEC2F push edi
    if (ua < ub) {  // 000CEC30 jnb 0x000CECBB
        c.eax = c.eax >> 27u;  // 000CEC36 shr eax, 0x1B
        c.edi = uint32_t(R8(c.eax * 2 + 0x7CEC00u));  // 000CEC39 movzx edi, byte ptr [eax*2+0x7CEC00]
        ua = c.edi;
        c.eax = c.eax * 2 + 0x7CEC00u;  // 000CEC43 lea eax, [eax*2+0x7CEC00]
        if (ua != 0) {  // 000CEC4A jz 0x000CEC97
            c.ecx = uint32_t(R8(c.eax + 0x1u));  // 000CEC4C movzx ecx, byte ptr [eax+0x01]
            c.esi = R32(c.edx + 0x150u);  // 000CEC50 mov esi, [edx+0x150]
            c.ecx = c.ecx + c.edi;  // 000CEC56 add ecx, edi
            c.esi = c.esi + c.ecx;  // 000CEC58 add esi, ecx
            W32(c.edx + 0x150u, c.esi);  // 000CEC5A mov [edx+0x150], esi
            SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 000CEC60 mov cl, byte ptr [eax+0x01]
            c.esi = R32(c.edx + 0x14Cu);  // 000CEC63 mov esi, [edx+0x14C]
            c.esi = c.esi << (c.ecx & 31);  // 000CEC69 shl esi, cl
            c.ecx = 0x20u;  // 000CEC6B mov ecx, 0x20
            c.ecx = c.ecx - c.edi;  // 000CEC70 sub ecx, edi
            c.ebx = c.esi;  // 000CEC72 mov ebx, esi
            c.ebx = ~c.ebx;  // 000CEC74 not ebx
            c.ebx = uint32_t(int32_t(c.ebx) >> 31u);  // 000CEC76 sar ebx, 0x1F
            c.ebx = c.ebx >> (c.ecx & 31);  // 000CEC79 shr ebx, cl
            c.eax = c.esi;  // 000CEC7B mov eax, esi
            c.eax = c.eax >> (c.ecx & 31);  // 000CEC7D shr eax, cl
            c.ecx = c.edi;  // 000CEC7F mov ecx, edi
            c.esi = c.esi << (c.ecx & 31);  // 000CEC81 shl esi, cl
            c.ecx = R32(c.edx + 0x2234u);  // 000CEC83 mov ecx, [edx+0x2234]
            c.edi = Pop(c);  // 000CEC89 pop edi
            c.eax = c.eax - c.ebx;  // 000CEC8A sub eax, ebx
            W32(c.edx + 0x14Cu, c.esi);  // 000CEC8C mov [edx+0x14C], esi
            c.esi = Pop(c);  // 000CEC92 pop esi
            c.eax = c.eax << (c.ecx & 31);  // 000CEC93 shl eax, cl
            c.ebx = Pop(c);  // 000CEC95 pop ebx
            return Ret(c);  // 000CEC96 ret
        }
        c.eax = R32(c.edx + 0x150u);  // 000CEC97 mov eax, [edx+0x150]
        c.ecx = R32(c.edx + 0x14Cu);  // 000CEC9D mov ecx, [edx+0x14C]
        c.edi = Pop(c);  // 000CECA3 pop edi
        c.eax = c.eax + 0x3u;  // 000CECA4 add eax, 0x03
        c.ecx = c.ecx << 3u;  // 000CECA7 shl ecx, 0x03
        c.esi = Pop(c);  // 000CECAA pop esi
        W32(c.edx + 0x150u, c.eax);  // 000CECAB mov [edx+0x150], eax
        W32(c.edx + 0x14Cu, c.ecx);  // 000CECB1 mov [edx+0x14C], ecx
        c.eax = 0u;  // 000CECB7 xor eax, eax
        c.ebx = Pop(c);  // 000CECB9 pop ebx
        return Ret(c);  // 000CECBA ret
    }
    c.esi = R32(c.edx + 0x14Cu);  // 000CECBB mov esi, [edx+0x14C]
    c.eax = c.eax >> 23u;  // 000CECC1 shr eax, 0x17
    SetLow8(c.ecx, uint32_t(R8(c.eax * 2 + 0x7CE8C1u)));  // 000CECC4 mov cl, byte ptr [eax*2+0x7CE8C1]
    c.edi = uint32_t(R8(c.eax * 2 + 0x7CE8C0u));  // 000CECCB movzx edi, byte ptr [eax*2+0x7CE8C0]
    c.eax = c.eax * 2 + 0x7CE8C0u;  // 000CECD3 lea eax, [eax*2+0x7CE8C0]
    c.esi = c.esi << (c.ecx & 31);  // 000CECDA shl esi, cl
    c.ecx = R32(c.edx + 0x150u);  // 000CECDC mov ecx, [edx+0x150]
    W32(c.edx + 0x14Cu, c.esi);  // 000CECE2 mov [edx+0x14C], esi
    c.eax = uint32_t(R8(c.eax + 0x1u));  // 000CECE8 movzx eax, byte ptr [eax+0x01]
    c.ecx = c.ecx + c.eax;  // 000CECEC add ecx, eax
    ua = c.ecx;
    W32(c.edx + 0x150u, c.ecx);  // 000CECF0 mov [edx+0x150], ecx
    if (int32_t(ua) > 0) {  // 000CECF6 jle 0x000CED3E
        c.eax = R32(c.edx + 0x140u);  // 000CECF8 mov eax, [edx+0x140]
        c.ebx = uint32_t(R8(c.eax));  // 000CECFE movzx ebx, byte ptr [eax]
        c.esi = uint32_t(R8(c.eax + 0x1u));  // 000CED01 movzx esi, byte ptr [eax+0x01]
        c.ebx = c.ebx ^ 0xA6u;  // 000CED05 xor ebx, 0xA6
        c.esi = c.esi ^ 0xA6u;  // 000CED0B xor esi, 0xA6
        c.ebx = c.ebx << 8u;  // 000CED11 shl ebx, 0x08
        c.esi = c.esi | c.ebx;  // 000CED14 or esi, ebx
        c.esi = c.esi << (c.ecx & 31);  // 000CED16 shl esi, cl
        c.ecx = R32(c.edx + 0x14Cu);  // 000CED18 mov ecx, [edx+0x14C]
        c.eax = c.eax + 0x2u;  // 000CED1E add eax, 0x02
        W32(c.edx + 0x140u, c.eax);  // 000CED21 mov [edx+0x140], eax
        c.eax = R32(c.edx + 0x150u);  // 000CED27 mov eax, [edx+0x150]
        c.ecx = c.ecx | c.esi;  // 000CED2D or ecx, esi
        c.eax = c.eax + 0xFFFFFFF0u;  // 000CED2F add eax, 0xFFFFFFF0
        W32(c.edx + 0x14Cu, c.ecx);  // 000CED32 mov [edx+0x14C], ecx
        W32(c.edx + 0x150u, c.eax);  // 000CED38 mov [edx+0x150], eax
    }
    c.esi = R32(c.edx + 0x14Cu);  // 000CED3E mov esi, [edx+0x14C]
    c.ebx = c.esi;  // 000CED44 mov ebx, esi
    c.ebx = ~c.ebx;  // 000CED46 not ebx
    c.eax = c.esi;  // 000CED48 mov eax, esi
    c.ecx = 0x20u;  // 000CED4A mov ecx, 0x20
    c.ecx = c.ecx - c.edi;  // 000CED4F sub ecx, edi
    c.ebx = uint32_t(int32_t(c.ebx) >> 31u);  // 000CED51 sar ebx, 0x1F
    c.ebx = c.ebx >> (c.ecx & 31);  // 000CED54 shr ebx, cl
    c.eax = c.eax >> (c.ecx & 31);  // 000CED56 shr eax, cl
    c.ecx = c.edi;  // 000CED58 mov ecx, edi
    c.esi = c.esi << (c.ecx & 31);  // 000CED5A shl esi, cl
    c.ecx = R32(c.edx + 0x2234u);  // 000CED5C mov ecx, [edx+0x2234]
    c.eax = c.eax - c.ebx;  // 000CED62 sub eax, ebx
    c.eax = c.eax << (c.ecx & 31);  // 000CED64 shl eax, cl
    W32(c.edx + 0x14Cu, c.esi);  // 000CED66 mov [edx+0x14C], esi
    c.esi = R32(c.edx + 0x150u);  // 000CED6C mov esi, [edx+0x150]
    c.esi = c.esi + c.edi;  // 000CED72 add esi, edi
    c.edi = Pop(c);  // 000CED74 pop edi
    W32(c.edx + 0x150u, c.esi);  // 000CED75 mov [edx+0x150], esi
    c.esi = Pop(c);  // 000CED7B pop esi
    c.ebx = Pop(c);  // 000CED7C pop ebx
    return Ret(c);  // 000CED7D ret
}

// MovieVid_ReadDCDiff_000CED80 (000CED80)
// A DC difference (MPEG-2 dct_dc_differential) from the decoder's bit reader: the size code looked up by the top five
// bits in `short_table` (a size of 0 takes `zero_bits` bits and gives 0; this path does not refill), else by the top
// `32 - long_shift` bits in `long_table` (its length plus `len_add`; the reader refilled after it), then `size` bits
// read as a signed difference (a leading 0 bit a negative one) and shifted up by the intra DC precision (+0x2234).
// Returns the difference; `ecx` as the game leaves it
void MovieVid_ReadDCDiff_000CED80(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 000CED80 push ebx
    c.edx = c.ecx;  // 000CED81 mov edx, ecx
    c.eax = R32(c.edx + 0x14Cu);  // 000CED83 mov eax, [edx+0x14C]
    ua = c.eax; ub = 0xF8000000u;
    Push(c, c.esi);  // 000CED8E push esi
    Push(c, c.edi);  // 000CED8F push edi
    if (ua < ub) {  // 000CED90 jnb 0x000CEE1B
        c.eax = c.eax >> 27u;  // 000CED96 shr eax, 0x1B
        c.edi = uint32_t(R8(c.eax * 2 + 0x7CEC40u));  // 000CED99 movzx edi, byte ptr [eax*2+0x7CEC40]
        ua = c.edi;
        c.eax = c.eax * 2 + 0x7CEC40u;  // 000CEDA3 lea eax, [eax*2+0x7CEC40]
        if (ua != 0) {  // 000CEDAA jz 0x000CEDF7
            c.ecx = uint32_t(R8(c.eax + 0x1u));  // 000CEDAC movzx ecx, byte ptr [eax+0x01]
            c.esi = R32(c.edx + 0x150u);  // 000CEDB0 mov esi, [edx+0x150]
            c.ecx = c.ecx + c.edi;  // 000CEDB6 add ecx, edi
            c.esi = c.esi + c.ecx;  // 000CEDB8 add esi, ecx
            W32(c.edx + 0x150u, c.esi);  // 000CEDBA mov [edx+0x150], esi
            SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 000CEDC0 mov cl, byte ptr [eax+0x01]
            c.esi = R32(c.edx + 0x14Cu);  // 000CEDC3 mov esi, [edx+0x14C]
            c.esi = c.esi << (c.ecx & 31);  // 000CEDC9 shl esi, cl
            c.ecx = 0x20u;  // 000CEDCB mov ecx, 0x20
            c.ecx = c.ecx - c.edi;  // 000CEDD0 sub ecx, edi
            c.ebx = c.esi;  // 000CEDD2 mov ebx, esi
            c.ebx = ~c.ebx;  // 000CEDD4 not ebx
            c.ebx = uint32_t(int32_t(c.ebx) >> 31u);  // 000CEDD6 sar ebx, 0x1F
            c.ebx = c.ebx >> (c.ecx & 31);  // 000CEDD9 shr ebx, cl
            c.eax = c.esi;  // 000CEDDB mov eax, esi
            c.eax = c.eax >> (c.ecx & 31);  // 000CEDDD shr eax, cl
            c.ecx = c.edi;  // 000CEDDF mov ecx, edi
            c.esi = c.esi << (c.ecx & 31);  // 000CEDE1 shl esi, cl
            c.ecx = R32(c.edx + 0x2234u);  // 000CEDE3 mov ecx, [edx+0x2234]
            c.edi = Pop(c);  // 000CEDE9 pop edi
            c.eax = c.eax - c.ebx;  // 000CEDEA sub eax, ebx
            W32(c.edx + 0x14Cu, c.esi);  // 000CEDEC mov [edx+0x14C], esi
            c.esi = Pop(c);  // 000CEDF2 pop esi
            c.eax = c.eax << (c.ecx & 31);  // 000CEDF3 shl eax, cl
            c.ebx = Pop(c);  // 000CEDF5 pop ebx
            return Ret(c);  // 000CEDF6 ret
        }
        c.eax = R32(c.edx + 0x150u);  // 000CEDF7 mov eax, [edx+0x150]
        c.ecx = R32(c.edx + 0x14Cu);  // 000CEDFD mov ecx, [edx+0x14C]
        c.edi = Pop(c);  // 000CEE03 pop edi
        c.eax = c.eax + 0x2u;  // 000CEE04 add eax, 0x02
        c.ecx = c.ecx << 2u;  // 000CEE07 shl ecx, 0x02
        c.esi = Pop(c);  // 000CEE0A pop esi
        W32(c.edx + 0x150u, c.eax);  // 000CEE0B mov [edx+0x150], eax
        W32(c.edx + 0x14Cu, c.ecx);  // 000CEE11 mov [edx+0x14C], ecx
        c.eax = 0u;  // 000CEE17 xor eax, eax
        c.ebx = Pop(c);  // 000CEE19 pop ebx
        return Ret(c);  // 000CEE1A ret
    }
    c.ebx = R32(c.edx + 0x14Cu);  // 000CEE1B mov ebx, [edx+0x14C]
    c.eax = c.eax >> 22u;  // 000CEE21 shr eax, 0x16
    c.edi = uint32_t(R8(c.eax * 2 + 0x7CE4C0u));  // 000CEE24 movzx edi, byte ptr [eax*2+0x7CE4C0]
    c.ecx = 0u;  // 000CEE2C xor ecx, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax * 2 + 0x7CE4C1u)));  // 000CEE2E mov cl, byte ptr [eax*2+0x7CE4C1]
    c.eax = c.eax * 2 + 0x7CE4C0u;  // 000CEE35 lea eax, [eax*2+0x7CE4C0]
    c.ecx = c.ecx + 1u;  // 000CEE3C inc ecx
    c.ebx = c.ebx << (c.ecx & 31);  // 000CEE3D shl ebx, cl
    c.ecx = R32(c.edx + 0x150u);  // 000CEE3F mov ecx, [edx+0x150]
    W32(c.edx + 0x14Cu, c.ebx);  // 000CEE45 mov [edx+0x14C], ebx
    c.eax = uint32_t(R8(c.eax + 0x1u));  // 000CEE4B movzx eax, byte ptr [eax+0x01]
    c.eax = c.eax + 1u;  // 000CEE4F inc eax
    c.ecx = c.ecx + c.eax;  // 000CEE50 add ecx, eax
    ua = c.ecx;
    W32(c.edx + 0x150u, c.ecx);  // 000CEE54 mov [edx+0x150], ecx
    if (int32_t(ua) > 0) {  // 000CEE5A jle 0x000CEEA2
        c.eax = R32(c.edx + 0x140u);  // 000CEE5C mov eax, [edx+0x140]
        c.esi = uint32_t(R8(c.eax));  // 000CEE62 movzx esi, byte ptr [eax]
        c.ebx = uint32_t(R8(c.eax + 0x1u));  // 000CEE65 movzx ebx, byte ptr [eax+0x01]
        c.esi = c.esi ^ 0xA6u;  // 000CEE69 xor esi, 0xA6
        c.esi = c.esi << 8u;  // 000CEE6F shl esi, 0x08
        c.ebx = c.ebx ^ 0xA6u;  // 000CEE72 xor ebx, 0xA6
        c.esi = c.esi | c.ebx;  // 000CEE78 or esi, ebx
        c.esi = c.esi << (c.ecx & 31);  // 000CEE7A shl esi, cl
        c.ecx = R32(c.edx + 0x14Cu);  // 000CEE7C mov ecx, [edx+0x14C]
        c.eax = c.eax + 0x2u;  // 000CEE82 add eax, 0x02
        W32(c.edx + 0x140u, c.eax);  // 000CEE85 mov [edx+0x140], eax
        c.eax = R32(c.edx + 0x150u);  // 000CEE8B mov eax, [edx+0x150]
        c.ecx = c.ecx | c.esi;  // 000CEE91 or ecx, esi
        c.eax = c.eax + 0xFFFFFFF0u;  // 000CEE93 add eax, 0xFFFFFFF0
        W32(c.edx + 0x14Cu, c.ecx);  // 000CEE96 mov [edx+0x14C], ecx
        W32(c.edx + 0x150u, c.eax);  // 000CEE9C mov [edx+0x150], eax
    }
    c.esi = R32(c.edx + 0x14Cu);  // 000CEEA2 mov esi, [edx+0x14C]
    c.ebx = c.esi;  // 000CEEA8 mov ebx, esi
    c.ebx = ~c.ebx;  // 000CEEAA not ebx
    c.eax = c.esi;  // 000CEEAC mov eax, esi
    c.ecx = 0x20u;  // 000CEEAE mov ecx, 0x20
    c.ecx = c.ecx - c.edi;  // 000CEEB3 sub ecx, edi
    c.ebx = uint32_t(int32_t(c.ebx) >> 31u);  // 000CEEB5 sar ebx, 0x1F
    c.ebx = c.ebx >> (c.ecx & 31);  // 000CEEB8 shr ebx, cl
    c.eax = c.eax >> (c.ecx & 31);  // 000CEEBA shr eax, cl
    c.ecx = c.edi;  // 000CEEBC mov ecx, edi
    c.esi = c.esi << (c.ecx & 31);  // 000CEEBE shl esi, cl
    c.ecx = R32(c.edx + 0x2234u);  // 000CEEC0 mov ecx, [edx+0x2234]
    c.eax = c.eax - c.ebx;  // 000CEEC6 sub eax, ebx
    c.eax = c.eax << (c.ecx & 31);  // 000CEEC8 shl eax, cl
    W32(c.edx + 0x14Cu, c.esi);  // 000CEECA mov [edx+0x14C], esi
    c.esi = R32(c.edx + 0x150u);  // 000CEED0 mov esi, [edx+0x150]
    c.esi = c.esi + c.edi;  // 000CEED6 add esi, edi
    c.edi = Pop(c);  // 000CEED8 pop edi
    W32(c.edx + 0x150u, c.esi);  // 000CEED9 mov [edx+0x150], esi
    c.esi = Pop(c);  // 000CEEDF pop esi
    c.ebx = Pop(c);  // 000CEEE0 pop ebx
    return Ret(c);  // 000CEEE1 ret
}

// MovieVid_DecodeIntraBlock (000CEEF0)
// MovieVid_DecodeIntraBlock: an intra block (component `comp`: 0 luma, 1 and 2 chroma) of the decoder: the reader
// refilled, the DC difference added to the component's predictor (+0x21ec, words) and stored as the block's first
// coefficient (+0x154), the AC coefficients read (+0x158 the quantizer table; 0xcc250 with the alternate scan
// +0x223c set, else 0xcbf60, both thiscall), then the inverse transform put into the frame (MovieVid_IdctPutBlock)
void MovieVid_DecodeIntraBlock(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 000CEEF0 push esi
    c.esi = c.ecx;  // 000CEEF1 mov esi, ecx
    c.ecx = R32(c.esi + 0x150u);  // 000CEEF3 mov ecx, [esi+0x150]
    ua = c.ecx;
    Push(c, c.edi);  // 000CEEFB push edi
    if (int32_t(ua) > 0) {  // 000CEEFC jle 0x000CEF3E
        c.eax = R32(c.esi + 0x140u);  // 000CEEFE mov eax, [esi+0x140]
        c.edx = uint32_t(R8(c.eax));  // 000CEF04 movzx edx, byte ptr [eax]
        c.edi = uint32_t(R8(c.eax + 0x1u));  // 000CEF07 movzx edi, byte ptr [eax+0x01]
        c.edx = c.edx ^ 0xA6u;  // 000CEF0B xor edx, 0xA6
        c.edi = c.edi ^ 0xA6u;  // 000CEF11 xor edi, 0xA6
        c.edx = c.edx << 8u;  // 000CEF17 shl edx, 0x08
        c.edx = c.edx | c.edi;  // 000CEF1A or edx, edi
        c.edi = R32(c.esi + 0x14Cu);  // 000CEF1C mov edi, [esi+0x14C]
        c.edx = c.edx << (c.ecx & 31);  // 000CEF22 shl edx, cl
        c.eax = c.eax + 0x2u;  // 000CEF24 add eax, 0x02
        W32(c.esi + 0x140u, c.eax);  // 000CEF27 mov [esi+0x140], eax
        c.edi = c.edi | c.edx;  // 000CEF2D or edi, edx
        c.ecx = c.ecx + 0xFFFFFFF0u;  // 000CEF2F add ecx, 0xFFFFFFF0
        W32(c.esi + 0x14Cu, c.edi);  // 000CEF32 mov [esi+0x14C], edi
        W32(c.esi + 0x150u, c.ecx);  // 000CEF38 mov [esi+0x150], ecx
    }
    c.edi = R32(c.esp + 0xCu);  // 000CEF3E mov edi, [esp+0x0C]
    ua = c.edi;
    c.ecx = c.esi;  // 000CEF44 mov ecx, esi
    if (ua == 0) {  // 000CEF46 jnz 0x000CEF66
        CallAt(c, 0x000CEC20, 0x000CEF4D);  // 000CEF48 call 0x000CEC20
        W16(c.esi + 0x21ECu, uint16_t(uint32_t(R16(c.esi + 0x21ECu)) + (c.eax & 0xFFFF)));  // 000CEF4D add word ptr [esi+0x21EC], ax
        SetLow16(c.eax, uint32_t(R16(c.esi + 0x21ECu)));  // 000CEF54 mov ax, word ptr [esi+0x21EC]
        c.ecx = R32(c.esi + 0x154u);  // 000CEF5B mov ecx, [esi+0x154]
        W16(c.ecx, uint16_t((c.eax & 0xFFFF)));  // 000CEF61 mov word ptr [ecx], ax
        goto loc_000CEF84;  // 000CEF64 jmp 0x000CEF84
    }
    CallAt(c, 0x000CED80, 0x000CEF6B);  // 000CEF66 call 0x000CED80
    W16(c.esi + c.edi * 2 + 0x21ECu, uint16_t(uint32_t(R16(c.esi + c.edi * 2 + 0x21ECu)) + (c.eax & 0xFFFF)));  // 000CEF6B add word ptr [esi+edi*2+0x21EC], ax
    SetLow16(c.edi, uint32_t(R16(c.esi + c.edi * 2 + 0x21ECu)));  // 000CEF73 mov di, word ptr [esi+edi*2+0x21EC]
    c.edx = R32(c.esi + 0x154u);  // 000CEF7B mov edx, [esi+0x154]
    W16(c.edx, uint16_t((c.edi & 0xFFFF)));  // 000CEF81 mov word ptr [edx], di
loc_000CEF84:
    c.eax = R32(c.esi + 0x223Cu);  // 000CEF84 mov eax, [esi+0x223C]
    if (c.eax != 0) {  // 000CEF8C jz 0x000CEF9E
        c.eax = R32(c.esi + 0x158u);  // 000CEF8E mov eax, [esi+0x158]
        Push(c, c.eax);  // 000CEF94 push eax
        c.ecx = c.esi;  // 000CEF95 mov ecx, esi
        CallAt(c, 0x000CC250, 0x000CEF9C);  // 000CEF97 call 0x000CC250
        goto loc_000CEFAC;  // 000CEF9C jmp 0x000CEFAC
    }
    c.ecx = R32(c.esi + 0x158u);  // 000CEF9E mov ecx, [esi+0x158]
    Push(c, c.ecx);  // 000CEFA4 push ecx
    c.ecx = c.esi;  // 000CEFA5 mov ecx, esi
    CallAt(c, 0x000CBF60, 0x000CEFAC);  // 000CEFA7 call 0x000CBF60
loc_000CEFAC:
    c.edx = R32(c.esp + 0x14u);  // 000CEFAC mov edx, [esp+0x14]
    c.eax = R32(c.esp + 0x10u);  // 000CEFB0 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x154u);  // 000CEFB4 mov ecx, [esi+0x154]
    Push(c, c.edx);  // 000CEFBA push edx
    Push(c, c.eax);  // 000CEFBB push eax
    Push(c, c.ecx);  // 000CEFBC push ecx
    CallAt(c, 0x000D02C0, 0x000CEFC2);  // 000CEFBD call 0x000D02C0
    c.esp = c.esp + 0xCu;  // 000CEFC2 add esp, 0x0C
    c.edi = Pop(c);  // 000CEFC5 pop edi
    c.esi = Pop(c);  // 000CEFC6 pop esi
    return Ret(c, 0xC);  // 000CEFC7 ret 0x0C
}

// LoadMm (000CF8C0)
// MovieVid_PutBlock (eax the coefficients, ecx the frame, edx the stride): ecx the sixth row
void LoadMm(X86Context& c) {
    { uint32_t ea = (uint32_t)(c.eax + 0x8u); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000CF8C0 movq mm0, [eax+0x08]
    { uint32_t ea = (uint32_t)(c.eax); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000CF8C4 movq mm1, [eax]
    { int16_t a[4], b[4]; uint8_t r[8]; uint64_t x = c.mm[1], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { r[i] = sat<uint8_t>(a[i]); r[i + 4] = sat<uint8_t>(b[i]); } std::memcpy(&c.mm[1], r, 8); }  // 000CF8C7 packuswb mm1, mm0
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<uint64_t>(ea) = c.mm[1]; }  // 000CF8CA movq [ecx], mm1
    { uint32_t ea = (uint32_t)(c.eax + 0x18u); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000CF8CD movq mm0, [eax+0x18]
    { uint32_t ea = (uint32_t)(c.eax + 0x10u); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000CF8D1 movq mm1, [eax+0x10]
    { int16_t a[4], b[4]; uint8_t r[8]; uint64_t x = c.mm[1], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { r[i] = sat<uint8_t>(a[i]); r[i + 4] = sat<uint8_t>(b[i]); } std::memcpy(&c.mm[1], r, 8); }  // 000CF8D5 packuswb mm1, mm0
    { uint32_t ea = (uint32_t)(c.ecx + c.edx); kernel::G<uint64_t>(ea) = c.mm[1]; }  // 000CF8D8 movq [ecx+edx*1], mm1
    { uint32_t ea = (uint32_t)(c.eax + 0x28u); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000CF8DC movq mm0, [eax+0x28]
    { uint32_t ea = (uint32_t)(c.eax + 0x20u); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000CF8E0 movq mm1, [eax+0x20]
    { int16_t a[4], b[4]; uint8_t r[8]; uint64_t x = c.mm[1], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { r[i] = sat<uint8_t>(a[i]); r[i + 4] = sat<uint8_t>(b[i]); } std::memcpy(&c.mm[1], r, 8); }  // 000CF8E4 packuswb mm1, mm0
    c.ecx = c.ecx + c.edx;  // 000CF8E7 add ecx, edx
    { uint32_t ea = (uint32_t)(c.ecx + c.edx); kernel::G<uint64_t>(ea) = c.mm[1]; }  // 000CF8E9 movq [ecx+edx*1], mm1
    { uint32_t ea = (uint32_t)(c.eax + 0x38u); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000CF8ED movq mm0, [eax+0x38]
    { uint32_t ea = (uint32_t)(c.eax + 0x30u); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000CF8F1 movq mm1, [eax+0x30]
    { int16_t a[4], b[4]; uint8_t r[8]; uint64_t x = c.mm[1], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { r[i] = sat<uint8_t>(a[i]); r[i + 4] = sat<uint8_t>(b[i]); } std::memcpy(&c.mm[1], r, 8); }  // 000CF8F5 packuswb mm1, mm0
    c.ecx = c.ecx + c.edx;  // 000CF8F8 add ecx, edx
    { uint32_t ea = (uint32_t)(c.ecx + c.edx); kernel::G<uint64_t>(ea) = c.mm[1]; }  // 000CF8FA movq [ecx+edx*1], mm1
    { uint32_t ea = (uint32_t)(c.eax + 0x48u); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000CF8FE movq mm0, [eax+0x48]
    { uint32_t ea = (uint32_t)(c.eax + 0x40u); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000CF902 movq mm1, [eax+0x40]
    { int16_t a[4], b[4]; uint8_t r[8]; uint64_t x = c.mm[1], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { r[i] = sat<uint8_t>(a[i]); r[i + 4] = sat<uint8_t>(b[i]); } std::memcpy(&c.mm[1], r, 8); }  // 000CF906 packuswb mm1, mm0
    c.ecx = c.ecx + c.edx;  // 000CF909 add ecx, edx
    { uint32_t ea = (uint32_t)(c.ecx + c.edx); kernel::G<uint64_t>(ea) = c.mm[1]; }  // 000CF90B movq [ecx+edx*1], mm1
    { uint32_t ea = (uint32_t)(c.eax + 0x58u); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000CF90F movq mm0, [eax+0x58]
    { uint32_t ea = (uint32_t)(c.eax + 0x50u); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000CF913 movq mm1, [eax+0x50]
    c.ecx = c.ecx + c.edx;  // 000CF917 add ecx, edx
    { int16_t a[4], b[4]; uint8_t r[8]; uint64_t x = c.mm[1], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { r[i] = sat<uint8_t>(a[i]); r[i + 4] = sat<uint8_t>(b[i]); } std::memcpy(&c.mm[1], r, 8); }  // 000CF919 packuswb mm1, mm0
    { uint32_t ea = (uint32_t)(c.ecx + c.edx); kernel::G<uint64_t>(ea) = c.mm[1]; }  // 000CF91C movq [ecx+edx*1], mm1
    { uint32_t ea = (uint32_t)(c.eax + 0x68u); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000CF920 movq mm0, [eax+0x68]
    { uint32_t ea = (uint32_t)(c.eax + 0x60u); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000CF924 movq mm1, [eax+0x60]
    c.ecx = c.ecx + c.edx;  // 000CF928 add ecx, edx
    { int16_t a[4], b[4]; uint8_t r[8]; uint64_t x = c.mm[1], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { r[i] = sat<uint8_t>(a[i]); r[i + 4] = sat<uint8_t>(b[i]); } std::memcpy(&c.mm[1], r, 8); }  // 000CF92A packuswb mm1, mm0
    c.ecx = c.ecx + c.edx;  // 000CF92D add ecx, edx
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<uint64_t>(ea) = c.mm[1]; }  // 000CF92F movq [ecx], mm1
    { uint32_t ea = (uint32_t)(c.eax + 0x78u); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000CF932 movq mm0, [eax+0x78]
    { uint32_t ea = (uint32_t)(c.eax + 0x70u); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000CF936 movq mm1, [eax+0x70]
    { int16_t a[4], b[4]; uint8_t r[8]; uint64_t x = c.mm[1], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { r[i] = sat<uint8_t>(a[i]); r[i + 4] = sat<uint8_t>(b[i]); } std::memcpy(&c.mm[1], r, 8); }  // 000CF93A packuswb mm1, mm0
    { uint32_t ea = (uint32_t)(c.ecx + c.edx); kernel::G<uint64_t>(ea) = c.mm[1]; }  // 000CF93D movq [ecx+edx*1], mm1
    return Ret(c);  // 000CF941 ret
}

// LoadMm_000CF950 (000CF950)
// MovieVid_AddBlock (eax the frame, ecx the coefficients, edx the stride): eax the last row
void LoadMm_000CF950(X86Context& c) {
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000CF950 movq mm2, [ecx+0x08]
    c.mm[0] = 0;  // pxor mm0, mm0
    { uint32_t ea = (uint32_t)(c.eax); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000CF957 movq mm1, [eax]
    { c.mm[3] = c.mm[1]; }  // 000CF95A movq mm3, mm1
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[3], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 4 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 4 + i * 1, 1); } std::memcpy(&c.mm[3], r, 8); }  // 000CF95D punpckhbw mm3, mm0
    PaddsW(c.mm[3], c.mm[2]);  // paddsw mm3, mm2
    { uint32_t ea = (uint32_t)(c.ecx); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000CF963 movq mm2, [ecx]
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[1], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 0 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 0 + i * 1, 1); } std::memcpy(&c.mm[1], r, 8); }  // 000CF966 punpcklbw mm1, mm0
    PaddsW(c.mm[1], c.mm[2]);  // paddsw mm1, mm2
    { int16_t a[4], b[4]; uint8_t r[8]; uint64_t x = c.mm[1], y = c.mm[3]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { r[i] = sat<uint8_t>(a[i]); r[i + 4] = sat<uint8_t>(b[i]); } std::memcpy(&c.mm[1], r, 8); }  // 000CF96C packuswb mm1, mm3
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<uint64_t>(ea) = c.mm[1]; }  // 000CF96F movq [eax], mm1
    { uint32_t ea = (uint32_t)(c.eax + c.edx); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000CF972 movq mm1, [eax+edx*1]
    { uint32_t ea = (uint32_t)(c.ecx + 0x18u); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000CF976 movq mm2, [ecx+0x18]
    { c.mm[3] = c.mm[1]; }  // 000CF97A movq mm3, mm1
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[3], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 4 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 4 + i * 1, 1); } std::memcpy(&c.mm[3], r, 8); }  // 000CF97D punpckhbw mm3, mm0
    PaddsW(c.mm[3], c.mm[2]);  // paddsw mm3, mm2
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000CF983 movq mm2, [ecx+0x10]
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[1], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 0 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 0 + i * 1, 1); } std::memcpy(&c.mm[1], r, 8); }  // 000CF987 punpcklbw mm1, mm0
    PaddsW(c.mm[1], c.mm[2]);  // paddsw mm1, mm2
    { int16_t a[4], b[4]; uint8_t r[8]; uint64_t x = c.mm[1], y = c.mm[3]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { r[i] = sat<uint8_t>(a[i]); r[i + 4] = sat<uint8_t>(b[i]); } std::memcpy(&c.mm[1], r, 8); }  // 000CF98D packuswb mm1, mm3
    { uint32_t ea = (uint32_t)(c.eax + c.edx); kernel::G<uint64_t>(ea) = c.mm[1]; }  // 000CF990 movq [eax+edx*1], mm1
    { uint32_t ea = (uint32_t)(c.ecx + 0x28u); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000CF994 movq mm2, [ecx+0x28]
    c.eax = c.eax + c.edx;  // 000CF998 add eax, edx
    { uint32_t ea = (uint32_t)(c.eax + c.edx); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000CF99A movq mm1, [eax+edx*1]
    { c.mm[3] = c.mm[1]; }  // 000CF99E movq mm3, mm1
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[3], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 4 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 4 + i * 1, 1); } std::memcpy(&c.mm[3], r, 8); }  // 000CF9A1 punpckhbw mm3, mm0
    PaddsW(c.mm[3], c.mm[2]);  // paddsw mm3, mm2
    { uint32_t ea = (uint32_t)(c.ecx + 0x20u); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000CF9A7 movq mm2, [ecx+0x20]
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[1], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 0 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 0 + i * 1, 1); } std::memcpy(&c.mm[1], r, 8); }  // 000CF9AB punpcklbw mm1, mm0
    PaddsW(c.mm[1], c.mm[2]);  // paddsw mm1, mm2
    { int16_t a[4], b[4]; uint8_t r[8]; uint64_t x = c.mm[1], y = c.mm[3]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { r[i] = sat<uint8_t>(a[i]); r[i + 4] = sat<uint8_t>(b[i]); } std::memcpy(&c.mm[1], r, 8); }  // 000CF9B1 packuswb mm1, mm3
    { uint32_t ea = (uint32_t)(c.eax + c.edx); kernel::G<uint64_t>(ea) = c.mm[1]; }  // 000CF9B4 movq [eax+edx*1], mm1
    { uint32_t ea = (uint32_t)(c.ecx + 0x38u); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000CF9B8 movq mm2, [ecx+0x38]
    c.eax = c.eax + c.edx;  // 000CF9BC add eax, edx
    { uint32_t ea = (uint32_t)(c.eax + c.edx); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000CF9BE movq mm1, [eax+edx*1]
    { c.mm[3] = c.mm[1]; }  // 000CF9C2 movq mm3, mm1
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[3], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 4 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 4 + i * 1, 1); } std::memcpy(&c.mm[3], r, 8); }  // 000CF9C5 punpckhbw mm3, mm0
    PaddsW(c.mm[3], c.mm[2]);  // paddsw mm3, mm2
    { uint32_t ea = (uint32_t)(c.ecx + 0x30u); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000CF9CB movq mm2, [ecx+0x30]
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[1], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 0 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 0 + i * 1, 1); } std::memcpy(&c.mm[1], r, 8); }  // 000CF9CF punpcklbw mm1, mm0
    PaddsW(c.mm[1], c.mm[2]);  // paddsw mm1, mm2
    { int16_t a[4], b[4]; uint8_t r[8]; uint64_t x = c.mm[1], y = c.mm[3]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { r[i] = sat<uint8_t>(a[i]); r[i + 4] = sat<uint8_t>(b[i]); } std::memcpy(&c.mm[1], r, 8); }  // 000CF9D5 packuswb mm1, mm3
    { uint32_t ea = (uint32_t)(c.eax + c.edx); kernel::G<uint64_t>(ea) = c.mm[1]; }  // 000CF9D8 movq [eax+edx*1], mm1
    { uint32_t ea = (uint32_t)(c.ecx + 0x48u); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000CF9DC movq mm2, [ecx+0x48]
    c.eax = c.eax + c.edx;  // 000CF9E0 add eax, edx
    { uint32_t ea = (uint32_t)(c.eax + c.edx); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000CF9E2 movq mm1, [eax+edx*1]
    { c.mm[3] = c.mm[1]; }  // 000CF9E6 movq mm3, mm1
    c.eax = c.eax + c.edx;  // 000CF9E9 add eax, edx
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[3], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 4 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 4 + i * 1, 1); } std::memcpy(&c.mm[3], r, 8); }  // 000CF9EB punpckhbw mm3, mm0
    PaddsW(c.mm[3], c.mm[2]);  // paddsw mm3, mm2
    { uint32_t ea = (uint32_t)(c.ecx + 0x40u); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000CF9F1 movq mm2, [ecx+0x40]
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[1], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 0 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 0 + i * 1, 1); } std::memcpy(&c.mm[1], r, 8); }  // 000CF9F5 punpcklbw mm1, mm0
    PaddsW(c.mm[1], c.mm[2]);  // paddsw mm1, mm2
    { int16_t a[4], b[4]; uint8_t r[8]; uint64_t x = c.mm[1], y = c.mm[3]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { r[i] = sat<uint8_t>(a[i]); r[i + 4] = sat<uint8_t>(b[i]); } std::memcpy(&c.mm[1], r, 8); }  // 000CF9FB packuswb mm1, mm3
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<uint64_t>(ea) = c.mm[1]; }  // 000CF9FE movq [eax], mm1
    { uint32_t ea = (uint32_t)(c.eax + c.edx); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000CFA01 movq mm1, [eax+edx*1]
    { uint32_t ea = (uint32_t)(c.ecx + 0x58u); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000CFA05 movq mm2, [ecx+0x58]
    { c.mm[3] = c.mm[1]; }  // 000CFA09 movq mm3, mm1
    c.eax = c.eax + c.edx;  // 000CFA0C add eax, edx
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[3], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 4 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 4 + i * 1, 1); } std::memcpy(&c.mm[3], r, 8); }  // 000CFA0E punpckhbw mm3, mm0
    PaddsW(c.mm[3], c.mm[2]);  // paddsw mm3, mm2
    { uint32_t ea = (uint32_t)(c.ecx + 0x50u); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000CFA14 movq mm2, [ecx+0x50]
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[1], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 0 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 0 + i * 1, 1); } std::memcpy(&c.mm[1], r, 8); }  // 000CFA18 punpcklbw mm1, mm0
    PaddsW(c.mm[1], c.mm[2]);  // paddsw mm1, mm2
    { int16_t a[4], b[4]; uint8_t r[8]; uint64_t x = c.mm[1], y = c.mm[3]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { r[i] = sat<uint8_t>(a[i]); r[i + 4] = sat<uint8_t>(b[i]); } std::memcpy(&c.mm[1], r, 8); }  // 000CFA1E packuswb mm1, mm3
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<uint64_t>(ea) = c.mm[1]; }  // 000CFA21 movq [eax], mm1
    { uint32_t ea = (uint32_t)(c.eax + c.edx); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000CFA24 movq mm1, [eax+edx*1]
    { uint32_t ea = (uint32_t)(c.ecx + 0x68u); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000CFA28 movq mm2, [ecx+0x68]
    c.eax = c.eax + c.edx;  // 000CFA2C add eax, edx
    { c.mm[3] = c.mm[1]; }  // 000CFA2E movq mm3, mm1
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[3], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 4 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 4 + i * 1, 1); } std::memcpy(&c.mm[3], r, 8); }  // 000CFA31 punpckhbw mm3, mm0
    PaddsW(c.mm[3], c.mm[2]);  // paddsw mm3, mm2
    { uint32_t ea = (uint32_t)(c.ecx + 0x60u); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000CFA37 movq mm2, [ecx+0x60]
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[1], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 0 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 0 + i * 1, 1); } std::memcpy(&c.mm[1], r, 8); }  // 000CFA3B punpcklbw mm1, mm0
    PaddsW(c.mm[1], c.mm[2]);  // paddsw mm1, mm2
    { int16_t a[4], b[4]; uint8_t r[8]; uint64_t x = c.mm[1], y = c.mm[3]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { r[i] = sat<uint8_t>(a[i]); r[i + 4] = sat<uint8_t>(b[i]); } std::memcpy(&c.mm[1], r, 8); }  // 000CFA41 packuswb mm1, mm3
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<uint64_t>(ea) = c.mm[1]; }  // 000CFA44 movq [eax], mm1
    { uint32_t ea = (uint32_t)(c.eax + c.edx); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000CFA47 movq mm1, [eax+edx*1]
    { uint32_t ea = (uint32_t)(c.ecx + 0x78u); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000CFA4B movq mm2, [ecx+0x78]
    c.eax = c.eax + c.edx;  // 000CFA4F add eax, edx
    { c.mm[3] = c.mm[1]; }  // 000CFA51 movq mm3, mm1
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[3], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 4 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 4 + i * 1, 1); } std::memcpy(&c.mm[3], r, 8); }  // 000CFA54 punpckhbw mm3, mm0
    PaddsW(c.mm[3], c.mm[2]);  // paddsw mm3, mm2
    { uint32_t ea = (uint32_t)(c.ecx + 0x70u); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000CFA5A movq mm2, [ecx+0x70]
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[1], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 0 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 0 + i * 1, 1); } std::memcpy(&c.mm[1], r, 8); }  // 000CFA5E punpcklbw mm1, mm0
    PaddsW(c.mm[1], c.mm[2]);  // paddsw mm1, mm2
    { int16_t a[4], b[4]; uint8_t r[8]; uint64_t x = c.mm[1], y = c.mm[3]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { r[i] = sat<uint8_t>(a[i]); r[i + 4] = sat<uint8_t>(b[i]); } std::memcpy(&c.mm[1], r, 8); }  // 000CFA64 packuswb mm1, mm3
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<uint64_t>(ea) = c.mm[1]; }  // 000CFA67 movq [eax], mm1
    return Ret(c);  // 000CFA6A ret
}

// LoadMm_000CFA70 (000CFA70)
// MovieVid_AddBlockDCOnly (eax the frame, ecx the stride, edx the coefficient): eax the last row, edx dc
void LoadMm_000CFA70(X86Context& c) {
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx)))));  // 000CFA70 movsx edx, word ptr [edx]
    c.edx = c.edx + 0x40u;  // 000CFA73 add edx, 0x40
    c.edx = uint32_t(int32_t(c.edx) >> 7u);  // 000CFA76 sar edx, 0x07
    c.mm[0] = c.edx;  // movd mm0, edx
    { c.mm[1] = c.mm[0]; }  // 000CFA7C movq mm1, mm0
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[1], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 2; i++) { std::memcpy(r + i * 4, a + 0 + i * 2, 2); std::memcpy(r + i * 4 + 2, b + 0 + i * 2, 2); } std::memcpy(&c.mm[1], r, 8); }  // 000CFA7F punpcklwd mm1, mm0
    { c.mm[0] = c.mm[1]; }  // 000CFA82 movq mm0, mm1
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[1], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 1; i++) { std::memcpy(r + i * 8, a + 0 + i * 4, 4); std::memcpy(r + i * 8 + 4, b + 0 + i * 4, 4); } std::memcpy(&c.mm[1], r, 8); }  // 000CFA85 punpckldq mm1, mm0
    { c.mm[0] = c.mm[1]; }  // 000CFA88 movq mm0, mm1
    c.mm[1] = 0;  // pxor mm1, mm1
    PsubsW(c.mm[1], c.mm[0]);  // psubsw mm1, mm0
    { c.mm[2] = c.mm[0]; }  // 000CFA91 movq mm2, mm0
    { int16_t a[4], b[4]; uint8_t r[8]; uint64_t x = c.mm[2], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { r[i] = sat<uint8_t>(a[i]); r[i + 4] = sat<uint8_t>(b[i]); } std::memcpy(&c.mm[2], r, 8); }  // 000CFA94 packuswb mm2, mm0
    { c.mm[0] = c.mm[2]; }  // 000CFA97 movq mm0, mm2
    { c.mm[2] = c.mm[1]; }  // 000CFA9A movq mm2, mm1
    { int16_t a[4], b[4]; uint8_t r[8]; uint64_t x = c.mm[2], y = c.mm[1]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { r[i] = sat<uint8_t>(a[i]); r[i + 4] = sat<uint8_t>(b[i]); } std::memcpy(&c.mm[2], r, 8); }  // 000CFA9D packuswb mm2, mm1
    { c.mm[1] = c.mm[2]; }  // 000CFAA0 movq mm1, mm2
    { uint32_t ea = (uint32_t)(c.eax); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000CFAA3 movq mm2, [eax]
    PaddusB(c.mm[2], c.mm[0]);  // paddusb mm2, mm0
    PsubusB(c.mm[2], c.mm[1]);  // psubusb mm2, mm1
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<uint64_t>(ea) = c.mm[2]; }  // 000CFAAC movq [eax], mm2
    { uint32_t ea = (uint32_t)(c.eax + c.ecx); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000CFAAF movq mm2, [eax+ecx*1]
    PaddusB(c.mm[2], c.mm[0]);  // paddusb mm2, mm0
    PsubusB(c.mm[2], c.mm[1]);  // psubusb mm2, mm1
    { uint32_t ea = (uint32_t)(c.eax + c.ecx); kernel::G<uint64_t>(ea) = c.mm[2]; }  // 000CFAB9 movq [eax+ecx*1], mm2
    c.eax = c.eax + c.ecx;  // 000CFABD add eax, ecx
    { uint32_t ea = (uint32_t)(c.eax + c.ecx); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000CFABF movq mm2, [eax+ecx*1]
    PaddusB(c.mm[2], c.mm[0]);  // paddusb mm2, mm0
    PsubusB(c.mm[2], c.mm[1]);  // psubusb mm2, mm1
    { uint32_t ea = (uint32_t)(c.eax + c.ecx); kernel::G<uint64_t>(ea) = c.mm[2]; }  // 000CFAC9 movq [eax+ecx*1], mm2
    c.eax = c.eax + c.ecx;  // 000CFACD add eax, ecx
    { uint32_t ea = (uint32_t)(c.eax + c.ecx); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000CFACF movq mm2, [eax+ecx*1]
    PaddusB(c.mm[2], c.mm[0]);  // paddusb mm2, mm0
    PsubusB(c.mm[2], c.mm[1]);  // psubusb mm2, mm1
    { uint32_t ea = (uint32_t)(c.eax + c.ecx); kernel::G<uint64_t>(ea) = c.mm[2]; }  // 000CFAD9 movq [eax+ecx*1], mm2
    c.eax = c.eax + c.ecx;  // 000CFADD add eax, ecx
    { uint32_t ea = (uint32_t)(c.eax + c.ecx); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000CFADF movq mm2, [eax+ecx*1]
    PaddusB(c.mm[2], c.mm[0]);  // paddusb mm2, mm0
    PsubusB(c.mm[2], c.mm[1]);  // psubusb mm2, mm1
    { uint32_t ea = (uint32_t)(c.eax + c.ecx); kernel::G<uint64_t>(ea) = c.mm[2]; }  // 000CFAE9 movq [eax+ecx*1], mm2
    c.eax = c.eax + c.ecx;  // 000CFAED add eax, ecx
    { uint32_t ea = (uint32_t)(c.eax + c.ecx); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000CFAEF movq mm2, [eax+ecx*1]
    c.eax = c.eax + c.ecx;  // 000CFAF3 add eax, ecx
    PaddusB(c.mm[2], c.mm[0]);  // paddusb mm2, mm0
    PsubusB(c.mm[2], c.mm[1]);  // psubusb mm2, mm1
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<uint64_t>(ea) = c.mm[2]; }  // 000CFAFB movq [eax], mm2
    { uint32_t ea = (uint32_t)(c.eax + c.ecx); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000CFAFE movq mm2, [eax+ecx*1]
    c.eax = c.eax + c.ecx;  // 000CFB02 add eax, ecx
    PaddusB(c.mm[2], c.mm[0]);  // paddusb mm2, mm0
    PsubusB(c.mm[2], c.mm[1]);  // psubusb mm2, mm1
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<uint64_t>(ea) = c.mm[2]; }  // 000CFB0A movq [eax], mm2
    { uint32_t ea = (uint32_t)(c.eax + c.ecx); c.mm[2] = kernel::G<uint64_t>(ea); }  // 000CFB0D movq mm2, [eax+ecx*1]
    c.eax = c.eax + c.ecx;  // 000CFB11 add eax, ecx
    PaddusB(c.mm[2], c.mm[0]);  // paddusb mm2, mm0
    PsubusB(c.mm[2], c.mm[1]);  // psubusb mm2, mm1
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<uint64_t>(ea) = c.mm[2]; }  // 000CFB19 movq [eax], mm2
    return Ret(c);  // 000CFB1C ret
}

// MovieVid_IdctPutBlock (000D02C0)
// a block's inverse transform stored into the frame and the block cleared (its 128 bytes; the transform leaves eax,
// the block, as it is). Returns the block
void MovieVid_IdctPutBlock(X86Context& c) {
    Push(c, c.ebp);  // 000D02C0 push ebp
    c.ebp = c.esp;  // 000D02C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 000D02C3 and esp, 0xFFFFFFF8
    c.eax = R32(c.ebp + 0x8u);  // 000D02C6 mov eax, [ebp+0x08]
    Push(c, c.eax);  // 000D02C9 push eax
    CallAt(c, 0x000CFB20, 0x000D02CF);  // 000D02CA call 0x000CFB20
    c.edx = R32(c.ebp + 0x10u);  // 000D02CF mov edx, [ebp+0x10]
    c.ecx = R32(c.ebp + 0xCu);  // 000D02D2 mov ecx, [ebp+0x0C]
    c.esp = c.esp + 0x4u;  // 000D02D5 add esp, 0x04
    CallAt(c, 0x000CF8C0, 0x000D02DD);  // 000D02D8 call 0x000CF8C0
    c.mm[0] = 0;  // pxor mm0, mm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D02E0 movq [eax], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x8u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D02E3 movq [eax+0x08], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x10u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D02E7 movq [eax+0x10], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x18u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D02EB movq [eax+0x18], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x20u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D02EF movq [eax+0x20], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x28u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D02F3 movq [eax+0x28], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x30u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D02F7 movq [eax+0x30], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x38u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D02FB movq [eax+0x38], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x40u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D02FF movq [eax+0x40], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x48u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D0303 movq [eax+0x48], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x50u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D0307 movq [eax+0x50], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x58u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D030B movq [eax+0x58], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x60u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D030F movq [eax+0x60], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x68u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D0313 movq [eax+0x68], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x70u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D0317 movq [eax+0x70], mm0
    { uint32_t ea = (uint32_t)(c.eax + 0x78u); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D031B movq [eax+0x78], mm0
    c.esp = c.ebp;  // 000D031F mov esp, ebp
    c.ebp = Pop(c);  // 000D0321 pop ebp
    return Ret(c);  // 000D0322 ret
}

// Mc (000D03C0)
// the cdecl wrapper of each: ecx the source past the last row, edx the stride, the MMX registers as the game's code
// leaves them
void Mc(X86Context& c) {
    Push(c, c.ebp);  // 000D03C0 push ebp
    c.ebp = c.esp;  // 000D03C1 mov ebp, esp
    Push(c, c.ebx);  // 000D03C3 push ebx
    Push(c, c.esi);  // 000D03C4 push esi
    c.esi = R32(c.ebp + 0x14u);  // 000D03C5 mov esi, [ebp+0x14]
    c.ebx = R32(c.ebp + 0x8u);  // 000D03C8 mov ebx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0xCu);  // 000D03CB mov ecx, [ebp+0x0C]
    c.edx = R32(c.ebp + 0x10u);  // 000D03CE mov edx, [ebp+0x10]
loc_000D03D1:
    { uint32_t ea = (uint32_t)(c.ecx); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000D03D1 movq mm0, [ecx]
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000D03D4 movq mm1, [ecx+0x08]
    PavgB(c.mm[0], kernel::G<uint64_t>(c.ebx));  // pavgb mm0, [ebx]
    PavgB(c.mm[1], kernel::G<uint64_t>(c.ebx + 0x08u));  // pavgb mm1, [ebx+0x08]
    { uint32_t ea = (uint32_t)(c.ebx); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D03DF movq [ebx], mm0
    c.ecx = c.ecx + c.edx;  // 000D03E2 add ecx, edx
    { uint32_t ea = (uint32_t)(c.ebx + 0x8u); kernel::G<uint64_t>(ea) = c.mm[1]; }  // 000D03E4 movq [ebx+0x08], mm1
    c.ebx = c.ebx + c.edx;  // 000D03E8 add ebx, edx
    c.esi = c.esi - 1u;  // 000D03EA dec esi
    if (c.esi != 0) goto loc_000D03D1;  // 000D03EB jnz 0x000D03D1
    c.esi = Pop(c);  // 000D03ED pop esi
    c.ebx = Pop(c);  // 000D03EE pop ebx
    c.ebp = Pop(c);  // 000D03EF pop ebp
    return Ret(c);  // 000D03F0 ret
}

// Mc_000D0400 (000D0400)
// the cdecl wrapper of each: ecx the source past the last row, edx the stride, the MMX registers as the game's code
// leaves them
void Mc_000D0400(X86Context& c) {
    Push(c, c.ebp);  // 000D0400 push ebp
    c.ebp = c.esp;  // 000D0401 mov ebp, esp
    Push(c, c.ebx);  // 000D0403 push ebx
    Push(c, c.esi);  // 000D0404 push esi
    c.esi = R32(c.ebp + 0x14u);  // 000D0405 mov esi, [ebp+0x14]
    c.ebx = R32(c.ebp + 0x8u);  // 000D0408 mov ebx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0xCu);  // 000D040B mov ecx, [ebp+0x0C]
    c.edx = R32(c.ebp + 0x10u);  // 000D040E mov edx, [ebp+0x10]
loc_000D0411:
    { uint32_t ea = (uint32_t)(c.ecx); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000D0411 movq mm0, [ecx]
    PavgB(c.mm[0], kernel::G<uint64_t>(c.ebx));  // pavgb mm0, [ebx]
    c.ecx = c.ecx + c.edx;  // 000D0417 add ecx, edx
    { uint32_t ea = (uint32_t)(c.ebx); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D0419 movq [ebx], mm0
    c.ebx = c.ebx + c.edx;  // 000D041C add ebx, edx
    c.esi = c.esi - 1u;  // 000D041E dec esi
    if (c.esi != 0) goto loc_000D0411;  // 000D041F jnz 0x000D0411
    c.esi = Pop(c);  // 000D0421 pop esi
    c.ebx = Pop(c);  // 000D0422 pop ebx
    c.ebp = Pop(c);  // 000D0423 pop ebp
    return Ret(c);  // 000D0424 ret
}

// Mc_000D0430 (000D0430)
// the cdecl wrapper of each: ecx the source past the last row, edx the stride, the MMX registers as the game's code
// leaves them
void Mc_000D0430(X86Context& c) {
    Push(c, c.ebp);  // 000D0430 push ebp
    c.ebp = c.esp;  // 000D0431 mov ebp, esp
    Push(c, c.ebx);  // 000D0433 push ebx
    Push(c, c.esi);  // 000D0434 push esi
    c.esi = R32(c.ebp + 0x14u);  // 000D0435 mov esi, [ebp+0x14]
    c.ebx = R32(c.ebp + 0x8u);  // 000D0438 mov ebx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0xCu);  // 000D043B mov ecx, [ebp+0x0C]
    c.edx = R32(c.ebp + 0x10u);  // 000D043E mov edx, [ebp+0x10]
loc_000D0441:
    { uint32_t ea = (uint32_t)(c.ecx); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000D0441 movq mm0, [ecx]
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000D0444 movq mm1, [ecx+0x08]
    { uint32_t ea = (uint32_t)(c.ebx); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D0448 movq [ebx], mm0
    c.ecx = c.ecx + c.edx;  // 000D044B add ecx, edx
    { uint32_t ea = (uint32_t)(c.ebx + 0x8u); kernel::G<uint64_t>(ea) = c.mm[1]; }  // 000D044D movq [ebx+0x08], mm1
    c.ebx = c.ebx + c.edx;  // 000D0451 add ebx, edx
    c.esi = c.esi - 1u;  // 000D0453 dec esi
    if (c.esi != 0) goto loc_000D0441;  // 000D0454 jnz 0x000D0441
    c.esi = Pop(c);  // 000D0456 pop esi
    c.ebx = Pop(c);  // 000D0457 pop ebx
    c.ebp = Pop(c);  // 000D0458 pop ebp
    return Ret(c);  // 000D0459 ret
}

// Mc_000D0460 (000D0460)
// the cdecl wrapper of each: ecx the source past the last row, edx the stride, the MMX registers as the game's code
// leaves them
void Mc_000D0460(X86Context& c) {
    Push(c, c.ebp);  // 000D0460 push ebp
    c.ebp = c.esp;  // 000D0461 mov ebp, esp
    Push(c, c.ebx);  // 000D0463 push ebx
    Push(c, c.esi);  // 000D0464 push esi
    c.esi = R32(c.ebp + 0x14u);  // 000D0465 mov esi, [ebp+0x14]
    c.ebx = R32(c.ebp + 0x8u);  // 000D0468 mov ebx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0xCu);  // 000D046B mov ecx, [ebp+0x0C]
    c.edx = R32(c.ebp + 0x10u);  // 000D046E mov edx, [ebp+0x10]
loc_000D0471:
    { uint32_t ea = (uint32_t)(c.ecx); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000D0471 movq mm0, [ecx]
    c.ecx = c.ecx + c.edx;  // 000D0474 add ecx, edx
    { uint32_t ea = (uint32_t)(c.ebx); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D0476 movq [ebx], mm0
    c.ebx = c.ebx + c.edx;  // 000D0479 add ebx, edx
    c.esi = c.esi - 1u;  // 000D047B dec esi
    if (c.esi != 0) goto loc_000D0471;  // 000D047C jnz 0x000D0471
    c.esi = Pop(c);  // 000D047E pop esi
    c.ebx = Pop(c);  // 000D047F pop ebx
    c.ebp = Pop(c);  // 000D0480 pop ebp
    return Ret(c);  // 000D0481 ret
}

// Mc_000D0490 (000D0490)
// the cdecl wrapper of each: ecx the source past the last row, edx the stride, the MMX registers as the game's code
// leaves them
void Mc_000D0490(X86Context& c) {
    Push(c, c.ebp);  // 000D0490 push ebp
    c.ebp = c.esp;  // 000D0491 mov ebp, esp
    Push(c, c.ebx);  // 000D0493 push ebx
    Push(c, c.esi);  // 000D0494 push esi
    c.esi = R32(c.ebp + 0x14u);  // 000D0495 mov esi, [ebp+0x14]
    c.ebx = R32(c.ebp + 0x8u);  // 000D0498 mov ebx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0xCu);  // 000D049B mov ecx, [ebp+0x0C]
    c.edx = R32(c.ebp + 0x10u);  // 000D049E mov edx, [ebp+0x10]
loc_000D04A1:
    { uint32_t ea = (uint32_t)(c.ecx); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000D04A1 movq mm0, [ecx]
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000D04A4 movq mm1, [ecx+0x08]
    PavgB(c.mm[0], kernel::G<uint64_t>(c.ecx + 0x01u));  // pavgb mm0, [ecx+0x01]
    PavgB(c.mm[1], kernel::G<uint64_t>(c.ecx + 0x09u));  // pavgb mm1, [ecx+0x09]
    PavgB(c.mm[0], kernel::G<uint64_t>(c.ebx));  // pavgb mm0, [ebx]
    PavgB(c.mm[1], kernel::G<uint64_t>(c.ebx + 0x08u));  // pavgb mm1, [ebx+0x08]
    { uint32_t ea = (uint32_t)(c.ebx); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D04B7 movq [ebx], mm0
    c.ecx = c.ecx + c.edx;  // 000D04BA add ecx, edx
    { uint32_t ea = (uint32_t)(c.ebx + 0x8u); kernel::G<uint64_t>(ea) = c.mm[1]; }  // 000D04BC movq [ebx+0x08], mm1
    c.ebx = c.ebx + c.edx;  // 000D04C0 add ebx, edx
    c.esi = c.esi - 1u;  // 000D04C2 dec esi
    if (c.esi != 0) goto loc_000D04A1;  // 000D04C3 jnz 0x000D04A1
    c.esi = Pop(c);  // 000D04C5 pop esi
    c.ebx = Pop(c);  // 000D04C6 pop ebx
    c.ebp = Pop(c);  // 000D04C7 pop ebp
    return Ret(c);  // 000D04C8 ret
}

// Mc_000D04D0 (000D04D0)
// the cdecl wrapper of each: ecx the source past the last row, edx the stride, the MMX registers as the game's code
// leaves them
void Mc_000D04D0(X86Context& c) {
    Push(c, c.ebp);  // 000D04D0 push ebp
    c.ebp = c.esp;  // 000D04D1 mov ebp, esp
    Push(c, c.ebx);  // 000D04D3 push ebx
    Push(c, c.esi);  // 000D04D4 push esi
    c.esi = R32(c.ebp + 0x14u);  // 000D04D5 mov esi, [ebp+0x14]
    c.ebx = R32(c.ebp + 0x8u);  // 000D04D8 mov ebx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0xCu);  // 000D04DB mov ecx, [ebp+0x0C]
    c.edx = R32(c.ebp + 0x10u);  // 000D04DE mov edx, [ebp+0x10]
loc_000D04E1:
    { uint32_t ea = (uint32_t)(c.ecx); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000D04E1 movq mm0, [ecx]
    PavgB(c.mm[0], kernel::G<uint64_t>(c.ecx + 0x01u));  // pavgb mm0, [ecx+0x01]
    PavgB(c.mm[0], kernel::G<uint64_t>(c.ebx));  // pavgb mm0, [ebx]
    c.ecx = c.ecx + c.edx;  // 000D04EB add ecx, edx
    { uint32_t ea = (uint32_t)(c.ebx); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D04ED movq [ebx], mm0
    c.ebx = c.ebx + c.edx;  // 000D04F0 add ebx, edx
    c.esi = c.esi - 1u;  // 000D04F2 dec esi
    if (c.esi != 0) goto loc_000D04E1;  // 000D04F3 jnz 0x000D04E1
    c.esi = Pop(c);  // 000D04F5 pop esi
    c.ebx = Pop(c);  // 000D04F6 pop ebx
    c.ebp = Pop(c);  // 000D04F7 pop ebp
    return Ret(c);  // 000D04F8 ret
}

// Mc_000D0500 (000D0500)
// the cdecl wrapper of each: ecx the source past the last row, edx the stride, the MMX registers as the game's code
// leaves them
void Mc_000D0500(X86Context& c) {
    Push(c, c.ebp);  // 000D0500 push ebp
    c.ebp = c.esp;  // 000D0501 mov ebp, esp
    Push(c, c.ebx);  // 000D0503 push ebx
    Push(c, c.esi);  // 000D0504 push esi
    c.esi = R32(c.ebp + 0x14u);  // 000D0505 mov esi, [ebp+0x14]
    c.ebx = R32(c.ebp + 0x8u);  // 000D0508 mov ebx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0xCu);  // 000D050B mov ecx, [ebp+0x0C]
    c.edx = R32(c.ebp + 0x10u);  // 000D050E mov edx, [ebp+0x10]
loc_000D0511:
    { uint32_t ea = (uint32_t)(c.ecx); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000D0511 movq mm0, [ecx]
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); c.mm[1] = kernel::G<uint64_t>(ea); }  // 000D0514 movq mm1, [ecx+0x08]
    PavgB(c.mm[0], kernel::G<uint64_t>(c.ecx + 0x01u));  // pavgb mm0, [ecx+0x01]
    PavgB(c.mm[1], kernel::G<uint64_t>(c.ecx + 0x09u));  // pavgb mm1, [ecx+0x09]
    { uint32_t ea = (uint32_t)(c.ebx); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D0520 movq [ebx], mm0
    c.ecx = c.ecx + c.edx;  // 000D0523 add ecx, edx
    { uint32_t ea = (uint32_t)(c.ebx + 0x8u); kernel::G<uint64_t>(ea) = c.mm[1]; }  // 000D0525 movq [ebx+0x08], mm1
    c.ebx = c.ebx + c.edx;  // 000D0529 add ebx, edx
    c.esi = c.esi - 1u;  // 000D052B dec esi
    if (c.esi != 0) goto loc_000D0511;  // 000D052C jnz 0x000D0511
    c.esi = Pop(c);  // 000D052E pop esi
    c.ebx = Pop(c);  // 000D052F pop ebx
    c.ebp = Pop(c);  // 000D0530 pop ebp
    return Ret(c);  // 000D0531 ret
}

// Mc_000D0540 (000D0540)
// the cdecl wrapper of each: ecx the source past the last row, edx the stride, the MMX registers as the game's code
// leaves them
void Mc_000D0540(X86Context& c) {
    Push(c, c.ebp);  // 000D0540 push ebp
    c.ebp = c.esp;  // 000D0541 mov ebp, esp
    Push(c, c.ebx);  // 000D0543 push ebx
    Push(c, c.esi);  // 000D0544 push esi
    c.esi = R32(c.ebp + 0x14u);  // 000D0545 mov esi, [ebp+0x14]
    c.ebx = R32(c.ebp + 0x8u);  // 000D0548 mov ebx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0xCu);  // 000D054B mov ecx, [ebp+0x0C]
    c.edx = R32(c.ebp + 0x10u);  // 000D054E mov edx, [ebp+0x10]
loc_000D0551:
    { uint32_t ea = (uint32_t)(c.ecx); c.mm[0] = kernel::G<uint64_t>(ea); }  // 000D0551 movq mm0, [ecx]
    PavgB(c.mm[0], kernel::G<uint64_t>(c.ecx + 0x01u));  // pavgb mm0, [ecx+0x01]
    c.ecx = c.ecx + c.edx;  // 000D0558 add ecx, edx
    { uint32_t ea = (uint32_t)(c.ebx); kernel::G<uint64_t>(ea) = c.mm[0]; }  // 000D055A movq [ebx], mm0
    c.ebx = c.ebx + c.edx;  // 000D055D add ebx, edx
    c.esi = c.esi - 1u;  // 000D055F dec esi
    if (c.esi != 0) goto loc_000D0551;  // 000D0560 jnz 0x000D0551
    c.esi = Pop(c);  // 000D0562 pop esi
    c.ebx = Pop(c);  // 000D0563 pop ebx
    c.ebp = Pop(c);  // 000D0564 pop ebp
    return Ret(c);  // 000D0565 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000CB9B0) { decomp::exact::MovieFile_ReadDone(ctx); }
DECOMP_FUNC(000CBF60) { decomp::exact::MovieVid_ReadCoeffs(ctx); }
DECOMP_FUNC(000CC250) { decomp::exact::MovieVid_ReadCoeffs_000CC250(ctx); }
DECOMP_FUNC(000CC510) { decomp::exact::MovieVid_ReadCoeffs_000CC510(ctx); }
DECOMP_FUNC(000CC840) { decomp::exact::MovieVid_PredictFrameMotion(ctx); }
DECOMP_FUNC(000CCA70) { decomp::exact::MovieVid_PredictFieldMotion(ctx); }
DECOMP_FUNC(000CCEF0) { decomp::exact::MovieVid_PredictDualPrime(ctx); }
DECOMP_FUNC(000CD4F0) { decomp::exact::MovieVid_PredictLastMotion(ctx); }
DECOMP_FUNC(000CD630) { decomp::exact::MovieVid_PredictZeroMotion(ctx); }
DECOMP_FUNC(000CD6E0) { decomp::exact::MovieVid_DecodeMacroblocks(ctx); }
DECOMP_FUNC(000CE7D0) { decomp::exact::MovieVid_BuildQuantTables(ctx); }
DECOMP_FUNC(000CE850) { decomp::exact::MovieVid_ReadMacroblockType(ctx); }
DECOMP_FUNC(000CEB80) { decomp::exact::MovieVid_ReadCodedBlockPattern(ctx); }
DECOMP_FUNC(000CEC20) { decomp::exact::MovieVid_ReadDCDiff(ctx); }
DECOMP_FUNC(000CED80) { decomp::exact::MovieVid_ReadDCDiff_000CED80(ctx); }
DECOMP_FUNC(000CEEF0) { decomp::exact::MovieVid_DecodeIntraBlock(ctx); }
DECOMP_FUNC(000CF8C0) { decomp::exact::LoadMm(ctx); }
DECOMP_FUNC(000CF950) { decomp::exact::LoadMm_000CF950(ctx); }
DECOMP_FUNC(000CFA70) { decomp::exact::LoadMm_000CFA70(ctx); }
DECOMP_FUNC(000D02C0) { decomp::exact::MovieVid_IdctPutBlock(ctx); }
DECOMP_FUNC(000D03C0) { decomp::exact::Mc(ctx); }
DECOMP_FUNC(000D0400) { decomp::exact::Mc_000D0400(ctx); }
DECOMP_FUNC(000D0430) { decomp::exact::Mc_000D0430(ctx); }
DECOMP_FUNC(000D0460) { decomp::exact::Mc_000D0460(ctx); }
DECOMP_FUNC(000D0490) { decomp::exact::Mc_000D0490(ctx); }
DECOMP_FUNC(000D04D0) { decomp::exact::Mc_000D04D0(ctx); }
DECOMP_FUNC(000D0500) { decomp::exact::Mc_000D0500(ctx); }
DECOMP_FUNC(000D0540) { decomp::exact::Mc_000D0540(ctx); }
