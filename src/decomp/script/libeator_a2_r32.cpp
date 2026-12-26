// script / LIBEATOR mission section, agent 2 round 32: libeator level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_liberator_SetupBombTargets (005838F0): calls the script interface's GScr_Spawn ("script_model"), DynArray_Resize, DynArray_ReserveString_PROLOGUE, DynArray_Resize, the script interface's GScr_SetModel, DynArray_Resize, the script interface's ScrEnt_SetAngles, DynArray_Resize ("0-railroad"), the script interface's ScrEnt_SetTargetname, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize ("tag_target01_oiltanks"), the script interface's GScr_GetTagOrigin, DynArray_Resize ("tag_target01_oiltanks"), the script interface's GScr_GetTagAngles, the script interface's GScr_Spawn ("script_model"), DynArray_Resize (2 times), the script interface's ScrEnt_SetAngles, DynArray_ReserveString_PROLOGUE, DynArray_Resize, the script interface's GScr_SetModel, DynArray_Resize (2 times), the script interface's GScr_LinkTo, DynArray_Resize ("1-tanks_3"), the script interface's ScrEnt_SetTargetname, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize ("tag_target02_Aaguns"), the script interface's GScr_GetTagOrigin, DynArray_Resize ("tag_target02_Aaguns"), the script interface's GScr_GetTagAngles, the script interface's GScr_Spawn ("script_origin"), DynArray_Resize (2 times), the script interface's ScrEnt_SetAngles, DynArray_Resize (2 times), the script interface's GScr_LinkTo, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize ("2-aaguns1"), the script interface's ScrEnt_SetTargetname, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize ("tag_target03_oiltanks_sm"), the script interface's GScr_GetTagOrigin, DynArray_Resize ("tag_target03_oiltanks_sm"), the script interface's GScr_GetTagAngles, the script interface's GScr_Spawn ("script_model"), DynArray_Resize (2 times), the script interface's ScrEnt_SetAngles, DynArray_ReserveString_PROLOGUE, DynArray_Resize, the script interface's GScr_SetModel, DynArray_Resize (2 times), the script interface's GScr_LinkTo, DynArray_Resize ("3-tanks_2"), the script interface's ScrEnt_SetTargetname, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize ("tag_target04_refinery"), the script interface's GScr_GetTagOrigin, DynArray_Resize ("tag_target04_refinery"), the script interface's GScr_GetTagAngles, the script interface's GScr_Spawn ("script_model"), DynArray_Resize (2 times), the script interface's ScrEnt_SetAngles, DynArray_ReserveString_PROLOGUE, DynArray_Resize, the script interface's GScr_SetModel, DynArray_Resize (2 times), the script interface's GScr_LinkTo, DynArray_Resize ("4-refinery"), the script interface's ScrEnt_SetTargetname, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize ("tag_target05_Aaguns"), the script interface's GScr_GetTagOrigin, DynArray_Resize ("tag_target05_Aaguns"), the script interface's GScr_GetTagAngles, the script interface's GScr_Spawn ("script_origin"), DynArray_Resize (2 times), the script interface's ScrEnt_SetAngles, DynArray_Resize (2 times), the script interface's GScr_LinkTo, DynArray_Resize, the script interface's ScrIface_Alloc, a tail jump to 0x584E22, the script interface's Scr_CreateThread, DynArray_Resize ("5-aaguns2"), the script interface's ScrEnt_SetTargetname, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize ("tag_target06_oil_tanks"), the script interface's GScr_GetTagOrigin, DynArray_Resize ("tag_target06_oil_tanks"), the script interface's GScr_GetTagAngles, the script interface's GScr_Spawn ("script_model"), DynArray_Resize (2 times), the script interface's ScrEnt_SetAngles, DynArray_ReserveString_PROLOGUE, DynArray_Resize, the script interface's GScr_SetModel, DynArray_Resize (2 times), the script interface's GScr_LinkTo, DynArray_Resize ("6-tanks_3"), the script interface's ScrEnt_SetTargetname, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize ("tag_target09_oiltanker02"), the script interface's GScr_GetTagOrigin, DynArray_Resize ("tag_target09_oiltanker02"), the script interface's GScr_GetTagAngles, the script interface's GScr_Spawn ("script_model"), DynArray_Resize (2 times), the script interface's ScrEnt_SetAngles, DynArray_ReserveString_PROLOGUE, DynArray_Resize, the script interface's GScr_SetModel, DynArray_Resize (2 times), the script interface's GScr_LinkTo, DynArray_Resize ("7-tankers_2"), the script interface's ScrEnt_SetTargetname, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize ("tag_target07_oil_tanker3"), the script interface's GScr_GetTagOrigin, DynArray_Resize ("tag_target07_oil_tanker3"), the script interface's GScr_GetTagAngles, the script interface's GScr_Spawn ("script_model"), DynArray_Resize (2 times), the script interface's ScrEnt_SetAngles, DynArray_ReserveString_PROLOGUE, DynArray_Resize, the script interface's GScr_SetModel, DynArray_Resize (2 times), the script interface's GScr_LinkTo, DynArray_Resize ("8-tankers_3"), the script interface's ScrEnt_SetTargetname, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize ("tag_target08_oiltanker03_white"), the script interface's GScr_GetTagOrigin, DynArray_Resize ("tag_target08_oiltanker03_white"), the script interface's GScr_GetTagAngles, the script interface's GScr_Spawn ("script_model"), DynArray_Resize (2 times), the script interface's ScrEnt_SetAngles, DynArray_ReserveString_PROLOGUE, DynArray_Resize, the script interface's GScr_SetModel, DynArray_Resize (2 times), the script interface's GScr_LinkTo, DynArray_Resize ("9-aaguns1"), the script interface's ScrEnt_SetTargetname, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrIface_Alloc, a tail jump to 0x585F0B, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_liberator_SetupBombTargets(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005838F0 push 0xFFFFFFFF
    Push(c, 0x34CC72u);  // 005838F2 push 0x34CC72
    c.eax = R32(c.fs_base);  // 005838F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005838FD push eax
    W32(c.fs_base, c.esp);  // 005838FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 00583905 sub esp, 0x2C
    Push(c, c.ebx);  // 00583908 push ebx
    Push(c, c.ebp);  // 00583909 push ebp
    Push(c, c.esi);  // 0058390A push esi
    Push(c, c.edi);  // 0058390B push edi
    Push(c, 0x83AB98u);  // 0058390C push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 00583911 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0058391A);  // 00583915 call 0x0011EB50
    c.eax = R32(0x921E54u);  // 0058391A mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xCD0u);  // 0058391F mov ecx, [eax+0xCD0]
    LoadSS(c, 0, R32(c.eax + 0xC1Cu));  // 00583925 movss xmm0, dword ptr [eax+0xC1C]
    LoadSS(c, 1, R32(c.eax + 0xA74u));  // 0058392D movss xmm1, dword ptr [eax+0xA74]
    c.ecx = c.ecx + 0x158u;  // 00583935 add ecx, 0x158
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 0058393B cvtsi2ss xmm2, ecx
    Push(c, 0x0u);  // 0058393F push 0x00
    c.eax = c.esp + 0x34u;  // 00583941 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00583945 push eax
    c.ecx = c.esp + 0x18u;  // 00583946 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0058394A push ecx
    W32(c.esp + 0x50u, 0x0u);  // 0058394B mov dword ptr [esp+0x50], 0x00
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 00583953 movss [esp+0x3C], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00583959 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 0058395F movss [esp+0x44], xmm2
    CallAt(c, R32(0x9222F0u), 0x0058396B);  // 00583965 call [0x009222F0]
    c.esi = R32(0x921E54u);  // 0058396B mov esi, [0x00921E54]
    c.esi = c.esi + 0xDE8u;  // 00583971 add esi, 0xDE8
    c.edi = c.eax;  // 00583977 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 00583979 mov eax, [esi+0x08]
    c.esp = c.esp + 0xCu;  // 0058397C add esp, 0x0C
    if (int32_t(c.eax) == 0) {  // 00583981 jnbe 0x0058398E
        Push(c, 0x4u);  // 00583983 push 0x04
        Push(c, 0x1u);  // 00583985 push 0x01
        c.ecx = c.esi;  // 00583987 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0058398E);  // 00583989 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0058398E mov esi, [esi]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00583990 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 00583993 lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 00583997 mov [esi], edi
    W32(c.esp + 0x44u, c.ebp);  // 00583999 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x005839A2);  // 0058399D call 0x0011D640
    c.esi = R32(0x921E54u);  // 005839A2 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x854u);  // 005839A8 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 005839AE add esi, 0x84C
    if (int32_t(c.eax) == 0) {  // 005839B6 jnbe 0x005839C3
        Push(c, 0x4u);  // 005839B8 push 0x04
        Push(c, 0x1u);  // 005839BA push 0x01
        c.ecx = c.esi;  // 005839BC mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005839C3);  // 005839BE call 0x0045C2E0
    }
    c.edi = R32(0x921E54u);  // 005839C3 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xDF0u);  // 005839C9 mov eax, [edi+0xDF0]
    c.esi = R32(c.esi);  // 005839CF mov esi, [esi]
    c.edi = c.edi + 0xDE8u;  // 005839D1 add edi, 0xDE8
    if (int32_t(c.eax) == 0) {  // 005839D9 jnbe 0x005839E6
        Push(c, 0x4u);  // 005839DB push 0x04
        Push(c, 0x1u);  // 005839DD push 0x01
        c.ecx = c.edi;  // 005839DF mov ecx, edi
        CallAt(c, 0x00015A90, 0x005839E6);  // 005839E1 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 005839E6 mov edi, [edi]
    c.eax = R32(c.edi);  // 005839E8 mov eax, [edi]
    Push(c, 0x0u);  // 005839EA push 0x00
    Push(c, c.esi);  // 005839EC push esi
    Push(c, c.eax);  // 005839ED push eax
    CallAt(c, R32(0x922548u), 0x005839F4);  // 005839EE call [0x00922548]
    c.esi = R32(0x921E54u);  // 005839F4 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 005839FA mov eax, [esi+0xDF0]
    c.xmm[0] = X86Xmm{};  // 00583A00 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB60u));  // 00583A03 movss xmm1, dword ptr [0x0083EB60]
    c.esi = c.esi + 0xDE8u;  // 00583A0B add esi, 0xDE8
    c.esp = c.esp + 0xCu;  // 00583A11 add esp, 0x0C
    ua = c.eax;
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00583A16 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00583A1C movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00583A22 movss [esp+0x2C], xmm0
    if (int32_t(ua) == 0) {  // 00583A28 jnbe 0x00583A35
        Push(c, 0x4u);  // 00583A2A push 0x04
        Push(c, 0x1u);  // 00583A2C push 0x01
        c.ecx = c.esi;  // 00583A2E mov ecx, esi
        CallAt(c, 0x00015A90, 0x00583A35);  // 00583A30 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x24u);  // 00583A35 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 00583A39 mov ecx, [esp+0x28]
    c.esi = R32(c.esi);  // 00583A3D mov esi, [esi]
    c.esp = c.esp - 0xCu;  // 00583A3F sub esp, 0x0C
    c.edx = c.esp;  // 00583A42 mov edx, esp
    W32(c.edx, c.eax);  // 00583A44 mov [edx], eax
    c.eax = R32(c.esp + 0x38u);  // 00583A46 mov eax, [esp+0x38]
    W32(c.edx + 0x4u, c.ecx);  // 00583A4A mov [edx+0x04], ecx
    c.ecx = R32(c.esi);  // 00583A4D mov ecx, [esi]
    Push(c, c.ecx);  // 00583A4F push ecx
    W32(c.edx + 0x8u, c.eax);  // 00583A50 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x00583A59);  // 00583A53 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 00583A59 add esp, 0x10
    Push(c, 0x806180u);  // 00583A5C push 0x806180
    c.ecx = c.esp + 0x14u;  // 00583A61 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00583A6A);  // 00583A65 call 0x0011EB50
    c.esi = R32(0x921E54u);  // 00583A6A mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00583A70 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00583A76 add esi, 0xDE8
    ua = c.eax;
    W32(c.esp + 0x44u, 0x1u);  // 00583A7E mov dword ptr [esp+0x44], 0x01
    if (int32_t(ua) == 0) {  // 00583A86 jnbe 0x00583A93
        Push(c, 0x4u);  // 00583A88 push 0x04
        Push(c, 0x1u);  // 00583A8A push 0x01
        c.ecx = c.esi;  // 00583A8C mov ecx, esi
        CallAt(c, 0x00015A90, 0x00583A93);  // 00583A8E call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00583A93 mov esi, [esi]
    Push(c, c.ecx);  // 00583A95 push ecx
    c.edx = c.esp + 0x14u;  // 00583A96 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00583A9A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00583A9C mov [esp+0x18], esp
    Push(c, c.edx);  // 00583AA0 push edx
    CallAt(c, 0x0011D5E0, 0x00583AA6);  // 00583AA1 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00583AA6 mov eax, [esi]
    Push(c, c.eax);  // 00583AA8 push eax
    CallAt(c, R32(0x922B54u), 0x00583AAF);  // 00583AA9 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00583AAF add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00583AB2 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebp);  // 00583AB6 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x00583ABF);  // 00583ABA call 0x0011D640
    c.esi = R32(0x921E54u);  // 00583ABF mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00583AC5 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00583ACB add esi, 0xDE8
    if (int32_t(c.eax) == 0) {  // 00583AD3 jnbe 0x00583AE0
        Push(c, 0x4u);  // 00583AD5 push 0x04
        Push(c, 0x1u);  // 00583AD7 push 0x01
        c.ecx = c.esi;  // 00583AD9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00583AE0);  // 00583ADB call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00583AE0 mov esi, [esi]
    c.esi = R32(c.esi);  // 00583AE2 mov esi, [esi]
    Push(c, c.esi);  // 00583AE4 push esi
    CallAt(c, 0x0011DB20, 0x00583AEA);  // 00583AE5 call 0x0011DB20
    c.esi = c.eax;  // 00583AEA mov esi, eax
    c.esp = c.esp + 0x4u;  // 00583AEC add esp, 0x04
    if (c.esi == 0) {  // 00583AF1 jnz 0x00583AF8
        c.esi = 0x922E94u;  // 00583AF3 mov esi, 0x922E94
    }
    Push(c, 0x9EAB50E1u);  // 00583AF8 push 0x9EAB50E1
    c.ecx = c.esi;  // 00583AFD mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00583B04);  // 00583AFF call 0x0011DB70
    if (c.eax == 0) {  // 00583B06 jnz 0x00583B1A
        c.eax = R32(0x922EC0u);  // 00583B08 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00583B0D push eax
        Push(c, 0x9EAB50E1u);  // 00583B0E push 0x9EAB50E1
        c.ecx = c.esi;  // 00583B13 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00583B1A);  // 00583B15 call 0x0011EA10
    }
    W32(c.eax, 0x0u);  // 00583B1A mov dword ptr [eax], 0x00
    c.esi = R32(0x921E54u);  // 00583B20 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00583B26 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00583B2C add esi, 0xDE8
    if (int32_t(c.eax) == 0) {  // 00583B34 jnbe 0x00583B41
        Push(c, 0x4u);  // 00583B36 push 0x04
        Push(c, 0x1u);  // 00583B38 push 0x01
        c.ecx = c.esi;  // 00583B3A mov ecx, esi
        CallAt(c, 0x00015A90, 0x00583B41);  // 00583B3C call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00583B41 mov esi, [esi]
    c.esi = R32(c.esi);  // 00583B43 mov esi, [esi]
    Push(c, c.esi);  // 00583B45 push esi
    CallAt(c, 0x0011DB20, 0x00583B4B);  // 00583B46 call 0x0011DB20
    c.esi = c.eax;  // 00583B4B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00583B4D add esp, 0x04
    if (c.esi == 0) {  // 00583B52 jnz 0x00583B59
        c.esi = 0x922E94u;  // 00583B54 mov esi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 00583B59 push 0xC51BB6D1
    c.ecx = c.esi;  // 00583B5E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00583B65);  // 00583B60 call 0x0011DB70
    if (c.eax == 0) {  // 00583B67 jnz 0x00583B7B
        c.eax = R32(0x922EC0u);  // 00583B69 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00583B6E push eax
        Push(c, 0xC51BB6D1u);  // 00583B6F push 0xC51BB6D1
        c.ecx = c.esi;  // 00583B74 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00583B7B);  // 00583B76 call 0x0011EA10
    }
    Push(c, 0x806168u);  // 00583B7B push 0x806168
    c.ecx = c.esp + 0x14u;  // 00583B80 lea ecx, [esp+0x14]
    W32(c.eax, 0x0u);  // 00583B84 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x00583B8F);  // 00583B8A call 0x0011EB50
    c.esi = R32(0x921E54u);  // 00583B8F mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00583B95 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00583B9B add esi, 0xDE8
    ua = c.eax;
    c.ebx = 0x2u;  // 00583BA3 mov ebx, 0x02
    W32(c.esp + 0x44u, c.ebx);  // 00583BA8 mov [esp+0x44], ebx
    if (int32_t(ua) == 0) {  // 00583BAC jnbe 0x00583BB9
        Push(c, 0x4u);  // 00583BAE push 0x04
        Push(c, 0x1u);  // 00583BB0 push 0x01
        c.ecx = c.esi;  // 00583BB2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00583BB9);  // 00583BB4 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00583BB9 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 00583BBB movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esi);  // 00583BC3 mov eax, [esi]
    c.ecx = c.esp + 0x10u;  // 00583BC5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00583BC9 push ecx
    c.edx = c.esp + 0x28u;  // 00583BCA lea edx, [esp+0x28]
    Push(c, c.edx);  // 00583BCE push edx
    Push(c, c.eax);  // 00583BCF push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00583BD0 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00583BD6 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00583BDC movss [esp+0x38], xmm0
    CallAt(c, R32(0x92261Cu), 0x00583BE8);  // 00583BE2 call [0x0092261C]
    c.ecx = R32(c.esp + 0x34u);  // 00583BE8 mov ecx, [esp+0x34]
    c.eax = R32(c.esp + 0x30u);  // 00583BEC mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x38u);  // 00583BF0 mov edx, [esp+0x38]
    W32(c.esp + 0x40u, c.ecx);  // 00583BF4 mov [esp+0x40], ecx
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00583BF8 movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x805688u));  // 00583BFE addss xmm0, [0x00805688]
    W32(c.esp + 0x3Cu, c.eax);  // 00583C06 mov [esp+0x3C], eax
    LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 00583C0A movss xmm2, dword ptr [esp+0x3C]
    W32(c.esp + 0x44u, c.edx);  // 00583C10 mov [esp+0x44], edx
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 00583C14 movss xmm1, dword ptr [esp+0x44]
    c.esp = c.esp + 0xCu;  // 00583C1A add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00583C1D lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 00583C21 movss [esp+0x18], xmm2
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00583C27 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 00583C2D movss [esp+0x20], xmm1
    W32(c.esp + 0x44u, c.ebp);  // 00583C33 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x00583C3C);  // 00583C37 call 0x0011D640
    Push(c, 0x806168u);  // 00583C3C push 0x806168
    c.ecx = c.esp + 0x14u;  // 00583C41 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00583C4A);  // 00583C45 call 0x0011EB50
    c.esi = R32(0x921E54u);  // 00583C4A mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00583C50 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00583C56 add esi, 0xDE8
    ua = c.eax;
    W32(c.esp + 0x44u, 0x3u);  // 00583C5E mov dword ptr [esp+0x44], 0x03
    if (int32_t(ua) == 0) {  // 00583C66 jnbe 0x00583C73
        Push(c, 0x4u);  // 00583C68 push 0x04
        Push(c, 0x1u);  // 00583C6A push 0x01
        c.ecx = c.esi;  // 00583C6C mov ecx, esi
        CallAt(c, 0x00015A90, 0x00583C73);  // 00583C6E call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00583C73 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 00583C75 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esi);  // 00583C7D mov eax, [esi]
    c.ecx = c.esp + 0x10u;  // 00583C7F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00583C83 push ecx
    c.edx = c.esp + 0x28u;  // 00583C84 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00583C88 push edx
    Push(c, c.eax);  // 00583C89 push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00583C8A movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00583C90 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00583C96 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922620u), 0x00583CA2);  // 00583C9C call [0x00922620]
    c.esp = c.esp + 0xCu;  // 00583CA2 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00583CA5 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebp);  // 00583CA9 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x00583CB2);  // 00583CAD call 0x0011D640
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00583CB2 movss xmm0, dword ptr [esp+0x18]
    c.eax = R32(0x921E54u);  // 00583CB8 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xCD0u);  // 00583CBD mov eax, [eax+0xCD0]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00583CC3 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00583CC9 movss xmm0, dword ptr [esp+0x1C]
    c.ecx = R32(c.esp + 0x30u);  // 00583CCF mov ecx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00583CD3 movss [esp+0x34], xmm0
    c.edx = R32(c.esp + 0x34u);  // 00583CD9 mov edx, [esp+0x34]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00583CDD cvtsi2ss xmm0, eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00583CE1 movss [esp+0x38], xmm0
    c.eax = R32(c.esp + 0x38u);  // 00583CE7 mov eax, [esp+0x38]
    W32(c.esp + 0x18u, c.ecx);  // 00583CEB mov [esp+0x18], ecx
    Push(c, 0x83AB98u);  // 00583CEF push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 00583CF4 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.edx);  // 00583CF8 mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.eax);  // 00583CFC mov [esp+0x24], eax
    CallAt(c, 0x0011EB50, 0x00583D05);  // 00583D00 call 0x0011EB50
    Push(c, 0x0u);  // 00583D05 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00583D07 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00583D0B push ecx
    c.edx = c.esp + 0x18u;  // 00583D0C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00583D10 push edx
    W32(c.esp + 0x50u, 0x4u);  // 00583D11 mov dword ptr [esp+0x50], 0x04
    CallAt(c, R32(0x9222F0u), 0x00583D1F);  // 00583D19 call [0x009222F0]
    c.esi = R32(0x921E54u);  // 00583D1F mov esi, [0x00921E54]
    c.esi = c.esi + 0xDE8u;  // 00583D25 add esi, 0xDE8
    c.edi = c.eax;  // 00583D2B mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 00583D2D mov eax, [esi+0x08]
    c.esp = c.esp + 0xCu;  // 00583D30 add esp, 0x0C
    if (c.eax <= 0x1u) {  // 00583D36 jnbe 0x00583D42
        Push(c, 0x5u);  // 00583D38 push 0x05
        Push(c, c.ebx);  // 00583D3A push ebx
        c.ecx = c.esi;  // 00583D3B mov ecx, esi
        CallAt(c, 0x00015A90, 0x00583D42);  // 00583D3D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00583D42 mov esi, [esi]
    c.esi = c.esi + 0x4u;  // 00583D44 add esi, 0x04
    c.ecx = c.esp + 0x10u;  // 00583D47 lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 00583D4B mov [esi], edi
    W32(c.esp + 0x44u, c.ebp);  // 00583D4D mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x00583D56);  // 00583D51 call 0x0011D640
    c.esi = R32(0x921E54u);  // 00583D56 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00583D5C mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00583D62 add esi, 0xDE8
    if (c.eax <= 0x1u) {  // 00583D6B jnbe 0x00583D77
        Push(c, 0x5u);  // 00583D6D push 0x05
        Push(c, c.ebx);  // 00583D6F push ebx
        c.ecx = c.esi;  // 00583D70 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00583D77);  // 00583D72 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x24u);  // 00583D77 mov edx, [esp+0x24]
    c.eax = R32(c.esi);  // 00583D7B mov eax, [esi]
    c.esp = c.esp - 0xCu;  // 00583D7D sub esp, 0x0C
    c.ecx = c.esp;  // 00583D80 mov ecx, esp
    W32(c.ecx, c.edx);  // 00583D82 mov [ecx], edx
    c.edx = R32(c.esp + 0x34u);  // 00583D84 mov edx, [esp+0x34]
    c.eax = c.eax + 0x4u;  // 00583D88 add eax, 0x04
    c.eax = R32(c.eax);  // 00583D8B mov eax, [eax]
    W32(c.ecx + 0x4u, c.edx);  // 00583D8D mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x38u);  // 00583D90 mov edx, [esp+0x38]
    Push(c, c.eax);  // 00583D94 push eax
    W32(c.ecx + 0x8u, c.edx);  // 00583D95 mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x00583D9E);  // 00583D98 call [0x00922BA4]
    c.esi = R32(0x921E54u);  // 00583D9E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x854u);  // 00583DA4 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 00583DAA add esi, 0x84C
    c.esp = c.esp + 0x10u;  // 00583DB0 add esp, 0x10
    if (c.eax <= c.ebx) {  // 00583DB5 jnbe 0x00583DC2
        Push(c, 0x6u);  // 00583DB7 push 0x06
        Push(c, 0x3u);  // 00583DB9 push 0x03
        c.ecx = c.esi;  // 00583DBB mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00583DC2);  // 00583DBD call 0x0045C2E0
    }
    c.edi = R32(0x921E54u);  // 00583DC2 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 00583DC8 mov esi, [esi]
    c.eax = R32(c.edi + 0xDF0u);  // 00583DCA mov eax, [edi+0xDF0]
    c.edi = c.edi + 0xDE8u;  // 00583DD0 add edi, 0xDE8
    c.esi = c.esi + 0x8u;  // 00583DD6 add esi, 0x08
    if (c.eax <= 0x1u) {  // 00583DDC jnbe 0x00583DE8
        Push(c, 0x5u);  // 00583DDE push 0x05
        Push(c, c.ebx);  // 00583DE0 push ebx
        c.ecx = c.edi;  // 00583DE1 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00583DE8);  // 00583DE3 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00583DE8 mov eax, [edi]
    c.eax = c.eax + 0x4u;  // 00583DEA add eax, 0x04
    c.eax = R32(c.eax);  // 00583DED mov eax, [eax]
    Push(c, 0x0u);  // 00583DEF push 0x00
    Push(c, c.esi);  // 00583DF1 push esi
    Push(c, c.eax);  // 00583DF2 push eax
    CallAt(c, R32(0x922548u), 0x00583DF9);  // 00583DF3 call [0x00922548]
    c.esi = R32(0x921E54u);  // 00583DF9 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00583DFF mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00583E05 add esi, 0xDE8
    c.esp = c.esp + 0xCu;  // 00583E0B add esp, 0x0C
    if (int32_t(c.eax) == 0) {  // 00583E10 jnbe 0x00583E1D
        Push(c, 0x4u);  // 00583E12 push 0x04
        Push(c, 0x1u);  // 00583E14 push 0x01
        c.ecx = c.esi;  // 00583E16 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00583E1D);  // 00583E18 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 00583E1D mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xDF0u);  // 00583E23 mov eax, [edi+0xDF0]
    c.esi = R32(c.esi);  // 00583E29 mov esi, [esi]
    c.edi = c.edi + 0xDE8u;  // 00583E2B add edi, 0xDE8
    if (c.eax <= 0x1u) {  // 00583E34 jnbe 0x00583E40
        Push(c, 0x5u);  // 00583E36 push 0x05
        Push(c, c.ebx);  // 00583E38 push ebx
        c.ecx = c.edi;  // 00583E39 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00583E40);  // 00583E3B call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00583E40 mov eax, [edi]
    c.ecx = R32(c.esi);  // 00583E42 mov ecx, [esi]
    c.eax = c.eax + 0x4u;  // 00583E44 add eax, 0x04
    c.eax = R32(c.eax);  // 00583E47 mov eax, [eax]
    Push(c, c.ecx);  // 00583E49 push ecx
    Push(c, c.eax);  // 00583E4A push eax
    CallAt(c, R32(0x9224FCu), 0x00583E51);  // 00583E4B call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 00583E51 add esp, 0x08
    Push(c, 0x80615Cu);  // 00583E54 push 0x80615C
    c.ecx = c.esp + 0x14u;  // 00583E59 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00583E62);  // 00583E5D call 0x0011EB50
    c.esi = R32(0x921E54u);  // 00583E62 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00583E68 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00583E6E add esi, 0xDE8
    c.edi = 0x1u;  // 00583E74 mov edi, 0x01
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x44u, 0x5u);  // 00583E7B mov dword ptr [esp+0x44], 0x05
    if (ua <= ub) {  // 00583E83 jnbe 0x00583E8F
        Push(c, 0x5u);  // 00583E85 push 0x05
        Push(c, c.ebx);  // 00583E87 push ebx
        c.ecx = c.esi;  // 00583E88 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00583E8F);  // 00583E8A call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00583E8F mov esi, [esi]
    Push(c, c.ecx);  // 00583E91 push ecx
    c.edx = c.esp + 0x14u;  // 00583E92 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00583E96 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00583E98 mov [esp+0x18], esp
    Push(c, c.edx);  // 00583E9C push edx
    c.esi = c.esi + 0x4u;  // 00583E9D add esi, 0x04
    CallAt(c, 0x0011D5E0, 0x00583EA5);  // 00583EA0 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00583EA5 mov eax, [esi]
    Push(c, c.eax);  // 00583EA7 push eax
    CallAt(c, R32(0x922B54u), 0x00583EAE);  // 00583EA8 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00583EAE add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00583EB1 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebp);  // 00583EB5 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x00583EBE);  // 00583EB9 call 0x0011D640
    c.esi = R32(0x921E54u);  // 00583EBE mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00583EC4 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00583ECA add esi, 0xDE8
    if (c.eax <= c.edi) {  // 00583ED2 jnbe 0x00583EDE
        Push(c, 0x5u);  // 00583ED4 push 0x05
        Push(c, c.ebx);  // 00583ED6 push ebx
        c.ecx = c.esi;  // 00583ED7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00583EDE);  // 00583ED9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00583EDE mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 00583EE0 add eax, 0x04
    c.eax = R32(c.eax);  // 00583EE3 mov eax, [eax]
    Push(c, c.eax);  // 00583EE5 push eax
    CallAt(c, 0x0011DB20, 0x00583EEB);  // 00583EE6 call 0x0011DB20
    c.esi = c.eax;  // 00583EEB mov esi, eax
    c.esp = c.esp + 0x4u;  // 00583EED add esp, 0x04
    if (c.esi == 0) {  // 00583EF2 jnz 0x00583EF9
        c.esi = 0x922E94u;  // 00583EF4 mov esi, 0x922E94
    }
    Push(c, 0x9EAB50E1u);  // 00583EF9 push 0x9EAB50E1
    c.ecx = c.esi;  // 00583EFE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00583F05);  // 00583F00 call 0x0011DB70
    if (c.eax == 0) {  // 00583F07 jnz 0x00583F1B
        c.eax = R32(0x922EC0u);  // 00583F09 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00583F0E push eax
        Push(c, 0x9EAB50E1u);  // 00583F0F push 0x9EAB50E1
        c.ecx = c.esi;  // 00583F14 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00583F1B);  // 00583F16 call 0x0011EA10
    }
    W32(c.eax, c.ebx);  // 00583F1B mov [eax], ebx
    c.esi = R32(0x921E54u);  // 00583F1D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00583F23 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00583F29 add esi, 0xDE8
    if (c.eax <= c.edi) {  // 00583F31 jnbe 0x00583F3D
        Push(c, 0x5u);  // 00583F33 push 0x05
        Push(c, c.ebx);  // 00583F35 push ebx
        c.ecx = c.esi;  // 00583F36 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00583F3D);  // 00583F38 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00583F3D mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 00583F3F add eax, 0x04
    c.eax = R32(c.eax);  // 00583F42 mov eax, [eax]
    Push(c, c.eax);  // 00583F44 push eax
    CallAt(c, 0x0011DB20, 0x00583F4A);  // 00583F45 call 0x0011DB20
    c.esi = c.eax;  // 00583F4A mov esi, eax
    c.esp = c.esp + 0x4u;  // 00583F4C add esp, 0x04
    if (c.esi == 0) {  // 00583F51 jnz 0x00583F58
        c.esi = 0x922E94u;  // 00583F53 mov esi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 00583F58 push 0xC51BB6D1
    c.ecx = c.esi;  // 00583F5D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00583F64);  // 00583F5F call 0x0011DB70
    if (c.eax == 0) {  // 00583F66 jnz 0x00583F7A
        c.eax = R32(0x922EC0u);  // 00583F68 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00583F6D push eax
        Push(c, 0xC51BB6D1u);  // 00583F6E push 0xC51BB6D1
        c.ecx = c.esi;  // 00583F73 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00583F7A);  // 00583F75 call 0x0011EA10
    }
    Push(c, 0x806148u);  // 00583F7A push 0x806148
    c.ecx = c.esp + 0x14u;  // 00583F7F lea ecx, [esp+0x14]
    W32(c.eax, 0x4u);  // 00583F83 mov dword ptr [eax], 0x04
    CallAt(c, 0x0011EB50, 0x00583F8E);  // 00583F89 call 0x0011EB50
    c.esi = R32(0x921E54u);  // 00583F8E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00583F94 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00583F9A add esi, 0xDE8
    ua = c.eax;
    W32(c.esp + 0x44u, 0x6u);  // 00583FA2 mov dword ptr [esp+0x44], 0x06
    if (int32_t(ua) == 0) {  // 00583FAA jnbe 0x00583FB6
        Push(c, 0x4u);  // 00583FAC push 0x04
        Push(c, c.edi);  // 00583FAE push edi
        c.ecx = c.esi;  // 00583FAF mov ecx, esi
        CallAt(c, 0x00015A90, 0x00583FB6);  // 00583FB1 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00583FB6 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 00583FB8 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esi);  // 00583FC0 mov eax, [esi]
    c.ecx = c.esp + 0x10u;  // 00583FC2 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00583FC6 push ecx
    c.edx = c.esp + 0x28u;  // 00583FC7 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00583FCB push edx
    Push(c, c.eax);  // 00583FCC push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00583FCD movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00583FD3 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00583FD9 movss [esp+0x38], xmm0
    CallAt(c, R32(0x92261Cu), 0x00583FE5);  // 00583FDF call [0x0092261C]
    c.ecx = R32(c.esp + 0x34u);  // 00583FE5 mov ecx, [esp+0x34]
    c.eax = R32(c.esp + 0x30u);  // 00583FE9 mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x38u);  // 00583FED mov edx, [esp+0x38]
    W32(c.esp + 0x40u, c.ecx);  // 00583FF1 mov [esp+0x40], ecx
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 00583FF5 movss xmm1, dword ptr [esp+0x40]
    W32(c.esp + 0x3Cu, c.eax);  // 00583FFB mov [esp+0x3C], eax
    LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 00583FFF movss xmm2, dword ptr [esp+0x3C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83F010u));  // 00584005 addss xmm2, [0x0083F010]
    W32(c.esp + 0x44u, c.edx);  // 0058400D mov [esp+0x44], edx
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 00584011 movss xmm0, dword ptr [esp+0x44]
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 00584017 movss [esp+0x40], xmm1
    c.ecx = R32(c.esp + 0x40u);  // 0058401D mov ecx, [esp+0x40]
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 00584021 movss [esp+0x3C], xmm2
    c.eax = R32(c.esp + 0x3Cu);  // 00584027 mov eax, [esp+0x3C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0058402B movss [esp+0x44], xmm0
    c.edx = R32(c.esp + 0x44u);  // 00584031 mov edx, [esp+0x44]
    W32(c.esp + 0x28u, c.ecx);  // 00584035 mov [esp+0x28], ecx
    c.esp = c.esp + 0xCu;  // 00584039 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0058403C lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 00584040 mov [esp+0x18], eax
    W32(c.esp + 0x20u, c.edx);  // 00584044 mov [esp+0x20], edx
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00584048 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00584055);  // 00584050 call 0x0011D640
    Push(c, 0x806148u);  // 00584055 push 0x806148
    c.ecx = c.esp + 0x14u;  // 0058405A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00584063);  // 0058405E call 0x0011EB50
    c.esi = R32(0x921E54u);  // 00584063 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00584069 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 0058406F add esi, 0xDE8
    ua = c.eax;
    c.ebp = 0x7u;  // 00584077 mov ebp, 0x07
    W32(c.esp + 0x44u, c.ebp);  // 0058407C mov [esp+0x44], ebp
    if (int32_t(ua) == 0) {  // 00584080 jnbe 0x0058408D
        Push(c, 0x4u);  // 00584082 push 0x04
        Push(c, 0x1u);  // 00584084 push 0x01
        c.ecx = c.esi;  // 00584086 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0058408D);  // 00584088 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0058408D mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 0058408F movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esi);  // 00584097 mov eax, [esi]
    c.ecx = c.esp + 0x10u;  // 00584099 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0058409D push ecx
    c.edx = c.esp + 0x28u;  // 0058409E lea edx, [esp+0x28]
    Push(c, c.edx);  // 005840A2 push edx
    Push(c, c.eax);  // 005840A3 push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005840A4 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005840AA movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005840B0 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922620u), 0x005840BC);  // 005840B6 call [0x00922620]
    c.esp = c.esp + 0xCu;  // 005840BC add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 005840BF lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 005840C3 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005840D0);  // 005840CB call 0x0011D640
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 005840D0 movss xmm0, dword ptr [esp+0x18]
    c.eax = R32(0x921E54u);  // 005840D6 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xCD0u);  // 005840DB mov eax, [eax+0xCD0]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005840E1 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 005840E7 movss xmm0, dword ptr [esp+0x1C]
    c.ecx = R32(c.esp + 0x30u);  // 005840ED mov ecx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005840F1 movss [esp+0x34], xmm0
    c.edx = R32(c.esp + 0x34u);  // 005840F7 mov edx, [esp+0x34]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005840FB cvtsi2ss xmm0, eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005840FF movss [esp+0x38], xmm0
    c.eax = R32(c.esp + 0x38u);  // 00584105 mov eax, [esp+0x38]
    W32(c.esp + 0x18u, c.ecx);  // 00584109 mov [esp+0x18], ecx
    Push(c, 0x83AB88u);  // 0058410D push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00584112 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.edx);  // 00584116 mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.eax);  // 0058411A mov [esp+0x24], eax
    CallAt(c, 0x0011EB50, 0x00584123);  // 0058411E call 0x0011EB50
    Push(c, 0x0u);  // 00584123 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00584125 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00584129 push ecx
    c.edx = c.esp + 0x18u;  // 0058412A lea edx, [esp+0x18]
    Push(c, c.edx);  // 0058412E push edx
    W32(c.esp + 0x50u, 0x8u);  // 0058412F mov dword ptr [esp+0x50], 0x08
    CallAt(c, R32(0x9222F0u), 0x0058413D);  // 00584137 call [0x009222F0]
    c.esi = R32(0x921E54u);  // 0058413D mov esi, [0x00921E54]
    c.esi = c.esi + 0xDE8u;  // 00584143 add esi, 0xDE8
    c.edi = c.eax;  // 00584149 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 0058414B mov eax, [esi+0x08]
    c.esp = c.esp + 0xCu;  // 0058414E add esp, 0x0C
    if (c.eax <= c.ebx) {  // 00584153 jnbe 0x00584160
        Push(c, 0x6u);  // 00584155 push 0x06
        Push(c, 0x3u);  // 00584157 push 0x03
        c.ecx = c.esi;  // 00584159 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00584160);  // 0058415B call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00584160 mov esi, [esi]
    c.esi = c.esi + 0x8u;  // 00584162 add esi, 0x08
    c.ecx = c.esp + 0x10u;  // 00584165 lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 00584169 mov [esi], edi
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0058416B mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00584178);  // 00584173 call 0x0011D640
    c.esi = R32(0x921E54u);  // 00584178 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 0058417E mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00584184 add esi, 0xDE8
    if (c.eax <= c.ebx) {  // 0058418C jnbe 0x00584199
        Push(c, 0x6u);  // 0058418E push 0x06
        Push(c, 0x3u);  // 00584190 push 0x03
        c.ecx = c.esi;  // 00584192 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00584199);  // 00584194 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x24u);  // 00584199 mov edx, [esp+0x24]
    c.eax = R32(c.esi);  // 0058419D mov eax, [esi]
    c.esp = c.esp - 0xCu;  // 0058419F sub esp, 0x0C
    c.ecx = c.esp;  // 005841A2 mov ecx, esp
    W32(c.ecx, c.edx);  // 005841A4 mov [ecx], edx
    c.edx = R32(c.esp + 0x34u);  // 005841A6 mov edx, [esp+0x34]
    c.eax = c.eax + 0x8u;  // 005841AA add eax, 0x08
    c.eax = R32(c.eax);  // 005841AD mov eax, [eax]
    W32(c.ecx + 0x4u, c.edx);  // 005841AF mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x38u);  // 005841B2 mov edx, [esp+0x38]
    Push(c, c.eax);  // 005841B6 push eax
    W32(c.ecx + 0x8u, c.edx);  // 005841B7 mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x005841C0);  // 005841BA call [0x00922BA4]
    c.esi = R32(0x921E54u);  // 005841C0 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 005841C6 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 005841CC add esi, 0xDE8
    c.esp = c.esp + 0x10u;  // 005841D2 add esp, 0x10
    if (int32_t(c.eax) == 0) {  // 005841D7 jnbe 0x005841E4
        Push(c, 0x4u);  // 005841D9 push 0x04
        Push(c, 0x1u);  // 005841DB push 0x01
        c.ecx = c.esi;  // 005841DD mov ecx, esi
        CallAt(c, 0x00015A90, 0x005841E4);  // 005841DF call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005841E4 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xDF0u);  // 005841EA mov eax, [edi+0xDF0]
    c.esi = R32(c.esi);  // 005841F0 mov esi, [esi]
    c.edi = c.edi + 0xDE8u;  // 005841F2 add edi, 0xDE8
    if (c.eax <= c.ebx) {  // 005841FA jnbe 0x00584207
        Push(c, 0x6u);  // 005841FC push 0x06
        Push(c, 0x3u);  // 005841FE push 0x03
        c.ecx = c.edi;  // 00584200 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00584207);  // 00584202 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00584207 mov eax, [edi]
    c.ecx = R32(c.esi);  // 00584209 mov ecx, [esi]
    c.eax = c.eax + 0x8u;  // 0058420B add eax, 0x08
    c.eax = R32(c.eax);  // 0058420E mov eax, [eax]
    Push(c, c.ecx);  // 00584210 push ecx
    Push(c, c.eax);  // 00584211 push eax
    CallAt(c, R32(0x9224FCu), 0x00584218);  // 00584212 call [0x009224FC]
    c.esi = R32(0x921E54u);  // 00584218 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 0058421E mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00584224 add esi, 0xDE8
    c.esp = c.esp + 0x8u;  // 0058422A add esp, 0x08
    if (c.eax <= c.ebx) {  // 0058422F jnbe 0x0058423C
        Push(c, 0x6u);  // 00584231 push 0x06
        Push(c, 0x3u);  // 00584233 push 0x03
        c.ecx = c.esi;  // 00584235 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0058423C);  // 00584237 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0058423C mov eax, [esi]
    c.esi = R32(c.eax + 0x8u);  // 0058423E mov esi, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 00584241 add eax, 0x08
    Push(c, 0xCu);  // 00584244 push 0x0C
    CallAt(c, R32(0x922928u), 0x0058424C);  // 00584246 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0058424C add esp, 0x04
    ua = c.eax;
    c.ebx = 0x56E670u;  // 00584251 mov ebx, 0x56E670
    if (ua != 0) {  // 00584256 jz 0x00584266
        W32(c.eax, 0x7F5BA0u);  // 00584258 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 0058425E mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 00584261 mov [eax+0x08], esi
        goto loc_00584268;  // 00584264 jmp 0x00584268
    }
    c.eax = 0u;  // 00584266 xor eax, eax
loc_00584268:
    Push(c, 0x0u);  // 00584268 push 0x00
    Push(c, c.eax);  // 0058426A push eax
    Push(c, c.esi);  // 0058426B push esi
    Push(c, 0x0u);  // 0058426C push 0x00
    Push(c, 0x0u);  // 0058426E push 0x00
    Push(c, 0x0u);  // 00584270 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00584278);  // 00584272 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00584278 add esp, 0x18
    Push(c, 0x80613Cu);  // 0058427B push 0x80613C
    c.ecx = c.esp + 0x14u;  // 00584280 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00584289);  // 00584284 call 0x0011EB50
    c.esi = R32(0x921E54u);  // 00584289 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 0058428F mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00584295 add esi, 0xDE8
    c.edi = 0x2u;  // 0058429B mov edi, 0x02
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x44u, 0x9u);  // 005842A2 mov dword ptr [esp+0x44], 0x09
    if (ua <= ub) {  // 005842AA jnbe 0x005842B7
        Push(c, 0x6u);  // 005842AC push 0x06
        Push(c, 0x3u);  // 005842AE push 0x03
        c.ecx = c.esi;  // 005842B0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005842B7);  // 005842B2 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005842B7 mov esi, [esi]
    Push(c, c.ecx);  // 005842B9 push ecx
    c.edx = c.esp + 0x14u;  // 005842BA lea edx, [esp+0x14]
    c.ecx = c.esp;  // 005842BE mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005842C0 mov [esp+0x18], esp
    Push(c, c.edx);  // 005842C4 push edx
    c.esi = c.esi + 0x8u;  // 005842C5 add esi, 0x08
    CallAt(c, 0x0011D5E0, 0x005842CD);  // 005842C8 call 0x0011D5E0
    c.eax = R32(c.esi);  // 005842CD mov eax, [esi]
    Push(c, c.eax);  // 005842CF push eax
    CallAt(c, R32(0x922B54u), 0x005842D6);  // 005842D0 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 005842D6 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005842D9 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 005842DD mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005842EA);  // 005842E5 call 0x0011D640
    c.esi = R32(0x921E54u);  // 005842EA mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 005842F0 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 005842F6 add esi, 0xDE8
    if (c.eax <= c.edi) {  // 005842FE jnbe 0x0058430B
        Push(c, 0x6u);  // 00584300 push 0x06
        Push(c, 0x3u);  // 00584302 push 0x03
        c.ecx = c.esi;  // 00584304 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0058430B);  // 00584306 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0058430B mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 0058430D add eax, 0x08
    c.eax = R32(c.eax);  // 00584310 mov eax, [eax]
    Push(c, c.eax);  // 00584312 push eax
    CallAt(c, 0x0011DB20, 0x00584318);  // 00584313 call 0x0011DB20
    c.esi = c.eax;  // 00584318 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0058431A add esp, 0x04
    if (c.esi == 0) {  // 0058431F jnz 0x00584326
        c.esi = 0x922E94u;  // 00584321 mov esi, 0x922E94
    }
    Push(c, 0x9EAB50E1u);  // 00584326 push 0x9EAB50E1
    c.ecx = c.esi;  // 0058432B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00584332);  // 0058432D call 0x0011DB70
    if (c.eax == 0) {  // 00584334 jnz 0x00584348
        c.eax = R32(0x922EC0u);  // 00584336 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0058433B push eax
        Push(c, 0x9EAB50E1u);  // 0058433C push 0x9EAB50E1
        c.ecx = c.esi;  // 00584341 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00584348);  // 00584343 call 0x0011EA10
    }
    W32(c.eax, 0x0u);  // 00584348 mov dword ptr [eax], 0x00
    c.esi = R32(0x921E54u);  // 0058434E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00584354 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 0058435A add esi, 0xDE8
    if (c.eax <= c.edi) {  // 00584362 jnbe 0x0058436F
        Push(c, 0x6u);  // 00584364 push 0x06
        Push(c, 0x3u);  // 00584366 push 0x03
        c.ecx = c.esi;  // 00584368 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0058436F);  // 0058436A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0058436F mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 00584371 add eax, 0x08
    c.eax = R32(c.eax);  // 00584374 mov eax, [eax]
    Push(c, c.eax);  // 00584376 push eax
    CallAt(c, 0x0011DB20, 0x0058437C);  // 00584377 call 0x0011DB20
    c.esi = c.eax;  // 0058437C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0058437E add esp, 0x04
    if (c.esi == 0) {  // 00584383 jnz 0x0058438A
        c.esi = 0x922E94u;  // 00584385 mov esi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 0058438A push 0xC51BB6D1
    c.ecx = c.esi;  // 0058438F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00584396);  // 00584391 call 0x0011DB70
    if (c.eax == 0) {  // 00584398 jnz 0x005843AC
        c.eax = R32(0x922EC0u);  // 0058439A mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0058439F push eax
        Push(c, 0xC51BB6D1u);  // 005843A0 push 0xC51BB6D1
        c.ecx = c.esi;  // 005843A5 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005843AC);  // 005843A7 call 0x0011EA10
    }
    Push(c, 0x806120u);  // 005843AC push 0x806120
    c.ecx = c.esp + 0x14u;  // 005843B1 lea ecx, [esp+0x14]
    W32(c.eax, 0x5u);  // 005843B5 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x005843C0);  // 005843BB call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005843C0 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 005843C6 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 005843CC add esi, 0xDE8
    ua = c.eax;
    W32(c.esp + 0x44u, 0xAu);  // 005843D4 mov dword ptr [esp+0x44], 0x0A
    if (int32_t(ua) == 0) {  // 005843DC jnbe 0x005843E9
        Push(c, 0x4u);  // 005843DE push 0x04
        Push(c, 0x1u);  // 005843E0 push 0x01
        c.ecx = c.esi;  // 005843E2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005843E9);  // 005843E4 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005843E9 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005843EB movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esi);  // 005843F3 mov eax, [esi]
    c.ecx = c.esp + 0x10u;  // 005843F5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005843F9 push ecx
    c.edx = c.esp + 0x28u;  // 005843FA lea edx, [esp+0x28]
    Push(c, c.edx);  // 005843FE push edx
    Push(c, c.eax);  // 005843FF push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00584400 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00584406 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0058440C movss [esp+0x38], xmm0
    CallAt(c, R32(0x92261Cu), 0x00584418);  // 00584412 call [0x0092261C]
    c.ecx = R32(c.esp + 0x34u);  // 00584418 mov ecx, [esp+0x34]
    c.eax = R32(c.esp + 0x30u);  // 0058441C mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x38u);  // 00584420 mov edx, [esp+0x38]
    W32(c.esp + 0x28u, c.ecx);  // 00584424 mov [esp+0x28], ecx
    c.esp = c.esp + 0xCu;  // 00584428 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0058442B lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 0058442F mov [esp+0x18], eax
    W32(c.esp + 0x20u, c.edx);  // 00584433 mov [esp+0x20], edx
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00584437 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00584444);  // 0058443F call 0x0011D640
    Push(c, 0x806120u);  // 00584444 push 0x806120
    c.ecx = c.esp + 0x14u;  // 00584449 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00584452);  // 0058444D call 0x0011EB50
    c.esi = R32(0x921E54u);  // 00584452 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00584458 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 0058445E add esi, 0xDE8
    ua = c.eax;
    W32(c.esp + 0x44u, 0xBu);  // 00584466 mov dword ptr [esp+0x44], 0x0B
    if (int32_t(ua) == 0) {  // 0058446E jnbe 0x0058447B
        Push(c, 0x4u);  // 00584470 push 0x04
        Push(c, 0x1u);  // 00584472 push 0x01
        c.ecx = c.esi;  // 00584474 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0058447B);  // 00584476 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0058447B mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 0058447D movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esi);  // 00584485 mov eax, [esi]
    c.ecx = c.esp + 0x10u;  // 00584487 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0058448B push ecx
    c.edx = c.esp + 0x28u;  // 0058448C lea edx, [esp+0x28]
    Push(c, c.edx);  // 00584490 push edx
    Push(c, c.eax);  // 00584491 push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00584492 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00584498 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0058449E movss [esp+0x38], xmm0
    CallAt(c, R32(0x922620u), 0x005844AA);  // 005844A4 call [0x00922620]
    c.esp = c.esp + 0xCu;  // 005844AA add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 005844AD lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 005844B1 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005844BE);  // 005844B9 call 0x0011D640
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 005844BE movss xmm0, dword ptr [esp+0x18]
    c.eax = R32(0x921E54u);  // 005844C4 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xCD0u);  // 005844C9 mov eax, [eax+0xCD0]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005844CF movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 005844D5 movss xmm0, dword ptr [esp+0x1C]
    c.ecx = R32(c.esp + 0x30u);  // 005844DB mov ecx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005844DF movss [esp+0x34], xmm0
    c.edx = R32(c.esp + 0x34u);  // 005844E5 mov edx, [esp+0x34]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005844E9 cvtsi2ss xmm0, eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005844ED movss [esp+0x38], xmm0
    c.eax = R32(c.esp + 0x38u);  // 005844F3 mov eax, [esp+0x38]
    W32(c.esp + 0x18u, c.ecx);  // 005844F7 mov [esp+0x18], ecx
    Push(c, 0x83AB98u);  // 005844FB push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 00584500 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.edx);  // 00584504 mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.eax);  // 00584508 mov [esp+0x24], eax
    CallAt(c, 0x0011EB50, 0x00584511);  // 0058450C call 0x0011EB50
    Push(c, 0x0u);  // 00584511 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00584513 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00584517 push ecx
    c.edx = c.esp + 0x18u;  // 00584518 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0058451C push edx
    W32(c.esp + 0x50u, 0xCu);  // 0058451D mov dword ptr [esp+0x50], 0x0C
    CallAt(c, R32(0x9222F0u), 0x0058452B);  // 00584525 call [0x009222F0]
    c.esi = R32(0x921E54u);  // 0058452B mov esi, [0x00921E54]
    c.esi = c.esi + 0xDE8u;  // 00584531 add esi, 0xDE8
    c.edi = c.eax;  // 00584537 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 00584539 mov eax, [esi+0x08]
    c.esp = c.esp + 0xCu;  // 0058453C add esp, 0x0C
    if (c.eax <= 0x3u) {  // 00584542 jnbe 0x0058454E
        Push(c, c.ebp);  // 00584544 push ebp
        Push(c, 0x4u);  // 00584545 push 0x04
        c.ecx = c.esi;  // 00584547 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0058454E);  // 00584549 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0058454E mov esi, [esi]
    c.esi = c.esi + 0xCu;  // 00584550 add esi, 0x0C
    c.ecx = c.esp + 0x10u;  // 00584553 lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 00584557 mov [esi], edi
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00584559 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00584566);  // 00584561 call 0x0011D640
    c.esi = R32(0x921E54u);  // 00584566 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 0058456C mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00584572 add esi, 0xDE8
    if (c.eax <= 0x3u) {  // 0058457B jnbe 0x00584587
        Push(c, c.ebp);  // 0058457D push ebp
        Push(c, 0x4u);  // 0058457E push 0x04
        c.ecx = c.esi;  // 00584580 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00584587);  // 00584582 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x24u);  // 00584587 mov edx, [esp+0x24]
    c.eax = R32(c.esi);  // 0058458B mov eax, [esi]
    c.esp = c.esp - 0xCu;  // 0058458D sub esp, 0x0C
    c.ecx = c.esp;  // 00584590 mov ecx, esp
    W32(c.ecx, c.edx);  // 00584592 mov [ecx], edx
    c.edx = R32(c.esp + 0x34u);  // 00584594 mov edx, [esp+0x34]
    c.eax = c.eax + 0xCu;  // 00584598 add eax, 0x0C
    c.eax = R32(c.eax);  // 0058459B mov eax, [eax]
    W32(c.ecx + 0x4u, c.edx);  // 0058459D mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x38u);  // 005845A0 mov edx, [esp+0x38]
    Push(c, c.eax);  // 005845A4 push eax
    W32(c.ecx + 0x8u, c.edx);  // 005845A5 mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x005845AE);  // 005845A8 call [0x00922BA4]
    c.esi = R32(0x921E54u);  // 005845AE mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x854u);  // 005845B4 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 005845BA add esi, 0x84C
    c.esp = c.esp + 0x10u;  // 005845C0 add esp, 0x10
    if (c.eax <= 0x3u) {  // 005845C6 jnbe 0x005845D2
        Push(c, c.ebp);  // 005845C8 push ebp
        Push(c, 0x4u);  // 005845C9 push 0x04
        c.ecx = c.esi;  // 005845CB mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005845D2);  // 005845CD call 0x0045C2E0
    }
    c.edi = R32(0x921E54u);  // 005845D2 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005845D8 mov esi, [esi]
    c.eax = R32(c.edi + 0xDF0u);  // 005845DA mov eax, [edi+0xDF0]
    c.edi = c.edi + 0xDE8u;  // 005845E0 add edi, 0xDE8
    c.esi = c.esi + 0xCu;  // 005845E6 add esi, 0x0C
    if (c.eax <= 0x3u) {  // 005845EC jnbe 0x005845F8
        Push(c, c.ebp);  // 005845EE push ebp
        Push(c, 0x4u);  // 005845EF push 0x04
        c.ecx = c.edi;  // 005845F1 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005845F8);  // 005845F3 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005845F8 mov eax, [edi]
    c.eax = c.eax + 0xCu;  // 005845FA add eax, 0x0C
    c.eax = R32(c.eax);  // 005845FD mov eax, [eax]
    Push(c, 0x0u);  // 005845FF push 0x00
    Push(c, c.esi);  // 00584601 push esi
    Push(c, c.eax);  // 00584602 push eax
    CallAt(c, R32(0x922548u), 0x00584609);  // 00584603 call [0x00922548]
    c.esi = R32(0x921E54u);  // 00584609 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 0058460F mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00584615 add esi, 0xDE8
    c.esp = c.esp + 0xCu;  // 0058461B add esp, 0x0C
    if (int32_t(c.eax) == 0) {  // 00584620 jnbe 0x0058462D
        Push(c, 0x4u);  // 00584622 push 0x04
        Push(c, 0x1u);  // 00584624 push 0x01
        c.ecx = c.esi;  // 00584626 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0058462D);  // 00584628 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 0058462D mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xDF0u);  // 00584633 mov eax, [edi+0xDF0]
    c.esi = R32(c.esi);  // 00584639 mov esi, [esi]
    c.edi = c.edi + 0xDE8u;  // 0058463B add edi, 0xDE8
    if (c.eax <= 0x3u) {  // 00584644 jnbe 0x00584650
        Push(c, c.ebp);  // 00584646 push ebp
        Push(c, 0x4u);  // 00584647 push 0x04
        c.ecx = c.edi;  // 00584649 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00584650);  // 0058464B call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00584650 mov eax, [edi]
    c.ecx = R32(c.esi);  // 00584652 mov ecx, [esi]
    c.eax = c.eax + 0xCu;  // 00584654 add eax, 0x0C
    c.eax = R32(c.eax);  // 00584657 mov eax, [eax]
    Push(c, c.ecx);  // 00584659 push ecx
    Push(c, c.eax);  // 0058465A push eax
    CallAt(c, R32(0x9224FCu), 0x00584661);  // 0058465B call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 00584661 add esp, 0x08
    Push(c, 0x806114u);  // 00584664 push 0x806114
    c.ecx = c.esp + 0x14u;  // 00584669 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00584672);  // 0058466D call 0x0011EB50
    c.esi = R32(0x921E54u);  // 00584672 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00584678 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 0058467E add esi, 0xDE8
    c.edi = 0x3u;  // 00584684 mov edi, 0x03
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x44u, 0xDu);  // 0058468B mov dword ptr [esp+0x44], 0x0D
    if (ua <= ub) {  // 00584693 jnbe 0x0058469F
        Push(c, c.ebp);  // 00584695 push ebp
        Push(c, 0x4u);  // 00584696 push 0x04
        c.ecx = c.esi;  // 00584698 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0058469F);  // 0058469A call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0058469F mov esi, [esi]
    Push(c, c.ecx);  // 005846A1 push ecx
    c.edx = c.esp + 0x14u;  // 005846A2 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 005846A6 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005846A8 mov [esp+0x18], esp
    Push(c, c.edx);  // 005846AC push edx
    c.esi = c.esi + 0xCu;  // 005846AD add esi, 0x0C
    CallAt(c, 0x0011D5E0, 0x005846B5);  // 005846B0 call 0x0011D5E0
    c.eax = R32(c.esi);  // 005846B5 mov eax, [esi]
    Push(c, c.eax);  // 005846B7 push eax
    CallAt(c, R32(0x922B54u), 0x005846BE);  // 005846B8 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 005846BE add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005846C1 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 005846C5 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005846D2);  // 005846CD call 0x0011D640
    c.esi = R32(0x921E54u);  // 005846D2 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 005846D8 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 005846DE add esi, 0xDE8
    if (c.eax <= c.edi) {  // 005846E6 jnbe 0x005846F2
        Push(c, c.ebp);  // 005846E8 push ebp
        Push(c, 0x4u);  // 005846E9 push 0x04
        c.ecx = c.esi;  // 005846EB mov ecx, esi
        CallAt(c, 0x00015A90, 0x005846F2);  // 005846ED call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005846F2 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 005846F4 add eax, 0x0C
    c.eax = R32(c.eax);  // 005846F7 mov eax, [eax]
    Push(c, c.eax);  // 005846F9 push eax
    CallAt(c, 0x0011DB20, 0x005846FF);  // 005846FA call 0x0011DB20
    c.esi = c.eax;  // 005846FF mov esi, eax
    c.esp = c.esp + 0x4u;  // 00584701 add esp, 0x04
    if (c.esi == 0) {  // 00584706 jnz 0x0058470D
        c.esi = 0x922E94u;  // 00584708 mov esi, 0x922E94
    }
    Push(c, 0x9EAB50E1u);  // 0058470D push 0x9EAB50E1
    c.ecx = c.esi;  // 00584712 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00584719);  // 00584714 call 0x0011DB70
    if (c.eax == 0) {  // 0058471B jnz 0x0058472F
        c.eax = R32(0x922EC0u);  // 0058471D mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00584722 push eax
        Push(c, 0x9EAB50E1u);  // 00584723 push 0x9EAB50E1
        c.ecx = c.esi;  // 00584728 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0058472F);  // 0058472A call 0x0011EA10
    }
    W32(c.eax, c.edi);  // 0058472F mov [eax], edi
    c.esi = R32(0x921E54u);  // 00584731 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00584737 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 0058473D add esi, 0xDE8
    if (c.eax <= c.edi) {  // 00584745 jnbe 0x00584751
        Push(c, c.ebp);  // 00584747 push ebp
        Push(c, 0x4u);  // 00584748 push 0x04
        c.ecx = c.esi;  // 0058474A mov ecx, esi
        CallAt(c, 0x00015A90, 0x00584751);  // 0058474C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00584751 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 00584753 add eax, 0x0C
    c.eax = R32(c.eax);  // 00584756 mov eax, [eax]
    Push(c, c.eax);  // 00584758 push eax
    CallAt(c, 0x0011DB20, 0x0058475E);  // 00584759 call 0x0011DB20
    c.esi = c.eax;  // 0058475E mov esi, eax
    c.esp = c.esp + 0x4u;  // 00584760 add esp, 0x04
    if (c.esi == 0) {  // 00584765 jnz 0x0058476C
        c.esi = 0x922E94u;  // 00584767 mov esi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 0058476C push 0xC51BB6D1
    c.ecx = c.esi;  // 00584771 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00584778);  // 00584773 call 0x0011DB70
    if (c.eax == 0) {  // 0058477A jnz 0x0058478E
        c.eax = R32(0x922EC0u);  // 0058477C mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00584781 push eax
        Push(c, 0xC51BB6D1u);  // 00584782 push 0xC51BB6D1
        c.ecx = c.esi;  // 00584787 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0058478E);  // 00584789 call 0x0011EA10
    }
    Push(c, 0x8060FCu);  // 0058478E push 0x8060FC
    c.ecx = c.esp + 0x14u;  // 00584793 lea ecx, [esp+0x14]
    W32(c.eax, 0x4u);  // 00584797 mov dword ptr [eax], 0x04
    CallAt(c, 0x0011EB50, 0x005847A2);  // 0058479D call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005847A2 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 005847A8 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 005847AE add esi, 0xDE8
    ua = c.eax;
    W32(c.esp + 0x44u, 0xEu);  // 005847B6 mov dword ptr [esp+0x44], 0x0E
    if (int32_t(ua) == 0) {  // 005847BE jnbe 0x005847CB
        Push(c, 0x4u);  // 005847C0 push 0x04
        Push(c, 0x1u);  // 005847C2 push 0x01
        c.ecx = c.esi;  // 005847C4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005847CB);  // 005847C6 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005847CB mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005847CD movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esi);  // 005847D5 mov eax, [esi]
    c.ecx = c.esp + 0x10u;  // 005847D7 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005847DB push ecx
    c.edx = c.esp + 0x28u;  // 005847DC lea edx, [esp+0x28]
    Push(c, c.edx);  // 005847E0 push edx
    Push(c, c.eax);  // 005847E1 push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005847E2 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005847E8 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005847EE movss [esp+0x38], xmm0
    CallAt(c, R32(0x92261Cu), 0x005847FA);  // 005847F4 call [0x0092261C]
    c.ecx = R32(c.esp + 0x34u);  // 005847FA mov ecx, [esp+0x34]
    c.eax = R32(c.esp + 0x30u);  // 005847FE mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x38u);  // 00584802 mov edx, [esp+0x38]
    W32(c.esp + 0x28u, c.ecx);  // 00584806 mov [esp+0x28], ecx
    c.esp = c.esp + 0xCu;  // 0058480A add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0058480D lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 00584811 mov [esp+0x18], eax
    W32(c.esp + 0x20u, c.edx);  // 00584815 mov [esp+0x20], edx
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00584819 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00584826);  // 00584821 call 0x0011D640
    Push(c, 0x8060FCu);  // 00584826 push 0x8060FC
    c.ecx = c.esp + 0x14u;  // 0058482B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00584834);  // 0058482F call 0x0011EB50
    c.esi = R32(0x921E54u);  // 00584834 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 0058483A mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00584840 add esi, 0xDE8
    ua = c.eax;
    W32(c.esp + 0x44u, 0xFu);  // 00584848 mov dword ptr [esp+0x44], 0x0F
    if (int32_t(ua) == 0) {  // 00584850 jnbe 0x0058485D
        Push(c, 0x4u);  // 00584852 push 0x04
        Push(c, 0x1u);  // 00584854 push 0x01
        c.ecx = c.esi;  // 00584856 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0058485D);  // 00584858 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0058485D mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 0058485F movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esi);  // 00584867 mov eax, [esi]
    c.ecx = c.esp + 0x10u;  // 00584869 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0058486D push ecx
    c.edx = c.esp + 0x28u;  // 0058486E lea edx, [esp+0x28]
    Push(c, c.edx);  // 00584872 push edx
    Push(c, c.eax);  // 00584873 push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00584874 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0058487A movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00584880 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922620u), 0x0058488C);  // 00584886 call [0x00922620]
    c.esp = c.esp + 0xCu;  // 0058488C add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0058488F lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00584893 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005848A0);  // 0058489B call 0x0011D640
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 005848A0 movss xmm0, dword ptr [esp+0x18]
    c.eax = R32(0x921E54u);  // 005848A6 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xCD0u);  // 005848AB mov eax, [eax+0xCD0]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005848B1 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 005848B7 movss xmm0, dword ptr [esp+0x1C]
    c.ecx = R32(c.esp + 0x30u);  // 005848BD mov ecx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005848C1 movss [esp+0x34], xmm0
    c.edx = R32(c.esp + 0x34u);  // 005848C7 mov edx, [esp+0x34]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005848CB cvtsi2ss xmm0, eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005848CF movss [esp+0x38], xmm0
    c.eax = R32(c.esp + 0x38u);  // 005848D5 mov eax, [esp+0x38]
    W32(c.esp + 0x18u, c.ecx);  // 005848D9 mov [esp+0x18], ecx
    Push(c, 0x83AB98u);  // 005848DD push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 005848E2 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.edx);  // 005848E6 mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.eax);  // 005848EA mov [esp+0x24], eax
    CallAt(c, 0x0011EB50, 0x005848F3);  // 005848EE call 0x0011EB50
    Push(c, 0x0u);  // 005848F3 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 005848F5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005848F9 push ecx
    c.edx = c.esp + 0x18u;  // 005848FA lea edx, [esp+0x18]
    Push(c, c.edx);  // 005848FE push edx
    W32(c.esp + 0x50u, 0x10u);  // 005848FF mov dword ptr [esp+0x50], 0x10
    CallAt(c, R32(0x9222F0u), 0x0058490D);  // 00584907 call [0x009222F0]
    c.esi = R32(0x921E54u);  // 0058490D mov esi, [0x00921E54]
    c.esi = c.esi + 0xDE8u;  // 00584913 add esi, 0xDE8
    c.edi = c.eax;  // 00584919 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 0058491B mov eax, [esi+0x08]
    c.esp = c.esp + 0xCu;  // 0058491E add esp, 0x0C
    if (c.eax <= 0x4u) {  // 00584924 jnbe 0x00584931
        Push(c, 0x8u);  // 00584926 push 0x08
        Push(c, 0x5u);  // 00584928 push 0x05
        c.ecx = c.esi;  // 0058492A mov ecx, esi
        CallAt(c, 0x00015A90, 0x00584931);  // 0058492C call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00584931 mov esi, [esi]
    c.esi = c.esi + 0x10u;  // 00584933 add esi, 0x10
    c.ecx = c.esp + 0x10u;  // 00584936 lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 0058493A mov [esi], edi
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0058493C mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00584949);  // 00584944 call 0x0011D640
    c.esi = R32(0x921E54u);  // 00584949 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 0058494F mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00584955 add esi, 0xDE8
    if (c.eax <= 0x4u) {  // 0058495E jnbe 0x0058496B
        Push(c, 0x8u);  // 00584960 push 0x08
        Push(c, 0x5u);  // 00584962 push 0x05
        c.ecx = c.esi;  // 00584964 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0058496B);  // 00584966 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x24u);  // 0058496B mov edx, [esp+0x24]
    c.eax = R32(c.esi);  // 0058496F mov eax, [esi]
    c.esp = c.esp - 0xCu;  // 00584971 sub esp, 0x0C
    c.ecx = c.esp;  // 00584974 mov ecx, esp
    W32(c.ecx, c.edx);  // 00584976 mov [ecx], edx
    c.edx = R32(c.esp + 0x34u);  // 00584978 mov edx, [esp+0x34]
    c.eax = c.eax + 0x10u;  // 0058497C add eax, 0x10
    c.eax = R32(c.eax);  // 0058497F mov eax, [eax]
    W32(c.ecx + 0x4u, c.edx);  // 00584981 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x38u);  // 00584984 mov edx, [esp+0x38]
    Push(c, c.eax);  // 00584988 push eax
    W32(c.ecx + 0x8u, c.edx);  // 00584989 mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x00584992);  // 0058498C call [0x00922BA4]
    c.esi = R32(0x921E54u);  // 00584992 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x854u);  // 00584998 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 0058499E add esi, 0x84C
    c.esp = c.esp + 0x10u;  // 005849A4 add esp, 0x10
    if (c.eax <= 0x1u) {  // 005849AA jnbe 0x005849B7
        Push(c, 0x5u);  // 005849AC push 0x05
        Push(c, 0x2u);  // 005849AE push 0x02
        c.ecx = c.esi;  // 005849B0 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x005849B7);  // 005849B2 call 0x0045C2E0
    }
    c.edi = R32(0x921E54u);  // 005849B7 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005849BD mov esi, [esi]
    c.eax = R32(c.edi + 0xDF0u);  // 005849BF mov eax, [edi+0xDF0]
    c.edi = c.edi + 0xDE8u;  // 005849C5 add edi, 0xDE8
    c.esi = c.esi + 0x4u;  // 005849CB add esi, 0x04
    if (c.eax <= 0x4u) {  // 005849D1 jnbe 0x005849DE
        Push(c, 0x8u);  // 005849D3 push 0x08
        Push(c, 0x5u);  // 005849D5 push 0x05
        c.ecx = c.edi;  // 005849D7 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005849DE);  // 005849D9 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005849DE mov eax, [edi]
    c.eax = c.eax + 0x10u;  // 005849E0 add eax, 0x10
    c.eax = R32(c.eax);  // 005849E3 mov eax, [eax]
    Push(c, 0x0u);  // 005849E5 push 0x00
    Push(c, c.esi);  // 005849E7 push esi
    Push(c, c.eax);  // 005849E8 push eax
    CallAt(c, R32(0x922548u), 0x005849EF);  // 005849E9 call [0x00922548]
    c.esi = R32(0x921E54u);  // 005849EF mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 005849F5 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 005849FB add esi, 0xDE8
    c.esp = c.esp + 0xCu;  // 00584A01 add esp, 0x0C
    if (int32_t(c.eax) == 0) {  // 00584A06 jnbe 0x00584A13
        Push(c, 0x4u);  // 00584A08 push 0x04
        Push(c, 0x1u);  // 00584A0A push 0x01
        c.ecx = c.esi;  // 00584A0C mov ecx, esi
        CallAt(c, 0x00015A90, 0x00584A13);  // 00584A0E call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 00584A13 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xDF0u);  // 00584A19 mov eax, [edi+0xDF0]
    c.esi = R32(c.esi);  // 00584A1F mov esi, [esi]
    c.edi = c.edi + 0xDE8u;  // 00584A21 add edi, 0xDE8
    if (c.eax <= 0x4u) {  // 00584A2A jnbe 0x00584A37
        Push(c, 0x8u);  // 00584A2C push 0x08
        Push(c, 0x5u);  // 00584A2E push 0x05
        c.ecx = c.edi;  // 00584A30 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00584A37);  // 00584A32 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00584A37 mov eax, [edi]
    c.ecx = R32(c.esi);  // 00584A39 mov ecx, [esi]
    c.eax = c.eax + 0x10u;  // 00584A3B add eax, 0x10
    c.eax = R32(c.eax);  // 00584A3E mov eax, [eax]
    Push(c, c.ecx);  // 00584A40 push ecx
    Push(c, c.eax);  // 00584A41 push eax
    CallAt(c, R32(0x9224FCu), 0x00584A48);  // 00584A42 call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 00584A48 add esp, 0x08
    Push(c, 0x8060F0u);  // 00584A4B push 0x8060F0
    c.ecx = c.esp + 0x14u;  // 00584A50 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00584A59);  // 00584A54 call 0x0011EB50
    c.esi = R32(0x921E54u);  // 00584A59 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00584A5F mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00584A65 add esi, 0xDE8
    ua = c.eax; ub = 0x4u;
    W32(c.esp + 0x44u, 0x11u);  // 00584A6E mov dword ptr [esp+0x44], 0x11
    if (ua <= ub) {  // 00584A76 jnbe 0x00584A83
        Push(c, 0x8u);  // 00584A78 push 0x08
        Push(c, 0x5u);  // 00584A7A push 0x05
        c.ecx = c.esi;  // 00584A7C mov ecx, esi
        CallAt(c, 0x00015A90, 0x00584A83);  // 00584A7E call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00584A83 mov esi, [esi]
    Push(c, c.ecx);  // 00584A85 push ecx
    c.edx = c.esp + 0x14u;  // 00584A86 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00584A8A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00584A8C mov [esp+0x18], esp
    Push(c, c.edx);  // 00584A90 push edx
    c.esi = c.esi + 0x10u;  // 00584A91 add esi, 0x10
    CallAt(c, 0x0011D5E0, 0x00584A99);  // 00584A94 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00584A99 mov eax, [esi]
    Push(c, c.eax);  // 00584A9B push eax
    CallAt(c, R32(0x922B54u), 0x00584AA2);  // 00584A9C call [0x00922B54]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00584AA2 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00584AA5 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00584AA8 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 00584AAC mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x00584AB5);  // 00584AB0 call 0x0011D640
    c.esi = R32(0x921E54u);  // 00584AB5 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00584ABB mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00584AC1 add esi, 0xDE8
    if (c.eax <= 0x4u) {  // 00584ACA jnbe 0x00584AD7
        Push(c, 0x8u);  // 00584ACC push 0x08
        Push(c, 0x5u);  // 00584ACE push 0x05
        c.ecx = c.esi;  // 00584AD0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00584AD7);  // 00584AD2 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00584AD7 mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 00584AD9 add eax, 0x10
    c.eax = R32(c.eax);  // 00584ADC mov eax, [eax]
    Push(c, c.eax);  // 00584ADE push eax
    CallAt(c, 0x0011DB20, 0x00584AE4);  // 00584ADF call 0x0011DB20
    c.esi = c.eax;  // 00584AE4 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00584AE6 add esp, 0x04
    if (c.esi == 0) {  // 00584AEB jnz 0x00584AF2
        c.esi = 0x922E94u;  // 00584AED mov esi, 0x922E94
    }
    Push(c, 0x9EAB50E1u);  // 00584AF2 push 0x9EAB50E1
    c.ecx = c.esi;  // 00584AF7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00584AFE);  // 00584AF9 call 0x0011DB70
    if (c.eax == 0) {  // 00584B00 jnz 0x00584B14
        c.eax = R32(0x922EC0u);  // 00584B02 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00584B07 push eax
        Push(c, 0x9EAB50E1u);  // 00584B08 push 0x9EAB50E1
        c.ecx = c.esi;  // 00584B0D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00584B14);  // 00584B0F call 0x0011EA10
    }
    W32(c.eax, 0x1u);  // 00584B14 mov dword ptr [eax], 0x01
    c.esi = R32(0x921E54u);  // 00584B1A mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00584B20 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00584B26 add esi, 0xDE8
    if (c.eax <= 0x4u) {  // 00584B2F jnbe 0x00584B3C
        Push(c, 0x8u);  // 00584B31 push 0x08
        Push(c, 0x5u);  // 00584B33 push 0x05
        c.ecx = c.esi;  // 00584B35 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00584B3C);  // 00584B37 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00584B3C mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 00584B3E add eax, 0x10
    c.eax = R32(c.eax);  // 00584B41 mov eax, [eax]
    Push(c, c.eax);  // 00584B43 push eax
    CallAt(c, 0x0011DB20, 0x00584B49);  // 00584B44 call 0x0011DB20
    c.esi = c.eax;  // 00584B49 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00584B4B add esp, 0x04
    if (c.esi == 0) {  // 00584B50 jnz 0x00584B57
        c.esi = 0x922E94u;  // 00584B52 mov esi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 00584B57 push 0xC51BB6D1
    c.ecx = c.esi;  // 00584B5C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00584B63);  // 00584B5E call 0x0011DB70
    if (c.eax == 0) {  // 00584B65 jnz 0x00584B79
        c.eax = R32(0x922EC0u);  // 00584B67 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00584B6C push eax
        Push(c, 0xC51BB6D1u);  // 00584B6D push 0xC51BB6D1
        c.ecx = c.esi;  // 00584B72 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00584B79);  // 00584B74 call 0x0011EA10
    }
    Push(c, 0x8060DCu);  // 00584B79 push 0x8060DC
    c.ecx = c.esp + 0x14u;  // 00584B7E lea ecx, [esp+0x14]
    W32(c.eax, 0x2u);  // 00584B82 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x00584B8D);  // 00584B88 call 0x0011EB50
    c.esi = R32(0x921E54u);  // 00584B8D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00584B93 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00584B99 add esi, 0xDE8
    ua = c.eax;
    W32(c.esp + 0x44u, 0x12u);  // 00584BA1 mov dword ptr [esp+0x44], 0x12
    if (int32_t(ua) == 0) {  // 00584BA9 jnbe 0x00584BB6
        Push(c, 0x4u);  // 00584BAB push 0x04
        Push(c, 0x1u);  // 00584BAD push 0x01
        c.ecx = c.esi;  // 00584BAF mov ecx, esi
        CallAt(c, 0x00015A90, 0x00584BB6);  // 00584BB1 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00584BB6 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 00584BB8 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esi);  // 00584BC0 mov eax, [esi]
    c.ecx = c.esp + 0x10u;  // 00584BC2 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00584BC6 push ecx
    c.edx = c.esp + 0x28u;  // 00584BC7 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00584BCB push edx
    Push(c, c.eax);  // 00584BCC push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00584BCD movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00584BD3 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00584BD9 movss [esp+0x38], xmm0
    CallAt(c, R32(0x92261Cu), 0x00584BE5);  // 00584BDF call [0x0092261C]
    c.ecx = R32(c.esp + 0x34u);  // 00584BE5 mov ecx, [esp+0x34]
    c.eax = R32(c.esp + 0x30u);  // 00584BE9 mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x38u);  // 00584BED mov edx, [esp+0x38]
    W32(c.esp + 0x28u, c.ecx);  // 00584BF1 mov [esp+0x28], ecx
    c.esp = c.esp + 0xCu;  // 00584BF5 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00584BF8 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 00584BFC mov [esp+0x18], eax
    W32(c.esp + 0x20u, c.edx);  // 00584C00 mov [esp+0x20], edx
    W32(c.esp + 0x44u, c.edi);  // 00584C04 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x00584C0D);  // 00584C08 call 0x0011D640
    Push(c, 0x8060DCu);  // 00584C0D push 0x8060DC
    c.ecx = c.esp + 0x14u;  // 00584C12 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00584C1B);  // 00584C16 call 0x0011EB50
    c.esi = R32(0x921E54u);  // 00584C1B mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00584C21 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00584C27 add esi, 0xDE8
    ua = c.eax;
    W32(c.esp + 0x44u, 0x13u);  // 00584C2F mov dword ptr [esp+0x44], 0x13
    if (int32_t(ua) == 0) {  // 00584C37 jnbe 0x00584C44
        Push(c, 0x4u);  // 00584C39 push 0x04
        Push(c, 0x1u);  // 00584C3B push 0x01
        c.ecx = c.esi;  // 00584C3D mov ecx, esi
        CallAt(c, 0x00015A90, 0x00584C44);  // 00584C3F call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00584C44 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 00584C46 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esi);  // 00584C4E mov eax, [esi]
    c.ecx = c.esp + 0x10u;  // 00584C50 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00584C54 push ecx
    c.edx = c.esp + 0x28u;  // 00584C55 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00584C59 push edx
    Push(c, c.eax);  // 00584C5A push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00584C5B movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00584C61 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00584C67 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922620u), 0x00584C73);  // 00584C6D call [0x00922620]
    c.esp = c.esp + 0xCu;  // 00584C73 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00584C76 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00584C7A mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00584C87);  // 00584C82 call 0x0011D640
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00584C87 movss xmm0, dword ptr [esp+0x18]
    c.eax = R32(0x921E54u);  // 00584C8D mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xCD0u);  // 00584C92 mov eax, [eax+0xCD0]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00584C98 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00584C9E movss xmm0, dword ptr [esp+0x1C]
    c.ecx = R32(c.esp + 0x30u);  // 00584CA4 mov ecx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00584CA8 movss [esp+0x34], xmm0
    c.edx = R32(c.esp + 0x34u);  // 00584CAE mov edx, [esp+0x34]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00584CB2 cvtsi2ss xmm0, eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00584CB6 movss [esp+0x38], xmm0
    c.eax = R32(c.esp + 0x38u);  // 00584CBC mov eax, [esp+0x38]
    W32(c.esp + 0x18u, c.ecx);  // 00584CC0 mov [esp+0x18], ecx
    Push(c, 0x83AB88u);  // 00584CC4 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00584CC9 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.edx);  // 00584CCD mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.eax);  // 00584CD1 mov [esp+0x24], eax
    CallAt(c, 0x0011EB50, 0x00584CDA);  // 00584CD5 call 0x0011EB50
    Push(c, 0x0u);  // 00584CDA push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00584CDC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00584CE0 push ecx
    c.edx = c.esp + 0x18u;  // 00584CE1 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00584CE5 push edx
    W32(c.esp + 0x50u, 0x14u);  // 00584CE6 mov dword ptr [esp+0x50], 0x14
    CallAt(c, R32(0x9222F0u), 0x00584CF4);  // 00584CEE call [0x009222F0]
    c.esi = R32(0x921E54u);  // 00584CF4 mov esi, [0x00921E54]
    c.esi = c.esi + 0xDE8u;  // 00584CFA add esi, 0xDE8
    c.edi = c.eax;  // 00584D00 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 00584D02 mov eax, [esi+0x08]
    c.esp = c.esp + 0xCu;  // 00584D05 add esp, 0x0C
    if (c.eax <= 0x5u) {  // 00584D0B jnbe 0x00584D18
        Push(c, 0x9u);  // 00584D0D push 0x09
        Push(c, 0x6u);  // 00584D0F push 0x06
        c.ecx = c.esi;  // 00584D11 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00584D18);  // 00584D13 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00584D18 mov esi, [esi]
    c.esi = c.esi + 0x14u;  // 00584D1A add esi, 0x14
    c.ecx = c.esp + 0x10u;  // 00584D1D lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 00584D21 mov [esi], edi
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00584D23 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00584D30);  // 00584D2B call 0x0011D640
    c.esi = R32(0x921E54u);  // 00584D30 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00584D36 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00584D3C add esi, 0xDE8
    if (c.eax <= 0x5u) {  // 00584D45 jnbe 0x00584D52
        Push(c, 0x9u);  // 00584D47 push 0x09
        Push(c, 0x6u);  // 00584D49 push 0x06
        c.ecx = c.esi;  // 00584D4B mov ecx, esi
        CallAt(c, 0x00015A90, 0x00584D52);  // 00584D4D call 0x00015A90
    }
    c.edx = R32(c.esp + 0x24u);  // 00584D52 mov edx, [esp+0x24]
    c.eax = R32(c.esi);  // 00584D56 mov eax, [esi]
    c.esp = c.esp - 0xCu;  // 00584D58 sub esp, 0x0C
    c.ecx = c.esp;  // 00584D5B mov ecx, esp
    W32(c.ecx, c.edx);  // 00584D5D mov [ecx], edx
    c.edx = R32(c.esp + 0x34u);  // 00584D5F mov edx, [esp+0x34]
    c.eax = c.eax + 0x14u;  // 00584D63 add eax, 0x14
    c.eax = R32(c.eax);  // 00584D66 mov eax, [eax]
    W32(c.ecx + 0x4u, c.edx);  // 00584D68 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x38u);  // 00584D6B mov edx, [esp+0x38]
    Push(c, c.eax);  // 00584D6F push eax
    W32(c.ecx + 0x8u, c.edx);  // 00584D70 mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x00584D79);  // 00584D73 call [0x00922BA4]
    c.esi = R32(0x921E54u);  // 00584D79 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00584D7F mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00584D85 add esi, 0xDE8
    c.esp = c.esp + 0x10u;  // 00584D8B add esp, 0x10
    if (int32_t(c.eax) == 0) {  // 00584D90 jnbe 0x00584D9D
        Push(c, 0x4u);  // 00584D92 push 0x04
        Push(c, 0x1u);  // 00584D94 push 0x01
        c.ecx = c.esi;  // 00584D96 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00584D9D);  // 00584D98 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 00584D9D mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xDF0u);  // 00584DA3 mov eax, [edi+0xDF0]
    c.esi = R32(c.esi);  // 00584DA9 mov esi, [esi]
    c.edi = c.edi + 0xDE8u;  // 00584DAB add edi, 0xDE8
    if (c.eax <= 0x5u) {  // 00584DB4 jnbe 0x00584DC1
        Push(c, 0x9u);  // 00584DB6 push 0x09
        Push(c, 0x6u);  // 00584DB8 push 0x06
        c.ecx = c.edi;  // 00584DBA mov ecx, edi
        CallAt(c, 0x00015A90, 0x00584DC1);  // 00584DBC call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00584DC1 mov eax, [edi]
    c.ecx = R32(c.esi);  // 00584DC3 mov ecx, [esi]
    c.eax = c.eax + 0x14u;  // 00584DC5 add eax, 0x14
    c.eax = R32(c.eax);  // 00584DC8 mov eax, [eax]
    Push(c, c.ecx);  // 00584DCA push ecx
    Push(c, c.eax);  // 00584DCB push eax
    CallAt(c, R32(0x9224FCu), 0x00584DD2);  // 00584DCC call [0x009224FC]
    c.esi = R32(0x921E54u);  // 00584DD2 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00584DD8 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00584DDE add esi, 0xDE8
    c.edi = 0x5u;  // 00584DE4 mov edi, 0x05
    c.esp = c.esp + 0x8u;  // 00584DE9 add esp, 0x08
    if (c.eax <= c.edi) {  // 00584DEE jnbe 0x00584DFB
        Push(c, 0x9u);  // 00584DF0 push 0x09
        Push(c, 0x6u);  // 00584DF2 push 0x06
        c.ecx = c.esi;  // 00584DF4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00584DFB);  // 00584DF6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00584DFB mov eax, [esi]
    c.esi = R32(c.eax + 0x14u);  // 00584DFD mov esi, [eax+0x14]
    c.eax = c.eax + 0x14u;  // 00584E00 add eax, 0x14
    Push(c, 0xCu);  // 00584E03 push 0x0C
    CallAt(c, R32(0x922928u), 0x00584E0B);  // 00584E05 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00584E0B add esp, 0x04
    if (c.eax != 0) {  // 00584E10 jz 0x00584E20
        W32(c.eax, 0x7F5BA0u);  // 00584E12 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 00584E18 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 00584E1B mov [eax+0x08], esi
        goto loc_00584E22;  // 00584E1E jmp 0x00584E22
    }
    c.eax = 0u;  // 00584E20 xor eax, eax
loc_00584E22:
    Push(c, 0x0u);  // 00584E22 push 0x00
    Push(c, c.eax);  // 00584E24 push eax
    Push(c, c.esi);  // 00584E25 push esi
    Push(c, 0x0u);  // 00584E26 push 0x00
    Push(c, 0x0u);  // 00584E28 push 0x00
    Push(c, 0x0u);  // 00584E2A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00584E32);  // 00584E2C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00584E32 add esp, 0x18
    Push(c, 0x8060D0u);  // 00584E35 push 0x8060D0
    c.ecx = c.esp + 0x14u;  // 00584E3A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00584E43);  // 00584E3E call 0x0011EB50
    c.esi = R32(0x921E54u);  // 00584E43 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00584E49 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00584E4F add esi, 0xDE8
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x44u, 0x15u);  // 00584E57 mov dword ptr [esp+0x44], 0x15
    if (ua <= ub) {  // 00584E5F jnbe 0x00584E6C
        Push(c, 0x9u);  // 00584E61 push 0x09
        Push(c, 0x6u);  // 00584E63 push 0x06
        c.ecx = c.esi;  // 00584E65 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00584E6C);  // 00584E67 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00584E6C mov esi, [esi]
    Push(c, c.ecx);  // 00584E6E push ecx
    c.edx = c.esp + 0x14u;  // 00584E6F lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00584E73 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00584E75 mov [esp+0x18], esp
    Push(c, c.edx);  // 00584E79 push edx
    c.esi = c.esi + 0x14u;  // 00584E7A add esi, 0x14
    CallAt(c, 0x0011D5E0, 0x00584E82);  // 00584E7D call 0x0011D5E0
    c.eax = R32(c.esi);  // 00584E82 mov eax, [esi]
    Push(c, c.eax);  // 00584E84 push eax
    CallAt(c, R32(0x922B54u), 0x00584E8B);  // 00584E85 call [0x00922B54]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00584E8B or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00584E8E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00584E91 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebx);  // 00584E95 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x00584E9E);  // 00584E99 call 0x0011D640
    c.esi = R32(0x921E54u);  // 00584E9E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00584EA4 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00584EAA add esi, 0xDE8
    if (c.eax <= c.edi) {  // 00584EB2 jnbe 0x00584EBF
        Push(c, 0x9u);  // 00584EB4 push 0x09
        Push(c, 0x6u);  // 00584EB6 push 0x06
        c.ecx = c.esi;  // 00584EB8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00584EBF);  // 00584EBA call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00584EBF mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 00584EC1 add eax, 0x14
    c.eax = R32(c.eax);  // 00584EC4 mov eax, [eax]
    Push(c, c.eax);  // 00584EC6 push eax
    CallAt(c, 0x0011DB20, 0x00584ECC);  // 00584EC7 call 0x0011DB20
    c.esi = c.eax;  // 00584ECC mov esi, eax
    c.esp = c.esp + 0x4u;  // 00584ECE add esp, 0x04
    if (c.esi == 0) {  // 00584ED3 jnz 0x00584EDA
        c.esi = 0x922E94u;  // 00584ED5 mov esi, 0x922E94
    }
    Push(c, 0x9EAB50E1u);  // 00584EDA push 0x9EAB50E1
    c.ecx = c.esi;  // 00584EDF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00584EE6);  // 00584EE1 call 0x0011DB70
    if (c.eax == 0) {  // 00584EE8 jnz 0x00584EFC
        c.eax = R32(0x922EC0u);  // 00584EEA mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00584EEF push eax
        Push(c, 0x9EAB50E1u);  // 00584EF0 push 0x9EAB50E1
        c.ecx = c.esi;  // 00584EF5 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00584EFC);  // 00584EF7 call 0x0011EA10
    }
    W32(c.eax, 0x0u);  // 00584EFC mov dword ptr [eax], 0x00
    c.esi = R32(0x921E54u);  // 00584F02 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00584F08 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00584F0E add esi, 0xDE8
    if (c.eax <= c.edi) {  // 00584F16 jnbe 0x00584F23
        Push(c, 0x9u);  // 00584F18 push 0x09
        Push(c, 0x6u);  // 00584F1A push 0x06
        c.ecx = c.esi;  // 00584F1C mov ecx, esi
        CallAt(c, 0x00015A90, 0x00584F23);  // 00584F1E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00584F23 mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 00584F25 add eax, 0x14
    c.eax = R32(c.eax);  // 00584F28 mov eax, [eax]
    Push(c, c.eax);  // 00584F2A push eax
    CallAt(c, 0x0011DB20, 0x00584F30);  // 00584F2B call 0x0011DB20
    c.esi = c.eax;  // 00584F30 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00584F32 add esp, 0x04
    if (c.esi == 0) {  // 00584F37 jnz 0x00584F3E
        c.esi = 0x922E94u;  // 00584F39 mov esi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 00584F3E push 0xC51BB6D1
    c.ecx = c.esi;  // 00584F43 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00584F4A);  // 00584F45 call 0x0011DB70
    if (c.eax == 0) {  // 00584F4C jnz 0x00584F60
        c.eax = R32(0x922EC0u);  // 00584F4E mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00584F53 push eax
        Push(c, 0xC51BB6D1u);  // 00584F54 push 0xC51BB6D1
        c.ecx = c.esi;  // 00584F59 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00584F60);  // 00584F5B call 0x0011EA10
    }
    Push(c, 0x8060B8u);  // 00584F60 push 0x8060B8
    c.ecx = c.esp + 0x14u;  // 00584F65 lea ecx, [esp+0x14]
    W32(c.eax, c.edi);  // 00584F69 mov [eax], edi
    CallAt(c, 0x0011EB50, 0x00584F70);  // 00584F6B call 0x0011EB50
    c.esi = R32(0x921E54u);  // 00584F70 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00584F76 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00584F7C add esi, 0xDE8
    ua = c.eax;
    W32(c.esp + 0x44u, 0x16u);  // 00584F84 mov dword ptr [esp+0x44], 0x16
    if (int32_t(ua) == 0) {  // 00584F8C jnbe 0x00584F99
        Push(c, 0x4u);  // 00584F8E push 0x04
        Push(c, 0x1u);  // 00584F90 push 0x01
        c.ecx = c.esi;  // 00584F92 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00584F99);  // 00584F94 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00584F99 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 00584F9B movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esi);  // 00584FA3 mov eax, [esi]
    c.ecx = c.esp + 0x10u;  // 00584FA5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00584FA9 push ecx
    c.edx = c.esp + 0x28u;  // 00584FAA lea edx, [esp+0x28]
    Push(c, c.edx);  // 00584FAE push edx
    Push(c, c.eax);  // 00584FAF push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00584FB0 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00584FB6 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00584FBC movss [esp+0x38], xmm0
    CallAt(c, R32(0x92261Cu), 0x00584FC8);  // 00584FC2 call [0x0092261C]
    c.ecx = R32(c.esp + 0x34u);  // 00584FC8 mov ecx, [esp+0x34]
    c.eax = R32(c.esp + 0x30u);  // 00584FCC mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x38u);  // 00584FD0 mov edx, [esp+0x38]
    W32(c.esp + 0x28u, c.ecx);  // 00584FD4 mov [esp+0x28], ecx
    c.esp = c.esp + 0xCu;  // 00584FD8 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00584FDB lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 00584FDF mov [esp+0x18], eax
    W32(c.esp + 0x20u, c.edx);  // 00584FE3 mov [esp+0x20], edx
    W32(c.esp + 0x44u, c.ebx);  // 00584FE7 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x00584FF0);  // 00584FEB call 0x0011D640
    Push(c, 0x8060B8u);  // 00584FF0 push 0x8060B8
    c.ecx = c.esp + 0x14u;  // 00584FF5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00584FFE);  // 00584FF9 call 0x0011EB50
    c.esi = R32(0x921E54u);  // 00584FFE mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00585004 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 0058500A add esi, 0xDE8
    ua = c.eax;
    W32(c.esp + 0x44u, 0x17u);  // 00585012 mov dword ptr [esp+0x44], 0x17
    if (int32_t(ua) == 0) {  // 0058501A jnbe 0x00585027
        Push(c, 0x4u);  // 0058501C push 0x04
        Push(c, 0x1u);  // 0058501E push 0x01
        c.ecx = c.esi;  // 00585020 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00585027);  // 00585022 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00585027 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 00585029 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esi);  // 00585031 mov eax, [esi]
    c.ecx = c.esp + 0x10u;  // 00585033 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00585037 push ecx
    c.edx = c.esp + 0x28u;  // 00585038 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0058503C push edx
    Push(c, c.eax);  // 0058503D push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0058503E movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00585044 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0058504A movss [esp+0x38], xmm0
    CallAt(c, R32(0x922620u), 0x00585056);  // 00585050 call [0x00922620]
    c.esp = c.esp + 0xCu;  // 00585056 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00585059 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0058505D mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0058506A);  // 00585065 call 0x0011D640
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0058506A movss xmm0, dword ptr [esp+0x18]
    c.eax = R32(0x921E54u);  // 00585070 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xCD0u);  // 00585075 mov eax, [eax+0xCD0]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0058507B movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00585081 movss xmm0, dword ptr [esp+0x1C]
    c.ecx = R32(c.esp + 0x30u);  // 00585087 mov ecx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0058508B movss [esp+0x34], xmm0
    c.edx = R32(c.esp + 0x34u);  // 00585091 mov edx, [esp+0x34]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00585095 cvtsi2ss xmm0, eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00585099 movss [esp+0x38], xmm0
    c.eax = R32(c.esp + 0x38u);  // 0058509F mov eax, [esp+0x38]
    W32(c.esp + 0x18u, c.ecx);  // 005850A3 mov [esp+0x18], ecx
    Push(c, 0x83AB98u);  // 005850A7 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 005850AC lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.edx);  // 005850B0 mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.eax);  // 005850B4 mov [esp+0x24], eax
    CallAt(c, 0x0011EB50, 0x005850BD);  // 005850B8 call 0x0011EB50
    Push(c, 0x0u);  // 005850BD push 0x00
    c.ecx = c.esp + 0x1Cu;  // 005850BF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005850C3 push ecx
    c.edx = c.esp + 0x18u;  // 005850C4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005850C8 push edx
    W32(c.esp + 0x50u, 0x18u);  // 005850C9 mov dword ptr [esp+0x50], 0x18
    CallAt(c, R32(0x9222F0u), 0x005850D7);  // 005850D1 call [0x009222F0]
    c.esi = R32(0x921E54u);  // 005850D7 mov esi, [0x00921E54]
    c.esi = c.esi + 0xDE8u;  // 005850DD add esi, 0xDE8
    c.edi = c.eax;  // 005850E3 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005850E5 mov eax, [esi+0x08]
    c.ebx = 0x6u;  // 005850E8 mov ebx, 0x06
    c.esp = c.esp + 0xCu;  // 005850ED add esp, 0x0C
    if (c.eax <= c.ebx) {  // 005850F2 jnbe 0x005850FE
        Push(c, 0xAu);  // 005850F4 push 0x0A
        Push(c, c.ebp);  // 005850F6 push ebp
        c.ecx = c.esi;  // 005850F7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005850FE);  // 005850F9 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005850FE mov esi, [esi]
    c.esi = c.esi + 0x18u;  // 00585100 add esi, 0x18
    c.ecx = c.esp + 0x10u;  // 00585103 lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 00585107 mov [esi], edi
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00585109 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00585116);  // 00585111 call 0x0011D640
    c.esi = R32(0x921E54u);  // 00585116 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 0058511C mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00585122 add esi, 0xDE8
    if (c.eax <= c.ebx) {  // 0058512A jnbe 0x00585136
        Push(c, 0xAu);  // 0058512C push 0x0A
        Push(c, c.ebp);  // 0058512E push ebp
        c.ecx = c.esi;  // 0058512F mov ecx, esi
        CallAt(c, 0x00015A90, 0x00585136);  // 00585131 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x24u);  // 00585136 mov edx, [esp+0x24]
    c.eax = R32(c.esi);  // 0058513A mov eax, [esi]
    c.esp = c.esp - 0xCu;  // 0058513C sub esp, 0x0C
    c.ecx = c.esp;  // 0058513F mov ecx, esp
    W32(c.ecx, c.edx);  // 00585141 mov [ecx], edx
    c.edx = R32(c.esp + 0x34u);  // 00585143 mov edx, [esp+0x34]
    c.eax = c.eax + 0x18u;  // 00585147 add eax, 0x18
    c.eax = R32(c.eax);  // 0058514A mov eax, [eax]
    W32(c.ecx + 0x4u, c.edx);  // 0058514C mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x38u);  // 0058514F mov edx, [esp+0x38]
    Push(c, c.eax);  // 00585153 push eax
    W32(c.ecx + 0x8u, c.edx);  // 00585154 mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x0058515D);  // 00585157 call [0x00922BA4]
    c.esi = R32(0x921E54u);  // 0058515D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x854u);  // 00585163 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 00585169 add esi, 0x84C
    c.esp = c.esp + 0x10u;  // 0058516F add esp, 0x10
    if (c.eax <= 0x2u) {  // 00585175 jnbe 0x00585181
        Push(c, c.ebx);  // 00585177 push ebx
        Push(c, 0x3u);  // 00585178 push 0x03
        c.ecx = c.esi;  // 0058517A mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00585181);  // 0058517C call 0x0045C2E0
    }
    c.edi = R32(0x921E54u);  // 00585181 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 00585187 mov esi, [esi]
    c.eax = R32(c.edi + 0xDF0u);  // 00585189 mov eax, [edi+0xDF0]
    c.edi = c.edi + 0xDE8u;  // 0058518F add edi, 0xDE8
    c.esi = c.esi + 0x8u;  // 00585195 add esi, 0x08
    if (c.eax <= c.ebx) {  // 0058519A jnbe 0x005851A6
        Push(c, 0xAu);  // 0058519C push 0x0A
        Push(c, c.ebp);  // 0058519E push ebp
        c.ecx = c.edi;  // 0058519F mov ecx, edi
        CallAt(c, 0x00015A90, 0x005851A6);  // 005851A1 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005851A6 mov eax, [edi]
    c.eax = c.eax + 0x18u;  // 005851A8 add eax, 0x18
    c.eax = R32(c.eax);  // 005851AB mov eax, [eax]
    Push(c, 0x0u);  // 005851AD push 0x00
    Push(c, c.esi);  // 005851AF push esi
    Push(c, c.eax);  // 005851B0 push eax
    CallAt(c, R32(0x922548u), 0x005851B7);  // 005851B1 call [0x00922548]
    c.esi = R32(0x921E54u);  // 005851B7 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 005851BD mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 005851C3 add esi, 0xDE8
    c.esp = c.esp + 0xCu;  // 005851C9 add esp, 0x0C
    if (int32_t(c.eax) == 0) {  // 005851CE jnbe 0x005851DB
        Push(c, 0x4u);  // 005851D0 push 0x04
        Push(c, 0x1u);  // 005851D2 push 0x01
        c.ecx = c.esi;  // 005851D4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005851DB);  // 005851D6 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005851DB mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xDF0u);  // 005851E1 mov eax, [edi+0xDF0]
    c.esi = R32(c.esi);  // 005851E7 mov esi, [esi]
    c.edi = c.edi + 0xDE8u;  // 005851E9 add edi, 0xDE8
    if (c.eax <= c.ebx) {  // 005851F1 jnbe 0x005851FD
        Push(c, 0xAu);  // 005851F3 push 0x0A
        Push(c, c.ebp);  // 005851F5 push ebp
        c.ecx = c.edi;  // 005851F6 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005851FD);  // 005851F8 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005851FD mov eax, [edi]
    c.ecx = R32(c.esi);  // 005851FF mov ecx, [esi]
    c.eax = c.eax + 0x18u;  // 00585201 add eax, 0x18
    c.eax = R32(c.eax);  // 00585204 mov eax, [eax]
    Push(c, c.ecx);  // 00585206 push ecx
    Push(c, c.eax);  // 00585207 push eax
    CallAt(c, R32(0x9224FCu), 0x0058520E);  // 00585208 call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 0058520E add esp, 0x08
    Push(c, 0x8060ACu);  // 00585211 push 0x8060AC
    c.ecx = c.esp + 0x14u;  // 00585216 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0058521F);  // 0058521A call 0x0011EB50
    c.esi = R32(0x921E54u);  // 0058521F mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00585225 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 0058522B add esi, 0xDE8
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x44u, 0x19u);  // 00585233 mov dword ptr [esp+0x44], 0x19
    if (ua <= ub) {  // 0058523B jnbe 0x00585247
        Push(c, 0xAu);  // 0058523D push 0x0A
        Push(c, c.ebp);  // 0058523F push ebp
        c.ecx = c.esi;  // 00585240 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00585247);  // 00585242 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00585247 mov esi, [esi]
    Push(c, c.ecx);  // 00585249 push ecx
    c.edx = c.esp + 0x14u;  // 0058524A lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0058524E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00585250 mov [esp+0x18], esp
    Push(c, c.edx);  // 00585254 push edx
    c.esi = c.esi + 0x18u;  // 00585255 add esi, 0x18
    CallAt(c, 0x0011D5E0, 0x0058525D);  // 00585258 call 0x0011D5E0
    c.eax = R32(c.esi);  // 0058525D mov eax, [esi]
    Push(c, c.eax);  // 0058525F push eax
    CallAt(c, R32(0x922B54u), 0x00585266);  // 00585260 call [0x00922B54]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00585266 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00585269 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0058526C lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 00585270 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x00585279);  // 00585274 call 0x0011D640
    c.esi = R32(0x921E54u);  // 00585279 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 0058527F mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00585285 add esi, 0xDE8
    if (c.eax <= c.ebx) {  // 0058528D jnbe 0x00585299
        Push(c, 0xAu);  // 0058528F push 0x0A
        Push(c, c.ebp);  // 00585291 push ebp
        c.ecx = c.esi;  // 00585292 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00585299);  // 00585294 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00585299 mov eax, [esi]
    c.eax = c.eax + 0x18u;  // 0058529B add eax, 0x18
    c.eax = R32(c.eax);  // 0058529E mov eax, [eax]
    Push(c, c.eax);  // 005852A0 push eax
    CallAt(c, 0x0011DB20, 0x005852A6);  // 005852A1 call 0x0011DB20
    c.esi = c.eax;  // 005852A6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005852A8 add esp, 0x04
    if (c.esi == 0) {  // 005852AD jnz 0x005852B4
        c.esi = 0x922E94u;  // 005852AF mov esi, 0x922E94
    }
    Push(c, 0x9EAB50E1u);  // 005852B4 push 0x9EAB50E1
    c.ecx = c.esi;  // 005852B9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005852C0);  // 005852BB call 0x0011DB70
    if (c.eax == 0) {  // 005852C2 jnz 0x005852D6
        c.eax = R32(0x922EC0u);  // 005852C4 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005852C9 push eax
        Push(c, 0x9EAB50E1u);  // 005852CA push 0x9EAB50E1
        c.ecx = c.esi;  // 005852CF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005852D6);  // 005852D1 call 0x0011EA10
    }
    W32(c.eax, 0x2u);  // 005852D6 mov dword ptr [eax], 0x02
    c.esi = R32(0x921E54u);  // 005852DC mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 005852E2 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 005852E8 add esi, 0xDE8
    if (c.eax <= c.ebx) {  // 005852F0 jnbe 0x005852FC
        Push(c, 0xAu);  // 005852F2 push 0x0A
        Push(c, c.ebp);  // 005852F4 push ebp
        c.ecx = c.esi;  // 005852F5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005852FC);  // 005852F7 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005852FC mov eax, [esi]
    c.eax = c.eax + 0x18u;  // 005852FE add eax, 0x18
    c.eax = R32(c.eax);  // 00585301 mov eax, [eax]
    Push(c, c.eax);  // 00585303 push eax
    CallAt(c, 0x0011DB20, 0x00585309);  // 00585304 call 0x0011DB20
    c.esi = c.eax;  // 00585309 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0058530B add esp, 0x04
    if (c.esi == 0) {  // 00585310 jnz 0x00585317
        c.esi = 0x922E94u;  // 00585312 mov esi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 00585317 push 0xC51BB6D1
    c.ecx = c.esi;  // 0058531C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00585323);  // 0058531E call 0x0011DB70
    if (c.eax == 0) {  // 00585325 jnz 0x00585339
        c.eax = R32(0x922EC0u);  // 00585327 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0058532C push eax
        Push(c, 0xC51BB6D1u);  // 0058532D push 0xC51BB6D1
        c.ecx = c.esi;  // 00585332 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00585339);  // 00585334 call 0x0011EA10
    }
    Push(c, 0x806090u);  // 00585339 push 0x806090
    c.ecx = c.esp + 0x14u;  // 0058533E lea ecx, [esp+0x14]
    W32(c.eax, 0x4u);  // 00585342 mov dword ptr [eax], 0x04
    CallAt(c, 0x0011EB50, 0x0058534D);  // 00585348 call 0x0011EB50
    c.esi = R32(0x921E54u);  // 0058534D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00585353 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00585359 add esi, 0xDE8
    ua = c.eax;
    W32(c.esp + 0x44u, 0x1Au);  // 00585361 mov dword ptr [esp+0x44], 0x1A
    if (int32_t(ua) == 0) {  // 00585369 jnbe 0x00585376
        Push(c, 0x4u);  // 0058536B push 0x04
        Push(c, 0x1u);  // 0058536D push 0x01
        c.ecx = c.esi;  // 0058536F mov ecx, esi
        CallAt(c, 0x00015A90, 0x00585376);  // 00585371 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00585376 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 00585378 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esi);  // 00585380 mov eax, [esi]
    c.ecx = c.esp + 0x10u;  // 00585382 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00585386 push ecx
    c.edx = c.esp + 0x28u;  // 00585387 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0058538B push edx
    Push(c, c.eax);  // 0058538C push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0058538D movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00585393 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00585399 movss [esp+0x38], xmm0
    CallAt(c, R32(0x92261Cu), 0x005853A5);  // 0058539F call [0x0092261C]
    c.ecx = R32(c.esp + 0x34u);  // 005853A5 mov ecx, [esp+0x34]
    c.eax = R32(c.esp + 0x30u);  // 005853A9 mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x38u);  // 005853AD mov edx, [esp+0x38]
    W32(c.esp + 0x28u, c.ecx);  // 005853B1 mov [esp+0x28], ecx
    c.esp = c.esp + 0xCu;  // 005853B5 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 005853B8 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 005853BC mov [esp+0x18], eax
    W32(c.esp + 0x20u, c.edx);  // 005853C0 mov [esp+0x20], edx
    W32(c.esp + 0x44u, c.edi);  // 005853C4 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x005853CD);  // 005853C8 call 0x0011D640
    Push(c, 0x806090u);  // 005853CD push 0x806090
    c.ecx = c.esp + 0x14u;  // 005853D2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005853DB);  // 005853D6 call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005853DB mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 005853E1 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 005853E7 add esi, 0xDE8
    ua = c.eax;
    W32(c.esp + 0x44u, 0x1Bu);  // 005853EF mov dword ptr [esp+0x44], 0x1B
    if (int32_t(ua) == 0) {  // 005853F7 jnbe 0x00585404
        Push(c, 0x4u);  // 005853F9 push 0x04
        Push(c, 0x1u);  // 005853FB push 0x01
        c.ecx = c.esi;  // 005853FD mov ecx, esi
        CallAt(c, 0x00015A90, 0x00585404);  // 005853FF call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00585404 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 00585406 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esi);  // 0058540E mov eax, [esi]
    c.ecx = c.esp + 0x10u;  // 00585410 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00585414 push ecx
    c.edx = c.esp + 0x28u;  // 00585415 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00585419 push edx
    Push(c, c.eax);  // 0058541A push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0058541B movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00585421 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00585427 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922620u), 0x00585433);  // 0058542D call [0x00922620]
    c.esp = c.esp + 0xCu;  // 00585433 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00585436 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0058543A mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00585447);  // 00585442 call 0x0011D640
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00585447 movss xmm0, dword ptr [esp+0x18]
    c.eax = R32(0x921E54u);  // 0058544D mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xCD0u);  // 00585452 mov eax, [eax+0xCD0]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00585458 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0058545E movss xmm0, dword ptr [esp+0x1C]
    c.ecx = R32(c.esp + 0x30u);  // 00585464 mov ecx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00585468 movss [esp+0x34], xmm0
    c.edx = R32(c.esp + 0x34u);  // 0058546E mov edx, [esp+0x34]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00585472 cvtsi2ss xmm0, eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00585476 movss [esp+0x38], xmm0
    c.eax = R32(c.esp + 0x38u);  // 0058547C mov eax, [esp+0x38]
    W32(c.esp + 0x18u, c.ecx);  // 00585480 mov [esp+0x18], ecx
    Push(c, 0x83AB98u);  // 00585484 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 00585489 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.edx);  // 0058548D mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.eax);  // 00585491 mov [esp+0x24], eax
    CallAt(c, 0x0011EB50, 0x0058549A);  // 00585495 call 0x0011EB50
    Push(c, 0x0u);  // 0058549A push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0058549C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005854A0 push ecx
    c.edx = c.esp + 0x18u;  // 005854A1 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005854A5 push edx
    W32(c.esp + 0x50u, 0x1Cu);  // 005854A6 mov dword ptr [esp+0x50], 0x1C
    CallAt(c, R32(0x9222F0u), 0x005854B4);  // 005854AE call [0x009222F0]
    c.esi = R32(0x921E54u);  // 005854B4 mov esi, [0x00921E54]
    c.esi = c.esi + 0xDE8u;  // 005854BA add esi, 0xDE8
    c.edi = c.eax;  // 005854C0 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005854C2 mov eax, [esi+0x08]
    c.esp = c.esp + 0xCu;  // 005854C5 add esp, 0x0C
    if (c.eax <= c.ebp) {  // 005854CA jnbe 0x005854D7
        Push(c, 0xBu);  // 005854CC push 0x0B
        Push(c, 0x8u);  // 005854CE push 0x08
        c.ecx = c.esi;  // 005854D0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005854D7);  // 005854D2 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005854D7 mov esi, [esi]
    c.esi = c.esi + 0x1Cu;  // 005854D9 add esi, 0x1C
    c.ecx = c.esp + 0x10u;  // 005854DC lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 005854E0 mov [esi], edi
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 005854E2 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005854EF);  // 005854EA call 0x0011D640
    c.esi = R32(0x921E54u);  // 005854EF mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 005854F5 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 005854FB add esi, 0xDE8
    if (c.eax <= c.ebp) {  // 00585503 jnbe 0x00585510
        Push(c, 0xBu);  // 00585505 push 0x0B
        Push(c, 0x8u);  // 00585507 push 0x08
        c.ecx = c.esi;  // 00585509 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00585510);  // 0058550B call 0x00015A90
    }
    c.edx = R32(c.esp + 0x24u);  // 00585510 mov edx, [esp+0x24]
    c.eax = R32(c.esi);  // 00585514 mov eax, [esi]
    c.esp = c.esp - 0xCu;  // 00585516 sub esp, 0x0C
    c.ecx = c.esp;  // 00585519 mov ecx, esp
    W32(c.ecx, c.edx);  // 0058551B mov [ecx], edx
    c.edx = R32(c.esp + 0x34u);  // 0058551D mov edx, [esp+0x34]
    c.eax = c.eax + 0x1Cu;  // 00585521 add eax, 0x1C
    c.eax = R32(c.eax);  // 00585524 mov eax, [eax]
    W32(c.ecx + 0x4u, c.edx);  // 00585526 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x38u);  // 00585529 mov edx, [esp+0x38]
    Push(c, c.eax);  // 0058552D push eax
    W32(c.ecx + 0x8u, c.edx);  // 0058552E mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x00585537);  // 00585531 call [0x00922BA4]
    c.esi = R32(0x921E54u);  // 00585537 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x854u);  // 0058553D mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 00585543 add esi, 0x84C
    c.esp = c.esp + 0x10u;  // 00585549 add esp, 0x10
    if (c.eax <= c.ebx) {  // 0058554E jnbe 0x0058555A
        Push(c, 0xAu);  // 00585550 push 0x0A
        Push(c, c.ebp);  // 00585552 push ebp
        c.ecx = c.esi;  // 00585553 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0058555A);  // 00585555 call 0x0045C2E0
    }
    c.edi = R32(0x921E54u);  // 0058555A mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 00585560 mov esi, [esi]
    c.eax = R32(c.edi + 0xDF0u);  // 00585562 mov eax, [edi+0xDF0]
    c.edi = c.edi + 0xDE8u;  // 00585568 add edi, 0xDE8
    c.esi = c.esi + 0x18u;  // 0058556E add esi, 0x18
    if (c.eax <= c.ebp) {  // 00585573 jnbe 0x00585580
        Push(c, 0xBu);  // 00585575 push 0x0B
        Push(c, 0x8u);  // 00585577 push 0x08
        c.ecx = c.edi;  // 00585579 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00585580);  // 0058557B call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00585580 mov eax, [edi]
    c.eax = c.eax + 0x1Cu;  // 00585582 add eax, 0x1C
    c.eax = R32(c.eax);  // 00585585 mov eax, [eax]
    Push(c, 0x0u);  // 00585587 push 0x00
    Push(c, c.esi);  // 00585589 push esi
    Push(c, c.eax);  // 0058558A push eax
    CallAt(c, R32(0x922548u), 0x00585591);  // 0058558B call [0x00922548]
    c.esi = R32(0x921E54u);  // 00585591 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00585597 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 0058559D add esi, 0xDE8
    c.esp = c.esp + 0xCu;  // 005855A3 add esp, 0x0C
    if (int32_t(c.eax) == 0) {  // 005855A8 jnbe 0x005855B5
        Push(c, 0x4u);  // 005855AA push 0x04
        Push(c, 0x1u);  // 005855AC push 0x01
        c.ecx = c.esi;  // 005855AE mov ecx, esi
        CallAt(c, 0x00015A90, 0x005855B5);  // 005855B0 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005855B5 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xDF0u);  // 005855BB mov eax, [edi+0xDF0]
    c.esi = R32(c.esi);  // 005855C1 mov esi, [esi]
    c.edi = c.edi + 0xDE8u;  // 005855C3 add edi, 0xDE8
    if (c.eax <= c.ebp) {  // 005855CB jnbe 0x005855D8
        Push(c, 0xBu);  // 005855CD push 0x0B
        Push(c, 0x8u);  // 005855CF push 0x08
        c.ecx = c.edi;  // 005855D1 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005855D8);  // 005855D3 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005855D8 mov eax, [edi]
    c.ecx = R32(c.esi);  // 005855DA mov ecx, [esi]
    c.eax = c.eax + 0x1Cu;  // 005855DC add eax, 0x1C
    c.eax = R32(c.eax);  // 005855DF mov eax, [eax]
    Push(c, c.ecx);  // 005855E1 push ecx
    Push(c, c.eax);  // 005855E2 push eax
    CallAt(c, R32(0x9224FCu), 0x005855E9);  // 005855E3 call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 005855E9 add esp, 0x08
    Push(c, 0x806084u);  // 005855EC push 0x806084
    c.ecx = c.esp + 0x14u;  // 005855F1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005855FA);  // 005855F5 call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005855FA mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00585600 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00585606 add esi, 0xDE8
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x44u, 0x1Du);  // 0058560E mov dword ptr [esp+0x44], 0x1D
    if (ua <= ub) {  // 00585616 jnbe 0x00585623
        Push(c, 0xBu);  // 00585618 push 0x0B
        Push(c, 0x8u);  // 0058561A push 0x08
        c.ecx = c.esi;  // 0058561C mov ecx, esi
        CallAt(c, 0x00015A90, 0x00585623);  // 0058561E call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00585623 mov esi, [esi]
    Push(c, c.ecx);  // 00585625 push ecx
    c.edx = c.esp + 0x14u;  // 00585626 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0058562A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0058562C mov [esp+0x18], esp
    Push(c, c.edx);  // 00585630 push edx
    c.esi = c.esi + 0x1Cu;  // 00585631 add esi, 0x1C
    CallAt(c, 0x0011D5E0, 0x00585639);  // 00585634 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00585639 mov eax, [esi]
    Push(c, c.eax);  // 0058563B push eax
    CallAt(c, R32(0x922B54u), 0x00585642);  // 0058563C call [0x00922B54]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00585642 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00585645 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00585648 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 0058564C mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x00585655);  // 00585650 call 0x0011D640
    c.esi = R32(0x921E54u);  // 00585655 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 0058565B mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00585661 add esi, 0xDE8
    if (c.eax <= c.ebp) {  // 00585669 jnbe 0x00585676
        Push(c, 0xBu);  // 0058566B push 0x0B
        Push(c, 0x8u);  // 0058566D push 0x08
        c.ecx = c.esi;  // 0058566F mov ecx, esi
        CallAt(c, 0x00015A90, 0x00585676);  // 00585671 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00585676 mov eax, [esi]
    c.eax = c.eax + 0x1Cu;  // 00585678 add eax, 0x1C
    c.eax = R32(c.eax);  // 0058567B mov eax, [eax]
    Push(c, c.eax);  // 0058567D push eax
    CallAt(c, 0x0011DB20, 0x00585683);  // 0058567E call 0x0011DB20
    c.esi = c.eax;  // 00585683 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00585685 add esp, 0x04
    if (c.esi == 0) {  // 0058568A jnz 0x00585691
        c.esi = 0x922E94u;  // 0058568C mov esi, 0x922E94
    }
    Push(c, 0x9EAB50E1u);  // 00585691 push 0x9EAB50E1
    c.ecx = c.esi;  // 00585696 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0058569D);  // 00585698 call 0x0011DB70
    if (c.eax == 0) {  // 0058569F jnz 0x005856B3
        c.eax = R32(0x922EC0u);  // 005856A1 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005856A6 push eax
        Push(c, 0x9EAB50E1u);  // 005856A7 push 0x9EAB50E1
        c.ecx = c.esi;  // 005856AC mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005856B3);  // 005856AE call 0x0011EA10
    }
    W32(c.eax, c.ebx);  // 005856B3 mov [eax], ebx
    c.esi = R32(0x921E54u);  // 005856B5 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 005856BB mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 005856C1 add esi, 0xDE8
    if (c.eax <= c.ebp) {  // 005856C9 jnbe 0x005856D6
        Push(c, 0xBu);  // 005856CB push 0x0B
        Push(c, 0x8u);  // 005856CD push 0x08
        c.ecx = c.esi;  // 005856CF mov ecx, esi
        CallAt(c, 0x00015A90, 0x005856D6);  // 005856D1 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005856D6 mov eax, [esi]
    c.eax = c.eax + 0x1Cu;  // 005856D8 add eax, 0x1C
    c.eax = R32(c.eax);  // 005856DB mov eax, [eax]
    Push(c, c.eax);  // 005856DD push eax
    CallAt(c, 0x0011DB20, 0x005856E3);  // 005856DE call 0x0011DB20
    c.esi = c.eax;  // 005856E3 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005856E5 add esp, 0x04
    if (c.esi == 0) {  // 005856EA jnz 0x005856F1
        c.esi = 0x922E94u;  // 005856EC mov esi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 005856F1 push 0xC51BB6D1
    c.ecx = c.esi;  // 005856F6 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005856FD);  // 005856F8 call 0x0011DB70
    if (c.eax == 0) {  // 005856FF jnz 0x00585713
        c.eax = R32(0x922EC0u);  // 00585701 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00585706 push eax
        Push(c, 0xC51BB6D1u);  // 00585707 push 0xC51BB6D1
        c.ecx = c.esi;  // 0058570C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00585713);  // 0058570E call 0x0011EA10
    }
    Push(c, 0x806068u);  // 00585713 push 0x806068
    c.ecx = c.esp + 0x14u;  // 00585718 lea ecx, [esp+0x14]
    W32(c.eax, 0x3u);  // 0058571C mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x00585727);  // 00585722 call 0x0011EB50
    c.esi = R32(0x921E54u);  // 00585727 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 0058572D mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00585733 add esi, 0xDE8
    ua = c.eax;
    W32(c.esp + 0x44u, 0x1Eu);  // 0058573B mov dword ptr [esp+0x44], 0x1E
    if (int32_t(ua) == 0) {  // 00585743 jnbe 0x00585750
        Push(c, 0x4u);  // 00585745 push 0x04
        Push(c, 0x1u);  // 00585747 push 0x01
        c.ecx = c.esi;  // 00585749 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00585750);  // 0058574B call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00585750 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 00585752 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esi);  // 0058575A mov eax, [esi]
    c.ecx = c.esp + 0x10u;  // 0058575C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00585760 push ecx
    c.edx = c.esp + 0x28u;  // 00585761 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00585765 push edx
    Push(c, c.eax);  // 00585766 push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00585767 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0058576D movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00585773 movss [esp+0x38], xmm0
    CallAt(c, R32(0x92261Cu), 0x0058577F);  // 00585779 call [0x0092261C]
    c.ecx = R32(c.esp + 0x34u);  // 0058577F mov ecx, [esp+0x34]
    c.eax = R32(c.esp + 0x30u);  // 00585783 mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x38u);  // 00585787 mov edx, [esp+0x38]
    W32(c.esp + 0x28u, c.ecx);  // 0058578B mov [esp+0x28], ecx
    c.esp = c.esp + 0xCu;  // 0058578F add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00585792 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 00585796 mov [esp+0x18], eax
    W32(c.esp + 0x20u, c.edx);  // 0058579A mov [esp+0x20], edx
    W32(c.esp + 0x44u, c.edi);  // 0058579E mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x005857A7);  // 005857A2 call 0x0011D640
    Push(c, 0x806068u);  // 005857A7 push 0x806068
    c.ecx = c.esp + 0x14u;  // 005857AC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005857B5);  // 005857B0 call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005857B5 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 005857BB mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 005857C1 add esi, 0xDE8
    ua = c.eax;
    W32(c.esp + 0x44u, 0x1Fu);  // 005857C9 mov dword ptr [esp+0x44], 0x1F
    if (int32_t(ua) == 0) {  // 005857D1 jnbe 0x005857DE
        Push(c, 0x4u);  // 005857D3 push 0x04
        Push(c, 0x1u);  // 005857D5 push 0x01
        c.ecx = c.esi;  // 005857D7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005857DE);  // 005857D9 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005857DE mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 005857E0 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esi);  // 005857E8 mov eax, [esi]
    c.ecx = c.esp + 0x10u;  // 005857EA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005857EE push ecx
    c.edx = c.esp + 0x28u;  // 005857EF lea edx, [esp+0x28]
    Push(c, c.edx);  // 005857F3 push edx
    Push(c, c.eax);  // 005857F4 push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005857F5 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005857FB movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00585801 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922620u), 0x0058580D);  // 00585807 call [0x00922620]
    c.esp = c.esp + 0xCu;  // 0058580D add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00585810 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00585814 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00585821);  // 0058581C call 0x0011D640
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00585821 movss xmm0, dword ptr [esp+0x18]
    c.eax = R32(0x921E54u);  // 00585827 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xCD0u);  // 0058582C mov eax, [eax+0xCD0]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00585832 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00585838 movss xmm0, dword ptr [esp+0x1C]
    c.ecx = R32(c.esp + 0x30u);  // 0058583E mov ecx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00585842 movss [esp+0x34], xmm0
    c.edx = R32(c.esp + 0x34u);  // 00585848 mov edx, [esp+0x34]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0058584C cvtsi2ss xmm0, eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00585850 movss [esp+0x38], xmm0
    c.eax = R32(c.esp + 0x38u);  // 00585856 mov eax, [esp+0x38]
    W32(c.esp + 0x18u, c.ecx);  // 0058585A mov [esp+0x18], ecx
    Push(c, 0x83AB98u);  // 0058585E push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 00585863 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.edx);  // 00585867 mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.eax);  // 0058586B mov [esp+0x24], eax
    CallAt(c, 0x0011EB50, 0x00585874);  // 0058586F call 0x0011EB50
    Push(c, 0x0u);  // 00585874 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00585876 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0058587A push ecx
    c.edx = c.esp + 0x18u;  // 0058587B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0058587F push edx
    W32(c.esp + 0x50u, 0x20u);  // 00585880 mov dword ptr [esp+0x50], 0x20
    CallAt(c, R32(0x9222F0u), 0x0058588E);  // 00585888 call [0x009222F0]
    c.esi = R32(0x921E54u);  // 0058588E mov esi, [0x00921E54]
    c.esi = c.esi + 0xDE8u;  // 00585894 add esi, 0xDE8
    c.edi = c.eax;  // 0058589A mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 0058589C mov eax, [esi+0x08]
    c.esp = c.esp + 0xCu;  // 0058589F add esp, 0x0C
    ua = c.eax; ub = 0x8u;
    c.ebp = 0x9u;  // 005858A5 mov ebp, 0x09
    if (ua <= ub) {  // 005858AA jnbe 0x005858B6
        Push(c, 0xCu);  // 005858AC push 0x0C
        Push(c, c.ebp);  // 005858AE push ebp
        c.ecx = c.esi;  // 005858AF mov ecx, esi
        CallAt(c, 0x00015A90, 0x005858B6);  // 005858B1 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005858B6 mov esi, [esi]
    c.esi = c.esi + 0x20u;  // 005858B8 add esi, 0x20
    c.ecx = c.esp + 0x10u;  // 005858BB lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 005858BF mov [esi], edi
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 005858C1 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005858CE);  // 005858C9 call 0x0011D640
    c.esi = R32(0x921E54u);  // 005858CE mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 005858D4 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 005858DA add esi, 0xDE8
    if (c.eax <= 0x8u) {  // 005858E3 jnbe 0x005858EF
        Push(c, 0xCu);  // 005858E5 push 0x0C
        Push(c, c.ebp);  // 005858E7 push ebp
        c.ecx = c.esi;  // 005858E8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005858EF);  // 005858EA call 0x00015A90
    }
    c.edx = R32(c.esp + 0x24u);  // 005858EF mov edx, [esp+0x24]
    c.eax = R32(c.esi);  // 005858F3 mov eax, [esi]
    c.esp = c.esp - 0xCu;  // 005858F5 sub esp, 0x0C
    c.ecx = c.esp;  // 005858F8 mov ecx, esp
    W32(c.ecx, c.edx);  // 005858FA mov [ecx], edx
    c.edx = R32(c.esp + 0x34u);  // 005858FC mov edx, [esp+0x34]
    c.eax = c.eax + 0x20u;  // 00585900 add eax, 0x20
    c.eax = R32(c.eax);  // 00585903 mov eax, [eax]
    W32(c.ecx + 0x4u, c.edx);  // 00585905 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x38u);  // 00585908 mov edx, [esp+0x38]
    Push(c, c.eax);  // 0058590C push eax
    W32(c.ecx + 0x8u, c.edx);  // 0058590D mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x00585916);  // 00585910 call [0x00922BA4]
    c.esi = R32(0x921E54u);  // 00585916 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x854u);  // 0058591C mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 00585922 add esi, 0x84C
    c.esp = c.esp + 0x10u;  // 00585928 add esp, 0x10
    if (c.eax <= 0x5u) {  // 0058592E jnbe 0x00585939
        Push(c, c.ebp);  // 00585930 push ebp
        Push(c, c.ebx);  // 00585931 push ebx
        c.ecx = c.esi;  // 00585932 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00585939);  // 00585934 call 0x0045C2E0
    }
    c.edi = R32(0x921E54u);  // 00585939 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 0058593F mov esi, [esi]
    c.eax = R32(c.edi + 0xDF0u);  // 00585941 mov eax, [edi+0xDF0]
    c.edi = c.edi + 0xDE8u;  // 00585947 add edi, 0xDE8
    c.ebx = 0x8u;  // 0058594D mov ebx, 0x08
    c.esi = c.esi + 0x14u;  // 00585952 add esi, 0x14
    if (c.eax <= c.ebx) {  // 00585957 jnbe 0x00585963
        Push(c, 0xCu);  // 00585959 push 0x0C
        Push(c, c.ebp);  // 0058595B push ebp
        c.ecx = c.edi;  // 0058595C mov ecx, edi
        CallAt(c, 0x00015A90, 0x00585963);  // 0058595E call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00585963 mov eax, [edi]
    c.eax = c.eax + 0x20u;  // 00585965 add eax, 0x20
    c.eax = R32(c.eax);  // 00585968 mov eax, [eax]
    Push(c, 0x0u);  // 0058596A push 0x00
    Push(c, c.esi);  // 0058596C push esi
    Push(c, c.eax);  // 0058596D push eax
    CallAt(c, R32(0x922548u), 0x00585974);  // 0058596E call [0x00922548]
    c.esi = R32(0x921E54u);  // 00585974 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 0058597A mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00585980 add esi, 0xDE8
    c.esp = c.esp + 0xCu;  // 00585986 add esp, 0x0C
    if (int32_t(c.eax) == 0) {  // 0058598B jnbe 0x00585998
        Push(c, 0x4u);  // 0058598D push 0x04
        Push(c, 0x1u);  // 0058598F push 0x01
        c.ecx = c.esi;  // 00585991 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00585998);  // 00585993 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 00585998 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xDF0u);  // 0058599E mov eax, [edi+0xDF0]
    c.esi = R32(c.esi);  // 005859A4 mov esi, [esi]
    c.edi = c.edi + 0xDE8u;  // 005859A6 add edi, 0xDE8
    if (c.eax <= c.ebx) {  // 005859AE jnbe 0x005859BA
        Push(c, 0xCu);  // 005859B0 push 0x0C
        Push(c, c.ebp);  // 005859B2 push ebp
        c.ecx = c.edi;  // 005859B3 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005859BA);  // 005859B5 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005859BA mov eax, [edi]
    c.ecx = R32(c.esi);  // 005859BC mov ecx, [esi]
    c.eax = c.eax + 0x20u;  // 005859BE add eax, 0x20
    c.eax = R32(c.eax);  // 005859C1 mov eax, [eax]
    Push(c, c.ecx);  // 005859C3 push ecx
    Push(c, c.eax);  // 005859C4 push eax
    CallAt(c, R32(0x9224FCu), 0x005859CB);  // 005859C5 call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 005859CB add esp, 0x08
    Push(c, 0x80605Cu);  // 005859CE push 0x80605C
    c.ecx = c.esp + 0x14u;  // 005859D3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005859DC);  // 005859D7 call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005859DC mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 005859E2 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 005859E8 add esi, 0xDE8
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x44u, 0x21u);  // 005859F0 mov dword ptr [esp+0x44], 0x21
    if (ua <= ub) {  // 005859F8 jnbe 0x00585A04
        Push(c, 0xCu);  // 005859FA push 0x0C
        Push(c, c.ebp);  // 005859FC push ebp
        c.ecx = c.esi;  // 005859FD mov ecx, esi
        CallAt(c, 0x00015A90, 0x00585A04);  // 005859FF call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00585A04 mov esi, [esi]
    Push(c, c.ecx);  // 00585A06 push ecx
    c.edx = c.esp + 0x14u;  // 00585A07 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00585A0B mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00585A0D mov [esp+0x18], esp
    Push(c, c.edx);  // 00585A11 push edx
    c.esi = c.esi + 0x20u;  // 00585A12 add esi, 0x20
    CallAt(c, 0x0011D5E0, 0x00585A1A);  // 00585A15 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00585A1A mov eax, [esi]
    Push(c, c.eax);  // 00585A1C push eax
    CallAt(c, R32(0x922B54u), 0x00585A23);  // 00585A1D call [0x00922B54]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00585A23 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00585A26 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00585A29 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebx);  // 00585A2D mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x00585A36);  // 00585A31 call 0x0011D640
    c.esi = R32(0x921E54u);  // 00585A36 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00585A3C mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00585A42 add esi, 0xDE8
    c.edi = 0x8u;  // 00585A48 mov edi, 0x08
    if (c.eax <= c.edi) {  // 00585A4F jnbe 0x00585A5B
        Push(c, 0xCu);  // 00585A51 push 0x0C
        Push(c, c.ebp);  // 00585A53 push ebp
        c.ecx = c.esi;  // 00585A54 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00585A5B);  // 00585A56 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00585A5B mov eax, [esi]
    c.eax = c.eax + 0x20u;  // 00585A5D add eax, 0x20
    c.eax = R32(c.eax);  // 00585A60 mov eax, [eax]
    Push(c, c.eax);  // 00585A62 push eax
    CallAt(c, 0x0011DB20, 0x00585A68);  // 00585A63 call 0x0011DB20
    c.esi = c.eax;  // 00585A68 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00585A6A add esp, 0x04
    if (c.esi == 0) {  // 00585A6F jnz 0x00585A76
        c.esi = 0x922E94u;  // 00585A71 mov esi, 0x922E94
    }
    Push(c, 0x9EAB50E1u);  // 00585A76 push 0x9EAB50E1
    c.ecx = c.esi;  // 00585A7B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00585A82);  // 00585A7D call 0x0011DB70
    if (c.eax == 0) {  // 00585A84 jnz 0x00585A98
        c.eax = R32(0x922EC0u);  // 00585A86 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00585A8B push eax
        Push(c, 0x9EAB50E1u);  // 00585A8C push 0x9EAB50E1
        c.ecx = c.esi;  // 00585A91 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00585A98);  // 00585A93 call 0x0011EA10
    }
    W32(c.eax, 0x5u);  // 00585A98 mov dword ptr [eax], 0x05
    c.esi = R32(0x921E54u);  // 00585A9E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00585AA4 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00585AAA add esi, 0xDE8
    if (c.eax <= c.edi) {  // 00585AB2 jnbe 0x00585ABE
        Push(c, 0xCu);  // 00585AB4 push 0x0C
        Push(c, c.ebp);  // 00585AB6 push ebp
        c.ecx = c.esi;  // 00585AB7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00585ABE);  // 00585AB9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00585ABE mov eax, [esi]
    c.eax = c.eax + 0x20u;  // 00585AC0 add eax, 0x20
    c.eax = R32(c.eax);  // 00585AC3 mov eax, [eax]
    Push(c, c.eax);  // 00585AC5 push eax
    CallAt(c, 0x0011DB20, 0x00585ACB);  // 00585AC6 call 0x0011DB20
    c.esi = c.eax;  // 00585ACB mov esi, eax
    c.esp = c.esp + 0x4u;  // 00585ACD add esp, 0x04
    if (c.esi == 0) {  // 00585AD2 jnz 0x00585AD9
        c.esi = 0x922E94u;  // 00585AD4 mov esi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 00585AD9 push 0xC51BB6D1
    c.ecx = c.esi;  // 00585ADE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00585AE5);  // 00585AE0 call 0x0011DB70
    if (c.eax == 0) {  // 00585AE7 jnz 0x00585AFB
        c.eax = R32(0x922EC0u);  // 00585AE9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00585AEE push eax
        Push(c, 0xC51BB6D1u);  // 00585AEF push 0xC51BB6D1
        c.ecx = c.esi;  // 00585AF4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00585AFB);  // 00585AF6 call 0x0011EA10
    }
    Push(c, 0x80603Cu);  // 00585AFB push 0x80603C
    c.ecx = c.esp + 0x14u;  // 00585B00 lea ecx, [esp+0x14]
    W32(c.eax, 0x3u);  // 00585B04 mov dword ptr [eax], 0x03
    CallAt(c, 0x0011EB50, 0x00585B0F);  // 00585B0A call 0x0011EB50
    c.esi = R32(0x921E54u);  // 00585B0F mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00585B15 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00585B1B add esi, 0xDE8
    ua = c.eax;
    W32(c.esp + 0x44u, 0x22u);  // 00585B23 mov dword ptr [esp+0x44], 0x22
    if (int32_t(ua) == 0) {  // 00585B2B jnbe 0x00585B38
        Push(c, 0x4u);  // 00585B2D push 0x04
        Push(c, 0x1u);  // 00585B2F push 0x01
        c.ecx = c.esi;  // 00585B31 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00585B38);  // 00585B33 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00585B38 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 00585B3A movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esi);  // 00585B42 mov eax, [esi]
    c.ecx = c.esp + 0x10u;  // 00585B44 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00585B48 push ecx
    c.edx = c.esp + 0x28u;  // 00585B49 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00585B4D push edx
    Push(c, c.eax);  // 00585B4E push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00585B4F movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00585B55 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00585B5B movss [esp+0x38], xmm0
    CallAt(c, R32(0x92261Cu), 0x00585B67);  // 00585B61 call [0x0092261C]
    c.ecx = R32(c.esp + 0x34u);  // 00585B67 mov ecx, [esp+0x34]
    c.eax = R32(c.esp + 0x30u);  // 00585B6B mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x38u);  // 00585B6F mov edx, [esp+0x38]
    W32(c.esp + 0x28u, c.ecx);  // 00585B73 mov [esp+0x28], ecx
    c.esp = c.esp + 0xCu;  // 00585B77 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00585B7A lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 00585B7E mov [esp+0x18], eax
    W32(c.esp + 0x20u, c.edx);  // 00585B82 mov [esp+0x20], edx
    W32(c.esp + 0x44u, c.ebx);  // 00585B86 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x00585B8F);  // 00585B8A call 0x0011D640
    Push(c, 0x80603Cu);  // 00585B8F push 0x80603C
    c.ecx = c.esp + 0x14u;  // 00585B94 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00585B9D);  // 00585B98 call 0x0011EB50
    c.esi = R32(0x921E54u);  // 00585B9D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00585BA3 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00585BA9 add esi, 0xDE8
    ua = c.eax;
    W32(c.esp + 0x44u, 0x23u);  // 00585BB1 mov dword ptr [esp+0x44], 0x23
    if (int32_t(ua) == 0) {  // 00585BB9 jnbe 0x00585BC6
        Push(c, 0x4u);  // 00585BBB push 0x04
        Push(c, 0x1u);  // 00585BBD push 0x01
        c.ecx = c.esi;  // 00585BBF mov ecx, esi
        CallAt(c, 0x00015A90, 0x00585BC6);  // 00585BC1 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00585BC6 mov esi, [esi]
    LoadSS(c, 0, R32(0x922EB8u));  // 00585BC8 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esi);  // 00585BD0 mov eax, [esi]
    c.ecx = c.esp + 0x10u;  // 00585BD2 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00585BD6 push ecx
    c.edx = c.esp + 0x28u;  // 00585BD7 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00585BDB push edx
    Push(c, c.eax);  // 00585BDC push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00585BDD movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00585BE3 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00585BE9 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922620u), 0x00585BF5);  // 00585BEF call [0x00922620]
    c.esp = c.esp + 0xCu;  // 00585BF5 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00585BF8 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebx);  // 00585BFC mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x00585C05);  // 00585C00 call 0x0011D640
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00585C05 movss xmm0, dword ptr [esp+0x18]
    c.eax = R32(0x921E54u);  // 00585C0B mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xCD0u);  // 00585C10 mov eax, [eax+0xCD0]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00585C16 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00585C1C movss xmm0, dword ptr [esp+0x1C]
    c.ecx = R32(c.esp + 0x30u);  // 00585C22 mov ecx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00585C26 movss [esp+0x34], xmm0
    c.edx = R32(c.esp + 0x34u);  // 00585C2C mov edx, [esp+0x34]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00585C30 cvtsi2ss xmm0, eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00585C34 movss [esp+0x38], xmm0
    c.eax = R32(c.esp + 0x38u);  // 00585C3A mov eax, [esp+0x38]
    W32(c.esp + 0x18u, c.ecx);  // 00585C3E mov [esp+0x18], ecx
    Push(c, 0x83AB98u);  // 00585C42 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 00585C47 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.edx);  // 00585C4B mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.eax);  // 00585C4F mov [esp+0x24], eax
    CallAt(c, 0x0011EB50, 0x00585C58);  // 00585C53 call 0x0011EB50
    Push(c, 0x0u);  // 00585C58 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00585C5A lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00585C5E push ecx
    c.edx = c.esp + 0x18u;  // 00585C5F lea edx, [esp+0x18]
    Push(c, c.edx);  // 00585C63 push edx
    W32(c.esp + 0x50u, 0x24u);  // 00585C64 mov dword ptr [esp+0x50], 0x24
    CallAt(c, R32(0x9222F0u), 0x00585C72);  // 00585C6C call [0x009222F0]
    c.esi = R32(0x921E54u);  // 00585C72 mov esi, [0x00921E54]
    c.esi = c.esi + 0xDE8u;  // 00585C78 add esi, 0xDE8
    c.edi = c.eax;  // 00585C7E mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 00585C80 mov eax, [esi+0x08]
    c.esp = c.esp + 0xCu;  // 00585C83 add esp, 0x0C
    if (c.eax <= c.ebp) {  // 00585C88 jnbe 0x00585C95
        Push(c, 0xDu);  // 00585C8A push 0x0D
        Push(c, 0xAu);  // 00585C8C push 0x0A
        c.ecx = c.esi;  // 00585C8E mov ecx, esi
        CallAt(c, 0x00015A90, 0x00585C95);  // 00585C90 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00585C95 mov esi, [esi]
    c.esi = c.esi + 0x24u;  // 00585C97 add esi, 0x24
    c.ecx = c.esp + 0x10u;  // 00585C9A lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 00585C9E mov [esi], edi
    W32(c.esp + 0x44u, c.ebx);  // 00585CA0 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x00585CA9);  // 00585CA4 call 0x0011D640
    c.esi = R32(0x921E54u);  // 00585CA9 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00585CAF mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00585CB5 add esi, 0xDE8
    if (c.eax <= c.ebp) {  // 00585CBD jnbe 0x00585CCA
        Push(c, 0xDu);  // 00585CBF push 0x0D
        Push(c, 0xAu);  // 00585CC1 push 0x0A
        c.ecx = c.esi;  // 00585CC3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00585CCA);  // 00585CC5 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x24u);  // 00585CCA mov edx, [esp+0x24]
    c.eax = R32(c.esi);  // 00585CCE mov eax, [esi]
    c.esp = c.esp - 0xCu;  // 00585CD0 sub esp, 0x0C
    c.ecx = c.esp;  // 00585CD3 mov ecx, esp
    W32(c.ecx, c.edx);  // 00585CD5 mov [ecx], edx
    c.edx = R32(c.esp + 0x34u);  // 00585CD7 mov edx, [esp+0x34]
    c.eax = c.eax + 0x24u;  // 00585CDB add eax, 0x24
    c.eax = R32(c.eax);  // 00585CDE mov eax, [eax]
    W32(c.ecx + 0x4u, c.edx);  // 00585CE0 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x38u);  // 00585CE3 mov edx, [esp+0x38]
    Push(c, c.eax);  // 00585CE7 push eax
    W32(c.ecx + 0x8u, c.edx);  // 00585CE8 mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x00585CF1);  // 00585CEB call [0x00922BA4]
    c.esi = R32(0x921E54u);  // 00585CF1 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x854u);  // 00585CF7 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 00585CFD add esi, 0x84C
    c.esp = c.esp + 0x10u;  // 00585D03 add esp, 0x10
    if (c.eax <= 0x4u) {  // 00585D09 jnbe 0x00585D16
        Push(c, 0x8u);  // 00585D0B push 0x08
        Push(c, 0x5u);  // 00585D0D push 0x05
        c.ecx = c.esi;  // 00585D0F mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00585D16);  // 00585D11 call 0x0045C2E0
    }
    c.edi = R32(0x921E54u);  // 00585D16 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 00585D1C mov esi, [esi]
    c.eax = R32(c.edi + 0xDF0u);  // 00585D1E mov eax, [edi+0xDF0]
    c.edi = c.edi + 0xDE8u;  // 00585D24 add edi, 0xDE8
    c.esi = c.esi + 0x10u;  // 00585D2A add esi, 0x10
    if (c.eax <= c.ebp) {  // 00585D2F jnbe 0x00585D3C
        Push(c, 0xDu);  // 00585D31 push 0x0D
        Push(c, 0xAu);  // 00585D33 push 0x0A
        c.ecx = c.edi;  // 00585D35 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00585D3C);  // 00585D37 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00585D3C mov eax, [edi]
    c.eax = c.eax + 0x24u;  // 00585D3E add eax, 0x24
    c.eax = R32(c.eax);  // 00585D41 mov eax, [eax]
    Push(c, 0x0u);  // 00585D43 push 0x00
    Push(c, c.esi);  // 00585D45 push esi
    Push(c, c.eax);  // 00585D46 push eax
    CallAt(c, R32(0x922548u), 0x00585D4D);  // 00585D47 call [0x00922548]
    c.esi = R32(0x921E54u);  // 00585D4D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00585D53 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00585D59 add esi, 0xDE8
    c.esp = c.esp + 0xCu;  // 00585D5F add esp, 0x0C
    if (int32_t(c.eax) == 0) {  // 00585D64 jnbe 0x00585D71
        Push(c, 0x4u);  // 00585D66 push 0x04
        Push(c, 0x1u);  // 00585D68 push 0x01
        c.ecx = c.esi;  // 00585D6A mov ecx, esi
        CallAt(c, 0x00015A90, 0x00585D71);  // 00585D6C call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 00585D71 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xDF0u);  // 00585D77 mov eax, [edi+0xDF0]
    c.esi = R32(c.esi);  // 00585D7D mov esi, [esi]
    c.edi = c.edi + 0xDE8u;  // 00585D7F add edi, 0xDE8
    if (c.eax <= c.ebp) {  // 00585D87 jnbe 0x00585D94
        Push(c, 0xDu);  // 00585D89 push 0x0D
        Push(c, 0xAu);  // 00585D8B push 0x0A
        c.ecx = c.edi;  // 00585D8D mov ecx, edi
        CallAt(c, 0x00015A90, 0x00585D94);  // 00585D8F call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00585D94 mov eax, [edi]
    c.ecx = R32(c.esi);  // 00585D96 mov ecx, [esi]
    c.eax = c.eax + 0x24u;  // 00585D98 add eax, 0x24
    c.eax = R32(c.eax);  // 00585D9B mov eax, [eax]
    Push(c, c.ecx);  // 00585D9D push ecx
    Push(c, c.eax);  // 00585D9E push eax
    CallAt(c, R32(0x9224FCu), 0x00585DA5);  // 00585D9F call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 00585DA5 add esp, 0x08
    Push(c, 0x806030u);  // 00585DA8 push 0x806030
    c.ecx = c.esp + 0x14u;  // 00585DAD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00585DB6);  // 00585DB1 call 0x0011EB50
    c.esi = R32(0x921E54u);  // 00585DB6 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00585DBC mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00585DC2 add esi, 0xDE8
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x44u, 0x25u);  // 00585DCA mov dword ptr [esp+0x44], 0x25
    if (ua <= ub) {  // 00585DD2 jnbe 0x00585DDF
        Push(c, 0xDu);  // 00585DD4 push 0x0D
        Push(c, 0xAu);  // 00585DD6 push 0x0A
        c.ecx = c.esi;  // 00585DD8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00585DDF);  // 00585DDA call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00585DDF mov esi, [esi]
    Push(c, c.ecx);  // 00585DE1 push ecx
    c.edx = c.esp + 0x14u;  // 00585DE2 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00585DE6 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00585DE8 mov [esp+0x18], esp
    Push(c, c.edx);  // 00585DEC push edx
    c.esi = c.esi + 0x24u;  // 00585DED add esi, 0x24
    CallAt(c, 0x0011D5E0, 0x00585DF5);  // 00585DF0 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00585DF5 mov eax, [esi]
    Push(c, c.eax);  // 00585DF7 push eax
    CallAt(c, R32(0x922B54u), 0x00585DFE);  // 00585DF8 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00585DFE add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00585E01 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebx);  // 00585E05 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x00585E0E);  // 00585E09 call 0x0011D640
    c.esi = R32(0x921E54u);  // 00585E0E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00585E14 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00585E1A add esi, 0xDE8
    if (c.eax <= c.ebp) {  // 00585E22 jnbe 0x00585E2F
        Push(c, 0xDu);  // 00585E24 push 0x0D
        Push(c, 0xAu);  // 00585E26 push 0x0A
        c.ecx = c.esi;  // 00585E28 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00585E2F);  // 00585E2A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00585E2F mov eax, [esi]
    c.eax = c.eax + 0x24u;  // 00585E31 add eax, 0x24
    c.eax = R32(c.eax);  // 00585E34 mov eax, [eax]
    Push(c, c.eax);  // 00585E36 push eax
    CallAt(c, 0x0011DB20, 0x00585E3C);  // 00585E37 call 0x0011DB20
    c.esi = c.eax;  // 00585E3C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00585E3E add esp, 0x04
    if (c.esi == 0) {  // 00585E43 jnz 0x00585E4A
        c.esi = 0x922E94u;  // 00585E45 mov esi, 0x922E94
    }
    Push(c, 0x9EAB50E1u);  // 00585E4A push 0x9EAB50E1
    c.ecx = c.esi;  // 00585E4F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00585E56);  // 00585E51 call 0x0011DB70
    if (c.eax == 0) {  // 00585E58 jnz 0x00585E6C
        c.eax = R32(0x922EC0u);  // 00585E5A mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00585E5F push eax
        Push(c, 0x9EAB50E1u);  // 00585E60 push 0x9EAB50E1
        c.ecx = c.esi;  // 00585E65 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00585E6C);  // 00585E67 call 0x0011EA10
    }
    W32(c.eax, 0x4u);  // 00585E6C mov dword ptr [eax], 0x04
    c.esi = R32(0x921E54u);  // 00585E72 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 00585E78 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 00585E7E add esi, 0xDE8
    if (c.eax <= c.ebp) {  // 00585E86 jnbe 0x00585E93
        Push(c, 0xDu);  // 00585E88 push 0x0D
        Push(c, 0xAu);  // 00585E8A push 0x0A
        c.ecx = c.esi;  // 00585E8C mov ecx, esi
        CallAt(c, 0x00015A90, 0x00585E93);  // 00585E8E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00585E93 mov eax, [esi]
    c.eax = c.eax + 0x24u;  // 00585E95 add eax, 0x24
    c.eax = R32(c.eax);  // 00585E98 mov eax, [eax]
    Push(c, c.eax);  // 00585E9A push eax
    CallAt(c, 0x0011DB20, 0x00585EA0);  // 00585E9B call 0x0011DB20
    c.esi = c.eax;  // 00585EA0 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00585EA2 add esp, 0x04
    if (c.esi == 0) {  // 00585EA7 jnz 0x00585EAE
        c.esi = 0x922E94u;  // 00585EA9 mov esi, 0x922E94
    }
    Push(c, 0xC51BB6D1u);  // 00585EAE push 0xC51BB6D1
    c.ecx = c.esi;  // 00585EB3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00585EBA);  // 00585EB5 call 0x0011DB70
    if (c.eax == 0) {  // 00585EBC jnz 0x00585ED0
        c.eax = R32(0x922EC0u);  // 00585EBE mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00585EC3 push eax
        Push(c, 0xC51BB6D1u);  // 00585EC4 push 0xC51BB6D1
        c.ecx = c.esi;  // 00585EC9 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00585ED0);  // 00585ECB call 0x0011EA10
    }
    W32(c.eax, 0x3u);  // 00585ED0 mov dword ptr [eax], 0x03
    c.eax = R32(0x921E54u);  // 00585ED6 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xB68u)));  // 00585EDB mov cl, byte ptr [eax+0xB68]
    if ((c.ecx & 0xFF) == 0) goto loc_00585F1E;  // 00585EE3 jz 0x00585F1E
    c.esi = R32(c.eax + 0x4u);  // 00585EE5 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 00585EE8 push 0x0C
    CallAt(c, R32(0x922928u), 0x00585EF0);  // 00585EEA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00585EF0 add esp, 0x04
    if (c.eax != 0) {  // 00585EF5 jz 0x00585F09
        W32(c.eax, 0x7F5BA0u);  // 00585EF7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57AE40u);  // 00585EFD mov dword ptr [eax+0x04], 0x57AE40
        W32(c.eax + 0x8u, c.esi);  // 00585F04 mov [eax+0x08], esi
        goto loc_00585F0B;  // 00585F07 jmp 0x00585F0B
    }
    c.eax = 0u;  // 00585F09 xor eax, eax
loc_00585F0B:
    Push(c, 0x0u);  // 00585F0B push 0x00
    Push(c, c.eax);  // 00585F0D push eax
    Push(c, c.esi);  // 00585F0E push esi
    Push(c, 0x0u);  // 00585F0F push 0x00
    Push(c, 0x0u);  // 00585F11 push 0x00
    Push(c, 0x0u);  // 00585F13 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00585F1B);  // 00585F15 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00585F1B add esp, 0x18
loc_00585F1E:
    c.ecx = R32(c.esp + 0x3Cu);  // 00585F1E mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 00585F22 pop edi
    c.esi = Pop(c);  // 00585F23 pop esi
    c.ebp = Pop(c);  // 00585F24 pop ebp
    W32(c.fs_base, c.ecx);  // 00585F25 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00585F2C pop ebx
    c.esp = c.esp + 0x38u;  // 00585F2D add esp, 0x38
    return Ret(c);  // 00585F30 ret
}

// BroLvl_liberator_IntroDialogue (00593830): calls HashMap_Index_LIBEATOR_5B63E0 ("LIB_E01L01_BRO_DearBrothe"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E01L02_ELL_AlrightGuy"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E01L03_ROB_HeyStretch"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E01L04_ELL_StretchGet"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E01L07_JOH_GetIntoYou"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E01L08_ELL_StretchRem"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E02L01_VAN_AFlightsRe"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E02L02_ELL_RogerIHave"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E02L03_DUN_NiceShooti"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E02L04_JOH_WereHitWer"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E02L05_JOH_YouOkay"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E02L06_JOH_ItsJammedH"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E02L07_ELL_StretchYou"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E03L01_VAN_CapAFlight"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E03L02_ELL_Understood"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E03L03_ELL_StretchGet"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E03L04_SQU_BFlightDes"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E03L05_ELL_BFlightMov"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E03L06_ELL_HangOnThin"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E03L08_ELL_WeHaveMode"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E03L09_ELL_BFlightMyP"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E03L10_BOM_YesSir"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E03L12_ELL_PilotsWeHa"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E03L15_ELL_TheyreInSi"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E03L16_JOH_DirectHitT"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E03L17_VAN_SirIveNoti"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E03L18_ELL_StretchITh"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E03LAA_ROB_Ohmantheyv"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E03LAB_ELL_FlakBracey"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E03LAC_ELL_Takingevas"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E03LAD_ELL_Bombardier"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E03LAE_ELL_HahaThatsO"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E03LAF_ELL_Nicehitthe"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_ADDL16_ROB_Capwetooka"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_ADDL03_ELL_RogerTakei"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04L01_ELL_GetCozyWer"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04L02_AF1_NotBadBFli"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04L03a_AF1_Missedyou"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04L03b_AF2_Nexttimew"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04L05_AF2_Laughter"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04L03_AF2_NextTimeTh"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04L04_AF1_Laughter"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04L05_AF2_Laughter"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04L06_AF1_ContactWev"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04L07_ELL_BFlight1To"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04L08_SQU_NegativeBR"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04L10_JOH_ICantSeeAn"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04L11_DUN_YouDontWan"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04L12_ROB_WeSureCoul"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04L13_ELL_TimeToEarn"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04L14_DUN_TheyGotAFl"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04L15_ELL_SteadyDunn"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04aa_JOH_Theyreever"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LAB_JOH_Theresanot"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LAC_JOH_DidTheyHav"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LAD_ROB_Fightersco"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LAE_ROB_Banditscom"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LAF_ROB_Meoneohnin"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LAG_ROB_Wevegotsom"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LAH_ROB_Wevegotsom"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LAI_ROB_Wevegotsom"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LAJ_ROB_Banditstwe"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LAK_ROB_Bogeystwel"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LAL_ROB_Meoneohnin"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LAM_ELL_Fightersco"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LAN_ELL_Banditscom"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LAO_ELL_MEoneohnin"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LAP_ELL_Wevegotsom"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LAQ_ELL_Wevegotsom"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LAR_ELL_Wevegotsom"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LAS_ELL_Banditstwe"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LAT_ELL_Bogeystwel"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LAU_ELL_MEoneohnin"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LAV_ELL_High"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LAW_ELL_Low"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LAX_ELL_Chingunner"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LAY_ELL_Chingunner"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LAZ_ELL_Tailgunner"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LBA_ELL_StretchGet"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LBB_ELL_Listenupto"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LBC_ELL_ThatsitBai"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LBD_ELL_Wereonfire"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LBE_DUN_DammitStre"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_ADDL04_ELL_Friendlyfi"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_ADDL05_ELL_Streitchwat"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_ADDL17_ROB_DammitStre"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_ADDL18_ROB_WatchitStr"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E04LBF_SCH_DammitStre"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E05L01_ELL_StayAlertE"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E05L02_JOH_FighterOnO"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E05L03_JOH_HesComingI"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E05L04_JOH_ICant"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E05L05_VAN_Johnson"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E05L06_ELL_WhosHitVan"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E05L07_ELL_HowsTheTai"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E05L08_ELL_StretchGet"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E05L10_ELL_NiceShooti"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E05L11_ROB_HeGotFiveD"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E06L01_ELL_WereDownBu"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E06L02_ROB_DamnThatWa"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E06L03_ELL_BFlightAdj"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E06L04_ELL_StretchGet"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E06L05_ROB_LetsHopeTh"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E06L06_ELL_TakeTheGu"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_ADDL01_ELL_AlrightP38"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E07L01_ELL_OkayOpenBo"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E07L02_ROB_DoorsOpenC"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E07L03_ELL_YouHaveThe"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E07L04_ELL_HoldOn"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E07L05_AF2_AFlightNum"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E07L06_ELL_IveLostMyC"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E07L07_ELL_OkayStretc"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E07L08_ELL_BombsAway"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E07L09_DUN_SolidHitTh"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E07L10_DUN_NegativeTa"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E07L11_ELL_WereHeadin"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E07LAA_ROB_Thatwassom"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E07LAB_ELL_StretchIha"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E07LAC_DUN_Yeahhejust"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E07LAE_SCH_Niceworkou"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E07LAD_SCH_ImstuckHel"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_ADDL02_SCH_WhoaThatw"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E03LAG_SCH_WhoaThatWa"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E08L01_SCH_ManImGetti"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E08L02_DUN_ShutUpRich"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E08L03_SCH_YeahAnyway"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E08L04_ELL_RichieRadi"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E08L05_SCH_Roger"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E08L06_ELL_AndReportT"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E08L07_SCH_YesSir"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E08L08_ELL_NiceWorkBo"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E08L09_SCH_ManImGonna"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E08L10_ELL_RichieRadi"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E08L11_SCH_Roger"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E08L12_ELL_DamnIt"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E08L13_SCH_WellGetEmN"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E08L14_DUN_TellThatTo"), StringMap_Index_PROLOGUE_461230, HashMap_Index_LIBEATOR_5B63E0 ("LIB_E08L15_ELL_StowItDunn"), StringMap_Index_PROLOGUE_461230
void BroLvl_liberator_IntroDialogue(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00593830 sub esp, 0x08
    Push(c, c.ebx);  // 00593833 push ebx
    Push(c, c.ebp);  // 00593834 push ebp
    Push(c, c.esi);  // 00593835 push esi
    Push(c, c.edi);  // 00593836 push edi
    Push(c, 0x80714Cu);  // 00593837 push 0x80714C
    c.eax = c.esp + 0x14u;  // 0059383C lea eax, [esp+0x14]
    Push(c, c.eax);  // 00593840 push eax
    c.ecx = c.esp + 0x1Cu;  // 00593841 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00593845 push ecx
    c.ecx = R32(0x921E54u);  // 00593846 mov ecx, [0x00921E54]
    c.ebx = 0x1u;  // 0059384C mov ebx, 0x01
    c.ecx = c.ecx + 0xD54u;  // 00593851 add ecx, 0xD54
    W32(c.esp + 0x1Cu, c.ebx);  // 00593857 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 0059385B mov [esp+0x20], ebx
    CallAt(c, 0x005B63E0, 0x00593864);  // 0059385F call 0x005B63E0
    c.ecx = c.eax;  // 00593864 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059386B);  // 00593866 call 0x00461230
    c.ecx = c.eax;  // 0059386B mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593872);  // 0059386D call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00593872 mov ecx, [0x00921E54]
    Push(c, 0x807130u);  // 00593878 push 0x807130
    c.edx = c.esp + 0x18u;  // 0059387D lea edx, [esp+0x18]
    Push(c, c.edx);  // 00593881 push edx
    c.eax = c.esp + 0x18u;  // 00593882 lea eax, [esp+0x18]
    c.ebp = 0x2u;  // 00593886 mov ebp, 0x02
    Push(c, c.eax);  // 0059388B push eax
    c.ecx = c.ecx + 0xD54u;  // 0059388C add ecx, 0xD54
    W32(c.esp + 0x20u, c.ebp);  // 00593892 mov [esp+0x20], ebp
    W32(c.esp + 0x1Cu, c.ebx);  // 00593896 mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x0059389F);  // 0059389A call 0x005B63E0
    c.ecx = c.eax;  // 0059389F mov ecx, eax
    CallAt(c, 0x00461230, 0x005938A6);  // 005938A1 call 0x00461230
    c.ecx = c.eax;  // 005938A6 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005938AD);  // 005938A8 call 0x0011DD20
    Push(c, 0x807114u);  // 005938AD push 0x807114
    c.ecx = c.esp + 0x18u;  // 005938B2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005938B6 push ecx
    c.ecx = R32(0x921E54u);  // 005938B7 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 005938BD lea edx, [esp+0x18]
    c.edi = 0x3u;  // 005938C1 mov edi, 0x03
    Push(c, c.edx);  // 005938C6 push edx
    c.ecx = c.ecx + 0xD54u;  // 005938C7 add ecx, 0xD54
    W32(c.esp + 0x20u, c.edi);  // 005938CD mov [esp+0x20], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 005938D1 mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x005938DA);  // 005938D5 call 0x005B63E0
    c.ecx = c.eax;  // 005938DA mov ecx, eax
    CallAt(c, 0x00461230, 0x005938E1);  // 005938DC call 0x00461230
    c.ecx = c.eax;  // 005938E1 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005938E8);  // 005938E3 call 0x0011DD20
    Push(c, 0x8070F8u);  // 005938E8 push 0x8070F8
    c.eax = c.esp + 0x18u;  // 005938ED lea eax, [esp+0x18]
    Push(c, c.eax);  // 005938F1 push eax
    c.ecx = c.esp + 0x18u;  // 005938F2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005938F6 push ecx
    c.ecx = R32(0x921E54u);  // 005938F7 mov ecx, [0x00921E54]
    c.esi = 0x4u;  // 005938FD mov esi, 0x04
    c.ecx = c.ecx + 0xD54u;  // 00593902 add ecx, 0xD54
    W32(c.esp + 0x20u, c.esi);  // 00593908 mov [esp+0x20], esi
    W32(c.esp + 0x1Cu, c.ebx);  // 0059390C mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x00593915);  // 00593910 call 0x005B63E0
    c.ecx = c.eax;  // 00593915 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059391C);  // 00593917 call 0x00461230
    c.ecx = c.eax;  // 0059391C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593923);  // 0059391E call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00593923 mov ecx, [0x00921E54]
    Push(c, 0x8070DCu);  // 00593929 push 0x8070DC
    c.edx = c.esp + 0x18u;  // 0059392E lea edx, [esp+0x18]
    Push(c, c.edx);  // 00593932 push edx
    c.eax = c.esp + 0x18u;  // 00593933 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00593937 push eax
    c.ecx = c.ecx + 0xD54u;  // 00593938 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x5u);  // 0059393E mov dword ptr [esp+0x20], 0x05
    W32(c.esp + 0x1Cu, c.ebx);  // 00593946 mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x0059394F);  // 0059394A call 0x005B63E0
    c.ecx = c.eax;  // 0059394F mov ecx, eax
    CallAt(c, 0x00461230, 0x00593956);  // 00593951 call 0x00461230
    c.ecx = c.eax;  // 00593956 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059395D);  // 00593958 call 0x0011DD20
    W32(c.esp + 0x14u, 0x6u);  // 0059395D mov dword ptr [esp+0x14], 0x06
    W32(c.esp + 0x10u, c.ebx);  // 00593965 mov [esp+0x10], ebx
    Push(c, 0x8070C0u);  // 00593969 push 0x8070C0
    c.ecx = c.esp + 0x18u;  // 0059396E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00593972 push ecx
    c.ecx = R32(0x921E54u);  // 00593973 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00593979 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0059397D push edx
    c.ecx = c.ecx + 0xD54u;  // 0059397E add ecx, 0xD54
    CallAt(c, 0x005B63E0, 0x00593989);  // 00593984 call 0x005B63E0
    c.ecx = c.eax;  // 00593989 mov ecx, eax
    CallAt(c, 0x00461230, 0x00593990);  // 0059398B call 0x00461230
    c.ecx = c.eax;  // 00593990 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593997);  // 00593992 call 0x0011DD20
    Push(c, 0x8070A4u);  // 00593997 push 0x8070A4
    c.eax = c.esp + 0x18u;  // 0059399C lea eax, [esp+0x18]
    Push(c, c.eax);  // 005939A0 push eax
    c.ecx = c.esp + 0x18u;  // 005939A1 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005939A5 push ecx
    c.ecx = R32(0x921E54u);  // 005939A6 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 005939AC add ecx, 0xD54
    W32(c.esp + 0x20u, c.ebx);  // 005939B2 mov [esp+0x20], ebx
    W32(c.esp + 0x1Cu, c.ebp);  // 005939B6 mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x005939BF);  // 005939BA call 0x005B63E0
    c.ecx = c.eax;  // 005939BF mov ecx, eax
    CallAt(c, 0x00461230, 0x005939C6);  // 005939C1 call 0x00461230
    c.ecx = c.eax;  // 005939C6 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005939CD);  // 005939C8 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 005939CD mov ecx, [0x00921E54]
    Push(c, 0x807088u);  // 005939D3 push 0x807088
    c.edx = c.esp + 0x18u;  // 005939D8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005939DC push edx
    c.eax = c.esp + 0x18u;  // 005939DD lea eax, [esp+0x18]
    Push(c, c.eax);  // 005939E1 push eax
    c.ecx = c.ecx + 0xD54u;  // 005939E2 add ecx, 0xD54
    W32(c.esp + 0x20u, c.ebp);  // 005939E8 mov [esp+0x20], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 005939EC mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x005939F5);  // 005939F0 call 0x005B63E0
    c.ecx = c.eax;  // 005939F5 mov ecx, eax
    CallAt(c, 0x00461230, 0x005939FC);  // 005939F7 call 0x00461230
    c.ecx = c.eax;  // 005939FC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593A03);  // 005939FE call 0x0011DD20
    Push(c, 0x80706Cu);  // 00593A03 push 0x80706C
    c.ecx = c.esp + 0x18u;  // 00593A08 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00593A0C push ecx
    c.ecx = R32(0x921E54u);  // 00593A0D mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00593A13 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00593A17 push edx
    c.ecx = c.ecx + 0xD54u;  // 00593A18 add ecx, 0xD54
    W32(c.esp + 0x20u, c.edi);  // 00593A1E mov [esp+0x20], edi
    W32(c.esp + 0x1Cu, c.ebp);  // 00593A22 mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x00593A2B);  // 00593A26 call 0x005B63E0
    c.ecx = c.eax;  // 00593A2B mov ecx, eax
    CallAt(c, 0x00461230, 0x00593A32);  // 00593A2D call 0x00461230
    c.ecx = c.eax;  // 00593A32 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593A39);  // 00593A34 call 0x0011DD20
    Push(c, 0x807050u);  // 00593A39 push 0x807050
    c.eax = c.esp + 0x18u;  // 00593A3E lea eax, [esp+0x18]
    Push(c, c.eax);  // 00593A42 push eax
    c.ecx = c.esp + 0x18u;  // 00593A43 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00593A47 push ecx
    c.ecx = R32(0x921E54u);  // 00593A48 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00593A4E add ecx, 0xD54
    W32(c.esp + 0x20u, c.esi);  // 00593A54 mov [esp+0x20], esi
    W32(c.esp + 0x1Cu, c.ebp);  // 00593A58 mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x00593A61);  // 00593A5C call 0x005B63E0
    c.ecx = c.eax;  // 00593A61 mov ecx, eax
    CallAt(c, 0x00461230, 0x00593A68);  // 00593A63 call 0x00461230
    c.ecx = c.eax;  // 00593A68 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593A6F);  // 00593A6A call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00593A6F mov ecx, [0x00921E54]
    Push(c, 0x807038u);  // 00593A75 push 0x807038
    c.edx = c.esp + 0x18u;  // 00593A7A lea edx, [esp+0x18]
    Push(c, c.edx);  // 00593A7E push edx
    c.eax = c.esp + 0x18u;  // 00593A7F lea eax, [esp+0x18]
    Push(c, c.eax);  // 00593A83 push eax
    c.ecx = c.ecx + 0xD54u;  // 00593A84 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x5u);  // 00593A8A mov dword ptr [esp+0x20], 0x05
    W32(c.esp + 0x1Cu, c.ebp);  // 00593A92 mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x00593A9B);  // 00593A96 call 0x005B63E0
    c.ecx = c.eax;  // 00593A9B mov ecx, eax
    CallAt(c, 0x00461230, 0x00593AA2);  // 00593A9D call 0x00461230
    c.ecx = c.eax;  // 00593AA2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593AA9);  // 00593AA4 call 0x0011DD20
    Push(c, 0x80701Cu);  // 00593AA9 push 0x80701C
    c.ecx = c.esp + 0x18u;  // 00593AAE lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00593AB2 push ecx
    c.ecx = R32(0x921E54u);  // 00593AB3 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00593AB9 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00593ABD push edx
    c.ecx = c.ecx + 0xD54u;  // 00593ABE add ecx, 0xD54
    W32(c.esp + 0x20u, 0x6u);  // 00593AC4 mov dword ptr [esp+0x20], 0x06
    W32(c.esp + 0x1Cu, c.ebp);  // 00593ACC mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x00593AD5);  // 00593AD0 call 0x005B63E0
    c.ecx = c.eax;  // 00593AD5 mov ecx, eax
    CallAt(c, 0x00461230, 0x00593ADC);  // 00593AD7 call 0x00461230
    c.ecx = c.eax;  // 00593ADC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593AE3);  // 00593ADE call 0x0011DD20
    Push(c, 0x807000u);  // 00593AE3 push 0x807000
    c.eax = c.esp + 0x18u;  // 00593AE8 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00593AEC push eax
    c.ecx = c.esp + 0x18u;  // 00593AED lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00593AF1 push ecx
    c.ecx = R32(0x921E54u);  // 00593AF2 mov ecx, [0x00921E54]
    c.ebx = 0x7u;  // 00593AF8 mov ebx, 0x07
    c.ecx = c.ecx + 0xD54u;  // 00593AFD add ecx, 0xD54
    W32(c.esp + 0x20u, c.ebx);  // 00593B03 mov [esp+0x20], ebx
    W32(c.esp + 0x1Cu, c.ebp);  // 00593B07 mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x00593B10);  // 00593B0B call 0x005B63E0
    c.ecx = c.eax;  // 00593B10 mov ecx, eax
    CallAt(c, 0x00461230, 0x00593B17);  // 00593B12 call 0x00461230
    c.ecx = c.eax;  // 00593B17 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593B1E);  // 00593B19 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00593B1E mov ecx, [0x00921E54]
    Push(c, 0x806FE4u);  // 00593B24 push 0x806FE4
    c.edx = c.esp + 0x18u;  // 00593B29 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00593B2D push edx
    c.eax = c.esp + 0x18u;  // 00593B2E lea eax, [esp+0x18]
    Push(c, c.eax);  // 00593B32 push eax
    c.ecx = c.ecx + 0xD54u;  // 00593B33 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x1u);  // 00593B39 mov dword ptr [esp+0x20], 0x01
    W32(c.esp + 0x1Cu, c.edi);  // 00593B41 mov [esp+0x1C], edi
    CallAt(c, 0x005B63E0, 0x00593B4A);  // 00593B45 call 0x005B63E0
    c.ecx = c.eax;  // 00593B4A mov ecx, eax
    CallAt(c, 0x00461230, 0x00593B51);  // 00593B4C call 0x00461230
    c.ecx = c.eax;  // 00593B51 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593B58);  // 00593B53 call 0x0011DD20
    Push(c, 0x806FC8u);  // 00593B58 push 0x806FC8
    c.ecx = c.esp + 0x18u;  // 00593B5D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00593B61 push ecx
    c.ecx = R32(0x921E54u);  // 00593B62 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00593B68 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00593B6C push edx
    c.ecx = c.ecx + 0xD54u;  // 00593B6D add ecx, 0xD54
    W32(c.esp + 0x20u, c.ebp);  // 00593B73 mov [esp+0x20], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 00593B77 mov [esp+0x1C], edi
    CallAt(c, 0x005B63E0, 0x00593B80);  // 00593B7B call 0x005B63E0
    c.ecx = c.eax;  // 00593B80 mov ecx, eax
    CallAt(c, 0x00461230, 0x00593B87);  // 00593B82 call 0x00461230
    c.ecx = c.eax;  // 00593B87 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593B8E);  // 00593B89 call 0x0011DD20
    Push(c, 0x806FACu);  // 00593B8E push 0x806FAC
    c.eax = c.esp + 0x18u;  // 00593B93 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00593B97 push eax
    c.ecx = c.esp + 0x18u;  // 00593B98 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00593B9C push ecx
    c.ecx = R32(0x921E54u);  // 00593B9D mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00593BA3 add ecx, 0xD54
    W32(c.esp + 0x20u, c.edi);  // 00593BA9 mov [esp+0x20], edi
    W32(c.esp + 0x1Cu, c.edi);  // 00593BAD mov [esp+0x1C], edi
    CallAt(c, 0x005B63E0, 0x00593BB6);  // 00593BB1 call 0x005B63E0
    c.ecx = c.eax;  // 00593BB6 mov ecx, eax
    CallAt(c, 0x00461230, 0x00593BBD);  // 00593BB8 call 0x00461230
    c.ecx = c.eax;  // 00593BBD mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593BC4);  // 00593BBF call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00593BC4 mov ecx, [0x00921E54]
    Push(c, 0x806F90u);  // 00593BCA push 0x806F90
    c.edx = c.esp + 0x18u;  // 00593BCF lea edx, [esp+0x18]
    Push(c, c.edx);  // 00593BD3 push edx
    c.eax = c.esp + 0x18u;  // 00593BD4 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00593BD8 push eax
    c.ecx = c.ecx + 0xD54u;  // 00593BD9 add ecx, 0xD54
    W32(c.esp + 0x20u, c.esi);  // 00593BDF mov [esp+0x20], esi
    W32(c.esp + 0x1Cu, c.edi);  // 00593BE3 mov [esp+0x1C], edi
    CallAt(c, 0x005B63E0, 0x00593BEC);  // 00593BE7 call 0x005B63E0
    c.ecx = c.eax;  // 00593BEC mov ecx, eax
    CallAt(c, 0x00461230, 0x00593BF3);  // 00593BEE call 0x00461230
    c.ecx = c.eax;  // 00593BF3 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593BFA);  // 00593BF5 call 0x0011DD20
    Push(c, 0x806F74u);  // 00593BFA push 0x806F74
    c.ecx = c.esp + 0x18u;  // 00593BFF lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00593C03 push ecx
    c.ecx = R32(0x921E54u);  // 00593C04 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00593C0A lea edx, [esp+0x18]
    Push(c, c.edx);  // 00593C0E push edx
    c.ecx = c.ecx + 0xD54u;  // 00593C0F add ecx, 0xD54
    W32(c.esp + 0x20u, 0x5u);  // 00593C15 mov dword ptr [esp+0x20], 0x05
    W32(c.esp + 0x1Cu, c.edi);  // 00593C1D mov [esp+0x1C], edi
    CallAt(c, 0x005B63E0, 0x00593C26);  // 00593C21 call 0x005B63E0
    c.ecx = c.eax;  // 00593C26 mov ecx, eax
    CallAt(c, 0x00461230, 0x00593C2D);  // 00593C28 call 0x00461230
    c.ecx = c.eax;  // 00593C2D mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593C34);  // 00593C2F call 0x0011DD20
    Push(c, 0x806F58u);  // 00593C34 push 0x806F58
    c.eax = c.esp + 0x18u;  // 00593C39 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00593C3D push eax
    c.ecx = c.esp + 0x18u;  // 00593C3E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00593C42 push ecx
    c.ecx = R32(0x921E54u);  // 00593C43 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00593C49 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x6u);  // 00593C4F mov dword ptr [esp+0x20], 0x06
    W32(c.esp + 0x1Cu, c.edi);  // 00593C57 mov [esp+0x1C], edi
    CallAt(c, 0x005B63E0, 0x00593C60);  // 00593C5B call 0x005B63E0
    c.ecx = c.eax;  // 00593C60 mov ecx, eax
    CallAt(c, 0x00461230, 0x00593C67);  // 00593C62 call 0x00461230
    c.ecx = c.eax;  // 00593C67 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593C6E);  // 00593C69 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00593C6E mov ecx, [0x00921E54]
    Push(c, 0x806F3Cu);  // 00593C74 push 0x806F3C
    c.edx = c.esp + 0x18u;  // 00593C79 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00593C7D push edx
    c.eax = c.esp + 0x18u;  // 00593C7E lea eax, [esp+0x18]
    Push(c, c.eax);  // 00593C82 push eax
    c.ecx = c.ecx + 0xD54u;  // 00593C83 add ecx, 0xD54
    W32(c.esp + 0x20u, c.ebx);  // 00593C89 mov [esp+0x20], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00593C8D mov [esp+0x1C], edi
    CallAt(c, 0x005B63E0, 0x00593C96);  // 00593C91 call 0x005B63E0
    c.ecx = c.eax;  // 00593C96 mov ecx, eax
    CallAt(c, 0x00461230, 0x00593C9D);  // 00593C98 call 0x00461230
    c.ecx = c.eax;  // 00593C9D mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593CA4);  // 00593C9F call 0x0011DD20
    Push(c, 0x806F20u);  // 00593CA4 push 0x806F20
    c.ecx = c.esp + 0x18u;  // 00593CA9 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00593CAD push ecx
    c.ecx = R32(0x921E54u);  // 00593CAE mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00593CB4 lea edx, [esp+0x18]
    c.ebp = 0x8u;  // 00593CB8 mov ebp, 0x08
    Push(c, c.edx);  // 00593CBD push edx
    c.ecx = c.ecx + 0xD54u;  // 00593CBE add ecx, 0xD54
    W32(c.esp + 0x20u, c.ebp);  // 00593CC4 mov [esp+0x20], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 00593CC8 mov [esp+0x1C], edi
    CallAt(c, 0x005B63E0, 0x00593CD1);  // 00593CCC call 0x005B63E0
    c.ecx = c.eax;  // 00593CD1 mov ecx, eax
    CallAt(c, 0x00461230, 0x00593CD8);  // 00593CD3 call 0x00461230
    c.ecx = c.eax;  // 00593CD8 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593CDF);  // 00593CDA call 0x0011DD20
    Push(c, 0x806F08u);  // 00593CDF push 0x806F08
    c.eax = c.esp + 0x18u;  // 00593CE4 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00593CE8 push eax
    c.ecx = c.esp + 0x18u;  // 00593CE9 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00593CED push ecx
    c.ecx = R32(0x921E54u);  // 00593CEE mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00593CF4 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x9u);  // 00593CFA mov dword ptr [esp+0x20], 0x09
    W32(c.esp + 0x1Cu, c.edi);  // 00593D02 mov [esp+0x1C], edi
    CallAt(c, 0x005B63E0, 0x00593D0B);  // 00593D06 call 0x005B63E0
    c.ecx = c.eax;  // 00593D0B mov ecx, eax
    CallAt(c, 0x00461230, 0x00593D12);  // 00593D0D call 0x00461230
    c.ecx = c.eax;  // 00593D12 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593D19);  // 00593D14 call 0x0011DD20
    Push(c, 0x806EECu);  // 00593D19 push 0x806EEC
    c.edx = c.esp + 0x18u;  // 00593D1E lea edx, [esp+0x18]
    W32(c.esp + 0x18u, 0xAu);  // 00593D22 mov dword ptr [esp+0x18], 0x0A
    W32(c.esp + 0x14u, c.edi);  // 00593D2A mov [esp+0x14], edi
    Push(c, c.edx);  // 00593D2E push edx
    c.eax = c.esp + 0x18u;  // 00593D2F lea eax, [esp+0x18]
    c.ecx = R32(0x921E54u);  // 00593D33 mov ecx, [0x00921E54]
    Push(c, c.eax);  // 00593D39 push eax
    c.ecx = c.ecx + 0xD54u;  // 00593D3A add ecx, 0xD54
    CallAt(c, 0x005B63E0, 0x00593D45);  // 00593D40 call 0x005B63E0
    c.ecx = c.eax;  // 00593D45 mov ecx, eax
    CallAt(c, 0x00461230, 0x00593D4C);  // 00593D47 call 0x00461230
    c.ecx = c.eax;  // 00593D4C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593D53);  // 00593D4E call 0x0011DD20
    Push(c, 0x806ED0u);  // 00593D53 push 0x806ED0
    c.ecx = c.esp + 0x18u;  // 00593D58 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00593D5C push ecx
    c.ecx = R32(0x921E54u);  // 00593D5D mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00593D63 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00593D67 push edx
    c.ecx = c.ecx + 0xD54u;  // 00593D68 add ecx, 0xD54
    W32(c.esp + 0x20u, 0xBu);  // 00593D6E mov dword ptr [esp+0x20], 0x0B
    W32(c.esp + 0x1Cu, c.edi);  // 00593D76 mov [esp+0x1C], edi
    CallAt(c, 0x005B63E0, 0x00593D7F);  // 00593D7A call 0x005B63E0
    c.ecx = c.eax;  // 00593D7F mov ecx, eax
    CallAt(c, 0x00461230, 0x00593D86);  // 00593D81 call 0x00461230
    c.ecx = c.eax;  // 00593D86 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593D8D);  // 00593D88 call 0x0011DD20
    Push(c, 0x806EB4u);  // 00593D8D push 0x806EB4
    c.eax = c.esp + 0x18u;  // 00593D92 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00593D96 push eax
    c.ecx = c.esp + 0x18u;  // 00593D97 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00593D9B push ecx
    c.ecx = R32(0x921E54u);  // 00593D9C mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00593DA2 add ecx, 0xD54
    W32(c.esp + 0x20u, 0xCu);  // 00593DA8 mov dword ptr [esp+0x20], 0x0C
    W32(c.esp + 0x1Cu, c.edi);  // 00593DB0 mov [esp+0x1C], edi
    CallAt(c, 0x005B63E0, 0x00593DB9);  // 00593DB4 call 0x005B63E0
    c.ecx = c.eax;  // 00593DB9 mov ecx, eax
    CallAt(c, 0x00461230, 0x00593DC0);  // 00593DBB call 0x00461230
    c.ecx = c.eax;  // 00593DC0 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593DC7);  // 00593DC2 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00593DC7 mov ecx, [0x00921E54]
    Push(c, 0x806E98u);  // 00593DCD push 0x806E98
    c.edx = c.esp + 0x18u;  // 00593DD2 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00593DD6 push edx
    c.eax = c.esp + 0x18u;  // 00593DD7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00593DDB push eax
    c.ecx = c.ecx + 0xD54u;  // 00593DDC add ecx, 0xD54
    W32(c.esp + 0x20u, 0xDu);  // 00593DE2 mov dword ptr [esp+0x20], 0x0D
    W32(c.esp + 0x1Cu, c.edi);  // 00593DEA mov [esp+0x1C], edi
    CallAt(c, 0x005B63E0, 0x00593DF3);  // 00593DEE call 0x005B63E0
    c.ecx = c.eax;  // 00593DF3 mov ecx, eax
    CallAt(c, 0x00461230, 0x00593DFA);  // 00593DF5 call 0x00461230
    c.ecx = c.eax;  // 00593DFA mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593E01);  // 00593DFC call 0x0011DD20
    Push(c, 0x806E7Cu);  // 00593E01 push 0x806E7C
    c.ecx = c.esp + 0x18u;  // 00593E06 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00593E0A push ecx
    c.ecx = R32(0x921E54u);  // 00593E0B mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00593E11 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00593E15 push edx
    c.ecx = c.ecx + 0xD54u;  // 00593E16 add ecx, 0xD54
    W32(c.esp + 0x20u, 0xEu);  // 00593E1C mov dword ptr [esp+0x20], 0x0E
    W32(c.esp + 0x1Cu, c.edi);  // 00593E24 mov [esp+0x1C], edi
    CallAt(c, 0x005B63E0, 0x00593E2D);  // 00593E28 call 0x005B63E0
    c.ecx = c.eax;  // 00593E2D mov ecx, eax
    CallAt(c, 0x00461230, 0x00593E34);  // 00593E2F call 0x00461230
    c.ecx = c.eax;  // 00593E34 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593E3B);  // 00593E36 call 0x0011DD20
    Push(c, 0x806E60u);  // 00593E3B push 0x806E60
    c.eax = c.esp + 0x18u;  // 00593E40 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00593E44 push eax
    c.ecx = c.esp + 0x18u;  // 00593E45 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00593E49 push ecx
    c.ecx = R32(0x921E54u);  // 00593E4A mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00593E50 add ecx, 0xD54
    W32(c.esp + 0x20u, 0xFu);  // 00593E56 mov dword ptr [esp+0x20], 0x0F
    W32(c.esp + 0x1Cu, c.edi);  // 00593E5E mov [esp+0x1C], edi
    CallAt(c, 0x005B63E0, 0x00593E67);  // 00593E62 call 0x005B63E0
    c.ecx = c.eax;  // 00593E67 mov ecx, eax
    CallAt(c, 0x00461230, 0x00593E6E);  // 00593E69 call 0x00461230
    c.ecx = c.eax;  // 00593E6E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593E75);  // 00593E70 call 0x0011DD20
    W32(c.esp + 0x14u, 0x10u);  // 00593E75 mov dword ptr [esp+0x14], 0x10
    W32(c.esp + 0x10u, c.edi);  // 00593E7D mov [esp+0x10], edi
    Push(c, 0x806E44u);  // 00593E81 push 0x806E44
    c.ecx = R32(0x921E54u);  // 00593E86 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00593E8C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00593E90 push edx
    c.eax = c.esp + 0x18u;  // 00593E91 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00593E95 push eax
    c.ecx = c.ecx + 0xD54u;  // 00593E96 add ecx, 0xD54
    CallAt(c, 0x005B63E0, 0x00593EA1);  // 00593E9C call 0x005B63E0
    c.ecx = c.eax;  // 00593EA1 mov ecx, eax
    CallAt(c, 0x00461230, 0x00593EA8);  // 00593EA3 call 0x00461230
    c.ecx = c.eax;  // 00593EA8 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593EAF);  // 00593EAA call 0x0011DD20
    Push(c, 0x806E28u);  // 00593EAF push 0x806E28
    c.ecx = c.esp + 0x18u;  // 00593EB4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00593EB8 push ecx
    c.ecx = R32(0x921E54u);  // 00593EB9 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00593EBF lea edx, [esp+0x18]
    Push(c, c.edx);  // 00593EC3 push edx
    c.ecx = c.ecx + 0xD54u;  // 00593EC4 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x11u);  // 00593ECA mov dword ptr [esp+0x20], 0x11
    W32(c.esp + 0x1Cu, c.edi);  // 00593ED2 mov [esp+0x1C], edi
    CallAt(c, 0x005B63E0, 0x00593EDB);  // 00593ED6 call 0x005B63E0
    c.ecx = c.eax;  // 00593EDB mov ecx, eax
    CallAt(c, 0x00461230, 0x00593EE2);  // 00593EDD call 0x00461230
    c.ecx = c.eax;  // 00593EE2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593EE9);  // 00593EE4 call 0x0011DD20
    Push(c, 0x806E0Cu);  // 00593EE9 push 0x806E0C
    c.eax = c.esp + 0x18u;  // 00593EEE lea eax, [esp+0x18]
    Push(c, c.eax);  // 00593EF2 push eax
    c.ecx = c.esp + 0x18u;  // 00593EF3 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00593EF7 push ecx
    c.ecx = R32(0x921E54u);  // 00593EF8 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00593EFE add ecx, 0xD54
    W32(c.esp + 0x20u, 0x12u);  // 00593F04 mov dword ptr [esp+0x20], 0x12
    W32(c.esp + 0x1Cu, c.edi);  // 00593F0C mov [esp+0x1C], edi
    CallAt(c, 0x005B63E0, 0x00593F15);  // 00593F10 call 0x005B63E0
    c.ecx = c.eax;  // 00593F15 mov ecx, eax
    CallAt(c, 0x00461230, 0x00593F1C);  // 00593F17 call 0x00461230
    c.ecx = c.eax;  // 00593F1C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593F23);  // 00593F1E call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00593F23 mov ecx, [0x00921E54]
    Push(c, 0x806DF0u);  // 00593F29 push 0x806DF0
    c.edx = c.esp + 0x18u;  // 00593F2E lea edx, [esp+0x18]
    Push(c, c.edx);  // 00593F32 push edx
    c.eax = c.esp + 0x18u;  // 00593F33 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00593F37 push eax
    c.ecx = c.ecx + 0xD54u;  // 00593F38 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x13u);  // 00593F3E mov dword ptr [esp+0x20], 0x13
    W32(c.esp + 0x1Cu, c.edi);  // 00593F46 mov [esp+0x1C], edi
    CallAt(c, 0x005B63E0, 0x00593F4F);  // 00593F4A call 0x005B63E0
    c.ecx = c.eax;  // 00593F4F mov ecx, eax
    CallAt(c, 0x00461230, 0x00593F56);  // 00593F51 call 0x00461230
    c.ecx = c.eax;  // 00593F56 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593F5D);  // 00593F58 call 0x0011DD20
    Push(c, 0x806DD4u);  // 00593F5D push 0x806DD4
    c.ecx = c.esp + 0x18u;  // 00593F62 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00593F66 push ecx
    c.ecx = R32(0x921E54u);  // 00593F67 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00593F6D lea edx, [esp+0x18]
    Push(c, c.edx);  // 00593F71 push edx
    c.ecx = c.ecx + 0xD54u;  // 00593F72 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x14u);  // 00593F78 mov dword ptr [esp+0x20], 0x14
    W32(c.esp + 0x1Cu, c.edi);  // 00593F80 mov [esp+0x1C], edi
    CallAt(c, 0x005B63E0, 0x00593F89);  // 00593F84 call 0x005B63E0
    c.ecx = c.eax;  // 00593F89 mov ecx, eax
    CallAt(c, 0x00461230, 0x00593F90);  // 00593F8B call 0x00461230
    c.ecx = c.eax;  // 00593F90 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593F97);  // 00593F92 call 0x0011DD20
    Push(c, 0x806DB8u);  // 00593F97 push 0x806DB8
    c.eax = c.esp + 0x18u;  // 00593F9C lea eax, [esp+0x18]
    Push(c, c.eax);  // 00593FA0 push eax
    c.ecx = c.esp + 0x18u;  // 00593FA1 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00593FA5 push ecx
    c.ecx = R32(0x921E54u);  // 00593FA6 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00593FAC add ecx, 0xD54
    W32(c.esp + 0x20u, 0x15u);  // 00593FB2 mov dword ptr [esp+0x20], 0x15
    W32(c.esp + 0x1Cu, c.edi);  // 00593FBA mov [esp+0x1C], edi
    CallAt(c, 0x005B63E0, 0x00593FC3);  // 00593FBE call 0x005B63E0
    c.ecx = c.eax;  // 00593FC3 mov ecx, eax
    CallAt(c, 0x00461230, 0x00593FCA);  // 00593FC5 call 0x00461230
    c.ecx = c.eax;  // 00593FCA mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00593FD1);  // 00593FCC call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00593FD1 mov ecx, [0x00921E54]
    Push(c, 0x806D9Cu);  // 00593FD7 push 0x806D9C
    c.edx = c.esp + 0x18u;  // 00593FDC lea edx, [esp+0x18]
    Push(c, c.edx);  // 00593FE0 push edx
    c.eax = c.esp + 0x18u;  // 00593FE1 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00593FE5 push eax
    c.ecx = c.ecx + 0xD54u;  // 00593FE6 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x16u);  // 00593FEC mov dword ptr [esp+0x20], 0x16
    W32(c.esp + 0x1Cu, c.edi);  // 00593FF4 mov [esp+0x1C], edi
    CallAt(c, 0x005B63E0, 0x00593FFD);  // 00593FF8 call 0x005B63E0
    c.ecx = c.eax;  // 00593FFD mov ecx, eax
    CallAt(c, 0x00461230, 0x00594004);  // 00593FFF call 0x00461230
    c.ecx = c.eax;  // 00594004 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059400B);  // 00594006 call 0x0011DD20
    Push(c, 0x806D80u);  // 0059400B push 0x806D80
    c.ecx = c.esp + 0x18u;  // 00594010 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594014 push ecx
    c.ecx = R32(0x921E54u);  // 00594015 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 0059401B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0059401F push edx
    c.ecx = c.ecx + 0xD54u;  // 00594020 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x1u);  // 00594026 mov dword ptr [esp+0x20], 0x01
    W32(c.esp + 0x1Cu, c.esi);  // 0059402E mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00594037);  // 00594032 call 0x005B63E0
    c.ecx = c.eax;  // 00594037 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059403E);  // 00594039 call 0x00461230
    c.ecx = c.eax;  // 0059403E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594045);  // 00594040 call 0x0011DD20
    Push(c, 0x806D64u);  // 00594045 push 0x806D64
    c.eax = c.esp + 0x18u;  // 0059404A lea eax, [esp+0x18]
    Push(c, c.eax);  // 0059404E push eax
    c.ecx = c.esp + 0x18u;  // 0059404F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594053 push ecx
    c.ecx = R32(0x921E54u);  // 00594054 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 0059405A add ecx, 0xD54
    W32(c.esp + 0x20u, 0x2u);  // 00594060 mov dword ptr [esp+0x20], 0x02
    W32(c.esp + 0x1Cu, c.esi);  // 00594068 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00594071);  // 0059406C call 0x005B63E0
    c.ecx = c.eax;  // 00594071 mov ecx, eax
    CallAt(c, 0x00461230, 0x00594078);  // 00594073 call 0x00461230
    c.ecx = c.eax;  // 00594078 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059407F);  // 0059407A call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 0059407F mov ecx, [0x00921E54]
    Push(c, 0x806D48u);  // 00594085 push 0x806D48
    c.edx = c.esp + 0x18u;  // 0059408A lea edx, [esp+0x18]
    Push(c, c.edx);  // 0059408E push edx
    c.eax = c.esp + 0x18u;  // 0059408F lea eax, [esp+0x18]
    Push(c, c.eax);  // 00594093 push eax
    c.ecx = c.ecx + 0xD54u;  // 00594094 add ecx, 0xD54
    W32(c.esp + 0x20u, c.edi);  // 0059409A mov [esp+0x20], edi
    W32(c.esp + 0x1Cu, c.esi);  // 0059409E mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x005940A7);  // 005940A2 call 0x005B63E0
    c.ecx = c.eax;  // 005940A7 mov ecx, eax
    CallAt(c, 0x00461230, 0x005940AE);  // 005940A9 call 0x00461230
    c.ecx = c.eax;  // 005940AE mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005940B5);  // 005940B0 call 0x0011DD20
    Push(c, 0x806D2Cu);  // 005940B5 push 0x806D2C
    c.ecx = c.esp + 0x18u;  // 005940BA lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005940BE push ecx
    c.ecx = R32(0x921E54u);  // 005940BF mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 005940C5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005940C9 push edx
    c.ecx = c.ecx + 0xD54u;  // 005940CA add ecx, 0xD54
    W32(c.esp + 0x20u, c.esi);  // 005940D0 mov [esp+0x20], esi
    W32(c.esp + 0x1Cu, c.esi);  // 005940D4 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x005940DD);  // 005940D8 call 0x005B63E0
    c.ecx = c.eax;  // 005940DD mov ecx, eax
    CallAt(c, 0x00461230, 0x005940E4);  // 005940DF call 0x00461230
    c.ecx = c.eax;  // 005940E4 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005940EB);  // 005940E6 call 0x0011DD20
    Push(c, 0x806D14u);  // 005940EB push 0x806D14
    c.eax = c.esp + 0x18u;  // 005940F0 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005940F4 push eax
    c.ecx = c.esp + 0x18u;  // 005940F5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005940F9 push ecx
    c.ecx = R32(0x921E54u);  // 005940FA mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00594100 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x5u);  // 00594106 mov dword ptr [esp+0x20], 0x05
    W32(c.esp + 0x1Cu, c.esi);  // 0059410E mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00594117);  // 00594112 call 0x005B63E0
    c.ecx = c.eax;  // 00594117 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059411E);  // 00594119 call 0x00461230
    c.ecx = c.eax;  // 0059411E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594125);  // 00594120 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00594125 mov ecx, [0x00921E54]
    Push(c, 0x806CF8u);  // 0059412B push 0x806CF8
    c.edx = c.esp + 0x18u;  // 00594130 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594134 push edx
    c.eax = c.esp + 0x18u;  // 00594135 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00594139 push eax
    c.ecx = c.ecx + 0xD54u;  // 0059413A add ecx, 0xD54
    W32(c.esp + 0x20u, 0x6u);  // 00594140 mov dword ptr [esp+0x20], 0x06
    W32(c.esp + 0x1Cu, c.esi);  // 00594148 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00594151);  // 0059414C call 0x005B63E0
    c.ecx = c.eax;  // 00594151 mov ecx, eax
    CallAt(c, 0x00461230, 0x00594158);  // 00594153 call 0x00461230
    c.ecx = c.eax;  // 00594158 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059415F);  // 0059415A call 0x0011DD20
    Push(c, 0x806CE0u);  // 0059415F push 0x806CE0
    c.ecx = c.esp + 0x18u;  // 00594164 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594168 push ecx
    c.ecx = R32(0x921E54u);  // 00594169 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 0059416F lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594173 push edx
    c.ecx = c.ecx + 0xD54u;  // 00594174 add ecx, 0xD54
    W32(c.esp + 0x20u, c.ebx);  // 0059417A mov [esp+0x20], ebx
    W32(c.esp + 0x1Cu, c.esi);  // 0059417E mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00594187);  // 00594182 call 0x005B63E0
    c.ecx = c.eax;  // 00594187 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059418E);  // 00594189 call 0x00461230
    c.ecx = c.eax;  // 0059418E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594195);  // 00594190 call 0x0011DD20
    Push(c, 0x806D14u);  // 00594195 push 0x806D14
    c.eax = c.esp + 0x18u;  // 0059419A lea eax, [esp+0x18]
    Push(c, c.eax);  // 0059419E push eax
    c.ecx = c.esp + 0x18u;  // 0059419F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005941A3 push ecx
    c.ecx = R32(0x921E54u);  // 005941A4 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 005941AA add ecx, 0xD54
    W32(c.esp + 0x20u, c.ebp);  // 005941B0 mov [esp+0x20], ebp
    W32(c.esp + 0x1Cu, c.esi);  // 005941B4 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x005941BD);  // 005941B8 call 0x005B63E0
    c.ecx = c.eax;  // 005941BD mov ecx, eax
    CallAt(c, 0x00461230, 0x005941C4);  // 005941BF call 0x00461230
    c.ecx = c.eax;  // 005941C4 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005941CB);  // 005941C6 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 005941CB mov ecx, [0x00921E54]
    Push(c, 0x806CC4u);  // 005941D1 push 0x806CC4
    c.edx = c.esp + 0x18u;  // 005941D6 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005941DA push edx
    c.eax = c.esp + 0x18u;  // 005941DB lea eax, [esp+0x18]
    Push(c, c.eax);  // 005941DF push eax
    c.ecx = c.ecx + 0xD54u;  // 005941E0 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x9u);  // 005941E6 mov dword ptr [esp+0x20], 0x09
    W32(c.esp + 0x1Cu, c.esi);  // 005941EE mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x005941F7);  // 005941F2 call 0x005B63E0
    c.ecx = c.eax;  // 005941F7 mov ecx, eax
    CallAt(c, 0x00461230, 0x005941FE);  // 005941F9 call 0x00461230
    c.ecx = c.eax;  // 005941FE mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594205);  // 00594200 call 0x0011DD20
    Push(c, 0x806CA8u);  // 00594205 push 0x806CA8
    c.ecx = c.esp + 0x18u;  // 0059420A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0059420E push ecx
    c.ecx = R32(0x921E54u);  // 0059420F mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00594215 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594219 push edx
    c.ecx = c.ecx + 0xD54u;  // 0059421A add ecx, 0xD54
    W32(c.esp + 0x20u, 0xAu);  // 00594220 mov dword ptr [esp+0x20], 0x0A
    W32(c.esp + 0x1Cu, c.esi);  // 00594228 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00594231);  // 0059422C call 0x005B63E0
    c.ecx = c.eax;  // 00594231 mov ecx, eax
    CallAt(c, 0x00461230, 0x00594238);  // 00594233 call 0x00461230
    c.ecx = c.eax;  // 00594238 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059423F);  // 0059423A call 0x0011DD20
    Push(c, 0x806C8Cu);  // 0059423F push 0x806C8C
    c.eax = c.esp + 0x18u;  // 00594244 lea eax, [esp+0x18]
    c.ecx = c.esp + 0x14u;  // 00594248 lea ecx, [esp+0x14]
    Push(c, c.eax);  // 0059424C push eax
    Push(c, c.ecx);  // 0059424D push ecx
    c.ecx = R32(0x921E54u);  // 0059424E mov ecx, [0x00921E54]
    W32(c.esp + 0x20u, 0xBu);  // 00594254 mov dword ptr [esp+0x20], 0x0B
    W32(c.esp + 0x1Cu, c.esi);  // 0059425C mov [esp+0x1C], esi
    c.ecx = c.ecx + 0xD54u;  // 00594260 add ecx, 0xD54
    CallAt(c, 0x005B63E0, 0x0059426B);  // 00594266 call 0x005B63E0
    c.ecx = c.eax;  // 0059426B mov ecx, eax
    CallAt(c, 0x00461230, 0x00594272);  // 0059426D call 0x00461230
    c.ecx = c.eax;  // 00594272 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594279);  // 00594274 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00594279 mov ecx, [0x00921E54]
    Push(c, 0x806C70u);  // 0059427F push 0x806C70
    c.edx = c.esp + 0x18u;  // 00594284 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594288 push edx
    c.eax = c.esp + 0x18u;  // 00594289 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0059428D push eax
    c.ecx = c.ecx + 0xD54u;  // 0059428E add ecx, 0xD54
    W32(c.esp + 0x20u, 0xCu);  // 00594294 mov dword ptr [esp+0x20], 0x0C
    W32(c.esp + 0x1Cu, c.esi);  // 0059429C mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x005942A5);  // 005942A0 call 0x005B63E0
    c.ecx = c.eax;  // 005942A5 mov ecx, eax
    CallAt(c, 0x00461230, 0x005942AC);  // 005942A7 call 0x00461230
    c.ecx = c.eax;  // 005942AC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005942B3);  // 005942AE call 0x0011DD20
    Push(c, 0x806C54u);  // 005942B3 push 0x806C54
    c.ecx = c.esp + 0x18u;  // 005942B8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005942BC push ecx
    c.ecx = R32(0x921E54u);  // 005942BD mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 005942C3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005942C7 push edx
    c.ecx = c.ecx + 0xD54u;  // 005942C8 add ecx, 0xD54
    W32(c.esp + 0x20u, 0xDu);  // 005942CE mov dword ptr [esp+0x20], 0x0D
    W32(c.esp + 0x1Cu, c.esi);  // 005942D6 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x005942DF);  // 005942DA call 0x005B63E0
    c.ecx = c.eax;  // 005942DF mov ecx, eax
    CallAt(c, 0x00461230, 0x005942E6);  // 005942E1 call 0x00461230
    c.ecx = c.eax;  // 005942E6 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005942ED);  // 005942E8 call 0x0011DD20
    Push(c, 0x806C38u);  // 005942ED push 0x806C38
    c.eax = c.esp + 0x18u;  // 005942F2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005942F6 push eax
    c.ecx = c.esp + 0x18u;  // 005942F7 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005942FB push ecx
    c.ecx = R32(0x921E54u);  // 005942FC mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00594302 add ecx, 0xD54
    W32(c.esp + 0x20u, 0xEu);  // 00594308 mov dword ptr [esp+0x20], 0x0E
    W32(c.esp + 0x1Cu, c.esi);  // 00594310 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00594319);  // 00594314 call 0x005B63E0
    c.ecx = c.eax;  // 00594319 mov ecx, eax
    CallAt(c, 0x00461230, 0x00594320);  // 0059431B call 0x00461230
    c.ecx = c.eax;  // 00594320 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594327);  // 00594322 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00594327 mov ecx, [0x00921E54]
    Push(c, 0x806C1Cu);  // 0059432D push 0x806C1C
    c.edx = c.esp + 0x18u;  // 00594332 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594336 push edx
    c.eax = c.esp + 0x18u;  // 00594337 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0059433B push eax
    c.ecx = c.ecx + 0xD54u;  // 0059433C add ecx, 0xD54
    W32(c.esp + 0x20u, 0xFu);  // 00594342 mov dword ptr [esp+0x20], 0x0F
    W32(c.esp + 0x1Cu, c.esi);  // 0059434A mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00594353);  // 0059434E call 0x005B63E0
    c.ecx = c.eax;  // 00594353 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059435A);  // 00594355 call 0x00461230
    c.ecx = c.eax;  // 0059435A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594361);  // 0059435C call 0x0011DD20
    Push(c, 0x806C00u);  // 00594361 push 0x806C00
    c.ecx = c.esp + 0x18u;  // 00594366 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0059436A push ecx
    c.ecx = R32(0x921E54u);  // 0059436B mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00594371 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594375 push edx
    c.ecx = c.ecx + 0xD54u;  // 00594376 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x10u);  // 0059437C mov dword ptr [esp+0x20], 0x10
    W32(c.esp + 0x1Cu, c.esi);  // 00594384 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x0059438D);  // 00594388 call 0x005B63E0
    c.ecx = c.eax;  // 0059438D mov ecx, eax
    CallAt(c, 0x00461230, 0x00594394);  // 0059438F call 0x00461230
    c.ecx = c.eax;  // 00594394 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059439B);  // 00594396 call 0x0011DD20
    Push(c, 0x806BE4u);  // 0059439B push 0x806BE4
    c.eax = c.esp + 0x18u;  // 005943A0 lea eax, [esp+0x18]
    W32(c.esp + 0x18u, 0x11u);  // 005943A4 mov dword ptr [esp+0x18], 0x11
    W32(c.esp + 0x14u, c.esi);  // 005943AC mov [esp+0x14], esi
    Push(c, c.eax);  // 005943B0 push eax
    c.ecx = c.esp + 0x18u;  // 005943B1 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005943B5 push ecx
    c.ecx = R32(0x921E54u);  // 005943B6 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 005943BC add ecx, 0xD54
    CallAt(c, 0x005B63E0, 0x005943C7);  // 005943C2 call 0x005B63E0
    c.ecx = c.eax;  // 005943C7 mov ecx, eax
    CallAt(c, 0x00461230, 0x005943CE);  // 005943C9 call 0x00461230
    c.ecx = c.eax;  // 005943CE mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005943D5);  // 005943D0 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 005943D5 mov ecx, [0x00921E54]
    Push(c, 0x806BC8u);  // 005943DB push 0x806BC8
    c.edx = c.esp + 0x18u;  // 005943E0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005943E4 push edx
    c.eax = c.esp + 0x18u;  // 005943E5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005943E9 push eax
    c.ecx = c.ecx + 0xD54u;  // 005943EA add ecx, 0xD54
    W32(c.esp + 0x20u, 0x12u);  // 005943F0 mov dword ptr [esp+0x20], 0x12
    W32(c.esp + 0x1Cu, c.esi);  // 005943F8 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00594401);  // 005943FC call 0x005B63E0
    c.ecx = c.eax;  // 00594401 mov ecx, eax
    CallAt(c, 0x00461230, 0x00594408);  // 00594403 call 0x00461230
    c.ecx = c.eax;  // 00594408 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059440F);  // 0059440A call 0x0011DD20
    Push(c, 0x806BACu);  // 0059440F push 0x806BAC
    c.ecx = c.esp + 0x18u;  // 00594414 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594418 push ecx
    c.ecx = R32(0x921E54u);  // 00594419 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 0059441F lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594423 push edx
    c.ecx = c.ecx + 0xD54u;  // 00594424 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x13u);  // 0059442A mov dword ptr [esp+0x20], 0x13
    W32(c.esp + 0x1Cu, c.esi);  // 00594432 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x0059443B);  // 00594436 call 0x005B63E0
    c.ecx = c.eax;  // 0059443B mov ecx, eax
    CallAt(c, 0x00461230, 0x00594442);  // 0059443D call 0x00461230
    c.ecx = c.eax;  // 00594442 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594449);  // 00594444 call 0x0011DD20
    Push(c, 0x806B90u);  // 00594449 push 0x806B90
    c.eax = c.esp + 0x18u;  // 0059444E lea eax, [esp+0x18]
    Push(c, c.eax);  // 00594452 push eax
    c.ecx = c.esp + 0x18u;  // 00594453 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594457 push ecx
    c.ecx = R32(0x921E54u);  // 00594458 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 0059445E add ecx, 0xD54
    W32(c.esp + 0x20u, 0x14u);  // 00594464 mov dword ptr [esp+0x20], 0x14
    W32(c.esp + 0x1Cu, c.esi);  // 0059446C mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00594475);  // 00594470 call 0x005B63E0
    c.ecx = c.eax;  // 00594475 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059447C);  // 00594477 call 0x00461230
    c.ecx = c.eax;  // 0059447C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594483);  // 0059447E call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00594483 mov ecx, [0x00921E54]
    Push(c, 0x806B74u);  // 00594489 push 0x806B74
    c.edx = c.esp + 0x18u;  // 0059448E lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594492 push edx
    c.eax = c.esp + 0x18u;  // 00594493 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00594497 push eax
    c.ecx = c.ecx + 0xD54u;  // 00594498 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x15u);  // 0059449E mov dword ptr [esp+0x20], 0x15
    W32(c.esp + 0x1Cu, c.esi);  // 005944A6 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x005944AF);  // 005944AA call 0x005B63E0
    c.ecx = c.eax;  // 005944AF mov ecx, eax
    CallAt(c, 0x00461230, 0x005944B6);  // 005944B1 call 0x00461230
    c.ecx = c.eax;  // 005944B6 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005944BD);  // 005944B8 call 0x0011DD20
    Push(c, 0x806B58u);  // 005944BD push 0x806B58
    c.ecx = c.esp + 0x18u;  // 005944C2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005944C6 push ecx
    c.ecx = R32(0x921E54u);  // 005944C7 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 005944CD lea edx, [esp+0x18]
    Push(c, c.edx);  // 005944D1 push edx
    c.ecx = c.ecx + 0xD54u;  // 005944D2 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x16u);  // 005944D8 mov dword ptr [esp+0x20], 0x16
    W32(c.esp + 0x1Cu, c.esi);  // 005944E0 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x005944E9);  // 005944E4 call 0x005B63E0
    c.ecx = c.eax;  // 005944E9 mov ecx, eax
    CallAt(c, 0x00461230, 0x005944F0);  // 005944EB call 0x00461230
    c.ecx = c.eax;  // 005944F0 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005944F7);  // 005944F2 call 0x0011DD20
    W32(c.esp + 0x14u, 0x17u);  // 005944F7 mov dword ptr [esp+0x14], 0x17
    W32(c.esp + 0x10u, c.esi);  // 005944FF mov [esp+0x10], esi
    Push(c, 0x806B3Cu);  // 00594503 push 0x806B3C
    c.eax = c.esp + 0x18u;  // 00594508 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0059450C push eax
    c.ecx = c.esp + 0x18u;  // 0059450D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594511 push ecx
    c.ecx = R32(0x921E54u);  // 00594512 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00594518 add ecx, 0xD54
    CallAt(c, 0x005B63E0, 0x00594523);  // 0059451E call 0x005B63E0
    c.ecx = c.eax;  // 00594523 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059452A);  // 00594525 call 0x00461230
    c.ecx = c.eax;  // 0059452A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594531);  // 0059452C call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00594531 mov ecx, [0x00921E54]
    Push(c, 0x806B20u);  // 00594537 push 0x806B20
    c.edx = c.esp + 0x18u;  // 0059453C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594540 push edx
    c.eax = c.esp + 0x18u;  // 00594541 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00594545 push eax
    c.ecx = c.ecx + 0xD54u;  // 00594546 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x18u);  // 0059454C mov dword ptr [esp+0x20], 0x18
    W32(c.esp + 0x1Cu, c.esi);  // 00594554 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x0059455D);  // 00594558 call 0x005B63E0
    c.ecx = c.eax;  // 0059455D mov ecx, eax
    CallAt(c, 0x00461230, 0x00594564);  // 0059455F call 0x00461230
    c.ecx = c.eax;  // 00594564 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059456B);  // 00594566 call 0x0011DD20
    Push(c, 0x806B04u);  // 0059456B push 0x806B04
    c.ecx = c.esp + 0x18u;  // 00594570 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594574 push ecx
    c.ecx = R32(0x921E54u);  // 00594575 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 0059457B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0059457F push edx
    c.ecx = c.ecx + 0xD54u;  // 00594580 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x19u);  // 00594586 mov dword ptr [esp+0x20], 0x19
    W32(c.esp + 0x1Cu, c.esi);  // 0059458E mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00594597);  // 00594592 call 0x005B63E0
    c.ecx = c.eax;  // 00594597 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059459E);  // 00594599 call 0x00461230
    c.ecx = c.eax;  // 0059459E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005945A5);  // 005945A0 call 0x0011DD20
    Push(c, 0x806AE8u);  // 005945A5 push 0x806AE8
    c.eax = c.esp + 0x18u;  // 005945AA lea eax, [esp+0x18]
    Push(c, c.eax);  // 005945AE push eax
    c.ecx = c.esp + 0x18u;  // 005945AF lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005945B3 push ecx
    c.ecx = R32(0x921E54u);  // 005945B4 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 005945BA add ecx, 0xD54
    W32(c.esp + 0x20u, 0x1Au);  // 005945C0 mov dword ptr [esp+0x20], 0x1A
    W32(c.esp + 0x1Cu, c.esi);  // 005945C8 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x005945D1);  // 005945CC call 0x005B63E0
    c.ecx = c.eax;  // 005945D1 mov ecx, eax
    CallAt(c, 0x00461230, 0x005945D8);  // 005945D3 call 0x00461230
    c.ecx = c.eax;  // 005945D8 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005945DF);  // 005945DA call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 005945DF mov ecx, [0x00921E54]
    Push(c, 0x806ACCu);  // 005945E5 push 0x806ACC
    c.edx = c.esp + 0x18u;  // 005945EA lea edx, [esp+0x18]
    Push(c, c.edx);  // 005945EE push edx
    c.eax = c.esp + 0x18u;  // 005945EF lea eax, [esp+0x18]
    Push(c, c.eax);  // 005945F3 push eax
    c.ecx = c.ecx + 0xD54u;  // 005945F4 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x1Bu);  // 005945FA mov dword ptr [esp+0x20], 0x1B
    W32(c.esp + 0x1Cu, c.esi);  // 00594602 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x0059460B);  // 00594606 call 0x005B63E0
    c.ecx = c.eax;  // 0059460B mov ecx, eax
    CallAt(c, 0x00461230, 0x00594612);  // 0059460D call 0x00461230
    c.ecx = c.eax;  // 00594612 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594619);  // 00594614 call 0x0011DD20
    Push(c, 0x806AB0u);  // 00594619 push 0x806AB0
    c.ecx = c.esp + 0x18u;  // 0059461E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594622 push ecx
    c.ecx = R32(0x921E54u);  // 00594623 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00594629 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0059462D push edx
    c.ecx = c.ecx + 0xD54u;  // 0059462E add ecx, 0xD54
    W32(c.esp + 0x20u, 0x1Cu);  // 00594634 mov dword ptr [esp+0x20], 0x1C
    W32(c.esp + 0x1Cu, c.esi);  // 0059463C mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00594645);  // 00594640 call 0x005B63E0
    c.ecx = c.eax;  // 00594645 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059464C);  // 00594647 call 0x00461230
    c.ecx = c.eax;  // 0059464C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594653);  // 0059464E call 0x0011DD20
    Push(c, 0x806A94u);  // 00594653 push 0x806A94
    c.eax = c.esp + 0x18u;  // 00594658 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0059465C push eax
    c.ecx = c.esp + 0x18u;  // 0059465D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594661 push ecx
    c.ecx = R32(0x921E54u);  // 00594662 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00594668 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x1Du);  // 0059466E mov dword ptr [esp+0x20], 0x1D
    W32(c.esp + 0x1Cu, c.esi);  // 00594676 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x0059467F);  // 0059467A call 0x005B63E0
    c.ecx = c.eax;  // 0059467F mov ecx, eax
    CallAt(c, 0x00461230, 0x00594686);  // 00594681 call 0x00461230
    c.ecx = c.eax;  // 00594686 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059468D);  // 00594688 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 0059468D mov ecx, [0x00921E54]
    Push(c, 0x806A78u);  // 00594693 push 0x806A78
    c.edx = c.esp + 0x18u;  // 00594698 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0059469C push edx
    c.eax = c.esp + 0x18u;  // 0059469D lea eax, [esp+0x18]
    Push(c, c.eax);  // 005946A1 push eax
    c.ecx = c.ecx + 0xD54u;  // 005946A2 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x1Eu);  // 005946A8 mov dword ptr [esp+0x20], 0x1E
    W32(c.esp + 0x1Cu, c.esi);  // 005946B0 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x005946B9);  // 005946B4 call 0x005B63E0
    c.ecx = c.eax;  // 005946B9 mov ecx, eax
    CallAt(c, 0x00461230, 0x005946C0);  // 005946BB call 0x00461230
    c.ecx = c.eax;  // 005946C0 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005946C7);  // 005946C2 call 0x0011DD20
    Push(c, 0x806A5Cu);  // 005946C7 push 0x806A5C
    c.ecx = c.esp + 0x18u;  // 005946CC lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005946D0 push ecx
    c.ecx = R32(0x921E54u);  // 005946D1 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 005946D7 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005946DB push edx
    c.ecx = c.ecx + 0xD54u;  // 005946DC add ecx, 0xD54
    W32(c.esp + 0x20u, 0x1Fu);  // 005946E2 mov dword ptr [esp+0x20], 0x1F
    W32(c.esp + 0x1Cu, c.esi);  // 005946EA mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x005946F3);  // 005946EE call 0x005B63E0
    c.ecx = c.eax;  // 005946F3 mov ecx, eax
    CallAt(c, 0x00461230, 0x005946FA);  // 005946F5 call 0x00461230
    c.ecx = c.eax;  // 005946FA mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594701);  // 005946FC call 0x0011DD20
    Push(c, 0x806A40u);  // 00594701 push 0x806A40
    c.eax = c.esp + 0x18u;  // 00594706 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0059470A push eax
    c.ecx = c.esp + 0x18u;  // 0059470B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0059470F push ecx
    c.ecx = R32(0x921E54u);  // 00594710 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00594716 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x20u);  // 0059471C mov dword ptr [esp+0x20], 0x20
    W32(c.esp + 0x1Cu, c.esi);  // 00594724 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x0059472D);  // 00594728 call 0x005B63E0
    c.ecx = c.eax;  // 0059472D mov ecx, eax
    CallAt(c, 0x00461230, 0x00594734);  // 0059472F call 0x00461230
    c.ecx = c.eax;  // 00594734 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059473B);  // 00594736 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 0059473B mov ecx, [0x00921E54]
    Push(c, 0x806A24u);  // 00594741 push 0x806A24
    c.edx = c.esp + 0x18u;  // 00594746 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0059474A push edx
    c.eax = c.esp + 0x18u;  // 0059474B lea eax, [esp+0x18]
    Push(c, c.eax);  // 0059474F push eax
    c.ecx = c.ecx + 0xD54u;  // 00594750 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x21u);  // 00594756 mov dword ptr [esp+0x20], 0x21
    W32(c.esp + 0x1Cu, c.esi);  // 0059475E mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00594767);  // 00594762 call 0x005B63E0
    c.ecx = c.eax;  // 00594767 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059476E);  // 00594769 call 0x00461230
    c.ecx = c.eax;  // 0059476E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594775);  // 00594770 call 0x0011DD20
    Push(c, 0x806A08u);  // 00594775 push 0x806A08
    c.ecx = c.esp + 0x18u;  // 0059477A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0059477E push ecx
    c.ecx = R32(0x921E54u);  // 0059477F mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00594785 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594789 push edx
    c.ecx = c.ecx + 0xD54u;  // 0059478A add ecx, 0xD54
    W32(c.esp + 0x20u, 0x22u);  // 00594790 mov dword ptr [esp+0x20], 0x22
    W32(c.esp + 0x1Cu, c.esi);  // 00594798 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x005947A1);  // 0059479C call 0x005B63E0
    c.ecx = c.eax;  // 005947A1 mov ecx, eax
    CallAt(c, 0x00461230, 0x005947A8);  // 005947A3 call 0x00461230
    c.ecx = c.eax;  // 005947A8 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005947AF);  // 005947AA call 0x0011DD20
    Push(c, 0x8069ECu);  // 005947AF push 0x8069EC
    c.eax = c.esp + 0x18u;  // 005947B4 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005947B8 push eax
    c.ecx = c.esp + 0x18u;  // 005947B9 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005947BD push ecx
    c.ecx = R32(0x921E54u);  // 005947BE mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 005947C4 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x23u);  // 005947CA mov dword ptr [esp+0x20], 0x23
    W32(c.esp + 0x1Cu, c.esi);  // 005947D2 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x005947DB);  // 005947D6 call 0x005B63E0
    c.ecx = c.eax;  // 005947DB mov ecx, eax
    CallAt(c, 0x00461230, 0x005947E2);  // 005947DD call 0x00461230
    c.ecx = c.eax;  // 005947E2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005947E9);  // 005947E4 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 005947E9 mov ecx, [0x00921E54]
    Push(c, 0x8069D0u);  // 005947EF push 0x8069D0
    c.edx = c.esp + 0x18u;  // 005947F4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005947F8 push edx
    c.eax = c.esp + 0x18u;  // 005947F9 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005947FD push eax
    c.ecx = c.ecx + 0xD54u;  // 005947FE add ecx, 0xD54
    W32(c.esp + 0x20u, 0x24u);  // 00594804 mov dword ptr [esp+0x20], 0x24
    W32(c.esp + 0x1Cu, c.esi);  // 0059480C mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00594815);  // 00594810 call 0x005B63E0
    c.ecx = c.eax;  // 00594815 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059481C);  // 00594817 call 0x00461230
    c.ecx = c.eax;  // 0059481C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594823);  // 0059481E call 0x0011DD20
    Push(c, 0x8069B4u);  // 00594823 push 0x8069B4
    c.ecx = c.esp + 0x18u;  // 00594828 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0059482C push ecx
    c.ecx = R32(0x921E54u);  // 0059482D mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00594833 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594837 push edx
    c.ecx = c.ecx + 0xD54u;  // 00594838 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x25u);  // 0059483E mov dword ptr [esp+0x20], 0x25
    W32(c.esp + 0x1Cu, c.esi);  // 00594846 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x0059484F);  // 0059484A call 0x005B63E0
    c.ecx = c.eax;  // 0059484F mov ecx, eax
    CallAt(c, 0x00461230, 0x00594856);  // 00594851 call 0x00461230
    c.ecx = c.eax;  // 00594856 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059485D);  // 00594858 call 0x0011DD20
    Push(c, 0x806998u);  // 0059485D push 0x806998
    c.eax = c.esp + 0x18u;  // 00594862 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00594866 push eax
    c.ecx = c.esp + 0x18u;  // 00594867 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0059486B push ecx
    c.ecx = R32(0x921E54u);  // 0059486C mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00594872 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x26u);  // 00594878 mov dword ptr [esp+0x20], 0x26
    W32(c.esp + 0x1Cu, c.esi);  // 00594880 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00594889);  // 00594884 call 0x005B63E0
    c.ecx = c.eax;  // 00594889 mov ecx, eax
    CallAt(c, 0x00461230, 0x00594890);  // 0059488B call 0x00461230
    c.ecx = c.eax;  // 00594890 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594897);  // 00594892 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00594897 mov ecx, [0x00921E54]
    Push(c, 0x806984u);  // 0059489D push 0x806984
    c.edx = c.esp + 0x18u;  // 005948A2 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005948A6 push edx
    c.eax = c.esp + 0x18u;  // 005948A7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005948AB push eax
    c.ecx = c.ecx + 0xD54u;  // 005948AC add ecx, 0xD54
    W32(c.esp + 0x20u, 0x27u);  // 005948B2 mov dword ptr [esp+0x20], 0x27
    W32(c.esp + 0x1Cu, c.esi);  // 005948BA mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x005948C3);  // 005948BE call 0x005B63E0
    c.ecx = c.eax;  // 005948C3 mov ecx, eax
    CallAt(c, 0x00461230, 0x005948CA);  // 005948C5 call 0x00461230
    c.ecx = c.eax;  // 005948CA mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005948D1);  // 005948CC call 0x0011DD20
    Push(c, 0x806970u);  // 005948D1 push 0x806970
    c.ecx = c.esp + 0x18u;  // 005948D6 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005948DA push ecx
    c.edx = c.esp + 0x18u;  // 005948DB lea edx, [esp+0x18]
    W32(c.esp + 0x1Cu, 0x28u);  // 005948DF mov dword ptr [esp+0x1C], 0x28
    W32(c.esp + 0x18u, c.esi);  // 005948E7 mov [esp+0x18], esi
    Push(c, c.edx);  // 005948EB push edx
    c.ecx = R32(0x921E54u);  // 005948EC mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 005948F2 add ecx, 0xD54
    CallAt(c, 0x005B63E0, 0x005948FD);  // 005948F8 call 0x005B63E0
    c.ecx = c.eax;  // 005948FD mov ecx, eax
    CallAt(c, 0x00461230, 0x00594904);  // 005948FF call 0x00461230
    c.ecx = c.eax;  // 00594904 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059490B);  // 00594906 call 0x0011DD20
    Push(c, 0x806954u);  // 0059490B push 0x806954
    c.eax = c.esp + 0x18u;  // 00594910 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00594914 push eax
    c.ecx = c.esp + 0x18u;  // 00594915 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594919 push ecx
    c.ecx = R32(0x921E54u);  // 0059491A mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00594920 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x29u);  // 00594926 mov dword ptr [esp+0x20], 0x29
    W32(c.esp + 0x1Cu, c.esi);  // 0059492E mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00594937);  // 00594932 call 0x005B63E0
    c.ecx = c.eax;  // 00594937 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059493E);  // 00594939 call 0x00461230
    c.ecx = c.eax;  // 0059493E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594945);  // 00594940 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00594945 mov ecx, [0x00921E54]
    Push(c, 0x806938u);  // 0059494B push 0x806938
    c.edx = c.esp + 0x18u;  // 00594950 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594954 push edx
    c.eax = c.esp + 0x18u;  // 00594955 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00594959 push eax
    c.ecx = c.ecx + 0xD54u;  // 0059495A add ecx, 0xD54
    W32(c.esp + 0x20u, 0x2Au);  // 00594960 mov dword ptr [esp+0x20], 0x2A
    W32(c.esp + 0x1Cu, c.esi);  // 00594968 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00594971);  // 0059496C call 0x005B63E0
    c.ecx = c.eax;  // 00594971 mov ecx, eax
    CallAt(c, 0x00461230, 0x00594978);  // 00594973 call 0x00461230
    c.ecx = c.eax;  // 00594978 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059497F);  // 0059497A call 0x0011DD20
    Push(c, 0x80691Cu);  // 0059497F push 0x80691C
    c.ecx = c.esp + 0x18u;  // 00594984 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594988 push ecx
    c.ecx = R32(0x921E54u);  // 00594989 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 0059498F lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594993 push edx
    c.ecx = c.ecx + 0xD54u;  // 00594994 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x2Bu);  // 0059499A mov dword ptr [esp+0x20], 0x2B
    W32(c.esp + 0x1Cu, c.esi);  // 005949A2 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x005949AB);  // 005949A6 call 0x005B63E0
    c.ecx = c.eax;  // 005949AB mov ecx, eax
    CallAt(c, 0x00461230, 0x005949B2);  // 005949AD call 0x00461230
    c.ecx = c.eax;  // 005949B2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005949B9);  // 005949B4 call 0x0011DD20
    Push(c, 0x806900u);  // 005949B9 push 0x806900
    c.eax = c.esp + 0x18u;  // 005949BE lea eax, [esp+0x18]
    Push(c, c.eax);  // 005949C2 push eax
    c.ecx = c.esp + 0x18u;  // 005949C3 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005949C7 push ecx
    c.ecx = R32(0x921E54u);  // 005949C8 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 005949CE add ecx, 0xD54
    W32(c.esp + 0x20u, 0x2Cu);  // 005949D4 mov dword ptr [esp+0x20], 0x2C
    W32(c.esp + 0x1Cu, c.esi);  // 005949DC mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x005949E5);  // 005949E0 call 0x005B63E0
    c.ecx = c.eax;  // 005949E5 mov ecx, eax
    CallAt(c, 0x00461230, 0x005949EC);  // 005949E7 call 0x00461230
    c.ecx = c.eax;  // 005949EC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005949F3);  // 005949EE call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 005949F3 mov ecx, [0x00921E54]
    Push(c, 0x8068E4u);  // 005949F9 push 0x8068E4
    c.edx = c.esp + 0x18u;  // 005949FE lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594A02 push edx
    c.eax = c.esp + 0x18u;  // 00594A03 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00594A07 push eax
    c.ecx = c.ecx + 0xD54u;  // 00594A08 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x2Du);  // 00594A0E mov dword ptr [esp+0x20], 0x2D
    W32(c.esp + 0x1Cu, c.esi);  // 00594A16 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00594A1F);  // 00594A1A call 0x005B63E0
    c.ecx = c.eax;  // 00594A1F mov ecx, eax
    CallAt(c, 0x00461230, 0x00594A26);  // 00594A21 call 0x00461230
    c.ecx = c.eax;  // 00594A26 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594A2D);  // 00594A28 call 0x0011DD20
    W32(c.esp + 0x14u, 0x2Eu);  // 00594A2D mov dword ptr [esp+0x14], 0x2E
    W32(c.esp + 0x10u, c.esi);  // 00594A35 mov [esp+0x10], esi
    Push(c, 0x8068C8u);  // 00594A39 push 0x8068C8
    c.ecx = c.esp + 0x18u;  // 00594A3E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594A42 push ecx
    c.ecx = R32(0x921E54u);  // 00594A43 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00594A49 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594A4D push edx
    c.ecx = c.ecx + 0xD54u;  // 00594A4E add ecx, 0xD54
    CallAt(c, 0x005B63E0, 0x00594A59);  // 00594A54 call 0x005B63E0
    c.ecx = c.eax;  // 00594A59 mov ecx, eax
    CallAt(c, 0x00461230, 0x00594A60);  // 00594A5B call 0x00461230
    c.ecx = c.eax;  // 00594A60 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594A67);  // 00594A62 call 0x0011DD20
    Push(c, 0x8068ACu);  // 00594A67 push 0x8068AC
    c.eax = c.esp + 0x18u;  // 00594A6C lea eax, [esp+0x18]
    Push(c, c.eax);  // 00594A70 push eax
    c.ecx = c.esp + 0x18u;  // 00594A71 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594A75 push ecx
    c.ecx = R32(0x921E54u);  // 00594A76 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00594A7C add ecx, 0xD54
    W32(c.esp + 0x20u, 0x2Fu);  // 00594A82 mov dword ptr [esp+0x20], 0x2F
    W32(c.esp + 0x1Cu, c.esi);  // 00594A8A mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00594A93);  // 00594A8E call 0x005B63E0
    c.ecx = c.eax;  // 00594A93 mov ecx, eax
    CallAt(c, 0x00461230, 0x00594A9A);  // 00594A95 call 0x00461230
    c.ecx = c.eax;  // 00594A9A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594AA1);  // 00594A9C call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00594AA1 mov ecx, [0x00921E54]
    Push(c, 0x806890u);  // 00594AA7 push 0x806890
    c.edx = c.esp + 0x18u;  // 00594AAC lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594AB0 push edx
    c.eax = c.esp + 0x18u;  // 00594AB1 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00594AB5 push eax
    c.ecx = c.ecx + 0xD54u;  // 00594AB6 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x30u);  // 00594ABC mov dword ptr [esp+0x20], 0x30
    W32(c.esp + 0x1Cu, c.esi);  // 00594AC4 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00594ACD);  // 00594AC8 call 0x005B63E0
    c.ecx = c.eax;  // 00594ACD mov ecx, eax
    CallAt(c, 0x00461230, 0x00594AD4);  // 00594ACF call 0x00461230
    c.ecx = c.eax;  // 00594AD4 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594ADB);  // 00594AD6 call 0x0011DD20
    Push(c, 0x806874u);  // 00594ADB push 0x806874
    c.ecx = c.esp + 0x18u;  // 00594AE0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594AE4 push ecx
    c.ecx = R32(0x921E54u);  // 00594AE5 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00594AEB lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594AEF push edx
    c.ecx = c.ecx + 0xD54u;  // 00594AF0 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x31u);  // 00594AF6 mov dword ptr [esp+0x20], 0x31
    W32(c.esp + 0x1Cu, c.esi);  // 00594AFE mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00594B07);  // 00594B02 call 0x005B63E0
    c.ecx = c.eax;  // 00594B07 mov ecx, eax
    CallAt(c, 0x00461230, 0x00594B0E);  // 00594B09 call 0x00461230
    c.ecx = c.eax;  // 00594B0E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594B15);  // 00594B10 call 0x0011DD20
    Push(c, 0x806858u);  // 00594B15 push 0x806858
    c.eax = c.esp + 0x18u;  // 00594B1A lea eax, [esp+0x18]
    Push(c, c.eax);  // 00594B1E push eax
    c.ecx = c.esp + 0x18u;  // 00594B1F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594B23 push ecx
    c.ecx = R32(0x921E54u);  // 00594B24 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00594B2A add ecx, 0xD54
    W32(c.esp + 0x20u, 0x32u);  // 00594B30 mov dword ptr [esp+0x20], 0x32
    W32(c.esp + 0x1Cu, c.esi);  // 00594B38 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00594B41);  // 00594B3C call 0x005B63E0
    c.ecx = c.eax;  // 00594B41 mov ecx, eax
    CallAt(c, 0x00461230, 0x00594B48);  // 00594B43 call 0x00461230
    c.ecx = c.eax;  // 00594B48 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594B4F);  // 00594B4A call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00594B4F mov ecx, [0x00921E54]
    Push(c, 0x80683Cu);  // 00594B55 push 0x80683C
    c.edx = c.esp + 0x18u;  // 00594B5A lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594B5E push edx
    c.eax = c.esp + 0x18u;  // 00594B5F lea eax, [esp+0x18]
    Push(c, c.eax);  // 00594B63 push eax
    c.ecx = c.ecx + 0xD54u;  // 00594B64 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x33u);  // 00594B6A mov dword ptr [esp+0x20], 0x33
    W32(c.esp + 0x1Cu, c.esi);  // 00594B72 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00594B7B);  // 00594B76 call 0x005B63E0
    c.ecx = c.eax;  // 00594B7B mov ecx, eax
    CallAt(c, 0x00461230, 0x00594B82);  // 00594B7D call 0x00461230
    c.ecx = c.eax;  // 00594B82 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594B89);  // 00594B84 call 0x0011DD20
    W32(c.esp + 0x14u, 0x34u);  // 00594B89 mov dword ptr [esp+0x14], 0x34
    Push(c, 0x806820u);  // 00594B91 push 0x806820
    c.ecx = c.esp + 0x18u;  // 00594B96 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594B9A push ecx
    c.ecx = R32(0x921E54u);  // 00594B9B mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00594BA1 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594BA5 push edx
    c.ecx = c.ecx + 0xD54u;  // 00594BA6 add ecx, 0xD54
    W32(c.esp + 0x1Cu, c.esi);  // 00594BAC mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00594BB5);  // 00594BB0 call 0x005B63E0
    c.ecx = c.eax;  // 00594BB5 mov ecx, eax
    CallAt(c, 0x00461230, 0x00594BBC);  // 00594BB7 call 0x00461230
    c.ecx = c.eax;  // 00594BBC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594BC3);  // 00594BBE call 0x0011DD20
    Push(c, 0x806804u);  // 00594BC3 push 0x806804
    c.eax = c.esp + 0x18u;  // 00594BC8 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00594BCC push eax
    c.ecx = c.esp + 0x18u;  // 00594BCD lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594BD1 push ecx
    c.ecx = R32(0x921E54u);  // 00594BD2 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00594BD8 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x35u);  // 00594BDE mov dword ptr [esp+0x20], 0x35
    W32(c.esp + 0x1Cu, c.esi);  // 00594BE6 mov [esp+0x1C], esi
    CallAt(c, 0x005B63E0, 0x00594BEF);  // 00594BEA call 0x005B63E0
    c.ecx = c.eax;  // 00594BEF mov ecx, eax
    CallAt(c, 0x00461230, 0x00594BF6);  // 00594BF1 call 0x00461230
    c.ecx = c.eax;  // 00594BF6 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594BFD);  // 00594BF8 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00594BFD mov ecx, [0x00921E54]
    Push(c, 0x8067E8u);  // 00594C03 push 0x8067E8
    c.edx = c.esp + 0x18u;  // 00594C08 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594C0C push edx
    c.eax = c.esp + 0x18u;  // 00594C0D lea eax, [esp+0x18]
    Push(c, c.eax);  // 00594C11 push eax
    c.ecx = c.ecx + 0xD54u;  // 00594C12 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x1u);  // 00594C18 mov dword ptr [esp+0x20], 0x01
    W32(c.esp + 0x1Cu, 0x5u);  // 00594C20 mov dword ptr [esp+0x1C], 0x05
    CallAt(c, 0x005B63E0, 0x00594C2D);  // 00594C28 call 0x005B63E0
    c.ecx = c.eax;  // 00594C2D mov ecx, eax
    CallAt(c, 0x00461230, 0x00594C34);  // 00594C2F call 0x00461230
    c.ecx = c.eax;  // 00594C34 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594C3B);  // 00594C36 call 0x0011DD20
    Push(c, 0x8067CCu);  // 00594C3B push 0x8067CC
    c.ecx = c.esp + 0x18u;  // 00594C40 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594C44 push ecx
    c.ecx = R32(0x921E54u);  // 00594C45 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00594C4B lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594C4F push edx
    c.ecx = c.ecx + 0xD54u;  // 00594C50 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x2u);  // 00594C56 mov dword ptr [esp+0x20], 0x02
    W32(c.esp + 0x1Cu, 0x5u);  // 00594C5E mov dword ptr [esp+0x1C], 0x05
    CallAt(c, 0x005B63E0, 0x00594C6B);  // 00594C66 call 0x005B63E0
    c.ecx = c.eax;  // 00594C6B mov ecx, eax
    CallAt(c, 0x00461230, 0x00594C72);  // 00594C6D call 0x00461230
    c.ecx = c.eax;  // 00594C72 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594C79);  // 00594C74 call 0x0011DD20
    Push(c, 0x8067B0u);  // 00594C79 push 0x8067B0
    c.eax = c.esp + 0x18u;  // 00594C7E lea eax, [esp+0x18]
    Push(c, c.eax);  // 00594C82 push eax
    c.ecx = c.esp + 0x18u;  // 00594C83 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594C87 push ecx
    c.ecx = R32(0x921E54u);  // 00594C88 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00594C8E add ecx, 0xD54
    W32(c.esp + 0x20u, c.edi);  // 00594C94 mov [esp+0x20], edi
    W32(c.esp + 0x1Cu, 0x5u);  // 00594C98 mov dword ptr [esp+0x1C], 0x05
    CallAt(c, 0x005B63E0, 0x00594CA5);  // 00594CA0 call 0x005B63E0
    c.ecx = c.eax;  // 00594CA5 mov ecx, eax
    CallAt(c, 0x00461230, 0x00594CAC);  // 00594CA7 call 0x00461230
    c.ecx = c.eax;  // 00594CAC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594CB3);  // 00594CAE call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00594CB3 mov ecx, [0x00921E54]
    Push(c, 0x806798u);  // 00594CB9 push 0x806798
    c.edx = c.esp + 0x18u;  // 00594CBE lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594CC2 push edx
    c.eax = c.esp + 0x18u;  // 00594CC3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00594CC7 push eax
    c.ecx = c.ecx + 0xD54u;  // 00594CC8 add ecx, 0xD54
    W32(c.esp + 0x20u, c.esi);  // 00594CCE mov [esp+0x20], esi
    W32(c.esp + 0x1Cu, 0x5u);  // 00594CD2 mov dword ptr [esp+0x1C], 0x05
    CallAt(c, 0x005B63E0, 0x00594CDF);  // 00594CDA call 0x005B63E0
    c.ecx = c.eax;  // 00594CDF mov ecx, eax
    CallAt(c, 0x00461230, 0x00594CE6);  // 00594CE1 call 0x00461230
    c.ecx = c.eax;  // 00594CE6 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594CED);  // 00594CE8 call 0x0011DD20
    Push(c, 0x806780u);  // 00594CED push 0x806780
    c.ecx = c.esp + 0x18u;  // 00594CF2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594CF6 push ecx
    c.ecx = R32(0x921E54u);  // 00594CF7 mov ecx, [0x00921E54]
    c.eax = 0x5u;  // 00594CFD mov eax, 0x05
    c.edx = c.esp + 0x18u;  // 00594D02 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594D06 push edx
    c.ecx = c.ecx + 0xD54u;  // 00594D07 add ecx, 0xD54
    W32(c.esp + 0x20u, c.eax);  // 00594D0D mov [esp+0x20], eax
    W32(c.esp + 0x1Cu, c.eax);  // 00594D11 mov [esp+0x1C], eax
    CallAt(c, 0x005B63E0, 0x00594D1A);  // 00594D15 call 0x005B63E0
    c.ecx = c.eax;  // 00594D1A mov ecx, eax
    CallAt(c, 0x00461230, 0x00594D21);  // 00594D1C call 0x00461230
    c.ecx = c.eax;  // 00594D21 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594D28);  // 00594D23 call 0x0011DD20
    Push(c, 0x806764u);  // 00594D28 push 0x806764
    c.eax = c.esp + 0x18u;  // 00594D2D lea eax, [esp+0x18]
    Push(c, c.eax);  // 00594D31 push eax
    c.ecx = c.esp + 0x18u;  // 00594D32 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594D36 push ecx
    c.ecx = R32(0x921E54u);  // 00594D37 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00594D3D add ecx, 0xD54
    W32(c.esp + 0x20u, 0x6u);  // 00594D43 mov dword ptr [esp+0x20], 0x06
    W32(c.esp + 0x1Cu, 0x5u);  // 00594D4B mov dword ptr [esp+0x1C], 0x05
    CallAt(c, 0x005B63E0, 0x00594D58);  // 00594D53 call 0x005B63E0
    c.ecx = c.eax;  // 00594D58 mov ecx, eax
    CallAt(c, 0x00461230, 0x00594D5F);  // 00594D5A call 0x00461230
    c.ecx = c.eax;  // 00594D5F mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594D66);  // 00594D61 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00594D66 mov ecx, [0x00921E54]
    Push(c, 0x806748u);  // 00594D6C push 0x806748
    c.edx = c.esp + 0x18u;  // 00594D71 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594D75 push edx
    c.eax = c.esp + 0x18u;  // 00594D76 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00594D7A push eax
    c.ecx = c.ecx + 0xD54u;  // 00594D7B add ecx, 0xD54
    W32(c.esp + 0x20u, c.ebx);  // 00594D81 mov [esp+0x20], ebx
    W32(c.esp + 0x1Cu, 0x5u);  // 00594D85 mov dword ptr [esp+0x1C], 0x05
    CallAt(c, 0x005B63E0, 0x00594D92);  // 00594D8D call 0x005B63E0
    c.ecx = c.eax;  // 00594D92 mov ecx, eax
    CallAt(c, 0x00461230, 0x00594D99);  // 00594D94 call 0x00461230
    c.ecx = c.eax;  // 00594D99 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594DA0);  // 00594D9B call 0x0011DD20
    Push(c, 0x80672Cu);  // 00594DA0 push 0x80672C
    c.ecx = c.esp + 0x18u;  // 00594DA5 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594DA9 push ecx
    c.ecx = R32(0x921E54u);  // 00594DAA mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00594DB0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594DB4 push edx
    c.ecx = c.ecx + 0xD54u;  // 00594DB5 add ecx, 0xD54
    W32(c.esp + 0x20u, c.ebp);  // 00594DBB mov [esp+0x20], ebp
    W32(c.esp + 0x1Cu, 0x5u);  // 00594DBF mov dword ptr [esp+0x1C], 0x05
    CallAt(c, 0x005B63E0, 0x00594DCC);  // 00594DC7 call 0x005B63E0
    c.ecx = c.eax;  // 00594DCC mov ecx, eax
    CallAt(c, 0x00461230, 0x00594DD3);  // 00594DCE call 0x00461230
    c.ecx = c.eax;  // 00594DD3 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594DDA);  // 00594DD5 call 0x0011DD20
    Push(c, 0x806710u);  // 00594DDA push 0x806710
    c.eax = c.esp + 0x18u;  // 00594DDF lea eax, [esp+0x18]
    Push(c, c.eax);  // 00594DE3 push eax
    c.ecx = c.esp + 0x18u;  // 00594DE4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594DE8 push ecx
    c.ecx = R32(0x921E54u);  // 00594DE9 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00594DEF add ecx, 0xD54
    W32(c.esp + 0x20u, 0x9u);  // 00594DF5 mov dword ptr [esp+0x20], 0x09
    W32(c.esp + 0x1Cu, 0x5u);  // 00594DFD mov dword ptr [esp+0x1C], 0x05
    CallAt(c, 0x005B63E0, 0x00594E0A);  // 00594E05 call 0x005B63E0
    c.ecx = c.eax;  // 00594E0A mov ecx, eax
    CallAt(c, 0x00461230, 0x00594E11);  // 00594E0C call 0x00461230
    c.ecx = c.eax;  // 00594E11 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594E18);  // 00594E13 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00594E18 mov ecx, [0x00921E54]
    Push(c, 0x8066F4u);  // 00594E1E push 0x8066F4
    c.edx = c.esp + 0x18u;  // 00594E23 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594E27 push edx
    c.eax = c.esp + 0x18u;  // 00594E28 lea eax, [esp+0x18]
    W32(c.esp + 0x1Cu, 0xAu);  // 00594E2C mov dword ptr [esp+0x1C], 0x0A
    W32(c.esp + 0x18u, 0x5u);  // 00594E34 mov dword ptr [esp+0x18], 0x05
    Push(c, c.eax);  // 00594E3C push eax
    c.ecx = c.ecx + 0xD54u;  // 00594E3D add ecx, 0xD54
    CallAt(c, 0x005B63E0, 0x00594E48);  // 00594E43 call 0x005B63E0
    c.ecx = c.eax;  // 00594E48 mov ecx, eax
    CallAt(c, 0x00461230, 0x00594E4F);  // 00594E4A call 0x00461230
    c.ecx = c.eax;  // 00594E4F mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594E56);  // 00594E51 call 0x0011DD20
    Push(c, 0x8066D8u);  // 00594E56 push 0x8066D8
    c.ecx = c.esp + 0x18u;  // 00594E5B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594E5F push ecx
    c.ecx = R32(0x921E54u);  // 00594E60 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00594E66 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594E6A push edx
    c.ecx = c.ecx + 0xD54u;  // 00594E6B add ecx, 0xD54
    W32(c.esp + 0x20u, 0x1u);  // 00594E71 mov dword ptr [esp+0x20], 0x01
    W32(c.esp + 0x1Cu, 0x6u);  // 00594E79 mov dword ptr [esp+0x1C], 0x06
    CallAt(c, 0x005B63E0, 0x00594E86);  // 00594E81 call 0x005B63E0
    c.ecx = c.eax;  // 00594E86 mov ecx, eax
    CallAt(c, 0x00461230, 0x00594E8D);  // 00594E88 call 0x00461230
    c.ecx = c.eax;  // 00594E8D mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594E94);  // 00594E8F call 0x0011DD20
    Push(c, 0x8066BCu);  // 00594E94 push 0x8066BC
    c.eax = c.esp + 0x18u;  // 00594E99 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00594E9D push eax
    c.ecx = c.esp + 0x18u;  // 00594E9E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594EA2 push ecx
    c.ecx = R32(0x921E54u);  // 00594EA3 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00594EA9 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x2u);  // 00594EAF mov dword ptr [esp+0x20], 0x02
    W32(c.esp + 0x1Cu, 0x6u);  // 00594EB7 mov dword ptr [esp+0x1C], 0x06
    CallAt(c, 0x005B63E0, 0x00594EC4);  // 00594EBF call 0x005B63E0
    c.ecx = c.eax;  // 00594EC4 mov ecx, eax
    CallAt(c, 0x00461230, 0x00594ECB);  // 00594EC6 call 0x00461230
    c.ecx = c.eax;  // 00594ECB mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594ED2);  // 00594ECD call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00594ED2 mov ecx, [0x00921E54]
    Push(c, 0x8066A0u);  // 00594ED8 push 0x8066A0
    c.edx = c.esp + 0x18u;  // 00594EDD lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594EE1 push edx
    c.eax = c.esp + 0x18u;  // 00594EE2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00594EE6 push eax
    c.ecx = c.ecx + 0xD54u;  // 00594EE7 add ecx, 0xD54
    W32(c.esp + 0x20u, c.edi);  // 00594EED mov [esp+0x20], edi
    W32(c.esp + 0x1Cu, 0x6u);  // 00594EF1 mov dword ptr [esp+0x1C], 0x06
    CallAt(c, 0x005B63E0, 0x00594EFE);  // 00594EF9 call 0x005B63E0
    c.ecx = c.eax;  // 00594EFE mov ecx, eax
    CallAt(c, 0x00461230, 0x00594F05);  // 00594F00 call 0x00461230
    c.ecx = c.eax;  // 00594F05 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594F0C);  // 00594F07 call 0x0011DD20
    Push(c, 0x806684u);  // 00594F0C push 0x806684
    c.ecx = c.esp + 0x18u;  // 00594F11 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594F15 push ecx
    c.ecx = R32(0x921E54u);  // 00594F16 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00594F1C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594F20 push edx
    c.ecx = c.ecx + 0xD54u;  // 00594F21 add ecx, 0xD54
    W32(c.esp + 0x20u, c.esi);  // 00594F27 mov [esp+0x20], esi
    W32(c.esp + 0x1Cu, 0x6u);  // 00594F2B mov dword ptr [esp+0x1C], 0x06
    CallAt(c, 0x005B63E0, 0x00594F38);  // 00594F33 call 0x005B63E0
    c.ecx = c.eax;  // 00594F38 mov ecx, eax
    CallAt(c, 0x00461230, 0x00594F3F);  // 00594F3A call 0x00461230
    c.ecx = c.eax;  // 00594F3F mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594F46);  // 00594F41 call 0x0011DD20
    Push(c, 0x806668u);  // 00594F46 push 0x806668
    c.eax = c.esp + 0x18u;  // 00594F4B lea eax, [esp+0x18]
    Push(c, c.eax);  // 00594F4F push eax
    c.ecx = c.esp + 0x18u;  // 00594F50 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594F54 push ecx
    c.ecx = R32(0x921E54u);  // 00594F55 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00594F5B add ecx, 0xD54
    W32(c.esp + 0x20u, 0x5u);  // 00594F61 mov dword ptr [esp+0x20], 0x05
    W32(c.esp + 0x1Cu, 0x6u);  // 00594F69 mov dword ptr [esp+0x1C], 0x06
    CallAt(c, 0x005B63E0, 0x00594F76);  // 00594F71 call 0x005B63E0
    c.ecx = c.eax;  // 00594F76 mov ecx, eax
    CallAt(c, 0x00461230, 0x00594F7D);  // 00594F78 call 0x00461230
    c.ecx = c.eax;  // 00594F7D mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594F84);  // 00594F7F call 0x0011DD20
    c.eax = 0x6u;  // 00594F84 mov eax, 0x06
    W32(c.esp + 0x14u, c.eax);  // 00594F89 mov [esp+0x14], eax
    W32(c.esp + 0x10u, c.eax);  // 00594F8D mov [esp+0x10], eax
    Push(c, 0x80664Cu);  // 00594F91 push 0x80664C
    c.edx = c.esp + 0x18u;  // 00594F96 lea edx, [esp+0x18]
    c.ecx = R32(0x921E54u);  // 00594F9A mov ecx, [0x00921E54]
    Push(c, c.edx);  // 00594FA0 push edx
    c.eax = c.esp + 0x18u;  // 00594FA1 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00594FA5 push eax
    c.ecx = c.ecx + 0xD54u;  // 00594FA6 add ecx, 0xD54
    CallAt(c, 0x005B63E0, 0x00594FB1);  // 00594FAC call 0x005B63E0
    c.ecx = c.eax;  // 00594FB1 mov ecx, eax
    CallAt(c, 0x00461230, 0x00594FB8);  // 00594FB3 call 0x00461230
    c.ecx = c.eax;  // 00594FB8 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594FBF);  // 00594FBA call 0x0011DD20
    Push(c, 0x806630u);  // 00594FBF push 0x806630
    c.ecx = c.esp + 0x18u;  // 00594FC4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00594FC8 push ecx
    c.ecx = R32(0x921E54u);  // 00594FC9 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00594FCF lea edx, [esp+0x18]
    Push(c, c.edx);  // 00594FD3 push edx
    c.ecx = c.ecx + 0xD54u;  // 00594FD4 add ecx, 0xD54
    W32(c.esp + 0x20u, c.ebx);  // 00594FDA mov [esp+0x20], ebx
    W32(c.esp + 0x1Cu, 0x6u);  // 00594FDE mov dword ptr [esp+0x1C], 0x06
    CallAt(c, 0x005B63E0, 0x00594FEB);  // 00594FE6 call 0x005B63E0
    c.ecx = c.eax;  // 00594FEB mov ecx, eax
    CallAt(c, 0x00461230, 0x00594FF2);  // 00594FED call 0x00461230
    c.ecx = c.eax;  // 00594FF2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00594FF9);  // 00594FF4 call 0x0011DD20
    Push(c, 0x806614u);  // 00594FF9 push 0x806614
    c.eax = c.esp + 0x18u;  // 00594FFE lea eax, [esp+0x18]
    Push(c, c.eax);  // 00595002 push eax
    c.ecx = c.esp + 0x18u;  // 00595003 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00595007 push ecx
    c.ecx = R32(0x921E54u);  // 00595008 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 0059500E add ecx, 0xD54
    W32(c.esp + 0x20u, 0x1u);  // 00595014 mov dword ptr [esp+0x20], 0x01
    W32(c.esp + 0x1Cu, c.ebx);  // 0059501C mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x00595025);  // 00595020 call 0x005B63E0
    c.ecx = c.eax;  // 00595025 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059502C);  // 00595027 call 0x00461230
    c.ecx = c.eax;  // 0059502C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00595033);  // 0059502E call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00595033 mov ecx, [0x00921E54]
    Push(c, 0x8065F8u);  // 00595039 push 0x8065F8
    c.edx = c.esp + 0x18u;  // 0059503E lea edx, [esp+0x18]
    Push(c, c.edx);  // 00595042 push edx
    c.eax = c.esp + 0x18u;  // 00595043 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00595047 push eax
    c.ecx = c.ecx + 0xD54u;  // 00595048 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x2u);  // 0059504E mov dword ptr [esp+0x20], 0x02
    W32(c.esp + 0x1Cu, c.ebx);  // 00595056 mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x0059505F);  // 0059505A call 0x005B63E0
    c.ecx = c.eax;  // 0059505F mov ecx, eax
    CallAt(c, 0x00461230, 0x00595066);  // 00595061 call 0x00461230
    c.ecx = c.eax;  // 00595066 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059506D);  // 00595068 call 0x0011DD20
    Push(c, 0x8065DCu);  // 0059506D push 0x8065DC
    c.ecx = c.esp + 0x18u;  // 00595072 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00595076 push ecx
    c.ecx = R32(0x921E54u);  // 00595077 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 0059507D lea edx, [esp+0x18]
    Push(c, c.edx);  // 00595081 push edx
    c.ecx = c.ecx + 0xD54u;  // 00595082 add ecx, 0xD54
    W32(c.esp + 0x20u, c.edi);  // 00595088 mov [esp+0x20], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 0059508C mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x00595095);  // 00595090 call 0x005B63E0
    c.ecx = c.eax;  // 00595095 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059509C);  // 00595097 call 0x00461230
    c.ecx = c.eax;  // 0059509C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005950A3);  // 0059509E call 0x0011DD20
    Push(c, 0x8065C4u);  // 005950A3 push 0x8065C4
    c.eax = c.esp + 0x18u;  // 005950A8 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005950AC push eax
    c.ecx = c.esp + 0x18u;  // 005950AD lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005950B1 push ecx
    c.ecx = R32(0x921E54u);  // 005950B2 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 005950B8 add ecx, 0xD54
    W32(c.esp + 0x20u, c.esi);  // 005950BE mov [esp+0x20], esi
    W32(c.esp + 0x1Cu, c.ebx);  // 005950C2 mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x005950CB);  // 005950C6 call 0x005B63E0
    c.ecx = c.eax;  // 005950CB mov ecx, eax
    CallAt(c, 0x00461230, 0x005950D2);  // 005950CD call 0x00461230
    c.ecx = c.eax;  // 005950D2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005950D9);  // 005950D4 call 0x0011DD20
    W32(c.esp + 0x14u, 0x5u);  // 005950D9 mov dword ptr [esp+0x14], 0x05
    c.ecx = R32(0x921E54u);  // 005950E1 mov ecx, [0x00921E54]
    Push(c, 0x8065A8u);  // 005950E7 push 0x8065A8
    c.edx = c.esp + 0x18u;  // 005950EC lea edx, [esp+0x18]
    Push(c, c.edx);  // 005950F0 push edx
    c.eax = c.esp + 0x18u;  // 005950F1 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005950F5 push eax
    c.ecx = c.ecx + 0xD54u;  // 005950F6 add ecx, 0xD54
    W32(c.esp + 0x1Cu, c.ebx);  // 005950FC mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x00595105);  // 00595100 call 0x005B63E0
    c.ecx = c.eax;  // 00595105 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059510C);  // 00595107 call 0x00461230
    c.ecx = c.eax;  // 0059510C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00595113);  // 0059510E call 0x0011DD20
    Push(c, 0x80658Cu);  // 00595113 push 0x80658C
    c.ecx = c.esp + 0x18u;  // 00595118 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0059511C push ecx
    c.ecx = R32(0x921E54u);  // 0059511D mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00595123 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00595127 push edx
    c.ecx = c.ecx + 0xD54u;  // 00595128 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x6u);  // 0059512E mov dword ptr [esp+0x20], 0x06
    W32(c.esp + 0x1Cu, c.ebx);  // 00595136 mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x0059513F);  // 0059513A call 0x005B63E0
    c.ecx = c.eax;  // 0059513F mov ecx, eax
    CallAt(c, 0x00461230, 0x00595146);  // 00595141 call 0x00461230
    c.ecx = c.eax;  // 00595146 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059514D);  // 00595148 call 0x0011DD20
    Push(c, 0x806570u);  // 0059514D push 0x806570
    c.eax = c.esp + 0x18u;  // 00595152 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00595156 push eax
    c.ecx = c.esp + 0x18u;  // 00595157 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0059515B push ecx
    c.ecx = R32(0x921E54u);  // 0059515C mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00595162 add ecx, 0xD54
    W32(c.esp + 0x20u, c.ebx);  // 00595168 mov [esp+0x20], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0059516C mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x00595175);  // 00595170 call 0x005B63E0
    c.ecx = c.eax;  // 00595175 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059517C);  // 00595177 call 0x00461230
    c.ecx = c.eax;  // 0059517C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00595183);  // 0059517E call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00595183 mov ecx, [0x00921E54]
    Push(c, 0x806554u);  // 00595189 push 0x806554
    c.edx = c.esp + 0x18u;  // 0059518E lea edx, [esp+0x18]
    Push(c, c.edx);  // 00595192 push edx
    c.eax = c.esp + 0x18u;  // 00595193 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00595197 push eax
    c.ecx = c.ecx + 0xD54u;  // 00595198 add ecx, 0xD54
    W32(c.esp + 0x20u, c.ebp);  // 0059519E mov [esp+0x20], ebp
    W32(c.esp + 0x1Cu, c.ebx);  // 005951A2 mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x005951AB);  // 005951A6 call 0x005B63E0
    c.ecx = c.eax;  // 005951AB mov ecx, eax
    CallAt(c, 0x00461230, 0x005951B2);  // 005951AD call 0x00461230
    c.ecx = c.eax;  // 005951B2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005951B9);  // 005951B4 call 0x0011DD20
    Push(c, 0x806538u);  // 005951B9 push 0x806538
    c.ecx = c.esp + 0x18u;  // 005951BE lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005951C2 push ecx
    c.ecx = R32(0x921E54u);  // 005951C3 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 005951C9 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005951CD push edx
    c.ecx = c.ecx + 0xD54u;  // 005951CE add ecx, 0xD54
    W32(c.esp + 0x20u, 0x9u);  // 005951D4 mov dword ptr [esp+0x20], 0x09
    W32(c.esp + 0x1Cu, c.ebx);  // 005951DC mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x005951E5);  // 005951E0 call 0x005B63E0
    c.ecx = c.eax;  // 005951E5 mov ecx, eax
    CallAt(c, 0x00461230, 0x005951EC);  // 005951E7 call 0x00461230
    c.ecx = c.eax;  // 005951EC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005951F3);  // 005951EE call 0x0011DD20
    Push(c, 0x80651Cu);  // 005951F3 push 0x80651C
    c.eax = c.esp + 0x18u;  // 005951F8 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005951FC push eax
    c.ecx = c.esp + 0x18u;  // 005951FD lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00595201 push ecx
    c.ecx = R32(0x921E54u);  // 00595202 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00595208 add ecx, 0xD54
    W32(c.esp + 0x20u, 0xAu);  // 0059520E mov dword ptr [esp+0x20], 0x0A
    W32(c.esp + 0x1Cu, c.ebx);  // 00595216 mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x0059521F);  // 0059521A call 0x005B63E0
    c.ecx = c.eax;  // 0059521F mov ecx, eax
    CallAt(c, 0x00461230, 0x00595226);  // 00595221 call 0x00461230
    c.ecx = c.eax;  // 00595226 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059522D);  // 00595228 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 0059522D mov ecx, [0x00921E54]
    Push(c, 0x806500u);  // 00595233 push 0x806500
    c.edx = c.esp + 0x18u;  // 00595238 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0059523C push edx
    c.eax = c.esp + 0x18u;  // 0059523D lea eax, [esp+0x18]
    Push(c, c.eax);  // 00595241 push eax
    c.ecx = c.ecx + 0xD54u;  // 00595242 add ecx, 0xD54
    W32(c.esp + 0x20u, 0xBu);  // 00595248 mov dword ptr [esp+0x20], 0x0B
    W32(c.esp + 0x1Cu, c.ebx);  // 00595250 mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x00595259);  // 00595254 call 0x005B63E0
    c.ecx = c.eax;  // 00595259 mov ecx, eax
    CallAt(c, 0x00461230, 0x00595260);  // 0059525B call 0x00461230
    c.ecx = c.eax;  // 00595260 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00595267);  // 00595262 call 0x0011DD20
    Push(c, 0x8064E4u);  // 00595267 push 0x8064E4
    c.ecx = c.esp + 0x18u;  // 0059526C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00595270 push ecx
    c.ecx = R32(0x921E54u);  // 00595271 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00595277 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0059527B push edx
    c.ecx = c.ecx + 0xD54u;  // 0059527C add ecx, 0xD54
    W32(c.esp + 0x20u, 0xCu);  // 00595282 mov dword ptr [esp+0x20], 0x0C
    W32(c.esp + 0x1Cu, c.ebx);  // 0059528A mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x00595293);  // 0059528E call 0x005B63E0
    c.ecx = c.eax;  // 00595293 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059529A);  // 00595295 call 0x00461230
    c.ecx = c.eax;  // 0059529A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005952A1);  // 0059529C call 0x0011DD20
    Push(c, 0x8064C8u);  // 005952A1 push 0x8064C8
    c.eax = c.esp + 0x18u;  // 005952A6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005952AA push eax
    c.ecx = c.esp + 0x18u;  // 005952AB lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005952AF push ecx
    c.ecx = R32(0x921E54u);  // 005952B0 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 005952B6 add ecx, 0xD54
    W32(c.esp + 0x20u, 0xDu);  // 005952BC mov dword ptr [esp+0x20], 0x0D
    W32(c.esp + 0x1Cu, c.ebx);  // 005952C4 mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x005952CD);  // 005952C8 call 0x005B63E0
    c.ecx = c.eax;  // 005952CD mov ecx, eax
    CallAt(c, 0x00461230, 0x005952D4);  // 005952CF call 0x00461230
    c.ecx = c.eax;  // 005952D4 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005952DB);  // 005952D6 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 005952DB mov ecx, [0x00921E54]
    Push(c, 0x8064ACu);  // 005952E1 push 0x8064AC
    c.edx = c.esp + 0x18u;  // 005952E6 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005952EA push edx
    c.eax = c.esp + 0x18u;  // 005952EB lea eax, [esp+0x18]
    Push(c, c.eax);  // 005952EF push eax
    c.ecx = c.ecx + 0xD54u;  // 005952F0 add ecx, 0xD54
    W32(c.esp + 0x20u, 0xEu);  // 005952F6 mov dword ptr [esp+0x20], 0x0E
    W32(c.esp + 0x1Cu, c.ebx);  // 005952FE mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x00595307);  // 00595302 call 0x005B63E0
    c.ecx = c.eax;  // 00595307 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059530E);  // 00595309 call 0x00461230
    c.ecx = c.eax;  // 0059530E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00595315);  // 00595310 call 0x0011DD20
    Push(c, 0x806490u);  // 00595315 push 0x806490
    c.ecx = c.esp + 0x18u;  // 0059531A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0059531E push ecx
    c.ecx = R32(0x921E54u);  // 0059531F mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00595325 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00595329 push edx
    c.ecx = c.ecx + 0xD54u;  // 0059532A add ecx, 0xD54
    W32(c.esp + 0x20u, 0xFu);  // 00595330 mov dword ptr [esp+0x20], 0x0F
    W32(c.esp + 0x1Cu, c.ebx);  // 00595338 mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x00595341);  // 0059533C call 0x005B63E0
    c.ecx = c.eax;  // 00595341 mov ecx, eax
    CallAt(c, 0x00461230, 0x00595348);  // 00595343 call 0x00461230
    c.ecx = c.eax;  // 00595348 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059534F);  // 0059534A call 0x0011DD20
    Push(c, 0x806474u);  // 0059534F push 0x806474
    c.eax = c.esp + 0x18u;  // 00595354 lea eax, [esp+0x18]
    c.ecx = c.esp + 0x14u;  // 00595358 lea ecx, [esp+0x14]
    Push(c, c.eax);  // 0059535C push eax
    Push(c, c.ecx);  // 0059535D push ecx
    c.ecx = R32(0x921E54u);  // 0059535E mov ecx, [0x00921E54]
    W32(c.esp + 0x20u, 0x10u);  // 00595364 mov dword ptr [esp+0x20], 0x10
    W32(c.esp + 0x1Cu, c.ebx);  // 0059536C mov [esp+0x1C], ebx
    c.ecx = c.ecx + 0xD54u;  // 00595370 add ecx, 0xD54
    CallAt(c, 0x005B63E0, 0x0059537B);  // 00595376 call 0x005B63E0
    c.ecx = c.eax;  // 0059537B mov ecx, eax
    CallAt(c, 0x00461230, 0x00595382);  // 0059537D call 0x00461230
    c.ecx = c.eax;  // 00595382 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00595389);  // 00595384 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00595389 mov ecx, [0x00921E54]
    Push(c, 0x806458u);  // 0059538F push 0x806458
    c.edx = c.esp + 0x18u;  // 00595394 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00595398 push edx
    c.eax = c.esp + 0x18u;  // 00595399 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0059539D push eax
    c.ecx = c.ecx + 0xD54u;  // 0059539E add ecx, 0xD54
    W32(c.esp + 0x20u, 0x11u);  // 005953A4 mov dword ptr [esp+0x20], 0x11
    W32(c.esp + 0x1Cu, c.ebx);  // 005953AC mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x005953B5);  // 005953B0 call 0x005B63E0
    c.ecx = c.eax;  // 005953B5 mov ecx, eax
    CallAt(c, 0x00461230, 0x005953BC);  // 005953B7 call 0x00461230
    c.ecx = c.eax;  // 005953BC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005953C3);  // 005953BE call 0x0011DD20
    Push(c, 0x80643Cu);  // 005953C3 push 0x80643C
    c.ecx = c.esp + 0x18u;  // 005953C8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005953CC push ecx
    c.ecx = R32(0x921E54u);  // 005953CD mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 005953D3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005953D7 push edx
    c.ecx = c.ecx + 0xD54u;  // 005953D8 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x12u);  // 005953DE mov dword ptr [esp+0x20], 0x12
    W32(c.esp + 0x1Cu, c.ebx);  // 005953E6 mov [esp+0x1C], ebx
    CallAt(c, 0x005B63E0, 0x005953EF);  // 005953EA call 0x005B63E0
    c.ecx = c.eax;  // 005953EF mov ecx, eax
    CallAt(c, 0x00461230, 0x005953F6);  // 005953F1 call 0x00461230
    c.ecx = c.eax;  // 005953F6 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005953FD);  // 005953F8 call 0x0011DD20
    Push(c, 0x806420u);  // 005953FD push 0x806420
    c.eax = c.esp + 0x18u;  // 00595402 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00595406 push eax
    c.ecx = c.esp + 0x18u;  // 00595407 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0059540B push ecx
    c.ecx = R32(0x921E54u);  // 0059540C mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00595412 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x1u);  // 00595418 mov dword ptr [esp+0x20], 0x01
    W32(c.esp + 0x1Cu, c.ebp);  // 00595420 mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x00595429);  // 00595424 call 0x005B63E0
    c.ecx = c.eax;  // 00595429 mov ecx, eax
    CallAt(c, 0x00461230, 0x00595430);  // 0059542B call 0x00461230
    c.ecx = c.eax;  // 00595430 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00595437);  // 00595432 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00595437 mov ecx, [0x00921E54]
    Push(c, 0x806404u);  // 0059543D push 0x806404
    c.edx = c.esp + 0x18u;  // 00595442 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00595446 push edx
    c.eax = c.esp + 0x18u;  // 00595447 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0059544B push eax
    c.ecx = c.ecx + 0xD54u;  // 0059544C add ecx, 0xD54
    W32(c.esp + 0x20u, 0x2u);  // 00595452 mov dword ptr [esp+0x20], 0x02
    W32(c.esp + 0x1Cu, c.ebp);  // 0059545A mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x00595463);  // 0059545E call 0x005B63E0
    c.ecx = c.eax;  // 00595463 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059546A);  // 00595465 call 0x00461230
    c.ecx = c.eax;  // 0059546A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00595471);  // 0059546C call 0x0011DD20
    Push(c, 0x8063E8u);  // 00595471 push 0x8063E8
    c.ecx = c.esp + 0x18u;  // 00595476 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0059547A push ecx
    c.ecx = R32(0x921E54u);  // 0059547B mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00595481 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00595485 push edx
    c.ecx = c.ecx + 0xD54u;  // 00595486 add ecx, 0xD54
    W32(c.esp + 0x20u, c.edi);  // 0059548C mov [esp+0x20], edi
    W32(c.esp + 0x1Cu, c.ebp);  // 00595490 mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x00595499);  // 00595494 call 0x005B63E0
    c.ecx = c.eax;  // 00595499 mov ecx, eax
    CallAt(c, 0x00461230, 0x005954A0);  // 0059549B call 0x00461230
    c.ecx = c.eax;  // 005954A0 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005954A7);  // 005954A2 call 0x0011DD20
    Push(c, 0x8063CCu);  // 005954A7 push 0x8063CC
    c.eax = c.esp + 0x18u;  // 005954AC lea eax, [esp+0x18]
    W32(c.esp + 0x18u, c.esi);  // 005954B0 mov [esp+0x18], esi
    W32(c.esp + 0x14u, c.ebp);  // 005954B4 mov [esp+0x14], ebp
    Push(c, c.eax);  // 005954B8 push eax
    c.ecx = c.esp + 0x18u;  // 005954B9 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005954BD push ecx
    c.ecx = R32(0x921E54u);  // 005954BE mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 005954C4 add ecx, 0xD54
    CallAt(c, 0x005B63E0, 0x005954CF);  // 005954CA call 0x005B63E0
    c.ecx = c.eax;  // 005954CF mov ecx, eax
    CallAt(c, 0x00461230, 0x005954D6);  // 005954D1 call 0x00461230
    c.ecx = c.eax;  // 005954D6 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005954DD);  // 005954D8 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 005954DD mov ecx, [0x00921E54]
    Push(c, 0x8063B4u);  // 005954E3 push 0x8063B4
    c.edx = c.esp + 0x18u;  // 005954E8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005954EC push edx
    c.eax = c.esp + 0x18u;  // 005954ED lea eax, [esp+0x18]
    Push(c, c.eax);  // 005954F1 push eax
    c.ecx = c.ecx + 0xD54u;  // 005954F2 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x5u);  // 005954F8 mov dword ptr [esp+0x20], 0x05
    W32(c.esp + 0x1Cu, c.ebp);  // 00595500 mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x00595509);  // 00595504 call 0x005B63E0
    c.ecx = c.eax;  // 00595509 mov ecx, eax
    CallAt(c, 0x00461230, 0x00595510);  // 0059550B call 0x00461230
    c.ecx = c.eax;  // 00595510 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00595517);  // 00595512 call 0x0011DD20
    Push(c, 0x806398u);  // 00595517 push 0x806398
    c.ecx = c.esp + 0x18u;  // 0059551C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00595520 push ecx
    c.ecx = R32(0x921E54u);  // 00595521 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00595527 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0059552B push edx
    c.ecx = c.ecx + 0xD54u;  // 0059552C add ecx, 0xD54
    W32(c.esp + 0x20u, 0x6u);  // 00595532 mov dword ptr [esp+0x20], 0x06
    W32(c.esp + 0x1Cu, c.ebp);  // 0059553A mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x00595543);  // 0059553E call 0x005B63E0
    c.ecx = c.eax;  // 00595543 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059554A);  // 00595545 call 0x00461230
    c.ecx = c.eax;  // 0059554A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00595551);  // 0059554C call 0x0011DD20
    Push(c, 0x806380u);  // 00595551 push 0x806380
    c.eax = c.esp + 0x18u;  // 00595556 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0059555A push eax
    c.ecx = c.esp + 0x18u;  // 0059555B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0059555F push ecx
    c.ecx = R32(0x921E54u);  // 00595560 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00595566 add ecx, 0xD54
    W32(c.esp + 0x20u, c.ebx);  // 0059556C mov [esp+0x20], ebx
    W32(c.esp + 0x1Cu, c.ebp);  // 00595570 mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x00595579);  // 00595574 call 0x005B63E0
    c.ecx = c.eax;  // 00595579 mov ecx, eax
    CallAt(c, 0x00461230, 0x00595580);  // 0059557B call 0x00461230
    c.ecx = c.eax;  // 00595580 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00595587);  // 00595582 call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00595587 mov ecx, [0x00921E54]
    Push(c, 0x806364u);  // 0059558D push 0x806364
    c.edx = c.esp + 0x18u;  // 00595592 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00595596 push edx
    c.eax = c.esp + 0x18u;  // 00595597 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0059559B push eax
    c.ecx = c.ecx + 0xD54u;  // 0059559C add ecx, 0xD54
    W32(c.esp + 0x20u, c.ebp);  // 005955A2 mov [esp+0x20], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 005955A6 mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x005955AF);  // 005955AA call 0x005B63E0
    c.ecx = c.eax;  // 005955AF mov ecx, eax
    CallAt(c, 0x00461230, 0x005955B6);  // 005955B1 call 0x00461230
    c.ecx = c.eax;  // 005955B6 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005955BD);  // 005955B8 call 0x0011DD20
    Push(c, 0x806348u);  // 005955BD push 0x806348
    c.ecx = c.esp + 0x18u;  // 005955C2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005955C6 push ecx
    c.ecx = R32(0x921E54u);  // 005955C7 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 005955CD lea edx, [esp+0x18]
    Push(c, c.edx);  // 005955D1 push edx
    c.ecx = c.ecx + 0xD54u;  // 005955D2 add ecx, 0xD54
    W32(c.esp + 0x20u, 0x9u);  // 005955D8 mov dword ptr [esp+0x20], 0x09
    W32(c.esp + 0x1Cu, c.ebp);  // 005955E0 mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x005955E9);  // 005955E4 call 0x005B63E0
    c.ecx = c.eax;  // 005955E9 mov ecx, eax
    CallAt(c, 0x00461230, 0x005955F0);  // 005955EB call 0x00461230
    c.ecx = c.eax;  // 005955F0 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005955F7);  // 005955F2 call 0x0011DD20
    W32(c.esp + 0x14u, 0xAu);  // 005955F7 mov dword ptr [esp+0x14], 0x0A
    W32(c.esp + 0x10u, c.ebp);  // 005955FF mov [esp+0x10], ebp
    Push(c, 0x80632Cu);  // 00595603 push 0x80632C
    c.eax = c.esp + 0x18u;  // 00595608 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0059560C push eax
    c.ecx = c.esp + 0x18u;  // 0059560D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00595611 push ecx
    c.ecx = R32(0x921E54u);  // 00595612 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 00595618 add ecx, 0xD54
    CallAt(c, 0x005B63E0, 0x00595623);  // 0059561E call 0x005B63E0
    c.ecx = c.eax;  // 00595623 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059562A);  // 00595625 call 0x00461230
    c.ecx = c.eax;  // 0059562A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00595631);  // 0059562C call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 00595631 mov ecx, [0x00921E54]
    Push(c, 0x806314u);  // 00595637 push 0x806314
    c.edx = c.esp + 0x18u;  // 0059563C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00595640 push edx
    c.eax = c.esp + 0x18u;  // 00595641 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00595645 push eax
    c.ecx = c.ecx + 0xD54u;  // 00595646 add ecx, 0xD54
    W32(c.esp + 0x20u, 0xBu);  // 0059564C mov dword ptr [esp+0x20], 0x0B
    W32(c.esp + 0x1Cu, c.ebp);  // 00595654 mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x0059565D);  // 00595658 call 0x005B63E0
    c.ecx = c.eax;  // 0059565D mov ecx, eax
    CallAt(c, 0x00461230, 0x00595664);  // 0059565F call 0x00461230
    c.ecx = c.eax;  // 00595664 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0059566B);  // 00595666 call 0x0011DD20
    Push(c, 0x8062FCu);  // 0059566B push 0x8062FC
    c.ecx = c.esp + 0x18u;  // 00595670 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00595674 push ecx
    c.ecx = R32(0x921E54u);  // 00595675 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 0059567B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0059567F push edx
    c.ecx = c.ecx + 0xD54u;  // 00595680 add ecx, 0xD54
    W32(c.esp + 0x20u, 0xCu);  // 00595686 mov dword ptr [esp+0x20], 0x0C
    W32(c.esp + 0x1Cu, c.ebp);  // 0059568E mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x00595697);  // 00595692 call 0x005B63E0
    c.ecx = c.eax;  // 00595697 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059569E);  // 00595699 call 0x00461230
    c.ecx = c.eax;  // 0059569E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005956A5);  // 005956A0 call 0x0011DD20
    Push(c, 0x8062E0u);  // 005956A5 push 0x8062E0
    c.eax = c.esp + 0x18u;  // 005956AA lea eax, [esp+0x18]
    Push(c, c.eax);  // 005956AE push eax
    c.ecx = c.esp + 0x18u;  // 005956AF lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005956B3 push ecx
    c.ecx = R32(0x921E54u);  // 005956B4 mov ecx, [0x00921E54]
    c.ecx = c.ecx + 0xD54u;  // 005956BA add ecx, 0xD54
    W32(c.esp + 0x20u, 0xDu);  // 005956C0 mov dword ptr [esp+0x20], 0x0D
    W32(c.esp + 0x1Cu, c.ebp);  // 005956C8 mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x005956D1);  // 005956CC call 0x005B63E0
    c.ecx = c.eax;  // 005956D1 mov ecx, eax
    CallAt(c, 0x00461230, 0x005956D8);  // 005956D3 call 0x00461230
    c.ecx = c.eax;  // 005956D8 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005956DF);  // 005956DA call 0x0011DD20
    c.ecx = R32(0x921E54u);  // 005956DF mov ecx, [0x00921E54]
    Push(c, 0x8062C4u);  // 005956E5 push 0x8062C4
    c.edx = c.esp + 0x18u;  // 005956EA lea edx, [esp+0x18]
    Push(c, c.edx);  // 005956EE push edx
    c.eax = c.esp + 0x18u;  // 005956EF lea eax, [esp+0x18]
    Push(c, c.eax);  // 005956F3 push eax
    c.ecx = c.ecx + 0xD54u;  // 005956F4 add ecx, 0xD54
    W32(c.esp + 0x20u, 0xEu);  // 005956FA mov dword ptr [esp+0x20], 0x0E
    W32(c.esp + 0x1Cu, c.ebp);  // 00595702 mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x0059570B);  // 00595706 call 0x005B63E0
    c.ecx = c.eax;  // 0059570B mov ecx, eax
    CallAt(c, 0x00461230, 0x00595712);  // 0059570D call 0x00461230
    c.ecx = c.eax;  // 00595712 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00595719);  // 00595714 call 0x0011DD20
    Push(c, 0x8062A8u);  // 00595719 push 0x8062A8
    c.ecx = c.esp + 0x18u;  // 0059571E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00595722 push ecx
    c.ecx = R32(0x921E54u);  // 00595723 mov ecx, [0x00921E54]
    c.edx = c.esp + 0x18u;  // 00595729 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0059572D push edx
    c.ecx = c.ecx + 0xD54u;  // 0059572E add ecx, 0xD54
    W32(c.esp + 0x20u, 0xFu);  // 00595734 mov dword ptr [esp+0x20], 0x0F
    W32(c.esp + 0x1Cu, c.ebp);  // 0059573C mov [esp+0x1C], ebp
    CallAt(c, 0x005B63E0, 0x00595745);  // 00595740 call 0x005B63E0
    c.ecx = c.eax;  // 00595745 mov ecx, eax
    CallAt(c, 0x00461230, 0x0059574C);  // 00595747 call 0x00461230
    c.ecx = c.eax;  // 0059574C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00595753);  // 0059574E call 0x0011DD20
    c.edi = Pop(c);  // 00595753 pop edi
    c.esi = Pop(c);  // 00595754 pop esi
    c.ebp = Pop(c);  // 00595755 pop ebp
    c.ebx = Pop(c);  // 00595756 pop ebx
    c.esp = c.esp + 0x8u;  // 00595757 add esp, 0x08
    return Ret(c);  // 0059575A ret
}

// BroLvl_liberator_SpawnConvoyPlanes (005A06C0): calls the script interface's ScrVehNode_GetOrigin, the script interface's ScrVehNode_GetAngles, BroLvl_prologue_DynArrayString_At, the script interface's GScr_SpawnVehicle, the script interface's Ent_Set29C, ScrObj_SetString_C1C, ScrField_D41BEA7E_LIBEATOR, BroLvl_libeator_InitEntKeyFD2768EA, ScrObj_SetString_B54, the script interface's ScrEnt_SetHealth, the script interface's GScr_Vehicle_AttachPath, the script interface's Ent_SetInList, the script interface's GScr_SetEntFlag400, ScrCall_ScrEnt_SetScriptNoteworthy ("convoy"), ScrField_7827B39E_LIBEATOR, Scr_StartThread_ent_ent_PROLOGUE, ScrCall_ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, BroLvl_prologue_DynArrayString_At, the script interface's GScr_SetModel, ScrObj_GetVec3_AF8, ScrObj_SetVec3_BA4, the script interface's GScr_LinkTo, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetHealth, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetMaxhealth, ScrField_hefb05f93_LIBEATOR_56B940, BroLvl_prologue_DynArray4_At, ScrCall_ScrEnt_GetTargetname, ScrObj_SetString_B54, ScrField_890B89DE_LIBEATOR, ScrField_9EAB50E1_LIBEATOR, ScrField_C51BB6D1_LIBEATOR, ScrField_A6289AC2_LIBEATOR, ScrField_0036B205_LIBEATOR, Scr_StartThreadFunctor1, ScrCall_ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, BroLvl_prologue_DynArrayString_At, the script interface's GScr_SetModel, ScrObj_GetVec3_AF8, ScrObj_SetVec3_BA4, the script interface's GScr_LinkTo, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetHealth, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetMaxhealth, ScrField_hefb05f93_LIBEATOR_56B940, BroLvl_prologue_DynArray4_At, ScrCall_ScrEnt_GetTargetname, ScrObj_SetString_B54, ScrField_890B89DE_LIBEATOR, ScrField_9EAB50E1_LIBEATOR, ScrField_C51BB6D1_LIBEATOR, ScrField_98D2A901_LIBEATOR, ScrField_58D2A901_LIBEATOR, ScrField_18D2A901_LIBEATOR, ScrField_A6289AC2_LIBEATOR, ScrField_06FA29A7_LIBEATOR, Scr_StartThreadFunctor1, ScrCall_ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, BroLvl_prologue_DynArrayString_At, the script interface's GScr_SetModel, ScrObj_GetVec3_AF8, ScrObj_SetVec3_BA4, the script interface's GScr_LinkTo, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetHealth, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetMaxhealth, ScrField_hefb05f93_LIBEATOR_56B940, BroLvl_prologue_DynArray4_At, ScrCall_ScrEnt_GetTargetname, ScrObj_SetString_B54, ScrField_890B89DE_LIBEATOR, ScrField_9EAB50E1_LIBEATOR, ScrField_C51BB6D1_LIBEATOR, ScrField_98D2A901_LIBEATOR, ScrField_58D2A901_LIBEATOR, ScrField_18D2A901_LIBEATOR, ScrField_A6289AC2_LIBEATOR, ScrField_071A29A7_LIBEATOR, Scr_StartThreadFunctor1, ScrCall_ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, BroLvl_prologue_DynArrayString_At, the script interface's GScr_SetModel, ScrObj_GetVec3_AF8, ScrObj_SetVec3_BA4, the script interface's GScr_LinkTo, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetHealth, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetMaxhealth, ScrField_hefb05f93_LIBEATOR_56B940, BroLvl_prologue_DynArray4_At, ScrCall_ScrEnt_GetTargetname, ScrObj_SetString_B54, ScrField_890B89DE_LIBEATOR, ScrField_C51BB6D1_LIBEATOR, ScrField_9EAB50E1_LIBEATOR, ScrField_A6289AC2_LIBEATOR, ScrField_003B894C_LIBEATOR, Scr_StartThreadFunctor1 (5 times), Scr_StartThread_ent_ent_PROLOGUE, the script interface's GScr_Vehicle_StartPath, a tail jump to 0x5A2917, BroLvl_prologue_DynArrayString_At, the script interface's GScr_SpawnVehicle, the script interface's Ent_Set29C, ScrObj_SetString_C1C, ScrField_D41BEA7E_LIBEATOR, BroLvl_libeator_InitEntKeyFD2768EA, ScrObj_SetString_B54, the script interface's ScrEnt_SetHealth, the script interface's GScr_Vehicle_AttachPath, the script interface's Ent_SetInList, the script interface's GScr_SetEntFlag400, ScrField_7827B39E_LIBEATOR, ScrCall_ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, BroLvl_prologue_DynArrayString_At, the script interface's GScr_SetModel, ScrObj_GetVec3_AF8, ScrObj_SetVec3_BA4, the script interface's GScr_LinkTo, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetHealth, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetMaxhealth, ScrField_hefb05f93_LIBEATOR_56B940, BroLvl_prologue_DynArray4_At, ScrCall_ScrEnt_GetTargetname, ScrObj_SetString_B54, ScrField_890B89DE_LIBEATOR, ScrField_9EAB50E1_LIBEATOR, ScrField_C51BB6D1_LIBEATOR, ScrField_A6289AC2_LIBEATOR, ScrField_0036B205_LIBEATOR, Scr_StartThreadFunctor1, ScrCall_ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, BroLvl_prologue_DynArrayString_At, the script interface's GScr_SetModel, ScrObj_GetVec3_AF8, ScrObj_SetVec3_BA4, the script interface's GScr_LinkTo, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetHealth, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetMaxhealth, ScrField_hefb05f93_LIBEATOR_56B940, BroLvl_prologue_DynArray4_At, ScrCall_ScrEnt_GetTargetname, ScrObj_SetString_B54, ScrField_890B89DE_LIBEATOR, ScrField_9EAB50E1_LIBEATOR, ScrField_C51BB6D1_LIBEATOR, ScrField_A6289AC2_LIBEATOR, ScrField_06FA29A7_LIBEATOR, Scr_StartThreadFunctor1, ScrCall_ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, BroLvl_prologue_DynArrayString_At, the script interface's GScr_SetModel, ScrObj_GetVec3_AF8, ScrObj_SetVec3_BA4, the script interface's GScr_LinkTo, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetHealth, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetMaxhealth, ScrField_hefb05f93_LIBEATOR_56B940, BroLvl_prologue_DynArray4_At, ScrCall_ScrEnt_GetTargetname, ScrObj_SetString_B54, ScrField_890B89DE_LIBEATOR, ScrField_C51BB6D1_LIBEATOR, ScrField_9EAB50E1_LIBEATOR, ScrField_A6289AC2_LIBEATOR, ScrField_071A29A7_LIBEATOR, Scr_StartThreadFunctor1, ScrCall_ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, BroLvl_prologue_DynArrayString_At, the script interface's GScr_SetModel, ScrObj_GetVec3_AF8, ScrObj_SetVec3_BA4, the script interface's GScr_LinkTo, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetHealth, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetMaxhealth, ScrField_hefb05f93_LIBEATOR_56B940, BroLvl_prologue_DynArray4_At, ScrCall_ScrEnt_GetTargetname, ScrObj_SetString_B54, ScrField_890B89DE_LIBEATOR, ScrField_C51BB6D1_LIBEATOR, ScrField_9EAB50E1_LIBEATOR, ScrField_A6289AC2_LIBEATOR, ScrField_003B894C_LIBEATOR, Scr_StartThreadFunctor1 (3 times), a tail jump to 0x5A2902, BroLvl_prologue_DynArrayString_At, the script interface's GScr_SpawnVehicle, the script interface's Ent_Set29C, the script interface's ScrEnt_SetHealth, ScrObj_SetString_C1C, ScrField_D41BEA7E_LIBEATOR, BroLvl_libeator_InitEntKeyFD2768EA, ScrObj_SetString_B54, the script interface's GScr_Vehicle_AttachPath, the script interface's Ent_SetInList, the script interface's GScr_SetEntFlag400, ScrField_7827B39E_LIBEATOR, ScrCall_ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, BroLvl_prologue_DynArrayString_At, the script interface's GScr_SetModel, ScrObj_GetVec3_AF8, ScrObj_SetVec3_BA4, the script interface's GScr_LinkTo, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetHealth, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetMaxhealth, ScrField_hefb05f93_LIBEATOR_56B940, BroLvl_prologue_DynArray4_At, ScrCall_ScrEnt_GetTargetname, ScrObj_SetString_B54, ScrField_890B89DE_LIBEATOR, ScrField_9EAB50E1_LIBEATOR, ScrField_C51BB6D1_LIBEATOR, ScrField_A6289AC2_LIBEATOR, ScrField_0036B205_LIBEATOR, Scr_StartThreadFunctor1, ScrCall_ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, BroLvl_prologue_DynArrayString_At, the script interface's GScr_SetModel, ScrObj_GetVec3_AF8, ScrObj_SetVec3_BA4, the script interface's GScr_LinkTo, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetHealth, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetMaxhealth, ScrField_hefb05f93_LIBEATOR_56B940, BroLvl_prologue_DynArray4_At, ScrCall_ScrEnt_GetTargetname, ScrObj_SetString_B54, ScrField_890B89DE_LIBEATOR, ScrField_9EAB50E1_LIBEATOR, ScrField_C51BB6D1_LIBEATOR, ScrField_A6289AC2_LIBEATOR, ScrField_06FA29A7_LIBEATOR, Scr_StartThreadFunctor1, ScrCall_ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, BroLvl_prologue_DynArrayString_At, the script interface's GScr_SetModel, ScrObj_GetVec3_AF8, ScrObj_SetVec3_BA4, the script interface's GScr_LinkTo, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetHealth, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetMaxhealth, ScrField_hefb05f93_LIBEATOR_56B940, BroLvl_prologue_DynArray4_At, ScrCall_ScrEnt_GetTargetname, ScrObj_SetString_B54, ScrField_890B89DE_LIBEATOR, ScrField_9EAB50E1_LIBEATOR, ScrField_C51BB6D1_LIBEATOR, ScrField_A6289AC2_LIBEATOR, ScrField_071A29A7_LIBEATOR, Scr_StartThreadFunctor1, ScrCall_ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, BroLvl_prologue_DynArrayString_At, the script interface's GScr_SetModel, ScrObj_GetVec3_AF8, ScrObj_SetVec3_BA4, the script interface's GScr_LinkTo, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetHealth, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetMaxhealth, ScrField_hefb05f93_LIBEATOR_56B940, BroLvl_prologue_DynArray4_At, ScrCall_ScrEnt_GetTargetname, ScrObj_SetString_B54, ScrField_890B89DE_LIBEATOR, ScrField_9EAB50E1_LIBEATOR, ScrField_C51BB6D1_LIBEATOR, ScrField_A6289AC2_LIBEATOR, ScrField_003B894C_LIBEATOR, Scr_StartThreadFunctor1, a tail jump to 0x5A2902, BroLvl_prologue_DynArrayString_At, the script interface's GScr_SpawnVehicle, ScrObj_SetString_C1C, ScrField_D41BEA7E_LIBEATOR, BroLvl_libeator_InitEntKeyFD2768EA, ScrObj_SetString_B54, the script interface's ScrEnt_SetHealth, the script interface's Ent_Set29C, the script interface's GScr_Vehicle_AttachPath, the script interface's Ent_SetInList, the script interface's GScr_SetEntFlag400, ScrField_7827B39E_LIBEATOR, ScrCall_ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, ScrCall_ScrEnt_GetAngles, ScrObj_SetVec3_BA4, BroLvl_prologue_DynArrayString_At, the script interface's GScr_SetModel, the script interface's GScr_LinkTo, the script interface's ScrEnt_SetHealth, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetMaxhealth, ScrField_hefb05f93_LIBEATOR_56B940, BroLvl_prologue_DynArray4_At, ScrField_890B89DE_LIBEATOR, ScrObj_SetString_B54 ("P38_actual"), ScrField_D41BEA7E_LIBEATOR, a tail jump to 0x5A2875, BroLvl_prologue_DynArrayString_At, the script interface's GScr_SpawnVehicle, ScrObj_SetString_C1C, ScrField_D41BEA7E_LIBEATOR, BroLvl_libeator_InitEntKeyFD2768EA, ScrObj_SetString_B54 ("fake_P51"), the script interface's ScrEnt_SetHealth, the script interface's Ent_Set29C, the script interface's GScr_Vehicle_AttachPath, the script interface's Ent_SetInList, the script interface's GScr_SetEntFlag400, ScrField_7827B39E_LIBEATOR, ScrCall_ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, ScrCall_ScrEnt_GetAngles, ScrObj_SetVec3_BA4, BroLvl_prologue_DynArrayString_At, the script interface's GScr_SetModel, the script interface's GScr_LinkTo, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetHealth, BroLvl_prologue_DynArray4_At, the script interface's ScrEnt_SetMaxhealth, ScrField_hefb05f93_LIBEATOR_56B940, BroLvl_prologue_DynArray4_At, ScrField_890B89DE_LIBEATOR, ScrObj_SetString_B54, ScrField_D41BEA7E_LIBEATOR, ScrField_A6289AC2_LIBEATOR, ScrField_0036B205_LIBEATOR, Scr_StartThreadFunctor1 (5 times), the script interface's GScr_Vehicle_StartPath; sets to 1 the bytes +0x270, +0x26C of an object it holds (the level object for a notify); threads of BroLvl_liberator_BomberPathSpeedThink, BroLvl_liberator_CreateMe323NoseTurret; in an SEH frame, its script strings released
void BroLvl_liberator_SpawnConvoyPlanes(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005A06C0 push 0xFFFFFFFF
    Push(c, 0x34D49Au);  // 005A06C2 push 0x34D49A
    c.eax = R32(c.fs_base);  // 005A06C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005A06CD push eax
    W32(c.fs_base, c.esp);  // 005A06CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x254u;  // 005A06D5 sub esp, 0x254
    Push(c, c.ebx);  // 005A06DB push ebx
    Push(c, c.ebp);  // 005A06DC push ebp
    Push(c, c.esi);  // 005A06DD push esi
    Push(c, c.edi);  // 005A06DE push edi
    c.eax = R32(c.esp + 0x280u);  // 005A06DF mov eax, [esp+0x280]
    Push(c, c.eax);  // 005A06E6 push eax
    c.ecx = c.esp + 0x118u;  // 005A06E7 lea ecx, [esp+0x118]
    c.ebx = 0u;  // 005A06EE xor ebx, ebx
    Push(c, c.ecx);  // 005A06F0 push ecx
    W32(c.esp + 0x274u, c.ebx);  // 005A06F1 mov [esp+0x274], ebx
    CallAt(c, R32(0x922AF0u), 0x005A06FE);  // 005A06F8 call [0x00922AF0]
    c.edx = R32(c.eax);  // 005A06FE mov edx, [eax]
    W32(c.esp + 0x6Cu, c.edx);  // 005A0700 mov [esp+0x6C], edx
    c.ecx = R32(c.eax + 0x4u);  // 005A0704 mov ecx, [eax+0x04]
    W32(c.esp + 0x70u, c.ecx);  // 005A0707 mov [esp+0x70], ecx
    c.edx = R32(c.eax + 0x8u);  // 005A070B mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x288u);  // 005A070E mov eax, [esp+0x288]
    Push(c, c.eax);  // 005A0715 push eax
    c.ecx = c.esp + 0x120u;  // 005A0716 lea ecx, [esp+0x120]
    Push(c, c.ecx);  // 005A071D push ecx
    W32(c.esp + 0x7Cu, c.edx);  // 005A071E mov [esp+0x7C], edx
    CallAt(c, R32(0x922AF8u), 0x005A0728);  // 005A0722 call [0x00922AF8]
    c.edx = R32(c.eax);  // 005A0728 mov edx, [eax]
    W32(c.esp + 0x80u, c.edx);  // 005A072A mov [esp+0x80], edx
    c.ecx = R32(c.eax + 0x4u);  // 005A0731 mov ecx, [eax+0x04]
    W32(c.esp + 0x84u, c.ecx);  // 005A0734 mov [esp+0x84], ecx
    c.edx = R32(c.eax + 0x8u);  // 005A073B mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x28Cu);  // 005A073E mov eax, [esp+0x28C]
    c.esp = c.esp + 0x10u;  // 005A0745 add esp, 0x10
    ua = c.eax; ub = 0x4u;
    W32(c.esp + 0x78u, c.edx);  // 005A074B mov [esp+0x78], edx
    W32(c.esp + 0x14u, c.ebx);  // 005A074F mov [esp+0x14], ebx
    if (ua > ub) goto loc_005A2917;  // 005A0753 jnbe 0x005A2917
    switch (R32(c.eax * 4 + 0x5A2958u)) {  // 005A0759 jmp [eax*4+0x5A2958]
    case 0x5A0760u: goto loc_005A0760;
    case 0x5A117Du: goto loc_005A117D;
    case 0x5A1A76u: goto loc_005A1A76;
    case 0x5A233Au: goto loc_005A233A;
    case 0x5A25CEu: goto loc_005A25CE;
    default: return Jump(c, R32(c.eax * 4 + 0x5A2958u));
    }
loc_005A0760:
    Push(c, 0x807710u);  // 005A0760 push 0x807710
    c.ecx = c.esp + 0x60u;  // 005A0765 lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x005A076E);  // 005A0769 call 0x0011EB50
    Push(c, 0x807710u);  // 005A076E push 0x807710
    c.ecx = c.esp + 0x64u;  // 005A0773 lea ecx, [esp+0x64]
    W8(c.esp + 0x270u, uint8_t(0x1u));  // 005A0777 mov byte ptr [esp+0x270], 0x01
    CallAt(c, 0x0011EB50, 0x005A0784);  // 005A077F call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 005A0784 mov ecx, [0x00921E54]
    Push(c, c.ebx);  // 005A078A push ebx
    c.ecx = c.ecx + 0xD28u;  // 005A078B add ecx, 0xD28
    W8(c.esp + 0x270u, uint8_t(0x2u));  // 005A0791 mov byte ptr [esp+0x270], 0x02
    CallAt(c, 0x0045CDB0, 0x005A079E);  // 005A0799 call 0x0045CDB0
    Push(c, c.ebx);  // 005A079E push ebx
    c.ecx = c.esp + 0x74u;  // 005A079F lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 005A07A3 push ecx
    c.edx = c.esp + 0x6Cu;  // 005A07A4 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 005A07A8 push edx
    c.ecx = c.esp + 0x68u;  // 005A07A9 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 005A07AD push ecx
    c.edx = c.esp + 0x70u;  // 005A07AE lea edx, [esp+0x70]
    Push(c, c.edx);  // 005A07B2 push edx
    Push(c, c.eax);  // 005A07B3 push eax
    CallAt(c, R32(0x9222FCu), 0x005A07BA);  // 005A07B4 call [0x009222FC]
    c.esi = c.eax;  // 005A07BA mov esi, eax
    c.esp = c.esp + 0x18u;  // 005A07BC add esp, 0x18
    c.ecx = c.esp + 0x60u;  // 005A07BF lea ecx, [esp+0x60]
    W32(c.esp + 0x14u, c.esi);  // 005A07C3 mov [esp+0x14], esi
    W8(c.esp + 0x26Cu, uint8_t(0x1u));  // 005A07C7 mov byte ptr [esp+0x26C], 0x01
    CallAt(c, 0x0011D640, 0x005A07D4);  // 005A07CF call 0x0011D640
    c.ecx = c.esp + 0x5Cu;  // 005A07D4 lea ecx, [esp+0x5C]
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A07D8 mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A07E4);  // 005A07DF call 0x0011D640
    Push(c, c.ebx);  // 005A07E4 push ebx
    Push(c, c.esi);  // 005A07E5 push esi
    CallAt(c, R32(0x92255Cu), 0x005A07EC);  // 005A07E6 call [0x0092255C]
    c.esp = c.esp + 0x8u;  // 005A07EC add esp, 0x08
    c.eax = c.esp + 0x288u;  // 005A07EF lea eax, [esp+0x288]
    Push(c, c.eax);  // 005A07F6 push eax
    c.ecx = c.esp + 0x18u;  // 005A07F7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011B2A0, 0x005A0800);  // 005A07FB call 0x0011B2A0
    Push(c, c.ecx);  // 005A0800 push ecx
    c.eax = c.esp;  // 005A0801 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005A0803 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 005A0807 mov [eax], esi
    CallAt(c, 0x0056B680, 0x005A080E);  // 005A0809 call 0x0056B680
    W32(c.eax, c.ebx);  // 005A080E mov [eax], ebx
    c.eax = c.esp;  // 005A0810 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005A0812 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 005A0816 mov [eax], esi
    CallAt(c, 0x0056B3E0, 0x005A081D);  // 005A0818 call 0x0056B3E0
    c.ecx = R32(c.esp + 0x284u);  // 005A081D mov ecx, [esp+0x284]
    c.esp = c.esp + 0x4u;  // 005A0824 add esp, 0x04
    W32(c.eax, c.ecx);  // 005A0827 mov [eax], ecx
    Push(c, 0x807710u);  // 005A0829 push 0x807710
    c.ecx = c.esp + 0x28u;  // 005A082E lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x005A0837);  // 005A0832 call 0x0011EB50
    c.edx = c.esp + 0x24u;  // 005A0837 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005A083B push edx
    c.ecx = c.esp + 0x18u;  // 005A083C lea ecx, [esp+0x18]
    W8(c.esp + 0x270u, uint8_t(0x3u));  // 005A0840 mov byte ptr [esp+0x270], 0x03
    CallAt(c, 0x00119EC0, 0x005A084D);  // 005A0848 call 0x00119EC0
    c.ecx = c.esp + 0x24u;  // 005A084D lea ecx, [esp+0x24]
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A0851 mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A085D);  // 005A0858 call 0x0011D640
    Push(c, 0xA2ADDu);  // 005A085D push 0xA2ADD
    Push(c, c.esi);  // 005A0862 push esi
    CallAt(c, R32(0x922B94u), 0x005A0869);  // 005A0863 call [0x00922B94]
    c.eax = c.esp + 0x288u;  // 005A0869 lea eax, [esp+0x288]
    Push(c, c.eax);  // 005A0870 push eax
    Push(c, c.esi);  // 005A0871 push esi
    CallAt(c, R32(0x92287Cu), 0x005A0878);  // 005A0872 call [0x0092287C]
    Push(c, c.ebx);  // 005A0878 push ebx
    Push(c, c.esi);  // 005A0879 push esi
    CallAt(c, R32(0x922560u), 0x005A0880);  // 005A087A call [0x00922560]
    Push(c, c.esi);  // 005A0880 push esi
    CallAt(c, R32(0x922568u), 0x005A0887);  // 005A0881 call [0x00922568]
    c.esp = c.esp + 0x1Cu;  // 005A0887 add esp, 0x1C
    Push(c, 0x7FAA1Cu);  // 005A088A push 0x7FAA1C
    c.ecx = c.esp + 0x5Cu;  // 005A088F lea ecx, [esp+0x5C]
    CallAt(c, 0x0011EB50, 0x005A0898);  // 005A0893 call 0x0011EB50
    c.ecx = c.esp + 0x58u;  // 005A0898 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 005A089C push ecx
    c.ecx = c.esp + 0x18u;  // 005A089D lea ecx, [esp+0x18]
    W8(c.esp + 0x270u, uint8_t(0x4u));  // 005A08A1 mov byte ptr [esp+0x270], 0x04
    CallAt(c, 0x0011A0A0, 0x005A08AE);  // 005A08A9 call 0x0011A0A0
    c.ecx = c.esp + 0x58u;  // 005A08AE lea ecx, [esp+0x58]
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A08B2 mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A08BE);  // 005A08B9 call 0x0011D640
    if (uint32_t(R8(c.esp + 0x284u)) != (c.ebx & 0xFF)) {  // 005A08C5 jz 0x005A08DB
        Push(c, c.ecx);  // 005A08C7 push ecx
        c.eax = c.esp;  // 005A08C8 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 005A08CA mov [esp+0x1C], esp
        W32(c.eax, c.esi);  // 005A08CE mov [eax], esi
        CallAt(c, 0x0056A930, 0x005A08D5);  // 005A08D0 call 0x0056A930
        c.esp = c.esp + 0x4u;  // 005A08D5 add esp, 0x04
        W8(c.eax, uint8_t(0x1u));  // 005A08D8 mov byte ptr [eax], 0x01
    }
    c.eax = R32(0x921E54u);  // 005A08DB mov eax, [0x00921E54]
    if (c.eax != c.ebx) {  // 005A08E2 jz 0x005A08E9
        c.ecx = c.eax + 0x4u;  // 005A08E4 lea ecx, [eax+0x04]
        goto loc_005A08EB;  // 005A08E7 jmp 0x005A08EB
    }
    c.ecx = 0u;  // 005A08E9 xor ecx, ecx
loc_005A08EB:
    c.edx = c.esp + 0x14u;  // 005A08EB lea edx, [esp+0x14]
    Push(c, c.edx);  // 005A08EF push edx
    Push(c, c.ecx);  // 005A08F0 push ecx
    c.ecx = R32(c.ecx);  // 005A08F1 mov ecx, [ecx]
    c.eax = c.esp;  // 005A08F3 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005A08F5 mov [esp+0x20], esp
    Push(c, 0x56FCB0u);  // 005A08F9 push 0x56FCB0
    Push(c, c.ebx);  // 005A08FE push ebx
    Push(c, c.ebx);  // 005A08FF push ebx
    Push(c, c.ebx);  // 005A0900 push ebx
    Push(c, c.ebx);  // 005A0901 push ebx
    W32(c.eax, c.ecx);  // 005A0902 mov [eax], ecx
    CallAt(c, 0x0045A6D0, 0x005A0909);  // 005A0904 call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 005A0909 add esp, 0x1C
    Push(c, 0x83AB98u);  // 005A090C push 0x83AB98
    c.ecx = c.esp + 0xD8u;  // 005A0911 lea ecx, [esp+0xD8]
    CallAt(c, 0x0011EB50, 0x005A091D);  // 005A0918 call 0x0011EB50
    c.edi = c.eax;  // 005A091D mov edi, eax
    c.edx = c.esp + 0x114u;  // 005A091F lea edx, [esp+0x114]
    Push(c, c.edx);  // 005A0926 push edx
    c.ecx = c.esp + 0x18u;  // 005A0927 lea ecx, [esp+0x18]
    W8(c.esp + 0x270u, uint8_t(0x5u));  // 005A092B mov byte ptr [esp+0x270], 0x05
    CallAt(c, 0x00119DA0, 0x005A0938);  // 005A0933 call 0x00119DA0
    Push(c, c.ebx);  // 005A0938 push ebx
    Push(c, c.eax);  // 005A0939 push eax
    Push(c, c.edi);  // 005A093A push edi
    CallAt(c, R32(0x9222F0u), 0x005A0941);  // 005A093B call [0x009222F0]
    c.edi = c.eax;  // 005A0941 mov edi, eax
    c.esp = c.esp + 0xCu;  // 005A0943 add esp, 0x0C
    c.ecx = c.esp + 0xD4u;  // 005A0946 lea ecx, [esp+0xD4]
    W32(c.esp + 0x18u, c.edi);  // 005A094D mov [esp+0x18], edi
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A0951 mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A095D);  // 005A0958 call 0x0011D640
    c.ecx = R32(0x921E54u);  // 005A095D mov ecx, [0x00921E54]
    Push(c, c.ebx);  // 005A0963 push ebx
    c.ecx = c.ecx + 0xD28u;  // 005A0964 add ecx, 0xD28
    CallAt(c, 0x0045CDB0, 0x005A096F);  // 005A096A call 0x0045CDB0
    Push(c, c.ebx);  // 005A096F push ebx
    Push(c, c.eax);  // 005A0970 push eax
    Push(c, c.edi);  // 005A0971 push edi
    CallAt(c, R32(0x922548u), 0x005A0978);  // 005A0972 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005A0978 add esp, 0x0C
    c.eax = c.esp + 0x12Cu;  // 005A097B lea eax, [esp+0x12C]
    Push(c, c.eax);  // 005A0982 push eax
    c.ecx = c.esp + 0x284u;  // 005A0983 lea ecx, [esp+0x284]
    CallAt(c, 0x0011B240, 0x005A098F);  // 005A098A call 0x0011B240
    Push(c, c.eax);  // 005A098F push eax
    c.ecx = c.esp + 0x1Cu;  // 005A0990 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119FC0, 0x005A0999);  // 005A0994 call 0x00119FC0
    Push(c, c.esi);  // 005A0999 push esi
    Push(c, c.edi);  // 005A099A push edi
    CallAt(c, R32(0x9224FCu), 0x005A09A1);  // 005A099B call [0x009224FC]
    c.ecx = R32(0x921E54u);  // 005A09A1 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A09A7 add esp, 0x08
    Push(c, c.ebx);  // 005A09AA push ebx
    c.ecx = c.ecx + 0xD90u;  // 005A09AB add ecx, 0xD90
    CallAt(c, 0x0045CF10, 0x005A09B6);  // 005A09B1 call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A09B6 cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A09BA push eax
    Push(c, c.edi);  // 005A09BB push edi
    CallAt(c, R32(0x922B94u), 0x005A09C2);  // 005A09BC call [0x00922B94]
    c.ecx = R32(0x921E54u);  // 005A09C2 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A09C8 add esp, 0x08
    Push(c, c.ebx);  // 005A09CB push ebx
    c.ecx = c.ecx + 0xD90u;  // 005A09CC add ecx, 0xD90
    CallAt(c, 0x0045CF10, 0x005A09D7);  // 005A09D2 call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A09D7 cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A09DB push eax
    Push(c, c.edi);  // 005A09DC push edi
    CallAt(c, R32(0x922C34u), 0x005A09E3);  // 005A09DD call [0x00922C34]
    c.esp = c.esp + 0x4u;  // 005A09E3 add esp, 0x04
    c.eax = c.esp;  // 005A09E6 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A09E8 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A09EC mov [eax], edi
    CallAt(c, 0x0056B940, 0x005A09F3);  // 005A09EE call 0x0056B940
    c.ecx = R32(0x921E54u);  // 005A09F3 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005A09F9 add esp, 0x04
    c.ebp = c.eax;  // 005A09FC mov ebp, eax
    Push(c, c.ebx);  // 005A09FE push ebx
    c.ecx = c.ecx + 0xD90u;  // 005A09FF add ecx, 0xD90
    CallAt(c, 0x0045CF10, 0x005A0A0A);  // 005A0A05 call 0x0045CF10
    c.ecx = R32(c.eax);  // 005A0A0A mov ecx, [eax]
    c.edx = c.esp + 0x98u;  // 005A0A0C lea edx, [esp+0x98]
    W32(c.ebp, c.ecx);  // 005A0A13 mov [ebp], ecx
    Push(c, c.edx);  // 005A0A16 push edx
    c.ecx = c.esp + 0x18u;  // 005A0A17 lea ecx, [esp+0x18]
    CallAt(c, 0x00119EF0, 0x005A0A20);  // 005A0A1B call 0x00119EF0
    Push(c, 0x807708u);  // 005A0A20 push 0x807708
    Push(c, c.eax);  // 005A0A25 push eax
    c.eax = c.esp + 0x98u;  // 005A0A26 lea eax, [esp+0x98]
    Push(c, c.eax);  // 005A0A2D push eax
    W8(c.esp + 0x278u, uint8_t(0x6u));  // 005A0A2E mov byte ptr [esp+0x278], 0x06
    CallAt(c, 0x0011EEC0, 0x005A0A3B);  // 005A0A36 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 005A0A3B add esp, 0x0C
    Push(c, c.eax);  // 005A0A3E push eax
    c.ecx = c.esp + 0x1Cu;  // 005A0A3F lea ecx, [esp+0x1C]
    W8(c.esp + 0x270u, uint8_t(0x7u));  // 005A0A43 mov byte ptr [esp+0x270], 0x07
    CallAt(c, 0x00119EC0, 0x005A0A50);  // 005A0A4B call 0x00119EC0
    c.ecx = c.esp + 0x90u;  // 005A0A50 lea ecx, [esp+0x90]
    W8(c.esp + 0x26Cu, uint8_t(0x6u));  // 005A0A57 mov byte ptr [esp+0x26C], 0x06
    CallAt(c, 0x0011D640, 0x005A0A64);  // 005A0A5F call 0x0011D640
    c.ecx = c.esp + 0x98u;  // 005A0A64 lea ecx, [esp+0x98]
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A0A6B mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A0A77);  // 005A0A72 call 0x0011D640
    Push(c, c.ecx);  // 005A0A77 push ecx
    c.eax = c.esp;  // 005A0A78 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A0A7A mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A0A7E mov [eax], edi
    CallAt(c, 0x0056BAF0, 0x005A0A85);  // 005A0A80 call 0x0056BAF0
    W32(c.eax, c.ebx);  // 005A0A85 mov [eax], ebx
    c.eax = c.esp;  // 005A0A87 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A0A89 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A0A8D mov [eax], edi
    CallAt(c, 0x0056B770, 0x005A0A94);  // 005A0A8F call 0x0056B770
    W32(c.eax, c.ebx);  // 005A0A94 mov [eax], ebx
    c.eax = c.esp;  // 005A0A96 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A0A98 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A0A9C mov [eax], edi
    CallAt(c, 0x0056AED0, 0x005A0AA3);  // 005A0A9E call 0x0056AED0
    W32(c.eax, c.ebx);  // 005A0AA3 mov [eax], ebx
    c.eax = c.esp;  // 005A0AA5 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A0AA7 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A0AAB mov [eax], edi
    CallAt(c, 0x0056ABD0, 0x005A0AB2);  // 005A0AAD call 0x0056ABD0
    W32(c.eax, c.esi);  // 005A0AB2 mov [eax], esi
    c.eax = c.esp;  // 005A0AB4 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A0AB6 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005A0ABA mov [eax], esi
    CallAt(c, 0x0056B2B0, 0x005A0AC1);  // 005A0ABC call 0x0056B2B0
    W32(c.esp + 0x14u, c.esp);  // 005A0AC1 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A0AC5 mov [eax], edi
    c.eax = c.esp;  // 005A0AC7 mov eax, esp
    Push(c, 0x590A40u);  // 005A0AC9 push 0x590A40
    Push(c, c.ebx);  // 005A0ACE push ebx
    Push(c, c.ebx);  // 005A0ACF push ebx
    Push(c, c.ebx);  // 005A0AD0 push ebx
    Push(c, c.ebx);  // 005A0AD1 push ebx
    W32(c.eax, c.edi);  // 005A0AD2 mov [eax], edi
    CallAt(c, 0x0011A910, 0x005A0AD9);  // 005A0AD4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005A0AD9 add esp, 0x18
    Push(c, 0x83AB98u);  // 005A0ADC push 0x83AB98
    c.ecx = c.esp + 0xA4u;  // 005A0AE1 lea ecx, [esp+0xA4]
    CallAt(c, 0x0011EB50, 0x005A0AED);  // 005A0AE8 call 0x0011EB50
    c.edi = c.eax;  // 005A0AED mov edi, eax
    c.ecx = c.esp + 0x234u;  // 005A0AEF lea ecx, [esp+0x234]
    Push(c, c.ecx);  // 005A0AF6 push ecx
    c.ecx = c.esp + 0x18u;  // 005A0AF7 lea ecx, [esp+0x18]
    W8(c.esp + 0x270u, uint8_t(0x8u));  // 005A0AFB mov byte ptr [esp+0x270], 0x08
    CallAt(c, 0x00119DA0, 0x005A0B08);  // 005A0B03 call 0x00119DA0
    Push(c, c.ebx);  // 005A0B08 push ebx
    Push(c, c.eax);  // 005A0B09 push eax
    Push(c, c.edi);  // 005A0B0A push edi
    CallAt(c, R32(0x9222F0u), 0x005A0B11);  // 005A0B0B call [0x009222F0]
    c.edi = c.eax;  // 005A0B11 mov edi, eax
    c.esp = c.esp + 0xCu;  // 005A0B13 add esp, 0x0C
    W32(c.esp + 0x18u, c.edi);  // 005A0B16 mov [esp+0x18], edi
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A0B1A mov byte ptr [esp+0x26C], bl
    c.ecx = c.esp + 0xA0u;  // 005A0B21 lea ecx, [esp+0xA0]
    CallAt(c, 0x0011D640, 0x005A0B2D);  // 005A0B28 call 0x0011D640
    c.ecx = R32(0x921E54u);  // 005A0B2D mov ecx, [0x00921E54]
    Push(c, 0x1u);  // 005A0B33 push 0x01
    c.ecx = c.ecx + 0xD28u;  // 005A0B35 add ecx, 0xD28
    CallAt(c, 0x0045CDB0, 0x005A0B40);  // 005A0B3B call 0x0045CDB0
    Push(c, c.ebx);  // 005A0B40 push ebx
    Push(c, c.eax);  // 005A0B41 push eax
    Push(c, c.edi);  // 005A0B42 push edi
    CallAt(c, R32(0x922548u), 0x005A0B49);  // 005A0B43 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005A0B49 add esp, 0x0C
    c.edx = c.esp + 0x144u;  // 005A0B4C lea edx, [esp+0x144]
    Push(c, c.edx);  // 005A0B53 push edx
    c.ecx = c.esp + 0x284u;  // 005A0B54 lea ecx, [esp+0x284]
    CallAt(c, 0x0011B240, 0x005A0B60);  // 005A0B5B call 0x0011B240
    Push(c, c.eax);  // 005A0B60 push eax
    c.ecx = c.esp + 0x1Cu;  // 005A0B61 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119FC0, 0x005A0B6A);  // 005A0B65 call 0x00119FC0
    Push(c, c.esi);  // 005A0B6A push esi
    Push(c, c.edi);  // 005A0B6B push edi
    CallAt(c, R32(0x9224FCu), 0x005A0B72);  // 005A0B6C call [0x009224FC]
    c.ecx = R32(0x921E54u);  // 005A0B72 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A0B78 add esp, 0x08
    Push(c, 0x1u);  // 005A0B7B push 0x01
    c.ecx = c.ecx + 0xD90u;  // 005A0B7D add ecx, 0xD90
    CallAt(c, 0x0045CF10, 0x005A0B88);  // 005A0B83 call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A0B88 cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A0B8C push eax
    Push(c, c.edi);  // 005A0B8D push edi
    CallAt(c, R32(0x922B94u), 0x005A0B94);  // 005A0B8E call [0x00922B94]
    c.ecx = R32(0x921E54u);  // 005A0B94 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A0B9A add esp, 0x08
    Push(c, 0x1u);  // 005A0B9D push 0x01
    c.ecx = c.ecx + 0xD90u;  // 005A0B9F add ecx, 0xD90
    CallAt(c, 0x0045CF10, 0x005A0BAA);  // 005A0BA5 call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A0BAA cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A0BAE push eax
    Push(c, c.edi);  // 005A0BAF push edi
    CallAt(c, R32(0x922C34u), 0x005A0BB6);  // 005A0BB0 call [0x00922C34]
    c.esp = c.esp + 0x4u;  // 005A0BB6 add esp, 0x04
    c.eax = c.esp;  // 005A0BB9 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A0BBB mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A0BBF mov [eax], edi
    CallAt(c, 0x0056B940, 0x005A0BC6);  // 005A0BC1 call 0x0056B940
    c.ecx = R32(0x921E54u);  // 005A0BC6 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005A0BCC add esp, 0x04
    Push(c, 0x1u);  // 005A0BCF push 0x01
    c.ecx = c.ecx + 0xD90u;  // 005A0BD1 add ecx, 0xD90
    c.ebp = c.eax;  // 005A0BD7 mov ebp, eax
    CallAt(c, 0x0045CF10, 0x005A0BDE);  // 005A0BD9 call 0x0045CF10
    c.eax = R32(c.eax);  // 005A0BDE mov eax, [eax]
    c.ecx = c.esp + 0xF0u;  // 005A0BE0 lea ecx, [esp+0xF0]
    Push(c, c.ecx);  // 005A0BE7 push ecx
    c.ecx = c.esp + 0x18u;  // 005A0BE8 lea ecx, [esp+0x18]
    W32(c.ebp, c.eax);  // 005A0BEC mov [ebp], eax
    CallAt(c, 0x00119EF0, 0x005A0BF4);  // 005A0BEF call 0x00119EF0
    Push(c, 0x807700u);  // 005A0BF4 push 0x807700
    Push(c, c.eax);  // 005A0BF9 push eax
    c.edx = c.esp + 0x8Cu;  // 005A0BFA lea edx, [esp+0x8C]
    Push(c, c.edx);  // 005A0C01 push edx
    W8(c.esp + 0x278u, uint8_t(0x9u));  // 005A0C02 mov byte ptr [esp+0x278], 0x09
    CallAt(c, 0x0011EEC0, 0x005A0C0F);  // 005A0C0A call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 005A0C0F add esp, 0x0C
    Push(c, c.eax);  // 005A0C12 push eax
    c.ecx = c.esp + 0x1Cu;  // 005A0C13 lea ecx, [esp+0x1C]
    W8(c.esp + 0x270u, uint8_t(0xAu));  // 005A0C17 mov byte ptr [esp+0x270], 0x0A
    CallAt(c, 0x00119EC0, 0x005A0C24);  // 005A0C1F call 0x00119EC0
    c.ecx = c.esp + 0x84u;  // 005A0C24 lea ecx, [esp+0x84]
    W8(c.esp + 0x26Cu, uint8_t(0x9u));  // 005A0C2B mov byte ptr [esp+0x26C], 0x09
    CallAt(c, 0x0011D640, 0x005A0C38);  // 005A0C33 call 0x0011D640
    c.ecx = c.esp + 0xF0u;  // 005A0C38 lea ecx, [esp+0xF0]
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A0C3F mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A0C4B);  // 005A0C46 call 0x0011D640
    Push(c, c.ecx);  // 005A0C4B push ecx
    c.eax = c.esp;  // 005A0C4C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A0C4E mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A0C52 mov [eax], edi
    CallAt(c, 0x0056BAF0, 0x005A0C59);  // 005A0C54 call 0x0056BAF0
    W32(c.eax, c.ebx);  // 005A0C59 mov [eax], ebx
    W32(c.esp + 0x14u, c.esp);  // 005A0C5B mov [esp+0x14], esp
    c.eax = c.esp;  // 005A0C5F mov eax, esp
    W32(c.eax, c.edi);  // 005A0C61 mov [eax], edi
    CallAt(c, 0x0056B770, 0x005A0C68);  // 005A0C63 call 0x0056B770
    W32(c.eax, 0x1u);  // 005A0C68 mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 005A0C6E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A0C70 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A0C74 mov [eax], edi
    CallAt(c, 0x0056AED0, 0x005A0C7B);  // 005A0C76 call 0x0056AED0
    W32(c.eax, 0x1u);  // 005A0C7B mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 005A0C81 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A0C83 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A0C87 mov [eax], edi
    CallAt(c, 0x0056B990, 0x005A0C8E);  // 005A0C89 call 0x0056B990
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 005A0C8E mov byte ptr [eax], bl
    c.eax = c.esp;  // 005A0C90 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A0C92 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A0C96 mov [eax], edi
    CallAt(c, 0x0056B060, 0x005A0C9D);  // 005A0C98 call 0x0056B060
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 005A0C9D mov byte ptr [eax], bl
    c.eax = c.esp;  // 005A0C9F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A0CA1 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A0CA5 mov [eax], edi
    CallAt(c, 0x0056B420, 0x005A0CAC);  // 005A0CA7 call 0x0056B420
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 005A0CAC mov byte ptr [eax], bl
    c.eax = c.esp;  // 005A0CAE mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A0CB0 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A0CB4 mov [eax], edi
    CallAt(c, 0x0056ABD0, 0x005A0CBB);  // 005A0CB6 call 0x0056ABD0
    W32(c.eax, c.esi);  // 005A0CBB mov [eax], esi
    c.eax = c.esp;  // 005A0CBD mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A0CBF mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005A0CC3 mov [eax], esi
    CallAt(c, 0x0056B580, 0x005A0CCA);  // 005A0CC5 call 0x0056B580
    W32(c.esp + 0x14u, c.esp);  // 005A0CCA mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A0CCE mov [eax], edi
    c.eax = c.esp;  // 005A0CD0 mov eax, esp
    Push(c, 0x590A40u);  // 005A0CD2 push 0x590A40
    Push(c, c.ebx);  // 005A0CD7 push ebx
    Push(c, c.ebx);  // 005A0CD8 push ebx
    Push(c, c.ebx);  // 005A0CD9 push ebx
    Push(c, c.ebx);  // 005A0CDA push ebx
    W32(c.eax, c.edi);  // 005A0CDB mov [eax], edi
    CallAt(c, 0x0011A910, 0x005A0CE2);  // 005A0CDD call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005A0CE2 add esp, 0x18
    Push(c, 0x83AB98u);  // 005A0CE5 push 0x83AB98
    c.ecx = c.esp + 0x90u;  // 005A0CEA lea ecx, [esp+0x90]
    CallAt(c, 0x0011EB50, 0x005A0CF6);  // 005A0CF1 call 0x0011EB50
    c.edi = c.eax;  // 005A0CF6 mov edi, eax
    c.eax = c.esp + 0x1D4u;  // 005A0CF8 lea eax, [esp+0x1D4]
    Push(c, c.eax);  // 005A0CFF push eax
    c.ecx = c.esp + 0x18u;  // 005A0D00 lea ecx, [esp+0x18]
    W8(c.esp + 0x270u, uint8_t(0xBu));  // 005A0D04 mov byte ptr [esp+0x270], 0x0B
    CallAt(c, 0x00119DA0, 0x005A0D11);  // 005A0D0C call 0x00119DA0
    Push(c, c.ebx);  // 005A0D11 push ebx
    Push(c, c.eax);  // 005A0D12 push eax
    Push(c, c.edi);  // 005A0D13 push edi
    CallAt(c, R32(0x9222F0u), 0x005A0D1A);  // 005A0D14 call [0x009222F0]
    c.edi = c.eax;  // 005A0D1A mov edi, eax
    c.esp = c.esp + 0xCu;  // 005A0D1C add esp, 0x0C
    c.ecx = c.esp + 0x8Cu;  // 005A0D1F lea ecx, [esp+0x8C]
    W32(c.esp + 0x18u, c.edi);  // 005A0D26 mov [esp+0x18], edi
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A0D2A mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A0D36);  // 005A0D31 call 0x0011D640
    c.ecx = R32(0x921E54u);  // 005A0D36 mov ecx, [0x00921E54]
    Push(c, 0x2u);  // 005A0D3C push 0x02
    c.ecx = c.ecx + 0xD28u;  // 005A0D3E add ecx, 0xD28
    CallAt(c, 0x0045CDB0, 0x005A0D49);  // 005A0D44 call 0x0045CDB0
    Push(c, c.ebx);  // 005A0D49 push ebx
    Push(c, c.eax);  // 005A0D4A push eax
    Push(c, c.edi);  // 005A0D4B push edi
    CallAt(c, R32(0x922548u), 0x005A0D52);  // 005A0D4C call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005A0D52 add esp, 0x0C
    c.ecx = c.esp + 0x15Cu;  // 005A0D55 lea ecx, [esp+0x15C]
    Push(c, c.ecx);  // 005A0D5C push ecx
    c.ecx = c.esp + 0x284u;  // 005A0D5D lea ecx, [esp+0x284]
    CallAt(c, 0x0011B240, 0x005A0D69);  // 005A0D64 call 0x0011B240
    Push(c, c.eax);  // 005A0D69 push eax
    c.ecx = c.esp + 0x1Cu;  // 005A0D6A lea ecx, [esp+0x1C]
    CallAt(c, 0x00119FC0, 0x005A0D73);  // 005A0D6E call 0x00119FC0
    Push(c, c.esi);  // 005A0D73 push esi
    Push(c, c.edi);  // 005A0D74 push edi
    CallAt(c, R32(0x9224FCu), 0x005A0D7B);  // 005A0D75 call [0x009224FC]
    c.ecx = R32(0x921E54u);  // 005A0D7B mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A0D81 add esp, 0x08
    Push(c, 0x2u);  // 005A0D84 push 0x02
    c.ecx = c.ecx + 0xD90u;  // 005A0D86 add ecx, 0xD90
    CallAt(c, 0x0045CF10, 0x005A0D91);  // 005A0D8C call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A0D91 cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A0D95 push eax
    Push(c, c.edi);  // 005A0D96 push edi
    CallAt(c, R32(0x922B94u), 0x005A0D9D);  // 005A0D97 call [0x00922B94]
    c.ecx = R32(0x921E54u);  // 005A0D9D mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A0DA3 add esp, 0x08
    Push(c, 0x2u);  // 005A0DA6 push 0x02
    c.ecx = c.ecx + 0xD90u;  // 005A0DA8 add ecx, 0xD90
    CallAt(c, 0x0045CF10, 0x005A0DB3);  // 005A0DAE call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A0DB3 cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A0DB7 push eax
    Push(c, c.edi);  // 005A0DB8 push edi
    CallAt(c, R32(0x922C34u), 0x005A0DBF);  // 005A0DB9 call [0x00922C34]
    c.esp = c.esp + 0x4u;  // 005A0DBF add esp, 0x04
    c.eax = c.esp;  // 005A0DC2 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A0DC4 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A0DC8 mov [eax], edi
    CallAt(c, 0x0056B940, 0x005A0DCF);  // 005A0DCA call 0x0056B940
    c.ecx = R32(0x921E54u);  // 005A0DCF mov ecx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005A0DD5 add esp, 0x04
    Push(c, 0x2u);  // 005A0DD8 push 0x02
    c.ecx = c.ecx + 0xD90u;  // 005A0DDA add ecx, 0xD90
    c.ebp = c.eax;  // 005A0DE0 mov ebp, eax
    CallAt(c, 0x0045CF10, 0x005A0DE7);  // 005A0DE2 call 0x0045CF10
    c.edx = R32(c.eax);  // 005A0DE7 mov edx, [eax]
    c.eax = c.esp + 0x94u;  // 005A0DE9 lea eax, [esp+0x94]
    Push(c, c.eax);  // 005A0DF0 push eax
    c.ecx = c.esp + 0x18u;  // 005A0DF1 lea ecx, [esp+0x18]
    W32(c.ebp, c.edx);  // 005A0DF5 mov [ebp], edx
    CallAt(c, 0x00119EF0, 0x005A0DFD);  // 005A0DF8 call 0x00119EF0
    Push(c, 0x8076F8u);  // 005A0DFD push 0x8076F8
    Push(c, c.eax);  // 005A0E02 push eax
    c.ecx = c.esp + 0x100u;  // 005A0E03 lea ecx, [esp+0x100]
    Push(c, c.ecx);  // 005A0E0A push ecx
    W8(c.esp + 0x278u, uint8_t(0xCu));  // 005A0E0B mov byte ptr [esp+0x278], 0x0C
    CallAt(c, 0x0011EEC0, 0x005A0E18);  // 005A0E13 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 005A0E18 add esp, 0x0C
    Push(c, c.eax);  // 005A0E1B push eax
    c.ecx = c.esp + 0x1Cu;  // 005A0E1C lea ecx, [esp+0x1C]
    W8(c.esp + 0x270u, uint8_t(0xDu));  // 005A0E20 mov byte ptr [esp+0x270], 0x0D
    CallAt(c, 0x00119EC0, 0x005A0E2D);  // 005A0E28 call 0x00119EC0
    c.ecx = c.esp + 0xF8u;  // 005A0E2D lea ecx, [esp+0xF8]
    W8(c.esp + 0x26Cu, uint8_t(0xCu));  // 005A0E34 mov byte ptr [esp+0x26C], 0x0C
    CallAt(c, 0x0011D640, 0x005A0E41);  // 005A0E3C call 0x0011D640
    c.ecx = c.esp + 0x94u;  // 005A0E41 lea ecx, [esp+0x94]
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A0E48 mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A0E54);  // 005A0E4F call 0x0011D640
    Push(c, c.ecx);  // 005A0E54 push ecx
    c.eax = c.esp;  // 005A0E55 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A0E57 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A0E5B mov [eax], edi
    CallAt(c, 0x0056BAF0, 0x005A0E62);  // 005A0E5D call 0x0056BAF0
    W32(c.eax, c.ebx);  // 005A0E62 mov [eax], ebx
    c.eax = c.esp;  // 005A0E64 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A0E66 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A0E6A mov [eax], edi
    CallAt(c, 0x0056B770, 0x005A0E71);  // 005A0E6C call 0x0056B770
    W32(c.eax, 0x2u);  // 005A0E71 mov dword ptr [eax], 0x02
    c.eax = c.esp;  // 005A0E77 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A0E79 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A0E7D mov [eax], edi
    CallAt(c, 0x0056AED0, 0x005A0E84);  // 005A0E7F call 0x0056AED0
    W32(c.eax, 0x2u);  // 005A0E84 mov dword ptr [eax], 0x02
    c.eax = c.esp;  // 005A0E8A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A0E8C mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A0E90 mov [eax], edi
    CallAt(c, 0x0056B990, 0x005A0E97);  // 005A0E92 call 0x0056B990
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 005A0E97 mov byte ptr [eax], bl
    c.eax = c.esp;  // 005A0E99 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A0E9B mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A0E9F mov [eax], edi
    CallAt(c, 0x0056B060, 0x005A0EA6);  // 005A0EA1 call 0x0056B060
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 005A0EA6 mov byte ptr [eax], bl
    c.eax = c.esp;  // 005A0EA8 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A0EAA mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A0EAE mov [eax], edi
    CallAt(c, 0x0056B420, 0x005A0EB5);  // 005A0EB0 call 0x0056B420
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 005A0EB5 mov byte ptr [eax], bl
    c.eax = c.esp;  // 005A0EB7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A0EB9 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A0EBD mov [eax], edi
    CallAt(c, 0x0056ABD0, 0x005A0EC4);  // 005A0EBF call 0x0056ABD0
    W32(c.eax, c.esi);  // 005A0EC4 mov [eax], esi
    c.eax = c.esp;  // 005A0EC6 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A0EC8 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005A0ECC mov [eax], esi
    CallAt(c, 0x0056AA20, 0x005A0ED3);  // 005A0ECE call 0x0056AA20
    W32(c.esp + 0x14u, c.esp);  // 005A0ED3 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A0ED7 mov [eax], edi
    c.eax = c.esp;  // 005A0ED9 mov eax, esp
    Push(c, 0x590A40u);  // 005A0EDB push 0x590A40
    Push(c, c.ebx);  // 005A0EE0 push ebx
    Push(c, c.ebx);  // 005A0EE1 push ebx
    Push(c, c.ebx);  // 005A0EE2 push ebx
    Push(c, c.ebx);  // 005A0EE3 push ebx
    W32(c.eax, c.edi);  // 005A0EE4 mov [eax], edi
    CallAt(c, 0x0011A910, 0x005A0EEB);  // 005A0EE6 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005A0EEB add esp, 0x18
    Push(c, 0x83AB98u);  // 005A0EEE push 0x83AB98
    c.ecx = c.esp + 0x104u;  // 005A0EF3 lea ecx, [esp+0x104]
    CallAt(c, 0x0011EB50, 0x005A0EFF);  // 005A0EFA call 0x0011EB50
    c.edi = c.eax;  // 005A0EFF mov edi, eax
    c.edx = c.esp + 0x21Cu;  // 005A0F01 lea edx, [esp+0x21C]
    Push(c, c.edx);  // 005A0F08 push edx
    c.ecx = c.esp + 0x18u;  // 005A0F09 lea ecx, [esp+0x18]
    W8(c.esp + 0x270u, uint8_t(0xEu));  // 005A0F0D mov byte ptr [esp+0x270], 0x0E
    CallAt(c, 0x00119DA0, 0x005A0F1A);  // 005A0F15 call 0x00119DA0
    Push(c, c.ebx);  // 005A0F1A push ebx
    Push(c, c.eax);  // 005A0F1B push eax
    Push(c, c.edi);  // 005A0F1C push edi
    CallAt(c, R32(0x9222F0u), 0x005A0F23);  // 005A0F1D call [0x009222F0]
    c.edi = c.eax;  // 005A0F23 mov edi, eax
    c.esp = c.esp + 0xCu;  // 005A0F25 add esp, 0x0C
    c.ecx = c.esp + 0x100u;  // 005A0F28 lea ecx, [esp+0x100]
    W32(c.esp + 0x18u, c.edi);  // 005A0F2F mov [esp+0x18], edi
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A0F33 mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A0F3F);  // 005A0F3A call 0x0011D640
    c.ecx = R32(0x921E54u);  // 005A0F3F mov ecx, [0x00921E54]
    Push(c, 0x3u);  // 005A0F45 push 0x03
    c.ecx = c.ecx + 0xD28u;  // 005A0F47 add ecx, 0xD28
    CallAt(c, 0x0045CDB0, 0x005A0F52);  // 005A0F4D call 0x0045CDB0
    Push(c, c.ebx);  // 005A0F52 push ebx
    Push(c, c.eax);  // 005A0F53 push eax
    Push(c, c.edi);  // 005A0F54 push edi
    CallAt(c, R32(0x922548u), 0x005A0F5B);  // 005A0F55 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005A0F5B add esp, 0x0C
    c.eax = c.esp + 0x174u;  // 005A0F5E lea eax, [esp+0x174]
    Push(c, c.eax);  // 005A0F65 push eax
    c.ecx = c.esp + 0x284u;  // 005A0F66 lea ecx, [esp+0x284]
    CallAt(c, 0x0011B240, 0x005A0F72);  // 005A0F6D call 0x0011B240
    Push(c, c.eax);  // 005A0F72 push eax
    c.ecx = c.esp + 0x1Cu;  // 005A0F73 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119FC0, 0x005A0F7C);  // 005A0F77 call 0x00119FC0
    Push(c, c.esi);  // 005A0F7C push esi
    Push(c, c.edi);  // 005A0F7D push edi
    CallAt(c, R32(0x9224FCu), 0x005A0F84);  // 005A0F7E call [0x009224FC]
    c.ecx = R32(0x921E54u);  // 005A0F84 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A0F8A add esp, 0x08
    Push(c, 0x3u);  // 005A0F8D push 0x03
    c.ecx = c.ecx + 0xD90u;  // 005A0F8F add ecx, 0xD90
    CallAt(c, 0x0045CF10, 0x005A0F9A);  // 005A0F95 call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A0F9A cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A0F9E push eax
    Push(c, c.edi);  // 005A0F9F push edi
    CallAt(c, R32(0x922B94u), 0x005A0FA6);  // 005A0FA0 call [0x00922B94]
    c.ecx = R32(0x921E54u);  // 005A0FA6 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A0FAC add esp, 0x08
    Push(c, 0x3u);  // 005A0FAF push 0x03
    c.ecx = c.ecx + 0xD90u;  // 005A0FB1 add ecx, 0xD90
    CallAt(c, 0x0045CF10, 0x005A0FBC);  // 005A0FB7 call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A0FBC cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A0FC0 push eax
    Push(c, c.edi);  // 005A0FC1 push edi
    CallAt(c, R32(0x922C34u), 0x005A0FC8);  // 005A0FC2 call [0x00922C34]
    c.esp = c.esp + 0x4u;  // 005A0FC8 add esp, 0x04
    c.eax = c.esp;  // 005A0FCB mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A0FCD mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A0FD1 mov [eax], edi
    CallAt(c, 0x0056B940, 0x005A0FD8);  // 005A0FD3 call 0x0056B940
    c.ecx = R32(0x921E54u);  // 005A0FD8 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005A0FDE add esp, 0x04
    Push(c, 0x3u);  // 005A0FE1 push 0x03
    c.ecx = c.ecx + 0xD90u;  // 005A0FE3 add ecx, 0xD90
    c.ebp = c.eax;  // 005A0FE9 mov ebp, eax
    CallAt(c, 0x0045CF10, 0x005A0FF0);  // 005A0FEB call 0x0045CF10
    c.ecx = R32(c.eax);  // 005A0FF0 mov ecx, [eax]
    c.edx = c.esp + 0x108u;  // 005A0FF2 lea edx, [esp+0x108]
    W32(c.ebp, c.ecx);  // 005A0FF9 mov [ebp], ecx
    Push(c, c.edx);  // 005A0FFC push edx
    c.ecx = c.esp + 0x18u;  // 005A0FFD lea ecx, [esp+0x18]
    CallAt(c, 0x00119EF0, 0x005A1006);  // 005A1001 call 0x00119EF0
    Push(c, 0x8076F0u);  // 005A1006 push 0x8076F0
    Push(c, c.eax);  // 005A100B push eax
    c.eax = c.esp + 0xA4u;  // 005A100C lea eax, [esp+0xA4]
    Push(c, c.eax);  // 005A1013 push eax
    W8(c.esp + 0x278u, uint8_t(0xFu));  // 005A1014 mov byte ptr [esp+0x278], 0x0F
    CallAt(c, 0x0011EEC0, 0x005A1021);  // 005A101C call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 005A1021 add esp, 0x0C
    Push(c, c.eax);  // 005A1024 push eax
    c.ecx = c.esp + 0x1Cu;  // 005A1025 lea ecx, [esp+0x1C]
    W8(c.esp + 0x270u, uint8_t(0x10u));  // 005A1029 mov byte ptr [esp+0x270], 0x10
    CallAt(c, 0x00119EC0, 0x005A1036);  // 005A1031 call 0x00119EC0
    c.ecx = c.esp + 0x9Cu;  // 005A1036 lea ecx, [esp+0x9C]
    W8(c.esp + 0x26Cu, uint8_t(0xFu));  // 005A103D mov byte ptr [esp+0x26C], 0x0F
    CallAt(c, 0x0011D640, 0x005A104A);  // 005A1045 call 0x0011D640
    c.ecx = c.esp + 0x108u;  // 005A104A lea ecx, [esp+0x108]
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A1051 mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A105D);  // 005A1058 call 0x0011D640
    Push(c, c.ecx);  // 005A105D push ecx
    c.eax = c.esp;  // 005A105E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1060 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1064 mov [eax], edi
    CallAt(c, 0x0056BAF0, 0x005A106B);  // 005A1066 call 0x0056BAF0
    W32(c.eax, c.ebx);  // 005A106B mov [eax], ebx
    c.eax = c.esp;  // 005A106D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A106F mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1073 mov [eax], edi
    CallAt(c, 0x0056AED0, 0x005A107A);  // 005A1075 call 0x0056AED0
    W32(c.eax, 0x3u);  // 005A107A mov dword ptr [eax], 0x03
    c.eax = c.esp;  // 005A1080 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1082 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1086 mov [eax], edi
    CallAt(c, 0x0056B770, 0x005A108D);  // 005A1088 call 0x0056B770
    W32(c.eax, 0x3u);  // 005A108D mov dword ptr [eax], 0x03
    c.eax = c.esp;  // 005A1093 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1095 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1099 mov [eax], edi
    CallAt(c, 0x0056ABD0, 0x005A10A0);  // 005A109B call 0x0056ABD0
    W32(c.eax, c.esi);  // 005A10A0 mov [eax], esi
    c.eax = c.esp;  // 005A10A2 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A10A4 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005A10A8 mov [eax], esi
    CallAt(c, 0x0056B630, 0x005A10AF);  // 005A10AA call 0x0056B630
    W32(c.esp + 0x14u, c.esp);  // 005A10AF mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A10B3 mov [eax], edi
    c.eax = c.esp;  // 005A10B5 mov eax, esp
    Push(c, 0x590A40u);  // 005A10B7 push 0x590A40
    Push(c, c.ebx);  // 005A10BC push ebx
    Push(c, c.ebx);  // 005A10BD push ebx
    Push(c, c.ebx);  // 005A10BE push ebx
    Push(c, c.ebx);  // 005A10BF push ebx
    W32(c.eax, c.edi);  // 005A10C0 mov [eax], edi
    CallAt(c, 0x0011A910, 0x005A10C7);  // 005A10C2 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 005A10C7 add esp, 0x14
    c.eax = c.esp;  // 005A10CA mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A10CC mov [esp+0x14], esp
    Push(c, 0x57C1F0u);  // 005A10D0 push 0x57C1F0
    Push(c, c.ebx);  // 005A10D5 push ebx
    Push(c, c.ebx);  // 005A10D6 push ebx
    W32(c.eax, c.esi);  // 005A10D7 mov [eax], esi
    Push(c, c.ebx);  // 005A10D9 push ebx
    Push(c, c.ebx);  // 005A10DA push ebx
    CallAt(c, 0x0011A910, 0x005A10E0);  // 005A10DB call 0x0011A910
    c.esp = c.esp + 0x14u;  // 005A10E0 add esp, 0x14
    c.eax = c.esp;  // 005A10E3 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A10E5 mov [esp+0x14], esp
    Push(c, 0x57B170u);  // 005A10E9 push 0x57B170
    Push(c, c.ebx);  // 005A10EE push ebx
    Push(c, c.ebx);  // 005A10EF push ebx
    Push(c, c.ebx);  // 005A10F0 push ebx
    Push(c, c.ebx);  // 005A10F1 push ebx
    W32(c.eax, c.esi);  // 005A10F2 mov [eax], esi
    CallAt(c, 0x0011A910, 0x005A10F9);  // 005A10F4 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 005A10F9 add esp, 0x14
    c.eax = c.esp;  // 005A10FC mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A10FE mov [esp+0x14], esp
    Push(c, 0x59CDD0u);  // 005A1102 push 0x59CDD0
    Push(c, c.ebx);  // 005A1107 push ebx
    Push(c, c.ebx);  // 005A1108 push ebx
    Push(c, c.ebx);  // 005A1109 push ebx
    Push(c, c.ebx);  // 005A110A push ebx
    W32(c.eax, c.esi);  // 005A110B mov [eax], esi
    CallAt(c, 0x0011A910, 0x005A1112);  // 005A110D call 0x0011A910
    c.esp = c.esp + 0x14u;  // 005A1112 add esp, 0x14
    c.eax = c.esp;  // 005A1115 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1117 mov [esp+0x14], esp
    Push(c, 0x56A280u);  // 005A111B push 0x56A280
    Push(c, c.ebx);  // 005A1120 push ebx
    Push(c, c.ebx);  // 005A1121 push ebx
    Push(c, c.ebx);  // 005A1122 push ebx
    Push(c, c.ebx);  // 005A1123 push ebx
    W32(c.eax, c.esi);  // 005A1124 mov [eax], esi
    CallAt(c, 0x0011A910, 0x005A112B);  // 005A1126 call 0x0011A910
    c.eax = R32(0x921E54u);  // 005A112B mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005A1130 add esp, 0x18
    if (c.eax != c.ebx) {  // 005A1135 jz 0x005A113C
        c.ecx = c.eax + 0x4u;  // 005A1137 lea ecx, [eax+0x04]
        goto loc_005A113E;  // 005A113A jmp 0x005A113E
    }
    c.ecx = 0u;  // 005A113C xor ecx, ecx
loc_005A113E:
    c.edx = c.esp + 0x14u;  // 005A113E lea edx, [esp+0x14]
    Push(c, c.edx);  // 005A1142 push edx
    Push(c, c.ecx);  // 005A1143 push ecx
    c.ecx = R32(c.ecx);  // 005A1144 mov ecx, [ecx]
    c.eax = c.esp;  // 005A1146 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005A1148 mov [esp+0x18], esp
    Push(c, 0x587A50u);  // 005A114C push 0x587A50
    Push(c, c.ebx);  // 005A1151 push ebx
    Push(c, c.ebx);  // 005A1152 push ebx
    Push(c, c.ebx);  // 005A1153 push ebx
    Push(c, c.ebx);  // 005A1154 push ebx
    W32(c.eax, c.ecx);  // 005A1155 mov [eax], ecx
    CallAt(c, 0x0045A6D0, 0x005A115C);  // 005A1157 call 0x0045A6D0
    Push(c, c.esi);  // 005A115C push esi
    CallAt(c, R32(0x922880u), 0x005A1163);  // 005A115D call [0x00922880]
    c.eax = R32(0x921E54u);  // 005A1163 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x8E0u);  // 005A1168 mov ecx, [eax+0x8E0]
    c.esp = c.esp + 0x20u;  // 005A116E add esp, 0x20
    c.ecx = c.ecx + 1u;  // 005A1171 inc ecx
    W32(c.eax + 0x8E0u, c.ecx);  // 005A1172 mov [eax+0x8E0], ecx
    goto loc_005A2917;  // 005A1178 jmp 0x005A2917
loc_005A117D:
    Push(c, 0x8076E8u);  // 005A117D push 0x8076E8
    c.ecx = c.esp + 0x50u;  // 005A1182 lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x005A118B);  // 005A1186 call 0x0011EB50
    Push(c, 0x8076E8u);  // 005A118B push 0x8076E8
    c.ecx = c.esp + 0x30u;  // 005A1190 lea ecx, [esp+0x30]
    W8(c.esp + 0x270u, uint8_t(0x11u));  // 005A1194 mov byte ptr [esp+0x270], 0x11
    CallAt(c, 0x0011EB50, 0x005A11A1);  // 005A119C call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 005A11A1 mov ecx, [0x00921E54]
    Push(c, 0xCu);  // 005A11A7 push 0x0C
    c.ecx = c.ecx + 0xD28u;  // 005A11A9 add ecx, 0xD28
    W8(c.esp + 0x270u, uint8_t(0x12u));  // 005A11AF mov byte ptr [esp+0x270], 0x12
    CallAt(c, 0x0045CDB0, 0x005A11BC);  // 005A11B7 call 0x0045CDB0
    Push(c, c.ebx);  // 005A11BC push ebx
    c.edx = c.esp + 0x74u;  // 005A11BD lea edx, [esp+0x74]
    Push(c, c.edx);  // 005A11C1 push edx
    c.ecx = c.esp + 0x6Cu;  // 005A11C2 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 005A11C6 push ecx
    c.edx = c.esp + 0x58u;  // 005A11C7 lea edx, [esp+0x58]
    Push(c, c.edx);  // 005A11CB push edx
    c.ecx = c.esp + 0x3Cu;  // 005A11CC lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005A11D0 push ecx
    Push(c, c.eax);  // 005A11D1 push eax
    CallAt(c, R32(0x9222FCu), 0x005A11D8);  // 005A11D2 call [0x009222FC]
    c.esi = c.eax;  // 005A11D8 mov esi, eax
    c.esp = c.esp + 0x18u;  // 005A11DA add esp, 0x18
    c.ecx = c.esp + 0x2Cu;  // 005A11DD lea ecx, [esp+0x2C]
    W32(c.esp + 0x14u, c.esi);  // 005A11E1 mov [esp+0x14], esi
    W8(c.esp + 0x26Cu, uint8_t(0x11u));  // 005A11E5 mov byte ptr [esp+0x26C], 0x11
    CallAt(c, 0x0011D640, 0x005A11F2);  // 005A11ED call 0x0011D640
    c.ecx = c.esp + 0x4Cu;  // 005A11F2 lea ecx, [esp+0x4C]
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A11F6 mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A1202);  // 005A11FD call 0x0011D640
    Push(c, c.ebx);  // 005A1202 push ebx
    Push(c, c.esi);  // 005A1203 push esi
    CallAt(c, R32(0x92255Cu), 0x005A120A);  // 005A1204 call [0x0092255C]
    c.esp = c.esp + 0x8u;  // 005A120A add esp, 0x08
    c.edx = c.esp + 0x288u;  // 005A120D lea edx, [esp+0x288]
    Push(c, c.edx);  // 005A1214 push edx
    c.ecx = c.esp + 0x18u;  // 005A1215 lea ecx, [esp+0x18]
    CallAt(c, 0x0011B2A0, 0x005A121E);  // 005A1219 call 0x0011B2A0
    Push(c, c.ecx);  // 005A121E push ecx
    c.eax = c.esp;  // 005A121F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1221 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005A1225 mov [eax], esi
    CallAt(c, 0x0056B680, 0x005A122C);  // 005A1227 call 0x0056B680
    W32(c.eax, 0x1u);  // 005A122C mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 005A1232 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1234 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005A1238 mov [eax], esi
    CallAt(c, 0x0056B3E0, 0x005A123F);  // 005A123A call 0x0056B3E0
    c.ecx = R32(c.esp + 0x284u);  // 005A123F mov ecx, [esp+0x284]
    c.esp = c.esp + 0x4u;  // 005A1246 add esp, 0x04
    W32(c.eax, c.ecx);  // 005A1249 mov [eax], ecx
    Push(c, 0x8076E8u);  // 005A124B push 0x8076E8
    c.ecx = c.esp + 0x38u;  // 005A1250 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x005A1259);  // 005A1254 call 0x0011EB50
    c.edx = c.esp + 0x34u;  // 005A1259 lea edx, [esp+0x34]
    Push(c, c.edx);  // 005A125D push edx
    c.ecx = c.esp + 0x18u;  // 005A125E lea ecx, [esp+0x18]
    W8(c.esp + 0x270u, uint8_t(0x13u));  // 005A1262 mov byte ptr [esp+0x270], 0x13
    CallAt(c, 0x00119EC0, 0x005A126F);  // 005A126A call 0x00119EC0
    c.ecx = c.esp + 0x34u;  // 005A126F lea ecx, [esp+0x34]
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A1273 mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A127F);  // 005A127A call 0x0011D640
    Push(c, 0x186A0u);  // 005A127F push 0x186A0
    Push(c, c.esi);  // 005A1284 push esi
    CallAt(c, R32(0x922B94u), 0x005A128B);  // 005A1285 call [0x00922B94]
    c.eax = c.esp + 0x288u;  // 005A128B lea eax, [esp+0x288]
    Push(c, c.eax);  // 005A1292 push eax
    Push(c, c.esi);  // 005A1293 push esi
    CallAt(c, R32(0x92287Cu), 0x005A129A);  // 005A1294 call [0x0092287C]
    Push(c, c.ebx);  // 005A129A push ebx
    Push(c, c.esi);  // 005A129B push esi
    CallAt(c, R32(0x922560u), 0x005A12A2);  // 005A129C call [0x00922560]
    Push(c, c.esi);  // 005A12A2 push esi
    CallAt(c, R32(0x922568u), 0x005A12A9);  // 005A12A3 call [0x00922568]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x2A0u)));  // 005A12A9 mov al, byte ptr [esp+0x2A0]
    c.esp = c.esp + 0x1Cu;  // 005A12B0 add esp, 0x1C
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) {  // 005A12B5 jz 0x005A12CB
        Push(c, c.ecx);  // 005A12B7 push ecx
        c.eax = c.esp;  // 005A12B8 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 005A12BA mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 005A12BE mov [eax], esi
        CallAt(c, 0x0056A930, 0x005A12C5);  // 005A12C0 call 0x0056A930
        c.esp = c.esp + 0x4u;  // 005A12C5 add esp, 0x04
        W8(c.eax, uint8_t(0x1u));  // 005A12C8 mov byte ptr [eax], 0x01
    }
    Push(c, 0x83AB98u);  // 005A12CB push 0x83AB98
    c.ecx = c.esp + 0xA8u;  // 005A12D0 lea ecx, [esp+0xA8]
    CallAt(c, 0x0011EB50, 0x005A12DC);  // 005A12D7 call 0x0011EB50
    c.edi = c.eax;  // 005A12DC mov edi, eax
    c.ecx = c.esp + 0x1ECu;  // 005A12DE lea ecx, [esp+0x1EC]
    Push(c, c.ecx);  // 005A12E5 push ecx
    c.ecx = c.esp + 0x18u;  // 005A12E6 lea ecx, [esp+0x18]
    W8(c.esp + 0x270u, uint8_t(0x14u));  // 005A12EA mov byte ptr [esp+0x270], 0x14
    CallAt(c, 0x00119DA0, 0x005A12F7);  // 005A12F2 call 0x00119DA0
    Push(c, c.ebx);  // 005A12F7 push ebx
    Push(c, c.eax);  // 005A12F8 push eax
    Push(c, c.edi);  // 005A12F9 push edi
    CallAt(c, R32(0x9222F0u), 0x005A1300);  // 005A12FA call [0x009222F0]
    c.edi = c.eax;  // 005A1300 mov edi, eax
    c.esp = c.esp + 0xCu;  // 005A1302 add esp, 0x0C
    c.ecx = c.esp + 0xA4u;  // 005A1305 lea ecx, [esp+0xA4]
    W32(c.esp + 0x18u, c.edi);  // 005A130C mov [esp+0x18], edi
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A1310 mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A131C);  // 005A1317 call 0x0011D640
    c.ecx = R32(0x921E54u);  // 005A131C mov ecx, [0x00921E54]
    Push(c, 0xCu);  // 005A1322 push 0x0C
    c.ecx = c.ecx + 0xD28u;  // 005A1324 add ecx, 0xD28
    CallAt(c, 0x0045CDB0, 0x005A132F);  // 005A132A call 0x0045CDB0
    Push(c, c.ebx);  // 005A132F push ebx
    Push(c, c.eax);  // 005A1330 push eax
    Push(c, c.edi);  // 005A1331 push edi
    CallAt(c, R32(0x922548u), 0x005A1338);  // 005A1332 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005A1338 add esp, 0x0C
    c.edx = c.esp + 0x18Cu;  // 005A133B lea edx, [esp+0x18C]
    Push(c, c.edx);  // 005A1342 push edx
    c.ecx = c.esp + 0x284u;  // 005A1343 lea ecx, [esp+0x284]
    CallAt(c, 0x0011B240, 0x005A134F);  // 005A134A call 0x0011B240
    Push(c, c.eax);  // 005A134F push eax
    c.ecx = c.esp + 0x1Cu;  // 005A1350 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119FC0, 0x005A1359);  // 005A1354 call 0x00119FC0
    Push(c, c.esi);  // 005A1359 push esi
    Push(c, c.edi);  // 005A135A push edi
    CallAt(c, R32(0x9224FCu), 0x005A1361);  // 005A135B call [0x009224FC]
    c.ecx = R32(0x921E54u);  // 005A1361 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A1367 add esp, 0x08
    Push(c, c.ebx);  // 005A136A push ebx
    c.ecx = c.ecx + 0xD40u;  // 005A136B add ecx, 0xD40
    CallAt(c, 0x0045CF10, 0x005A1376);  // 005A1371 call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A1376 cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A137A push eax
    Push(c, c.edi);  // 005A137B push edi
    CallAt(c, R32(0x922B94u), 0x005A1382);  // 005A137C call [0x00922B94]
    c.ecx = R32(0x921E54u);  // 005A1382 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A1388 add esp, 0x08
    Push(c, c.ebx);  // 005A138B push ebx
    c.ecx = c.ecx + 0xD40u;  // 005A138C add ecx, 0xD40
    CallAt(c, 0x0045CF10, 0x005A1397);  // 005A1392 call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A1397 cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A139B push eax
    Push(c, c.edi);  // 005A139C push edi
    CallAt(c, R32(0x922C34u), 0x005A13A3);  // 005A139D call [0x00922C34]
    c.esp = c.esp + 0x4u;  // 005A13A3 add esp, 0x04
    c.eax = c.esp;  // 005A13A6 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A13A8 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A13AC mov [eax], edi
    CallAt(c, 0x0056B940, 0x005A13B3);  // 005A13AE call 0x0056B940
    c.ecx = R32(0x921E54u);  // 005A13B3 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005A13B9 add esp, 0x04
    Push(c, c.ebx);  // 005A13BC push ebx
    c.ecx = c.ecx + 0xD40u;  // 005A13BD add ecx, 0xD40
    c.ebp = c.eax;  // 005A13C3 mov ebp, eax
    CallAt(c, 0x0045CF10, 0x005A13CA);  // 005A13C5 call 0x0045CF10
    c.eax = R32(c.eax);  // 005A13CA mov eax, [eax]
    c.ecx = c.esp + 0xACu;  // 005A13CC lea ecx, [esp+0xAC]
    Push(c, c.ecx);  // 005A13D3 push ecx
    c.ecx = c.esp + 0x18u;  // 005A13D4 lea ecx, [esp+0x18]
    W32(c.ebp, c.eax);  // 005A13D8 mov [ebp], eax
    CallAt(c, 0x00119EF0, 0x005A13E0);  // 005A13DB call 0x00119EF0
    Push(c, 0x807708u);  // 005A13E0 push 0x807708
    Push(c, c.eax);  // 005A13E5 push eax
    c.edx = c.esp + 0x118u;  // 005A13E6 lea edx, [esp+0x118]
    Push(c, c.edx);  // 005A13ED push edx
    W8(c.esp + 0x278u, uint8_t(0x15u));  // 005A13EE mov byte ptr [esp+0x278], 0x15
    CallAt(c, 0x0011EEC0, 0x005A13FB);  // 005A13F6 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 005A13FB add esp, 0x0C
    Push(c, c.eax);  // 005A13FE push eax
    c.ecx = c.esp + 0x1Cu;  // 005A13FF lea ecx, [esp+0x1C]
    W8(c.esp + 0x270u, uint8_t(0x16u));  // 005A1403 mov byte ptr [esp+0x270], 0x16
    CallAt(c, 0x00119EC0, 0x005A1410);  // 005A140B call 0x00119EC0
    c.ecx = c.esp + 0x110u;  // 005A1410 lea ecx, [esp+0x110]
    W8(c.esp + 0x26Cu, uint8_t(0x15u));  // 005A1417 mov byte ptr [esp+0x26C], 0x15
    CallAt(c, 0x0011D640, 0x005A1424);  // 005A141F call 0x0011D640
    c.ecx = c.esp + 0xACu;  // 005A1424 lea ecx, [esp+0xAC]
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A142B mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A1437);  // 005A1432 call 0x0011D640
    Push(c, c.ecx);  // 005A1437 push ecx
    c.eax = c.esp;  // 005A1438 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A143A mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A143E mov [eax], edi
    CallAt(c, 0x0056BAF0, 0x005A1445);  // 005A1440 call 0x0056BAF0
    W32(c.eax, c.ebx);  // 005A1445 mov [eax], ebx
    c.eax = c.esp;  // 005A1447 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1449 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A144D mov [eax], edi
    CallAt(c, 0x0056B770, 0x005A1454);  // 005A144F call 0x0056B770
    W32(c.eax, 0xCu);  // 005A1454 mov dword ptr [eax], 0x0C
    c.eax = c.esp;  // 005A145A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A145C mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1460 mov [eax], edi
    CallAt(c, 0x0056AED0, 0x005A1467);  // 005A1462 call 0x0056AED0
    W32(c.eax, c.ebx);  // 005A1467 mov [eax], ebx
    c.eax = c.esp;  // 005A1469 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A146B mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A146F mov [eax], edi
    CallAt(c, 0x0056ABD0, 0x005A1476);  // 005A1471 call 0x0056ABD0
    W32(c.eax, c.esi);  // 005A1476 mov [eax], esi
    c.eax = c.esp;  // 005A1478 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A147A mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005A147E mov [eax], esi
    CallAt(c, 0x0056B2B0, 0x005A1485);  // 005A1480 call 0x0056B2B0
    W32(c.esp + 0x14u, c.esp);  // 005A1485 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1489 mov [eax], edi
    c.eax = c.esp;  // 005A148B mov eax, esp
    Push(c, 0x593110u);  // 005A148D push 0x593110
    Push(c, c.ebx);  // 005A1492 push ebx
    Push(c, c.ebx);  // 005A1493 push ebx
    Push(c, c.ebx);  // 005A1494 push ebx
    Push(c, c.ebx);  // 005A1495 push ebx
    W32(c.eax, c.edi);  // 005A1496 mov [eax], edi
    CallAt(c, 0x0011A910, 0x005A149D);  // 005A1498 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005A149D add esp, 0x18
    Push(c, 0x83AB98u);  // 005A14A0 push 0x83AB98
    c.ecx = c.esp + 0x108u;  // 005A14A5 lea ecx, [esp+0x108]
    CallAt(c, 0x0011EB50, 0x005A14B1);  // 005A14AC call 0x0011EB50
    c.edi = c.eax;  // 005A14B1 mov edi, eax
    c.eax = c.esp + 0x24Cu;  // 005A14B3 lea eax, [esp+0x24C]
    Push(c, c.eax);  // 005A14BA push eax
    c.ecx = c.esp + 0x18u;  // 005A14BB lea ecx, [esp+0x18]
    W8(c.esp + 0x270u, uint8_t(0x17u));  // 005A14BF mov byte ptr [esp+0x270], 0x17
    CallAt(c, 0x00119DA0, 0x005A14CC);  // 005A14C7 call 0x00119DA0
    Push(c, c.ebx);  // 005A14CC push ebx
    Push(c, c.eax);  // 005A14CD push eax
    Push(c, c.edi);  // 005A14CE push edi
    CallAt(c, R32(0x9222F0u), 0x005A14D5);  // 005A14CF call [0x009222F0]
    c.edi = c.eax;  // 005A14D5 mov edi, eax
    c.esp = c.esp + 0xCu;  // 005A14D7 add esp, 0x0C
    c.ecx = c.esp + 0x104u;  // 005A14DA lea ecx, [esp+0x104]
    W32(c.esp + 0x18u, c.edi);  // 005A14E1 mov [esp+0x18], edi
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A14E5 mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A14F1);  // 005A14EC call 0x0011D640
    c.ecx = R32(0x921E54u);  // 005A14F1 mov ecx, [0x00921E54]
    Push(c, 0xDu);  // 005A14F7 push 0x0D
    c.ecx = c.ecx + 0xD28u;  // 005A14F9 add ecx, 0xD28
    CallAt(c, 0x0045CDB0, 0x005A1504);  // 005A14FF call 0x0045CDB0
    Push(c, c.ebx);  // 005A1504 push ebx
    Push(c, c.eax);  // 005A1505 push eax
    Push(c, c.edi);  // 005A1506 push edi
    CallAt(c, R32(0x922548u), 0x005A150D);  // 005A1507 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005A150D add esp, 0x0C
    c.ecx = c.esp + 0x1A4u;  // 005A1510 lea ecx, [esp+0x1A4]
    Push(c, c.ecx);  // 005A1517 push ecx
    c.ecx = c.esp + 0x284u;  // 005A1518 lea ecx, [esp+0x284]
    CallAt(c, 0x0011B240, 0x005A1524);  // 005A151F call 0x0011B240
    Push(c, c.eax);  // 005A1524 push eax
    c.ecx = c.esp + 0x1Cu;  // 005A1525 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119FC0, 0x005A152E);  // 005A1529 call 0x00119FC0
    Push(c, c.esi);  // 005A152E push esi
    Push(c, c.edi);  // 005A152F push edi
    CallAt(c, R32(0x9224FCu), 0x005A1536);  // 005A1530 call [0x009224FC]
    c.ecx = R32(0x921E54u);  // 005A1536 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A153C add esp, 0x08
    Push(c, 0x1u);  // 005A153F push 0x01
    c.ecx = c.ecx + 0xD40u;  // 005A1541 add ecx, 0xD40
    CallAt(c, 0x0045CF10, 0x005A154C);  // 005A1547 call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A154C cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A1550 push eax
    Push(c, c.edi);  // 005A1551 push edi
    CallAt(c, R32(0x922B94u), 0x005A1558);  // 005A1552 call [0x00922B94]
    c.ecx = R32(0x921E54u);  // 005A1558 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A155E add esp, 0x08
    Push(c, 0x1u);  // 005A1561 push 0x01
    c.ecx = c.ecx + 0xD40u;  // 005A1563 add ecx, 0xD40
    CallAt(c, 0x0045CF10, 0x005A156E);  // 005A1569 call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A156E cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A1572 push eax
    Push(c, c.edi);  // 005A1573 push edi
    CallAt(c, R32(0x922C34u), 0x005A157A);  // 005A1574 call [0x00922C34]
    c.esp = c.esp + 0x4u;  // 005A157A add esp, 0x04
    c.eax = c.esp;  // 005A157D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A157F mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1583 mov [eax], edi
    CallAt(c, 0x0056B940, 0x005A158A);  // 005A1585 call 0x0056B940
    c.ecx = R32(0x921E54u);  // 005A158A mov ecx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005A1590 add esp, 0x04
    Push(c, 0x1u);  // 005A1593 push 0x01
    c.ecx = c.ecx + 0xD40u;  // 005A1595 add ecx, 0xD40
    c.ebp = c.eax;  // 005A159B mov ebp, eax
    CallAt(c, 0x0045CF10, 0x005A15A2);  // 005A159D call 0x0045CF10
    c.edx = R32(c.eax);  // 005A15A2 mov edx, [eax]
    c.eax = c.esp + 0xE4u;  // 005A15A4 lea eax, [esp+0xE4]
    Push(c, c.eax);  // 005A15AB push eax
    c.ecx = c.esp + 0x18u;  // 005A15AC lea ecx, [esp+0x18]
    W32(c.ebp, c.edx);  // 005A15B0 mov [ebp], edx
    CallAt(c, 0x00119EF0, 0x005A15B8);  // 005A15B3 call 0x00119EF0
    Push(c, 0x807700u);  // 005A15B8 push 0x807700
    Push(c, c.eax);  // 005A15BD push eax
    c.ecx = c.esp + 0xBCu;  // 005A15BE lea ecx, [esp+0xBC]
    Push(c, c.ecx);  // 005A15C5 push ecx
    W8(c.esp + 0x278u, uint8_t(0x18u));  // 005A15C6 mov byte ptr [esp+0x278], 0x18
    CallAt(c, 0x0011EEC0, 0x005A15D3);  // 005A15CE call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 005A15D3 add esp, 0x0C
    Push(c, c.eax);  // 005A15D6 push eax
    c.ecx = c.esp + 0x1Cu;  // 005A15D7 lea ecx, [esp+0x1C]
    W8(c.esp + 0x270u, uint8_t(0x19u));  // 005A15DB mov byte ptr [esp+0x270], 0x19
    CallAt(c, 0x00119EC0, 0x005A15E8);  // 005A15E3 call 0x00119EC0
    c.ecx = c.esp + 0xB4u;  // 005A15E8 lea ecx, [esp+0xB4]
    W8(c.esp + 0x26Cu, uint8_t(0x18u));  // 005A15EF mov byte ptr [esp+0x26C], 0x18
    CallAt(c, 0x0011D640, 0x005A15FC);  // 005A15F7 call 0x0011D640
    c.ecx = c.esp + 0xE4u;  // 005A15FC lea ecx, [esp+0xE4]
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A1603 mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A160F);  // 005A160A call 0x0011D640
    Push(c, c.ecx);  // 005A160F push ecx
    c.eax = c.esp;  // 005A1610 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1612 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1616 mov [eax], edi
    CallAt(c, 0x0056BAF0, 0x005A161D);  // 005A1618 call 0x0056BAF0
    W32(c.eax, c.ebx);  // 005A161D mov [eax], ebx
    c.eax = c.esp;  // 005A161F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1621 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1625 mov [eax], edi
    CallAt(c, 0x0056B770, 0x005A162C);  // 005A1627 call 0x0056B770
    W32(c.eax, 0xDu);  // 005A162C mov dword ptr [eax], 0x0D
    c.eax = c.esp;  // 005A1632 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1634 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1638 mov [eax], edi
    CallAt(c, 0x0056AED0, 0x005A163F);  // 005A163A call 0x0056AED0
    W32(c.eax, 0x1u);  // 005A163F mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 005A1645 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1647 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A164B mov [eax], edi
    CallAt(c, 0x0056ABD0, 0x005A1652);  // 005A164D call 0x0056ABD0
    W32(c.eax, c.esi);  // 005A1652 mov [eax], esi
    c.eax = c.esp;  // 005A1654 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1656 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005A165A mov [eax], esi
    CallAt(c, 0x0056B580, 0x005A1661);  // 005A165C call 0x0056B580
    W32(c.esp + 0x14u, c.esp);  // 005A1661 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1665 mov [eax], edi
    c.eax = c.esp;  // 005A1667 mov eax, esp
    Push(c, 0x593110u);  // 005A1669 push 0x593110
    Push(c, c.ebx);  // 005A166E push ebx
    Push(c, c.ebx);  // 005A166F push ebx
    Push(c, c.ebx);  // 005A1670 push ebx
    Push(c, c.ebx);  // 005A1671 push ebx
    W32(c.eax, c.edi);  // 005A1672 mov [eax], edi
    CallAt(c, 0x0011A910, 0x005A1679);  // 005A1674 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005A1679 add esp, 0x18
    Push(c, 0x83AB98u);  // 005A167C push 0x83AB98
    c.ecx = c.esp + 0xC0u;  // 005A1681 lea ecx, [esp+0xC0]
    CallAt(c, 0x0011EB50, 0x005A168D);  // 005A1688 call 0x0011EB50
    c.edi = c.eax;  // 005A168D mov edi, eax
    c.edx = c.esp + 0x204u;  // 005A168F lea edx, [esp+0x204]
    Push(c, c.edx);  // 005A1696 push edx
    c.ecx = c.esp + 0x18u;  // 005A1697 lea ecx, [esp+0x18]
    W8(c.esp + 0x270u, uint8_t(0x1Au));  // 005A169B mov byte ptr [esp+0x270], 0x1A
    CallAt(c, 0x00119DA0, 0x005A16A8);  // 005A16A3 call 0x00119DA0
    Push(c, c.ebx);  // 005A16A8 push ebx
    Push(c, c.eax);  // 005A16A9 push eax
    Push(c, c.edi);  // 005A16AA push edi
    CallAt(c, R32(0x9222F0u), 0x005A16B1);  // 005A16AB call [0x009222F0]
    c.edi = c.eax;  // 005A16B1 mov edi, eax
    c.esp = c.esp + 0xCu;  // 005A16B3 add esp, 0x0C
    c.ecx = c.esp + 0xBCu;  // 005A16B6 lea ecx, [esp+0xBC]
    W32(c.esp + 0x18u, c.edi);  // 005A16BD mov [esp+0x18], edi
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A16C1 mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A16CD);  // 005A16C8 call 0x0011D640
    c.ecx = R32(0x921E54u);  // 005A16CD mov ecx, [0x00921E54]
    Push(c, 0xEu);  // 005A16D3 push 0x0E
    c.ecx = c.ecx + 0xD28u;  // 005A16D5 add ecx, 0xD28
    CallAt(c, 0x0045CDB0, 0x005A16E0);  // 005A16DB call 0x0045CDB0
    Push(c, c.ebx);  // 005A16E0 push ebx
    Push(c, c.eax);  // 005A16E1 push eax
    Push(c, c.edi);  // 005A16E2 push edi
    CallAt(c, R32(0x922548u), 0x005A16E9);  // 005A16E3 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005A16E9 add esp, 0x0C
    c.eax = c.esp + 0x1BCu;  // 005A16EC lea eax, [esp+0x1BC]
    Push(c, c.eax);  // 005A16F3 push eax
    c.ecx = c.esp + 0x284u;  // 005A16F4 lea ecx, [esp+0x284]
    CallAt(c, 0x0011B240, 0x005A1700);  // 005A16FB call 0x0011B240
    Push(c, c.eax);  // 005A1700 push eax
    c.ecx = c.esp + 0x1Cu;  // 005A1701 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119FC0, 0x005A170A);  // 005A1705 call 0x00119FC0
    Push(c, c.esi);  // 005A170A push esi
    Push(c, c.edi);  // 005A170B push edi
    CallAt(c, R32(0x9224FCu), 0x005A1712);  // 005A170C call [0x009224FC]
    c.ecx = R32(0x921E54u);  // 005A1712 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A1718 add esp, 0x08
    Push(c, 0x2u);  // 005A171B push 0x02
    c.ecx = c.ecx + 0xD40u;  // 005A171D add ecx, 0xD40
    CallAt(c, 0x0045CF10, 0x005A1728);  // 005A1723 call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A1728 cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A172C push eax
    Push(c, c.edi);  // 005A172D push edi
    CallAt(c, R32(0x922B94u), 0x005A1734);  // 005A172E call [0x00922B94]
    c.ecx = R32(0x921E54u);  // 005A1734 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A173A add esp, 0x08
    Push(c, 0x2u);  // 005A173D push 0x02
    c.ecx = c.ecx + 0xD40u;  // 005A173F add ecx, 0xD40
    CallAt(c, 0x0045CF10, 0x005A174A);  // 005A1745 call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A174A cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A174E push eax
    Push(c, c.edi);  // 005A174F push edi
    CallAt(c, R32(0x922C34u), 0x005A1756);  // 005A1750 call [0x00922C34]
    c.esp = c.esp + 0x4u;  // 005A1756 add esp, 0x04
    c.eax = c.esp;  // 005A1759 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A175B mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A175F mov [eax], edi
    CallAt(c, 0x0056B940, 0x005A1766);  // 005A1761 call 0x0056B940
    c.ecx = R32(0x921E54u);  // 005A1766 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005A176C add esp, 0x04
    c.ebp = c.eax;  // 005A176F mov ebp, eax
    Push(c, 0x2u);  // 005A1771 push 0x02
    c.ecx = c.ecx + 0xD40u;  // 005A1773 add ecx, 0xD40
    CallAt(c, 0x0045CF10, 0x005A177E);  // 005A1779 call 0x0045CF10
    c.ecx = R32(c.eax);  // 005A177E mov ecx, [eax]
    c.edx = c.esp + 0xC4u;  // 005A1780 lea edx, [esp+0xC4]
    W32(c.ebp, c.ecx);  // 005A1787 mov [ebp], ecx
    Push(c, c.edx);  // 005A178A push edx
    c.ecx = c.esp + 0x18u;  // 005A178B lea ecx, [esp+0x18]
    CallAt(c, 0x00119EF0, 0x005A1794);  // 005A178F call 0x00119EF0
    Push(c, 0x8076F8u);  // 005A1794 push 0x8076F8
    Push(c, c.eax);  // 005A1799 push eax
    c.eax = c.esp + 0x104u;  // 005A179A lea eax, [esp+0x104]
    Push(c, c.eax);  // 005A17A1 push eax
    W8(c.esp + 0x278u, uint8_t(0x1Bu));  // 005A17A2 mov byte ptr [esp+0x278], 0x1B
    CallAt(c, 0x0011EEC0, 0x005A17AF);  // 005A17AA call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 005A17AF add esp, 0x0C
    Push(c, c.eax);  // 005A17B2 push eax
    c.ecx = c.esp + 0x1Cu;  // 005A17B3 lea ecx, [esp+0x1C]
    W8(c.esp + 0x270u, uint8_t(0x1Cu));  // 005A17B7 mov byte ptr [esp+0x270], 0x1C
    CallAt(c, 0x00119EC0, 0x005A17C4);  // 005A17BF call 0x00119EC0
    c.ecx = c.esp + 0xFCu;  // 005A17C4 lea ecx, [esp+0xFC]
    W8(c.esp + 0x26Cu, uint8_t(0x1Bu));  // 005A17CB mov byte ptr [esp+0x26C], 0x1B
    CallAt(c, 0x0011D640, 0x005A17D8);  // 005A17D3 call 0x0011D640
    c.ecx = c.esp + 0xC4u;  // 005A17D8 lea ecx, [esp+0xC4]
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A17DF mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A17EB);  // 005A17E6 call 0x0011D640
    Push(c, c.ecx);  // 005A17EB push ecx
    c.eax = c.esp;  // 005A17EC mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A17EE mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A17F2 mov [eax], edi
    CallAt(c, 0x0056BAF0, 0x005A17F9);  // 005A17F4 call 0x0056BAF0
    W32(c.eax, c.ebx);  // 005A17F9 mov [eax], ebx
    c.eax = c.esp;  // 005A17FB mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A17FD mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1801 mov [eax], edi
    CallAt(c, 0x0056AED0, 0x005A1808);  // 005A1803 call 0x0056AED0
    W32(c.eax, 0x2u);  // 005A1808 mov dword ptr [eax], 0x02
    c.eax = c.esp;  // 005A180E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1810 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1814 mov [eax], edi
    CallAt(c, 0x0056B770, 0x005A181B);  // 005A1816 call 0x0056B770
    W32(c.eax, 0xEu);  // 005A181B mov dword ptr [eax], 0x0E
    c.eax = c.esp;  // 005A1821 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1823 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1827 mov [eax], edi
    CallAt(c, 0x0056ABD0, 0x005A182E);  // 005A1829 call 0x0056ABD0
    W32(c.eax, c.esi);  // 005A182E mov [eax], esi
    c.eax = c.esp;  // 005A1830 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1832 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005A1836 mov [eax], esi
    CallAt(c, 0x0056AA20, 0x005A183D);  // 005A1838 call 0x0056AA20
    W32(c.esp + 0x14u, c.esp);  // 005A183D mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1841 mov [eax], edi
    c.eax = c.esp;  // 005A1843 mov eax, esp
    Push(c, 0x593110u);  // 005A1845 push 0x593110
    Push(c, c.ebx);  // 005A184A push ebx
    Push(c, c.ebx);  // 005A184B push ebx
    Push(c, c.ebx);  // 005A184C push ebx
    Push(c, c.ebx);  // 005A184D push ebx
    W32(c.eax, c.edi);  // 005A184E mov [eax], edi
    CallAt(c, 0x0011A910, 0x005A1855);  // 005A1850 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005A1855 add esp, 0x18
    Push(c, 0x83AB98u);  // 005A1858 push 0x83AB98
    c.ecx = c.esp + 0xF0u;  // 005A185D lea ecx, [esp+0xF0]
    CallAt(c, 0x0011EB50, 0x005A1869);  // 005A1864 call 0x0011EB50
    c.edi = c.eax;  // 005A1869 mov edi, eax
    c.ecx = c.esp + 0x120u;  // 005A186B lea ecx, [esp+0x120]
    Push(c, c.ecx);  // 005A1872 push ecx
    c.ecx = c.esp + 0x18u;  // 005A1873 lea ecx, [esp+0x18]
    W8(c.esp + 0x270u, uint8_t(0x1Du));  // 005A1877 mov byte ptr [esp+0x270], 0x1D
    CallAt(c, 0x00119DA0, 0x005A1884);  // 005A187F call 0x00119DA0
    Push(c, c.ebx);  // 005A1884 push ebx
    Push(c, c.eax);  // 005A1885 push eax
    Push(c, c.edi);  // 005A1886 push edi
    CallAt(c, R32(0x9222F0u), 0x005A188D);  // 005A1887 call [0x009222F0]
    c.edi = c.eax;  // 005A188D mov edi, eax
    c.esp = c.esp + 0xCu;  // 005A188F add esp, 0x0C
    W32(c.esp + 0x18u, c.edi);  // 005A1892 mov [esp+0x18], edi
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A1896 mov byte ptr [esp+0x26C], bl
    c.ecx = c.esp + 0xECu;  // 005A189D lea ecx, [esp+0xEC]
    CallAt(c, 0x0011D640, 0x005A18A9);  // 005A18A4 call 0x0011D640
    c.ecx = R32(0x921E54u);  // 005A18A9 mov ecx, [0x00921E54]
    Push(c, 0xFu);  // 005A18AF push 0x0F
    c.ecx = c.ecx + 0xD28u;  // 005A18B1 add ecx, 0xD28
    CallAt(c, 0x0045CDB0, 0x005A18BC);  // 005A18B7 call 0x0045CDB0
    Push(c, c.ebx);  // 005A18BC push ebx
    Push(c, c.eax);  // 005A18BD push eax
    Push(c, c.edi);  // 005A18BE push edi
    CallAt(c, R32(0x922548u), 0x005A18C5);  // 005A18BF call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005A18C5 add esp, 0x0C
    c.edx = c.esp + 0x138u;  // 005A18C8 lea edx, [esp+0x138]
    Push(c, c.edx);  // 005A18CF push edx
    c.ecx = c.esp + 0x284u;  // 005A18D0 lea ecx, [esp+0x284]
    CallAt(c, 0x0011B240, 0x005A18DC);  // 005A18D7 call 0x0011B240
    Push(c, c.eax);  // 005A18DC push eax
    c.ecx = c.esp + 0x1Cu;  // 005A18DD lea ecx, [esp+0x1C]
    CallAt(c, 0x00119FC0, 0x005A18E6);  // 005A18E1 call 0x00119FC0
    Push(c, c.esi);  // 005A18E6 push esi
    Push(c, c.edi);  // 005A18E7 push edi
    CallAt(c, R32(0x9224FCu), 0x005A18EE);  // 005A18E8 call [0x009224FC]
    c.ecx = R32(0x921E54u);  // 005A18EE mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A18F4 add esp, 0x08
    Push(c, 0x3u);  // 005A18F7 push 0x03
    c.ecx = c.ecx + 0xD40u;  // 005A18F9 add ecx, 0xD40
    CallAt(c, 0x0045CF10, 0x005A1904);  // 005A18FF call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A1904 cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A1908 push eax
    Push(c, c.edi);  // 005A1909 push edi
    CallAt(c, R32(0x922B94u), 0x005A1910);  // 005A190A call [0x00922B94]
    c.ecx = R32(0x921E54u);  // 005A1910 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A1916 add esp, 0x08
    Push(c, 0x3u);  // 005A1919 push 0x03
    c.ecx = c.ecx + 0xD40u;  // 005A191B add ecx, 0xD40
    CallAt(c, 0x0045CF10, 0x005A1926);  // 005A1921 call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A1926 cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A192A push eax
    Push(c, c.edi);  // 005A192B push edi
    CallAt(c, R32(0x922C34u), 0x005A1932);  // 005A192C call [0x00922C34]
    c.esp = c.esp + 0x4u;  // 005A1932 add esp, 0x04
    c.eax = c.esp;  // 005A1935 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1937 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A193B mov [eax], edi
    CallAt(c, 0x0056B940, 0x005A1942);  // 005A193D call 0x0056B940
    c.ecx = R32(0x921E54u);  // 005A1942 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005A1948 add esp, 0x04
    Push(c, 0x3u);  // 005A194B push 0x03
    c.ecx = c.ecx + 0xD40u;  // 005A194D add ecx, 0xD40
    c.ebp = c.eax;  // 005A1953 mov ebp, eax
    CallAt(c, 0x0045CF10, 0x005A195A);  // 005A1955 call 0x0045CF10
    c.eax = R32(c.eax);  // 005A195A mov eax, [eax]
    c.ecx = c.esp + 0x10Cu;  // 005A195C lea ecx, [esp+0x10C]
    Push(c, c.ecx);  // 005A1963 push ecx
    c.ecx = c.esp + 0x18u;  // 005A1964 lea ecx, [esp+0x18]
    W32(c.ebp, c.eax);  // 005A1968 mov [ebp], eax
    CallAt(c, 0x00119EF0, 0x005A1970);  // 005A196B call 0x00119EF0
    Push(c, 0x8076F0u);  // 005A1970 push 0x8076F0
    Push(c, c.eax);  // 005A1975 push eax
    c.edx = c.esp + 0xD4u;  // 005A1976 lea edx, [esp+0xD4]
    Push(c, c.edx);  // 005A197D push edx
    W8(c.esp + 0x278u, uint8_t(0x1Eu));  // 005A197E mov byte ptr [esp+0x278], 0x1E
    CallAt(c, 0x0011EEC0, 0x005A198B);  // 005A1986 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 005A198B add esp, 0x0C
    Push(c, c.eax);  // 005A198E push eax
    c.ecx = c.esp + 0x1Cu;  // 005A198F lea ecx, [esp+0x1C]
    W8(c.esp + 0x270u, uint8_t(0x1Fu));  // 005A1993 mov byte ptr [esp+0x270], 0x1F
    CallAt(c, 0x00119EC0, 0x005A19A0);  // 005A199B call 0x00119EC0
    c.ecx = c.esp + 0xCCu;  // 005A19A0 lea ecx, [esp+0xCC]
    W8(c.esp + 0x26Cu, uint8_t(0x1Eu));  // 005A19A7 mov byte ptr [esp+0x26C], 0x1E
    CallAt(c, 0x0011D640, 0x005A19B4);  // 005A19AF call 0x0011D640
    c.ecx = c.esp + 0x10Cu;  // 005A19B4 lea ecx, [esp+0x10C]
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A19BB mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A19C7);  // 005A19C2 call 0x0011D640
    Push(c, c.ecx);  // 005A19C7 push ecx
    c.eax = c.esp;  // 005A19C8 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A19CA mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A19CE mov [eax], edi
    CallAt(c, 0x0056BAF0, 0x005A19D5);  // 005A19D0 call 0x0056BAF0
    W32(c.eax, c.ebx);  // 005A19D5 mov [eax], ebx
    c.eax = c.esp;  // 005A19D7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A19D9 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A19DD mov [eax], edi
    CallAt(c, 0x0056AED0, 0x005A19E4);  // 005A19DF call 0x0056AED0
    W32(c.eax, 0x3u);  // 005A19E4 mov dword ptr [eax], 0x03
    c.eax = c.esp;  // 005A19EA mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A19EC mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A19F0 mov [eax], edi
    CallAt(c, 0x0056B770, 0x005A19F7);  // 005A19F2 call 0x0056B770
    W32(c.eax, 0xFu);  // 005A19F7 mov dword ptr [eax], 0x0F
    c.eax = c.esp;  // 005A19FD mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A19FF mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1A03 mov [eax], edi
    CallAt(c, 0x0056ABD0, 0x005A1A0A);  // 005A1A05 call 0x0056ABD0
    W32(c.eax, c.esi);  // 005A1A0A mov [eax], esi
    c.eax = c.esp;  // 005A1A0C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1A0E mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005A1A12 mov [eax], esi
    CallAt(c, 0x0056B630, 0x005A1A19);  // 005A1A14 call 0x0056B630
    W32(c.esp + 0x14u, c.esp);  // 005A1A19 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1A1D mov [eax], edi
    c.eax = c.esp;  // 005A1A1F mov eax, esp
    Push(c, 0x593110u);  // 005A1A21 push 0x593110
    Push(c, c.ebx);  // 005A1A26 push ebx
    Push(c, c.ebx);  // 005A1A27 push ebx
    Push(c, c.ebx);  // 005A1A28 push ebx
    Push(c, c.ebx);  // 005A1A29 push ebx
    W32(c.eax, c.edi);  // 005A1A2A mov [eax], edi
    CallAt(c, 0x0011A910, 0x005A1A31);  // 005A1A2C call 0x0011A910
    c.esp = c.esp + 0x14u;  // 005A1A31 add esp, 0x14
    c.eax = c.esp;  // 005A1A34 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1A36 mov [esp+0x14], esp
    Push(c, 0x57C1F0u);  // 005A1A3A push 0x57C1F0
    Push(c, c.ebx);  // 005A1A3F push ebx
    Push(c, c.ebx);  // 005A1A40 push ebx
    Push(c, c.ebx);  // 005A1A41 push ebx
    Push(c, c.ebx);  // 005A1A42 push ebx
    W32(c.eax, c.esi);  // 005A1A43 mov [eax], esi
    CallAt(c, 0x0011A910, 0x005A1A4A);  // 005A1A45 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 005A1A4A add esp, 0x14
    c.eax = c.esp;  // 005A1A4D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1A4F mov [esp+0x14], esp
    Push(c, 0x57C9A0u);  // 005A1A53 push 0x57C9A0
    Push(c, c.ebx);  // 005A1A58 push ebx
    Push(c, c.ebx);  // 005A1A59 push ebx
    Push(c, c.ebx);  // 005A1A5A push ebx
    Push(c, c.ebx);  // 005A1A5B push ebx
    W32(c.eax, c.esi);  // 005A1A5C mov [eax], esi
    CallAt(c, 0x0011A910, 0x005A1A63);  // 005A1A5E call 0x0011A910
    c.esp = c.esp + 0x14u;  // 005A1A63 add esp, 0x14
    W32(c.esp + 0x14u, c.esp);  // 005A1A66 mov [esp+0x14], esp
    c.eax = c.esp;  // 005A1A6A mov eax, esp
    Push(c, 0x59CDD0u);  // 005A1A6C push 0x59CDD0
    goto loc_005A2902;  // 005A1A71 jmp 0x005A2902
loc_005A1A76:
    Push(c, 0x805884u);  // 005A1A76 push 0x805884
    c.ecx = c.esp + 0x40u;  // 005A1A7B lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x005A1A84);  // 005A1A7F call 0x0011EB50
    Push(c, 0x805884u);  // 005A1A84 push 0x805884
    c.ecx = c.esp + 0x58u;  // 005A1A89 lea ecx, [esp+0x58]
    W8(c.esp + 0x270u, uint8_t(0x20u));  // 005A1A8D mov byte ptr [esp+0x270], 0x20
    CallAt(c, 0x0011EB50, 0x005A1A9A);  // 005A1A95 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 005A1A9A mov ecx, [0x00921E54]
    Push(c, 0x18u);  // 005A1AA0 push 0x18
    c.ecx = c.ecx + 0xD28u;  // 005A1AA2 add ecx, 0xD28
    W8(c.esp + 0x270u, uint8_t(0x21u));  // 005A1AA8 mov byte ptr [esp+0x270], 0x21
    CallAt(c, 0x0045CDB0, 0x005A1AB5);  // 005A1AB0 call 0x0045CDB0
    Push(c, c.ebx);  // 005A1AB5 push ebx
    c.ecx = c.esp + 0x74u;  // 005A1AB6 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 005A1ABA push ecx
    c.edx = c.esp + 0x6Cu;  // 005A1ABB lea edx, [esp+0x6C]
    Push(c, c.edx);  // 005A1ABF push edx
    c.ecx = c.esp + 0x48u;  // 005A1AC0 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005A1AC4 push ecx
    c.edx = c.esp + 0x64u;  // 005A1AC5 lea edx, [esp+0x64]
    Push(c, c.edx);  // 005A1AC9 push edx
    Push(c, c.eax);  // 005A1ACA push eax
    CallAt(c, R32(0x9222FCu), 0x005A1AD1);  // 005A1ACB call [0x009222FC]
    c.esi = c.eax;  // 005A1AD1 mov esi, eax
    c.esp = c.esp + 0x18u;  // 005A1AD3 add esp, 0x18
    c.ecx = c.esp + 0x54u;  // 005A1AD6 lea ecx, [esp+0x54]
    W32(c.esp + 0x14u, c.esi);  // 005A1ADA mov [esp+0x14], esi
    W8(c.esp + 0x26Cu, uint8_t(0x20u));  // 005A1ADE mov byte ptr [esp+0x26C], 0x20
    CallAt(c, 0x0011D640, 0x005A1AEB);  // 005A1AE6 call 0x0011D640
    c.ecx = c.esp + 0x3Cu;  // 005A1AEB lea ecx, [esp+0x3C]
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A1AEF mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A1AFB);  // 005A1AF6 call 0x0011D640
    Push(c, c.ebx);  // 005A1AFB push ebx
    Push(c, c.esi);  // 005A1AFC push esi
    CallAt(c, R32(0x92255Cu), 0x005A1B03);  // 005A1AFD call [0x0092255C]
    Push(c, 0x186A0u);  // 005A1B03 push 0x186A0
    Push(c, c.esi);  // 005A1B08 push esi
    CallAt(c, R32(0x922B94u), 0x005A1B0F);  // 005A1B09 call [0x00922B94]
    c.esp = c.esp + 0x10u;  // 005A1B0F add esp, 0x10
    c.eax = c.esp + 0x288u;  // 005A1B12 lea eax, [esp+0x288]
    Push(c, c.eax);  // 005A1B19 push eax
    c.ecx = c.esp + 0x18u;  // 005A1B1A lea ecx, [esp+0x18]
    CallAt(c, 0x0011B2A0, 0x005A1B23);  // 005A1B1E call 0x0011B2A0
    Push(c, c.ecx);  // 005A1B23 push ecx
    c.eax = c.esp;  // 005A1B24 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1B26 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005A1B2A mov [eax], esi
    CallAt(c, 0x0056B680, 0x005A1B31);  // 005A1B2C call 0x0056B680
    W32(c.eax, 0x2u);  // 005A1B31 mov dword ptr [eax], 0x02
    c.eax = c.esp;  // 005A1B37 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1B39 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005A1B3D mov [eax], esi
    CallAt(c, 0x0056B3E0, 0x005A1B44);  // 005A1B3F call 0x0056B3E0
    c.ecx = R32(c.esp + 0x284u);  // 005A1B44 mov ecx, [esp+0x284]
    c.esp = c.esp + 0x4u;  // 005A1B4B add esp, 0x04
    W32(c.eax, c.ecx);  // 005A1B4E mov [eax], ecx
    Push(c, 0x805884u);  // 005A1B50 push 0x805884
    c.ecx = c.esp + 0x20u;  // 005A1B55 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005A1B5E);  // 005A1B59 call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 005A1B5E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005A1B62 push edx
    c.ecx = c.esp + 0x18u;  // 005A1B63 lea ecx, [esp+0x18]
    W8(c.esp + 0x270u, uint8_t(0x22u));  // 005A1B67 mov byte ptr [esp+0x270], 0x22
    CallAt(c, 0x00119EC0, 0x005A1B74);  // 005A1B6F call 0x00119EC0
    c.ecx = c.esp + 0x1Cu;  // 005A1B74 lea ecx, [esp+0x1C]
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A1B78 mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A1B84);  // 005A1B7F call 0x0011D640
    c.eax = c.esp + 0x280u;  // 005A1B84 lea eax, [esp+0x280]
    Push(c, c.eax);  // 005A1B8B push eax
    Push(c, c.esi);  // 005A1B8C push esi
    CallAt(c, R32(0x92287Cu), 0x005A1B93);  // 005A1B8D call [0x0092287C]
    Push(c, c.ebx);  // 005A1B93 push ebx
    Push(c, c.esi);  // 005A1B94 push esi
    CallAt(c, R32(0x922560u), 0x005A1B9B);  // 005A1B95 call [0x00922560]
    Push(c, c.esi);  // 005A1B9B push esi
    CallAt(c, R32(0x922568u), 0x005A1BA2);  // 005A1B9C call [0x00922568]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x298u)));  // 005A1BA2 mov al, byte ptr [esp+0x298]
    c.esp = c.esp + 0x14u;  // 005A1BA9 add esp, 0x14
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) {  // 005A1BAE jz 0x005A1BC4
        Push(c, c.ecx);  // 005A1BB0 push ecx
        c.eax = c.esp;  // 005A1BB1 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 005A1BB3 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 005A1BB7 mov [eax], esi
        CallAt(c, 0x0056A930, 0x005A1BBE);  // 005A1BB9 call 0x0056A930
        c.esp = c.esp + 0x4u;  // 005A1BBE add esp, 0x04
        W8(c.eax, uint8_t(0x1u));  // 005A1BC1 mov byte ptr [eax], 0x01
    }
    Push(c, 0x83AB98u);  // 005A1BC4 push 0x83AB98
    c.ecx = c.esp + 0x80u;  // 005A1BC9 lea ecx, [esp+0x80]
    CallAt(c, 0x0011EB50, 0x005A1BD5);  // 005A1BD0 call 0x0011EB50
    c.edi = c.eax;  // 005A1BD5 mov edi, eax
    c.ecx = c.esp + 0x150u;  // 005A1BD7 lea ecx, [esp+0x150]
    Push(c, c.ecx);  // 005A1BDE push ecx
    c.ecx = c.esp + 0x18u;  // 005A1BDF lea ecx, [esp+0x18]
    W8(c.esp + 0x270u, uint8_t(0x23u));  // 005A1BE3 mov byte ptr [esp+0x270], 0x23
    CallAt(c, 0x00119DA0, 0x005A1BF0);  // 005A1BEB call 0x00119DA0
    Push(c, c.ebx);  // 005A1BF0 push ebx
    Push(c, c.eax);  // 005A1BF1 push eax
    Push(c, c.edi);  // 005A1BF2 push edi
    CallAt(c, R32(0x9222F0u), 0x005A1BF9);  // 005A1BF3 call [0x009222F0]
    c.edi = c.eax;  // 005A1BF9 mov edi, eax
    c.esp = c.esp + 0xCu;  // 005A1BFB add esp, 0x0C
    c.ecx = c.esp + 0x7Cu;  // 005A1BFE lea ecx, [esp+0x7C]
    W32(c.esp + 0x18u, c.edi);  // 005A1C02 mov [esp+0x18], edi
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A1C06 mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A1C12);  // 005A1C0D call 0x0011D640
    c.ecx = R32(0x921E54u);  // 005A1C12 mov ecx, [0x00921E54]
    Push(c, 0x18u);  // 005A1C18 push 0x18
    c.ecx = c.ecx + 0xD28u;  // 005A1C1A add ecx, 0xD28
    CallAt(c, 0x0045CDB0, 0x005A1C25);  // 005A1C20 call 0x0045CDB0
    Push(c, c.ebx);  // 005A1C25 push ebx
    Push(c, c.eax);  // 005A1C26 push eax
    Push(c, c.edi);  // 005A1C27 push edi
    CallAt(c, R32(0x922548u), 0x005A1C2E);  // 005A1C28 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005A1C2E add esp, 0x0C
    c.edx = c.esp + 0x168u;  // 005A1C31 lea edx, [esp+0x168]
    Push(c, c.edx);  // 005A1C38 push edx
    c.ecx = c.esp + 0x284u;  // 005A1C39 lea ecx, [esp+0x284]
    CallAt(c, 0x0011B240, 0x005A1C45);  // 005A1C40 call 0x0011B240
    Push(c, c.eax);  // 005A1C45 push eax
    c.ecx = c.esp + 0x1Cu;  // 005A1C46 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119FC0, 0x005A1C4F);  // 005A1C4A call 0x00119FC0
    Push(c, c.esi);  // 005A1C4F push esi
    Push(c, c.edi);  // 005A1C50 push edi
    CallAt(c, R32(0x9224FCu), 0x005A1C57);  // 005A1C51 call [0x009224FC]
    c.ecx = R32(0x921E54u);  // 005A1C57 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A1C5D add esp, 0x08
    Push(c, c.ebx);  // 005A1C60 push ebx
    c.ecx = c.ecx + 0xAD0u;  // 005A1C61 add ecx, 0xAD0
    CallAt(c, 0x0045CF10, 0x005A1C6C);  // 005A1C67 call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A1C6C cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A1C70 push eax
    Push(c, c.edi);  // 005A1C71 push edi
    CallAt(c, R32(0x922B94u), 0x005A1C78);  // 005A1C72 call [0x00922B94]
    c.ecx = R32(0x921E54u);  // 005A1C78 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A1C7E add esp, 0x08
    Push(c, c.ebx);  // 005A1C81 push ebx
    c.ecx = c.ecx + 0xAD0u;  // 005A1C82 add ecx, 0xAD0
    CallAt(c, 0x0045CF10, 0x005A1C8D);  // 005A1C88 call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A1C8D cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A1C91 push eax
    Push(c, c.edi);  // 005A1C92 push edi
    CallAt(c, R32(0x922C34u), 0x005A1C99);  // 005A1C93 call [0x00922C34]
    c.esp = c.esp + 0x4u;  // 005A1C99 add esp, 0x04
    c.eax = c.esp;  // 005A1C9C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1C9E mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1CA2 mov [eax], edi
    CallAt(c, 0x0056B940, 0x005A1CA9);  // 005A1CA4 call 0x0056B940
    c.ecx = R32(0x921E54u);  // 005A1CA9 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005A1CAF add esp, 0x04
    Push(c, c.ebx);  // 005A1CB2 push ebx
    c.ecx = c.ecx + 0xAD0u;  // 005A1CB3 add ecx, 0xAD0
    c.ebp = c.eax;  // 005A1CB9 mov ebp, eax
    CallAt(c, 0x0045CF10, 0x005A1CC0);  // 005A1CBB call 0x0045CF10
    c.eax = R32(c.eax);  // 005A1CC0 mov eax, [eax]
    c.ecx = c.esp + 0xDCu;  // 005A1CC2 lea ecx, [esp+0xDC]
    Push(c, c.ecx);  // 005A1CC9 push ecx
    c.ecx = c.esp + 0x18u;  // 005A1CCA lea ecx, [esp+0x18]
    W32(c.ebp, c.eax);  // 005A1CCE mov [ebp], eax
    CallAt(c, 0x00119EF0, 0x005A1CD6);  // 005A1CD1 call 0x00119EF0
    Push(c, 0x807708u);  // 005A1CD6 push 0x807708
    Push(c, c.eax);  // 005A1CDB push eax
    c.edx = c.esp + 0xFCu;  // 005A1CDC lea edx, [esp+0xFC]
    Push(c, c.edx);  // 005A1CE3 push edx
    W8(c.esp + 0x278u, uint8_t(0x24u));  // 005A1CE4 mov byte ptr [esp+0x278], 0x24
    CallAt(c, 0x0011EEC0, 0x005A1CF1);  // 005A1CEC call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 005A1CF1 add esp, 0x0C
    Push(c, c.eax);  // 005A1CF4 push eax
    c.ecx = c.esp + 0x1Cu;  // 005A1CF5 lea ecx, [esp+0x1C]
    W8(c.esp + 0x270u, uint8_t(0x25u));  // 005A1CF9 mov byte ptr [esp+0x270], 0x25
    CallAt(c, 0x00119EC0, 0x005A1D06);  // 005A1D01 call 0x00119EC0
    c.ecx = c.esp + 0xF4u;  // 005A1D06 lea ecx, [esp+0xF4]
    W8(c.esp + 0x26Cu, uint8_t(0x24u));  // 005A1D0D mov byte ptr [esp+0x26C], 0x24
    CallAt(c, 0x0011D640, 0x005A1D1A);  // 005A1D15 call 0x0011D640
    c.ecx = c.esp + 0xDCu;  // 005A1D1A lea ecx, [esp+0xDC]
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A1D21 mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A1D2D);  // 005A1D28 call 0x0011D640
    Push(c, c.ecx);  // 005A1D2D push ecx
    c.eax = c.esp;  // 005A1D2E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1D30 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1D34 mov [eax], edi
    CallAt(c, 0x0056BAF0, 0x005A1D3B);  // 005A1D36 call 0x0056BAF0
    W32(c.eax, c.ebx);  // 005A1D3B mov [eax], ebx
    c.eax = c.esp;  // 005A1D3D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1D3F mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1D43 mov [eax], edi
    CallAt(c, 0x0056B770, 0x005A1D4A);  // 005A1D45 call 0x0056B770
    W32(c.eax, 0x18u);  // 005A1D4A mov dword ptr [eax], 0x18
    c.eax = c.esp;  // 005A1D50 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1D52 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1D56 mov [eax], edi
    CallAt(c, 0x0056AED0, 0x005A1D5D);  // 005A1D58 call 0x0056AED0
    W32(c.eax, c.ebx);  // 005A1D5D mov [eax], ebx
    c.eax = c.esp;  // 005A1D5F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1D61 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1D65 mov [eax], edi
    CallAt(c, 0x0056ABD0, 0x005A1D6C);  // 005A1D67 call 0x0056ABD0
    W32(c.eax, c.esi);  // 005A1D6C mov [eax], esi
    c.eax = c.esp;  // 005A1D6E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1D70 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005A1D74 mov [eax], esi
    CallAt(c, 0x0056B2B0, 0x005A1D7B);  // 005A1D76 call 0x0056B2B0
    W32(c.esp + 0x14u, c.esp);  // 005A1D7B mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1D7F mov [eax], edi
    c.eax = c.esp;  // 005A1D81 mov eax, esp
    Push(c, 0x592C70u);  // 005A1D83 push 0x592C70
    Push(c, c.ebx);  // 005A1D88 push ebx
    Push(c, c.ebx);  // 005A1D89 push ebx
    Push(c, c.ebx);  // 005A1D8A push ebx
    Push(c, c.ebx);  // 005A1D8B push ebx
    W32(c.eax, c.edi);  // 005A1D8C mov [eax], edi
    CallAt(c, 0x0011A910, 0x005A1D93);  // 005A1D8E call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005A1D93 add esp, 0x18
    Push(c, 0x83AB98u);  // 005A1D96 push 0x83AB98
    c.ecx = c.esp + 0xACu;  // 005A1D9B lea ecx, [esp+0xAC]
    CallAt(c, 0x0011EB50, 0x005A1DA7);  // 005A1DA2 call 0x0011EB50
    c.edi = c.eax;  // 005A1DA7 mov edi, eax
    c.eax = c.esp + 0x180u;  // 005A1DA9 lea eax, [esp+0x180]
    Push(c, c.eax);  // 005A1DB0 push eax
    c.ecx = c.esp + 0x18u;  // 005A1DB1 lea ecx, [esp+0x18]
    W8(c.esp + 0x270u, uint8_t(0x26u));  // 005A1DB5 mov byte ptr [esp+0x270], 0x26
    CallAt(c, 0x00119DA0, 0x005A1DC2);  // 005A1DBD call 0x00119DA0
    Push(c, c.ebx);  // 005A1DC2 push ebx
    Push(c, c.eax);  // 005A1DC3 push eax
    Push(c, c.edi);  // 005A1DC4 push edi
    CallAt(c, R32(0x9222F0u), 0x005A1DCB);  // 005A1DC5 call [0x009222F0]
    c.edi = c.eax;  // 005A1DCB mov edi, eax
    c.esp = c.esp + 0xCu;  // 005A1DCD add esp, 0x0C
    c.ecx = c.esp + 0xA8u;  // 005A1DD0 lea ecx, [esp+0xA8]
    W32(c.esp + 0x18u, c.edi);  // 005A1DD7 mov [esp+0x18], edi
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A1DDB mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A1DE7);  // 005A1DE2 call 0x0011D640
    c.ecx = R32(0x921E54u);  // 005A1DE7 mov ecx, [0x00921E54]
    Push(c, 0x19u);  // 005A1DED push 0x19
    c.ecx = c.ecx + 0xD28u;  // 005A1DEF add ecx, 0xD28
    CallAt(c, 0x0045CDB0, 0x005A1DFA);  // 005A1DF5 call 0x0045CDB0
    Push(c, c.ebx);  // 005A1DFA push ebx
    Push(c, c.eax);  // 005A1DFB push eax
    Push(c, c.edi);  // 005A1DFC push edi
    CallAt(c, R32(0x922548u), 0x005A1E03);  // 005A1DFD call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005A1E03 add esp, 0x0C
    c.ecx = c.esp + 0x198u;  // 005A1E06 lea ecx, [esp+0x198]
    Push(c, c.ecx);  // 005A1E0D push ecx
    c.ecx = c.esp + 0x284u;  // 005A1E0E lea ecx, [esp+0x284]
    CallAt(c, 0x0011B240, 0x005A1E1A);  // 005A1E15 call 0x0011B240
    Push(c, c.eax);  // 005A1E1A push eax
    c.ecx = c.esp + 0x1Cu;  // 005A1E1B lea ecx, [esp+0x1C]
    CallAt(c, 0x00119FC0, 0x005A1E24);  // 005A1E1F call 0x00119FC0
    Push(c, c.esi);  // 005A1E24 push esi
    Push(c, c.edi);  // 005A1E25 push edi
    CallAt(c, R32(0x9224FCu), 0x005A1E2C);  // 005A1E26 call [0x009224FC]
    c.ecx = R32(0x921E54u);  // 005A1E2C mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A1E32 add esp, 0x08
    Push(c, 0x1u);  // 005A1E35 push 0x01
    c.ecx = c.ecx + 0xAD0u;  // 005A1E37 add ecx, 0xAD0
    CallAt(c, 0x0045CF10, 0x005A1E42);  // 005A1E3D call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A1E42 cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A1E46 push eax
    Push(c, c.edi);  // 005A1E47 push edi
    CallAt(c, R32(0x922B94u), 0x005A1E4E);  // 005A1E48 call [0x00922B94]
    c.ecx = R32(0x921E54u);  // 005A1E4E mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A1E54 add esp, 0x08
    Push(c, 0x1u);  // 005A1E57 push 0x01
    c.ecx = c.ecx + 0xAD0u;  // 005A1E59 add ecx, 0xAD0
    CallAt(c, 0x0045CF10, 0x005A1E64);  // 005A1E5F call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A1E64 cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A1E68 push eax
    Push(c, c.edi);  // 005A1E69 push edi
    CallAt(c, R32(0x922C34u), 0x005A1E70);  // 005A1E6A call [0x00922C34]
    c.esp = c.esp + 0x4u;  // 005A1E70 add esp, 0x04
    c.eax = c.esp;  // 005A1E73 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1E75 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1E79 mov [eax], edi
    CallAt(c, 0x0056B940, 0x005A1E80);  // 005A1E7B call 0x0056B940
    c.ecx = R32(0x921E54u);  // 005A1E80 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005A1E86 add esp, 0x04
    Push(c, 0x1u);  // 005A1E89 push 0x01
    c.ecx = c.ecx + 0xAD0u;  // 005A1E8B add ecx, 0xAD0
    c.ebp = c.eax;  // 005A1E91 mov ebp, eax
    CallAt(c, 0x0045CF10, 0x005A1E98);  // 005A1E93 call 0x0045CF10
    c.edx = R32(c.eax);  // 005A1E98 mov edx, [eax]
    c.eax = c.esp + 0xB8u;  // 005A1E9A lea eax, [esp+0xB8]
    Push(c, c.eax);  // 005A1EA1 push eax
    c.ecx = c.esp + 0x18u;  // 005A1EA2 lea ecx, [esp+0x18]
    W32(c.ebp, c.edx);  // 005A1EA6 mov [ebp], edx
    CallAt(c, 0x00119EF0, 0x005A1EAE);  // 005A1EA9 call 0x00119EF0
    Push(c, 0x807700u);  // 005A1EAE push 0x807700
    Push(c, c.eax);  // 005A1EB3 push eax
    c.ecx = c.esp + 0xB8u;  // 005A1EB4 lea ecx, [esp+0xB8]
    Push(c, c.ecx);  // 005A1EBB push ecx
    W8(c.esp + 0x278u, uint8_t(0x27u));  // 005A1EBC mov byte ptr [esp+0x278], 0x27
    CallAt(c, 0x0011EEC0, 0x005A1EC9);  // 005A1EC4 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 005A1EC9 add esp, 0x0C
    Push(c, c.eax);  // 005A1ECC push eax
    c.ecx = c.esp + 0x1Cu;  // 005A1ECD lea ecx, [esp+0x1C]
    W8(c.esp + 0x270u, uint8_t(0x28u));  // 005A1ED1 mov byte ptr [esp+0x270], 0x28
    CallAt(c, 0x00119EC0, 0x005A1EDE);  // 005A1ED9 call 0x00119EC0
    c.ecx = c.esp + 0xB0u;  // 005A1EDE lea ecx, [esp+0xB0]
    W8(c.esp + 0x26Cu, uint8_t(0x27u));  // 005A1EE5 mov byte ptr [esp+0x26C], 0x27
    CallAt(c, 0x0011D640, 0x005A1EF2);  // 005A1EED call 0x0011D640
    c.ecx = c.esp + 0xB8u;  // 005A1EF2 lea ecx, [esp+0xB8]
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A1EF9 mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A1F05);  // 005A1F00 call 0x0011D640
    Push(c, c.ecx);  // 005A1F05 push ecx
    c.eax = c.esp;  // 005A1F06 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1F08 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1F0C mov [eax], edi
    CallAt(c, 0x0056BAF0, 0x005A1F13);  // 005A1F0E call 0x0056BAF0
    W32(c.eax, c.ebx);  // 005A1F13 mov [eax], ebx
    c.eax = c.esp;  // 005A1F15 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1F17 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1F1B mov [eax], edi
    CallAt(c, 0x0056B770, 0x005A1F22);  // 005A1F1D call 0x0056B770
    W32(c.eax, 0x19u);  // 005A1F22 mov dword ptr [eax], 0x19
    c.eax = c.esp;  // 005A1F28 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1F2A mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1F2E mov [eax], edi
    CallAt(c, 0x0056AED0, 0x005A1F35);  // 005A1F30 call 0x0056AED0
    W32(c.eax, 0x1u);  // 005A1F35 mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 005A1F3B mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1F3D mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1F41 mov [eax], edi
    CallAt(c, 0x0056ABD0, 0x005A1F48);  // 005A1F43 call 0x0056ABD0
    W32(c.eax, c.esi);  // 005A1F48 mov [eax], esi
    c.eax = c.esp;  // 005A1F4A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A1F4C mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005A1F50 mov [eax], esi
    CallAt(c, 0x0056B580, 0x005A1F57);  // 005A1F52 call 0x0056B580
    W32(c.esp + 0x14u, c.esp);  // 005A1F57 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A1F5B mov [eax], edi
    c.eax = c.esp;  // 005A1F5D mov eax, esp
    Push(c, 0x592C70u);  // 005A1F5F push 0x592C70
    Push(c, c.ebx);  // 005A1F64 push ebx
    Push(c, c.ebx);  // 005A1F65 push ebx
    Push(c, c.ebx);  // 005A1F66 push ebx
    Push(c, c.ebx);  // 005A1F67 push ebx
    W32(c.eax, c.edi);  // 005A1F68 mov [eax], edi
    CallAt(c, 0x0011A910, 0x005A1F6F);  // 005A1F6A call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005A1F6F add esp, 0x18
    Push(c, 0x83AB98u);  // 005A1F72 push 0x83AB98
    c.ecx = c.esp + 0xC4u;  // 005A1F77 lea ecx, [esp+0xC4]
    CallAt(c, 0x0011EB50, 0x005A1F83);  // 005A1F7E call 0x0011EB50
    c.edi = c.eax;  // 005A1F83 mov edi, eax
    c.edx = c.esp + 0x1B0u;  // 005A1F85 lea edx, [esp+0x1B0]
    Push(c, c.edx);  // 005A1F8C push edx
    c.ecx = c.esp + 0x18u;  // 005A1F8D lea ecx, [esp+0x18]
    W8(c.esp + 0x270u, uint8_t(0x29u));  // 005A1F91 mov byte ptr [esp+0x270], 0x29
    CallAt(c, 0x00119DA0, 0x005A1F9E);  // 005A1F99 call 0x00119DA0
    Push(c, c.ebx);  // 005A1F9E push ebx
    Push(c, c.eax);  // 005A1F9F push eax
    Push(c, c.edi);  // 005A1FA0 push edi
    CallAt(c, R32(0x9222F0u), 0x005A1FA7);  // 005A1FA1 call [0x009222F0]
    c.edi = c.eax;  // 005A1FA7 mov edi, eax
    c.esp = c.esp + 0xCu;  // 005A1FA9 add esp, 0x0C
    c.ecx = c.esp + 0xC0u;  // 005A1FAC lea ecx, [esp+0xC0]
    W32(c.esp + 0x18u, c.edi);  // 005A1FB3 mov [esp+0x18], edi
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A1FB7 mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A1FC3);  // 005A1FBE call 0x0011D640
    c.ecx = R32(0x921E54u);  // 005A1FC3 mov ecx, [0x00921E54]
    Push(c, 0x1Au);  // 005A1FC9 push 0x1A
    c.ecx = c.ecx + 0xD28u;  // 005A1FCB add ecx, 0xD28
    CallAt(c, 0x0045CDB0, 0x005A1FD6);  // 005A1FD1 call 0x0045CDB0
    Push(c, c.ebx);  // 005A1FD6 push ebx
    Push(c, c.eax);  // 005A1FD7 push eax
    Push(c, c.edi);  // 005A1FD8 push edi
    CallAt(c, R32(0x922548u), 0x005A1FDF);  // 005A1FD9 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005A1FDF add esp, 0x0C
    c.eax = c.esp + 0x1C8u;  // 005A1FE2 lea eax, [esp+0x1C8]
    Push(c, c.eax);  // 005A1FE9 push eax
    c.ecx = c.esp + 0x284u;  // 005A1FEA lea ecx, [esp+0x284]
    CallAt(c, 0x0011B240, 0x005A1FF6);  // 005A1FF1 call 0x0011B240
    Push(c, c.eax);  // 005A1FF6 push eax
    c.ecx = c.esp + 0x1Cu;  // 005A1FF7 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119FC0, 0x005A2000);  // 005A1FFB call 0x00119FC0
    Push(c, c.esi);  // 005A2000 push esi
    Push(c, c.edi);  // 005A2001 push edi
    CallAt(c, R32(0x9224FCu), 0x005A2008);  // 005A2002 call [0x009224FC]
    c.ecx = R32(0x921E54u);  // 005A2008 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A200E add esp, 0x08
    Push(c, 0x2u);  // 005A2011 push 0x02
    c.ecx = c.ecx + 0xAD0u;  // 005A2013 add ecx, 0xAD0
    CallAt(c, 0x0045CF10, 0x005A201E);  // 005A2019 call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A201E cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A2022 push eax
    Push(c, c.edi);  // 005A2023 push edi
    CallAt(c, R32(0x922B94u), 0x005A202A);  // 005A2024 call [0x00922B94]
    c.ecx = R32(0x921E54u);  // 005A202A mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A2030 add esp, 0x08
    Push(c, 0x2u);  // 005A2033 push 0x02
    c.ecx = c.ecx + 0xAD0u;  // 005A2035 add ecx, 0xAD0
    CallAt(c, 0x0045CF10, 0x005A2040);  // 005A203B call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A2040 cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A2044 push eax
    Push(c, c.edi);  // 005A2045 push edi
    CallAt(c, R32(0x922C34u), 0x005A204C);  // 005A2046 call [0x00922C34]
    c.esp = c.esp + 0x4u;  // 005A204C add esp, 0x04
    c.eax = c.esp;  // 005A204F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A2051 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A2055 mov [eax], edi
    CallAt(c, 0x0056B940, 0x005A205C);  // 005A2057 call 0x0056B940
    c.ecx = R32(0x921E54u);  // 005A205C mov ecx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005A2062 add esp, 0x04
    c.ebp = c.eax;  // 005A2065 mov ebp, eax
    Push(c, 0x2u);  // 005A2067 push 0x02
    c.ecx = c.ecx + 0xAD0u;  // 005A2069 add ecx, 0xAD0
    CallAt(c, 0x0045CF10, 0x005A2074);  // 005A206F call 0x0045CF10
    c.ecx = R32(c.eax);  // 005A2074 mov ecx, [eax]
    c.edx = c.esp + 0xD0u;  // 005A2076 lea edx, [esp+0xD0]
    W32(c.ebp, c.ecx);  // 005A207D mov [ebp], ecx
    Push(c, c.edx);  // 005A2080 push edx
    c.ecx = c.esp + 0x18u;  // 005A2081 lea ecx, [esp+0x18]
    CallAt(c, 0x00119EF0, 0x005A208A);  // 005A2085 call 0x00119EF0
    Push(c, 0x8076F8u);  // 005A208A push 0x8076F8
    Push(c, c.eax);  // 005A208F push eax
    c.eax = c.esp + 0xD0u;  // 005A2090 lea eax, [esp+0xD0]
    Push(c, c.eax);  // 005A2097 push eax
    W8(c.esp + 0x278u, uint8_t(0x2Au));  // 005A2098 mov byte ptr [esp+0x278], 0x2A
    CallAt(c, 0x0011EEC0, 0x005A20A5);  // 005A20A0 call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 005A20A5 add esp, 0x0C
    Push(c, c.eax);  // 005A20A8 push eax
    c.ecx = c.esp + 0x1Cu;  // 005A20A9 lea ecx, [esp+0x1C]
    W8(c.esp + 0x270u, uint8_t(0x2Bu));  // 005A20AD mov byte ptr [esp+0x270], 0x2B
    CallAt(c, 0x00119EC0, 0x005A20BA);  // 005A20B5 call 0x00119EC0
    c.ecx = c.esp + 0xC8u;  // 005A20BA lea ecx, [esp+0xC8]
    W8(c.esp + 0x26Cu, uint8_t(0x2Au));  // 005A20C1 mov byte ptr [esp+0x26C], 0x2A
    CallAt(c, 0x0011D640, 0x005A20CE);  // 005A20C9 call 0x0011D640
    c.ecx = c.esp + 0xD0u;  // 005A20CE lea ecx, [esp+0xD0]
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A20D5 mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A20E1);  // 005A20DC call 0x0011D640
    Push(c, c.ecx);  // 005A20E1 push ecx
    c.eax = c.esp;  // 005A20E2 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A20E4 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A20E8 mov [eax], edi
    CallAt(c, 0x0056BAF0, 0x005A20EF);  // 005A20EA call 0x0056BAF0
    W32(c.eax, c.ebx);  // 005A20EF mov [eax], ebx
    c.eax = c.esp;  // 005A20F1 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A20F3 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A20F7 mov [eax], edi
    CallAt(c, 0x0056B770, 0x005A20FE);  // 005A20F9 call 0x0056B770
    W32(c.eax, 0x1Au);  // 005A20FE mov dword ptr [eax], 0x1A
    c.eax = c.esp;  // 005A2104 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A2106 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A210A mov [eax], edi
    CallAt(c, 0x0056AED0, 0x005A2111);  // 005A210C call 0x0056AED0
    W32(c.eax, 0x2u);  // 005A2111 mov dword ptr [eax], 0x02
    c.eax = c.esp;  // 005A2117 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A2119 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A211D mov [eax], edi
    CallAt(c, 0x0056ABD0, 0x005A2124);  // 005A211F call 0x0056ABD0
    W32(c.eax, c.esi);  // 005A2124 mov [eax], esi
    c.eax = c.esp;  // 005A2126 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A2128 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005A212C mov [eax], esi
    CallAt(c, 0x0056AA20, 0x005A2133);  // 005A212E call 0x0056AA20
    W32(c.esp + 0x14u, c.esp);  // 005A2133 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A2137 mov [eax], edi
    c.eax = c.esp;  // 005A2139 mov eax, esp
    Push(c, 0x592C70u);  // 005A213B push 0x592C70
    Push(c, c.ebx);  // 005A2140 push ebx
    Push(c, c.ebx);  // 005A2141 push ebx
    Push(c, c.ebx);  // 005A2142 push ebx
    Push(c, c.ebx);  // 005A2143 push ebx
    W32(c.eax, c.edi);  // 005A2144 mov [eax], edi
    CallAt(c, 0x0011A910, 0x005A214B);  // 005A2146 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005A214B add esp, 0x18
    Push(c, 0x83AB98u);  // 005A214E push 0x83AB98
    c.ecx = c.esp + 0xDCu;  // 005A2153 lea ecx, [esp+0xDC]
    CallAt(c, 0x0011EB50, 0x005A215F);  // 005A215A call 0x0011EB50
    c.edi = c.eax;  // 005A215F mov edi, eax
    c.ecx = c.esp + 0x1E0u;  // 005A2161 lea ecx, [esp+0x1E0]
    Push(c, c.ecx);  // 005A2168 push ecx
    c.ecx = c.esp + 0x18u;  // 005A2169 lea ecx, [esp+0x18]
    W8(c.esp + 0x270u, uint8_t(0x2Cu));  // 005A216D mov byte ptr [esp+0x270], 0x2C
    CallAt(c, 0x00119DA0, 0x005A217A);  // 005A2175 call 0x00119DA0
    Push(c, c.ebx);  // 005A217A push ebx
    Push(c, c.eax);  // 005A217B push eax
    Push(c, c.edi);  // 005A217C push edi
    CallAt(c, R32(0x9222F0u), 0x005A2183);  // 005A217D call [0x009222F0]
    c.edi = c.eax;  // 005A2183 mov edi, eax
    c.esp = c.esp + 0xCu;  // 005A2185 add esp, 0x0C
    W32(c.esp + 0x18u, c.edi);  // 005A2188 mov [esp+0x18], edi
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A218C mov byte ptr [esp+0x26C], bl
    c.ecx = c.esp + 0xD8u;  // 005A2193 lea ecx, [esp+0xD8]
    CallAt(c, 0x0011D640, 0x005A219F);  // 005A219A call 0x0011D640
    c.ecx = R32(0x921E54u);  // 005A219F mov ecx, [0x00921E54]
    Push(c, 0x1Bu);  // 005A21A5 push 0x1B
    c.ecx = c.ecx + 0xD28u;  // 005A21A7 add ecx, 0xD28
    CallAt(c, 0x0045CDB0, 0x005A21B2);  // 005A21AD call 0x0045CDB0
    Push(c, c.ebx);  // 005A21B2 push ebx
    Push(c, c.eax);  // 005A21B3 push eax
    Push(c, c.edi);  // 005A21B4 push edi
    CallAt(c, R32(0x922548u), 0x005A21BB);  // 005A21B5 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005A21BB add esp, 0x0C
    c.edx = c.esp + 0x1F8u;  // 005A21BE lea edx, [esp+0x1F8]
    Push(c, c.edx);  // 005A21C5 push edx
    c.ecx = c.esp + 0x284u;  // 005A21C6 lea ecx, [esp+0x284]
    CallAt(c, 0x0011B240, 0x005A21D2);  // 005A21CD call 0x0011B240
    Push(c, c.eax);  // 005A21D2 push eax
    c.ecx = c.esp + 0x1Cu;  // 005A21D3 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119FC0, 0x005A21DC);  // 005A21D7 call 0x00119FC0
    Push(c, c.esi);  // 005A21DC push esi
    Push(c, c.edi);  // 005A21DD push edi
    CallAt(c, R32(0x9224FCu), 0x005A21E4);  // 005A21DE call [0x009224FC]
    c.ecx = R32(0x921E54u);  // 005A21E4 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A21EA add esp, 0x08
    Push(c, 0x3u);  // 005A21ED push 0x03
    c.ecx = c.ecx + 0xAD0u;  // 005A21EF add ecx, 0xAD0
    CallAt(c, 0x0045CF10, 0x005A21FA);  // 005A21F5 call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A21FA cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A21FE push eax
    Push(c, c.edi);  // 005A21FF push edi
    CallAt(c, R32(0x922B94u), 0x005A2206);  // 005A2200 call [0x00922B94]
    c.ecx = R32(0x921E54u);  // 005A2206 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A220C add esp, 0x08
    Push(c, 0x3u);  // 005A220F push 0x03
    c.ecx = c.ecx + 0xAD0u;  // 005A2211 add ecx, 0xAD0
    CallAt(c, 0x0045CF10, 0x005A221C);  // 005A2217 call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A221C cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A2220 push eax
    Push(c, c.edi);  // 005A2221 push edi
    CallAt(c, R32(0x922C34u), 0x005A2228);  // 005A2222 call [0x00922C34]
    c.esp = c.esp + 0x4u;  // 005A2228 add esp, 0x04
    c.eax = c.esp;  // 005A222B mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A222D mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A2231 mov [eax], edi
    CallAt(c, 0x0056B940, 0x005A2238);  // 005A2233 call 0x0056B940
    c.ecx = R32(0x921E54u);  // 005A2238 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005A223E add esp, 0x04
    Push(c, 0x3u);  // 005A2241 push 0x03
    c.ecx = c.ecx + 0xAD0u;  // 005A2243 add ecx, 0xAD0
    c.ebp = c.eax;  // 005A2249 mov ebp, eax
    CallAt(c, 0x0045CF10, 0x005A2250);  // 005A224B call 0x0045CF10
    c.eax = R32(c.eax);  // 005A2250 mov eax, [eax]
    c.ecx = c.esp + 0xE8u;  // 005A2252 lea ecx, [esp+0xE8]
    Push(c, c.ecx);  // 005A2259 push ecx
    c.ecx = c.esp + 0x18u;  // 005A225A lea ecx, [esp+0x18]
    W32(c.ebp, c.eax);  // 005A225E mov [ebp], eax
    CallAt(c, 0x00119EF0, 0x005A2266);  // 005A2261 call 0x00119EF0
    Push(c, 0x8076F0u);  // 005A2266 push 0x8076F0
    Push(c, c.eax);  // 005A226B push eax
    c.edx = c.esp + 0xE8u;  // 005A226C lea edx, [esp+0xE8]
    Push(c, c.edx);  // 005A2273 push edx
    W8(c.esp + 0x278u, uint8_t(0x2Du));  // 005A2274 mov byte ptr [esp+0x278], 0x2D
    CallAt(c, 0x0011EEC0, 0x005A2281);  // 005A227C call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 005A2281 add esp, 0x0C
    Push(c, c.eax);  // 005A2284 push eax
    c.ecx = c.esp + 0x1Cu;  // 005A2285 lea ecx, [esp+0x1C]
    W8(c.esp + 0x270u, uint8_t(0x2Eu));  // 005A2289 mov byte ptr [esp+0x270], 0x2E
    CallAt(c, 0x00119EC0, 0x005A2296);  // 005A2291 call 0x00119EC0
    c.ecx = c.esp + 0xE0u;  // 005A2296 lea ecx, [esp+0xE0]
    W8(c.esp + 0x26Cu, uint8_t(0x2Du));  // 005A229D mov byte ptr [esp+0x26C], 0x2D
    CallAt(c, 0x0011D640, 0x005A22AA);  // 005A22A5 call 0x0011D640
    c.ecx = c.esp + 0xE8u;  // 005A22AA lea ecx, [esp+0xE8]
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A22B1 mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A22BD);  // 005A22B8 call 0x0011D640
    Push(c, c.ecx);  // 005A22BD push ecx
    c.eax = c.esp;  // 005A22BE mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A22C0 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A22C4 mov [eax], edi
    CallAt(c, 0x0056BAF0, 0x005A22CB);  // 005A22C6 call 0x0056BAF0
    W32(c.eax, c.ebx);  // 005A22CB mov [eax], ebx
    c.eax = c.esp;  // 005A22CD mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A22CF mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A22D3 mov [eax], edi
    CallAt(c, 0x0056B770, 0x005A22DA);  // 005A22D5 call 0x0056B770
    W32(c.eax, 0x1Bu);  // 005A22DA mov dword ptr [eax], 0x1B
    c.eax = c.esp;  // 005A22E0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A22E2 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A22E6 mov [eax], edi
    CallAt(c, 0x0056AED0, 0x005A22ED);  // 005A22E8 call 0x0056AED0
    W32(c.eax, 0x3u);  // 005A22ED mov dword ptr [eax], 0x03
    c.eax = c.esp;  // 005A22F3 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A22F5 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A22F9 mov [eax], edi
    CallAt(c, 0x0056ABD0, 0x005A2300);  // 005A22FB call 0x0056ABD0
    W32(c.eax, c.esi);  // 005A2300 mov [eax], esi
    c.eax = c.esp;  // 005A2302 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A2304 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005A2308 mov [eax], esi
    CallAt(c, 0x0056B630, 0x005A230F);  // 005A230A call 0x0056B630
    W32(c.esp + 0x14u, c.esp);  // 005A230F mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A2313 mov [eax], edi
    c.eax = c.esp;  // 005A2315 mov eax, esp
    Push(c, 0x592C70u);  // 005A2317 push 0x592C70
    Push(c, c.ebx);  // 005A231C push ebx
    Push(c, c.ebx);  // 005A231D push ebx
    Push(c, c.ebx);  // 005A231E push ebx
    Push(c, c.ebx);  // 005A231F push ebx
    W32(c.eax, c.edi);  // 005A2320 mov [eax], edi
    CallAt(c, 0x0011A910, 0x005A2327);  // 005A2322 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 005A2327 add esp, 0x14
    W32(c.esp + 0x14u, c.esp);  // 005A232A mov [esp+0x14], esp
    c.eax = c.esp;  // 005A232E mov eax, esp
    Push(c, 0x599960u);  // 005A2330 push 0x599960
    goto loc_005A2902;  // 005A2335 jmp 0x005A2902
loc_005A233A:
    Push(c, 0x7FDEB4u);  // 005A233A push 0x7FDEB4
    c.ecx = c.esp + 0x24u;  // 005A233F lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x005A2348);  // 005A2343 call 0x0011EB50
    Push(c, 0x7FDEB4u);  // 005A2348 push 0x7FDEB4
    c.ecx = c.esp + 0x48u;  // 005A234D lea ecx, [esp+0x48]
    W8(c.esp + 0x270u, uint8_t(0x2Fu));  // 005A2351 mov byte ptr [esp+0x270], 0x2F
    CallAt(c, 0x0011EB50, 0x005A235E);  // 005A2359 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 005A235E mov ecx, [0x00921E54]
    Push(c, 0x24u);  // 005A2364 push 0x24
    c.ecx = c.ecx + 0xD28u;  // 005A2366 add ecx, 0xD28
    W8(c.esp + 0x270u, uint8_t(0x30u));  // 005A236C mov byte ptr [esp+0x270], 0x30
    CallAt(c, 0x0045CDB0, 0x005A2379);  // 005A2374 call 0x0045CDB0
    Push(c, c.ebx);  // 005A2379 push ebx
    c.ecx = c.esp + 0x74u;  // 005A237A lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 005A237E push ecx
    c.edx = c.esp + 0x6Cu;  // 005A237F lea edx, [esp+0x6C]
    Push(c, c.edx);  // 005A2383 push edx
    c.ecx = c.esp + 0x2Cu;  // 005A2384 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005A2388 push ecx
    c.edx = c.esp + 0x54u;  // 005A2389 lea edx, [esp+0x54]
    Push(c, c.edx);  // 005A238D push edx
    Push(c, c.eax);  // 005A238E push eax
    CallAt(c, R32(0x9222FCu), 0x005A2395);  // 005A238F call [0x009222FC]
    c.esi = c.eax;  // 005A2395 mov esi, eax
    c.esp = c.esp + 0x18u;  // 005A2397 add esp, 0x18
    c.ecx = c.esp + 0x44u;  // 005A239A lea ecx, [esp+0x44]
    W32(c.esp + 0x14u, c.esi);  // 005A239E mov [esp+0x14], esi
    W8(c.esp + 0x26Cu, uint8_t(0x2Fu));  // 005A23A2 mov byte ptr [esp+0x26C], 0x2F
    CallAt(c, 0x0011D640, 0x005A23AF);  // 005A23AA call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 005A23AF lea ecx, [esp+0x20]
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A23B3 mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A23BF);  // 005A23BA call 0x0011D640
    c.eax = c.esp + 0x288u;  // 005A23BF lea eax, [esp+0x288]
    Push(c, c.eax);  // 005A23C6 push eax
    c.ecx = c.esp + 0x18u;  // 005A23C7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011B2A0, 0x005A23D0);  // 005A23CB call 0x0011B2A0
    Push(c, c.ecx);  // 005A23D0 push ecx
    c.eax = c.esp;  // 005A23D1 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A23D3 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005A23D7 mov [eax], esi
    CallAt(c, 0x0056B680, 0x005A23DE);  // 005A23D9 call 0x0056B680
    W32(c.eax, 0x3u);  // 005A23DE mov dword ptr [eax], 0x03
    c.eax = c.esp;  // 005A23E4 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A23E6 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005A23EA mov [eax], esi
    CallAt(c, 0x0056B3E0, 0x005A23F1);  // 005A23EC call 0x0056B3E0
    c.ecx = R32(c.esp + 0x284u);  // 005A23F1 mov ecx, [esp+0x284]
    c.esp = c.esp + 0x4u;  // 005A23F8 add esp, 0x04
    W32(c.eax, c.ecx);  // 005A23FB mov [eax], ecx
    Push(c, 0x7FDEB4u);  // 005A23FD push 0x7FDEB4
    c.ecx = c.esp + 0x2Cu;  // 005A2402 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x005A240B);  // 005A2406 call 0x0011EB50
    c.edx = c.esp + 0x28u;  // 005A240B lea edx, [esp+0x28]
    Push(c, c.edx);  // 005A240F push edx
    c.ecx = c.esp + 0x18u;  // 005A2410 lea ecx, [esp+0x18]
    W8(c.esp + 0x270u, uint8_t(0x31u));  // 005A2414 mov byte ptr [esp+0x270], 0x31
    CallAt(c, 0x00119EC0, 0x005A2421);  // 005A241C call 0x00119EC0
    c.ecx = c.esp + 0x28u;  // 005A2421 lea ecx, [esp+0x28]
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A2425 mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A2431);  // 005A242C call 0x0011D640
    Push(c, 0xA2D08u);  // 005A2431 push 0xA2D08
    Push(c, c.esi);  // 005A2436 push esi
    CallAt(c, R32(0x922B94u), 0x005A243D);  // 005A2437 call [0x00922B94]
    Push(c, c.ebx);  // 005A243D push ebx
    Push(c, c.esi);  // 005A243E push esi
    CallAt(c, R32(0x92255Cu), 0x005A2445);  // 005A243F call [0x0092255C]
    c.eax = c.esp + 0x290u;  // 005A2445 lea eax, [esp+0x290]
    Push(c, c.eax);  // 005A244C push eax
    Push(c, c.esi);  // 005A244D push esi
    CallAt(c, R32(0x92287Cu), 0x005A2454);  // 005A244E call [0x0092287C]
    Push(c, c.ebx);  // 005A2454 push ebx
    Push(c, c.esi);  // 005A2455 push esi
    CallAt(c, R32(0x922560u), 0x005A245C);  // 005A2456 call [0x00922560]
    Push(c, c.esi);  // 005A245C push esi
    CallAt(c, R32(0x922568u), 0x005A2463);  // 005A245D call [0x00922568]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x2A8u)));  // 005A2463 mov al, byte ptr [esp+0x2A8]
    c.esp = c.esp + 0x24u;  // 005A246A add esp, 0x24
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) {  // 005A246F jz 0x005A2485
        Push(c, c.ecx);  // 005A2471 push ecx
        c.eax = c.esp;  // 005A2472 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 005A2474 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 005A2478 mov [eax], esi
        CallAt(c, 0x0056A930, 0x005A247F);  // 005A247A call 0x0056A930
        c.esp = c.esp + 0x4u;  // 005A247F add esp, 0x04
        W8(c.eax, uint8_t(0x1u));  // 005A2482 mov byte ptr [eax], 0x01
    }
    Push(c, 0x83AB98u);  // 005A2485 push 0x83AB98
    c.ecx = c.esp + 0x84u;  // 005A248A lea ecx, [esp+0x84]
    CallAt(c, 0x0011EB50, 0x005A2496);  // 005A2491 call 0x0011EB50
    c.edi = c.eax;  // 005A2496 mov edi, eax
    c.ecx = c.esp + 0x210u;  // 005A2498 lea ecx, [esp+0x210]
    Push(c, c.ecx);  // 005A249F push ecx
    c.ecx = c.esp + 0x18u;  // 005A24A0 lea ecx, [esp+0x18]
    W8(c.esp + 0x270u, uint8_t(0x32u));  // 005A24A4 mov byte ptr [esp+0x270], 0x32
    CallAt(c, 0x00119DA0, 0x005A24B1);  // 005A24AC call 0x00119DA0
    Push(c, c.ebx);  // 005A24B1 push ebx
    Push(c, c.eax);  // 005A24B2 push eax
    Push(c, c.edi);  // 005A24B3 push edi
    CallAt(c, R32(0x9222F0u), 0x005A24BA);  // 005A24B4 call [0x009222F0]
    c.edi = c.eax;  // 005A24BA mov edi, eax
    c.esp = c.esp + 0xCu;  // 005A24BC add esp, 0x0C
    c.ecx = c.esp + 0x80u;  // 005A24BF lea ecx, [esp+0x80]
    W32(c.esp + 0x18u, c.edi);  // 005A24C6 mov [esp+0x18], edi
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A24CA mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A24D6);  // 005A24D1 call 0x0011D640
    c.edx = c.esp + 0x228u;  // 005A24D6 lea edx, [esp+0x228]
    Push(c, c.edx);  // 005A24DD push edx
    c.ecx = c.esp + 0x18u;  // 005A24DE lea ecx, [esp+0x18]
    CallAt(c, 0x00119FF0, 0x005A24E7);  // 005A24E2 call 0x00119FF0
    Push(c, c.eax);  // 005A24E7 push eax
    c.ecx = c.esp + 0x1Cu;  // 005A24E8 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119FC0, 0x005A24F1);  // 005A24EC call 0x00119FC0
    c.ecx = R32(0x921E54u);  // 005A24F1 mov ecx, [0x00921E54]
    Push(c, 0x24u);  // 005A24F7 push 0x24
    c.ecx = c.ecx + 0xD28u;  // 005A24F9 add ecx, 0xD28
    CallAt(c, 0x0045CDB0, 0x005A2504);  // 005A24FF call 0x0045CDB0
    Push(c, c.ebx);  // 005A2504 push ebx
    Push(c, c.eax);  // 005A2505 push eax
    Push(c, c.edi);  // 005A2506 push edi
    CallAt(c, R32(0x922548u), 0x005A250D);  // 005A2507 call [0x00922548]
    Push(c, c.esi);  // 005A250D push esi
    Push(c, c.edi);  // 005A250E push edi
    CallAt(c, R32(0x9224FCu), 0x005A2515);  // 005A250F call [0x009224FC]
    Push(c, 0xA2D08u);  // 005A2515 push 0xA2D08
    Push(c, c.edi);  // 005A251A push edi
    CallAt(c, R32(0x922B94u), 0x005A2521);  // 005A251B call [0x00922B94]
    c.ecx = R32(0x921E54u);  // 005A2521 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x1Cu;  // 005A2527 add esp, 0x1C
    Push(c, c.ebx);  // 005A252A push ebx
    c.ecx = c.ecx + 0xC60u;  // 005A252B add ecx, 0xC60
    CallAt(c, 0x0045CF10, 0x005A2536);  // 005A2531 call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A2536 cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A253A push eax
    Push(c, c.edi);  // 005A253B push edi
    CallAt(c, R32(0x922C34u), 0x005A2542);  // 005A253C call [0x00922C34]
    c.esp = c.esp + 0x4u;  // 005A2542 add esp, 0x04
    c.eax = c.esp;  // 005A2545 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A2547 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A254B mov [eax], edi
    CallAt(c, 0x0056B940, 0x005A2552);  // 005A254D call 0x0056B940
    c.ecx = R32(0x921E54u);  // 005A2552 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005A2558 add esp, 0x04
    Push(c, c.ebx);  // 005A255B push ebx
    c.ecx = c.ecx + 0xC60u;  // 005A255C add ecx, 0xC60
    c.ebp = c.eax;  // 005A2562 mov ebp, eax
    CallAt(c, 0x0045CF10, 0x005A2569);  // 005A2564 call 0x0045CF10
    c.eax = R32(c.eax);  // 005A2569 mov eax, [eax]
    Push(c, c.ecx);  // 005A256B push ecx
    W32(c.ebp, c.eax);  // 005A256C mov [ebp], eax
    c.eax = c.esp;  // 005A256F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A2571 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A2575 mov [eax], edi
    CallAt(c, 0x0056BAF0, 0x005A257C);  // 005A2577 call 0x0056BAF0
    c.esp = c.esp + 0x4u;  // 005A257C add esp, 0x04
    Push(c, 0x8076DCu);  // 005A257F push 0x8076DC
    c.ecx = c.esp + 0x34u;  // 005A2584 lea ecx, [esp+0x34]
    W32(c.eax, c.ebx);  // 005A2588 mov [eax], ebx
    CallAt(c, 0x0011EB50, 0x005A258F);  // 005A258A call 0x0011EB50
    c.ecx = c.esp + 0x30u;  // 005A258F lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005A2593 push ecx
    c.ecx = c.esp + 0x1Cu;  // 005A2594 lea ecx, [esp+0x1C]
    W8(c.esp + 0x270u, uint8_t(0x33u));  // 005A2598 mov byte ptr [esp+0x270], 0x33
    CallAt(c, 0x00119EC0, 0x005A25A5);  // 005A25A0 call 0x00119EC0
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A25A5 mov byte ptr [esp+0x26C], bl
    c.ecx = c.esp + 0x30u;  // 005A25AC lea ecx, [esp+0x30]
    CallAt(c, 0x0011D640, 0x005A25B5);  // 005A25B0 call 0x0011D640
    Push(c, c.ecx);  // 005A25B5 push ecx
    c.eax = c.esp;  // 005A25B6 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A25B8 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A25BC mov [eax], edi
    CallAt(c, 0x0056B680, 0x005A25C3);  // 005A25BE call 0x0056B680
    W32(c.eax, 0x3u);  // 005A25C3 mov dword ptr [eax], 0x03
    goto loc_005A2875;  // 005A25C9 jmp 0x005A2875
loc_005A25CE:
    Push(c, 0x8076D8u);  // 005A25CE push 0x8076D8
    c.ecx = c.esp + 0x44u;  // 005A25D3 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x005A25DC);  // 005A25D7 call 0x0011EB50
    Push(c, 0x8076D8u);  // 005A25DC push 0x8076D8
    c.ecx = c.esp + 0x3Cu;  // 005A25E1 lea ecx, [esp+0x3C]
    W8(c.esp + 0x270u, uint8_t(0x34u));  // 005A25E5 mov byte ptr [esp+0x270], 0x34
    CallAt(c, 0x0011EB50, 0x005A25F2);  // 005A25ED call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 005A25F2 mov ecx, [0x00921E54]
    Push(c, 0x26u);  // 005A25F8 push 0x26
    c.ecx = c.ecx + 0xD28u;  // 005A25FA add ecx, 0xD28
    W8(c.esp + 0x270u, uint8_t(0x35u));  // 005A2600 mov byte ptr [esp+0x270], 0x35
    CallAt(c, 0x0045CDB0, 0x005A260D);  // 005A2608 call 0x0045CDB0
    Push(c, c.ebx);  // 005A260D push ebx
    c.edx = c.esp + 0x74u;  // 005A260E lea edx, [esp+0x74]
    Push(c, c.edx);  // 005A2612 push edx
    c.ecx = c.esp + 0x6Cu;  // 005A2613 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 005A2617 push ecx
    c.edx = c.esp + 0x4Cu;  // 005A2618 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 005A261C push edx
    c.ecx = c.esp + 0x48u;  // 005A261D lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005A2621 push ecx
    Push(c, c.eax);  // 005A2622 push eax
    CallAt(c, R32(0x9222FCu), 0x005A2629);  // 005A2623 call [0x009222FC]
    c.esi = c.eax;  // 005A2629 mov esi, eax
    c.esp = c.esp + 0x18u;  // 005A262B add esp, 0x18
    c.ecx = c.esp + 0x38u;  // 005A262E lea ecx, [esp+0x38]
    W32(c.esp + 0x14u, c.esi);  // 005A2632 mov [esp+0x14], esi
    W8(c.esp + 0x26Cu, uint8_t(0x34u));  // 005A2636 mov byte ptr [esp+0x26C], 0x34
    CallAt(c, 0x0011D640, 0x005A2643);  // 005A263E call 0x0011D640
    c.ecx = c.esp + 0x40u;  // 005A2643 lea ecx, [esp+0x40]
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A2647 mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A2653);  // 005A264E call 0x0011D640
    c.edx = c.esp + 0x288u;  // 005A2653 lea edx, [esp+0x288]
    Push(c, c.edx);  // 005A265A push edx
    c.ecx = c.esp + 0x18u;  // 005A265B lea ecx, [esp+0x18]
    CallAt(c, 0x0011B2A0, 0x005A2664);  // 005A265F call 0x0011B2A0
    Push(c, c.ecx);  // 005A2664 push ecx
    c.eax = c.esp;  // 005A2665 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A2667 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005A266B mov [eax], esi
    CallAt(c, 0x0056B680, 0x005A2672);  // 005A266D call 0x0056B680
    W32(c.eax, 0x4u);  // 005A2672 mov dword ptr [eax], 0x04
    c.eax = c.esp;  // 005A2678 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A267A mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005A267E mov [eax], esi
    CallAt(c, 0x0056B3E0, 0x005A2685);  // 005A2680 call 0x0056B3E0
    c.ecx = R32(c.esp + 0x284u);  // 005A2685 mov ecx, [esp+0x284]
    c.esp = c.esp + 0x4u;  // 005A268C add esp, 0x04
    W32(c.eax, c.ecx);  // 005A268F mov [eax], ecx
    Push(c, 0x8076CCu);  // 005A2691 push 0x8076CC
    c.ecx = c.esp + 0x4Cu;  // 005A2696 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x005A269F);  // 005A269A call 0x0011EB50
    c.edx = c.esp + 0x48u;  // 005A269F lea edx, [esp+0x48]
    Push(c, c.edx);  // 005A26A3 push edx
    c.ecx = c.esp + 0x18u;  // 005A26A4 lea ecx, [esp+0x18]
    W8(c.esp + 0x270u, uint8_t(0x36u));  // 005A26A8 mov byte ptr [esp+0x270], 0x36
    CallAt(c, 0x00119EC0, 0x005A26B5);  // 005A26B0 call 0x00119EC0
    c.ecx = c.esp + 0x48u;  // 005A26B5 lea ecx, [esp+0x48]
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A26B9 mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A26C5);  // 005A26C0 call 0x0011D640
    Push(c, 0x186A0u);  // 005A26C5 push 0x186A0
    Push(c, c.esi);  // 005A26CA push esi
    CallAt(c, R32(0x922B94u), 0x005A26D1);  // 005A26CB call [0x00922B94]
    Push(c, c.ebx);  // 005A26D1 push ebx
    Push(c, c.esi);  // 005A26D2 push esi
    CallAt(c, R32(0x92255Cu), 0x005A26D9);  // 005A26D3 call [0x0092255C]
    c.eax = c.esp + 0x290u;  // 005A26D9 lea eax, [esp+0x290]
    Push(c, c.eax);  // 005A26E0 push eax
    Push(c, c.esi);  // 005A26E1 push esi
    CallAt(c, R32(0x92287Cu), 0x005A26E8);  // 005A26E2 call [0x0092287C]
    Push(c, c.ebx);  // 005A26E8 push ebx
    Push(c, c.esi);  // 005A26E9 push esi
    CallAt(c, R32(0x922560u), 0x005A26F0);  // 005A26EA call [0x00922560]
    Push(c, c.esi);  // 005A26F0 push esi
    CallAt(c, R32(0x922568u), 0x005A26F7);  // 005A26F1 call [0x00922568]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x2A8u)));  // 005A26F7 mov al, byte ptr [esp+0x2A8]
    c.esp = c.esp + 0x24u;  // 005A26FE add esp, 0x24
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) {  // 005A2703 jz 0x005A2719
        Push(c, c.ecx);  // 005A2705 push ecx
        c.eax = c.esp;  // 005A2706 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 005A2708 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 005A270C mov [eax], esi
        CallAt(c, 0x0056A930, 0x005A2713);  // 005A270E call 0x0056A930
        c.esp = c.esp + 0x4u;  // 005A2713 add esp, 0x04
        W8(c.eax, uint8_t(0x1u));  // 005A2716 mov byte ptr [eax], 0x01
    }
    Push(c, 0x83AB98u);  // 005A2719 push 0x83AB98
    c.ecx = c.esp + 0x8Cu;  // 005A271E lea ecx, [esp+0x8C]
    CallAt(c, 0x0011EB50, 0x005A272A);  // 005A2725 call 0x0011EB50
    c.edi = c.eax;  // 005A272A mov edi, eax
    c.ecx = c.esp + 0x240u;  // 005A272C lea ecx, [esp+0x240]
    Push(c, c.ecx);  // 005A2733 push ecx
    c.ecx = c.esp + 0x18u;  // 005A2734 lea ecx, [esp+0x18]
    W8(c.esp + 0x270u, uint8_t(0x37u));  // 005A2738 mov byte ptr [esp+0x270], 0x37
    CallAt(c, 0x00119DA0, 0x005A2745);  // 005A2740 call 0x00119DA0
    Push(c, c.ebx);  // 005A2745 push ebx
    Push(c, c.eax);  // 005A2746 push eax
    Push(c, c.edi);  // 005A2747 push edi
    CallAt(c, R32(0x9222F0u), 0x005A274E);  // 005A2748 call [0x009222F0]
    c.edi = c.eax;  // 005A274E mov edi, eax
    c.esp = c.esp + 0xCu;  // 005A2750 add esp, 0x0C
    c.ecx = c.esp + 0x88u;  // 005A2753 lea ecx, [esp+0x88]
    W32(c.esp + 0x18u, c.edi);  // 005A275A mov [esp+0x18], edi
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A275E mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A276A);  // 005A2765 call 0x0011D640
    c.edx = c.esp + 0x258u;  // 005A276A lea edx, [esp+0x258]
    Push(c, c.edx);  // 005A2771 push edx
    c.ecx = c.esp + 0x18u;  // 005A2772 lea ecx, [esp+0x18]
    CallAt(c, 0x00119FF0, 0x005A277B);  // 005A2776 call 0x00119FF0
    Push(c, c.eax);  // 005A277B push eax
    c.ecx = c.esp + 0x1Cu;  // 005A277C lea ecx, [esp+0x1C]
    CallAt(c, 0x00119FC0, 0x005A2785);  // 005A2780 call 0x00119FC0
    c.ecx = R32(0x921E54u);  // 005A2785 mov ecx, [0x00921E54]
    Push(c, 0x26u);  // 005A278B push 0x26
    c.ecx = c.ecx + 0xD28u;  // 005A278D add ecx, 0xD28
    CallAt(c, 0x0045CDB0, 0x005A2798);  // 005A2793 call 0x0045CDB0
    Push(c, c.ebx);  // 005A2798 push ebx
    Push(c, c.eax);  // 005A2799 push eax
    Push(c, c.edi);  // 005A279A push edi
    CallAt(c, R32(0x922548u), 0x005A27A1);  // 005A279B call [0x00922548]
    Push(c, c.esi);  // 005A27A1 push esi
    Push(c, c.edi);  // 005A27A2 push edi
    CallAt(c, R32(0x9224FCu), 0x005A27A9);  // 005A27A3 call [0x009224FC]
    c.ecx = R32(0x921E54u);  // 005A27A9 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x14u;  // 005A27AF add esp, 0x14
    Push(c, 0x1u);  // 005A27B2 push 0x01
    c.ecx = c.ecx + 0xC60u;  // 005A27B4 add ecx, 0xC60
    CallAt(c, 0x0045CF10, 0x005A27BF);  // 005A27BA call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A27BF cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A27C3 push eax
    Push(c, c.edi);  // 005A27C4 push edi
    CallAt(c, R32(0x922B94u), 0x005A27CB);  // 005A27C5 call [0x00922B94]
    c.ecx = R32(0x921E54u);  // 005A27CB mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A27D1 add esp, 0x08
    Push(c, 0x1u);  // 005A27D4 push 0x01
    c.ecx = c.ecx + 0xC60u;  // 005A27D6 add ecx, 0xC60
    CallAt(c, 0x0045CF10, 0x005A27E1);  // 005A27DC call 0x0045CF10
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 005A27E1 cvttss2si eax, [eax]
    Push(c, c.eax);  // 005A27E5 push eax
    Push(c, c.edi);  // 005A27E6 push edi
    CallAt(c, R32(0x922C34u), 0x005A27ED);  // 005A27E7 call [0x00922C34]
    c.esp = c.esp + 0x4u;  // 005A27ED add esp, 0x04
    c.eax = c.esp;  // 005A27F0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A27F2 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A27F6 mov [eax], edi
    CallAt(c, 0x0056B940, 0x005A27FD);  // 005A27F8 call 0x0056B940
    c.ecx = R32(0x921E54u);  // 005A27FD mov ecx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005A2803 add esp, 0x04
    Push(c, 0x1u);  // 005A2806 push 0x01
    c.ecx = c.ecx + 0xC60u;  // 005A2808 add ecx, 0xC60
    c.ebp = c.eax;  // 005A280E mov ebp, eax
    CallAt(c, 0x0045CF10, 0x005A2815);  // 005A2810 call 0x0045CF10
    c.eax = R32(c.eax);  // 005A2815 mov eax, [eax]
    Push(c, c.ecx);  // 005A2817 push ecx
    W32(c.ebp, c.eax);  // 005A2818 mov [ebp], eax
    c.eax = c.esp;  // 005A281B mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A281D mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A2821 mov [eax], edi
    CallAt(c, 0x0056BAF0, 0x005A2828);  // 005A2823 call 0x0056BAF0
    c.esp = c.esp + 0x4u;  // 005A2828 add esp, 0x04
    Push(c, 0x8076D8u);  // 005A282B push 0x8076D8
    c.ecx = c.esp + 0x54u;  // 005A2830 lea ecx, [esp+0x54]
    W32(c.eax, c.ebx);  // 005A2834 mov [eax], ebx
    CallAt(c, 0x0011EB50, 0x005A283B);  // 005A2836 call 0x0011EB50
    W8(c.esp + 0x26Cu, uint8_t(0x38u));  // 005A283B mov byte ptr [esp+0x26C], 0x38
    c.ecx = c.esp + 0x50u;  // 005A2843 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 005A2847 push ecx
    c.ecx = c.esp + 0x1Cu;  // 005A2848 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119EC0, 0x005A2851);  // 005A284C call 0x00119EC0
    c.ecx = c.esp + 0x50u;  // 005A2851 lea ecx, [esp+0x50]
    W8(c.esp + 0x26Cu, uint8_t((c.ebx & 0xFF)));  // 005A2855 mov byte ptr [esp+0x26C], bl
    CallAt(c, 0x0011D640, 0x005A2861);  // 005A285C call 0x0011D640
    Push(c, c.ecx);  // 005A2861 push ecx
    c.eax = c.esp;  // 005A2862 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A2864 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A2868 mov [eax], edi
    CallAt(c, 0x0056B680, 0x005A286F);  // 005A286A call 0x0056B680
    W32(c.eax, 0x4u);  // 005A286F mov dword ptr [eax], 0x04
loc_005A2875:
    c.eax = c.esp;  // 005A2875 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A2877 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A287B mov [eax], edi
    CallAt(c, 0x0056ABD0, 0x005A2882);  // 005A287D call 0x0056ABD0
    W32(c.eax, c.esi);  // 005A2882 mov [eax], esi
    c.eax = c.esp;  // 005A2884 mov eax, esp
    W32(c.eax, c.esi);  // 005A2886 mov [eax], esi
    W32(c.esp + 0x14u, c.esp);  // 005A2888 mov [esp+0x14], esp
    CallAt(c, 0x0056B2B0, 0x005A2891);  // 005A288C call 0x0056B2B0
    W32(c.esp + 0x14u, c.esp);  // 005A2891 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005A2895 mov [eax], edi
    c.eax = c.esp;  // 005A2897 mov eax, esp
    Push(c, 0x59D0E0u);  // 005A2899 push 0x59D0E0
    Push(c, c.ebx);  // 005A289E push ebx
    Push(c, c.ebx);  // 005A289F push ebx
    Push(c, c.ebx);  // 005A28A0 push ebx
    Push(c, c.ebx);  // 005A28A1 push ebx
    W32(c.eax, c.edi);  // 005A28A2 mov [eax], edi
    CallAt(c, 0x0011A910, 0x005A28A9);  // 005A28A4 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 005A28A9 add esp, 0x14
    c.eax = c.esp;  // 005A28AC mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A28AE mov [esp+0x14], esp
    Push(c, 0x57C1F0u);  // 005A28B2 push 0x57C1F0
    Push(c, c.ebx);  // 005A28B7 push ebx
    Push(c, c.ebx);  // 005A28B8 push ebx
    Push(c, c.ebx);  // 005A28B9 push ebx
    Push(c, c.ebx);  // 005A28BA push ebx
    W32(c.eax, c.esi);  // 005A28BB mov [eax], esi
    CallAt(c, 0x0011A910, 0x005A28C2);  // 005A28BD call 0x0011A910
    c.esp = c.esp + 0x14u;  // 005A28C2 add esp, 0x14
    c.eax = c.esp;  // 005A28C5 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A28C7 mov [esp+0x14], esp
    Push(c, 0x572F90u);  // 005A28CB push 0x572F90
    Push(c, c.ebx);  // 005A28D0 push ebx
    Push(c, c.ebx);  // 005A28D1 push ebx
    Push(c, c.ebx);  // 005A28D2 push ebx
    Push(c, c.ebx);  // 005A28D3 push ebx
    W32(c.eax, c.esi);  // 005A28D4 mov [eax], esi
    CallAt(c, 0x0011A910, 0x005A28DB);  // 005A28D6 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 005A28DB add esp, 0x14
    c.eax = c.esp;  // 005A28DE mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A28E0 mov [esp+0x14], esp
    Push(c, 0x59CDD0u);  // 005A28E4 push 0x59CDD0
    Push(c, c.ebx);  // 005A28E9 push ebx
    Push(c, c.ebx);  // 005A28EA push ebx
    Push(c, c.ebx);  // 005A28EB push ebx
    Push(c, c.ebx);  // 005A28EC push ebx
    W32(c.eax, c.esi);  // 005A28ED mov [eax], esi
    CallAt(c, 0x0011A910, 0x005A28F4);  // 005A28EF call 0x0011A910
    c.esp = c.esp + 0x14u;  // 005A28F4 add esp, 0x14
    c.eax = c.esp;  // 005A28F7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005A28F9 mov [esp+0x14], esp
    Push(c, 0x56A300u);  // 005A28FD push 0x56A300
loc_005A2902:
    Push(c, c.ebx);  // 005A2902 push ebx
    Push(c, c.ebx);  // 005A2903 push ebx
    Push(c, c.ebx);  // 005A2904 push ebx
    Push(c, c.ebx);  // 005A2905 push ebx
    W32(c.eax, c.esi);  // 005A2906 mov [eax], esi
    CallAt(c, 0x0011A910, 0x005A290D);  // 005A2908 call 0x0011A910
    Push(c, c.esi);  // 005A290D push esi
    CallAt(c, R32(0x922880u), 0x005A2914);  // 005A290E call [0x00922880]
    c.esp = c.esp + 0x1Cu;  // 005A2914 add esp, 0x1C
loc_005A2917:
    c.edx = R32(c.esp + 0x14u);  // 005A2917 mov edx, [esp+0x14]
    c.esi = R32(c.esp + 0x274u);  // 005A291B mov esi, [esp+0x274]
    c.ecx = c.esp + 0x288u;  // 005A2922 lea ecx, [esp+0x288]
    W32(c.esi, c.edx);  // 005A2929 mov [esi], edx
    W32(c.esp + 0x26Cu, 0xFFFFFFFFu);  // 005A292B mov dword ptr [esp+0x26C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A293B);  // 005A2936 call 0x0011D640
    c.ecx = R32(c.esp + 0x264u);  // 005A293B mov ecx, [esp+0x264]
    c.edi = Pop(c);  // 005A2942 pop edi
    c.eax = c.esi;  // 005A2943 mov eax, esi
    c.esi = Pop(c);  // 005A2945 pop esi
    c.ebp = Pop(c);  // 005A2946 pop ebp
    W32(c.fs_base, c.ecx);  // 005A2947 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005A294E pop ebx
    c.esp = c.esp + 0x260u;  // 005A294F add esp, 0x260
    return Ret(c);  // 005A2955 ret
}

// BroLvl_libeator_BomberCrewNames (005A8359): calls DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetVector, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetVector, DynArray_Resize, the script interface's GScr_ActorTryTeleport, DynArray_Resize, the script interface's GScr_LinkTo, the script interface's GScr_GetTagAngles ("tag_dorsalGunner", "tag_dorsalGunner"), the script interface's GScr_GetTagOrigin, DynArray_Resize, the script interface's GScr_ActorTryTeleport, DynArray_Resize ("tag_dorsalGunner"), the script interface's GScr_LinkToTagWithOffset, DynArray_Resize, ScrField_deathanim, DynArray_Resize, ScrField_deathanim, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize (3 times), ScrIface_Jump9E8 ("elliot"), ScriptKeyTable_GetString, DynArray_Resize (3 times), ScrIface_Jump9E8 ("Dunne"), ScriptKeyTable_GetString, DynArray_Resize (3 times), ScrIface_Jump9E8 ("Roberts"), ScriptKeyTable_GetString, DynArray_Resize (3 times), ScrIface_Jump9E8 ("Johnson"), ScriptKeyTable_GetString, DynArray_Resize (3 times), ScrIface_Jump9E8 ("Van"), ScriptKeyTable_GetString, DynArray_Resize (3 times), ScrIface_Jump9E8 ("Squadron Commander"), ScriptKeyTable_GetString, DynArray_Resize (3 times), ScrIface_Jump9E8 ("'B' Flight Bomber #2"), ScriptKeyTable_GetString, DynArray_Resize (3 times), ScrIface_Jump9E8 ("'B' Flight Bomber #3"), ScriptKeyTable_GetString, DynArray_Resize (3 times), ScrIface_Jump9E8 ("Schreibner"), ScriptKeyTable_GetString, the script interface's ScrEnt_GetOrigin, ScrField_h226a4d8b_LIBEATOR_56B5D0, the script interface's Scr_QueueNotify, the script interface's GameApi_SetFloatPair964B84, the script interface's GScr_SetHudMode, the script interface's GScr_SetFogDistances, the script interface's GScr_SetFogColor, the script interface's GScr_SetCvar ("r_zfar"), the script interface's GScr_SetCvar ("g_speed"), the script interface's GScr_SetCvarInt ("bg_viewheight_standing"), the script interface's GScr_GetEntArray ("bombbay_wind"), the script interface's GScr_LinkTo (notify hashes 0x226A09BF, 0x226A4D8B, 0x27469FBC, 0x3F000000, 0x49127C00, 0x49100B00, 0x3F800000, 0xFFFFFFFF); in an SEH frame, its script strings released
void BroLvl_libeator_BomberCrewNames(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 005A8359 lea esp, [esp]
loc_005A8360:
    c.ebp = R32(0x921E54u);  // 005A8360 mov ebp, [0x00921E54]
    c.ecx = R32(c.ebp + 0xD04u);  // 005A8366 mov ecx, [ebp+0xD04]
    c.ebp = c.ebp + 0xCFCu;  // 005A836C add ebp, 0xCFC
    c.eax = c.esi - 0x1u;  // 005A8372 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 005A8377 jb 0x005A8385
        c.ecx = c.esi + 0x3u;  // 005A8379 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 005A837C push ecx
        Push(c, c.esi);  // 005A837D push esi
        c.ecx = c.ebp;  // 005A837E mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005A8385);  // 005A8380 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 005A8385 mov eax, [ebp]
    c.edx = R32(c.eax + c.edi * 1);  // 005A8388 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 005A838B add eax, edi
    Push(c, c.edx);  // 005A838D push edx
    CallAt(c, 0x0011DB20, 0x005A8393);  // 005A838E call 0x0011DB20
    c.ebp = c.eax;  // 005A8393 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 005A8395 add esp, 0x04
    if (c.ebp == 0) {  // 005A839A jnz 0x005A83A1
        c.ebp = 0x922E94u;  // 005A839C mov ebp, 0x922E94
    }
    Push(c, 0x226A09BFu);  // 005A83A1 push 0x226A09BF
    c.ecx = c.ebp;  // 005A83A6 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x005A83AD);  // 005A83A8 call 0x0011DB70
    if (c.eax == 0) {  // 005A83AF jnz 0x005A83E8
        LoadSS(c, 0, R32(0x922EB8u));  // 005A83B1 movss xmm0, dword ptr [0x00922EB8]
        c.eax = c.esp + 0x42Cu;  // 005A83B9 lea eax, [esp+0x42C]
        Push(c, c.eax);  // 005A83C0 push eax
        Push(c, 0x226A09BFu);  // 005A83C1 push 0x226A09BF
        c.ecx = c.ebp;  // 005A83C6 mov ecx, ebp
        W32(c.esp + 0x434u, c.xmm[0].u[0]);  // 005A83C8 movss [esp+0x434], xmm0
        W32(c.esp + 0x438u, c.xmm[0].u[0]);  // 005A83D1 movss [esp+0x438], xmm0
        W32(c.esp + 0x43Cu, c.xmm[0].u[0]);  // 005A83DA movss [esp+0x43C], xmm0
        CallAt(c, 0x005B41B0, 0x005A83E8);  // 005A83E3 call 0x005B41B0
    }
    c.ecx = R32(c.eax);  // 005A83E8 mov ecx, [eax]
    c.ebp = R32(0x921E54u);  // 005A83EA mov ebp, [0x00921E54]
    c.ebp = c.ebp + 0xCFCu;  // 005A83F0 add ebp, 0xCFC
    W32(c.esp + 0x14u, c.ecx);  // 005A83F6 mov [esp+0x14], ecx
    c.eax = R32(c.ebp + 0x8u);  // 005A83FA mov eax, [ebp+0x08]
    c.edx = c.esi - 0x1u;  // 005A83FD lea edx, [esi-0x01]
    if (c.edx >= c.eax) {  // 005A8402 jb 0x005A8410
        c.eax = c.esi + 0x3u;  // 005A8404 lea eax, [esi+0x03]
        Push(c, c.eax);  // 005A8407 push eax
        Push(c, c.esi);  // 005A8408 push esi
        c.ecx = c.ebp;  // 005A8409 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005A8410);  // 005A840B call 0x00015A90
    }
    c.ebp = R32(c.ebp);  // 005A8410 mov ebp, [ebp]
    c.ecx = R32(c.ebp + c.edi * 1);  // 005A8413 mov ecx, [ebp+edi*1]
    c.ebp = c.ebp + c.edi;  // 005A8417 add ebp, edi
    Push(c, c.ecx);  // 005A8419 push ecx
    CallAt(c, 0x0011DB20, 0x005A841F);  // 005A841A call 0x0011DB20
    c.ebp = c.eax;  // 005A841F mov ebp, eax
    c.esp = c.esp + 0x4u;  // 005A8421 add esp, 0x04
    if (c.ebp == 0) {  // 005A8426 jnz 0x005A842D
        c.ebp = 0x922E94u;  // 005A8428 mov ebp, 0x922E94
    }
    Push(c, 0x226A4D8Bu);  // 005A842D push 0x226A4D8B
    c.ecx = c.ebp;  // 005A8432 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x005A8439);  // 005A8434 call 0x0011DB70
    if (c.eax == 0) {  // 005A843B jnz 0x005A8474
        LoadSS(c, 0, R32(0x922EB8u));  // 005A843D movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp + 0x444u;  // 005A8445 lea edx, [esp+0x444]
        Push(c, c.edx);  // 005A844C push edx
        Push(c, 0x226A4D8Bu);  // 005A844D push 0x226A4D8B
        c.ecx = c.ebp;  // 005A8452 mov ecx, ebp
        W32(c.esp + 0x44Cu, c.xmm[0].u[0]);  // 005A8454 movss [esp+0x44C], xmm0
        W32(c.esp + 0x450u, c.xmm[0].u[0]);  // 005A845D movss [esp+0x450], xmm0
        W32(c.esp + 0x454u, c.xmm[0].u[0]);  // 005A8466 movss [esp+0x454], xmm0
        CallAt(c, 0x005B41B0, 0x005A8474);  // 005A846F call 0x005B41B0
    }
    c.ebp = R32(0x921E54u);  // 005A8474 mov ebp, [0x00921E54]
    c.ebx = R32(c.eax);  // 005A847A mov ebx, [eax]
    c.ecx = R32(c.ebp + 0xD04u);  // 005A847C mov ecx, [ebp+0xD04]
    c.ebp = c.ebp + 0xCFCu;  // 005A8482 add ebp, 0xCFC
    c.eax = c.esi - 0x1u;  // 005A8488 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 005A848D jnb 0x005A8496
        c.eax = R32(c.ebp);  // 005A848F mov eax, [ebp]
        c.eax = c.eax + c.edi;  // 005A8492 add eax, edi
        goto loc_005A84A9;  // 005A8494 jmp 0x005A84A9
    }
    c.ecx = c.esi + 0x3u;  // 005A8496 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005A8499 push ecx
    Push(c, c.esi);  // 005A849A push esi
    c.ecx = c.ebp;  // 005A849B mov ecx, ebp
    CallAt(c, 0x00015A90, 0x005A84A2);  // 005A849D call 0x00015A90
    c.eax = R32(c.ebp);  // 005A84A2 mov eax, [ebp]
    c.ecx = c.edi;  // 005A84A5 mov ecx, edi
    c.eax = c.eax + c.ecx;  // 005A84A7 add eax, ecx
loc_005A84A9:
    c.edx = R32(c.esp + 0x14u);  // 005A84A9 mov edx, [esp+0x14]
    c.eax = R32(c.eax);  // 005A84AD mov eax, [eax]
    Push(c, 0x1u);  // 005A84AF push 0x01
    Push(c, c.edx);  // 005A84B1 push edx
    Push(c, c.ebx);  // 005A84B2 push ebx
    Push(c, c.eax);  // 005A84B3 push eax
    CallAt(c, R32(0x9226F8u), 0x005A84BA);  // 005A84B4 call [0x009226F8]
    c.esp = c.esp + 0x10u;  // 005A84BA add esp, 0x10
    c.edi = c.edi + 0x4u;  // 005A84BD add edi, 0x04
    c.esi = c.esi + 1u;  // 005A84C0 inc esi
    c.ecx = 0u;  // 005A84C1 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 005A84C3 lea eax, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x6u)) ? 1u : 0u);  // 005A84C9 setl cl
    c.eax = c.ecx;  // 005A84CC mov eax, ecx
    if (c.eax != 0) goto loc_005A8360;  // 005A84D0 jnz 0x005A8360
    c.esi = 0u;  // 005A84D6 xor esi, esi
    goto loc_005A84E0;  // 005A84D8 jmp 0x005A84E0
loc_005A84E0:
    c.edi = R32(0x921E54u);  // 005A84E0 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xD04u);  // 005A84E6 mov eax, [edi+0xD04]
    c.edi = c.edi + 0xCFCu;  // 005A84EC add edi, 0xCFC
    ua = c.esi; ub = c.eax;
    c.ecx = c.esi * 4;  // 005A84F4 lea ecx, [esi*4]
    c.ebx = c.ecx;  // 005A84FB mov ebx, ecx
    if (ua < ub) {  // 005A84FD jnb 0x005A8505
        c.eax = R32(c.edi);  // 005A84FF mov eax, [edi]
        c.eax = c.eax + c.ecx;  // 005A8501 add eax, ecx
        goto loc_005A8518;  // 005A8503 jmp 0x005A8518
    }
    c.eax = c.esi + 0x1u;  // 005A8505 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 005A8508 lea edx, [eax+0x03]
    Push(c, c.edx);  // 005A850B push edx
    Push(c, c.eax);  // 005A850C push eax
    c.ecx = c.edi;  // 005A850D mov ecx, edi
    CallAt(c, 0x00015A90, 0x005A8514);  // 005A850F call 0x00015A90
    c.eax = R32(c.edi);  // 005A8514 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 005A8516 add eax, ebx
loc_005A8518:
    c.ecx = R32(0x921E54u);  // 005A8518 mov ecx, [0x00921E54]
    c.ecx = R32(c.ecx + 0xA20u);  // 005A851E mov ecx, [ecx+0xA20]
    c.eax = R32(c.eax);  // 005A8524 mov eax, [eax]
    Push(c, c.ecx);  // 005A8526 push ecx
    Push(c, c.eax);  // 005A8527 push eax
    CallAt(c, R32(0x9224FCu), 0x005A852E);  // 005A8528 call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 005A852E add esp, 0x08
    c.esi = c.esi + 1u;  // 005A8531 inc esi
    c.eax = 0u;  // 005A8532 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x6u)) ? 1u : 0u);  // 005A8537 setl al
    if (c.eax != 0) goto loc_005A84E0;  // 005A853C jnz 0x005A84E0
    Push(c, 0x8077A8u);  // 005A853E push 0x8077A8
    c.ecx = c.esp + 0x104u;  // 005A8543 lea ecx, [esp+0x104]
    CallAt(c, 0x0011EB50, 0x005A854F);  // 005A854A call 0x0011EB50
    Push(c, 0x8077A8u);  // 005A854F push 0x8077A8
    c.ecx = c.esp + 0xFCu;  // 005A8554 lea ecx, [esp+0xFC]
    W32(c.esp + 0x55Cu, 0x7Cu);  // 005A855B mov dword ptr [esp+0x55C], 0x7C
    CallAt(c, 0x0011EB50, 0x005A856B);  // 005A8566 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 005A856B movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(0x921E54u);  // 005A8573 mov edx, [0x00921E54]
    W8(c.esp + 0x558u, uint8_t(0x7Du));  // 005A8579 mov byte ptr [esp+0x558], 0x7D
    W32(c.esp + 0x2B8u, c.xmm[0].u[0]);  // 005A8581 movss [esp+0x2B8], xmm0
    W32(c.esp + 0x2BCu, c.xmm[0].u[0]);  // 005A858A movss [esp+0x2BC], xmm0
    W32(c.esp + 0x2C0u, c.xmm[0].u[0]);  // 005A8593 movss [esp+0x2C0], xmm0
    c.eax = R32(c.edx + 0x8ACu);  // 005A859C mov eax, [edx+0x8AC]
    c.ecx = c.esp + 0x100u;  // 005A85A2 lea ecx, [esp+0x100]
    Push(c, c.ecx);  // 005A85A9 push ecx
    c.edx = c.esp + 0x2BCu;  // 005A85AA lea edx, [esp+0x2BC]
    Push(c, c.edx);  // 005A85B1 push edx
    Push(c, c.eax);  // 005A85B2 push eax
    CallAt(c, R32(0x922620u), 0x005A85B9);  // 005A85B3 call [0x00922620]
    c.ecx = R32(c.esp + 0x2C8u);  // 005A85B9 mov ecx, [esp+0x2C8]
    c.eax = R32(c.esp + 0x2C4u);  // 005A85C0 mov eax, [esp+0x2C4]
    c.edx = R32(c.esp + 0x2CCu);  // 005A85C7 mov edx, [esp+0x2CC]
    LoadSS(c, 0, R32(0x922EB8u));  // 005A85CE movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x46Cu, c.ecx);  // 005A85D6 mov [esp+0x46C], ecx
    W32(c.esp + 0x468u, c.eax);  // 005A85DD mov [esp+0x468], eax
    c.eax = R32(0x921E54u);  // 005A85E4 mov eax, [0x00921E54]
    W32(c.esp + 0x470u, c.edx);  // 005A85E9 mov [esp+0x470], edx
    c.ecx = c.esp + 0x104u;  // 005A85F0 lea ecx, [esp+0x104]
    Push(c, c.ecx);  // 005A85F7 push ecx
    c.edx = c.esp + 0x28Cu;  // 005A85F8 lea edx, [esp+0x28C]
    W32(c.esp + 0x28Cu, c.xmm[0].u[0]);  // 005A85FF movss [esp+0x28C], xmm0
    W32(c.esp + 0x290u, c.xmm[0].u[0]);  // 005A8608 movss [esp+0x290], xmm0
    W32(c.esp + 0x294u, c.xmm[0].u[0]);  // 005A8611 movss [esp+0x294], xmm0
    c.eax = R32(c.eax + 0x8ACu);  // 005A861A mov eax, [eax+0x8AC]
    Push(c, c.edx);  // 005A8620 push edx
    Push(c, c.eax);  // 005A8621 push eax
    CallAt(c, R32(0x92261Cu), 0x005A8628);  // 005A8622 call [0x0092261C]
    c.eax = R32(c.esp + 0x294u);  // 005A8628 mov eax, [esp+0x294]
    c.esi = R32(0x921E54u);  // 005A862F mov esi, [0x00921E54]
    c.ecx = R32(c.esp + 0x298u);  // 005A8635 mov ecx, [esp+0x298]
    c.edx = R32(c.esp + 0x29Cu);  // 005A863C mov edx, [esp+0x29C]
    c.esi = c.esi + 0xCFCu;  // 005A8643 add esi, 0xCFC
    W32(c.esp + 0x48Cu, c.eax);  // 005A8649 mov [esp+0x48C], eax
    W32(c.esp + 0x490u, c.ecx);  // 005A8650 mov [esp+0x490], ecx
    W32(c.esp + 0x494u, c.edx);  // 005A8657 mov [esp+0x494], edx
    c.eax = R32(c.esi + 0x8u);  // 005A865E mov eax, [esi+0x08]
    c.ebp = 0x4u;  // 005A8661 mov ebp, 0x04
    c.esp = c.esp + 0x18u;  // 005A8666 add esp, 0x18
    ua = c.eax; ub = c.ebp;
    c.ebx = 0x5u;  // 005A866B mov ebx, 0x05
    if (ua <= ub) {  // 005A8670 jnbe 0x005A867C
        Push(c, 0x8u);  // 005A8672 push 0x08
        Push(c, c.ebx);  // 005A8674 push ebx
        c.ecx = c.esi;  // 005A8675 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A867C);  // 005A8677 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A867C mov eax, [esi]
    Push(c, 0x1u);  // 005A867E push 0x01
    c.ecx = c.esp + 0x460u;  // 005A8680 lea ecx, [esp+0x460]
    Push(c, c.ecx);  // 005A8687 push ecx
    c.eax = c.eax + 0x10u;  // 005A8688 add eax, 0x10
    c.eax = R32(c.eax);  // 005A868B mov eax, [eax]
    c.edx = c.esp + 0x47Cu;  // 005A868D lea edx, [esp+0x47C]
    Push(c, c.edx);  // 005A8694 push edx
    Push(c, c.eax);  // 005A8695 push eax
    CallAt(c, R32(0x9226F8u), 0x005A869C);  // 005A8696 call [0x009226F8]
    c.esp = c.esp + 0x10u;  // 005A869C add esp, 0x10
    c.ecx = c.esp + 0xF8u;  // 005A869F lea ecx, [esp+0xF8]
    W8(c.esp + 0x558u, uint8_t(0x7Cu));  // 005A86A6 mov byte ptr [esp+0x558], 0x7C
    CallAt(c, 0x0011D640, 0x005A86B3);  // 005A86AE call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 005A86B3 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x100u;  // 005A86B6 lea ecx, [esp+0x100]
    W32(c.esp + 0x558u, c.edi);  // 005A86BD mov [esp+0x558], edi
    CallAt(c, 0x0011D640, 0x005A86C9);  // 005A86C4 call 0x0011D640
    Push(c, 0x8077A8u);  // 005A86C9 push 0x8077A8
    c.ecx = c.esp + 0x10Cu;  // 005A86CE lea ecx, [esp+0x10C]
    CallAt(c, 0x0011EB50, 0x005A86DA);  // 005A86D5 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005A86DA xorps xmm0, xmm0
    c.esi = R32(0x921E54u);  // 005A86DD mov esi, [0x00921E54]
    c.esi = c.esi + 0xCFCu;  // 005A86E3 add esi, 0xCFC
    W32(c.esp + 0x558u, 0x7Eu);  // 005A86E9 mov dword ptr [esp+0x558], 0x7E
    W32(c.esp + 0x48Cu, c.xmm[0].u[0]);  // 005A86F4 movss [esp+0x48C], xmm0
    W32(c.esp + 0x490u, c.xmm[0].u[0]);  // 005A86FD movss [esp+0x490], xmm0
    W32(c.esp + 0x494u, c.xmm[0].u[0]);  // 005A8706 movss [esp+0x494], xmm0
    W32(c.esp + 0x3FCu, c.xmm[0].u[0]);  // 005A870F movss [esp+0x3FC], xmm0
    W32(c.esp + 0x400u, c.xmm[0].u[0]);  // 005A8718 movss [esp+0x400], xmm0
    W32(c.esp + 0x404u, c.xmm[0].u[0]);  // 005A8721 movss [esp+0x404], xmm0
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 005A872D jnbe 0x005A8739
        Push(c, 0x8u);  // 005A872F push 0x08
        Push(c, c.ebx);  // 005A8731 push ebx
        c.ecx = c.esi;  // 005A8732 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8739);  // 005A8734 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8739 mov eax, [esi]
    c.ecx = R32(0x921E54u);  // 005A873B mov ecx, [0x00921E54]
    c.ecx = R32(c.ecx + 0x8ACu);  // 005A8741 mov ecx, [ecx+0x8AC]
    Push(c, 0x1u);  // 005A8747 push 0x01
    c.edx = c.esp + 0x490u;  // 005A8749 lea edx, [esp+0x490]
    Push(c, c.edx);  // 005A8750 push edx
    c.edx = c.esp + 0x404u;  // 005A8751 lea edx, [esp+0x404]
    Push(c, c.edx);  // 005A8758 push edx
    c.edx = c.esp + 0x114u;  // 005A8759 lea edx, [esp+0x114]
    Push(c, c.edx);  // 005A8760 push edx
    c.eax = c.eax + 0x10u;  // 005A8761 add eax, 0x10
    c.eax = R32(c.eax);  // 005A8764 mov eax, [eax]
    Push(c, c.ecx);  // 005A8766 push ecx
    Push(c, c.eax);  // 005A8767 push eax
    CallAt(c, R32(0x9224F4u), 0x005A876E);  // 005A8768 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005A876E add esp, 0x18
    c.ecx = c.esp + 0x108u;  // 005A8771 lea ecx, [esp+0x108]
    W32(c.esp + 0x558u, c.edi);  // 005A8778 mov [esp+0x558], edi
    CallAt(c, 0x0011D640, 0x005A8784);  // 005A877F call 0x0011D640
    c.esi = R32(0x921E54u);  // 005A8784 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A878A mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8790 add esi, 0xCFC
    c.edi = 0x2u;  // 005A8796 mov edi, 0x02
    if (c.eax <= c.edi) {  // 005A879D jnbe 0x005A87AA
        Push(c, 0x6u);  // 005A879F push 0x06
        Push(c, 0x3u);  // 005A87A1 push 0x03
        c.ecx = c.esi;  // 005A87A3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A87AA);  // 005A87A5 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A87AA mov esi, [esi]
    Push(c, c.ecx);  // 005A87AC push ecx
    c.esi = c.esi + 0x8u;  // 005A87AD add esi, 0x08
    W32(c.esp + 0x14u, c.esp);  // 005A87B0 mov [esp+0x14], esp
    c.ecx = R32(c.esi);  // 005A87B4 mov ecx, [esi]
    c.eax = c.esp;  // 005A87B6 mov eax, esp
    W32(c.eax, c.ecx);  // 005A87B8 mov [eax], ecx
    CallAt(c, 0x001A3ED0, 0x005A87BF);  // 005A87BA call 0x001A3ED0
    c.edx = R32(0x8C9188u);  // 005A87BF mov edx, [0x008C9188]
    W32(c.eax, c.edx);  // 005A87C5 mov [eax], edx
    c.esi = R32(0x921E54u);  // 005A87C7 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A87CD mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A87D3 add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 005A87D9 add esp, 0x04
    if (c.eax <= c.ebx) {  // 005A87DE jnbe 0x005A87EB
        Push(c, 0x9u);  // 005A87E0 push 0x09
        Push(c, 0x6u);  // 005A87E2 push 0x06
        c.ecx = c.esi;  // 005A87E4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A87EB);  // 005A87E6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A87EB mov eax, [esi]
    Push(c, c.ecx);  // 005A87ED push ecx
    c.eax = c.eax + 0x14u;  // 005A87EE add eax, 0x14
    W32(c.esp + 0x14u, c.esp);  // 005A87F1 mov [esp+0x14], esp
    c.eax = R32(c.eax);  // 005A87F5 mov eax, [eax]
    c.ecx = c.esp;  // 005A87F7 mov ecx, esp
    W32(c.ecx, c.eax);  // 005A87F9 mov [ecx], eax
    CallAt(c, 0x001A3ED0, 0x005A8800);  // 005A87FB call 0x001A3ED0
    c.ecx = R32(0x8C9194u);  // 005A8800 mov ecx, [0x008C9194]
    W32(c.eax, c.ecx);  // 005A8806 mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005A8808 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A880E mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8814 add esi, 0xCFC
    c.esp = c.esp + 0x4u;  // 005A881A add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 005A881F jnbe 0x005A882B
        Push(c, c.ebp);  // 005A8821 push ebp
        Push(c, 0x1u);  // 005A8822 push 0x01
        c.ecx = c.esi;  // 005A8824 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A882B);  // 005A8826 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A882B mov esi, [esi]
    c.edx = R32(c.esi);  // 005A882D mov edx, [esi]
    Push(c, 0xCu);  // 005A882F push 0x0C
    W32(c.esp + 0x114u, c.edx);  // 005A8831 mov [esp+0x114], edx
    CallAt(c, R32(0x922928u), 0x005A883E);  // 005A8838 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A883E add esp, 0x04
    if (c.eax != 0) {  // 005A8843 jz 0x005A8864
        W32(c.eax, 0x7F48D4u);  // 005A8845 mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A884B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5673C0u);  // 005A8851 mov dword ptr [eax+0x04], 0x5673C0
        c.ecx = R32(c.esp + 0x110u);  // 005A8858 mov ecx, [esp+0x110]
        W32(c.eax + 0x8u, c.ecx);  // 005A885F mov [eax+0x08], ecx
        goto loc_005A8866;  // 005A8862 jmp 0x005A8866
    }
    c.eax = 0u;  // 005A8864 xor eax, eax
loc_005A8866:
    c.edx = R32(c.esp + 0x110u);  // 005A8866 mov edx, [esp+0x110]
    Push(c, 0x0u);  // 005A886D push 0x00
    Push(c, c.eax);  // 005A886F push eax
    Push(c, c.edx);  // 005A8870 push edx
    Push(c, 0x0u);  // 005A8871 push 0x00
    Push(c, 0x0u);  // 005A8873 push 0x00
    Push(c, 0x0u);  // 005A8875 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A887D);  // 005A8877 call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A887D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8883 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8889 add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A888F add esp, 0x18
    if (c.eax <= 0x1u) {  // 005A8895 jnbe 0x005A88A0
        Push(c, c.ebx);  // 005A8897 push ebx
        Push(c, c.edi);  // 005A8898 push edi
        c.ecx = c.esi;  // 005A8899 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A88A0);  // 005A889B call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A88A0 mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 005A88A2 add eax, ebp
    c.eax = R32(c.eax);  // 005A88A4 mov eax, [eax]
    Push(c, 0xCu);  // 005A88A6 push 0x0C
    W32(c.esp + 0x11Cu, c.eax);  // 005A88A8 mov [esp+0x11C], eax
    CallAt(c, R32(0x922928u), 0x005A88B5);  // 005A88AF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A88B5 add esp, 0x04
    if (c.eax != 0) {  // 005A88BA jz 0x005A88DB
        W32(c.eax, 0x7F48D4u);  // 005A88BC mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A88C2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56A370u);  // 005A88C8 mov dword ptr [eax+0x04], 0x56A370
        c.ecx = R32(c.esp + 0x118u);  // 005A88CF mov ecx, [esp+0x118]
        W32(c.eax + 0x8u, c.ecx);  // 005A88D6 mov [eax+0x08], ecx
        goto loc_005A88DD;  // 005A88D9 jmp 0x005A88DD
    }
    c.eax = 0u;  // 005A88DB xor eax, eax
loc_005A88DD:
    c.edx = R32(c.esp + 0x118u);  // 005A88DD mov edx, [esp+0x118]
    Push(c, 0x0u);  // 005A88E4 push 0x00
    Push(c, c.eax);  // 005A88E6 push eax
    Push(c, c.edx);  // 005A88E7 push edx
    Push(c, 0x0u);  // 005A88E8 push 0x00
    Push(c, 0x0u);  // 005A88EA push 0x00
    Push(c, 0x0u);  // 005A88EC push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A88F4);  // 005A88EE call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A88F4 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A88FA mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8900 add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A8906 add esp, 0x18
    if (c.eax <= c.edi) {  // 005A890B jnbe 0x005A8918
        Push(c, 0x6u);  // 005A890D push 0x06
        Push(c, 0x3u);  // 005A890F push 0x03
        c.ecx = c.esi;  // 005A8911 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8918);  // 005A8913 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8918 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 005A891A add eax, 0x08
    c.eax = R32(c.eax);  // 005A891D mov eax, [eax]
    Push(c, 0xCu);  // 005A891F push 0x0C
    W32(c.esp + 0x124u, c.eax);  // 005A8921 mov [esp+0x124], eax
    CallAt(c, R32(0x922928u), 0x005A892E);  // 005A8928 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A892E add esp, 0x04
    if (c.eax != 0) {  // 005A8933 jz 0x005A8954
        W32(c.eax, 0x7F48D4u);  // 005A8935 mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A893B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57E9D0u);  // 005A8941 mov dword ptr [eax+0x04], 0x57E9D0
        c.ecx = R32(c.esp + 0x120u);  // 005A8948 mov ecx, [esp+0x120]
        W32(c.eax + 0x8u, c.ecx);  // 005A894F mov [eax+0x08], ecx
        goto loc_005A8956;  // 005A8952 jmp 0x005A8956
    }
    c.eax = 0u;  // 005A8954 xor eax, eax
loc_005A8956:
    c.edx = R32(c.esp + 0x120u);  // 005A8956 mov edx, [esp+0x120]
    Push(c, 0x0u);  // 005A895D push 0x00
    Push(c, c.eax);  // 005A895F push eax
    Push(c, c.edx);  // 005A8960 push edx
    Push(c, 0x0u);  // 005A8961 push 0x00
    Push(c, 0x0u);  // 005A8963 push 0x00
    Push(c, 0x0u);  // 005A8965 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A896D);  // 005A8967 call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A896D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8973 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8979 add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A897F add esp, 0x18
    if (c.eax <= 0x3u) {  // 005A8985 jnbe 0x005A8991
        Push(c, 0x7u);  // 005A8987 push 0x07
        Push(c, c.ebp);  // 005A8989 push ebp
        c.ecx = c.esi;  // 005A898A mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8991);  // 005A898C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8991 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 005A8993 add eax, 0x0C
    c.eax = R32(c.eax);  // 005A8996 mov eax, [eax]
    Push(c, 0xCu);  // 005A8998 push 0x0C
    W32(c.esp + 0x12Cu, c.eax);  // 005A899A mov [esp+0x12C], eax
    CallAt(c, R32(0x922928u), 0x005A89A7);  // 005A89A1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A89A7 add esp, 0x04
    if (c.eax != 0) {  // 005A89AC jz 0x005A89CD
        W32(c.eax, 0x7F48D4u);  // 005A89AE mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A89B4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56A470u);  // 005A89BA mov dword ptr [eax+0x04], 0x56A470
        c.ecx = R32(c.esp + 0x128u);  // 005A89C1 mov ecx, [esp+0x128]
        W32(c.eax + 0x8u, c.ecx);  // 005A89C8 mov [eax+0x08], ecx
        goto loc_005A89CF;  // 005A89CB jmp 0x005A89CF
    }
    c.eax = 0u;  // 005A89CD xor eax, eax
loc_005A89CF:
    c.edx = R32(c.esp + 0x128u);  // 005A89CF mov edx, [esp+0x128]
    Push(c, 0x0u);  // 005A89D6 push 0x00
    Push(c, c.eax);  // 005A89D8 push eax
    Push(c, c.edx);  // 005A89D9 push edx
    Push(c, 0x0u);  // 005A89DA push 0x00
    Push(c, 0x0u);  // 005A89DC push 0x00
    Push(c, 0x0u);  // 005A89DE push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A89E6);  // 005A89E0 call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A89E6 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A89EC mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A89F2 add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A89F8 add esp, 0x18
    if (c.eax <= c.ebp) {  // 005A89FD jnbe 0x005A8A09
        Push(c, 0x8u);  // 005A89FF push 0x08
        Push(c, c.ebx);  // 005A8A01 push ebx
        c.ecx = c.esi;  // 005A8A02 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8A09);  // 005A8A04 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8A09 mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 005A8A0B add eax, 0x10
    c.eax = R32(c.eax);  // 005A8A0E mov eax, [eax]
    Push(c, 0xCu);  // 005A8A10 push 0x0C
    W32(c.esp + 0x134u, c.eax);  // 005A8A12 mov [esp+0x134], eax
    CallAt(c, R32(0x922928u), 0x005A8A1F);  // 005A8A19 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A8A1F add esp, 0x04
    if (c.eax != 0) {  // 005A8A24 jz 0x005A8A45
        W32(c.eax, 0x7F48D4u);  // 005A8A26 mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A8A2C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56A5D0u);  // 005A8A32 mov dword ptr [eax+0x04], 0x56A5D0
        c.ecx = R32(c.esp + 0x130u);  // 005A8A39 mov ecx, [esp+0x130]
        W32(c.eax + 0x8u, c.ecx);  // 005A8A40 mov [eax+0x08], ecx
        goto loc_005A8A47;  // 005A8A43 jmp 0x005A8A47
    }
    c.eax = 0u;  // 005A8A45 xor eax, eax
loc_005A8A47:
    c.edx = R32(c.esp + 0x130u);  // 005A8A47 mov edx, [esp+0x130]
    Push(c, 0x0u);  // 005A8A4E push 0x00
    Push(c, c.eax);  // 005A8A50 push eax
    Push(c, c.edx);  // 005A8A51 push edx
    Push(c, 0x0u);  // 005A8A52 push 0x00
    Push(c, 0x0u);  // 005A8A54 push 0x00
    Push(c, 0x0u);  // 005A8A56 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A8A5E);  // 005A8A58 call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A8A5E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8A64 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8A6A add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A8A70 add esp, 0x18
    if (c.eax <= c.ebx) {  // 005A8A75 jnbe 0x005A8A82
        Push(c, 0x9u);  // 005A8A77 push 0x09
        Push(c, 0x6u);  // 005A8A79 push 0x06
        c.ecx = c.esi;  // 005A8A7B mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8A82);  // 005A8A7D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8A82 mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 005A8A84 add eax, 0x14
    c.eax = R32(c.eax);  // 005A8A87 mov eax, [eax]
    Push(c, 0xCu);  // 005A8A89 push 0x0C
    W32(c.esp + 0x13Cu, c.eax);  // 005A8A8B mov [esp+0x13C], eax
    CallAt(c, R32(0x922928u), 0x005A8A98);  // 005A8A92 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A8A98 add esp, 0x04
    if (c.eax != 0) {  // 005A8A9D jz 0x005A8ABE
        W32(c.eax, 0x7F48D4u);  // 005A8A9F mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A8AA5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56A510u);  // 005A8AAB mov dword ptr [eax+0x04], 0x56A510
        c.ecx = R32(c.esp + 0x138u);  // 005A8AB2 mov ecx, [esp+0x138]
        W32(c.eax + 0x8u, c.ecx);  // 005A8AB9 mov [eax+0x08], ecx
        goto loc_005A8AC0;  // 005A8ABC jmp 0x005A8AC0
    }
    c.eax = 0u;  // 005A8ABE xor eax, eax
loc_005A8AC0:
    c.edx = R32(c.esp + 0x138u);  // 005A8AC0 mov edx, [esp+0x138]
    Push(c, 0x0u);  // 005A8AC7 push 0x00
    Push(c, c.eax);  // 005A8AC9 push eax
    Push(c, c.edx);  // 005A8ACA push edx
    Push(c, 0x0u);  // 005A8ACB push 0x00
    Push(c, 0x0u);  // 005A8ACD push 0x00
    Push(c, 0x0u);  // 005A8ACF push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A8AD7);  // 005A8AD1 call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A8AD7 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8ADD mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8AE3 add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A8AE9 add esp, 0x18
    if (c.eax <= c.ebx) {  // 005A8AEE jnbe 0x005A8AFB
        Push(c, 0x9u);  // 005A8AF0 push 0x09
        Push(c, 0x6u);  // 005A8AF2 push 0x06
        c.ecx = c.esi;  // 005A8AF4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8AFB);  // 005A8AF6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8AFB mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 005A8AFD add eax, 0x14
    c.eax = R32(c.eax);  // 005A8B00 mov eax, [eax]
    Push(c, 0xCu);  // 005A8B02 push 0x0C
    W32(c.esp + 0x144u, c.eax);  // 005A8B04 mov [esp+0x144], eax
    CallAt(c, R32(0x922928u), 0x005A8B11);  // 005A8B0B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A8B11 add esp, 0x04
    if (c.eax != 0) {  // 005A8B16 jz 0x005A8B37
        W32(c.eax, 0x7F48D4u);  // 005A8B18 mov dword ptr [eax], 0x7F48D4
        W32(c.eax, 0x7F5BA0u);  // 005A8B1E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x59D4F0u);  // 005A8B24 mov dword ptr [eax+0x04], 0x59D4F0
        c.ecx = R32(c.esp + 0x140u);  // 005A8B2B mov ecx, [esp+0x140]
        W32(c.eax + 0x8u, c.ecx);  // 005A8B32 mov [eax+0x08], ecx
        goto loc_005A8B39;  // 005A8B35 jmp 0x005A8B39
    }
    c.eax = 0u;  // 005A8B37 xor eax, eax
loc_005A8B39:
    c.edx = R32(c.esp + 0x140u);  // 005A8B39 mov edx, [esp+0x140]
    Push(c, 0x0u);  // 005A8B40 push 0x00
    Push(c, c.eax);  // 005A8B42 push eax
    Push(c, c.edx);  // 005A8B43 push edx
    Push(c, 0x0u);  // 005A8B44 push 0x00
    Push(c, 0x0u);  // 005A8B46 push 0x00
    Push(c, 0x0u);  // 005A8B48 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A8B50);  // 005A8B4A call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A8B50 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8B56 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8B5C add esi, 0xCFC
    c.esp = c.esp + 0x18u;  // 005A8B62 add esp, 0x18
    if (int32_t(c.eax) == 0) {  // 005A8B67 jnbe 0x005A8B73
        Push(c, c.ebp);  // 005A8B69 push ebp
        Push(c, 0x1u);  // 005A8B6A push 0x01
        c.ecx = c.esi;  // 005A8B6C mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8B73);  // 005A8B6E call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8B73 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8B79 mov eax, [edi+0xC9C]
    c.esi = R32(c.esi);  // 005A8B7F mov esi, [esi]
    c.edi = c.edi + 0xC94u;  // 005A8B81 add edi, 0xC94
    if (int32_t(c.eax) == 0) {  // 005A8B89 jnbe 0x005A8B95
        Push(c, c.ebp);  // 005A8B8B push ebp
        Push(c, 0x1u);  // 005A8B8C push 0x01
        c.ecx = c.edi;  // 005A8B8E mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8B95);  // 005A8B90 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8B95 mov eax, [esi]
    c.edi = R32(c.edi);  // 005A8B97 mov edi, [edi]
    W32(c.edi, c.eax);  // 005A8B99 mov [edi], eax
    c.esi = R32(0x921E54u);  // 005A8B9B mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8BA1 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8BA7 add esi, 0xC94
    if (int32_t(c.eax) == 0) {  // 005A8BAF jnbe 0x005A8BBB
        Push(c, c.ebp);  // 005A8BB1 push ebp
        Push(c, 0x1u);  // 005A8BB2 push 0x01
        c.ecx = c.esi;  // 005A8BB4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8BBB);  // 005A8BB6 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A8BBB mov esi, [esi]
    c.esi = R32(c.esi);  // 005A8BBD mov esi, [esi]
    Push(c, 0x8077A0u);  // 005A8BBF push 0x8077A0
    Push(c, c.esi);  // 005A8BC4 push esi
    W32(c.esp + 0x4E8u, c.esi);  // 005A8BC5 mov [esp+0x4E8], esi
    CallAt(c, 0x0011DB20, 0x005A8BD1);  // 005A8BCC call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8BD1 add esp, 0x04
    if (c.eax == 0) {  // 005A8BD6 jnz 0x005A8BDD
        c.eax = 0x922E94u;  // 005A8BD8 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8BDD push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8BE2 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8BE9);  // 005A8BE4 call 0x00458DA0
    c.ecx = c.eax;  // 005A8BE9 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8BF0);  // 005A8BEB call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8BF0 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8BF6 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8BFC add esi, 0xCFC
    if (c.eax <= c.ebp) {  // 005A8C04 jnbe 0x005A8C10
        Push(c, 0x8u);  // 005A8C06 push 0x08
        Push(c, c.ebx);  // 005A8C08 push ebx
        c.ecx = c.esi;  // 005A8C09 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8C10);  // 005A8C0B call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8C10 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A8C16 mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8C18 mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A8C1E add edi, 0xC94
    c.esi = c.esi + 0x10u;  // 005A8C24 add esi, 0x10
    if (c.eax <= 0x1u) {  // 005A8C2A jnbe 0x005A8C36
        Push(c, c.ebx);  // 005A8C2C push ebx
        Push(c, 0x2u);  // 005A8C2D push 0x02
        c.ecx = c.edi;  // 005A8C2F mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8C36);  // 005A8C31 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A8C36 mov eax, [edi]
    c.ecx = R32(c.esi);  // 005A8C38 mov ecx, [esi]
    c.eax = c.eax + c.ebp;  // 005A8C3A add eax, ebp
    W32(c.eax, c.ecx);  // 005A8C3C mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005A8C3E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8C44 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8C4A add esi, 0xC94
    if (c.eax <= 0x1u) {  // 005A8C53 jnbe 0x005A8C5F
        Push(c, c.ebx);  // 005A8C55 push ebx
        Push(c, 0x2u);  // 005A8C56 push 0x02
        c.ecx = c.esi;  // 005A8C58 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8C5F);  // 005A8C5A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8C5F mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 005A8C61 add eax, ebp
    c.eax = R32(c.eax);  // 005A8C63 mov eax, [eax]
    Push(c, 0x807798u);  // 005A8C65 push 0x807798
    Push(c, c.eax);  // 005A8C6A push eax
    W32(c.esp + 0x4C0u, c.eax);  // 005A8C6B mov [esp+0x4C0], eax
    CallAt(c, 0x0011DB20, 0x005A8C77);  // 005A8C72 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8C77 add esp, 0x04
    if (c.eax == 0) {  // 005A8C7C jnz 0x005A8C83
        c.eax = 0x922E94u;  // 005A8C7E mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8C83 push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8C88 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8C8F);  // 005A8C8A call 0x00458DA0
    c.ecx = c.eax;  // 005A8C8F mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8C96);  // 005A8C91 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8C96 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8C9C mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8CA2 add esi, 0xCFC
    if (c.eax <= 0x1u) {  // 005A8CAB jnbe 0x005A8CB7
        Push(c, c.ebx);  // 005A8CAD push ebx
        Push(c, 0x2u);  // 005A8CAE push 0x02
        c.ecx = c.esi;  // 005A8CB0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8CB7);  // 005A8CB2 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8CB7 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A8CBD mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8CBF mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A8CC5 add edi, 0xC94
    c.esi = c.esi + c.ebp;  // 005A8CCB add esi, ebp
    if (c.eax <= 0x2u) {  // 005A8CD0 jnbe 0x005A8CDD
        Push(c, 0x6u);  // 005A8CD2 push 0x06
        Push(c, 0x3u);  // 005A8CD4 push 0x03
        c.ecx = c.edi;  // 005A8CD6 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8CDD);  // 005A8CD8 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A8CDD mov eax, [edi]
    c.edx = R32(c.esi);  // 005A8CDF mov edx, [esi]
    c.eax = c.eax + 0x8u;  // 005A8CE1 add eax, 0x08
    W32(c.eax, c.edx);  // 005A8CE4 mov [eax], edx
    c.esi = R32(0x921E54u);  // 005A8CE6 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8CEC mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8CF2 add esi, 0xC94
    if (c.eax <= 0x2u) {  // 005A8CFB jnbe 0x005A8D08
        Push(c, 0x6u);  // 005A8CFD push 0x06
        Push(c, 0x3u);  // 005A8CFF push 0x03
        c.ecx = c.esi;  // 005A8D01 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8D08);  // 005A8D03 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8D08 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 005A8D0A add eax, 0x08
    c.eax = R32(c.eax);  // 005A8D0D mov eax, [eax]
    Push(c, 0x807790u);  // 005A8D0F push 0x807790
    Push(c, c.eax);  // 005A8D14 push eax
    W32(c.esp + 0x4DCu, c.eax);  // 005A8D15 mov [esp+0x4DC], eax
    CallAt(c, 0x0011DB20, 0x005A8D21);  // 005A8D1C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8D21 add esp, 0x04
    if (c.eax == 0) {  // 005A8D26 jnz 0x005A8D2D
        c.eax = 0x922E94u;  // 005A8D28 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8D2D push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8D32 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8D39);  // 005A8D34 call 0x00458DA0
    c.ecx = c.eax;  // 005A8D39 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8D40);  // 005A8D3B call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8D40 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8D46 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8D4C add esi, 0xCFC
    if (c.eax <= c.ebx) {  // 005A8D54 jnbe 0x005A8D61
        Push(c, 0x9u);  // 005A8D56 push 0x09
        Push(c, 0x6u);  // 005A8D58 push 0x06
        c.ecx = c.esi;  // 005A8D5A mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8D61);  // 005A8D5C call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8D61 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A8D67 mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8D69 mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A8D6F add edi, 0xC94
    c.esi = c.esi + 0x14u;  // 005A8D75 add esi, 0x14
    if (c.eax <= 0x3u) {  // 005A8D7B jnbe 0x005A8D87
        Push(c, 0x7u);  // 005A8D7D push 0x07
        Push(c, c.ebp);  // 005A8D7F push ebp
        c.ecx = c.edi;  // 005A8D80 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8D87);  // 005A8D82 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A8D87 mov eax, [edi]
    c.ecx = R32(c.esi);  // 005A8D89 mov ecx, [esi]
    c.eax = c.eax + 0xCu;  // 005A8D8B add eax, 0x0C
    W32(c.eax, c.ecx);  // 005A8D8E mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005A8D90 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8D96 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8D9C add esi, 0xC94
    if (c.eax <= 0x3u) {  // 005A8DA5 jnbe 0x005A8DB1
        Push(c, 0x7u);  // 005A8DA7 push 0x07
        Push(c, c.ebp);  // 005A8DA9 push ebp
        c.ecx = c.esi;  // 005A8DAA mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8DB1);  // 005A8DAC call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8DB1 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 005A8DB3 add eax, 0x0C
    c.eax = R32(c.eax);  // 005A8DB6 mov eax, [eax]
    Push(c, 0x807788u);  // 005A8DB8 push 0x807788
    Push(c, c.eax);  // 005A8DBD push eax
    W32(c.esp + 0x4C8u, c.eax);  // 005A8DBE mov [esp+0x4C8], eax
    CallAt(c, 0x0011DB20, 0x005A8DCA);  // 005A8DC5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8DCA add esp, 0x04
    if (c.eax == 0) {  // 005A8DCF jnz 0x005A8DD6
        c.eax = 0x922E94u;  // 005A8DD1 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8DD6 push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8DDB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8DE2);  // 005A8DDD call 0x00458DA0
    c.ecx = c.eax;  // 005A8DE2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8DE9);  // 005A8DE4 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8DE9 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A8DEF mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A8DF5 add esi, 0xCFC
    if (c.eax <= 0x2u) {  // 005A8DFE jnbe 0x005A8E0B
        Push(c, 0x6u);  // 005A8E00 push 0x06
        Push(c, 0x3u);  // 005A8E02 push 0x03
        c.ecx = c.esi;  // 005A8E04 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8E0B);  // 005A8E06 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8E0B mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A8E11 mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8E13 mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A8E19 add edi, 0xC94
    c.esi = c.esi + 0x8u;  // 005A8E1F add esi, 0x08
    if (c.eax <= c.ebp) {  // 005A8E24 jnbe 0x005A8E30
        Push(c, 0x8u);  // 005A8E26 push 0x08
        Push(c, c.ebx);  // 005A8E28 push ebx
        c.ecx = c.edi;  // 005A8E29 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8E30);  // 005A8E2B call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A8E30 mov eax, [edi]
    c.edx = R32(c.esi);  // 005A8E32 mov edx, [esi]
    c.eax = c.eax + 0x10u;  // 005A8E34 add eax, 0x10
    W32(c.eax, c.edx);  // 005A8E37 mov [eax], edx
    c.esi = R32(0x921E54u);  // 005A8E39 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8E3F mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8E45 add esi, 0xC94
    if (c.eax <= c.ebp) {  // 005A8E4D jnbe 0x005A8E59
        Push(c, 0x8u);  // 005A8E4F push 0x08
        Push(c, c.ebx);  // 005A8E51 push ebx
        c.ecx = c.esi;  // 005A8E52 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8E59);  // 005A8E54 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8E59 mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 005A8E5B add eax, 0x10
    c.eax = R32(c.eax);  // 005A8E5E mov eax, [eax]
    Push(c, 0x807784u);  // 005A8E60 push 0x807784
    Push(c, c.eax);  // 005A8E65 push eax
    W32(c.esp + 0x4E4u, c.eax);  // 005A8E66 mov [esp+0x4E4], eax
    CallAt(c, 0x0011DB20, 0x005A8E72);  // 005A8E6D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8E72 add esp, 0x04
    if (c.eax == 0) {  // 005A8E77 jnz 0x005A8E7E
        c.eax = 0x922E94u;  // 005A8E79 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8E7E push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8E83 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8E8A);  // 005A8E85 call 0x00458DA0
    c.ecx = c.eax;  // 005A8E8A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8E91);  // 005A8E8C call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8E91 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005A8E97 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005A8E9D add esi, 0xAE0
    if (int32_t(c.eax) == 0) {  // 005A8EA5 jnbe 0x005A8EB1
        Push(c, c.ebp);  // 005A8EA7 push ebp
        Push(c, 0x1u);  // 005A8EA8 push 0x01
        c.ecx = c.esi;  // 005A8EAA mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8EB1);  // 005A8EAC call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8EB1 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8EB7 mov eax, [edi+0xC9C]
    c.esi = R32(c.esi);  // 005A8EBD mov esi, [esi]
    c.edi = c.edi + 0xC94u;  // 005A8EBF add edi, 0xC94
    if (c.eax <= c.ebx) {  // 005A8EC7 jnbe 0x005A8ED4
        Push(c, 0x9u);  // 005A8EC9 push 0x09
        Push(c, 0x6u);  // 005A8ECB push 0x06
        c.ecx = c.edi;  // 005A8ECD mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8ED4);  // 005A8ECF call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A8ED4 mov eax, [edi]
    c.ecx = R32(c.esi);  // 005A8ED6 mov ecx, [esi]
    c.eax = c.eax + 0x14u;  // 005A8ED8 add eax, 0x14
    W32(c.eax, c.ecx);  // 005A8EDB mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005A8EDD mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8EE3 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8EE9 add esi, 0xC94
    if (c.eax <= c.ebx) {  // 005A8EF1 jnbe 0x005A8EFE
        Push(c, 0x9u);  // 005A8EF3 push 0x09
        Push(c, 0x6u);  // 005A8EF5 push 0x06
        c.ecx = c.esi;  // 005A8EF7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8EFE);  // 005A8EF9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8EFE mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 005A8F00 add eax, 0x14
    c.eax = R32(c.eax);  // 005A8F03 mov eax, [eax]
    Push(c, 0x807770u);  // 005A8F05 push 0x807770
    Push(c, c.eax);  // 005A8F0A push eax
    W32(c.esp + 0x4ECu, c.eax);  // 005A8F0B mov [esp+0x4EC], eax
    CallAt(c, 0x0011DB20, 0x005A8F17);  // 005A8F12 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8F17 add esp, 0x04
    if (c.eax == 0) {  // 005A8F1C jnz 0x005A8F23
        c.eax = 0x922E94u;  // 005A8F1E mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8F23 push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8F28 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8F2F);  // 005A8F2A call 0x00458DA0
    c.ecx = c.eax;  // 005A8F2F mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8F36);  // 005A8F31 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8F36 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005A8F3C mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005A8F42 add esi, 0xAE0
    if (c.eax <= 0x3u) {  // 005A8F4B jnbe 0x005A8F57
        Push(c, 0x7u);  // 005A8F4D push 0x07
        Push(c, c.ebp);  // 005A8F4F push ebp
        c.ecx = c.esi;  // 005A8F50 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8F57);  // 005A8F52 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A8F57 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A8F5D mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A8F5F mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A8F65 add edi, 0xC94
    c.esi = c.esi + 0xCu;  // 005A8F6B add esi, 0x0C
    if (c.eax <= 0x6u) {  // 005A8F71 jnbe 0x005A8F7E
        Push(c, 0xAu);  // 005A8F73 push 0x0A
        Push(c, 0x7u);  // 005A8F75 push 0x07
        c.ecx = c.edi;  // 005A8F77 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A8F7E);  // 005A8F79 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A8F7E mov eax, [edi]
    c.edx = R32(c.esi);  // 005A8F80 mov edx, [esi]
    c.eax = c.eax + 0x18u;  // 005A8F82 add eax, 0x18
    W32(c.eax, c.edx);  // 005A8F85 mov [eax], edx
    c.esi = R32(0x921E54u);  // 005A8F87 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A8F8D mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A8F93 add esi, 0xC94
    if (c.eax <= 0x6u) {  // 005A8F9C jnbe 0x005A8FA9
        Push(c, 0xAu);  // 005A8F9E push 0x0A
        Push(c, 0x7u);  // 005A8FA0 push 0x07
        c.ecx = c.esi;  // 005A8FA2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A8FA9);  // 005A8FA4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A8FA9 mov eax, [esi]
    c.eax = c.eax + 0x18u;  // 005A8FAB add eax, 0x18
    c.eax = R32(c.eax);  // 005A8FAE mov eax, [eax]
    Push(c, 0x807758u);  // 005A8FB0 push 0x807758
    Push(c, c.eax);  // 005A8FB5 push eax
    W32(c.esp + 0x4D8u, c.eax);  // 005A8FB6 mov [esp+0x4D8], eax
    CallAt(c, 0x0011DB20, 0x005A8FC2);  // 005A8FBD call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A8FC2 add esp, 0x04
    if (c.eax == 0) {  // 005A8FC7 jnz 0x005A8FCE
        c.eax = 0x922E94u;  // 005A8FC9 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A8FCE push 0xCD4EFD7
    c.ecx = c.eax;  // 005A8FD3 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A8FDA);  // 005A8FD5 call 0x00458DA0
    c.ecx = c.eax;  // 005A8FDA mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A8FE1);  // 005A8FDC call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A8FE1 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xAE8u);  // 005A8FE7 mov eax, [esi+0xAE8]
    c.esi = c.esi + 0xAE0u;  // 005A8FED add esi, 0xAE0
    if (c.eax <= c.ebp) {  // 005A8FF5 jnbe 0x005A9001
        Push(c, 0x8u);  // 005A8FF7 push 0x08
        Push(c, c.ebx);  // 005A8FF9 push ebx
        c.ecx = c.esi;  // 005A8FFA mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A9001);  // 005A8FFC call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A9001 mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A9007 mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A9009 mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A900F add edi, 0xC94
    c.ebx = 0x7u;  // 005A9015 mov ebx, 0x07
    c.esi = c.esi + 0x10u;  // 005A901A add esi, 0x10
    if (c.eax <= c.ebx) {  // 005A901F jnbe 0x005A902C
        Push(c, 0xBu);  // 005A9021 push 0x0B
        Push(c, 0x8u);  // 005A9023 push 0x08
        c.ecx = c.edi;  // 005A9025 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A902C);  // 005A9027 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A902C mov eax, [edi]
    c.ecx = R32(c.esi);  // 005A902E mov ecx, [esi]
    c.eax = c.eax + 0x1Cu;  // 005A9030 add eax, 0x1C
    W32(c.eax, c.ecx);  // 005A9033 mov [eax], ecx
    c.esi = R32(0x921E54u);  // 005A9035 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A903B mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A9041 add esi, 0xC94
    if (c.eax <= c.ebx) {  // 005A9049 jnbe 0x005A9056
        Push(c, 0xBu);  // 005A904B push 0x0B
        Push(c, 0x8u);  // 005A904D push 0x08
        c.ecx = c.esi;  // 005A904F mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A9056);  // 005A9051 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A9056 mov eax, [esi]
    c.eax = c.eax + 0x1Cu;  // 005A9058 add eax, 0x1C
    c.eax = R32(c.eax);  // 005A905B mov eax, [eax]
    Push(c, 0x807740u);  // 005A905D push 0x807740
    Push(c, c.eax);  // 005A9062 push eax
    W32(c.esp + 0x4F4u, c.eax);  // 005A9063 mov [esp+0x4F4], eax
    CallAt(c, 0x0011DB20, 0x005A906F);  // 005A906A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A906F add esp, 0x04
    if (c.eax == 0) {  // 005A9074 jnz 0x005A907B
        c.eax = 0x922E94u;  // 005A9076 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A907B push 0xCD4EFD7
    c.ecx = c.eax;  // 005A9080 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A9087);  // 005A9082 call 0x00458DA0
    c.ecx = c.eax;  // 005A9087 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A908E);  // 005A9089 call 0x0011DD20
    c.esi = R32(0x921E54u);  // 005A908E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005A9094 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005A909A add esi, 0xCFC
    if (c.eax <= 0x3u) {  // 005A90A3 jnbe 0x005A90AE
        Push(c, c.ebx);  // 005A90A5 push ebx
        Push(c, c.ebp);  // 005A90A6 push ebp
        c.ecx = c.esi;  // 005A90A7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A90AE);  // 005A90A9 call 0x00015A90
    }
    c.edi = R32(0x921E54u);  // 005A90AE mov edi, [0x00921E54]
    c.esi = R32(c.esi);  // 005A90B4 mov esi, [esi]
    c.eax = R32(c.edi + 0xC9Cu);  // 005A90B6 mov eax, [edi+0xC9C]
    c.edi = c.edi + 0xC94u;  // 005A90BC add edi, 0xC94
    c.ebx = 0x8u;  // 005A90C2 mov ebx, 0x08
    c.esi = c.esi + 0xCu;  // 005A90C7 add esi, 0x0C
    if (c.eax <= c.ebx) {  // 005A90CC jnbe 0x005A90D9
        Push(c, 0xCu);  // 005A90CE push 0x0C
        Push(c, 0x9u);  // 005A90D0 push 0x09
        c.ecx = c.edi;  // 005A90D2 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005A90D9);  // 005A90D4 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005A90D9 mov eax, [edi]
    c.edx = R32(c.esi);  // 005A90DB mov edx, [esi]
    c.eax = c.eax + 0x20u;  // 005A90DD add eax, 0x20
    W32(c.eax, c.edx);  // 005A90E0 mov [eax], edx
    c.esi = R32(0x921E54u);  // 005A90E2 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A90E8 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A90EE add esi, 0xC94
    if (c.eax <= c.ebx) {  // 005A90F6 jnbe 0x005A9103
        Push(c, 0xCu);  // 005A90F8 push 0x0C
        Push(c, 0x9u);  // 005A90FA push 0x09
        c.ecx = c.esi;  // 005A90FC mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A9103);  // 005A90FE call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A9103 mov eax, [esi]
    c.eax = c.eax + 0x20u;  // 005A9105 add eax, 0x20
    c.eax = R32(c.eax);  // 005A9108 mov eax, [eax]
    Push(c, 0x807734u);  // 005A910A push 0x807734
    Push(c, c.eax);  // 005A910F push eax
    W32(c.esp + 0x4A4u, c.eax);  // 005A9110 mov [esp+0x4A4], eax
    CallAt(c, 0x0011DB20, 0x005A911C);  // 005A9117 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005A911C add esp, 0x04
    if (c.eax == 0) {  // 005A9121 jnz 0x005A9128
        c.eax = 0x922E94u;  // 005A9123 mov eax, 0x922E94
    }
    Push(c, 0xCD4EFD7u);  // 005A9128 push 0xCD4EFD7
    c.ecx = c.eax;  // 005A912D mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005A9134);  // 005A912F call 0x00458DA0
    c.ecx = c.eax;  // 005A9134 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005A913B);  // 005A9136 call 0x0011DD20
    c.eax = R32(0x921E54u);  // 005A913B mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 005A9140 mov ecx, [eax+0xA20]
    Push(c, c.ecx);  // 005A9146 push ecx
    c.edx = c.esp + 0x548u;  // 005A9147 lea edx, [esp+0x548]
    Push(c, c.edx);  // 005A914E push edx
    CallAt(c, R32(0x922B20u), 0x005A9155);  // 005A914F call [0x00922B20]
    c.ecx = R32(0x921E54u);  // 005A9155 mov ecx, [0x00921E54]
    c.esi = R32(c.eax);  // 005A915B mov esi, [eax]
    c.edi = R32(c.eax + 0x4u);  // 005A915D mov edi, [eax+0x04]
    c.ebx = R32(c.eax + 0x8u);  // 005A9160 mov ebx, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 005A9163 add esp, 0x04
    W32(c.esp + 0x14u, c.esp);  // 005A9166 mov [esp+0x14], esp
    c.edx = R32(c.ecx + 0xA20u);  // 005A916A mov edx, [ecx+0xA20]
    c.eax = c.esp;  // 005A9170 mov eax, esp
    W32(c.eax, c.edx);  // 005A9172 mov [eax], edx
    CallAt(c, 0x0056B5D0, 0x005A9179);  // 005A9174 call 0x0056B5D0
    W32(c.eax, c.esi);  // 005A9179 mov [eax], esi
    W32(c.eax + 0x4u, c.edi);  // 005A917B mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.ebx);  // 005A917E mov [eax+0x08], ebx
    c.eax = R32(0x921E54u);  // 005A9181 mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005A9186 add esp, 0x04
    if (c.eax != 0) {  // 005A918B jz 0x005A9192
        c.eax = c.eax + 0x4u;  // 005A918D add eax, 0x04
        goto loc_005A9194;  // 005A9190 jmp 0x005A9194
    }
    c.eax = 0u;  // 005A9192 xor eax, eax
loc_005A9194:
    c.eax = R32(c.eax);  // 005A9194 mov eax, [eax]
    Push(c, 0x27469FBCu);  // 005A9196 push 0x27469FBC
    Push(c, c.eax);  // 005A919B push eax
    CallAt(c, R32(0x9221A4u), 0x005A91A2);  // 005A919C call [0x009221A4]
    Push(c, 0x1u);  // 005A91A2 push 0x01
    Push(c, 0x3F000000u);  // 005A91A4 push 0x3F000000
    CallAt(c, R32(0x92235Cu), 0x005A91AF);  // 005A91A9 call [0x0092235C]
    Push(c, 0x2u);  // 005A91AF push 0x02
    CallAt(c, R32(0x922360u), 0x005A91B7);  // 005A91B1 call [0x00922360]
    Push(c, 0x49127C00u);  // 005A91B7 push 0x49127C00
    Push(c, 0x49100B00u);  // 005A91BC push 0x49100B00
    CallAt(c, R32(0x922A08u), 0x005A91C7);  // 005A91C1 call [0x00922A08]
    Push(c, 0x3F800000u);  // 005A91C7 push 0x3F800000
    Push(c, 0x0u);  // 005A91CC push 0x00
    Push(c, 0x0u);  // 005A91CE push 0x00
    CallAt(c, R32(0x922A10u), 0x005A91D6);  // 005A91D0 call [0x00922A10]
    Push(c, 0x80772Cu);  // 005A91D6 push 0x80772C
    Push(c, 0x83C34Cu);  // 005A91DB push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x005A91E6);  // 005A91E0 call [0x009222E4]
    Push(c, 0x807728u);  // 005A91E6 push 0x807728
    Push(c, 0x83B60Cu);  // 005A91EB push 0x83B60C
    CallAt(c, R32(0x9222E4u), 0x005A91F6);  // 005A91F0 call [0x009222E4]
    Push(c, 0x40u);  // 005A91F6 push 0x40
    Push(c, 0x8392B8u);  // 005A91F8 push 0x8392B8
    CallAt(c, R32(0x9222E8u), 0x005A9203);  // 005A91FD call [0x009222E8]
    c.esp = c.esp + 0x40u;  // 005A9203 add esp, 0x40
    Push(c, 0x807718u);  // 005A9206 push 0x807718
    c.ecx = c.esp + 0x14Cu;  // 005A920B lea ecx, [esp+0x14C]
    CallAt(c, 0x0011EB50, 0x005A9217);  // 005A9212 call 0x0011EB50
    Push(c, 0x0u);  // 005A9217 push 0x00
    Push(c, 0x0u);  // 005A9219 push 0x00
    Push(c, 0x0u);  // 005A921B push 0x00
    c.eax = c.esp + 0x154u;  // 005A921D lea eax, [esp+0x154]
    Push(c, 0xD786B4Cu);  // 005A9224 push 0xD786B4C
    Push(c, c.eax);  // 005A9229 push eax
    W32(c.esp + 0x56Cu, 0x7Fu);  // 005A922A mov dword ptr [esp+0x56C], 0x7F
    CallAt(c, R32(0x9221C4u), 0x005A923B);  // 005A9235 call [0x009221C4]
    c.ecx = R32(0x921E54u);  // 005A923B mov ecx, [0x00921E54]
    W32(c.ecx + 0xA18u, c.eax);  // 005A9241 mov [ecx+0xA18], eax
    c.esp = c.esp + 0x14u;  // 005A9247 add esp, 0x14
    c.ecx = c.esp + 0x148u;  // 005A924A lea ecx, [esp+0x148]
    W32(c.esp + 0x558u, 0xFFFFFFFFu);  // 005A9251 mov dword ptr [esp+0x558], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A9261);  // 005A925C call 0x0011D640
    c.eax = R32(0x921E54u);  // 005A9261 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 005A9266 mov ecx, [eax+0xA20]
    c.edx = R32(c.eax + 0xA18u);  // 005A926C mov edx, [eax+0xA18]
    Push(c, c.ecx);  // 005A9272 push ecx
    Push(c, c.edx);  // 005A9273 push edx
    CallAt(c, R32(0x9224FCu), 0x005A927A);  // 005A9274 call [0x009224FC]
    c.ecx = R32(c.esp + 0x558u);  // 005A927A mov ecx, [esp+0x558]
    c.esp = c.esp + 0x8u;  // 005A9281 add esp, 0x08
    c.edi = Pop(c);  // 005A9284 pop edi
    c.esi = Pop(c);  // 005A9285 pop esi
    c.ebp = Pop(c);  // 005A9286 pop ebp
    W32(c.fs_base, c.ecx);  // 005A9287 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005A928E pop ebx
    c.esp = c.esp + 0x54Cu;  // 005A928F add esp, 0x54C
    return Ret(c);  // 005A9295 ret
}

// BroLvl_libeator_Level_Ctor (005B7270): calls util_wad_Level_Ctor_PROLOGUE, HashMap_Ctor_LIBEATOR_5B5D70 (2 times), HashMap_Ctor_LIBEATOR_5B5DF0 (3 times); in an SEH frame, its script strings released
void BroLvl_libeator_Level_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B7270 push 0xFFFFFFFF
    Push(c, 0x34E554u);  // 005B7272 push 0x34E554
    c.eax = R32(c.fs_base);  // 005B7277 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B727D push eax
    W32(c.fs_base, c.esp);  // 005B727E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005B7285 sub esp, 0x08
    Push(c, c.esi);  // 005B7288 push esi
    c.esi = c.ecx;  // 005B7289 mov esi, ecx
    Push(c, c.edi);  // 005B728B push edi
    W32(c.esp + 0xCu, c.esi);  // 005B728C mov [esp+0x0C], esi
    CallAt(c, 0x00465BD0, 0x005B7295);  // 005B7290 call 0x00465BD0
    c.edi = 0u;  // 005B7295 xor edi, edi
    W32(c.esi, 0x80873Cu);  // 005B7297 mov dword ptr [esi], 0x80873C
    W32(c.esp + 0x18u, c.edi);  // 005B729D mov [esp+0x18], edi
    W32(c.esi + 0x840u, c.edi);  // 005B72A1 mov [esi+0x840], edi
    W32(c.esi + 0x844u, c.edi);  // 005B72A7 mov [esi+0x844], edi
    W32(c.esi + 0x848u, c.edi);  // 005B72AD mov [esi+0x848], edi
    W32(c.esi + 0x84Cu, c.edi);  // 005B72B3 mov [esi+0x84C], edi
    W32(c.esi + 0x850u, c.edi);  // 005B72B9 mov [esi+0x850], edi
    W32(c.esi + 0x854u, c.edi);  // 005B72BF mov [esi+0x854], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005B72C5 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x858u, uint8_t((c.eax & 0xFF)));  // 005B72CA mov byte ptr [esi+0x858], al
    c.ecx = R32(0x922EC0u);  // 005B72D0 mov ecx, [0x00922EC0]
    W32(c.esi + 0x85Cu, c.ecx);  // 005B72D6 mov [esi+0x85C], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 005B72DC mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x860u, uint8_t((c.edx & 0xFF)));  // 005B72E2 mov byte ptr [esi+0x860], dl
    W32(c.esi + 0x864u, c.edi);  // 005B72E8 mov [esi+0x864], edi
    W32(c.esi + 0x868u, c.edi);  // 005B72EE mov [esi+0x868], edi
    W32(c.esi + 0x86Cu, c.edi);  // 005B72F4 mov [esi+0x86C], edi
    c.eax = R32(0x922EC0u);  // 005B72FA mov eax, [0x00922EC0]
    W32(c.esi + 0x870u, c.eax);  // 005B72FF mov [esi+0x870], eax
    c.ecx = R32(0x922EC0u);  // 005B7305 mov ecx, [0x00922EC0]
    W32(c.esi + 0x874u, c.ecx);  // 005B730B mov [esi+0x874], ecx
    W32(c.esi + 0x878u, c.edi);  // 005B7311 mov [esi+0x878], edi
    W32(c.esi + 0x87Cu, c.edi);  // 005B7317 mov [esi+0x87C], edi
    W32(c.esi + 0x880u, c.edi);  // 005B731D mov [esi+0x880], edi
    c.edx = R32(0x922EC0u);  // 005B7323 mov edx, [0x00922EC0]
    W32(c.esi + 0x884u, c.edx);  // 005B7329 mov [esi+0x884], edx
    c.eax = R32(0x922EC0u);  // 005B732F mov eax, [0x00922EC0]
    Push(c, c.edi);  // 005B7334 push edi
    c.ecx = c.esi + 0x88Cu;  // 005B7335 lea ecx, [esi+0x88C]
    W8(c.esp + 0x1Cu, uint8_t(0x4u));  // 005B733B mov byte ptr [esp+0x1C], 0x04
    W32(c.esi + 0x888u, c.eax);  // 005B7340 mov [esi+0x888], eax
    CallAt(c, 0x0011D5D0, 0x005B734B);  // 005B7346 call 0x0011D5D0
    W32(c.esi + 0x890u, c.edi);  // 005B734B mov [esi+0x890], edi
    W32(c.esi + 0x894u, c.edi);  // 005B7351 mov [esi+0x894], edi
    W32(c.esi + 0x898u, c.edi);  // 005B7357 mov [esi+0x898], edi
    W32(c.esi + 0x89Cu, c.edi);  // 005B735D mov [esi+0x89C], edi
    c.ecx = R32(0x922EC0u);  // 005B7363 mov ecx, [0x00922EC0]
    W32(c.esi + 0x8A0u, c.ecx);  // 005B7369 mov [esi+0x8A0], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 005B736F mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8A4u, uint8_t((c.edx & 0xFF)));  // 005B7375 mov byte ptr [esi+0x8A4], dl
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005B737B mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x8A5u, uint8_t((c.eax & 0xFF)));  // 005B7380 mov byte ptr [esi+0x8A5], al
    c.ecx = R32(0x922EC0u);  // 005B7386 mov ecx, [0x00922EC0]
    c.edx = c.esp + 0xBu;  // 005B738C lea edx, [esp+0x0B]
    W32(c.esi + 0x8A8u, c.ecx);  // 005B7390 mov [esi+0x8A8], ecx
    Push(c, c.edx);  // 005B7396 push edx
    c.eax = c.esp + 0xFu;  // 005B7397 lea eax, [esp+0x0F]
    c.ecx = c.esi + 0x8B0u;  // 005B739B lea ecx, [esi+0x8B0]
    Push(c, c.eax);  // 005B73A1 push eax
    W8(c.esp + 0x20u, uint8_t(0x6u));  // 005B73A2 mov byte ptr [esp+0x20], 0x06
    W32(c.esi + 0x8ACu, c.edi);  // 005B73A7 mov [esi+0x8AC], edi
    CallAt(c, 0x005B5D70, 0x005B73B2);  // 005B73AD call 0x005B5D70
    W32(c.esi + 0x8D8u, c.edi);  // 005B73B2 mov [esi+0x8D8], edi
    c.ecx = R32(0x922EC0u);  // 005B73B8 mov ecx, [0x00922EC0]
    W32(c.esi + 0x8DCu, c.ecx);  // 005B73BE mov [esi+0x8DC], ecx
    c.edx = R32(0x922EC0u);  // 005B73C4 mov edx, [0x00922EC0]
    W32(c.esi + 0x8E0u, c.edx);  // 005B73CA mov [esi+0x8E0], edx
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005B73D0 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0x8E4u, uint8_t((c.eax & 0xFF)));  // 005B73D5 mov byte ptr [esi+0x8E4], al
    W32(c.esi + 0x8E8u, c.edi);  // 005B73DB mov [esi+0x8E8], edi
    W32(c.esi + 0x8ECu, c.edi);  // 005B73E1 mov [esi+0x8EC], edi
    W32(c.esi + 0x8F0u, c.edi);  // 005B73E7 mov [esi+0x8F0], edi
    W32(c.esi + 0x8F4u, c.edi);  // 005B73ED mov [esi+0x8F4], edi
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005B73F3 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x8F8u, uint8_t((c.ecx & 0xFF)));  // 005B73F9 mov byte ptr [esi+0x8F8], cl
    c.edx = R32(0x922EC0u);  // 005B73FF mov edx, [0x00922EC0]
    W32(c.esi + 0x8FCu, c.edx);  // 005B7405 mov [esi+0x8FC], edx
    c.eax = R32(0x922EC0u);  // 005B740B mov eax, [0x00922EC0]
    W32(c.esi + 0x900u, c.eax);  // 005B7410 mov [esi+0x900], eax
    W32(c.esi + 0x904u, c.edi);  // 005B7416 mov [esi+0x904], edi
    W32(c.esi + 0x908u, c.edi);  // 005B741C mov [esi+0x908], edi
    W32(c.esi + 0x90Cu, c.edi);  // 005B7422 mov [esi+0x90C], edi
    W32(c.esi + 0x910u, c.edi);  // 005B7428 mov [esi+0x910], edi
    W32(c.esi + 0x914u, c.edi);  // 005B742E mov [esi+0x914], edi
    W32(c.esi + 0x918u, c.edi);  // 005B7434 mov [esi+0x918], edi
    c.edx = c.esp + 0xBu;  // 005B743A lea edx, [esp+0x0B]
    Push(c, c.edx);  // 005B743E push edx
    c.eax = c.esp + 0xFu;  // 005B743F lea eax, [esp+0x0F]
    c.ecx = c.esi + 0x91Cu;  // 005B7443 lea ecx, [esi+0x91C]
    Push(c, c.eax);  // 005B7449 push eax
    W8(c.esp + 0x20u, uint8_t(0xAu));  // 005B744A mov byte ptr [esp+0x20], 0x0A
    CallAt(c, 0x005B5D70, 0x005B7454);  // 005B744F call 0x005B5D70
    W32(c.esi + 0x944u, c.edi);  // 005B7454 mov [esi+0x944], edi
    W32(c.esi + 0x948u, c.edi);  // 005B745A mov [esi+0x948], edi
    W32(c.esi + 0x94Cu, c.edi);  // 005B7460 mov [esi+0x94C], edi
    LoadSS(c, 0, R32(0x922EB8u));  // 005B7466 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0x950u, c.xmm[0].u[0]);  // 005B746E movss [esi+0x950], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 005B7476 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0x954u, c.xmm[0].u[0]);  // 005B747E movss [esi+0x954], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 005B7486 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0x958u, c.xmm[0].u[0]);  // 005B748E movss [esi+0x958], xmm0
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005B7496 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x95Cu, uint8_t((c.ecx & 0xFF)));  // 005B749C mov byte ptr [esi+0x95C], cl
    c.edx = R32(0x922EC0u);  // 005B74A2 mov edx, [0x00922EC0]
    W32(c.esi + 0x960u, c.edx);  // 005B74A8 mov [esi+0x960], edx
    W32(c.esi + 0x964u, c.edi);  // 005B74AE mov [esi+0x964], edi
    W32(c.esi + 0x968u, c.edi);  // 005B74B4 mov [esi+0x968], edi
    W32(c.esi + 0x96Cu, c.edi);  // 005B74BA mov [esi+0x96C], edi
    c.eax = R32(0x922EC0u);  // 005B74C0 mov eax, [0x00922EC0]
    W32(c.esi + 0x970u, c.eax);  // 005B74C5 mov [esi+0x970], eax
    W32(c.esi + 0x974u, c.edi);  // 005B74CB mov [esi+0x974], edi
    W32(c.esi + 0x978u, c.edi);  // 005B74D1 mov [esi+0x978], edi
    W32(c.esi + 0x97Cu, c.edi);  // 005B74D7 mov [esi+0x97C], edi
    W32(c.esi + 0x980u, c.edi);  // 005B74DD mov [esi+0x980], edi
    W32(c.esi + 0x984u, c.edi);  // 005B74E3 mov [esi+0x984], edi
    W32(c.esi + 0x988u, c.edi);  // 005B74E9 mov [esi+0x988], edi
    c.ecx = R32(0x922EC0u);  // 005B74EF mov ecx, [0x00922EC0]
    W32(c.esi + 0x98Cu, c.ecx);  // 005B74F5 mov [esi+0x98C], ecx
    c.edx = R32(0x922EC0u);  // 005B74FB mov edx, [0x00922EC0]
    W32(c.esi + 0x990u, c.edx);  // 005B7501 mov [esi+0x990], edx
    c.eax = R32(0x922EC0u);  // 005B7507 mov eax, [0x00922EC0]
    W32(c.esi + 0x994u, c.eax);  // 005B750C mov [esi+0x994], eax
    W32(c.esi + 0x998u, c.edi);  // 005B7512 mov [esi+0x998], edi
    W32(c.esi + 0x99Cu, c.edi);  // 005B7518 mov [esi+0x99C], edi
    W32(c.esi + 0x9A0u, c.edi);  // 005B751E mov [esi+0x9A0], edi
    W32(c.esi + 0x9A4u, c.edi);  // 005B7524 mov [esi+0x9A4], edi
    W32(c.esi + 0x9A8u, c.edi);  // 005B752A mov [esi+0x9A8], edi
    W32(c.esi + 0x9ACu, c.edi);  // 005B7530 mov [esi+0x9AC], edi
    W32(c.esi + 0x9B0u, c.edi);  // 005B7536 mov [esi+0x9B0], edi
    W32(c.esi + 0x9B4u, c.edi);  // 005B753C mov [esi+0x9B4], edi
    W32(c.esi + 0x9B8u, c.edi);  // 005B7542 mov [esi+0x9B8], edi
    W32(c.esi + 0x9BCu, c.edi);  // 005B7548 mov [esi+0x9BC], edi
    W32(c.esi + 0x9C0u, c.edi);  // 005B754E mov [esi+0x9C0], edi
    W32(c.esi + 0x9C4u, c.edi);  // 005B7554 mov [esi+0x9C4], edi
    c.ecx = R32(0x922EC0u);  // 005B755A mov ecx, [0x00922EC0]
    W32(c.esi + 0x9C8u, c.ecx);  // 005B7560 mov [esi+0x9C8], ecx
    W32(c.esi + 0x9CCu, c.edi);  // 005B7566 mov [esi+0x9CC], edi
    c.edx = R32(0x922EC0u);  // 005B756C mov edx, [0x00922EC0]
    W32(c.esi + 0x9D0u, c.edx);  // 005B7572 mov [esi+0x9D0], edx
    W32(c.esi + 0x9D4u, c.edi);  // 005B7578 mov [esi+0x9D4], edi
    c.eax = R32(0x922EC0u);  // 005B757E mov eax, [0x00922EC0]
    W32(c.esi + 0x9D8u, c.eax);  // 005B7583 mov [esi+0x9D8], eax
    W32(c.esi + 0x9DCu, c.edi);  // 005B7589 mov [esi+0x9DC], edi
    W32(c.esi + 0x9E0u, c.edi);  // 005B758F mov [esi+0x9E0], edi
    W32(c.esi + 0x9E4u, c.edi);  // 005B7595 mov [esi+0x9E4], edi
    W32(c.esi + 0x9E8u, c.edi);  // 005B759B mov [esi+0x9E8], edi
    W32(c.esi + 0x9ECu, c.edi);  // 005B75A1 mov [esi+0x9EC], edi
    W32(c.esi + 0x9F0u, c.edi);  // 005B75A7 mov [esi+0x9F0], edi
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005B75AD mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0x9F4u, uint8_t((c.ecx & 0xFF)));  // 005B75B3 mov byte ptr [esi+0x9F4], cl
    c.edx = R32(0x922EC0u);  // 005B75B9 mov edx, [0x00922EC0]
    W32(c.esi + 0x9F8u, c.edx);  // 005B75BF mov [esi+0x9F8], edx
    W32(c.esi + 0x9FCu, c.edi);  // 005B75C5 mov [esi+0x9FC], edi
    W32(c.esi + 0xA00u, c.edi);  // 005B75CB mov [esi+0xA00], edi
    W32(c.esi + 0xA04u, c.edi);  // 005B75D1 mov [esi+0xA04], edi
    W32(c.esi + 0xA08u, c.edi);  // 005B75D7 mov [esi+0xA08], edi
    W32(c.esi + 0xA0Cu, c.edi);  // 005B75DD mov [esi+0xA0C], edi
    W32(c.esi + 0xA10u, c.edi);  // 005B75E3 mov [esi+0xA10], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005B75E9 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0xA14u, uint8_t((c.eax & 0xFF)));  // 005B75EE mov byte ptr [esi+0xA14], al
    W32(c.esi + 0xA18u, c.edi);  // 005B75F4 mov [esi+0xA18], edi
    c.ecx = R32(0x922EC0u);  // 005B75FA mov ecx, [0x00922EC0]
    W32(c.esi + 0xA1Cu, c.ecx);  // 005B7600 mov [esi+0xA1C], ecx
    W32(c.esi + 0xA20u, c.edi);  // 005B7606 mov [esi+0xA20], edi
    c.edx = R32(0x922EC0u);  // 005B760C mov edx, [0x00922EC0]
    W32(c.esi + 0xA24u, c.edx);  // 005B7612 mov [esi+0xA24], edx
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005B7618 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0xA28u, uint8_t((c.eax & 0xFF)));  // 005B761D mov byte ptr [esi+0xA28], al
    W32(c.esi + 0xA2Cu, c.edi);  // 005B7623 mov [esi+0xA2C], edi
    W32(c.esi + 0xA30u, c.edi);  // 005B7629 mov [esi+0xA30], edi
    W32(c.esi + 0xA34u, c.edi);  // 005B762F mov [esi+0xA34], edi
    W32(c.esi + 0xA38u, c.edi);  // 005B7635 mov [esi+0xA38], edi
    W32(c.esi + 0xA3Cu, c.edi);  // 005B763B mov [esi+0xA3C], edi
    W32(c.esi + 0xA40u, c.edi);  // 005B7641 mov [esi+0xA40], edi
    c.ecx = R32(0x922EC0u);  // 005B7647 mov ecx, [0x00922EC0]
    W32(c.esi + 0xA44u, c.ecx);  // 005B764D mov [esi+0xA44], ecx
    c.edx = R32(0x922EC0u);  // 005B7653 mov edx, [0x00922EC0]
    W32(c.esi + 0xA48u, c.edx);  // 005B7659 mov [esi+0xA48], edx
    W32(c.esi + 0xA4Cu, c.edi);  // 005B765F mov [esi+0xA4C], edi
    c.eax = R32(0x922EC0u);  // 005B7665 mov eax, [0x00922EC0]
    W32(c.esi + 0xA50u, c.eax);  // 005B766A mov [esi+0xA50], eax
    LoadSS(c, 0, R32(0x922EACu));  // 005B7670 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0xA54u, c.xmm[0].u[0]);  // 005B7678 movss [esi+0xA54], xmm0
    W32(c.esi + 0xA58u, c.edi);  // 005B7680 mov [esi+0xA58], edi
    W32(c.esi + 0xA5Cu, c.edi);  // 005B7686 mov [esi+0xA5C], edi
    W32(c.esi + 0xA60u, c.edi);  // 005B768C mov [esi+0xA60], edi
    W32(c.esi + 0xA64u, c.edi);  // 005B7692 mov [esi+0xA64], edi
    c.ecx = R32(0x922EC0u);  // 005B7698 mov ecx, [0x00922EC0]
    W32(c.esi + 0xA68u, c.ecx);  // 005B769E mov [esi+0xA68], ecx
    W32(c.esi + 0xA6Cu, c.edi);  // 005B76A4 mov [esi+0xA6C], edi
    c.edx = R32(0x922EC0u);  // 005B76AA mov edx, [0x00922EC0]
    W32(c.esi + 0xA70u, c.edx);  // 005B76B0 mov [esi+0xA70], edx
    LoadSS(c, 0, R32(0x922EACu));  // 005B76B6 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0xA74u, c.xmm[0].u[0]);  // 005B76BE movss [esi+0xA74], xmm0
    c.eax = R32(0x922EC0u);  // 005B76C6 mov eax, [0x00922EC0]
    W32(c.esi + 0xA78u, c.eax);  // 005B76CB mov [esi+0xA78], eax
    W32(c.esi + 0xA7Cu, c.edi);  // 005B76D1 mov [esi+0xA7C], edi
    W32(c.esi + 0xA80u, c.edi);  // 005B76D7 mov [esi+0xA80], edi
    c.ecx = R32(0x922EC0u);  // 005B76DD mov ecx, [0x00922EC0]
    W32(c.esi + 0xA84u, c.ecx);  // 005B76E3 mov [esi+0xA84], ecx
    c.edx = R32(0x922EC0u);  // 005B76E9 mov edx, [0x00922EC0]
    W32(c.esi + 0xA88u, c.edx);  // 005B76EF mov [esi+0xA88], edx
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005B76F5 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0xA8Cu, uint8_t((c.eax & 0xFF)));  // 005B76FA mov byte ptr [esi+0xA8C], al
    c.ecx = R32(0x922EC0u);  // 005B7700 mov ecx, [0x00922EC0]
    W32(c.esi + 0xA90u, c.ecx);  // 005B7706 mov [esi+0xA90], ecx
    W32(c.esi + 0xA94u, c.edi);  // 005B770C mov [esi+0xA94], edi
    W32(c.esi + 0xA98u, c.edi);  // 005B7712 mov [esi+0xA98], edi
    W32(c.esi + 0xA9Cu, c.edi);  // 005B7718 mov [esi+0xA9C], edi
    c.edx = R32(0x922EC0u);  // 005B771E mov edx, [0x00922EC0]
    W32(c.esi + 0xAA0u, c.edx);  // 005B7724 mov [esi+0xAA0], edx
    W32(c.esi + 0xAA4u, c.edi);  // 005B772A mov [esi+0xAA4], edi
    c.eax = R32(0x922EC0u);  // 005B7730 mov eax, [0x00922EC0]
    W32(c.esi + 0xAA8u, c.eax);  // 005B7735 mov [esi+0xAA8], eax
    c.ecx = R32(0x922EC0u);  // 005B773B mov ecx, [0x00922EC0]
    W32(c.esi + 0xAACu, c.ecx);  // 005B7741 mov [esi+0xAAC], ecx
    c.edx = R32(0x922EC0u);  // 005B7747 mov edx, [0x00922EC0]
    W32(c.esi + 0xAB0u, c.edx);  // 005B774D mov [esi+0xAB0], edx
    W32(c.esi + 0xAB4u, c.edi);  // 005B7753 mov [esi+0xAB4], edi
    W32(c.esi + 0xAB8u, c.edi);  // 005B7759 mov [esi+0xAB8], edi
    W32(c.esi + 0xABCu, c.edi);  // 005B775F mov [esi+0xABC], edi
    W32(c.esi + 0xAC0u, c.edi);  // 005B7765 mov [esi+0xAC0], edi
    W32(c.esi + 0xAC4u, c.edi);  // 005B776B mov [esi+0xAC4], edi
    W32(c.esi + 0xAC8u, c.edi);  // 005B7771 mov [esi+0xAC8], edi
    c.eax = R32(0x922EC0u);  // 005B7777 mov eax, [0x00922EC0]
    W32(c.esi + 0xACCu, c.eax);  // 005B777C mov [esi+0xACC], eax
    W32(c.esi + 0xAD0u, c.edi);  // 005B7782 mov [esi+0xAD0], edi
    W32(c.esi + 0xAD4u, c.edi);  // 005B7788 mov [esi+0xAD4], edi
    W32(c.esi + 0xAD8u, c.edi);  // 005B778E mov [esi+0xAD8], edi
    c.ecx = R32(0x922EC0u);  // 005B7794 mov ecx, [0x00922EC0]
    W32(c.esi + 0xADCu, c.ecx);  // 005B779A mov [esi+0xADC], ecx
    W32(c.esi + 0xAE0u, c.edi);  // 005B77A0 mov [esi+0xAE0], edi
    W32(c.esi + 0xAE4u, c.edi);  // 005B77A6 mov [esi+0xAE4], edi
    W32(c.esi + 0xAE8u, c.edi);  // 005B77AC mov [esi+0xAE8], edi
    W32(c.esi + 0xAECu, c.edi);  // 005B77B2 mov [esi+0xAEC], edi
    W32(c.esi + 0xAF0u, c.edi);  // 005B77B8 mov [esi+0xAF0], edi
    W32(c.esi + 0xAF4u, c.edi);  // 005B77BE mov [esi+0xAF4], edi
    W32(c.esi + 0xAF8u, c.edi);  // 005B77C4 mov [esi+0xAF8], edi
    W32(c.esi + 0xAFCu, c.edi);  // 005B77CA mov [esi+0xAFC], edi
    W32(c.esi + 0xB00u, c.edi);  // 005B77D0 mov [esi+0xB00], edi
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 005B77D6 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0xB04u, uint8_t((c.edx & 0xFF)));  // 005B77DC mov byte ptr [esi+0xB04], dl
    W32(c.esi + 0xB08u, c.edi);  // 005B77E2 mov [esi+0xB08], edi
    W32(c.esi + 0xB0Cu, c.edi);  // 005B77E8 mov [esi+0xB0C], edi
    W32(c.esi + 0xB10u, c.edi);  // 005B77EE mov [esi+0xB10], edi
    W32(c.esi + 0xB14u, c.edi);  // 005B77F4 mov [esi+0xB14], edi
    W32(c.esi + 0xB18u, c.edi);  // 005B77FA mov [esi+0xB18], edi
    W32(c.esi + 0xB1Cu, c.edi);  // 005B7800 mov [esi+0xB1C], edi
    W32(c.esi + 0xB20u, c.edi);  // 005B7806 mov [esi+0xB20], edi
    c.eax = R32(0x922EC0u);  // 005B780C mov eax, [0x00922EC0]
    W32(c.esi + 0xB24u, c.eax);  // 005B7811 mov [esi+0xB24], eax
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005B7817 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0xB28u, uint8_t((c.ecx & 0xFF)));  // 005B781D mov byte ptr [esi+0xB28], cl
    c.edx = R32(0x922EC0u);  // 005B7823 mov edx, [0x00922EC0]
    W32(c.esi + 0xB2Cu, c.edx);  // 005B7829 mov [esi+0xB2C], edx
    W32(c.esi + 0xB30u, c.edi);  // 005B782F mov [esi+0xB30], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005B7835 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0xB34u, uint8_t((c.eax & 0xFF)));  // 005B783A mov byte ptr [esi+0xB34], al
    W32(c.esi + 0xB38u, c.edi);  // 005B7840 mov [esi+0xB38], edi
    W32(c.esi + 0xB3Cu, c.edi);  // 005B7846 mov [esi+0xB3C], edi
    W32(c.esi + 0xB40u, c.edi);  // 005B784C mov [esi+0xB40], edi
    LoadSS(c, 0, R32(0x922EB8u));  // 005B7852 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0xB44u, c.xmm[0].u[0]);  // 005B785A movss [esi+0xB44], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 005B7862 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0xB48u, c.xmm[0].u[0]);  // 005B786A movss [esi+0xB48], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 005B7872 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi + 0xB4Cu, c.xmm[0].u[0]);  // 005B787A movss [esi+0xB4C], xmm0
    W32(c.esi + 0xB50u, c.edi);  // 005B7882 mov [esi+0xB50], edi
    W32(c.esi + 0xB54u, c.edi);  // 005B7888 mov [esi+0xB54], edi
    W32(c.esi + 0xB58u, c.edi);  // 005B788E mov [esi+0xB58], edi
    W32(c.esi + 0xB5Cu, c.edi);  // 005B7894 mov [esi+0xB5C], edi
    W32(c.esi + 0xB60u, c.edi);  // 005B789A mov [esi+0xB60], edi
    W32(c.esi + 0xB64u, c.edi);  // 005B78A0 mov [esi+0xB64], edi
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005B78A6 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0xB68u, uint8_t((c.ecx & 0xFF)));  // 005B78AC mov byte ptr [esi+0xB68], cl
    c.edx = R32(0x922EC0u);  // 005B78B2 mov edx, [0x00922EC0]
    W32(c.esi + 0xB6Cu, c.edx);  // 005B78B8 mov [esi+0xB6C], edx
    LoadSS(c, 0, R32(0x922EACu));  // 005B78BE movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0xB70u, c.xmm[0].u[0]);  // 005B78C6 movss [esi+0xB70], xmm0
    W32(c.esi + 0xB74u, c.edi);  // 005B78CE mov [esi+0xB74], edi
    W32(c.esi + 0xB78u, c.edi);  // 005B78D4 mov [esi+0xB78], edi
    W32(c.esi + 0xB7Cu, c.edi);  // 005B78DA mov [esi+0xB7C], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005B78E0 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0xB80u, uint8_t((c.eax & 0xFF)));  // 005B78E5 mov byte ptr [esi+0xB80], al
    c.ecx = R32(0x922EC0u);  // 005B78EB mov ecx, [0x00922EC0]
    W32(c.esi + 0xB84u, c.ecx);  // 005B78F1 mov [esi+0xB84], ecx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 005B78F7 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0xB88u, uint8_t((c.edx & 0xFF)));  // 005B78FD mov byte ptr [esi+0xB88], dl
    c.eax = R32(0x922EC0u);  // 005B7903 mov eax, [0x00922EC0]
    W32(c.esi + 0xB8Cu, c.eax);  // 005B7908 mov [esi+0xB8C], eax
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005B790E mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0xB90u, uint8_t((c.ecx & 0xFF)));  // 005B7914 mov byte ptr [esi+0xB90], cl
    W32(c.esi + 0xB94u, c.edi);  // 005B791A mov [esi+0xB94], edi
    W32(c.esi + 0xB98u, c.edi);  // 005B7920 mov [esi+0xB98], edi
    W32(c.esi + 0xB9Cu, c.edi);  // 005B7926 mov [esi+0xB9C], edi
    W32(c.esi + 0xBA0u, c.edi);  // 005B792C mov [esi+0xBA0], edi
    W32(c.esi + 0xBA4u, c.edi);  // 005B7932 mov [esi+0xBA4], edi
    c.edx = R32(0x922EC0u);  // 005B7938 mov edx, [0x00922EC0]
    W32(c.esi + 0xBA8u, c.edx);  // 005B793E mov [esi+0xBA8], edx
    c.eax = R32(0x922EC0u);  // 005B7944 mov eax, [0x00922EC0]
    W32(c.esi + 0xBACu, c.eax);  // 005B7949 mov [esi+0xBAC], eax
    LoadSS(c, 0, R32(0x922EACu));  // 005B794F movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0xBB0u, c.xmm[0].u[0]);  // 005B7957 movss [esi+0xBB0], xmm0
    LoadSS(c, 0, R32(0x922EACu));  // 005B795F movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0xBB4u, c.xmm[0].u[0]);  // 005B7967 movss [esi+0xBB4], xmm0
    LoadSS(c, 0, R32(0x922EACu));  // 005B796F movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0xBB8u, c.xmm[0].u[0]);  // 005B7977 movss [esi+0xBB8], xmm0
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005B797F mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0xBBCu, uint8_t((c.ecx & 0xFF)));  // 005B7985 mov byte ptr [esi+0xBBC], cl
    W32(c.esi + 0xBC0u, c.edi);  // 005B798B mov [esi+0xBC0], edi
    W32(c.esi + 0xBC4u, c.edi);  // 005B7991 mov [esi+0xBC4], edi
    W32(c.esi + 0xBC8u, c.edi);  // 005B7997 mov [esi+0xBC8], edi
    W32(c.esi + 0xBCCu, c.edi);  // 005B799D mov [esi+0xBCC], edi
    W32(c.esi + 0xBD0u, c.edi);  // 005B79A3 mov [esi+0xBD0], edi
    W32(c.esi + 0xBD4u, c.edi);  // 005B79A9 mov [esi+0xBD4], edi
    c.edx = R32(0x922EC0u);  // 005B79AF mov edx, [0x00922EC0]
    W32(c.esi + 0xBD8u, c.edx);  // 005B79B5 mov [esi+0xBD8], edx
    c.eax = c.esp + 0xBu;  // 005B79BB lea eax, [esp+0x0B]
    Push(c, c.eax);  // 005B79BF push eax
    c.edx = c.esp + 0xFu;  // 005B79C0 lea edx, [esp+0x0F]
    c.ecx = c.esi + 0xBE0u;  // 005B79C4 lea ecx, [esi+0xBE0]
    Push(c, c.edx);  // 005B79CA push edx
    W8(c.esp + 0x20u, uint8_t(0x29u));  // 005B79CB mov byte ptr [esp+0x20], 0x29
    W32(c.esi + 0xBDCu, c.edi);  // 005B79D0 mov [esi+0xBDC], edi
    CallAt(c, 0x005B5DF0, 0x005B79DB);  // 005B79D6 call 0x005B5DF0
    c.eax = R32(0x922EC0u);  // 005B79DB mov eax, [0x00922EC0]
    W32(c.esi + 0xC08u, c.eax);  // 005B79E0 mov [esi+0xC08], eax
    W32(c.esi + 0xC0Cu, c.edi);  // 005B79E6 mov [esi+0xC0C], edi
    W32(c.esi + 0xC10u, c.edi);  // 005B79EC mov [esi+0xC10], edi
    W32(c.esi + 0xC14u, c.edi);  // 005B79F2 mov [esi+0xC14], edi
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005B79F8 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0xC18u, uint8_t((c.ecx & 0xFF)));  // 005B79FE mov byte ptr [esi+0xC18], cl
    LoadSS(c, 0, R32(0x922EACu));  // 005B7A04 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0xC1Cu, c.xmm[0].u[0]);  // 005B7A0C movss [esi+0xC1C], xmm0
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 005B7A14 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0xC20u, uint8_t((c.edx & 0xFF)));  // 005B7A1A mov byte ptr [esi+0xC20], dl
    c.eax = R32(0x922EC0u);  // 005B7A20 mov eax, [0x00922EC0]
    W32(c.esi + 0xC24u, c.eax);  // 005B7A25 mov [esi+0xC24], eax
    W32(c.esi + 0xC28u, c.edi);  // 005B7A2B mov [esi+0xC28], edi
    W32(c.esi + 0xC2Cu, c.edi);  // 005B7A31 mov [esi+0xC2C], edi
    W32(c.esi + 0xC30u, c.edi);  // 005B7A37 mov [esi+0xC30], edi
    W32(c.esi + 0xC34u, c.edi);  // 005B7A3D mov [esi+0xC34], edi
    W32(c.esi + 0xC38u, c.edi);  // 005B7A43 mov [esi+0xC38], edi
    W32(c.esi + 0xC3Cu, c.edi);  // 005B7A49 mov [esi+0xC3C], edi
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005B7A4F mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0xC40u, uint8_t((c.ecx & 0xFF)));  // 005B7A55 mov byte ptr [esi+0xC40], cl
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 005B7A5B mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0xC41u, uint8_t((c.edx & 0xFF)));  // 005B7A61 mov byte ptr [esi+0xC41], dl
    W32(c.esi + 0xC44u, c.edi);  // 005B7A67 mov [esi+0xC44], edi
    W32(c.esi + 0xC48u, c.edi);  // 005B7A6D mov [esi+0xC48], edi
    W32(c.esi + 0xC4Cu, c.edi);  // 005B7A73 mov [esi+0xC4C], edi
    c.eax = R32(0x922EC0u);  // 005B7A79 mov eax, [0x00922EC0]
    W32(c.esi + 0xC50u, c.eax);  // 005B7A7E mov [esi+0xC50], eax
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005B7A84 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0xC54u, uint8_t((c.ecx & 0xFF)));  // 005B7A8A mov byte ptr [esi+0xC54], cl
    W32(c.esi + 0xC58u, c.edi);  // 005B7A90 mov [esi+0xC58], edi
    c.edx = R32(0x922EC0u);  // 005B7A96 mov edx, [0x00922EC0]
    W32(c.esi + 0xC5Cu, c.edx);  // 005B7A9C mov [esi+0xC5C], edx
    W32(c.esi + 0xC60u, c.edi);  // 005B7AA2 mov [esi+0xC60], edi
    W32(c.esi + 0xC64u, c.edi);  // 005B7AA8 mov [esi+0xC64], edi
    W32(c.esi + 0xC68u, c.edi);  // 005B7AAE mov [esi+0xC68], edi
    c.eax = R32(0x922EC0u);  // 005B7AB4 mov eax, [0x00922EC0]
    W32(c.esi + 0xC6Cu, c.eax);  // 005B7AB9 mov [esi+0xC6C], eax
    c.ecx = R32(0x922EC0u);  // 005B7ABF mov ecx, [0x00922EC0]
    W32(c.esi + 0xC70u, c.ecx);  // 005B7AC5 mov [esi+0xC70], ecx
    c.edx = R32(0x922EC0u);  // 005B7ACB mov edx, [0x00922EC0]
    W32(c.esi + 0xC74u, c.edx);  // 005B7AD1 mov [esi+0xC74], edx
    c.eax = R32(0x922EC0u);  // 005B7AD7 mov eax, [0x00922EC0]
    W32(c.esi + 0xC78u, c.eax);  // 005B7ADC mov [esi+0xC78], eax
    c.ecx = R32(0x922EC0u);  // 005B7AE2 mov ecx, [0x00922EC0]
    W32(c.esi + 0xC7Cu, c.ecx);  // 005B7AE8 mov [esi+0xC7C], ecx
    LoadSS(c, 0, R32(0x922EACu));  // 005B7AEE movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0xC80u, c.xmm[0].u[0]);  // 005B7AF6 movss [esi+0xC80], xmm0
    W32(c.esi + 0xC84u, c.edi);  // 005B7AFE mov [esi+0xC84], edi
    W32(c.esi + 0xC88u, c.edi);  // 005B7B04 mov [esi+0xC88], edi
    W32(c.esi + 0xC8Cu, c.edi);  // 005B7B0A mov [esi+0xC8C], edi
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 005B7B10 mov dl, byte ptr [0x00922ED0]
    W8(c.esi + 0xC90u, uint8_t((c.edx & 0xFF)));  // 005B7B16 mov byte ptr [esi+0xC90], dl
    W32(c.esi + 0xC94u, c.edi);  // 005B7B1C mov [esi+0xC94], edi
    W32(c.esi + 0xC98u, c.edi);  // 005B7B22 mov [esi+0xC98], edi
    W32(c.esi + 0xC9Cu, c.edi);  // 005B7B28 mov [esi+0xC9C], edi
    c.eax = R32(0x922EC0u);  // 005B7B2E mov eax, [0x00922EC0]
    c.edx = c.esp + 0xBu;  // 005B7B33 lea edx, [esp+0x0B]
    W32(c.esi + 0xCA0u, c.eax);  // 005B7B37 mov [esi+0xCA0], eax
    Push(c, c.edx);  // 005B7B3D push edx
    c.eax = c.esp + 0xFu;  // 005B7B3E lea eax, [esp+0x0F]
    c.ecx = c.esi + 0xCA4u;  // 005B7B42 lea ecx, [esi+0xCA4]
    Push(c, c.eax);  // 005B7B48 push eax
    W8(c.esp + 0x20u, uint8_t(0x31u));  // 005B7B49 mov byte ptr [esp+0x20], 0x31
    CallAt(c, 0x005B5DF0, 0x005B7B53);  // 005B7B4E call 0x005B5DF0
    c.ecx = R32(0x922EC0u);  // 005B7B53 mov ecx, [0x00922EC0]
    W32(c.esi + 0xCCCu, c.ecx);  // 005B7B59 mov [esi+0xCCC], ecx
    c.edx = R32(0x922EC0u);  // 005B7B5F mov edx, [0x00922EC0]
    W32(c.esi + 0xCD0u, c.edx);  // 005B7B65 mov [esi+0xCD0], edx
    W32(c.esi + 0xCD4u, c.edi);  // 005B7B6B mov [esi+0xCD4], edi
    W32(c.esi + 0xCD8u, c.edi);  // 005B7B71 mov [esi+0xCD8], edi
    W32(c.esi + 0xCDCu, c.edi);  // 005B7B77 mov [esi+0xCDC], edi
    W32(c.esi + 0xCE0u, c.edi);  // 005B7B7D mov [esi+0xCE0], edi
    W32(c.esi + 0xCE4u, c.edi);  // 005B7B83 mov [esi+0xCE4], edi
    c.eax = R32(0x922EC0u);  // 005B7B89 mov eax, [0x00922EC0]
    W32(c.esi + 0xCE8u, c.eax);  // 005B7B8E mov [esi+0xCE8], eax
    W32(c.esi + 0xCECu, c.edi);  // 005B7B94 mov [esi+0xCEC], edi
    W32(c.esi + 0xCF0u, c.edi);  // 005B7B9A mov [esi+0xCF0], edi
    W32(c.esi + 0xCF4u, c.edi);  // 005B7BA0 mov [esi+0xCF4], edi
    c.ecx = R32(0x922EC0u);  // 005B7BA6 mov ecx, [0x00922EC0]
    W32(c.esi + 0xCF8u, c.ecx);  // 005B7BAC mov [esi+0xCF8], ecx
    W32(c.esi + 0xCFCu, c.edi);  // 005B7BB2 mov [esi+0xCFC], edi
    W32(c.esi + 0xD00u, c.edi);  // 005B7BB8 mov [esi+0xD00], edi
    W32(c.esi + 0xD04u, c.edi);  // 005B7BBE mov [esi+0xD04], edi
    Push(c, c.edi);  // 005B7BC4 push edi
    c.ecx = c.esi + 0xD08u;  // 005B7BC5 lea ecx, [esi+0xD08]
    W8(c.esp + 0x1Cu, uint8_t(0x35u));  // 005B7BCB mov byte ptr [esp+0x1C], 0x35
    CallAt(c, 0x0011D5D0, 0x005B7BD5);  // 005B7BD0 call 0x0011D5D0
    W32(c.esi + 0xD0Cu, c.edi);  // 005B7BD5 mov [esi+0xD0C], edi
    W32(c.esi + 0xD10u, c.edi);  // 005B7BDB mov [esi+0xD10], edi
    W32(c.esi + 0xD14u, c.edi);  // 005B7BE1 mov [esi+0xD14], edi
    c.edx = R32(0x922EC0u);  // 005B7BE7 mov edx, [0x00922EC0]
    W32(c.esi + 0xD18u, c.edx);  // 005B7BED mov [esi+0xD18], edx
    c.eax = R32(0x922EC0u);  // 005B7BF3 mov eax, [0x00922EC0]
    W32(c.esi + 0xD1Cu, c.eax);  // 005B7BF8 mov [esi+0xD1C], eax
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005B7BFE mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0xD20u, uint8_t((c.ecx & 0xFF)));  // 005B7C04 mov byte ptr [esi+0xD20], cl
    c.edx = R32(0x922EC0u);  // 005B7C0A mov edx, [0x00922EC0]
    W32(c.esi + 0xD24u, c.edx);  // 005B7C10 mov [esi+0xD24], edx
    W32(c.esi + 0xD28u, c.edi);  // 005B7C16 mov [esi+0xD28], edi
    W32(c.esi + 0xD2Cu, c.edi);  // 005B7C1C mov [esi+0xD2C], edi
    W32(c.esi + 0xD30u, c.edi);  // 005B7C22 mov [esi+0xD30], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005B7C28 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0xD34u, uint8_t((c.eax & 0xFF)));  // 005B7C2D mov byte ptr [esi+0xD34], al
    LoadSS(c, 0, R32(0x922EACu));  // 005B7C33 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esi + 0xD38u, c.xmm[0].u[0]);  // 005B7C3B movss [esi+0xD38], xmm0
    c.ecx = R32(0x922EC0u);  // 005B7C43 mov ecx, [0x00922EC0]
    W32(c.esi + 0xD3Cu, c.ecx);  // 005B7C49 mov [esi+0xD3C], ecx
    W32(c.esi + 0xD40u, c.edi);  // 005B7C4F mov [esi+0xD40], edi
    W32(c.esi + 0xD44u, c.edi);  // 005B7C55 mov [esi+0xD44], edi
    W32(c.esi + 0xD48u, c.edi);  // 005B7C5B mov [esi+0xD48], edi
    c.edx = R32(0x922EC0u);  // 005B7C61 mov edx, [0x00922EC0]
    W32(c.esi + 0xD4Cu, c.edx);  // 005B7C67 mov [esi+0xD4C], edx
    c.eax = R32(0x922EC0u);  // 005B7C6D mov eax, [0x00922EC0]
    c.edx = c.esp + 0xBu;  // 005B7C72 lea edx, [esp+0x0B]
    W32(c.esi + 0xD50u, c.eax);  // 005B7C76 mov [esi+0xD50], eax
    Push(c, c.edx);  // 005B7C7C push edx
    c.eax = c.esp + 0xFu;  // 005B7C7D lea eax, [esp+0x0F]
    c.ecx = c.esi + 0xD54u;  // 005B7C81 lea ecx, [esi+0xD54]
    Push(c, c.eax);  // 005B7C87 push eax
    W8(c.esp + 0x20u, uint8_t(0x39u));  // 005B7C88 mov byte ptr [esp+0x20], 0x39
    CallAt(c, 0x005B5DF0, 0x005B7C92);  // 005B7C8D call 0x005B5DF0
    Push(c, c.edi);  // 005B7C92 push edi
    c.ecx = c.esi + 0xD80u;  // 005B7C93 lea ecx, [esi+0xD80]
    W8(c.esp + 0x1Cu, uint8_t(0x3Au));  // 005B7C99 mov byte ptr [esp+0x1C], 0x3A
    W32(c.esi + 0xD7Cu, c.edi);  // 005B7C9E mov [esi+0xD7C], edi
    CallAt(c, 0x0011D5D0, 0x005B7CA9);  // 005B7CA4 call 0x0011D5D0
    W32(c.esi + 0xD84u, c.edi);  // 005B7CA9 mov [esi+0xD84], edi
    W32(c.esi + 0xD88u, c.edi);  // 005B7CAF mov [esi+0xD88], edi
    W32(c.esi + 0xD8Cu, c.edi);  // 005B7CB5 mov [esi+0xD8C], edi
    W32(c.esi + 0xD90u, c.edi);  // 005B7CBB mov [esi+0xD90], edi
    W32(c.esi + 0xD94u, c.edi);  // 005B7CC1 mov [esi+0xD94], edi
    W32(c.esi + 0xD98u, c.edi);  // 005B7CC7 mov [esi+0xD98], edi
    c.ecx = R32(0x922EC0u);  // 005B7CCD mov ecx, [0x00922EC0]
    W32(c.esi + 0xD9Cu, c.ecx);  // 005B7CD3 mov [esi+0xD9C], ecx
    c.edx = R32(0x922EC0u);  // 005B7CD9 mov edx, [0x00922EC0]
    W32(c.esi + 0xDA0u, c.edx);  // 005B7CDF mov [esi+0xDA0], edx
    W32(c.esi + 0xDA4u, c.edi);  // 005B7CE5 mov [esi+0xDA4], edi
    W32(c.esi + 0xDA8u, c.edi);  // 005B7CEB mov [esi+0xDA8], edi
    W32(c.esi + 0xDACu, c.edi);  // 005B7CF1 mov [esi+0xDAC], edi
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005B7CF7 mov al, byte ptr [0x00922ED0]
    W8(c.esi + 0xDB0u, uint8_t((c.eax & 0xFF)));  // 005B7CFC mov byte ptr [esi+0xDB0], al
    W32(c.esi + 0xDB4u, c.edi);  // 005B7D02 mov [esi+0xDB4], edi
    W32(c.esi + 0xDB8u, c.edi);  // 005B7D08 mov [esi+0xDB8], edi
    W32(c.esi + 0xDBCu, c.edi);  // 005B7D0E mov [esi+0xDBC], edi
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005B7D14 mov cl, byte ptr [0x00922ED0]
    W8(c.esi + 0xDC0u, uint8_t((c.ecx & 0xFF)));  // 005B7D1A mov byte ptr [esi+0xDC0], cl
    c.edx = R32(0x922EC0u);  // 005B7D20 mov edx, [0x00922EC0]
    c.ecx = R32(c.esp + 0x10u);  // 005B7D26 mov ecx, [esp+0x10]
    W32(c.esi + 0xDC4u, c.edx);  // 005B7D2A mov [esi+0xDC4], edx
    W32(c.esi + 0xDC8u, c.edi);  // 005B7D30 mov [esi+0xDC8], edi
    W32(c.esi + 0xDCCu, c.edi);  // 005B7D36 mov [esi+0xDCC], edi
    W32(c.esi + 0xDD0u, c.edi);  // 005B7D3C mov [esi+0xDD0], edi
    c.eax = R32(0x922EC0u);  // 005B7D42 mov eax, [0x00922EC0]
    W32(c.esi + 0xDD4u, c.eax);  // 005B7D47 mov [esi+0xDD4], eax
    W32(c.esi + 0xDD8u, c.edi);  // 005B7D4D mov [esi+0xDD8], edi
    W32(c.esi + 0xDDCu, c.edi);  // 005B7D53 mov [esi+0xDDC], edi
    W32(c.esi + 0xDE0u, c.edi);  // 005B7D59 mov [esi+0xDE0], edi
    W32(c.esi + 0xDE4u, c.edi);  // 005B7D5F mov [esi+0xDE4], edi
    W32(c.esi + 0xDE8u, c.edi);  // 005B7D65 mov [esi+0xDE8], edi
    W32(c.esi + 0xDECu, c.edi);  // 005B7D6B mov [esi+0xDEC], edi
    W32(c.esi + 0xDF0u, c.edi);  // 005B7D71 mov [esi+0xDF0], edi
    c.edi = Pop(c);  // 005B7D77 pop edi
    c.eax = c.esi;  // 005B7D78 mov eax, esi
    c.esi = Pop(c);  // 005B7D7A pop esi
    W32(c.fs_base, c.ecx);  // 005B7D7B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 005B7D82 add esp, 0x14
    return Ret(c);  // 005B7D85 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005838F0) { decomp::BroLvl_liberator_SetupBombTargets(ctx); }
DECOMP_FUNC(00593830) { decomp::BroLvl_liberator_IntroDialogue(ctx); }
DECOMP_FUNC(005A06C0) { decomp::BroLvl_liberator_SpawnConvoyPlanes(ctx); }
DECOMP_FUNC(005A8359) { decomp::BroLvl_libeator_BomberCrewNames(ctx); }
DECOMP_FUNC(005B7270) { decomp::BroLvl_libeator_Level_Ctor(ctx); }
