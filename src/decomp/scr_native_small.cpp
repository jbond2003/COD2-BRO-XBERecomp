// Small functions of the level scripts compiled to native code (0x120000-0x1E0000): field getters and setters by
// hash, threads started on objects, argument forwarders, and the vector and list helpers they share. They reach the
// script VM through its table of imports (0x922xxx).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code. The script functions have no names of their own: each is named for what
// it does.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (ifs and loops where it jumps).
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// ScrNative_DirectionToTarget: script code: the vector from the second argument to the third normalised (0x922284) and set as the result of the object (field 0xf9ed2681 checked first)
void ScrNative_DirectionToTarget(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 00120220 sub esp, 0x30
    Push(c, c.esi);  // 00120223 push esi
    c.esi = R32(c.esp + 0x38u);  // 00120224 mov esi, [esp+0x38]
    Push(c, 0xF9ED2681u);  // 00120228 push 0xF9ED2681
    Push(c, c.esi);  // 0012022D push esi
    CallAt(c, R32(0x922188u), 0x00120234);  // 0012022E call [0x00922188]
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 00120234 movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x44u);  // 0012023A subss xmm0, [esp+0x44]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00120240 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 00120246 movss xmm0, dword ptr [esp+0x54]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x48u);  // 0012024C subss xmm0, [esp+0x48]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00120252 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 00120258 movss xmm0, dword ptr [esp+0x58]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x4Cu);  // 0012025E subss xmm0, [esp+0x4C]
    c.eax = c.esp + 0xCu;  // 00120264 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00120268 push eax
    c.ecx = c.esp + 0x54u;  // 00120269 lea ecx, [esp+0x54]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0012026D movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00120273 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 0012027B push ecx
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0012027C movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00120282 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00120288 movss [esp+0x60], xmm0
    CallAt(c, R32(0x922284u), 0x00120294);  // 0012028E call [0x00922284]
    c.edx = R32(c.esp + 0x58u);  // 00120294 mov edx, [esp+0x58]
    c.eax = R32(c.esp + 0x5Cu);  // 00120298 mov eax, [esp+0x5C]
    c.ecx = R32(c.esp + 0x60u);  // 0012029C mov ecx, [esp+0x60]
    W32(c.esp + 0x4Cu, c.edx);  // 001202A0 mov [esp+0x4C], edx
    c.edx = c.esp + 0x2Cu;  // 001202A4 lea edx, [esp+0x2C]
    Push(c, c.esi);  // 001202A8 push esi
    Push(c, c.edx);  // 001202A9 push edx
    W32(c.esp + 0x58u, c.eax);  // 001202AA mov [esp+0x58], eax
    W32(c.esp + 0x5Cu, c.ecx);  // 001202AE mov [esp+0x5C], ecx
    CallAt(c, R32(0x922BA0u), 0x001202B8);  // 001202B2 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 001202B8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001202BA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001202BD mov eax, [eax+0x08]
    W32(c.esp + 0x1Cu, c.ecx);  // 001202C0 mov [esp+0x1C], ecx
    c.ecx = c.esp + 0x40u;  // 001202C4 lea ecx, [esp+0x40]
    Push(c, c.esi);  // 001202C8 push esi
    Push(c, c.ecx);  // 001202C9 push ecx
    W32(c.esp + 0x28u, c.edx);  // 001202CA mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 001202CE mov [esp+0x2C], eax
    CallAt(c, R32(0x922BA0u), 0x001202D8);  // 001202D2 call [0x00922BA0]
    c.edx = R32(c.eax);  // 001202D8 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 001202DA mov ecx, [eax+0x04]
    Push(c, 0x0u);  // 001202DD push 0x00
    W32(c.esp + 0x6Cu, c.edx);  // 001202DF mov [esp+0x6C], edx
    c.edx = R32(c.eax + 0x8u);  // 001202E3 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x78u);  // 001202E6 mov eax, [esp+0x78]
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 001202EA movss xmm0, dword ptr [esp+0x6C]
    Push(c, 0x0u);  // 001202F0 push 0x00
    W32(c.esp + 0x74u, c.ecx);  // 001202F2 mov [esp+0x74], ecx
    Push(c, c.eax);  // 001202F6 push eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 001202F7 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 001202FD movss xmm0, dword ptr [esp+0x6C]
    c.ecx = c.esp + 0x3Cu;  // 00120303 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00120307 push ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00120308 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 0012030E movss xmm0, dword ptr [esp+0x3C]
    Push(c, c.esi);  // 00120314 push esi
    W32(c.esp + 0x84u, c.edx);  // 00120315 mov [esp+0x84], edx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0012031C movss [esp+0x4C], xmm0
    CallAt(c, R32(0x9227A8u), 0x00120328);  // 00120322 call [0x009227A8]
    c.esp = c.esp + 0x34u;  // 00120328 add esp, 0x34
    c.esi = Pop(c);  // 0012032B pop esi
    c.esp = c.esp + 0x30u;  // 0012032C add esp, 0x30
    return Ret(c);  // 0012032F ret
}

// ScrNative_RegisterSoundAliases: script code: a table of 0x26 sound alias names built on the stack and registered
void ScrNative_RegisterSoundAliases(X86Context& c) {
    c.esp = c.esp - 0x98u;  // 00121ED0 sub esp, 0x98
    Push(c, 0x26u);  // 00121ED6 push 0x26
    W32(c.esp + 0x4u, 0x823CE8u);  // 00121ED8 mov dword ptr [esp+0x04], 0x823CE8
    W32(c.esp + 0x8u, 0x823CC4u);  // 00121EE0 mov dword ptr [esp+0x08], 0x823CC4
    W32(c.esp + 0xCu, 0x823C98u);  // 00121EE8 mov dword ptr [esp+0x0C], 0x823C98
    W32(c.esp + 0x10u, 0x823C74u);  // 00121EF0 mov dword ptr [esp+0x10], 0x823C74
    W32(c.esp + 0x14u, 0x823C50u);  // 00121EF8 mov dword ptr [esp+0x14], 0x823C50
    W32(c.esp + 0x18u, 0x823C2Cu);  // 00121F00 mov dword ptr [esp+0x18], 0x823C2C
    W32(c.esp + 0x1Cu, 0x823C00u);  // 00121F08 mov dword ptr [esp+0x1C], 0x823C00
    W32(c.esp + 0x20u, 0x823BD8u);  // 00121F10 mov dword ptr [esp+0x20], 0x823BD8
    W32(c.esp + 0x24u, 0x823BB4u);  // 00121F18 mov dword ptr [esp+0x24], 0x823BB4
    W32(c.esp + 0x28u, 0x823B8Cu);  // 00121F20 mov dword ptr [esp+0x28], 0x823B8C
    W32(c.esp + 0x2Cu, 0x823B68u);  // 00121F28 mov dword ptr [esp+0x2C], 0x823B68
    W32(c.esp + 0x30u, 0x823B44u);  // 00121F30 mov dword ptr [esp+0x30], 0x823B44
    W32(c.esp + 0x34u, 0x823B1Cu);  // 00121F38 mov dword ptr [esp+0x34], 0x823B1C
    W32(c.esp + 0x38u, 0x823AF8u);  // 00121F40 mov dword ptr [esp+0x38], 0x823AF8
    W32(c.esp + 0x3Cu, 0x823ACCu);  // 00121F48 mov dword ptr [esp+0x3C], 0x823ACC
    W32(c.esp + 0x40u, 0x823AA4u);  // 00121F50 mov dword ptr [esp+0x40], 0x823AA4
    W32(c.esp + 0x44u, 0x823A7Cu);  // 00121F58 mov dword ptr [esp+0x44], 0x823A7C
    W32(c.esp + 0x48u, 0x823A54u);  // 00121F60 mov dword ptr [esp+0x48], 0x823A54
    W32(c.esp + 0x4Cu, 0x823A30u);  // 00121F68 mov dword ptr [esp+0x4C], 0x823A30
    W32(c.esp + 0x50u, 0x823A08u);  // 00121F70 mov dword ptr [esp+0x50], 0x823A08
    W32(c.esp + 0x54u, 0x8239E0u);  // 00121F78 mov dword ptr [esp+0x54], 0x8239E0
    W32(c.esp + 0x58u, 0x8239BCu);  // 00121F80 mov dword ptr [esp+0x58], 0x8239BC
    W32(c.esp + 0x5Cu, 0x823994u);  // 00121F88 mov dword ptr [esp+0x5C], 0x823994
    W32(c.esp + 0x60u, 0x823970u);  // 00121F90 mov dword ptr [esp+0x60], 0x823970
    W32(c.esp + 0x64u, 0x823948u);  // 00121F98 mov dword ptr [esp+0x64], 0x823948
    W32(c.esp + 0x68u, 0x823920u);  // 00121FA0 mov dword ptr [esp+0x68], 0x823920
    W32(c.esp + 0x6Cu, 0x8238FCu);  // 00121FA8 mov dword ptr [esp+0x6C], 0x8238FC
    W32(c.esp + 0x70u, 0x8238D4u);  // 00121FB0 mov dword ptr [esp+0x70], 0x8238D4
    W32(c.esp + 0x74u, 0x8238B0u);  // 00121FB8 mov dword ptr [esp+0x74], 0x8238B0
    W32(c.esp + 0x78u, 0x823888u);  // 00121FC0 mov dword ptr [esp+0x78], 0x823888
    W32(c.esp + 0x7Cu, 0x823860u);  // 00121FC8 mov dword ptr [esp+0x7C], 0x823860
    W32(c.esp + 0x80u, 0x823838u);  // 00121FD0 mov dword ptr [esp+0x80], 0x823838
    W32(c.esp + 0x84u, 0x823814u);  // 00121FDB mov dword ptr [esp+0x84], 0x823814
    W32(c.esp + 0x88u, 0x8237ECu);  // 00121FE6 mov dword ptr [esp+0x88], 0x8237EC
    W32(c.esp + 0x8Cu, 0x8237C4u);  // 00121FF1 mov dword ptr [esp+0x8C], 0x8237C4
    W32(c.esp + 0x90u, 0x82379Cu);  // 00121FFC mov dword ptr [esp+0x90], 0x82379C
    W32(c.esp + 0x94u, 0x823774u);  // 00122007 mov dword ptr [esp+0x94], 0x823774
    W32(c.esp + 0x98u, 0x823748u);  // 00122012 mov dword ptr [esp+0x98], 0x823748
    CallAt(c, R32(0x92222Cu), 0x00122023);  // 0012201D call [0x0092222C]
    c.eax = R32(c.esp + c.eax * 4 + 0x4u);  // 00122023 mov eax, [esp+eax*4+0x04]
    Push(c, c.eax);  // 00122027 push eax
    Push(c, 0x823738u);  // 00122028 push 0x823738
    CallAt(c, R32(0x9222E4u), 0x00122033);  // 0012202D call [0x009222E4]
    c.esp = c.esp + 0xA4u;  // 00122033 add esp, 0xA4
    return Ret(c);  // 00122039 ret
}

// ScrNative_FieldSwitch3A: script code: one of three fields (0x8cd1ac, 0x8cd194, 0x8cd1a0) by the hash in the argument read (eax given) or written (edx); 0 for another hash
void ScrNative_FieldSwitch3A(X86Context& c) {
    // cmp ecx, 0x2C80A44C
    if (c.ecx != 0x2C80A44Cu) {  // 00123FC6 jz 0x00124011
        // cmp ecx, 0x5280AA6D
        if (c.ecx != 0x5280AA6Du) {  // 00123FCE jz 0x00123FF6
            // cmp ecx, 0xB0051262
            if (c.ecx != 0xB0051262u) {  // 00123FD6 jz 0x00123FDB
                c.eax = 0u;  // 00123FD8 xor eax, eax
                return Ret(c);  // 00123FDA ret
            }
            // test eax, eax
            if (c.eax != 0) {  // 00123FDD jz 0x00123FED
                c.ecx = R32(0x8CD1ACu);  // 00123FDF mov ecx, [0x008CD1AC]
                W32(c.eax, c.ecx);  // 00123FE5 mov [eax], ecx
                c.eax = R32(0x8CD1ACu);  // 00123FE7 mov eax, [0x008CD1AC]
                return Ret(c);  // 00123FEC ret
            }
            W32(0x8CD1ACu, c.edx);  // 00123FED mov [0x008CD1AC], edx
            c.eax = c.edx;  // 00123FF3 mov eax, edx
            return Ret(c);  // 00123FF5 ret
        }
        // test eax, eax
        if (c.eax != 0) {  // 00123FF8 jz 0x00124008
            c.edx = R32(0x8CD194u);  // 00123FFA mov edx, [0x008CD194]
            W32(c.eax, c.edx);  // 00124000 mov [eax], edx
            c.eax = R32(0x8CD194u);  // 00124002 mov eax, [0x008CD194]
            return Ret(c);  // 00124007 ret
        }
        W32(0x8CD194u, c.edx);  // 00124008 mov [0x008CD194], edx
        c.eax = c.edx;  // 0012400E mov eax, edx
        return Ret(c);  // 00124010 ret
    }
    // test eax, eax
    if (c.eax != 0) {  // 00124013 jz 0x00124023
        c.ecx = R32(0x8CD1A0u);  // 00124015 mov ecx, [0x008CD1A0]
        W32(c.eax, c.ecx);  // 0012401B mov [eax], ecx
        c.eax = R32(0x8CD1A0u);  // 0012401D mov eax, [0x008CD1A0]
        return Ret(c);  // 00124022 ret
    }
    W32(0x8CD1A0u, c.edx);  // 00124023 mov [0x008CD1A0], edx
    c.eax = c.edx;  // 00124029 mov eax, edx
    return Ret(c);  // 0012402B ret
}

// ScrNative_FieldSwitch3B: script code: one of three fields (0x8cd1c4, 0x8cd1d0, 0x8cd1b8) by the hash read or written; 0 for another hash
void ScrNative_FieldSwitch3B(X86Context& c) {
    // cmp ecx, 0x38B194
    if (c.ecx != 0x38B194u) {  // 00124036 jz 0x00124081
        // cmp ecx, 0xFEF4D22C
        if (c.ecx != 0xFEF4D22Cu) {  // 0012403E jz 0x00124066
            // cmp ecx, 0xFEF4D22F
            if (c.ecx != 0xFEF4D22Fu) {  // 00124046 jz 0x0012404B
                c.eax = 0u;  // 00124048 xor eax, eax
                return Ret(c);  // 0012404A ret
            }
            // test eax, eax
            if (c.eax != 0) {  // 0012404D jz 0x0012405D
                c.ecx = R32(0x8CD1C4u);  // 0012404F mov ecx, [0x008CD1C4]
                W32(c.eax, c.ecx);  // 00124055 mov [eax], ecx
                c.eax = R32(0x8CD1C4u);  // 00124057 mov eax, [0x008CD1C4]
                return Ret(c);  // 0012405C ret
            }
            W32(0x8CD1C4u, c.edx);  // 0012405D mov [0x008CD1C4], edx
            c.eax = c.edx;  // 00124063 mov eax, edx
            return Ret(c);  // 00124065 ret
        }
        // test eax, eax
        if (c.eax != 0) {  // 00124068 jz 0x00124078
            c.edx = R32(0x8CD1D0u);  // 0012406A mov edx, [0x008CD1D0]
            W32(c.eax, c.edx);  // 00124070 mov [eax], edx
            c.eax = R32(0x8CD1D0u);  // 00124072 mov eax, [0x008CD1D0]
            return Ret(c);  // 00124077 ret
        }
        W32(0x8CD1D0u, c.edx);  // 00124078 mov [0x008CD1D0], edx
        c.eax = c.edx;  // 0012407E mov eax, edx
        return Ret(c);  // 00124080 ret
    }
    // test eax, eax
    if (c.eax != 0) {  // 00124083 jz 0x00124093
        c.ecx = R32(0x8CD1B8u);  // 00124085 mov ecx, [0x008CD1B8]
        W32(c.eax, c.ecx);  // 0012408B mov [eax], ecx
        c.eax = R32(0x8CD1B8u);  // 0012408D mov eax, [0x008CD1B8]
        return Ret(c);  // 00124092 ret
    }
    W32(0x8CD1B8u, c.edx);  // 00124093 mov [0x008CD1B8], edx
    c.eax = c.edx;  // 00124099 mov eax, edx
    return Ret(c);  // 0012409B ret
}

// ScrNative_FieldSwitch2A: script code: one of two fields (0x8cd4b8, 0x8cd4ac) by the hash read or written; 0 for another hash
void ScrNative_FieldSwitch2A(X86Context& c) {
    // cmp ecx, 0x4D1B31EA
    if (c.ecx != 0x4D1B31EAu) {  // 00124966 jz 0x0012498E
        // cmp ecx, 0x98F58CA8
        if (c.ecx != 0x98F58CA8u) {  // 0012496E jz 0x00124973
            c.eax = 0u;  // 00124970 xor eax, eax
            return Ret(c);  // 00124972 ret
        }
        // test eax, eax
        if (c.eax != 0) {  // 00124975 jz 0x00124985
            c.ecx = R32(0x8CD4B8u);  // 00124977 mov ecx, [0x008CD4B8]
            W32(c.eax, c.ecx);  // 0012497D mov [eax], ecx
            c.eax = R32(0x8CD4B8u);  // 0012497F mov eax, [0x008CD4B8]
            return Ret(c);  // 00124984 ret
        }
        W32(0x8CD4B8u, c.edx);  // 00124985 mov [0x008CD4B8], edx
        c.eax = c.edx;  // 0012498B mov eax, edx
        return Ret(c);  // 0012498D ret
    }
    // test eax, eax
    if (c.eax != 0) {  // 00124990 jz 0x001249A0
        c.edx = R32(0x8CD4ACu);  // 00124992 mov edx, [0x008CD4AC]
        W32(c.eax, c.edx);  // 00124998 mov [eax], edx
        c.eax = R32(0x8CD4ACu);  // 0012499A mov eax, [0x008CD4AC]
        return Ret(c);  // 0012499F ret
    }
    W32(0x8CD4ACu, c.edx);  // 001249A0 mov [0x008CD4AC], edx
    c.eax = c.edx;  // 001249A6 mov eax, edx
    return Ret(c);  // 001249A8 ret
}

// ScrNative_FieldSwitch2B: script code: one of two fields (0x8cd4d0, 0x8cd4c4) by the hash read or written; 0 for another hash
void ScrNative_FieldSwitch2B(X86Context& c) {
    // cmp ecx, 0x7C7A5B7
    if (c.ecx != 0x7C7A5B7u) {  // 001249B6 jz 0x001249DE
        // cmp ecx, 0xCF5A3344
        if (c.ecx != 0xCF5A3344u) {  // 001249BE jz 0x001249C3
            c.eax = 0u;  // 001249C0 xor eax, eax
            return Ret(c);  // 001249C2 ret
        }
        // test eax, eax
        if (c.eax != 0) {  // 001249C5 jz 0x001249D5
            c.ecx = R32(0x8CD4D0u);  // 001249C7 mov ecx, [0x008CD4D0]
            W32(c.eax, c.ecx);  // 001249CD mov [eax], ecx
            c.eax = R32(0x8CD4D0u);  // 001249CF mov eax, [0x008CD4D0]
            return Ret(c);  // 001249D4 ret
        }
        W32(0x8CD4D0u, c.edx);  // 001249D5 mov [0x008CD4D0], edx
        c.eax = c.edx;  // 001249DB mov eax, edx
        return Ret(c);  // 001249DD ret
    }
    // test eax, eax
    if (c.eax != 0) {  // 001249E0 jz 0x001249F0
        c.edx = R32(0x8CD4C4u);  // 001249E2 mov edx, [0x008CD4C4]
        W32(c.eax, c.edx);  // 001249E8 mov [eax], edx
        c.eax = R32(0x8CD4C4u);  // 001249EA mov eax, [0x008CD4C4]
        return Ret(c);  // 001249EF ret
    }
    W32(0x8CD4C4u, c.edx);  // 001249F0 mov [0x008CD4C4], edx
    c.eax = c.edx;  // 001249F6 mov eax, edx
    return Ret(c);  // 001249F8 ret
}

// ScrNative_FieldSwitch3C: script code: one of three fields (0x8cd500, 0x8cd4f4, 0x8cd4e8) by the hash in eax read (ecx given) or written (edx); 0 for another hash
void ScrNative_FieldSwitch3C(X86Context& c) {
    uint32_t flags_a = 0;
    flags_a = c.eax; c.eax = c.eax - 0x38B194u;  // 00124A30 sub eax, 0x38B194
    if (flags_a != 0x38B194u) {  // 00124A35 jz 0x00124A79
        flags_a = c.eax; c.eax = c.eax - 0xA903F19u;  // 00124A37 sub eax, 0xA903F19
        if (flags_a != 0xA903F19u) {  // 00124A3C jz 0x00124A5E
            c.eax = c.eax - 1u;  // 00124A3E dec eax
            if (c.eax != 0) {  // 00124A3F jz 0x00124A44
                c.eax = 0u;  // 00124A41 xor eax, eax
                return Ret(c);  // 00124A43 ret
            }
            // test ecx, ecx
            if (c.ecx != 0) {  // 00124A46 jz 0x00124A55
                c.eax = R32(0x8CD500u);  // 00124A48 mov eax, [0x008CD500]
                W32(c.ecx, c.eax);  // 00124A4D mov [ecx], eax
                c.eax = R32(0x8CD500u);  // 00124A4F mov eax, [0x008CD500]
                return Ret(c);  // 00124A54 ret
            }
            W32(0x8CD500u, c.edx);  // 00124A55 mov [0x008CD500], edx
            c.eax = c.edx;  // 00124A5B mov eax, edx
            return Ret(c);  // 00124A5D ret
        }
        // test ecx, ecx
        if (c.ecx != 0) {  // 00124A60 jz 0x00124A70
            c.edx = R32(0x8CD4F4u);  // 00124A62 mov edx, [0x008CD4F4]
            W32(c.ecx, c.edx);  // 00124A68 mov [ecx], edx
            c.eax = R32(0x8CD4F4u);  // 00124A6A mov eax, [0x008CD4F4]
            return Ret(c);  // 00124A6F ret
        }
        W32(0x8CD4F4u, c.edx);  // 00124A70 mov [0x008CD4F4], edx
        c.eax = c.edx;  // 00124A76 mov eax, edx
        return Ret(c);  // 00124A78 ret
    }
    // test ecx, ecx
    if (c.ecx != 0) {  // 00124A7B jz 0x00124A8A
        c.eax = R32(0x8CD4E8u);  // 00124A7D mov eax, [0x008CD4E8]
        W32(c.ecx, c.eax);  // 00124A82 mov [ecx], eax
        c.eax = R32(0x8CD4E8u);  // 00124A84 mov eax, [0x008CD4E8]
        return Ret(c);  // 00124A89 ret
    }
    W32(0x8CD4E8u, c.edx);  // 00124A8A mov [0x008CD4E8], edx
    c.eax = c.edx;  // 00124A90 mov eax, edx
    return Ret(c);  // 00124A92 ret
}

// ScrNative_BothTrue: script code: true when both calls of 0x18b0e0 answer true
void ScrNative_BothTrue(X86Context& c) {
    CallAt(c, 0x0018B0E0, 0x00124BD5);  // 00124BD0 call 0x0018B0E0
    CallAt(c, 0x0018B0E0, 0x00124BDA);  // 00124BD5 call 0x0018B0E0
    // test al, al
    SetLow8(c.eax, (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) != 0) ? 1u : 0u);  // 00124BDC setnz al
    return Ret(c);  // 00124BDF ret
}

// ScrNative_GetVecField6FF72745: script code: the first word of the vector field 0x6ff72745 of the object (the default object when it has none), made with a zero vector when missing
void ScrNative_GetVecField6FF72745(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012A500 mov eax, [esp+0x04]
    c.esp = c.esp - 0xCu;  // 0012A504 sub esp, 0x0C
    Push(c, c.esi);  // 0012A507 push esi
    Push(c, c.eax);  // 0012A508 push eax
    CallAt(c, 0x0011DB20, 0x0012A50E);  // 0012A509 call 0x0011DB20
    c.esi = c.eax;  // 0012A50E mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012A510 add esp, 0x04
    // test esi, esi
    if (c.esi == 0) {  // 0012A515 jnz 0x0012A51C
        c.esi = 0x922E94u;  // 0012A517 mov esi, 0x922E94
    }
    Push(c, 0x6FF72745u);  // 0012A51C push 0x6FF72745
    c.ecx = c.esi;  // 0012A521 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012A528);  // 0012A523 call 0x0011DB70
    // test eax, eax
    if (c.eax == 0) {  // 0012A52A jnz 0x0012A557
        LoadSS(c, 0, R32(0x922EB8u));  // 0012A52C movss xmm0, dword ptr [0x00922EB8]
        c.ecx = c.esp + 0x4u;  // 0012A534 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012A538 push ecx
        Push(c, 0x6FF72745u);  // 0012A539 push 0x6FF72745
        c.ecx = c.esi;  // 0012A53E mov ecx, esi
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0012A540 movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0012A546 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0012A54C movss [esp+0x14], xmm0
        CallAt(c, 0x005B41B0, 0x0012A557);  // 0012A552 call 0x005B41B0
    }
    c.eax = R32(c.eax);  // 0012A557 mov eax, [eax]
    c.esi = Pop(c);  // 0012A559 pop esi
    c.esp = c.esp + 0xCu;  // 0012A55A add esp, 0x0C
    return Ret(c);  // 0012A55D ret
}

// ScrNative_GetVecFieldE2E8D8A5: script code: the first word of the vector field 0xe2e8d8a5 of the object (the default object when it has none), made with a zero vector when missing
void ScrNative_GetVecFieldE2E8D8A5(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012BCF0 mov eax, [esp+0x04]
    c.esp = c.esp - 0xCu;  // 0012BCF4 sub esp, 0x0C
    Push(c, c.esi);  // 0012BCF7 push esi
    Push(c, c.eax);  // 0012BCF8 push eax
    CallAt(c, 0x0011DB20, 0x0012BCFE);  // 0012BCF9 call 0x0011DB20
    c.esi = c.eax;  // 0012BCFE mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012BD00 add esp, 0x04
    // test esi, esi
    if (c.esi == 0) {  // 0012BD05 jnz 0x0012BD0C
        c.esi = 0x922E94u;  // 0012BD07 mov esi, 0x922E94
    }
    Push(c, 0xE2E8D8A5u);  // 0012BD0C push 0xE2E8D8A5
    c.ecx = c.esi;  // 0012BD11 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012BD18);  // 0012BD13 call 0x0011DB70
    // test eax, eax
    if (c.eax == 0) {  // 0012BD1A jnz 0x0012BD47
        LoadSS(c, 0, R32(0x922EB8u));  // 0012BD1C movss xmm0, dword ptr [0x00922EB8]
        c.ecx = c.esp + 0x4u;  // 0012BD24 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012BD28 push ecx
        Push(c, 0xE2E8D8A5u);  // 0012BD29 push 0xE2E8D8A5
        c.ecx = c.esi;  // 0012BD2E mov ecx, esi
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0012BD30 movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0012BD36 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0012BD3C movss [esp+0x14], xmm0
        CallAt(c, 0x005B41B0, 0x0012BD47);  // 0012BD42 call 0x005B41B0
    }
    c.eax = R32(c.eax);  // 0012BD47 mov eax, [eax]
    c.esi = Pop(c);  // 0012BD49 pop esi
    c.esp = c.esp + 0xCu;  // 0012BD4A add esp, 0x0C
    return Ret(c);  // 0012BD4D ret
}

// ScrNative_GetField2F68C7A5: script code: the field 0x2f68c7a5 of the object (the default object when it has none), made with 0 when missing
void ScrNative_GetField2F68C7A5(X86Context& c) {
    Push(c, c.ecx);  // 0012D8B0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012D8B1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012D8B5 push esi
    Push(c, c.eax);  // 0012D8B6 push eax
    CallAt(c, 0x0011DB20, 0x0012D8BC);  // 0012D8B7 call 0x0011DB20
    c.esi = c.eax;  // 0012D8BC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D8BE add esp, 0x04
    // test esi, esi
    if (c.esi == 0) {  // 0012D8C3 jnz 0x0012D8CA
        c.esi = 0x922E94u;  // 0012D8C5 mov esi, 0x922E94
    }
    Push(c, 0x2F68C7A5u);  // 0012D8CA push 0x2F68C7A5
    c.ecx = c.esi;  // 0012D8CF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D8D6);  // 0012D8D1 call 0x0011DB70
    // test eax, eax
    if (c.eax == 0) {  // 0012D8D8 jnz 0x0012D8EF
        c.ecx = c.esp + 0x4u;  // 0012D8DA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012D8DE push ecx
        Push(c, 0x2F68C7A5u);  // 0012D8DF push 0x2F68C7A5
        c.ecx = c.esi;  // 0012D8E4 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012D8E6 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012D8EF);  // 0012D8EA call 0x00458E10
    }
    c.esi = Pop(c);  // 0012D8EF pop esi
    c.ecx = Pop(c);  // 0012D8F0 pop ecx
    return Ret(c);  // 0012D8F1 ret
}

// ScrNative_CallWithString3EB0: script code: a script string of the argument passed with the object to 0x133eb0, then the object released (0x922540); the result word written out
void ScrNative_CallWithString3EB0(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 00133FC0 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 00133FC4 push esi
    Push(c, c.eax);  // 00133FC5 push eax
    Push(c, c.ecx);  // 00133FC6 push ecx
    c.ecx = c.esp;  // 00133FC7 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00133FC9 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00133FCD push ecx
    c.ecx = c.esp + 0x18u;  // 00133FCE lea ecx, [esp+0x18]
    CallAt(c, 0x00119EF0, 0x00133FD7);  // 00133FD2 call 0x00119EF0
    c.esi = R32(c.esp + 0x14u);  // 00133FD7 mov esi, [esp+0x14]
    Push(c, c.ecx);  // 00133FDB push ecx
    c.eax = c.esp;  // 00133FDC mov eax, esp
    c.edx = c.esp + 0x18u;  // 00133FDE lea edx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.esp);  // 00133FE2 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00133FE6 push edx
    W32(c.eax, c.esi);  // 00133FE7 mov [eax], esi
    CallAt(c, 0x00133EB0, 0x00133FEE);  // 00133FE9 call 0x00133EB0
    Push(c, c.esi);  // 00133FEE push esi
    CallAt(c, R32(0x922540u), 0x00133FF5);  // 00133FEF call [0x00922540]
    c.eax = R32(c.esp + 0x1Cu);  // 00133FF5 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 00133FF9 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x14u;  // 00133FFD add esp, 0x14
    W32(c.eax, c.ecx);  // 00134000 mov [eax], ecx
    c.esi = Pop(c);  // 00134002 pop esi
    return Ret(c);  // 00134003 ret
}

// ScrNative_CallWithString4010: script code: the same with 0x134010
void ScrNative_CallWithString4010(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 00134100 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 00134104 push esi
    Push(c, c.eax);  // 00134105 push eax
    Push(c, c.ecx);  // 00134106 push ecx
    c.ecx = c.esp;  // 00134107 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00134109 mov [esp+0x18], esp
    Push(c, c.ecx);  // 0013410D push ecx
    c.ecx = c.esp + 0x18u;  // 0013410E lea ecx, [esp+0x18]
    CallAt(c, 0x00119EF0, 0x00134117);  // 00134112 call 0x00119EF0
    c.esi = R32(c.esp + 0x14u);  // 00134117 mov esi, [esp+0x14]
    Push(c, c.ecx);  // 0013411B push ecx
    c.eax = c.esp;  // 0013411C mov eax, esp
    c.edx = c.esp + 0x18u;  // 0013411E lea edx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.esp);  // 00134122 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00134126 push edx
    W32(c.eax, c.esi);  // 00134127 mov [eax], esi
    CallAt(c, 0x00134010, 0x0013412E);  // 00134129 call 0x00134010
    Push(c, c.esi);  // 0013412E push esi
    CallAt(c, R32(0x922540u), 0x00134135);  // 0013412F call [0x00922540]
    c.eax = R32(c.esp + 0x1Cu);  // 00134135 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 00134139 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x14u;  // 0013413D add esp, 0x14
    W32(c.eax, c.ecx);  // 00134140 mov [eax], ecx
    c.esi = Pop(c);  // 00134142 pop esi
    return Ret(c);  // 00134143 ret
}

// ScrNative_Call4AAA0Empty: script code: an empty script string and the arguments passed on to 0x14aaa0
void ScrNative_Call4AAA0Empty(X86Context& c) {
    Push(c, c.ecx);  // 001522E0 push ecx
    Push(c, c.ecx);  // 001522E1 push ecx
    c.ecx = c.esp;  // 001522E2 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 001522E4 mov [esp+0x04], esp
    Push(c, 0x0u);  // 001522E8 push 0x00
    CallAt(c, 0x0011D5D0, 0x001522EF);  // 001522EA call 0x0011D5D0
    c.eax = R32(c.esp + 0x10u);  // 001522EF mov eax, [esp+0x10]
    Push(c, c.eax);  // 001522F3 push eax
    Push(c, c.ecx);  // 001522F4 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 001522F5 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 001522F9 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 001522FB mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 001522FF mov [eax], ecx
    CallAt(c, 0x0014AAA0, 0x00152306);  // 00152301 call 0x0014AAA0
    c.esp = c.esp + 0x10u;  // 00152306 add esp, 0x10
    return Ret(c);  // 00152309 ret
}

// ScrNative_StartDelayedThread: script code: when the object is not active, its timer set to a random 500..1499 ms and the thread 0x14d0a0 started on it
void ScrNative_StartDelayedThread(X86Context& c) {
    Push(c, c.esi);  // 00152550 push esi
    c.esi = R32(c.esp + 0x8u);  // 00152551 mov esi, [esp+0x08]
    Push(c, c.esi);  // 00152555 push esi
    CallAt(c, R32(0x922B90u), 0x0015255C);  // 00152556 call [0x00922B90]
    c.ecx = R32(0x922EC0u);  // 0015255C mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x4u;  // 00152562 add esp, 0x04
    // cmp eax, ecx
    if (c.eax == c.ecx) {  // 00152567 jnz 0x00152584
        Push(c, 0x3E8u);  // 00152569 push 0x3E8
        CallAt(c, R32(0x92222Cu), 0x00152574);  // 0015256E call [0x0092222C]
        c.eax = c.eax + 0x1F4u;  // 00152574 add eax, 0x1F4
        Push(c, c.eax);  // 00152579 push eax
        Push(c, c.esi);  // 0015257A push esi
        CallAt(c, R32(0x922B94u), 0x00152581);  // 0015257B call [0x00922B94]
        c.esp = c.esp + 0xCu;  // 00152581 add esp, 0x0C
    }
    Push(c, c.ecx);  // 00152584 push ecx
    c.eax = c.esp;  // 00152585 mov eax, esp
    Push(c, 0x14D0A0u);  // 00152587 push 0x14D0A0
    Push(c, 0x0u);  // 0015258C push 0x00
    Push(c, 0x0u);  // 0015258E push 0x00
    Push(c, 0x0u);  // 00152590 push 0x00
    Push(c, 0x0u);  // 00152592 push 0x00
    W32(c.eax, c.esi);  // 00152594 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0015259B);  // 00152596 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0015259B add esp, 0x18
    c.esi = Pop(c);  // 0015259E pop esi
    return Ret(c);  // 0015259F ret
}

// ScrNative_Call653B0: script code: the arguments (a vector among them) and the undefined value passed on to 0x1653b0
void ScrNative_Call653B0(X86Context& c) {
    c.eax = R32(0x922EB4u);  // 001665C0 mov eax, [0x00922EB4]
    c.ecx = R32(c.esp + 0x2Cu);  // 001665C5 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x28u);  // 001665C9 mov edx, [esp+0x28]
    Push(c, c.eax);  // 001665CD push eax
    c.eax = R32(c.esp + 0x28u);  // 001665CE mov eax, [esp+0x28]
    Push(c, c.ecx);  // 001665D2 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 001665D3 mov ecx, [esp+0x28]
    Push(c, c.edx);  // 001665D7 push edx
    c.edx = R32(c.esp + 0x28u);  // 001665D8 mov edx, [esp+0x28]
    Push(c, c.eax);  // 001665DC push eax
    c.eax = R32(c.esp + 0x28u);  // 001665DD mov eax, [esp+0x28]
    Push(c, c.ecx);  // 001665E1 push ecx
    Push(c, c.edx);  // 001665E2 push edx
    c.edx = R32(c.esp + 0x24u);  // 001665E3 mov edx, [esp+0x24]
    Push(c, c.eax);  // 001665E7 push eax
    c.eax = R32(c.esp + 0x2Cu);  // 001665E8 mov eax, [esp+0x2C]
    c.esp = c.esp - 0xCu;  // 001665EC sub esp, 0x0C
    c.ecx = c.esp;  // 001665EF mov ecx, esp
    W32(c.ecx, c.edx);  // 001665F1 mov [ecx], edx
    c.edx = R32(c.esp + 0x3Cu);  // 001665F3 mov edx, [esp+0x3C]
    W32(c.ecx + 0x4u, c.eax);  // 001665F7 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x30u);  // 001665FA mov eax, [esp+0x30]
    Push(c, c.eax);  // 001665FE push eax
    Push(c, c.ecx);  // 001665FF push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00166600 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x34u);  // 00166603 mov ecx, [esp+0x34]
    c.eax = c.esp;  // 00166607 mov eax, esp
    W32(c.eax, c.ecx);  // 00166609 mov [eax], ecx
    CallAt(c, 0x001653B0, 0x00166610);  // 0016660B call 0x001653B0
    c.esp = c.esp + 0x30u;  // 00166610 add esp, 0x30
    return Ret(c);  // 00166613 ret
}

// ScrThunk_Call3: script code: the callback at +4 called with the three words at +8, +0xc/+0x10 and +0x14/+0x18
void ScrThunk_Call3(X86Context& c) {
    c.eax = R32(c.ecx + 0x18u);  // 0017A370 mov eax, [ecx+0x18]
    c.edx = R32(c.ecx + 0x14u);  // 0017A373 mov edx, [ecx+0x14]
    Push(c, c.eax);  // 0017A376 push eax
    Push(c, c.ecx);  // 0017A377 push ecx
    c.eax = c.esp;  // 0017A378 mov eax, esp
    W32(c.eax, c.edx);  // 0017A37A mov [eax], edx
    c.eax = R32(c.ecx + 0x10u);  // 0017A37C mov eax, [ecx+0x10]
    c.edx = R32(c.ecx + 0xCu);  // 0017A37F mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0017A382 push eax
    Push(c, c.ecx);  // 0017A383 push ecx
    c.eax = c.esp;  // 0017A384 mov eax, esp
    W32(c.eax, c.edx);  // 0017A386 mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 0017A388 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0017A38B push ecx
    c.eax = c.esp;  // 0017A38C mov eax, esp
    W32(c.eax, c.edx);  // 0017A38E mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0017A393);  // 0017A390 call [ecx+0x04]
    c.esp = c.esp + 0x14u;  // 0017A393 add esp, 0x14
    return Ret(c);  // 0017A396 ret
}

// ScrThunk_Call9: script code: the callback at +4 called with the nine words at +8..+0x28
void ScrThunk_Call9(X86Context& c) {
    c.eax = R32(c.ecx + 0x28u);  // 0017A620 mov eax, [ecx+0x28]
    c.edx = R32(c.ecx + 0x24u);  // 0017A623 mov edx, [ecx+0x24]
    Push(c, c.eax);  // 0017A626 push eax
    c.eax = R32(c.ecx + 0x20u);  // 0017A627 mov eax, [ecx+0x20]
    Push(c, c.edx);  // 0017A62A push edx
    c.edx = R32(c.ecx + 0x1Cu);  // 0017A62B mov edx, [ecx+0x1C]
    Push(c, c.eax);  // 0017A62E push eax
    c.eax = R32(c.ecx + 0x18u);  // 0017A62F mov eax, [ecx+0x18]
    Push(c, c.edx);  // 0017A632 push edx
    c.edx = R32(c.ecx + 0x14u);  // 0017A633 mov edx, [ecx+0x14]
    Push(c, c.eax);  // 0017A636 push eax
    c.eax = R32(c.ecx + 0x10u);  // 0017A637 mov eax, [ecx+0x10]
    Push(c, c.edx);  // 0017A63A push edx
    c.edx = R32(c.ecx + 0xCu);  // 0017A63B mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0017A63E push eax
    Push(c, c.edx);  // 0017A63F push edx
    c.edx = R32(c.ecx + 0x8u);  // 0017A640 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0017A643 push ecx
    c.eax = c.esp;  // 0017A644 mov eax, esp
    W32(c.eax, c.edx);  // 0017A646 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0017A64B);  // 0017A648 call [ecx+0x04]
    c.esp = c.esp + 0x24u;  // 0017A64B add esp, 0x24
    return Ret(c);  // 0017A64E ret
}

// ScrThunk_CallStringVec: script code: the callback at +4 called with the word at +8, a copy of the string at +0xc and the vector at +0x10
void ScrThunk_CallStringVec(X86Context& c) {
    Push(c, c.ecx);  // 0017A6D0 push ecx
    Push(c, c.esi);  // 0017A6D1 push esi
    c.esi = c.ecx;  // 0017A6D2 mov esi, ecx
    c.esp = c.esp - 0xCu;  // 0017A6D4 sub esp, 0x0C
    c.eax = c.esi + 0x10u;  // 0017A6D7 lea eax, [esi+0x10]
    c.edx = R32(c.eax);  // 0017A6DA mov edx, [eax]
    c.ecx = c.esp;  // 0017A6DC mov ecx, esp
    W32(c.ecx, c.edx);  // 0017A6DE mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0017A6E0 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0017A6E3 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0017A6E6 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 0017A6E9 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 0017A6EA mov [ecx+0x08], eax
    c.edx = c.esi + 0xCu;  // 0017A6ED lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 0017A6F0 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0017A6F2 mov [esp+0x14], esp
    Push(c, c.edx);  // 0017A6F6 push edx
    CallAt(c, 0x0011D5E0, 0x0017A6FC);  // 0017A6F7 call 0x0011D5E0
    Push(c, c.ecx);  // 0017A6FC push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0017A6FD mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0017A700 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0017A702 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0017A706 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0017A70B);  // 0017A708 call [esi+0x04]
    c.esp = c.esp + 0x14u;  // 0017A70B add esp, 0x14
    c.esi = Pop(c);  // 0017A70E pop esi
    c.ecx = Pop(c);  // 0017A70F pop ecx
    return Ret(c);  // 0017A710 ret
}

// ScrThunk_Call7: script code: the callback at +4 called with the seven words at +8..+0x20
void ScrThunk_Call7(X86Context& c) {
    c.eax = R32(c.ecx + 0x20u);  // 0017A840 mov eax, [ecx+0x20]
    c.edx = R32(c.ecx + 0x1Cu);  // 0017A843 mov edx, [ecx+0x1C]
    Push(c, c.eax);  // 0017A846 push eax
    c.eax = R32(c.ecx + 0x18u);  // 0017A847 mov eax, [ecx+0x18]
    Push(c, c.edx);  // 0017A84A push edx
    c.edx = R32(c.ecx + 0x14u);  // 0017A84B mov edx, [ecx+0x14]
    Push(c, c.eax);  // 0017A84E push eax
    c.eax = R32(c.ecx + 0x10u);  // 0017A84F mov eax, [ecx+0x10]
    Push(c, c.edx);  // 0017A852 push edx
    c.edx = R32(c.ecx + 0xCu);  // 0017A853 mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0017A856 push eax
    Push(c, c.ecx);  // 0017A857 push ecx
    c.eax = c.esp;  // 0017A858 mov eax, esp
    W32(c.eax, c.edx);  // 0017A85A mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 0017A85C mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0017A85F push ecx
    c.eax = c.esp;  // 0017A860 mov eax, esp
    W32(c.eax, c.edx);  // 0017A862 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0017A867);  // 0017A864 call [ecx+0x04]
    c.esp = c.esp + 0x1Cu;  // 0017A867 add esp, 0x1C
    return Ret(c);  // 0017A86A ret
}

// ScrThread_Start5: script code: a thread object (vtable 0x824428) holding five argument words made and started (0x92216c)
void ScrThread_Start5(X86Context& c) {
    Push(c, 0x1Cu);  // 0017ADA0 push 0x1C
    CallAt(c, R32(0x922928u), 0x0017ADA8);  // 0017ADA2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017ADA8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0017ADAC add esp, 0x04
    // test eax, eax
    if (c.eax != 0) {  // 0017ADB1 jz 0x0017ADE9
        c.edx = R32(c.esp + 0x14u);  // 0017ADB3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0017ADB7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0017ADBA mov edx, [esp+0x1C]
        W32(c.eax, 0x824428u);  // 0017ADBE mov dword ptr [eax], 0x824428
        W32(c.eax + 0x8u, c.ecx);  // 0017ADC4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0017ADC7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0017ADC9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0017ADCC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0017ADD0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0017ADD2 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 0017ADD5 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 0017ADD9 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 0017ADDB mov [eax+0x14], edx
        c.edx = R32(c.esp + 0x28u);  // 0017ADDE mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 0017ADE2 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 0017ADE4 mov [eax+0x18], edx
    } else {
        c.eax = 0u;  // 0017ADE9 xor eax, eax
    }
    c.edx = R32(c.esp + 0x4u);  // 0017ADEB mov edx, [esp+0x04]
    Push(c, c.edx);  // 0017ADEF push edx
    c.edx = R32(c.esp + 0xCu);  // 0017ADF0 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0017ADF4 push eax
    c.eax = R32(c.esp + 0x18u);  // 0017ADF5 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0017ADF9 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0017ADFA mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0017ADFE push eax
    Push(c, c.ecx);  // 0017ADFF push ecx
    Push(c, c.edx);  // 0017AE00 push edx
    CallAt(c, R32(0x92216Cu), 0x0017AE07);  // 0017AE01 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0017AE07 add esp, 0x18
    return Ret(c);  // 0017AE0A ret
}

// ScrThread_Start9: script code: a thread object (vtable 0x824470) holding nine argument words made and started
void ScrThread_Start9(X86Context& c) {
    Push(c, 0x2Cu);  // 0017B0C0 push 0x2C
    CallAt(c, R32(0x922928u), 0x0017B0C8);  // 0017B0C2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017B0C8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0017B0CC add esp, 0x04
    // test eax, eax
    if (c.eax != 0) {  // 0017B0D1 jz 0x0017B12D
        c.edx = R32(c.esp + 0x14u);  // 0017B0D3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0017B0D7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0017B0DA mov edx, [esp+0x1C]
        W32(c.eax, 0x824470u);  // 0017B0DE mov dword ptr [eax], 0x824470
        W32(c.eax + 0x8u, c.ecx);  // 0017B0E4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0017B0E7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0017B0E9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0017B0EC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0017B0F0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0017B0F2 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 0017B0F5 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 0017B0F9 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 0017B0FB mov [eax+0x14], edx
        c.edx = R32(c.esp + 0x28u);  // 0017B0FE mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 0017B102 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 0017B104 mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 0017B107 mov edx, [esp+0x2C]
        c.edx = R32(c.edx);  // 0017B10B mov edx, [edx]
        W32(c.eax + 0x1Cu, c.edx);  // 0017B10D mov [eax+0x1C], edx
        c.edx = R32(c.esp + 0x30u);  // 0017B110 mov edx, [esp+0x30]
        c.edx = R32(c.edx);  // 0017B114 mov edx, [edx]
        W32(c.eax + 0x20u, c.edx);  // 0017B116 mov [eax+0x20], edx
        c.edx = R32(c.esp + 0x34u);  // 0017B119 mov edx, [esp+0x34]
        c.edx = R32(c.edx);  // 0017B11D mov edx, [edx]
        W32(c.eax + 0x24u, c.edx);  // 0017B11F mov [eax+0x24], edx
        c.edx = R32(c.esp + 0x38u);  // 0017B122 mov edx, [esp+0x38]
        c.edx = R32(c.edx);  // 0017B126 mov edx, [edx]
        W32(c.eax + 0x28u, c.edx);  // 0017B128 mov [eax+0x28], edx
    } else {
        c.eax = 0u;  // 0017B12D xor eax, eax
    }
    c.edx = R32(c.esp + 0x4u);  // 0017B12F mov edx, [esp+0x04]
    Push(c, c.edx);  // 0017B133 push edx
    c.edx = R32(c.esp + 0xCu);  // 0017B134 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0017B138 push eax
    c.eax = R32(c.esp + 0x18u);  // 0017B139 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0017B13D push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0017B13E mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0017B142 push eax
    Push(c, c.ecx);  // 0017B143 push ecx
    Push(c, c.edx);  // 0017B144 push edx
    CallAt(c, R32(0x92216Cu), 0x0017B14B);  // 0017B145 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0017B14B add esp, 0x18
    return Ret(c);  // 0017B14E ret
}

// ScrThread_Start6: script code: a thread object (vtable 0x8244a0) holding six argument words made and started
void ScrThread_Start6(X86Context& c) {
    Push(c, 0x20u);  // 0017B270 push 0x20
    CallAt(c, R32(0x922928u), 0x0017B278);  // 0017B272 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017B278 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0017B27C add esp, 0x04
    // test eax, eax
    if (c.eax != 0) {  // 0017B281 jz 0x0017B2C2
        c.edx = R32(c.esp + 0x14u);  // 0017B283 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0017B287 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0017B28A mov edx, [esp+0x1C]
        W32(c.eax, 0x8244A0u);  // 0017B28E mov dword ptr [eax], 0x8244A0
        W32(c.eax + 0x8u, c.ecx);  // 0017B294 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0017B297 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0017B299 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0017B29C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0017B2A0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0017B2A2 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 0017B2A5 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 0017B2A9 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 0017B2AB mov [eax+0x14], edx
        c.edx = R32(c.esp + 0x28u);  // 0017B2AE mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 0017B2B2 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 0017B2B4 mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 0017B2B7 mov edx, [esp+0x2C]
        c.edx = R32(c.edx);  // 0017B2BB mov edx, [edx]
        W32(c.eax + 0x1Cu, c.edx);  // 0017B2BD mov [eax+0x1C], edx
    } else {
        c.eax = 0u;  // 0017B2C2 xor eax, eax
    }
    c.edx = R32(c.esp + 0x4u);  // 0017B2C4 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0017B2C8 push edx
    c.edx = R32(c.esp + 0xCu);  // 0017B2C9 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0017B2CD push eax
    c.eax = R32(c.esp + 0x18u);  // 0017B2CE mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0017B2D2 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0017B2D3 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0017B2D7 push eax
    Push(c, c.ecx);  // 0017B2D8 push ecx
    Push(c, c.edx);  // 0017B2D9 push edx
    CallAt(c, R32(0x92216Cu), 0x0017B2E0);  // 0017B2DA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0017B2E0 add esp, 0x18
    return Ret(c);  // 0017B2E3 ret
}

// ScrThread_Start7: script code: a thread object (vtable 0x8244ac) holding seven argument words made and started
void ScrThread_Start7(X86Context& c) {
    Push(c, 0x24u);  // 0017B2F0 push 0x24
    CallAt(c, R32(0x922928u), 0x0017B2F8);  // 0017B2F2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017B2F8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0017B2FC add esp, 0x04
    // test eax, eax
    if (c.eax != 0) {  // 0017B301 jz 0x0017B34B
        c.edx = R32(c.esp + 0x14u);  // 0017B303 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0017B307 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0017B30A mov edx, [esp+0x1C]
        W32(c.eax, 0x8244ACu);  // 0017B30E mov dword ptr [eax], 0x8244AC
        W32(c.eax + 0x8u, c.ecx);  // 0017B314 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0017B317 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0017B319 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0017B31C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0017B320 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0017B322 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 0017B325 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 0017B329 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 0017B32B mov [eax+0x14], edx
        c.edx = R32(c.esp + 0x28u);  // 0017B32E mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 0017B332 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 0017B334 mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 0017B337 mov edx, [esp+0x2C]
        c.edx = R32(c.edx);  // 0017B33B mov edx, [edx]
        W32(c.eax + 0x1Cu, c.edx);  // 0017B33D mov [eax+0x1C], edx
        c.edx = R32(c.esp + 0x30u);  // 0017B340 mov edx, [esp+0x30]
        c.edx = R32(c.edx);  // 0017B344 mov edx, [edx]
        W32(c.eax + 0x20u, c.edx);  // 0017B346 mov [eax+0x20], edx
    } else {
        c.eax = 0u;  // 0017B34B xor eax, eax
    }
    c.edx = R32(c.esp + 0x4u);  // 0017B34D mov edx, [esp+0x04]
    Push(c, c.edx);  // 0017B351 push edx
    c.edx = R32(c.esp + 0xCu);  // 0017B352 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0017B356 push eax
    c.eax = R32(c.esp + 0x18u);  // 0017B357 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0017B35B push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0017B35C mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0017B360 push eax
    Push(c, c.ecx);  // 0017B361 push ecx
    Push(c, c.edx);  // 0017B362 push edx
    CallAt(c, R32(0x92216Cu), 0x0017B369);  // 0017B363 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0017B369 add esp, 0x18
    return Ret(c);  // 0017B36C ret
}

// ScrThread_DeletingDtor: script code: a thread object destroyed (0x17b780) and freed (0x92292c) when bit 0 of the argument is set (ret 4)
void ScrThread_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0017B760 push esi
    c.esi = c.ecx;  // 0017B761 mov esi, ecx
    CallAt(c, 0x0017B780, 0x0017B768);  // 0017B763 call 0x0017B780
    // test byte ptr [esp+0x08], 0x01
    if (int8_t((uint32_t(R8(c.esp + 0x8u)) & 0x1u)) != 0) {  // 0017B76D jz 0x0017B779
        Push(c, c.esi);  // 0017B76F push esi
        CallAt(c, R32(0x92292Cu), 0x0017B776);  // 0017B770 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0017B776 add esp, 0x04
    }
    c.eax = c.esi;  // 0017B779 mov eax, esi
    c.esi = Pop(c);  // 0017B77B pop esi
    return Ret(c, 0x4);  // 0017B77C ret 0x04
}

// PtrVector_Reserve: a vector of words made empty and given room for N words (0x2fb3d0); false for N 0 (ret 4)
void PtrVector_Reserve(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    c.eax = R32(c.esp + 0x4u);  // 0017DD80 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0017DD84 push esi
    c.esi = c.ecx;  // 0017DD85 mov esi, ecx
    c.ecx = 0u;  // 0017DD87 xor ecx, ecx
    flags_a = c.eax; flags_b = c.ecx;  // 0017DD89 cmp eax, ecx
    W32(c.esi + 0x4u, c.ecx);  // 0017DD8B mov [esi+0x04], ecx
    W32(c.esi + 0x8u, c.ecx);  // 0017DD8E mov [esi+0x08], ecx
    W32(c.esi + 0xCu, c.ecx);  // 0017DD91 mov [esi+0x0C], ecx
    if (flags_a == flags_b) {  // 0017DD94 jnz 0x0017DD9C
        SetLow8(c.eax, (0u));  // 0017DD96 xor al, al
        c.esi = Pop(c);  // 0017DD98 pop esi
        return Ret(c, 0x4);  // 0017DD99 ret 0x04
    }
    // cmp eax, 0x3FFFFFFF
    if (c.eax > 0x3FFFFFFFu) {  // 0017DDA1 jbe 0x0017DDAA
        c.ecx = c.esi;  // 0017DDA3 mov ecx, esi
        CallAt(c, 0x0017CE30, 0x0017DDAA);  // 0017DDA5 call 0x0017CE30
    }
    Push(c, c.edi);  // 0017DDAA push edi
    c.edi = c.eax * 4;  // 0017DDAB lea edi, [eax*4]
    Push(c, 0x4u);  // 0017DDB2 push 0x04
    Push(c, c.edi);  // 0017DDB4 push edi
    CallAt(c, 0x002FB3D0, 0x0017DDBA);  // 0017DDB5 call 0x002FB3D0
    c.edi = c.edi + c.eax;  // 0017DDBA add edi, eax
    c.esp = c.esp + 0x8u;  // 0017DDBC add esp, 0x08
    W32(c.esi + 0xCu, c.edi);  // 0017DDBF mov [esi+0x0C], edi
    W32(c.esi + 0x4u, c.eax);  // 0017DDC2 mov [esi+0x04], eax
    W32(c.esi + 0x8u, c.eax);  // 0017DDC5 mov [esi+0x08], eax
    c.edi = Pop(c);  // 0017DDC8 pop edi
    SetLow8(c.eax, 0x1u);  // 0017DDC9 mov al, 0x01
    c.esi = Pop(c);  // 0017DDCB pop esi
    return Ret(c, 0x4);  // 0017DDCC ret 0x04
}

// PtrVector_Resize: a vector of words resized to N: grown with the fill value (0x17d970) or cut down (ret 8)
void PtrVector_Resize(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    c.edx = R32(c.ecx + 0x4u);  // 0017DDD0 mov edx, [ecx+0x04]
    // test edx, edx
    if (c.edx == 0) {  // 0017DDD5 jnz 0x0017DDDB
        c.eax = 0u;  // 0017DDD7 xor eax, eax
    } else {
        c.eax = R32(c.ecx + 0x8u);  // 0017DDDB mov eax, [ecx+0x08]
        flags_a = c.eax; c.eax = c.eax - c.edx;  // 0017DDDE sub eax, edx
        c.eax = uint32_t(int32_t(c.eax) >> 0x2u);  // 0017DDE0 sar eax, 0x02
    }
    Push(c, c.esi);  // 0017DDE3 push esi
    c.esi = R32(c.esp + 0x8u);  // 0017DDE4 mov esi, [esp+0x08]
    flags_a = c.eax; flags_b = c.esi;  // 0017DDE8 cmp eax, esi
    Push(c, c.edi);  // 0017DDEA push edi
    if (flags_a < flags_b) {  // 0017DDEB jnb 0x0017DE13
        // test edx, edx
        if (c.edx == 0) {  // 0017DDEF jnz 0x0017DDF5
            c.eax = 0u;  // 0017DDF1 xor eax, eax
        } else {
            c.eax = R32(c.ecx + 0x8u);  // 0017DDF5 mov eax, [ecx+0x08]
            flags_a = c.eax; c.eax = c.eax - c.edx;  // 0017DDF8 sub eax, edx
            c.eax = uint32_t(int32_t(c.eax) >> 0x2u);  // 0017DDFA sar eax, 0x02
        }
        c.edx = R32(c.ecx + 0x8u);  // 0017DDFD mov edx, [ecx+0x08]
        c.edi = c.esp + 0x10u;  // 0017DE00 lea edi, [esp+0x10]
        Push(c, c.edi);  // 0017DE04 push edi
        flags_a = c.esi; c.esi = c.esi - c.eax;  // 0017DE05 sub esi, eax
        Push(c, c.esi);  // 0017DE07 push esi
        Push(c, c.edx);  // 0017DE08 push edx
        CallAt(c, 0x0017D970, 0x0017DE0E);  // 0017DE09 call 0x0017D970
        c.edi = Pop(c);  // 0017DE0E pop edi
        c.esi = Pop(c);  // 0017DE0F pop esi
        return Ret(c, 0x8);  // 0017DE10 ret 0x08
    }
    // test edx, edx
    if (c.edx != 0) {  // 0017DE15 jz 0x0017DE34
        c.edi = R32(c.ecx + 0x8u);  // 0017DE17 mov edi, [ecx+0x08]
        c.eax = c.edi;  // 0017DE1A mov eax, edi
        flags_a = c.eax; c.eax = c.eax - c.edx;  // 0017DE1C sub eax, edx
        c.eax = uint32_t(int32_t(c.eax) >> 0x2u);  // 0017DE1E sar eax, 0x02
        // cmp esi, eax
        if (c.esi >= c.eax) {  // 0017DE23 jnb 0x0017DE34
            c.edi = Pop(c);  // 0017DE34 pop edi
            c.esi = Pop(c);  // 0017DE35 pop esi
            return Ret(c, 0x8);  // 0017DE36 ret 0x08
        }
        c.eax = c.edx + c.esi * 4;  // 0017DE25 lea eax, [edx+esi*4]
        Push(c, c.edi);  // 0017DE28 push edi
        Push(c, c.eax);  // 0017DE29 push eax
        c.eax = c.esp + 0x14u;  // 0017DE2A lea eax, [esp+0x14]
        Push(c, c.eax);  // 0017DE2E push eax
        CallAt(c, 0x0017CD50, 0x0017DE34);  // 0017DE2F call 0x0017CD50
    }
    c.edi = Pop(c);  // 0017DE34 pop edi
    c.esi = Pop(c);  // 0017DE35 pop esi
    return Ret(c, 0x8);  // 0017DE36 ret 0x08
}

// PtrVector_Resize2: the same for another vector type (grown with 0x17de40) (ret 8)
void PtrVector_Resize2(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    c.edx = R32(c.ecx + 0x4u);  // 0017E370 mov edx, [ecx+0x04]
    // test edx, edx
    if (c.edx == 0) {  // 0017E375 jnz 0x0017E37B
        c.eax = 0u;  // 0017E377 xor eax, eax
    } else {
        c.eax = R32(c.ecx + 0x8u);  // 0017E37B mov eax, [ecx+0x08]
        flags_a = c.eax; c.eax = c.eax - c.edx;  // 0017E37E sub eax, edx
        c.eax = uint32_t(int32_t(c.eax) >> 0x2u);  // 0017E380 sar eax, 0x02
    }
    Push(c, c.esi);  // 0017E383 push esi
    c.esi = R32(c.esp + 0x8u);  // 0017E384 mov esi, [esp+0x08]
    flags_a = c.eax; flags_b = c.esi;  // 0017E388 cmp eax, esi
    Push(c, c.edi);  // 0017E38A push edi
    if (flags_a < flags_b) {  // 0017E38B jnb 0x0017E3B3
        // test edx, edx
        if (c.edx == 0) {  // 0017E38F jnz 0x0017E395
            c.eax = 0u;  // 0017E391 xor eax, eax
        } else {
            c.eax = R32(c.ecx + 0x8u);  // 0017E395 mov eax, [ecx+0x08]
            flags_a = c.eax; c.eax = c.eax - c.edx;  // 0017E398 sub eax, edx
            c.eax = uint32_t(int32_t(c.eax) >> 0x2u);  // 0017E39A sar eax, 0x02
        }
        c.edx = R32(c.ecx + 0x8u);  // 0017E39D mov edx, [ecx+0x08]
        c.edi = c.esp + 0x10u;  // 0017E3A0 lea edi, [esp+0x10]
        Push(c, c.edi);  // 0017E3A4 push edi
        flags_a = c.esi; c.esi = c.esi - c.eax;  // 0017E3A5 sub esi, eax
        Push(c, c.esi);  // 0017E3A7 push esi
        Push(c, c.edx);  // 0017E3A8 push edx
        CallAt(c, 0x0017DE40, 0x0017E3AE);  // 0017E3A9 call 0x0017DE40
        c.edi = Pop(c);  // 0017E3AE pop edi
        c.esi = Pop(c);  // 0017E3AF pop esi
        return Ret(c, 0x8);  // 0017E3B0 ret 0x08
    }
    // test edx, edx
    if (c.edx != 0) {  // 0017E3B5 jz 0x0017E3D4
        c.edi = R32(c.ecx + 0x8u);  // 0017E3B7 mov edi, [ecx+0x08]
        c.eax = c.edi;  // 0017E3BA mov eax, edi
        flags_a = c.eax; c.eax = c.eax - c.edx;  // 0017E3BC sub eax, edx
        c.eax = uint32_t(int32_t(c.eax) >> 0x2u);  // 0017E3BE sar eax, 0x02
        // cmp esi, eax
        if (c.esi >= c.eax) {  // 0017E3C3 jnb 0x0017E3D4
            c.edi = Pop(c);  // 0017E3D4 pop edi
            c.esi = Pop(c);  // 0017E3D5 pop esi
            return Ret(c, 0x8);  // 0017E3D6 ret 0x08
        }
        c.eax = c.edx + c.esi * 4;  // 0017E3C5 lea eax, [edx+esi*4]
        Push(c, c.edi);  // 0017E3C8 push edi
        Push(c, c.eax);  // 0017E3C9 push eax
        c.eax = c.esp + 0x14u;  // 0017E3CA lea eax, [esp+0x14]
        Push(c, c.eax);  // 0017E3CE push eax
        CallAt(c, 0x0017CD50, 0x0017E3D4);  // 0017E3CF call 0x0017CD50
    }
    c.edi = Pop(c);  // 0017E3D4 pop edi
    c.esi = Pop(c);  // 0017E3D5 pop esi
    return Ret(c, 0x8);  // 0017E3D6 ret 0x08
}

// ScrNative_CallImport225E0: script code: the arguments passed on to the script import at 0x9225e0
void ScrNative_CallImport225E0(X86Context& c) {
    c.eax = R32(c.esp + 0x18u);  // 00181530 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x14u);  // 00181534 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 00181538 mov edx, [esp+0x10]
    Push(c, 0x0u);  // 0018153C push 0x00
    Push(c, c.eax);  // 0018153E push eax
    c.eax = R32(c.esp + 0x14u);  // 0018153F mov eax, [esp+0x14]
    Push(c, c.ecx);  // 00181543 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 00181544 mov ecx, [esp+0x14]
    Push(c, c.edx);  // 00181548 push edx
    c.edx = R32(c.ecx);  // 00181549 mov edx, [ecx]
    Push(c, c.eax);  // 0018154B push eax
    c.eax = R32(c.esp + 0x18u);  // 0018154C mov eax, [esp+0x18]
    c.ecx = R32(c.eax);  // 00181550 mov ecx, [eax]
    Push(c, c.edx);  // 00181552 push edx
    Push(c, c.ecx);  // 00181553 push ecx
    CallAt(c, R32(0x9225E0u), 0x0018155A);  // 00181554 call [0x009225E0]
    c.esp = c.esp + 0x1Cu;  // 0018155A add esp, 0x1C
    return Ret(c);  // 0018155D ret
}

// ScrNative_ResetPlayerState: script code: the player object's fields reset (+0x88 to 10, the rest cleared)
void ScrNative_ResetPlayerState(X86Context& c) {
    c.eax = R32(0x922EF8u);  // 00181B10 mov eax, [0x00922EF8]
    W32(c.eax + 0x88u, 0xAu);  // 00181B15 mov dword ptr [eax+0x88], 0x0A
    c.ecx = R32(0x922EF8u);  // 00181B1F mov ecx, [0x00922EF8]
    c.eax = 0u;  // 00181B25 xor eax, eax
    W32(c.ecx + 0x200u, c.eax);  // 00181B27 mov [ecx+0x200], eax
    c.edx = R32(0x922EF8u);  // 00181B2D mov edx, [0x00922EF8]
    W32(c.edx + 0xE0u, c.eax);  // 00181B33 mov [edx+0xE0], eax
    c.ecx = R32(0x922EF8u);  // 00181B39 mov ecx, [0x00922EF8]
    W32(c.ecx + 0x198u, c.eax);  // 00181B3F mov [ecx+0x198], eax
    c.edx = R32(0x922EF8u);  // 00181B45 mov edx, [0x00922EF8]
    W32(c.edx + 0xDCu, c.eax);  // 00181B4B mov [edx+0xDC], eax
    c.ecx = R32(0x922EF8u);  // 00181B51 mov ecx, [0x00922EF8]
    W32(c.ecx + 0xF4u, c.eax);  // 00181B57 mov [ecx+0xF4], eax
    c.edx = R32(0x922EF8u);  // 00181B5D mov edx, [0x00922EF8]
    W8(c.edx + 0xF0u, uint8_t((c.eax & 0xFF)));  // 00181B63 mov [edx+0xF0], al
    return Ret(c);  // 00181B69 ret
}

// ScrNative_VecScale: a vector scaled by a float, each part one multiply, written to the first argument
void ScrNative_VecScale(X86Context& c) {
    c.eax = R32(c.esp + 0x14u);  // 00182270 mov eax, [esp+0x14]
    W32(c.esp + 0x14u, c.eax);  // 00182274 mov [esp+0x14], eax
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00182278 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x8u);  // 0018227E mulss xmm0, [esp+0x08]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00182284 movss [esp+0x08], xmm0
    c.edx = R32(c.esp + 0x8u);  // 0018228A mov edx, [esp+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0018228E mov [esp+0x14], eax
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00182292 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0xCu);  // 00182298 mulss xmm0, [esp+0x0C]
    W32(c.esp + 0x14u, c.eax);  // 0018229E mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x4u);  // 001822A2 mov eax, [esp+0x04]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 001822A6 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 001822AC movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x10u);  // 001822B2 mulss xmm0, [esp+0x10]
    c.ecx = c.eax;  // 001822B8 mov ecx, eax
    W32(c.ecx, c.edx);  // 001822BA mov [ecx], edx
    c.edx = R32(c.esp + 0xCu);  // 001822BC mov edx, [esp+0x0C]
    W32(c.ecx + 0x4u, c.edx);  // 001822C0 mov [ecx+0x04], edx
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 001822C3 movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 001822C9 mov edx, [esp+0x10]
    W32(c.ecx + 0x8u, c.edx);  // 001822CD mov [ecx+0x08], edx
    return Ret(c);  // 001822D0 ret
}

// ScrString_InitUndefined: the first argument set to the undefined string and the string argument released
void ScrString_InitUndefined(X86Context& c) {
    c.eax = R32(0x922EA8u);  // 00183710 mov eax, [0x00922EA8]
    Push(c, c.esi);  // 00183715 push esi
    c.esi = R32(c.esp + 0x8u);  // 00183716 mov esi, [esp+0x08]
    c.ecx = c.esp + 0x10u;  // 0018371A lea ecx, [esp+0x10]
    W32(c.esi, c.eax);  // 0018371E mov [esi], eax
    CallAt(c, 0x0011D640, 0x00183725);  // 00183720 call 0x0011D640
    c.eax = c.esi;  // 00183725 mov eax, esi
    c.esi = Pop(c);  // 00183727 pop esi
    return Ret(c);  // 00183728 ret
}

// ScrNative_CheckType6730AE8: script code: the object checked for the type 0x6730ae8 (0x922188)
void ScrNative_CheckType6730AE8(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001838C0 mov eax, [esp+0x04]
    Push(c, 0x6730AE8u);  // 001838C4 push 0x6730AE8
    Push(c, c.eax);  // 001838C9 push eax
    CallAt(c, R32(0x922188u), 0x001838D0);  // 001838CA call [0x00922188]
    c.esp = c.esp + 0x8u;  // 001838D0 add esp, 0x08
    return Ret(c);  // 001838D3 ret
}

// ScrValue_InitFromArg: a script value (first argument) set from the second (0x1813d0); the first returned
void ScrValue_InitFromArg(X86Context& c) {
    Push(c, c.ecx);  // 0018B650 push ecx
    Push(c, c.esi);  // 0018B651 push esi
    c.esi = R32(c.esp + 0xCu);  // 0018B652 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0018B656 push esi
    c.ecx = c.esp + 0x14u;  // 0018B657 lea ecx, [esp+0x14]
    W32(c.esp + 0x8u, 0x0u);  // 0018B65B mov dword ptr [esp+0x08], 0x00
    CallAt(c, 0x001813D0, 0x0018B668);  // 0018B663 call 0x001813D0
    c.eax = c.esi;  // 0018B668 mov eax, esi
    c.esi = Pop(c);  // 0018B66A pop esi
    c.ecx = Pop(c);  // 0018B66B pop ecx
    return Ret(c);  // 0018B66C ret
}

// ScrNative_IsInList: script code: true when the object (0x922d30) is in the player's list (+0x130, +0x138 entries of 0x18 bytes)
void ScrNative_IsInList(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    c.eax = R32(c.esp + 0x8u);  // 0018E090 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0018E094 push esi
    Push(c, c.eax);  // 0018E095 push eax
    CallAt(c, R32(0x922D30u), 0x0018E09C);  // 0018E096 call [0x00922D30]
    c.ecx = R32(0x922EB4u);  // 0018E09C mov ecx, [0x00922EB4]
    c.esp = c.esp + 0x4u;  // 0018E0A2 add esp, 0x04
    // cmp eax, ecx
    if (c.eax != c.ecx) {  // 0018E0A7 jz 0x0018E0E2
        c.edx = R32(0x922EFCu);  // 0018E0A9 mov edx, [0x00922EFC]
        c.ecx = R32(c.edx + 0x130u);  // 0018E0AF mov ecx, [edx+0x130]
        c.esi = R32(c.edx + 0x138u);  // 0018E0B5 mov esi, [edx+0x138]
        Push(c, c.edi);  // 0018E0BB push edi
        c.edi = c.ecx;  // 0018E0BC mov edi, ecx
        c.esi = c.esi + c.esi * 2;  // 0018E0BE lea esi, [esi+esi*2]
        c.esi = c.edi + c.esi * 8;  // 0018E0C1 lea esi, [edi+esi*8]
        flags_a = c.ecx; flags_b = c.esi;  // 0018E0C4 cmp ecx, esi
        c.edi = Pop(c);  // 0018E0C6 pop edi
        if (flags_a == flags_b) {  // 0018E0C7 jz 0x0018E0E2
            c.eax = R32(c.esp + 0x8u);  // 0018E0E2 mov eax, [esp+0x08]
            W8(c.eax, uint8_t(0x0u));  // 0018E0E6 mov byte ptr [eax], 0x00
            c.esi = Pop(c);  // 0018E0E9 pop esi
            return Ret(c);  // 0018E0EA ret
        }
        c.esi = R32(c.edx + 0x138u);  // 0018E0C9 mov esi, [edx+0x138]
        c.esi = c.esi + c.esi * 2;  // 0018E0CF lea esi, [esi+esi*2]
        c.edx = c.ecx;  // 0018E0D2 mov edx, ecx
        c.edx = c.edx + c.esi * 8;  // 0018E0D4 lea edx, [edx+esi*8]
        do {
            // cmp [ecx], eax
            if (R32(c.ecx) == c.eax) {  // 0018E0D9 jz 0x0018E0EB
                c.eax = R32(c.esp + 0x8u);  // 0018E0EB mov eax, [esp+0x08]
                W8(c.eax, uint8_t(0x1u));  // 0018E0EF mov byte ptr [eax], 0x01
                c.esi = Pop(c);  // 0018E0F2 pop esi
                return Ret(c);  // 0018E0F3 ret
            }
            c.ecx = c.ecx + 0x18u;  // 0018E0DB add ecx, 0x18
            // cmp ecx, edx
        } while (c.ecx != c.edx);  // 0018E0E0 jnz 0x0018E0D7
    }
    c.eax = R32(c.esp + 0x8u);  // 0018E0E2 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0018E0E6 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0018E0E9 pop esi
    return Ret(c);  // 0018E0EA ret
    c.eax = R32(c.esp + 0x8u);  // 0018E0EB mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x1u));  // 0018E0EF mov byte ptr [eax], 0x01
    c.esi = Pop(c);  // 0018E0F2 pop esi
    return Ret(c);  // 0018E0F3 ret
}

// ScrNative_FlagFromArgs: script code: the result flag set from two tests of the arguments
void ScrNative_FlagFromArgs(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0018E280 mov eax, [esp+0x08]
    // cmp eax, [esp+0x0C]
    if (c.eax != R32(c.esp + 0xCu)) {  // 0018E288 jz 0x0018E29E
        // cmp eax, [esp+0x10]
        if (c.eax == R32(c.esp + 0x10u)) {  // 0018E28E jz 0x0018E29E
            c.eax = R32(c.esp + 0x4u);  // 0018E29E mov eax, [esp+0x04]
            W8(c.eax, uint8_t(0x1u));  // 0018E2A2 mov byte ptr [eax], 0x01
            return Ret(c);  // 0018E2A5 ret
        }
        // cmp eax, [esp+0x14]
        if (c.eax == R32(c.esp + 0x14u)) {  // 0018E294 jz 0x0018E29E
            c.eax = R32(c.esp + 0x4u);  // 0018E29E mov eax, [esp+0x04]
            W8(c.eax, uint8_t(0x1u));  // 0018E2A2 mov byte ptr [eax], 0x01
            return Ret(c);  // 0018E2A5 ret
        }
        c.eax = R32(c.esp + 0x4u);  // 0018E296 mov eax, [esp+0x04]
        W8(c.eax, uint8_t(0x0u));  // 0018E29A mov byte ptr [eax], 0x00
        return Ret(c);  // 0018E29D ret
    }
    c.eax = R32(c.esp + 0x4u);  // 0018E29E mov eax, [esp+0x04]
    W8(c.eax, uint8_t(0x1u));  // 0018E2A2 mov byte ptr [eax], 0x01
    return Ret(c);  // 0018E2A5 ret
}

// ScrNative_IsNotType: script code: the result flag set false when the object is missing or of the type 0xec070be6, true otherwise
void ScrNative_IsNotType(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(c.esp + 0x8u);  // 00198BA0 mov eax, [esp+0x08]
    // test eax, eax
    if (c.eax != 0) {  // 00198BA6 jz 0x00198BD7
        // cmp eax, 0xFFFFFFFF
        if (c.eax == 0xFFFFFFFFu) {  // 00198BAB jz 0x00198BD7
            c.eax = 0u;  // 00198BD7 xor eax, eax
            flags_a = c.eax;  // 00198BD9 test eax, eax
            c.eax = R32(c.esp + 0x4u);  // 00198BDB mov eax, [esp+0x04]
            SetLow8(c.ecx, (flags_a != 0) ? 1u : 0u);  // 00198BDF setnz cl
            W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00198BE2 mov [eax], cl
            return Ret(c);  // 00198BE4 ret
        }
        Push(c, 0xEC070BE6u);  // 00198BAD push 0xEC070BE6
        Push(c, c.eax);  // 00198BB2 push eax
        CallAt(c, R32(0x922960u), 0x00198BB9);  // 00198BB3 call [0x00922960]
        c.ecx = R32(0x922EC0u);  // 00198BB9 mov ecx, [0x00922EC0]
        c.esp = c.esp + 0x8u;  // 00198BBF add esp, 0x08
        // cmp eax, ecx
        if (c.eax == c.ecx) {  // 00198BC4 jz 0x00198BD7
            c.eax = 0u;  // 00198BD7 xor eax, eax
            flags_a = c.eax;  // 00198BD9 test eax, eax
            c.eax = R32(c.esp + 0x4u);  // 00198BDB mov eax, [esp+0x04]
            SetLow8(c.ecx, (flags_a != 0) ? 1u : 0u);  // 00198BDF setnz cl
            W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00198BE2 mov [eax], cl
            return Ret(c);  // 00198BE4 ret
        }
        c.eax = 0x1u;  // 00198BC6 mov eax, 0x01
        flags_a = c.eax;  // 00198BCB test eax, eax
        c.eax = R32(c.esp + 0x4u);  // 00198BCD mov eax, [esp+0x04]
        SetLow8(c.ecx, (flags_a != 0) ? 1u : 0u);  // 00198BD1 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00198BD4 mov [eax], cl
        return Ret(c);  // 00198BD6 ret
    }
    c.eax = 0u;  // 00198BD7 xor eax, eax
    flags_a = c.eax;  // 00198BD9 test eax, eax
    c.eax = R32(c.esp + 0x4u);  // 00198BDB mov eax, [esp+0x04]
    SetLow8(c.ecx, (flags_a != 0) ? 1u : 0u);  // 00198BDF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00198BE2 mov [eax], cl
    return Ret(c);  // 00198BE4 ret
}

// ScrNative_HasFlag80044F23: script code: the result flag set from the object's flag 0x80044f23
void ScrNative_HasFlag80044F23(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(c.esp + 0x8u);  // 00198F00 mov eax, [esp+0x08]
    // cmp eax, 0xFFFFFFFF
    if (c.eax != 0xFFFFFFFFu) {  // 00198F07 jz 0x00198F35
        Push(c, 0x80044F23u);  // 00198F09 push 0x80044F23
        Push(c, c.eax);  // 00198F0E push eax
        c.eax = c.esp + 0x10u;  // 00198F0F lea eax, [esp+0x10]
        Push(c, c.eax);  // 00198F13 push eax
        CallAt(c, R32(0x922990u), 0x00198F1A);  // 00198F14 call [0x00922990]
        c.ecx = R32(c.eax);  // 00198F1A mov ecx, [eax]
        c.esp = c.esp + 0xCu;  // 00198F1C add esp, 0x0C
        // cmp ecx, 0xFFFFFFFF
        if (c.ecx == 0xFFFFFFFFu) {  // 00198F22 jz 0x00198F35
            c.eax = 0u;  // 00198F35 xor eax, eax
            flags_a = c.eax;  // 00198F37 test eax, eax
            c.eax = R32(c.esp + 0x4u);  // 00198F39 mov eax, [esp+0x04]
            SetLow8(c.ecx, (flags_a != 0) ? 1u : 0u);  // 00198F3D setnz cl
            W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00198F40 mov [eax], cl
            return Ret(c);  // 00198F42 ret
        }
        c.eax = 0x1u;  // 00198F24 mov eax, 0x01
        flags_a = c.eax;  // 00198F29 test eax, eax
        c.eax = R32(c.esp + 0x4u);  // 00198F2B mov eax, [esp+0x04]
        SetLow8(c.ecx, (flags_a != 0) ? 1u : 0u);  // 00198F2F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00198F32 mov [eax], cl
        return Ret(c);  // 00198F34 ret
    }
    c.eax = 0u;  // 00198F35 xor eax, eax
    flags_a = c.eax;  // 00198F37 test eax, eax
    c.eax = R32(c.esp + 0x4u);  // 00198F39 mov eax, [esp+0x04]
    SetLow8(c.ecx, (flags_a != 0) ? 1u : 0u);  // 00198F3D setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00198F40 mov [eax], cl
    return Ret(c);  // 00198F42 ret
}

// ScrNative_ResetCounters: script code: when the object is idle, its counter fields reset and it is put back on the list at +0x98
void ScrNative_ResetCounters(X86Context& c) {
    Push(c, c.esi);  // 0019E050 push esi
    Push(c, c.edi);  // 0019E051 push edi
    c.edi = R32(c.esp + 0xCu);  // 0019E052 mov edi, [esp+0x0C]
    Push(c, c.ecx);  // 0019E056 push ecx
    c.eax = c.esp;  // 0019E057 mov eax, esp
    W32(c.eax, c.edi);  // 0019E059 mov [eax], edi
    c.eax = c.esp + 0x10u;  // 0019E05B lea eax, [esp+0x10]
    Push(c, c.eax);  // 0019E05F push eax
    CallAt(c, 0x0018FAB0, 0x0019E065);  // 0019E060 call 0x0018FAB0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0019E065 mov al, [eax]
    c.esp = c.esp + 0x8u;  // 0019E067 add esp, 0x08
    // test al, al
    if (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) == 0) {  // 0019E06C jnz 0x0019E11C
        Push(c, c.edi);  // 0019E072 push edi
        CallAt(c, 0x0011DB20, 0x0019E078);  // 0019E073 call 0x0011DB20
        c.esi = c.eax;  // 0019E078 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0019E07A add esp, 0x04
        // test esi, esi
        if (c.esi == 0) {  // 0019E07F jnz 0x0019E086
            c.esi = 0x922E94u;  // 0019E081 mov esi, 0x922E94
        }
        Push(c, 0x3375C37u);  // 0019E086 push 0x3375C37
        c.ecx = c.esi;  // 0019E08B mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0019E092);  // 0019E08D call 0x0011DB70
        // test eax, eax
        if (c.eax == 0) {  // 0019E094 jnz 0x0019E0A8
            c.eax = R32(0x922EC0u);  // 0019E096 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0019E09B push eax
            Push(c, 0x3375C37u);  // 0019E09C push 0x3375C37
            c.ecx = c.esi;  // 0019E0A1 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0019E0A8);  // 0019E0A3 call 0x0011EA10
        }
        W32(c.eax, 0x0u);  // 0019E0A8 mov dword ptr [eax], 0x00
        c.ecx = R32(0x922EFCu);  // 0019E0AE mov ecx, [0x00922EFC]
        c.ecx = c.ecx + 0x98u;  // 0019E0B4 add ecx, 0x98
        Push(c, c.ecx);  // 0019E0BA push ecx
        Push(c, c.edi);  // 0019E0BB push edi
        CallAt(c, 0x0011DB20, 0x0019E0C1);  // 0019E0BC call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019E0C1 add esp, 0x04
        // test eax, eax
        if (c.eax == 0) {  // 0019E0C6 jnz 0x0019E0CD
            c.eax = 0x922E94u;  // 0019E0C8 mov eax, 0x922E94
        }
        Push(c, 0xF8CB7452u);  // 0019E0CD push 0xF8CB7452
        c.ecx = c.eax;  // 0019E0D2 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x0019E0D9);  // 0019E0D4 call 0x00458DA0
        c.ecx = c.eax;  // 0019E0D9 mov ecx, eax
        CallAt(c, 0x0011D600, 0x0019E0E0);  // 0019E0DB call 0x0011D600
        Push(c, c.edi);  // 0019E0E0 push edi
        CallAt(c, 0x0011DB20, 0x0019E0E6);  // 0019E0E1 call 0x0011DB20
        c.esi = c.eax;  // 0019E0E6 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0019E0E8 add esp, 0x04
        // test esi, esi
        if (c.esi == 0) {  // 0019E0ED jnz 0x0019E0F4
            c.esi = 0x922E94u;  // 0019E0EF mov esi, 0x922E94
        }
        Push(c, 0x257ACBA4u);  // 0019E0F4 push 0x257ACBA4
        c.ecx = c.esi;  // 0019E0F9 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0019E100);  // 0019E0FB call 0x0011DB70
        // test eax, eax
        if (c.eax == 0) {  // 0019E102 jnz 0x0019E116
            c.eax = R32(0x922EC0u);  // 0019E104 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0019E109 push eax
            Push(c, 0x257ACBA4u);  // 0019E10A push 0x257ACBA4
            c.ecx = c.esi;  // 0019E10F mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0019E116);  // 0019E111 call 0x0011EA10
        }
        W32(c.eax, 0x0u);  // 0019E116 mov dword ptr [eax], 0x00
    }
    c.edi = Pop(c);  // 0019E11C pop edi
    c.esi = Pop(c);  // 0019E11D pop esi
    return Ret(c);  // 0019E11E ret
}

// ScrNative_TestField2861269A: script code: the result flag set from the field 0x2861269a of the object, when 0x195230 allows it
void ScrNative_TestField2861269A(X86Context& c) {
    uint32_t flags_a = 0;
    Push(c, c.esi);  // 001A1600 push esi
    c.esi = R32(c.esp + 0xCu);  // 001A1601 mov esi, [esp+0x0C]
    Push(c, c.ecx);  // 001A1605 push ecx
    c.eax = c.esp;  // 001A1606 mov eax, esp
    W32(c.eax, c.esi);  // 001A1608 mov [eax], esi
    c.eax = c.esp + 0x10u;  // 001A160A lea eax, [esp+0x10]
    Push(c, c.eax);  // 001A160E push eax
    CallAt(c, 0x00195230, 0x001A1614);  // 001A160F call 0x00195230
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001A1614 mov cl, [eax]
    c.esp = c.esp + 0x8u;  // 001A1616 add esp, 0x08
    // test cl, cl
    if (int8_t(((c.ecx & 0xFF) & (c.ecx & 0xFF))) != 0) {  // 001A161B jz 0x001A1667
        Push(c, c.esi);  // 001A161D push esi
        CallAt(c, 0x0011DB20, 0x001A1623);  // 001A161E call 0x0011DB20
        c.esi = c.eax;  // 001A1623 mov esi, eax
        c.esp = c.esp + 0x4u;  // 001A1625 add esp, 0x04
        // test esi, esi
        if (c.esi == 0) {  // 001A162A jnz 0x001A1631
            c.esi = 0x922E94u;  // 001A162C mov esi, 0x922E94
        }
        Push(c, 0x2861269Au);  // 001A1631 push 0x2861269A
        c.ecx = c.esi;  // 001A1636 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001A163D);  // 001A1638 call 0x0011DB70
        // test eax, eax
        if (c.eax == 0) {  // 001A163F jnz 0x001A1653
            c.eax = R32(0x922EC0u);  // 001A1641 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001A1646 push eax
            Push(c, 0x2861269Au);  // 001A1647 push 0x2861269A
            c.ecx = c.esi;  // 001A164C mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001A1653);  // 001A164E call 0x0011EA10
        }
        // cmp dword ptr [eax], 0x00
        if (R32(c.eax) != 0x0u) {  // 001A1656 jnz 0x001A1667
            c.eax = 0x1u;  // 001A1667 mov eax, 0x01
            flags_a = c.eax;  // 001A166C test eax, eax
            c.eax = R32(c.esp + 0x8u);  // 001A166E mov eax, [esp+0x08]
            SetLow8(c.ecx, (flags_a != 0) ? 1u : 0u);  // 001A1672 setnz cl
            W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A1675 mov [eax], cl
            c.esi = Pop(c);  // 001A1677 pop esi
            return Ret(c);  // 001A1678 ret
        }
        c.eax = 0u;  // 001A1658 xor eax, eax
        flags_a = c.eax;  // 001A165A test eax, eax
        c.eax = R32(c.esp + 0x8u);  // 001A165C mov eax, [esp+0x08]
        SetLow8(c.ecx, (flags_a != 0) ? 1u : 0u);  // 001A1660 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A1663 mov [eax], cl
        c.esi = Pop(c);  // 001A1665 pop esi
        return Ret(c);  // 001A1666 ret
    }
    c.eax = 0x1u;  // 001A1667 mov eax, 0x01
    flags_a = c.eax;  // 001A166C test eax, eax
    c.eax = R32(c.esp + 0x8u);  // 001A166E mov eax, [esp+0x08]
    SetLow8(c.ecx, (flags_a != 0) ? 1u : 0u);  // 001A1672 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A1675 mov [eax], cl
    c.esi = Pop(c);  // 001A1677 pop esi
    return Ret(c);  // 001A1678 ret
}

// ScrNative_DistanceToTarget: script code: the vector from the object's origin to the target, its length set as the result
void ScrNative_DistanceToTarget(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 001A18C0 sub esp, 0x30
    Push(c, c.esi);  // 001A18C3 push esi
    c.esi = R32(c.esp + 0x3Cu);  // 001A18C4 mov esi, [esp+0x3C]
    Push(c, c.ecx);  // 001A18C8 push ecx
    c.eax = c.esp;  // 001A18C9 mov eax, esp
    W32(c.eax, c.esi);  // 001A18CB mov [eax], esi
    c.eax = c.esp + 0x20u;  // 001A18CD lea eax, [esp+0x20]
    Push(c, c.eax);  // 001A18D1 push eax
    CallAt(c, 0x001A1680, 0x001A18D7);  // 001A18D2 call 0x001A1680
    LoadSS(c, 0, R32(0x922EB8u));  // 001A18D7 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x30u;  // 001A18DF lea ecx, [esp+0x30]
    Push(c, c.esi);  // 001A18E3 push esi
    Push(c, c.ecx);  // 001A18E4 push ecx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 001A18E5 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 001A18EB movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001A18F1 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922B20u), 0x001A18FD);  // 001A18F7 call [0x00922B20]
    c.edx = R32(c.eax);  // 001A18FD mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 001A18FF mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 001A1902 movss xmm0, dword ptr [esp+0x2C]
    W32(c.esp + 0x20u, c.edx);  // 001A1908 mov [esp+0x20], edx
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);  // 001A190C subss xmm0, [esp+0x20]
    c.edx = R32(c.eax + 0x8u);  // 001A1912 mov edx, [eax+0x08]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 001A1915 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 001A191B movss xmm0, dword ptr [esp+0x30]
    W32(c.esp + 0x24u, c.ecx);  // 001A1921 mov [esp+0x24], ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 001A1925 subss xmm0, [esp+0x24]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 001A192B movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 001A1931 movss xmm0, dword ptr [esp+0x34]
    W32(c.esp + 0x28u, c.edx);  // 001A1937 mov [esp+0x28], edx
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x28u);  // 001A193B subss xmm0, [esp+0x28]
    c.eax = c.esp + 0x14u;  // 001A1941 lea eax, [esp+0x14]
    Push(c, c.eax);  // 001A1945 push eax
    c.ecx = c.esp + 0x24u;  // 001A1946 lea ecx, [esp+0x24]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 001A194A movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 001A1950 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 001A1958 push ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001A1959 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 001A195F movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 001A1965 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922284u), 0x001A1971);  // 001A196B call [0x00922284]
    c.eax = R32(c.esp + 0x2Cu);  // 001A1971 mov eax, [esp+0x2C]
    c.edx = R32(c.esp + 0x28u);  // 001A1975 mov edx, [esp+0x28]
    c.ecx = R32(c.esp + 0x30u);  // 001A1979 mov ecx, [esp+0x30]
    W32(c.esp + 0x38u, c.eax);  // 001A197D mov [esp+0x38], eax
    c.eax = R32(c.esp + 0x50u);  // 001A1981 mov eax, [esp+0x50]
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 001A1985 movss xmm0, dword ptr [esp+0x38]
    c.esp = c.esp + 0x18u;  // 001A198B add esp, 0x18
    W32(c.esp + 0x1Cu, c.edx);  // 001A198E mov [esp+0x1C], edx
    W32(c.esp + 0x24u, c.ecx);  // 001A1992 mov [esp+0x24], ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001A1996 movss [eax], xmm0
    c.esi = Pop(c);  // 001A199A pop esi
    c.esp = c.esp + 0x30u;  // 001A199B add esp, 0x30
    return Ret(c);  // 001A199E ret
}

// ScrNative_ResetTimerField: script code: the object's record 0x12993a44 reset: its time cleared, the current time kept and its string released
void ScrNative_ResetTimerField(X86Context& c) {
    Push(c, c.esi);  // 001ACB60 push esi
    Push(c, c.edi);  // 001ACB61 push edi
    c.edi = R32(c.esp + 0xCu);  // 001ACB62 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 001ACB66 push edi
    CallAt(c, 0x0011DB20, 0x001ACB6C);  // 001ACB67 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001ACB6C add esp, 0x04
    // test eax, eax
    if (c.eax == 0) {  // 001ACB71 jnz 0x001ACB78
        c.eax = 0x922E94u;  // 001ACB73 mov eax, 0x922E94
    }
    Push(c, 0x12993A44u);  // 001ACB78 push 0x12993A44
    c.ecx = c.eax;  // 001ACB7D mov ecx, eax
    CallAt(c, 0x001E4A20, 0x001ACB84);  // 001ACB7F call 0x001E4A20
    W32(c.eax, 0x0u);  // 001ACB84 mov dword ptr [eax], 0x00
    c.esi = R32(0x922EC0u);  // 001ACB8A mov esi, [0x00922EC0]
    Push(c, c.edi);  // 001ACB90 push edi
    CallAt(c, 0x0011DB20, 0x001ACB96);  // 001ACB91 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001ACB96 add esp, 0x04
    // test eax, eax
    if (c.eax == 0) {  // 001ACB9B jnz 0x001ACBA2
        c.eax = 0x922E94u;  // 001ACB9D mov eax, 0x922E94
    }
    Push(c, 0x12993A44u);  // 001ACBA2 push 0x12993A44
    c.ecx = c.eax;  // 001ACBA7 mov ecx, eax
    CallAt(c, 0x001E4A20, 0x001ACBAE);  // 001ACBA9 call 0x001E4A20
    Push(c, c.edi);  // 001ACBAE push edi
    W32(c.eax + 0x1Cu, c.esi);  // 001ACBAF mov [eax+0x1C], esi
    CallAt(c, 0x0011DB20, 0x001ACBB7);  // 001ACBB2 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001ACBB7 add esp, 0x04
    // test eax, eax
    if (c.eax == 0) {  // 001ACBBC jnz 0x001ACBC3
        c.eax = 0x922E94u;  // 001ACBBE mov eax, 0x922E94
    }
    Push(c, 0x12993A44u);  // 001ACBC3 push 0x12993A44
    c.ecx = c.eax;  // 001ACBC8 mov ecx, eax
    CallAt(c, 0x001E4A20, 0x001ACBCF);  // 001ACBCA call 0x001E4A20
    c.esi = c.eax;  // 001ACBCF mov esi, eax
    c.ecx = R32(c.esi + 0x20u);  // 001ACBD1 mov ecx, [esi+0x20]
    c.esi = c.esi + 0x20u;  // 001ACBD4 add esi, 0x20
    // test ecx, ecx
    if (c.ecx != 0) {  // 001ACBD9 jz 0x001ACBE6
        CallAt(c, 0x0011D5B0, 0x001ACBE0);  // 001ACBDB call 0x0011D5B0
        W32(c.esi, 0x0u);  // 001ACBE0 mov dword ptr [esi], 0x00
    }
    c.esi = R32(0x922EC0u);  // 001ACBE6 mov esi, [0x00922EC0]
    Push(c, c.edi);  // 001ACBEC push edi
    CallAt(c, 0x0011DB20, 0x001ACBF2);  // 001ACBED call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001ACBF2 add esp, 0x04
    // test eax, eax
    if (c.eax == 0) {  // 001ACBF7 jnz 0x001ACBFE
        c.eax = 0x922E94u;  // 001ACBF9 mov eax, 0x922E94
    }
    Push(c, 0x12993A44u);  // 001ACBFE push 0x12993A44
    c.ecx = c.eax;  // 001ACC03 mov ecx, eax
    CallAt(c, 0x001E4A20, 0x001ACC0A);  // 001ACC05 call 0x001E4A20
    c.edi = Pop(c);  // 001ACC0A pop edi
    W32(c.eax + 0x24u, c.esi);  // 001ACC0B mov [eax+0x24], esi
    c.esi = Pop(c);  // 001ACC0E pop esi
    return Ret(c);  // 001ACC0F ret
}

// ScrNative_UpdateCounter1DE0C645: script code: the counter field 0x1de0c645 of the object read and updated
void ScrNative_UpdateCounter1DE0C645(X86Context& c) {
    Push(c, c.ebx);  // 001B4DA0 push ebx
    Push(c, c.esi);  // 001B4DA1 push esi
    Push(c, c.edi);  // 001B4DA2 push edi
    c.edi = R32(c.esp + 0x10u);  // 001B4DA3 mov edi, [esp+0x10]
    Push(c, c.edi);  // 001B4DA7 push edi
    CallAt(c, R32(0x9224E0u), 0x001B4DAE);  // 001B4DA8 call [0x009224E0]
    Push(c, c.edi);  // 001B4DAE push edi
    CallAt(c, 0x0011DB20, 0x001B4DB4);  // 001B4DAF call 0x0011DB20
    c.esi = c.eax;  // 001B4DB4 mov esi, eax
    c.esp = c.esp + 0x8u;  // 001B4DB6 add esp, 0x08
    // test esi, esi
    if (c.esi == 0) {  // 001B4DBB jnz 0x001B4DC2
        c.esi = 0x922E94u;  // 001B4DBD mov esi, 0x922E94
    }
    Push(c, 0x1DE0C645u);  // 001B4DC2 push 0x1DE0C645
    c.ecx = c.esi;  // 001B4DC7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001B4DCE);  // 001B4DC9 call 0x0011DB70
    // test eax, eax
    if (c.eax == 0) {  // 001B4DD0 jnz 0x001B4DE4
        c.eax = R32(0x922EB4u);  // 001B4DD2 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001B4DD7 push eax
        Push(c, 0x1DE0C645u);  // 001B4DD8 push 0x1DE0C645
        c.ecx = c.esi;  // 001B4DDD mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001B4DE4);  // 001B4DDF call 0x0011EA10
    }
    c.ebx = R32(c.eax);  // 001B4DE4 mov ebx, [eax]
    // cmp ebx, [0x00922EB4]
    if (c.ebx != R32(0x922EB4u)) {  // 001B4DEC jz 0x001B4E38
        Push(c, c.edi);  // 001B4DEE push edi
        CallAt(c, 0x0011DB20, 0x001B4DF4);  // 001B4DEF call 0x0011DB20
        c.esi = c.eax;  // 001B4DF4 mov esi, eax
        c.esp = c.esp + 0x4u;  // 001B4DF6 add esp, 0x04
        // test esi, esi
        if (c.esi == 0) {  // 001B4DFB jnz 0x001B4E02
            c.esi = 0x922E94u;  // 001B4DFD mov esi, 0x922E94
        }
        Push(c, 0x1DE0C645u);  // 001B4E02 push 0x1DE0C645
        c.ecx = c.esi;  // 001B4E07 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001B4E0E);  // 001B4E09 call 0x0011DB70
        // test eax, eax
        if (c.eax == 0) {  // 001B4E10 jnz 0x001B4E24
            c.eax = R32(0x922EB4u);  // 001B4E12 mov eax, [0x00922EB4]
            Push(c, c.eax);  // 001B4E17 push eax
            Push(c, 0x1DE0C645u);  // 001B4E18 push 0x1DE0C645
            c.ecx = c.esi;  // 001B4E1D mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001B4E24);  // 001B4E1F call 0x0011EA10
        }
        Push(c, c.ebx);  // 001B4E24 push ebx
        W32(c.eax, 0x36B1A5u);  // 001B4E25 mov dword ptr [eax], 0x36B1A5
        Push(c, c.ecx);  // 001B4E2B push ecx
        c.eax = c.esp;  // 001B4E2C mov eax, esp
        W32(c.eax, c.edi);  // 001B4E2E mov [eax], edi
        CallAt(c, 0x001AD3F0, 0x001B4E35);  // 001B4E30 call 0x001AD3F0
        c.esp = c.esp + 0x8u;  // 001B4E35 add esp, 0x08
    }
    c.edi = Pop(c);  // 001B4E38 pop edi
    c.esi = Pop(c);  // 001B4E39 pop esi
    c.ebx = Pop(c);  // 001B4E3A pop ebx
    return Ret(c);  // 001B4E3B ret
}

// ScrNative_SetPlayerCallbacks: script code: nine callbacks put in the level object's table (+0x168..+0x188)
void ScrNative_SetPlayerCallbacks(X86Context& c) {
    c.eax = R32(0x922EFCu);  // 001DAB60 mov eax, [0x00922EFC]
    W32(c.eax + 0x168u, 0x1C8920u);  // 001DAB65 mov dword ptr [eax+0x168], 0x1C8920
    c.ecx = R32(0x922EFCu);  // 001DAB6F mov ecx, [0x00922EFC]
    W32(c.ecx + 0x16Cu, 0x1C8AD0u);  // 001DAB75 mov dword ptr [ecx+0x16C], 0x1C8AD0
    c.edx = R32(0x922EFCu);  // 001DAB7F mov edx, [0x00922EFC]
    W32(c.edx + 0x170u, 0x1C8C40u);  // 001DAB85 mov dword ptr [edx+0x170], 0x1C8C40
    c.eax = R32(0x922EFCu);  // 001DAB8F mov eax, [0x00922EFC]
    W32(c.eax + 0x174u, 0x1C8DB0u);  // 001DAB94 mov dword ptr [eax+0x174], 0x1C8DB0
    c.ecx = R32(0x922EFCu);  // 001DAB9E mov ecx, [0x00922EFC]
    W32(c.ecx + 0x178u, 0x1C8F50u);  // 001DABA4 mov dword ptr [ecx+0x178], 0x1C8F50
    c.edx = R32(0x922EFCu);  // 001DABAE mov edx, [0x00922EFC]
    W32(c.edx + 0x17Cu, 0x1C90C0u);  // 001DABB4 mov dword ptr [edx+0x17C], 0x1C90C0
    c.eax = R32(0x922EFCu);  // 001DABBE mov eax, [0x00922EFC]
    W32(c.eax + 0x180u, 0x1C9210u);  // 001DABC3 mov dword ptr [eax+0x180], 0x1C9210
    c.ecx = R32(0x922EFCu);  // 001DABCD mov ecx, [0x00922EFC]
    W32(c.ecx + 0x184u, 0x1CEDF0u);  // 001DABD3 mov dword ptr [ecx+0x184], 0x1CEDF0
    c.edx = R32(0x922EFCu);  // 001DABDD mov edx, [0x00922EFC]
    W32(c.edx + 0x188u, 0x1CEE10u);  // 001DABE3 mov dword ptr [edx+0x188], 0x1CEE10
    return Ret(c);  // 001DABED ret
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(00120220) { ScrNative_DirectionToTarget(ctx); }
DECOMP_FUNC(00121ED0) { ScrNative_RegisterSoundAliases(ctx); }
DECOMP_FUNC(00123FC0) { ScrNative_FieldSwitch3A(ctx); }
DECOMP_FUNC(00124030) { ScrNative_FieldSwitch3B(ctx); }
DECOMP_FUNC(00124960) { ScrNative_FieldSwitch2A(ctx); }
DECOMP_FUNC(001249B0) { ScrNative_FieldSwitch2B(ctx); }
DECOMP_FUNC(00124A30) { ScrNative_FieldSwitch3C(ctx); }
DECOMP_FUNC(00124BD0) { ScrNative_BothTrue(ctx); }
DECOMP_FUNC(0012A500) { ScrNative_GetVecField6FF72745(ctx); }
DECOMP_FUNC(0012BCF0) { ScrNative_GetVecFieldE2E8D8A5(ctx); }
DECOMP_FUNC(0012D8B0) { ScrNative_GetField2F68C7A5(ctx); }
DECOMP_FUNC(00133FC0) { ScrNative_CallWithString3EB0(ctx); }
DECOMP_FUNC(00134100) { ScrNative_CallWithString4010(ctx); }
DECOMP_FUNC(001522E0) { ScrNative_Call4AAA0Empty(ctx); }
DECOMP_FUNC(00152550) { ScrNative_StartDelayedThread(ctx); }
DECOMP_FUNC(001665C0) { ScrNative_Call653B0(ctx); }
DECOMP_FUNC(0017A370) { ScrThunk_Call3(ctx); }
DECOMP_FUNC(0017A620) { ScrThunk_Call9(ctx); }
DECOMP_FUNC(0017A6D0) { ScrThunk_CallStringVec(ctx); }
DECOMP_FUNC(0017A840) { ScrThunk_Call7(ctx); }
DECOMP_FUNC(0017ADA0) { ScrThread_Start5(ctx); }
DECOMP_FUNC(0017B0C0) { ScrThread_Start9(ctx); }
DECOMP_FUNC(0017B270) { ScrThread_Start6(ctx); }
DECOMP_FUNC(0017B2F0) { ScrThread_Start7(ctx); }
DECOMP_FUNC(0017B760) { ScrThread_DeletingDtor(ctx); }
DECOMP_FUNC(0017DD80) { PtrVector_Reserve(ctx); }
DECOMP_FUNC(0017DDD0) { PtrVector_Resize(ctx); }
DECOMP_FUNC(0017E370) { PtrVector_Resize2(ctx); }
DECOMP_FUNC(00181530) { ScrNative_CallImport225E0(ctx); }
DECOMP_FUNC(00181B10) { ScrNative_ResetPlayerState(ctx); }
DECOMP_FUNC(00182270) { ScrNative_VecScale(ctx); }
DECOMP_FUNC(00183710) { ScrString_InitUndefined(ctx); }
DECOMP_FUNC(001838C0) { ScrNative_CheckType6730AE8(ctx); }
DECOMP_FUNC(0018B650) { ScrValue_InitFromArg(ctx); }
DECOMP_FUNC(0018E090) { ScrNative_IsInList(ctx); }
DECOMP_FUNC(0018E280) { ScrNative_FlagFromArgs(ctx); }
DECOMP_FUNC(00198BA0) { ScrNative_IsNotType(ctx); }
DECOMP_FUNC(00198F00) { ScrNative_HasFlag80044F23(ctx); }
DECOMP_FUNC(0019E050) { ScrNative_ResetCounters(ctx); }
DECOMP_FUNC(001A1600) { ScrNative_TestField2861269A(ctx); }
DECOMP_FUNC(001A18C0) { ScrNative_DistanceToTarget(ctx); }
DECOMP_FUNC(001ACB60) { ScrNative_ResetTimerField(ctx); }
DECOMP_FUNC(001B4DA0) { ScrNative_UpdateCounter1DE0C645(ctx); }
DECOMP_FUNC(001DAB60) { ScrNative_SetPlayerCallbacks(ctx); }
