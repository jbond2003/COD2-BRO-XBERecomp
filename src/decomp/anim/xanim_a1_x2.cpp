// anim/xanim: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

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

// AnimTree_HasAnimEnded (00249AE0)
// AnimTree_HasAnimEnded (tree info in ecx; cdecl: anim slot): 0 only for a slot with an anim info whose time (+4) is
// not past its end (+0), whose end is not 1 and whose loop count (+8) has not passed its limit (+0xa); else 1.
// xmm0 the last time read
void AnimTree_HasAnimEnded(X86Context& c) {
    c.eax = uint32_t(R16(c.esp + 0x4u));  // 00249AE0 movzx eax, word ptr [esp+0x04]
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.eax * 2 + 0x18u)));  // 00249AE5 mov ax, word ptr [ecx+eax*2+0x18]
    if ((c.eax & 0xFFFF) == 0) goto loc_00249B26;  // 00249AED jz 0x00249B26
    c.eax = (c.eax & 0xFFFF);  // 00249AEF movzx eax, ax
    c.ecx = c.eax + c.eax * 2;  // 00249AF2 lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 00249AF5 shl ecx, 0x04
    c.ecx = c.ecx + 0x965D00u;  // 00249AF8 add ecx, 0x965D00
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 00249AFE movss xmm0, dword ptr [ecx+0x04]
    if (c.xmm[0].f[0] > F(c.ecx)) goto loc_00249B26;  // 00249B06 jnbe 0x00249B26
    LoadSS(c, 0, R32(c.ecx));  // 00249B08 movss xmm0, dword ptr [ecx]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 00249B13 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00249B26;  // 00249B17 jnp 0x00249B26
    SetLow16(c.edx, uint32_t(R16(c.ecx + 0x8u)));  // 00249B19 mov dx, word ptr [ecx+0x08]
    if (int16_t((c.edx & 0xFFFF)) > int16_t(uint32_t(R16(c.ecx + 0xAu)))) goto loc_00249B26;  // 00249B21 jnle 0x00249B26
    c.eax = 0u;  // 00249B23 xor eax, eax
    return Ret(c);  // 00249B25 ret
loc_00249B26:
    c.eax = 0x1u;  // 00249B26 mov eax, 0x01
    return Ret(c);  // 00249B2B ret
}

// AnimData_FindNotetrack (002A8330)
// AnimData_FindNotetrack (data in eax, time in xmm2): the index of the earliest notetrack (12-byte entries from +0x28
// while +4 is set) at or after the time (below 0x83eba8), or ax -1 without any; xmm0 the last time, xmm1 the best.
// From no match the index of the null entry (0 - start) / 12
void AnimData_FindNotetrack(X86Context& c) {
    c.edx = R32(c.eax + 0x28u);  // 002A8330 mov edx, [eax+0x28]
    LoadSS(c, 1, R32(0x83EBA8u));  // 002A8333 movss xmm1, dword ptr [0x0083EBA8]
    c.ecx = 0u;  // 002A833B xor ecx, ecx
    if (c.edx == 0) {  // 002A833F jnz 0x002A8346
        SetLow16(c.eax, (c.eax & 0xFFFF) | 0xFFFFu);  // 002A8341 or ax, 0xFFFF
        return Ret(c);  // 002A8345 ret
    }
    c.eax = c.edx;  // 002A8346 mov eax, edx
    Push(c, c.esi);  // 002A8348 push esi
    c.esi = R32(c.eax + 0x4u);  // 002A8349 mov esi, [eax+0x04]
    if (c.esi == 0) goto loc_002A836E;  // 002A834E jz 0x002A836E
loc_002A8350:
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 002A8350 movss xmm0, dword ptr [eax+0x08]
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) goto loc_002A8364;  // 002A8358 jnbe 0x002A8364
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002A8364;  // 002A835D jbe 0x002A8364
    c.xmm[1] = c.xmm[0];  // 002A835F movaps xmm1, xmm0
    c.ecx = c.eax;  // 002A8362 mov ecx, eax
loc_002A8364:
    c.esi = R32(c.eax + 0x10u);  // 002A8364 mov esi, [eax+0x10]
    c.eax = c.eax + 0xCu;  // 002A8367 add eax, 0x0C
    if (c.esi != 0) goto loc_002A8350;  // 002A836C jnz 0x002A8350
loc_002A836E:
    c.ecx = c.ecx - c.edx;  // 002A836E sub ecx, edx
    c.eax = 0x2AAAAAABu;  // 002A8370 mov eax, 0x2AAAAAAB
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 002A8375 imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 1u);  // 002A8377 sar edx, 0x01
    c.eax = c.edx;  // 002A8379 mov eax, edx
    c.eax = c.eax >> 31u;  // 002A837B shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 002A837E add eax, edx
    c.esi = Pop(c);  // 002A8380 pop esi
    return Ret(c);  // 002A8381 ret
}

// AnimTree_MarkSync_r (002B7AD0)
// AnimTree_MarkSync_r (cdecl: tree, node): the first parent down with a sync mode (+0x34 bits 0-1; 3 reported via
// 0x2938f0) gets bit 2 and its children the sync flag (mode 1 the flag in the tree argument's low byte, as the game
// keeps it)
void AnimTree_MarkSync_r(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 002B7AD0 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 002B7AD1 mov ebp, [esp+0x08]
    c.eax = R32(c.ebp + 0x4u);  // 002B7AD5 mov eax, [ebp+0x04]
    if (c.eax == 0) goto loc_002B7B6D;  // 002B7ADA jz 0x002B7B6D
    Push(c, c.esi);  // 002B7AE0 push esi
    c.esi = R32(c.esp + 0x10u);  // 002B7AE1 mov esi, [esp+0x10]
    if (c.esi >= c.eax) {  // 002B7AE7 jb 0x002B7AEB
        c.esi = 0u;  // 002B7AE9 xor esi, esi
    }
    c.ecx = R32(c.ebp + 0x8u);  // 002B7AEB mov ecx, [ebp+0x08]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x38u));  // 002B7AEE imul esi, esi, 0x38
    c.esi = c.esi + c.ecx;  // 002B7AF1 add esi, ecx
    Push(c, c.ebx);  // 002B7AF3 push ebx
    c.ebx = uint32_t(R16(c.esi + 0x20u));  // 002B7AF4 movzx ebx, word ptr [esi+0x20]
    if (c.ebx == 0) goto loc_002B7B6B;  // 002B7AFA jz 0x002B7B6B
    c.eax = 0u;  // 002B7AFC xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x34u)));  // 002B7AFE mov al, byte ptr [esi+0x34]
    Push(c, c.edi);  // 002B7B01 push edi
    c.eax = c.eax & 0x3u;  // 002B7B02 and eax, 0x03
    if (c.eax == 0) goto loc_002B7B4F;  // 002B7B05 jz 0x002B7B4F
    if (c.eax == 0x3u) {  // 002B7B0A jnz 0x002B7B1B
        Push(c, 0x8329A8u);  // 002B7B0C push 0x8329A8
        Push(c, 0x1u);  // 002B7B11 push 0x01
        CallAt(c, 0x002938F0, 0x002B7B18);  // 002B7B13 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002B7B18 add esp, 0x08
    }
    W8(c.esi + 0x34u, uint8_t(uint32_t(R8(c.esi + 0x34u)) | 0x4u));  // 002B7B1B or byte ptr [esi+0x34], 0x04
    SetLow8(c.eax, (c.eax == 0x1u) ? 1u : 0u);  // 002B7B22 setz al
    c.edi = 0u;  // 002B7B25 xor edi, edi
    ua = c.ebx;
    W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 002B7B29 mov byte ptr [esp+0x14], al
    if (int32_t(ua) <= 0) goto loc_002B7B6A;  // 002B7B2D jle 0x002B7B6A
loc_002B7B30:
    c.edx = uint32_t(R16(c.esi + 0x36u));  // 002B7B30 movzx edx, word ptr [esi+0x36]
    c.ecx = R32(c.esp + 0x14u);  // 002B7B34 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 002B7B38 push ecx
    c.edx = c.edx + c.edi;  // 002B7B39 add edx, edi
    Push(c, c.edx);  // 002B7B3B push edx
    Push(c, c.ebp);  // 002B7B3C push ebp
    CallAt(c, 0x002AED00, 0x002B7B42);  // 002B7B3D call 0x002AED00
    c.esp = c.esp + 0xCu;  // 002B7B42 add esp, 0x0C
    c.edi = c.edi + 1u;  // 002B7B45 inc edi
    if (int32_t(c.edi) < int32_t(c.ebx)) goto loc_002B7B30;  // 002B7B48 jl 0x002B7B30
    c.edi = Pop(c);  // 002B7B4A pop edi
    c.ebx = Pop(c);  // 002B7B4B pop ebx
    c.esi = Pop(c);  // 002B7B4C pop esi
    c.ebp = Pop(c);  // 002B7B4D pop ebp
    return Ret(c);  // 002B7B4E ret
loc_002B7B4F:
    c.edi = 0u;  // 002B7B4F xor edi, edi
    if (int32_t(c.ebx) <= 0) goto loc_002B7B6A;  // 002B7B53 jle 0x002B7B6A
loc_002B7B55:
    c.eax = uint32_t(R16(c.esi + 0x36u));  // 002B7B55 movzx eax, word ptr [esi+0x36]
    c.eax = c.eax + c.edi;  // 002B7B59 add eax, edi
    Push(c, c.eax);  // 002B7B5B push eax
    Push(c, c.ebp);  // 002B7B5C push ebp
    CallAt(c, 0x002B7AD0, 0x002B7B62);  // 002B7B5D call 0x002B7AD0
    c.esp = c.esp + 0x8u;  // 002B7B62 add esp, 0x08
    c.edi = c.edi + 1u;  // 002B7B65 inc edi
    if (int32_t(c.edi) < int32_t(c.ebx)) goto loc_002B7B55;  // 002B7B68 jl 0x002B7B55
loc_002B7B6A:
    c.edi = Pop(c);  // 002B7B6A pop edi
loc_002B7B6B:
    c.ebx = Pop(c);  // 002B7B6B pop ebx
    c.esi = Pop(c);  // 002B7B6C pop esi
loc_002B7B6D:
    c.ebp = Pop(c);  // 002B7B6D pop ebp
    return Ret(c);  // 002B7B6E ret
}

// AnimInfo_SetName (002B7DE0): the 32-byte name record at esi set from eax (AnimName_Set) and +0x24, +0x2C cleared
// (in: ESI)
void AnimInfo_SetName(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 002B7DE0 sub esp, 0x20
    Push(c, c.eax);  // 002B7DE3 push eax
    c.ecx = c.esp + 0x4u;  // 002B7DE4 lea ecx, [esp+0x04]
    W32(c.esi + 0x2Cu, 0x0u);  // 002B7DE8 mov dword ptr [esi+0x2C], 0x00
    CallAt(c, 0x00011060, 0x002B7DF4);  // 002B7DEF call 0x00011060
    c.ecx = R32(c.esp);  // 002B7DF4 mov ecx, [esp]
    c.edx = R32(c.esp + 0x4u);  // 002B7DF7 mov edx, [esp+0x04]
    c.eax = R32(c.esp + 0x8u);  // 002B7DFB mov eax, [esp+0x08]
    W32(c.esi, c.ecx);  // 002B7DFF mov [esi], ecx
    c.ecx = R32(c.esp + 0xCu);  // 002B7E01 mov ecx, [esp+0x0C]
    W32(c.esi + 0x4u, c.edx);  // 002B7E05 mov [esi+0x04], edx
    c.edx = R32(c.esp + 0x10u);  // 002B7E08 mov edx, [esp+0x10]
    W32(c.esi + 0x8u, c.eax);  // 002B7E0C mov [esi+0x08], eax
    c.eax = R32(c.esp + 0x14u);  // 002B7E0F mov eax, [esp+0x14]
    W32(c.esi + 0xCu, c.ecx);  // 002B7E13 mov [esi+0x0C], ecx
    c.ecx = R32(c.esp + 0x18u);  // 002B7E16 mov ecx, [esp+0x18]
    W32(c.esi + 0x10u, c.edx);  // 002B7E1A mov [esi+0x10], edx
    c.edx = R32(c.esp + 0x1Cu);  // 002B7E1D mov edx, [esp+0x1C]
    W32(c.esi + 0x14u, c.eax);  // 002B7E21 mov [esi+0x14], eax
    W32(c.esi + 0x18u, c.ecx);  // 002B7E24 mov [esi+0x18], ecx
    W32(c.esi + 0x1Cu, c.edx);  // 002B7E27 mov [esi+0x1C], edx
    W32(c.esi + 0x24u, 0x0u);  // 002B7E2A mov dword ptr [esi+0x24], 0x00
    c.esp = c.esp + 0x20u;  // 002B7E31 add esp, 0x20
    return Ret(c);  // 002B7E34 ret
}

// XAnim_BuildNotetracks (002B7E40)
// XAnim_BuildNotetracks (cdecl: node): the node's notetracks (+0x28) from its data's (+0x24) "COD_Note" channel on
// "fakeroot", else on "tag_origin" (0x22be0 over the data's +0x30, then 0x22d10): +4 notes, +8 names, then {name
// index, frame} pairs and the names. A counted array of 12-byte records {script string, hash, frame / the data's
// frames (+0x44)}, then "end" at 1 and a terminator (0x83ee54); without notes only those two. eax as the game leaves
// it (the hash of "end")
void XAnim_BuildNotetracks(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = 0x1050u;  // 002B7E40 mov eax, 0x1050
    CallAt(c, 0x001F0FB0, 0x002B7E4A);  // 002B7E45 call 0x001F0FB0
    Push(c, c.ebx);  // 002B7E4A push ebx
    c.ebx = R32(c.esp + 0x1058u);  // 002B7E4B mov ebx, [esp+0x1058]
    c.eax = R32(c.ebx + 0x24u);  // 002B7E52 mov eax, [ebx+0x24]
    ua = c.eax;
    Push(c, c.ebp);  // 002B7E57 push ebp
    Push(c, c.esi);  // 002B7E58 push esi
    Push(c, c.edi);  // 002B7E59 push edi
    W32(c.esp + 0x10u, 0x0u);  // 002B7E5A mov dword ptr [esp+0x10], 0x00
    if (ua == 0) goto loc_002B8018;  // 002B7E62 jz 0x002B8018
    Push(c, 0x832B1Cu);  // 002B7E68 push 0x832B1C
    c.ecx = c.esp + 0x24u;  // 002B7E6D lea ecx, [esp+0x24]
    CallAt(c, 0x00011060, 0x002B7E76);  // 002B7E71 call 0x00011060
    Push(c, 0x832B10u);  // 002B7E76 push 0x832B10
    c.ecx = c.esp + 0x44u;  // 002B7E7B lea ecx, [esp+0x44]
    CallAt(c, 0x00011060, 0x002B7E84);  // 002B7E7F call 0x00011060
    c.eax = c.esp + 0x20u;  // 002B7E84 lea eax, [esp+0x20]
    Push(c, c.eax);  // 002B7E88 push eax
    c.eax = R32(c.ebx + 0x24u);  // 002B7E89 mov eax, [ebx+0x24]
    c.edi = R32(c.eax + 0x30u);  // 002B7E8C mov edi, [eax+0x30]
    c.ecx = c.esp + 0x44u;  // 002B7E8F lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 002B7E93 push ecx
    c.edx = c.esp + 0x18u;  // 002B7E94 lea edx, [esp+0x18]
    Push(c, c.edx);  // 002B7E98 push edx
    CallAt(c, 0x00022BE0, 0x002B7E9E);  // 002B7E99 call 0x00022BE0
    c.eax = R32(c.esp + 0x10u);  // 002B7E9E mov eax, [esp+0x10]
    if (c.eax == 0) {  // 002B7EA4 jnz 0x002B7EE8
        Push(c, 0x832B1Cu);  // 002B7EA6 push 0x832B1C
        c.ecx = c.esp + 0x44u;  // 002B7EAB lea ecx, [esp+0x44]
        CallAt(c, 0x00011060, 0x002B7EB4);  // 002B7EAF call 0x00011060
        Push(c, 0x832B04u);  // 002B7EB4 push 0x832B04
        c.ecx = c.esp + 0x24u;  // 002B7EB9 lea ecx, [esp+0x24]
        CallAt(c, 0x00011060, 0x002B7EC2);  // 002B7EBD call 0x00011060
        c.ecx = c.esp + 0x40u;  // 002B7EC2 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 002B7EC6 push ecx
        c.ecx = R32(c.ebx + 0x24u);  // 002B7EC7 mov ecx, [ebx+0x24]
        c.edi = R32(c.ecx + 0x30u);  // 002B7ECA mov edi, [ecx+0x30]
        c.edx = c.esp + 0x24u;  // 002B7ECD lea edx, [esp+0x24]
        Push(c, c.edx);  // 002B7ED1 push edx
        c.eax = c.esp + 0x18u;  // 002B7ED2 lea eax, [esp+0x18]
        Push(c, c.eax);  // 002B7ED6 push eax
        CallAt(c, 0x00022BE0, 0x002B7EDC);  // 002B7ED7 call 0x00022BE0
        c.eax = R32(c.esp + 0x10u);  // 002B7EDC mov eax, [esp+0x10]
        if (c.eax == 0) goto loc_002B8018;  // 002B7EE2 jz 0x002B8018
    }
    c.ebx = R32(c.ebx + 0x24u);  // 002B7EE8 mov ebx, [ebx+0x24]
    c.edx = c.esp + 0x10u;  // 002B7EEB lea edx, [esp+0x10]
    Push(c, c.edx);  // 002B7EEF push edx
    CallAt(c, 0x00022D10, 0x002B7EF5);  // 002B7EF0 call 0x00022D10
    c.ebp = c.eax;  // 002B7EF5 mov ebp, eax
    if (c.ebp == 0) goto loc_002B8011;  // 002B7EF9 jz 0x002B8011
    c.edi = R32(c.ebp + 0x8u);  // 002B7EFF mov edi, [ebp+0x08]
    c.eax = R32(c.ebp + 0x4u);  // 002B7F02 mov eax, [ebp+0x04]
    c.esi = 0u;  // 002B7F05 xor esi, esi
    ua = c.edi;
    c.ecx = c.ebp + c.eax * 8 + 0xCu;  // 002B7F09 lea ecx, [ebp+eax*8+0x0C]
    if (int32_t(ua) <= 0) goto loc_002B7F32;  // 002B7F0D jle 0x002B7F32
loc_002B7F10:
    c.eax = c.ecx;  // 002B7F10 mov eax, ecx
    W32(c.esp + c.esi * 4 + 0x60u, c.ecx);  // 002B7F12 mov [esp+esi*4+0x60], ecx
    c.ebx = c.eax + 0x1u;  // 002B7F16 lea ebx, [eax+0x01]
    // 002B7F19 lea esp, [esp] (filler)
loc_002B7F20:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 002B7F20 mov dl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002B7F22 inc eax
    if ((c.edx & 0xFF) != 0) goto loc_002B7F20;  // 002B7F25 jnz 0x002B7F20
    c.eax = c.eax - c.ebx;  // 002B7F27 sub eax, ebx
    c.esi = c.esi + 1u;  // 002B7F29 inc esi
    ua = c.esi; ub = c.edi;
    c.ecx = c.ecx + c.eax * 1 + 0x1u;  // 002B7F2C lea ecx, [ecx+eax*1+0x01]
    if (int32_t(ua) < int32_t(ub)) goto loc_002B7F10;  // 002B7F30 jl 0x002B7F10
loc_002B7F32:
    c.edi = R32(c.ebp + 0x4u);  // 002B7F32 mov edi, [ebp+0x04]
    c.edi = c.edi + 0x2u;  // 002B7F35 add edi, 0x02
    c.eax = c.edi + c.edi * 2;  // 002B7F38 lea eax, [edi+edi*2]
    c.ecx = c.eax * 4 + 0x4u;  // 002B7F3B lea ecx, [eax*4+0x04]
    Push(c, c.ecx);  // 002B7F42 push ecx
    CallAt(c, 0x00042C30, 0x002B7F48);  // 002B7F43 call 0x00042C30
    c.esp = c.esp + 0x4u;  // 002B7F48 add esp, 0x04
    if (c.eax == 0) goto loc_002B7F71;  // 002B7F4D jz 0x002B7F71
    W32(c.eax, c.edi);  // 002B7F4F mov [eax], edi
    c.edi = c.edi - 1u;  // 002B7F51 dec edi
    ua = c.edi;
    c.esi = c.eax + 0x4u;  // 002B7F52 lea esi, [eax+0x04]
    c.ebx = c.esi;  // 002B7F55 mov ebx, esi
    if (int32_t(ua) < 0) goto loc_002B7F73;  // 002B7F57 js 0x002B7F73
    c.edi = c.edi + 1u;  // 002B7F59 inc edi
    // 002B7F5A lea ebx, [ebx] (filler)
loc_002B7F60:
    Push(c, 0x0u);  // 002B7F60 push 0x00
    c.ecx = c.ebx;  // 002B7F62 mov ecx, ebx
    CallAt(c, 0x0011D5D0, 0x002B7F69);  // 002B7F64 call 0x0011D5D0
    c.ebx = c.ebx + 0xCu;  // 002B7F69 add ebx, 0x0C
    c.edi = c.edi - 1u;  // 002B7F6C dec edi
    if (c.edi != 0) goto loc_002B7F60;  // 002B7F6D jnz 0x002B7F60
    goto loc_002B7F73;  // 002B7F6F jmp 0x002B7F73
loc_002B7F71:
    c.esi = 0u;  // 002B7F71 xor esi, esi
loc_002B7F73:
    c.edx = R32(c.esp + 0x1064u);  // 002B7F73 mov edx, [esp+0x1064]
    W32(c.edx + 0x28u, c.esi);  // 002B7F7A mov [edx+0x28], esi
    c.eax = R32(c.ebp + 0x8u);  // 002B7F7D mov eax, [ebp+0x08]
    if (c.eax == 0) goto loc_002B8045;  // 002B7F82 jz 0x002B8045
    c.eax = R32(c.ebp + 0x4u);  // 002B7F88 mov eax, [ebp+0x04]
    c.edi = 0u;  // 002B7F8B xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_002B8045;  // 002B7F8F jle 0x002B8045
loc_002B7F95:
    c.eax = R32(c.ebp + c.edi * 8 + 0xCu);  // 002B7F95 mov eax, [ebp+edi*8+0x0C]
    c.ecx = R32(c.esp + c.eax * 4 + 0x60u);  // 002B7F99 mov ecx, [esp+eax*4+0x60]
    Push(c, c.ecx);  // 002B7F9D push ecx
    c.ecx = c.esi;  // 002B7F9E mov ecx, esi
    CallAt(c, 0x0011DD20, 0x002B7FA5);  // 002B7FA0 call 0x0011DD20
    c.edx = R32(c.ebp + c.edi * 8 + 0xCu);  // 002B7FA5 mov edx, [ebp+edi*8+0x0C]
    c.eax = R32(c.esp + c.edx * 4 + 0x60u);  // 002B7FA9 mov eax, [esp+edx*4+0x60]
    c.ecx = 0u;  // 002B7FAD xor ecx, ecx
    if (c.eax == 0) goto loc_002B7FE3;  // 002B7FB1 jz 0x002B7FE3
    c.edx = c.eax;  // 002B7FB3 mov edx, eax
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 002B7FB5 mov al, byte ptr [eax]
    if ((c.eax & 0xFF) == 0) goto loc_002B7FE3;  // 002B7FB9 jz 0x002B7FE3
    goto loc_002B7FC0;  // 002B7FBB jmp 0x002B7FC0
loc_002B7FC0:
    if (int8_t((c.eax & 0xFF)) < int8_t(0x41u)) goto loc_002B7FCA;  // 002B7FC2 jl 0x002B7FCA
    if (int8_t((c.eax & 0xFF)) > int8_t(0x5Au)) goto loc_002B7FCA;  // 002B7FC6 jnle 0x002B7FCA
    SetLow8(c.eax, (c.eax & 0xFF) + 0x20u);  // 002B7FC8 add al, 0x20
loc_002B7FCA:
    c.ebx = c.ecx;  // 002B7FCA mov ebx, ecx
    c.ebx = c.ebx >> 27u;  // 002B7FCC shr ebx, 0x1B
    c.ecx = c.ecx << 5u;  // 002B7FCF shl ecx, 0x05
    c.ebx = c.ebx | c.ecx;  // 002B7FD2 or ebx, ecx
    c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 002B7FD4 movsx eax, al
    c.ebx = c.ebx ^ c.eax;  // 002B7FD7 xor ebx, eax
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x1u)));  // 002B7FD9 mov al, byte ptr [edx+0x01]
    c.edx = c.edx + 1u;  // 002B7FDC inc edx
    ua = (c.eax & 0xFF);
    c.ecx = c.ebx;  // 002B7FDF mov ecx, ebx
    if (ua != 0) goto loc_002B7FC0;  // 002B7FE1 jnz 0x002B7FC0
loc_002B7FE3:
    W32(c.esi + 0x4u, c.ecx);  // 002B7FE3 mov [esi+0x04], ecx
    c.ecx = R32(c.esp + 0x1064u);  // 002B7FE6 mov ecx, [esp+0x1064]
    c.edx = R32(c.ecx + 0x24u);  // 002B7FED mov edx, [ecx+0x24]
    c.xmm[0].f[0] = float(int32_t(R32(c.ebp + c.edi * 8 + 0x10u)));  // 002B7FF0 cvtsi2ss xmm0, [ebp+edi*8+0x10]
    c.xmm[1].f[0] = float(int32_t(R32(c.edx + 0x44u)));  // 002B7FF6 cvtsi2ss xmm1, [edx+0x44]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002B7FFB divss xmm0, xmm1
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 002B7FFF movss [esi+0x08], xmm0
    c.eax = R32(c.ebp + 0x4u);  // 002B8004 mov eax, [ebp+0x04]
    c.edi = c.edi + 1u;  // 002B8007 inc edi
    c.esi = c.esi + 0xCu;  // 002B8008 add esi, 0x0C
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002B7F95;  // 002B800D jl 0x002B7F95
    goto loc_002B8045;  // 002B800F jmp 0x002B8045
loc_002B8011:
    c.ebx = R32(c.esp + 0x1064u);  // 002B8011 mov ebx, [esp+0x1064]
loc_002B8018:
    Push(c, 0x1Cu);  // 002B8018 push 0x1C
    CallAt(c, 0x00042C30, 0x002B801F);  // 002B801A call 0x00042C30
    c.esp = c.esp + 0x4u;  // 002B801F add esp, 0x04
    if (c.eax != 0) {  // 002B8024 jz 0x002B8040
        Push(c, 0x1DC00u);  // 002B8026 push 0x1DC00
        Push(c, 0x2u);  // 002B802B push 0x02
        c.esi = c.eax + 0x4u;  // 002B802D lea esi, [eax+0x04]
        Push(c, 0xCu);  // 002B8030 push 0x0C
        Push(c, c.esi);  // 002B8032 push esi
        W32(c.eax, 0x2u);  // 002B8033 mov dword ptr [eax], 0x02
        CallAt(c, 0x00011240, 0x002B803E);  // 002B8039 call 0x00011240
        goto loc_002B8042;  // 002B803E jmp 0x002B8042
    }
    c.esi = 0u;  // 002B8040 xor esi, esi
loc_002B8042:
    W32(c.ebx + 0x28u, c.esi);  // 002B8042 mov [ebx+0x28], esi
loc_002B8045:
    Push(c, 0x832B28u);  // 002B8045 push 0x832B28
    c.ecx = c.esi;  // 002B804A mov ecx, esi
    CallAt(c, 0x0011DD20, 0x002B8051);  // 002B804C call 0x0011DD20
    c.eax = 0u;  // 002B8051 xor eax, eax
    c.edx = 0x832B28u;  // 002B8053 mov edx, 0x832B28
    SetLow8(c.ecx, 0x65u);  // 002B8058 mov cl, 0x65
    // 002B805A lea ebx, [ebx] (filler)
loc_002B8060:
    if (int8_t((c.ecx & 0xFF)) < int8_t(0x41u)) goto loc_002B806D;  // 002B8063 jl 0x002B806D
    if (int8_t((c.ecx & 0xFF)) > int8_t(0x5Au)) goto loc_002B806D;  // 002B8068 jnle 0x002B806D
    SetLow8(c.ecx, (c.ecx & 0xFF) + 0x20u);  // 002B806A add cl, 0x20
loc_002B806D:
    c.edi = c.eax;  // 002B806D mov edi, eax
    c.eax = c.eax << 5u;  // 002B806F shl eax, 0x05
    c.edi = c.edi >> 27u;  // 002B8072 shr edi, 0x1B
    c.edi = c.edi | c.eax;  // 002B8075 or edi, eax
    c.eax = uint32_t(int32_t(int8_t((c.ecx & 0xFF))));  // 002B8077 movsx eax, cl
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x1u)));  // 002B807A mov cl, byte ptr [edx+0x01]
    c.eax = c.eax ^ c.edi;  // 002B807D xor eax, edi
    c.edx = c.edx + 1u;  // 002B807F inc edx
    if ((c.ecx & 0xFF) != 0) goto loc_002B8060;  // 002B8082 jnz 0x002B8060
    LoadSS(c, 0, R32(0x83EB20u));  // 002B8084 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esi + 0x4u, c.eax);  // 002B808C mov [esi+0x04], eax
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 002B808F movss [esi+0x08], xmm0
    c.ecx = R32(c.esi + 0xCu);  // 002B8094 mov ecx, [esi+0x0C]
    c.esi = c.esi + 0xCu;  // 002B8097 add esi, 0x0C
    if (c.ecx != 0) {  // 002B809C jz 0x002B80A9
        CallAt(c, 0x0011D5B0, 0x002B80A3);  // 002B809E call 0x0011D5B0
        W32(c.esi, 0x0u);  // 002B80A3 mov dword ptr [esi], 0x00
    }
    LoadSS(c, 0, R32(0x83EE54u));  // 002B80A9 movss xmm0, dword ptr [0x0083EE54]
    c.edi = Pop(c);  // 002B80B1 pop edi
    W32(c.esi + 0x4u, 0x0u);  // 002B80B2 mov dword ptr [esi+0x04], 0x00
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 002B80B9 movss [esi+0x08], xmm0
    c.esi = Pop(c);  // 002B80BE pop esi
    c.ebp = Pop(c);  // 002B80BF pop ebp
    c.ebx = Pop(c);  // 002B80C0 pop ebx
    c.esp = c.esp + 0x1050u;  // 002B80C1 add esp, 0x1050
    return Ret(c);  // 002B80C7 ret
}

// AnimTree_SetGoalWeightInternal (002C9940)
// AnimTree_SetGoalWeightInternal (node in edi, the anim's +4 in ebx; cdecl: goal weight, blend time, rate, force):
// the node's anim (allocated by 0x2c3ed0 unless the goal is 0 and not forced) heads for the goal (the root for 1 at
// once) with a blend time from the difference, a rate (+0x28), its note index -1; a synced parent given ebx takes its
// heaviest leaf (+0). eax 2 when it has none, else 0
void AnimTree_SetGoalWeightInternal(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ecx);  // 002C9940 push ecx
    c.ecx = R32(0x928588u);  // 002C9941 mov ecx, [0x00928588]
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.edi * 2 + 0x18u)));  // 002C9947 mov ax, word ptr [ecx+edi*2+0x18]
    ua = (c.eax & 0xFFFF);
    Push(c, c.esi);  // 002C994F push esi
    if (ua == 0) {  // 002C9950 jnz 0x002C9986
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 002C9952 movss xmm0, dword ptr [esp+0x0C]
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 002C995F lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002C9963 jp 0x002C9971
            SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 002C9965 mov al, byte ptr [esp+0x18]
            if ((c.eax & 0xFF) == 0) goto loc_002C9A72;  // 002C996B jz 0x002C9A72
        }
        Push(c, c.ecx);  // 002C9971 push ecx
        c.eax = c.edi;  // 002C9972 mov eax, edi
        CallAt(c, 0x002C3ED0, 0x002C9979);  // 002C9974 call 0x002C3ED0
        c.ecx = R32(0x928588u);  // 002C9979 mov ecx, [0x00928588]
        c.esp = c.esp + 0x4u;  // 002C997F add esp, 0x04
        c.esi = c.eax;  // 002C9982 mov esi, eax
        goto loc_002C9995;  // 002C9984 jmp 0x002C9995
    }
    c.eax = (c.eax & 0xFFFF);  // 002C9986 movzx eax, ax
    c.esi = c.eax + c.eax * 2;  // 002C9989 lea esi, [eax+eax*2]
    c.esi = c.esi << 4u;  // 002C998C shl esi, 0x04
    c.esi = c.esi + 0x965CF0u;  // 002C998F add esi, 0x965CF0
loc_002C9995:
    ua = c.edi;
    c.xmm[3] = X86Xmm{};  // 002C9997 xorps xmm3, xmm3
    if (ua == 0) {  // 002C999A jnz 0x002C99AC
        LoadSS(c, 0, R32(0x83EB20u));  // 002C999C movss xmm0, dword ptr [0x0083EB20]
        c.xmm[2] = c.xmm[3];  // 002C99A4 movaps xmm2, xmm3
        c.xmm[4] = c.xmm[0];  // 002C99A7 movaps xmm4, xmm0
        goto loc_002C99BE;  // 002C99AA jmp 0x002C99BE
    }
    LoadSS(c, 4, R32(c.esp + 0x14u));  // 002C99AC movss xmm4, dword ptr [esp+0x14]
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 002C99B2 movss xmm2, dword ptr [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002C99B8 movss xmm0, dword ptr [esp+0x0C]
loc_002C99BE:
    c.xmm[1] = c.xmm[0];  // 002C99BE movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x24u);  // 002C99C1 subss xmm1, [esi+0x24]
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 002C99C6 movss [esp+0x04], xmm1
    c.eax = R32(c.esp + 0x4u);  // 002C99CC mov eax, [esp+0x04]
    c.eax = c.eax & 0x7FFFFFFFu;  // 002C99D0 and eax, 0x7FFFFFFF
    W32(c.esp + 0x4u, c.eax);  // 002C99D5 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 002C99D9 movss xmm1, dword ptr [esp+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002C99DF mulss xmm1, xmm2
    LoadSS(c, 2, R32(0x83EB4Cu));  // 002C99E3 movss xmm2, dword ptr [0x0083EB4C]
    fa = c.xmm[2].f[0]; fb = c.xmm[1].f[0];
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 002C99EE movss [esi+0x20], xmm0
    W32(c.esi + 0x1Cu, c.xmm[1].u[0]);  // 002C99F3 movss [esi+0x1C], xmm1
    if (fa > fb) {  // 002C99F8 jbe 0x002C9A01
        W32(c.esi + 0x1Cu, c.xmm[3].u[0]);  // 002C99FA movss [esi+0x1C], xmm3
        goto loc_002C9A13;  // 002C99FF jmp 0x002C9A13
    }
    LoadSS(c, 1, R32(c.esi + 0x24u));  // 002C9A01 movss xmm1, dword ptr [esi+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[3].f[0]));  // 002C9A09 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002C9A18;  // 002C9A0D jp 0x002C9A18
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002C9A0F mulss xmm0, xmm2
loc_002C9A13:
    W32(c.esi + 0x24u, c.xmm[0].u[0]);  // 002C9A13 movss [esi+0x24], xmm0
loc_002C9A18:
    ua = c.ebx;
    W32(c.esi + 0x28u, c.xmm[4].u[0]);  // 002C9A1A movss [esi+0x28], xmm4
    if (int32_t(ua) != 0) {  // 002C9A1F jbe 0x002C9A24
        W32(c.esi + 0x4u, c.ebx);  // 002C9A21 mov [esi+0x04], ebx
    }
    W16(c.esi + 0x2u, uint16_t(0xFFFFu));  // 002C9A24 mov word ptr [esi+0x02], 0xFFFF
    c.ecx = R32(c.ecx + 0x8u);  // 002C9A2A mov ecx, [ecx+0x08]
    c.edx = R32(c.ecx + 0x4u);  // 002C9A2D mov edx, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 002C9A30 add ecx, 0x04
    ua = c.edi; ub = c.edx;
    c.eax = c.edi;  // 002C9A35 mov eax, edi
    if (ua >= ub) {  // 002C9A37 jb 0x002C9A3B
        c.eax = 0u;  // 002C9A39 xor eax, eax
    }
    c.edx = R32(c.ecx + 0x4u);  // 002C9A3B mov edx, [ecx+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002C9A3E imul eax, eax, 0x38
    c.eax = c.eax + c.edx;  // 002C9A41 add eax, edx
    if (c.ebx == 0) goto loc_002C9A6D;  // 002C9A45 jz 0x002C9A6D
    if (uint32_t(R16(c.eax + 0x20u)) == 0x0u) goto loc_002C9A6D;  // 002C9A4C jz 0x002C9A6D
    if ((uint32_t(R8(c.eax + 0x34u)) & 0x3u) == 0) goto loc_002C9A6D;  // 002C9A52 jz 0x002C9A6D
    Push(c, c.edi);  // 002C9A54 push edi
    CallAt(c, 0x002AEDB0, 0x002C9A5A);  // 002C9A55 call 0x002AEDB0
    c.esp = c.esp + 0x4u;  // 002C9A5A add esp, 0x04
    ua = (c.eax & 0xFFFF);
    W16(c.esi, uint16_t((c.eax & 0xFFFF)));  // 002C9A60 mov word ptr [esi], ax
    if (ua != 0) goto loc_002C9A72;  // 002C9A63 jnz 0x002C9A72
    c.eax = 0x2u;  // 002C9A65 mov eax, 0x02
    c.esi = Pop(c);  // 002C9A6A pop esi
    c.ecx = Pop(c);  // 002C9A6B pop ecx
    return Ret(c);  // 002C9A6C ret
loc_002C9A6D:
    W16(c.esi, uint16_t(0x0u));  // 002C9A6D mov word ptr [esi], 0x00
loc_002C9A72:
    c.eax = 0u;  // 002C9A72 xor eax, eax
    c.esi = Pop(c);  // 002C9A74 pop esi
    c.ecx = Pop(c);  // 002C9A75 pop ecx
    return Ret(c);  // 002C9A76 ret
}

// AnimTree_ClearNode (002C9A80): AnimTree_ClearNode_r of eax from 0
void AnimTree_ClearNode(X86Context& c) {
    Push(c, 0x0u);  // 002C9A80 push 0x00
    Push(c, c.eax);  // 002C9A82 push eax
    CallAt(c, 0x002C3AE0, 0x002C9A88);  // 002C9A83 call 0x002C3AE0
    c.esp = c.esp + 0x8u;  // 002C9A88 add esp, 0x08
    return Ret(c);  // 002C9A8B ret
}

// AnimTree_ClearChildGoalWeights (002C9A90)
// AnimTree_ClearChildGoalWeights (node in eax; cdecl: tree info, blend time): the blend time to 0 below 0x83eb4c
// (written back to its argument), then AnimTree_ClearGoalWeight_r on each child
void AnimTree_ClearChildGoalWeights(X86Context& c) {
    float fa = 0, fb = 0;
    LoadSS(c, 0, R32(0x83EB4Cu));  // 002C9A90 movss xmm0, dword ptr [0x0083EB4C]
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x8u);
    Push(c, c.ebx);  // 002C9A9D push ebx
    Push(c, c.ebp);  // 002C9A9E push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002C9A9F mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 002C9AA3 push esi
    Push(c, c.edi);  // 002C9AA4 push edi
    if (fa > fb) {  // 002C9AA5 jbe 0x002C9AB0
        c.xmm[0] = X86Xmm{};  // 002C9AA7 xorps xmm0, xmm0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002C9AAA movss [esp+0x18], xmm0
    }
    c.ecx = R32(c.ebp + 0x8u);  // 002C9AB0 mov ecx, [ebp+0x08]
    c.edx = R32(c.ecx + 0x4u);  // 002C9AB3 mov edx, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 002C9AB6 add ecx, 0x04
    if (c.eax >= c.edx) {  // 002C9ABB jb 0x002C9ABF
        c.eax = 0u;  // 002C9ABD xor eax, eax
    }
    c.edx = R32(c.ecx + 0x4u);  // 002C9ABF mov edx, [ecx+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002C9AC2 imul eax, eax, 0x38
    c.eax = c.eax + c.edx;  // 002C9AC5 add eax, edx
    c.edi = c.eax;  // 002C9AC7 mov edi, eax
    c.ebx = uint32_t(R16(c.edi + 0x20u));  // 002C9AC9 movzx ebx, word ptr [edi+0x20]
    c.esi = 0u;  // 002C9ACD xor esi, esi
    if (int32_t(c.ebx) <= 0) goto loc_002C9AED;  // 002C9AD1 jle 0x002C9AED
loc_002C9AD3:
    c.ecx = uint32_t(R16(c.edi + 0x36u));  // 002C9AD3 movzx ecx, word ptr [edi+0x36]
    c.eax = R32(c.esp + 0x18u);  // 002C9AD7 mov eax, [esp+0x18]
    Push(c, c.eax);  // 002C9ADB push eax
    c.ecx = c.ecx + c.esi;  // 002C9ADC add ecx, esi
    Push(c, c.ecx);  // 002C9ADE push ecx
    Push(c, c.ebp);  // 002C9ADF push ebp
    CallAt(c, 0x002C3E60, 0x002C9AE5);  // 002C9AE0 call 0x002C3E60
    c.esp = c.esp + 0xCu;  // 002C9AE5 add esp, 0x0C
    c.esi = c.esi + 1u;  // 002C9AE8 inc esi
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_002C9AD3;  // 002C9AEB jl 0x002C9AD3
loc_002C9AED:
    c.edi = Pop(c);  // 002C9AED pop edi
    c.esi = Pop(c);  // 002C9AEE pop esi
    c.ebp = Pop(c);  // 002C9AEF pop ebp
    c.ebx = Pop(c);  // 002C9AF0 pop ebx
    return Ret(c);  // 002C9AF1 ret
}

// AnimTree_ProcessNotetracks_r (002C9B80)
// AnimTree_ProcessNotetracks_r (cdecl: anim, node): the anim's notetracks through 0x2c45f0, then each child's with
// an anim of weight (+0x24) and goal weight (+0x20) other than 0, each call at the game's stack depth (esp the
// function's own). eax as the game's lahf and calls leave it
void AnimTree_ProcessNotetracks_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 002C9B80 mov eax, [esp+0x04]
    Push(c, c.ebx);  // 002C9B84 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 002C9B85 mov ebx, [esp+0x0C]
    Push(c, c.edi);  // 002C9B89 push edi
    Push(c, c.ebx);  // 002C9B8A push ebx
    Push(c, c.eax);  // 002C9B8B push eax
    CallAt(c, 0x002C45F0, 0x002C9B91);  // 002C9B8C call 0x002C45F0
    c.edi = 0u;  // 002C9B91 xor edi, edi
    c.esp = c.esp + 0x8u;  // 002C9B93 add esp, 0x08
    if (uint32_t(R16(c.ebx + 0x20u)) <= (c.edi & 0xFFFF)) goto loc_002C9C16;  // 002C9B9A jbe 0x002C9C16
    Push(c, c.ebp);  // 002C9B9C push ebp
    Push(c, c.esi);  // 002C9B9D push esi
    c.esi = R32(0x928588u);  // 002C9B9E mov esi, [0x00928588]
loc_002C9BA4:
    c.ecx = uint32_t(R16(c.ebx + 0x36u));  // 002C9BA4 movzx ecx, word ptr [ebx+0x36]
    c.ecx = c.ecx + c.edi;  // 002C9BA8 add ecx, edi
    SetLow16(c.eax, uint32_t(R16(c.esi + c.ecx * 2 + 0x18u)));  // 002C9BAA mov ax, word ptr [esi+ecx*2+0x18]
    if ((c.eax & 0xFFFF) == 0) goto loc_002C9C0B;  // 002C9BB2 jz 0x002C9C0B
    c.xmm[0] = X86Xmm{};  // 002C9BB4 xorps xmm0, xmm0
    c.eax = (c.eax & 0xFFFF);  // 002C9BB7 movzx eax, ax
    c.edx = c.eax + c.eax * 2;  // 002C9BBA lea edx, [eax+eax*2]
    c.edx = c.edx << 4u;  // 002C9BBD shl edx, 0x04
    c.edx = c.edx + 0x965CF0u;  // 002C9BC0 add edx, 0x965CF0
    LoadSS(c, 1, R32(c.edx + 0x24u));  // 002C9BC6 movss xmm1, dword ptr [edx+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002C9BCE lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002C9C0B;  // 002C9BD2 jnp 0x002C9C0B
    LoadSS(c, 1, R32(c.edx + 0x20u));  // 002C9BD4 movss xmm1, dword ptr [edx+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002C9BDC lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002C9C0B;  // 002C9BE0 jnp 0x002C9C0B
    c.esi = R32(c.esi + 0x8u);  // 002C9BE2 mov esi, [esi+0x08]
    c.ebp = R32(c.esi + 0x4u);  // 002C9BE5 mov ebp, [esi+0x04]
    c.esi = c.esi + 0x4u;  // 002C9BE8 add esi, 0x04
    ua = c.ecx; ub = c.ebp;
    c.eax = c.ecx;  // 002C9BED mov eax, ecx
    if (ua >= ub) {  // 002C9BEF jb 0x002C9BF3
        c.eax = 0u;  // 002C9BF1 xor eax, eax
    }
    c.ebp = R32(c.esi + 0x4u);  // 002C9BF3 mov ebp, [esi+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002C9BF6 imul eax, eax, 0x38
    c.eax = c.eax + c.ebp;  // 002C9BF9 add eax, ebp
    Push(c, c.eax);  // 002C9BFB push eax
    Push(c, c.edx);  // 002C9BFC push edx
    CallAt(c, 0x002C9B80, 0x002C9C02);  // 002C9BFD call 0x002C9B80
    c.esi = R32(0x928588u);  // 002C9C02 mov esi, [0x00928588]
    c.esp = c.esp + 0x8u;  // 002C9C08 add esp, 0x08
loc_002C9C0B:
    c.ecx = uint32_t(R16(c.ebx + 0x20u));  // 002C9C0B movzx ecx, word ptr [ebx+0x20]
    c.edi = c.edi + 1u;  // 002C9C0F inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_002C9BA4;  // 002C9C12 jl 0x002C9BA4
    c.esi = Pop(c);  // 002C9C14 pop esi
    c.ebp = Pop(c);  // 002C9C15 pop ebp
loc_002C9C16:
    c.edi = Pop(c);  // 002C9C16 pop edi
    c.ebx = Pop(c);  // 002C9C17 pop ebx
    return Ret(c);  // 002C9C18 ret
}

// AnimTree_BlendWeights_r (002C9C20)
// AnimTree_BlendWeights_r (cdecl: node; the tree info at 0x928588, the step at 0x92f550): the anim's time and loop
// count kept as the previous (+4, +0xa of the 0x965d00 entry), its weight (+0x14) moved toward its goal (+0x10) over
// the blend time left (+0xc; reached when the step covers it, a weight below 0x83efdc snapped to goal * 0x83eb4c),
// then the children's; an anim and subtree with no weight and no goal freed. eax as the game's lahf and calls leave it
void AnimTree_BlendWeights_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ecx);  // 002C9C20 push ecx
    c.edx = R32(0x928588u);  // 002C9C21 mov edx, [0x00928588]
    Push(c, c.ebx);  // 002C9C27 push ebx
    Push(c, c.esi);  // 002C9C28 push esi
    c.esi = R32(c.esp + 0x10u);  // 002C9C29 mov esi, [esp+0x10]
    c.ebx = 0u;  // 002C9C2D xor ebx, ebx
    SetLow16(c.ebx, uint32_t(R16(c.edx + c.esi * 2 + 0x18u)));  // 002C9C2F mov bx, word ptr [edx+esi*2+0x18]
    ua = (c.ebx & 0xFFFF);
    W32(c.esp + 0x8u, c.ebx);  // 002C9C37 mov [esp+0x08], ebx
    if (ua == 0) goto loc_002C9DB9;  // 002C9C3B jz 0x002C9DB9
    LoadSS(c, 1, R32(0x92F550u));  // 002C9C41 movss xmm1, dword ptr [0x0092F550]
    LoadSS(c, 2, R32(0x83EB4Cu));  // 002C9C49 movss xmm2, dword ptr [0x0083EB4C]
    c.xmm[3] = X86Xmm{};  // 002C9C51 xorps xmm3, xmm3
    c.ecx = (c.ebx & 0xFFFF);  // 002C9C54 movzx ecx, bx
    c.ecx = c.ecx + c.ecx * 2;  // 002C9C57 lea ecx, [ecx+ecx*2]
    c.ecx = c.ecx << 4u;  // 002C9C5A shl ecx, 0x04
    c.ecx = c.ecx + 0x965D00u;  // 002C9C5D add ecx, 0x965D00
    c.eax = R32(c.ecx);  // 002C9C63 mov eax, [ecx]
    W32(c.ecx + 0x4u, c.eax);  // 002C9C65 mov [ecx+0x04], eax
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x8u)));  // 002C9C68 mov ax, word ptr [ecx+0x08]
    c.xmm[0] = c.xmm[1];  // 002C9C6C movaps xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002C9C6F addss xmm0, xmm2
    fa = c.xmm[0].f[0]; fb = F(c.ecx + 0xCu);
    W16(c.ecx + 0xAu, uint16_t((c.eax & 0xFFFF)));  // 002C9C77 mov word ptr [ecx+0x0A], ax
    if (fa > fb) {  // 002C9C7B jbe 0x002C9C8A
        c.eax = R32(c.ecx + 0x10u);  // 002C9C7D mov eax, [ecx+0x10]
        W32(c.ecx + 0x14u, c.eax);  // 002C9C80 mov [ecx+0x14], eax
        W32(c.ecx + 0xCu, c.xmm[3].u[0]);  // 002C9C83 movss [ecx+0x0C], xmm3
        goto loc_002C9CD0;  // 002C9C88 jmp 0x002C9CD0
    }
    LoadSS(c, 0, R32(c.ecx + 0x10u));  // 002C9C8A movss xmm0, dword ptr [ecx+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x14u);  // 002C9C8F subss xmm0, [ecx+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.ecx + 0xCu);  // 002C9C94 divss xmm0, [ecx+0x0C]
    LoadSS(c, 4, R32(0x83EFDCu));  // 002C9C99 movss xmm4, dword ptr [0x0083EFDC]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002C9CA1 mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ecx + 0x14u));  // 002C9CA5 addss xmm0, [ecx+0x14]
    fa = c.xmm[4].f[0]; fb = c.xmm[0].f[0];
    W32(c.ecx + 0x14u, c.xmm[0].u[0]);  // 002C9CAD movss [ecx+0x14], xmm0
    if (fa > fb) {  // 002C9CB2 jbe 0x002C9CC2
        LoadSS(c, 0, R32(c.ecx + 0x10u));  // 002C9CB4 movss xmm0, dword ptr [ecx+0x10]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002C9CB9 mulss xmm0, xmm2
        W32(c.ecx + 0x14u, c.xmm[0].u[0]);  // 002C9CBD movss [ecx+0x14], xmm0
    }
    LoadSS(c, 0, R32(c.ecx + 0xCu));  // 002C9CC2 movss xmm0, dword ptr [ecx+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002C9CC7 subss xmm0, xmm1
    W32(c.ecx + 0xCu, c.xmm[0].u[0]);  // 002C9CCB movss [ecx+0x0C], xmm0
loc_002C9CD0:
    c.edx = R32(c.edx + 0x8u);  // 002C9CD0 mov edx, [edx+0x08]
    c.edx = c.edx + 0x4u;  // 002C9CD3 add edx, 0x04
    Push(c, c.edi);  // 002C9CD6 push edi
    ua = c.esi; ub = R32(c.edx);
    c.eax = c.esi;  // 002C9CD9 mov eax, esi
    if (ua >= ub) {  // 002C9CDB jb 0x002C9CDF
        c.eax = 0u;  // 002C9CDD xor eax, eax
    }
    c.edi = R32(c.edx + 0x4u);  // 002C9CDF mov edi, [edx+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002C9CE2 imul eax, eax, 0x38
    LoadSS(c, 0, R32(c.ecx + 0x14u));  // 002C9CE5 movss xmm0, dword ptr [ecx+0x14]
    c.eax = c.eax + c.edi;  // 002C9CEA add eax, edi
    Push(c, c.ebp);  // 002C9CEC push ebp
    c.ebp = c.eax;  // 002C9CED mov ebp, eax
    c.edi = uint32_t(R16(c.ebp + 0x20u));  // 002C9CEF movzx edi, word ptr [ebp+0x20]
    if (c.edi == 0) {  // 002C9CF5 jnz 0x002C9D36
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 002C9CFA lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002C9DB7;  // 002C9CFE jp 0x002C9DB7
        LoadSS(c, 0, R32(c.ecx + 0x10u));  // 002C9D04 movss xmm0, dword ptr [ecx+0x10]
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 002C9D0C lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002C9DB7;  // 002C9D10 jp 0x002C9DB7
        Push(c, c.ebx);  // 002C9D16 push ebx
        c.ebx = R32(0x928588u);  // 002C9D17 mov ebx, [0x00928588]
        CallAt(c, 0x002BFAD0, 0x002C9D22);  // 002C9D1D call 0x002BFAD0
        c.ecx = R32(0x928588u);  // 002C9D22 mov ecx, [0x00928588]
        c.esp = c.esp + 0x4u;  // 002C9D28 add esp, 0x04
        c.ebp = Pop(c);  // 002C9D2B pop ebp
        W16(c.ecx + c.esi * 2 + 0x18u, uint16_t((c.edi & 0xFFFF)));  // 002C9D2C mov word ptr [ecx+esi*2+0x18], di
        c.edi = Pop(c);  // 002C9D31 pop edi
        c.esi = Pop(c);  // 002C9D32 pop esi
        c.ebx = Pop(c);  // 002C9D33 pop ebx
        c.ecx = Pop(c);  // 002C9D34 pop ecx
        return Ret(c);  // 002C9D35 ret
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 002C9D39 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002C9D9D;  // 002C9D3D jp 0x002C9D9D
    LoadSS(c, 0, R32(c.ecx + 0x10u));  // 002C9D3F movss xmm0, dword ptr [ecx+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 002C9D47 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002C9D9D;  // 002C9D4B jp 0x002C9D9D
    SetLow8(c.ebx, 0u);  // 002C9D4D xor bl, bl
    c.esi = 0u;  // 002C9D4F xor esi, esi
    if (int32_t(c.edi) <= 0) goto loc_002C9D73;  // 002C9D53 jle 0x002C9D73
loc_002C9D55:
    c.edx = uint32_t(R16(c.ebp + 0x36u));  // 002C9D55 movzx edx, word ptr [ebp+0x36]
    c.edx = c.edx + c.esi;  // 002C9D59 add edx, esi
    Push(c, c.edx);  // 002C9D5B push edx
    CallAt(c, 0x002C48C0, 0x002C9D61);  // 002C9D5C call 0x002C48C0
    c.esp = c.esp + 0x4u;  // 002C9D61 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 002C9D66 jz 0x002C9D6A
        SetLow8(c.ebx, 0x1u);  // 002C9D68 mov bl, 0x01
    }
    c.esi = c.esi + 1u;  // 002C9D6A inc esi
    if (int32_t(c.esi) < int32_t(c.edi)) goto loc_002C9D55;  // 002C9D6D jl 0x002C9D55
    if ((c.ebx & 0xFF) != 0) goto loc_002C9DB7;  // 002C9D71 jnz 0x002C9DB7
loc_002C9D73:
    c.eax = R32(c.esp + 0x10u);  // 002C9D73 mov eax, [esp+0x10]
    c.ebx = R32(0x928588u);  // 002C9D77 mov ebx, [0x00928588]
    Push(c, c.eax);  // 002C9D7D push eax
    CallAt(c, 0x002BFAD0, 0x002C9D83);  // 002C9D7E call 0x002BFAD0
    c.ecx = R32(0x928588u);  // 002C9D83 mov ecx, [0x00928588]
    c.edx = R32(c.esp + 0x1Cu);  // 002C9D89 mov edx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 002C9D8D add esp, 0x04
    c.ebp = Pop(c);  // 002C9D90 pop ebp
    c.edi = Pop(c);  // 002C9D91 pop edi
    c.esi = Pop(c);  // 002C9D92 pop esi
    W16(c.ecx + c.edx * 2 + 0x18u, uint16_t(0x0u));  // 002C9D93 mov word ptr [ecx+edx*2+0x18], 0x00
    c.ebx = Pop(c);  // 002C9D9A pop ebx
    c.ecx = Pop(c);  // 002C9D9B pop ecx
    return Ret(c);  // 002C9D9C ret
loc_002C9D9D:
    c.esi = 0u;  // 002C9D9D xor esi, esi
    if (int32_t(c.edi) <= 0) goto loc_002C9DB7;  // 002C9DA1 jle 0x002C9DB7
loc_002C9DA3:
    c.eax = uint32_t(R16(c.ebp + 0x36u));  // 002C9DA3 movzx eax, word ptr [ebp+0x36]
    c.eax = c.eax + c.esi;  // 002C9DA7 add eax, esi
    Push(c, c.eax);  // 002C9DA9 push eax
    CallAt(c, 0x002C9C20, 0x002C9DAF);  // 002C9DAA call 0x002C9C20
    c.esp = c.esp + 0x4u;  // 002C9DAF add esp, 0x04
    c.esi = c.esi + 1u;  // 002C9DB2 inc esi
    if (int32_t(c.esi) < int32_t(c.edi)) goto loc_002C9DA3;  // 002C9DB5 jl 0x002C9DA3
loc_002C9DB7:
    c.ebp = Pop(c);  // 002C9DB7 pop ebp
    c.edi = Pop(c);  // 002C9DB8 pop edi
loc_002C9DB9:
    c.esi = Pop(c);  // 002C9DB9 pop esi
    c.ebx = Pop(c);  // 002C9DBA pop ebx
    c.ecx = Pop(c);  // 002C9DBB pop ecx
    return Ret(c);  // 002C9DBC ret
}

// Cbuf_AddText_832B98 (002C9DC0): the command text 0x832B98 added (Cbuf_AddText)
void Cbuf_AddText_832B98(X86Context& c) {
    c.eax = 0x832B98u;  // 002C9DC0 mov eax, 0x832B98
    return Jump(c, 0x002AABB0);  // 002C9DC5 jmp 0x002AABB0
}

// Cbuf_AddText_832BB8 (002C9DD0): the command text 0x832BB8 added (Cbuf_AddText)
void Cbuf_AddText_832BB8(X86Context& c) {
    c.eax = 0x832BB8u;  // 002C9DD0 mov eax, 0x832BB8
    return Jump(c, 0x002AABB0);  // 002C9DD5 jmp 0x002AABB0
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00249AE0) { decomp::exact::AnimTree_HasAnimEnded(ctx); }
DECOMP_FUNC(002A8330) { decomp::exact::AnimData_FindNotetrack(ctx); }
DECOMP_FUNC(002B7AD0) { decomp::exact::AnimTree_MarkSync_r(ctx); }
DECOMP_FUNC(002B7DE0) { decomp::exact::AnimInfo_SetName(ctx); }
DECOMP_FUNC(002B7E40) { decomp::exact::XAnim_BuildNotetracks(ctx); }
DECOMP_FUNC(002C9940) { decomp::exact::AnimTree_SetGoalWeightInternal(ctx); }
DECOMP_FUNC(002C9A80) { decomp::exact::AnimTree_ClearNode(ctx); }
DECOMP_FUNC(002C9A90) { decomp::exact::AnimTree_ClearChildGoalWeights(ctx); }
DECOMP_FUNC(002C9B80) { decomp::exact::AnimTree_ProcessNotetracks_r(ctx); }
DECOMP_FUNC(002C9C20) { decomp::exact::AnimTree_BlendWeights_r(ctx); }
DECOMP_FUNC(002C9DC0) { decomp::exact::Cbuf_AddText_832B98(ctx); }
DECOMP_FUNC(002C9DD0) { decomp::exact::Cbuf_AddText_832BB8(ctx); }
