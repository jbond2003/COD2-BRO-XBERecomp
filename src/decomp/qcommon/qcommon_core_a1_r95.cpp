// qcommon / qcommon_core, agent 1 round 95: containers of the C++ library and two navigation and friend helpers
// Drafted by tools/decomp/draft.py from the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// StdString_AssignSubstr (00014CE0): (ecx the string, the source string, the position and the count on the stack) the string set to a part of another (std::string::assign): cut in place when it is the same string, else the room made and the characters copied
void StdString_AssignSubstr(X86Context& c) {
    bool f_14D4A = false;
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00014CE0 push ebx
    Push(c, c.ebp);  // 00014CE1 push ebp
    Push(c, c.esi);  // 00014CE2 push esi
    c.esi = R32(c.esp + 0x14u);  // 00014CE3 mov esi, [esp+0x14]
    Push(c, c.edi);  // 00014CE7 push edi
    c.edi = R32(c.esp + 0x14u);  // 00014CE8 mov edi, [esp+0x14]
    ua = R32(c.edi + 0x14u); ub = c.esi;
    c.ebx = c.ecx;  // 00014CEF mov ebx, ecx
    if (ua < ub) {  // 00014CF1 jnb 0x00014CF8
        CallAt(c, 0x001EE881, 0x00014CF8);  // 00014CF3 call 0x001EE881
    }
    c.ebp = R32(c.edi + 0x14u);  // 00014CF8 mov ebp, [edi+0x14]
    c.eax = R32(c.esp + 0x1Cu);  // 00014CFB mov eax, [esp+0x1C]
    c.ebp = c.ebp - c.esi;  // 00014CFF sub ebp, esi
    if (c.eax < c.ebp) c.ebp = c.eax;  // 00014D03 cmovb ebp, eax
    if (c.ebx == c.edi) {  // 00014D08 jnz 0x00014D29
        Push(c, 0xFFFFFFFFu);  // 00014D0A push 0xFFFFFFFF
        c.ebp = c.ebp + c.esi;  // 00014D0C add ebp, esi
        Push(c, c.ebp);  // 00014D0E push ebp
        c.ecx = c.ebx;  // 00014D0F mov ecx, ebx
        CallAt(c, 0x00015110, 0x00014D16);  // 00014D11 call 0x00015110
        Push(c, c.esi);  // 00014D16 push esi
        Push(c, 0x0u);  // 00014D17 push 0x00
        c.ecx = c.ebx;  // 00014D19 mov ecx, ebx
        CallAt(c, 0x00015110, 0x00014D20);  // 00014D1B call 0x00015110
        c.edi = Pop(c);  // 00014D20 pop edi
        c.esi = Pop(c);  // 00014D21 pop esi
        c.ebp = Pop(c);  // 00014D22 pop ebp
        c.eax = c.ebx;  // 00014D23 mov eax, ebx
        c.ebx = Pop(c);  // 00014D25 pop ebx
        return Ret(c, 0xC);  // 00014D26 ret 0x0C
    }
    if (c.ebp > 0xFFFFFFFEu) {  // 00014D2C jbe 0x00014D35
        c.ecx = c.ebx;  // 00014D2E mov ecx, ebx
        CallAt(c, 0x001EE8C1, 0x00014D35);  // 00014D30 call 0x001EE8C1
    }
    c.eax = R32(c.ebx + 0x18u);  // 00014D35 mov eax, [ebx+0x18]
    if (c.eax >= c.ebp) goto loc_00014D5D;  // 00014D3A jnb 0x00014D5D
    c.eax = R32(c.ebx + 0x14u);  // 00014D3C mov eax, [ebx+0x14]
    Push(c, c.eax);  // 00014D3F push eax
    Push(c, c.ebp);  // 00014D40 push ebp
    c.ecx = c.ebx;  // 00014D41 mov ecx, ebx
    CallAt(c, 0x000153F0, 0x00014D48);  // 00014D43 call 0x000153F0
    f_14D4A = int32_t(c.ebp) == 0;  // 00014D48 test ebp, ebp (the flags 00014D4A uses)
loc_00014D4A:
    if (f_14D4A) goto loc_00014DB9;  // 00014D4A jbe 0x00014DB9
    c.ecx = R32(c.edi + 0x18u);  // 00014D4C mov ecx, [edi+0x18]
    c.eax = 0x10u;  // 00014D4F mov eax, 0x10
    if (c.ecx < c.eax) goto loc_00014D87;  // 00014D56 jb 0x00014D87
    c.edx = R32(c.edi + 0x4u);  // 00014D58 mov edx, [edi+0x04]
    goto loc_00014D8A;  // 00014D5B jmp 0x00014D8A
loc_00014D5D:
    f_14D4A = int32_t(c.ebp) == 0;  // 00014D5D test ebp, ebp (the flags 00014D4A uses)
    if (c.ebp != 0) goto loc_00014D4A;  // 00014D5F jnz 0x00014D4A
    ua = c.eax; ub = 0x10u;
    W32(c.ebx + 0x14u, c.ebp);  // 00014D64 mov [ebx+0x14], ebp
    if (ua >= ub) {  // 00014D67 jb 0x00014D78
        c.eax = R32(c.ebx + 0x4u);  // 00014D69 mov eax, [ebx+0x04]
        c.edi = Pop(c);  // 00014D6C pop edi
        c.esi = Pop(c);  // 00014D6D pop esi
        W8(c.eax, uint8_t(0x0u));  // 00014D6E mov byte ptr [eax], 0x00
        c.ebp = Pop(c);  // 00014D71 pop ebp
        c.eax = c.ebx;  // 00014D72 mov eax, ebx
        c.ebx = Pop(c);  // 00014D74 pop ebx
        return Ret(c, 0xC);  // 00014D75 ret 0x0C
    }
    c.edi = Pop(c);  // 00014D78 pop edi
    c.eax = c.ebx + 0x4u;  // 00014D79 lea eax, [ebx+0x04]
    c.esi = Pop(c);  // 00014D7C pop esi
    W8(c.eax, uint8_t(0x0u));  // 00014D7D mov byte ptr [eax], 0x00
    c.ebp = Pop(c);  // 00014D80 pop ebp
    c.eax = c.ebx;  // 00014D81 mov eax, ebx
    c.ebx = Pop(c);  // 00014D83 pop ebx
    return Ret(c, 0xC);  // 00014D84 ret 0x0C
loc_00014D87:
    c.edx = c.edi + 0x4u;  // 00014D87 lea edx, [edi+0x04]
loc_00014D8A:
    ua = R32(c.ebx + 0x18u); ub = c.eax;
    c.eax = c.ebx + 0x4u;  // 00014D8D lea eax, [ebx+0x04]
    if (ua >= ub) {  // 00014D90 jb 0x00014D96
        c.edi = R32(c.eax);  // 00014D92 mov edi, [eax]
        goto loc_00014D98;  // 00014D94 jmp 0x00014D98
    }
    c.edi = c.eax;  // 00014D96 mov edi, eax
loc_00014D98:
    c.esi = c.esi + c.edx;  // 00014D98 add esi, edx
    c.ecx = c.ebp;  // 00014D9A mov ecx, ebp
    c.edx = c.ecx;  // 00014D9C mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 00014D9E shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 00014DA1 rep movsd
    c.ecx = c.edx;  // 00014DA3 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 00014DA5 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 00014DA8 rep movsb
    ua = R32(c.ebx + 0x18u); ub = 0x10u;
    W32(c.ebx + 0x14u, c.ebp);  // 00014DAE mov [ebx+0x14], ebp
    if (ua >= ub) {  // 00014DB1 jb 0x00014DB5
        c.eax = R32(c.eax);  // 00014DB3 mov eax, [eax]
    }
    W8(c.eax + c.ebp * 1, uint8_t(0x0u));  // 00014DB5 mov byte ptr [eax+ebp*1], 0x00
loc_00014DB9:
    c.edi = Pop(c);  // 00014DB9 pop edi
    c.esi = Pop(c);  // 00014DBA pop esi
    c.ebp = Pop(c);  // 00014DBB pop ebp
    c.eax = c.ebx;  // 00014DBC mov eax, ebx
    c.ebx = Pop(c);  // 00014DBE pop ebx
    return Ret(c, 0xC);  // 00014DBF ret 0x0C
}

// NameMap_Insert (00014ED0): (the name map's hash table, where the result goes and the pair) a pair put in a hash map (stdext::hash_map's insert): one more bucket opened and its nodes moved once the table is full enough, the key's bucket searched from the end, the pair added when the key is new
void NameMap_Insert(X86Context& c) {
    bool f_150F0 = false;
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00014ED0 push ecx
    c.eax = R32(c.esi + 0xCu);  // 00014ED1 mov eax, [esi+0x0C]
    c.ecx = R32(c.esi + 0x24u);  // 00014ED4 mov ecx, [esi+0x24]
    Push(c, c.ebx);  // 00014ED7 push ebx
    c.eax = c.eax >> 2u;  // 00014ED8 shr eax, 0x02
    ua = c.ecx; ub = c.eax;
    Push(c, c.ebp);  // 00014EDD push ebp
    Push(c, c.edi);  // 00014EDE push edi
    if (ua > ub) goto loc_00015039;  // 00014EDF jnbe 0x00015039
    c.edi = R32(c.esi + 0x14u);  // 00014EE5 mov edi, [esi+0x14]
    ua = c.edi;
    c.edx = c.esi + 0x10u;  // 00014EEA lea edx, [esi+0x10]
    if (ua == 0) {  // 00014EED jnz 0x00014EF3
        c.eax = 0u;  // 00014EEF xor eax, eax
        goto loc_00014EFB;  // 00014EF1 jmp 0x00014EFB
    }
    c.eax = R32(c.edx + 0x8u);  // 00014EF3 mov eax, [edx+0x08]
    c.eax = c.eax - c.edi;  // 00014EF6 sub eax, edi
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00014EF8 sar eax, 0x02
loc_00014EFB:
    c.eax = c.eax - 1u;  // 00014EFB dec eax
    if (c.eax > c.ecx) goto loc_00014F28;  // 00014EFE jnbe 0x00014F28
    c.ecx = R32(c.edx + 0x4u);  // 00014F00 mov ecx, [edx+0x04]
    if (c.ecx == 0) {  // 00014F05 jnz 0x00014F0B
        c.eax = 0u;  // 00014F07 xor eax, eax
        goto loc_00014F13;  // 00014F09 jmp 0x00014F13
    }
    c.eax = R32(c.edx + 0x8u);  // 00014F0B mov eax, [edx+0x08]
    c.eax = c.eax - c.ecx;  // 00014F0E sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00014F10 sar eax, 0x02
loc_00014F13:
    c.ecx = R32(c.esi + 0x8u);  // 00014F13 mov ecx, [esi+0x08]
    c.eax = c.eax + c.eax * 1 - 0x3u;  // 00014F16 lea eax, [eax+eax*1-0x03]
    Push(c, c.ecx);  // 00014F1A push ecx
    c.ecx = c.eax + 0x2u;  // 00014F1B lea ecx, [eax+0x02]
    W32(c.esi + 0x20u, c.eax);  // 00014F1E mov [esi+0x20], eax
    CallAt(c, 0x00028A50, 0x00014F26);  // 00014F21 call 0x00028A50
    goto loc_00014F36;  // 00014F26 jmp 0x00014F36
loc_00014F28:
    c.eax = R32(c.esi + 0x20u);  // 00014F28 mov eax, [esi+0x20]
    if (c.eax >= c.ecx) goto loc_00014F36;  // 00014F2D jnb 0x00014F36
    c.ecx = c.eax + c.eax * 1 + 0x1u;  // 00014F2F lea ecx, [eax+eax*1+0x01]
    W32(c.esi + 0x20u, c.ecx);  // 00014F33 mov [esi+0x20], ecx
loc_00014F36:
    c.eax = R32(c.esi + 0x20u);  // 00014F36 mov eax, [esi+0x20]
    c.edx = R32(c.esi + 0x24u);  // 00014F39 mov edx, [esi+0x24]
    c.ecx = R32(c.esi + 0x14u);  // 00014F3C mov ecx, [esi+0x14]
    c.eax = c.eax >> 1u;  // 00014F3F shr eax, 0x01
    c.edx = c.edx - c.eax;  // 00014F41 sub edx, eax
    c.edx = c.edx - 1u;  // 00014F43 dec edx
    c.ebx = c.edx * 4;  // 00014F44 lea ebx, [edx*4]
    c.edi = R32(c.ebx + c.ecx * 1);  // 00014F4B mov edi, [ebx+ecx*1]
    c.eax = c.ebx + c.ecx * 1;  // 00014F4E lea eax, [ebx+ecx*1]
    ua = c.edi; ub = R32(c.eax + 0x4u);
    W32(c.esp + 0xCu, c.edx);  // 00014F54 mov [esp+0x0C], edx
    if (ua == ub) goto loc_00015036;  // 00014F58 jz 0x00015036
    // 00014F5E mov edi, edi (filler)
loc_00014F60:
    c.eax = R32(c.edi + 0x8u);  // 00014F60 mov eax, [edi+0x08]
    c.ebp = R32(c.esi + 0x20u);  // 00014F63 mov ebp, [esi+0x20]
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00014F66 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.ebp;  // 00014F6B and eax, ebp
    if (c.eax == c.edx) {  // 00014F6F jnz 0x00014F78
        c.edi = R32(c.edi);  // 00014F71 mov edi, [edi]
        goto loc_0001501C;  // 00014F73 jmp 0x0001501C
    }
    c.ebp = R32(c.edi);  // 00014F78 mov ebp, [edi]
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00014FF4;  // 00014F7D jz 0x00014FF4
    c.ecx = R32(c.esi + 0x14u);  // 00014F7F mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.ebx;  // 00014F82 add ecx, ebx
    ua = c.edi; ub = R32(c.ecx);
    c.eax = c.edx;  // 00014F86 mov eax, edx
    if (ua != ub) goto loc_00014FAA;  // 00014F88 jnz 0x00014FAA
    // 00014F8A lea ebx, [ebx] (filler)
loc_00014F90:
    ua = c.eax;
    c.ecx = R32(c.esi + 0x14u);  // 00014F92 mov ecx, [esi+0x14]
    c.ecx = c.ecx + c.eax * 4;  // 00014F95 lea ecx, [ecx+eax*4]
    W32(c.ecx, c.ebp);  // 00014F98 mov [ecx], ebp
    if (ua == 0) goto loc_00014FAA;  // 00014F9A jz 0x00014FAA
    c.ecx = R32(c.esi + 0x14u);  // 00014F9C mov ecx, [esi+0x14]
    c.eax = c.eax - 1u;  // 00014F9F dec eax
    c.ebx = R32(c.ecx + c.eax * 4);  // 00014FA0 mov ebx, [ecx+eax*4]
    ua = c.edi; ub = c.ebx;
    c.ecx = c.ecx + c.eax * 4;  // 00014FA5 lea ecx, [ecx+eax*4]
    if (ua == ub) goto loc_00014F90;  // 00014FA8 jz 0x00014F90
loc_00014FAA:
    c.ebx = R32(c.esi + 0x8u);  // 00014FAA mov ebx, [esi+0x08]
    c.eax = c.esi + 0x4u;  // 00014FAD lea eax, [esi+0x04]
    ua = c.eax; ub = c.eax;
    if (ua != ub) {  // 00014FB2 jz 0x00014FC1
        c.ecx = 0u;  // 00014FB4 xor ecx, ecx
        c.edx = c.eax;  // 00014FB6 mov edx, eax
        CallAt(c, 0x00028B40, 0x00014FBD);  // 00014FB8 call 0x00028B40
        c.edx = R32(c.esp + 0xCu);  // 00014FBD mov edx, [esp+0x0C]
    }
    c.eax = R32(c.edi + 0x4u);  // 00014FC1 mov eax, [edi+0x04]
    W32(c.eax, c.ebp);  // 00014FC4 mov [eax], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 00014FC6 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebx);  // 00014FC9 mov [ecx], ebx
    c.eax = R32(c.ebx + 0x4u);  // 00014FCB mov eax, [ebx+0x04]
    W32(c.eax, c.edi);  // 00014FCE mov [eax], edi
    c.eax = R32(c.ebx + 0x4u);  // 00014FD0 mov eax, [ebx+0x04]
    c.ecx = R32(c.ebp + 0x4u);  // 00014FD3 mov ecx, [ebp+0x04]
    W32(c.ebx + 0x4u, c.ecx);  // 00014FD6 mov [ebx+0x04], ecx
    c.ecx = R32(c.edi + 0x4u);  // 00014FD9 mov ecx, [edi+0x04]
    W32(c.ebp + 0x4u, c.ecx);  // 00014FDC mov [ebp+0x04], ecx
    W32(c.edi + 0x4u, c.eax);  // 00014FDF mov [edi+0x04], eax
    c.ecx = R32(c.esi + 0x24u);  // 00014FE2 mov ecx, [esi+0x24]
    c.ebx = R32(c.esi + 0x14u);  // 00014FE5 mov ebx, [esi+0x14]
    c.eax = R32(c.esi + 0x8u);  // 00014FE8 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 00014FEB mov edi, [eax+0x04]
    c.ecx = c.ebx + c.ecx * 4 + 0x4u;  // 00014FEE lea ecx, [ebx+ecx*4+0x04]
    W32(c.ecx, c.eax);  // 00014FF2 mov [ecx], eax
loc_00014FF4:
    c.eax = R32(c.esi + 0x24u);  // 00014FF4 mov eax, [esi+0x24]
    if (c.edx >= c.eax) goto loc_00015015;  // 00014FF9 jnb 0x00015015
    goto loc_00015000;  // 00014FFB jmp 0x00015000
loc_00015000:
    c.ecx = R32(c.esi + 0x14u);  // 00015000 mov ecx, [esi+0x14]
    c.ebx = R32(c.ecx + c.eax * 4);  // 00015003 mov ebx, [ecx+eax*4]
    ua = c.ebx; ub = R32(c.esi + 0x8u);
    c.ecx = c.ecx + c.eax * 4;  // 00015009 lea ecx, [ecx+eax*4]
    if (ua != ub) goto loc_00015015;  // 0001500C jnz 0x00015015
    c.eax = c.eax - 1u;  // 0001500E dec eax
    ua = c.edx; ub = c.eax;
    W32(c.ecx, c.edi);  // 00015011 mov [ecx], edi
    if (ua < ub) goto loc_00015000;  // 00015013 jb 0x00015000
loc_00015015:
    if (c.ebp == R32(c.esi + 0x8u)) goto loc_00015036;  // 00015018 jz 0x00015036
    c.edi = c.ebp;  // 0001501A mov edi, ebp
loc_0001501C:
    c.eax = R32(c.esi + 0x14u);  // 0001501C mov eax, [esi+0x14]
    c.ebx = c.edx * 4;  // 0001501F lea ebx, [edx*4]
    c.ecx = R32(c.ebx + c.eax * 1 + 0x4u);  // 00015026 mov ecx, [ebx+eax*1+0x04]
    ua = c.edi; ub = c.ecx;
    c.eax = c.ebx + c.eax * 1 + 0x4u;  // 0001502C lea eax, [ebx+eax*1+0x04]
    if (ua != ub) goto loc_00014F60;  // 00015030 jnz 0x00014F60
loc_00015036:
    W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 00015036 inc [esi+0x24]
loc_00015039:
    c.ecx = R32(c.esp + 0x18u);  // 00015039 mov ecx, [esp+0x18]
    c.ebp = R32(c.ecx);  // 0001503D mov ebp, [ecx]
    c.edx = R32(c.esi + 0x20u);  // 0001503F mov edx, [esi+0x20]
    c.edi = R32(c.esi + 0x24u);  // 00015042 mov edi, [esi+0x24]
    c.eax = c.ebp;  // 00015045 mov eax, ebp
    c.eax = c.eax ^ 0xDEADBEEFu;  // 00015047 xor eax, 0xDEADBEEF
    c.eax = c.eax & c.edx;  // 0001504C and eax, edx
    if (c.edi <= c.eax) {  // 00015050 jnbe 0x0001505B
        c.edx = c.edx >> 1u;  // 00015052 shr edx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 00015054 or edi, 0xFFFFFFFF
        c.edi = c.edi - c.edx;  // 00015057 sub edi, edx
        c.eax = c.eax + c.edi;  // 00015059 add eax, edi
    }
    c.edx = R32(c.esi + 0x14u);  // 0001505B mov edx, [esi+0x14]
    c.ebx = c.eax * 4;  // 0001505E lea ebx, [eax*4]
    c.edi = R32(c.edx + c.ebx * 1 + 0x4u);  // 00015065 mov edi, [edx+ebx*1+0x04]
    W32(c.esp + 0x18u, c.eax);  // 00015069 mov [esp+0x18], eax
    c.eax = c.edx + c.ebx * 1;  // 0001506D lea eax, [edx+ebx*1]
    if (c.edi == R32(c.eax)) goto loc_00015088;  // 00015072 jz 0x00015088
loc_00015074:
    c.edi = R32(c.edi + 0x4u);  // 00015074 mov edi, [edi+0x04]
    f_150F0 = int32_t(R32(c.edi + 0x8u)) >= int32_t(c.ebp);  // 00015077 cmp [edi+0x08], ebp (the flags 000150F0 uses)
    if (int32_t(R32(c.edi + 0x8u)) <= int32_t(c.ebp)) goto loc_000150F0;  // 0001507A jle 0x000150F0
    c.eax = R32(c.esi + 0x14u);  // 0001507C mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 0001507F mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00015082 add eax, ebx
    if (c.edi != c.edx) goto loc_00015074;  // 00015086 jnz 0x00015074
loc_00015088:
    c.eax = R32(c.edi + 0x4u);  // 00015088 mov eax, [edi+0x04]
    Push(c, c.eax);  // 0001508B push eax
    Push(c, c.edi);  // 0001508C push edi
    CallAt(c, 0x00015850, 0x00015092);  // 0001508D call 0x00015850
    c.ecx = 0x1u;  // 00015092 mov ecx, 0x01
    c.edx = c.esi + 0x4u;  // 00015097 lea edx, [esi+0x04]
    c.ebp = c.eax;  // 0001509A mov ebp, eax
    CallAt(c, 0x00028B40, 0x000150A1);  // 0001509C call 0x00028B40
    W32(c.edi + 0x4u, c.ebp);  // 000150A1 mov [edi+0x04], ebp
    c.ecx = R32(c.ebp + 0x4u);  // 000150A4 mov ecx, [ebp+0x04]
    W32(c.ecx, c.ebp);  // 000150A7 mov [ecx], ebp
    c.eax = R32(c.esi + 0x14u);  // 000150A9 mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 000150AC mov edx, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x4u);  // 000150AF mov ecx, [edi+0x04]
    c.eax = c.eax + c.ebx;  // 000150B2 add eax, ebx
    if (c.edi != c.edx) goto loc_000150DF;  // 000150B6 jnz 0x000150DF
loc_000150B8:
    c.eax = R32(c.esi + 0x14u);  // 000150B8 mov eax, [esi+0x14]
    c.eax = c.eax + c.ebx;  // 000150BB add eax, ebx
    W32(c.eax, c.ecx);  // 000150BD mov [eax], ecx
    c.eax = R32(c.esp + 0x18u);  // 000150BF mov eax, [esp+0x18]
    if (c.eax == 0) goto loc_000150DF;  // 000150C5 jz 0x000150DF
    c.eax = c.eax - 1u;  // 000150C7 dec eax
    W32(c.esp + 0x18u, c.eax);  // 000150C8 mov [esp+0x18], eax
    c.ebx = c.eax * 4;  // 000150CC lea ebx, [eax*4]
    c.eax = R32(c.esi + 0x14u);  // 000150D3 mov eax, [esi+0x14]
    c.edx = R32(c.eax + c.ebx * 1);  // 000150D6 mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 000150D9 add eax, ebx
    if (c.edi == c.edx) goto loc_000150B8;  // 000150DD jz 0x000150B8
loc_000150DF:
    c.eax = R32(c.esp + 0x14u);  // 000150DF mov eax, [esp+0x14]
    c.edi = Pop(c);  // 000150E3 pop edi
    c.ebp = Pop(c);  // 000150E4 pop ebp
    W32(c.eax, c.ecx);  // 000150E5 mov [eax], ecx
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 000150E7 mov byte ptr [eax+0x04], 0x01
    c.ebx = Pop(c);  // 000150EB pop ebx
    c.ecx = Pop(c);  // 000150EC pop ecx
    return Ret(c, 0x8);  // 000150ED ret 0x08
loc_000150F0:
    if (!(f_150F0)) {  // 000150F0 jnl 0x000150F6
        c.edi = R32(c.edi);  // 000150F2 mov edi, [edi]
        goto loc_00015088;  // 000150F4 jmp 0x00015088
    }
    c.eax = R32(c.esp + 0x14u);  // 000150F6 mov eax, [esp+0x14]
    W32(c.eax, c.edi);  // 000150FA mov [eax], edi
    c.edi = Pop(c);  // 000150FC pop edi
    c.ebp = Pop(c);  // 000150FD pop ebp
    W8(c.eax + 0x4u, uint8_t(0x0u));  // 000150FE mov byte ptr [eax+0x04], 0x00
    c.ebx = Pop(c);  // 00015102 pop ebx
    c.ecx = Pop(c);  // 00015103 pop ecx
    return Ret(c, 0x8);  // 00015104 ret 0x08
}

// StdMap_BuyNode (00021AA0): (the three links, the value and the colour on the stack) a new node of a std::map: 0x68 bytes allocated and filled (0x22880) inside an exception frame
void StdMap_BuyNode(X86Context& c) {
    bool f_21ADC = false;
    Push(c, c.ebp);  // 00021AA0 push ebp
    c.ebp = c.esp;  // 00021AA1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 00021AA3 push 0xFFFFFFFF
    Push(c, 0x3728F0u);  // 00021AA5 push 0x3728F0
    c.eax = R32(c.fs_base);  // 00021AAA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00021AB0 push eax
    W32(c.fs_base, c.esp);  // 00021AB1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00021AB8 sub esp, 0x0C
    Push(c, c.ebx);  // 00021ABB push ebx
    Push(c, c.esi);  // 00021ABC push esi
    Push(c, c.edi);  // 00021ABD push edi
    W32(c.ebp - 0x10u, c.esp);  // 00021ABE mov [ebp-0x10], esp
    Push(c, 0x68u);  // 00021AC1 push 0x68
    CallAt(c, 0x00042C10, 0x00021AC8);  // 00021AC3 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00021AC8 add esp, 0x04
    c.esi = c.eax;  // 00021ACB mov esi, eax
    W32(c.ebp - 0x14u, c.esi);  // 00021ACD mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 00021AD0 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.esi);  // 00021AD7 mov [ebp-0x18], esi
    f_21ADC = c.esi == 0;  // 00021ADA test esi, esi (the flags 00021ADC uses)
    if (!(f_21ADC)) {  // 00021ADC jz 0x00021AF4
        c.eax = R32(c.ebp + 0x18u);  // 00021ADE mov eax, [ebp+0x18]
        Push(c, c.eax);  // 00021AE1 push eax
        c.ecx = R32(c.ebp + 0x14u);  // 00021AE2 mov ecx, [ebp+0x14]
        Push(c, c.ecx);  // 00021AE5 push ecx
        c.edx = R32(c.ebp + 0x10u);  // 00021AE6 mov edx, [ebp+0x10]
        c.ecx = R32(c.ebp + 0xCu);  // 00021AE9 mov ecx, [ebp+0x0C]
        c.eax = R32(c.ebp + 0x8u);  // 00021AEC mov eax, [ebp+0x08]
        CallAt(c, 0x00022880, 0x00021AF4);  // 00021AEF call 0x00022880
    }
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 00021AF4 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    c.eax = c.esi;  // 00021AFB mov eax, esi
    c.ecx = R32(c.ebp - 0xCu);  // 00021AFD mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 00021B00 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00021B07 pop edi
    c.esi = Pop(c);  // 00021B08 pop esi
    c.ebx = Pop(c);  // 00021B09 pop ebx
    c.esp = c.ebp;  // 00021B0A mov esp, ebp
    c.ebp = Pop(c);  // 00021B0C pop ebp
    return Ret(c, 0x14);  // 00021B0D ret 0x14
}

// Live_ConfirmFriendJoin (0002BD10): () the friend join dialog's yes (0x2240A8): the interface [0x95F6FC] called (+0x38) with its text at +0x4475; answers 1
void Live_ConfirmFriendJoin(X86Context& c) {
    c.ecx = R32(0x95F6FCu);  // 0002BD10 mov ecx, [0x0095F6FC]
    c.eax = R32(c.ecx);  // 0002BD16 mov eax, [ecx]
    c.edx = c.ecx + 0x4475u;  // 0002BD18 lea edx, [ecx+0x4475]
    Push(c, c.edx);  // 0002BD1E push edx
    CallAt(c, R32(c.eax + 0x38u), 0x0002BD22);  // 0002BD1F call [eax+0x38]
    SetLow8(c.eax, 0x1u);  // 0002BD22 mov al, 0x01
    return Ret(c);  // 0002BD24 ret
}

// NavNode_PointOutside (0002BE70): (eax the node, edi what holds the point at +0x44) 1 when the point is outside the node: too far in height, too far across, or on the outer side of one of its lines
void NavNode_PointOutside(X86Context& c) {
    LoadSS(c, 0, R32(c.edi + 0x4Cu));  // 0002BE70 movss xmm0, dword ptr [edi+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0xCu);  // 0002BE75 subss xmm0, [eax+0x0C]
    c.xmm[1] = c.xmm[0];  // 0002BE7A movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0002BE7D mulss xmm1, xmm0
    if (!(c.xmm[1].f[0] > F(c.eax + 0x10u))) {  // 0002BE85 jnbe 0x0002BEB3
        LoadSS(c, 1, R32(c.edi + 0x48u));  // 0002BE87 movss xmm1, dword ptr [edi+0x48]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x8u);  // 0002BE8C subss xmm1, [eax+0x08]
        LoadSS(c, 0, R32(c.edi + 0x44u));  // 0002BE91 movss xmm0, dword ptr [edi+0x44]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x4u);  // 0002BE96 subss xmm0, [eax+0x04]
        c.xmm[2] = c.xmm[1];  // 0002BE9B movaps xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0002BE9E mulss xmm2, xmm1
        c.xmm[1] = c.xmm[0];  // 0002BEA2 movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0002BEA5 mulss xmm1, xmm0
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0002BEA9 addss xmm2, xmm1
        if (!(c.xmm[2].f[0] > F(c.eax + 0xCu))) goto loc_0002BEB6;  // 0002BEB1 jbe 0x0002BEB6
    }
    SetLow8(c.eax, 0x1u);  // 0002BEB3 mov al, 0x01
    return Ret(c);  // 0002BEB5 ret
loc_0002BEB6:
    Push(c, c.esi);  // 0002BEB6 push esi
    c.esi = R32(c.eax + 0x14u);  // 0002BEB7 mov esi, [eax+0x14]
    c.ecx = 0u;  // 0002BEBA xor ecx, ecx
    if (int32_t(c.esi) <= 0) goto loc_0002BEF7;  // 0002BEBE jle 0x0002BEF7
    c.edx = R32(c.eax + 0x1Cu);  // 0002BEC0 mov edx, [eax+0x1C]
    c.eax = R32(c.eax + 0x18u);  // 0002BEC3 mov eax, [eax+0x18]
    goto loc_0002BED0;  // 0002BEC6 jmp 0x0002BED0
loc_0002BED0:
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0002BED0 movss xmm0, dword ptr [eax+0x04]
    LoadSS(c, 1, R32(c.eax));  // 0002BED5 movss xmm1, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edi + 0x48u));  // 0002BED9 mulss xmm0, [edi+0x48]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edi + 0x44u));  // 0002BEDE mulss xmm1, [edi+0x44]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0002BEE3 addss xmm0, xmm1
    if (c.xmm[0].f[0] > F(c.edx)) goto loc_0002BEFB;  // 0002BEEA jnbe 0x0002BEFB
    c.ecx = c.ecx + 1u;  // 0002BEEC inc ecx
    c.eax = c.eax + 0x8u;  // 0002BEED add eax, 0x08
    c.edx = c.edx + 0x4u;  // 0002BEF0 add edx, 0x04
    if (int32_t(c.ecx) < int32_t(c.esi)) goto loc_0002BED0;  // 0002BEF5 jl 0x0002BED0
loc_0002BEF7:
    SetLow8(c.eax, 0u);  // 0002BEF7 xor al, al
    c.esi = Pop(c);  // 0002BEF9 pop esi
    return Ret(c);  // 0002BEFA ret
loc_0002BEFB:
    SetLow8(c.eax, 0x1u);  // 0002BEFB mov al, 0x01
    c.esi = Pop(c);  // 0002BEFD pop esi
    return Ret(c);  // 0002BEFE ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00014CE0) { decomp::StdString_AssignSubstr(ctx); }
DECOMP_FUNC(00014ED0) { decomp::NameMap_Insert(ctx); }
DECOMP_FUNC(00021AA0) { decomp::StdMap_BuyNode(ctx); }
DECOMP_FUNC(0002BD10) { decomp::Live_ConfirmFriendJoin(ctx); }
DECOMP_FUNC(0002BE70) { decomp::NavNode_PointOutside(ctx); }
