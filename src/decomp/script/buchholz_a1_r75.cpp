// script / BUCHHOLZ mission section, agent 1 round 75: buchholz level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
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

// BroLvl_buchholz_WaitLoop_762CA0 (00762CA0): a piece of FUN_00762b10 (+0x190); calls Scr_Wait; the script interface's 0x922188, 0x9221A4, 0x9223C4; a loop
void BroLvl_buchholz_WaitLoop_762CA0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00762CA0 push esi
    c.esi = R32(c.esp + 0x8u);  // 00762CA1 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00762CA5 push edi
    Push(c, 0x6730AE8u);  // 00762CA6 push 0x6730AE8
    Push(c, c.esi);  // 00762CAB push esi
    CallAt(c, R32(0x922188u), 0x00762CB2);  // 00762CAC call [0x00922188]
    c.edi = R32(c.esp + 0x30u);  // 00762CB2 mov edi, [esp+0x30]
    c.eax = R32(0x922EB4u);  // 00762CB6 mov eax, [0x00922EB4]
    c.esp = c.esp + 0x8u;  // 00762CBB add esp, 0x08
    if (c.edi != c.eax) {  // 00762CC0 jz 0x00762CD5
        Push(c, c.edi);  // 00762CC2 push edi
        Push(c, c.esi);  // 00762CC3 push esi
        CallAt(c, R32(0x9221A4u), 0x00762CCA);  // 00762CC4 call [0x009221A4]
        Push(c, c.edi);  // 00762CCA push edi
        Push(c, c.esi);  // 00762CCB push esi
        CallAt(c, R32(0x922188u), 0x00762CD2);  // 00762CCC call [0x00922188]
        c.esp = c.esp + 0x10u;  // 00762CD2 add esp, 0x10
    }
    c.eax = R32(c.esp + 0x2Cu);  // 00762CD5 mov eax, [esp+0x2C]
    LoadSS(c, 0, R32(0x922EACu));  // 00762CD9 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0xCu, c.eax);  // 00762CE1 mov [esp+0x0C], eax
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 00762CE5 movss xmm1, dword ptr [esp+0x0C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00762CEE lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00762CF2 movss [esp+0x28], xmm0
    if (EvenParity(ua & ub)) {  // 00762CF8 jnp 0x00762D08
        CallAt(c, R32(0x9223C4u), 0x00762D00);  // 00762CFA call [0x009223C4]
        LoadSS(c, 0, R32(0x922EACu));  // 00762D00 movss xmm0, dword ptr [0x00922EAC]
    }
    c.ecx = R32(c.esp + 0x28u);  // 00762D08 mov ecx, [esp+0x28]
    W32(c.esp + 0xCu, c.ecx);  // 00762D0C mov [esp+0x0C], ecx
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 00762D10 movss xmm1, dword ptr [esp+0x0C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00762D19 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00762D60;  // 00762D1D jnp 0x00762D60
    W32(c.esp + 0xCu, c.ecx);  // 00762D1F mov [esp+0x0C], ecx
loc_00762D23:
    CallAt(c, R32(0x9223C4u), 0x00762D29);  // 00762D23 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 00762D29 movss xmm1, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00762D2F cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00762D36 jbe 0x00762D3F
        c.eax = 0x1u;  // 00762D38 mov eax, 0x01
        goto loc_00762D41;  // 00762D3D jmp 0x00762D41
    }
    c.eax = 0u;  // 00762D3F xor eax, eax
loc_00762D41:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00762D41 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00762D4C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00762D6C;  // 00762D50 jnp 0x00762D6C
    Push(c, 0x0u);  // 00762D52 push 0x00
    CallAt(c, 0x0011E4F0, 0x00762D59);  // 00762D54 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00762D59 add esp, 0x04
    goto loc_00762D23;  // 00762D5C jmp 0x00762D23
loc_00762D60:
    Push(c, 0x0u);  // 00762D60 push 0x00
    CallAt(c, 0x0011E4F0, 0x00762D67);  // 00762D62 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00762D67 add esp, 0x04
    goto loc_00762D60;  // 00762D6A jmp 0x00762D60
loc_00762D6C:
    c.edi = Pop(c);  // 00762D6C pop edi
    c.esi = Pop(c);  // 00762D6D pop esi
    return Ret(c);  // 00762D6E ret
}

// BroLvl_buchholz_WaitTill_76BD10 (0076BD10): a piece of FUN_0076bb40 (+0x1D0); calls Scr_WaitTill, Scr_AddThreadImport; the script interface's 0x922188, 0x922A38, 0x9221F4
void BroLvl_buchholz_WaitTill_76BD10(X86Context& c) {
    c.eax = R32(0x922078u);  // 0076BD10 mov eax, [0x00922078]
    if (c.eax != 0) {  // 0076BD17 jz 0x0076BD1E
        c.eax = c.eax + 0x4u;  // 0076BD19 add eax, 0x04
        goto loc_0076BD20;  // 0076BD1C jmp 0x0076BD20
    }
    c.eax = 0u;  // 0076BD1E xor eax, eax
loc_0076BD20:
    c.eax = R32(c.eax);  // 0076BD20 mov eax, [eax]
    Push(c, 0xF95C2FCFu);  // 0076BD22 push 0xF95C2FCF
    Push(c, c.eax);  // 0076BD27 push eax
    CallAt(c, R32(0x922188u), 0x0076BD2E);  // 0076BD28 call [0x00922188]
    c.eax = R32(0x922078u);  // 0076BD2E mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 0076BD33 add esp, 0x08
    if (c.eax != 0) {  // 0076BD38 jz 0x0076BD3F
        c.ecx = c.eax + 0x4u;  // 0076BD3A lea ecx, [eax+0x04]
        goto loc_0076BD41;  // 0076BD3D jmp 0x0076BD41
    }
    c.ecx = 0u;  // 0076BD3F xor ecx, ecx
loc_0076BD41:
    c.eax = 0x281EA37Bu;  // 0076BD41 mov eax, 0x281EA37B
    Push(c, c.eax);  // 0076BD46 push eax
    Push(c, c.ecx);  // 0076BD47 push ecx
    c.ecx = R32(c.ecx);  // 0076BD48 mov ecx, [ecx]
    c.eax = c.esp;  // 0076BD4A mov eax, esp
    W32(c.eax, c.ecx);  // 0076BD4C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0076BD53);  // 0076BD4E call 0x0011E570
    c.edx = R32(c.esp + 0x10u);  // 0076BD53 mov edx, [esp+0x10]
    Push(c, c.edx);  // 0076BD57 push edx
    CallAt(c, R32(0x922A38u), 0x0076BD5E);  // 0076BD58 call [0x00922A38]
    c.eax = R32(c.esp + 0x18u);  // 0076BD5E mov eax, [esp+0x18]
    Push(c, c.eax);  // 0076BD62 push eax
    CallAt(c, R32(0x9221F4u), 0x0076BD69);  // 0076BD63 call [0x009221F4]
    c.ecx = R32(c.esp + 0x20u);  // 0076BD69 mov ecx, [esp+0x20]
    Push(c, c.ecx);  // 0076BD6D push ecx
    CallAt(c, R32(0x9221F4u), 0x0076BD74);  // 0076BD6E call [0x009221F4]
    c.eax = R32(0x922078u);  // 0076BD74 mov eax, [0x00922078]
    c.esp = c.esp + 0x14u;  // 0076BD79 add esp, 0x14
    if (c.eax != 0) {  // 0076BD7E jz 0x0076BD85
        c.eax = c.eax + 0x4u;  // 0076BD80 add eax, 0x04
        goto loc_0076BD87;  // 0076BD83 jmp 0x0076BD87
    }
    c.eax = 0u;  // 0076BD85 xor eax, eax
loc_0076BD87:
    c.edx = R32(c.eax);  // 0076BD87 mov edx, [eax]
    Push(c, c.ecx);  // 0076BD89 push ecx
    c.ecx = c.esp;  // 0076BD8A mov ecx, esp
    Push(c, 0x7682C0u);  // 0076BD8C push 0x7682C0
    Push(c, 0x0u);  // 0076BD91 push 0x00
    Push(c, 0x0u);  // 0076BD93 push 0x00
    Push(c, 0x0u);  // 0076BD95 push 0x00
    Push(c, 0x0u);  // 0076BD97 push 0x00
    W32(c.ecx, c.edx);  // 0076BD99 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0076BDA0);  // 0076BD9B call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0076BDA0 add esp, 0x18
    return Ret(c);  // 0076BDA3 ret
}

// BroLvl_buchholz_Event9_Guy_Spawner_WaitLoop_772020 (00772020): the texts buchholz_event9::Event9_Guy_Spawner; calls Scr_HashName, Scr_Wait, ScrField_h0c4d3fa0, ScriptString_Copy, BroLvl_buchholz_CopyEntArrayByName, Scr_Free; the script interface's 0x9221C0, 0x922540; a loop; an SEH frame
void BroLvl_buchholz_Event9_Guy_Spawner_WaitLoop_772020(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00772020 push 0xFFFFFFFF
    Push(c, 0x368881u);  // 00772022 push 0x368881
    c.eax = R32(c.fs_base);  // 00772027 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077202D push eax
    W32(c.fs_base, c.esp);  // 0077202E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00772035 sub esp, 0x10
    Push(c, c.esi);  // 00772038 push esi
    c.eax = c.esp + 0x4u;  // 00772039 lea eax, [esp+0x04]
    Push(c, 0x820EE8u);  // 0077203D push 0x820EE8
    Push(c, c.eax);  // 00772042 push eax
    CallAt(c, 0x0011D890, 0x00772048);  // 00772043 call 0x0011D890
    c.eax = R32(c.eax);  // 00772048 mov eax, [eax]
    c.esi = R32(c.esp + 0x2Cu);  // 0077204A mov esi, [esp+0x2C]
    Push(c, c.eax);  // 0077204E push eax
    Push(c, 0xE2A210CFu);  // 0077204F push 0xE2A210CF
    Push(c, c.esi);  // 00772054 push esi
    CallAt(c, R32(0x9221C0u), 0x0077205B);  // 00772055 call [0x009221C0]
    Push(c, 0x40000000u);  // 0077205B push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00772065);  // 00772060 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00772065 add esp, 0x14
    c.eax = c.esp;  // 00772068 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0077206A mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0077206E mov [eax], esi
    CallAt(c, 0x00190AA0, 0x00772075);  // 00772070 call 0x00190AA0
    c.ecx = c.esp;  // 00772075 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00772077 mov [esp+0x28], esp
    Push(c, c.eax);  // 0077207B push eax
    CallAt(c, 0x0011D5E0, 0x00772081);  // 0077207C call 0x0011D5E0
    c.ecx = c.esp + 0xCu;  // 00772081 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00772085 push ecx
    CallAt(c, 0x0076F8C0, 0x0077208B);  // 00772086 call 0x0076F8C0
    c.esp = c.esp + 0x8u;  // 0077208B add esp, 0x08
    c.edx = R32(c.esp + 0x10u);  // 0077208E mov edx, [esp+0x10]
    c.ecx = 0u;  // 00772092 xor ecx, ecx
    c.eax = 0u;  // 00772094 xor eax, eax
    SetLow8(c.ecx, (int32_t(c.edx) > 0) ? 1u : 0u);  // 00772098 setnle cl
    W32(c.esp + 0x1Cu, 0x0u);  // 0077209B mov dword ptr [esp+0x1C], 0x00
    if (c.ecx == 0) goto loc_007720B3;  // 007720A5 jz 0x007720B3
loc_007720A7:
    c.eax = c.eax + 1u;  // 007720A7 inc eax
    c.ecx = 0u;  // 007720A8 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 007720AC setl cl
    if (c.ecx != 0) goto loc_007720A7;  // 007720B1 jnz 0x007720A7
loc_007720B3:
    Push(c, c.esi);  // 007720B3 push esi
    CallAt(c, R32(0x922540u), 0x007720BA);  // 007720B4 call [0x00922540]
    c.eax = R32(c.esp + 0xCu);  // 007720BA mov eax, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 007720BE add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 007720C3 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    if (ua != 0) {  // 007720CB jz 0x007720D6
        Push(c, c.eax);  // 007720CD push eax
        CallAt(c, 0x002F5E10, 0x007720D3);  // 007720CE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007720D3 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x14u);  // 007720D6 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 007720DA mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007720E1 pop esi
    c.esp = c.esp + 0x1Cu;  // 007720E2 add esp, 0x1C
    return Ret(c);  // 007720E5 ret
}

// BroLvl_buchholz_RunOn_779370 (00779370): calls ScriptString_FromText, ScriptString_Copy, FUN_007772d0, ScriptString_Release; an SEH frame
void BroLvl_buchholz_RunOn_779370(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00779370 push 0xFFFFFFFF
    Push(c, 0x368B92u);  // 00779372 push 0x368B92
    c.eax = R32(c.fs_base);  // 00779377 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077937D push eax
    W32(c.fs_base, c.esp);  // 0077937E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00779385 sub esp, 0x08
    Push(c, c.esi);  // 00779388 push esi
    Push(c, c.ecx);  // 00779389 push ecx
    c.ecx = c.esp;  // 0077938A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0077938C mov [esp+0x08], esp
    Push(c, 0x82DFEBu);  // 00779390 push 0x82DFEB
    W32(c.esp + 0x1Cu, 0x1u);  // 00779395 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011EB50, 0x007793A2);  // 0077939D call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 007793A2 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 007793A7 mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 007793AD push eax
    Push(c, c.ecx);  // 007793AE push ecx
    Push(c, c.ecx);  // 007793AF push ecx
    c.ecx = c.esp;  // 007793B0 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007793B2 mov [esp+0x18], esp
    Push(c, 0x922E90u);  // 007793B6 push 0x922E90
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 007793BB mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D5E0, 0x007793C5);  // 007793C0 call 0x0011D5E0
    c.edx = R32(c.esp + 0x40u);  // 007793C5 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x3Cu);  // 007793C9 mov eax, [esp+0x3C]
    Push(c, c.edx);  // 007793CD push edx
    Push(c, c.eax);  // 007793CE push eax
    Push(c, c.ecx);  // 007793CF push ecx
    c.edx = c.esp + 0x44u;  // 007793D0 lea edx, [esp+0x44]
    c.ecx = c.esp;  // 007793D4 mov ecx, esp
    W32(c.esp + 0x4Cu, c.esp);  // 007793D6 mov [esp+0x4C], esp
    Push(c, c.edx);  // 007793DA push edx
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 007793DB mov byte ptr [esp+0x34], 0x03
    CallAt(c, 0x0011D5E0, 0x007793E5);  // 007793E0 call 0x0011D5E0
    Push(c, c.ecx);  // 007793E5 push ecx
    c.eax = c.esp + 0x44u;  // 007793E6 lea eax, [esp+0x44]
    c.ecx = c.esp;  // 007793EA mov ecx, esp
    W32(c.esp + 0x4Cu, c.esp);  // 007793EC mov [esp+0x4C], esp
    Push(c, c.eax);  // 007793F0 push eax
    W8(c.esp + 0x38u, uint8_t(0x4u));  // 007793F1 mov byte ptr [esp+0x38], 0x04
    CallAt(c, 0x0011D5E0, 0x007793FB);  // 007793F6 call 0x0011D5E0
    c.esi = R32(c.esp + 0x3Cu);  // 007793FB mov esi, [esp+0x3C]
    Push(c, c.ecx);  // 007793FF push ecx
    c.ecx = R32(c.esp + 0x44u);  // 00779400 mov ecx, [esp+0x44]
    c.eax = c.esp;  // 00779404 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 00779406 mov [esp+0x54], esp
    Push(c, c.esi);  // 0077940A push esi
    W32(c.eax, c.ecx);  // 0077940B mov [eax], ecx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0077940D mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x007772D0, 0x00779417);  // 00779412 call 0x007772D0
    c.esp = c.esp + 0x28u;  // 00779417 add esp, 0x28
    c.ecx = c.esp + 0x24u;  // 0077941A lea ecx, [esp+0x24]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0077941E mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00779428);  // 00779423 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 00779428 lea ecx, [esp+0x28]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0077942C mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00779439);  // 00779434 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00779439 mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 0077943D mov eax, esi
    W32(c.fs_base, c.ecx);  // 0077943F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00779446 pop esi
    c.esp = c.esp + 0x14u;  // 00779447 add esp, 0x14
    return Ret(c);  // 0077944A ret
}

// BroLvl_buchholz_RunOn_77DE70 (0077DE70): the texts spawngroup_killtime; calls ScriptString_Copy, FUN_0077b1e0, ScriptString_Release; the script interface's 0x9222DC; an SEH frame
void BroLvl_buchholz_RunOn_77DE70(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0077DE70 push 0xFFFFFFFF
    Push(c, 0x368E58u);  // 0077DE72 push 0x368E58
    c.eax = R32(c.fs_base);  // 0077DE77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077DE7D push eax
    W32(c.fs_base, c.esp);  // 0077DE7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0077DE85 push ecx
    Push(c, c.esi);  // 0077DE86 push esi
    c.esi = 0u;  // 0077DE87 xor esi, esi
    Push(c, 0x821600u);  // 0077DE89 push 0x821600
    W32(c.esp + 0x14u, c.esi);  // 0077DE8E mov [esp+0x14], esi
    CallAt(c, R32(0x9222DCu), 0x0077DE98);  // 0077DE92 call [0x009222DC]
    c.ecx = 0u;  // 0077DE98 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0077DE9A add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 0077DE9F setnle cl
    if (c.ecx != c.esi) {  // 0077DEA4 jz 0x0077DECB
        c.ecx = R32(0x922078u);  // 0077DEA6 mov ecx, [0x00922078]
        if (c.ecx != c.esi) {  // 0077DEAE jz 0x0077DEB3
            c.esi = c.ecx + 0x4u;  // 0077DEB0 lea esi, [ecx+0x04]
        }
        c.ecx = R32(0x922EBCu);  // 0077DEB3 mov ecx, [0x00922EBC]
        Push(c, c.ecx);  // 0077DEB9 push ecx
        Push(c, c.ecx);  // 0077DEBA push ecx
        c.ecx = c.esp;  // 0077DEBB mov ecx, esp
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0077DEBD cvtsi2ss xmm0, eax
        W32(c.esp + 0xCu, c.esp);  // 0077DEC1 mov [esp+0x0C], esp
        W32(c.ecx, c.xmm[0].u[0]);  // 0077DEC5 movss [ecx], xmm0
        goto loc_0077DEE3;  // 0077DEC9 jmp 0x0077DEE3
    }
    c.eax = R32(0x922078u);  // 0077DECB mov eax, [0x00922078]
    if (c.eax != c.esi) {  // 0077DED2 jz 0x0077DED7
        c.esi = c.eax + 0x4u;  // 0077DED4 lea esi, [eax+0x04]
    }
    c.edx = R32(0x922EBCu);  // 0077DED7 mov edx, [0x00922EBC]
    c.eax = R32(c.esp + 0x20u);  // 0077DEDD mov eax, [esp+0x20]
    Push(c, c.edx);  // 0077DEE1 push edx
    Push(c, c.eax);  // 0077DEE2 push eax
loc_0077DEE3:
    Push(c, c.ecx);  // 0077DEE3 push ecx
    c.edx = c.esp + 0x28u;  // 0077DEE4 lea edx, [esp+0x28]
    W32(c.esp + 0x10u, c.esp);  // 0077DEE8 mov [esp+0x10], esp
    c.ecx = c.esp;  // 0077DEEC mov ecx, esp
    Push(c, c.edx);  // 0077DEEE push edx
    CallAt(c, 0x0011D5E0, 0x0077DEF4);  // 0077DEEF call 0x0011D5E0
    Push(c, c.ecx);  // 0077DEF4 push ecx
    c.ecx = R32(c.esi);  // 0077DEF5 mov ecx, [esi]
    c.eax = c.esp;  // 0077DEF7 mov eax, esp
    W32(c.eax, c.ecx);  // 0077DEF9 mov [eax], ecx
    W32(c.esp + 0x14u, c.esp);  // 0077DEFB mov [esp+0x14], esp
    CallAt(c, 0x0077B1E0, 0x0077DF04);  // 0077DEFF call 0x0077B1E0
    c.esp = c.esp + 0x10u;  // 0077DF04 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0077DF07 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0077DF0B mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077DF18);  // 0077DF13 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0077DF18 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0077DF1C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0077DF23 pop esi
    c.esp = c.esp + 0x10u;  // 0077DF24 add esp, 0x10
    return Ret(c);  // 0077DF27 ret
}

// BroLvl_buchholz_RunOn_77F250 (0077F250): the texts ev4_group1; calls ScriptString_FromText, BroLvl_buchholz_HashString, BroLvl_buchholz_SpawnPathFollowers, PtrVector_Assign_PROLOGUE_45C270, BroLvl_buchholz_SetFloat18Loop, Scr_Free; an SEH frame
void BroLvl_buchholz_RunOn_77F250(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0077F250 push 0xFFFFFFFF
    Push(c, 0x368F22u);  // 0077F252 push 0x368F22
    c.eax = R32(c.fs_base);  // 0077F257 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077F25D push eax
    W32(c.fs_base, c.esp);  // 0077F25E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0077F265 sub esp, 0x10
    Push(c, 0x761270u);  // 0077F268 push 0x761270
    c.eax = 0xB9E1265Cu;  // 0077F26D mov eax, 0xB9E1265C
    Push(c, c.eax);  // 0077F272 push eax
    Push(c, c.ecx);  // 0077F273 push ecx
    c.ecx = c.esp;  // 0077F274 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0077F276 mov [esp+0x0C], esp
    Push(c, 0x8217B0u);  // 0077F27A push 0x8217B0
    CallAt(c, 0x0011EB50, 0x0077F284);  // 0077F27F call 0x0011EB50
    CallAt(c, 0x0077D260, 0x0077F289);  // 0077F284 call 0x0077D260
    LoadSS(c, 0, R32(0x83EB3Cu));  // 0077F289 movss xmm0, dword ptr [0x0083EB3C]
    c.esp = c.esp + 0x8u;  // 0077F291 add esp, 0x08
    c.eax = c.esp;  // 0077F294 mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 0077F296 mov [esp+0x04], esp
    Push(c, c.ecx);  // 0077F29A push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0077F29B movss [eax], xmm0
    W32(c.esp + 0x8u, c.esp);  // 0077F29F mov [esp+0x08], esp
    c.eax = c.esp;  // 0077F2A3 mov eax, esp
    Push(c, c.ecx);  // 0077F2A5 push ecx
    c.ecx = c.esp;  // 0077F2A6 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0077F2A8 mov [esp+0x0C], esp
    Push(c, 0x8217B0u);  // 0077F2AC push 0x8217B0
    W32(c.eax, 0x20u);  // 0077F2B1 mov dword ptr [eax], 0x20
    CallAt(c, 0x0011EB50, 0x0077F2BC);  // 0077F2B7 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0077F2BC lea eax, [esp+0x10]
    Push(c, c.eax);  // 0077F2C0 push eax
    CallAt(c, 0x0077E8F0, 0x0077F2C6);  // 0077F2C1 call 0x0077E8F0
    LoadSS(c, 0, R32(0x83ECE8u));  // 0077F2C6 movss xmm0, dword ptr [0x0083ECE8]
    c.esp = c.esp + 0xCu;  // 0077F2CE add esp, 0x0C
    W32(c.esp + 0x4u, c.esp);  // 0077F2D1 mov [esp+0x04], esp
    c.eax = c.esp;  // 0077F2D5 mov eax, esp
    c.esp = c.esp - 0xCu;  // 0077F2D7 sub esp, 0x0C
    c.ecx = c.esp;  // 0077F2DA mov ecx, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0077F2DC movss [eax], xmm0
    c.edx = c.esp + 0x14u;  // 0077F2E0 lea edx, [esp+0x14]
    W32(c.esp + 0x10u, c.esp);  // 0077F2E4 mov [esp+0x10], esp
    Push(c, c.edx);  // 0077F2E8 push edx
    W32(c.esp + 0x2Cu, 0x0u);  // 0077F2E9 mov dword ptr [esp+0x2C], 0x00
    W32(c.ecx, 0x0u);  // 0077F2F1 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 0077F2F7 mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 0077F2FE mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x0077F30A);  // 0077F305 call 0x0045C270
    CallAt(c, 0x0076AE60, 0x0077F30F);  // 0077F30A call 0x0076AE60
    c.eax = R32(c.esp + 0x14u);  // 0077F30F mov eax, [esp+0x14]
    c.esp = c.esp + 0x10u;  // 0077F313 add esp, 0x10
    ua = c.eax;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0077F318 mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 0077F320 jz 0x0077F32B
        Push(c, c.eax);  // 0077F322 push eax
        CallAt(c, 0x002F5E10, 0x0077F328);  // 0077F323 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077F328 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0077F32B mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0077F32F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0077F336 add esp, 0x1C
    return Ret(c);  // 0077F339 ret
}

// BroLvl_buchholz_RunOn_77FE90 (0077FE90): the texts ev2_mg42_guy2; calls ScriptString_FromText, BroLvl_buchholz_HashString, BroLvl_buchholz_SpawnPathFollowersCall_1, DynArray_Resize, Scr_Free; an SEH frame
void BroLvl_buchholz_RunOn_77FE90(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0077FE90 push 0xFFFFFFFF
    Push(c, 0x368FB9u);  // 0077FE92 push 0x368FB9
    c.eax = R32(c.fs_base);  // 0077FE97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077FE9D push eax
    W32(c.fs_base, c.esp);  // 0077FE9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0077FEA5 sub esp, 0x10
    c.eax = R32(0x922078u);  // 0077FEA8 mov eax, [0x00922078]
    Push(c, c.esi);  // 0077FEAD push esi
    Push(c, 0x77E220u);  // 0077FEAE push 0x77E220
    W8(c.eax + 0x90Eu, uint8_t(0x0u));  // 0077FEB3 mov byte ptr [eax+0x90E], 0x00
    c.eax = 0xB9E1265Cu;  // 0077FEBA mov eax, 0xB9E1265C
    Push(c, c.eax);  // 0077FEBF push eax
    Push(c, c.ecx);  // 0077FEC0 push ecx
    c.ecx = c.esp;  // 0077FEC1 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0077FEC3 mov [esp+0x10], esp
    Push(c, 0x821878u);  // 0077FEC7 push 0x821878
    CallAt(c, 0x0011EB50, 0x0077FED1);  // 0077FECC call 0x0011EB50
    CallAt(c, 0x0077D260, 0x0077FED6);  // 0077FED1 call 0x0077D260
    c.esp = c.esp + 0x8u;  // 0077FED6 add esp, 0x08
    W32(c.esp + 0x8u, c.esp);  // 0077FED9 mov [esp+0x08], esp
    c.eax = c.esp;  // 0077FEDD mov eax, esp
    Push(c, c.ecx);  // 0077FEDF push ecx
    c.ecx = c.esp;  // 0077FEE0 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0077FEE2 mov [esp+0x0C], esp
    Push(c, 0x821878u);  // 0077FEE6 push 0x821878
    W32(c.eax, 0x20u);  // 0077FEEB mov dword ptr [eax], 0x20
    CallAt(c, 0x0011EB50, 0x0077FEF6);  // 0077FEF1 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0077FEF6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0077FEFA push ecx
    CallAt(c, 0x0077F700, 0x0077FF00);  // 0077FEFB call 0x0077F700
    c.esp = c.esp + 0xCu;  // 0077FF00 add esp, 0x0C
    c.eax = R32(c.esp + 0x10u);  // 0077FF03 mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0x0u);  // 0077FF09 mov dword ptr [esp+0x1C], 0x00
    if (int32_t(ua) == 0) {  // 0077FF11 jnbe 0x0077FF20
        Push(c, 0x4u);  // 0077FF13 push 0x04
        Push(c, 0x1u);  // 0077FF15 push 0x01
        c.ecx = c.esp + 0x10u;  // 0077FF17 lea ecx, [esp+0x10]
        CallAt(c, 0x00015A90, 0x0077FF20);  // 0077FF1B call 0x00015A90
    }
    c.eax = R32(c.esp + 0x8u);  // 0077FF20 mov eax, [esp+0x08]
    c.edx = R32(c.eax);  // 0077FF24 mov edx, [eax]
    c.esi = R32(c.esp + 0x24u);  // 0077FF26 mov esi, [esp+0x24]
    Push(c, c.eax);  // 0077FF2A push eax
    W32(c.esi, c.edx);  // 0077FF2B mov [esi], edx
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0077FF2D mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x0077FF3A);  // 0077FF35 call 0x002F5E10
    c.ecx = R32(c.esp + 0x18u);  // 0077FF3A mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 0077FF3E add esp, 0x04
    c.eax = c.esi;  // 0077FF41 mov eax, esi
    W32(c.fs_base, c.ecx);  // 0077FF43 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0077FF4A pop esi
    c.esp = c.esp + 0x1Cu;  // 0077FF4B add esp, 0x1C
    return Ret(c);  // 0077FF4E ret
}

// BroLvl_buchholz_RunOn_765D20 (00765D20): calls ScriptString_Copy, FUN_006daf10, ScriptString_Release; an SEH frame (the same code as BroLvl_mons1_RunOn_6E2990, 0x006E2990, of MONS1)
void BroLvl_buchholz_RunOn_765D20(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00765D20 push 0xFFFFFFFF
    Push(c, 0x367E34u);  // 00765D22 push 0x367E34
    c.eax = R32(c.fs_base);  // 00765D27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00765D2D push eax
    W32(c.fs_base, c.esp);  // 00765D2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00765D35 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 00765D36 movss xmm0, dword ptr [0x00922EAC]
    c.edx = R32(c.esp + 0x28u);  // 00765D3E mov edx, [esp+0x28]
    W32(c.esp, c.xmm[0].u[0]);  // 00765D42 movss [esp], xmm0
    c.eax = R32(c.esp);  // 00765D47 mov eax, [esp]
    Push(c, c.eax);  // 00765D4A push eax
    c.eax = R32(0x922EB4u);  // 00765D4B mov eax, [0x00922EB4]
    Push(c, c.eax);  // 00765D50 push eax
    Push(c, c.eax);  // 00765D51 push eax
    c.eax = R32(c.esp + 0x38u);  // 00765D52 mov eax, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 00765D56 sub esp, 0x0C
    c.ecx = c.esp;  // 00765D59 mov ecx, esp
    W32(c.ecx, c.edx);  // 00765D5B mov [ecx], edx
    c.edx = R32(c.esp + 0x48u);  // 00765D5D mov edx, [esp+0x48]
    W32(c.ecx + 0x4u, c.eax);  // 00765D61 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 00765D64 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00765D65 mov [ecx+0x08], edx
    c.eax = c.esp + 0x40u;  // 00765D68 lea eax, [esp+0x40]
    c.ecx = c.esp;  // 00765D6C mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 00765D6E mov [esp+0x44], esp
    Push(c, c.eax);  // 00765D72 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00765D73 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D5E0, 0x00765D80);  // 00765D7B call 0x0011D5E0
    c.edx = R32(c.esp + 0x34u);  // 00765D80 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 00765D84 mov eax, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 00765D88 sub esp, 0x0C
    c.ecx = c.esp;  // 00765D8B mov ecx, esp
    W32(c.ecx, c.edx);  // 00765D8D mov [ecx], edx
    c.edx = R32(c.esp + 0x48u);  // 00765D8F mov edx, [esp+0x48]
    W32(c.ecx + 0x4u, c.eax);  // 00765D93 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 00765D96 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00765D97 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x40u);  // 00765D9A mov ecx, [esp+0x40]
    c.eax = c.esp;  // 00765D9E mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 00765DA0 mov [esp+0x54], esp
    W32(c.eax, c.ecx);  // 00765DA4 mov [eax], ecx
    CallAt(c, 0x00762E20, 0x00765DAB);  // 00765DA6 call 0x00762E20
    c.esp = c.esp + 0x2Cu;  // 00765DAB add esp, 0x2C
    c.ecx = c.esp + 0x24u;  // 00765DAE lea ecx, [esp+0x24]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00765DB2 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00765DBF);  // 00765DBA call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00765DBF mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00765DC3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00765DCA add esp, 0x10
    return Ret(c);  // 00765DCD ret
}

// BroLvl_buchholz_RunOn_765E90 (00765E90): calls ScriptString_Copy, FUN_006daf10, ScriptString_Release; an SEH frame (the same code as BroLvl_mons1_RunOn_6E2B00, 0x006E2B00, of MONS1)
void BroLvl_buchholz_RunOn_765E90(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00765E90 push 0xFFFFFFFF
    Push(c, 0x367E58u);  // 00765E92 push 0x367E58
    c.eax = R32(c.fs_base);  // 00765E97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00765E9D push eax
    W32(c.fs_base, c.esp);  // 00765E9E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00765EA5 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 00765EA6 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(c.esp + 0x38u);  // 00765EAE mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x34u);  // 00765EB2 mov edx, [esp+0x34]
    W32(c.esp, c.xmm[0].u[0]);  // 00765EB6 movss [esp], xmm0
    c.eax = R32(c.esp);  // 00765EBB mov eax, [esp]
    Push(c, c.eax);  // 00765EBE push eax
    Push(c, c.ecx);  // 00765EBF push ecx
    c.ecx = R32(c.esp + 0x30u);  // 00765EC0 mov ecx, [esp+0x30]
    Push(c, c.edx);  // 00765EC4 push edx
    c.edx = R32(c.esp + 0x38u);  // 00765EC5 mov edx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 00765EC9 sub esp, 0x0C
    c.eax = c.esp;  // 00765ECC mov eax, esp
    W32(c.eax, c.ecx);  // 00765ECE mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 00765ED0 mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 00765ED4 mov [eax+0x04], edx
    Push(c, c.ecx);  // 00765ED7 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00765ED8 mov [eax+0x08], ecx
    c.edx = c.esp + 0x40u;  // 00765EDB lea edx, [esp+0x40]
    c.ecx = c.esp;  // 00765EDF mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 00765EE1 mov [esp+0x54], esp
    Push(c, c.edx);  // 00765EE5 push edx
    W32(c.esp + 0x2Cu, 0x0u);  // 00765EE6 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D5E0, 0x00765EF3);  // 00765EEE call 0x0011D5E0
    c.ecx = R32(c.esp + 0x34u);  // 00765EF3 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 00765EF7 mov edx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 00765EFB sub esp, 0x0C
    c.eax = c.esp;  // 00765EFE mov eax, esp
    W32(c.eax, c.ecx);  // 00765F00 mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 00765F02 mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 00765F06 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x3Cu);  // 00765F09 mov edx, [esp+0x3C]
    Push(c, c.ecx);  // 00765F0D push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00765F0E mov [eax+0x08], ecx
    c.eax = c.esp;  // 00765F11 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 00765F13 mov [esp+0x64], esp
    W32(c.eax, c.edx);  // 00765F17 mov [eax], edx
    CallAt(c, 0x00762E20, 0x00765F1E);  // 00765F19 call 0x00762E20
    c.esp = c.esp + 0x2Cu;  // 00765F1E add esp, 0x2C
    c.ecx = c.esp + 0x24u;  // 00765F21 lea ecx, [esp+0x24]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00765F25 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00765F32);  // 00765F2D call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00765F32 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00765F36 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00765F3D add esp, 0x10
    return Ret(c);  // 00765F40 ret
}

// BroLvl_buchholz_RunOn_76B990 (0076B990): calls ScriptString_Copy, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReach, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_prologue_RunOn_430EE0, 0x00430EE0, of PROLOGUE)
void BroLvl_buchholz_RunOn_76B990(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0076B990 push 0xFFFFFFFF
    Push(c, 0x36836Du);  // 0076B992 push 0x36836D
    c.eax = R32(c.fs_base);  // 0076B997 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076B99D push eax
    W32(c.fs_base, c.esp);  // 0076B99E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0076B9A5 push ecx
    c.edx = R32(c.esp + 0x2Cu);  // 0076B9A6 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 0076B9AA push ecx
    c.ecx = R32(c.esp + 0x34u);  // 0076B9AB mov ecx, [esp+0x34]
    c.eax = c.esp;  // 0076B9AF mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 0076B9B1 mov [esp+0x04], esp
    Push(c, c.edx);  // 0076B9B5 push edx
    Push(c, c.ecx);  // 0076B9B6 push ecx
    W32(c.eax, c.ecx);  // 0076B9B7 mov [eax], ecx
    c.eax = c.esp + 0x34u;  // 0076B9B9 lea eax, [esp+0x34]
    c.ecx = c.esp;  // 0076B9BD mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0076B9BF mov [esp+0x3C], esp
    Push(c, c.eax);  // 0076B9C3 push eax
    W32(c.esp + 0x1Cu, 0x1u);  // 0076B9C4 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x0076B9D1);  // 0076B9CC call 0x0011D5E0
    c.ecx = R32(c.esp + 0x30u);  // 0076B9D1 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 0076B9D5 push ecx
    c.esp = c.esp - 0xCu;  // 0076B9D6 sub esp, 0x0C
    c.ecx = c.esp;  // 0076B9D9 mov ecx, esp
    c.edx = c.esp + 0x34u;  // 0076B9DB lea edx, [esp+0x34]
    W32(c.esp + 0x48u, c.esp);  // 0076B9DF mov [esp+0x48], esp
    Push(c, c.edx);  // 0076B9E3 push edx
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 0076B9E4 mov byte ptr [esp+0x2C], 0x02
    W32(c.ecx, 0x0u);  // 0076B9E9 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 0076B9EF mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 0076B9F6 mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x0076BA02);  // 0076B9FD call 0x0045C270
    Push(c, c.ecx);  // 0076BA02 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 0076BA03 mov ecx, [esp+0x34]
    c.eax = c.esp;  // 0076BA07 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 0076BA09 mov [esp+0x50], esp
    W32(c.eax, c.ecx);  // 0076BA0D mov [eax], ecx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0076BA0F mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0016CE40, 0x0076BA19);  // 0076BA14 call 0x0016CE40
    c.eax = R32(c.esp + 0x38u);  // 0076BA19 mov eax, [esp+0x38]
    c.esp = c.esp + 0x20u;  // 0076BA1D add esp, 0x20
    ua = c.eax;
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 0076BA22 mov byte ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0076BA27 jz 0x0076BA32
        Push(c, c.eax);  // 0076BA29 push eax
        CallAt(c, 0x002F5E10, 0x0076BA2F);  // 0076BA2A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0076BA2F add esp, 0x04
    }
    c.ecx = c.esp + 0x28u;  // 0076BA32 lea ecx, [esp+0x28]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0076BA36 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076BA43);  // 0076BA3E call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0076BA43 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0076BA47 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0076BA4E add esp, 0x10
    return Ret(c);  // 0076BA51 ret
}

// BroLvl_buchholz_RunOn_765C50 (00765C50): calls ScriptString_Copy, FUN_006daf10, ScriptString_Release; an SEH frame (the same code as BroLvl_mons1_RunOn_6E28C0, 0x006E28C0, of MONS1)
void BroLvl_buchholz_RunOn_765C50(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00765C50 push 0xFFFFFFFF
    Push(c, 0x367E22u);  // 00765C52 push 0x367E22
    c.eax = R32(c.fs_base);  // 00765C57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00765C5D push eax
    W32(c.fs_base, c.esp);  // 00765C5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00765C65 sub esp, 0x10
    LoadSS(c, 0, R32(0x922EACu));  // 00765C68 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp, c.xmm[0].u[0]);  // 00765C70 movss [esp], xmm0
    c.eax = R32(c.esp);  // 00765C75 mov eax, [esp]
    LoadSS(c, 0, R32(0x922EB8u));  // 00765C78 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 00765C80 push eax
    c.eax = R32(0x922EB4u);  // 00765C81 mov eax, [0x00922EB4]
    Push(c, c.eax);  // 00765C86 push eax
    Push(c, c.eax);  // 00765C87 push eax
    c.esp = c.esp - 0xCu;  // 00765C88 sub esp, 0x0C
    c.ecx = c.esp;  // 00765C8B mov ecx, esp
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00765C8D movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 00765C93 mov edx, [esp+0x1C]
    W32(c.ecx, c.edx);  // 00765C97 mov [ecx], edx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00765C99 movss [esp+0x20], xmm0
    c.eax = R32(c.esp + 0x20u);  // 00765C9F mov eax, [esp+0x20]
    W32(c.ecx + 0x4u, c.eax);  // 00765CA3 mov [ecx+0x04], eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00765CA6 movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 00765CAC mov edx, [esp+0x24]
    Push(c, c.ecx);  // 00765CB0 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00765CB1 mov [ecx+0x08], edx
    c.eax = c.esp + 0x4Cu;  // 00765CB4 lea eax, [esp+0x4C]
    c.ecx = c.esp;  // 00765CB8 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00765CBA mov [esp+0x1C], esp
    Push(c, c.eax);  // 00765CBE push eax
    W32(c.esp + 0x38u, 0x0u);  // 00765CBF mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D5E0, 0x00765CCC);  // 00765CC7 call 0x0011D5E0
    c.edx = R32(c.esp + 0x40u);  // 00765CCC mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00765CD0 mov eax, [esp+0x44]
    c.esp = c.esp - 0xCu;  // 00765CD4 sub esp, 0x0C
    c.ecx = c.esp;  // 00765CD7 mov ecx, esp
    W32(c.ecx, c.edx);  // 00765CD9 mov [ecx], edx
    c.edx = R32(c.esp + 0x54u);  // 00765CDB mov edx, [esp+0x54]
    W32(c.ecx + 0x4u, c.eax);  // 00765CDF mov [ecx+0x04], eax
    Push(c, c.ecx);  // 00765CE2 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00765CE3 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x4Cu);  // 00765CE6 mov ecx, [esp+0x4C]
    c.eax = c.esp;  // 00765CEA mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 00765CEC mov [esp+0x50], esp
    W32(c.eax, c.ecx);  // 00765CF0 mov [eax], ecx
    CallAt(c, 0x00762E20, 0x00765CF7);  // 00765CF2 call 0x00762E20
    c.esp = c.esp + 0x2Cu;  // 00765CF7 add esp, 0x2C
    c.ecx = c.esp + 0x30u;  // 00765CFA lea ecx, [esp+0x30]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00765CFE mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00765D0B);  // 00765D06 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00765D0B mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00765D0F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00765D16 add esp, 0x1C
    return Ret(c);  // 00765D19 ret
}

// BroLvl_buchholz_WaitLoop_762B70 (00762B70): calls Scr_Wait; the script interface's 0x922188, 0x9221A4; a loop; an SEH frame; no return of its own (runs on or jumps on) (the same code as BroLvl_troina_WaitLoop_668E60, 0x00668E60, of TROINA)
void BroLvl_buchholz_WaitLoop_762B70(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00762B70 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00762B76 push 0xFFFFFFFF
    Push(c, 0x367C04u);  // 00762B78 push 0x367C04
    Push(c, c.eax);  // 00762B7D push eax
    W32(c.fs_base, c.esp);  // 00762B7E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00762B85 push esi
    c.eax = R32(c.esp + 0x14u);  // 00762B86 mov eax, [esp+0x14]
    Push(c, 0x6730AE8u);  // 00762B8A push 0x6730AE8
    Push(c, c.eax);  // 00762B8F push eax
    W32(c.esp + 0x14u, 0x0u);  // 00762B90 mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922188u), 0x00762B9E);  // 00762B98 call [0x00922188]
    c.ecx = R32(c.esp + 0x40u);  // 00762B9E mov ecx, [esp+0x40]
    c.eax = R32(0x922EB4u);  // 00762BA2 mov eax, [0x00922EB4]
    c.esp = c.esp + 0x8u;  // 00762BA7 add esp, 0x08
    if (c.ecx == c.eax) goto loc_00762BCB;  // 00762BAC jz 0x00762BCB
    c.eax = R32(0x922078u);  // 00762BAE mov eax, [0x00922078]
    if (c.eax != 0) {  // 00762BB5 jz 0x00762BBC
        c.eax = c.eax + 0x4u;  // 00762BB7 add eax, 0x04
        goto loc_00762BBE;  // 00762BBA jmp 0x00762BBE
    }
    c.eax = 0u;  // 00762BBC xor eax, eax
loc_00762BBE:
    c.eax = R32(c.eax);  // 00762BBE mov eax, [eax]
    Push(c, c.ecx);  // 00762BC0 push ecx
    Push(c, c.eax);  // 00762BC1 push eax
    CallAt(c, R32(0x922188u), 0x00762BC8);  // 00762BC2 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00762BC8 add esp, 0x08
loc_00762BCB:
    c.esi = R32(c.esp + 0x34u);  // 00762BCB mov esi, [esp+0x34]
    if (c.esi == R32(0x922EB4u)) goto loc_00762C11;  // 00762BD5 jz 0x00762C11
    c.eax = R32(0x922078u);  // 00762BD7 mov eax, [0x00922078]
    if (c.eax != 0) {  // 00762BDE jz 0x00762BE5
        c.eax = c.eax + 0x4u;  // 00762BE0 add eax, 0x04
        goto loc_00762BE7;  // 00762BE3 jmp 0x00762BE7
    }
    c.eax = 0u;  // 00762BE5 xor eax, eax
loc_00762BE7:
    c.ecx = R32(c.eax);  // 00762BE7 mov ecx, [eax]
    Push(c, c.esi);  // 00762BE9 push esi
    Push(c, c.ecx);  // 00762BEA push ecx
    CallAt(c, R32(0x9221A4u), 0x00762BF1);  // 00762BEB call [0x009221A4]
    c.eax = R32(0x922078u);  // 00762BF1 mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 00762BF6 add esp, 0x08
    if (c.eax != 0) {  // 00762BFB jz 0x00762C02
        c.eax = c.eax + 0x4u;  // 00762BFD add eax, 0x04
        goto loc_00762C04;  // 00762C00 jmp 0x00762C04
    }
    c.eax = 0u;  // 00762C02 xor eax, eax
loc_00762C04:
    c.eax = R32(c.eax);  // 00762C04 mov eax, [eax]
    Push(c, c.esi);  // 00762C06 push esi
    Push(c, c.eax);  // 00762C07 push eax
    CallAt(c, R32(0x922188u), 0x00762C0E);  // 00762C08 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00762C0E add esp, 0x08
loc_00762C11:
    Push(c, 0x0u);  // 00762C11 push 0x00
    CallAt(c, 0x0011E4F0, 0x00762C18);  // 00762C13 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00762C18 add esp, 0x04
    goto loc_00762C11;  // 00762C1B jmp 0x00762C11
}

// BroLvl_buchholz_BroScr_AnimLoopAtNodeArrayCall_BUCHHOLZ_RunOn_767A30 (00767A30): calls DynArray_Resize, ScriptString_Copy, Call178280_Args_179230, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_prologue_BroScr_AnimLoopAtNodeArrayCall_PROLOGUE_RunOn_430E20, 0x00430E20, of PROLOGUE)
void BroLvl_buchholz_BroScr_AnimLoopAtNodeArrayCall_BUCHHOLZ_RunOn_767A30(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00767A30 push 0xFFFFFFFF
    Push(c, 0x367FC2u);  // 00767A32 push 0x367FC2
    c.eax = R32(c.fs_base);  // 00767A37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00767A3D push eax
    W32(c.fs_base, c.esp);  // 00767A3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00767A45 sub esp, 0x0C
    Push(c, c.ebx);  // 00767A48 push ebx
    c.ebx = 0u;  // 00767A49 xor ebx, ebx
    W32(c.esp + 0x18u, c.ebx);  // 00767A4B mov [esp+0x18], ebx
    W32(c.esp + 0x4u, c.ebx);  // 00767A4F mov [esp+0x04], ebx
    W32(c.esp + 0x8u, c.ebx);  // 00767A53 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00767A57 mov [esp+0x0C], ebx
    Push(c, 0x4u);  // 00767A5B push 0x04
    Push(c, 0x1u);  // 00767A5D push 0x01
    c.ecx = c.esp + 0xCu;  // 00767A5F lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00767A63 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x00015A90, 0x00767A6D);  // 00767A68 call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 00767A6D mov ecx, [esp+0x24]
    c.eax = R32(c.esp + 0x4u);  // 00767A71 mov eax, [esp+0x04]
    c.edx = R32(c.esp + 0x38u);  // 00767A75 mov edx, [esp+0x38]
    Push(c, c.ecx);  // 00767A79 push ecx
    W32(c.eax, c.ecx);  // 00767A7A mov [eax], ecx
    c.ecx = R32(c.esp + 0x34u);  // 00767A7C mov ecx, [esp+0x34]
    c.eax = c.esp;  // 00767A80 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00767A82 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00767A86 mov [eax], edx
    c.eax = R32(c.esp + 0x38u);  // 00767A88 mov eax, [esp+0x38]
    Push(c, c.eax);  // 00767A8C push eax
    Push(c, c.ecx);  // 00767A8D push ecx
    Push(c, c.ecx);  // 00767A8E push ecx
    c.edx = c.esp + 0x3Cu;  // 00767A8F lea edx, [esp+0x3C]
    c.ecx = c.esp;  // 00767A93 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00767A95 mov [esp+0x34], esp
    Push(c, c.edx);  // 00767A99 push edx
    CallAt(c, 0x0011D5E0, 0x00767A9F);  // 00767A9A call 0x0011D5E0
    c.eax = R32(c.esp + 0x38u);  // 00767A9F mov eax, [esp+0x38]
    Push(c, c.eax);  // 00767AA3 push eax
    c.ecx = c.esp + 0x18u;  // 00767AA4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00767AA8 push ecx
    c.edx = c.esp + 0x38u;  // 00767AA9 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00767AAD push edx
    CallAt(c, 0x00179230, 0x00767AB3);  // 00767AAE call 0x00179230
    c.eax = R32(c.esp + 0x20u);  // 00767AB3 mov eax, [esp+0x20]
    c.esp = c.esp + 0x1Cu;  // 00767AB7 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00767ABC mov byte ptr [esp+0x18], bl
    if (ua != ub) {  // 00767AC0 jz 0x00767ACB
        Push(c, c.eax);  // 00767AC2 push eax
        CallAt(c, 0x002F5E10, 0x00767AC8);  // 00767AC3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00767AC8 add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 00767ACB lea ecx, [esp+0x2C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00767ACF mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00767ADC);  // 00767AD7 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00767ADC mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00767AE0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00767AE7 pop ebx
    c.esp = c.esp + 0x18u;  // 00767AE8 add esp, 0x18
    return Ret(c);  // 00767AEB ret
}

// BroLvl_buchholz_Wait_761F60 (00761F60): the texts Stopwatch; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x92248C, 0x922A48, 0x922A50, 0x922A58, 0x922A60, 0x922900, 0x92291C; an SEH frame (the same code as BroLvl_troina_Wait_667EC0, 0x00667EC0, of TROINA)
void BroLvl_buchholz_Wait_761F60(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00761F60 push 0xFFFFFFFF
    Push(c, 0x367B78u);  // 00761F62 push 0x367B78
    c.eax = R32(c.fs_base);  // 00761F67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00761F6D push eax
    W32(c.fs_base, c.esp);  // 00761F6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00761F75 sub esp, 0x0C
    c.eax = c.esp + 0x8u;  // 00761F78 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00761F7C push eax
    W32(c.esp + 0x4u, 0xFFFFFFFFu);  // 00761F7D mov dword ptr [esp+0x04], 0xFFFFFFFF
    CallAt(c, R32(0x92248Cu), 0x00761F8B);  // 00761F85 call [0x0092248C]
    c.eax = R32(c.eax);  // 00761F8B mov eax, [eax]
    Push(c, 0x32u);  // 00761F8D push 0x32
    Push(c, c.eax);  // 00761F8F push eax
    W32(c.esp + 0xCu, c.eax);  // 00761F90 mov [esp+0x0C], eax
    CallAt(c, R32(0x922A48u), 0x00761F9A);  // 00761F94 call [0x00922A48]
    c.ecx = R32(c.esp + 0xCu);  // 00761F9A mov ecx, [esp+0x0C]
    Push(c, 0xF0u);  // 00761F9E push 0xF0
    Push(c, c.ecx);  // 00761FA3 push ecx
    CallAt(c, R32(0x922A50u), 0x00761FAA);  // 00761FA4 call [0x00922A50]
    c.edx = R32(c.esp + 0x14u);  // 00761FAA mov edx, [esp+0x14]
    Push(c, 0x1u);  // 00761FAE push 0x01
    Push(c, c.edx);  // 00761FB0 push edx
    CallAt(c, R32(0x922A58u), 0x00761FB7);  // 00761FB1 call [0x00922A58]
    c.eax = R32(c.esp + 0x1Cu);  // 00761FB7 mov eax, [esp+0x1C]
    Push(c, 0x1u);  // 00761FBB push 0x01
    Push(c, c.eax);  // 00761FBD push eax
    CallAt(c, R32(0x922A60u), 0x00761FC4);  // 00761FBE call [0x00922A60]
    c.esp = c.esp + 0x24u;  // 00761FC4 add esp, 0x24
    Push(c, 0x7F6484u);  // 00761FC7 push 0x7F6484
    c.ecx = c.esp + 0x8u;  // 00761FCC lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00761FD5);  // 00761FD0 call 0x0011EB50
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x1Cu)));  // 00761FD5 cvtsi2ss xmm0, [esp+0x1C]
    Push(c, 0x40u);  // 00761FDB push 0x40
    Push(c, 0x40u);  // 00761FDD push 0x40
    c.ecx = c.esp + 0xCu;  // 00761FDF lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00761FE3 push ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00761FE4 movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 00761FEA mov edx, [esp+0x28]
    Push(c, 0x42700000u);  // 00761FEE push 0x42700000
    Push(c, c.edx);  // 00761FF3 push edx
    c.eax = c.esp + 0x14u;  // 00761FF4 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00761FF8 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00761FF9 mov dword ptr [esp+0x2C], 0x00
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00762001 movss [esp+0x20], xmm0
    CallAt(c, R32(0x922900u), 0x0076200D);  // 00762007 call [0x00922900]
    c.esp = c.esp + 0x18u;  // 0076200D add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00762010 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00762014 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00762021);  // 0076201C call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00762021 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00762025 push ecx
    CallAt(c, 0x0011E4F0, 0x0076202B);  // 00762026 call 0x0011E4F0
    c.edx = c.esp + 0x4u;  // 0076202B lea edx, [esp+0x04]
    Push(c, c.edx);  // 0076202F push edx
    CallAt(c, R32(0x92291Cu), 0x00762036);  // 00762030 call [0x0092291C]
    c.ecx = R32(c.esp + 0x14u);  // 00762036 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 0076203A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 00762041 add esp, 0x20
    return Ret(c);  // 00762044 ret
}

// BroLvl_buchholz_RunOn_77F340 (0077F340): the texts ev4_group1; calls ScriptString_FromText, BroLvl_buchholz_HashString, BroLvl_buchholz_SpawnPathFollowers, PtrVector_Assign_PROLOGUE_45C270, BroLvl_buchholz_SetFloat18Loop, Scr_Free; an SEH frame (the same code as BroLvl_buchholz_RunOn_77F250, 0x0077F250, of BUCHHOLZ)
void BroLvl_buchholz_RunOn_77F340(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0077F340 push 0xFFFFFFFF
    Push(c, 0x368F34u);  // 0077F342 push 0x368F34
    c.eax = R32(c.fs_base);  // 0077F347 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077F34D push eax
    W32(c.fs_base, c.esp);  // 0077F34E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0077F355 sub esp, 0x10
    Push(c, 0x7612A0u);  // 0077F358 push 0x7612A0
    c.eax = 0xB9E1265Cu;  // 0077F35D mov eax, 0xB9E1265C
    Push(c, c.eax);  // 0077F362 push eax
    Push(c, c.ecx);  // 0077F363 push ecx
    c.ecx = c.esp;  // 0077F364 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0077F366 mov [esp+0x0C], esp
    Push(c, 0x8217BCu);  // 0077F36A push 0x8217BC
    CallAt(c, 0x0011EB50, 0x0077F374);  // 0077F36F call 0x0011EB50
    CallAt(c, 0x0077D260, 0x0077F379);  // 0077F374 call 0x0077D260
    LoadSS(c, 0, R32(0x83EB3Cu));  // 0077F379 movss xmm0, dword ptr [0x0083EB3C]
    c.esp = c.esp + 0x8u;  // 0077F381 add esp, 0x08
    c.eax = c.esp;  // 0077F384 mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 0077F386 mov [esp+0x04], esp
    Push(c, c.ecx);  // 0077F38A push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0077F38B movss [eax], xmm0
    W32(c.esp + 0x8u, c.esp);  // 0077F38F mov [esp+0x08], esp
    c.eax = c.esp;  // 0077F393 mov eax, esp
    Push(c, c.ecx);  // 0077F395 push ecx
    c.ecx = c.esp;  // 0077F396 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0077F398 mov [esp+0x0C], esp
    Push(c, 0x8217BCu);  // 0077F39C push 0x8217BC
    W32(c.eax, 0x20u);  // 0077F3A1 mov dword ptr [eax], 0x20
    CallAt(c, 0x0011EB50, 0x0077F3AC);  // 0077F3A7 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0077F3AC lea eax, [esp+0x10]
    Push(c, c.eax);  // 0077F3B0 push eax
    CallAt(c, 0x0077E8F0, 0x0077F3B6);  // 0077F3B1 call 0x0077E8F0
    LoadSS(c, 0, R32(0x83ECE8u));  // 0077F3B6 movss xmm0, dword ptr [0x0083ECE8]
    c.esp = c.esp + 0xCu;  // 0077F3BE add esp, 0x0C
    W32(c.esp + 0x4u, c.esp);  // 0077F3C1 mov [esp+0x04], esp
    c.eax = c.esp;  // 0077F3C5 mov eax, esp
    c.esp = c.esp - 0xCu;  // 0077F3C7 sub esp, 0x0C
    c.ecx = c.esp;  // 0077F3CA mov ecx, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0077F3CC movss [eax], xmm0
    c.edx = c.esp + 0x14u;  // 0077F3D0 lea edx, [esp+0x14]
    W32(c.esp + 0x10u, c.esp);  // 0077F3D4 mov [esp+0x10], esp
    Push(c, c.edx);  // 0077F3D8 push edx
    W32(c.esp + 0x2Cu, 0x0u);  // 0077F3D9 mov dword ptr [esp+0x2C], 0x00
    W32(c.ecx, 0x0u);  // 0077F3E1 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 0077F3E7 mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 0077F3EE mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x0077F3FA);  // 0077F3F5 call 0x0045C270
    CallAt(c, 0x0076AE60, 0x0077F3FF);  // 0077F3FA call 0x0076AE60
    c.eax = R32(c.esp + 0x14u);  // 0077F3FF mov eax, [esp+0x14]
    c.esp = c.esp + 0x10u;  // 0077F403 add esp, 0x10
    ua = c.eax;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0077F408 mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 0077F410 jz 0x0077F41B
        Push(c, c.eax);  // 0077F412 push eax
        CallAt(c, 0x002F5E10, 0x0077F418);  // 0077F413 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077F418 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0077F41B mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0077F41F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0077F426 add esp, 0x1C
    return Ret(c);  // 0077F429 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00762CA0) { decomp::BroLvl_buchholz_WaitLoop_762CA0(ctx); }
DECOMP_FUNC(0076BD10) { decomp::BroLvl_buchholz_WaitTill_76BD10(ctx); }
DECOMP_FUNC(00772020) { decomp::BroLvl_buchholz_Event9_Guy_Spawner_WaitLoop_772020(ctx); }
DECOMP_FUNC(00779370) { decomp::BroLvl_buchholz_RunOn_779370(ctx); }
DECOMP_FUNC(0077DE70) { decomp::BroLvl_buchholz_RunOn_77DE70(ctx); }
DECOMP_FUNC(0077F250) { decomp::BroLvl_buchholz_RunOn_77F250(ctx); }
DECOMP_FUNC(0077FE90) { decomp::BroLvl_buchholz_RunOn_77FE90(ctx); }
DECOMP_FUNC(00765D20) { decomp::BroLvl_buchholz_RunOn_765D20(ctx); }
DECOMP_FUNC(00765E90) { decomp::BroLvl_buchholz_RunOn_765E90(ctx); }
DECOMP_FUNC(0076B990) { decomp::BroLvl_buchholz_RunOn_76B990(ctx); }
DECOMP_FUNC(00765C50) { decomp::BroLvl_buchholz_RunOn_765C50(ctx); }
DECOMP_FUNC(00762B70) { decomp::BroLvl_buchholz_WaitLoop_762B70(ctx); }
DECOMP_FUNC(00767A30) { decomp::BroLvl_buchholz_BroScr_AnimLoopAtNodeArrayCall_BUCHHOLZ_RunOn_767A30(ctx); }
DECOMP_FUNC(00761F60) { decomp::BroLvl_buchholz_Wait_761F60(ctx); }
DECOMP_FUNC(0077F340) { decomp::BroLvl_buchholz_RunOn_77F340(ctx); }
