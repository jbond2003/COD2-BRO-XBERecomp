// script / PIANLUPO mission section, agent 1 round 67: pianlupo functions whose code is the same, instruction for
// instruction, as a mission script function already decompiled (only the addresses differ: the section's own
// callees, globals, keys and return addresses), generated from that function's body with every address moved
// to the copy's own and checked against the copy's listing line by line.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_pianlupo_RunWithOneEntryArray (0062FA90): a one-entry array made (DynArray_Resize) holding the argument, copied (PtrVector_Assign_PROLOGUE_45C270) and passed to Array_SetFlag1, then freed; in an SEH frame (the same code as BroLvl_oran_RunWithOneEntryArray, 0x00473870, of ORAN)
void BroLvl_pianlupo_RunWithOneEntryArray(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0062FA90 push 0xFFFFFFFF
    Push(c, 0x355D81u);  // 0062FA92 push 0x355D81
    c.eax = R32(c.fs_base);  // 0062FA97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062FA9D push eax
    W32(c.fs_base, c.esp);  // 0062FA9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0062FAA5 sub esp, 0x0C
    Push(c, c.esi);  // 0062FAA8 push esi
    c.esi = 0u;  // 0062FAA9 xor esi, esi
    Push(c, c.edi);  // 0062FAAB push edi
    W32(c.esp + 0x8u, c.esi);  // 0062FAAC mov [esp+0x08], esi
    W32(c.esp + 0xCu, c.esi);  // 0062FAB0 mov [esp+0x0C], esi
    W32(c.esp + 0x10u, c.esi);  // 0062FAB4 mov [esp+0x10], esi
    Push(c, 0x4u);  // 0062FAB8 push 0x04
    Push(c, 0x1u);  // 0062FABA push 0x01
    c.ecx = c.esp + 0x10u;  // 0062FABC lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 0062FAC0 mov [esp+0x24], esi
    CallAt(c, 0x00015A90, 0x0062FAC9);  // 0062FAC4 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 0062FAC9 mov eax, [esp+0x24]
    c.edi = R32(c.esp + 0x8u);  // 0062FACD mov edi, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 0062FAD1 sub esp, 0x0C
    c.ecx = c.esp;  // 0062FAD4 mov ecx, esp
    W32(c.edi, c.eax);  // 0062FAD6 mov [edi], eax
    c.edx = c.esp + 0x14u;  // 0062FAD8 lea edx, [esp+0x14]
    W32(c.esp + 0x30u, c.esp);  // 0062FADC mov [esp+0x30], esp
    Push(c, c.edx);  // 0062FAE0 push edx
    W32(c.ecx, c.esi);  // 0062FAE1 mov [ecx], esi
    W32(c.ecx + 0x4u, c.esi);  // 0062FAE3 mov [ecx+0x04], esi
    W32(c.ecx + 0x8u, c.esi);  // 0062FAE6 mov [ecx+0x08], esi
    CallAt(c, 0x0045C270, 0x0062FAEE);  // 0062FAE9 call 0x0045C270
    CallAt(c, 0x00135590, 0x0062FAF3);  // 0062FAEE call 0x00135590
    Push(c, c.edi);  // 0062FAF3 push edi
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0062FAF4 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x0062FB01);  // 0062FAFC call 0x002F5E10
    c.ecx = R32(c.esp + 0x24u);  // 0062FB01 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 0062FB05 add esp, 0x10
    c.edi = Pop(c);  // 0062FB08 pop edi
    W32(c.fs_base, c.ecx);  // 0062FB09 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0062FB10 pop esi
    c.esp = c.esp + 0x18u;  // 0062FB11 add esp, 0x18
    return Ret(c);  // 0062FB14 ret
}

// BroLvl_pianlupo_RunWithOneEntryArray_62FB20 (0062FB20): a one-entry array made (DynArray_Resize) holding the argument, copied (PtrVector_Assign_PROLOGUE_45C270) and passed to Array_SetFlag1, then freed; in an SEH frame (the same code as BroLvl_oran_RunWithOneEntryArray, 0x00473870, of ORAN)
void BroLvl_pianlupo_RunWithOneEntryArray_62FB20(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0062FB20 push 0xFFFFFFFF
    Push(c, 0x355D93u);  // 0062FB22 push 0x355D93
    c.eax = R32(c.fs_base);  // 0062FB27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062FB2D push eax
    W32(c.fs_base, c.esp);  // 0062FB2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0062FB35 sub esp, 0x0C
    Push(c, c.esi);  // 0062FB38 push esi
    c.esi = 0u;  // 0062FB39 xor esi, esi
    Push(c, c.edi);  // 0062FB3B push edi
    W32(c.esp + 0x8u, c.esi);  // 0062FB3C mov [esp+0x08], esi
    W32(c.esp + 0xCu, c.esi);  // 0062FB40 mov [esp+0x0C], esi
    W32(c.esp + 0x10u, c.esi);  // 0062FB44 mov [esp+0x10], esi
    Push(c, 0x4u);  // 0062FB48 push 0x04
    Push(c, 0x1u);  // 0062FB4A push 0x01
    c.ecx = c.esp + 0x10u;  // 0062FB4C lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 0062FB50 mov [esp+0x24], esi
    CallAt(c, 0x00015A90, 0x0062FB59);  // 0062FB54 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 0062FB59 mov eax, [esp+0x24]
    c.edi = R32(c.esp + 0x8u);  // 0062FB5D mov edi, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 0062FB61 sub esp, 0x0C
    c.ecx = c.esp;  // 0062FB64 mov ecx, esp
    W32(c.edi, c.eax);  // 0062FB66 mov [edi], eax
    c.edx = c.esp + 0x14u;  // 0062FB68 lea edx, [esp+0x14]
    W32(c.esp + 0x30u, c.esp);  // 0062FB6C mov [esp+0x30], esp
    Push(c, c.edx);  // 0062FB70 push edx
    W32(c.ecx, c.esi);  // 0062FB71 mov [ecx], esi
    W32(c.ecx + 0x4u, c.esi);  // 0062FB73 mov [ecx+0x04], esi
    W32(c.ecx + 0x8u, c.esi);  // 0062FB76 mov [ecx+0x08], esi
    CallAt(c, 0x0045C270, 0x0062FB7E);  // 0062FB79 call 0x0045C270
    CallAt(c, 0x001354F0, 0x0062FB83);  // 0062FB7E call 0x001354F0
    Push(c, c.edi);  // 0062FB83 push edi
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0062FB84 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x0062FB91);  // 0062FB8C call 0x002F5E10
    c.ecx = R32(c.esp + 0x24u);  // 0062FB91 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 0062FB95 add esp, 0x10
    c.edi = Pop(c);  // 0062FB98 pop edi
    W32(c.fs_base, c.ecx);  // 0062FB99 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0062FBA0 pop esi
    c.esp = c.esp + 0x18u;  // 0062FBA1 add esp, 0x18
    return Ret(c);  // 0062FBA4 ret
}

// BroLvl_pianlupo_Ev6RegularMortarsThread (00632C80): calls Scr_GetEntArray ("ev6_regular_mortars"), Scr_StartThread_ent_arrent_hash_hash_PROLOGUE, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_Ev6RegularMortarsThread, 0x00632BA0, of PIANLUPO) (the same code as BroLvl_pianlupo_Ev6RegularMortarsThread, 0x00632C80, of PIANLUPO) (the same code as BroLvl_pianlupo_Ev6RegularMortarsThread, 0x00632C80, of PIANLUPO)
void BroLvl_pianlupo_Ev6RegularMortarsThread(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00632C80 push 0xFFFFFFFF
    Push(c, 0x3561E5u);  // 00632C82 push 0x3561E5
    c.eax = R32(c.fs_base);  // 00632C87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00632C8D push eax
    W32(c.fs_base, c.esp);  // 00632C8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00632C95 sub esp, 0x18
    Push(c, c.ebx);  // 00632C98 push ebx
    c.ebx = 0u;  // 00632C99 xor ebx, ebx
    W32(c.esp + 0x10u, c.ebx);  // 00632C9B mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00632C9F mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00632CA3 mov [esp+0x18], ebx
    Push(c, 0x8114BCu);  // 00632CA7 push 0x8114BC
    c.ecx = c.esp + 0x8u;  // 00632CAC lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, c.ebx);  // 00632CB0 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x00632CB9);  // 00632CB4 call 0x0011EB50
    Push(c, c.ebx);  // 00632CB9 push ebx
    c.ecx = c.esp + 0x14u;  // 00632CBA lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00632CBE push ecx
    c.eax = 0xD786B4Cu;  // 00632CBF mov eax, 0xD786B4C
    Push(c, c.eax);  // 00632CC4 push eax
    c.edx = c.esp + 0x10u;  // 00632CC5 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00632CC9 push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00632CCA mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x00632CD4);  // 00632CCF call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00632CD4 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00632CD7 lea ecx, [esp+0x04]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00632CDB mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x00632CE4);  // 00632CDF call 0x0011D640
    c.eax = R32(0x921F04u);  // 00632CE4 mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 00632CEB jz 0x00632CF2
        c.ecx = c.eax + 0x4u;  // 00632CED lea ecx, [eax+0x04]
        goto loc_00632CF4;  // 00632CF0 jmp 0x00632CF4
    }
    c.ecx = 0u;  // 00632CF2 xor ecx, ecx
loc_00632CF4:
    c.eax = c.esp + 0x4u;  // 00632CF4 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00632CF8 push eax
    c.edx = c.esp + 0xCu;  // 00632CF9 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00632CFD push edx
    c.eax = c.esp + 0x18u;  // 00632CFE lea eax, [esp+0x18]
    Push(c, c.eax);  // 00632D02 push eax
    Push(c, c.ecx);  // 00632D03 push ecx
    c.ecx = R32(c.ecx);  // 00632D04 mov ecx, [ecx]
    c.eax = c.esp;  // 00632D06 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00632D08 mov [esp+0x1C], esp
    Push(c, 0x170A90u);  // 00632D0C push 0x170A90
    Push(c, c.ebx);  // 00632D11 push ebx
    Push(c, c.ebx);  // 00632D12 push ebx
    Push(c, c.ebx);  // 00632D13 push ebx
    Push(c, c.ebx);  // 00632D14 push ebx
    W32(c.esp + 0x28u, 0x5856A267u);  // 00632D15 mov dword ptr [esp+0x28], 0x5856A267
    W32(c.esp + 0x2Cu, 0xD2791B3u);  // 00632D1D mov dword ptr [esp+0x2C], 0xD2791B3
    W32(c.eax, c.ecx);  // 00632D25 mov [eax], ecx
    CallAt(c, 0x0045DEF0, 0x00632D2C);  // 00632D27 call 0x0045DEF0
    c.eax = R32(c.esp + 0x34u);  // 00632D2C mov eax, [esp+0x34]
    c.esp = c.esp + 0x24u;  // 00632D30 add esp, 0x24
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00632D35 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 00632D3D jz 0x00632D48
        Push(c, c.eax);  // 00632D3F push eax
        CallAt(c, 0x002F5E10, 0x00632D45);  // 00632D40 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00632D45 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 00632D48 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00632D4C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00632D53 pop ebx
    c.esp = c.esp + 0x24u;  // 00632D54 add esp, 0x24
    return Ret(c);  // 00632D57 ret
}

// Bro_pianlupo__event6b_spawn_tanks_real (00648500): calls the script interface's GScr_GetEntArray ("ev6_fartanks_real_spawn"), Scr_HashName ("piano_lupo::event6b_spawn_tanks_real"), the script interface's GScr_GetEntVar, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev6_fartanks_real_spawn"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released (the same code as Bro_pianlupo__event6b_spawn_tanks_real, 0x00641320, of PIANLUPO) (the same code as Bro_pianlupo__event6b_spawn_tanks_real, 0x00648500, of PIANLUPO) (the same code as Bro_pianlupo__event6b_spawn_tanks_real, 0x00648500, of PIANLUPO)
void Bro_pianlupo__event6b_spawn_tanks_real(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00648500 push 0xFFFFFFFF
    Push(c, 0x3575D5u);  // 00648502 push 0x3575D5
    c.eax = R32(c.fs_base);  // 00648507 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0064850D push eax
    W32(c.fs_base, c.esp);  // 0064850E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00648515 sub esp, 0x0C
    Push(c, c.esi);  // 00648518 push esi
    Push(c, 0x8128D0u);  // 00648519 push 0x8128D0
    c.ecx = c.esp + 0x8u;  // 0064851E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00648527);  // 00648522 call 0x0011EB50
    Push(c, 0x0u);  // 00648527 push 0x00
    Push(c, 0x0u);  // 00648529 push 0x00
    Push(c, 0x0u);  // 0064852B push 0x00
    c.eax = c.esp + 0x10u;  // 0064852D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00648531 push 0xD786B4C
    Push(c, c.eax);  // 00648536 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00648537 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00648545);  // 0064853F call [0x009221C4]
    c.ecx = c.esp + 0x20u;  // 00648545 lea ecx, [esp+0x20]
    Push(c, 0x8128A4u);  // 00648549 push 0x8128A4
    Push(c, c.ecx);  // 0064854E push ecx
    c.esi = c.eax;  // 0064854F mov esi, eax
    CallAt(c, 0x0011D890, 0x00648556);  // 00648551 call 0x0011D890
    c.eax = R32(c.eax);  // 00648556 mov eax, [eax]
    Push(c, c.eax);  // 00648558 push eax
    Push(c, 0xE2A210CFu);  // 00648559 push 0xE2A210CF
    Push(c, c.esi);  // 0064855E push esi
    CallAt(c, R32(0x9221C0u), 0x00648565);  // 0064855F call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 00648565 add esp, 0x28
    c.ecx = c.esp + 0x4u;  // 00648568 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0064856C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00648579);  // 00648574 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00648579 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00648580 jz 0x00648587
        c.eax = c.eax + 0x4u;  // 00648582 add eax, 0x04
        goto loc_00648589;  // 00648585 jmp 0x00648589
    }
    c.eax = 0u;  // 00648587 xor eax, eax
loc_00648589:
    c.esi = R32(c.eax);  // 00648589 mov esi, [eax]
    Push(c, 0xCu);  // 0064858B push 0x0C
    CallAt(c, R32(0x922928u), 0x00648593);  // 0064858D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00648593 add esp, 0x04
    if (c.eax != 0) {  // 00648598 jz 0x006485AC
        W32(c.eax, 0x7F5BA0u);  // 0064859A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x645080u);  // 006485A0 mov dword ptr [eax+0x04], 0x645080
        W32(c.eax + 0x8u, c.esi);  // 006485A7 mov [eax+0x08], esi
        goto loc_006485AE;  // 006485AA jmp 0x006485AE
    }
    c.eax = 0u;  // 006485AC xor eax, eax
loc_006485AE:
    Push(c, 0x0u);  // 006485AE push 0x00
    Push(c, c.eax);  // 006485B0 push eax
    Push(c, c.esi);  // 006485B1 push esi
    Push(c, 0x0u);  // 006485B2 push 0x00
    Push(c, 0x0u);  // 006485B4 push 0x00
    Push(c, 0x0u);  // 006485B6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006485BE);  // 006485B8 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006485BE mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006485C3 add esp, 0x18
    if (c.eax != 0) {  // 006485C8 jz 0x006485CF
        c.eax = c.eax + 0x4u;  // 006485CA add eax, 0x04
        goto loc_006485D1;  // 006485CD jmp 0x006485D1
    }
    c.eax = 0u;  // 006485CF xor eax, eax
loc_006485D1:
    c.esi = R32(c.eax);  // 006485D1 mov esi, [eax]
    Push(c, 0xCu);  // 006485D3 push 0x0C
    CallAt(c, R32(0x922928u), 0x006485DB);  // 006485D5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006485DB add esp, 0x04
    if (c.eax != 0) {  // 006485E0 jz 0x006485F4
        W32(c.eax, 0x7F5BA0u);  // 006485E2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x636810u);  // 006485E8 mov dword ptr [eax+0x04], 0x636810
        W32(c.eax + 0x8u, c.esi);  // 006485EF mov [eax+0x08], esi
        goto loc_006485F6;  // 006485F2 jmp 0x006485F6
    }
    c.eax = 0u;  // 006485F4 xor eax, eax
loc_006485F6:
    Push(c, 0x0u);  // 006485F6 push 0x00
    Push(c, c.eax);  // 006485F8 push eax
    Push(c, c.esi);  // 006485F9 push esi
    Push(c, 0x0u);  // 006485FA push 0x00
    Push(c, 0x0u);  // 006485FC push 0x00
    Push(c, 0x0u);  // 006485FE push 0x00
    CallAt(c, R32(0x92216Cu), 0x00648606);  // 00648600 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00648606 add esp, 0x18
    Push(c, 0x8128D0u);  // 00648609 push 0x8128D0
    c.ecx = c.esp + 0xCu;  // 0064860E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00648617);  // 00648612 call 0x0011EB50
    Push(c, 0x0u);  // 00648617 push 0x00
    Push(c, 0x0u);  // 00648619 push 0x00
    Push(c, 0x0u);  // 0064861B push 0x00
    c.edx = c.esp + 0x14u;  // 0064861D lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00648621 push 0xD786B4C
    Push(c, c.edx);  // 00648626 push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 00648627 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x00648635);  // 0064862F call [0x009221C4]
    Push(c, 0xCu);  // 00648635 push 0x0C
    c.esi = c.eax;  // 00648637 mov esi, eax
    CallAt(c, R32(0x922928u), 0x0064863F);  // 00648639 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0064863F add esp, 0x18
    if (c.eax != 0) {  // 00648644 jz 0x00648658
        W32(c.eax, 0x7F5BA0u);  // 00648646 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 0064864C mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 00648653 mov [eax+0x08], esi
        goto loc_0064865A;  // 00648656 jmp 0x0064865A
    }
    c.eax = 0u;  // 00648658 xor eax, eax
loc_0064865A:
    Push(c, 0x0u);  // 0064865A push 0x00
    Push(c, c.eax);  // 0064865C push eax
    Push(c, c.esi);  // 0064865D push esi
    Push(c, 0x0u);  // 0064865E push 0x00
    Push(c, 0x0u);  // 00648660 push 0x00
    Push(c, 0x0u);  // 00648662 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064866A);  // 00648664 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064866A add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0064866D lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00648671 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0064867E);  // 00648679 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0064867E mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 00648682 pop esi
    W32(c.fs_base, c.ecx);  // 00648683 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0064868A add esp, 0x18
    return Ret(c);  // 0064868D ret
}

// BroLvl_pianlupo_Event3MgHideTrigger (00648690): the event3_mg_hidetrigger entities read (Scr_GetArgStrings) and a thread started on each (0x922928, 0x92216C) (the same code as BroLvl_prologue_Event3MgHideTrigger, 0x0042D1A0, of PROLOGUE)
void BroLvl_pianlupo_Event3MgHideTrigger(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00648690 push 0xFFFFFFFF
    Push(c, 0x3575EFu);  // 00648692 push 0x3575EF
    c.eax = R32(c.fs_base);  // 00648697 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0064869D push eax
    W32(c.fs_base, c.esp);  // 0064869E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006486A5 sub esp, 0x10
    Push(c, c.ebx);  // 006486A8 push ebx
    c.ebx = 0u;  // 006486A9 xor ebx, ebx
    Push(c, c.esi);  // 006486AB push esi
    W32(c.esp + 0xCu, c.ebx);  // 006486AC mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006486B0 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006486B4 mov [esp+0x14], ebx
    Push(c, 0x8128DCu);  // 006486B8 push 0x8128DC
    c.ecx = c.esp + 0xCu;  // 006486BD lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 006486C1 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x006486CA);  // 006486C5 call 0x0011EB50
    Push(c, c.ebx);  // 006486CA push ebx
    c.ecx = c.esp + 0x10u;  // 006486CB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006486CF push ecx
    c.eax = 0xD786B4Cu;  // 006486D0 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006486D5 push eax
    c.edx = c.esp + 0x14u;  // 006486D6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006486DA push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 006486DB mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x006486E5);  // 006486E0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006486E5 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006486E8 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006486EC mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006486F5);  // 006486F0 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 006486F5 mov ecx, [esp+0x14]
    c.eax = 0u;  // 006486F9 xor eax, eax
    c.esi = 0u;  // 006486FB xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006486FF setnle al
    if (c.eax == c.ebx) goto loc_00648771;  // 00648704 jz 0x00648771
    Push(c, c.edi);  // 00648706 push edi
loc_00648707:
    if (c.esi < c.ecx) {  // 00648709 jnb 0x00648714
        c.eax = R32(c.esp + 0x10u);  // 0064870B mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 0064870F lea eax, [eax+esi*4]
        goto loc_0064872C;  // 00648712 jmp 0x0064872C
    }
    c.eax = c.esi + 0x1u;  // 00648714 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00648717 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0064871A push ecx
    Push(c, c.eax);  // 0064871B push eax
    c.ecx = c.esp + 0x18u;  // 0064871C lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00648725);  // 00648720 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00648725 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 00648729 lea eax, [edx+esi*4]
loc_0064872C:
    c.edi = R32(c.eax);  // 0064872C mov edi, [eax]
    Push(c, 0xCu);  // 0064872E push 0x0C
    CallAt(c, R32(0x922928u), 0x00648736);  // 00648730 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00648736 add esp, 0x04
    if (c.eax != c.ebx) {  // 0064873B jz 0x0064874F
        W32(c.eax, 0x7F5BA0u);  // 0064873D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x645290u);  // 00648743 mov dword ptr [eax+0x04], 0x645290
        W32(c.eax + 0x8u, c.edi);  // 0064874A mov [eax+0x08], edi
        goto loc_00648751;  // 0064874D jmp 0x00648751
    }
    c.eax = 0u;  // 0064874F xor eax, eax
loc_00648751:
    Push(c, c.ebx);  // 00648751 push ebx
    Push(c, c.eax);  // 00648752 push eax
    Push(c, c.edi);  // 00648753 push edi
    Push(c, c.ebx);  // 00648754 push ebx
    Push(c, c.ebx);  // 00648755 push ebx
    Push(c, c.ebx);  // 00648756 push ebx
    CallAt(c, R32(0x92216Cu), 0x0064875D);  // 00648757 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 0064875D mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 00648761 add esp, 0x18
    c.esi = c.esi + 1u;  // 00648764 inc esi
    c.eax = 0u;  // 00648765 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00648769 setl al
    if (c.eax != c.ebx) goto loc_00648707;  // 0064876E jnz 0x00648707
    c.edi = Pop(c);  // 00648770 pop edi
loc_00648771:
    c.eax = R32(c.esp + 0xCu);  // 00648771 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 00648775 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00648778 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00648780 pop ebx
    if (ua != ub) {  // 00648781 jz 0x0064878C
        Push(c, c.eax);  // 00648783 push eax
        CallAt(c, 0x002F5E10, 0x00648789);  // 00648784 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00648789 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0064878C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00648790 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00648797 add esp, 0x1C
    return Ret(c);  // 0064879A ret
}

// BroLvl_pianlupo_SetGoalAndCall9228D4 (006076E0): 0x922B90 and 0x9228D4 on the entity; the script interface's 0x922B90, 0x9228D4 (the same code as BroLvl_kasspass_SetGoalAndCall9228D4, 0x004ED830, of KASSPASS)
void BroLvl_pianlupo_SetGoalAndCall9228D4(X86Context& c) {
    Push(c, c.esi);  // 006076E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 006076E1 mov esi, [esp+0x08]
    Push(c, c.esi);  // 006076E5 push esi
    CallAt(c, R32(0x922B90u), 0x006076EC);  // 006076E6 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 006076EC add esp, 0x04
    if (int32_t(c.eax) > 0) {  // 006076F1 jle 0x006076FD
        Push(c, c.esi);  // 006076F3 push esi
        CallAt(c, R32(0x9228D4u), 0x006076FA);  // 006076F4 call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 006076FA add esp, 0x04
    }
    c.esi = Pop(c);  // 006076FD pop esi
    return Ret(c);  // 006076FE ret
}

// BroLvl_pianlupo_MoveFriendlyChainTrigger (006089A0): calls BroScr_MoveFriendlyChainTrigger; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_MoveFriendlyChainTrigger, 0x00608940, of PIANLUPO) (the same code as BroLvl_pianlupo_MoveFriendlyChainTrigger, 0x006089A0, of PIANLUPO) (the same code as BroLvl_pianlupo_MoveFriendlyChainTrigger, 0x006089A0, of PIANLUPO)
void BroLvl_pianlupo_MoveFriendlyChainTrigger(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006089A0 push 0xFFFFFFFF
    Push(c, 0x3536C6u);  // 006089A2 push 0x3536C6
    c.eax = R32(c.fs_base);  // 006089A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006089AD push eax
    W32(c.fs_base, c.esp);  // 006089AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006089B5 push ecx
    Push(c, c.ecx);  // 006089B6 push ecx
    c.eax = c.esp + 0x18u;  // 006089B7 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 006089BB mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 006089BD mov [esp+0x04], esp
    Push(c, c.eax);  // 006089C1 push eax
    W32(c.esp + 0x14u, 0x0u);  // 006089C2 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x006089CF);  // 006089CA call 0x0011D5E0
    CallAt(c, 0x001A7A00, 0x006089D4);  // 006089CF call 0x001A7A00
    c.esp = c.esp + 0x4u;  // 006089D4 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 006089D7 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006089DB mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006089E8);  // 006089E3 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006089E8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006089EC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006089F3 add esp, 0x10
    return Ret(c);  // 006089F6 ret
}

// LevelScript_kasserine_pass_AnimHandles_pianlupo_truck_loaders (00608D60): (key in ecx, out* in eax, value in edx) the kasspass_truck_loaders anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_kasspass_truck_loaders, 0x004EC150, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_pianlupo_truck_loaders(X86Context& c) {
    if (c.ecx != 0x4EAF770Du) {  // 00608D66 jz 0x00608D8E
        if (c.ecx != 0xD6B87C5Bu) {  // 00608D6E jz 0x00608D73
            c.eax = 0u;  // 00608D70 xor eax, eax
            return Ret(c);  // 00608D72 ret
        }
        if (c.eax != 0) {  // 00608D75 jz 0x00608D85
            c.ecx = R32(0x8C9DA0u);  // 00608D77 mov ecx, [0x008C9DA0]
            W32(c.eax, c.ecx);  // 00608D7D mov [eax], ecx
            c.eax = R32(0x8C9DA0u);  // 00608D7F mov eax, [0x008C9DA0]
            return Ret(c);  // 00608D84 ret
        }
        W32(0x8C9DA0u, c.edx);  // 00608D85 mov [0x008C9DA0], edx
        c.eax = c.edx;  // 00608D8B mov eax, edx
        return Ret(c);  // 00608D8D ret
    }
    if (c.eax != 0) {  // 00608D90 jz 0x00608DA0
        c.edx = R32(0x8C9D94u);  // 00608D92 mov edx, [0x008C9D94]
        W32(c.eax, c.edx);  // 00608D98 mov [eax], edx
        c.eax = R32(0x8C9D94u);  // 00608D9A mov eax, [0x008C9D94]
        return Ret(c);  // 00608D9F ret
    }
    W32(0x8C9D94u, c.edx);  // 00608DA0 mov [0x008C9D94], edx
    c.eax = c.edx;  // 00608DA6 mov eax, edx
    return Ret(c);  // 00608DA8 ret
}

// LevelScript_kasserine_pass_AnimHandles_pianlupo_walk_drones (00608DB0): (key in ecx, out* in eax, value in edx) the kasspass_walk_drones anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_kasspass_walk_drones, 0x004ECF40, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_pianlupo_walk_drones(X86Context& c) {
    if (c.ecx <= 0x5256B1B5u) {  // 00608DB6 jnbe 0x00608E1B
        if (c.ecx != 0x5256B1B5u) {  // 00608DB8 jz 0x00608E00
            if (c.ecx != 0x38B194u) {  // 00608DC0 jz 0x00608DE5
                if (c.ecx != 0x4AD60E9Eu) goto loc_00608E2B;  // 00608DC8 jnz 0x00608E2B
                if (c.eax != 0) {  // 00608DCC jz 0x00608DDC
                    c.ecx = R32(0x8C9DD0u);  // 00608DCE mov ecx, [0x008C9DD0]
                    W32(c.eax, c.ecx);  // 00608DD4 mov [eax], ecx
                    c.eax = R32(0x8C9DD0u);  // 00608DD6 mov eax, [0x008C9DD0]
                    return Ret(c);  // 00608DDB ret
                }
                W32(0x8C9DD0u, c.edx);  // 00608DDC mov [0x008C9DD0], edx
                c.eax = c.edx;  // 00608DE2 mov eax, edx
                return Ret(c);  // 00608DE4 ret
            }
            if (c.eax != 0) {  // 00608DE7 jz 0x00608DF7
                c.edx = R32(0x8C9DACu);  // 00608DE9 mov edx, [0x008C9DAC]
                W32(c.eax, c.edx);  // 00608DEF mov [eax], edx
                c.eax = R32(0x8C9DACu);  // 00608DF1 mov eax, [0x008C9DAC]
                return Ret(c);  // 00608DF6 ret
            }
            W32(0x8C9DACu, c.edx);  // 00608DF7 mov [0x008C9DAC], edx
            c.eax = c.edx;  // 00608DFD mov eax, edx
            return Ret(c);  // 00608DFF ret
        }
        if (c.eax != 0) {  // 00608E02 jz 0x00608E12
            c.ecx = R32(0x8C9DDCu);  // 00608E04 mov ecx, [0x008C9DDC]
            W32(c.eax, c.ecx);  // 00608E0A mov [eax], ecx
            c.eax = R32(0x8C9DDCu);  // 00608E0C mov eax, [0x008C9DDC]
            return Ret(c);  // 00608E11 ret
        }
        W32(0x8C9DDCu, c.edx);  // 00608E12 mov [0x008C9DDC], edx
        c.eax = c.edx;  // 00608E18 mov eax, edx
        return Ret(c);  // 00608E1A ret
    }
    if (c.ecx == 0x97001153u) goto loc_00608E49;  // 00608E21 jz 0x00608E49
    if (c.ecx == 0xDCC1CE43u) goto loc_00608E2E;  // 00608E29 jz 0x00608E2E
loc_00608E2B:
    c.eax = 0u;  // 00608E2B xor eax, eax
    return Ret(c);  // 00608E2D ret
loc_00608E2E:
    if (c.eax != 0) {  // 00608E30 jz 0x00608E40
        c.edx = R32(0x8C9DC4u);  // 00608E32 mov edx, [0x008C9DC4]
        W32(c.eax, c.edx);  // 00608E38 mov [eax], edx
        c.eax = R32(0x8C9DC4u);  // 00608E3A mov eax, [0x008C9DC4]
        return Ret(c);  // 00608E3F ret
    }
    W32(0x8C9DC4u, c.edx);  // 00608E40 mov [0x008C9DC4], edx
    c.eax = c.edx;  // 00608E46 mov eax, edx
    return Ret(c);  // 00608E48 ret
loc_00608E49:
    if (c.eax != 0) {  // 00608E4B jz 0x00608E5B
        c.ecx = R32(0x8C9DB8u);  // 00608E4D mov ecx, [0x008C9DB8]
        W32(c.eax, c.ecx);  // 00608E53 mov [eax], ecx
        c.eax = R32(0x8C9DB8u);  // 00608E55 mov eax, [0x008C9DB8]
        return Ret(c);  // 00608E5A ret
    }
    W32(0x8C9DB8u, c.edx);  // 00608E5B mov [0x008C9DB8], edx
    c.eax = c.edx;  // 00608E61 mov eax, edx
    return Ret(c);  // 00608E63 ret
}

// LevelScript_pianlupo_AnimHandles_oran_halftrack_gunner (00608E70): (key in ecx, out* in eax, value in edx) the oran_halftrack_gunner anim handle table of tunisia (the same code as LevelScript_tunisia_AnimHandles_oran_halftrack_gunner, 0x004B94D0, of TUNISIA)
void LevelScript_pianlupo_AnimHandles_oran_halftrack_gunner(X86Context& c) {
    if (c.ecx != 0xF2216CF0u) {  // 00608E76 jz 0x00608EC1
        if (c.ecx != 0xF2216CF1u) {  // 00608E7E jz 0x00608EA6
            if (c.ecx != 0xF2216CF3u) {  // 00608E86 jz 0x00608E8B
                c.eax = 0u;  // 00608E88 xor eax, eax
                return Ret(c);  // 00608E8A ret
            }
            if (c.eax != 0) {  // 00608E8D jz 0x00608E9D
                c.ecx = R32(0x8C9DE8u);  // 00608E8F mov ecx, [0x008C9DE8]
                W32(c.eax, c.ecx);  // 00608E95 mov [eax], ecx
                c.eax = R32(0x8C9DE8u);  // 00608E97 mov eax, [0x008C9DE8]
                return Ret(c);  // 00608E9C ret
            }
            W32(0x8C9DE8u, c.edx);  // 00608E9D mov [0x008C9DE8], edx
            c.eax = c.edx;  // 00608EA3 mov eax, edx
            return Ret(c);  // 00608EA5 ret
        }
        if (c.eax != 0) {  // 00608EA8 jz 0x00608EB8
            c.edx = R32(0x8C9E00u);  // 00608EAA mov edx, [0x008C9E00]
            W32(c.eax, c.edx);  // 00608EB0 mov [eax], edx
            c.eax = R32(0x8C9E00u);  // 00608EB2 mov eax, [0x008C9E00]
            return Ret(c);  // 00608EB7 ret
        }
        W32(0x8C9E00u, c.edx);  // 00608EB8 mov [0x008C9E00], edx
        c.eax = c.edx;  // 00608EBE mov eax, edx
        return Ret(c);  // 00608EC0 ret
    }
    if (c.eax != 0) {  // 00608EC3 jz 0x00608ED3
        c.ecx = R32(0x8C9DF4u);  // 00608EC5 mov ecx, [0x008C9DF4]
        W32(c.eax, c.ecx);  // 00608ECB mov [eax], ecx
        c.eax = R32(0x8C9DF4u);  // 00608ECD mov eax, [0x008C9DF4]
        return Ret(c);  // 00608ED2 ret
    }
    W32(0x8C9DF4u, c.edx);  // 00608ED3 mov [0x008C9DF4], edx
    c.eax = c.edx;  // 00608ED9 mov eax, edx
    return Ret(c);  // 00608EDB ret
}

// LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_PIANLUPO (00608EE0): (key in ecx, out* in eax, value in edx) the howitzer_m2a1 anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1, 0x004ED000, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_PIANLUPO(X86Context& c) {
    if (c.ecx != 0x728D8970u) {  // 00608EE6 jz 0x00608EEB
        c.eax = 0u;  // 00608EE8 xor eax, eax
        return Ret(c);  // 00608EEA ret
    }
    if (c.eax != 0) {  // 00608EED jz 0x00608EFD
        c.ecx = R32(0x8C9E0Cu);  // 00608EEF mov ecx, [0x008C9E0C]
        W32(c.eax, c.ecx);  // 00608EF5 mov [eax], ecx
        c.eax = R32(0x8C9E0Cu);  // 00608EF7 mov eax, [0x008C9E0C]
        return Ret(c);  // 00608EFC ret
    }
    W32(0x8C9E0Cu, c.edx);  // 00608EFD mov [0x008C9E0C], edx
    c.eax = c.edx;  // 00608F03 mov eax, edx
    return Ret(c);  // 00608F05 ret
}

// LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_PIANLUPO_6098A0 (006098A0): (key in ecx, out* in eax, value in edx) the howitzer_m2a1 anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1, 0x004ED000, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_PIANLUPO_6098A0(X86Context& c) {
    if (c.ecx != 0x671D0A9Bu) {  // 006098A6 jz 0x006098AB
        c.eax = 0u;  // 006098A8 xor eax, eax
        return Ret(c);  // 006098AA ret
    }
    if (c.eax != 0) {  // 006098AD jz 0x006098BD
        c.ecx = R32(0x8CA118u);  // 006098AF mov ecx, [0x008CA118]
        W32(c.eax, c.ecx);  // 006098B5 mov [eax], ecx
        c.eax = R32(0x8CA118u);  // 006098B7 mov eax, [0x008CA118]
        return Ret(c);  // 006098BC ret
    }
    W32(0x8CA118u, c.edx);  // 006098BD mov [0x008CA118], edx
    c.eax = c.edx;  // 006098C3 mov eax, edx
    return Ret(c);  // 006098C5 ret
}

// LevelScript_kasserine_pass_AnimHandles_pianlupo_wounded (006098D0): (key in ecx, out* in eax, value in edx) the kasspass_wounded anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_kasspass_wounded, 0x004ED200, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_pianlupo_wounded(X86Context& c) {
    if (c.eax <= 0xA251A010u) {  // 006098D5 jnbe 0x0060998B
        if (c.eax != 0xA251A010u) {  // 006098DB jz 0x00609971
            if (c.eax <= 0x3D4DB5C1u) {  // 006098E6 jnbe 0x0060994B
                if (c.eax != 0x3D4DB5C1u) {  // 006098E8 jz 0x00609931
                    if (c.eax != 0xD360D04u) {  // 006098EF jz 0x00609916
                        if (c.eax != 0x314DB5C1u) goto loc_006099F9;  // 006098F6 jnz 0x006099F9
                        if (c.ecx != 0) {  // 006098FE jz 0x0060990D
                            c.eax = R32(0x8CA160u);  // 00609900 mov eax, [0x008CA160]
                            W32(c.ecx, c.eax);  // 00609905 mov [ecx], eax
                            c.eax = R32(0x8CA160u);  // 00609907 mov eax, [0x008CA160]
                            return Ret(c);  // 0060990C ret
                        }
                        W32(0x8CA160u, c.edx);  // 0060990D mov [0x008CA160], edx
                        c.eax = c.edx;  // 00609913 mov eax, edx
                        return Ret(c);  // 00609915 ret
                    }
                    if (c.ecx != 0) {  // 00609918 jz 0x00609928
                        c.edx = R32(0x8CA130u);  // 0060991A mov edx, [0x008CA130]
                        W32(c.ecx, c.edx);  // 00609920 mov [ecx], edx
                        c.eax = R32(0x8CA130u);  // 00609922 mov eax, [0x008CA130]
                        return Ret(c);  // 00609927 ret
                    }
                    W32(0x8CA130u, c.edx);  // 00609928 mov [0x008CA130], edx
                    c.eax = c.edx;  // 0060992E mov eax, edx
                    return Ret(c);  // 00609930 ret
                }
                if (c.ecx != 0) {  // 00609933 jz 0x00609942
                    c.eax = R32(0x8CA148u);  // 00609935 mov eax, [0x008CA148]
                    W32(c.ecx, c.eax);  // 0060993A mov [ecx], eax
                    c.eax = R32(0x8CA148u);  // 0060993C mov eax, [0x008CA148]
                    return Ret(c);  // 00609941 ret
                }
                W32(0x8CA148u, c.edx);  // 00609942 mov [0x008CA148], edx
                c.eax = c.edx;  // 00609948 mov eax, edx
                return Ret(c);  // 0060994A ret
            }
            if (c.eax != 0x8897374Fu) goto loc_006099F9;  // 00609950 jnz 0x006099F9
            if (c.ecx != 0) {  // 00609958 jz 0x00609968
                c.edx = R32(0x8CA184u);  // 0060995A mov edx, [0x008CA184]
                W32(c.ecx, c.edx);  // 00609960 mov [ecx], edx
                c.eax = R32(0x8CA184u);  // 00609962 mov eax, [0x008CA184]
                return Ret(c);  // 00609967 ret
            }
            W32(0x8CA184u, c.edx);  // 00609968 mov [0x008CA184], edx
            c.eax = c.edx;  // 0060996E mov eax, edx
            return Ret(c);  // 00609970 ret
        }
        if (c.ecx != 0) {  // 00609973 jz 0x00609982
            c.eax = R32(0x8CA16Cu);  // 00609975 mov eax, [0x008CA16C]
            W32(c.ecx, c.eax);  // 0060997A mov [ecx], eax
            c.eax = R32(0x8CA16Cu);  // 0060997C mov eax, [0x008CA16C]
            return Ret(c);  // 00609981 ret
        }
        W32(0x8CA16Cu, c.edx);  // 00609982 mov [0x008CA16C], edx
        c.eax = c.edx;  // 00609988 mov eax, edx
        return Ret(c);  // 0060998A ret
    }
    if (c.eax <= 0xBF3065C8u) {  // 00609990 jnbe 0x006099F2
        if (c.eax != 0xBF3065C8u) {  // 00609992 jz 0x006099D7
            if (c.eax != 0xA251A020u) {  // 00609999 jz 0x006099BD
                if (c.eax != 0xA251A038u) goto loc_006099F9;  // 006099A0 jnz 0x006099F9
                if (c.ecx != 0) {  // 006099A4 jz 0x006099B4
                    c.edx = R32(0x8CA13Cu);  // 006099A6 mov edx, [0x008CA13C]
                    W32(c.ecx, c.edx);  // 006099AC mov [ecx], edx
                    c.eax = R32(0x8CA13Cu);  // 006099AE mov eax, [0x008CA13C]
                    return Ret(c);  // 006099B3 ret
                }
                W32(0x8CA13Cu, c.edx);  // 006099B4 mov [0x008CA13C], edx
                c.eax = c.edx;  // 006099BA mov eax, edx
                return Ret(c);  // 006099BC ret
            }
            if (c.ecx != 0) {  // 006099BF jz 0x006099CE
                c.eax = R32(0x8CA154u);  // 006099C1 mov eax, [0x008CA154]
                W32(c.ecx, c.eax);  // 006099C6 mov [ecx], eax
                c.eax = R32(0x8CA154u);  // 006099C8 mov eax, [0x008CA154]
                return Ret(c);  // 006099CD ret
            }
            W32(0x8CA154u, c.edx);  // 006099CE mov [0x008CA154], edx
            c.eax = c.edx;  // 006099D4 mov eax, edx
            return Ret(c);  // 006099D6 ret
        }
        if (c.ecx != 0) {  // 006099D9 jz 0x006099E9
            c.edx = R32(0x8CA178u);  // 006099DB mov edx, [0x008CA178]
            W32(c.ecx, c.edx);  // 006099E1 mov [ecx], edx
            c.eax = R32(0x8CA178u);  // 006099E3 mov eax, [0x008CA178]
            return Ret(c);  // 006099E8 ret
        }
        W32(0x8CA178u, c.edx);  // 006099E9 mov [0x008CA178], edx
        c.eax = c.edx;  // 006099EF mov eax, edx
        return Ret(c);  // 006099F1 ret
    }
    if (c.eax == 0xDCAE40D6u) goto loc_006099FC;  // 006099F7 jz 0x006099FC
loc_006099F9:
    c.eax = 0u;  // 006099F9 xor eax, eax
    return Ret(c);  // 006099FB ret
loc_006099FC:
    if (c.ecx != 0) {  // 006099FE jz 0x00609A0D
        c.eax = R32(0x8CA124u);  // 00609A00 mov eax, [0x008CA124]
        W32(c.ecx, c.eax);  // 00609A05 mov [ecx], eax
        c.eax = R32(0x8CA124u);  // 00609A07 mov eax, [0x008CA124]
        return Ret(c);  // 00609A0C ret
    }
    W32(0x8CA124u, c.edx);  // 00609A0D mov [0x008CA124], edx
    c.eax = c.edx;  // 00609A13 mov eax, edx
    return Ret(c);  // 00609A15 ret
}

// LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_PIANLUPO_609A20 (00609A20): (key in ecx, out* in eax, value in edx) the howitzer_m2a1 anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1, 0x004ED000, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_PIANLUPO_609A20(X86Context& c) {
    if (c.ecx != 0x48520893u) {  // 00609A26 jz 0x00609A2B
        c.eax = 0u;  // 00609A28 xor eax, eax
        return Ret(c);  // 00609A2A ret
    }
    if (c.eax != 0) {  // 00609A2D jz 0x00609A3D
        c.ecx = R32(0x8CA190u);  // 00609A2F mov ecx, [0x008CA190]
        W32(c.eax, c.ecx);  // 00609A35 mov [eax], ecx
        c.eax = R32(0x8CA190u);  // 00609A37 mov eax, [0x008CA190]
        return Ret(c);  // 00609A3C ret
    }
    W32(0x8CA190u, c.edx);  // 00609A3D mov [0x008CA190], edx
    c.eax = c.edx;  // 00609A43 mov eax, edx
    return Ret(c);  // 00609A45 ret
}

// LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_PIANLUPO_609A50 (00609A50): (key in ecx, out* in eax, value in edx) the howitzer_m2a1 anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1, 0x004ED000, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_PIANLUPO_609A50(X86Context& c) {
    if (c.ecx != 0xADE89651u) {  // 00609A56 jz 0x00609A5B
        c.eax = 0u;  // 00609A58 xor eax, eax
        return Ret(c);  // 00609A5A ret
    }
    if (c.eax != 0) {  // 00609A5D jz 0x00609A6D
        c.ecx = R32(0x8CA19Cu);  // 00609A5F mov ecx, [0x008CA19C]
        W32(c.eax, c.ecx);  // 00609A65 mov [eax], ecx
        c.eax = R32(0x8CA19Cu);  // 00609A67 mov eax, [0x008CA19C]
        return Ret(c);  // 00609A6C ret
    }
    W32(0x8CA19Cu, c.edx);  // 00609A6D mov [0x008CA19C], edx
    c.eax = c.edx;  // 00609A73 mov eax, edx
    return Ret(c);  // 00609A75 ret
}

// LevelScript_kasserine_pass_AnimHandles_pianlupo_truck_loaders_609A80 (00609A80): (key in ecx, out* in eax, value in edx) the kasspass_truck_loaders anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_kasspass_truck_loaders, 0x004EC150, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_pianlupo_truck_loaders_609A80(X86Context& c) {
    if (c.ecx != 0x761E8448u) {  // 00609A86 jz 0x00609AAE
        if (c.ecx != 0x90222FBDu) {  // 00609A8E jz 0x00609A93
            c.eax = 0u;  // 00609A90 xor eax, eax
            return Ret(c);  // 00609A92 ret
        }
        if (c.eax != 0) {  // 00609A95 jz 0x00609AA5
            c.ecx = R32(0x8CA1A8u);  // 00609A97 mov ecx, [0x008CA1A8]
            W32(c.eax, c.ecx);  // 00609A9D mov [eax], ecx
            c.eax = R32(0x8CA1A8u);  // 00609A9F mov eax, [0x008CA1A8]
            return Ret(c);  // 00609AA4 ret
        }
        W32(0x8CA1A8u, c.edx);  // 00609AA5 mov [0x008CA1A8], edx
        c.eax = c.edx;  // 00609AAB mov eax, edx
        return Ret(c);  // 00609AAD ret
    }
    if (c.eax != 0) {  // 00609AB0 jz 0x00609AC0
        c.edx = R32(0x8CA1B4u);  // 00609AB2 mov edx, [0x008CA1B4]
        W32(c.eax, c.edx);  // 00609AB8 mov [eax], edx
        c.eax = R32(0x8CA1B4u);  // 00609ABA mov eax, [0x008CA1B4]
        return Ret(c);  // 00609ABF ret
    }
    W32(0x8CA1B4u, c.edx);  // 00609AC0 mov [0x008CA1B4], edx
    c.eax = c.edx;  // 00609AC6 mov eax, edx
    return Ret(c);  // 00609AC8 ret
}

// LevelScript_pianlupo_AnimHandles_pianlupo_shooting_drones (00609AD0): no calls: works on its arguments and the words they point to (the same code as LevelScript_pianlupo_AnimHandles_pianlupo_shooting_drones, 0x006096B0, of PIANLUPO) (the same code as LevelScript_pianlupo_AnimHandles_pianlupo_shooting_drones, 0x00609AD0, of PIANLUPO) (the same code as LevelScript_pianlupo_AnimHandles_pianlupo_shooting_drones, 0x00609AD0, of PIANLUPO)
void LevelScript_pianlupo_AnimHandles_pianlupo_shooting_drones(X86Context& c) {
    if (c.ecx <= 0x7DE0D586u) {  // 00609AD6 jnbe 0x00609BDD
        if (c.ecx != 0x7DE0D586u) {  // 00609ADC jz 0x00609BC2
            if (c.ecx <= 0x3821817Du) {  // 00609AE8 jnbe 0x00609B78
                if (c.ecx != 0x3821817Du) {  // 00609AEE jz 0x00609B5D
                    if (c.ecx != 0x38B194u) {  // 00609AF6 jz 0x00609B42
                        if (c.ecx != 0x189124F2u) {  // 00609AFE jz 0x00609B27
                            if (c.ecx != 0x37F34A02u) goto loc_00609C7F;  // 00609B06 jnz 0x00609C7F
                            if (c.eax != 0) {  // 00609B0E jz 0x00609B1E
                                c.ecx = R32(0x8CA220u);  // 00609B10 mov ecx, [0x008CA220]
                                W32(c.eax, c.ecx);  // 00609B16 mov [eax], ecx
                                c.eax = R32(0x8CA220u);  // 00609B18 mov eax, [0x008CA220]
                                return Ret(c);  // 00609B1D ret
                            }
                            W32(0x8CA220u, c.edx);  // 00609B1E mov [0x008CA220], edx
                            c.eax = c.edx;  // 00609B24 mov eax, edx
                            return Ret(c);  // 00609B26 ret
                        }
                        if (c.eax != 0) {  // 00609B29 jz 0x00609B39
                            c.edx = R32(0x8CA238u);  // 00609B2B mov edx, [0x008CA238]
                            W32(c.eax, c.edx);  // 00609B31 mov [eax], edx
                            c.eax = R32(0x8CA238u);  // 00609B33 mov eax, [0x008CA238]
                            return Ret(c);  // 00609B38 ret
                        }
                        W32(0x8CA238u, c.edx);  // 00609B39 mov [0x008CA238], edx
                        c.eax = c.edx;  // 00609B3F mov eax, edx
                        return Ret(c);  // 00609B41 ret
                    }
                    if (c.eax != 0) {  // 00609B44 jz 0x00609B54
                        c.ecx = R32(0x8CA250u);  // 00609B46 mov ecx, [0x008CA250]
                        W32(c.eax, c.ecx);  // 00609B4C mov [eax], ecx
                        c.eax = R32(0x8CA250u);  // 00609B4E mov eax, [0x008CA250]
                        return Ret(c);  // 00609B53 ret
                    }
                    W32(0x8CA250u, c.edx);  // 00609B54 mov [0x008CA250], edx
                    c.eax = c.edx;  // 00609B5A mov eax, edx
                    return Ret(c);  // 00609B5C ret
                }
                if (c.eax != 0) {  // 00609B5F jz 0x00609B6F
                    c.edx = R32(0x8CA22Cu);  // 00609B61 mov edx, [0x008CA22C]
                    W32(c.eax, c.edx);  // 00609B67 mov [eax], edx
                    c.eax = R32(0x8CA22Cu);  // 00609B69 mov eax, [0x008CA22C]
                    return Ret(c);  // 00609B6E ret
                }
                W32(0x8CA22Cu, c.edx);  // 00609B6F mov [0x008CA22C], edx
                c.eax = c.edx;  // 00609B75 mov eax, edx
                return Ret(c);  // 00609B77 ret
            }
            if (c.ecx != 0x66022405u) {  // 00609B7E jz 0x00609BA7
                if (c.ecx != 0x671D0A9Bu) goto loc_00609C7F;  // 00609B86 jnz 0x00609C7F
                if (c.eax != 0) {  // 00609B8E jz 0x00609B9E
                    c.ecx = R32(0x8CA1C0u);  // 00609B90 mov ecx, [0x008CA1C0]
                    W32(c.eax, c.ecx);  // 00609B96 mov [eax], ecx
                    c.eax = R32(0x8CA1C0u);  // 00609B98 mov eax, [0x008CA1C0]
                    return Ret(c);  // 00609B9D ret
                }
                W32(0x8CA1C0u, c.edx);  // 00609B9E mov [0x008CA1C0], edx
                c.eax = c.edx;  // 00609BA4 mov eax, edx
                return Ret(c);  // 00609BA6 ret
            }
            if (c.eax != 0) {  // 00609BA9 jz 0x00609BB9
                c.edx = R32(0x8CA1CCu);  // 00609BAB mov edx, [0x008CA1CC]
                W32(c.eax, c.edx);  // 00609BB1 mov [eax], edx
                c.eax = R32(0x8CA1CCu);  // 00609BB3 mov eax, [0x008CA1CC]
                return Ret(c);  // 00609BB8 ret
            }
            W32(0x8CA1CCu, c.edx);  // 00609BB9 mov [0x008CA1CC], edx
            c.eax = c.edx;  // 00609BBF mov eax, edx
            return Ret(c);  // 00609BC1 ret
        }
        if (c.eax != 0) {  // 00609BC4 jz 0x00609BD4
            c.ecx = R32(0x8CA244u);  // 00609BC6 mov ecx, [0x008CA244]
            W32(c.eax, c.ecx);  // 00609BCC mov [eax], ecx
            c.eax = R32(0x8CA244u);  // 00609BCE mov eax, [0x008CA244]
            return Ret(c);  // 00609BD3 ret
        }
        W32(0x8CA244u, c.edx);  // 00609BD4 mov [0x008CA244], edx
        c.eax = c.edx;  // 00609BDA mov eax, edx
        return Ret(c);  // 00609BDC ret
    }
    if (c.ecx <= 0xB57F62F1u) {  // 00609BE3 jnbe 0x00609C6F
        if (c.ecx != 0xB57F62F1u) {  // 00609BE9 jz 0x00609C54
            if (c.ecx != 0x94CFE0D8u) {  // 00609BF1 jz 0x00609C39
                if (c.ecx != 0xA93D9EF3u) {  // 00609BF9 jz 0x00609C1E
                    if (c.ecx != 0xB258C6F9u) goto loc_00609C7F;  // 00609C01 jnz 0x00609C7F
                    if (c.eax != 0) {  // 00609C05 jz 0x00609C15
                        c.edx = R32(0x8CA208u);  // 00609C07 mov edx, [0x008CA208]
                        W32(c.eax, c.edx);  // 00609C0D mov [eax], edx
                        c.eax = R32(0x8CA208u);  // 00609C0F mov eax, [0x008CA208]
                        return Ret(c);  // 00609C14 ret
                    }
                    W32(0x8CA208u, c.edx);  // 00609C15 mov [0x008CA208], edx
                    c.eax = c.edx;  // 00609C1B mov eax, edx
                    return Ret(c);  // 00609C1D ret
                }
                if (c.eax != 0) {  // 00609C20 jz 0x00609C30
                    c.ecx = R32(0x8CA1FCu);  // 00609C22 mov ecx, [0x008CA1FC]
                    W32(c.eax, c.ecx);  // 00609C28 mov [eax], ecx
                    c.eax = R32(0x8CA1FCu);  // 00609C2A mov eax, [0x008CA1FC]
                    return Ret(c);  // 00609C2F ret
                }
                W32(0x8CA1FCu, c.edx);  // 00609C30 mov [0x008CA1FC], edx
                c.eax = c.edx;  // 00609C36 mov eax, edx
                return Ret(c);  // 00609C38 ret
            }
            if (c.eax != 0) {  // 00609C3B jz 0x00609C4B
                c.edx = R32(0x8CA1D8u);  // 00609C3D mov edx, [0x008CA1D8]
                W32(c.eax, c.edx);  // 00609C43 mov [eax], edx
                c.eax = R32(0x8CA1D8u);  // 00609C45 mov eax, [0x008CA1D8]
                return Ret(c);  // 00609C4A ret
            }
            W32(0x8CA1D8u, c.edx);  // 00609C4B mov [0x008CA1D8], edx
            c.eax = c.edx;  // 00609C51 mov eax, edx
            return Ret(c);  // 00609C53 ret
        }
        if (c.eax != 0) {  // 00609C56 jz 0x00609C66
            c.ecx = R32(0x8CA214u);  // 00609C58 mov ecx, [0x008CA214]
            W32(c.eax, c.ecx);  // 00609C5E mov [eax], ecx
            c.eax = R32(0x8CA214u);  // 00609C60 mov eax, [0x008CA214]
            return Ret(c);  // 00609C65 ret
        }
        W32(0x8CA214u, c.edx);  // 00609C66 mov [0x008CA214], edx
        c.eax = c.edx;  // 00609C6C mov eax, edx
        return Ret(c);  // 00609C6E ret
    }
    if (c.ecx == 0xF2951618u) goto loc_00609C9D;  // 00609C75 jz 0x00609C9D
    if (c.ecx == 0xF295161Bu) goto loc_00609C82;  // 00609C7D jz 0x00609C82
loc_00609C7F:
    c.eax = 0u;  // 00609C7F xor eax, eax
    return Ret(c);  // 00609C81 ret
loc_00609C82:
    if (c.eax != 0) {  // 00609C84 jz 0x00609C94
        c.edx = R32(0x8CA1E4u);  // 00609C86 mov edx, [0x008CA1E4]
        W32(c.eax, c.edx);  // 00609C8C mov [eax], edx
        c.eax = R32(0x8CA1E4u);  // 00609C8E mov eax, [0x008CA1E4]
        return Ret(c);  // 00609C93 ret
    }
    W32(0x8CA1E4u, c.edx);  // 00609C94 mov [0x008CA1E4], edx
    c.eax = c.edx;  // 00609C9A mov eax, edx
    return Ret(c);  // 00609C9C ret
loc_00609C9D:
    if (c.eax != 0) {  // 00609C9F jz 0x00609CAF
        c.ecx = R32(0x8CA1F0u);  // 00609CA1 mov ecx, [0x008CA1F0]
        W32(c.eax, c.ecx);  // 00609CA7 mov [eax], ecx
        c.eax = R32(0x8CA1F0u);  // 00609CA9 mov eax, [0x008CA1F0]
        return Ret(c);  // 00609CAE ret
    }
    W32(0x8CA1F0u, c.edx);  // 00609CAF mov [0x008CA1F0], edx
    c.eax = c.edx;  // 00609CB5 mov eax, edx
    return Ret(c);  // 00609CB7 ret
}

// BroLvl_pianlupo_AnimCallByNames (0060A150): (a, b) both names hashed (Scr_HashName) and passed with 0 to BroLvl_prologue_AnimCallByType; the result made a mask (-1 when it is not 0) and anded with the first hash (the same code as BroLvl_prologue_AnimCallByNames, 0x0041BA00, of PROLOGUE)
void BroLvl_pianlupo_AnimCallByNames(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 0060A150 sub esp, 0x08
    c.eax = R32(c.esp + 0xCu);  // 0060A153 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 0060A157 push esi
    Push(c, c.eax);  // 0060A158 push eax
    c.ecx = c.esp + 0xCu;  // 0060A159 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0060A15D push ecx
    W32(c.esp + 0xCu, 0x0u);  // 0060A15E mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D890, 0x0060A16B);  // 0060A166 call 0x0011D890
    c.edx = R32(c.esp + 0x1Cu);  // 0060A16B mov edx, [esp+0x1C]
    c.esi = R32(c.eax);  // 0060A16F mov esi, [eax]
    Push(c, c.edx);  // 0060A171 push edx
    c.eax = c.esp + 0x14u;  // 0060A172 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0060A176 push eax
    CallAt(c, 0x0011D890, 0x0060A17C);  // 0060A177 call 0x0011D890
    c.eax = R32(c.eax);  // 0060A17C mov eax, [eax]
    Push(c, 0x0u);  // 0060A17E push 0x00
    c.ecx = c.esp + 0x18u;  // 0060A180 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0060A184 push ecx
    Push(c, c.eax);  // 0060A185 push eax
    Push(c, c.esi);  // 0060A186 push esi
    CallAt(c, 0x00609CD0, 0x0060A18C);  // 0060A187 call 0x00609CD0
    c.ecx = R32(c.esp + 0x24u);  // 0060A18C mov ecx, [esp+0x24]
    c.esp = c.esp + 0x20u;  // 0060A190 add esp, 0x20
    c.eax = 0u - c.eax;  // 0060A193 neg eax
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 0u;  // 0060A195 sbb eax, eax (the carry of the neg: the value was not 0)
    c.eax = c.eax & c.ecx;  // 0060A197 and eax, ecx
    c.esi = Pop(c);  // 0060A199 pop esi
    c.esp = c.esp + 0x8u;  // 0060A19A add esp, 0x08
    return Ret(c);  // 0060A19D ret
}

// BroLvl_pianlupo_ActorDeathSetup (0060BAE0): calls Scr_EndOnString ("death"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_7e4, the script interface's ScrActor_SetInt_1308 (the same code as BroLvl_pianlupo_ActorDeathSetup, 0x0060B760, of PIANLUPO) (the same code as BroLvl_pianlupo_ActorDeathSetup, 0x0060BAE0, of PIANLUPO) (the same code as BroLvl_pianlupo_ActorDeathSetup, 0x0060BAE0, of PIANLUPO)
void BroLvl_pianlupo_ActorDeathSetup(X86Context& c) {
    Push(c, c.esi);  // 0060BAE0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0060BAE1 mov esi, [esp+0x08]
    Push(c, 0x831F60u);  // 0060BAE5 push 0x831F60
    Push(c, c.ecx);  // 0060BAEA push ecx
    c.eax = c.esp;  // 0060BAEB mov eax, esp
    W32(c.eax, c.esi);  // 0060BAED mov [eax], esi
    CallAt(c, 0x0011D930, 0x0060BAF4);  // 0060BAEF call 0x0011D930
    Push(c, 0x461C4000u);  // 0060BAF4 push 0x461C4000
    Push(c, c.esi);  // 0060BAF9 push esi
    CallAt(c, R32(0x922D0Cu), 0x0060BB00);  // 0060BAFA call [0x00922D0C]
    Push(c, 0x41000000u);  // 0060BB00 push 0x41000000
    Push(c, c.esi);  // 0060BB05 push esi
    CallAt(c, R32(0x922DF4u), 0x0060BB0C);  // 0060BB06 call [0x00922DF4]
    Push(c, 0x0u);  // 0060BB0C push 0x00
    Push(c, c.esi);  // 0060BB0E push esi
    CallAt(c, R32(0x922D24u), 0x0060BB15);  // 0060BB0F call [0x00922D24]
    c.esp = c.esp + 0x20u;  // 0060BB15 add esp, 0x20
    c.esi = Pop(c);  // 0060BB18 pop esi
    return Ret(c);  // 0060BB19 ret
}

// BroLvl_pianlupo_Ev5MoveMgTarget (0060F460): calls the script interface's GScr_GetEntArray ("ev5_mg1_targ"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_Ev5MoveMgTarget, 0x0060F3B0, of PIANLUPO) (the same code as BroLvl_pianlupo_Ev5MoveMgTarget, 0x0060F460, of PIANLUPO) (the same code as BroLvl_pianlupo_Ev5MoveMgTarget, 0x0060F460, of PIANLUPO)
void BroLvl_pianlupo_Ev5MoveMgTarget(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0060F460 push 0xFFFFFFFF
    Push(c, 0x353D3Au);  // 0060F462 push 0x353D3A
    c.eax = R32(c.fs_base);  // 0060F467 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060F46D push eax
    W32(c.fs_base, c.esp);  // 0060F46E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0060F475 sub esp, 0x1C
    Push(c, c.esi);  // 0060F478 push esi
    Push(c, 0x80ED20u);  // 0060F479 push 0x80ED20
    c.ecx = c.esp + 0x8u;  // 0060F47E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0060F487);  // 0060F482 call 0x0011EB50
    Push(c, 0x0u);  // 0060F487 push 0x00
    Push(c, 0x0u);  // 0060F489 push 0x00
    Push(c, 0x0u);  // 0060F48B push 0x00
    c.eax = c.esp + 0x10u;  // 0060F48D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0060F491 push 0xD786B4C
    Push(c, c.eax);  // 0060F496 push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 0060F497 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0060F4A5);  // 0060F49F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060F4A5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0060F4A8 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0060F4AC mov esi, eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0060F4AE mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060F4BB);  // 0060F4B6 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 0060F4BB mov ecx, [esp+0x34]
    Push(c, c.ecx);  // 0060F4BF push ecx
    c.edx = c.esp + 0x18u;  // 0060F4C0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0060F4C4 push edx
    CallAt(c, R32(0x922B20u), 0x0060F4CB);  // 0060F4C5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0060F4CB mov ecx, [eax]
    Push(c, 0x0u);  // 0060F4CD push 0x00
    W32(c.esp + 0x14u, c.ecx);  // 0060F4CF mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 0060F4D3 mov edx, [eax+0x04]
    Push(c, 0x0u);  // 0060F4D6 push 0x00
    Push(c, 0x3D4CCCCDu);  // 0060F4D8 push 0x3D4CCCCD
    c.ecx = c.esp + 0x1Cu;  // 0060F4DD lea ecx, [esp+0x1C]
    W32(c.esp + 0x20u, c.edx);  // 0060F4E1 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 0060F4E5 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0060F4E8 push ecx
    Push(c, c.esi);  // 0060F4E9 push esi
    W32(c.esp + 0x2Cu, c.eax);  // 0060F4EA mov [esp+0x2C], eax
    CallAt(c, R32(0x922794u), 0x0060F4F4);  // 0060F4EE call [0x00922794]
    c.ecx = R32(c.esp + 0x3Cu);  // 0060F4F4 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x1Cu;  // 0060F4F8 add esp, 0x1C
    c.esi = Pop(c);  // 0060F4FB pop esi
    W32(c.fs_base, c.ecx);  // 0060F4FC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0060F503 add esp, 0x28
    return Ret(c);  // 0060F506 ret
}

// BroLvl_pianlupo_RegisterAnimSetA (006517C0): calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2 (the same code as BroLvl_pianlupo_RegisterAnimSetA, 0x006515A0, of PIANLUPO) (the same code as BroLvl_pianlupo_RegisterAnimSetA, 0x006517C0, of PIANLUPO) (the same code as BroLvl_pianlupo_RegisterAnimSetA, 0x006517C0, of PIANLUPO)
void BroLvl_pianlupo_RegisterAnimSetA(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 006517C0 sub esp, 0x10
    c.ecx = R32(0x921F04u);  // 006517C3 mov ecx, [0x00921F04]
    Push(c, c.ebx);  // 006517C9 push ebx
    Push(c, c.ebp);  // 006517CA push ebp
    Push(c, c.esi);  // 006517CB push esi
    Push(c, c.edi);  // 006517CC push edi
    c.eax = c.esp + 0x10u;  // 006517CD lea eax, [esp+0x10]
    c.edi = 0x30ABD3EDu;  // 006517D1 mov edi, 0x30ABD3ED
    c.ebx = 0x114903C6u;  // 006517D6 mov ebx, 0x114903C6
    Push(c, c.eax);  // 006517DB push eax
    c.ecx = c.ecx + 0x19Cu;  // 006517DC add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.edi);  // 006517E2 mov [esp+0x1C], edi
    W32(c.esp + 0x14u, c.ebx);  // 006517E6 mov [esp+0x14], ebx
    CallAt(c, 0x004641E0, 0x006517EF);  // 006517EA call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 006517EF lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006517F3 push ecx
    c.esi = c.eax;  // 006517F4 mov esi, eax
    c.edx = c.esp + 0x14u;  // 006517F6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006517FA push edx
    c.ecx = c.esi;  // 006517FB mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00651802);  // 006517FD call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 00651802 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 00651806 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 00651809 xor ebp, ebp
    if (c.eax == c.ecx) {  // 0065180D jnz 0x0065182A
        c.eax = c.esp + 0x18u;  // 0065180F lea eax, [esp+0x18]
        Push(c, c.eax);  // 00651813 push eax
        c.ecx = c.esp + 0x14u;  // 00651814 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00651818 push ecx
        c.ecx = c.esi;  // 00651819 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0065181B mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 0065181F mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00651828);  // 00651823 call 0x004608A0
        c.eax = R32(c.eax);  // 00651828 mov eax, [eax]
    }
    c.edx = R32(0x8C9F08u);  // 0065182A mov edx, [0x008C9F08]
    W32(c.eax + 0xCu, c.edx);  // 00651830 mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 00651833 mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 00651839 lea eax, [esp+0x18]
    c.edi = 0x94CFE0D8u;  // 0065183D mov edi, 0x94CFE0D8
    Push(c, c.eax);  // 00651842 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00651843 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 00651849 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 0065184D mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x00651856);  // 00651851 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00651856 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0065185A push ecx
    c.esi = c.eax;  // 0065185B mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0065185D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00651861 push edx
    c.ecx = c.esi;  // 00651862 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00651869);  // 00651864 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00651869 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00651870 jnz 0x0065188D
        c.eax = c.esp + 0x18u;  // 00651872 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00651876 push eax
        c.ecx = c.esp + 0x14u;  // 00651877 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0065187B push ecx
        c.ecx = c.esi;  // 0065187C mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0065187E mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 00651882 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0065188B);  // 00651886 call 0x004608A0
        c.eax = R32(c.eax);  // 0065188B mov eax, [eax]
    }
    c.edx = R32(0x8C9F14u);  // 0065188D mov edx, [0x008C9F14]
    W32(c.eax + 0xCu, c.edx);  // 00651893 mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 00651896 mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 0065189C lea eax, [esp+0x18]
    c.edi = 0x42E56607u;  // 006518A0 mov edi, 0x42E56607
    Push(c, c.eax);  // 006518A5 push eax
    c.ecx = c.ecx + 0x19Cu;  // 006518A6 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 006518AC mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 006518B0 mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x006518B9);  // 006518B4 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 006518B9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006518BD push ecx
    c.esi = c.eax;  // 006518BE mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 006518C0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006518C4 push edx
    c.ecx = c.esi;  // 006518C5 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x006518CC);  // 006518C7 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 006518CC mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 006518D3 jnz 0x006518F0
        c.eax = c.esp + 0x18u;  // 006518D5 lea eax, [esp+0x18]
        Push(c, c.eax);  // 006518D9 push eax
        c.ecx = c.esp + 0x14u;  // 006518DA lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 006518DE push ecx
        c.ecx = c.esi;  // 006518DF mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 006518E1 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 006518E5 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x006518EE);  // 006518E9 call 0x004608A0
        c.eax = R32(c.eax);  // 006518EE mov eax, [eax]
    }
    c.edx = R32(0x8C9F20u);  // 006518F0 mov edx, [0x008C9F20]
    W32(c.eax + 0xCu, c.edx);  // 006518F6 mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 006518F9 mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 006518FF lea eax, [esp+0x18]
    c.edi = 0xA9C00901u;  // 00651903 mov edi, 0xA9C00901
    Push(c, c.eax);  // 00651908 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00651909 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 0065190F mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 00651913 mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x0065191C);  // 00651917 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0065191C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00651920 push ecx
    c.esi = c.eax;  // 00651921 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00651923 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00651927 push edx
    c.ecx = c.esi;  // 00651928 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0065192F);  // 0065192A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0065192F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00651936 jnz 0x00651953
        c.eax = c.esp + 0x18u;  // 00651938 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0065193C push eax
        c.ecx = c.esp + 0x14u;  // 0065193D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00651941 push ecx
        c.ecx = c.esi;  // 00651942 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00651944 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 00651948 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00651951);  // 0065194C call 0x004608A0
        c.eax = R32(c.eax);  // 00651951 mov eax, [eax]
    }
    c.edx = R32(0x8C9F2Cu);  // 00651953 mov edx, [0x008C9F2C]
    W32(c.eax + 0xCu, c.edx);  // 00651959 mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 0065195C mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 00651962 lea eax, [esp+0x18]
    c.edi = 0xAD4E0189u;  // 00651966 mov edi, 0xAD4E0189
    Push(c, c.eax);  // 0065196B push eax
    c.ecx = c.ecx + 0x19Cu;  // 0065196C add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 00651972 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 00651976 mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x0065197F);  // 0065197A call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0065197F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00651983 push ecx
    c.esi = c.eax;  // 00651984 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00651986 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0065198A push edx
    c.ecx = c.esi;  // 0065198B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00651992);  // 0065198D call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00651992 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00651999 jnz 0x006519C7
        c.eax = c.esp + 0x18u;  // 0065199B lea eax, [esp+0x18]
        Push(c, c.eax);  // 0065199F push eax
        c.ecx = c.esp + 0x14u;  // 006519A0 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 006519A4 push ecx
        c.ecx = c.esi;  // 006519A5 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 006519A7 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 006519AB mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x006519B4);  // 006519AF call 0x004608A0
        c.eax = R32(c.eax);  // 006519B4 mov eax, [eax]
        c.edx = R32(0x8C9F38u);  // 006519B6 mov edx, [0x008C9F38]
        c.edi = Pop(c);  // 006519BC pop edi
        c.esi = Pop(c);  // 006519BD pop esi
        c.ebp = Pop(c);  // 006519BE pop ebp
        W32(c.eax + 0xCu, c.edx);  // 006519BF mov [eax+0x0C], edx
        c.ebx = Pop(c);  // 006519C2 pop ebx
        c.esp = c.esp + 0x10u;  // 006519C3 add esp, 0x10
        return Ret(c);  // 006519C6 ret
    }
    c.ecx = R32(0x8C9F38u);  // 006519C7 mov ecx, [0x008C9F38]
    c.edi = Pop(c);  // 006519CD pop edi
    c.esi = Pop(c);  // 006519CE pop esi
    c.ebp = Pop(c);  // 006519CF pop ebp
    W32(c.eax + 0xCu, c.ecx);  // 006519D0 mov [eax+0x0C], ecx
    c.ebx = Pop(c);  // 006519D3 pop ebx
    c.esp = c.esp + 0x10u;  // 006519D4 add esp, 0x10
    return Ret(c);  // 006519D7 ret
}

// BroLvl_pianlupo_RegisterAnimSetA_6519E0 (006519E0): calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2 (the same code as BroLvl_pianlupo_RegisterAnimSetA, 0x006515A0, of PIANLUPO) (the same code as BroLvl_pianlupo_RegisterAnimSetA, 0x006519E0, of PIANLUPO) (the same code as BroLvl_pianlupo_RegisterAnimSetA, 0x006517C0, of PIANLUPO)
void BroLvl_pianlupo_RegisterAnimSetA_6519E0(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 006519E0 sub esp, 0x10
    c.ecx = R32(0x921F04u);  // 006519E3 mov ecx, [0x00921F04]
    Push(c, c.ebx);  // 006519E9 push ebx
    Push(c, c.ebp);  // 006519EA push ebp
    Push(c, c.esi);  // 006519EB push esi
    Push(c, c.edi);  // 006519EC push edi
    c.eax = c.esp + 0x10u;  // 006519ED lea eax, [esp+0x10]
    c.edi = 0x66022405u;  // 006519F1 mov edi, 0x66022405
    c.ebx = 0x292078F0u;  // 006519F6 mov ebx, 0x292078F0
    Push(c, c.eax);  // 006519FB push eax
    c.ecx = c.ecx + 0x19Cu;  // 006519FC add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.edi);  // 00651A02 mov [esp+0x1C], edi
    W32(c.esp + 0x14u, c.ebx);  // 00651A06 mov [esp+0x14], ebx
    CallAt(c, 0x004641E0, 0x00651A0F);  // 00651A0A call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 00651A0F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00651A13 push ecx
    c.esi = c.eax;  // 00651A14 mov esi, eax
    c.edx = c.esp + 0x14u;  // 00651A16 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00651A1A push edx
    c.ecx = c.esi;  // 00651A1B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00651A22);  // 00651A1D call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 00651A22 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 00651A26 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 00651A29 xor ebp, ebp
    if (c.eax == c.ecx) {  // 00651A2D jnz 0x00651A4A
        c.eax = c.esp + 0x18u;  // 00651A2F lea eax, [esp+0x18]
        Push(c, c.eax);  // 00651A33 push eax
        c.ecx = c.esp + 0x14u;  // 00651A34 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00651A38 push ecx
        c.ecx = c.esi;  // 00651A39 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00651A3B mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 00651A3F mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00651A48);  // 00651A43 call 0x004608A0
        c.eax = R32(c.eax);  // 00651A48 mov eax, [eax]
    }
    c.edx = R32(0x8C9ED8u);  // 00651A4A mov edx, [0x008C9ED8]
    W32(c.eax + 0xCu, c.edx);  // 00651A50 mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 00651A53 mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 00651A59 lea eax, [esp+0x18]
    c.edi = 0x207BEC9Au;  // 00651A5D mov edi, 0x207BEC9A
    Push(c, c.eax);  // 00651A62 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00651A63 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 00651A69 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 00651A6D mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x00651A76);  // 00651A71 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00651A76 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00651A7A push ecx
    c.esi = c.eax;  // 00651A7B mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00651A7D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00651A81 push edx
    c.ecx = c.esi;  // 00651A82 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00651A89);  // 00651A84 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00651A89 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00651A90 jnz 0x00651AAD
        c.eax = c.esp + 0x18u;  // 00651A92 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00651A96 push eax
        c.ecx = c.esp + 0x14u;  // 00651A97 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00651A9B push ecx
        c.ecx = c.esi;  // 00651A9C mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00651A9E mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 00651AA2 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00651AAB);  // 00651AA6 call 0x004608A0
        c.eax = R32(c.eax);  // 00651AAB mov eax, [eax]
    }
    c.edx = R32(0x8C9EF0u);  // 00651AAD mov edx, [0x008C9EF0]
    W32(c.eax + 0xCu, c.edx);  // 00651AB3 mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 00651AB6 mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 00651ABC lea eax, [esp+0x18]
    c.edi = 0x7103DEA5u;  // 00651AC0 mov edi, 0x7103DEA5
    Push(c, c.eax);  // 00651AC5 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00651AC6 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 00651ACC mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 00651AD0 mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x00651AD9);  // 00651AD4 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00651AD9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00651ADD push ecx
    c.esi = c.eax;  // 00651ADE mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00651AE0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00651AE4 push edx
    c.ecx = c.esi;  // 00651AE5 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00651AEC);  // 00651AE7 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00651AEC mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00651AF3 jnz 0x00651B10
        c.eax = c.esp + 0x18u;  // 00651AF5 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00651AF9 push eax
        c.ecx = c.esp + 0x14u;  // 00651AFA lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00651AFE push ecx
        c.ecx = c.esi;  // 00651AFF mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00651B01 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 00651B05 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00651B0E);  // 00651B09 call 0x004608A0
        c.eax = R32(c.eax);  // 00651B0E mov eax, [eax]
    }
    c.edx = R32(0x8C9EFCu);  // 00651B10 mov edx, [0x008C9EFC]
    W32(c.eax + 0xCu, c.edx);  // 00651B16 mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 00651B19 mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 00651B1F lea eax, [esp+0x18]
    c.edi = 0xDF3DBDCBu;  // 00651B23 mov edi, 0xDF3DBDCB
    Push(c, c.eax);  // 00651B28 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00651B29 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 00651B2F mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 00651B33 mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x00651B3C);  // 00651B37 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00651B3C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00651B40 push ecx
    c.esi = c.eax;  // 00651B41 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00651B43 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00651B47 push edx
    c.ecx = c.esi;  // 00651B48 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00651B4F);  // 00651B4A call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00651B4F mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00651B56 jnz 0x00651B73
        c.eax = c.esp + 0x18u;  // 00651B58 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00651B5C push eax
        c.ecx = c.esp + 0x14u;  // 00651B5D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00651B61 push ecx
        c.ecx = c.esi;  // 00651B62 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00651B64 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 00651B68 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00651B71);  // 00651B6C call 0x004608A0
        c.eax = R32(c.eax);  // 00651B71 mov eax, [eax]
    }
    c.edx = R32(0x8C9ECCu);  // 00651B73 mov edx, [0x008C9ECC]
    W32(c.eax + 0xCu, c.edx);  // 00651B79 mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 00651B7C mov ecx, [0x00921F04]
    c.eax = c.esp + 0x18u;  // 00651B82 lea eax, [esp+0x18]
    c.edi = 0xAD730821u;  // 00651B86 mov edi, 0xAD730821
    Push(c, c.eax);  // 00651B8B push eax
    c.ecx = c.ecx + 0x19Cu;  // 00651B8C add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 00651B92 mov [esp+0x14], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 00651B96 mov [esp+0x1C], ebx
    CallAt(c, 0x004641E0, 0x00651B9F);  // 00651B9A call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00651B9F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00651BA3 push ecx
    c.esi = c.eax;  // 00651BA4 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 00651BA6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00651BAA push edx
    c.ecx = c.esi;  // 00651BAB mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00651BB2);  // 00651BAD call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00651BB2 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00651BB9 jnz 0x00651BE7
        c.eax = c.esp + 0x18u;  // 00651BBB lea eax, [esp+0x18]
        Push(c, c.eax);  // 00651BBF push eax
        c.ecx = c.esp + 0x14u;  // 00651BC0 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00651BC4 push ecx
        c.ecx = c.esi;  // 00651BC5 mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 00651BC7 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.ebp);  // 00651BCB mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00651BD4);  // 00651BCF call 0x004608A0
        c.eax = R32(c.eax);  // 00651BD4 mov eax, [eax]
        c.edx = R32(0x8C9EE4u);  // 00651BD6 mov edx, [0x008C9EE4]
        c.edi = Pop(c);  // 00651BDC pop edi
        c.esi = Pop(c);  // 00651BDD pop esi
        c.ebp = Pop(c);  // 00651BDE pop ebp
        W32(c.eax + 0xCu, c.edx);  // 00651BDF mov [eax+0x0C], edx
        c.ebx = Pop(c);  // 00651BE2 pop ebx
        c.esp = c.esp + 0x10u;  // 00651BE3 add esp, 0x10
        return Ret(c);  // 00651BE6 ret
    }
    c.ecx = R32(0x8C9EE4u);  // 00651BE7 mov ecx, [0x008C9EE4]
    c.edi = Pop(c);  // 00651BED pop edi
    c.esi = Pop(c);  // 00651BEE pop esi
    c.ebp = Pop(c);  // 00651BEF pop ebp
    W32(c.eax + 0xCu, c.ecx);  // 00651BF0 mov [eax+0x0C], ecx
    c.ebx = Pop(c);  // 00651BF3 pop ebx
    c.esp = c.esp + 0x10u;  // 00651BF4 add esp, 0x10
    return Ret(c);  // 00651BF7 ret
}

// BroLvl_pianlupo_RegisterKey651C00 (00651C00): keys of the level's map found or inserted; calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2 (the same code as BroLvl_gela_RegisterKey5EC540, 0x005EC540, of GELA)
void BroLvl_pianlupo_RegisterKey651C00(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00651C00 sub esp, 0x10
    c.ecx = R32(0x921F04u);  // 00651C03 mov ecx, [0x00921F04]
    Push(c, c.esi);  // 00651C09 push esi
    c.eax = c.esp + 0x4u;  // 00651C0A lea eax, [esp+0x04]
    Push(c, c.eax);  // 00651C0E push eax
    c.ecx = c.ecx + 0x19Cu;  // 00651C0F add ecx, 0x19C
    W32(c.esp + 0x10u, 0x8083B2D0u);  // 00651C15 mov dword ptr [esp+0x10], 0x8083B2D0
    W32(c.esp + 0x8u, 0xC54429A9u);  // 00651C1D mov dword ptr [esp+0x08], 0xC54429A9
    CallAt(c, 0x004641E0, 0x00651C2A);  // 00651C25 call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 00651C2A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00651C2E push ecx
    c.esi = c.eax;  // 00651C2F mov esi, eax
    c.edx = c.esp + 0x8u;  // 00651C31 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00651C35 push edx
    c.ecx = c.esi;  // 00651C36 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00651C3D);  // 00651C38 call 0x0045E6D0
    c.eax = R32(c.esp + 0x4u);  // 00651C3D mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00651C44 jnz 0x00651C69
        c.eax = c.esp + 0xCu;  // 00651C46 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 00651C4A push eax
        c.ecx = c.esp + 0x8u;  // 00651C4B lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00651C4F push ecx
        c.ecx = c.esi;  // 00651C50 mov ecx, esi
        W32(c.esp + 0x14u, 0x8083B2D0u);  // 00651C52 mov dword ptr [esp+0x14], 0x8083B2D0
        W32(c.esp + 0x18u, 0x0u);  // 00651C5A mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x00651C67);  // 00651C62 call 0x004608A0
        c.eax = R32(c.eax);  // 00651C67 mov eax, [eax]
    }
    c.edx = R32(0x8CA040u);  // 00651C69 mov edx, [0x008CA040]
    W32(c.eax + 0xCu, c.edx);  // 00651C6F mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 00651C72 mov ecx, [0x00921F04]
    c.eax = c.esp + 0xCu;  // 00651C78 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00651C7C push eax
    c.ecx = c.ecx + 0x19Cu;  // 00651C7D add ecx, 0x19C
    W32(c.esp + 0x8u, 0x7111D4Fu);  // 00651C83 mov dword ptr [esp+0x08], 0x7111D4F
    W32(c.esp + 0x10u, 0xC54429A9u);  // 00651C8B mov dword ptr [esp+0x10], 0xC54429A9
    CallAt(c, 0x004641E0, 0x00651C98);  // 00651C93 call 0x004641E0
    c.ecx = c.esp + 0x4u;  // 00651C98 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00651C9C push ecx
    c.esi = c.eax;  // 00651C9D mov esi, eax
    c.edx = c.esp + 0x10u;  // 00651C9F lea edx, [esp+0x10]
    Push(c, c.edx);  // 00651CA3 push edx
    c.ecx = c.esi;  // 00651CA4 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00651CAB);  // 00651CA6 call 0x0045E6D0
    c.eax = R32(c.esp + 0xCu);  // 00651CAB mov eax, [esp+0x0C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00651CB2 jnz 0x00651CE5
        c.eax = c.esp + 0xCu;  // 00651CB4 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 00651CB8 push eax
        c.ecx = c.esp + 0x8u;  // 00651CB9 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00651CBD push ecx
        c.ecx = c.esi;  // 00651CBE mov ecx, esi
        W32(c.esp + 0x14u, 0x7111D4Fu);  // 00651CC0 mov dword ptr [esp+0x14], 0x7111D4F
        W32(c.esp + 0x18u, 0x0u);  // 00651CC8 mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x00651CD5);  // 00651CD0 call 0x004608A0
        c.eax = R32(c.eax);  // 00651CD5 mov eax, [eax]
        c.edx = R32(0x8C9FD4u);  // 00651CD7 mov edx, [0x008C9FD4]
        W32(c.eax + 0xCu, c.edx);  // 00651CDD mov [eax+0x0C], edx
        c.esi = Pop(c);  // 00651CE0 pop esi
        c.esp = c.esp + 0x10u;  // 00651CE1 add esp, 0x10
        return Ret(c);  // 00651CE4 ret
    }
    c.ecx = R32(0x8C9FD4u);  // 00651CE5 mov ecx, [0x008C9FD4]
    W32(c.eax + 0xCu, c.ecx);  // 00651CEB mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 00651CEE pop esi
    c.esp = c.esp + 0x10u;  // 00651CEF add esp, 0x10
    return Ret(c);  // 00651CF2 ret
}

// BroLvl_pianlupo_RegisterKey651D00 (00651D00): keys of the level's map found or inserted; calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2 (the same code as BroLvl_gela_RegisterKey5EC540, 0x005EC540, of GELA)
void BroLvl_pianlupo_RegisterKey651D00(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00651D00 sub esp, 0x10
    c.ecx = R32(0x921F04u);  // 00651D03 mov ecx, [0x00921F04]
    Push(c, c.esi);  // 00651D09 push esi
    c.eax = c.esp + 0x4u;  // 00651D0A lea eax, [esp+0x04]
    Push(c, c.eax);  // 00651D0E push eax
    c.ecx = c.ecx + 0x19Cu;  // 00651D0F add ecx, 0x19C
    W32(c.esp + 0x10u, 0x666DCD2u);  // 00651D15 mov dword ptr [esp+0x10], 0x666DCD2
    W32(c.esp + 0x8u, 0xCE66BCD9u);  // 00651D1D mov dword ptr [esp+0x08], 0xCE66BCD9
    CallAt(c, 0x004641E0, 0x00651D2A);  // 00651D25 call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 00651D2A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00651D2E push ecx
    c.esi = c.eax;  // 00651D2F mov esi, eax
    c.edx = c.esp + 0x8u;  // 00651D31 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00651D35 push edx
    c.ecx = c.esi;  // 00651D36 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00651D3D);  // 00651D38 call 0x0045E6D0
    c.eax = R32(c.esp + 0x4u);  // 00651D3D mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00651D44 jnz 0x00651D69
        c.eax = c.esp + 0xCu;  // 00651D46 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 00651D4A push eax
        c.ecx = c.esp + 0x8u;  // 00651D4B lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00651D4F push ecx
        c.ecx = c.esi;  // 00651D50 mov ecx, esi
        W32(c.esp + 0x14u, 0x666DCD2u);  // 00651D52 mov dword ptr [esp+0x14], 0x666DCD2
        W32(c.esp + 0x18u, 0x0u);  // 00651D5A mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x00651D67);  // 00651D62 call 0x004608A0
        c.eax = R32(c.eax);  // 00651D67 mov eax, [eax]
    }
    c.edx = R32(0x8C9F68u);  // 00651D69 mov edx, [0x008C9F68]
    W32(c.eax + 0xCu, c.edx);  // 00651D6F mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 00651D72 mov ecx, [0x00921F04]
    c.eax = c.esp + 0xCu;  // 00651D78 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00651D7C push eax
    c.ecx = c.ecx + 0x19Cu;  // 00651D7D add ecx, 0x19C
    W32(c.esp + 0x8u, 0x351DE5u);  // 00651D83 mov dword ptr [esp+0x08], 0x351DE5
    W32(c.esp + 0x10u, 0xCE66BCD9u);  // 00651D8B mov dword ptr [esp+0x10], 0xCE66BCD9
    CallAt(c, 0x004641E0, 0x00651D98);  // 00651D93 call 0x004641E0
    c.ecx = c.esp + 0x4u;  // 00651D98 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00651D9C push ecx
    c.esi = c.eax;  // 00651D9D mov esi, eax
    c.edx = c.esp + 0x10u;  // 00651D9F lea edx, [esp+0x10]
    Push(c, c.edx);  // 00651DA3 push edx
    c.ecx = c.esi;  // 00651DA4 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00651DAB);  // 00651DA6 call 0x0045E6D0
    c.eax = R32(c.esp + 0xCu);  // 00651DAB mov eax, [esp+0x0C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00651DB2 jnz 0x00651DE5
        c.eax = c.esp + 0xCu;  // 00651DB4 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 00651DB8 push eax
        c.ecx = c.esp + 0x8u;  // 00651DB9 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00651DBD push ecx
        c.ecx = c.esi;  // 00651DBE mov ecx, esi
        W32(c.esp + 0x14u, 0x351DE5u);  // 00651DC0 mov dword ptr [esp+0x14], 0x351DE5
        W32(c.esp + 0x18u, 0x0u);  // 00651DC8 mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x00651DD5);  // 00651DD0 call 0x004608A0
        c.eax = R32(c.eax);  // 00651DD5 mov eax, [eax]
        c.edx = R32(0x8C9F74u);  // 00651DD7 mov edx, [0x008C9F74]
        W32(c.eax + 0xCu, c.edx);  // 00651DDD mov [eax+0x0C], edx
        c.esi = Pop(c);  // 00651DE0 pop esi
        c.esp = c.esp + 0x10u;  // 00651DE1 add esp, 0x10
        return Ret(c);  // 00651DE4 ret
    }
    c.ecx = R32(0x8C9F74u);  // 00651DE5 mov ecx, [0x008C9F74]
    W32(c.eax + 0xCu, c.ecx);  // 00651DEB mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 00651DEE pop esi
    c.esp = c.esp + 0x10u;  // 00651DEF add esp, 0x10
    return Ret(c);  // 00651DF2 ret
}

// BroLvl_pianlupo_RegisterKey651E00 (00651E00): keys of the level's map found or inserted; calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2 (the same code as BroLvl_gela_RegisterKey5EC540, 0x005EC540, of GELA)
void BroLvl_pianlupo_RegisterKey651E00(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00651E00 sub esp, 0x10
    c.ecx = R32(0x921F04u);  // 00651E03 mov ecx, [0x00921F04]
    Push(c, c.esi);  // 00651E09 push esi
    c.eax = c.esp + 0x4u;  // 00651E0A lea eax, [esp+0x04]
    Push(c, c.eax);  // 00651E0E push eax
    c.ecx = c.ecx + 0x19Cu;  // 00651E0F add ecx, 0x19C
    W32(c.esp + 0x10u, 0x7111D4Fu);  // 00651E15 mov dword ptr [esp+0x10], 0x7111D4F
    W32(c.esp + 0x8u, 0xDC26914Eu);  // 00651E1D mov dword ptr [esp+0x08], 0xDC26914E
    CallAt(c, 0x004641E0, 0x00651E2A);  // 00651E25 call 0x004641E0
    c.ecx = c.esp + 0xCu;  // 00651E2A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00651E2E push ecx
    c.esi = c.eax;  // 00651E2F mov esi, eax
    c.edx = c.esp + 0x8u;  // 00651E31 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00651E35 push edx
    c.ecx = c.esi;  // 00651E36 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00651E3D);  // 00651E38 call 0x0045E6D0
    c.eax = R32(c.esp + 0x4u);  // 00651E3D mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00651E44 jnz 0x00651E69
        c.eax = c.esp + 0xCu;  // 00651E46 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 00651E4A push eax
        c.ecx = c.esp + 0x8u;  // 00651E4B lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00651E4F push ecx
        c.ecx = c.esi;  // 00651E50 mov ecx, esi
        W32(c.esp + 0x14u, 0x7111D4Fu);  // 00651E52 mov dword ptr [esp+0x14], 0x7111D4F
        W32(c.esp + 0x18u, 0x0u);  // 00651E5A mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x00651E67);  // 00651E62 call 0x004608A0
        c.eax = R32(c.eax);  // 00651E67 mov eax, [eax]
    }
    c.edx = R32(0x8C9FE0u);  // 00651E69 mov edx, [0x008C9FE0]
    W32(c.eax + 0xCu, c.edx);  // 00651E6F mov [eax+0x0C], edx
    c.ecx = R32(0x921F04u);  // 00651E72 mov ecx, [0x00921F04]
    c.eax = c.esp + 0xCu;  // 00651E78 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00651E7C push eax
    c.ecx = c.ecx + 0x19Cu;  // 00651E7D add ecx, 0x19C
    W32(c.esp + 0x8u, 0x9BC993AAu);  // 00651E83 mov dword ptr [esp+0x08], 0x9BC993AA
    W32(c.esp + 0x10u, 0xDC26914Eu);  // 00651E8B mov dword ptr [esp+0x10], 0xDC26914E
    CallAt(c, 0x004641E0, 0x00651E98);  // 00651E93 call 0x004641E0
    c.ecx = c.esp + 0x4u;  // 00651E98 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00651E9C push ecx
    c.esi = c.eax;  // 00651E9D mov esi, eax
    c.edx = c.esp + 0x10u;  // 00651E9F lea edx, [esp+0x10]
    Push(c, c.edx);  // 00651EA3 push edx
    c.ecx = c.esi;  // 00651EA4 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00651EAB);  // 00651EA6 call 0x0045E6D0
    c.eax = R32(c.esp + 0xCu);  // 00651EAB mov eax, [esp+0x0C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00651EB2 jnz 0x00651EE5
        c.eax = c.esp + 0xCu;  // 00651EB4 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 00651EB8 push eax
        c.ecx = c.esp + 0x8u;  // 00651EB9 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00651EBD push ecx
        c.ecx = c.esi;  // 00651EBE mov ecx, esi
        W32(c.esp + 0x14u, 0x9BC993AAu);  // 00651EC0 mov dword ptr [esp+0x14], 0x9BC993AA
        W32(c.esp + 0x18u, 0x0u);  // 00651EC8 mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x00651ED5);  // 00651ED0 call 0x004608A0
        c.eax = R32(c.eax);  // 00651ED5 mov eax, [eax]
        c.edx = R32(0x8C9FECu);  // 00651ED7 mov edx, [0x008C9FEC]
        W32(c.eax + 0xCu, c.edx);  // 00651EDD mov [eax+0x0C], edx
        c.esi = Pop(c);  // 00651EE0 pop esi
        c.esp = c.esp + 0x10u;  // 00651EE1 add esp, 0x10
        return Ret(c);  // 00651EE4 ret
    }
    c.ecx = R32(0x8C9FECu);  // 00651EE5 mov ecx, [0x008C9FEC]
    W32(c.eax + 0xCu, c.ecx);  // 00651EEB mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 00651EEE pop esi
    c.esp = c.esp + 0x10u;  // 00651EEF add esp, 0x10
    return Ret(c);  // 00651EF2 ret
}

// BroLvl_pianlupo_RegisterHalftrackGunnerAnims (00652360): the oran_halftrack_gunner anim set stored and its keys registered; the texts oran_halftrack_gunner; calls StringMap_Index_PROLOGUE_461120, ScriptString_SetText, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2 (the same code as BroLvl_tunisia_RegisterHalftrackGunnerAnims, 0x004E4DD0, of TUNISIA)
void BroLvl_pianlupo_RegisterHalftrackGunnerAnims(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00652360 sub esp, 0x10
    c.ecx = R32(0x921F04u);  // 00652363 mov ecx, [0x00921F04]
    Push(c, c.ebx);  // 00652369 push ebx
    Push(c, c.esi);  // 0065236A push esi
    Push(c, c.edi);  // 0065236B push edi
    Push(c, 0x80E500u);  // 0065236C push 0x80E500
    c.eax = c.esp + 0x10u;  // 00652371 lea eax, [esp+0x10]
    c.edi = 0xB8759791u;  // 00652375 mov edi, 0xB8759791
    Push(c, c.eax);  // 0065237A push eax
    c.ecx = c.ecx + 0x238u;  // 0065237B add ecx, 0x238
    W32(c.esp + 0x14u, c.edi);  // 00652381 mov [esp+0x14], edi
    CallAt(c, 0x00461120, 0x0065238A);  // 00652385 call 0x00461120
    c.ecx = c.eax;  // 0065238A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00652391);  // 0065238C call 0x0011DD20
    c.ecx = c.esp + 0xCu;  // 00652391 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00652395 push ecx
    c.ecx = R32(0x921F04u);  // 00652396 mov ecx, [0x00921F04]
    c.ebx = 0x94CFE0D8u;  // 0065239C mov ebx, 0x94CFE0D8
    c.ecx = c.ecx + 0x19Cu;  // 006523A1 add ecx, 0x19C
    W32(c.esp + 0x18u, c.ebx);  // 006523A7 mov [esp+0x18], ebx
    W32(c.esp + 0x10u, c.edi);  // 006523AB mov [esp+0x10], edi
    CallAt(c, 0x004641E0, 0x006523B4);  // 006523AF call 0x004641E0
    c.esi = c.eax;  // 006523B4 mov esi, eax
    c.edx = c.esp + 0x14u;  // 006523B6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006523BA push edx
    c.eax = c.esp + 0x10u;  // 006523BB lea eax, [esp+0x10]
    Push(c, c.eax);  // 006523BF push eax
    c.ecx = c.esi;  // 006523C0 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x006523C7);  // 006523C2 call 0x0045E6D0
    c.eax = R32(c.esp + 0xCu);  // 006523C7 mov eax, [esp+0x0C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 006523CE jnz 0x006523EF
        c.ecx = c.esp + 0x14u;  // 006523D0 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 006523D4 push ecx
        c.edx = c.esp + 0x10u;  // 006523D5 lea edx, [esp+0x10]
        Push(c, c.edx);  // 006523D9 push edx
        c.ecx = c.esi;  // 006523DA mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 006523DC mov [esp+0x1C], ebx
        W32(c.esp + 0x20u, 0x0u);  // 006523E0 mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x004608A0, 0x006523ED);  // 006523E8 call 0x004608A0
        c.eax = R32(c.eax);  // 006523ED mov eax, [eax]
    }
    c.ecx = R32(0x8CA1D8u);  // 006523EF mov ecx, [0x008CA1D8]
    W32(c.eax + 0xCu, c.ecx);  // 006523F5 mov [eax+0x0C], ecx
    c.ecx = R32(0x921F04u);  // 006523F8 mov ecx, [0x00921F04]
    c.edx = c.esp + 0x14u;  // 006523FE lea edx, [esp+0x14]
    c.ebx = 0x66022405u;  // 00652402 mov ebx, 0x66022405
    Push(c, c.edx);  // 00652407 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00652408 add ecx, 0x19C
    W32(c.esp + 0x10u, c.ebx);  // 0065240E mov [esp+0x10], ebx
    W32(c.esp + 0x18u, c.edi);  // 00652412 mov [esp+0x18], edi
    CallAt(c, 0x004641E0, 0x0065241B);  // 00652416 call 0x004641E0
    c.esi = c.eax;  // 0065241B mov esi, eax
    c.eax = c.esp + 0xCu;  // 0065241D lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00652421 push eax
    c.ecx = c.esp + 0x18u;  // 00652422 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00652426 push ecx
    c.ecx = c.esi;  // 00652427 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0065242E);  // 00652429 call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 0065242E mov eax, [esp+0x14]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00652435 jnz 0x00652456
        c.edx = c.esp + 0x14u;  // 00652437 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0065243B push edx
        c.eax = c.esp + 0x10u;  // 0065243C lea eax, [esp+0x10]
        Push(c, c.eax);  // 00652440 push eax
        c.ecx = c.esi;  // 00652441 mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 00652443 mov [esp+0x1C], ebx
        W32(c.esp + 0x20u, 0x0u);  // 00652447 mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x004608A0, 0x00652454);  // 0065244F call 0x004608A0
        c.eax = R32(c.eax);  // 00652454 mov eax, [eax]
    }
    c.ecx = R32(0x8CA1CCu);  // 00652456 mov ecx, [0x008CA1CC]
    W32(c.eax + 0xCu, c.ecx);  // 0065245C mov [eax+0x0C], ecx
    c.ecx = R32(0x921F04u);  // 0065245F mov ecx, [0x00921F04]
    c.edx = c.esp + 0x14u;  // 00652465 lea edx, [esp+0x14]
    c.ebx = 0x671D0A9Bu;  // 00652469 mov ebx, 0x671D0A9B
    Push(c, c.edx);  // 0065246E push edx
    c.ecx = c.ecx + 0x19Cu;  // 0065246F add ecx, 0x19C
    W32(c.esp + 0x10u, c.ebx);  // 00652475 mov [esp+0x10], ebx
    W32(c.esp + 0x18u, c.edi);  // 00652479 mov [esp+0x18], edi
    CallAt(c, 0x004641E0, 0x00652482);  // 0065247D call 0x004641E0
    c.esi = c.eax;  // 00652482 mov esi, eax
    c.eax = c.esp + 0xCu;  // 00652484 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00652488 push eax
    c.ecx = c.esp + 0x18u;  // 00652489 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0065248D push ecx
    c.ecx = c.esi;  // 0065248E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00652495);  // 00652490 call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 00652495 mov eax, [esp+0x14]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0065249C jnz 0x006524CD
        c.edx = c.esp + 0x14u;  // 0065249E lea edx, [esp+0x14]
        Push(c, c.edx);  // 006524A2 push edx
        c.eax = c.esp + 0x10u;  // 006524A3 lea eax, [esp+0x10]
        Push(c, c.eax);  // 006524A7 push eax
        c.ecx = c.esi;  // 006524A8 mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 006524AA mov [esp+0x1C], ebx
        W32(c.esp + 0x20u, 0x0u);  // 006524AE mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x004608A0, 0x006524BB);  // 006524B6 call 0x004608A0
        c.eax = R32(c.eax);  // 006524BB mov eax, [eax]
        c.ecx = R32(0x8CA1C0u);  // 006524BD mov ecx, [0x008CA1C0]
        c.edi = Pop(c);  // 006524C3 pop edi
        c.esi = Pop(c);  // 006524C4 pop esi
        W32(c.eax + 0xCu, c.ecx);  // 006524C5 mov [eax+0x0C], ecx
        c.ebx = Pop(c);  // 006524C8 pop ebx
        c.esp = c.esp + 0x10u;  // 006524C9 add esp, 0x10
        return Ret(c);  // 006524CC ret
    }
    c.edx = R32(0x8CA1C0u);  // 006524CD mov edx, [0x008CA1C0]
    c.edi = Pop(c);  // 006524D3 pop edi
    c.esi = Pop(c);  // 006524D4 pop esi
    W32(c.eax + 0xCu, c.edx);  // 006524D5 mov [eax+0x0C], edx
    c.ebx = Pop(c);  // 006524D8 pop ebx
    c.esp = c.esp + 0x10u;  // 006524D9 add esp, 0x10
    return Ret(c);  // 006524DC ret
}

// BroLvl_pianlupo_RegisterWillyjeepAnims (00652900): calls StringMap_Index_PROLOGUE_461120 ("piano_lupo_willyjeep"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2 (the same code as BroLvl_pianlupo_RegisterWillyjeepAnims, 0x00652180, of PIANLUPO) (the same code as BroLvl_pianlupo_RegisterWillyjeepAnims, 0x00652900, of PIANLUPO) (the same code as BroLvl_pianlupo_RegisterWillyjeepAnims, 0x00652900, of PIANLUPO)
void BroLvl_pianlupo_RegisterWillyjeepAnims(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00652900 sub esp, 0x10
    c.ecx = R32(0x921F04u);  // 00652903 mov ecx, [0x00921F04]
    Push(c, c.ebx);  // 00652909 push ebx
    Push(c, c.ebp);  // 0065290A push ebp
    Push(c, c.esi);  // 0065290B push esi
    Push(c, c.edi);  // 0065290C push edi
    Push(c, 0x80E480u);  // 0065290D push 0x80E480
    c.eax = c.esp + 0x14u;  // 00652912 lea eax, [esp+0x14]
    c.edi = 0xC324C26u;  // 00652916 mov edi, 0xC324C26
    Push(c, c.eax);  // 0065291B push eax
    c.ecx = c.ecx + 0x238u;  // 0065291C add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 00652922 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x0065292B);  // 00652926 call 0x00461120
    c.ecx = c.eax;  // 0065292B mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00652932);  // 0065292D call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 00652932 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00652936 push ecx
    c.ecx = R32(0x921F04u);  // 00652937 mov ecx, [0x00921F04]
    c.ebx = 0xB30011DBu;  // 0065293D mov ebx, 0xB30011DB
    c.ecx = c.ecx + 0x19Cu;  // 00652942 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 00652948 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 0065294C mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x00652955);  // 00652950 call 0x004641E0
    c.esi = c.eax;  // 00652955 mov esi, eax
    c.edx = c.esp + 0x18u;  // 00652957 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0065295B push edx
    c.eax = c.esp + 0x14u;  // 0065295C lea eax, [esp+0x14]
    Push(c, c.eax);  // 00652960 push eax
    c.ecx = c.esi;  // 00652961 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00652968);  // 00652963 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 00652968 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 0065296C mov ecx, [esi+0x08]
    c.ebp = 0u;  // 0065296F xor ebp, ebp
    if (c.eax == c.ecx) {  // 00652973 jnz 0x00652990
        c.ecx = c.esp + 0x18u;  // 00652975 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00652979 push ecx
        c.edx = c.esp + 0x14u;  // 0065297A lea edx, [esp+0x14]
        Push(c, c.edx);  // 0065297E push edx
        c.ecx = c.esi;  // 0065297F mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00652981 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00652985 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0065298E);  // 00652989 call 0x004608A0
        c.eax = R32(c.eax);  // 0065298E mov eax, [eax]
    }
    c.ecx = R32(0x8C9E30u);  // 00652990 mov ecx, [0x008C9E30]
    W32(c.eax + 0xCu, c.ecx);  // 00652996 mov [eax+0x0C], ecx
    c.ecx = R32(0x921F04u);  // 00652999 mov ecx, [0x00921F04]
    c.edx = c.esp + 0x18u;  // 0065299F lea edx, [esp+0x18]
    c.ebx = 0x4D9C5D07u;  // 006529A3 mov ebx, 0x4D9C5D07
    Push(c, c.edx);  // 006529A8 push edx
    c.ecx = c.ecx + 0x19Cu;  // 006529A9 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 006529AF mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 006529B3 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x006529BC);  // 006529B7 call 0x004641E0
    c.esi = c.eax;  // 006529BC mov esi, eax
    c.eax = c.esp + 0x10u;  // 006529BE lea eax, [esp+0x10]
    Push(c, c.eax);  // 006529C2 push eax
    c.ecx = c.esp + 0x1Cu;  // 006529C3 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006529C7 push ecx
    c.ecx = c.esi;  // 006529C8 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x006529CF);  // 006529CA call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 006529CF mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 006529D6 jnz 0x006529F3
        c.edx = c.esp + 0x18u;  // 006529D8 lea edx, [esp+0x18]
        Push(c, c.edx);  // 006529DC push edx
        c.eax = c.esp + 0x14u;  // 006529DD lea eax, [esp+0x14]
        Push(c, c.eax);  // 006529E1 push eax
        c.ecx = c.esi;  // 006529E2 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 006529E4 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 006529E8 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x006529F1);  // 006529EC call 0x004608A0
        c.eax = R32(c.eax);  // 006529F1 mov eax, [eax]
    }
    c.ecx = R32(0x8C9E3Cu);  // 006529F3 mov ecx, [0x008C9E3C]
    W32(c.eax + 0xCu, c.ecx);  // 006529F9 mov [eax+0x0C], ecx
    c.ecx = R32(0x921F04u);  // 006529FC mov ecx, [0x00921F04]
    c.edx = c.esp + 0x18u;  // 00652A02 lea edx, [esp+0x18]
    c.ebx = 0xF36B76DEu;  // 00652A06 mov ebx, 0xF36B76DE
    Push(c, c.edx);  // 00652A0B push edx
    c.ecx = c.ecx + 0x19Cu;  // 00652A0C add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00652A12 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00652A16 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00652A1F);  // 00652A1A call 0x004641E0
    c.esi = c.eax;  // 00652A1F mov esi, eax
    c.eax = c.esp + 0x10u;  // 00652A21 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00652A25 push eax
    c.ecx = c.esp + 0x1Cu;  // 00652A26 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00652A2A push ecx
    c.ecx = c.esi;  // 00652A2B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00652A32);  // 00652A2D call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00652A32 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00652A39 jnz 0x00652A56
        c.edx = c.esp + 0x18u;  // 00652A3B lea edx, [esp+0x18]
        Push(c, c.edx);  // 00652A3F push edx
        c.eax = c.esp + 0x14u;  // 00652A40 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00652A44 push eax
        c.ecx = c.esi;  // 00652A45 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00652A47 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00652A4B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00652A54);  // 00652A4F call 0x004608A0
        c.eax = R32(c.eax);  // 00652A54 mov eax, [eax]
    }
    c.ecx = R32(0x8C9E18u);  // 00652A56 mov ecx, [0x008C9E18]
    W32(c.eax + 0xCu, c.ecx);  // 00652A5C mov [eax+0x0C], ecx
    c.ecx = R32(0x921F04u);  // 00652A5F mov ecx, [0x00921F04]
    c.edx = c.esp + 0x18u;  // 00652A65 lea edx, [esp+0x18]
    c.ebx = 0x4BCAA2BFu;  // 00652A69 mov ebx, 0x4BCAA2BF
    Push(c, c.edx);  // 00652A6E push edx
    c.ecx = c.ecx + 0x19Cu;  // 00652A6F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00652A75 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00652A79 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00652A82);  // 00652A7D call 0x004641E0
    c.esi = c.eax;  // 00652A82 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00652A84 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00652A88 push eax
    c.ecx = c.esp + 0x1Cu;  // 00652A89 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00652A8D push ecx
    c.ecx = c.esi;  // 00652A8E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00652A95);  // 00652A90 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00652A95 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00652A9C jnz 0x00652ACA
        c.edx = c.esp + 0x18u;  // 00652A9E lea edx, [esp+0x18]
        Push(c, c.edx);  // 00652AA2 push edx
        c.eax = c.esp + 0x14u;  // 00652AA3 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00652AA7 push eax
        c.ecx = c.esi;  // 00652AA8 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00652AAA mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00652AAE mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00652AB7);  // 00652AB2 call 0x004608A0
        c.eax = R32(c.eax);  // 00652AB7 mov eax, [eax]
        c.ecx = R32(0x8C9E24u);  // 00652AB9 mov ecx, [0x008C9E24]
        c.edi = Pop(c);  // 00652ABF pop edi
        c.esi = Pop(c);  // 00652AC0 pop esi
        c.ebp = Pop(c);  // 00652AC1 pop ebp
        W32(c.eax + 0xCu, c.ecx);  // 00652AC2 mov [eax+0x0C], ecx
        c.ebx = Pop(c);  // 00652AC5 pop ebx
        c.esp = c.esp + 0x10u;  // 00652AC6 add esp, 0x10
        return Ret(c);  // 00652AC9 ret
    }
    c.edx = R32(0x8C9E24u);  // 00652ACA mov edx, [0x008C9E24]
    c.edi = Pop(c);  // 00652AD0 pop edi
    c.esi = Pop(c);  // 00652AD1 pop esi
    c.ebp = Pop(c);  // 00652AD2 pop ebp
    W32(c.eax + 0xCu, c.edx);  // 00652AD3 mov [eax+0x0C], edx
    c.ebx = Pop(c);  // 00652AD6 pop ebx
    c.esp = c.esp + 0x10u;  // 00652AD7 add esp, 0x10
    return Ret(c);  // 00652ADA ret
}

// BroLvl_pianlupo_RegisterQuad50Anims (00653180): calls StringMap_Index_PROLOGUE_461120 ("piano_lupo_quad50"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2 (the same code as BroLvl_pianlupo_RegisterQuad50Anims, 0x006530D0, of PIANLUPO) (the same code as BroLvl_pianlupo_RegisterQuad50Anims, 0x00653180, of PIANLUPO) (the same code as BroLvl_pianlupo_RegisterQuad50Anims, 0x00653180, of PIANLUPO)
void BroLvl_pianlupo_RegisterQuad50Anims(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00653180 sub esp, 0x10
    c.ecx = R32(0x921F04u);  // 00653183 mov ecx, [0x00921F04]
    Push(c, c.esi);  // 00653189 push esi
    Push(c, 0x80E4A8u);  // 0065318A push 0x80E4A8
    c.eax = c.esp + 0x8u;  // 0065318F lea eax, [esp+0x08]
    c.esi = 0x68B04CCu;  // 00653193 mov esi, 0x68B04CC
    Push(c, c.eax);  // 00653198 push eax
    c.ecx = c.ecx + 0x238u;  // 00653199 add ecx, 0x238
    W32(c.esp + 0xCu, c.esi);  // 0065319F mov [esp+0x0C], esi
    CallAt(c, 0x00461120, 0x006531A8);  // 006531A3 call 0x00461120
    c.ecx = c.eax;  // 006531A8 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006531AF);  // 006531AA call 0x0011DD20
    c.ecx = c.esp + 0x4u;  // 006531AF lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 006531B3 push ecx
    c.ecx = R32(0x921F04u);  // 006531B4 mov ecx, [0x00921F04]
    c.ecx = c.ecx + 0x19Cu;  // 006531BA add ecx, 0x19C
    W32(c.esp + 0x10u, 0x195F9u);  // 006531C0 mov dword ptr [esp+0x10], 0x195F9
    W32(c.esp + 0x8u, c.esi);  // 006531C8 mov [esp+0x08], esi
    CallAt(c, 0x004641E0, 0x006531D1);  // 006531CC call 0x004641E0
    c.esi = c.eax;  // 006531D1 mov esi, eax
    c.edx = c.esp + 0xCu;  // 006531D3 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006531D7 push edx
    c.eax = c.esp + 0x8u;  // 006531D8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 006531DC push eax
    c.ecx = c.esi;  // 006531DD mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x006531E4);  // 006531DF call 0x0045E6D0
    c.eax = R32(c.esp + 0x4u);  // 006531E4 mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) {  // 006531EB jnz 0x0065321E
        c.ecx = c.esp + 0xCu;  // 006531ED lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 006531F1 push ecx
        c.edx = c.esp + 0x8u;  // 006531F2 lea edx, [esp+0x08]
        Push(c, c.edx);  // 006531F6 push edx
        c.ecx = c.esi;  // 006531F7 mov ecx, esi
        W32(c.esp + 0x14u, 0x195F9u);  // 006531F9 mov dword ptr [esp+0x14], 0x195F9
        W32(c.esp + 0x18u, 0x0u);  // 00653201 mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x0065320E);  // 00653209 call 0x004608A0
        c.eax = R32(c.eax);  // 0065320E mov eax, [eax]
        c.ecx = R32(0x8C9E0Cu);  // 00653210 mov ecx, [0x008C9E0C]
        W32(c.eax + 0xCu, c.ecx);  // 00653216 mov [eax+0x0C], ecx
        c.esi = Pop(c);  // 00653219 pop esi
        c.esp = c.esp + 0x10u;  // 0065321A add esp, 0x10
        return Ret(c);  // 0065321D ret
    }
    c.edx = R32(0x8C9E0Cu);  // 0065321E mov edx, [0x008C9E0C]
    W32(c.eax + 0xCu, c.edx);  // 00653224 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 00653227 pop esi
    c.esp = c.esp + 0x10u;  // 00653228 add esp, 0x10
    return Ret(c);  // 0065322B ret
}

// BroLvl_pianlupo_RegisterQuad50Anims_653230 (00653230): calls StringMap_Index_PROLOGUE_461120 ("piano_lupo_quad50"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2 (the same code as BroLvl_pianlupo_RegisterQuad50Anims, 0x006530D0, of PIANLUPO) (the same code as BroLvl_pianlupo_RegisterQuad50Anims, 0x00653230, of PIANLUPO) (the same code as BroLvl_pianlupo_RegisterQuad50Anims, 0x00653180, of PIANLUPO)
void BroLvl_pianlupo_RegisterQuad50Anims_653230(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00653230 sub esp, 0x10
    c.ecx = R32(0x921F04u);  // 00653233 mov ecx, [0x00921F04]
    Push(c, c.esi);  // 00653239 push esi
    Push(c, 0x80E43Cu);  // 0065323A push 0x80E43C
    c.eax = c.esp + 0x8u;  // 0065323F lea eax, [esp+0x08]
    c.esi = 0xCF1554D2u;  // 00653243 mov esi, 0xCF1554D2
    Push(c, c.eax);  // 00653248 push eax
    c.ecx = c.ecx + 0x238u;  // 00653249 add ecx, 0x238
    W32(c.esp + 0xCu, c.esi);  // 0065324F mov [esp+0x0C], esi
    CallAt(c, 0x00461120, 0x00653258);  // 00653253 call 0x00461120
    c.ecx = c.eax;  // 00653258 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0065325F);  // 0065325A call 0x0011DD20
    c.ecx = c.esp + 0x4u;  // 0065325F lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00653263 push ecx
    c.ecx = R32(0x921F04u);  // 00653264 mov ecx, [0x00921F04]
    c.ecx = c.ecx + 0x19Cu;  // 0065326A add ecx, 0x19C
    W32(c.esp + 0x10u, 0x671D0A9Bu);  // 00653270 mov dword ptr [esp+0x10], 0x671D0A9B
    W32(c.esp + 0x8u, c.esi);  // 00653278 mov [esp+0x08], esi
    CallAt(c, 0x004641E0, 0x00653281);  // 0065327C call 0x004641E0
    c.esi = c.eax;  // 00653281 mov esi, eax
    c.edx = c.esp + 0xCu;  // 00653283 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00653287 push edx
    c.eax = c.esp + 0x8u;  // 00653288 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0065328C push eax
    c.ecx = c.esi;  // 0065328D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00653294);  // 0065328F call 0x0045E6D0
    c.eax = R32(c.esp + 0x4u);  // 00653294 mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0065329B jnz 0x006532CE
        c.ecx = c.esp + 0xCu;  // 0065329D lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 006532A1 push ecx
        c.edx = c.esp + 0x8u;  // 006532A2 lea edx, [esp+0x08]
        Push(c, c.edx);  // 006532A6 push edx
        c.ecx = c.esi;  // 006532A7 mov ecx, esi
        W32(c.esp + 0x14u, 0x671D0A9Bu);  // 006532A9 mov dword ptr [esp+0x14], 0x671D0A9B
        W32(c.esp + 0x18u, 0x0u);  // 006532B1 mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x006532BE);  // 006532B9 call 0x004608A0
        c.eax = R32(c.eax);  // 006532BE mov eax, [eax]
        c.ecx = R32(0x8CA118u);  // 006532C0 mov ecx, [0x008CA118]
        W32(c.eax + 0xCu, c.ecx);  // 006532C6 mov [eax+0x0C], ecx
        c.esi = Pop(c);  // 006532C9 pop esi
        c.esp = c.esp + 0x10u;  // 006532CA add esp, 0x10
        return Ret(c);  // 006532CD ret
    }
    c.edx = R32(0x8CA118u);  // 006532CE mov edx, [0x008CA118]
    W32(c.eax + 0xCu, c.edx);  // 006532D4 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 006532D7 pop esi
    c.esp = c.esp + 0x10u;  // 006532D8 add esp, 0x10
    return Ret(c);  // 006532DB ret
}

// LevelScript_pianlupo_ModuleEntry (0065F680): the level module's entry: the engine's interface table (the second argument) called to register it, the script interface slots (0x922140) and the object callbacks set (Scr_SetObjectCallbacks), the level's functions stored in the table and the anim names (anim_main_*) registered (the same code as LevelScript_prologue_ModuleEntry, 0x004588D0, of PROLOGUE)
void LevelScript_pianlupo_ModuleEntry(X86Context& c) {
    Push(c, c.esi);  // 0065F680 push esi
    c.esi = R32(c.esp + 0xCu);  // 0065F681 mov esi, [esp+0x0C]
    CallAt(c, R32(c.esi + 0x90u), 0x0065F68B);  // 0065F685 call [esi+0x90]
    c.eax = R32(c.esp + 0x8u);  // 0065F68B mov eax, [esp+0x08]
    Push(c, 0x9Cu);  // 0065F68F push 0x9C
    W32(c.eax, 0x922140u);  // 0065F694 mov dword ptr [eax], 0x922140
    Push(c, 0xD1Cu);  // 0065F69A push 0xD1C
    W8(0x922164u, uint8_t(0x0u));  // 0065F69F mov byte ptr [0x00922164], 0x00
    CallAt(c, R32(c.esi), 0x0065F6A8);  // 0065F6A6 call [esi]
    Push(c, c.esi);  // 0065F6A8 push esi
    W32(0x922E70u, 0x634490u);  // 0065F6A9 mov dword ptr [0x00922E70], 0x634490
    CallAt(c, 0x0011F180, 0x0065F6B8);  // 0065F6B3 call 0x0011F180
    Push(c, c.esi);  // 0065F6B8 push esi
    CallAt(c, 0x0065A090, 0x0065F6BE);  // 0065F6B9 call 0x0065A090
    Push(c, 0x1DCCA0u);  // 0065F6BE push 0x1DCCA0
    Push(c, 0x83A884u);  // 0065F6C3 push 0x83A884
    W32(c.esi + 0x74u, 0x609CC0u);  // 0065F6C8 mov dword ptr [esi+0x74], 0x609CC0
    W32(c.esi + 0x58u, 0x60A100u);  // 0065F6CF mov dword ptr [esi+0x58], 0x60A100
    W32(c.esi + 0x5Cu, 0x609E70u);  // 0065F6D6 mov dword ptr [esi+0x5C], 0x609E70
    W32(c.esi + 0x60u, 0x60A010u);  // 0065F6DD mov dword ptr [esi+0x60], 0x60A010
    W32(c.esi + 0x54u, 0x609E80u);  // 0065F6E4 mov dword ptr [esi+0x54], 0x609E80
    W32(c.esi + 0x68u, 0x60A130u);  // 0065F6EB mov dword ptr [esi+0x68], 0x60A130
    W32(c.esi + 0x64u, 0x60A140u);  // 0065F6F2 mov dword ptr [esi+0x64], 0x60A140
    W32(c.esi + 0x6Cu, 0x60A150u);  // 0065F6F9 mov dword ptr [esi+0x6C], 0x60A150
    W32(c.esi + 0x70u, 0x609E60u);  // 0065F700 mov dword ptr [esi+0x70], 0x609E60
    W32(c.esi + 0x88u, 0x60A1A0u);  // 0065F707 mov dword ptr [esi+0x88], 0x60A1A0
    W32(c.esi + 0x8Cu, 0x65BB30u);  // 0065F711 mov dword ptr [esi+0x8C], 0x65BB30
    W32(c.esi + 0x84u, 0x1ACC10u);  // 0065F71B mov dword ptr [esi+0x84], 0x1ACC10
    W32(c.esi + 0x80u, 0x65B260u);  // 0065F725 mov dword ptr [esi+0x80], 0x65B260
    CallAt(c, R32(c.esi + 0x94u), 0x0065F735);  // 0065F72F call [esi+0x94]
    Push(c, 0x1DD850u);  // 0065F735 push 0x1DD850
    Push(c, 0x83A870u);  // 0065F73A push 0x83A870
    CallAt(c, R32(c.esi + 0x94u), 0x0065F745);  // 0065F73F call [esi+0x94]
    Push(c, 0x1DCCD0u);  // 0065F745 push 0x1DCCD0
    Push(c, 0x83A850u);  // 0065F74A push 0x83A850
    CallAt(c, R32(c.esi + 0x94u), 0x0065F755);  // 0065F74F call [esi+0x94]
    Push(c, 0x1DE940u);  // 0065F755 push 0x1DE940
    Push(c, 0x83A834u);  // 0065F75A push 0x83A834
    CallAt(c, R32(c.esi + 0x94u), 0x0065F765);  // 0065F75F call [esi+0x94]
    Push(c, 0x1D96D0u);  // 0065F765 push 0x1D96D0
    Push(c, 0x83A818u);  // 0065F76A push 0x83A818
    CallAt(c, R32(c.esi + 0x94u), 0x0065F775);  // 0065F76F call [esi+0x94]
    Push(c, 0x1DCCF0u);  // 0065F775 push 0x1DCCF0
    Push(c, 0x83A800u);  // 0065F77A push 0x83A800
    CallAt(c, R32(c.esi + 0x94u), 0x0065F785);  // 0065F77F call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0065F785 add esp, 0x40
    Push(c, 0x1DD870u);  // 0065F788 push 0x1DD870
    Push(c, 0x83A7E8u);  // 0065F78D push 0x83A7E8
    CallAt(c, R32(c.esi + 0x94u), 0x0065F798);  // 0065F792 call [esi+0x94]
    Push(c, 0x1DE960u);  // 0065F798 push 0x1DE960
    Push(c, 0x83A7D0u);  // 0065F79D push 0x83A7D0
    CallAt(c, R32(c.esi + 0x94u), 0x0065F7A8);  // 0065F7A2 call [esi+0x94]
    Push(c, 0x1DD890u);  // 0065F7A8 push 0x1DD890
    Push(c, 0x83A7B8u);  // 0065F7AD push 0x83A7B8
    CallAt(c, R32(c.esi + 0x94u), 0x0065F7B8);  // 0065F7B2 call [esi+0x94]
    Push(c, 0x1DD8B0u);  // 0065F7B8 push 0x1DD8B0
    Push(c, 0x83A7A0u);  // 0065F7BD push 0x83A7A0
    CallAt(c, R32(c.esi + 0x94u), 0x0065F7C8);  // 0065F7C2 call [esi+0x94]
    Push(c, 0x1D96F0u);  // 0065F7C8 push 0x1D96F0
    Push(c, 0x83A784u);  // 0065F7CD push 0x83A784
    CallAt(c, R32(c.esi + 0x94u), 0x0065F7D8);  // 0065F7D2 call [esi+0x94]
    Push(c, 0x1D9710u);  // 0065F7D8 push 0x1D9710
    Push(c, 0x83A768u);  // 0065F7DD push 0x83A768
    CallAt(c, R32(c.esi + 0x94u), 0x0065F7E8);  // 0065F7E2 call [esi+0x94]
    Push(c, 0x1D9730u);  // 0065F7E8 push 0x1D9730
    Push(c, 0x83A758u);  // 0065F7ED push 0x83A758
    CallAt(c, R32(c.esi + 0x94u), 0x0065F7F8);  // 0065F7F2 call [esi+0x94]
    Push(c, 0x1C79E0u);  // 0065F7F8 push 0x1C79E0
    Push(c, 0x83A738u);  // 0065F7FD push 0x83A738
    CallAt(c, R32(c.esi + 0x94u), 0x0065F808);  // 0065F802 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0065F808 add esp, 0x40
    Push(c, 0x1CDB10u);  // 0065F80B push 0x1CDB10
    Push(c, 0x83A728u);  // 0065F810 push 0x83A728
    CallAt(c, R32(c.esi + 0x94u), 0x0065F81B);  // 0065F815 call [esi+0x94]
    Push(c, 0x1E3DA0u);  // 0065F81B push 0x1E3DA0
    Push(c, 0x83A714u);  // 0065F820 push 0x83A714
    CallAt(c, R32(c.esi + 0x94u), 0x0065F82B);  // 0065F825 call [esi+0x94]
    Push(c, 0x1E3C60u);  // 0065F82B push 0x1E3C60
    Push(c, 0x83A704u);  // 0065F830 push 0x83A704
    CallAt(c, R32(c.esi + 0x94u), 0x0065F83B);  // 0065F835 call [esi+0x94]
    Push(c, 0x1DCD10u);  // 0065F83B push 0x1DCD10
    Push(c, 0x83A6F4u);  // 0065F840 push 0x83A6F4
    CallAt(c, R32(c.esi + 0x94u), 0x0065F84B);  // 0065F845 call [esi+0x94]
    Push(c, 0x1CDB30u);  // 0065F84B push 0x1CDB30
    Push(c, 0x83A6E0u);  // 0065F850 push 0x83A6E0
    CallAt(c, R32(c.esi + 0x94u), 0x0065F85B);  // 0065F855 call [esi+0x94]
    Push(c, 0x1C25F0u);  // 0065F85B push 0x1C25F0
    Push(c, 0x83A6C8u);  // 0065F860 push 0x83A6C8
    CallAt(c, R32(c.esi + 0x94u), 0x0065F86B);  // 0065F865 call [esi+0x94]
    Push(c, 0x1ACAC0u);  // 0065F86B push 0x1ACAC0
    Push(c, 0x83A6ACu);  // 0065F870 push 0x83A6AC
    CallAt(c, R32(c.esi + 0x94u), 0x0065F87B);  // 0065F875 call [esi+0x94]
    Push(c, 0x1C7A00u);  // 0065F87B push 0x1C7A00
    Push(c, 0x83A69Cu);  // 0065F880 push 0x83A69C
    CallAt(c, R32(c.esi + 0x94u), 0x0065F88B);  // 0065F885 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0065F88B add esp, 0x40
    Push(c, 0x1C7A40u);  // 0065F88E push 0x1C7A40
    Push(c, 0x7F8C78u);  // 0065F893 push 0x7F8C78
    CallAt(c, R32(c.esi + 0x94u), 0x0065F89E);  // 0065F898 call [esi+0x94]
    Push(c, 0x1C7A70u);  // 0065F89E push 0x1C7A70
    Push(c, 0x7F8C6Cu);  // 0065F8A3 push 0x7F8C6C
    CallAt(c, R32(c.esi + 0x94u), 0x0065F8AE);  // 0065F8A8 call [esi+0x94]
    Push(c, 0x1C2610u);  // 0065F8AE push 0x1C2610
    Push(c, 0x7F8C5Cu);  // 0065F8B3 push 0x7F8C5C
    CallAt(c, R32(c.esi + 0x94u), 0x0065F8BE);  // 0065F8B8 call [esi+0x94]
    Push(c, 0x1C2640u);  // 0065F8BE push 0x1C2640
    Push(c, 0x7F8C4Cu);  // 0065F8C3 push 0x7F8C4C
    CallAt(c, R32(c.esi + 0x94u), 0x0065F8CE);  // 0065F8C8 call [esi+0x94]
    Push(c, 0x1C7AA0u);  // 0065F8CE push 0x1C7AA0
    Push(c, 0x7F8C3Cu);  // 0065F8D3 push 0x7F8C3C
    CallAt(c, R32(c.esi + 0x94u), 0x0065F8DE);  // 0065F8D8 call [esi+0x94]
    Push(c, 0x1836A0u);  // 0065F8DE push 0x1836A0
    Push(c, 0x83A5F0u);  // 0065F8E3 push 0x83A5F0
    CallAt(c, R32(c.esi + 0x94u), 0x0065F8EE);  // 0065F8E8 call [esi+0x94]
    Push(c, 0x1836C0u);  // 0065F8EE push 0x1836C0
    Push(c, 0x83A5C0u);  // 0065F8F3 push 0x83A5C0
    CallAt(c, R32(c.esi + 0x94u), 0x0065F8FE);  // 0065F8F8 call [esi+0x94]
    Push(c, 0x1836E0u);  // 0065F8FE push 0x1836E0
    Push(c, 0x83A4FCu);  // 0065F903 push 0x83A4FC
    CallAt(c, R32(c.esi + 0x94u), 0x0065F90E);  // 0065F908 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0065F90E add esp, 0x40
    Push(c, 0x1B8D80u);  // 0065F911 push 0x1B8D80
    Push(c, 0x7F8C30u);  // 0065F916 push 0x7F8C30
    CallAt(c, R32(c.esi + 0x94u), 0x0065F921);  // 0065F91B call [esi+0x94]
    Push(c, 0x1B8D60u);  // 0065F921 push 0x1B8D60
    Push(c, 0x7F8C24u);  // 0065F926 push 0x7F8C24
    CallAt(c, R32(c.esi + 0x94u), 0x0065F931);  // 0065F92B call [esi+0x94]
    Push(c, 0x1B8C80u);  // 0065F931 push 0x1B8C80
    Push(c, 0x7F8C18u);  // 0065F936 push 0x7F8C18
    CallAt(c, R32(c.esi + 0x94u), 0x0065F941);  // 0065F93B call [esi+0x94]
    Push(c, 0x1B8CA0u);  // 0065F941 push 0x1B8CA0
    Push(c, 0x7F8C08u);  // 0065F946 push 0x7F8C08
    CallAt(c, R32(c.esi + 0x94u), 0x0065F951);  // 0065F94B call [esi+0x94]
    Push(c, 0x1B8D00u);  // 0065F951 push 0x1B8D00
    Push(c, 0x7F8BFCu);  // 0065F956 push 0x7F8BFC
    CallAt(c, R32(c.esi + 0x94u), 0x0065F961);  // 0065F95B call [esi+0x94]
    Push(c, 0x1B8D00u);  // 0065F961 push 0x1B8D00
    Push(c, 0x7F8BECu);  // 0065F966 push 0x7F8BEC
    CallAt(c, R32(c.esi + 0x94u), 0x0065F971);  // 0065F96B call [esi+0x94]
    Push(c, 0x1B8D20u);  // 0065F971 push 0x1B8D20
    Push(c, 0x7F8BDCu);  // 0065F976 push 0x7F8BDC
    CallAt(c, R32(c.esi + 0x94u), 0x0065F981);  // 0065F97B call [esi+0x94]
    Push(c, 0x1B8D40u);  // 0065F981 push 0x1B8D40
    Push(c, 0x7F8BC8u);  // 0065F986 push 0x7F8BC8
    CallAt(c, R32(c.esi + 0x94u), 0x0065F991);  // 0065F98B call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0065F991 add esp, 0x40
    Push(c, 0x1B8E00u);  // 0065F994 push 0x1B8E00
    Push(c, 0x7F8BBCu);  // 0065F999 push 0x7F8BBC
    CallAt(c, R32(c.esi + 0x94u), 0x0065F9A4);  // 0065F99E call [esi+0x94]
    Push(c, 0x1B8C60u);  // 0065F9A4 push 0x1B8C60
    Push(c, 0x7F8BACu);  // 0065F9A9 push 0x7F8BAC
    CallAt(c, R32(c.esi + 0x94u), 0x0065F9B4);  // 0065F9AE call [esi+0x94]
    Push(c, 0x1B8E80u);  // 0065F9B4 push 0x1B8E80
    Push(c, 0x7F8BA0u);  // 0065F9B9 push 0x7F8BA0
    CallAt(c, R32(c.esi + 0x94u), 0x0065F9C4);  // 0065F9BE call [esi+0x94]
    Push(c, 0x1B8CC0u);  // 0065F9C4 push 0x1B8CC0
    Push(c, 0x7F8B90u);  // 0065F9C9 push 0x7F8B90
    CallAt(c, R32(c.esi + 0x94u), 0x0065F9D4);  // 0065F9CE call [esi+0x94]
    Push(c, 0x1B8CE0u);  // 0065F9D4 push 0x1B8CE0
    Push(c, 0x7F8B80u);  // 0065F9D9 push 0x7F8B80
    CallAt(c, R32(c.esi + 0x94u), 0x0065F9E4);  // 0065F9DE call [esi+0x94]
    Push(c, 0x1B8DC0u);  // 0065F9E4 push 0x1B8DC0
    Push(c, 0x7F8B74u);  // 0065F9E9 push 0x7F8B74
    CallAt(c, R32(c.esi + 0x94u), 0x0065F9F4);  // 0065F9EE call [esi+0x94]
    Push(c, 0x1B8DE0u);  // 0065F9F4 push 0x1B8DE0
    Push(c, 0x7F8B68u);  // 0065F9F9 push 0x7F8B68
    CallAt(c, R32(c.esi + 0x94u), 0x0065FA04);  // 0065F9FE call [esi+0x94]
    Push(c, 0x1B8E60u);  // 0065FA04 push 0x1B8E60
    Push(c, 0x7F8B5Cu);  // 0065FA09 push 0x7F8B5C
    CallAt(c, R32(c.esi + 0x94u), 0x0065FA14);  // 0065FA0E call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0065FA14 add esp, 0x40
    Push(c, 0x1B8E20u);  // 0065FA17 push 0x1B8E20
    Push(c, 0x7F8B54u);  // 0065FA1C push 0x7F8B54
    CallAt(c, R32(c.esi + 0x94u), 0x0065FA27);  // 0065FA21 call [esi+0x94]
    Push(c, 0x1B8DA0u);  // 0065FA27 push 0x1B8DA0
    Push(c, 0x7F8B44u);  // 0065FA2C push 0x7F8B44
    CallAt(c, R32(c.esi + 0x94u), 0x0065FA37);  // 0065FA31 call [esi+0x94]
    Push(c, 0x1B8E40u);  // 0065FA37 push 0x1B8E40
    Push(c, 0x7F8B38u);  // 0065FA3C push 0x7F8B38
    CallAt(c, R32(c.esi + 0x94u), 0x0065FA47);  // 0065FA41 call [esi+0x94]
    Push(c, 0x1B8EA0u);  // 0065FA47 push 0x1B8EA0
    Push(c, 0x7F8B2Cu);  // 0065FA4C push 0x7F8B2C
    CallAt(c, R32(c.esi + 0x94u), 0x0065FA57);  // 0065FA51 call [esi+0x94]
    c.esp = c.esp + 0x20u;  // 0065FA57 add esp, 0x20
    c.eax = 0x65F540u;  // 0065FA5A mov eax, 0x65F540
    c.esi = Pop(c);  // 0065FA5F pop esi
    return Ret(c);  // 0065FA60 ret
}

// AeThreadFunctor4_ent_str_str_i_PIANLUPO_Ctor (0065FA80): calls ScriptString_Copy; an SEH frame; ret 0x14 (the same code as AeThreadFunctor4_ent_str_str_i_TUNISIA_Ctor, 0x004E9320, of TUNISIA)
void AeThreadFunctor4_ent_str_str_i_PIANLUPO_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0065FA80 push 0xFFFFFFFF
    Push(c, 0x358763u);  // 0065FA82 push 0x358763
    c.eax = R32(c.fs_base);  // 0065FA87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0065FA8D push eax
    W32(c.fs_base, c.esp);  // 0065FA8E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0065FA95 push ecx
    Push(c, c.esi);  // 0065FA96 push esi
    c.esi = c.ecx;  // 0065FA97 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0065FA99 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0065FA9D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0065FAA1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0065FAA5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0065FAA8 mov eax, [esp+0x20]
    W32(c.esi, 0x80E518u);  // 0065FAAC mov dword ptr [esi], 0x80E518
    c.edx = R32(c.ecx);  // 0065FAB2 mov edx, [ecx]
    Push(c, c.eax);  // 0065FAB4 push eax
    c.ecx = c.esi + 0xCu;  // 0065FAB5 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 0065FAB8 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 0065FAC0 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x0065FAC8);  // 0065FAC3 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 0065FAC8 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 0065FACC push ecx
    c.ecx = c.esi + 0x10u;  // 0065FACD lea ecx, [esi+0x10]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0065FAD0 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x0065FADA);  // 0065FAD5 call 0x0011D5E0
    c.edx = R32(c.esp + 0x28u);  // 0065FADA mov edx, [esp+0x28]
    c.eax = R32(c.edx);  // 0065FADE mov eax, [edx]
    c.ecx = R32(c.esp + 0x8u);  // 0065FAE0 mov ecx, [esp+0x08]
    W32(c.esi + 0x14u, c.eax);  // 0065FAE4 mov [esi+0x14], eax
    c.eax = c.esi;  // 0065FAE7 mov eax, esi
    c.esi = Pop(c);  // 0065FAE9 pop esi
    W32(c.fs_base, c.ecx);  // 0065FAEA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0065FAF1 add esp, 0x10
    return Ret(c, 0x14);  // 0065FAF4 ret 0x14
}

// AeThreadFunctor4_ent_str_str_i_PIANLUPO_Invoke (0065FB00): calls ScriptString_Copy; an SEH frame (the same code as AeThreadFunctor4_ent_str_str_i_TUNISIA_Invoke, 0x004E93A0, of TUNISIA)
void AeThreadFunctor4_ent_str_str_i_PIANLUPO_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0065FB00 push 0xFFFFFFFF
    Push(c, 0x3586D8u);  // 0065FB02 push 0x3586D8
    c.eax = R32(c.fs_base);  // 0065FB07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0065FB0D push eax
    W32(c.fs_base, c.esp);  // 0065FB0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0065FB15 sub esp, 0x08
    Push(c, c.esi);  // 0065FB18 push esi
    c.esi = c.ecx;  // 0065FB19 mov esi, ecx
    c.eax = R32(c.esi + 0x14u);  // 0065FB1B mov eax, [esi+0x14]
    Push(c, c.eax);  // 0065FB1E push eax
    Push(c, c.ecx);  // 0065FB1F push ecx
    c.edx = c.esi + 0x10u;  // 0065FB20 lea edx, [esi+0x10]
    c.ecx = c.esp;  // 0065FB23 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0065FB25 mov [esp+0x0C], esp
    Push(c, c.edx);  // 0065FB29 push edx
    CallAt(c, 0x0011D5E0, 0x0065FB2F);  // 0065FB2A call 0x0011D5E0
    Push(c, c.ecx);  // 0065FB2F push ecx
    c.eax = c.esi + 0xCu;  // 0065FB30 lea eax, [esi+0x0C]
    c.ecx = c.esp;  // 0065FB33 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0065FB35 mov [esp+0x14], esp
    Push(c, c.eax);  // 0065FB39 push eax
    W32(c.esp + 0x24u, 0x0u);  // 0065FB3A mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x0065FB47);  // 0065FB42 call 0x0011D5E0
    Push(c, c.ecx);  // 0065FB47 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0065FB48 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0065FB4B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0065FB4D mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0065FB51 mov [eax], ecx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0065FB53 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x0065FB5E);  // 0065FB5B call [esi+0x04]
    c.ecx = R32(c.esp + 0x1Cu);  // 0065FB5E mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 0065FB62 add esp, 0x10
    W32(c.fs_base, c.ecx);  // 0065FB65 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0065FB6C pop esi
    c.esp = c.esp + 0x14u;  // 0065FB6D add esp, 0x14
    return Ret(c);  // 0065FB70 ret
}

// AeThreadFunctor4_ent_ent_str_pathnode_Invoke_PIANLUPO (0065FBF0): calls ScriptString_Copy (the same code as AeThreadFunctor4_ent_ent_str_pathnode_Invoke, 0x0052C150, of KASSPASS)
void AeThreadFunctor4_ent_ent_str_pathnode_Invoke_PIANLUPO(X86Context& c) {
    Push(c, c.ecx);  // 0065FBF0 push ecx
    Push(c, c.esi);  // 0065FBF1 push esi
    c.esi = c.ecx;  // 0065FBF2 mov esi, ecx
    c.eax = R32(c.esi + 0x14u);  // 0065FBF4 mov eax, [esi+0x14]
    Push(c, c.eax);  // 0065FBF7 push eax
    Push(c, c.ecx);  // 0065FBF8 push ecx
    c.edx = c.esi + 0x10u;  // 0065FBF9 lea edx, [esi+0x10]
    c.ecx = c.esp;  // 0065FBFC mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0065FBFE mov [esp+0x0C], esp
    Push(c, c.edx);  // 0065FC02 push edx
    CallAt(c, 0x0011D5E0, 0x0065FC08);  // 0065FC03 call 0x0011D5E0
    Push(c, c.ecx);  // 0065FC08 push ecx
    c.ecx = R32(c.esi + 0xCu);  // 0065FC09 mov ecx, [esi+0x0C]
    c.eax = c.esp;  // 0065FC0C mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0065FC0E mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0065FC12 mov [eax], ecx
    c.edx = R32(c.esi + 0x8u);  // 0065FC14 mov edx, [esi+0x08]
    Push(c, c.ecx);  // 0065FC17 push ecx
    c.eax = c.esp;  // 0065FC18 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0065FC1A mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0065FC1E mov [eax], edx
    CallAt(c, R32(c.esi + 0x4u), 0x0065FC23);  // 0065FC20 call [esi+0x04]
    c.esp = c.esp + 0x10u;  // 0065FC23 add esp, 0x10
    c.esi = Pop(c);  // 0065FC26 pop esi
    c.ecx = Pop(c);  // 0065FC27 pop ecx
    return Ret(c);  // 0065FC28 ret
}

// ScrCall_SendGameMessageBoldCStr_PIANLUPO (006602B0): calls ScriptString_FromRep, ScriptString_SetText, ScriptString_Release; the script interface's 0x92214C; an SEH frame (the same code as ScrCall_SendGameMessageBoldCStr_KASSPASS, 0x0052CD50, of KASSPASS)
void ScrCall_SendGameMessageBoldCStr_PIANLUPO(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006602B0 push 0xFFFFFFFF
    Push(c, 0x358718u);  // 006602B2 push 0x358718
    c.eax = R32(c.fs_base);  // 006602B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006602BD push eax
    W32(c.fs_base, c.esp);  // 006602BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006602C5 push ecx
    Push(c, 0x0u);  // 006602C6 push 0x00
    c.ecx = c.esp + 0x4u;  // 006602C8 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D5D0, 0x006602D1);  // 006602CC call 0x0011D5D0
    c.eax = R32(c.esp + 0x14u);  // 006602D1 mov eax, [esp+0x14]
    Push(c, c.eax);  // 006602D5 push eax
    c.ecx = c.esp + 0x4u;  // 006602D6 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0x0u);  // 006602DA mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011DD20, 0x006602E7);  // 006602E2 call 0x0011DD20
    c.eax = R32(c.esp);  // 006602E7 mov eax, [esp]
    if (c.eax != 0) {  // 006602EC jz 0x006602F3
        c.eax = c.eax + 0x6u;  // 006602EE add eax, 0x06
        goto loc_006602F5;  // 006602F1 jmp 0x006602F5
    }
    c.eax = 0u;  // 006602F3 xor eax, eax
loc_006602F5:
    Push(c, c.eax);  // 006602F5 push eax
    CallAt(c, R32(0x92214Cu), 0x006602FC);  // 006602F6 call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 006602FC add esp, 0x04
    c.ecx = c.esp;  // 006602FF lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00660302 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0066030F);  // 0066030A call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0066030F mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00660313 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0066031A add esp, 0x10
    return Ret(c);  // 0066031D ret
}

// WaitTilOutputInst2_i_ent_PIANLUPO_VFunc1 (00660610): (ecx this, other) by other's kind (its vtable's +8): kind 1 copies the int (+0xC), kind 2 copies the int and the entity (+0xC, +0x10) to other; ret 4 (the same code as WaitTilOutputInst2_i_ent_PROLOGUE_VFunc1, 0x0045BD50, of PROLOGUE)
void WaitTilOutputInst2_i_ent_PIANLUPO_VFunc1(X86Context& c) {
    Push(c, c.esi);  // 00660610 push esi
    c.esi = R32(c.esp + 0x8u);  // 00660611 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 00660615 mov eax, [esi]
    Push(c, c.edi);  // 00660617 push edi
    c.edi = c.ecx;  // 00660618 mov edi, ecx
    c.ecx = c.esi;  // 0066061A mov ecx, esi
    CallAt(c, R32(c.eax + 0x8u), 0x0066061F);  // 0066061C call [eax+0x08]
    if (c.eax == 0x1u) {  // 00660622 jnz 0x0066062F
        c.ecx = R32(c.edi + 0xCu);  // 00660624 mov ecx, [edi+0x0C]
        c.edi = Pop(c);  // 00660627 pop edi
        W32(c.esi + 0xCu, c.ecx);  // 00660628 mov [esi+0x0C], ecx
        c.esi = Pop(c);  // 0066062B pop esi
        return Ret(c, 0x4);  // 0066062C ret 0x04
    }
    c.edx = R32(c.esi);  // 0066062F mov edx, [esi]
    c.ecx = c.esi;  // 00660631 mov ecx, esi
    CallAt(c, R32(c.edx + 0x8u), 0x00660636);  // 00660633 call [edx+0x08]
    if (c.eax == 0x2u) {  // 00660639 jnz 0x00660647
        c.eax = R32(c.edi + 0xCu);  // 0066063B mov eax, [edi+0x0C]
        W32(c.esi + 0xCu, c.eax);  // 0066063E mov [esi+0x0C], eax
        c.ecx = R32(c.edi + 0x10u);  // 00660641 mov ecx, [edi+0x10]
        W32(c.esi + 0x10u, c.ecx);  // 00660644 mov [esi+0x10], ecx
    }
    c.edi = Pop(c);  // 00660647 pop edi
    c.esi = Pop(c);  // 00660648 pop esi
    return Ret(c, 0x4);  // 00660649 ret 0x04
}

// BroLvl_pianlupo_Event3MgHideTrigger_61FF80 (0061FF80): the event3_mg_hidetrigger entities read (Scr_GetArgStrings) and a thread started on each (0x922928, 0x92216C) (the same code as BroLvl_prologue_Event3MgHideTrigger, 0x0042D1A0, of PROLOGUE)
void BroLvl_pianlupo_Event3MgHideTrigger_61FF80(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0061FF80 push 0xFFFFFFFF
    Push(c, 0x354D7Cu);  // 0061FF82 push 0x354D7C
    c.eax = R32(c.fs_base);  // 0061FF87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061FF8D push eax
    W32(c.fs_base, c.esp);  // 0061FF8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0061FF95 sub esp, 0x10
    Push(c, c.ebx);  // 0061FF98 push ebx
    c.ebx = 0u;  // 0061FF99 xor ebx, ebx
    Push(c, c.esi);  // 0061FF9B push esi
    W32(c.esp + 0xCu, c.ebx);  // 0061FF9C mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0061FFA0 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0061FFA4 mov [esp+0x14], ebx
    Push(c, 0x8103ECu);  // 0061FFA8 push 0x8103EC
    c.ecx = c.esp + 0xCu;  // 0061FFAD lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 0061FFB1 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x0061FFBA);  // 0061FFB5 call 0x0011EB50
    Push(c, c.ebx);  // 0061FFBA push ebx
    c.ecx = c.esp + 0x10u;  // 0061FFBB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0061FFBF push ecx
    c.eax = 0xD786B4Cu;  // 0061FFC0 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0061FFC5 push eax
    c.edx = c.esp + 0x14u;  // 0061FFC6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0061FFCA push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0061FFCB mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x0061FFD5);  // 0061FFD0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0061FFD5 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0061FFD8 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0061FFDC mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x0061FFE5);  // 0061FFE0 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0061FFE5 mov ecx, [esp+0x14]
    c.eax = 0u;  // 0061FFE9 xor eax, eax
    c.esi = 0u;  // 0061FFEB xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0061FFEF setnle al
    if (c.eax == c.ebx) goto loc_00620061;  // 0061FFF4 jz 0x00620061
    Push(c, c.edi);  // 0061FFF6 push edi
loc_0061FFF7:
    if (c.esi < c.ecx) {  // 0061FFF9 jnb 0x00620004
        c.eax = R32(c.esp + 0x10u);  // 0061FFFB mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 0061FFFF lea eax, [eax+esi*4]
        goto loc_0062001C;  // 00620002 jmp 0x0062001C
    }
    c.eax = c.esi + 0x1u;  // 00620004 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00620007 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0062000A push ecx
    Push(c, c.eax);  // 0062000B push eax
    c.ecx = c.esp + 0x18u;  // 0062000C lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00620015);  // 00620010 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00620015 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 00620019 lea eax, [edx+esi*4]
loc_0062001C:
    c.edi = R32(c.eax);  // 0062001C mov edi, [eax]
    Push(c, 0xCu);  // 0062001E push 0x0C
    CallAt(c, R32(0x922928u), 0x00620026);  // 00620020 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00620026 add esp, 0x04
    if (c.eax != c.ebx) {  // 0062002B jz 0x0062003F
        W32(c.eax, 0x7F5BA0u);  // 0062002D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60E570u);  // 00620033 mov dword ptr [eax+0x04], 0x60E570
        W32(c.eax + 0x8u, c.edi);  // 0062003A mov [eax+0x08], edi
        goto loc_00620041;  // 0062003D jmp 0x00620041
    }
    c.eax = 0u;  // 0062003F xor eax, eax
loc_00620041:
    Push(c, c.ebx);  // 00620041 push ebx
    Push(c, c.eax);  // 00620042 push eax
    Push(c, c.edi);  // 00620043 push edi
    Push(c, c.ebx);  // 00620044 push ebx
    Push(c, c.ebx);  // 00620045 push ebx
    Push(c, c.ebx);  // 00620046 push ebx
    CallAt(c, R32(0x92216Cu), 0x0062004D);  // 00620047 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 0062004D mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 00620051 add esp, 0x18
    c.esi = c.esi + 1u;  // 00620054 inc esi
    c.eax = 0u;  // 00620055 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00620059 setl al
    if (c.eax != c.ebx) goto loc_0061FFF7;  // 0062005E jnz 0x0061FFF7
    c.edi = Pop(c);  // 00620060 pop edi
loc_00620061:
    c.eax = R32(c.esp + 0xCu);  // 00620061 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 00620065 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00620068 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00620070 pop ebx
    if (ua != ub) {  // 00620071 jz 0x0062007C
        Push(c, c.eax);  // 00620073 push eax
        CallAt(c, 0x002F5E10, 0x00620079);  // 00620074 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00620079 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0062007C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00620080 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00620087 add esp, 0x1C
    return Ret(c);  // 0062008A ret
}

// BroLvl_pianlupo_Event3MgHideTrigger_621920 (00621920): the event3_mg_hidetrigger entities read (Scr_GetArgStrings) and a thread started on each (0x922928, 0x92216C) (the same code as BroLvl_prologue_Event3MgHideTrigger, 0x0042D1A0, of PROLOGUE)
void BroLvl_pianlupo_Event3MgHideTrigger_621920(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00621920 push 0xFFFFFFFF
    Push(c, 0x354EF2u);  // 00621922 push 0x354EF2
    c.eax = R32(c.fs_base);  // 00621927 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062192D push eax
    W32(c.fs_base, c.esp);  // 0062192E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00621935 sub esp, 0x10
    Push(c, c.ebx);  // 00621938 push ebx
    c.ebx = 0u;  // 00621939 xor ebx, ebx
    Push(c, c.esi);  // 0062193B push esi
    W32(c.esp + 0xCu, c.ebx);  // 0062193C mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00621940 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00621944 mov [esp+0x14], ebx
    Push(c, 0x8105B8u);  // 00621948 push 0x8105B8
    c.ecx = c.esp + 0xCu;  // 0062194D lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 00621951 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x0062195A);  // 00621955 call 0x0011EB50
    Push(c, c.ebx);  // 0062195A push ebx
    c.ecx = c.esp + 0x10u;  // 0062195B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0062195F push ecx
    c.eax = 0xD786B4Cu;  // 00621960 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00621965 push eax
    c.edx = c.esp + 0x14u;  // 00621966 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0062196A push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0062196B mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x00621975);  // 00621970 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00621975 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00621978 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0062197C mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x00621985);  // 00621980 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00621985 mov ecx, [esp+0x14]
    c.eax = 0u;  // 00621989 xor eax, eax
    c.esi = 0u;  // 0062198B xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0062198F setnle al
    if (c.eax == c.ebx) goto loc_00621A01;  // 00621994 jz 0x00621A01
    Push(c, c.edi);  // 00621996 push edi
loc_00621997:
    if (c.esi < c.ecx) {  // 00621999 jnb 0x006219A4
        c.eax = R32(c.esp + 0x10u);  // 0062199B mov eax, [esp+0x10]
        c.eax = c.eax + c.esi * 4;  // 0062199F lea eax, [eax+esi*4]
        goto loc_006219BC;  // 006219A2 jmp 0x006219BC
    }
    c.eax = c.esi + 0x1u;  // 006219A4 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006219A7 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006219AA push ecx
    Push(c, c.eax);  // 006219AB push eax
    c.ecx = c.esp + 0x18u;  // 006219AC lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x006219B5);  // 006219B0 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 006219B5 mov edx, [esp+0x10]
    c.eax = c.edx + c.esi * 4;  // 006219B9 lea eax, [edx+esi*4]
loc_006219BC:
    c.edi = R32(c.eax);  // 006219BC mov edi, [eax]
    Push(c, 0xCu);  // 006219BE push 0x0C
    CallAt(c, R32(0x922928u), 0x006219C6);  // 006219C0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006219C6 add esp, 0x04
    if (c.eax != c.ebx) {  // 006219CB jz 0x006219DF
        W32(c.eax, 0x7F5BA0u);  // 006219CD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x604380u);  // 006219D3 mov dword ptr [eax+0x04], 0x604380
        W32(c.eax + 0x8u, c.edi);  // 006219DA mov [eax+0x08], edi
        goto loc_006219E1;  // 006219DD jmp 0x006219E1
    }
    c.eax = 0u;  // 006219DF xor eax, eax
loc_006219E1:
    Push(c, c.ebx);  // 006219E1 push ebx
    Push(c, c.eax);  // 006219E2 push eax
    Push(c, c.edi);  // 006219E3 push edi
    Push(c, c.ebx);  // 006219E4 push ebx
    Push(c, c.ebx);  // 006219E5 push ebx
    Push(c, c.ebx);  // 006219E6 push ebx
    CallAt(c, R32(0x92216Cu), 0x006219ED);  // 006219E7 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 006219ED mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 006219F1 add esp, 0x18
    c.esi = c.esi + 1u;  // 006219F4 inc esi
    c.eax = 0u;  // 006219F5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006219F9 setl al
    if (c.eax != c.ebx) goto loc_00621997;  // 006219FE jnz 0x00621997
    c.edi = Pop(c);  // 00621A00 pop edi
loc_00621A01:
    c.eax = R32(c.esp + 0xCu);  // 00621A01 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 00621A05 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00621A08 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00621A10 pop ebx
    if (ua != ub) {  // 00621A11 jz 0x00621A1C
        Push(c, c.eax);  // 00621A13 push eax
        CallAt(c, 0x002F5E10, 0x00621A19);  // 00621A14 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00621A19 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 00621A1C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00621A20 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00621A27 add esp, 0x1C
    return Ret(c);  // 00621A2A ret
}

// Bro_pianlupo__event6_end_mortar_line (00621A30): calls the script interface's GScr_GetEntArray ("ev6_mortar_line_trig_end"), Scr_HashName ("piano_lupo::event6_end_mortar_line"), the script interface's GScr_GetEntVar, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev6_mortar_line_trig_end"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released (the same code as Bro_pianlupo__event6_end_mortar_line, 0x006145B0, of PIANLUPO) (the same code as Bro_pianlupo__event6_end_mortar_line, 0x00621A30, of PIANLUPO) (the same code as Bro_pianlupo__event6_end_mortar_line, 0x00621A30, of PIANLUPO)
void Bro_pianlupo__event6_end_mortar_line(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00621A30 push 0xFFFFFFFF
    Push(c, 0x354F0Cu);  // 00621A32 push 0x354F0C
    c.eax = R32(c.fs_base);  // 00621A37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00621A3D push eax
    W32(c.fs_base, c.esp);  // 00621A3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00621A45 sub esp, 0x0C
    Push(c, c.esi);  // 00621A48 push esi
    Push(c, 0x8105E8u);  // 00621A49 push 0x8105E8
    c.ecx = c.esp + 0x8u;  // 00621A4E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00621A57);  // 00621A52 call 0x0011EB50
    Push(c, 0x0u);  // 00621A57 push 0x00
    Push(c, 0x0u);  // 00621A59 push 0x00
    Push(c, 0x0u);  // 00621A5B push 0x00
    c.eax = c.esp + 0x10u;  // 00621A5D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00621A61 push 0xD786B4C
    Push(c, c.eax);  // 00621A66 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00621A67 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00621A75);  // 00621A6F call [0x009221C4]
    c.ecx = c.esp + 0x20u;  // 00621A75 lea ecx, [esp+0x20]
    Push(c, 0x8105C8u);  // 00621A79 push 0x8105C8
    Push(c, c.ecx);  // 00621A7E push ecx
    c.esi = c.eax;  // 00621A7F mov esi, eax
    CallAt(c, 0x0011D890, 0x00621A86);  // 00621A81 call 0x0011D890
    c.eax = R32(c.eax);  // 00621A86 mov eax, [eax]
    Push(c, c.eax);  // 00621A88 push eax
    Push(c, 0xE2A210CFu);  // 00621A89 push 0xE2A210CF
    Push(c, c.esi);  // 00621A8E push esi
    CallAt(c, R32(0x9221C0u), 0x00621A95);  // 00621A8F call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 00621A95 add esp, 0x28
    c.ecx = c.esp + 0x4u;  // 00621A98 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00621A9C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00621AA9);  // 00621AA4 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00621AA9 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00621AB0 jz 0x00621AB7
        c.eax = c.eax + 0x4u;  // 00621AB2 add eax, 0x04
        goto loc_00621AB9;  // 00621AB5 jmp 0x00621AB9
    }
    c.eax = 0u;  // 00621AB7 xor eax, eax
loc_00621AB9:
    c.esi = R32(c.eax);  // 00621AB9 mov esi, [eax]
    Push(c, 0xCu);  // 00621ABB push 0x0C
    CallAt(c, R32(0x922928u), 0x00621AC3);  // 00621ABD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00621AC3 add esp, 0x04
    if (c.eax != 0) {  // 00621AC8 jz 0x00621ADC
        W32(c.eax, 0x7F5BA0u);  // 00621ACA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6153D0u);  // 00621AD0 mov dword ptr [eax+0x04], 0x6153D0
        W32(c.eax + 0x8u, c.esi);  // 00621AD7 mov [eax+0x08], esi
        goto loc_00621ADE;  // 00621ADA jmp 0x00621ADE
    }
    c.eax = 0u;  // 00621ADC xor eax, eax
loc_00621ADE:
    Push(c, 0x0u);  // 00621ADE push 0x00
    Push(c, c.eax);  // 00621AE0 push eax
    Push(c, c.esi);  // 00621AE1 push esi
    Push(c, 0x0u);  // 00621AE2 push 0x00
    Push(c, 0x0u);  // 00621AE4 push 0x00
    Push(c, 0x0u);  // 00621AE6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00621AEE);  // 00621AE8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00621AEE add esp, 0x18
    Push(c, 0x8105E8u);  // 00621AF1 push 0x8105E8
    c.ecx = c.esp + 0xCu;  // 00621AF6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00621AFF);  // 00621AFA call 0x0011EB50
    Push(c, 0x0u);  // 00621AFF push 0x00
    Push(c, 0x0u);  // 00621B01 push 0x00
    Push(c, 0x0u);  // 00621B03 push 0x00
    c.edx = c.esp + 0x14u;  // 00621B05 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00621B09 push 0xD786B4C
    Push(c, c.edx);  // 00621B0E push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 00621B0F mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x00621B1D);  // 00621B17 call [0x009221C4]
    Push(c, 0xCu);  // 00621B1D push 0x0C
    c.esi = c.eax;  // 00621B1F mov esi, eax
    CallAt(c, R32(0x922928u), 0x00621B27);  // 00621B21 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00621B27 add esp, 0x18
    if (c.eax != 0) {  // 00621B2C jz 0x00621B40
        W32(c.eax, 0x7F5BA0u);  // 00621B2E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 00621B34 mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 00621B3B mov [eax+0x08], esi
        goto loc_00621B42;  // 00621B3E jmp 0x00621B42
    }
    c.eax = 0u;  // 00621B40 xor eax, eax
loc_00621B42:
    Push(c, 0x0u);  // 00621B42 push 0x00
    Push(c, c.eax);  // 00621B44 push eax
    Push(c, c.esi);  // 00621B45 push esi
    Push(c, 0x0u);  // 00621B46 push 0x00
    Push(c, 0x0u);  // 00621B48 push 0x00
    Push(c, 0x0u);  // 00621B4A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00621B52);  // 00621B4C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00621B52 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 00621B55 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00621B59 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00621B66);  // 00621B61 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00621B66 mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 00621B6A pop esi
    W32(c.fs_base, c.ecx);  // 00621B6B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00621B72 add esp, 0x18
    return Ret(c);  // 00621B75 ret
}

// Bro_pianlupo__event6b_spawn_tanks_real_659820 (00659820): calls the script interface's GScr_GetEntArray ("ev6_fartanks_real_spawn"), Scr_HashName ("piano_lupo::event6b_spawn_tanks_real"), the script interface's GScr_GetEntVar, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev6_fartanks_real_spawn"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released (the same code as Bro_pianlupo__event6b_spawn_tanks_real, 0x00641320, of PIANLUPO) (the same code as Bro_pianlupo__event6b_spawn_tanks_real, 0x00659820, of PIANLUPO) (the same code as Bro_pianlupo__event6b_spawn_tanks_real, 0x00648500, of PIANLUPO)
void Bro_pianlupo__event6b_spawn_tanks_real_659820(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00659820 push 0xFFFFFFFF
    Push(c, 0x35839Au);  // 00659822 push 0x35839A
    c.eax = R32(c.fs_base);  // 00659827 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0065982D push eax
    W32(c.fs_base, c.esp);  // 0065982E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00659835 sub esp, 0x0C
    Push(c, c.esi);  // 00659838 push esi
    Push(c, 0x8130C8u);  // 00659839 push 0x8130C8
    c.ecx = c.esp + 0x8u;  // 0065983E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00659847);  // 00659842 call 0x0011EB50
    Push(c, 0x0u);  // 00659847 push 0x00
    Push(c, 0x0u);  // 00659849 push 0x00
    Push(c, 0x0u);  // 0065984B push 0x00
    c.eax = c.esp + 0x10u;  // 0065984D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00659851 push 0xD786B4C
    Push(c, c.eax);  // 00659856 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00659857 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00659865);  // 0065985F call [0x009221C4]
    c.ecx = c.esp + 0x20u;  // 00659865 lea ecx, [esp+0x20]
    Push(c, 0x8130A8u);  // 00659869 push 0x8130A8
    Push(c, c.ecx);  // 0065986E push ecx
    c.esi = c.eax;  // 0065986F mov esi, eax
    CallAt(c, 0x0011D890, 0x00659876);  // 00659871 call 0x0011D890
    c.eax = R32(c.eax);  // 00659876 mov eax, [eax]
    Push(c, c.eax);  // 00659878 push eax
    Push(c, 0xE2A210CFu);  // 00659879 push 0xE2A210CF
    Push(c, c.esi);  // 0065987E push esi
    CallAt(c, R32(0x9221C0u), 0x00659885);  // 0065987F call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 00659885 add esp, 0x28
    c.ecx = c.esp + 0x4u;  // 00659888 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0065988C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00659899);  // 00659894 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00659899 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 006598A0 jz 0x006598A7
        c.eax = c.eax + 0x4u;  // 006598A2 add eax, 0x04
        goto loc_006598A9;  // 006598A5 jmp 0x006598A9
    }
    c.eax = 0u;  // 006598A7 xor eax, eax
loc_006598A9:
    c.esi = R32(c.eax);  // 006598A9 mov esi, [eax]
    Push(c, 0xCu);  // 006598AB push 0x0C
    CallAt(c, R32(0x922928u), 0x006598B3);  // 006598AD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006598B3 add esp, 0x04
    if (c.eax != 0) {  // 006598B8 jz 0x006598CC
        W32(c.eax, 0x7F5BA0u);  // 006598BA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x64D510u);  // 006598C0 mov dword ptr [eax+0x04], 0x64D510
        W32(c.eax + 0x8u, c.esi);  // 006598C7 mov [eax+0x08], esi
        goto loc_006598CE;  // 006598CA jmp 0x006598CE
    }
    c.eax = 0u;  // 006598CC xor eax, eax
loc_006598CE:
    Push(c, 0x0u);  // 006598CE push 0x00
    Push(c, c.eax);  // 006598D0 push eax
    Push(c, c.esi);  // 006598D1 push esi
    Push(c, 0x0u);  // 006598D2 push 0x00
    Push(c, 0x0u);  // 006598D4 push 0x00
    Push(c, 0x0u);  // 006598D6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006598DE);  // 006598D8 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006598DE mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006598E3 add esp, 0x18
    if (c.eax != 0) {  // 006598E8 jz 0x006598EF
        c.eax = c.eax + 0x4u;  // 006598EA add eax, 0x04
        goto loc_006598F1;  // 006598ED jmp 0x006598F1
    }
    c.eax = 0u;  // 006598EF xor eax, eax
loc_006598F1:
    c.esi = R32(c.eax);  // 006598F1 mov esi, [eax]
    Push(c, 0xCu);  // 006598F3 push 0x0C
    CallAt(c, R32(0x922928u), 0x006598FB);  // 006598F5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006598FB add esp, 0x04
    if (c.eax != 0) {  // 00659900 jz 0x00659914
        W32(c.eax, 0x7F5BA0u);  // 00659902 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x62C100u);  // 00659908 mov dword ptr [eax+0x04], 0x62C100
        W32(c.eax + 0x8u, c.esi);  // 0065990F mov [eax+0x08], esi
        goto loc_00659916;  // 00659912 jmp 0x00659916
    }
    c.eax = 0u;  // 00659914 xor eax, eax
loc_00659916:
    Push(c, 0x0u);  // 00659916 push 0x00
    Push(c, c.eax);  // 00659918 push eax
    Push(c, c.esi);  // 00659919 push esi
    Push(c, 0x0u);  // 0065991A push 0x00
    Push(c, 0x0u);  // 0065991C push 0x00
    Push(c, 0x0u);  // 0065991E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00659926);  // 00659920 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00659926 add esp, 0x18
    Push(c, 0x8130C8u);  // 00659929 push 0x8130C8
    c.ecx = c.esp + 0xCu;  // 0065992E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00659937);  // 00659932 call 0x0011EB50
    Push(c, 0x0u);  // 00659937 push 0x00
    Push(c, 0x0u);  // 00659939 push 0x00
    Push(c, 0x0u);  // 0065993B push 0x00
    c.edx = c.esp + 0x14u;  // 0065993D lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00659941 push 0xD786B4C
    Push(c, c.edx);  // 00659946 push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 00659947 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x00659955);  // 0065994F call [0x009221C4]
    Push(c, 0xCu);  // 00659955 push 0x0C
    c.esi = c.eax;  // 00659957 mov esi, eax
    CallAt(c, R32(0x922928u), 0x0065995F);  // 00659959 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0065995F add esp, 0x18
    if (c.eax != 0) {  // 00659964 jz 0x00659978
        W32(c.eax, 0x7F5BA0u);  // 00659966 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 0065996C mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 00659973 mov [eax+0x08], esi
        goto loc_0065997A;  // 00659976 jmp 0x0065997A
    }
    c.eax = 0u;  // 00659978 xor eax, eax
loc_0065997A:
    Push(c, 0x0u);  // 0065997A push 0x00
    Push(c, c.eax);  // 0065997C push eax
    Push(c, c.esi);  // 0065997D push esi
    Push(c, 0x0u);  // 0065997E push 0x00
    Push(c, 0x0u);  // 00659980 push 0x00
    Push(c, 0x0u);  // 00659982 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065998A);  // 00659984 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0065998A add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0065998D lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00659991 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0065999E);  // 00659999 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0065999E mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 006599A2 pop esi
    W32(c.fs_base, c.ecx);  // 006599A3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 006599AA add esp, 0x18
    return Ret(c);  // 006599AD ret
}

// ScrField_hefb05f93_PIANLUPO (00612170): the entity's key table field 0x77C745B5 set; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as ScrField_hefb05f93_TUNISIA, 0x004BABD0, of TUNISIA)
void ScrField_hefb05f93_PIANLUPO(X86Context& c) {
    Push(c, c.ecx);  // 00612170 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00612171 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00612175 push esi
    Push(c, c.eax);  // 00612176 push eax
    CallAt(c, 0x0011DB20, 0x0061217C);  // 00612177 call 0x0011DB20
    c.esi = c.eax;  // 0061217C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0061217E add esp, 0x04
    if (c.esi == 0) {  // 00612183 jnz 0x0061218A
        c.esi = 0x922E94u;  // 00612185 mov esi, 0x922E94
    }
    Push(c, 0x77C745B5u);  // 0061218A push 0x77C745B5
    c.ecx = c.esi;  // 0061218F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00612196);  // 00612191 call 0x0011DB70
    if (c.eax == 0) {  // 00612198 jnz 0x006121B9
        LoadSS(c, 0, R32(0x922EACu));  // 0061219A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 006121A2 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 006121A8 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 006121AC push ecx
        Push(c, 0x77C745B5u);  // 006121AD push 0x77C745B5
        c.ecx = c.esi;  // 006121B2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006121B9);  // 006121B4 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006121B9 pop esi
    c.ecx = Pop(c);  // 006121BA pop ecx
    return Ret(c);  // 006121BB ret
}

// ScrField_fire_sound_IsDefined_PIANLUPO (00612230): calls ScrIface_Jump9E8, ScriptKeyTable_GetStringCopy, ScriptString_Release; the script interface's 0x922214 (the same code as ScrField_fire_sound_IsDefined_KASSPASS, 0x004F31B0, of KASSPASS)
void ScrField_fire_sound_IsDefined_PIANLUPO(X86Context& c) {
    Push(c, c.ecx);  // 00612230 push ecx
    Push(c, c.edi);  // 00612231 push edi
    c.edi = R32(c.esp + 0xCu);  // 00612232 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 00612236 push edi
    CallAt(c, R32(0x922214u), 0x0061223D);  // 00612237 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0061223D add esp, 0x04
    if (c.eax != 0) {  // 00612242 jz 0x00612251
        Push(c, c.edi);  // 00612244 push edi
        CallAt(c, 0x0011DB20, 0x0061224A);  // 00612245 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0061224A add esp, 0x04
        if (c.eax != 0) goto loc_00612259;  // 0061224F jnz 0x00612259
    }
    W8(c.esi, uint8_t(0x0u));  // 00612251 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00612254 mov eax, esi
    c.edi = Pop(c);  // 00612256 pop edi
    c.ecx = Pop(c);  // 00612257 pop ecx
    return Ret(c);  // 00612258 ret
loc_00612259:
    Push(c, 0x8DC89B75u);  // 00612259 push 0x8DC89B75
    c.ecx = c.esp + 0x8u;  // 0061225E lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00612262 push ecx
    c.ecx = c.eax;  // 00612263 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0061226A);  // 00612265 call 0x0052BD10
    SetLow8(c.edx, (R32(c.eax) != 0x0u) ? 1u : 0u);  // 0061226D setnz dl
    c.ecx = c.esp + 0x4u;  // 00612270 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 00612274 mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0061227B);  // 00612276 call 0x0011D640
    c.eax = c.esi;  // 0061227B mov eax, esi
    c.edi = Pop(c);  // 0061227D pop edi
    c.ecx = Pop(c);  // 0061227E pop ecx
    return Ret(c);  // 0061227F ret
}

// BroLvl_pianlupo_SetKeyField_BEE60 (00612350): a piece of FUN_004bed20 (+0x140); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as BroLvl_tunisia_SetKeyField_BEE60, 0x004BEE60, of TUNISIA)
void BroLvl_pianlupo_SetKeyField_BEE60(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00612350 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00612354 push esi
    Push(c, c.eax);  // 00612355 push eax
    CallAt(c, 0x0011DB20, 0x0061235B);  // 00612356 call 0x0011DB20
    c.esi = c.eax;  // 0061235B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0061235D add esp, 0x04
    if (c.esi == 0) {  // 00612362 jnz 0x00612369
        c.esi = 0x922E94u;  // 00612364 mov esi, 0x922E94
    }
    Push(c, 0xC17829FBu);  // 00612369 push 0xC17829FB
    c.ecx = c.esi;  // 0061236E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00612375);  // 00612370 call 0x0011DB70
    if (c.eax == 0) {  // 00612377 jnz 0x00612386
        Push(c, c.eax);  // 00612379 push eax
        Push(c, 0xC17829FBu);  // 0061237A push 0xC17829FB
        c.ecx = c.esi;  // 0061237F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00612386);  // 00612381 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00612386 pop esi
    return Ret(c);  // 00612387 ret
}

// ScrField_hefb05f93_PIANLUPO_612510 (00612510): the entity's key table field 0x703296F4 set; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as ScrField_hefb05f93_TUNISIA, 0x004BABD0, of TUNISIA)
void ScrField_hefb05f93_PIANLUPO_612510(X86Context& c) {
    Push(c, c.ecx);  // 00612510 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00612511 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00612515 push esi
    Push(c, c.eax);  // 00612516 push eax
    CallAt(c, 0x0011DB20, 0x0061251C);  // 00612517 call 0x0011DB20
    c.esi = c.eax;  // 0061251C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0061251E add esp, 0x04
    if (c.esi == 0) {  // 00612523 jnz 0x0061252A
        c.esi = 0x922E94u;  // 00612525 mov esi, 0x922E94
    }
    Push(c, 0x703296F4u);  // 0061252A push 0x703296F4
    c.ecx = c.esi;  // 0061252F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00612536);  // 00612531 call 0x0011DB70
    if (c.eax == 0) {  // 00612538 jnz 0x00612559
        LoadSS(c, 0, R32(0x922EACu));  // 0061253A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00612542 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 00612548 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0061254C push ecx
        Push(c, 0x703296F4u);  // 0061254D push 0x703296F4
        c.ecx = c.esi;  // 00612552 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00612559);  // 00612554 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00612559 pop esi
    c.ecx = Pop(c);  // 0061255A pop ecx
    return Ret(c);  // 0061255B ret
}

// BroLvl_pianlupo_SetKeyField_BEE60_612560 (00612560): a piece of FUN_004bed20 (+0x140); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as BroLvl_tunisia_SetKeyField_BEE60, 0x004BEE60, of TUNISIA)
void BroLvl_pianlupo_SetKeyField_BEE60_612560(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00612560 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00612564 push esi
    Push(c, c.eax);  // 00612565 push eax
    CallAt(c, 0x0011DB20, 0x0061256B);  // 00612566 call 0x0011DB20
    c.esi = c.eax;  // 0061256B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0061256D add esp, 0x04
    if (c.esi == 0) {  // 00612572 jnz 0x00612579
        c.esi = 0x922E94u;  // 00612574 mov esi, 0x922E94
    }
    Push(c, 0x4FCF92F3u);  // 00612579 push 0x4FCF92F3
    c.ecx = c.esi;  // 0061257E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00612585);  // 00612580 call 0x0011DB70
    if (c.eax == 0) {  // 00612587 jnz 0x00612596
        Push(c, c.eax);  // 00612589 push eax
        Push(c, 0x4FCF92F3u);  // 0061258A push 0x4FCF92F3
        c.ecx = c.esi;  // 0061258F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00612596);  // 00612591 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00612596 pop esi
    return Ret(c);  // 00612597 ret
}

// BroLvl_pianlupo_SetKeyField_BEE60_6126F0 (006126F0): a piece of FUN_004bed20 (+0x140); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as BroLvl_tunisia_SetKeyField_BEE60, 0x004BEE60, of TUNISIA)
void BroLvl_pianlupo_SetKeyField_BEE60_6126F0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 006126F0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 006126F4 push esi
    Push(c, c.eax);  // 006126F5 push eax
    CallAt(c, 0x0011DB20, 0x006126FB);  // 006126F6 call 0x0011DB20
    c.esi = c.eax;  // 006126FB mov esi, eax
    c.esp = c.esp + 0x4u;  // 006126FD add esp, 0x04
    if (c.esi == 0) {  // 00612702 jnz 0x00612709
        c.esi = 0x922E94u;  // 00612704 mov esi, 0x922E94
    }
    Push(c, 0xB8B83CDCu);  // 00612709 push 0xB8B83CDC
    c.ecx = c.esi;  // 0061270E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00612715);  // 00612710 call 0x0011DB70
    if (c.eax == 0) {  // 00612717 jnz 0x00612726
        Push(c, c.eax);  // 00612719 push eax
        Push(c, 0xB8B83CDCu);  // 0061271A push 0xB8B83CDC
        c.ecx = c.esi;  // 0061271F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00612726);  // 00612721 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00612726 pop esi
    return Ret(c);  // 00612727 ret
}

// BroLvl_pianlupo_SetKeyField_BEE60_612780 (00612780): a piece of FUN_004bed20 (+0x140); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as BroLvl_tunisia_SetKeyField_BEE60, 0x004BEE60, of TUNISIA)
void BroLvl_pianlupo_SetKeyField_BEE60_612780(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00612780 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00612784 push esi
    Push(c, c.eax);  // 00612785 push eax
    CallAt(c, 0x0011DB20, 0x0061278B);  // 00612786 call 0x0011DB20
    c.esi = c.eax;  // 0061278B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0061278D add esp, 0x04
    if (c.esi == 0) {  // 00612792 jnz 0x00612799
        c.esi = 0x922E94u;  // 00612794 mov esi, 0x922E94
    }
    Push(c, 0x4F6B3C6u);  // 00612799 push 0x4F6B3C6
    c.ecx = c.esi;  // 0061279E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006127A5);  // 006127A0 call 0x0011DB70
    if (c.eax == 0) {  // 006127A7 jnz 0x006127B6
        Push(c, c.eax);  // 006127A9 push eax
        Push(c, 0x4F6B3C6u);  // 006127AA push 0x4F6B3C6
        c.ecx = c.esi;  // 006127AF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006127B6);  // 006127B1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 006127B6 pop esi
    return Ret(c);  // 006127B7 ret
}

// BroLvl_pianlupo_SetKeyField_BEE60_612860 (00612860): a piece of FUN_004bed20 (+0x140); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as BroLvl_tunisia_SetKeyField_BEE60, 0x004BEE60, of TUNISIA)
void BroLvl_pianlupo_SetKeyField_BEE60_612860(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00612860 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00612864 push esi
    Push(c, c.eax);  // 00612865 push eax
    CallAt(c, 0x0011DB20, 0x0061286B);  // 00612866 call 0x0011DB20
    c.esi = c.eax;  // 0061286B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0061286D add esp, 0x04
    if (c.esi == 0) {  // 00612872 jnz 0x00612879
        c.esi = 0x922E94u;  // 00612874 mov esi, 0x922E94
    }
    Push(c, 0xCF5A61C0u);  // 00612879 push 0xCF5A61C0
    c.ecx = c.esi;  // 0061287E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00612885);  // 00612880 call 0x0011DB70
    if (c.eax == 0) {  // 00612887 jnz 0x00612896
        Push(c, c.eax);  // 00612889 push eax
        Push(c, 0xCF5A61C0u);  // 0061288A push 0xCF5A61C0
        c.ecx = c.esi;  // 0061288F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00612896);  // 00612891 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00612896 pop esi
    return Ret(c);  // 00612897 ret
}

// Bro_pianlupo__event5_dia_29 (006190C0): calls the script interface's GScr_GetEntArray ("ev5_dia_29"), Scr_HashName ("piano_lupo::event5_dia_29"), the script interface's GScr_GetEntVar, the script interface's GScr_PlaySoundWithNotify ("PIA_E05L29_HAW_ComeOnWere"), the script interface's GScr_GetEntArray ("ev5_dia_29"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released (the same code as Bro_pianlupo__event5_dia_29, 0x00618F70, of PIANLUPO) (the same code as Bro_pianlupo__event5_dia_29, 0x006190C0, of PIANLUPO) (the same code as Bro_pianlupo__event5_dia_29, 0x006190C0, of PIANLUPO)
void Bro_pianlupo__event5_dia_29(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006190C0 push 0xFFFFFFFF
    Push(c, 0x354764u);  // 006190C2 push 0x354764
    c.eax = R32(c.fs_base);  // 006190C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006190CD push eax
    W32(c.fs_base, c.esp);  // 006190CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006190D5 sub esp, 0x0C
    Push(c, c.esi);  // 006190D8 push esi
    Push(c, 0x80F914u);  // 006190D9 push 0x80F914
    c.ecx = c.esp + 0x8u;  // 006190DE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006190E7);  // 006190E2 call 0x0011EB50
    Push(c, 0x0u);  // 006190E7 push 0x00
    Push(c, 0x0u);  // 006190E9 push 0x00
    Push(c, 0x0u);  // 006190EB push 0x00
    c.eax = c.esp + 0x10u;  // 006190ED lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 006190F1 push 0xD786B4C
    Push(c, c.eax);  // 006190F6 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 006190F7 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00619105);  // 006190FF call [0x009221C4]
    c.ecx = c.esp + 0x20u;  // 00619105 lea ecx, [esp+0x20]
    Push(c, 0x80F8F4u);  // 00619109 push 0x80F8F4
    Push(c, c.ecx);  // 0061910E push ecx
    c.esi = c.eax;  // 0061910F mov esi, eax
    CallAt(c, 0x0011D890, 0x00619116);  // 00619111 call 0x0011D890
    c.eax = R32(c.eax);  // 00619116 mov eax, [eax]
    Push(c, c.eax);  // 00619118 push eax
    Push(c, 0xE2A210CFu);  // 00619119 push 0xE2A210CF
    Push(c, c.esi);  // 0061911E push esi
    CallAt(c, R32(0x9221C0u), 0x00619125);  // 0061911F call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 00619125 add esp, 0x28
    c.ecx = c.esp + 0x4u;  // 00619128 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0061912C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00619139);  // 00619134 call 0x0011D640
    Push(c, 0x808850u);  // 00619139 push 0x808850
    c.ecx = c.esp + 0x8u;  // 0061913E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00619147);  // 00619142 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00619147 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0061914D mov eax, [edx+0x880]
    Push(c, 0x0u);  // 00619153 push 0x00
    Push(c, 0x0u);  // 00619155 push 0x00
    c.ecx = c.esp + 0xCu;  // 00619157 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0061915B push ecx
    Push(c, c.eax);  // 0061915C push eax
    W32(c.esp + 0x28u, 0x1u);  // 0061915D mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x92220Cu), 0x0061916B);  // 00619165 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0061916B add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0061916E lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00619172 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0061917F);  // 0061917A call 0x0011D640
    Push(c, 0x80F914u);  // 0061917F push 0x80F914
    c.ecx = c.esp + 0xCu;  // 00619184 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0061918D);  // 00619188 call 0x0011EB50
    Push(c, 0x0u);  // 0061918D push 0x00
    Push(c, 0x0u);  // 0061918F push 0x00
    Push(c, 0x0u);  // 00619191 push 0x00
    c.edx = c.esp + 0x14u;  // 00619193 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00619197 push 0xD786B4C
    Push(c, c.edx);  // 0061919C push edx
    W32(c.esp + 0x2Cu, 0x2u);  // 0061919D mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221C4u), 0x006191AB);  // 006191A5 call [0x009221C4]
    Push(c, 0xCu);  // 006191AB push 0x0C
    c.esi = c.eax;  // 006191AD mov esi, eax
    CallAt(c, R32(0x922928u), 0x006191B5);  // 006191AF call [0x00922928]
    c.esp = c.esp + 0x18u;  // 006191B5 add esp, 0x18
    if (c.eax != 0) {  // 006191BA jz 0x006191CE
        W32(c.eax, 0x7F5BA0u);  // 006191BC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 006191C2 mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 006191C9 mov [eax+0x08], esi
        goto loc_006191D0;  // 006191CC jmp 0x006191D0
    }
    c.eax = 0u;  // 006191CE xor eax, eax
loc_006191D0:
    Push(c, 0x0u);  // 006191D0 push 0x00
    Push(c, c.eax);  // 006191D2 push eax
    Push(c, c.esi);  // 006191D3 push esi
    Push(c, 0x0u);  // 006191D4 push 0x00
    Push(c, 0x0u);  // 006191D6 push 0x00
    Push(c, 0x0u);  // 006191D8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006191E0);  // 006191DA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006191E0 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 006191E3 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006191E7 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006191F4);  // 006191EF call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006191F4 mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 006191F8 pop esi
    W32(c.fs_base, c.ecx);  // 006191F9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00619200 add esp, 0x18
    return Ret(c);  // 00619203 ret
}

// BroLvl_pianlupo_SetKeyField_BEE60_61A730 (0061A730): a piece of FUN_004bed20 (+0x140); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as BroLvl_tunisia_SetKeyField_BEE60, 0x004BEE60, of TUNISIA)
void BroLvl_pianlupo_SetKeyField_BEE60_61A730(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0061A730 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0061A734 push esi
    Push(c, c.eax);  // 0061A735 push eax
    CallAt(c, 0x0011DB20, 0x0061A73B);  // 0061A736 call 0x0011DB20
    c.esi = c.eax;  // 0061A73B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0061A73D add esp, 0x04
    if (c.esi == 0) {  // 0061A742 jnz 0x0061A749
        c.esi = 0x922E94u;  // 0061A744 mov esi, 0x922E94
    }
    Push(c, 0x881DCAFAu);  // 0061A749 push 0x881DCAFA
    c.ecx = c.esi;  // 0061A74E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0061A755);  // 0061A750 call 0x0011DB70
    if (c.eax == 0) {  // 0061A757 jnz 0x0061A766
        Push(c, c.eax);  // 0061A759 push eax
        Push(c, 0x881DCAFAu);  // 0061A75A push 0x881DCAFA
        c.ecx = c.esi;  // 0061A75F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0061A766);  // 0061A761 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0061A766 pop esi
    return Ret(c);  // 0061A767 ret
}

// BroLvl_pianlupo_SetKeyField_BEE60_61A770 (0061A770): a piece of FUN_004bed20 (+0x140); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as BroLvl_tunisia_SetKeyField_BEE60, 0x004BEE60, of TUNISIA)
void BroLvl_pianlupo_SetKeyField_BEE60_61A770(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0061A770 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0061A774 push esi
    Push(c, c.eax);  // 0061A775 push eax
    CallAt(c, 0x0011DB20, 0x0061A77B);  // 0061A776 call 0x0011DB20
    c.esi = c.eax;  // 0061A77B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0061A77D add esp, 0x04
    if (c.esi == 0) {  // 0061A782 jnz 0x0061A789
        c.esi = 0x922E94u;  // 0061A784 mov esi, 0x922E94
    }
    Push(c, 0x2CD7FBD6u);  // 0061A789 push 0x2CD7FBD6
    c.ecx = c.esi;  // 0061A78E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0061A795);  // 0061A790 call 0x0011DB70
    if (c.eax == 0) {  // 0061A797 jnz 0x0061A7A6
        Push(c, c.eax);  // 0061A799 push eax
        Push(c, 0x2CD7FBD6u);  // 0061A79A push 0x2CD7FBD6
        c.ecx = c.esi;  // 0061A79F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0061A7A6);  // 0061A7A1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0061A7A6 pop esi
    return Ret(c);  // 0061A7A7 ret
}

// BroLvl_pianlupo_SetKeyField_BEE60_61A7B0 (0061A7B0): a piece of FUN_004bed20 (+0x140); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as BroLvl_tunisia_SetKeyField_BEE60, 0x004BEE60, of TUNISIA)
void BroLvl_pianlupo_SetKeyField_BEE60_61A7B0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0061A7B0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0061A7B4 push esi
    Push(c, c.eax);  // 0061A7B5 push eax
    CallAt(c, 0x0011DB20, 0x0061A7BB);  // 0061A7B6 call 0x0011DB20
    c.esi = c.eax;  // 0061A7BB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0061A7BD add esp, 0x04
    if (c.esi == 0) {  // 0061A7C2 jnz 0x0061A7C9
        c.esi = 0x922E94u;  // 0061A7C4 mov esi, 0x922E94
    }
    Push(c, 0x875C95E1u);  // 0061A7C9 push 0x875C95E1
    c.ecx = c.esi;  // 0061A7CE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0061A7D5);  // 0061A7D0 call 0x0011DB70
    if (c.eax == 0) {  // 0061A7D7 jnz 0x0061A7E6
        Push(c, c.eax);  // 0061A7D9 push eax
        Push(c, 0x875C95E1u);  // 0061A7DA push 0x875C95E1
        c.ecx = c.esi;  // 0061A7DF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0061A7E6);  // 0061A7E1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0061A7E6 pop esi
    return Ret(c);  // 0061A7E7 ret
}

// Bro_pianlupo__event6_end_mortar_line_6280B0 (006280B0): calls the script interface's GScr_GetEntArray ("ev6_mortar_line_trig_end"), Scr_HashName ("piano_lupo::event6_end_mortar_line"), the script interface's GScr_GetEntVar, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev6_mortar_line_trig_end"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released (the same code as Bro_pianlupo__event6_end_mortar_line, 0x006145B0, of PIANLUPO) (the same code as Bro_pianlupo__event6_end_mortar_line, 0x006280B0, of PIANLUPO) (the same code as Bro_pianlupo__event6_end_mortar_line, 0x00621A30, of PIANLUPO)
void Bro_pianlupo__event6_end_mortar_line_6280B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006280B0 push 0xFFFFFFFF
    Push(c, 0x35559Bu);  // 006280B2 push 0x35559B
    c.eax = R32(c.fs_base);  // 006280B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006280BD push eax
    W32(c.fs_base, c.esp);  // 006280BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006280C5 sub esp, 0x0C
    Push(c, c.esi);  // 006280C8 push esi
    Push(c, 0x810984u);  // 006280C9 push 0x810984
    c.ecx = c.esp + 0x8u;  // 006280CE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006280D7);  // 006280D2 call 0x0011EB50
    Push(c, 0x0u);  // 006280D7 push 0x00
    Push(c, 0x0u);  // 006280D9 push 0x00
    Push(c, 0x0u);  // 006280DB push 0x00
    c.eax = c.esp + 0x10u;  // 006280DD lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 006280E1 push 0xD786B4C
    Push(c, c.eax);  // 006280E6 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 006280E7 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x006280F5);  // 006280EF call [0x009221C4]
    c.ecx = c.esp + 0x20u;  // 006280F5 lea ecx, [esp+0x20]
    Push(c, 0x810960u);  // 006280F9 push 0x810960
    Push(c, c.ecx);  // 006280FE push ecx
    c.esi = c.eax;  // 006280FF mov esi, eax
    CallAt(c, 0x0011D890, 0x00628106);  // 00628101 call 0x0011D890
    c.eax = R32(c.eax);  // 00628106 mov eax, [eax]
    Push(c, c.eax);  // 00628108 push eax
    Push(c, 0xE2A210CFu);  // 00628109 push 0xE2A210CF
    Push(c, c.esi);  // 0062810E push esi
    CallAt(c, R32(0x9221C0u), 0x00628115);  // 0062810F call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 00628115 add esp, 0x28
    c.ecx = c.esp + 0x4u;  // 00628118 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0062811C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00628129);  // 00628124 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00628129 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00628130 jz 0x00628137
        c.eax = c.eax + 0x4u;  // 00628132 add eax, 0x04
        goto loc_00628139;  // 00628135 jmp 0x00628139
    }
    c.eax = 0u;  // 00628137 xor eax, eax
loc_00628139:
    c.esi = R32(c.eax);  // 00628139 mov esi, [eax]
    Push(c, 0xCu);  // 0062813B push 0x0C
    CallAt(c, R32(0x922928u), 0x00628143);  // 0062813D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00628143 add esp, 0x04
    if (c.eax != 0) {  // 00628148 jz 0x0062815C
        W32(c.eax, 0x7F5BA0u);  // 0062814A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61C6A0u);  // 00628150 mov dword ptr [eax+0x04], 0x61C6A0
        W32(c.eax + 0x8u, c.esi);  // 00628157 mov [eax+0x08], esi
        goto loc_0062815E;  // 0062815A jmp 0x0062815E
    }
    c.eax = 0u;  // 0062815C xor eax, eax
loc_0062815E:
    Push(c, 0x0u);  // 0062815E push 0x00
    Push(c, c.eax);  // 00628160 push eax
    Push(c, c.esi);  // 00628161 push esi
    Push(c, 0x0u);  // 00628162 push 0x00
    Push(c, 0x0u);  // 00628164 push 0x00
    Push(c, 0x0u);  // 00628166 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062816E);  // 00628168 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0062816E add esp, 0x18
    Push(c, 0x810984u);  // 00628171 push 0x810984
    c.ecx = c.esp + 0xCu;  // 00628176 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0062817F);  // 0062817A call 0x0011EB50
    Push(c, 0x0u);  // 0062817F push 0x00
    Push(c, 0x0u);  // 00628181 push 0x00
    Push(c, 0x0u);  // 00628183 push 0x00
    c.edx = c.esp + 0x14u;  // 00628185 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00628189 push 0xD786B4C
    Push(c, c.edx);  // 0062818E push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 0062818F mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0062819D);  // 00628197 call [0x009221C4]
    Push(c, 0xCu);  // 0062819D push 0x0C
    c.esi = c.eax;  // 0062819F mov esi, eax
    CallAt(c, R32(0x922928u), 0x006281A7);  // 006281A1 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 006281A7 add esp, 0x18
    if (c.eax != 0) {  // 006281AC jz 0x006281C0
        W32(c.eax, 0x7F5BA0u);  // 006281AE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 006281B4 mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 006281BB mov [eax+0x08], esi
        goto loc_006281C2;  // 006281BE jmp 0x006281C2
    }
    c.eax = 0u;  // 006281C0 xor eax, eax
loc_006281C2:
    Push(c, 0x0u);  // 006281C2 push 0x00
    Push(c, c.eax);  // 006281C4 push eax
    Push(c, c.esi);  // 006281C5 push esi
    Push(c, 0x0u);  // 006281C6 push 0x00
    Push(c, 0x0u);  // 006281C8 push 0x00
    Push(c, 0x0u);  // 006281CA push 0x00
    CallAt(c, R32(0x92216Cu), 0x006281D2);  // 006281CC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006281D2 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 006281D5 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006281D9 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006281E6);  // 006281E1 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006281E6 mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 006281EA pop esi
    W32(c.fs_base, c.ecx);  // 006281EB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 006281F2 add esp, 0x18
    return Ret(c);  // 006281F5 ret
}

// Bro_pianlupo__event6_end_mortar_line_629830 (00629830): calls the script interface's GScr_GetEntArray ("ev6_mortar_line_trig_end"), Scr_HashName ("piano_lupo::event6_end_mortar_line"), the script interface's GScr_GetEntVar, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev6_mortar_line_trig_end"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released (the same code as Bro_pianlupo__event6_end_mortar_line, 0x006145B0, of PIANLUPO) (the same code as Bro_pianlupo__event6_end_mortar_line, 0x00629830, of PIANLUPO) (the same code as Bro_pianlupo__event6_end_mortar_line, 0x00621A30, of PIANLUPO)
void Bro_pianlupo__event6_end_mortar_line_629830(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00629830 push 0xFFFFFFFF
    Push(c, 0x355709u);  // 00629832 push 0x355709
    c.eax = R32(c.fs_base);  // 00629837 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062983D push eax
    W32(c.fs_base, c.esp);  // 0062983E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00629845 sub esp, 0x0C
    Push(c, c.esi);  // 00629848 push esi
    Push(c, 0x810B60u);  // 00629849 push 0x810B60
    c.ecx = c.esp + 0x8u;  // 0062984E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00629857);  // 00629852 call 0x0011EB50
    Push(c, 0x0u);  // 00629857 push 0x00
    Push(c, 0x0u);  // 00629859 push 0x00
    Push(c, 0x0u);  // 0062985B push 0x00
    c.eax = c.esp + 0x10u;  // 0062985D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00629861 push 0xD786B4C
    Push(c, c.eax);  // 00629866 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00629867 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00629875);  // 0062986F call [0x009221C4]
    c.ecx = c.esp + 0x20u;  // 00629875 lea ecx, [esp+0x20]
    Push(c, 0x810B40u);  // 00629879 push 0x810B40
    Push(c, c.ecx);  // 0062987E push ecx
    c.esi = c.eax;  // 0062987F mov esi, eax
    CallAt(c, 0x0011D890, 0x00629886);  // 00629881 call 0x0011D890
    c.eax = R32(c.eax);  // 00629886 mov eax, [eax]
    Push(c, c.eax);  // 00629888 push eax
    Push(c, 0xE2A210CFu);  // 00629889 push 0xE2A210CF
    Push(c, c.esi);  // 0062988E push esi
    CallAt(c, R32(0x9221C0u), 0x00629895);  // 0062988F call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 00629895 add esp, 0x28
    c.ecx = c.esp + 0x4u;  // 00629898 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0062989C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006298A9);  // 006298A4 call 0x0011D640
    c.eax = R32(0x921F04u);  // 006298A9 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 006298B0 jz 0x006298B7
        c.eax = c.eax + 0x4u;  // 006298B2 add eax, 0x04
        goto loc_006298B9;  // 006298B5 jmp 0x006298B9
    }
    c.eax = 0u;  // 006298B7 xor eax, eax
loc_006298B9:
    c.esi = R32(c.eax);  // 006298B9 mov esi, [eax]
    Push(c, 0xCu);  // 006298BB push 0x0C
    CallAt(c, R32(0x922928u), 0x006298C3);  // 006298BD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006298C3 add esp, 0x04
    if (c.eax != 0) {  // 006298C8 jz 0x006298DC
        W32(c.eax, 0x7F5BA0u);  // 006298CA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61E6D0u);  // 006298D0 mov dword ptr [eax+0x04], 0x61E6D0
        W32(c.eax + 0x8u, c.esi);  // 006298D7 mov [eax+0x08], esi
        goto loc_006298DE;  // 006298DA jmp 0x006298DE
    }
    c.eax = 0u;  // 006298DC xor eax, eax
loc_006298DE:
    Push(c, 0x0u);  // 006298DE push 0x00
    Push(c, c.eax);  // 006298E0 push eax
    Push(c, c.esi);  // 006298E1 push esi
    Push(c, 0x0u);  // 006298E2 push 0x00
    Push(c, 0x0u);  // 006298E4 push 0x00
    Push(c, 0x0u);  // 006298E6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006298EE);  // 006298E8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006298EE add esp, 0x18
    Push(c, 0x810B60u);  // 006298F1 push 0x810B60
    c.ecx = c.esp + 0xCu;  // 006298F6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006298FF);  // 006298FA call 0x0011EB50
    Push(c, 0x0u);  // 006298FF push 0x00
    Push(c, 0x0u);  // 00629901 push 0x00
    Push(c, 0x0u);  // 00629903 push 0x00
    c.edx = c.esp + 0x14u;  // 00629905 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00629909 push 0xD786B4C
    Push(c, c.edx);  // 0062990E push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 0062990F mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0062991D);  // 00629917 call [0x009221C4]
    Push(c, 0xCu);  // 0062991D push 0x0C
    c.esi = c.eax;  // 0062991F mov esi, eax
    CallAt(c, R32(0x922928u), 0x00629927);  // 00629921 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00629927 add esp, 0x18
    if (c.eax != 0) {  // 0062992C jz 0x00629940
        W32(c.eax, 0x7F5BA0u);  // 0062992E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 00629934 mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 0062993B mov [eax+0x08], esi
        goto loc_00629942;  // 0062993E jmp 0x00629942
    }
    c.eax = 0u;  // 00629940 xor eax, eax
loc_00629942:
    Push(c, 0x0u);  // 00629942 push 0x00
    Push(c, c.eax);  // 00629944 push eax
    Push(c, c.esi);  // 00629945 push esi
    Push(c, 0x0u);  // 00629946 push 0x00
    Push(c, 0x0u);  // 00629948 push 0x00
    Push(c, 0x0u);  // 0062994A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00629952);  // 0062994C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00629952 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 00629955 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00629959 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00629966);  // 00629961 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00629966 mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 0062996A pop esi
    W32(c.fs_base, c.ecx);  // 0062996B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00629972 add esp, 0x18
    return Ret(c);  // 00629975 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0062FA90) { decomp::BroLvl_pianlupo_RunWithOneEntryArray(ctx); }
DECOMP_FUNC(0062FB20) { decomp::BroLvl_pianlupo_RunWithOneEntryArray_62FB20(ctx); }
DECOMP_FUNC(00632C80) { decomp::BroLvl_pianlupo_Ev6RegularMortarsThread(ctx); }
DECOMP_FUNC(00648500) { decomp::Bro_pianlupo__event6b_spawn_tanks_real(ctx); }
DECOMP_FUNC(00648690) { decomp::BroLvl_pianlupo_Event3MgHideTrigger(ctx); }
DECOMP_FUNC(006076E0) { decomp::BroLvl_pianlupo_SetGoalAndCall9228D4(ctx); }
DECOMP_FUNC(006089A0) { decomp::BroLvl_pianlupo_MoveFriendlyChainTrigger(ctx); }
DECOMP_FUNC(00608D60) { decomp::LevelScript_kasserine_pass_AnimHandles_pianlupo_truck_loaders(ctx); }
DECOMP_FUNC(00608DB0) { decomp::LevelScript_kasserine_pass_AnimHandles_pianlupo_walk_drones(ctx); }
DECOMP_FUNC(00608E70) { decomp::LevelScript_pianlupo_AnimHandles_oran_halftrack_gunner(ctx); }
DECOMP_FUNC(00608EE0) { decomp::LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_PIANLUPO(ctx); }
DECOMP_FUNC(006098A0) { decomp::LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_PIANLUPO_6098A0(ctx); }
DECOMP_FUNC(006098D0) { decomp::LevelScript_kasserine_pass_AnimHandles_pianlupo_wounded(ctx); }
DECOMP_FUNC(00609A20) { decomp::LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_PIANLUPO_609A20(ctx); }
DECOMP_FUNC(00609A50) { decomp::LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_PIANLUPO_609A50(ctx); }
DECOMP_FUNC(00609A80) { decomp::LevelScript_kasserine_pass_AnimHandles_pianlupo_truck_loaders_609A80(ctx); }
DECOMP_FUNC(00609AD0) { decomp::LevelScript_pianlupo_AnimHandles_pianlupo_shooting_drones(ctx); }
DECOMP_FUNC(0060A150) { decomp::BroLvl_pianlupo_AnimCallByNames(ctx); }
DECOMP_FUNC(0060BAE0) { decomp::BroLvl_pianlupo_ActorDeathSetup(ctx); }
DECOMP_FUNC(0060F460) { decomp::BroLvl_pianlupo_Ev5MoveMgTarget(ctx); }
DECOMP_FUNC(006517C0) { decomp::BroLvl_pianlupo_RegisterAnimSetA(ctx); }
DECOMP_FUNC(006519E0) { decomp::BroLvl_pianlupo_RegisterAnimSetA_6519E0(ctx); }
DECOMP_FUNC(00651C00) { decomp::BroLvl_pianlupo_RegisterKey651C00(ctx); }
DECOMP_FUNC(00651D00) { decomp::BroLvl_pianlupo_RegisterKey651D00(ctx); }
DECOMP_FUNC(00651E00) { decomp::BroLvl_pianlupo_RegisterKey651E00(ctx); }
DECOMP_FUNC(00652360) { decomp::BroLvl_pianlupo_RegisterHalftrackGunnerAnims(ctx); }
DECOMP_FUNC(00652900) { decomp::BroLvl_pianlupo_RegisterWillyjeepAnims(ctx); }
DECOMP_FUNC(00653180) { decomp::BroLvl_pianlupo_RegisterQuad50Anims(ctx); }
DECOMP_FUNC(00653230) { decomp::BroLvl_pianlupo_RegisterQuad50Anims_653230(ctx); }
DECOMP_FUNC(0065F680) { decomp::LevelScript_pianlupo_ModuleEntry(ctx); }
DECOMP_FUNC(0065FA80) { decomp::AeThreadFunctor4_ent_str_str_i_PIANLUPO_Ctor(ctx); }
DECOMP_FUNC(0065FB00) { decomp::AeThreadFunctor4_ent_str_str_i_PIANLUPO_Invoke(ctx); }
DECOMP_FUNC(0065FBF0) { decomp::AeThreadFunctor4_ent_ent_str_pathnode_Invoke_PIANLUPO(ctx); }
DECOMP_FUNC(006602B0) { decomp::ScrCall_SendGameMessageBoldCStr_PIANLUPO(ctx); }
DECOMP_FUNC(00660610) { decomp::WaitTilOutputInst2_i_ent_PIANLUPO_VFunc1(ctx); }
DECOMP_FUNC(0061FF80) { decomp::BroLvl_pianlupo_Event3MgHideTrigger_61FF80(ctx); }
DECOMP_FUNC(00621920) { decomp::BroLvl_pianlupo_Event3MgHideTrigger_621920(ctx); }
DECOMP_FUNC(00621A30) { decomp::Bro_pianlupo__event6_end_mortar_line(ctx); }
DECOMP_FUNC(00659820) { decomp::Bro_pianlupo__event6b_spawn_tanks_real_659820(ctx); }
DECOMP_FUNC(00612170) { decomp::ScrField_hefb05f93_PIANLUPO(ctx); }
DECOMP_FUNC(00612230) { decomp::ScrField_fire_sound_IsDefined_PIANLUPO(ctx); }
DECOMP_FUNC(00612350) { decomp::BroLvl_pianlupo_SetKeyField_BEE60(ctx); }
DECOMP_FUNC(00612510) { decomp::ScrField_hefb05f93_PIANLUPO_612510(ctx); }
DECOMP_FUNC(00612560) { decomp::BroLvl_pianlupo_SetKeyField_BEE60_612560(ctx); }
DECOMP_FUNC(006126F0) { decomp::BroLvl_pianlupo_SetKeyField_BEE60_6126F0(ctx); }
DECOMP_FUNC(00612780) { decomp::BroLvl_pianlupo_SetKeyField_BEE60_612780(ctx); }
DECOMP_FUNC(00612860) { decomp::BroLvl_pianlupo_SetKeyField_BEE60_612860(ctx); }
DECOMP_FUNC(006190C0) { decomp::Bro_pianlupo__event5_dia_29(ctx); }
DECOMP_FUNC(0061A730) { decomp::BroLvl_pianlupo_SetKeyField_BEE60_61A730(ctx); }
DECOMP_FUNC(0061A770) { decomp::BroLvl_pianlupo_SetKeyField_BEE60_61A770(ctx); }
DECOMP_FUNC(0061A7B0) { decomp::BroLvl_pianlupo_SetKeyField_BEE60_61A7B0(ctx); }
DECOMP_FUNC(006280B0) { decomp::Bro_pianlupo__event6_end_mortar_line_6280B0(ctx); }
DECOMP_FUNC(00629830) { decomp::Bro_pianlupo__event6_end_mortar_line_629830(ctx); }
