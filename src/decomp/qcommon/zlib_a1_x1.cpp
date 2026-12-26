// qcommon/zlib: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// uncompress (00057CF0)
// zlib's uncompress(dest, destLen, source, sourceLen): the source inflated in one go through a stream kept on the
// game's stack (at e-0x38, e the stack pointer at entry); Z_BUF_ERROR when the output ran out before the end
void uncompress(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x38u;  // 00057CF0 sub esp, 0x38
    c.ecx = R32(c.esp + 0x48u);  // 00057CF3 mov ecx, [esp+0x48]
    c.eax = R32(c.esp + 0x44u);  // 00057CF7 mov eax, [esp+0x44]
    c.edx = R32(c.esp + 0x3Cu);  // 00057CFB mov edx, [esp+0x3C]
    Push(c, c.edi);  // 00057CFF push edi
    c.edi = R32(c.esp + 0x44u);  // 00057D00 mov edi, [esp+0x44]
    Push(c, 0x38u);  // 00057D04 push 0x38
    W32(c.esp + 0xCu, c.ecx);  // 00057D06 mov [esp+0x0C], ecx
    W32(c.esp + 0x8u, c.eax);  // 00057D0A mov [esp+0x08], eax
    c.eax = R32(c.edi);  // 00057D0E mov eax, [edi]
    c.ecx = c.esp + 0x8u;  // 00057D10 lea ecx, [esp+0x08]
    Push(c, 0x7BADDCu);  // 00057D14 push 0x7BADDC
    Push(c, c.ecx);  // 00057D19 push ecx
    W32(c.esp + 0x1Cu, c.edx);  // 00057D1A mov [esp+0x1C], edx
    W32(c.esp + 0x20u, c.eax);  // 00057D1E mov [esp+0x20], eax
    W32(c.esp + 0x30u, 0x0u);  // 00057D22 mov dword ptr [esp+0x30], 0x00
    W32(c.esp + 0x34u, 0x0u);  // 00057D2A mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x00058000, 0x00057D37);  // 00057D32 call 0x00058000
    c.esp = c.esp + 0xCu;  // 00057D37 add esp, 0x0C
    if (c.eax != 0) goto loc_00057D87;  // 00057D3C jnz 0x00057D87
    Push(c, c.esi);  // 00057D3E push esi
    c.edx = c.esp + 0x8u;  // 00057D3F lea edx, [esp+0x08]
    Push(c, 0x4u);  // 00057D43 push 0x04
    Push(c, c.edx);  // 00057D45 push edx
    CallAt(c, 0x00058020, 0x00057D4B);  // 00057D46 call 0x00058020
    c.esi = c.eax;  // 00057D4B mov esi, eax
    c.esp = c.esp + 0x8u;  // 00057D4D add esp, 0x08
    if (c.esi != 0x1u) {  // 00057D53 jz 0x00057D73
        c.eax = c.esp + 0x8u;  // 00057D55 lea eax, [esp+0x08]
        Push(c, c.eax);  // 00057D59 push eax
        CallAt(c, 0x00057EB0, 0x00057D5F);  // 00057D5A call 0x00057EB0
        c.esp = c.esp + 0x4u;  // 00057D5F add esp, 0x04
        ua = c.esi;
        c.eax = 0xFFFFFFFBu;  // 00057D64 mov eax, 0xFFFFFFFB
        if (ua == 0) goto loc_00057D86;  // 00057D69 jz 0x00057D86
        c.eax = c.esi;  // 00057D6B mov eax, esi
        c.esi = Pop(c);  // 00057D6D pop esi
        c.edi = Pop(c);  // 00057D6E pop edi
        c.esp = c.esp + 0x38u;  // 00057D6F add esp, 0x38
        return Ret(c);  // 00057D72 ret
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 00057D73 mov ecx, [esp+0x1C]
    c.edx = c.esp + 0x8u;  // 00057D77 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00057D7B push edx
    W32(c.edi, c.ecx);  // 00057D7C mov [edi], ecx
    CallAt(c, 0x00057EB0, 0x00057D83);  // 00057D7E call 0x00057EB0
    c.esp = c.esp + 0x4u;  // 00057D83 add esp, 0x04
loc_00057D86:
    c.esi = Pop(c);  // 00057D86 pop esi
loc_00057D87:
    c.edi = Pop(c);  // 00057D87 pop edi
    c.esp = c.esp + 0x38u;  // 00057D88 add esp, 0x38
    return Ret(c);  // 00057D8B ret
}

// compress2 (00057D90)
// zlib's compress2(dest, destLen, source, sourceLen, level): the source deflated in one go at the level, the stream on
// the game's stack (e-0x38) as for uncompress
void compress2(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x38u;  // 00057D90 sub esp, 0x38
    c.ecx = R32(c.esp + 0x48u);  // 00057D93 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x3Cu);  // 00057D97 mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x44u);  // 00057D9B mov eax, [esp+0x44]
    Push(c, c.ebx);  // 00057D9F push ebx
    c.ebx = R32(c.esp + 0x44u);  // 00057DA0 mov ebx, [esp+0x44]
    Push(c, 0x38u);  // 00057DA4 push 0x38
    W32(c.esp + 0xCu, c.ecx);  // 00057DA6 mov [esp+0x0C], ecx
    c.ecx = R32(c.esp + 0x54u);  // 00057DAA mov ecx, [esp+0x54]
    Push(c, 0x7BADDCu);  // 00057DAE push 0x7BADDC
    W32(c.esp + 0x18u, c.edx);  // 00057DB3 mov [esp+0x18], edx
    W32(c.esp + 0xCu, c.eax);  // 00057DB7 mov [esp+0x0C], eax
    c.eax = R32(c.ebx);  // 00057DBB mov eax, [ebx]
    Push(c, c.ecx);  // 00057DBD push ecx
    c.edx = c.esp + 0x10u;  // 00057DBE lea edx, [esp+0x10]
    Push(c, c.edx);  // 00057DC2 push edx
    W32(c.esp + 0x24u, c.eax);  // 00057DC3 mov [esp+0x24], eax
    W32(c.esp + 0x34u, 0x0u);  // 00057DC7 mov dword ptr [esp+0x34], 0x00
    W32(c.esp + 0x38u, 0x0u);  // 00057DCF mov dword ptr [esp+0x38], 0x00
    W32(c.esp + 0x3Cu, 0x0u);  // 00057DD7 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, 0x00059FE0, 0x00057DE4);  // 00057DDF call 0x00059FE0
    c.esp = c.esp + 0x10u;  // 00057DE4 add esp, 0x10
    if (c.eax != 0) goto loc_00057E34;  // 00057DE9 jnz 0x00057E34
    Push(c, c.esi);  // 00057DEB push esi
    c.eax = c.esp + 0x8u;  // 00057DEC lea eax, [esp+0x08]
    Push(c, 0x4u);  // 00057DF0 push 0x04
    Push(c, c.eax);  // 00057DF2 push eax
    CallAt(c, 0x00058880, 0x00057DF8);  // 00057DF3 call 0x00058880
    c.esi = c.eax;  // 00057DF8 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00057DFA add esp, 0x08
    if (c.esi != 0x1u) {  // 00057E00 jz 0x00057E20
        c.ecx = c.esp + 0x8u;  // 00057E02 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00057E06 push ecx
        CallAt(c, 0x00058B10, 0x00057E0C);  // 00057E07 call 0x00058B10
        c.esp = c.esp + 0x4u;  // 00057E0C add esp, 0x04
        ua = c.esi;
        c.eax = 0xFFFFFFFBu;  // 00057E11 mov eax, 0xFFFFFFFB
        if (ua == 0) goto loc_00057E33;  // 00057E16 jz 0x00057E33
        c.eax = c.esi;  // 00057E18 mov eax, esi
        c.esi = Pop(c);  // 00057E1A pop esi
        c.ebx = Pop(c);  // 00057E1B pop ebx
        c.esp = c.esp + 0x38u;  // 00057E1C add esp, 0x38
        return Ret(c);  // 00057E1F ret
    }
    c.edx = R32(c.esp + 0x1Cu);  // 00057E20 mov edx, [esp+0x1C]
    c.eax = c.esp + 0x8u;  // 00057E24 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00057E28 push eax
    W32(c.ebx, c.edx);  // 00057E29 mov [ebx], edx
    CallAt(c, 0x00058B10, 0x00057E30);  // 00057E2B call 0x00058B10
    c.esp = c.esp + 0x4u;  // 00057E30 add esp, 0x04
loc_00057E33:
    c.esi = Pop(c);  // 00057E33 pop esi
loc_00057E34:
    c.ebx = Pop(c);  // 00057E34 pop ebx
    c.esp = c.esp + 0x38u;  // 00057E35 add esp, 0x38
    return Ret(c);  // 00057E38 ret
}

// inflateReset (00057E60)
// inflateReset(z): the stream's counts and message cleared, the state back to METHOD (BLOCKS without a zlib header),
// its blocks reset. Z_STREAM_ERROR without a stream or state
void inflateReset(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00057E60 mov eax, [esp+0x04]
    c.edx = 0u;  // 00057E64 xor edx, edx
    if (c.eax == c.edx) goto loc_00057E9C;  // 00057E68 jz 0x00057E9C
    c.ecx = R32(c.eax + 0x1Cu);  // 00057E6A mov ecx, [eax+0x1C]
    if (c.ecx == c.edx) goto loc_00057E9C;  // 00057E6F jz 0x00057E9C
    Push(c, c.esi);  // 00057E71 push esi
    W32(c.eax + 0x14u, c.edx);  // 00057E72 mov [eax+0x14], edx
    W32(c.eax + 0x8u, c.edx);  // 00057E75 mov [eax+0x08], edx
    W32(c.eax + 0x18u, c.edx);  // 00057E78 mov [eax+0x18], edx
    c.esi = R32(c.ecx + 0xCu);  // 00057E7B mov esi, [ecx+0x0C]
    c.esi = 0u - c.esi;  // 00057E7E neg esi
    c.esi = (c.esi != 0) ? 0xFFFFFFFFu : 0u;  // 00057E80 sbb esi, esi
    Push(c, c.edx);  // 00057E82 push edx
    c.esi = c.esi & 0x7u;  // 00057E83 and esi, 0x07
    W32(c.ecx, c.esi);  // 00057E86 mov [ecx], esi
    Push(c, c.eax);  // 00057E88 push eax
    c.eax = R32(c.eax + 0x1Cu);  // 00057E89 mov eax, [eax+0x1C]
    c.ecx = R32(c.eax + 0x14u);  // 00057E8C mov ecx, [eax+0x14]
    Push(c, c.ecx);  // 00057E8F push ecx
    CallAt(c, 0x0005A010, 0x00057E95);  // 00057E90 call 0x0005A010
    c.esp = c.esp + 0xCu;  // 00057E95 add esp, 0x0C
    c.eax = 0u;  // 00057E98 xor eax, eax
    c.esi = Pop(c);  // 00057E9A pop esi
    return Ret(c);  // 00057E9B ret
loc_00057E9C:
    c.eax = 0xFFFFFFFEu;  // 00057E9C mov eax, 0xFFFFFFFE
    return Ret(c);  // 00057EA1 ret
}

// inflateEnd (00057EB0)
// inflateEnd(z): the blocks state freed (inflate_blocks_free 0x5acc0), then the state, and the stream left without
// one. Z_STREAM_ERROR without a stream, state or zfree
void inflateEnd(X86Context& c) {
    Push(c, c.esi);  // 00057EB0 push esi
    c.esi = R32(c.esp + 0x8u);  // 00057EB1 mov esi, [esp+0x08]
    if (c.esi == 0) goto loc_00057EF1;  // 00057EB7 jz 0x00057EF1
    c.eax = R32(c.esi + 0x1Cu);  // 00057EB9 mov eax, [esi+0x1C]
    if (c.eax == 0) goto loc_00057EF1;  // 00057EBE jz 0x00057EF1
    c.ecx = R32(c.esi + 0x24u);  // 00057EC0 mov ecx, [esi+0x24]
    if (c.ecx == 0) goto loc_00057EF1;  // 00057EC5 jz 0x00057EF1
    c.eax = R32(c.eax + 0x14u);  // 00057EC7 mov eax, [eax+0x14]
    if (c.eax != 0) {  // 00057ECC jz 0x00057ED8
        Push(c, c.esi);  // 00057ECE push esi
        Push(c, c.eax);  // 00057ECF push eax
        CallAt(c, 0x0005ACC0, 0x00057ED5);  // 00057ED0 call 0x0005ACC0
        c.esp = c.esp + 0x8u;  // 00057ED5 add esp, 0x08
    }
    c.eax = R32(c.esi + 0x1Cu);  // 00057ED8 mov eax, [esi+0x1C]
    c.ecx = R32(c.esi + 0x28u);  // 00057EDB mov ecx, [esi+0x28]
    Push(c, c.eax);  // 00057EDE push eax
    Push(c, c.ecx);  // 00057EDF push ecx
    CallAt(c, R32(c.esi + 0x24u), 0x00057EE3);  // 00057EE0 call [esi+0x24]
    c.esp = c.esp + 0x8u;  // 00057EE3 add esp, 0x08
    W32(c.esi + 0x1Cu, 0x0u);  // 00057EE6 mov dword ptr [esi+0x1C], 0x00
    c.eax = 0u;  // 00057EED xor eax, eax
    c.esi = Pop(c);  // 00057EEF pop esi
    return Ret(c);  // 00057EF0 ret
loc_00057EF1:
    c.eax = 0xFFFFFFFEu;  // 00057EF1 mov eax, 0xFFFFFFFE
    c.esi = Pop(c);  // 00057EF6 pop esi
    return Ret(c);  // 00057EF7 ret
}

// inflateInit2_ (00057F00)
// zlib's inflateInit2_(z, w, version, stream_size): the default allocator (zcalloc, zcfree) when the stream has none,
// a state (0x18 bytes: +0x0C nowrap, +0x10 wbits, +0x14 blocks) with a blocks state for a window of 1 << w (a
// negative w: no zlib header or adler check), then reset. Z_VERSION_ERROR for another version or stream size,
// Z_STREAM_ERROR without a stream or for w outside 8..15, Z_MEM_ERROR without memory
void inflateInit2_(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0xCu);  // 00057F00 mov eax, [esp+0x0C]
    Push(c, c.edi);  // 00057F04 push edi
    c.edi = 0u;  // 00057F05 xor edi, edi
    if (c.eax == c.edi) goto loc_00057FF3;  // 00057F09 jz 0x00057FF3
    if (uint32_t(R8(c.eax)) != 0x31u) goto loc_00057FF3;  // 00057F12 jnz 0x00057FF3
    if (R32(c.esp + 0x14u) != 0x38u) goto loc_00057FF3;  // 00057F1D jnz 0x00057FF3
    Push(c, c.esi);  // 00057F23 push esi
    c.esi = R32(c.esp + 0xCu);  // 00057F24 mov esi, [esp+0x0C]
    if (c.esi == c.edi) goto loc_00057FEB;  // 00057F2A jz 0x00057FEB
    ua = R32(c.esi + 0x20u); ub = c.edi;
    W32(c.esi + 0x18u, c.edi);  // 00057F33 mov [esi+0x18], edi
    if (ua == ub) {  // 00057F36 jnz 0x00057F42
        W32(c.esi + 0x20u, 0x5AF00u);  // 00057F38 mov dword ptr [esi+0x20], 0x5AF00
        W32(c.esi + 0x28u, c.edi);  // 00057F3F mov [esi+0x28], edi
    }
    if (R32(c.esi + 0x24u) == c.edi) {  // 00057F45 jnz 0x00057F4E
        W32(c.esi + 0x24u, 0x5AF20u);  // 00057F47 mov dword ptr [esi+0x24], 0x5AF20
    }
    c.eax = R32(c.esi + 0x28u);  // 00057F4E mov eax, [esi+0x28]
    Push(c, 0x18u);  // 00057F51 push 0x18
    Push(c, 0x1u);  // 00057F53 push 0x01
    Push(c, c.eax);  // 00057F55 push eax
    CallAt(c, R32(c.esi + 0x20u), 0x00057F59);  // 00057F56 call [esi+0x20]
    c.esp = c.esp + 0xCu;  // 00057F59 add esp, 0x0C
    ua = c.eax; ub = c.edi;
    W32(c.esi + 0x1Cu, c.eax);  // 00057F5E mov [esi+0x1C], eax
    if (ua != ub) {  // 00057F61 jz 0x00057FCD
        W32(c.eax + 0x14u, c.edi);  // 00057F63 mov [eax+0x14], edi
        c.ecx = R32(c.esi + 0x1Cu);  // 00057F66 mov ecx, [esi+0x1C]
        W32(c.ecx + 0xCu, c.edi);  // 00057F69 mov [ecx+0x0C], edi
        c.ecx = R32(c.esp + 0x10u);  // 00057F6C mov ecx, [esp+0x10]
        if (int32_t(c.ecx) < int32_t(c.edi)) {  // 00057F72 jnl 0x00057F80
            c.edx = R32(c.esi + 0x1Cu);  // 00057F74 mov edx, [esi+0x1C]
            c.ecx = 0u - c.ecx;  // 00057F77 neg ecx
            W32(c.edx + 0xCu, 0x1u);  // 00057F79 mov dword ptr [edx+0x0C], 0x01
        }
        if (int32_t(c.ecx) < int32_t(0x8u)) goto loc_00057FE2;  // 00057F83 jl 0x00057FE2
        if (int32_t(c.ecx) > int32_t(0xFu)) goto loc_00057FE2;  // 00057F88 jnle 0x00057FE2
        c.eax = R32(c.esi + 0x1Cu);  // 00057F8A mov eax, [esi+0x1C]
        W32(c.eax + 0x10u, c.ecx);  // 00057F8D mov [eax+0x10], ecx
        c.eax = R32(c.esi + 0x1Cu);  // 00057F90 mov eax, [esi+0x1C]
        c.edx = 0x1u;  // 00057F93 mov edx, 0x01
        c.edx = c.edx << (c.ecx & 31);  // 00057F98 shl edx, cl
        c.ecx = 0u;  // 00057F9A xor ecx, ecx
        Push(c, c.edx);  // 00057F9C push edx
        SetLow8(c.ecx, (R32(c.eax + 0xCu) != c.edi) ? 1u : 0u);  // 00057FA0 setnz cl
        c.ecx = c.ecx - 1u;  // 00057FA3 dec ecx
        c.ecx = c.ecx & 0x5ADA0u;  // 00057FA4 and ecx, 0x5ADA0
        Push(c, c.ecx);  // 00057FAA push ecx
        Push(c, c.esi);  // 00057FAB push esi
        CallAt(c, 0x0005A090, 0x00057FB1);  // 00057FAC call 0x0005A090
        c.edx = R32(c.esi + 0x1Cu);  // 00057FB1 mov edx, [esi+0x1C]
        W32(c.edx + 0x14u, c.eax);  // 00057FB4 mov [edx+0x14], eax
        c.eax = R32(c.esi + 0x1Cu);  // 00057FB7 mov eax, [esi+0x1C]
        c.ecx = R32(c.eax + 0x14u);  // 00057FBA mov ecx, [eax+0x14]
        c.esp = c.esp + 0xCu;  // 00057FBD add esp, 0x0C
        ua = c.ecx; ub = c.edi;
        Push(c, c.esi);  // 00057FC2 push esi
        if (ua != ub) goto loc_00057FD5;  // 00057FC3 jnz 0x00057FD5
        CallAt(c, 0x00057EB0, 0x00057FCA);  // 00057FC5 call 0x00057EB0
        c.esp = c.esp + 0x4u;  // 00057FCA add esp, 0x04
    }
    c.esi = Pop(c);  // 00057FCD pop esi
    c.eax = 0xFFFFFFFCu;  // 00057FCE mov eax, 0xFFFFFFFC
    c.edi = Pop(c);  // 00057FD3 pop edi
    return Ret(c);  // 00057FD4 ret
loc_00057FD5:
    CallAt(c, 0x00057E60, 0x00057FDA);  // 00057FD5 call 0x00057E60
    c.esp = c.esp + 0x4u;  // 00057FDA add esp, 0x04
    c.esi = Pop(c);  // 00057FDD pop esi
    c.eax = 0u;  // 00057FDE xor eax, eax
    c.edi = Pop(c);  // 00057FE0 pop edi
    return Ret(c);  // 00057FE1 ret
loc_00057FE2:
    Push(c, c.esi);  // 00057FE2 push esi
    CallAt(c, 0x00057EB0, 0x00057FE8);  // 00057FE3 call 0x00057EB0
    c.esp = c.esp + 0x4u;  // 00057FE8 add esp, 0x04
loc_00057FEB:
    c.esi = Pop(c);  // 00057FEB pop esi
    c.eax = 0xFFFFFFFEu;  // 00057FEC mov eax, 0xFFFFFFFE
    c.edi = Pop(c);  // 00057FF1 pop edi
    return Ret(c);  // 00057FF2 ret
loc_00057FF3:
    c.eax = 0xFFFFFFFAu;  // 00057FF3 mov eax, 0xFFFFFFFA
    c.edi = Pop(c);  // 00057FF8 pop edi
    return Ret(c);  // 00057FF9 ret
}

// Func_00058000 (00058000)
// inflateInit_: (strm, version, stream_size): inflateInit2_ with a 15-bit window
void Func_00058000(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 00058000 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 00058004 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 00058008 mov edx, [esp+0x04]
    Push(c, c.eax);  // 0005800C push eax
    Push(c, c.ecx);  // 0005800D push ecx
    Push(c, 0xFu);  // 0005800E push 0x0F
    Push(c, c.edx);  // 00058010 push edx
    CallAt(c, 0x00057F00, 0x00058016);  // 00058011 call 0x00057F00
    c.esp = c.esp + 0x10u;  // 00058016 add esp, 0x10
    return Ret(c);  // 00058019 ret
}

// crc32 (000585C0)
// zlib's crc32: the CRC-32 of len bytes at buf continued from crc; 0 without a buffer
void crc32(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x8u);  // 000585C0 mov ecx, [esp+0x08]
    if (c.ecx == 0) {  // 000585C6 jnz 0x000585CB
        c.eax = 0u;  // 000585C8 xor eax, eax
        return Ret(c);  // 000585CA ret
    }
    Push(c, c.ebp);  // 000585CB push ebp
    Push(c, c.esi);  // 000585CC push esi
    c.esi = R32(c.esp + 0xCu);  // 000585CD mov esi, [esp+0x0C]
    Push(c, c.edi);  // 000585D1 push edi
    c.edi = R32(c.esp + 0x18u);  // 000585D2 mov edi, [esp+0x18]
    c.esi = ~c.esi;  // 000585D9 not esi
    if (c.edi < 0x8u) goto loc_000586C3;  // 000585DB jb 0x000586C3
    c.ebp = c.edi;  // 000585E1 mov ebp, edi
    c.ebp = c.ebp >> 3u;  // 000585E3 shr ebp, 0x03
loc_000585E6:
    c.edx = 0u;  // 000585E6 xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 000585E8 mov dl, byte ptr [ecx]
    c.eax = c.esi;  // 000585EA mov eax, esi
    c.eax = c.eax >> 8u;  // 000585EC shr eax, 0x08
    c.edi = c.edi - 0x8u;  // 000585EF sub edi, 0x08
    c.edx = c.edx ^ c.esi;  // 000585F2 xor edx, esi
    c.edx = c.edx & 0xFFu;  // 000585F4 and edx, 0xFF
    c.esi = R32(c.edx * 4 + 0x7BAE58u);  // 000585FA mov esi, [edx*4+0x7BAE58]
    c.edx = 0u;  // 00058601 xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x1u)));  // 00058603 mov dl, byte ptr [ecx+0x01]
    c.eax = c.eax ^ c.esi;  // 00058606 xor eax, esi
    c.ecx = c.ecx + 1u;  // 00058608 inc ecx
    c.edx = c.edx ^ c.eax;  // 00058609 xor edx, eax
    c.edx = c.edx & 0xFFu;  // 0005860B and edx, 0xFF
    c.esi = R32(c.edx * 4 + 0x7BAE58u);  // 00058611 mov esi, [edx*4+0x7BAE58]
    c.edx = 0u;  // 00058618 xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x1u)));  // 0005861A mov dl, byte ptr [ecx+0x01]
    c.eax = c.eax >> 8u;  // 0005861D shr eax, 0x08
    c.eax = c.eax ^ c.esi;  // 00058620 xor eax, esi
    c.ecx = c.ecx + 1u;  // 00058622 inc ecx
    c.edx = c.edx ^ c.eax;  // 00058623 xor edx, eax
    c.edx = c.edx & 0xFFu;  // 00058625 and edx, 0xFF
    c.esi = R32(c.edx * 4 + 0x7BAE58u);  // 0005862B mov esi, [edx*4+0x7BAE58]
    c.edx = 0u;  // 00058632 xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x1u)));  // 00058634 mov dl, byte ptr [ecx+0x01]
    c.eax = c.eax >> 8u;  // 00058637 shr eax, 0x08
    c.eax = c.eax ^ c.esi;  // 0005863A xor eax, esi
    c.ecx = c.ecx + 1u;  // 0005863C inc ecx
    c.edx = c.edx ^ c.eax;  // 0005863D xor edx, eax
    c.edx = c.edx & 0xFFu;  // 0005863F and edx, 0xFF
    c.esi = R32(c.edx * 4 + 0x7BAE58u);  // 00058645 mov esi, [edx*4+0x7BAE58]
    c.edx = 0u;  // 0005864C xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x1u)));  // 0005864E mov dl, byte ptr [ecx+0x01]
    c.eax = c.eax >> 8u;  // 00058651 shr eax, 0x08
    c.eax = c.eax ^ c.esi;  // 00058654 xor eax, esi
    c.ecx = c.ecx + 1u;  // 00058656 inc ecx
    c.edx = c.edx ^ c.eax;  // 00058657 xor edx, eax
    c.edx = c.edx & 0xFFu;  // 00058659 and edx, 0xFF
    c.esi = R32(c.edx * 4 + 0x7BAE58u);  // 0005865F mov esi, [edx*4+0x7BAE58]
    c.eax = c.eax >> 8u;  // 00058666 shr eax, 0x08
    c.eax = c.eax ^ c.esi;  // 00058669 xor eax, esi
    c.edx = 0u;  // 0005866B xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x1u)));  // 0005866D mov dl, byte ptr [ecx+0x01]
    c.ecx = c.ecx + 1u;  // 00058670 inc ecx
    c.edx = c.edx ^ c.eax;  // 00058671 xor edx, eax
    c.edx = c.edx & 0xFFu;  // 00058673 and edx, 0xFF
    c.esi = R32(c.edx * 4 + 0x7BAE58u);  // 00058679 mov esi, [edx*4+0x7BAE58]
    c.eax = c.eax >> 8u;  // 00058680 shr eax, 0x08
    c.eax = c.eax ^ c.esi;  // 00058683 xor eax, esi
    c.edx = 0u;  // 00058685 xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x1u)));  // 00058687 mov dl, byte ptr [ecx+0x01]
    c.ecx = c.ecx + 1u;  // 0005868A inc ecx
    c.edx = c.edx ^ c.eax;  // 0005868B xor edx, eax
    c.edx = c.edx & 0xFFu;  // 0005868D and edx, 0xFF
    c.esi = R32(c.edx * 4 + 0x7BAE58u);  // 00058693 mov esi, [edx*4+0x7BAE58]
    c.eax = c.eax >> 8u;  // 0005869A shr eax, 0x08
    c.eax = c.eax ^ c.esi;  // 0005869D xor eax, esi
    c.edx = 0u;  // 0005869F xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x1u)));  // 000586A1 mov dl, byte ptr [ecx+0x01]
    c.ecx = c.ecx + 1u;  // 000586A4 inc ecx
    c.edx = c.edx ^ c.eax;  // 000586A5 xor edx, eax
    c.edx = c.edx & 0xFFu;  // 000586A7 and edx, 0xFF
    c.esi = R32(c.edx * 4 + 0x7BAE58u);  // 000586AD mov esi, [edx*4+0x7BAE58]
    c.eax = c.eax >> 8u;  // 000586B4 shr eax, 0x08
    c.eax = c.eax ^ c.esi;  // 000586B7 xor eax, esi
    c.ecx = c.ecx + 1u;  // 000586B9 inc ecx
    c.ebp = c.ebp - 1u;  // 000586BA dec ebp
    ua = c.ebp;
    c.esi = c.eax;  // 000586BB mov esi, eax
    if (ua != 0) goto loc_000585E6;  // 000586BD jnz 0x000585E6
loc_000586C3:
    if (c.edi == 0) goto loc_000586E2;  // 000586C5 jz 0x000586E2
loc_000586C7:
    c.eax = 0u;  // 000586C7 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 000586C9 mov al, byte ptr [ecx]
    c.eax = c.eax ^ c.esi;  // 000586CB xor eax, esi
    c.eax = c.eax & 0xFFu;  // 000586CD and eax, 0xFF
    c.ebp = R32(c.eax * 4 + 0x7BAE58u);  // 000586D2 mov ebp, [eax*4+0x7BAE58]
    c.esi = c.esi >> 8u;  // 000586D9 shr esi, 0x08
    c.esi = c.esi ^ c.ebp;  // 000586DC xor esi, ebp
    c.ecx = c.ecx + 1u;  // 000586DE inc ecx
    c.edi = c.edi - 1u;  // 000586DF dec edi
    if (c.edi != 0) goto loc_000586C7;  // 000586E0 jnz 0x000586C7
loc_000586E2:
    c.edi = Pop(c);  // 000586E2 pop edi
    c.eax = c.esi;  // 000586E3 mov eax, esi
    c.esi = Pop(c);  // 000586E5 pop esi
    c.eax = ~c.eax;  // 000586E6 not eax
    c.ebp = Pop(c);  // 000586E8 pop ebp
    return Ret(c);  // 000586E9 ret
}

// putShortMSB (000587E0)
// zlib's putShortMSB: the 16-bit value b onto the pending output, high byte first. ecx: the new pending count, edx:
// the count after the first byte
void putShortMSB(X86Context& c) {
    Push(c, c.esi);  // 000587E0 push esi
    c.esi = R32(c.eax + 0x8u);  // 000587E1 mov esi, [eax+0x08]
    c.edx = c.ecx;  // 000587E4 mov edx, ecx
    Push(c, c.edi);  // 000587E6 push edi
    c.edi = R32(c.eax + 0x14u);  // 000587E7 mov edi, [eax+0x14]
    c.edx = c.edx >> 8u;  // 000587EA shr edx, 0x08
    W8(c.esi + c.edi * 1, uint8_t((c.edx & 0xFF)));  // 000587ED mov byte ptr [esi+edi*1], dl
    c.edx = R32(c.eax + 0x14u);  // 000587F0 mov edx, [eax+0x14]
    c.esi = R32(c.eax + 0x8u);  // 000587F3 mov esi, [eax+0x08]
    c.edx = c.edx + 1u;  // 000587F6 inc edx
    W32(c.eax + 0x14u, c.edx);  // 000587F7 mov [eax+0x14], edx
    W8(c.edx + c.esi * 1, uint8_t((c.ecx & 0xFF)));  // 000587FA mov byte ptr [edx+esi*1], cl
    c.ecx = R32(c.eax + 0x14u);  // 000587FD mov ecx, [eax+0x14]
    c.ecx = c.ecx + 1u;  // 00058800 inc ecx
    c.edi = Pop(c);  // 00058801 pop edi
    W32(c.eax + 0x14u, c.ecx);  // 00058802 mov [eax+0x14], ecx
    c.esi = Pop(c);  // 00058805 pop esi
    return Ret(c);  // 00058806 ret
}

// flush_pending (00058810)
// zlib's flush_pending: as much of the pending output as fits copied to next_out (the game's rep movsd, then the
// odd bytes), the stream's counts moved on; pending_out back to the buffer's start once all is out. eax: the deflate
// state (the stream without anything to copy), ecx: the pending count left (or the buffer's start once empty, or
// avail_out), edx: the bytes copied. The stream (z_stream): +0x0C next_out, +0x10 avail_out, +0x14 total_out, +0x1C
// state; the state: +0x10 pending_out
void flush_pending(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.eax + 0x10u);  // 00058810 mov ecx, [eax+0x10]
    Push(c, c.esi);  // 00058813 push esi
    c.esi = R32(c.eax + 0x1Cu);  // 00058814 mov esi, [eax+0x1C]
    c.edx = R32(c.esi + 0x14u);  // 00058817 mov edx, [esi+0x14]
    if (c.edx > c.ecx) c.edx = c.ecx;  // 0005881C cmovnbe edx, ecx
    if (c.edx == 0) goto loc_00058871;  // 00058821 jz 0x00058871
    c.esi = R32(c.esi + 0x10u);  // 00058823 mov esi, [esi+0x10]
    Push(c, c.ebx);  // 00058826 push ebx
    Push(c, c.edi);  // 00058827 push edi
    c.edi = R32(c.eax + 0xCu);  // 00058828 mov edi, [eax+0x0C]
    c.ecx = c.edx;  // 0005882B mov ecx, edx
    c.ebx = c.ecx;  // 0005882D mov ebx, ecx
    c.ecx = c.ecx >> 2u;  // 0005882F shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 00058832 rep movsd
    c.ecx = c.ebx;  // 00058834 mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 00058836 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 00058839 rep movsb
    c.edi = R32(c.eax + 0xCu);  // 0005883B mov edi, [eax+0x0C]
    c.ecx = R32(c.eax + 0x1Cu);  // 0005883E mov ecx, [eax+0x1C]
    c.edi = c.edi + c.edx;  // 00058841 add edi, edx
    W32(c.eax + 0xCu, c.edi);  // 00058843 mov [eax+0x0C], edi
    W32(c.ecx + 0x10u, R32(c.ecx + 0x10u) + c.edx);  // 00058846 add [ecx+0x10], edx
    c.ebx = R32(c.eax + 0x14u);  // 00058849 mov ebx, [eax+0x14]
    c.edi = R32(c.eax + 0x10u);  // 0005884C mov edi, [eax+0x10]
    c.ecx = R32(c.eax + 0x1Cu);  // 0005884F mov ecx, [eax+0x1C]
    c.ebx = c.ebx + c.edx;  // 00058852 add ebx, edx
    W32(c.eax + 0x14u, c.ebx);  // 00058854 mov [eax+0x14], ebx
    c.edi = c.edi - c.edx;  // 00058857 sub edi, edx
    W32(c.eax + 0x10u, c.edi);  // 00058859 mov [eax+0x10], edi
    W32(c.ecx + 0x14u, R32(c.ecx + 0x14u) - c.edx);  // 0005885C sub [ecx+0x14], edx
    c.eax = R32(c.eax + 0x1Cu);  // 0005885F mov eax, [eax+0x1C]
    c.ecx = R32(c.eax + 0x14u);  // 00058862 mov ecx, [eax+0x14]
    ua = c.ecx;
    c.edi = Pop(c);  // 00058867 pop edi
    c.ebx = Pop(c);  // 00058868 pop ebx
    if (ua != 0) goto loc_00058871;  // 00058869 jnz 0x00058871
    c.ecx = R32(c.eax + 0x8u);  // 0005886B mov ecx, [eax+0x08]
    W32(c.eax + 0x10u, c.ecx);  // 0005886E mov [eax+0x10], ecx
loc_00058871:
    c.esi = Pop(c);  // 00058871 pop esi
    return Ret(c);  // 00058872 ret
}

// deflate (00058880)
// zlib's deflate(strm, flush): as much input compressed and output written as the buffers allow: the zlib header
// first (window size, level and dictionary flags, a multiple of 31), any pending output flushed, the level's compress
// function run (block_done followed by a sync, full or partial flush's empty block), and on Z_FINISH the adler32
// trailer. Z_STREAM_ERROR or Z_BUF_ERROR (with their messages) for a bad call. The game keeps the old flush in strm's
// argument slot (e+4)
void deflate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00058880 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00058881 mov ebx, [esp+0x08]
    ua = c.ebx;
    Push(c, c.ebp);  // 00058887 push ebp
    Push(c, c.esi);  // 00058888 push esi
    if (ua == 0) goto loc_00058B07;  // 00058889 jz 0x00058B07
    c.esi = R32(c.ebx + 0x1Cu);  // 0005888F mov esi, [ebx+0x1C]
    if (c.esi == 0) goto loc_00058B07;  // 00058894 jz 0x00058B07
    c.ebp = R32(c.esp + 0x14u);  // 0005889A mov ebp, [esp+0x14]
    if (int32_t(c.ebp) > int32_t(0x4u)) goto loc_00058B07;  // 000588A1 jnle 0x00058B07
    if (int32_t(c.ebp) < 0) goto loc_00058B07;  // 000588A9 jl 0x00058B07
    c.eax = R32(c.ebx + 0xCu);  // 000588AF mov eax, [ebx+0x0C]
    if (c.eax == 0) goto loc_00058AFF;  // 000588B4 jz 0x00058AFF
    if (R32(c.ebx) == 0x0u) {  // 000588BD jnz 0x000588CA
        c.eax = R32(c.ebx + 0x4u);  // 000588BF mov eax, [ebx+0x04]
        if (c.eax != 0) goto loc_00058AFF;  // 000588C4 jnz 0x00058AFF
    }
    c.eax = R32(c.esi + 0x4u);  // 000588CA mov eax, [esi+0x04]
    if (c.eax == 0x29Au) {  // 000588D2 jnz 0x000588DD
        if (c.ebp != 0x4u) goto loc_00058AFF;  // 000588D7 jnz 0x00058AFF
    }
    c.ecx = R32(c.ebx + 0x10u);  // 000588DD mov ecx, [ebx+0x10]
    if (c.ecx == 0) {  // 000588E2 jnz 0x000588F5
        c.eax = R32(0x8A0C30u);  // 000588E4 mov eax, [0x008A0C30]
        c.esi = Pop(c);  // 000588E9 pop esi
        W32(c.ebx + 0x18u, c.eax);  // 000588EA mov [ebx+0x18], eax
        c.ebp = Pop(c);  // 000588ED pop ebp
        c.eax = 0xFFFFFFFBu;  // 000588EE mov eax, 0xFFFFFFFB
        c.ebx = Pop(c);  // 000588F3 pop ebx
        return Ret(c);  // 000588F4 ret
    }
    ua = c.eax; ub = 0x2Au;
    c.ecx = R32(c.esi + 0x20u);  // 000588F8 mov ecx, [esi+0x20]
    Push(c, c.edi);  // 000588FB push edi
    W32(c.esi, c.ebx);  // 000588FC mov [esi], ebx
    W32(c.esp + 0x14u, c.ecx);  // 000588FE mov [esp+0x14], ecx
    W32(c.esi + 0x20u, c.ebp);  // 00058902 mov [esi+0x20], ebp
    if (ua == ub) {  // 00058905 jnz 0x00058979
        c.ecx = R32(c.esi + 0x28u);  // 00058907 mov ecx, [esi+0x28]
        c.eax = R32(c.esi + 0x7Cu);  // 0005890A mov eax, [esi+0x7C]
        c.ecx = c.ecx - 0x8u;  // 0005890D sub ecx, 0x08
        c.ecx = c.ecx << 12u;  // 00058910 shl ecx, 0x0C
        c.ecx = c.ecx + 0x800u;  // 00058913 add ecx, 0x800
        c.eax = c.eax - 1u;  // 00058919 dec eax
        c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 0005891A sar eax, 0x01
        if (c.eax > 0x3u) {  // 0005891F jbe 0x00058926
            c.eax = 0x3u;  // 00058921 mov eax, 0x03
        }
        c.eax = c.eax << 6u;  // 00058926 shl eax, 0x06
        c.ecx = c.ecx | c.eax;  // 00058929 or ecx, eax
        c.eax = R32(c.esi + 0x64u);  // 0005892B mov eax, [esi+0x64]
        if (c.eax != 0) {  // 00058930 jz 0x00058935
            c.ecx = c.ecx | 0x20u;  // 00058932 or ecx, 0x20
        }
        c.eax = c.ecx;  // 00058935 mov eax, ecx
        c.edx = 0u;  // 00058937 xor edx, edx
        c.edi = 0x1Fu;  // 00058939 mov edi, 0x1F
        { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.edi; if (!d) x86_trap(c, 0x5893E, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0x5893E, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0005893E div edi
        c.eax = c.esi;  // 00058940 mov eax, esi
        W32(c.esi + 0x4u, 0x71u);  // 00058942 mov dword ptr [esi+0x04], 0x71
        c.ecx = c.ecx - c.edx;  // 00058949 sub ecx, edx
        c.ecx = c.ecx + c.edi;  // 0005894B add ecx, edi
        CallAt(c, 0x000587E0, 0x00058952);  // 0005894D call 0x000587E0
        c.eax = R32(c.esi + 0x64u);  // 00058952 mov eax, [esi+0x64]
        if (c.eax != 0) {  // 00058957 jz 0x00058972
            c.ecx = uint32_t(R16(c.ebx + 0x32u));  // 00058959 movzx ecx, word ptr [ebx+0x32]
            c.eax = c.esi;  // 0005895D mov eax, esi
            CallAt(c, 0x000587E0, 0x00058964);  // 0005895F call 0x000587E0
            c.ecx = R32(c.ebx + 0x30u);  // 00058964 mov ecx, [ebx+0x30]
            c.ecx = c.ecx & 0xFFFFu;  // 00058967 and ecx, 0xFFFF
            CallAt(c, 0x000587E0, 0x00058972);  // 0005896D call 0x000587E0
        }
        W32(c.ebx + 0x30u, 0x1u);  // 00058972 mov dword ptr [ebx+0x30], 0x01
    }
    c.eax = R32(c.esi + 0x14u);  // 00058979 mov eax, [esi+0x14]
    if (c.eax == 0) goto loc_0005899C;  // 0005897E jz 0x0005899C
    c.eax = c.ebx;  // 00058980 mov eax, ebx
    CallAt(c, 0x00058810, 0x00058987);  // 00058982 call 0x00058810
    c.eax = R32(c.ebx + 0x10u);  // 00058987 mov eax, [ebx+0x10]
    if (c.eax != 0) goto loc_000589C1;  // 0005898C jnz 0x000589C1
loc_0005898E:
    W32(c.esi + 0x20u, 0xFFFFFFFFu);  // 0005898E mov dword ptr [esi+0x20], 0xFFFFFFFF
loc_00058995:
    c.edi = Pop(c);  // 00058995 pop edi
    c.esi = Pop(c);  // 00058996 pop esi
    c.ebp = Pop(c);  // 00058997 pop ebp
    c.eax = 0u;  // 00058998 xor eax, eax
    c.ebx = Pop(c);  // 0005899A pop ebx
    return Ret(c);  // 0005899B ret
loc_0005899C:
    c.eax = R32(c.ebx + 0x4u);  // 0005899C mov eax, [ebx+0x04]
    if (c.eax != 0) goto loc_000589C1;  // 000589A1 jnz 0x000589C1
    if (int32_t(c.ebp) > int32_t(R32(c.esp + 0x14u))) goto loc_000589C1;  // 000589A7 jnle 0x000589C1
    if (c.ebp == 0x4u) goto loc_000589C1;  // 000589AC jz 0x000589C1
    c.edx = R32(0x8A0C30u);  // 000589AE mov edx, [0x008A0C30]
    c.edi = Pop(c);  // 000589B4 pop edi
    c.esi = Pop(c);  // 000589B5 pop esi
    c.ebp = Pop(c);  // 000589B6 pop ebp
    W32(c.ebx + 0x18u, c.edx);  // 000589B7 mov [ebx+0x18], edx
    c.eax = 0xFFFFFFFBu;  // 000589BA mov eax, 0xFFFFFFFB
    c.ebx = Pop(c);  // 000589BF pop ebx
    return Ret(c);  // 000589C0 ret
loc_000589C1:
    c.eax = R32(c.esi + 0x4u);  // 000589C1 mov eax, [esi+0x04]
    ua = c.eax; ub = 0x29Au;
    c.ecx = R32(c.ebx + 0x4u);  // 000589C9 mov ecx, [ebx+0x04]
    if (ua == ub) {  // 000589CC jnz 0x000589E4
        if (c.ecx == 0) goto loc_000589E8;  // 000589D0 jz 0x000589E8
        c.eax = R32(0x8A0C30u);  // 000589D2 mov eax, [0x008A0C30]
        c.edi = Pop(c);  // 000589D7 pop edi
        c.esi = Pop(c);  // 000589D8 pop esi
        W32(c.ebx + 0x18u, c.eax);  // 000589D9 mov [ebx+0x18], eax
        c.ebp = Pop(c);  // 000589DC pop ebp
        c.eax = 0xFFFFFFFBu;  // 000589DD mov eax, 0xFFFFFFFB
        c.ebx = Pop(c);  // 000589E2 pop ebx
        return Ret(c);  // 000589E3 ret
    }
    if (c.ecx != 0) goto loc_00058A02;  // 000589E6 jnz 0x00058A02
loc_000589E8:
    c.ecx = R32(c.esi + 0x6Cu);  // 000589E8 mov ecx, [esi+0x6C]
    if (c.ecx != 0) goto loc_00058A02;  // 000589ED jnz 0x00058A02
    if (c.ebp == 0) goto loc_00058A96;  // 000589F1 jz 0x00058A96
    if (c.eax == 0x29Au) goto loc_00058A96;  // 000589FC jz 0x00058A96
loc_00058A02:
    c.eax = R32(c.esi + 0x7Cu);  // 00058A02 mov eax, [esi+0x7C]
    Push(c, c.ebp);  // 00058A05 push ebp
    c.ecx = c.eax + c.eax * 2;  // 00058A06 lea ecx, [eax+eax*2]
    Push(c, c.esi);  // 00058A09 push esi
    CallAt(c, R32(c.ecx * 4 + 0x7BB298u), 0x00058A11);  // 00058A0A call [ecx*4+0x7BB298]
    c.esp = c.esp + 0x8u;  // 00058A11 add esp, 0x08
    if (c.eax != 0x2u) {  // 00058A17 jz 0x00058A1E
        if (c.eax != 0x3u) goto loc_00058A25;  // 00058A1C jnz 0x00058A25
    }
    W32(c.esi + 0x4u, 0x29Au);  // 00058A1E mov dword ptr [esi+0x04], 0x29A
loc_00058A25:
    if (c.eax == 0) goto loc_00058AE6;  // 00058A27 jz 0x00058AE6
    if (c.eax == 0x2u) goto loc_00058AE6;  // 00058A30 jz 0x00058AE6
    if (c.eax != 0x1u) goto loc_00058A96;  // 00058A39 jnz 0x00058A96
    if (c.ebp == c.eax) {  // 00058A3D jnz 0x00058A4A
        Push(c, c.esi);  // 00058A3F push esi
        CallAt(c, 0x0005C620, 0x00058A45);  // 00058A40 call 0x0005C620
        c.esp = c.esp + 0x4u;  // 00058A45 add esp, 0x04
        goto loc_00058A84;  // 00058A48 jmp 0x00058A84
    }
    Push(c, 0x0u);  // 00058A4A push 0x00
    Push(c, 0x0u);  // 00058A4C push 0x00
    Push(c, 0x0u);  // 00058A4E push 0x00
    Push(c, c.esi);  // 00058A50 push esi
    CallAt(c, 0x0005C580, 0x00058A56);  // 00058A51 call 0x0005C580
    c.esp = c.esp + 0x10u;  // 00058A56 add esp, 0x10
    if (c.ebp != 0x3u) goto loc_00058A84;  // 00058A5C jnz 0x00058A84
    c.edx = R32(c.esi + 0x44u);  // 00058A5E mov edx, [esi+0x44]
    c.eax = R32(c.esi + 0x3Cu);  // 00058A61 mov eax, [esi+0x3C]
    W16(c.eax + c.edx * 2 - 0x2u, uint16_t(0x0u));  // 00058A64 mov word ptr [eax+edx*2-0x02], 0x00
    c.ecx = R32(c.esi + 0x44u);  // 00058A6B mov ecx, [esi+0x44]
    c.edi = R32(c.esi + 0x3Cu);  // 00058A6E mov edi, [esi+0x3C]
    c.ecx = c.ecx + c.ecx * 1 - 0x2u;  // 00058A71 lea ecx, [ecx+ecx*1-0x02]
    c.edx = c.ecx;  // 00058A75 mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 00058A77 shr ecx, 0x02
    c.eax = 0u;  // 00058A7A xor eax, eax
    x86_rep_stos(c, kernel::g_base, 4);  // 00058A7C rep stosd
    c.ecx = c.edx;  // 00058A7E mov ecx, edx
    c.ecx = c.ecx & c.ebp;  // 00058A80 and ecx, ebp
    x86_rep_stos(c, kernel::g_base, 1);  // 00058A82 rep stosb
loc_00058A84:
    c.eax = c.ebx;  // 00058A84 mov eax, ebx
    CallAt(c, 0x00058810, 0x00058A8B);  // 00058A86 call 0x00058810
    c.eax = R32(c.ebx + 0x10u);  // 00058A8B mov eax, [ebx+0x10]
    if (c.eax == 0) goto loc_0005898E;  // 00058A90 jz 0x0005898E
loc_00058A96:
    if (c.ebp != 0x4u) goto loc_00058995;  // 00058A99 jnz 0x00058995
    c.eax = R32(c.esi + 0x18u);  // 00058A9F mov eax, [esi+0x18]
    if (c.eax != 0) {  // 00058AA4 jz 0x00058AB0
        c.edi = Pop(c);  // 00058AA6 pop edi
        c.esi = Pop(c);  // 00058AA7 pop esi
        c.ebp = Pop(c);  // 00058AA8 pop ebp
        c.eax = 0x1u;  // 00058AA9 mov eax, 0x01
        c.ebx = Pop(c);  // 00058AAE pop ebx
        return Ret(c);  // 00058AAF ret
    }
    c.ecx = uint32_t(R16(c.ebx + 0x32u));  // 00058AB0 movzx ecx, word ptr [ebx+0x32]
    c.eax = c.esi;  // 00058AB4 mov eax, esi
    CallAt(c, 0x000587E0, 0x00058ABB);  // 00058AB6 call 0x000587E0
    c.ecx = R32(c.ebx + 0x30u);  // 00058ABB mov ecx, [ebx+0x30]
    c.ecx = c.ecx & 0xFFFFu;  // 00058ABE and ecx, 0xFFFF
    CallAt(c, 0x000587E0, 0x00058AC9);  // 00058AC4 call 0x000587E0
    c.eax = c.ebx;  // 00058AC9 mov eax, ebx
    CallAt(c, 0x00058810, 0x00058AD0);  // 00058ACB call 0x00058810
    c.ecx = R32(c.esi + 0x14u);  // 00058AD0 mov ecx, [esi+0x14]
    c.edi = Pop(c);  // 00058AD3 pop edi
    W32(c.esi + 0x18u, 0xFFFFFFFFu);  // 00058AD4 mov dword ptr [esi+0x18], 0xFFFFFFFF
    c.esi = Pop(c);  // 00058ADB pop esi
    c.eax = 0u;  // 00058ADC xor eax, eax
    ua = c.ecx;
    c.ebp = Pop(c);  // 00058AE0 pop ebp
    SetLow8(c.eax, (ua == 0) ? 1u : 0u);  // 00058AE1 setz al
    c.ebx = Pop(c);  // 00058AE4 pop ebx
    return Ret(c);  // 00058AE5 ret
loc_00058AE6:
    c.eax = R32(c.ebx + 0x10u);  // 00058AE6 mov eax, [ebx+0x10]
    if (c.eax != 0) goto loc_00058995;  // 00058AEB jnz 0x00058995
    c.edi = Pop(c);  // 00058AF1 pop edi
    W32(c.esi + 0x20u, 0xFFFFFFFFu);  // 00058AF2 mov dword ptr [esi+0x20], 0xFFFFFFFF
    c.esi = Pop(c);  // 00058AF9 pop esi
    c.ebp = Pop(c);  // 00058AFA pop ebp
    c.eax = 0u;  // 00058AFB xor eax, eax
    c.ebx = Pop(c);  // 00058AFD pop ebx
    return Ret(c);  // 00058AFE ret
loc_00058AFF:
    c.eax = R32(0x8A0C24u);  // 00058AFF mov eax, [0x008A0C24]
    W32(c.ebx + 0x18u, c.eax);  // 00058B04 mov [ebx+0x18], eax
loc_00058B07:
    c.esi = Pop(c);  // 00058B07 pop esi
    c.ebp = Pop(c);  // 00058B08 pop ebp
    c.eax = 0xFFFFFFFEu;  // 00058B09 mov eax, 0xFFFFFFFE
    c.ebx = Pop(c);  // 00058B0E pop ebx
    return Ret(c);  // 00058B0F ret
}

// deflateEnd (00058B10)
// zlib's deflateEnd(strm): the pending buffer, hash heads, prev links, window and the state freed (each when there),
// the stream left without a state. Z_STREAM_ERROR without a stream or state or in a status other than INIT (0x2a),
// BUSY (0x71) or FINISH (0x29a); Z_DATA_ERROR when it ended BUSY, else Z_OK. The deflate state: +0x04 status,
// +0x08 pending_buf, +0x30 window, +0x38 prev, +0x3C head
void deflateEnd(X86Context& c) {
    Push(c, c.esi);  // 00058B10 push esi
    c.esi = R32(c.esp + 0x8u);  // 00058B11 mov esi, [esp+0x08]
    if (c.esi == 0) goto loc_00058BBB;  // 00058B17 jz 0x00058BBB
    c.eax = R32(c.esi + 0x1Cu);  // 00058B1D mov eax, [esi+0x1C]
    if (c.eax == 0) goto loc_00058BBB;  // 00058B22 jz 0x00058BBB
    Push(c, c.edi);  // 00058B28 push edi
    c.edi = R32(c.eax + 0x4u);  // 00058B29 mov edi, [eax+0x04]
    if (c.edi == 0x2Au) goto loc_00058B46;  // 00058B2F jz 0x00058B46
    if (c.edi == 0x71u) goto loc_00058B46;  // 00058B34 jz 0x00058B46
    if (c.edi == 0x29Au) goto loc_00058B46;  // 00058B3C jz 0x00058B46
    c.edi = Pop(c);  // 00058B3E pop edi
    c.eax = 0xFFFFFFFEu;  // 00058B3F mov eax, 0xFFFFFFFE
    c.esi = Pop(c);  // 00058B44 pop esi
    return Ret(c);  // 00058B45 ret
loc_00058B46:
    c.eax = R32(c.eax + 0x8u);  // 00058B46 mov eax, [eax+0x08]
    if (c.eax != 0) {  // 00058B4B jz 0x00058B58
        Push(c, c.eax);  // 00058B4D push eax
        c.eax = R32(c.esi + 0x28u);  // 00058B4E mov eax, [esi+0x28]
        Push(c, c.eax);  // 00058B51 push eax
        CallAt(c, R32(c.esi + 0x24u), 0x00058B55);  // 00058B52 call [esi+0x24]
        c.esp = c.esp + 0x8u;  // 00058B55 add esp, 0x08
    }
    c.ecx = R32(c.esi + 0x1Cu);  // 00058B58 mov ecx, [esi+0x1C]
    c.eax = R32(c.ecx + 0x3Cu);  // 00058B5B mov eax, [ecx+0x3C]
    if (c.eax != 0) {  // 00058B60 jz 0x00058B6D
        c.edx = R32(c.esi + 0x28u);  // 00058B62 mov edx, [esi+0x28]
        Push(c, c.eax);  // 00058B65 push eax
        Push(c, c.edx);  // 00058B66 push edx
        CallAt(c, R32(c.esi + 0x24u), 0x00058B6A);  // 00058B67 call [esi+0x24]
        c.esp = c.esp + 0x8u;  // 00058B6A add esp, 0x08
    }
    c.eax = R32(c.esi + 0x1Cu);  // 00058B6D mov eax, [esi+0x1C]
    c.eax = R32(c.eax + 0x38u);  // 00058B70 mov eax, [eax+0x38]
    if (c.eax != 0) {  // 00058B75 jz 0x00058B82
        c.ecx = R32(c.esi + 0x28u);  // 00058B77 mov ecx, [esi+0x28]
        Push(c, c.eax);  // 00058B7A push eax
        Push(c, c.ecx);  // 00058B7B push ecx
        CallAt(c, R32(c.esi + 0x24u), 0x00058B7F);  // 00058B7C call [esi+0x24]
        c.esp = c.esp + 0x8u;  // 00058B7F add esp, 0x08
    }
    c.edx = R32(c.esi + 0x1Cu);  // 00058B82 mov edx, [esi+0x1C]
    c.eax = R32(c.edx + 0x30u);  // 00058B85 mov eax, [edx+0x30]
    if (c.eax != 0) {  // 00058B8A jz 0x00058B97
        Push(c, c.eax);  // 00058B8C push eax
        c.eax = R32(c.esi + 0x28u);  // 00058B8D mov eax, [esi+0x28]
        Push(c, c.eax);  // 00058B90 push eax
        CallAt(c, R32(c.esi + 0x24u), 0x00058B94);  // 00058B91 call [esi+0x24]
        c.esp = c.esp + 0x8u;  // 00058B94 add esp, 0x08
    }
    c.ecx = R32(c.esi + 0x1Cu);  // 00058B97 mov ecx, [esi+0x1C]
    c.edx = R32(c.esi + 0x28u);  // 00058B9A mov edx, [esi+0x28]
    Push(c, c.ecx);  // 00058B9D push ecx
    Push(c, c.edx);  // 00058B9E push edx
    CallAt(c, R32(c.esi + 0x24u), 0x00058BA2);  // 00058B9F call [esi+0x24]
    c.esp = c.esp + 0x8u;  // 00058BA2 add esp, 0x08
    c.eax = 0u;  // 00058BA5 xor eax, eax
    SetLow8(c.eax, (c.edi != 0x71u) ? 1u : 0u);  // 00058BAA setnz al
    c.edi = Pop(c);  // 00058BAD pop edi
    W32(c.esi + 0x1Cu, 0x0u);  // 00058BAE mov dword ptr [esi+0x1C], 0x00
    c.esi = Pop(c);  // 00058BB5 pop esi
    c.eax = c.eax - 1u;  // 00058BB6 dec eax
    c.eax = c.eax & 0xFFFFFFFDu;  // 00058BB7 and eax, 0xFFFFFFFD
    return Ret(c);  // 00058BBA ret
loc_00058BBB:
    c.eax = 0xFFFFFFFEu;  // 00058BBB mov eax, 0xFFFFFFFE
    c.esi = Pop(c);  // 00058BC0 pop esi
    return Ret(c);  // 00058BC1 ret
}

// lm_init (00058DF0)
// zlib's lm_init: the window size set, the hash heads cleared, the match parameters taken from the configuration
// table for the level (0x007bb290, 12 bytes each: good_length, max_lazy, nice_length, max_chain) and the match state
// reset. The state: +0x24 w_size, +0x34 window_size, +0x3C head, +0x40 ins_h, +0x44 hash_size, +0x54 block_start,
// +0x58 match_length, +0x60 match_available, +0x64 strstart, +0x6C lookahead, +0x70 prev_length, +0x74 max_chain,
// +0x78 max_lazy, +0x7C level, +0x84 good_match, +0x88 nice_match. ecx: nice_length
void lm_init(X86Context& c) {
    c.eax = R32(c.edx + 0x24u);  // 00058DF0 mov eax, [edx+0x24]
    c.ecx = R32(c.edx + 0x44u);  // 00058DF3 mov ecx, [edx+0x44]
    c.eax = c.eax << 1u;  // 00058DF6 shl eax, 0x01
    W32(c.edx + 0x34u, c.eax);  // 00058DF8 mov [edx+0x34], eax
    c.eax = R32(c.edx + 0x3Cu);  // 00058DFB mov eax, [edx+0x3C]
    Push(c, c.ebx);  // 00058DFE push ebx
    Push(c, c.esi);  // 00058DFF push esi
    c.esi = 0u;  // 00058E00 xor esi, esi
    W16(c.eax + c.ecx * 2 - 0x2u, uint16_t((c.esi & 0xFFFF)));  // 00058E02 mov word ptr [eax+ecx*2-0x02], si
    c.ecx = R32(c.edx + 0x44u);  // 00058E07 mov ecx, [edx+0x44]
    c.ecx = c.ecx + c.ecx * 1 - 0x2u;  // 00058E0A lea ecx, [ecx+ecx*1-0x02]
    c.ebx = c.ecx;  // 00058E0E mov ebx, ecx
    Push(c, c.edi);  // 00058E10 push edi
    c.edi = R32(c.edx + 0x3Cu);  // 00058E11 mov edi, [edx+0x3C]
    c.ecx = c.ecx >> 2u;  // 00058E14 shr ecx, 0x02
    c.eax = 0u;  // 00058E17 xor eax, eax
    x86_rep_stos(c, kernel::g_base, 4);  // 00058E19 rep stosd
    c.ecx = c.ebx;  // 00058E1B mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 00058E1D and ecx, 0x03
    x86_rep_stos(c, kernel::g_base, 1);  // 00058E20 rep stosb
    c.eax = R32(c.edx + 0x7Cu);  // 00058E22 mov eax, [edx+0x7C]
    c.eax = c.eax + c.eax * 2;  // 00058E25 lea eax, [eax+eax*2]
    c.eax = c.eax << 2u;  // 00058E28 shl eax, 0x02
    c.ecx = uint32_t(R16(c.eax + 0x7BB292u));  // 00058E2B movzx ecx, word ptr [eax+0x7BB292]
    W32(c.edx + 0x78u, c.ecx);  // 00058E32 mov [edx+0x78], ecx
    c.ecx = uint32_t(R16(c.eax + 0x7BB290u));  // 00058E35 movzx ecx, word ptr [eax+0x7BB290]
    W32(c.edx + 0x84u, c.ecx);  // 00058E3C mov [edx+0x84], ecx
    c.ecx = uint32_t(R16(c.eax + 0x7BB294u));  // 00058E42 movzx ecx, word ptr [eax+0x7BB294]
    W32(c.edx + 0x88u, c.ecx);  // 00058E49 mov [edx+0x88], ecx
    c.eax = uint32_t(R16(c.eax + 0x7BB296u));  // 00058E4F movzx eax, word ptr [eax+0x7BB296]
    c.edi = Pop(c);  // 00058E56 pop edi
    W32(c.edx + 0x74u, c.eax);  // 00058E57 mov [edx+0x74], eax
    W32(c.edx + 0x64u, c.esi);  // 00058E5A mov [edx+0x64], esi
    W32(c.edx + 0x54u, c.esi);  // 00058E5D mov [edx+0x54], esi
    W32(c.edx + 0x6Cu, c.esi);  // 00058E60 mov [edx+0x6C], esi
    c.eax = 0x2u;  // 00058E63 mov eax, 0x02
    W32(c.edx + 0x60u, c.esi);  // 00058E68 mov [edx+0x60], esi
    W32(c.edx + 0x40u, c.esi);  // 00058E6B mov [edx+0x40], esi
    c.esi = Pop(c);  // 00058E6E pop esi
    W32(c.edx + 0x70u, c.eax);  // 00058E6F mov [edx+0x70], eax
    W32(c.edx + 0x58u, c.eax);  // 00058E72 mov [edx+0x58], eax
    c.ebx = Pop(c);  // 00058E75 pop ebx
    return Ret(c);  // 00058E76 ret
}

// longest_match (00058E80)
// zlib's longest_match(s, cur_match): the longest match for the string at strstart along the hash chain from
// cur_match, no further back than MAX_DIST, at most max_chain_length links (a quarter once prev_length reaches
// good_match), stopping at nice_match (at most lookahead); match_start set for a better match. The answer: the length,
// at most lookahead. ecx: the scan start; edx: the last link's masked index, or the length on a nice match
void longest_match(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x14u;  // 00058E80 sub esp, 0x14
    c.ecx = R32(c.esi + 0x74u);  // 00058E83 mov ecx, [esi+0x74]
    c.edx = R32(c.esi + 0x64u);  // 00058E86 mov edx, [esi+0x64]
    Push(c, c.ebx);  // 00058E89 push ebx
    Push(c, c.ebp);  // 00058E8A push ebp
    c.ebp = R32(c.esi + 0x70u);  // 00058E8B mov ebp, [esi+0x70]
    Push(c, c.edi);  // 00058E8E push edi
    c.edi = R32(c.esi + 0x88u);  // 00058E8F mov edi, [esi+0x88]
    W32(c.esp + 0x10u, c.ecx);  // 00058E95 mov [esp+0x10], ecx
    c.ecx = R32(c.esi + 0x30u);  // 00058E99 mov ecx, [esi+0x30]
    W32(c.esp + 0x14u, c.edi);  // 00058E9C mov [esp+0x14], edi
    c.edi = R32(c.esi + 0x24u);  // 00058EA0 mov edi, [esi+0x24]
    c.ebx = c.edi - 0x106u;  // 00058EA3 lea ebx, [edi-0x106]
    c.ecx = c.ecx + c.edx;  // 00058EA9 add ecx, edx
    if (c.edx > c.ebx) {  // 00058EAD jbe 0x00058EBD
        c.edx = c.edx - c.edi;  // 00058EAF sub edx, edi
        c.edx = c.edx + 0x106u;  // 00058EB1 add edx, 0x106
        W32(c.esp + 0x18u, c.edx);  // 00058EB7 mov [esp+0x18], edx
        goto loc_00058EC5;  // 00058EBB jmp 0x00058EC5
    }
    W32(c.esp + 0x18u, 0x0u);  // 00058EBD mov dword ptr [esp+0x18], 0x00
loc_00058EC5:
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.ebp * 1 - 0x1u)));  // 00058EC5 mov dl, byte ptr [ecx+ebp*1-0x01]
    W8(c.esp + 0xEu, uint8_t((c.edx & 0xFF)));  // 00058EC9 mov byte ptr [esp+0x0E], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.ebp * 1)));  // 00058ECD mov dl, byte ptr [ecx+ebp*1]
    W8(c.esp + 0xFu, uint8_t((c.edx & 0xFF)));  // 00058ED0 mov byte ptr [esp+0x0F], dl
    ua = c.ebp; ub = R32(c.esi + 0x84u);
    c.edi = c.ecx + 0x102u;  // 00058EDA lea edi, [ecx+0x102]
    if (ua >= ub) {  // 00058EE0 jb 0x00058EE7
        W32(c.esp + 0x10u, R32(c.esp + 0x10u) >> 2u);  // 00058EE2 shr dword ptr [esp+0x10], 0x02
    }
    c.edx = R32(c.esi + 0x6Cu);  // 00058EE7 mov edx, [esi+0x6C]
    ua = R32(c.esp + 0x14u); ub = c.edx;
    W32(c.esp + 0x1Cu, c.edx);  // 00058EEE mov [esp+0x1C], edx
    if (ua <= ub) goto loc_00058F00;  // 00058EF2 jbe 0x00058F00
    W32(c.esp + 0x14u, c.edx);  // 00058EF4 mov [esp+0x14], edx
    goto loc_00058F00;  // 00058EF8 jmp 0x00058F00
loc_00058F00:
    c.edx = R32(c.esi + 0x30u);  // 00058F00 mov edx, [esi+0x30]
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0xFu)));  // 00058F03 mov bl, byte ptr [esp+0x0F]
    c.edx = c.edx + c.eax;  // 00058F07 add edx, eax
    if (uint32_t(R8(c.edx + c.ebp * 1)) != (c.ebx & 0xFF)) goto loc_00058FBA;  // 00058F0C jnz 0x00058FBA
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0xEu)));  // 00058F12 mov bl, byte ptr [esp+0x0E]
    if (uint32_t(R8(c.edx + c.ebp * 1 - 0x1u)) != (c.ebx & 0xFF)) goto loc_00058FBA;  // 00058F1A jnz 0x00058FBA
    SetLow8(c.ebx, uint32_t(R8(c.edx)));  // 00058F20 mov bl, byte ptr [edx]
    if ((c.ebx & 0xFF) != uint32_t(R8(c.ecx))) goto loc_00058FBA;  // 00058F24 jnz 0x00058FBA
    SetLow8(c.ebx, uint32_t(R8(c.edx + 0x1u)));  // 00058F2A mov bl, byte ptr [edx+0x01]
    c.edx = c.edx + 1u;  // 00058F2D inc edx
    if ((c.ebx & 0xFF) != uint32_t(R8(c.ecx + 0x1u))) goto loc_00058FBA;  // 00058F31 jnz 0x00058FBA
    c.ecx = c.ecx + 0x2u;  // 00058F37 add ecx, 0x02
    c.edx = c.edx + 1u;  // 00058F3A inc edx
    goto loc_00058F40;  // 00058F3B jmp 0x00058F40
loc_00058F40:
    SetLow8(c.ebx, uint32_t(R8(c.ecx + 0x1u)));  // 00058F40 mov bl, byte ptr [ecx+0x01]
    c.ecx = c.ecx + 1u;  // 00058F43 inc ecx
    c.edx = c.edx + 1u;  // 00058F44 inc edx
    if ((c.ebx & 0xFF) != uint32_t(R8(c.edx))) goto loc_00058F8C;  // 00058F47 jnz 0x00058F8C
    SetLow8(c.ebx, uint32_t(R8(c.ecx + 0x1u)));  // 00058F49 mov bl, byte ptr [ecx+0x01]
    c.ecx = c.ecx + 1u;  // 00058F4C inc ecx
    c.edx = c.edx + 1u;  // 00058F4D inc edx
    if ((c.ebx & 0xFF) != uint32_t(R8(c.edx))) goto loc_00058F8C;  // 00058F50 jnz 0x00058F8C
    SetLow8(c.ebx, uint32_t(R8(c.ecx + 0x1u)));  // 00058F52 mov bl, byte ptr [ecx+0x01]
    c.ecx = c.ecx + 1u;  // 00058F55 inc ecx
    c.edx = c.edx + 1u;  // 00058F56 inc edx
    if ((c.ebx & 0xFF) != uint32_t(R8(c.edx))) goto loc_00058F8C;  // 00058F59 jnz 0x00058F8C
    SetLow8(c.ebx, uint32_t(R8(c.ecx + 0x1u)));  // 00058F5B mov bl, byte ptr [ecx+0x01]
    c.ecx = c.ecx + 1u;  // 00058F5E inc ecx
    c.edx = c.edx + 1u;  // 00058F5F inc edx
    if ((c.ebx & 0xFF) != uint32_t(R8(c.edx))) goto loc_00058F8C;  // 00058F62 jnz 0x00058F8C
    SetLow8(c.ebx, uint32_t(R8(c.ecx + 0x1u)));  // 00058F64 mov bl, byte ptr [ecx+0x01]
    c.ecx = c.ecx + 1u;  // 00058F67 inc ecx
    c.edx = c.edx + 1u;  // 00058F68 inc edx
    if ((c.ebx & 0xFF) != uint32_t(R8(c.edx))) goto loc_00058F8C;  // 00058F6B jnz 0x00058F8C
    SetLow8(c.ebx, uint32_t(R8(c.ecx + 0x1u)));  // 00058F6D mov bl, byte ptr [ecx+0x01]
    c.ecx = c.ecx + 1u;  // 00058F70 inc ecx
    c.edx = c.edx + 1u;  // 00058F71 inc edx
    if ((c.ebx & 0xFF) != uint32_t(R8(c.edx))) goto loc_00058F8C;  // 00058F74 jnz 0x00058F8C
    SetLow8(c.ebx, uint32_t(R8(c.ecx + 0x1u)));  // 00058F76 mov bl, byte ptr [ecx+0x01]
    c.ecx = c.ecx + 1u;  // 00058F79 inc ecx
    c.edx = c.edx + 1u;  // 00058F7A inc edx
    if ((c.ebx & 0xFF) != uint32_t(R8(c.edx))) goto loc_00058F8C;  // 00058F7D jnz 0x00058F8C
    SetLow8(c.ebx, uint32_t(R8(c.ecx + 0x1u)));  // 00058F7F mov bl, byte ptr [ecx+0x01]
    c.ecx = c.ecx + 1u;  // 00058F82 inc ecx
    c.edx = c.edx + 1u;  // 00058F83 inc edx
    if ((c.ebx & 0xFF) != uint32_t(R8(c.edx))) goto loc_00058F8C;  // 00058F86 jnz 0x00058F8C
    if (c.ecx < c.edi) goto loc_00058F40;  // 00058F8A jb 0x00058F40
loc_00058F8C:
    c.edx = c.ecx;  // 00058F8C mov edx, ecx
    c.edx = c.edx - c.edi;  // 00058F8E sub edx, edi
    c.edx = c.edx + 0x102u;  // 00058F90 add edx, 0x102
    ua = c.edx; ub = c.ebp;
    c.ecx = c.edi - 0x102u;  // 00058F98 lea ecx, [edi-0x102]
    if (int32_t(ua) <= int32_t(ub)) goto loc_00058FBA;  // 00058F9E jle 0x00058FBA
    ua = c.edx; ub = R32(c.esp + 0x14u);
    W32(c.esi + 0x68u, c.eax);  // 00058FA4 mov [esi+0x68], eax
    c.ebp = c.edx;  // 00058FA7 mov ebp, edx
    if (int32_t(ua) >= int32_t(ub)) goto loc_00058FD6;  // 00058FA9 jnl 0x00058FD6
    SetLow8(c.ebx, uint32_t(R8(c.edx + c.ecx * 1 - 0x1u)));  // 00058FAB mov bl, byte ptr [edx+ecx*1-0x01]
    SetLow8(c.edx, uint32_t(R8(c.edx + c.ecx * 1)));  // 00058FAF mov dl, byte ptr [edx+ecx*1]
    W8(c.esp + 0xEu, uint8_t((c.ebx & 0xFF)));  // 00058FB2 mov byte ptr [esp+0x0E], bl
    W8(c.esp + 0xFu, uint8_t((c.edx & 0xFF)));  // 00058FB6 mov byte ptr [esp+0x0F], dl
loc_00058FBA:
    c.edx = R32(c.esi + 0x2Cu);  // 00058FBA mov edx, [esi+0x2C]
    c.edx = c.edx & c.eax;  // 00058FBD and edx, eax
    c.eax = R32(c.esi + 0x38u);  // 00058FBF mov eax, [esi+0x38]
    c.eax = uint32_t(R16(c.eax + c.edx * 2));  // 00058FC2 movzx eax, word ptr [eax+edx*2]
    if (c.eax <= R32(c.esp + 0x18u)) goto loc_00058FD6;  // 00058FCA jbe 0x00058FD6
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) - 1u);  // 00058FCC dec [esp+0x10]
    if (R32(c.esp + 0x10u) != 0) goto loc_00058F00;  // 00058FD0 jnz 0x00058F00
loc_00058FD6:
    c.eax = R32(c.esp + 0x1Cu);  // 00058FD6 mov eax, [esp+0x1C]
    if (c.ebp <= c.eax) {  // 00058FDC jnbe 0x00058FE0
        c.eax = c.ebp;  // 00058FDE mov eax, ebp
    }
    c.edi = Pop(c);  // 00058FE0 pop edi
    c.ebp = Pop(c);  // 00058FE1 pop ebp
    c.ebx = Pop(c);  // 00058FE2 pop ebx
    c.esp = c.esp + 0x14u;  // 00058FE3 add esp, 0x14
    return Ret(c);  // 00058FE6 ret
}

// fill_window (00058FF0)
// zlib's fill_window(s): the window filled from the input while the lookahead is short (and there is input), the
// upper half slid down first when strstart is past w_size + MAX_DIST (match_start, strstart, block_start moved back,
// the hash heads and prev links rebased, 0 once out of the window); the input read with its adler32 kept up (unless
// there is no zlib header) and the hash started on the first two bytes. eax: w_size; ecx and edx as the game's last
// steps leave them
void fill_window(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00058FF0 sub esp, 0x08
    c.eax = R32(c.ebx + 0x24u);  // 00058FF3 mov eax, [ebx+0x24]
    Push(c, c.ebp);  // 00058FF6 push ebp
    Push(c, c.esi);  // 00058FF7 push esi
    W32(c.esp + 0xCu, c.eax);  // 00058FF8 mov [esp+0x0C], eax
    Push(c, c.edi);  // 00058FFC push edi
    // 00058FFD lea ecx, [ecx] (filler)
loc_00059000:
    c.ecx = R32(c.ebx + 0x64u);  // 00059000 mov ecx, [ebx+0x64]
    c.edx = R32(c.ebx + 0x34u);  // 00059003 mov edx, [ebx+0x34]
    c.esi = R32(c.ebx + 0x6Cu);  // 00059006 mov esi, [ebx+0x6C]
    c.edx = c.edx - c.ecx;  // 00059009 sub edx, ecx
    ua = c.edx; ub = c.esi;
    c.edx = c.edx - c.esi;  // 0005900B sub edx, esi
    if (ua == ub) {  // 0005900D jnz 0x0005901E
        if (c.ecx != 0) goto loc_0005902D;  // 00059011 jnz 0x0005902D
        if (c.esi != 0) goto loc_0005902D;  // 00059015 jnz 0x0005902D
        c.edx = c.eax;  // 00059017 mov edx, eax
        goto loc_000590AA;  // 00059019 jmp 0x000590AA
    }
    if (c.edx != 0xFFFFFFFFu) goto loc_0005902D;  // 00059021 jnz 0x0005902D
    c.edx = 0xFFFFFFFEu;  // 00059023 mov edx, 0xFFFFFFFE
    goto loc_000590AA;  // 00059028 jmp 0x000590AA
loc_0005902D:
    c.esi = R32(c.ebx + 0x24u);  // 0005902D mov esi, [ebx+0x24]
    c.esi = c.eax + c.esi * 1 - 0x106u;  // 00059030 lea esi, [eax+esi*1-0x106]
    if (c.ecx < c.esi) goto loc_000590AA;  // 00059039 jb 0x000590AA
    c.edi = R32(c.ebx + 0x30u);  // 0005903B mov edi, [ebx+0x30]
    c.ecx = c.eax;  // 0005903E mov ecx, eax
    c.ebp = c.ecx;  // 00059040 mov ebp, ecx
    c.ecx = c.ecx >> 2u;  // 00059042 shr ecx, 0x02
    c.esi = c.edi + c.eax * 1;  // 00059045 lea esi, [edi+eax*1]
    x86_rep_movs(c, kernel::g_base, 4);  // 00059048 rep movsd
    c.ecx = c.ebp;  // 0005904A mov ecx, ebp
    c.ecx = c.ecx & 0x3u;  // 0005904C and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 0005904F rep movsb
    c.edi = R32(c.ebx + 0x68u);  // 00059051 mov edi, [ebx+0x68]
    c.esi = R32(c.ebx + 0x64u);  // 00059054 mov esi, [ebx+0x64]
    c.ecx = R32(c.ebx + 0x54u);  // 00059057 mov ecx, [ebx+0x54]
    c.edi = c.edi - c.eax;  // 0005905A sub edi, eax
    c.esi = c.esi - c.eax;  // 0005905C sub esi, eax
    c.ecx = c.ecx - c.eax;  // 0005905E sub ecx, eax
    W32(c.ebx + 0x68u, c.edi);  // 00059060 mov [ebx+0x68], edi
    c.edi = R32(c.ebx + 0x44u);  // 00059063 mov edi, [ebx+0x44]
    W32(c.ebx + 0x54u, c.ecx);  // 00059066 mov [ebx+0x54], ecx
    c.ecx = R32(c.ebx + 0x3Cu);  // 00059069 mov ecx, [ebx+0x3C]
    W32(c.ebx + 0x64u, c.esi);  // 0005906C mov [ebx+0x64], esi
    c.esi = c.ecx + c.edi * 2;  // 0005906F lea esi, [ecx+edi*2]
loc_00059072:
    c.ecx = uint32_t(R16(c.esi - 0x2u));  // 00059072 movzx ecx, word ptr [esi-0x02]
    c.esi = c.esi - 0x2u;  // 00059076 sub esi, 0x02
    if (c.ecx >= c.eax) {  // 0005907B jb 0x00059081
        c.ecx = c.ecx - c.eax;  // 0005907D sub ecx, eax
        goto loc_00059083;  // 0005907F jmp 0x00059083
    }
    c.ecx = 0u;  // 00059081 xor ecx, ecx
loc_00059083:
    c.edi = c.edi - 1u;  // 00059083 dec edi
    ua = c.edi;
    W16(c.esi, uint16_t((c.ecx & 0xFFFF)));  // 00059084 mov word ptr [esi], cx
    if (ua != 0) goto loc_00059072;  // 00059087 jnz 0x00059072
    c.ecx = R32(c.ebx + 0x38u);  // 00059089 mov ecx, [ebx+0x38]
    c.edi = c.eax;  // 0005908C mov edi, eax
    c.esi = c.ecx + c.eax * 2;  // 0005908E lea esi, [ecx+eax*2]
loc_00059091:
    c.ecx = uint32_t(R16(c.esi - 0x2u));  // 00059091 movzx ecx, word ptr [esi-0x02]
    c.esi = c.esi - 0x2u;  // 00059095 sub esi, 0x02
    if (c.ecx >= c.eax) {  // 0005909A jb 0x000590A0
        c.ecx = c.ecx - c.eax;  // 0005909C sub ecx, eax
        goto loc_000590A2;  // 0005909E jmp 0x000590A2
    }
    c.ecx = 0u;  // 000590A0 xor ecx, ecx
loc_000590A2:
    c.edi = c.edi - 1u;  // 000590A2 dec edi
    ua = c.edi;
    W16(c.esi, uint16_t((c.ecx & 0xFFFF)));  // 000590A3 mov word ptr [esi], cx
    if (ua != 0) goto loc_00059091;  // 000590A6 jnz 0x00059091
    c.edx = c.edx + c.eax;  // 000590A8 add edx, eax
loc_000590AA:
    c.ebp = R32(c.ebx);  // 000590AA mov ebp, [ebx]
    c.ecx = R32(c.ebp + 0x4u);  // 000590AC mov ecx, [ebp+0x04]
    if (c.ecx == 0) goto loc_00059171;  // 000590B1 jz 0x00059171
    c.esi = R32(c.ebx + 0x64u);  // 000590B7 mov esi, [ebx+0x64]
    c.edi = R32(c.ebx + 0x6Cu);  // 000590BA mov edi, [ebx+0x6C]
    c.ecx = R32(c.ebx + 0x30u);  // 000590BD mov ecx, [ebx+0x30]
    c.edi = c.edi + c.esi;  // 000590C0 add edi, esi
    c.edi = c.edi + c.ecx;  // 000590C2 add edi, ecx
    c.ecx = R32(c.ebp + 0x4u);  // 000590C4 mov ecx, [ebp+0x04]
    c.esi = c.ecx;  // 000590C7 mov esi, ecx
    ua = c.esi; ub = c.edx;
    W32(c.esp + 0xCu, c.esi);  // 000590CB mov [esp+0x0C], esi
    if (ua > ub) {  // 000590CF jbe 0x000590D7
        W32(c.esp + 0xCu, c.edx);  // 000590D1 mov [esp+0x0C], edx
        c.esi = c.edx;  // 000590D5 mov esi, edx
    }
    if (c.esi == 0) {  // 000590D9 jnz 0x000590DF
        c.ecx = 0u;  // 000590DB xor ecx, ecx
        goto loc_0005912D;  // 000590DD jmp 0x0005912D
    }
    c.edx = R32(c.ebp + 0x1Cu);  // 000590DF mov edx, [ebp+0x1C]
    c.ecx = c.ecx - c.esi;  // 000590E2 sub ecx, esi
    W32(c.ebp + 0x4u, c.ecx);  // 000590E4 mov [ebp+0x04], ecx
    c.ecx = R32(c.edx + 0x18u);  // 000590E7 mov ecx, [edx+0x18]
    if (c.ecx == 0) {  // 000590EC jnz 0x00059106
        c.eax = R32(c.ebp);  // 000590EE mov eax, [ebp]
        c.ecx = R32(c.ebp + 0x30u);  // 000590F1 mov ecx, [ebp+0x30]
        Push(c, c.esi);  // 000590F4 push esi
        Push(c, c.eax);  // 000590F5 push eax
        Push(c, c.ecx);  // 000590F6 push ecx
        CallAt(c, 0x0005ADA0, 0x000590FC);  // 000590F7 call 0x0005ADA0
        W32(c.ebp + 0x30u, c.eax);  // 000590FC mov [ebp+0x30], eax
        c.eax = R32(c.esp + 0x1Cu);  // 000590FF mov eax, [esp+0x1C]
        c.esp = c.esp + 0xCu;  // 00059103 add esp, 0x0C
    }
    c.ecx = c.esi;  // 00059106 mov ecx, esi
    c.esi = R32(c.ebp);  // 00059108 mov esi, [ebp]
    c.edx = c.ecx;  // 0005910B mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 0005910D shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 00059110 rep movsd
    c.ecx = c.edx;  // 00059112 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 00059114 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 00059117 rep movsb
    c.ecx = R32(c.esp + 0xCu);  // 00059119 mov ecx, [esp+0x0C]
    c.esi = R32(c.ebp);  // 0005911D mov esi, [ebp]
    c.edx = R32(c.ebp + 0x8u);  // 00059120 mov edx, [ebp+0x08]
    c.esi = c.esi + c.ecx;  // 00059123 add esi, ecx
    c.edx = c.edx + c.ecx;  // 00059125 add edx, ecx
    W32(c.ebp, c.esi);  // 00059127 mov [ebp], esi
    W32(c.ebp + 0x8u, c.edx);  // 0005912A mov [ebp+0x08], edx
loc_0005912D:
    c.edx = R32(c.ebx + 0x6Cu);  // 0005912D mov edx, [ebx+0x6C]
    c.edx = c.edx + c.ecx;  // 00059130 add edx, ecx
    c.edi = c.edx;  // 00059132 mov edi, edx
    ua = c.edi; ub = 0x3u;
    W32(c.ebx + 0x6Cu, c.edx);  // 00059137 mov [ebx+0x6C], edx
    if (ua >= ub) {  // 0005913A jb 0x0005915C
        c.ecx = R32(c.ebx + 0x64u);  // 0005913C mov ecx, [ebx+0x64]
        c.edx = R32(c.ebx + 0x30u);  // 0005913F mov edx, [ebx+0x30]
        c.esi = c.ecx + c.edx * 1;  // 00059142 lea esi, [ecx+edx*1]
        c.edx = uint32_t(R8(c.esi));  // 00059145 movzx edx, byte ptr [esi]
        c.ecx = R32(c.ebx + 0x50u);  // 00059148 mov ecx, [ebx+0x50]
        W32(c.ebx + 0x40u, c.edx);  // 0005914B mov [ebx+0x40], edx
        c.edx = c.edx << (c.ecx & 31);  // 0005914E shl edx, cl
        c.ecx = uint32_t(R8(c.esi + 0x1u));  // 00059150 movzx ecx, byte ptr [esi+0x01]
        c.edx = c.edx ^ c.ecx;  // 00059154 xor edx, ecx
        c.edx = c.edx & R32(c.ebx + 0x4Cu);  // 00059156 and edx, [ebx+0x4C]
        W32(c.ebx + 0x40u, c.edx);  // 00059159 mov [ebx+0x40], edx
    }
    if (c.edi >= 0x106u) goto loc_00059171;  // 00059162 jnb 0x00059171
    c.edx = R32(c.ebx);  // 00059164 mov edx, [ebx]
    c.ecx = R32(c.edx + 0x4u);  // 00059166 mov ecx, [edx+0x04]
    if (c.ecx != 0) goto loc_00059000;  // 0005916B jnz 0x00059000
loc_00059171:
    c.edi = Pop(c);  // 00059171 pop edi
    c.esi = Pop(c);  // 00059172 pop esi
    c.ebp = Pop(c);  // 00059173 pop ebp
    c.esp = c.esp + 0x8u;  // 00059174 add esp, 0x08
    return Ret(c);  // 00059177 ret
}

// deflate_stored (00059180)
// zlib's deflate_stored(s, flush): level 0, the input copied as stored blocks of at most 0xffff bytes (less when the
// pending buffer is smaller), a block flushed at that size or at MAX_DIST so the window can slide. Returns need_more
// (0), block_done (1), finish_started (2) or finish_done (3). `e` the game's esp at entry
void deflate_stored(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00059180 push ecx
    Push(c, c.ebx);  // 00059181 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00059182 mov ebx, [esp+0x0C]
    c.eax = R32(c.ebx + 0xCu);  // 00059186 mov eax, [ebx+0x0C]
    Push(c, c.ebp);  // 00059189 push ebp
    c.eax = c.eax + 0xFFFFFFFBu;  // 0005918A add eax, 0xFFFFFFFB
    ua = c.eax; ub = 0xFFFFu;
    Push(c, c.esi);  // 00059192 push esi
    Push(c, c.edi);  // 00059193 push edi
    W32(c.esp + 0x10u, 0xFFFFu);  // 00059194 mov dword ptr [esp+0x10], 0xFFFF
    if (ua >= ub) goto loc_000591A2;  // 0005919C jnb 0x000591A2
    W32(c.esp + 0x10u, c.eax);  // 0005919E mov [esp+0x10], eax
loc_000591A2:
    c.eax = R32(c.ebx + 0x6Cu);  // 000591A2 mov eax, [ebx+0x6C]
    if (c.eax <= 0x1u) {  // 000591A8 jnbe 0x000591BA
        CallAt(c, 0x00058FF0, 0x000591AF);  // 000591AA call 0x00058FF0
        c.eax = R32(c.ebx + 0x6Cu);  // 000591AF mov eax, [ebx+0x6C]
        if (c.eax == 0) goto loc_00059320;  // 000591B4 jz 0x00059320
    }
    c.ecx = R32(c.ebx + 0x64u);  // 000591BA mov ecx, [ebx+0x64]
    c.ecx = c.ecx + c.eax;  // 000591BD add ecx, eax
    ua = c.ecx;
    c.eax = R32(c.esp + 0x10u);  // 000591BF mov eax, [esp+0x10]
    W32(c.ebx + 0x64u, c.ecx);  // 000591C3 mov [ebx+0x64], ecx
    c.ecx = R32(c.ebx + 0x54u);  // 000591C6 mov ecx, [ebx+0x54]
    c.edx = R32(c.ebx + 0x64u);  // 000591C9 mov edx, [ebx+0x64]
    W32(c.ebx + 0x6Cu, 0x0u);  // 000591CC mov dword ptr [ebx+0x6C], 0x00
    c.eax = c.ecx + c.eax * 1;  // 000591D3 lea eax, [ecx+eax*1]
    if (ua != 0) {  // 000591D6 jz 0x000591E0
        if (c.edx < c.eax) goto loc_00059275;  // 000591DA jb 0x00059275
    }
    c.edx = c.edx - c.eax;  // 000591E0 sub edx, eax
    ua = c.ecx;
    W32(c.ebx + 0x6Cu, c.edx);  // 000591E4 mov [ebx+0x6C], edx
    W32(c.ebx + 0x64u, c.eax);  // 000591E7 mov [ebx+0x64], eax
    if (int32_t(ua) >= 0) {  // 000591EA jl 0x000591F3
        c.edx = R32(c.ebx + 0x30u);  // 000591EC mov edx, [ebx+0x30]
        c.edx = c.edx + c.ecx;  // 000591EF add edx, ecx
        goto loc_000591F5;  // 000591F1 jmp 0x000591F5
    }
    c.edx = 0u;  // 000591F3 xor edx, edx
loc_000591F5:
    Push(c, 0x0u);  // 000591F5 push 0x00
    c.eax = c.eax - c.ecx;  // 000591F7 sub eax, ecx
    Push(c, c.eax);  // 000591F9 push eax
    Push(c, c.edx);  // 000591FA push edx
    Push(c, c.ebx);  // 000591FB push ebx
    CallAt(c, 0x0005C820, 0x00059201);  // 000591FC call 0x0005C820
    c.ecx = R32(c.ebx + 0x64u);  // 00059201 mov ecx, [ebx+0x64]
    c.eax = R32(c.ebx);  // 00059204 mov eax, [ebx]
    W32(c.ebx + 0x54u, c.ecx);  // 00059206 mov [ebx+0x54], ecx
    c.esi = R32(c.eax + 0x1Cu);  // 00059209 mov esi, [eax+0x1C]
    c.edx = R32(c.esi + 0x14u);  // 0005920C mov edx, [esi+0x14]
    c.ecx = R32(c.eax + 0x10u);  // 0005920F mov ecx, [eax+0x10]
    c.esp = c.esp + 0x10u;  // 00059212 add esp, 0x10
    if (c.edx > c.ecx) c.edx = c.ecx;  // 00059217 cmovnbe edx, ecx
    if (c.edx == 0) goto loc_00059268;  // 0005921C jz 0x00059268
    c.esi = R32(c.esi + 0x10u);  // 0005921E mov esi, [esi+0x10]
    c.edi = R32(c.eax + 0xCu);  // 00059221 mov edi, [eax+0x0C]
    c.ecx = c.edx;  // 00059224 mov ecx, edx
    c.ebp = c.ecx;  // 00059226 mov ebp, ecx
    c.ecx = c.ecx >> 2u;  // 00059228 shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 0005922B rep movsd
    c.ecx = c.ebp;  // 0005922D mov ecx, ebp
    c.ecx = c.ecx & 0x3u;  // 0005922F and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 00059232 rep movsb
    c.edi = R32(c.eax + 0xCu);  // 00059234 mov edi, [eax+0x0C]
    c.ecx = R32(c.eax + 0x1Cu);  // 00059237 mov ecx, [eax+0x1C]
    c.edi = c.edi + c.edx;  // 0005923A add edi, edx
    W32(c.eax + 0xCu, c.edi);  // 0005923C mov [eax+0x0C], edi
    W32(c.ecx + 0x10u, R32(c.ecx + 0x10u) + c.edx);  // 0005923F add [ecx+0x10], edx
    c.ebp = R32(c.eax + 0x14u);  // 00059242 mov ebp, [eax+0x14]
    c.edi = R32(c.eax + 0x10u);  // 00059245 mov edi, [eax+0x10]
    c.ecx = R32(c.eax + 0x1Cu);  // 00059248 mov ecx, [eax+0x1C]
    c.ebp = c.ebp + c.edx;  // 0005924B add ebp, edx
    W32(c.eax + 0x14u, c.ebp);  // 0005924D mov [eax+0x14], ebp
    c.edi = c.edi - c.edx;  // 00059250 sub edi, edx
    W32(c.eax + 0x10u, c.edi);  // 00059252 mov [eax+0x10], edi
    W32(c.ecx + 0x14u, R32(c.ecx + 0x14u) - c.edx);  // 00059255 sub [ecx+0x14], edx
    c.eax = R32(c.eax + 0x1Cu);  // 00059258 mov eax, [eax+0x1C]
    c.ecx = R32(c.eax + 0x14u);  // 0005925B mov ecx, [eax+0x14]
    if (c.ecx != 0) goto loc_00059268;  // 00059260 jnz 0x00059268
    c.edx = R32(c.eax + 0x8u);  // 00059262 mov edx, [eax+0x08]
    W32(c.eax + 0x10u, c.edx);  // 00059265 mov [eax+0x10], edx
loc_00059268:
    c.eax = R32(c.ebx);  // 00059268 mov eax, [ebx]
    c.ecx = R32(c.eax + 0x10u);  // 0005926A mov ecx, [eax+0x10]
    if (c.ecx == 0) goto loc_00059318;  // 0005926F jz 0x00059318
loc_00059275:
    c.edx = R32(c.ebx + 0x54u);  // 00059275 mov edx, [ebx+0x54]
    c.ecx = R32(c.ebx + 0x64u);  // 00059278 mov ecx, [ebx+0x64]
    c.eax = R32(c.ebx + 0x24u);  // 0005927B mov eax, [ebx+0x24]
    c.ecx = c.ecx - c.edx;  // 0005927E sub ecx, edx
    c.eax = c.eax - 0x106u;  // 00059280 sub eax, 0x106
    if (c.ecx < c.eax) goto loc_000591A2;  // 00059287 jb 0x000591A2
    if (int32_t(c.edx) >= 0) {  // 0005928F jl 0x00059298
        c.eax = R32(c.ebx + 0x30u);  // 00059291 mov eax, [ebx+0x30]
        c.eax = c.eax + c.edx;  // 00059294 add eax, edx
        goto loc_0005929A;  // 00059296 jmp 0x0005929A
    }
    c.eax = 0u;  // 00059298 xor eax, eax
loc_0005929A:
    Push(c, 0x0u);  // 0005929A push 0x00
    Push(c, c.ecx);  // 0005929C push ecx
    Push(c, c.eax);  // 0005929D push eax
    Push(c, c.ebx);  // 0005929E push ebx
    CallAt(c, 0x0005C820, 0x000592A4);  // 0005929F call 0x0005C820
    c.ecx = R32(c.ebx + 0x64u);  // 000592A4 mov ecx, [ebx+0x64]
    c.eax = R32(c.ebx);  // 000592A7 mov eax, [ebx]
    W32(c.ebx + 0x54u, c.ecx);  // 000592A9 mov [ebx+0x54], ecx
    c.esi = R32(c.eax + 0x1Cu);  // 000592AC mov esi, [eax+0x1C]
    c.edx = R32(c.esi + 0x14u);  // 000592AF mov edx, [esi+0x14]
    c.ecx = R32(c.eax + 0x10u);  // 000592B2 mov ecx, [eax+0x10]
    c.esp = c.esp + 0x10u;  // 000592B5 add esp, 0x10
    if (c.edx > c.ecx) c.edx = c.ecx;  // 000592BA cmovnbe edx, ecx
    if (c.edx == 0) goto loc_0005930B;  // 000592BF jz 0x0005930B
    c.esi = R32(c.esi + 0x10u);  // 000592C1 mov esi, [esi+0x10]
    c.edi = R32(c.eax + 0xCu);  // 000592C4 mov edi, [eax+0x0C]
    c.ecx = c.edx;  // 000592C7 mov ecx, edx
    c.ebp = c.ecx;  // 000592C9 mov ebp, ecx
    c.ecx = c.ecx >> 2u;  // 000592CB shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 000592CE rep movsd
    c.ecx = c.ebp;  // 000592D0 mov ecx, ebp
    c.ecx = c.ecx & 0x3u;  // 000592D2 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 000592D5 rep movsb
    c.edi = R32(c.eax + 0xCu);  // 000592D7 mov edi, [eax+0x0C]
    c.ecx = R32(c.eax + 0x1Cu);  // 000592DA mov ecx, [eax+0x1C]
    c.edi = c.edi + c.edx;  // 000592DD add edi, edx
    W32(c.eax + 0xCu, c.edi);  // 000592DF mov [eax+0x0C], edi
    W32(c.ecx + 0x10u, R32(c.ecx + 0x10u) + c.edx);  // 000592E2 add [ecx+0x10], edx
    c.ebp = R32(c.eax + 0x14u);  // 000592E5 mov ebp, [eax+0x14]
    c.edi = R32(c.eax + 0x10u);  // 000592E8 mov edi, [eax+0x10]
    c.ecx = R32(c.eax + 0x1Cu);  // 000592EB mov ecx, [eax+0x1C]
    c.ebp = c.ebp + c.edx;  // 000592EE add ebp, edx
    W32(c.eax + 0x14u, c.ebp);  // 000592F0 mov [eax+0x14], ebp
    c.edi = c.edi - c.edx;  // 000592F3 sub edi, edx
    W32(c.eax + 0x10u, c.edi);  // 000592F5 mov [eax+0x10], edi
    W32(c.ecx + 0x14u, R32(c.ecx + 0x14u) - c.edx);  // 000592F8 sub [ecx+0x14], edx
    c.eax = R32(c.eax + 0x1Cu);  // 000592FB mov eax, [eax+0x1C]
    c.ecx = R32(c.eax + 0x14u);  // 000592FE mov ecx, [eax+0x14]
    if (c.ecx != 0) goto loc_0005930B;  // 00059303 jnz 0x0005930B
    c.edx = R32(c.eax + 0x8u);  // 00059305 mov edx, [eax+0x08]
    W32(c.eax + 0x10u, c.edx);  // 00059308 mov [eax+0x10], edx
loc_0005930B:
    c.eax = R32(c.ebx);  // 0005930B mov eax, [ebx]
    c.ecx = R32(c.eax + 0x10u);  // 0005930D mov ecx, [eax+0x10]
    if (c.ecx != 0) goto loc_000591A2;  // 00059312 jnz 0x000591A2
loc_00059318:
    c.edi = Pop(c);  // 00059318 pop edi
    c.esi = Pop(c);  // 00059319 pop esi
    c.ebp = Pop(c);  // 0005931A pop ebp
    c.eax = 0u;  // 0005931B xor eax, eax
    c.ebx = Pop(c);  // 0005931D pop ebx
    c.ecx = Pop(c);  // 0005931E pop ecx
    return Ret(c);  // 0005931F ret
loc_00059320:
    c.edi = R32(c.esp + 0x1Cu);  // 00059320 mov edi, [esp+0x1C]
    if (c.edi == 0) goto loc_00059318;  // 00059326 jz 0x00059318
    c.esi = R32(c.ebx + 0x54u);  // 00059328 mov esi, [ebx+0x54]
    if (int32_t(c.esi) >= 0) {  // 0005932D jl 0x00059336
        c.eax = R32(c.ebx + 0x30u);  // 0005932F mov eax, [ebx+0x30]
        c.eax = c.eax + c.esi;  // 00059332 add eax, esi
        goto loc_00059338;  // 00059334 jmp 0x00059338
    }
    c.eax = 0u;  // 00059336 xor eax, eax
loc_00059338:
    c.edx = R32(c.ebx + 0x64u);  // 00059338 mov edx, [ebx+0x64]
    c.ecx = 0u;  // 0005933B xor ecx, ecx
    SetLow8(c.ecx, (c.edi == 0x4u) ? 1u : 0u);  // 00059340 setz cl
    c.edx = c.edx - c.esi;  // 00059343 sub edx, esi
    Push(c, c.ecx);  // 00059345 push ecx
    Push(c, c.edx);  // 00059346 push edx
    Push(c, c.eax);  // 00059347 push eax
    Push(c, c.ebx);  // 00059348 push ebx
    CallAt(c, 0x0005C820, 0x0005934E);  // 00059349 call 0x0005C820
    c.eax = R32(c.ebx + 0x64u);  // 0005934E mov eax, [ebx+0x64]
    W32(c.ebx + 0x54u, c.eax);  // 00059351 mov [ebx+0x54], eax
    c.eax = R32(c.ebx);  // 00059354 mov eax, [ebx]
    c.esp = c.esp + 0x10u;  // 00059356 add esp, 0x10
    CallAt(c, 0x00058810, 0x0005935E);  // 00059359 call 0x00058810
    c.ecx = R32(c.ebx);  // 0005935E mov ecx, [ebx]
    c.eax = R32(c.ecx + 0x10u);  // 00059360 mov eax, [ecx+0x10]
    if (c.eax == 0) {  // 00059365 jnz 0x00059379
        c.eax = 0u;  // 00059367 xor eax, eax
        SetLow8(c.eax, (c.edi != 0x4u) ? 1u : 0u);  // 0005936C setnz al
        c.edi = Pop(c);  // 0005936F pop edi
        c.esi = Pop(c);  // 00059370 pop esi
        c.ebp = Pop(c);  // 00059371 pop ebp
        c.ebx = Pop(c);  // 00059372 pop ebx
        c.eax = c.eax - 1u;  // 00059373 dec eax
        c.eax = c.eax & 0x2u;  // 00059374 and eax, 0x02
        c.ecx = Pop(c);  // 00059377 pop ecx
        return Ret(c);  // 00059378 ret
    }
    c.eax = 0u;  // 00059379 xor eax, eax
    SetLow8(c.eax, (c.edi == 0x4u) ? 1u : 0u);  // 0005937E setz al
    c.edi = Pop(c);  // 00059381 pop edi
    c.esi = Pop(c);  // 00059382 pop esi
    c.ebp = Pop(c);  // 00059383 pop ebp
    c.ebx = Pop(c);  // 00059384 pop ebx
    c.eax = c.eax + c.eax * 1 + 0x1u;  // 00059385 lea eax, [eax+eax*1+0x01]
    c.ecx = Pop(c);  // 00059389 pop ecx
    return Ret(c);  // 0005938A ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00057CF0) { decomp::exact::uncompress(ctx); }
DECOMP_FUNC(00057D90) { decomp::exact::compress2(ctx); }
DECOMP_FUNC(00057E60) { decomp::exact::inflateReset(ctx); }
DECOMP_FUNC(00057EB0) { decomp::exact::inflateEnd(ctx); }
DECOMP_FUNC(00057F00) { decomp::exact::inflateInit2_(ctx); }
DECOMP_FUNC(00058000) { decomp::exact::Func_00058000(ctx); }
DECOMP_FUNC(000585C0) { decomp::exact::crc32(ctx); }
DECOMP_FUNC(000587E0) { decomp::exact::putShortMSB(ctx); }
DECOMP_FUNC(00058810) { decomp::exact::flush_pending(ctx); }
DECOMP_FUNC(00058880) { decomp::exact::deflate(ctx); }
DECOMP_FUNC(00058B10) { decomp::exact::deflateEnd(ctx); }
DECOMP_FUNC(00058DF0) { decomp::exact::lm_init(ctx); }
DECOMP_FUNC(00058E80) { decomp::exact::longest_match(ctx); }
DECOMP_FUNC(00058FF0) { decomp::exact::fill_window(ctx); }
DECOMP_FUNC(00059180) { decomp::exact::deflate_stored(ctx); }
