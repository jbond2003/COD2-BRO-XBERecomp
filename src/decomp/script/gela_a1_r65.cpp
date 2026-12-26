// script / GELA mission section, agent 1 round 65: gela level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_gela_Event11Wave2Door1 (005B9640): the door event11_wave2_door1 found and opened (0x9227A8, 0x922574); the texts event11_wave2_door1; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x9221C4, 0x9227A8, 0x922574; an SEH frame
void BroLvl_gela_Event11Wave2Door1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B9640 push 0xFFFFFFFF
    Push(c, 0x34EB26u);  // 005B9642 push 0x34EB26
    c.eax = R32(c.fs_base);  // 005B9647 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B964D push eax
    W32(c.fs_base, c.esp);  // 005B964E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005B9655 sub esp, 0x10
    Push(c, c.esi);  // 005B9658 push esi
    Push(c, 0x808918u);  // 005B9659 push 0x808918
    c.ecx = c.esp + 0x8u;  // 005B965E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B9667);  // 005B9662 call 0x0011EB50
    Push(c, 0x0u);  // 005B9667 push 0x00
    Push(c, 0x0u);  // 005B9669 push 0x00
    Push(c, 0x0u);  // 005B966B push 0x00
    c.eax = c.esp + 0x10u;  // 005B966D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 005B9671 push 0xD786B4C
    Push(c, c.eax);  // 005B9676 push eax
    W32(c.esp + 0x30u, 0x0u);  // 005B9677 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x005B9685);  // 005B967F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005B9685 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005B9688 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005B968C mov esi, eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005B968E mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B969B);  // 005B9696 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 005B969B xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x808914u));  // 005B969E movss xmm1, dword ptr [0x00808914]
    Push(c, 0x3E99999Au);  // 005B96A6 push 0x3E99999A
    Push(c, 0x3E99999Au);  // 005B96AB push 0x3E99999A
    Push(c, 0x3F19999Au);  // 005B96B0 push 0x3F19999A
    c.ecx = c.esp + 0x14u;  // 005B96B5 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005B96B9 push ecx
    Push(c, c.esi);  // 005B96BA push esi
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005B96BB movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 005B96C1 movss [esp+0x20], xmm1
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005B96C7 movss [esp+0x24], xmm0
    CallAt(c, R32(0x9227A8u), 0x005B96D3);  // 005B96CD call [0x009227A8]
    Push(c, c.esi);  // 005B96D3 push esi
    CallAt(c, R32(0x922574u), 0x005B96DA);  // 005B96D4 call [0x00922574]
    c.ecx = R32(c.esp + 0x2Cu);  // 005B96DA mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 005B96DE add esp, 0x18
    c.esi = Pop(c);  // 005B96E1 pop esi
    W32(c.fs_base, c.ecx);  // 005B96E2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 005B96E9 add esp, 0x1C
    return Ret(c);  // 005B96EC ret
}

// BroLvl_gela_Event11Wave3KickDoor (005B9D70): the door event11_wave3_kick_door found and kicked open (0x9227A8, 0x922B20, 0x922794); the texts event11_wave3_kick_door; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x9221C4, 0x9227A8, 0x922B20, 0x922794; an SEH frame
void BroLvl_gela_Event11Wave3KickDoor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B9D70 push 0xFFFFFFFF
    Push(c, 0x34EBCAu);  // 005B9D72 push 0x34EBCA
    c.eax = R32(c.fs_base);  // 005B9D77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B9D7D push eax
    W32(c.fs_base, c.esp);  // 005B9D7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 005B9D85 sub esp, 0x28
    Push(c, c.esi);  // 005B9D88 push esi
    Push(c, 0x808A04u);  // 005B9D89 push 0x808A04
    c.ecx = c.esp + 0x8u;  // 005B9D8E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B9D97);  // 005B9D92 call 0x0011EB50
    Push(c, 0x0u);  // 005B9D97 push 0x00
    Push(c, 0x0u);  // 005B9D99 push 0x00
    Push(c, 0x0u);  // 005B9D9B push 0x00
    c.eax = c.esp + 0x10u;  // 005B9D9D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 005B9DA1 push 0xD786B4C
    Push(c, c.eax);  // 005B9DA6 push eax
    W32(c.esp + 0x48u, 0x0u);  // 005B9DA7 mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x9221C4u), 0x005B9DB5);  // 005B9DAF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005B9DB5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005B9DB8 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005B9DBC mov esi, eax
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 005B9DBE mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B9DCB);  // 005B9DC6 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 005B9DCB xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83ED80u));  // 005B9DCE movss xmm1, dword ptr [0x0083ED80]
    Push(c, 0x3E99999Au);  // 005B9DD6 push 0x3E99999A
    Push(c, 0x3E99999Au);  // 005B9DDB push 0x3E99999A
    Push(c, 0x3F19999Au);  // 005B9DE0 push 0x3F19999A
    c.ecx = c.esp + 0x14u;  // 005B9DE5 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005B9DE9 push ecx
    Push(c, c.esi);  // 005B9DEA push esi
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005B9DEB movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 005B9DF1 movss [esp+0x20], xmm1
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005B9DF7 movss [esp+0x24], xmm0
    CallAt(c, R32(0x9227A8u), 0x005B9E03);  // 005B9DFD call [0x009227A8]
    c.edx = c.esp + 0x34u;  // 005B9E03 lea edx, [esp+0x34]
    Push(c, c.esi);  // 005B9E07 push esi
    Push(c, c.edx);  // 005B9E08 push edx
    CallAt(c, R32(0x922B20u), 0x005B9E0F);  // 005B9E09 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005B9E0F mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005B9E11 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005B9E14 mov eax, [eax+0x08]
    Push(c, 0x3E99999Au);  // 005B9E17 push 0x3E99999A
    W32(c.esp + 0x28u, c.ecx);  // 005B9E1C mov [esp+0x28], ecx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 005B9E20 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ED78u));  // 005B9E26 addss xmm0, [0x0083ED78]
    Push(c, 0x3E99999Au);  // 005B9E2E push 0x3E99999A
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005B9E33 movss [esp+0x38], xmm0
    W32(c.esp + 0x30u, c.edx);  // 005B9E39 mov [esp+0x30], edx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 005B9E3D movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBC4u));  // 005B9E43 addss xmm0, [0x0083EBC4]
    Push(c, 0x3F19999Au);  // 005B9E4B push 0x3F19999A
    c.ecx = c.esp + 0x3Cu;  // 005B9E50 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005B9E54 push ecx
    W32(c.esp + 0x3Cu, c.eax);  // 005B9E55 mov [esp+0x3C], eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005B9E59 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 005B9E5F movss xmm0, dword ptr [esp+0x3C]
    Push(c, c.esi);  // 005B9E65 push esi
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005B9E66 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922794u), 0x005B9E72);  // 005B9E6C call [0x00922794]
    c.ecx = R32(c.esp + 0x5Cu);  // 005B9E72 mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x30u;  // 005B9E76 add esp, 0x30
    c.esi = Pop(c);  // 005B9E79 pop esi
    W32(c.fs_base, c.ecx);  // 005B9E7A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 005B9E81 add esp, 0x34
    return Ret(c);  // 005B9E84 ret
}

// LevelScript_gela_AnimHandles_gela_wounded (005BBA90): (key in ecx, out* in eax, value in edx) the gela_wounded anim handle table
void LevelScript_gela_AnimHandles_gela_wounded(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (c.ecx <= 0x4D9C5D07u) {  // 005BBA96 jnbe 0x005BBB98
        if (c.ecx != 0x4D9C5D07u) {  // 005BBA9C jz 0x005BBB7D
            if (c.ecx <= 0x314DB5C1u) {  // 005BBAA8 jnbe 0x005BBB33
                if (c.ecx != 0x314DB5C1u) {  // 005BBAAE jz 0x005BBB18
                    ua = c.ecx; ub = 0x38B194u;
                    c.ecx = c.ecx - 0x38B194u;  // 005BBAB0 sub ecx, 0x38B194
                    if (ua != ub) {  // 005BBAB6 jz 0x005BBAFD
                        ua = c.ecx; ub = 0x15167D1Du;
                        c.ecx = c.ecx - 0x15167D1Du;  // 005BBAB8 sub ecx, 0x15167D1D
                        if (ua != ub) {  // 005BBABE jz 0x005BBAE2
                            c.ecx = c.ecx - 1u;  // 005BBAC0 dec ecx
                            if (c.ecx != 0) goto loc_005BBC13;  // 005BBAC1 jnz 0x005BBC13
                            if (c.eax != 0) {  // 005BBAC9 jz 0x005BBAD9
                                c.ecx = R32(0x8C959Cu);  // 005BBACB mov ecx, [0x008C959C]
                                W32(c.eax, c.ecx);  // 005BBAD1 mov [eax], ecx
                                c.eax = R32(0x8C959Cu);  // 005BBAD3 mov eax, [0x008C959C]
                                return Ret(c);  // 005BBAD8 ret
                            }
                            W32(0x8C959Cu, c.edx);  // 005BBAD9 mov [0x008C959C], edx
                            c.eax = c.edx;  // 005BBADF mov eax, edx
                            return Ret(c);  // 005BBAE1 ret
                        }
                        if (c.eax != 0) {  // 005BBAE4 jz 0x005BBAF4
                            c.edx = R32(0x8C9590u);  // 005BBAE6 mov edx, [0x008C9590]
                            W32(c.eax, c.edx);  // 005BBAEC mov [eax], edx
                            c.eax = R32(0x8C9590u);  // 005BBAEE mov eax, [0x008C9590]
                            return Ret(c);  // 005BBAF3 ret
                        }
                        W32(0x8C9590u, c.edx);  // 005BBAF4 mov [0x008C9590], edx
                        c.eax = c.edx;  // 005BBAFA mov eax, edx
                        return Ret(c);  // 005BBAFC ret
                    }
                    if (c.eax != 0) {  // 005BBAFF jz 0x005BBB0F
                        c.ecx = R32(0x8C95D8u);  // 005BBB01 mov ecx, [0x008C95D8]
                        W32(c.eax, c.ecx);  // 005BBB07 mov [eax], ecx
                        c.eax = R32(0x8C95D8u);  // 005BBB09 mov eax, [0x008C95D8]
                        return Ret(c);  // 005BBB0E ret
                    }
                    W32(0x8C95D8u, c.edx);  // 005BBB0F mov [0x008C95D8], edx
                    c.eax = c.edx;  // 005BBB15 mov eax, edx
                    return Ret(c);  // 005BBB17 ret
                }
                if (c.eax != 0) {  // 005BBB1A jz 0x005BBB2A
                    c.edx = R32(0x8C956Cu);  // 005BBB1C mov edx, [0x008C956C]
                    W32(c.eax, c.edx);  // 005BBB22 mov [eax], edx
                    c.eax = R32(0x8C956Cu);  // 005BBB24 mov eax, [0x008C956C]
                    return Ret(c);  // 005BBB29 ret
                }
                W32(0x8C956Cu, c.edx);  // 005BBB2A mov [0x008C956C], edx
                c.eax = c.edx;  // 005BBB30 mov eax, edx
                return Ret(c);  // 005BBB32 ret
            }
            if (c.ecx != 0x3D4DB5C1u) {  // 005BBB39 jz 0x005BBB62
                if (c.ecx != 0x4D9C5D04u) goto loc_005BBC13;  // 005BBB41 jnz 0x005BBC13
                if (c.eax != 0) {  // 005BBB49 jz 0x005BBB59
                    c.ecx = R32(0x8C95C0u);  // 005BBB4B mov ecx, [0x008C95C0]
                    W32(c.eax, c.ecx);  // 005BBB51 mov [eax], ecx
                    c.eax = R32(0x8C95C0u);  // 005BBB53 mov eax, [0x008C95C0]
                    return Ret(c);  // 005BBB58 ret
                }
                W32(0x8C95C0u, c.edx);  // 005BBB59 mov [0x008C95C0], edx
                c.eax = c.edx;  // 005BBB5F mov eax, edx
                return Ret(c);  // 005BBB61 ret
            }
            if (c.eax != 0) {  // 005BBB64 jz 0x005BBB74
                c.edx = R32(0x8C9554u);  // 005BBB66 mov edx, [0x008C9554]
                W32(c.eax, c.edx);  // 005BBB6C mov [eax], edx
                c.eax = R32(0x8C9554u);  // 005BBB6E mov eax, [0x008C9554]
                return Ret(c);  // 005BBB73 ret
            }
            W32(0x8C9554u, c.edx);  // 005BBB74 mov [0x008C9554], edx
            c.eax = c.edx;  // 005BBB7A mov eax, edx
            return Ret(c);  // 005BBB7C ret
        }
        if (c.eax != 0) {  // 005BBB7F jz 0x005BBB8F
            c.ecx = R32(0x8C95CCu);  // 005BBB81 mov ecx, [0x008C95CC]
            W32(c.eax, c.ecx);  // 005BBB87 mov [eax], ecx
            c.eax = R32(0x8C95CCu);  // 005BBB89 mov eax, [0x008C95CC]
            return Ret(c);  // 005BBB8E ret
        }
        W32(0x8C95CCu, c.edx);  // 005BBB8F mov [0x008C95CC], edx
        c.eax = c.edx;  // 005BBB95 mov eax, edx
        return Ret(c);  // 005BBB97 ret
    }
    if (c.ecx <= 0xA251A010u) {  // 005BBB9E jnbe 0x005BBC03
        if (c.ecx != 0xA251A010u) {  // 005BBBA0 jz 0x005BBBE8
            if (c.ecx != 0x563B2CE0u) {  // 005BBBA8 jz 0x005BBBCD
                if (c.ecx != 0x80A8D7E4u) goto loc_005BBC13;  // 005BBBB0 jnz 0x005BBC13
                if (c.eax != 0) {  // 005BBBB4 jz 0x005BBBC4
                    c.edx = R32(0x8C9584u);  // 005BBBB6 mov edx, [0x008C9584]
                    W32(c.eax, c.edx);  // 005BBBBC mov [eax], edx
                    c.eax = R32(0x8C9584u);  // 005BBBBE mov eax, [0x008C9584]
                    return Ret(c);  // 005BBBC3 ret
                }
                W32(0x8C9584u, c.edx);  // 005BBBC4 mov [0x008C9584], edx
                c.eax = c.edx;  // 005BBBCA mov eax, edx
                return Ret(c);  // 005BBBCC ret
            }
            if (c.eax != 0) {  // 005BBBCF jz 0x005BBBDF
                c.ecx = R32(0x8C95A8u);  // 005BBBD1 mov ecx, [0x008C95A8]
                W32(c.eax, c.ecx);  // 005BBBD7 mov [eax], ecx
                c.eax = R32(0x8C95A8u);  // 005BBBD9 mov eax, [0x008C95A8]
                return Ret(c);  // 005BBBDE ret
            }
            W32(0x8C95A8u, c.edx);  // 005BBBDF mov [0x008C95A8], edx
            c.eax = c.edx;  // 005BBBE5 mov eax, edx
            return Ret(c);  // 005BBBE7 ret
        }
        if (c.eax != 0) {  // 005BBBEA jz 0x005BBBFA
            c.edx = R32(0x8C9578u);  // 005BBBEC mov edx, [0x008C9578]
            W32(c.eax, c.edx);  // 005BBBF2 mov [eax], edx
            c.eax = R32(0x8C9578u);  // 005BBBF4 mov eax, [0x008C9578]
            return Ret(c);  // 005BBBF9 ret
        }
        W32(0x8C9578u, c.edx);  // 005BBBFA mov [0x008C9578], edx
        c.eax = c.edx;  // 005BBC00 mov eax, edx
        return Ret(c);  // 005BBC02 ret
    }
    if (c.ecx == 0xA251A020u) goto loc_005BBC31;  // 005BBC09 jz 0x005BBC31
    if (c.ecx == 0xD7814950u) goto loc_005BBC16;  // 005BBC11 jz 0x005BBC16
loc_005BBC13:
    c.eax = 0u;  // 005BBC13 xor eax, eax
    return Ret(c);  // 005BBC15 ret
loc_005BBC16:
    if (c.eax != 0) {  // 005BBC18 jz 0x005BBC28
        c.ecx = R32(0x8C95B4u);  // 005BBC1A mov ecx, [0x008C95B4]
        W32(c.eax, c.ecx);  // 005BBC20 mov [eax], ecx
        c.eax = R32(0x8C95B4u);  // 005BBC22 mov eax, [0x008C95B4]
        return Ret(c);  // 005BBC27 ret
    }
    W32(0x8C95B4u, c.edx);  // 005BBC28 mov [0x008C95B4], edx
    c.eax = c.edx;  // 005BBC2E mov eax, edx
    return Ret(c);  // 005BBC30 ret
loc_005BBC31:
    if (c.eax != 0) {  // 005BBC33 jz 0x005BBC43
        c.edx = R32(0x8C9560u);  // 005BBC35 mov edx, [0x008C9560]
        W32(c.eax, c.edx);  // 005BBC3B mov [eax], edx
        c.eax = R32(0x8C9560u);  // 005BBC3D mov eax, [0x008C9560]
        return Ret(c);  // 005BBC42 ret
    }
    W32(0x8C9560u, c.edx);  // 005BBC43 mov [0x008C9560], edx
    c.eax = c.edx;  // 005BBC49 mov eax, edx
    return Ret(c);  // 005BBC4B ret
}

// LevelScript_gela_AnimHandles_gela_drone (005BBD10): (key in ecx, out* in eax, value in edx) the gela_drone anim handle table
void LevelScript_gela_AnimHandles_gela_drone(X86Context& c) {
    if (c.eax <= 0x9293F409u) {  // 005BBD15 jnbe 0x005BBEA8
        if (c.eax != 0x9293F409u) {  // 005BBD1B jz 0x005BBE8E
            if (c.eax <= 0x3821817Du) {  // 005BBD26 jnbe 0x005BBDFE
                if (c.eax != 0x3821817Du) {  // 005BBD2C jz 0x005BBDE3
                    if (c.eax <= 0x189124F2u) {  // 005BBD37 jnbe 0x005BBD9C
                        if (c.eax != 0x189124F2u) {  // 005BBD39 jz 0x005BBD82
                            if (c.eax != 0x38B194u) {  // 005BBD40 jz 0x005BBD67
                                if (c.eax != 0x12BE990Bu) goto loc_005BBFD1;  // 005BBD47 jnz 0x005BBFD1
                                if (c.ecx != 0) {  // 005BBD4F jz 0x005BBD5E
                                    c.eax = R32(0x8C96BCu);  // 005BBD51 mov eax, [0x008C96BC]
                                    W32(c.ecx, c.eax);  // 005BBD56 mov [ecx], eax
                                    c.eax = R32(0x8C96BCu);  // 005BBD58 mov eax, [0x008C96BC]
                                    return Ret(c);  // 005BBD5D ret
                                }
                                W32(0x8C96BCu, c.edx);  // 005BBD5E mov [0x008C96BC], edx
                                c.eax = c.edx;  // 005BBD64 mov eax, edx
                                return Ret(c);  // 005BBD66 ret
                            }
                            if (c.ecx != 0) {  // 005BBD69 jz 0x005BBD79
                                c.edx = R32(0x8C9704u);  // 005BBD6B mov edx, [0x008C9704]
                                W32(c.ecx, c.edx);  // 005BBD71 mov [ecx], edx
                                c.eax = R32(0x8C9704u);  // 005BBD73 mov eax, [0x008C9704]
                                return Ret(c);  // 005BBD78 ret
                            }
                            W32(0x8C9704u, c.edx);  // 005BBD79 mov [0x008C9704], edx
                            c.eax = c.edx;  // 005BBD7F mov eax, edx
                            return Ret(c);  // 005BBD81 ret
                        }
                        if (c.ecx != 0) {  // 005BBD84 jz 0x005BBD93
                            c.eax = R32(0x8C96A4u);  // 005BBD86 mov eax, [0x008C96A4]
                            W32(c.ecx, c.eax);  // 005BBD8B mov [ecx], eax
                            c.eax = R32(0x8C96A4u);  // 005BBD8D mov eax, [0x008C96A4]
                            return Ret(c);  // 005BBD92 ret
                        }
                        W32(0x8C96A4u, c.edx);  // 005BBD93 mov [0x008C96A4], edx
                        c.eax = c.edx;  // 005BBD99 mov eax, edx
                        return Ret(c);  // 005BBD9B ret
                    }
                    if (c.eax != 0x18D8ADC8u) {  // 005BBDA1 jz 0x005BBDC9
                        if (c.eax != 0x37F34A02u) goto loc_005BBFD1;  // 005BBDA8 jnz 0x005BBFD1
                        if (c.ecx != 0) {  // 005BBDB0 jz 0x005BBDC0
                            c.edx = R32(0x8C9680u);  // 005BBDB2 mov edx, [0x008C9680]
                            W32(c.ecx, c.edx);  // 005BBDB8 mov [ecx], edx
                            c.eax = R32(0x8C9680u);  // 005BBDBA mov eax, [0x008C9680]
                            return Ret(c);  // 005BBDBF ret
                        }
                        W32(0x8C9680u, c.edx);  // 005BBDC0 mov [0x008C9680], edx
                        c.eax = c.edx;  // 005BBDC6 mov eax, edx
                        return Ret(c);  // 005BBDC8 ret
                    }
                    if (c.ecx != 0) {  // 005BBDCB jz 0x005BBDDA
                        c.eax = R32(0x8C9620u);  // 005BBDCD mov eax, [0x008C9620]
                        W32(c.ecx, c.eax);  // 005BBDD2 mov [ecx], eax
                        c.eax = R32(0x8C9620u);  // 005BBDD4 mov eax, [0x008C9620]
                        return Ret(c);  // 005BBDD9 ret
                    }
                    W32(0x8C9620u, c.edx);  // 005BBDDA mov [0x008C9620], edx
                    c.eax = c.edx;  // 005BBDE0 mov eax, edx
                    return Ret(c);  // 005BBDE2 ret
                }
                if (c.ecx != 0) {  // 005BBDE5 jz 0x005BBDF5
                    c.edx = R32(0x8C968Cu);  // 005BBDE7 mov edx, [0x008C968C]
                    W32(c.ecx, c.edx);  // 005BBDED mov [ecx], edx
                    c.eax = R32(0x8C968Cu);  // 005BBDEF mov eax, [0x008C968C]
                    return Ret(c);  // 005BBDF4 ret
                }
                W32(0x8C968Cu, c.edx);  // 005BBDF5 mov [0x008C968C], edx
                c.eax = c.edx;  // 005BBDFB mov eax, edx
                return Ret(c);  // 005BBDFD ret
            }
            if (c.eax <= 0x89F1E110u) {  // 005BBE03 jnbe 0x005BBE68
                if (c.eax != 0x89F1E110u) {  // 005BBE05 jz 0x005BBE4E
                    if (c.eax != 0x7D7DA3DFu) {  // 005BBE0C jz 0x005BBE33
                        if (c.eax != 0x8146F9AFu) goto loc_005BBFD1;  // 005BBE13 jnz 0x005BBFD1
                        if (c.ecx != 0) {  // 005BBE1B jz 0x005BBE2A
                            c.eax = R32(0x8C96C8u);  // 005BBE1D mov eax, [0x008C96C8]
                            W32(c.ecx, c.eax);  // 005BBE22 mov [ecx], eax
                            c.eax = R32(0x8C96C8u);  // 005BBE24 mov eax, [0x008C96C8]
                            return Ret(c);  // 005BBE29 ret
                        }
                        W32(0x8C96C8u, c.edx);  // 005BBE2A mov [0x008C96C8], edx
                        c.eax = c.edx;  // 005BBE30 mov eax, edx
                        return Ret(c);  // 005BBE32 ret
                    }
                    if (c.ecx != 0) {  // 005BBE35 jz 0x005BBE45
                        c.edx = R32(0x8C962Cu);  // 005BBE37 mov edx, [0x008C962C]
                        W32(c.ecx, c.edx);  // 005BBE3D mov [ecx], edx
                        c.eax = R32(0x8C962Cu);  // 005BBE3F mov eax, [0x008C962C]
                        return Ret(c);  // 005BBE44 ret
                    }
                    W32(0x8C962Cu, c.edx);  // 005BBE45 mov [0x008C962C], edx
                    c.eax = c.edx;  // 005BBE4B mov eax, edx
                    return Ret(c);  // 005BBE4D ret
                }
                if (c.ecx != 0) {  // 005BBE50 jz 0x005BBE5F
                    c.eax = R32(0x8C96D4u);  // 005BBE52 mov eax, [0x008C96D4]
                    W32(c.ecx, c.eax);  // 005BBE57 mov [ecx], eax
                    c.eax = R32(0x8C96D4u);  // 005BBE59 mov eax, [0x008C96D4]
                    return Ret(c);  // 005BBE5E ret
                }
                W32(0x8C96D4u, c.edx);  // 005BBE5F mov [0x008C96D4], edx
                c.eax = c.edx;  // 005BBE65 mov eax, edx
                return Ret(c);  // 005BBE67 ret
            }
            if (c.eax != 0x919AF2E8u) goto loc_005BBFD1;  // 005BBE6D jnz 0x005BBFD1
            if (c.ecx != 0) {  // 005BBE75 jz 0x005BBE85
                c.edx = R32(0x8C96ECu);  // 005BBE77 mov edx, [0x008C96EC]
                W32(c.ecx, c.edx);  // 005BBE7D mov [ecx], edx
                c.eax = R32(0x8C96ECu);  // 005BBE7F mov eax, [0x008C96EC]
                return Ret(c);  // 005BBE84 ret
            }
            W32(0x8C96ECu, c.edx);  // 005BBE85 mov [0x008C96EC], edx
            c.eax = c.edx;  // 005BBE8B mov eax, edx
            return Ret(c);  // 005BBE8D ret
        }
        if (c.ecx != 0) {  // 005BBE90 jz 0x005BBE9F
            c.eax = R32(0x8C9638u);  // 005BBE92 mov eax, [0x008C9638]
            W32(c.ecx, c.eax);  // 005BBE97 mov [ecx], eax
            c.eax = R32(0x8C9638u);  // 005BBE99 mov eax, [0x008C9638]
            return Ret(c);  // 005BBE9E ret
        }
        W32(0x8C9638u, c.edx);  // 005BBE9F mov [0x008C9638], edx
        c.eax = c.edx;  // 005BBEA5 mov eax, edx
        return Ret(c);  // 005BBEA7 ret
    }
    if (c.eax <= 0xD0B88900u) {  // 005BBEAD jnbe 0x005BBF64
        if (c.eax != 0xD0B88900u) {  // 005BBEB3 jz 0x005BBF49
            if (c.eax <= 0xB258C6F9u) {  // 005BBEBE jnbe 0x005BBF24
                if (c.eax != 0xB258C6F9u) {  // 005BBEC0 jz 0x005BBF09
                    if (c.eax != 0x997D4288u) {  // 005BBEC7 jz 0x005BBEEF
                        if (c.eax != 0xA93D9EF3u) goto loc_005BBFD1;  // 005BBECE jnz 0x005BBFD1
                        if (c.ecx != 0) {  // 005BBED6 jz 0x005BBEE6
                            c.edx = R32(0x8C965Cu);  // 005BBED8 mov edx, [0x008C965C]
                            W32(c.ecx, c.edx);  // 005BBEDE mov [ecx], edx
                            c.eax = R32(0x8C965Cu);  // 005BBEE0 mov eax, [0x008C965C]
                            return Ret(c);  // 005BBEE5 ret
                        }
                        W32(0x8C965Cu, c.edx);  // 005BBEE6 mov [0x008C965C], edx
                        c.eax = c.edx;  // 005BBEEC mov eax, edx
                        return Ret(c);  // 005BBEEE ret
                    }
                    if (c.ecx != 0) {  // 005BBEF1 jz 0x005BBF00
                        c.eax = R32(0x8C96F8u);  // 005BBEF3 mov eax, [0x008C96F8]
                        W32(c.ecx, c.eax);  // 005BBEF8 mov [ecx], eax
                        c.eax = R32(0x8C96F8u);  // 005BBEFA mov eax, [0x008C96F8]
                        return Ret(c);  // 005BBEFF ret
                    }
                    W32(0x8C96F8u, c.edx);  // 005BBF00 mov [0x008C96F8], edx
                    c.eax = c.edx;  // 005BBF06 mov eax, edx
                    return Ret(c);  // 005BBF08 ret
                }
                if (c.ecx != 0) {  // 005BBF0B jz 0x005BBF1B
                    c.edx = R32(0x8C9668u);  // 005BBF0D mov edx, [0x008C9668]
                    W32(c.ecx, c.edx);  // 005BBF13 mov [ecx], edx
                    c.eax = R32(0x8C9668u);  // 005BBF15 mov eax, [0x008C9668]
                    return Ret(c);  // 005BBF1A ret
                }
                W32(0x8C9668u, c.edx);  // 005BBF1B mov [0x008C9668], edx
                c.eax = c.edx;  // 005BBF21 mov eax, edx
                return Ret(c);  // 005BBF23 ret
            }
            if (c.eax != 0xB57F62F1u) goto loc_005BBFD1;  // 005BBF29 jnz 0x005BBFD1
            if (c.ecx != 0) {  // 005BBF31 jz 0x005BBF40
                c.eax = R32(0x8C9674u);  // 005BBF33 mov eax, [0x008C9674]
                W32(c.ecx, c.eax);  // 005BBF38 mov [ecx], eax
                c.eax = R32(0x8C9674u);  // 005BBF3A mov eax, [0x008C9674]
                return Ret(c);  // 005BBF3F ret
            }
            W32(0x8C9674u, c.edx);  // 005BBF40 mov [0x008C9674], edx
            c.eax = c.edx;  // 005BBF46 mov eax, edx
            return Ret(c);  // 005BBF48 ret
        }
        if (c.ecx != 0) {  // 005BBF4B jz 0x005BBF5B
            c.edx = R32(0x8C96E0u);  // 005BBF4D mov edx, [0x008C96E0]
            W32(c.ecx, c.edx);  // 005BBF53 mov [ecx], edx
            c.eax = R32(0x8C96E0u);  // 005BBF55 mov eax, [0x008C96E0]
            return Ret(c);  // 005BBF5A ret
        }
        W32(0x8C96E0u, c.edx);  // 005BBF5B mov [0x008C96E0], edx
        c.eax = c.edx;  // 005BBF61 mov eax, edx
        return Ret(c);  // 005BBF63 ret
    }
    if (c.eax <= 0xF89AC4F7u) {  // 005BBF69 jnbe 0x005BBFCA
        if (c.eax != 0xF89AC4F7u) {  // 005BBF6B jz 0x005BBFB0
            if (c.eax != 0xF2951618u) {  // 005BBF72 jz 0x005BBF95
                if (c.eax != 0xF295161Bu) goto loc_005BBFD1;  // 005BBF79 jnz 0x005BBFD1
                if (c.ecx != 0) {  // 005BBF7D jz 0x005BBF8C
                    c.eax = R32(0x8C9644u);  // 005BBF7F mov eax, [0x008C9644]
                    W32(c.ecx, c.eax);  // 005BBF84 mov [ecx], eax
                    c.eax = R32(0x8C9644u);  // 005BBF86 mov eax, [0x008C9644]
                    return Ret(c);  // 005BBF8B ret
                }
                W32(0x8C9644u, c.edx);  // 005BBF8C mov [0x008C9644], edx
                c.eax = c.edx;  // 005BBF92 mov eax, edx
                return Ret(c);  // 005BBF94 ret
            }
            if (c.ecx != 0) {  // 005BBF97 jz 0x005BBFA7
                c.edx = R32(0x8C9650u);  // 005BBF99 mov edx, [0x008C9650]
                W32(c.ecx, c.edx);  // 005BBF9F mov [ecx], edx
                c.eax = R32(0x8C9650u);  // 005BBFA1 mov eax, [0x008C9650]
                return Ret(c);  // 005BBFA6 ret
            }
            W32(0x8C9650u, c.edx);  // 005BBFA7 mov [0x008C9650], edx
            c.eax = c.edx;  // 005BBFAD mov eax, edx
            return Ret(c);  // 005BBFAF ret
        }
        if (c.ecx != 0) {  // 005BBFB2 jz 0x005BBFC1
            c.eax = R32(0x8C96B0u);  // 005BBFB4 mov eax, [0x008C96B0]
            W32(c.ecx, c.eax);  // 005BBFB9 mov [ecx], eax
            c.eax = R32(0x8C96B0u);  // 005BBFBB mov eax, [0x008C96B0]
            return Ret(c);  // 005BBFC0 ret
        }
        W32(0x8C96B0u, c.edx);  // 005BBFC1 mov [0x008C96B0], edx
        c.eax = c.edx;  // 005BBFC7 mov eax, edx
        return Ret(c);  // 005BBFC9 ret
    }
    if (c.eax == 0xF89DD448u) goto loc_005BBFD4;  // 005BBFCF jz 0x005BBFD4
loc_005BBFD1:
    c.eax = 0u;  // 005BBFD1 xor eax, eax
    return Ret(c);  // 005BBFD3 ret
loc_005BBFD4:
    if (c.ecx != 0) {  // 005BBFD6 jz 0x005BBFE6
        c.edx = R32(0x8C9698u);  // 005BBFD8 mov edx, [0x008C9698]
        W32(c.ecx, c.edx);  // 005BBFDE mov [ecx], edx
        c.eax = R32(0x8C9698u);  // 005BBFE0 mov eax, [0x008C9698]
        return Ret(c);  // 005BBFE5 ret
    }
    W32(0x8C9698u, c.edx);  // 005BBFE6 mov [0x008C9698], edx
    c.eax = c.edx;  // 005BBFEC mov eax, edx
    return Ret(c);  // 005BBFEE ret
}

// LevelScript_gela_AnimHandle_GetSet (005BC6C0): (key, name, ...) the gela anim handle lookup: the dispatcher first, then the anim table picked by key; calls Scr_Dispatch18B090, LevelScript_gela_AnimHandles_gela_event9_walk, LevelScript_gela_AnimHandles_generic_human, LevelScript_gela_AnimHandles_gela_wounded, LevelScript_gela_AnimHandles_gela_dukw_prop, LevelScript_gela_AnimHandles_gela_drone, LevelScript_gela_AnimHandles_gela_dukw
void LevelScript_gela_AnimHandle_GetSet(X86Context& c) {
    Push(c, c.ebx);  // 005BC6C0 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 005BC6C1 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 005BC6C5 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 005BC6C6 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 005BC6CA push esi
    c.esi = R32(c.esp + 0x1Cu);  // 005BC6CB mov esi, [esp+0x1C]
    Push(c, c.edi);  // 005BC6CF push edi
    c.edi = R32(c.esp + 0x1Cu);  // 005BC6D0 mov edi, [esp+0x1C]
    Push(c, c.esi);  // 005BC6D4 push esi
    Push(c, c.edi);  // 005BC6D5 push edi
    Push(c, c.ebx);  // 005BC6D6 push ebx
    Push(c, c.ebp);  // 005BC6D7 push ebp
    CallAt(c, 0x00124AB0, 0x005BC6DD);  // 005BC6D8 call 0x00124AB0
    c.esp = c.esp + 0x10u;  // 005BC6DD add esp, 0x10
    if (c.eax != 0) {  // 005BC6E2 jz 0x005BC6EE
        c.edi = Pop(c);  // 005BC6E4 pop edi
        c.esi = Pop(c);  // 005BC6E5 pop esi
        c.ebp = Pop(c);  // 005BC6E6 pop ebp
        c.eax = 0x1u;  // 005BC6E7 mov eax, 0x01
        c.ebx = Pop(c);  // 005BC6EC pop ebx
        return Ret(c);  // 005BC6ED ret
    }
    if (c.ebp <= 0x4C4642EAu) {  // 005BC6F4 jnbe 0x005BC74C
        if (c.ebp != 0x4C4642EAu) {  // 005BC6F6 jz 0x005BC73D
            if (c.ebp != 0x2B7F7F21u) {  // 005BC6FE jz 0x005BC72E
                if (c.ebp != 0x3B8FE918u) {  // 005BC706 jz 0x005BC71F
                    if (c.ebp != 0x49D38E18u) goto loc_005BC75C;  // 005BC70E jnz 0x005BC75C
                    c.eax = c.edi;  // 005BC710 mov eax, edi
                    c.edi = Pop(c);  // 005BC712 pop edi
                    c.edx = c.esi;  // 005BC713 mov edx, esi
                    c.esi = Pop(c);  // 005BC715 pop esi
                    c.ebp = Pop(c);  // 005BC716 pop ebp
                    c.ecx = c.ebx;  // 005BC717 mov ecx, ebx
                    c.ebx = Pop(c);  // 005BC719 pop ebx
                    return Jump(c, 0x005BBFF0);  // 005BC71A jmp 0x005BBFF0
                }
                c.ecx = c.edi;  // 005BC71F mov ecx, edi
                c.edi = Pop(c);  // 005BC721 pop edi
                c.edx = c.esi;  // 005BC722 mov edx, esi
                c.esi = Pop(c);  // 005BC724 pop esi
                c.ebp = Pop(c);  // 005BC725 pop ebp
                c.eax = c.ebx;  // 005BC726 mov eax, ebx
                c.ebx = Pop(c);  // 005BC728 pop ebx
                return Jump(c, 0x005BC0B0);  // 005BC729 jmp 0x005BC0B0
            }
            c.eax = c.edi;  // 005BC72E mov eax, edi
            c.edi = Pop(c);  // 005BC730 pop edi
            c.edx = c.esi;  // 005BC731 mov edx, esi
            c.esi = Pop(c);  // 005BC733 pop esi
            c.ebp = Pop(c);  // 005BC734 pop ebp
            c.ecx = c.ebx;  // 005BC735 mov ecx, ebx
            c.ebx = Pop(c);  // 005BC737 pop ebx
            return Jump(c, 0x005BBA90);  // 005BC738 jmp 0x005BBA90
        }
        c.eax = c.edi;  // 005BC73D mov eax, edi
        c.edi = Pop(c);  // 005BC73F pop edi
        c.edx = c.esi;  // 005BC740 mov edx, esi
        c.esi = Pop(c);  // 005BC742 pop esi
        c.ebp = Pop(c);  // 005BC743 pop ebp
        c.ecx = c.ebx;  // 005BC744 mov ecx, ebx
        c.ebx = Pop(c);  // 005BC746 pop ebx
        return Jump(c, 0x005BBC50);  // 005BC747 jmp 0x005BBC50
    }
    if (c.ebp == 0xC7C3BD24u) goto loc_005BC772;  // 005BC752 jz 0x005BC772
    if (c.ebp == 0xF87437DDu) goto loc_005BC763;  // 005BC75A jz 0x005BC763
loc_005BC75C:
    c.edi = Pop(c);  // 005BC75C pop edi
    c.esi = Pop(c);  // 005BC75D pop esi
    c.ebp = Pop(c);  // 005BC75E pop ebp
    c.eax = 0u;  // 005BC75F xor eax, eax
    c.ebx = Pop(c);  // 005BC761 pop ebx
    return Ret(c);  // 005BC762 ret
loc_005BC763:
    c.ecx = c.edi;  // 005BC763 mov ecx, edi
    c.edi = Pop(c);  // 005BC765 pop edi
    c.edx = c.esi;  // 005BC766 mov edx, esi
    c.esi = Pop(c);  // 005BC768 pop esi
    c.ebp = Pop(c);  // 005BC769 pop ebp
    c.eax = c.ebx;  // 005BC76A mov eax, ebx
    c.ebx = Pop(c);  // 005BC76C pop ebx
    return Jump(c, 0x005BBD10);  // 005BC76D jmp 0x005BBD10
loc_005BC772:
    c.eax = c.edi;  // 005BC772 mov eax, edi
    c.edi = Pop(c);  // 005BC774 pop edi
    c.edx = c.esi;  // 005BC775 mov edx, esi
    c.esi = Pop(c);  // 005BC777 pop esi
    c.ebp = Pop(c);  // 005BC778 pop ebp
    c.ecx = c.ebx;  // 005BC779 mov ecx, ebx
    c.ebx = Pop(c);  // 005BC77B pop ebx
    return Jump(c, 0x005BC640);  // 005BC77C jmp 0x005BC640
}

// LevelScript_gela_AnimHandle_GetSet_Lookup (005BC7B0): a piece of LevelScript_gela_AnimHandle_GetSet (+0xF0); unless BroScr_AnimHandle_Lookup finds it, the anim table picked by key asked for the name; calls BroScr_AnimHandle_Lookup, LevelScript_gela_AnimHandles_gela_event9_walk, LevelScript_gela_AnimHandles_generic_human, LevelScript_gela_AnimHandles_gela_wounded, LevelScript_gela_AnimHandles_gela_dukw_prop, LevelScript_gela_AnimHandles_gela_drone, LevelScript_gela_AnimHandles_gela_dukw
void LevelScript_gela_AnimHandle_GetSet_Lookup(X86Context& c) {
    Push(c, c.ecx);  // 005BC7B0 push ecx
    Push(c, c.esi);  // 005BC7B1 push esi
    c.esi = R32(c.esp + 0xCu);  // 005BC7B2 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 005BC7B6 push edi
    c.edi = R32(c.esp + 0x14u);  // 005BC7B7 mov edi, [esp+0x14]
    Push(c, c.edi);  // 005BC7BB push edi
    Push(c, c.esi);  // 005BC7BC push esi
    CallAt(c, 0x00124BE0, 0x005BC7C2);  // 005BC7BD call 0x00124BE0
    c.esp = c.esp + 0x8u;  // 005BC7C2 add esp, 0x08
    if (c.eax != 0) goto loc_005BC867;  // 005BC7C7 jnz 0x005BC867
    if (c.esi <= 0x4C4642EAu) {  // 005BC7D3 jnbe 0x005BC833
        if (c.esi != 0x4C4642EAu) {  // 005BC7D5 jz 0x005BC822
            if (c.esi != 0x2B7F7F21u) {  // 005BC7DD jz 0x005BC811
                if (c.esi != 0x3B8FE918u) {  // 005BC7E5 jz 0x005BC800
                    if (c.esi != 0x49D38E18u) goto loc_005BC843;  // 005BC7ED jnz 0x005BC843
                    c.edx = 0u;  // 005BC7EF xor edx, edx
                    c.eax = c.esp + 0x8u;  // 005BC7F1 lea eax, [esp+0x08]
                    c.ecx = c.edi;  // 005BC7F5 mov ecx, edi
                    CallAt(c, 0x005BBFF0, 0x005BC7FC);  // 005BC7F7 call 0x005BBFF0
                    c.edi = Pop(c);  // 005BC7FC pop edi
                    c.esi = Pop(c);  // 005BC7FD pop esi
                    c.ecx = Pop(c);  // 005BC7FE pop ecx
                    return Ret(c);  // 005BC7FF ret
                }
                c.edx = 0u;  // 005BC800 xor edx, edx
                c.ecx = c.esp + 0x8u;  // 005BC802 lea ecx, [esp+0x08]
                c.eax = c.edi;  // 005BC806 mov eax, edi
                CallAt(c, 0x005BC0B0, 0x005BC80D);  // 005BC808 call 0x005BC0B0
                c.edi = Pop(c);  // 005BC80D pop edi
                c.esi = Pop(c);  // 005BC80E pop esi
                c.ecx = Pop(c);  // 005BC80F pop ecx
                return Ret(c);  // 005BC810 ret
            }
            c.edx = 0u;  // 005BC811 xor edx, edx
            c.eax = c.esp + 0x8u;  // 005BC813 lea eax, [esp+0x08]
            c.ecx = c.edi;  // 005BC817 mov ecx, edi
            CallAt(c, 0x005BBA90, 0x005BC81E);  // 005BC819 call 0x005BBA90
            c.edi = Pop(c);  // 005BC81E pop edi
            c.esi = Pop(c);  // 005BC81F pop esi
            c.ecx = Pop(c);  // 005BC820 pop ecx
            return Ret(c);  // 005BC821 ret
        }
        c.edx = 0u;  // 005BC822 xor edx, edx
        c.eax = c.esp + 0x8u;  // 005BC824 lea eax, [esp+0x08]
        c.ecx = c.edi;  // 005BC828 mov ecx, edi
        CallAt(c, 0x005BBC50, 0x005BC82F);  // 005BC82A call 0x005BBC50
        c.edi = Pop(c);  // 005BC82F pop edi
        c.esi = Pop(c);  // 005BC830 pop esi
        c.ecx = Pop(c);  // 005BC831 pop ecx
        return Ret(c);  // 005BC832 ret
    }
    if (c.esi == 0xC7C3BD24u) goto loc_005BC85A;  // 005BC839 jz 0x005BC85A
    if (c.esi == 0xF87437DDu) goto loc_005BC849;  // 005BC841 jz 0x005BC849
loc_005BC843:
    c.edi = Pop(c);  // 005BC843 pop edi
    c.eax = 0u;  // 005BC844 xor eax, eax
    c.esi = Pop(c);  // 005BC846 pop esi
    c.ecx = Pop(c);  // 005BC847 pop ecx
    return Ret(c);  // 005BC848 ret
loc_005BC849:
    c.edx = 0u;  // 005BC849 xor edx, edx
    c.ecx = c.esp + 0x8u;  // 005BC84B lea ecx, [esp+0x08]
    c.eax = c.edi;  // 005BC84F mov eax, edi
    CallAt(c, 0x005BBD10, 0x005BC856);  // 005BC851 call 0x005BBD10
    c.edi = Pop(c);  // 005BC856 pop edi
    c.esi = Pop(c);  // 005BC857 pop esi
    c.ecx = Pop(c);  // 005BC858 pop ecx
    return Ret(c);  // 005BC859 ret
loc_005BC85A:
    c.edx = 0u;  // 005BC85A xor edx, edx
    c.eax = c.esp + 0x8u;  // 005BC85C lea eax, [esp+0x08]
    c.ecx = c.edi;  // 005BC860 mov ecx, edi
    CallAt(c, 0x005BC640, 0x005BC867);  // 005BC862 call 0x005BC640
loc_005BC867:
    c.edi = Pop(c);  // 005BC867 pop edi
    c.esi = Pop(c);  // 005BC868 pop esi
    c.ecx = Pop(c);  // 005BC869 pop ecx
    return Ret(c);  // 005BC86A ret
}

// BroLvl_gela_AnimSetNames (005BC870): the names of the gela anim sets; the texts flak88, flakvierling, flakvierling_base, gela_drone, gela_dukw, gela_dukw_prop, gela_event9_walk, gela_wounded, generic_human, mg42, panzerIV, stuka, tankdeadguys, treeburst, willyjeep; the script interface's 0x922160
void BroLvl_gela_AnimSetNames(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x3Cu;  // 005BC870 sub esp, 0x3C
    c.eax = R32(c.esp + 0x40u);  // 005BC873 mov eax, [esp+0x40]
    ua = c.eax; ub = 0xFu;
    W32(c.esp, 0x7F49D4u);  // 005BC87A mov dword ptr [esp], 0x7F49D4
    W32(c.esp + 0x4u, 0x7F49C4u);  // 005BC881 mov dword ptr [esp+0x04], 0x7F49C4
    W32(c.esp + 0x8u, 0x7F49B0u);  // 005BC889 mov dword ptr [esp+0x08], 0x7F49B0
    W32(c.esp + 0xCu, 0x808BA8u);  // 005BC891 mov dword ptr [esp+0x0C], 0x808BA8
    W32(c.esp + 0x10u, 0x808B9Cu);  // 005BC899 mov dword ptr [esp+0x10], 0x808B9C
    W32(c.esp + 0x14u, 0x808B8Cu);  // 005BC8A1 mov dword ptr [esp+0x14], 0x808B8C
    W32(c.esp + 0x18u, 0x808B78u);  // 005BC8A9 mov dword ptr [esp+0x18], 0x808B78
    W32(c.esp + 0x1Cu, 0x808B68u);  // 005BC8B1 mov dword ptr [esp+0x1C], 0x808B68
    W32(c.esp + 0x20u, 0x83A894u);  // 005BC8B9 mov dword ptr [esp+0x20], 0x83A894
    W32(c.esp + 0x24u, 0x7F49A8u);  // 005BC8C1 mov dword ptr [esp+0x24], 0x7F49A8
    W32(c.esp + 0x28u, 0x7F499Cu);  // 005BC8C9 mov dword ptr [esp+0x28], 0x7F499C
    W32(c.esp + 0x2Cu, 0x7F4970u);  // 005BC8D1 mov dword ptr [esp+0x2C], 0x7F4970
    W32(c.esp + 0x30u, 0x7F4960u);  // 005BC8D9 mov dword ptr [esp+0x30], 0x7F4960
    W32(c.esp + 0x34u, 0x7F4954u);  // 005BC8E1 mov dword ptr [esp+0x34], 0x7F4954
    W32(c.esp + 0x38u, 0x7F4948u);  // 005BC8E9 mov dword ptr [esp+0x38], 0x7F4948
    if (int32_t(ua) < int32_t(ub)) {  // 005BC8F1 jnl 0x005BC913
        c.ecx = R32(c.esp + 0x48u);  // 005BC8F3 mov ecx, [esp+0x48]
        c.edx = R32(c.esp + c.eax * 4);  // 005BC8F7 mov edx, [esp+eax*4]
        c.eax = R32(c.esp + 0x44u);  // 005BC8FA mov eax, [esp+0x44]
        Push(c, c.ecx);  // 005BC8FE push ecx
        Push(c, c.edx);  // 005BC8FF push edx
        Push(c, c.eax);  // 005BC900 push eax
        CallAt(c, R32(0x922160u), 0x005BC907);  // 005BC901 call [0x00922160]
        c.esp = c.esp + 0xCu;  // 005BC907 add esp, 0x0C
        SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 005BC90C setnz al
        c.esp = c.esp + 0x3Cu;  // 005BC90F add esp, 0x3C
        return Ret(c);  // 005BC912 ret
    }
    SetLow8(c.eax, 0u);  // 005BC913 xor al, al
    c.esp = c.esp + 0x3Cu;  // 005BC915 add esp, 0x3C
    return Ret(c);  // 005BC918 ret
}

// BroLvl_gela_SetFriendlyChain (005BD570): calls ScriptString_Copy, BroScr_GetFriendlyChainNode, BroScr_GetFriendlyChainTriggers, ScriptString_Release; the script interface's 0x922618; an SEH frame
void BroLvl_gela_SetFriendlyChain(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BD570 push 0xFFFFFFFF
    Push(c, 0x34EE55u);  // 005BD572 push 0x34EE55
    c.eax = R32(c.fs_base);  // 005BD577 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BD57D push eax
    W32(c.fs_base, c.esp);  // 005BD57E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005BD585 sub esp, 0x08
    Push(c, c.ecx);  // 005BD588 push ecx
    c.eax = c.esp + 0x1Cu;  // 005BD589 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 005BD58D mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005BD58F mov [esp+0x04], esp
    Push(c, c.eax);  // 005BD593 push eax
    W32(c.esp + 0x18u, 0x0u);  // 005BD594 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x005BD5A1);  // 005BD59C call 0x0011D5E0
    c.ecx = c.esp + 0x4u;  // 005BD5A1 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 005BD5A5 push ecx
    CallAt(c, 0x001AA3B0, 0x005BD5AB);  // 005BD5A6 call 0x001AA3B0
    c.edx = R32(0x921EBCu);  // 005BD5AB mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005BD5B1 mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x8u;  // 005BD5B7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005BD5BB push ecx
    Push(c, c.eax);  // 005BD5BC push eax
    CallAt(c, R32(0x922618u), 0x005BD5C3);  // 005BD5BD call [0x00922618]
    c.esp = c.esp + 0xCu;  // 005BD5C3 add esp, 0x0C
    c.edx = c.esp + 0x1Cu;  // 005BD5C6 lea edx, [esp+0x1C]
    c.ecx = c.esp;  // 005BD5CA mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005BD5CC mov [esp+0x08], esp
    Push(c, c.edx);  // 005BD5D0 push edx
    CallAt(c, 0x0011D5E0, 0x005BD5D6);  // 005BD5D1 call 0x0011D5E0
    CallAt(c, 0x001A7A00, 0x005BD5DB);  // 005BD5D6 call 0x001A7A00
    c.esp = c.esp + 0x4u;  // 005BD5DB add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 005BD5DE lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005BD5E2 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BD5EF);  // 005BD5EA call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 005BD5EF mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 005BD5F3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 005BD5FA add esp, 0x14
    return Ret(c);  // 005BD5FD ret
}

// BroLvl_gela_CallE30Setters (005BDC00): the script interface's 0x922E30 to 0x922E58 called in a fixed order with constant arguments; the script interface's 0x922E30, 0x922E34, 0x922E3C, 0x922E38, 0x922E40, 0x922E44, 0x922E48, 0x922E4C, 0x922E50, 0x922E54, 0x922E58
void BroLvl_gela_CallE30Setters(X86Context& c) {
    Push(c, 0xC3C80000u);  // 005BDC00 push 0xC3C80000
    Push(c, 0x0u);  // 005BDC05 push 0x00
    CallAt(c, R32(0x922E30u), 0x005BDC0D);  // 005BDC07 call [0x00922E30]
    Push(c, 0x3EB33333u);  // 005BDC0D push 0x3EB33333
    Push(c, 0x3ECCCCCDu);  // 005BDC12 push 0x3ECCCCCD
    Push(c, 0x0u);  // 005BDC17 push 0x00
    CallAt(c, R32(0x922E34u), 0x005BDC1F);  // 005BDC19 call [0x00922E34]
    Push(c, 0x3CF5C28Fu);  // 005BDC1F push 0x3CF5C28F
    Push(c, 0xBC75C28Fu);  // 005BDC24 push 0xBC75C28F
    Push(c, 0x0u);  // 005BDC29 push 0x00
    Push(c, 0x0u);  // 005BDC2B push 0x00
    CallAt(c, R32(0x922E3Cu), 0x005BDC33);  // 005BDC2D call [0x00922E3C]
    Push(c, 0x44480000u);  // 005BDC33 push 0x44480000
    Push(c, 0x44480000u);  // 005BDC38 push 0x44480000
    Push(c, 0x0u);  // 005BDC3D push 0x00
    Push(c, 0x0u);  // 005BDC3F push 0x00
    CallAt(c, R32(0x922E38u), 0x005BDC47);  // 005BDC41 call [0x00922E38]
    Push(c, 0x3D23D70Au);  // 005BDC47 push 0x3D23D70A
    Push(c, 0xBC75C28Fu);  // 005BDC4C push 0xBC75C28F
    Push(c, 0x1u);  // 005BDC51 push 0x01
    Push(c, 0x0u);  // 005BDC53 push 0x00
    CallAt(c, R32(0x922E3Cu), 0x005BDC5B);  // 005BDC55 call [0x00922E3C]
    c.esp = c.esp + 0x44u;  // 005BDC5B add esp, 0x44
    Push(c, 0x43E10000u);  // 005BDC5E push 0x43E10000
    Push(c, 0x43E10000u);  // 005BDC63 push 0x43E10000
    Push(c, 0x1u);  // 005BDC68 push 0x01
    Push(c, 0x0u);  // 005BDC6A push 0x00
    CallAt(c, R32(0x922E38u), 0x005BDC72);  // 005BDC6C call [0x00922E38]
    Push(c, 0x3D3851ECu);  // 005BDC72 push 0x3D3851EC
    Push(c, 0x0u);  // 005BDC77 push 0x00
    Push(c, 0x2u);  // 005BDC79 push 0x02
    Push(c, 0x0u);  // 005BDC7B push 0x00
    CallAt(c, R32(0x922E3Cu), 0x005BDC83);  // 005BDC7D call [0x00922E3C]
    Push(c, 0x44A28000u);  // 005BDC83 push 0x44A28000
    Push(c, 0x44A28000u);  // 005BDC88 push 0x44A28000
    Push(c, 0x2u);  // 005BDC8D push 0x02
    Push(c, 0x0u);  // 005BDC8F push 0x00
    CallAt(c, R32(0x922E38u), 0x005BDC97);  // 005BDC91 call [0x00922E38]
    Push(c, 0xC644E000u);  // 005BDC97 push 0xC644E000
    Push(c, 0xC541C000u);  // 005BDC9C push 0xC541C000
    Push(c, 0x0u);  // 005BDCA1 push 0x00
    Push(c, 0x0u);  // 005BDCA3 push 0x00
    CallAt(c, R32(0x922E40u), 0x005BDCAB);  // 005BDCA5 call [0x00922E40]
    c.esp = c.esp + 0x40u;  // 005BDCAB add esp, 0x40
    Push(c, 0x0u);  // 005BDCAE push 0x00
    Push(c, 0x0u);  // 005BDCB0 push 0x00
    Push(c, 0x0u);  // 005BDCB2 push 0x00
    CallAt(c, R32(0x922E44u), 0x005BDCBA);  // 005BDCB4 call [0x00922E44]
    Push(c, 0x45A0F000u);  // 005BDCBA push 0x45A0F000
    Push(c, 0x0u);  // 005BDCBF push 0x00
    Push(c, 0x0u);  // 005BDCC1 push 0x00
    CallAt(c, R32(0x922E48u), 0x005BDCC9);  // 005BDCC3 call [0x00922E48]
    Push(c, 0x459C4000u);  // 005BDCC9 push 0x459C4000
    Push(c, 0x0u);  // 005BDCCE push 0x00
    Push(c, 0x0u);  // 005BDCD0 push 0x00
    CallAt(c, R32(0x922E4Cu), 0x005BDCD8);  // 005BDCD2 call [0x00922E4C]
    Push(c, 0x41C80000u);  // 005BDCD8 push 0x41C80000
    Push(c, 0x0u);  // 005BDCDD push 0x00
    Push(c, 0x0u);  // 005BDCDF push 0x00
    CallAt(c, R32(0x922E50u), 0x005BDCE7);  // 005BDCE1 call [0x00922E50]
    Push(c, 0x0u);  // 005BDCE7 push 0x00
    Push(c, 0x0u);  // 005BDCE9 push 0x00
    Push(c, 0x0u);  // 005BDCEB push 0x00
    CallAt(c, R32(0x922E54u), 0x005BDCF3);  // 005BDCED call [0x00922E54]
    Push(c, 0x3D4CCCCDu);  // 005BDCF3 push 0x3D4CCCCD
    Push(c, 0x0u);  // 005BDCF8 push 0x00
    Push(c, 0x0u);  // 005BDCFA push 0x00
    CallAt(c, R32(0x922E58u), 0x005BDD02);  // 005BDCFC call [0x00922E58]
    c.esp = c.esp + 0x48u;  // 005BDD02 add esp, 0x48
    Push(c, 0xC66A6000u);  // 005BDD05 push 0xC66A6000
    Push(c, 0xC6802000u);  // 005BDD0A push 0xC6802000
    Push(c, 0x1u);  // 005BDD0F push 0x01
    Push(c, 0x0u);  // 005BDD11 push 0x00
    CallAt(c, R32(0x922E40u), 0x005BDD19);  // 005BDD13 call [0x00922E40]
    Push(c, 0x42340000u);  // 005BDD19 push 0x42340000
    Push(c, 0x1u);  // 005BDD1E push 0x01
    Push(c, 0x0u);  // 005BDD20 push 0x00
    CallAt(c, R32(0x922E44u), 0x005BDD28);  // 005BDD22 call [0x00922E44]
    Push(c, 0x469C4000u);  // 005BDD28 push 0x469C4000
    Push(c, 0x1u);  // 005BDD2D push 0x01
    Push(c, 0x0u);  // 005BDD2F push 0x00
    CallAt(c, R32(0x922E48u), 0x005BDD37);  // 005BDD31 call [0x00922E48]
    Push(c, 0x451C4000u);  // 005BDD37 push 0x451C4000
    Push(c, 0x1u);  // 005BDD3C push 0x01
    Push(c, 0x0u);  // 005BDD3E push 0x00
    CallAt(c, R32(0x922E4Cu), 0x005BDD46);  // 005BDD40 call [0x00922E4C]
    Push(c, 0x41200000u);  // 005BDD46 push 0x41200000
    Push(c, 0x1u);  // 005BDD4B push 0x01
    Push(c, 0x0u);  // 005BDD4D push 0x00
    CallAt(c, R32(0x922E50u), 0x005BDD55);  // 005BDD4F call [0x00922E50]
    c.esp = c.esp + 0x40u;  // 005BDD55 add esp, 0x40
    Push(c, 0x0u);  // 005BDD58 push 0x00
    Push(c, 0x1u);  // 005BDD5A push 0x01
    Push(c, 0x0u);  // 005BDD5C push 0x00
    CallAt(c, R32(0x922E54u), 0x005BDD64);  // 005BDD5E call [0x00922E54]
    Push(c, 0x3DCCCCCDu);  // 005BDD64 push 0x3DCCCCCD
    Push(c, 0x1u);  // 005BDD69 push 0x01
    Push(c, 0x0u);  // 005BDD6B push 0x00
    CallAt(c, R32(0x922E58u), 0x005BDD73);  // 005BDD6D call [0x00922E58]
    Push(c, 0x0u);  // 005BDD73 push 0x00
    Push(c, 0x2u);  // 005BDD75 push 0x02
    Push(c, 0x0u);  // 005BDD77 push 0x00
    CallAt(c, R32(0x922E50u), 0x005BDD7F);  // 005BDD79 call [0x00922E50]
    Push(c, 0x0u);  // 005BDD7F push 0x00
    Push(c, 0x3u);  // 005BDD81 push 0x03
    Push(c, 0x0u);  // 005BDD83 push 0x00
    CallAt(c, R32(0x922E50u), 0x005BDD8B);  // 005BDD85 call [0x00922E50]
    c.esp = c.esp + 0x30u;  // 005BDD8B add esp, 0x30
    return Ret(c);  // 005BDD8E ret
}

// BroLvl_gela_BazookaPickup (005BF290): the texts ent_event02_wpn_bazooka, w_usROKT_WORLD_glow, gela_Weapons; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x9221C4, 0x922494, 0x922548, 0x922564; an SEH frame
void BroLvl_gela_BazookaPickup(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BF290 push 0xFFFFFFFF
    Push(c, 0x34F109u);  // 005BF292 push 0x34F109
    c.eax = R32(c.fs_base);  // 005BF297 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BF29D push eax
    W32(c.fs_base, c.esp);  // 005BF29E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005BF2A5 sub esp, 0x0C
    Push(c, c.esi);  // 005BF2A8 push esi
    Push(c, 0x808E80u);  // 005BF2A9 push 0x808E80
    c.ecx = c.esp + 0x8u;  // 005BF2AE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005BF2B7);  // 005BF2B2 call 0x0011EB50
    Push(c, 0x0u);  // 005BF2B7 push 0x00
    Push(c, 0x0u);  // 005BF2B9 push 0x00
    Push(c, 0x0u);  // 005BF2BB push 0x00
    c.eax = c.esp + 0x10u;  // 005BF2BD lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 005BF2C1 push 0xD786B4C
    Push(c, c.eax);  // 005BF2C6 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 005BF2C7 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x005BF2D5);  // 005BF2CF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005BF2D5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005BF2D8 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005BF2DC mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005BF2DE mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BF2EB);  // 005BF2E6 call 0x0011D640
    Push(c, 0x808E6Cu);  // 005BF2EB push 0x808E6C
    c.ecx = c.esp + 0xCu;  // 005BF2F0 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005BF2F9);  // 005BF2F4 call 0x0011EB50
    Push(c, 0x808E5Cu);  // 005BF2F9 push 0x808E5C
    c.ecx = c.esp + 0x10u;  // 005BF2FE lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, 0x1u);  // 005BF302 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011EB50, 0x005BF30F);  // 005BF30A call 0x0011EB50
    Push(c, c.eax);  // 005BF30F push eax
    W8(c.esp + 0x1Cu, uint8_t(0x2u));  // 005BF310 mov byte ptr [esp+0x1C], 0x02
    CallAt(c, R32(0x922494u), 0x005BF31B);  // 005BF315 call [0x00922494]
    Push(c, c.eax);  // 005BF31B push eax
    c.ecx = c.esp + 0x10u;  // 005BF31C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005BF320 push ecx
    Push(c, c.esi);  // 005BF321 push esi
    CallAt(c, R32(0x922548u), 0x005BF328);  // 005BF322 call [0x00922548]
    c.esp = c.esp + 0x10u;  // 005BF328 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005BF32B lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 005BF32F mov byte ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D640, 0x005BF339);  // 005BF334 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 005BF339 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005BF33D mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BF34A);  // 005BF345 call 0x0011D640
    Push(c, c.esi);  // 005BF34A push esi
    CallAt(c, R32(0x922564u), 0x005BF351);  // 005BF34B call [0x00922564]
    c.ecx = R32(c.esp + 0x14u);  // 005BF351 mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 005BF355 add esp, 0x04
    c.esi = Pop(c);  // 005BF358 pop esi
    W32(c.fs_base, c.ecx);  // 005BF359 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 005BF360 add esp, 0x18
    return Ret(c);  // 005BF363 ret
}

// BroLvl_gela_StopShrimpBeachMortars (005BF690): the texts stop mortars, path_event03_shrimp_beach_; calls Scr_HashName, ScrString_AppendInt, ScriptString_Copy, Scr_GetArgIntPair, ScriptString_Release; the script interface's 0x9221A4; a loop; an SEH frame
void BroLvl_gela_StopShrimpBeachMortars(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005BF690 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005BF696 push 0xFFFFFFFF
    Push(c, 0x34F171u);  // 005BF698 push 0x34F171
    Push(c, c.eax);  // 005BF69D push eax
    c.eax = R32(0x921EBCu);  // 005BF69E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005BF6A3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005BF6AA sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 005BF6AF push esi
    Push(c, c.edi);  // 005BF6B0 push edi
    if (ua != 0) {  // 005BF6B1 jz 0x005BF6B8
        c.esi = c.eax + 0x4u;  // 005BF6B3 lea esi, [eax+0x04]
        goto loc_005BF6BA;  // 005BF6B6 jmp 0x005BF6BA
    }
    c.esi = 0u;  // 005BF6B8 xor esi, esi
loc_005BF6BA:
    c.eax = c.esp + 0xCu;  // 005BF6BA lea eax, [esp+0x0C]
    Push(c, 0x808EE4u);  // 005BF6BE push 0x808EE4
    Push(c, c.eax);  // 005BF6C3 push eax
    CallAt(c, 0x0011D890, 0x005BF6C9);  // 005BF6C4 call 0x0011D890
    c.eax = R32(c.eax);  // 005BF6C9 mov eax, [eax]
    c.ecx = R32(c.esi);  // 005BF6CB mov ecx, [esi]
    Push(c, c.eax);  // 005BF6CD push eax
    Push(c, c.ecx);  // 005BF6CE push ecx
    CallAt(c, R32(0x9221A4u), 0x005BF6D5);  // 005BF6CF call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 005BF6D5 add esp, 0x10
    c.esi = 0u;  // 005BF6D8 xor esi, esi
    c.ebx = c.ebx;  // 005BF6DA lea ebx, [ebx]
loc_005BF6E0:
    c.eax = R32(0x921EBCu);  // 005BF6E0 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005BF6E7 jz 0x005BF6EE
        c.edi = c.eax + 0x4u;  // 005BF6E9 lea edi, [eax+0x04]
        goto loc_005BF6F0;  // 005BF6EC jmp 0x005BF6F0
    }
    c.edi = 0u;  // 005BF6EE xor edi, edi
loc_005BF6F0:
    Push(c, c.esi);  // 005BF6F0 push esi
    c.ecx = c.esp + 0xCu;  // 005BF6F1 lea ecx, [esp+0x0C]
    Push(c, 0x808EC8u);  // 005BF6F5 push 0x808EC8
    Push(c, c.ecx);  // 005BF6FA push ecx
    CallAt(c, 0x0011A7D0, 0x005BF700);  // 005BF6FB call 0x0011A7D0
    c.esp = c.esp + 0x8u;  // 005BF700 add esp, 0x08
    c.ecx = c.esp;  // 005BF703 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005BF705 mov [esp+0x10], esp
    Push(c, c.eax);  // 005BF709 push eax
    W32(c.esp + 0x20u, 0x0u);  // 005BF70A mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D5E0, 0x005BF717);  // 005BF712 call 0x0011D5E0
    c.edx = R32(c.edi);  // 005BF717 mov edx, [edi]
    Push(c, c.ecx);  // 005BF719 push ecx
    c.eax = c.esp;  // 005BF71A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005BF71C mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 005BF720 mov [eax], edx
    CallAt(c, 0x0013DDF0, 0x005BF727);  // 005BF722 call 0x0013DDF0
    c.esp = c.esp + 0x8u;  // 005BF727 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 005BF72A lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005BF72E mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BF73B);  // 005BF736 call 0x0011D640
    c.esi = c.esi + 1u;  // 005BF73B inc esi
    if (int32_t(c.esi) < int32_t(0x6u)) goto loc_005BF6E0;  // 005BF73F jl 0x005BF6E0
    c.ecx = R32(c.esp + 0x10u);  // 005BF741 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 005BF745 pop edi
    W32(c.fs_base, c.ecx);  // 005BF746 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005BF74D pop esi
    c.esp = c.esp + 0x14u;  // 005BF74E add esp, 0x14
    return Ret(c);  // 005BF751 ret
}

// BroLvl_gela_MineExplosion (005C0A40): the fx mine_exp played (0x9221E0); the texts mine_exp; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x9221E0; an SEH frame
void BroLvl_gela_MineExplosion(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C0A40 push 0xFFFFFFFF
    Push(c, 0x34F2D1u);  // 005C0A42 push 0x34F2D1
    c.eax = R32(c.fs_base);  // 005C0A47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C0A4D push eax
    W32(c.fs_base, c.esp);  // 005C0A4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 005C0A55 sub esp, 0x1C
    Push(c, 0x809180u);  // 005C0A58 push 0x809180
    c.ecx = c.esp + 0x4u;  // 005C0A5D lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x005C0A66);  // 005C0A61 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005C0A66 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB90u));  // 005C0A69 movss xmm1, dword ptr [0x0083EB90]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 005C0A71 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 005C0A77 mov eax, [esp+0x04]
    Push(c, 0x0u);  // 005C0A7B push 0x00
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 005C0A7D movss [esp+0x0C], xmm1
    c.ecx = R32(c.esp + 0xCu);  // 005C0A83 mov ecx, [esp+0x0C]
    W32(c.esp + 0x14u, c.eax);  // 005C0A87 mov [esp+0x14], eax
    Push(c, 0x0u);  // 005C0A8B push 0x00
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005C0A8D movss [esp+0x14], xmm0
    c.edx = R32(c.esp + 0x14u);  // 005C0A93 mov edx, [esp+0x14]
    c.eax = c.esp + 0x18u;  // 005C0A97 lea eax, [esp+0x18]
    W32(c.esp + 0x1Cu, c.ecx);  // 005C0A9B mov [esp+0x1C], ecx
    Push(c, c.eax);  // 005C0A9F push eax
    c.ecx = c.esp + 0xCu;  // 005C0AA0 lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.edx);  // 005C0AA4 mov [esp+0x24], edx
    c.edx = R32(c.esp + 0x38u);  // 005C0AA8 mov edx, [esp+0x38]
    Push(c, c.ecx);  // 005C0AAC push ecx
    Push(c, c.edx);  // 005C0AAD push edx
    W32(c.esp + 0x38u, 0x0u);  // 005C0AAE mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9221E0u), 0x005C0ABC);  // 005C0AB6 call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 005C0ABC add esp, 0x14
    c.ecx = c.esp;  // 005C0ABF lea ecx, [esp]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 005C0AC2 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C0ACF);  // 005C0ACA call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 005C0ACF mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 005C0AD3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 005C0ADA add esp, 0x28
    return Ret(c);  // 005C0ADD ret
}

// BroLvl_gela_FriendlyChainByNumber (005C2960): the friendly chain set by its number (200 to 1101; BroLvl_gela_SetFriendlyChain); the texts 200, 300, 400, 410, 600, 700, 650, 850, 910, 1101; calls ScriptString_FromText, BroLvl_gela_SetFriendlyChain
void BroLvl_gela_FriendlyChainByNumber(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 005C2960 mov eax, [esp+0x08]
    c.eax = c.eax - 1u;  // 005C2964 dec eax
    if (c.eax > 0xAu) goto loc_005C2A76;  // 005C2968 jnbe 0x005C2A76
    switch (R32(c.eax * 4 + 0x5C2A78u)) {  // 005C296E jmp [eax*4+0x5C2A78]
    case 0x5C2A76u: goto loc_005C2A76;
    case 0x5C2975u: goto loc_005C2975;
    case 0x5C298Fu: goto loc_005C298F;
    case 0x5C29A9u: goto loc_005C29A9;
    case 0x5C29C3u: goto loc_005C29C3;
    case 0x5C29DDu: goto loc_005C29DD;
    case 0x5C29F7u: goto loc_005C29F7;
    case 0x5C2A11u: goto loc_005C2A11;
    case 0x5C2A2Bu: goto loc_005C2A2B;
    case 0x5C2A45u: goto loc_005C2A45;
    case 0x5C2A5Fu: goto loc_005C2A5F;
    default: return Jump(c, R32(c.eax * 4 + 0x5C2A78u));
    }
loc_005C2975:
    Push(c, c.ecx);  // 005C2975 push ecx
    c.ecx = c.esp;  // 005C2976 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005C2978 mov [esp+0x0C], esp
    Push(c, 0x990B00u);  // 005C297C push 0x990B00
    CallAt(c, 0x0011EB50, 0x005C2986);  // 005C2981 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C298B);  // 005C2986 call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005C298B add esp, 0x04
    return Ret(c);  // 005C298E ret
loc_005C298F:
    Push(c, c.ecx);  // 005C298F push ecx
    c.ecx = c.esp;  // 005C2990 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005C2992 mov [esp+0x0C], esp
    Push(c, 0x809390u);  // 005C2996 push 0x809390
    CallAt(c, 0x0011EB50, 0x005C29A0);  // 005C299B call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C29A5);  // 005C29A0 call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005C29A5 add esp, 0x04
    return Ret(c);  // 005C29A8 ret
loc_005C29A9:
    Push(c, c.ecx);  // 005C29A9 push ecx
    c.ecx = c.esp;  // 005C29AA mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005C29AC mov [esp+0x0C], esp
    Push(c, 0x7F7680u);  // 005C29B0 push 0x7F7680
    CallAt(c, 0x0011EB50, 0x005C29BA);  // 005C29B5 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C29BF);  // 005C29BA call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005C29BF add esp, 0x04
    return Ret(c);  // 005C29C2 ret
loc_005C29C3:
    Push(c, c.ecx);  // 005C29C3 push ecx
    c.ecx = c.esp;  // 005C29C4 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005C29C6 mov [esp+0x0C], esp
    Push(c, 0x80938Cu);  // 005C29CA push 0x80938C
    CallAt(c, 0x0011EB50, 0x005C29D4);  // 005C29CF call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C29D9);  // 005C29D4 call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005C29D9 add esp, 0x04
    return Ret(c);  // 005C29DC ret
loc_005C29DD:
    Push(c, c.ecx);  // 005C29DD push ecx
    c.ecx = c.esp;  // 005C29DE mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005C29E0 mov [esp+0x0C], esp
    Push(c, 0x804F64u);  // 005C29E4 push 0x804F64
    CallAt(c, 0x0011EB50, 0x005C29EE);  // 005C29E9 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C29F3);  // 005C29EE call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005C29F3 add esp, 0x04
    return Ret(c);  // 005C29F6 ret
loc_005C29F7:
    Push(c, c.ecx);  // 005C29F7 push ecx
    c.ecx = c.esp;  // 005C29F8 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005C29FA mov [esp+0x0C], esp
    Push(c, 0x8038A4u);  // 005C29FE push 0x8038A4
    CallAt(c, 0x0011EB50, 0x005C2A08);  // 005C2A03 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C2A0D);  // 005C2A08 call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005C2A0D add esp, 0x04
    return Ret(c);  // 005C2A10 ret
loc_005C2A11:
    Push(c, c.ecx);  // 005C2A11 push ecx
    c.ecx = c.esp;  // 005C2A12 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005C2A14 mov [esp+0x0C], esp
    Push(c, 0x809388u);  // 005C2A18 push 0x809388
    CallAt(c, 0x0011EB50, 0x005C2A22);  // 005C2A1D call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C2A27);  // 005C2A22 call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005C2A27 add esp, 0x04
    return Ret(c);  // 005C2A2A ret
loc_005C2A2B:
    Push(c, c.ecx);  // 005C2A2B push ecx
    c.ecx = c.esp;  // 005C2A2C mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005C2A2E mov [esp+0x0C], esp
    Push(c, 0x809384u);  // 005C2A32 push 0x809384
    CallAt(c, 0x0011EB50, 0x005C2A3C);  // 005C2A37 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C2A41);  // 005C2A3C call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005C2A41 add esp, 0x04
    return Ret(c);  // 005C2A44 ret
loc_005C2A45:
    Push(c, c.ecx);  // 005C2A45 push ecx
    c.ecx = c.esp;  // 005C2A46 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005C2A48 mov [esp+0x0C], esp
    Push(c, 0x809380u);  // 005C2A4C push 0x809380
    CallAt(c, 0x0011EB50, 0x005C2A56);  // 005C2A51 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C2A5B);  // 005C2A56 call 0x005BD570
    c.esp = c.esp + 0x4u;  // 005C2A5B add esp, 0x04
    return Ret(c);  // 005C2A5E ret
loc_005C2A5F:
    Push(c, c.ecx);  // 005C2A5F push ecx
    c.ecx = c.esp;  // 005C2A60 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005C2A62 mov [esp+0x0C], esp
    Push(c, 0x809368u);  // 005C2A66 push 0x809368
    CallAt(c, 0x0011EB50, 0x005C2A70);  // 005C2A6B call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C2A75);  // 005C2A70 call 0x005BD570
    c.ecx = Pop(c);  // 005C2A75 pop ecx
loc_005C2A76:
    return Ret(c);  // 005C2A76 ret
}

// BroLvl_gela_Event8Apc_Message (005C4720): a piece of BroLvl_gela_Event8Apc (+0x130); the message "Ambient rangers move down the street." sent; the texts Ambient rangers move down the street.; calls ScrCall_SendGameMessageBoldCStr_GELA; no return of its own (runs on or jumps on)
void BroLvl_gela_Event8Apc_Message(X86Context& c) {
    W32(c.esp + 0x4u, 0x8097B8u);  // 005C4720 mov dword ptr [esp+0x04], 0x8097B8
    return Jump(c, 0x006025B0);  // 005C4728 jmp 0x006025B0
}

// BroLvl_gela_Event9Balcony3 (005C4730): the texts targetname, event9_balc3_spot1, event9_balc3_spot2, event9_balc3_spot3, event9_balc3_spot4, event9_balc3_1, event9_balc3_2; calls ScriptString_FromText, ScriptString_Release, ScrHandle_GetString2C28, ScriptString_Equals; the script interface's 0x9221CC, 0x92222C, 0x922688, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_gela_Event9Balcony3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005C4730 push 0xFFFFFFFF
    Push(c, 0x34F6FBu);  // 005C4732 push 0x34F6FB
    c.eax = R32(c.fs_base);  // 005C4737 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C473D push eax
    W32(c.fs_base, c.esp);  // 005C473E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005C4745 sub esp, 0x20
    Push(c, c.ebx);  // 005C4748 push ebx
    Push(c, c.esi);  // 005C4749 push esi
    Push(c, c.edi);  // 005C474A push edi
    c.esi = 0u;  // 005C474B xor esi, esi
    Push(c, 0x82DDA8u);  // 005C474D push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005C4752 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.esi);  // 005C4756 mov [esp+0x14], esi
    CallAt(c, 0x0011EB50, 0x005C475F);  // 005C475A call 0x0011EB50
    Push(c, 0x80983Cu);  // 005C475F push 0x80983C
    c.ecx = c.esp + 0x14u;  // 005C4764 lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, c.esi);  // 005C4768 mov [esp+0x38], esi
    CallAt(c, 0x0011EB50, 0x005C4771);  // 005C476C call 0x0011EB50
    Push(c, c.esi);  // 005C4771 push esi
    Push(c, c.esi);  // 005C4772 push esi
    c.eax = c.esp + 0x1Cu;  // 005C4773 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005C4777 push eax
    c.ecx = c.esp + 0x1Cu;  // 005C4778 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005C477C push ecx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 005C477D mov byte ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9221CCu), 0x005C4788);  // 005C4782 call [0x009221CC]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005C4788 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005C478B add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 005C4790 mov [esp+0x18], eax
    if (ua == ub) {  // 005C4794 jnz 0x005C479A
        W32(c.esp + 0x18u, c.esi);  // 005C4796 mov [esp+0x18], esi
    }
    c.ecx = c.esp + 0x10u;  // 005C479A lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 005C479E mov byte ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D640, 0x005C47A8);  // 005C47A3 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005C47A8 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.edi);  // 005C47AC mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x005C47B5);  // 005C47B0 call 0x0011D640
    Push(c, 0x82DDA8u);  // 005C47B5 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 005C47BA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C47C3);  // 005C47BE call 0x0011EB50
    Push(c, 0x809828u);  // 005C47C3 push 0x809828
    c.ecx = c.esp + 0x18u;  // 005C47C8 lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, 0x2u);  // 005C47CC mov dword ptr [esp+0x38], 0x02
    CallAt(c, 0x0011EB50, 0x005C47D9);  // 005C47D4 call 0x0011EB50
    Push(c, c.esi);  // 005C47D9 push esi
    Push(c, c.esi);  // 005C47DA push esi
    c.edx = c.esp + 0x18u;  // 005C47DB lea edx, [esp+0x18]
    Push(c, c.edx);  // 005C47DF push edx
    c.eax = c.esp + 0x20u;  // 005C47E0 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005C47E4 push eax
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 005C47E5 mov byte ptr [esp+0x44], 0x03
    CallAt(c, R32(0x9221CCu), 0x005C47F0);  // 005C47EA call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005C47F0 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x1Cu, c.eax);  // 005C47F5 mov [esp+0x1C], eax
    if (ua == ub) {  // 005C47F9 jnz 0x005C47FF
        W32(c.esp + 0x1Cu, c.esi);  // 005C47FB mov [esp+0x1C], esi
    }
    c.ecx = c.esp + 0x14u;  // 005C47FF lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 005C4803 mov byte ptr [esp+0x34], 0x02
    CallAt(c, 0x0011D640, 0x005C480D);  // 005C4808 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005C480D lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.edi);  // 005C4811 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x005C481A);  // 005C4815 call 0x0011D640
    Push(c, 0x82DDA8u);  // 005C481A push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 005C481F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C4828);  // 005C4823 call 0x0011EB50
    Push(c, 0x809814u);  // 005C4828 push 0x809814
    c.ecx = c.esp + 0x18u;  // 005C482D lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, 0x4u);  // 005C4831 mov dword ptr [esp+0x38], 0x04
    CallAt(c, 0x0011EB50, 0x005C483E);  // 005C4839 call 0x0011EB50
    Push(c, c.esi);  // 005C483E push esi
    Push(c, c.esi);  // 005C483F push esi
    c.ecx = c.esp + 0x18u;  // 005C4840 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005C4844 push ecx
    c.edx = c.esp + 0x20u;  // 005C4845 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005C4849 push edx
    W8(c.esp + 0x44u, uint8_t(0x5u));  // 005C484A mov byte ptr [esp+0x44], 0x05
    CallAt(c, R32(0x9221CCu), 0x005C4855);  // 005C484F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005C4855 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x20u, c.eax);  // 005C485A mov [esp+0x20], eax
    if (ua == ub) {  // 005C485E jnz 0x005C4864
        W32(c.esp + 0x20u, c.esi);  // 005C4860 mov [esp+0x20], esi
    }
    c.ecx = c.esp + 0x14u;  // 005C4864 lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x4u));  // 005C4868 mov byte ptr [esp+0x34], 0x04
    CallAt(c, 0x0011D640, 0x005C4872);  // 005C486D call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005C4872 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.edi);  // 005C4876 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x005C487F);  // 005C487A call 0x0011D640
    Push(c, 0x82DDA8u);  // 005C487F push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 005C4884 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005C488D);  // 005C4888 call 0x0011EB50
    c.ebx = 0x6u;  // 005C488D mov ebx, 0x06
    Push(c, 0x809800u);  // 005C4892 push 0x809800
    c.ecx = c.esp + 0x18u;  // 005C4897 lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, c.ebx);  // 005C489B mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x005C48A4);  // 005C489F call 0x0011EB50
    Push(c, c.esi);  // 005C48A4 push esi
    Push(c, c.esi);  // 005C48A5 push esi
    c.eax = c.esp + 0x18u;  // 005C48A6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005C48AA push eax
    c.ecx = c.esp + 0x20u;  // 005C48AB lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005C48AF push ecx
    W8(c.esp + 0x44u, uint8_t(0x7u));  // 005C48B0 mov byte ptr [esp+0x44], 0x07
    CallAt(c, R32(0x9221CCu), 0x005C48BB);  // 005C48B5 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005C48BB add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x24u, c.eax);  // 005C48C0 mov [esp+0x24], eax
    if (ua == ub) {  // 005C48C4 jnz 0x005C48CA
        W32(c.esp + 0x24u, c.esi);  // 005C48C6 mov [esp+0x24], esi
    }
    c.ecx = c.esp + 0x14u;  // 005C48CA lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 005C48CE mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x005C48D7);  // 005C48D2 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005C48D7 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.edi);  // 005C48DB mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x005C48E4);  // 005C48DF call 0x0011D640
    c.edx = c.esp + 0x28u;  // 005C48E4 lea edx, [esp+0x28]
    Push(c, c.edx);  // 005C48E8 push edx
    c.ecx = c.esp + 0x40u;  // 005C48E9 lea ecx, [esp+0x40]
    CallAt(c, 0x0011A0D0, 0x005C48F2);  // 005C48ED call 0x0011A0D0
    ua = R32(c.eax); ub = c.esi;
    c.ebx = 0x1u;  // 005C48F4 mov ebx, 0x01
    W32(c.esp + 0x34u, 0x8u);  // 005C48F9 mov dword ptr [esp+0x34], 0x08
    W32(c.esp + 0x10u, c.ebx);  // 005C4901 mov [esp+0x10], ebx
    if (ua != ub) {  // 005C4905 jz 0x005C493D
        c.eax = c.esp + 0x14u;  // 005C4907 lea eax, [esp+0x14]
        Push(c, c.eax);  // 005C490B push eax
        c.ecx = c.esp + 0x40u;  // 005C490C lea ecx, [esp+0x40]
        CallAt(c, 0x0011A0D0, 0x005C4915);  // 005C4910 call 0x0011A0D0
        Push(c, 0x8097F0u);  // 005C4915 push 0x8097F0
        c.ebx = 0x3u;  // 005C491A mov ebx, 0x03
        Push(c, c.eax);  // 005C491F push eax
        W32(c.esp + 0x3Cu, 0x9u);  // 005C4920 mov dword ptr [esp+0x3C], 0x09
        W32(c.esp + 0x18u, c.ebx);  // 005C4928 mov [esp+0x18], ebx
        CallAt(c, 0x0011D7C0, 0x005C4931);  // 005C492C call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 005C4931 add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0xFu, uint8_t(0x1u));  // 005C4936 mov byte ptr [esp+0x0F], 0x01
        if (ua != 0) goto loc_005C4942;  // 005C493B jnz 0x005C4942
    }
    W8(c.esp + 0xFu, uint8_t(0x0u));  // 005C493D mov byte ptr [esp+0x0F], 0x00
loc_005C4942:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x34u, 0x8u);  // 005C4945 mov dword ptr [esp+0x34], 0x08
    if ((ua & ub) != 0) {  // 005C494D jz 0x005C495F
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 005C494F and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x14u;  // 005C4952 lea ecx, [esp+0x14]
        W32(c.esp + 0x10u, c.ebx);  // 005C4956 mov [esp+0x10], ebx
        CallAt(c, 0x0011D640, 0x005C495F);  // 005C495A call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x34u, c.edi);  // 005C4962 mov [esp+0x34], edi
    if ((ua & ub) != 0) {  // 005C4966 jz 0x005C4974
        c.ecx = c.esp + 0x28u;  // 005C4968 lea ecx, [esp+0x28]
        c.ebx = c.ebx & 0xFFFFFFFEu;  // 005C496C and ebx, 0xFFFFFFFE
        CallAt(c, 0x0011D640, 0x005C4974);  // 005C496F call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 005C4974 mov al, byte ptr [esp+0x0F]
    if ((c.eax & 0xFF) == 0) goto loc_005C49D2;  // 005C497A jz 0x005C49D2
    Push(c, 0x2u);  // 005C497C push 0x02
    CallAt(c, R32(0x92222Cu), 0x005C4984);  // 005C497E call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 005C4984 add esp, 0x04
    ua = c.eax; ub = c.esi;
    c.esi = R32(c.esp + 0x3Cu);  // 005C4989 mov esi, [esp+0x3C]
    if (ua == ub) {  // 005C498D jnz 0x005C4996
        c.ecx = c.esp + 0x18u;  // 005C498F lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 005C4993 push ecx
        goto loc_005C49A0;  // 005C4994 jmp 0x005C49A0
    }
    if (c.eax != 0x1u) goto loc_005C49AA;  // 005C4999 jnz 0x005C49AA
    c.edx = c.esp + 0x1Cu;  // 005C499B lea edx, [esp+0x1C]
loc_005C499F:
    Push(c, c.edx);  // 005C499F push edx
loc_005C49A0:
    Push(c, c.esi);  // 005C49A0 push esi
    CallAt(c, R32(0x922688u), 0x005C49A7);  // 005C49A1 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005C49A7 add esp, 0x08
loc_005C49AA:
    Push(c, 0xCu);  // 005C49AA push 0x0C
    CallAt(c, R32(0x922928u), 0x005C49B2);  // 005C49AC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005C49B2 add esp, 0x04
    if (c.eax == 0) goto loc_005C4A91;  // 005C49B7 jz 0x005C4A91
    W32(c.eax, 0x7F5BA0u);  // 005C49BD mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x5D2920u);  // 005C49C3 mov dword ptr [eax+0x04], 0x5D2920
    W32(c.eax + 0x8u, c.esi);  // 005C49CA mov [eax+0x08], esi
    goto loc_005C4A93;  // 005C49CD jmp 0x005C4A93
loc_005C49D2:
    c.eax = c.esp + 0x14u;  // 005C49D2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005C49D6 push eax
    c.ecx = c.esp + 0x40u;  // 005C49D7 lea ecx, [esp+0x40]
    CallAt(c, 0x0011A0D0, 0x005C49E0);  // 005C49DB call 0x0011A0D0
    c.ecx = R32(c.eax);  // 005C49E0 mov ecx, [eax]
    c.ebx = c.ebx | 0x4u;  // 005C49E2 or ebx, 0x04
    ua = c.ecx;
    c.esi = 0xAu;  // 005C49E7 mov esi, 0x0A
    W32(c.esp + 0x34u, c.esi);  // 005C49EC mov [esp+0x34], esi
    W32(c.esp + 0x10u, c.ebx);  // 005C49F0 mov [esp+0x10], ebx
    if (ua != 0) {  // 005C49F4 jz 0x005C4A2A
        c.ecx = c.esp + 0x28u;  // 005C49F6 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 005C49FA push ecx
        c.ecx = c.esp + 0x40u;  // 005C49FB lea ecx, [esp+0x40]
        CallAt(c, 0x0011A0D0, 0x005C4A04);  // 005C49FF call 0x0011A0D0
        Push(c, 0x8097E0u);  // 005C4A04 push 0x8097E0
        c.ebx = c.ebx | 0x8u;  // 005C4A09 or ebx, 0x08
        Push(c, c.eax);  // 005C4A0C push eax
        W32(c.esp + 0x3Cu, 0xBu);  // 005C4A0D mov dword ptr [esp+0x3C], 0x0B
        W32(c.esp + 0x18u, c.ebx);  // 005C4A15 mov [esp+0x18], ebx
        CallAt(c, 0x0011D7C0, 0x005C4A1E);  // 005C4A19 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 005C4A1E add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0xFu, uint8_t(0x1u));  // 005C4A23 mov byte ptr [esp+0x0F], 0x01
        if (ua != 0) goto loc_005C4A2F;  // 005C4A28 jnz 0x005C4A2F
    }
    W8(c.esp + 0xFu, uint8_t(0x0u));  // 005C4A2A mov byte ptr [esp+0x0F], 0x00
loc_005C4A2F:
    ua = (c.ebx & 0xFF); ub = 0x8u;
    W32(c.esp + 0x34u, c.esi);  // 005C4A32 mov [esp+0x34], esi
    if ((ua & ub) != 0) {  // 005C4A36 jz 0x005C4A48
        c.ebx = c.ebx & 0xFFFFFFF7u;  // 005C4A38 and ebx, 0xFFFFFFF7
        c.ecx = c.esp + 0x28u;  // 005C4A3B lea ecx, [esp+0x28]
        W32(c.esp + 0x10u, c.ebx);  // 005C4A3F mov [esp+0x10], ebx
        CallAt(c, 0x0011D640, 0x005C4A48);  // 005C4A43 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x4u;
    W32(c.esp + 0x34u, c.edi);  // 005C4A4B mov [esp+0x34], edi
    if ((ua & ub) != 0) {  // 005C4A4F jz 0x005C4A5A
        c.ecx = c.esp + 0x14u;  // 005C4A51 lea ecx, [esp+0x14]
        CallAt(c, 0x0011D640, 0x005C4A5A);  // 005C4A55 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 005C4A5A mov al, byte ptr [esp+0x0F]
    if ((c.eax & 0xFF) == 0) goto loc_005C4AA6;  // 005C4A60 jz 0x005C4AA6
    Push(c, 0x2u);  // 005C4A62 push 0x02
    CallAt(c, R32(0x92222Cu), 0x005C4A6A);  // 005C4A64 call [0x0092222C]
    c.esi = R32(c.esp + 0x40u);  // 005C4A6A mov esi, [esp+0x40]
    c.esp = c.esp + 0x4u;  // 005C4A6E add esp, 0x04
    if (c.eax == 0) {  // 005C4A73 jnz 0x005C4A7E
        c.edx = c.esp + 0x20u;  // 005C4A75 lea edx, [esp+0x20]
        goto loc_005C499F;  // 005C4A79 jmp 0x005C499F
    }
    if (c.eax != 0x1u) goto loc_005C49AA;  // 005C4A81 jnz 0x005C49AA
    c.eax = c.esp + 0x24u;  // 005C4A87 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005C4A8B push eax
    goto loc_005C49A0;  // 005C4A8C jmp 0x005C49A0
loc_005C4A91:
    c.eax = 0u;  // 005C4A91 xor eax, eax
loc_005C4A93:
    Push(c, 0x0u);  // 005C4A93 push 0x00
    Push(c, c.eax);  // 005C4A95 push eax
    Push(c, c.esi);  // 005C4A96 push esi
    Push(c, 0x0u);  // 005C4A97 push 0x00
    Push(c, 0x0u);  // 005C4A99 push 0x00
    Push(c, 0x0u);  // 005C4A9B push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C4AA3);  // 005C4A9D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005C4AA3 add esp, 0x18
loc_005C4AA6:
    c.ecx = R32(c.esp + 0x2Cu);  // 005C4AA6 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 005C4AAA pop edi
    c.esi = Pop(c);  // 005C4AAB pop esi
    c.ebx = Pop(c);  // 005C4AAC pop ebx
    W32(c.fs_base, c.ecx);  // 005C4AAD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x2Cu;  // 005C4AB4 add esp, 0x2C
    return Ret(c);  // 005C4AB7 ret
}

// Scr_StartThread_ent_GELA (005C4AC0): the texts targetname, 9_scene_hawkins; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x9221CC, 0x922688, 0x922928, 0x92216C; an SEH frame
void Scr_StartThread_ent_GELA(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005C4AC0 push 0xFFFFFFFF
    Push(c, 0x34F715u);  // 005C4AC2 push 0x34F715
    c.eax = R32(c.fs_base);  // 005C4AC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C4ACD push eax
    W32(c.fs_base, c.esp);  // 005C4ACE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005C4AD5 sub esp, 0x0C
    Push(c, 0x82DDA8u);  // 005C4AD8 push 0x82DDA8
    c.ecx = c.esp + 0x8u;  // 005C4ADD lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C4AE6);  // 005C4AE1 call 0x0011EB50
    Push(c, 0x809850u);  // 005C4AE6 push 0x809850
    c.ecx = c.esp + 0x4u;  // 005C4AEB lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0x0u);  // 005C4AEF mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011EB50, 0x005C4AFC);  // 005C4AF7 call 0x0011EB50
    Push(c, 0x0u);  // 005C4AFC push 0x00
    Push(c, 0x0u);  // 005C4AFE push 0x00
    c.eax = c.esp + 0xCu;  // 005C4B00 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005C4B04 push eax
    c.ecx = c.esp + 0xCu;  // 005C4B05 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C4B09 push ecx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 005C4B0A mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9221CCu), 0x005C4B15);  // 005C4B0F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005C4B15 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x8u, c.eax);  // 005C4B1B mov [esp+0x08], eax
    if (ua == ub) {  // 005C4B1F jnz 0x005C4B29
        W32(c.esp + 0x8u, 0x0u);  // 005C4B21 mov dword ptr [esp+0x08], 0x00
    }
    Push(c, c.esi);  // 005C4B29 push esi
    c.ecx = c.esp + 0x4u;  // 005C4B2A lea ecx, [esp+0x04]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 005C4B2E mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x005C4B38);  // 005C4B33 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 005C4B38 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005C4B3C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C4B49);  // 005C4B44 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005C4B49 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x864u);  // 005C4B4E mov ecx, [eax+0x864]
    c.edx = c.esp + 0xCu;  // 005C4B54 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005C4B58 push edx
    Push(c, c.ecx);  // 005C4B59 push ecx
    CallAt(c, R32(0x922688u), 0x005C4B60);  // 005C4B5A call [0x00922688]
    c.edx = R32(0x921EBCu);  // 005C4B60 mov edx, [0x00921EBC]
    c.esi = R32(c.edx + 0x864u);  // 005C4B66 mov esi, [edx+0x864]
    Push(c, 0xCu);  // 005C4B6C push 0x0C
    CallAt(c, R32(0x922928u), 0x005C4B74);  // 005C4B6E call [0x00922928]
    c.esp = c.esp + 0xCu;  // 005C4B74 add esp, 0x0C
    if (c.eax != 0) {  // 005C4B79 jz 0x005C4B8D
        W32(c.eax, 0x7F5BA0u);  // 005C4B7B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5B86E0u);  // 005C4B81 mov dword ptr [eax+0x04], 0x5B86E0
        W32(c.eax + 0x8u, c.esi);  // 005C4B88 mov [eax+0x08], esi
        goto loc_005C4B8F;  // 005C4B8B jmp 0x005C4B8F
    }
    c.eax = 0u;  // 005C4B8D xor eax, eax
loc_005C4B8F:
    Push(c, 0x0u);  // 005C4B8F push 0x00
    Push(c, c.eax);  // 005C4B91 push eax
    Push(c, c.esi);  // 005C4B92 push esi
    Push(c, 0x0u);  // 005C4B93 push 0x00
    Push(c, 0x0u);  // 005C4B95 push 0x00
    Push(c, 0x0u);  // 005C4B97 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C4B9F);  // 005C4B99 call [0x0092216C]
    c.ecx = R32(c.esp + 0x28u);  // 005C4B9F mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 005C4BA3 add esp, 0x18
    c.esi = Pop(c);  // 005C4BA6 pop esi
    W32(c.fs_base, c.ecx);  // 005C4BA7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 005C4BAE add esp, 0x18
    return Ret(c);  // 005C4BB1 ret
}

// Scr_StartThread_ent_GELA_2 (005C4BC0): the texts targetname, 9_scene_bloomfield; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x9221CC, 0x922688, 0x922928, 0x92216C; an SEH frame
void Scr_StartThread_ent_GELA_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005C4BC0 push 0xFFFFFFFF
    Push(c, 0x34F72Fu);  // 005C4BC2 push 0x34F72F
    c.eax = R32(c.fs_base);  // 005C4BC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C4BCD push eax
    W32(c.fs_base, c.esp);  // 005C4BCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005C4BD5 sub esp, 0x0C
    Push(c, 0x82DDA8u);  // 005C4BD8 push 0x82DDA8
    c.ecx = c.esp + 0x8u;  // 005C4BDD lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C4BE6);  // 005C4BE1 call 0x0011EB50
    Push(c, 0x809860u);  // 005C4BE6 push 0x809860
    c.ecx = c.esp + 0x4u;  // 005C4BEB lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0x0u);  // 005C4BEF mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011EB50, 0x005C4BFC);  // 005C4BF7 call 0x0011EB50
    Push(c, 0x0u);  // 005C4BFC push 0x00
    Push(c, 0x0u);  // 005C4BFE push 0x00
    c.eax = c.esp + 0xCu;  // 005C4C00 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005C4C04 push eax
    c.ecx = c.esp + 0xCu;  // 005C4C05 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C4C09 push ecx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 005C4C0A mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9221CCu), 0x005C4C15);  // 005C4C0F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005C4C15 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x8u, c.eax);  // 005C4C1B mov [esp+0x08], eax
    if (ua == ub) {  // 005C4C1F jnz 0x005C4C29
        W32(c.esp + 0x8u, 0x0u);  // 005C4C21 mov dword ptr [esp+0x08], 0x00
    }
    Push(c, c.esi);  // 005C4C29 push esi
    c.ecx = c.esp + 0x4u;  // 005C4C2A lea ecx, [esp+0x04]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 005C4C2E mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x005C4C38);  // 005C4C33 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 005C4C38 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005C4C3C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C4C49);  // 005C4C44 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005C4C49 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x848u);  // 005C4C4E mov ecx, [eax+0x848]
    c.edx = c.esp + 0xCu;  // 005C4C54 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005C4C58 push edx
    Push(c, c.ecx);  // 005C4C59 push ecx
    CallAt(c, R32(0x922688u), 0x005C4C60);  // 005C4C5A call [0x00922688]
    c.edx = R32(0x921EBCu);  // 005C4C60 mov edx, [0x00921EBC]
    c.esi = R32(c.edx + 0x848u);  // 005C4C66 mov esi, [edx+0x848]
    Push(c, 0xCu);  // 005C4C6C push 0x0C
    CallAt(c, R32(0x922928u), 0x005C4C74);  // 005C4C6E call [0x00922928]
    c.esp = c.esp + 0xCu;  // 005C4C74 add esp, 0x0C
    if (c.eax != 0) {  // 005C4C79 jz 0x005C4C8D
        W32(c.eax, 0x7F5BA0u);  // 005C4C7B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5B86E0u);  // 005C4C81 mov dword ptr [eax+0x04], 0x5B86E0
        W32(c.eax + 0x8u, c.esi);  // 005C4C88 mov [eax+0x08], esi
        goto loc_005C4C8F;  // 005C4C8B jmp 0x005C4C8F
    }
    c.eax = 0u;  // 005C4C8D xor eax, eax
loc_005C4C8F:
    Push(c, 0x0u);  // 005C4C8F push 0x00
    Push(c, c.eax);  // 005C4C91 push eax
    Push(c, c.esi);  // 005C4C92 push esi
    Push(c, 0x0u);  // 005C4C93 push 0x00
    Push(c, 0x0u);  // 005C4C95 push 0x00
    Push(c, 0x0u);  // 005C4C97 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C4C9F);  // 005C4C99 call [0x0092216C]
    c.ecx = R32(c.esp + 0x28u);  // 005C4C9F mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 005C4CA3 add esp, 0x18
    c.esi = Pop(c);  // 005C4CA6 pop esi
    W32(c.fs_base, c.ecx);  // 005C4CA7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 005C4CAE add esp, 0x18
    return Ret(c);  // 005C4CB1 ret
}

// Scr_StartThread_ent_GELA_3 (005C4CC0): the texts targetname, 9_scene_kelly; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x9221CC, 0x922688, 0x922928, 0x92216C; an SEH frame
void Scr_StartThread_ent_GELA_3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005C4CC0 push 0xFFFFFFFF
    Push(c, 0x34F749u);  // 005C4CC2 push 0x34F749
    c.eax = R32(c.fs_base);  // 005C4CC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C4CCD push eax
    W32(c.fs_base, c.esp);  // 005C4CCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005C4CD5 sub esp, 0x0C
    Push(c, 0x82DDA8u);  // 005C4CD8 push 0x82DDA8
    c.ecx = c.esp + 0x8u;  // 005C4CDD lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C4CE6);  // 005C4CE1 call 0x0011EB50
    Push(c, 0x809874u);  // 005C4CE6 push 0x809874
    c.ecx = c.esp + 0x4u;  // 005C4CEB lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0x0u);  // 005C4CEF mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011EB50, 0x005C4CFC);  // 005C4CF7 call 0x0011EB50
    Push(c, 0x0u);  // 005C4CFC push 0x00
    Push(c, 0x0u);  // 005C4CFE push 0x00
    c.eax = c.esp + 0xCu;  // 005C4D00 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005C4D04 push eax
    c.ecx = c.esp + 0xCu;  // 005C4D05 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C4D09 push ecx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 005C4D0A mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9221CCu), 0x005C4D15);  // 005C4D0F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005C4D15 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x8u, c.eax);  // 005C4D1B mov [esp+0x08], eax
    if (ua == ub) {  // 005C4D1F jnz 0x005C4D29
        W32(c.esp + 0x8u, 0x0u);  // 005C4D21 mov dword ptr [esp+0x08], 0x00
    }
    Push(c, c.esi);  // 005C4D29 push esi
    c.ecx = c.esp + 0x4u;  // 005C4D2A lea ecx, [esp+0x04]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 005C4D2E mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x005C4D38);  // 005C4D33 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 005C4D38 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005C4D3C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C4D49);  // 005C4D44 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005C4D49 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x840u);  // 005C4D4E mov ecx, [eax+0x840]
    c.edx = c.esp + 0xCu;  // 005C4D54 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005C4D58 push edx
    Push(c, c.ecx);  // 005C4D59 push ecx
    CallAt(c, R32(0x922688u), 0x005C4D60);  // 005C4D5A call [0x00922688]
    c.edx = R32(0x921EBCu);  // 005C4D60 mov edx, [0x00921EBC]
    c.esi = R32(c.edx + 0x840u);  // 005C4D66 mov esi, [edx+0x840]
    Push(c, 0xCu);  // 005C4D6C push 0x0C
    CallAt(c, R32(0x922928u), 0x005C4D74);  // 005C4D6E call [0x00922928]
    c.esp = c.esp + 0xCu;  // 005C4D74 add esp, 0x0C
    if (c.eax != 0) {  // 005C4D79 jz 0x005C4D8D
        W32(c.eax, 0x7F5BA0u);  // 005C4D7B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5B86E0u);  // 005C4D81 mov dword ptr [eax+0x04], 0x5B86E0
        W32(c.eax + 0x8u, c.esi);  // 005C4D88 mov [eax+0x08], esi
        goto loc_005C4D8F;  // 005C4D8B jmp 0x005C4D8F
    }
    c.eax = 0u;  // 005C4D8D xor eax, eax
loc_005C4D8F:
    Push(c, 0x0u);  // 005C4D8F push 0x00
    Push(c, c.eax);  // 005C4D91 push eax
    Push(c, c.esi);  // 005C4D92 push esi
    Push(c, 0x0u);  // 005C4D93 push 0x00
    Push(c, 0x0u);  // 005C4D95 push 0x00
    Push(c, 0x0u);  // 005C4D97 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C4D9F);  // 005C4D99 call [0x0092216C]
    c.ecx = R32(c.esp + 0x28u);  // 005C4D9F mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 005C4DA3 add esp, 0x18
    c.esi = Pop(c);  // 005C4DA6 pop esi
    W32(c.fs_base, c.ecx);  // 005C4DA7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 005C4DAE add esp, 0x18
    return Ret(c);  // 005C4DB1 ret
}

// BroLvl_gela_CallFunctionByHash_Thread (005C6F00): a piece of LevelScript_gela_CallFunctionByHash (+0x360); 0x922B94, then a thread import; calls Scr_AddThreadImport; the script interface's 0x922B94
void BroLvl_gela_CallFunctionByHash_Thread(X86Context& c) {
    Push(c, c.esi);  // 005C6F00 push esi
    c.esi = R32(c.esp + 0x8u);  // 005C6F01 mov esi, [esp+0x08]
    Push(c, 0x186A0u);  // 005C6F05 push 0x186A0
    Push(c, c.esi);  // 005C6F0A push esi
    CallAt(c, R32(0x922B94u), 0x005C6F11);  // 005C6F0B call [0x00922B94]
    c.esp = c.esp + 0x4u;  // 005C6F11 add esp, 0x04
    c.eax = c.esp;  // 005C6F14 mov eax, esp
    Push(c, 0x5BC9D0u);  // 005C6F16 push 0x5BC9D0
    Push(c, 0x0u);  // 005C6F1B push 0x00
    Push(c, 0x0u);  // 005C6F1D push 0x00
    Push(c, 0x0u);  // 005C6F1F push 0x00
    Push(c, 0x0u);  // 005C6F21 push 0x00
    W32(c.eax, c.esi);  // 005C6F23 mov [eax], esi
    CallAt(c, 0x0011A910, 0x005C6F2A);  // 005C6F25 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005C6F2A add esp, 0x18
    c.esi = Pop(c);  // 005C6F2D pop esi
    return Ret(c);  // 005C6F2E ret
}

// BroLvl_gela_PositionArray (005C7440): each entity of an array positioned (0x9227F4, 0x922B20, 0x922BA0, 0x9227FC, 0x9226F8); calls DynArray_Resize; the script interface's 0x9227F4, 0x922B20, 0x922BA0, 0x9227FC, 0x9226F8; a loop
void BroLvl_gela_PositionArray(X86Context& c) {
    c.ecx = R32(0x921EBCu);  // 005C7440 mov ecx, [0x00921EBC]
    c.esp = c.esp - 0x18u;  // 005C7446 sub esp, 0x18
    if (c.ecx != 0) {  // 005C744B jz 0x005C7452
        c.eax = c.ecx + 0x4u;  // 005C744D lea eax, [ecx+0x04]
        goto loc_005C7454;  // 005C7450 jmp 0x005C7454
    }
    c.eax = 0u;  // 005C7452 xor eax, eax
loc_005C7454:
    c.edx = R32(c.eax);  // 005C7454 mov edx, [eax]
    Push(c, c.esi);  // 005C7456 push esi
    c.esi = R32(c.esp + 0x20u);  // 005C7457 mov esi, [esp+0x20]
    if (c.esi == c.edx) {  // 005C745D jnz 0x005C749A
        LoadSS(c, 0, R32(c.esp + 0x24u));  // 005C745F movss xmm0, dword ptr [esp+0x24]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 005C7465 movss [esp+0x04], xmm0
        LoadSS(c, 0, R32(c.esp + 0x28u));  // 005C746B movss xmm0, dword ptr [esp+0x28]
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 005C7471 movss [esp+0x08], xmm0
        LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 005C7477 movss xmm0, dword ptr [esp+0x2C]
        c.eax = c.esp + 0x4u;  // 005C747D lea eax, [esp+0x04]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 005C7481 movss [esp+0x0C], xmm0
        c.ecx = R32(c.ecx + 0x7F8u);  // 005C7487 mov ecx, [ecx+0x7F8]
        Push(c, c.eax);  // 005C748D push eax
        Push(c, c.ecx);  // 005C748E push ecx
        CallAt(c, R32(0x9227F4u), 0x005C7495);  // 005C748F call [0x009227F4]
        c.esp = c.esp + 0x8u;  // 005C7495 add esp, 0x08
        goto loc_005C750D;  // 005C7498 jmp 0x005C750D
    }
    c.edx = c.esp + 0x10u;  // 005C749A lea edx, [esp+0x10]
    Push(c, c.esi);  // 005C749E push esi
    Push(c, c.edx);  // 005C749F push edx
    CallAt(c, R32(0x922B20u), 0x005C74A6);  // 005C74A0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005C74A6 mov ecx, [eax]
    W32(c.esp + 0xCu, c.ecx);  // 005C74A8 mov [esp+0x0C], ecx
    c.edx = R32(c.eax + 0x4u);  // 005C74AC mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.edx);  // 005C74AF mov [esp+0x10], edx
    c.eax = R32(c.eax + 0x8u);  // 005C74B3 mov eax, [eax+0x08]
    c.edx = R32(0x921EBCu);  // 005C74B6 mov edx, [0x00921EBC]
    c.ecx = c.esp + 0xCu;  // 005C74BC lea ecx, [esp+0x0C]
    W32(c.esp + 0x14u, c.eax);  // 005C74C0 mov [esp+0x14], eax
    c.eax = R32(c.edx + 0x7F8u);  // 005C74C4 mov eax, [edx+0x7F8]
    Push(c, c.ecx);  // 005C74CA push ecx
    Push(c, c.eax);  // 005C74CB push eax
    CallAt(c, R32(0x9227F4u), 0x005C74D2);  // 005C74CC call [0x009227F4]
    c.ecx = c.esp + 0x20u;  // 005C74D2 lea ecx, [esp+0x20]
    Push(c, c.esi);  // 005C74D6 push esi
    Push(c, c.ecx);  // 005C74D7 push ecx
    CallAt(c, R32(0x922BA0u), 0x005C74DE);  // 005C74D8 call [0x00922BA0]
    c.edx = R32(c.eax);  // 005C74DE mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 005C74E0 mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 005C74E4 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 005C74E7 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x8u);  // 005C74EB mov edx, [eax+0x08]
    c.ecx = R32(0x921EBCu);  // 005C74EE mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x1Cu;  // 005C74F4 lea eax, [esp+0x1C]
    W32(c.esp + 0x24u, c.edx);  // 005C74F8 mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x7F8u);  // 005C74FC mov edx, [ecx+0x7F8]
    Push(c, c.eax);  // 005C7502 push eax
    Push(c, c.edx);  // 005C7503 push edx
    CallAt(c, R32(0x9227FCu), 0x005C750A);  // 005C7504 call [0x009227FC]
    c.esp = c.esp + 0x20u;  // 005C750A add esp, 0x20
loc_005C750D:
    c.eax = R32(0x921EBCu);  // 005C750D mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005C7514 jz 0x005C751B
        c.ecx = c.eax + 0x4u;  // 005C7516 lea ecx, [eax+0x04]
        goto loc_005C751D;  // 005C7519 jmp 0x005C751D
    }
    c.ecx = 0u;  // 005C751B xor ecx, ecx
loc_005C751D:
    if (c.esi == R32(c.ecx)) {  // 005C751F jnz 0x005C756A
        LoadSS(c, 0, R32(c.esp + 0x24u));  // 005C7521 movss xmm0, dword ptr [esp+0x24]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB64u);  // 005C7527 subss xmm0, [0x0083EB64]
        c.ecx = R32(c.esp + 0x2Cu);  // 005C752F mov ecx, [esp+0x2C]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005C7533 movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(c.esp + 0x28u));  // 005C7539 movss xmm0, dword ptr [esp+0x28]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EE38u);  // 005C753F subss xmm0, [0x0083EE38]
        W32(c.esp + 0x20u, c.ecx);  // 005C7547 mov [esp+0x20], ecx
        LoadSS(c, 2, R32(c.esp + 0x20u));  // 005C754B movss xmm2, dword ptr [esp+0x20]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83ECCCu));  // 005C7551 addss xmm2, [0x0083ECCC]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005C7559 movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 005C755F movss [esp+0x2C], xmm2
        goto loc_005C7611;  // 005C7565 jmp 0x005C7611
    }
    c.edx = c.esp + 0x10u;  // 005C756A lea edx, [esp+0x10]
    Push(c, c.esi);  // 005C756E push esi
    Push(c, c.edx);  // 005C756F push edx
    CallAt(c, R32(0x922B20u), 0x005C7576);  // 005C7570 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005C7576 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005C7578 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005C757B mov eax, [eax+0x08]
    W32(c.esp + 0xCu, c.ecx);  // 005C757E mov [esp+0x0C], ecx
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 005C7582 movss xmm0, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB64u);  // 005C7588 subss xmm0, [0x0083EB64]
    c.ecx = c.esp + 0x18u;  // 005C7590 lea ecx, [esp+0x18]
    Push(c, c.esi);  // 005C7594 push esi
    Push(c, c.ecx);  // 005C7595 push ecx
    W32(c.esp + 0x18u, c.edx);  // 005C7596 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.eax);  // 005C759A mov [esp+0x1C], eax
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005C759E movss [esp+0x34], xmm0
    CallAt(c, R32(0x922B20u), 0x005C75AA);  // 005C75A4 call [0x00922B20]
    c.edx = R32(c.eax);  // 005C75AA mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005C75AC mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 005C75AF mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 005C75B3 mov edx, [eax+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 005C75B6 mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 005C75BA movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EE38u);  // 005C75C0 subss xmm0, [0x0083EE38]
    c.eax = c.esp + 0x20u;  // 005C75C8 lea eax, [esp+0x20]
    Push(c, c.esi);  // 005C75CC push esi
    Push(c, c.eax);  // 005C75CD push eax
    W32(c.esp + 0x24u, c.edx);  // 005C75CE mov [esp+0x24], edx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005C75D2 movss [esp+0x40], xmm0
    CallAt(c, R32(0x922B20u), 0x005C75DE);  // 005C75D8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005C75DE mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005C75E0 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005C75E3 mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.eax);  // 005C75E6 mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 005C75EA movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ECCCu));  // 005C75F0 addss xmm0, [0x0083ECCC]
    c.eax = R32(0x921EBCu);  // 005C75F8 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005C75FD add esp, 0x18
    W32(c.esp + 0x4u, c.ecx);  // 005C7600 mov [esp+0x04], ecx
    W32(c.esp + 0x8u, c.edx);  // 005C7604 mov [esp+0x08], edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005C7608 movss [esp+0x2C], xmm0
    c.xmm[2] = c.xmm[0];  // 005C760E movaps xmm2, xmm0
loc_005C7611:
    c.ecx = R32(c.eax + 0x8B4u);  // 005C7611 mov ecx, [eax+0x8B4]
    c.esi = 0u;  // 005C7617 xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_005C76C5;  // 005C761B jle 0x005C76C5
    Push(c, c.edi);  // 005C7621 push edi
    goto loc_005C7630;  // 005C7622 jmp 0x005C7630
loc_005C7624:
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 005C7624 movss xmm2, dword ptr [esp+0x30]
    c.ebx = c.ebx;  // 005C762A lea ebx, [ebx]
loc_005C7630:
    c.ecx = R32(c.esp + 0x28u);  // 005C7630 mov ecx, [esp+0x28]
    c.xmm[1] = X86Xmm{};  // 005C7634 xorps xmm1, xmm1
    W32(c.esp + 0x24u, c.ecx);  // 005C7637 mov [esp+0x24], ecx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 005C763B movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EE38u));  // 005C7641 addss xmm0, [0x0083EE38]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005C7649 movss [esp+0x14], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005C764F movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 005C7655 movss xmm0, dword ptr [esp+0x2C]
    c.edi = c.eax + 0x8ACu;  // 005C765B lea edi, [eax+0x8AC]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 005C7661 movss [esp+0x08], xmm1
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 005C7667 movss [esp+0x0C], xmm1
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 005C766D movss [esp+0x10], xmm1
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005C7673 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 005C7679 movss [esp+0x1C], xmm2
    if (c.esi >= R32(c.edi + 0x8u)) {  // 005C7682 jb 0x005C7693
        c.eax = c.esi + 0x1u;  // 005C7684 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 005C7687 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 005C768A push ecx
        Push(c, c.eax);  // 005C768B push eax
        c.ecx = c.edi;  // 005C768C mov ecx, edi
        CallAt(c, 0x00015A90, 0x005C7693);  // 005C768E call 0x00015A90
    }
    c.edx = R32(c.edi);  // 005C7693 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005C7695 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 005C7698 mov eax, [eax]
    Push(c, 0x1u);  // 005C769A push 0x01
    c.ecx = c.esp + 0xCu;  // 005C769C lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C76A0 push ecx
    c.edx = c.esp + 0x1Cu;  // 005C76A1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005C76A5 push edx
    Push(c, c.eax);  // 005C76A6 push eax
    CallAt(c, R32(0x9226F8u), 0x005C76AD);  // 005C76A7 call [0x009226F8]
    c.eax = R32(0x921EBCu);  // 005C76AD mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005C76B2 mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x10u;  // 005C76B8 add esp, 0x10
    c.esi = c.esi + 1u;  // 005C76BB inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_005C7624;  // 005C76BE jl 0x005C7624
    c.edi = Pop(c);  // 005C76C4 pop edi
loc_005C76C5:
    c.esi = Pop(c);  // 005C76C5 pop esi
    c.esp = c.esp + 0x18u;  // 005C76C6 add esp, 0x18
    return Ret(c);  // 005C76C9 ret
}

// BroLvl_gela_BredaTurret_2 (005C79A0): the texts bm37_tripod, misc_turret, w_itmg; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x922304, 0x922584, 0x922548, 0x9225A4, 0x922590, 0x922928, 0x92216C; an SEH frame
void BroLvl_gela_BredaTurret_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C79A0 push 0xFFFFFFFF
    Push(c, 0x34F937u);  // 005C79A2 push 0x34F937
    c.eax = R32(c.fs_base);  // 005C79A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C79AD push eax
    W32(c.fs_base, c.esp);  // 005C79AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005C79B5 sub esp, 0x08
    Push(c, c.esi);  // 005C79B8 push esi
    Push(c, 0x808ABCu);  // 005C79B9 push 0x808ABC
    c.ecx = c.esp + 0x8u;  // 005C79BE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C79C7);  // 005C79C2 call 0x0011EB50
    Push(c, 0x839E8Cu);  // 005C79C7 push 0x839E8C
    c.ecx = c.esp + 0xCu;  // 005C79CC lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0x0u);  // 005C79D0 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011EB50, 0x005C79DD);  // 005C79D8 call 0x0011EB50
    Push(c, 0x0u);  // 005C79DD push 0x00
    c.ecx = c.esp + 0x38u;  // 005C79DF lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005C79E3 push ecx
    c.edx = c.esp + 0xCu;  // 005C79E4 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005C79E8 push edx
    c.ecx = c.esp + 0x30u;  // 005C79E9 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005C79ED push ecx
    Push(c, c.eax);  // 005C79EE push eax
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 005C79EF mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x922304u), 0x005C79FA);  // 005C79F4 call [0x00922304]
    c.esp = c.esp + 0x14u;  // 005C79FA add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005C79FD lea ecx, [esp+0x08]
    c.esi = c.eax;  // 005C7A01 mov esi, eax
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 005C7A03 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x005C7A0D);  // 005C7A08 call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 005C7A0D lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005C7A11 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C7A1E);  // 005C7A19 call 0x0011D640
    Push(c, 0x78DA62F2u);  // 005C7A1E push 0x78DA62F2
    Push(c, c.esi);  // 005C7A23 push esi
    CallAt(c, R32(0x922584u), 0x005C7A2A);  // 005C7A24 call [0x00922584]
    c.esp = c.esp + 0x8u;  // 005C7A2A add esp, 0x08
    Push(c, 0x808AA8u);  // 005C7A2D push 0x808AA8
    c.ecx = c.esp + 0x8u;  // 005C7A32 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C7A3B);  // 005C7A36 call 0x0011EB50
    Push(c, 0x0u);  // 005C7A3B push 0x00
    c.edx = c.esp + 0x8u;  // 005C7A3D lea edx, [esp+0x08]
    Push(c, c.edx);  // 005C7A41 push edx
    Push(c, c.esi);  // 005C7A42 push esi
    W32(c.esp + 0x20u, 0x2u);  // 005C7A43 mov dword ptr [esp+0x20], 0x02
    CallAt(c, R32(0x922548u), 0x005C7A51);  // 005C7A4B call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005C7A51 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 005C7A54 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005C7A58 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C7A65);  // 005C7A60 call 0x0011D640
    c.eax = R32(c.esp + 0x30u);  // 005C7A65 mov eax, [esp+0x30]
    Push(c, c.eax);  // 005C7A69 push eax
    Push(c, c.esi);  // 005C7A6A push esi
    CallAt(c, R32(0x9225A4u), 0x005C7A71);  // 005C7A6B call [0x009225A4]
    c.ecx = R32(c.esp + 0x28u);  // 005C7A71 mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 005C7A75 push ecx
    Push(c, c.esi);  // 005C7A76 push esi
    CallAt(c, R32(0x922590u), 0x005C7A7D);  // 005C7A77 call [0x00922590]
    Push(c, 0xCu);  // 005C7A7D push 0x0C
    CallAt(c, R32(0x922928u), 0x005C7A85);  // 005C7A7F call [0x00922928]
    c.esp = c.esp + 0x14u;  // 005C7A85 add esp, 0x14
    if (c.eax != 0) {  // 005C7A8A jz 0x005C7A9E
        W32(c.eax, 0x7F5BA0u);  // 005C7A8C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BD960u);  // 005C7A92 mov dword ptr [eax+0x04], 0x5BD960
        W32(c.eax + 0x8u, c.esi);  // 005C7A99 mov [eax+0x08], esi
        goto loc_005C7AA0;  // 005C7A9C jmp 0x005C7AA0
    }
    c.eax = 0u;  // 005C7A9E xor eax, eax
loc_005C7AA0:
    Push(c, 0x0u);  // 005C7AA0 push 0x00
    Push(c, c.eax);  // 005C7AA2 push eax
    Push(c, c.esi);  // 005C7AA3 push esi
    Push(c, 0x0u);  // 005C7AA4 push 0x00
    Push(c, 0x0u);  // 005C7AA6 push 0x00
    Push(c, 0x0u);  // 005C7AA8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005C7AB0);  // 005C7AAA call [0x0092216C]
    c.eax = R32(c.esp + 0x34u);  // 005C7AB0 mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x24u);  // 005C7AB4 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 005C7AB8 add esp, 0x18
    W32(c.eax, c.esi);  // 005C7ABB mov [eax], esi
    c.esi = Pop(c);  // 005C7ABD pop esi
    W32(c.fs_base, c.ecx);  // 005C7ABE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 005C7AC5 add esp, 0x14
    return Ret(c);  // 005C7AC8 ret
}

// BroLvl_gela_GenericHumanSetup (005C84F0): the generic_human anims set (0x9225F0, 0x9224C0); the texts generic_human; calls ScriptString_FromText, ScriptString_Release, DynArray_Resize; the script interface's 0x9225F0, 0x9224C0; an SEH frame
void BroLvl_gela_GenericHumanSetup(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005C84F0 push 0xFFFFFFFF
    Push(c, 0x34F9F7u);  // 005C84F2 push 0x34F9F7
    c.eax = R32(c.fs_base);  // 005C84F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C84FD push eax
    W32(c.fs_base, c.esp);  // 005C84FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 005C8505 sub esp, 0x1C
    Push(c, c.esi);  // 005C8508 push esi
    Push(c, 0x83A894u);  // 005C8509 push 0x83A894
    c.ecx = c.esp + 0x8u;  // 005C850E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C8517);  // 005C8512 call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005C8517 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005C851C mov eax, [eax+0x864]
    c.ecx = c.esp + 0x4u;  // 005C8522 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 005C8526 push ecx
    Push(c, c.eax);  // 005C8527 push eax
    W32(c.esp + 0x30u, 0x0u);  // 005C8528 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9225F0u), 0x005C8536);  // 005C8530 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 005C8536 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 005C8539 lea ecx, [esp+0x04]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 005C853D mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C854A);  // 005C8545 call 0x0011D640
    Push(c, 0x83A894u);  // 005C854A push 0x83A894
    c.ecx = c.esp + 0x8u;  // 005C854F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C8558);  // 005C8553 call 0x0011EB50
    c.edx = R32(0x921EBCu);  // 005C8558 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x8B8u);  // 005C855E mov eax, [edx+0x8B8]
    c.ecx = c.esp + 0x4u;  // 005C8564 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 005C8568 push ecx
    Push(c, c.eax);  // 005C8569 push eax
    W32(c.esp + 0x30u, 0x1u);  // 005C856A mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9225F0u), 0x005C8578);  // 005C8572 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 005C8578 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 005C857B lea ecx, [esp+0x04]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 005C857F mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C858C);  // 005C8587 call 0x0011D640
    Push(c, 0x83A894u);  // 005C858C push 0x83A894
    c.ecx = c.esp + 0x8u;  // 005C8591 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005C859A);  // 005C8595 call 0x0011EB50
    c.esi = R32(0x921EBCu);  // 005C859A mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x878u);  // 005C85A0 mov eax, [esi+0x878]
    c.esi = c.esi + 0x870u;  // 005C85A6 add esi, 0x870
    ua = c.eax;
    W32(c.esp + 0x28u, 0x2u);  // 005C85AE mov dword ptr [esp+0x28], 0x02
    if (int32_t(ua) == 0) {  // 005C85B6 jnbe 0x005C85C3
        Push(c, 0x4u);  // 005C85B8 push 0x04
        Push(c, 0x1u);  // 005C85BA push 0x01
        c.ecx = c.esi;  // 005C85BC mov ecx, esi
        CallAt(c, 0x00015A90, 0x005C85C3);  // 005C85BE call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005C85C3 mov esi, [esi]
    c.esi = R32(c.esi);  // 005C85C5 mov esi, [esi]
    c.edx = c.esp + 0x4u;  // 005C85C7 lea edx, [esp+0x04]
    Push(c, c.edx);  // 005C85CB push edx
    Push(c, c.esi);  // 005C85CC push esi
    CallAt(c, R32(0x9225F0u), 0x005C85D3);  // 005C85CD call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 005C85D3 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 005C85D6 lea ecx, [esp+0x04]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 005C85DA mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C85E7);  // 005C85E2 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 005C85E7 xorps xmm0, xmm0
    c.eax = R32(0x8C983Cu);  // 005C85EA mov eax, [0x008C983C]
    LoadSS(c, 1, R32(0x80A36Cu));  // 005C85EF movss xmm1, dword ptr [0x0080A36C]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 005C85F7 movss [esp+0x08], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005C85FD movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x80A368u));  // 005C8603 movss xmm0, dword ptr [0x0080A368]
    Push(c, c.eax);  // 005C860B push eax
    c.eax = R32(0x921EBCu);  // 005C860C mov eax, [0x00921EBC]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005C8611 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x7F4DD4u));  // 005C8617 movss xmm0, dword ptr [0x007F4DD4]
    c.ecx = c.esp + 0xCu;  // 005C861F lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005C8623 push ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 005C8624 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x80A364u));  // 005C862A movss xmm0, dword ptr [0x0080A364]
    c.edx = c.esp + 0x1Cu;  // 005C8632 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005C8636 push edx
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 005C8637 movss [esp+0x18], xmm1
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005C863D movss [esp+0x28], xmm0
    c.ecx = R32(c.eax + 0x864u);  // 005C8643 mov ecx, [eax+0x864]
    Push(c, 0x54E3B2B6u);  // 005C8649 push 0x54E3B2B6
    Push(c, c.ecx);  // 005C864E push ecx
    CallAt(c, R32(0x9224C0u), 0x005C8655);  // 005C864F call [0x009224C0]
    c.ecx = R32(c.esp + 0x34u);  // 005C8655 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x14u;  // 005C8659 add esp, 0x14
    c.esi = Pop(c);  // 005C865C pop esi
    W32(c.fs_base, c.ecx);  // 005C865D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 005C8664 add esp, 0x28
    return Ret(c);  // 005C8667 ret
}

// BroLvl_gela_FriendlyChain510 (005CEFC9): a piece of FUN_005ced20 (+0x2A9); the friendly chain 510 set; the texts 510; calls DynArray_Resize, ScriptString_FromText, BroLvl_gela_SetFriendlyChain; the script interface's 0x9223A0; a loop
void BroLvl_gela_FriendlyChain510(X86Context& c) {
    c.esp = c.esp;  // 005CEFC9 lea esp, [esp]
loc_005CEFD0:
    c.edi = c.eax + 0x8ACu;  // 005CEFD0 lea edi, [eax+0x8AC]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 005CEFD9 jb 0x005CEFEA
        c.eax = c.esi + 0x1u;  // 005CEFDB lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 005CEFDE lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 005CEFE1 push ecx
        Push(c, c.eax);  // 005CEFE2 push eax
        c.ecx = c.edi;  // 005CEFE3 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005CEFEA);  // 005CEFE5 call 0x00015A90
    }
    c.edx = R32(c.edi);  // 005CEFEA mov edx, [edi]
    Push(c, 0x0u);  // 005CEFEC push 0x00
    c.eax = c.edx + c.esi * 4;  // 005CEFEE lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 005CEFF1 mov eax, [eax]
    Push(c, 0x0u);  // 005CEFF3 push 0x00
    Push(c, 0x0u);  // 005CEFF5 push 0x00
    Push(c, c.eax);  // 005CEFF7 push eax
    CallAt(c, R32(0x9223A0u), 0x005CEFFE);  // 005CEFF8 call [0x009223A0]
    c.eax = R32(0x921EBCu);  // 005CEFFE mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005CF003 mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x10u;  // 005CF009 add esp, 0x10
    c.esi = c.esi + 1u;  // 005CF00C inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_005CEFD0;  // 005CF00F jl 0x005CEFD0
    Push(c, c.ecx);  // 005CF011 push ecx
    c.ecx = c.esp;  // 005CF012 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 005CF014 mov [esp+0x0C], esp
    Push(c, 0x80AE2Cu);  // 005CF018 push 0x80AE2C
    CallAt(c, 0x0011EB50, 0x005CF022);  // 005CF01D call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005CF027);  // 005CF022 call 0x005BD570
    c.ecx = R32(c.esp + 0x14u);  // 005CF027 mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 005CF02B add esp, 0x04
    c.edi = Pop(c);  // 005CF02E pop edi
    W32(c.fs_base, c.ecx);  // 005CF02F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005CF036 pop esi
    c.esp = c.esp + 0x14u;  // 005CF037 add esp, 0x14
    return Ret(c);  // 005CF03A ret
}

// BroLvl_gela_FriendlyChainTriggers (005CF5F0): the trigger_friendlychain triggers read and their chain field checked; the texts trigger_friendlychain; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, ScrField_hce29c482_IsDefined, ScrHandle_GetString2C28, Scr_Free; the script interface's 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_gela_FriendlyChainTriggers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005CF5F0 push 0xFFFFFFFF
    Push(c, 0x3501D9u);  // 005CF5F2 push 0x3501D9
    c.eax = R32(c.fs_base);  // 005CF5F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005CF5FD push eax
    W32(c.fs_base, c.esp);  // 005CF5FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 005CF605 sub esp, 0x18
    Push(c, c.ebx);  // 005CF608 push ebx
    Push(c, c.ebp);  // 005CF609 push ebp
    c.ebx = 0u;  // 005CF60A xor ebx, ebx
    Push(c, c.esi);  // 005CF60C push esi
    Push(c, c.edi);  // 005CF60D push edi
    W32(c.esp + 0x1Cu, c.ebx);  // 005CF60E mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 005CF612 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 005CF616 mov [esp+0x24], ebx
    Push(c, 0x839E3Cu);  // 005CF61A push 0x839E3C
    c.ecx = c.esp + 0x18u;  // 005CF61F lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 005CF623 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x005CF62C);  // 005CF627 call 0x0011EB50
    Push(c, c.ebx);  // 005CF62C push ebx
    c.ecx = c.esp + 0x20u;  // 005CF62D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005CF631 push ecx
    c.eax = 0xA106E9BDu;  // 005CF632 mov eax, 0xA106E9BD
    Push(c, c.eax);  // 005CF637 push eax
    c.edx = c.esp + 0x20u;  // 005CF638 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005CF63C push edx
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 005CF63D mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011F5D0, 0x005CF647);  // 005CF642 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005CF647 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005CF64A lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 005CF64E mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x005CF657);  // 005CF652 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 005CF657 mov ecx, [esp+0x24]
    c.eax = 0u;  // 005CF65B xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005CF65F setnle al
    if (c.eax == c.ebx) goto loc_005CF7C8;  // 005CF664 jz 0x005CF7C8
    c.edi = 0u;  // 005CF66A xor edi, edi
    c.esi = 0x1u;  // 005CF66C mov esi, 0x01
loc_005CF671:
    c.ebp = c.esi - 0x1u;  // 005CF671 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 005CF676 jnb 0x005CF680
        c.eax = R32(c.esp + 0x1Cu);  // 005CF678 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 005CF67C add eax, edi
        goto loc_005CF695;  // 005CF67E jmp 0x005CF695
    }
    c.ecx = c.esi + 0x3u;  // 005CF680 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CF683 push ecx
    Push(c, c.esi);  // 005CF684 push esi
    c.ecx = c.esp + 0x24u;  // 005CF685 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005CF68E);  // 005CF689 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 005CF68E mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 005CF692 lea eax, [edi+edx*1]
loc_005CF695:
    c.eax = R32(c.eax);  // 005CF695 mov eax, [eax]
    Push(c, c.ecx);  // 005CF697 push ecx
    c.ecx = c.esp;  // 005CF698 mov ecx, esp
    W32(c.ecx, c.eax);  // 005CF69A mov [ecx], eax
    c.ecx = c.esp + 0x17u;  // 005CF69C lea ecx, [esp+0x17]
    W32(c.esp + 0x1Cu, c.esp);  // 005CF6A0 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 005CF6A4 push ecx
    CallAt(c, 0x0018F8D0, 0x005CF6AA);  // 005CF6A5 call 0x0018F8D0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005CF6AA mov cl, byte ptr [eax]
    c.eax = R32(c.esp + 0x2Cu);  // 005CF6AC mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 005CF6B0 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_005CF712;  // 005CF6B5 jz 0x005CF712
    if (c.ebp < c.eax) {  // 005CF6B9 jnb 0x005CF6C4
        c.edx = R32(c.esp + 0x1Cu);  // 005CF6BB mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 005CF6BF lea eax, [edi+edx*1]
        goto loc_005CF6D9;  // 005CF6C2 jmp 0x005CF6D9
    }
    c.eax = c.esi + 0x3u;  // 005CF6C4 lea eax, [esi+0x03]
    Push(c, c.eax);  // 005CF6C7 push eax
    Push(c, c.esi);  // 005CF6C8 push esi
    c.ecx = c.esp + 0x24u;  // 005CF6C9 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005CF6D2);  // 005CF6CD call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 005CF6D2 mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 005CF6D6 lea eax, [edi+ecx*1]
loc_005CF6D9:
    c.ebp = R32(c.eax);  // 005CF6D9 mov ebp, [eax]
    Push(c, 0xCu);  // 005CF6DB push 0x0C
    CallAt(c, R32(0x922928u), 0x005CF6E3);  // 005CF6DD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005CF6E3 add esp, 0x04
    if (c.eax != c.ebx) {  // 005CF6E8 jz 0x005CF705
        Push(c, c.ebx);  // 005CF6EA push ebx
        Push(c, c.eax);  // 005CF6EB push eax
        Push(c, c.ebp);  // 005CF6EC push ebp
        Push(c, c.ebx);  // 005CF6ED push ebx
        Push(c, c.ebx);  // 005CF6EE push ebx
        W32(c.eax, 0x7F5BA0u);  // 005CF6EF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C0030u);  // 005CF6F5 mov dword ptr [eax+0x04], 0x5C0030
        W32(c.eax + 0x8u, c.ebp);  // 005CF6FC mov [eax+0x08], ebp
        Push(c, c.ebx);  // 005CF6FF push ebx
        goto loc_005CF7A1;  // 005CF700 jmp 0x005CF7A1
    }
    Push(c, c.ebx);  // 005CF705 push ebx
    c.eax = 0u;  // 005CF706 xor eax, eax
    Push(c, c.eax);  // 005CF708 push eax
    Push(c, c.ebp);  // 005CF709 push ebp
    Push(c, c.ebx);  // 005CF70A push ebx
    Push(c, c.ebx);  // 005CF70B push ebx
    Push(c, c.ebx);  // 005CF70C push ebx
    goto loc_005CF7A1;  // 005CF70D jmp 0x005CF7A1
loc_005CF712:
    if (c.ebp < c.eax) {  // 005CF714 jnb 0x005CF71F
        c.edx = R32(c.esp + 0x1Cu);  // 005CF716 mov edx, [esp+0x1C]
        c.ecx = c.edi + c.edx * 1;  // 005CF71A lea ecx, [edi+edx*1]
        goto loc_005CF733;  // 005CF71D jmp 0x005CF733
    }
    c.eax = c.esi + 0x3u;  // 005CF71F lea eax, [esi+0x03]
    Push(c, c.eax);  // 005CF722 push eax
    Push(c, c.esi);  // 005CF723 push esi
    c.ecx = c.esp + 0x24u;  // 005CF724 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005CF72D);  // 005CF728 call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 005CF72D mov ecx, [esp+0x1C]
    c.ecx = c.ecx + c.edi;  // 005CF731 add ecx, edi
loc_005CF733:
    c.edx = c.esp + 0x14u;  // 005CF733 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005CF737 push edx
    CallAt(c, 0x0011A0D0, 0x005CF73D);  // 005CF738 call 0x0011A0D0
    ua = R32(c.eax); ub = c.ebx;
    c.ecx = c.esp + 0x14u;  // 005CF73F lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 005CF743 setnz bl
    CallAt(c, 0x0011D640, 0x005CF74B);  // 005CF746 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_005CF7AA;  // 005CF74D jz 0x005CF7AA
    if (c.ebp < R32(c.esp + 0x24u)) {  // 005CF753 jnb 0x005CF75D
        c.eax = R32(c.esp + 0x1Cu);  // 005CF755 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 005CF759 add eax, edi
        goto loc_005CF772;  // 005CF75B jmp 0x005CF772
    }
    c.ecx = c.esi + 0x3u;  // 005CF75D lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005CF760 push ecx
    Push(c, c.esi);  // 005CF761 push esi
    c.ecx = c.esp + 0x24u;  // 005CF762 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x005CF76B);  // 005CF766 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 005CF76B mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 005CF76F lea eax, [edi+edx*1]
loc_005CF772:
    c.ebp = R32(c.eax);  // 005CF772 mov ebp, [eax]
    Push(c, 0xCu);  // 005CF774 push 0x0C
    CallAt(c, R32(0x922928u), 0x005CF77C);  // 005CF776 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005CF77C add esp, 0x04
    if (c.eax != 0) {  // 005CF781 jz 0x005CF795
        W32(c.eax, 0x7F5BA0u);  // 005CF783 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C0030u);  // 005CF789 mov dword ptr [eax+0x04], 0x5C0030
        W32(c.eax + 0x8u, c.ebp);  // 005CF790 mov [eax+0x08], ebp
        goto loc_005CF797;  // 005CF793 jmp 0x005CF797
    }
    c.eax = 0u;  // 005CF795 xor eax, eax
loc_005CF797:
    Push(c, 0x0u);  // 005CF797 push 0x00
    Push(c, c.eax);  // 005CF799 push eax
    Push(c, c.ebp);  // 005CF79A push ebp
    Push(c, 0x0u);  // 005CF79B push 0x00
    Push(c, 0x0u);  // 005CF79D push 0x00
    Push(c, 0x0u);  // 005CF79F push 0x00
loc_005CF7A1:
    CallAt(c, R32(0x92216Cu), 0x005CF7A7);  // 005CF7A1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005CF7A7 add esp, 0x18
loc_005CF7AA:
    c.ecx = R32(c.esp + 0x24u);  // 005CF7AA mov ecx, [esp+0x24]
    c.esi = c.esi + 1u;  // 005CF7AE inc esi
    c.edx = 0u;  // 005CF7AF xor edx, edx
    c.eax = c.esi - 0x1u;  // 005CF7B1 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005CF7B4 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005CF7B9 setl dl
    c.ebx = 0u;  // 005CF7BC xor ebx, ebx
    c.eax = c.edx;  // 005CF7BE mov eax, edx
    if (c.eax != c.ebx) goto loc_005CF671;  // 005CF7C2 jnz 0x005CF671
loc_005CF7C8:
    c.eax = R32(c.esp + 0x1Cu);  // 005CF7C8 mov eax, [esp+0x1C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 005CF7CE mov dword ptr [esp+0x30], 0xFFFFFFFF
    if (ua != ub) {  // 005CF7D6 jz 0x005CF7E1
        Push(c, c.eax);  // 005CF7D8 push eax
        CallAt(c, 0x002F5E10, 0x005CF7DE);  // 005CF7D9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005CF7DE add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 005CF7E1 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 005CF7E5 pop edi
    c.esi = Pop(c);  // 005CF7E6 pop esi
    c.ebp = Pop(c);  // 005CF7E7 pop ebp
    W32(c.fs_base, c.ecx);  // 005CF7E8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005CF7EF pop ebx
    c.esp = c.esp + 0x24u;  // 005CF7F0 add esp, 0x24
    return Ret(c);  // 005CF7F3 ret
}

// BroLvl_gela_Event8Searchlight (005D1030): the texts pos_event8_searchlight, angle_offset, angle_offset1; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, ScrHandle_GetString2C28, ScriptString_Equals, Scr_Free; the script interface's 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_gela_Event8Searchlight(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005D1030 push 0xFFFFFFFF
    Push(c, 0x3504F1u);  // 005D1032 push 0x3504F1
    c.eax = R32(c.fs_base);  // 005D1037 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D103D push eax
    W32(c.fs_base, c.esp);  // 005D103E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 005D1045 sub esp, 0x24
    Push(c, c.ebx);  // 005D1048 push ebx
    c.ebx = 0u;  // 005D1049 xor ebx, ebx
    W32(c.esp + 0x8u, c.ebx);  // 005D104B mov [esp+0x08], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 005D104F mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 005D1053 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 005D1057 mov [esp+0x24], ebx
    Push(c, 0x80B250u);  // 005D105B push 0x80B250
    c.ecx = c.esp + 0x10u;  // 005D1060 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.ebx);  // 005D1064 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x005D106D);  // 005D1068 call 0x0011EB50
    Push(c, c.ebx);  // 005D106D push ebx
    c.ecx = c.esp + 0x20u;  // 005D106E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005D1072 push ecx
    c.eax = 0x2D36ED4Eu;  // 005D1073 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005D1078 push eax
    c.edx = c.esp + 0x18u;  // 005D1079 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005D107D push edx
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 005D107E mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011F5D0, 0x005D1088);  // 005D1083 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005D1088 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005D108B lea ecx, [esp+0x0C]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 005D108F mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x005D1098);  // 005D1093 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 005D1098 mov ecx, [esp+0x24]
    c.eax = 0u;  // 005D109C xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 005D10A0 setnle al
    if (c.eax == c.ebx) goto loc_005D1356;  // 005D10A5 jz 0x005D1356
    Push(c, c.ebp);  // 005D10AB push ebp
    Push(c, c.esi);  // 005D10AC push esi
    Push(c, c.edi);  // 005D10AD push edi
    c.ebp = 0u;  // 005D10AE xor ebp, ebp
    c.edi = 0x1u;  // 005D10B0 mov edi, 0x01
loc_005D10B5:
    c.esi = c.edi - 0x1u;  // 005D10B5 lea esi, [edi-0x01]
    if (c.esi < c.ecx) {  // 005D10BA jnb 0x005D10C5
        c.eax = R32(c.esp + 0x28u);  // 005D10BC mov eax, [esp+0x28]
        c.ecx = c.eax + c.ebp * 1;  // 005D10C0 lea ecx, [eax+ebp*1]
        goto loc_005D10DA;  // 005D10C3 jmp 0x005D10DA
    }
    c.ecx = c.edi + 0x3u;  // 005D10C5 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 005D10C8 push ecx
    Push(c, c.edi);  // 005D10C9 push edi
    c.ecx = c.esp + 0x30u;  // 005D10CA lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x005D10D3);  // 005D10CE call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 005D10D3 mov edx, [esp+0x28]
    c.ecx = c.edx + c.ebp * 1;  // 005D10D7 lea ecx, [edx+ebp*1]
loc_005D10DA:
    c.eax = c.esp + 0x1Cu;  // 005D10DA lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005D10DE push eax
    CallAt(c, 0x0011A0D0, 0x005D10E4);  // 005D10DF call 0x0011A0D0
    c.edx = R32(c.esp + 0x14u);  // 005D10E4 mov edx, [esp+0x14]
    c.ecx = R32(c.eax);  // 005D10E8 mov ecx, [eax]
    c.edx = c.edx | 0x1u;  // 005D10EA or edx, 0x01
    ua = c.ecx; ub = c.ebx;
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 005D10EF mov byte ptr [esp+0x3C], 0x02
    W32(c.esp + 0x14u, c.edx);  // 005D10F4 mov [esp+0x14], edx
    if (ua == ub) goto loc_005D1150;  // 005D10F8 jz 0x005D1150
    if (c.esi < R32(c.esp + 0x30u)) {  // 005D10FE jnb 0x005D1108
        c.ecx = R32(c.esp + 0x28u);  // 005D1100 mov ecx, [esp+0x28]
        c.ecx = c.ecx + c.ebp;  // 005D1104 add ecx, ebp
        goto loc_005D111D;  // 005D1106 jmp 0x005D111D
    }
    c.edx = c.edi + 0x3u;  // 005D1108 lea edx, [edi+0x03]
    Push(c, c.edx);  // 005D110B push edx
    Push(c, c.edi);  // 005D110C push edi
    c.ecx = c.esp + 0x30u;  // 005D110D lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x005D1116);  // 005D1111 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 005D1116 mov eax, [esp+0x28]
    c.ecx = c.eax + c.ebp * 1;  // 005D111A lea ecx, [eax+ebp*1]
loc_005D111D:
    c.edx = c.esp + 0x18u;  // 005D111D lea edx, [esp+0x18]
    Push(c, c.edx);  // 005D1121 push edx
    CallAt(c, 0x0011A0D0, 0x005D1127);  // 005D1122 call 0x0011A0D0
    c.edx = R32(c.esp + 0x14u);  // 005D1127 mov edx, [esp+0x14]
    c.edx = c.edx | 0x2u;  // 005D112B or edx, 0x02
    Push(c, 0x80B240u);  // 005D112E push 0x80B240
    Push(c, c.eax);  // 005D1133 push eax
    W32(c.esp + 0x44u, 0x3u);  // 005D1134 mov dword ptr [esp+0x44], 0x03
    W32(c.esp + 0x1Cu, c.edx);  // 005D113C mov [esp+0x1C], edx
    CallAt(c, 0x0011D7C0, 0x005D1145);  // 005D1140 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 005D1145 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_005D1150;  // 005D114A jz 0x005D1150
    SetLow8(c.ebx, 0x1u);  // 005D114C mov bl, 0x01
    goto loc_005D1152;  // 005D114E jmp 0x005D1152
loc_005D1150:
    SetLow8(c.ebx, 0u);  // 005D1150 xor bl, bl
loc_005D1152:
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x2u;
    W32(c.esp + 0x3Cu, 0x2u);  // 005D1157 mov dword ptr [esp+0x3C], 0x02
    if ((ua & ub) != 0) {  // 005D115F jz 0x005D1175
        c.eax = R32(c.esp + 0x14u);  // 005D1161 mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFDu;  // 005D1165 and eax, 0xFFFFFFFD
        c.ecx = c.esp + 0x18u;  // 005D1168 lea ecx, [esp+0x18]
        W32(c.esp + 0x14u, c.eax);  // 005D116C mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x005D1175);  // 005D1170 call 0x0011D640
    }
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x1u;
    W32(c.esp + 0x3Cu, 0x0u);  // 005D117A mov dword ptr [esp+0x3C], 0x00
    if ((ua & ub) != 0) {  // 005D1182 jz 0x005D1198
        c.eax = R32(c.esp + 0x14u);  // 005D1184 mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFEu;  // 005D1188 and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x1Cu;  // 005D118B lea ecx, [esp+0x1C]
        W32(c.esp + 0x14u, c.eax);  // 005D118F mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x005D1198);  // 005D1193 call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_005D11F7;  // 005D119A jz 0x005D11F7
    if (c.esi < R32(c.esp + 0x30u)) {  // 005D11A0 jnb 0x005D11AA
        c.eax = R32(c.esp + 0x28u);  // 005D11A2 mov eax, [esp+0x28]
        c.eax = c.eax + c.ebp;  // 005D11A6 add eax, ebp
        goto loc_005D11BF;  // 005D11A8 jmp 0x005D11BF
    }
    c.ecx = c.edi + 0x3u;  // 005D11AA lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 005D11AD push ecx
    Push(c, c.edi);  // 005D11AE push edi
    c.ecx = c.esp + 0x30u;  // 005D11AF lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x005D11B8);  // 005D11B3 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 005D11B8 mov edx, [esp+0x28]
    c.eax = c.edx + c.ebp * 1;  // 005D11BC lea eax, [edx+ebp*1]
loc_005D11BF:
    c.esi = R32(c.eax);  // 005D11BF mov esi, [eax]
    Push(c, 0xCu);  // 005D11C1 push 0x0C
    CallAt(c, R32(0x922928u), 0x005D11C9);  // 005D11C3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D11C9 add esp, 0x04
    if (c.eax != 0) {  // 005D11CE jz 0x005D11E2
        W32(c.eax, 0x7F5BA0u);  // 005D11D0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C0D90u);  // 005D11D6 mov dword ptr [eax+0x04], 0x5C0D90
        W32(c.eax + 0x8u, c.esi);  // 005D11DD mov [eax+0x08], esi
        goto loc_005D11E4;  // 005D11E0 jmp 0x005D11E4
    }
    c.eax = 0u;  // 005D11E2 xor eax, eax
loc_005D11E4:
    Push(c, 0x0u);  // 005D11E4 push 0x00
    Push(c, c.eax);  // 005D11E6 push eax
    Push(c, c.esi);  // 005D11E7 push esi
    Push(c, 0x0u);  // 005D11E8 push 0x00
    Push(c, 0x0u);  // 005D11EA push 0x00
    Push(c, 0x0u);  // 005D11EC push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D11F4);  // 005D11EE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005D11F4 add esp, 0x18
loc_005D11F7:
    c.eax = R32(c.esp + 0x30u);  // 005D11F7 mov eax, [esp+0x30]
    c.esi = c.edi - 0x1u;  // 005D11FB lea esi, [edi-0x01]
    if (c.esi < c.eax) {  // 005D1200 jnb 0x005D120B
        c.eax = R32(c.esp + 0x28u);  // 005D1202 mov eax, [esp+0x28]
        c.ecx = c.eax + c.ebp * 1;  // 005D1206 lea ecx, [eax+ebp*1]
        goto loc_005D1220;  // 005D1209 jmp 0x005D1220
    }
    c.ecx = c.edi + 0x3u;  // 005D120B lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 005D120E push ecx
    Push(c, c.edi);  // 005D120F push edi
    c.ecx = c.esp + 0x30u;  // 005D1210 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x005D1219);  // 005D1214 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 005D1219 mov edx, [esp+0x28]
    c.ecx = c.edx + c.ebp * 1;  // 005D121D lea ecx, [edx+ebp*1]
loc_005D1220:
    c.eax = c.esp + 0x24u;  // 005D1220 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005D1224 push eax
    CallAt(c, 0x0011A0D0, 0x005D122A);  // 005D1225 call 0x0011A0D0
    c.ebx = R32(c.esp + 0x14u);  // 005D122A mov ebx, [esp+0x14]
    c.ecx = R32(c.eax);  // 005D122E mov ecx, [eax]
    c.ebx = c.ebx | 0x4u;  // 005D1230 or ebx, 0x04
    ua = c.ecx;
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 005D1235 mov byte ptr [esp+0x3C], 0x04
    W32(c.esp + 0x14u, c.ebx);  // 005D123A mov [esp+0x14], ebx
    if (ua == 0) goto loc_005D1293;  // 005D123E jz 0x005D1293
    if (c.esi < R32(c.esp + 0x30u)) {  // 005D1244 jnb 0x005D124E
        c.ecx = R32(c.esp + 0x28u);  // 005D1246 mov ecx, [esp+0x28]
        c.ecx = c.ecx + c.ebp;  // 005D124A add ecx, ebp
        goto loc_005D1263;  // 005D124C jmp 0x005D1263
    }
    c.edx = c.edi + 0x3u;  // 005D124E lea edx, [edi+0x03]
    Push(c, c.edx);  // 005D1251 push edx
    Push(c, c.edi);  // 005D1252 push edi
    c.ecx = c.esp + 0x30u;  // 005D1253 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x005D125C);  // 005D1257 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 005D125C mov eax, [esp+0x28]
    c.ecx = c.eax + c.ebp * 1;  // 005D1260 lea ecx, [eax+ebp*1]
loc_005D1263:
    c.edx = c.esp + 0x20u;  // 005D1263 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005D1267 push edx
    CallAt(c, 0x0011A0D0, 0x005D126D);  // 005D1268 call 0x0011A0D0
    Push(c, 0x80B230u);  // 005D126D push 0x80B230
    c.ebx = c.ebx | 0x8u;  // 005D1272 or ebx, 0x08
    Push(c, c.eax);  // 005D1275 push eax
    W32(c.esp + 0x44u, 0x5u);  // 005D1276 mov dword ptr [esp+0x44], 0x05
    W32(c.esp + 0x1Cu, c.ebx);  // 005D127E mov [esp+0x1C], ebx
    CallAt(c, 0x0011D7C0, 0x005D1287);  // 005D1282 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 005D1287 add esp, 0x08
    ua = (c.eax & 0xFF);
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 005D128C mov byte ptr [esp+0x13], 0x01
    if (ua != 0) goto loc_005D1298;  // 005D1291 jnz 0x005D1298
loc_005D1293:
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 005D1293 mov byte ptr [esp+0x13], 0x00
loc_005D1298:
    ua = (c.ebx & 0xFF); ub = 0x8u;
    W32(c.esp + 0x3Cu, 0x4u);  // 005D129B mov dword ptr [esp+0x3C], 0x04
    if ((ua & ub) != 0) {  // 005D12A3 jz 0x005D12B5
        c.ebx = c.ebx & 0xFFFFFFF7u;  // 005D12A5 and ebx, 0xFFFFFFF7
        c.ecx = c.esp + 0x20u;  // 005D12A8 lea ecx, [esp+0x20]
        W32(c.esp + 0x14u, c.ebx);  // 005D12AC mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x005D12B5);  // 005D12B0 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x4u;
    W32(c.esp + 0x3Cu, 0x0u);  // 005D12B8 mov dword ptr [esp+0x3C], 0x00
    if ((ua & ub) != 0) {  // 005D12C0 jz 0x005D12D2
        c.ebx = c.ebx & 0xFFFFFFFBu;  // 005D12C2 and ebx, 0xFFFFFFFB
        c.ecx = c.esp + 0x24u;  // 005D12C5 lea ecx, [esp+0x24]
        W32(c.esp + 0x14u, c.ebx);  // 005D12C9 mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x005D12D2);  // 005D12CD call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 005D12D2 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_005D1335;  // 005D12D8 jz 0x005D1335
    if (c.esi < R32(c.esp + 0x30u)) {  // 005D12DE jnb 0x005D12E8
        c.eax = R32(c.esp + 0x28u);  // 005D12E0 mov eax, [esp+0x28]
        c.eax = c.eax + c.ebp;  // 005D12E4 add eax, ebp
        goto loc_005D12FD;  // 005D12E6 jmp 0x005D12FD
    }
    c.ecx = c.edi + 0x3u;  // 005D12E8 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 005D12EB push ecx
    Push(c, c.edi);  // 005D12EC push edi
    c.ecx = c.esp + 0x30u;  // 005D12ED lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x005D12F6);  // 005D12F1 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 005D12F6 mov edx, [esp+0x28]
    c.eax = c.edx + c.ebp * 1;  // 005D12FA lea eax, [edx+ebp*1]
loc_005D12FD:
    c.esi = R32(c.eax);  // 005D12FD mov esi, [eax]
    Push(c, 0xCu);  // 005D12FF push 0x0C
    CallAt(c, R32(0x922928u), 0x005D1307);  // 005D1301 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D1307 add esp, 0x04
    if (c.eax != 0) {  // 005D130C jz 0x005D1320
        W32(c.eax, 0x7F5BA0u);  // 005D130E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C0E70u);  // 005D1314 mov dword ptr [eax+0x04], 0x5C0E70
        W32(c.eax + 0x8u, c.esi);  // 005D131B mov [eax+0x08], esi
        goto loc_005D1322;  // 005D131E jmp 0x005D1322
    }
    c.eax = 0u;  // 005D1320 xor eax, eax
loc_005D1322:
    Push(c, 0x0u);  // 005D1322 push 0x00
    Push(c, c.eax);  // 005D1324 push eax
    Push(c, c.esi);  // 005D1325 push esi
    Push(c, 0x0u);  // 005D1326 push 0x00
    Push(c, 0x0u);  // 005D1328 push 0x00
    Push(c, 0x0u);  // 005D132A push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D1332);  // 005D132C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005D1332 add esp, 0x18
loc_005D1335:
    c.ecx = R32(c.esp + 0x30u);  // 005D1335 mov ecx, [esp+0x30]
    c.edi = c.edi + 1u;  // 005D1339 inc edi
    c.edx = 0u;  // 005D133A xor edx, edx
    c.eax = c.edi - 0x1u;  // 005D133C lea eax, [edi-0x01]
    c.ebp = c.ebp + 0x4u;  // 005D133F add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005D1344 setl dl
    c.ebx = 0u;  // 005D1347 xor ebx, ebx
    c.eax = c.edx;  // 005D1349 mov eax, edx
    if (c.eax != 0) goto loc_005D10B5;  // 005D134D jnz 0x005D10B5
    c.edi = Pop(c);  // 005D1353 pop edi
    c.esi = Pop(c);  // 005D1354 pop esi
    c.ebp = Pop(c);  // 005D1355 pop ebp
loc_005D1356:
    c.eax = R32(c.esp + 0x1Cu);  // 005D1356 mov eax, [esp+0x1C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 005D135C mov dword ptr [esp+0x30], 0xFFFFFFFF
    c.ebx = Pop(c);  // 005D1364 pop ebx
    if (ua != ub) {  // 005D1365 jz 0x005D1370
        Push(c, c.eax);  // 005D1367 push eax
        CallAt(c, 0x002F5E10, 0x005D136D);  // 005D1368 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D136D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 005D1370 mov ecx, [esp+0x24]
    W32(c.fs_base, c.ecx);  // 005D1374 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x30u;  // 005D137B add esp, 0x30
    return Ret(c);  // 005D137E ret
}

// BroLvl_gela_Event9cScene_Chain1000 (005D369D): a piece of BroLvl_gela_Event9cScene (+0x65D); the friendly chain 1000 part of BroLvl_gela_Event9cScene; the texts 1000; calls DynArray_Resize, ScriptString_FromText, BroLvl_gela_SetFriendlyChain; the script interface's 0x922210, 0x922DF4, 0x92268C, 0x922928, 0x92216C; a loop
void BroLvl_gela_Event9cScene_Chain1000(X86Context& c) {
    c.ecx = c.ecx;  // 005D369D lea ecx, [ecx]
loc_005D36A0:
    c.edi = c.eax + 0x8ACu;  // 005D36A0 lea edi, [eax+0x8AC]
    c.eax = R32(c.edi + 0x8u);  // 005D36A6 mov eax, [edi+0x08]
    c.ebx = c.esi - 0x1u;  // 005D36A9 lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 005D36AE jb 0x005D36BC
        c.eax = c.esi + 0x3u;  // 005D36B0 lea eax, [esi+0x03]
        Push(c, c.eax);  // 005D36B3 push eax
        Push(c, c.esi);  // 005D36B4 push esi
        c.ecx = c.edi;  // 005D36B5 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005D36BC);  // 005D36B7 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005D36BC mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 005D36BE add eax, ebp
    c.eax = R32(c.eax);  // 005D36C0 mov eax, [eax]
    Push(c, c.eax);  // 005D36C2 push eax
    CallAt(c, R32(0x922210u), 0x005D36C9);  // 005D36C3 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005D36C9 add esp, 0x04
    if (c.eax != 0) {  // 005D36CE jz 0x005D3747
        c.edi = R32(0x921EBCu);  // 005D36D0 mov edi, [0x00921EBC]
        c.eax = R32(c.edi + 0x8B4u);  // 005D36D6 mov eax, [edi+0x8B4]
        c.edi = c.edi + 0x8ACu;  // 005D36DC add edi, 0x8AC
        if (c.ebx >= c.eax) {  // 005D36E4 jb 0x005D36F2
            c.ecx = c.esi + 0x3u;  // 005D36E6 lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 005D36E9 push ecx
            Push(c, c.esi);  // 005D36EA push esi
            c.ecx = c.edi;  // 005D36EB mov ecx, edi
            CallAt(c, 0x00015A90, 0x005D36F2);  // 005D36ED call 0x00015A90
        }
        c.eax = R32(c.edi);  // 005D36F2 mov eax, [edi]
        c.edx = R32(c.eax + c.ebp * 1);  // 005D36F4 mov edx, [eax+ebp*1]
        c.eax = c.eax + c.ebp;  // 005D36F7 add eax, ebp
        Push(c, 0x41800000u);  // 005D36F9 push 0x41800000
        Push(c, c.edx);  // 005D36FE push edx
        CallAt(c, R32(0x922DF4u), 0x005D3705);  // 005D36FF call [0x00922DF4]
        c.edi = R32(0x921EBCu);  // 005D3705 mov edi, [0x00921EBC]
        c.eax = R32(c.edi + 0x8B4u);  // 005D370B mov eax, [edi+0x8B4]
        c.edi = c.edi + 0x8ACu;  // 005D3711 add edi, 0x8AC
        c.esp = c.esp + 0x8u;  // 005D3717 add esp, 0x08
        if (c.ebx >= c.eax) {  // 005D371C jb 0x005D372A
            c.eax = c.esi + 0x3u;  // 005D371E lea eax, [esi+0x03]
            Push(c, c.eax);  // 005D3721 push eax
            Push(c, c.esi);  // 005D3722 push esi
            c.ecx = c.edi;  // 005D3723 mov ecx, edi
            CallAt(c, 0x00015A90, 0x005D372A);  // 005D3725 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 005D372A mov eax, [edi]
        c.ecx = R32(0x921EBCu);  // 005D372C mov ecx, [0x00921EBC]
        c.edx = R32(c.ecx + 0x7F8u);  // 005D3732 mov edx, [ecx+0x7F8]
        c.eax = c.eax + c.ebp;  // 005D3738 add eax, ebp
        c.eax = R32(c.eax);  // 005D373A mov eax, [eax]
        Push(c, c.edx);  // 005D373C push edx
        Push(c, c.eax);  // 005D373D push eax
        CallAt(c, R32(0x92268Cu), 0x005D3744);  // 005D373E call [0x0092268C]
        c.esp = c.esp + 0x8u;  // 005D3744 add esp, 0x08
    }
    c.eax = R32(0x921EBCu);  // 005D3747 mov eax, [0x00921EBC]
    c.edx = R32(c.eax + 0x8B4u);  // 005D374C mov edx, [eax+0x8B4]
    c.esi = c.esi + 1u;  // 005D3752 inc esi
    c.ecx = c.esi - 0x1u;  // 005D3753 lea ecx, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 005D3756 add ebp, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_005D36A0;  // 005D375B jl 0x005D36A0
    Push(c, c.ecx);  // 005D3761 push ecx
    c.ecx = c.esp;  // 005D3762 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005D3764 mov [esp+0x18], esp
    Push(c, 0x83B5F4u);  // 005D3768 push 0x83B5F4
    CallAt(c, 0x0011EB50, 0x005D3772);  // 005D376D call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005D3777);  // 005D3772 call 0x005BD570
    c.eax = R32(0x921EBCu);  // 005D3777 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005D377C add esp, 0x04
    if (c.eax != 0) {  // 005D3781 jz 0x005D3788
        c.eax = c.eax + 0x4u;  // 005D3783 add eax, 0x04
        goto loc_005D378A;  // 005D3786 jmp 0x005D378A
    }
    c.eax = 0u;  // 005D3788 xor eax, eax
loc_005D378A:
    c.esi = R32(c.eax);  // 005D378A mov esi, [eax]
    Push(c, 0x10u);  // 005D378C push 0x10
    CallAt(c, R32(0x922928u), 0x005D3794);  // 005D378E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005D3794 add esp, 0x04
    if (c.eax != 0) {  // 005D3799 jz 0x005D37B4
        W32(c.eax, 0x7F4A1Cu);  // 005D379B mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x5BCA20u);  // 005D37A1 mov dword ptr [eax+0x04], 0x5BCA20
        W32(c.eax + 0x8u, c.esi);  // 005D37A8 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xCu);  // 005D37AB mov dword ptr [eax+0x0C], 0x0C
        goto loc_005D37B6;  // 005D37B2 jmp 0x005D37B6
    }
    c.eax = 0u;  // 005D37B4 xor eax, eax
loc_005D37B6:
    Push(c, 0x0u);  // 005D37B6 push 0x00
    Push(c, c.eax);  // 005D37B8 push eax
    Push(c, c.esi);  // 005D37B9 push esi
    Push(c, 0x0u);  // 005D37BA push 0x00
    Push(c, 0x0u);  // 005D37BC push 0x00
    Push(c, 0x0u);  // 005D37BE push 0x00
    CallAt(c, R32(0x92216Cu), 0x005D37C6);  // 005D37C0 call [0x0092216C]
    c.ecx = R32(c.esp + 0x48u);  // 005D37C6 mov ecx, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 005D37CA add esp, 0x18
    c.edi = Pop(c);  // 005D37CD pop edi
    c.esi = Pop(c);  // 005D37CE pop esi
    c.ebp = Pop(c);  // 005D37CF pop ebp
    W32(c.fs_base, c.ecx);  // 005D37D0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D37D7 pop ebx
    c.esp = c.esp + 0x2Cu;  // 005D37D8 add esp, 0x2C
    return Ret(c);  // 005D37DB ret
}

// BroLvl_gela_Event9cScene_End (005D3CB0): a piece of BroLvl_gela_Event9cScene (+0xC70); the SEH frame closed; an SEH frame
void BroLvl_gela_Event9cScene_End(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005D3CB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005D3CB6 push 0xFFFFFFFF
    Push(c, 0x35075Bu);  // 005D3CB8 push 0x35075B
    Push(c, c.eax);  // 005D3CBD push eax
    W32(c.fs_base, c.esp);  // 005D3CBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005D3CC5 sub esp, 0x0C
    c.ecx = R32(c.esp + 0xCu);  // 005D3CC8 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 005D3CCC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 005D3CD3 add esp, 0x18
    return Ret(c);  // 005D3CD6 ret
}

// BroLvl_gela_CallPositionArray (005D5530): FUN_005c7440; calls FUN_005c7440
void BroLvl_gela_CallPositionArray(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 005D5530 sub esp, 0x0C
    LoadSS(c, 0, R32(0x922EACu));  // 005D5533 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp, c.xmm[0].u[0]);  // 005D553B movss [esp], xmm0
    c.eax = R32(c.esp);  // 005D5540 mov eax, [esp]
    Push(c, c.eax);  // 005D5543 push eax
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 005D5544 movss [esp+0x08], xmm0
    c.ecx = R32(c.esp + 0x8u);  // 005D554A mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 005D554E push ecx
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005D554F movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 005D5555 mov edx, [esp+0x10]
    Push(c, c.edx);  // 005D5559 push edx
    Push(c, c.ecx);  // 005D555A push ecx
    c.ecx = R32(c.esp + 0x20u);  // 005D555B mov ecx, [esp+0x20]
    c.eax = c.esp;  // 005D555F mov eax, esp
    W32(c.eax, c.ecx);  // 005D5561 mov [eax], ecx
    CallAt(c, 0x005C7440, 0x005D5568);  // 005D5563 call 0x005C7440
    c.esp = c.esp + 0x1Cu;  // 005D5568 add esp, 0x1C
    return Ret(c);  // 005D556B ret
}

// BroLvl_gela_BredaTurret (005D58C0): the texts bm37_tripod, misc_turret, w_itmg; calls ScriptString_FromText, ScriptString_Release, Scr_StartThread_ent_ptrvec_ORAN, Scr_Free; the script interface's 0x922304, 0x922584, 0x922548, 0x9225A4; an SEH frame
void BroLvl_gela_BredaTurret(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005D58C0 push 0xFFFFFFFF
    Push(c, 0x3509C1u);  // 005D58C2 push 0x3509C1
    c.eax = R32(c.fs_base);  // 005D58C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D58CD push eax
    W32(c.fs_base, c.esp);  // 005D58CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005D58D5 sub esp, 0x08
    Push(c, c.esi);  // 005D58D8 push esi
    Push(c, c.edi);  // 005D58D9 push edi
    Push(c, 0x808ABCu);  // 005D58DA push 0x808ABC
    c.ecx = c.esp + 0xCu;  // 005D58DF lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0x0u);  // 005D58E3 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x005D58F0);  // 005D58EB call 0x0011EB50
    Push(c, 0x839E8Cu);  // 005D58F0 push 0x839E8C
    c.ecx = c.esp + 0x10u;  // 005D58F5 lea ecx, [esp+0x10]
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 005D58F9 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011EB50, 0x005D5903);  // 005D58FE call 0x0011EB50
    Push(c, 0x0u);  // 005D5903 push 0x00
    c.ecx = c.esp + 0x44u;  // 005D5905 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 005D5909 push ecx
    c.edx = c.esp + 0x10u;  // 005D590A lea edx, [esp+0x10]
    Push(c, c.edx);  // 005D590E push edx
    c.ecx = c.esp + 0x3Cu;  // 005D590F lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005D5913 push ecx
    Push(c, c.eax);  // 005D5914 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 005D5915 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x922304u), 0x005D5920);  // 005D591A call [0x00922304]
    c.esp = c.esp + 0x14u;  // 005D5920 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005D5923 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005D5927 mov esi, eax
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 005D5929 mov byte ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D640, 0x005D5933);  // 005D592E call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 005D5933 lea ecx, [esp+0x08]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 005D5937 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x005D5941);  // 005D593C call 0x0011D640
    Push(c, 0x78DA62F2u);  // 005D5941 push 0x78DA62F2
    Push(c, c.esi);  // 005D5946 push esi
    CallAt(c, R32(0x922584u), 0x005D594D);  // 005D5947 call [0x00922584]
    c.esp = c.esp + 0x8u;  // 005D594D add esp, 0x08
    Push(c, 0x808AA8u);  // 005D5950 push 0x808AA8
    c.ecx = c.esp + 0xCu;  // 005D5955 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005D595E);  // 005D5959 call 0x0011EB50
    Push(c, 0x0u);  // 005D595E push 0x00
    c.edx = c.esp + 0xCu;  // 005D5960 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005D5964 push edx
    Push(c, c.esi);  // 005D5965 push esi
    W8(c.esp + 0x24u, uint8_t(0x3u));  // 005D5966 mov byte ptr [esp+0x24], 0x03
    CallAt(c, R32(0x922548u), 0x005D5971);  // 005D596B call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005D5971 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 005D5974 lea ecx, [esp+0x08]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 005D5978 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x005D5982);  // 005D597D call 0x0011D640
    c.eax = R32(c.esp + 0x3Cu);  // 005D5982 mov eax, [esp+0x3C]
    Push(c, c.eax);  // 005D5986 push eax
    Push(c, c.esi);  // 005D5987 push esi
    CallAt(c, R32(0x9225A4u), 0x005D598E);  // 005D5988 call [0x009225A4]
    c.esp = c.esp + 0x8u;  // 005D598E add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 005D5991 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005D5995 push ecx
    Push(c, c.ecx);  // 005D5996 push ecx
    c.eax = c.esp;  // 005D5997 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 005D5999 mov [esp+0x44], esp
    Push(c, 0x5C7AD0u);  // 005D599D push 0x5C7AD0
    Push(c, 0x0u);  // 005D59A2 push 0x00
    Push(c, 0x0u);  // 005D59A4 push 0x00
    Push(c, 0x0u);  // 005D59A6 push 0x00
    Push(c, 0x0u);  // 005D59A8 push 0x00
    W32(c.eax, c.esi);  // 005D59AA mov [eax], esi
    CallAt(c, 0x004B1850, 0x005D59B1);  // 005D59AC call 0x004B1850
    c.eax = R32(c.esp + 0x40u);  // 005D59B1 mov eax, [esp+0x40]
    c.edi = R32(c.esp + 0x3Cu);  // 005D59B5 mov edi, [esp+0x3C]
    c.esp = c.esp + 0x1Cu;  // 005D59B9 add esp, 0x1C
    ua = c.eax;
    W32(c.edi, c.esi);  // 005D59BE mov [edi], esi
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005D59C0 mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 005D59C8 jz 0x005D59D3
        Push(c, c.eax);  // 005D59CA push eax
        CallAt(c, 0x002F5E10, 0x005D59D0);  // 005D59CB call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005D59D0 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 005D59D3 mov ecx, [esp+0x10]
    c.eax = c.edi;  // 005D59D7 mov eax, edi
    c.edi = Pop(c);  // 005D59D9 pop edi
    W32(c.fs_base, c.ecx);  // 005D59DA mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005D59E1 pop esi
    c.esp = c.esp + 0x14u;  // 005D59E2 add esp, 0x14
    return Ret(c);  // 005D59E5 ret
}

// BroLvl_gela_ReserveArray (005D5EB0): an int array reserved (DynArray_ReserveInt0_PROLOGUE); calls DynArray_ReserveInt0_PROLOGUE
void BroLvl_gela_ReserveArray(X86Context& c) {
    Push(c, c.esi);  // 005D5EB0 push esi
    c.esi = R32(0x921EBCu);  // 005D5EB1 mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x854u);  // 005D5EB7 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 005D5EBD add esi, 0x84C
    if (int32_t(c.eax) == 0) {  // 005D5EC5 jnbe 0x005D5ED2
        Push(c, 0x4u);  // 005D5EC7 push 0x04
        Push(c, 0x1u);  // 005D5EC9 push 0x01
        c.ecx = c.esi;  // 005D5ECB mov ecx, esi
        CallAt(c, 0x0045D480, 0x005D5ED2);  // 005D5ECD call 0x0045D480
    }
    c.esi = R32(c.esi);  // 005D5ED2 mov esi, [esi]
    c.eax = R32(0x8C9854u);  // 005D5ED4 mov eax, [0x008C9854]
    W32(c.esi, c.eax);  // 005D5ED9 mov [esi], eax
    c.esi = R32(0x921EBCu);  // 005D5EDB mov esi, [0x00921EBC]
    c.eax = R32(c.esi + 0x854u);  // 005D5EE1 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 005D5EE7 add esi, 0x84C
    if (c.eax > 0x1u) {  // 005D5EF0 jbe 0x005D5F01
        c.esi = R32(c.esi);  // 005D5EF2 mov esi, [esi]
        c.ecx = R32(0x8C9878u);  // 005D5EF4 mov ecx, [0x008C9878]
        c.esi = c.esi + 0x4u;  // 005D5EFA add esi, 0x04
        W32(c.esi, c.ecx);  // 005D5EFD mov [esi], ecx
        c.esi = Pop(c);  // 005D5EFF pop esi
        return Ret(c);  // 005D5F00 ret
    }
    Push(c, 0x5u);  // 005D5F01 push 0x05
    Push(c, 0x2u);  // 005D5F03 push 0x02
    c.ecx = c.esi;  // 005D5F05 mov ecx, esi
    CallAt(c, 0x0045D480, 0x005D5F0C);  // 005D5F07 call 0x0045D480
    c.esi = R32(c.esi);  // 005D5F0C mov esi, [esi]
    c.edx = R32(0x8C9878u);  // 005D5F0E mov edx, [0x008C9878]
    c.esi = c.esi + 0x4u;  // 005D5F14 add esi, 0x04
    W32(c.esi, c.edx);  // 005D5F17 mov [esi], edx
    c.esi = Pop(c);  // 005D5F19 pop esi
    return Ret(c);  // 005D5F1A ret
}

// BroLvl_gela_StartStringThread (005D7610): a string made and a thread started with it; calls ScriptString_FromRep, Scr_StartThread_ent_str_PROLOGUE, ScriptString_Release; an SEH frame
void BroLvl_gela_StartStringThread(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005D7610 push 0xFFFFFFFF
    Push(c, 0x350B65u);  // 005D7612 push 0x350B65
    c.eax = R32(c.fs_base);  // 005D7617 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D761D push eax
    W32(c.fs_base, c.esp);  // 005D761E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005D7625 sub esp, 0x08
    Push(c, 0x0u);  // 005D7628 push 0x00
    c.ecx = c.esp + 0x4u;  // 005D762A lea ecx, [esp+0x04]
    CallAt(c, 0x0011D5D0, 0x005D7633);  // 005D762E call 0x0011D5D0
    Push(c, c.eax);  // 005D7633 push eax
    Push(c, c.ecx);  // 005D7634 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 005D7635 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 005D7639 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005D763B mov [esp+0x0C], esp
    Push(c, 0x5C9C00u);  // 005D763F push 0x5C9C00
    Push(c, 0x0u);  // 005D7644 push 0x00
    Push(c, 0x0u);  // 005D7646 push 0x00
    Push(c, 0x0u);  // 005D7648 push 0x00
    Push(c, 0x0u);  // 005D764A push 0x00
    W32(c.esp + 0x2Cu, 0x0u);  // 005D764C mov dword ptr [esp+0x2C], 0x00
    W32(c.eax, c.ecx);  // 005D7654 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x005D765B);  // 005D7656 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 005D765B add esp, 0x1C
    c.ecx = c.esp;  // 005D765E lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005D7661 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005D766E);  // 005D7669 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 005D766E mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 005D7672 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 005D7679 add esp, 0x14
    return Ret(c);  // 005D767C ret
}

// BroLvl_gela_Event03MortarPitShooter (005DA2D0): the ent_event03_mortar_pit_shooter entities read; the texts ent_event03_mortar_pit_shooter; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Free; the script interface's 0x92221C, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_gela_Event03MortarPitShooter(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005DA2D0 push 0xFFFFFFFF
    Push(c, 0x350E31u);  // 005DA2D2 push 0x350E31
    c.eax = R32(c.fs_base);  // 005DA2D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DA2DD push eax
    W32(c.fs_base, c.esp);  // 005DA2DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005DA2E5 sub esp, 0x10
    Push(c, c.edi);  // 005DA2E8 push edi
    c.edi = 0u;  // 005DA2E9 xor edi, edi
    W32(c.esp + 0x8u, c.edi);  // 005DA2EB mov [esp+0x08], edi
    W32(c.esp + 0xCu, c.edi);  // 005DA2EF mov [esp+0x0C], edi
    W32(c.esp + 0x10u, c.edi);  // 005DA2F3 mov [esp+0x10], edi
    Push(c, 0x80A310u);  // 005DA2F7 push 0x80A310
    c.ecx = c.esp + 0x8u;  // 005DA2FC lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, c.edi);  // 005DA300 mov [esp+0x20], edi
    CallAt(c, 0x0011EB50, 0x005DA309);  // 005DA304 call 0x0011EB50
    Push(c, c.edi);  // 005DA309 push edi
    c.ecx = c.esp + 0xCu;  // 005DA30A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005DA30E push ecx
    c.eax = 0x93C97595u;  // 005DA30F mov eax, 0x93C97595
    Push(c, c.eax);  // 005DA314 push eax
    c.edx = c.esp + 0x10u;  // 005DA315 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005DA319 push edx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 005DA31A mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011F5D0, 0x005DA324);  // 005DA31F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005DA324 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005DA327 lea ecx, [esp+0x04]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 005DA32B mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x005DA335);  // 005DA330 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 005DA335 mov ecx, [esp+0x10]
    c.eax = 0u;  // 005DA339 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 005DA33D setnle al
    if (c.eax == c.edi) goto loc_005DA463;  // 005DA342 jz 0x005DA463
    Push(c, c.ebx);  // 005DA348 push ebx
    Push(c, c.ebp);  // 005DA349 push ebp
    Push(c, c.esi);  // 005DA34A push esi
    c.ebp = 0u;  // 005DA34B xor ebp, ebp
    c.esi = 0x1u;  // 005DA34D mov esi, 0x01
loc_005DA352:
    c.ebx = c.esi - 0x1u;  // 005DA352 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 005DA357 jnb 0x005DA361
        c.eax = R32(c.esp + 0x14u);  // 005DA359 mov eax, [esp+0x14]
        c.eax = c.eax + c.ebp;  // 005DA35D add eax, ebp
        goto loc_005DA376;  // 005DA35F jmp 0x005DA376
    }
    c.ecx = c.esi + 0x3u;  // 005DA361 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005DA364 push ecx
    Push(c, c.esi);  // 005DA365 push esi
    c.ecx = c.esp + 0x1Cu;  // 005DA366 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005DA36F);  // 005DA36A call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 005DA36F mov edx, [esp+0x14]
    c.eax = c.edx + c.ebp * 1;  // 005DA373 lea eax, [edx+ebp*1]
loc_005DA376:
    c.eax = R32(c.eax);  // 005DA376 mov eax, [eax]
    Push(c, c.eax);  // 005DA378 push eax
    CallAt(c, R32(0x92221Cu), 0x005DA37F);  // 005DA379 call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 005DA37F add esp, 0x04
    if (c.eax == 0) goto loc_005DA444;  // 005DA384 jz 0x005DA444
    if (c.ebx < R32(c.esp + 0x1Cu)) {  // 005DA38E jnb 0x005DA398
        c.eax = R32(c.esp + 0x14u);  // 005DA390 mov eax, [esp+0x14]
        c.eax = c.eax + c.ebp;  // 005DA394 add eax, ebp
        goto loc_005DA3AD;  // 005DA396 jmp 0x005DA3AD
    }
    c.ecx = c.esi + 0x3u;  // 005DA398 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005DA39B push ecx
    Push(c, c.esi);  // 005DA39C push esi
    c.ecx = c.esp + 0x1Cu;  // 005DA39D lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005DA3A6);  // 005DA3A1 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 005DA3A6 mov edx, [esp+0x14]
    c.eax = c.edx + c.ebp * 1;  // 005DA3AA lea eax, [edx+ebp*1]
loc_005DA3AD:
    c.edi = R32(c.eax);  // 005DA3AD mov edi, [eax]
    Push(c, 0xCu);  // 005DA3AF push 0x0C
    CallAt(c, R32(0x922928u), 0x005DA3B7);  // 005DA3B1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DA3B7 add esp, 0x04
    if (c.eax != 0) {  // 005DA3BC jz 0x005DA3D0
        W32(c.eax, 0x7F5BA0u);  // 005DA3BE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BF840u);  // 005DA3C4 mov dword ptr [eax+0x04], 0x5BF840
        W32(c.eax + 0x8u, c.edi);  // 005DA3CB mov [eax+0x08], edi
        goto loc_005DA3D2;  // 005DA3CE jmp 0x005DA3D2
    }
    c.eax = 0u;  // 005DA3D0 xor eax, eax
loc_005DA3D2:
    Push(c, 0x0u);  // 005DA3D2 push 0x00
    Push(c, c.eax);  // 005DA3D4 push eax
    Push(c, c.edi);  // 005DA3D5 push edi
    Push(c, 0x0u);  // 005DA3D6 push 0x00
    Push(c, 0x0u);  // 005DA3D8 push 0x00
    Push(c, 0x0u);  // 005DA3DA push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DA3E2);  // 005DA3DC call [0x0092216C]
    c.eax = R32(c.esp + 0x34u);  // 005DA3E2 mov eax, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 005DA3E6 add esp, 0x18
    if (c.ebx < c.eax) {  // 005DA3EB jnb 0x005DA3F5
        c.eax = R32(c.esp + 0x14u);  // 005DA3ED mov eax, [esp+0x14]
        c.eax = c.eax + c.ebp;  // 005DA3F1 add eax, ebp
        goto loc_005DA40A;  // 005DA3F3 jmp 0x005DA40A
    }
    c.ecx = c.esi + 0x3u;  // 005DA3F5 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005DA3F8 push ecx
    Push(c, c.esi);  // 005DA3F9 push esi
    c.ecx = c.esp + 0x1Cu;  // 005DA3FA lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005DA403);  // 005DA3FE call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 005DA403 mov edx, [esp+0x14]
    c.eax = c.edx + c.ebp * 1;  // 005DA407 lea eax, [edx+ebp*1]
loc_005DA40A:
    c.edi = R32(c.eax);  // 005DA40A mov edi, [eax]
    Push(c, 0xCu);  // 005DA40C push 0x0C
    CallAt(c, R32(0x922928u), 0x005DA414);  // 005DA40E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005DA414 add esp, 0x04
    if (c.eax != 0) {  // 005DA419 jz 0x005DA42D
        W32(c.eax, 0x7F5BA0u);  // 005DA41B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5CCFA0u);  // 005DA421 mov dword ptr [eax+0x04], 0x5CCFA0
        W32(c.eax + 0x8u, c.edi);  // 005DA428 mov [eax+0x08], edi
        goto loc_005DA42F;  // 005DA42B jmp 0x005DA42F
    }
    c.eax = 0u;  // 005DA42D xor eax, eax
loc_005DA42F:
    Push(c, 0x0u);  // 005DA42F push 0x00
    Push(c, c.eax);  // 005DA431 push eax
    Push(c, c.edi);  // 005DA432 push edi
    Push(c, 0x0u);  // 005DA433 push 0x00
    Push(c, 0x0u);  // 005DA435 push 0x00
    Push(c, 0x0u);  // 005DA437 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005DA43F);  // 005DA439 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005DA43F add esp, 0x18
    c.edi = 0u;  // 005DA442 xor edi, edi
loc_005DA444:
    c.ecx = R32(c.esp + 0x1Cu);  // 005DA444 mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 005DA448 inc esi
    c.edx = 0u;  // 005DA449 xor edx, edx
    c.eax = c.esi - 0x1u;  // 005DA44B lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 005DA44E add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005DA453 setl dl
    c.eax = c.edx;  // 005DA456 mov eax, edx
    if (c.eax != c.edi) goto loc_005DA352;  // 005DA45A jnz 0x005DA352
    c.esi = Pop(c);  // 005DA460 pop esi
    c.ebp = Pop(c);  // 005DA461 pop ebp
    c.ebx = Pop(c);  // 005DA462 pop ebx
loc_005DA463:
    c.eax = R32(c.esp + 0x8u);  // 005DA463 mov eax, [esp+0x08]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005DA469 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.edi = Pop(c);  // 005DA471 pop edi
    if (ua != ub) {  // 005DA472 jz 0x005DA47D
        Push(c, c.eax);  // 005DA474 push eax
        CallAt(c, 0x002F5E10, 0x005DA47A);  // 005DA475 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005DA47A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 005DA47D mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 005DA481 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 005DA488 add esp, 0x1C
    return Ret(c);  // 005DA48B ret
}

// BroLvl_gela_Event08DroneFarDistance (005DC1A0): the drones on path_event08_drone_far_distance started running; the texts path_event08_drone_far_distance, drones_running; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE, Scr_Free; an SEH frame
void BroLvl_gela_Event08DroneFarDistance(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005DC1A0 push 0xFFFFFFFF
    Push(c, 0x35107Cu);  // 005DC1A2 push 0x35107C
    c.eax = R32(c.fs_base);  // 005DC1A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005DC1AD push eax
    W32(c.fs_base, c.esp);  // 005DC1AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 005DC1B5 sub esp, 0x24
    Push(c, c.ebx);  // 005DC1B8 push ebx
    c.ebx = 0u;  // 005DC1B9 xor ebx, ebx
    Push(c, c.esi);  // 005DC1BB push esi
    W32(c.esp + 0x20u, c.ebx);  // 005DC1BC mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 005DC1C0 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 005DC1C4 mov [esp+0x28], ebx
    Push(c, 0x80C04Cu);  // 005DC1C8 push 0x80C04C
    c.ecx = c.esp + 0x10u;  // 005DC1CD lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebx);  // 005DC1D1 mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x005DC1DA);  // 005DC1D5 call 0x0011EB50
    Push(c, c.ebx);  // 005DC1DA push ebx
    c.ecx = c.esp + 0x24u;  // 005DC1DB lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005DC1DF push ecx
    c.eax = 0x2D36ED4Eu;  // 005DC1E0 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005DC1E5 push eax
    c.edx = c.esp + 0x18u;  // 005DC1E6 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005DC1EA push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 005DC1EB mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x005DC1F5);  // 005DC1F0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005DC1F5 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005DC1F8 lea ecx, [esp+0x0C]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 005DC1FC mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x005DC205);  // 005DC200 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005DC205 mov eax, [0x00921EBC]
    if (c.eax != c.ebx) {  // 005DC20C jz 0x005DC213
        c.esi = c.eax + 0x4u;  // 005DC20E lea esi, [eax+0x04]
        goto loc_005DC215;  // 005DC211 jmp 0x005DC215
    }
    c.esi = 0u;  // 005DC213 xor esi, esi
loc_005DC215:
    Push(c, 0x809394u);  // 005DC215 push 0x809394
    c.ecx = c.esp + 0x1Cu;  // 005DC21A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005DC223);  // 005DC21E call 0x0011EB50
    LoadSS(c, 0, R32(0x83EEF8u));  // 005DC223 movss xmm0, dword ptr [0x0083EEF8]
    c.ecx = c.esp + 0xBu;  // 005DC22B lea ecx, [esp+0x0B]
    Push(c, c.ecx);  // 005DC22F push ecx
    c.edx = c.esp + 0x10u;  // 005DC230 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005DC234 push edx
    c.ecx = c.esp + 0x18u;  // 005DC235 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005DC239 push ecx
    c.edx = c.esp + 0x20u;  // 005DC23A lea edx, [esp+0x20]
    Push(c, c.edx);  // 005DC23E push edx
    Push(c, c.eax);  // 005DC23F push eax
    c.eax = c.esp + 0x34u;  // 005DC240 lea eax, [esp+0x34]
    Push(c, c.eax);  // 005DC244 push eax
    Push(c, c.ecx);  // 005DC245 push ecx
    c.ecx = R32(c.esi);  // 005DC246 mov ecx, [esi]
    c.eax = c.esp;  // 005DC248 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005DC24A mov [esp+0x38], esp
    Push(c, 0x173710u);  // 005DC24E push 0x173710
    Push(c, c.ebx);  // 005DC253 push ebx
    Push(c, c.ebx);  // 005DC254 push ebx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005DC255 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83ECD0u));  // 005DC25B movss xmm0, dword ptr [0x0083ECD0]
    Push(c, c.ebx);  // 005DC263 push ebx
    Push(c, c.ebx);  // 005DC264 push ebx
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 005DC265 mov byte ptr [esp+0x64], 0x02
    W8(c.esp + 0x3Bu, uint8_t(0x1u));  // 005DC26A mov byte ptr [esp+0x3B], 0x01
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005DC26F movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.ebx);  // 005DC275 mov [esp+0x44], ebx
    W32(c.eax, c.ecx);  // 005DC279 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x005DC280);  // 005DC27B call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 005DC280 add esp, 0x30
    c.ecx = c.esp + 0x18u;  // 005DC283 lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 005DC287 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x005DC290);  // 005DC28B call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 005DC290 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 005DC296 mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 005DC29E jz 0x005DC2A9
        Push(c, c.eax);  // 005DC2A0 push eax
        CallAt(c, 0x002F5E10, 0x005DC2A6);  // 005DC2A1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005DC2A6 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 005DC2A9 mov ecx, [esp+0x2C]
    c.esi = Pop(c);  // 005DC2AD pop esi
    W32(c.fs_base, c.ecx);  // 005DC2AE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005DC2B5 pop ebx
    c.esp = c.esp + 0x30u;  // 005DC2B6 add esp, 0x30
    return Ret(c);  // 005DC2B9 ret
}

// BroLvl_gela_Event0WaterMortars (005E7720): the texts artillery_water, pos_event00_mortar, stop mortars; calls HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, StringMap_Index_PROLOGUE_461120, ScriptString_SetText, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_StartThread_ent_arrent_f_f_str_hash_GELA, Scr_Free; an SEH frame
void BroLvl_gela_Event0WaterMortars(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005E7720 push 0xFFFFFFFF
    Push(c, 0x351AADu);  // 005E7722 push 0x351AAD
    c.eax = R32(c.fs_base);  // 005E7727 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E772D push eax
    W32(c.fs_base, c.esp);  // 005E772E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 005E7735 sub esp, 0x24
    Push(c, c.ebx);  // 005E7738 push ebx
    Push(c, c.esi);  // 005E7739 push esi
    Push(c, c.edi);  // 005E773A push edi
    c.edi = R32(0x921EBCu);  // 005E773B mov edi, [0x00921EBC]
    c.eax = c.esp + 0xCu;  // 005E7741 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005E7745 push eax
    c.ecx = c.esp + 0x14u;  // 005E7746 lea ecx, [esp+0x14]
    c.edi = c.edi + 0x690u;  // 005E774A add edi, 0x690
    Push(c, c.ecx);  // 005E7750 push ecx
    c.esi = 0x26C23AD5u;  // 005E7751 mov esi, 0x26C23AD5
    c.ecx = c.edi;  // 005E7756 mov ecx, edi
    W32(c.esp + 0x14u, c.esi);  // 005E7758 mov [esp+0x14], esi
    CallAt(c, 0x004B19E0, 0x005E7761);  // 005E775C call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 005E7761 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005E7764 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 005E776A jnz 0x005E7799
        LoadSS(c, 0, R32(0x922EACu));  // 005E776C movss xmm0, dword ptr [0x00922EAC]
        c.eax = c.esp + 0x14u;  // 005E7774 lea eax, [esp+0x14]
        Push(c, c.eax);  // 005E7778 push eax
        c.ecx = c.esp + 0x20u;  // 005E7779 lea ecx, [esp+0x20]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005E777D movss [esp+0x14], xmm0
        c.edx = R32(c.esp + 0x14u);  // 005E7783 mov edx, [esp+0x14]
        Push(c, c.ecx);  // 005E7787 push ecx
        c.ecx = c.edi;  // 005E7788 mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 005E778A mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.edx);  // 005E778E mov [esp+0x20], edx
        CallAt(c, 0x004B2620, 0x005E7797);  // 005E7792 call 0x004B2620
        c.eax = R32(c.eax);  // 005E7797 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 005E7799 xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 005E779C movss [eax+0x0C], xmm0
    c.edi = R32(0x921EBCu);  // 005E77A1 mov edi, [0x00921EBC]
    c.edx = c.esp + 0x10u;  // 005E77A7 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005E77AB push edx
    c.eax = c.esp + 0x10u;  // 005E77AC lea eax, [esp+0x10]
    c.edi = c.edi + 0x7A0u;  // 005E77B0 add edi, 0x7A0
    Push(c, c.eax);  // 005E77B6 push eax
    c.ecx = c.edi;  // 005E77B7 mov ecx, edi
    W32(c.esp + 0x18u, c.esi);  // 005E77B9 mov [esp+0x18], esi
    CallAt(c, 0x004B19E0, 0x005E77C2);  // 005E77BD call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 005E77C2 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 005E77C5 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 005E77CB jnz 0x005E77FA
        LoadSS(c, 0, R32(0x922EACu));  // 005E77CD movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005E77D5 movss [esp+0x10], xmm0
        c.ecx = R32(c.esp + 0x10u);  // 005E77DB mov ecx, [esp+0x10]
        c.edx = c.esp + 0x14u;  // 005E77DF lea edx, [esp+0x14]
        Push(c, c.edx);  // 005E77E3 push edx
        c.eax = c.esp + 0x20u;  // 005E77E4 lea eax, [esp+0x20]
        W32(c.esp + 0x1Cu, c.ecx);  // 005E77E8 mov [esp+0x1C], ecx
        Push(c, c.eax);  // 005E77EC push eax
        c.ecx = c.edi;  // 005E77ED mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 005E77EF mov [esp+0x1C], esi
        CallAt(c, 0x004B2620, 0x005E77F8);  // 005E77F3 call 0x004B2620
        c.eax = R32(c.eax);  // 005E77F8 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 005E77FA xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 005E77FD movss [eax+0x0C], xmm0
    c.edi = R32(0x921EBCu);  // 005E7802 mov edi, [0x00921EBC]
    c.ecx = c.esp + 0x10u;  // 005E7808 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005E780C push ecx
    c.edx = c.esp + 0x10u;  // 005E780D lea edx, [esp+0x10]
    c.edi = c.edi + 0x2E8u;  // 005E7811 add edi, 0x2E8
    Push(c, c.edx);  // 005E7817 push edx
    c.ecx = c.edi;  // 005E7818 mov ecx, edi
    W32(c.esp + 0x18u, c.esi);  // 005E781A mov [esp+0x18], esi
    CallAt(c, 0x0045E6D0, 0x005E7823);  // 005E781E call 0x0045E6D0
    c.eax = R32(c.edi + 0x8u);  // 005E7823 mov eax, [edi+0x08]
    c.ecx = R32(c.esp + 0xCu);  // 005E7826 mov ecx, [esp+0x0C]
    if (c.ecx == c.eax) {  // 005E782C jnz 0x005E784E
        c.eax = R32(0x922EC0u);  // 005E782E mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x14u;  // 005E7833 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005E7837 push ecx
        c.edx = c.esp + 0x20u;  // 005E7838 lea edx, [esp+0x20]
        Push(c, c.edx);  // 005E783C push edx
        c.ecx = c.edi;  // 005E783D mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 005E783F mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.eax);  // 005E7843 mov [esp+0x20], eax
        CallAt(c, 0x004608A0, 0x005E784C);  // 005E7847 call 0x004608A0
        c.ecx = R32(c.eax);  // 005E784C mov ecx, [eax]
    }
    c.eax = R32(c.esp + 0x40u);  // 005E784E mov eax, [esp+0x40]
    W32(c.esp + 0x40u, c.eax);  // 005E7852 mov [esp+0x40], eax
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 005E7856 movss xmm0, dword ptr [esp+0x40]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 005E7863 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 005E7867 jnp 0x005E7872
        c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 005E7869 cvttss2si edx, xmm0
        W32(c.ecx + 0xCu, c.edx);  // 005E786D mov [ecx+0x0C], edx
        goto loc_005E787A;  // 005E7870 jmp 0x005E787A
    }
    c.eax = R32(0x922EC0u);  // 005E7872 mov eax, [0x00922EC0]
    W32(c.ecx + 0xCu, c.eax);  // 005E7877 mov [ecx+0x0C], eax
loc_005E787A:
    c.edi = R32(0x921EBCu);  // 005E787A mov edi, [0x00921EBC]
    c.ecx = c.esp + 0x40u;  // 005E7880 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 005E7884 push ecx
    c.edx = c.esp + 0x14u;  // 005E7885 lea edx, [esp+0x14]
    c.edi = c.edi + 0x208u;  // 005E7889 add edi, 0x208
    Push(c, c.edx);  // 005E788F push edx
    c.ecx = c.edi;  // 005E7890 mov ecx, edi
    W32(c.esp + 0x48u, c.esi);  // 005E7892 mov [esp+0x48], esi
    CallAt(c, 0x0045E6D0, 0x005E789B);  // 005E7896 call 0x0045E6D0
    c.eax = R32(c.edi + 0x8u);  // 005E789B mov eax, [edi+0x08]
    c.ecx = R32(c.esp + 0x10u);  // 005E789E mov ecx, [esp+0x10]
    if (c.ecx == c.eax) {  // 005E78A4 jnz 0x005E78C6
        c.eax = R32(0x922EC0u);  // 005E78A6 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x14u;  // 005E78AB lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005E78AF push ecx
        c.edx = c.esp + 0x20u;  // 005E78B0 lea edx, [esp+0x20]
        Push(c, c.edx);  // 005E78B4 push edx
        c.ecx = c.edi;  // 005E78B5 mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 005E78B7 mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.eax);  // 005E78BB mov [esp+0x20], eax
        CallAt(c, 0x004608A0, 0x005E78C4);  // 005E78BF call 0x004608A0
        c.ecx = R32(c.eax);  // 005E78C4 mov ecx, [eax]
    }
    c.eax = R32(c.esp + 0x44u);  // 005E78C6 mov eax, [esp+0x44]
    W32(c.esp + 0x40u, c.eax);  // 005E78CA mov [esp+0x40], eax
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 005E78CE movss xmm0, dword ptr [esp+0x40]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 005E78DB lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 005E78DF jnp 0x005E78EA
        c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 005E78E1 cvttss2si edx, xmm0
        W32(c.ecx + 0xCu, c.edx);  // 005E78E5 mov [ecx+0x0C], edx
        goto loc_005E78F2;  // 005E78E8 jmp 0x005E78F2
    }
    c.eax = R32(0x922EC0u);  // 005E78EA mov eax, [0x00922EC0]
    W32(c.ecx + 0xCu, c.eax);  // 005E78EF mov [ecx+0x0C], eax
loc_005E78F2:
    c.edi = R32(0x921EBCu);  // 005E78F2 mov edi, [0x00921EBC]
    c.ecx = c.esp + 0x40u;  // 005E78F8 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 005E78FC push ecx
    c.edx = c.esp + 0x48u;  // 005E78FD lea edx, [esp+0x48]
    c.edi = c.edi + 0x71Cu;  // 005E7901 add edi, 0x71C
    Push(c, c.edx);  // 005E7907 push edx
    c.ecx = c.edi;  // 005E7908 mov ecx, edi
    W32(c.esp + 0x48u, c.esi);  // 005E790A mov [esp+0x48], esi
    CallAt(c, 0x0045E6D0, 0x005E7913);  // 005E790E call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 005E7913 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x44u);  // 005E7916 mov eax, [esp+0x44]
    if (c.eax == c.ecx) {  // 005E791C jnz 0x005E793E
        c.eax = R32(0x922EC0u);  // 005E791E mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x14u;  // 005E7923 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005E7927 push ecx
        c.edx = c.esp + 0x20u;  // 005E7928 lea edx, [esp+0x20]
        Push(c, c.edx);  // 005E792C push edx
        c.ecx = c.edi;  // 005E792D mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 005E792F mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.eax);  // 005E7933 mov [esp+0x20], eax
        CallAt(c, 0x004608A0, 0x005E793C);  // 005E7937 call 0x004608A0
        c.eax = R32(c.eax);  // 005E793C mov eax, [eax]
    }
    c.ebx = 0u;  // 005E793E xor ebx, ebx
    W32(c.eax + 0xCu, c.ebx);  // 005E7940 mov [eax+0x0C], ebx
    c.ecx = R32(0x921EBCu);  // 005E7943 mov ecx, [0x00921EBC]
    Push(c, 0x7F7ABCu);  // 005E7949 push 0x7F7ABC
    c.eax = c.esp + 0x44u;  // 005E794E lea eax, [esp+0x44]
    Push(c, c.eax);  // 005E7952 push eax
    c.ecx = c.ecx + 0x488u;  // 005E7953 add ecx, 0x488
    W32(c.esp + 0x48u, c.esi);  // 005E7959 mov [esp+0x48], esi
    CallAt(c, 0x00461120, 0x005E7962);  // 005E795D call 0x00461120
    c.ecx = c.eax;  // 005E7962 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005E7969);  // 005E7964 call 0x0011DD20
    W32(c.esp + 0x24u, c.ebx);  // 005E7969 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 005E796D mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 005E7971 mov [esp+0x2C], ebx
    Push(c, 0x80CBD4u);  // 005E7975 push 0x80CBD4
    c.ecx = c.esp + 0x44u;  // 005E797A lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.ebx);  // 005E797E mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x005E7987);  // 005E7982 call 0x0011EB50
    Push(c, c.ebx);  // 005E7987 push ebx
    c.ecx = c.esp + 0x28u;  // 005E7988 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005E798C push ecx
    c.eax = 0x2D36ED4Eu;  // 005E798D mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005E7992 push eax
    c.edx = c.esp + 0x4Cu;  // 005E7993 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 005E7997 push edx
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 005E7998 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011F5D0, 0x005E79A2);  // 005E799D call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005E79A2 add esp, 0x10
    c.ecx = c.esp + 0x40u;  // 005E79A5 lea ecx, [esp+0x40]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005E79A9 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005E79B2);  // 005E79AD call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005E79B2 mov eax, [0x00921EBC]
    if (c.eax != c.ebx) {  // 005E79B9 jz 0x005E79C0
        c.edi = c.eax + 0x4u;  // 005E79BB lea edi, [eax+0x04]
        goto loc_005E79C2;  // 005E79BE jmp 0x005E79C2
    }
    c.edi = 0u;  // 005E79C0 xor edi, edi
loc_005E79C2:
    Push(c, 0x808EE4u);  // 005E79C2 push 0x808EE4
    c.ecx = c.esp + 0x10u;  // 005E79C7 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005E79D0);  // 005E79CB call 0x0011EB50
    LoadSS(c, 0, R32(0x7F7BFCu));  // 005E79D0 movss xmm0, dword ptr [0x007F7BFC]
    c.ecx = c.esp + 0x40u;  // 005E79D8 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 005E79DC push ecx
    Push(c, c.eax);  // 005E79DD push eax
    c.edx = c.esp + 0x4Cu;  // 005E79DE lea edx, [esp+0x4C]
    Push(c, c.edx);  // 005E79E2 push edx
    c.edx = R32(c.edi);  // 005E79E3 mov edx, [edi]
    c.eax = c.esp + 0x1Cu;  // 005E79E5 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005E79E9 push eax
    c.ecx = c.esp + 0x34u;  // 005E79EA lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005E79EE push ecx
    Push(c, c.ecx);  // 005E79EF push ecx
    c.eax = c.esp;  // 005E79F0 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005E79F2 mov [esp+0x2C], esp
    Push(c, 0x173B80u);  // 005E79F6 push 0x173B80
    Push(c, c.ebx);  // 005E79FB push ebx
    Push(c, c.ebx);  // 005E79FC push ebx
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 005E79FD movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(0x83EB98u));  // 005E7A03 movss xmm0, dword ptr [0x0083EB98]
    Push(c, c.ebx);  // 005E7A0B push ebx
    Push(c, c.ebx);  // 005E7A0C push ebx
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 005E7A0D mov byte ptr [esp+0x64], 0x02
    W32(c.esp + 0x6Cu, c.esi);  // 005E7A12 mov [esp+0x6C], esi
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005E7A16 movss [esp+0x3C], xmm0
    W32(c.eax, c.edx);  // 005E7A1C mov [eax], edx
    CallAt(c, 0x00602AA0, 0x005E7A23);  // 005E7A1E call 0x00602AA0
    c.esp = c.esp + 0x2Cu;  // 005E7A23 add esp, 0x2C
    c.ecx = c.esp + 0xCu;  // 005E7A26 lea ecx, [esp+0x0C]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005E7A2A mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005E7A33);  // 005E7A2E call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 005E7A33 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005E7A39 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 005E7A41 jz 0x005E7A4C
        Push(c, c.eax);  // 005E7A43 push eax
        CallAt(c, 0x002F5E10, 0x005E7A49);  // 005E7A44 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005E7A49 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 005E7A4C mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 005E7A50 pop edi
    c.esi = Pop(c);  // 005E7A51 pop esi
    W32(c.fs_base, c.ecx);  // 005E7A52 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E7A59 pop ebx
    c.esp = c.esp + 0x30u;  // 005E7A5A add esp, 0x30
    return Ret(c);  // 005E7A5D ret
}

// BroLvl_gela_Event2Mortars (005E7A60): the texts artillery_sand, pos_event02_mortar, stop mortars; calls HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, StringMap_Index_PROLOGUE_461120, ScriptString_SetText, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_StartThread_ent_vec_f_str_GELA, Scr_Free; an SEH frame
void BroLvl_gela_Event2Mortars(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005E7A60 push 0xFFFFFFFF
    Push(c, 0x351ACFu);  // 005E7A62 push 0x351ACF
    c.eax = R32(c.fs_base);  // 005E7A67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E7A6D push eax
    W32(c.fs_base, c.esp);  // 005E7A6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 005E7A75 sub esp, 0x24
    Push(c, c.ebx);  // 005E7A78 push ebx
    Push(c, c.esi);  // 005E7A79 push esi
    Push(c, c.edi);  // 005E7A7A push edi
    c.edi = R32(0x921EBCu);  // 005E7A7B mov edi, [0x00921EBC]
    c.eax = c.esp + 0xCu;  // 005E7A81 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005E7A85 push eax
    c.ecx = c.esp + 0x18u;  // 005E7A86 lea ecx, [esp+0x18]
    c.edi = c.edi + 0x690u;  // 005E7A8A add edi, 0x690
    Push(c, c.ecx);  // 005E7A90 push ecx
    c.esi = 0x2C509C05u;  // 005E7A91 mov esi, 0x2C509C05
    c.ecx = c.edi;  // 005E7A96 mov ecx, edi
    W32(c.esp + 0x14u, c.esi);  // 005E7A98 mov [esp+0x14], esi
    CallAt(c, 0x004B19E0, 0x005E7AA1);  // 005E7A9C call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 005E7AA1 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 005E7AA4 mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 005E7AAA jnz 0x005E7AD9
        LoadSS(c, 0, R32(0x922EACu));  // 005E7AAC movss xmm0, dword ptr [0x00922EAC]
        c.eax = c.esp + 0xCu;  // 005E7AB4 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 005E7AB8 push eax
        c.ecx = c.esp + 0x20u;  // 005E7AB9 lea ecx, [esp+0x20]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005E7ABD movss [esp+0x18], xmm0
        c.edx = R32(c.esp + 0x18u);  // 005E7AC3 mov edx, [esp+0x18]
        Push(c, c.ecx);  // 005E7AC7 push ecx
        c.ecx = c.edi;  // 005E7AC8 mov ecx, edi
        W32(c.esp + 0x14u, c.esi);  // 005E7ACA mov [esp+0x14], esi
        W32(c.esp + 0x18u, c.edx);  // 005E7ACE mov [esp+0x18], edx
        CallAt(c, 0x004B2620, 0x005E7AD7);  // 005E7AD2 call 0x004B2620
        c.eax = R32(c.eax);  // 005E7AD7 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 005E7AD9 xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 005E7ADC movss [eax+0x0C], xmm0
    c.edi = R32(0x921EBCu);  // 005E7AE1 mov edi, [0x00921EBC]
    c.edx = c.esp + 0x14u;  // 005E7AE7 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005E7AEB push edx
    c.eax = c.esp + 0x10u;  // 005E7AEC lea eax, [esp+0x10]
    c.edi = c.edi + 0x7A0u;  // 005E7AF0 add edi, 0x7A0
    Push(c, c.eax);  // 005E7AF6 push eax
    c.ecx = c.edi;  // 005E7AF7 mov ecx, edi
    W32(c.esp + 0x1Cu, c.esi);  // 005E7AF9 mov [esp+0x1C], esi
    CallAt(c, 0x004B19E0, 0x005E7B02);  // 005E7AFD call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 005E7B02 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 005E7B05 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 005E7B0B jnz 0x005E7B3A
        LoadSS(c, 0, R32(0x922EACu));  // 005E7B0D movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005E7B15 movss [esp+0x14], xmm0
        c.ecx = R32(c.esp + 0x14u);  // 005E7B1B mov ecx, [esp+0x14]
        c.edx = c.esp + 0xCu;  // 005E7B1F lea edx, [esp+0x0C]
        Push(c, c.edx);  // 005E7B23 push edx
        c.eax = c.esp + 0x20u;  // 005E7B24 lea eax, [esp+0x20]
        W32(c.esp + 0x14u, c.ecx);  // 005E7B28 mov [esp+0x14], ecx
        Push(c, c.eax);  // 005E7B2C push eax
        c.ecx = c.edi;  // 005E7B2D mov ecx, edi
        W32(c.esp + 0x14u, c.esi);  // 005E7B2F mov [esp+0x14], esi
        CallAt(c, 0x004B2620, 0x005E7B38);  // 005E7B33 call 0x004B2620
        c.eax = R32(c.eax);  // 005E7B38 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 005E7B3A xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 005E7B3D movss [eax+0x0C], xmm0
    c.edi = R32(0x921EBCu);  // 005E7B42 mov edi, [0x00921EBC]
    c.ecx = c.esp + 0x14u;  // 005E7B48 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005E7B4C push ecx
    c.edx = c.esp + 0x10u;  // 005E7B4D lea edx, [esp+0x10]
    c.edi = c.edi + 0x2E8u;  // 005E7B51 add edi, 0x2E8
    Push(c, c.edx);  // 005E7B57 push edx
    c.ecx = c.edi;  // 005E7B58 mov ecx, edi
    W32(c.esp + 0x1Cu, c.esi);  // 005E7B5A mov [esp+0x1C], esi
    CallAt(c, 0x0045E6D0, 0x005E7B63);  // 005E7B5E call 0x0045E6D0
    c.eax = R32(c.edi + 0x8u);  // 005E7B63 mov eax, [edi+0x08]
    c.ecx = R32(c.esp + 0xCu);  // 005E7B66 mov ecx, [esp+0x0C]
    if (c.ecx == c.eax) {  // 005E7B6C jnz 0x005E7B8E
        c.eax = R32(0x922EC0u);  // 005E7B6E mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x14u;  // 005E7B73 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005E7B77 push ecx
        c.edx = c.esp + 0x20u;  // 005E7B78 lea edx, [esp+0x20]
        Push(c, c.edx);  // 005E7B7C push edx
        c.ecx = c.edi;  // 005E7B7D mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 005E7B7F mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.eax);  // 005E7B83 mov [esp+0x20], eax
        CallAt(c, 0x004608A0, 0x005E7B8C);  // 005E7B87 call 0x004608A0
        c.ecx = R32(c.eax);  // 005E7B8C mov ecx, [eax]
    }
    c.eax = R32(c.esp + 0x40u);  // 005E7B8E mov eax, [esp+0x40]
    W32(c.esp + 0x40u, c.eax);  // 005E7B92 mov [esp+0x40], eax
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 005E7B96 movss xmm0, dword ptr [esp+0x40]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 005E7BA3 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 005E7BA7 jnp 0x005E7BB2
        c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 005E7BA9 cvttss2si edx, xmm0
        W32(c.ecx + 0xCu, c.edx);  // 005E7BAD mov [ecx+0x0C], edx
        goto loc_005E7BBA;  // 005E7BB0 jmp 0x005E7BBA
    }
    c.eax = R32(0x922EC0u);  // 005E7BB2 mov eax, [0x00922EC0]
    W32(c.ecx + 0xCu, c.eax);  // 005E7BB7 mov [ecx+0x0C], eax
loc_005E7BBA:
    c.edi = R32(0x921EBCu);  // 005E7BBA mov edi, [0x00921EBC]
    c.ecx = c.esp + 0x40u;  // 005E7BC0 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 005E7BC4 push ecx
    c.edx = c.esp + 0x18u;  // 005E7BC5 lea edx, [esp+0x18]
    c.edi = c.edi + 0x208u;  // 005E7BC9 add edi, 0x208
    Push(c, c.edx);  // 005E7BCF push edx
    c.ecx = c.edi;  // 005E7BD0 mov ecx, edi
    W32(c.esp + 0x48u, c.esi);  // 005E7BD2 mov [esp+0x48], esi
    CallAt(c, 0x0045E6D0, 0x005E7BDB);  // 005E7BD6 call 0x0045E6D0
    c.eax = R32(c.edi + 0x8u);  // 005E7BDB mov eax, [edi+0x08]
    c.ecx = R32(c.esp + 0x14u);  // 005E7BDE mov ecx, [esp+0x14]
    if (c.ecx == c.eax) {  // 005E7BE4 jnz 0x005E7C06
        c.eax = R32(0x922EC0u);  // 005E7BE6 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x14u;  // 005E7BEB lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005E7BEF push ecx
        c.edx = c.esp + 0x20u;  // 005E7BF0 lea edx, [esp+0x20]
        Push(c, c.edx);  // 005E7BF4 push edx
        c.ecx = c.edi;  // 005E7BF5 mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 005E7BF7 mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.eax);  // 005E7BFB mov [esp+0x20], eax
        CallAt(c, 0x004608A0, 0x005E7C04);  // 005E7BFF call 0x004608A0
        c.ecx = R32(c.eax);  // 005E7C04 mov ecx, [eax]
    }
    c.eax = R32(c.esp + 0x44u);  // 005E7C06 mov eax, [esp+0x44]
    W32(c.esp + 0x40u, c.eax);  // 005E7C0A mov [esp+0x40], eax
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 005E7C0E movss xmm0, dword ptr [esp+0x40]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 005E7C1B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 005E7C1F jnp 0x005E7C2A
        c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 005E7C21 cvttss2si edx, xmm0
        W32(c.ecx + 0xCu, c.edx);  // 005E7C25 mov [ecx+0x0C], edx
        goto loc_005E7C32;  // 005E7C28 jmp 0x005E7C32
    }
    c.eax = R32(0x922EC0u);  // 005E7C2A mov eax, [0x00922EC0]
    W32(c.ecx + 0xCu, c.eax);  // 005E7C2F mov [ecx+0x0C], eax
loc_005E7C32:
    c.edi = R32(0x921EBCu);  // 005E7C32 mov edi, [0x00921EBC]
    c.ecx = c.esp + 0x40u;  // 005E7C38 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 005E7C3C push ecx
    c.edx = c.esp + 0x48u;  // 005E7C3D lea edx, [esp+0x48]
    c.edi = c.edi + 0x71Cu;  // 005E7C41 add edi, 0x71C
    Push(c, c.edx);  // 005E7C47 push edx
    c.ecx = c.edi;  // 005E7C48 mov ecx, edi
    W32(c.esp + 0x48u, c.esi);  // 005E7C4A mov [esp+0x48], esi
    CallAt(c, 0x0045E6D0, 0x005E7C53);  // 005E7C4E call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 005E7C53 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x44u);  // 005E7C56 mov eax, [esp+0x44]
    if (c.eax == c.ecx) {  // 005E7C5C jnz 0x005E7C7E
        c.eax = R32(0x922EC0u);  // 005E7C5E mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x14u;  // 005E7C63 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005E7C67 push ecx
        c.edx = c.esp + 0x20u;  // 005E7C68 lea edx, [esp+0x20]
        Push(c, c.edx);  // 005E7C6C push edx
        c.ecx = c.edi;  // 005E7C6D mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 005E7C6F mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.eax);  // 005E7C73 mov [esp+0x20], eax
        CallAt(c, 0x004608A0, 0x005E7C7C);  // 005E7C77 call 0x004608A0
        c.eax = R32(c.eax);  // 005E7C7C mov eax, [eax]
    }
    c.ebx = 0u;  // 005E7C7E xor ebx, ebx
    W32(c.eax + 0xCu, c.ebx);  // 005E7C80 mov [eax+0x0C], ebx
    c.ecx = R32(0x921EBCu);  // 005E7C83 mov ecx, [0x00921EBC]
    Push(c, 0x80A850u);  // 005E7C89 push 0x80A850
    c.eax = c.esp + 0x44u;  // 005E7C8E lea eax, [esp+0x44]
    Push(c, c.eax);  // 005E7C92 push eax
    c.ecx = c.ecx + 0x488u;  // 005E7C93 add ecx, 0x488
    W32(c.esp + 0x48u, c.esi);  // 005E7C99 mov [esp+0x48], esi
    CallAt(c, 0x00461120, 0x005E7CA2);  // 005E7C9D call 0x00461120
    c.ecx = c.eax;  // 005E7CA2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005E7CA9);  // 005E7CA4 call 0x0011DD20
    W32(c.esp + 0x24u, c.ebx);  // 005E7CA9 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 005E7CAD mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 005E7CB1 mov [esp+0x2C], ebx
    Push(c, 0x80CBE8u);  // 005E7CB5 push 0x80CBE8
    c.ecx = c.esp + 0x44u;  // 005E7CBA lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.ebx);  // 005E7CBE mov [esp+0x3C], ebx
    CallAt(c, 0x0011EB50, 0x005E7CC7);  // 005E7CC2 call 0x0011EB50
    Push(c, c.ebx);  // 005E7CC7 push ebx
    c.ecx = c.esp + 0x28u;  // 005E7CC8 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005E7CCC push ecx
    c.eax = 0x2D36ED4Eu;  // 005E7CCD mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005E7CD2 push eax
    c.edx = c.esp + 0x4Cu;  // 005E7CD3 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 005E7CD7 push edx
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 005E7CD8 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011F5D0, 0x005E7CE2);  // 005E7CDD call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005E7CE2 add esp, 0x10
    c.ecx = c.esp + 0x40u;  // 005E7CE5 lea ecx, [esp+0x40]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005E7CE9 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005E7CF2);  // 005E7CED call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005E7CF2 mov eax, [0x00921EBC]
    if (c.eax != c.ebx) {  // 005E7CF9 jz 0x005E7D00
        c.edi = c.eax + 0x4u;  // 005E7CFB lea edi, [eax+0x04]
        goto loc_005E7D02;  // 005E7CFE jmp 0x005E7D02
    }
    c.edi = 0u;  // 005E7D00 xor edi, edi
loc_005E7D02:
    Push(c, 0x808EE4u);  // 005E7D02 push 0x808EE4
    c.ecx = c.esp + 0x48u;  // 005E7D07 lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x005E7D10);  // 005E7D0B call 0x0011EB50
    c.ecx = c.esp + 0x40u;  // 005E7D10 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 005E7D14 push ecx
    Push(c, c.eax);  // 005E7D15 push eax
    c.edx = c.esp + 0x2Cu;  // 005E7D16 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 005E7D1A push edx
    Push(c, c.ecx);  // 005E7D1B push ecx
    c.ecx = R32(c.edi);  // 005E7D1C mov ecx, [edi]
    c.eax = c.esp;  // 005E7D1E mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005E7D20 mov [esp+0x24], esp
    Push(c, 0x172840u);  // 005E7D24 push 0x172840
    Push(c, c.ebx);  // 005E7D29 push ebx
    Push(c, c.ebx);  // 005E7D2A push ebx
    Push(c, c.ebx);  // 005E7D2B push ebx
    Push(c, c.ebx);  // 005E7D2C push ebx
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 005E7D2D mov byte ptr [esp+0x5C], 0x02
    W32(c.esp + 0x64u, c.esi);  // 005E7D32 mov [esp+0x64], esi
    W32(c.eax, c.ecx);  // 005E7D36 mov [eax], ecx
    CallAt(c, 0x00602B40, 0x005E7D3D);  // 005E7D38 call 0x00602B40
    c.esp = c.esp + 0x24u;  // 005E7D3D add esp, 0x24
    c.ecx = c.esp + 0x44u;  // 005E7D40 lea ecx, [esp+0x44]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005E7D44 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x005E7D4D);  // 005E7D48 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 005E7D4D mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005E7D53 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 005E7D5B jz 0x005E7D66
        Push(c, c.eax);  // 005E7D5D push eax
        CallAt(c, 0x002F5E10, 0x005E7D63);  // 005E7D5E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005E7D63 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 005E7D66 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 005E7D6A pop edi
    c.esi = Pop(c);  // 005E7D6B pop esi
    W32(c.fs_base, c.ecx);  // 005E7D6C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E7D73 pop ebx
    c.esp = c.esp + 0x30u;  // 005E7D74 add esp, 0x30
    return Ret(c);  // 005E7D77 ret
}

// BroLvl_gela_CeilingDust (005E88E0): the fx dust_ceiling_lg registered in the level's maps; the texts dust_ceiling_lg; calls HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, StringMap_Index_PROLOGUE_461120, ScriptString_SetText, Scr_GetArgStrings, Scr_StartThread_ent_arrent_f_f_hash_hash_GELA, Scr_Free, ScriptString_Release; an SEH frame
void BroLvl_gela_CeilingDust(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005E88E0 push 0xFFFFFFFF
    Push(c, 0x351B9Fu);  // 005E88E2 push 0x351B9F
    c.eax = R32(c.fs_base);  // 005E88E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E88ED push eax
    W32(c.fs_base, c.esp);  // 005E88EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 005E88F5 sub esp, 0x24
    Push(c, c.ebx);  // 005E88F8 push ebx
    Push(c, c.esi);  // 005E88F9 push esi
    Push(c, c.edi);  // 005E88FA push edi
    c.edi = R32(0x921EBCu);  // 005E88FB mov edi, [0x00921EBC]
    c.eax = c.esp + 0xCu;  // 005E8901 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005E8905 push eax
    c.ecx = c.esp + 0x14u;  // 005E8906 lea ecx, [esp+0x14]
    c.edi = c.edi + 0x690u;  // 005E890A add edi, 0x690
    Push(c, c.ecx);  // 005E8910 push ecx
    c.ebx = 0u;  // 005E8911 xor ebx, ebx
    c.esi = 0xDFA2EE59u;  // 005E8913 mov esi, 0xDFA2EE59
    c.ecx = c.edi;  // 005E8918 mov ecx, edi
    W32(c.esp + 0x40u, c.ebx);  // 005E891A mov [esp+0x40], ebx
    W32(c.esp + 0x14u, c.esi);  // 005E891E mov [esp+0x14], esi
    CallAt(c, 0x004B19E0, 0x005E8927);  // 005E8922 call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 005E8927 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005E892A mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 005E8930 jnz 0x005E895F
        LoadSS(c, 0, R32(0x922EACu));  // 005E8932 movss xmm0, dword ptr [0x00922EAC]
        c.eax = c.esp + 0x1Cu;  // 005E893A lea eax, [esp+0x1C]
        Push(c, c.eax);  // 005E893E push eax
        c.ecx = c.esp + 0x18u;  // 005E893F lea ecx, [esp+0x18]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005E8943 movss [esp+0x14], xmm0
        c.edx = R32(c.esp + 0x14u);  // 005E8949 mov edx, [esp+0x14]
        Push(c, c.ecx);  // 005E894D push ecx
        c.ecx = c.edi;  // 005E894E mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 005E8950 mov [esp+0x24], esi
        W32(c.esp + 0x28u, c.edx);  // 005E8954 mov [esp+0x28], edx
        CallAt(c, 0x004B2620, 0x005E895D);  // 005E8958 call 0x004B2620
        c.eax = R32(c.eax);  // 005E895D mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 005E895F xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 005E8962 movss [eax+0x0C], xmm0
    c.edi = R32(0x921EBCu);  // 005E8967 mov edi, [0x00921EBC]
    c.edx = c.esp + 0x10u;  // 005E896D lea edx, [esp+0x10]
    Push(c, c.edx);  // 005E8971 push edx
    c.eax = c.esp + 0x10u;  // 005E8972 lea eax, [esp+0x10]
    c.edi = c.edi + 0x7A0u;  // 005E8976 add edi, 0x7A0
    Push(c, c.eax);  // 005E897C push eax
    c.ecx = c.edi;  // 005E897D mov ecx, edi
    W32(c.esp + 0x18u, c.esi);  // 005E897F mov [esp+0x18], esi
    CallAt(c, 0x004B19E0, 0x005E8988);  // 005E8983 call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 005E8988 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 005E898B mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 005E8991 jnz 0x005E89C0
        LoadSS(c, 0, R32(0x922EACu));  // 005E8993 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005E899B movss [esp+0x10], xmm0
        c.ecx = R32(c.esp + 0x10u);  // 005E89A1 mov ecx, [esp+0x10]
        c.edx = c.esp + 0x1Cu;  // 005E89A5 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 005E89A9 push edx
        c.eax = c.esp + 0x18u;  // 005E89AA lea eax, [esp+0x18]
        W32(c.esp + 0x24u, c.ecx);  // 005E89AE mov [esp+0x24], ecx
        Push(c, c.eax);  // 005E89B2 push eax
        c.ecx = c.edi;  // 005E89B3 mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 005E89B5 mov [esp+0x24], esi
        CallAt(c, 0x004B2620, 0x005E89BE);  // 005E89B9 call 0x004B2620
        c.eax = R32(c.eax);  // 005E89BE mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 005E89C0 xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 005E89C3 movss [eax+0x0C], xmm0
    c.edi = R32(0x921EBCu);  // 005E89C8 mov edi, [0x00921EBC]
    c.ecx = c.esp + 0x10u;  // 005E89CE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005E89D2 push ecx
    c.edx = c.esp + 0x10u;  // 005E89D3 lea edx, [esp+0x10]
    c.edi = c.edi + 0x2E8u;  // 005E89D7 add edi, 0x2E8
    Push(c, c.edx);  // 005E89DD push edx
    c.ecx = c.edi;  // 005E89DE mov ecx, edi
    W32(c.esp + 0x18u, c.esi);  // 005E89E0 mov [esp+0x18], esi
    CallAt(c, 0x0045E6D0, 0x005E89E9);  // 005E89E4 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 005E89E9 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 005E89EC mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 005E89F2 jnz 0x005E8A14
        c.eax = R32(0x922EC0u);  // 005E89F4 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x1Cu;  // 005E89F9 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 005E89FD push ecx
        c.edx = c.esp + 0x18u;  // 005E89FE lea edx, [esp+0x18]
        Push(c, c.edx);  // 005E8A02 push edx
        c.ecx = c.edi;  // 005E8A03 mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 005E8A05 mov [esp+0x24], esi
        W32(c.esp + 0x28u, c.eax);  // 005E8A09 mov [esp+0x28], eax
        CallAt(c, 0x004608A0, 0x005E8A12);  // 005E8A0D call 0x004608A0
        c.eax = R32(c.eax);  // 005E8A12 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x5u);  // 005E8A14 mov dword ptr [eax+0x0C], 0x05
    c.edi = R32(0x921EBCu);  // 005E8A1B mov edi, [0x00921EBC]
    c.eax = c.esp + 0x10u;  // 005E8A21 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005E8A25 push eax
    c.ecx = c.esp + 0x10u;  // 005E8A26 lea ecx, [esp+0x10]
    c.edi = c.edi + 0x208u;  // 005E8A2A add edi, 0x208
    Push(c, c.ecx);  // 005E8A30 push ecx
    c.ecx = c.edi;  // 005E8A31 mov ecx, edi
    W32(c.esp + 0x18u, c.esi);  // 005E8A33 mov [esp+0x18], esi
    CallAt(c, 0x0045E6D0, 0x005E8A3C);  // 005E8A37 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 005E8A3C mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 005E8A3F mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 005E8A45 jnz 0x005E8A68
        c.edx = R32(0x922EC0u);  // 005E8A47 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x1Cu;  // 005E8A4D lea eax, [esp+0x1C]
        Push(c, c.eax);  // 005E8A51 push eax
        c.ecx = c.esp + 0x18u;  // 005E8A52 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 005E8A56 push ecx
        c.ecx = c.edi;  // 005E8A57 mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 005E8A59 mov [esp+0x24], esi
        W32(c.esp + 0x28u, c.edx);  // 005E8A5D mov [esp+0x28], edx
        CallAt(c, 0x004608A0, 0x005E8A66);  // 005E8A61 call 0x004608A0
        c.eax = R32(c.eax);  // 005E8A66 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x8u);  // 005E8A68 mov dword ptr [eax+0x0C], 0x08
    c.edi = R32(0x921EBCu);  // 005E8A6F mov edi, [0x00921EBC]
    c.edx = c.esp + 0x10u;  // 005E8A75 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005E8A79 push edx
    c.eax = c.esp + 0x10u;  // 005E8A7A lea eax, [esp+0x10]
    c.edi = c.edi + 0x71Cu;  // 005E8A7E add edi, 0x71C
    Push(c, c.eax);  // 005E8A84 push eax
    c.ecx = c.edi;  // 005E8A85 mov ecx, edi
    W32(c.esp + 0x18u, c.esi);  // 005E8A87 mov [esp+0x18], esi
    CallAt(c, 0x0045E6D0, 0x005E8A90);  // 005E8A8B call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 005E8A90 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 005E8A93 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 005E8A99 jnz 0x005E8ABC
        c.ecx = R32(0x922EC0u);  // 005E8A9B mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x1Cu;  // 005E8AA1 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 005E8AA5 push edx
        c.eax = c.esp + 0x18u;  // 005E8AA6 lea eax, [esp+0x18]
        W32(c.esp + 0x24u, c.ecx);  // 005E8AAA mov [esp+0x24], ecx
        Push(c, c.eax);  // 005E8AAE push eax
        c.ecx = c.edi;  // 005E8AAF mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 005E8AB1 mov [esp+0x24], esi
        CallAt(c, 0x004608A0, 0x005E8ABA);  // 005E8AB5 call 0x004608A0
        c.eax = R32(c.eax);  // 005E8ABA mov eax, [eax]
    }
    Push(c, 0x7F6134u);  // 005E8ABC push 0x7F6134
    c.ecx = c.esp + 0x14u;  // 005E8AC1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005E8AC5 push ecx
    W32(c.eax + 0xCu, c.ebx);  // 005E8AC6 mov [eax+0x0C], ebx
    c.ecx = R32(0x921EBCu);  // 005E8AC9 mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x488u;  // 005E8ACF add ecx, 0x488
    W32(c.esp + 0x18u, c.esi);  // 005E8AD5 mov [esp+0x18], esi
    CallAt(c, 0x00461120, 0x005E8ADE);  // 005E8AD9 call 0x00461120
    c.ecx = c.eax;  // 005E8ADE mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005E8AE5);  // 005E8AE0 call 0x0011DD20
    c.edi = R32(0x921EBCu);  // 005E8AE5 mov edi, [0x00921EBC]
    c.edx = c.esp + 0x10u;  // 005E8AEB lea edx, [esp+0x10]
    Push(c, c.edx);  // 005E8AEF push edx
    c.eax = c.esp + 0x10u;  // 005E8AF0 lea eax, [esp+0x10]
    c.edi = c.edi + 0x430u;  // 005E8AF4 add edi, 0x430
    Push(c, c.eax);  // 005E8AFA push eax
    c.ecx = c.edi;  // 005E8AFB mov ecx, edi
    W32(c.esp + 0x18u, c.esi);  // 005E8AFD mov [esp+0x18], esi
    CallAt(c, 0x0045E6D0, 0x005E8B06);  // 005E8B01 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 005E8B06 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 005E8B09 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 005E8B0F jnz 0x005E8B32
        c.ecx = R32(0x922EC0u);  // 005E8B11 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x1Cu;  // 005E8B17 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 005E8B1B push edx
        c.eax = c.esp + 0x18u;  // 005E8B1C lea eax, [esp+0x18]
        W32(c.esp + 0x24u, c.ecx);  // 005E8B20 mov [esp+0x24], ecx
        Push(c, c.eax);  // 005E8B24 push eax
        c.ecx = c.edi;  // 005E8B25 mov ecx, edi
        W32(c.esp + 0x24u, c.esi);  // 005E8B27 mov [esp+0x24], esi
        CallAt(c, 0x004608A0, 0x005E8B30);  // 005E8B2B call 0x004608A0
        c.eax = R32(c.eax);  // 005E8B30 mov eax, [eax]
    }
    c.ecx = 0x1u;  // 005E8B32 mov ecx, 0x01
    W32(c.eax + 0xCu, c.ecx);  // 005E8B37 mov [eax+0x0C], ecx
    W32(c.esp + 0x24u, c.ebx);  // 005E8B3A mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 005E8B3E mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 005E8B42 mov [esp+0x2C], ebx
    c.eax = R32(c.esp + 0x44u);  // 005E8B46 mov eax, [esp+0x44]
    W8(c.esp + 0x38u, uint8_t((c.ecx & 0xFF)));  // 005E8B4A mov byte ptr [esp+0x38], cl
    ua = c.eax; ub = R32(0x922EB4u);
    Push(c, c.ebx);  // 005E8B54 push ebx
    c.ecx = c.esp + 0x28u;  // 005E8B55 lea ecx, [esp+0x28]
    c.edx = c.esp + 0x44u;  // 005E8B59 lea edx, [esp+0x44]
    Push(c, c.ecx);  // 005E8B5D push ecx
    if (ua == ub) {  // 005E8B5E jnz 0x005E8B65
        c.eax = 0x2D36ED4Eu;  // 005E8B60 mov eax, 0x2D36ED4E
    }
    Push(c, c.eax);  // 005E8B65 push eax
    Push(c, c.edx);  // 005E8B66 push edx
    CallAt(c, 0x0011F5D0, 0x005E8B6C);  // 005E8B67 call 0x0011F5D0
    c.eax = R32(0x921EBCu);  // 005E8B6C mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005E8B71 add esp, 0x10
    if (c.eax != c.ebx) {  // 005E8B76 jz 0x005E8B7D
        c.ecx = c.eax + 0x4u;  // 005E8B78 lea ecx, [eax+0x04]
        goto loc_005E8B7F;  // 005E8B7B jmp 0x005E8B7F
    }
    c.ecx = 0u;  // 005E8B7D xor ecx, ecx
loc_005E8B7F:
    LoadSS(c, 0, R32(0x83EF08u));  // 005E8B7F movss xmm0, dword ptr [0x0083EF08]
    c.eax = c.esp + 0x44u;  // 005E8B87 lea eax, [esp+0x44]
    Push(c, c.eax);  // 005E8B8B push eax
    c.edx = c.esp + 0x14u;  // 005E8B8C lea edx, [esp+0x14]
    Push(c, c.edx);  // 005E8B90 push edx
    c.eax = c.esp + 0x14u;  // 005E8B91 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005E8B95 push eax
    c.edx = c.esp + 0x20u;  // 005E8B96 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005E8B9A push edx
    c.eax = c.esp + 0x34u;  // 005E8B9B lea eax, [esp+0x34]
    Push(c, c.eax);  // 005E8B9F push eax
    Push(c, c.ecx);  // 005E8BA0 push ecx
    c.ecx = R32(c.ecx);  // 005E8BA1 mov ecx, [ecx]
    c.eax = c.esp;  // 005E8BA3 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005E8BA5 mov [esp+0x34], esp
    Push(c, 0x173AD0u);  // 005E8BA9 push 0x173AD0
    Push(c, c.ebx);  // 005E8BAE push ebx
    Push(c, c.ebx);  // 005E8BAF push ebx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005E8BB0 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83EB98u));  // 005E8BB6 movss xmm0, dword ptr [0x0083EB98]
    Push(c, c.ebx);  // 005E8BBE push ebx
    Push(c, c.ebx);  // 005E8BBF push ebx
    W32(c.esp + 0x70u, c.esi);  // 005E8BC0 mov [esp+0x70], esi
    W32(c.esp + 0x3Cu, 0x8BAA2E62u);  // 005E8BC4 mov dword ptr [esp+0x3C], 0x8BAA2E62
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005E8BCC movss [esp+0x40], xmm0
    W32(c.eax, c.ecx);  // 005E8BD2 mov [eax], ecx
    CallAt(c, 0x00602BD0, 0x005E8BD9);  // 005E8BD4 call 0x00602BD0
    c.eax = R32(c.esp + 0x50u);  // 005E8BD9 mov eax, [esp+0x50]
    c.esp = c.esp + 0x2Cu;  // 005E8BDD add esp, 0x2C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 005E8BE2 mov byte ptr [esp+0x38], bl
    if (ua != ub) {  // 005E8BE6 jz 0x005E8BF1
        Push(c, c.eax);  // 005E8BE8 push eax
        CallAt(c, 0x002F5E10, 0x005E8BEE);  // 005E8BE9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005E8BEE add esp, 0x04
    }
    c.ecx = c.esp + 0x40u;  // 005E8BF1 lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005E8BF5 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005E8C02);  // 005E8BFD call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 005E8C02 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 005E8C06 pop edi
    c.esi = Pop(c);  // 005E8C07 pop esi
    W32(c.fs_base, c.ecx);  // 005E8C08 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E8C0F pop ebx
    c.esp = c.esp + 0x30u;  // 005E8C10 add esp, 0x30
    return Ret(c);  // 005E8C13 ret
}

// BroLvl_gela_Event8Mortars (005E8C20): the texts artillery_sand, event8_mortars, event8_mortars_stop; calls HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, StringMap_Index_PROLOGUE_461120, ScriptString_SetText, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_StartThread_ent_vec_f_str_GELA, Scr_Free; an SEH frame
void BroLvl_gela_Event8Mortars(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005E8C20 push 0xFFFFFFFF
    Push(c, 0x351BC1u);  // 005E8C22 push 0x351BC1
    c.eax = R32(c.fs_base);  // 005E8C27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E8C2D push eax
    W32(c.fs_base, c.esp);  // 005E8C2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005E8C35 sub esp, 0x20
    Push(c, c.ebx);  // 005E8C38 push ebx
    Push(c, c.esi);  // 005E8C39 push esi
    c.esi = R32(0x921EBCu);  // 005E8C3A mov esi, [0x00921EBC]
    Push(c, c.edi);  // 005E8C40 push edi
    c.eax = c.esp + 0xCu;  // 005E8C41 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005E8C45 push eax
    c.ecx = c.esp + 0x14u;  // 005E8C46 lea ecx, [esp+0x14]
    c.esi = c.esi + 0x2E8u;  // 005E8C4A add esi, 0x2E8
    Push(c, c.ecx);  // 005E8C50 push ecx
    c.edi = 0x2C509C05u;  // 005E8C51 mov edi, 0x2C509C05
    c.ecx = c.esi;  // 005E8C56 mov ecx, esi
    W32(c.esp + 0x14u, c.edi);  // 005E8C58 mov [esp+0x14], edi
    CallAt(c, 0x0045E6D0, 0x005E8C61);  // 005E8C5C call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005E8C61 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005E8C64 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 005E8C6A jnz 0x005E8C8D
        c.edx = R32(0x922EC0u);  // 005E8C6C mov edx, [0x00922EC0]
        c.eax = c.esp + 0x18u;  // 005E8C72 lea eax, [esp+0x18]
        Push(c, c.eax);  // 005E8C76 push eax
        c.ecx = c.esp + 0x14u;  // 005E8C77 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005E8C7B push ecx
        c.ecx = c.esi;  // 005E8C7C mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 005E8C7E mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.edx);  // 005E8C82 mov [esp+0x24], edx
        CallAt(c, 0x004608A0, 0x005E8C8B);  // 005E8C86 call 0x004608A0
        c.eax = R32(c.eax);  // 005E8C8B mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x1u);  // 005E8C8D mov dword ptr [eax+0x0C], 0x01
    c.esi = R32(0x921EBCu);  // 005E8C94 mov esi, [0x00921EBC]
    c.edx = c.esp + 0x10u;  // 005E8C9A lea edx, [esp+0x10]
    Push(c, c.edx);  // 005E8C9E push edx
    c.eax = c.esp + 0x10u;  // 005E8C9F lea eax, [esp+0x10]
    c.esi = c.esi + 0x208u;  // 005E8CA3 add esi, 0x208
    Push(c, c.eax);  // 005E8CA9 push eax
    c.ecx = c.esi;  // 005E8CAA mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 005E8CAC mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x005E8CB5);  // 005E8CB0 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005E8CB5 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 005E8CB8 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 005E8CBE jnz 0x005E8CE1
        c.ecx = R32(0x922EC0u);  // 005E8CC0 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x18u;  // 005E8CC6 lea edx, [esp+0x18]
        Push(c, c.edx);  // 005E8CCA push edx
        c.eax = c.esp + 0x14u;  // 005E8CCB lea eax, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 005E8CCF mov [esp+0x20], ecx
        Push(c, c.eax);  // 005E8CD3 push eax
        c.ecx = c.esi;  // 005E8CD4 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 005E8CD6 mov [esp+0x20], edi
        CallAt(c, 0x004608A0, 0x005E8CDF);  // 005E8CDA call 0x004608A0
        c.eax = R32(c.eax);  // 005E8CDF mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x4u);  // 005E8CE1 mov dword ptr [eax+0x0C], 0x04
    c.esi = R32(0x921EBCu);  // 005E8CE8 mov esi, [0x00921EBC]
    c.ecx = c.esp + 0x10u;  // 005E8CEE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005E8CF2 push ecx
    c.edx = c.esp + 0x10u;  // 005E8CF3 lea edx, [esp+0x10]
    c.esi = c.esi + 0x71Cu;  // 005E8CF7 add esi, 0x71C
    Push(c, c.edx);  // 005E8CFD push edx
    c.ecx = c.esi;  // 005E8CFE mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 005E8D00 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x005E8D09);  // 005E8D04 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005E8D09 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 005E8D0C mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 005E8D12 jnz 0x005E8D34
        c.eax = R32(0x922EC0u);  // 005E8D14 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 005E8D19 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 005E8D1D push ecx
        c.edx = c.esp + 0x14u;  // 005E8D1E lea edx, [esp+0x14]
        Push(c, c.edx);  // 005E8D22 push edx
        c.ecx = c.esi;  // 005E8D23 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 005E8D25 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.eax);  // 005E8D29 mov [esp+0x24], eax
        CallAt(c, 0x004608A0, 0x005E8D32);  // 005E8D2D call 0x004608A0
        c.eax = R32(c.eax);  // 005E8D32 mov eax, [eax]
    }
    c.ebx = 0u;  // 005E8D34 xor ebx, ebx
    W32(c.eax + 0xCu, c.ebx);  // 005E8D36 mov [eax+0x0C], ebx
    c.ecx = R32(0x921EBCu);  // 005E8D39 mov ecx, [0x00921EBC]
    Push(c, 0x80A850u);  // 005E8D3F push 0x80A850
    c.eax = c.esp + 0x14u;  // 005E8D44 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005E8D48 push eax
    c.ecx = c.ecx + 0x488u;  // 005E8D49 add ecx, 0x488
    W32(c.esp + 0x18u, c.edi);  // 005E8D4F mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x005E8D58);  // 005E8D53 call 0x00461120
    c.ecx = c.eax;  // 005E8D58 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005E8D5F);  // 005E8D5A call 0x0011DD20
    W32(c.esp + 0x20u, c.ebx);  // 005E8D5F mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 005E8D63 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 005E8D67 mov [esp+0x28], ebx
    Push(c, 0x80CCB0u);  // 005E8D6B push 0x80CCB0
    c.ecx = c.esp + 0x10u;  // 005E8D70 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebx);  // 005E8D74 mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x005E8D7D);  // 005E8D78 call 0x0011EB50
    Push(c, c.ebx);  // 005E8D7D push ebx
    c.ecx = c.esp + 0x24u;  // 005E8D7E lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005E8D82 push ecx
    c.eax = 0xD786B4Cu;  // 005E8D83 mov eax, 0xD786B4C
    Push(c, c.eax);  // 005E8D88 push eax
    c.edx = c.esp + 0x18u;  // 005E8D89 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005E8D8D push edx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 005E8D8E mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x005E8D98);  // 005E8D93 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005E8D98 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005E8D9B lea ecx, [esp+0x0C]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 005E8D9F mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x005E8DA8);  // 005E8DA3 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005E8DA8 mov eax, [0x00921EBC]
    if (c.eax != c.ebx) {  // 005E8DAF jz 0x005E8DB6
        c.esi = c.eax + 0x4u;  // 005E8DB1 lea esi, [eax+0x04]
        goto loc_005E8DB8;  // 005E8DB4 jmp 0x005E8DB8
    }
    c.esi = 0u;  // 005E8DB6 xor esi, esi
loc_005E8DB8:
    Push(c, 0x80CC9Cu);  // 005E8DB8 push 0x80CC9C
    c.ecx = c.esp + 0x10u;  // 005E8DBD lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005E8DC6);  // 005E8DC1 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 005E8DC6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005E8DCA push ecx
    Push(c, c.eax);  // 005E8DCB push eax
    c.edx = c.esp + 0x28u;  // 005E8DCC lea edx, [esp+0x28]
    Push(c, c.edx);  // 005E8DD0 push edx
    Push(c, c.ecx);  // 005E8DD1 push ecx
    c.ecx = R32(c.esi);  // 005E8DD2 mov ecx, [esi]
    c.eax = c.esp;  // 005E8DD4 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005E8DD6 mov [esp+0x28], esp
    Push(c, 0x172840u);  // 005E8DDA push 0x172840
    Push(c, c.ebx);  // 005E8DDF push ebx
    Push(c, c.ebx);  // 005E8DE0 push ebx
    Push(c, c.ebx);  // 005E8DE1 push ebx
    Push(c, c.ebx);  // 005E8DE2 push ebx
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 005E8DE3 mov byte ptr [esp+0x58], 0x02
    W32(c.esp + 0x34u, c.edi);  // 005E8DE8 mov [esp+0x34], edi
    W32(c.eax, c.ecx);  // 005E8DEC mov [eax], ecx
    CallAt(c, 0x00602B40, 0x005E8DF3);  // 005E8DEE call 0x00602B40
    c.esp = c.esp + 0x24u;  // 005E8DF3 add esp, 0x24
    c.ecx = c.esp + 0xCu;  // 005E8DF6 lea ecx, [esp+0x0C]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 005E8DFA mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x005E8E03);  // 005E8DFE call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 005E8E03 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 005E8E09 mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 005E8E11 jz 0x005E8E1C
        Push(c, c.eax);  // 005E8E13 push eax
        CallAt(c, 0x002F5E10, 0x005E8E19);  // 005E8E14 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005E8E19 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 005E8E1C mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 005E8E20 pop edi
    c.esi = Pop(c);  // 005E8E21 pop esi
    W32(c.fs_base, c.ecx);  // 005E8E22 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E8E29 pop ebx
    c.esp = c.esp + 0x2Cu;  // 005E8E2A add esp, 0x2C
    return Ret(c);  // 005E8E2D ret
}

// BroLvl_gela_Event10CeilingParticles (005E8E30): the texts dust_ceiling_lg, event10_cieling_particles; calls HashMap_Find_ORAN, HashMap_Insert_ORAN, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, StringMap_Index_PROLOGUE_461120, ScriptString_SetText, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, Scr_StartThread_ent_arrent_f_f_hash_hash_GELA, Scr_Free; an SEH frame
void BroLvl_gela_Event10CeilingParticles(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005E8E30 push 0xFFFFFFFF
    Push(c, 0x351BDBu);  // 005E8E32 push 0x351BDB
    c.eax = R32(c.fs_base);  // 005E8E37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E8E3D push eax
    W32(c.fs_base, c.esp);  // 005E8E3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 005E8E45 sub esp, 0x28
    Push(c, c.ebx);  // 005E8E48 push ebx
    Push(c, c.esi);  // 005E8E49 push esi
    c.esi = R32(0x921EBCu);  // 005E8E4A mov esi, [0x00921EBC]
    Push(c, c.edi);  // 005E8E50 push edi
    c.eax = c.esp + 0xCu;  // 005E8E51 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005E8E55 push eax
    c.ecx = c.esp + 0x14u;  // 005E8E56 lea ecx, [esp+0x14]
    c.esi = c.esi + 0x690u;  // 005E8E5A add esi, 0x690
    Push(c, c.ecx);  // 005E8E60 push ecx
    c.edi = 0xDFA2EE59u;  // 005E8E61 mov edi, 0xDFA2EE59
    c.ecx = c.esi;  // 005E8E66 mov ecx, esi
    W32(c.esp + 0x14u, c.edi);  // 005E8E68 mov [esp+0x14], edi
    CallAt(c, 0x004B19E0, 0x005E8E71);  // 005E8E6C call 0x004B19E0
    c.ecx = R32(c.esi + 0x8u);  // 005E8E71 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005E8E74 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 005E8E7A jnz 0x005E8EA9
        LoadSS(c, 0, R32(0x922EACu));  // 005E8E7C movss xmm0, dword ptr [0x00922EAC]
        c.eax = c.esp + 0x20u;  // 005E8E84 lea eax, [esp+0x20]
        Push(c, c.eax);  // 005E8E88 push eax
        c.ecx = c.esp + 0x1Cu;  // 005E8E89 lea ecx, [esp+0x1C]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005E8E8D movss [esp+0x14], xmm0
        c.edx = R32(c.esp + 0x14u);  // 005E8E93 mov edx, [esp+0x14]
        Push(c, c.ecx);  // 005E8E97 push ecx
        c.ecx = c.esi;  // 005E8E98 mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 005E8E9A mov [esp+0x28], edi
        W32(c.esp + 0x2Cu, c.edx);  // 005E8E9E mov [esp+0x2C], edx
        CallAt(c, 0x004B2620, 0x005E8EA7);  // 005E8EA2 call 0x004B2620
        c.eax = R32(c.eax);  // 005E8EA7 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 005E8EA9 xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 005E8EAC movss [eax+0x0C], xmm0
    c.esi = R32(0x921EBCu);  // 005E8EB1 mov esi, [0x00921EBC]
    c.edx = c.esp + 0x10u;  // 005E8EB7 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005E8EBB push edx
    c.eax = c.esp + 0x10u;  // 005E8EBC lea eax, [esp+0x10]
    c.esi = c.esi + 0x7A0u;  // 005E8EC0 add esi, 0x7A0
    Push(c, c.eax);  // 005E8EC6 push eax
    c.ecx = c.esi;  // 005E8EC7 mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 005E8EC9 mov [esp+0x18], edi
    CallAt(c, 0x004B19E0, 0x005E8ED2);  // 005E8ECD call 0x004B19E0
    c.ecx = R32(c.esi + 0x8u);  // 005E8ED2 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 005E8ED5 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 005E8EDB jnz 0x005E8F0A
        LoadSS(c, 0, R32(0x922EACu));  // 005E8EDD movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005E8EE5 movss [esp+0x10], xmm0
        c.ecx = R32(c.esp + 0x10u);  // 005E8EEB mov ecx, [esp+0x10]
        c.edx = c.esp + 0x20u;  // 005E8EEF lea edx, [esp+0x20]
        Push(c, c.edx);  // 005E8EF3 push edx
        c.eax = c.esp + 0x1Cu;  // 005E8EF4 lea eax, [esp+0x1C]
        W32(c.esp + 0x28u, c.ecx);  // 005E8EF8 mov [esp+0x28], ecx
        Push(c, c.eax);  // 005E8EFC push eax
        c.ecx = c.esi;  // 005E8EFD mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 005E8EFF mov [esp+0x28], edi
        CallAt(c, 0x004B2620, 0x005E8F08);  // 005E8F03 call 0x004B2620
        c.eax = R32(c.eax);  // 005E8F08 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 005E8F0A xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 005E8F0D movss [eax+0x0C], xmm0
    c.esi = R32(0x921EBCu);  // 005E8F12 mov esi, [0x00921EBC]
    c.ecx = c.esp + 0x10u;  // 005E8F18 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005E8F1C push ecx
    c.edx = c.esp + 0x10u;  // 005E8F1D lea edx, [esp+0x10]
    c.esi = c.esi + 0x2E8u;  // 005E8F21 add esi, 0x2E8
    Push(c, c.edx);  // 005E8F27 push edx
    c.ecx = c.esi;  // 005E8F28 mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 005E8F2A mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x005E8F33);  // 005E8F2E call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005E8F33 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 005E8F36 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 005E8F3C jnz 0x005E8F5E
        c.eax = R32(0x922EC0u);  // 005E8F3E mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x20u;  // 005E8F43 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 005E8F47 push ecx
        c.edx = c.esp + 0x1Cu;  // 005E8F48 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 005E8F4C push edx
        c.ecx = c.esi;  // 005E8F4D mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 005E8F4F mov [esp+0x28], edi
        W32(c.esp + 0x2Cu, c.eax);  // 005E8F53 mov [esp+0x2C], eax
        CallAt(c, 0x004608A0, 0x005E8F5C);  // 005E8F57 call 0x004608A0
        c.eax = R32(c.eax);  // 005E8F5C mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x3u);  // 005E8F5E mov dword ptr [eax+0x0C], 0x03
    c.esi = R32(0x921EBCu);  // 005E8F65 mov esi, [0x00921EBC]
    c.eax = c.esp + 0x10u;  // 005E8F6B lea eax, [esp+0x10]
    Push(c, c.eax);  // 005E8F6F push eax
    c.ecx = c.esp + 0x10u;  // 005E8F70 lea ecx, [esp+0x10]
    c.esi = c.esi + 0x208u;  // 005E8F74 add esi, 0x208
    Push(c, c.ecx);  // 005E8F7A push ecx
    c.ecx = c.esi;  // 005E8F7B mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 005E8F7D mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x005E8F86);  // 005E8F81 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005E8F86 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 005E8F89 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 005E8F8F jnz 0x005E8FB2
        c.edx = R32(0x922EC0u);  // 005E8F91 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x20u;  // 005E8F97 lea eax, [esp+0x20]
        Push(c, c.eax);  // 005E8F9B push eax
        c.ecx = c.esp + 0x1Cu;  // 005E8F9C lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 005E8FA0 push ecx
        c.ecx = c.esi;  // 005E8FA1 mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 005E8FA3 mov [esp+0x28], edi
        W32(c.esp + 0x2Cu, c.edx);  // 005E8FA7 mov [esp+0x2C], edx
        CallAt(c, 0x004608A0, 0x005E8FB0);  // 005E8FAB call 0x004608A0
        c.eax = R32(c.eax);  // 005E8FB0 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x7u);  // 005E8FB2 mov dword ptr [eax+0x0C], 0x07
    c.esi = R32(0x921EBCu);  // 005E8FB9 mov esi, [0x00921EBC]
    c.edx = c.esp + 0x10u;  // 005E8FBF lea edx, [esp+0x10]
    Push(c, c.edx);  // 005E8FC3 push edx
    c.eax = c.esp + 0x10u;  // 005E8FC4 lea eax, [esp+0x10]
    c.esi = c.esi + 0x71Cu;  // 005E8FC8 add esi, 0x71C
    Push(c, c.eax);  // 005E8FCE push eax
    c.ecx = c.esi;  // 005E8FCF mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 005E8FD1 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x005E8FDA);  // 005E8FD5 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005E8FDA mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 005E8FDD mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 005E8FE3 jnz 0x005E9006
        c.ecx = R32(0x922EC0u);  // 005E8FE5 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x20u;  // 005E8FEB lea edx, [esp+0x20]
        Push(c, c.edx);  // 005E8FEF push edx
        c.eax = c.esp + 0x1Cu;  // 005E8FF0 lea eax, [esp+0x1C]
        W32(c.esp + 0x28u, c.ecx);  // 005E8FF4 mov [esp+0x28], ecx
        Push(c, c.eax);  // 005E8FF8 push eax
        c.ecx = c.esi;  // 005E8FF9 mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 005E8FFB mov [esp+0x28], edi
        CallAt(c, 0x004608A0, 0x005E9004);  // 005E8FFF call 0x004608A0
        c.eax = R32(c.eax);  // 005E9004 mov eax, [eax]
    }
    Push(c, 0x7F6134u);  // 005E9006 push 0x7F6134
    c.ecx = c.esp + 0x14u;  // 005E900B lea ecx, [esp+0x14]
    c.ebx = 0u;  // 005E900F xor ebx, ebx
    Push(c, c.ecx);  // 005E9011 push ecx
    W32(c.eax + 0xCu, c.ebx);  // 005E9012 mov [eax+0x0C], ebx
    c.ecx = R32(0x921EBCu);  // 005E9015 mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x488u;  // 005E901B add ecx, 0x488
    W32(c.esp + 0x18u, c.edi);  // 005E9021 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x005E902A);  // 005E9025 call 0x00461120
    c.ecx = c.eax;  // 005E902A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005E9031);  // 005E902C call 0x0011DD20
    c.esi = R32(0x921EBCu);  // 005E9031 mov esi, [0x00921EBC]
    c.edx = c.esp + 0x10u;  // 005E9037 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005E903B push edx
    c.eax = c.esp + 0x10u;  // 005E903C lea eax, [esp+0x10]
    c.esi = c.esi + 0x430u;  // 005E9040 add esi, 0x430
    Push(c, c.eax);  // 005E9046 push eax
    c.ecx = c.esi;  // 005E9047 mov ecx, esi
    W32(c.esp + 0x18u, 0xA76E94FBu);  // 005E9049 mov dword ptr [esp+0x18], 0xA76E94FB
    CallAt(c, 0x0045E6D0, 0x005E9056);  // 005E9051 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005E9056 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 005E9059 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 005E905F jnz 0x005E9086
        c.ecx = R32(0x922EC0u);  // 005E9061 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x20u;  // 005E9067 lea edx, [esp+0x20]
        Push(c, c.edx);  // 005E906B push edx
        c.eax = c.esp + 0x1Cu;  // 005E906C lea eax, [esp+0x1C]
        W32(c.esp + 0x28u, c.ecx);  // 005E9070 mov [esp+0x28], ecx
        Push(c, c.eax);  // 005E9074 push eax
        c.ecx = c.esi;  // 005E9075 mov ecx, esi
        W32(c.esp + 0x28u, 0xA76E94FBu);  // 005E9077 mov dword ptr [esp+0x28], 0xA76E94FB
        CallAt(c, 0x004608A0, 0x005E9084);  // 005E907F call 0x004608A0
        c.eax = R32(c.eax);  // 005E9084 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x1u);  // 005E9086 mov dword ptr [eax+0x0C], 0x01
    W32(c.esp + 0x28u, c.ebx);  // 005E908D mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 005E9091 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 005E9095 mov [esp+0x30], ebx
    Push(c, 0x80CCC0u);  // 005E9099 push 0x80CCC0
    c.ecx = c.esp + 0x10u;  // 005E909E lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebx);  // 005E90A2 mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x005E90AB);  // 005E90A6 call 0x0011EB50
    Push(c, c.ebx);  // 005E90AB push ebx
    c.ecx = c.esp + 0x2Cu;  // 005E90AC lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005E90B0 push ecx
    c.eax = 0xD786B4Cu;  // 005E90B1 mov eax, 0xD786B4C
    Push(c, c.eax);  // 005E90B6 push eax
    c.edx = c.esp + 0x18u;  // 005E90B7 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005E90BB push edx
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 005E90BC mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011F5D0, 0x005E90C6);  // 005E90C1 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005E90C6 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005E90C9 lea ecx, [esp+0x0C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 005E90CD mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x005E90D6);  // 005E90D1 call 0x0011D640
    c.eax = R32(0x921EBCu);  // 005E90D6 mov eax, [0x00921EBC]
    if (c.eax != c.ebx) {  // 005E90DD jz 0x005E90E4
        c.ecx = c.eax + 0x4u;  // 005E90DF lea ecx, [eax+0x04]
        goto loc_005E90E6;  // 005E90E2 jmp 0x005E90E6
    }
    c.ecx = 0u;  // 005E90E4 xor ecx, ecx
loc_005E90E6:
    LoadSS(c, 0, R32(0x83F27Cu));  // 005E90E6 movss xmm0, dword ptr [0x0083F27C]
    c.eax = c.esp + 0x10u;  // 005E90EE lea eax, [esp+0x10]
    Push(c, c.eax);  // 005E90F2 push eax
    c.edx = c.esp + 0x10u;  // 005E90F3 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005E90F7 push edx
    c.eax = c.esp + 0x1Cu;  // 005E90F8 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005E90FC push eax
    c.edx = c.esp + 0x24u;  // 005E90FD lea edx, [esp+0x24]
    Push(c, c.edx);  // 005E9101 push edx
    c.eax = c.esp + 0x38u;  // 005E9102 lea eax, [esp+0x38]
    Push(c, c.eax);  // 005E9106 push eax
    Push(c, c.ecx);  // 005E9107 push ecx
    c.ecx = R32(c.ecx);  // 005E9108 mov ecx, [ecx]
    c.eax = c.esp;  // 005E910A mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 005E910C mov [esp+0x38], esp
    Push(c, 0x173AD0u);  // 005E9110 push 0x173AD0
    Push(c, c.ebx);  // 005E9115 push ebx
    Push(c, c.ebx);  // 005E9116 push ebx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005E9117 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EB98u));  // 005E911D movss xmm0, dword ptr [0x0083EB98]
    Push(c, c.ebx);  // 005E9125 push ebx
    Push(c, c.ebx);  // 005E9126 push ebx
    W32(c.esp + 0x3Cu, c.edi);  // 005E9127 mov [esp+0x3C], edi
    W32(c.esp + 0x38u, 0x602615Au);  // 005E912B mov dword ptr [esp+0x38], 0x602615A
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005E9133 movss [esp+0x44], xmm0
    W32(c.eax, c.ecx);  // 005E9139 mov [eax], ecx
    CallAt(c, 0x00602BD0, 0x005E9140);  // 005E913B call 0x00602BD0
    c.eax = R32(c.esp + 0x54u);  // 005E9140 mov eax, [esp+0x54]
    c.esp = c.esp + 0x2Cu;  // 005E9144 add esp, 0x2C
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 005E9149 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != ub) {  // 005E9151 jz 0x005E915C
        Push(c, c.eax);  // 005E9153 push eax
        CallAt(c, 0x002F5E10, 0x005E9159);  // 005E9154 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005E9159 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 005E915C mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 005E9160 pop edi
    c.esi = Pop(c);  // 005E9161 pop esi
    W32(c.fs_base, c.ecx);  // 005E9162 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005E9169 pop ebx
    c.esp = c.esp + 0x34u;  // 005E916A add esp, 0x34
    return Ret(c);  // 005E916D ret
}

// BroLvl_gela_CeilingDustCopy (005E9C20): the string copied and passed to FUN_005e88e0; calls ScriptString_Copy, FUN_005e88e0, ScriptString_Release; an SEH frame
void BroLvl_gela_CeilingDustCopy(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005E9C20 push 0xFFFFFFFF
    Push(c, 0x351C59u);  // 005E9C22 push 0x351C59
    c.eax = R32(c.fs_base);  // 005E9C27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005E9C2D push eax
    W32(c.fs_base, c.esp);  // 005E9C2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005E9C35 push ecx
    c.eax = R32(0x922EB4u);  // 005E9C36 mov eax, [0x00922EB4]
    Push(c, c.eax);  // 005E9C3B push eax
    Push(c, c.ecx);  // 005E9C3C push ecx
    c.edx = c.esp + 0x1Cu;  // 005E9C3D lea edx, [esp+0x1C]
    c.ecx = c.esp;  // 005E9C41 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005E9C43 mov [esp+0x08], esp
    Push(c, c.edx);  // 005E9C47 push edx
    W32(c.esp + 0x18u, 0x0u);  // 005E9C48 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x005E9C55);  // 005E9C50 call 0x0011D5E0
    CallAt(c, 0x005E88E0, 0x005E9C5A);  // 005E9C55 call 0x005E88E0
    c.esp = c.esp + 0x8u;  // 005E9C5A add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005E9C5D lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 005E9C61 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005E9C6E);  // 005E9C69 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 005E9C6E mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005E9C72 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005E9C79 add esp, 0x10
    return Ret(c);  // 005E9C7C ret
}

// BroLvl_gela_RegisterKey5EC540 (005EC540): keys of the level's map found or inserted; calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2
void BroLvl_gela_RegisterKey5EC540(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 005EC540 sub esp, 0x10
    c.ecx = R32(0x921EBCu);  // 005EC543 mov ecx, [0x00921EBC]
    Push(c, c.esi);  // 005EC549 push esi
    c.eax = c.esp + 0x4u;  // 005EC54A lea eax, [esp+0x04]
    Push(c, c.eax);  // 005EC54E push eax
    c.ecx = c.ecx + 0x19Cu;  // 005EC54F add ecx, 0x19C
    W32(c.esp + 0x10u, 0xF3E78EC8u);  // 005EC555 mov dword ptr [esp+0x10], 0xF3E78EC8
    W32(c.esp + 0x8u, 0xE8B9C7Du);  // 005EC55D mov dword ptr [esp+0x08], 0xE8B9C7D
    CallAt(c, 0x004641E0, 0x005EC56A);  // 005EC565 call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 005EC56A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005EC56E push ecx
    c.esi = c.eax;  // 005EC56F mov esi, eax
    c.edx = c.esp + 0x8u;  // 005EC571 lea edx, [esp+0x08]
    Push(c, c.edx);  // 005EC575 push edx
    c.ecx = c.esi;  // 005EC576 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005EC57D);  // 005EC578 call 0x0045E6D0
    c.eax = R32(c.esp + 0x4u);  // 005EC57D mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005EC584 jnz 0x005EC5A9
        c.eax = c.esp + 0xCu;  // 005EC586 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 005EC58A push eax
        c.ecx = c.esp + 0x8u;  // 005EC58B lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 005EC58F push ecx
        c.ecx = c.esi;  // 005EC590 mov ecx, esi
        W32(c.esp + 0x14u, 0xF3E78EC8u);  // 005EC592 mov dword ptr [esp+0x14], 0xF3E78EC8
        W32(c.esp + 0x18u, 0x0u);  // 005EC59A mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x005EC5A7);  // 005EC5A2 call 0x004608A0
        c.eax = R32(c.eax);  // 005EC5A7 mov eax, [eax]
    }
    c.edx = R32(0x8C974Cu);  // 005EC5A9 mov edx, [0x008C974C]
    W32(c.eax + 0xCu, c.edx);  // 005EC5AF mov [eax+0x0C], edx
    c.ecx = R32(0x921EBCu);  // 005EC5B2 mov ecx, [0x00921EBC]
    c.eax = c.esp + 0xCu;  // 005EC5B8 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005EC5BC push eax
    c.ecx = c.ecx + 0x19Cu;  // 005EC5BD add ecx, 0x19C
    W32(c.esp + 0x8u, 0x7CE15BDFu);  // 005EC5C3 mov dword ptr [esp+0x08], 0x7CE15BDF
    W32(c.esp + 0x10u, 0xE8B9C7Du);  // 005EC5CB mov dword ptr [esp+0x10], 0xE8B9C7D
    CallAt(c, 0x004641E0, 0x005EC5D8);  // 005EC5D3 call 0x004641E0
    c.ecx = c.esp + 0x4u;  // 005EC5D8 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 005EC5DC push ecx
    c.esi = c.eax;  // 005EC5DD mov esi, eax
    c.edx = c.esp + 0x10u;  // 005EC5DF lea edx, [esp+0x10]
    Push(c, c.edx);  // 005EC5E3 push edx
    c.ecx = c.esi;  // 005EC5E4 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005EC5EB);  // 005EC5E6 call 0x0045E6D0
    c.eax = R32(c.esp + 0xCu);  // 005EC5EB mov eax, [esp+0x0C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 005EC5F2 jnz 0x005EC625
        c.eax = c.esp + 0xCu;  // 005EC5F4 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 005EC5F8 push eax
        c.ecx = c.esp + 0x8u;  // 005EC5F9 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 005EC5FD push ecx
        c.ecx = c.esi;  // 005EC5FE mov ecx, esi
        W32(c.esp + 0x14u, 0x7CE15BDFu);  // 005EC600 mov dword ptr [esp+0x14], 0x7CE15BDF
        W32(c.esp + 0x18u, 0x0u);  // 005EC608 mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x005EC615);  // 005EC610 call 0x004608A0
        c.eax = R32(c.eax);  // 005EC615 mov eax, [eax]
        c.edx = R32(0x8C9758u);  // 005EC617 mov edx, [0x008C9758]
        W32(c.eax + 0xCu, c.edx);  // 005EC61D mov [eax+0x0C], edx
        c.esi = Pop(c);  // 005EC620 pop esi
        c.esp = c.esp + 0x10u;  // 005EC621 add esp, 0x10
        return Ret(c);  // 005EC624 ret
    }
    c.ecx = R32(0x8C9758u);  // 005EC625 mov ecx, [0x008C9758]
    W32(c.eax + 0xCu, c.ecx);  // 005EC62B mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 005EC62E pop esi
    c.esp = c.esp + 0x10u;  // 005EC62F add esp, 0x10
    return Ret(c);  // 005EC632 ret
}

// BroLvl_gela_RegisterPassenger1 (005EE150): tag_passenger1 and keys of the level's map registered; the texts tag_passenger1; calls ScriptString_FromText, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, ScriptString_Release; the script interface's 0x922620, 0x92261C, 0x9224C0, 0x922928, 0x92216C; an SEH frame
void BroLvl_gela_RegisterPassenger1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005EE150 push 0xFFFFFFFF
    Push(c, 0x351F85u);  // 005EE152 push 0x351F85
    c.eax = R32(c.fs_base);  // 005EE157 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005EE15D push eax
    W32(c.fs_base, c.esp);  // 005EE15E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 005EE165 sub esp, 0x40
    Push(c, c.esi);  // 005EE168 push esi
    Push(c, c.edi);  // 005EE169 push edi
    Push(c, 0x7FC0BCu);  // 005EE16A push 0x7FC0BC
    c.ecx = c.esp + 0x10u;  // 005EE16F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005EE178);  // 005EE173 call 0x0011EB50
    Push(c, 0x7FC0BCu);  // 005EE178 push 0x7FC0BC
    c.ecx = c.esp + 0xCu;  // 005EE17D lea ecx, [esp+0x0C]
    W32(c.esp + 0x54u, 0x0u);  // 005EE181 mov dword ptr [esp+0x54], 0x00
    CallAt(c, 0x0011EB50, 0x005EE18E);  // 005EE189 call 0x0011EB50
    c.ecx = R32(0x921EBCu);  // 005EE18E mov ecx, [0x00921EBC]
    c.eax = c.esp + 0x10u;  // 005EE194 lea eax, [esp+0x10]
    c.edi = 0x36C91AC2u;  // 005EE198 mov edi, 0x36C91AC2
    Push(c, c.eax);  // 005EE19D push eax
    c.ecx = c.ecx + 0x19Cu;  // 005EE19E add ecx, 0x19C
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 005EE1A4 mov byte ptr [esp+0x54], 0x01
    W32(c.esp + 0x1Cu, c.edi);  // 005EE1A9 mov [esp+0x1C], edi
    W32(c.esp + 0x14u, 0x86206119u);  // 005EE1AD mov dword ptr [esp+0x14], 0x86206119
    CallAt(c, 0x004641E0, 0x005EE1BA);  // 005EE1B5 call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 005EE1BA lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005EE1BE push ecx
    c.esi = c.eax;  // 005EE1BF mov esi, eax
    c.edx = c.esp + 0x14u;  // 005EE1C1 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005EE1C5 push edx
    c.ecx = c.esi;  // 005EE1C6 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005EE1CD);  // 005EE1C8 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005EE1CD mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 005EE1D0 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 005EE1D6 jnz 0x005EE1F7
        c.eax = c.esp + 0x18u;  // 005EE1D8 lea eax, [esp+0x18]
        Push(c, c.eax);  // 005EE1DC push eax
        c.ecx = c.esp + 0x14u;  // 005EE1DD lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005EE1E1 push ecx
        c.ecx = c.esi;  // 005EE1E2 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 005EE1E4 mov [esp+0x20], edi
        W32(c.esp + 0x24u, 0x0u);  // 005EE1E8 mov dword ptr [esp+0x24], 0x00
        CallAt(c, 0x004608A0, 0x005EE1F5);  // 005EE1F0 call 0x004608A0
        c.eax = R32(c.eax);  // 005EE1F5 mov eax, [eax]
    }
    c.edi = R32(c.eax + 0xCu);  // 005EE1F7 mov edi, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 005EE1FA movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x58u);  // 005EE202 mov esi, [esp+0x58]
    c.edx = c.esp + 0xCu;  // 005EE206 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005EE20A push edx
    c.eax = c.esp + 0x1Cu;  // 005EE20B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005EE20F push eax
    Push(c, c.esi);  // 005EE210 push esi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005EE211 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005EE217 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005EE21D movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x005EE229);  // 005EE223 call [0x00922620]
    c.ecx = R32(c.esp + 0x24u);  // 005EE229 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 005EE22D mov edx, [esp+0x28]
    LoadSS(c, 0, R32(0x922EB8u));  // 005EE231 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x2Cu);  // 005EE239 mov eax, [esp+0x2C]
    W32(c.esp + 0x3Cu, c.ecx);  // 005EE23D mov [esp+0x3C], ecx
    c.ecx = c.esp + 0x14u;  // 005EE241 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.edx);  // 005EE245 mov [esp+0x40], edx
    Push(c, c.ecx);  // 005EE249 push ecx
    c.edx = c.esp + 0x34u;  // 005EE24A lea edx, [esp+0x34]
    Push(c, c.edx);  // 005EE24E push edx
    Push(c, c.esi);  // 005EE24F push esi
    W32(c.esp + 0x50u, c.eax);  // 005EE250 mov [esp+0x50], eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005EE254 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005EE25A movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005EE260 movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x005EE26C);  // 005EE266 call [0x0092261C]
    c.ecx = R32(c.esp + 0x40u);  // 005EE26C mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 005EE270 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x3Cu);  // 005EE274 mov eax, [esp+0x3C]
    W32(c.esp + 0x58u, c.ecx);  // 005EE278 mov [esp+0x58], ecx
    Push(c, c.edi);  // 005EE27C push edi
    W32(c.esp + 0x60u, c.edx);  // 005EE27D mov [esp+0x60], edx
    c.ecx = c.esp + 0x4Cu;  // 005EE281 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005EE285 push ecx
    W32(c.esp + 0x5Cu, c.eax);  // 005EE286 mov [esp+0x5C], eax
    c.eax = R32(0x921EBCu);  // 005EE28A mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005EE28F mov eax, [eax+0x864]
    c.edx = c.esp + 0x5Cu;  // 005EE295 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 005EE299 push edx
    Push(c, 0x54E3B2B6u);  // 005EE29A push 0x54E3B2B6
    Push(c, c.eax);  // 005EE29F push eax
    CallAt(c, R32(0x9224C0u), 0x005EE2A6);  // 005EE2A0 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005EE2A6 add esp, 0x2C
    c.ecx = c.esp + 0x8u;  // 005EE2A9 lea ecx, [esp+0x08]
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 005EE2AD mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D640, 0x005EE2B7);  // 005EE2B2 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 005EE2B7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 005EE2BB mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005EE2C8);  // 005EE2C3 call 0x0011D640
    Push(c, 0xCu);  // 005EE2C8 push 0x0C
    CallAt(c, R32(0x922928u), 0x005EE2D0);  // 005EE2CA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005EE2D0 add esp, 0x04
    if (c.eax != 0) {  // 005EE2D5 jz 0x005EE2E9
        W32(c.eax, 0x7F5BA0u);  // 005EE2D7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5ED520u);  // 005EE2DD mov dword ptr [eax+0x04], 0x5ED520
        W32(c.eax + 0x8u, c.esi);  // 005EE2E4 mov [eax+0x08], esi
        goto loc_005EE2EB;  // 005EE2E7 jmp 0x005EE2EB
    }
    c.eax = 0u;  // 005EE2E9 xor eax, eax
loc_005EE2EB:
    Push(c, 0x0u);  // 005EE2EB push 0x00
    Push(c, c.eax);  // 005EE2ED push eax
    Push(c, c.esi);  // 005EE2EE push esi
    Push(c, 0x0u);  // 005EE2EF push 0x00
    Push(c, 0x0u);  // 005EE2F1 push 0x00
    Push(c, 0x0u);  // 005EE2F3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005EE2FB);  // 005EE2F5 call [0x0092216C]
    c.ecx = R32(c.esp + 0x60u);  // 005EE2FB mov ecx, [esp+0x60]
    c.esp = c.esp + 0x18u;  // 005EE2FF add esp, 0x18
    c.edi = Pop(c);  // 005EE302 pop edi
    c.esi = Pop(c);  // 005EE303 pop esi
    W32(c.fs_base, c.ecx);  // 005EE304 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x4Cu;  // 005EE30B add esp, 0x4C
    return Ret(c);  // 005EE30E ret
}

// BroLvl_gela_SetupWoundedDrones (005F09D0): the texts gela_wounded, c_1stInfsic_01, worldmodel_m1, G_TOMP_world; calls StringMap_Index_PROLOGUE_461120, ScriptString_SetText, HashMap_Index_PROLOGUE_4642B0, StringMap_Index_PROLOGUE_461230
void BroLvl_gela_SetupWoundedDrones(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 005F09D0 sub esp, 0x08
    c.ecx = R32(0x921EBCu);  // 005F09D3 mov ecx, [0x00921EBC]
    Push(c, c.esi);  // 005F09D9 push esi
    Push(c, 0x808B68u);  // 005F09DA push 0x808B68
    c.eax = c.esp + 0x8u;  // 005F09DF lea eax, [esp+0x08]
    c.esi = 0x658F810Au;  // 005F09E3 mov esi, 0x658F810A
    Push(c, c.eax);  // 005F09E8 push eax
    c.ecx = c.ecx + 0x238u;  // 005F09E9 add ecx, 0x238
    W32(c.esp + 0xCu, c.esi);  // 005F09EF mov [esp+0x0C], esi
    CallAt(c, 0x00461120, 0x005F09F8);  // 005F09F3 call 0x00461120
    c.ecx = c.eax;  // 005F09F8 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005F09FF);  // 005F09FA call 0x0011DD20
    Push(c, 0x80CFF4u);  // 005F09FF push 0x80CFF4
    c.ecx = c.esp + 0x8u;  // 005F0A04 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005F0A08 push ecx
    c.ecx = R32(0x921EBCu);  // 005F0A09 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0x10u;  // 005F0A0F lea edx, [esp+0x10]
    Push(c, c.edx);  // 005F0A13 push edx
    c.ecx = c.ecx + 0x814u;  // 005F0A14 add ecx, 0x814
    W32(c.esp + 0x10u, 0x0u);  // 005F0A1A mov dword ptr [esp+0x10], 0x00
    W32(c.esp + 0x14u, c.esi);  // 005F0A22 mov [esp+0x14], esi
    CallAt(c, 0x004642B0, 0x005F0A2B);  // 005F0A26 call 0x004642B0
    c.ecx = c.eax;  // 005F0A2B mov ecx, eax
    CallAt(c, 0x00461230, 0x005F0A32);  // 005F0A2D call 0x00461230
    c.ecx = c.eax;  // 005F0A32 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005F0A39);  // 005F0A34 call 0x0011DD20
    Push(c, 0x80CFF4u);  // 005F0A39 push 0x80CFF4
    c.eax = c.esp + 0xCu;  // 005F0A3E lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005F0A42 push eax
    c.ecx = c.esp + 0xCu;  // 005F0A43 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005F0A47 push ecx
    c.ecx = R32(0x921EBCu);  // 005F0A48 mov ecx, [0x00921EBC]
    c.ecx = c.ecx + 0x814u;  // 005F0A4E add ecx, 0x814
    W32(c.esp + 0x14u, 0x1u);  // 005F0A54 mov dword ptr [esp+0x14], 0x01
    W32(c.esp + 0x10u, c.esi);  // 005F0A5C mov [esp+0x10], esi
    CallAt(c, 0x004642B0, 0x005F0A65);  // 005F0A60 call 0x004642B0
    c.ecx = c.eax;  // 005F0A65 mov ecx, eax
    CallAt(c, 0x00461230, 0x005F0A6C);  // 005F0A67 call 0x00461230
    c.ecx = c.eax;  // 005F0A6C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005F0A73);  // 005F0A6E call 0x0011DD20
    c.ecx = R32(0x921EBCu);  // 005F0A73 mov ecx, [0x00921EBC]
    Push(c, 0x7F8584u);  // 005F0A79 push 0x7F8584
    c.edx = c.esp + 0xCu;  // 005F0A7E lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005F0A82 push edx
    c.eax = c.esp + 0xCu;  // 005F0A83 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 005F0A87 push eax
    c.ecx = c.ecx + 0x274u;  // 005F0A88 add ecx, 0x274
    W32(c.esp + 0x14u, 0x0u);  // 005F0A8E mov dword ptr [esp+0x14], 0x00
    W32(c.esp + 0x10u, c.esi);  // 005F0A96 mov [esp+0x10], esi
    CallAt(c, 0x004642B0, 0x005F0A9F);  // 005F0A9A call 0x004642B0
    c.ecx = c.eax;  // 005F0A9F mov ecx, eax
    CallAt(c, 0x00461230, 0x005F0AA6);  // 005F0AA1 call 0x00461230
    c.ecx = c.eax;  // 005F0AA6 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005F0AAD);  // 005F0AA8 call 0x0011DD20
    Push(c, 0x7F8574u);  // 005F0AAD push 0x7F8574
    c.ecx = c.esp + 0xCu;  // 005F0AB2 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005F0AB6 push ecx
    c.ecx = R32(0x921EBCu);  // 005F0AB7 mov ecx, [0x00921EBC]
    c.edx = c.esp + 0xCu;  // 005F0ABD lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005F0AC1 push edx
    c.ecx = c.ecx + 0x274u;  // 005F0AC2 add ecx, 0x274
    W32(c.esp + 0x14u, 0x1u);  // 005F0AC8 mov dword ptr [esp+0x14], 0x01
    W32(c.esp + 0x10u, c.esi);  // 005F0AD0 mov [esp+0x10], esi
    CallAt(c, 0x004642B0, 0x005F0AD9);  // 005F0AD4 call 0x004642B0
    c.ecx = c.eax;  // 005F0AD9 mov ecx, eax
    CallAt(c, 0x00461230, 0x005F0AE0);  // 005F0ADB call 0x00461230
    c.ecx = c.eax;  // 005F0AE0 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005F0AE7);  // 005F0AE2 call 0x0011DD20
    c.esi = Pop(c);  // 005F0AE7 pop esi
    c.esp = c.esp + 0x8u;  // 005F0AE8 add esp, 0x08
    return Ret(c);  // 005F0AEB ret
}

// BroLvl_gela_Event9RangerPatrol_Delete (005F544D): a piece of BroLvl_gela_Event9RangerPatrol (+0xCCD); the spawn and delete loop of BroLvl_gela_Event9RangerPatrol; calls DynArray_Resize, Scr_Free; the script interface's 0x922210, 0x922540; a loop
void BroLvl_gela_Event9RangerPatrol_Delete(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 005F544D lea ecx, [ecx]
loc_005F5450:
    c.ebx = c.esi - 0x1u;  // 005F5450 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 005F5455 jnb 0x005F5460
        c.ecx = R32(c.esp + 0x34u);  // 005F5457 mov ecx, [esp+0x34]
        c.eax = c.edi + c.ecx * 1;  // 005F545B lea eax, [edi+ecx*1]
        goto loc_005F5474;  // 005F545E jmp 0x005F5474
    }
    c.edx = c.esi + 0x3u;  // 005F5460 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005F5463 push edx
    Push(c, c.esi);  // 005F5464 push esi
    c.ecx = c.esp + 0x3Cu;  // 005F5465 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x005F546E);  // 005F5469 call 0x00015A90
    c.eax = R32(c.esp + 0x34u);  // 005F546E mov eax, [esp+0x34]
    c.eax = c.eax + c.edi;  // 005F5472 add eax, edi
loc_005F5474:
    c.eax = R32(c.eax);  // 005F5474 mov eax, [eax]
    Push(c, c.eax);  // 005F5476 push eax
    CallAt(c, R32(0x922210u), 0x005F547D);  // 005F5477 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005F547D add esp, 0x04
    if (c.eax == 0) goto loc_005F54B3;  // 005F5482 jz 0x005F54B3
    if (c.ebx < R32(c.esp + 0x3Cu)) {  // 005F5488 jnb 0x005F5493
        c.ecx = R32(c.esp + 0x34u);  // 005F548A mov ecx, [esp+0x34]
        c.eax = c.edi + c.ecx * 1;  // 005F548E lea eax, [edi+ecx*1]
        goto loc_005F54A7;  // 005F5491 jmp 0x005F54A7
    }
    c.edx = c.esi + 0x3u;  // 005F5493 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005F5496 push edx
    Push(c, c.esi);  // 005F5497 push esi
    c.ecx = c.esp + 0x3Cu;  // 005F5498 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x005F54A1);  // 005F549C call 0x00015A90
    c.eax = R32(c.esp + 0x34u);  // 005F54A1 mov eax, [esp+0x34]
    c.eax = c.eax + c.edi;  // 005F54A5 add eax, edi
loc_005F54A7:
    c.eax = R32(c.eax);  // 005F54A7 mov eax, [eax]
    Push(c, c.eax);  // 005F54A9 push eax
    CallAt(c, R32(0x922540u), 0x005F54B0);  // 005F54AA call [0x00922540]
    c.esp = c.esp + 0x4u;  // 005F54B0 add esp, 0x04
loc_005F54B3:
    c.eax = R32(c.esp + 0x3Cu);  // 005F54B3 mov eax, [esp+0x3C]
    c.esi = c.esi + 1u;  // 005F54B7 inc esi
    c.edx = 0u;  // 005F54B8 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 005F54BA lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005F54BD add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 005F54C2 setl dl
    c.ecx = c.edx;  // 005F54C5 mov ecx, edx
    if (c.ecx != c.ebp) goto loc_005F5450;  // 005F54C9 jnz 0x005F5450
    c.eax = R32(c.esp + 0x4Cu);  // 005F54CB mov eax, [esp+0x4C]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x84u, uint8_t(0x9u));  // 005F54D1 mov byte ptr [esp+0x84], 0x09
    if (ua != ub) {  // 005F54D9 jz 0x005F54E4
        Push(c, c.eax);  // 005F54DB push eax
        CallAt(c, 0x002F5E10, 0x005F54E1);  // 005F54DC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005F54E1 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x58u);  // 005F54E4 mov eax, [esp+0x58]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 005F54EA mov byte ptr [esp+0x84], 0x01
    if (ua != ub) {  // 005F54F2 jz 0x005F54FD
        Push(c, c.eax);  // 005F54F4 push eax
        CallAt(c, 0x002F5E10, 0x005F54FA);  // 005F54F5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005F54FA add esp, 0x04
    }
    c.eax = R32(c.esp + 0x34u);  // 005F54FD mov eax, [esp+0x34]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x84u, uint8_t(0x0u));  // 005F5503 mov byte ptr [esp+0x84], 0x00
    if (ua != ub) {  // 005F550B jz 0x005F5516
        Push(c, c.eax);  // 005F550D push eax
        CallAt(c, 0x002F5E10, 0x005F5513);  // 005F550E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005F5513 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x40u);  // 005F5516 mov eax, [esp+0x40]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x84u, 0xFFFFFFFFu);  // 005F551C mov dword ptr [esp+0x84], 0xFFFFFFFF
    if (ua != ub) {  // 005F5527 jz 0x005F5532
        Push(c, c.eax);  // 005F5529 push eax
        CallAt(c, 0x002F5E10, 0x005F552F);  // 005F552A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005F552F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x7Cu);  // 005F5532 mov ecx, [esp+0x7C]
    c.edi = Pop(c);  // 005F5536 pop edi
    c.esi = Pop(c);  // 005F5537 pop esi
    c.ebp = Pop(c);  // 005F5538 pop ebp
    W32(c.fs_base, c.ecx);  // 005F5539 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005F5540 pop ebx
    c.esp = c.esp + 0x78u;  // 005F5541 add esp, 0x78
    return Ret(c);  // 005F5544 ret
}

// BroLvl_gela_SetupLevelTables (005F66B0): the level's tables set up (FUN_005d5eb0, FUN_005ebd80, FUN_005ec540-FUN_005ecbc0, BroLvl_gela_SetupWoundedDrones); calls FUN_005d5eb0, FUN_005ebd80, FUN_005ec540, FUN_005ec640, FUN_005ec7a0, FUN_005ec900, FUN_005eca60, FUN_005ecbc0, BroLvl_gela_SetupWoundedDrones, BroLvl_gela_SetupEvent9WalkDrones, BroLvl_gela_SetupDrones; no return of its own (runs on or jumps on)
void BroLvl_gela_SetupLevelTables(X86Context& c) {
    CallAt(c, 0x005D5EB0, 0x005F66B5);  // 005F66B0 call 0x005D5EB0
    CallAt(c, 0x005EBD80, 0x005F66BA);  // 005F66B5 call 0x005EBD80
    CallAt(c, 0x005EC540, 0x005F66BF);  // 005F66BA call 0x005EC540
    CallAt(c, 0x005EC640, 0x005F66C4);  // 005F66BF call 0x005EC640
    CallAt(c, 0x005EC7A0, 0x005F66C9);  // 005F66C4 call 0x005EC7A0
    CallAt(c, 0x005EC900, 0x005F66CE);  // 005F66C9 call 0x005EC900
    CallAt(c, 0x005ECA60, 0x005F66D3);  // 005F66CE call 0x005ECA60
    CallAt(c, 0x005ECBC0, 0x005F66D8);  // 005F66D3 call 0x005ECBC0
    CallAt(c, 0x005F09D0, 0x005F66DD);  // 005F66D8 call 0x005F09D0
    CallAt(c, 0x005F0AF0, 0x005F66E2);  // 005F66DD call 0x005F0AF0
    return Jump(c, 0x005EEF70);  // 005F66E2 jmp 0x005EEF70
}

// BroLvl_gela_Event10MortarGuys (005FA080): the texts event10_mortar_guys, targetname, event10_wave_spot; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, ScrArray_AppendEntityList, DynArray_Resize, DynArray_ReserveInt0_PROLOGUE, Scr_Free; the script interface's 0x922520, 0x922928, 0x92216C, 0x922220, 0x922688; a loop; an SEH frame
void BroLvl_gela_Event10MortarGuys(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005FA080 push 0xFFFFFFFF
    Push(c, 0x352A09u);  // 005FA082 push 0x352A09
    c.eax = R32(c.fs_base);  // 005FA087 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005FA08D push eax
    W32(c.fs_base, c.esp);  // 005FA08E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 005FA095 sub esp, 0x2C
    Push(c, c.ebx);  // 005FA098 push ebx
    Push(c, c.esi);  // 005FA099 push esi
    Push(c, c.edi);  // 005FA09A push edi
    c.edi = 0u;  // 005FA09B xor edi, edi
    W32(c.esp + 0x20u, c.edi);  // 005FA09D mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 005FA0A1 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 005FA0A5 mov [esp+0x28], edi
    Push(c, 0x80D724u);  // 005FA0A9 push 0x80D724
    c.ecx = c.esp + 0x10u;  // 005FA0AE lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 005FA0B2 mov [esp+0x44], edi
    CallAt(c, 0x0011EB50, 0x005FA0BB);  // 005FA0B6 call 0x0011EB50
    Push(c, c.edi);  // 005FA0BB push edi
    c.ecx = c.esp + 0x24u;  // 005FA0BC lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005FA0C0 push ecx
    c.eax = 0xD786B4Cu;  // 005FA0C1 mov eax, 0xD786B4C
    Push(c, c.eax);  // 005FA0C6 push eax
    c.edx = c.esp + 0x18u;  // 005FA0C7 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005FA0CB push edx
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 005FA0CC mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011F5D0, 0x005FA0D6);  // 005FA0D1 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005FA0D6 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005FA0D9 lea ecx, [esp+0x0C]
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 005FA0DD mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x005FA0E7);  // 005FA0E2 call 0x0011D640
    c.esi = 0u;  // 005FA0E7 xor esi, esi
    W32(c.esp + 0x14u, c.esi);  // 005FA0E9 mov [esp+0x14], esi
    W32(c.esp + 0x18u, c.edi);  // 005FA0ED mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 005FA0F1 mov [esp+0x1C], edi
    W32(c.esp + 0x2Cu, c.edi);  // 005FA0F5 mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 005FA0F9 mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 005FA0FD mov [esp+0x34], edi
    SetLow8(c.ebx, 0x3u);  // 005FA101 mov bl, 0x03
    Push(c, 0x82DDA8u);  // 005FA103 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 005FA108 lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 005FA10C mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011EB50, 0x005FA115);  // 005FA110 call 0x0011EB50
    Push(c, 0x80D710u);  // 005FA115 push 0x80D710
    c.ecx = c.esp + 0x10u;  // 005FA11A lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 005FA11E mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011EB50, 0x005FA128);  // 005FA123 call 0x0011EB50
    c.eax = c.esp + 0x2Cu;  // 005FA128 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 005FA12C push eax
    c.ecx = c.esp + 0x14u;  // 005FA12D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005FA131 push ecx
    c.edx = c.esp + 0x14u;  // 005FA132 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005FA136 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 005FA137 mov byte ptr [esp+0x4C], 0x05
    CallAt(c, 0x0011F1B0, 0x005FA141);  // 005FA13C call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 005FA141 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 005FA144 lea ecx, [esp+0x0C]
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 005FA148 mov byte ptr [esp+0x40], 0x04
    CallAt(c, 0x0011D640, 0x005FA152);  // 005FA14D call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005FA152 lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 005FA156 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x005FA15F);  // 005FA15A call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 005FA15F mov ecx, [esp+0x28]
    c.eax = 0u;  // 005FA163 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 005FA167 setnle al
    if (c.eax == c.edi) goto loc_005FA385;  // 005FA16C jz 0x005FA385
    Push(c, c.ebp);  // 005FA172 push ebp
    c.ebp = 0u;  // 005FA173 xor ebp, ebp
    c.esi = 0x1u;  // 005FA175 mov esi, 0x01
    c.ebx = c.ebx;  // 005FA17A lea ebx, [ebx]
loc_005FA180:
    c.ebx = c.esi - 0x1u;  // 005FA180 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 005FA185 jnb 0x005FA18F
        c.eax = R32(c.esp + 0x24u);  // 005FA187 mov eax, [esp+0x24]
        c.eax = c.eax + c.ebp;  // 005FA18B add eax, ebp
        goto loc_005FA1A4;  // 005FA18D jmp 0x005FA1A4
    }
    c.ecx = c.esi + 0x3u;  // 005FA18F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005FA192 push ecx
    Push(c, c.esi);  // 005FA193 push esi
    c.ecx = c.esp + 0x2Cu;  // 005FA194 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x005FA19D);  // 005FA198 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 005FA19D mov edx, [esp+0x24]
    c.eax = c.edx + c.ebp * 1;  // 005FA1A1 lea eax, [edx+ebp*1]
loc_005FA1A4:
    c.eax = R32(c.eax);  // 005FA1A4 mov eax, [eax]
    Push(c, c.edi);  // 005FA1A6 push edi
    Push(c, c.eax);  // 005FA1A7 push eax
    CallAt(c, R32(0x922520u), 0x005FA1AE);  // 005FA1A8 call [0x00922520]
    W32(c.esp + 0x1Cu, c.eax);  // 005FA1AE mov [esp+0x1C], eax
    c.eax = R32(c.esp + 0x28u);  // 005FA1B2 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 005FA1B6 add esp, 0x08
    if (c.ebx < c.eax) {  // 005FA1BB jnb 0x005FA1C6
        c.eax = R32(c.esp + 0x18u);  // 005FA1BD mov eax, [esp+0x18]
        c.edi = c.eax + c.ebp * 1;  // 005FA1C1 lea edi, [eax+ebp*1]
        goto loc_005FA1DB;  // 005FA1C4 jmp 0x005FA1DB
    }
    c.ecx = c.esi + 0x3u;  // 005FA1C6 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005FA1C9 push ecx
    Push(c, c.esi);  // 005FA1CA push esi
    c.ecx = c.esp + 0x20u;  // 005FA1CB lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005FA1D4);  // 005FA1CF call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005FA1D4 mov edx, [esp+0x18]
    c.edi = c.edx + c.ebp * 1;  // 005FA1D8 lea edi, [edx+ebp*1]
loc_005FA1DB:
    c.eax = R32(c.esp + 0x14u);  // 005FA1DB mov eax, [esp+0x14]
    W32(c.edi, c.eax);  // 005FA1DF mov [edi], eax
    if (c.ebx >= R32(c.esp + 0x20u)) {  // 005FA1E5 jb 0x005FA1FC
        c.ecx = c.esi + 0x3u;  // 005FA1E7 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 005FA1EA push ecx
        Push(c, c.esi);  // 005FA1EB push esi
        c.ecx = c.esp + 0x20u;  // 005FA1EC lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FA1F5);  // 005FA1F0 call 0x00015A90
        c.edx = R32(c.esp + 0x18u);  // 005FA1F5 mov edx, [esp+0x18]
        c.edi = c.edx + c.ebp * 1;  // 005FA1F9 lea edi, [edx+ebp*1]
    }
    c.ebx = R32(c.edi);  // 005FA1FC mov ebx, [edi]
    Push(c, 0xCu);  // 005FA1FE push 0x0C
    CallAt(c, R32(0x922928u), 0x005FA206);  // 005FA200 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FA206 add esp, 0x04
    if (c.eax != 0) {  // 005FA20B jz 0x005FA21F
        W32(c.eax, 0x7F5BA0u);  // 005FA20D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 005FA213 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.ebx);  // 005FA21A mov [eax+0x08], ebx
        goto loc_005FA221;  // 005FA21D jmp 0x005FA221
    }
    c.eax = 0u;  // 005FA21F xor eax, eax
loc_005FA221:
    Push(c, 0x0u);  // 005FA221 push 0x00
    Push(c, c.eax);  // 005FA223 push eax
    Push(c, c.ebx);  // 005FA224 push ebx
    Push(c, 0x0u);  // 005FA225 push 0x00
    Push(c, 0x0u);  // 005FA227 push 0x00
    Push(c, 0x0u);  // 005FA229 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FA231);  // 005FA22B call [0x0092216C]
    c.eax = R32(c.esp + 0x38u);  // 005FA231 mov eax, [esp+0x38]
    c.ebx = c.esi - 0x1u;  // 005FA235 lea ebx, [esi-0x01]
    c.esp = c.esp + 0x18u;  // 005FA238 add esp, 0x18
    if (c.ebx >= c.eax) {  // 005FA23D jb 0x005FA254
        c.eax = c.esi + 0x3u;  // 005FA23F lea eax, [esi+0x03]
        Push(c, c.eax);  // 005FA242 push eax
        Push(c, c.esi);  // 005FA243 push esi
        c.ecx = c.esp + 0x20u;  // 005FA244 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FA24D);  // 005FA248 call 0x00015A90
        c.ecx = R32(c.esp + 0x18u);  // 005FA24D mov ecx, [esp+0x18]
        c.edi = c.ecx + c.ebp * 1;  // 005FA251 lea edi, [ecx+ebp*1]
    }
    c.eax = R32(c.edi);  // 005FA254 mov eax, [edi]
    Push(c, c.eax);  // 005FA256 push eax
    CallAt(c, R32(0x922220u), 0x005FA25D);  // 005FA257 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 005FA25D add esp, 0x04
    if (c.eax == 0) goto loc_005FA362;  // 005FA262 jz 0x005FA362
    if (c.ebx >= R32(c.esp + 0x38u)) {  // 005FA26C jb 0x005FA27C
        c.ecx = c.esi + 0x3u;  // 005FA26E lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 005FA271 push ecx
        Push(c, c.esi);  // 005FA272 push esi
        c.ecx = c.esp + 0x38u;  // 005FA273 lea ecx, [esp+0x38]
        CallAt(c, 0x0045D480, 0x005FA27C);  // 005FA277 call 0x0045D480
    }
    c.edx = R32(c.esp + 0x30u);  // 005FA27C mov edx, [esp+0x30]
    c.eax = c.edx + c.ebp * 1;  // 005FA280 lea eax, [edx+ebp*1]
    W32(c.esp + 0x14u, c.eax);  // 005FA283 mov [esp+0x14], eax
    if (c.ebx >= R32(c.esp + 0x20u)) {  // 005FA28B jb 0x005FA2A2
        c.ecx = c.esi + 0x3u;  // 005FA28D lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 005FA290 push ecx
        Push(c, c.esi);  // 005FA291 push esi
        c.ecx = c.esp + 0x20u;  // 005FA292 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FA29B);  // 005FA296 call 0x00015A90
        c.edx = R32(c.esp + 0x18u);  // 005FA29B mov edx, [esp+0x18]
        c.edi = c.edx + c.ebp * 1;  // 005FA29F lea edi, [edx+ebp*1]
    }
    c.ecx = R32(c.esp + 0x14u);  // 005FA2A2 mov ecx, [esp+0x14]
    c.eax = R32(c.edi);  // 005FA2A6 mov eax, [edi]
    Push(c, c.ecx);  // 005FA2A8 push ecx
    Push(c, c.eax);  // 005FA2A9 push eax
    CallAt(c, R32(0x922688u), 0x005FA2B0);  // 005FA2AA call [0x00922688]
    c.eax = R32(c.esp + 0x28u);  // 005FA2B0 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 005FA2B4 add esp, 0x08
    if (c.ebx >= c.eax) {  // 005FA2B9 jb 0x005FA2D0
        c.edx = c.esi + 0x3u;  // 005FA2BB lea edx, [esi+0x03]
        Push(c, c.edx);  // 005FA2BE push edx
        Push(c, c.esi);  // 005FA2BF push esi
        c.ecx = c.esp + 0x20u;  // 005FA2C0 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FA2C9);  // 005FA2C4 call 0x00015A90
        c.eax = R32(c.esp + 0x18u);  // 005FA2C9 mov eax, [esp+0x18]
        c.edi = c.eax + c.ebp * 1;  // 005FA2CD lea edi, [eax+ebp*1]
    }
    c.eax = c.edi;  // 005FA2D0 mov eax, edi
    c.ebx = R32(c.eax);  // 005FA2D2 mov ebx, [eax]
    Push(c, 0xCu);  // 005FA2D4 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FA2DC);  // 005FA2D6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FA2DC add esp, 0x04
    if (c.eax != 0) {  // 005FA2E1 jz 0x005FA2F5
        W32(c.eax, 0x7F5BA0u);  // 005FA2E3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F5BF0u);  // 005FA2E9 mov dword ptr [eax+0x04], 0x5F5BF0
        W32(c.eax + 0x8u, c.ebx);  // 005FA2F0 mov [eax+0x08], ebx
        goto loc_005FA2F7;  // 005FA2F3 jmp 0x005FA2F7
    }
    c.eax = 0u;  // 005FA2F5 xor eax, eax
loc_005FA2F7:
    Push(c, 0x0u);  // 005FA2F7 push 0x00
    Push(c, c.eax);  // 005FA2F9 push eax
    Push(c, c.ebx);  // 005FA2FA push ebx
    Push(c, 0x0u);  // 005FA2FB push 0x00
    Push(c, 0x0u);  // 005FA2FD push 0x00
    Push(c, 0x0u);  // 005FA2FF push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FA307);  // 005FA301 call [0x0092216C]
    c.ecx = R32(c.esp + 0x38u);  // 005FA307 mov ecx, [esp+0x38]
    c.eax = c.esi - 0x1u;  // 005FA30B lea eax, [esi-0x01]
    c.esp = c.esp + 0x18u;  // 005FA30E add esp, 0x18
    if (c.eax >= c.ecx) {  // 005FA313 jb 0x005FA32A
        c.ecx = c.esi + 0x3u;  // 005FA315 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 005FA318 push ecx
        Push(c, c.esi);  // 005FA319 push esi
        c.ecx = c.esp + 0x20u;  // 005FA31A lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FA323);  // 005FA31E call 0x00015A90
        c.edx = R32(c.esp + 0x18u);  // 005FA323 mov edx, [esp+0x18]
        c.edi = c.edx + c.ebp * 1;  // 005FA327 lea edi, [edx+ebp*1]
    }
    c.edi = R32(c.edi);  // 005FA32A mov edi, [edi]
    Push(c, 0xCu);  // 005FA32C push 0x0C
    CallAt(c, R32(0x922928u), 0x005FA334);  // 005FA32E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FA334 add esp, 0x04
    if (c.eax != 0) {  // 005FA339 jz 0x005FA34D
        W32(c.eax, 0x7F5BA0u);  // 005FA33B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5B8720u);  // 005FA341 mov dword ptr [eax+0x04], 0x5B8720
        W32(c.eax + 0x8u, c.edi);  // 005FA348 mov [eax+0x08], edi
        goto loc_005FA34F;  // 005FA34B jmp 0x005FA34F
    }
    c.eax = 0u;  // 005FA34D xor eax, eax
loc_005FA34F:
    Push(c, 0x0u);  // 005FA34F push 0x00
    Push(c, c.eax);  // 005FA351 push eax
    Push(c, c.edi);  // 005FA352 push edi
    Push(c, 0x0u);  // 005FA353 push 0x00
    Push(c, 0x0u);  // 005FA355 push 0x00
    Push(c, 0x0u);  // 005FA357 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FA35F);  // 005FA359 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005FA35F add esp, 0x18
loc_005FA362:
    c.ecx = R32(c.esp + 0x2Cu);  // 005FA362 mov ecx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 005FA366 inc esi
    c.edx = 0u;  // 005FA367 xor edx, edx
    c.eax = c.esi - 0x1u;  // 005FA369 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 005FA36C add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005FA371 setl dl
    c.edi = 0u;  // 005FA374 xor edi, edi
    c.eax = c.edx;  // 005FA376 mov eax, edx
    if (c.eax != 0) goto loc_005FA180;  // 005FA37A jnz 0x005FA180
    c.esi = R32(c.esp + 0x18u);  // 005FA380 mov esi, [esp+0x18]
    c.ebp = Pop(c);  // 005FA384 pop ebp
loc_005FA385:
    c.eax = R32(c.esp + 0x2Cu);  // 005FA385 mov eax, [esp+0x2C]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 005FA38B mov byte ptr [esp+0x40], 0x02
    if (ua != ub) {  // 005FA390 jz 0x005FA39B
        Push(c, c.eax);  // 005FA392 push eax
        CallAt(c, 0x002F5E10, 0x005FA398);  // 005FA393 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005FA398 add esp, 0x04
    }
    ua = c.esi; ub = c.edi;
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 005FA39D mov byte ptr [esp+0x40], 0x00
    if (ua != ub) {  // 005FA3A2 jz 0x005FA3AD
        Push(c, c.esi);  // 005FA3A4 push esi
        CallAt(c, 0x002F5E10, 0x005FA3AA);  // 005FA3A5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005FA3AA add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 005FA3AD mov eax, [esp+0x20]
    ua = c.eax; ub = c.edi;
    c.edi = Pop(c);  // 005FA3B3 pop edi
    c.esi = Pop(c);  // 005FA3B4 pop esi
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005FA3B5 mov dword ptr [esp+0x38], 0xFFFFFFFF
    c.ebx = Pop(c);  // 005FA3BD pop ebx
    if (ua != ub) {  // 005FA3BE jz 0x005FA3C9
        Push(c, c.eax);  // 005FA3C0 push eax
        CallAt(c, 0x002F5E10, 0x005FA3C6);  // 005FA3C1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005FA3C6 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 005FA3C9 mov ecx, [esp+0x2C]
    W32(c.fs_base, c.ecx);  // 005FA3CD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x38u;  // 005FA3D4 add esp, 0x38
    return Ret(c);  // 005FA3D7 ret
}

// LevelScript_gela_Main (00601D00): the texts InternalMain, entrypoint.inl; calls Scr_Alloc, FUN_00603ba0, anim_wad_Anim_Ctor_PROLOGUE; the script interface's 0x9229EC, 0x9229F0, 0x922928, 0x92216C; an SEH frame
void LevelScript_gela_Main(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00601D00 push 0xFFFFFFFF
    Push(c, 0x352E79u);  // 00601D02 push 0x352E79
    c.eax = R32(c.fs_base);  // 00601D07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00601D0D push eax
    W32(c.fs_base, c.esp);  // 00601D0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00601D15 push ecx
    Push(c, 0x4u);  // 00601D16 push 0x04
    Push(c, 0x8DCu);  // 00601D18 push 0x8DC
    CallAt(c, 0x002FB3D0, 0x00601D22);  // 00601D1D call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 00601D22 add esp, 0x08
    W32(c.esp, c.eax);  // 00601D25 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00601D2A mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00601D32 jz 0x00601D3D
        c.ecx = c.eax;  // 00601D34 mov ecx, eax
        CallAt(c, 0x00603BA0, 0x00601D3B);  // 00601D36 call 0x00603BA0
        goto loc_00601D3F;  // 00601D3B jmp 0x00601D3F
    }
    c.eax = 0u;  // 00601D3D xor eax, eax
loc_00601D3F:
    Push(c, c.esi);  // 00601D3F push esi
    Push(c, 0x4u);  // 00601D40 push 0x04
    Push(c, 0x19Cu);  // 00601D42 push 0x19C
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00601D47 mov dword ptr [esp+0x18], 0xFFFFFFFF
    W32(0x921EC4u, c.eax);  // 00601D4F mov [0x00921EC4], eax
    W32(0x921EBCu, c.eax);  // 00601D54 mov [0x00921EBC], eax
    W32(0x922EF8u, c.eax);  // 00601D59 mov [0x00922EF8], eax
    W32(0x922EE0u, c.eax);  // 00601D5E mov [0x00922EE0], eax
    CallAt(c, 0x002FB3D0, 0x00601D68);  // 00601D63 call 0x002FB3D0
    c.esi = c.eax;  // 00601D68 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00601D6A add esp, 0x08
    W32(c.esp + 0x4u, c.esi);  // 00601D6D mov [esp+0x04], esi
    ua = c.esi;
    W32(c.esp + 0x10u, 0x1u);  // 00601D73 mov dword ptr [esp+0x10], 0x01
    if (ua != 0) {  // 00601D7B jz 0x00601D8E
        c.ecx = c.esi;  // 00601D7D mov ecx, esi
        CallAt(c, 0x0045D710, 0x00601D84);  // 00601D7F call 0x0045D710
        W32(c.esi, 0x80C8A8u);  // 00601D84 mov dword ptr [esi], 0x80C8A8
        c.eax = c.esi;  // 00601D8A mov eax, esi
        goto loc_00601D90;  // 00601D8C jmp 0x00601D90
    }
    c.eax = 0u;  // 00601D8E xor eax, eax
loc_00601D90:
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00601D90 mov dword ptr [esp+0x10], 0xFFFFFFFF
    W32(0x921EC8u, c.eax);  // 00601D98 mov [0x00921EC8], eax
    W32(0x921EC0u, c.eax);  // 00601D9D mov [0x00921EC0], eax
    W32(0x922EFCu, c.eax);  // 00601DA2 mov [0x00922EFC], eax
    W32(0x922EE4u, c.eax);  // 00601DA7 mov [0x00922EE4], eax
    CallAt(c, R32(0x9229ECu), 0x00601DB2);  // 00601DAC call [0x009229EC]
    c.ecx = R32(0x921EC4u);  // 00601DB2 mov ecx, [0x00921EC4]
    W32(c.ecx + 0x4u, c.eax);  // 00601DB8 mov [ecx+0x04], eax
    CallAt(c, R32(0x9229F0u), 0x00601DC1);  // 00601DBB call [0x009229F0]
    Push(c, 0xCu);  // 00601DC1 push 0x0C
    W32(0x922EECu, c.eax);  // 00601DC3 mov [0x00922EEC], eax
    W32(0x9236DCu, c.eax);  // 00601DC8 mov [0x009236DC], eax
    W32(0x921ED0u, c.eax);  // 00601DCD mov [0x00921ED0], eax
    CallAt(c, R32(0x922928u), 0x00601DD8);  // 00601DD2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00601DD8 add esp, 0x04
    ua = c.eax;
    c.esi = Pop(c);  // 00601DDD pop esi
    if (ua == 0) goto loc_00601E05;  // 00601DDE jz 0x00601E05
    c.ecx = R32(0x921EC4u);  // 00601DE0 mov ecx, [0x00921EC4]
    if (c.ecx != 0) {  // 00601DE8 jz 0x00601DEF
        c.ecx = c.ecx + 0x4u;  // 00601DEA add ecx, 0x04
        goto loc_00601DF1;  // 00601DED jmp 0x00601DF1
    }
    c.ecx = 0u;  // 00601DEF xor ecx, ecx
loc_00601DF1:
    W32(c.eax, 0x7F5BA0u);  // 00601DF1 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x601CF0u);  // 00601DF7 mov dword ptr [eax+0x04], 0x601CF0
    c.edx = R32(c.ecx);  // 00601DFE mov edx, [ecx]
    W32(c.eax + 0x8u, c.edx);  // 00601E00 mov [eax+0x08], edx
    goto loc_00601E07;  // 00601E03 jmp 0x00601E07
loc_00601E05:
    c.eax = 0u;  // 00601E05 xor eax, eax
loc_00601E07:
    c.ecx = R32(0x921EC4u);  // 00601E07 mov ecx, [0x00921EC4]
    c.ecx = R32(c.ecx + 0x4u);  // 00601E0D mov ecx, [ecx+0x04]
    Push(c, 0x1u);  // 00601E10 push 0x01
    Push(c, c.eax);  // 00601E12 push eax
    Push(c, c.ecx);  // 00601E13 push ecx
    Push(c, 0x7F8B1Cu);  // 00601E14 push 0x7F8B1C
    Push(c, 0x0u);  // 00601E19 push 0x00
    Push(c, 0x7F8B0Cu);  // 00601E1B push 0x7F8B0C
    CallAt(c, R32(0x92216Cu), 0x00601E26);  // 00601E20 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00601E26 mov ecx, [esp+0x1C]
    W32(0x9229D8u, c.eax);  // 00601E2A mov [0x009229D8], eax
    W32(c.fs_base, c.ecx);  // 00601E2F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00601E36 add esp, 0x28
    return Ret(c);  // 00601E39 ret
}

// AeThreadFunctor5_ent_ent_ent_f_ent_Invoke (00602230): 
void AeThreadFunctor5_ent_ent_ent_f_ent_Invoke(X86Context& c) {
    c.edx = R32(c.ecx + 0x18u);  // 00602230 mov edx, [ecx+0x18]
    Push(c, c.ecx);  // 00602233 push ecx
    c.eax = c.esp;  // 00602234 mov eax, esp
    W32(c.eax, c.edx);  // 00602236 mov [eax], edx
    c.eax = R32(c.ecx + 0x14u);  // 00602238 mov eax, [ecx+0x14]
    c.edx = R32(c.ecx + 0x10u);  // 0060223B mov edx, [ecx+0x10]
    Push(c, c.eax);  // 0060223E push eax
    Push(c, c.ecx);  // 0060223F push ecx
    c.eax = c.esp;  // 00602240 mov eax, esp
    W32(c.eax, c.edx);  // 00602242 mov [eax], edx
    c.edx = R32(c.ecx + 0xCu);  // 00602244 mov edx, [ecx+0x0C]
    Push(c, c.ecx);  // 00602247 push ecx
    c.eax = c.esp;  // 00602248 mov eax, esp
    W32(c.eax, c.edx);  // 0060224A mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 0060224C mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0060224F push ecx
    c.eax = c.esp;  // 00602250 mov eax, esp
    W32(c.eax, c.edx);  // 00602252 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x00602257);  // 00602254 call [ecx+0x04]
    c.esp = c.esp + 0x14u;  // 00602257 add esp, 0x14
    return Ret(c);  // 0060225A ret
}

// AeThreadFunctor5_ent_ent_f_vec_b_Invoke (00602290): 
void AeThreadFunctor5_ent_ent_f_vec_b_Invoke(X86Context& c) {
    c.eax = 0u;  // 00602290 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x20u)));  // 00602292 mov al, byte ptr [ecx+0x20]
    Push(c, c.esi);  // 00602295 push esi
    c.edx = c.ecx + 0x14u;  // 00602296 lea edx, [ecx+0x14]
    c.esi = R32(c.edx);  // 00602299 mov esi, [edx]
    Push(c, c.eax);  // 0060229B push eax
    c.esp = c.esp - 0xCu;  // 0060229C sub esp, 0x0C
    c.eax = c.esp;  // 0060229F mov eax, esp
    W32(c.eax, c.esi);  // 006022A1 mov [eax], esi
    c.esi = R32(c.edx + 0x4u);  // 006022A3 mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 006022A6 mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.esi);  // 006022A9 mov [eax+0x04], esi
    W32(c.eax + 0x8u, c.edx);  // 006022AC mov [eax+0x08], edx
    c.eax = R32(c.ecx + 0x10u);  // 006022AF mov eax, [ecx+0x10]
    c.edx = R32(c.ecx + 0xCu);  // 006022B2 mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 006022B5 push eax
    Push(c, c.ecx);  // 006022B6 push ecx
    c.eax = c.esp;  // 006022B7 mov eax, esp
    W32(c.eax, c.edx);  // 006022B9 mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 006022BB mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 006022BE push ecx
    c.eax = c.esp;  // 006022BF mov eax, esp
    W32(c.eax, c.edx);  // 006022C1 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x006022C6);  // 006022C3 call [ecx+0x04]
    c.esp = c.esp + 0x1Cu;  // 006022C6 add esp, 0x1C
    c.esi = Pop(c);  // 006022C9 pop esi
    return Ret(c);  // 006022CA ret
}

// AeThreadFunctor4_ent_ent_f_vec_Invoke (006022D0): 
void AeThreadFunctor4_ent_ent_f_vec_Invoke(X86Context& c) {
    Push(c, c.esi);  // 006022D0 push esi
    c.esp = c.esp - 0xCu;  // 006022D1 sub esp, 0x0C
    c.eax = c.ecx + 0x14u;  // 006022D4 lea eax, [ecx+0x14]
    c.esi = R32(c.eax);  // 006022D7 mov esi, [eax]
    c.edx = c.esp;  // 006022D9 mov edx, esp
    W32(c.edx, c.esi);  // 006022DB mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 006022DD mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006022E0 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.esi);  // 006022E3 mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.eax);  // 006022E6 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x10u);  // 006022E9 mov edx, [ecx+0x10]
    Push(c, c.edx);  // 006022EC push edx
    c.edx = R32(c.ecx + 0xCu);  // 006022ED mov edx, [ecx+0x0C]
    Push(c, c.ecx);  // 006022F0 push ecx
    c.eax = c.esp;  // 006022F1 mov eax, esp
    W32(c.eax, c.edx);  // 006022F3 mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 006022F5 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 006022F8 push ecx
    c.eax = c.esp;  // 006022F9 mov eax, esp
    W32(c.eax, c.edx);  // 006022FB mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x00602300);  // 006022FD call [ecx+0x04]
    c.esp = c.esp + 0x18u;  // 00602300 add esp, 0x18
    c.esi = Pop(c);  // 00602303 pop esi
    return Ret(c);  // 00602304 ret
}

// AeThreadFunctor7_ent_ent_str_i_f_f_b_GELA_Ctor (00602350): calls ScriptString_Copy; an SEH frame; ret 0x20
void AeThreadFunctor7_ent_ent_str_i_f_f_b_GELA_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00602350 push 0xFFFFFFFF
    Push(c, 0x352F58u);  // 00602352 push 0x352F58
    c.eax = R32(c.fs_base);  // 00602357 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060235D push eax
    W32(c.fs_base, c.esp);  // 0060235E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00602365 push ecx
    Push(c, c.esi);  // 00602366 push esi
    c.esi = c.ecx;  // 00602367 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00602369 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0060236D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00602371 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 00602375 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 00602378 mov eax, [esp+0x20]
    W32(c.esi, 0x808C00u);  // 0060237C mov dword ptr [esi], 0x808C00
    c.edx = R32(c.ecx);  // 00602382 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 00602384 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 00602387 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 00602389 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 0060238D mov [esi+0x0C], ecx
    Push(c, c.edx);  // 00602390 push edx
    c.ecx = c.esi + 0x10u;  // 00602391 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 00602394 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x006023A1);  // 0060239C call 0x0011D5E0
    c.eax = R32(c.esp + 0x28u);  // 006023A1 mov eax, [esp+0x28]
    c.ecx = R32(c.eax);  // 006023A5 mov ecx, [eax]
    c.edx = R32(c.esp + 0x2Cu);  // 006023A7 mov edx, [esp+0x2C]
    W32(c.esi + 0x14u, c.ecx);  // 006023AB mov [esi+0x14], ecx
    c.eax = R32(c.edx);  // 006023AE mov eax, [edx]
    c.ecx = R32(c.esp + 0x30u);  // 006023B0 mov ecx, [esp+0x30]
    W32(c.esi + 0x18u, c.eax);  // 006023B4 mov [esi+0x18], eax
    c.edx = R32(c.ecx);  // 006023B7 mov edx, [ecx]
    c.eax = R32(c.esp + 0x34u);  // 006023B9 mov eax, [esp+0x34]
    W32(c.esi + 0x1Cu, c.edx);  // 006023BD mov [esi+0x1C], edx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006023C0 mov cl, byte ptr [eax]
    W8(c.esi + 0x20u, uint8_t((c.ecx & 0xFF)));  // 006023C2 mov byte ptr [esi+0x20], cl
    c.ecx = R32(c.esp + 0x8u);  // 006023C5 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 006023C9 mov eax, esi
    c.esi = Pop(c);  // 006023CB pop esi
    W32(c.fs_base, c.ecx);  // 006023CC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006023D3 add esp, 0x10
    return Ret(c, 0x20);  // 006023D6 ret 0x20
}

// AeThreadFunctor7_ent_ent_str_i_f_f_b_Invoke (006023E0): calls ScriptString_Copy
void AeThreadFunctor7_ent_ent_str_i_f_f_b_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 006023E0 push ecx
    Push(c, c.esi);  // 006023E1 push esi
    c.esi = c.ecx;  // 006023E2 mov esi, ecx
    c.ecx = R32(c.esi + 0x1Cu);  // 006023E4 mov ecx, [esi+0x1C]
    c.edx = R32(c.esi + 0x18u);  // 006023E7 mov edx, [esi+0x18]
    c.eax = 0u;  // 006023EA xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x20u)));  // 006023EC mov al, byte ptr [esi+0x20]
    Push(c, c.eax);  // 006023EF push eax
    c.eax = R32(c.esi + 0x14u);  // 006023F0 mov eax, [esi+0x14]
    Push(c, c.ecx);  // 006023F3 push ecx
    Push(c, c.edx);  // 006023F4 push edx
    Push(c, c.eax);  // 006023F5 push eax
    Push(c, c.ecx);  // 006023F6 push ecx
    c.edx = c.esi + 0x10u;  // 006023F7 lea edx, [esi+0x10]
    c.ecx = c.esp;  // 006023FA mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006023FC mov [esp+0x18], esp
    Push(c, c.edx);  // 00602400 push edx
    CallAt(c, 0x0011D5E0, 0x00602406);  // 00602401 call 0x0011D5E0
    Push(c, c.ecx);  // 00602406 push ecx
    c.ecx = R32(c.esi + 0xCu);  // 00602407 mov ecx, [esi+0x0C]
    c.eax = c.esp;  // 0060240A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0060240C mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00602410 mov [eax], ecx
    c.edx = R32(c.esi + 0x8u);  // 00602412 mov edx, [esi+0x08]
    Push(c, c.ecx);  // 00602415 push ecx
    c.eax = c.esp;  // 00602416 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00602418 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0060241C mov [eax], edx
    CallAt(c, R32(c.esi + 0x4u), 0x00602421);  // 0060241E call [esi+0x04]
    c.esp = c.esp + 0x1Cu;  // 00602421 add esp, 0x1C
    c.esi = Pop(c);  // 00602424 pop esi
    c.ecx = Pop(c);  // 00602425 pop ecx
    return Ret(c);  // 00602426 ret
}

// AeThreadFunctor6_ent_arrent_f_f_str_hash_GELA_Ctor (006026C0): calls PtrVector_Assign_PROLOGUE_45C270, ScriptString_Copy; an SEH frame; ret 0x1C
void AeThreadFunctor6_ent_arrent_f_f_str_hash_GELA_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006026C0 push 0xFFFFFFFF
    Push(c, 0x352F43u);  // 006026C2 push 0x352F43
    c.eax = R32(c.fs_base);  // 006026C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006026CD push eax
    W32(c.fs_base, c.esp);  // 006026CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006026D5 push ecx
    Push(c, c.esi);  // 006026D6 push esi
    c.esi = c.ecx;  // 006026D7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 006026D9 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 006026DD mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 006026E1 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 006026E5 mov [esi+0x04], ecx
    W32(c.esi, 0x80A2CCu);  // 006026E8 mov dword ptr [esi], 0x80A2CC
    c.ecx = R32(c.edx);  // 006026EE mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 006026F0 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 006026F4 mov [esi+0x08], ecx
    c.eax = 0u;  // 006026F7 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 006026F9 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 006026FC push edx
    W32(c.esp + 0x14u, c.eax);  // 006026FD mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 00602701 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 00602703 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 00602706 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0060270E);  // 00602709 call 0x0045C270
    c.eax = R32(c.esp + 0x24u);  // 0060270E mov eax, [esp+0x24]
    c.ecx = R32(c.eax);  // 00602712 mov ecx, [eax]
    c.edx = R32(c.esp + 0x28u);  // 00602714 mov edx, [esp+0x28]
    W32(c.esi + 0x18u, c.ecx);  // 00602718 mov [esi+0x18], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 0060271B mov ecx, [esp+0x2C]
    c.eax = R32(c.edx);  // 0060271F mov eax, [edx]
    Push(c, c.ecx);  // 00602721 push ecx
    c.ecx = c.esi + 0x20u;  // 00602722 lea ecx, [esi+0x20]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 00602725 mov byte ptr [esp+0x14], 0x01
    W32(c.esi + 0x1Cu, c.eax);  // 0060272A mov [esi+0x1C], eax
    CallAt(c, 0x0011D5E0, 0x00602732);  // 0060272D call 0x0011D5E0
    c.edx = R32(c.esp + 0x30u);  // 00602732 mov edx, [esp+0x30]
    c.eax = R32(c.edx);  // 00602736 mov eax, [edx]
    c.ecx = R32(c.esp + 0x8u);  // 00602738 mov ecx, [esp+0x08]
    W32(c.esi + 0x24u, c.eax);  // 0060273C mov [esi+0x24], eax
    c.eax = c.esi;  // 0060273F mov eax, esi
    c.esi = Pop(c);  // 00602741 pop esi
    W32(c.fs_base, c.ecx);  // 00602742 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00602749 add esp, 0x10
    return Ret(c, 0x1C);  // 0060274C ret 0x1C
}

// AeThreadFunctor4_ent_arrent_str_hash_GELA_Ctor (00602750): calls PtrVector_Assign_PROLOGUE_45C270, ScriptString_Copy; an SEH frame; ret 0x14
void AeThreadFunctor4_ent_arrent_str_hash_GELA_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00602750 push 0xFFFFFFFF
    Push(c, 0x352F43u);  // 00602752 push 0x352F43
    c.eax = R32(c.fs_base);  // 00602757 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060275D push eax
    W32(c.fs_base, c.esp);  // 0060275E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00602765 push ecx
    Push(c, c.esi);  // 00602766 push esi
    c.esi = c.ecx;  // 00602767 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00602769 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 0060276D mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 00602771 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 00602775 mov [esi+0x04], ecx
    W32(c.esi, 0x80A2D8u);  // 00602778 mov dword ptr [esi], 0x80A2D8
    c.ecx = R32(c.edx);  // 0060277E mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 00602780 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 00602784 mov [esi+0x08], ecx
    c.eax = 0u;  // 00602787 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 00602789 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 0060278C push edx
    W32(c.esp + 0x14u, c.eax);  // 0060278D mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 00602791 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 00602793 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 00602796 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0060279E);  // 00602799 call 0x0045C270
    c.eax = R32(c.esp + 0x24u);  // 0060279E mov eax, [esp+0x24]
    Push(c, c.eax);  // 006027A2 push eax
    c.ecx = c.esi + 0x18u;  // 006027A3 lea ecx, [esi+0x18]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 006027A6 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x006027B0);  // 006027AB call 0x0011D5E0
    c.ecx = R32(c.esp + 0x28u);  // 006027B0 mov ecx, [esp+0x28]
    c.edx = R32(c.ecx);  // 006027B4 mov edx, [ecx]
    c.ecx = R32(c.esp + 0x8u);  // 006027B6 mov ecx, [esp+0x08]
    W32(c.esi + 0x1Cu, c.edx);  // 006027BA mov [esi+0x1C], edx
    c.eax = c.esi;  // 006027BD mov eax, esi
    c.esi = Pop(c);  // 006027BF pop esi
    W32(c.fs_base, c.ecx);  // 006027C0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006027C7 add esp, 0x10
    return Ret(c, 0x14);  // 006027CA ret 0x14
}

// AeThreadFunctor6_ent_arrent_f_f_hash_hash_GELA_Ctor (006027D0): calls PtrVector_Assign_PROLOGUE_45C270; an SEH frame; ret 0x1C
void AeThreadFunctor6_ent_arrent_f_f_hash_hash_GELA_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006027D0 push 0xFFFFFFFF
    Push(c, 0x352F58u);  // 006027D2 push 0x352F58
    c.eax = R32(c.fs_base);  // 006027D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006027DD push eax
    W32(c.fs_base, c.esp);  // 006027DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006027E5 push ecx
    Push(c, c.esi);  // 006027E6 push esi
    c.esi = c.ecx;  // 006027E7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 006027E9 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 006027ED mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 006027F1 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 006027F5 mov [esi+0x04], ecx
    W32(c.esi, 0x80A2E4u);  // 006027F8 mov dword ptr [esi], 0x80A2E4
    c.ecx = R32(c.edx);  // 006027FE mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 00602800 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 00602804 mov [esi+0x08], ecx
    c.eax = 0u;  // 00602807 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 00602809 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 0060280C push edx
    W32(c.esp + 0x14u, c.eax);  // 0060280D mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 00602811 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 00602813 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 00602816 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0060281E);  // 00602819 call 0x0045C270
    c.eax = R32(c.esp + 0x24u);  // 0060281E mov eax, [esp+0x24]
    c.ecx = R32(c.eax);  // 00602822 mov ecx, [eax]
    c.edx = R32(c.esp + 0x28u);  // 00602824 mov edx, [esp+0x28]
    W32(c.esi + 0x18u, c.ecx);  // 00602828 mov [esi+0x18], ecx
    c.eax = R32(c.edx);  // 0060282B mov eax, [edx]
    c.ecx = R32(c.esp + 0x2Cu);  // 0060282D mov ecx, [esp+0x2C]
    W32(c.esi + 0x1Cu, c.eax);  // 00602831 mov [esi+0x1C], eax
    c.edx = R32(c.ecx);  // 00602834 mov edx, [ecx]
    c.eax = R32(c.esp + 0x30u);  // 00602836 mov eax, [esp+0x30]
    W32(c.esi + 0x20u, c.edx);  // 0060283A mov [esi+0x20], edx
    c.ecx = R32(c.eax);  // 0060283D mov ecx, [eax]
    W32(c.esi + 0x24u, c.ecx);  // 0060283F mov [esi+0x24], ecx
    c.ecx = R32(c.esp + 0x8u);  // 00602842 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00602846 mov eax, esi
    c.esi = Pop(c);  // 00602848 pop esi
    W32(c.fs_base, c.ecx);  // 00602849 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00602850 add esp, 0x10
    return Ret(c, 0x1C);  // 00602853 ret 0x1C
}

// AeThreadFunctor6_ent_arrent_f_f_str_hash_GELA_Invoke (00602860): calls ScriptString_Copy, PtrVector_Assign_PROLOGUE_45C270; an SEH frame
void AeThreadFunctor6_ent_arrent_f_f_str_hash_GELA_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00602860 push 0xFFFFFFFF
    Push(c, 0x352ED8u);  // 00602862 push 0x352ED8
    c.eax = R32(c.fs_base);  // 00602867 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060286D push eax
    W32(c.fs_base, c.esp);  // 0060286E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00602875 sub esp, 0x08
    Push(c, c.esi);  // 00602878 push esi
    c.esi = c.ecx;  // 00602879 mov esi, ecx
    c.eax = R32(c.esi + 0x24u);  // 0060287B mov eax, [esi+0x24]
    Push(c, c.eax);  // 0060287E push eax
    Push(c, c.ecx);  // 0060287F push ecx
    c.edx = c.esi + 0x20u;  // 00602880 lea edx, [esi+0x20]
    c.ecx = c.esp;  // 00602883 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00602885 mov [esp+0x0C], esp
    Push(c, c.edx);  // 00602889 push edx
    CallAt(c, 0x0011D5E0, 0x0060288F);  // 0060288A call 0x0011D5E0
    c.ecx = R32(c.esi + 0x1Cu);  // 0060288F mov ecx, [esi+0x1C]
    c.edx = R32(c.esi + 0x18u);  // 00602892 mov edx, [esi+0x18]
    Push(c, c.ecx);  // 00602895 push ecx
    Push(c, c.edx);  // 00602896 push edx
    c.eax = 0u;  // 00602897 xor eax, eax
    c.esp = c.esp - 0xCu;  // 00602899 sub esp, 0x0C
    c.ecx = c.esp;  // 0060289C mov ecx, esp
    W32(c.esp + 0x30u, c.eax);  // 0060289E mov [esp+0x30], eax
    W32(c.ecx, c.eax);  // 006028A2 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 006028A4 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 006028A7 mov [ecx+0x08], eax
    c.eax = c.esi + 0xCu;  // 006028AA lea eax, [esi+0x0C]
    W32(c.esp + 0x24u, c.esp);  // 006028AD mov [esp+0x24], esp
    Push(c, c.eax);  // 006028B1 push eax
    CallAt(c, 0x0045C270, 0x006028B7);  // 006028B2 call 0x0045C270
    Push(c, c.ecx);  // 006028B7 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 006028B8 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 006028BB mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006028BD mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006028C1 mov [eax], ecx
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 006028C3 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x006028CE);  // 006028CB call [esi+0x04]
    c.ecx = R32(c.esp + 0x2Cu);  // 006028CE mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x20u;  // 006028D2 add esp, 0x20
    W32(c.fs_base, c.ecx);  // 006028D5 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006028DC pop esi
    c.esp = c.esp + 0x14u;  // 006028DD add esp, 0x14
    return Ret(c);  // 006028E0 ret
}

// AeThreadFunctor4_ent_arrent_str_hash_GELA_Invoke (006028F0): calls ScriptString_Copy, PtrVector_Assign_PROLOGUE_45C270; an SEH frame
void AeThreadFunctor4_ent_arrent_str_hash_GELA_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006028F0 push 0xFFFFFFFF
    Push(c, 0x352ED8u);  // 006028F2 push 0x352ED8
    c.eax = R32(c.fs_base);  // 006028F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006028FD push eax
    W32(c.fs_base, c.esp);  // 006028FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00602905 sub esp, 0x08
    Push(c, c.esi);  // 00602908 push esi
    c.esi = c.ecx;  // 00602909 mov esi, ecx
    c.eax = R32(c.esi + 0x1Cu);  // 0060290B mov eax, [esi+0x1C]
    Push(c, c.eax);  // 0060290E push eax
    Push(c, c.ecx);  // 0060290F push ecx
    c.edx = c.esi + 0x18u;  // 00602910 lea edx, [esi+0x18]
    c.ecx = c.esp;  // 00602913 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00602915 mov [esp+0x0C], esp
    Push(c, c.edx);  // 00602919 push edx
    CallAt(c, 0x0011D5E0, 0x0060291F);  // 0060291A call 0x0011D5E0
    c.eax = 0u;  // 0060291F xor eax, eax
    c.esp = c.esp - 0xCu;  // 00602921 sub esp, 0x0C
    c.ecx = c.esp;  // 00602924 mov ecx, esp
    W32(c.esp + 0x28u, c.eax);  // 00602926 mov [esp+0x28], eax
    W32(c.ecx, c.eax);  // 0060292A mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0060292C mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0060292F mov [ecx+0x08], eax
    c.eax = c.esi + 0xCu;  // 00602932 lea eax, [esi+0x0C]
    W32(c.esp + 0x1Cu, c.esp);  // 00602935 mov [esp+0x1C], esp
    Push(c, c.eax);  // 00602939 push eax
    CallAt(c, 0x0045C270, 0x0060293F);  // 0060293A call 0x0045C270
    Push(c, c.ecx);  // 0060293F push ecx
    c.ecx = R32(c.esi + 0x8u);  // 00602940 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 00602943 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00602945 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00602949 mov [eax], ecx
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0060294B mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x00602956);  // 00602953 call [esi+0x04]
    c.ecx = R32(c.esp + 0x24u);  // 00602956 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 0060295A add esp, 0x18
    W32(c.fs_base, c.ecx);  // 0060295D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00602964 pop esi
    c.esp = c.esp + 0x14u;  // 00602965 add esp, 0x14
    return Ret(c);  // 00602968 ret
}

// AeThreadFunctor6_ent_arrent_f_f_hash_hash_Invoke (00602970): calls PtrVector_Assign_PROLOGUE_45C270
void AeThreadFunctor6_ent_arrent_f_f_hash_hash_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 00602970 push ecx
    Push(c, c.esi);  // 00602971 push esi
    c.esi = c.ecx;  // 00602972 mov esi, ecx
    c.eax = R32(c.esi + 0x24u);  // 00602974 mov eax, [esi+0x24]
    c.ecx = R32(c.esi + 0x20u);  // 00602977 mov ecx, [esi+0x20]
    c.edx = R32(c.esi + 0x1Cu);  // 0060297A mov edx, [esi+0x1C]
    Push(c, c.eax);  // 0060297D push eax
    c.eax = R32(c.esi + 0x18u);  // 0060297E mov eax, [esi+0x18]
    Push(c, c.ecx);  // 00602981 push ecx
    Push(c, c.edx);  // 00602982 push edx
    Push(c, c.eax);  // 00602983 push eax
    c.esp = c.esp - 0xCu;  // 00602984 sub esp, 0x0C
    c.ecx = c.esp;  // 00602987 mov ecx, esp
    c.eax = 0u;  // 00602989 xor eax, eax
    c.edx = c.esi + 0xCu;  // 0060298B lea edx, [esi+0x0C]
    W32(c.esp + 0x20u, c.esp);  // 0060298E mov [esp+0x20], esp
    Push(c, c.edx);  // 00602992 push edx
    W32(c.ecx, c.eax);  // 00602993 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 00602995 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 00602998 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x006029A0);  // 0060299B call 0x0045C270
    Push(c, c.ecx);  // 006029A0 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 006029A1 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 006029A4 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006029A6 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 006029AA mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x006029AF);  // 006029AC call [esi+0x04]
    c.esp = c.esp + 0x20u;  // 006029AF add esp, 0x20
    c.esi = Pop(c);  // 006029B2 pop esi
    c.ecx = Pop(c);  // 006029B3 pop ecx
    return Ret(c);  // 006029B4 ret
}

// Scr_StartThread_ent_arrent_f_f_str_hash_GELA (00602AA0): calls AeThreadFunctor6_ent_arrent_f_f_str_hash_GELA_Ctor; the script interface's 0x922928, 0x92216C; an SEH frame
void Scr_StartThread_ent_arrent_f_f_str_hash_GELA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00602AA0 push 0xFFFFFFFF
    Push(c, 0x352E9Bu);  // 00602AA2 push 0x352E9B
    c.eax = R32(c.fs_base);  // 00602AA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00602AAD push eax
    W32(c.fs_base, c.esp);  // 00602AAE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00602AB5 push ecx
    Push(c, 0x28u);  // 00602AB6 push 0x28
    CallAt(c, R32(0x922928u), 0x00602ABE);  // 00602AB8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00602ABE add esp, 0x04
    W32(c.esp, c.eax);  // 00602AC1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 00602AC6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 00602ACE jz 0x00602AFC
        c.ecx = R32(c.esp + 0x3Cu);  // 00602AD0 mov ecx, [esp+0x3C]
        c.edx = R32(c.esp + 0x38u);  // 00602AD4 mov edx, [esp+0x38]
        Push(c, c.ecx);  // 00602AD8 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 00602AD9 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 00602ADD push edx
        c.edx = R32(c.esp + 0x38u);  // 00602ADE mov edx, [esp+0x38]
        Push(c, c.ecx);  // 00602AE2 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 00602AE3 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 00602AE7 push edx
        Push(c, c.ecx);  // 00602AE8 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 00602AE9 mov ecx, [esp+0x38]
        c.edx = c.esp + 0x3Cu;  // 00602AED lea edx, [esp+0x3C]
        Push(c, c.edx);  // 00602AF1 push edx
        Push(c, c.ecx);  // 00602AF2 push ecx
        c.ecx = c.eax;  // 00602AF3 mov ecx, eax
        CallAt(c, 0x006026C0, 0x00602AFA);  // 00602AF5 call 0x006026C0
        goto loc_00602AFE;  // 00602AFA jmp 0x00602AFE
    }
    c.eax = 0u;  // 00602AFC xor eax, eax
loc_00602AFE:
    c.edx = R32(c.esp + 0x14u);  // 00602AFE mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 00602B02 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 00602B06 push edx
    c.edx = R32(c.esp + 0x20u);  // 00602B07 mov edx, [esp+0x20]
    Push(c, c.eax);  // 00602B0B push eax
    c.eax = R32(c.esp + 0x30u);  // 00602B0C mov eax, [esp+0x30]
    Push(c, c.eax);  // 00602B10 push eax
    c.eax = R32(c.esp + 0x24u);  // 00602B11 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 00602B15 push ecx
    Push(c, c.edx);  // 00602B16 push edx
    Push(c, c.eax);  // 00602B17 push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00602B18 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x00602B26);  // 00602B20 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00602B26 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00602B2A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00602B31 add esp, 0x28
    return Ret(c);  // 00602B34 ret
}

// AeThreadFunctor6_ent_arrent_f_f_str_hash_GELA_Dtor (00602C90): calls ScriptString_Release, Scr_Free; an SEH frame
void AeThreadFunctor6_ent_arrent_f_f_str_hash_GELA_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00602C90 push 0xFFFFFFFF
    Push(c, 0x352F43u);  // 00602C92 push 0x352F43
    c.eax = R32(c.fs_base);  // 00602C97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00602C9D push eax
    W32(c.fs_base, c.esp);  // 00602C9E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00602CA5 push ecx
    Push(c, c.esi);  // 00602CA6 push esi
    c.esi = c.ecx;  // 00602CA7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 00602CA9 mov [esp+0x04], esi
    c.ecx = c.esi + 0x20u;  // 00602CAD lea ecx, [esi+0x20]
    W32(c.esp + 0x10u, 0x1u);  // 00602CB0 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x00602CBD);  // 00602CB8 call 0x0011D640
    c.eax = R32(c.esi + 0xCu);  // 00602CBD mov eax, [esi+0x0C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 00602CC2 mov byte ptr [esp+0x10], 0x00
    if (ua != 0) {  // 00602CC7 jz 0x00602CD2
        Push(c, c.eax);  // 00602CC9 push eax
        CallAt(c, 0x002F5E10, 0x00602CCF);  // 00602CCA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00602CCF add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 00602CD2 mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 00602CD6 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 00602CDC pop esi
    W32(c.fs_base, c.ecx);  // 00602CDD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00602CE4 add esp, 0x10
    return Ret(c);  // 00602CE7 ret
}

// BroLvl_gela_Level_Ctor (00603BA0): the gela level object built (util_wad_Level_Ctor_PROLOGUE); calls util_wad_Level_Ctor_PROLOGUE, ScriptString_FromRep; an SEH frame
void BroLvl_gela_Level_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00603BA0 push 0xFFFFFFFF
    Push(c, 0x353002u);  // 00603BA2 push 0x353002
    c.eax = R32(c.fs_base);  // 00603BA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00603BAD push eax
    W32(c.fs_base, c.esp);  // 00603BAE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00603BB5 push ecx
    Push(c, c.esi);  // 00603BB6 push esi
    c.esi = c.ecx;  // 00603BB7 mov esi, ecx
    Push(c, c.edi);  // 00603BB9 push edi
    W32(c.esp + 0x8u, c.esi);  // 00603BBA mov [esp+0x08], esi
    CallAt(c, 0x00465BD0, 0x00603BC3);  // 00603BBE call 0x00465BD0
    c.edi = 0u;  // 00603BC3 xor edi, edi
    W32(c.esi, 0x80DDF8u);  // 00603BC5 mov dword ptr [esi], 0x80DDF8
    W32(c.esi + 0x840u, c.edi);  // 00603BCB mov [esi+0x840], edi
    W32(c.esi + 0x844u, c.edi);  // 00603BD1 mov [esi+0x844], edi
    W32(c.esi + 0x848u, c.edi);  // 00603BD7 mov [esi+0x848], edi
    W32(c.esp + 0x14u, c.edi);  // 00603BDD mov [esp+0x14], edi
    W32(c.esi + 0x84Cu, c.edi);  // 00603BE1 mov [esi+0x84C], edi
    W32(c.esi + 0x850u, c.edi);  // 00603BE7 mov [esi+0x850], edi
    W32(c.esi + 0x854u, c.edi);  // 00603BED mov [esi+0x854], edi
    c.eax = R32(0x922EC0u);  // 00603BF3 mov eax, [0x00922EC0]
    W32(c.esi + 0x858u, c.eax);  // 00603BF8 mov [esi+0x858], eax
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00603BFE mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x85Cu, uint8_t((c.ecx & 0xFF)));  // 00603C04 mov byte ptr [esi+0x85C], cl
    W32(c.esi + 0x860u, c.edi);  // 00603C0A mov [esi+0x860], edi
    W32(c.esi + 0x864u, c.edi);  // 00603C10 mov [esi+0x864], edi
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00603C16 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x868u, uint8_t((c.edx & 0xFF)));  // 00603C1C mov byte ptr [esi+0x868], dl
    LoadSS(c, 0, R32(0x922EACu));  // 00603C22 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x86Cu, c.xmm[0].u[0]);  // 00603C2A movss [esi+0x86C], xmm0
    W32(c.esi + 0x870u, c.edi);  // 00603C32 mov [esi+0x870], edi
    W32(c.esi + 0x874u, c.edi);  // 00603C38 mov [esi+0x874], edi
    W32(c.esi + 0x878u, c.edi);  // 00603C3E mov [esi+0x878], edi
    W32(c.esi + 0x87Cu, c.edi);  // 00603C44 mov [esi+0x87C], edi
    W32(c.esi + 0x880u, c.edi);  // 00603C4A mov [esi+0x880], edi
    W32(c.esi + 0x884u, c.edi);  // 00603C50 mov [esi+0x884], edi
    W32(c.esi + 0x888u, c.edi);  // 00603C56 mov [esi+0x888], edi
    W32(c.esi + 0x88Cu, c.edi);  // 00603C5C mov [esi+0x88C], edi
    LoadSS(c, 0, R32(0x922EACu));  // 00603C62 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0x890u, c.xmm[0].u[0]);  // 00603C6A movss [esi+0x890], xmm0
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00603C72 mov al, byte ptr [0x00922ED0]
    Push(c, c.edi);  // 00603C77 push edi
    c.ecx = c.esi + 0x898u;  // 00603C78 lea ecx, [esi+0x898]
    W8(c.esp + 0x18u, uint8_t(0x3u));  // 00603C7E mov byte ptr [esp+0x18], 0x03
    W8(c.esi + 0x894u, uint8_t((c.eax & 0xFF)));  // 00603C83 mov byte ptr [esi+0x894], al
    CallAt(c, 0x0011D5D0, 0x00603C8E);  // 00603C89 call 0x0011D5D0
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00603C8E mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x89Cu, uint8_t((c.ecx & 0xFF)));  // 00603C94 mov byte ptr [esi+0x89C], cl
    c.edx = R32(0x922EC0u);  // 00603C9A mov edx, [0x00922EC0]
    W32(c.esi + 0x8A0u, c.edx);  // 00603CA0 mov [esi+0x8A0], edx
    W32(c.esi + 0x8A4u, c.edi);  // 00603CA6 mov [esi+0x8A4], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00603CAC mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x8A8u, uint8_t((c.eax & 0xFF)));  // 00603CB1 mov byte ptr [esi+0x8A8], al
    W32(c.esi + 0x8ACu, c.edi);  // 00603CB7 mov [esi+0x8AC], edi
    W32(c.esi + 0x8B0u, c.edi);  // 00603CBD mov [esi+0x8B0], edi
    W32(c.esi + 0x8B4u, c.edi);  // 00603CC3 mov [esi+0x8B4], edi
    W32(c.esi + 0x8B8u, c.edi);  // 00603CC9 mov [esi+0x8B8], edi
    W32(c.esi + 0x8BCu, c.edi);  // 00603CCF mov [esi+0x8BC], edi
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00603CD5 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8C0u, uint8_t((c.ecx & 0xFF)));  // 00603CDB mov byte ptr [esi+0x8C0], cl
    c.ecx = R32(c.esp + 0xCu);  // 00603CE1 mov ecx, [esp+0x0C]
    W32(c.esi + 0x8C4u, c.edi);  // 00603CE5 mov [esi+0x8C4], edi
    W32(c.esi + 0x8C8u, c.edi);  // 00603CEB mov [esi+0x8C8], edi
    W32(c.esi + 0x8CCu, c.edi);  // 00603CF1 mov [esi+0x8CC], edi
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00603CF7 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8D0u, uint8_t((c.edx & 0xFF)));  // 00603CFD mov byte ptr [esi+0x8D0], dl
    W32(c.esi + 0x8D4u, c.edi);  // 00603D03 mov [esi+0x8D4], edi
    W32(c.esi + 0x8D8u, c.edi);  // 00603D09 mov [esi+0x8D8], edi
    c.edi = Pop(c);  // 00603D0F pop edi
    c.eax = c.esi;  // 00603D10 mov eax, esi
    c.esi = Pop(c);  // 00603D12 pop esi
    W32(c.fs_base, c.ecx);  // 00603D13 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00603D1A add esp, 0x10
    return Ret(c);  // 00603D1D ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005B9640) { decomp::BroLvl_gela_Event11Wave2Door1(ctx); }
DECOMP_FUNC(005B9D70) { decomp::BroLvl_gela_Event11Wave3KickDoor(ctx); }
DECOMP_FUNC(005BBA90) { decomp::LevelScript_gela_AnimHandles_gela_wounded(ctx); }
DECOMP_FUNC(005BBD10) { decomp::LevelScript_gela_AnimHandles_gela_drone(ctx); }
DECOMP_FUNC(005BC6C0) { decomp::LevelScript_gela_AnimHandle_GetSet(ctx); }
DECOMP_FUNC(005BC7B0) { decomp::LevelScript_gela_AnimHandle_GetSet_Lookup(ctx); }
DECOMP_FUNC(005BC870) { decomp::BroLvl_gela_AnimSetNames(ctx); }
DECOMP_FUNC(005BD570) { decomp::BroLvl_gela_SetFriendlyChain(ctx); }
DECOMP_FUNC(005BDC00) { decomp::BroLvl_gela_CallE30Setters(ctx); }
DECOMP_FUNC(005BF290) { decomp::BroLvl_gela_BazookaPickup(ctx); }
DECOMP_FUNC(005BF690) { decomp::BroLvl_gela_StopShrimpBeachMortars(ctx); }
DECOMP_FUNC(005C0A40) { decomp::BroLvl_gela_MineExplosion(ctx); }
DECOMP_FUNC(005C2960) { decomp::BroLvl_gela_FriendlyChainByNumber(ctx); }
DECOMP_FUNC(005C4720) { decomp::BroLvl_gela_Event8Apc_Message(ctx); }
DECOMP_FUNC(005C4730) { decomp::BroLvl_gela_Event9Balcony3(ctx); }
DECOMP_FUNC(005C4AC0) { decomp::Scr_StartThread_ent_GELA(ctx); }
DECOMP_FUNC(005C4BC0) { decomp::Scr_StartThread_ent_GELA_2(ctx); }
DECOMP_FUNC(005C4CC0) { decomp::Scr_StartThread_ent_GELA_3(ctx); }
DECOMP_FUNC(005C6F00) { decomp::BroLvl_gela_CallFunctionByHash_Thread(ctx); }
DECOMP_FUNC(005C7440) { decomp::BroLvl_gela_PositionArray(ctx); }
DECOMP_FUNC(005C79A0) { decomp::BroLvl_gela_BredaTurret_2(ctx); }
DECOMP_FUNC(005C84F0) { decomp::BroLvl_gela_GenericHumanSetup(ctx); }
DECOMP_FUNC(005CEFC9) { decomp::BroLvl_gela_FriendlyChain510(ctx); }
DECOMP_FUNC(005CF5F0) { decomp::BroLvl_gela_FriendlyChainTriggers(ctx); }
DECOMP_FUNC(005D1030) { decomp::BroLvl_gela_Event8Searchlight(ctx); }
DECOMP_FUNC(005D369D) { decomp::BroLvl_gela_Event9cScene_Chain1000(ctx); }
DECOMP_FUNC(005D3CB0) { decomp::BroLvl_gela_Event9cScene_End(ctx); }
DECOMP_FUNC(005D5530) { decomp::BroLvl_gela_CallPositionArray(ctx); }
DECOMP_FUNC(005D58C0) { decomp::BroLvl_gela_BredaTurret(ctx); }
DECOMP_FUNC(005D5EB0) { decomp::BroLvl_gela_ReserveArray(ctx); }
DECOMP_FUNC(005D7610) { decomp::BroLvl_gela_StartStringThread(ctx); }
DECOMP_FUNC(005DA2D0) { decomp::BroLvl_gela_Event03MortarPitShooter(ctx); }
DECOMP_FUNC(005DC1A0) { decomp::BroLvl_gela_Event08DroneFarDistance(ctx); }
DECOMP_FUNC(005E7720) { decomp::BroLvl_gela_Event0WaterMortars(ctx); }
DECOMP_FUNC(005E7A60) { decomp::BroLvl_gela_Event2Mortars(ctx); }
DECOMP_FUNC(005E88E0) { decomp::BroLvl_gela_CeilingDust(ctx); }
DECOMP_FUNC(005E8C20) { decomp::BroLvl_gela_Event8Mortars(ctx); }
DECOMP_FUNC(005E8E30) { decomp::BroLvl_gela_Event10CeilingParticles(ctx); }
DECOMP_FUNC(005E9C20) { decomp::BroLvl_gela_CeilingDustCopy(ctx); }
DECOMP_FUNC(005EC540) { decomp::BroLvl_gela_RegisterKey5EC540(ctx); }
DECOMP_FUNC(005EE150) { decomp::BroLvl_gela_RegisterPassenger1(ctx); }
DECOMP_FUNC(005F09D0) { decomp::BroLvl_gela_SetupWoundedDrones(ctx); }
DECOMP_FUNC(005F544D) { decomp::BroLvl_gela_Event9RangerPatrol_Delete(ctx); }
DECOMP_FUNC(005F66B0) { decomp::BroLvl_gela_SetupLevelTables(ctx); }
DECOMP_FUNC(005FA080) { decomp::BroLvl_gela_Event10MortarGuys(ctx); }
DECOMP_FUNC(00601D00) { decomp::LevelScript_gela_Main(ctx); }
DECOMP_FUNC(00602230) { decomp::AeThreadFunctor5_ent_ent_ent_f_ent_Invoke(ctx); }
DECOMP_FUNC(00602290) { decomp::AeThreadFunctor5_ent_ent_f_vec_b_Invoke(ctx); }
DECOMP_FUNC(006022D0) { decomp::AeThreadFunctor4_ent_ent_f_vec_Invoke(ctx); }
DECOMP_FUNC(00602350) { decomp::AeThreadFunctor7_ent_ent_str_i_f_f_b_GELA_Ctor(ctx); }
DECOMP_FUNC(006023E0) { decomp::AeThreadFunctor7_ent_ent_str_i_f_f_b_Invoke(ctx); }
DECOMP_FUNC(006026C0) { decomp::AeThreadFunctor6_ent_arrent_f_f_str_hash_GELA_Ctor(ctx); }
DECOMP_FUNC(00602750) { decomp::AeThreadFunctor4_ent_arrent_str_hash_GELA_Ctor(ctx); }
DECOMP_FUNC(006027D0) { decomp::AeThreadFunctor6_ent_arrent_f_f_hash_hash_GELA_Ctor(ctx); }
DECOMP_FUNC(00602860) { decomp::AeThreadFunctor6_ent_arrent_f_f_str_hash_GELA_Invoke(ctx); }
DECOMP_FUNC(006028F0) { decomp::AeThreadFunctor4_ent_arrent_str_hash_GELA_Invoke(ctx); }
DECOMP_FUNC(00602970) { decomp::AeThreadFunctor6_ent_arrent_f_f_hash_hash_Invoke(ctx); }
DECOMP_FUNC(00602AA0) { decomp::Scr_StartThread_ent_arrent_f_f_str_hash_GELA(ctx); }
DECOMP_FUNC(00602C90) { decomp::AeThreadFunctor6_ent_arrent_f_f_str_hash_GELA_Dtor(ctx); }
DECOMP_FUNC(00603BA0) { decomp::BroLvl_gela_Level_Ctor(ctx); }
