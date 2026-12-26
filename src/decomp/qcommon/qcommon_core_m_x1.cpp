// qcommon/qcommon_core: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// EntSetString_16C60 (00016C60): as ENT_SET_STRING(00016C60, true, 0, 0x008D20EC, 0x25C, 0x00016CAA, 0x00016CC6) was
void EntSetString_16C60(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00016C60 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00016C64 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00016C66 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00016CC6;  // 00016C70 jnl 0x00016CC6
    Push(c, c.esi);  // 00016C72 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00016C73 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 00016C7A mov edx, ecx
    c.edx = c.edx >> 12u;  // 00016C7C shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00016C81 pop esi
    if (ua != ub) goto loc_00016CC6;  // 00016C82 jnz 0x00016CC6
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00016C84 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00016CC6;  // 00016C8D jz 0x00016CC6
    if (c.ecx == 0) goto loc_00016CC6;  // 00016C91 jz 0x00016CC6
    c.ecx = R32(0x8D20ECu);  // 00016C93 mov ecx, [0x008D20EC]
    if (c.ecx != 0) {  // 00016C9B jz 0x00016CB6
        c.edx = c.esp + 0x8u;  // 00016C9D lea edx, [esp+0x08]
        Push(c, c.edx);  // 00016CA1 push edx
        Push(c, 0x25Cu);  // 00016CA2 push 0x25C
        Push(c, c.eax);  // 00016CA7 push eax
        CallAt(c, c.ecx, 0x00016CAA);  // 00016CA8 call ecx
        c.esp = c.esp + 0xCu;  // 00016CAA add esp, 0x0C
        c.ecx = c.esp + 0x8u;  // 00016CAD lea ecx, [esp+0x08]
        return Jump(c, 0x0011D640);  // 00016CB1 jmp 0x0011D640
    }
    c.ecx = c.esp + 0x8u;  // 00016CB6 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00016CBA push ecx
    c.ecx = c.eax + 0x25Cu;  // 00016CBB lea ecx, [eax+0x25C]
    CallAt(c, 0x0011D600, 0x00016CC6);  // 00016CC1 call 0x0011D600
loc_00016CC6:
    c.ecx = c.esp + 0x8u;  // 00016CC6 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 00016CCA jmp 0x0011D640
}

// EntGetString_16CD0 (00016CD0): as ENT_GET_STRING(00016CD0, 0, 0x008D20E8, 0x25C, 0x00016D12, 0x00016D1F, 0x00016D32, 0x00016D3B, 0x00016D52, 0x00016D64) was
void EntGetString_16CD0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 00016CD0 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 00016CD4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00016CD6 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00016CE0 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00016D57;  // 00016CE1 jnl 0x00016D57
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00016CE3 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00016CEA shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00016D57;  // 00016CEF jnz 0x00016D57
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00016CF1 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00016D57;  // 00016CFA jz 0x00016D57
    Push(c, c.edi);  // 00016CFC push edi
    c.edi = R32(0x8D20E8u);  // 00016CFD mov edi, [0x008D20E8]
    if (c.edi != 0) {  // 00016D05 jz 0x00016D40
        Push(c, 0x0u);  // 00016D07 push 0x00
        c.ecx = c.esp + 0x14u;  // 00016D09 lea ecx, [esp+0x14]
        CallAt(c, 0x0011D5D0, 0x00016D12);  // 00016D0D call 0x0011D5D0
        c.eax = c.esp + 0x10u;  // 00016D12 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00016D16 push eax
        Push(c, 0x25Cu);  // 00016D17 push 0x25C
        Push(c, c.esi);  // 00016D1C push esi
        CallAt(c, c.edi, 0x00016D1F);  // 00016D1D call edi
        c.esi = R32(c.esp + 0x18u);  // 00016D1F mov esi, [esp+0x18]
        c.esp = c.esp + 0xCu;  // 00016D23 add esp, 0x0C
        c.ecx = c.esp + 0x10u;  // 00016D26 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00016D2A push ecx
        c.ecx = c.esi;  // 00016D2B mov ecx, esi
        CallAt(c, 0x0011D5E0, 0x00016D32);  // 00016D2D call 0x0011D5E0
        c.ecx = c.esp + 0x10u;  // 00016D32 lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x00016D3B);  // 00016D36 call 0x0011D640
        c.edi = Pop(c);  // 00016D3B pop edi
        c.eax = c.esi;  // 00016D3C mov eax, esi
        c.esi = Pop(c);  // 00016D3E pop esi
        return Ret(c);  // 00016D3F ret
    }
    c.esi = c.esi + 0x25Cu;  // 00016D40 add esi, 0x25C
    Push(c, c.esi);  // 00016D46 push esi
    c.esi = R32(c.esp + 0x10u);  // 00016D47 mov esi, [esp+0x10]
    c.ecx = c.esi;  // 00016D4B mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x00016D52);  // 00016D4D call 0x0011D5E0
    c.edi = Pop(c);  // 00016D52 pop edi
    c.eax = c.esi;  // 00016D53 mov eax, esi
    c.esi = Pop(c);  // 00016D55 pop esi
    return Ret(c);  // 00016D56 ret
loc_00016D57:
    c.esi = R32(c.esp + 0x8u);  // 00016D57 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 00016D5B push 0x00
    c.ecx = c.esi;  // 00016D5D mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x00016D64);  // 00016D5F call 0x0011D5D0
    c.eax = c.esi;  // 00016D64 mov eax, esi
    c.esi = Pop(c);  // 00016D66 pop esi
    return Ret(c);  // 00016D67 ret
}

// EntSetVec_16D70 (00016D70): as ENT_SET_VEC(00016D70, true, 0, 0x008D20F0, 0x140, 0x00016DBA) was
void EntSetVec_16D70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00016D70 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00016D74 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00016D76 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00016DD7;  // 00016D80 jnl 0x00016DD7
    Push(c, c.esi);  // 00016D82 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00016D83 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 00016D8A mov edx, ecx
    c.edx = c.edx >> 12u;  // 00016D8C shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00016D91 pop esi
    if (ua != ub) goto loc_00016DD7;  // 00016D92 jnz 0x00016DD7
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00016D94 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00016DD7;  // 00016D9D jz 0x00016DD7
    if (c.ecx == 0) goto loc_00016DD7;  // 00016DA1 jz 0x00016DD7
    c.ecx = R32(0x8D20F0u);  // 00016DA3 mov ecx, [0x008D20F0]
    if (c.ecx != 0) {  // 00016DAB jz 0x00016DBE
        c.edx = c.esp + 0x8u;  // 00016DAD lea edx, [esp+0x08]
        Push(c, c.edx);  // 00016DB1 push edx
        Push(c, 0x140u);  // 00016DB2 push 0x140
        Push(c, c.eax);  // 00016DB7 push eax
        CallAt(c, c.ecx, 0x00016DBA);  // 00016DB8 call ecx
        c.esp = c.esp + 0xCu;  // 00016DBA add esp, 0x0C
        return Ret(c);  // 00016DBD ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 00016DBE mov ecx, [esp+0x08]
    c.eax = c.eax + 0x140u;  // 00016DC2 add eax, 0x140
    W32(c.eax, c.ecx);  // 00016DC7 mov [eax], ecx
    c.edx = R32(c.esp + 0xCu);  // 00016DC9 mov edx, [esp+0x0C]
    W32(c.eax + 0x4u, c.edx);  // 00016DCD mov [eax+0x04], edx
    c.ecx = R32(c.esp + 0x10u);  // 00016DD0 mov ecx, [esp+0x10]
    W32(c.eax + 0x8u, c.ecx);  // 00016DD4 mov [eax+0x08], ecx
loc_00016DD7:
    return Ret(c);  // 00016DD7 ret
}

// EntGetVec_16DE0 (00016DE0): as ENT_GET_VEC(00016DE0, 0, 0x008D20E8, 0x140, 0x00016E42) was
void EntGetVec_16DE0(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 00016DE0 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 00016DE4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00016DE6 and eax, 0xFFF
    c.esp = c.esp - 0xCu;  // 00016DEB sub esp, 0x0C
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00016E85;  // 00016DF3 jnl 0x00016E85
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00016DF9 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00016E00 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00016E85;  // 00016E05 jnz 0x00016E85
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00016E07 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00016E85;  // 00016E10 jz 0x00016E85
    c.ecx = R32(0x8D20E8u);  // 00016E12 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00016E1A jz 0x00016E63
        LoadSS(c, 0, R32(0x922EB8u));  // 00016E1C movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp;  // 00016E24 lea edx, [esp]
        Push(c, c.edx);  // 00016E27 push edx
        Push(c, 0x140u);  // 00016E28 push 0x140
        Push(c, c.eax);  // 00016E2D push eax
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00016E2E movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00016E34 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00016E3A movss [esp+0x14], xmm0
        CallAt(c, c.ecx, 0x00016E42);  // 00016E40 call ecx
        c.eax = R32(c.esp + 0x1Cu);  // 00016E42 mov eax, [esp+0x1C]
        c.edx = R32(c.esp + 0xCu);  // 00016E46 mov edx, [esp+0x0C]
        c.ecx = c.eax;  // 00016E4A mov ecx, eax
        W32(c.ecx, c.edx);  // 00016E4C mov [ecx], edx
        c.edx = R32(c.esp + 0x10u);  // 00016E4E mov edx, [esp+0x10]
        W32(c.ecx + 0x4u, c.edx);  // 00016E52 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x14u);  // 00016E55 mov edx, [esp+0x14]
        c.esp = c.esp + 0xCu;  // 00016E59 add esp, 0x0C
        W32(c.ecx + 0x8u, c.edx);  // 00016E5C mov [ecx+0x08], edx
        c.esp = c.esp + 0xCu;  // 00016E5F add esp, 0x0C
        return Ret(c);  // 00016E62 ret
    }
    c.ecx = c.eax + 0x140u;  // 00016E63 lea ecx, [eax+0x140]
    c.eax = R32(c.esp + 0x10u);  // 00016E69 mov eax, [esp+0x10]
    Push(c, c.esi);  // 00016E6D push esi
    c.esi = R32(c.ecx);  // 00016E6E mov esi, [ecx]
    c.edx = c.eax;  // 00016E70 mov edx, eax
    W32(c.edx, c.esi);  // 00016E72 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 00016E74 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00016E77 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 00016E7A mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00016E7D mov [edx+0x08], ecx
    c.esi = Pop(c);  // 00016E80 pop esi
    c.esp = c.esp + 0xCu;  // 00016E81 add esp, 0x0C
    return Ret(c);  // 00016E84 ret
loc_00016E85:
    c.eax = R32(c.esp + 0x10u);  // 00016E85 mov eax, [esp+0x10]
    LoadSS(c, 0, R32(0x922EB8u));  // 00016E89 movss xmm0, dword ptr [0x00922EB8]
    W32(c.eax, c.xmm[0].u[0]);  // 00016E91 movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00016E95 movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00016E9A movss [eax+0x08], xmm0
    c.esp = c.esp + 0xCu;  // 00016E9F add esp, 0x0C
    return Ret(c);  // 00016EA2 ret
}

// EntSetString_16EB0 (00016EB0): as ENT_SET_STRING(00016EB0, true, 0, 0x008D20EC, 0x258, 0x00016EFA, 0x00016F16) was
void EntSetString_16EB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00016EB0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00016EB4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00016EB6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00016F16;  // 00016EC0 jnl 0x00016F16
    Push(c, c.esi);  // 00016EC2 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00016EC3 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 00016ECA mov edx, ecx
    c.edx = c.edx >> 12u;  // 00016ECC shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00016ED1 pop esi
    if (ua != ub) goto loc_00016F16;  // 00016ED2 jnz 0x00016F16
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00016ED4 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00016F16;  // 00016EDD jz 0x00016F16
    if (c.ecx == 0) goto loc_00016F16;  // 00016EE1 jz 0x00016F16
    c.ecx = R32(0x8D20ECu);  // 00016EE3 mov ecx, [0x008D20EC]
    if (c.ecx != 0) {  // 00016EEB jz 0x00016F06
        c.edx = c.esp + 0x8u;  // 00016EED lea edx, [esp+0x08]
        Push(c, c.edx);  // 00016EF1 push edx
        Push(c, 0x258u);  // 00016EF2 push 0x258
        Push(c, c.eax);  // 00016EF7 push eax
        CallAt(c, c.ecx, 0x00016EFA);  // 00016EF8 call ecx
        c.esp = c.esp + 0xCu;  // 00016EFA add esp, 0x0C
        c.ecx = c.esp + 0x8u;  // 00016EFD lea ecx, [esp+0x08]
        return Jump(c, 0x0011D640);  // 00016F01 jmp 0x0011D640
    }
    c.ecx = c.esp + 0x8u;  // 00016F06 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00016F0A push ecx
    c.ecx = c.eax + 0x258u;  // 00016F0B lea ecx, [eax+0x258]
    CallAt(c, 0x0011D600, 0x00016F16);  // 00016F11 call 0x0011D600
loc_00016F16:
    c.ecx = c.esp + 0x8u;  // 00016F16 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 00016F1A jmp 0x0011D640
}

// EntGetString_16F20 (00016F20): as ENT_GET_STRING(00016F20, 0, 0x008D20FC, 0x258, 0x00016F62, 0x00016F6F, 0x00016F82, 0x00016F8B, 0x00016FA2, 0x00016FB4) was
void EntGetString_16F20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 00016F20 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 00016F24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00016F26 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00016F30 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00016FA7;  // 00016F31 jnl 0x00016FA7
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00016F33 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00016F3A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00016FA7;  // 00016F3F jnz 0x00016FA7
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00016F41 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00016FA7;  // 00016F4A jz 0x00016FA7
    Push(c, c.edi);  // 00016F4C push edi
    c.edi = R32(0x8D20FCu);  // 00016F4D mov edi, [0x008D20FC]
    if (c.edi != 0) {  // 00016F55 jz 0x00016F90
        Push(c, 0x0u);  // 00016F57 push 0x00
        c.ecx = c.esp + 0x14u;  // 00016F59 lea ecx, [esp+0x14]
        CallAt(c, 0x0011D5D0, 0x00016F62);  // 00016F5D call 0x0011D5D0
        c.eax = c.esp + 0x10u;  // 00016F62 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00016F66 push eax
        Push(c, 0x258u);  // 00016F67 push 0x258
        Push(c, c.esi);  // 00016F6C push esi
        CallAt(c, c.edi, 0x00016F6F);  // 00016F6D call edi
        c.esi = R32(c.esp + 0x18u);  // 00016F6F mov esi, [esp+0x18]
        c.esp = c.esp + 0xCu;  // 00016F73 add esp, 0x0C
        c.ecx = c.esp + 0x10u;  // 00016F76 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00016F7A push ecx
        c.ecx = c.esi;  // 00016F7B mov ecx, esi
        CallAt(c, 0x0011D5E0, 0x00016F82);  // 00016F7D call 0x0011D5E0
        c.ecx = c.esp + 0x10u;  // 00016F82 lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x00016F8B);  // 00016F86 call 0x0011D640
        c.edi = Pop(c);  // 00016F8B pop edi
        c.eax = c.esi;  // 00016F8C mov eax, esi
        c.esi = Pop(c);  // 00016F8E pop esi
        return Ret(c);  // 00016F8F ret
    }
    c.esi = c.esi + 0x258u;  // 00016F90 add esi, 0x258
    Push(c, c.esi);  // 00016F96 push esi
    c.esi = R32(c.esp + 0x10u);  // 00016F97 mov esi, [esp+0x10]
    c.ecx = c.esi;  // 00016F9B mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x00016FA2);  // 00016F9D call 0x0011D5E0
    c.edi = Pop(c);  // 00016FA2 pop edi
    c.eax = c.esi;  // 00016FA3 mov eax, esi
    c.esi = Pop(c);  // 00016FA5 pop esi
    return Ret(c);  // 00016FA6 ret
loc_00016FA7:
    c.esi = R32(c.esp + 0x8u);  // 00016FA7 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 00016FAB push 0x00
    c.ecx = c.esi;  // 00016FAD mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x00016FB4);  // 00016FAF call 0x0011D5D0
    c.eax = c.esi;  // 00016FB4 mov eax, esi
    c.esi = Pop(c);  // 00016FB6 pop esi
    return Ret(c);  // 00016FB7 ret
}

// EntSetInt_16FC0 (00016FC0): as ENT_SET_INT(00016FC0, true, 0, 0x008D20EC, 0x2A0, 0x0001700A) was
void EntSetInt_16FC0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00016FC0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00016FC4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00016FC6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00017018;  // 00016FD0 jnl 0x00017018
    Push(c, c.esi);  // 00016FD2 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00016FD3 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 00016FDA mov edx, ecx
    c.edx = c.edx >> 12u;  // 00016FDC shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00016FE1 pop esi
    if (ua != ub) goto loc_00017018;  // 00016FE2 jnz 0x00017018
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00016FE4 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00017018;  // 00016FED jz 0x00017018
    if (c.ecx == 0) goto loc_00017018;  // 00016FF1 jz 0x00017018
    c.ecx = R32(0x8D20ECu);  // 00016FF3 mov ecx, [0x008D20EC]
    if (c.ecx != 0) {  // 00016FFB jz 0x0001700E
        c.edx = c.esp + 0x8u;  // 00016FFD lea edx, [esp+0x08]
        Push(c, c.edx);  // 00017001 push edx
        Push(c, 0x2A0u);  // 00017002 push 0x2A0
        Push(c, c.eax);  // 00017007 push eax
        CallAt(c, c.ecx, 0x0001700A);  // 00017008 call ecx
        c.esp = c.esp + 0xCu;  // 0001700A add esp, 0x0C
        return Ret(c);  // 0001700D ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 0001700E mov ecx, [esp+0x08]
    W32(c.eax + 0x2A0u, c.ecx);  // 00017012 mov [eax+0x2A0], ecx
loc_00017018:
    return Ret(c);  // 00017018 ret
}

// EntGetInt_17020 (00017020): as ENT_GET_INT(00017020, 0, 0x008D20E8, 0x2A0, 0x00017062) was
void EntGetInt_17020(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00017020 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00017024 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017026 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00017071;  // 00017030 jnl 0x00017071
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00017032 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00017039 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00017071;  // 0001703E jnz 0x00017071
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00017040 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00017071;  // 00017049 jz 0x00017071
    c.ecx = R32(0x8D20E8u);  // 0001704B mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00017053 jz 0x0001706A
        c.edx = c.esp + 0x4u;  // 00017055 lea edx, [esp+0x04]
        Push(c, c.edx);  // 00017059 push edx
        Push(c, 0x2A0u);  // 0001705A push 0x2A0
        Push(c, c.eax);  // 0001705F push eax
        CallAt(c, c.ecx, 0x00017062);  // 00017060 call ecx
        c.eax = R32(c.esp + 0x10u);  // 00017062 mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00017066 add esp, 0x0C
        return Ret(c);  // 00017069 ret
    }
    c.eax = R32(c.eax + 0x2A0u);  // 0001706A mov eax, [eax+0x2A0]
    return Ret(c);  // 00017070 ret
loc_00017071:
    c.eax = 0u;  // 00017071 xor eax, eax
    return Ret(c);  // 00017073 ret
}

// EntSetFloat_17080 (00017080): as ENT_SET_FLOAT(00017080, true, 0, 0x008D20E8, 0x2FC, 0x000170CA) was
void EntSetFloat_17080(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00017080 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00017084 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017086 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_000170DC;  // 00017090 jnl 0x000170DC
    Push(c, c.esi);  // 00017092 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00017093 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 0001709A mov edx, ecx
    c.edx = c.edx >> 12u;  // 0001709C shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 000170A1 pop esi
    if (ua != ub) goto loc_000170DC;  // 000170A2 jnz 0x000170DC
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 000170A4 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_000170DC;  // 000170AD jz 0x000170DC
    if (c.ecx == 0) goto loc_000170DC;  // 000170B1 jz 0x000170DC
    c.ecx = R32(0x8D20E8u);  // 000170B3 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 000170BB jz 0x000170CE
        c.edx = c.esp + 0x8u;  // 000170BD lea edx, [esp+0x08]
        Push(c, c.edx);  // 000170C1 push edx
        Push(c, 0x2FCu);  // 000170C2 push 0x2FC
        Push(c, c.eax);  // 000170C7 push eax
        CallAt(c, c.ecx, 0x000170CA);  // 000170C8 call ecx
        c.esp = c.esp + 0xCu;  // 000170CA add esp, 0x0C
        return Ret(c);  // 000170CD ret
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 000170CE movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x2FCu, c.xmm[0].u[0]);  // 000170D4 movss [eax+0x2FC], xmm0
loc_000170DC:
    return Ret(c);  // 000170DC ret
}

// EntGetFloat_170E0 (000170E0): as ENT_GET_FLOAT(000170E0, 0, 0x008D20E8, 0x2FC, 0x00017122) was
void EntGetFloat_170E0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000170E0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 000170E4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 000170E6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00017131;  // 000170F0 jnl 0x00017131
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 000170F2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 000170F9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00017131;  // 000170FE jnz 0x00017131
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00017100 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00017131;  // 00017109 jz 0x00017131
    c.ecx = R32(0x8D20E8u);  // 0001710B mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00017113 jz 0x0001712A
        c.edx = c.esp + 0x4u;  // 00017115 lea edx, [esp+0x04]
        Push(c, c.edx);  // 00017119 push edx
        Push(c, 0x2FCu);  // 0001711A push 0x2FC
        Push(c, c.eax);  // 0001711F push eax
        CallAt(c, c.ecx, 0x00017122);  // 00017120 call ecx
        x87_push(c, double(F(c.esp + 0x10u)));  // 00017122 fld [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00017126 add esp, 0x0C
        return Ret(c);  // 00017129 ret
    }
    x87_push(c, double(F(c.eax + 0x2FCu)));  // 0001712A fld [eax+0x2FC]
    return Ret(c);  // 00017130 ret
loc_00017131:
    x87_push(c, double(F(0x83EAFCu)));  // 00017131 fld [0x0083EAFC]
    return Ret(c);  // 00017137 ret
}

// EntSetFloat_17140 (00017140): as ENT_SET_FLOAT(00017140, true, 0, 0x008D20E8, 0x300, 0x0001718A) was
void EntSetFloat_17140(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00017140 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00017144 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017146 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001719C;  // 00017150 jnl 0x0001719C
    Push(c, c.esi);  // 00017152 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00017153 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 0001715A mov edx, ecx
    c.edx = c.edx >> 12u;  // 0001715C shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00017161 pop esi
    if (ua != ub) goto loc_0001719C;  // 00017162 jnz 0x0001719C
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00017164 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001719C;  // 0001716D jz 0x0001719C
    if (c.ecx == 0) goto loc_0001719C;  // 00017171 jz 0x0001719C
    c.ecx = R32(0x8D20E8u);  // 00017173 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001717B jz 0x0001718E
        c.edx = c.esp + 0x8u;  // 0001717D lea edx, [esp+0x08]
        Push(c, c.edx);  // 00017181 push edx
        Push(c, 0x300u);  // 00017182 push 0x300
        Push(c, c.eax);  // 00017187 push eax
        CallAt(c, c.ecx, 0x0001718A);  // 00017188 call ecx
        c.esp = c.esp + 0xCu;  // 0001718A add esp, 0x0C
        return Ret(c);  // 0001718D ret
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0001718E movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x300u, c.xmm[0].u[0]);  // 00017194 movss [eax+0x300], xmm0
loc_0001719C:
    return Ret(c);  // 0001719C ret
}

// EntGetFloat_171A0 (000171A0): as ENT_GET_FLOAT(000171A0, 0, 0x008D20E8, 0x300, 0x000171E2) was
void EntGetFloat_171A0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000171A0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 000171A4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 000171A6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_000171F1;  // 000171B0 jnl 0x000171F1
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 000171B2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 000171B9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_000171F1;  // 000171BE jnz 0x000171F1
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 000171C0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_000171F1;  // 000171C9 jz 0x000171F1
    c.ecx = R32(0x8D20E8u);  // 000171CB mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 000171D3 jz 0x000171EA
        c.edx = c.esp + 0x4u;  // 000171D5 lea edx, [esp+0x04]
        Push(c, c.edx);  // 000171D9 push edx
        Push(c, 0x300u);  // 000171DA push 0x300
        Push(c, c.eax);  // 000171DF push eax
        CallAt(c, c.ecx, 0x000171E2);  // 000171E0 call ecx
        x87_push(c, double(F(c.esp + 0x10u)));  // 000171E2 fld [esp+0x10]
        c.esp = c.esp + 0xCu;  // 000171E6 add esp, 0x0C
        return Ret(c);  // 000171E9 ret
    }
    x87_push(c, double(F(c.eax + 0x300u)));  // 000171EA fld [eax+0x300]
    return Ret(c);  // 000171F0 ret
loc_000171F1:
    x87_push(c, double(F(0x83EAFCu)));  // 000171F1 fld [0x0083EAFC]
    return Ret(c);  // 000171F7 ret
}

// EntSetString_17200 (00017200): as ENT_SET_STRING(00017200, true, 0, 0x008D2108, 0x26C, 0x0001724A, 0x00017266) was
void EntSetString_17200(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00017200 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00017204 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017206 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00017266;  // 00017210 jnl 0x00017266
    Push(c, c.esi);  // 00017212 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00017213 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 0001721A mov edx, ecx
    c.edx = c.edx >> 12u;  // 0001721C shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00017221 pop esi
    if (ua != ub) goto loc_00017266;  // 00017222 jnz 0x00017266
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00017224 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00017266;  // 0001722D jz 0x00017266
    if (c.ecx == 0) goto loc_00017266;  // 00017231 jz 0x00017266
    c.ecx = R32(0x8D2108u);  // 00017233 mov ecx, [0x008D2108]
    if (c.ecx != 0) {  // 0001723B jz 0x00017256
        c.edx = c.esp + 0x8u;  // 0001723D lea edx, [esp+0x08]
        Push(c, c.edx);  // 00017241 push edx
        Push(c, 0x26Cu);  // 00017242 push 0x26C
        Push(c, c.eax);  // 00017247 push eax
        CallAt(c, c.ecx, 0x0001724A);  // 00017248 call ecx
        c.esp = c.esp + 0xCu;  // 0001724A add esp, 0x0C
        c.ecx = c.esp + 0x8u;  // 0001724D lea ecx, [esp+0x08]
        return Jump(c, 0x0011D640);  // 00017251 jmp 0x0011D640
    }
    c.ecx = c.esp + 0x8u;  // 00017256 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0001725A push ecx
    c.ecx = c.eax + 0x26Cu;  // 0001725B lea ecx, [eax+0x26C]
    CallAt(c, 0x0011D600, 0x00017266);  // 00017261 call 0x0011D600
loc_00017266:
    c.ecx = c.esp + 0x8u;  // 00017266 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 0001726A jmp 0x0011D640
}

// EntGetString_17270 (00017270): as ENT_GET_STRING(00017270, 0, 0x008D20E8, 0x26C, 0x000172B2, 0x000172BF, 0x000172D2, 0x000172DB, 0x000172F2, 0x00017304) was
void EntGetString_17270(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 00017270 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 00017274 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017276 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00017280 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_000172F7;  // 00017281 jnl 0x000172F7
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00017283 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001728A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_000172F7;  // 0001728F jnz 0x000172F7
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00017291 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_000172F7;  // 0001729A jz 0x000172F7
    Push(c, c.edi);  // 0001729C push edi
    c.edi = R32(0x8D20E8u);  // 0001729D mov edi, [0x008D20E8]
    if (c.edi != 0) {  // 000172A5 jz 0x000172E0
        Push(c, 0x0u);  // 000172A7 push 0x00
        c.ecx = c.esp + 0x14u;  // 000172A9 lea ecx, [esp+0x14]
        CallAt(c, 0x0011D5D0, 0x000172B2);  // 000172AD call 0x0011D5D0
        c.eax = c.esp + 0x10u;  // 000172B2 lea eax, [esp+0x10]
        Push(c, c.eax);  // 000172B6 push eax
        Push(c, 0x26Cu);  // 000172B7 push 0x26C
        Push(c, c.esi);  // 000172BC push esi
        CallAt(c, c.edi, 0x000172BF);  // 000172BD call edi
        c.esi = R32(c.esp + 0x18u);  // 000172BF mov esi, [esp+0x18]
        c.esp = c.esp + 0xCu;  // 000172C3 add esp, 0x0C
        c.ecx = c.esp + 0x10u;  // 000172C6 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 000172CA push ecx
        c.ecx = c.esi;  // 000172CB mov ecx, esi
        CallAt(c, 0x0011D5E0, 0x000172D2);  // 000172CD call 0x0011D5E0
        c.ecx = c.esp + 0x10u;  // 000172D2 lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x000172DB);  // 000172D6 call 0x0011D640
        c.edi = Pop(c);  // 000172DB pop edi
        c.eax = c.esi;  // 000172DC mov eax, esi
        c.esi = Pop(c);  // 000172DE pop esi
        return Ret(c);  // 000172DF ret
    }
    c.esi = c.esi + 0x26Cu;  // 000172E0 add esi, 0x26C
    Push(c, c.esi);  // 000172E6 push esi
    c.esi = R32(c.esp + 0x10u);  // 000172E7 mov esi, [esp+0x10]
    c.ecx = c.esi;  // 000172EB mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x000172F2);  // 000172ED call 0x0011D5E0
    c.edi = Pop(c);  // 000172F2 pop edi
    c.eax = c.esi;  // 000172F3 mov eax, esi
    c.esi = Pop(c);  // 000172F5 pop esi
    return Ret(c);  // 000172F6 ret
loc_000172F7:
    c.esi = R32(c.esp + 0x8u);  // 000172F7 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 000172FB push 0x00
    c.ecx = c.esi;  // 000172FD mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x00017304);  // 000172FF call 0x0011D5D0
    c.eax = c.esi;  // 00017304 mov eax, esi
    c.esi = Pop(c);  // 00017306 pop esi
    return Ret(c);  // 00017307 ret
}

// EntSetString_17310 (00017310): as ENT_SET_STRING(00017310, true, 0, 0x008D210C, 0x264, 0x0001735A, 0x00017376) was
void EntSetString_17310(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00017310 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00017314 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017316 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00017376;  // 00017320 jnl 0x00017376
    Push(c, c.esi);  // 00017322 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00017323 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 0001732A mov edx, ecx
    c.edx = c.edx >> 12u;  // 0001732C shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00017331 pop esi
    if (ua != ub) goto loc_00017376;  // 00017332 jnz 0x00017376
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00017334 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00017376;  // 0001733D jz 0x00017376
    if (c.ecx == 0) goto loc_00017376;  // 00017341 jz 0x00017376
    c.ecx = R32(0x8D210Cu);  // 00017343 mov ecx, [0x008D210C]
    if (c.ecx != 0) {  // 0001734B jz 0x00017366
        c.edx = c.esp + 0x8u;  // 0001734D lea edx, [esp+0x08]
        Push(c, c.edx);  // 00017351 push edx
        Push(c, 0x264u);  // 00017352 push 0x264
        Push(c, c.eax);  // 00017357 push eax
        CallAt(c, c.ecx, 0x0001735A);  // 00017358 call ecx
        c.esp = c.esp + 0xCu;  // 0001735A add esp, 0x0C
        c.ecx = c.esp + 0x8u;  // 0001735D lea ecx, [esp+0x08]
        return Jump(c, 0x0011D640);  // 00017361 jmp 0x0011D640
    }
    c.ecx = c.esp + 0x8u;  // 00017366 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0001736A push ecx
    c.ecx = c.eax + 0x264u;  // 0001736B lea ecx, [eax+0x264]
    CallAt(c, 0x0011D600, 0x00017376);  // 00017371 call 0x0011D600
loc_00017376:
    c.ecx = c.esp + 0x8u;  // 00017376 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 0001737A jmp 0x0011D640
}

// EntGetString_17380 (00017380): as ENT_GET_STRING(00017380, 0, 0x008D20E8, 0x264, 0x000173C2, 0x000173CF, 0x000173E2, 0x000173EB, 0x00017402, 0x00017414) was
void EntGetString_17380(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 00017380 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 00017384 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017386 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00017390 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00017407;  // 00017391 jnl 0x00017407
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00017393 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001739A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00017407;  // 0001739F jnz 0x00017407
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 000173A1 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00017407;  // 000173AA jz 0x00017407
    Push(c, c.edi);  // 000173AC push edi
    c.edi = R32(0x8D20E8u);  // 000173AD mov edi, [0x008D20E8]
    if (c.edi != 0) {  // 000173B5 jz 0x000173F0
        Push(c, 0x0u);  // 000173B7 push 0x00
        c.ecx = c.esp + 0x14u;  // 000173B9 lea ecx, [esp+0x14]
        CallAt(c, 0x0011D5D0, 0x000173C2);  // 000173BD call 0x0011D5D0
        c.eax = c.esp + 0x10u;  // 000173C2 lea eax, [esp+0x10]
        Push(c, c.eax);  // 000173C6 push eax
        Push(c, 0x264u);  // 000173C7 push 0x264
        Push(c, c.esi);  // 000173CC push esi
        CallAt(c, c.edi, 0x000173CF);  // 000173CD call edi
        c.esi = R32(c.esp + 0x18u);  // 000173CF mov esi, [esp+0x18]
        c.esp = c.esp + 0xCu;  // 000173D3 add esp, 0x0C
        c.ecx = c.esp + 0x10u;  // 000173D6 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 000173DA push ecx
        c.ecx = c.esi;  // 000173DB mov ecx, esi
        CallAt(c, 0x0011D5E0, 0x000173E2);  // 000173DD call 0x0011D5E0
        c.ecx = c.esp + 0x10u;  // 000173E2 lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x000173EB);  // 000173E6 call 0x0011D640
        c.edi = Pop(c);  // 000173EB pop edi
        c.eax = c.esi;  // 000173EC mov eax, esi
        c.esi = Pop(c);  // 000173EE pop esi
        return Ret(c);  // 000173EF ret
    }
    c.esi = c.esi + 0x264u;  // 000173F0 add esi, 0x264
    Push(c, c.esi);  // 000173F6 push esi
    c.esi = R32(c.esp + 0x10u);  // 000173F7 mov esi, [esp+0x10]
    c.ecx = c.esi;  // 000173FB mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x00017402);  // 000173FD call 0x0011D5E0
    c.edi = Pop(c);  // 00017402 pop edi
    c.eax = c.esi;  // 00017403 mov eax, esi
    c.esi = Pop(c);  // 00017405 pop esi
    return Ret(c);  // 00017406 ret
loc_00017407:
    c.esi = R32(c.esp + 0x8u);  // 00017407 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 0001740B push 0x00
    c.ecx = c.esi;  // 0001740D mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x00017414);  // 0001740F call 0x0011D5D0
    c.eax = c.esi;  // 00017414 mov eax, esi
    c.esi = Pop(c);  // 00017416 pop esi
    return Ret(c);  // 00017417 ret
}

// EntSetString_17420 (00017420): as ENT_SET_STRING(00017420, true, 0, 0x008D20E8, 0x2F8, 0x0001746A, 0x00017486) was
void EntSetString_17420(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00017420 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00017424 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017426 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00017486;  // 00017430 jnl 0x00017486
    Push(c, c.esi);  // 00017432 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00017433 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 0001743A mov edx, ecx
    c.edx = c.edx >> 12u;  // 0001743C shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00017441 pop esi
    if (ua != ub) goto loc_00017486;  // 00017442 jnz 0x00017486
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00017444 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00017486;  // 0001744D jz 0x00017486
    if (c.ecx == 0) goto loc_00017486;  // 00017451 jz 0x00017486
    c.ecx = R32(0x8D20E8u);  // 00017453 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001745B jz 0x00017476
        c.edx = c.esp + 0x8u;  // 0001745D lea edx, [esp+0x08]
        Push(c, c.edx);  // 00017461 push edx
        Push(c, 0x2F8u);  // 00017462 push 0x2F8
        Push(c, c.eax);  // 00017467 push eax
        CallAt(c, c.ecx, 0x0001746A);  // 00017468 call ecx
        c.esp = c.esp + 0xCu;  // 0001746A add esp, 0x0C
        c.ecx = c.esp + 0x8u;  // 0001746D lea ecx, [esp+0x08]
        return Jump(c, 0x0011D640);  // 00017471 jmp 0x0011D640
    }
    c.ecx = c.esp + 0x8u;  // 00017476 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0001747A push ecx
    c.ecx = c.eax + 0x2F8u;  // 0001747B lea ecx, [eax+0x2F8]
    CallAt(c, 0x0011D600, 0x00017486);  // 00017481 call 0x0011D600
loc_00017486:
    c.ecx = c.esp + 0x8u;  // 00017486 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 0001748A jmp 0x0011D640
}

// EntGetString_17490 (00017490): as ENT_GET_STRING(00017490, 0, 0x008D20E8, 0x2F8, 0x000174D2, 0x000174DF, 0x000174F2, 0x000174FB, 0x00017512, 0x00017524) was
void EntGetString_17490(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 00017490 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 00017494 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017496 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 000174A0 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00017517;  // 000174A1 jnl 0x00017517
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 000174A3 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 000174AA shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00017517;  // 000174AF jnz 0x00017517
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 000174B1 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00017517;  // 000174BA jz 0x00017517
    Push(c, c.edi);  // 000174BC push edi
    c.edi = R32(0x8D20E8u);  // 000174BD mov edi, [0x008D20E8]
    if (c.edi != 0) {  // 000174C5 jz 0x00017500
        Push(c, 0x0u);  // 000174C7 push 0x00
        c.ecx = c.esp + 0x14u;  // 000174C9 lea ecx, [esp+0x14]
        CallAt(c, 0x0011D5D0, 0x000174D2);  // 000174CD call 0x0011D5D0
        c.eax = c.esp + 0x10u;  // 000174D2 lea eax, [esp+0x10]
        Push(c, c.eax);  // 000174D6 push eax
        Push(c, 0x2F8u);  // 000174D7 push 0x2F8
        Push(c, c.esi);  // 000174DC push esi
        CallAt(c, c.edi, 0x000174DF);  // 000174DD call edi
        c.esi = R32(c.esp + 0x18u);  // 000174DF mov esi, [esp+0x18]
        c.esp = c.esp + 0xCu;  // 000174E3 add esp, 0x0C
        c.ecx = c.esp + 0x10u;  // 000174E6 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 000174EA push ecx
        c.ecx = c.esi;  // 000174EB mov ecx, esi
        CallAt(c, 0x0011D5E0, 0x000174F2);  // 000174ED call 0x0011D5E0
        c.ecx = c.esp + 0x10u;  // 000174F2 lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x000174FB);  // 000174F6 call 0x0011D640
        c.edi = Pop(c);  // 000174FB pop edi
        c.eax = c.esi;  // 000174FC mov eax, esi
        c.esi = Pop(c);  // 000174FE pop esi
        return Ret(c);  // 000174FF ret
    }
    c.esi = c.esi + 0x2F8u;  // 00017500 add esi, 0x2F8
    Push(c, c.esi);  // 00017506 push esi
    c.esi = R32(c.esp + 0x10u);  // 00017507 mov esi, [esp+0x10]
    c.ecx = c.esi;  // 0001750B mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x00017512);  // 0001750D call 0x0011D5E0
    c.edi = Pop(c);  // 00017512 pop edi
    c.eax = c.esi;  // 00017513 mov eax, esi
    c.esi = Pop(c);  // 00017515 pop esi
    return Ret(c);  // 00017516 ret
loc_00017517:
    c.esi = R32(c.esp + 0x8u);  // 00017517 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 0001751B push 0x00
    c.ecx = c.esi;  // 0001751D mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x00017524);  // 0001751F call 0x0011D5D0
    c.eax = c.esi;  // 00017524 mov eax, esi
    c.esi = Pop(c);  // 00017526 pop esi
    return Ret(c);  // 00017527 ret
}

// EntSetFloat_17530 (00017530): as ENT_SET_FLOAT(00017530, true, 0, 0x008D20E8, 0x384, 0x0001757A) was
void EntSetFloat_17530(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00017530 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00017534 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017536 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001758C;  // 00017540 jnl 0x0001758C
    Push(c, c.esi);  // 00017542 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00017543 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 0001754A mov edx, ecx
    c.edx = c.edx >> 12u;  // 0001754C shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00017551 pop esi
    if (ua != ub) goto loc_0001758C;  // 00017552 jnz 0x0001758C
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00017554 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001758C;  // 0001755D jz 0x0001758C
    if (c.ecx == 0) goto loc_0001758C;  // 00017561 jz 0x0001758C
    c.ecx = R32(0x8D20E8u);  // 00017563 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001756B jz 0x0001757E
        c.edx = c.esp + 0x8u;  // 0001756D lea edx, [esp+0x08]
        Push(c, c.edx);  // 00017571 push edx
        Push(c, 0x384u);  // 00017572 push 0x384
        Push(c, c.eax);  // 00017577 push eax
        CallAt(c, c.ecx, 0x0001757A);  // 00017578 call ecx
        c.esp = c.esp + 0xCu;  // 0001757A add esp, 0x0C
        return Ret(c);  // 0001757D ret
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0001757E movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x384u, c.xmm[0].u[0]);  // 00017584 movss [eax+0x384], xmm0
loc_0001758C:
    return Ret(c);  // 0001758C ret
}

// EntGetFloat_17590 (00017590): as ENT_GET_FLOAT(00017590, 0, 0x008D20E8, 0x384, 0x000175D2) was
void EntGetFloat_17590(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00017590 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00017594 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017596 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_000175E1;  // 000175A0 jnl 0x000175E1
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 000175A2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 000175A9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_000175E1;  // 000175AE jnz 0x000175E1
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 000175B0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_000175E1;  // 000175B9 jz 0x000175E1
    c.ecx = R32(0x8D20E8u);  // 000175BB mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 000175C3 jz 0x000175DA
        c.edx = c.esp + 0x4u;  // 000175C5 lea edx, [esp+0x04]
        Push(c, c.edx);  // 000175C9 push edx
        Push(c, 0x384u);  // 000175CA push 0x384
        Push(c, c.eax);  // 000175CF push eax
        CallAt(c, c.ecx, 0x000175D2);  // 000175D0 call ecx
        x87_push(c, double(F(c.esp + 0x10u)));  // 000175D2 fld [esp+0x10]
        c.esp = c.esp + 0xCu;  // 000175D6 add esp, 0x0C
        return Ret(c);  // 000175D9 ret
    }
    x87_push(c, double(F(c.eax + 0x384u)));  // 000175DA fld [eax+0x384]
    return Ret(c);  // 000175E0 ret
loc_000175E1:
    x87_push(c, double(F(0x83EAFCu)));  // 000175E1 fld [0x0083EAFC]
    return Ret(c);  // 000175E7 ret
}

// EntSetFloat_175F0 (000175F0): as ENT_SET_FLOAT(000175F0, true, 0, 0x008D20E8, 0x388, 0x0001763A) was
void EntSetFloat_175F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 000175F0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 000175F4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 000175F6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001764C;  // 00017600 jnl 0x0001764C
    Push(c, c.esi);  // 00017602 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00017603 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 0001760A mov edx, ecx
    c.edx = c.edx >> 12u;  // 0001760C shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00017611 pop esi
    if (ua != ub) goto loc_0001764C;  // 00017612 jnz 0x0001764C
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00017614 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001764C;  // 0001761D jz 0x0001764C
    if (c.ecx == 0) goto loc_0001764C;  // 00017621 jz 0x0001764C
    c.ecx = R32(0x8D20E8u);  // 00017623 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001762B jz 0x0001763E
        c.edx = c.esp + 0x8u;  // 0001762D lea edx, [esp+0x08]
        Push(c, c.edx);  // 00017631 push edx
        Push(c, 0x388u);  // 00017632 push 0x388
        Push(c, c.eax);  // 00017637 push eax
        CallAt(c, c.ecx, 0x0001763A);  // 00017638 call ecx
        c.esp = c.esp + 0xCu;  // 0001763A add esp, 0x0C
        return Ret(c);  // 0001763D ret
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0001763E movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x388u, c.xmm[0].u[0]);  // 00017644 movss [eax+0x388], xmm0
loc_0001764C:
    return Ret(c);  // 0001764C ret
}

// EntGetFloat_17650 (00017650): as ENT_GET_FLOAT(00017650, 0, 0x008D20E8, 0x388, 0x00017692) was
void EntGetFloat_17650(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00017650 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00017654 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017656 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_000176A1;  // 00017660 jnl 0x000176A1
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00017662 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00017669 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_000176A1;  // 0001766E jnz 0x000176A1
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00017670 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_000176A1;  // 00017679 jz 0x000176A1
    c.ecx = R32(0x8D20E8u);  // 0001767B mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00017683 jz 0x0001769A
        c.edx = c.esp + 0x4u;  // 00017685 lea edx, [esp+0x04]
        Push(c, c.edx);  // 00017689 push edx
        Push(c, 0x388u);  // 0001768A push 0x388
        Push(c, c.eax);  // 0001768F push eax
        CallAt(c, c.ecx, 0x00017692);  // 00017690 call ecx
        x87_push(c, double(F(c.esp + 0x10u)));  // 00017692 fld [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00017696 add esp, 0x0C
        return Ret(c);  // 00017699 ret
    }
    x87_push(c, double(F(c.eax + 0x388u)));  // 0001769A fld [eax+0x388]
    return Ret(c);  // 000176A0 ret
loc_000176A1:
    x87_push(c, double(F(0x83EAFCu)));  // 000176A1 fld [0x0083EAFC]
    return Ret(c);  // 000176A7 ret
}

// EntSetInt_176B0 (000176B0): as ENT_SET_INT(000176B0, true, 0, 0x008D20E8, 0x370, 0x000176FA) was
void EntSetInt_176B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 000176B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 000176B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 000176B6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00017708;  // 000176C0 jnl 0x00017708
    Push(c, c.esi);  // 000176C2 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 000176C3 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 000176CA mov edx, ecx
    c.edx = c.edx >> 12u;  // 000176CC shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 000176D1 pop esi
    if (ua != ub) goto loc_00017708;  // 000176D2 jnz 0x00017708
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 000176D4 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00017708;  // 000176DD jz 0x00017708
    if (c.ecx == 0) goto loc_00017708;  // 000176E1 jz 0x00017708
    c.ecx = R32(0x8D20E8u);  // 000176E3 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 000176EB jz 0x000176FE
        c.edx = c.esp + 0x8u;  // 000176ED lea edx, [esp+0x08]
        Push(c, c.edx);  // 000176F1 push edx
        Push(c, 0x370u);  // 000176F2 push 0x370
        Push(c, c.eax);  // 000176F7 push eax
        CallAt(c, c.ecx, 0x000176FA);  // 000176F8 call ecx
        c.esp = c.esp + 0xCu;  // 000176FA add esp, 0x0C
        return Ret(c);  // 000176FD ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 000176FE mov ecx, [esp+0x08]
    W32(c.eax + 0x370u, c.ecx);  // 00017702 mov [eax+0x370], ecx
loc_00017708:
    return Ret(c);  // 00017708 ret
}

// EntGetInt_17710 (00017710): as ENT_GET_INT(00017710, 0, 0x008D20E8, 0x370, 0x00017752) was
void EntGetInt_17710(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00017710 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00017714 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017716 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00017761;  // 00017720 jnl 0x00017761
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00017722 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00017729 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00017761;  // 0001772E jnz 0x00017761
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00017730 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00017761;  // 00017739 jz 0x00017761
    c.ecx = R32(0x8D20E8u);  // 0001773B mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00017743 jz 0x0001775A
        c.edx = c.esp + 0x4u;  // 00017745 lea edx, [esp+0x04]
        Push(c, c.edx);  // 00017749 push edx
        Push(c, 0x370u);  // 0001774A push 0x370
        Push(c, c.eax);  // 0001774F push eax
        CallAt(c, c.ecx, 0x00017752);  // 00017750 call ecx
        c.eax = R32(c.esp + 0x10u);  // 00017752 mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00017756 add esp, 0x0C
        return Ret(c);  // 00017759 ret
    }
    c.eax = R32(c.eax + 0x370u);  // 0001775A mov eax, [eax+0x370]
    return Ret(c);  // 00017760 ret
loc_00017761:
    c.eax = 0u;  // 00017761 xor eax, eax
    return Ret(c);  // 00017763 ret
}

// EntSetInt_17770 (00017770): as ENT_SET_INT(00017770, true, 0, 0x008D20F4, 0x350, 0x000177BA) was
void EntSetInt_17770(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00017770 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00017774 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017776 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_000177C8;  // 00017780 jnl 0x000177C8
    Push(c, c.esi);  // 00017782 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00017783 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 0001778A mov edx, ecx
    c.edx = c.edx >> 12u;  // 0001778C shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00017791 pop esi
    if (ua != ub) goto loc_000177C8;  // 00017792 jnz 0x000177C8
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00017794 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_000177C8;  // 0001779D jz 0x000177C8
    if (c.ecx == 0) goto loc_000177C8;  // 000177A1 jz 0x000177C8
    c.ecx = R32(0x8D20F4u);  // 000177A3 mov ecx, [0x008D20F4]
    if (c.ecx != 0) {  // 000177AB jz 0x000177BE
        c.edx = c.esp + 0x8u;  // 000177AD lea edx, [esp+0x08]
        Push(c, c.edx);  // 000177B1 push edx
        Push(c, 0x350u);  // 000177B2 push 0x350
        Push(c, c.eax);  // 000177B7 push eax
        CallAt(c, c.ecx, 0x000177BA);  // 000177B8 call ecx
        c.esp = c.esp + 0xCu;  // 000177BA add esp, 0x0C
        return Ret(c);  // 000177BD ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 000177BE mov ecx, [esp+0x08]
    W32(c.eax + 0x350u, c.ecx);  // 000177C2 mov [eax+0x350], ecx
loc_000177C8:
    return Ret(c);  // 000177C8 ret
}

// EntGetInt_177D0 (000177D0): as ENT_GET_INT(000177D0, 0, 0x008D20E8, 0x350, 0x00017812) was
void EntGetInt_177D0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000177D0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 000177D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 000177D6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00017821;  // 000177E0 jnl 0x00017821
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 000177E2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 000177E9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00017821;  // 000177EE jnz 0x00017821
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 000177F0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00017821;  // 000177F9 jz 0x00017821
    c.ecx = R32(0x8D20E8u);  // 000177FB mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00017803 jz 0x0001781A
        c.edx = c.esp + 0x4u;  // 00017805 lea edx, [esp+0x04]
        Push(c, c.edx);  // 00017809 push edx
        Push(c, 0x350u);  // 0001780A push 0x350
        Push(c, c.eax);  // 0001780F push eax
        CallAt(c, c.ecx, 0x00017812);  // 00017810 call ecx
        c.eax = R32(c.esp + 0x10u);  // 00017812 mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00017816 add esp, 0x0C
        return Ret(c);  // 00017819 ret
    }
    c.eax = R32(c.eax + 0x350u);  // 0001781A mov eax, [eax+0x350]
    return Ret(c);  // 00017820 ret
loc_00017821:
    c.eax = 0u;  // 00017821 xor eax, eax
    return Ret(c);  // 00017823 ret
}

// EntSetInt_17830 (00017830): as ENT_SET_INT(00017830, true, 0, 0x008D20E8, 0x358, 0x0001787A) was
void EntSetInt_17830(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00017830 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00017834 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017836 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00017888;  // 00017840 jnl 0x00017888
    Push(c, c.esi);  // 00017842 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00017843 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 0001784A mov edx, ecx
    c.edx = c.edx >> 12u;  // 0001784C shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00017851 pop esi
    if (ua != ub) goto loc_00017888;  // 00017852 jnz 0x00017888
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00017854 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00017888;  // 0001785D jz 0x00017888
    if (c.ecx == 0) goto loc_00017888;  // 00017861 jz 0x00017888
    c.ecx = R32(0x8D20E8u);  // 00017863 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001786B jz 0x0001787E
        c.edx = c.esp + 0x8u;  // 0001786D lea edx, [esp+0x08]
        Push(c, c.edx);  // 00017871 push edx
        Push(c, 0x358u);  // 00017872 push 0x358
        Push(c, c.eax);  // 00017877 push eax
        CallAt(c, c.ecx, 0x0001787A);  // 00017878 call ecx
        c.esp = c.esp + 0xCu;  // 0001787A add esp, 0x0C
        return Ret(c);  // 0001787D ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 0001787E mov ecx, [esp+0x08]
    W32(c.eax + 0x358u, c.ecx);  // 00017882 mov [eax+0x358], ecx
loc_00017888:
    return Ret(c);  // 00017888 ret
}

// EntGetInt_17890 (00017890): as ENT_GET_INT(00017890, 0, 0x008D20E8, 0x358, 0x000178D2) was
void EntGetInt_17890(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00017890 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00017894 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017896 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_000178E1;  // 000178A0 jnl 0x000178E1
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 000178A2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 000178A9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_000178E1;  // 000178AE jnz 0x000178E1
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 000178B0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_000178E1;  // 000178B9 jz 0x000178E1
    c.ecx = R32(0x8D20E8u);  // 000178BB mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 000178C3 jz 0x000178DA
        c.edx = c.esp + 0x4u;  // 000178C5 lea edx, [esp+0x04]
        Push(c, c.edx);  // 000178C9 push edx
        Push(c, 0x358u);  // 000178CA push 0x358
        Push(c, c.eax);  // 000178CF push eax
        CallAt(c, c.ecx, 0x000178D2);  // 000178D0 call ecx
        c.eax = R32(c.esp + 0x10u);  // 000178D2 mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 000178D6 add esp, 0x0C
        return Ret(c);  // 000178D9 ret
    }
    c.eax = R32(c.eax + 0x358u);  // 000178DA mov eax, [eax+0x358]
    return Ret(c);  // 000178E0 ret
loc_000178E1:
    c.eax = 0u;  // 000178E1 xor eax, eax
    return Ret(c);  // 000178E3 ret
}

// EntSetVec_178F0 (000178F0): as ENT_SET_VEC(000178F0, true, 0, 0x008D20F8, 0x150, 0x0001793A) was
void EntSetVec_178F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 000178F0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 000178F4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 000178F6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00017957;  // 00017900 jnl 0x00017957
    Push(c, c.esi);  // 00017902 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00017903 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 0001790A mov edx, ecx
    c.edx = c.edx >> 12u;  // 0001790C shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00017911 pop esi
    if (ua != ub) goto loc_00017957;  // 00017912 jnz 0x00017957
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00017914 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00017957;  // 0001791D jz 0x00017957
    if (c.ecx == 0) goto loc_00017957;  // 00017921 jz 0x00017957
    c.ecx = R32(0x8D20F8u);  // 00017923 mov ecx, [0x008D20F8]
    if (c.ecx != 0) {  // 0001792B jz 0x0001793E
        c.edx = c.esp + 0x8u;  // 0001792D lea edx, [esp+0x08]
        Push(c, c.edx);  // 00017931 push edx
        Push(c, 0x150u);  // 00017932 push 0x150
        Push(c, c.eax);  // 00017937 push eax
        CallAt(c, c.ecx, 0x0001793A);  // 00017938 call ecx
        c.esp = c.esp + 0xCu;  // 0001793A add esp, 0x0C
        return Ret(c);  // 0001793D ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 0001793E mov ecx, [esp+0x08]
    c.eax = c.eax + 0x150u;  // 00017942 add eax, 0x150
    W32(c.eax, c.ecx);  // 00017947 mov [eax], ecx
    c.edx = R32(c.esp + 0xCu);  // 00017949 mov edx, [esp+0x0C]
    W32(c.eax + 0x4u, c.edx);  // 0001794D mov [eax+0x04], edx
    c.ecx = R32(c.esp + 0x10u);  // 00017950 mov ecx, [esp+0x10]
    W32(c.eax + 0x8u, c.ecx);  // 00017954 mov [eax+0x08], ecx
loc_00017957:
    return Ret(c);  // 00017957 ret
}

// EntGetVec_17960 (00017960): as ENT_GET_VEC(00017960, 0, 0x008D20E8, 0x150, 0x000179C2) was
void EntGetVec_17960(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 00017960 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 00017964 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017966 and eax, 0xFFF
    c.esp = c.esp - 0xCu;  // 0001796B sub esp, 0x0C
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00017A05;  // 00017973 jnl 0x00017A05
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00017979 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00017980 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00017A05;  // 00017985 jnz 0x00017A05
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00017987 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00017A05;  // 00017990 jz 0x00017A05
    c.ecx = R32(0x8D20E8u);  // 00017992 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001799A jz 0x000179E3
        LoadSS(c, 0, R32(0x922EB8u));  // 0001799C movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp;  // 000179A4 lea edx, [esp]
        Push(c, c.edx);  // 000179A7 push edx
        Push(c, 0x150u);  // 000179A8 push 0x150
        Push(c, c.eax);  // 000179AD push eax
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000179AE movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000179B4 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000179BA movss [esp+0x14], xmm0
        CallAt(c, c.ecx, 0x000179C2);  // 000179C0 call ecx
        c.eax = R32(c.esp + 0x1Cu);  // 000179C2 mov eax, [esp+0x1C]
        c.edx = R32(c.esp + 0xCu);  // 000179C6 mov edx, [esp+0x0C]
        c.ecx = c.eax;  // 000179CA mov ecx, eax
        W32(c.ecx, c.edx);  // 000179CC mov [ecx], edx
        c.edx = R32(c.esp + 0x10u);  // 000179CE mov edx, [esp+0x10]
        W32(c.ecx + 0x4u, c.edx);  // 000179D2 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x14u);  // 000179D5 mov edx, [esp+0x14]
        c.esp = c.esp + 0xCu;  // 000179D9 add esp, 0x0C
        W32(c.ecx + 0x8u, c.edx);  // 000179DC mov [ecx+0x08], edx
        c.esp = c.esp + 0xCu;  // 000179DF add esp, 0x0C
        return Ret(c);  // 000179E2 ret
    }
    c.ecx = c.eax + 0x150u;  // 000179E3 lea ecx, [eax+0x150]
    c.eax = R32(c.esp + 0x10u);  // 000179E9 mov eax, [esp+0x10]
    Push(c, c.esi);  // 000179ED push esi
    c.esi = R32(c.ecx);  // 000179EE mov esi, [ecx]
    c.edx = c.eax;  // 000179F0 mov edx, eax
    W32(c.edx, c.esi);  // 000179F2 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 000179F4 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 000179F7 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 000179FA mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 000179FD mov [edx+0x08], ecx
    c.esi = Pop(c);  // 00017A00 pop esi
    c.esp = c.esp + 0xCu;  // 00017A01 add esp, 0x0C
    return Ret(c);  // 00017A04 ret
loc_00017A05:
    c.eax = R32(c.esp + 0x10u);  // 00017A05 mov eax, [esp+0x10]
    LoadSS(c, 0, R32(0x922EB8u));  // 00017A09 movss xmm0, dword ptr [0x00922EB8]
    W32(c.eax, c.xmm[0].u[0]);  // 00017A11 movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00017A15 movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00017A1A movss [eax+0x08], xmm0
    c.esp = c.esp + 0xCu;  // 00017A1F add esp, 0x0C
    return Ret(c);  // 00017A22 ret
}

// EntSetVec_17A30 (00017A30): as ENT_SET_VEC(00017A30, true, 0, 0x008D20E8, 0x390, 0x00017A7A) was
void EntSetVec_17A30(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00017A30 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00017A34 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017A36 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00017A97;  // 00017A40 jnl 0x00017A97
    Push(c, c.esi);  // 00017A42 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00017A43 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 00017A4A mov edx, ecx
    c.edx = c.edx >> 12u;  // 00017A4C shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00017A51 pop esi
    if (ua != ub) goto loc_00017A97;  // 00017A52 jnz 0x00017A97
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00017A54 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00017A97;  // 00017A5D jz 0x00017A97
    if (c.ecx == 0) goto loc_00017A97;  // 00017A61 jz 0x00017A97
    c.ecx = R32(0x8D20E8u);  // 00017A63 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00017A6B jz 0x00017A7E
        c.edx = c.esp + 0x8u;  // 00017A6D lea edx, [esp+0x08]
        Push(c, c.edx);  // 00017A71 push edx
        Push(c, 0x390u);  // 00017A72 push 0x390
        Push(c, c.eax);  // 00017A77 push eax
        CallAt(c, c.ecx, 0x00017A7A);  // 00017A78 call ecx
        c.esp = c.esp + 0xCu;  // 00017A7A add esp, 0x0C
        return Ret(c);  // 00017A7D ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 00017A7E mov ecx, [esp+0x08]
    c.eax = c.eax + 0x390u;  // 00017A82 add eax, 0x390
    W32(c.eax, c.ecx);  // 00017A87 mov [eax], ecx
    c.edx = R32(c.esp + 0xCu);  // 00017A89 mov edx, [esp+0x0C]
    W32(c.eax + 0x4u, c.edx);  // 00017A8D mov [eax+0x04], edx
    c.ecx = R32(c.esp + 0x10u);  // 00017A90 mov ecx, [esp+0x10]
    W32(c.eax + 0x8u, c.ecx);  // 00017A94 mov [eax+0x08], ecx
loc_00017A97:
    return Ret(c);  // 00017A97 ret
}

// EntGetVec_17AA0 (00017AA0): as ENT_GET_VEC(00017AA0, 0, 0x008D20E8, 0x390, 0x00017B02) was
void EntGetVec_17AA0(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 00017AA0 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 00017AA4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017AA6 and eax, 0xFFF
    c.esp = c.esp - 0xCu;  // 00017AAB sub esp, 0x0C
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00017B45;  // 00017AB3 jnl 0x00017B45
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00017AB9 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00017AC0 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00017B45;  // 00017AC5 jnz 0x00017B45
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00017AC7 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00017B45;  // 00017AD0 jz 0x00017B45
    c.ecx = R32(0x8D20E8u);  // 00017AD2 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00017ADA jz 0x00017B23
        LoadSS(c, 0, R32(0x922EB8u));  // 00017ADC movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp;  // 00017AE4 lea edx, [esp]
        Push(c, c.edx);  // 00017AE7 push edx
        Push(c, 0x390u);  // 00017AE8 push 0x390
        Push(c, c.eax);  // 00017AED push eax
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00017AEE movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00017AF4 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00017AFA movss [esp+0x14], xmm0
        CallAt(c, c.ecx, 0x00017B02);  // 00017B00 call ecx
        c.eax = R32(c.esp + 0x1Cu);  // 00017B02 mov eax, [esp+0x1C]
        c.edx = R32(c.esp + 0xCu);  // 00017B06 mov edx, [esp+0x0C]
        c.ecx = c.eax;  // 00017B0A mov ecx, eax
        W32(c.ecx, c.edx);  // 00017B0C mov [ecx], edx
        c.edx = R32(c.esp + 0x10u);  // 00017B0E mov edx, [esp+0x10]
        W32(c.ecx + 0x4u, c.edx);  // 00017B12 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x14u);  // 00017B15 mov edx, [esp+0x14]
        c.esp = c.esp + 0xCu;  // 00017B19 add esp, 0x0C
        W32(c.ecx + 0x8u, c.edx);  // 00017B1C mov [ecx+0x08], edx
        c.esp = c.esp + 0xCu;  // 00017B1F add esp, 0x0C
        return Ret(c);  // 00017B22 ret
    }
    c.ecx = c.eax + 0x390u;  // 00017B23 lea ecx, [eax+0x390]
    c.eax = R32(c.esp + 0x10u);  // 00017B29 mov eax, [esp+0x10]
    Push(c, c.esi);  // 00017B2D push esi
    c.esi = R32(c.ecx);  // 00017B2E mov esi, [ecx]
    c.edx = c.eax;  // 00017B30 mov edx, eax
    W32(c.edx, c.esi);  // 00017B32 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 00017B34 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00017B37 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 00017B3A mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00017B3D mov [edx+0x08], ecx
    c.esi = Pop(c);  // 00017B40 pop esi
    c.esp = c.esp + 0xCu;  // 00017B41 add esp, 0x0C
    return Ret(c);  // 00017B44 ret
loc_00017B45:
    c.eax = R32(c.esp + 0x10u);  // 00017B45 mov eax, [esp+0x10]
    LoadSS(c, 0, R32(0x922EB8u));  // 00017B49 movss xmm0, dword ptr [0x00922EB8]
    W32(c.eax, c.xmm[0].u[0]);  // 00017B51 movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00017B55 movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00017B5A movss [eax+0x08], xmm0
    c.esp = c.esp + 0xCu;  // 00017B5F add esp, 0x0C
    return Ret(c);  // 00017B62 ret
}

// EntSetFloat_17B70 (00017B70): as ENT_SET_FLOAT(00017B70, true, 0, 0x008D20E8, 0x2F4, 0x00017BBA) was
void EntSetFloat_17B70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00017B70 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00017B74 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017B76 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00017BCC;  // 00017B80 jnl 0x00017BCC
    Push(c, c.esi);  // 00017B82 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00017B83 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 00017B8A mov edx, ecx
    c.edx = c.edx >> 12u;  // 00017B8C shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00017B91 pop esi
    if (ua != ub) goto loc_00017BCC;  // 00017B92 jnz 0x00017BCC
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00017B94 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00017BCC;  // 00017B9D jz 0x00017BCC
    if (c.ecx == 0) goto loc_00017BCC;  // 00017BA1 jz 0x00017BCC
    c.ecx = R32(0x8D20E8u);  // 00017BA3 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00017BAB jz 0x00017BBE
        c.edx = c.esp + 0x8u;  // 00017BAD lea edx, [esp+0x08]
        Push(c, c.edx);  // 00017BB1 push edx
        Push(c, 0x2F4u);  // 00017BB2 push 0x2F4
        Push(c, c.eax);  // 00017BB7 push eax
        CallAt(c, c.ecx, 0x00017BBA);  // 00017BB8 call ecx
        c.esp = c.esp + 0xCu;  // 00017BBA add esp, 0x0C
        return Ret(c);  // 00017BBD ret
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00017BBE movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x2F4u, c.xmm[0].u[0]);  // 00017BC4 movss [eax+0x2F4], xmm0
loc_00017BCC:
    return Ret(c);  // 00017BCC ret
}

// EntGetFloat_17BD0 (00017BD0): as ENT_GET_FLOAT(00017BD0, 0, 0x008D20E8, 0x2F4, 0x00017C12) was
void EntGetFloat_17BD0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00017BD0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00017BD4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017BD6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00017C21;  // 00017BE0 jnl 0x00017C21
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00017BE2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00017BE9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00017C21;  // 00017BEE jnz 0x00017C21
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00017BF0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00017C21;  // 00017BF9 jz 0x00017C21
    c.ecx = R32(0x8D20E8u);  // 00017BFB mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00017C03 jz 0x00017C1A
        c.edx = c.esp + 0x4u;  // 00017C05 lea edx, [esp+0x04]
        Push(c, c.edx);  // 00017C09 push edx
        Push(c, 0x2F4u);  // 00017C0A push 0x2F4
        Push(c, c.eax);  // 00017C0F push eax
        CallAt(c, c.ecx, 0x00017C12);  // 00017C10 call ecx
        x87_push(c, double(F(c.esp + 0x10u)));  // 00017C12 fld [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00017C16 add esp, 0x0C
        return Ret(c);  // 00017C19 ret
    }
    x87_push(c, double(F(c.eax + 0x2F4u)));  // 00017C1A fld [eax+0x2F4]
    return Ret(c);  // 00017C20 ret
loc_00017C21:
    x87_push(c, double(F(0x83EAFCu)));  // 00017C21 fld [0x0083EAFC]
    return Ret(c);  // 00017C27 ret
}

// EntSetInt_17C30 (00017C30): as ENT_SET_INT(00017C30, true, 0, 0x008D20E8, 0x3B4, 0x00017C7A) was
void EntSetInt_17C30(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00017C30 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00017C34 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017C36 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00017C88;  // 00017C40 jnl 0x00017C88
    Push(c, c.esi);  // 00017C42 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00017C43 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 00017C4A mov edx, ecx
    c.edx = c.edx >> 12u;  // 00017C4C shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00017C51 pop esi
    if (ua != ub) goto loc_00017C88;  // 00017C52 jnz 0x00017C88
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00017C54 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00017C88;  // 00017C5D jz 0x00017C88
    if (c.ecx == 0) goto loc_00017C88;  // 00017C61 jz 0x00017C88
    c.ecx = R32(0x8D20E8u);  // 00017C63 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00017C6B jz 0x00017C7E
        c.edx = c.esp + 0x8u;  // 00017C6D lea edx, [esp+0x08]
        Push(c, c.edx);  // 00017C71 push edx
        Push(c, 0x3B4u);  // 00017C72 push 0x3B4
        Push(c, c.eax);  // 00017C77 push eax
        CallAt(c, c.ecx, 0x00017C7A);  // 00017C78 call ecx
        c.esp = c.esp + 0xCu;  // 00017C7A add esp, 0x0C
        return Ret(c);  // 00017C7D ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 00017C7E mov ecx, [esp+0x08]
    W32(c.eax + 0x3B4u, c.ecx);  // 00017C82 mov [eax+0x3B4], ecx
loc_00017C88:
    return Ret(c);  // 00017C88 ret
}

// EntGetInt_17C90 (00017C90): as ENT_GET_INT(00017C90, 0, 0x008D20E8, 0x3B4, 0x00017CD2) was
void EntGetInt_17C90(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00017C90 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00017C94 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017C96 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00017CE1;  // 00017CA0 jnl 0x00017CE1
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00017CA2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00017CA9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00017CE1;  // 00017CAE jnz 0x00017CE1
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00017CB0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00017CE1;  // 00017CB9 jz 0x00017CE1
    c.ecx = R32(0x8D20E8u);  // 00017CBB mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00017CC3 jz 0x00017CDA
        c.edx = c.esp + 0x4u;  // 00017CC5 lea edx, [esp+0x04]
        Push(c, c.edx);  // 00017CC9 push edx
        Push(c, 0x3B4u);  // 00017CCA push 0x3B4
        Push(c, c.eax);  // 00017CCF push eax
        CallAt(c, c.ecx, 0x00017CD2);  // 00017CD0 call ecx
        c.eax = R32(c.esp + 0x10u);  // 00017CD2 mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00017CD6 add esp, 0x0C
        return Ret(c);  // 00017CD9 ret
    }
    c.eax = R32(c.eax + 0x3B4u);  // 00017CDA mov eax, [eax+0x3B4]
    return Ret(c);  // 00017CE0 ret
loc_00017CE1:
    c.eax = 0u;  // 00017CE1 xor eax, eax
    return Ret(c);  // 00017CE3 ret
}

// EntSetFloat_17CF0 (00017CF0): as ENT_SET_FLOAT(00017CF0, true, 0, 0x008D20E8, 0x38C, 0x00017D3A) was
void EntSetFloat_17CF0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00017CF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00017CF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017CF6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00017D4C;  // 00017D00 jnl 0x00017D4C
    Push(c, c.esi);  // 00017D02 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00017D03 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 00017D0A mov edx, ecx
    c.edx = c.edx >> 12u;  // 00017D0C shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00017D11 pop esi
    if (ua != ub) goto loc_00017D4C;  // 00017D12 jnz 0x00017D4C
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00017D14 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00017D4C;  // 00017D1D jz 0x00017D4C
    if (c.ecx == 0) goto loc_00017D4C;  // 00017D21 jz 0x00017D4C
    c.ecx = R32(0x8D20E8u);  // 00017D23 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00017D2B jz 0x00017D3E
        c.edx = c.esp + 0x8u;  // 00017D2D lea edx, [esp+0x08]
        Push(c, c.edx);  // 00017D31 push edx
        Push(c, 0x38Cu);  // 00017D32 push 0x38C
        Push(c, c.eax);  // 00017D37 push eax
        CallAt(c, c.ecx, 0x00017D3A);  // 00017D38 call ecx
        c.esp = c.esp + 0xCu;  // 00017D3A add esp, 0x0C
        return Ret(c);  // 00017D3D ret
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00017D3E movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x38Cu, c.xmm[0].u[0]);  // 00017D44 movss [eax+0x38C], xmm0
loc_00017D4C:
    return Ret(c);  // 00017D4C ret
}

// EntGetFloat_17D50 (00017D50): as ENT_GET_FLOAT(00017D50, 0, 0x008D20E8, 0x38C, 0x00017D92) was
void EntGetFloat_17D50(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00017D50 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00017D54 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017D56 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00017DA1;  // 00017D60 jnl 0x00017DA1
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00017D62 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00017D69 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00017DA1;  // 00017D6E jnz 0x00017DA1
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00017D70 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00017DA1;  // 00017D79 jz 0x00017DA1
    c.ecx = R32(0x8D20E8u);  // 00017D7B mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00017D83 jz 0x00017D9A
        c.edx = c.esp + 0x4u;  // 00017D85 lea edx, [esp+0x04]
        Push(c, c.edx);  // 00017D89 push edx
        Push(c, 0x38Cu);  // 00017D8A push 0x38C
        Push(c, c.eax);  // 00017D8F push eax
        CallAt(c, c.ecx, 0x00017D92);  // 00017D90 call ecx
        x87_push(c, double(F(c.esp + 0x10u)));  // 00017D92 fld [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00017D96 add esp, 0x0C
        return Ret(c);  // 00017D99 ret
    }
    x87_push(c, double(F(c.eax + 0x38Cu)));  // 00017D9A fld [eax+0x38C]
    return Ret(c);  // 00017DA0 ret
loc_00017DA1:
    x87_push(c, double(F(0x83EAFCu)));  // 00017DA1 fld [0x0083EAFC]
    return Ret(c);  // 00017DA7 ret
}

// EntSetString_17DB0 (00017DB0): as ENT_SET_STRING(00017DB0, true, 0, 0x008D20E8, 0x3B8, 0x00017DFA, 0x00017E16) was
void EntSetString_17DB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00017DB0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00017DB4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017DB6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00017E16;  // 00017DC0 jnl 0x00017E16
    Push(c, c.esi);  // 00017DC2 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00017DC3 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 00017DCA mov edx, ecx
    c.edx = c.edx >> 12u;  // 00017DCC shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00017DD1 pop esi
    if (ua != ub) goto loc_00017E16;  // 00017DD2 jnz 0x00017E16
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00017DD4 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00017E16;  // 00017DDD jz 0x00017E16
    if (c.ecx == 0) goto loc_00017E16;  // 00017DE1 jz 0x00017E16
    c.ecx = R32(0x8D20E8u);  // 00017DE3 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00017DEB jz 0x00017E06
        c.edx = c.esp + 0x8u;  // 00017DED lea edx, [esp+0x08]
        Push(c, c.edx);  // 00017DF1 push edx
        Push(c, 0x3B8u);  // 00017DF2 push 0x3B8
        Push(c, c.eax);  // 00017DF7 push eax
        CallAt(c, c.ecx, 0x00017DFA);  // 00017DF8 call ecx
        c.esp = c.esp + 0xCu;  // 00017DFA add esp, 0x0C
        c.ecx = c.esp + 0x8u;  // 00017DFD lea ecx, [esp+0x08]
        return Jump(c, 0x0011D640);  // 00017E01 jmp 0x0011D640
    }
    c.ecx = c.esp + 0x8u;  // 00017E06 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00017E0A push ecx
    c.ecx = c.eax + 0x3B8u;  // 00017E0B lea ecx, [eax+0x3B8]
    CallAt(c, 0x0011D600, 0x00017E16);  // 00017E11 call 0x0011D600
loc_00017E16:
    c.ecx = c.esp + 0x8u;  // 00017E16 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 00017E1A jmp 0x0011D640
}

// EntGetString_17E20 (00017E20): as ENT_GET_STRING(00017E20, 0, 0x008D20E8, 0x3B8, 0x00017E62, 0x00017E6F, 0x00017E82, 0x00017E8B, 0x00017EA2, 0x00017EB4) was
void EntGetString_17E20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 00017E20 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 00017E24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017E26 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00017E30 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00017EA7;  // 00017E31 jnl 0x00017EA7
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00017E33 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00017E3A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00017EA7;  // 00017E3F jnz 0x00017EA7
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00017E41 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00017EA7;  // 00017E4A jz 0x00017EA7
    Push(c, c.edi);  // 00017E4C push edi
    c.edi = R32(0x8D20E8u);  // 00017E4D mov edi, [0x008D20E8]
    if (c.edi != 0) {  // 00017E55 jz 0x00017E90
        Push(c, 0x0u);  // 00017E57 push 0x00
        c.ecx = c.esp + 0x14u;  // 00017E59 lea ecx, [esp+0x14]
        CallAt(c, 0x0011D5D0, 0x00017E62);  // 00017E5D call 0x0011D5D0
        c.eax = c.esp + 0x10u;  // 00017E62 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00017E66 push eax
        Push(c, 0x3B8u);  // 00017E67 push 0x3B8
        Push(c, c.esi);  // 00017E6C push esi
        CallAt(c, c.edi, 0x00017E6F);  // 00017E6D call edi
        c.esi = R32(c.esp + 0x18u);  // 00017E6F mov esi, [esp+0x18]
        c.esp = c.esp + 0xCu;  // 00017E73 add esp, 0x0C
        c.ecx = c.esp + 0x10u;  // 00017E76 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00017E7A push ecx
        c.ecx = c.esi;  // 00017E7B mov ecx, esi
        CallAt(c, 0x0011D5E0, 0x00017E82);  // 00017E7D call 0x0011D5E0
        c.ecx = c.esp + 0x10u;  // 00017E82 lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x00017E8B);  // 00017E86 call 0x0011D640
        c.edi = Pop(c);  // 00017E8B pop edi
        c.eax = c.esi;  // 00017E8C mov eax, esi
        c.esi = Pop(c);  // 00017E8E pop esi
        return Ret(c);  // 00017E8F ret
    }
    c.esi = c.esi + 0x3B8u;  // 00017E90 add esi, 0x3B8
    Push(c, c.esi);  // 00017E96 push esi
    c.esi = R32(c.esp + 0x10u);  // 00017E97 mov esi, [esp+0x10]
    c.ecx = c.esi;  // 00017E9B mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x00017EA2);  // 00017E9D call 0x0011D5E0
    c.edi = Pop(c);  // 00017EA2 pop edi
    c.eax = c.esi;  // 00017EA3 mov eax, esi
    c.esi = Pop(c);  // 00017EA5 pop esi
    return Ret(c);  // 00017EA6 ret
loc_00017EA7:
    c.esi = R32(c.esp + 0x8u);  // 00017EA7 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 00017EAB push 0x00
    c.ecx = c.esi;  // 00017EAD mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x00017EB4);  // 00017EAF call 0x0011D5D0
    c.eax = c.esi;  // 00017EB4 mov eax, esi
    c.esi = Pop(c);  // 00017EB6 pop esi
    return Ret(c);  // 00017EB7 ret
}

// EntSetString_17EC0 (00017EC0): as ENT_SET_STRING(00017EC0, true, 0, 0x008D2110, 0x274, 0x00017F0A, 0x00017F26) was
void EntSetString_17EC0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00017EC0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00017EC4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017EC6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00017F26;  // 00017ED0 jnl 0x00017F26
    Push(c, c.esi);  // 00017ED2 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00017ED3 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 00017EDA mov edx, ecx
    c.edx = c.edx >> 12u;  // 00017EDC shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00017EE1 pop esi
    if (ua != ub) goto loc_00017F26;  // 00017EE2 jnz 0x00017F26
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00017EE4 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00017F26;  // 00017EED jz 0x00017F26
    if (c.ecx == 0) goto loc_00017F26;  // 00017EF1 jz 0x00017F26
    c.ecx = R32(0x8D2110u);  // 00017EF3 mov ecx, [0x008D2110]
    if (c.ecx != 0) {  // 00017EFB jz 0x00017F16
        c.edx = c.esp + 0x8u;  // 00017EFD lea edx, [esp+0x08]
        Push(c, c.edx);  // 00017F01 push edx
        Push(c, 0x274u);  // 00017F02 push 0x274
        Push(c, c.eax);  // 00017F07 push eax
        CallAt(c, c.ecx, 0x00017F0A);  // 00017F08 call ecx
        c.esp = c.esp + 0xCu;  // 00017F0A add esp, 0x0C
        c.ecx = c.esp + 0x8u;  // 00017F0D lea ecx, [esp+0x08]
        return Jump(c, 0x0011D640);  // 00017F11 jmp 0x0011D640
    }
    c.ecx = c.esp + 0x8u;  // 00017F16 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00017F1A push ecx
    c.ecx = c.eax + 0x274u;  // 00017F1B lea ecx, [eax+0x274]
    CallAt(c, 0x0011D600, 0x00017F26);  // 00017F21 call 0x0011D600
loc_00017F26:
    c.ecx = c.esp + 0x8u;  // 00017F26 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 00017F2A jmp 0x0011D640
}

// EntGetString_17F30 (00017F30): as ENT_GET_STRING(00017F30, 0, 0x008D20E8, 0x274, 0x00017F72, 0x00017F7F, 0x00017F92, 0x00017F9B, 0x00017FB2, 0x00017FC4) was
void EntGetString_17F30(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 00017F30 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 00017F34 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017F36 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00017F40 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00017FB7;  // 00017F41 jnl 0x00017FB7
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00017F43 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00017F4A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00017FB7;  // 00017F4F jnz 0x00017FB7
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00017F51 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00017FB7;  // 00017F5A jz 0x00017FB7
    Push(c, c.edi);  // 00017F5C push edi
    c.edi = R32(0x8D20E8u);  // 00017F5D mov edi, [0x008D20E8]
    if (c.edi != 0) {  // 00017F65 jz 0x00017FA0
        Push(c, 0x0u);  // 00017F67 push 0x00
        c.ecx = c.esp + 0x14u;  // 00017F69 lea ecx, [esp+0x14]
        CallAt(c, 0x0011D5D0, 0x00017F72);  // 00017F6D call 0x0011D5D0
        c.eax = c.esp + 0x10u;  // 00017F72 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00017F76 push eax
        Push(c, 0x274u);  // 00017F77 push 0x274
        Push(c, c.esi);  // 00017F7C push esi
        CallAt(c, c.edi, 0x00017F7F);  // 00017F7D call edi
        c.esi = R32(c.esp + 0x18u);  // 00017F7F mov esi, [esp+0x18]
        c.esp = c.esp + 0xCu;  // 00017F83 add esp, 0x0C
        c.ecx = c.esp + 0x10u;  // 00017F86 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00017F8A push ecx
        c.ecx = c.esi;  // 00017F8B mov ecx, esi
        CallAt(c, 0x0011D5E0, 0x00017F92);  // 00017F8D call 0x0011D5E0
        c.ecx = c.esp + 0x10u;  // 00017F92 lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x00017F9B);  // 00017F96 call 0x0011D640
        c.edi = Pop(c);  // 00017F9B pop edi
        c.eax = c.esi;  // 00017F9C mov eax, esi
        c.esi = Pop(c);  // 00017F9E pop esi
        return Ret(c);  // 00017F9F ret
    }
    c.esi = c.esi + 0x274u;  // 00017FA0 add esi, 0x274
    Push(c, c.esi);  // 00017FA6 push esi
    c.esi = R32(c.esp + 0x10u);  // 00017FA7 mov esi, [esp+0x10]
    c.ecx = c.esi;  // 00017FAB mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x00017FB2);  // 00017FAD call 0x0011D5E0
    c.edi = Pop(c);  // 00017FB2 pop edi
    c.eax = c.esi;  // 00017FB3 mov eax, esi
    c.esi = Pop(c);  // 00017FB5 pop esi
    return Ret(c);  // 00017FB6 ret
loc_00017FB7:
    c.esi = R32(c.esp + 0x8u);  // 00017FB7 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 00017FBB push 0x00
    c.ecx = c.esi;  // 00017FBD mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x00017FC4);  // 00017FBF call 0x0011D5D0
    c.eax = c.esi;  // 00017FC4 mov eax, esi
    c.esi = Pop(c);  // 00017FC6 pop esi
    return Ret(c);  // 00017FC7 ret
}

// EntSetString_17FD0 (00017FD0): as ENT_SET_STRING(00017FD0, true, 0, 0x008D2114, 0x27C, 0x0001801A, 0x00018036) was
void EntSetString_17FD0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00017FD0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00017FD4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00017FD6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018036;  // 00017FE0 jnl 0x00018036
    Push(c, c.esi);  // 00017FE2 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00017FE3 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 00017FEA mov edx, ecx
    c.edx = c.edx >> 12u;  // 00017FEC shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00017FF1 pop esi
    if (ua != ub) goto loc_00018036;  // 00017FF2 jnz 0x00018036
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00017FF4 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018036;  // 00017FFD jz 0x00018036
    if (c.ecx == 0) goto loc_00018036;  // 00018001 jz 0x00018036
    c.ecx = R32(0x8D2114u);  // 00018003 mov ecx, [0x008D2114]
    if (c.ecx != 0) {  // 0001800B jz 0x00018026
        c.edx = c.esp + 0x8u;  // 0001800D lea edx, [esp+0x08]
        Push(c, c.edx);  // 00018011 push edx
        Push(c, 0x27Cu);  // 00018012 push 0x27C
        Push(c, c.eax);  // 00018017 push eax
        CallAt(c, c.ecx, 0x0001801A);  // 00018018 call ecx
        c.esp = c.esp + 0xCu;  // 0001801A add esp, 0x0C
        c.ecx = c.esp + 0x8u;  // 0001801D lea ecx, [esp+0x08]
        return Jump(c, 0x0011D640);  // 00018021 jmp 0x0011D640
    }
    c.ecx = c.esp + 0x8u;  // 00018026 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0001802A push ecx
    c.ecx = c.eax + 0x27Cu;  // 0001802B lea ecx, [eax+0x27C]
    CallAt(c, 0x0011D600, 0x00018036);  // 00018031 call 0x0011D600
loc_00018036:
    c.ecx = c.esp + 0x8u;  // 00018036 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 0001803A jmp 0x0011D640
}

// EntGetString_18040 (00018040): as ENT_GET_STRING(00018040, 0, 0x008D20E8, 0x27C, 0x00018082, 0x0001808F, 0x000180A2, 0x000180AB, 0x000180C2, 0x000180D4) was
void EntGetString_18040(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 00018040 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 00018044 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018046 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00018050 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_000180C7;  // 00018051 jnl 0x000180C7
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00018053 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001805A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_000180C7;  // 0001805F jnz 0x000180C7
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00018061 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_000180C7;  // 0001806A jz 0x000180C7
    Push(c, c.edi);  // 0001806C push edi
    c.edi = R32(0x8D20E8u);  // 0001806D mov edi, [0x008D20E8]
    if (c.edi != 0) {  // 00018075 jz 0x000180B0
        Push(c, 0x0u);  // 00018077 push 0x00
        c.ecx = c.esp + 0x14u;  // 00018079 lea ecx, [esp+0x14]
        CallAt(c, 0x0011D5D0, 0x00018082);  // 0001807D call 0x0011D5D0
        c.eax = c.esp + 0x10u;  // 00018082 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00018086 push eax
        Push(c, 0x27Cu);  // 00018087 push 0x27C
        Push(c, c.esi);  // 0001808C push esi
        CallAt(c, c.edi, 0x0001808F);  // 0001808D call edi
        c.esi = R32(c.esp + 0x18u);  // 0001808F mov esi, [esp+0x18]
        c.esp = c.esp + 0xCu;  // 00018093 add esp, 0x0C
        c.ecx = c.esp + 0x10u;  // 00018096 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0001809A push ecx
        c.ecx = c.esi;  // 0001809B mov ecx, esi
        CallAt(c, 0x0011D5E0, 0x000180A2);  // 0001809D call 0x0011D5E0
        c.ecx = c.esp + 0x10u;  // 000180A2 lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x000180AB);  // 000180A6 call 0x0011D640
        c.edi = Pop(c);  // 000180AB pop edi
        c.eax = c.esi;  // 000180AC mov eax, esi
        c.esi = Pop(c);  // 000180AE pop esi
        return Ret(c);  // 000180AF ret
    }
    c.esi = c.esi + 0x27Cu;  // 000180B0 add esi, 0x27C
    Push(c, c.esi);  // 000180B6 push esi
    c.esi = R32(c.esp + 0x10u);  // 000180B7 mov esi, [esp+0x10]
    c.ecx = c.esi;  // 000180BB mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x000180C2);  // 000180BD call 0x0011D5E0
    c.edi = Pop(c);  // 000180C2 pop edi
    c.eax = c.esi;  // 000180C3 mov eax, esi
    c.esi = Pop(c);  // 000180C5 pop esi
    return Ret(c);  // 000180C6 ret
loc_000180C7:
    c.esi = R32(c.esp + 0x8u);  // 000180C7 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 000180CB push 0x00
    c.ecx = c.esi;  // 000180CD mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x000180D4);  // 000180CF call 0x0011D5D0
    c.eax = c.esi;  // 000180D4 mov eax, esi
    c.esi = Pop(c);  // 000180D6 pop esi
    return Ret(c);  // 000180D7 ret
}

// EntSetInt_180E0 (000180E0): as ENT_SET_INT(000180E0, true, 0, 0x008D20E8, 0x354, 0x0001812A) was
void EntSetInt_180E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 000180E0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 000180E4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 000180E6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018138;  // 000180F0 jnl 0x00018138
    Push(c, c.esi);  // 000180F2 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 000180F3 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 000180FA mov edx, ecx
    c.edx = c.edx >> 12u;  // 000180FC shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00018101 pop esi
    if (ua != ub) goto loc_00018138;  // 00018102 jnz 0x00018138
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00018104 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018138;  // 0001810D jz 0x00018138
    if (c.ecx == 0) goto loc_00018138;  // 00018111 jz 0x00018138
    c.ecx = R32(0x8D20E8u);  // 00018113 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001811B jz 0x0001812E
        c.edx = c.esp + 0x8u;  // 0001811D lea edx, [esp+0x08]
        Push(c, c.edx);  // 00018121 push edx
        Push(c, 0x354u);  // 00018122 push 0x354
        Push(c, c.eax);  // 00018127 push eax
        CallAt(c, c.ecx, 0x0001812A);  // 00018128 call ecx
        c.esp = c.esp + 0xCu;  // 0001812A add esp, 0x0C
        return Ret(c);  // 0001812D ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 0001812E mov ecx, [esp+0x08]
    W32(c.eax + 0x354u, c.ecx);  // 00018132 mov [eax+0x354], ecx
loc_00018138:
    return Ret(c);  // 00018138 ret
}

// EntGetInt_18140 (00018140): as ENT_GET_INT(00018140, 0, 0x008D20E8, 0x354, 0x00018182) was
void EntGetInt_18140(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00018140 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00018144 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018146 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018191;  // 00018150 jnl 0x00018191
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00018152 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00018159 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00018191;  // 0001815E jnz 0x00018191
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00018160 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018191;  // 00018169 jz 0x00018191
    c.ecx = R32(0x8D20E8u);  // 0001816B mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00018173 jz 0x0001818A
        c.edx = c.esp + 0x4u;  // 00018175 lea edx, [esp+0x04]
        Push(c, c.edx);  // 00018179 push edx
        Push(c, 0x354u);  // 0001817A push 0x354
        Push(c, c.eax);  // 0001817F push eax
        CallAt(c, c.ecx, 0x00018182);  // 00018180 call ecx
        c.eax = R32(c.esp + 0x10u);  // 00018182 mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00018186 add esp, 0x0C
        return Ret(c);  // 00018189 ret
    }
    c.eax = R32(c.eax + 0x354u);  // 0001818A mov eax, [eax+0x354]
    return Ret(c);  // 00018190 ret
loc_00018191:
    c.eax = 0u;  // 00018191 xor eax, eax
    return Ret(c);  // 00018193 ret
}

// EntSetString_181A0 (000181A0): as ENT_SET_STRING(000181A0, true, 0, 0x008D2118, 0x284, 0x000181EA, 0x00018206) was
void EntSetString_181A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 000181A0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 000181A4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 000181A6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018206;  // 000181B0 jnl 0x00018206
    Push(c, c.esi);  // 000181B2 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 000181B3 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 000181BA mov edx, ecx
    c.edx = c.edx >> 12u;  // 000181BC shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 000181C1 pop esi
    if (ua != ub) goto loc_00018206;  // 000181C2 jnz 0x00018206
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 000181C4 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018206;  // 000181CD jz 0x00018206
    if (c.ecx == 0) goto loc_00018206;  // 000181D1 jz 0x00018206
    c.ecx = R32(0x8D2118u);  // 000181D3 mov ecx, [0x008D2118]
    if (c.ecx != 0) {  // 000181DB jz 0x000181F6
        c.edx = c.esp + 0x8u;  // 000181DD lea edx, [esp+0x08]
        Push(c, c.edx);  // 000181E1 push edx
        Push(c, 0x284u);  // 000181E2 push 0x284
        Push(c, c.eax);  // 000181E7 push eax
        CallAt(c, c.ecx, 0x000181EA);  // 000181E8 call ecx
        c.esp = c.esp + 0xCu;  // 000181EA add esp, 0x0C
        c.ecx = c.esp + 0x8u;  // 000181ED lea ecx, [esp+0x08]
        return Jump(c, 0x0011D640);  // 000181F1 jmp 0x0011D640
    }
    c.ecx = c.esp + 0x8u;  // 000181F6 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 000181FA push ecx
    c.ecx = c.eax + 0x284u;  // 000181FB lea ecx, [eax+0x284]
    CallAt(c, 0x0011D600, 0x00018206);  // 00018201 call 0x0011D600
loc_00018206:
    c.ecx = c.esp + 0x8u;  // 00018206 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 0001820A jmp 0x0011D640
}

// EntGetString_18210 (00018210): as ENT_GET_STRING(00018210, 0, 0x008D20E8, 0x284, 0x00018252, 0x0001825F, 0x00018272, 0x0001827B, 0x00018292, 0x000182A4) was
void EntGetString_18210(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 00018210 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 00018214 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018216 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00018220 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00018297;  // 00018221 jnl 0x00018297
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00018223 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001822A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00018297;  // 0001822F jnz 0x00018297
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00018231 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00018297;  // 0001823A jz 0x00018297
    Push(c, c.edi);  // 0001823C push edi
    c.edi = R32(0x8D20E8u);  // 0001823D mov edi, [0x008D20E8]
    if (c.edi != 0) {  // 00018245 jz 0x00018280
        Push(c, 0x0u);  // 00018247 push 0x00
        c.ecx = c.esp + 0x14u;  // 00018249 lea ecx, [esp+0x14]
        CallAt(c, 0x0011D5D0, 0x00018252);  // 0001824D call 0x0011D5D0
        c.eax = c.esp + 0x10u;  // 00018252 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00018256 push eax
        Push(c, 0x284u);  // 00018257 push 0x284
        Push(c, c.esi);  // 0001825C push esi
        CallAt(c, c.edi, 0x0001825F);  // 0001825D call edi
        c.esi = R32(c.esp + 0x18u);  // 0001825F mov esi, [esp+0x18]
        c.esp = c.esp + 0xCu;  // 00018263 add esp, 0x0C
        c.ecx = c.esp + 0x10u;  // 00018266 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0001826A push ecx
        c.ecx = c.esi;  // 0001826B mov ecx, esi
        CallAt(c, 0x0011D5E0, 0x00018272);  // 0001826D call 0x0011D5E0
        c.ecx = c.esp + 0x10u;  // 00018272 lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x0001827B);  // 00018276 call 0x0011D640
        c.edi = Pop(c);  // 0001827B pop edi
        c.eax = c.esi;  // 0001827C mov eax, esi
        c.esi = Pop(c);  // 0001827E pop esi
        return Ret(c);  // 0001827F ret
    }
    c.esi = c.esi + 0x284u;  // 00018280 add esi, 0x284
    Push(c, c.esi);  // 00018286 push esi
    c.esi = R32(c.esp + 0x10u);  // 00018287 mov esi, [esp+0x10]
    c.ecx = c.esi;  // 0001828B mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x00018292);  // 0001828D call 0x0011D5E0
    c.edi = Pop(c);  // 00018292 pop edi
    c.eax = c.esi;  // 00018293 mov eax, esi
    c.esi = Pop(c);  // 00018295 pop esi
    return Ret(c);  // 00018296 ret
loc_00018297:
    c.esi = R32(c.esp + 0x8u);  // 00018297 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 0001829B push 0x00
    c.ecx = c.esi;  // 0001829D mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x000182A4);  // 0001829F call 0x0011D5D0
    c.eax = c.esi;  // 000182A4 mov eax, esi
    c.esi = Pop(c);  // 000182A6 pop esi
    return Ret(c);  // 000182A7 ret
}

// EntSetInt_182B0 (000182B0): as ENT_SET_INT(000182B0, true, 0, 0x008D20E8, 0x290, 0x000182FA) was
void EntSetInt_182B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 000182B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 000182B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 000182B6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018308;  // 000182C0 jnl 0x00018308
    Push(c, c.esi);  // 000182C2 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 000182C3 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 000182CA mov edx, ecx
    c.edx = c.edx >> 12u;  // 000182CC shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 000182D1 pop esi
    if (ua != ub) goto loc_00018308;  // 000182D2 jnz 0x00018308
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 000182D4 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018308;  // 000182DD jz 0x00018308
    if (c.ecx == 0) goto loc_00018308;  // 000182E1 jz 0x00018308
    c.ecx = R32(0x8D20E8u);  // 000182E3 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 000182EB jz 0x000182FE
        c.edx = c.esp + 0x8u;  // 000182ED lea edx, [esp+0x08]
        Push(c, c.edx);  // 000182F1 push edx
        Push(c, 0x290u);  // 000182F2 push 0x290
        Push(c, c.eax);  // 000182F7 push eax
        CallAt(c, c.ecx, 0x000182FA);  // 000182F8 call ecx
        c.esp = c.esp + 0xCu;  // 000182FA add esp, 0x0C
        return Ret(c);  // 000182FD ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 000182FE mov ecx, [esp+0x08]
    W32(c.eax + 0x290u, c.ecx);  // 00018302 mov [eax+0x290], ecx
loc_00018308:
    return Ret(c);  // 00018308 ret
}

// EntGetInt_18310 (00018310): as ENT_GET_INT(00018310, 0, 0x008D20E8, 0x290, 0x00018352) was
void EntGetInt_18310(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00018310 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00018314 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018316 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018361;  // 00018320 jnl 0x00018361
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00018322 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00018329 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00018361;  // 0001832E jnz 0x00018361
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00018330 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018361;  // 00018339 jz 0x00018361
    c.ecx = R32(0x8D20E8u);  // 0001833B mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00018343 jz 0x0001835A
        c.edx = c.esp + 0x4u;  // 00018345 lea edx, [esp+0x04]
        Push(c, c.edx);  // 00018349 push edx
        Push(c, 0x290u);  // 0001834A push 0x290
        Push(c, c.eax);  // 0001834F push eax
        CallAt(c, c.ecx, 0x00018352);  // 00018350 call ecx
        c.eax = R32(c.esp + 0x10u);  // 00018352 mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00018356 add esp, 0x0C
        return Ret(c);  // 00018359 ret
    }
    c.eax = R32(c.eax + 0x290u);  // 0001835A mov eax, [eax+0x290]
    return Ret(c);  // 00018360 ret
loc_00018361:
    c.eax = 0u;  // 00018361 xor eax, eax
    return Ret(c);  // 00018363 ret
}

// EntSetInt_18370 (00018370): as ENT_SET_INT(00018370, true, 0, 0x008D2100, 0x29C, 0x000183BA) was
void EntSetInt_18370(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00018370 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00018374 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018376 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_000183C8;  // 00018380 jnl 0x000183C8
    Push(c, c.esi);  // 00018382 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00018383 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 0001838A mov edx, ecx
    c.edx = c.edx >> 12u;  // 0001838C shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00018391 pop esi
    if (ua != ub) goto loc_000183C8;  // 00018392 jnz 0x000183C8
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00018394 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_000183C8;  // 0001839D jz 0x000183C8
    if (c.ecx == 0) goto loc_000183C8;  // 000183A1 jz 0x000183C8
    c.ecx = R32(0x8D2100u);  // 000183A3 mov ecx, [0x008D2100]
    if (c.ecx != 0) {  // 000183AB jz 0x000183BE
        c.edx = c.esp + 0x8u;  // 000183AD lea edx, [esp+0x08]
        Push(c, c.edx);  // 000183B1 push edx
        Push(c, 0x29Cu);  // 000183B2 push 0x29C
        Push(c, c.eax);  // 000183B7 push eax
        CallAt(c, c.ecx, 0x000183BA);  // 000183B8 call ecx
        c.esp = c.esp + 0xCu;  // 000183BA add esp, 0x0C
        return Ret(c);  // 000183BD ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 000183BE mov ecx, [esp+0x08]
    W32(c.eax + 0x29Cu, c.ecx);  // 000183C2 mov [eax+0x29C], ecx
loc_000183C8:
    return Ret(c);  // 000183C8 ret
}

// EntGetInt_183D0 (000183D0): as ENT_GET_INT(000183D0, 0, 0x008D2104, 0x29C, 0x00018412) was
void EntGetInt_183D0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000183D0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 000183D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 000183D6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018421;  // 000183E0 jnl 0x00018421
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 000183E2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 000183E9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00018421;  // 000183EE jnz 0x00018421
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 000183F0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018421;  // 000183F9 jz 0x00018421
    c.ecx = R32(0x8D2104u);  // 000183FB mov ecx, [0x008D2104]
    if (c.ecx != 0) {  // 00018403 jz 0x0001841A
        c.edx = c.esp + 0x4u;  // 00018405 lea edx, [esp+0x04]
        Push(c, c.edx);  // 00018409 push edx
        Push(c, 0x29Cu);  // 0001840A push 0x29C
        Push(c, c.eax);  // 0001840F push eax
        CallAt(c, c.ecx, 0x00018412);  // 00018410 call ecx
        c.eax = R32(c.esp + 0x10u);  // 00018412 mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00018416 add esp, 0x0C
        return Ret(c);  // 00018419 ret
    }
    c.eax = R32(c.eax + 0x29Cu);  // 0001841A mov eax, [eax+0x29C]
    return Ret(c);  // 00018420 ret
loc_00018421:
    c.eax = 0u;  // 00018421 xor eax, eax
    return Ret(c);  // 00018423 ret
}

// EntSetFloat_18430 (00018430): as ENT_SET_FLOAT(00018430, false, 0x240, 0x008D20E8, 0x0D4, 0x0001847C) was
void EntSetFloat_18430(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00018430 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00018434 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018436 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001848E;  // 00018440 jnl 0x0001848E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00018442 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00018449 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001848E;  // 0001844E jnz 0x0001848E
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00018450 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001848E;  // 00018459 jz 0x0001848E
    c.eax = R32(c.eax + 0x240u);  // 0001845B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001848E;  // 00018463 jz 0x0001848E
    c.ecx = R32(0x8D20E8u);  // 00018465 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001846D jz 0x00018480
        c.edx = c.esp + 0x8u;  // 0001846F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00018473 push edx
        Push(c, 0xD4u);  // 00018474 push 0xD4
        Push(c, c.eax);  // 00018479 push eax
        CallAt(c, c.ecx, 0x0001847C);  // 0001847A call ecx
        c.esp = c.esp + 0xCu;  // 0001847C add esp, 0x0C
        return Ret(c);  // 0001847F ret
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00018480 movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0xD4u, c.xmm[0].u[0]);  // 00018486 movss [eax+0xD4], xmm0
loc_0001848E:
    return Ret(c);  // 0001848E ret
}

// EntGetFloat_18490 (00018490): as ENT_GET_FLOAT(00018490, 0x240, 0x008D20E8, 0x0D4, 0x000184DC) was
void EntGetFloat_18490(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00018490 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00018494 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018496 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_000184EB;  // 000184A0 jnl 0x000184EB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 000184A2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 000184A9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_000184EB;  // 000184AE jnz 0x000184EB
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 000184B0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_000184EB;  // 000184B9 jz 0x000184EB
    c.eax = R32(c.eax + 0x240u);  // 000184BB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_000184EB;  // 000184C3 jz 0x000184EB
    c.ecx = R32(0x8D20E8u);  // 000184C5 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 000184CD jz 0x000184E4
        c.edx = c.esp + 0x4u;  // 000184CF lea edx, [esp+0x04]
        Push(c, c.edx);  // 000184D3 push edx
        Push(c, 0xD4u);  // 000184D4 push 0xD4
        Push(c, c.eax);  // 000184D9 push eax
        CallAt(c, c.ecx, 0x000184DC);  // 000184DA call ecx
        x87_push(c, double(F(c.esp + 0x10u)));  // 000184DC fld [esp+0x10]
        c.esp = c.esp + 0xCu;  // 000184E0 add esp, 0x0C
        return Ret(c);  // 000184E3 ret
    }
    x87_push(c, double(F(c.eax + 0xD4u)));  // 000184E4 fld [eax+0xD4]
    return Ret(c);  // 000184EA ret
loc_000184EB:
    x87_push(c, double(F(0x83EAFCu)));  // 000184EB fld [0x0083EAFC]
    return Ret(c);  // 000184F1 ret
}

// EntSetFloat_18500 (00018500): as ENT_SET_FLOAT(00018500, false, 0x240, 0x008D20E8, 0x0D8, 0x0001854C) was
void EntSetFloat_18500(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00018500 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00018504 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018506 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001855E;  // 00018510 jnl 0x0001855E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00018512 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00018519 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001855E;  // 0001851E jnz 0x0001855E
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00018520 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001855E;  // 00018529 jz 0x0001855E
    c.eax = R32(c.eax + 0x240u);  // 0001852B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001855E;  // 00018533 jz 0x0001855E
    c.ecx = R32(0x8D20E8u);  // 00018535 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001853D jz 0x00018550
        c.edx = c.esp + 0x8u;  // 0001853F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00018543 push edx
        Push(c, 0xD8u);  // 00018544 push 0xD8
        Push(c, c.eax);  // 00018549 push eax
        CallAt(c, c.ecx, 0x0001854C);  // 0001854A call ecx
        c.esp = c.esp + 0xCu;  // 0001854C add esp, 0x0C
        return Ret(c);  // 0001854F ret
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00018550 movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0xD8u, c.xmm[0].u[0]);  // 00018556 movss [eax+0xD8], xmm0
loc_0001855E:
    return Ret(c);  // 0001855E ret
}

// EntGetFloat_18560 (00018560): as ENT_GET_FLOAT(00018560, 0x240, 0x008D20E8, 0x0D8, 0x000185AC) was
void EntGetFloat_18560(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00018560 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00018564 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018566 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_000185BB;  // 00018570 jnl 0x000185BB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00018572 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00018579 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_000185BB;  // 0001857E jnz 0x000185BB
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00018580 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_000185BB;  // 00018589 jz 0x000185BB
    c.eax = R32(c.eax + 0x240u);  // 0001858B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_000185BB;  // 00018593 jz 0x000185BB
    c.ecx = R32(0x8D20E8u);  // 00018595 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001859D jz 0x000185B4
        c.edx = c.esp + 0x4u;  // 0001859F lea edx, [esp+0x04]
        Push(c, c.edx);  // 000185A3 push edx
        Push(c, 0xD8u);  // 000185A4 push 0xD8
        Push(c, c.eax);  // 000185A9 push eax
        CallAt(c, c.ecx, 0x000185AC);  // 000185AA call ecx
        x87_push(c, double(F(c.esp + 0x10u)));  // 000185AC fld [esp+0x10]
        c.esp = c.esp + 0xCu;  // 000185B0 add esp, 0x0C
        return Ret(c);  // 000185B3 ret
    }
    x87_push(c, double(F(c.eax + 0xD8u)));  // 000185B4 fld [eax+0xD8]
    return Ret(c);  // 000185BA ret
loc_000185BB:
    x87_push(c, double(F(0x83EAFCu)));  // 000185BB fld [0x0083EAFC]
    return Ret(c);  // 000185C1 ret
}

// EntSetVec_185D0 (000185D0): as ENT_SET_VEC(000185D0, false, 0x240, 0x008D211C, 0x108, 0x0001861C) was
void EntSetVec_185D0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000185D0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 000185D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 000185D6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018639;  // 000185E0 jnl 0x00018639
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 000185E2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 000185E9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00018639;  // 000185EE jnz 0x00018639
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 000185F0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018639;  // 000185F9 jz 0x00018639
    c.eax = R32(c.eax + 0x240u);  // 000185FB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00018639;  // 00018603 jz 0x00018639
    c.ecx = R32(0x8D211Cu);  // 00018605 mov ecx, [0x008D211C]
    if (c.ecx != 0) {  // 0001860D jz 0x00018620
        c.edx = c.esp + 0x8u;  // 0001860F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00018613 push edx
        Push(c, 0x108u);  // 00018614 push 0x108
        Push(c, c.eax);  // 00018619 push eax
        CallAt(c, c.ecx, 0x0001861C);  // 0001861A call ecx
        c.esp = c.esp + 0xCu;  // 0001861C add esp, 0x0C
        return Ret(c);  // 0001861F ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 00018620 mov ecx, [esp+0x08]
    c.eax = c.eax + 0x108u;  // 00018624 add eax, 0x108
    W32(c.eax, c.ecx);  // 00018629 mov [eax], ecx
    c.edx = R32(c.esp + 0xCu);  // 0001862B mov edx, [esp+0x0C]
    W32(c.eax + 0x4u, c.edx);  // 0001862F mov [eax+0x04], edx
    c.ecx = R32(c.esp + 0x10u);  // 00018632 mov ecx, [esp+0x10]
    W32(c.eax + 0x8u, c.ecx);  // 00018636 mov [eax+0x08], ecx
loc_00018639:
    return Ret(c);  // 00018639 ret
}

// EntGetVec_18640 (00018640): as ENT_GET_VEC(00018640, 0x240, 0x008D20E8, 0x108, 0x000186B0) was
void EntGetVec_18640(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 00018640 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 00018644 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018646 and eax, 0xFFF
    c.esp = c.esp - 0xCu;  // 0001864B sub esp, 0x0C
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_000186F3;  // 00018653 jnl 0x000186F3
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00018659 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00018660 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_000186F3;  // 00018665 jnz 0x000186F3
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001866B mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_000186F3;  // 00018674 jz 0x000186F3
    c.eax = R32(c.eax + 0x240u);  // 00018676 mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_000186F3;  // 0001867E jz 0x000186F3
    c.ecx = R32(0x8D20E8u);  // 00018680 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00018688 jz 0x000186D1
        LoadSS(c, 0, R32(0x922EB8u));  // 0001868A movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp;  // 00018692 lea edx, [esp]
        Push(c, c.edx);  // 00018695 push edx
        Push(c, 0x108u);  // 00018696 push 0x108
        Push(c, c.eax);  // 0001869B push eax
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0001869C movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000186A2 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000186A8 movss [esp+0x14], xmm0
        CallAt(c, c.ecx, 0x000186B0);  // 000186AE call ecx
        c.eax = R32(c.esp + 0x1Cu);  // 000186B0 mov eax, [esp+0x1C]
        c.edx = R32(c.esp + 0xCu);  // 000186B4 mov edx, [esp+0x0C]
        c.ecx = c.eax;  // 000186B8 mov ecx, eax
        W32(c.ecx, c.edx);  // 000186BA mov [ecx], edx
        c.edx = R32(c.esp + 0x10u);  // 000186BC mov edx, [esp+0x10]
        W32(c.ecx + 0x4u, c.edx);  // 000186C0 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x14u);  // 000186C3 mov edx, [esp+0x14]
        c.esp = c.esp + 0xCu;  // 000186C7 add esp, 0x0C
        W32(c.ecx + 0x8u, c.edx);  // 000186CA mov [ecx+0x08], edx
        c.esp = c.esp + 0xCu;  // 000186CD add esp, 0x0C
        return Ret(c);  // 000186D0 ret
    }
    c.ecx = c.eax + 0x108u;  // 000186D1 lea ecx, [eax+0x108]
    c.eax = R32(c.esp + 0x10u);  // 000186D7 mov eax, [esp+0x10]
    Push(c, c.esi);  // 000186DB push esi
    c.esi = R32(c.ecx);  // 000186DC mov esi, [ecx]
    c.edx = c.eax;  // 000186DE mov edx, eax
    W32(c.edx, c.esi);  // 000186E0 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 000186E2 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 000186E5 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 000186E8 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 000186EB mov [edx+0x08], ecx
    c.esi = Pop(c);  // 000186EE pop esi
    c.esp = c.esp + 0xCu;  // 000186EF add esp, 0x0C
    return Ret(c);  // 000186F2 ret
loc_000186F3:
    c.eax = R32(c.esp + 0x10u);  // 000186F3 mov eax, [esp+0x10]
    LoadSS(c, 0, R32(0x922EB8u));  // 000186F7 movss xmm0, dword ptr [0x00922EB8]
    W32(c.eax, c.xmm[0].u[0]);  // 000186FF movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00018703 movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00018708 movss [eax+0x08], xmm0
    c.esp = c.esp + 0xCu;  // 0001870D add esp, 0x0C
    return Ret(c);  // 00018710 ret
}

// EntSetVec_18720 (00018720): as ENT_SET_VEC(00018720, false, 0x240, 0x008D211C, 0x114, 0x0001876C) was
void EntSetVec_18720(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00018720 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00018724 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018726 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018789;  // 00018730 jnl 0x00018789
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00018732 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00018739 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00018789;  // 0001873E jnz 0x00018789
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00018740 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018789;  // 00018749 jz 0x00018789
    c.eax = R32(c.eax + 0x240u);  // 0001874B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00018789;  // 00018753 jz 0x00018789
    c.ecx = R32(0x8D211Cu);  // 00018755 mov ecx, [0x008D211C]
    if (c.ecx != 0) {  // 0001875D jz 0x00018770
        c.edx = c.esp + 0x8u;  // 0001875F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00018763 push edx
        Push(c, 0x114u);  // 00018764 push 0x114
        Push(c, c.eax);  // 00018769 push eax
        CallAt(c, c.ecx, 0x0001876C);  // 0001876A call ecx
        c.esp = c.esp + 0xCu;  // 0001876C add esp, 0x0C
        return Ret(c);  // 0001876F ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 00018770 mov ecx, [esp+0x08]
    c.eax = c.eax + 0x114u;  // 00018774 add eax, 0x114
    W32(c.eax, c.ecx);  // 00018779 mov [eax], ecx
    c.edx = R32(c.esp + 0xCu);  // 0001877B mov edx, [esp+0x0C]
    W32(c.eax + 0x4u, c.edx);  // 0001877F mov [eax+0x04], edx
    c.ecx = R32(c.esp + 0x10u);  // 00018782 mov ecx, [esp+0x10]
    W32(c.eax + 0x8u, c.ecx);  // 00018786 mov [eax+0x08], ecx
loc_00018789:
    return Ret(c);  // 00018789 ret
}

// EntGetVec_18790 (00018790): as ENT_GET_VEC(00018790, 0x240, 0x008D20E8, 0x114, 0x00018800) was
void EntGetVec_18790(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 00018790 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 00018794 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018796 and eax, 0xFFF
    c.esp = c.esp - 0xCu;  // 0001879B sub esp, 0x0C
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018843;  // 000187A3 jnl 0x00018843
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 000187A9 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 000187B0 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00018843;  // 000187B5 jnz 0x00018843
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 000187BB mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018843;  // 000187C4 jz 0x00018843
    c.eax = R32(c.eax + 0x240u);  // 000187C6 mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00018843;  // 000187CE jz 0x00018843
    c.ecx = R32(0x8D20E8u);  // 000187D0 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 000187D8 jz 0x00018821
        LoadSS(c, 0, R32(0x922EB8u));  // 000187DA movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp;  // 000187E2 lea edx, [esp]
        Push(c, c.edx);  // 000187E5 push edx
        Push(c, 0x114u);  // 000187E6 push 0x114
        Push(c, c.eax);  // 000187EB push eax
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000187EC movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000187F2 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000187F8 movss [esp+0x14], xmm0
        CallAt(c, c.ecx, 0x00018800);  // 000187FE call ecx
        c.eax = R32(c.esp + 0x1Cu);  // 00018800 mov eax, [esp+0x1C]
        c.edx = R32(c.esp + 0xCu);  // 00018804 mov edx, [esp+0x0C]
        c.ecx = c.eax;  // 00018808 mov ecx, eax
        W32(c.ecx, c.edx);  // 0001880A mov [ecx], edx
        c.edx = R32(c.esp + 0x10u);  // 0001880C mov edx, [esp+0x10]
        W32(c.ecx + 0x4u, c.edx);  // 00018810 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x14u);  // 00018813 mov edx, [esp+0x14]
        c.esp = c.esp + 0xCu;  // 00018817 add esp, 0x0C
        W32(c.ecx + 0x8u, c.edx);  // 0001881A mov [ecx+0x08], edx
        c.esp = c.esp + 0xCu;  // 0001881D add esp, 0x0C
        return Ret(c);  // 00018820 ret
    }
    c.ecx = c.eax + 0x114u;  // 00018821 lea ecx, [eax+0x114]
    c.eax = R32(c.esp + 0x10u);  // 00018827 mov eax, [esp+0x10]
    Push(c, c.esi);  // 0001882B push esi
    c.esi = R32(c.ecx);  // 0001882C mov esi, [ecx]
    c.edx = c.eax;  // 0001882E mov edx, eax
    W32(c.edx, c.esi);  // 00018830 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 00018832 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00018835 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 00018838 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 0001883B mov [edx+0x08], ecx
    c.esi = Pop(c);  // 0001883E pop esi
    c.esp = c.esp + 0xCu;  // 0001883F add esp, 0x0C
    return Ret(c);  // 00018842 ret
loc_00018843:
    c.eax = R32(c.esp + 0x10u);  // 00018843 mov eax, [esp+0x10]
    LoadSS(c, 0, R32(0x922EB8u));  // 00018847 movss xmm0, dword ptr [0x00922EB8]
    W32(c.eax, c.xmm[0].u[0]);  // 0001884F movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00018853 movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00018858 movss [eax+0x08], xmm0
    c.esp = c.esp + 0xCu;  // 0001885D add esp, 0x0C
    return Ret(c);  // 00018860 ret
}

// EntSetVec_18870 (00018870): as ENT_SET_VEC(00018870, false, 0x240, 0x008D211C, 0x120, 0x000188BC) was
void EntSetVec_18870(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00018870 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00018874 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018876 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_000188D9;  // 00018880 jnl 0x000188D9
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00018882 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00018889 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_000188D9;  // 0001888E jnz 0x000188D9
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00018890 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_000188D9;  // 00018899 jz 0x000188D9
    c.eax = R32(c.eax + 0x240u);  // 0001889B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_000188D9;  // 000188A3 jz 0x000188D9
    c.ecx = R32(0x8D211Cu);  // 000188A5 mov ecx, [0x008D211C]
    if (c.ecx != 0) {  // 000188AD jz 0x000188C0
        c.edx = c.esp + 0x8u;  // 000188AF lea edx, [esp+0x08]
        Push(c, c.edx);  // 000188B3 push edx
        Push(c, 0x120u);  // 000188B4 push 0x120
        Push(c, c.eax);  // 000188B9 push eax
        CallAt(c, c.ecx, 0x000188BC);  // 000188BA call ecx
        c.esp = c.esp + 0xCu;  // 000188BC add esp, 0x0C
        return Ret(c);  // 000188BF ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 000188C0 mov ecx, [esp+0x08]
    c.eax = c.eax + 0x120u;  // 000188C4 add eax, 0x120
    W32(c.eax, c.ecx);  // 000188C9 mov [eax], ecx
    c.edx = R32(c.esp + 0xCu);  // 000188CB mov edx, [esp+0x0C]
    W32(c.eax + 0x4u, c.edx);  // 000188CF mov [eax+0x04], edx
    c.ecx = R32(c.esp + 0x10u);  // 000188D2 mov ecx, [esp+0x10]
    W32(c.eax + 0x8u, c.ecx);  // 000188D6 mov [eax+0x08], ecx
loc_000188D9:
    return Ret(c);  // 000188D9 ret
}

// EntGetVec_188E0 (000188E0): as ENT_GET_VEC(000188E0, 0x240, 0x008D20E8, 0x120, 0x00018950) was
void EntGetVec_188E0(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 000188E0 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 000188E4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 000188E6 and eax, 0xFFF
    c.esp = c.esp - 0xCu;  // 000188EB sub esp, 0x0C
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018993;  // 000188F3 jnl 0x00018993
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 000188F9 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00018900 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00018993;  // 00018905 jnz 0x00018993
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001890B mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018993;  // 00018914 jz 0x00018993
    c.eax = R32(c.eax + 0x240u);  // 00018916 mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00018993;  // 0001891E jz 0x00018993
    c.ecx = R32(0x8D20E8u);  // 00018920 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00018928 jz 0x00018971
        LoadSS(c, 0, R32(0x922EB8u));  // 0001892A movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp;  // 00018932 lea edx, [esp]
        Push(c, c.edx);  // 00018935 push edx
        Push(c, 0x120u);  // 00018936 push 0x120
        Push(c, c.eax);  // 0001893B push eax
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0001893C movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00018942 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00018948 movss [esp+0x14], xmm0
        CallAt(c, c.ecx, 0x00018950);  // 0001894E call ecx
        c.eax = R32(c.esp + 0x1Cu);  // 00018950 mov eax, [esp+0x1C]
        c.edx = R32(c.esp + 0xCu);  // 00018954 mov edx, [esp+0x0C]
        c.ecx = c.eax;  // 00018958 mov ecx, eax
        W32(c.ecx, c.edx);  // 0001895A mov [ecx], edx
        c.edx = R32(c.esp + 0x10u);  // 0001895C mov edx, [esp+0x10]
        W32(c.ecx + 0x4u, c.edx);  // 00018960 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x14u);  // 00018963 mov edx, [esp+0x14]
        c.esp = c.esp + 0xCu;  // 00018967 add esp, 0x0C
        W32(c.ecx + 0x8u, c.edx);  // 0001896A mov [ecx+0x08], edx
        c.esp = c.esp + 0xCu;  // 0001896D add esp, 0x0C
        return Ret(c);  // 00018970 ret
    }
    c.ecx = c.eax + 0x120u;  // 00018971 lea ecx, [eax+0x120]
    c.eax = R32(c.esp + 0x10u);  // 00018977 mov eax, [esp+0x10]
    Push(c, c.esi);  // 0001897B push esi
    c.esi = R32(c.ecx);  // 0001897C mov esi, [ecx]
    c.edx = c.eax;  // 0001897E mov edx, eax
    W32(c.edx, c.esi);  // 00018980 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 00018982 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00018985 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 00018988 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 0001898B mov [edx+0x08], ecx
    c.esi = Pop(c);  // 0001898E pop esi
    c.esp = c.esp + 0xCu;  // 0001898F add esp, 0x0C
    return Ret(c);  // 00018992 ret
loc_00018993:
    c.eax = R32(c.esp + 0x10u);  // 00018993 mov eax, [esp+0x10]
    LoadSS(c, 0, R32(0x922EB8u));  // 00018997 movss xmm0, dword ptr [0x00922EB8]
    W32(c.eax, c.xmm[0].u[0]);  // 0001899F movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 000189A3 movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 000189A8 movss [eax+0x08], xmm0
    c.esp = c.esp + 0xCu;  // 000189AD add esp, 0x0C
    return Ret(c);  // 000189B0 ret
}

// EntSetFloat_189C0 (000189C0): as ENT_SET_FLOAT(000189C0, false, 0x240, 0x008D2120, 0x828, 0x00018A0C) was
void EntSetFloat_189C0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000189C0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 000189C4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 000189C6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018A1E;  // 000189D0 jnl 0x00018A1E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 000189D2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 000189D9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00018A1E;  // 000189DE jnz 0x00018A1E
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 000189E0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018A1E;  // 000189E9 jz 0x00018A1E
    c.eax = R32(c.eax + 0x240u);  // 000189EB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00018A1E;  // 000189F3 jz 0x00018A1E
    c.ecx = R32(0x8D2120u);  // 000189F5 mov ecx, [0x008D2120]
    if (c.ecx != 0) {  // 000189FD jz 0x00018A10
        c.edx = c.esp + 0x8u;  // 000189FF lea edx, [esp+0x08]
        Push(c, c.edx);  // 00018A03 push edx
        Push(c, 0x828u);  // 00018A04 push 0x828
        Push(c, c.eax);  // 00018A09 push eax
        CallAt(c, c.ecx, 0x00018A0C);  // 00018A0A call ecx
        c.esp = c.esp + 0xCu;  // 00018A0C add esp, 0x0C
        return Ret(c);  // 00018A0F ret
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00018A10 movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x828u, c.xmm[0].u[0]);  // 00018A16 movss [eax+0x828], xmm0
loc_00018A1E:
    return Ret(c);  // 00018A1E ret
}

// EntGetFloat_18A20 (00018A20): as ENT_GET_FLOAT(00018A20, 0x240, 0x008D20E8, 0x828, 0x00018A6C) was
void EntGetFloat_18A20(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00018A20 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00018A24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018A26 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018A7B;  // 00018A30 jnl 0x00018A7B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00018A32 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00018A39 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00018A7B;  // 00018A3E jnz 0x00018A7B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00018A40 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018A7B;  // 00018A49 jz 0x00018A7B
    c.eax = R32(c.eax + 0x240u);  // 00018A4B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00018A7B;  // 00018A53 jz 0x00018A7B
    c.ecx = R32(0x8D20E8u);  // 00018A55 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00018A5D jz 0x00018A74
        c.edx = c.esp + 0x4u;  // 00018A5F lea edx, [esp+0x04]
        Push(c, c.edx);  // 00018A63 push edx
        Push(c, 0x828u);  // 00018A64 push 0x828
        Push(c, c.eax);  // 00018A69 push eax
        CallAt(c, c.ecx, 0x00018A6C);  // 00018A6A call ecx
        x87_push(c, double(F(c.esp + 0x10u)));  // 00018A6C fld [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00018A70 add esp, 0x0C
        return Ret(c);  // 00018A73 ret
    }
    x87_push(c, double(F(c.eax + 0x828u)));  // 00018A74 fld [eax+0x828]
    return Ret(c);  // 00018A7A ret
loc_00018A7B:
    x87_push(c, double(F(0x83EAFCu)));  // 00018A7B fld [0x0083EAFC]
    return Ret(c);  // 00018A81 ret
}

// EntSetFloat_18A90 (00018A90): as ENT_SET_FLOAT(00018A90, false, 0x240, 0x008D20E8, 0x82C, 0x00018ADC) was
void EntSetFloat_18A90(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00018A90 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00018A94 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018A96 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018AEE;  // 00018AA0 jnl 0x00018AEE
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00018AA2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00018AA9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00018AEE;  // 00018AAE jnz 0x00018AEE
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00018AB0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018AEE;  // 00018AB9 jz 0x00018AEE
    c.eax = R32(c.eax + 0x240u);  // 00018ABB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00018AEE;  // 00018AC3 jz 0x00018AEE
    c.ecx = R32(0x8D20E8u);  // 00018AC5 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00018ACD jz 0x00018AE0
        c.edx = c.esp + 0x8u;  // 00018ACF lea edx, [esp+0x08]
        Push(c, c.edx);  // 00018AD3 push edx
        Push(c, 0x82Cu);  // 00018AD4 push 0x82C
        Push(c, c.eax);  // 00018AD9 push eax
        CallAt(c, c.ecx, 0x00018ADC);  // 00018ADA call ecx
        c.esp = c.esp + 0xCu;  // 00018ADC add esp, 0x0C
        return Ret(c);  // 00018ADF ret
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00018AE0 movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x82Cu, c.xmm[0].u[0]);  // 00018AE6 movss [eax+0x82C], xmm0
loc_00018AEE:
    return Ret(c);  // 00018AEE ret
}

// EntGetFloat_18AF0 (00018AF0): as ENT_GET_FLOAT(00018AF0, 0x240, 0x008D20E8, 0x82C, 0x00018B3C) was
void EntGetFloat_18AF0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00018AF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00018AF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018AF6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018B4B;  // 00018B00 jnl 0x00018B4B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00018B02 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00018B09 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00018B4B;  // 00018B0E jnz 0x00018B4B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00018B10 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018B4B;  // 00018B19 jz 0x00018B4B
    c.eax = R32(c.eax + 0x240u);  // 00018B1B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00018B4B;  // 00018B23 jz 0x00018B4B
    c.ecx = R32(0x8D20E8u);  // 00018B25 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00018B2D jz 0x00018B44
        c.edx = c.esp + 0x4u;  // 00018B2F lea edx, [esp+0x04]
        Push(c, c.edx);  // 00018B33 push edx
        Push(c, 0x82Cu);  // 00018B34 push 0x82C
        Push(c, c.eax);  // 00018B39 push eax
        CallAt(c, c.ecx, 0x00018B3C);  // 00018B3A call ecx
        x87_push(c, double(F(c.esp + 0x10u)));  // 00018B3C fld [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00018B40 add esp, 0x0C
        return Ret(c);  // 00018B43 ret
    }
    x87_push(c, double(F(c.eax + 0x82Cu)));  // 00018B44 fld [eax+0x82C]
    return Ret(c);  // 00018B4A ret
loc_00018B4B:
    x87_push(c, double(F(0x83EAFCu)));  // 00018B4B fld [0x0083EAFC]
    return Ret(c);  // 00018B51 ret
}

// EntSetFloat_18B60 (00018B60): as ENT_SET_FLOAT(00018B60, false, 0x240, 0x008D2120, 0x824, 0x00018BAC) was
void EntSetFloat_18B60(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00018B60 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00018B64 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018B66 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018BBE;  // 00018B70 jnl 0x00018BBE
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00018B72 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00018B79 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00018BBE;  // 00018B7E jnz 0x00018BBE
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00018B80 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018BBE;  // 00018B89 jz 0x00018BBE
    c.eax = R32(c.eax + 0x240u);  // 00018B8B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00018BBE;  // 00018B93 jz 0x00018BBE
    c.ecx = R32(0x8D2120u);  // 00018B95 mov ecx, [0x008D2120]
    if (c.ecx != 0) {  // 00018B9D jz 0x00018BB0
        c.edx = c.esp + 0x8u;  // 00018B9F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00018BA3 push edx
        Push(c, 0x824u);  // 00018BA4 push 0x824
        Push(c, c.eax);  // 00018BA9 push eax
        CallAt(c, c.ecx, 0x00018BAC);  // 00018BAA call ecx
        c.esp = c.esp + 0xCu;  // 00018BAC add esp, 0x0C
        return Ret(c);  // 00018BAF ret
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00018BB0 movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x824u, c.xmm[0].u[0]);  // 00018BB6 movss [eax+0x824], xmm0
loc_00018BBE:
    return Ret(c);  // 00018BBE ret
}

// EntGetFloat_18BC0 (00018BC0): as ENT_GET_FLOAT(00018BC0, 0x240, 0x008D20E8, 0x824, 0x00018C0C) was
void EntGetFloat_18BC0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00018BC0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00018BC4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018BC6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018C1B;  // 00018BD0 jnl 0x00018C1B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00018BD2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00018BD9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00018C1B;  // 00018BDE jnz 0x00018C1B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00018BE0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018C1B;  // 00018BE9 jz 0x00018C1B
    c.eax = R32(c.eax + 0x240u);  // 00018BEB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00018C1B;  // 00018BF3 jz 0x00018C1B
    c.ecx = R32(0x8D20E8u);  // 00018BF5 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00018BFD jz 0x00018C14
        c.edx = c.esp + 0x4u;  // 00018BFF lea edx, [esp+0x04]
        Push(c, c.edx);  // 00018C03 push edx
        Push(c, 0x824u);  // 00018C04 push 0x824
        Push(c, c.eax);  // 00018C09 push eax
        CallAt(c, c.ecx, 0x00018C0C);  // 00018C0A call ecx
        x87_push(c, double(F(c.esp + 0x10u)));  // 00018C0C fld [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00018C10 add esp, 0x0C
        return Ret(c);  // 00018C13 ret
    }
    x87_push(c, double(F(c.eax + 0x824u)));  // 00018C14 fld [eax+0x824]
    return Ret(c);  // 00018C1A ret
loc_00018C1B:
    x87_push(c, double(F(0x83EAFCu)));  // 00018C1B fld [0x0083EAFC]
    return Ret(c);  // 00018C21 ret
}

// EntSetInt_18C30 (00018C30): as ENT_SET_INT(00018C30, false, 0x240, 0x008D20E8, 0x830, 0x00018C7C) was
void EntSetInt_18C30(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00018C30 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00018C34 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018C36 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018C8A;  // 00018C40 jnl 0x00018C8A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00018C42 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00018C49 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00018C8A;  // 00018C4E jnz 0x00018C8A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00018C50 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018C8A;  // 00018C59 jz 0x00018C8A
    c.eax = R32(c.eax + 0x240u);  // 00018C5B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00018C8A;  // 00018C63 jz 0x00018C8A
    c.ecx = R32(0x8D20E8u);  // 00018C65 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00018C6D jz 0x00018C80
        c.edx = c.esp + 0x8u;  // 00018C6F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00018C73 push edx
        Push(c, 0x830u);  // 00018C74 push 0x830
        Push(c, c.eax);  // 00018C79 push eax
        CallAt(c, c.ecx, 0x00018C7C);  // 00018C7A call ecx
        c.esp = c.esp + 0xCu;  // 00018C7C add esp, 0x0C
        return Ret(c);  // 00018C7F ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 00018C80 mov ecx, [esp+0x08]
    W32(c.eax + 0x830u, c.ecx);  // 00018C84 mov [eax+0x830], ecx
loc_00018C8A:
    return Ret(c);  // 00018C8A ret
}

// EntGetInt_18C90 (00018C90): as ENT_GET_INT(00018C90, 0x240, 0x008D20E8, 0x830, 0x00018CDC) was
void EntGetInt_18C90(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00018C90 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00018C94 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018C96 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018CEB;  // 00018CA0 jnl 0x00018CEB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00018CA2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00018CA9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00018CEB;  // 00018CAE jnz 0x00018CEB
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00018CB0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018CEB;  // 00018CB9 jz 0x00018CEB
    c.eax = R32(c.eax + 0x240u);  // 00018CBB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00018CEB;  // 00018CC3 jz 0x00018CEB
    c.ecx = R32(0x8D20E8u);  // 00018CC5 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00018CCD jz 0x00018CE4
        c.edx = c.esp + 0x4u;  // 00018CCF lea edx, [esp+0x04]
        Push(c, c.edx);  // 00018CD3 push edx
        Push(c, 0x830u);  // 00018CD4 push 0x830
        Push(c, c.eax);  // 00018CD9 push eax
        CallAt(c, c.ecx, 0x00018CDC);  // 00018CDA call ecx
        c.eax = R32(c.esp + 0x10u);  // 00018CDC mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00018CE0 add esp, 0x0C
        return Ret(c);  // 00018CE3 ret
    }
    c.eax = R32(c.eax + 0x830u);  // 00018CE4 mov eax, [eax+0x830]
    return Ret(c);  // 00018CEA ret
loc_00018CEB:
    c.eax = 0u;  // 00018CEB xor eax, eax
    return Ret(c);  // 00018CED ret
}

// EntSetInt_18CF0 (00018CF0): as ENT_SET_INT(00018CF0, false, 0x240, 0x008D20E8, 0x7B0, 0x00018D3C) was
void EntSetInt_18CF0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00018CF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00018CF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018CF6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018D4A;  // 00018D00 jnl 0x00018D4A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00018D02 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00018D09 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00018D4A;  // 00018D0E jnz 0x00018D4A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00018D10 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018D4A;  // 00018D19 jz 0x00018D4A
    c.eax = R32(c.eax + 0x240u);  // 00018D1B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00018D4A;  // 00018D23 jz 0x00018D4A
    c.ecx = R32(0x8D20E8u);  // 00018D25 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00018D2D jz 0x00018D40
        c.edx = c.esp + 0x8u;  // 00018D2F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00018D33 push edx
        Push(c, 0x7B0u);  // 00018D34 push 0x7B0
        Push(c, c.eax);  // 00018D39 push eax
        CallAt(c, c.ecx, 0x00018D3C);  // 00018D3A call ecx
        c.esp = c.esp + 0xCu;  // 00018D3C add esp, 0x0C
        return Ret(c);  // 00018D3F ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 00018D40 mov ecx, [esp+0x08]
    W32(c.eax + 0x7B0u, c.ecx);  // 00018D44 mov [eax+0x7B0], ecx
loc_00018D4A:
    return Ret(c);  // 00018D4A ret
}

// EntGetInt_18D50 (00018D50): as ENT_GET_INT(00018D50, 0x240, 0x008D20E8, 0x7B0, 0x00018D9C) was
void EntGetInt_18D50(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00018D50 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00018D54 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018D56 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018DAB;  // 00018D60 jnl 0x00018DAB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00018D62 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00018D69 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00018DAB;  // 00018D6E jnz 0x00018DAB
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00018D70 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018DAB;  // 00018D79 jz 0x00018DAB
    c.eax = R32(c.eax + 0x240u);  // 00018D7B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00018DAB;  // 00018D83 jz 0x00018DAB
    c.ecx = R32(0x8D20E8u);  // 00018D85 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00018D8D jz 0x00018DA4
        c.edx = c.esp + 0x4u;  // 00018D8F lea edx, [esp+0x04]
        Push(c, c.edx);  // 00018D93 push edx
        Push(c, 0x7B0u);  // 00018D94 push 0x7B0
        Push(c, c.eax);  // 00018D99 push eax
        CallAt(c, c.ecx, 0x00018D9C);  // 00018D9A call ecx
        c.eax = R32(c.esp + 0x10u);  // 00018D9C mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00018DA0 add esp, 0x0C
        return Ret(c);  // 00018DA3 ret
    }
    c.eax = R32(c.eax + 0x7B0u);  // 00018DA4 mov eax, [eax+0x7B0]
    return Ret(c);  // 00018DAA ret
loc_00018DAB:
    c.eax = 0u;  // 00018DAB xor eax, eax
    return Ret(c);  // 00018DAD ret
}

// EntSetInt_18DB0 (00018DB0): as ENT_SET_INT(00018DB0, false, 0x240, 0x008D20E8, 0x7B4, 0x00018DFC) was
void EntSetInt_18DB0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00018DB0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00018DB4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018DB6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018E0A;  // 00018DC0 jnl 0x00018E0A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00018DC2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00018DC9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00018E0A;  // 00018DCE jnz 0x00018E0A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00018DD0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018E0A;  // 00018DD9 jz 0x00018E0A
    c.eax = R32(c.eax + 0x240u);  // 00018DDB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00018E0A;  // 00018DE3 jz 0x00018E0A
    c.ecx = R32(0x8D20E8u);  // 00018DE5 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00018DED jz 0x00018E00
        c.edx = c.esp + 0x8u;  // 00018DEF lea edx, [esp+0x08]
        Push(c, c.edx);  // 00018DF3 push edx
        Push(c, 0x7B4u);  // 00018DF4 push 0x7B4
        Push(c, c.eax);  // 00018DF9 push eax
        CallAt(c, c.ecx, 0x00018DFC);  // 00018DFA call ecx
        c.esp = c.esp + 0xCu;  // 00018DFC add esp, 0x0C
        return Ret(c);  // 00018DFF ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 00018E00 mov ecx, [esp+0x08]
    W32(c.eax + 0x7B4u, c.ecx);  // 00018E04 mov [eax+0x7B4], ecx
loc_00018E0A:
    return Ret(c);  // 00018E0A ret
}

// EntGetInt_18E10 (00018E10): as ENT_GET_INT(00018E10, 0x240, 0x008D20E8, 0x7B4, 0x00018E5C) was
void EntGetInt_18E10(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00018E10 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00018E14 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018E16 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018E6B;  // 00018E20 jnl 0x00018E6B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00018E22 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00018E29 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00018E6B;  // 00018E2E jnz 0x00018E6B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00018E30 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018E6B;  // 00018E39 jz 0x00018E6B
    c.eax = R32(c.eax + 0x240u);  // 00018E3B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00018E6B;  // 00018E43 jz 0x00018E6B
    c.ecx = R32(0x8D20E8u);  // 00018E45 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00018E4D jz 0x00018E64
        c.edx = c.esp + 0x4u;  // 00018E4F lea edx, [esp+0x04]
        Push(c, c.edx);  // 00018E53 push edx
        Push(c, 0x7B4u);  // 00018E54 push 0x7B4
        Push(c, c.eax);  // 00018E59 push eax
        CallAt(c, c.ecx, 0x00018E5C);  // 00018E5A call ecx
        c.eax = R32(c.esp + 0x10u);  // 00018E5C mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00018E60 add esp, 0x0C
        return Ret(c);  // 00018E63 ret
    }
    c.eax = R32(c.eax + 0x7B4u);  // 00018E64 mov eax, [eax+0x7B4]
    return Ret(c);  // 00018E6A ret
loc_00018E6B:
    c.eax = 0u;  // 00018E6B xor eax, eax
    return Ret(c);  // 00018E6D ret
}

// EntSetNarrow_18E70 (00018E70): as ENT_SET_NARROW(00018E70, 2, 0x240, 0x008D20E8, 0x7DC, 0x00018EBC) was
void EntSetNarrow_18E70(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00018E70 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00018E74 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018E76 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018ECC;  // 00018E80 jnl 0x00018ECC
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00018E82 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00018E89 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00018ECC;  // 00018E8E jnz 0x00018ECC
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00018E90 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018ECC;  // 00018E99 jz 0x00018ECC
    c.eax = R32(c.eax + 0x240u);  // 00018E9B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00018ECC;  // 00018EA3 jz 0x00018ECC
    c.ecx = R32(0x8D20E8u);  // 00018EA5 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00018EAD jz 0x00018EC0
        c.edx = c.esp + 0x8u;  // 00018EAF lea edx, [esp+0x08]
        Push(c, c.edx);  // 00018EB3 push edx
        Push(c, 0x7DCu);  // 00018EB4 push 0x7DC
        Push(c, c.eax);  // 00018EB9 push eax
        CallAt(c, c.ecx, 0x00018EBC);  // 00018EBA call ecx
        c.esp = c.esp + 0xCu;  // 00018EBC add esp, 0x0C
        return Ret(c);  // 00018EBF ret
    }
    SetLow16(c.ecx, uint32_t(R16(c.esp + 0x8u)));  // 00018EC0 mov cx, word ptr [esp+0x08]
    W16(c.eax + 0x7DCu, uint16_t((c.ecx & 0xFFFF)));  // 00018EC5 mov word ptr [eax+0x7DC], cx
loc_00018ECC:
    return Ret(c);  // 00018ECC ret
}

// EntGetNarrow_18ED0 (00018ED0): as ENT_GET_NARROW(00018ED0, 2, 0x240, 0x008D20E8, 0x7DC, 0x00018F1C) was
void EntGetNarrow_18ED0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00018ED0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00018ED4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018ED6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018F2D;  // 00018EE0 jnl 0x00018F2D
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00018EE2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00018EE9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00018F2D;  // 00018EEE jnz 0x00018F2D
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00018EF0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018F2D;  // 00018EF9 jz 0x00018F2D
    c.eax = R32(c.eax + 0x240u);  // 00018EFB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00018F2D;  // 00018F03 jz 0x00018F2D
    c.ecx = R32(0x8D20E8u);  // 00018F05 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00018F0D jz 0x00018F25
        c.edx = c.esp + 0x4u;  // 00018F0F lea edx, [esp+0x04]
        Push(c, c.edx);  // 00018F13 push edx
        Push(c, 0x7DCu);  // 00018F14 push 0x7DC
        Push(c, c.eax);  // 00018F19 push eax
        CallAt(c, c.ecx, 0x00018F1C);  // 00018F1A call ecx
        SetLow16(c.eax, uint32_t(R16(c.esp + 0x10u)));  // 00018F1C mov ax, word ptr [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00018F21 add esp, 0x0C
        return Ret(c);  // 00018F24 ret
    }
    SetLow16(c.eax, uint32_t(R16(c.eax + 0x7DCu)));  // 00018F25 mov ax, word ptr [eax+0x7DC]
    return Ret(c);  // 00018F2C ret
loc_00018F2D:
    SetLow16(c.eax, 0u);  // 00018F2D xor ax, ax
    return Ret(c);  // 00018F30 ret
}

// EntSetFloat_18F40 (00018F40): as ENT_SET_FLOAT(00018F40, false, 0x240, 0x008D20E8, 0x7B8, 0x00018F8C) was
void EntSetFloat_18F40(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00018F40 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00018F44 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018F46 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018F9E;  // 00018F50 jnl 0x00018F9E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00018F52 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00018F59 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00018F9E;  // 00018F5E jnz 0x00018F9E
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00018F60 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018F9E;  // 00018F69 jz 0x00018F9E
    c.eax = R32(c.eax + 0x240u);  // 00018F6B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00018F9E;  // 00018F73 jz 0x00018F9E
    c.ecx = R32(0x8D20E8u);  // 00018F75 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00018F7D jz 0x00018F90
        c.edx = c.esp + 0x8u;  // 00018F7F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00018F83 push edx
        Push(c, 0x7B8u);  // 00018F84 push 0x7B8
        Push(c, c.eax);  // 00018F89 push eax
        CallAt(c, c.ecx, 0x00018F8C);  // 00018F8A call ecx
        c.esp = c.esp + 0xCu;  // 00018F8C add esp, 0x0C
        return Ret(c);  // 00018F8F ret
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00018F90 movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x7B8u, c.xmm[0].u[0]);  // 00018F96 movss [eax+0x7B8], xmm0
loc_00018F9E:
    return Ret(c);  // 00018F9E ret
}

// EntGetFloat_18FA0 (00018FA0): as ENT_GET_FLOAT(00018FA0, 0x240, 0x008D20E8, 0x7B8, 0x00018FEC) was
void EntGetFloat_18FA0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00018FA0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00018FA4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00018FA6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00018FFB;  // 00018FB0 jnl 0x00018FFB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00018FB2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00018FB9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00018FFB;  // 00018FBE jnz 0x00018FFB
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00018FC0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00018FFB;  // 00018FC9 jz 0x00018FFB
    c.eax = R32(c.eax + 0x240u);  // 00018FCB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00018FFB;  // 00018FD3 jz 0x00018FFB
    c.ecx = R32(0x8D20E8u);  // 00018FD5 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00018FDD jz 0x00018FF4
        c.edx = c.esp + 0x4u;  // 00018FDF lea edx, [esp+0x04]
        Push(c, c.edx);  // 00018FE3 push edx
        Push(c, 0x7B8u);  // 00018FE4 push 0x7B8
        Push(c, c.eax);  // 00018FE9 push eax
        CallAt(c, c.ecx, 0x00018FEC);  // 00018FEA call ecx
        x87_push(c, double(F(c.esp + 0x10u)));  // 00018FEC fld [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00018FF0 add esp, 0x0C
        return Ret(c);  // 00018FF3 ret
    }
    x87_push(c, double(F(c.eax + 0x7B8u)));  // 00018FF4 fld [eax+0x7B8]
    return Ret(c);  // 00018FFA ret
loc_00018FFB:
    x87_push(c, double(F(0x83EAFCu)));  // 00018FFB fld [0x0083EAFC]
    return Ret(c);  // 00019001 ret
}

// EntSetFloat_19010 (00019010): as ENT_SET_FLOAT(00019010, false, 0x240, 0x008D20E8, 0x7BC, 0x0001905C) was
void EntSetFloat_19010(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019010 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019014 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019016 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001906E;  // 00019020 jnl 0x0001906E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019022 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019029 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001906E;  // 0001902E jnz 0x0001906E
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019030 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001906E;  // 00019039 jz 0x0001906E
    c.eax = R32(c.eax + 0x240u);  // 0001903B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001906E;  // 00019043 jz 0x0001906E
    c.ecx = R32(0x8D20E8u);  // 00019045 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001904D jz 0x00019060
        c.edx = c.esp + 0x8u;  // 0001904F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00019053 push edx
        Push(c, 0x7BCu);  // 00019054 push 0x7BC
        Push(c, c.eax);  // 00019059 push eax
        CallAt(c, c.ecx, 0x0001905C);  // 0001905A call ecx
        c.esp = c.esp + 0xCu;  // 0001905C add esp, 0x0C
        return Ret(c);  // 0001905F ret
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00019060 movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x7BCu, c.xmm[0].u[0]);  // 00019066 movss [eax+0x7BC], xmm0
loc_0001906E:
    return Ret(c);  // 0001906E ret
}

// EntGetFloat_19070 (00019070): as ENT_GET_FLOAT(00019070, 0x240, 0x008D20E8, 0x7BC, 0x000190BC) was
void EntGetFloat_19070(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019070 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019074 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019076 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_000190CB;  // 00019080 jnl 0x000190CB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019082 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019089 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_000190CB;  // 0001908E jnz 0x000190CB
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019090 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_000190CB;  // 00019099 jz 0x000190CB
    c.eax = R32(c.eax + 0x240u);  // 0001909B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_000190CB;  // 000190A3 jz 0x000190CB
    c.ecx = R32(0x8D20E8u);  // 000190A5 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 000190AD jz 0x000190C4
        c.edx = c.esp + 0x4u;  // 000190AF lea edx, [esp+0x04]
        Push(c, c.edx);  // 000190B3 push edx
        Push(c, 0x7BCu);  // 000190B4 push 0x7BC
        Push(c, c.eax);  // 000190B9 push eax
        CallAt(c, c.ecx, 0x000190BC);  // 000190BA call ecx
        x87_push(c, double(F(c.esp + 0x10u)));  // 000190BC fld [esp+0x10]
        c.esp = c.esp + 0xCu;  // 000190C0 add esp, 0x0C
        return Ret(c);  // 000190C3 ret
    }
    x87_push(c, double(F(c.eax + 0x7BCu)));  // 000190C4 fld [eax+0x7BC]
    return Ret(c);  // 000190CA ret
loc_000190CB:
    x87_push(c, double(F(0x83EAFCu)));  // 000190CB fld [0x0083EAFC]
    return Ret(c);  // 000190D1 ret
}

// EntSetInt_190E0 (000190E0): as ENT_SET_INT(000190E0, false, 0x240, 0x008D20E8, 0x228, 0x0001912C) was
void EntSetInt_190E0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000190E0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 000190E4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 000190E6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001913A;  // 000190F0 jnl 0x0001913A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 000190F2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 000190F9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001913A;  // 000190FE jnz 0x0001913A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019100 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001913A;  // 00019109 jz 0x0001913A
    c.eax = R32(c.eax + 0x240u);  // 0001910B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001913A;  // 00019113 jz 0x0001913A
    c.ecx = R32(0x8D20E8u);  // 00019115 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001911D jz 0x00019130
        c.edx = c.esp + 0x8u;  // 0001911F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00019123 push edx
        Push(c, 0x228u);  // 00019124 push 0x228
        Push(c, c.eax);  // 00019129 push eax
        CallAt(c, c.ecx, 0x0001912C);  // 0001912A call ecx
        c.esp = c.esp + 0xCu;  // 0001912C add esp, 0x0C
        return Ret(c);  // 0001912F ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 00019130 mov ecx, [esp+0x08]
    W32(c.eax + 0x228u, c.ecx);  // 00019134 mov [eax+0x228], ecx
loc_0001913A:
    return Ret(c);  // 0001913A ret
}

// EntGetInt_19140 (00019140): as ENT_GET_INT(00019140, 0x240, 0x008D20E8, 0x228, 0x0001918C) was
void EntGetInt_19140(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019140 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019144 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019146 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001919B;  // 00019150 jnl 0x0001919B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019152 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019159 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001919B;  // 0001915E jnz 0x0001919B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019160 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001919B;  // 00019169 jz 0x0001919B
    c.eax = R32(c.eax + 0x240u);  // 0001916B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001919B;  // 00019173 jz 0x0001919B
    c.ecx = R32(0x8D20E8u);  // 00019175 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001917D jz 0x00019194
        c.edx = c.esp + 0x4u;  // 0001917F lea edx, [esp+0x04]
        Push(c, c.edx);  // 00019183 push edx
        Push(c, 0x228u);  // 00019184 push 0x228
        Push(c, c.eax);  // 00019189 push eax
        CallAt(c, c.ecx, 0x0001918C);  // 0001918A call ecx
        c.eax = R32(c.esp + 0x10u);  // 0001918C mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00019190 add esp, 0x0C
        return Ret(c);  // 00019193 ret
    }
    c.eax = R32(c.eax + 0x228u);  // 00019194 mov eax, [eax+0x228]
    return Ret(c);  // 0001919A ret
loc_0001919B:
    c.eax = 0u;  // 0001919B xor eax, eax
    return Ret(c);  // 0001919D ret
}

// EntSetInt_191A0 (000191A0): as ENT_SET_INT(000191A0, false, 0x240, 0x008D211C, 0x22C, 0x000191EC) was
void EntSetInt_191A0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000191A0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 000191A4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 000191A6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_000191FA;  // 000191B0 jnl 0x000191FA
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 000191B2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 000191B9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_000191FA;  // 000191BE jnz 0x000191FA
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 000191C0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_000191FA;  // 000191C9 jz 0x000191FA
    c.eax = R32(c.eax + 0x240u);  // 000191CB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_000191FA;  // 000191D3 jz 0x000191FA
    c.ecx = R32(0x8D211Cu);  // 000191D5 mov ecx, [0x008D211C]
    if (c.ecx != 0) {  // 000191DD jz 0x000191F0
        c.edx = c.esp + 0x8u;  // 000191DF lea edx, [esp+0x08]
        Push(c, c.edx);  // 000191E3 push edx
        Push(c, 0x22Cu);  // 000191E4 push 0x22C
        Push(c, c.eax);  // 000191E9 push eax
        CallAt(c, c.ecx, 0x000191EC);  // 000191EA call ecx
        c.esp = c.esp + 0xCu;  // 000191EC add esp, 0x0C
        return Ret(c);  // 000191EF ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 000191F0 mov ecx, [esp+0x08]
    W32(c.eax + 0x22Cu, c.ecx);  // 000191F4 mov [eax+0x22C], ecx
loc_000191FA:
    return Ret(c);  // 000191FA ret
}

// EntGetInt_19200 (00019200): as ENT_GET_INT(00019200, 0x240, 0x008D20E8, 0x22C, 0x0001924C) was
void EntGetInt_19200(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019200 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019204 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019206 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001925B;  // 00019210 jnl 0x0001925B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019212 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019219 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001925B;  // 0001921E jnz 0x0001925B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019220 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001925B;  // 00019229 jz 0x0001925B
    c.eax = R32(c.eax + 0x240u);  // 0001922B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001925B;  // 00019233 jz 0x0001925B
    c.ecx = R32(0x8D20E8u);  // 00019235 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001923D jz 0x00019254
        c.edx = c.esp + 0x4u;  // 0001923F lea edx, [esp+0x04]
        Push(c, c.edx);  // 00019243 push edx
        Push(c, 0x22Cu);  // 00019244 push 0x22C
        Push(c, c.eax);  // 00019249 push eax
        CallAt(c, c.ecx, 0x0001924C);  // 0001924A call ecx
        c.eax = R32(c.esp + 0x10u);  // 0001924C mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00019250 add esp, 0x0C
        return Ret(c);  // 00019253 ret
    }
    c.eax = R32(c.eax + 0x22Cu);  // 00019254 mov eax, [eax+0x22C]
    return Ret(c);  // 0001925A ret
loc_0001925B:
    c.eax = 0u;  // 0001925B xor eax, eax
    return Ret(c);  // 0001925D ret
}

// EntSetVec_19260 (00019260): as ENT_SET_VEC(00019260, false, 0x240, 0x008D211C, 0x234, 0x000192AC) was
void EntSetVec_19260(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019260 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019264 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019266 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_000192C9;  // 00019270 jnl 0x000192C9
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019272 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019279 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_000192C9;  // 0001927E jnz 0x000192C9
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019280 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_000192C9;  // 00019289 jz 0x000192C9
    c.eax = R32(c.eax + 0x240u);  // 0001928B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_000192C9;  // 00019293 jz 0x000192C9
    c.ecx = R32(0x8D211Cu);  // 00019295 mov ecx, [0x008D211C]
    if (c.ecx != 0) {  // 0001929D jz 0x000192B0
        c.edx = c.esp + 0x8u;  // 0001929F lea edx, [esp+0x08]
        Push(c, c.edx);  // 000192A3 push edx
        Push(c, 0x234u);  // 000192A4 push 0x234
        Push(c, c.eax);  // 000192A9 push eax
        CallAt(c, c.ecx, 0x000192AC);  // 000192AA call ecx
        c.esp = c.esp + 0xCu;  // 000192AC add esp, 0x0C
        return Ret(c);  // 000192AF ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 000192B0 mov ecx, [esp+0x08]
    c.eax = c.eax + 0x234u;  // 000192B4 add eax, 0x234
    W32(c.eax, c.ecx);  // 000192B9 mov [eax], ecx
    c.edx = R32(c.esp + 0xCu);  // 000192BB mov edx, [esp+0x0C]
    W32(c.eax + 0x4u, c.edx);  // 000192BF mov [eax+0x04], edx
    c.ecx = R32(c.esp + 0x10u);  // 000192C2 mov ecx, [esp+0x10]
    W32(c.eax + 0x8u, c.ecx);  // 000192C6 mov [eax+0x08], ecx
loc_000192C9:
    return Ret(c);  // 000192C9 ret
}

// EntGetVec_192D0 (000192D0): as ENT_GET_VEC(000192D0, 0x240, 0x008D20E8, 0x234, 0x00019340) was
void EntGetVec_192D0(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 000192D0 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 000192D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 000192D6 and eax, 0xFFF
    c.esp = c.esp - 0xCu;  // 000192DB sub esp, 0x0C
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00019383;  // 000192E3 jnl 0x00019383
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 000192E9 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 000192F0 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00019383;  // 000192F5 jnz 0x00019383
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 000192FB mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00019383;  // 00019304 jz 0x00019383
    c.eax = R32(c.eax + 0x240u);  // 00019306 mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00019383;  // 0001930E jz 0x00019383
    c.ecx = R32(0x8D20E8u);  // 00019310 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00019318 jz 0x00019361
        LoadSS(c, 0, R32(0x922EB8u));  // 0001931A movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp;  // 00019322 lea edx, [esp]
        Push(c, c.edx);  // 00019325 push edx
        Push(c, 0x234u);  // 00019326 push 0x234
        Push(c, c.eax);  // 0001932B push eax
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0001932C movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00019332 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00019338 movss [esp+0x14], xmm0
        CallAt(c, c.ecx, 0x00019340);  // 0001933E call ecx
        c.eax = R32(c.esp + 0x1Cu);  // 00019340 mov eax, [esp+0x1C]
        c.edx = R32(c.esp + 0xCu);  // 00019344 mov edx, [esp+0x0C]
        c.ecx = c.eax;  // 00019348 mov ecx, eax
        W32(c.ecx, c.edx);  // 0001934A mov [ecx], edx
        c.edx = R32(c.esp + 0x10u);  // 0001934C mov edx, [esp+0x10]
        W32(c.ecx + 0x4u, c.edx);  // 00019350 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x14u);  // 00019353 mov edx, [esp+0x14]
        c.esp = c.esp + 0xCu;  // 00019357 add esp, 0x0C
        W32(c.ecx + 0x8u, c.edx);  // 0001935A mov [ecx+0x08], edx
        c.esp = c.esp + 0xCu;  // 0001935D add esp, 0x0C
        return Ret(c);  // 00019360 ret
    }
    c.ecx = c.eax + 0x234u;  // 00019361 lea ecx, [eax+0x234]
    c.eax = R32(c.esp + 0x10u);  // 00019367 mov eax, [esp+0x10]
    Push(c, c.esi);  // 0001936B push esi
    c.esi = R32(c.ecx);  // 0001936C mov esi, [ecx]
    c.edx = c.eax;  // 0001936E mov edx, eax
    W32(c.edx, c.esi);  // 00019370 mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 00019372 mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00019375 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 00019378 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 0001937B mov [edx+0x08], ecx
    c.esi = Pop(c);  // 0001937E pop esi
    c.esp = c.esp + 0xCu;  // 0001937F add esp, 0x0C
    return Ret(c);  // 00019382 ret
loc_00019383:
    c.eax = R32(c.esp + 0x10u);  // 00019383 mov eax, [esp+0x10]
    LoadSS(c, 0, R32(0x922EB8u));  // 00019387 movss xmm0, dword ptr [0x00922EB8]
    W32(c.eax, c.xmm[0].u[0]);  // 0001938F movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00019393 movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00019398 movss [eax+0x08], xmm0
    c.esp = c.esp + 0xCu;  // 0001939D add esp, 0x0C
    return Ret(c);  // 000193A0 ret
}

// EntSetInt_193B0 (000193B0): as ENT_SET_INT(000193B0, false, 0x240, 0x008D211C, 0x230, 0x000193FC) was
void EntSetInt_193B0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000193B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 000193B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 000193B6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001940A;  // 000193C0 jnl 0x0001940A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 000193C2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 000193C9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001940A;  // 000193CE jnz 0x0001940A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 000193D0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001940A;  // 000193D9 jz 0x0001940A
    c.eax = R32(c.eax + 0x240u);  // 000193DB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001940A;  // 000193E3 jz 0x0001940A
    c.ecx = R32(0x8D211Cu);  // 000193E5 mov ecx, [0x008D211C]
    if (c.ecx != 0) {  // 000193ED jz 0x00019400
        c.edx = c.esp + 0x8u;  // 000193EF lea edx, [esp+0x08]
        Push(c, c.edx);  // 000193F3 push edx
        Push(c, 0x230u);  // 000193F4 push 0x230
        Push(c, c.eax);  // 000193F9 push eax
        CallAt(c, c.ecx, 0x000193FC);  // 000193FA call ecx
        c.esp = c.esp + 0xCu;  // 000193FC add esp, 0x0C
        return Ret(c);  // 000193FF ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 00019400 mov ecx, [esp+0x08]
    W32(c.eax + 0x230u, c.ecx);  // 00019404 mov [eax+0x230], ecx
loc_0001940A:
    return Ret(c);  // 0001940A ret
}

// EntGetInt_19410 (00019410): as ENT_GET_INT(00019410, 0x240, 0x008D20E8, 0x230, 0x0001945C) was
void EntGetInt_19410(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019410 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019414 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019416 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001946B;  // 00019420 jnl 0x0001946B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019422 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019429 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001946B;  // 0001942E jnz 0x0001946B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019430 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001946B;  // 00019439 jz 0x0001946B
    c.eax = R32(c.eax + 0x240u);  // 0001943B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001946B;  // 00019443 jz 0x0001946B
    c.ecx = R32(0x8D20E8u);  // 00019445 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001944D jz 0x00019464
        c.edx = c.esp + 0x4u;  // 0001944F lea edx, [esp+0x04]
        Push(c, c.edx);  // 00019453 push edx
        Push(c, 0x230u);  // 00019454 push 0x230
        Push(c, c.eax);  // 00019459 push eax
        CallAt(c, c.ecx, 0x0001945C);  // 0001945A call ecx
        c.eax = R32(c.esp + 0x10u);  // 0001945C mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00019460 add esp, 0x0C
        return Ret(c);  // 00019463 ret
    }
    c.eax = R32(c.eax + 0x230u);  // 00019464 mov eax, [eax+0x230]
    return Ret(c);  // 0001946A ret
loc_0001946B:
    c.eax = 0u;  // 0001946B xor eax, eax
    return Ret(c);  // 0001946D ret
}

// EntSetInt_19470 (00019470): as ENT_SET_INT(00019470, false, 0x240, 0x008D211C, 0x240, 0x000194BC) was
void EntSetInt_19470(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019470 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019474 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019476 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_000194CA;  // 00019480 jnl 0x000194CA
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019482 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019489 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_000194CA;  // 0001948E jnz 0x000194CA
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019490 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_000194CA;  // 00019499 jz 0x000194CA
    c.eax = R32(c.eax + 0x240u);  // 0001949B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_000194CA;  // 000194A3 jz 0x000194CA
    c.ecx = R32(0x8D211Cu);  // 000194A5 mov ecx, [0x008D211C]
    if (c.ecx != 0) {  // 000194AD jz 0x000194C0
        c.edx = c.esp + 0x8u;  // 000194AF lea edx, [esp+0x08]
        Push(c, c.edx);  // 000194B3 push edx
        Push(c, 0x240u);  // 000194B4 push 0x240
        Push(c, c.eax);  // 000194B9 push eax
        CallAt(c, c.ecx, 0x000194BC);  // 000194BA call ecx
        c.esp = c.esp + 0xCu;  // 000194BC add esp, 0x0C
        return Ret(c);  // 000194BF ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 000194C0 mov ecx, [esp+0x08]
    W32(c.eax + 0x240u, c.ecx);  // 000194C4 mov [eax+0x240], ecx
loc_000194CA:
    return Ret(c);  // 000194CA ret
}

// EntGetInt_194D0 (000194D0): as ENT_GET_INT(000194D0, 0x240, 0x008D20E8, 0x240, 0x0001951C) was
void EntGetInt_194D0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000194D0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 000194D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 000194D6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001952B;  // 000194E0 jnl 0x0001952B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 000194E2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 000194E9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001952B;  // 000194EE jnz 0x0001952B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 000194F0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001952B;  // 000194F9 jz 0x0001952B
    c.eax = R32(c.eax + 0x240u);  // 000194FB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001952B;  // 00019503 jz 0x0001952B
    c.ecx = R32(0x8D20E8u);  // 00019505 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001950D jz 0x00019524
        c.edx = c.esp + 0x4u;  // 0001950F lea edx, [esp+0x04]
        Push(c, c.edx);  // 00019513 push edx
        Push(c, 0x240u);  // 00019514 push 0x240
        Push(c, c.eax);  // 00019519 push eax
        CallAt(c, c.ecx, 0x0001951C);  // 0001951A call ecx
        c.eax = R32(c.esp + 0x10u);  // 0001951C mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00019520 add esp, 0x0C
        return Ret(c);  // 00019523 ret
    }
    c.eax = R32(c.eax + 0x240u);  // 00019524 mov eax, [eax+0x240]
    return Ret(c);  // 0001952A ret
loc_0001952B:
    c.eax = 0u;  // 0001952B xor eax, eax
    return Ret(c);  // 0001952D ret
}

// EntSetInt_19530 (00019530): as ENT_SET_INT(00019530, false, 0x240, 0x008D211C, 0x194, 0x0001957C) was
void EntSetInt_19530(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019530 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019534 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019536 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001958A;  // 00019540 jnl 0x0001958A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019542 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019549 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001958A;  // 0001954E jnz 0x0001958A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019550 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001958A;  // 00019559 jz 0x0001958A
    c.eax = R32(c.eax + 0x240u);  // 0001955B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001958A;  // 00019563 jz 0x0001958A
    c.ecx = R32(0x8D211Cu);  // 00019565 mov ecx, [0x008D211C]
    if (c.ecx != 0) {  // 0001956D jz 0x00019580
        c.edx = c.esp + 0x8u;  // 0001956F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00019573 push edx
        Push(c, 0x194u);  // 00019574 push 0x194
        Push(c, c.eax);  // 00019579 push eax
        CallAt(c, c.ecx, 0x0001957C);  // 0001957A call ecx
        c.esp = c.esp + 0xCu;  // 0001957C add esp, 0x0C
        return Ret(c);  // 0001957F ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 00019580 mov ecx, [esp+0x08]
    W32(c.eax + 0x194u, c.ecx);  // 00019584 mov [eax+0x194], ecx
loc_0001958A:
    return Ret(c);  // 0001958A ret
}

// EntGetInt_19590 (00019590): as ENT_GET_INT(00019590, 0x240, 0x008D20E8, 0x194, 0x000195DC) was
void EntGetInt_19590(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019590 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019594 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019596 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_000195EB;  // 000195A0 jnl 0x000195EB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 000195A2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 000195A9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_000195EB;  // 000195AE jnz 0x000195EB
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 000195B0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_000195EB;  // 000195B9 jz 0x000195EB
    c.eax = R32(c.eax + 0x240u);  // 000195BB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_000195EB;  // 000195C3 jz 0x000195EB
    c.ecx = R32(0x8D20E8u);  // 000195C5 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 000195CD jz 0x000195E4
        c.edx = c.esp + 0x4u;  // 000195CF lea edx, [esp+0x04]
        Push(c, c.edx);  // 000195D3 push edx
        Push(c, 0x194u);  // 000195D4 push 0x194
        Push(c, c.eax);  // 000195D9 push eax
        CallAt(c, c.ecx, 0x000195DC);  // 000195DA call ecx
        c.eax = R32(c.esp + 0x10u);  // 000195DC mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 000195E0 add esp, 0x0C
        return Ret(c);  // 000195E3 ret
    }
    c.eax = R32(c.eax + 0x194u);  // 000195E4 mov eax, [eax+0x194]
    return Ret(c);  // 000195EA ret
loc_000195EB:
    c.eax = 0u;  // 000195EB xor eax, eax
    return Ret(c);  // 000195ED ret
}

// EntSetFloat_195F0 (000195F0): as ENT_SET_FLOAT(000195F0, false, 0x240, 0x008D20E8, 0x7A4, 0x0001963C) was
void EntSetFloat_195F0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000195F0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 000195F4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 000195F6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001964E;  // 00019600 jnl 0x0001964E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019602 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019609 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001964E;  // 0001960E jnz 0x0001964E
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019610 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001964E;  // 00019619 jz 0x0001964E
    c.eax = R32(c.eax + 0x240u);  // 0001961B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001964E;  // 00019623 jz 0x0001964E
    c.ecx = R32(0x8D20E8u);  // 00019625 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001962D jz 0x00019640
        c.edx = c.esp + 0x8u;  // 0001962F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00019633 push edx
        Push(c, 0x7A4u);  // 00019634 push 0x7A4
        Push(c, c.eax);  // 00019639 push eax
        CallAt(c, c.ecx, 0x0001963C);  // 0001963A call ecx
        c.esp = c.esp + 0xCu;  // 0001963C add esp, 0x0C
        return Ret(c);  // 0001963F ret
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00019640 movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x7A4u, c.xmm[0].u[0]);  // 00019646 movss [eax+0x7A4], xmm0
loc_0001964E:
    return Ret(c);  // 0001964E ret
}

// EntGetFloat_19650 (00019650): as ENT_GET_FLOAT(00019650, 0x240, 0x008D20E8, 0x7A4, 0x0001969C) was
void EntGetFloat_19650(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019650 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019654 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019656 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_000196AB;  // 00019660 jnl 0x000196AB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019662 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019669 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_000196AB;  // 0001966E jnz 0x000196AB
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019670 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_000196AB;  // 00019679 jz 0x000196AB
    c.eax = R32(c.eax + 0x240u);  // 0001967B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_000196AB;  // 00019683 jz 0x000196AB
    c.ecx = R32(0x8D20E8u);  // 00019685 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001968D jz 0x000196A4
        c.edx = c.esp + 0x4u;  // 0001968F lea edx, [esp+0x04]
        Push(c, c.edx);  // 00019693 push edx
        Push(c, 0x7A4u);  // 00019694 push 0x7A4
        Push(c, c.eax);  // 00019699 push eax
        CallAt(c, c.ecx, 0x0001969C);  // 0001969A call ecx
        x87_push(c, double(F(c.esp + 0x10u)));  // 0001969C fld [esp+0x10]
        c.esp = c.esp + 0xCu;  // 000196A0 add esp, 0x0C
        return Ret(c);  // 000196A3 ret
    }
    x87_push(c, double(F(c.eax + 0x7A4u)));  // 000196A4 fld [eax+0x7A4]
    return Ret(c);  // 000196AA ret
loc_000196AB:
    x87_push(c, double(F(0x83EAFCu)));  // 000196AB fld [0x0083EAFC]
    return Ret(c);  // 000196B1 ret
}

// EntSetFloat_196C0 (000196C0): as ENT_SET_FLOAT(000196C0, false, 0x240, 0x008D211C, 0x154, 0x0001970C) was
void EntSetFloat_196C0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000196C0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 000196C4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 000196C6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001971E;  // 000196D0 jnl 0x0001971E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 000196D2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 000196D9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001971E;  // 000196DE jnz 0x0001971E
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 000196E0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001971E;  // 000196E9 jz 0x0001971E
    c.eax = R32(c.eax + 0x240u);  // 000196EB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001971E;  // 000196F3 jz 0x0001971E
    c.ecx = R32(0x8D211Cu);  // 000196F5 mov ecx, [0x008D211C]
    if (c.ecx != 0) {  // 000196FD jz 0x00019710
        c.edx = c.esp + 0x8u;  // 000196FF lea edx, [esp+0x08]
        Push(c, c.edx);  // 00019703 push edx
        Push(c, 0x154u);  // 00019704 push 0x154
        Push(c, c.eax);  // 00019709 push eax
        CallAt(c, c.ecx, 0x0001970C);  // 0001970A call ecx
        c.esp = c.esp + 0xCu;  // 0001970C add esp, 0x0C
        return Ret(c);  // 0001970F ret
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00019710 movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x154u, c.xmm[0].u[0]);  // 00019716 movss [eax+0x154], xmm0
loc_0001971E:
    return Ret(c);  // 0001971E ret
}

// EntGetFloat_19720 (00019720): as ENT_GET_FLOAT(00019720, 0x240, 0x008D20E8, 0x154, 0x0001976C) was
void EntGetFloat_19720(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019720 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019724 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019726 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001977B;  // 00019730 jnl 0x0001977B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019732 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019739 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001977B;  // 0001973E jnz 0x0001977B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019740 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001977B;  // 00019749 jz 0x0001977B
    c.eax = R32(c.eax + 0x240u);  // 0001974B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001977B;  // 00019753 jz 0x0001977B
    c.ecx = R32(0x8D20E8u);  // 00019755 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001975D jz 0x00019774
        c.edx = c.esp + 0x4u;  // 0001975F lea edx, [esp+0x04]
        Push(c, c.edx);  // 00019763 push edx
        Push(c, 0x154u);  // 00019764 push 0x154
        Push(c, c.eax);  // 00019769 push eax
        CallAt(c, c.ecx, 0x0001976C);  // 0001976A call ecx
        x87_push(c, double(F(c.esp + 0x10u)));  // 0001976C fld [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00019770 add esp, 0x0C
        return Ret(c);  // 00019773 ret
    }
    x87_push(c, double(F(c.eax + 0x154u)));  // 00019774 fld [eax+0x154]
    return Ret(c);  // 0001977A ret
loc_0001977B:
    x87_push(c, double(F(0x83EAFCu)));  // 0001977B fld [0x0083EAFC]
    return Ret(c);  // 00019781 ret
}

// EntSetFloat_19790 (00019790): as ENT_SET_FLOAT(00019790, false, 0x240, 0x008D20E8, 0x7E4, 0x000197DC) was
void EntSetFloat_19790(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019790 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019794 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019796 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_000197EE;  // 000197A0 jnl 0x000197EE
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 000197A2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 000197A9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_000197EE;  // 000197AE jnz 0x000197EE
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 000197B0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_000197EE;  // 000197B9 jz 0x000197EE
    c.eax = R32(c.eax + 0x240u);  // 000197BB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_000197EE;  // 000197C3 jz 0x000197EE
    c.ecx = R32(0x8D20E8u);  // 000197C5 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 000197CD jz 0x000197E0
        c.edx = c.esp + 0x8u;  // 000197CF lea edx, [esp+0x08]
        Push(c, c.edx);  // 000197D3 push edx
        Push(c, 0x7E4u);  // 000197D4 push 0x7E4
        Push(c, c.eax);  // 000197D9 push eax
        CallAt(c, c.ecx, 0x000197DC);  // 000197DA call ecx
        c.esp = c.esp + 0xCu;  // 000197DC add esp, 0x0C
        return Ret(c);  // 000197DF ret
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 000197E0 movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x7E4u, c.xmm[0].u[0]);  // 000197E6 movss [eax+0x7E4], xmm0
loc_000197EE:
    return Ret(c);  // 000197EE ret
}

// EntGetFloat_197F0 (000197F0): as ENT_GET_FLOAT(000197F0, 0x240, 0x008D20E8, 0x7E4, 0x0001983C) was
void EntGetFloat_197F0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000197F0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 000197F4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 000197F6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001984B;  // 00019800 jnl 0x0001984B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019802 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019809 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001984B;  // 0001980E jnz 0x0001984B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019810 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001984B;  // 00019819 jz 0x0001984B
    c.eax = R32(c.eax + 0x240u);  // 0001981B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001984B;  // 00019823 jz 0x0001984B
    c.ecx = R32(0x8D20E8u);  // 00019825 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001982D jz 0x00019844
        c.edx = c.esp + 0x4u;  // 0001982F lea edx, [esp+0x04]
        Push(c, c.edx);  // 00019833 push edx
        Push(c, 0x7E4u);  // 00019834 push 0x7E4
        Push(c, c.eax);  // 00019839 push eax
        CallAt(c, c.ecx, 0x0001983C);  // 0001983A call ecx
        x87_push(c, double(F(c.esp + 0x10u)));  // 0001983C fld [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00019840 add esp, 0x0C
        return Ret(c);  // 00019843 ret
    }
    x87_push(c, double(F(c.eax + 0x7E4u)));  // 00019844 fld [eax+0x7E4]
    return Ret(c);  // 0001984A ret
loc_0001984B:
    x87_push(c, double(F(0x83EAFCu)));  // 0001984B fld [0x0083EAFC]
    return Ret(c);  // 00019851 ret
}

// EntSetInt_19860 (00019860): as ENT_SET_INT(00019860, false, 0x240, 0x008D20E8, 0x7E8, 0x000198AC) was
void EntSetInt_19860(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019860 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019864 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019866 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_000198BA;  // 00019870 jnl 0x000198BA
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019872 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019879 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_000198BA;  // 0001987E jnz 0x000198BA
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019880 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_000198BA;  // 00019889 jz 0x000198BA
    c.eax = R32(c.eax + 0x240u);  // 0001988B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_000198BA;  // 00019893 jz 0x000198BA
    c.ecx = R32(0x8D20E8u);  // 00019895 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001989D jz 0x000198B0
        c.edx = c.esp + 0x8u;  // 0001989F lea edx, [esp+0x08]
        Push(c, c.edx);  // 000198A3 push edx
        Push(c, 0x7E8u);  // 000198A4 push 0x7E8
        Push(c, c.eax);  // 000198A9 push eax
        CallAt(c, c.ecx, 0x000198AC);  // 000198AA call ecx
        c.esp = c.esp + 0xCu;  // 000198AC add esp, 0x0C
        return Ret(c);  // 000198AF ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 000198B0 mov ecx, [esp+0x08]
    W32(c.eax + 0x7E8u, c.ecx);  // 000198B4 mov [eax+0x7E8], ecx
loc_000198BA:
    return Ret(c);  // 000198BA ret
}

// EntGetInt_198C0 (000198C0): as ENT_GET_INT(000198C0, 0x240, 0x008D20E8, 0x7E8, 0x0001990C) was
void EntGetInt_198C0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000198C0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 000198C4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 000198C6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001991B;  // 000198D0 jnl 0x0001991B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 000198D2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 000198D9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001991B;  // 000198DE jnz 0x0001991B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 000198E0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001991B;  // 000198E9 jz 0x0001991B
    c.eax = R32(c.eax + 0x240u);  // 000198EB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001991B;  // 000198F3 jz 0x0001991B
    c.ecx = R32(0x8D20E8u);  // 000198F5 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 000198FD jz 0x00019914
        c.edx = c.esp + 0x4u;  // 000198FF lea edx, [esp+0x04]
        Push(c, c.edx);  // 00019903 push edx
        Push(c, 0x7E8u);  // 00019904 push 0x7E8
        Push(c, c.eax);  // 00019909 push eax
        CallAt(c, c.ecx, 0x0001990C);  // 0001990A call ecx
        c.eax = R32(c.esp + 0x10u);  // 0001990C mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00019910 add esp, 0x0C
        return Ret(c);  // 00019913 ret
    }
    c.eax = R32(c.eax + 0x7E8u);  // 00019914 mov eax, [eax+0x7E8]
    return Ret(c);  // 0001991A ret
loc_0001991B:
    c.eax = 0u;  // 0001991B xor eax, eax
    return Ret(c);  // 0001991D ret
}

// EntSetInt_19920 (00019920): as ENT_SET_INT(00019920, false, 0x240, 0x008D2124, 0x7EC, 0x0001996C) was
void EntSetInt_19920(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019920 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019924 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019926 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001997A;  // 00019930 jnl 0x0001997A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019932 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019939 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001997A;  // 0001993E jnz 0x0001997A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019940 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001997A;  // 00019949 jz 0x0001997A
    c.eax = R32(c.eax + 0x240u);  // 0001994B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001997A;  // 00019953 jz 0x0001997A
    c.ecx = R32(0x8D2124u);  // 00019955 mov ecx, [0x008D2124]
    if (c.ecx != 0) {  // 0001995D jz 0x00019970
        c.edx = c.esp + 0x8u;  // 0001995F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00019963 push edx
        Push(c, 0x7ECu);  // 00019964 push 0x7EC
        Push(c, c.eax);  // 00019969 push eax
        CallAt(c, c.ecx, 0x0001996C);  // 0001996A call ecx
        c.esp = c.esp + 0xCu;  // 0001996C add esp, 0x0C
        return Ret(c);  // 0001996F ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 00019970 mov ecx, [esp+0x08]
    W32(c.eax + 0x7ECu, c.ecx);  // 00019974 mov [eax+0x7EC], ecx
loc_0001997A:
    return Ret(c);  // 0001997A ret
}

// EntGetInt_19980 (00019980): as ENT_GET_INT(00019980, 0x240, 0x008D2128, 0x7EC, 0x000199CC) was
void EntGetInt_19980(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019980 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019984 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019986 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_000199DB;  // 00019990 jnl 0x000199DB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019992 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019999 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_000199DB;  // 0001999E jnz 0x000199DB
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 000199A0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_000199DB;  // 000199A9 jz 0x000199DB
    c.eax = R32(c.eax + 0x240u);  // 000199AB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_000199DB;  // 000199B3 jz 0x000199DB
    c.ecx = R32(0x8D2128u);  // 000199B5 mov ecx, [0x008D2128]
    if (c.ecx != 0) {  // 000199BD jz 0x000199D4
        c.edx = c.esp + 0x4u;  // 000199BF lea edx, [esp+0x04]
        Push(c, c.edx);  // 000199C3 push edx
        Push(c, 0x7ECu);  // 000199C4 push 0x7EC
        Push(c, c.eax);  // 000199C9 push eax
        CallAt(c, c.ecx, 0x000199CC);  // 000199CA call ecx
        c.eax = R32(c.esp + 0x10u);  // 000199CC mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 000199D0 add esp, 0x0C
        return Ret(c);  // 000199D3 ret
    }
    c.eax = R32(c.eax + 0x7ECu);  // 000199D4 mov eax, [eax+0x7EC]
    return Ret(c);  // 000199DA ret
loc_000199DB:
    c.eax = 0u;  // 000199DB xor eax, eax
    return Ret(c);  // 000199DD ret
}

// EntSetInt_199E0 (000199E0): as ENT_SET_INT(000199E0, false, 0x240, 0x008D2124, 0x1308, 0x00019A2C) was
void EntSetInt_199E0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000199E0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 000199E4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 000199E6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00019A3A;  // 000199F0 jnl 0x00019A3A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 000199F2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 000199F9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00019A3A;  // 000199FE jnz 0x00019A3A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019A00 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00019A3A;  // 00019A09 jz 0x00019A3A
    c.eax = R32(c.eax + 0x240u);  // 00019A0B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00019A3A;  // 00019A13 jz 0x00019A3A
    c.ecx = R32(0x8D2124u);  // 00019A15 mov ecx, [0x008D2124]
    if (c.ecx != 0) {  // 00019A1D jz 0x00019A30
        c.edx = c.esp + 0x8u;  // 00019A1F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00019A23 push edx
        Push(c, 0x1308u);  // 00019A24 push 0x1308
        Push(c, c.eax);  // 00019A29 push eax
        CallAt(c, c.ecx, 0x00019A2C);  // 00019A2A call ecx
        c.esp = c.esp + 0xCu;  // 00019A2C add esp, 0x0C
        return Ret(c);  // 00019A2F ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 00019A30 mov ecx, [esp+0x08]
    W32(c.eax + 0x1308u, c.ecx);  // 00019A34 mov [eax+0x1308], ecx
loc_00019A3A:
    return Ret(c);  // 00019A3A ret
}

// EntGetInt_19A40 (00019A40): as ENT_GET_INT(00019A40, 0x240, 0x008D2128, 0x1308, 0x00019A8C) was
void EntGetInt_19A40(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019A40 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019A44 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019A46 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00019A9B;  // 00019A50 jnl 0x00019A9B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019A52 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019A59 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00019A9B;  // 00019A5E jnz 0x00019A9B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019A60 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00019A9B;  // 00019A69 jz 0x00019A9B
    c.eax = R32(c.eax + 0x240u);  // 00019A6B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00019A9B;  // 00019A73 jz 0x00019A9B
    c.ecx = R32(0x8D2128u);  // 00019A75 mov ecx, [0x008D2128]
    if (c.ecx != 0) {  // 00019A7D jz 0x00019A94
        c.edx = c.esp + 0x4u;  // 00019A7F lea edx, [esp+0x04]
        Push(c, c.edx);  // 00019A83 push edx
        Push(c, 0x1308u);  // 00019A84 push 0x1308
        Push(c, c.eax);  // 00019A89 push eax
        CallAt(c, c.ecx, 0x00019A8C);  // 00019A8A call ecx
        c.eax = R32(c.esp + 0x10u);  // 00019A8C mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00019A90 add esp, 0x0C
        return Ret(c);  // 00019A93 ret
    }
    c.eax = R32(c.eax + 0x1308u);  // 00019A94 mov eax, [eax+0x1308]
    return Ret(c);  // 00019A9A ret
loc_00019A9B:
    c.eax = 0u;  // 00019A9B xor eax, eax
    return Ret(c);  // 00019A9D ret
}

// EntSetString_19AA0 (00019AA0): as ENT_SET_STRING(00019AA0, false, 0x240, 0x008D20E8, 0x0EC, 0x00019AEC, 0x00019B08) was
void EntSetString_19AA0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019AA0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019AA4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019AA6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00019B08;  // 00019AB0 jnl 0x00019B08
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019AB2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019AB9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00019B08;  // 00019ABE jnz 0x00019B08
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019AC0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00019B08;  // 00019AC9 jz 0x00019B08
    c.eax = R32(c.eax + 0x240u);  // 00019ACB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00019B08;  // 00019AD3 jz 0x00019B08
    c.ecx = R32(0x8D20E8u);  // 00019AD5 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00019ADD jz 0x00019AF8
        c.edx = c.esp + 0x8u;  // 00019ADF lea edx, [esp+0x08]
        Push(c, c.edx);  // 00019AE3 push edx
        Push(c, 0xECu);  // 00019AE4 push 0xEC
        Push(c, c.eax);  // 00019AE9 push eax
        CallAt(c, c.ecx, 0x00019AEC);  // 00019AEA call ecx
        c.esp = c.esp + 0xCu;  // 00019AEC add esp, 0x0C
        c.ecx = c.esp + 0x8u;  // 00019AEF lea ecx, [esp+0x08]
        return Jump(c, 0x0011D640);  // 00019AF3 jmp 0x0011D640
    }
    c.ecx = c.esp + 0x8u;  // 00019AF8 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00019AFC push ecx
    c.ecx = c.eax + 0xECu;  // 00019AFD lea ecx, [eax+0xEC]
    CallAt(c, 0x0011D600, 0x00019B08);  // 00019B03 call 0x0011D600
loc_00019B08:
    c.ecx = c.esp + 0x8u;  // 00019B08 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 00019B0C jmp 0x0011D640
}

// EntGetString_19B20 (00019B20): as ENT_GET_STRING(00019B20, 0x240, 0x008D20E8, 0x0EC, 0x00019B6C, 0x00019B79, 0x00019B8C, 0x00019B95, 0x00019BAC, 0x00019BBE) was
void EntGetString_19B20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 00019B20 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 00019B24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019B26 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00019B30 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00019BB1;  // 00019B31 jnl 0x00019BB1
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019B33 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019B3A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00019BB1;  // 00019B3F jnz 0x00019BB1
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019B41 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00019BB1;  // 00019B4A jz 0x00019BB1
    c.esi = R32(c.eax + 0x240u);  // 00019B4C mov esi, [eax+0x240]
    if (c.esi == 0) goto loc_00019BB1;  // 00019B54 jz 0x00019BB1
    Push(c, c.edi);  // 00019B56 push edi
    c.edi = R32(0x8D20E8u);  // 00019B57 mov edi, [0x008D20E8]
    if (c.edi != 0) {  // 00019B5F jz 0x00019B9A
        Push(c, 0x0u);  // 00019B61 push 0x00
        c.ecx = c.esp + 0x14u;  // 00019B63 lea ecx, [esp+0x14]
        CallAt(c, 0x0011D5D0, 0x00019B6C);  // 00019B67 call 0x0011D5D0
        c.eax = c.esp + 0x10u;  // 00019B6C lea eax, [esp+0x10]
        Push(c, c.eax);  // 00019B70 push eax
        Push(c, 0xECu);  // 00019B71 push 0xEC
        Push(c, c.esi);  // 00019B76 push esi
        CallAt(c, c.edi, 0x00019B79);  // 00019B77 call edi
        c.esi = R32(c.esp + 0x18u);  // 00019B79 mov esi, [esp+0x18]
        c.esp = c.esp + 0xCu;  // 00019B7D add esp, 0x0C
        c.ecx = c.esp + 0x10u;  // 00019B80 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00019B84 push ecx
        c.ecx = c.esi;  // 00019B85 mov ecx, esi
        CallAt(c, 0x0011D5E0, 0x00019B8C);  // 00019B87 call 0x0011D5E0
        c.ecx = c.esp + 0x10u;  // 00019B8C lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x00019B95);  // 00019B90 call 0x0011D640
        c.edi = Pop(c);  // 00019B95 pop edi
        c.eax = c.esi;  // 00019B96 mov eax, esi
        c.esi = Pop(c);  // 00019B98 pop esi
        return Ret(c);  // 00019B99 ret
    }
    c.esi = c.esi + 0xECu;  // 00019B9A add esi, 0xEC
    Push(c, c.esi);  // 00019BA0 push esi
    c.esi = R32(c.esp + 0x10u);  // 00019BA1 mov esi, [esp+0x10]
    c.ecx = c.esi;  // 00019BA5 mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x00019BAC);  // 00019BA7 call 0x0011D5E0
    c.edi = Pop(c);  // 00019BAC pop edi
    c.eax = c.esi;  // 00019BAD mov eax, esi
    c.esi = Pop(c);  // 00019BAF pop esi
    return Ret(c);  // 00019BB0 ret
loc_00019BB1:
    c.esi = R32(c.esp + 0x8u);  // 00019BB1 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 00019BB5 push 0x00
    c.ecx = c.esi;  // 00019BB7 mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x00019BBE);  // 00019BB9 call 0x0011D5D0
    c.eax = c.esi;  // 00019BBE mov eax, esi
    c.esi = Pop(c);  // 00019BC0 pop esi
    return Ret(c);  // 00019BC1 ret
}

// EntSetInt_19BD0 (00019BD0): as ENT_SET_INT(00019BD0, false, 0x240, 0x008D20E8, 0x0F0, 0x00019C1C) was
void EntSetInt_19BD0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019BD0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019BD4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019BD6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00019C2A;  // 00019BE0 jnl 0x00019C2A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019BE2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019BE9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00019C2A;  // 00019BEE jnz 0x00019C2A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019BF0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00019C2A;  // 00019BF9 jz 0x00019C2A
    c.eax = R32(c.eax + 0x240u);  // 00019BFB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00019C2A;  // 00019C03 jz 0x00019C2A
    c.ecx = R32(0x8D20E8u);  // 00019C05 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00019C0D jz 0x00019C20
        c.edx = c.esp + 0x8u;  // 00019C0F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00019C13 push edx
        Push(c, 0xF0u);  // 00019C14 push 0xF0
        Push(c, c.eax);  // 00019C19 push eax
        CallAt(c, c.ecx, 0x00019C1C);  // 00019C1A call ecx
        c.esp = c.esp + 0xCu;  // 00019C1C add esp, 0x0C
        return Ret(c);  // 00019C1F ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 00019C20 mov ecx, [esp+0x08]
    W32(c.eax + 0xF0u, c.ecx);  // 00019C24 mov [eax+0xF0], ecx
loc_00019C2A:
    return Ret(c);  // 00019C2A ret
}

// EntGetInt_19C30 (00019C30): as ENT_GET_INT(00019C30, 0x240, 0x008D20E8, 0x0F0, 0x00019C7C) was
void EntGetInt_19C30(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019C30 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019C34 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019C36 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00019C8B;  // 00019C40 jnl 0x00019C8B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019C42 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019C49 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00019C8B;  // 00019C4E jnz 0x00019C8B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019C50 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00019C8B;  // 00019C59 jz 0x00019C8B
    c.eax = R32(c.eax + 0x240u);  // 00019C5B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00019C8B;  // 00019C63 jz 0x00019C8B
    c.ecx = R32(0x8D20E8u);  // 00019C65 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00019C6D jz 0x00019C84
        c.edx = c.esp + 0x4u;  // 00019C6F lea edx, [esp+0x04]
        Push(c, c.edx);  // 00019C73 push edx
        Push(c, 0xF0u);  // 00019C74 push 0xF0
        Push(c, c.eax);  // 00019C79 push eax
        CallAt(c, c.ecx, 0x00019C7C);  // 00019C7A call ecx
        c.eax = R32(c.esp + 0x10u);  // 00019C7C mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00019C80 add esp, 0x0C
        return Ret(c);  // 00019C83 ret
    }
    c.eax = R32(c.eax + 0xF0u);  // 00019C84 mov eax, [eax+0xF0]
    return Ret(c);  // 00019C8A ret
loc_00019C8B:
    c.eax = 0u;  // 00019C8B xor eax, eax
    return Ret(c);  // 00019C8D ret
}

// EntSetInt_19C90 (00019C90): as ENT_SET_INT(00019C90, false, 0x240, 0x008D20E8, 0x0F4, 0x00019CDC) was
void EntSetInt_19C90(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019C90 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019C94 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019C96 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00019CEA;  // 00019CA0 jnl 0x00019CEA
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019CA2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019CA9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00019CEA;  // 00019CAE jnz 0x00019CEA
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019CB0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00019CEA;  // 00019CB9 jz 0x00019CEA
    c.eax = R32(c.eax + 0x240u);  // 00019CBB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00019CEA;  // 00019CC3 jz 0x00019CEA
    c.ecx = R32(0x8D20E8u);  // 00019CC5 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00019CCD jz 0x00019CE0
        c.edx = c.esp + 0x8u;  // 00019CCF lea edx, [esp+0x08]
        Push(c, c.edx);  // 00019CD3 push edx
        Push(c, 0xF4u);  // 00019CD4 push 0xF4
        Push(c, c.eax);  // 00019CD9 push eax
        CallAt(c, c.ecx, 0x00019CDC);  // 00019CDA call ecx
        c.esp = c.esp + 0xCu;  // 00019CDC add esp, 0x0C
        return Ret(c);  // 00019CDF ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 00019CE0 mov ecx, [esp+0x08]
    W32(c.eax + 0xF4u, c.ecx);  // 00019CE4 mov [eax+0xF4], ecx
loc_00019CEA:
    return Ret(c);  // 00019CEA ret
}

// EntGetInt_19CF0 (00019CF0): as ENT_GET_INT(00019CF0, 0x240, 0x008D20E8, 0x0F4, 0x00019D3C) was
void EntGetInt_19CF0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019CF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019CF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019CF6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00019D4B;  // 00019D00 jnl 0x00019D4B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019D02 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019D09 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00019D4B;  // 00019D0E jnz 0x00019D4B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019D10 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00019D4B;  // 00019D19 jz 0x00019D4B
    c.eax = R32(c.eax + 0x240u);  // 00019D1B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00019D4B;  // 00019D23 jz 0x00019D4B
    c.ecx = R32(0x8D20E8u);  // 00019D25 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00019D2D jz 0x00019D44
        c.edx = c.esp + 0x4u;  // 00019D2F lea edx, [esp+0x04]
        Push(c, c.edx);  // 00019D33 push edx
        Push(c, 0xF4u);  // 00019D34 push 0xF4
        Push(c, c.eax);  // 00019D39 push eax
        CallAt(c, c.ecx, 0x00019D3C);  // 00019D3A call ecx
        c.eax = R32(c.esp + 0x10u);  // 00019D3C mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00019D40 add esp, 0x0C
        return Ret(c);  // 00019D43 ret
    }
    c.eax = R32(c.eax + 0xF4u);  // 00019D44 mov eax, [eax+0xF4]
    return Ret(c);  // 00019D4A ret
loc_00019D4B:
    c.eax = 0u;  // 00019D4B xor eax, eax
    return Ret(c);  // 00019D4D ret
}

// EntSetString_19D50 (00019D50): as ENT_SET_STRING(00019D50, false, 0x240, 0x008D20E8, 0x0F8, 0x00019D9C, 0x00019DB8) was
void EntSetString_19D50(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019D50 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019D54 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019D56 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00019DB8;  // 00019D60 jnl 0x00019DB8
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019D62 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019D69 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00019DB8;  // 00019D6E jnz 0x00019DB8
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019D70 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00019DB8;  // 00019D79 jz 0x00019DB8
    c.eax = R32(c.eax + 0x240u);  // 00019D7B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00019DB8;  // 00019D83 jz 0x00019DB8
    c.ecx = R32(0x8D20E8u);  // 00019D85 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00019D8D jz 0x00019DA8
        c.edx = c.esp + 0x8u;  // 00019D8F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00019D93 push edx
        Push(c, 0xF8u);  // 00019D94 push 0xF8
        Push(c, c.eax);  // 00019D99 push eax
        CallAt(c, c.ecx, 0x00019D9C);  // 00019D9A call ecx
        c.esp = c.esp + 0xCu;  // 00019D9C add esp, 0x0C
        c.ecx = c.esp + 0x8u;  // 00019D9F lea ecx, [esp+0x08]
        return Jump(c, 0x0011D640);  // 00019DA3 jmp 0x0011D640
    }
    c.ecx = c.esp + 0x8u;  // 00019DA8 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00019DAC push ecx
    c.ecx = c.eax + 0xF8u;  // 00019DAD lea ecx, [eax+0xF8]
    CallAt(c, 0x0011D600, 0x00019DB8);  // 00019DB3 call 0x0011D600
loc_00019DB8:
    c.ecx = c.esp + 0x8u;  // 00019DB8 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 00019DBC jmp 0x0011D640
}

// EntGetString_19DD0 (00019DD0): as ENT_GET_STRING(00019DD0, 0x240, 0x008D20E8, 0x0F8, 0x00019E1C, 0x00019E29, 0x00019E3C, 0x00019E45, 0x00019E5C, 0x00019E6E) was
void EntGetString_19DD0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 00019DD0 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 00019DD4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019DD6 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00019DE0 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00019E61;  // 00019DE1 jnl 0x00019E61
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019DE3 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019DEA shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00019E61;  // 00019DEF jnz 0x00019E61
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019DF1 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00019E61;  // 00019DFA jz 0x00019E61
    c.esi = R32(c.eax + 0x240u);  // 00019DFC mov esi, [eax+0x240]
    if (c.esi == 0) goto loc_00019E61;  // 00019E04 jz 0x00019E61
    Push(c, c.edi);  // 00019E06 push edi
    c.edi = R32(0x8D20E8u);  // 00019E07 mov edi, [0x008D20E8]
    if (c.edi != 0) {  // 00019E0F jz 0x00019E4A
        Push(c, 0x0u);  // 00019E11 push 0x00
        c.ecx = c.esp + 0x14u;  // 00019E13 lea ecx, [esp+0x14]
        CallAt(c, 0x0011D5D0, 0x00019E1C);  // 00019E17 call 0x0011D5D0
        c.eax = c.esp + 0x10u;  // 00019E1C lea eax, [esp+0x10]
        Push(c, c.eax);  // 00019E20 push eax
        Push(c, 0xF8u);  // 00019E21 push 0xF8
        Push(c, c.esi);  // 00019E26 push esi
        CallAt(c, c.edi, 0x00019E29);  // 00019E27 call edi
        c.esi = R32(c.esp + 0x18u);  // 00019E29 mov esi, [esp+0x18]
        c.esp = c.esp + 0xCu;  // 00019E2D add esp, 0x0C
        c.ecx = c.esp + 0x10u;  // 00019E30 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00019E34 push ecx
        c.ecx = c.esi;  // 00019E35 mov ecx, esi
        CallAt(c, 0x0011D5E0, 0x00019E3C);  // 00019E37 call 0x0011D5E0
        c.ecx = c.esp + 0x10u;  // 00019E3C lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x00019E45);  // 00019E40 call 0x0011D640
        c.edi = Pop(c);  // 00019E45 pop edi
        c.eax = c.esi;  // 00019E46 mov eax, esi
        c.esi = Pop(c);  // 00019E48 pop esi
        return Ret(c);  // 00019E49 ret
    }
    c.esi = c.esi + 0xF8u;  // 00019E4A add esi, 0xF8
    Push(c, c.esi);  // 00019E50 push esi
    c.esi = R32(c.esp + 0x10u);  // 00019E51 mov esi, [esp+0x10]
    c.ecx = c.esi;  // 00019E55 mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x00019E5C);  // 00019E57 call 0x0011D5E0
    c.edi = Pop(c);  // 00019E5C pop edi
    c.eax = c.esi;  // 00019E5D mov eax, esi
    c.esi = Pop(c);  // 00019E5F pop esi
    return Ret(c);  // 00019E60 ret
loc_00019E61:
    c.esi = R32(c.esp + 0x8u);  // 00019E61 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 00019E65 push 0x00
    c.ecx = c.esi;  // 00019E67 mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x00019E6E);  // 00019E69 call 0x0011D5D0
    c.eax = c.esi;  // 00019E6E mov eax, esi
    c.esi = Pop(c);  // 00019E70 pop esi
    return Ret(c);  // 00019E71 ret
}

// EntSetInt_19E80 (00019E80): as ENT_SET_INT(00019E80, false, 0x240, 0x008D20E8, 0x7D8, 0x00019ECC) was
void EntSetInt_19E80(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019E80 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019E84 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019E86 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00019EDA;  // 00019E90 jnl 0x00019EDA
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019E92 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019E99 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00019EDA;  // 00019E9E jnz 0x00019EDA
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019EA0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00019EDA;  // 00019EA9 jz 0x00019EDA
    c.eax = R32(c.eax + 0x240u);  // 00019EAB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00019EDA;  // 00019EB3 jz 0x00019EDA
    c.ecx = R32(0x8D20E8u);  // 00019EB5 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00019EBD jz 0x00019ED0
        c.edx = c.esp + 0x8u;  // 00019EBF lea edx, [esp+0x08]
        Push(c, c.edx);  // 00019EC3 push edx
        Push(c, 0x7D8u);  // 00019EC4 push 0x7D8
        Push(c, c.eax);  // 00019EC9 push eax
        CallAt(c, c.ecx, 0x00019ECC);  // 00019ECA call ecx
        c.esp = c.esp + 0xCu;  // 00019ECC add esp, 0x0C
        return Ret(c);  // 00019ECF ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 00019ED0 mov ecx, [esp+0x08]
    W32(c.eax + 0x7D8u, c.ecx);  // 00019ED4 mov [eax+0x7D8], ecx
loc_00019EDA:
    return Ret(c);  // 00019EDA ret
}

// EntGetInt_19EE0 (00019EE0): as ENT_GET_INT(00019EE0, 0x240, 0x008D20E8, 0x7D8, 0x00019F2C) was
void EntGetInt_19EE0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019EE0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019EE4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019EE6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00019F3B;  // 00019EF0 jnl 0x00019F3B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019EF2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019EF9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00019F3B;  // 00019EFE jnz 0x00019F3B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019F00 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00019F3B;  // 00019F09 jz 0x00019F3B
    c.eax = R32(c.eax + 0x240u);  // 00019F0B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00019F3B;  // 00019F13 jz 0x00019F3B
    c.ecx = R32(0x8D20E8u);  // 00019F15 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00019F1D jz 0x00019F34
        c.edx = c.esp + 0x4u;  // 00019F1F lea edx, [esp+0x04]
        Push(c, c.edx);  // 00019F23 push edx
        Push(c, 0x7D8u);  // 00019F24 push 0x7D8
        Push(c, c.eax);  // 00019F29 push eax
        CallAt(c, c.ecx, 0x00019F2C);  // 00019F2A call ecx
        c.eax = R32(c.esp + 0x10u);  // 00019F2C mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00019F30 add esp, 0x0C
        return Ret(c);  // 00019F33 ret
    }
    c.eax = R32(c.eax + 0x7D8u);  // 00019F34 mov eax, [eax+0x7D8]
    return Ret(c);  // 00019F3A ret
loc_00019F3B:
    c.eax = 0u;  // 00019F3B xor eax, eax
    return Ret(c);  // 00019F3D ret
}

// EntSetFloat_19F40 (00019F40): as ENT_SET_FLOAT(00019F40, false, 0x240, 0x008D2120, 0x130C, 0x00019F8C) was
void EntSetFloat_19F40(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019F40 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019F44 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019F46 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00019F9E;  // 00019F50 jnl 0x00019F9E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019F52 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019F59 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00019F9E;  // 00019F5E jnz 0x00019F9E
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019F60 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00019F9E;  // 00019F69 jz 0x00019F9E
    c.eax = R32(c.eax + 0x240u);  // 00019F6B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00019F9E;  // 00019F73 jz 0x00019F9E
    c.ecx = R32(0x8D2120u);  // 00019F75 mov ecx, [0x008D2120]
    if (c.ecx != 0) {  // 00019F7D jz 0x00019F90
        c.edx = c.esp + 0x8u;  // 00019F7F lea edx, [esp+0x08]
        Push(c, c.edx);  // 00019F83 push edx
        Push(c, 0x130Cu);  // 00019F84 push 0x130C
        Push(c, c.eax);  // 00019F89 push eax
        CallAt(c, c.ecx, 0x00019F8C);  // 00019F8A call ecx
        c.esp = c.esp + 0xCu;  // 00019F8C add esp, 0x0C
        return Ret(c);  // 00019F8F ret
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00019F90 movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x130Cu, c.xmm[0].u[0]);  // 00019F96 movss [eax+0x130C], xmm0
loc_00019F9E:
    return Ret(c);  // 00019F9E ret
}

// EntGetFloat_19FA0 (00019FA0): as ENT_GET_FLOAT(00019FA0, 0x240, 0x008D20E8, 0x130C, 0x00019FEC) was
void EntGetFloat_19FA0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00019FA0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00019FA4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00019FA6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00019FFB;  // 00019FB0 jnl 0x00019FFB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00019FB2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00019FB9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00019FFB;  // 00019FBE jnz 0x00019FFB
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00019FC0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00019FFB;  // 00019FC9 jz 0x00019FFB
    c.eax = R32(c.eax + 0x240u);  // 00019FCB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00019FFB;  // 00019FD3 jz 0x00019FFB
    c.ecx = R32(0x8D20E8u);  // 00019FD5 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00019FDD jz 0x00019FF4
        c.edx = c.esp + 0x4u;  // 00019FDF lea edx, [esp+0x04]
        Push(c, c.edx);  // 00019FE3 push edx
        Push(c, 0x130Cu);  // 00019FE4 push 0x130C
        Push(c, c.eax);  // 00019FE9 push eax
        CallAt(c, c.ecx, 0x00019FEC);  // 00019FEA call ecx
        x87_push(c, double(F(c.esp + 0x10u)));  // 00019FEC fld [esp+0x10]
        c.esp = c.esp + 0xCu;  // 00019FF0 add esp, 0x0C
        return Ret(c);  // 00019FF3 ret
    }
    x87_push(c, double(F(c.eax + 0x130Cu)));  // 00019FF4 fld [eax+0x130C]
    return Ret(c);  // 00019FFA ret
loc_00019FFB:
    x87_push(c, double(F(0x83EAFCu)));  // 00019FFB fld [0x0083EAFC]
    return Ret(c);  // 0001A001 ret
}

// EntSetInt_1A010 (0001A010): as ENT_SET_INT(0001A010, false, 0x240, 0x008D211C, 0x1310, 0x0001A05C) was
void EntSetInt_1A010(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001A010 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001A014 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001A016 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001A06A;  // 0001A020 jnl 0x0001A06A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001A022 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001A029 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001A06A;  // 0001A02E jnz 0x0001A06A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001A030 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001A06A;  // 0001A039 jz 0x0001A06A
    c.eax = R32(c.eax + 0x240u);  // 0001A03B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001A06A;  // 0001A043 jz 0x0001A06A
    c.ecx = R32(0x8D211Cu);  // 0001A045 mov ecx, [0x008D211C]
    if (c.ecx != 0) {  // 0001A04D jz 0x0001A060
        c.edx = c.esp + 0x8u;  // 0001A04F lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001A053 push edx
        Push(c, 0x1310u);  // 0001A054 push 0x1310
        Push(c, c.eax);  // 0001A059 push eax
        CallAt(c, c.ecx, 0x0001A05C);  // 0001A05A call ecx
        c.esp = c.esp + 0xCu;  // 0001A05C add esp, 0x0C
        return Ret(c);  // 0001A05F ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 0001A060 mov ecx, [esp+0x08]
    W32(c.eax + 0x1310u, c.ecx);  // 0001A064 mov [eax+0x1310], ecx
loc_0001A06A:
    return Ret(c);  // 0001A06A ret
}

// EntGetWord_1A070 (0001A070): as ENT_GET_WORD(0001A070, 0x240, 0x008D20E8, 0x1310, 0x0001A0C4) was
void EntGetWord_1A070(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 0001A070 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 0001A074 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001A076 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001A0DF;  // 0001A080 jnl 0x0001A0DF
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001A082 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001A089 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001A0DF;  // 0001A08E jnz 0x0001A0DF
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001A090 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001A0DF;  // 0001A099 jz 0x0001A0DF
    c.eax = R32(c.eax + 0x240u);  // 0001A09B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001A0DF;  // 0001A0A3 jz 0x0001A0DF
    c.ecx = R32(0x8D20E8u);  // 0001A0A5 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001A0AD jz 0x0001A0D2
        c.edx = c.esp + 0x8u;  // 0001A0AF lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001A0B3 push edx
        Push(c, 0x1310u);  // 0001A0B4 push 0x1310
        Push(c, c.eax);  // 0001A0B9 push eax
        W32(c.esp + 0x14u, 0x0u);  // 0001A0BA mov dword ptr [esp+0x14], 0x00
        CallAt(c, c.ecx, 0x0001A0C4);  // 0001A0C2 call ecx
        c.eax = R32(c.esp + 0x10u);  // 0001A0C4 mov eax, [esp+0x10]
        c.ecx = R32(c.esp + 0x14u);  // 0001A0C8 mov ecx, [esp+0x14]
        c.esp = c.esp + 0xCu;  // 0001A0CC add esp, 0x0C
        W32(c.eax, c.ecx);  // 0001A0CF mov [eax], ecx
        return Ret(c);  // 0001A0D1 ret
    }
    c.edx = R32(c.eax + 0x1310u);  // 0001A0D2 mov edx, [eax+0x1310]
    c.eax = R32(c.esp + 0x4u);  // 0001A0D8 mov eax, [esp+0x04]
    W32(c.eax, c.edx);  // 0001A0DC mov [eax], edx
    return Ret(c);  // 0001A0DE ret
loc_0001A0DF:
    c.eax = R32(c.esp + 0x4u);  // 0001A0DF mov eax, [esp+0x04]
    W32(c.eax, 0x0u);  // 0001A0E3 mov dword ptr [eax], 0x00
    return Ret(c);  // 0001A0E9 ret
}

// EntSetInt_1A0F0 (0001A0F0): as ENT_SET_INT(0001A0F0, false, 0x240, 0x008D212C, 0x131C, 0x0001A13C) was
void EntSetInt_1A0F0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001A0F0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001A0F4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001A0F6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001A14A;  // 0001A100 jnl 0x0001A14A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001A102 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001A109 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001A14A;  // 0001A10E jnz 0x0001A14A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001A110 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001A14A;  // 0001A119 jz 0x0001A14A
    c.eax = R32(c.eax + 0x240u);  // 0001A11B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001A14A;  // 0001A123 jz 0x0001A14A
    c.ecx = R32(0x8D212Cu);  // 0001A125 mov ecx, [0x008D212C]
    if (c.ecx != 0) {  // 0001A12D jz 0x0001A140
        c.edx = c.esp + 0x8u;  // 0001A12F lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001A133 push edx
        Push(c, 0x131Cu);  // 0001A134 push 0x131C
        Push(c, c.eax);  // 0001A139 push eax
        CallAt(c, c.ecx, 0x0001A13C);  // 0001A13A call ecx
        c.esp = c.esp + 0xCu;  // 0001A13C add esp, 0x0C
        return Ret(c);  // 0001A13F ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 0001A140 mov ecx, [esp+0x08]
    W32(c.eax + 0x131Cu, c.ecx);  // 0001A144 mov [eax+0x131C], ecx
loc_0001A14A:
    return Ret(c);  // 0001A14A ret
}

// EntGetInt_1A150 (0001A150): as ENT_GET_INT(0001A150, 0x240, 0x008D2130, 0x131C, 0x0001A19C) was
void EntGetInt_1A150(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001A150 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001A154 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001A156 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001A1AB;  // 0001A160 jnl 0x0001A1AB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001A162 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001A169 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001A1AB;  // 0001A16E jnz 0x0001A1AB
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001A170 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001A1AB;  // 0001A179 jz 0x0001A1AB
    c.eax = R32(c.eax + 0x240u);  // 0001A17B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001A1AB;  // 0001A183 jz 0x0001A1AB
    c.ecx = R32(0x8D2130u);  // 0001A185 mov ecx, [0x008D2130]
    if (c.ecx != 0) {  // 0001A18D jz 0x0001A1A4
        c.edx = c.esp + 0x4u;  // 0001A18F lea edx, [esp+0x04]
        Push(c, c.edx);  // 0001A193 push edx
        Push(c, 0x131Cu);  // 0001A194 push 0x131C
        Push(c, c.eax);  // 0001A199 push eax
        CallAt(c, c.ecx, 0x0001A19C);  // 0001A19A call ecx
        c.eax = R32(c.esp + 0x10u);  // 0001A19C mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 0001A1A0 add esp, 0x0C
        return Ret(c);  // 0001A1A3 ret
    }
    c.eax = R32(c.eax + 0x131Cu);  // 0001A1A4 mov eax, [eax+0x131C]
    return Ret(c);  // 0001A1AA ret
loc_0001A1AB:
    c.eax = 0u;  // 0001A1AB xor eax, eax
    return Ret(c);  // 0001A1AD ret
}

// EntSetInt_1A1B0 (0001A1B0): as ENT_SET_INT(0001A1B0, false, 0x240, 0x008D20E8, 0x1328, 0x0001A1FC) was
void EntSetInt_1A1B0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001A1B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001A1B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001A1B6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001A20A;  // 0001A1C0 jnl 0x0001A20A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001A1C2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001A1C9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001A20A;  // 0001A1CE jnz 0x0001A20A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001A1D0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001A20A;  // 0001A1D9 jz 0x0001A20A
    c.eax = R32(c.eax + 0x240u);  // 0001A1DB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001A20A;  // 0001A1E3 jz 0x0001A20A
    c.ecx = R32(0x8D20E8u);  // 0001A1E5 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001A1ED jz 0x0001A200
        c.edx = c.esp + 0x8u;  // 0001A1EF lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001A1F3 push edx
        Push(c, 0x1328u);  // 0001A1F4 push 0x1328
        Push(c, c.eax);  // 0001A1F9 push eax
        CallAt(c, c.ecx, 0x0001A1FC);  // 0001A1FA call ecx
        c.esp = c.esp + 0xCu;  // 0001A1FC add esp, 0x0C
        return Ret(c);  // 0001A1FF ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 0001A200 mov ecx, [esp+0x08]
    W32(c.eax + 0x1328u, c.ecx);  // 0001A204 mov [eax+0x1328], ecx
loc_0001A20A:
    return Ret(c);  // 0001A20A ret
}

// EntGetInt_1A210 (0001A210): as ENT_GET_INT(0001A210, 0x240, 0x008D20E8, 0x1328, 0x0001A25C) was
void EntGetInt_1A210(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001A210 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001A214 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001A216 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001A26B;  // 0001A220 jnl 0x0001A26B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001A222 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001A229 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001A26B;  // 0001A22E jnz 0x0001A26B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001A230 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001A26B;  // 0001A239 jz 0x0001A26B
    c.eax = R32(c.eax + 0x240u);  // 0001A23B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001A26B;  // 0001A243 jz 0x0001A26B
    c.ecx = R32(0x8D20E8u);  // 0001A245 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001A24D jz 0x0001A264
        c.edx = c.esp + 0x4u;  // 0001A24F lea edx, [esp+0x04]
        Push(c, c.edx);  // 0001A253 push edx
        Push(c, 0x1328u);  // 0001A254 push 0x1328
        Push(c, c.eax);  // 0001A259 push eax
        CallAt(c, c.ecx, 0x0001A25C);  // 0001A25A call ecx
        c.eax = R32(c.esp + 0x10u);  // 0001A25C mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 0001A260 add esp, 0x0C
        return Ret(c);  // 0001A263 ret
    }
    c.eax = R32(c.eax + 0x1328u);  // 0001A264 mov eax, [eax+0x1328]
    return Ret(c);  // 0001A26A ret
loc_0001A26B:
    c.eax = 0u;  // 0001A26B xor eax, eax
    return Ret(c);  // 0001A26D ret
}

// EntSetInt_1A270 (0001A270): as ENT_SET_INT(0001A270, false, 0x240, 0x008D213C, 0x12A0, 0x0001A2BC) was
void EntSetInt_1A270(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001A270 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001A274 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001A276 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001A2CA;  // 0001A280 jnl 0x0001A2CA
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001A282 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001A289 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001A2CA;  // 0001A28E jnz 0x0001A2CA
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001A290 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001A2CA;  // 0001A299 jz 0x0001A2CA
    c.eax = R32(c.eax + 0x240u);  // 0001A29B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001A2CA;  // 0001A2A3 jz 0x0001A2CA
    c.ecx = R32(0x8D213Cu);  // 0001A2A5 mov ecx, [0x008D213C]
    if (c.ecx != 0) {  // 0001A2AD jz 0x0001A2C0
        c.edx = c.esp + 0x8u;  // 0001A2AF lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001A2B3 push edx
        Push(c, 0x12A0u);  // 0001A2B4 push 0x12A0
        Push(c, c.eax);  // 0001A2B9 push eax
        CallAt(c, c.ecx, 0x0001A2BC);  // 0001A2BA call ecx
        c.esp = c.esp + 0xCu;  // 0001A2BC add esp, 0x0C
        return Ret(c);  // 0001A2BF ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 0001A2C0 mov ecx, [esp+0x08]
    W32(c.eax + 0x12A0u, c.ecx);  // 0001A2C4 mov [eax+0x12A0], ecx
loc_0001A2CA:
    return Ret(c);  // 0001A2CA ret
}

// EntGetWord_1A2D0 (0001A2D0): as ENT_GET_WORD(0001A2D0, 0x240, 0x008D2140, 0x12A0, 0x0001A324) was
void EntGetWord_1A2D0(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 0001A2D0 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 0001A2D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001A2D6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001A33F;  // 0001A2E0 jnl 0x0001A33F
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001A2E2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001A2E9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001A33F;  // 0001A2EE jnz 0x0001A33F
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001A2F0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001A33F;  // 0001A2F9 jz 0x0001A33F
    c.eax = R32(c.eax + 0x240u);  // 0001A2FB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001A33F;  // 0001A303 jz 0x0001A33F
    c.ecx = R32(0x8D2140u);  // 0001A305 mov ecx, [0x008D2140]
    if (c.ecx != 0) {  // 0001A30D jz 0x0001A332
        c.edx = c.esp + 0x8u;  // 0001A30F lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001A313 push edx
        Push(c, 0x12A0u);  // 0001A314 push 0x12A0
        Push(c, c.eax);  // 0001A319 push eax
        W32(c.esp + 0x14u, 0x0u);  // 0001A31A mov dword ptr [esp+0x14], 0x00
        CallAt(c, c.ecx, 0x0001A324);  // 0001A322 call ecx
        c.eax = R32(c.esp + 0x10u);  // 0001A324 mov eax, [esp+0x10]
        c.ecx = R32(c.esp + 0x14u);  // 0001A328 mov ecx, [esp+0x14]
        c.esp = c.esp + 0xCu;  // 0001A32C add esp, 0x0C
        W32(c.eax, c.ecx);  // 0001A32F mov [eax], ecx
        return Ret(c);  // 0001A331 ret
    }
    c.edx = R32(c.eax + 0x12A0u);  // 0001A332 mov edx, [eax+0x12A0]
    c.eax = R32(c.esp + 0x4u);  // 0001A338 mov eax, [esp+0x04]
    W32(c.eax, c.edx);  // 0001A33C mov [eax], edx
    return Ret(c);  // 0001A33E ret
loc_0001A33F:
    c.eax = R32(c.esp + 0x4u);  // 0001A33F mov eax, [esp+0x04]
    W32(c.eax, 0x0u);  // 0001A343 mov dword ptr [eax], 0x00
    return Ret(c);  // 0001A349 ret
}

// EntSetInt_1A350 (0001A350): as ENT_SET_INT(0001A350, false, 0x240, 0x008D20E8, 0x0CC, 0x0001A39C) was
void EntSetInt_1A350(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001A350 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001A354 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001A356 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001A3AA;  // 0001A360 jnl 0x0001A3AA
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001A362 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001A369 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001A3AA;  // 0001A36E jnz 0x0001A3AA
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001A370 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001A3AA;  // 0001A379 jz 0x0001A3AA
    c.eax = R32(c.eax + 0x240u);  // 0001A37B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001A3AA;  // 0001A383 jz 0x0001A3AA
    c.ecx = R32(0x8D20E8u);  // 0001A385 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001A38D jz 0x0001A3A0
        c.edx = c.esp + 0x8u;  // 0001A38F lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001A393 push edx
        Push(c, 0xCCu);  // 0001A394 push 0xCC
        Push(c, c.eax);  // 0001A399 push eax
        CallAt(c, c.ecx, 0x0001A39C);  // 0001A39A call ecx
        c.esp = c.esp + 0xCu;  // 0001A39C add esp, 0x0C
        return Ret(c);  // 0001A39F ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 0001A3A0 mov ecx, [esp+0x08]
    W32(c.eax + 0xCCu, c.ecx);  // 0001A3A4 mov [eax+0xCC], ecx
loc_0001A3AA:
    return Ret(c);  // 0001A3AA ret
}

// EntGetInt_1A3B0 (0001A3B0): as ENT_GET_INT(0001A3B0, 0x240, 0x008D20E8, 0x0CC, 0x0001A3FC) was
void EntGetInt_1A3B0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001A3B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001A3B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001A3B6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001A40B;  // 0001A3C0 jnl 0x0001A40B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001A3C2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001A3C9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001A40B;  // 0001A3CE jnz 0x0001A40B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001A3D0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001A40B;  // 0001A3D9 jz 0x0001A40B
    c.eax = R32(c.eax + 0x240u);  // 0001A3DB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001A40B;  // 0001A3E3 jz 0x0001A40B
    c.ecx = R32(0x8D20E8u);  // 0001A3E5 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001A3ED jz 0x0001A404
        c.edx = c.esp + 0x4u;  // 0001A3EF lea edx, [esp+0x04]
        Push(c, c.edx);  // 0001A3F3 push edx
        Push(c, 0xCCu);  // 0001A3F4 push 0xCC
        Push(c, c.eax);  // 0001A3F9 push eax
        CallAt(c, c.ecx, 0x0001A3FC);  // 0001A3FA call ecx
        c.eax = R32(c.esp + 0x10u);  // 0001A3FC mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 0001A400 add esp, 0x0C
        return Ret(c);  // 0001A403 ret
    }
    c.eax = R32(c.eax + 0xCCu);  // 0001A404 mov eax, [eax+0xCC]
    return Ret(c);  // 0001A40A ret
loc_0001A40B:
    c.eax = 0u;  // 0001A40B xor eax, eax
    return Ret(c);  // 0001A40D ret
}

// EntSetNarrow_1A410 (0001A410): as ENT_SET_NARROW(0001A410, 1, 0x240, 0x008D20E8, 0x1374, 0x0001A45C) was
void EntSetNarrow_1A410(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001A410 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001A414 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001A416 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001A46A;  // 0001A420 jnl 0x0001A46A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001A422 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001A429 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001A46A;  // 0001A42E jnz 0x0001A46A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001A430 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001A46A;  // 0001A439 jz 0x0001A46A
    c.eax = R32(c.eax + 0x240u);  // 0001A43B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001A46A;  // 0001A443 jz 0x0001A46A
    c.ecx = R32(0x8D20E8u);  // 0001A445 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001A44D jz 0x0001A460
        c.edx = c.esp + 0x8u;  // 0001A44F lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001A453 push edx
        Push(c, 0x1374u);  // 0001A454 push 0x1374
        Push(c, c.eax);  // 0001A459 push eax
        CallAt(c, c.ecx, 0x0001A45C);  // 0001A45A call ecx
        c.esp = c.esp + 0xCu;  // 0001A45C add esp, 0x0C
        return Ret(c);  // 0001A45F ret
    }
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 0001A460 mov cl, byte ptr [esp+0x08]
    W8(c.eax + 0x1374u, uint8_t((c.ecx & 0xFF)));  // 0001A464 mov byte ptr [eax+0x1374], cl
loc_0001A46A:
    return Ret(c);  // 0001A46A ret
}

// EntGetNarrow_1A470 (0001A470): as ENT_GET_NARROW(0001A470, 1, 0x240, 0x008D20E8, 0x1374, 0x0001A4BC) was
void EntGetNarrow_1A470(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001A470 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001A474 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001A476 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001A4CB;  // 0001A480 jnl 0x0001A4CB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001A482 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001A489 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001A4CB;  // 0001A48E jnz 0x0001A4CB
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001A490 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001A4CB;  // 0001A499 jz 0x0001A4CB
    c.eax = R32(c.eax + 0x240u);  // 0001A49B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001A4CB;  // 0001A4A3 jz 0x0001A4CB
    c.ecx = R32(0x8D20E8u);  // 0001A4A5 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001A4AD jz 0x0001A4C4
        c.edx = c.esp + 0x4u;  // 0001A4AF lea edx, [esp+0x04]
        Push(c, c.edx);  // 0001A4B3 push edx
        Push(c, 0x1374u);  // 0001A4B4 push 0x1374
        Push(c, c.eax);  // 0001A4B9 push eax
        CallAt(c, c.ecx, 0x0001A4BC);  // 0001A4BA call ecx
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x10u)));  // 0001A4BC mov al, byte ptr [esp+0x10]
        c.esp = c.esp + 0xCu;  // 0001A4C0 add esp, 0x0C
        return Ret(c);  // 0001A4C3 ret
    }
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x1374u)));  // 0001A4C4 mov al, byte ptr [eax+0x1374]
    return Ret(c);  // 0001A4CA ret
loc_0001A4CB:
    SetLow8(c.eax, 0u);  // 0001A4CB xor al, al
    return Ret(c);  // 0001A4CD ret
}

// EntSetNarrow_1A4D0 (0001A4D0): as ENT_SET_NARROW(0001A4D0, 1, 0x240, 0x008D20E8, 0x7DE, 0x0001A51C) was
void EntSetNarrow_1A4D0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001A4D0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001A4D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001A4D6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001A52A;  // 0001A4E0 jnl 0x0001A52A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001A4E2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001A4E9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001A52A;  // 0001A4EE jnz 0x0001A52A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001A4F0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001A52A;  // 0001A4F9 jz 0x0001A52A
    c.eax = R32(c.eax + 0x240u);  // 0001A4FB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001A52A;  // 0001A503 jz 0x0001A52A
    c.ecx = R32(0x8D20E8u);  // 0001A505 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001A50D jz 0x0001A520
        c.edx = c.esp + 0x8u;  // 0001A50F lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001A513 push edx
        Push(c, 0x7DEu);  // 0001A514 push 0x7DE
        Push(c, c.eax);  // 0001A519 push eax
        CallAt(c, c.ecx, 0x0001A51C);  // 0001A51A call ecx
        c.esp = c.esp + 0xCu;  // 0001A51C add esp, 0x0C
        return Ret(c);  // 0001A51F ret
    }
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 0001A520 mov cl, byte ptr [esp+0x08]
    W8(c.eax + 0x7DEu, uint8_t((c.ecx & 0xFF)));  // 0001A524 mov byte ptr [eax+0x7DE], cl
loc_0001A52A:
    return Ret(c);  // 0001A52A ret
}

// EntGetNarrow_1A530 (0001A530): as ENT_GET_NARROW(0001A530, 1, 0x240, 0x008D20E8, 0x7DE, 0x0001A57C) was
void EntGetNarrow_1A530(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001A530 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001A534 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001A536 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001A58B;  // 0001A540 jnl 0x0001A58B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001A542 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001A549 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001A58B;  // 0001A54E jnz 0x0001A58B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001A550 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001A58B;  // 0001A559 jz 0x0001A58B
    c.eax = R32(c.eax + 0x240u);  // 0001A55B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001A58B;  // 0001A563 jz 0x0001A58B
    c.ecx = R32(0x8D20E8u);  // 0001A565 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001A56D jz 0x0001A584
        c.edx = c.esp + 0x4u;  // 0001A56F lea edx, [esp+0x04]
        Push(c, c.edx);  // 0001A573 push edx
        Push(c, 0x7DEu);  // 0001A574 push 0x7DE
        Push(c, c.eax);  // 0001A579 push eax
        CallAt(c, c.ecx, 0x0001A57C);  // 0001A57A call ecx
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x10u)));  // 0001A57C mov al, byte ptr [esp+0x10]
        c.esp = c.esp + 0xCu;  // 0001A580 add esp, 0x0C
        return Ret(c);  // 0001A583 ret
    }
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x7DEu)));  // 0001A584 mov al, byte ptr [eax+0x7DE]
    return Ret(c);  // 0001A58A ret
loc_0001A58B:
    SetLow8(c.eax, 0u);  // 0001A58B xor al, al
    return Ret(c);  // 0001A58D ret
}

// EntSetInt_1A590 (0001A590): as ENT_SET_INT(0001A590, false, 0x240, 0x008D20E8, 0x1378, 0x0001A5DC) was
void EntSetInt_1A590(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001A590 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001A594 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001A596 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001A5EA;  // 0001A5A0 jnl 0x0001A5EA
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001A5A2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001A5A9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001A5EA;  // 0001A5AE jnz 0x0001A5EA
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001A5B0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001A5EA;  // 0001A5B9 jz 0x0001A5EA
    c.eax = R32(c.eax + 0x240u);  // 0001A5BB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001A5EA;  // 0001A5C3 jz 0x0001A5EA
    c.ecx = R32(0x8D20E8u);  // 0001A5C5 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001A5CD jz 0x0001A5E0
        c.edx = c.esp + 0x8u;  // 0001A5CF lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001A5D3 push edx
        Push(c, 0x1378u);  // 0001A5D4 push 0x1378
        Push(c, c.eax);  // 0001A5D9 push eax
        CallAt(c, c.ecx, 0x0001A5DC);  // 0001A5DA call ecx
        c.esp = c.esp + 0xCu;  // 0001A5DC add esp, 0x0C
        return Ret(c);  // 0001A5DF ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 0001A5E0 mov ecx, [esp+0x08]
    W32(c.eax + 0x1378u, c.ecx);  // 0001A5E4 mov [eax+0x1378], ecx
loc_0001A5EA:
    return Ret(c);  // 0001A5EA ret
}

// EntGetInt_1A5F0 (0001A5F0): as ENT_GET_INT(0001A5F0, 0x240, 0x008D20E8, 0x1378, 0x0001A63C) was
void EntGetInt_1A5F0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001A5F0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001A5F4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001A5F6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001A64B;  // 0001A600 jnl 0x0001A64B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001A602 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001A609 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001A64B;  // 0001A60E jnz 0x0001A64B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001A610 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001A64B;  // 0001A619 jz 0x0001A64B
    c.eax = R32(c.eax + 0x240u);  // 0001A61B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001A64B;  // 0001A623 jz 0x0001A64B
    c.ecx = R32(0x8D20E8u);  // 0001A625 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001A62D jz 0x0001A644
        c.edx = c.esp + 0x4u;  // 0001A62F lea edx, [esp+0x04]
        Push(c, c.edx);  // 0001A633 push edx
        Push(c, 0x1378u);  // 0001A634 push 0x1378
        Push(c, c.eax);  // 0001A639 push eax
        CallAt(c, c.ecx, 0x0001A63C);  // 0001A63A call ecx
        c.eax = R32(c.esp + 0x10u);  // 0001A63C mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 0001A640 add esp, 0x0C
        return Ret(c);  // 0001A643 ret
    }
    c.eax = R32(c.eax + 0x1378u);  // 0001A644 mov eax, [eax+0x1378]
    return Ret(c);  // 0001A64A ret
loc_0001A64B:
    c.eax = 0u;  // 0001A64B xor eax, eax
    return Ret(c);  // 0001A64D ret
}

// EntSetInt_1A650 (0001A650): as ENT_SET_INT(0001A650, false, 0x240, 0x008D20E8, 0x137C, 0x0001A69C) was
void EntSetInt_1A650(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001A650 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001A654 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001A656 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001A6AA;  // 0001A660 jnl 0x0001A6AA
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001A662 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001A669 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001A6AA;  // 0001A66E jnz 0x0001A6AA
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001A670 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001A6AA;  // 0001A679 jz 0x0001A6AA
    c.eax = R32(c.eax + 0x240u);  // 0001A67B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001A6AA;  // 0001A683 jz 0x0001A6AA
    c.ecx = R32(0x8D20E8u);  // 0001A685 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001A68D jz 0x0001A6A0
        c.edx = c.esp + 0x8u;  // 0001A68F lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001A693 push edx
        Push(c, 0x137Cu);  // 0001A694 push 0x137C
        Push(c, c.eax);  // 0001A699 push eax
        CallAt(c, c.ecx, 0x0001A69C);  // 0001A69A call ecx
        c.esp = c.esp + 0xCu;  // 0001A69C add esp, 0x0C
        return Ret(c);  // 0001A69F ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 0001A6A0 mov ecx, [esp+0x08]
    W32(c.eax + 0x137Cu, c.ecx);  // 0001A6A4 mov [eax+0x137C], ecx
loc_0001A6AA:
    return Ret(c);  // 0001A6AA ret
}

// EntGetInt_1A6B0 (0001A6B0): as ENT_GET_INT(0001A6B0, 0x240, 0x008D20E8, 0x137C, 0x0001A6FC) was
void EntGetInt_1A6B0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001A6B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001A6B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001A6B6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001A70B;  // 0001A6C0 jnl 0x0001A70B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001A6C2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001A6C9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001A70B;  // 0001A6CE jnz 0x0001A70B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001A6D0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001A70B;  // 0001A6D9 jz 0x0001A70B
    c.eax = R32(c.eax + 0x240u);  // 0001A6DB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001A70B;  // 0001A6E3 jz 0x0001A70B
    c.ecx = R32(0x8D20E8u);  // 0001A6E5 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001A6ED jz 0x0001A704
        c.edx = c.esp + 0x4u;  // 0001A6EF lea edx, [esp+0x04]
        Push(c, c.edx);  // 0001A6F3 push edx
        Push(c, 0x137Cu);  // 0001A6F4 push 0x137C
        Push(c, c.eax);  // 0001A6F9 push eax
        CallAt(c, c.ecx, 0x0001A6FC);  // 0001A6FA call ecx
        c.eax = R32(c.esp + 0x10u);  // 0001A6FC mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 0001A700 add esp, 0x0C
        return Ret(c);  // 0001A703 ret
    }
    c.eax = R32(c.eax + 0x137Cu);  // 0001A704 mov eax, [eax+0x137C]
    return Ret(c);  // 0001A70A ret
loc_0001A70B:
    c.eax = 0u;  // 0001A70B xor eax, eax
    return Ret(c);  // 0001A70D ret
}

// EntSetString_1A710 (0001A710): as ENT_SET_STRING(0001A710, false, 0x240, 0x008D211C, 0x1384, 0x0001A75C, 0x0001A778) was
void EntSetString_1A710(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001A710 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001A714 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001A716 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001A778;  // 0001A720 jnl 0x0001A778
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001A722 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001A729 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001A778;  // 0001A72E jnz 0x0001A778
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001A730 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001A778;  // 0001A739 jz 0x0001A778
    c.eax = R32(c.eax + 0x240u);  // 0001A73B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001A778;  // 0001A743 jz 0x0001A778
    c.ecx = R32(0x8D211Cu);  // 0001A745 mov ecx, [0x008D211C]
    if (c.ecx != 0) {  // 0001A74D jz 0x0001A768
        c.edx = c.esp + 0x8u;  // 0001A74F lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001A753 push edx
        Push(c, 0x1384u);  // 0001A754 push 0x1384
        Push(c, c.eax);  // 0001A759 push eax
        CallAt(c, c.ecx, 0x0001A75C);  // 0001A75A call ecx
        c.esp = c.esp + 0xCu;  // 0001A75C add esp, 0x0C
        c.ecx = c.esp + 0x8u;  // 0001A75F lea ecx, [esp+0x08]
        return Jump(c, 0x0011D640);  // 0001A763 jmp 0x0011D640
    }
    c.ecx = c.esp + 0x8u;  // 0001A768 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0001A76C push ecx
    c.ecx = c.eax + 0x1384u;  // 0001A76D lea ecx, [eax+0x1384]
    CallAt(c, 0x0011D600, 0x0001A778);  // 0001A773 call 0x0011D600
loc_0001A778:
    c.ecx = c.esp + 0x8u;  // 0001A778 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 0001A77C jmp 0x0011D640
}

// EntGetString_1A790 (0001A790): as ENT_GET_STRING(0001A790, 0x240, 0x008D20E8, 0x1384, 0x0001A7DC, 0x0001A7E9, 0x0001A7FC, 0x0001A805, 0x0001A81C, 0x0001A82E) was
void EntGetString_1A790(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 0001A790 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 0001A794 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001A796 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 0001A7A0 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0001A821;  // 0001A7A1 jnl 0x0001A821
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001A7A3 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001A7AA shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001A821;  // 0001A7AF jnz 0x0001A821
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001A7B1 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001A821;  // 0001A7BA jz 0x0001A821
    c.esi = R32(c.eax + 0x240u);  // 0001A7BC mov esi, [eax+0x240]
    if (c.esi == 0) goto loc_0001A821;  // 0001A7C4 jz 0x0001A821
    Push(c, c.edi);  // 0001A7C6 push edi
    c.edi = R32(0x8D20E8u);  // 0001A7C7 mov edi, [0x008D20E8]
    if (c.edi != 0) {  // 0001A7CF jz 0x0001A80A
        Push(c, 0x0u);  // 0001A7D1 push 0x00
        c.ecx = c.esp + 0x14u;  // 0001A7D3 lea ecx, [esp+0x14]
        CallAt(c, 0x0011D5D0, 0x0001A7DC);  // 0001A7D7 call 0x0011D5D0
        c.eax = c.esp + 0x10u;  // 0001A7DC lea eax, [esp+0x10]
        Push(c, c.eax);  // 0001A7E0 push eax
        Push(c, 0x1384u);  // 0001A7E1 push 0x1384
        Push(c, c.esi);  // 0001A7E6 push esi
        CallAt(c, c.edi, 0x0001A7E9);  // 0001A7E7 call edi
        c.esi = R32(c.esp + 0x18u);  // 0001A7E9 mov esi, [esp+0x18]
        c.esp = c.esp + 0xCu;  // 0001A7ED add esp, 0x0C
        c.ecx = c.esp + 0x10u;  // 0001A7F0 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0001A7F4 push ecx
        c.ecx = c.esi;  // 0001A7F5 mov ecx, esi
        CallAt(c, 0x0011D5E0, 0x0001A7FC);  // 0001A7F7 call 0x0011D5E0
        c.ecx = c.esp + 0x10u;  // 0001A7FC lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x0001A805);  // 0001A800 call 0x0011D640
        c.edi = Pop(c);  // 0001A805 pop edi
        c.eax = c.esi;  // 0001A806 mov eax, esi
        c.esi = Pop(c);  // 0001A808 pop esi
        return Ret(c);  // 0001A809 ret
    }
    c.esi = c.esi + 0x1384u;  // 0001A80A add esi, 0x1384
    Push(c, c.esi);  // 0001A810 push esi
    c.esi = R32(c.esp + 0x10u);  // 0001A811 mov esi, [esp+0x10]
    c.ecx = c.esi;  // 0001A815 mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x0001A81C);  // 0001A817 call 0x0011D5E0
    c.edi = Pop(c);  // 0001A81C pop edi
    c.eax = c.esi;  // 0001A81D mov eax, esi
    c.esi = Pop(c);  // 0001A81F pop esi
    return Ret(c);  // 0001A820 ret
loc_0001A821:
    c.esi = R32(c.esp + 0x8u);  // 0001A821 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 0001A825 push 0x00
    c.ecx = c.esi;  // 0001A827 mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x0001A82E);  // 0001A829 call 0x0011D5D0
    c.eax = c.esi;  // 0001A82E mov eax, esi
    c.esi = Pop(c);  // 0001A830 pop esi
    return Ret(c);  // 0001A831 ret
}

// EntSetString_1A840 (0001A840): as ENT_SET_STRING(0001A840, false, 0x240, 0x008D211C, 0x1388, 0x0001A88C, 0x0001A8A8) was
void EntSetString_1A840(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001A840 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001A844 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001A846 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001A8A8;  // 0001A850 jnl 0x0001A8A8
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001A852 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001A859 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001A8A8;  // 0001A85E jnz 0x0001A8A8
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001A860 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001A8A8;  // 0001A869 jz 0x0001A8A8
    c.eax = R32(c.eax + 0x240u);  // 0001A86B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001A8A8;  // 0001A873 jz 0x0001A8A8
    c.ecx = R32(0x8D211Cu);  // 0001A875 mov ecx, [0x008D211C]
    if (c.ecx != 0) {  // 0001A87D jz 0x0001A898
        c.edx = c.esp + 0x8u;  // 0001A87F lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001A883 push edx
        Push(c, 0x1388u);  // 0001A884 push 0x1388
        Push(c, c.eax);  // 0001A889 push eax
        CallAt(c, c.ecx, 0x0001A88C);  // 0001A88A call ecx
        c.esp = c.esp + 0xCu;  // 0001A88C add esp, 0x0C
        c.ecx = c.esp + 0x8u;  // 0001A88F lea ecx, [esp+0x08]
        return Jump(c, 0x0011D640);  // 0001A893 jmp 0x0011D640
    }
    c.ecx = c.esp + 0x8u;  // 0001A898 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0001A89C push ecx
    c.ecx = c.eax + 0x1388u;  // 0001A89D lea ecx, [eax+0x1388]
    CallAt(c, 0x0011D600, 0x0001A8A8);  // 0001A8A3 call 0x0011D600
loc_0001A8A8:
    c.ecx = c.esp + 0x8u;  // 0001A8A8 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 0001A8AC jmp 0x0011D640
}

// EntGetString_1A8C0 (0001A8C0): as ENT_GET_STRING(0001A8C0, 0x240, 0x008D20E8, 0x1388, 0x0001A90C, 0x0001A919, 0x0001A92C, 0x0001A935, 0x0001A94C, 0x0001A95E) was
void EntGetString_1A8C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 0001A8C0 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 0001A8C4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001A8C6 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 0001A8D0 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0001A951;  // 0001A8D1 jnl 0x0001A951
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001A8D3 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001A8DA shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001A951;  // 0001A8DF jnz 0x0001A951
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001A8E1 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001A951;  // 0001A8EA jz 0x0001A951
    c.esi = R32(c.eax + 0x240u);  // 0001A8EC mov esi, [eax+0x240]
    if (c.esi == 0) goto loc_0001A951;  // 0001A8F4 jz 0x0001A951
    Push(c, c.edi);  // 0001A8F6 push edi
    c.edi = R32(0x8D20E8u);  // 0001A8F7 mov edi, [0x008D20E8]
    if (c.edi != 0) {  // 0001A8FF jz 0x0001A93A
        Push(c, 0x0u);  // 0001A901 push 0x00
        c.ecx = c.esp + 0x14u;  // 0001A903 lea ecx, [esp+0x14]
        CallAt(c, 0x0011D5D0, 0x0001A90C);  // 0001A907 call 0x0011D5D0
        c.eax = c.esp + 0x10u;  // 0001A90C lea eax, [esp+0x10]
        Push(c, c.eax);  // 0001A910 push eax
        Push(c, 0x1388u);  // 0001A911 push 0x1388
        Push(c, c.esi);  // 0001A916 push esi
        CallAt(c, c.edi, 0x0001A919);  // 0001A917 call edi
        c.esi = R32(c.esp + 0x18u);  // 0001A919 mov esi, [esp+0x18]
        c.esp = c.esp + 0xCu;  // 0001A91D add esp, 0x0C
        c.ecx = c.esp + 0x10u;  // 0001A920 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0001A924 push ecx
        c.ecx = c.esi;  // 0001A925 mov ecx, esi
        CallAt(c, 0x0011D5E0, 0x0001A92C);  // 0001A927 call 0x0011D5E0
        c.ecx = c.esp + 0x10u;  // 0001A92C lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x0001A935);  // 0001A930 call 0x0011D640
        c.edi = Pop(c);  // 0001A935 pop edi
        c.eax = c.esi;  // 0001A936 mov eax, esi
        c.esi = Pop(c);  // 0001A938 pop esi
        return Ret(c);  // 0001A939 ret
    }
    c.esi = c.esi + 0x1388u;  // 0001A93A add esi, 0x1388
    Push(c, c.esi);  // 0001A940 push esi
    c.esi = R32(c.esp + 0x10u);  // 0001A941 mov esi, [esp+0x10]
    c.ecx = c.esi;  // 0001A945 mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x0001A94C);  // 0001A947 call 0x0011D5E0
    c.edi = Pop(c);  // 0001A94C pop edi
    c.eax = c.esi;  // 0001A94D mov eax, esi
    c.esi = Pop(c);  // 0001A94F pop esi
    return Ret(c);  // 0001A950 ret
loc_0001A951:
    c.esi = R32(c.esp + 0x8u);  // 0001A951 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 0001A955 push 0x00
    c.ecx = c.esi;  // 0001A957 mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x0001A95E);  // 0001A959 call 0x0011D5D0
    c.eax = c.esi;  // 0001A95E mov eax, esi
    c.esi = Pop(c);  // 0001A960 pop esi
    return Ret(c);  // 0001A961 ret
}

// EntSetString_1A970 (0001A970): as ENT_SET_STRING(0001A970, false, 0x240, 0x008D211C, 0x138C, 0x0001A9BC, 0x0001A9D8) was
void EntSetString_1A970(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001A970 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001A974 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001A976 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001A9D8;  // 0001A980 jnl 0x0001A9D8
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001A982 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001A989 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001A9D8;  // 0001A98E jnz 0x0001A9D8
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001A990 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001A9D8;  // 0001A999 jz 0x0001A9D8
    c.eax = R32(c.eax + 0x240u);  // 0001A99B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001A9D8;  // 0001A9A3 jz 0x0001A9D8
    c.ecx = R32(0x8D211Cu);  // 0001A9A5 mov ecx, [0x008D211C]
    if (c.ecx != 0) {  // 0001A9AD jz 0x0001A9C8
        c.edx = c.esp + 0x8u;  // 0001A9AF lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001A9B3 push edx
        Push(c, 0x138Cu);  // 0001A9B4 push 0x138C
        Push(c, c.eax);  // 0001A9B9 push eax
        CallAt(c, c.ecx, 0x0001A9BC);  // 0001A9BA call ecx
        c.esp = c.esp + 0xCu;  // 0001A9BC add esp, 0x0C
        c.ecx = c.esp + 0x8u;  // 0001A9BF lea ecx, [esp+0x08]
        return Jump(c, 0x0011D640);  // 0001A9C3 jmp 0x0011D640
    }
    c.ecx = c.esp + 0x8u;  // 0001A9C8 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0001A9CC push ecx
    c.ecx = c.eax + 0x138Cu;  // 0001A9CD lea ecx, [eax+0x138C]
    CallAt(c, 0x0011D600, 0x0001A9D8);  // 0001A9D3 call 0x0011D600
loc_0001A9D8:
    c.ecx = c.esp + 0x8u;  // 0001A9D8 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 0001A9DC jmp 0x0011D640
}

// EntGetString_1A9F0 (0001A9F0): as ENT_GET_STRING(0001A9F0, 0x240, 0x008D20E8, 0x138C, 0x0001AA3C, 0x0001AA49, 0x0001AA5C, 0x0001AA65, 0x0001AA7C, 0x0001AA8E) was
void EntGetString_1A9F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 0001A9F0 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 0001A9F4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001A9F6 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 0001AA00 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0001AA81;  // 0001AA01 jnl 0x0001AA81
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001AA03 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001AA0A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001AA81;  // 0001AA0F jnz 0x0001AA81
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001AA11 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001AA81;  // 0001AA1A jz 0x0001AA81
    c.esi = R32(c.eax + 0x240u);  // 0001AA1C mov esi, [eax+0x240]
    if (c.esi == 0) goto loc_0001AA81;  // 0001AA24 jz 0x0001AA81
    Push(c, c.edi);  // 0001AA26 push edi
    c.edi = R32(0x8D20E8u);  // 0001AA27 mov edi, [0x008D20E8]
    if (c.edi != 0) {  // 0001AA2F jz 0x0001AA6A
        Push(c, 0x0u);  // 0001AA31 push 0x00
        c.ecx = c.esp + 0x14u;  // 0001AA33 lea ecx, [esp+0x14]
        CallAt(c, 0x0011D5D0, 0x0001AA3C);  // 0001AA37 call 0x0011D5D0
        c.eax = c.esp + 0x10u;  // 0001AA3C lea eax, [esp+0x10]
        Push(c, c.eax);  // 0001AA40 push eax
        Push(c, 0x138Cu);  // 0001AA41 push 0x138C
        Push(c, c.esi);  // 0001AA46 push esi
        CallAt(c, c.edi, 0x0001AA49);  // 0001AA47 call edi
        c.esi = R32(c.esp + 0x18u);  // 0001AA49 mov esi, [esp+0x18]
        c.esp = c.esp + 0xCu;  // 0001AA4D add esp, 0x0C
        c.ecx = c.esp + 0x10u;  // 0001AA50 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0001AA54 push ecx
        c.ecx = c.esi;  // 0001AA55 mov ecx, esi
        CallAt(c, 0x0011D5E0, 0x0001AA5C);  // 0001AA57 call 0x0011D5E0
        c.ecx = c.esp + 0x10u;  // 0001AA5C lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x0001AA65);  // 0001AA60 call 0x0011D640
        c.edi = Pop(c);  // 0001AA65 pop edi
        c.eax = c.esi;  // 0001AA66 mov eax, esi
        c.esi = Pop(c);  // 0001AA68 pop esi
        return Ret(c);  // 0001AA69 ret
    }
    c.esi = c.esi + 0x138Cu;  // 0001AA6A add esi, 0x138C
    Push(c, c.esi);  // 0001AA70 push esi
    c.esi = R32(c.esp + 0x10u);  // 0001AA71 mov esi, [esp+0x10]
    c.ecx = c.esi;  // 0001AA75 mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x0001AA7C);  // 0001AA77 call 0x0011D5E0
    c.edi = Pop(c);  // 0001AA7C pop edi
    c.eax = c.esi;  // 0001AA7D mov eax, esi
    c.esi = Pop(c);  // 0001AA7F pop esi
    return Ret(c);  // 0001AA80 ret
loc_0001AA81:
    c.esi = R32(c.esp + 0x8u);  // 0001AA81 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 0001AA85 push 0x00
    c.ecx = c.esi;  // 0001AA87 mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x0001AA8E);  // 0001AA89 call 0x0011D5D0
    c.eax = c.esi;  // 0001AA8E mov eax, esi
    c.esi = Pop(c);  // 0001AA90 pop esi
    return Ret(c);  // 0001AA91 ret
}

// EntSetString_1AAA0 (0001AAA0): as ENT_SET_STRING(0001AAA0, false, 0x240, 0x008D211C, 0x2C0, 0x0001AAEC, 0x0001AB08) was
void EntSetString_1AAA0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001AAA0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001AAA4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001AAA6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001AB08;  // 0001AAB0 jnl 0x0001AB08
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001AAB2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001AAB9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001AB08;  // 0001AABE jnz 0x0001AB08
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001AAC0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001AB08;  // 0001AAC9 jz 0x0001AB08
    c.eax = R32(c.eax + 0x240u);  // 0001AACB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001AB08;  // 0001AAD3 jz 0x0001AB08
    c.ecx = R32(0x8D211Cu);  // 0001AAD5 mov ecx, [0x008D211C]
    if (c.ecx != 0) {  // 0001AADD jz 0x0001AAF8
        c.edx = c.esp + 0x8u;  // 0001AADF lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001AAE3 push edx
        Push(c, 0x2C0u);  // 0001AAE4 push 0x2C0
        Push(c, c.eax);  // 0001AAE9 push eax
        CallAt(c, c.ecx, 0x0001AAEC);  // 0001AAEA call ecx
        c.esp = c.esp + 0xCu;  // 0001AAEC add esp, 0x0C
        c.ecx = c.esp + 0x8u;  // 0001AAEF lea ecx, [esp+0x08]
        return Jump(c, 0x0011D640);  // 0001AAF3 jmp 0x0011D640
    }
    c.ecx = c.esp + 0x8u;  // 0001AAF8 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0001AAFC push ecx
    c.ecx = c.eax + 0x2C0u;  // 0001AAFD lea ecx, [eax+0x2C0]
    CallAt(c, 0x0011D600, 0x0001AB08);  // 0001AB03 call 0x0011D600
loc_0001AB08:
    c.ecx = c.esp + 0x8u;  // 0001AB08 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 0001AB0C jmp 0x0011D640
}

// EntGetString_1AB20 (0001AB20): as ENT_GET_STRING(0001AB20, 0x240, 0x008D2134, 0x2C0, 0x0001AB6C, 0x0001AB79, 0x0001AB8C, 0x0001AB95, 0x0001ABAC, 0x0001ABBE) was
void EntGetString_1AB20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 0001AB20 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 0001AB24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001AB26 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 0001AB30 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0001ABB1;  // 0001AB31 jnl 0x0001ABB1
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001AB33 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001AB3A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001ABB1;  // 0001AB3F jnz 0x0001ABB1
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001AB41 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001ABB1;  // 0001AB4A jz 0x0001ABB1
    c.esi = R32(c.eax + 0x240u);  // 0001AB4C mov esi, [eax+0x240]
    if (c.esi == 0) goto loc_0001ABB1;  // 0001AB54 jz 0x0001ABB1
    Push(c, c.edi);  // 0001AB56 push edi
    c.edi = R32(0x8D2134u);  // 0001AB57 mov edi, [0x008D2134]
    if (c.edi != 0) {  // 0001AB5F jz 0x0001AB9A
        Push(c, 0x0u);  // 0001AB61 push 0x00
        c.ecx = c.esp + 0x14u;  // 0001AB63 lea ecx, [esp+0x14]
        CallAt(c, 0x0011D5D0, 0x0001AB6C);  // 0001AB67 call 0x0011D5D0
        c.eax = c.esp + 0x10u;  // 0001AB6C lea eax, [esp+0x10]
        Push(c, c.eax);  // 0001AB70 push eax
        Push(c, 0x2C0u);  // 0001AB71 push 0x2C0
        Push(c, c.esi);  // 0001AB76 push esi
        CallAt(c, c.edi, 0x0001AB79);  // 0001AB77 call edi
        c.esi = R32(c.esp + 0x18u);  // 0001AB79 mov esi, [esp+0x18]
        c.esp = c.esp + 0xCu;  // 0001AB7D add esp, 0x0C
        c.ecx = c.esp + 0x10u;  // 0001AB80 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0001AB84 push ecx
        c.ecx = c.esi;  // 0001AB85 mov ecx, esi
        CallAt(c, 0x0011D5E0, 0x0001AB8C);  // 0001AB87 call 0x0011D5E0
        c.ecx = c.esp + 0x10u;  // 0001AB8C lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x0001AB95);  // 0001AB90 call 0x0011D640
        c.edi = Pop(c);  // 0001AB95 pop edi
        c.eax = c.esi;  // 0001AB96 mov eax, esi
        c.esi = Pop(c);  // 0001AB98 pop esi
        return Ret(c);  // 0001AB99 ret
    }
    c.esi = c.esi + 0x2C0u;  // 0001AB9A add esi, 0x2C0
    Push(c, c.esi);  // 0001ABA0 push esi
    c.esi = R32(c.esp + 0x10u);  // 0001ABA1 mov esi, [esp+0x10]
    c.ecx = c.esi;  // 0001ABA5 mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x0001ABAC);  // 0001ABA7 call 0x0011D5E0
    c.edi = Pop(c);  // 0001ABAC pop edi
    c.eax = c.esi;  // 0001ABAD mov eax, esi
    c.esi = Pop(c);  // 0001ABAF pop esi
    return Ret(c);  // 0001ABB0 ret
loc_0001ABB1:
    c.esi = R32(c.esp + 0x8u);  // 0001ABB1 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 0001ABB5 push 0x00
    c.ecx = c.esi;  // 0001ABB7 mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x0001ABBE);  // 0001ABB9 call 0x0011D5D0
    c.eax = c.esi;  // 0001ABBE mov eax, esi
    c.esi = Pop(c);  // 0001ABC0 pop esi
    return Ret(c);  // 0001ABC1 ret
}

// EntSetInt_1ABD0 (0001ABD0): as ENT_SET_INT(0001ABD0, false, 0x240, 0x008D2138, 0x184, 0x0001AC1C) was
void EntSetInt_1ABD0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001ABD0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001ABD4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001ABD6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001AC2A;  // 0001ABE0 jnl 0x0001AC2A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001ABE2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001ABE9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001AC2A;  // 0001ABEE jnz 0x0001AC2A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001ABF0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001AC2A;  // 0001ABF9 jz 0x0001AC2A
    c.eax = R32(c.eax + 0x240u);  // 0001ABFB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001AC2A;  // 0001AC03 jz 0x0001AC2A
    c.ecx = R32(0x8D2138u);  // 0001AC05 mov ecx, [0x008D2138]
    if (c.ecx != 0) {  // 0001AC0D jz 0x0001AC20
        c.edx = c.esp + 0x8u;  // 0001AC0F lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001AC13 push edx
        Push(c, 0x184u);  // 0001AC14 push 0x184
        Push(c, c.eax);  // 0001AC19 push eax
        CallAt(c, c.ecx, 0x0001AC1C);  // 0001AC1A call ecx
        c.esp = c.esp + 0xCu;  // 0001AC1C add esp, 0x0C
        return Ret(c);  // 0001AC1F ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 0001AC20 mov ecx, [esp+0x08]
    W32(c.eax + 0x184u, c.ecx);  // 0001AC24 mov [eax+0x184], ecx
loc_0001AC2A:
    return Ret(c);  // 0001AC2A ret
}

// EntGetInt_1AC30 (0001AC30): as ENT_GET_INT(0001AC30, 0x240, 0x008D20E8, 0x184, 0x0001AC7C) was
void EntGetInt_1AC30(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001AC30 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001AC34 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001AC36 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001AC8B;  // 0001AC40 jnl 0x0001AC8B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001AC42 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001AC49 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001AC8B;  // 0001AC4E jnz 0x0001AC8B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001AC50 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001AC8B;  // 0001AC59 jz 0x0001AC8B
    c.eax = R32(c.eax + 0x240u);  // 0001AC5B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_0001AC8B;  // 0001AC63 jz 0x0001AC8B
    c.ecx = R32(0x8D20E8u);  // 0001AC65 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001AC6D jz 0x0001AC84
        c.edx = c.esp + 0x4u;  // 0001AC6F lea edx, [esp+0x04]
        Push(c, c.edx);  // 0001AC73 push edx
        Push(c, 0x184u);  // 0001AC74 push 0x184
        Push(c, c.eax);  // 0001AC79 push eax
        CallAt(c, c.ecx, 0x0001AC7C);  // 0001AC7A call ecx
        c.eax = R32(c.esp + 0x10u);  // 0001AC7C mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 0001AC80 add esp, 0x0C
        return Ret(c);  // 0001AC83 ret
    }
    c.eax = R32(c.eax + 0x184u);  // 0001AC84 mov eax, [eax+0x184]
    return Ret(c);  // 0001AC8A ret
loc_0001AC8B:
    c.eax = 0u;  // 0001AC8B xor eax, eax
    return Ret(c);  // 0001AC8D ret
}

// EntSetString_1AC90 (0001AC90): as ENT_SET_STRING(0001AC90, false, 0x244, 0x008D2148, 0x004, 0x0001ACD9, 0x0001ACF2) was
void EntSetString_1AC90(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001AC90 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001AC94 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001AC96 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001ACF2;  // 0001ACA0 jnl 0x0001ACF2
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001ACA2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001ACA9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001ACF2;  // 0001ACAE jnz 0x0001ACF2
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001ACB0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001ACF2;  // 0001ACB9 jz 0x0001ACF2
    c.eax = R32(c.eax + 0x244u);  // 0001ACBB mov eax, [eax+0x244]
    if (c.eax == 0) goto loc_0001ACF2;  // 0001ACC3 jz 0x0001ACF2
    c.ecx = R32(0x8D2148u);  // 0001ACC5 mov ecx, [0x008D2148]
    if (c.ecx != 0) {  // 0001ACCD jz 0x0001ACE5
        c.edx = c.esp + 0x8u;  // 0001ACCF lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001ACD3 push edx
        Push(c, 0x4u);  // 0001ACD4 push 0x04
        Push(c, c.eax);  // 0001ACD6 push eax
        CallAt(c, c.ecx, 0x0001ACD9);  // 0001ACD7 call ecx
        c.esp = c.esp + 0xCu;  // 0001ACD9 add esp, 0x0C
        c.ecx = c.esp + 0x8u;  // 0001ACDC lea ecx, [esp+0x08]
        return Jump(c, 0x0011D640);  // 0001ACE0 jmp 0x0011D640
    }
    c.ecx = c.esp + 0x8u;  // 0001ACE5 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0001ACE9 push ecx
    c.ecx = c.eax + 0x4u;  // 0001ACEA lea ecx, [eax+0x04]
    CallAt(c, 0x0011D600, 0x0001ACF2);  // 0001ACED call 0x0011D600
loc_0001ACF2:
    c.ecx = c.esp + 0x8u;  // 0001ACF2 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 0001ACF6 jmp 0x0011D640
}

// EntGetString_1AD00 (0001AD00): as ENT_GET_STRING(0001AD00, 0x244, 0x008D214C, 0x004, 0x0001AD4C, 0x0001AD56, 0x0001AD69, 0x0001AD72, 0x0001AD86, 0x0001AD98) was
void EntGetString_1AD00(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 0001AD00 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 0001AD04 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001AD06 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 0001AD10 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0001AD8B;  // 0001AD11 jnl 0x0001AD8B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001AD13 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001AD1A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001AD8B;  // 0001AD1F jnz 0x0001AD8B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001AD21 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001AD8B;  // 0001AD2A jz 0x0001AD8B
    c.esi = R32(c.eax + 0x244u);  // 0001AD2C mov esi, [eax+0x244]
    if (c.esi == 0) goto loc_0001AD8B;  // 0001AD34 jz 0x0001AD8B
    Push(c, c.edi);  // 0001AD36 push edi
    c.edi = R32(0x8D214Cu);  // 0001AD37 mov edi, [0x008D214C]
    if (c.edi != 0) {  // 0001AD3F jz 0x0001AD77
        Push(c, 0x0u);  // 0001AD41 push 0x00
        c.ecx = c.esp + 0x14u;  // 0001AD43 lea ecx, [esp+0x14]
        CallAt(c, 0x0011D5D0, 0x0001AD4C);  // 0001AD47 call 0x0011D5D0
        c.eax = c.esp + 0x10u;  // 0001AD4C lea eax, [esp+0x10]
        Push(c, c.eax);  // 0001AD50 push eax
        Push(c, 0x4u);  // 0001AD51 push 0x04
        Push(c, c.esi);  // 0001AD53 push esi
        CallAt(c, c.edi, 0x0001AD56);  // 0001AD54 call edi
        c.esi = R32(c.esp + 0x18u);  // 0001AD56 mov esi, [esp+0x18]
        c.esp = c.esp + 0xCu;  // 0001AD5A add esp, 0x0C
        c.ecx = c.esp + 0x10u;  // 0001AD5D lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0001AD61 push ecx
        c.ecx = c.esi;  // 0001AD62 mov ecx, esi
        CallAt(c, 0x0011D5E0, 0x0001AD69);  // 0001AD64 call 0x0011D5E0
        c.ecx = c.esp + 0x10u;  // 0001AD69 lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x0001AD72);  // 0001AD6D call 0x0011D640
        c.edi = Pop(c);  // 0001AD72 pop edi
        c.eax = c.esi;  // 0001AD73 mov eax, esi
        c.esi = Pop(c);  // 0001AD75 pop esi
        return Ret(c);  // 0001AD76 ret
    }
    c.esi = c.esi + 0x4u;  // 0001AD77 add esi, 0x04
    Push(c, c.esi);  // 0001AD7A push esi
    c.esi = R32(c.esp + 0x10u);  // 0001AD7B mov esi, [esp+0x10]
    c.ecx = c.esi;  // 0001AD7F mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x0001AD86);  // 0001AD81 call 0x0011D5E0
    c.edi = Pop(c);  // 0001AD86 pop edi
    c.eax = c.esi;  // 0001AD87 mov eax, esi
    c.esi = Pop(c);  // 0001AD89 pop esi
    return Ret(c);  // 0001AD8A ret
loc_0001AD8B:
    c.esi = R32(c.esp + 0x8u);  // 0001AD8B mov esi, [esp+0x08]
    Push(c, 0x0u);  // 0001AD8F push 0x00
    c.ecx = c.esi;  // 0001AD91 mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x0001AD98);  // 0001AD93 call 0x0011D5D0
    c.eax = c.esi;  // 0001AD98 mov eax, esi
    c.esi = Pop(c);  // 0001AD9A pop esi
    return Ret(c);  // 0001AD9B ret
}

// EntSetInt_1ADA0 (0001ADA0): as ENT_SET_INT(0001ADA0, false, 0x244, 0x008D20E8, 0x028, 0x0001ADE9) was
void EntSetInt_1ADA0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001ADA0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001ADA4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001ADA6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001ADF4;  // 0001ADB0 jnl 0x0001ADF4
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001ADB2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001ADB9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001ADF4;  // 0001ADBE jnz 0x0001ADF4
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001ADC0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001ADF4;  // 0001ADC9 jz 0x0001ADF4
    c.eax = R32(c.eax + 0x244u);  // 0001ADCB mov eax, [eax+0x244]
    if (c.eax == 0) goto loc_0001ADF4;  // 0001ADD3 jz 0x0001ADF4
    c.ecx = R32(0x8D20E8u);  // 0001ADD5 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001ADDD jz 0x0001ADED
        c.edx = c.esp + 0x8u;  // 0001ADDF lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001ADE3 push edx
        Push(c, 0x28u);  // 0001ADE4 push 0x28
        Push(c, c.eax);  // 0001ADE6 push eax
        CallAt(c, c.ecx, 0x0001ADE9);  // 0001ADE7 call ecx
        c.esp = c.esp + 0xCu;  // 0001ADE9 add esp, 0x0C
        return Ret(c);  // 0001ADEC ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 0001ADED mov ecx, [esp+0x08]
    W32(c.eax + 0x28u, c.ecx);  // 0001ADF1 mov [eax+0x28], ecx
loc_0001ADF4:
    return Ret(c);  // 0001ADF4 ret
}

// EntGetInt_1AE00 (0001AE00): as ENT_GET_INT(0001AE00, 0x244, 0x008D20E8, 0x028, 0x0001AE49) was
void EntGetInt_1AE00(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001AE00 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001AE04 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001AE06 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001AE55;  // 0001AE10 jnl 0x0001AE55
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001AE12 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001AE19 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001AE55;  // 0001AE1E jnz 0x0001AE55
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001AE20 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001AE55;  // 0001AE29 jz 0x0001AE55
    c.eax = R32(c.eax + 0x244u);  // 0001AE2B mov eax, [eax+0x244]
    if (c.eax == 0) goto loc_0001AE55;  // 0001AE33 jz 0x0001AE55
    c.ecx = R32(0x8D20E8u);  // 0001AE35 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001AE3D jz 0x0001AE51
        c.edx = c.esp + 0x4u;  // 0001AE3F lea edx, [esp+0x04]
        Push(c, c.edx);  // 0001AE43 push edx
        Push(c, 0x28u);  // 0001AE44 push 0x28
        Push(c, c.eax);  // 0001AE46 push eax
        CallAt(c, c.ecx, 0x0001AE49);  // 0001AE47 call ecx
        c.eax = R32(c.esp + 0x10u);  // 0001AE49 mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 0001AE4D add esp, 0x0C
        return Ret(c);  // 0001AE50 ret
    }
    c.eax = R32(c.eax + 0x28u);  // 0001AE51 mov eax, [eax+0x28]
    return Ret(c);  // 0001AE54 ret
loc_0001AE55:
    c.eax = 0u;  // 0001AE55 xor eax, eax
    return Ret(c);  // 0001AE57 ret
}

// EntSetFloat_1AE60 (0001AE60): as ENT_SET_FLOAT(0001AE60, false, 0x244, 0x008D20E8, 0x02C, 0x0001AEA9) was
void EntSetFloat_1AE60(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001AE60 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001AE64 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001AE66 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001AEB8;  // 0001AE70 jnl 0x0001AEB8
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001AE72 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001AE79 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001AEB8;  // 0001AE7E jnz 0x0001AEB8
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001AE80 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001AEB8;  // 0001AE89 jz 0x0001AEB8
    c.eax = R32(c.eax + 0x244u);  // 0001AE8B mov eax, [eax+0x244]
    if (c.eax == 0) goto loc_0001AEB8;  // 0001AE93 jz 0x0001AEB8
    c.ecx = R32(0x8D20E8u);  // 0001AE95 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001AE9D jz 0x0001AEAD
        c.edx = c.esp + 0x8u;  // 0001AE9F lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001AEA3 push edx
        Push(c, 0x2Cu);  // 0001AEA4 push 0x2C
        Push(c, c.eax);  // 0001AEA6 push eax
        CallAt(c, c.ecx, 0x0001AEA9);  // 0001AEA7 call ecx
        c.esp = c.esp + 0xCu;  // 0001AEA9 add esp, 0x0C
        return Ret(c);  // 0001AEAC ret
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0001AEAD movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x2Cu, c.xmm[0].u[0]);  // 0001AEB3 movss [eax+0x2C], xmm0
loc_0001AEB8:
    return Ret(c);  // 0001AEB8 ret
}

// EntGetFloat_1AEC0 (0001AEC0): as ENT_GET_FLOAT(0001AEC0, 0x244, 0x008D20E8, 0x02C, 0x0001AF09) was
void EntGetFloat_1AEC0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001AEC0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001AEC4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001AEC6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001AF15;  // 0001AED0 jnl 0x0001AF15
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001AED2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001AED9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001AF15;  // 0001AEDE jnz 0x0001AF15
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001AEE0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001AF15;  // 0001AEE9 jz 0x0001AF15
    c.eax = R32(c.eax + 0x244u);  // 0001AEEB mov eax, [eax+0x244]
    if (c.eax == 0) goto loc_0001AF15;  // 0001AEF3 jz 0x0001AF15
    c.ecx = R32(0x8D20E8u);  // 0001AEF5 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001AEFD jz 0x0001AF11
        c.edx = c.esp + 0x4u;  // 0001AEFF lea edx, [esp+0x04]
        Push(c, c.edx);  // 0001AF03 push edx
        Push(c, 0x2Cu);  // 0001AF04 push 0x2C
        Push(c, c.eax);  // 0001AF06 push eax
        CallAt(c, c.ecx, 0x0001AF09);  // 0001AF07 call ecx
        x87_push(c, double(F(c.esp + 0x10u)));  // 0001AF09 fld [esp+0x10]
        c.esp = c.esp + 0xCu;  // 0001AF0D add esp, 0x0C
        return Ret(c);  // 0001AF10 ret
    }
    x87_push(c, double(F(c.eax + 0x2Cu)));  // 0001AF11 fld [eax+0x2C]
    return Ret(c);  // 0001AF14 ret
loc_0001AF15:
    x87_push(c, double(F(0x83EAFCu)));  // 0001AF15 fld [0x0083EAFC]
    return Ret(c);  // 0001AF1B ret
}

// EntSetInt_1AF20 (0001AF20): as ENT_SET_INT(0001AF20, false, 0x244, 0x008D2144, 0x048, 0x0001AF69) was
void EntSetInt_1AF20(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001AF20 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001AF24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001AF26 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001AF74;  // 0001AF30 jnl 0x0001AF74
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001AF32 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001AF39 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001AF74;  // 0001AF3E jnz 0x0001AF74
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001AF40 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001AF74;  // 0001AF49 jz 0x0001AF74
    c.eax = R32(c.eax + 0x244u);  // 0001AF4B mov eax, [eax+0x244]
    if (c.eax == 0) goto loc_0001AF74;  // 0001AF53 jz 0x0001AF74
    c.ecx = R32(0x8D2144u);  // 0001AF55 mov ecx, [0x008D2144]
    if (c.ecx != 0) {  // 0001AF5D jz 0x0001AF6D
        c.edx = c.esp + 0x8u;  // 0001AF5F lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001AF63 push edx
        Push(c, 0x48u);  // 0001AF64 push 0x48
        Push(c, c.eax);  // 0001AF66 push eax
        CallAt(c, c.ecx, 0x0001AF69);  // 0001AF67 call ecx
        c.esp = c.esp + 0xCu;  // 0001AF69 add esp, 0x0C
        return Ret(c);  // 0001AF6C ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 0001AF6D mov ecx, [esp+0x08]
    W32(c.eax + 0x48u, c.ecx);  // 0001AF71 mov [eax+0x48], ecx
loc_0001AF74:
    return Ret(c);  // 0001AF74 ret
}

// EntGetWord_1AF80 (0001AF80): as ENT_GET_WORD(0001AF80, 0x244, 0x008D2158, 0x48, 0x0001AFD1) was
void EntGetWord_1AF80(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 0001AF80 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 0001AF84 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001AF86 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001AFE9;  // 0001AF90 jnl 0x0001AFE9
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001AF92 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001AF99 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001AFE9;  // 0001AF9E jnz 0x0001AFE9
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001AFA0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001AFE9;  // 0001AFA9 jz 0x0001AFE9
    c.eax = R32(c.eax + 0x244u);  // 0001AFAB mov eax, [eax+0x244]
    if (c.eax == 0) goto loc_0001AFE9;  // 0001AFB3 jz 0x0001AFE9
    c.ecx = R32(0x8D2158u);  // 0001AFB5 mov ecx, [0x008D2158]
    if (c.ecx != 0) {  // 0001AFBD jz 0x0001AFDF
        c.edx = c.esp + 0x8u;  // 0001AFBF lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001AFC3 push edx
        Push(c, 0x48u);  // 0001AFC4 push 0x48
        Push(c, c.eax);  // 0001AFC6 push eax
        W32(c.esp + 0x14u, 0x0u);  // 0001AFC7 mov dword ptr [esp+0x14], 0x00
        CallAt(c, c.ecx, 0x0001AFD1);  // 0001AFCF call ecx
        c.eax = R32(c.esp + 0x10u);  // 0001AFD1 mov eax, [esp+0x10]
        c.ecx = R32(c.esp + 0x14u);  // 0001AFD5 mov ecx, [esp+0x14]
        c.esp = c.esp + 0xCu;  // 0001AFD9 add esp, 0x0C
        W32(c.eax, c.ecx);  // 0001AFDC mov [eax], ecx
        return Ret(c);  // 0001AFDE ret
    }
    c.edx = R32(c.eax + 0x48u);  // 0001AFDF mov edx, [eax+0x48]
    c.eax = R32(c.esp + 0x4u);  // 0001AFE2 mov eax, [esp+0x04]
    W32(c.eax, c.edx);  // 0001AFE6 mov [eax], edx
    return Ret(c);  // 0001AFE8 ret
loc_0001AFE9:
    c.eax = R32(c.esp + 0x4u);  // 0001AFE9 mov eax, [esp+0x04]
    W32(c.eax, 0x0u);  // 0001AFED mov dword ptr [eax], 0x00
    return Ret(c);  // 0001AFF3 ret
}

// EntSetInt_1B000 (0001B000): as ENT_SET_INT(0001B000, false, 0x244, 0x008D2144, 0x050, 0x0001B049) was
void EntSetInt_1B000(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001B000 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001B004 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001B006 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001B054;  // 0001B010 jnl 0x0001B054
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001B012 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001B019 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001B054;  // 0001B01E jnz 0x0001B054
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001B020 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001B054;  // 0001B029 jz 0x0001B054
    c.eax = R32(c.eax + 0x244u);  // 0001B02B mov eax, [eax+0x244]
    if (c.eax == 0) goto loc_0001B054;  // 0001B033 jz 0x0001B054
    c.ecx = R32(0x8D2144u);  // 0001B035 mov ecx, [0x008D2144]
    if (c.ecx != 0) {  // 0001B03D jz 0x0001B04D
        c.edx = c.esp + 0x8u;  // 0001B03F lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001B043 push edx
        Push(c, 0x50u);  // 0001B044 push 0x50
        Push(c, c.eax);  // 0001B046 push eax
        CallAt(c, c.ecx, 0x0001B049);  // 0001B047 call ecx
        c.esp = c.esp + 0xCu;  // 0001B049 add esp, 0x0C
        return Ret(c);  // 0001B04C ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 0001B04D mov ecx, [esp+0x08]
    W32(c.eax + 0x50u, c.ecx);  // 0001B051 mov [eax+0x50], ecx
loc_0001B054:
    return Ret(c);  // 0001B054 ret
}

// EntGetWord_1B060 (0001B060): as ENT_GET_WORD(0001B060, 0x244, 0x008D20E8, 0x050, 0x0001B0B1) was
void EntGetWord_1B060(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 0001B060 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 0001B064 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001B066 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001B0C9;  // 0001B070 jnl 0x0001B0C9
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001B072 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001B079 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001B0C9;  // 0001B07E jnz 0x0001B0C9
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001B080 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001B0C9;  // 0001B089 jz 0x0001B0C9
    c.eax = R32(c.eax + 0x244u);  // 0001B08B mov eax, [eax+0x244]
    if (c.eax == 0) goto loc_0001B0C9;  // 0001B093 jz 0x0001B0C9
    c.ecx = R32(0x8D20E8u);  // 0001B095 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001B09D jz 0x0001B0BF
        c.edx = c.esp + 0x8u;  // 0001B09F lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001B0A3 push edx
        Push(c, 0x50u);  // 0001B0A4 push 0x50
        Push(c, c.eax);  // 0001B0A6 push eax
        W32(c.esp + 0x14u, 0x0u);  // 0001B0A7 mov dword ptr [esp+0x14], 0x00
        CallAt(c, c.ecx, 0x0001B0B1);  // 0001B0AF call ecx
        c.eax = R32(c.esp + 0x10u);  // 0001B0B1 mov eax, [esp+0x10]
        c.ecx = R32(c.esp + 0x14u);  // 0001B0B5 mov ecx, [esp+0x14]
        c.esp = c.esp + 0xCu;  // 0001B0B9 add esp, 0x0C
        W32(c.eax, c.ecx);  // 0001B0BC mov [eax], ecx
        return Ret(c);  // 0001B0BE ret
    }
    c.edx = R32(c.eax + 0x50u);  // 0001B0BF mov edx, [eax+0x50]
    c.eax = R32(c.esp + 0x4u);  // 0001B0C2 mov eax, [esp+0x04]
    W32(c.eax, c.edx);  // 0001B0C6 mov [eax], edx
    return Ret(c);  // 0001B0C8 ret
loc_0001B0C9:
    c.eax = R32(c.esp + 0x4u);  // 0001B0C9 mov eax, [esp+0x04]
    W32(c.eax, 0x0u);  // 0001B0CD mov dword ptr [eax], 0x00
    return Ret(c);  // 0001B0D3 ret
}

// EntSetFloat_1B0E0 (0001B0E0): as ENT_SET_FLOAT(0001B0E0, false, 0x244, 0x008D2150, 0x018, 0x0001B129) was
void EntSetFloat_1B0E0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001B0E0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001B0E4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001B0E6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001B138;  // 0001B0F0 jnl 0x0001B138
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001B0F2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001B0F9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001B138;  // 0001B0FE jnz 0x0001B138
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001B100 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001B138;  // 0001B109 jz 0x0001B138
    c.eax = R32(c.eax + 0x244u);  // 0001B10B mov eax, [eax+0x244]
    if (c.eax == 0) goto loc_0001B138;  // 0001B113 jz 0x0001B138
    c.ecx = R32(0x8D2150u);  // 0001B115 mov ecx, [0x008D2150]
    if (c.ecx != 0) {  // 0001B11D jz 0x0001B12D
        c.edx = c.esp + 0x8u;  // 0001B11F lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001B123 push edx
        Push(c, 0x18u);  // 0001B124 push 0x18
        Push(c, c.eax);  // 0001B126 push eax
        CallAt(c, c.ecx, 0x0001B129);  // 0001B127 call ecx
        c.esp = c.esp + 0xCu;  // 0001B129 add esp, 0x0C
        return Ret(c);  // 0001B12C ret
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0001B12D movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 0001B133 movss [eax+0x18], xmm0
loc_0001B138:
    return Ret(c);  // 0001B138 ret
}

// EntGetFloat_1B140 (0001B140): as ENT_GET_FLOAT(0001B140, 0x244, 0x008D20E8, 0x018, 0x0001B189) was
void EntGetFloat_1B140(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001B140 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001B144 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001B146 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001B195;  // 0001B150 jnl 0x0001B195
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001B152 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001B159 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001B195;  // 0001B15E jnz 0x0001B195
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001B160 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001B195;  // 0001B169 jz 0x0001B195
    c.eax = R32(c.eax + 0x244u);  // 0001B16B mov eax, [eax+0x244]
    if (c.eax == 0) goto loc_0001B195;  // 0001B173 jz 0x0001B195
    c.ecx = R32(0x8D20E8u);  // 0001B175 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001B17D jz 0x0001B191
        c.edx = c.esp + 0x4u;  // 0001B17F lea edx, [esp+0x04]
        Push(c, c.edx);  // 0001B183 push edx
        Push(c, 0x18u);  // 0001B184 push 0x18
        Push(c, c.eax);  // 0001B186 push eax
        CallAt(c, c.ecx, 0x0001B189);  // 0001B187 call ecx
        x87_push(c, double(F(c.esp + 0x10u)));  // 0001B189 fld [esp+0x10]
        c.esp = c.esp + 0xCu;  // 0001B18D add esp, 0x0C
        return Ret(c);  // 0001B190 ret
    }
    x87_push(c, double(F(c.eax + 0x18u)));  // 0001B191 fld [eax+0x18]
    return Ret(c);  // 0001B194 ret
loc_0001B195:
    x87_push(c, double(F(0x83EAFCu)));  // 0001B195 fld [0x0083EAFC]
    return Ret(c);  // 0001B19B ret
}

// EntSetFloat_1B1A0 (0001B1A0): as ENT_SET_FLOAT(0001B1A0, false, 0x244, 0x008D2154, 0x024, 0x0001B1E9) was
void EntSetFloat_1B1A0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001B1A0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001B1A4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001B1A6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001B1F8;  // 0001B1B0 jnl 0x0001B1F8
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001B1B2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001B1B9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001B1F8;  // 0001B1BE jnz 0x0001B1F8
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001B1C0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001B1F8;  // 0001B1C9 jz 0x0001B1F8
    c.eax = R32(c.eax + 0x244u);  // 0001B1CB mov eax, [eax+0x244]
    if (c.eax == 0) goto loc_0001B1F8;  // 0001B1D3 jz 0x0001B1F8
    c.ecx = R32(0x8D2154u);  // 0001B1D5 mov ecx, [0x008D2154]
    if (c.ecx != 0) {  // 0001B1DD jz 0x0001B1ED
        c.edx = c.esp + 0x8u;  // 0001B1DF lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001B1E3 push edx
        Push(c, 0x24u);  // 0001B1E4 push 0x24
        Push(c, c.eax);  // 0001B1E6 push eax
        CallAt(c, c.ecx, 0x0001B1E9);  // 0001B1E7 call ecx
        c.esp = c.esp + 0xCu;  // 0001B1E9 add esp, 0x0C
        return Ret(c);  // 0001B1EC ret
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0001B1ED movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x24u, c.xmm[0].u[0]);  // 0001B1F3 movss [eax+0x24], xmm0
loc_0001B1F8:
    return Ret(c);  // 0001B1F8 ret
}

// EntGetFloat_1B200 (0001B200): as ENT_GET_FLOAT(0001B200, 0x244, 0x008D20E8, 0x024, 0x0001B249) was
void EntGetFloat_1B200(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001B200 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001B204 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001B206 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001B255;  // 0001B210 jnl 0x0001B255
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001B212 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001B219 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001B255;  // 0001B21E jnz 0x0001B255
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001B220 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001B255;  // 0001B229 jz 0x0001B255
    c.eax = R32(c.eax + 0x244u);  // 0001B22B mov eax, [eax+0x244]
    if (c.eax == 0) goto loc_0001B255;  // 0001B233 jz 0x0001B255
    c.ecx = R32(0x8D20E8u);  // 0001B235 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001B23D jz 0x0001B251
        c.edx = c.esp + 0x4u;  // 0001B23F lea edx, [esp+0x04]
        Push(c, c.edx);  // 0001B243 push edx
        Push(c, 0x24u);  // 0001B244 push 0x24
        Push(c, c.eax);  // 0001B246 push eax
        CallAt(c, c.ecx, 0x0001B249);  // 0001B247 call ecx
        x87_push(c, double(F(c.esp + 0x10u)));  // 0001B249 fld [esp+0x10]
        c.esp = c.esp + 0xCu;  // 0001B24D add esp, 0x0C
        return Ret(c);  // 0001B250 ret
    }
    x87_push(c, double(F(c.eax + 0x24u)));  // 0001B251 fld [eax+0x24]
    return Ret(c);  // 0001B254 ret
loc_0001B255:
    x87_push(c, double(F(0x83EAFCu)));  // 0001B255 fld [0x0083EAFC]
    return Ret(c);  // 0001B25B ret
}

// EntSetInt_1B260 (0001B260): as ENT_SET_INT(0001B260, false, 0x244, 0x008D2144, 0x03C, 0x0001B2A9) was
void EntSetInt_1B260(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001B260 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001B264 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001B266 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001B2B4;  // 0001B270 jnl 0x0001B2B4
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001B272 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001B279 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001B2B4;  // 0001B27E jnz 0x0001B2B4
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001B280 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001B2B4;  // 0001B289 jz 0x0001B2B4
    c.eax = R32(c.eax + 0x244u);  // 0001B28B mov eax, [eax+0x244]
    if (c.eax == 0) goto loc_0001B2B4;  // 0001B293 jz 0x0001B2B4
    c.ecx = R32(0x8D2144u);  // 0001B295 mov ecx, [0x008D2144]
    if (c.ecx != 0) {  // 0001B29D jz 0x0001B2AD
        c.edx = c.esp + 0x8u;  // 0001B29F lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001B2A3 push edx
        Push(c, 0x3Cu);  // 0001B2A4 push 0x3C
        Push(c, c.eax);  // 0001B2A6 push eax
        CallAt(c, c.ecx, 0x0001B2A9);  // 0001B2A7 call ecx
        c.esp = c.esp + 0xCu;  // 0001B2A9 add esp, 0x0C
        return Ret(c);  // 0001B2AC ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 0001B2AD mov ecx, [esp+0x08]
    W32(c.eax + 0x3Cu, c.ecx);  // 0001B2B1 mov [eax+0x3C], ecx
loc_0001B2B4:
    return Ret(c);  // 0001B2B4 ret
}

// EntGetWord_1B2C0 (0001B2C0): as ENT_GET_WORD(0001B2C0, 0x244, 0x008D2160, 0x3C, 0x0001B311) was
void EntGetWord_1B2C0(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 0001B2C0 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 0001B2C4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001B2C6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001B329;  // 0001B2D0 jnl 0x0001B329
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001B2D2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001B2D9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001B329;  // 0001B2DE jnz 0x0001B329
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001B2E0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001B329;  // 0001B2E9 jz 0x0001B329
    c.eax = R32(c.eax + 0x244u);  // 0001B2EB mov eax, [eax+0x244]
    if (c.eax == 0) goto loc_0001B329;  // 0001B2F3 jz 0x0001B329
    c.ecx = R32(0x8D2160u);  // 0001B2F5 mov ecx, [0x008D2160]
    if (c.ecx != 0) {  // 0001B2FD jz 0x0001B31F
        c.edx = c.esp + 0x8u;  // 0001B2FF lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001B303 push edx
        Push(c, 0x3Cu);  // 0001B304 push 0x3C
        Push(c, c.eax);  // 0001B306 push eax
        W32(c.esp + 0x14u, 0x0u);  // 0001B307 mov dword ptr [esp+0x14], 0x00
        CallAt(c, c.ecx, 0x0001B311);  // 0001B30F call ecx
        c.eax = R32(c.esp + 0x10u);  // 0001B311 mov eax, [esp+0x10]
        c.ecx = R32(c.esp + 0x14u);  // 0001B315 mov ecx, [esp+0x14]
        c.esp = c.esp + 0xCu;  // 0001B319 add esp, 0x0C
        W32(c.eax, c.ecx);  // 0001B31C mov [eax], ecx
        return Ret(c);  // 0001B31E ret
    }
    c.edx = R32(c.eax + 0x3Cu);  // 0001B31F mov edx, [eax+0x3C]
    c.eax = R32(c.esp + 0x4u);  // 0001B322 mov eax, [esp+0x04]
    W32(c.eax, c.edx);  // 0001B326 mov [eax], edx
    return Ret(c);  // 0001B328 ret
loc_0001B329:
    c.eax = R32(c.esp + 0x4u);  // 0001B329 mov eax, [esp+0x04]
    W32(c.eax, 0x0u);  // 0001B32D mov dword ptr [eax], 0x00
    return Ret(c);  // 0001B333 ret
}

// EntSetInt_1B340 (0001B340): as ENT_SET_INT(0001B340, false, 0x244, 0x008D20E8, 0x030, 0x0001B389) was
void EntSetInt_1B340(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001B340 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001B344 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001B346 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001B394;  // 0001B350 jnl 0x0001B394
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001B352 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001B359 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001B394;  // 0001B35E jnz 0x0001B394
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001B360 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001B394;  // 0001B369 jz 0x0001B394
    c.eax = R32(c.eax + 0x244u);  // 0001B36B mov eax, [eax+0x244]
    if (c.eax == 0) goto loc_0001B394;  // 0001B373 jz 0x0001B394
    c.ecx = R32(0x8D20E8u);  // 0001B375 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001B37D jz 0x0001B38D
        c.edx = c.esp + 0x8u;  // 0001B37F lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001B383 push edx
        Push(c, 0x30u);  // 0001B384 push 0x30
        Push(c, c.eax);  // 0001B386 push eax
        CallAt(c, c.ecx, 0x0001B389);  // 0001B387 call ecx
        c.esp = c.esp + 0xCu;  // 0001B389 add esp, 0x0C
        return Ret(c);  // 0001B38C ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 0001B38D mov ecx, [esp+0x08]
    W32(c.eax + 0x30u, c.ecx);  // 0001B391 mov [eax+0x30], ecx
loc_0001B394:
    return Ret(c);  // 0001B394 ret
}

// EntGetInt_1B3A0 (0001B3A0): as ENT_GET_INT(0001B3A0, 0x244, 0x008D20E8, 0x030, 0x0001B3E9) was
void EntGetInt_1B3A0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001B3A0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001B3A4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001B3A6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001B3F5;  // 0001B3B0 jnl 0x0001B3F5
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001B3B2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001B3B9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001B3F5;  // 0001B3BE jnz 0x0001B3F5
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001B3C0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001B3F5;  // 0001B3C9 jz 0x0001B3F5
    c.eax = R32(c.eax + 0x244u);  // 0001B3CB mov eax, [eax+0x244]
    if (c.eax == 0) goto loc_0001B3F5;  // 0001B3D3 jz 0x0001B3F5
    c.ecx = R32(0x8D20E8u);  // 0001B3D5 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001B3DD jz 0x0001B3F1
        c.edx = c.esp + 0x4u;  // 0001B3DF lea edx, [esp+0x04]
        Push(c, c.edx);  // 0001B3E3 push edx
        Push(c, 0x30u);  // 0001B3E4 push 0x30
        Push(c, c.eax);  // 0001B3E6 push eax
        CallAt(c, c.ecx, 0x0001B3E9);  // 0001B3E7 call ecx
        c.eax = R32(c.esp + 0x10u);  // 0001B3E9 mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 0001B3ED add esp, 0x0C
        return Ret(c);  // 0001B3F0 ret
    }
    c.eax = R32(c.eax + 0x30u);  // 0001B3F1 mov eax, [eax+0x30]
    return Ret(c);  // 0001B3F4 ret
loc_0001B3F5:
    c.eax = 0u;  // 0001B3F5 xor eax, eax
    return Ret(c);  // 0001B3F7 ret
}

// EntSetInt_1B400 (0001B400): as ENT_SET_INT(0001B400, false, 0x244, 0x008D20E8, 0x034, 0x0001B449) was
void EntSetInt_1B400(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001B400 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001B404 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001B406 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001B454;  // 0001B410 jnl 0x0001B454
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001B412 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001B419 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001B454;  // 0001B41E jnz 0x0001B454
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001B420 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001B454;  // 0001B429 jz 0x0001B454
    c.eax = R32(c.eax + 0x244u);  // 0001B42B mov eax, [eax+0x244]
    if (c.eax == 0) goto loc_0001B454;  // 0001B433 jz 0x0001B454
    c.ecx = R32(0x8D20E8u);  // 0001B435 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001B43D jz 0x0001B44D
        c.edx = c.esp + 0x8u;  // 0001B43F lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001B443 push edx
        Push(c, 0x34u);  // 0001B444 push 0x34
        Push(c, c.eax);  // 0001B446 push eax
        CallAt(c, c.ecx, 0x0001B449);  // 0001B447 call ecx
        c.esp = c.esp + 0xCu;  // 0001B449 add esp, 0x0C
        return Ret(c);  // 0001B44C ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 0001B44D mov ecx, [esp+0x08]
    W32(c.eax + 0x34u, c.ecx);  // 0001B451 mov [eax+0x34], ecx
loc_0001B454:
    return Ret(c);  // 0001B454 ret
}

// EntGetInt_1B460 (0001B460): as ENT_GET_INT(0001B460, 0x244, 0x008D20E8, 0x034, 0x0001B4A9) was
void EntGetInt_1B460(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001B460 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001B464 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001B466 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001B4B5;  // 0001B470 jnl 0x0001B4B5
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001B472 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001B479 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001B4B5;  // 0001B47E jnz 0x0001B4B5
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001B480 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001B4B5;  // 0001B489 jz 0x0001B4B5
    c.eax = R32(c.eax + 0x244u);  // 0001B48B mov eax, [eax+0x244]
    if (c.eax == 0) goto loc_0001B4B5;  // 0001B493 jz 0x0001B4B5
    c.ecx = R32(0x8D20E8u);  // 0001B495 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001B49D jz 0x0001B4B1
        c.edx = c.esp + 0x4u;  // 0001B49F lea edx, [esp+0x04]
        Push(c, c.edx);  // 0001B4A3 push edx
        Push(c, 0x34u);  // 0001B4A4 push 0x34
        Push(c, c.eax);  // 0001B4A6 push eax
        CallAt(c, c.ecx, 0x0001B4A9);  // 0001B4A7 call ecx
        c.eax = R32(c.esp + 0x10u);  // 0001B4A9 mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 0001B4AD add esp, 0x0C
        return Ret(c);  // 0001B4B0 ret
    }
    c.eax = R32(c.eax + 0x34u);  // 0001B4B1 mov eax, [eax+0x34]
    return Ret(c);  // 0001B4B4 ret
loc_0001B4B5:
    c.eax = 0u;  // 0001B4B5 xor eax, eax
    return Ret(c);  // 0001B4B7 ret
}

// EntSetInt_1B4C0 (0001B4C0): as ENT_SET_INT(0001B4C0, false, 0x244, 0x008D20E8, 0x038, 0x0001B509) was
void EntSetInt_1B4C0(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001B4C0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001B4C4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001B4C6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001B514;  // 0001B4D0 jnl 0x0001B514
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001B4D2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001B4D9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001B514;  // 0001B4DE jnz 0x0001B514
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001B4E0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001B514;  // 0001B4E9 jz 0x0001B514
    c.eax = R32(c.eax + 0x244u);  // 0001B4EB mov eax, [eax+0x244]
    if (c.eax == 0) goto loc_0001B514;  // 0001B4F3 jz 0x0001B514
    c.ecx = R32(0x8D20E8u);  // 0001B4F5 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001B4FD jz 0x0001B50D
        c.edx = c.esp + 0x8u;  // 0001B4FF lea edx, [esp+0x08]
        Push(c, c.edx);  // 0001B503 push edx
        Push(c, 0x38u);  // 0001B504 push 0x38
        Push(c, c.eax);  // 0001B506 push eax
        CallAt(c, c.ecx, 0x0001B509);  // 0001B507 call ecx
        c.esp = c.esp + 0xCu;  // 0001B509 add esp, 0x0C
        return Ret(c);  // 0001B50C ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 0001B50D mov ecx, [esp+0x08]
    W32(c.eax + 0x38u, c.ecx);  // 0001B511 mov [eax+0x38], ecx
loc_0001B514:
    return Ret(c);  // 0001B514 ret
}

// EntGetInt_1B520 (0001B520): as ENT_GET_INT(0001B520, 0x244, 0x008D20E8, 0x038, 0x0001B569) was
void EntGetInt_1B520(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0001B520 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0001B524 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001B526 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001B575;  // 0001B530 jnl 0x0001B575
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001B532 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001B539 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001B575;  // 0001B53E jnz 0x0001B575
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001B540 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001B575;  // 0001B549 jz 0x0001B575
    c.eax = R32(c.eax + 0x244u);  // 0001B54B mov eax, [eax+0x244]
    if (c.eax == 0) goto loc_0001B575;  // 0001B553 jz 0x0001B575
    c.ecx = R32(0x8D20E8u);  // 0001B555 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001B55D jz 0x0001B571
        c.edx = c.esp + 0x4u;  // 0001B55F lea edx, [esp+0x04]
        Push(c, c.edx);  // 0001B563 push edx
        Push(c, 0x38u);  // 0001B564 push 0x38
        Push(c, c.eax);  // 0001B566 push eax
        CallAt(c, c.ecx, 0x0001B569);  // 0001B567 call ecx
        c.eax = R32(c.esp + 0x10u);  // 0001B569 mov eax, [esp+0x10]
        c.esp = c.esp + 0xCu;  // 0001B56D add esp, 0x0C
        return Ret(c);  // 0001B570 ret
    }
    c.eax = R32(c.eax + 0x38u);  // 0001B571 mov eax, [eax+0x38]
    return Ret(c);  // 0001B574 ret
loc_0001B575:
    c.eax = 0u;  // 0001B575 xor eax, eax
    return Ret(c);  // 0001B577 ret
}

// SpgManager_ManagerDeletingDtor_1ED20 (0001ED20): SpgManager; as MANAGER_DELETING_DTOR(0001ED20, 0x00832660) was
void SpgManager_ManagerDeletingDtor_1ED20(X86Context& c) {
    Push(c, c.esi);  // 0001ED20 push esi
    c.esi = c.ecx;  // 0001ED21 mov esi, ecx
    W32(c.esi, 0x832660u);  // 0001ED23 mov dword ptr [esi], 0x832660
    CallAt(c, 0x0028D7D0, 0x0001ED2E);  // 0001ED29 call 0x0028D7D0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0001ED33 jz 0x0001ED3E
        Push(c, c.esi);  // 0001ED35 push esi
        CallAt(c, 0x000428D0, 0x0001ED3B);  // 0001ED36 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001ED3B add esp, 0x04
    }
    c.eax = c.esi;  // 0001ED3E mov eax, esi
    c.esi = Pop(c);  // 0001ED40 pop esi
    return Ret(c, 0x4);  // 0001ED41 ret 0x04
}

// TreeRotate_21330 (00021330): as TREE_ROTATE(00021330, TreeLrotate, 0x29) was
void TreeRotate_21330(X86Context& c) {
    c.eax = R32(c.ecx + 0x8u);  // 00021330 mov eax, [ecx+0x08]
    c.edx = R32(c.eax);  // 00021333 mov edx, [eax]
    W32(c.ecx + 0x8u, c.edx);  // 00021335 mov [ecx+0x08], edx
    c.edx = R32(c.eax);  // 00021338 mov edx, [eax]
    Push(c, c.ebx);  // 0002133A push ebx
    SetLow8(c.ebx, uint32_t(R8(c.edx + 0x29u)));  // 0002133B mov bl, byte ptr [edx+0x29]
    if ((c.ebx & 0xFF) == 0) {  // 00021340 jnz 0x00021345
        W32(c.edx + 0x4u, c.ecx);  // 00021342 mov [edx+0x04], ecx
    }
    c.edx = R32(c.ecx + 0x4u);  // 00021345 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00021348 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 0002134B mov edx, [esp+0x08]
    c.edx = R32(c.edx + 0x4u);  // 0002134F mov edx, [edx+0x04]
    if (c.ecx == R32(c.edx + 0x4u)) {  // 00021355 jnz 0x00021363
        W32(c.edx + 0x4u, c.eax);  // 00021357 mov [edx+0x04], eax
        W32(c.eax, c.ecx);  // 0002135A mov [eax], ecx
        W32(c.ecx + 0x4u, c.eax);  // 0002135C mov [ecx+0x04], eax
        c.ebx = Pop(c);  // 0002135F pop ebx
        return Ret(c, 0x4);  // 00021360 ret 0x04
    }
    c.edx = R32(c.ecx + 0x4u);  // 00021363 mov edx, [ecx+0x04]
    if (c.ecx == R32(c.edx)) {  // 00021368 jnz 0x00021375
        W32(c.edx, c.eax);  // 0002136A mov [edx], eax
        W32(c.eax, c.ecx);  // 0002136C mov [eax], ecx
        W32(c.ecx + 0x4u, c.eax);  // 0002136E mov [ecx+0x04], eax
        c.ebx = Pop(c);  // 00021371 pop ebx
        return Ret(c, 0x4);  // 00021372 ret 0x04
    }
    W32(c.edx + 0x8u, c.eax);  // 00021375 mov [edx+0x08], eax
    W32(c.eax, c.ecx);  // 00021378 mov [eax], ecx
    W32(c.ecx + 0x4u, c.eax);  // 0002137A mov [ecx+0x04], eax
    c.ebx = Pop(c);  // 0002137D pop ebx
    return Ret(c, 0x4);  // 0002137E ret 0x04
}

// TreeRotate_21390 (00021390): as TREE_ROTATE(00021390, TreeRrotate, 0x29) was
void TreeRotate_21390(X86Context& c) {
    c.eax = R32(c.ecx);  // 00021390 mov eax, [ecx]
    c.edx = R32(c.eax + 0x8u);  // 00021392 mov edx, [eax+0x08]
    W32(c.ecx, c.edx);  // 00021395 mov [ecx], edx
    c.edx = R32(c.eax + 0x8u);  // 00021397 mov edx, [eax+0x08]
    Push(c, c.ebx);  // 0002139A push ebx
    SetLow8(c.ebx, uint32_t(R8(c.edx + 0x29u)));  // 0002139B mov bl, byte ptr [edx+0x29]
    if ((c.ebx & 0xFF) == 0) {  // 000213A0 jnz 0x000213A5
        W32(c.edx + 0x4u, c.ecx);  // 000213A2 mov [edx+0x04], ecx
    }
    c.edx = R32(c.ecx + 0x4u);  // 000213A5 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 000213A8 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 000213AB mov edx, [esp+0x08]
    c.edx = R32(c.edx + 0x4u);  // 000213AF mov edx, [edx+0x04]
    if (c.ecx == R32(c.edx + 0x4u)) {  // 000213B5 jnz 0x000213C4
        W32(c.edx + 0x4u, c.eax);  // 000213B7 mov [edx+0x04], eax
        W32(c.eax + 0x8u, c.ecx);  // 000213BA mov [eax+0x08], ecx
        W32(c.ecx + 0x4u, c.eax);  // 000213BD mov [ecx+0x04], eax
        c.ebx = Pop(c);  // 000213C0 pop ebx
        return Ret(c, 0x4);  // 000213C1 ret 0x04
    }
    c.edx = R32(c.ecx + 0x4u);  // 000213C4 mov edx, [ecx+0x04]
    if (c.ecx == R32(c.edx + 0x8u)) {  // 000213CA jnz 0x000213D9
        W32(c.edx + 0x8u, c.eax);  // 000213CC mov [edx+0x08], eax
        W32(c.eax + 0x8u, c.ecx);  // 000213CF mov [eax+0x08], ecx
        W32(c.ecx + 0x4u, c.eax);  // 000213D2 mov [ecx+0x04], eax
        c.ebx = Pop(c);  // 000213D5 pop ebx
        return Ret(c, 0x4);  // 000213D6 ret 0x04
    }
    W32(c.edx, c.eax);  // 000213D9 mov [edx], eax
    W32(c.eax + 0x8u, c.ecx);  // 000213DB mov [eax+0x08], ecx
    W32(c.ecx + 0x4u, c.eax);  // 000213DE mov [ecx+0x04], eax
    c.ebx = Pop(c);  // 000213E1 pop ebx
    return Ret(c, 0x4);  // 000213E2 ret 0x04
}

// TreeRotate_21940 (00021940): as TREE_ROTATE(00021940, TreeLrotate, 0x65) was
void TreeRotate_21940(X86Context& c) {
    c.eax = R32(c.ecx + 0x8u);  // 00021940 mov eax, [ecx+0x08]
    c.edx = R32(c.eax);  // 00021943 mov edx, [eax]
    W32(c.ecx + 0x8u, c.edx);  // 00021945 mov [ecx+0x08], edx
    c.edx = R32(c.eax);  // 00021948 mov edx, [eax]
    Push(c, c.ebx);  // 0002194A push ebx
    SetLow8(c.ebx, uint32_t(R8(c.edx + 0x65u)));  // 0002194B mov bl, byte ptr [edx+0x65]
    if ((c.ebx & 0xFF) == 0) {  // 00021950 jnz 0x00021955
        W32(c.edx + 0x4u, c.ecx);  // 00021952 mov [edx+0x04], ecx
    }
    c.edx = R32(c.ecx + 0x4u);  // 00021955 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00021958 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 0002195B mov edx, [esp+0x08]
    c.edx = R32(c.edx + 0x4u);  // 0002195F mov edx, [edx+0x04]
    if (c.ecx == R32(c.edx + 0x4u)) {  // 00021965 jnz 0x00021973
        W32(c.edx + 0x4u, c.eax);  // 00021967 mov [edx+0x04], eax
        W32(c.eax, c.ecx);  // 0002196A mov [eax], ecx
        W32(c.ecx + 0x4u, c.eax);  // 0002196C mov [ecx+0x04], eax
        c.ebx = Pop(c);  // 0002196F pop ebx
        return Ret(c, 0x4);  // 00021970 ret 0x04
    }
    c.edx = R32(c.ecx + 0x4u);  // 00021973 mov edx, [ecx+0x04]
    if (c.ecx == R32(c.edx)) {  // 00021978 jnz 0x00021985
        W32(c.edx, c.eax);  // 0002197A mov [edx], eax
        W32(c.eax, c.ecx);  // 0002197C mov [eax], ecx
        W32(c.ecx + 0x4u, c.eax);  // 0002197E mov [ecx+0x04], eax
        c.ebx = Pop(c);  // 00021981 pop ebx
        return Ret(c, 0x4);  // 00021982 ret 0x04
    }
    W32(c.edx + 0x8u, c.eax);  // 00021985 mov [edx+0x08], eax
    W32(c.eax, c.ecx);  // 00021988 mov [eax], ecx
    W32(c.ecx + 0x4u, c.eax);  // 0002198A mov [ecx+0x04], eax
    c.ebx = Pop(c);  // 0002198D pop ebx
    return Ret(c, 0x4);  // 0002198E ret 0x04
}

// TreeRotate_219A0 (000219A0): as TREE_ROTATE(000219A0, TreeRrotate, 0x65) was
void TreeRotate_219A0(X86Context& c) {
    c.eax = R32(c.ecx);  // 000219A0 mov eax, [ecx]
    c.edx = R32(c.eax + 0x8u);  // 000219A2 mov edx, [eax+0x08]
    W32(c.ecx, c.edx);  // 000219A5 mov [ecx], edx
    c.edx = R32(c.eax + 0x8u);  // 000219A7 mov edx, [eax+0x08]
    Push(c, c.ebx);  // 000219AA push ebx
    SetLow8(c.ebx, uint32_t(R8(c.edx + 0x65u)));  // 000219AB mov bl, byte ptr [edx+0x65]
    if ((c.ebx & 0xFF) == 0) {  // 000219B0 jnz 0x000219B5
        W32(c.edx + 0x4u, c.ecx);  // 000219B2 mov [edx+0x04], ecx
    }
    c.edx = R32(c.ecx + 0x4u);  // 000219B5 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 000219B8 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 000219BB mov edx, [esp+0x08]
    c.edx = R32(c.edx + 0x4u);  // 000219BF mov edx, [edx+0x04]
    if (c.ecx == R32(c.edx + 0x4u)) {  // 000219C5 jnz 0x000219D4
        W32(c.edx + 0x4u, c.eax);  // 000219C7 mov [edx+0x04], eax
        W32(c.eax + 0x8u, c.ecx);  // 000219CA mov [eax+0x08], ecx
        W32(c.ecx + 0x4u, c.eax);  // 000219CD mov [ecx+0x04], eax
        c.ebx = Pop(c);  // 000219D0 pop ebx
        return Ret(c, 0x4);  // 000219D1 ret 0x04
    }
    c.edx = R32(c.ecx + 0x4u);  // 000219D4 mov edx, [ecx+0x04]
    if (c.ecx == R32(c.edx + 0x8u)) {  // 000219DA jnz 0x000219E9
        W32(c.edx + 0x8u, c.eax);  // 000219DC mov [edx+0x08], eax
        W32(c.eax + 0x8u, c.ecx);  // 000219DF mov [eax+0x08], ecx
        W32(c.ecx + 0x4u, c.eax);  // 000219E2 mov [ecx+0x04], eax
        c.ebx = Pop(c);  // 000219E5 pop ebx
        return Ret(c, 0x4);  // 000219E6 ret 0x04
    }
    W32(c.edx, c.eax);  // 000219E9 mov [edx], eax
    W32(c.eax + 0x8u, c.ecx);  // 000219EB mov [eax+0x08], ecx
    W32(c.ecx + 0x4u, c.eax);  // 000219EE mov [ecx+0x04], eax
    c.ebx = Pop(c);  // 000219F1 pop ebx
    return Ret(c, 0x4);  // 000219F2 ret 0x04
}

// TreeRotate_21E20 (00021E20): as TREE_ROTATE(00021E20, TreeLrotate, 0x2D) was
void TreeRotate_21E20(X86Context& c) {
    c.eax = R32(c.ecx + 0x8u);  // 00021E20 mov eax, [ecx+0x08]
    c.edx = R32(c.eax);  // 00021E23 mov edx, [eax]
    W32(c.ecx + 0x8u, c.edx);  // 00021E25 mov [ecx+0x08], edx
    c.edx = R32(c.eax);  // 00021E28 mov edx, [eax]
    Push(c, c.ebx);  // 00021E2A push ebx
    SetLow8(c.ebx, uint32_t(R8(c.edx + 0x2Du)));  // 00021E2B mov bl, byte ptr [edx+0x2D]
    if ((c.ebx & 0xFF) == 0) {  // 00021E30 jnz 0x00021E35
        W32(c.edx + 0x4u, c.ecx);  // 00021E32 mov [edx+0x04], ecx
    }
    c.edx = R32(c.ecx + 0x4u);  // 00021E35 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00021E38 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 00021E3B mov edx, [esp+0x08]
    c.edx = R32(c.edx + 0x4u);  // 00021E3F mov edx, [edx+0x04]
    if (c.ecx == R32(c.edx + 0x4u)) {  // 00021E45 jnz 0x00021E53
        W32(c.edx + 0x4u, c.eax);  // 00021E47 mov [edx+0x04], eax
        W32(c.eax, c.ecx);  // 00021E4A mov [eax], ecx
        W32(c.ecx + 0x4u, c.eax);  // 00021E4C mov [ecx+0x04], eax
        c.ebx = Pop(c);  // 00021E4F pop ebx
        return Ret(c, 0x4);  // 00021E50 ret 0x04
    }
    c.edx = R32(c.ecx + 0x4u);  // 00021E53 mov edx, [ecx+0x04]
    if (c.ecx == R32(c.edx)) {  // 00021E58 jnz 0x00021E65
        W32(c.edx, c.eax);  // 00021E5A mov [edx], eax
        W32(c.eax, c.ecx);  // 00021E5C mov [eax], ecx
        W32(c.ecx + 0x4u, c.eax);  // 00021E5E mov [ecx+0x04], eax
        c.ebx = Pop(c);  // 00021E61 pop ebx
        return Ret(c, 0x4);  // 00021E62 ret 0x04
    }
    W32(c.edx + 0x8u, c.eax);  // 00021E65 mov [edx+0x08], eax
    W32(c.eax, c.ecx);  // 00021E68 mov [eax], ecx
    W32(c.ecx + 0x4u, c.eax);  // 00021E6A mov [ecx+0x04], eax
    c.ebx = Pop(c);  // 00021E6D pop ebx
    return Ret(c, 0x4);  // 00021E6E ret 0x04
}

// TreeRotate_21E80 (00021E80): as TREE_ROTATE(00021E80, TreeRrotate, 0x2D) was
void TreeRotate_21E80(X86Context& c) {
    c.eax = R32(c.ecx);  // 00021E80 mov eax, [ecx]
    c.edx = R32(c.eax + 0x8u);  // 00021E82 mov edx, [eax+0x08]
    W32(c.ecx, c.edx);  // 00021E85 mov [ecx], edx
    c.edx = R32(c.eax + 0x8u);  // 00021E87 mov edx, [eax+0x08]
    Push(c, c.ebx);  // 00021E8A push ebx
    SetLow8(c.ebx, uint32_t(R8(c.edx + 0x2Du)));  // 00021E8B mov bl, byte ptr [edx+0x2D]
    if ((c.ebx & 0xFF) == 0) {  // 00021E90 jnz 0x00021E95
        W32(c.edx + 0x4u, c.ecx);  // 00021E92 mov [edx+0x04], ecx
    }
    c.edx = R32(c.ecx + 0x4u);  // 00021E95 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00021E98 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 00021E9B mov edx, [esp+0x08]
    c.edx = R32(c.edx + 0x4u);  // 00021E9F mov edx, [edx+0x04]
    if (c.ecx == R32(c.edx + 0x4u)) {  // 00021EA5 jnz 0x00021EB4
        W32(c.edx + 0x4u, c.eax);  // 00021EA7 mov [edx+0x04], eax
        W32(c.eax + 0x8u, c.ecx);  // 00021EAA mov [eax+0x08], ecx
        W32(c.ecx + 0x4u, c.eax);  // 00021EAD mov [ecx+0x04], eax
        c.ebx = Pop(c);  // 00021EB0 pop ebx
        return Ret(c, 0x4);  // 00021EB1 ret 0x04
    }
    c.edx = R32(c.ecx + 0x4u);  // 00021EB4 mov edx, [ecx+0x04]
    if (c.ecx == R32(c.edx + 0x8u)) {  // 00021EBA jnz 0x00021EC9
        W32(c.edx + 0x8u, c.eax);  // 00021EBC mov [edx+0x08], eax
        W32(c.eax + 0x8u, c.ecx);  // 00021EBF mov [eax+0x08], ecx
        W32(c.ecx + 0x4u, c.eax);  // 00021EC2 mov [ecx+0x04], eax
        c.ebx = Pop(c);  // 00021EC5 pop ebx
        return Ret(c, 0x4);  // 00021EC6 ret 0x04
    }
    W32(c.edx, c.eax);  // 00021EC9 mov [edx], eax
    W32(c.eax + 0x8u, c.ecx);  // 00021ECB mov [eax+0x08], ecx
    W32(c.ecx + 0x4u, c.eax);  // 00021ECE mov [ecx+0x04], eax
    c.ebx = Pop(c);  // 00021ED1 pop ebx
    return Ret(c, 0x4);  // 00021ED2 ret 0x04
}

// TreeStep_22500 (00022500): as TREE_STEP(00022500, TreeDec, 0x29) was
void TreeStep_22500(X86Context& c) {
    c.eax = R32(c.edx);  // 00022500 mov eax, [edx]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x29u)));  // 00022502 mov cl, byte ptr [eax+0x29]
    if ((c.ecx & 0xFF) != 0) {  // 00022507 jz 0x0002250F
        c.eax = R32(c.eax + 0x8u);  // 00022509 mov eax, [eax+0x08]
        W32(c.edx, c.eax);  // 0002250C mov [edx], eax
        return Ret(c);  // 0002250E ret
    }
    c.ecx = R32(c.eax);  // 0002250F mov ecx, [eax]
    Push(c, c.ebx);  // 00022511 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.ecx + 0x29u)));  // 00022512 mov bl, byte ptr [ecx+0x29]
    if ((c.ebx & 0xFF) != 0) goto loc_00022533;  // 00022517 jnz 0x00022533
    c.eax = R32(c.ecx + 0x8u);  // 00022519 mov eax, [ecx+0x08]
    SetLow8(c.ebx, uint32_t(R8(c.eax + 0x29u)));  // 0002251C mov bl, byte ptr [eax+0x29]
    if ((c.ebx & 0xFF) != 0) goto loc_0002252F;  // 00022521 jnz 0x0002252F
loc_00022523:
    c.ecx = c.eax;  // 00022523 mov ecx, eax
    c.eax = R32(c.ecx + 0x8u);  // 00022525 mov eax, [ecx+0x08]
    SetLow8(c.ebx, uint32_t(R8(c.eax + 0x29u)));  // 00022528 mov bl, byte ptr [eax+0x29]
    if ((c.ebx & 0xFF) == 0) goto loc_00022523;  // 0002252D jz 0x00022523
loc_0002252F:
    W32(c.edx, c.ecx);  // 0002252F mov [edx], ecx
    c.ebx = Pop(c);  // 00022531 pop ebx
    return Ret(c);  // 00022532 ret
loc_00022533:
    c.eax = R32(c.eax + 0x4u);  // 00022533 mov eax, [eax+0x04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x29u)));  // 00022536 mov cl, byte ptr [eax+0x29]
    if ((c.ecx & 0xFF) != 0) goto loc_0002255B;  // 0002253B jnz 0x0002255B
    // 0002253D lea ecx, [ecx] (filler)
loc_00022540:
    c.ecx = R32(c.edx);  // 00022540 mov ecx, [edx]
    if (c.ecx == R32(c.eax)) {  // 00022544 jnz 0x00022552
        W32(c.edx, c.eax);  // 00022546 mov [edx], eax
        c.eax = R32(c.eax + 0x4u);  // 00022548 mov eax, [eax+0x04]
        SetLow8(c.ecx, uint32_t(R8(c.eax + 0x29u)));  // 0002254B mov cl, byte ptr [eax+0x29]
        if ((c.ecx & 0xFF) == 0) goto loc_00022540;  // 00022550 jz 0x00022540
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x29u)));  // 00022552 mov cl, byte ptr [eax+0x29]
    if ((c.ecx & 0xFF) != 0) goto loc_0002255B;  // 00022557 jnz 0x0002255B
    W32(c.edx, c.eax);  // 00022559 mov [edx], eax
loc_0002255B:
    c.ebx = Pop(c);  // 0002255B pop ebx
    return Ret(c);  // 0002255C ret
}

// TreeStep_22660 (00022660): as TREE_STEP(00022660, TreeDec, 0x2D) was
void TreeStep_22660(X86Context& c) {
    c.eax = R32(c.edx);  // 00022660 mov eax, [edx]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x2Du)));  // 00022662 mov cl, byte ptr [eax+0x2D]
    if ((c.ecx & 0xFF) != 0) {  // 00022667 jz 0x0002266F
        c.eax = R32(c.eax + 0x8u);  // 00022669 mov eax, [eax+0x08]
        W32(c.edx, c.eax);  // 0002266C mov [edx], eax
        return Ret(c);  // 0002266E ret
    }
    c.ecx = R32(c.eax);  // 0002266F mov ecx, [eax]
    Push(c, c.ebx);  // 00022671 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.ecx + 0x2Du)));  // 00022672 mov bl, byte ptr [ecx+0x2D]
    if ((c.ebx & 0xFF) != 0) goto loc_00022693;  // 00022677 jnz 0x00022693
    c.eax = R32(c.ecx + 0x8u);  // 00022679 mov eax, [ecx+0x08]
    SetLow8(c.ebx, uint32_t(R8(c.eax + 0x2Du)));  // 0002267C mov bl, byte ptr [eax+0x2D]
    if ((c.ebx & 0xFF) != 0) goto loc_0002268F;  // 00022681 jnz 0x0002268F
loc_00022683:
    c.ecx = c.eax;  // 00022683 mov ecx, eax
    c.eax = R32(c.ecx + 0x8u);  // 00022685 mov eax, [ecx+0x08]
    SetLow8(c.ebx, uint32_t(R8(c.eax + 0x2Du)));  // 00022688 mov bl, byte ptr [eax+0x2D]
    if ((c.ebx & 0xFF) == 0) goto loc_00022683;  // 0002268D jz 0x00022683
loc_0002268F:
    W32(c.edx, c.ecx);  // 0002268F mov [edx], ecx
    c.ebx = Pop(c);  // 00022691 pop ebx
    return Ret(c);  // 00022692 ret
loc_00022693:
    c.eax = R32(c.eax + 0x4u);  // 00022693 mov eax, [eax+0x04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x2Du)));  // 00022696 mov cl, byte ptr [eax+0x2D]
    if ((c.ecx & 0xFF) != 0) goto loc_000226BB;  // 0002269B jnz 0x000226BB
    // 0002269D lea ecx, [ecx] (filler)
loc_000226A0:
    c.ecx = R32(c.edx);  // 000226A0 mov ecx, [edx]
    if (c.ecx == R32(c.eax)) {  // 000226A4 jnz 0x000226B2
        W32(c.edx, c.eax);  // 000226A6 mov [edx], eax
        c.eax = R32(c.eax + 0x4u);  // 000226A8 mov eax, [eax+0x04]
        SetLow8(c.ecx, uint32_t(R8(c.eax + 0x2Du)));  // 000226AB mov cl, byte ptr [eax+0x2D]
        if ((c.ecx & 0xFF) == 0) goto loc_000226A0;  // 000226B0 jz 0x000226A0
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x2Du)));  // 000226B2 mov cl, byte ptr [eax+0x2D]
    if ((c.ecx & 0xFF) != 0) goto loc_000226BB;  // 000226B7 jnz 0x000226BB
    W32(c.edx, c.eax);  // 000226B9 mov [edx], eax
loc_000226BB:
    c.ebx = Pop(c);  // 000226BB pop ebx
    return Ret(c);  // 000226BC ret
}

// TreeStep_226C0 (000226C0): as TREE_STEP(000226C0, TreeInc, 0x2D) was
void TreeStep_226C0(X86Context& c) {
    c.eax = R32(c.edx);  // 000226C0 mov eax, [edx]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x2Du)));  // 000226C2 mov cl, byte ptr [eax+0x2D]
    if ((c.ecx & 0xFF) != 0) goto loc_00022716;  // 000226C7 jnz 0x00022716
    c.ecx = R32(c.eax + 0x8u);  // 000226C9 mov ecx, [eax+0x08]
    Push(c, c.ebx);  // 000226CC push ebx
    SetLow8(c.ebx, uint32_t(R8(c.ecx + 0x2Du)));  // 000226CD mov bl, byte ptr [ecx+0x2D]
    if ((c.ebx & 0xFF) != 0) goto loc_000226EF;  // 000226D2 jnz 0x000226EF
    c.eax = R32(c.ecx);  // 000226D4 mov eax, [ecx]
    SetLow8(c.ebx, uint32_t(R8(c.eax + 0x2Du)));  // 000226D6 mov bl, byte ptr [eax+0x2D]
    if ((c.ebx & 0xFF) != 0) goto loc_000226EB;  // 000226DB jnz 0x000226EB
    // 000226DD lea ecx, [ecx] (filler)
loc_000226E0:
    c.ecx = c.eax;  // 000226E0 mov ecx, eax
    c.eax = R32(c.ecx);  // 000226E2 mov eax, [ecx]
    SetLow8(c.ebx, uint32_t(R8(c.eax + 0x2Du)));  // 000226E4 mov bl, byte ptr [eax+0x2D]
    if ((c.ebx & 0xFF) == 0) goto loc_000226E0;  // 000226E9 jz 0x000226E0
loc_000226EB:
    W32(c.edx, c.ecx);  // 000226EB mov [edx], ecx
    c.ebx = Pop(c);  // 000226ED pop ebx
    return Ret(c);  // 000226EE ret
loc_000226EF:
    c.eax = R32(c.eax + 0x4u);  // 000226EF mov eax, [eax+0x04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x2Du)));  // 000226F2 mov cl, byte ptr [eax+0x2D]
    if ((c.ecx & 0xFF) != 0) goto loc_00022713;  // 000226F7 jnz 0x00022713
    // 000226F9 lea esp, [esp] (filler)
loc_00022700:
    c.ecx = R32(c.edx);  // 00022700 mov ecx, [edx]
    if (c.ecx != R32(c.eax + 0x8u)) goto loc_00022713;  // 00022705 jnz 0x00022713
    W32(c.edx, c.eax);  // 00022707 mov [edx], eax
    c.eax = R32(c.eax + 0x4u);  // 00022709 mov eax, [eax+0x04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x2Du)));  // 0002270C mov cl, byte ptr [eax+0x2D]
    if ((c.ecx & 0xFF) == 0) goto loc_00022700;  // 00022711 jz 0x00022700
loc_00022713:
    W32(c.edx, c.eax);  // 00022713 mov [edx], eax
    c.ebx = Pop(c);  // 00022715 pop ebx
loc_00022716:
    return Ret(c);  // 00022716 ret
}

// TreeStep_22720 (00022720): as TREE_STEP(00022720, TreeDec, 0x65) was
void TreeStep_22720(X86Context& c) {
    c.eax = R32(c.edx);  // 00022720 mov eax, [edx]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x65u)));  // 00022722 mov cl, byte ptr [eax+0x65]
    if ((c.ecx & 0xFF) != 0) {  // 00022727 jz 0x0002272F
        c.eax = R32(c.eax + 0x8u);  // 00022729 mov eax, [eax+0x08]
        W32(c.edx, c.eax);  // 0002272C mov [edx], eax
        return Ret(c);  // 0002272E ret
    }
    c.ecx = R32(c.eax);  // 0002272F mov ecx, [eax]
    Push(c, c.ebx);  // 00022731 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.ecx + 0x65u)));  // 00022732 mov bl, byte ptr [ecx+0x65]
    if ((c.ebx & 0xFF) != 0) goto loc_00022753;  // 00022737 jnz 0x00022753
    c.eax = R32(c.ecx + 0x8u);  // 00022739 mov eax, [ecx+0x08]
    SetLow8(c.ebx, uint32_t(R8(c.eax + 0x65u)));  // 0002273C mov bl, byte ptr [eax+0x65]
    if ((c.ebx & 0xFF) != 0) goto loc_0002274F;  // 00022741 jnz 0x0002274F
loc_00022743:
    c.ecx = c.eax;  // 00022743 mov ecx, eax
    c.eax = R32(c.ecx + 0x8u);  // 00022745 mov eax, [ecx+0x08]
    SetLow8(c.ebx, uint32_t(R8(c.eax + 0x65u)));  // 00022748 mov bl, byte ptr [eax+0x65]
    if ((c.ebx & 0xFF) == 0) goto loc_00022743;  // 0002274D jz 0x00022743
loc_0002274F:
    W32(c.edx, c.ecx);  // 0002274F mov [edx], ecx
    c.ebx = Pop(c);  // 00022751 pop ebx
    return Ret(c);  // 00022752 ret
loc_00022753:
    c.eax = R32(c.eax + 0x4u);  // 00022753 mov eax, [eax+0x04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x65u)));  // 00022756 mov cl, byte ptr [eax+0x65]
    if ((c.ecx & 0xFF) != 0) goto loc_0002277B;  // 0002275B jnz 0x0002277B
    // 0002275D lea ecx, [ecx] (filler)
loc_00022760:
    c.ecx = R32(c.edx);  // 00022760 mov ecx, [edx]
    if (c.ecx == R32(c.eax)) {  // 00022764 jnz 0x00022772
        W32(c.edx, c.eax);  // 00022766 mov [edx], eax
        c.eax = R32(c.eax + 0x4u);  // 00022768 mov eax, [eax+0x04]
        SetLow8(c.ecx, uint32_t(R8(c.eax + 0x65u)));  // 0002276B mov cl, byte ptr [eax+0x65]
        if ((c.ecx & 0xFF) == 0) goto loc_00022760;  // 00022770 jz 0x00022760
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x65u)));  // 00022772 mov cl, byte ptr [eax+0x65]
    if ((c.ecx & 0xFF) != 0) goto loc_0002277B;  // 00022777 jnz 0x0002277B
    W32(c.edx, c.eax);  // 00022779 mov [edx], eax
loc_0002277B:
    c.ebx = Pop(c);  // 0002277B pop ebx
    return Ret(c);  // 0002277C ret
}

// TreeStep_22780 (00022780): as TREE_STEP(00022780, TreeInc, 0x65) was
void TreeStep_22780(X86Context& c) {
    c.eax = R32(c.edx);  // 00022780 mov eax, [edx]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x65u)));  // 00022782 mov cl, byte ptr [eax+0x65]
    if ((c.ecx & 0xFF) != 0) goto loc_000227D6;  // 00022787 jnz 0x000227D6
    c.ecx = R32(c.eax + 0x8u);  // 00022789 mov ecx, [eax+0x08]
    Push(c, c.ebx);  // 0002278C push ebx
    SetLow8(c.ebx, uint32_t(R8(c.ecx + 0x65u)));  // 0002278D mov bl, byte ptr [ecx+0x65]
    if ((c.ebx & 0xFF) != 0) goto loc_000227AF;  // 00022792 jnz 0x000227AF
    c.eax = R32(c.ecx);  // 00022794 mov eax, [ecx]
    SetLow8(c.ebx, uint32_t(R8(c.eax + 0x65u)));  // 00022796 mov bl, byte ptr [eax+0x65]
    if ((c.ebx & 0xFF) != 0) goto loc_000227AB;  // 0002279B jnz 0x000227AB
    // 0002279D lea ecx, [ecx] (filler)
loc_000227A0:
    c.ecx = c.eax;  // 000227A0 mov ecx, eax
    c.eax = R32(c.ecx);  // 000227A2 mov eax, [ecx]
    SetLow8(c.ebx, uint32_t(R8(c.eax + 0x65u)));  // 000227A4 mov bl, byte ptr [eax+0x65]
    if ((c.ebx & 0xFF) == 0) goto loc_000227A0;  // 000227A9 jz 0x000227A0
loc_000227AB:
    W32(c.edx, c.ecx);  // 000227AB mov [edx], ecx
    c.ebx = Pop(c);  // 000227AD pop ebx
    return Ret(c);  // 000227AE ret
loc_000227AF:
    c.eax = R32(c.eax + 0x4u);  // 000227AF mov eax, [eax+0x04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x65u)));  // 000227B2 mov cl, byte ptr [eax+0x65]
    if ((c.ecx & 0xFF) != 0) goto loc_000227D3;  // 000227B7 jnz 0x000227D3
    // 000227B9 lea esp, [esp] (filler)
loc_000227C0:
    c.ecx = R32(c.edx);  // 000227C0 mov ecx, [edx]
    if (c.ecx != R32(c.eax + 0x8u)) goto loc_000227D3;  // 000227C5 jnz 0x000227D3
    W32(c.edx, c.eax);  // 000227C7 mov [edx], eax
    c.eax = R32(c.eax + 0x4u);  // 000227C9 mov eax, [eax+0x04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x65u)));  // 000227CC mov cl, byte ptr [eax+0x65]
    if ((c.ecx & 0xFF) == 0) goto loc_000227C0;  // 000227D1 jz 0x000227C0
loc_000227D3:
    W32(c.edx, c.eax);  // 000227D3 mov [edx], eax
    c.ebx = Pop(c);  // 000227D5 pop ebx
loc_000227D6:
    return Ret(c);  // 000227D6 ret
}

// DlgManager_ManagerDeletingDtor_242C0 (000242C0): DlgManager; as MANAGER_DELETING_DTOR(000242C0, 0x00837728) was
void DlgManager_ManagerDeletingDtor_242C0(X86Context& c) {
    Push(c, c.esi);  // 000242C0 push esi
    c.esi = c.ecx;  // 000242C1 mov esi, ecx
    W32(c.esi, 0x837728u);  // 000242C3 mov dword ptr [esi], 0x837728
    CallAt(c, 0x0028D7D0, 0x000242CE);  // 000242C9 call 0x0028D7D0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) == 0) goto loc_000242DE;  // 000242D3 jz 0x000242DE
loc_000242DE:
    c.eax = c.esi;  // 000242DE mov eax, esi
    c.esi = Pop(c);  // 000242E0 pop esi
    return Ret(c, 0x4);  // 000242E1 ret 0x04
}

// LocStringManager_ManagerDeletingDtor_24490 (00024490): LocStringManager; as MANAGER_DELETING_DTOR(00024490, 0x0083765C) was
void LocStringManager_ManagerDeletingDtor_24490(X86Context& c) {
    Push(c, c.esi);  // 00024490 push esi
    c.esi = c.ecx;  // 00024491 mov esi, ecx
    W32(c.esi, 0x83765Cu);  // 00024493 mov dword ptr [esi], 0x83765C
    CallAt(c, 0x0028D7D0, 0x0002449E);  // 00024499 call 0x0028D7D0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 000244A3 jz 0x000244AE
        Push(c, c.esi);  // 000244A5 push esi
        CallAt(c, 0x000428D0, 0x000244AB);  // 000244A6 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000244AB add esp, 0x04
    }
    c.eax = c.esi;  // 000244AE mov eax, esi
    c.esi = Pop(c);  // 000244B0 pop esi
    return Ret(c, 0x4);  // 000244B1 ret 0x04
}

// DbManager_ManagerDeletingDtor_245D0 (000245D0): DbManager; as MANAGER_DELETING_DTOR(000245D0, 0x008376A0) was
void DbManager_ManagerDeletingDtor_245D0(X86Context& c) {
    Push(c, c.esi);  // 000245D0 push esi
    c.esi = c.ecx;  // 000245D1 mov esi, ecx
    W32(c.esi, 0x8376A0u);  // 000245D3 mov dword ptr [esi], 0x8376A0
    CallAt(c, 0x0028D7D0, 0x000245DE);  // 000245D9 call 0x0028D7D0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 000245E3 jz 0x000245EE
        Push(c, c.esi);  // 000245E5 push esi
        CallAt(c, 0x000428D0, 0x000245EB);  // 000245E6 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000245EB add esp, 0x04
    }
    c.eax = c.esi;  // 000245EE mov eax, esi
    c.esi = Pop(c);  // 000245F0 pop esi
    return Ret(c, 0x4);  // 000245F1 ret 0x04
}

// CfgstrManager_ManagerDeletingDtor_24600 (00024600): CfgstrManager; as MANAGER_DELETING_DTOR(00024600, 0x00837618) was
void CfgstrManager_ManagerDeletingDtor_24600(X86Context& c) {
    Push(c, c.esi);  // 00024600 push esi
    c.esi = c.ecx;  // 00024601 mov esi, ecx
    W32(c.esi, 0x837618u);  // 00024603 mov dword ptr [esi], 0x837618
    CallAt(c, 0x0028D7D0, 0x0002460E);  // 00024609 call 0x0028D7D0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00024613 jz 0x0002461E
        Push(c, c.esi);  // 00024615 push esi
        CallAt(c, 0x000428D0, 0x0002461B);  // 00024616 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0002461B add esp, 0x04
    }
    c.eax = c.esi;  // 0002461E mov eax, esi
    c.esi = Pop(c);  // 00024620 pop esi
    return Ret(c, 0x4);  // 00024621 ret 0x04
}

// ResourceManager_ManagerDeletingDtor_24EB0 (00024EB0): ResourceManager (no vtable of its own); as MANAGER_DELETING_DTOR(00024EB0, 0) was
void ResourceManager_ManagerDeletingDtor_24EB0(X86Context& c) {
    Push(c, c.esi);  // 00024EB0 push esi
    c.esi = c.ecx;  // 00024EB1 mov esi, ecx
    CallAt(c, 0x0028D7D0, 0x00024EB8);  // 00024EB3 call 0x0028D7D0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00024EBD jz 0x00024EC8
        Push(c, c.esi);  // 00024EBF push esi
        CallAt(c, 0x000428D0, 0x00024EC5);  // 00024EC0 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00024EC5 add esp, 0x04
    }
    c.eax = c.esi;  // 00024EC8 mov eax, esi
    c.esi = Pop(c);  // 00024ECA pop esi
    return Ret(c, 0x4);  // 00024ECB ret 0x04
}

// ModelManager_ManagerDeletingDtor_29960 (00029960): ModelManager; as MANAGER_DELETING_DTOR(00029960, 0x0083BE8C) was
void ModelManager_ManagerDeletingDtor_29960(X86Context& c) {
    Push(c, c.esi);  // 00029960 push esi
    c.esi = c.ecx;  // 00029961 mov esi, ecx
    W32(c.esi, 0x83BE8Cu);  // 00029963 mov dword ptr [esi], 0x83BE8C
    CallAt(c, 0x0028D7D0, 0x0002996E);  // 00029969 call 0x0028D7D0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 00029973 jz 0x0002997E
        Push(c, c.esi);  // 00029975 push esi
        CallAt(c, 0x000428D0, 0x0002997B);  // 00029976 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0002997B add esp, 0x04
    }
    c.eax = c.esi;  // 0002997E mov eax, esi
    c.esi = Pop(c);  // 00029980 pop esi
    return Ret(c, 0x4);  // 00029981 ret 0x04
}

// XmpbManager_ManagerDeletingDtor_29990 (00029990): XmpbManager; as MANAGER_DELETING_DTOR(00029990, 0x0083BEA4) was
void XmpbManager_ManagerDeletingDtor_29990(X86Context& c) {
    Push(c, c.esi);  // 00029990 push esi
    c.esi = c.ecx;  // 00029991 mov esi, ecx
    W32(c.esi, 0x83BEA4u);  // 00029993 mov dword ptr [esi], 0x83BEA4
    CallAt(c, 0x0028D7D0, 0x0002999E);  // 00029999 call 0x0028D7D0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 000299A3 jz 0x000299AE
        Push(c, c.esi);  // 000299A5 push esi
        CallAt(c, 0x000428D0, 0x000299AB);  // 000299A6 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000299AB add esp, 0x04
    }
    c.eax = c.esi;  // 000299AE mov eax, esi
    c.esi = Pop(c);  // 000299B0 pop esi
    return Ret(c, 0x4);  // 000299B1 ret 0x04
}

// AitbManager_ManagerDeletingDtor_2BF50 (0002BF50): AitbManager; as MANAGER_DELETING_DTOR(0002BF50, 0x0083CE3C) was
void AitbManager_ManagerDeletingDtor_2BF50(X86Context& c) {
    Push(c, c.esi);  // 0002BF50 push esi
    c.esi = c.ecx;  // 0002BF51 mov esi, ecx
    W32(c.esi, 0x83CE3Cu);  // 0002BF53 mov dword ptr [esi], 0x83CE3C
    CallAt(c, 0x0028D7D0, 0x0002BF5E);  // 0002BF59 call 0x0028D7D0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0002BF63 jz 0x0002BF6E
        Push(c, c.esi);  // 0002BF65 push esi
        CallAt(c, 0x000428D0, 0x0002BF6B);  // 0002BF66 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0002BF6B add esp, 0x04
    }
    c.eax = c.esi;  // 0002BF6E mov eax, esi
    c.esi = Pop(c);  // 0002BF70 pop esi
    return Ret(c, 0x4);  // 0002BF71 ret 0x04
}

// TreeEnd_225E0 (000225E0): as TREE_END(000225E0, 8, 0x65) was
void TreeEnd_225E0(X86Context& c) {
    c.ecx = R32(c.eax + 0x8u);  // 000225E0 mov ecx, [eax+0x08]
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x65u)));  // 000225E3 mov dl, byte ptr [ecx+0x65]
    if ((c.edx & 0xFF) != 0) goto loc_000225FC;  // 000225E8 jnz 0x000225FC
    // 000225EA lea ebx, [ebx] (filler)
loc_000225F0:
    c.eax = c.ecx;  // 000225F0 mov eax, ecx
    c.ecx = R32(c.eax + 0x8u);  // 000225F2 mov ecx, [eax+0x08]
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x65u)));  // 000225F5 mov dl, byte ptr [ecx+0x65]
    if ((c.edx & 0xFF) == 0) goto loc_000225F0;  // 000225FA jz 0x000225F0
loc_000225FC:
    return Ret(c);  // 000225FC ret
}

// TreeEnd_22600 (00022600): as TREE_END(00022600, 0, 0x65) was
void TreeEnd_22600(X86Context& c) {
    c.ecx = R32(c.eax);  // 00022600 mov ecx, [eax]
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x65u)));  // 00022602 mov dl, byte ptr [ecx+0x65]
    if ((c.edx & 0xFF) != 0) goto loc_0002261B;  // 00022607 jnz 0x0002261B
    // 00022609 lea esp, [esp] (filler)
loc_00022610:
    c.eax = c.ecx;  // 00022610 mov eax, ecx
    c.ecx = R32(c.eax);  // 00022612 mov ecx, [eax]
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x65u)));  // 00022614 mov dl, byte ptr [ecx+0x65]
    if ((c.edx & 0xFF) == 0) goto loc_00022610;  // 00022619 jz 0x00022610
loc_0002261B:
    return Ret(c);  // 0002261B ret
}

// TreeEnd_22620 (00022620): as TREE_END(00022620, 8, 0x2D) was
void TreeEnd_22620(X86Context& c) {
    c.ecx = R32(c.eax + 0x8u);  // 00022620 mov ecx, [eax+0x08]
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x2Du)));  // 00022623 mov dl, byte ptr [ecx+0x2D]
    if ((c.edx & 0xFF) != 0) goto loc_0002263C;  // 00022628 jnz 0x0002263C
    // 0002262A lea ebx, [ebx] (filler)
loc_00022630:
    c.eax = c.ecx;  // 00022630 mov eax, ecx
    c.ecx = R32(c.eax + 0x8u);  // 00022632 mov ecx, [eax+0x08]
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x2Du)));  // 00022635 mov dl, byte ptr [ecx+0x2D]
    if ((c.edx & 0xFF) == 0) goto loc_00022630;  // 0002263A jz 0x00022630
loc_0002263C:
    return Ret(c);  // 0002263C ret
}

// TreeEnd_22640 (00022640): as TREE_END(00022640, 0, 0x2D) was
void TreeEnd_22640(X86Context& c) {
    c.ecx = R32(c.eax);  // 00022640 mov ecx, [eax]
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x2Du)));  // 00022642 mov dl, byte ptr [ecx+0x2D]
    if ((c.edx & 0xFF) != 0) goto loc_0002265B;  // 00022647 jnz 0x0002265B
    // 00022649 lea esp, [esp] (filler)
loc_00022650:
    c.eax = c.ecx;  // 00022650 mov eax, ecx
    c.ecx = R32(c.eax);  // 00022652 mov ecx, [eax]
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x2Du)));  // 00022654 mov dl, byte ptr [ecx+0x2D]
    if ((c.edx & 0xFF) == 0) goto loc_00022650;  // 00022659 jz 0x00022650
loc_0002265B:
    return Ret(c);  // 0002265B ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00016C60) { decomp::exact::EntSetString_16C60(ctx); }
DECOMP_FUNC(00016CD0) { decomp::exact::EntGetString_16CD0(ctx); }
DECOMP_FUNC(00016D70) { decomp::exact::EntSetVec_16D70(ctx); }
DECOMP_FUNC(00016DE0) { decomp::exact::EntGetVec_16DE0(ctx); }
DECOMP_FUNC(00016EB0) { decomp::exact::EntSetString_16EB0(ctx); }
DECOMP_FUNC(00016F20) { decomp::exact::EntGetString_16F20(ctx); }
DECOMP_FUNC(00016FC0) { decomp::exact::EntSetInt_16FC0(ctx); }
DECOMP_FUNC(00017020) { decomp::exact::EntGetInt_17020(ctx); }
DECOMP_FUNC(00017080) { decomp::exact::EntSetFloat_17080(ctx); }
DECOMP_FUNC(000170E0) { decomp::exact::EntGetFloat_170E0(ctx); }
DECOMP_FUNC(00017140) { decomp::exact::EntSetFloat_17140(ctx); }
DECOMP_FUNC(000171A0) { decomp::exact::EntGetFloat_171A0(ctx); }
DECOMP_FUNC(00017200) { decomp::exact::EntSetString_17200(ctx); }
DECOMP_FUNC(00017270) { decomp::exact::EntGetString_17270(ctx); }
DECOMP_FUNC(00017310) { decomp::exact::EntSetString_17310(ctx); }
DECOMP_FUNC(00017380) { decomp::exact::EntGetString_17380(ctx); }
DECOMP_FUNC(00017420) { decomp::exact::EntSetString_17420(ctx); }
DECOMP_FUNC(00017490) { decomp::exact::EntGetString_17490(ctx); }
DECOMP_FUNC(00017530) { decomp::exact::EntSetFloat_17530(ctx); }
DECOMP_FUNC(00017590) { decomp::exact::EntGetFloat_17590(ctx); }
DECOMP_FUNC(000175F0) { decomp::exact::EntSetFloat_175F0(ctx); }
DECOMP_FUNC(00017650) { decomp::exact::EntGetFloat_17650(ctx); }
DECOMP_FUNC(000176B0) { decomp::exact::EntSetInt_176B0(ctx); }
DECOMP_FUNC(00017710) { decomp::exact::EntGetInt_17710(ctx); }
DECOMP_FUNC(00017770) { decomp::exact::EntSetInt_17770(ctx); }
DECOMP_FUNC(000177D0) { decomp::exact::EntGetInt_177D0(ctx); }
DECOMP_FUNC(00017830) { decomp::exact::EntSetInt_17830(ctx); }
DECOMP_FUNC(00017890) { decomp::exact::EntGetInt_17890(ctx); }
DECOMP_FUNC(000178F0) { decomp::exact::EntSetVec_178F0(ctx); }
DECOMP_FUNC(00017960) { decomp::exact::EntGetVec_17960(ctx); }
DECOMP_FUNC(00017A30) { decomp::exact::EntSetVec_17A30(ctx); }
DECOMP_FUNC(00017AA0) { decomp::exact::EntGetVec_17AA0(ctx); }
DECOMP_FUNC(00017B70) { decomp::exact::EntSetFloat_17B70(ctx); }
DECOMP_FUNC(00017BD0) { decomp::exact::EntGetFloat_17BD0(ctx); }
DECOMP_FUNC(00017C30) { decomp::exact::EntSetInt_17C30(ctx); }
DECOMP_FUNC(00017C90) { decomp::exact::EntGetInt_17C90(ctx); }
DECOMP_FUNC(00017CF0) { decomp::exact::EntSetFloat_17CF0(ctx); }
DECOMP_FUNC(00017D50) { decomp::exact::EntGetFloat_17D50(ctx); }
DECOMP_FUNC(00017DB0) { decomp::exact::EntSetString_17DB0(ctx); }
DECOMP_FUNC(00017E20) { decomp::exact::EntGetString_17E20(ctx); }
DECOMP_FUNC(00017EC0) { decomp::exact::EntSetString_17EC0(ctx); }
DECOMP_FUNC(00017F30) { decomp::exact::EntGetString_17F30(ctx); }
DECOMP_FUNC(00017FD0) { decomp::exact::EntSetString_17FD0(ctx); }
DECOMP_FUNC(00018040) { decomp::exact::EntGetString_18040(ctx); }
DECOMP_FUNC(000180E0) { decomp::exact::EntSetInt_180E0(ctx); }
DECOMP_FUNC(00018140) { decomp::exact::EntGetInt_18140(ctx); }
DECOMP_FUNC(000181A0) { decomp::exact::EntSetString_181A0(ctx); }
DECOMP_FUNC(00018210) { decomp::exact::EntGetString_18210(ctx); }
DECOMP_FUNC(000182B0) { decomp::exact::EntSetInt_182B0(ctx); }
DECOMP_FUNC(00018310) { decomp::exact::EntGetInt_18310(ctx); }
DECOMP_FUNC(00018370) { decomp::exact::EntSetInt_18370(ctx); }
DECOMP_FUNC(000183D0) { decomp::exact::EntGetInt_183D0(ctx); }
DECOMP_FUNC(00018430) { decomp::exact::EntSetFloat_18430(ctx); }
DECOMP_FUNC(00018490) { decomp::exact::EntGetFloat_18490(ctx); }
DECOMP_FUNC(00018500) { decomp::exact::EntSetFloat_18500(ctx); }
DECOMP_FUNC(00018560) { decomp::exact::EntGetFloat_18560(ctx); }
DECOMP_FUNC(000185D0) { decomp::exact::EntSetVec_185D0(ctx); }
DECOMP_FUNC(00018640) { decomp::exact::EntGetVec_18640(ctx); }
DECOMP_FUNC(00018720) { decomp::exact::EntSetVec_18720(ctx); }
DECOMP_FUNC(00018790) { decomp::exact::EntGetVec_18790(ctx); }
DECOMP_FUNC(00018870) { decomp::exact::EntSetVec_18870(ctx); }
DECOMP_FUNC(000188E0) { decomp::exact::EntGetVec_188E0(ctx); }
DECOMP_FUNC(000189C0) { decomp::exact::EntSetFloat_189C0(ctx); }
DECOMP_FUNC(00018A20) { decomp::exact::EntGetFloat_18A20(ctx); }
DECOMP_FUNC(00018A90) { decomp::exact::EntSetFloat_18A90(ctx); }
DECOMP_FUNC(00018AF0) { decomp::exact::EntGetFloat_18AF0(ctx); }
DECOMP_FUNC(00018B60) { decomp::exact::EntSetFloat_18B60(ctx); }
DECOMP_FUNC(00018BC0) { decomp::exact::EntGetFloat_18BC0(ctx); }
DECOMP_FUNC(00018C30) { decomp::exact::EntSetInt_18C30(ctx); }
DECOMP_FUNC(00018C90) { decomp::exact::EntGetInt_18C90(ctx); }
DECOMP_FUNC(00018CF0) { decomp::exact::EntSetInt_18CF0(ctx); }
DECOMP_FUNC(00018D50) { decomp::exact::EntGetInt_18D50(ctx); }
DECOMP_FUNC(00018DB0) { decomp::exact::EntSetInt_18DB0(ctx); }
DECOMP_FUNC(00018E10) { decomp::exact::EntGetInt_18E10(ctx); }
DECOMP_FUNC(00018E70) { decomp::exact::EntSetNarrow_18E70(ctx); }
DECOMP_FUNC(00018ED0) { decomp::exact::EntGetNarrow_18ED0(ctx); }
DECOMP_FUNC(00018F40) { decomp::exact::EntSetFloat_18F40(ctx); }
DECOMP_FUNC(00018FA0) { decomp::exact::EntGetFloat_18FA0(ctx); }
DECOMP_FUNC(00019010) { decomp::exact::EntSetFloat_19010(ctx); }
DECOMP_FUNC(00019070) { decomp::exact::EntGetFloat_19070(ctx); }
DECOMP_FUNC(000190E0) { decomp::exact::EntSetInt_190E0(ctx); }
DECOMP_FUNC(00019140) { decomp::exact::EntGetInt_19140(ctx); }
DECOMP_FUNC(000191A0) { decomp::exact::EntSetInt_191A0(ctx); }
DECOMP_FUNC(00019200) { decomp::exact::EntGetInt_19200(ctx); }
DECOMP_FUNC(00019260) { decomp::exact::EntSetVec_19260(ctx); }
DECOMP_FUNC(000192D0) { decomp::exact::EntGetVec_192D0(ctx); }
DECOMP_FUNC(000193B0) { decomp::exact::EntSetInt_193B0(ctx); }
DECOMP_FUNC(00019410) { decomp::exact::EntGetInt_19410(ctx); }
DECOMP_FUNC(00019470) { decomp::exact::EntSetInt_19470(ctx); }
DECOMP_FUNC(000194D0) { decomp::exact::EntGetInt_194D0(ctx); }
DECOMP_FUNC(00019530) { decomp::exact::EntSetInt_19530(ctx); }
DECOMP_FUNC(00019590) { decomp::exact::EntGetInt_19590(ctx); }
DECOMP_FUNC(000195F0) { decomp::exact::EntSetFloat_195F0(ctx); }
DECOMP_FUNC(00019650) { decomp::exact::EntGetFloat_19650(ctx); }
DECOMP_FUNC(000196C0) { decomp::exact::EntSetFloat_196C0(ctx); }
DECOMP_FUNC(00019720) { decomp::exact::EntGetFloat_19720(ctx); }
DECOMP_FUNC(00019790) { decomp::exact::EntSetFloat_19790(ctx); }
DECOMP_FUNC(000197F0) { decomp::exact::EntGetFloat_197F0(ctx); }
DECOMP_FUNC(00019860) { decomp::exact::EntSetInt_19860(ctx); }
DECOMP_FUNC(000198C0) { decomp::exact::EntGetInt_198C0(ctx); }
DECOMP_FUNC(00019920) { decomp::exact::EntSetInt_19920(ctx); }
DECOMP_FUNC(00019980) { decomp::exact::EntGetInt_19980(ctx); }
DECOMP_FUNC(000199E0) { decomp::exact::EntSetInt_199E0(ctx); }
DECOMP_FUNC(00019A40) { decomp::exact::EntGetInt_19A40(ctx); }
DECOMP_FUNC(00019AA0) { decomp::exact::EntSetString_19AA0(ctx); }
DECOMP_FUNC(00019B20) { decomp::exact::EntGetString_19B20(ctx); }
DECOMP_FUNC(00019BD0) { decomp::exact::EntSetInt_19BD0(ctx); }
DECOMP_FUNC(00019C30) { decomp::exact::EntGetInt_19C30(ctx); }
DECOMP_FUNC(00019C90) { decomp::exact::EntSetInt_19C90(ctx); }
DECOMP_FUNC(00019CF0) { decomp::exact::EntGetInt_19CF0(ctx); }
DECOMP_FUNC(00019D50) { decomp::exact::EntSetString_19D50(ctx); }
DECOMP_FUNC(00019DD0) { decomp::exact::EntGetString_19DD0(ctx); }
DECOMP_FUNC(00019E80) { decomp::exact::EntSetInt_19E80(ctx); }
DECOMP_FUNC(00019EE0) { decomp::exact::EntGetInt_19EE0(ctx); }
DECOMP_FUNC(00019F40) { decomp::exact::EntSetFloat_19F40(ctx); }
DECOMP_FUNC(00019FA0) { decomp::exact::EntGetFloat_19FA0(ctx); }
DECOMP_FUNC(0001A010) { decomp::exact::EntSetInt_1A010(ctx); }
DECOMP_FUNC(0001A070) { decomp::exact::EntGetWord_1A070(ctx); }
DECOMP_FUNC(0001A0F0) { decomp::exact::EntSetInt_1A0F0(ctx); }
DECOMP_FUNC(0001A150) { decomp::exact::EntGetInt_1A150(ctx); }
DECOMP_FUNC(0001A1B0) { decomp::exact::EntSetInt_1A1B0(ctx); }
DECOMP_FUNC(0001A210) { decomp::exact::EntGetInt_1A210(ctx); }
DECOMP_FUNC(0001A270) { decomp::exact::EntSetInt_1A270(ctx); }
DECOMP_FUNC(0001A2D0) { decomp::exact::EntGetWord_1A2D0(ctx); }
DECOMP_FUNC(0001A350) { decomp::exact::EntSetInt_1A350(ctx); }
DECOMP_FUNC(0001A3B0) { decomp::exact::EntGetInt_1A3B0(ctx); }
DECOMP_FUNC(0001A410) { decomp::exact::EntSetNarrow_1A410(ctx); }
DECOMP_FUNC(0001A470) { decomp::exact::EntGetNarrow_1A470(ctx); }
DECOMP_FUNC(0001A4D0) { decomp::exact::EntSetNarrow_1A4D0(ctx); }
DECOMP_FUNC(0001A530) { decomp::exact::EntGetNarrow_1A530(ctx); }
DECOMP_FUNC(0001A590) { decomp::exact::EntSetInt_1A590(ctx); }
DECOMP_FUNC(0001A5F0) { decomp::exact::EntGetInt_1A5F0(ctx); }
DECOMP_FUNC(0001A650) { decomp::exact::EntSetInt_1A650(ctx); }
DECOMP_FUNC(0001A6B0) { decomp::exact::EntGetInt_1A6B0(ctx); }
DECOMP_FUNC(0001A710) { decomp::exact::EntSetString_1A710(ctx); }
DECOMP_FUNC(0001A790) { decomp::exact::EntGetString_1A790(ctx); }
DECOMP_FUNC(0001A840) { decomp::exact::EntSetString_1A840(ctx); }
DECOMP_FUNC(0001A8C0) { decomp::exact::EntGetString_1A8C0(ctx); }
DECOMP_FUNC(0001A970) { decomp::exact::EntSetString_1A970(ctx); }
DECOMP_FUNC(0001A9F0) { decomp::exact::EntGetString_1A9F0(ctx); }
DECOMP_FUNC(0001AAA0) { decomp::exact::EntSetString_1AAA0(ctx); }
DECOMP_FUNC(0001AB20) { decomp::exact::EntGetString_1AB20(ctx); }
DECOMP_FUNC(0001ABD0) { decomp::exact::EntSetInt_1ABD0(ctx); }
DECOMP_FUNC(0001AC30) { decomp::exact::EntGetInt_1AC30(ctx); }
DECOMP_FUNC(0001AC90) { decomp::exact::EntSetString_1AC90(ctx); }
DECOMP_FUNC(0001AD00) { decomp::exact::EntGetString_1AD00(ctx); }
DECOMP_FUNC(0001ADA0) { decomp::exact::EntSetInt_1ADA0(ctx); }
DECOMP_FUNC(0001AE00) { decomp::exact::EntGetInt_1AE00(ctx); }
DECOMP_FUNC(0001AE60) { decomp::exact::EntSetFloat_1AE60(ctx); }
DECOMP_FUNC(0001AEC0) { decomp::exact::EntGetFloat_1AEC0(ctx); }
DECOMP_FUNC(0001AF20) { decomp::exact::EntSetInt_1AF20(ctx); }
DECOMP_FUNC(0001AF80) { decomp::exact::EntGetWord_1AF80(ctx); }
DECOMP_FUNC(0001B000) { decomp::exact::EntSetInt_1B000(ctx); }
DECOMP_FUNC(0001B060) { decomp::exact::EntGetWord_1B060(ctx); }
DECOMP_FUNC(0001B0E0) { decomp::exact::EntSetFloat_1B0E0(ctx); }
DECOMP_FUNC(0001B140) { decomp::exact::EntGetFloat_1B140(ctx); }
DECOMP_FUNC(0001B1A0) { decomp::exact::EntSetFloat_1B1A0(ctx); }
DECOMP_FUNC(0001B200) { decomp::exact::EntGetFloat_1B200(ctx); }
DECOMP_FUNC(0001B260) { decomp::exact::EntSetInt_1B260(ctx); }
DECOMP_FUNC(0001B2C0) { decomp::exact::EntGetWord_1B2C0(ctx); }
DECOMP_FUNC(0001B340) { decomp::exact::EntSetInt_1B340(ctx); }
DECOMP_FUNC(0001B3A0) { decomp::exact::EntGetInt_1B3A0(ctx); }
DECOMP_FUNC(0001B400) { decomp::exact::EntSetInt_1B400(ctx); }
DECOMP_FUNC(0001B460) { decomp::exact::EntGetInt_1B460(ctx); }
DECOMP_FUNC(0001B4C0) { decomp::exact::EntSetInt_1B4C0(ctx); }
DECOMP_FUNC(0001B520) { decomp::exact::EntGetInt_1B520(ctx); }
DECOMP_FUNC(0001ED20) { decomp::exact::SpgManager_ManagerDeletingDtor_1ED20(ctx); }
DECOMP_FUNC(00021330) { decomp::exact::TreeRotate_21330(ctx); }
DECOMP_FUNC(00021390) { decomp::exact::TreeRotate_21390(ctx); }
DECOMP_FUNC(00021940) { decomp::exact::TreeRotate_21940(ctx); }
DECOMP_FUNC(000219A0) { decomp::exact::TreeRotate_219A0(ctx); }
DECOMP_FUNC(00021E20) { decomp::exact::TreeRotate_21E20(ctx); }
DECOMP_FUNC(00021E80) { decomp::exact::TreeRotate_21E80(ctx); }
DECOMP_FUNC(00022500) { decomp::exact::TreeStep_22500(ctx); }
DECOMP_FUNC(00022660) { decomp::exact::TreeStep_22660(ctx); }
DECOMP_FUNC(000226C0) { decomp::exact::TreeStep_226C0(ctx); }
DECOMP_FUNC(00022720) { decomp::exact::TreeStep_22720(ctx); }
DECOMP_FUNC(00022780) { decomp::exact::TreeStep_22780(ctx); }
DECOMP_FUNC(000242C0) { decomp::exact::DlgManager_ManagerDeletingDtor_242C0(ctx); }
DECOMP_FUNC(00024490) { decomp::exact::LocStringManager_ManagerDeletingDtor_24490(ctx); }
DECOMP_FUNC(000245D0) { decomp::exact::DbManager_ManagerDeletingDtor_245D0(ctx); }
DECOMP_FUNC(00024600) { decomp::exact::CfgstrManager_ManagerDeletingDtor_24600(ctx); }
DECOMP_FUNC(00024EB0) { decomp::exact::ResourceManager_ManagerDeletingDtor_24EB0(ctx); }
DECOMP_FUNC(00029960) { decomp::exact::ModelManager_ManagerDeletingDtor_29960(ctx); }
DECOMP_FUNC(00029990) { decomp::exact::XmpbManager_ManagerDeletingDtor_29990(ctx); }
DECOMP_FUNC(0002BF50) { decomp::exact::AitbManager_ManagerDeletingDtor_2BF50(ctx); }
DECOMP_FUNC(000225E0) { decomp::exact::TreeEnd_225E0(ctx); }
DECOMP_FUNC(00022600) { decomp::exact::TreeEnd_22600(ctx); }
DECOMP_FUNC(00022620) { decomp::exact::TreeEnd_22620(ctx); }
DECOMP_FUNC(00022640) { decomp::exact::TreeEnd_22640(ctx); }
