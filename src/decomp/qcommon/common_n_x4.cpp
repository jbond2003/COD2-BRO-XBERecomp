// qcommon/common_n_x4: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_002CFCB0 (002CFCB0): not in the symbol list
void Func_002CFCB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x9600FCu);  // 002CFCB0 mov eax, [0x009600FC]
    c.esp = c.esp - 0xA4u;  // 002CFCB5 sub esp, 0xA4
    Push(c, c.ebx);  // 002CFCBB push ebx
    c.ebx = 0u;  // 002CFCBC xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 002CFCC0 push esi
    Push(c, c.edi);  // 002CFCC1 push edi
    if (ua != ub) {  // 002CFCC2 jz 0x002CFCE3
        c.ecx = R32(c.esp + 0x1Cu);  // 002CFCC4 mov ecx, [esp+0x1C]
        c.edi = R32(0x960100u);  // 002CFCC8 mov edi, [0x00960100]
        Push(c, c.ecx);  // 002CFCCE push ecx
        CallAt(c, 0x00023510, 0x002CFCD4);  // 002CFCCF call 0x00023510
        c.edx = R32(0x9600FCu);  // 002CFCD4 mov edx, [0x009600FC]
        Push(c, c.edx);  // 002CFCDA push edx
        CallAt(c, 0x000428D0, 0x002CFCE0);  // 002CFCDB call 0x000428D0
        c.esp = c.esp + 0x8u;  // 002CFCE0 add esp, 0x08
    }
    Push(c, c.ebp);  // 002CFCE3 push ebp
    Push(c, c.ebx);  // 002CFCE4 push ebx
    c.ebp = 0xFu;  // 002CFCE5 mov ebp, 0x0F
    Push(c, 0x82DFEBu);  // 002CFCEA push 0x82DFEB
    c.ecx = c.esp + 0xA0u;  // 002CFCEF lea ecx, [esp+0xA0]
    W32(0x9600FCu, c.ebx);  // 002CFCF6 mov [0x009600FC], ebx
    W32(0x960100u, c.ebx);  // 002CFCFC mov [0x00960100], ebx
    W32(0x960104u, c.ebx);  // 002CFD02 mov [0x00960104], ebx
    W32(c.esp + 0xB8u, c.ebp);  // 002CFD08 mov [esp+0xB8], ebp
    W32(c.esp + 0xB4u, c.ebx);  // 002CFD0F mov [esp+0xB4], ebx
    W8(c.esp + 0xA4u, uint8_t((c.ebx & 0xFF)));  // 002CFD16 mov byte ptr [esp+0xA4], bl
    W32(0x929CD8u, c.ebx);  // 002CFD1D mov [0x00929CD8], ebx
    CallAt(c, 0x00015920, 0x002CFD28);  // 002CFD23 call 0x00015920
    c.eax = c.esp + 0x98u;  // 002CFD28 lea eax, [esp+0x98]
    Push(c, c.eax);  // 002CFD2F push eax
    Push(c, 0x833210u);  // 002CFD30 push 0x833210
    Push(c, 0x833200u);  // 002CFD35 push 0x833200
    CallAt(c, 0x002CA430, 0x002CFD3F);  // 002CFD3A call 0x002CA430
    c.esp = c.esp + 0xCu;  // 002CFD3F add esp, 0x0C
    CallAt(c, 0x00022460, 0x002CFD47);  // 002CFD42 call 0x00022460
    W32(c.esp + 0x18u, c.eax);  // 002CFD47 mov [esp+0x18], eax
    W8(c.eax + 0x29u, uint8_t(0x1u));  // 002CFD4B mov byte ptr [eax+0x29], 0x01
    c.eax = R32(c.esp + 0x18u);  // 002CFD4F mov eax, [esp+0x18]
    W32(c.eax + 0x4u, c.eax);  // 002CFD53 mov [eax+0x04], eax
    c.eax = R32(c.esp + 0x18u);  // 002CFD56 mov eax, [esp+0x18]
    W32(c.eax, c.eax);  // 002CFD5A mov [eax], eax
    c.eax = R32(c.esp + 0x18u);  // 002CFD5C mov eax, [esp+0x18]
    W32(c.eax + 0x8u, c.eax);  // 002CFD60 mov [eax+0x08], eax
    c.esi = c.esp + 0x98u;  // 002CFD63 lea esi, [esp+0x98]
    W32(c.esp + 0x1Cu, c.ebx);  // 002CFD6A mov [esp+0x1C], ebx
    CallAt(c, 0x002B86B0, 0x002CFD73);  // 002CFD6E call 0x002B86B0
    if (c.eax == c.ebx) goto loc_002CFFFA;  // 002CFD75 jz 0x002CFFFA
    goto loc_002CFD80;  // 002CFD7B jmp 0x002CFD80
loc_002CFD80:
    c.edx = 0x98B2A0u;  // 002CFD80 mov edx, 0x98B2A0
    c.edx = c.edx - c.eax;  // 002CFD85 sub edx, eax
loc_002CFD87:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002CFD87 mov cl, byte ptr [eax]
    W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 002CFD89 mov byte ptr [edx+eax*1], cl
    c.eax = c.eax + 1u;  // 002CFD8C inc eax
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002CFD87;  // 002CFD8F jnz 0x002CFD87
    Push(c, 0x5Cu);  // 002CFD91 push 0x5C
    Push(c, 0x98B2A0u);  // 002CFD93 push 0x98B2A0
    CallAt(c, 0x001EFD40, 0x002CFD9D);  // 002CFD98 call 0x001EFD40
    Push(c, 0x2Fu);  // 002CFD9D push 0x2F
    Push(c, 0x98B2A0u);  // 002CFD9F push 0x98B2A0
    c.esi = c.eax;  // 002CFDA4 mov esi, eax
    CallAt(c, 0x001EFD40, 0x002CFDAB);  // 002CFDA6 call 0x001EFD40
    c.esp = c.esp + 0x10u;  // 002CFDAB add esp, 0x10
    if (c.esi > c.eax) c.eax = c.esi;  // 002CFDB0 cmovnbe eax, esi
    if (c.eax != c.ebx) {  // 002CFDB5 jz 0x002CFDB9
        W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 002CFDB7 mov byte ptr [eax], bl
    }
    SetLow8(c.ecx, uint32_t(R8(0x98B2A0u)));  // 002CFDB9 mov cl, byte ptr [0x0098B2A0]
    ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
    c.edx = 0x98B2A0u;  // 002CFDC1 mov edx, 0x98B2A0
    c.esi = c.edx;  // 002CFDC6 mov esi, edx
    if (ua == ub) goto loc_002CFDE5;  // 002CFDC8 jz 0x002CFDE5
    // 002CFDCA lea ebx, [ebx] (filler)
loc_002CFDD0:
    if ((c.ecx & 0xFF) != 0x2Fu) {  // 002CFDD3 jz 0x002CFDDA
        if ((c.ecx & 0xFF) != 0x5Cu) goto loc_002CFDDD;  // 002CFDD8 jnz 0x002CFDDD
    }
    c.esi = c.edx + 0x1u;  // 002CFDDA lea esi, [edx+0x01]
loc_002CFDDD:
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x1u)));  // 002CFDDD mov cl, byte ptr [edx+0x01]
    c.edx = c.edx + 1u;  // 002CFDE0 inc edx
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002CFDD0;  // 002CFDE3 jnz 0x002CFDD0
loc_002CFDE5:
    c.edx = 0x98B1A0u;  // 002CFDE5 mov edx, 0x98B1A0
    c.eax = c.esi;  // 002CFDEA mov eax, esi
    c.edx = c.edx - c.esi;  // 002CFDEC sub edx, esi
    // 002CFDEE mov edi, edi (filler)
loc_002CFDF0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002CFDF0 mov cl, byte ptr [eax]
    W8(c.eax + c.edx * 1, uint8_t((c.ecx & 0xFF)));  // 002CFDF2 mov byte ptr [eax+edx*1], cl
    c.eax = c.eax + 1u;  // 002CFDF5 inc eax
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002CFDF0;  // 002CFDF8 jnz 0x002CFDF0
    c.eax = 0x98B1A0u;  // 002CFDFA mov eax, 0x98B1A0
    W32(c.esp + 0x40u, c.ebp);  // 002CFDFF mov [esp+0x40], ebp
    W32(c.esp + 0x3Cu, c.ebx);  // 002CFE03 mov [esp+0x3C], ebx
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 002CFE07 mov byte ptr [esp+0x2C], bl
    c.edx = c.eax + 0x1u;  // 002CFE0B lea edx, [eax+0x01]
    // 002CFE0E mov edi, edi (filler)
loc_002CFE10:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002CFE10 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002CFE12 inc eax
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002CFE10;  // 002CFE15 jnz 0x002CFE10
    c.eax = c.eax - c.edx;  // 002CFE17 sub eax, edx
    Push(c, c.eax);  // 002CFE19 push eax
    Push(c, 0x98B1A0u);  // 002CFE1A push 0x98B1A0
    c.ecx = c.esp + 0x30u;  // 002CFE1F lea ecx, [esp+0x30]
    CallAt(c, 0x00015920, 0x002CFE28);  // 002CFE23 call 0x00015920
    c.ecx = c.esp + 0x28u;  // 002CFE28 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 002CFE2C push ecx
    c.eax = c.esp + 0x18u;  // 002CFE2D lea eax, [esp+0x18]
    CallAt(c, 0x000223B0, 0x002CFE36);  // 002CFE31 call 0x000223B0
    c.esi = c.eax;  // 002CFE36 mov esi, eax
    c.ecx = c.esp + 0x28u;  // 002CFE38 lea ecx, [esp+0x28]
    c.eax = c.esp + 0x14u;  // 002CFE3C lea eax, [esp+0x14]
    CallAt(c, 0x00022300, 0x002CFE45);  // 002CFE40 call 0x00022300
    c.edi = 0u;  // 002CFE45 xor edi, edi
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x20u, c.eax);  // 002CFE49 mov [esp+0x20], eax
    if (ua == ub) goto loc_002CFE60;  // 002CFE4D jz 0x002CFE60
loc_002CFE50:
    c.edx = c.esp + 0x20u;  // 002CFE50 lea edx, [esp+0x20]
    c.edi = c.edi + 1u;  // 002CFE54 inc edi
    CallAt(c, 0x00022970, 0x002CFE5A);  // 002CFE55 call 0x00022970
    if (R32(c.esp + 0x20u) != c.esi) goto loc_002CFE50;  // 002CFE5E jnz 0x002CFE50
loc_002CFE60:
    c.eax = R32(c.esp + 0x40u);  // 002CFE60 mov eax, [esp+0x40]
    ua = c.edi; ub = c.ebx;
    c.esi = 0x10u;  // 002CFE66 mov esi, 0x10
    W8(c.esp + 0x13u, uint8_t((ua == ub) ? 1u : 0u));  // 002CFE6B setz byte ptr [esp+0x13]
    if (c.eax >= c.esi) {  // 002CFE72 jb 0x002CFE81
        c.edx = R32(c.esp + 0x2Cu);  // 002CFE74 mov edx, [esp+0x2C]
        Push(c, c.edx);  // 002CFE78 push edx
        CallAt(c, 0x000428D0, 0x002CFE7E);  // 002CFE79 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002CFE7E add esp, 0x04
    }
    ua = uint32_t(R8(c.esp + 0x13u)); ub = (c.ebx & 0xFF);
    W32(c.esp + 0x40u, c.ebp);  // 002CFE85 mov [esp+0x40], ebp
    W32(c.esp + 0x3Cu, c.ebx);  // 002CFE89 mov [esp+0x3C], ebx
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 002CFE8D mov byte ptr [esp+0x2C], bl
    if (ua == ub) goto loc_002CFFE6;  // 002CFE91 jz 0x002CFFE6
    c.eax = 0x98B1A0u;  // 002CFE97 mov eax, 0x98B1A0
    W32(c.esp + 0x94u, c.ebp);  // 002CFE9C mov [esp+0x94], ebp
    W32(c.esp + 0x90u, c.ebx);  // 002CFEA3 mov [esp+0x90], ebx
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 002CFEAA mov byte ptr [esp+0x80], bl
    c.edx = c.eax + 0x1u;  // 002CFEB1 lea edx, [eax+0x01]
loc_002CFEB4:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002CFEB4 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002CFEB6 inc eax
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002CFEB4;  // 002CFEB9 jnz 0x002CFEB4
    c.eax = c.eax - c.edx;  // 002CFEBB sub eax, edx
    Push(c, c.eax);  // 002CFEBD push eax
    Push(c, 0x98B1A0u);  // 002CFEBE push 0x98B1A0
    c.ecx = c.esp + 0x84u;  // 002CFEC3 lea ecx, [esp+0x84]
    CallAt(c, 0x00015920, 0x002CFECF);  // 002CFECA call 0x00015920
    c.eax = c.esp + 0x7Cu;  // 002CFECF lea eax, [esp+0x7C]
    Push(c, c.eax);  // 002CFED3 push eax
    c.ecx = c.esp + 0x24u;  // 002CFED4 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 002CFED8 push ecx
    c.edx = c.esp + 0x1Cu;  // 002CFED9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 002CFEDD push edx
    CallAt(c, 0x0001F560, 0x002CFEE3);  // 002CFEDE call 0x0001F560
    if (R32(c.esp + 0x94u) >= c.esi) {  // 002CFEEA jb 0x002CFEFC
        c.eax = R32(c.esp + 0x80u);  // 002CFEEC mov eax, [esp+0x80]
        Push(c, c.eax);  // 002CFEF3 push eax
        CallAt(c, 0x000428D0, 0x002CFEF9);  // 002CFEF4 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002CFEF9 add esp, 0x04
    }
    Push(c, 0x833518u);  // 002CFEFC push 0x833518
    Push(c, 0x98B1A0u);  // 002CFF01 push 0x98B1A0
    W32(c.esp + 0x9Cu, c.ebp);  // 002CFF06 mov [esp+0x9C], ebp
    W32(c.esp + 0x98u, c.ebx);  // 002CFF0D mov [esp+0x98], ebx
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 002CFF14 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x001F1443, 0x002CFF20);  // 002CFF1B call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002CFF20 add esp, 0x08
    ua = c.eax;
    c.eax = 0x98B1A0u;  // 002CFF25 mov eax, 0x98B1A0
    c.edx = c.eax + 0x1u;  // 002CFF2A lea edx, [eax+0x01]
    if (ua != 0) goto loc_002CFF95;  // 002CFF2D jnz 0x002CFF95
    W32(c.esp + 0x5Cu, c.ebp);  // 002CFF2F mov [esp+0x5C], ebp
    W32(c.esp + 0x58u, c.ebx);  // 002CFF33 mov [esp+0x58], ebx
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 002CFF37 mov byte ptr [esp+0x48], bl
    goto loc_002CFF40;  // 002CFF3B jmp 0x002CFF40
loc_002CFF40:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002CFF40 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002CFF42 inc eax
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002CFF40;  // 002CFF45 jnz 0x002CFF40
    c.eax = c.eax - c.edx;  // 002CFF47 sub eax, edx
    Push(c, c.eax);  // 002CFF49 push eax
    Push(c, 0x98B1A0u);  // 002CFF4A push 0x98B1A0
    c.ecx = c.esp + 0x4Cu;  // 002CFF4F lea ecx, [esp+0x4C]
    CallAt(c, 0x00015920, 0x002CFF58);  // 002CFF53 call 0x00015920
    c.edx = R32(0x9600FCu);  // 002CFF58 mov edx, [0x009600FC]
    c.ecx = c.esp + 0x44u;  // 002CFF5E lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 002CFF62 push ecx
    Push(c, c.edx);  // 002CFF63 push edx
    c.eax = c.esp + 0x28u;  // 002CFF64 lea eax, [esp+0x28]
    Push(c, c.eax);  // 002CFF68 push eax
    c.edi = 0x9600F8u;  // 002CFF69 mov edi, 0x9600F8
    CallAt(c, 0x0001F3F0, 0x002CFF73);  // 002CFF6E call 0x0001F3F0
    if (R32(c.esp + 0x5Cu) >= 0x10u) {  // 002CFF78 jb 0x002CFF87
        c.ecx = R32(c.esp + 0x48u);  // 002CFF7A mov ecx, [esp+0x48]
        Push(c, c.ecx);  // 002CFF7E push ecx
        CallAt(c, 0x000428D0, 0x002CFF84);  // 002CFF7F call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002CFF84 add esp, 0x04
    }
    W32(c.esp + 0x5Cu, c.ebp);  // 002CFF87 mov [esp+0x5C], ebp
    W32(c.esp + 0x58u, c.ebx);  // 002CFF8B mov [esp+0x58], ebx
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 002CFF8F mov byte ptr [esp+0x48], bl
    goto loc_002CFFE6;  // 002CFF93 jmp 0x002CFFE6
loc_002CFF95:
    W32(c.esp + 0x78u, c.ebp);  // 002CFF95 mov [esp+0x78], ebp
    W32(c.esp + 0x74u, c.ebx);  // 002CFF99 mov [esp+0x74], ebx
    W8(c.esp + 0x64u, uint8_t((c.ebx & 0xFF)));  // 002CFF9D mov byte ptr [esp+0x64], bl
loc_002CFFA1:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002CFFA1 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002CFFA3 inc eax
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002CFFA1;  // 002CFFA6 jnz 0x002CFFA1
    c.eax = c.eax - c.edx;  // 002CFFA8 sub eax, edx
    Push(c, c.eax);  // 002CFFAA push eax
    Push(c, 0x98B1A0u);  // 002CFFAB push 0x98B1A0
    c.ecx = c.esp + 0x68u;  // 002CFFB0 lea ecx, [esp+0x68]
    CallAt(c, 0x00015920, 0x002CFFB9);  // 002CFFB4 call 0x00015920
    c.ecx = c.esp + 0x60u;  // 002CFFB9 lea ecx, [esp+0x60]
    c.eax = 0x9600F8u;  // 002CFFBD mov eax, 0x9600F8
    CallAt(c, 0x0001F370, 0x002CFFC7);  // 002CFFC2 call 0x0001F370
    if (R32(c.esp + 0x78u) >= c.esi) {  // 002CFFCB jb 0x002CFFDA
        c.edx = R32(c.esp + 0x64u);  // 002CFFCD mov edx, [esp+0x64]
        Push(c, c.edx);  // 002CFFD1 push edx
        CallAt(c, 0x000428D0, 0x002CFFD7);  // 002CFFD2 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002CFFD7 add esp, 0x04
    }
    W32(c.esp + 0x78u, c.ebp);  // 002CFFDA mov [esp+0x78], ebp
    W32(c.esp + 0x74u, c.ebx);  // 002CFFDE mov [esp+0x74], ebx
    W8(c.esp + 0x64u, uint8_t((c.ebx & 0xFF)));  // 002CFFE2 mov byte ptr [esp+0x64], bl
loc_002CFFE6:
    c.esi = c.esp + 0x98u;  // 002CFFE6 lea esi, [esp+0x98]
    CallAt(c, 0x002B86B0, 0x002CFFF2);  // 002CFFED call 0x002B86B0
    if (c.eax != c.ebx) goto loc_002CFD80;  // 002CFFF4 jnz 0x002CFD80
loc_002CFFFA:
    c.eax = R32(0x9600FCu);  // 002CFFFA mov eax, [0x009600FC]
    ua = c.eax; ub = c.ebx;
    c.ebp = Pop(c);  // 002D0001 pop ebp
    if (ua == ub) {  // 002D0002 jnz 0x002D0008
        c.edi = 0u;  // 002D0004 xor edi, edi
        goto loc_002D0023;  // 002D0006 jmp 0x002D0023
    }
    c.ecx = R32(0x960100u);  // 002D0008 mov ecx, [0x00960100]
    c.ecx = c.ecx - c.eax;  // 002D000E sub ecx, eax
    c.eax = 0x92492493u;  // 002D0010 mov eax, 0x92492493
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 002D0015 imul ecx
    c.edx = c.edx + c.ecx;  // 002D0017 add edx, ecx
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 002D0019 sar edx, 0x04
    c.edi = c.edx;  // 002D001C mov edi, edx
    c.edi = c.edi >> 31u;  // 002D001E shr edi, 0x1F
    c.edi = c.edi + c.edx;  // 002D0021 add edi, edx
loc_002D0023:
    c.eax = R32(c.esp + 0x14u);  // 002D0023 mov eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 002D0027 mov ecx, [eax]
    Push(c, c.eax);  // 002D0029 push eax
    Push(c, c.ecx);  // 002D002A push ecx
    c.eax = c.esp + 0x24u;  // 002D002B lea eax, [esp+0x24]
    Push(c, c.eax);  // 002D002F push eax
    c.esi = c.esp + 0x1Cu;  // 002D0030 lea esi, [esp+0x1C]
    CallAt(c, 0x000212B0, 0x002D0039);  // 002D0034 call 0x000212B0
    c.ecx = R32(c.esp + 0x14u);  // 002D0039 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 002D003D push ecx
    CallAt(c, 0x000428D0, 0x002D0043);  // 002D003E call 0x000428D0
    c.eax = R32(c.esp + 0xB0u);  // 002D0043 mov eax, [esp+0xB0]
    c.esp = c.esp + 0x4u;  // 002D004A add esp, 0x04
    ua = c.eax; ub = 0x10u;
    W32(c.esp + 0x14u, c.ebx);  // 002D0050 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 002D0054 mov [esp+0x18], ebx
    if (ua >= ub) {  // 002D0058 jb 0x002D006A
        c.edx = R32(c.esp + 0x98u);  // 002D005A mov edx, [esp+0x98]
        Push(c, c.edx);  // 002D0061 push edx
        CallAt(c, 0x000428D0, 0x002D0067);  // 002D0062 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002D0067 add esp, 0x04
    }
    c.eax = c.edi;  // 002D006A mov eax, edi
    c.edi = Pop(c);  // 002D006C pop edi
    c.esi = Pop(c);  // 002D006D pop esi
    c.ebx = Pop(c);  // 002D006E pop ebx
    c.esp = c.esp + 0xA4u;  // 002D006F add esp, 0xA4
    return Ret(c);  // 002D0075 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002CFCB0) { decomp::exact::Func_002CFCB0(ctx); }
