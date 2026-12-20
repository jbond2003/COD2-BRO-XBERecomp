// script / GELA mission section, agent 2 round 31: gela level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_gela_SpawnEvent02Drones (005FA960): calls the script interface's GScr_GetEntArray ("pos_event02_drone_"), DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; threads of Scr_StartThread_ent_ent_GELA, Scr_StartThread_ent_ent_GELA_2; in an SEH frame, its script strings released
void BroLvl_gela_SpawnEvent02Drones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005FA960 push 0xFFFFFFFF
    Push(c, 0x352A3Du);  // 005FA962 push 0x352A3D
    c.eax = R32(c.fs_base);  // 005FA967 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005FA96D push eax
    W32(c.fs_base, c.esp);  // 005FA96E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005FA975 sub esp, 0x10
    Push(c, c.ebx);  // 005FA978 push ebx
    Push(c, c.ebp);  // 005FA979 push ebp
    Push(c, c.esi);  // 005FA97A push esi
    c.esi = 0u;  // 005FA97B xor esi, esi
    c.ebp = 0u;  // 005FA97D xor ebp, ebp
    Push(c, c.edi);  // 005FA97F push edi
    W32(c.esp + 0x14u, c.esi);  // 005FA980 mov [esp+0x14], esi
    W32(c.esp + 0x18u, c.esi);  // 005FA984 mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.ebp);  // 005FA988 mov [esp+0x1C], ebp
    W32(c.esp + 0x28u, c.esi);  // 005FA98C mov [esp+0x28], esi
    c.ebx = 0x1u;  // 005FA990 mov ebx, 0x01
loc_005FA995:
    Push(c, c.esi);  // 005FA995 push esi
    c.eax = c.esp + 0x14u;  // 005FA996 lea eax, [esp+0x14]
    Push(c, 0x80BAECu);  // 005FA99A push 0x80BAEC
    Push(c, c.eax);  // 005FA99F push eax
    CallAt(c, 0x0011A7D0, 0x005FA9A5);  // 005FA9A0 call 0x0011A7D0
    Push(c, 0x0u);  // 005FA9A5 push 0x00
    Push(c, 0x0u);  // 005FA9A7 push 0x00
    Push(c, 0x0u);  // 005FA9A9 push 0x00
    Push(c, 0xD786B4Cu);  // 005FA9AB push 0xD786B4C
    Push(c, c.eax);  // 005FA9B0 push eax
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 005FA9B1 mov byte ptr [esp+0x48], bl
    CallAt(c, R32(0x9221C4u), 0x005FA9BB);  // 005FA9B5 call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 005FA9BB add esp, 0x20
    ua = c.esi; ub = c.ebp;
    c.edi = c.eax;  // 005FA9C0 mov edi, eax
    if (ua >= ub) {  // 005FA9C2 jb 0x005FA9D9
        c.edx = c.esi + 0x4u;  // 005FA9C4 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005FA9C7 push edx
        c.eax = c.esi + 0x1u;  // 005FA9C8 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005FA9CB push eax
        c.ecx = c.esp + 0x1Cu;  // 005FA9CC lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005FA9D5);  // 005FA9D0 call 0x00015A90
        c.ebp = R32(c.esp + 0x1Cu);  // 005FA9D5 mov ebp, [esp+0x1C]
    }
    c.ecx = R32(c.esp + 0x14u);  // 005FA9D9 mov ecx, [esp+0x14]
    c.eax = c.ecx + c.esi * 4;  // 005FA9DD lea eax, [ecx+esi*4]
    c.ecx = c.esp + 0x10u;  // 005FA9E0 lea ecx, [esp+0x10]
    W32(c.eax, c.edi);  // 005FA9E4 mov [eax], edi
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 005FA9E6 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x005FA9F0);  // 005FA9EB call 0x0011D640
    c.esi = c.esi + 1u;  // 005FA9F0 inc esi
    c.eax = 0u;  // 005FA9F1 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0xCu)) ? 1u : 0u);  // 005FA9F6 setl al
    if (c.eax != 0) goto loc_005FA995;  // 005FA9FB jnz 0x005FA995
    if (int32_t(c.ebp) == 0) {  // 005FA9FF jnbe 0x005FAA11
        Push(c, 0x4u);  // 005FAA01 push 0x04
        Push(c, c.ebx);  // 005FAA03 push ebx
        c.ecx = c.esp + 0x1Cu;  // 005FAA04 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x005FAA0D);  // 005FAA08 call 0x00015A90
        c.ebp = R32(c.esp + 0x1Cu);  // 005FAA0D mov ebp, [esp+0x1C]
    }
    c.edi = R32(c.esp + 0x14u);  // 005FAA11 mov edi, [esp+0x14]
    c.esi = R32(c.edi);  // 005FAA15 mov esi, [edi]
    Push(c, 0xCu);  // 005FAA17 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FAA1F);  // 005FAA19 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FAA1F add esp, 0x04
    if (c.eax != 0) {  // 005FAA24 jz 0x005FAA38
        W32(c.eax, 0x7F5BA0u);  // 005FAA26 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F3020u);  // 005FAA2C mov dword ptr [eax+0x04], 0x5F3020
        W32(c.eax + 0x8u, c.esi);  // 005FAA33 mov [eax+0x08], esi
        goto loc_005FAA3A;  // 005FAA36 jmp 0x005FAA3A
    }
    c.eax = 0u;  // 005FAA38 xor eax, eax
loc_005FAA3A:
    Push(c, 0x0u);  // 005FAA3A push 0x00
    Push(c, c.eax);  // 005FAA3C push eax
    Push(c, c.esi);  // 005FAA3D push esi
    Push(c, 0x0u);  // 005FAA3E push 0x00
    Push(c, 0x0u);  // 005FAA40 push 0x00
    Push(c, 0x0u);  // 005FAA42 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FAA4A);  // 005FAA44 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005FAA4A add esp, 0x18
    if (c.ebp > c.ebx) {  // 005FAA4F jbe 0x005FAA56
        c.eax = c.edi + 0x4u;  // 005FAA51 lea eax, [edi+0x04]
        goto loc_005FAA72;  // 005FAA54 jmp 0x005FAA72
    }
    Push(c, 0x5u);  // 005FAA56 push 0x05
    Push(c, 0x2u);  // 005FAA58 push 0x02
    c.ecx = c.esp + 0x1Cu;  // 005FAA5A lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005FAA63);  // 005FAA5E call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 005FAA63 mov eax, [esp+0x14]
    c.ebp = R32(c.esp + 0x1Cu);  // 005FAA67 mov ebp, [esp+0x1C]
    c.edi = R32(c.esp + 0x14u);  // 005FAA6B mov edi, [esp+0x14]
    c.eax = c.eax + 0x4u;  // 005FAA6F add eax, 0x04
loc_005FAA72:
    c.esi = R32(c.eax);  // 005FAA72 mov esi, [eax]
    Push(c, 0xCu);  // 005FAA74 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FAA7C);  // 005FAA76 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FAA7C add esp, 0x04
    ua = c.eax;
    c.ebx = 0x5F3020u;  // 005FAA81 mov ebx, 0x5F3020
    if (ua != 0) {  // 005FAA86 jz 0x005FAA96
        W32(c.eax, 0x7F5BA0u);  // 005FAA88 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 005FAA8E mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 005FAA91 mov [eax+0x08], esi
        goto loc_005FAA98;  // 005FAA94 jmp 0x005FAA98
    }
    c.eax = 0u;  // 005FAA96 xor eax, eax
loc_005FAA98:
    Push(c, 0x0u);  // 005FAA98 push 0x00
    Push(c, c.eax);  // 005FAA9A push eax
    Push(c, c.esi);  // 005FAA9B push esi
    Push(c, 0x0u);  // 005FAA9C push 0x00
    Push(c, 0x0u);  // 005FAA9E push 0x00
    Push(c, 0x0u);  // 005FAAA0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FAAA8);  // 005FAAA2 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005FAAA8 add esp, 0x18
    if (c.ebp > 0x2u) {  // 005FAAAE jbe 0x005FAAB5
        c.eax = c.edi + 0x8u;  // 005FAAB0 lea eax, [edi+0x08]
        goto loc_005FAAD1;  // 005FAAB3 jmp 0x005FAAD1
    }
    Push(c, 0x6u);  // 005FAAB5 push 0x06
    Push(c, 0x3u);  // 005FAAB7 push 0x03
    c.ecx = c.esp + 0x1Cu;  // 005FAAB9 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005FAAC2);  // 005FAABD call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 005FAAC2 mov eax, [esp+0x14]
    c.ebp = R32(c.esp + 0x1Cu);  // 005FAAC6 mov ebp, [esp+0x1C]
    c.edi = R32(c.esp + 0x14u);  // 005FAACA mov edi, [esp+0x14]
    c.eax = c.eax + 0x8u;  // 005FAACE add eax, 0x08
loc_005FAAD1:
    c.esi = R32(c.eax);  // 005FAAD1 mov esi, [eax]
    Push(c, 0xCu);  // 005FAAD3 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FAADB);  // 005FAAD5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FAADB add esp, 0x04
    if (c.eax != 0) {  // 005FAAE0 jz 0x005FAAF4
        W32(c.eax, 0x7F5BA0u);  // 005FAAE2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F8300u);  // 005FAAE8 mov dword ptr [eax+0x04], 0x5F8300
        W32(c.eax + 0x8u, c.esi);  // 005FAAEF mov [eax+0x08], esi
        goto loc_005FAAF6;  // 005FAAF2 jmp 0x005FAAF6
    }
    c.eax = 0u;  // 005FAAF4 xor eax, eax
loc_005FAAF6:
    Push(c, 0x0u);  // 005FAAF6 push 0x00
    Push(c, c.eax);  // 005FAAF8 push eax
    Push(c, c.esi);  // 005FAAF9 push esi
    Push(c, 0x0u);  // 005FAAFA push 0x00
    Push(c, 0x0u);  // 005FAAFC push 0x00
    Push(c, 0x0u);  // 005FAAFE push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FAB06);  // 005FAB00 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005FAB06 add esp, 0x18
    if (c.ebp > 0x3u) {  // 005FAB0C jbe 0x005FAB13
        c.eax = c.edi + 0xCu;  // 005FAB0E lea eax, [edi+0x0C]
        goto loc_005FAB2F;  // 005FAB11 jmp 0x005FAB2F
    }
    Push(c, 0x7u);  // 005FAB13 push 0x07
    Push(c, 0x4u);  // 005FAB15 push 0x04
    c.ecx = c.esp + 0x1Cu;  // 005FAB17 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005FAB20);  // 005FAB1B call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 005FAB20 mov eax, [esp+0x14]
    c.ebp = R32(c.esp + 0x1Cu);  // 005FAB24 mov ebp, [esp+0x1C]
    c.edi = R32(c.esp + 0x14u);  // 005FAB28 mov edi, [esp+0x14]
    c.eax = c.eax + 0xCu;  // 005FAB2C add eax, 0x0C
loc_005FAB2F:
    c.esi = R32(c.eax);  // 005FAB2F mov esi, [eax]
    Push(c, 0xCu);  // 005FAB31 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FAB39);  // 005FAB33 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FAB39 add esp, 0x04
    if (c.eax != 0) {  // 005FAB3E jz 0x005FAB52
        W32(c.eax, 0x7F5BA0u);  // 005FAB40 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F8300u);  // 005FAB46 mov dword ptr [eax+0x04], 0x5F8300
        W32(c.eax + 0x8u, c.esi);  // 005FAB4D mov [eax+0x08], esi
        goto loc_005FAB54;  // 005FAB50 jmp 0x005FAB54
    }
    c.eax = 0u;  // 005FAB52 xor eax, eax
loc_005FAB54:
    Push(c, 0x0u);  // 005FAB54 push 0x00
    Push(c, c.eax);  // 005FAB56 push eax
    Push(c, c.esi);  // 005FAB57 push esi
    Push(c, 0x0u);  // 005FAB58 push 0x00
    Push(c, 0x0u);  // 005FAB5A push 0x00
    Push(c, 0x0u);  // 005FAB5C push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FAB64);  // 005FAB5E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005FAB64 add esp, 0x18
    if (c.ebp > 0x4u) {  // 005FAB6A jbe 0x005FAB71
        c.eax = c.edi + 0x10u;  // 005FAB6C lea eax, [edi+0x10]
        goto loc_005FAB8D;  // 005FAB6F jmp 0x005FAB8D
    }
    Push(c, 0x8u);  // 005FAB71 push 0x08
    Push(c, 0x5u);  // 005FAB73 push 0x05
    c.ecx = c.esp + 0x1Cu;  // 005FAB75 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005FAB7E);  // 005FAB79 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 005FAB7E mov eax, [esp+0x14]
    c.ebp = R32(c.esp + 0x1Cu);  // 005FAB82 mov ebp, [esp+0x1C]
    c.edi = R32(c.esp + 0x14u);  // 005FAB86 mov edi, [esp+0x14]
    c.eax = c.eax + 0x10u;  // 005FAB8A add eax, 0x10
loc_005FAB8D:
    c.esi = R32(c.eax);  // 005FAB8D mov esi, [eax]
    Push(c, 0xCu);  // 005FAB8F push 0x0C
    CallAt(c, R32(0x922928u), 0x005FAB97);  // 005FAB91 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FAB97 add esp, 0x04
    if (c.eax != 0) {  // 005FAB9C jz 0x005FABAC
        W32(c.eax, 0x7F5BA0u);  // 005FAB9E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 005FABA4 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 005FABA7 mov [eax+0x08], esi
        goto loc_005FABAE;  // 005FABAA jmp 0x005FABAE
    }
    c.eax = 0u;  // 005FABAC xor eax, eax
loc_005FABAE:
    Push(c, 0x0u);  // 005FABAE push 0x00
    Push(c, c.eax);  // 005FABB0 push eax
    Push(c, c.esi);  // 005FABB1 push esi
    Push(c, 0x0u);  // 005FABB2 push 0x00
    Push(c, 0x0u);  // 005FABB4 push 0x00
    Push(c, 0x0u);  // 005FABB6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FABBE);  // 005FABB8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005FABBE add esp, 0x18
    if (c.ebp > 0x5u) {  // 005FABC4 jbe 0x005FABCB
        c.eax = c.edi + 0x14u;  // 005FABC6 lea eax, [edi+0x14]
        goto loc_005FABE7;  // 005FABC9 jmp 0x005FABE7
    }
    Push(c, 0x9u);  // 005FABCB push 0x09
    Push(c, 0x6u);  // 005FABCD push 0x06
    c.ecx = c.esp + 0x1Cu;  // 005FABCF lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005FABD8);  // 005FABD3 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 005FABD8 mov eax, [esp+0x14]
    c.ebp = R32(c.esp + 0x1Cu);  // 005FABDC mov ebp, [esp+0x1C]
    c.edi = R32(c.esp + 0x14u);  // 005FABE0 mov edi, [esp+0x14]
    c.eax = c.eax + 0x14u;  // 005FABE4 add eax, 0x14
loc_005FABE7:
    c.esi = R32(c.eax);  // 005FABE7 mov esi, [eax]
    Push(c, 0xCu);  // 005FABE9 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FABF1);  // 005FABEB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FABF1 add esp, 0x04
    if (c.eax != 0) {  // 005FABF6 jz 0x005FAC06
        W32(c.eax, 0x7F5BA0u);  // 005FABF8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 005FABFE mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 005FAC01 mov [eax+0x08], esi
        goto loc_005FAC08;  // 005FAC04 jmp 0x005FAC08
    }
    c.eax = 0u;  // 005FAC06 xor eax, eax
loc_005FAC08:
    Push(c, 0x0u);  // 005FAC08 push 0x00
    Push(c, c.eax);  // 005FAC0A push eax
    Push(c, c.esi);  // 005FAC0B push esi
    Push(c, 0x0u);  // 005FAC0C push 0x00
    Push(c, 0x0u);  // 005FAC0E push 0x00
    Push(c, 0x0u);  // 005FAC10 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FAC18);  // 005FAC12 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005FAC18 add esp, 0x18
    if (c.ebp > 0x6u) {  // 005FAC1E jbe 0x005FAC25
        c.eax = c.edi + 0x18u;  // 005FAC20 lea eax, [edi+0x18]
        goto loc_005FAC41;  // 005FAC23 jmp 0x005FAC41
    }
    Push(c, 0xAu);  // 005FAC25 push 0x0A
    Push(c, 0x7u);  // 005FAC27 push 0x07
    c.ecx = c.esp + 0x1Cu;  // 005FAC29 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005FAC32);  // 005FAC2D call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 005FAC32 mov eax, [esp+0x14]
    c.ebp = R32(c.esp + 0x1Cu);  // 005FAC36 mov ebp, [esp+0x1C]
    c.edi = R32(c.esp + 0x14u);  // 005FAC3A mov edi, [esp+0x14]
    c.eax = c.eax + 0x18u;  // 005FAC3E add eax, 0x18
loc_005FAC41:
    c.esi = R32(c.eax);  // 005FAC41 mov esi, [eax]
    Push(c, 0xCu);  // 005FAC43 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FAC4B);  // 005FAC45 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FAC4B add esp, 0x04
    if (c.eax != 0) {  // 005FAC50 jz 0x005FAC60
        W32(c.eax, 0x7F5BA0u);  // 005FAC52 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 005FAC58 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 005FAC5B mov [eax+0x08], esi
        goto loc_005FAC62;  // 005FAC5E jmp 0x005FAC62
    }
    c.eax = 0u;  // 005FAC60 xor eax, eax
loc_005FAC62:
    Push(c, 0x0u);  // 005FAC62 push 0x00
    Push(c, c.eax);  // 005FAC64 push eax
    Push(c, c.esi);  // 005FAC65 push esi
    Push(c, 0x0u);  // 005FAC66 push 0x00
    Push(c, 0x0u);  // 005FAC68 push 0x00
    Push(c, 0x0u);  // 005FAC6A push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FAC72);  // 005FAC6C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005FAC72 add esp, 0x18
    if (c.ebp > 0x7u) {  // 005FAC78 jbe 0x005FAC7F
        c.eax = c.edi + 0x1Cu;  // 005FAC7A lea eax, [edi+0x1C]
        goto loc_005FAC9B;  // 005FAC7D jmp 0x005FAC9B
    }
    Push(c, 0xBu);  // 005FAC7F push 0x0B
    Push(c, 0x8u);  // 005FAC81 push 0x08
    c.ecx = c.esp + 0x1Cu;  // 005FAC83 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005FAC8C);  // 005FAC87 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 005FAC8C mov eax, [esp+0x14]
    c.ebp = R32(c.esp + 0x1Cu);  // 005FAC90 mov ebp, [esp+0x1C]
    c.edi = R32(c.esp + 0x14u);  // 005FAC94 mov edi, [esp+0x14]
    c.eax = c.eax + 0x1Cu;  // 005FAC98 add eax, 0x1C
loc_005FAC9B:
    c.esi = R32(c.eax);  // 005FAC9B mov esi, [eax]
    Push(c, 0xCu);  // 005FAC9D push 0x0C
    CallAt(c, R32(0x922928u), 0x005FACA5);  // 005FAC9F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FACA5 add esp, 0x04
    if (c.eax != 0) {  // 005FACAA jz 0x005FACBE
        W32(c.eax, 0x7F5BA0u);  // 005FACAC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F8300u);  // 005FACB2 mov dword ptr [eax+0x04], 0x5F8300
        W32(c.eax + 0x8u, c.esi);  // 005FACB9 mov [eax+0x08], esi
        goto loc_005FACC0;  // 005FACBC jmp 0x005FACC0
    }
    c.eax = 0u;  // 005FACBE xor eax, eax
loc_005FACC0:
    Push(c, 0x0u);  // 005FACC0 push 0x00
    Push(c, c.eax);  // 005FACC2 push eax
    Push(c, c.esi);  // 005FACC3 push esi
    Push(c, 0x0u);  // 005FACC4 push 0x00
    Push(c, 0x0u);  // 005FACC6 push 0x00
    Push(c, 0x0u);  // 005FACC8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FACD0);  // 005FACCA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005FACD0 add esp, 0x18
    if (c.ebp > 0x8u) {  // 005FACD6 jbe 0x005FACDD
        c.eax = c.edi + 0x20u;  // 005FACD8 lea eax, [edi+0x20]
        goto loc_005FACF9;  // 005FACDB jmp 0x005FACF9
    }
    Push(c, 0xCu);  // 005FACDD push 0x0C
    Push(c, 0x9u);  // 005FACDF push 0x09
    c.ecx = c.esp + 0x1Cu;  // 005FACE1 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005FACEA);  // 005FACE5 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 005FACEA mov eax, [esp+0x14]
    c.ebp = R32(c.esp + 0x1Cu);  // 005FACEE mov ebp, [esp+0x1C]
    c.edi = R32(c.esp + 0x14u);  // 005FACF2 mov edi, [esp+0x14]
    c.eax = c.eax + 0x20u;  // 005FACF6 add eax, 0x20
loc_005FACF9:
    c.esi = R32(c.eax);  // 005FACF9 mov esi, [eax]
    Push(c, 0xCu);  // 005FACFB push 0x0C
    CallAt(c, R32(0x922928u), 0x005FAD03);  // 005FACFD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FAD03 add esp, 0x04
    if (c.eax != 0) {  // 005FAD08 jz 0x005FAD18
        W32(c.eax, 0x7F5BA0u);  // 005FAD0A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 005FAD10 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 005FAD13 mov [eax+0x08], esi
        goto loc_005FAD1A;  // 005FAD16 jmp 0x005FAD1A
    }
    c.eax = 0u;  // 005FAD18 xor eax, eax
loc_005FAD1A:
    Push(c, 0x0u);  // 005FAD1A push 0x00
    Push(c, c.eax);  // 005FAD1C push eax
    Push(c, c.esi);  // 005FAD1D push esi
    Push(c, 0x0u);  // 005FAD1E push 0x00
    Push(c, 0x0u);  // 005FAD20 push 0x00
    Push(c, 0x0u);  // 005FAD22 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FAD2A);  // 005FAD24 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005FAD2A add esp, 0x18
    if (c.ebp > 0x9u) {  // 005FAD30 jbe 0x005FAD37
        c.eax = c.edi + 0x24u;  // 005FAD32 lea eax, [edi+0x24]
        goto loc_005FAD53;  // 005FAD35 jmp 0x005FAD53
    }
    Push(c, 0xDu);  // 005FAD37 push 0x0D
    Push(c, 0xAu);  // 005FAD39 push 0x0A
    c.ecx = c.esp + 0x1Cu;  // 005FAD3B lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005FAD44);  // 005FAD3F call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 005FAD44 mov eax, [esp+0x14]
    c.ebp = R32(c.esp + 0x1Cu);  // 005FAD48 mov ebp, [esp+0x1C]
    c.edi = R32(c.esp + 0x14u);  // 005FAD4C mov edi, [esp+0x14]
    c.eax = c.eax + 0x24u;  // 005FAD50 add eax, 0x24
loc_005FAD53:
    c.esi = R32(c.eax);  // 005FAD53 mov esi, [eax]
    Push(c, 0xCu);  // 005FAD55 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FAD5D);  // 005FAD57 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FAD5D add esp, 0x04
    if (c.eax != 0) {  // 005FAD62 jz 0x005FAD72
        W32(c.eax, 0x7F5BA0u);  // 005FAD64 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 005FAD6A mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 005FAD6D mov [eax+0x08], esi
        goto loc_005FAD74;  // 005FAD70 jmp 0x005FAD74
    }
    c.eax = 0u;  // 005FAD72 xor eax, eax
loc_005FAD74:
    Push(c, 0x0u);  // 005FAD74 push 0x00
    Push(c, c.eax);  // 005FAD76 push eax
    Push(c, c.esi);  // 005FAD77 push esi
    Push(c, 0x0u);  // 005FAD78 push 0x00
    Push(c, 0x0u);  // 005FAD7A push 0x00
    Push(c, 0x0u);  // 005FAD7C push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FAD84);  // 005FAD7E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005FAD84 add esp, 0x18
    if (c.ebp > 0xAu) {  // 005FAD8A jbe 0x005FAD91
        c.eax = c.edi + 0x28u;  // 005FAD8C lea eax, [edi+0x28]
        goto loc_005FADAD;  // 005FAD8F jmp 0x005FADAD
    }
    Push(c, 0xEu);  // 005FAD91 push 0x0E
    Push(c, 0xBu);  // 005FAD93 push 0x0B
    c.ecx = c.esp + 0x1Cu;  // 005FAD95 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005FAD9E);  // 005FAD99 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 005FAD9E mov eax, [esp+0x14]
    c.ebp = R32(c.esp + 0x1Cu);  // 005FADA2 mov ebp, [esp+0x1C]
    c.edi = R32(c.esp + 0x14u);  // 005FADA6 mov edi, [esp+0x14]
    c.eax = c.eax + 0x28u;  // 005FADAA add eax, 0x28
loc_005FADAD:
    c.esi = R32(c.eax);  // 005FADAD mov esi, [eax]
    Push(c, 0xCu);  // 005FADAF push 0x0C
    CallAt(c, R32(0x922928u), 0x005FADB7);  // 005FADB1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FADB7 add esp, 0x04
    if (c.eax != 0) {  // 005FADBC jz 0x005FADD0
        W32(c.eax, 0x7F5BA0u);  // 005FADBE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F8300u);  // 005FADC4 mov dword ptr [eax+0x04], 0x5F8300
        W32(c.eax + 0x8u, c.esi);  // 005FADCB mov [eax+0x08], esi
        goto loc_005FADD2;  // 005FADCE jmp 0x005FADD2
    }
    c.eax = 0u;  // 005FADD0 xor eax, eax
loc_005FADD2:
    Push(c, 0x0u);  // 005FADD2 push 0x00
    Push(c, c.eax);  // 005FADD4 push eax
    Push(c, c.esi);  // 005FADD5 push esi
    Push(c, 0x0u);  // 005FADD6 push 0x00
    Push(c, 0x0u);  // 005FADD8 push 0x00
    Push(c, 0x0u);  // 005FADDA push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FADE2);  // 005FADDC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005FADE2 add esp, 0x18
    if (c.ebp > 0xBu) {  // 005FADE8 jbe 0x005FADEF
        c.eax = c.edi + 0x2Cu;  // 005FADEA lea eax, [edi+0x2C]
        goto loc_005FAE07;  // 005FADED jmp 0x005FAE07
    }
    Push(c, 0xFu);  // 005FADEF push 0x0F
    Push(c, 0xCu);  // 005FADF1 push 0x0C
    c.ecx = c.esp + 0x1Cu;  // 005FADF3 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005FADFC);  // 005FADF7 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 005FADFC mov eax, [esp+0x14]
    c.edi = R32(c.esp + 0x14u);  // 005FAE00 mov edi, [esp+0x14]
    c.eax = c.eax + 0x2Cu;  // 005FAE04 add eax, 0x2C
loc_005FAE07:
    c.esi = R32(c.eax);  // 005FAE07 mov esi, [eax]
    Push(c, 0xCu);  // 005FAE09 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FAE11);  // 005FAE0B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FAE11 add esp, 0x04
    if (c.eax != 0) {  // 005FAE16 jz 0x005FAE2A
        W32(c.eax, 0x7F5BA0u);  // 005FAE18 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F8300u);  // 005FAE1E mov dword ptr [eax+0x04], 0x5F8300
        W32(c.eax + 0x8u, c.esi);  // 005FAE25 mov [eax+0x08], esi
        goto loc_005FAE2C;  // 005FAE28 jmp 0x005FAE2C
    }
    c.eax = 0u;  // 005FAE2A xor eax, eax
loc_005FAE2C:
    Push(c, 0x0u);  // 005FAE2C push 0x00
    Push(c, c.eax);  // 005FAE2E push eax
    Push(c, c.esi);  // 005FAE2F push esi
    Push(c, 0x0u);  // 005FAE30 push 0x00
    Push(c, 0x0u);  // 005FAE32 push 0x00
    Push(c, 0x0u);  // 005FAE34 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FAE3C);  // 005FAE36 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005FAE3C add esp, 0x18
    ua = c.edi;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 005FAE41 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != 0) {  // 005FAE49 jz 0x005FAE54
        Push(c, c.edi);  // 005FAE4B push edi
        CallAt(c, 0x002F5E10, 0x005FAE51);  // 005FAE4C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005FAE51 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 005FAE54 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 005FAE58 pop edi
    c.esi = Pop(c);  // 005FAE59 pop esi
    c.ebp = Pop(c);  // 005FAE5A pop ebp
    c.ebx = Pop(c);  // 005FAE5B pop ebx
    W32(c.fs_base, c.ecx);  // 005FAE5C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 005FAE63 add esp, 0x1C
    return Ret(c);  // 005FAE66 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005FA960) { decomp::BroLvl_gela_SpawnEvent02Drones(ctx); }
