// script / KASSPASS mission section, agent 2 round 42: kasspass level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_kasspass_EndOn_GetOrigin_script_origin (004F6F00): calls the script interface's Scr_EndOn (2 times), the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_GetOrigin, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_Wait, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_Wait, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Vehicle_SetTurretTargetEnt, the script interface's Scr_RandomInt, the script interface's ScrEnt_GetOrigin, the script interface's Scr_RandomFloat, the script interface's ScrEnt_GetOrigin, the script interface's Scr_RandomFloat, _ftol, the script interface's Scr_RandomInt, the script interface's ScrEnt_GetOrigin, the script interface's Scr_RandomFloat, the script interface's ScrEnt_GetOrigin, the script interface's Scr_RandomFloat, _ftol, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_GetOrigin, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_MoveTo, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_Wait, the script interface's Scr_RandomInt, the script interface's Scr_RandomFloat, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_kasspass_EndOn_GetOrigin_script_origin(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004F6F00 push 0xFFFFFFFF
    Push(c, 0x346785u);  // 004F6F02 push 0x346785
    c.eax = R32(c.fs_base);  // 004F6F07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F6F0D push eax
    W32(c.fs_base, c.esp);  // 004F6F0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xA4u;  // 004F6F15 sub esp, 0xA4
    Push(c, c.ebx);  // 004F6F1B push ebx
    c.ebx = R32(c.esp + 0xB8u);  // 004F6F1C mov ebx, [esp+0xB8]
    Push(c, c.ebp);  // 004F6F23 push ebp
    Push(c, c.esi);  // 004F6F24 push esi
    Push(c, c.edi);  // 004F6F25 push edi
    Push(c, 0x6730AE8u);  // 004F6F26 push 0x6730AE8
    Push(c, c.ebx);  // 004F6F2B push ebx
    CallAt(c, R32(0x922188u), 0x004F6F32);  // 004F6F2C call [0x00922188]
    Push(c, 0xB6A4530u);  // 004F6F32 push 0xB6A4530
    Push(c, c.ebx);  // 004F6F37 push ebx
    CallAt(c, R32(0x922188u), 0x004F6F3E);  // 004F6F38 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 004F6F3E add esp, 0x10
    Push(c, 0x83AB88u);  // 004F6F41 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 004F6F46 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004F6F4F);  // 004F6F4A call 0x0011EB50
    c.eax = c.esp + 0x3Cu;  // 004F6F4F lea eax, [esp+0x3C]
    Push(c, c.ebx);  // 004F6F53 push ebx
    Push(c, c.eax);  // 004F6F54 push eax
    W32(c.esp + 0xC4u, 0x0u);  // 004F6F55 mov dword ptr [esp+0xC4], 0x00
    CallAt(c, R32(0x922B20u), 0x004F6F66);  // 004F6F60 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004F6F66 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004F6F68 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F6F6B mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 004F6F6E mov [esp+0x24], ecx
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 004F6F72 movss xmm2, dword ptr [esp+0x24]
    W32(c.esp + 0x28u, c.edx);  // 004F6F78 mov [esp+0x28], edx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 004F6F7C movss xmm1, dword ptr [esp+0x28]
    Push(c, 0x0u);  // 004F6F82 push 0x00
    c.ecx = c.esp + 0x34u;  // 004F6F84 lea ecx, [esp+0x34]
    W32(c.esp + 0x30u, c.eax);  // 004F6F88 mov [esp+0x30], eax
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 004F6F8C movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ED04u));  // 004F6F92 addss xmm0, [0x0083ED04]
    Push(c, c.ecx);  // 004F6F9A push ecx
    c.edx = c.esp + 0x20u;  // 004F6F9B lea edx, [esp+0x20]
    Push(c, c.edx);  // 004F6F9F push edx
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 004F6FA0 movss [esp+0x3C], xmm2
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 004F6FA6 movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004F6FAC movss [esp+0x44], xmm0
    CallAt(c, R32(0x9222F0u), 0x004F6FB8);  // 004F6FB2 call [0x009222F0]
    Push(c, c.ebx);  // 004F6FB8 push ebx
    c.edi = c.eax;  // 004F6FB9 mov edi, eax
    CallAt(c, 0x0011DB20, 0x004F6FC0);  // 004F6FBB call 0x0011DB20
    c.esi = c.eax;  // 004F6FC0 mov esi, eax
    c.esp = c.esp + 0x18u;  // 004F6FC2 add esp, 0x18
    if (c.esi == 0) {  // 004F6FC7 jnz 0x004F6FCE
        c.esi = 0x922E94u;  // 004F6FC9 mov esi, 0x922E94
    }
    Push(c, 0xD60D0AEu);  // 004F6FCE push 0xD60D0AE
    c.ecx = c.esi;  // 004F6FD3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F6FDA);  // 004F6FD5 call 0x0011DB70
    if (c.eax == 0) {  // 004F6FDC jnz 0x004F6FEB
        Push(c, c.eax);  // 004F6FDE push eax
        Push(c, 0xD60D0AEu);  // 004F6FDF push 0xD60D0AE
        c.ecx = c.esi;  // 004F6FE4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F6FEB);  // 004F6FE6 call 0x0011EA10
    }
    c.ecx = c.esp + 0x10u;  // 004F6FEB lea ecx, [esp+0x10]
    W32(c.eax, c.edi);  // 004F6FEF mov [eax], edi
    W32(c.esp + 0xBCu, 0xFFFFFFFFu);  // 004F6FF1 mov dword ptr [esp+0xBC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F7001);  // 004F6FFC call 0x0011D640
    Push(c, c.ebx);  // 004F7001 push ebx
    CallAt(c, 0x0011DB20, 0x004F7007);  // 004F7002 call 0x0011DB20
    c.esi = c.eax;  // 004F7007 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F7009 add esp, 0x04
    if (c.esi == 0) {  // 004F700E jnz 0x004F7015
        c.esi = 0x922E94u;  // 004F7010 mov esi, 0x922E94
    }
    Push(c, 0xD60D0AEu);  // 004F7015 push 0xD60D0AE
    c.ecx = c.esi;  // 004F701A mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F7021);  // 004F701C call 0x0011DB70
    if (c.eax == 0) {  // 004F7023 jnz 0x004F7032
        Push(c, c.eax);  // 004F7025 push eax
        Push(c, 0xD60D0AEu);  // 004F7026 push 0xD60D0AE
        c.ecx = c.esi;  // 004F702B mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F7032);  // 004F702D call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 004F7032 mov eax, [eax]
    Push(c, c.eax);  // 004F7034 push eax
    c.ecx = c.esp + 0x40u;  // 004F7035 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 004F7039 push ecx
    CallAt(c, R32(0x922B20u), 0x004F7040);  // 004F703A call [0x00922B20]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0xD0u)));  // 004F7040 cvtsi2ss xmm0, [esp+0xD0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 004F7049 mulss xmm0, [0x0083EB24]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004F7051 movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 004F7057 mov edx, [esp+0x18]
    W32(c.esp + 0x20u, c.edx);  // 004F705B mov [esp+0x20], edx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 004F705F movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB34u));  // 004F7065 mulss xmm0, [0x0083EB34]
    Push(c, c.ebx);  // 004F706D push ebx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004F706E movss [esp+0x24], xmm0
    CallAt(c, 0x0011DB20, 0x004F7079);  // 004F7074 call 0x0011DB20
    c.esi = c.eax;  // 004F7079 mov esi, eax
    c.esp = c.esp + 0xCu;  // 004F707B add esp, 0x0C
    if (c.esi == 0) {  // 004F7080 jnz 0x004F7087
        c.esi = 0x922E94u;  // 004F7082 mov esi, 0x922E94
    }
    Push(c, 0x871ACD84u);  // 004F7087 push 0x871ACD84
    c.ecx = c.esi;  // 004F708C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F7093);  // 004F708E call 0x0011DB70
    if (c.eax == 0) {  // 004F7095 jnz 0x004F70B1
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004F7097 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 004F709C mov byte ptr [esp+0x14], al
        c.ecx = R32(c.esp + 0x14u);  // 004F70A0 mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 004F70A4 push ecx
        Push(c, 0x871ACD84u);  // 004F70A5 push 0x871ACD84
        c.ecx = c.esi;  // 004F70AA mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F70B1);  // 004F70AC call 0x0011EA10
    }
    Push(c, c.ebx);  // 004F70B1 push ebx
    W8(c.eax, uint8_t(0x1u));  // 004F70B2 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x004F70BA);  // 004F70B5 call 0x0011DB20
    c.esi = c.eax;  // 004F70BA mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F70BC add esp, 0x04
    if (c.esi == 0) {  // 004F70C1 jnz 0x004F70C8
        c.esi = 0x922E94u;  // 004F70C3 mov esi, 0x922E94
    }
    Push(c, 0xF1FEA246u);  // 004F70C8 push 0xF1FEA246
    c.ecx = c.esi;  // 004F70CD mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F70D4);  // 004F70CF call 0x0011DB70
    if (c.eax == 0) {  // 004F70D6 jnz 0x004F70F3
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 004F70D8 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.edx & 0xFF)));  // 004F70DE mov byte ptr [esp+0x14], dl
        c.eax = R32(c.esp + 0x14u);  // 004F70E2 mov eax, [esp+0x14]
        Push(c, c.eax);  // 004F70E6 push eax
        Push(c, 0xF1FEA246u);  // 004F70E7 push 0xF1FEA246
        c.ecx = c.esi;  // 004F70EC mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F70F3);  // 004F70EE call 0x0011EA10
    }
    Push(c, 0x3F800000u);  // 004F70F3 push 0x3F800000
    W8(c.eax, uint8_t(0x0u));  // 004F70F8 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011E4F0, 0x004F7100);  // 004F70FB call 0x0011E4F0
    Push(c, 0xCu);  // 004F7100 push 0x0C
    CallAt(c, R32(0x922928u), 0x004F7108);  // 004F7102 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 004F7108 add esp, 0x08
    if (c.eax != 0) {  // 004F710D jz 0x004F7121
        W32(c.eax, 0x7F5BA0u);  // 004F710F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F2770u);  // 004F7115 mov dword ptr [eax+0x04], 0x4F2770
        W32(c.eax + 0x8u, c.ebx);  // 004F711C mov [eax+0x08], ebx
        goto loc_004F7123;  // 004F711F jmp 0x004F7123
    }
    c.eax = 0u;  // 004F7121 xor eax, eax
loc_004F7123:
    Push(c, 0x0u);  // 004F7123 push 0x00
    Push(c, c.eax);  // 004F7125 push eax
    Push(c, c.ebx);  // 004F7126 push ebx
    Push(c, 0x0u);  // 004F7127 push 0x00
    Push(c, 0x0u);  // 004F7129 push 0x00
    Push(c, 0x0u);  // 004F712B push 0x00
    CallAt(c, R32(0x92216Cu), 0x004F7133);  // 004F712D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004F7133 add esp, 0x18
loc_004F7136:
    Push(c, c.ebx);  // 004F7136 push ebx
    CallAt(c, 0x0011DB20, 0x004F713C);  // 004F7137 call 0x0011DB20
    c.esi = c.eax;  // 004F713C mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F713E add esp, 0x04
    if (c.esi == 0) {  // 004F7143 jnz 0x004F714A
        c.esi = 0x922E94u;  // 004F7145 mov esi, 0x922E94
    }
    Push(c, 0xF1FEA246u);  // 004F714A push 0xF1FEA246
    c.ecx = c.esi;  // 004F714F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F7156);  // 004F7151 call 0x0011DB70
    if (c.eax == 0) {  // 004F7158 jnz 0x004F7175
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004F715A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.ecx & 0xFF)));  // 004F7160 mov byte ptr [esp+0x14], cl
        c.edx = R32(c.esp + 0x14u);  // 004F7164 mov edx, [esp+0x14]
        Push(c, c.edx);  // 004F7168 push edx
        Push(c, 0xF1FEA246u);  // 004F7169 push 0xF1FEA246
        c.ecx = c.esi;  // 004F716E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F7175);  // 004F7170 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 004F7178 jz 0x004F7189
        Push(c, 0x3F000000u);  // 004F717A push 0x3F000000
        CallAt(c, 0x0011E4F0, 0x004F7184);  // 004F717F call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 004F7184 add esp, 0x04
        goto loc_004F7136;  // 004F7187 jmp 0x004F7136
    }
    Push(c, c.ebx);  // 004F7189 push ebx
    CallAt(c, 0x0011DB20, 0x004F718F);  // 004F718A call 0x0011DB20
    c.esi = c.eax;  // 004F718F mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F7191 add esp, 0x04
    if (c.esi == 0) {  // 004F7196 jnz 0x004F719D
        c.esi = 0x922E94u;  // 004F7198 mov esi, 0x922E94
    }
    Push(c, 0x871ACD84u);  // 004F719D push 0x871ACD84
    c.ecx = c.esi;  // 004F71A2 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F71A9);  // 004F71A4 call 0x0011DB70
    if (c.eax == 0) {  // 004F71AB jnz 0x004F71C7
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004F71AD mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x34u, uint8_t((c.eax & 0xFF)));  // 004F71B2 mov byte ptr [esp+0x34], al
        c.ecx = R32(c.esp + 0x34u);  // 004F71B6 mov ecx, [esp+0x34]
        Push(c, c.ecx);  // 004F71BA push ecx
        Push(c, 0x871ACD84u);  // 004F71BB push 0x871ACD84
        c.ecx = c.esi;  // 004F71C0 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F71C7);  // 004F71C2 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) {  // 004F71CA jnz 0x004F71DE
        Push(c, 0x3F800000u);  // 004F71CC push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x004F71D6);  // 004F71D1 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 004F71D6 add esp, 0x04
        goto loc_004F7136;  // 004F71D9 jmp 0x004F7136
    }
    c.xmm[0] = X86Xmm{};  // 004F71DE xorps xmm0, xmm0
    Push(c, c.ebx);  // 004F71E1 push ebx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004F71E2 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004F71E8 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004F71EE movss [esp+0x34], xmm0
    CallAt(c, 0x0011DB20, 0x004F71F9);  // 004F71F4 call 0x0011DB20
    c.esi = c.eax;  // 004F71F9 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F71FB add esp, 0x04
    if (c.esi == 0) {  // 004F7200 jnz 0x004F7207
        c.esi = 0x922E94u;  // 004F7202 mov esi, 0x922E94
    }
    Push(c, 0xD60D0AEu);  // 004F7207 push 0xD60D0AE
    c.ecx = c.esi;  // 004F720C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F7213);  // 004F720E call 0x0011DB70
    if (c.eax == 0) {  // 004F7215 jnz 0x004F7224
        Push(c, c.eax);  // 004F7217 push eax
        Push(c, 0xD60D0AEu);  // 004F7218 push 0xD60D0AE
        c.ecx = c.esi;  // 004F721D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F7224);  // 004F721F call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 004F7224 mov eax, [eax]
    c.edx = c.esp + 0x28u;  // 004F7226 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004F722A push edx
    Push(c, c.eax);  // 004F722B push eax
    Push(c, c.ebx);  // 004F722C push ebx
    CallAt(c, R32(0x9228CCu), 0x004F7233);  // 004F722D call [0x009228CC]
    Push(c, 0x64u);  // 004F7233 push 0x64
    CallAt(c, R32(0x92222Cu), 0x004F723B);  // 004F7235 call [0x0092222C]
    c.esp = c.esp + 0x10u;  // 004F723B add esp, 0x10
    ua = c.eax; ub = 0x32u;
    Push(c, c.ebx);  // 004F7241 push ebx
    if (int32_t(ua) < int32_t(ub)) {  // 004F7242 jnl 0x004F727A
        c.ecx = c.esp + 0x7Cu;  // 004F7244 lea ecx, [esp+0x7C]
        Push(c, c.ecx);  // 004F7248 push ecx
        CallAt(c, R32(0x922B20u), 0x004F724F);  // 004F7249 call [0x00922B20]
        c.edx = R32(c.eax);  // 004F724F mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 004F7251 mov ecx, [eax+0x04]
        W32(c.esp + 0x24u, c.edx);  // 004F7254 mov [esp+0x24], edx
        c.edx = R32(c.eax + 0x8u);  // 004F7258 mov edx, [eax+0x08]
        c.eax = R32(c.esp + 0x18u);  // 004F725B mov eax, [esp+0x18]
        Push(c, c.eax);  // 004F725F push eax
        W32(c.esp + 0x2Cu, c.ecx);  // 004F7260 mov [esp+0x2C], ecx
        W32(c.esp + 0x30u, c.edx);  // 004F7264 mov [esp+0x30], edx
        CallAt(c, R32(0x922230u), 0x004F726E);  // 004F7268 call [0x00922230]
        { uint32_t ea = (uint32_t)(c.esp + 0x28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F726E fadd [esp+0x28]
        { uint32_t ea = (uint32_t)(0x83EBE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F7272 fadd [0x0083EBE8]
        goto loc_004F72B4;  // 004F7278 jmp 0x004F72B4
    }
    c.ecx = c.esp + 0xA0u;  // 004F727A lea ecx, [esp+0xA0]
    Push(c, c.ecx);  // 004F7281 push ecx
    CallAt(c, R32(0x922B20u), 0x004F7288);  // 004F7282 call [0x00922B20]
    c.edx = R32(c.eax);  // 004F7288 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 004F728A mov ecx, [eax+0x04]
    W32(c.esp + 0x74u, c.edx);  // 004F728D mov [esp+0x74], edx
    c.edx = R32(c.eax + 0x8u);  // 004F7291 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x20u);  // 004F7294 mov eax, [esp+0x20]
    Push(c, c.eax);  // 004F7298 push eax
    W32(c.esp + 0x7Cu, c.ecx);  // 004F7299 mov [esp+0x7C], ecx
    W32(c.esp + 0x80u, c.edx);  // 004F729D mov [esp+0x80], edx
    CallAt(c, R32(0x922230u), 0x004F72AA);  // 004F72A4 call [0x00922230]
    { uint32_t ea = (uint32_t)(c.esp + 0x78u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F72AA fadd [esp+0x78]
    { uint32_t ea = (uint32_t)(0x83EBE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F72AE fsub [0x0083EBE8]
loc_004F72B4:
    c.esp = c.esp + 0xCu;  // 004F72B4 add esp, 0x0C
    CallAt(c, 0x001F0BF4, 0x004F72BC);  // 004F72B7 call 0x001F0BF4
    Push(c, 0x64u);  // 004F72BC push 0x64
    c.ebp = c.eax;  // 004F72BE mov ebp, eax
    CallAt(c, R32(0x92222Cu), 0x004F72C6);  // 004F72C0 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 004F72C6 add esp, 0x04
    ua = c.eax; ub = 0x32u;
    Push(c, c.ebx);  // 004F72CC push ebx
    if (int32_t(ua) < int32_t(ub)) {  // 004F72CD jnl 0x004F7308
        c.ecx = c.esp + 0x88u;  // 004F72CF lea ecx, [esp+0x88]
        Push(c, c.ecx);  // 004F72D6 push ecx
        CallAt(c, R32(0x922B20u), 0x004F72DD);  // 004F72D7 call [0x00922B20]
        c.edx = R32(c.eax);  // 004F72DD mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 004F72DF mov ecx, [eax+0x04]
        W32(c.esp + 0x50u, c.edx);  // 004F72E2 mov [esp+0x50], edx
        c.edx = R32(c.eax + 0x8u);  // 004F72E6 mov edx, [eax+0x08]
        c.eax = R32(c.esp + 0x18u);  // 004F72E9 mov eax, [esp+0x18]
        Push(c, c.eax);  // 004F72ED push eax
        W32(c.esp + 0x58u, c.ecx);  // 004F72EE mov [esp+0x58], ecx
        W32(c.esp + 0x5Cu, c.edx);  // 004F72F2 mov [esp+0x5C], edx
        CallAt(c, R32(0x922230u), 0x004F72FC);  // 004F72F6 call [0x00922230]
        { uint32_t ea = (uint32_t)(c.esp + 0x58u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F72FC fadd [esp+0x58]
        { uint32_t ea = (uint32_t)(0x83EBE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F7300 fadd [0x0083EBE8]
        goto loc_004F733F;  // 004F7306 jmp 0x004F733F
    }
    c.ecx = c.esp + 0x94u;  // 004F7308 lea ecx, [esp+0x94]
    Push(c, c.ecx);  // 004F730F push ecx
    CallAt(c, R32(0x922B20u), 0x004F7316);  // 004F7310 call [0x00922B20]
    c.edx = R32(c.eax);  // 004F7316 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 004F7318 mov ecx, [eax+0x04]
    W32(c.esp + 0x68u, c.edx);  // 004F731B mov [esp+0x68], edx
    c.edx = R32(c.eax + 0x8u);  // 004F731F mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x20u);  // 004F7322 mov eax, [esp+0x20]
    Push(c, c.eax);  // 004F7326 push eax
    W32(c.esp + 0x70u, c.ecx);  // 004F7327 mov [esp+0x70], ecx
    W32(c.esp + 0x74u, c.edx);  // 004F732B mov [esp+0x74], edx
    CallAt(c, R32(0x922230u), 0x004F7335);  // 004F732F call [0x00922230]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F7335 fadd [esp+0x70]
    { uint32_t ea = (uint32_t)(0x83EBE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F7339 fsub [0x0083EBE8]
loc_004F733F:
    c.esp = c.esp + 0xCu;  // 004F733F add esp, 0x0C
    CallAt(c, 0x001F0BF4, 0x004F7347);  // 004F7342 call 0x001F0BF4
    Push(c, c.ebx);  // 004F7347 push ebx
    c.edi = c.eax;  // 004F7348 mov edi, eax
    CallAt(c, 0x0011DB20, 0x004F734F);  // 004F734A call 0x0011DB20
    c.esi = c.eax;  // 004F734F mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F7351 add esp, 0x04
    if (c.esi == 0) {  // 004F7356 jnz 0x004F735D
        c.esi = 0x922E94u;  // 004F7358 mov esi, 0x922E94
    }
    Push(c, 0xD60D0AEu);  // 004F735D push 0xD60D0AE
    c.ecx = c.esi;  // 004F7362 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F7369);  // 004F7364 call 0x0011DB70
    if (c.eax == 0) {  // 004F736B jnz 0x004F737A
        Push(c, c.eax);  // 004F736D push eax
        Push(c, 0xD60D0AEu);  // 004F736E push 0xD60D0AE
        c.ecx = c.esi;  // 004F7373 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F737A);  // 004F7375 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 004F737A mov ecx, [eax]
    Push(c, c.ecx);  // 004F737C push ecx
    c.edx = c.esp + 0xACu;  // 004F737D lea edx, [esp+0xAC]
    Push(c, c.edx);  // 004F7384 push edx
    CallAt(c, R32(0x922B20u), 0x004F738B);  // 004F7385 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004F738B mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004F738D mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F7390 mov eax, [eax+0x08]
    c.xmm[0].f[0] = float(int32_t(c.ebp));  // 004F7393 cvtsi2ss xmm0, ebp
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004F7397 movss [esp+0x44], xmm0
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 004F739D cvtsi2ss xmm0, edi
    W32(c.esp + 0x64u, c.eax);  // 004F73A1 mov [esp+0x64], eax
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004F73A5 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 004F73AB movss xmm0, dword ptr [esp+0x64]
    Push(c, c.ebx);  // 004F73B1 push ebx
    W32(c.esp + 0x60u, c.ecx);  // 004F73B2 mov [esp+0x60], ecx
    W32(c.esp + 0x64u, c.edx);  // 004F73B6 mov [esp+0x64], edx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004F73BA movss [esp+0x50], xmm0
    CallAt(c, 0x0011DB20, 0x004F73C5);  // 004F73C0 call 0x0011DB20
    c.esi = c.eax;  // 004F73C5 mov esi, eax
    c.esp = c.esp + 0xCu;  // 004F73C7 add esp, 0x0C
    if (c.esi == 0) {  // 004F73CC jnz 0x004F73D3
        c.esi = 0x922E94u;  // 004F73CE mov esi, 0x922E94
    }
    Push(c, 0xD60D0AEu);  // 004F73D3 push 0xD60D0AE
    c.ecx = c.esi;  // 004F73D8 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F73DF);  // 004F73DA call 0x0011DB70
    if (c.eax == 0) {  // 004F73E1 jnz 0x004F73F0
        Push(c, c.eax);  // 004F73E3 push eax
        Push(c, 0xD60D0AEu);  // 004F73E4 push 0xD60D0AE
        c.ecx = c.esi;  // 004F73E9 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F73F0);  // 004F73EB call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 004F73F0 mov edx, [eax]
    Push(c, 0x0u);  // 004F73F2 push 0x00
    Push(c, 0x0u);  // 004F73F4 push 0x00
    Push(c, 0x40400000u);  // 004F73F6 push 0x40400000
    c.ecx = c.esp + 0x48u;  // 004F73FB lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 004F73FF push ecx
    Push(c, c.edx);  // 004F7400 push edx
    CallAt(c, R32(0x922794u), 0x004F7407);  // 004F7401 call [0x00922794]
    c.esp = c.esp + 0x14u;  // 004F7407 add esp, 0x14
    c.ebx = c.ebx;  // 004F740A lea ebx, [ebx]
loc_004F7410:
    Push(c, c.ebx);  // 004F7410 push ebx
    CallAt(c, 0x0011DB20, 0x004F7416);  // 004F7411 call 0x0011DB20
    c.esi = c.eax;  // 004F7416 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004F7418 add esp, 0x04
    if (c.esi == 0) {  // 004F741D jnz 0x004F7424
        c.esi = 0x922E94u;  // 004F741F mov esi, 0x922E94
    }
    Push(c, 0xF1FEA246u);  // 004F7424 push 0xF1FEA246
    c.ecx = c.esi;  // 004F7429 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004F7430);  // 004F742B call 0x0011DB70
    if (c.eax == 0) {  // 004F7432 jnz 0x004F744E
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004F7434 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x38u, uint8_t((c.eax & 0xFF)));  // 004F7439 mov byte ptr [esp+0x38], al
        c.ecx = R32(c.esp + 0x38u);  // 004F743D mov ecx, [esp+0x38]
        Push(c, c.ecx);  // 004F7441 push ecx
        Push(c, 0xF1FEA246u);  // 004F7442 push 0xF1FEA246
        c.ecx = c.esi;  // 004F7447 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004F744E);  // 004F7449 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 004F7451 jz 0x004F7462
        Push(c, 0x3F800000u);  // 004F7453 push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x004F745D);  // 004F7458 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 004F745D add esp, 0x04
        goto loc_004F7410;  // 004F7460 jmp 0x004F7410
    }
    Push(c, 0x64u);  // 004F7462 push 0x64
    CallAt(c, R32(0x92222Cu), 0x004F746A);  // 004F7464 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 004F746A add esp, 0x04
    if (int32_t(c.eax) >= int32_t(0x50u)) goto loc_004F7136;  // 004F7470 jnl 0x004F7136
    Push(c, 0x40400000u);  // 004F7476 push 0x40400000
    CallAt(c, R32(0x922230u), 0x004F7481);  // 004F747B call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F7481 fadd [0x0083EB24]
    FstpF(c, c.esp);  // 004F7487 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004F748F);  // 004F748A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004F748F add esp, 0x04
    goto loc_004F7136;  // 004F7492 jmp 0x004F7136
}

// BroLvl_kasserine_pass_TankHatchSpawner (004FAB60): calls ScrField_Default_86550BE, BroLvl_kasspass_CopyEntry, Scr_GetEntArray ("tankspawner"), DynArray_Resize (3 times), the script interface's Scr_RandomInt (3 times), the script interface's Scr_RandomFloat (2 times), Scr_WaitTill, ScrField_IsSet_C54B0523, ScrField_Default_86550BE, the script interface's GScr_GetTagOrigin ("tag_hatch"), the script interface's GScr_GetTagAngles ("tag_hatch"), the script interface's GScr_GetAI ("axis"), the script interface's Scr_RandomInt, the script interface's 0x176B0, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_SetOrigin, the script interface's ScrIface_Alloc, BroLvl_kasspass_ClearEntries, the script interface's Scr_CreateThread, Scr_Wait, the script interface's Scr_QueueNotify, Scr_Free (2 times) (notify hashes 0xFFFFFFFF, 0x3F800000, 0x41200000, 0x9D03D3CF); sets to 1 the byte +0xC4 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_pass_TankHatchSpawner(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004FAB60 push 0xFFFFFFFF
    Push(c, 0x346A88u);  // 004FAB62 push 0x346A88
    c.eax = R32(c.fs_base);  // 004FAB67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FAB6D push eax
    W32(c.fs_base, c.esp);  // 004FAB6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x9Cu;  // 004FAB75 sub esp, 0x9C
    Push(c, c.ebx);  // 004FAB7B push ebx
    Push(c, c.ebp);  // 004FAB7C push ebp
    c.ebp = R32(c.esp + 0xB8u);  // 004FAB7D mov ebp, [esp+0xB8]
    Push(c, c.esi);  // 004FAB84 push esi
    Push(c, c.edi);  // 004FAB85 push edi
    Push(c, c.ecx);  // 004FAB86 push ecx
    c.eax = c.esp;  // 004FAB87 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004FAB89 mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 004FAB8D mov [eax], ebp
    CallAt(c, 0x0012EC70, 0x004FAB94);  // 004FAB8F call 0x0012EC70
    c.esp = c.esp + 0x4u;  // 004FAB94 add esp, 0x04
    c.ecx = c.esp + 0x4Cu;  // 004FAB97 lea ecx, [esp+0x4C]
    W32(c.eax, 0x1u);  // 004FAB9B mov dword ptr [eax], 0x01
    CallAt(c, 0x0052C510, 0x004FABA6);  // 004FABA1 call 0x0052C510
    c.esi = 0u;  // 004FABA6 xor esi, esi
    W32(c.esp + 0x18u, c.esi);  // 004FABA8 mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.esi);  // 004FABAC mov [esp+0x1C], esi
    W32(c.esp + 0x20u, c.esi);  // 004FABB0 mov [esp+0x20], esi
    Push(c, 0x8007D0u);  // 004FABB4 push 0x8007D0
    c.ecx = c.esp + 0x14u;  // 004FABB9 lea ecx, [esp+0x14]
    W32(c.esp + 0xB8u, c.esi);  // 004FABBD mov [esp+0xB8], esi
    CallAt(c, 0x0011EB50, 0x004FABC9);  // 004FABC4 call 0x0011EB50
    Push(c, c.esi);  // 004FABC9 push esi
    c.ecx = c.esp + 0x1Cu;  // 004FABCA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004FABCE push ecx
    c.eax = 0xD786B4Cu;  // 004FABCF mov eax, 0xD786B4C
    Push(c, c.eax);  // 004FABD4 push eax
    c.edx = c.esp + 0x1Cu;  // 004FABD5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004FABD9 push edx
    W8(c.esp + 0xC4u, uint8_t(0x1u));  // 004FABDA mov byte ptr [esp+0xC4], 0x01
    CallAt(c, 0x0011F5D0, 0x004FABE7);  // 004FABE2 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004FABE7 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004FABEA lea ecx, [esp+0x10]
    W8(c.esp + 0xB4u, uint8_t(0x0u));  // 004FABEE mov byte ptr [esp+0xB4], 0x00
    CallAt(c, 0x0011D640, 0x004FABFB);  // 004FABF6 call 0x0011D640
    if (R32(c.esp + 0x20u) <= c.esi) {  // 004FABFF jnbe 0x004FAC0E
        Push(c, 0x4u);  // 004FAC01 push 0x04
        Push(c, 0x1u);  // 004FAC03 push 0x01
        c.ecx = c.esp + 0x20u;  // 004FAC05 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x004FAC0E);  // 004FAC09 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x18u);  // 004FAC0E mov eax, [esp+0x18]
    c.ecx = R32(c.eax);  // 004FAC12 mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 004FAC14 mov [esp+0x50], ecx
    if (R32(c.esp + 0x20u) <= 0x1u) {  // 004FAC1D jnbe 0x004FAC30
        Push(c, 0x5u);  // 004FAC1F push 0x05
        Push(c, 0x2u);  // 004FAC21 push 0x02
        c.ecx = c.esp + 0x20u;  // 004FAC23 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x004FAC2C);  // 004FAC27 call 0x00015A90
        c.eax = R32(c.esp + 0x18u);  // 004FAC2C mov eax, [esp+0x18]
    }
    ua = R32(c.esp + 0x20u); ub = 0x2u;
    c.edx = R32(c.eax + 0x4u);  // 004FAC35 mov edx, [eax+0x04]
    W32(c.esp + 0x64u, c.edx);  // 004FAC38 mov [esp+0x64], edx
    if (ua <= ub) {  // 004FAC3C jnbe 0x004FAC4F
        Push(c, 0x6u);  // 004FAC3E push 0x06
        Push(c, 0x3u);  // 004FAC40 push 0x03
        c.ecx = c.esp + 0x20u;  // 004FAC42 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x004FAC4B);  // 004FAC46 call 0x00015A90
        c.eax = R32(c.esp + 0x18u);  // 004FAC4B mov eax, [esp+0x18]
    }
    c.ecx = R32(0x8CD3E0u);  // 004FAC4F mov ecx, [0x008CD3E0]
    c.edx = R32(0x8CD3C8u);  // 004FAC55 mov edx, [0x008CD3C8]
    c.eax = c.eax + 0x8u;  // 004FAC5B add eax, 0x08
    c.eax = R32(c.eax);  // 004FAC5E mov eax, [eax]
    W32(c.esp + 0x78u, c.eax);  // 004FAC60 mov [esp+0x78], eax
    c.eax = R32(0x8CD3B0u);  // 004FAC64 mov eax, [0x008CD3B0]
    W32(c.esp + 0x54u, c.ecx);  // 004FAC69 mov [esp+0x54], ecx
    c.ecx = R32(0x8CD3ECu);  // 004FAC6D mov ecx, [0x008CD3EC]
    W32(c.esp + 0x68u, c.edx);  // 004FAC73 mov [esp+0x68], edx
    c.edx = R32(0x8CD3D4u);  // 004FAC77 mov edx, [0x008CD3D4]
    W32(c.esp + 0x7Cu, c.eax);  // 004FAC7D mov [esp+0x7C], eax
    c.eax = R32(0x8CD3BCu);  // 004FAC81 mov eax, [0x008CD3BC]
    Push(c, 0x2u);  // 004FAC86 push 0x02
    W32(c.esp + 0x5Cu, c.ecx);  // 004FAC88 mov [esp+0x5C], ecx
    W32(c.esp + 0x70u, c.edx);  // 004FAC8C mov [esp+0x70], edx
    W32(c.esp + 0x84u, c.eax);  // 004FAC90 mov [esp+0x84], eax
    CallAt(c, R32(0x92222Cu), 0x004FAC9D);  // 004FAC97 call [0x0092222C]
    c.eax = c.eax - 1u;  // 004FAC9D dec eax
    Push(c, 0x2u);  // 004FAC9E push 0x02
    W32(c.esp + 0x64u, c.eax);  // 004FACA0 mov [esp+0x64], eax
    CallAt(c, R32(0x92222Cu), 0x004FACAA);  // 004FACA4 call [0x0092222C]
    c.eax = c.eax - 1u;  // 004FACAA dec eax
    Push(c, 0x2u);  // 004FACAB push 0x02
    W32(c.esp + 0x7Cu, c.eax);  // 004FACAD mov [esp+0x7C], eax
    CallAt(c, R32(0x92222Cu), 0x004FACB7);  // 004FACB1 call [0x0092222C]
    c.xmm[0] = X86Xmm{};  // 004FACB7 xorps xmm0, xmm0
    c.eax = c.eax - 1u;  // 004FACBA dec eax
    Push(c, 0x3F800000u);  // 004FACBB push 0x3F800000
    W32(c.esp + 0x94u, c.eax);  // 004FACC0 mov [esp+0x94], eax
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 004FACC7 movss [esp+0x70], xmm0
    CallAt(c, R32(0x922230u), 0x004FACD3);  // 004FACCD call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004FACD3 fadd [0x0083EBA8]
    Push(c, 0x3F800000u);  // 004FACD9 push 0x3F800000
    FstpF(c, c.esp + 0x88u);  // 004FACDE fstp [esp+0x88]
    CallAt(c, R32(0x922230u), 0x004FACEB);  // 004FACE5 call [0x00922230]
    c.ecx = R32(c.esp + 0x88u);  // 004FACEB mov ecx, [esp+0x88]
    c.esp = c.esp + 0x14u;  // 004FACF2 add esp, 0x14
    c.eax = 0x84785EA9u;  // 004FACF5 mov eax, 0x84785EA9
    Push(c, c.eax);  // 004FACFA push eax
    Push(c, c.ecx);  // 004FACFB push ecx
    FstpF(c, c.esp + 0x1Cu);  // 004FACFC fstp [esp+0x1C]
    W32(c.esp + 0x18u, c.ecx);  // 004FAD00 mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 004FAD04 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 004FAD0A addss xmm0, [esp+0x1C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBA8u));  // 004FAD10 addss xmm0, [0x0083EBA8]
    c.eax = c.esp;  // 004FAD18 mov eax, esp
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 004FAD1A movss [esp+0x90], xmm0
    W32(c.esp + 0x1Cu, c.esp);  // 004FAD23 mov [esp+0x1C], esp
    W32(c.eax, c.ebp);  // 004FAD27 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x004FAD2E);  // 004FAD29 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 004FAD2E add esp, 0x04
    c.eax = c.esp;  // 004FAD31 mov eax, esp
    c.edx = c.esp + 0x2Bu;  // 004FAD33 lea edx, [esp+0x2B]
    W32(c.esp + 0x18u, c.esp);  // 004FAD37 mov [esp+0x18], esp
    Push(c, c.edx);  // 004FAD3B push edx
    W32(c.eax, c.ebp);  // 004FAD3C mov [eax], ebp
    CallAt(c, 0x0012F0C0, 0x004FAD43);  // 004FAD3E call 0x0012F0C0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004FAD43 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 004FAD45 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 004FAD4A jz 0x004FAD6A
        Push(c, c.ecx);  // 004FAD4C push ecx
        c.eax = c.esp;  // 004FAD4D mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004FAD4F mov [esp+0x18], esp
        W32(c.eax, c.ebp);  // 004FAD53 mov [eax], ebp
        CallAt(c, 0x0012EC70, 0x004FAD5A);  // 004FAD55 call 0x0012EC70
        W32(c.eax, c.esi);  // 004FAD5A mov [eax], esi
        c.eax = R32(c.esp + 0x1Cu);  // 004FAD5C mov eax, [esp+0x1C]
        c.esp = c.esp + 0x4u;  // 004FAD60 add esp, 0x04
        zf = c.eax == c.esi;  // 004FAD63 cmp eax, esi
        goto loc_004FB03B;  // 004FAD65 jmp 0x004FB03B
    }
    Push(c, 0x8007C4u);  // 004FAD6A push 0x8007C4
    c.ecx = c.esp + 0x14u;  // 004FAD6F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004FAD78);  // 004FAD73 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004FAD78 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x10u;  // 004FAD80 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004FAD84 push eax
    c.ecx = c.esp + 0x2Cu;  // 004FAD85 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004FAD89 push ecx
    Push(c, c.ebp);  // 004FAD8A push ebp
    W8(c.esp + 0xC0u, uint8_t(0x2u));  // 004FAD8B mov byte ptr [esp+0xC0], 0x02
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004FAD93 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004FAD99 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004FAD9F movss [esp+0x3C], xmm0
    CallAt(c, R32(0x92261Cu), 0x004FADAB);  // 004FADA5 call [0x0092261C]
    c.esp = c.esp + 0xCu;  // 004FADAB add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004FADAE lea ecx, [esp+0x10]
    W8(c.esp + 0xB4u, uint8_t(0x0u));  // 004FADB2 mov byte ptr [esp+0xB4], 0x00
    CallAt(c, 0x0011D640, 0x004FADBF);  // 004FADBA call 0x0011D640
    Push(c, 0x8007C4u);  // 004FADBF push 0x8007C4
    c.ecx = c.esp + 0x14u;  // 004FADC4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004FADCD);  // 004FADC8 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004FADCD movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x10u;  // 004FADD5 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004FADD9 push edx
    c.eax = c.esp + 0x38u;  // 004FADDA lea eax, [esp+0x38]
    Push(c, c.eax);  // 004FADDE push eax
    Push(c, c.ebp);  // 004FADDF push ebp
    W8(c.esp + 0xC0u, uint8_t(0x3u));  // 004FADE0 mov byte ptr [esp+0xC0], 0x03
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004FADE8 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004FADEE movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004FADF4 movss [esp+0x48], xmm0
    CallAt(c, R32(0x922620u), 0x004FAE00);  // 004FADFA call [0x00922620]
    c.esp = c.esp + 0xCu;  // 004FAE00 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004FAE03 lea ecx, [esp+0x10]
    W8(c.esp + 0xB4u, uint8_t(0x0u));  // 004FAE07 mov byte ptr [esp+0xB4], 0x00
    CallAt(c, 0x0011D640, 0x004FAE14);  // 004FAE0F call 0x0011D640
    W32(c.esp + 0x40u, c.esi);  // 004FAE14 mov [esp+0x40], esi
    W32(c.esp + 0x44u, c.esi);  // 004FAE18 mov [esp+0x44], esi
    W32(c.esp + 0x48u, c.esi);  // 004FAE1C mov [esp+0x48], esi
    c.edi = R32(c.esp + 0x4Cu);  // 004FAE20 mov edi, [esp+0x4C]
    c.ebx = 0u;  // 004FAE24 xor ebx, ebx
    SetLow8(c.ebx, (int32_t(c.edi) > int32_t(c.esi)) ? 1u : 0u);  // 004FAE28 setnle bl
    W8(c.esp + 0xB4u, uint8_t(0x4u));  // 004FAE2B mov byte ptr [esp+0xB4], 0x04
    if (c.ebx == 0) goto loc_004FAEA7;  // 004FAE35 jz 0x004FAEA7
    goto loc_004FAE40;  // 004FAE37 jmp 0x004FAE40
loc_004FAE40:
    Push(c, 0x83208Cu);  // 004FAE40 push 0x83208C
    c.ecx = c.esp + 0x14u;  // 004FAE45 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004FAE4E);  // 004FAE49 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 004FAE4E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004FAE52 push ecx
    c.edx = c.esp + 0x44u;  // 004FAE53 lea edx, [esp+0x44]
    Push(c, c.edx);  // 004FAE57 push edx
    W8(c.esp + 0xBCu, uint8_t(0x5u));  // 004FAE58 mov byte ptr [esp+0xBC], 0x05
    CallAt(c, R32(0x9223D0u), 0x004FAE66);  // 004FAE60 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 004FAE66 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004FAE69 lea ecx, [esp+0x10]
    W8(c.esp + 0xB4u, uint8_t(0x4u));  // 004FAE6D mov byte ptr [esp+0xB4], 0x04
    CallAt(c, 0x0011D640, 0x004FAE7A);  // 004FAE75 call 0x0011D640
    if (int32_t(R32(c.esp + 0x48u)) > int32_t(0xAu)) {  // 004FAE7F jle 0x004FAE8B
        W32(c.esp + 0x5Cu, 0x1u);  // 004FAE81 mov dword ptr [esp+0x5C], 0x01
        goto loc_004FAE9B;  // 004FAE89 jmp 0x004FAE9B
    }
    Push(c, 0x2u);  // 004FAE8B push 0x02
    CallAt(c, R32(0x92222Cu), 0x004FAE93);  // 004FAE8D call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 004FAE93 add esp, 0x04
    c.eax = c.eax - 1u;  // 004FAE96 dec eax
    W32(c.esp + 0x5Cu, c.eax);  // 004FAE97 mov [esp+0x5C], eax
loc_004FAE9B:
    c.esi = c.esi + 1u;  // 004FAE9B inc esi
    c.eax = 0u;  // 004FAE9C xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 004FAEA0 setl al
    if (c.eax != 0) goto loc_004FAE40;  // 004FAEA5 jnz 0x004FAE40
loc_004FAEA7:
    c.eax = R32(c.esp + 0x50u);  // 004FAEA7 mov eax, [esp+0x50]
    Push(c, c.eax);  // 004FAEAB push eax
    CallAt(c, R32(0x922214u), 0x004FAEB2);  // 004FAEAC call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004FAEB2 add esp, 0x04
    if (c.eax == 0) {  // 004FAEB7 jnz 0x004FAECD
        c.eax = 0x1u;  // 004FAEB9 mov eax, 0x01
        W32(c.esp + 0x5Cu, c.eax);  // 004FAEBE mov [esp+0x5C], eax
        W32(c.esp + 0x70u, c.eax);  // 004FAEC2 mov [esp+0x70], eax
        W32(c.esp + 0x84u, c.eax);  // 004FAEC6 mov [esp+0x84], eax
    }
    c.edi = 0u;  // 004FAECD xor edi, edi
    if (c.ebx == 0) goto loc_004FB003;  // 004FAED1 jz 0x004FB003
    c.ebx = R32(c.esp + 0xBCu);  // 004FAED7 mov ebx, [esp+0xBC]
    c.esi = c.esp + 0x50u;  // 004FAEDE lea esi, [esp+0x50]
    W32(c.esp + 0x10u, c.esi);  // 004FAEE2 mov [esp+0x10], esi
    goto loc_004FAEF0;  // 004FAEE6 jmp 0x004FAEF0
loc_004FAEE8:
    c.esi = R32(c.esp + 0x10u);  // 004FAEE8 mov esi, [esp+0x10]
    c.esp = c.esp;  // 004FAEEC lea esp, [esp]
loc_004FAEF0:
    ua = c.edi; ub = 0x4u;
    c.eax = c.esi;  // 004FAEF3 mov eax, esi
    if (ua >= ub) {  // 004FAEF5 jb 0x004FAEFE
        c.eax = c.esp + 0x8Cu;  // 004FAEF7 lea eax, [esp+0x8C]
    }
    c.ecx = R32(c.eax);  // 004FAEFE mov ecx, [eax]
    Push(c, c.ecx);  // 004FAF00 push ecx
    CallAt(c, R32(0x922214u), 0x004FAF07);  // 004FAF01 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004FAF07 add esp, 0x04
    if (c.eax != 0) {  // 004FAF0C jz 0x004FAF68
        ua = c.edi; ub = 0x4u;
        c.eax = c.esi;  // 004FAF11 mov eax, esi
        if (ua >= ub) {  // 004FAF13 jb 0x004FAF1C
            c.eax = c.esp + 0x8Cu;  // 004FAF15 lea eax, [esp+0x8C]
        }
        c.edx = R32(c.eax);  // 004FAF1C mov edx, [eax]
        Push(c, 0x1u);  // 004FAF1E push 0x01
        Push(c, c.edx);  // 004FAF20 push edx
        CallAt(c, R32(0x922B8Cu), 0x004FAF27);  // 004FAF21 call [0x00922B8C]
        c.eax = c.esp + 0xA8u;  // 004FAF27 lea eax, [esp+0xA8]
        Push(c, c.ebp);  // 004FAF2E push ebp
        Push(c, c.eax);  // 004FAF2F push eax
        CallAt(c, R32(0x922B20u), 0x004FAF36);  // 004FAF30 call [0x00922B20]
        c.esp = c.esp + 0x10u;  // 004FAF36 add esp, 0x10
        ua = c.edi; ub = 0x4u;
        c.ecx = c.esi;  // 004FAF3C mov ecx, esi
        if (ua >= ub) {  // 004FAF3E jb 0x004FAF47
            c.ecx = c.esp + 0x8Cu;  // 004FAF40 lea ecx, [esp+0x8C]
        }
        c.esi = R32(c.eax);  // 004FAF47 mov esi, [eax]
        c.ecx = R32(c.ecx);  // 004FAF49 mov ecx, [ecx]
        c.esp = c.esp - 0xCu;  // 004FAF4B sub esp, 0x0C
        c.edx = c.esp;  // 004FAF4E mov edx, esp
        W32(c.edx, c.esi);  // 004FAF50 mov [edx], esi
        c.esi = R32(c.eax + 0x4u);  // 004FAF52 mov esi, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 004FAF55 mov eax, [eax+0x08]
        W32(c.edx + 0x4u, c.esi);  // 004FAF58 mov [edx+0x04], esi
        Push(c, c.ecx);  // 004FAF5B push ecx
        W32(c.edx + 0x8u, c.eax);  // 004FAF5C mov [edx+0x08], eax
        CallAt(c, R32(0x922B24u), 0x004FAF65);  // 004FAF5F call [0x00922B24]
        c.esp = c.esp + 0x10u;  // 004FAF65 add esp, 0x10
    }
    Push(c, 0x80u);  // 004FAF68 push 0x80
    CallAt(c, R32(0x922928u), 0x004FAF73);  // 004FAF6D call [0x00922928]
    c.esi = c.eax;  // 004FAF73 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004FAF75 add esp, 0x04
    if (c.esi != 0) {  // 004FAF7A jz 0x004FAFCF
        c.edx = c.esp + 0x4Cu;  // 004FAF7C lea edx, [esp+0x4C]
        W32(c.esi, 0x8000CCu);  // 004FAF80 mov dword ptr [esi], 0x8000CC
        W32(c.esi + 0x4u, 0x4F3B00u);  // 004FAF86 mov dword ptr [esi+0x04], 0x4F3B00
        Push(c, c.edx);  // 004FAF8D push edx
        c.ecx = c.esi + 0xCu;  // 004FAF8E lea ecx, [esi+0x0C]
        W32(c.esi + 0x8u, c.ebx);  // 004FAF91 mov [esi+0x08], ebx
        CallAt(c, 0x0052C680, 0x004FAF99);  // 004FAF94 call 0x0052C680
        c.ecx = R32(c.esp + 0x28u);  // 004FAF99 mov ecx, [esp+0x28]
        c.edx = R32(c.esp + 0x2Cu);  // 004FAF9D mov edx, [esp+0x2C]
        c.eax = c.esi + 0x68u;  // 004FAFA1 lea eax, [esi+0x68]
        W32(c.esi + 0x60u, c.edi);  // 004FAFA4 mov [esi+0x60], edi
        W32(c.esi + 0x64u, c.ebp);  // 004FAFA7 mov [esi+0x64], ebp
        W32(c.eax, c.ecx);  // 004FAFAA mov [eax], ecx
        c.ecx = R32(c.esp + 0x30u);  // 004FAFAC mov ecx, [esp+0x30]
        W32(c.eax + 0x4u, c.edx);  // 004FAFB0 mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.ecx);  // 004FAFB3 mov [eax+0x08], ecx
        c.eax = R32(c.esp + 0x34u);  // 004FAFB6 mov eax, [esp+0x34]
        c.ecx = R32(c.esp + 0x38u);  // 004FAFBA mov ecx, [esp+0x38]
        c.edx = c.esi + 0x74u;  // 004FAFBE lea edx, [esi+0x74]
        W32(c.edx, c.eax);  // 004FAFC1 mov [edx], eax
        c.eax = R32(c.esp + 0x3Cu);  // 004FAFC3 mov eax, [esp+0x3C]
        W32(c.edx + 0x4u, c.ecx);  // 004FAFC7 mov [edx+0x04], ecx
        W32(c.edx + 0x8u, c.eax);  // 004FAFCA mov [edx+0x08], eax
        goto loc_004FAFD1;  // 004FAFCD jmp 0x004FAFD1
    }
    c.esi = 0u;  // 004FAFCF xor esi, esi
loc_004FAFD1:
    Push(c, 0x0u);  // 004FAFD1 push 0x00
    Push(c, c.esi);  // 004FAFD3 push esi
    Push(c, c.ebx);  // 004FAFD4 push ebx
    Push(c, 0x0u);  // 004FAFD5 push 0x00
    Push(c, 0x0u);  // 004FAFD7 push 0x00
    Push(c, 0x0u);  // 004FAFD9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004FAFE1);  // 004FAFDB call [0x0092216C]
    c.esi = R32(c.esp + 0x28u);  // 004FAFE1 mov esi, [esp+0x28]
    c.edx = R32(c.esp + 0x64u);  // 004FAFE5 mov edx, [esp+0x64]
    c.esp = c.esp + 0x18u;  // 004FAFE9 add esp, 0x18
    c.edi = c.edi + 1u;  // 004FAFEC inc edi
    c.esi = c.esi + 0x14u;  // 004FAFED add esi, 0x14
    c.eax = 0u;  // 004FAFF0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.edx)) ? 1u : 0u);  // 004FAFF4 setl al
    W32(c.esp + 0x10u, c.esi);  // 004FAFF7 mov [esp+0x10], esi
    if (c.eax != 0) goto loc_004FAEE8;  // 004FAFFD jnz 0x004FAEE8
loc_004FB003:
    Push(c, 0x41200000u);  // 004FB003 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x004FB00D);  // 004FB008 call 0x0011E4F0
    Push(c, 0x9D03D3CFu);  // 004FB00D push 0x9D03D3CF
    Push(c, c.ebp);  // 004FB012 push ebp
    CallAt(c, R32(0x9221A4u), 0x004FB019);  // 004FB013 call [0x009221A4]
    c.eax = R32(c.esp + 0x4Cu);  // 004FB019 mov eax, [esp+0x4C]
    c.esp = c.esp + 0xCu;  // 004FB01D add esp, 0x0C
    ua = c.eax;
    W8(c.esp + 0xB4u, uint8_t(0x0u));  // 004FB022 mov byte ptr [esp+0xB4], 0x00
    if (ua != 0) {  // 004FB02A jz 0x004FB035
        Push(c, c.eax);  // 004FB02C push eax
        CallAt(c, 0x002F5E10, 0x004FB032);  // 004FB02D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004FB032 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 004FB035 mov eax, [esp+0x18]
    zf = c.eax == 0;  // 004FB039 test eax, eax
loc_004FB03B:
    W32(c.esp + 0xB4u, 0xFFFFFFFFu);  // 004FB03B mov dword ptr [esp+0xB4], 0xFFFFFFFF
    if (!zf) {  // 004FB046 jz 0x004FB051
        Push(c, c.eax);  // 004FB048 push eax
        CallAt(c, 0x002F5E10, 0x004FB04E);  // 004FB049 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004FB04E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xACu);  // 004FB051 mov ecx, [esp+0xAC]
    c.edi = Pop(c);  // 004FB058 pop edi
    c.esi = Pop(c);  // 004FB059 pop esi
    c.ebp = Pop(c);  // 004FB05A pop ebp
    W32(c.fs_base, c.ecx);  // 004FB05B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004FB062 pop ebx
    c.esp = c.esp + 0xA8u;  // 004FB063 add esp, 0xA8
    return Ret(c);  // 004FB069 ret
}

// BroLvl_kasserine_pass_InitGrenadeDialogue (00506630): calls DynArray_ReserveString_PROLOGUE, DynArray_Resize ("SQD_DEN_ING_02_Grenade"), DynArray_ReserveString_PROLOGUE, DynArray_Resize ("SQD_DEN_ING_03_GrenadeGet"), DynArray_ReserveString_PROLOGUE, DynArray_Resize ("SQD_DEN_ING_04_GrenadeTak"), DynArray_ReserveString_PROLOGUE, DynArray_Resize ("SQD_DEN_ING_05_IncomingGr"), DynArray_ReserveString_PROLOGUE, DynArray_Resize ("SQD_DEN_ING_06_LookoutGre"), DynArray_ReserveString_PROLOGUE, DynArray_Resize ("SQD_KEL_ING_01_GetDownGre"), DynArray_ReserveString_PROLOGUE, DynArray_Resize ("SQD_KEL_ING_02_Grenade"), DynArray_ReserveString_PROLOGUE, DynArray_Resize ("SQD_KEL_ING_03_GrenadeGet"), DynArray_ReserveString_PROLOGUE, DynArray_Resize ("SQD_KEL_ING_05_IncomingGr"), DynArray_ReserveString_PROLOGUE, DynArray_Resize ("SQD_KEL_ING_06_LookoutGre"), DynArray_ReserveString_PROLOGUE, DynArray_Resize ("SQD_KEL_ING_04_GrenadeTak"), the script interface's Scr_RandomInt, the script interface's Scr_RandomFloat, Scr_Wait, DynArray_ReserveString_PROLOGUE, DynArray_Resize, the script interface's GScr_PlaySoundWithNotify, Scr_Free (2 times); sets to 1 the byte +0x3C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_pass_InitGrenadeDialogue(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00506630 push 0xFFFFFFFF
    Push(c, 0x347737u);  // 00506632 push 0x347737
    c.eax = R32(c.fs_base);  // 00506637 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050663D push eax
    W32(c.fs_base, c.esp);  // 0050663E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00506645 sub esp, 0x1C
    Push(c, c.ebx);  // 00506648 push ebx
    Push(c, c.ebp);  // 00506649 push ebp
    c.eax = 0u;  // 0050664A xor eax, eax
    Push(c, c.esi);  // 0050664C push esi
    Push(c, c.edi);  // 0050664D push edi
    W32(c.esp + 0x14u, c.eax);  // 0050664E mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.eax);  // 00506652 mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.eax);  // 00506656 mov [esp+0x1C], eax
    W32(c.esp + 0x34u, c.eax);  // 0050665A mov [esp+0x34], eax
    W32(c.esp + 0x20u, c.eax);  // 0050665E mov [esp+0x20], eax
    W32(c.esp + 0x24u, c.eax);  // 00506662 mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.eax);  // 00506666 mov [esp+0x28], eax
    Push(c, 0x4u);  // 0050666A push 0x04
    Push(c, 0x1u);  // 0050666C push 0x01
    c.ecx = c.esp + 0x1Cu;  // 0050666E lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00506672 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0045C2E0, 0x0050667C);  // 00506677 call 0x0045C2E0
    c.ebp = R32(c.esp + 0x14u);  // 0050667C mov ebp, [esp+0x14]
    Push(c, 0x8012C0u);  // 00506680 push 0x8012C0
    c.ecx = c.ebp;  // 00506685 mov ecx, ebp
    CallAt(c, 0x0011DD20, 0x0050668C);  // 00506687 call 0x0011DD20
    Push(c, 0x4u);  // 0050668C push 0x04
    Push(c, 0x1u);  // 0050668E push 0x01
    c.ecx = c.esp + 0x28u;  // 00506690 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00506699);  // 00506694 call 0x00015A90
    c.eax = R32(0x921DBCu);  // 00506699 mov eax, [0x00921DBC]
    c.edi = R32(c.esp + 0x1Cu);  // 0050669E mov edi, [esp+0x1C]
    ua = c.edi; ub = 0x1u;
    c.ecx = R32(c.eax + 0x974u);  // 005066A5 mov ecx, [eax+0x974]
    c.ebx = R32(c.esp + 0x20u);  // 005066AB mov ebx, [esp+0x20]
    W32(c.ebx, c.ecx);  // 005066AF mov [ebx], ecx
    if (ua <= ub) {  // 005066B1 jnbe 0x005066C8
        Push(c, 0x5u);  // 005066B3 push 0x05
        Push(c, 0x2u);  // 005066B5 push 0x02
        c.ecx = c.esp + 0x1Cu;  // 005066B7 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x005066C0);  // 005066BB call 0x0045C2E0
        c.ebp = R32(c.esp + 0x14u);  // 005066C0 mov ebp, [esp+0x14]
        c.edi = R32(c.esp + 0x1Cu);  // 005066C4 mov edi, [esp+0x1C]
    }
    c.ecx = c.ebp + 0x4u;  // 005066C8 lea ecx, [ebp+0x04]
    Push(c, 0x8012A4u);  // 005066CB push 0x8012A4
    CallAt(c, 0x0011DD20, 0x005066D5);  // 005066D0 call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0x1u) {  // 005066DA jnbe 0x005066ED
        Push(c, 0x5u);  // 005066DC push 0x05
        Push(c, 0x2u);  // 005066DE push 0x02
        c.ecx = c.esp + 0x28u;  // 005066E0 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x005066E9);  // 005066E4 call 0x00015A90
        c.ebx = R32(c.esp + 0x20u);  // 005066E9 mov ebx, [esp+0x20]
    }
    ua = c.edi; ub = 0x2u;
    c.edx = R32(0x921DBCu);  // 005066F0 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x974u);  // 005066F6 mov eax, [edx+0x974]
    W32(c.ebx + 0x4u, c.eax);  // 005066FC mov [ebx+0x04], eax
    if (ua <= ub) {  // 005066FF jnbe 0x00506716
        Push(c, 0x6u);  // 00506701 push 0x06
        Push(c, 0x3u);  // 00506703 push 0x03
        c.ecx = c.esp + 0x1Cu;  // 00506705 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0050670E);  // 00506709 call 0x0045C2E0
        c.ebp = R32(c.esp + 0x14u);  // 0050670E mov ebp, [esp+0x14]
        c.edi = R32(c.esp + 0x1Cu);  // 00506712 mov edi, [esp+0x1C]
    }
    c.ecx = c.ebp + 0x8u;  // 00506716 lea ecx, [ebp+0x08]
    Push(c, 0x801288u);  // 00506719 push 0x801288
    CallAt(c, 0x0011DD20, 0x00506723);  // 0050671E call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0x2u) {  // 00506728 jnbe 0x0050673B
        Push(c, 0x6u);  // 0050672A push 0x06
        Push(c, 0x3u);  // 0050672C push 0x03
        c.ecx = c.esp + 0x28u;  // 0050672E lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00506737);  // 00506732 call 0x00015A90
        c.ebx = R32(c.esp + 0x20u);  // 00506737 mov ebx, [esp+0x20]
    }
    ua = c.edi; ub = 0x3u;
    c.ecx = R32(0x921DBCu);  // 0050673E mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 00506744 mov edx, [ecx+0x974]
    W32(c.ebx + 0x8u, c.edx);  // 0050674A mov [ebx+0x08], edx
    if (ua <= ub) {  // 0050674D jnbe 0x00506764
        Push(c, 0x7u);  // 0050674F push 0x07
        Push(c, 0x4u);  // 00506751 push 0x04
        c.ecx = c.esp + 0x1Cu;  // 00506753 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0050675C);  // 00506757 call 0x0045C2E0
        c.ebp = R32(c.esp + 0x14u);  // 0050675C mov ebp, [esp+0x14]
        c.edi = R32(c.esp + 0x1Cu);  // 00506760 mov edi, [esp+0x1C]
    }
    c.ecx = c.ebp + 0xCu;  // 00506764 lea ecx, [ebp+0x0C]
    Push(c, 0x80126Cu);  // 00506767 push 0x80126C
    CallAt(c, 0x0011DD20, 0x00506771);  // 0050676C call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0x3u) {  // 00506776 jnbe 0x00506789
        Push(c, 0x7u);  // 00506778 push 0x07
        Push(c, 0x4u);  // 0050677A push 0x04
        c.ecx = c.esp + 0x28u;  // 0050677C lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00506785);  // 00506780 call 0x00015A90
        c.ebx = R32(c.esp + 0x20u);  // 00506785 mov ebx, [esp+0x20]
    }
    ua = c.edi; ub = 0x4u;
    c.eax = R32(0x921DBCu);  // 0050678C mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x974u);  // 00506791 mov ecx, [eax+0x974]
    W32(c.ebx + 0xCu, c.ecx);  // 00506797 mov [ebx+0x0C], ecx
    if (ua <= ub) {  // 0050679A jnbe 0x005067B1
        Push(c, 0x8u);  // 0050679C push 0x08
        Push(c, 0x5u);  // 0050679E push 0x05
        c.ecx = c.esp + 0x1Cu;  // 005067A0 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x005067A9);  // 005067A4 call 0x0045C2E0
        c.ebp = R32(c.esp + 0x14u);  // 005067A9 mov ebp, [esp+0x14]
        c.edi = R32(c.esp + 0x1Cu);  // 005067AD mov edi, [esp+0x1C]
    }
    c.ecx = c.ebp + 0x10u;  // 005067B1 lea ecx, [ebp+0x10]
    Push(c, 0x801250u);  // 005067B4 push 0x801250
    CallAt(c, 0x0011DD20, 0x005067BE);  // 005067B9 call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0x4u) {  // 005067C3 jnbe 0x005067D6
        Push(c, 0x8u);  // 005067C5 push 0x08
        Push(c, 0x5u);  // 005067C7 push 0x05
        c.ecx = c.esp + 0x28u;  // 005067C9 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x005067D2);  // 005067CD call 0x00015A90
        c.ebx = R32(c.esp + 0x20u);  // 005067D2 mov ebx, [esp+0x20]
    }
    ua = c.edi; ub = 0x5u;
    c.edx = R32(0x921DBCu);  // 005067D9 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x974u);  // 005067DF mov eax, [edx+0x974]
    W32(c.ebx + 0x10u, c.eax);  // 005067E5 mov [ebx+0x10], eax
    if (ua <= ub) {  // 005067E8 jnbe 0x005067FF
        Push(c, 0x9u);  // 005067EA push 0x09
        Push(c, 0x6u);  // 005067EC push 0x06
        c.ecx = c.esp + 0x1Cu;  // 005067EE lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x005067F7);  // 005067F2 call 0x0045C2E0
        c.ebp = R32(c.esp + 0x14u);  // 005067F7 mov ebp, [esp+0x14]
        c.edi = R32(c.esp + 0x1Cu);  // 005067FB mov edi, [esp+0x1C]
    }
    c.ecx = c.ebp + 0x14u;  // 005067FF lea ecx, [ebp+0x14]
    Push(c, 0x7F56C4u);  // 00506802 push 0x7F56C4
    CallAt(c, 0x0011DD20, 0x0050680C);  // 00506807 call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0x5u) {  // 00506811 jnbe 0x00506824
        Push(c, 0x9u);  // 00506813 push 0x09
        Push(c, 0x6u);  // 00506815 push 0x06
        c.ecx = c.esp + 0x28u;  // 00506817 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00506820);  // 0050681B call 0x00015A90
        c.ebx = R32(c.esp + 0x20u);  // 00506820 mov ebx, [esp+0x20]
    }
    ua = c.edi; ub = 0x6u;
    c.ecx = R32(0x921DBCu);  // 00506827 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x840u);  // 0050682D mov edx, [ecx+0x840]
    W32(c.ebx + 0x14u, c.edx);  // 00506833 mov [ebx+0x14], edx
    if (ua <= ub) {  // 00506836 jnbe 0x0050684D
        Push(c, 0xAu);  // 00506838 push 0x0A
        Push(c, 0x7u);  // 0050683A push 0x07
        c.ecx = c.esp + 0x1Cu;  // 0050683C lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00506845);  // 00506840 call 0x0045C2E0
        c.ebp = R32(c.esp + 0x14u);  // 00506845 mov ebp, [esp+0x14]
        c.edi = R32(c.esp + 0x1Cu);  // 00506849 mov edi, [esp+0x1C]
    }
    c.ecx = c.ebp + 0x18u;  // 0050684D lea ecx, [ebp+0x18]
    Push(c, 0x7F56ACu);  // 00506850 push 0x7F56AC
    CallAt(c, 0x0011DD20, 0x0050685A);  // 00506855 call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0x6u) {  // 0050685F jnbe 0x00506872
        Push(c, 0xAu);  // 00506861 push 0x0A
        Push(c, 0x7u);  // 00506863 push 0x07
        c.ecx = c.esp + 0x28u;  // 00506865 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x0050686E);  // 00506869 call 0x00015A90
        c.ebx = R32(c.esp + 0x20u);  // 0050686E mov ebx, [esp+0x20]
    }
    ua = c.edi; ub = 0x7u;
    c.eax = R32(0x921DBCu);  // 00506875 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x840u);  // 0050687A mov ecx, [eax+0x840]
    W32(c.ebx + 0x18u, c.ecx);  // 00506880 mov [ebx+0x18], ecx
    if (ua <= ub) {  // 00506883 jnbe 0x0050689A
        Push(c, 0xBu);  // 00506885 push 0x0B
        Push(c, 0x8u);  // 00506887 push 0x08
        c.ecx = c.esp + 0x1Cu;  // 00506889 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00506892);  // 0050688D call 0x0045C2E0
        c.ebp = R32(c.esp + 0x14u);  // 00506892 mov ebp, [esp+0x14]
        c.edi = R32(c.esp + 0x1Cu);  // 00506896 mov edi, [esp+0x1C]
    }
    c.ecx = c.ebp + 0x1Cu;  // 0050689A lea ecx, [ebp+0x1C]
    Push(c, 0x7F5690u);  // 0050689D push 0x7F5690
    CallAt(c, 0x0011DD20, 0x005068A7);  // 005068A2 call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0x7u) {  // 005068AC jnbe 0x005068BF
        Push(c, 0xBu);  // 005068AE push 0x0B
        Push(c, 0x8u);  // 005068B0 push 0x08
        c.ecx = c.esp + 0x28u;  // 005068B2 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x005068BB);  // 005068B6 call 0x00015A90
        c.ebx = R32(c.esp + 0x20u);  // 005068BB mov ebx, [esp+0x20]
    }
    ua = c.edi; ub = 0x8u;
    c.edx = R32(0x921DBCu);  // 005068C2 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x840u);  // 005068C8 mov eax, [edx+0x840]
    W32(c.ebx + 0x1Cu, c.eax);  // 005068CE mov [ebx+0x1C], eax
    if (ua <= ub) {  // 005068D1 jnbe 0x005068E8
        Push(c, 0xCu);  // 005068D3 push 0x0C
        Push(c, 0x9u);  // 005068D5 push 0x09
        c.ecx = c.esp + 0x1Cu;  // 005068D7 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x005068E0);  // 005068DB call 0x0045C2E0
        c.ebp = R32(c.esp + 0x14u);  // 005068E0 mov ebp, [esp+0x14]
        c.edi = R32(c.esp + 0x1Cu);  // 005068E4 mov edi, [esp+0x1C]
    }
    c.ecx = c.ebp + 0x20u;  // 005068E8 lea ecx, [ebp+0x20]
    Push(c, 0x7F5658u);  // 005068EB push 0x7F5658
    CallAt(c, 0x0011DD20, 0x005068F5);  // 005068F0 call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0x8u) {  // 005068FA jnbe 0x0050690D
        Push(c, 0xCu);  // 005068FC push 0x0C
        Push(c, 0x9u);  // 005068FE push 0x09
        c.ecx = c.esp + 0x28u;  // 00506900 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00506909);  // 00506904 call 0x00015A90
        c.ebx = R32(c.esp + 0x20u);  // 00506909 mov ebx, [esp+0x20]
    }
    ua = c.edi; ub = 0x9u;
    c.ecx = R32(0x921DBCu);  // 00506910 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x840u);  // 00506916 mov edx, [ecx+0x840]
    W32(c.ebx + 0x20u, c.edx);  // 0050691C mov [ebx+0x20], edx
    if (ua <= ub) {  // 0050691F jnbe 0x00506936
        Push(c, 0xDu);  // 00506921 push 0x0D
        Push(c, 0xAu);  // 00506923 push 0x0A
        c.ecx = c.esp + 0x1Cu;  // 00506925 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0050692E);  // 00506929 call 0x0045C2E0
        c.ebp = R32(c.esp + 0x14u);  // 0050692E mov ebp, [esp+0x14]
        c.edi = R32(c.esp + 0x1Cu);  // 00506932 mov edi, [esp+0x1C]
    }
    c.ecx = c.ebp + 0x24u;  // 00506936 lea ecx, [ebp+0x24]
    Push(c, 0x7F563Cu);  // 00506939 push 0x7F563C
    CallAt(c, 0x0011DD20, 0x00506943);  // 0050693E call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0x9u) {  // 00506948 jnbe 0x0050695B
        Push(c, 0xDu);  // 0050694A push 0x0D
        Push(c, 0xAu);  // 0050694C push 0x0A
        c.ecx = c.esp + 0x28u;  // 0050694E lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00506957);  // 00506952 call 0x00015A90
        c.ebx = R32(c.esp + 0x20u);  // 00506957 mov ebx, [esp+0x20]
    }
    ua = c.edi; ub = 0xAu;
    c.eax = R32(0x921DBCu);  // 0050695E mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x840u);  // 00506963 mov ecx, [eax+0x840]
    W32(c.ebx + 0x24u, c.ecx);  // 00506969 mov [ebx+0x24], ecx
    if (ua <= ub) {  // 0050696C jnbe 0x00506983
        Push(c, 0xEu);  // 0050696E push 0x0E
        Push(c, 0xBu);  // 00506970 push 0x0B
        c.ecx = c.esp + 0x1Cu;  // 00506972 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0050697B);  // 00506976 call 0x0045C2E0
        c.ebp = R32(c.esp + 0x14u);  // 0050697B mov ebp, [esp+0x14]
        c.edi = R32(c.esp + 0x1Cu);  // 0050697F mov edi, [esp+0x1C]
    }
    c.ecx = c.ebp + 0x28u;  // 00506983 lea ecx, [ebp+0x28]
    Push(c, 0x7F5674u);  // 00506986 push 0x7F5674
    CallAt(c, 0x0011DD20, 0x00506990);  // 0050698B call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0xAu) {  // 00506995 jnbe 0x005069A8
        Push(c, 0xEu);  // 00506997 push 0x0E
        Push(c, 0xBu);  // 00506999 push 0x0B
        c.ecx = c.esp + 0x28u;  // 0050699B lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x005069A4);  // 0050699F call 0x00015A90
        c.ebx = R32(c.esp + 0x20u);  // 005069A4 mov ebx, [esp+0x20]
    }
    c.edx = R32(0x921DBCu);  // 005069A8 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x840u);  // 005069AE mov eax, [edx+0x840]
    Push(c, c.edi);  // 005069B4 push edi
    W32(c.ebx + 0x28u, c.eax);  // 005069B5 mov [ebx+0x28], eax
    CallAt(c, R32(0x92222Cu), 0x005069BE);  // 005069B8 call [0x0092222C]
    Push(c, 0x40000000u);  // 005069BE push 0x40000000
    c.esi = c.eax;  // 005069C3 mov esi, eax
    CallAt(c, R32(0x922230u), 0x005069CB);  // 005069C5 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EAF4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005069CB fadd [0x0083EAF4]
    c.esp = c.esp + 0x4u;  // 005069D1 add esp, 0x04
    FstpF(c, c.esp);  // 005069D4 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005069DC);  // 005069D7 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005069DC add esp, 0x04
    if (c.esi >= c.edi) {  // 005069E1 jb 0x005069F8
        c.edx = c.esi + 0x4u;  // 005069E3 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005069E6 push edx
        c.eax = c.esi + 0x1u;  // 005069E7 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005069EA push eax
        c.ecx = c.esp + 0x1Cu;  // 005069EB lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x005069F4);  // 005069EF call 0x0045C2E0
        c.ebp = R32(c.esp + 0x14u);  // 005069F4 mov ebp, [esp+0x14]
    }
    ua = c.esi; ub = R32(c.esp + 0x28u);
    c.edi = c.esi * 4;  // 005069FC lea edi, [esi*4]
    c.ecx = c.edi + c.ebp * 1;  // 00506A03 lea ecx, [edi+ebp*1]
    W32(c.esp + 0x10u, c.ecx);  // 00506A06 mov [esp+0x10], ecx
    if (ua >= ub) {  // 00506A0A jb 0x00506A1F
        c.edx = c.esi + 0x4u;  // 00506A0C lea edx, [esi+0x04]
        Push(c, c.edx);  // 00506A0F push edx
        c.esi = c.esi + 1u;  // 00506A10 inc esi
        Push(c, c.esi);  // 00506A11 push esi
        c.ecx = c.esp + 0x28u;  // 00506A12 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00506A1B);  // 00506A16 call 0x00015A90
        c.ebx = R32(c.esp + 0x20u);  // 00506A1B mov ebx, [esp+0x20]
    }
    c.eax = R32(c.esp + 0x10u);  // 00506A1F mov eax, [esp+0x10]
    Push(c, 0x0u);  // 00506A23 push 0x00
    Push(c, 0x0u);  // 00506A25 push 0x00
    c.edi = c.edi + c.ebx;  // 00506A27 add edi, ebx
    c.edi = R32(c.edi);  // 00506A29 mov edi, [edi]
    Push(c, c.eax);  // 00506A2B push eax
    Push(c, c.edi);  // 00506A2C push edi
    CallAt(c, R32(0x92220Cu), 0x00506A33);  // 00506A2D call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00506A33 add esp, 0x10
    ua = c.ebx;
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 00506A38 mov byte ptr [esp+0x34], 0x00
    if (ua != 0) {  // 00506A3D jz 0x00506A48
        Push(c, c.ebx);  // 00506A3F push ebx
        CallAt(c, 0x002F5E10, 0x00506A45);  // 00506A40 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00506A45 add esp, 0x04
    }
    ua = c.ebp;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00506A4A mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua == 0) goto loc_00506A79;  // 00506A52 jz 0x00506A79
    c.ecx = R32(c.esp + 0x1Cu);  // 00506A54 mov ecx, [esp+0x1C]
    c.edi = c.ebp + c.ecx * 4;  // 00506A58 lea edi, [ebp+ecx*4]
    ua = c.ebp; ub = c.edi;
    c.esi = c.ebp;  // 00506A5E mov esi, ebp
    if (ua == ub) goto loc_00506A70;  // 00506A60 jz 0x00506A70
loc_00506A62:
    c.ecx = c.esi;  // 00506A62 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00506A69);  // 00506A64 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 00506A69 add esi, 0x04
    if (c.esi != c.edi) goto loc_00506A62;  // 00506A6E jnz 0x00506A62
loc_00506A70:
    Push(c, c.ebp);  // 00506A70 push ebp
    CallAt(c, 0x002F5E10, 0x00506A76);  // 00506A71 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00506A76 add esp, 0x04
loc_00506A79:
    c.ecx = R32(c.esp + 0x2Cu);  // 00506A79 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 00506A7D pop edi
    c.esi = Pop(c);  // 00506A7E pop esi
    c.ebp = Pop(c);  // 00506A7F pop ebp
    c.ebx = Pop(c);  // 00506A80 pop ebx
    W32(c.fs_base, c.ecx);  // 00506A81 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00506A88 add esp, 0x28
    return Ret(c);  // 00506A8B ret
}

// BroLvl_kasspass_Start_pass_FollowDenleyObjectives_Etc (0050A840): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_kasserine_pass_WaitOnObject_4FB4F0, BroLvl_kasserine_pass_SpawnDestroyMeVehicles, the script interface's GScr_GetEntArray ("e4_skipto_part2_skipto"), the script interface's ScrEnt_GetOrigin, the script interface's Player_Teleport, the script interface's ScrEnt_GetOrigin, the script interface's GScr_GetZoneAtPoint, Scr_WaitOnObject, the script interface's GScr_GetNode ("targetname", "molloy2515"), the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrWait_NotifyName ("done_spawning_engineers"), the script interface's GScr_GetNode ("targetname", "molloy2515"), the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, DynArray_Resize, the script interface's GScr_ActorTryTeleport, DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_SetGoalEntity; sets to 1 the byte +0x50 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_pass_FollowDenleyObjectives, BroLvl_kasserine_pass_Event4SpawnEngineers; in an SEH frame, its script strings released
void BroLvl_kasspass_Start_pass_FollowDenleyObjectives_Etc(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    c.eax = R32(c.fs_base);  // 0050A840 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0050A846 push 0xFFFFFFFF
    Push(c, 0x347A75u);  // 0050A848 push 0x347A75
    Push(c, c.eax);  // 0050A84D push eax
    W32(c.fs_base, c.esp);  // 0050A84E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 0050A855 sub esp, 0x38
    Push(c, c.ebx);  // 0050A858 push ebx
    Push(c, c.ebp);  // 0050A859 push ebp
    Push(c, c.esi);  // 0050A85A push esi
    Push(c, c.edi);  // 0050A85B push edi
    Push(c, 0xCu);  // 0050A85C push 0x0C
    CallAt(c, R32(0x922928u), 0x0050A864);  // 0050A85E call [0x00922928]
    c.ecx = R32(c.esp + 0x5Cu);  // 0050A864 mov ecx, [esp+0x5C]
    c.ebp = 0u;  // 0050A868 xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 0050A86A add esp, 0x04
    if (c.eax != c.ebp) {  // 0050A86F jz 0x0050A883
        W32(c.eax, 0x7F5BA0u);  // 0050A871 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EB560u);  // 0050A877 mov dword ptr [eax+0x04], 0x4EB560
        W32(c.eax + 0x8u, c.ecx);  // 0050A87E mov [eax+0x08], ecx
        goto loc_0050A885;  // 0050A881 jmp 0x0050A885
    }
    c.eax = 0u;  // 0050A883 xor eax, eax
loc_0050A885:
    Push(c, c.ebp);  // 0050A885 push ebp
    Push(c, c.eax);  // 0050A886 push eax
    Push(c, c.ecx);  // 0050A887 push ecx
    Push(c, c.ebp);  // 0050A888 push ebp
    Push(c, c.ebp);  // 0050A889 push ebp
    Push(c, c.ebp);  // 0050A88A push ebp
    CallAt(c, R32(0x92216Cu), 0x0050A891);  // 0050A88B call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0050A891 add esp, 0x14
    c.eax = 0x1u;  // 0050A894 mov eax, 0x01
    c.ecx = c.esp;  // 0050A899 mov ecx, esp
    Push(c, c.eax);  // 0050A89B push eax
    W8(c.ecx, uint8_t(0x0u));  // 0050A89C mov byte ptr [ecx], 0x00
    CallAt(c, 0x004FB4F0, 0x0050A8A4);  // 0050A89F call 0x004FB4F0
    c.eax = R32(0x921DBCu);  // 0050A8A4 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 0050A8A9 add esp, 0x08
    if (c.eax != c.ebp) {  // 0050A8AE jz 0x0050A8B5
        c.ecx = c.eax + 0x4u;  // 0050A8B0 lea ecx, [eax+0x04]
        goto loc_0050A8B7;  // 0050A8B3 jmp 0x0050A8B7
    }
    c.ecx = 0u;  // 0050A8B5 xor ecx, ecx
loc_0050A8B7:
    Push(c, c.ecx);  // 0050A8B7 push ecx
    c.ecx = R32(c.ecx);  // 0050A8B8 mov ecx, [ecx]
    c.eax = c.esp;  // 0050A8BA mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 0050A8BC mov [esp+0x5C], esp
    W32(c.eax, c.ecx);  // 0050A8C0 mov [eax], ecx
    CallAt(c, 0x004F3EB0, 0x0050A8C7);  // 0050A8C2 call 0x004F3EB0
    c.esp = c.esp + 0x4u;  // 0050A8C7 add esp, 0x04
    Push(c, 0x8014B0u);  // 0050A8CA push 0x8014B0
    c.ecx = c.esp + 0x5Cu;  // 0050A8CF lea ecx, [esp+0x5C]
    W32(c.esp + 0x14u, c.ebp);  // 0050A8D3 mov [esp+0x14], ebp
    CallAt(c, 0x0011EB50, 0x0050A8DC);  // 0050A8D7 call 0x0011EB50
    Push(c, c.ebp);  // 0050A8DC push ebp
    Push(c, c.ebp);  // 0050A8DD push ebp
    Push(c, c.ebp);  // 0050A8DE push ebp
    c.edx = c.esp + 0x64u;  // 0050A8DF lea edx, [esp+0x64]
    Push(c, 0xD786B4Cu);  // 0050A8E3 push 0xD786B4C
    Push(c, c.edx);  // 0050A8E8 push edx
    W32(c.esp + 0x64u, c.ebp);  // 0050A8E9 mov [esp+0x64], ebp
    CallAt(c, R32(0x9221C4u), 0x0050A8F3);  // 0050A8ED call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0050A8F3 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0050A8F6 add esp, 0x14
    c.ecx = c.esp + 0x58u;  // 0050A8F9 lea ecx, [esp+0x58]
    c.esi = c.eax;  // 0050A8FD mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 0050A8FF mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0050A908);  // 0050A903 call 0x0011D640
    c.eax = c.esp + 0x24u;  // 0050A908 lea eax, [esp+0x24]
    Push(c, c.esi);  // 0050A90C push esi
    Push(c, c.eax);  // 0050A90D push eax
    CallAt(c, R32(0x922B20u), 0x0050A914);  // 0050A90E call [0x00922B20]
    c.ecx = R32(c.eax);  // 0050A914 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 0050A916 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 0050A91A mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0050A91D mov [esp+0x24], edx
    c.edx = R32(0x921DD0u);  // 0050A921 mov edx, [0x00921DD0]
    c.eax = R32(c.eax + 0x8u);  // 0050A927 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x20u;  // 0050A92A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0050A92E push ecx
    Push(c, c.edx);  // 0050A92F push edx
    W32(c.esp + 0x30u, c.eax);  // 0050A930 mov [esp+0x30], eax
    CallAt(c, R32(0x9227F4u), 0x0050A93A);  // 0050A934 call [0x009227F4]
    c.eax = c.esp + 0x34u;  // 0050A93A lea eax, [esp+0x34]
    Push(c, c.esi);  // 0050A93E push esi
    Push(c, c.eax);  // 0050A93F push eax
    CallAt(c, R32(0x922B20u), 0x0050A946);  // 0050A940 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0050A946 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0050A948 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0050A94B mov eax, [eax+0x08]
    Push(c, c.eax);  // 0050A94E push eax
    Push(c, c.edx);  // 0050A94F push edx
    Push(c, c.ecx);  // 0050A950 push ecx
    CallAt(c, R32(0x92249Cu), 0x0050A957);  // 0050A951 call [0x0092249C]
    Push(c, c.eax);  // 0050A957 push eax
    CallAt(c, 0x0011E780, 0x0050A95D);  // 0050A958 call 0x0011E780
    c.esp = c.esp + 0x28u;  // 0050A95D add esp, 0x28
    Push(c, 0x82DDA8u);  // 0050A960 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0050A965 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0050A96E);  // 0050A969 call 0x0011EB50
    Push(c, 0x8014A4u);  // 0050A96E push 0x8014A4
    c.ecx = c.esp + 0x5Cu;  // 0050A973 lea ecx, [esp+0x5C]
    W32(c.esp + 0x54u, 0x1u);  // 0050A977 mov dword ptr [esp+0x54], 0x01
    CallAt(c, 0x0011EB50, 0x0050A984);  // 0050A97F call 0x0011EB50
    Push(c, c.ebp);  // 0050A984 push ebp
    Push(c, c.ebp);  // 0050A985 push ebp
    c.ecx = c.esp + 0x1Cu;  // 0050A986 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0050A98A push ecx
    c.edx = c.esp + 0x64u;  // 0050A98B lea edx, [esp+0x64]
    Push(c, c.edx);  // 0050A98F push edx
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 0050A990 mov byte ptr [esp+0x60], 0x02
    CallAt(c, R32(0x9221CCu), 0x0050A99B);  // 0050A995 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0050A99B add esp, 0x10
    zf = c.eax == c.edi;  // 0050A99E cmp eax, edi
    if (zf) c.eax = c.ebp;  // 0050A9A0 cmovz eax, ebp
    c.ecx = c.esp + 0x58u;  // 0050A9A3 lea ecx, [esp+0x58]
    W32(c.esp + 0x10u, c.eax);  // 0050A9A7 mov [esp+0x10], eax
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 0050A9AB mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x0050A9B5);  // 0050A9B0 call 0x0011D640
    W32(c.esp + 0x50u, c.edi);  // 0050A9B5 mov [esp+0x50], edi
    c.ecx = c.esp + 0x14u;  // 0050A9B9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x0050A9C2);  // 0050A9BD call 0x0011D640
    c.eax = R32(c.esp + 0x10u);  // 0050A9C2 mov eax, [esp+0x10]
    Push(c, c.eax);  // 0050A9C6 push eax
    c.ecx = c.esp + 0x34u;  // 0050A9C7 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0050A9CB push ecx
    CallAt(c, R32(0x922AC0u), 0x0050A9D2);  // 0050A9CC call [0x00922AC0]
    c.edx = R32(c.eax);  // 0050A9D2 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 0050A9D4 mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 0050A9D8 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 0050A9DB mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 0050A9DF mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x18u);  // 0050A9E2 mov eax, [esp+0x18]
    Push(c, c.eax);  // 0050A9E6 push eax
    c.ecx = c.esp + 0x48u;  // 0050A9E7 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0050A9EB push ecx
    W32(c.esp + 0x30u, c.edx);  // 0050A9EC mov [esp+0x30], edx
    CallAt(c, R32(0x922AB8u), 0x0050A9F6);  // 0050A9F0 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0050A9F6 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 0050A9F8 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 0050A9FC mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 0050A9FF mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 0050AA03 mov edx, [eax+0x08]
    c.eax = R32(0x921DBCu);  // 0050AA06 mov eax, [0x00921DBC]
    Push(c, 0x1u);  // 0050AA0B push 0x01
    W32(c.esp + 0x40u, c.edx);  // 0050AA0D mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x974u);  // 0050AA11 mov eax, [eax+0x974]
    c.ecx = c.esp + 0x2Cu;  // 0050AA17 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0050AA1B push ecx
    c.edx = c.esp + 0x3Cu;  // 0050AA1C lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0050AA20 push edx
    Push(c, c.eax);  // 0050AA21 push eax
    CallAt(c, R32(0x9226F8u), 0x0050AA28);  // 0050AA22 call [0x009226F8]
    c.eax = R32(0x921DBCu);  // 0050AA28 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x20u;  // 0050AA2D add esp, 0x20
    if (c.eax != c.ebp) {  // 0050AA32 jz 0x0050AA39
        c.eax = c.eax + 0x4u;  // 0050AA34 add eax, 0x04
        goto loc_0050AA3B;  // 0050AA37 jmp 0x0050AA3B
    }
    c.eax = 0u;  // 0050AA39 xor eax, eax
loc_0050AA3B:
    c.esi = R32(c.eax);  // 0050AA3B mov esi, [eax]
    Push(c, 0xCu);  // 0050AA3D push 0x0C
    CallAt(c, R32(0x922928u), 0x0050AA45);  // 0050AA3F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050AA45 add esp, 0x04
    if (c.eax != c.ebp) {  // 0050AA4A jz 0x0050AA5E
        W32(c.eax, 0x7F5BA0u);  // 0050AA4C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x501DD0u);  // 0050AA52 mov dword ptr [eax+0x04], 0x501DD0
        W32(c.eax + 0x8u, c.esi);  // 0050AA59 mov [eax+0x08], esi
        goto loc_0050AA60;  // 0050AA5C jmp 0x0050AA60
    }
    c.eax = 0u;  // 0050AA5E xor eax, eax
loc_0050AA60:
    Push(c, c.ebp);  // 0050AA60 push ebp
    Push(c, c.eax);  // 0050AA61 push eax
    Push(c, c.esi);  // 0050AA62 push esi
    Push(c, c.ebp);  // 0050AA63 push ebp
    Push(c, c.ebp);  // 0050AA64 push ebp
    Push(c, c.ebp);  // 0050AA65 push ebp
    CallAt(c, R32(0x92216Cu), 0x0050AA6C);  // 0050AA66 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0050AA6C mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0050AA71 add esp, 0x18
    if (c.eax != c.ebp) {  // 0050AA76 jz 0x0050AA7D
        c.ecx = c.eax + 0x4u;  // 0050AA78 lea ecx, [eax+0x04]
        goto loc_0050AA7F;  // 0050AA7B jmp 0x0050AA7F
    }
    c.ecx = 0u;  // 0050AA7D xor ecx, ecx
loc_0050AA7F:
    Push(c, 0x800D74u);  // 0050AA7F push 0x800D74
    Push(c, c.ecx);  // 0050AA84 push ecx
    c.ecx = R32(c.ecx);  // 0050AA85 mov ecx, [ecx]
    c.eax = c.esp;  // 0050AA87 mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 0050AA89 mov [esp+0x60], esp
    W32(c.eax, c.ecx);  // 0050AA8D mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0050AA94);  // 0050AA8F call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0050AA94 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0050AA97 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0050AA9C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0050AAA5);  // 0050AAA0 call 0x0011EB50
    c.ebx = 0x3u;  // 0050AAA5 mov ebx, 0x03
    Push(c, 0x8014A4u);  // 0050AAAA push 0x8014A4
    c.ecx = c.esp + 0x5Cu;  // 0050AAAF lea ecx, [esp+0x5C]
    W32(c.esp + 0x54u, c.ebx);  // 0050AAB3 mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x0050AABC);  // 0050AAB7 call 0x0011EB50
    Push(c, c.ebp);  // 0050AABC push ebp
    Push(c, c.ebp);  // 0050AABD push ebp
    c.edx = c.esp + 0x1Cu;  // 0050AABE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0050AAC2 push edx
    c.eax = c.esp + 0x64u;  // 0050AAC3 lea eax, [esp+0x64]
    Push(c, c.eax);  // 0050AAC7 push eax
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 0050AAC8 mov byte ptr [esp+0x60], 0x04
    CallAt(c, R32(0x9221CCu), 0x0050AAD3);  // 0050AACD call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0050AAD3 add esp, 0x10
    zf = c.eax == c.edi;  // 0050AAD6 cmp eax, edi
    if (zf) c.eax = c.ebp;  // 0050AAD8 cmovz eax, ebp
    c.ecx = c.esp + 0x58u;  // 0050AADB lea ecx, [esp+0x58]
    W32(c.esp + 0x10u, c.eax);  // 0050AADF mov [esp+0x10], eax
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 0050AAE3 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x0050AAEC);  // 0050AAE7 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0050AAEC lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.edi);  // 0050AAF0 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0050AAF9);  // 0050AAF4 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 0050AAF9 mov eax, [0x00921DBC]
    if (int32_t(R32(c.eax + 0x868u)) <= int32_t(c.ebp)) goto loc_0050ABEC;  // 0050AB04 jle 0x0050ABEC
    c.esi = 0x1u;  // 0050AB0A mov esi, 0x01
loc_0050AB10:
    c.ecx = R32(c.esp + 0x10u);  // 0050AB10 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 0050AB14 push ecx
    c.edx = c.esp + 0x40u;  // 0050AB15 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0050AB19 push edx
    CallAt(c, R32(0x922AC0u), 0x0050AB20);  // 0050AB1A call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0050AB20 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0050AB22 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0050AB26 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x18u);  // 0050AB29 mov ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edx);  // 0050AB2D mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 0050AB31 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0050AB34 push ecx
    c.edx = c.esp + 0x3Cu;  // 0050AB35 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0050AB39 push edx
    W32(c.esp + 0x3Cu, c.eax);  // 0050AB3A mov [esp+0x3C], eax
    CallAt(c, R32(0x922AB8u), 0x0050AB44);  // 0050AB3E call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0050AB44 mov ecx, [eax]
    c.edi = R32(0x921DBCu);  // 0050AB46 mov edi, [0x00921DBC]
    W32(c.esp + 0x28u, c.ecx);  // 0050AB4C mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0050AB50 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0050AB53 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0050AB57 mov eax, [eax+0x08]
    c.edi = c.edi + 0x860u;  // 0050AB5A add edi, 0x860
    W32(c.esp + 0x30u, c.eax);  // 0050AB60 mov [esp+0x30], eax
    c.eax = R32(c.edi + 0x8u);  // 0050AB64 mov eax, [edi+0x08]
    c.ebx = c.esi - 0x1u;  // 0050AB67 lea ebx, [esi-0x01]
    c.esp = c.esp + 0x10u;  // 0050AB6A add esp, 0x10
    if (c.ebx >= c.eax) {  // 0050AB6F jb 0x0050AB7D
        c.ecx = c.esi + 0x3u;  // 0050AB71 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0050AB74 push ecx
        Push(c, c.esi);  // 0050AB75 push esi
        c.ecx = c.edi;  // 0050AB76 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0050AB7D);  // 0050AB78 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0050AB7D mov eax, [edi]
    Push(c, 0x1u);  // 0050AB7F push 0x01
    c.edx = c.esp + 0x28u;  // 0050AB81 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0050AB85 push edx
    c.edx = R32(c.eax + c.ebp * 1);  // 0050AB86 mov edx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 0050AB89 add eax, ebp
    c.ecx = c.esp + 0x20u;  // 0050AB8B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0050AB8F push ecx
    Push(c, c.edx);  // 0050AB90 push edx
    CallAt(c, R32(0x9226F8u), 0x0050AB97);  // 0050AB91 call [0x009226F8]
    c.edi = R32(0x921DBCu);  // 0050AB97 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x868u);  // 0050AB9D mov eax, [edi+0x868]
    c.edi = c.edi + 0x860u;  // 0050ABA3 add edi, 0x860
    c.esp = c.esp + 0x10u;  // 0050ABA9 add esp, 0x10
    if (c.ebx >= c.eax) {  // 0050ABAE jb 0x0050ABBC
        c.eax = c.esi + 0x3u;  // 0050ABB0 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0050ABB3 push eax
        Push(c, c.esi);  // 0050ABB4 push esi
        c.ecx = c.edi;  // 0050ABB5 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0050ABBC);  // 0050ABB7 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0050ABBC mov eax, [edi]
    c.edx = R32(c.eax + c.ebp * 1);  // 0050ABBE mov edx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 0050ABC1 add eax, ebp
    c.ecx = c.esp + 0x10u;  // 0050ABC3 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0050ABC7 push ecx
    Push(c, c.edx);  // 0050ABC8 push edx
    CallAt(c, R32(0x922688u), 0x0050ABCF);  // 0050ABC9 call [0x00922688]
    c.eax = R32(0x921DBCu);  // 0050ABCF mov eax, [0x00921DBC]
    c.edx = R32(c.eax + 0x868u);  // 0050ABD4 mov edx, [eax+0x868]
    c.esp = c.esp + 0x8u;  // 0050ABDA add esp, 0x08
    c.esi = c.esi + 1u;  // 0050ABDD inc esi
    c.ecx = c.esi - 0x1u;  // 0050ABDE lea ecx, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 0050ABE1 add ebp, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_0050AB10;  // 0050ABE6 jl 0x0050AB10
loc_0050ABEC:
    c.esi = R32(c.eax + 0x4u);  // 0050ABEC mov esi, [eax+0x04]
    Push(c, 0xCu);  // 0050ABEF push 0x0C
    CallAt(c, R32(0x922928u), 0x0050ABF7);  // 0050ABF1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050ABF7 add esp, 0x04
    if (c.eax != 0) {  // 0050ABFC jz 0x0050AC10
        W32(c.eax, 0x7F5BA0u);  // 0050ABFE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDD90u);  // 0050AC04 mov dword ptr [eax+0x04], 0x4EDD90
        W32(c.eax + 0x8u, c.esi);  // 0050AC0B mov [eax+0x08], esi
        goto loc_0050AC12;  // 0050AC0E jmp 0x0050AC12
    }
    c.eax = 0u;  // 0050AC10 xor eax, eax
loc_0050AC12:
    Push(c, 0x0u);  // 0050AC12 push 0x00
    Push(c, c.eax);  // 0050AC14 push eax
    Push(c, c.esi);  // 0050AC15 push esi
    Push(c, 0x0u);  // 0050AC16 push 0x00
    Push(c, 0x0u);  // 0050AC18 push 0x00
    Push(c, 0x0u);  // 0050AC1A push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050AC22);  // 0050AC1C call [0x0092216C]
    c.edx = R32(0x921DD0u);  // 0050AC22 mov edx, [0x00921DD0]
    c.eax = R32(0x921DBCu);  // 0050AC28 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x974u);  // 0050AC2D mov ecx, [eax+0x974]
    Push(c, c.edx);  // 0050AC33 push edx
    Push(c, c.ecx);  // 0050AC34 push ecx
    CallAt(c, R32(0x92268Cu), 0x0050AC3B);  // 0050AC35 call [0x0092268C]
    c.ecx = R32(c.esp + 0x68u);  // 0050AC3B mov ecx, [esp+0x68]
    c.esp = c.esp + 0x20u;  // 0050AC3F add esp, 0x20
    c.edi = Pop(c);  // 0050AC42 pop edi
    c.esi = Pop(c);  // 0050AC43 pop esi
    c.ebp = Pop(c);  // 0050AC44 pop ebp
    W32(c.fs_base, c.ecx);  // 0050AC45 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0050AC4C pop ebx
    c.esp = c.esp + 0x44u;  // 0050AC4D add esp, 0x44
    return Ret(c);  // 0050AC50 ret
}

// BroLvl_kasspass_Start_pass_Event4SpawnEngineers_Etc (0050AC60): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_kasspass_LoadVehicleSets, the script interface's GScr_GetEntArray ("e5_skipto_playerstart"), BroLvl_kasserine_pass_Wait_4EBAF0, the script interface's GScr_GetNode ("targetname", "molloy1844"), the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrWait_NotifyName ("done_spawning_engineers"), ScrCall_ScrPathNode_GetTarget, ScrCall_ScrPathNode_GetTarget ("targetname"), the script interface's GScr_GetNode, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, DynArray_Resize, the script interface's GScr_ActorTryTeleport, DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("the_springfield"), the script interface's GScr_SetEntFlag400; sets to 1 the byte +0x60 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_pass_Event4SpawnEngineers, BroLvl_kasserine_pass_Event5Fences_3; in an SEH frame, its script strings released
void BroLvl_kasspass_Start_pass_Event4SpawnEngineers_Etc(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0050AC60 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0050AC66 push 0xFFFFFFFF
    Push(c, 0x347AAFu);  // 0050AC68 push 0x347AAF
    Push(c, c.eax);  // 0050AC6D push eax
    W32(c.fs_base, c.esp);  // 0050AC6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 0050AC75 sub esp, 0x48
    Push(c, c.ebx);  // 0050AC78 push ebx
    Push(c, c.ebp);  // 0050AC79 push ebp
    Push(c, c.esi);  // 0050AC7A push esi
    Push(c, c.edi);  // 0050AC7B push edi
    Push(c, 0xCu);  // 0050AC7C push 0x0C
    CallAt(c, R32(0x922928u), 0x0050AC84);  // 0050AC7E call [0x00922928]
    c.edi = R32(c.esp + 0x6Cu);  // 0050AC84 mov edi, [esp+0x6C]
    c.ebx = 0u;  // 0050AC88 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 0050AC8A add esp, 0x04
    if (c.eax != c.ebx) {  // 0050AC8F jz 0x0050ACA3
        W32(c.eax, 0x7F5BA0u);  // 0050AC91 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EB740u);  // 0050AC97 mov dword ptr [eax+0x04], 0x4EB740
        W32(c.eax + 0x8u, c.edi);  // 0050AC9E mov [eax+0x08], edi
        goto loc_0050ACA5;  // 0050ACA1 jmp 0x0050ACA5
    }
    c.eax = 0u;  // 0050ACA3 xor eax, eax
loc_0050ACA5:
    Push(c, c.ebx);  // 0050ACA5 push ebx
    Push(c, c.eax);  // 0050ACA6 push eax
    Push(c, c.edi);  // 0050ACA7 push edi
    Push(c, c.ebx);  // 0050ACA8 push ebx
    Push(c, c.ebx);  // 0050ACA9 push ebx
    Push(c, c.ebx);  // 0050ACAA push ebx
    CallAt(c, R32(0x92216Cu), 0x0050ACB1);  // 0050ACAB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0050ACB1 add esp, 0x18
    W32(c.esp + 0x14u, c.ebx);  // 0050ACB4 mov [esp+0x14], ebx
    CallAt(c, 0x004FB580, 0x0050ACBD);  // 0050ACB8 call 0x004FB580
    Push(c, 0x8014E4u);  // 0050ACBD push 0x8014E4
    c.ecx = c.esp + 0x1Cu;  // 0050ACC2 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0050ACCB);  // 0050ACC6 call 0x0011EB50
    Push(c, c.ebx);  // 0050ACCB push ebx
    Push(c, c.ebx);  // 0050ACCC push ebx
    Push(c, c.ebx);  // 0050ACCD push ebx
    c.eax = c.esp + 0x24u;  // 0050ACCE lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0050ACD2 push 0xD786B4C
    Push(c, c.eax);  // 0050ACD7 push eax
    W32(c.esp + 0x74u, c.ebx);  // 0050ACD8 mov [esp+0x74], ebx
    CallAt(c, R32(0x9221C4u), 0x0050ACE2);  // 0050ACDC call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0050ACE2 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0050ACE5 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0050ACE8 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0050ACEC mov esi, eax
    W32(c.esp + 0x60u, c.ebp);  // 0050ACEE mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x0050ACF7);  // 0050ACF2 call 0x0011D640
    Push(c, c.ecx);  // 0050ACF7 push ecx
    c.eax = c.esp;  // 0050ACF8 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0050ACFA mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0050ACFE mov [eax], esi
    CallAt(c, 0x004EBAF0, 0x0050AD05);  // 0050AD00 call 0x004EBAF0
    c.esp = c.esp + 0x4u;  // 0050AD05 add esp, 0x04
    Push(c, 0x82DDA8u);  // 0050AD08 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0050AD0D lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0050AD16);  // 0050AD11 call 0x0011EB50
    Push(c, 0x8014D8u);  // 0050AD16 push 0x8014D8
    c.ecx = c.esp + 0x1Cu;  // 0050AD1B lea ecx, [esp+0x1C]
    W32(c.esp + 0x64u, 0x1u);  // 0050AD1F mov dword ptr [esp+0x64], 0x01
    CallAt(c, 0x0011EB50, 0x0050AD2C);  // 0050AD27 call 0x0011EB50
    Push(c, c.ebx);  // 0050AD2C push ebx
    Push(c, c.ebx);  // 0050AD2D push ebx
    c.ecx = c.esp + 0x24u;  // 0050AD2E lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0050AD32 push ecx
    c.edx = c.esp + 0x24u;  // 0050AD33 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0050AD37 push edx
    W8(c.esp + 0x70u, uint8_t(0x2u));  // 0050AD38 mov byte ptr [esp+0x70], 0x02
    CallAt(c, R32(0x9221CCu), 0x0050AD43);  // 0050AD3D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0050AD43 add esp, 0x10
    zf = c.eax == c.ebp;  // 0050AD46 cmp eax, ebp
    if (zf) c.eax = c.ebx;  // 0050AD48 cmovz eax, ebx
    c.ecx = c.esp + 0x18u;  // 0050AD4B lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 0050AD4F mov [esp+0x14], eax
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 0050AD53 mov byte ptr [esp+0x60], 0x01
    CallAt(c, 0x0011D640, 0x0050AD5D);  // 0050AD58 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0050AD5D lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.ebp);  // 0050AD61 mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x0050AD6A);  // 0050AD65 call 0x0011D640
    c.eax = R32(c.esp + 0x14u);  // 0050AD6A mov eax, [esp+0x14]
    Push(c, c.eax);  // 0050AD6E push eax
    c.ecx = c.esp + 0x44u;  // 0050AD6F lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0050AD73 push ecx
    CallAt(c, R32(0x922AC0u), 0x0050AD7A);  // 0050AD74 call [0x00922AC0]
    c.edx = R32(c.eax);  // 0050AD7A mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0050AD7C mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0050AD80 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0050AD83 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0050AD87 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 0050AD8A mov eax, [esp+0x1C]
    Push(c, c.eax);  // 0050AD8E push eax
    c.ecx = c.esp + 0x58u;  // 0050AD8F lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0050AD93 push ecx
    W32(c.esp + 0x40u, c.edx);  // 0050AD94 mov [esp+0x40], edx
    CallAt(c, R32(0x922AB8u), 0x0050AD9E);  // 0050AD98 call [0x00922AB8]
    c.edx = R32(c.eax);  // 0050AD9E mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 0050ADA0 mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 0050ADA4 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 0050ADA7 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 0050ADAB mov edx, [eax+0x08]
    c.eax = R32(0x921DBCu);  // 0050ADAE mov eax, [0x00921DBC]
    Push(c, 0x1u);  // 0050ADB3 push 0x01
    W32(c.esp + 0x50u, c.edx);  // 0050ADB5 mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x974u);  // 0050ADB9 mov eax, [eax+0x974]
    c.ecx = c.esp + 0x3Cu;  // 0050ADBF lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0050ADC3 push ecx
    c.edx = c.esp + 0x4Cu;  // 0050ADC4 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0050ADC8 push edx
    Push(c, c.eax);  // 0050ADC9 push eax
    CallAt(c, R32(0x9226F8u), 0x0050ADD0);  // 0050ADCA call [0x009226F8]
    c.eax = R32(0x921DBCu);  // 0050ADD0 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x20u;  // 0050ADD5 add esp, 0x20
    if (c.eax != c.ebx) {  // 0050ADDA jz 0x0050ADE1
        c.eax = c.eax + 0x4u;  // 0050ADDC add eax, 0x04
        goto loc_0050ADE3;  // 0050ADDF jmp 0x0050ADE3
    }
    c.eax = 0u;  // 0050ADE1 xor eax, eax
loc_0050ADE3:
    c.esi = R32(c.eax);  // 0050ADE3 mov esi, [eax]
    Push(c, 0xCu);  // 0050ADE5 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050ADED);  // 0050ADE7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050ADED add esp, 0x04
    if (c.eax != c.ebx) {  // 0050ADF2 jz 0x0050AE06
        W32(c.eax, 0x7F5BA0u);  // 0050ADF4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x501DD0u);  // 0050ADFA mov dword ptr [eax+0x04], 0x501DD0
        W32(c.eax + 0x8u, c.esi);  // 0050AE01 mov [eax+0x08], esi
        goto loc_0050AE08;  // 0050AE04 jmp 0x0050AE08
    }
    c.eax = 0u;  // 0050AE06 xor eax, eax
loc_0050AE08:
    Push(c, c.ebx);  // 0050AE08 push ebx
    Push(c, c.eax);  // 0050AE09 push eax
    Push(c, c.esi);  // 0050AE0A push esi
    Push(c, c.ebx);  // 0050AE0B push ebx
    Push(c, c.ebx);  // 0050AE0C push ebx
    Push(c, c.ebx);  // 0050AE0D push ebx
    CallAt(c, R32(0x92216Cu), 0x0050AE14);  // 0050AE0E call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0050AE14 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0050AE19 add esp, 0x18
    if (c.eax != c.ebx) {  // 0050AE1E jz 0x0050AE25
        c.ecx = c.eax + 0x4u;  // 0050AE20 lea ecx, [eax+0x04]
        goto loc_0050AE27;  // 0050AE23 jmp 0x0050AE27
    }
    c.ecx = 0u;  // 0050AE25 xor ecx, ecx
loc_0050AE27:
    Push(c, 0x800D74u);  // 0050AE27 push 0x800D74
    Push(c, c.ecx);  // 0050AE2C push ecx
    c.ecx = R32(c.ecx);  // 0050AE2D mov ecx, [ecx]
    c.eax = c.esp;  // 0050AE2F mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0050AE31 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0050AE35 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0050AE3C);  // 0050AE37 call 0x0011E750
    c.ecx = R32(0x921DBCu);  // 0050AE3C mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x868u);  // 0050AE42 mov eax, [ecx+0x868]
    c.edx = 0u;  // 0050AE48 xor edx, edx
    c.esp = c.esp + 0x8u;  // 0050AE4A add esp, 0x08
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0050AE4F setnle dl
    c.eax = c.edx;  // 0050AE52 mov eax, edx
    if (c.eax == c.ebx) goto loc_0050AFE1;  // 0050AE56 jz 0x0050AFE1
    c.esi = 0x1u;  // 0050AE5C mov esi, 0x01
    goto loc_0050AE66;  // 0050AE61 jmp 0x0050AE66
loc_0050AE63:
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0050AE63 or ebp, 0xFFFFFFFF
loc_0050AE66:
    c.eax = c.esp + 0x18u;  // 0050AE66 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0050AE6A push eax
    c.ecx = c.esp + 0x18u;  // 0050AE6B lea ecx, [esp+0x18]
    CallAt(c, 0x00119A80, 0x0050AE74);  // 0050AE6F call 0x00119A80
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x18u;  // 0050AE77 lea ecx, [esp+0x18]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 0050AE7B setnz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x0050AE85);  // 0050AE80 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 0050AE85 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) {  // 0050AE8B jz 0x0050AEEE
        Push(c, 0x82DDA8u);  // 0050AE8D push 0x82DDA8
        c.ecx = c.esp + 0x20u;  // 0050AE92 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x0050AE9B);  // 0050AE96 call 0x0011EB50
        c.ecx = c.esp + 0x20u;  // 0050AE9B lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0050AE9F push ecx
        c.ecx = c.esp + 0x18u;  // 0050AEA0 lea ecx, [esp+0x18]
        W32(c.esp + 0x64u, 0x3u);  // 0050AEA4 mov dword ptr [esp+0x64], 0x03
        CallAt(c, 0x00119A80, 0x0050AEB1);  // 0050AEAC call 0x00119A80
        Push(c, 0x0u);  // 0050AEB1 push 0x00
        Push(c, 0x0u);  // 0050AEB3 push 0x00
        c.edx = c.esp + 0x24u;  // 0050AEB5 lea edx, [esp+0x24]
        Push(c, c.edx);  // 0050AEB9 push edx
        Push(c, c.eax);  // 0050AEBA push eax
        W8(c.esp + 0x70u, uint8_t(0x4u));  // 0050AEBB mov byte ptr [esp+0x70], 0x04
        CallAt(c, R32(0x9221CCu), 0x0050AEC6);  // 0050AEC0 call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 0050AEC6 add esp, 0x10
        if (c.eax == c.ebp) {  // 0050AECB jnz 0x0050AECF
            c.eax = 0u;  // 0050AECD xor eax, eax
        }
        c.ecx = c.esp + 0x20u;  // 0050AECF lea ecx, [esp+0x20]
        W32(c.esp + 0x14u, c.eax);  // 0050AED3 mov [esp+0x14], eax
        W8(c.esp + 0x60u, uint8_t(0x3u));  // 0050AED7 mov byte ptr [esp+0x60], 0x03
        CallAt(c, 0x0011D640, 0x0050AEE1);  // 0050AEDC call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 0050AEE1 lea ecx, [esp+0x1C]
        W32(c.esp + 0x60u, c.ebp);  // 0050AEE5 mov [esp+0x60], ebp
        CallAt(c, 0x0011D640, 0x0050AEEE);  // 0050AEE9 call 0x0011D640
    }
    c.eax = R32(c.esp + 0x14u);  // 0050AEEE mov eax, [esp+0x14]
    Push(c, c.eax);  // 0050AEF2 push eax
    c.ecx = c.esp + 0x50u;  // 0050AEF3 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0050AEF7 push ecx
    CallAt(c, R32(0x922AC0u), 0x0050AEFE);  // 0050AEF8 call [0x00922AC0]
    c.edx = R32(c.eax);  // 0050AEFE mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 0050AF00 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0050AF04 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 0050AF07 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 0050AF0B mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 0050AF0E mov eax, [esp+0x1C]
    Push(c, c.eax);  // 0050AF12 push eax
    c.ecx = c.esp + 0x4Cu;  // 0050AF13 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0050AF17 push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 0050AF18 mov [esp+0x4C], edx
    CallAt(c, R32(0x922AB8u), 0x0050AF22);  // 0050AF1C call [0x00922AB8]
    c.edx = R32(c.eax);  // 0050AF22 mov edx, [eax]
    c.edi = R32(0x921DBCu);  // 0050AF24 mov edi, [0x00921DBC]
    W32(c.esp + 0x38u, c.edx);  // 0050AF2A mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 0050AF2E mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 0050AF31 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0050AF35 mov edx, [eax+0x08]
    c.edi = c.edi + 0x860u;  // 0050AF38 add edi, 0x860
    W32(c.esp + 0x40u, c.edx);  // 0050AF3E mov [esp+0x40], edx
    c.eax = R32(c.edi + 0x8u);  // 0050AF42 mov eax, [edi+0x08]
    c.ebp = c.esi - 0x1u;  // 0050AF45 lea ebp, [esi-0x01]
    c.esp = c.esp + 0x10u;  // 0050AF48 add esp, 0x10
    if (c.ebp >= c.eax) {  // 0050AF4D jb 0x0050AF5B
        c.eax = c.esi + 0x3u;  // 0050AF4F lea eax, [esi+0x03]
        Push(c, c.eax);  // 0050AF52 push eax
        Push(c, c.esi);  // 0050AF53 push esi
        c.ecx = c.edi;  // 0050AF54 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0050AF5B);  // 0050AF56 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0050AF5B mov eax, [edi]
    Push(c, 0x1u);  // 0050AF5D push 0x01
    c.ecx = c.esp + 0x38u;  // 0050AF5F lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0050AF63 push ecx
    c.eax = c.eax + c.ebx;  // 0050AF64 add eax, ebx
    c.eax = R32(c.eax);  // 0050AF66 mov eax, [eax]
    c.edx = c.esp + 0x30u;  // 0050AF68 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0050AF6C push edx
    Push(c, c.eax);  // 0050AF6D push eax
    CallAt(c, R32(0x9226F8u), 0x0050AF74);  // 0050AF6E call [0x009226F8]
    c.edi = R32(0x921DBCu);  // 0050AF74 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x868u);  // 0050AF7A mov eax, [edi+0x868]
    c.edi = c.edi + 0x860u;  // 0050AF80 add edi, 0x860
    c.esp = c.esp + 0x10u;  // 0050AF86 add esp, 0x10
    if (c.ebp >= c.eax) {  // 0050AF8B jb 0x0050AF99
        c.eax = c.esi + 0x3u;  // 0050AF8D lea eax, [esi+0x03]
        Push(c, c.eax);  // 0050AF90 push eax
        Push(c, c.esi);  // 0050AF91 push esi
        c.ecx = c.edi;  // 0050AF92 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0050AF99);  // 0050AF94 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0050AF99 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 0050AF9B add eax, ebx
    c.eax = R32(c.eax);  // 0050AF9D mov eax, [eax]
    c.ecx = c.esp + 0x14u;  // 0050AF9F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0050AFA3 push ecx
    Push(c, c.eax);  // 0050AFA4 push eax
    CallAt(c, R32(0x922688u), 0x0050AFAB);  // 0050AFA5 call [0x00922688]
    c.ecx = R32(0x921DBCu);  // 0050AFAB mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x868u);  // 0050AFB1 mov eax, [ecx+0x868]
    c.esp = c.esp + 0x8u;  // 0050AFB7 add esp, 0x08
    c.esi = c.esi + 1u;  // 0050AFBA inc esi
    W32(c.esp + 0x24u, c.ecx);  // 0050AFBB mov [esp+0x24], ecx
    c.ecx = 0u;  // 0050AFBF xor ecx, ecx
    c.ebx = c.ebx + 0x4u;  // 0050AFC1 add ebx, 0x04
    c.edx = c.esi - 0x1u;  // 0050AFC4 lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 0050AFC9 setl cl
    c.eax = c.ecx;  // 0050AFCC mov eax, ecx
    ua = c.eax;
    c.ecx = R32(c.esp + 0x24u);  // 0050AFD0 mov ecx, [esp+0x24]
    if (ua != 0) goto loc_0050AE63;  // 0050AFD4 jnz 0x0050AE63
    c.edi = R32(c.esp + 0x68u);  // 0050AFDA mov edi, [esp+0x68]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0050AFDE or ebp, 0xFFFFFFFF
loc_0050AFE1:
    c.esi = R32(c.ecx + 0x4u);  // 0050AFE1 mov esi, [ecx+0x04]
    Push(c, 0xCu);  // 0050AFE4 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050AFEC);  // 0050AFE6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050AFEC add esp, 0x04
    if (c.eax != 0) {  // 0050AFF1 jz 0x0050B005
        W32(c.eax, 0x7F5BA0u);  // 0050AFF3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F15B0u);  // 0050AFF9 mov dword ptr [eax+0x04], 0x4F15B0
        W32(c.eax + 0x8u, c.esi);  // 0050B000 mov [eax+0x08], esi
        goto loc_0050B007;  // 0050B003 jmp 0x0050B007
    }
    c.eax = 0u;  // 0050B005 xor eax, eax
loc_0050B007:
    Push(c, 0x0u);  // 0050B007 push 0x00
    Push(c, c.eax);  // 0050B009 push eax
    Push(c, c.esi);  // 0050B00A push esi
    Push(c, 0x0u);  // 0050B00B push 0x00
    Push(c, 0x0u);  // 0050B00D push 0x00
    Push(c, 0x0u);  // 0050B00F push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050B017);  // 0050B011 call [0x0092216C]
    Push(c, 0xCu);  // 0050B017 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050B01F);  // 0050B019 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0050B01F add esp, 0x1C
    if (c.eax != 0) {  // 0050B024 jz 0x0050B038
        W32(c.eax, 0x7F5BA0u);  // 0050B026 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x509BC0u);  // 0050B02C mov dword ptr [eax+0x04], 0x509BC0
        W32(c.eax + 0x8u, c.edi);  // 0050B033 mov [eax+0x08], edi
        goto loc_0050B03A;  // 0050B036 jmp 0x0050B03A
    }
    c.eax = 0u;  // 0050B038 xor eax, eax
loc_0050B03A:
    Push(c, 0x0u);  // 0050B03A push 0x00
    Push(c, c.eax);  // 0050B03C push eax
    Push(c, c.edi);  // 0050B03D push edi
    Push(c, 0x0u);  // 0050B03E push 0x00
    Push(c, 0x0u);  // 0050B040 push 0x00
    Push(c, 0x0u);  // 0050B042 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050B04A);  // 0050B044 call [0x0092216C]
    Push(c, 0xCu);  // 0050B04A push 0x0C
    CallAt(c, R32(0x922928u), 0x0050B052);  // 0050B04C call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0050B052 add esp, 0x1C
    if (c.eax != 0) {  // 0050B057 jz 0x0050B06B
        W32(c.eax, 0x7F5BA0u);  // 0050B059 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDD90u);  // 0050B05F mov dword ptr [eax+0x04], 0x4EDD90
        W32(c.eax + 0x8u, c.edi);  // 0050B066 mov [eax+0x08], edi
        goto loc_0050B06D;  // 0050B069 jmp 0x0050B06D
    }
    c.eax = 0u;  // 0050B06B xor eax, eax
loc_0050B06D:
    Push(c, 0x0u);  // 0050B06D push 0x00
    Push(c, c.eax);  // 0050B06F push eax
    Push(c, c.edi);  // 0050B070 push edi
    Push(c, 0x0u);  // 0050B071 push 0x00
    Push(c, 0x0u);  // 0050B073 push 0x00
    Push(c, 0x0u);  // 0050B075 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050B07D);  // 0050B077 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0050B07D add esp, 0x18
    Push(c, 0x8014C8u);  // 0050B080 push 0x8014C8
    c.ecx = c.esp + 0x6Cu;  // 0050B085 lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x0050B08E);  // 0050B089 call 0x0011EB50
    Push(c, 0x0u);  // 0050B08E push 0x00
    Push(c, 0x0u);  // 0050B090 push 0x00
    Push(c, 0x0u);  // 0050B092 push 0x00
    c.eax = c.esp + 0x74u;  // 0050B094 lea eax, [esp+0x74]
    Push(c, 0xD786B4Cu);  // 0050B098 push 0xD786B4C
    Push(c, c.eax);  // 0050B09D push eax
    W32(c.esp + 0x74u, 0x5u);  // 0050B09E mov dword ptr [esp+0x74], 0x05
    CallAt(c, R32(0x9221C4u), 0x0050B0AC);  // 0050B0A6 call [0x009221C4]
    Push(c, c.eax);  // 0050B0AC push eax
    CallAt(c, R32(0x922568u), 0x0050B0B3);  // 0050B0AD call [0x00922568]
    c.esp = c.esp + 0x18u;  // 0050B0B3 add esp, 0x18
    c.ecx = c.esp + 0x68u;  // 0050B0B6 lea ecx, [esp+0x68]
    W32(c.esp + 0x60u, c.ebp);  // 0050B0BA mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x0050B0C3);  // 0050B0BE call 0x0011D640
    c.ecx = R32(c.esp + 0x58u);  // 0050B0C3 mov ecx, [esp+0x58]
    c.edi = Pop(c);  // 0050B0C7 pop edi
    c.esi = Pop(c);  // 0050B0C8 pop esi
    c.ebp = Pop(c);  // 0050B0C9 pop ebp
    W32(c.fs_base, c.ecx);  // 0050B0CA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0050B0D1 pop ebx
    c.esp = c.esp + 0x54u;  // 0050B0D2 add esp, 0x54
    return Ret(c);  // 0050B0D5 ret
}

// BroLvl_kasserine_pass_Event3BigBattle (00521F00): calls the script interface's GScr_GetEntArray ("player_tank"), Scr_Wait, the script interface's Scr_QueueNotify (3 times), Mission_Call13BE00_Level ("e3_bigbattle_spawners"), Mission_Call13BE00_Level ("e3_us_spawners"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_Vehicle_SetTurretTargetEnt, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_str_PROLOGUE ("event2_foxhole_1_0"), Scr_Wait, Scr_HashName ("nokill"), the script interface's Scr_QueueNotify, Scr_Wait, the script interface's GScr_SetHudMode, the script interface's Ent_Set29C, Scr_StartThread_ent_ent_b_b_f_b_i_KASSPASS, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_HashName ("destroy tanks with halftrack objective complete"), the script interface's Scr_QueueNotify, Scr_WaitTill, Scr_Wait, the script interface's GScr_SetModel ("v_M3A1_Halftrack_75mm_d1"), the script interface's GScr_PlaySound ("vehicle_explode"), the script interface's GScr_Vehicle_Kill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x3F800000, 0x342781BD, 0x259ADC91, 0x4ABD9E72, 0x40A00000, 0x2C5B1495, 0x40800000); threads of BroLvl_kasserine_pass_Event3Tiger, BroLvl_kasserine_pass_Event3GermansRetreat, BroLvl_kasserine_pass_Event3TigerBattleGoals, BroLvl_kasserine_pass_ThrowPlayer, BroLvl_kasserine_pass_GetToFoxholesObjective, BroLvl_kasserine_pass_StopScriptedTargetting; in an SEH frame, its script strings released
void BroLvl_kasserine_pass_Event3BigBattle(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00521F00 push 0xFFFFFFFF
    Push(c, 0x3489B0u);  // 00521F02 push 0x3489B0
    c.eax = R32(c.fs_base);  // 00521F07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00521F0D push eax
    W32(c.fs_base, c.esp);  // 00521F0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00521F15 sub esp, 0x20
    Push(c, c.ebx);  // 00521F18 push ebx
    Push(c, c.ebp);  // 00521F19 push ebp
    Push(c, c.esi);  // 00521F1A push esi
    Push(c, c.edi);  // 00521F1B push edi
    Push(c, 0x82DD9Cu);  // 00521F1C push 0x82DD9C
    c.ecx = c.esp + 0x18u;  // 00521F21 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00521F2A);  // 00521F25 call 0x0011EB50
    Push(c, 0x0u);  // 00521F2A push 0x00
    Push(c, 0x0u);  // 00521F2C push 0x00
    Push(c, 0x0u);  // 00521F2E push 0x00
    c.eax = c.esp + 0x20u;  // 00521F30 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00521F34 push 0xD786B4C
    Push(c, c.eax);  // 00521F39 push eax
    W32(c.esp + 0x4Cu, 0x0u);  // 00521F3A mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00521F48);  // 00521F42 call [0x009221C4]
    c.edi = c.eax;  // 00521F48 mov edi, eax
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00521F4A or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00521F4D add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00521F50 lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.edi);  // 00521F54 mov [esp+0x1C], edi
    W32(c.esp + 0x38u, c.ebp);  // 00521F58 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x00521F61);  // 00521F5C call 0x0011D640
    c.eax = R32(0x921DBCu);  // 00521F61 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x930u);  // 00521F66 mov ecx, [eax+0x930]
    c.edx = 0u;  // 00521F6C xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 00521F70 setnle dl
    c.ecx = c.edx;  // 00521F73 mov ecx, edx
    if (c.ecx == 0) goto loc_00521FA5;  // 00521F77 jz 0x00521FA5
    c.esp = c.esp;  // 00521F79 lea esp, [esp]
loc_00521F80:
    Push(c, 0x3F800000u);  // 00521F80 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00521F8A);  // 00521F85 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 00521F8A mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x930u);  // 00521F8F mov ecx, [eax+0x930]
    c.edx = 0u;  // 00521F95 xor edx, edx
    c.esp = c.esp + 0x4u;  // 00521F97 add esp, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 00521F9C setnle dl
    c.ecx = c.edx;  // 00521F9F mov ecx, edx
    if (c.ecx != 0) goto loc_00521F80;  // 00521FA3 jnz 0x00521F80
loc_00521FA5:
    c.eax = R32(c.eax + 0x4u);  // 00521FA5 mov eax, [eax+0x04]
    Push(c, 0x342781BDu);  // 00521FA8 push 0x342781BD
    Push(c, c.eax);  // 00521FAD push eax
    CallAt(c, R32(0x9221A4u), 0x00521FB4);  // 00521FAE call [0x009221A4]
    c.eax = R32(0x921DBCu);  // 00521FB4 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 00521FB9 add esp, 0x08
    if (c.eax != 0) {  // 00521FBE jz 0x00521FC5
        c.eax = c.eax + 0x4u;  // 00521FC0 add eax, 0x04
        goto loc_00521FC7;  // 00521FC3 jmp 0x00521FC7
    }
    c.eax = 0u;  // 00521FC5 xor eax, eax
loc_00521FC7:
    c.eax = R32(c.eax);  // 00521FC7 mov eax, [eax]
    Push(c, 0x259ADC91u);  // 00521FC9 push 0x259ADC91
    Push(c, c.eax);  // 00521FCE push eax
    CallAt(c, R32(0x9221A4u), 0x00521FD5);  // 00521FCF call [0x009221A4]
    c.eax = R32(0x921DBCu);  // 00521FD5 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 00521FDA add esp, 0x08
    if (c.eax != 0) {  // 00521FDF jz 0x00521FE6
        c.eax = c.eax + 0x4u;  // 00521FE1 add eax, 0x04
        goto loc_00521FE8;  // 00521FE4 jmp 0x00521FE8
    }
    c.eax = 0u;  // 00521FE6 xor eax, eax
loc_00521FE8:
    c.eax = R32(c.eax);  // 00521FE8 mov eax, [eax]
    Push(c, 0x4ABD9E72u);  // 00521FEA push 0x4ABD9E72
    Push(c, c.eax);  // 00521FEF push eax
    CallAt(c, R32(0x9221A4u), 0x00521FF6);  // 00521FF0 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 00521FF6 add esp, 0x04
    c.ecx = c.esp;  // 00521FF9 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00521FFB mov [esp+0x1C], esp
    Push(c, 0x8001B4u);  // 00521FFF push 0x8001B4
    CallAt(c, 0x0011EB50, 0x00522009);  // 00522004 call 0x0011EB50
    CallAt(c, 0x0013BFC0, 0x0052200E);  // 00522009 call 0x0013BFC0
    c.ecx = c.esp;  // 0052200E mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00522010 mov [esp+0x1C], esp
    Push(c, 0x800190u);  // 00522014 push 0x800190
    CallAt(c, 0x0011EB50, 0x0052201E);  // 00522019 call 0x0011EB50
    CallAt(c, 0x0013BFC0, 0x00522023);  // 0052201E call 0x0013BFC0
    Push(c, 0xCu);  // 00522023 push 0x0C
    CallAt(c, R32(0x922928u), 0x0052202B);  // 00522025 call [0x00922928]
    c.esi = R32(c.esp + 0x48u);  // 0052202B mov esi, [esp+0x48]
    c.esp = c.esp + 0x8u;  // 0052202F add esp, 0x08
    if (c.eax != 0) {  // 00522034 jz 0x00522048
        W32(c.eax, 0x7F5BA0u);  // 00522036 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x521B90u);  // 0052203C mov dword ptr [eax+0x04], 0x521B90
        W32(c.eax + 0x8u, c.esi);  // 00522043 mov [eax+0x08], esi
        goto loc_0052204A;  // 00522046 jmp 0x0052204A
    }
    c.eax = 0u;  // 00522048 xor eax, eax
loc_0052204A:
    Push(c, 0x0u);  // 0052204A push 0x00
    Push(c, c.eax);  // 0052204C push eax
    Push(c, c.esi);  // 0052204D push esi
    Push(c, 0x0u);  // 0052204E push 0x00
    Push(c, 0x0u);  // 00522050 push 0x00
    Push(c, 0x0u);  // 00522052 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0052205A);  // 00522054 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 0052205A mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0052205F add esp, 0x18
    if (c.eax != 0) {  // 00522064 jz 0x0052206B
        c.ecx = c.eax + 0x4u;  // 00522066 lea ecx, [eax+0x04]
        goto loc_0052206D;  // 00522069 jmp 0x0052206D
    }
    c.ecx = 0u;  // 0052206B xor ecx, ecx
loc_0052206D:
    c.eax = 0x6E36611Au;  // 0052206D mov eax, 0x6E36611A
    Push(c, c.eax);  // 00522072 push eax
    Push(c, c.ecx);  // 00522073 push ecx
    c.ecx = R32(c.ecx);  // 00522074 mov ecx, [ecx]
    c.eax = c.esp;  // 00522076 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00522078 mov [esp+0x48], esp
    W32(c.eax, c.ecx);  // 0052207C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00522083);  // 0052207E call 0x0011E570
    c.xmm[0] = X86Xmm{};  // 00522083 xorps xmm0, xmm0
    c.edx = R32(0x921DBCu);  // 00522086 mov edx, [0x00921DBC]
    c.ecx = c.esp + 0x2Cu;  // 0052208C lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00522090 push ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00522091 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00522097 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0052209D movss [esp+0x38], xmm0
    c.eax = R32(c.edx + 0x9B4u);  // 005220A3 mov eax, [edx+0x9B4]
    Push(c, c.edi);  // 005220A9 push edi
    Push(c, c.eax);  // 005220AA push eax
    CallAt(c, R32(0x9228CCu), 0x005220B1);  // 005220AB call [0x009228CC]
    Push(c, 0xCu);  // 005220B1 push 0x0C
    CallAt(c, R32(0x922928u), 0x005220B9);  // 005220B3 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 005220B9 add esp, 0x18
    if (c.eax != 0) {  // 005220BE jz 0x005220D2
        W32(c.eax, 0x7F5BA0u);  // 005220C0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x515AE0u);  // 005220C6 mov dword ptr [eax+0x04], 0x515AE0
        W32(c.eax + 0x8u, c.esi);  // 005220CD mov [eax+0x08], esi
        goto loc_005220D4;  // 005220D0 jmp 0x005220D4
    }
    c.eax = 0u;  // 005220D2 xor eax, eax
loc_005220D4:
    Push(c, 0x0u);  // 005220D4 push 0x00
    Push(c, c.eax);  // 005220D6 push eax
    Push(c, c.esi);  // 005220D7 push esi
    Push(c, 0x0u);  // 005220D8 push 0x00
    Push(c, 0x0u);  // 005220DA push 0x00
    Push(c, 0x0u);  // 005220DC push 0x00
    CallAt(c, R32(0x92216Cu), 0x005220E4);  // 005220DE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005220E4 add esp, 0x18
    Push(c, 0x80075Cu);  // 005220E7 push 0x80075C
    c.ecx = c.esp + 0x44u;  // 005220EC lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x005220F5);  // 005220F0 call 0x0011EB50
    Push(c, c.eax);  // 005220F5 push eax
    Push(c, c.ecx);  // 005220F6 push ecx
    c.eax = c.esp;  // 005220F7 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005220F9 mov [esp+0x20], esp
    Push(c, 0x500340u);  // 005220FD push 0x500340
    Push(c, 0x0u);  // 00522102 push 0x00
    Push(c, 0x0u);  // 00522104 push 0x00
    Push(c, 0x0u);  // 00522106 push 0x00
    c.ebx = 0x1u;  // 00522108 mov ebx, 0x01
    Push(c, 0x0u);  // 0052210D push 0x00
    W32(c.esp + 0x54u, c.ebx);  // 0052210F mov [esp+0x54], ebx
    W32(c.eax, c.esi);  // 00522113 mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x0052211A);  // 00522115 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0052211A add esp, 0x1C
    c.ecx = c.esp + 0x40u;  // 0052211D lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.ebp);  // 00522121 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x0052212A);  // 00522125 call 0x0011D640
    Push(c, 0x40A00000u);  // 0052212A push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00522134);  // 0052212F call 0x0011E4F0
    c.edx = c.esp + 0x44u;  // 00522134 lea edx, [esp+0x44]
    Push(c, 0x8007BCu);  // 00522138 push 0x8007BC
    Push(c, c.edx);  // 0052213D push edx
    CallAt(c, 0x0011D890, 0x00522143);  // 0052213E call 0x0011D890
    c.eax = R32(c.eax);  // 00522143 mov eax, [eax]
    Push(c, c.eax);  // 00522145 push eax
    Push(c, c.edi);  // 00522146 push edi
    CallAt(c, R32(0x9221A4u), 0x0052214D);  // 00522147 call [0x009221A4]
    Push(c, 0x0u);  // 0052214D push 0x00
    CallAt(c, 0x0011E4F0, 0x00522154);  // 0052214F call 0x0011E4F0
    Push(c, 0x0u);  // 00522154 push 0x00
    CallAt(c, R32(0x922360u), 0x0052215C);  // 00522156 call [0x00922360]
    c.eax = R32(0x921DD0u);  // 0052215C mov eax, [0x00921DD0]
    Push(c, c.ebx);  // 00522161 push ebx
    Push(c, c.eax);  // 00522162 push eax
    CallAt(c, R32(0x92255Cu), 0x00522169);  // 00522163 call [0x0092255C]
    c.esp = c.esp + 0x24u;  // 00522169 add esp, 0x24
    LoadSS(c, 0, R32(0x922EACu));  // 0052216C movss xmm0, dword ptr [0x00922EAC]
    c.ecx = c.esp + 0x14u;  // 00522174 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00522178 push ecx
    c.edx = c.esp + 0x44u;  // 00522179 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0052217D push edx
    c.eax = c.esp + 0x20u;  // 0052217E lea eax, [esp+0x20]
    Push(c, c.eax);  // 00522182 push eax
    c.ecx = c.esp + 0x1Eu;  // 00522183 lea ecx, [esp+0x1E]
    Push(c, c.ecx);  // 00522187 push ecx
    c.edx = c.esp + 0x23u;  // 00522188 lea edx, [esp+0x23]
    Push(c, c.edx);  // 0052218C push edx
    c.eax = c.esp + 0x30u;  // 0052218D lea eax, [esp+0x30]
    Push(c, c.eax);  // 00522191 push eax
    Push(c, c.ecx);  // 00522192 push ecx
    c.ecx = R32(0x921DBCu);  // 00522193 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x9B4u);  // 00522199 mov edx, [ecx+0x9B4]
    c.eax = c.esp;  // 0052219F mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 005221A1 mov [esp+0x3C], esp
    Push(c, 0x4F95E0u);  // 005221A5 push 0x4F95E0
    Push(c, 0x0u);  // 005221AA push 0x00
    Push(c, 0x0u);  // 005221AC push 0x00
    Push(c, 0x0u);  // 005221AE push 0x00
    Push(c, 0x0u);  // 005221B0 push 0x00
    W32(c.esp + 0x44u, c.ebx);  // 005221B2 mov [esp+0x44], ebx
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 005221B6 mov byte ptr [esp+0x70], bl
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005221BA movss [esp+0x48], xmm0
    W8(c.esp + 0x42u, uint8_t(0x0u));  // 005221C0 mov byte ptr [esp+0x42], 0x00
    W8(c.esp + 0x43u, uint8_t(0x0u));  // 005221C5 mov byte ptr [esp+0x43], 0x00
    W32(c.eax, c.edx);  // 005221CA mov [eax], edx
    CallAt(c, 0x0052CCD0, 0x005221D1);  // 005221CC call 0x0052CCD0
    c.esp = c.esp + 0x30u;  // 005221D1 add esp, 0x30
    c.eax = 0x65544C4u;  // 005221D4 mov eax, 0x65544C4
    Push(c, c.eax);  // 005221D9 push eax
    Push(c, c.ecx);  // 005221DA push ecx
    c.ecx = R32(0x921DBCu);  // 005221DB mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x9B4u);  // 005221E1 mov edx, [ecx+0x9B4]
    c.eax = c.esp;  // 005221E7 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005221E9 mov [esp+0x48], esp
    W32(c.eax, c.edx);  // 005221ED mov [eax], edx
    CallAt(c, 0x0011E570, 0x005221F4);  // 005221EF call 0x0011E570
    Push(c, 0xCu);  // 005221F4 push 0x0C
    CallAt(c, R32(0x922928u), 0x005221FC);  // 005221F6 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 005221FC add esp, 0x0C
    if (c.eax != 0) {  // 00522201 jz 0x00522215
        W32(c.eax, 0x7F5BA0u);  // 00522203 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5009D0u);  // 00522209 mov dword ptr [eax+0x04], 0x5009D0
        W32(c.eax + 0x8u, c.edi);  // 00522210 mov [eax+0x08], edi
        goto loc_00522217;  // 00522213 jmp 0x00522217
    }
    c.eax = 0u;  // 00522215 xor eax, eax
loc_00522217:
    Push(c, 0x0u);  // 00522217 push 0x00
    Push(c, c.eax);  // 00522219 push eax
    Push(c, c.edi);  // 0052221A push edi
    Push(c, 0x0u);  // 0052221B push 0x00
    Push(c, 0x0u);  // 0052221D push 0x00
    Push(c, 0x0u);  // 0052221F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00522227);  // 00522221 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00522227 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0052222C add esp, 0x18
    if (c.eax != 0) {  // 00522231 jz 0x00522238
        c.ebx = c.eax + 0x4u;  // 00522233 lea ebx, [eax+0x04]
        goto loc_0052223A;  // 00522236 jmp 0x0052223A
    }
    c.ebx = 0u;  // 00522238 xor ebx, ebx
loc_0052223A:
    c.eax = c.esp + 0x40u;  // 0052223A lea eax, [esp+0x40]
    Push(c, 0x7FF89Cu);  // 0052223E push 0x7FF89C
    Push(c, c.eax);  // 00522243 push eax
    CallAt(c, 0x0011D890, 0x00522249);  // 00522244 call 0x0011D890
    c.eax = R32(c.eax);  // 00522249 mov eax, [eax]
    c.ecx = R32(c.ebx);  // 0052224B mov ecx, [ebx]
    Push(c, c.eax);  // 0052224D push eax
    Push(c, c.ecx);  // 0052224E push ecx
    CallAt(c, R32(0x9221A4u), 0x00522255);  // 0052224F call [0x009221A4]
    c.eax = R32(0x921DBCu);  // 00522255 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x10u;  // 0052225A add esp, 0x10
    if (c.eax != 0) {  // 0052225F jz 0x00522266
        c.ecx = c.eax + 0x4u;  // 00522261 lea ecx, [eax+0x04]
        goto loc_00522268;  // 00522264 jmp 0x00522268
    }
    c.ecx = 0u;  // 00522266 xor ecx, ecx
loc_00522268:
    c.eax = 0xB5B13719u;  // 00522268 mov eax, 0xB5B13719
    Push(c, c.eax);  // 0052226D push eax
    Push(c, c.ecx);  // 0052226E push ecx
    c.ecx = R32(c.ecx);  // 0052226F mov ecx, [ecx]
    c.eax = c.esp;  // 00522271 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00522273 mov [esp+0x48], esp
    W32(c.eax, c.ecx);  // 00522277 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0052227E);  // 00522279 call 0x0011E570
    Push(c, 0x0u);  // 0052227E push 0x00
    CallAt(c, 0x0011E4F0, 0x00522285);  // 00522280 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00522285 add esp, 0x0C
    Push(c, 0x7FA26Cu);  // 00522288 push 0x7FA26C
    c.ecx = c.esp + 0x44u;  // 0052228D lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x00522296);  // 00522291 call 0x0011EB50
    Push(c, 0x0u);  // 00522296 push 0x00
    c.edx = c.esp + 0x44u;  // 00522298 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0052229C push edx
    Push(c, c.edi);  // 0052229D push edi
    W32(c.esp + 0x44u, 0x2u);  // 0052229E mov dword ptr [esp+0x44], 0x02
    CallAt(c, R32(0x922548u), 0x005222AC);  // 005222A6 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005222AC add esp, 0x0C
    c.ecx = c.esp + 0x40u;  // 005222AF lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.ebp);  // 005222B3 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x005222BC);  // 005222B7 call 0x0011D640
    Push(c, 0x7F4E40u);  // 005222BC push 0x7F4E40
    c.ecx = c.esp + 0x44u;  // 005222C1 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x005222CA);  // 005222C5 call 0x0011EB50
    Push(c, 0x0u);  // 005222CA push 0x00
    Push(c, 0x0u);  // 005222CC push 0x00
    Push(c, 0x2C5B1495u);  // 005222CE push 0x2C5B1495
    c.eax = c.esp + 0x4Cu;  // 005222D3 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 005222D7 push eax
    Push(c, c.edi);  // 005222D8 push edi
    W32(c.esp + 0x4Cu, 0x3u);  // 005222D9 mov dword ptr [esp+0x4C], 0x03
    CallAt(c, R32(0x9221DCu), 0x005222E7);  // 005222E1 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005222E7 add esp, 0x14
    c.ecx = c.esp + 0x40u;  // 005222EA lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.ebp);  // 005222EE mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x005222F7);  // 005222F2 call 0x0011D640
    Push(c, c.edi);  // 005222F7 push edi
    CallAt(c, R32(0x92289Cu), 0x005222FE);  // 005222F8 call [0x0092289C]
    Push(c, 0xCu);  // 005222FE push 0x0C
    CallAt(c, R32(0x922928u), 0x00522306);  // 00522300 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00522306 add esp, 0x08
    if (c.eax != 0) {  // 0052230B jz 0x0052231F
        W32(c.eax, 0x7F5BA0u);  // 0052230D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5107F0u);  // 00522313 mov dword ptr [eax+0x04], 0x5107F0
        W32(c.eax + 0x8u, c.esi);  // 0052231A mov [eax+0x08], esi
        goto loc_00522321;  // 0052231D jmp 0x00522321
    }
    c.eax = 0u;  // 0052231F xor eax, eax
loc_00522321:
    Push(c, 0x0u);  // 00522321 push 0x00
    Push(c, c.eax);  // 00522323 push eax
    Push(c, c.esi);  // 00522324 push esi
    Push(c, 0x0u);  // 00522325 push 0x00
    Push(c, 0x0u);  // 00522327 push 0x00
    Push(c, 0x0u);  // 00522329 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00522331);  // 0052232B call [0x0092216C]
    Push(c, 0x0u);  // 00522331 push 0x00
    CallAt(c, 0x0011E4F0, 0x00522338);  // 00522333 call 0x0011E4F0
    c.ecx = R32(0x921DBCu);  // 00522338 mov ecx, [0x00921DBC]
    c.esi = R32(c.ecx + 0x9B4u);  // 0052233E mov esi, [ecx+0x9B4]
    Push(c, 0xCu);  // 00522344 push 0x0C
    CallAt(c, R32(0x922928u), 0x0052234C);  // 00522346 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 0052234C add esp, 0x20
    if (c.eax != 0) {  // 00522351 jz 0x00522365
        W32(c.eax, 0x7F5BA0u);  // 00522353 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x500220u);  // 00522359 mov dword ptr [eax+0x04], 0x500220
        W32(c.eax + 0x8u, c.esi);  // 00522360 mov [eax+0x08], esi
        goto loc_00522367;  // 00522363 jmp 0x00522367
    }
    c.eax = 0u;  // 00522365 xor eax, eax
loc_00522367:
    Push(c, 0x0u);  // 00522367 push 0x00
    Push(c, c.eax);  // 00522369 push eax
    Push(c, c.esi);  // 0052236A push esi
    Push(c, 0x0u);  // 0052236B push 0x00
    Push(c, 0x0u);  // 0052236D push 0x00
    Push(c, 0x0u);  // 0052236F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00522377);  // 00522371 call [0x0092216C]
    Push(c, 0x40800000u);  // 00522377 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x00522381);  // 0052237C call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 00522381 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x1Cu;  // 00522386 add esp, 0x1C
    if (c.eax != 0) {  // 0052238B jz 0x00522392
        c.eax = c.eax + 0x4u;  // 0052238D add eax, 0x04
        goto loc_00522394;  // 00522390 jmp 0x00522394
    }
    c.eax = 0u;  // 00522392 xor eax, eax
loc_00522394:
    c.esi = R32(c.eax);  // 00522394 mov esi, [eax]
    Push(c, 0xCu);  // 00522396 push 0x0C
    CallAt(c, R32(0x922928u), 0x0052239E);  // 00522398 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052239E add esp, 0x04
    if (c.eax != 0) {  // 005223A3 jz 0x005223B7
        W32(c.eax, 0x7F5BA0u);  // 005223A5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x501520u);  // 005223AB mov dword ptr [eax+0x04], 0x501520
        W32(c.eax + 0x8u, c.esi);  // 005223B2 mov [eax+0x08], esi
        goto loc_005223B9;  // 005223B5 jmp 0x005223B9
    }
    c.eax = 0u;  // 005223B7 xor eax, eax
loc_005223B9:
    Push(c, 0x0u);  // 005223B9 push 0x00
    Push(c, c.eax);  // 005223BB push eax
    Push(c, c.esi);  // 005223BC push esi
    Push(c, 0x0u);  // 005223BD push 0x00
    Push(c, 0x0u);  // 005223BF push 0x00
    Push(c, 0x0u);  // 005223C1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005223C9);  // 005223C3 call [0x0092216C]
    c.ecx = R32(c.esp + 0x48u);  // 005223C9 mov ecx, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 005223CD add esp, 0x18
    c.edi = Pop(c);  // 005223D0 pop edi
    c.esi = Pop(c);  // 005223D1 pop esi
    c.ebp = Pop(c);  // 005223D2 pop ebp
    W32(c.fs_base, c.ecx);  // 005223D3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005223DA pop ebx
    c.esp = c.esp + 0x2Cu;  // 005223DB add esp, 0x2C
    return Ret(c);  // 005223DE ret
}

// BroLvl_kasserine_pass_Event6EngineersDone (005272D0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_RandomInt, the script interface's Ent_Set29C, DynArray_ReserveInt0_PROLOGUE, ScrCall_ScrPathNode_GetTarget, the script interface's GScr_GetEntArray, the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("goal"), Scr_Wait, ScrField_hasweapon, BroScr_PutGunInHand, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's GScr_Delete, ScrField_hasweapon, BroScr_PutGunInHand, the script interface's Ent_Set29C, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "e6_engineer_done_"), the script interface's GScr_IsAlive, the script interface's GScr_SetGoalPosFromNode, Scr_WaitTillTimeout; sets to 1 the byte +0x60 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_pass_Event7ConvoyVehicles; in an SEH frame, its script strings released
void BroLvl_kasserine_pass_Event6EngineersDone(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005272D0 push 0xFFFFFFFF
    Push(c, 0x348E2Bu);  // 005272D2 push 0x348E2B
    c.eax = R32(c.fs_base);  // 005272D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005272DD push eax
    W32(c.fs_base, c.esp);  // 005272DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 005272E5 sub esp, 0x48
    c.eax = R32(0x8C8600u);  // 005272E8 mov eax, [0x008C8600]
    c.edx = R32(0x8C860Cu);  // 005272ED mov edx, [0x008C860C]
    c.ecx = R32(0x8C85F4u);  // 005272F3 mov ecx, [0x008C85F4]
    W32(c.esp + 0x4u, c.eax);  // 005272F9 mov [esp+0x04], eax
    c.eax = R32(0x921DBCu);  // 005272FD mov eax, [0x00921DBC]
    W32(c.esp, 0x0u);  // 00527302 mov dword ptr [esp], 0x00
    W32(c.esp + 0x10u, c.edx);  // 00527309 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x9A4u);  // 0052730D mov edx, [eax+0x9A4]
    c.edx = c.edx - 1u;  // 00527313 dec edx
    Push(c, c.ebx);  // 00527314 push ebx
    W32(c.eax + 0x9A4u, c.edx);  // 00527315 mov [eax+0x9A4], edx
    c.eax = R32(0x921DBCu);  // 0052731B mov eax, [0x00921DBC]
    Push(c, c.ebp);  // 00527320 push ebp
    W32(c.esp + 0x14u, c.ecx);  // 00527321 mov [esp+0x14], ecx
    ua = R32(c.eax + 0x9A4u); ub = 0x6u;
    Push(c, c.esi);  // 0052732C push esi
    Push(c, c.edi);  // 0052732D push edi
    if (ua != ub) goto loc_0052736E;  // 0052732E jnz 0x0052736E
    c.esi = R32(c.eax + 0x4u);  // 00527330 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 00527333 push 0x0C
    CallAt(c, R32(0x922928u), 0x0052733B);  // 00527335 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052733B add esp, 0x04
    if (c.eax != 0) {  // 00527340 jz 0x00527354
        W32(c.eax, 0x7F5BA0u);  // 00527342 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x525910u);  // 00527348 mov dword ptr [eax+0x04], 0x525910
        W32(c.eax + 0x8u, c.esi);  // 0052734F mov [eax+0x08], esi
        goto loc_00527356;  // 00527352 jmp 0x00527356
    }
    c.eax = 0u;  // 00527354 xor eax, eax
loc_00527356:
    Push(c, 0x0u);  // 00527356 push 0x00
    Push(c, c.eax);  // 00527358 push eax
    Push(c, c.esi);  // 00527359 push esi
    Push(c, 0x0u);  // 0052735A push 0x00
    Push(c, 0x0u);  // 0052735C push 0x00
    Push(c, 0x0u);  // 0052735E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00527366);  // 00527360 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00527366 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0052736B add esp, 0x18
loc_0052736E:
    c.ecx = R32(c.eax + 0x9A4u);  // 0052736E mov ecx, [eax+0x9A4]
    if (int32_t(c.ecx) < 0) goto loc_0052766F;  // 00527376 jl 0x0052766F
    Push(c, 0x3u);  // 0052737C push 0x03
    CallAt(c, R32(0x92222Cu), 0x00527384);  // 0052737E call [0x0092222C]
    c.esi = R32(c.esp + 0x6Cu);  // 00527384 mov esi, [esp+0x6C]
    c.ebx = c.eax;  // 00527388 mov ebx, eax
    Push(c, 0x0u);  // 0052738A push 0x00
    Push(c, c.esi);  // 0052738C push esi
    c.ebx = c.ebx + 0x3u;  // 0052738D add ebx, 0x03
    CallAt(c, R32(0x92255Cu), 0x00527396);  // 00527390 call [0x0092255C]
    c.ebp = R32(0x921DBCu);  // 00527396 mov ebp, [0x00921DBC]
    c.edi = R32(c.ebp + 0x9A4u);  // 0052739C mov edi, [ebp+0x9A4]
    c.eax = R32(c.ebp + 0x990u);  // 005273A2 mov eax, [ebp+0x990]
    c.ebp = c.ebp + 0x988u;  // 005273A8 add ebp, 0x988
    c.esp = c.esp + 0xCu;  // 005273AE add esp, 0x0C
    if (c.edi >= c.eax) {  // 005273B3 jb 0x005273C4
        c.ecx = c.edi + 0x4u;  // 005273B5 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 005273B8 push ecx
        c.edx = c.edi + 0x1u;  // 005273B9 lea edx, [edi+0x01]
        Push(c, c.edx);  // 005273BC push edx
        c.ecx = c.ebp;  // 005273BD mov ecx, ebp
        CallAt(c, 0x0045D480, 0x005273C4);  // 005273BF call 0x0045D480
    }
    c.eax = R32(c.ebp);  // 005273C4 mov eax, [ebp]
    c.ecx = R32(c.eax + c.edi * 4);  // 005273C7 mov ecx, [eax+edi*4]
    c.eax = c.eax + c.edi * 4;  // 005273CA lea eax, [eax+edi*4]
    c.edx = c.esp + 0x18u;  // 005273CD lea edx, [esp+0x18]
    W32(c.esp + 0x10u, c.ecx);  // 005273D1 mov [esp+0x10], ecx
    Push(c, c.edx);  // 005273D5 push edx
    c.ecx = c.esp + 0x14u;  // 005273D6 lea ecx, [esp+0x14]
    CallAt(c, 0x00119A80, 0x005273DF);  // 005273DA call 0x00119A80
    c.edi = 0u;  // 005273DF xor edi, edi
    Push(c, c.edi);  // 005273E1 push edi
    Push(c, c.edi);  // 005273E2 push edi
    Push(c, c.edi);  // 005273E3 push edi
    Push(c, 0xD786B4Cu);  // 005273E4 push 0xD786B4C
    Push(c, c.eax);  // 005273E9 push eax
    W32(c.esp + 0x74u, c.edi);  // 005273EA mov [esp+0x74], edi
    CallAt(c, R32(0x9221C4u), 0x005273F4);  // 005273EE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005273F4 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005273F7 lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.eax);  // 005273FB mov [esp+0x24], eax
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 005273FF mov dword ptr [esp+0x60], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0052740C);  // 00527407 call 0x0011D640
    c.eax = c.esp + 0x10u;  // 0052740C lea eax, [esp+0x10]
    Push(c, c.eax);  // 00527410 push eax
    Push(c, c.esi);  // 00527411 push esi
    CallAt(c, R32(0x922688u), 0x00527418);  // 00527412 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00527418 add esp, 0x08
    Push(c, 0x83AD18u);  // 0052741B push 0x83AD18
    Push(c, c.ecx);  // 00527420 push ecx
    c.eax = c.esp;  // 00527421 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00527423 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00527427 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0052742E);  // 00527429 call 0x0011E750
    Push(c, 0x3F800000u);  // 0052742E push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00527438);  // 00527433 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00527438 add esp, 0x08
    c.eax = c.esp;  // 0052743B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0052743D mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00527441 mov [eax], esi
    CallAt(c, 0x001951F0, 0x00527448);  // 00527443 call 0x001951F0
    W32(c.eax, c.edi);  // 00527448 mov [eax], edi
    c.esp = c.esp + 0x4u;  // 0052744A add esp, 0x04
    c.eax = 0x36B1A5u;  // 0052744D mov eax, 0x36B1A5
    Push(c, c.eax);  // 00527452 push eax
    Push(c, c.ecx);  // 00527453 push ecx
    c.eax = c.esp;  // 00527454 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00527456 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0052745A mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x00527461);  // 0052745C call 0x001AD3F0
    c.ecx = c.esp + 0x48u;  // 00527461 lea ecx, [esp+0x48]
    Push(c, c.esi);  // 00527465 push esi
    Push(c, c.ecx);  // 00527466 push ecx
    CallAt(c, R32(0x922BA0u), 0x0052746D);  // 00527467 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0052746D mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 0052746F mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 00527473 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00527476 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0052747A mov edx, [eax+0x08]
    c.eax = c.esp + 0x5Cu;  // 0052747D lea eax, [esp+0x5C]
    Push(c, c.esi);  // 00527481 push esi
    Push(c, c.eax);  // 00527482 push eax
    W32(c.esp + 0x48u, c.edx);  // 00527483 mov [esp+0x48], edx
    CallAt(c, R32(0x922B20u), 0x0052748D);  // 00527487 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0052748D mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 0052748F mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00527493 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x2Cu);  // 00527496 mov ecx, [esp+0x2C]
    W32(c.esp + 0x50u, c.edx);  // 0052749A mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 0052749E mov eax, [eax+0x08]
    Push(c, c.ecx);  // 005274A1 push ecx
    c.edx = c.esp + 0x44u;  // 005274A2 lea edx, [esp+0x44]
    Push(c, c.edx);  // 005274A6 push edx
    W32(c.esp + 0x5Cu, c.eax);  // 005274A7 mov [esp+0x5C], eax
    c.eax = c.esp + 0x54u;  // 005274AB lea eax, [esp+0x54]
    Push(c, c.eax);  // 005274AF push eax
    Push(c, 0x54E3B2B6u);  // 005274B0 push 0x54E3B2B6
    Push(c, c.esi);  // 005274B5 push esi
    CallAt(c, R32(0x9224C0u), 0x005274BC);  // 005274B6 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 005274BC add esp, 0x2C
    c.eax = 0x54E3B2B6u;  // 005274BF mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005274C4 push eax
    Push(c, c.ecx);  // 005274C5 push ecx
    c.eax = c.esp;  // 005274C6 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005274C8 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 005274CC mov [eax], esi
    CallAt(c, 0x0011E570, 0x005274D3);  // 005274CE call 0x0011E570
    c.eax = 0u;  // 005274D3 xor eax, eax
    c.esp = c.esp + 0x8u;  // 005274D5 add esp, 0x08
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(c.edi)) ? 1u : 0u);  // 005274DA setnle al
    if (c.eax == c.edi) goto loc_0052756C;  // 005274DF jz 0x0052756C
    c.ebp = 0x54E3B2B6u;  // 005274E5 mov ebp, 0x54E3B2B6
    c.ebx = c.ebx;  // 005274EA lea ebx, [ebx]
loc_005274F0:
    c.ecx = c.esp + 0x4Cu;  // 005274F0 lea ecx, [esp+0x4C]
    Push(c, c.esi);  // 005274F4 push esi
    Push(c, c.ecx);  // 005274F5 push ecx
    CallAt(c, R32(0x922BA0u), 0x005274FC);  // 005274F6 call [0x00922BA0]
    c.edx = R32(c.eax);  // 005274FC mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 005274FE mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00527502 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 00527505 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 00527509 mov edx, [eax+0x08]
    c.eax = c.esp + 0x48u;  // 0052750C lea eax, [esp+0x48]
    Push(c, c.esi);  // 00527510 push esi
    Push(c, c.eax);  // 00527511 push eax
    W32(c.esp + 0x4Cu, c.edx);  // 00527512 mov [esp+0x4C], edx
    CallAt(c, R32(0x922B20u), 0x0052751C);  // 00527516 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0052751C mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0052751E mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 00527522 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x2Cu);  // 00527525 mov ecx, [esp+0x2C]
    W32(c.esp + 0x3Cu, c.edx);  // 00527529 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0052752D mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00527530 push ecx
    c.edx = c.esp + 0x48u;  // 00527531 lea edx, [esp+0x48]
    Push(c, c.edx);  // 00527535 push edx
    W32(c.esp + 0x48u, c.eax);  // 00527536 mov [esp+0x48], eax
    c.eax = c.esp + 0x40u;  // 0052753A lea eax, [esp+0x40]
    Push(c, c.eax);  // 0052753E push eax
    Push(c, 0x54E3B2B6u);  // 0052753F push 0x54E3B2B6
    Push(c, c.esi);  // 00527544 push esi
    CallAt(c, R32(0x9224C0u), 0x0052754B);  // 00527545 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0052754B add esp, 0x24
    Push(c, c.ebp);  // 0052754E push ebp
    Push(c, c.ecx);  // 0052754F push ecx
    c.eax = c.esp;  // 00527550 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00527552 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00527556 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0052755D);  // 00527558 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0052755D add esp, 0x08
    c.edi = c.edi + 1u;  // 00527560 inc edi
    c.eax = 0u;  // 00527561 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ebx)) ? 1u : 0u);  // 00527565 setl al
    if (c.eax != 0) goto loc_005274F0;  // 0052756A jnz 0x005274F0
loc_0052756C:
    c.ecx = c.esp + 0x4Cu;  // 0052756C lea ecx, [esp+0x4C]
    Push(c, c.esi);  // 00527570 push esi
    Push(c, c.ecx);  // 00527571 push ecx
    CallAt(c, R32(0x922BA0u), 0x00527578);  // 00527572 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00527578 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 0052757A mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0052757E mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 00527581 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 00527585 mov edx, [eax+0x08]
    c.eax = c.esp + 0x48u;  // 00527588 lea eax, [esp+0x48]
    Push(c, c.esi);  // 0052758C push esi
    Push(c, c.eax);  // 0052758D push eax
    W32(c.esp + 0x4Cu, c.edx);  // 0052758E mov [esp+0x4C], edx
    CallAt(c, R32(0x922B20u), 0x00527598);  // 00527592 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00527598 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0052759A mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0052759E mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x30u);  // 005275A1 mov ecx, [esp+0x30]
    W32(c.esp + 0x3Cu, c.edx);  // 005275A5 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 005275A9 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 005275AC push ecx
    c.edx = c.esp + 0x48u;  // 005275AD lea edx, [esp+0x48]
    Push(c, c.edx);  // 005275B1 push edx
    W32(c.esp + 0x48u, c.eax);  // 005275B2 mov [esp+0x48], eax
    c.eax = c.esp + 0x40u;  // 005275B6 lea eax, [esp+0x40]
    Push(c, c.eax);  // 005275BA push eax
    Push(c, 0x54E3B2B6u);  // 005275BB push 0x54E3B2B6
    Push(c, c.esi);  // 005275C0 push esi
    CallAt(c, R32(0x9224C0u), 0x005275C7);  // 005275C1 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 005275C7 add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 005275CA mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 005275CF push eax
    Push(c, c.ecx);  // 005275D0 push ecx
    c.eax = c.esp;  // 005275D1 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005275D3 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 005275D7 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005275DE);  // 005275D9 call 0x0011E570
    c.ecx = R32(c.esp + 0x2Cu);  // 005275DE mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005275E2 push ecx
    CallAt(c, R32(0x922540u), 0x005275E9);  // 005275E3 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 005275E9 add esp, 0x08
    c.eax = c.esp;  // 005275EC mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005275EE mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 005275F2 mov [eax], esi
    CallAt(c, 0x001951F0, 0x005275F9);  // 005275F4 call 0x001951F0
    W32(c.eax, 0x1u);  // 005275F9 mov dword ptr [eax], 0x01
    c.esp = c.esp + 0x4u;  // 005275FF add esp, 0x04
    c.eax = 0x7151174u;  // 00527602 mov eax, 0x7151174
    Push(c, c.eax);  // 00527607 push eax
    Push(c, c.ecx);  // 00527608 push ecx
    c.eax = c.esp;  // 00527609 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0052760B mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 0052760F mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x00527616);  // 00527611 call 0x001AD3F0
    Push(c, 0x1u);  // 00527616 push 0x01
    Push(c, c.esi);  // 00527618 push esi
    CallAt(c, R32(0x92255Cu), 0x0052761F);  // 00527619 call [0x0092255C]
    Push(c, 0x10u);  // 0052761F push 0x10
    CallAt(c, R32(0x922928u), 0x00527627);  // 00527621 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 00527627 add esp, 0x14
    if (c.eax != 0) {  // 0052762C jz 0x00527647
        c.edx = R32(c.esp + 0x6Cu);  // 0052762E mov edx, [esp+0x6C]
        W32(c.eax, 0x7F4A1Cu);  // 00527632 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x5272D0u);  // 00527638 mov dword ptr [eax+0x04], 0x5272D0
        W32(c.eax + 0x8u, c.esi);  // 0052763F mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 00527642 mov [eax+0x0C], edx
        goto loc_00527649;  // 00527645 jmp 0x00527649
    }
    c.eax = 0u;  // 00527647 xor eax, eax
loc_00527649:
    Push(c, 0x0u);  // 00527649 push 0x00
    Push(c, c.eax);  // 0052764B push eax
    Push(c, c.esi);  // 0052764C push esi
    Push(c, 0x0u);  // 0052764D push 0x00
    Push(c, 0x0u);  // 0052764F push 0x00
    Push(c, 0x0u);  // 00527651 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00527659);  // 00527653 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00527659 add esp, 0x18
    c.ecx = R32(c.esp + 0x58u);  // 0052765C mov ecx, [esp+0x58]
    W32(c.fs_base, c.ecx);  // 00527660 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00527667 pop edi
    c.esi = Pop(c);  // 00527668 pop esi
    c.ebp = Pop(c);  // 00527669 pop ebp
    c.ebx = Pop(c);  // 0052766A pop ebx
    c.esp = c.esp + 0x54u;  // 0052766B add esp, 0x54
    return Ret(c);  // 0052766E ret
loc_0052766F:
    Push(c, 0x82DDA8u);  // 0052766F push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00527674 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0052767D);  // 00527678 call 0x0011EB50
    c.eax = R32(c.esp + 0x6Cu);  // 0052767D mov eax, [esp+0x6C]
    Push(c, c.eax);  // 00527681 push eax
    c.ecx = c.esp + 0x24u;  // 00527682 lea ecx, [esp+0x24]
    Push(c, 0x802174u);  // 00527686 push 0x802174
    Push(c, c.ecx);  // 0052768B push ecx
    W32(c.esp + 0x6Cu, 0x1u);  // 0052768C mov dword ptr [esp+0x6C], 0x01
    CallAt(c, 0x0011A7D0, 0x00527699);  // 00527694 call 0x0011A7D0
    Push(c, 0x0u);  // 00527699 push 0x00
    Push(c, 0x0u);  // 0052769B push 0x00
    c.edx = c.esp + 0x28u;  // 0052769D lea edx, [esp+0x28]
    Push(c, c.edx);  // 005276A1 push edx
    Push(c, c.eax);  // 005276A2 push eax
    W8(c.esp + 0x7Cu, uint8_t(0x2u));  // 005276A3 mov byte ptr [esp+0x7C], 0x02
    CallAt(c, R32(0x9221CCu), 0x005276AE);  // 005276A8 call [0x009221CC]
    c.esp = c.esp + 0x1Cu;  // 005276AE add esp, 0x1C
    if (c.eax == 0xFFFFFFFFu) {  // 005276B4 jnz 0x005276B8
        c.eax = 0u;  // 005276B6 xor eax, eax
    }
    c.ecx = c.esp + 0x20u;  // 005276B8 lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, c.eax);  // 005276BC mov [esp+0x10], eax
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 005276C0 mov byte ptr [esp+0x60], 0x01
    CallAt(c, 0x0011D640, 0x005276CA);  // 005276C5 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005276CA lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 005276CE mov dword ptr [esp+0x60], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005276DB);  // 005276D6 call 0x0011D640
    c.esi = R32(c.esp + 0x68u);  // 005276DB mov esi, [esp+0x68]
    Push(c, c.esi);  // 005276DF push esi
    CallAt(c, R32(0x922210u), 0x005276E6);  // 005276E0 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005276E6 add esp, 0x04
    if (c.eax != 0) {  // 005276EB jz 0x00527718
        c.eax = c.esp + 0x10u;  // 005276ED lea eax, [esp+0x10]
        Push(c, c.eax);  // 005276F1 push eax
        Push(c, c.esi);  // 005276F2 push esi
        CallAt(c, R32(0x922688u), 0x005276F9);  // 005276F3 call [0x00922688]
        c.esp = c.esp + 0x8u;  // 005276F9 add esp, 0x08
        c.eax = 0x32304Cu;  // 005276FC mov eax, 0x32304C
        Push(c, 0x40800000u);  // 00527701 push 0x40800000
        Push(c, c.eax);  // 00527706 push eax
        Push(c, c.ecx);  // 00527707 push ecx
        c.eax = c.esp;  // 00527708 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 0052770A mov [esp+0x30], esp
        W32(c.eax, c.esi);  // 0052770E mov [eax], esi
        CallAt(c, 0x0011E5E0, 0x00527715);  // 00527710 call 0x0011E5E0
        c.esp = c.esp + 0xCu;  // 00527715 add esp, 0x0C
    }
    c.eax = R32(0x921DBCu);  // 00527718 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x920u);  // 0052771D mov ecx, [eax+0x920]
    c.edi = Pop(c);  // 00527723 pop edi
    c.ecx = c.ecx - 1u;  // 00527724 dec ecx
    c.esi = Pop(c);  // 00527725 pop esi
    W32(c.eax + 0x920u, c.ecx);  // 00527726 mov [eax+0x920], ecx
    c.ecx = R32(c.esp + 0x50u);  // 0052772C mov ecx, [esp+0x50]
    c.ebp = Pop(c);  // 00527730 pop ebp
    W32(c.fs_base, c.ecx);  // 00527731 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00527738 pop ebx
    c.esp = c.esp + 0x54u;  // 00527739 add esp, 0x54
    return Ret(c);  // 0052773C ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004F6F00) { decomp::BroLvl_kasspass_EndOn_GetOrigin_script_origin(ctx); }
DECOMP_FUNC(004FAB60) { decomp::BroLvl_kasserine_pass_TankHatchSpawner(ctx); }
DECOMP_FUNC(00506630) { decomp::BroLvl_kasserine_pass_InitGrenadeDialogue(ctx); }
DECOMP_FUNC(0050A840) { decomp::BroLvl_kasspass_Start_pass_FollowDenleyObjectives_Etc(ctx); }
DECOMP_FUNC(0050AC60) { decomp::BroLvl_kasspass_Start_pass_Event4SpawnEngineers_Etc(ctx); }
DECOMP_FUNC(00521F00) { decomp::BroLvl_kasserine_pass_Event3BigBattle(ctx); }
DECOMP_FUNC(005272D0) { decomp::BroLvl_kasserine_pass_Event6EngineersDone(ctx); }
