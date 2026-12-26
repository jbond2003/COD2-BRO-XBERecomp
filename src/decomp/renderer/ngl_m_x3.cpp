// renderer/ngl: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_00047160 (00047160): not in the symbol list
void Func_00047160(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 00047163 push esi
    Push(c, c.edi);  // 00047164 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0004718B;  // 00047165 jnl 0x0004718B
    c.esi = 0x1u;  // 00047167 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0004716C shl esi, cl
loc_0004716E:
    c.edi = R32(0x3F8320u);  // 0004716E mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 00047174 or edi, esi
    c.ecx = c.ecx << 5u;  // 00047176 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 00047179 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 0004717F add ecx, eax
    c.edi = Pop(c);  // 00047181 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 00047182 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 00047189 pop esi
    return Ret(c);  // 0004718A ret
loc_0004718B:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 0004718E jnl 0x00047199
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 00047190 mov esi, [eax*4+0x8314F8]
        goto loc_0004716E;  // 00047197 jmp 0x0004716E
    }
    if (c.eax == 0x1Cu) {  // 0004719C jnz 0x000471A8
        Push(c, c.edx);  // 0004719E push edx
        Push(c, c.ecx);  // 0004719F push ecx
        CallAt(c, 0x003E8A20, 0x000471A5);  // 000471A0 call 0x003E8A20
        c.edi = Pop(c);  // 000471A5 pop edi
        c.esi = Pop(c);  // 000471A6 pop esi
        return Ret(c);  // 000471A7 ret
    }
    if (c.eax == 0x1Du) {  // 000471AB jnz 0x000471B7
        Push(c, c.edx);  // 000471AD push edx
        Push(c, c.ecx);  // 000471AE push ecx
        CallAt(c, 0x003E8BA0, 0x000471B4);  // 000471AF call 0x003E8BA0
        c.edi = Pop(c);  // 000471B4 pop edi
        c.esi = Pop(c);  // 000471B5 pop esi
        return Ret(c);  // 000471B6 ret
    }
    if (c.eax == 0x1Eu) {  // 000471BA jnz 0x000471C6
        Push(c, c.edx);  // 000471BC push edx
        Push(c, c.ecx);  // 000471BD push ecx
        CallAt(c, 0x003E8BF0, 0x000471C3);  // 000471BE call 0x003E8BF0
        c.edi = Pop(c);  // 000471C3 pop edi
        c.esi = Pop(c);  // 000471C4 pop esi
        return Ret(c);  // 000471C5 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 000471C9 jnle 0x000471D3
        Push(c, c.edx);  // 000471CB push edx
        Push(c, c.eax);  // 000471CC push eax
        Push(c, c.ecx);  // 000471CD push ecx
        CallAt(c, 0x003E8B30, 0x000471D3);  // 000471CE call 0x003E8B30
    }
    c.edi = Pop(c);  // 000471D3 pop edi
    c.esi = Pop(c);  // 000471D4 pop esi
    return Ret(c);  // 000471D5 ret
}

// Func_000471E0 (000471E0): not in the symbol list
void Func_000471E0(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 000471E0 add ecx, 0x60
    if (c.eax == 0x1u) {  // 000471E6 jnz 0x000471ED
        return Jump(c, 0x003E7440);  // 000471E8 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 000471ED shl eax, 0x02
    Push(c, c.eax);  // 000471F0 push eax
    CallAt(c, 0x003E7490, 0x000471F6);  // 000471F1 call 0x003E7490
    return Ret(c);  // 000471F6 ret
}

// Func_00049AB0 (00049AB0): not in the symbol list
void Func_00049AB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 00049AB3 push esi
    Push(c, c.edi);  // 00049AB4 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00049ADB;  // 00049AB5 jnl 0x00049ADB
    c.esi = 0x1u;  // 00049AB7 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 00049ABC shl esi, cl
loc_00049ABE:
    c.edi = R32(0x3F8320u);  // 00049ABE mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 00049AC4 or edi, esi
    c.ecx = c.ecx << 5u;  // 00049AC6 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 00049AC9 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 00049ACF add ecx, eax
    c.edi = Pop(c);  // 00049AD1 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 00049AD2 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 00049AD9 pop esi
    return Ret(c);  // 00049ADA ret
loc_00049ADB:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 00049ADE jnl 0x00049AE9
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 00049AE0 mov esi, [eax*4+0x8314F8]
        goto loc_00049ABE;  // 00049AE7 jmp 0x00049ABE
    }
    if (c.eax == 0x1Cu) {  // 00049AEC jnz 0x00049AF8
        Push(c, c.edx);  // 00049AEE push edx
        Push(c, c.ecx);  // 00049AEF push ecx
        CallAt(c, 0x003E8A20, 0x00049AF5);  // 00049AF0 call 0x003E8A20
        c.edi = Pop(c);  // 00049AF5 pop edi
        c.esi = Pop(c);  // 00049AF6 pop esi
        return Ret(c);  // 00049AF7 ret
    }
    if (c.eax == 0x1Du) {  // 00049AFB jnz 0x00049B07
        Push(c, c.edx);  // 00049AFD push edx
        Push(c, c.ecx);  // 00049AFE push ecx
        CallAt(c, 0x003E8BA0, 0x00049B04);  // 00049AFF call 0x003E8BA0
        c.edi = Pop(c);  // 00049B04 pop edi
        c.esi = Pop(c);  // 00049B05 pop esi
        return Ret(c);  // 00049B06 ret
    }
    if (c.eax == 0x1Eu) {  // 00049B0A jnz 0x00049B16
        Push(c, c.edx);  // 00049B0C push edx
        Push(c, c.ecx);  // 00049B0D push ecx
        CallAt(c, 0x003E8BF0, 0x00049B13);  // 00049B0E call 0x003E8BF0
        c.edi = Pop(c);  // 00049B13 pop edi
        c.esi = Pop(c);  // 00049B14 pop esi
        return Ret(c);  // 00049B15 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 00049B19 jnle 0x00049B23
        Push(c, c.edx);  // 00049B1B push edx
        Push(c, c.eax);  // 00049B1C push eax
        Push(c, c.ecx);  // 00049B1D push ecx
        CallAt(c, 0x003E8B30, 0x00049B23);  // 00049B1E call 0x003E8B30
    }
    c.edi = Pop(c);  // 00049B23 pop edi
    c.esi = Pop(c);  // 00049B24 pop esi
    return Ret(c);  // 00049B25 ret
}

// Func_00049B30 (00049B30): not in the symbol list
void Func_00049B30(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 00049B30 add ecx, 0x60
    if (c.eax == 0x1u) {  // 00049B36 jnz 0x00049B3D
        return Jump(c, 0x003E7440);  // 00049B38 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 00049B3D shl eax, 0x02
    Push(c, c.eax);  // 00049B40 push eax
    CallAt(c, 0x003E7490, 0x00049B46);  // 00049B41 call 0x003E7490
    return Ret(c);  // 00049B46 ret
}

// Func_00054960 (00054960): not in the symbol list
void Func_00054960(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 00054963 push esi
    Push(c, c.edi);  // 00054964 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0005498B;  // 00054965 jnl 0x0005498B
    c.esi = 0x1u;  // 00054967 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0005496C shl esi, cl
loc_0005496E:
    c.edi = R32(0x3F8320u);  // 0005496E mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 00054974 or edi, esi
    c.ecx = c.ecx << 5u;  // 00054976 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 00054979 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 0005497F add ecx, eax
    c.edi = Pop(c);  // 00054981 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 00054982 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 00054989 pop esi
    return Ret(c);  // 0005498A ret
loc_0005498B:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 0005498E jnl 0x00054999
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 00054990 mov esi, [eax*4+0x8314F8]
        goto loc_0005496E;  // 00054997 jmp 0x0005496E
    }
    if (c.eax == 0x1Cu) {  // 0005499C jnz 0x000549A8
        Push(c, c.edx);  // 0005499E push edx
        Push(c, c.ecx);  // 0005499F push ecx
        CallAt(c, 0x003E8A20, 0x000549A5);  // 000549A0 call 0x003E8A20
        c.edi = Pop(c);  // 000549A5 pop edi
        c.esi = Pop(c);  // 000549A6 pop esi
        return Ret(c);  // 000549A7 ret
    }
    if (c.eax == 0x1Du) {  // 000549AB jnz 0x000549B7
        Push(c, c.edx);  // 000549AD push edx
        Push(c, c.ecx);  // 000549AE push ecx
        CallAt(c, 0x003E8BA0, 0x000549B4);  // 000549AF call 0x003E8BA0
        c.edi = Pop(c);  // 000549B4 pop edi
        c.esi = Pop(c);  // 000549B5 pop esi
        return Ret(c);  // 000549B6 ret
    }
    if (c.eax == 0x1Eu) {  // 000549BA jnz 0x000549C6
        Push(c, c.edx);  // 000549BC push edx
        Push(c, c.ecx);  // 000549BD push ecx
        CallAt(c, 0x003E8BF0, 0x000549C3);  // 000549BE call 0x003E8BF0
        c.edi = Pop(c);  // 000549C3 pop edi
        c.esi = Pop(c);  // 000549C4 pop esi
        return Ret(c);  // 000549C5 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 000549C9 jnle 0x000549D3
        Push(c, c.edx);  // 000549CB push edx
        Push(c, c.eax);  // 000549CC push eax
        Push(c, c.ecx);  // 000549CD push ecx
        CallAt(c, 0x003E8B30, 0x000549D3);  // 000549CE call 0x003E8B30
    }
    c.edi = Pop(c);  // 000549D3 pop edi
    c.esi = Pop(c);  // 000549D4 pop esi
    return Ret(c);  // 000549D5 ret
}

// Func_00071230 (00071230): not in the symbol list
void Func_00071230(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 00071233 push esi
    Push(c, c.edi);  // 00071234 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0007125B;  // 00071235 jnl 0x0007125B
    c.esi = 0x1u;  // 00071237 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0007123C shl esi, cl
loc_0007123E:
    c.edi = R32(0x3F8320u);  // 0007123E mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 00071244 or edi, esi
    c.ecx = c.ecx << 5u;  // 00071246 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 00071249 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 0007124F add ecx, eax
    c.edi = Pop(c);  // 00071251 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 00071252 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 00071259 pop esi
    return Ret(c);  // 0007125A ret
loc_0007125B:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 0007125E jnl 0x00071269
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 00071260 mov esi, [eax*4+0x8314F8]
        goto loc_0007123E;  // 00071267 jmp 0x0007123E
    }
    if (c.eax == 0x1Cu) {  // 0007126C jnz 0x00071278
        Push(c, c.edx);  // 0007126E push edx
        Push(c, c.ecx);  // 0007126F push ecx
        CallAt(c, 0x003E8A20, 0x00071275);  // 00071270 call 0x003E8A20
        c.edi = Pop(c);  // 00071275 pop edi
        c.esi = Pop(c);  // 00071276 pop esi
        return Ret(c);  // 00071277 ret
    }
    if (c.eax == 0x1Du) {  // 0007127B jnz 0x00071287
        Push(c, c.edx);  // 0007127D push edx
        Push(c, c.ecx);  // 0007127E push ecx
        CallAt(c, 0x003E8BA0, 0x00071284);  // 0007127F call 0x003E8BA0
        c.edi = Pop(c);  // 00071284 pop edi
        c.esi = Pop(c);  // 00071285 pop esi
        return Ret(c);  // 00071286 ret
    }
    if (c.eax == 0x1Eu) {  // 0007128A jnz 0x00071296
        Push(c, c.edx);  // 0007128C push edx
        Push(c, c.ecx);  // 0007128D push ecx
        CallAt(c, 0x003E8BF0, 0x00071293);  // 0007128E call 0x003E8BF0
        c.edi = Pop(c);  // 00071293 pop edi
        c.esi = Pop(c);  // 00071294 pop esi
        return Ret(c);  // 00071295 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 00071299 jnle 0x000712A3
        Push(c, c.edx);  // 0007129B push edx
        Push(c, c.eax);  // 0007129C push eax
        Push(c, c.ecx);  // 0007129D push ecx
        CallAt(c, 0x003E8B30, 0x000712A3);  // 0007129E call 0x003E8B30
    }
    c.edi = Pop(c);  // 000712A3 pop edi
    c.esi = Pop(c);  // 000712A4 pop esi
    return Ret(c);  // 000712A5 ret
}

// Func_00072D10 (00072D10): not in the symbol list
void Func_00072D10(X86Context& c) {
    CallAt(c, 0x00072B10, 0x00072D15);  // 00072D10 call 0x00072B10
    c.eax = R32(0x902E64u);  // 00072D15 mov eax, [0x00902E64]
    c.ecx = R32(0x90259Cu);  // 00072D1A mov ecx, [0x0090259C]
    c.edx = R32(c.ecx + 0x2F8u);  // 00072D20 mov edx, [ecx+0x2F8]
    Push(c, 0x2u);  // 00072D26 push 0x02
    Push(c, 0x2u);  // 00072D28 push 0x02
    Push(c, 0x8A3030u);  // 00072D2A push 0x8A3030
    Push(c, 0x4u);  // 00072D2F push 0x04
    Push(c, c.eax);  // 00072D31 push eax
    Push(c, c.edx);  // 00072D32 push edx
    CallAt(c, 0x00071570, 0x00072D38);  // 00072D33 call 0x00071570
    c.eax = R32(0x902E68u);  // 00072D38 mov eax, [0x00902E68]
    c.ecx = R32(0x902E64u);  // 00072D3D mov ecx, [0x00902E64]
    Push(c, 0x2u);  // 00072D43 push 0x02
    Push(c, 0x2u);  // 00072D45 push 0x02
    Push(c, 0x8A3090u);  // 00072D47 push 0x8A3090
    Push(c, 0x3u);  // 00072D4C push 0x03
    Push(c, c.eax);  // 00072D4E push eax
    Push(c, c.ecx);  // 00072D4F push ecx
    CallAt(c, 0x00071570, 0x00072D55);  // 00072D50 call 0x00071570
    c.edx = R32(0x902E64u);  // 00072D55 mov edx, [0x00902E64]
    c.eax = R32(0x902E68u);  // 00072D5B mov eax, [0x00902E68]
    Push(c, 0x2u);  // 00072D60 push 0x02
    Push(c, 0x2u);  // 00072D62 push 0x02
    Push(c, 0x8A3060u);  // 00072D64 push 0x8A3060
    Push(c, 0x3u);  // 00072D69 push 0x03
    Push(c, c.edx);  // 00072D6B push edx
    Push(c, c.eax);  // 00072D6C push eax
    CallAt(c, 0x00071570, 0x00072D72);  // 00072D6D call 0x00071570
    SetLow8(c.eax, uint32_t(R8(0x902F64u)));  // 00072D72 mov al, byte ptr [0x00902F64]
    c.esp = c.esp + 0x48u;  // 00072D77 add esp, 0x48
    if ((c.eax & 0xFF) != 0x1u) {  // 00072D7C jz 0x00072D9E
        c.edx = 0x1u;  // 00072D7E mov edx, 0x01
        c.ecx = 0x40304u;  // 00072D83 mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x00072D8D);  // 00072D88 call 0x003E89F0
        W32(0x3F8414u, 0x1u);  // 00072D8D mov dword ptr [0x003F8414], 0x01
        W8(0x902F64u, uint8_t(0x1u));  // 00072D97 mov byte ptr [0x00902F64], 0x01
    }
    c.eax = R32(0x902F78u);  // 00072D9E mov eax, [0x00902F78]
    Push(c, c.esi);  // 00072DA3 push esi
    c.esi = 0x800Bu;  // 00072DA4 mov esi, 0x800B
    if (c.eax != c.esi) {  // 00072DAB jz 0x00072DC5
        c.edx = c.esi;  // 00072DAD mov edx, esi
        c.ecx = 0x40350u;  // 00072DAF mov ecx, 0x40350
        CallAt(c, 0x003E89F0, 0x00072DB9);  // 00072DB4 call 0x003E89F0
        W32(0x3F8450u, c.esi);  // 00072DB9 mov [0x003F8450], esi
        W32(0x902F78u, c.esi);  // 00072DBF mov [0x00902F78], esi
    }
    c.eax = R32(0x902F68u);  // 00072DC5 mov eax, [0x00902F68]
    c.esi = 0x300u;  // 00072DCA mov esi, 0x300
    if (c.eax != c.esi) {  // 00072DD1 jz 0x00072DEB
        c.edx = c.esi;  // 00072DD3 mov edx, esi
        c.ecx = 0x40344u;  // 00072DD5 mov ecx, 0x40344
        CallAt(c, 0x003E89F0, 0x00072DDF);  // 00072DDA call 0x003E89F0
        W32(0x3F8420u, c.esi);  // 00072DDF mov [0x003F8420], esi
        W32(0x902F68u, c.esi);  // 00072DE5 mov [0x00902F68], esi
    }
    c.eax = R32(0x902F6Cu);  // 00072DEB mov eax, [0x00902F6C]
    c.esi = 0x306u;  // 00072DF0 mov esi, 0x306
    if (c.eax != c.esi) {  // 00072DF7 jz 0x00072E11
        c.edx = c.esi;  // 00072DF9 mov edx, esi
        c.ecx = 0x40348u;  // 00072DFB mov ecx, 0x40348
        CallAt(c, 0x003E89F0, 0x00072E05);  // 00072E00 call 0x003E89F0
        W32(0x3F8424u, c.esi);  // 00072E05 mov [0x003F8424], esi
        W32(0x902F6Cu, c.esi);  // 00072E0B mov [0x00902F6C], esi
    }
    c.ecx = R32(0x90259Cu);  // 00072E11 mov ecx, [0x0090259C]
    c.edx = R32(c.ecx + 0x2F8u);  // 00072E17 mov edx, [ecx+0x2F8]
    c.eax = R32(0x902E64u);  // 00072E1D mov eax, [0x00902E64]
    Push(c, c.edx);  // 00072E22 push edx
    Push(c, c.eax);  // 00072E23 push eax
    CallAt(c, 0x000712B0, 0x00072E29);  // 00072E24 call 0x000712B0
    c.eax = c.eax | 0xFFFFFFFFu;  // 00072E29 or eax, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00072E2C add esp, 0x08
    W32(0x902FF0u, 0x9u);  // 00072E2F mov dword ptr [0x00902FF0], 0x09
    W32(0x902FF4u, c.eax);  // 00072E39 mov [0x00902FF4], eax
    W32(0x902FF8u, c.eax);  // 00072E3E mov [0x00902FF8], eax
    c.esi = Pop(c);  // 00072E43 pop esi
    return Ret(c);  // 00072E44 ret
}

// Func_00073AF0 (00073AF0): not in the symbol list
void Func_00073AF0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x902EECu);  // 00073AF0 mov eax, [0x00902EEC]
    c.eax = c.eax & 0x1u;  // 00073AF5 and eax, 0x01
    Push(c, c.esi);  // 00073AF8 push esi
    c.esi = R32(c.eax * 4 + 0x8A312Cu);  // 00073AF9 mov esi, [eax*4+0x8A312C]
    if (R32(0x902FACu) != c.esi) {  // 00073B06 jz 0x00073B14
        Push(c, c.esi);  // 00073B08 push esi
        CallAt(c, 0x003E80F0, 0x00073B0E);  // 00073B09 call 0x003E80F0
        W32(0x902FACu, c.esi);  // 00073B0E mov [0x00902FAC], esi
    }
    SetLow8(c.eax, uint32_t(R8(0x902F58u)));  // 00073B14 mov al, byte ptr [0x00902F58]
    if ((c.eax & 0xFF) != 0) {  // 00073B1B jz 0x00073B3A
        c.edx = 0u;  // 00073B1D xor edx, edx
        c.ecx = 0x40300u;  // 00073B1F mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x00073B29);  // 00073B24 call 0x003E89F0
        W32(0x3F8418u, 0x0u);  // 00073B29 mov dword ptr [0x003F8418], 0x00
        W8(0x902F58u, uint8_t(0x0u));  // 00073B33 mov byte ptr [0x00902F58], 0x00
    }
    if (uint32_t(R8(0x902F64u)) != 0x1u) {  // 00073B41 jz 0x00073B63
        c.edx = 0x1u;  // 00073B43 mov edx, 0x01
        c.ecx = 0x40304u;  // 00073B48 mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x00073B52);  // 00073B4D call 0x003E89F0
        W32(0x3F8414u, 0x1u);  // 00073B52 mov dword ptr [0x003F8414], 0x01
        W8(0x902F64u, uint8_t(0x1u));  // 00073B5C mov byte ptr [0x00902F64], 0x01
    }
    c.eax = R32(0x902F78u);  // 00073B63 mov eax, [0x00902F78]
    c.esi = 0x8006u;  // 00073B68 mov esi, 0x8006
    if (c.eax != c.esi) {  // 00073B6F jz 0x00073B89
        c.edx = c.esi;  // 00073B71 mov edx, esi
        c.ecx = 0x40350u;  // 00073B73 mov ecx, 0x40350
        CallAt(c, 0x003E89F0, 0x00073B7D);  // 00073B78 call 0x003E89F0
        W32(0x3F8450u, c.esi);  // 00073B7D mov [0x003F8450], esi
        W32(0x902F78u, c.esi);  // 00073B83 mov [0x00902F78], esi
    }
    c.ecx = R32(0x902EECu);  // 00073B89 mov ecx, [0x00902EEC]
    c.eax = R32(0x902F68u);  // 00073B8F mov eax, [0x00902F68]
    c.ecx = c.ecx & 0x7u;  // 00073B94 and ecx, 0x07
    c.esi = R32(c.ecx * 4 + 0x8A310Cu);  // 00073B97 mov esi, [ecx*4+0x8A310C]
    if (c.eax != c.esi) {  // 00073BA0 jz 0x00073BBA
        c.edx = c.esi;  // 00073BA2 mov edx, esi
        c.ecx = 0x40344u;  // 00073BA4 mov ecx, 0x40344
        CallAt(c, 0x003E89F0, 0x00073BAE);  // 00073BA9 call 0x003E89F0
        W32(0x3F8420u, c.esi);  // 00073BAE mov [0x003F8420], esi
        W32(0x902F68u, c.esi);  // 00073BB4 mov [0x00902F68], esi
    }
    c.eax = R32(0x902F6Cu);  // 00073BBA mov eax, [0x00902F6C]
    ua = c.eax;
    c.esi = Pop(c);  // 00073BC1 pop esi
    if (ua != 0) {  // 00073BC2 jz 0x00073BE4
        c.edx = 0u;  // 00073BC4 xor edx, edx
        c.ecx = 0x40348u;  // 00073BC6 mov ecx, 0x40348
        CallAt(c, 0x003E89F0, 0x00073BD0);  // 00073BCB call 0x003E89F0
        W32(0x3F8424u, 0x0u);  // 00073BD0 mov dword ptr [0x003F8424], 0x00
        W32(0x902F6Cu, 0x0u);  // 00073BDA mov dword ptr [0x00902F6C], 0x00
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 00073BE4 or eax, 0xFFFFFFFF
    W32(0x902FF4u, c.eax);  // 00073BE7 mov [0x00902FF4], eax
    W32(0x902FF8u, c.eax);  // 00073BEC mov [0x00902FF8], eax
    c.eax = R32(0x902EECu);  // 00073BF1 mov eax, [0x00902EEC]
    c.eax = c.eax + 1u;  // 00073BF6 inc eax
    ua = (c.eax & 0xFF); ub = 0x7Fu;
    W32(0x902FF0u, 0x9u);  // 00073BF9 mov dword ptr [0x00902FF0], 0x09
    W32(0x902EECu, c.eax);  // 00073C03 mov [0x00902EEC], eax
    if ((ua & ub) != 0) {  // 00073C08 jz 0x00073C14
        CallAt(c, 0x001EFCC0, 0x00073C0F);  // 00073C0A call 0x001EFCC0
        W32(0x902EECu, c.eax);  // 00073C0F mov [0x00902EEC], eax
    }
    return Ret(c);  // 00073C14 ret
}

// Func_00075A98 (00075A98): not in the symbol list
void Func_00075A98(X86Context& c) {
    W8(c.ecx + 0x3F846C3Du, uint8_t(uint32_t(R8(c.ecx + 0x3F846C3Du)) + (c.ecx & 0xFF)));  // 00075A98 add byte ptr [ecx+0x3F846C3D], cl
    W8(c.ebx - 0x38A00038u, uint8_t(uint32_t(R8(c.ebx - 0x38A00038u)) + (c.eax & 0xFF)));  // 00075A9E add byte ptr [ebx-0x38A00038], al
    { uint8_t t = (uint8_t)(((uint8_t)c.eax)); c.eax = (c.eax & 0xFFFFFF00u) | (uint8_t)(((uint8_t)(c.ecx >> 8))); c.ecx = (c.ecx & 0xFFFF00FFu) | ((uint32_t)(uint8_t)(t) << 8); }  // 00075AA4 xchg al, ch
    W8(c.eax, uint8_t(uint32_t(R8(c.eax)) + (c.eax & 0xFF)));  // 00075AA6 add byte ptr [eax], al
    W8(c.ecx, uint8_t(uint32_t(R8(c.ecx)) + (c.ecx & 0xFF)));  // 00075AA8 add byte ptr [ecx], cl
    W8(c.eax, uint8_t(uint32_t(R8(c.eax)) + (c.eax & 0xFF)));  // 00075AAA add byte ptr [eax], al
    W8(c.ecx + 0xEC86u, uint8_t(uint32_t(R8(c.ecx + 0xEC86u)) + (c.ecx & 0xFF)));  // 00075AAC add byte ptr [ecx+0xEC86], cl
    W8(c.ecx + 0xF086u, uint8_t(uint32_t(R8(c.ecx + 0xF086u)) + (c.ecx & 0xFF)));  // 00075AB2 add byte ptr [ecx+0xF086], cl
    W8(c.esi - 0x3Du, uint8_t(uint32_t(R8(c.esi - 0x3Du)) + (c.ebx & 0xFF)));  // 00075AB8 add byte ptr [esi-0x3D], bl
    x86_trap(c, 0x75ABB, "int3");  // 00075ABB int3
}

// Func_00076080 (00076080): not in the symbol list
void Func_00076080(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 00076080 add ecx, 0x60
    if (c.eax == 0x1u) {  // 00076086 jnz 0x0007608D
        return Jump(c, 0x003E7440);  // 00076088 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 0007608D shl eax, 0x02
    Push(c, c.eax);  // 00076090 push eax
    CallAt(c, 0x003E7490, 0x00076096);  // 00076091 call 0x003E7490
    return Ret(c);  // 00076096 ret
}

// Func_000788F0 (000788F0): not in the symbol list
void Func_000788F0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000788F0 mov eax, [esp+0x04]
    c.ecx = c.eax * 4;  // 000788F4 lea ecx, [eax*4]
    Push(c, c.ecx);  // 000788FB push ecx
    Push(c, 0x0u);  // 000788FC push 0x00
    Push(c, 0x8u);  // 000788FE push 0x08
    CallAt(c, 0x003E98C0, 0x00078905);  // 00078900 call 0x003E98C0
    return Ret(c);  // 00078905 ret
}

// Func_00078B10 (00078B10): not in the symbol list
void Func_00078B10(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 00078B13 push esi
    Push(c, c.edi);  // 00078B14 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00078B3B;  // 00078B15 jnl 0x00078B3B
    c.esi = 0x1u;  // 00078B17 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 00078B1C shl esi, cl
loc_00078B1E:
    c.edi = R32(0x3F8320u);  // 00078B1E mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 00078B24 or edi, esi
    c.ecx = c.ecx << 5u;  // 00078B26 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 00078B29 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 00078B2F add ecx, eax
    c.edi = Pop(c);  // 00078B31 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 00078B32 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 00078B39 pop esi
    return Ret(c);  // 00078B3A ret
loc_00078B3B:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 00078B3E jnl 0x00078B49
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 00078B40 mov esi, [eax*4+0x8314F8]
        goto loc_00078B1E;  // 00078B47 jmp 0x00078B1E
    }
    if (c.eax == 0x1Cu) {  // 00078B4C jnz 0x00078B58
        Push(c, c.edx);  // 00078B4E push edx
        Push(c, c.ecx);  // 00078B4F push ecx
        CallAt(c, 0x003E8A20, 0x00078B55);  // 00078B50 call 0x003E8A20
        c.edi = Pop(c);  // 00078B55 pop edi
        c.esi = Pop(c);  // 00078B56 pop esi
        return Ret(c);  // 00078B57 ret
    }
    if (c.eax == 0x1Du) {  // 00078B5B jnz 0x00078B67
        Push(c, c.edx);  // 00078B5D push edx
        Push(c, c.ecx);  // 00078B5E push ecx
        CallAt(c, 0x003E8BA0, 0x00078B64);  // 00078B5F call 0x003E8BA0
        c.edi = Pop(c);  // 00078B64 pop edi
        c.esi = Pop(c);  // 00078B65 pop esi
        return Ret(c);  // 00078B66 ret
    }
    if (c.eax == 0x1Eu) {  // 00078B6A jnz 0x00078B76
        Push(c, c.edx);  // 00078B6C push edx
        Push(c, c.ecx);  // 00078B6D push ecx
        CallAt(c, 0x003E8BF0, 0x00078B73);  // 00078B6E call 0x003E8BF0
        c.edi = Pop(c);  // 00078B73 pop edi
        c.esi = Pop(c);  // 00078B74 pop esi
        return Ret(c);  // 00078B75 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 00078B79 jnle 0x00078B83
        Push(c, c.edx);  // 00078B7B push edx
        Push(c, c.eax);  // 00078B7C push eax
        Push(c, c.ecx);  // 00078B7D push ecx
        CallAt(c, 0x003E8B30, 0x00078B83);  // 00078B7E call 0x003E8B30
    }
    c.edi = Pop(c);  // 00078B83 pop edi
    c.esi = Pop(c);  // 00078B84 pop esi
    return Ret(c);  // 00078B85 ret
}

// Func_00079EE0 (00079EE0): not in the symbol list
void Func_00079EE0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 00079EE3 push esi
    Push(c, c.edi);  // 00079EE4 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00079F0B;  // 00079EE5 jnl 0x00079F0B
    c.esi = 0x1u;  // 00079EE7 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 00079EEC shl esi, cl
loc_00079EEE:
    c.edi = R32(0x3F8320u);  // 00079EEE mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 00079EF4 or edi, esi
    c.ecx = c.ecx << 5u;  // 00079EF6 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 00079EF9 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 00079EFF add ecx, eax
    c.edi = Pop(c);  // 00079F01 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 00079F02 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 00079F09 pop esi
    return Ret(c);  // 00079F0A ret
loc_00079F0B:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 00079F0E jnl 0x00079F19
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 00079F10 mov esi, [eax*4+0x8314F8]
        goto loc_00079EEE;  // 00079F17 jmp 0x00079EEE
    }
    if (c.eax == 0x1Cu) {  // 00079F1C jnz 0x00079F28
        Push(c, c.edx);  // 00079F1E push edx
        Push(c, c.ecx);  // 00079F1F push ecx
        CallAt(c, 0x003E8A20, 0x00079F25);  // 00079F20 call 0x003E8A20
        c.edi = Pop(c);  // 00079F25 pop edi
        c.esi = Pop(c);  // 00079F26 pop esi
        return Ret(c);  // 00079F27 ret
    }
    if (c.eax == 0x1Du) {  // 00079F2B jnz 0x00079F37
        Push(c, c.edx);  // 00079F2D push edx
        Push(c, c.ecx);  // 00079F2E push ecx
        CallAt(c, 0x003E8BA0, 0x00079F34);  // 00079F2F call 0x003E8BA0
        c.edi = Pop(c);  // 00079F34 pop edi
        c.esi = Pop(c);  // 00079F35 pop esi
        return Ret(c);  // 00079F36 ret
    }
    if (c.eax == 0x1Eu) {  // 00079F3A jnz 0x00079F46
        Push(c, c.edx);  // 00079F3C push edx
        Push(c, c.ecx);  // 00079F3D push ecx
        CallAt(c, 0x003E8BF0, 0x00079F43);  // 00079F3E call 0x003E8BF0
        c.edi = Pop(c);  // 00079F43 pop edi
        c.esi = Pop(c);  // 00079F44 pop esi
        return Ret(c);  // 00079F45 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 00079F49 jnle 0x00079F53
        Push(c, c.edx);  // 00079F4B push edx
        Push(c, c.eax);  // 00079F4C push eax
        Push(c, c.ecx);  // 00079F4D push ecx
        CallAt(c, 0x003E8B30, 0x00079F53);  // 00079F4E call 0x003E8B30
    }
    c.edi = Pop(c);  // 00079F53 pop edi
    c.esi = Pop(c);  // 00079F54 pop esi
    return Ret(c);  // 00079F55 ret
}

// Func_0007AD50 (0007AD50): not in the symbol list
void Func_0007AD50(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_0007AD50;
loc_0007AB90:
    Push(c, c.ebx);  // 0007AB90 push ebx
    Push(c, c.ebp);  // 0007AB91 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0007AB92 mov ebp, [esp+0x0C]
    c.ebx = 0u;  // 0007AB96 xor ebx, ebx
    ua = c.ebp; ub = c.ebx;
    Push(c, c.esi);  // 0007AB9A push esi
    c.esi = c.ecx;  // 0007AB9B mov esi, ecx
    if (ua == ub) goto loc_0007ACDA;  // 0007AB9D jz 0x0007ACDA
    if (R32(c.esp + 0x14u) == c.ebx) {  // 0007ABA7 jnz 0x0007ABBC
        c.eax = R32(c.ebp + 0x120u);  // 0007ABA9 mov eax, [ebp+0x120]
        c.eax = c.eax - 1u;  // 0007ABAF dec eax
        ua = c.eax;
        W32(c.ebp + 0x120u, c.eax);  // 0007ABB0 mov [ebp+0x120], eax
        if (ua != 0) goto loc_0007ACDC;  // 0007ABB6 jnz 0x0007ACDC
    }
    c.eax = R32(c.ebp + 0x144u);  // 0007ABBC mov eax, [ebp+0x144]
    c.ecx = R32(0x9028E0u);  // 0007ABC2 mov ecx, [0x009028E0]
    c.eax = c.eax + 1u;  // 0007ABC8 inc eax
    if (int32_t(c.eax) >= int32_t(c.ecx)) {  // 0007ABCB jl 0x0007ABF1
        Push(c, c.ebx);  // 0007ABCD push ebx
        Push(c, c.ebx);  // 0007ABCE push ebx
        Push(c, c.ebx);  // 0007ABCF push ebx
        W32(0x903C88u, c.ebx);  // 0007ABD0 mov [0x00903C88], ebx
        W32(0x903C8Cu, c.ebx);  // 0007ABD6 mov [0x00903C8C], ebx
        W32(0x903C90u, c.ebx);  // 0007ABDC mov [0x00903C90], ebx
        CallAt(c, 0x003E75E0, 0x0007ABE7);  // 0007ABE2 call 0x003E75E0
        CallAt(c, 0x0006A6C0, 0x0007ABEC);  // 0007ABE7 call 0x0006A6C0
        CallAt(c, 0x003E6200, 0x0007ABF1);  // 0007ABEC call 0x003E6200
    }
    if (uint32_t(R8(c.ebp + 0x4u)) != (c.ebx & 0xFF)) {  // 0007ABF4 jz 0x0007ABFE
        c.edx = R32(c.esi);  // 0007ABF6 mov edx, [esi]
        Push(c, c.ebp);  // 0007ABF8 push ebp
        c.ecx = c.esi;  // 0007ABF9 mov ecx, esi
        CallAt(c, R32(c.edx + 0x10u), 0x0007ABFE);  // 0007ABFB call [edx+0x10]
    }
    Push(c, c.edi);  // 0007ABFE push edi
    c.edi = R32(c.ebp + 0x138u);  // 0007ABFF mov edi, [ebp+0x138]
    if (c.edi == c.ebx) goto loc_0007AC7C;  // 0007AC07 jz 0x0007AC7C
    // 0007AC09 lea esp, [esp] (filler)
loc_0007AC10:
    c.eax = R32(c.edi + 0x8u);  // 0007AC10 mov eax, [edi+0x08]
    c.ebp = 0u;  // 0007AC13 xor ebp, ebp
    if (c.eax <= c.ebx) goto loc_0007AC65;  // 0007AC17 jbe 0x0007AC65
    // 0007AC19 lea esp, [esp] (filler)
loc_0007AC20:
    c.eax = R32(c.edi + 0xCu);  // 0007AC20 mov eax, [edi+0x0C]
    c.esi = R32(c.eax + c.ebp * 8 + 0x4u);  // 0007AC23 mov esi, [eax+ebp*8+0x04]
    Push(c, 0x4u);  // 0007AC27 push 0x04
    c.ecx = c.esi + 0x44u;  // 0007AC29 lea ecx, [esi+0x44]
    CallAt(c, 0x000669A0, 0x0007AC31);  // 0007AC2C call 0x000669A0
    if (R32(c.esi + 0x38u) != c.ebx) {  // 0007AC34 jz 0x0007AC5D
        c.ecx = R32(c.esi + 0x34u);  // 0007AC36 mov ecx, [esi+0x34]
        Push(c, c.ecx);  // 0007AC39 push ecx
        CallAt(c, 0x003E8000, 0x0007AC3F);  // 0007AC3A call 0x003E8000
        c.edx = R32(c.esi + 0x34u);  // 0007AC3F mov edx, [esi+0x34]
        Push(c, c.edx);  // 0007AC42 push edx
        CallAt(c, 0x000939B0, 0x0007AC48);  // 0007AC43 call 0x000939B0
        c.eax = R32(c.esi + 0x38u);  // 0007AC48 mov eax, [esi+0x38]
        Push(c, c.eax);  // 0007AC4B push eax
        CallAt(c, 0x000939B0, 0x0007AC51);  // 0007AC4C call 0x000939B0
        c.esp = c.esp + 0x8u;  // 0007AC51 add esp, 0x08
        W32(c.esi + 0x34u, c.ebx);  // 0007AC54 mov [esi+0x34], ebx
        W32(c.esi + 0x38u, c.ebx);  // 0007AC57 mov [esi+0x38], ebx
        W32(c.esi + 0x3Cu, c.ebx);  // 0007AC5A mov [esi+0x3C], ebx
    }
    c.eax = R32(c.edi + 0x8u);  // 0007AC5D mov eax, [edi+0x08]
    c.ebp = c.ebp + 1u;  // 0007AC60 inc ebp
    if (c.ebp < c.eax) goto loc_0007AC20;  // 0007AC63 jb 0x0007AC20
loc_0007AC65:
    c.ecx = R32(0x902A80u);  // 0007AC65 mov ecx, [0x00902A80]
    c.edx = R32(c.ecx);  // 0007AC6B mov edx, [ecx]
    Push(c, c.edi);  // 0007AC6D push edi
    CallAt(c, R32(c.edx + 0x10u), 0x0007AC71);  // 0007AC6E call [edx+0x10]
    c.edi = R32(c.edi + 0x38u);  // 0007AC71 mov edi, [edi+0x38]
    if (c.edi != c.ebx) goto loc_0007AC10;  // 0007AC76 jnz 0x0007AC10
    c.ebp = R32(c.esp + 0x14u);  // 0007AC78 mov ebp, [esp+0x14]
loc_0007AC7C:
    c.esi = R32(c.ebp + 0x13Cu);  // 0007AC7C mov esi, [ebp+0x13C]
    ua = c.esi; ub = c.ebx;
    c.edi = Pop(c);  // 0007AC84 pop edi
    if (ua == ub) goto loc_0007AC9D;  // 0007AC85 jz 0x0007AC9D
loc_0007AC87:
    c.eax = R32(c.esi + 0x4u);  // 0007AC87 mov eax, [esi+0x04]
    if (c.eax != c.ebx) {  // 0007AC8C jz 0x0007AC96
        c.ecx = c.eax;  // 0007AC8E mov ecx, eax
        c.eax = R32(c.ecx);  // 0007AC90 mov eax, [ecx]
        Push(c, c.esi);  // 0007AC92 push esi
        CallAt(c, R32(c.eax + 0x10u), 0x0007AC96);  // 0007AC93 call [eax+0x10]
    }
    c.esi = R32(c.esi + 0xCu);  // 0007AC96 mov esi, [esi+0x0C]
    if (c.esi != c.ebx) goto loc_0007AC87;  // 0007AC9B jnz 0x0007AC87
loc_0007AC9D:
    c.esi = R32(c.ebp + 0x140u);  // 0007AC9D mov esi, [ebp+0x140]
    if (c.esi == c.ebx) goto loc_0007ACBA;  // 0007ACA5 jz 0x0007ACBA
loc_0007ACA7:
    c.ecx = R32(0x902A88u);  // 0007ACA7 mov ecx, [0x00902A88]
    c.edx = R32(c.ecx);  // 0007ACAD mov edx, [ecx]
    Push(c, c.esi);  // 0007ACAF push esi
    CallAt(c, R32(c.edx + 0x10u), 0x0007ACB3);  // 0007ACB0 call [edx+0x10]
    c.esi = R32(c.esi + 0x10u);  // 0007ACB3 mov esi, [esi+0x10]
    if (c.esi != c.ebx) goto loc_0007ACA7;  // 0007ACB8 jnz 0x0007ACA7
loc_0007ACBA:
    if (uint32_t(R8(c.ebp + 0x130u)) == (c.ebx & 0xFF)) {  // 0007ACC0 jnz 0x0007ACD1
        c.eax = c.ebp + 0x124u;  // 0007ACC2 lea eax, [ebp+0x124]
        Push(c, c.eax);  // 0007ACC8 push eax
        CallAt(c, 0x00093B90, 0x0007ACCE);  // 0007ACC9 call 0x00093B90
        c.esp = c.esp + 0x4u;  // 0007ACCE add esp, 0x04
    }
    Push(c, c.ebp);  // 0007ACD1 push ebp
    CallAt(c, 0x000939B0, 0x0007ACD7);  // 0007ACD2 call 0x000939B0
    c.esp = c.esp + 0x4u;  // 0007ACD7 add esp, 0x04
loc_0007ACDA:
    c.eax = 0u;  // 0007ACDA xor eax, eax
loc_0007ACDC:
    c.esi = Pop(c);  // 0007ACDC pop esi
    c.ebp = Pop(c);  // 0007ACDD pop ebp
    c.ebx = Pop(c);  // 0007ACDE pop ebx
    return Ret(c, 0xC);  // 0007ACDF ret 0x0C
loc_0007AD50:
    goto loc_0007AB90;  // 0007AD50 jmp 0x0007AB90
}

// Func_0007AEA0 (0007AEA0): not in the symbol list
void Func_0007AEA0(X86Context& c) {
    uint32_t ua = 0;
    goto loc_0007AEA0;
loc_00069CE0:
    c.eax = R32(c.ecx + 0x8u);  // 00069CE0 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x8u;  // 00069CE3 sub esp, 0x08
    if (c.eax == 0) {  // 00069CE8 jnz 0x00069CF0
        c.esp = c.esp + 0x8u;  // 00069CEA add esp, 0x08
        return Ret(c, 0x4);  // 00069CED ret 0x04
    }
    c.ecx = R32(c.ecx + 0xCu);  // 00069CF0 mov ecx, [ecx+0x0C]
    Push(c, c.ebx);  // 00069CF3 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 00069CF4 mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 00069CF8 push ebp
    Push(c, c.esi);  // 00069CF9 push esi
    W32(c.esp + 0x10u, c.eax);  // 00069CFA mov [esp+0x10], eax
    W32(c.esp + 0xCu, c.ecx);  // 00069CFE mov [esp+0x0C], ecx
    Push(c, c.edi);  // 00069D02 push edi
loc_00069D03:
    c.eax = R32(c.esp + 0x14u);  // 00069D03 mov eax, [esp+0x14]
    c.edx = R32(c.eax + c.ecx * 4 + 0x4u);  // 00069D07 mov edx, [eax+ecx*4+0x04]
    if (c.edx == 0) goto loc_00069D5E;  // 00069D0D jz 0x00069D5E
loc_00069D10:
    c.edi = R32(c.edx);  // 00069D10 mov edi, [edx]
    c.esi = c.edi;  // 00069D12 mov esi, edi
    c.eax = 0u;  // 00069D14 xor eax, eax
    c.ecx = c.ebx;  // 00069D16 mov ecx, ebx
    c.esi = c.esi - c.ebx;  // 00069D18 sub esi, ebx
    // 00069D1A lea ebx, [ebx] (filler)
loc_00069D20:
    c.ebp = R32(c.esi + c.ecx * 1);  // 00069D20 mov ebp, [esi+ecx*1]
    if (c.ebp != R32(c.ecx)) goto loc_00069D3C;  // 00069D25 jnz 0x00069D3C
    c.eax = c.eax + 1u;  // 00069D27 inc eax
    c.ecx = c.ecx + 0x4u;  // 00069D28 add ecx, 0x04
    if (int32_t(c.eax) < int32_t(0x8u)) goto loc_00069D20;  // 00069D2E jl 0x00069D20
loc_00069D30:
    c.eax = R32(c.edx);  // 00069D30 mov eax, [edx]
    c.edi = Pop(c);  // 00069D32 pop edi
    c.esi = Pop(c);  // 00069D33 pop esi
    c.ebp = Pop(c);  // 00069D34 pop ebp
    c.ebx = Pop(c);  // 00069D35 pop ebx
    c.esp = c.esp + 0x8u;  // 00069D36 add esp, 0x08
    return Ret(c, 0x4);  // 00069D39 ret 0x04
loc_00069D3C:
    c.ecx = R32(c.edi + c.eax * 4);  // 00069D3C mov ecx, [edi+eax*4]
    c.eax = (R32(c.ebx + c.eax * 4) < c.ecx) ? 0xFFFFFFFFu : 0u;  // 00069D42 sbb eax, eax
    c.eax = c.eax & 0x2u;  // 00069D44 and eax, 0x02
    c.eax = c.eax - 1u;  // 00069D47 dec eax
    if (c.eax == 0) goto loc_00069D30;  // 00069D48 jz 0x00069D30
    if (int32_t(c.eax) > 0) goto loc_00069D5E;  // 00069D4C jnle 0x00069D5E
    c.eax = R32(c.esp + 0x10u);  // 00069D4E mov eax, [esp+0x10]
    W32(c.esp + 0x14u, c.edx);  // 00069D52 mov [esp+0x14], edx
    c.edx = R32(c.edx + c.eax * 4 + 0x4u);  // 00069D56 mov edx, [edx+eax*4+0x04]
    if (c.edx != 0) goto loc_00069D10;  // 00069D5C jnz 0x00069D10
loc_00069D5E:
    c.ecx = R32(c.esp + 0x10u);  // 00069D5E mov ecx, [esp+0x10]
    c.ecx = c.ecx - 1u;  // 00069D62 dec ecx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.ecx);  // 00069D63 mov [esp+0x10], ecx
    if (int32_t(ua) >= 0) goto loc_00069D03;  // 00069D67 jns 0x00069D03
    if (c.edx == 0) goto loc_00069D87;  // 00069D6B jz 0x00069D87
    c.esi = R32(c.edx);  // 00069D6D mov esi, [edx]
    Push(c, c.ebx);  // 00069D6F push ebx
    c.ecx = c.esi;  // 00069D70 mov ecx, esi
    CallAt(c, 0x0001B8F0, 0x00069D77);  // 00069D72 call 0x0001B8F0
    if ((c.eax & 0xFF) == 0) goto loc_00069D87;  // 00069D79 jz 0x00069D87
    c.edi = Pop(c);  // 00069D7B pop edi
    c.eax = c.esi;  // 00069D7C mov eax, esi
    c.esi = Pop(c);  // 00069D7E pop esi
    c.ebp = Pop(c);  // 00069D7F pop ebp
    c.ebx = Pop(c);  // 00069D80 pop ebx
    c.esp = c.esp + 0x8u;  // 00069D81 add esp, 0x08
    return Ret(c, 0x4);  // 00069D84 ret 0x04
loc_00069D87:
    c.edi = Pop(c);  // 00069D87 pop edi
    c.esi = Pop(c);  // 00069D88 pop esi
    c.ebp = Pop(c);  // 00069D89 pop ebp
    c.eax = 0u;  // 00069D8A xor eax, eax
    c.ebx = Pop(c);  // 00069D8C pop ebx
    c.esp = c.esp + 0x8u;  // 00069D8D add esp, 0x08
    return Ret(c, 0x4);  // 00069D90 ret 0x04
loc_0007AEA0:
    c.ecx = c.ecx + 0x4u;  // 0007AEA0 add ecx, 0x04
    goto loc_00069CE0;  // 0007AEA3 jmp 0x00069CE0
}

// Func_0007B270 (0007B270): not in the symbol list
void Func_0007B270(X86Context& c) {
    Push(c, c.esi);  // 0007B270 push esi
    c.esi = R32(c.esp + 0x8u);  // 0007B271 mov esi, [esp+0x08]
    if (c.esi == 0) {  // 0007B277 jnz 0x0007B27D
        c.eax = 0u;  // 0007B279 xor eax, eax
        c.esi = Pop(c);  // 0007B27B pop esi
        return Ret(c);  // 0007B27C ret
    }
    c.eax = R32(c.esi + 0xCu);  // 0007B27D mov eax, [esi+0x0C]
    Push(c, 0x0u);  // 0007B280 push 0x00
    Push(c, c.eax);  // 0007B282 push eax
    CallAt(c, 0x003EBBC0, 0x0007B288);  // 0007B283 call 0x003EBBC0
    Push(c, c.eax);  // 0007B288 push eax
    W32(c.esi, c.eax);  // 0007B289 mov [esi], eax
    c.eax = R32(c.esi + 0x4u);  // 0007B28B mov eax, [esi+0x04]
    Push(c, c.eax);  // 0007B28E push eax
    Push(c, 0x0u);  // 0007B28F push 0x00
    CallAt(c, 0x0007AF70, 0x0007B296);  // 0007B291 call 0x0007AF70
    c.esp = c.esp + 0xCu;  // 0007B296 add esp, 0x0C
    c.esi = Pop(c);  // 0007B299 pop esi
    return Ret(c);  // 0007B29A ret
}

// Func_0007B5D0 (0007B5D0): not in the symbol list
void Func_0007B5D0(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 0007B5D0 add ecx, 0x60
    if (c.eax == 0x1u) {  // 0007B5D6 jnz 0x0007B5DD
        return Jump(c, 0x003E7440);  // 0007B5D8 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 0007B5DD shl eax, 0x02
    Push(c, c.eax);  // 0007B5E0 push eax
    CallAt(c, 0x003E7490, 0x0007B5E6);  // 0007B5E1 call 0x003E7490
    return Ret(c);  // 0007B5E6 ret
}

// Func_0007BD80 (0007BD80): not in the symbol list
void Func_0007BD80(X86Context& c) {
    uint32_t ua = 0;
    goto loc_0007BD80;
loc_0001CD40:
    Push(c, c.esi);  // 0001CD40 push esi
    c.esi = R32(c.esp + 0x8u);  // 0001CD41 mov esi, [esp+0x08]
    ua = c.esi;
    Push(c, c.edi);  // 0001CD47 push edi
    c.edi = c.ecx;  // 0001CD48 mov edi, ecx
    if (ua == 0) {  // 0001CD4A jnz 0x0001CD4F
        c.esi = R32(c.edi + 0x30u);  // 0001CD4C mov esi, [edi+0x30]
    }
    Push(c, 0x0u);  // 0001CD4F push 0x00
    Push(c, 0x4u);  // 0001CD51 push 0x04
    Push(c, 0x30u);  // 0001CD53 push 0x30
    CallAt(c, 0x00093950, 0x0001CD5A);  // 0001CD55 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0001CD5A add esp, 0x0C
    if (c.eax != 0) {  // 0001CD5F jz 0x0001CD6F
        Push(c, c.esi);  // 0001CD61 push esi
        Push(c, c.edi);  // 0001CD62 push edi
        c.ecx = c.eax;  // 0001CD63 mov ecx, eax
        CallAt(c, 0x00087DD0, 0x0001CD6A);  // 0001CD65 call 0x00087DD0
        c.edi = Pop(c);  // 0001CD6A pop edi
        c.esi = Pop(c);  // 0001CD6B pop esi
        return Ret(c, 0x4);  // 0001CD6C ret 0x04
    }
    c.edi = Pop(c);  // 0001CD6F pop edi
    c.eax = 0u;  // 0001CD70 xor eax, eax
    c.esi = Pop(c);  // 0001CD72 pop esi
    return Ret(c, 0x4);  // 0001CD73 ret 0x04
loc_0007BD80:
    goto loc_0001CD40;  // 0007BD80 jmp 0x0001CD40
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00047160) { decomp::exact::Func_00047160(ctx); }
DECOMP_FUNC(000471E0) { decomp::exact::Func_000471E0(ctx); }
DECOMP_FUNC(00049AB0) { decomp::exact::Func_00049AB0(ctx); }
DECOMP_FUNC(00049B30) { decomp::exact::Func_00049B30(ctx); }
DECOMP_FUNC(00054960) { decomp::exact::Func_00054960(ctx); }
DECOMP_FUNC(00071230) { decomp::exact::Func_00071230(ctx); }
DECOMP_FUNC(00072D10) { decomp::exact::Func_00072D10(ctx); }
DECOMP_FUNC(00073AF0) { decomp::exact::Func_00073AF0(ctx); }
DECOMP_FUNC(00075A98) { decomp::exact::Func_00075A98(ctx); }
DECOMP_FUNC(00076080) { decomp::exact::Func_00076080(ctx); }
DECOMP_FUNC(000788F0) { decomp::exact::Func_000788F0(ctx); }
DECOMP_FUNC(00078B10) { decomp::exact::Func_00078B10(ctx); }
DECOMP_FUNC(00079EE0) { decomp::exact::Func_00079EE0(ctx); }
DECOMP_FUNC(0007AD50) { decomp::exact::Func_0007AD50(ctx); }
DECOMP_FUNC(0007AEA0) { decomp::exact::Func_0007AEA0(ctx); }
DECOMP_FUNC(0007B270) { decomp::exact::Func_0007B270(ctx); }
DECOMP_FUNC(0007B5D0) { decomp::exact::Func_0007B5D0(ctx); }
DECOMP_FUNC(0007BD80) { decomp::exact::Func_0007BD80(ctx); }
