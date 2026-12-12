// script / g_script, agent 3 round 14: two BroScr script threads (0x1E1CF0, 0x1E3C80).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with made-up cases (tools/decomp/tests/a3_n14.h) and autotest.py.
// Both are script threads that loop until killed: their cases end at a chosen stand-in call (dt::g_end_after).
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// BroScr_AnimScript_Reacquire (001E3C80): the anim script thread reacquire (argument: the entity): ends on notify
// 0x7B4E7F7 (slot 0x922188), sets up (0x1A1F50, 0x1A2260), then loops for ever: on state 0x19669CD9 (slot 0x922DC0) the
// message at 0x826F88 (0x11EB50, 0x1BB230); while the entity's key fields 0x764918AE and 0xCCEE5C1 (0x11DB20, 0x11DB70,
// created with 0x11EA10 when missing) hold 0xC4A729A7 and 0x385D90 it waits (0x1C5F20), else runs the stop thread
// (0x1E3520)
void BroScr_AnimScript_Reacquire(X86Context& c) {
    Push(c, c.esi);  // 001E3C80 push esi
    Push(c, c.edi);  // 001E3C81 push edi
    c.edi = R32(c.esp + 0xCu);  // 001E3C82 mov edi, [esp+0x0C]
    Push(c, 0x7B4E7F7u);  // 001E3C86 push 0x7B4E7F7
    Push(c, c.edi);  // 001E3C8B push edi
    CallAt(c, R32(0x922188u), 0x001E3C92);  // 001E3C8C call [0x00922188]
    c.esp = c.esp + 0x8u;  // 001E3C92 add esp, 0x08
    c.eax = 0x812B5B15u;  // 001E3C95 mov eax, 0x812B5B15
    Push(c, c.eax);  // 001E3C9A push eax
    Push(c, c.ecx);  // 001E3C9B push ecx
    c.eax = c.esp;  // 001E3C9C mov eax, esp
    W32(c.eax, c.edi);  // 001E3C9E mov [eax], edi
    CallAt(c, 0x001A1F50, 0x001E3CA5);  // 001E3CA0 call 0x001A1F50
    c.esp = c.esp + 0x4u;  // 001E3CA5 add esp, 0x04
    c.eax = c.esp;  // 001E3CA8 mov eax, esp
    W32(c.eax, c.edi);  // 001E3CAA mov [eax], edi
    CallAt(c, 0x001A2260, 0x001E3CB1);  // 001E3CAC call 0x001A2260
loc_001E3CB1:
    c.esp = c.esp + 0x4u;  // 001E3CB1 add esp, 0x04
loc_001E3CB4:
    Push(c, c.edi);  // 001E3CB4 push edi
    CallAt(c, R32(0x922DC0u), 0x001E3CBB);  // 001E3CB5 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001E3CBB add esp, 0x04
    if (c.eax == 0x19669CD9u) {  // 001E3CC3 jnz 0x001E3CE7
        Push(c, c.ecx);  // 001E3CC5 push ecx
        c.ecx = c.esp;  // 001E3CC6 mov ecx, esp
        W32(c.esp + 0x10u, c.esp);  // 001E3CC8 mov [esp+0x10], esp
        Push(c, 0x826F88u);  // 001E3CCC push 0x826F88
        CallAt(c, 0x0011EB50, 0x001E3CD6);  // 001E3CD1 call 0x0011EB50
        Push(c, c.ecx);  // 001E3CD6 push ecx
        c.eax = c.esp;  // 001E3CD7 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 001E3CD9 mov [esp+0x14], esp
        W32(c.eax, c.edi);  // 001E3CDD mov [eax], edi
        CallAt(c, 0x001BB230, 0x001E3CE4);  // 001E3CDF call 0x001BB230
        c.esp = c.esp + 0x8u;  // 001E3CE4 add esp, 0x08
    }
    Push(c, c.edi);  // 001E3CE7 push edi
    CallAt(c, 0x0011DB20, 0x001E3CED);  // 001E3CE8 call 0x0011DB20
    c.esi = c.eax;  // 001E3CED mov esi, eax
    c.esp = c.esp + 0x4u;  // 001E3CEF add esp, 0x04
    if (c.esi == 0) {  // 001E3CF4 jnz 0x001E3CFB
        c.esi = 0x922E94u;  // 001E3CF6 mov esi, 0x922E94
    }
    Push(c, 0x764918AEu);  // 001E3CFB push 0x764918AE
    c.ecx = c.esi;  // 001E3D00 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001E3D07);  // 001E3D02 call 0x0011DB70
    if (c.eax == 0) {  // 001E3D09 jnz 0x001E3D1D
        c.eax = R32(0x922EB4u);  // 001E3D0B mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001E3D10 push eax
        Push(c, 0x764918AEu);  // 001E3D11 push 0x764918AE
        c.ecx = c.esi;  // 001E3D16 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001E3D1D);  // 001E3D18 call 0x0011EA10
    }
    if (R32(c.eax) != 0xC4A729A7u) goto loc_001E3D80;  // 001E3D23 jnz 0x001E3D80
    Push(c, c.edi);  // 001E3D25 push edi
    CallAt(c, 0x0011DB20, 0x001E3D2B);  // 001E3D26 call 0x0011DB20
    c.esi = c.eax;  // 001E3D2B mov esi, eax
    c.esp = c.esp + 0x4u;  // 001E3D2D add esp, 0x04
    if (c.esi == 0) {  // 001E3D32 jnz 0x001E3D39
        c.esi = 0x922E94u;  // 001E3D34 mov esi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001E3D39 push 0xCCEE5C1
    c.ecx = c.esi;  // 001E3D3E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001E3D45);  // 001E3D40 call 0x0011DB70
    if (c.eax == 0) {  // 001E3D47 jnz 0x001E3D5B
        c.eax = R32(0x922EB4u);  // 001E3D49 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001E3D4E push eax
        Push(c, 0xCCEE5C1u);  // 001E3D4F push 0xCCEE5C1
        c.ecx = c.esi;  // 001E3D54 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001E3D5B);  // 001E3D56 call 0x0011EA10
    }
    if (R32(c.eax) != 0x385D90u) goto loc_001E3D80;  // 001E3D61 jnz 0x001E3D80
    c.eax = R32(0x922EA4u);  // 001E3D63 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 001E3D68 push eax
    Push(c, c.eax);  // 001E3D69 push eax
    Push(c, c.ecx);  // 001E3D6A push ecx
    c.eax = c.esp;  // 001E3D6B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 001E3D6D mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 001E3D71 mov [eax], edi
    CallAt(c, 0x001C5F20, 0x001E3D78);  // 001E3D73 call 0x001C5F20
    c.esp = c.esp + 0xCu;  // 001E3D78 add esp, 0x0C
    goto loc_001E3CB4;  // 001E3D7B jmp 0x001E3CB4
loc_001E3D80:
    Push(c, c.ecx);  // 001E3D80 push ecx
    c.eax = c.esp;  // 001E3D81 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 001E3D83 mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 001E3D87 mov [eax], edi
    CallAt(c, 0x001E3520, 0x001E3D8E);  // 001E3D89 call 0x001E3520
    goto loc_001E3CB1;  // 001E3D8E jmp 0x001E3CB1
}

// BroScr_TurretSetAIMode (001E1CF0): the turret's AI mode thread (arguments: the entity, the turret, the mode
// hash): message 0x831F60 (0x11D930), ends on notify 0x2B740DD3, then loops until killed, entered at the thread start
// (0x5656F0 with 0x1DEAB0) for the mode 0x6C271E5A and at the turret's setup otherwise: each pass reads the turret's
// key field 0x1B227 (made with 0x2FB3D0 and 0x11EA10 from three copies of the default 0x922EB8 when missing), passes
// it on through slot 0x922684 and the word at +0x14C of 0x922EF8's object through slot 0x922DF4, shows the messages
// 0x83AD18 and 0x83A95C (0x11E750) around the turret's mode calls (slots 0x922584, 0x922594 or 0x922590, 0x92272C)
void BroScr_TurretSetAIMode(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 001E1CF0 sub esp, 0x0C
    Push(c, c.ebx);  // 001E1CF3 push ebx
    Push(c, c.esi);  // 001E1CF4 push esi
    c.esi = R32(c.esp + 0x18u);  // 001E1CF5 mov esi, [esp+0x18]
    Push(c, c.edi);  // 001E1CF9 push edi
    Push(c, 0x831F60u);  // 001E1CFA push 0x831F60
    Push(c, c.ecx);  // 001E1CFF push ecx
    c.eax = c.esp;  // 001E1D00 mov eax, esp
    W32(c.eax, c.esi);  // 001E1D02 mov [eax], esi
    CallAt(c, 0x0011D930, 0x001E1D09);  // 001E1D04 call 0x0011D930
    Push(c, 0x2B740DD3u);  // 001E1D09 push 0x2B740DD3
    Push(c, c.esi);  // 001E1D0E push esi
    CallAt(c, R32(0x922188u), 0x001E1D15);  // 001E1D0F call [0x00922188]
    c.eax = R32(c.esp + 0x38u);  // 001E1D15 mov eax, [esp+0x38]
    c.edi = R32(c.esp + 0x30u);  // 001E1D19 mov edi, [esp+0x30]
    c.esp = c.esp + 0x10u;  // 001E1D1D add esp, 0x10
    if (c.eax != 0x6C271E5Au) goto loc_001E1E43;  // 001E1D25 jnz 0x001E1E43
    goto loc_001E1D30;  // 001E1D2B jmp 0x001E1D30
loc_001E1D30:
    c.eax = c.esp + 0x24u;  // 001E1D30 lea eax, [esp+0x24]
    Push(c, c.eax);  // 001E1D34 push eax
    c.ecx = c.esp + 0x24u;  // 001E1D35 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 001E1D39 push ecx
    Push(c, c.ecx);  // 001E1D3A push ecx
    c.eax = c.esp;  // 001E1D3B mov eax, esp
    Push(c, 0x1DEAB0u);  // 001E1D3D push 0x1DEAB0
    Push(c, 0x0u);  // 001E1D42 push 0x00
    Push(c, 0x0u);  // 001E1D44 push 0x00
    Push(c, 0x0u);  // 001E1D46 push 0x00
    Push(c, 0x0u);  // 001E1D48 push 0x00
    W32(c.eax, c.esi);  // 001E1D4A mov [eax], esi
    CallAt(c, 0x005656F0, 0x001E1D51);  // 001E1D4C call 0x005656F0
    c.esp = c.esp + 0x20u;  // 001E1D51 add esp, 0x20
    Push(c, 0x83A97Cu);  // 001E1D54 push 0x83A97C
    Push(c, c.ecx);  // 001E1D59 push ecx
    c.eax = c.esp;  // 001E1D5A mov eax, esp
    W32(c.eax, c.esi);  // 001E1D5C mov [eax], esi
    CallAt(c, 0x0011E750, 0x001E1D63);  // 001E1D5E call 0x0011E750
    Push(c, c.edi);  // 001E1D63 push edi
    CallAt(c, 0x0011DB20, 0x001E1D69);  // 001E1D64 call 0x0011DB20
    c.ebx = c.eax;  // 001E1D69 mov ebx, eax
    c.esp = c.esp + 0xCu;  // 001E1D6B add esp, 0x0C
    if (c.ebx == 0) {  // 001E1D70 jnz 0x001E1D77
        c.ebx = 0x922E94u;  // 001E1D72 mov ebx, 0x922E94
    }
    Push(c, 0x1B227u);  // 001E1D77 push 0x1B227
    c.ecx = c.ebx;  // 001E1D7C mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x001E1D83);  // 001E1D7E call 0x0011DB70
    if (c.eax != 0) goto loc_001E1DD8;  // 001E1D85 jnz 0x001E1DD8
    LoadSS(c, 0, R32(0x922EB8u));  // 001E1D87 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x4u);  // 001E1D8F push 0x04
    Push(c, 0xCu);  // 001E1D91 push 0x0C
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 001E1D93 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 001E1D99 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001E1D9F movss [esp+0x1C], xmm0
    CallAt(c, 0x002FB3D0, 0x001E1DAA);  // 001E1DA5 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 001E1DAA add esp, 0x08
    if (c.eax != 0) {  // 001E1DAF jz 0x001E1DC9
        c.ecx = R32(c.esp + 0xCu);  // 001E1DB1 mov ecx, [esp+0x0C]
        c.edx = c.eax;  // 001E1DB5 mov edx, eax
        W32(c.edx, c.ecx);  // 001E1DB7 mov [edx], ecx
        c.ecx = R32(c.esp + 0x10u);  // 001E1DB9 mov ecx, [esp+0x10]
        W32(c.edx + 0x4u, c.ecx);  // 001E1DBD mov [edx+0x04], ecx
        c.ecx = R32(c.esp + 0x14u);  // 001E1DC0 mov ecx, [esp+0x14]
        W32(c.edx + 0x8u, c.ecx);  // 001E1DC4 mov [edx+0x08], ecx
        goto loc_001E1DCB;  // 001E1DC7 jmp 0x001E1DCB
    }
    c.eax = 0u;  // 001E1DC9 xor eax, eax
loc_001E1DCB:
    Push(c, c.eax);  // 001E1DCB push eax
    Push(c, 0x1B227u);  // 001E1DCC push 0x1B227
    c.ecx = c.ebx;  // 001E1DD1 mov ecx, ebx
    CallAt(c, 0x0011EA10, 0x001E1DD8);  // 001E1DD3 call 0x0011EA10
loc_001E1DD8:
    c.eax = R32(c.eax);  // 001E1DD8 mov eax, [eax]
    Push(c, c.eax);  // 001E1DDA push eax
    Push(c, c.esi);  // 001E1DDB push esi
    CallAt(c, R32(0x922684u), 0x001E1DE2);  // 001E1DDC call [0x00922684]
    c.edx = R32(0x922EF8u);  // 001E1DE2 mov edx, [0x00922EF8]
    c.eax = R32(c.edx + 0x14Cu);  // 001E1DE8 mov eax, [edx+0x14C]
    c.ecx = c.eax;  // 001E1DEE mov ecx, eax
    Push(c, c.ecx);  // 001E1DF0 push ecx
    Push(c, c.esi);  // 001E1DF1 push esi
    W32(c.esp + 0x2Cu, c.eax);  // 001E1DF2 mov [esp+0x2C], eax
    CallAt(c, R32(0x922DF4u), 0x001E1DFC);  // 001E1DF6 call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 001E1DFC add esp, 0x10
    Push(c, 0x83AD18u);  // 001E1DFF push 0x83AD18
    Push(c, c.ecx);  // 001E1E04 push ecx
    c.eax = c.esp;  // 001E1E05 mov eax, esp
    W32(c.eax, c.esi);  // 001E1E07 mov [eax], esi
    CallAt(c, 0x0011E750, 0x001E1E0E);  // 001E1E09 call 0x0011E750
    Push(c, 0xAD76F051u);  // 001E1E0E push 0xAD76F051
    Push(c, c.edi);  // 001E1E13 push edi
    CallAt(c, R32(0x922584u), 0x001E1E1A);  // 001E1E14 call [0x00922584]
    Push(c, c.edi);  // 001E1E1A push edi
    CallAt(c, R32(0x922594u), 0x001E1E21);  // 001E1E1B call [0x00922594]
    Push(c, c.edi);  // 001E1E21 push edi
    Push(c, c.esi);  // 001E1E22 push esi
    CallAt(c, R32(0x92272Cu), 0x001E1E29);  // 001E1E23 call [0x0092272C]
    c.esp = c.esp + 0x1Cu;  // 001E1E29 add esp, 0x1C
    Push(c, 0x83A95Cu);  // 001E1E2C push 0x83A95C
    Push(c, c.ecx);  // 001E1E31 push ecx
    c.eax = c.esp;  // 001E1E32 mov eax, esp
    W32(c.eax, c.esi);  // 001E1E34 mov [eax], esi
    CallAt(c, 0x0011E750, 0x001E1E3B);  // 001E1E36 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 001E1E3B add esp, 0x08
    goto loc_001E1D30;  // 001E1E3E jmp 0x001E1D30
loc_001E1E43:
    Push(c, c.edi);  // 001E1E43 push edi
    CallAt(c, 0x0011DB20, 0x001E1E49);  // 001E1E44 call 0x0011DB20
    c.ebx = c.eax;  // 001E1E49 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 001E1E4B add esp, 0x04
    if (c.ebx == 0) {  // 001E1E50 jnz 0x001E1E57
        c.ebx = 0x922E94u;  // 001E1E52 mov ebx, 0x922E94
    }
    Push(c, 0x1B227u);  // 001E1E57 push 0x1B227
    c.ecx = c.ebx;  // 001E1E5C mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x001E1E63);  // 001E1E5E call 0x0011DB70
    if (c.eax != 0) goto loc_001E1EB8;  // 001E1E65 jnz 0x001E1EB8
    LoadSS(c, 0, R32(0x922EB8u));  // 001E1E67 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x4u);  // 001E1E6F push 0x04
    Push(c, 0xCu);  // 001E1E71 push 0x0C
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 001E1E73 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 001E1E79 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001E1E7F movss [esp+0x1C], xmm0
    CallAt(c, 0x002FB3D0, 0x001E1E8A);  // 001E1E85 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 001E1E8A add esp, 0x08
    if (c.eax != 0) {  // 001E1E8F jz 0x001E1EA9
        c.ecx = R32(c.esp + 0xCu);  // 001E1E91 mov ecx, [esp+0x0C]
        c.edx = c.eax;  // 001E1E95 mov edx, eax
        W32(c.edx, c.ecx);  // 001E1E97 mov [edx], ecx
        c.ecx = R32(c.esp + 0x10u);  // 001E1E99 mov ecx, [esp+0x10]
        W32(c.edx + 0x4u, c.ecx);  // 001E1E9D mov [edx+0x04], ecx
        c.ecx = R32(c.esp + 0x14u);  // 001E1EA0 mov ecx, [esp+0x14]
        W32(c.edx + 0x8u, c.ecx);  // 001E1EA4 mov [edx+0x08], ecx
        goto loc_001E1EAB;  // 001E1EA7 jmp 0x001E1EAB
    }
    c.eax = 0u;  // 001E1EA9 xor eax, eax
loc_001E1EAB:
    Push(c, c.eax);  // 001E1EAB push eax
    Push(c, 0x1B227u);  // 001E1EAC push 0x1B227
    c.ecx = c.ebx;  // 001E1EB1 mov ecx, ebx
    CallAt(c, 0x0011EA10, 0x001E1EB8);  // 001E1EB3 call 0x0011EA10
loc_001E1EB8:
    c.eax = R32(c.eax);  // 001E1EB8 mov eax, [eax]
    Push(c, c.eax);  // 001E1EBA push eax
    Push(c, c.esi);  // 001E1EBB push esi
    CallAt(c, R32(0x922684u), 0x001E1EC2);  // 001E1EBC call [0x00922684]
    c.edx = R32(0x922EF8u);  // 001E1EC2 mov edx, [0x00922EF8]
    c.eax = R32(c.edx + 0x14Cu);  // 001E1EC8 mov eax, [edx+0x14C]
    c.ecx = c.eax;  // 001E1ECE mov ecx, eax
    Push(c, c.ecx);  // 001E1ED0 push ecx
    Push(c, c.esi);  // 001E1ED1 push esi
    W32(c.esp + 0x2Cu, c.eax);  // 001E1ED2 mov [esp+0x2C], eax
    CallAt(c, R32(0x922DF4u), 0x001E1EDC);  // 001E1ED6 call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 001E1EDC add esp, 0x10
    Push(c, 0x83AD18u);  // 001E1EDF push 0x83AD18
    Push(c, c.ecx);  // 001E1EE4 push ecx
    c.eax = c.esp;  // 001E1EE5 mov eax, esp
    W32(c.eax, c.esi);  // 001E1EE7 mov [eax], esi
    CallAt(c, 0x0011E750, 0x001E1EEE);  // 001E1EE9 call 0x0011E750
    Push(c, 0xAD76F051u);  // 001E1EEE push 0xAD76F051
    Push(c, c.edi);  // 001E1EF3 push edi
    CallAt(c, R32(0x922584u), 0x001E1EFA);  // 001E1EF4 call [0x00922584]
    c.edx = R32(0x9236DCu);  // 001E1EFA mov edx, [0x009236DC]
    Push(c, c.edx);  // 001E1F00 push edx
    Push(c, c.edi);  // 001E1F01 push edi
    CallAt(c, R32(0x922590u), 0x001E1F08);  // 001E1F02 call [0x00922590]
    Push(c, c.edi);  // 001E1F08 push edi
    Push(c, c.esi);  // 001E1F09 push esi
    CallAt(c, R32(0x92272Cu), 0x001E1F10);  // 001E1F0A call [0x0092272C]
    c.esp = c.esp + 0x20u;  // 001E1F10 add esp, 0x20
    Push(c, 0x83A95Cu);  // 001E1F13 push 0x83A95C
    Push(c, c.ecx);  // 001E1F18 push ecx
    c.eax = c.esp;  // 001E1F19 mov eax, esp
    W32(c.eax, c.esi);  // 001E1F1B mov [eax], esi
    CallAt(c, 0x0011E750, 0x001E1F22);  // 001E1F1D call 0x0011E750
    c.esp = c.esp + 0x8u;  // 001E1F22 add esp, 0x08
    c.eax = c.esp + 0x24u;  // 001E1F25 lea eax, [esp+0x24]
    Push(c, c.eax);  // 001E1F29 push eax
    c.ecx = c.esp + 0x24u;  // 001E1F2A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 001E1F2E push ecx
    Push(c, c.ecx);  // 001E1F2F push ecx
    c.eax = c.esp;  // 001E1F30 mov eax, esp
    Push(c, 0x1DEAB0u);  // 001E1F32 push 0x1DEAB0
    Push(c, 0x0u);  // 001E1F37 push 0x00
    Push(c, 0x0u);  // 001E1F39 push 0x00
    Push(c, 0x0u);  // 001E1F3B push 0x00
    Push(c, 0x0u);  // 001E1F3D push 0x00
    W32(c.eax, c.esi);  // 001E1F3F mov [eax], esi
    CallAt(c, 0x005656F0, 0x001E1F46);  // 001E1F41 call 0x005656F0
    c.esp = c.esp + 0x20u;  // 001E1F46 add esp, 0x20
    Push(c, 0x83A97Cu);  // 001E1F49 push 0x83A97C
    Push(c, c.ecx);  // 001E1F4E push ecx
    c.eax = c.esp;  // 001E1F4F mov eax, esp
    W32(c.eax, c.esi);  // 001E1F51 mov [eax], esi
    CallAt(c, 0x0011E750, 0x001E1F58);  // 001E1F53 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 001E1F58 add esp, 0x08
    goto loc_001E1E43;  // 001E1F5B jmp 0x001E1E43
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(001E3C80) { decomp::BroScr_AnimScript_Reacquire(ctx); }
DECOMP_FUNC(001E1CF0) { decomp::BroScr_TurretSetAIMode(ctx); }
