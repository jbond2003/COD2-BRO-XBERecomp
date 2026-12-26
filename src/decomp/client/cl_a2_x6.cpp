// client/cl: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// IN_PadUpdate (00055E70)
// IN_PadUpdate: device changes, then each open port's state polled into its block; unless the playback object
// (0x0095f6fc, when 0x0095f538 is clear and its +0x44cb is set) supplies the port (its method +0x18 says so, and
// the pads count as blocked), the pressed and released edges of the buttons word; the analog buttons' held, pressed
// and released bytes (the edges only while not blocked)
void IN_PadUpdate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00055E70 sub esp, 0x08
    Push(c, c.ebx);  // 00055E73 push ebx
    Push(c, c.ebp);  // 00055E74 push ebp
    Push(c, c.esi);  // 00055E75 push esi
    Push(c, c.edi);  // 00055E76 push edi
    CallAt(c, 0x00055BC0, 0x00055E7C);  // 00055E77 call 0x00055BC0
    c.ebp = 0u;  // 00055E7C xor ebp, ebp
    c.edi = 0x902290u;  // 00055E7E mov edi, 0x902290
    W32(c.esp + 0x10u, c.ebp);  // 00055E83 mov [esp+0x10], ebp
    W32(c.esp + 0x14u, c.edi);  // 00055E87 mov [esp+0x14], edi
    goto loc_00055E90;  // 00055E8B jmp 0x00055E90
loc_00055E90:
    c.eax = R32(c.ebp + 0x90244Cu);  // 00055E90 mov eax, [ebp+0x90244C]
    ua = c.eax;
    c.esi = c.ebp + 0x902400u;  // 00055E98 lea esi, [ebp+0x902400]
    if (ua == 0) goto loc_000560B5;  // 00055E9E jz 0x000560B5
    Push(c, c.edi);  // 00055EA4 push edi
    Push(c, c.eax);  // 00055EA5 push eax
    CallAt(c, 0x007AC147, 0x00055EAB);  // 00055EA6 call 0x007AC147
    c.eax = c.edi + 0x4u;  // 00055EAB lea eax, [edi+0x04]
    c.edx = R32(c.eax);  // 00055EAE mov edx, [eax]
    c.ecx = c.esi;  // 00055EB0 mov ecx, esi
    W32(c.ecx, c.edx);  // 00055EB2 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00055EB4 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 00055EB7 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 00055EBA mov edx, [eax+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 00055EBD mov [ecx+0x08], edx
    c.edx = R32(c.eax + 0xCu);  // 00055EC0 mov edx, [eax+0x0C]
    SetLow16(c.eax, uint32_t(R16(c.eax + 0x10u)));  // 00055EC3 mov ax, word ptr [eax+0x10]
    W32(c.ecx + 0xCu, c.edx);  // 00055EC7 mov [ecx+0x0C], edx
    W16(c.ecx + 0x10u, uint16_t((c.eax & 0xFFFF)));  // 00055ECA mov word ptr [ecx+0x10], ax
    SetLow8(c.eax, uint32_t(R8(0x95F538u)));  // 00055ECE mov al, byte ptr [0x0095F538]
    ua = (c.eax & 0xFF);
    c.ecx = R32(0x95F6FCu);  // 00055ED5 mov ecx, [0x0095F6FC]
    if (ua != 0) goto loc_00055F03;  // 00055EDB jnz 0x00055F03
    if (c.ecx == 0) goto loc_00055F03;  // 00055EDF jz 0x00055F03
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x44CBu)));  // 00055EE1 mov al, byte ptr [ecx+0x44CB]
    if ((c.eax & 0xFF) == 0) goto loc_00055F03;  // 00055EE9 jz 0x00055F03
    c.eax = R32(c.esp + 0x10u);  // 00055EEB mov eax, [esp+0x10]
    c.edx = R32(c.ecx);  // 00055EEF mov edx, [ecx]
    Push(c, c.edi);  // 00055EF1 push edi
    Push(c, c.eax);  // 00055EF2 push eax
    CallAt(c, R32(c.edx + 0x18u), 0x00055EF6);  // 00055EF3 call [edx+0x18]
    if ((c.eax & 0xFF) == 0) goto loc_00055F03;  // 00055EF8 jz 0x00055F03
    W8(0x902560u, uint8_t(0x1u));  // 00055EFA mov byte ptr [0x00902560], 0x01
    goto loc_00055F27;  // 00055F01 jmp 0x00055F27
loc_00055F03:
    c.ecx = 0u;  // 00055F03 xor ecx, ecx
    SetLow16(c.ecx, uint32_t(R16(c.esi + 0x12u)));  // 00055F05 mov cx, word ptr [esi+0x12]
    c.eax = 0u;  // 00055F09 xor eax, eax
    SetLow16(c.eax, uint32_t(R16(c.esi)));  // 00055F0B mov ax, word ptr [esi]
    W8(0x902560u, uint8_t(0x0u));  // 00055F0E mov byte ptr [0x00902560], 0x00
    c.edx = c.ecx;  // 00055F15 mov edx, ecx
    c.edx = ~c.edx;  // 00055F17 not edx
    c.edx = c.edx & c.eax;  // 00055F19 and edx, eax
    c.eax = ~c.eax;  // 00055F1B not eax
    c.eax = c.eax & c.ecx;  // 00055F1D and eax, ecx
    W16(c.esi + 0x1Cu, uint16_t((c.edx & 0xFFFF)));  // 00055F1F mov word ptr [esi+0x1C], dx
    W16(c.esi + 0x26u, uint16_t((c.eax & 0xFFFF)));  // 00055F23 mov word ptr [esi+0x26], ax
loc_00055F27:
    SetLow16(c.eax, uint32_t(R16(c.esi)));  // 00055F27 mov ax, word ptr [esi]
    W16(c.esi + 0x12u, uint16_t((c.eax & 0xFFFF)));  // 00055F2A mov word ptr [esi+0x12], ax
    c.eax = 0u;  // 00055F2E xor eax, eax
loc_00055F30:
    if (c.eax == 0x7u) goto loc_00055F41;  // 00055F33 jz 0x00055F41
    if (c.eax == 0x6u) goto loc_00055F41;  // 00055F38 jz 0x00055F41
    ua = R8(c.esi + c.eax * 1 + 0x2u); ub = 0x1Eu;  // cmp byte ptr [esi+eax*1+0x02], 0x1E
    goto loc_00055F46;  // 00055F3F jmp 0x00055F46
loc_00055F41:
    ua = R8(c.esi + c.eax * 1 + 0x2u); ub = 0x80u;  // cmp byte ptr [esi+eax*1+0x02], 0x80
loc_00055F46:
    SetLow8(c.ecx, uint32_t(R8(0x902560u)));  // 00055F46 mov cl, byte ptr [0x00902560]
    SetLow8(c.ebx, ua > ub ? 1u : 0u);  // setnbe bl
    if ((c.ecx & 0xFF) != 0) goto loc_00055F87;  // 00055F51 jnz 0x00055F87
    SetLow8(c.ecx, uint32_t(R8(c.esi + c.eax * 1 + 0x14u)));  // 00055F53 mov cl, byte ptr [esi+eax*1+0x14]
    if ((c.ecx & 0xFF) != 0) goto loc_00055F66;  // 00055F59 jnz 0x00055F66
    if ((c.ebx & 0xFF) == 0) goto loc_00055F66;  // 00055F5D jz 0x00055F66
    c.edx = 0x1u;  // 00055F5F mov edx, 0x01
    goto loc_00055F68;  // 00055F64 jmp 0x00055F68
loc_00055F66:
    c.edx = 0u;  // 00055F66 xor edx, edx
loc_00055F68:
    ua = (c.ecx & 0xFF);
    W8(c.eax + c.ebp * 1 + 0x90241Eu, uint8_t((c.edx & 0xFF)));  // 00055F6A mov byte ptr [eax+ebp*1+0x90241E], dl
    if (ua == 0) goto loc_00055F7E;  // 00055F71 jz 0x00055F7E
    if ((c.ebx & 0xFF) != 0) goto loc_00055F7E;  // 00055F75 jnz 0x00055F7E
    c.ecx = 0x1u;  // 00055F77 mov ecx, 0x01
    goto loc_00055F80;  // 00055F7C jmp 0x00055F80
loc_00055F7E:
    c.ecx = 0u;  // 00055F7E xor ecx, ecx
loc_00055F80:
    W8(c.eax + c.ebp * 1 + 0x902428u, uint8_t((c.ecx & 0xFF)));  // 00055F80 mov byte ptr [eax+ebp*1+0x902428], cl
loc_00055F87:
    c.edi = c.eax + 0x2u;  // 00055F87 lea edi, [eax+0x02]
    c.ecx = c.edi - 0x1u;  // 00055F8A lea ecx, [edi-0x01]
    ua = c.ecx; ub = 0x7u;
    W8(c.esi + c.eax * 1 + 0x14u, uint8_t((c.ebx & 0xFF)));  // 00055F90 mov byte ptr [esi+eax*1+0x14], bl
    if (ua == ub) goto loc_00055FA2;  // 00055F94 jz 0x00055FA2
    if (c.ecx == 0x6u) goto loc_00055FA2;  // 00055F99 jz 0x00055FA2
    ua = R8(c.esi + c.eax * 1 + 0x3u); ub = 0x1Eu;  // cmp byte ptr [esi+eax*1+0x03], 0x1E
    goto loc_00055FA7;  // 00055FA0 jmp 0x00055FA7
loc_00055FA2:
    ua = R8(c.esi + c.eax * 1 + 0x3u); ub = 0x80u;  // cmp byte ptr [esi+eax*1+0x03], 0x80
loc_00055FA7:
    SetLow8(c.ecx, uint32_t(R8(0x902560u)));  // 00055FA7 mov cl, byte ptr [0x00902560]
    SetLow8(c.ebx, ua > ub ? 1u : 0u);  // setnbe bl
    if ((c.ecx & 0xFF) != 0) goto loc_00055FE8;  // 00055FB2 jnz 0x00055FE8
    SetLow8(c.ecx, uint32_t(R8(c.esi + c.eax * 1 + 0x15u)));  // 00055FB4 mov cl, byte ptr [esi+eax*1+0x15]
    if ((c.ecx & 0xFF) != 0) goto loc_00055FC7;  // 00055FBA jnz 0x00055FC7
    if ((c.ebx & 0xFF) == 0) goto loc_00055FC7;  // 00055FBE jz 0x00055FC7
    c.edx = 0x1u;  // 00055FC0 mov edx, 0x01
    goto loc_00055FC9;  // 00055FC5 jmp 0x00055FC9
loc_00055FC7:
    c.edx = 0u;  // 00055FC7 xor edx, edx
loc_00055FC9:
    ua = (c.ecx & 0xFF);
    W8(c.eax + c.ebp * 1 + 0x90241Fu, uint8_t((c.edx & 0xFF)));  // 00055FCB mov byte ptr [eax+ebp*1+0x90241F], dl
    if (ua == 0) goto loc_00055FDF;  // 00055FD2 jz 0x00055FDF
    if ((c.ebx & 0xFF) != 0) goto loc_00055FDF;  // 00055FD6 jnz 0x00055FDF
    c.ecx = 0x1u;  // 00055FD8 mov ecx, 0x01
    goto loc_00055FE1;  // 00055FDD jmp 0x00055FE1
loc_00055FDF:
    c.ecx = 0u;  // 00055FDF xor ecx, ecx
loc_00055FE1:
    W8(c.eax + c.ebp * 1 + 0x902429u, uint8_t((c.ecx & 0xFF)));  // 00055FE1 mov byte ptr [eax+ebp*1+0x902429], cl
loc_00055FE8:
    ua = c.edi; ub = 0x7u;
    W8(c.esi + c.eax * 1 + 0x15u, uint8_t((c.ebx & 0xFF)));  // 00055FEB mov byte ptr [esi+eax*1+0x15], bl
    if (ua == ub) goto loc_00055FFD;  // 00055FEF jz 0x00055FFD
    if (c.edi == 0x6u) goto loc_00055FFD;  // 00055FF4 jz 0x00055FFD
    ua = R8(c.esi + c.eax * 1 + 0x4u); ub = 0x1Eu;  // cmp byte ptr [esi+eax*1+0x04], 0x1E
    goto loc_00056002;  // 00055FFB jmp 0x00056002
loc_00055FFD:
    ua = R8(c.esi + c.eax * 1 + 0x4u); ub = 0x80u;  // cmp byte ptr [esi+eax*1+0x04], 0x80
loc_00056002:
    SetLow8(c.ecx, uint32_t(R8(0x902560u)));  // 00056002 mov cl, byte ptr [0x00902560]
    SetLow8(c.ebx, ua > ub ? 1u : 0u);  // setnbe bl
    if ((c.ecx & 0xFF) != 0) goto loc_00056043;  // 0005600D jnz 0x00056043
    SetLow8(c.ecx, uint32_t(R8(c.esi + c.eax * 1 + 0x16u)));  // 0005600F mov cl, byte ptr [esi+eax*1+0x16]
    if ((c.ecx & 0xFF) != 0) goto loc_00056022;  // 00056015 jnz 0x00056022
    if ((c.ebx & 0xFF) == 0) goto loc_00056022;  // 00056019 jz 0x00056022
    c.edx = 0x1u;  // 0005601B mov edx, 0x01
    goto loc_00056024;  // 00056020 jmp 0x00056024
loc_00056022:
    c.edx = 0u;  // 00056022 xor edx, edx
loc_00056024:
    ua = (c.ecx & 0xFF);
    W8(c.eax + c.ebp * 1 + 0x902420u, uint8_t((c.edx & 0xFF)));  // 00056026 mov byte ptr [eax+ebp*1+0x902420], dl
    if (ua == 0) goto loc_0005603A;  // 0005602D jz 0x0005603A
    if ((c.ebx & 0xFF) != 0) goto loc_0005603A;  // 00056031 jnz 0x0005603A
    c.ecx = 0x1u;  // 00056033 mov ecx, 0x01
    goto loc_0005603C;  // 00056038 jmp 0x0005603C
loc_0005603A:
    c.ecx = 0u;  // 0005603A xor ecx, ecx
loc_0005603C:
    W8(c.eax + c.ebp * 1 + 0x90242Au, uint8_t((c.ecx & 0xFF)));  // 0005603C mov byte ptr [eax+ebp*1+0x90242A], cl
loc_00056043:
    c.ecx = c.edi + 0x1u;  // 00056043 lea ecx, [edi+0x01]
    ua = c.ecx; ub = 0x7u;
    W8(c.esi + c.eax * 1 + 0x16u, uint8_t((c.ebx & 0xFF)));  // 00056049 mov byte ptr [esi+eax*1+0x16], bl
    if (ua == ub) goto loc_0005605B;  // 0005604D jz 0x0005605B
    if (c.ecx == 0x6u) goto loc_0005605B;  // 00056052 jz 0x0005605B
    ua = R8(c.esi + c.eax * 1 + 0x5u); ub = 0x1Eu;  // cmp byte ptr [esi+eax*1+0x05], 0x1E
    goto loc_00056060;  // 00056059 jmp 0x00056060
loc_0005605B:
    ua = R8(c.esi + c.eax * 1 + 0x5u); ub = 0x80u;  // cmp byte ptr [esi+eax*1+0x05], 0x80
loc_00056060:
    SetLow8(c.ecx, uint32_t(R8(0x902560u)));  // 00056060 mov cl, byte ptr [0x00902560]
    SetLow8(c.ebx, ua > ub ? 1u : 0u);  // setnbe bl
    if ((c.ecx & 0xFF) != 0) goto loc_000560A1;  // 0005606B jnz 0x000560A1
    SetLow8(c.ecx, uint32_t(R8(c.esi + c.eax * 1 + 0x17u)));  // 0005606D mov cl, byte ptr [esi+eax*1+0x17]
    if ((c.ecx & 0xFF) != 0) goto loc_00056080;  // 00056073 jnz 0x00056080
    if ((c.ebx & 0xFF) == 0) goto loc_00056080;  // 00056077 jz 0x00056080
    c.edx = 0x1u;  // 00056079 mov edx, 0x01
    goto loc_00056082;  // 0005607E jmp 0x00056082
loc_00056080:
    c.edx = 0u;  // 00056080 xor edx, edx
loc_00056082:
    ua = (c.ecx & 0xFF);
    W8(c.eax + c.ebp * 1 + 0x902421u, uint8_t((c.edx & 0xFF)));  // 00056084 mov byte ptr [eax+ebp*1+0x902421], dl
    if (ua == 0) goto loc_00056098;  // 0005608B jz 0x00056098
    if ((c.ebx & 0xFF) != 0) goto loc_00056098;  // 0005608F jnz 0x00056098
    c.ecx = 0x1u;  // 00056091 mov ecx, 0x01
    goto loc_0005609A;  // 00056096 jmp 0x0005609A
loc_00056098:
    c.ecx = 0u;  // 00056098 xor ecx, ecx
loc_0005609A:
    W8(c.eax + c.ebp * 1 + 0x90242Bu, uint8_t((c.ecx & 0xFF)));  // 0005609A mov byte ptr [eax+ebp*1+0x90242B], cl
loc_000560A1:
    W8(c.esi + c.eax * 1 + 0x17u, uint8_t((c.ebx & 0xFF)));  // 000560A1 mov byte ptr [esi+eax*1+0x17], bl
    c.eax = c.eax + 0x4u;  // 000560A5 add eax, 0x04
    if (int32_t(c.eax) < int32_t(0x8u)) goto loc_00055F30;  // 000560AB jl 0x00055F30
    c.edi = R32(c.esp + 0x14u);  // 000560B1 mov edi, [esp+0x14]
loc_000560B5:
    c.esi = R32(c.esp + 0x10u);  // 000560B5 mov esi, [esp+0x10]
    c.edi = c.edi + 0x16u;  // 000560B9 add edi, 0x16
    c.esi = c.esi + 1u;  // 000560BC inc esi
    c.ebp = c.ebp + 0x58u;  // 000560BD add ebp, 0x58
    ua = c.edi; ub = 0x9022E8u;
    W32(c.esp + 0x10u, c.esi);  // 000560C6 mov [esp+0x10], esi
    W32(c.esp + 0x14u, c.edi);  // 000560CA mov [esp+0x14], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_00055E90;  // 000560CE jl 0x00055E90
    c.edi = Pop(c);  // 000560D4 pop edi
    c.esi = Pop(c);  // 000560D5 pop esi
    c.ebp = Pop(c);  // 000560D6 pop ebp
    c.ebx = Pop(c);  // 000560D7 pop ebx
    c.esp = c.esp + 0x8u;  // 000560D8 add esp, 0x08
    return Ret(c);  // 000560DB ret
}

// SCR_DrawLoadingIcon (00292E60)
// SCR_DrawLoadingIcon: the loading icon's quad at its rectangle (0x8fef54..60: x0, y0, x1, y1 stored as x1 first),
// the current frame's texture (0x95f5e4 by the frame 0x95f604), blend mode 2, drawn
void SCR_DrawLoadingIcon(X86Context& c) {
    c.eax = c.esp - 0x64u;  // 00292E60 lea eax, [esp-0x64]
    c.esp = c.esp - 0x64u;  // 00292E64 sub esp, 0x64
    Push(c, c.eax);  // 00292E67 push eax
    CallAt(c, 0x0005DDB0, 0x00292E6D);  // 00292E68 call 0x0005DDB0
    c.ecx = R32(0x8FEF54u);  // 00292E6D mov ecx, [0x008FEF54]
    c.edx = R32(0x8FEF5Cu);  // 00292E73 mov edx, [0x008FEF5C]
    c.eax = R32(0x8FEF58u);  // 00292E79 mov eax, [0x008FEF58]
    Push(c, c.ecx);  // 00292E7E push ecx
    c.ecx = R32(0x8FEF60u);  // 00292E7F mov ecx, [0x008FEF60]
    Push(c, c.edx);  // 00292E85 push edx
    Push(c, c.eax);  // 00292E86 push eax
    Push(c, c.ecx);  // 00292E87 push ecx
    c.edx = c.esp + 0x14u;  // 00292E88 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00292E8C push edx
    CallAt(c, 0x0005DED0, 0x00292E92);  // 00292E8D call 0x0005DED0
    c.eax = R32(0x95F604u);  // 00292E92 mov eax, [0x0095F604]
    c.ecx = R32(c.eax * 4 + 0x95F5E4u);  // 00292E97 mov ecx, [eax*4+0x95F5E4]
    Push(c, c.ecx);  // 00292E9E push ecx
    c.edx = c.esp + 0x1Cu;  // 00292E9F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00292EA3 push edx
    CallAt(c, 0x0005DE20, 0x00292EA9);  // 00292EA4 call 0x0005DE20
    Push(c, 0x0u);  // 00292EA9 push 0x00
    c.eax = c.esp + 0x24u;  // 00292EAB lea eax, [esp+0x24]
    Push(c, 0x2u);  // 00292EAF push 0x02
    Push(c, c.eax);  // 00292EB1 push eax
    CallAt(c, 0x0005DE40, 0x00292EB7);  // 00292EB2 call 0x0005DE40
    c.ecx = c.esp + 0x2Cu;  // 00292EB7 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00292EBB push ecx
    CallAt(c, 0x0005E270, 0x00292EC1);  // 00292EBC call 0x0005E270
    c.esp = c.esp + 0x94u;  // 00292EC1 add esp, 0x94
    return Ret(c);  // 00292EC7 ret
}

// CL_RefGetFont (002BB7C0)
// CL_RefGetFont: the font of the language (0x0030f2b0 on "..." 0x0082d248) from the table at 0x0095f8d4; none for 7
// and 8
void CL_RefGetFont(X86Context& c) {
    Push(c, 0x0u);  // 002BB7C0 push 0x00
    c.eax = 0x82D248u;  // 002BB7C2 mov eax, 0x82D248
    CallAt(c, 0x0030F2B0, 0x002BB7CC);  // 002BB7C7 call 0x0030F2B0
    if (c.eax == 0x7u) goto loc_002BB7DE;  // 002BB7CF jz 0x002BB7DE
    if (c.eax == 0x8u) goto loc_002BB7DE;  // 002BB7D4 jz 0x002BB7DE
    c.eax = R32(c.eax * 4 + 0x95F8D4u);  // 002BB7D6 mov eax, [eax*4+0x95F8D4]
    return Ret(c);  // 002BB7DD ret
loc_002BB7DE:
    c.eax = 0u;  // 002BB7DE xor eax, eax
    return Ret(c);  // 002BB7E0 ret
}

// IN_InitCvars (002BE180)
// IN_InitCvars: the input cvars registered
void IN_InitCvars(X86Context& c) {
    Push(c, 0x21u);  // 002BE180 push 0x21
    Push(c, 0x82E098u);  // 002BE182 push 0x82E098
    Push(c, 0x83282Cu);  // 002BE187 push 0x83282C
    CallAt(c, 0x0029C2D0, 0x002BE191);  // 002BE18C call 0x0029C2D0
    Push(c, 0x21u);  // 002BE191 push 0x21
    Push(c, 0x82E058u);  // 002BE193 push 0x82E058
    Push(c, 0x832820u);  // 002BE198 push 0x832820
    W32(0x927C34u, c.eax);  // 002BE19D mov [0x00927C34], eax
    CallAt(c, 0x0029C2D0, 0x002BE1A7);  // 002BE1A2 call 0x0029C2D0
    Push(c, 0x1u);  // 002BE1A7 push 0x01
    Push(c, 0x832818u);  // 002BE1A9 push 0x832818
    Push(c, 0x832808u);  // 002BE1AE push 0x832808
    W32(0x9284DCu, c.eax);  // 002BE1B3 mov [0x009284DC], eax
    CallAt(c, 0x0029C2D0, 0x002BE1BD);  // 002BE1B8 call 0x0029C2D0
    Push(c, 0x100u);  // 002BE1BD push 0x100
    Push(c, 0x82E098u);  // 002BE1C2 push 0x82E098
    Push(c, 0x8327F4u);  // 002BE1C7 push 0x8327F4
    W32(0x929B54u, c.eax);  // 002BE1CC mov [0x00929B54], eax
    CallAt(c, 0x0029C2D0, 0x002BE1D6);  // 002BE1D1 call 0x0029C2D0
    Push(c, 0x1u);  // 002BE1D6 push 0x01
    Push(c, 0x8327F0u);  // 002BE1D8 push 0x8327F0
    Push(c, 0x8327E0u);  // 002BE1DD push 0x8327E0
    W32(0x929B18u, c.eax);  // 002BE1E2 mov [0x00929B18], eax
    CallAt(c, 0x0029C2D0, 0x002BE1EC);  // 002BE1E7 call 0x0029C2D0
    c.esp = c.esp + 0x3Cu;  // 002BE1EC add esp, 0x3C
    W32(0x929C30u, c.eax);  // 002BE1EF mov [0x00929C30], eax
    return Ret(c);  // 002BE1F4 ret
}

// CL_ParseServerMessage (002D54C0)
// CL_ParseServerMessage: the reliable acknowledge read (0x92F5F8, not below the reliable sequence 0x92F5F4 less
// 64), then the message's commands until svc_EOF (8): 1 nothing, 5 a server command (its sequence, then its text
// kept in the 64-slot ring 0x931608 when newer than 0x931600), 7 a snapshot; anything else is an error. A read past
// the message's end reads as -1 (0xff for the command byte)
void CL_ParseServerMessage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002D54C0 push ecx
    Push(c, c.ebp);  // 002D54C1 push ebp
    Push(c, c.esi);  // 002D54C2 push esi
    Push(c, c.edi);  // 002D54C3 push edi
    c.edi = c.eax;  // 002D54C4 mov edi, eax
    CallAt(c, 0x002AA5B0, 0x002D54CB);  // 002D54C6 call 0x002AA5B0
    c.ecx = R32(0x92F5F4u);  // 002D54CB mov ecx, [0x0092F5F4]
    c.edx = c.ecx - 0x40u;  // 002D54D1 lea edx, [ecx-0x40]
    ua = c.eax; ub = c.edx;
    W32(0x92F5F8u, c.eax);  // 002D54D6 mov [0x0092F5F8], eax
    if (int32_t(ua) >= int32_t(ub)) goto loc_002D54E3;  // 002D54DB jnl 0x002D54E3
    W32(0x92F5F8u, c.ecx);  // 002D54DD mov [0x0092F5F8], ecx
loc_002D54E3:
    c.eax = R32(c.edi + 0x10u);  // 002D54E3 mov eax, [edi+0x10]
    if (int32_t(c.eax) > int32_t(R32(c.edi + 0xCu))) {  // 002D54E9 jle 0x002D54FA
        Push(c, 0x834058u);  // 002D54EB push 0x834058
        Push(c, 0x1u);  // 002D54F0 push 0x01
        CallAt(c, 0x002938F0, 0x002D54F7);  // 002D54F2 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002D54F7 add esp, 0x08
    }
    c.ecx = R32(c.edi + 0x10u);  // 002D54FA mov ecx, [edi+0x10]
    c.eax = R32(c.edi + 0x4u);  // 002D54FD mov eax, [edi+0x04]
    SetLow8(c.edx, uint32_t(R8(c.eax + c.ecx * 1)));  // 002D5500 mov dl, byte ptr [eax+ecx*1]
    c.esi = R32(c.edi + 0xCu);  // 002D5503 mov esi, [edi+0x0C]
    c.ecx = c.ecx + 1u;  // 002D5506 inc ecx
    ua = c.ecx; ub = c.esi;
    W32(c.edi + 0x10u, c.ecx);  // 002D5509 mov [edi+0x10], ecx
    if (int32_t(ua) > int32_t(ub)) {  // 002D550C jle 0x002D5511
        SetLow8(c.edx, (c.edx & 0xFF) | 0xFFu);  // 002D550E or dl, 0xFF
    }
    c.ebp = (c.edx & 0xFF);  // 002D5511 movzx ebp, dl
    if (c.ebp == 0x8u) goto loc_002D55BF;  // 002D5517 jz 0x002D55BF
    c.edx = c.ebp;  // 002D551D mov edx, ebp
    c.edx = c.edx - 1u;  // 002D551F dec edx
    if (c.edx == 0) goto loc_002D54E3;  // 002D5520 jz 0x002D54E3
    ua = c.edx; ub = 0x4u;
    c.edx = c.edx - 0x4u;  // 002D5522 sub edx, 0x04
    if (ua != ub) {  // 002D5525 jz 0x002D5547
        ua = c.edx; ub = 0x2u;
        c.edx = c.edx - 0x2u;  // 002D5527 sub edx, 0x02
        if (ua != ub) {  // 002D552A jz 0x002D553E
            Push(c, c.ebp);  // 002D552C push ebp
            Push(c, 0x834020u);  // 002D552D push 0x834020
            Push(c, 0x1u);  // 002D5532 push 0x01
            CallAt(c, 0x002938F0, 0x002D5539);  // 002D5534 call 0x002938F0
            c.esp = c.esp + 0xCu;  // 002D5539 add esp, 0x0C
            goto loc_002D54E3;  // 002D553C jmp 0x002D54E3
        }
        c.eax = c.edi;  // 002D553E mov eax, edi
        CallAt(c, 0x002CCE80, 0x002D5545);  // 002D5540 call 0x002CCE80
        goto loc_002D54E3;  // 002D5545 jmp 0x002D54E3
    }
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.eax * 1)));  // 002D5547 mov dl, byte ptr [ecx+eax*1]
    c.ecx = c.ecx + 1u;  // 002D554A inc ecx
    W32(c.edi + 0x10u, c.ecx);  // 002D554B mov [edi+0x10], ecx
    W8(c.esp + 0xCu, uint8_t((c.edx & 0xFF)));  // 002D554E mov byte ptr [esp+0x0C], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.eax * 1)));  // 002D5552 mov dl, byte ptr [ecx+eax*1]
    c.ecx = c.ecx + 1u;  // 002D5555 inc ecx
    W32(c.edi + 0x10u, c.ecx);  // 002D5556 mov [edi+0x10], ecx
    c.ecx = c.ecx + 1u;  // 002D5559 inc ecx
    W8(c.esp + 0xDu, uint8_t((c.edx & 0xFF)));  // 002D555A mov byte ptr [esp+0x0D], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.eax * 1 - 0x1u)));  // 002D555E mov dl, byte ptr [ecx+eax*1-0x01]
    W32(c.edi + 0x10u, c.ecx);  // 002D5562 mov [edi+0x10], ecx
    SetLow8(c.eax, uint32_t(R8(c.ecx + c.eax * 1)));  // 002D5565 mov al, byte ptr [ecx+eax*1]
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 002D5568 mov byte ptr [esp+0x0F], al
    c.eax = c.ecx + 0x1u;  // 002D556C lea eax, [ecx+0x01]
    ua = c.eax; ub = c.esi;
    W8(c.esp + 0xEu, uint8_t((c.edx & 0xFF)));  // 002D5571 mov byte ptr [esp+0x0E], dl
    W32(c.edi + 0x10u, c.eax);  // 002D5575 mov [edi+0x10], eax
    if (int32_t(ua) > int32_t(ub)) {  // 002D5578 jle 0x002D5583
        c.esi = c.esi | 0xFFFFFFFFu;  // 002D557A or esi, 0xFFFFFFFF
        W32(c.esp + 0xCu, c.esi);  // 002D557D mov [esp+0x0C], esi
        goto loc_002D5587;  // 002D5581 jmp 0x002D5587
    }
    c.esi = R32(c.esp + 0xCu);  // 002D5583 mov esi, [esp+0x0C]
loc_002D5587:
    CallAt(c, 0x002AA4F0, 0x002D558C);  // 002D5587 call 0x002AA4F0
    if (int32_t(R32(0x931600u)) >= int32_t(c.esi)) goto loc_002D54E3;  // 002D5592 jnl 0x002D54E3
    W32(0x931600u, c.esi);  // 002D5598 mov [0x00931600], esi
    c.esi = c.esi & 0x3Fu;  // 002D559E and esi, 0x3F
    Push(c, 0x7Fu);  // 002D55A1 push 0x7F
    c.esi = c.esi << 7u;  // 002D55A3 shl esi, 0x07
    Push(c, c.eax);  // 002D55A6 push eax
    c.esi = c.esi + 0x931608u;  // 002D55A7 add esi, 0x931608
    Push(c, c.esi);  // 002D55AD push esi
    CallAt(c, 0x001EED80, 0x002D55B3);  // 002D55AE call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002D55B3 add esp, 0x0C
    W8(c.esi + 0x7Fu, uint8_t(0x0u));  // 002D55B6 mov byte ptr [esi+0x7F], 0x00
    goto loc_002D54E3;  // 002D55BA jmp 0x002D54E3
loc_002D55BF:
    c.edi = Pop(c);  // 002D55BF pop edi
    c.esi = Pop(c);  // 002D55C0 pop esi
    c.ebp = Pop(c);  // 002D55C1 pop ebp
    c.ecx = Pop(c);  // 002D55C2 pop ecx
    return Ret(c);  // 002D55C3 ret
}

// CL_RefreshConfigstrings (002D55D0)
// CL_RefreshConfigstrings: after a game state, each configstring (1024) that is empty or differs from the old one
// (old, an array of script strings beside it) set from it (0x11D600), the client game told of each one changed (0x15)
// and of the refresh first (0x16, with 0x92F094); then the system info read again
void CL_RefreshConfigstrings(X86Context& c) {
    uint32_t ua = 0;
    goto loc_002D55D0;
loc_002CCE00:
    c.eax = R32(0x9606BCu);  // 002CCE00 mov eax, [0x009606BC]
    ua = c.eax;
    Push(c, c.esi);  // 002CCE07 push esi
    Push(c, c.edi);  // 002CCE08 push edi
    if (ua != 0) {  // 002CCE09 jz 0x002CCE10
        c.esi = c.eax + 0x6u;  // 002CCE0B lea esi, [eax+0x06]
        goto loc_002CCE12;  // 002CCE0E jmp 0x002CCE12
    }
    c.esi = 0u;  // 002CCE10 xor esi, esi
loc_002CCE12:
    c.edi = 0x8340DCu;  // 002CCE12 mov edi, 0x8340DC
    c.ecx = c.esi;  // 002CCE17 mov ecx, esi
    CallAt(c, 0x002B8F50, 0x002CCE1E);  // 002CCE19 call 0x002B8F50
    Push(c, c.eax);  // 002CCE1E push eax
    CallAt(c, 0x001EEB81, 0x002CCE24);  // 002CCE1F call 0x001EEB81
    c.edi = 0x8340D0u;  // 002CCE24 mov edi, 0x8340D0
    c.ecx = c.esi;  // 002CCE29 mov ecx, esi
    W32(0x9617A4u, c.eax);  // 002CCE2B mov [0x009617A4], eax
    CallAt(c, 0x002B8F50, 0x002CCE35);  // 002CCE30 call 0x002B8F50
    Push(c, c.eax);  // 002CCE35 push eax
    CallAt(c, 0x001EEB81, 0x002CCE3B);  // 002CCE36 call 0x001EEB81
    c.esp = c.esp + 0x8u;  // 002CCE3B add esp, 0x08
    if (c.eax == 0) {  // 002CCE40 jnz 0x002CCE47
        CallAt(c, 0x0029FD60, 0x002CCE47);  // 002CCE42 call 0x0029FD60
    }
    c.edi = 0x8340C8u;  // 002CCE47 mov edi, 0x8340C8
    c.ecx = c.esi;  // 002CCE4C mov ecx, esi
    CallAt(c, 0x002B8F50, 0x002CCE53);  // 002CCE4E call 0x002B8F50
    c.edi = 0x8340BCu;  // 002CCE53 mov edi, 0x8340BC
    c.ecx = c.esi;  // 002CCE58 mov ecx, esi
    CallAt(c, 0x002B8F50, 0x002CCE5F);  // 002CCE5A call 0x002B8F50
    c.edi = 0x8340A8u;  // 002CCE5F mov edi, 0x8340A8
    c.ecx = c.esi;  // 002CCE64 mov ecx, esi
    CallAt(c, 0x002B8F50, 0x002CCE6B);  // 002CCE66 call 0x002B8F50
    c.edi = 0x834090u;  // 002CCE6B mov edi, 0x834090
    c.ecx = c.esi;  // 002CCE70 mov ecx, esi
    CallAt(c, 0x002B8F50, 0x002CCE77);  // 002CCE72 call 0x002B8F50
    c.edi = Pop(c);  // 002CCE77 pop edi
    c.esi = Pop(c);  // 002CCE78 pop esi
    return Ret(c);  // 002CCE79 ret
loc_002D55D0:
    c.edx = R32(0x93F7F8u);  // 002D55D0 mov edx, [0x0093F7F8]
    if (c.edx != 0) {  // 002D55D8 jz 0x002D55EA
        c.eax = R32(0x92F094u);  // 002D55DA mov eax, [0x0092F094]
        Push(c, c.eax);  // 002D55DF push eax
        Push(c, 0x16u);  // 002D55E0 push 0x16
        CallAt(c, 0x002A84E0, 0x002D55E7);  // 002D55E2 call 0x002A84E0
        c.esp = c.esp + 0x8u;  // 002D55E7 add esp, 0x08
    }
    Push(c, c.ebx);  // 002D55EA push ebx
    Push(c, c.esi);  // 002D55EB push esi
    Push(c, c.edi);  // 002D55EC push edi
    c.edi = R32(c.esp + 0x10u);  // 002D55ED mov edi, [esp+0x10]
    c.esi = 0x9606B8u;  // 002D55F1 mov esi, 0x9606B8
    c.ebx = 0u;  // 002D55F6 xor ebx, ebx
    c.edi = c.edi - c.esi;  // 002D55F8 sub edi, esi
    // 002D55FA lea ebx, [ebx] (filler)
loc_002D5600:
    if (R32(c.esi) != 0x0u) {  // 002D5603 jz 0x002D5616
        c.ecx = c.edi + c.esi * 1;  // 002D5605 lea ecx, [edi+esi*1]
        Push(c, c.ecx);  // 002D5608 push ecx
        Push(c, c.esi);  // 002D5609 push esi
        CallAt(c, 0x0011D820, 0x002D560F);  // 002D560A call 0x0011D820
        c.esp = c.esp + 0x8u;  // 002D560F add esp, 0x08
        if ((c.eax & 0xFF) != 0) goto loc_002D5636;  // 002D5614 jnz 0x002D5636
    }
    c.edx = c.edi + c.esi * 1;  // 002D5616 lea edx, [edi+esi*1]
    Push(c, c.edx);  // 002D5619 push edx
    c.ecx = c.esi;  // 002D561A mov ecx, esi
    CallAt(c, 0x0011D600, 0x002D5621);  // 002D561C call 0x0011D600
    c.edx = R32(0x93F7F8u);  // 002D5621 mov edx, [0x0093F7F8]
    if (c.edx == 0) goto loc_002D5636;  // 002D5629 jz 0x002D5636
    Push(c, c.ebx);  // 002D562B push ebx
    Push(c, 0x15u);  // 002D562C push 0x15
    CallAt(c, 0x002A84E0, 0x002D5633);  // 002D562E call 0x002A84E0
    c.esp = c.esp + 0x8u;  // 002D5633 add esp, 0x08
loc_002D5636:
    c.esi = c.esi + 0x4u;  // 002D5636 add esi, 0x04
    c.ebx = c.ebx + 1u;  // 002D5639 inc ebx
    if (int32_t(c.esi) < int32_t(0x9616B8u)) goto loc_002D5600;  // 002D5640 jl 0x002D5600
    c.edi = Pop(c);  // 002D5642 pop edi
    c.esi = Pop(c);  // 002D5643 pop esi
    c.ebx = Pop(c);  // 002D5644 pop ebx
    goto loc_002CCE00;  // 002D5645 jmp 0x002CCE00
}

// CL_InitRenderer (002D5650)
// CL_InitRenderer: the renderer started (the import at 0x009284ec on 0x0092beb8) and its two fonts registered
// (0x0023ec30 with the name in edx) into 0x0092bf58 and 0x0092bf5c; 0x0092e848 set
void CL_InitRenderer(X86Context& c) {
    Push(c, 0x92BEB8u);  // 002D5650 push 0x92BEB8
    CallAt(c, R32(0x9284ECu), 0x002D565B);  // 002D5655 call [0x009284EC]
    c.esp = c.esp + 0x4u;  // 002D565B add esp, 0x04
    c.edx = 0x834470u;  // 002D565E mov edx, 0x834470
    CallAt(c, 0x0023EC30, 0x002D5668);  // 002D5663 call 0x0023EC30
    c.edx = 0x834468u;  // 002D5668 mov edx, 0x834468
    W32(0x92BF58u, c.eax);  // 002D566D mov [0x0092BF58], eax
    CallAt(c, 0x0023EC30, 0x002D5677);  // 002D5672 call 0x0023EC30
    W32(0x92BF5Cu, c.eax);  // 002D5677 mov [0x0092BF5C], eax
    W32(0x92E848u, 0x1u);  // 002D567C mov dword ptr [0x0092E848], 0x01
    return Ret(c);  // 002D5686 ret
}

// CL_PacketEvent (002D5690)
// CL_PacketEvent: a packet from an address (five words by value) with its message: the last packet time
// (0x92f5f0) set from the real time (0x92be98); not connected (0x92bdf0) it is dropped. From another address than
// the server's (the netchan's remote address 0x933610; NET_CompareAdr 0x2aa260, eax and edx the two) it is named
// (NET_AdrToString 0x2aa2f0, the address by value) and dropped; one the netchan (0x933608, Netchan_Process with the
// message in ebx) accepts gives the server message sequence (0x9315fc, the message data's first word), the packet
// time again and is parsed (CL_ParseServerMessage, eax)
void CL_PacketEvent(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x92BE98u);  // 002D5690 mov eax, [0x0092BE98]
    c.esp = c.esp - 0x28u;  // 002D5695 sub esp, 0x28
    Push(c, c.ebx);  // 002D5698 push ebx
    Push(c, c.ebp);  // 002D5699 push ebp
    W32(0x92F5F0u, c.eax);  // 002D569A mov [0x0092F5F0], eax
    c.eax = R32(0x92BDF0u);  // 002D569F mov eax, [0x0092BDF0]
    ua = c.eax;
    Push(c, c.esi);  // 002D56A6 push esi
    Push(c, c.edi);  // 002D56A7 push edi
    if (ua == 0) goto loc_002D576F;  // 002D56A8 jz 0x002D576F
    c.edx = R32(0x933614u);  // 002D56AE mov edx, [0x00933614]
    c.eax = R32(0x933618u);  // 002D56B4 mov eax, [0x00933618]
    c.ecx = R32(0x933610u);  // 002D56B9 mov ecx, [0x00933610]
    c.esi = R32(c.esp + 0x3Cu);  // 002D56BF mov esi, [esp+0x3C]
    c.edi = R32(c.esp + 0x40u);  // 002D56C3 mov edi, [esp+0x40]
    c.ebp = R32(c.esp + 0x44u);  // 002D56C7 mov ebp, [esp+0x44]
    c.ebx = R32(c.esp + 0x48u);  // 002D56CB mov ebx, [esp+0x48]
    W32(c.esp + 0x14u, c.edx);  // 002D56CF mov [esp+0x14], edx
    c.edx = R32(0x933620u);  // 002D56D3 mov edx, [0x00933620]
    W32(c.esp + 0x18u, c.eax);  // 002D56D9 mov [esp+0x18], eax
    c.eax = R32(c.esp + 0x4Cu);  // 002D56DD mov eax, [esp+0x4C]
    W32(c.esp + 0x10u, c.ecx);  // 002D56E1 mov [esp+0x10], ecx
    c.ecx = R32(0x93361Cu);  // 002D56E5 mov ecx, [0x0093361C]
    W32(c.esp + 0x20u, c.edx);  // 002D56EB mov [esp+0x20], edx
    W32(c.esp + 0x34u, c.eax);  // 002D56EF mov [esp+0x34], eax
    c.edx = c.esp + 0x10u;  // 002D56F3 lea edx, [esp+0x10]
    c.eax = c.esp + 0x24u;  // 002D56F7 lea eax, [esp+0x24]
    W32(c.esp + 0x1Cu, c.ecx);  // 002D56FB mov [esp+0x1C], ecx
    W32(c.esp + 0x24u, c.esi);  // 002D56FF mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.edi);  // 002D5703 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.ebp);  // 002D5707 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebx);  // 002D570B mov [esp+0x30], ebx
    CallAt(c, 0x002AA260, 0x002D5714);  // 002D570F call 0x002AA260
    if (c.eax != 0) {  // 002D5716 jz 0x002D573F
        c.edx = R32(c.esp + 0x4Cu);  // 002D5718 mov edx, [esp+0x4C]
        c.esp = c.esp - 0x14u;  // 002D571C sub esp, 0x14
        c.ecx = c.esp;  // 002D571F mov ecx, esp
        W32(c.ecx, c.esi);  // 002D5721 mov [ecx], esi
        W32(c.ecx + 0x4u, c.edi);  // 002D5723 mov [ecx+0x04], edi
        W32(c.ecx + 0x8u, c.ebp);  // 002D5726 mov [ecx+0x08], ebp
        W32(c.ecx + 0xCu, c.ebx);  // 002D5729 mov [ecx+0x0C], ebx
        W32(c.ecx + 0x10u, c.edx);  // 002D572C mov [ecx+0x10], edx
        CallAt(c, 0x002AA2F0, 0x002D5734);  // 002D572F call 0x002AA2F0
        c.esp = c.esp + 0x14u;  // 002D5734 add esp, 0x14
        c.edi = Pop(c);  // 002D5737 pop edi
        c.esi = Pop(c);  // 002D5738 pop esi
        c.ebp = Pop(c);  // 002D5739 pop ebp
        c.ebx = Pop(c);  // 002D573A pop ebx
        c.esp = c.esp + 0x28u;  // 002D573B add esp, 0x28
        return Ret(c);  // 002D573E ret
    }
    c.ebx = R32(c.esp + 0x50u);  // 002D573F mov ebx, [esp+0x50]
    c.eax = 0x933608u;  // 002D5743 mov eax, 0x933608
    CallAt(c, 0x002B13B0, 0x002D574D);  // 002D5748 call 0x002B13B0
    if (c.eax == 0) goto loc_002D576F;  // 002D574F jz 0x002D576F
    c.eax = R32(c.ebx + 0x4u);  // 002D5751 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax);  // 002D5754 mov ecx, [eax]
    c.edx = R32(0x92BE98u);  // 002D5756 mov edx, [0x0092BE98]
    c.eax = c.ebx;  // 002D575C mov eax, ebx
    W32(0x9315FCu, c.ecx);  // 002D575E mov [0x009315FC], ecx
    W32(0x92F5F0u, c.edx);  // 002D5764 mov [0x0092F5F0], edx
    CallAt(c, 0x002D54C0, 0x002D576F);  // 002D576A call 0x002D54C0
loc_002D576F:
    c.edi = Pop(c);  // 002D576F pop edi
    c.esi = Pop(c);  // 002D5770 pop esi
    c.ebp = Pop(c);  // 002D5771 pop ebp
    c.ebx = Pop(c);  // 002D5772 pop ebx
    c.esp = c.esp + 0x28u;  // 002D5773 add esp, 0x28
    return Ret(c);  // 002D5776 ret
}

// Key_ClearStates (002D57C0)
// every key's down state (0x934258, 8 bytes a key) cleared and the down count (0x92eff0) counted back to 0; a held key
// bound to a "+command" (except ` and ~, and escape while the console is open: 0x9617a8 and 0x92bdf4 bit 0) gets its
// "-command key 0" (Com_sprintf "-%s %i %i\n" into a 0x400 buffer, esi size, edi buffer) added to the command buffer
void Key_ClearStates(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x400u;  // 002D57C0 sub esp, 0x400
    Push(c, c.ebx);  // 002D57C6 push ebx
    Push(c, c.ebp);  // 002D57C7 push ebp
    c.ebp = 0u;  // 002D57C8 xor ebp, ebp
    Push(c, c.esi);  // 002D57CA push esi
    Push(c, c.edi);  // 002D57CB push edi
    W32(0x92EFF0u, c.ebp);  // 002D57CC mov [0x0092EFF0], ebp
    c.ebx = 0u;  // 002D57D2 xor ebx, ebx
loc_002D57D4:
    if ((uint32_t(R8(c.ebx * 8 + 0x934258u)) & 0x3u) == 0) goto loc_002D5849;  // 002D57DC jz 0x002D5849
    c.eax = R32(0x92EFF0u);  // 002D57DE mov eax, [0x0092EFF0]
    c.eax = c.eax - 1u;  // 002D57E3 dec eax
    ua = c.eax;
    W32(c.ebx * 8 + 0x934258u, c.ebp);  // 002D57E4 mov [ebx*8+0x934258], ebp
    W32(0x92EFF0u, c.eax);  // 002D57EB mov [0x0092EFF0], eax
    if (int32_t(ua) < 0) {  // 002D57F0 jns 0x002D57F8
        W32(0x92EFF0u, c.ebp);  // 002D57F2 mov [0x0092EFF0], ebp
    }
    if (c.ebx == 0x60u) goto loc_002D5849;  // 002D57FB jz 0x002D5849
    if (c.ebx == 0x7Eu) goto loc_002D5849;  // 002D5800 jz 0x002D5849
    if (R32(0x9617A8u) == c.ebp) goto loc_002D5818;  // 002D5808 jz 0x002D5818
    if ((uint32_t(R8(0x92BDF4u)) & 0x1u) == 0) goto loc_002D5818;  // 002D5811 jz 0x002D5818
    if (c.ebx == 0x1Bu) goto loc_002D5849;  // 002D5816 jz 0x002D5849
loc_002D5818:
    c.eax = R32(c.ebx * 8 + 0x93425Cu);  // 002D5818 mov eax, [ebx*8+0x93425C]
    if (c.eax == c.ebp) goto loc_002D5849;  // 002D5821 jz 0x002D5849
    if (uint32_t(R8(c.eax)) != 0x2Bu) goto loc_002D5849;  // 002D5826 jnz 0x002D5849
    Push(c, c.ebp);  // 002D5828 push ebp
    Push(c, c.ebx);  // 002D5829 push ebx
    c.eax = c.eax + 1u;  // 002D582A inc eax
    Push(c, c.eax);  // 002D582B push eax
    Push(c, 0x8344E8u);  // 002D582C push 0x8344E8
    c.esi = 0x400u;  // 002D5831 mov esi, 0x400
    c.edi = c.esp + 0x20u;  // 002D5836 lea edi, [esp+0x20]
    CallAt(c, 0x002A9460, 0x002D583F);  // 002D583A call 0x002A9460
    c.esp = c.esp + 0x10u;  // 002D583F add esp, 0x10
    c.eax = c.edi;  // 002D5842 mov eax, edi
    CallAt(c, 0x002AABB0, 0x002D5849);  // 002D5844 call 0x002AABB0
loc_002D5849:
    W32(c.ebx * 8 + 0x934258u, c.ebp);  // 002D5849 mov [ebx*8+0x934258], ebp
    c.ebx = c.ebx + 1u;  // 002D5850 inc ebx
    if (int32_t(c.ebx) < int32_t(0x100u)) goto loc_002D57D4;  // 002D5857 jl 0x002D57D4
    c.edi = Pop(c);  // 002D585D pop edi
    c.esi = Pop(c);  // 002D585E pop esi
    c.ebp = Pop(c);  // 002D585F pop ebp
    c.ebx = Pop(c);  // 002D5860 pop ebx
    c.esp = c.esp + 0x400u;  // 002D5861 add esp, 0x400
    return Ret(c);  // 002D5867 ret
}

// Key_GetKeyNameForCommand (00319B40)
// the keys bound to "+activate", "toggle cl_run" and "+speed" named (Key_KeynumToString, translated, 7 characters)
// into the menu's (ebx) three empty name strings (+0x48, +0x4c, +0x50), the first key found for each; +0x54 set to 1
void Key_GetKeyNameForCommand(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00319B40 push ebp
    Push(c, c.esi);  // 00319B41 push esi
    Push(c, c.edi);  // 00319B42 push edi
    c.ebp = 0u;  // 00319B43 xor ebp, ebp
loc_00319B45:
    ua = c.ebp; ub = 0xFFFFFFFFu;
    c.esi = 0x82DFEBu;  // 00319B48 mov esi, 0x82DFEB
    if (ua != ub) {  // 00319B4D jz 0x00319B56
        c.esi = R32(c.ebp * 8 + 0x93425Cu);  // 00319B4F mov esi, [ebp*8+0x93425C]
    }
    c.eax = R32(c.ebx + 0x48u);  // 00319B56 mov eax, [ebx+0x48]
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00319B8A;  // 00319B5C jnz 0x00319B8A
    if (c.esi == 0) goto loc_00319B8A;  // 00319B60 jz 0x00319B8A
    Push(c, 0x1869Fu);  // 00319B62 push 0x1869F
    Push(c, 0x82DFC0u);  // 00319B67 push 0x82DFC0
    Push(c, c.esi);  // 00319B6C push esi
    CallAt(c, 0x000441C0, 0x00319B72);  // 00319B6D call 0x000441C0
    c.esp = c.esp + 0xCu;  // 00319B72 add esp, 0x0C
    if (c.eax != 0) goto loc_00319B8A;  // 00319B77 jnz 0x00319B8A
    c.edi = 0x1u;  // 00319B79 mov edi, 0x01
    c.eax = c.ebp;  // 00319B7E mov eax, ebp
    CallAt(c, 0x002AB980, 0x00319B85);  // 00319B80 call 0x002AB980
    c.esi = R32(c.ebx + 0x48u);  // 00319B85 mov esi, [ebx+0x48]
    goto loc_00319BF0;  // 00319B88 jmp 0x00319BF0
loc_00319B8A:
    c.ecx = R32(c.ebx + 0x4Cu);  // 00319B8A mov ecx, [ebx+0x4C]
    if (uint32_t(R8(c.ecx)) != 0x0u) goto loc_00319BBE;  // 00319B90 jnz 0x00319BBE
    if (c.esi == 0) goto loc_00319BBE;  // 00319B94 jz 0x00319BBE
    Push(c, 0x1869Fu);  // 00319B96 push 0x1869F
    Push(c, 0x82DFB0u);  // 00319B9B push 0x82DFB0
    Push(c, c.esi);  // 00319BA0 push esi
    CallAt(c, 0x000441C0, 0x00319BA6);  // 00319BA1 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 00319BA6 add esp, 0x0C
    if (c.eax != 0) goto loc_00319BBE;  // 00319BAB jnz 0x00319BBE
    c.edi = 0x1u;  // 00319BAD mov edi, 0x01
    c.eax = c.ebp;  // 00319BB2 mov eax, ebp
    CallAt(c, 0x002AB980, 0x00319BB9);  // 00319BB4 call 0x002AB980
    c.esi = R32(c.ebx + 0x4Cu);  // 00319BB9 mov esi, [ebx+0x4C]
    goto loc_00319BF0;  // 00319BBC jmp 0x00319BF0
loc_00319BBE:
    c.edx = R32(c.ebx + 0x50u);  // 00319BBE mov edx, [ebx+0x50]
    if (uint32_t(R8(c.edx)) != 0x0u) goto loc_00319C00;  // 00319BC4 jnz 0x00319C00
    if (c.esi == 0) goto loc_00319C00;  // 00319BC8 jz 0x00319C00
    Push(c, 0x1869Fu);  // 00319BCA push 0x1869F
    Push(c, 0x82DFA8u);  // 00319BCF push 0x82DFA8
    Push(c, c.esi);  // 00319BD4 push esi
    CallAt(c, 0x000441C0, 0x00319BDA);  // 00319BD5 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 00319BDA add esp, 0x0C
    if (c.eax != 0) goto loc_00319C00;  // 00319BDF jnz 0x00319C00
    c.edi = 0x1u;  // 00319BE1 mov edi, 0x01
    c.eax = c.ebp;  // 00319BE6 mov eax, ebp
    CallAt(c, 0x002AB980, 0x00319BED);  // 00319BE8 call 0x002AB980
    c.esi = R32(c.ebx + 0x50u);  // 00319BED mov esi, [ebx+0x50]
loc_00319BF0:
    Push(c, 0x7u);  // 00319BF0 push 0x07
    Push(c, c.eax);  // 00319BF2 push eax
    Push(c, c.esi);  // 00319BF3 push esi
    CallAt(c, 0x001EED80, 0x00319BF9);  // 00319BF4 call 0x001EED80
    c.esp = c.esp + 0xCu;  // 00319BF9 add esp, 0x0C
    W8(c.esi + 0x7u, uint8_t(0x0u));  // 00319BFC mov byte ptr [esi+0x07], 0x00
loc_00319C00:
    c.ebp = c.ebp + 1u;  // 00319C00 inc ebp
    if (int32_t(c.ebp) < int32_t(0x100u)) goto loc_00319B45;  // 00319C07 jl 0x00319B45
    c.edi = Pop(c);  // 00319C0D pop edi
    c.esi = Pop(c);  // 00319C0E pop esi
    W8(c.ebx + 0x54u, uint8_t(0x1u));  // 00319C0F mov byte ptr [ebx+0x54], 0x01
    c.ebp = Pop(c);  // 00319C13 pop ebp
    return Ret(c);  // 00319C14 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00055E70) { decomp::exact::IN_PadUpdate(ctx); }
DECOMP_FUNC(00292E60) { decomp::exact::SCR_DrawLoadingIcon(ctx); }
DECOMP_FUNC(002BB7C0) { decomp::exact::CL_RefGetFont(ctx); }
DECOMP_FUNC(002BE180) { decomp::exact::IN_InitCvars(ctx); }
DECOMP_FUNC(002D54C0) { decomp::exact::CL_ParseServerMessage(ctx); }
DECOMP_FUNC(002D55D0) { decomp::exact::CL_RefreshConfigstrings(ctx); }
DECOMP_FUNC(002D5650) { decomp::exact::CL_InitRenderer(ctx); }
DECOMP_FUNC(002D5690) { decomp::exact::CL_PacketEvent(ctx); }
DECOMP_FUNC(002D57C0) { decomp::exact::Key_ClearStates(ctx); }
DECOMP_FUNC(00319B40) { decomp::exact::Key_GetKeyNameForCommand(ctx); }
