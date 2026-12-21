// script / GELA mission section, agent 2 round 45: gela level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_gela_Start_DukwPropBoat_Etc (005FC080): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_gela_Event0WaterMortars, BroLvl_gela_Event2Mortars, BroLvl_gela_Event3MgHideTrigger_5C9AF0, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_gela_Event3MgHideTrigger_5C9DA0, Scr_StartThread_ent_GELA_2 ("pos_event00_muz_flash"), the script interface's GScr_GetEntArray ("pos_event01_prop_vehc_start_checkpoint_"), DynArray_Resize, the script interface's GScr_GetEntArray ("pos_event01_prop_vehc_end_"), DynArray_Resize, Scr_Wait, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, BroLvl_gela_SpawnEvent02Drones, Scr_Free (2 times); threads of BroLvl_gela_DukwPropBoat, BroLvl_gela_HigginsPropBoat, BroLvl_gela_SpawnDukwPropCovered_2, BroLvl_gela_SpawnHigginsProp_2; in an SEH frame, its script strings released
void BroLvl_gela_Start_DukwPropBoat_Etc(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005FC080 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005FC086 push 0xFFFFFFFF
    Push(c, 0x352AEFu);  // 005FC088 push 0x352AEF
    Push(c, c.eax);  // 005FC08D push eax
    c.eax = R32(0x921EBCu);  // 005FC08E mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005FC093 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 005FC09A sub esp, 0x2C
    Push(c, c.ebx);  // 005FC09D push ebx
    Push(c, c.ebp);  // 005FC09E push ebp
    c.ebp = 0u;  // 005FC09F xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    Push(c, c.esi);  // 005FC0A3 push esi
    Push(c, c.edi);  // 005FC0A4 push edi
    if (ua != ub) {  // 005FC0A5 jz 0x005FC0AC
        c.eax = c.eax + 0x4u;  // 005FC0A7 add eax, 0x04
        goto loc_005FC0AE;  // 005FC0AA jmp 0x005FC0AE
    }
    c.eax = 0u;  // 005FC0AC xor eax, eax
loc_005FC0AE:
    c.esi = R32(c.eax);  // 005FC0AE mov esi, [eax]
    Push(c, 0xCu);  // 005FC0B0 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FC0B8);  // 005FC0B2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FC0B8 add esp, 0x04
    if (c.eax != c.ebp) {  // 005FC0BD jz 0x005FC0D1
        W32(c.eax, 0x7F5BA0u);  // 005FC0BF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E70F0u);  // 005FC0C5 mov dword ptr [eax+0x04], 0x5E70F0
        W32(c.eax + 0x8u, c.esi);  // 005FC0CC mov [eax+0x08], esi
        goto loc_005FC0D3;  // 005FC0CF jmp 0x005FC0D3
    }
    c.eax = 0u;  // 005FC0D1 xor eax, eax
loc_005FC0D3:
    Push(c, c.ebp);  // 005FC0D3 push ebp
    Push(c, c.eax);  // 005FC0D4 push eax
    Push(c, c.esi);  // 005FC0D5 push esi
    Push(c, c.ebp);  // 005FC0D6 push ebp
    Push(c, c.ebp);  // 005FC0D7 push ebp
    Push(c, c.ebp);  // 005FC0D8 push ebp
    CallAt(c, R32(0x92216Cu), 0x005FC0DF);  // 005FC0D9 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FC0DF mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FC0E4 add esp, 0x18
    if (c.eax != c.ebp) {  // 005FC0E9 jz 0x005FC0F0
        c.eax = c.eax + 0x4u;  // 005FC0EB add eax, 0x04
        goto loc_005FC0F2;  // 005FC0EE jmp 0x005FC0F2
    }
    c.eax = 0u;  // 005FC0F0 xor eax, eax
loc_005FC0F2:
    LoadSS(c, 0, R32(0x83EB20u));  // 005FC0F2 movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 005FC0FA mov esi, [eax]
    Push(c, 0x10u);  // 005FC0FC push 0x10
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FC0FE movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x005FC10A);  // 005FC104 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FC10A add esp, 0x04
    if (c.eax != c.ebp) {  // 005FC10F jz 0x005FC12A
        c.ecx = R32(c.esp + 0x10u);  // 005FC111 mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4A70u);  // 005FC115 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x5C8DD0u);  // 005FC11B mov dword ptr [eax+0x04], 0x5C8DD0
        W32(c.eax + 0x8u, c.esi);  // 005FC122 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 005FC125 mov [eax+0x0C], ecx
        goto loc_005FC12C;  // 005FC128 jmp 0x005FC12C
    }
    c.eax = 0u;  // 005FC12A xor eax, eax
loc_005FC12C:
    Push(c, c.ebp);  // 005FC12C push ebp
    Push(c, c.eax);  // 005FC12D push eax
    Push(c, c.esi);  // 005FC12E push esi
    Push(c, c.ebp);  // 005FC12F push ebp
    Push(c, c.ebp);  // 005FC130 push ebp
    Push(c, c.ebp);  // 005FC131 push ebp
    CallAt(c, R32(0x92216Cu), 0x005FC138);  // 005FC132 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FC138 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FC13D add esp, 0x18
    if (c.eax != c.ebp) {  // 005FC142 jz 0x005FC149
        c.eax = c.eax + 0x4u;  // 005FC144 add eax, 0x04
        goto loc_005FC14B;  // 005FC147 jmp 0x005FC14B
    }
    c.eax = 0u;  // 005FC149 xor eax, eax
loc_005FC14B:
    LoadSS(c, 0, R32(0x83ECD0u));  // 005FC14B movss xmm0, dword ptr [0x0083ECD0]
    c.esi = R32(c.eax);  // 005FC153 mov esi, [eax]
    Push(c, 0x18u);  // 005FC155 push 0x18
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FC157 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x005FC163);  // 005FC15D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FC163 add esp, 0x04
    if (c.eax != c.ebp) {  // 005FC168 jz 0x005FC191
        c.edx = R32(c.esp + 0x10u);  // 005FC16A mov edx, [esp+0x10]
        W32(c.eax, 0x8023D4u);  // 005FC16E mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x5D6C00u);  // 005FC174 mov dword ptr [eax+0x04], 0x5D6C00
        W32(c.eax + 0x8u, c.esi);  // 005FC17B mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x3u);  // 005FC17E mov dword ptr [eax+0x0C], 0x03
        W32(c.eax + 0x10u, 0x7u);  // 005FC185 mov dword ptr [eax+0x10], 0x07
        W32(c.eax + 0x14u, c.edx);  // 005FC18C mov [eax+0x14], edx
        goto loc_005FC193;  // 005FC18F jmp 0x005FC193
    }
    c.eax = 0u;  // 005FC191 xor eax, eax
loc_005FC193:
    Push(c, c.ebp);  // 005FC193 push ebp
    Push(c, c.eax);  // 005FC194 push eax
    Push(c, c.esi);  // 005FC195 push esi
    Push(c, c.ebp);  // 005FC196 push ebp
    Push(c, c.ebp);  // 005FC197 push ebp
    Push(c, c.ebp);  // 005FC198 push ebp
    CallAt(c, R32(0x92216Cu), 0x005FC19F);  // 005FC199 call [0x0092216C]
    LoadSS(c, 0, R32(0x83ECCCu));  // 005FC19F movss xmm0, dword ptr [0x0083ECCC]
    c.esp = c.esp + 0x14u;  // 005FC1A7 add esp, 0x14
    c.eax = c.esp;  // 005FC1AA mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005FC1AC mov [esp+0x18], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005FC1B0 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83ECD0u));  // 005FC1B4 movss xmm0, dword ptr [0x0083ECD0]
    Push(c, c.ecx);  // 005FC1BC push ecx
    c.eax = c.esp;  // 005FC1BD mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005FC1BF mov [esp+0x1C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005FC1C3 movss [eax], xmm0
    CallAt(c, 0x005E7720, 0x005FC1CC);  // 005FC1C7 call 0x005E7720
    LoadSS(c, 0, R32(0x83EC9Cu));  // 005FC1CC movss xmm0, dword ptr [0x0083EC9C]
    c.esp = c.esp + 0x4u;  // 005FC1D4 add esp, 0x04
    c.eax = c.esp;  // 005FC1D7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005FC1D9 mov [esp+0x18], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005FC1DD movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EAF4u));  // 005FC1E1 movss xmm0, dword ptr [0x0083EAF4]
    Push(c, c.ecx);  // 005FC1E9 push ecx
    c.eax = c.esp;  // 005FC1EA mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005FC1EC mov [esp+0x1C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005FC1F0 movss [eax], xmm0
    CallAt(c, 0x005E7A60, 0x005FC1F9);  // 005FC1F4 call 0x005E7A60
    c.esp = c.esp + 0x8u;  // 005FC1F9 add esp, 0x08
    CallAt(c, 0x005C9AF0, 0x005FC201);  // 005FC1FC call 0x005C9AF0
    c.eax = R32(0x921EBCu);  // 005FC201 mov eax, [0x00921EBC]
    if (c.eax != c.ebp) {  // 005FC208 jz 0x005FC20F
        c.eax = c.eax + 0x4u;  // 005FC20A add eax, 0x04
        goto loc_005FC211;  // 005FC20D jmp 0x005FC211
    }
    c.eax = 0u;  // 005FC20F xor eax, eax
loc_005FC211:
    c.esi = R32(c.eax);  // 005FC211 mov esi, [eax]
    Push(c, 0xCu);  // 005FC213 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FC21B);  // 005FC215 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FC21B add esp, 0x04
    if (c.eax != c.ebp) {  // 005FC220 jz 0x005FC234
        W32(c.eax, 0x7F5BA0u);  // 005FC222 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D7610u);  // 005FC228 mov dword ptr [eax+0x04], 0x5D7610
        W32(c.eax + 0x8u, c.esi);  // 005FC22F mov [eax+0x08], esi
        goto loc_005FC236;  // 005FC232 jmp 0x005FC236
    }
    c.eax = 0u;  // 005FC234 xor eax, eax
loc_005FC236:
    Push(c, c.ebp);  // 005FC236 push ebp
    Push(c, c.eax);  // 005FC237 push eax
    Push(c, c.esi);  // 005FC238 push esi
    Push(c, c.ebp);  // 005FC239 push ebp
    Push(c, c.ebp);  // 005FC23A push ebp
    Push(c, c.ebp);  // 005FC23B push ebp
    CallAt(c, R32(0x92216Cu), 0x005FC242);  // 005FC23C call [0x0092216C]
    CallAt(c, 0x005C9DA0, 0x005FC247);  // 005FC242 call 0x005C9DA0
    c.esp = c.esp + 0x14u;  // 005FC247 add esp, 0x14
    c.ecx = c.esp;  // 005FC24A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005FC24C mov [esp+0x18], esp
    Push(c, 0x80D890u);  // 005FC250 push 0x80D890
    CallAt(c, 0x0011EB50, 0x005FC25A);  // 005FC255 call 0x0011EB50
    CallAt(c, 0x005C8EF0, 0x005FC25F);  // 005FC25A call 0x005C8EF0
    c.esp = c.esp + 0x4u;  // 005FC25F add esp, 0x04
    W32(c.esp + 0x18u, c.ebp);  // 005FC262 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 005FC266 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 005FC26A mov [esp+0x20], ebp
    W32(c.esp + 0x44u, c.ebp);  // 005FC26E mov [esp+0x44], ebp
    W32(c.esp + 0x24u, c.ebp);  // 005FC272 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 005FC276 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 005FC27A mov [esp+0x2C], ebp
    c.ebx = 0x1u;  // 005FC27E mov ebx, 0x01
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 005FC283 mov byte ptr [esp+0x44], bl
    c.esi = 0u;  // 005FC287 xor esi, esi
    c.esp = c.esp;  // 005FC289 lea esp, [esp]
loc_005FC290:
    Push(c, c.esi);  // 005FC290 push esi
    c.eax = c.esp + 0x14u;  // 005FC291 lea eax, [esp+0x14]
    Push(c, 0x80D868u);  // 005FC295 push 0x80D868
    Push(c, c.eax);  // 005FC29A push eax
    CallAt(c, 0x0011A7D0, 0x005FC2A0);  // 005FC29B call 0x0011A7D0
    Push(c, 0x0u);  // 005FC2A0 push 0x00
    Push(c, 0x0u);  // 005FC2A2 push 0x00
    Push(c, 0x0u);  // 005FC2A4 push 0x00
    Push(c, 0xD786B4Cu);  // 005FC2A6 push 0xD786B4C
    Push(c, c.eax);  // 005FC2AB push eax
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 005FC2AC mov byte ptr [esp+0x64], 0x02
    CallAt(c, R32(0x9221C4u), 0x005FC2B7);  // 005FC2B1 call [0x009221C4]
    c.edi = c.eax;  // 005FC2B7 mov edi, eax
    c.eax = R32(c.esp + 0x40u);  // 005FC2B9 mov eax, [esp+0x40]
    c.esp = c.esp + 0x20u;  // 005FC2BD add esp, 0x20
    if (c.esi >= c.eax) {  // 005FC2C2 jb 0x005FC2D5
        c.edx = c.esi + 0x4u;  // 005FC2C4 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005FC2C7 push edx
        c.eax = c.esi + 0x1u;  // 005FC2C8 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005FC2CB push eax
        c.ecx = c.esp + 0x20u;  // 005FC2CC lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FC2D5);  // 005FC2D0 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x18u);  // 005FC2D5 mov ecx, [esp+0x18]
    c.eax = c.ecx + c.esi * 4;  // 005FC2D9 lea eax, [ecx+esi*4]
    c.ecx = c.esp + 0x10u;  // 005FC2DC lea ecx, [esp+0x10]
    W32(c.eax, c.edi);  // 005FC2E0 mov [eax], edi
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 005FC2E2 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x005FC2EB);  // 005FC2E6 call 0x0011D640
    Push(c, c.esi);  // 005FC2EB push esi
    c.edx = c.esp + 0x18u;  // 005FC2EC lea edx, [esp+0x18]
    Push(c, 0x80D84Cu);  // 005FC2F0 push 0x80D84C
    Push(c, c.edx);  // 005FC2F5 push edx
    CallAt(c, 0x0011A7D0, 0x005FC2FB);  // 005FC2F6 call 0x0011A7D0
    Push(c, 0x0u);  // 005FC2FB push 0x00
    Push(c, 0x0u);  // 005FC2FD push 0x00
    Push(c, 0x0u);  // 005FC2FF push 0x00
    Push(c, 0xD786B4Cu);  // 005FC301 push 0xD786B4C
    Push(c, c.eax);  // 005FC306 push eax
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 005FC307 mov byte ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221C4u), 0x005FC312);  // 005FC30C call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 005FC312 add esp, 0x20
    ua = c.esi; ub = c.ebp;
    c.edi = c.eax;  // 005FC317 mov edi, eax
    if (ua >= ub) {  // 005FC319 jb 0x005FC330
        c.ecx = c.esi + 0x4u;  // 005FC31B lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 005FC31E push ecx
        c.edx = c.esi + 0x1u;  // 005FC31F lea edx, [esi+0x01]
        Push(c, c.edx);  // 005FC322 push edx
        c.ecx = c.esp + 0x2Cu;  // 005FC323 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FC32C);  // 005FC327 call 0x00015A90
        c.ebp = R32(c.esp + 0x2Cu);  // 005FC32C mov ebp, [esp+0x2C]
    }
    c.eax = R32(c.esp + 0x24u);  // 005FC330 mov eax, [esp+0x24]
    c.eax = c.eax + c.esi * 4;  // 005FC334 lea eax, [eax+esi*4]
    c.ecx = c.esp + 0x14u;  // 005FC337 lea ecx, [esp+0x14]
    W32(c.eax, c.edi);  // 005FC33B mov [eax], edi
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 005FC33D mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x005FC346);  // 005FC341 call 0x0011D640
    c.esi = c.esi + 1u;  // 005FC346 inc esi
    c.eax = 0u;  // 005FC347 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0xCu)) ? 1u : 0u);  // 005FC34C setl al
    if (c.eax != 0) goto loc_005FC290;  // 005FC351 jnz 0x005FC290
    Push(c, 0x40600000u);  // 005FC357 push 0x40600000
    CallAt(c, 0x0011E4F0, 0x005FC361);  // 005FC35C call 0x0011E4F0
    c.xmm[0] = X86Xmm{};  // 005FC361 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EF1Cu));  // 005FC364 movss xmm1, dword ptr [0x0083EF1C]
    c.esp = c.esp + 0x4u;  // 005FC36C add esp, 0x04
    ua = c.ebp;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FC371 movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FC377 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F5CFCu));  // 005FC37D movss xmm0, dword ptr [0x007F5CFC]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005FC385 movss [esp+0x34], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FC38B movss [esp+0x14], xmm0
    if (int32_t(ua) == 0) {  // 005FC391 jnbe 0x005FC3A3
        Push(c, 0x4u);  // 005FC393 push 0x04
        Push(c, c.ebx);  // 005FC395 push ebx
        c.ecx = c.esp + 0x2Cu;  // 005FC396 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FC39F);  // 005FC39A call 0x00015A90
        c.ebp = R32(c.esp + 0x2Cu);  // 005FC39F mov ebp, [esp+0x2C]
    }
    c.eax = R32(c.esp + 0x20u);  // 005FC3A3 mov eax, [esp+0x20]
    if (int32_t(c.eax) == 0) {  // 005FC3A9 jnbe 0x005FC3B7
        Push(c, 0x4u);  // 005FC3AB push 0x04
        Push(c, c.ebx);  // 005FC3AD push ebx
        c.ecx = c.esp + 0x20u;  // 005FC3AE lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FC3B7);  // 005FC3B2 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x18u);  // 005FC3B7 mov ecx, [esp+0x18]
    c.esi = R32(c.ecx);  // 005FC3BB mov esi, [ecx]
    Push(c, 0x24u);  // 005FC3BD push 0x24
    CallAt(c, R32(0x922928u), 0x005FC3C5);  // 005FC3BF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FC3C5 add esp, 0x04
    ua = c.eax;
    c.edi = 0x5F22C0u;  // 005FC3CA mov edi, 0x5F22C0
    if (ua != 0) {  // 005FC3CF jz 0x005FC40A
        c.edx = R32(c.esp + 0x24u);  // 005FC3D1 mov edx, [esp+0x24]
        W32(c.eax, 0x808BD0u);  // 005FC3D5 mov dword ptr [eax], 0x808BD0
        W32(c.eax + 0x4u, c.edi);  // 005FC3DB mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005FC3DE mov [eax+0x08], esi
        c.ecx = R32(c.edx);  // 005FC3E1 mov ecx, [edx]
        c.edx = R32(c.esp + 0x14u);  // 005FC3E3 mov edx, [esp+0x14]
        W32(c.eax + 0xCu, c.ecx);  // 005FC3E7 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005FC3EA mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x30u);  // 005FC3ED mov edx, [esp+0x30]
        c.ecx = c.eax + 0x14u;  // 005FC3F1 lea ecx, [eax+0x14]
        W32(c.ecx, c.edx);  // 005FC3F4 mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 005FC3F6 mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.edx);  // 005FC3FA mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x38u);  // 005FC3FD mov edx, [esp+0x38]
        W32(c.ecx + 0x8u, c.edx);  // 005FC401 mov [ecx+0x08], edx
        W8(c.eax + 0x20u, uint8_t(0x0u));  // 005FC404 mov byte ptr [eax+0x20], 0x00
        goto loc_005FC40C;  // 005FC408 jmp 0x005FC40C
    }
    c.eax = 0u;  // 005FC40A xor eax, eax
loc_005FC40C:
    Push(c, 0x0u);  // 005FC40C push 0x00
    Push(c, c.eax);  // 005FC40E push eax
    Push(c, c.esi);  // 005FC40F push esi
    Push(c, 0x0u);  // 005FC410 push 0x00
    Push(c, 0x0u);  // 005FC412 push 0x00
    Push(c, 0x0u);  // 005FC414 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FC41C);  // 005FC416 call [0x0092216C]
    c.xmm[0] = X86Xmm{};  // 005FC41C xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EF1Cu));  // 005FC41F movss xmm1, dword ptr [0x0083EF1C]
    c.esp = c.esp + 0x18u;  // 005FC427 add esp, 0x18
    ua = c.ebp; ub = c.ebx;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FC42C movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FC432 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83F14Cu));  // 005FC438 movss xmm0, dword ptr [0x0083F14C]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005FC440 movss [esp+0x34], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FC446 movss [esp+0x14], xmm0
    if (ua <= ub) {  // 005FC44C jnbe 0x005FC45F
        Push(c, 0x5u);  // 005FC44E push 0x05
        Push(c, 0x2u);  // 005FC450 push 0x02
        c.ecx = c.esp + 0x2Cu;  // 005FC452 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FC45B);  // 005FC456 call 0x00015A90
        c.ebp = R32(c.esp + 0x2Cu);  // 005FC45B mov ebp, [esp+0x2C]
    }
    if (R32(c.esp + 0x20u) <= c.ebx) {  // 005FC463 jnbe 0x005FC472
        Push(c, 0x5u);  // 005FC465 push 0x05
        Push(c, 0x2u);  // 005FC467 push 0x02
        c.ecx = c.esp + 0x20u;  // 005FC469 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FC472);  // 005FC46D call 0x00015A90
    }
    c.eax = R32(c.esp + 0x18u);  // 005FC472 mov eax, [esp+0x18]
    c.esi = R32(c.eax + 0x4u);  // 005FC476 mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 005FC479 add eax, 0x04
    Push(c, 0x24u);  // 005FC47C push 0x24
    CallAt(c, R32(0x922928u), 0x005FC484);  // 005FC47E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FC484 add esp, 0x04
    if (c.eax != 0) {  // 005FC489 jz 0x005FC4C5
        c.edx = R32(c.esp + 0x14u);  // 005FC48B mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edi);  // 005FC48F mov [eax+0x04], edi
        c.edi = R32(c.esp + 0x24u);  // 005FC492 mov edi, [esp+0x24]
        W32(c.eax, 0x808BD0u);  // 005FC496 mov dword ptr [eax], 0x808BD0
        W32(c.eax + 0x8u, c.esi);  // 005FC49C mov [eax+0x08], esi
        c.ecx = R32(c.edi + 0x4u);  // 005FC49F mov ecx, [edi+0x04]
        W32(c.eax + 0xCu, c.ecx);  // 005FC4A2 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005FC4A5 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x30u);  // 005FC4A8 mov edx, [esp+0x30]
        c.ecx = c.eax + 0x14u;  // 005FC4AC lea ecx, [eax+0x14]
        W32(c.ecx, c.edx);  // 005FC4AF mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 005FC4B1 mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.edx);  // 005FC4B5 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x38u);  // 005FC4B8 mov edx, [esp+0x38]
        W32(c.ecx + 0x8u, c.edx);  // 005FC4BC mov [ecx+0x08], edx
        W8(c.eax + 0x20u, uint8_t(0x0u));  // 005FC4BF mov byte ptr [eax+0x20], 0x00
        goto loc_005FC4CB;  // 005FC4C3 jmp 0x005FC4CB
    }
    c.edi = R32(c.esp + 0x24u);  // 005FC4C5 mov edi, [esp+0x24]
    c.eax = 0u;  // 005FC4C9 xor eax, eax
loc_005FC4CB:
    Push(c, 0x0u);  // 005FC4CB push 0x00
    Push(c, c.eax);  // 005FC4CD push eax
    Push(c, c.esi);  // 005FC4CE push esi
    Push(c, 0x0u);  // 005FC4CF push 0x00
    Push(c, 0x0u);  // 005FC4D1 push 0x00
    Push(c, 0x0u);  // 005FC4D3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FC4DB);  // 005FC4D5 call [0x0092216C]
    c.xmm[0] = X86Xmm{};  // 005FC4DB xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EF1Cu));  // 005FC4DE movss xmm1, dword ptr [0x0083EF1C]
    c.esp = c.esp + 0x18u;  // 005FC4E6 add esp, 0x18
    ua = c.ebp; ub = 0x2u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FC4EC movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FC4F2 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EC30u));  // 005FC4F8 movss xmm0, dword ptr [0x0083EC30]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005FC500 movss [esp+0x34], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FC506 movss [esp+0x14], xmm0
    if (ua <= ub) {  // 005FC50C jnbe 0x005FC523
        Push(c, 0x6u);  // 005FC50E push 0x06
        Push(c, 0x3u);  // 005FC510 push 0x03
        c.ecx = c.esp + 0x2Cu;  // 005FC512 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FC51B);  // 005FC516 call 0x00015A90
        c.edi = R32(c.esp + 0x24u);  // 005FC51B mov edi, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 005FC51F mov ebp, [esp+0x2C]
    }
    if (R32(c.esp + 0x20u) <= 0x2u) {  // 005FC528 jnbe 0x005FC537
        Push(c, 0x6u);  // 005FC52A push 0x06
        Push(c, 0x3u);  // 005FC52C push 0x03
        c.ecx = c.esp + 0x20u;  // 005FC52E lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FC537);  // 005FC532 call 0x00015A90
    }
    c.ebx = R32(c.esp + 0x18u);  // 005FC537 mov ebx, [esp+0x18]
    c.esi = R32(c.ebx + 0x8u);  // 005FC53B mov esi, [ebx+0x08]
    Push(c, 0x24u);  // 005FC53E push 0x24
    CallAt(c, R32(0x922928u), 0x005FC546);  // 005FC540 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FC546 add esp, 0x04
    if (c.eax != 0) {  // 005FC54B jz 0x005FC587
        c.edx = R32(c.esp + 0x14u);  // 005FC54D mov edx, [esp+0x14]
        W32(c.eax, 0x808BD0u);  // 005FC551 mov dword ptr [eax], 0x808BD0
        W32(c.eax + 0x4u, 0x5F2610u);  // 005FC557 mov dword ptr [eax+0x04], 0x5F2610
        W32(c.eax + 0x8u, c.esi);  // 005FC55E mov [eax+0x08], esi
        c.ecx = R32(c.edi + 0x8u);  // 005FC561 mov ecx, [edi+0x08]
        W32(c.eax + 0xCu, c.ecx);  // 005FC564 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005FC567 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x30u);  // 005FC56A mov edx, [esp+0x30]
        c.ecx = c.eax + 0x14u;  // 005FC56E lea ecx, [eax+0x14]
        W32(c.ecx, c.edx);  // 005FC571 mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 005FC573 mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.edx);  // 005FC577 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x38u);  // 005FC57A mov edx, [esp+0x38]
        W32(c.ecx + 0x8u, c.edx);  // 005FC57E mov [ecx+0x08], edx
        W8(c.eax + 0x20u, uint8_t(0x0u));  // 005FC581 mov byte ptr [eax+0x20], 0x00
        goto loc_005FC589;  // 005FC585 jmp 0x005FC589
    }
    c.eax = 0u;  // 005FC587 xor eax, eax
loc_005FC589:
    Push(c, 0x0u);  // 005FC589 push 0x00
    Push(c, c.eax);  // 005FC58B push eax
    Push(c, c.esi);  // 005FC58C push esi
    Push(c, 0x0u);  // 005FC58D push 0x00
    Push(c, 0x0u);  // 005FC58F push 0x00
    Push(c, 0x0u);  // 005FC591 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FC599);  // 005FC593 call [0x0092216C]
    c.xmm[0] = X86Xmm{};  // 005FC599 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EF1Cu));  // 005FC59C movss xmm1, dword ptr [0x0083EF1C]
    c.esp = c.esp + 0x18u;  // 005FC5A4 add esp, 0x18
    ua = c.ebp; ub = 0x3u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FC5AA movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FC5B0 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EBC4u));  // 005FC5B6 movss xmm0, dword ptr [0x0083EBC4]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005FC5BE movss [esp+0x34], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FC5C4 movss [esp+0x14], xmm0
    if (ua <= ub) {  // 005FC5CA jnbe 0x005FC5E1
        Push(c, 0x7u);  // 005FC5CC push 0x07
        Push(c, 0x4u);  // 005FC5CE push 0x04
        c.ecx = c.esp + 0x2Cu;  // 005FC5D0 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FC5D9);  // 005FC5D4 call 0x00015A90
        c.edi = R32(c.esp + 0x24u);  // 005FC5D9 mov edi, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 005FC5DD mov ebp, [esp+0x2C]
    }
    c.eax = R32(c.esp + 0x20u);  // 005FC5E1 mov eax, [esp+0x20]
    c.edi = c.edi + 0xCu;  // 005FC5E5 add edi, 0x0C
    if (c.eax > 0x3u) {  // 005FC5EB jbe 0x005FC5F2
        c.eax = c.ebx + 0xCu;  // 005FC5ED lea eax, [ebx+0x0C]
        goto loc_005FC606;  // 005FC5F0 jmp 0x005FC606
    }
    Push(c, 0x7u);  // 005FC5F2 push 0x07
    Push(c, 0x4u);  // 005FC5F4 push 0x04
    c.ecx = c.esp + 0x20u;  // 005FC5F6 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005FC5FF);  // 005FC5FA call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 005FC5FF mov eax, [esp+0x18]
    c.eax = c.eax + 0xCu;  // 005FC603 add eax, 0x0C
loc_005FC606:
    c.esi = R32(c.eax);  // 005FC606 mov esi, [eax]
    Push(c, 0x20u);  // 005FC608 push 0x20
    CallAt(c, R32(0x922928u), 0x005FC610);  // 005FC60A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FC610 add esp, 0x04
    ua = c.eax;
    c.ebx = 0x5F82C0u;  // 005FC615 mov ebx, 0x5F82C0
    if (ua != 0) {  // 005FC61A jz 0x005FC64D
        c.edx = R32(c.esp + 0x14u);  // 005FC61C mov edx, [esp+0x14]
        W32(c.eax, 0x808BDCu);  // 005FC620 mov dword ptr [eax], 0x808BDC
        W32(c.eax + 0x4u, c.ebx);  // 005FC626 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 005FC629 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 005FC62C mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 005FC62E mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005FC631 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x30u);  // 005FC634 mov edx, [esp+0x30]
        c.ecx = c.eax + 0x14u;  // 005FC638 lea ecx, [eax+0x14]
        W32(c.ecx, c.edx);  // 005FC63B mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 005FC63D mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.edx);  // 005FC641 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x38u);  // 005FC644 mov edx, [esp+0x38]
        W32(c.ecx + 0x8u, c.edx);  // 005FC648 mov [ecx+0x08], edx
        goto loc_005FC64F;  // 005FC64B jmp 0x005FC64F
    }
    c.eax = 0u;  // 005FC64D xor eax, eax
loc_005FC64F:
    Push(c, 0x0u);  // 005FC64F push 0x00
    Push(c, c.eax);  // 005FC651 push eax
    Push(c, c.esi);  // 005FC652 push esi
    Push(c, 0x0u);  // 005FC653 push 0x00
    Push(c, 0x0u);  // 005FC655 push 0x00
    Push(c, 0x0u);  // 005FC657 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FC65F);  // 005FC659 call [0x0092216C]
    c.xmm[0] = X86Xmm{};  // 005FC65F xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB64u));  // 005FC662 movss xmm1, dword ptr [0x0083EB64]
    c.esp = c.esp + 0x18u;  // 005FC66A add esp, 0x18
    ua = c.ebp; ub = 0x4u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FC670 movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FC676 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EBC4u));  // 005FC67C movss xmm0, dword ptr [0x0083EBC4]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005FC684 movss [esp+0x34], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FC68A movss [esp+0x14], xmm0
    if (ua <= ub) {  // 005FC690 jnbe 0x005FC6A3
        Push(c, 0x8u);  // 005FC692 push 0x08
        Push(c, 0x5u);  // 005FC694 push 0x05
        c.ecx = c.esp + 0x2Cu;  // 005FC696 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FC69F);  // 005FC69A call 0x00015A90
        c.ebp = R32(c.esp + 0x2Cu);  // 005FC69F mov ebp, [esp+0x2C]
    }
    if (R32(c.esp + 0x20u) <= 0x4u) {  // 005FC6A8 jnbe 0x005FC6B7
        Push(c, 0x8u);  // 005FC6AA push 0x08
        Push(c, 0x5u);  // 005FC6AC push 0x05
        c.ecx = c.esp + 0x20u;  // 005FC6AE lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FC6B7);  // 005FC6B2 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x18u);  // 005FC6B7 mov eax, [esp+0x18]
    c.esi = R32(c.eax + 0x10u);  // 005FC6BB mov esi, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 005FC6BE add eax, 0x10
    Push(c, 0x20u);  // 005FC6C1 push 0x20
    CallAt(c, R32(0x922928u), 0x005FC6C9);  // 005FC6C3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FC6C9 add esp, 0x04
    ua = c.eax;
    c.edi = 0x5F8240u;  // 005FC6CE mov edi, 0x5F8240
    if (ua != 0) {  // 005FC6D3 jz 0x005FC70B
        c.ecx = R32(c.esp + 0x24u);  // 005FC6D5 mov ecx, [esp+0x24]
        W32(c.eax, 0x808BDCu);  // 005FC6D9 mov dword ptr [eax], 0x808BDC
        W32(c.eax + 0x4u, c.edi);  // 005FC6DF mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005FC6E2 mov [eax+0x08], esi
        c.edx = R32(c.ecx + 0x10u);  // 005FC6E5 mov edx, [ecx+0x10]
        c.ecx = R32(c.esp + 0x14u);  // 005FC6E8 mov ecx, [esp+0x14]
        W32(c.eax + 0xCu, c.edx);  // 005FC6EC mov [eax+0x0C], edx
        W32(c.eax + 0x10u, c.ecx);  // 005FC6EF mov [eax+0x10], ecx
        c.ecx = R32(c.esp + 0x30u);  // 005FC6F2 mov ecx, [esp+0x30]
        c.edx = c.eax + 0x14u;  // 005FC6F6 lea edx, [eax+0x14]
        W32(c.edx, c.ecx);  // 005FC6F9 mov [edx], ecx
        c.ecx = R32(c.esp + 0x34u);  // 005FC6FB mov ecx, [esp+0x34]
        W32(c.edx + 0x4u, c.ecx);  // 005FC6FF mov [edx+0x04], ecx
        c.ecx = R32(c.esp + 0x38u);  // 005FC702 mov ecx, [esp+0x38]
        W32(c.edx + 0x8u, c.ecx);  // 005FC706 mov [edx+0x08], ecx
        goto loc_005FC70D;  // 005FC709 jmp 0x005FC70D
    }
    c.eax = 0u;  // 005FC70B xor eax, eax
loc_005FC70D:
    Push(c, 0x0u);  // 005FC70D push 0x00
    Push(c, c.eax);  // 005FC70F push eax
    Push(c, c.esi);  // 005FC710 push esi
    Push(c, 0x0u);  // 005FC711 push 0x00
    Push(c, 0x0u);  // 005FC713 push 0x00
    Push(c, 0x0u);  // 005FC715 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FC71D);  // 005FC717 call [0x0092216C]
    c.xmm[0] = X86Xmm{};  // 005FC71D xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EF1Cu));  // 005FC720 movss xmm1, dword ptr [0x0083EF1C]
    c.esp = c.esp + 0x18u;  // 005FC728 add esp, 0x18
    ua = c.ebp; ub = 0x5u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FC72E movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FC734 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7FCDBCu));  // 005FC73A movss xmm0, dword ptr [0x007FCDBC]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005FC742 movss [esp+0x34], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FC748 movss [esp+0x14], xmm0
    if (ua <= ub) {  // 005FC74E jnbe 0x005FC761
        Push(c, 0x9u);  // 005FC750 push 0x09
        Push(c, 0x6u);  // 005FC752 push 0x06
        c.ecx = c.esp + 0x2Cu;  // 005FC754 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FC75D);  // 005FC758 call 0x00015A90
        c.ebp = R32(c.esp + 0x2Cu);  // 005FC75D mov ebp, [esp+0x2C]
    }
    if (R32(c.esp + 0x20u) <= 0x5u) {  // 005FC766 jnbe 0x005FC775
        Push(c, 0x9u);  // 005FC768 push 0x09
        Push(c, 0x6u);  // 005FC76A push 0x06
        c.ecx = c.esp + 0x20u;  // 005FC76C lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FC775);  // 005FC770 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x18u);  // 005FC775 mov eax, [esp+0x18]
    c.esi = R32(c.eax + 0x14u);  // 005FC779 mov esi, [eax+0x14]
    c.eax = c.eax + 0x14u;  // 005FC77C add eax, 0x14
    Push(c, 0x20u);  // 005FC77F push 0x20
    CallAt(c, R32(0x922928u), 0x005FC787);  // 005FC781 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FC787 add esp, 0x04
    if (c.eax != 0) {  // 005FC78C jz 0x005FC7C4
        c.edx = R32(c.esp + 0x24u);  // 005FC78E mov edx, [esp+0x24]
        W32(c.eax, 0x808BDCu);  // 005FC792 mov dword ptr [eax], 0x808BDC
        W32(c.eax + 0x4u, c.ebx);  // 005FC798 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 005FC79B mov [eax+0x08], esi
        c.ecx = R32(c.edx + 0x14u);  // 005FC79E mov ecx, [edx+0x14]
        c.edx = R32(c.esp + 0x14u);  // 005FC7A1 mov edx, [esp+0x14]
        W32(c.eax + 0xCu, c.ecx);  // 005FC7A5 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005FC7A8 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x30u);  // 005FC7AB mov edx, [esp+0x30]
        c.ecx = c.eax + 0x14u;  // 005FC7AF lea ecx, [eax+0x14]
        W32(c.ecx, c.edx);  // 005FC7B2 mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 005FC7B4 mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.edx);  // 005FC7B8 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x38u);  // 005FC7BB mov edx, [esp+0x38]
        W32(c.ecx + 0x8u, c.edx);  // 005FC7BF mov [ecx+0x08], edx
        goto loc_005FC7C6;  // 005FC7C2 jmp 0x005FC7C6
    }
    c.eax = 0u;  // 005FC7C4 xor eax, eax
loc_005FC7C6:
    Push(c, 0x0u);  // 005FC7C6 push 0x00
    Push(c, c.eax);  // 005FC7C8 push eax
    Push(c, c.esi);  // 005FC7C9 push esi
    Push(c, 0x0u);  // 005FC7CA push 0x00
    Push(c, 0x0u);  // 005FC7CC push 0x00
    Push(c, 0x0u);  // 005FC7CE push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FC7D6);  // 005FC7D0 call [0x0092216C]
    c.xmm[0] = X86Xmm{};  // 005FC7D6 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB64u));  // 005FC7D9 movss xmm1, dword ptr [0x0083EB64]
    c.esp = c.esp + 0x18u;  // 005FC7E1 add esp, 0x18
    ua = c.ebp; ub = 0x6u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FC7E7 movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FC7ED movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83F09Cu));  // 005FC7F3 movss xmm0, dword ptr [0x0083F09C]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005FC7FB movss [esp+0x34], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FC801 movss [esp+0x14], xmm0
    if (ua <= ub) {  // 005FC807 jnbe 0x005FC81A
        Push(c, 0xAu);  // 005FC809 push 0x0A
        Push(c, 0x7u);  // 005FC80B push 0x07
        c.ecx = c.esp + 0x2Cu;  // 005FC80D lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FC816);  // 005FC811 call 0x00015A90
        c.ebp = R32(c.esp + 0x2Cu);  // 005FC816 mov ebp, [esp+0x2C]
    }
    ua = R32(c.esp + 0x20u); ub = 0x6u;
    c.ebx = R32(c.esp + 0x24u);  // 005FC81F mov ebx, [esp+0x24]
    if (ua <= ub) {  // 005FC823 jnbe 0x005FC832
        Push(c, 0xAu);  // 005FC825 push 0x0A
        Push(c, 0x7u);  // 005FC827 push 0x07
        c.ecx = c.esp + 0x20u;  // 005FC829 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FC832);  // 005FC82D call 0x00015A90
    }
    c.eax = R32(c.esp + 0x18u);  // 005FC832 mov eax, [esp+0x18]
    c.esi = R32(c.eax + 0x18u);  // 005FC836 mov esi, [eax+0x18]
    c.eax = c.eax + 0x18u;  // 005FC839 add eax, 0x18
    Push(c, 0x20u);  // 005FC83C push 0x20
    CallAt(c, R32(0x922928u), 0x005FC844);  // 005FC83E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FC844 add esp, 0x04
    if (c.eax != 0) {  // 005FC849 jz 0x005FC87D
        c.edx = R32(c.esp + 0x14u);  // 005FC84B mov edx, [esp+0x14]
        W32(c.eax, 0x808BDCu);  // 005FC84F mov dword ptr [eax], 0x808BDC
        W32(c.eax + 0x4u, c.edi);  // 005FC855 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005FC858 mov [eax+0x08], esi
        c.ecx = R32(c.ebx + 0x18u);  // 005FC85B mov ecx, [ebx+0x18]
        W32(c.eax + 0xCu, c.ecx);  // 005FC85E mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005FC861 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x30u);  // 005FC864 mov edx, [esp+0x30]
        c.ecx = c.eax + 0x14u;  // 005FC868 lea ecx, [eax+0x14]
        W32(c.ecx, c.edx);  // 005FC86B mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 005FC86D mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.edx);  // 005FC871 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x38u);  // 005FC874 mov edx, [esp+0x38]
        W32(c.ecx + 0x8u, c.edx);  // 005FC878 mov [ecx+0x08], edx
        goto loc_005FC87F;  // 005FC87B jmp 0x005FC87F
    }
    c.eax = 0u;  // 005FC87D xor eax, eax
loc_005FC87F:
    Push(c, 0x0u);  // 005FC87F push 0x00
    Push(c, c.eax);  // 005FC881 push eax
    Push(c, c.esi);  // 005FC882 push esi
    Push(c, 0x0u);  // 005FC883 push 0x00
    Push(c, 0x0u);  // 005FC885 push 0x00
    Push(c, 0x0u);  // 005FC887 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FC88F);  // 005FC889 call [0x0092216C]
    c.xmm[0] = X86Xmm{};  // 005FC88F xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB64u));  // 005FC892 movss xmm1, dword ptr [0x0083EB64]
    c.esp = c.esp + 0x18u;  // 005FC89A add esp, 0x18
    ua = c.ebp; ub = 0x7u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FC8A0 movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FC8A6 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F5CFCu));  // 005FC8AC movss xmm0, dword ptr [0x007F5CFC]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005FC8B4 movss [esp+0x34], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FC8BA movss [esp+0x14], xmm0
    if (ua <= ub) {  // 005FC8C0 jnbe 0x005FC8D7
        Push(c, 0xBu);  // 005FC8C2 push 0x0B
        Push(c, 0x8u);  // 005FC8C4 push 0x08
        c.ecx = c.esp + 0x2Cu;  // 005FC8C6 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FC8CF);  // 005FC8CA call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 005FC8CF mov ebx, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 005FC8D3 mov ebp, [esp+0x2C]
    }
    if (R32(c.esp + 0x20u) <= 0x7u) {  // 005FC8DC jnbe 0x005FC8EB
        Push(c, 0xBu);  // 005FC8DE push 0x0B
        Push(c, 0x8u);  // 005FC8E0 push 0x08
        c.ecx = c.esp + 0x20u;  // 005FC8E2 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FC8EB);  // 005FC8E6 call 0x00015A90
    }
    c.edi = R32(c.esp + 0x18u);  // 005FC8EB mov edi, [esp+0x18]
    c.esi = R32(c.edi + 0x1Cu);  // 005FC8EF mov esi, [edi+0x1C]
    Push(c, 0x24u);  // 005FC8F2 push 0x24
    CallAt(c, R32(0x922928u), 0x005FC8FA);  // 005FC8F4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FC8FA add esp, 0x04
    if (c.eax != 0) {  // 005FC8FF jz 0x005FC93B
        c.edx = R32(c.esp + 0x14u);  // 005FC901 mov edx, [esp+0x14]
        W32(c.eax, 0x808BD0u);  // 005FC905 mov dword ptr [eax], 0x808BD0
        W32(c.eax + 0x4u, 0x5F22C0u);  // 005FC90B mov dword ptr [eax+0x04], 0x5F22C0
        W32(c.eax + 0x8u, c.esi);  // 005FC912 mov [eax+0x08], esi
        c.ecx = R32(c.ebx + 0x1Cu);  // 005FC915 mov ecx, [ebx+0x1C]
        W32(c.eax + 0xCu, c.ecx);  // 005FC918 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005FC91B mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x30u);  // 005FC91E mov edx, [esp+0x30]
        c.ecx = c.eax + 0x14u;  // 005FC922 lea ecx, [eax+0x14]
        W32(c.ecx, c.edx);  // 005FC925 mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 005FC927 mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.edx);  // 005FC92B mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x38u);  // 005FC92E mov edx, [esp+0x38]
        W32(c.ecx + 0x8u, c.edx);  // 005FC932 mov [ecx+0x08], edx
        W8(c.eax + 0x20u, uint8_t(0x0u));  // 005FC935 mov byte ptr [eax+0x20], 0x00
        goto loc_005FC93D;  // 005FC939 jmp 0x005FC93D
    }
    c.eax = 0u;  // 005FC93B xor eax, eax
loc_005FC93D:
    Push(c, 0x0u);  // 005FC93D push 0x00
    Push(c, c.eax);  // 005FC93F push eax
    Push(c, c.esi);  // 005FC940 push esi
    Push(c, 0x0u);  // 005FC941 push 0x00
    Push(c, 0x0u);  // 005FC943 push 0x00
    Push(c, 0x0u);  // 005FC945 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FC94D);  // 005FC947 call [0x0092216C]
    c.xmm[0] = X86Xmm{};  // 005FC94D xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EF1Cu));  // 005FC950 movss xmm1, dword ptr [0x0083EF1C]
    c.esp = c.esp + 0x18u;  // 005FC958 add esp, 0x18
    ua = c.ebp; ub = 0x8u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FC95E movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FC964 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83F14Cu));  // 005FC96A movss xmm0, dword ptr [0x0083F14C]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005FC972 movss [esp+0x34], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FC978 movss [esp+0x14], xmm0
    if (ua <= ub) {  // 005FC97E jnbe 0x005FC995
        Push(c, 0xCu);  // 005FC980 push 0x0C
        Push(c, 0x9u);  // 005FC982 push 0x09
        c.ecx = c.esp + 0x2Cu;  // 005FC984 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FC98D);  // 005FC988 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 005FC98D mov ebx, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 005FC991 mov ebp, [esp+0x2C]
    }
    if (R32(c.esp + 0x20u) <= 0x8u) {  // 005FC99A jnbe 0x005FC9AD
        Push(c, 0xCu);  // 005FC99C push 0x0C
        Push(c, 0x9u);  // 005FC99E push 0x09
        c.ecx = c.esp + 0x20u;  // 005FC9A0 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FC9A9);  // 005FC9A4 call 0x00015A90
        c.edi = R32(c.esp + 0x18u);  // 005FC9A9 mov edi, [esp+0x18]
    }
    c.esi = R32(c.edi + 0x20u);  // 005FC9AD mov esi, [edi+0x20]
    Push(c, 0x24u);  // 005FC9B0 push 0x24
    CallAt(c, R32(0x922928u), 0x005FC9B8);  // 005FC9B2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FC9B8 add esp, 0x04
    if (c.eax != 0) {  // 005FC9BD jz 0x005FC9F9
        c.edx = R32(c.esp + 0x14u);  // 005FC9BF mov edx, [esp+0x14]
        W32(c.eax, 0x808BD0u);  // 005FC9C3 mov dword ptr [eax], 0x808BD0
        W32(c.eax + 0x4u, 0x5F1E80u);  // 005FC9C9 mov dword ptr [eax+0x04], 0x5F1E80
        W32(c.eax + 0x8u, c.esi);  // 005FC9D0 mov [eax+0x08], esi
        c.ecx = R32(c.ebx + 0x20u);  // 005FC9D3 mov ecx, [ebx+0x20]
        W32(c.eax + 0xCu, c.ecx);  // 005FC9D6 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005FC9D9 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x30u);  // 005FC9DC mov edx, [esp+0x30]
        c.ecx = c.eax + 0x14u;  // 005FC9E0 lea ecx, [eax+0x14]
        W32(c.ecx, c.edx);  // 005FC9E3 mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 005FC9E5 mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.edx);  // 005FC9E9 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x38u);  // 005FC9EC mov edx, [esp+0x38]
        W32(c.ecx + 0x8u, c.edx);  // 005FC9F0 mov [ecx+0x08], edx
        W8(c.eax + 0x20u, uint8_t(0x0u));  // 005FC9F3 mov byte ptr [eax+0x20], 0x00
        goto loc_005FC9FB;  // 005FC9F7 jmp 0x005FC9FB
    }
    c.eax = 0u;  // 005FC9F9 xor eax, eax
loc_005FC9FB:
    Push(c, 0x0u);  // 005FC9FB push 0x00
    Push(c, c.eax);  // 005FC9FD push eax
    Push(c, c.esi);  // 005FC9FE push esi
    Push(c, 0x0u);  // 005FC9FF push 0x00
    Push(c, 0x0u);  // 005FCA01 push 0x00
    Push(c, 0x0u);  // 005FCA03 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FCA0B);  // 005FCA05 call [0x0092216C]
    c.xmm[0] = X86Xmm{};  // 005FCA0B xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB64u));  // 005FCA0E movss xmm1, dword ptr [0x0083EB64]
    c.esp = c.esp + 0x18u;  // 005FCA16 add esp, 0x18
    ua = c.ebp; ub = 0x9u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FCA1C movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FCA22 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x80D848u));  // 005FCA28 movss xmm0, dword ptr [0x0080D848]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005FCA30 movss [esp+0x34], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FCA36 movss [esp+0x14], xmm0
    if (ua <= ub) {  // 005FCA3C jnbe 0x005FCA53
        Push(c, 0xDu);  // 005FCA3E push 0x0D
        Push(c, 0xAu);  // 005FCA40 push 0x0A
        c.ecx = c.esp + 0x2Cu;  // 005FCA42 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FCA4B);  // 005FCA46 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 005FCA4B mov ebx, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 005FCA4F mov ebp, [esp+0x2C]
    }
    if (R32(c.esp + 0x20u) <= 0x9u) {  // 005FCA58 jnbe 0x005FCA6B
        Push(c, 0xDu);  // 005FCA5A push 0x0D
        Push(c, 0xAu);  // 005FCA5C push 0x0A
        c.ecx = c.esp + 0x20u;  // 005FCA5E lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FCA67);  // 005FCA62 call 0x00015A90
        c.edi = R32(c.esp + 0x18u);  // 005FCA67 mov edi, [esp+0x18]
    }
    c.esi = R32(c.edi + 0x24u);  // 005FCA6B mov esi, [edi+0x24]
    Push(c, 0x20u);  // 005FCA6E push 0x20
    CallAt(c, R32(0x922928u), 0x005FCA76);  // 005FCA70 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FCA76 add esp, 0x04
    if (c.eax != 0) {  // 005FCA7B jz 0x005FCAB3
        c.edx = R32(c.esp + 0x14u);  // 005FCA7D mov edx, [esp+0x14]
        W32(c.eax, 0x808BDCu);  // 005FCA81 mov dword ptr [eax], 0x808BDC
        W32(c.eax + 0x4u, 0x5F8280u);  // 005FCA87 mov dword ptr [eax+0x04], 0x5F8280
        W32(c.eax + 0x8u, c.esi);  // 005FCA8E mov [eax+0x08], esi
        c.ecx = R32(c.ebx + 0x24u);  // 005FCA91 mov ecx, [ebx+0x24]
        W32(c.eax + 0xCu, c.ecx);  // 005FCA94 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005FCA97 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x30u);  // 005FCA9A mov edx, [esp+0x30]
        c.ecx = c.eax + 0x14u;  // 005FCA9E lea ecx, [eax+0x14]
        W32(c.ecx, c.edx);  // 005FCAA1 mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 005FCAA3 mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.edx);  // 005FCAA7 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x38u);  // 005FCAAA mov edx, [esp+0x38]
        W32(c.ecx + 0x8u, c.edx);  // 005FCAAE mov [ecx+0x08], edx
        goto loc_005FCAB5;  // 005FCAB1 jmp 0x005FCAB5
    }
    c.eax = 0u;  // 005FCAB3 xor eax, eax
loc_005FCAB5:
    Push(c, 0x0u);  // 005FCAB5 push 0x00
    Push(c, c.eax);  // 005FCAB7 push eax
    Push(c, c.esi);  // 005FCAB8 push esi
    Push(c, 0x0u);  // 005FCAB9 push 0x00
    Push(c, 0x0u);  // 005FCABB push 0x00
    Push(c, 0x0u);  // 005FCABD push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FCAC5);  // 005FCABF call [0x0092216C]
    c.xmm[0] = X86Xmm{};  // 005FCAC5 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x80D844u));  // 005FCAC8 movss xmm1, dword ptr [0x0080D844]
    c.esp = c.esp + 0x18u;  // 005FCAD0 add esp, 0x18
    ua = c.ebp; ub = 0xAu;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FCAD6 movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FCADC movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x80D840u));  // 005FCAE2 movss xmm0, dword ptr [0x0080D840]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005FCAEA movss [esp+0x34], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FCAF0 movss [esp+0x14], xmm0
    if (ua <= ub) {  // 005FCAF6 jnbe 0x005FCB0D
        Push(c, 0xEu);  // 005FCAF8 push 0x0E
        Push(c, 0xBu);  // 005FCAFA push 0x0B
        c.ecx = c.esp + 0x2Cu;  // 005FCAFC lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FCB05);  // 005FCB00 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 005FCB05 mov ebx, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 005FCB09 mov ebp, [esp+0x2C]
    }
    if (R32(c.esp + 0x20u) > 0xAu) {  // 005FCB12 jbe 0x005FCB19
        c.eax = c.edi + 0x28u;  // 005FCB14 lea eax, [edi+0x28]
        goto loc_005FCB2D;  // 005FCB17 jmp 0x005FCB2D
    }
    Push(c, 0xEu);  // 005FCB19 push 0x0E
    Push(c, 0xBu);  // 005FCB1B push 0x0B
    c.ecx = c.esp + 0x20u;  // 005FCB1D lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005FCB26);  // 005FCB21 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 005FCB26 mov eax, [esp+0x18]
    c.eax = c.eax + 0x28u;  // 005FCB2A add eax, 0x28
loc_005FCB2D:
    c.esi = R32(c.eax);  // 005FCB2D mov esi, [eax]
    Push(c, 0x24u);  // 005FCB2F push 0x24
    CallAt(c, R32(0x922928u), 0x005FCB37);  // 005FCB31 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FCB37 add esp, 0x04
    ua = c.eax;
    c.edi = 0x5F20A0u;  // 005FCB3C mov edi, 0x5F20A0
    if (ua != 0) {  // 005FCB41 jz 0x005FCB79
        c.edx = R32(c.esp + 0x14u);  // 005FCB43 mov edx, [esp+0x14]
        W32(c.eax, 0x808BD0u);  // 005FCB47 mov dword ptr [eax], 0x808BD0
        W32(c.eax + 0x4u, c.edi);  // 005FCB4D mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005FCB50 mov [eax+0x08], esi
        c.ecx = R32(c.ebx + 0x28u);  // 005FCB53 mov ecx, [ebx+0x28]
        W32(c.eax + 0xCu, c.ecx);  // 005FCB56 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005FCB59 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x30u);  // 005FCB5C mov edx, [esp+0x30]
        c.ecx = c.eax + 0x14u;  // 005FCB60 lea ecx, [eax+0x14]
        W32(c.ecx, c.edx);  // 005FCB63 mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 005FCB65 mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.edx);  // 005FCB69 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x38u);  // 005FCB6C mov edx, [esp+0x38]
        W32(c.ecx + 0x8u, c.edx);  // 005FCB70 mov [ecx+0x08], edx
        W8(c.eax + 0x20u, uint8_t(0x0u));  // 005FCB73 mov byte ptr [eax+0x20], 0x00
        goto loc_005FCB7B;  // 005FCB77 jmp 0x005FCB7B
    }
    c.eax = 0u;  // 005FCB79 xor eax, eax
loc_005FCB7B:
    Push(c, 0x0u);  // 005FCB7B push 0x00
    Push(c, c.eax);  // 005FCB7D push eax
    Push(c, c.esi);  // 005FCB7E push esi
    Push(c, 0x0u);  // 005FCB7F push 0x00
    Push(c, 0x0u);  // 005FCB81 push 0x00
    Push(c, 0x0u);  // 005FCB83 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FCB8B);  // 005FCB85 call [0x0092216C]
    c.xmm[0] = X86Xmm{};  // 005FCB8B xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB3Cu));  // 005FCB8E movss xmm1, dword ptr [0x0083EB3C]
    c.esp = c.esp + 0x18u;  // 005FCB96 add esp, 0x18
    ua = c.ebp; ub = 0xBu;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FCB9C movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FCBA2 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EB68u));  // 005FCBA8 movss xmm0, dword ptr [0x0083EB68]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005FCBB0 movss [esp+0x34], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FCBB6 movss [esp+0x14], xmm0
    if (ua <= ub) {  // 005FCBBC jnbe 0x005FCBCF
        Push(c, 0xFu);  // 005FCBBE push 0x0F
        Push(c, 0xCu);  // 005FCBC0 push 0x0C
        c.ecx = c.esp + 0x2Cu;  // 005FCBC2 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FCBCB);  // 005FCBC6 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 005FCBCB mov ebx, [esp+0x24]
    }
    if (R32(c.esp + 0x20u) <= 0xBu) {  // 005FCBD4 jnbe 0x005FCBE3
        Push(c, 0xFu);  // 005FCBD6 push 0x0F
        Push(c, 0xCu);  // 005FCBD8 push 0x0C
        c.ecx = c.esp + 0x20u;  // 005FCBDA lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FCBE3);  // 005FCBDE call 0x00015A90
    }
    c.ebp = R32(c.esp + 0x18u);  // 005FCBE3 mov ebp, [esp+0x18]
    c.esi = R32(c.ebp + 0x2Cu);  // 005FCBE7 mov esi, [ebp+0x2C]
    Push(c, 0x24u);  // 005FCBEA push 0x24
    CallAt(c, R32(0x922928u), 0x005FCBF2);  // 005FCBEC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FCBF2 add esp, 0x04
    if (c.eax != 0) {  // 005FCBF7 jz 0x005FCC2F
        c.edx = R32(c.esp + 0x14u);  // 005FCBF9 mov edx, [esp+0x14]
        W32(c.eax, 0x808BD0u);  // 005FCBFD mov dword ptr [eax], 0x808BD0
        W32(c.eax + 0x4u, c.edi);  // 005FCC03 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005FCC06 mov [eax+0x08], esi
        c.ecx = R32(c.ebx + 0x2Cu);  // 005FCC09 mov ecx, [ebx+0x2C]
        W32(c.eax + 0xCu, c.ecx);  // 005FCC0C mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005FCC0F mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x30u);  // 005FCC12 mov edx, [esp+0x30]
        c.ecx = c.eax + 0x14u;  // 005FCC16 lea ecx, [eax+0x14]
        W32(c.ecx, c.edx);  // 005FCC19 mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 005FCC1B mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.edx);  // 005FCC1F mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x38u);  // 005FCC22 mov edx, [esp+0x38]
        W32(c.ecx + 0x8u, c.edx);  // 005FCC26 mov [ecx+0x08], edx
        W8(c.eax + 0x20u, uint8_t(0x0u));  // 005FCC29 mov byte ptr [eax+0x20], 0x00
        goto loc_005FCC31;  // 005FCC2D jmp 0x005FCC31
    }
    c.eax = 0u;  // 005FCC2F xor eax, eax
loc_005FCC31:
    Push(c, 0x0u);  // 005FCC31 push 0x00
    Push(c, c.eax);  // 005FCC33 push eax
    Push(c, c.esi);  // 005FCC34 push esi
    Push(c, 0x0u);  // 005FCC35 push 0x00
    Push(c, 0x0u);  // 005FCC37 push 0x00
    Push(c, 0x0u);  // 005FCC39 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FCC41);  // 005FCC3B call [0x0092216C]
    Push(c, 0x41F00000u);  // 005FCC41 push 0x41F00000
    CallAt(c, 0x0011E4F0, 0x005FCC4B);  // 005FCC46 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005FCC4B mov eax, [0x00921EBC]
    c.esp = c.esp + 0x1Cu;  // 005FCC50 add esp, 0x1C
    if (c.eax != 0) {  // 005FCC55 jz 0x005FCC5C
        c.eax = c.eax + 0x4u;  // 005FCC57 add eax, 0x04
        goto loc_005FCC5E;  // 005FCC5A jmp 0x005FCC5E
    }
    c.eax = 0u;  // 005FCC5C xor eax, eax
loc_005FCC5E:
    c.esi = R32(c.eax);  // 005FCC5E mov esi, [eax]
    Push(c, 0xCu);  // 005FCC60 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FCC68);  // 005FCC62 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FCC68 add esp, 0x04
    if (c.eax != 0) {  // 005FCC6D jz 0x005FCC81
        W32(c.eax, 0x7F5BA0u);  // 005FCC6F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C3230u);  // 005FCC75 mov dword ptr [eax+0x04], 0x5C3230
        W32(c.eax + 0x8u, c.esi);  // 005FCC7C mov [eax+0x08], esi
        goto loc_005FCC83;  // 005FCC7F jmp 0x005FCC83
    }
    c.eax = 0u;  // 005FCC81 xor eax, eax
loc_005FCC83:
    Push(c, 0x0u);  // 005FCC83 push 0x00
    Push(c, c.eax);  // 005FCC85 push eax
    Push(c, c.esi);  // 005FCC86 push esi
    Push(c, 0x0u);  // 005FCC87 push 0x00
    Push(c, 0x0u);  // 005FCC89 push 0x00
    Push(c, 0x0u);  // 005FCC8B push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FCC93);  // 005FCC8D call [0x0092216C]
    Push(c, 0x41200000u);  // 005FCC93 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x005FCC9D);  // 005FCC98 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 005FCC9D add esp, 0x1C
    CallAt(c, 0x005FA960, 0x005FCCA5);  // 005FCCA0 call 0x005FA960
    ua = c.ebx;
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 005FCCA7 mov byte ptr [esp+0x44], 0x00
    if (ua != 0) {  // 005FCCAC jz 0x005FCCB7
        Push(c, c.ebx);  // 005FCCAE push ebx
        CallAt(c, 0x002F5E10, 0x005FCCB4);  // 005FCCAF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005FCCB4 add esp, 0x04
    }
    ua = c.ebp;
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 005FCCB9 mov dword ptr [esp+0x44], 0xFFFFFFFF
    if (ua != 0) {  // 005FCCC1 jz 0x005FCCCC
        Push(c, c.ebp);  // 005FCCC3 push ebp
        CallAt(c, 0x002F5E10, 0x005FCCC9);  // 005FCCC4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005FCCC9 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 005FCCCC mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 005FCCD0 pop edi
    c.esi = Pop(c);  // 005FCCD1 pop esi
    c.ebp = Pop(c);  // 005FCCD2 pop ebp
    W32(c.fs_base, c.ecx);  // 005FCCD3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005FCCDA pop ebx
    c.esp = c.esp + 0x38u;  // 005FCCDB add esp, 0x38
    return Ret(c);  // 005FCCDE ret
}

// BroLvl_gela_Start_DukwPropBoat_Etc_5FCCE0 (005FCCE0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_gela_Event0WaterMortars, BroLvl_gela_Event2Mortars, BroLvl_gela_Event3MgHideTrigger_5C9AF0, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_gela_Event3MgHideTrigger_5C9DA0, Scr_StartThread_ent_GELA_2 ("pos_event00_muz_flash"), the script interface's GScr_GetEntArray ("pos_event01_prop_vehc_start_"), DynArray_Resize, the script interface's GScr_GetEntArray ("pos_event01_prop_vehc_end_"), DynArray_Resize, Scr_Wait, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, BroLvl_gela_SpawnEvent02Drones, Scr_Free (2 times); threads of BroLvl_gela_DukwPropBoat, BroLvl_gela_HigginsPropBoat, BroLvl_gela_SpawnDukwPropCovered_2, BroLvl_gela_SpawnHigginsProp_2; in an SEH frame, its script strings released (the same code as BroLvl_gela_Start_DukwPropBoat_Etc, 0x005FC080, of GELA)
void BroLvl_gela_Start_DukwPropBoat_Etc_5FCCE0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005FCCE0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005FCCE6 push 0xFFFFFFFF
    Push(c, 0x352B19u);  // 005FCCE8 push 0x352B19
    Push(c, c.eax);  // 005FCCED push eax
    c.eax = R32(0x921EBCu);  // 005FCCEE mov eax, [0x00921EBC]
    W32(c.fs_base, c.esp);  // 005FCCF3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 005FCCFA sub esp, 0x2C
    Push(c, c.ebx);  // 005FCCFD push ebx
    Push(c, c.ebp);  // 005FCCFE push ebp
    c.ebp = 0u;  // 005FCCFF xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    Push(c, c.esi);  // 005FCD03 push esi
    Push(c, c.edi);  // 005FCD04 push edi
    if (ua != ub) {  // 005FCD05 jz 0x005FCD0C
        c.eax = c.eax + 0x4u;  // 005FCD07 add eax, 0x04
        goto loc_005FCD0E;  // 005FCD0A jmp 0x005FCD0E
    }
    c.eax = 0u;  // 005FCD0C xor eax, eax
loc_005FCD0E:
    c.esi = R32(c.eax);  // 005FCD0E mov esi, [eax]
    Push(c, 0xCu);  // 005FCD10 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FCD18);  // 005FCD12 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FCD18 add esp, 0x04
    if (c.eax != c.ebp) {  // 005FCD1D jz 0x005FCD31
        W32(c.eax, 0x7F5BA0u);  // 005FCD1F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5E70F0u);  // 005FCD25 mov dword ptr [eax+0x04], 0x5E70F0
        W32(c.eax + 0x8u, c.esi);  // 005FCD2C mov [eax+0x08], esi
        goto loc_005FCD33;  // 005FCD2F jmp 0x005FCD33
    }
    c.eax = 0u;  // 005FCD31 xor eax, eax
loc_005FCD33:
    Push(c, c.ebp);  // 005FCD33 push ebp
    Push(c, c.eax);  // 005FCD34 push eax
    Push(c, c.esi);  // 005FCD35 push esi
    Push(c, c.ebp);  // 005FCD36 push ebp
    Push(c, c.ebp);  // 005FCD37 push ebp
    Push(c, c.ebp);  // 005FCD38 push ebp
    CallAt(c, R32(0x92216Cu), 0x005FCD3F);  // 005FCD39 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FCD3F mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FCD44 add esp, 0x18
    if (c.eax != c.ebp) {  // 005FCD49 jz 0x005FCD50
        c.eax = c.eax + 0x4u;  // 005FCD4B add eax, 0x04
        goto loc_005FCD52;  // 005FCD4E jmp 0x005FCD52
    }
    c.eax = 0u;  // 005FCD50 xor eax, eax
loc_005FCD52:
    LoadSS(c, 0, R32(0x83EB20u));  // 005FCD52 movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 005FCD5A mov esi, [eax]
    Push(c, 0x10u);  // 005FCD5C push 0x10
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FCD5E movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x005FCD6A);  // 005FCD64 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FCD6A add esp, 0x04
    if (c.eax != c.ebp) {  // 005FCD6F jz 0x005FCD8A
        c.ecx = R32(c.esp + 0x10u);  // 005FCD71 mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4A70u);  // 005FCD75 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x5C8DD0u);  // 005FCD7B mov dword ptr [eax+0x04], 0x5C8DD0
        W32(c.eax + 0x8u, c.esi);  // 005FCD82 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 005FCD85 mov [eax+0x0C], ecx
        goto loc_005FCD8C;  // 005FCD88 jmp 0x005FCD8C
    }
    c.eax = 0u;  // 005FCD8A xor eax, eax
loc_005FCD8C:
    Push(c, c.ebp);  // 005FCD8C push ebp
    Push(c, c.eax);  // 005FCD8D push eax
    Push(c, c.esi);  // 005FCD8E push esi
    Push(c, c.ebp);  // 005FCD8F push ebp
    Push(c, c.ebp);  // 005FCD90 push ebp
    Push(c, c.ebp);  // 005FCD91 push ebp
    CallAt(c, R32(0x92216Cu), 0x005FCD98);  // 005FCD92 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FCD98 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FCD9D add esp, 0x18
    if (c.eax != c.ebp) {  // 005FCDA2 jz 0x005FCDA9
        c.eax = c.eax + 0x4u;  // 005FCDA4 add eax, 0x04
        goto loc_005FCDAB;  // 005FCDA7 jmp 0x005FCDAB
    }
    c.eax = 0u;  // 005FCDA9 xor eax, eax
loc_005FCDAB:
    LoadSS(c, 0, R32(0x83EEF8u));  // 005FCDAB movss xmm0, dword ptr [0x0083EEF8]
    c.esi = R32(c.eax);  // 005FCDB3 mov esi, [eax]
    Push(c, 0x18u);  // 005FCDB5 push 0x18
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FCDB7 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x005FCDC3);  // 005FCDBD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FCDC3 add esp, 0x04
    if (c.eax != c.ebp) {  // 005FCDC8 jz 0x005FCDF1
        c.edx = R32(c.esp + 0x10u);  // 005FCDCA mov edx, [esp+0x10]
        W32(c.eax, 0x8023D4u);  // 005FCDCE mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x5D6C00u);  // 005FCDD4 mov dword ptr [eax+0x04], 0x5D6C00
        W32(c.eax + 0x8u, c.esi);  // 005FCDDB mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x3u);  // 005FCDDE mov dword ptr [eax+0x0C], 0x03
        W32(c.eax + 0x10u, 0x7u);  // 005FCDE5 mov dword ptr [eax+0x10], 0x07
        W32(c.eax + 0x14u, c.edx);  // 005FCDEC mov [eax+0x14], edx
        goto loc_005FCDF3;  // 005FCDEF jmp 0x005FCDF3
    }
    c.eax = 0u;  // 005FCDF1 xor eax, eax
loc_005FCDF3:
    Push(c, c.ebp);  // 005FCDF3 push ebp
    Push(c, c.eax);  // 005FCDF4 push eax
    Push(c, c.esi);  // 005FCDF5 push esi
    Push(c, c.ebp);  // 005FCDF6 push ebp
    Push(c, c.ebp);  // 005FCDF7 push ebp
    Push(c, c.ebp);  // 005FCDF8 push ebp
    CallAt(c, R32(0x92216Cu), 0x005FCDFF);  // 005FCDF9 call [0x0092216C]
    LoadSS(c, 0, R32(0x83ECCCu));  // 005FCDFF movss xmm0, dword ptr [0x0083ECCC]
    c.esp = c.esp + 0x14u;  // 005FCE07 add esp, 0x14
    c.eax = c.esp;  // 005FCE0A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005FCE0C mov [esp+0x18], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005FCE10 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83ECD0u));  // 005FCE14 movss xmm0, dword ptr [0x0083ECD0]
    Push(c, c.ecx);  // 005FCE1C push ecx
    c.eax = c.esp;  // 005FCE1D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005FCE1F mov [esp+0x1C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005FCE23 movss [eax], xmm0
    CallAt(c, 0x005E7720, 0x005FCE2C);  // 005FCE27 call 0x005E7720
    LoadSS(c, 0, R32(0x83EC9Cu));  // 005FCE2C movss xmm0, dword ptr [0x0083EC9C]
    c.esp = c.esp + 0x4u;  // 005FCE34 add esp, 0x04
    c.eax = c.esp;  // 005FCE37 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005FCE39 mov [esp+0x18], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005FCE3D movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EAF4u));  // 005FCE41 movss xmm0, dword ptr [0x0083EAF4]
    Push(c, c.ecx);  // 005FCE49 push ecx
    c.eax = c.esp;  // 005FCE4A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005FCE4C mov [esp+0x1C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005FCE50 movss [eax], xmm0
    CallAt(c, 0x005E7A60, 0x005FCE59);  // 005FCE54 call 0x005E7A60
    c.esp = c.esp + 0x8u;  // 005FCE59 add esp, 0x08
    CallAt(c, 0x005C9AF0, 0x005FCE61);  // 005FCE5C call 0x005C9AF0
    c.eax = R32(0x921EBCu);  // 005FCE61 mov eax, [0x00921EBC]
    if (c.eax != c.ebp) {  // 005FCE68 jz 0x005FCE6F
        c.eax = c.eax + 0x4u;  // 005FCE6A add eax, 0x04
        goto loc_005FCE71;  // 005FCE6D jmp 0x005FCE71
    }
    c.eax = 0u;  // 005FCE6F xor eax, eax
loc_005FCE71:
    c.esi = R32(c.eax);  // 005FCE71 mov esi, [eax]
    Push(c, 0xCu);  // 005FCE73 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FCE7B);  // 005FCE75 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FCE7B add esp, 0x04
    if (c.eax != c.ebp) {  // 005FCE80 jz 0x005FCE94
        W32(c.eax, 0x7F5BA0u);  // 005FCE82 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D7610u);  // 005FCE88 mov dword ptr [eax+0x04], 0x5D7610
        W32(c.eax + 0x8u, c.esi);  // 005FCE8F mov [eax+0x08], esi
        goto loc_005FCE96;  // 005FCE92 jmp 0x005FCE96
    }
    c.eax = 0u;  // 005FCE94 xor eax, eax
loc_005FCE96:
    Push(c, c.ebp);  // 005FCE96 push ebp
    Push(c, c.eax);  // 005FCE97 push eax
    Push(c, c.esi);  // 005FCE98 push esi
    Push(c, c.ebp);  // 005FCE99 push ebp
    Push(c, c.ebp);  // 005FCE9A push ebp
    Push(c, c.ebp);  // 005FCE9B push ebp
    CallAt(c, R32(0x92216Cu), 0x005FCEA2);  // 005FCE9C call [0x0092216C]
    CallAt(c, 0x005C9DA0, 0x005FCEA7);  // 005FCEA2 call 0x005C9DA0
    c.esp = c.esp + 0x14u;  // 005FCEA7 add esp, 0x14
    c.ecx = c.esp;  // 005FCEAA mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005FCEAC mov [esp+0x18], esp
    Push(c, 0x80D890u);  // 005FCEB0 push 0x80D890
    CallAt(c, 0x0011EB50, 0x005FCEBA);  // 005FCEB5 call 0x0011EB50
    CallAt(c, 0x005C8EF0, 0x005FCEBF);  // 005FCEBA call 0x005C8EF0
    c.esp = c.esp + 0x4u;  // 005FCEBF add esp, 0x04
    W32(c.esp + 0x18u, c.ebp);  // 005FCEC2 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 005FCEC6 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 005FCECA mov [esp+0x20], ebp
    W32(c.esp + 0x44u, c.ebp);  // 005FCECE mov [esp+0x44], ebp
    W32(c.esp + 0x24u, c.ebp);  // 005FCED2 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 005FCED6 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 005FCEDA mov [esp+0x2C], ebp
    c.ebx = 0x1u;  // 005FCEDE mov ebx, 0x01
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 005FCEE3 mov byte ptr [esp+0x44], bl
    c.esi = 0u;  // 005FCEE7 xor esi, esi
    c.esp = c.esp;  // 005FCEE9 lea esp, [esp]
loc_005FCEF0:
    Push(c, c.esi);  // 005FCEF0 push esi
    c.eax = c.esp + 0x14u;  // 005FCEF1 lea eax, [esp+0x14]
    Push(c, 0x80D8C4u);  // 005FCEF5 push 0x80D8C4
    Push(c, c.eax);  // 005FCEFA push eax
    CallAt(c, 0x0011A7D0, 0x005FCF00);  // 005FCEFB call 0x0011A7D0
    Push(c, 0x0u);  // 005FCF00 push 0x00
    Push(c, 0x0u);  // 005FCF02 push 0x00
    Push(c, 0x0u);  // 005FCF04 push 0x00
    Push(c, 0xD786B4Cu);  // 005FCF06 push 0xD786B4C
    Push(c, c.eax);  // 005FCF0B push eax
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 005FCF0C mov byte ptr [esp+0x64], 0x02
    CallAt(c, R32(0x9221C4u), 0x005FCF17);  // 005FCF11 call [0x009221C4]
    c.edi = c.eax;  // 005FCF17 mov edi, eax
    c.eax = R32(c.esp + 0x40u);  // 005FCF19 mov eax, [esp+0x40]
    c.esp = c.esp + 0x20u;  // 005FCF1D add esp, 0x20
    if (c.esi >= c.eax) {  // 005FCF22 jb 0x005FCF35
        c.edx = c.esi + 0x4u;  // 005FCF24 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005FCF27 push edx
        c.eax = c.esi + 0x1u;  // 005FCF28 lea eax, [esi+0x01]
        Push(c, c.eax);  // 005FCF2B push eax
        c.ecx = c.esp + 0x20u;  // 005FCF2C lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FCF35);  // 005FCF30 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x18u);  // 005FCF35 mov ecx, [esp+0x18]
    c.eax = c.ecx + c.esi * 4;  // 005FCF39 lea eax, [ecx+esi*4]
    c.ecx = c.esp + 0x10u;  // 005FCF3C lea ecx, [esp+0x10]
    W32(c.eax, c.edi);  // 005FCF40 mov [eax], edi
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 005FCF42 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x005FCF4B);  // 005FCF46 call 0x0011D640
    Push(c, c.esi);  // 005FCF4B push esi
    c.edx = c.esp + 0x18u;  // 005FCF4C lea edx, [esp+0x18]
    Push(c, 0x80D84Cu);  // 005FCF50 push 0x80D84C
    Push(c, c.edx);  // 005FCF55 push edx
    CallAt(c, 0x0011A7D0, 0x005FCF5B);  // 005FCF56 call 0x0011A7D0
    Push(c, 0x0u);  // 005FCF5B push 0x00
    Push(c, 0x0u);  // 005FCF5D push 0x00
    Push(c, 0x0u);  // 005FCF5F push 0x00
    Push(c, 0xD786B4Cu);  // 005FCF61 push 0xD786B4C
    Push(c, c.eax);  // 005FCF66 push eax
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 005FCF67 mov byte ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221C4u), 0x005FCF72);  // 005FCF6C call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 005FCF72 add esp, 0x20
    ua = c.esi; ub = c.ebp;
    c.edi = c.eax;  // 005FCF77 mov edi, eax
    if (ua >= ub) {  // 005FCF79 jb 0x005FCF90
        c.ecx = c.esi + 0x4u;  // 005FCF7B lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 005FCF7E push ecx
        c.edx = c.esi + 0x1u;  // 005FCF7F lea edx, [esi+0x01]
        Push(c, c.edx);  // 005FCF82 push edx
        c.ecx = c.esp + 0x2Cu;  // 005FCF83 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FCF8C);  // 005FCF87 call 0x00015A90
        c.ebp = R32(c.esp + 0x2Cu);  // 005FCF8C mov ebp, [esp+0x2C]
    }
    c.eax = R32(c.esp + 0x24u);  // 005FCF90 mov eax, [esp+0x24]
    c.eax = c.eax + c.esi * 4;  // 005FCF94 lea eax, [eax+esi*4]
    c.ecx = c.esp + 0x14u;  // 005FCF97 lea ecx, [esp+0x14]
    W32(c.eax, c.edi);  // 005FCF9B mov [eax], edi
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 005FCF9D mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x005FCFA6);  // 005FCFA1 call 0x0011D640
    c.esi = c.esi + 1u;  // 005FCFA6 inc esi
    c.eax = 0u;  // 005FCFA7 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0xCu)) ? 1u : 0u);  // 005FCFAC setl al
    if (c.eax != 0) goto loc_005FCEF0;  // 005FCFB1 jnz 0x005FCEF0
    Push(c, 0x40600000u);  // 005FCFB7 push 0x40600000
    CallAt(c, 0x0011E4F0, 0x005FCFC1);  // 005FCFBC call 0x0011E4F0
    c.xmm[0] = X86Xmm{};  // 005FCFC1 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EF1Cu));  // 005FCFC4 movss xmm1, dword ptr [0x0083EF1C]
    c.esp = c.esp + 0x4u;  // 005FCFCC add esp, 0x04
    ua = c.ebp;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FCFD1 movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FCFD7 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EF3Cu));  // 005FCFDD movss xmm0, dword ptr [0x0083EF3C]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005FCFE5 movss [esp+0x34], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FCFEB movss [esp+0x14], xmm0
    if (int32_t(ua) == 0) {  // 005FCFF1 jnbe 0x005FD003
        Push(c, 0x4u);  // 005FCFF3 push 0x04
        Push(c, c.ebx);  // 005FCFF5 push ebx
        c.ecx = c.esp + 0x2Cu;  // 005FCFF6 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FCFFF);  // 005FCFFA call 0x00015A90
        c.ebp = R32(c.esp + 0x2Cu);  // 005FCFFF mov ebp, [esp+0x2C]
    }
    c.eax = R32(c.esp + 0x20u);  // 005FD003 mov eax, [esp+0x20]
    if (int32_t(c.eax) == 0) {  // 005FD009 jnbe 0x005FD017
        Push(c, 0x4u);  // 005FD00B push 0x04
        Push(c, c.ebx);  // 005FD00D push ebx
        c.ecx = c.esp + 0x20u;  // 005FD00E lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FD017);  // 005FD012 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x18u);  // 005FD017 mov ecx, [esp+0x18]
    c.esi = R32(c.ecx);  // 005FD01B mov esi, [ecx]
    Push(c, 0x24u);  // 005FD01D push 0x24
    CallAt(c, R32(0x922928u), 0x005FD025);  // 005FD01F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FD025 add esp, 0x04
    ua = c.eax;
    c.edi = 0x5F22C0u;  // 005FD02A mov edi, 0x5F22C0
    if (ua != 0) {  // 005FD02F jz 0x005FD06A
        c.edx = R32(c.esp + 0x24u);  // 005FD031 mov edx, [esp+0x24]
        W32(c.eax, 0x808BD0u);  // 005FD035 mov dword ptr [eax], 0x808BD0
        W32(c.eax + 0x4u, c.edi);  // 005FD03B mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005FD03E mov [eax+0x08], esi
        c.ecx = R32(c.edx);  // 005FD041 mov ecx, [edx]
        c.edx = R32(c.esp + 0x14u);  // 005FD043 mov edx, [esp+0x14]
        W32(c.eax + 0xCu, c.ecx);  // 005FD047 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005FD04A mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x30u);  // 005FD04D mov edx, [esp+0x30]
        c.ecx = c.eax + 0x14u;  // 005FD051 lea ecx, [eax+0x14]
        W32(c.ecx, c.edx);  // 005FD054 mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 005FD056 mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.edx);  // 005FD05A mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x38u);  // 005FD05D mov edx, [esp+0x38]
        W32(c.ecx + 0x8u, c.edx);  // 005FD061 mov [ecx+0x08], edx
        W8(c.eax + 0x20u, uint8_t(0x0u));  // 005FD064 mov byte ptr [eax+0x20], 0x00
        goto loc_005FD06C;  // 005FD068 jmp 0x005FD06C
    }
    c.eax = 0u;  // 005FD06A xor eax, eax
loc_005FD06C:
    Push(c, 0x0u);  // 005FD06C push 0x00
    Push(c, c.eax);  // 005FD06E push eax
    Push(c, c.esi);  // 005FD06F push esi
    Push(c, 0x0u);  // 005FD070 push 0x00
    Push(c, 0x0u);  // 005FD072 push 0x00
    Push(c, 0x0u);  // 005FD074 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FD07C);  // 005FD076 call [0x0092216C]
    c.xmm[0] = X86Xmm{};  // 005FD07C xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EF1Cu));  // 005FD07F movss xmm1, dword ptr [0x0083EF1C]
    c.esp = c.esp + 0x18u;  // 005FD087 add esp, 0x18
    ua = c.ebp; ub = c.ebx;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FD08C movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FD092 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x80D8C0u));  // 005FD098 movss xmm0, dword ptr [0x0080D8C0]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005FD0A0 movss [esp+0x34], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FD0A6 movss [esp+0x14], xmm0
    if (ua <= ub) {  // 005FD0AC jnbe 0x005FD0BF
        Push(c, 0x5u);  // 005FD0AE push 0x05
        Push(c, 0x2u);  // 005FD0B0 push 0x02
        c.ecx = c.esp + 0x2Cu;  // 005FD0B2 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FD0BB);  // 005FD0B6 call 0x00015A90
        c.ebp = R32(c.esp + 0x2Cu);  // 005FD0BB mov ebp, [esp+0x2C]
    }
    if (R32(c.esp + 0x20u) <= c.ebx) {  // 005FD0C3 jnbe 0x005FD0D2
        Push(c, 0x5u);  // 005FD0C5 push 0x05
        Push(c, 0x2u);  // 005FD0C7 push 0x02
        c.ecx = c.esp + 0x20u;  // 005FD0C9 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FD0D2);  // 005FD0CD call 0x00015A90
    }
    c.eax = R32(c.esp + 0x18u);  // 005FD0D2 mov eax, [esp+0x18]
    c.esi = R32(c.eax + 0x4u);  // 005FD0D6 mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 005FD0D9 add eax, 0x04
    Push(c, 0x24u);  // 005FD0DC push 0x24
    CallAt(c, R32(0x922928u), 0x005FD0E4);  // 005FD0DE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FD0E4 add esp, 0x04
    if (c.eax != 0) {  // 005FD0E9 jz 0x005FD125
        c.edx = R32(c.esp + 0x14u);  // 005FD0EB mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edi);  // 005FD0EF mov [eax+0x04], edi
        c.edi = R32(c.esp + 0x24u);  // 005FD0F2 mov edi, [esp+0x24]
        W32(c.eax, 0x808BD0u);  // 005FD0F6 mov dword ptr [eax], 0x808BD0
        W32(c.eax + 0x8u, c.esi);  // 005FD0FC mov [eax+0x08], esi
        c.ecx = R32(c.edi + 0x4u);  // 005FD0FF mov ecx, [edi+0x04]
        W32(c.eax + 0xCu, c.ecx);  // 005FD102 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005FD105 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x30u);  // 005FD108 mov edx, [esp+0x30]
        c.ecx = c.eax + 0x14u;  // 005FD10C lea ecx, [eax+0x14]
        W32(c.ecx, c.edx);  // 005FD10F mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 005FD111 mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.edx);  // 005FD115 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x38u);  // 005FD118 mov edx, [esp+0x38]
        W32(c.ecx + 0x8u, c.edx);  // 005FD11C mov [ecx+0x08], edx
        W8(c.eax + 0x20u, uint8_t(0x0u));  // 005FD11F mov byte ptr [eax+0x20], 0x00
        goto loc_005FD12B;  // 005FD123 jmp 0x005FD12B
    }
    c.edi = R32(c.esp + 0x24u);  // 005FD125 mov edi, [esp+0x24]
    c.eax = 0u;  // 005FD129 xor eax, eax
loc_005FD12B:
    Push(c, 0x0u);  // 005FD12B push 0x00
    Push(c, c.eax);  // 005FD12D push eax
    Push(c, c.esi);  // 005FD12E push esi
    Push(c, 0x0u);  // 005FD12F push 0x00
    Push(c, 0x0u);  // 005FD131 push 0x00
    Push(c, 0x0u);  // 005FD133 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FD13B);  // 005FD135 call [0x0092216C]
    c.xmm[0] = X86Xmm{};  // 005FD13B xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EF1Cu));  // 005FD13E movss xmm1, dword ptr [0x0083EF1C]
    c.esp = c.esp + 0x18u;  // 005FD146 add esp, 0x18
    ua = c.ebp; ub = 0x2u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FD14C movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FD152 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x80D844u));  // 005FD158 movss xmm0, dword ptr [0x0080D844]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005FD160 movss [esp+0x34], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FD166 movss [esp+0x14], xmm0
    if (ua <= ub) {  // 005FD16C jnbe 0x005FD183
        Push(c, 0x6u);  // 005FD16E push 0x06
        Push(c, 0x3u);  // 005FD170 push 0x03
        c.ecx = c.esp + 0x2Cu;  // 005FD172 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FD17B);  // 005FD176 call 0x00015A90
        c.edi = R32(c.esp + 0x24u);  // 005FD17B mov edi, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 005FD17F mov ebp, [esp+0x2C]
    }
    if (R32(c.esp + 0x20u) <= 0x2u) {  // 005FD188 jnbe 0x005FD197
        Push(c, 0x6u);  // 005FD18A push 0x06
        Push(c, 0x3u);  // 005FD18C push 0x03
        c.ecx = c.esp + 0x20u;  // 005FD18E lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FD197);  // 005FD192 call 0x00015A90
    }
    c.ebx = R32(c.esp + 0x18u);  // 005FD197 mov ebx, [esp+0x18]
    c.esi = R32(c.ebx + 0x8u);  // 005FD19B mov esi, [ebx+0x08]
    Push(c, 0x24u);  // 005FD19E push 0x24
    CallAt(c, R32(0x922928u), 0x005FD1A6);  // 005FD1A0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FD1A6 add esp, 0x04
    if (c.eax != 0) {  // 005FD1AB jz 0x005FD1E7
        c.edx = R32(c.esp + 0x14u);  // 005FD1AD mov edx, [esp+0x14]
        W32(c.eax, 0x808BD0u);  // 005FD1B1 mov dword ptr [eax], 0x808BD0
        W32(c.eax + 0x4u, 0x5F2610u);  // 005FD1B7 mov dword ptr [eax+0x04], 0x5F2610
        W32(c.eax + 0x8u, c.esi);  // 005FD1BE mov [eax+0x08], esi
        c.ecx = R32(c.edi + 0x8u);  // 005FD1C1 mov ecx, [edi+0x08]
        W32(c.eax + 0xCu, c.ecx);  // 005FD1C4 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005FD1C7 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x30u);  // 005FD1CA mov edx, [esp+0x30]
        c.ecx = c.eax + 0x14u;  // 005FD1CE lea ecx, [eax+0x14]
        W32(c.ecx, c.edx);  // 005FD1D1 mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 005FD1D3 mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.edx);  // 005FD1D7 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x38u);  // 005FD1DA mov edx, [esp+0x38]
        W32(c.ecx + 0x8u, c.edx);  // 005FD1DE mov [ecx+0x08], edx
        W8(c.eax + 0x20u, uint8_t(0x0u));  // 005FD1E1 mov byte ptr [eax+0x20], 0x00
        goto loc_005FD1E9;  // 005FD1E5 jmp 0x005FD1E9
    }
    c.eax = 0u;  // 005FD1E7 xor eax, eax
loc_005FD1E9:
    Push(c, 0x0u);  // 005FD1E9 push 0x00
    Push(c, c.eax);  // 005FD1EB push eax
    Push(c, c.esi);  // 005FD1EC push esi
    Push(c, 0x0u);  // 005FD1ED push 0x00
    Push(c, 0x0u);  // 005FD1EF push 0x00
    Push(c, 0x0u);  // 005FD1F1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FD1F9);  // 005FD1F3 call [0x0092216C]
    c.xmm[0] = X86Xmm{};  // 005FD1F9 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EF1Cu));  // 005FD1FC movss xmm1, dword ptr [0x0083EF1C]
    c.esp = c.esp + 0x18u;  // 005FD204 add esp, 0x18
    ua = c.ebp; ub = 0x3u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FD20A movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FD210 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x80D8BCu));  // 005FD216 movss xmm0, dword ptr [0x0080D8BC]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005FD21E movss [esp+0x34], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FD224 movss [esp+0x14], xmm0
    if (ua <= ub) {  // 005FD22A jnbe 0x005FD241
        Push(c, 0x7u);  // 005FD22C push 0x07
        Push(c, 0x4u);  // 005FD22E push 0x04
        c.ecx = c.esp + 0x2Cu;  // 005FD230 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FD239);  // 005FD234 call 0x00015A90
        c.edi = R32(c.esp + 0x24u);  // 005FD239 mov edi, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 005FD23D mov ebp, [esp+0x2C]
    }
    c.eax = R32(c.esp + 0x20u);  // 005FD241 mov eax, [esp+0x20]
    c.edi = c.edi + 0xCu;  // 005FD245 add edi, 0x0C
    if (c.eax > 0x3u) {  // 005FD24B jbe 0x005FD252
        c.eax = c.ebx + 0xCu;  // 005FD24D lea eax, [ebx+0x0C]
        goto loc_005FD266;  // 005FD250 jmp 0x005FD266
    }
    Push(c, 0x7u);  // 005FD252 push 0x07
    Push(c, 0x4u);  // 005FD254 push 0x04
    c.ecx = c.esp + 0x20u;  // 005FD256 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005FD25F);  // 005FD25A call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 005FD25F mov eax, [esp+0x18]
    c.eax = c.eax + 0xCu;  // 005FD263 add eax, 0x0C
loc_005FD266:
    c.esi = R32(c.eax);  // 005FD266 mov esi, [eax]
    Push(c, 0x20u);  // 005FD268 push 0x20
    CallAt(c, R32(0x922928u), 0x005FD270);  // 005FD26A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FD270 add esp, 0x04
    ua = c.eax;
    c.ebx = 0x5F82C0u;  // 005FD275 mov ebx, 0x5F82C0
    if (ua != 0) {  // 005FD27A jz 0x005FD2AD
        c.edx = R32(c.esp + 0x14u);  // 005FD27C mov edx, [esp+0x14]
        W32(c.eax, 0x808BDCu);  // 005FD280 mov dword ptr [eax], 0x808BDC
        W32(c.eax + 0x4u, c.ebx);  // 005FD286 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 005FD289 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 005FD28C mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 005FD28E mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005FD291 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x30u);  // 005FD294 mov edx, [esp+0x30]
        c.ecx = c.eax + 0x14u;  // 005FD298 lea ecx, [eax+0x14]
        W32(c.ecx, c.edx);  // 005FD29B mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 005FD29D mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.edx);  // 005FD2A1 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x38u);  // 005FD2A4 mov edx, [esp+0x38]
        W32(c.ecx + 0x8u, c.edx);  // 005FD2A8 mov [ecx+0x08], edx
        goto loc_005FD2AF;  // 005FD2AB jmp 0x005FD2AF
    }
    c.eax = 0u;  // 005FD2AD xor eax, eax
loc_005FD2AF:
    Push(c, 0x0u);  // 005FD2AF push 0x00
    Push(c, c.eax);  // 005FD2B1 push eax
    Push(c, c.esi);  // 005FD2B2 push esi
    Push(c, 0x0u);  // 005FD2B3 push 0x00
    Push(c, 0x0u);  // 005FD2B5 push 0x00
    Push(c, 0x0u);  // 005FD2B7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FD2BF);  // 005FD2B9 call [0x0092216C]
    c.xmm[0] = X86Xmm{};  // 005FD2BF xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB64u));  // 005FD2C2 movss xmm1, dword ptr [0x0083EB64]
    c.esp = c.esp + 0x18u;  // 005FD2CA add esp, 0x18
    ua = c.ebp; ub = 0x4u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FD2D0 movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FD2D6 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x80D8B8u));  // 005FD2DC movss xmm0, dword ptr [0x0080D8B8]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005FD2E4 movss [esp+0x34], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FD2EA movss [esp+0x14], xmm0
    if (ua <= ub) {  // 005FD2F0 jnbe 0x005FD303
        Push(c, 0x8u);  // 005FD2F2 push 0x08
        Push(c, 0x5u);  // 005FD2F4 push 0x05
        c.ecx = c.esp + 0x2Cu;  // 005FD2F6 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FD2FF);  // 005FD2FA call 0x00015A90
        c.ebp = R32(c.esp + 0x2Cu);  // 005FD2FF mov ebp, [esp+0x2C]
    }
    if (R32(c.esp + 0x20u) <= 0x4u) {  // 005FD308 jnbe 0x005FD317
        Push(c, 0x8u);  // 005FD30A push 0x08
        Push(c, 0x5u);  // 005FD30C push 0x05
        c.ecx = c.esp + 0x20u;  // 005FD30E lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FD317);  // 005FD312 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x18u);  // 005FD317 mov eax, [esp+0x18]
    c.esi = R32(c.eax + 0x10u);  // 005FD31B mov esi, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 005FD31E add eax, 0x10
    Push(c, 0x20u);  // 005FD321 push 0x20
    CallAt(c, R32(0x922928u), 0x005FD329);  // 005FD323 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FD329 add esp, 0x04
    ua = c.eax;
    c.edi = 0x5F8240u;  // 005FD32E mov edi, 0x5F8240
    if (ua != 0) {  // 005FD333 jz 0x005FD36B
        c.ecx = R32(c.esp + 0x24u);  // 005FD335 mov ecx, [esp+0x24]
        W32(c.eax, 0x808BDCu);  // 005FD339 mov dword ptr [eax], 0x808BDC
        W32(c.eax + 0x4u, c.edi);  // 005FD33F mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005FD342 mov [eax+0x08], esi
        c.edx = R32(c.ecx + 0x10u);  // 005FD345 mov edx, [ecx+0x10]
        c.ecx = R32(c.esp + 0x14u);  // 005FD348 mov ecx, [esp+0x14]
        W32(c.eax + 0xCu, c.edx);  // 005FD34C mov [eax+0x0C], edx
        W32(c.eax + 0x10u, c.ecx);  // 005FD34F mov [eax+0x10], ecx
        c.ecx = R32(c.esp + 0x30u);  // 005FD352 mov ecx, [esp+0x30]
        c.edx = c.eax + 0x14u;  // 005FD356 lea edx, [eax+0x14]
        W32(c.edx, c.ecx);  // 005FD359 mov [edx], ecx
        c.ecx = R32(c.esp + 0x34u);  // 005FD35B mov ecx, [esp+0x34]
        W32(c.edx + 0x4u, c.ecx);  // 005FD35F mov [edx+0x04], ecx
        c.ecx = R32(c.esp + 0x38u);  // 005FD362 mov ecx, [esp+0x38]
        W32(c.edx + 0x8u, c.ecx);  // 005FD366 mov [edx+0x08], ecx
        goto loc_005FD36D;  // 005FD369 jmp 0x005FD36D
    }
    c.eax = 0u;  // 005FD36B xor eax, eax
loc_005FD36D:
    Push(c, 0x0u);  // 005FD36D push 0x00
    Push(c, c.eax);  // 005FD36F push eax
    Push(c, c.esi);  // 005FD370 push esi
    Push(c, 0x0u);  // 005FD371 push 0x00
    Push(c, 0x0u);  // 005FD373 push 0x00
    Push(c, 0x0u);  // 005FD375 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FD37D);  // 005FD377 call [0x0092216C]
    c.xmm[0] = X86Xmm{};  // 005FD37D xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EF1Cu));  // 005FD380 movss xmm1, dword ptr [0x0083EF1C]
    c.esp = c.esp + 0x18u;  // 005FD388 add esp, 0x18
    ua = c.ebp; ub = 0x5u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FD38E movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FD394 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x80D8B4u));  // 005FD39A movss xmm0, dword ptr [0x0080D8B4]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005FD3A2 movss [esp+0x34], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FD3A8 movss [esp+0x14], xmm0
    if (ua <= ub) {  // 005FD3AE jnbe 0x005FD3C1
        Push(c, 0x9u);  // 005FD3B0 push 0x09
        Push(c, 0x6u);  // 005FD3B2 push 0x06
        c.ecx = c.esp + 0x2Cu;  // 005FD3B4 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FD3BD);  // 005FD3B8 call 0x00015A90
        c.ebp = R32(c.esp + 0x2Cu);  // 005FD3BD mov ebp, [esp+0x2C]
    }
    if (R32(c.esp + 0x20u) <= 0x5u) {  // 005FD3C6 jnbe 0x005FD3D5
        Push(c, 0x9u);  // 005FD3C8 push 0x09
        Push(c, 0x6u);  // 005FD3CA push 0x06
        c.ecx = c.esp + 0x20u;  // 005FD3CC lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FD3D5);  // 005FD3D0 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x18u);  // 005FD3D5 mov eax, [esp+0x18]
    c.esi = R32(c.eax + 0x14u);  // 005FD3D9 mov esi, [eax+0x14]
    c.eax = c.eax + 0x14u;  // 005FD3DC add eax, 0x14
    Push(c, 0x20u);  // 005FD3DF push 0x20
    CallAt(c, R32(0x922928u), 0x005FD3E7);  // 005FD3E1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FD3E7 add esp, 0x04
    if (c.eax != 0) {  // 005FD3EC jz 0x005FD424
        c.edx = R32(c.esp + 0x24u);  // 005FD3EE mov edx, [esp+0x24]
        W32(c.eax, 0x808BDCu);  // 005FD3F2 mov dword ptr [eax], 0x808BDC
        W32(c.eax + 0x4u, c.ebx);  // 005FD3F8 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 005FD3FB mov [eax+0x08], esi
        c.ecx = R32(c.edx + 0x14u);  // 005FD3FE mov ecx, [edx+0x14]
        c.edx = R32(c.esp + 0x14u);  // 005FD401 mov edx, [esp+0x14]
        W32(c.eax + 0xCu, c.ecx);  // 005FD405 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005FD408 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x30u);  // 005FD40B mov edx, [esp+0x30]
        c.ecx = c.eax + 0x14u;  // 005FD40F lea ecx, [eax+0x14]
        W32(c.ecx, c.edx);  // 005FD412 mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 005FD414 mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.edx);  // 005FD418 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x38u);  // 005FD41B mov edx, [esp+0x38]
        W32(c.ecx + 0x8u, c.edx);  // 005FD41F mov [ecx+0x08], edx
        goto loc_005FD426;  // 005FD422 jmp 0x005FD426
    }
    c.eax = 0u;  // 005FD424 xor eax, eax
loc_005FD426:
    Push(c, 0x0u);  // 005FD426 push 0x00
    Push(c, c.eax);  // 005FD428 push eax
    Push(c, c.esi);  // 005FD429 push esi
    Push(c, 0x0u);  // 005FD42A push 0x00
    Push(c, 0x0u);  // 005FD42C push 0x00
    Push(c, 0x0u);  // 005FD42E push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FD436);  // 005FD430 call [0x0092216C]
    c.xmm[0] = X86Xmm{};  // 005FD436 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB64u));  // 005FD439 movss xmm1, dword ptr [0x0083EB64]
    c.esp = c.esp + 0x18u;  // 005FD441 add esp, 0x18
    ua = c.ebp; ub = 0x6u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FD447 movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FD44D movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EB90u));  // 005FD453 movss xmm0, dword ptr [0x0083EB90]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005FD45B movss [esp+0x34], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FD461 movss [esp+0x14], xmm0
    if (ua <= ub) {  // 005FD467 jnbe 0x005FD47A
        Push(c, 0xAu);  // 005FD469 push 0x0A
        Push(c, 0x7u);  // 005FD46B push 0x07
        c.ecx = c.esp + 0x2Cu;  // 005FD46D lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FD476);  // 005FD471 call 0x00015A90
        c.ebp = R32(c.esp + 0x2Cu);  // 005FD476 mov ebp, [esp+0x2C]
    }
    ua = R32(c.esp + 0x20u); ub = 0x6u;
    c.ebx = R32(c.esp + 0x24u);  // 005FD47F mov ebx, [esp+0x24]
    if (ua <= ub) {  // 005FD483 jnbe 0x005FD492
        Push(c, 0xAu);  // 005FD485 push 0x0A
        Push(c, 0x7u);  // 005FD487 push 0x07
        c.ecx = c.esp + 0x20u;  // 005FD489 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FD492);  // 005FD48D call 0x00015A90
    }
    c.eax = R32(c.esp + 0x18u);  // 005FD492 mov eax, [esp+0x18]
    c.esi = R32(c.eax + 0x18u);  // 005FD496 mov esi, [eax+0x18]
    c.eax = c.eax + 0x18u;  // 005FD499 add eax, 0x18
    Push(c, 0x20u);  // 005FD49C push 0x20
    CallAt(c, R32(0x922928u), 0x005FD4A4);  // 005FD49E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FD4A4 add esp, 0x04
    if (c.eax != 0) {  // 005FD4A9 jz 0x005FD4DD
        c.edx = R32(c.esp + 0x14u);  // 005FD4AB mov edx, [esp+0x14]
        W32(c.eax, 0x808BDCu);  // 005FD4AF mov dword ptr [eax], 0x808BDC
        W32(c.eax + 0x4u, c.edi);  // 005FD4B5 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005FD4B8 mov [eax+0x08], esi
        c.ecx = R32(c.ebx + 0x18u);  // 005FD4BB mov ecx, [ebx+0x18]
        W32(c.eax + 0xCu, c.ecx);  // 005FD4BE mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005FD4C1 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x30u);  // 005FD4C4 mov edx, [esp+0x30]
        c.ecx = c.eax + 0x14u;  // 005FD4C8 lea ecx, [eax+0x14]
        W32(c.ecx, c.edx);  // 005FD4CB mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 005FD4CD mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.edx);  // 005FD4D1 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x38u);  // 005FD4D4 mov edx, [esp+0x38]
        W32(c.ecx + 0x8u, c.edx);  // 005FD4D8 mov [ecx+0x08], edx
        goto loc_005FD4DF;  // 005FD4DB jmp 0x005FD4DF
    }
    c.eax = 0u;  // 005FD4DD xor eax, eax
loc_005FD4DF:
    Push(c, 0x0u);  // 005FD4DF push 0x00
    Push(c, c.eax);  // 005FD4E1 push eax
    Push(c, c.esi);  // 005FD4E2 push esi
    Push(c, 0x0u);  // 005FD4E3 push 0x00
    Push(c, 0x0u);  // 005FD4E5 push 0x00
    Push(c, 0x0u);  // 005FD4E7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FD4EF);  // 005FD4E9 call [0x0092216C]
    c.xmm[0] = X86Xmm{};  // 005FD4EF xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB64u));  // 005FD4F2 movss xmm1, dword ptr [0x0083EB64]
    c.esp = c.esp + 0x18u;  // 005FD4FA add esp, 0x18
    ua = c.ebp; ub = 0x7u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FD500 movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FD506 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EF3Cu));  // 005FD50C movss xmm0, dword ptr [0x0083EF3C]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005FD514 movss [esp+0x34], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FD51A movss [esp+0x14], xmm0
    if (ua <= ub) {  // 005FD520 jnbe 0x005FD537
        Push(c, 0xBu);  // 005FD522 push 0x0B
        Push(c, 0x8u);  // 005FD524 push 0x08
        c.ecx = c.esp + 0x2Cu;  // 005FD526 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FD52F);  // 005FD52A call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 005FD52F mov ebx, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 005FD533 mov ebp, [esp+0x2C]
    }
    if (R32(c.esp + 0x20u) <= 0x7u) {  // 005FD53C jnbe 0x005FD54B
        Push(c, 0xBu);  // 005FD53E push 0x0B
        Push(c, 0x8u);  // 005FD540 push 0x08
        c.ecx = c.esp + 0x20u;  // 005FD542 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FD54B);  // 005FD546 call 0x00015A90
    }
    c.edi = R32(c.esp + 0x18u);  // 005FD54B mov edi, [esp+0x18]
    c.esi = R32(c.edi + 0x1Cu);  // 005FD54F mov esi, [edi+0x1C]
    Push(c, 0x24u);  // 005FD552 push 0x24
    CallAt(c, R32(0x922928u), 0x005FD55A);  // 005FD554 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FD55A add esp, 0x04
    if (c.eax != 0) {  // 005FD55F jz 0x005FD59B
        c.edx = R32(c.esp + 0x14u);  // 005FD561 mov edx, [esp+0x14]
        W32(c.eax, 0x808BD0u);  // 005FD565 mov dword ptr [eax], 0x808BD0
        W32(c.eax + 0x4u, 0x5F22C0u);  // 005FD56B mov dword ptr [eax+0x04], 0x5F22C0
        W32(c.eax + 0x8u, c.esi);  // 005FD572 mov [eax+0x08], esi
        c.ecx = R32(c.ebx + 0x1Cu);  // 005FD575 mov ecx, [ebx+0x1C]
        W32(c.eax + 0xCu, c.ecx);  // 005FD578 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005FD57B mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x30u);  // 005FD57E mov edx, [esp+0x30]
        c.ecx = c.eax + 0x14u;  // 005FD582 lea ecx, [eax+0x14]
        W32(c.ecx, c.edx);  // 005FD585 mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 005FD587 mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.edx);  // 005FD58B mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x38u);  // 005FD58E mov edx, [esp+0x38]
        W32(c.ecx + 0x8u, c.edx);  // 005FD592 mov [ecx+0x08], edx
        W8(c.eax + 0x20u, uint8_t(0x0u));  // 005FD595 mov byte ptr [eax+0x20], 0x00
        goto loc_005FD59D;  // 005FD599 jmp 0x005FD59D
    }
    c.eax = 0u;  // 005FD59B xor eax, eax
loc_005FD59D:
    Push(c, 0x0u);  // 005FD59D push 0x00
    Push(c, c.eax);  // 005FD59F push eax
    Push(c, c.esi);  // 005FD5A0 push esi
    Push(c, 0x0u);  // 005FD5A1 push 0x00
    Push(c, 0x0u);  // 005FD5A3 push 0x00
    Push(c, 0x0u);  // 005FD5A5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FD5AD);  // 005FD5A7 call [0x0092216C]
    c.xmm[0] = X86Xmm{};  // 005FD5AD xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB64u));  // 005FD5B0 movss xmm1, dword ptr [0x0083EB64]
    c.esp = c.esp + 0x18u;  // 005FD5B8 add esp, 0x18
    ua = c.ebp; ub = 0x8u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FD5BE movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FD5C4 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x80D8B0u));  // 005FD5CA movss xmm0, dword ptr [0x0080D8B0]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005FD5D2 movss [esp+0x34], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FD5D8 movss [esp+0x14], xmm0
    if (ua <= ub) {  // 005FD5DE jnbe 0x005FD5F5
        Push(c, 0xCu);  // 005FD5E0 push 0x0C
        Push(c, 0x9u);  // 005FD5E2 push 0x09
        c.ecx = c.esp + 0x2Cu;  // 005FD5E4 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FD5ED);  // 005FD5E8 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 005FD5ED mov ebx, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 005FD5F1 mov ebp, [esp+0x2C]
    }
    if (R32(c.esp + 0x20u) <= 0x8u) {  // 005FD5FA jnbe 0x005FD60D
        Push(c, 0xCu);  // 005FD5FC push 0x0C
        Push(c, 0x9u);  // 005FD5FE push 0x09
        c.ecx = c.esp + 0x20u;  // 005FD600 lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FD609);  // 005FD604 call 0x00015A90
        c.edi = R32(c.esp + 0x18u);  // 005FD609 mov edi, [esp+0x18]
    }
    c.esi = R32(c.edi + 0x20u);  // 005FD60D mov esi, [edi+0x20]
    Push(c, 0x24u);  // 005FD610 push 0x24
    CallAt(c, R32(0x922928u), 0x005FD618);  // 005FD612 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FD618 add esp, 0x04
    if (c.eax != 0) {  // 005FD61D jz 0x005FD659
        c.edx = R32(c.esp + 0x14u);  // 005FD61F mov edx, [esp+0x14]
        W32(c.eax, 0x808BD0u);  // 005FD623 mov dword ptr [eax], 0x808BD0
        W32(c.eax + 0x4u, 0x5F1E80u);  // 005FD629 mov dword ptr [eax+0x04], 0x5F1E80
        W32(c.eax + 0x8u, c.esi);  // 005FD630 mov [eax+0x08], esi
        c.ecx = R32(c.ebx + 0x20u);  // 005FD633 mov ecx, [ebx+0x20]
        W32(c.eax + 0xCu, c.ecx);  // 005FD636 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005FD639 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x30u);  // 005FD63C mov edx, [esp+0x30]
        c.ecx = c.eax + 0x14u;  // 005FD640 lea ecx, [eax+0x14]
        W32(c.ecx, c.edx);  // 005FD643 mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 005FD645 mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.edx);  // 005FD649 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x38u);  // 005FD64C mov edx, [esp+0x38]
        W32(c.ecx + 0x8u, c.edx);  // 005FD650 mov [ecx+0x08], edx
        W8(c.eax + 0x20u, uint8_t(0x0u));  // 005FD653 mov byte ptr [eax+0x20], 0x00
        goto loc_005FD65B;  // 005FD657 jmp 0x005FD65B
    }
    c.eax = 0u;  // 005FD659 xor eax, eax
loc_005FD65B:
    Push(c, 0x0u);  // 005FD65B push 0x00
    Push(c, c.eax);  // 005FD65D push eax
    Push(c, c.esi);  // 005FD65E push esi
    Push(c, 0x0u);  // 005FD65F push 0x00
    Push(c, 0x0u);  // 005FD661 push 0x00
    Push(c, 0x0u);  // 005FD663 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FD66B);  // 005FD665 call [0x0092216C]
    c.xmm[0] = X86Xmm{};  // 005FD66B xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EF1Cu));  // 005FD66E movss xmm1, dword ptr [0x0083EF1C]
    c.esp = c.esp + 0x18u;  // 005FD676 add esp, 0x18
    ua = c.ebp; ub = 0x9u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FD67C movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FD682 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x80D8ACu));  // 005FD688 movss xmm0, dword ptr [0x0080D8AC]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005FD690 movss [esp+0x34], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FD696 movss [esp+0x14], xmm0
    if (ua <= ub) {  // 005FD69C jnbe 0x005FD6B3
        Push(c, 0xDu);  // 005FD69E push 0x0D
        Push(c, 0xAu);  // 005FD6A0 push 0x0A
        c.ecx = c.esp + 0x2Cu;  // 005FD6A2 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FD6AB);  // 005FD6A6 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 005FD6AB mov ebx, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 005FD6AF mov ebp, [esp+0x2C]
    }
    if (R32(c.esp + 0x20u) <= 0x9u) {  // 005FD6B8 jnbe 0x005FD6CB
        Push(c, 0xDu);  // 005FD6BA push 0x0D
        Push(c, 0xAu);  // 005FD6BC push 0x0A
        c.ecx = c.esp + 0x20u;  // 005FD6BE lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FD6C7);  // 005FD6C2 call 0x00015A90
        c.edi = R32(c.esp + 0x18u);  // 005FD6C7 mov edi, [esp+0x18]
    }
    c.esi = R32(c.edi + 0x24u);  // 005FD6CB mov esi, [edi+0x24]
    Push(c, 0x20u);  // 005FD6CE push 0x20
    CallAt(c, R32(0x922928u), 0x005FD6D6);  // 005FD6D0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FD6D6 add esp, 0x04
    if (c.eax != 0) {  // 005FD6DB jz 0x005FD713
        c.edx = R32(c.esp + 0x14u);  // 005FD6DD mov edx, [esp+0x14]
        W32(c.eax, 0x808BDCu);  // 005FD6E1 mov dword ptr [eax], 0x808BDC
        W32(c.eax + 0x4u, 0x5F8280u);  // 005FD6E7 mov dword ptr [eax+0x04], 0x5F8280
        W32(c.eax + 0x8u, c.esi);  // 005FD6EE mov [eax+0x08], esi
        c.ecx = R32(c.ebx + 0x24u);  // 005FD6F1 mov ecx, [ebx+0x24]
        W32(c.eax + 0xCu, c.ecx);  // 005FD6F4 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005FD6F7 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x30u);  // 005FD6FA mov edx, [esp+0x30]
        c.ecx = c.eax + 0x14u;  // 005FD6FE lea ecx, [eax+0x14]
        W32(c.ecx, c.edx);  // 005FD701 mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 005FD703 mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.edx);  // 005FD707 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x38u);  // 005FD70A mov edx, [esp+0x38]
        W32(c.ecx + 0x8u, c.edx);  // 005FD70E mov [ecx+0x08], edx
        goto loc_005FD715;  // 005FD711 jmp 0x005FD715
    }
    c.eax = 0u;  // 005FD713 xor eax, eax
loc_005FD715:
    Push(c, 0x0u);  // 005FD715 push 0x00
    Push(c, c.eax);  // 005FD717 push eax
    Push(c, c.esi);  // 005FD718 push esi
    Push(c, 0x0u);  // 005FD719 push 0x00
    Push(c, 0x0u);  // 005FD71B push 0x00
    Push(c, 0x0u);  // 005FD71D push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FD725);  // 005FD71F call [0x0092216C]
    c.xmm[0] = X86Xmm{};  // 005FD725 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x80D844u));  // 005FD728 movss xmm1, dword ptr [0x0080D844]
    c.esp = c.esp + 0x18u;  // 005FD730 add esp, 0x18
    ua = c.ebp; ub = 0xAu;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FD736 movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FD73C movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x80D8A8u));  // 005FD742 movss xmm0, dword ptr [0x0080D8A8]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005FD74A movss [esp+0x34], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FD750 movss [esp+0x14], xmm0
    if (ua <= ub) {  // 005FD756 jnbe 0x005FD76D
        Push(c, 0xEu);  // 005FD758 push 0x0E
        Push(c, 0xBu);  // 005FD75A push 0x0B
        c.ecx = c.esp + 0x2Cu;  // 005FD75C lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FD765);  // 005FD760 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 005FD765 mov ebx, [esp+0x24]
        c.ebp = R32(c.esp + 0x2Cu);  // 005FD769 mov ebp, [esp+0x2C]
    }
    if (R32(c.esp + 0x20u) > 0xAu) {  // 005FD772 jbe 0x005FD779
        c.eax = c.edi + 0x28u;  // 005FD774 lea eax, [edi+0x28]
        goto loc_005FD78D;  // 005FD777 jmp 0x005FD78D
    }
    Push(c, 0xEu);  // 005FD779 push 0x0E
    Push(c, 0xBu);  // 005FD77B push 0x0B
    c.ecx = c.esp + 0x20u;  // 005FD77D lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005FD786);  // 005FD781 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 005FD786 mov eax, [esp+0x18]
    c.eax = c.eax + 0x28u;  // 005FD78A add eax, 0x28
loc_005FD78D:
    c.esi = R32(c.eax);  // 005FD78D mov esi, [eax]
    Push(c, 0x24u);  // 005FD78F push 0x24
    CallAt(c, R32(0x922928u), 0x005FD797);  // 005FD791 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FD797 add esp, 0x04
    ua = c.eax;
    c.edi = 0x5F20A0u;  // 005FD79C mov edi, 0x5F20A0
    if (ua != 0) {  // 005FD7A1 jz 0x005FD7D9
        c.edx = R32(c.esp + 0x14u);  // 005FD7A3 mov edx, [esp+0x14]
        W32(c.eax, 0x808BD0u);  // 005FD7A7 mov dword ptr [eax], 0x808BD0
        W32(c.eax + 0x4u, c.edi);  // 005FD7AD mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005FD7B0 mov [eax+0x08], esi
        c.ecx = R32(c.ebx + 0x28u);  // 005FD7B3 mov ecx, [ebx+0x28]
        W32(c.eax + 0xCu, c.ecx);  // 005FD7B6 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005FD7B9 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x30u);  // 005FD7BC mov edx, [esp+0x30]
        c.ecx = c.eax + 0x14u;  // 005FD7C0 lea ecx, [eax+0x14]
        W32(c.ecx, c.edx);  // 005FD7C3 mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 005FD7C5 mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.edx);  // 005FD7C9 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x38u);  // 005FD7CC mov edx, [esp+0x38]
        W32(c.ecx + 0x8u, c.edx);  // 005FD7D0 mov [ecx+0x08], edx
        W8(c.eax + 0x20u, uint8_t(0x0u));  // 005FD7D3 mov byte ptr [eax+0x20], 0x00
        goto loc_005FD7DB;  // 005FD7D7 jmp 0x005FD7DB
    }
    c.eax = 0u;  // 005FD7D9 xor eax, eax
loc_005FD7DB:
    Push(c, 0x0u);  // 005FD7DB push 0x00
    Push(c, c.eax);  // 005FD7DD push eax
    Push(c, c.esi);  // 005FD7DE push esi
    Push(c, 0x0u);  // 005FD7DF push 0x00
    Push(c, 0x0u);  // 005FD7E1 push 0x00
    Push(c, 0x0u);  // 005FD7E3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FD7EB);  // 005FD7E5 call [0x0092216C]
    c.xmm[0] = X86Xmm{};  // 005FD7EB xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB3Cu));  // 005FD7EE movss xmm1, dword ptr [0x0083EB3C]
    c.esp = c.esp + 0x18u;  // 005FD7F6 add esp, 0x18
    ua = c.ebp; ub = 0xBu;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FD7FC movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FD802 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EB60u));  // 005FD808 movss xmm0, dword ptr [0x0083EB60]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 005FD810 movss [esp+0x34], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005FD816 movss [esp+0x14], xmm0
    if (ua <= ub) {  // 005FD81C jnbe 0x005FD82F
        Push(c, 0xFu);  // 005FD81E push 0x0F
        Push(c, 0xCu);  // 005FD820 push 0x0C
        c.ecx = c.esp + 0x2Cu;  // 005FD822 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x005FD82B);  // 005FD826 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 005FD82B mov ebx, [esp+0x24]
    }
    if (R32(c.esp + 0x20u) <= 0xBu) {  // 005FD834 jnbe 0x005FD843
        Push(c, 0xFu);  // 005FD836 push 0x0F
        Push(c, 0xCu);  // 005FD838 push 0x0C
        c.ecx = c.esp + 0x20u;  // 005FD83A lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x005FD843);  // 005FD83E call 0x00015A90
    }
    c.ebp = R32(c.esp + 0x18u);  // 005FD843 mov ebp, [esp+0x18]
    c.esi = R32(c.ebp + 0x2Cu);  // 005FD847 mov esi, [ebp+0x2C]
    Push(c, 0x24u);  // 005FD84A push 0x24
    CallAt(c, R32(0x922928u), 0x005FD852);  // 005FD84C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FD852 add esp, 0x04
    if (c.eax != 0) {  // 005FD857 jz 0x005FD88F
        c.edx = R32(c.esp + 0x14u);  // 005FD859 mov edx, [esp+0x14]
        W32(c.eax, 0x808BD0u);  // 005FD85D mov dword ptr [eax], 0x808BD0
        W32(c.eax + 0x4u, c.edi);  // 005FD863 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005FD866 mov [eax+0x08], esi
        c.ecx = R32(c.ebx + 0x2Cu);  // 005FD869 mov ecx, [ebx+0x2C]
        W32(c.eax + 0xCu, c.ecx);  // 005FD86C mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 005FD86F mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x30u);  // 005FD872 mov edx, [esp+0x30]
        c.ecx = c.eax + 0x14u;  // 005FD876 lea ecx, [eax+0x14]
        W32(c.ecx, c.edx);  // 005FD879 mov [ecx], edx
        c.edx = R32(c.esp + 0x34u);  // 005FD87B mov edx, [esp+0x34]
        W32(c.ecx + 0x4u, c.edx);  // 005FD87F mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x38u);  // 005FD882 mov edx, [esp+0x38]
        W32(c.ecx + 0x8u, c.edx);  // 005FD886 mov [ecx+0x08], edx
        W8(c.eax + 0x20u, uint8_t(0x0u));  // 005FD889 mov byte ptr [eax+0x20], 0x00
        goto loc_005FD891;  // 005FD88D jmp 0x005FD891
    }
    c.eax = 0u;  // 005FD88F xor eax, eax
loc_005FD891:
    Push(c, 0x0u);  // 005FD891 push 0x00
    Push(c, c.eax);  // 005FD893 push eax
    Push(c, c.esi);  // 005FD894 push esi
    Push(c, 0x0u);  // 005FD895 push 0x00
    Push(c, 0x0u);  // 005FD897 push 0x00
    Push(c, 0x0u);  // 005FD899 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FD8A1);  // 005FD89B call [0x0092216C]
    Push(c, 0x42AC0000u);  // 005FD8A1 push 0x42AC0000
    CallAt(c, 0x0011E4F0, 0x005FD8AB);  // 005FD8A6 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005FD8AB mov eax, [0x00921EBC]
    c.esp = c.esp + 0x1Cu;  // 005FD8B0 add esp, 0x1C
    if (c.eax != 0) {  // 005FD8B5 jz 0x005FD8BC
        c.eax = c.eax + 0x4u;  // 005FD8B7 add eax, 0x04
        goto loc_005FD8BE;  // 005FD8BA jmp 0x005FD8BE
    }
    c.eax = 0u;  // 005FD8BC xor eax, eax
loc_005FD8BE:
    c.esi = R32(c.eax);  // 005FD8BE mov esi, [eax]
    Push(c, 0xCu);  // 005FD8C0 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FD8C8);  // 005FD8C2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FD8C8 add esp, 0x04
    if (c.eax != 0) {  // 005FD8CD jz 0x005FD8E1
        W32(c.eax, 0x7F5BA0u);  // 005FD8CF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5C3230u);  // 005FD8D5 mov dword ptr [eax+0x04], 0x5C3230
        W32(c.eax + 0x8u, c.esi);  // 005FD8DC mov [eax+0x08], esi
        goto loc_005FD8E3;  // 005FD8DF jmp 0x005FD8E3
    }
    c.eax = 0u;  // 005FD8E1 xor eax, eax
loc_005FD8E3:
    Push(c, 0x0u);  // 005FD8E3 push 0x00
    Push(c, c.eax);  // 005FD8E5 push eax
    Push(c, c.esi);  // 005FD8E6 push esi
    Push(c, 0x0u);  // 005FD8E7 push 0x00
    Push(c, 0x0u);  // 005FD8E9 push 0x00
    Push(c, 0x0u);  // 005FD8EB push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FD8F3);  // 005FD8ED call [0x0092216C]
    Push(c, 0x41200000u);  // 005FD8F3 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x005FD8FD);  // 005FD8F8 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 005FD8FD add esp, 0x1C
    CallAt(c, 0x005FA960, 0x005FD905);  // 005FD900 call 0x005FA960
    ua = c.ebx;
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 005FD907 mov byte ptr [esp+0x44], 0x00
    if (ua != 0) {  // 005FD90C jz 0x005FD917
        Push(c, c.ebx);  // 005FD90E push ebx
        CallAt(c, 0x002F5E10, 0x005FD914);  // 005FD90F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005FD914 add esp, 0x04
    }
    ua = c.ebp;
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 005FD919 mov dword ptr [esp+0x44], 0xFFFFFFFF
    if (ua != 0) {  // 005FD921 jz 0x005FD92C
        Push(c, c.ebp);  // 005FD923 push ebp
        CallAt(c, 0x002F5E10, 0x005FD929);  // 005FD924 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005FD929 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 005FD92C mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 005FD930 pop edi
    c.esi = Pop(c);  // 005FD931 pop esi
    c.ebp = Pop(c);  // 005FD932 pop ebp
    W32(c.fs_base, c.ecx);  // 005FD933 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005FD93A pop ebx
    c.esp = c.esp + 0x38u;  // 005FD93B add esp, 0x38
    return Ret(c);  // 005FD93E ret
}

// BroLvl_gela_SetupEvent1Dukws (005FE850): calls the script interface's GScr_SetCvarInt ("r_zfar"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_zone01"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_dyn_vehicles1"), the script interface's GScr_GetEntArray ("posDukw_evnt01_A"), the script interface's ScrEnt_GetAngles ("dukw", "entDukw_evnt01_A", "v_dukw"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_SpawnVehicle, the script interface's ScrEnt_SetTargetname ("entDukw_evnt01_A"), the script interface's Ent_SetFlag20000000, Scr_WaitFrames, the script interface's GScr_GetEntArray ("posDukw_evnt01_B"), the script interface's ScrEnt_GetAngles ("dukw", "entDukw_evnt01_B", "v_dukw_prop_covered"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_SpawnVehicle, the script interface's ScrEnt_SetTargetname ("entDukw_evnt01_B"), Scr_WaitFrames, the script interface's GScr_GetEntArray ("posDukw_evnt01_C_spawn_checkpoint"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("v_dukw_prop_covered"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's ScrEnt_SetTargetname ("entDukw_evnt01_C"), the script interface's GScr_GetEntArray ("dukw_driver_spawner"), the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("dukw_driver"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("dukw_gunner_spawner"), the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname ("dukw_gunner"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroScr_PutGunInHand (2 times), the script interface's GScr_GetTagOrigin ("tag_driver"), the script interface's GScr_ActorTryTeleport, the script interface's GScr_LinkToTagWithOffset ("tag_driver"), the script interface's GScr_GetTagOrigin ("tag_gunner"), the script interface's GScr_ActorTryTeleport, the script interface's GScr_LinkToTagWithOffset ("tag_gunner"), the script interface's GScr_GetTagOrigin ("tag_passenger1"), the script interface's GScr_ActorTryTeleport, the script interface's GScr_LinkToTagWithOffset ("tag_passenger1"), the script interface's GScr_GetTagOrigin ("tag_passenger2"), the script interface's GScr_ActorTryTeleport, the script interface's GScr_LinkToTagWithOffset ("tag_passenger2"), the script interface's GScr_GetTagOrigin ("tag_passenger3"), the script interface's GScr_ActorTryTeleport, the script interface's GScr_LinkToTagWithOffset ("tag_passenger3"), the script interface's GScr_GetTagOrigin ("tag_passenger4"), the script interface's GScr_ActorTryTeleport, the script interface's GScr_LinkToTagWithOffset ("tag_passenger4"), the script interface's GScr_GetTagOrigin ("tag_player"), the script interface's Player_Teleport, the script interface's GScr_SetEntFlag4000000 (2 times), DynArray_Resize, the script interface's GScr_SetEntFlag4000000, Scr_WaitFrames, the script interface's GScr_PlayerAllowPmFlag200000, the script interface's GScr_PlayerAllowPmFlag100000, the script interface's GScr_PlayerAllowPmFlag80000, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_SetHealth, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_SetHealth, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetVehicleNode ("targetname", "path_evnt01_DukwA_checkpoint"), the script interface's GScr_Vehicle_AttachPath, the script interface's ScrIface_Alloc, a tail jump to 0x5FF885, the script interface's Scr_CreateThread, Scr_WaitFrames, the script interface's GScr_GetVehicleNode ("targetname", "path_evnt01_DukwB_checkpoint"), the script interface's GScr_GetEntArray ("entDukw_evnt01_B"), Scr_WaitFrames, the script interface's GScr_Vehicle_AttachPath, the script interface's ScrIface_Alloc, a tail jump to 0x5FF972, the script interface's Scr_CreateThread, the script interface's GScr_Vehicle_StartPath (2 times), Scr_Wait, the script interface's ScrIface_Alloc, a tail jump to 0x5FF9BD, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, a tail jump to 0x5FF9F0, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("entDukw_evnt01_C"), the script interface's ScrIface_Alloc, a tail jump to 0x5FFA64, the script interface's Scr_CreateThread, Scr_WaitFrames, the script interface's GScr_GetEntArray ("pos_event01_dukwC"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, the script interface's ScrIface_Alloc, a tail jump to 0x5FFB1A, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, a tail jump to 0x5FFB4D, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, a tail jump to 0x5FFB81, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, a tail jump to 0x5FFBB0, the script interface's Scr_CreateThread, a tail jump to 0x5FFBD3, the script interface's ScrIface_Alloc, a tail jump to 0x5FFBF8, the script interface's Scr_CreateThread, a tail jump to 0x5FFC1B, the script interface's ScrIface_Alloc, a tail jump to 0x5FFC55, the script interface's Scr_CreateThread, Scr_Wait, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, a tail jump to 0x5FFCB3, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x3E800000, 0x40E00000, 0x3DCCCCCD, 0x2EC03440); sets to 1 the byte +0x68 of an object it holds (the level object for a notify); threads of BroScr_MagicBulletShieldDefault, BroLvl_gela_DroneMuzzleUntilEnd, BroLvl_gela_DukwDriver, BroLvl_gela_DukwGunner_2, BroLvl_gela_DukwPassenger1, BroLvl_gela_DukwPassenger2, BroLvl_gela_DukwPassenger3, BroLvl_gela_DukwPassenger4, BroLvl_gela_DukwProp, BroLvl_gela_DukwGunnerDrone; in an SEH frame, its script strings released
void BroLvl_gela_SetupEvent1Dukws(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005FE850 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005FE856 push 0xFFFFFFFF
    Push(c, 0x352CF1u);  // 005FE858 push 0x352CF1
    Push(c, c.eax);  // 005FE85D push eax
    W32(c.fs_base, c.esp);  // 005FE85E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 005FE865 sub esp, 0x50
    Push(c, c.ebx);  // 005FE868 push ebx
    Push(c, c.ebp);  // 005FE869 push ebp
    Push(c, c.esi);  // 005FE86A push esi
    Push(c, c.edi);  // 005FE86B push edi
    Push(c, 0x3A98u);  // 005FE86C push 0x3A98
    Push(c, 0x83C34Cu);  // 005FE871 push 0x83C34C
    CallAt(c, R32(0x9222E8u), 0x005FE87C);  // 005FE876 call [0x009222E8]
    c.eax = R32(0x921EBCu);  // 005FE87C mov eax, [0x00921EBC]
    c.esp = c.esp + 0x8u;  // 005FE881 add esp, 0x08
    if (c.eax != 0) {  // 005FE886 jz 0x005FE88D
        c.eax = c.eax + 0x4u;  // 005FE888 add eax, 0x04
        goto loc_005FE88F;  // 005FE88B jmp 0x005FE88F
    }
    c.eax = 0u;  // 005FE88D xor eax, eax
loc_005FE88F:
    LoadSS(c, 0, R32(0x83EB98u));  // 005FE88F movss xmm0, dword ptr [0x0083EB98]
    c.esi = R32(c.eax);  // 005FE897 mov esi, [eax]
    Push(c, 0x10u);  // 005FE899 push 0x10
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005FE89B movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922928u), 0x005FE8A7);  // 005FE8A1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FE8A7 add esp, 0x04
    if (c.eax != 0) {  // 005FE8AC jz 0x005FE8C7
        c.ecx = R32(c.esp + 0x18u);  // 005FE8AE mov ecx, [esp+0x18]
        W32(c.eax, 0x7F4A70u);  // 005FE8B2 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x5BE1B0u);  // 005FE8B8 mov dword ptr [eax+0x04], 0x5BE1B0
        W32(c.eax + 0x8u, c.esi);  // 005FE8BF mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 005FE8C2 mov [eax+0x0C], ecx
        goto loc_005FE8C9;  // 005FE8C5 jmp 0x005FE8C9
    }
    c.eax = 0u;  // 005FE8C7 xor eax, eax
loc_005FE8C9:
    Push(c, 0x0u);  // 005FE8C9 push 0x00
    Push(c, c.eax);  // 005FE8CB push eax
    Push(c, c.esi);  // 005FE8CC push esi
    Push(c, 0x0u);  // 005FE8CD push 0x00
    Push(c, 0x0u);  // 005FE8CF push 0x00
    Push(c, 0x0u);  // 005FE8D1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FE8D9);  // 005FE8D3 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005FE8D9 add esp, 0x14
    c.ecx = c.esp;  // 005FE8DC mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 005FE8DE mov [esp+0x30], esp
    Push(c, 0x80BBA0u);  // 005FE8E2 push 0x80BBA0
    CallAt(c, 0x0011EB50, 0x005FE8EC);  // 005FE8E7 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005FE8F1);  // 005FE8EC call 0x005BD800
    c.ecx = c.esp;  // 005FE8F1 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 005FE8F3 mov [esp+0x30], esp
    Push(c, 0x808F48u);  // 005FE8F7 push 0x808F48
    CallAt(c, 0x0011EB50, 0x005FE901);  // 005FE8FC call 0x0011EB50
    CallAt(c, 0x005BD800, 0x005FE906);  // 005FE901 call 0x005BD800
    c.esp = c.esp + 0x4u;  // 005FE906 add esp, 0x04
    Push(c, 0x80D518u);  // 005FE909 push 0x80D518
    c.ecx = c.esp + 0x18u;  // 005FE90E lea ecx, [esp+0x18]
    c.ebp = c.eax;  // 005FE912 mov ebp, eax
    CallAt(c, 0x0011EB50, 0x005FE919);  // 005FE914 call 0x0011EB50
    Push(c, 0x0u);  // 005FE919 push 0x00
    Push(c, 0x0u);  // 005FE91B push 0x00
    Push(c, 0x0u);  // 005FE91D push 0x00
    c.edx = c.esp + 0x20u;  // 005FE91F lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005FE923 push 0xD786B4C
    Push(c, c.edx);  // 005FE928 push edx
    W32(c.esp + 0x7Cu, 0x0u);  // 005FE929 mov dword ptr [esp+0x7C], 0x00
    CallAt(c, R32(0x9221C4u), 0x005FE937);  // 005FE931 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005FE937 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005FE93A add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005FE93D lea ecx, [esp+0x14]
    c.esi = c.eax;  // 005FE941 mov esi, eax
    W32(c.esp + 0x68u, c.edi);  // 005FE943 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FE94C);  // 005FE947 call 0x0011D640
    Push(c, 0x80D510u);  // 005FE94C push 0x80D510
    c.ecx = c.esp + 0x28u;  // 005FE951 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x005FE95A);  // 005FE955 call 0x0011EB50
    c.ebx = c.eax;  // 005FE95A mov ebx, eax
    Push(c, 0x80A5F4u);  // 005FE95C push 0x80A5F4
    c.ecx = c.esp + 0x24u;  // 005FE961 lea ecx, [esp+0x24]
    W32(c.esp + 0x6Cu, 0x1u);  // 005FE965 mov dword ptr [esp+0x6C], 0x01
    CallAt(c, 0x0011EB50, 0x005FE972);  // 005FE96D call 0x0011EB50
    W32(c.esp + 0x18u, c.eax);  // 005FE972 mov [esp+0x18], eax
    Push(c, 0x80A370u);  // 005FE976 push 0x80A370
    c.ecx = c.esp + 0x20u;  // 005FE97B lea ecx, [esp+0x20]
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 005FE97F mov byte ptr [esp+0x6C], 0x02
    CallAt(c, 0x0011EB50, 0x005FE989);  // 005FE984 call 0x0011EB50
    W32(c.esp + 0x14u, c.eax);  // 005FE989 mov [esp+0x14], eax
    c.eax = c.esp + 0x48u;  // 005FE98D lea eax, [esp+0x48]
    Push(c, c.esi);  // 005FE991 push esi
    Push(c, c.eax);  // 005FE992 push eax
    W8(c.esp + 0x70u, uint8_t(0x3u));  // 005FE993 mov byte ptr [esp+0x70], 0x03
    CallAt(c, R32(0x922BA0u), 0x005FE99E);  // 005FE998 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 005FE99E mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 005FE9A0 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 005FE9A4 mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 005FE9A7 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 005FE9AB mov eax, [eax+0x08]
    c.ecx = c.esp + 0x5Cu;  // 005FE9AE lea ecx, [esp+0x5C]
    Push(c, c.esi);  // 005FE9B2 push esi
    Push(c, c.ecx);  // 005FE9B3 push ecx
    W32(c.esp + 0x48u, c.eax);  // 005FE9B4 mov [esp+0x48], eax
    CallAt(c, R32(0x922B20u), 0x005FE9BE);  // 005FE9B8 call [0x00922B20]
    c.edx = R32(c.eax);  // 005FE9BE mov edx, [eax]
    W32(c.esp + 0x4Cu, c.edx);  // 005FE9C0 mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x4u);  // 005FE9C4 mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.ecx);  // 005FE9C7 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x8u);  // 005FE9CB mov edx, [eax+0x08]
    Push(c, c.ebp);  // 005FE9CE push ebp
    c.eax = c.esp + 0x44u;  // 005FE9CF lea eax, [esp+0x44]
    Push(c, c.eax);  // 005FE9D3 push eax
    c.ecx = c.esp + 0x54u;  // 005FE9D4 lea ecx, [esp+0x54]
    W32(c.esp + 0x5Cu, c.edx);  // 005FE9D8 mov [esp+0x5C], edx
    Push(c, c.ecx);  // 005FE9DC push ecx
    c.edx = R32(c.esp + 0x34u);  // 005FE9DD mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x30u);  // 005FE9E1 mov eax, [esp+0x30]
    Push(c, c.ebx);  // 005FE9E5 push ebx
    Push(c, c.edx);  // 005FE9E6 push edx
    Push(c, c.eax);  // 005FE9E7 push eax
    CallAt(c, R32(0x9222FCu), 0x005FE9EE);  // 005FE9E8 call [0x009222FC]
    c.esp = c.esp + 0x28u;  // 005FE9EE add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 005FE9F1 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 005FE9F5 mov esi, eax
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 005FE9F7 mov byte ptr [esp+0x68], 0x02
    CallAt(c, 0x0011D640, 0x005FEA01);  // 005FE9FC call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 005FEA01 lea ecx, [esp+0x20]
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 005FEA05 mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011D640, 0x005FEA0F);  // 005FEA0A call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 005FEA0F lea ecx, [esp+0x24]
    W32(c.esp + 0x68u, c.edi);  // 005FEA13 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FEA1C);  // 005FEA17 call 0x0011D640
    Push(c, 0x80A5F4u);  // 005FEA1C push 0x80A5F4
    c.ecx = c.esp + 0x28u;  // 005FEA21 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x005FEA2A);  // 005FEA25 call 0x0011EB50
    Push(c, c.ecx);  // 005FEA2A push ecx
    c.ecx = c.esp;  // 005FEA2B mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 005FEA2D mov [esp+0x30], esp
    Push(c, c.eax);  // 005FEA31 push eax
    W32(c.esp + 0x70u, 0x4u);  // 005FEA32 mov dword ptr [esp+0x70], 0x04
    CallAt(c, 0x0011D5E0, 0x005FEA3F);  // 005FEA3A call 0x0011D5E0
    Push(c, c.esi);  // 005FEA3F push esi
    CallAt(c, R32(0x922B54u), 0x005FEA46);  // 005FEA40 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 005FEA46 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 005FEA49 lea ecx, [esp+0x24]
    W32(c.esp + 0x68u, c.edi);  // 005FEA4D mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FEA56);  // 005FEA51 call 0x0011D640
    Push(c, 0x0u);  // 005FEA56 push 0x00
    Push(c, 0x1u);  // 005FEA58 push 0x01
    Push(c, c.esi);  // 005FEA5A push esi
    CallAt(c, R32(0x9223A4u), 0x005FEA61);  // 005FEA5B call [0x009223A4]
    Push(c, 0x0u);  // 005FEA61 push 0x00
    CallAt(c, 0x0011E540, 0x005FEA68);  // 005FEA63 call 0x0011E540
    c.esp = c.esp + 0x10u;  // 005FEA68 add esp, 0x10
    Push(c, 0x80D4FCu);  // 005FEA6B push 0x80D4FC
    c.ecx = c.esp + 0x18u;  // 005FEA70 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005FEA79);  // 005FEA74 call 0x0011EB50
    Push(c, 0x0u);  // 005FEA79 push 0x00
    Push(c, 0x0u);  // 005FEA7B push 0x00
    Push(c, 0x0u);  // 005FEA7D push 0x00
    c.ecx = c.esp + 0x20u;  // 005FEA7F lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005FEA83 push 0xD786B4C
    Push(c, c.ecx);  // 005FEA88 push ecx
    W32(c.esp + 0x7Cu, 0x5u);  // 005FEA89 mov dword ptr [esp+0x7C], 0x05
    CallAt(c, R32(0x9221C4u), 0x005FEA97);  // 005FEA91 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005FEA97 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005FEA9A lea ecx, [esp+0x14]
    c.ebx = c.eax;  // 005FEA9E mov ebx, eax
    W32(c.esp + 0x68u, c.edi);  // 005FEAA0 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FEAA9);  // 005FEAA4 call 0x0011D640
    Push(c, 0x80D510u);  // 005FEAA9 push 0x80D510
    c.ecx = c.esp + 0x30u;  // 005FEAAE lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x005FEAB7);  // 005FEAB2 call 0x0011EB50
    W32(c.esp + 0x24u, c.eax);  // 005FEAB7 mov [esp+0x24], eax
    Push(c, 0x80D4E8u);  // 005FEABB push 0x80D4E8
    c.ecx = c.esp + 0x2Cu;  // 005FEAC0 lea ecx, [esp+0x2C]
    W32(c.esp + 0x6Cu, 0x6u);  // 005FEAC4 mov dword ptr [esp+0x6C], 0x06
    CallAt(c, 0x0011EB50, 0x005FEAD1);  // 005FEACC call 0x0011EB50
    W32(c.esp + 0x20u, c.eax);  // 005FEAD1 mov [esp+0x20], eax
    Push(c, 0x80A378u);  // 005FEAD5 push 0x80A378
    c.ecx = c.esp + 0x18u;  // 005FEADA lea ecx, [esp+0x18]
    W8(c.esp + 0x6Cu, uint8_t(0x7u));  // 005FEADE mov byte ptr [esp+0x6C], 0x07
    CallAt(c, 0x0011EB50, 0x005FEAE8);  // 005FEAE3 call 0x0011EB50
    W32(c.esp + 0x1Cu, c.eax);  // 005FEAE8 mov [esp+0x1C], eax
    c.edx = c.esp + 0x54u;  // 005FEAEC lea edx, [esp+0x54]
    Push(c, c.ebx);  // 005FEAF0 push ebx
    Push(c, c.edx);  // 005FEAF1 push edx
    W8(c.esp + 0x70u, uint8_t(0x8u));  // 005FEAF2 mov byte ptr [esp+0x70], 0x08
    CallAt(c, R32(0x922BA0u), 0x005FEAFD);  // 005FEAF7 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 005FEAFD mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 005FEAFF mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 005FEB03 mov edx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 005FEB06 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 005FEB0A mov eax, [eax+0x08]
    c.ecx = c.esp + 0x50u;  // 005FEB0D lea ecx, [esp+0x50]
    Push(c, c.ebx);  // 005FEB11 push ebx
    Push(c, c.ecx);  // 005FEB12 push ecx
    W32(c.esp + 0x54u, c.eax);  // 005FEB13 mov [esp+0x54], eax
    CallAt(c, R32(0x922B20u), 0x005FEB1D);  // 005FEB17 call [0x00922B20]
    c.edx = R32(c.eax);  // 005FEB1D mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 005FEB1F mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 005FEB23 mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 005FEB26 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 005FEB2A mov edx, [eax+0x08]
    Push(c, c.ebp);  // 005FEB2D push ebp
    c.eax = c.esp + 0x50u;  // 005FEB2E lea eax, [esp+0x50]
    Push(c, c.eax);  // 005FEB32 push eax
    c.eax = R32(c.esp + 0x38u);  // 005FEB33 mov eax, [esp+0x38]
    c.ecx = c.esp + 0x48u;  // 005FEB37 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005FEB3B push ecx
    c.ecx = R32(c.esp + 0x38u);  // 005FEB3C mov ecx, [esp+0x38]
    W32(c.esp + 0x54u, c.edx);  // 005FEB40 mov [esp+0x54], edx
    c.edx = R32(c.esp + 0x40u);  // 005FEB44 mov edx, [esp+0x40]
    Push(c, c.edx);  // 005FEB48 push edx
    Push(c, c.eax);  // 005FEB49 push eax
    Push(c, c.ecx);  // 005FEB4A push ecx
    CallAt(c, R32(0x9222FCu), 0x005FEB51);  // 005FEB4B call [0x009222FC]
    c.ebx = c.eax;  // 005FEB51 mov ebx, eax
    c.esp = c.esp + 0x28u;  // 005FEB53 add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 005FEB56 lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.ebx);  // 005FEB5A mov [esp+0x18], ebx
    W8(c.esp + 0x68u, uint8_t(0x7u));  // 005FEB5E mov byte ptr [esp+0x68], 0x07
    CallAt(c, 0x0011D640, 0x005FEB68);  // 005FEB63 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 005FEB68 lea ecx, [esp+0x28]
    W8(c.esp + 0x68u, uint8_t(0x6u));  // 005FEB6C mov byte ptr [esp+0x68], 0x06
    CallAt(c, 0x0011D640, 0x005FEB76);  // 005FEB71 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 005FEB76 lea ecx, [esp+0x2C]
    W32(c.esp + 0x68u, c.edi);  // 005FEB7A mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FEB83);  // 005FEB7E call 0x0011D640
    Push(c, 0x80D4E8u);  // 005FEB83 push 0x80D4E8
    c.ecx = c.esp + 0x30u;  // 005FEB88 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x005FEB91);  // 005FEB8C call 0x0011EB50
    Push(c, c.ecx);  // 005FEB91 push ecx
    c.ecx = c.esp;  // 005FEB92 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005FEB94 mov [esp+0x2C], esp
    Push(c, c.eax);  // 005FEB98 push eax
    W32(c.esp + 0x70u, 0x9u);  // 005FEB99 mov dword ptr [esp+0x70], 0x09
    CallAt(c, 0x0011D5E0, 0x005FEBA6);  // 005FEBA1 call 0x0011D5E0
    Push(c, c.ebx);  // 005FEBA6 push ebx
    CallAt(c, R32(0x922B54u), 0x005FEBAD);  // 005FEBA7 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 005FEBAD add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 005FEBB0 lea ecx, [esp+0x2C]
    W32(c.esp + 0x68u, c.edi);  // 005FEBB4 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FEBBD);  // 005FEBB8 call 0x0011D640
    Push(c, 0x0u);  // 005FEBBD push 0x00
    CallAt(c, 0x0011E540, 0x005FEBC4);  // 005FEBBF call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005FEBC4 add esp, 0x04
    Push(c, 0x80D9F8u);  // 005FEBC7 push 0x80D9F8
    c.ecx = c.esp + 0x18u;  // 005FEBCC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005FEBD5);  // 005FEBD0 call 0x0011EB50
    Push(c, 0x0u);  // 005FEBD5 push 0x00
    Push(c, 0x0u);  // 005FEBD7 push 0x00
    Push(c, 0x0u);  // 005FEBD9 push 0x00
    c.edx = c.esp + 0x20u;  // 005FEBDB lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005FEBDF push 0xD786B4C
    Push(c, c.edx);  // 005FEBE4 push edx
    W32(c.esp + 0x7Cu, 0xAu);  // 005FEBE5 mov dword ptr [esp+0x7C], 0x0A
    CallAt(c, R32(0x9221C4u), 0x005FEBF3);  // 005FEBED call [0x009221C4]
    c.ebx = c.eax;  // 005FEBF3 mov ebx, eax
    c.esp = c.esp + 0x14u;  // 005FEBF5 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005FEBF8 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebx);  // 005FEBFC mov [esp+0x2C], ebx
    W32(c.esp + 0x68u, c.edi);  // 005FEC00 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FEC09);  // 005FEC04 call 0x0011D640
    Push(c, 0x83AB98u);  // 005FEC09 push 0x83AB98
    c.ecx = c.esp + 0x18u;  // 005FEC0E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005FEC17);  // 005FEC12 call 0x0011EB50
    W32(c.esp + 0x68u, 0xBu);  // 005FEC17 mov dword ptr [esp+0x68], 0x0B
    Push(c, c.ebx);  // 005FEC1F push ebx
    c.eax = c.esp + 0x58u;  // 005FEC20 lea eax, [esp+0x58]
    Push(c, c.eax);  // 005FEC24 push eax
    CallAt(c, R32(0x922B20u), 0x005FEC2B);  // 005FEC25 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005FEC2B mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 005FEC2D mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 005FEC31 mov edx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 005FEC34 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 005FEC38 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 005FEC3B push 0x00
    c.ecx = c.esp + 0x48u;  // 005FEC3D lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005FEC41 push ecx
    c.edx = c.esp + 0x24u;  // 005FEC42 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005FEC46 push edx
    W32(c.esp + 0x58u, c.eax);  // 005FEC47 mov [esp+0x58], eax
    CallAt(c, R32(0x9222F0u), 0x005FEC51);  // 005FEC4B call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005FEC51 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005FEC54 lea ecx, [esp+0x14]
    c.ebx = c.eax;  // 005FEC58 mov ebx, eax
    W32(c.esp + 0x68u, c.edi);  // 005FEC5A mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FEC63);  // 005FEC5E call 0x0011D640
    Push(c, 0x80A378u);  // 005FEC63 push 0x80A378
    c.ecx = c.esp + 0x18u;  // 005FEC68 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005FEC71);  // 005FEC6C call 0x0011EB50
    Push(c, c.ebp);  // 005FEC71 push ebp
    c.eax = c.esp + 0x18u;  // 005FEC72 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005FEC76 push eax
    Push(c, c.ebx);  // 005FEC77 push ebx
    W32(c.esp + 0x74u, 0xCu);  // 005FEC78 mov dword ptr [esp+0x74], 0x0C
    CallAt(c, R32(0x922548u), 0x005FEC86);  // 005FEC80 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005FEC86 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 005FEC89 lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, c.edi);  // 005FEC8D mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FEC96);  // 005FEC91 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 005FEC96 mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005FEC9A push ecx
    c.edx = c.esp + 0x58u;  // 005FEC9B lea edx, [esp+0x58]
    Push(c, c.edx);  // 005FEC9F push edx
    CallAt(c, R32(0x922BA0u), 0x005FECA6);  // 005FECA0 call [0x00922BA0]
    c.edx = R32(c.eax);  // 005FECA6 mov edx, [eax]
    Push(c, c.ecx);  // 005FECA8 push ecx
    c.ecx = c.esp;  // 005FECA9 mov ecx, esp
    W32(c.ecx, c.edx);  // 005FECAB mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 005FECAD mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005FECB0 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 005FECB3 mov [ecx+0x04], edx
    Push(c, c.ebx);  // 005FECB6 push ebx
    W32(c.ecx + 0x8u, c.eax);  // 005FECB7 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x005FECC0);  // 005FECBA call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 005FECC0 add esp, 0x10
    Push(c, 0x80A418u);  // 005FECC3 push 0x80A418
    c.ecx = c.esp + 0x30u;  // 005FECC8 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x005FECD1);  // 005FECCC call 0x0011EB50
    Push(c, c.ecx);  // 005FECD1 push ecx
    c.ecx = c.esp;  // 005FECD2 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005FECD4 mov [esp+0x2C], esp
    Push(c, c.eax);  // 005FECD8 push eax
    W32(c.esp + 0x70u, 0xDu);  // 005FECD9 mov dword ptr [esp+0x70], 0x0D
    CallAt(c, 0x0011D5E0, 0x005FECE6);  // 005FECE1 call 0x0011D5E0
    Push(c, c.ebx);  // 005FECE6 push ebx
    CallAt(c, R32(0x922B54u), 0x005FECED);  // 005FECE7 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 005FECED add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 005FECF0 lea ecx, [esp+0x2C]
    W32(c.esp + 0x68u, c.edi);  // 005FECF4 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FECFD);  // 005FECF8 call 0x0011D640
    Push(c, 0x80A5D0u);  // 005FECFD push 0x80A5D0
    c.ecx = c.esp + 0x18u;  // 005FED02 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005FED0B);  // 005FED06 call 0x0011EB50
    Push(c, 0x0u);  // 005FED0B push 0x00
    Push(c, 0x0u);  // 005FED0D push 0x00
    Push(c, 0x0u);  // 005FED0F push 0x00
    c.ecx = c.esp + 0x20u;  // 005FED11 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005FED15 push 0xD786B4C
    Push(c, c.ecx);  // 005FED1A push ecx
    W32(c.esp + 0x7Cu, 0xEu);  // 005FED1B mov dword ptr [esp+0x7C], 0x0E
    CallAt(c, R32(0x9221C4u), 0x005FED29);  // 005FED23 call [0x009221C4]
    Push(c, 0x0u);  // 005FED29 push 0x00
    Push(c, c.eax);  // 005FED2B push eax
    CallAt(c, R32(0x922520u), 0x005FED32);  // 005FED2C call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 005FED32 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 005FED35 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 005FED39 mov ebp, eax
    W32(c.esp + 0x68u, c.edi);  // 005FED3B mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FED44);  // 005FED3F call 0x0011D640
    Push(c, 0x80CFB4u);  // 005FED44 push 0x80CFB4
    c.ecx = c.esp + 0x30u;  // 005FED49 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x005FED52);  // 005FED4D call 0x0011EB50
    Push(c, c.ecx);  // 005FED52 push ecx
    c.ecx = c.esp;  // 005FED53 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005FED55 mov [esp+0x2C], esp
    Push(c, c.eax);  // 005FED59 push eax
    W32(c.esp + 0x70u, 0xFu);  // 005FED5A mov dword ptr [esp+0x70], 0x0F
    CallAt(c, 0x0011D5E0, 0x005FED67);  // 005FED62 call 0x0011D5E0
    Push(c, c.ebp);  // 005FED67 push ebp
    CallAt(c, R32(0x922B54u), 0x005FED6E);  // 005FED68 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 005FED6E add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 005FED71 lea ecx, [esp+0x2C]
    W32(c.esp + 0x68u, c.edi);  // 005FED75 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FED7E);  // 005FED79 call 0x0011D640
    Push(c, 0xCu);  // 005FED7E push 0x0C
    CallAt(c, R32(0x922928u), 0x005FED86);  // 005FED80 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FED86 add esp, 0x04
    if (c.eax != 0) {  // 005FED8B jz 0x005FED9F
        W32(c.eax, 0x7F5BA0u);  // 005FED8D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 005FED93 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.ebp);  // 005FED9A mov [eax+0x08], ebp
        goto loc_005FEDA1;  // 005FED9D jmp 0x005FEDA1
    }
    c.eax = 0u;  // 005FED9F xor eax, eax
loc_005FEDA1:
    Push(c, 0x0u);  // 005FEDA1 push 0x00
    Push(c, c.eax);  // 005FEDA3 push eax
    Push(c, c.ebp);  // 005FEDA4 push ebp
    Push(c, 0x0u);  // 005FEDA5 push 0x00
    Push(c, 0x0u);  // 005FEDA7 push 0x00
    Push(c, 0x0u);  // 005FEDA9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FEDB1);  // 005FEDAB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005FEDB1 add esp, 0x18
    Push(c, 0x80D4A8u);  // 005FEDB4 push 0x80D4A8
    c.ecx = c.esp + 0x18u;  // 005FEDB9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005FEDC2);  // 005FEDBD call 0x0011EB50
    Push(c, 0x0u);  // 005FEDC2 push 0x00
    Push(c, 0x0u);  // 005FEDC4 push 0x00
    Push(c, 0x0u);  // 005FEDC6 push 0x00
    c.edx = c.esp + 0x20u;  // 005FEDC8 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005FEDCC push 0xD786B4C
    Push(c, c.edx);  // 005FEDD1 push edx
    W32(c.esp + 0x7Cu, 0x10u);  // 005FEDD2 mov dword ptr [esp+0x7C], 0x10
    CallAt(c, R32(0x9221C4u), 0x005FEDE0);  // 005FEDDA call [0x009221C4]
    Push(c, 0x0u);  // 005FEDE0 push 0x00
    Push(c, c.eax);  // 005FEDE2 push eax
    CallAt(c, R32(0x922520u), 0x005FEDE9);  // 005FEDE3 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 005FEDE9 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 005FEDEC lea ecx, [esp+0x14]
    c.ebx = c.eax;  // 005FEDF0 mov ebx, eax
    W32(c.esp + 0x68u, c.edi);  // 005FEDF2 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FEDFB);  // 005FEDF6 call 0x0011D640
    Push(c, 0x80CFC0u);  // 005FEDFB push 0x80CFC0
    c.ecx = c.esp + 0x30u;  // 005FEE00 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x005FEE09);  // 005FEE04 call 0x0011EB50
    Push(c, c.ecx);  // 005FEE09 push ecx
    c.ecx = c.esp;  // 005FEE0A mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005FEE0C mov [esp+0x2C], esp
    Push(c, c.eax);  // 005FEE10 push eax
    W32(c.esp + 0x70u, 0x11u);  // 005FEE11 mov dword ptr [esp+0x70], 0x11
    CallAt(c, 0x0011D5E0, 0x005FEE1E);  // 005FEE19 call 0x0011D5E0
    Push(c, c.ebx);  // 005FEE1E push ebx
    CallAt(c, R32(0x922B54u), 0x005FEE25);  // 005FEE1F call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 005FEE25 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 005FEE28 lea ecx, [esp+0x2C]
    W32(c.esp + 0x68u, c.edi);  // 005FEE2C mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FEE35);  // 005FEE30 call 0x0011D640
    Push(c, 0xCu);  // 005FEE35 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FEE3D);  // 005FEE37 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FEE3D add esp, 0x04
    if (c.eax != 0) {  // 005FEE42 jz 0x005FEE56
        W32(c.eax, 0x7F5BA0u);  // 005FEE44 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 005FEE4A mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.ebx);  // 005FEE51 mov [eax+0x08], ebx
        goto loc_005FEE58;  // 005FEE54 jmp 0x005FEE58
    }
    c.eax = 0u;  // 005FEE56 xor eax, eax
loc_005FEE58:
    Push(c, 0x0u);  // 005FEE58 push 0x00
    Push(c, c.eax);  // 005FEE5A push eax
    Push(c, c.ebx);  // 005FEE5B push ebx
    Push(c, 0x0u);  // 005FEE5C push 0x00
    Push(c, 0x0u);  // 005FEE5E push 0x00
    Push(c, 0x0u);  // 005FEE60 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FEE68);  // 005FEE62 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005FEE68 add esp, 0x18
    c.eax = 0x36B1A5u;  // 005FEE6B mov eax, 0x36B1A5
    Push(c, c.eax);  // 005FEE70 push eax
    Push(c, c.ecx);  // 005FEE71 push ecx
    c.eax = c.esp;  // 005FEE72 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005FEE74 mov [esp+0x34], esp
    W32(c.eax, c.ebp);  // 005FEE78 mov [eax], ebp
    CallAt(c, 0x001AD3F0, 0x005FEE7F);  // 005FEE7A call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 005FEE7F add esp, 0x08
    c.eax = 0x36B1A5u;  // 005FEE82 mov eax, 0x36B1A5
    Push(c, c.eax);  // 005FEE87 push eax
    Push(c, c.ecx);  // 005FEE88 push ecx
    c.eax = c.esp;  // 005FEE89 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005FEE8B mov [esp+0x34], esp
    W32(c.eax, c.ebx);  // 005FEE8F mov [eax], ebx
    CallAt(c, 0x001AD3F0, 0x005FEE96);  // 005FEE91 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 005FEE96 add esp, 0x08
    Push(c, 0x7F5C28u);  // 005FEE99 push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 005FEE9E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005FEEA7);  // 005FEEA2 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005FEEA7 xorps xmm0, xmm0
    c.eax = c.esp + 0x14u;  // 005FEEAA lea eax, [esp+0x14]
    Push(c, c.eax);  // 005FEEAE push eax
    c.ecx = c.esp + 0x34u;  // 005FEEAF lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 005FEEB3 push ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005FEEB4 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005FEEBA movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005FEEC0 movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 005FEEC6 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 005FEECE push esi
    W32(c.esp + 0x74u, 0x12u);  // 005FEECF mov dword ptr [esp+0x74], 0x12
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005FEED7 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005FEEDD movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005FEEE3 movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x005FEEEF);  // 005FEEE9 call [0x0092261C]
    c.edx = R32(c.esp + 0x3Cu);  // 005FEEEF mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 005FEEF3 mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 005FEEF7 mov ecx, [esp+0x44]
    W32(c.esp + 0x54u, c.edx);  // 005FEEFB mov [esp+0x54], edx
    Push(c, 0x1u);  // 005FEEFF push 0x01
    c.edx = c.esp + 0x4Cu;  // 005FEF01 lea edx, [esp+0x4C]
    W32(c.esp + 0x5Cu, c.eax);  // 005FEF05 mov [esp+0x5C], eax
    Push(c, c.edx);  // 005FEF09 push edx
    c.eax = c.esp + 0x5Cu;  // 005FEF0A lea eax, [esp+0x5C]
    Push(c, c.eax);  // 005FEF0E push eax
    Push(c, c.ebp);  // 005FEF0F push ebp
    W32(c.esp + 0x6Cu, c.ecx);  // 005FEF10 mov [esp+0x6C], ecx
    CallAt(c, R32(0x9226F8u), 0x005FEF1A);  // 005FEF14 call [0x009226F8]
    c.esp = c.esp + 0x1Cu;  // 005FEF1A add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 005FEF1D lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, c.edi);  // 005FEF21 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FEF2A);  // 005FEF25 call 0x0011D640
    Push(c, 0x7F5C28u);  // 005FEF2A push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 005FEF2F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005FEF38);  // 005FEF33 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005FEF38 xorps xmm0, xmm0
    Push(c, 0x0u);  // 005FEF3B push 0x00
    c.ecx = c.esp + 0x4Cu;  // 005FEF3D lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005FEF41 push ecx
    c.edx = c.esp + 0x44u;  // 005FEF42 lea edx, [esp+0x44]
    Push(c, c.edx);  // 005FEF46 push edx
    c.eax = c.esp + 0x20u;  // 005FEF47 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005FEF4B push eax
    Push(c, c.esi);  // 005FEF4C push esi
    W32(c.esp + 0x7Cu, 0x13u);  // 005FEF4D mov dword ptr [esp+0x7C], 0x13
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 005FEF55 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005FEF5B movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005FEF61 movss [esp+0x64], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005FEF67 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005FEF6D movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005FEF73 movss [esp+0x58], xmm0
    Push(c, c.ebp);  // 005FEF79 push ebp
    CallAt(c, R32(0x9224F4u), 0x005FEF80);  // 005FEF7A call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005FEF80 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 005FEF83 lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, c.edi);  // 005FEF87 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FEF90);  // 005FEF8B call 0x0011D640
    Push(c, 0x7FA47Cu);  // 005FEF90 push 0x7FA47C
    c.ecx = c.esp + 0x18u;  // 005FEF95 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005FEF9E);  // 005FEF99 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005FEF9E xorps xmm0, xmm0
    c.ecx = c.esp + 0x14u;  // 005FEFA1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005FEFA5 push ecx
    c.edx = c.esp + 0x34u;  // 005FEFA6 lea edx, [esp+0x34]
    Push(c, c.edx);  // 005FEFAA push edx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005FEFAB movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005FEFB1 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005FEFB7 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 005FEFBD movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 005FEFC5 push esi
    W32(c.esp + 0x74u, 0x14u);  // 005FEFC6 mov dword ptr [esp+0x74], 0x14
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005FEFCE movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005FEFD4 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005FEFDA movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x005FEFE6);  // 005FEFE0 call [0x0092261C]
    c.eax = R32(c.esp + 0x3Cu);  // 005FEFE6 mov eax, [esp+0x3C]
    c.ecx = R32(c.esp + 0x40u);  // 005FEFEA mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 005FEFEE mov edx, [esp+0x44]
    W32(c.esp + 0x48u, c.eax);  // 005FEFF2 mov [esp+0x48], eax
    Push(c, 0x1u);  // 005FEFF6 push 0x01
    c.eax = c.esp + 0x58u;  // 005FEFF8 lea eax, [esp+0x58]
    W32(c.esp + 0x50u, c.ecx);  // 005FEFFC mov [esp+0x50], ecx
    Push(c, c.eax);  // 005FF000 push eax
    c.ecx = c.esp + 0x50u;  // 005FF001 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 005FF005 push ecx
    Push(c, c.ebx);  // 005FF006 push ebx
    W32(c.esp + 0x60u, c.edx);  // 005FF007 mov [esp+0x60], edx
    CallAt(c, R32(0x9226F8u), 0x005FF011);  // 005FF00B call [0x009226F8]
    c.esp = c.esp + 0x1Cu;  // 005FF011 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 005FF014 lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, c.edi);  // 005FF018 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FF021);  // 005FF01C call 0x0011D640
    Push(c, 0x7FA47Cu);  // 005FF021 push 0x7FA47C
    c.ecx = c.esp + 0x18u;  // 005FF026 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005FF02F);  // 005FF02A call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005FF02F xorps xmm0, xmm0
    Push(c, 0x0u);  // 005FF032 push 0x00
    c.edx = c.esp + 0x4Cu;  // 005FF034 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 005FF038 push edx
    c.eax = c.esp + 0x44u;  // 005FF039 lea eax, [esp+0x44]
    Push(c, c.eax);  // 005FF03D push eax
    c.ecx = c.esp + 0x20u;  // 005FF03E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005FF042 push ecx
    Push(c, c.esi);  // 005FF043 push esi
    Push(c, c.ebx);  // 005FF044 push ebx
    W32(c.esp + 0x80u, 0x15u);  // 005FF045 mov dword ptr [esp+0x80], 0x15
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005FF050 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005FF056 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 005FF05C movss [esp+0x68], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005FF062 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005FF068 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 005FF06E movss [esp+0x5C], xmm0
    CallAt(c, R32(0x9224F4u), 0x005FF07A);  // 005FF074 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005FF07A add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 005FF07D lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, c.edi);  // 005FF081 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FF08A);  // 005FF085 call 0x0011D640
    Push(c, 0x7FC0BCu);  // 005FF08A push 0x7FC0BC
    c.ecx = c.esp + 0x18u;  // 005FF08F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005FF098);  // 005FF093 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005FF098 xorps xmm0, xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005FF09B movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005FF0A1 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005FF0A7 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 005FF0AD movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x68u, 0x16u);  // 005FF0B5 mov dword ptr [esp+0x68], 0x16
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FF0BD movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005FF0C3 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005FF0C9 movss [esp+0x38], xmm0
    c.edx = c.esp + 0x14u;  // 005FF0CF lea edx, [esp+0x14]
    Push(c, c.edx);  // 005FF0D3 push edx
    c.eax = c.esp + 0x34u;  // 005FF0D4 lea eax, [esp+0x34]
    Push(c, c.eax);  // 005FF0D8 push eax
    Push(c, c.esi);  // 005FF0D9 push esi
    CallAt(c, R32(0x92261Cu), 0x005FF0E0);  // 005FF0DA call [0x0092261C]
    c.ecx = R32(c.esp + 0x3Cu);  // 005FF0E0 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 005FF0E4 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 005FF0E8 mov eax, [esp+0x44]
    W32(c.esp + 0x48u, c.ecx);  // 005FF0EC mov [esp+0x48], ecx
    c.ecx = R32(0x921EBCu);  // 005FF0F0 mov ecx, [0x00921EBC]
    W32(c.esp + 0x4Cu, c.edx);  // 005FF0F6 mov [esp+0x4C], edx
    Push(c, 0x1u);  // 005FF0FA push 0x01
    W32(c.esp + 0x54u, c.eax);  // 005FF0FC mov [esp+0x54], eax
    c.eax = R32(c.ecx + 0x864u);  // 005FF100 mov eax, [ecx+0x864]
    c.edx = c.esp + 0x58u;  // 005FF106 lea edx, [esp+0x58]
    Push(c, c.edx);  // 005FF10A push edx
    c.ecx = c.esp + 0x50u;  // 005FF10B lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 005FF10F push ecx
    Push(c, c.eax);  // 005FF110 push eax
    CallAt(c, R32(0x9226F8u), 0x005FF117);  // 005FF111 call [0x009226F8]
    c.esp = c.esp + 0x1Cu;  // 005FF117 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 005FF11A lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, c.edi);  // 005FF11E mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FF127);  // 005FF122 call 0x0011D640
    Push(c, 0x7FC0BCu);  // 005FF127 push 0x7FC0BC
    c.ecx = c.esp + 0x18u;  // 005FF12C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005FF135);  // 005FF130 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005FF135 xorps xmm0, xmm0
    c.edx = R32(0x921EBCu);  // 005FF138 mov edx, [0x00921EBC]
    Push(c, 0x0u);  // 005FF13E push 0x00
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005FF140 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005FF146 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005FF14C movss [esp+0x54], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005FF152 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005FF158 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005FF15E movss [esp+0x48], xmm0
    c.eax = R32(c.edx + 0x864u);  // 005FF164 mov eax, [edx+0x864]
    c.ecx = c.esp + 0x4Cu;  // 005FF16A lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005FF16E push ecx
    c.edx = c.esp + 0x44u;  // 005FF16F lea edx, [esp+0x44]
    Push(c, c.edx);  // 005FF173 push edx
    c.ecx = c.esp + 0x20u;  // 005FF174 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005FF178 push ecx
    Push(c, c.esi);  // 005FF179 push esi
    Push(c, c.eax);  // 005FF17A push eax
    W32(c.esp + 0x80u, 0x17u);  // 005FF17B mov dword ptr [esp+0x80], 0x17
    CallAt(c, R32(0x9224F4u), 0x005FF18C);  // 005FF186 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005FF18C add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 005FF18F lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, c.edi);  // 005FF193 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FF19C);  // 005FF197 call 0x0011D640
    Push(c, 0x7F5C08u);  // 005FF19C push 0x7F5C08
    c.ecx = c.esp + 0x18u;  // 005FF1A1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005FF1AA);  // 005FF1A5 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005FF1AA xorps xmm0, xmm0
    c.edx = c.esp + 0x14u;  // 005FF1AD lea edx, [esp+0x14]
    Push(c, c.edx);  // 005FF1B1 push edx
    c.eax = c.esp + 0x34u;  // 005FF1B2 lea eax, [esp+0x34]
    Push(c, c.eax);  // 005FF1B6 push eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005FF1B7 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005FF1BD movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005FF1C3 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 005FF1C9 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 005FF1D1 push esi
    W32(c.esp + 0x74u, 0x18u);  // 005FF1D2 mov dword ptr [esp+0x74], 0x18
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005FF1DA movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005FF1E0 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005FF1E6 movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x005FF1F2);  // 005FF1EC call [0x0092261C]
    c.ecx = R32(c.esp + 0x3Cu);  // 005FF1F2 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 005FF1F6 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 005FF1FA mov eax, [esp+0x44]
    W32(c.esp + 0x48u, c.ecx);  // 005FF1FE mov [esp+0x48], ecx
    c.ecx = R32(0x921EBCu);  // 005FF202 mov ecx, [0x00921EBC]
    W32(c.esp + 0x4Cu, c.edx);  // 005FF208 mov [esp+0x4C], edx
    W32(c.esp + 0x50u, c.eax);  // 005FF20C mov [esp+0x50], eax
    c.eax = R32(c.ecx + 0x8B8u);  // 005FF210 mov eax, [ecx+0x8B8]
    Push(c, 0x1u);  // 005FF216 push 0x01
    c.edx = c.esp + 0x58u;  // 005FF218 lea edx, [esp+0x58]
    Push(c, c.edx);  // 005FF21C push edx
    c.ecx = c.esp + 0x50u;  // 005FF21D lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 005FF221 push ecx
    Push(c, c.eax);  // 005FF222 push eax
    CallAt(c, R32(0x9226F8u), 0x005FF229);  // 005FF223 call [0x009226F8]
    c.esp = c.esp + 0x1Cu;  // 005FF229 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 005FF22C lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, c.edi);  // 005FF230 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FF239);  // 005FF234 call 0x0011D640
    Push(c, 0x7F5C08u);  // 005FF239 push 0x7F5C08
    c.ecx = c.esp + 0x18u;  // 005FF23E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005FF247);  // 005FF242 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005FF247 xorps xmm0, xmm0
    c.edx = R32(0x921EBCu);  // 005FF24A mov edx, [0x00921EBC]
    Push(c, 0x0u);  // 005FF250 push 0x00
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005FF252 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005FF258 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005FF25E movss [esp+0x54], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005FF264 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005FF26A movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005FF270 movss [esp+0x48], xmm0
    c.eax = R32(c.edx + 0x8B8u);  // 005FF276 mov eax, [edx+0x8B8]
    c.ecx = c.esp + 0x4Cu;  // 005FF27C lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005FF280 push ecx
    c.edx = c.esp + 0x44u;  // 005FF281 lea edx, [esp+0x44]
    Push(c, c.edx);  // 005FF285 push edx
    c.ecx = c.esp + 0x20u;  // 005FF286 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005FF28A push ecx
    Push(c, c.esi);  // 005FF28B push esi
    Push(c, c.eax);  // 005FF28C push eax
    W32(c.esp + 0x80u, 0x19u);  // 005FF28D mov dword ptr [esp+0x80], 0x19
    CallAt(c, R32(0x9224F4u), 0x005FF29E);  // 005FF298 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005FF29E add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 005FF2A1 lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, c.edi);  // 005FF2A5 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FF2AE);  // 005FF2A9 call 0x0011D640
    Push(c, 0x7FC094u);  // 005FF2AE push 0x7FC094
    c.ecx = c.esp + 0x18u;  // 005FF2B3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005FF2BC);  // 005FF2B7 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005FF2BC xorps xmm0, xmm0
    c.edx = c.esp + 0x14u;  // 005FF2BF lea edx, [esp+0x14]
    Push(c, c.edx);  // 005FF2C3 push edx
    c.eax = c.esp + 0x34u;  // 005FF2C4 lea eax, [esp+0x34]
    Push(c, c.eax);  // 005FF2C8 push eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005FF2C9 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005FF2CF movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005FF2D5 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 005FF2DB movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 005FF2E3 push esi
    W32(c.esp + 0x74u, 0x1Au);  // 005FF2E4 mov dword ptr [esp+0x74], 0x1A
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005FF2EC movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005FF2F2 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005FF2F8 movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x005FF304);  // 005FF2FE call [0x0092261C]
    c.ecx = R32(c.esp + 0x3Cu);  // 005FF304 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 005FF308 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 005FF30C mov eax, [esp+0x44]
    W32(c.esp + 0x48u, c.ecx);  // 005FF310 mov [esp+0x48], ecx
    c.ecx = R32(0x921EBCu);  // 005FF314 mov ecx, [0x00921EBC]
    W32(c.esp + 0x4Cu, c.edx);  // 005FF31A mov [esp+0x4C], edx
    Push(c, 0x1u);  // 005FF31E push 0x01
    W32(c.esp + 0x54u, c.eax);  // 005FF320 mov [esp+0x54], eax
    c.eax = R32(c.ecx + 0x848u);  // 005FF324 mov eax, [ecx+0x848]
    c.edx = c.esp + 0x58u;  // 005FF32A lea edx, [esp+0x58]
    Push(c, c.edx);  // 005FF32E push edx
    c.ecx = c.esp + 0x50u;  // 005FF32F lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 005FF333 push ecx
    Push(c, c.eax);  // 005FF334 push eax
    CallAt(c, R32(0x9226F8u), 0x005FF33B);  // 005FF335 call [0x009226F8]
    c.esp = c.esp + 0x1Cu;  // 005FF33B add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 005FF33E lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, c.edi);  // 005FF342 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FF34B);  // 005FF346 call 0x0011D640
    Push(c, 0x7FC094u);  // 005FF34B push 0x7FC094
    c.ecx = c.esp + 0x18u;  // 005FF350 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005FF359);  // 005FF354 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005FF359 xorps xmm0, xmm0
    W32(c.esp + 0x68u, 0x1Bu);  // 005FF35C mov dword ptr [esp+0x68], 0x1B
    c.edx = R32(0x921EBCu);  // 005FF364 mov edx, [0x00921EBC]
    Push(c, 0x0u);  // 005FF36A push 0x00
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005FF36C movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005FF372 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005FF378 movss [esp+0x54], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005FF37E movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005FF384 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005FF38A movss [esp+0x48], xmm0
    c.eax = R32(c.edx + 0x848u);  // 005FF390 mov eax, [edx+0x848]
    c.ecx = c.esp + 0x4Cu;  // 005FF396 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005FF39A push ecx
    c.edx = c.esp + 0x44u;  // 005FF39B lea edx, [esp+0x44]
    Push(c, c.edx);  // 005FF39F push edx
    c.ecx = c.esp + 0x20u;  // 005FF3A0 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005FF3A4 push ecx
    Push(c, c.esi);  // 005FF3A5 push esi
    Push(c, c.eax);  // 005FF3A6 push eax
    CallAt(c, R32(0x9224F4u), 0x005FF3AD);  // 005FF3A7 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005FF3AD add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 005FF3B0 lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, c.edi);  // 005FF3B4 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FF3BD);  // 005FF3B8 call 0x0011D640
    Push(c, 0x7F5BF8u);  // 005FF3BD push 0x7F5BF8
    c.ecx = c.esp + 0x18u;  // 005FF3C2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005FF3CB);  // 005FF3C6 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005FF3CB xorps xmm0, xmm0
    c.edx = c.esp + 0x14u;  // 005FF3CE lea edx, [esp+0x14]
    Push(c, c.edx);  // 005FF3D2 push edx
    c.eax = c.esp + 0x34u;  // 005FF3D3 lea eax, [esp+0x34]
    Push(c, c.eax);  // 005FF3D7 push eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005FF3D8 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005FF3DE movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 005FF3E4 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 005FF3EA movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 005FF3F2 push esi
    W32(c.esp + 0x74u, 0x1Cu);  // 005FF3F3 mov dword ptr [esp+0x74], 0x1C
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005FF3FB movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005FF401 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005FF407 movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x005FF413);  // 005FF40D call [0x0092261C]
    c.ecx = R32(c.esp + 0x3Cu);  // 005FF413 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 005FF417 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 005FF41B mov eax, [esp+0x44]
    W32(c.esp + 0x48u, c.ecx);  // 005FF41F mov [esp+0x48], ecx
    c.ecx = R32(0x921EBCu);  // 005FF423 mov ecx, [0x00921EBC]
    W32(c.esp + 0x4Cu, c.edx);  // 005FF429 mov [esp+0x4C], edx
    Push(c, 0x1u);  // 005FF42D push 0x01
    W32(c.esp + 0x54u, c.eax);  // 005FF42F mov [esp+0x54], eax
    c.eax = R32(c.ecx + 0x840u);  // 005FF433 mov eax, [ecx+0x840]
    c.edx = c.esp + 0x58u;  // 005FF439 lea edx, [esp+0x58]
    Push(c, c.edx);  // 005FF43D push edx
    c.ecx = c.esp + 0x50u;  // 005FF43E lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 005FF442 push ecx
    Push(c, c.eax);  // 005FF443 push eax
    CallAt(c, R32(0x9226F8u), 0x005FF44A);  // 005FF444 call [0x009226F8]
    c.esp = c.esp + 0x1Cu;  // 005FF44A add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 005FF44D lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, c.edi);  // 005FF451 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FF45A);  // 005FF455 call 0x0011D640
    Push(c, 0x7F5BF8u);  // 005FF45A push 0x7F5BF8
    c.ecx = c.esp + 0x18u;  // 005FF45F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005FF468);  // 005FF463 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005FF468 xorps xmm0, xmm0
    c.edx = R32(0x921EBCu);  // 005FF46B mov edx, [0x00921EBC]
    Push(c, 0x0u);  // 005FF471 push 0x00
    c.ecx = c.esp + 0x4Cu;  // 005FF473 lea ecx, [esp+0x4C]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005FF477 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005FF47D movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005FF483 movss [esp+0x54], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005FF489 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005FF48F movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005FF495 movss [esp+0x48], xmm0
    c.eax = R32(c.edx + 0x840u);  // 005FF49B mov eax, [edx+0x840]
    Push(c, c.ecx);  // 005FF4A1 push ecx
    c.edx = c.esp + 0x44u;  // 005FF4A2 lea edx, [esp+0x44]
    Push(c, c.edx);  // 005FF4A6 push edx
    c.ecx = c.esp + 0x20u;  // 005FF4A7 lea ecx, [esp+0x20]
    W32(c.esp + 0x74u, 0x1Du);  // 005FF4AB mov dword ptr [esp+0x74], 0x1D
    Push(c, c.ecx);  // 005FF4B3 push ecx
    Push(c, c.esi);  // 005FF4B4 push esi
    Push(c, c.eax);  // 005FF4B5 push eax
    CallAt(c, R32(0x9224F4u), 0x005FF4BC);  // 005FF4B6 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005FF4BC add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 005FF4BF lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, c.edi);  // 005FF4C3 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FF4CC);  // 005FF4C7 call 0x0011D640
    Push(c, 0x838A54u);  // 005FF4CC push 0x838A54
    c.ecx = c.esp + 0x18u;  // 005FF4D1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005FF4DA);  // 005FF4D5 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 005FF4DA movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x14u;  // 005FF4E2 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005FF4E6 push edx
    c.eax = c.esp + 0x34u;  // 005FF4E7 lea eax, [esp+0x34]
    Push(c, c.eax);  // 005FF4EB push eax
    Push(c, c.esi);  // 005FF4EC push esi
    W32(c.esp + 0x74u, 0x1Eu);  // 005FF4ED mov dword ptr [esp+0x74], 0x1E
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005FF4F5 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005FF4FB movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005FF501 movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x005FF50D);  // 005FF507 call [0x0092261C]
    c.ecx = R32(c.esp + 0x3Cu);  // 005FF50D mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 005FF511 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 005FF515 mov eax, [esp+0x44]
    W32(c.esp + 0x54u, c.ecx);  // 005FF519 mov [esp+0x54], ecx
    c.ecx = R32(0x921EBCu);  // 005FF51D mov ecx, [0x00921EBC]
    W32(c.esp + 0x58u, c.edx);  // 005FF523 mov [esp+0x58], edx
    c.edx = c.esp + 0x54u;  // 005FF527 lea edx, [esp+0x54]
    W32(c.esp + 0x5Cu, c.eax);  // 005FF52B mov [esp+0x5C], eax
    c.eax = R32(c.ecx + 0x7F8u);  // 005FF52F mov eax, [ecx+0x7F8]
    Push(c, c.edx);  // 005FF535 push edx
    Push(c, c.eax);  // 005FF536 push eax
    CallAt(c, R32(0x9227F4u), 0x005FF53D);  // 005FF537 call [0x009227F4]
    c.esp = c.esp + 0x14u;  // 005FF53D add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005FF540 lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, c.edi);  // 005FF544 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FF54D);  // 005FF548 call 0x0011D640
    Push(c, c.ebp);  // 005FF54D push ebp
    CallAt(c, R32(0x922A40u), 0x005FF554);  // 005FF54E call [0x00922A40]
    Push(c, c.ebx);  // 005FF554 push ebx
    CallAt(c, R32(0x922A40u), 0x005FF55B);  // 005FF555 call [0x00922A40]
    c.ebp = R32(0x921EBCu);  // 005FF55B mov ebp, [0x00921EBC]
    c.eax = R32(c.ebp + 0x8B4u);  // 005FF561 mov eax, [ebp+0x8B4]
    c.ecx = 0u;  // 005FF567 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 005FF569 add esp, 0x08
    c.ebx = 0u;  // 005FF56C xor ebx, ebx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005FF570 setnle cl
    c.eax = c.ecx;  // 005FF573 mov eax, ecx
    if (c.eax == 0) goto loc_005FF5CB;  // 005FF577 jz 0x005FF5CB
    c.esp = c.esp;  // 005FF579 lea esp, [esp]
loc_005FF580:
    c.eax = R32(c.ebp + 0x8B4u);  // 005FF580 mov eax, [ebp+0x8B4]
    c.ebp = c.ebp + 0x8ACu;  // 005FF586 add ebp, 0x8AC
    if (c.ebx >= c.eax) {  // 005FF58E jb 0x005FF59F
        c.eax = c.ebx + 0x1u;  // 005FF590 lea eax, [ebx+0x01]
        c.ecx = c.eax + 0x3u;  // 005FF593 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 005FF596 push ecx
        Push(c, c.eax);  // 005FF597 push eax
        c.ecx = c.ebp;  // 005FF598 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005FF59F);  // 005FF59A call 0x00015A90
    }
    c.edx = R32(c.ebp);  // 005FF59F mov edx, [ebp]
    c.eax = c.edx + c.ebx * 4;  // 005FF5A2 lea eax, [edx+ebx*4]
    c.eax = R32(c.eax);  // 005FF5A5 mov eax, [eax]
    Push(c, c.eax);  // 005FF5A7 push eax
    CallAt(c, R32(0x922A40u), 0x005FF5AE);  // 005FF5A8 call [0x00922A40]
    c.ebp = R32(0x921EBCu);  // 005FF5AE mov ebp, [0x00921EBC]
    c.eax = R32(c.ebp + 0x8B4u);  // 005FF5B4 mov eax, [ebp+0x8B4]
    c.esp = c.esp + 0x4u;  // 005FF5BA add esp, 0x04
    c.ecx = 0u;  // 005FF5BD xor ecx, ecx
    c.ebx = c.ebx + 1u;  // 005FF5BF inc ebx
    SetLow8(c.ecx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 005FF5C2 setl cl
    c.eax = c.ecx;  // 005FF5C5 mov eax, ecx
    if (c.eax != 0) goto loc_005FF580;  // 005FF5C9 jnz 0x005FF580
loc_005FF5CB:
    Push(c, 0x0u);  // 005FF5CB push 0x00
    CallAt(c, 0x0011E540, 0x005FF5D2);  // 005FF5CD call 0x0011E540
    c.edx = R32(0x921EBCu);  // 005FF5D2 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005FF5D8 mov eax, [edx+0x7F8]
    Push(c, 0x0u);  // 005FF5DE push 0x00
    Push(c, c.eax);  // 005FF5E0 push eax
    CallAt(c, R32(0x922828u), 0x005FF5E7);  // 005FF5E1 call [0x00922828]
    c.eax = R32(0x921EBCu);  // 005FF5E7 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x7F8u);  // 005FF5EC mov eax, [eax+0x7F8]
    Push(c, 0x0u);  // 005FF5F2 push 0x00
    Push(c, c.eax);  // 005FF5F4 push eax
    CallAt(c, R32(0x922824u), 0x005FF5FB);  // 005FF5F5 call [0x00922824]
    c.ecx = R32(0x921EBCu);  // 005FF5FB mov ecx, [0x00921EBC]
    c.eax = R32(c.ecx + 0x7F8u);  // 005FF601 mov eax, [ecx+0x7F8]
    Push(c, 0x1u);  // 005FF607 push 0x01
    Push(c, c.eax);  // 005FF609 push eax
    CallAt(c, R32(0x922820u), 0x005FF610);  // 005FF60A call [0x00922820]
    Push(c, 0xCu);  // 005FF610 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FF618);  // 005FF612 call [0x00922928]
    c.ebp = R32(c.esp + 0x38u);  // 005FF618 mov ebp, [esp+0x38]
    c.esp = c.esp + 0x20u;  // 005FF61C add esp, 0x20
    if (c.eax != 0) {  // 005FF621 jz 0x005FF635
        W32(c.eax, 0x7F5BA0u);  // 005FF623 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BE600u);  // 005FF629 mov dword ptr [eax+0x04], 0x5BE600
        W32(c.eax + 0x8u, c.ebp);  // 005FF630 mov [eax+0x08], ebp
        goto loc_005FF637;  // 005FF633 jmp 0x005FF637
    }
    c.eax = 0u;  // 005FF635 xor eax, eax
loc_005FF637:
    Push(c, 0x0u);  // 005FF637 push 0x00
    Push(c, c.eax);  // 005FF639 push eax
    Push(c, c.ebp);  // 005FF63A push ebp
    Push(c, 0x0u);  // 005FF63B push 0x00
    Push(c, 0x0u);  // 005FF63D push 0x00
    Push(c, 0x0u);  // 005FF63F push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FF647);  // 005FF641 call [0x0092216C]
    Push(c, 0xCu);  // 005FF647 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FF64F);  // 005FF649 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005FF64F add esp, 0x1C
    if (c.eax != 0) {  // 005FF654 jz 0x005FF668
        W32(c.eax, 0x7F5BA0u);  // 005FF656 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5ECD20u);  // 005FF65C mov dword ptr [eax+0x04], 0x5ECD20
        W32(c.eax + 0x8u, c.esi);  // 005FF663 mov [eax+0x08], esi
        goto loc_005FF66A;  // 005FF666 jmp 0x005FF66A
    }
    c.eax = 0u;  // 005FF668 xor eax, eax
loc_005FF66A:
    Push(c, 0x0u);  // 005FF66A push 0x00
    Push(c, c.eax);  // 005FF66C push eax
    Push(c, c.esi);  // 005FF66D push esi
    Push(c, 0x0u);  // 005FF66E push 0x00
    Push(c, 0x0u);  // 005FF670 push 0x00
    Push(c, 0x0u);  // 005FF672 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FF67A);  // 005FF674 call [0x0092216C]
    Push(c, 0xCu);  // 005FF67A push 0x0C
    CallAt(c, R32(0x922928u), 0x005FF682);  // 005FF67C call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005FF682 add esp, 0x1C
    if (c.eax != 0) {  // 005FF687 jz 0x005FF69B
        W32(c.eax, 0x7F5BA0u);  // 005FF689 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5ED310u);  // 005FF68F mov dword ptr [eax+0x04], 0x5ED310
        W32(c.eax + 0x8u, c.esi);  // 005FF696 mov [eax+0x08], esi
        goto loc_005FF69D;  // 005FF699 jmp 0x005FF69D
    }
    c.eax = 0u;  // 005FF69B xor eax, eax
loc_005FF69D:
    Push(c, 0x0u);  // 005FF69D push 0x00
    Push(c, c.eax);  // 005FF69F push eax
    Push(c, c.esi);  // 005FF6A0 push esi
    Push(c, 0x0u);  // 005FF6A1 push 0x00
    Push(c, 0x0u);  // 005FF6A3 push 0x00
    Push(c, 0x0u);  // 005FF6A5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FF6AD);  // 005FF6A7 call [0x0092216C]
    Push(c, 0xCu);  // 005FF6AD push 0x0C
    CallAt(c, R32(0x922928u), 0x005FF6B5);  // 005FF6AF call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005FF6B5 add esp, 0x1C
    if (c.eax != 0) {  // 005FF6BA jz 0x005FF6CE
        W32(c.eax, 0x7F5BA0u);  // 005FF6BC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5ED520u);  // 005FF6C2 mov dword ptr [eax+0x04], 0x5ED520
        W32(c.eax + 0x8u, c.esi);  // 005FF6C9 mov [eax+0x08], esi
        goto loc_005FF6D0;  // 005FF6CC jmp 0x005FF6D0
    }
    c.eax = 0u;  // 005FF6CE xor eax, eax
loc_005FF6D0:
    Push(c, 0x0u);  // 005FF6D0 push 0x00
    Push(c, c.eax);  // 005FF6D2 push eax
    Push(c, c.esi);  // 005FF6D3 push esi
    Push(c, 0x0u);  // 005FF6D4 push 0x00
    Push(c, 0x0u);  // 005FF6D6 push 0x00
    Push(c, 0x0u);  // 005FF6D8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FF6E0);  // 005FF6DA call [0x0092216C]
    Push(c, 0xCu);  // 005FF6E0 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FF6E8);  // 005FF6E2 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005FF6E8 add esp, 0x1C
    if (c.eax != 0) {  // 005FF6ED jz 0x005FF701
        W32(c.eax, 0x7F5BA0u);  // 005FF6EF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5ED700u);  // 005FF6F5 mov dword ptr [eax+0x04], 0x5ED700
        W32(c.eax + 0x8u, c.esi);  // 005FF6FC mov [eax+0x08], esi
        goto loc_005FF703;  // 005FF6FF jmp 0x005FF703
    }
    c.eax = 0u;  // 005FF701 xor eax, eax
loc_005FF703:
    Push(c, 0x0u);  // 005FF703 push 0x00
    Push(c, c.eax);  // 005FF705 push eax
    Push(c, c.esi);  // 005FF706 push esi
    Push(c, 0x0u);  // 005FF707 push 0x00
    Push(c, 0x0u);  // 005FF709 push 0x00
    Push(c, 0x0u);  // 005FF70B push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FF713);  // 005FF70D call [0x0092216C]
    Push(c, 0xCu);  // 005FF713 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FF71B);  // 005FF715 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005FF71B add esp, 0x1C
    if (c.eax != 0) {  // 005FF720 jz 0x005FF734
        W32(c.eax, 0x7F5BA0u);  // 005FF722 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5ED8E0u);  // 005FF728 mov dword ptr [eax+0x04], 0x5ED8E0
        W32(c.eax + 0x8u, c.esi);  // 005FF72F mov [eax+0x08], esi
        goto loc_005FF736;  // 005FF732 jmp 0x005FF736
    }
    c.eax = 0u;  // 005FF734 xor eax, eax
loc_005FF736:
    Push(c, 0x0u);  // 005FF736 push 0x00
    Push(c, c.eax);  // 005FF738 push eax
    Push(c, c.esi);  // 005FF739 push esi
    Push(c, 0x0u);  // 005FF73A push 0x00
    Push(c, 0x0u);  // 005FF73C push 0x00
    Push(c, 0x0u);  // 005FF73E push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FF746);  // 005FF740 call [0x0092216C]
    Push(c, 0xCu);  // 005FF746 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FF74E);  // 005FF748 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005FF74E add esp, 0x1C
    if (c.eax != 0) {  // 005FF753 jz 0x005FF767
        W32(c.eax, 0x7F5BA0u);  // 005FF755 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5EDAC0u);  // 005FF75B mov dword ptr [eax+0x04], 0x5EDAC0
        W32(c.eax + 0x8u, c.esi);  // 005FF762 mov [eax+0x08], esi
        goto loc_005FF769;  // 005FF765 jmp 0x005FF769
    }
    c.eax = 0u;  // 005FF767 xor eax, eax
loc_005FF769:
    Push(c, 0x0u);  // 005FF769 push 0x00
    Push(c, c.eax);  // 005FF76B push eax
    Push(c, c.esi);  // 005FF76C push esi
    Push(c, 0x0u);  // 005FF76D push 0x00
    Push(c, 0x0u);  // 005FF76F push 0x00
    Push(c, 0x0u);  // 005FF771 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FF779);  // 005FF773 call [0x0092216C]
    Push(c, 0x186A0u);  // 005FF779 push 0x186A0
    Push(c, c.esi);  // 005FF77E push esi
    CallAt(c, R32(0x922B94u), 0x005FF785);  // 005FF77F call [0x00922B94]
    Push(c, 0xCu);  // 005FF785 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FF78D);  // 005FF787 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 005FF78D add esp, 0x24
    ua = c.eax;
    c.ebx = 0x5BC9D0u;  // 005FF792 mov ebx, 0x5BC9D0
    if (ua != 0) {  // 005FF797 jz 0x005FF7A7
        W32(c.eax, 0x7F5BA0u);  // 005FF799 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 005FF79F mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.esi);  // 005FF7A2 mov [eax+0x08], esi
        goto loc_005FF7A9;  // 005FF7A5 jmp 0x005FF7A9
    }
    c.eax = 0u;  // 005FF7A7 xor eax, eax
loc_005FF7A9:
    Push(c, 0x0u);  // 005FF7A9 push 0x00
    Push(c, c.eax);  // 005FF7AB push eax
    Push(c, c.esi);  // 005FF7AC push esi
    Push(c, 0x0u);  // 005FF7AD push 0x00
    Push(c, 0x0u);  // 005FF7AF push 0x00
    Push(c, 0x0u);  // 005FF7B1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FF7B9);  // 005FF7B3 call [0x0092216C]
    Push(c, 0x186A0u);  // 005FF7B9 push 0x186A0
    Push(c, c.ebp);  // 005FF7BE push ebp
    CallAt(c, R32(0x922B94u), 0x005FF7C5);  // 005FF7BF call [0x00922B94]
    Push(c, 0xCu);  // 005FF7C5 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FF7CD);  // 005FF7C7 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 005FF7CD add esp, 0x24
    if (c.eax != 0) {  // 005FF7D2 jz 0x005FF7E2
        W32(c.eax, 0x7F5BA0u);  // 005FF7D4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebx);  // 005FF7DA mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.ebp);  // 005FF7DD mov [eax+0x08], ebp
        goto loc_005FF7E4;  // 005FF7E0 jmp 0x005FF7E4
    }
    c.eax = 0u;  // 005FF7E2 xor eax, eax
loc_005FF7E4:
    Push(c, 0x0u);  // 005FF7E4 push 0x00
    Push(c, c.eax);  // 005FF7E6 push eax
    Push(c, c.ebp);  // 005FF7E7 push ebp
    Push(c, 0x0u);  // 005FF7E8 push 0x00
    Push(c, 0x0u);  // 005FF7EA push 0x00
    Push(c, 0x0u);  // 005FF7EC push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FF7F4);  // 005FF7EE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005FF7F4 add esp, 0x18
    Push(c, 0x82DDA8u);  // 005FF7F7 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005FF7FC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005FF805);  // 005FF800 call 0x0011EB50
    c.ebx = 0x1Fu;  // 005FF805 mov ebx, 0x1F
    Push(c, 0x80D9D8u);  // 005FF80A push 0x80D9D8
    c.ecx = c.esp + 0x1Cu;  // 005FF80F lea ecx, [esp+0x1C]
    W32(c.esp + 0x6Cu, c.ebx);  // 005FF813 mov [esp+0x6C], ebx
    CallAt(c, 0x0011EB50, 0x005FF81C);  // 005FF817 call 0x0011EB50
    Push(c, 0x0u);  // 005FF81C push 0x00
    Push(c, 0x0u);  // 005FF81E push 0x00
    c.edx = c.esp + 0x1Cu;  // 005FF820 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005FF824 push edx
    c.eax = c.esp + 0x24u;  // 005FF825 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005FF829 push eax
    W8(c.esp + 0x78u, uint8_t(0x20u));  // 005FF82A mov byte ptr [esp+0x78], 0x20
    CallAt(c, R32(0x9221D0u), 0x005FF835);  // 005FF82F call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005FF835 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005FF838 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 005FF83C mov [esp+0x10], eax
    W8(c.esp + 0x68u, uint8_t((c.ebx & 0xFF)));  // 005FF840 mov byte ptr [esp+0x68], bl
    CallAt(c, 0x0011D640, 0x005FF849);  // 005FF844 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005FF849 lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, c.edi);  // 005FF84D mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FF856);  // 005FF851 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 005FF856 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005FF85A push ecx
    Push(c, c.esi);  // 005FF85B push esi
    CallAt(c, R32(0x92287Cu), 0x005FF862);  // 005FF85C call [0x0092287C]
    Push(c, 0xCu);  // 005FF862 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FF86A);  // 005FF864 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 005FF86A add esp, 0x0C
    if (c.eax != 0) {  // 005FF86F jz 0x005FF883
        W32(c.eax, 0x7F5BA0u);  // 005FF871 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D6230u);  // 005FF877 mov dword ptr [eax+0x04], 0x5D6230
        W32(c.eax + 0x8u, c.esi);  // 005FF87E mov [eax+0x08], esi
        goto loc_005FF885;  // 005FF881 jmp 0x005FF885
    }
    c.eax = 0u;  // 005FF883 xor eax, eax
loc_005FF885:
    Push(c, 0x0u);  // 005FF885 push 0x00
    Push(c, c.eax);  // 005FF887 push eax
    Push(c, c.esi);  // 005FF888 push esi
    Push(c, 0x0u);  // 005FF889 push 0x00
    Push(c, 0x0u);  // 005FF88B push 0x00
    Push(c, 0x0u);  // 005FF88D push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FF895);  // 005FF88F call [0x0092216C]
    Push(c, 0x0u);  // 005FF895 push 0x00
    CallAt(c, 0x0011E540, 0x005FF89C);  // 005FF897 call 0x0011E540
    c.esp = c.esp + 0x1Cu;  // 005FF89C add esp, 0x1C
    Push(c, 0x82DDA8u);  // 005FF89F push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 005FF8A4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005FF8AD);  // 005FF8A8 call 0x0011EB50
    c.ebx = 0x21u;  // 005FF8AD mov ebx, 0x21
    Push(c, 0x80D9B8u);  // 005FF8B2 push 0x80D9B8
    c.ecx = c.esp + 0x1Cu;  // 005FF8B7 lea ecx, [esp+0x1C]
    W32(c.esp + 0x6Cu, c.ebx);  // 005FF8BB mov [esp+0x6C], ebx
    CallAt(c, 0x0011EB50, 0x005FF8C4);  // 005FF8BF call 0x0011EB50
    Push(c, 0x0u);  // 005FF8C4 push 0x00
    Push(c, 0x0u);  // 005FF8C6 push 0x00
    c.edx = c.esp + 0x1Cu;  // 005FF8C8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005FF8CC push edx
    c.eax = c.esp + 0x24u;  // 005FF8CD lea eax, [esp+0x24]
    Push(c, c.eax);  // 005FF8D1 push eax
    W8(c.esp + 0x78u, uint8_t(0x22u));  // 005FF8D2 mov byte ptr [esp+0x78], 0x22
    CallAt(c, R32(0x9221D0u), 0x005FF8DD);  // 005FF8D7 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005FF8DD add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 005FF8E0 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 005FF8E4 mov [esp+0x10], eax
    W8(c.esp + 0x68u, uint8_t((c.ebx & 0xFF)));  // 005FF8E8 mov byte ptr [esp+0x68], bl
    CallAt(c, 0x0011D640, 0x005FF8F1);  // 005FF8EC call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005FF8F1 lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, c.edi);  // 005FF8F5 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FF8FE);  // 005FF8F9 call 0x0011D640
    Push(c, 0x80D4E8u);  // 005FF8FE push 0x80D4E8
    c.ecx = c.esp + 0x1Cu;  // 005FF903 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005FF90C);  // 005FF907 call 0x0011EB50
    Push(c, 0x0u);  // 005FF90C push 0x00
    Push(c, 0x0u);  // 005FF90E push 0x00
    Push(c, 0x0u);  // 005FF910 push 0x00
    c.ecx = c.esp + 0x24u;  // 005FF912 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 005FF916 push 0xD786B4C
    Push(c, c.ecx);  // 005FF91B push ecx
    W32(c.esp + 0x7Cu, 0x23u);  // 005FF91C mov dword ptr [esp+0x7C], 0x23
    CallAt(c, R32(0x9221C4u), 0x005FF92A);  // 005FF924 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005FF92A add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005FF92D lea ecx, [esp+0x18]
    c.ebp = c.eax;  // 005FF931 mov ebp, eax
    W32(c.esp + 0x68u, c.edi);  // 005FF933 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FF93C);  // 005FF937 call 0x0011D640
    Push(c, 0x0u);  // 005FF93C push 0x00
    CallAt(c, 0x0011E540, 0x005FF943);  // 005FF93E call 0x0011E540
    c.edx = c.esp + 0x14u;  // 005FF943 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005FF947 push edx
    Push(c, c.ebp);  // 005FF948 push ebp
    CallAt(c, R32(0x92287Cu), 0x005FF94F);  // 005FF949 call [0x0092287C]
    Push(c, 0xCu);  // 005FF94F push 0x0C
    CallAt(c, R32(0x922928u), 0x005FF957);  // 005FF951 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 005FF957 add esp, 0x10
    if (c.eax != 0) {  // 005FF95C jz 0x005FF970
        W32(c.eax, 0x7F5BA0u);  // 005FF95E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D6230u);  // 005FF964 mov dword ptr [eax+0x04], 0x5D6230
        W32(c.eax + 0x8u, c.esi);  // 005FF96B mov [eax+0x08], esi
        goto loc_005FF972;  // 005FF96E jmp 0x005FF972
    }
    c.eax = 0u;  // 005FF970 xor eax, eax
loc_005FF972:
    Push(c, 0x0u);  // 005FF972 push 0x00
    Push(c, c.eax);  // 005FF974 push eax
    Push(c, c.esi);  // 005FF975 push esi
    Push(c, 0x0u);  // 005FF976 push 0x00
    Push(c, 0x0u);  // 005FF978 push 0x00
    Push(c, 0x0u);  // 005FF97A push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FF982);  // 005FF97C call [0x0092216C]
    Push(c, c.ebp);  // 005FF982 push ebp
    CallAt(c, R32(0x922880u), 0x005FF989);  // 005FF983 call [0x00922880]
    Push(c, c.esi);  // 005FF989 push esi
    CallAt(c, R32(0x922880u), 0x005FF990);  // 005FF98A call [0x00922880]
    Push(c, 0x3E800000u);  // 005FF990 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x005FF99A);  // 005FF995 call 0x0011E4F0
    Push(c, 0xCu);  // 005FF99A push 0x0C
    CallAt(c, R32(0x922928u), 0x005FF9A2);  // 005FF99C call [0x00922928]
    c.esp = c.esp + 0x28u;  // 005FF9A2 add esp, 0x28
    if (c.eax != 0) {  // 005FF9A7 jz 0x005FF9BB
        W32(c.eax, 0x7F5BA0u);  // 005FF9A9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D63A0u);  // 005FF9AF mov dword ptr [eax+0x04], 0x5D63A0
        W32(c.eax + 0x8u, c.ebp);  // 005FF9B6 mov [eax+0x08], ebp
        goto loc_005FF9BD;  // 005FF9B9 jmp 0x005FF9BD
    }
    c.eax = 0u;  // 005FF9BB xor eax, eax
loc_005FF9BD:
    Push(c, 0x0u);  // 005FF9BD push 0x00
    Push(c, c.eax);  // 005FF9BF push eax
    Push(c, c.ebp);  // 005FF9C0 push ebp
    Push(c, 0x0u);  // 005FF9C1 push 0x00
    Push(c, 0x0u);  // 005FF9C3 push 0x00
    Push(c, 0x0u);  // 005FF9C5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FF9CD);  // 005FF9C7 call [0x0092216C]
    Push(c, 0xCu);  // 005FF9CD push 0x0C
    CallAt(c, R32(0x922928u), 0x005FF9D5);  // 005FF9CF call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005FF9D5 add esp, 0x1C
    if (c.eax != 0) {  // 005FF9DA jz 0x005FF9EE
        W32(c.eax, 0x7F5BA0u);  // 005FF9DC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BE600u);  // 005FF9E2 mov dword ptr [eax+0x04], 0x5BE600
        W32(c.eax + 0x8u, c.ebp);  // 005FF9E9 mov [eax+0x08], ebp
        goto loc_005FF9F0;  // 005FF9EC jmp 0x005FF9F0
    }
    c.eax = 0u;  // 005FF9EE xor eax, eax
loc_005FF9F0:
    Push(c, 0x0u);  // 005FF9F0 push 0x00
    Push(c, c.eax);  // 005FF9F2 push eax
    Push(c, c.ebp);  // 005FF9F3 push ebp
    Push(c, 0x0u);  // 005FF9F4 push 0x00
    Push(c, 0x0u);  // 005FF9F6 push 0x00
    Push(c, 0x0u);  // 005FF9F8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FFA00);  // 005FF9FA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005FFA00 add esp, 0x18
    Push(c, 0x80A418u);  // 005FFA03 push 0x80A418
    c.ecx = c.esp + 0x1Cu;  // 005FFA08 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005FFA11);  // 005FFA0C call 0x0011EB50
    Push(c, 0x0u);  // 005FFA11 push 0x00
    Push(c, 0x0u);  // 005FFA13 push 0x00
    Push(c, 0x0u);  // 005FFA15 push 0x00
    c.eax = c.esp + 0x24u;  // 005FFA17 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 005FFA1B push 0xD786B4C
    Push(c, c.eax);  // 005FFA20 push eax
    W32(c.esp + 0x7Cu, 0x24u);  // 005FFA21 mov dword ptr [esp+0x7C], 0x24
    CallAt(c, R32(0x9221C4u), 0x005FFA2F);  // 005FFA29 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005FFA2F add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005FFA32 lea ecx, [esp+0x18]
    c.ebx = c.eax;  // 005FFA36 mov ebx, eax
    W32(c.esp + 0x68u, c.edi);  // 005FFA38 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FFA41);  // 005FFA3C call 0x0011D640
    Push(c, 0xCu);  // 005FFA41 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FFA49);  // 005FFA43 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FFA49 add esp, 0x04
    if (c.eax != 0) {  // 005FFA4E jz 0x005FFA62
        W32(c.eax, 0x7F5BA0u);  // 005FFA50 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5F1AC0u);  // 005FFA56 mov dword ptr [eax+0x04], 0x5F1AC0
        W32(c.eax + 0x8u, c.ebx);  // 005FFA5D mov [eax+0x08], ebx
        goto loc_005FFA64;  // 005FFA60 jmp 0x005FFA64
    }
    c.eax = 0u;  // 005FFA62 xor eax, eax
loc_005FFA64:
    Push(c, 0x0u);  // 005FFA64 push 0x00
    Push(c, c.eax);  // 005FFA66 push eax
    Push(c, c.ebx);  // 005FFA67 push ebx
    Push(c, 0x0u);  // 005FFA68 push 0x00
    Push(c, 0x0u);  // 005FFA6A push 0x00
    Push(c, 0x0u);  // 005FFA6C push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FFA74);  // 005FFA6E call [0x0092216C]
    Push(c, 0x0u);  // 005FFA74 push 0x00
    CallAt(c, 0x0011E540, 0x005FFA7B);  // 005FFA76 call 0x0011E540
    c.esp = c.esp + 0x1Cu;  // 005FFA7B add esp, 0x1C
    Push(c, 0x80A404u);  // 005FFA7E push 0x80A404
    c.ecx = c.esp + 0x1Cu;  // 005FFA83 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005FFA8C);  // 005FFA87 call 0x0011EB50
    Push(c, 0x0u);  // 005FFA8C push 0x00
    Push(c, 0x0u);  // 005FFA8E push 0x00
    Push(c, 0x0u);  // 005FFA90 push 0x00
    c.ecx = c.esp + 0x24u;  // 005FFA92 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 005FFA96 push 0xD786B4C
    Push(c, c.ecx);  // 005FFA9B push ecx
    W32(c.esp + 0x7Cu, 0x25u);  // 005FFA9C mov dword ptr [esp+0x7C], 0x25
    CallAt(c, R32(0x9221C4u), 0x005FFAAA);  // 005FFAA4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005FFAAA add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005FFAAD lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.eax);  // 005FFAB1 mov [esp+0x2C], eax
    W32(c.esp + 0x68u, c.edi);  // 005FFAB5 mov [esp+0x68], edi
    CallAt(c, 0x0011D640, 0x005FFABE);  // 005FFAB9 call 0x0011D640
    c.edx = R32(c.esp + 0x2Cu);  // 005FFABE mov edx, [esp+0x2C]
    Push(c, c.edx);  // 005FFAC2 push edx
    c.eax = c.esp + 0x58u;  // 005FFAC3 lea eax, [esp+0x58]
    Push(c, c.eax);  // 005FFAC7 push eax
    CallAt(c, R32(0x922B20u), 0x005FFACE);  // 005FFAC8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005FFACE mov ecx, [eax]
    Push(c, 0x0u);  // 005FFAD0 push 0x00
    W32(c.esp + 0x54u, c.ecx);  // 005FFAD2 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 005FFAD6 mov edx, [eax+0x04]
    Push(c, 0x0u);  // 005FFAD9 push 0x00
    Push(c, 0x40E00000u);  // 005FFADB push 0x40E00000
    c.ecx = c.esp + 0x5Cu;  // 005FFAE0 lea ecx, [esp+0x5C]
    W32(c.esp + 0x60u, c.edx);  // 005FFAE4 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 005FFAE8 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 005FFAEB push ecx
    Push(c, c.ebx);  // 005FFAEC push ebx
    W32(c.esp + 0x6Cu, c.eax);  // 005FFAED mov [esp+0x6C], eax
    CallAt(c, R32(0x922794u), 0x005FFAF7);  // 005FFAF1 call [0x00922794]
    Push(c, 0xCu);  // 005FFAF7 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FFAFF);  // 005FFAF9 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 005FFAFF add esp, 0x20
    if (c.eax != 0) {  // 005FFB04 jz 0x005FFB18
        W32(c.eax, 0x7F5BA0u);  // 005FFB06 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5D63A0u);  // 005FFB0C mov dword ptr [eax+0x04], 0x5D63A0
        W32(c.eax + 0x8u, c.ebx);  // 005FFB13 mov [eax+0x08], ebx
        goto loc_005FFB1A;  // 005FFB16 jmp 0x005FFB1A
    }
    c.eax = 0u;  // 005FFB18 xor eax, eax
loc_005FFB1A:
    Push(c, 0x0u);  // 005FFB1A push 0x00
    Push(c, c.eax);  // 005FFB1C push eax
    Push(c, c.ebx);  // 005FFB1D push ebx
    Push(c, 0x0u);  // 005FFB1E push 0x00
    Push(c, 0x0u);  // 005FFB20 push 0x00
    Push(c, 0x0u);  // 005FFB22 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FFB2A);  // 005FFB24 call [0x0092216C]
    Push(c, 0xCu);  // 005FFB2A push 0x0C
    CallAt(c, R32(0x922928u), 0x005FFB32);  // 005FFB2C call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005FFB32 add esp, 0x1C
    if (c.eax != 0) {  // 005FFB37 jz 0x005FFB4B
        W32(c.eax, 0x7F5BA0u);  // 005FFB39 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BE600u);  // 005FFB3F mov dword ptr [eax+0x04], 0x5BE600
        W32(c.eax + 0x8u, c.ebx);  // 005FFB46 mov [eax+0x08], ebx
        goto loc_005FFB4D;  // 005FFB49 jmp 0x005FFB4D
    }
    c.eax = 0u;  // 005FFB4B xor eax, eax
loc_005FFB4D:
    Push(c, 0x0u);  // 005FFB4D push 0x00
    Push(c, c.eax);  // 005FFB4F push eax
    Push(c, c.ebx);  // 005FFB50 push ebx
    Push(c, 0x0u);  // 005FFB51 push 0x00
    Push(c, 0x0u);  // 005FFB53 push 0x00
    Push(c, 0x0u);  // 005FFB55 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FFB5D);  // 005FFB57 call [0x0092216C]
    Push(c, 0xCu);  // 005FFB5D push 0x0C
    CallAt(c, R32(0x922928u), 0x005FFB65);  // 005FFB5F call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005FFB65 add esp, 0x1C
    ua = c.eax;
    c.edi = 0x5BEF20u;  // 005FFB6A mov edi, 0x5BEF20
    if (ua != 0) {  // 005FFB6F jz 0x005FFB7F
        W32(c.eax, 0x7F5BA0u);  // 005FFB71 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 005FFB77 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005FFB7A mov [eax+0x08], esi
        goto loc_005FFB81;  // 005FFB7D jmp 0x005FFB81
    }
    c.eax = 0u;  // 005FFB7F xor eax, eax
loc_005FFB81:
    Push(c, 0x0u);  // 005FFB81 push 0x00
    Push(c, c.eax);  // 005FFB83 push eax
    Push(c, c.esi);  // 005FFB84 push esi
    Push(c, 0x0u);  // 005FFB85 push 0x00
    Push(c, 0x0u);  // 005FFB87 push 0x00
    Push(c, 0x0u);  // 005FFB89 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FFB91);  // 005FFB8B call [0x0092216C]
    Push(c, 0xCu);  // 005FFB91 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FFB99);  // 005FFB93 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005FFB99 add esp, 0x1C
    if (c.eax != 0) {  // 005FFB9E jz 0x005FFBAE
        W32(c.eax, 0x7F5BA0u);  // 005FFBA0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 005FFBA6 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.ebp);  // 005FFBA9 mov [eax+0x08], ebp
        goto loc_005FFBB0;  // 005FFBAC jmp 0x005FFBB0
    }
    c.eax = 0u;  // 005FFBAE xor eax, eax
loc_005FFBB0:
    Push(c, 0x0u);  // 005FFBB0 push 0x00
    Push(c, c.eax);  // 005FFBB2 push eax
    Push(c, c.ebp);  // 005FFBB3 push ebp
    Push(c, 0x0u);  // 005FFBB4 push 0x00
    Push(c, 0x0u);  // 005FFBB6 push 0x00
    Push(c, 0x0u);  // 005FFBB8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FFBC0);  // 005FFBBA call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FFBC0 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FFBC5 add esp, 0x18
    if (c.eax != 0) {  // 005FFBCA jz 0x005FFBD1
        c.eax = c.eax + 0x4u;  // 005FFBCC add eax, 0x04
        goto loc_005FFBD3;  // 005FFBCF jmp 0x005FFBD3
    }
    c.eax = 0u;  // 005FFBD1 xor eax, eax
loc_005FFBD3:
    c.edi = R32(c.eax);  // 005FFBD3 mov edi, [eax]
    Push(c, 0xCu);  // 005FFBD5 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FFBDD);  // 005FFBD7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FFBDD add esp, 0x04
    if (c.eax != 0) {  // 005FFBE2 jz 0x005FFBF6
        W32(c.eax, 0x7F5BA0u);  // 005FFBE4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5FC080u);  // 005FFBEA mov dword ptr [eax+0x04], 0x5FC080
        W32(c.eax + 0x8u, c.edi);  // 005FFBF1 mov [eax+0x08], edi
        goto loc_005FFBF8;  // 005FFBF4 jmp 0x005FFBF8
    }
    c.eax = 0u;  // 005FFBF6 xor eax, eax
loc_005FFBF8:
    Push(c, 0x0u);  // 005FFBF8 push 0x00
    Push(c, c.eax);  // 005FFBFA push eax
    Push(c, c.edi);  // 005FFBFB push edi
    Push(c, 0x0u);  // 005FFBFC push 0x00
    Push(c, 0x0u);  // 005FFBFE push 0x00
    Push(c, 0x0u);  // 005FFC00 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FFC08);  // 005FFC02 call [0x0092216C]
    c.eax = R32(0x921EBCu);  // 005FFC08 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x18u;  // 005FFC0D add esp, 0x18
    if (c.eax != 0) {  // 005FFC12 jz 0x005FFC19
        c.eax = c.eax + 0x4u;  // 005FFC14 add eax, 0x04
        goto loc_005FFC1B;  // 005FFC17 jmp 0x005FFC1B
    }
    c.eax = 0u;  // 005FFC19 xor eax, eax
loc_005FFC1B:
    LoadSS(c, 0, R32(0x83ECE8u));  // 005FFC1B movss xmm0, dword ptr [0x0083ECE8]
    c.edi = R32(c.eax);  // 005FFC23 mov edi, [eax]
    Push(c, 0x10u);  // 005FFC25 push 0x10
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005FFC27 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922928u), 0x005FFC33);  // 005FFC2D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005FFC33 add esp, 0x04
    if (c.eax != 0) {  // 005FFC38 jz 0x005FFC53
        c.edx = R32(c.esp + 0x2Cu);  // 005FFC3A mov edx, [esp+0x2C]
        W32(c.eax, 0x7F4A70u);  // 005FFC3E mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x5C9000u);  // 005FFC44 mov dword ptr [eax+0x04], 0x5C9000
        W32(c.eax + 0x8u, c.edi);  // 005FFC4B mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.edx);  // 005FFC4E mov [eax+0x0C], edx
        goto loc_005FFC55;  // 005FFC51 jmp 0x005FFC55
    }
    c.eax = 0u;  // 005FFC53 xor eax, eax
loc_005FFC55:
    Push(c, 0x0u);  // 005FFC55 push 0x00
    Push(c, c.eax);  // 005FFC57 push eax
    Push(c, c.edi);  // 005FFC58 push edi
    Push(c, 0x0u);  // 005FFC59 push 0x00
    Push(c, 0x0u);  // 005FFC5B push 0x00
    Push(c, 0x0u);  // 005FFC5D push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FFC65);  // 005FFC5F call [0x0092216C]
    Push(c, 0x3DCCCCCDu);  // 005FFC65 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005FFC6F);  // 005FFC6A call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005FFC6F mov eax, [0x00921EBC]
    W8(c.eax + 0x260u, uint8_t(0x0u));  // 005FFC74 mov byte ptr [eax+0x260], 0x00
    c.ecx = R32(0x921EBCu);  // 005FFC7B mov ecx, [0x00921EBC]
    c.edx = R32(c.ecx + 0x4u);  // 005FFC81 mov edx, [ecx+0x04]
    Push(c, 0x2EC03440u);  // 005FFC84 push 0x2EC03440
    Push(c, c.edx);  // 005FFC89 push edx
    CallAt(c, R32(0x9221A4u), 0x005FFC90);  // 005FFC8A call [0x009221A4]
    Push(c, 0xCu);  // 005FFC90 push 0x0C
    CallAt(c, R32(0x922928u), 0x005FFC98);  // 005FFC92 call [0x00922928]
    c.esp = c.esp + 0x28u;  // 005FFC98 add esp, 0x28
    if (c.eax != 0) {  // 005FFC9D jz 0x005FFCB1
        W32(c.eax, 0x7F5BA0u);  // 005FFC9F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5BE860u);  // 005FFCA5 mov dword ptr [eax+0x04], 0x5BE860
        W32(c.eax + 0x8u, c.esi);  // 005FFCAC mov [eax+0x08], esi
        goto loc_005FFCB3;  // 005FFCAF jmp 0x005FFCB3
    }
    c.eax = 0u;  // 005FFCB1 xor eax, eax
loc_005FFCB3:
    Push(c, 0x0u);  // 005FFCB3 push 0x00
    Push(c, c.eax);  // 005FFCB5 push eax
    Push(c, c.esi);  // 005FFCB6 push esi
    Push(c, 0x0u);  // 005FFCB7 push 0x00
    Push(c, 0x0u);  // 005FFCB9 push 0x00
    Push(c, 0x0u);  // 005FFCBB push 0x00
    CallAt(c, R32(0x92216Cu), 0x005FFCC3);  // 005FFCBD call [0x0092216C]
    c.ecx = R32(c.esp + 0x78u);  // 005FFCC3 mov ecx, [esp+0x78]
    c.esp = c.esp + 0x18u;  // 005FFCC7 add esp, 0x18
    c.edi = Pop(c);  // 005FFCCA pop edi
    c.esi = Pop(c);  // 005FFCCB pop esi
    c.ebp = Pop(c);  // 005FFCCC pop ebp
    W32(c.fs_base, c.ecx);  // 005FFCCD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005FFCD4 pop ebx
    c.esp = c.esp + 0x5Cu;  // 005FFCD5 add esp, 0x5C
    return Ret(c);  // 005FFCD8 ret
}

// BroLvl_gela_SetupCheckpoints (005FFF70): calls ScrCall_GScr_GetCvar ("checkpoint"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("event00_igc_end", "gela_zone01"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_zone02"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_zone06"), the script interface's GScr_RestorePlayerLoadout, the script interface's GScr_MusicPlay, BroLvl_gela_SetupEvent1Dukws, the script interface's Scr_QueueNotify (2 times), ScrCall_GScr_GetCvar ("checkpoint"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("event02_beach_landing", "gela_zone01"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_zone02"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_zone05"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_Char_lod1"), the script interface's GScr_RestorePlayerLoadout, the script interface's GScr_MusicPlay, BroLvl_gela_CheckpointBeachLanding_WaitFramesLoop_5DDD80, the script interface's GScr_ObjectiveAddLocalizedWithPosition ("active") (2 times), the script interface's GScr_ObjectiveAddWithPosition ("active") (3 times), the script interface's Scr_SetObjectiveState ("current") (4 times), the script interface's Objective_ToggleRing, ScrCall_GScr_GetCvar ("checkpoint"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("event02_igc_end", "gela_zone01"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_zone02"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_zone05"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_Char_lod1"), the script interface's GScr_RestorePlayerLoadout, the script interface's GScr_MusicPlay, BroLvl_gela_CheckpointBeachIgc, ScrCall_GScr_GetCvar ("event03_bunker_dead_end", "checkpoint"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone01"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone02"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone03"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone04"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone05"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone06"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone07"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_bunkers"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_dyn_vehicles1"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_zone08"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_zone09"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_dyn_vehicles2"), the script interface's GScr_RestorePlayerLoadout, the script interface's GScr_MusicPlay, BroLvl_gela_CheckpointBunkerDeadEnd_WaitFrames_5DE1C0, ScrCall_GScr_GetCvar ("event05_bridge_cleared", "checkpoint"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone01"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone02"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone03"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone04"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone05"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone06"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone07"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_bunkers"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_dyn_vehicles1"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_zone08"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_zone09"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_dyn_vehicles2"), the script interface's GScr_RestorePlayerLoadout, the script interface's GScr_MusicPlay, BroLvl_gela_CheckpointBridgeCleared_WaitFramesLoop_5D6780, ScrIface_CallVa2B4 ("active"), ScrIface_CallVa2B4 ("done"), the script interface's GScr_ObjectiveCurrent, a tail jump to 0x60107B, ScrCall_GScr_GetCvar ("event08_town_entrance", "checkpoint"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone01"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone02"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone03"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone04"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone05"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone06"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone07"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_bunkers"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_dyn_vehicles1"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone08"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone09"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone13"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_zone15"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_zone16"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_zone18"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_zone19"), the script interface's GScr_MusicPlay, the script interface's GScr_RestorePlayerLoadout, BroLvl_gela_CheckpointTownEntrance, ScrIface_CallVa2B4 ("active"), the script interface's GScr_ObjectiveCurrent, a tail jump to 0x60107B, ScrCall_GScr_GetCvar ("event10_cellar_exit", "checkpoint"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone01"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone02"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone03"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone04"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone05"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone06"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone07"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_bunkers"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_dyn_vehicles1"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_dyn_vehicles2"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone08"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone09"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone13"), BroLvl_gela_FindZone_GameApi_SetFloat34AndBump ("gela_zone15"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_zone18"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_zone19"), BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 ("gela_zone20"), the script interface's GScr_MusicPlay, the script interface's GScr_RestorePlayerLoadout, BroLvl_gela_CheckpointCellarExit, ScrIface_CallVa2B4 ("active") (2 times), the script interface's GScr_ObjectiveCurrent, the script interface's Objective_ToggleRing (notify hashes 0xFFFFFFFF, 0x73E25749, 0xFD19C74A, 0x11794A01, 0xA8FE3FD4, 0x47286E92, 0xD37FC987, 0x7DA8DF2C); in an SEH frame, its script strings released
void BroLvl_gela_SetupCheckpoints(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005FFF70 push 0xFFFFFFFF
    Push(c, 0x352E37u);  // 005FFF72 push 0x352E37
    c.eax = R32(c.fs_base);  // 005FFF77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005FFF7D push eax
    W32(c.fs_base, c.esp);  // 005FFF7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 005FFF85 sub esp, 0x24
    Push(c, c.ebx);  // 005FFF88 push ebx
    Push(c, c.esi);  // 005FFF89 push esi
    Push(c, c.edi);  // 005FFF8A push edi
    c.eax = c.esp + 0xCu;  // 005FFF8B lea eax, [esp+0x0C]
    Push(c, 0x8353B8u);  // 005FFF8F push 0x8353B8
    Push(c, c.eax);  // 005FFF94 push eax
    CallAt(c, 0x0011A6B0, 0x005FFF9A);  // 005FFF95 call 0x0011A6B0
    Push(c, 0x80C3CCu);  // 005FFF9A push 0x80C3CC
    Push(c, c.eax);  // 005FFF9F push eax
    W32(c.esp + 0x48u, 0x0u);  // 005FFFA0 mov dword ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D7C0, 0x005FFFAD);  // 005FFFA8 call 0x0011D7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 005FFFAD or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005FFFB0 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 005FFFB3 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005FFFB7 mov bl, al
    W32(c.esp + 0x38u, c.esi);  // 005FFFB9 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x005FFFC2);  // 005FFFBD call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 005FFFC4 jz 0x006000B7
        c.ecx = R32(0x921EBCu);  // 005FFFCA mov ecx, [0x00921EBC]
        Push(c, c.ecx);  // 005FFFD0 push ecx
        c.ebx = 0x1u;  // 005FFFD1 mov ebx, 0x01
        W8(c.ecx + 0x260u, uint8_t((c.ebx & 0xFF)));  // 005FFFD6 mov byte ptr [ecx+0x260], bl
        c.ecx = c.esp;  // 005FFFDC mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 005FFFDE mov [esp+0x18], esp
        Push(c, 0x80BBA0u);  // 005FFFE2 push 0x80BBA0
        CallAt(c, 0x0011EB50, 0x005FFFEC);  // 005FFFE7 call 0x0011EB50
        CallAt(c, 0x005BD800, 0x005FFFF1);  // 005FFFEC call 0x005BD800
        c.ecx = c.esp;  // 005FFFF1 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 005FFFF3 mov [esp+0x18], esp
        Push(c, 0x80B920u);  // 005FFFF7 push 0x80B920
        CallAt(c, 0x0011EB50, 0x00600001);  // 005FFFFC call 0x0011EB50
        CallAt(c, 0x005BD800, 0x00600006);  // 00600001 call 0x005BD800
        c.ecx = c.esp;  // 00600006 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600008 mov [esp+0x18], esp
        Push(c, 0x80BCE0u);  // 0060000C push 0x80BCE0
        CallAt(c, 0x0011EB50, 0x00600016);  // 00600011 call 0x0011EB50
        CallAt(c, 0x005BD800, 0x0060001B);  // 00600016 call 0x005BD800
        c.edx = R32(0x921EBCu);  // 0060001B mov edx, [0x00921EBC]
        c.esp = c.esp + 0x4u;  // 00600021 add esp, 0x04
        W8(c.edx + 0x868u, uint8_t((c.ebx & 0xFF)));  // 00600024 mov byte ptr [edx+0x868], bl
        CallAt(c, R32(0x922324u), 0x00600030);  // 0060002A call [0x00922324]
        Push(c, 0x80DA3Cu);  // 00600030 push 0x80DA3C
        c.ecx = c.esp + 0x10u;  // 00600035 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0060003E);  // 00600039 call 0x0011EB50
        c.eax = c.esp + 0xCu;  // 0060003E lea eax, [esp+0x0C]
        Push(c, c.eax);  // 00600042 push eax
        W32(c.esp + 0x3Cu, c.ebx);  // 00600043 mov [esp+0x3C], ebx
        CallAt(c, R32(0x922308u), 0x0060004D);  // 00600047 call [0x00922308]
        c.esp = c.esp + 0x4u;  // 0060004D add esp, 0x04
        c.ecx = c.esp + 0xCu;  // 00600050 lea ecx, [esp+0x0C]
        W32(c.esp + 0x38u, c.esi);  // 00600054 mov [esp+0x38], esi
        CallAt(c, 0x0011D640, 0x0060005D);  // 00600058 call 0x0011D640
        CallAt(c, 0x005FE850, 0x00600062);  // 0060005D call 0x005FE850
        c.eax = R32(0x921EBCu);  // 00600062 mov eax, [0x00921EBC]
        if (c.eax != 0) {  // 00600069 jz 0x00600092
            c.ecx = R32(c.eax + 0x4u);  // 0060006B mov ecx, [eax+0x04]
            c.eax = c.eax + 0x4u;  // 0060006E add eax, 0x04
            Push(c, 0x73E25749u);  // 00600071 push 0x73E25749
            Push(c, c.ecx);  // 00600076 push ecx
            CallAt(c, R32(0x9221A4u), 0x0060007D);  // 00600077 call [0x009221A4]
            c.esp = c.esp + 0x8u;  // 0060007D add esp, 0x08
            c.ecx = R32(c.esp + 0x30u);  // 00600080 mov ecx, [esp+0x30]
            W32(c.fs_base, c.ecx);  // 00600084 mov fs:[0x00000000], ecx
            c.edi = Pop(c);  // 0060008B pop edi
            c.esi = Pop(c);  // 0060008C pop esi
            c.ebx = Pop(c);  // 0060008D pop ebx
            c.esp = c.esp + 0x30u;  // 0060008E add esp, 0x30
            return Ret(c);  // 00600091 ret
        }
        c.eax = 0u;  // 00600092 xor eax, eax
        c.ecx = R32(c.eax);  // 00600094 mov ecx, [eax]
        Push(c, 0x73E25749u);  // 00600096 push 0x73E25749
        Push(c, c.ecx);  // 0060009B push ecx
        CallAt(c, R32(0x9221A4u), 0x006000A2);  // 0060009C call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 006000A2 add esp, 0x08
        c.ecx = R32(c.esp + 0x30u);  // 006000A5 mov ecx, [esp+0x30]
        W32(c.fs_base, c.ecx);  // 006000A9 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 006000B0 pop edi
        c.esi = Pop(c);  // 006000B1 pop esi
        c.ebx = Pop(c);  // 006000B2 pop ebx
        c.esp = c.esp + 0x30u;  // 006000B3 add esp, 0x30
        return Ret(c);  // 006000B6 ret
    }
    c.edx = c.esp + 0xCu;  // 006000B7 lea edx, [esp+0x0C]
    Push(c, 0x8353B8u);  // 006000BB push 0x8353B8
    Push(c, c.edx);  // 006000C0 push edx
    CallAt(c, 0x0011A6B0, 0x006000C6);  // 006000C1 call 0x0011A6B0
    Push(c, 0x80D0BCu);  // 006000C6 push 0x80D0BC
    Push(c, c.eax);  // 006000CB push eax
    W32(c.esp + 0x48u, 0x2u);  // 006000CC mov dword ptr [esp+0x48], 0x02
    CallAt(c, 0x0011D7C0, 0x006000D9);  // 006000D4 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 006000D9 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006000DC lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006000E0 mov bl, al
    W32(c.esp + 0x38u, c.esi);  // 006000E2 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006000EB);  // 006000E6 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006000ED jz 0x0060055D
        c.eax = R32(0x921EBCu);  // 006000F3 mov eax, [0x00921EBC]
        Push(c, c.ecx);  // 006000F8 push ecx
        c.ecx = c.esp;  // 006000F9 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006000FB mov [esp+0x18], esp
        c.ebx = 0x1u;  // 006000FF mov ebx, 0x01
        Push(c, 0x80BBA0u);  // 00600104 push 0x80BBA0
        W8(c.eax + 0x260u, uint8_t((c.ebx & 0xFF)));  // 00600109 mov byte ptr [eax+0x260], bl
        CallAt(c, 0x0011EB50, 0x00600114);  // 0060010F call 0x0011EB50
        CallAt(c, 0x005BD800, 0x00600119);  // 00600114 call 0x005BD800
        c.ecx = c.esp;  // 00600119 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 0060011B mov [esp+0x18], esp
        Push(c, 0x80B920u);  // 0060011F push 0x80B920
        CallAt(c, 0x0011EB50, 0x00600129);  // 00600124 call 0x0011EB50
        CallAt(c, 0x005BD800, 0x0060012E);  // 00600129 call 0x005BD800
        c.ecx = c.esp;  // 0060012E mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600130 mov [esp+0x18], esp
        Push(c, 0x80BD9Cu);  // 00600134 push 0x80BD9C
        CallAt(c, 0x0011EB50, 0x0060013E);  // 00600139 call 0x0011EB50
        CallAt(c, 0x005BD800, 0x00600143);  // 0060013E call 0x005BD800
        c.ecx = c.esp;  // 00600143 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600145 mov [esp+0x18], esp
        Push(c, 0x80C8F0u);  // 00600149 push 0x80C8F0
        CallAt(c, 0x0011EB50, 0x00600153);  // 0060014E call 0x0011EB50
        CallAt(c, 0x005BD800, 0x00600158);  // 00600153 call 0x005BD800
        c.ecx = R32(0x921EBCu);  // 00600158 mov ecx, [0x00921EBC]
        c.esp = c.esp + 0x4u;  // 0060015E add esp, 0x04
        W8(c.ecx + 0x868u, uint8_t((c.ebx & 0xFF)));  // 00600161 mov byte ptr [ecx+0x868], bl
        CallAt(c, R32(0x922324u), 0x0060016D);  // 00600167 call [0x00922324]
        Push(c, 0x80A5E4u);  // 0060016D push 0x80A5E4
        c.ecx = c.esp + 0x10u;  // 00600172 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0060017B);  // 00600176 call 0x0011EB50
        c.edx = c.esp + 0xCu;  // 0060017B lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0060017F push edx
        W32(c.esp + 0x3Cu, 0x3u);  // 00600180 mov dword ptr [esp+0x3C], 0x03
        CallAt(c, R32(0x922308u), 0x0060018E);  // 00600188 call [0x00922308]
        c.esp = c.esp + 0x4u;  // 0060018E add esp, 0x04
        c.ecx = c.esp + 0xCu;  // 00600191 lea ecx, [esp+0x0C]
        W32(c.esp + 0x38u, c.esi);  // 00600195 mov [esp+0x38], esi
        CallAt(c, 0x0011D640, 0x0060019E);  // 00600199 call 0x0011D640
        CallAt(c, 0x005DDD80, 0x006001A3);  // 0060019E call 0x005DDD80
        Push(c, 0x83AECCu);  // 006001A3 push 0x83AECC
        c.ecx = c.esp + 0x10u;  // 006001A8 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x006001B1);  // 006001AC call 0x0011EB50
        LoadSS(c, 0, R32(0x808C84u));  // 006001B1 movss xmm0, dword ptr [0x00808C84]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006001B9 movss [esp+0x18], xmm0
        c.eax = R32(c.esp + 0x18u);  // 006001BF mov eax, [esp+0x18]
        LoadSS(c, 0, R32(0x808C80u));  // 006001C3 movss xmm0, dword ptr [0x00808C80]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006001CB movss [esp+0x1C], xmm0
        c.ecx = R32(c.esp + 0x1Cu);  // 006001D1 mov ecx, [esp+0x1C]
        LoadSS(c, 0, R32(0x7FF588u));  // 006001D5 movss xmm0, dword ptr [0x007FF588]
        W32(c.esp + 0x24u, c.eax);  // 006001DD mov [esp+0x24], eax
        c.eax = c.esp + 0x24u;  // 006001E1 lea eax, [esp+0x24]
        Push(c, c.eax);  // 006001E5 push eax
        W32(c.esp + 0x2Cu, c.ecx);  // 006001E6 mov [esp+0x2C], ecx
        Push(c, 0xFD19C74Au);  // 006001EA push 0xFD19C74A
        c.ecx = c.esp + 0x14u;  // 006001EF lea ecx, [esp+0x14]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006001F3 movss [esp+0x28], xmm0
        c.edx = R32(c.esp + 0x28u);  // 006001F9 mov edx, [esp+0x28]
        Push(c, c.ecx);  // 006001FD push ecx
        Push(c, c.ebx);  // 006001FE push ebx
        W32(c.esp + 0x48u, 0x4u);  // 006001FF mov dword ptr [esp+0x48], 0x04
        W32(c.esp + 0x3Cu, c.edx);  // 00600207 mov [esp+0x3C], edx
        CallAt(c, R32(0x9222B4u), 0x00600211);  // 0060020B call [0x009222B4]
        c.esp = c.esp + 0x10u;  // 00600211 add esp, 0x10
        c.ecx = c.esp + 0xCu;  // 00600214 lea ecx, [esp+0x0C]
        W32(c.esp + 0x38u, c.esi);  // 00600218 mov [esp+0x38], esi
        CallAt(c, 0x0011D640, 0x00600221);  // 0060021C call 0x0011D640
        Push(c, 0x83AECCu);  // 00600221 push 0x83AECC
        c.ecx = c.esp + 0x10u;  // 00600226 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0060022F);  // 0060022A call 0x0011EB50
        LoadSS(c, 0, R32(0x808C84u));  // 0060022F movss xmm0, dword ptr [0x00808C84]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00600237 movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x808C80u));  // 0060023D movss xmm0, dword ptr [0x00808C80]
        c.edx = R32(c.esp + 0x18u);  // 00600245 mov edx, [esp+0x18]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00600249 movss [esp+0x1C], xmm0
        LoadSS(c, 0, R32(0x7FF588u));  // 0060024F movss xmm0, dword ptr [0x007FF588]
        W32(c.esp + 0x38u, 0x5u);  // 00600257 mov dword ptr [esp+0x38], 0x05
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0060025F movss [esp+0x20], xmm0
        c.eax = R32(c.esp + 0x1Cu);  // 00600265 mov eax, [esp+0x1C]
        c.ecx = R32(c.esp + 0x20u);  // 00600269 mov ecx, [esp+0x20]
        W32(c.esp + 0x24u, c.edx);  // 0060026D mov [esp+0x24], edx
        c.edx = c.esp + 0x24u;  // 00600271 lea edx, [esp+0x24]
        Push(c, c.edx);  // 00600275 push edx
        W32(c.esp + 0x2Cu, c.eax);  // 00600276 mov [esp+0x2C], eax
        Push(c, 0x11794A01u);  // 0060027A push 0x11794A01
        c.eax = c.esp + 0x14u;  // 0060027F lea eax, [esp+0x14]
        Push(c, c.eax);  // 00600283 push eax
        Push(c, 0x2u);  // 00600284 push 0x02
        W32(c.esp + 0x3Cu, c.ecx);  // 00600286 mov [esp+0x3C], ecx
        CallAt(c, R32(0x9222B4u), 0x00600290);  // 0060028A call [0x009222B4]
        c.esp = c.esp + 0x10u;  // 00600290 add esp, 0x10
        c.ecx = c.esp + 0xCu;  // 00600293 lea ecx, [esp+0x0C]
        W32(c.esp + 0x38u, c.esi);  // 00600297 mov [esp+0x38], esi
        CallAt(c, 0x0011D640, 0x006002A0);  // 0060029B call 0x0011D640
        Push(c, 0x83AECCu);  // 006002A0 push 0x83AECC
        c.ecx = c.esp + 0x10u;  // 006002A5 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x006002AE);  // 006002A9 call 0x0011EB50
        c.ebx = 0x6u;  // 006002AE mov ebx, 0x06
        Push(c, 0x82DFEBu);  // 006002B3 push 0x82DFEB
        c.ecx = c.esp + 0x18u;  // 006002B8 lea ecx, [esp+0x18]
        W32(c.esp + 0x3Cu, c.ebx);  // 006002BC mov [esp+0x3C], ebx
        CallAt(c, 0x0011EB50, 0x006002C5);  // 006002C0 call 0x0011EB50
        LoadSS(c, 0, R32(0x80DA38u));  // 006002C5 movss xmm0, dword ptr [0x0080DA38]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006002CD movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x7F7B70u));  // 006002D3 movss xmm0, dword ptr [0x007F7B70]
        c.ecx = R32(c.esp + 0x18u);  // 006002DB mov ecx, [esp+0x18]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006002DF movss [esp+0x1C], xmm0
        c.edx = R32(c.esp + 0x1Cu);  // 006002E5 mov edx, [esp+0x1C]
        LoadSS(c, 0, R32(0x7FF588u));  // 006002E9 movss xmm0, dword ptr [0x007FF588]
        W32(c.esp + 0x28u, c.edx);  // 006002F1 mov [esp+0x28], edx
        c.edx = c.esp + 0x24u;  // 006002F5 lea edx, [esp+0x24]
        Push(c, c.edx);  // 006002F9 push edx
        Push(c, c.eax);  // 006002FA push eax
        c.eax = c.esp + 0x14u;  // 006002FB lea eax, [esp+0x14]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006002FF movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.ecx);  // 00600305 mov [esp+0x2C], ecx
        c.ecx = R32(c.esp + 0x28u);  // 00600309 mov ecx, [esp+0x28]
        Push(c, c.eax);  // 0060030D push eax
        Push(c, 0x3u);  // 0060030E push 0x03
        W8(c.esp + 0x48u, uint8_t(0x7u));  // 00600310 mov byte ptr [esp+0x48], 0x07
        W32(c.esp + 0x3Cu, c.ecx);  // 00600315 mov [esp+0x3C], ecx
        CallAt(c, R32(0x9222ACu), 0x0060031F);  // 00600319 call [0x009222AC]
        c.esp = c.esp + 0x10u;  // 0060031F add esp, 0x10
        c.ecx = c.esp + 0x14u;  // 00600322 lea ecx, [esp+0x14]
        W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00600326 mov byte ptr [esp+0x38], bl
        CallAt(c, 0x0011D640, 0x0060032F);  // 0060032A call 0x0011D640
        c.ecx = c.esp + 0xCu;  // 0060032F lea ecx, [esp+0x0C]
        W32(c.esp + 0x38u, c.esi);  // 00600333 mov [esp+0x38], esi
        CallAt(c, 0x0011D640, 0x0060033C);  // 00600337 call 0x0011D640
        Push(c, 0x83AECCu);  // 0060033C push 0x83AECC
        c.ecx = c.esp + 0x10u;  // 00600341 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0060034A);  // 00600345 call 0x0011EB50
        c.ebx = 0x8u;  // 0060034A mov ebx, 0x08
        Push(c, 0x82DFEBu);  // 0060034F push 0x82DFEB
        c.ecx = c.esp + 0x18u;  // 00600354 lea ecx, [esp+0x18]
        W32(c.esp + 0x3Cu, c.ebx);  // 00600358 mov [esp+0x3C], ebx
        CallAt(c, 0x0011EB50, 0x00600361);  // 0060035C call 0x0011EB50
        LoadSS(c, 0, R32(0x80DA34u));  // 00600361 movss xmm0, dword ptr [0x0080DA34]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00600369 movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x80DA30u));  // 0060036F movss xmm0, dword ptr [0x0080DA30]
        c.ecx = R32(c.esp + 0x18u);  // 00600377 mov ecx, [esp+0x18]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0060037B movss [esp+0x1C], xmm0
        c.edx = R32(c.esp + 0x1Cu);  // 00600381 mov edx, [esp+0x1C]
        LoadSS(c, 0, R32(0x7FF588u));  // 00600385 movss xmm0, dword ptr [0x007FF588]
        W32(c.esp + 0x28u, c.edx);  // 0060038D mov [esp+0x28], edx
        c.edx = c.esp + 0x24u;  // 00600391 lea edx, [esp+0x24]
        Push(c, c.edx);  // 00600395 push edx
        Push(c, c.eax);  // 00600396 push eax
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00600397 movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.ecx);  // 0060039D mov [esp+0x2C], ecx
        c.ecx = R32(c.esp + 0x28u);  // 006003A1 mov ecx, [esp+0x28]
        c.eax = c.esp + 0x14u;  // 006003A5 lea eax, [esp+0x14]
        W8(c.esp + 0x40u, uint8_t(0x9u));  // 006003A9 mov byte ptr [esp+0x40], 0x09
        W32(c.esp + 0x34u, c.ecx);  // 006003AE mov [esp+0x34], ecx
        Push(c, c.eax);  // 006003B2 push eax
        Push(c, 0x4u);  // 006003B3 push 0x04
        CallAt(c, R32(0x9222ACu), 0x006003BB);  // 006003B5 call [0x009222AC]
        c.esp = c.esp + 0x10u;  // 006003BB add esp, 0x10
        c.ecx = c.esp + 0x14u;  // 006003BE lea ecx, [esp+0x14]
        W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 006003C2 mov byte ptr [esp+0x38], bl
        CallAt(c, 0x0011D640, 0x006003CB);  // 006003C6 call 0x0011D640
        c.ecx = c.esp + 0xCu;  // 006003CB lea ecx, [esp+0x0C]
        W32(c.esp + 0x38u, c.esi);  // 006003CF mov [esp+0x38], esi
        CallAt(c, 0x0011D640, 0x006003D8);  // 006003D3 call 0x0011D640
        Push(c, 0x83AECCu);  // 006003D8 push 0x83AECC
        c.ecx = c.esp + 0x10u;  // 006003DD lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x006003E6);  // 006003E1 call 0x0011EB50
        c.ebx = 0xAu;  // 006003E6 mov ebx, 0x0A
        Push(c, 0x82DFEBu);  // 006003EB push 0x82DFEB
        c.ecx = c.esp + 0x18u;  // 006003F0 lea ecx, [esp+0x18]
        W32(c.esp + 0x3Cu, c.ebx);  // 006003F4 mov [esp+0x3C], ebx
        CallAt(c, 0x0011EB50, 0x006003FD);  // 006003F8 call 0x0011EB50
        LoadSS(c, 0, R32(0x808C84u));  // 006003FD movss xmm0, dword ptr [0x00808C84]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00600405 movss [esp+0x18], xmm0
        LoadSS(c, 0, R32(0x808C80u));  // 0060040B movss xmm0, dword ptr [0x00808C80]
        c.ecx = R32(c.esp + 0x18u);  // 00600413 mov ecx, [esp+0x18]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00600417 movss [esp+0x1C], xmm0
        c.edx = R32(c.esp + 0x1Cu);  // 0060041D mov edx, [esp+0x1C]
        LoadSS(c, 0, R32(0x7FF588u));  // 00600421 movss xmm0, dword ptr [0x007FF588]
        W32(c.esp + 0x28u, c.edx);  // 00600429 mov [esp+0x28], edx
        c.edx = c.esp + 0x24u;  // 0060042D lea edx, [esp+0x24]
        Push(c, c.edx);  // 00600431 push edx
        Push(c, c.eax);  // 00600432 push eax
        c.eax = c.esp + 0x14u;  // 00600433 lea eax, [esp+0x14]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00600437 movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.ecx);  // 0060043D mov [esp+0x2C], ecx
        c.ecx = R32(c.esp + 0x28u);  // 00600441 mov ecx, [esp+0x28]
        Push(c, c.eax);  // 00600445 push eax
        Push(c, 0x5u);  // 00600446 push 0x05
        W8(c.esp + 0x48u, uint8_t(0xBu));  // 00600448 mov byte ptr [esp+0x48], 0x0B
        W32(c.esp + 0x3Cu, c.ecx);  // 0060044D mov [esp+0x3C], ecx
        CallAt(c, R32(0x9222ACu), 0x00600457);  // 00600451 call [0x009222AC]
        c.esp = c.esp + 0x10u;  // 00600457 add esp, 0x10
        c.ecx = c.esp + 0x14u;  // 0060045A lea ecx, [esp+0x14]
        W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0060045E mov byte ptr [esp+0x38], bl
        CallAt(c, 0x0011D640, 0x00600467);  // 00600462 call 0x0011D640
        c.ecx = c.esp + 0xCu;  // 00600467 lea ecx, [esp+0x0C]
        W32(c.esp + 0x38u, c.esi);  // 0060046B mov [esp+0x38], esi
        CallAt(c, 0x0011D640, 0x00600474);  // 0060046F call 0x0011D640
        Push(c, 0x83AE6Cu);  // 00600474 push 0x83AE6C
        c.ecx = c.esp + 0x10u;  // 00600479 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x00600482);  // 0060047D call 0x0011EB50
        c.ecx = c.esp + 0xCu;  // 00600482 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00600486 push ecx
        Push(c, 0x2u);  // 00600487 push 0x02
        W32(c.esp + 0x40u, 0xCu);  // 00600489 mov dword ptr [esp+0x40], 0x0C
        CallAt(c, R32(0x9222BCu), 0x00600497);  // 00600491 call [0x009222BC]
        c.esp = c.esp + 0x8u;  // 00600497 add esp, 0x08
        c.ecx = c.esp + 0xCu;  // 0060049A lea ecx, [esp+0x0C]
        W32(c.esp + 0x38u, c.esi);  // 0060049E mov [esp+0x38], esi
        CallAt(c, 0x0011D640, 0x006004A7);  // 006004A2 call 0x0011D640
        Push(c, 0x83AE6Cu);  // 006004A7 push 0x83AE6C
        c.ecx = c.esp + 0x10u;  // 006004AC lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x006004B5);  // 006004B0 call 0x0011EB50
        c.edx = c.esp + 0xCu;  // 006004B5 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 006004B9 push edx
        Push(c, 0x3u);  // 006004BA push 0x03
        W32(c.esp + 0x40u, 0xDu);  // 006004BC mov dword ptr [esp+0x40], 0x0D
        CallAt(c, R32(0x9222BCu), 0x006004CA);  // 006004C4 call [0x009222BC]
        c.esp = c.esp + 0x8u;  // 006004CA add esp, 0x08
        c.ecx = c.esp + 0xCu;  // 006004CD lea ecx, [esp+0x0C]
        W32(c.esp + 0x38u, c.esi);  // 006004D1 mov [esp+0x38], esi
        CallAt(c, 0x0011D640, 0x006004DA);  // 006004D5 call 0x0011D640
        Push(c, 0x83AE6Cu);  // 006004DA push 0x83AE6C
        c.ecx = c.esp + 0x10u;  // 006004DF lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x006004E8);  // 006004E3 call 0x0011EB50
        c.eax = c.esp + 0xCu;  // 006004E8 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 006004EC push eax
        Push(c, 0x4u);  // 006004ED push 0x04
        W32(c.esp + 0x40u, 0xEu);  // 006004EF mov dword ptr [esp+0x40], 0x0E
        CallAt(c, R32(0x9222BCu), 0x006004FD);  // 006004F7 call [0x009222BC]
        c.esp = c.esp + 0x8u;  // 006004FD add esp, 0x08
        c.ecx = c.esp + 0xCu;  // 00600500 lea ecx, [esp+0x0C]
        W32(c.esp + 0x38u, c.esi);  // 00600504 mov [esp+0x38], esi
        CallAt(c, 0x0011D640, 0x0060050D);  // 00600508 call 0x0011D640
        Push(c, 0x83AE6Cu);  // 0060050D push 0x83AE6C
        c.ecx = c.esp + 0x10u;  // 00600512 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0060051B);  // 00600516 call 0x0011EB50
        c.ecx = c.esp + 0xCu;  // 0060051B lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0060051F push ecx
        Push(c, 0x5u);  // 00600520 push 0x05
        W32(c.esp + 0x40u, 0xFu);  // 00600522 mov dword ptr [esp+0x40], 0x0F
        CallAt(c, R32(0x9222BCu), 0x00600530);  // 0060052A call [0x009222BC]
        c.esp = c.esp + 0x8u;  // 00600530 add esp, 0x08
        c.ecx = c.esp + 0xCu;  // 00600533 lea ecx, [esp+0x0C]
        W32(c.esp + 0x38u, c.esi);  // 00600537 mov [esp+0x38], esi
        CallAt(c, 0x0011D640, 0x00600540);  // 0060053B call 0x0011D640
        Push(c, 0x2u);  // 00600540 push 0x02
        CallAt(c, R32(0x9222D4u), 0x00600548);  // 00600542 call [0x009222D4]
        c.esp = c.esp + 0x4u;  // 00600548 add esp, 0x04
        c.ecx = R32(c.esp + 0x30u);  // 0060054B mov ecx, [esp+0x30]
        W32(c.fs_base, c.ecx);  // 0060054F mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 00600556 pop edi
        c.esi = Pop(c);  // 00600557 pop esi
        c.ebx = Pop(c);  // 00600558 pop ebx
        c.esp = c.esp + 0x30u;  // 00600559 add esp, 0x30
        return Ret(c);  // 0060055C ret
    }
    c.edx = c.esp + 0x14u;  // 0060055D lea edx, [esp+0x14]
    Push(c, 0x8353B8u);  // 00600561 push 0x8353B8
    Push(c, c.edx);  // 00600566 push edx
    CallAt(c, 0x0011A6B0, 0x0060056C);  // 00600567 call 0x0011A6B0
    Push(c, 0x80B9D8u);  // 0060056C push 0x80B9D8
    Push(c, c.eax);  // 00600571 push eax
    W32(c.esp + 0x48u, 0x10u);  // 00600572 mov dword ptr [esp+0x48], 0x10
    CallAt(c, 0x0011D7C0, 0x0060057F);  // 0060057A call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0060057F add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00600582 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00600586 mov bl, al
    W32(c.esp + 0x38u, c.esi);  // 00600588 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00600591);  // 0060058C call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00600593 jz 0x0060065B
        c.eax = R32(0x921EBCu);  // 00600599 mov eax, [0x00921EBC]
        Push(c, c.ecx);  // 0060059E push ecx
        c.ecx = c.esp;  // 0060059F mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006005A1 mov [esp+0x18], esp
        c.ebx = 0x1u;  // 006005A5 mov ebx, 0x01
        Push(c, 0x80BBA0u);  // 006005AA push 0x80BBA0
        W8(c.eax + 0x260u, uint8_t((c.ebx & 0xFF)));  // 006005AF mov byte ptr [eax+0x260], bl
        CallAt(c, 0x0011EB50, 0x006005BA);  // 006005B5 call 0x0011EB50
        CallAt(c, 0x005BD800, 0x006005BF);  // 006005BA call 0x005BD800
        c.ecx = c.esp;  // 006005BF mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006005C1 mov [esp+0x18], esp
        Push(c, 0x80B920u);  // 006005C5 push 0x80B920
        CallAt(c, 0x0011EB50, 0x006005CF);  // 006005CA call 0x0011EB50
        CallAt(c, 0x005BD800, 0x006005D4);  // 006005CF call 0x005BD800
        c.ecx = c.esp;  // 006005D4 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006005D6 mov [esp+0x18], esp
        Push(c, 0x80BD9Cu);  // 006005DA push 0x80BD9C
        CallAt(c, 0x0011EB50, 0x006005E4);  // 006005DF call 0x0011EB50
        CallAt(c, 0x005BD800, 0x006005E9);  // 006005E4 call 0x005BD800
        c.ecx = c.esp;  // 006005E9 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006005EB mov [esp+0x18], esp
        Push(c, 0x80C8F0u);  // 006005EF push 0x80C8F0
        CallAt(c, 0x0011EB50, 0x006005F9);  // 006005F4 call 0x0011EB50
        CallAt(c, 0x005BD800, 0x006005FE);  // 006005F9 call 0x005BD800
        c.ecx = R32(0x921EBCu);  // 006005FE mov ecx, [0x00921EBC]
        c.esp = c.esp + 0x4u;  // 00600604 add esp, 0x04
        W8(c.ecx + 0x868u, uint8_t((c.ebx & 0xFF)));  // 00600607 mov byte ptr [ecx+0x868], bl
        CallAt(c, R32(0x922324u), 0x00600613);  // 0060060D call [0x00922324]
        Push(c, 0x808E98u);  // 00600613 push 0x808E98
        c.ecx = c.esp + 0x10u;  // 00600618 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x00600621);  // 0060061C call 0x0011EB50
        c.edx = c.esp + 0xCu;  // 00600621 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 00600625 push edx
        W32(c.esp + 0x3Cu, 0x11u);  // 00600626 mov dword ptr [esp+0x3C], 0x11
        CallAt(c, R32(0x922308u), 0x00600634);  // 0060062E call [0x00922308]
        c.esp = c.esp + 0x4u;  // 00600634 add esp, 0x04
        c.ecx = c.esp + 0xCu;  // 00600637 lea ecx, [esp+0x0C]
        W32(c.esp + 0x38u, c.esi);  // 0060063B mov [esp+0x38], esi
        CallAt(c, 0x0011D640, 0x00600644);  // 0060063F call 0x0011D640
        CallAt(c, 0x005EB620, 0x00600649);  // 00600644 call 0x005EB620
        c.ecx = R32(c.esp + 0x30u);  // 00600649 mov ecx, [esp+0x30]
        W32(c.fs_base, c.ecx);  // 0060064D mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 00600654 pop edi
        c.esi = Pop(c);  // 00600655 pop esi
        c.ebx = Pop(c);  // 00600656 pop ebx
        c.esp = c.esp + 0x30u;  // 00600657 add esp, 0x30
        return Ret(c);  // 0060065A ret
    }
    Push(c, 0x80BD84u);  // 0060065B push 0x80BD84
    c.ecx = c.esp + 0x10u;  // 00600660 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00600669);  // 00600664 call 0x0011EB50
    c.edi = c.eax;  // 00600669 mov edi, eax
    c.eax = c.esp + 0x14u;  // 0060066B lea eax, [esp+0x14]
    Push(c, 0x8353B8u);  // 0060066F push 0x8353B8
    Push(c, c.eax);  // 00600674 push eax
    W32(c.esp + 0x40u, 0x12u);  // 00600675 mov dword ptr [esp+0x40], 0x12
    CallAt(c, 0x0011A6B0, 0x00600682);  // 0060067D call 0x0011A6B0
    Push(c, c.edi);  // 00600682 push edi
    Push(c, c.eax);  // 00600683 push eax
    W8(c.esp + 0x48u, uint8_t(0x13u));  // 00600684 mov byte ptr [esp+0x48], 0x13
    CallAt(c, 0x0011D820, 0x0060068E);  // 00600689 call 0x0011D820
    c.esp = c.esp + 0x10u;  // 0060068E add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00600691 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00600695 mov bl, al
    W8(c.esp + 0x38u, uint8_t(0x12u));  // 00600697 mov byte ptr [esp+0x38], 0x12
    CallAt(c, 0x0011D640, 0x006006A1);  // 0060069C call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 006006A1 lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.esi);  // 006006A5 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x006006AE);  // 006006A9 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006006B0 jz 0x00600821
        c.ecx = R32(0x921EBCu);  // 006006B6 mov ecx, [0x00921EBC]
        Push(c, c.ecx);  // 006006BC push ecx
        c.ebx = 0x1u;  // 006006BD mov ebx, 0x01
        W8(c.ecx + 0x260u, uint8_t((c.ebx & 0xFF)));  // 006006C2 mov byte ptr [ecx+0x260], bl
        c.ecx = c.esp;  // 006006C8 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006006CA mov [esp+0x18], esp
        Push(c, 0x80BBA0u);  // 006006CE push 0x80BBA0
        CallAt(c, 0x0011EB50, 0x006006D8);  // 006006D3 call 0x0011EB50
        CallAt(c, 0x005BD860, 0x006006DD);  // 006006D8 call 0x005BD860
        c.ecx = c.esp;  // 006006DD mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006006DF mov [esp+0x18], esp
        Push(c, 0x80B920u);  // 006006E3 push 0x80B920
        CallAt(c, 0x0011EB50, 0x006006ED);  // 006006E8 call 0x0011EB50
        CallAt(c, 0x005BD860, 0x006006F2);  // 006006ED call 0x005BD860
        c.ecx = c.esp;  // 006006F2 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006006F4 mov [esp+0x18], esp
        Push(c, 0x80BDA8u);  // 006006F8 push 0x80BDA8
        CallAt(c, 0x0011EB50, 0x00600702);  // 006006FD call 0x0011EB50
        CallAt(c, 0x005BD860, 0x00600707);  // 00600702 call 0x005BD860
        c.ecx = c.esp;  // 00600707 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600709 mov [esp+0x18], esp
        Push(c, 0x80BBACu);  // 0060070D push 0x80BBAC
        CallAt(c, 0x0011EB50, 0x00600717);  // 00600712 call 0x0011EB50
        CallAt(c, 0x005BD860, 0x0060071C);  // 00600717 call 0x005BD860
        c.ecx = c.esp;  // 0060071C mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 0060071E mov [esp+0x18], esp
        Push(c, 0x80BD9Cu);  // 00600722 push 0x80BD9C
        CallAt(c, 0x0011EB50, 0x0060072C);  // 00600727 call 0x0011EB50
        CallAt(c, 0x005BD860, 0x00600731);  // 0060072C call 0x005BD860
        c.ecx = c.esp;  // 00600731 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600733 mov [esp+0x18], esp
        Push(c, 0x80BCE0u);  // 00600737 push 0x80BCE0
        CallAt(c, 0x0011EB50, 0x00600741);  // 0060073C call 0x0011EB50
        CallAt(c, 0x005BD860, 0x00600746);  // 00600741 call 0x005BD860
        c.ecx = c.esp;  // 00600746 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600748 mov [esp+0x18], esp
        Push(c, 0x80BCD4u);  // 0060074C push 0x80BCD4
        CallAt(c, 0x0011EB50, 0x00600756);  // 00600751 call 0x0011EB50
        CallAt(c, 0x005BD860, 0x0060075B);  // 00600756 call 0x005BD860
        c.ecx = c.esp;  // 0060075B mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 0060075D mov [esp+0x18], esp
        Push(c, 0x80A3B0u);  // 00600761 push 0x80A3B0
        CallAt(c, 0x0011EB50, 0x0060076B);  // 00600766 call 0x0011EB50
        CallAt(c, 0x005BD860, 0x00600770);  // 0060076B call 0x005BD860
        c.ecx = c.esp;  // 00600770 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600772 mov [esp+0x18], esp
        Push(c, 0x808F48u);  // 00600776 push 0x808F48
        CallAt(c, 0x0011EB50, 0x00600780);  // 0060077B call 0x0011EB50
        CallAt(c, 0x005BD860, 0x00600785);  // 00600780 call 0x005BD860
        c.ecx = c.esp;  // 00600785 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600787 mov [esp+0x18], esp
        Push(c, 0x808FC4u);  // 0060078B push 0x808FC4
        CallAt(c, 0x0011EB50, 0x00600795);  // 00600790 call 0x0011EB50
        CallAt(c, 0x005BD800, 0x0060079A);  // 00600795 call 0x005BD800
        c.ecx = c.esp;  // 0060079A mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 0060079C mov [esp+0x18], esp
        Push(c, 0x8091F4u);  // 006007A0 push 0x8091F4
        CallAt(c, 0x0011EB50, 0x006007AA);  // 006007A5 call 0x0011EB50
        CallAt(c, 0x005BD800, 0x006007AF);  // 006007AA call 0x005BD800
        c.ecx = c.esp;  // 006007AF mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006007B1 mov [esp+0x18], esp
        Push(c, 0x808F34u);  // 006007B5 push 0x808F34
        CallAt(c, 0x0011EB50, 0x006007BF);  // 006007BA call 0x0011EB50
        CallAt(c, 0x005BD800, 0x006007C4);  // 006007BF call 0x005BD800
        c.edx = R32(0x921EBCu);  // 006007C4 mov edx, [0x00921EBC]
        c.esp = c.esp + 0x4u;  // 006007CA add esp, 0x04
        W8(c.edx + 0x868u, uint8_t((c.ebx & 0xFF)));  // 006007CD mov byte ptr [edx+0x868], bl
        CallAt(c, R32(0x922324u), 0x006007D9);  // 006007D3 call [0x00922324]
        Push(c, 0x80BB3Cu);  // 006007D9 push 0x80BB3C
        c.ecx = c.esp + 0x10u;  // 006007DE lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x006007E7);  // 006007E2 call 0x0011EB50
        c.eax = c.esp + 0xCu;  // 006007E7 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 006007EB push eax
        W32(c.esp + 0x3Cu, 0x14u);  // 006007EC mov dword ptr [esp+0x3C], 0x14
        CallAt(c, R32(0x922308u), 0x006007FA);  // 006007F4 call [0x00922308]
        c.esp = c.esp + 0x4u;  // 006007FA add esp, 0x04
        c.ecx = c.esp + 0xCu;  // 006007FD lea ecx, [esp+0x0C]
        W32(c.esp + 0x38u, c.esi);  // 00600801 mov [esp+0x38], esi
        CallAt(c, 0x0011D640, 0x0060080A);  // 00600805 call 0x0011D640
        CallAt(c, 0x005DE1C0, 0x0060080F);  // 0060080A call 0x005DE1C0
        c.ecx = R32(c.esp + 0x30u);  // 0060080F mov ecx, [esp+0x30]
        W32(c.fs_base, c.ecx);  // 00600813 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0060081A pop edi
        c.esi = Pop(c);  // 0060081B pop esi
        c.ebx = Pop(c);  // 0060081C pop ebx
        c.esp = c.esp + 0x30u;  // 0060081D add esp, 0x30
        return Ret(c);  // 00600820 ret
    }
    Push(c, 0x80AEF0u);  // 00600821 push 0x80AEF0
    c.ecx = c.esp + 0x10u;  // 00600826 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0060082F);  // 0060082A call 0x0011EB50
    c.edi = c.eax;  // 0060082F mov edi, eax
    c.ecx = c.esp + 0x14u;  // 00600831 lea ecx, [esp+0x14]
    Push(c, 0x8353B8u);  // 00600835 push 0x8353B8
    Push(c, c.ecx);  // 0060083A push ecx
    W32(c.esp + 0x40u, 0x15u);  // 0060083B mov dword ptr [esp+0x40], 0x15
    CallAt(c, 0x0011A6B0, 0x00600848);  // 00600843 call 0x0011A6B0
    Push(c, c.edi);  // 00600848 push edi
    Push(c, c.eax);  // 00600849 push eax
    W8(c.esp + 0x48u, uint8_t(0x16u));  // 0060084A mov byte ptr [esp+0x48], 0x16
    CallAt(c, 0x0011D820, 0x00600854);  // 0060084F call 0x0011D820
    c.esp = c.esp + 0x10u;  // 00600854 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00600857 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0060085B mov bl, al
    W8(c.esp + 0x38u, uint8_t(0x15u));  // 0060085D mov byte ptr [esp+0x38], 0x15
    CallAt(c, 0x0011D640, 0x00600867);  // 00600862 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00600867 lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.esi);  // 0060086B mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00600874);  // 0060086F call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00600876 jz 0x00600AD4
        c.edx = R32(0x921EBCu);  // 0060087C mov edx, [0x00921EBC]
        Push(c, c.ecx);  // 00600882 push ecx
        c.ecx = c.esp;  // 00600883 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600885 mov [esp+0x18], esp
        c.ebx = 0x1u;  // 00600889 mov ebx, 0x01
        Push(c, 0x80BBA0u);  // 0060088E push 0x80BBA0
        W8(c.edx + 0x260u, uint8_t((c.ebx & 0xFF)));  // 00600893 mov byte ptr [edx+0x260], bl
        CallAt(c, 0x0011EB50, 0x0060089E);  // 00600899 call 0x0011EB50
        CallAt(c, 0x005BD860, 0x006008A3);  // 0060089E call 0x005BD860
        c.ecx = c.esp;  // 006008A3 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006008A5 mov [esp+0x18], esp
        Push(c, 0x80B920u);  // 006008A9 push 0x80B920
        CallAt(c, 0x0011EB50, 0x006008B3);  // 006008AE call 0x0011EB50
        CallAt(c, 0x005BD860, 0x006008B8);  // 006008B3 call 0x005BD860
        c.ecx = c.esp;  // 006008B8 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006008BA mov [esp+0x18], esp
        Push(c, 0x80BDA8u);  // 006008BE push 0x80BDA8
        CallAt(c, 0x0011EB50, 0x006008C8);  // 006008C3 call 0x0011EB50
        CallAt(c, 0x005BD860, 0x006008CD);  // 006008C8 call 0x005BD860
        c.ecx = c.esp;  // 006008CD mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006008CF mov [esp+0x18], esp
        Push(c, 0x80BBACu);  // 006008D3 push 0x80BBAC
        CallAt(c, 0x0011EB50, 0x006008DD);  // 006008D8 call 0x0011EB50
        CallAt(c, 0x005BD860, 0x006008E2);  // 006008DD call 0x005BD860
        c.ecx = c.esp;  // 006008E2 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006008E4 mov [esp+0x18], esp
        Push(c, 0x80BD9Cu);  // 006008E8 push 0x80BD9C
        CallAt(c, 0x0011EB50, 0x006008F2);  // 006008ED call 0x0011EB50
        CallAt(c, 0x005BD860, 0x006008F7);  // 006008F2 call 0x005BD860
        c.ecx = c.esp;  // 006008F7 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006008F9 mov [esp+0x18], esp
        Push(c, 0x80BCE0u);  // 006008FD push 0x80BCE0
        CallAt(c, 0x0011EB50, 0x00600907);  // 00600902 call 0x0011EB50
        CallAt(c, 0x005BD860, 0x0060090C);  // 00600907 call 0x005BD860
        c.ecx = c.esp;  // 0060090C mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 0060090E mov [esp+0x18], esp
        Push(c, 0x80BCD4u);  // 00600912 push 0x80BCD4
        CallAt(c, 0x0011EB50, 0x0060091C);  // 00600917 call 0x0011EB50
        CallAt(c, 0x005BD860, 0x00600921);  // 0060091C call 0x005BD860
        c.ecx = c.esp;  // 00600921 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600923 mov [esp+0x18], esp
        Push(c, 0x80A3B0u);  // 00600927 push 0x80A3B0
        CallAt(c, 0x0011EB50, 0x00600931);  // 0060092C call 0x0011EB50
        CallAt(c, 0x005BD860, 0x00600936);  // 00600931 call 0x005BD860
        c.ecx = c.esp;  // 00600936 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600938 mov [esp+0x18], esp
        Push(c, 0x808F48u);  // 0060093C push 0x808F48
        CallAt(c, 0x0011EB50, 0x00600946);  // 00600941 call 0x0011EB50
        CallAt(c, 0x005BD860, 0x0060094B);  // 00600946 call 0x005BD860
        c.ecx = c.esp;  // 0060094B mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 0060094D mov [esp+0x18], esp
        Push(c, 0x808FC4u);  // 00600951 push 0x808FC4
        CallAt(c, 0x0011EB50, 0x0060095B);  // 00600956 call 0x0011EB50
        CallAt(c, 0x005BD800, 0x00600960);  // 0060095B call 0x005BD800
        c.ecx = c.esp;  // 00600960 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600962 mov [esp+0x18], esp
        Push(c, 0x8091F4u);  // 00600966 push 0x8091F4
        CallAt(c, 0x0011EB50, 0x00600970);  // 0060096B call 0x0011EB50
        CallAt(c, 0x005BD800, 0x00600975);  // 00600970 call 0x005BD800
        c.ecx = c.esp;  // 00600975 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600977 mov [esp+0x18], esp
        Push(c, 0x808F34u);  // 0060097B push 0x808F34
        CallAt(c, 0x0011EB50, 0x00600985);  // 00600980 call 0x0011EB50
        CallAt(c, 0x005BD800, 0x0060098A);  // 00600985 call 0x005BD800
        c.eax = R32(0x921EBCu);  // 0060098A mov eax, [0x00921EBC]
        c.esp = c.esp + 0x4u;  // 0060098F add esp, 0x04
        W8(c.eax + 0x868u, uint8_t((c.ebx & 0xFF)));  // 00600992 mov byte ptr [eax+0x868], bl
        CallAt(c, R32(0x922324u), 0x0060099E);  // 00600998 call [0x00922324]
        Push(c, 0x808E98u);  // 0060099E push 0x808E98
        c.ecx = c.esp + 0x10u;  // 006009A3 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x006009AC);  // 006009A7 call 0x0011EB50
        c.ecx = c.esp + 0xCu;  // 006009AC lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 006009B0 push ecx
        W32(c.esp + 0x3Cu, 0x17u);  // 006009B1 mov dword ptr [esp+0x3C], 0x17
        CallAt(c, R32(0x922308u), 0x006009BF);  // 006009B9 call [0x00922308]
        c.esp = c.esp + 0x4u;  // 006009BF add esp, 0x04
        c.ecx = c.esp + 0xCu;  // 006009C2 lea ecx, [esp+0x0C]
        W32(c.esp + 0x38u, c.esi);  // 006009C6 mov [esp+0x38], esi
        CallAt(c, 0x0011D640, 0x006009CF);  // 006009CA call 0x0011D640
        CallAt(c, 0x005D6780, 0x006009D4);  // 006009CF call 0x005D6780
        Push(c, 0x83AECCu);  // 006009D4 push 0x83AECC
        c.ecx = c.esp + 0x10u;  // 006009D9 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x006009E2);  // 006009DD call 0x0011EB50
        LoadSS(c, 0, R32(0x808C44u));  // 006009E2 movss xmm0, dword ptr [0x00808C44]
        c.esp = c.esp - 0xCu;  // 006009EA sub esp, 0x0C
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006009ED movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(0x7F767Cu));  // 006009F3 movss xmm0, dword ptr [0x007F767C]
        c.eax = R32(c.esp + 0x24u);  // 006009FB mov eax, [esp+0x24]
        c.edx = c.esp;  // 006009FF mov edx, esp
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00600A01 movss [esp+0x28], xmm0
        c.ecx = R32(c.esp + 0x28u);  // 00600A07 mov ecx, [esp+0x28]
        LoadSS(c, 0, R32(0x808C40u));  // 00600A0B movss xmm0, dword ptr [0x00808C40]
        W32(c.edx, c.eax);  // 00600A13 mov [edx], eax
        W32(c.edx + 0x4u, c.ecx);  // 00600A15 mov [edx+0x04], ecx
        Push(c, 0xA8FE3FD4u);  // 00600A18 push 0xA8FE3FD4
        c.ecx = c.esp + 0x1Cu;  // 00600A1D lea ecx, [esp+0x1C]
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00600A21 movss [esp+0x30], xmm0
        c.eax = R32(c.esp + 0x30u);  // 00600A27 mov eax, [esp+0x30]
        Push(c, c.ecx);  // 00600A2B push ecx
        Push(c, c.ebx);  // 00600A2C push ebx
        W32(c.esp + 0x50u, 0x18u);  // 00600A2D mov dword ptr [esp+0x50], 0x18
        W32(c.edx + 0x8u, c.eax);  // 00600A35 mov [edx+0x08], eax
        CallAt(c, 0x0011A730, 0x00600A3D);  // 00600A38 call 0x0011A730
        c.esp = c.esp + 0x18u;  // 00600A3D add esp, 0x18
        c.ecx = c.esp + 0xCu;  // 00600A40 lea ecx, [esp+0x0C]
        W32(c.esp + 0x38u, c.esi);  // 00600A44 mov [esp+0x38], esi
        CallAt(c, 0x0011D640, 0x00600A4D);  // 00600A48 call 0x0011D640
        Push(c, 0x83AE34u);  // 00600A4D push 0x83AE34
        c.ecx = c.esp + 0x10u;  // 00600A52 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x00600A5B);  // 00600A56 call 0x0011EB50
        LoadSS(c, 0, R32(0x808C50u));  // 00600A5B movss xmm0, dword ptr [0x00808C50]
        c.esp = c.esp - 0xCu;  // 00600A63 sub esp, 0x0C
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00600A66 movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(0x808C4Cu));  // 00600A6C movss xmm0, dword ptr [0x00808C4C]
        c.eax = R32(c.esp + 0x24u);  // 00600A74 mov eax, [esp+0x24]
        c.edx = c.esp;  // 00600A78 mov edx, esp
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00600A7A movss [esp+0x28], xmm0
        c.ecx = R32(c.esp + 0x28u);  // 00600A80 mov ecx, [esp+0x28]
        LoadSS(c, 0, R32(0x808C48u));  // 00600A84 movss xmm0, dword ptr [0x00808C48]
        W32(c.edx, c.eax);  // 00600A8C mov [edx], eax
        W32(c.edx + 0x4u, c.ecx);  // 00600A8E mov [edx+0x04], ecx
        Push(c, 0x47286E92u);  // 00600A91 push 0x47286E92
        c.ecx = c.esp + 0x1Cu;  // 00600A96 lea ecx, [esp+0x1C]
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00600A9A movss [esp+0x30], xmm0
        c.eax = R32(c.esp + 0x30u);  // 00600AA0 mov eax, [esp+0x30]
        Push(c, c.ecx);  // 00600AA4 push ecx
        Push(c, 0x2u);  // 00600AA5 push 0x02
        W32(c.esp + 0x50u, 0x19u);  // 00600AA7 mov dword ptr [esp+0x50], 0x19
        W32(c.edx + 0x8u, c.eax);  // 00600AAF mov [edx+0x08], eax
        CallAt(c, 0x0011A730, 0x00600AB7);  // 00600AB2 call 0x0011A730
        c.esp = c.esp + 0x18u;  // 00600AB7 add esp, 0x18
        c.ecx = c.esp + 0xCu;  // 00600ABA lea ecx, [esp+0x0C]
        W32(c.esp + 0x38u, c.esi);  // 00600ABE mov [esp+0x38], esi
        CallAt(c, 0x0011D640, 0x00600AC7);  // 00600AC2 call 0x0011D640
        Push(c, c.ebx);  // 00600AC7 push ebx
        CallAt(c, R32(0x9222D0u), 0x00600ACE);  // 00600AC8 call [0x009222D0]
        Push(c, c.ebx);  // 00600ACE push ebx
        goto loc_0060107B;  // 00600ACF jmp 0x0060107B
    }
    Push(c, 0x80B298u);  // 00600AD4 push 0x80B298
    c.ecx = c.esp + 0x10u;  // 00600AD9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00600AE2);  // 00600ADD call 0x0011EB50
    c.edi = c.eax;  // 00600AE2 mov edi, eax
    c.edx = c.esp + 0x14u;  // 00600AE4 lea edx, [esp+0x14]
    Push(c, 0x8353B8u);  // 00600AE8 push 0x8353B8
    Push(c, c.edx);  // 00600AED push edx
    W32(c.esp + 0x40u, 0x1Au);  // 00600AEE mov dword ptr [esp+0x40], 0x1A
    CallAt(c, 0x0011A6B0, 0x00600AFB);  // 00600AF6 call 0x0011A6B0
    Push(c, c.edi);  // 00600AFB push edi
    Push(c, c.eax);  // 00600AFC push eax
    W8(c.esp + 0x48u, uint8_t(0x1Bu));  // 00600AFD mov byte ptr [esp+0x48], 0x1B
    CallAt(c, 0x0011D820, 0x00600B07);  // 00600B02 call 0x0011D820
    c.esp = c.esp + 0x10u;  // 00600B07 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00600B0A lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00600B0E mov bl, al
    W8(c.esp + 0x38u, uint8_t(0x1Au));  // 00600B10 mov byte ptr [esp+0x38], 0x1A
    CallAt(c, 0x0011D640, 0x00600B1A);  // 00600B15 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00600B1A lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.esi);  // 00600B1E mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00600B27);  // 00600B22 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00600B29 jz 0x00600D61
        c.eax = R32(0x921EBCu);  // 00600B2F mov eax, [0x00921EBC]
        Push(c, c.ecx);  // 00600B34 push ecx
        c.ecx = c.esp;  // 00600B35 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600B37 mov [esp+0x18], esp
        c.ebx = 0x1u;  // 00600B3B mov ebx, 0x01
        Push(c, 0x80BBA0u);  // 00600B40 push 0x80BBA0
        W8(c.eax + 0x260u, uint8_t((c.ebx & 0xFF)));  // 00600B45 mov byte ptr [eax+0x260], bl
        CallAt(c, 0x0011EB50, 0x00600B50);  // 00600B4B call 0x0011EB50
        CallAt(c, 0x005BD860, 0x00600B55);  // 00600B50 call 0x005BD860
        c.ecx = c.esp;  // 00600B55 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600B57 mov [esp+0x18], esp
        Push(c, 0x80B920u);  // 00600B5B push 0x80B920
        CallAt(c, 0x0011EB50, 0x00600B65);  // 00600B60 call 0x0011EB50
        CallAt(c, 0x005BD860, 0x00600B6A);  // 00600B65 call 0x005BD860
        c.ecx = c.esp;  // 00600B6A mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600B6C mov [esp+0x18], esp
        Push(c, 0x80BDA8u);  // 00600B70 push 0x80BDA8
        CallAt(c, 0x0011EB50, 0x00600B7A);  // 00600B75 call 0x0011EB50
        CallAt(c, 0x005BD860, 0x00600B7F);  // 00600B7A call 0x005BD860
        c.ecx = c.esp;  // 00600B7F mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600B81 mov [esp+0x18], esp
        Push(c, 0x80BBACu);  // 00600B85 push 0x80BBAC
        CallAt(c, 0x0011EB50, 0x00600B8F);  // 00600B8A call 0x0011EB50
        CallAt(c, 0x005BD860, 0x00600B94);  // 00600B8F call 0x005BD860
        c.ecx = c.esp;  // 00600B94 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600B96 mov [esp+0x18], esp
        Push(c, 0x80BD9Cu);  // 00600B9A push 0x80BD9C
        CallAt(c, 0x0011EB50, 0x00600BA4);  // 00600B9F call 0x0011EB50
        CallAt(c, 0x005BD860, 0x00600BA9);  // 00600BA4 call 0x005BD860
        c.ecx = c.esp;  // 00600BA9 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600BAB mov [esp+0x18], esp
        Push(c, 0x80BCE0u);  // 00600BAF push 0x80BCE0
        CallAt(c, 0x0011EB50, 0x00600BB9);  // 00600BB4 call 0x0011EB50
        CallAt(c, 0x005BD860, 0x00600BBE);  // 00600BB9 call 0x005BD860
        c.ecx = c.esp;  // 00600BBE mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600BC0 mov [esp+0x18], esp
        Push(c, 0x80BCD4u);  // 00600BC4 push 0x80BCD4
        CallAt(c, 0x0011EB50, 0x00600BCE);  // 00600BC9 call 0x0011EB50
        CallAt(c, 0x005BD860, 0x00600BD3);  // 00600BCE call 0x005BD860
        c.ecx = c.esp;  // 00600BD3 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600BD5 mov [esp+0x18], esp
        Push(c, 0x80A3B0u);  // 00600BD9 push 0x80A3B0
        CallAt(c, 0x0011EB50, 0x00600BE3);  // 00600BDE call 0x0011EB50
        CallAt(c, 0x005BD860, 0x00600BE8);  // 00600BE3 call 0x005BD860
        c.ecx = c.esp;  // 00600BE8 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600BEA mov [esp+0x18], esp
        Push(c, 0x808F48u);  // 00600BEE push 0x808F48
        CallAt(c, 0x0011EB50, 0x00600BF8);  // 00600BF3 call 0x0011EB50
        CallAt(c, 0x005BD860, 0x00600BFD);  // 00600BF8 call 0x005BD860
        c.ecx = c.esp;  // 00600BFD mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600BFF mov [esp+0x18], esp
        Push(c, 0x808FC4u);  // 00600C03 push 0x808FC4
        CallAt(c, 0x0011EB50, 0x00600C0D);  // 00600C08 call 0x0011EB50
        CallAt(c, 0x005BD860, 0x00600C12);  // 00600C0D call 0x005BD860
        c.ecx = c.esp;  // 00600C12 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600C14 mov [esp+0x18], esp
        Push(c, 0x8091F4u);  // 00600C18 push 0x8091F4
        CallAt(c, 0x0011EB50, 0x00600C22);  // 00600C1D call 0x0011EB50
        CallAt(c, 0x005BD860, 0x00600C27);  // 00600C22 call 0x005BD860
        c.ecx = c.esp;  // 00600C27 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600C29 mov [esp+0x18], esp
        Push(c, 0x8091E8u);  // 00600C2D push 0x8091E8
        CallAt(c, 0x0011EB50, 0x00600C37);  // 00600C32 call 0x0011EB50
        CallAt(c, 0x005BD860, 0x00600C3C);  // 00600C37 call 0x005BD860
        c.ecx = c.esp;  // 00600C3C mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600C3E mov [esp+0x18], esp
        Push(c, 0x809218u);  // 00600C42 push 0x809218
        CallAt(c, 0x0011EB50, 0x00600C4C);  // 00600C47 call 0x0011EB50
        CallAt(c, 0x005BD800, 0x00600C51);  // 00600C4C call 0x005BD800
        c.ecx = c.esp;  // 00600C51 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600C53 mov [esp+0x18], esp
        Push(c, 0x8091DCu);  // 00600C57 push 0x8091DC
        CallAt(c, 0x0011EB50, 0x00600C61);  // 00600C5C call 0x0011EB50
        CallAt(c, 0x005BD800, 0x00600C66);  // 00600C61 call 0x005BD800
        c.ecx = c.esp;  // 00600C66 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600C68 mov [esp+0x18], esp
        Push(c, 0x8091D0u);  // 00600C6C push 0x8091D0
        CallAt(c, 0x0011EB50, 0x00600C76);  // 00600C71 call 0x0011EB50
        CallAt(c, 0x005BD800, 0x00600C7B);  // 00600C76 call 0x005BD800
        c.ecx = c.esp;  // 00600C7B mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00600C7D mov [esp+0x18], esp
        Push(c, 0x8092B0u);  // 00600C81 push 0x8092B0
        CallAt(c, 0x0011EB50, 0x00600C8B);  // 00600C86 call 0x0011EB50
        CallAt(c, 0x005BD800, 0x00600C90);  // 00600C8B call 0x005BD800
        c.ecx = R32(0x921EBCu);  // 00600C90 mov ecx, [0x00921EBC]
        c.esp = c.esp + 0x4u;  // 00600C96 add esp, 0x04
        W8(c.ecx + 0x868u, uint8_t((c.ebx & 0xFF)));  // 00600C99 mov byte ptr [ecx+0x868], bl
        Push(c, 0x808E98u);  // 00600C9F push 0x808E98
        c.ecx = c.esp + 0x10u;  // 00600CA4 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x00600CAD);  // 00600CA8 call 0x0011EB50
        c.edx = c.esp + 0xCu;  // 00600CAD lea edx, [esp+0x0C]
        Push(c, c.edx);  // 00600CB1 push edx
        W32(c.esp + 0x3Cu, 0x1Cu);  // 00600CB2 mov dword ptr [esp+0x3C], 0x1C
        CallAt(c, R32(0x922308u), 0x00600CC0);  // 00600CBA call [0x00922308]
        c.esp = c.esp + 0x4u;  // 00600CC0 add esp, 0x04
        c.ecx = c.esp + 0xCu;  // 00600CC3 lea ecx, [esp+0x0C]
        W32(c.esp + 0x38u, c.esi);  // 00600CC7 mov [esp+0x38], esi
        CallAt(c, 0x0011D640, 0x00600CD0);  // 00600CCB call 0x0011D640
        CallAt(c, R32(0x922324u), 0x00600CD6);  // 00600CD0 call [0x00922324]
        CallAt(c, 0x005DE520, 0x00600CDB);  // 00600CD6 call 0x005DE520
        Push(c, 0x83AECCu);  // 00600CDB push 0x83AECC
        c.ecx = c.esp + 0x10u;  // 00600CE0 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x00600CE9);  // 00600CE4 call 0x0011EB50
        LoadSS(c, 0, R32(0x80B2B4u));  // 00600CE9 movss xmm0, dword ptr [0x0080B2B4]
        c.esp = c.esp - 0xCu;  // 00600CF1 sub esp, 0x0C
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00600CF4 movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(0x80B2B0u));  // 00600CFA movss xmm0, dword ptr [0x0080B2B0]
        c.ecx = R32(c.esp + 0x24u);  // 00600D02 mov ecx, [esp+0x24]
        c.eax = c.esp;  // 00600D06 mov eax, esp
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00600D08 movss [esp+0x28], xmm0
        c.edx = R32(c.esp + 0x28u);  // 00600D0E mov edx, [esp+0x28]
        LoadSS(c, 0, R32(0x7E5BF4u));  // 00600D12 movss xmm0, dword ptr [0x007E5BF4]
        W32(c.eax, c.ecx);  // 00600D1A mov [eax], ecx
        W32(c.eax + 0x4u, c.edx);  // 00600D1C mov [eax+0x04], edx
        Push(c, 0xD37FC987u);  // 00600D1F push 0xD37FC987
        c.edx = c.esp + 0x1Cu;  // 00600D24 lea edx, [esp+0x1C]
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00600D28 movss [esp+0x30], xmm0
        c.ecx = R32(c.esp + 0x30u);  // 00600D2E mov ecx, [esp+0x30]
        Push(c, c.edx);  // 00600D32 push edx
        Push(c, c.ebx);  // 00600D33 push ebx
        W32(c.esp + 0x50u, 0x1Du);  // 00600D34 mov dword ptr [esp+0x50], 0x1D
        W32(c.eax + 0x8u, c.ecx);  // 00600D3C mov [eax+0x08], ecx
        CallAt(c, 0x0011A730, 0x00600D44);  // 00600D3F call 0x0011A730
        c.esp = c.esp + 0x18u;  // 00600D44 add esp, 0x18
        c.ecx = c.esp + 0xCu;  // 00600D47 lea ecx, [esp+0x0C]
        W32(c.esp + 0x38u, c.esi);  // 00600D4B mov [esp+0x38], esi
        CallAt(c, 0x0011D640, 0x00600D54);  // 00600D4F call 0x0011D640
        Push(c, c.ebx);  // 00600D54 push ebx
        CallAt(c, R32(0x9222D0u), 0x00600D5B);  // 00600D55 call [0x009222D0]
        Push(c, c.ebx);  // 00600D5B push ebx
        goto loc_0060107B;  // 00600D5C jmp 0x0060107B
    }
    Push(c, 0x80C768u);  // 00600D61 push 0x80C768
    c.ecx = c.esp + 0x10u;  // 00600D66 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00600D6F);  // 00600D6A call 0x0011EB50
    c.edi = c.eax;  // 00600D6F mov edi, eax
    c.eax = c.esp + 0x14u;  // 00600D71 lea eax, [esp+0x14]
    Push(c, 0x8353B8u);  // 00600D75 push 0x8353B8
    Push(c, c.eax);  // 00600D7A push eax
    W32(c.esp + 0x40u, 0x1Eu);  // 00600D7B mov dword ptr [esp+0x40], 0x1E
    CallAt(c, 0x0011A6B0, 0x00600D88);  // 00600D83 call 0x0011A6B0
    Push(c, c.edi);  // 00600D88 push edi
    Push(c, c.eax);  // 00600D89 push eax
    W8(c.esp + 0x48u, uint8_t(0x1Fu));  // 00600D8A mov byte ptr [esp+0x48], 0x1F
    CallAt(c, 0x0011D820, 0x00600D94);  // 00600D8F call 0x0011D820
    c.esp = c.esp + 0x10u;  // 00600D94 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00600D97 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00600D9B mov bl, al
    W8(c.esp + 0x38u, uint8_t(0x1Eu));  // 00600D9D mov byte ptr [esp+0x38], 0x1E
    CallAt(c, 0x0011D640, 0x00600DA7);  // 00600DA2 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00600DA7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.esi);  // 00600DAB mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00600DB4);  // 00600DAF call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00601084;  // 00600DB6 jz 0x00601084
    c.ecx = R32(0x921EBCu);  // 00600DBC mov ecx, [0x00921EBC]
    Push(c, c.ecx);  // 00600DC2 push ecx
    c.ebx = 0x1u;  // 00600DC3 mov ebx, 0x01
    W8(c.ecx + 0x260u, uint8_t((c.ebx & 0xFF)));  // 00600DC8 mov byte ptr [ecx+0x260], bl
    c.ecx = c.esp;  // 00600DCE mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00600DD0 mov [esp+0x18], esp
    Push(c, 0x80BBA0u);  // 00600DD4 push 0x80BBA0
    CallAt(c, 0x0011EB50, 0x00600DDE);  // 00600DD9 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x00600DE3);  // 00600DDE call 0x005BD860
    c.ecx = c.esp;  // 00600DE3 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00600DE5 mov [esp+0x18], esp
    Push(c, 0x80B920u);  // 00600DE9 push 0x80B920
    CallAt(c, 0x0011EB50, 0x00600DF3);  // 00600DEE call 0x0011EB50
    CallAt(c, 0x005BD860, 0x00600DF8);  // 00600DF3 call 0x005BD860
    c.ecx = c.esp;  // 00600DF8 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00600DFA mov [esp+0x18], esp
    Push(c, 0x80BDA8u);  // 00600DFE push 0x80BDA8
    CallAt(c, 0x0011EB50, 0x00600E08);  // 00600E03 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x00600E0D);  // 00600E08 call 0x005BD860
    c.ecx = c.esp;  // 00600E0D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00600E0F mov [esp+0x18], esp
    Push(c, 0x80BBACu);  // 00600E13 push 0x80BBAC
    CallAt(c, 0x0011EB50, 0x00600E1D);  // 00600E18 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x00600E22);  // 00600E1D call 0x005BD860
    c.ecx = c.esp;  // 00600E22 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00600E24 mov [esp+0x18], esp
    Push(c, 0x80BD9Cu);  // 00600E28 push 0x80BD9C
    CallAt(c, 0x0011EB50, 0x00600E32);  // 00600E2D call 0x0011EB50
    CallAt(c, 0x005BD860, 0x00600E37);  // 00600E32 call 0x005BD860
    c.ecx = c.esp;  // 00600E37 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00600E39 mov [esp+0x18], esp
    Push(c, 0x80BCE0u);  // 00600E3D push 0x80BCE0
    CallAt(c, 0x0011EB50, 0x00600E47);  // 00600E42 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x00600E4C);  // 00600E47 call 0x005BD860
    c.ecx = c.esp;  // 00600E4C mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00600E4E mov [esp+0x18], esp
    Push(c, 0x80BCD4u);  // 00600E52 push 0x80BCD4
    CallAt(c, 0x0011EB50, 0x00600E5C);  // 00600E57 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x00600E61);  // 00600E5C call 0x005BD860
    c.ecx = c.esp;  // 00600E61 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00600E63 mov [esp+0x18], esp
    Push(c, 0x80A3B0u);  // 00600E67 push 0x80A3B0
    CallAt(c, 0x0011EB50, 0x00600E71);  // 00600E6C call 0x0011EB50
    CallAt(c, 0x005BD860, 0x00600E76);  // 00600E71 call 0x005BD860
    c.ecx = c.esp;  // 00600E76 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00600E78 mov [esp+0x18], esp
    Push(c, 0x808F48u);  // 00600E7C push 0x808F48
    CallAt(c, 0x0011EB50, 0x00600E86);  // 00600E81 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x00600E8B);  // 00600E86 call 0x005BD860
    c.ecx = c.esp;  // 00600E8B mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00600E8D mov [esp+0x18], esp
    Push(c, 0x808F34u);  // 00600E91 push 0x808F34
    CallAt(c, 0x0011EB50, 0x00600E9B);  // 00600E96 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x00600EA0);  // 00600E9B call 0x005BD860
    c.ecx = c.esp;  // 00600EA0 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00600EA2 mov [esp+0x18], esp
    Push(c, 0x808FC4u);  // 00600EA6 push 0x808FC4
    CallAt(c, 0x0011EB50, 0x00600EB0);  // 00600EAB call 0x0011EB50
    CallAt(c, 0x005BD860, 0x00600EB5);  // 00600EB0 call 0x005BD860
    c.ecx = c.esp;  // 00600EB5 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00600EB7 mov [esp+0x18], esp
    Push(c, 0x8091F4u);  // 00600EBB push 0x8091F4
    CallAt(c, 0x0011EB50, 0x00600EC5);  // 00600EC0 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x00600ECA);  // 00600EC5 call 0x005BD860
    c.ecx = c.esp;  // 00600ECA mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00600ECC mov [esp+0x18], esp
    Push(c, 0x8091E8u);  // 00600ED0 push 0x8091E8
    CallAt(c, 0x0011EB50, 0x00600EDA);  // 00600ED5 call 0x0011EB50
    CallAt(c, 0x005BD860, 0x00600EDF);  // 00600EDA call 0x005BD860
    c.ecx = c.esp;  // 00600EDF mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00600EE1 mov [esp+0x18], esp
    Push(c, 0x809218u);  // 00600EE5 push 0x809218
    CallAt(c, 0x0011EB50, 0x00600EEF);  // 00600EEA call 0x0011EB50
    CallAt(c, 0x005BD860, 0x00600EF4);  // 00600EEF call 0x005BD860
    c.ecx = c.esp;  // 00600EF4 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00600EF6 mov [esp+0x18], esp
    Push(c, 0x8091D0u);  // 00600EFA push 0x8091D0
    CallAt(c, 0x0011EB50, 0x00600F04);  // 00600EFF call 0x0011EB50
    CallAt(c, 0x005BD800, 0x00600F09);  // 00600F04 call 0x005BD800
    c.ecx = c.esp;  // 00600F09 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00600F0B mov [esp+0x18], esp
    Push(c, 0x8092B0u);  // 00600F0F push 0x8092B0
    CallAt(c, 0x0011EB50, 0x00600F19);  // 00600F14 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x00600F1E);  // 00600F19 call 0x005BD800
    c.ecx = c.esp;  // 00600F1E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00600F20 mov [esp+0x18], esp
    Push(c, 0x808AB0u);  // 00600F24 push 0x808AB0
    CallAt(c, 0x0011EB50, 0x00600F2E);  // 00600F29 call 0x0011EB50
    CallAt(c, 0x005BD800, 0x00600F33);  // 00600F2E call 0x005BD800
    c.edx = R32(0x921EBCu);  // 00600F33 mov edx, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 00600F39 add esp, 0x04
    Push(c, 0x8092C8u);  // 00600F3C push 0x8092C8
    c.ecx = c.esp + 0x10u;  // 00600F41 lea ecx, [esp+0x10]
    W8(c.edx + 0x868u, uint8_t((c.ebx & 0xFF)));  // 00600F45 mov byte ptr [edx+0x868], bl
    CallAt(c, 0x0011EB50, 0x00600F50);  // 00600F4B call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 00600F50 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00600F54 push eax
    W32(c.esp + 0x3Cu, 0x20u);  // 00600F55 mov dword ptr [esp+0x3C], 0x20
    CallAt(c, R32(0x922308u), 0x00600F63);  // 00600F5D call [0x00922308]
    c.esp = c.esp + 0x4u;  // 00600F63 add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 00600F66 lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.esi);  // 00600F6A mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00600F73);  // 00600F6E call 0x0011D640
    CallAt(c, R32(0x922324u), 0x00600F79);  // 00600F73 call [0x00922324]
    CallAt(c, 0x005E43C0, 0x00600F7E);  // 00600F79 call 0x005E43C0
    Push(c, 0x83AECCu);  // 00600F7E push 0x83AECC
    c.ecx = c.esp + 0x10u;  // 00600F83 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00600F8C);  // 00600F87 call 0x0011EB50
    LoadSS(c, 0, R32(0x808C2Cu));  // 00600F8C movss xmm0, dword ptr [0x00808C2C]
    c.esp = c.esp - 0xCu;  // 00600F94 sub esp, 0x0C
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00600F97 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x808C28u));  // 00600F9D movss xmm0, dword ptr [0x00808C28]
    c.edx = R32(c.esp + 0x24u);  // 00600FA5 mov edx, [esp+0x24]
    c.ecx = c.esp;  // 00600FA9 mov ecx, esp
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00600FAB movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 00600FB1 mov eax, [esp+0x28]
    LoadSS(c, 0, R32(0x808C24u));  // 00600FB5 movss xmm0, dword ptr [0x00808C24]
    W32(c.ecx, c.edx);  // 00600FBD mov [ecx], edx
    W32(c.ecx + 0x4u, c.eax);  // 00600FBF mov [ecx+0x04], eax
    Push(c, 0xD37FC987u);  // 00600FC2 push 0xD37FC987
    c.eax = c.esp + 0x1Cu;  // 00600FC7 lea eax, [esp+0x1C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00600FCB movss [esp+0x30], xmm0
    c.edx = R32(c.esp + 0x30u);  // 00600FD1 mov edx, [esp+0x30]
    Push(c, c.eax);  // 00600FD5 push eax
    Push(c, c.ebx);  // 00600FD6 push ebx
    W32(c.esp + 0x50u, 0x21u);  // 00600FD7 mov dword ptr [esp+0x50], 0x21
    W32(c.ecx + 0x8u, c.edx);  // 00600FDF mov [ecx+0x08], edx
    CallAt(c, 0x0011A730, 0x00600FE7);  // 00600FE2 call 0x0011A730
    c.esp = c.esp + 0x18u;  // 00600FE7 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 00600FEA lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, c.esi);  // 00600FEE mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00600FF7);  // 00600FF2 call 0x0011D640
    Push(c, 0x83AECCu);  // 00600FF7 push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 00600FFC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00601005);  // 00601000 call 0x0011EB50
    LoadSS(c, 0, R32(0x808C2Cu));  // 00601005 movss xmm0, dword ptr [0x00808C2C]
    c.esp = c.esp - 0xCu;  // 0060100D sub esp, 0x0C
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00601010 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x808C28u));  // 00601016 movss xmm0, dword ptr [0x00808C28]
    c.edx = R32(c.esp + 0x24u);  // 0060101E mov edx, [esp+0x24]
    c.ecx = c.esp;  // 00601022 mov ecx, esp
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00601024 movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 0060102A mov eax, [esp+0x28]
    LoadSS(c, 0, R32(0x808C24u));  // 0060102E movss xmm0, dword ptr [0x00808C24]
    W32(c.ecx, c.edx);  // 00601036 mov [ecx], edx
    W32(c.ecx + 0x4u, c.eax);  // 00601038 mov [ecx+0x04], eax
    Push(c, 0x7DA8DF2Cu);  // 0060103B push 0x7DA8DF2C
    c.eax = c.esp + 0x20u;  // 00601040 lea eax, [esp+0x20]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00601044 movss [esp+0x30], xmm0
    c.edx = R32(c.esp + 0x30u);  // 0060104A mov edx, [esp+0x30]
    Push(c, c.eax);  // 0060104E push eax
    Push(c, 0x2u);  // 0060104F push 0x02
    W32(c.esp + 0x50u, 0x22u);  // 00601051 mov dword ptr [esp+0x50], 0x22
    W32(c.ecx + 0x8u, c.edx);  // 00601059 mov [ecx+0x08], edx
    CallAt(c, 0x0011A730, 0x00601061);  // 0060105C call 0x0011A730
    c.esp = c.esp + 0x18u;  // 00601061 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00601064 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.esi);  // 00601068 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x00601071);  // 0060106C call 0x0011D640
    Push(c, 0x2u);  // 00601071 push 0x02
    CallAt(c, R32(0x9222D0u), 0x00601079);  // 00601073 call [0x009222D0]
    Push(c, 0x2u);  // 00601079 push 0x02
loc_0060107B:
    CallAt(c, R32(0x9222D4u), 0x00601081);  // 0060107B call [0x009222D4]
    c.esp = c.esp + 0x8u;  // 00601081 add esp, 0x08
loc_00601084:
    c.ecx = R32(c.esp + 0x30u);  // 00601084 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 00601088 pop edi
    c.esi = Pop(c);  // 00601089 pop esi
    W32(c.fs_base, c.ecx);  // 0060108A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00601091 pop ebx
    c.esp = c.esp + 0x30u;  // 00601092 add esp, 0x30
    return Ret(c);  // 00601095 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005FC080) { decomp::BroLvl_gela_Start_DukwPropBoat_Etc(ctx); }
DECOMP_FUNC(005FCCE0) { decomp::BroLvl_gela_Start_DukwPropBoat_Etc_5FCCE0(ctx); }
DECOMP_FUNC(005FE850) { decomp::BroLvl_gela_SetupEvent1Dukws(ctx); }
DECOMP_FUNC(005FFF70) { decomp::BroLvl_gela_SetupCheckpoints(ctx); }
