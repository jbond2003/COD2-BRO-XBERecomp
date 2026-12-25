// game / g_main, agent 2 round 54: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;


// G_SpawnGEntityFromSpawnVars (002EDF30): (the map's keys of one entity) one entity spawned from the map: left out when the checkpoint has it already gone; 'transparent' and 'noshadow' parts, the 'on_' notify callbacks and auto threads set, its memory taken, the fields filled, the class's spawn function and the level script's own called
void G_SpawnGEntityFromSpawnVars(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x18u;  // 002EDF30 sub esp, 0x18
    c.eax = R32(c.esp + 0x1Cu);  // 002EDF33 mov eax, [esp+0x1C]
    c.eax = R32(c.edx + c.eax * 4 + 0x4u);  // 002EDF37 mov eax, [edx+eax*4+0x04]
    Push(c, c.ebx);  // 002EDF3B push ebx
    Push(c, c.ebp);  // 002EDF3C push ebp
    c.ebx = 0u;  // 002EDF3D xor ebx, ebx
    Push(c, c.esi);  // 002EDF3F push esi
    c.esi = R32(c.eax + 0x10u);  // 002EDF40 mov esi, [eax+0x10]
    c.eax = R32(c.eax + 0x14u);  // 002EDF43 mov eax, [eax+0x14]
    if (c.ecx >= c.esi) c.ecx = c.ebx;  // 002EDF48 cmovnb ecx, ebx
    c.esi = R32(c.eax + c.ecx * 4);  // 002EDF4B mov esi, [eax+ecx*4]
    Push(c, c.edi);  // 002EDF4E push edi
    c.edi = R32(c.esi + 0xC8u);  // 002EDF4F mov edi, [esi+0xC8]
    c.ebp = 0u;  // 002EDF55 xor ebp, ebp
    ua = c.edi; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.esi);  // 002EDF5A mov [esp+0x10], esi
    W32(c.esp + 0x20u, c.ebx);  // 002EDF5E mov [esp+0x20], ebx
    W32(c.esp + 0x14u, c.ebp);  // 002EDF62 mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebx);  // 002EDF66 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 002EDF6A mov [esp+0x1C], ebx
    W32(c.esp + 0x24u, c.edi);  // 002EDF6E mov [esp+0x24], edi
    if (ua == ub) goto loc_002EDFC1;  // 002EDF72 jz 0x002EDFC1
    c.eax = R32(0x95F4E0u);  // 002EDF74 mov eax, [0x0095F4E0]
    if (uint32_t(R8(c.eax + 0x390u)) == (c.ebx & 0xFF)) goto loc_002EDFA3;  // 002EDF7F jz 0x002EDFA3
    if (uint32_t(R8(c.eax)) == (c.ebx & 0xFF)) goto loc_002EDFA3;  // 002EDF83 jz 0x002EDFA3
    c.eax = R32(c.edx + 0x194u);  // 002EDF85 mov eax, [edx+0x194]
    if (c.eax == c.ebx) goto loc_002EDFA3;  // 002EDF8D jz 0x002EDFA3
    ua = c.edi; ub = R32(c.eax);
    c.eax = R32(c.eax + 0x4u);  // 002EDF91 mov eax, [eax+0x04]
    c.ecx = c.edi;  // 002EDF94 mov ecx, edi
    if (ua >= ub) c.ecx = c.ebx;  // 002EDF96 cmovnb ecx, ebx
    if (uint32_t(R8(c.ecx + c.eax * 1)) == 0x2u) goto loc_002EE4C3;  // 002EDF9D jz 0x002EE4C3
loc_002EDFA3:
    c.eax = R32(c.edx + 0x194u);  // 002EDFA3 mov eax, [edx+0x194]
    if (c.eax == c.ebx) goto loc_002EDFC1;  // 002EDFAB jz 0x002EDFC1
    ua = c.edi; ub = R32(c.eax);
    c.edx = R32(c.eax + 0x4u);  // 002EDFAF mov edx, [eax+0x04]
    c.ecx = c.edi;  // 002EDFB2 mov ecx, edi
    if (ua >= ub) c.ecx = c.ebx;  // 002EDFB4 cmovnb ecx, ebx
    if (uint32_t(R8(c.ecx + c.edx * 1)) >= 0x1u) goto loc_002EE4C3;  // 002EDFBB jnb 0x002EE4C3
loc_002EDFC1:
    c.eax = R32(c.esi + 0xD0u);  // 002EDFC1 mov eax, [esi+0xD0]
    c.edi = 0u;  // 002EDFC7 xor edi, edi
    if (c.eax <= c.ebx) goto loc_002EE08C;  // 002EDFCB jbe 0x002EE08C
loc_002EDFD1:
    c.ecx = R32(c.esp + 0x10u);  // 002EDFD1 mov ecx, [esp+0x10]
    ua = c.edi; ub = R32(c.ecx + 0xD8u);
    c.edx = c.ecx;  // 002EDFDB mov edx, ecx
    c.ecx = R32(c.edx + 0xDCu);  // 002EDFDD mov ecx, [edx+0xDC]
    c.eax = c.edi;  // 002EDFE3 mov eax, edi
    if (ua >= ub) c.eax = c.ebx;  // 002EDFE5 cmovnb eax, ebx
    c.esi = c.ecx + c.eax * 8;  // 002EDFE8 lea esi, [ecx+eax*8]
    if ((uint32_t(R8(0x98F21Cu)) & 0x1u) == 0) {  // 002EDFF2 jnz 0x002EE00A
        W32(0x98F21Cu, R32(0x98F21Cu) | 0x1u);  // 002EDFF4 or dword ptr [0x0098F21C], 0x01
        c.eax = 0x833540u;  // 002EDFFB mov eax, 0x833540
        CallAt(c, 0x0001D830, 0x002EE005);  // 002EE000 call 0x0001D830
        W32(0x98F218u, c.eax);  // 002EE005 mov [0x0098F218], eax
    }
    if ((uint32_t(R8(0x98F21Cu)) & 0x2u) == 0) {  // 002EE011 jnz 0x002EE029
        W32(0x98F21Cu, R32(0x98F21Cu) | 0x2u);  // 002EE013 or dword ptr [0x0098F21C], 0x02
        c.eax = 0x833534u;  // 002EE01A mov eax, 0x833534
        CallAt(c, 0x0001D830, 0x002EE024);  // 002EE01F call 0x0001D830
        W32(0x98F214u, c.eax);  // 002EE024 mov [0x0098F214], eax
    }
    c.eax = R32(c.esi);  // 002EE029 mov eax, [esi]
    if (c.eax == R32(0x98F218u)) {  // 002EE031 jnz 0x002EE053
        c.edx = R32(c.esi + 0x4u);  // 002EE033 mov edx, [esi+0x04]
        Push(c, 0x82E058u);  // 002EE036 push 0x82E058
        Push(c, c.edx);  // 002EE03B push edx
        CallAt(c, 0x001F1443, 0x002EE041);  // 002EE03C call 0x001F1443
        c.esp = c.esp + 0x8u;  // 002EE041 add esp, 0x08
        ua = 0u; ub = c.eax;
        c.eax = 0u - c.eax;  // 002EE044 neg eax
        SetLow8(c.eax, (ua < ub) ? 0xFFFFFFFFu : 0u);  // 002EE046 sbb al, al
        SetLow8(c.eax, (c.eax & 0xFF) + 1u);  // 002EE048 inc al
        c.eax = (c.eax & 0xFF);  // 002EE04A movzx eax, al
        W32(c.esp + 0x18u, c.eax);  // 002EE04D mov [esp+0x18], eax
        goto loc_002EE079;  // 002EE051 jmp 0x002EE079
    }
    if (c.eax != R32(0x98F214u)) goto loc_002EE079;  // 002EE059 jnz 0x002EE079
    c.ecx = R32(c.esi + 0x4u);  // 002EE05B mov ecx, [esi+0x04]
    Push(c, 0x82E058u);  // 002EE05E push 0x82E058
    Push(c, c.ecx);  // 002EE063 push ecx
    CallAt(c, 0x001F1443, 0x002EE069);  // 002EE064 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002EE069 add esp, 0x08
    ua = 0u; ub = c.eax;
    c.eax = 0u - c.eax;  // 002EE06C neg eax
    SetLow8(c.eax, (ua < ub) ? 0xFFFFFFFFu : 0u);  // 002EE06E sbb al, al
    SetLow8(c.eax, (c.eax & 0xFF) + 1u);  // 002EE070 inc al
    c.edx = (c.eax & 0xFF);  // 002EE072 movzx edx, al
    W32(c.esp + 0x1Cu, c.edx);  // 002EE075 mov [esp+0x1C], edx
loc_002EE079:
    c.eax = R32(c.esp + 0x10u);  // 002EE079 mov eax, [esp+0x10]
    c.ecx = R32(c.eax + 0xD0u);  // 002EE07D mov ecx, [eax+0xD0]
    c.edi = c.edi + 1u;  // 002EE083 inc edi
    if (c.edi < c.ecx) goto loc_002EDFD1;  // 002EE086 jb 0x002EDFD1
loc_002EE08C:
    c.ecx = R32(c.esp + 0x10u);  // 002EE08C mov ecx, [esp+0x10]
    c.eax = R32(c.ecx + 0xD0u);  // 002EE090 mov eax, [ecx+0xD0]
    c.edi = 0u;  // 002EE096 xor edi, edi
    if (c.eax <= c.ebx) goto loc_002EE1FA;  // 002EE09A jbe 0x002EE1FA
loc_002EE0A0:
    c.edx = R32(c.esp + 0x10u);  // 002EE0A0 mov edx, [esp+0x10]
    ua = c.edi; ub = R32(c.edx + 0xD0u);
    c.ecx = c.edx;  // 002EE0AA mov ecx, edx
    c.edx = R32(c.ecx + 0xD4u);  // 002EE0AC mov edx, [ecx+0xD4]
    c.eax = c.edi;  // 002EE0B2 mov eax, edi
    if (ua >= ub) c.eax = c.ebx;  // 002EE0B4 cmovnb eax, ebx
    c.esi = c.edx + c.eax * 8;  // 002EE0B7 lea esi, [edx+eax*8]
    c.eax = R32(c.esi);  // 002EE0BA mov eax, [esi]
    Push(c, 0x833528u);  // 002EE0BC push 0x833528
    Push(c, c.eax);  // 002EE0C1 push eax
    CallAt(c, 0x001F1443, 0x002EE0C7);  // 002EE0C2 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002EE0C7 add esp, 0x08
    if (c.eax == 0) {  // 002EE0CC jnz 0x002EE0DA
        c.ecx = R32(c.esi + 0x4u);  // 002EE0CE mov ecx, [esi+0x04]
        W32(c.esp + 0x20u, c.ecx);  // 002EE0D1 mov [esp+0x20], ecx
        goto loc_002EE1E7;  // 002EE0D5 jmp 0x002EE1E7
    }
    c.eax = R32(c.esi);  // 002EE0DA mov eax, [esi]
    Push(c, 0x3u);  // 002EE0DC push 0x03
    Push(c, 0x833524u);  // 002EE0DE push 0x833524
    Push(c, c.eax);  // 002EE0E3 push eax
    CallAt(c, 0x001F1486, 0x002EE0E9);  // 002EE0E4 call 0x001F1486
    c.esp = c.esp + 0xCu;  // 002EE0E9 add esp, 0x0C
    if (c.eax != 0) goto loc_002EE1E7;  // 002EE0EE jnz 0x002EE1E7
    if (c.ebp != c.ebx) goto loc_002EE162;  // 002EE0F6 jnz 0x002EE162
    c.ecx = R32(0x95F568u);  // 002EE0F8 mov ecx, [0x0095F568]
    Push(c, c.ebx);  // 002EE0FE push ebx
    Push(c, 0x3Cu);  // 002EE0FF push 0x3C
    CallAt(c, 0x00044850, 0x002EE106);  // 002EE101 call 0x00044850
    if (c.eax == c.ebx) goto loc_002EE15C;  // 002EE108 jz 0x002EE15C
    W32(c.eax, c.ebx);  // 002EE10A mov [eax], ebx
    W32(c.eax + 0x4u, c.ebx);  // 002EE10C mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebx);  // 002EE10F mov [eax+0x08], ebx
    W32(c.eax + 0xCu, c.ebx);  // 002EE112 mov [eax+0x0C], ebx
    c.ecx = c.eax + 0x8u;  // 002EE115 lea ecx, [eax+0x08]
    W32(c.ecx + 0x8u, c.ebx);  // 002EE118 mov [ecx+0x08], ebx
    W32(c.ecx + 0xCu, c.ebx);  // 002EE11B mov [ecx+0x0C], ebx
    c.ecx = c.ecx + 0x8u;  // 002EE11E add ecx, 0x08
    W32(c.ecx + 0x8u, c.ebx);  // 002EE121 mov [ecx+0x08], ebx
    W32(c.ecx + 0xCu, c.ebx);  // 002EE124 mov [ecx+0x0C], ebx
    c.ecx = c.ecx + 0x8u;  // 002EE127 add ecx, 0x08
    W32(c.ecx + 0x8u, c.ebx);  // 002EE12A mov [ecx+0x08], ebx
    c.ecx = c.ecx + 0x8u;  // 002EE12D add ecx, 0x08
    W32(c.ecx + 0x4u, c.ebx);  // 002EE130 mov [ecx+0x04], ebx
    c.ecx = c.ecx + 0x8u;  // 002EE133 add ecx, 0x08
    W32(c.ecx, c.ebx);  // 002EE136 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 002EE138 mov [ecx+0x04], ebx
    c.ecx = c.ecx + 0x8u;  // 002EE13B add ecx, 0x08
    W32(c.ecx, c.ebx);  // 002EE13E mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 002EE140 mov [ecx+0x04], ebx
    W32(c.eax + 0x38u, c.ebx);  // 002EE143 mov [eax+0x38], ebx
    c.ecx = c.eax + 0xCu;  // 002EE146 lea ecx, [eax+0x0C]
    c.edx = 0x6u;  // 002EE149 mov edx, 0x06
    c.edi = c.edi;  // 002EE14E mov edi, edi
loc_002EE150:
    W32(c.ecx, c.ebx);  // 002EE150 mov [ecx], ebx
    c.ecx = c.ecx + 0x8u;  // 002EE152 add ecx, 0x08
    c.edx = c.edx - 1u;  // 002EE155 dec edx
    if (c.edx != 0) goto loc_002EE150;  // 002EE156 jnz 0x002EE150
    c.ebp = c.eax;  // 002EE158 mov ebp, eax
    goto loc_002EE15E;  // 002EE15A jmp 0x002EE15E
loc_002EE15C:
    c.ebp = 0u;  // 002EE15C xor ebp, ebp
loc_002EE15E:
    W32(c.esp + 0x14u, c.ebp);  // 002EE15E mov [esp+0x14], ebp
loc_002EE162:
    c.eax = R32(c.esi);  // 002EE162 mov eax, [esi]
    c.eax = c.eax + 0x3u;  // 002EE164 add eax, 0x03
    ua = c.eax;
    c.edx = R32(c.esi + 0x4u);  // 002EE167 mov edx, [esi+0x04]
    if (ua == 0) {  // 002EE16A jnz 0x002EE170
        c.esi = 0u;  // 002EE16C xor esi, esi
        goto loc_002EE1A9;  // 002EE16E jmp 0x002EE1A9
    }
    c.esi = c.eax;  // 002EE170 mov esi, eax
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 002EE172 mov al, byte ptr [eax]
    c.ecx = 0u;  // 002EE174 xor ecx, ecx
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) goto loc_002EE1A7;  // 002EE178 jz 0x002EE1A7
    c.ebx = c.ebx;  // 002EE17A lea ebx, [ebx]
loc_002EE180:
    if (int8_t((c.eax & 0xFF)) < int8_t(0x41u)) goto loc_002EE18A;  // 002EE182 jl 0x002EE18A
    if (int8_t((c.eax & 0xFF)) > int8_t(0x5Au)) goto loc_002EE18A;  // 002EE186 jnle 0x002EE18A
    SetLow8(c.eax, (c.eax & 0xFF) + 0x20u);  // 002EE188 add al, 0x20
loc_002EE18A:
    c.ebp = c.ecx;  // 002EE18A mov ebp, ecx
    c.ebp = c.ebp >> 27u;  // 002EE18C shr ebp, 0x1B
    c.ecx = c.ecx << 5u;  // 002EE18F shl ecx, 0x05
    c.ebp = c.ebp | c.ecx;  // 002EE192 or ebp, ecx
    c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 002EE194 movsx eax, al
    c.ebp = c.ebp ^ c.eax;  // 002EE197 xor ebp, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 002EE199 mov al, byte ptr [esi+0x01]
    c.esi = c.esi + 1u;  // 002EE19C inc esi
    ua = (c.eax & 0xFF); ub = (c.ebx & 0xFF);
    c.ecx = c.ebp;  // 002EE19F mov ecx, ebp
    if (ua != ub) goto loc_002EE180;  // 002EE1A1 jnz 0x002EE180
    c.ebp = R32(c.esp + 0x14u);  // 002EE1A3 mov ebp, [esp+0x14]
loc_002EE1A7:
    c.esi = c.ecx;  // 002EE1A7 mov esi, ecx
loc_002EE1A9:
    c.ecx = 0u;  // 002EE1A9 xor ecx, ecx
    if (c.edx == c.ebx) goto loc_002EE1DA;  // 002EE1AD jz 0x002EE1DA
    SetLow8(c.eax, uint32_t(R8(c.edx)));  // 002EE1AF mov al, byte ptr [edx]
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) goto loc_002EE1DA;  // 002EE1B3 jz 0x002EE1DA
loc_002EE1B5:
    if (int8_t((c.eax & 0xFF)) < int8_t(0x41u)) goto loc_002EE1BF;  // 002EE1B7 jl 0x002EE1BF
    if (int8_t((c.eax & 0xFF)) > int8_t(0x5Au)) goto loc_002EE1BF;  // 002EE1BB jnle 0x002EE1BF
    SetLow8(c.eax, (c.eax & 0xFF) + 0x20u);  // 002EE1BD add al, 0x20
loc_002EE1BF:
    c.ebp = c.ecx;  // 002EE1BF mov ebp, ecx
    c.ecx = c.ecx << 5u;  // 002EE1C1 shl ecx, 0x05
    c.ebp = c.ebp >> 27u;  // 002EE1C4 shr ebp, 0x1B
    c.ebp = c.ebp | c.ecx;  // 002EE1C7 or ebp, ecx
    c.ecx = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 002EE1C9 movsx ecx, al
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x1u)));  // 002EE1CC mov al, byte ptr [edx+0x01]
    c.ecx = c.ecx ^ c.ebp;  // 002EE1CF xor ecx, ebp
    c.edx = c.edx + 1u;  // 002EE1D1 inc edx
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) goto loc_002EE1B5;  // 002EE1D4 jnz 0x002EE1B5
    c.ebp = R32(c.esp + 0x14u);  // 002EE1D6 mov ebp, [esp+0x14]
loc_002EE1DA:
    Push(c, c.ecx);  // 002EE1DA push ecx
    c.eax = c.esp;  // 002EE1DB mov eax, esp
    W32(c.eax, c.ecx);  // 002EE1DD mov [eax], ecx
    Push(c, c.esi);  // 002EE1DF push esi
    c.eax = c.ebp;  // 002EE1E0 mov eax, ebp
    CallAt(c, 0x002B6EA0, 0x002EE1E7);  // 002EE1E2 call 0x002B6EA0
loc_002EE1E7:
    c.edx = R32(c.esp + 0x10u);  // 002EE1E7 mov edx, [esp+0x10]
    c.eax = R32(c.edx + 0xD0u);  // 002EE1EB mov eax, [edx+0xD0]
    c.edi = c.edi + 1u;  // 002EE1F1 inc edi
    if (c.edi < c.eax) goto loc_002EE0A0;  // 002EE1F4 jb 0x002EE0A0
loc_002EE1FA:
    c.esi = R32(c.esp + 0x2Cu);  // 002EE1FA mov esi, [esp+0x2C]
    ua = c.esi; ub = 0xFFFFFFFFu;
    c.eax = R32(0x95F638u);  // 002EE201 mov eax, [0x0095F638]
    if (ua == ub) {  // 002EE206 jnz 0x002EE210
        c.esi = R32(c.eax + 0x34u);  // 002EE208 mov esi, [eax+0x34]
        if (c.esi == 0xFFFFFFFFu) goto loc_002EE231;  // 002EE20E jz 0x002EE231
    }
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_002EE21F;  // 002EE212 jl 0x002EE21F
    if (int32_t(c.esi) >= int32_t(0x63u)) goto loc_002EE21F;  // 002EE217 jnl 0x002EE21F
    c.ecx = R32(c.eax + c.esi * 4 + 0x38u);  // 002EE219 mov ecx, [eax+esi*4+0x38]
    goto loc_002EE221;  // 002EE21D jmp 0x002EE221
loc_002EE21F:
    c.ecx = 0u;  // 002EE21F xor ecx, ecx
loc_002EE221:
    Push(c, 0x460u);  // 002EE221 push 0x460
    Push(c, 0x10u);  // 002EE226 push 0x10
    CallAt(c, 0x0028C0F0, 0x002EE22D);  // 002EE228 call 0x0028C0F0
    if (c.eax != c.ebx) goto loc_002EE244;  // 002EE22F jnz 0x002EE244
loc_002EE231:
    Push(c, 0x460u);  // 002EE231 push 0x460
    Push(c, 0x10u);  // 002EE236 push 0x10
    CallAt(c, 0x00042C50, 0x002EE23D);  // 002EE238 call 0x00042C50
    c.esp = c.esp + 0x8u;  // 002EE23D add esp, 0x08
    if (c.eax == c.ebx) goto loc_002EE24E;  // 002EE242 jz 0x002EE24E
loc_002EE244:
    Push(c, c.esi);  // 002EE244 push esi
    CallAt(c, 0x002D6BA0, 0x002EE24A);  // 002EE245 call 0x002D6BA0
    c.esi = c.eax;  // 002EE24A mov esi, eax
    goto loc_002EE250;  // 002EE24C jmp 0x002EE250
loc_002EE24E:
    c.esi = 0u;  // 002EE24E xor esi, esi
loc_002EE250:
    c.ecx = R32(0x985374u);  // 002EE250 mov ecx, [0x00985374]
    c.ecx = c.ecx + 1u;  // 002EE256 inc ecx
    ua = c.ebp; ub = c.ebx;
    W32(0x985374u, c.ecx);  // 002EE259 mov [0x00985374], ecx
    if (ua != ub) {  // 002EE25F jz 0x002EE267
        W32(c.esi + 0x234u, c.ebp);  // 002EE261 mov [esi+0x234], ebp
    }
    if (R32(c.esp + 0x18u) != c.ebx) {  // 002EE26B jz 0x002EE279
        CallAt(c, 0x002BE200, 0x002EE272);  // 002EE26D call 0x002BE200
        W8(c.eax + 0xEFu, uint8_t(0x1u));  // 002EE272 mov byte ptr [eax+0xEF], 0x01
    }
    if (R32(c.esp + 0x1Cu) != c.ebx) {  // 002EE27D jz 0x002EE28B
        CallAt(c, 0x002BE200, 0x002EE284);  // 002EE27F call 0x002BE200
        W8(c.eax + 0xEDu, uint8_t(uint32_t(R8(c.eax + 0xEDu)) | 0x2u));  // 002EE284 or byte ptr [eax+0xED], 0x02
    }
    c.ecx = R32(c.esp + 0x10u);  // 002EE28B mov ecx, [esp+0x10]
    c.eax = R32(c.esp + 0x24u);  // 002EE28F mov eax, [esp+0x24]
    Push(c, c.esi);  // 002EE293 push esi
    Push(c, c.ecx);  // 002EE294 push ecx
    W32(c.esi + 0x290u, c.eax);  // 002EE295 mov [esi+0x290], eax
    CallAt(c, 0x002D8A90, 0x002EE2A0);  // 002EE29B call 0x002D8A90
    c.eax = R32(c.esi + 0x25Cu);  // 002EE2A0 mov eax, [esi+0x25C]
    if (c.eax != c.ebx) {  // 002EE2A8 jz 0x002EE2B1
        c.edi = c.eax + 0x6u;  // 002EE2AA lea edi, [eax+0x06]
        if (c.edi != c.ebx) goto loc_002EE2B5;  // 002EE2AF jnz 0x002EE2B5
    }
    c.ecx = 0u;  // 002EE2B1 xor ecx, ecx
    goto loc_002EE2E3;  // 002EE2B3 jmp 0x002EE2E3
loc_002EE2B5:
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 002EE2B5 mov al, byte ptr [edi]
    c.ecx = 0u;  // 002EE2B7 xor ecx, ecx
    ua = (c.eax & 0xFF); ub = (c.ebx & 0xFF);
    c.edx = c.edi;  // 002EE2BB mov edx, edi
    if (ua == ub) goto loc_002EE2E3;  // 002EE2BD jz 0x002EE2E3
loc_002EE2C0:
    if (int8_t((c.eax & 0xFF)) < int8_t(0x41u)) goto loc_002EE2CA;  // 002EE2C2 jl 0x002EE2CA
    if (int8_t((c.eax & 0xFF)) > int8_t(0x5Au)) goto loc_002EE2CA;  // 002EE2C6 jnle 0x002EE2CA
    SetLow8(c.eax, (c.eax & 0xFF) + 0x20u);  // 002EE2C8 add al, 0x20
loc_002EE2CA:
    c.edi = c.ecx;  // 002EE2CA mov edi, ecx
    c.edi = c.edi >> 27u;  // 002EE2CC shr edi, 0x1B
    c.ecx = c.ecx << 5u;  // 002EE2CF shl ecx, 0x05
    c.edi = c.edi | c.ecx;  // 002EE2D2 or edi, ecx
    c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 002EE2D4 movsx eax, al
    c.edi = c.edi ^ c.eax;  // 002EE2D7 xor edi, eax
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x1u)));  // 002EE2D9 mov al, byte ptr [edx+0x01]
    c.edx = c.edx + 1u;  // 002EE2DC inc edx
    ua = (c.eax & 0xFF); ub = (c.ebx & 0xFF);
    c.ecx = c.edi;  // 002EE2DF mov ecx, edi
    if (ua != ub) goto loc_002EE2C0;  // 002EE2E1 jnz 0x002EE2C0
loc_002EE2E3:
    W32(c.esi + 0x260u, c.ecx);  // 002EE2E3 mov [esi+0x260], ecx
    c.ecx = R32(c.esp + 0x10u);  // 002EE2E9 mov ecx, [esp+0x10]
    c.ecx = c.ecx + 0xD8u;  // 002EE2ED add ecx, 0xD8
    CallAt(c, 0x00249B90, 0x002EE2F8);  // 002EE2F3 call 0x00249B90
    c.ecx = R32(0x95F4E0u);  // 002EE2F8 mov ecx, [0x0095F4E0]
    if (uint32_t(R8(c.ecx + 0x390u)) == (c.ebx & 0xFF)) goto loc_002EE311;  // 002EE304 jz 0x002EE311
    if (uint32_t(R8(c.ecx)) == (c.ebx & 0xFF)) goto loc_002EE311;  // 002EE308 jz 0x002EE311
    c.eax = c.esi;  // 002EE30A mov eax, esi
    CallAt(c, 0x002C7F00, 0x002EE311);  // 002EE30C call 0x002C7F00
loc_002EE311:
    c.edi = c.esi;  // 002EE311 mov edi, esi
    W8(0x95F528u, uint8_t(0x1u));  // 002EE313 mov byte ptr [0x0095F528], 0x01
    CallAt(c, 0x00269CB0, 0x002EE31F);  // 002EE31A call 0x00269CB0
    c.ecx = R32(c.esi + 0x140u);  // 002EE31F mov ecx, [esi+0x140]
    c.xmm[0] = X86Xmm{};  // 002EE325 xorps xmm0, xmm0
    W32(c.esi + 0x20u, c.ecx);  // 002EE328 mov [esi+0x20], ecx
    c.edx = R32(c.esi + 0x144u);  // 002EE32B mov edx, [esi+0x144]
    W32(c.esi + 0x24u, c.edx);  // 002EE331 mov [esi+0x24], edx
    c.eax = R32(c.esi + 0x148u);  // 002EE334 mov eax, [esi+0x148]
    W32(c.esi + 0x28u, c.eax);  // 002EE33A mov [esi+0x28], eax
    W32(c.esi + 0x14u, c.ebx);  // 002EE33D mov [esi+0x14], ebx
    W32(c.esi + 0x18u, c.ebx);  // 002EE340 mov [esi+0x18], ebx
    W32(c.esi + 0x1Cu, c.ebx);  // 002EE343 mov [esi+0x1C], ebx
    W32(c.esi + 0x34u, c.xmm[0].u[0]);  // 002EE346 movss [esi+0x34], xmm0
    W32(c.esi + 0x30u, c.xmm[0].u[0]);  // 002EE34B movss [esi+0x30], xmm0
    W32(c.esi + 0x2Cu, c.xmm[0].u[0]);  // 002EE350 movss [esi+0x2C], xmm0
    c.ecx = R32(c.esi + 0x140u);  // 002EE355 mov ecx, [esi+0x140]
    W32(c.esi + 0x140u, c.ecx);  // 002EE35B mov [esi+0x140], ecx
    c.edx = R32(c.esi + 0x144u);  // 002EE361 mov edx, [esi+0x144]
    W32(c.esi + 0x144u, c.edx);  // 002EE367 mov [esi+0x144], edx
    c.eax = R32(c.esi + 0x148u);  // 002EE36D mov eax, [esi+0x148]
    W32(c.esi + 0x148u, c.eax);  // 002EE373 mov [esi+0x148], eax
    c.ecx = R32(c.esi + 0x150u);  // 002EE379 mov ecx, [esi+0x150]
    W32(c.esi + 0x44u, c.ecx);  // 002EE37F mov [esi+0x44], ecx
    c.edx = R32(c.esi + 0x154u);  // 002EE382 mov edx, [esi+0x154]
    W32(c.esi + 0x48u, c.edx);  // 002EE388 mov [esi+0x48], edx
    c.eax = R32(c.esi + 0x158u);  // 002EE38B mov eax, [esi+0x158]
    W32(c.esi + 0x4Cu, c.eax);  // 002EE391 mov [esi+0x4C], eax
    W32(c.esi + 0x38u, c.ebx);  // 002EE394 mov [esi+0x38], ebx
    W32(c.esi + 0x3Cu, c.ebx);  // 002EE397 mov [esi+0x3C], ebx
    W32(c.esi + 0x40u, c.ebx);  // 002EE39A mov [esi+0x40], ebx
    W32(c.esi + 0x58u, c.xmm[0].u[0]);  // 002EE39D movss [esi+0x58], xmm0
    W32(c.esi + 0x54u, c.xmm[0].u[0]);  // 002EE3A2 movss [esi+0x54], xmm0
    W32(c.esi + 0x50u, c.xmm[0].u[0]);  // 002EE3A7 movss [esi+0x50], xmm0
    c.ecx = R32(c.esi + 0x150u);  // 002EE3AC mov ecx, [esi+0x150]
    W32(c.esi + 0x150u, c.ecx);  // 002EE3B2 mov [esi+0x150], ecx
    c.edx = R32(c.esi + 0x154u);  // 002EE3B8 mov edx, [esi+0x154]
    W32(c.esi + 0x154u, c.edx);  // 002EE3BE mov [esi+0x154], edx
    c.eax = R32(c.esi + 0x158u);  // 002EE3C4 mov eax, [esi+0x158]
    W32(c.esi + 0x158u, c.eax);  // 002EE3CA mov [esi+0x158], eax
    c.eax = R32(0x95F49Cu);  // 002EE3D0 mov eax, [0x0095F49C]
    ua = c.eax; ub = c.ebx;
    W8(0x95F528u, uint8_t((c.ebx & 0xFF)));  // 002EE3D7 mov byte ptr [0x0095F528], bl
    if (ua == ub) goto loc_002EE41D;  // 002EE3DD jz 0x002EE41D
    c.edx = R32(c.eax + 0x804u);  // 002EE3DF mov edx, [eax+0x804]
    if (c.edx == c.ebx) goto loc_002EE41D;  // 002EE3E7 jz 0x002EE41D
    c.edi = R32(c.esp + 0x10u);  // 002EE3E9 mov edi, [esp+0x10]
    c.ecx = R32(c.edi + 0xD0u);  // 002EE3ED mov ecx, [edi+0xD0]
    if (c.ecx != c.ebx) {  // 002EE3F5 jz 0x002EE40C
        c.eax = R32(c.edi + 0xD4u);  // 002EE3F7 mov eax, [edi+0xD4]
        Push(c, c.ecx);  // 002EE3FD push ecx
        Push(c, c.eax);  // 002EE3FE push eax
        CallAt(c, c.edx, 0x002EE401);  // 002EE3FF call edx
        c.esp = c.esp + 0x8u;  // 002EE401 add esp, 0x08
        W32(c.esi + 0x428u, c.eax);  // 002EE404 mov [esi+0x428], eax
        goto loc_002EE427;  // 002EE40A jmp 0x002EE427
    }
    c.eax = 0u;  // 002EE40C xor eax, eax
    Push(c, c.ecx);  // 002EE40E push ecx
    Push(c, c.eax);  // 002EE40F push eax
    CallAt(c, c.edx, 0x002EE412);  // 002EE410 call edx
    c.esp = c.esp + 0x8u;  // 002EE412 add esp, 0x08
    W32(c.esi + 0x428u, c.eax);  // 002EE415 mov [esi+0x428], eax
    goto loc_002EE427;  // 002EE41B jmp 0x002EE427
loc_002EE41D:
    c.edi = R32(c.esp + 0x10u);  // 002EE41D mov edi, [esp+0x10]
    W32(c.esi + 0x428u, c.ebx);  // 002EE421 mov [esi+0x428], ebx
loc_002EE427:
    CallAt(c, 0x002FB310, 0x002EE42C);  // 002EE427 call 0x002FB310
    c.edx = R32(c.esp + 0x20u);  // 002EE42C mov edx, [esp+0x20]
    if (c.edx == c.ebx) goto loc_002EE493;  // 002EE432 jz 0x002EE493
    SetLow8(c.ecx, uint32_t(R8(c.edx)));  // 002EE434 mov cl, byte ptr [edx]
    c.eax = 0u;  // 002EE436 xor eax, eax
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_002EE466;  // 002EE43A jz 0x002EE466
    c.esp = c.esp;  // 002EE43C lea esp, [esp]
loc_002EE440:
    if (int8_t((c.ecx & 0xFF)) < int8_t(0x41u)) goto loc_002EE44D;  // 002EE443 jl 0x002EE44D
    if (int8_t((c.ecx & 0xFF)) > int8_t(0x5Au)) goto loc_002EE44D;  // 002EE448 jnle 0x002EE44D
    SetLow8(c.ecx, (c.ecx & 0xFF) + 0x20u);  // 002EE44A add cl, 0x20
loc_002EE44D:
    c.ebp = c.eax;  // 002EE44D mov ebp, eax
    c.ebp = c.ebp >> 27u;  // 002EE44F shr ebp, 0x1B
    c.eax = c.eax << 5u;  // 002EE452 shl eax, 0x05
    c.ebp = c.ebp | c.eax;  // 002EE455 or ebp, eax
    c.ecx = uint32_t(int32_t(int8_t((c.ecx & 0xFF))));  // 002EE457 movsx ecx, cl
    c.ebp = c.ebp ^ c.ecx;  // 002EE45A xor ebp, ecx
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x1u)));  // 002EE45C mov cl, byte ptr [edx+0x01]
    c.edx = c.edx + 1u;  // 002EE45F inc edx
    ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
    c.eax = c.ebp;  // 002EE462 mov eax, ebp
    if (ua != ub) goto loc_002EE440;  // 002EE464 jnz 0x002EE440
loc_002EE466:
    c.ecx = R32(0x922EB8u);  // 002EE466 mov ecx, [0x00922EB8]
    Push(c, c.ecx);  // 002EE46C push ecx
    Push(c, c.ecx);  // 002EE46D push ecx
    Push(c, c.ecx);  // 002EE46E push ecx
    c.ecx = c.esp;  // 002EE46F mov ecx, esp
    W32(c.ecx, c.ebx);  // 002EE471 mov [ecx], ebx
    Push(c, c.ecx);  // 002EE473 push ecx
    c.ecx = c.esp;  // 002EE474 mov ecx, esp
    W32(c.ecx, c.ebx);  // 002EE476 mov [ecx], ebx
    c.ecx = R32(c.esi + 0x224u);  // 002EE478 mov ecx, [esi+0x224]
    Push(c, c.ecx);  // 002EE47E push ecx
    c.edx = c.esp;  // 002EE47F mov edx, esp
    W32(c.edx, c.ecx);  // 002EE481 mov [edx], ecx
    c.edx = R32(0x95F49Cu);  // 002EE483 mov edx, [0x0095F49C]
    Push(c, c.eax);  // 002EE489 push eax
    CallAt(c, R32(c.edx + 0x880u), 0x002EE490);  // 002EE48A call [edx+0x880]
    c.esp = c.esp + 0x18u;  // 002EE490 add esp, 0x18
loc_002EE493:
    c.ecx = R32(c.esi + 0x234u);  // 002EE493 mov ecx, [esi+0x234]
    if (c.ecx != c.ebx) {  // 002EE49B jz 0x002EE4AA
        c.eax = R32(0x97A7E4u);  // 002EE49D mov eax, [0x0097A7E4]
        Push(c, c.ebx);  // 002EE4A2 push ebx
        Push(c, c.eax);  // 002EE4A3 push eax
        Push(c, c.esi);  // 002EE4A4 push esi
        CallAt(c, 0x002B6DE0, 0x002EE4AA);  // 002EE4A5 call 0x002B6DE0
    }
    c.eax = R32(c.edi + 0x14u);  // 002EE4AA mov eax, [edi+0x14]
    if (c.eax == c.ebx) goto loc_002EE4C3;  // 002EE4AF jz 0x002EE4C3
    if (R32(c.eax) != 0x6F6D6273u) goto loc_002EE4C3;  // 002EE4B7 jnz 0x002EE4C3
    W32(c.esi + 0x2A4u, R32(c.esi + 0x2A4u) | 0x800000u);  // 002EE4B9 or dword ptr [esi+0x2A4], 0x800000
loc_002EE4C3:
    c.edi = Pop(c);  // 002EE4C3 pop edi
    c.esi = Pop(c);  // 002EE4C4 pop esi
    c.ebp = Pop(c);  // 002EE4C5 pop ebp
    c.ebx = Pop(c);  // 002EE4C6 pop ebx
    c.esp = c.esp + 0x18u;  // 002EE4C7 add esp, 0x18
    return Ret(c, 0x4);  // 002EE4CA ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002EDF30) { decomp::G_SpawnGEntityFromSpawnVars(ctx); }
