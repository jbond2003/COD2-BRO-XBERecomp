// client/movie_vid: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// MovieVid_ReadMotionDelta (000CEA00)
void MovieVid_ReadMotionDelta(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = c.ecx;  // 000CEA00 mov eax, ecx
    c.ecx = R32(c.eax + 0x14Cu);  // 000CEA02 mov ecx, [eax+0x14C]
    if (int32_t(c.ecx) < 0) {  // 000CEA0A jns 0x000CEA1F
        c.ecx = c.ecx + c.ecx;  // 000CEA0C add ecx, ecx
        W32(c.eax + 0x14Cu, c.ecx);  // 000CEA0E mov [eax+0x14C], ecx
        W32(c.eax + 0x150u, R32(c.eax + 0x150u) + 1u);  // 000CEA14 inc [eax+0x150]
        c.eax = 0u;  // 000CEA1A xor eax, eax
        return Ret(c, 0x4);  // 000CEA1C ret 0x04
    }
    ua = c.ecx; ub = 0xC000000u;
    Push(c, c.ebx);  // 000CEA25 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 000CEA26 mov ebx, [esp+0x08]
    Push(c, c.ebp);  // 000CEA2A push ebp
    Push(c, c.esi);  // 000CEA2B push esi
    Push(c, c.edi);  // 000CEA2C push edi
    if (ua >= ub) {  // 000CEA2D jb 0x000CEA9E
        c.ebp = R32(c.eax + 0x150u);  // 000CEA2F mov ebp, [eax+0x150]
        c.ecx = c.ecx >> 28u;  // 000CEA35 shr ecx, 0x1C
        c.edx = uint32_t(R8(c.ecx * 2 + 0x7CEA28u));  // 000CEA38 movzx edx, byte ptr [ecx*2+0x7CEA28]
        c.esi = c.ecx * 2 + 0x7CEA28u;  // 000CEA40 lea esi, [ecx*2+0x7CEA28]
        c.ecx = c.ebx;  // 000CEA47 mov ecx, ebx
        c.edx = c.edx << (c.ecx & 31);  // 000CEA49 shl edx, cl
        c.ecx = uint32_t(R8(c.esi + 0x1u));  // 000CEA4B movzx ecx, byte ptr [esi+0x01]
        c.ecx = c.ecx + c.ebx * 1 + 0x1u;  // 000CEA4F lea ecx, [ecx+ebx*1+0x01]
        c.ebp = c.ebp + c.ecx;  // 000CEA53 add ebp, ecx
        W32(c.eax + 0x150u, c.ebp);  // 000CEA55 mov [eax+0x150], ebp
        SetLow8(c.ecx, uint32_t(R8(c.esi + 0x1u)));  // 000CEA5B mov cl, byte ptr [esi+0x01]
        c.ebp = R32(c.eax + 0x14Cu);  // 000CEA5E mov ebp, [eax+0x14C]
        c.ebp = c.ebp << (c.ecx & 31);  // 000CEA64 shl ebp, cl
        c.edx = c.edx + 1u;  // 000CEA66 inc edx
        c.edi = c.ebp;  // 000CEA67 mov edi, ebp
        c.edi = uint32_t(int32_t(c.edi) >> 31u);  // 000CEA69 sar edi, 0x1F
        ua = c.ebx;
        c.esi = c.ebp + c.ebp * 1;  // 000CEA6E lea esi, [ebp+ebp*1]
        W32(c.eax + 0x14Cu, c.esi);  // 000CEA72 mov [eax+0x14C], esi
        if (ua != 0) {  // 000CEA78 jz 0x000CEA87
            c.ecx = 0x20u;  // 000CEA7A mov ecx, 0x20
            c.ecx = c.ecx - c.ebx;  // 000CEA7F sub ecx, ebx
            c.ebp = c.esi;  // 000CEA81 mov ebp, esi
            c.ebp = c.ebp >> (c.ecx & 31);  // 000CEA83 shr ebp, cl
            c.edx = c.edx + c.ebp;  // 000CEA85 add edx, ebp
        }
        c.ecx = c.ebx;  // 000CEA87 mov ecx, ebx
        c.esi = c.esi << (c.ecx & 31);  // 000CEA89 shl esi, cl
        W32(c.eax + 0x14Cu, c.esi);  // 000CEA8B mov [eax+0x14C], esi
        c.eax = c.edi;  // 000CEA91 mov eax, edi
        c.eax = c.eax ^ c.edx;  // 000CEA93 xor eax, edx
        c.eax = c.eax - c.edi;  // 000CEA95 sub eax, edi
        c.edi = Pop(c);  // 000CEA97 pop edi
        c.esi = Pop(c);  // 000CEA98 pop esi
        c.ebp = Pop(c);  // 000CEA99 pop ebp
        c.ebx = Pop(c);  // 000CEA9A pop ebx
        return Ret(c, 0x4);  // 000CEA9B ret 0x04
    }
    c.edi = R32(c.eax + 0x150u);  // 000CEA9E mov edi, [eax+0x150]
    c.ecx = c.ecx >> 22u;  // 000CEAA4 shr ecx, 0x16
    c.edx = uint32_t(R8(c.ecx * 2 + 0x7CEA38u));  // 000CEAA7 movzx edx, byte ptr [ecx*2+0x7CEA38]
    c.esi = c.ecx * 2 + 0x7CEA38u;  // 000CEAAF lea esi, [ecx*2+0x7CEA38]
    c.ecx = c.ebx;  // 000CEAB6 mov ecx, ebx
    c.edx = c.edx << (c.ecx & 31);  // 000CEAB8 shl edx, cl
    c.ecx = uint32_t(R8(c.esi + 0x1u));  // 000CEABA movzx ecx, byte ptr [esi+0x01]
    c.edx = c.edx + 1u;  // 000CEABE inc edx
    c.ecx = c.ecx + 1u;  // 000CEABF inc ecx
    c.edi = c.edi + c.ecx;  // 000CEAC0 add edi, ecx
    W32(c.eax + 0x150u, c.edi);  // 000CEAC2 mov [eax+0x150], edi
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x1u)));  // 000CEAC8 mov cl, byte ptr [esi+0x01]
    c.edi = R32(c.eax + 0x14Cu);  // 000CEACB mov edi, [eax+0x14C]
    c.edi = c.edi << (c.ecx & 31);  // 000CEAD1 shl edi, cl
    c.esi = c.edi;  // 000CEAD3 mov esi, edi
    c.edi = c.edi + c.edi;  // 000CEAD5 add edi, edi
    c.esi = uint32_t(int32_t(c.esi) >> 31u);  // 000CEAD7 sar esi, 0x1F
    ua = c.ebx;
    W32(c.eax + 0x14Cu, c.edi);  // 000CEADC mov [eax+0x14C], edi
    if (ua != 0) {  // 000CEAE2 jz 0x000CEB69
        c.ecx = R32(c.eax + 0x150u);  // 000CEAE8 mov ecx, [eax+0x150]
        if (int32_t(c.ecx) > 0) {  // 000CEAF0 jle 0x000CEB3E
            c.ecx = R32(c.eax + 0x140u);  // 000CEAF2 mov ecx, [eax+0x140]
            c.ebp = uint32_t(R8(c.ecx + 0x1u));  // 000CEAF8 movzx ebp, byte ptr [ecx+0x01]
            c.ecx = uint32_t(R8(c.ecx));  // 000CEAFC movzx ecx, byte ptr [ecx]
            c.ecx = c.ecx ^ 0xA6u;  // 000CEAFF xor ecx, 0xA6
            c.ecx = c.ecx << 8u;  // 000CEB05 shl ecx, 0x08
            c.ebp = c.ebp ^ 0xA6u;  // 000CEB08 xor ebp, 0xA6
            c.ebp = c.ebp | c.ecx;  // 000CEB0E or ebp, ecx
            c.ecx = R32(c.eax + 0x150u);  // 000CEB10 mov ecx, [eax+0x150]
            c.ebp = c.ebp << (c.ecx & 31);  // 000CEB16 shl ebp, cl
            c.ecx = R32(c.eax + 0x140u);  // 000CEB18 mov ecx, [eax+0x140]
            c.ecx = c.ecx + 0x2u;  // 000CEB1E add ecx, 0x02
            W32(c.eax + 0x140u, c.ecx);  // 000CEB21 mov [eax+0x140], ecx
            c.ecx = R32(c.eax + 0x150u);  // 000CEB27 mov ecx, [eax+0x150]
            c.ebp = c.ebp | c.edi;  // 000CEB2D or ebp, edi
            c.ecx = c.ecx + 0xFFFFFFF0u;  // 000CEB2F add ecx, 0xFFFFFFF0
            W32(c.eax + 0x14Cu, c.ebp);  // 000CEB32 mov [eax+0x14C], ebp
            W32(c.eax + 0x150u, c.ecx);  // 000CEB38 mov [eax+0x150], ecx
        }
        c.edi = R32(c.eax + 0x14Cu);  // 000CEB3E mov edi, [eax+0x14C]
        c.ecx = 0x20u;  // 000CEB44 mov ecx, 0x20
        c.ecx = c.ecx - c.ebx;  // 000CEB49 sub ecx, ebx
        c.ebp = c.edi;  // 000CEB4B mov ebp, edi
        c.ebp = c.ebp >> (c.ecx & 31);  // 000CEB4D shr ebp, cl
        c.ecx = c.ebx;  // 000CEB4F mov ecx, ebx
        c.edi = c.edi << (c.ecx & 31);  // 000CEB51 shl edi, cl
        c.ecx = R32(c.eax + 0x150u);  // 000CEB53 mov ecx, [eax+0x150]
        c.edx = c.edx + c.ebp;  // 000CEB59 add edx, ebp
        c.ecx = c.ecx + c.ebx;  // 000CEB5B add ecx, ebx
        W32(c.eax + 0x14Cu, c.edi);  // 000CEB5D mov [eax+0x14C], edi
        W32(c.eax + 0x150u, c.ecx);  // 000CEB63 mov [eax+0x150], ecx
    }
    c.eax = c.esi;  // 000CEB69 mov eax, esi
    c.edi = Pop(c);  // 000CEB6B pop edi
    c.eax = c.eax ^ c.edx;  // 000CEB6C xor eax, edx
    c.eax = c.eax - c.esi;  // 000CEB6E sub eax, esi
    c.esi = Pop(c);  // 000CEB70 pop esi
    c.ebp = Pop(c);  // 000CEB71 pop ebp
    c.ebx = Pop(c);  // 000CEB72 pop ebx
    return Ret(c, 0x4);  // 000CEB73 ret 0x04
}

// Movie_GetFrameTexture (000CF100)
void Movie_GetFrameTexture(X86Context& c) {
    c.eax = R32(c.ecx + 0x30u);  // 000CF100 mov eax, [ecx+0x30]
    return Ret(c);  // 000CF103 ret
}

// Movie_QueueReads (000CF1E0)
void Movie_QueueReads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x28u;  // 000CF1E0 sub esp, 0x28
    Push(c, c.ebx);  // 000CF1E3 push ebx
    c.ebx = 0u;  // 000CF1E4 xor ebx, ebx
    Push(c, c.esi);  // 000CF1E6 push esi
    c.esi = c.ecx;  // 000CF1E7 mov esi, ecx
    c.ecx = R32(c.esi + 0x80u);  // 000CF1E9 mov ecx, [esi+0x80]
    c.edx = R32(c.esi + 0x84u);  // 000CF1EF mov edx, [esi+0x84]
    c.eax = c.eax | 0xFFFFFFFFu;  // 000CF1F5 or eax, 0xFFFFFFFF
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0x8u, c.eax);  // 000CF1FA mov [esp+0x08], eax
    W32(c.esp + 0xCu, c.ebx);  // 000CF1FE mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 000CF202 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.eax);  // 000CF206 mov [esp+0x14], eax
    W32(c.esp + 0x18u, 0x2u);  // 000CF20A mov dword ptr [esp+0x18], 0x02
    W32(c.esp + 0x1Cu, c.ebx);  // 000CF212 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 000CF216 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 000CF21A mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 000CF21E mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 000CF222 mov [esp+0x2C], ebx
    if (ua == ub) goto loc_000CF2FF;  // 000CF226 jz 0x000CF2FF
    Push(c, c.edi);  // 000CF22C push edi
    goto loc_000CF240;  // 000CF22D jmp 0x000CF240
loc_000CF22F:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000CF22F or eax, 0xFFFFFFFF
    goto loc_000CF240;  // 000CF232 jmp 0x000CF240
loc_000CF240:
    c.edx = R32(c.esi + 0x80u);  // 000CF240 mov edx, [esi+0x80]
    if (R32(c.esi + c.edx * 4 + 0x58u) != c.eax) goto loc_000CF2FE;  // 000CF24A jnz 0x000CF2FE
    c.eax = R32(c.esi + 0x54u);  // 000CF250 mov eax, [esi+0x54]
    c.ecx = R32(c.esi + 0x7Cu);  // 000CF253 mov ecx, [esi+0x7C]
    W32(c.esp + 0xCu, c.eax);  // 000CF256 mov [esp+0x0C], eax
    c.eax = R32(c.esi + 0x50u);  // 000CF25A mov eax, [esi+0x50]
    c.eax = c.eax + c.ecx;  // 000CF25D add eax, ecx
    ua = c.ecx; ub = c.ebx;
    W32(c.esp + 0x10u, c.ebx);  // 000CF261 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, 0xCF820u);  // 000CF265 mov dword ptr [esp+0x14], 0xCF820
    W32(c.esp + 0x18u, c.ebx);  // 000CF26D mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, 0x2u);  // 000CF271 mov dword ptr [esp+0x1C], 0x02
    W32(c.esp + 0x20u, c.eax);  // 000CF279 mov [esp+0x20], eax
    c.eax = R32(c.esi + c.edx * 4 + 0x20u);  // 000CF27D mov eax, [esi+edx*4+0x20]
    W32(c.esp + 0x24u, c.eax);  // 000CF281 mov [esp+0x24], eax
    W32(c.esp + 0x2Cu, c.ebx);  // 000CF285 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.esi);  // 000CF289 mov [esp+0x30], esi
    if (ua == ub) {  // 000CF28D jnz 0x000CF295
        W32(c.esi + 0x8Cu, c.edx);  // 000CF28F mov [esi+0x8C], edx
    }
    c.eax = R32(c.esi + 0x78u);  // 000CF295 mov eax, [esi+0x78]
    c.edi = R32(c.esi + 0x14u);  // 000CF298 mov edi, [esi+0x14]
    c.eax = c.eax - c.ecx;  // 000CF29B sub eax, ecx
    if (c.eax > c.edi) {  // 000CF29F jbe 0x000CF2AC
        c.ecx = c.ecx + c.edi;  // 000CF2A1 add ecx, edi
        W32(c.esp + 0x28u, c.edi);  // 000CF2A3 mov [esp+0x28], edi
        W32(c.esi + 0x7Cu, c.ecx);  // 000CF2A7 mov [esi+0x7C], ecx
        goto loc_000CF2C9;  // 000CF2AA jmp 0x000CF2C9
    }
    W32(c.esi + 0x94u, c.eax);  // 000CF2AC mov [esi+0x94], eax
    c.eax = c.eax + 0x7FFu;  // 000CF2B2 add eax, 0x7FF
    c.eax = c.eax & 0xFFFFF800u;  // 000CF2B7 and eax, 0xFFFFF800
    W32(c.esi + 0x90u, c.edx);  // 000CF2BC mov [esi+0x90], edx
    W32(c.esi + 0x7Cu, c.ebx);  // 000CF2C2 mov [esi+0x7C], ebx
    W32(c.esp + 0x28u, c.eax);  // 000CF2C5 mov [esp+0x28], eax
loc_000CF2C9:
    c.ecx = c.esp + 0xCu;  // 000CF2C9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 000CF2CD push ecx
    CallAt(c, 0x000C9F70, 0x000CF2D3);  // 000CF2CE call 0x000C9F70
    c.edx = R32(c.esi + 0x80u);  // 000CF2D3 mov edx, [esi+0x80]
    W32(c.esi + c.edx * 4 + 0x58u, c.eax);  // 000CF2D9 mov [esi+edx*4+0x58], eax
    c.eax = R32(c.esi + 0x80u);  // 000CF2DD mov eax, [esi+0x80]
    c.esp = c.esp + 0x4u;  // 000CF2E3 add esp, 0x04
    c.eax = c.eax + 1u;  // 000CF2E6 inc eax
    c.eax = c.eax & 0x3u;  // 000CF2E7 and eax, 0x03
    c.ecx = c.eax;  // 000CF2EA mov ecx, eax
    W32(c.esi + 0x80u, c.eax);  // 000CF2EC mov [esi+0x80], eax
    if (c.ecx != R32(c.esi + 0x84u)) goto loc_000CF22F;  // 000CF2F8 jnz 0x000CF22F
loc_000CF2FE:
    c.edi = Pop(c);  // 000CF2FE pop edi
loc_000CF2FF:
    c.esi = Pop(c);  // 000CF2FF pop esi
    c.ebx = Pop(c);  // 000CF300 pop ebx
    c.esp = c.esp + 0x28u;  // 000CF301 add esp, 0x28
    return Ret(c);  // 000CF304 ret
}

// Movie_FetchBytes (000CF550)
void Movie_FetchBytes(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000CF550 push ebp
    c.ebp = c.ecx;  // 000CF551 mov ebp, ecx
    c.eax = R32(c.ebp + 0x84u);  // 000CF553 mov eax, [ebp+0x84]
    if (c.eax != R32(c.ebp + 0x88u)) {  // 000CF55F jz 0x000CF579
        W8(c.eax + c.ebp * 1 + 0x68u, uint8_t(0x0u));  // 000CF561 mov byte ptr [eax+ebp*1+0x68], 0x00
        c.eax = R32(c.ebp + 0x88u);  // 000CF566 mov eax, [ebp+0x88]
        c.ecx = c.ebp;  // 000CF56C mov ecx, ebp
        W32(c.ebp + 0x84u, c.eax);  // 000CF56E mov [ebp+0x84], eax
        CallAt(c, 0x000CF1E0, 0x000CF579);  // 000CF574 call 0x000CF1E0
    }
    c.eax = R32(c.ebp + 0x84u);  // 000CF579 mov eax, [ebp+0x84]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebp * 1 + 0x68u)));  // 000CF57F mov cl, byte ptr [eax+ebp*1+0x68]
    if ((c.ecx & 0xFF) == 0) {  // 000CF585 jnz 0x000CF58D
        SetLow8(c.eax, 0u);  // 000CF587 xor al, al
        c.ebp = Pop(c);  // 000CF589 pop ebp
        return Ret(c, 0x8);  // 000CF58A ret 0x08
    }
    Push(c, c.ebx);  // 000CF58D push ebx
    c.ebx = R32(c.ebp + 0x90u);  // 000CF58E mov ebx, [ebp+0x90]
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 000CF596 push esi
    c.esi = R32(c.ebp + 0x144u);  // 000CF597 mov esi, [ebp+0x144]
    Push(c, c.edi);  // 000CF59D push edi
    c.edi = R32(c.ebp + c.eax * 4 + 0x20u);  // 000CF59E mov edi, [ebp+eax*4+0x20]
    if (ua != ub) {  // 000CF5A2 jz 0x000CF5A9
        c.edx = R32(c.ebp + 0x14u);  // 000CF5A4 mov edx, [ebp+0x14]
        goto loc_000CF5AF;  // 000CF5A7 jmp 0x000CF5AF
    }
    c.edx = R32(c.ebp + 0x94u);  // 000CF5A9 mov edx, [ebp+0x94]
loc_000CF5AF:
    c.ecx = R32(c.esp + 0x14u);  // 000CF5AF mov ecx, [esp+0x14]
    c.edx = c.edx - c.esi;  // 000CF5B3 sub edx, esi
    c.edx = c.edx + c.edi;  // 000CF5B5 add edx, edi
    if (int32_t(c.ecx) <= int32_t(c.edx)) {  // 000CF5B9 jnle 0x000CF5DE
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 000CF5BB mov al, byte ptr [esp+0x18]
        ua = (c.eax & 0xFF);
        W32(c.ebp + 0x140u, c.esi);  // 000CF5C1 mov [ebp+0x140], esi
        if (ua == 0) goto loc_000CF742;  // 000CF5C7 jz 0x000CF742
        c.esi = c.esi + c.ecx;  // 000CF5CD add esi, ecx
        c.edi = Pop(c);  // 000CF5CF pop edi
        W32(c.ebp + 0x144u, c.esi);  // 000CF5D0 mov [ebp+0x144], esi
        c.esi = Pop(c);  // 000CF5D6 pop esi
        c.ebx = Pop(c);  // 000CF5D7 pop ebx
        SetLow8(c.eax, 0x1u);  // 000CF5D8 mov al, 0x01
        c.ebp = Pop(c);  // 000CF5DA pop ebp
        return Ret(c, 0x8);  // 000CF5DB ret 0x08
    }
    c.ecx = c.eax + 0x1u;  // 000CF5DE lea ecx, [eax+0x01]
    c.ecx = c.ecx & 0x3u;  // 000CF5E1 and ecx, 0x03
    if (uint32_t(R8(c.ecx + c.ebp * 1 + 0x68u)) == 0x0u) {  // 000CF5E9 jnz 0x000CF5F4
        c.edi = Pop(c);  // 000CF5EB pop edi
        c.esi = Pop(c);  // 000CF5EC pop esi
        c.ebx = Pop(c);  // 000CF5ED pop ebx
        SetLow8(c.eax, 0u);  // 000CF5EE xor al, al
        c.ebp = Pop(c);  // 000CF5F0 pop ebp
        return Ret(c, 0x8);  // 000CF5F1 ret 0x08
    }
    if (c.eax == c.ebx) {  // 000CF5F6 jnz 0x000CF65B
        W8(c.eax + c.ebp * 1 + 0x68u, uint8_t(0x0u));  // 000CF5F8 mov byte ptr [eax+ebp*1+0x68], 0x00
        c.eax = R32(c.ebp + 0x84u);  // 000CF5FD mov eax, [ebp+0x84]
        c.eax = c.eax + 1u;  // 000CF603 inc eax
        c.eax = c.eax & 0x3u;  // 000CF604 and eax, 0x03
        W32(c.ebp + 0x84u, c.eax);  // 000CF607 mov [ebp+0x84], eax
        W32(c.ebp + 0x88u, c.eax);  // 000CF60D mov [ebp+0x88], eax
        c.eax = R32(c.ebp + c.eax * 4 + 0x20u);  // 000CF613 mov eax, [ebp+eax*4+0x20]
        c.ecx = c.ebp;  // 000CF617 mov ecx, ebp
        W32(c.ebp + 0x140u, c.eax);  // 000CF619 mov [ebp+0x140], eax
        W32(c.ebp + 0x144u, c.eax);  // 000CF61F mov [ebp+0x144], eax
        W32(c.ebp + 0x90u, 0xFu);  // 000CF625 mov dword ptr [ebp+0x90], 0x0F
        CallAt(c, 0x000CF1E0, 0x000CF634);  // 000CF62F call 0x000CF1E0
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 000CF634 mov al, byte ptr [esp+0x18]
        if ((c.eax & 0xFF) == 0) goto loc_000CF742;  // 000CF63A jz 0x000CF742
        c.eax = R32(c.ebp + 0x144u);  // 000CF640 mov eax, [ebp+0x144]
        c.ecx = R32(c.esp + 0x14u);  // 000CF646 mov ecx, [esp+0x14]
        c.edi = Pop(c);  // 000CF64A pop edi
        c.esi = Pop(c);  // 000CF64B pop esi
        c.eax = c.eax + c.ecx;  // 000CF64C add eax, ecx
        W32(c.ebp + 0x144u, c.eax);  // 000CF64E mov [ebp+0x144], eax
        c.ebx = Pop(c);  // 000CF654 pop ebx
        SetLow8(c.eax, 0x1u);  // 000CF655 mov al, 0x01
        c.ebp = Pop(c);  // 000CF657 pop ebp
        return Ret(c, 0x8);  // 000CF658 ret 0x08
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 000CF65B mov al, byte ptr [esp+0x18]
    if ((c.eax & 0xFF) == 0) {  // 000CF661 jnz 0x000CF6B6
        c.ecx = c.edx;  // 000CF663 mov ecx, edx
        c.eax = c.ecx;  // 000CF665 mov eax, ecx
        c.ecx = c.ecx >> 2u;  // 000CF667 shr ecx, 0x02
        x86_rep_movs(c, kernel::g_base, 4);  // 000CF66A rep movsd
        c.ecx = c.eax;  // 000CF66C mov ecx, eax
        c.ecx = c.ecx & 0x3u;  // 000CF66E and ecx, 0x03
        x86_rep_movs(c, kernel::g_base, 1);  // 000CF671 rep movsb
        c.eax = R32(c.ebp + 0x84u);  // 000CF673 mov eax, [ebp+0x84]
        c.edi = R32(c.ebp + c.eax * 4 + 0x20u);  // 000CF679 mov edi, [ebp+eax*4+0x20]
        c.ecx = R32(c.esp + 0x14u);  // 000CF67D mov ecx, [esp+0x14]
        c.ecx = c.ecx - c.edx;  // 000CF681 sub ecx, edx
        c.edi = c.edi + c.edx;  // 000CF683 add edi, edx
        c.edx = c.ecx;  // 000CF685 mov edx, ecx
        c.esi = c.eax + 0x1u;  // 000CF687 lea esi, [eax+0x01]
        c.esi = c.esi & 0x3u;  // 000CF68A and esi, 0x03
        c.esi = R32(c.ebp + c.esi * 4 + 0x20u);  // 000CF68D mov esi, [ebp+esi*4+0x20]
        c.ecx = c.ecx >> 2u;  // 000CF691 shr ecx, 0x02
        x86_rep_movs(c, kernel::g_base, 4);  // 000CF694 rep movsd
        c.ecx = c.edx;  // 000CF696 mov ecx, edx
        c.ecx = c.ecx & 0x3u;  // 000CF698 and ecx, 0x03
        x86_rep_movs(c, kernel::g_base, 1);  // 000CF69B rep movsb
        c.eax = R32(c.ebp + 0x84u);  // 000CF69D mov eax, [ebp+0x84]
        c.ecx = R32(c.ebp + c.eax * 4 + 0x20u);  // 000CF6A3 mov ecx, [ebp+eax*4+0x20]
        c.edi = Pop(c);  // 000CF6A7 pop edi
        c.esi = Pop(c);  // 000CF6A8 pop esi
        c.ebx = Pop(c);  // 000CF6A9 pop ebx
        W32(c.ebp + 0x140u, c.ecx);  // 000CF6AA mov [ebp+0x140], ecx
        SetLow8(c.eax, 0x1u);  // 000CF6B0 mov al, 0x01
        c.ebp = Pop(c);  // 000CF6B2 pop ebp
        return Ret(c, 0x8);  // 000CF6B3 ret 0x08
    }
    c.eax = R32(c.esp + 0x14u);  // 000CF6B6 mov eax, [esp+0x14]
    W32(c.ebp + 0x88u, c.ecx);  // 000CF6BA mov [ebp+0x88], ecx
    c.eax = c.eax - c.edx;  // 000CF6C0 sub eax, edx
    c.edx = c.edx + 0x1Fu;  // 000CF6C2 add edx, 0x1F
    c.edx = c.edx & 0xFFFFFFE0u;  // 000CF6C5 and edx, 0xFFFFFFE0
    c.ecx = c.edx;  // 000CF6C8 mov ecx, edx
    c.ebx = c.ecx;  // 000CF6CA mov ebx, ecx
    c.esi = c.esi & 0xFFFFFFE0u;  // 000CF6CC and esi, 0xFFFFFFE0
    c.ecx = c.ecx >> 2u;  // 000CF6CF shr ecx, 0x02
    c.edi = c.esi;  // 000CF6D2 mov edi, esi
    c.eax = c.eax + 0x1Fu;  // 000CF6D4 add eax, 0x1F
    c.eax = c.eax & 0xFFFFFFE0u;  // 000CF6D7 and eax, 0xFFFFFFE0
    c.edi = c.edi - c.eax;  // 000CF6DA sub edi, eax
    W32(c.esp + 0x18u, c.edi);  // 000CF6DC mov [esp+0x18], edi
    x86_rep_movs(c, kernel::g_base, 4);  // 000CF6E0 rep movsd
    c.ecx = c.ebx;  // 000CF6E2 mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 000CF6E4 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 000CF6E7 rep movsb
    c.edi = R32(c.esp + 0x18u);  // 000CF6E9 mov edi, [esp+0x18]
    c.esi = R32(c.ebp + 0x88u);  // 000CF6ED mov esi, [ebp+0x88]
    c.esi = R32(c.ebp + c.esi * 4 + 0x20u);  // 000CF6F3 mov esi, [ebp+esi*4+0x20]
    c.edi = c.edi + c.edx;  // 000CF6F7 add edi, edx
    c.ecx = c.eax;  // 000CF6F9 mov ecx, eax
    c.edx = c.ecx;  // 000CF6FB mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 000CF6FD shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 000CF700 rep movsd
    c.ecx = c.edx;  // 000CF702 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 000CF704 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 000CF707 rep movsb
    c.ecx = R32(c.ebp + 0x144u);  // 000CF709 mov ecx, [ebp+0x144]
    c.edi = R32(c.ebp + 0x14u);  // 000CF70F mov edi, [ebp+0x14]
    c.edx = c.ecx;  // 000CF712 mov edx, ecx
    c.edx = c.edx - c.eax;  // 000CF714 sub edx, eax
    c.eax = R32(c.ebp + 0x84u);  // 000CF716 mov eax, [ebp+0x84]
    W32(c.ebp + 0x140u, c.edx);  // 000CF71C mov [ebp+0x140], edx
    c.edx = R32(c.ebp + 0x88u);  // 000CF722 mov edx, [ebp+0x88]
    c.edx = R32(c.ebp + c.edx * 4 + 0x20u);  // 000CF728 mov edx, [ebp+edx*4+0x20]
    c.ebx = R32(c.ebp + c.eax * 4 + 0x20u);  // 000CF72C mov ebx, [ebp+eax*4+0x20]
    c.eax = R32(c.esp + 0x14u);  // 000CF730 mov eax, [esp+0x14]
    c.edx = c.edx - c.ebx;  // 000CF734 sub edx, ebx
    c.edx = c.edx - c.edi;  // 000CF736 sub edx, edi
    c.edx = c.edx + c.ecx;  // 000CF738 add edx, ecx
    c.edx = c.edx + c.eax;  // 000CF73A add edx, eax
    W32(c.ebp + 0x144u, c.edx);  // 000CF73C mov [ebp+0x144], edx
loc_000CF742:
    c.edi = Pop(c);  // 000CF742 pop edi
    c.esi = Pop(c);  // 000CF743 pop esi
    c.ebx = Pop(c);  // 000CF744 pop ebx
    SetLow8(c.eax, 0x1u);  // 000CF745 mov al, 0x01
    c.ebp = Pop(c);  // 000CF747 pop ebp
    return Ret(c, 0x8);  // 000CF748 ret 0x08
}

// Func_000D09C0 (000D09C0)
void Func_000D09C0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 000D09C0 push ebp
    c.ebp = c.esp;  // 000D09C1 mov ebp, esp
    c.esp = c.esp - 0x8u;  // 000D09C3 sub esp, 0x08
    c.eax = R32(c.ebp + 0x8u);  // 000D09C6 mov eax, [ebp+0x08]
    c.edx = R32(c.eax + 0x4u);  // 000D09C9 mov edx, [eax+0x04]
    Push(c, c.ebx);  // 000D09CC push ebx
    Push(c, c.esi);  // 000D09CD push esi
    c.esi = R32(c.eax + 0x8u);  // 000D09CE mov esi, [eax+0x08]
    Push(c, c.edi);  // 000D09D1 push edi
    c.edi = R32(c.eax);  // 000D09D2 mov edi, [eax]
    c.eax = R32(c.ebp + 0xCu);  // 000D09D4 mov eax, [ebp+0x0C]
    W32(c.ebp + 0x8u, c.eax);  // 000D09D7 mov [ebp+0x08], eax
    c.eax = R32(c.ebp + 0x10u);  // 000D09DA mov eax, [ebp+0x10]
    c.ecx = c.eax;  // 000D09DD mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 1u);  // 000D09DF sar ecx, 0x01
    c.eax = uint32_t(int32_t(c.eax) >> 3u);  // 000D09E1 sar eax, 0x03
    c.ebx = c.eax;  // 000D09E4 mov ebx, eax
    W32(c.ebp - 0x4u, c.ecx);  // 000D09E6 mov [ebp-0x04], ecx
    W32(c.ebp + 0xCu, c.ebx);  // 000D09E9 mov [ebp+0x0C], ebx
    W32(c.ebp - 0x8u, 0x8u);  // 000D09EC mov dword ptr [ebp-0x08], 0x08
loc_000D09F3:
    if (c.ebx == 0) goto loc_000D0A63;  // 000D09F5 jz 0x000D0A63
loc_000D09F7:
    Push(c, c.esi);  // 000D09F7 push esi
    Push(c, c.edx);  // 000D09F8 push edx
    Push(c, c.edi);  // 000D09F9 push edi
    CallAt(c, 0x000D0860, 0x000D09FF);  // 000D09FA call 0x000D0860
    c.esp = c.esp + 0xCu;  // 000D09FF add esp, 0x0C
    c.ecx = R32(c.ebp + 0x8u);  // 000D0A02 mov ecx, [ebp+0x08]
    { uint32_t ea = (uint32_t)(0x8C02C8u); c.mm[0] &= kernel::G<uint64_t>(ea); }  // 000D0A05 pand mm0, [0x008C02C8]
    { uint32_t ea = (uint32_t)(0x8C02C0u); c.mm[1] &= kernel::G<uint64_t>(ea); }  // 000D0A0C pand mm1, [0x008C02C0]
    { uint32_t ea = (uint32_t)(0x8C02C8u); c.mm[2] &= kernel::G<uint64_t>(ea); }  // 000D0A13 pand mm2, [0x008C02C8]
    c.mm[3] = 0;  // pxor mm3, mm3
    { uint64_t n = 3ull; c.mm[2] = n >= 64 ? 0 : c.mm[2] >> n; }  // 000D0A1D psrlq mm2, 0x03
    { c.mm[7] = c.mm[1]; }  // 000D0A21 movq mm7, mm1
    { c.mm[4] = c.mm[2]; }  // 000D0A24 movq mm4, mm2
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[1], y = c.mm[3]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 0 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 0 + i * 1, 1); } std::memcpy(&c.mm[1], r, 8); }  // 000D0A27 punpcklbw mm1, mm3
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[2], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 0 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 0 + i * 1, 1); } std::memcpy(&c.mm[2], r, 8); }  // 000D0A2A punpcklbw mm2, mm0
    { uint64_t n = 3ull; c.mm[1] = n >= 64 ? 0 : c.mm[1] << n; }  // 000D0A2D psllq mm1, 0x03
    { c.mm[2] |= c.mm[1]; }  // 000D0A31 por mm2, mm1
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<uint64_t>(ea) = c.mm[2]; }  // 000D0A34 movntq [ecx], mm2
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[7], y = c.mm[3]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 4 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 4 + i * 1, 1); } std::memcpy(&c.mm[7], r, 8); }  // 000D0A37 punpckhbw mm7, mm3
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[4], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 4 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 4 + i * 1, 1); } std::memcpy(&c.mm[4], r, 8); }  // 000D0A3A punpckhbw mm4, mm0
    { uint64_t n = 3ull; c.mm[7] = n >= 64 ? 0 : c.mm[7] << n; }  // 000D0A3D psllq mm7, 0x03
    { c.mm[4] |= c.mm[7]; }  // 000D0A41 por mm4, mm7
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); kernel::G<uint64_t>(ea) = c.mm[4]; }  // 000D0A44 movntq [ecx+0x08], mm4
    c.ecx = R32(c.ebp + 0x8u);  // 000D0A48 mov ecx, [ebp+0x08]
    c.ecx = c.ecx + 0x10u;  // 000D0A4B add ecx, 0x10
    c.edi = c.edi + 0x8u;  // 000D0A4E add edi, 0x08
    c.edx = c.edx + 0x4u;  // 000D0A51 add edx, 0x04
    c.esi = c.esi + 0x4u;  // 000D0A54 add esi, 0x04
    c.ebx = c.ebx - 1u;  // 000D0A57 dec ebx
    ua = c.ebx;
    W32(c.ebp + 0x8u, c.ecx);  // 000D0A58 mov [ebp+0x08], ecx
    if (ua != 0) goto loc_000D09F7;  // 000D0A5B jnz 0x000D09F7
    c.ebx = R32(c.ebp + 0xCu);  // 000D0A5D mov ebx, [ebp+0x0C]
    c.ecx = R32(c.ebp - 0x4u);  // 000D0A60 mov ecx, [ebp-0x04]
loc_000D0A63:
    c.edx = c.edx - c.ecx;  // 000D0A63 sub edx, ecx
    c.esi = c.esi - c.ecx;  // 000D0A65 sub esi, ecx
    if (c.ebx == 0) goto loc_000D0ADC;  // 000D0A69 jz 0x000D0ADC
    goto loc_000D0A70;  // 000D0A6B jmp 0x000D0A70
loc_000D0A70:
    Push(c, c.esi);  // 000D0A70 push esi
    Push(c, c.edx);  // 000D0A71 push edx
    Push(c, c.edi);  // 000D0A72 push edi
    CallAt(c, 0x000D0860, 0x000D0A78);  // 000D0A73 call 0x000D0860
    c.esp = c.esp + 0xCu;  // 000D0A78 add esp, 0x0C
    c.ecx = R32(c.ebp + 0x8u);  // 000D0A7B mov ecx, [ebp+0x08]
    { uint32_t ea = (uint32_t)(0x8C02C8u); c.mm[0] &= kernel::G<uint64_t>(ea); }  // 000D0A7E pand mm0, [0x008C02C8]
    { uint32_t ea = (uint32_t)(0x8C02C0u); c.mm[1] &= kernel::G<uint64_t>(ea); }  // 000D0A85 pand mm1, [0x008C02C0]
    { uint32_t ea = (uint32_t)(0x8C02C8u); c.mm[2] &= kernel::G<uint64_t>(ea); }  // 000D0A8C pand mm2, [0x008C02C8]
    c.mm[3] = 0;  // pxor mm3, mm3
    { uint64_t n = 3ull; c.mm[2] = n >= 64 ? 0 : c.mm[2] >> n; }  // 000D0A96 psrlq mm2, 0x03
    { c.mm[7] = c.mm[1]; }  // 000D0A9A movq mm7, mm1
    { c.mm[4] = c.mm[2]; }  // 000D0A9D movq mm4, mm2
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[1], y = c.mm[3]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 0 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 0 + i * 1, 1); } std::memcpy(&c.mm[1], r, 8); }  // 000D0AA0 punpcklbw mm1, mm3
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[2], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 0 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 0 + i * 1, 1); } std::memcpy(&c.mm[2], r, 8); }  // 000D0AA3 punpcklbw mm2, mm0
    { uint64_t n = 3ull; c.mm[1] = n >= 64 ? 0 : c.mm[1] << n; }  // 000D0AA6 psllq mm1, 0x03
    { c.mm[2] |= c.mm[1]; }  // 000D0AAA por mm2, mm1
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<uint64_t>(ea) = c.mm[2]; }  // 000D0AAD movntq [ecx], mm2
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[7], y = c.mm[3]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 4 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 4 + i * 1, 1); } std::memcpy(&c.mm[7], r, 8); }  // 000D0AB0 punpckhbw mm7, mm3
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[4], y = c.mm[0]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 4 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 4 + i * 1, 1); } std::memcpy(&c.mm[4], r, 8); }  // 000D0AB3 punpckhbw mm4, mm0
    { uint64_t n = 3ull; c.mm[7] = n >= 64 ? 0 : c.mm[7] << n; }  // 000D0AB6 psllq mm7, 0x03
    { c.mm[4] |= c.mm[7]; }  // 000D0ABA por mm4, mm7
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); kernel::G<uint64_t>(ea) = c.mm[4]; }  // 000D0ABD movntq [ecx+0x08], mm4
    c.ecx = R32(c.ebp + 0x8u);  // 000D0AC1 mov ecx, [ebp+0x08]
    c.ecx = c.ecx + 0x10u;  // 000D0AC4 add ecx, 0x10
    c.edi = c.edi + 0x8u;  // 000D0AC7 add edi, 0x08
    c.edx = c.edx + 0x4u;  // 000D0ACA add edx, 0x04
    c.esi = c.esi + 0x4u;  // 000D0ACD add esi, 0x04
    c.ebx = c.ebx - 1u;  // 000D0AD0 dec ebx
    ua = c.ebx;
    W32(c.ebp + 0x8u, c.ecx);  // 000D0AD1 mov [ebp+0x08], ecx
    if (ua != 0) goto loc_000D0A70;  // 000D0AD4 jnz 0x000D0A70
    c.ebx = R32(c.ebp + 0xCu);  // 000D0AD6 mov ebx, [ebp+0x0C]
    c.ecx = R32(c.ebp - 0x4u);  // 000D0AD9 mov ecx, [ebp-0x04]
loc_000D0ADC:
    W32(c.ebp - 0x8u, R32(c.ebp - 0x8u) - 1u);  // 000D0ADC dec [ebp-0x08]
    if (R32(c.ebp - 0x8u) != 0) goto loc_000D09F3;  // 000D0ADF jnz 0x000D09F3
    c.edi = Pop(c);  // 000D0AE7 pop edi
    c.esi = Pop(c);  // 000D0AE8 pop esi
    c.ebx = Pop(c);  // 000D0AE9 pop ebx
    c.esp = c.ebp;  // 000D0AEA mov esp, ebp
    c.ebp = Pop(c);  // 000D0AEC pop ebp
    return Ret(c);  // 000D0AED ret
}

// MovieVid_ConvertMacroblockRow (000D0AF0)
void MovieVid_ConvertMacroblockRow(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 000D0AF0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 000D0AF1 mov eax, [esp+0x08]
    c.edx = R32(c.eax + 0x4u);  // 000D0AF5 mov edx, [eax+0x04]
    Push(c, c.ebx);  // 000D0AF8 push ebx
    Push(c, c.ebp);  // 000D0AF9 push ebp
    Push(c, c.esi);  // 000D0AFA push esi
    c.esi = R32(c.eax + 0x8u);  // 000D0AFB mov esi, [eax+0x08]
    Push(c, c.edi);  // 000D0AFE push edi
    c.edi = R32(c.eax);  // 000D0AFF mov edi, [eax]
    c.eax = R32(c.esp + 0x1Cu);  // 000D0B01 mov eax, [esp+0x1C]
    W32(c.esp + 0x18u, c.eax);  // 000D0B05 mov [esp+0x18], eax
    c.eax = R32(c.esp + 0x20u);  // 000D0B09 mov eax, [esp+0x20]
    c.ebp = c.eax;  // 000D0B0D mov ebp, eax
    c.ebp = uint32_t(int32_t(c.ebp) >> 1u);  // 000D0B0F sar ebp, 0x01
    c.eax = uint32_t(int32_t(c.eax) >> 3u);  // 000D0B11 sar eax, 0x03
    c.ebx = c.eax;  // 000D0B14 mov ebx, eax
    W32(c.esp + 0x1Cu, c.ebx);  // 000D0B16 mov [esp+0x1C], ebx
    W32(c.esp + 0x10u, 0x8u);  // 000D0B1A mov dword ptr [esp+0x10], 0x08
loc_000D0B22:
    if (c.ebx == 0) goto loc_000D0B92;  // 000D0B24 jz 0x000D0B92
loc_000D0B26:
    Push(c, c.esi);  // 000D0B26 push esi
    Push(c, c.edx);  // 000D0B27 push edx
    Push(c, c.edi);  // 000D0B28 push edi
    CallAt(c, 0x000D0860, 0x000D0B2E);  // 000D0B29 call 0x000D0860
    c.esp = c.esp + 0xCu;  // 000D0B2E add esp, 0x0C
    c.ecx = R32(c.esp + 0x18u);  // 000D0B31 mov ecx, [esp+0x18]
    c.mm[5] = 0;  // pxor mm5, mm5
    { c.mm[6] = c.mm[2]; }  // 000D0B38 movq mm6, mm2
    { c.mm[7] = c.mm[0]; }  // 000D0B3B movq mm7, mm0
    { c.mm[3] = c.mm[2]; }  // 000D0B3E movq mm3, mm2
    { c.mm[4] = c.mm[0]; }  // 000D0B41 movq mm4, mm0
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[6], y = c.mm[1]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 0 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 0 + i * 1, 1); } std::memcpy(&c.mm[6], r, 8); }  // 000D0B44 punpcklbw mm6, mm1
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[7], y = c.mm[5]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 0 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 0 + i * 1, 1); } std::memcpy(&c.mm[7], r, 8); }  // 000D0B47 punpcklbw mm7, mm5
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[6], y = c.mm[7]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 2; i++) { std::memcpy(r + i * 4, a + 0 + i * 2, 2); std::memcpy(r + i * 4 + 2, b + 0 + i * 2, 2); } std::memcpy(&c.mm[6], r, 8); }  // 000D0B4A punpcklwd mm6, mm7
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<uint64_t>(ea) = c.mm[6]; }  // 000D0B4D movntq [ecx], mm6
    { c.mm[6] = c.mm[2]; }  // 000D0B50 movq mm6, mm2
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[6], y = c.mm[1]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 0 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 0 + i * 1, 1); } std::memcpy(&c.mm[6], r, 8); }  // 000D0B53 punpcklbw mm6, mm1
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[6], y = c.mm[7]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 2; i++) { std::memcpy(r + i * 4, a + 4 + i * 2, 2); std::memcpy(r + i * 4 + 2, b + 4 + i * 2, 2); } std::memcpy(&c.mm[6], r, 8); }  // 000D0B56 punpckhwd mm6, mm7
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); kernel::G<uint64_t>(ea) = c.mm[6]; }  // 000D0B59 movntq [ecx+0x08], mm6
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[3], y = c.mm[1]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 4 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 4 + i * 1, 1); } std::memcpy(&c.mm[3], r, 8); }  // 000D0B5D punpckhbw mm3, mm1
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[4], y = c.mm[5]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 4 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 4 + i * 1, 1); } std::memcpy(&c.mm[4], r, 8); }  // 000D0B60 punpckhbw mm4, mm5
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[3], y = c.mm[4]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 2; i++) { std::memcpy(r + i * 4, a + 0 + i * 2, 2); std::memcpy(r + i * 4 + 2, b + 0 + i * 2, 2); } std::memcpy(&c.mm[3], r, 8); }  // 000D0B63 punpcklwd mm3, mm4
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); kernel::G<uint64_t>(ea) = c.mm[3]; }  // 000D0B66 movntq [ecx+0x10], mm3
    { c.mm[3] = c.mm[2]; }  // 000D0B6A movq mm3, mm2
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[3], y = c.mm[1]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 4 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 4 + i * 1, 1); } std::memcpy(&c.mm[3], r, 8); }  // 000D0B6D punpckhbw mm3, mm1
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[3], y = c.mm[4]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 2; i++) { std::memcpy(r + i * 4, a + 4 + i * 2, 2); std::memcpy(r + i * 4 + 2, b + 4 + i * 2, 2); } std::memcpy(&c.mm[3], r, 8); }  // 000D0B70 punpckhwd mm3, mm4
    { uint32_t ea = (uint32_t)(c.ecx + 0x18u); kernel::G<uint64_t>(ea) = c.mm[3]; }  // 000D0B73 movntq [ecx+0x18], mm3
    c.ecx = R32(c.esp + 0x18u);  // 000D0B77 mov ecx, [esp+0x18]
    c.ecx = c.ecx + 0x20u;  // 000D0B7B add ecx, 0x20
    c.edi = c.edi + 0x8u;  // 000D0B7E add edi, 0x08
    c.edx = c.edx + 0x4u;  // 000D0B81 add edx, 0x04
    c.esi = c.esi + 0x4u;  // 000D0B84 add esi, 0x04
    c.ebx = c.ebx - 1u;  // 000D0B87 dec ebx
    ua = c.ebx;
    W32(c.esp + 0x18u, c.ecx);  // 000D0B88 mov [esp+0x18], ecx
    if (ua != 0) goto loc_000D0B26;  // 000D0B8C jnz 0x000D0B26
    c.ebx = R32(c.esp + 0x1Cu);  // 000D0B8E mov ebx, [esp+0x1C]
loc_000D0B92:
    c.edx = c.edx - c.ebp;  // 000D0B92 sub edx, ebp
    c.esi = c.esi - c.ebp;  // 000D0B94 sub esi, ebp
    if (c.ebx == 0) goto loc_000D0C0C;  // 000D0B98 jz 0x000D0C0C
    // 000D0B9A lea ebx, [ebx] (filler)
loc_000D0BA0:
    Push(c, c.esi);  // 000D0BA0 push esi
    Push(c, c.edx);  // 000D0BA1 push edx
    Push(c, c.edi);  // 000D0BA2 push edi
    CallAt(c, 0x000D0860, 0x000D0BA8);  // 000D0BA3 call 0x000D0860
    c.esp = c.esp + 0xCu;  // 000D0BA8 add esp, 0x0C
    c.ecx = R32(c.esp + 0x18u);  // 000D0BAB mov ecx, [esp+0x18]
    c.mm[5] = 0;  // pxor mm5, mm5
    { c.mm[6] = c.mm[2]; }  // 000D0BB2 movq mm6, mm2
    { c.mm[7] = c.mm[0]; }  // 000D0BB5 movq mm7, mm0
    { c.mm[3] = c.mm[2]; }  // 000D0BB8 movq mm3, mm2
    { c.mm[4] = c.mm[0]; }  // 000D0BBB movq mm4, mm0
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[6], y = c.mm[1]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 0 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 0 + i * 1, 1); } std::memcpy(&c.mm[6], r, 8); }  // 000D0BBE punpcklbw mm6, mm1
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[7], y = c.mm[5]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 0 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 0 + i * 1, 1); } std::memcpy(&c.mm[7], r, 8); }  // 000D0BC1 punpcklbw mm7, mm5
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[6], y = c.mm[7]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 2; i++) { std::memcpy(r + i * 4, a + 0 + i * 2, 2); std::memcpy(r + i * 4 + 2, b + 0 + i * 2, 2); } std::memcpy(&c.mm[6], r, 8); }  // 000D0BC4 punpcklwd mm6, mm7
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<uint64_t>(ea) = c.mm[6]; }  // 000D0BC7 movntq [ecx], mm6
    { c.mm[6] = c.mm[2]; }  // 000D0BCA movq mm6, mm2
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[6], y = c.mm[1]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 0 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 0 + i * 1, 1); } std::memcpy(&c.mm[6], r, 8); }  // 000D0BCD punpcklbw mm6, mm1
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[6], y = c.mm[7]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 2; i++) { std::memcpy(r + i * 4, a + 4 + i * 2, 2); std::memcpy(r + i * 4 + 2, b + 4 + i * 2, 2); } std::memcpy(&c.mm[6], r, 8); }  // 000D0BD0 punpckhwd mm6, mm7
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); kernel::G<uint64_t>(ea) = c.mm[6]; }  // 000D0BD3 movntq [ecx+0x08], mm6
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[3], y = c.mm[1]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 4 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 4 + i * 1, 1); } std::memcpy(&c.mm[3], r, 8); }  // 000D0BD7 punpckhbw mm3, mm1
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[4], y = c.mm[5]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 4 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 4 + i * 1, 1); } std::memcpy(&c.mm[4], r, 8); }  // 000D0BDA punpckhbw mm4, mm5
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[3], y = c.mm[4]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 2; i++) { std::memcpy(r + i * 4, a + 0 + i * 2, 2); std::memcpy(r + i * 4 + 2, b + 0 + i * 2, 2); } std::memcpy(&c.mm[3], r, 8); }  // 000D0BDD punpcklwd mm3, mm4
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); kernel::G<uint64_t>(ea) = c.mm[3]; }  // 000D0BE0 movntq [ecx+0x10], mm3
    { c.mm[3] = c.mm[2]; }  // 000D0BE4 movq mm3, mm2
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[3], y = c.mm[1]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 4; i++) { std::memcpy(r + i * 2, a + 4 + i * 1, 1); std::memcpy(r + i * 2 + 1, b + 4 + i * 1, 1); } std::memcpy(&c.mm[3], r, 8); }  // 000D0BE7 punpckhbw mm3, mm1
    { uint8_t a[8], b[8], r[8]; uint64_t x = c.mm[3], y = c.mm[4]; std::memcpy(a, &x, 8); std::memcpy(b, &y, 8); for (int i = 0; i < 2; i++) { std::memcpy(r + i * 4, a + 4 + i * 2, 2); std::memcpy(r + i * 4 + 2, b + 4 + i * 2, 2); } std::memcpy(&c.mm[3], r, 8); }  // 000D0BEA punpckhwd mm3, mm4
    { uint32_t ea = (uint32_t)(c.ecx + 0x18u); kernel::G<uint64_t>(ea) = c.mm[3]; }  // 000D0BED movntq [ecx+0x18], mm3
    c.ecx = R32(c.esp + 0x18u);  // 000D0BF1 mov ecx, [esp+0x18]
    c.ecx = c.ecx + 0x20u;  // 000D0BF5 add ecx, 0x20
    c.edi = c.edi + 0x8u;  // 000D0BF8 add edi, 0x08
    c.edx = c.edx + 0x4u;  // 000D0BFB add edx, 0x04
    c.esi = c.esi + 0x4u;  // 000D0BFE add esi, 0x04
    c.ebx = c.ebx - 1u;  // 000D0C01 dec ebx
    ua = c.ebx;
    W32(c.esp + 0x18u, c.ecx);  // 000D0C02 mov [esp+0x18], ecx
    if (ua != 0) goto loc_000D0BA0;  // 000D0C06 jnz 0x000D0BA0
    c.ebx = R32(c.esp + 0x1Cu);  // 000D0C08 mov ebx, [esp+0x1C]
loc_000D0C0C:
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) - 1u);  // 000D0C0C dec [esp+0x10]
    if (R32(c.esp + 0x10u) != 0) goto loc_000D0B22;  // 000D0C10 jnz 0x000D0B22
    c.edi = Pop(c);  // 000D0C18 pop edi
    c.esi = Pop(c);  // 000D0C19 pop esi
    c.ebp = Pop(c);  // 000D0C1A pop ebp
    c.ebx = Pop(c);  // 000D0C1B pop ebx
    c.ecx = Pop(c);  // 000D0C1C pop ecx
    return Ret(c);  // 000D0C1D ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000CEA00) { decomp::exact::MovieVid_ReadMotionDelta(ctx); }
DECOMP_FUNC(000CF100) { decomp::exact::Movie_GetFrameTexture(ctx); }
DECOMP_FUNC(000CF1E0) { decomp::exact::Movie_QueueReads(ctx); }
DECOMP_FUNC(000CF550) { decomp::exact::Movie_FetchBytes(ctx); }
DECOMP_FUNC(000D09C0) { decomp::exact::Func_000D09C0(ctx); }
DECOMP_FUNC(000D0AF0) { decomp::exact::MovieVid_ConvertMacroblockRow(ctx); }
