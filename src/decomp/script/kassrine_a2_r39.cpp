// script / KASSRINE mission section, agent 2 round 39: kassrine level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// BroLvl_kassrine_EndOn_ScrIface_Jump9E8 (00539570): calls the script interface's Scr_EndOn, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrField_4A61E3FB_KASSRINE, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Vehicle_SetTurretTargetVec, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrField_5597AE36_KASSRINE, the script interface's Vehicle_GetSpeedMph, _ftol, the script interface's GScr_Vehicle_SetSpeed, Scr_Wait, the script interface's Scr_QueueNotify, the script interface's GScr_Vehicle_FireWeapon, Scr_Wait, the script interface's GScr_Vehicle_SetSpeed, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Vehicle_SetTurretTargetVec, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set (notify hashes 0x744FCCC2, 0x41C80000, 0x3F800000, 0xF394BDFA, 0x40A00000, 0x4A61E3FB, 0x5597AE36)
void BroLvl_kassrine_EndOn_ScrIface_Jump9E8(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x18u;  // 00539570 sub esp, 0x18
    Push(c, c.ebx);  // 00539573 push ebx
    Push(c, c.esi);  // 00539574 push esi
    c.esi = R32(c.esp + 0x24u);  // 00539575 mov esi, [esp+0x24]
    Push(c, c.edi);  // 00539579 push edi
    Push(c, 0x744FCCC2u);  // 0053957A push 0x744FCCC2
    Push(c, c.esi);  // 0053957F push esi
    CallAt(c, R32(0x922188u), 0x00539586);  // 00539580 call [0x00922188]
    Push(c, c.esi);  // 00539586 push esi
    CallAt(c, 0x0011DB20, 0x0053958C);  // 00539587 call 0x0011DB20
    c.edi = c.eax;  // 0053958C mov edi, eax
    c.esp = c.esp + 0xCu;  // 0053958E add esp, 0x0C
    if (c.edi == 0) {  // 00539593 jnz 0x0053959A
        c.edi = 0x922E94u;  // 00539595 mov edi, 0x922E94
    }
    Push(c, 0x744FCCC2u);  // 0053959A push 0x744FCCC2
    c.ecx = c.edi;  // 0053959F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005395A6);  // 005395A1 call 0x0011DB70
    if (c.eax == 0) {  // 005395A8 jnz 0x005395C4
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005395AA mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x28u, uint8_t((c.eax & 0xFF)));  // 005395AF mov byte ptr [esp+0x28], al
        c.ecx = R32(c.esp + 0x28u);  // 005395B3 mov ecx, [esp+0x28]
        Push(c, c.ecx);  // 005395B7 push ecx
        Push(c, 0x744FCCC2u);  // 005395B8 push 0x744FCCC2
        c.ecx = c.edi;  // 005395BD mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005395C4);  // 005395BF call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) {  // 005395C7 jnz 0x0053961C
        Push(c, c.ecx);  // 005395C9 push ecx
        c.eax = c.esp;  // 005395CA mov eax, esp
        W32(c.eax, c.esi);  // 005395CC mov [eax], esi
        CallAt(c, 0x005376E0, 0x005395D3);  // 005395CE call 0x005376E0
        c.edx = R32(c.esp + 0x30u);  // 005395D3 mov edx, [esp+0x30]
        W8(c.eax, uint8_t(0x0u));  // 005395D7 mov byte ptr [eax], 0x00
        Push(c, c.edx);  // 005395DA push edx
        c.eax = c.esp + 0x20u;  // 005395DB lea eax, [esp+0x20]
        Push(c, c.eax);  // 005395DF push eax
        CallAt(c, R32(0x922B20u), 0x005395E6);  // 005395E0 call [0x00922B20]
        c.ecx = R32(c.eax);  // 005395E6 mov ecx, [eax]
        W32(c.esp + 0x18u, c.ecx);  // 005395E8 mov [esp+0x18], ecx
        c.edx = R32(c.eax + 0x4u);  // 005395EC mov edx, [eax+0x04]
        c.ecx = c.esp + 0x18u;  // 005395EF lea ecx, [esp+0x18]
        W32(c.esp + 0x1Cu, c.edx);  // 005395F3 mov [esp+0x1C], edx
        c.eax = R32(c.eax + 0x8u);  // 005395F7 mov eax, [eax+0x08]
        Push(c, c.ecx);  // 005395FA push ecx
        Push(c, c.esi);  // 005395FB push esi
        W32(c.esp + 0x28u, c.eax);  // 005395FC mov [esp+0x28], eax
        CallAt(c, R32(0x9228C8u), 0x00539606);  // 00539600 call [0x009228C8]
        c.esp = c.esp + 0x14u;  // 00539606 add esp, 0x14
        c.eax = 0x3D70A110u;  // 00539609 mov eax, 0x3D70A110
        Push(c, c.eax);  // 0053960E push eax
        Push(c, c.ecx);  // 0053960F push ecx
        c.eax = c.esp;  // 00539610 mov eax, esp
        W32(c.eax, c.esi);  // 00539612 mov [eax], esi
        CallAt(c, 0x0011E570, 0x00539619);  // 00539614 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00539619 add esp, 0x08
    }
    Push(c, c.esi);  // 0053961C push esi
    CallAt(c, 0x0011DB20, 0x00539622);  // 0053961D call 0x0011DB20
    c.edi = c.eax;  // 00539622 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00539624 add esp, 0x04
    if (c.edi == 0) {  // 00539629 jnz 0x00539630
        c.edi = 0x922E94u;  // 0053962B mov edi, 0x922E94
    }
    Push(c, 0x744FCCC2u);  // 00539630 push 0x744FCCC2
    c.ecx = c.edi;  // 00539635 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0053963C);  // 00539637 call 0x0011DB70
    if (c.eax == 0) {  // 0053963E jnz 0x0053965B
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00539640 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x28u, uint8_t((c.edx & 0xFF)));  // 00539646 mov byte ptr [esp+0x28], dl
        c.eax = R32(c.esp + 0x28u);  // 0053964A mov eax, [esp+0x28]
        Push(c, c.eax);  // 0053964E push eax
        Push(c, 0x744FCCC2u);  // 0053964F push 0x744FCCC2
        c.ecx = c.edi;  // 00539654 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0053965B);  // 00539656 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_005396EB;  // 0053965E jnz 0x005396EB
    Push(c, c.ecx);  // 00539664 push ecx
    c.eax = c.esp;  // 00539665 mov eax, esp
    W32(c.eax, c.esi);  // 00539667 mov [eax], esi
    CallAt(c, 0x00537640, 0x0053966E);  // 00539669 call 0x00537640
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x34u)));  // 0053966E mov bl, byte ptr [esp+0x34]
    c.esp = c.esp + 0x4u;  // 00539672 add esp, 0x04
    ua = (c.ebx & 0xFF);
    W8(c.eax, uint8_t(0x1u));  // 00539677 mov byte ptr [eax], 0x01
    c.edi = R32(0x922EC0u);  // 0053967A mov edi, [0x00922EC0]
    if (ua == 0) {  // 00539680 jnz 0x005396AB
        Push(c, c.esi);  // 00539682 push esi
        CallAt(c, R32(0x9228A4u), 0x00539689);  // 00539683 call [0x009228A4]
        CallAt(c, 0x001F0BF4, 0x0053968E);  // 00539689 call 0x001F0BF4
        Push(c, 0x41C80000u);  // 0053968E push 0x41C80000
        Push(c, 0x0u);  // 00539693 push 0x00
        Push(c, c.esi);  // 00539695 push esi
        c.edi = c.eax;  // 00539696 mov edi, eax
        CallAt(c, R32(0x922890u), 0x0053969E);  // 00539698 call [0x00922890]
        Push(c, 0x3F800000u);  // 0053969E push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x005396A8);  // 005396A3 call 0x0011E4F0
        c.esp = c.esp + 0x14u;  // 005396A8 add esp, 0x14
    }
    Push(c, 0xF394BDFAu);  // 005396AB push 0xF394BDFA
    Push(c, c.esi);  // 005396B0 push esi
    CallAt(c, R32(0x9221A4u), 0x005396B7);  // 005396B1 call [0x009221A4]
    Push(c, c.esi);  // 005396B7 push esi
    CallAt(c, R32(0x9228D4u), 0x005396BE);  // 005396B8 call [0x009228D4]
    c.esp = c.esp + 0xCu;  // 005396BE add esp, 0x0C
    if ((c.ebx & 0xFF) != 0) goto loc_005396EB;  // 005396C3 jnz 0x005396EB
    Push(c, 0x3F800000u);  // 005396C5 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005396CF);  // 005396CA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005396CF add esp, 0x04
    Push(c, 0x40A00000u);  // 005396D2 push 0x40A00000
    Push(c, c.ecx);  // 005396D7 push ecx
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 005396D8 cvtsi2ss xmm0, edi
    W32(c.esp, c.xmm[0].u[0]);  // 005396DC movss [esp], xmm0
    Push(c, c.esi);  // 005396E1 push esi
    CallAt(c, R32(0x922890u), 0x005396E8);  // 005396E2 call [0x00922890]
    c.esp = c.esp + 0xCu;  // 005396E8 add esp, 0x0C
loc_005396EB:
    Push(c, c.esi);  // 005396EB push esi
    CallAt(c, 0x0011DB20, 0x005396F1);  // 005396EC call 0x0011DB20
    c.edi = c.eax;  // 005396F1 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005396F3 add esp, 0x04
    if (c.edi == 0) {  // 005396F8 jnz 0x005396FF
        c.edi = 0x922E94u;  // 005396FA mov edi, 0x922E94
    }
    Push(c, 0x4A61E3FBu);  // 005396FF push 0x4A61E3FB
    c.ecx = c.edi;  // 00539704 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0053970B);  // 00539706 call 0x0011DB70
    if (c.eax == 0) {  // 0053970D jnz 0x0053972A
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0053970F mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x28u, uint8_t((c.ecx & 0xFF)));  // 00539715 mov byte ptr [esp+0x28], cl
        c.edx = R32(c.esp + 0x28u);  // 00539719 mov edx, [esp+0x28]
        Push(c, c.edx);  // 0053971D push edx
        Push(c, 0x4A61E3FBu);  // 0053971E push 0x4A61E3FB
        c.ecx = c.edi;  // 00539723 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0053972A);  // 00539725 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 0053972A mov byte ptr [eax], 0x01
    c.eax = R32(0x921E04u);  // 0053972D mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00539732 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 00539738 push ecx
    c.edx = c.esp + 0x1Cu;  // 00539739 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0053973D push edx
    CallAt(c, R32(0x922B20u), 0x00539744);  // 0053973E call [0x00922B20]
    c.ecx = R32(c.eax);  // 00539744 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 00539746 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 0053974A mov edx, [eax+0x04]
    c.ecx = c.esp + 0x14u;  // 0053974D lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.edx);  // 00539751 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 00539755 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00539758 push ecx
    Push(c, c.esi);  // 00539759 push esi
    W32(c.esp + 0x24u, c.eax);  // 0053975A mov [esp+0x24], eax
    CallAt(c, R32(0x9228C8u), 0x00539764);  // 0053975E call [0x009228C8]
    Push(c, c.esi);  // 00539764 push esi
    CallAt(c, 0x0011DB20, 0x0053976A);  // 00539765 call 0x0011DB20
    c.esi = c.eax;  // 0053976A mov esi, eax
    c.esp = c.esp + 0x14u;  // 0053976C add esp, 0x14
    if (c.esi == 0) {  // 00539771 jnz 0x00539778
        c.esi = 0x922E94u;  // 00539773 mov esi, 0x922E94
    }
    Push(c, 0x5597AE36u);  // 00539778 push 0x5597AE36
    c.ecx = c.esi;  // 0053977D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00539784);  // 0053977F call 0x0011DB70
    if (c.eax == 0) {  // 00539786 jnz 0x005397A3
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00539788 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x28u, uint8_t((c.edx & 0xFF)));  // 0053978E mov byte ptr [esp+0x28], dl
        c.eax = R32(c.esp + 0x28u);  // 00539792 mov eax, [esp+0x28]
        Push(c, c.eax);  // 00539796 push eax
        Push(c, 0x5597AE36u);  // 00539797 push 0x5597AE36
        c.ecx = c.esi;  // 0053979C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005397A3);  // 0053979E call 0x0011EA10
    }
    c.edi = Pop(c);  // 005397A3 pop edi
    c.esi = Pop(c);  // 005397A4 pop esi
    W8(c.eax, uint8_t(0x0u));  // 005397A5 mov byte ptr [eax], 0x00
    c.ebx = Pop(c);  // 005397A8 pop ebx
    c.esp = c.esp + 0x18u;  // 005397A9 add esp, 0x18
    return Ret(c);  // 005397AC ret
}

// BroLvl_kasserine_Ev01Medics (0053F4F0): calls the script interface's G_CreateCodNote ("medics"), Scr_WaitTill, the script interface's G_StartCodNote, the script interface's GScr_GetEntArray ("ev01_medic_scene_jeep"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_Delete (3 times), the script interface's GScr_GetEntArray ("ev01_medic_scene_stretcher"), the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("ev01_medic_scene_jeep"), the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_kasserine_Ev01Medics(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0053F4F0 push 0xFFFFFFFF
    Push(c, 0x34A4B0u);  // 0053F4F2 push 0x34A4B0
    c.eax = R32(c.fs_base);  // 0053F4F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053F4FD push eax
    W32(c.fs_base, c.esp);  // 0053F4FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0053F505 sub esp, 0x08
    Push(c, c.esi);  // 0053F508 push esi
    Push(c, c.edi);  // 0053F509 push edi
    Push(c, 0x80379Cu);  // 0053F50A push 0x80379C
    c.ecx = c.esp + 0xCu;  // 0053F50F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0053F518);  // 0053F513 call 0x0011EB50
    c.eax = R32(c.esp + 0x8u);  // 0053F518 mov eax, [esp+0x08]
    ua = c.eax;
    W32(c.esp + 0x18u, 0x0u);  // 0053F51E mov dword ptr [esp+0x18], 0x00
    if (ua != 0) {  // 0053F526 jz 0x0053F52D
        c.eax = c.eax + 0x6u;  // 0053F528 add eax, 0x06
        goto loc_0053F52F;  // 0053F52B jmp 0x0053F52F
    }
    c.eax = 0u;  // 0053F52D xor eax, eax
loc_0053F52F:
    Push(c, 0x1u);  // 0053F52F push 0x01
    Push(c, 0x0u);  // 0053F531 push 0x00
    Push(c, 0x0u);  // 0053F533 push 0x00
    Push(c, 0xB69BB36u);  // 0053F535 push 0xB69BB36
    Push(c, c.eax);  // 0053F53A push eax
    CallAt(c, R32(0x922A30u), 0x0053F541);  // 0053F53B call [0x00922A30]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0053F541 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0053F544 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0053F547 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0053F54B mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 0053F54D mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0053F556);  // 0053F551 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0053F556 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0053F55D jz 0x0053F564
        c.ecx = c.eax + 0x4u;  // 0053F55F lea ecx, [eax+0x04]
        goto loc_0053F566;  // 0053F562 jmp 0x0053F566
    }
    c.ecx = 0u;  // 0053F564 xor ecx, ecx
loc_0053F566:
    c.eax = 0xB69BB36u;  // 0053F566 mov eax, 0xB69BB36
    Push(c, c.eax);  // 0053F56B push eax
    Push(c, c.ecx);  // 0053F56C push ecx
    c.ecx = R32(c.ecx);  // 0053F56D mov ecx, [ecx]
    c.eax = c.esp;  // 0053F56F mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0053F571 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0053F575 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0053F57C);  // 0053F577 call 0x0011E570
    Push(c, 0x0u);  // 0053F57C push 0x00
    Push(c, 0x26B1ABDAu);  // 0053F57E push 0x26B1ABDA
    Push(c, c.esi);  // 0053F583 push esi
    CallAt(c, R32(0x922A34u), 0x0053F58A);  // 0053F584 call [0x00922A34]
    c.esp = c.esp + 0x14u;  // 0053F58A add esp, 0x14
    Push(c, 0x80267Cu);  // 0053F58D push 0x80267C
    c.ecx = c.esp + 0xCu;  // 0053F592 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0053F59B);  // 0053F596 call 0x0011EB50
    Push(c, 0x0u);  // 0053F59B push 0x00
    Push(c, 0x0u);  // 0053F59D push 0x00
    Push(c, 0x0u);  // 0053F59F push 0x00
    c.edx = c.esp + 0x14u;  // 0053F5A1 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0053F5A5 push 0xD786B4C
    Push(c, c.edx);  // 0053F5AA push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 0053F5AB mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0053F5B9);  // 0053F5B3 call [0x009221C4]
    Push(c, 0xCu);  // 0053F5B9 push 0x0C
    c.esi = c.eax;  // 0053F5BB mov esi, eax
    CallAt(c, R32(0x922928u), 0x0053F5C3);  // 0053F5BD call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0053F5C3 add esp, 0x18
    if (c.eax != 0) {  // 0053F5C8 jz 0x0053F5DC
        W32(c.eax, 0x7F5BA0u);  // 0053F5CA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x533FA0u);  // 0053F5D0 mov dword ptr [eax+0x04], 0x533FA0
        W32(c.eax + 0x8u, c.esi);  // 0053F5D7 mov [eax+0x08], esi
        goto loc_0053F5DE;  // 0053F5DA jmp 0x0053F5DE
    }
    c.eax = 0u;  // 0053F5DC xor eax, eax
loc_0053F5DE:
    Push(c, 0x0u);  // 0053F5DE push 0x00
    Push(c, c.eax);  // 0053F5E0 push eax
    Push(c, c.esi);  // 0053F5E1 push esi
    Push(c, 0x0u);  // 0053F5E2 push 0x00
    Push(c, 0x0u);  // 0053F5E4 push 0x00
    Push(c, 0x0u);  // 0053F5E6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053F5EE);  // 0053F5E8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0053F5EE add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0053F5F1 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 0053F5F5 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0053F5FE);  // 0053F5F9 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0053F5FE mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0053F605 jz 0x0053F60C
        c.ecx = c.eax + 0x4u;  // 0053F607 lea ecx, [eax+0x04]
        goto loc_0053F60E;  // 0053F60A jmp 0x0053F60E
    }
    c.ecx = 0u;  // 0053F60C xor ecx, ecx
loc_0053F60E:
    c.eax = 0x26B1ABDAu;  // 0053F60E mov eax, 0x26B1ABDA
    Push(c, c.eax);  // 0053F613 push eax
    Push(c, c.ecx);  // 0053F614 push ecx
    c.ecx = R32(c.ecx);  // 0053F615 mov ecx, [ecx]
    c.eax = c.esp;  // 0053F617 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0053F619 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0053F61D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0053F624);  // 0053F61F call 0x0011E570
    c.edx = R32(0x921E04u);  // 0053F624 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x918u);  // 0053F62A mov eax, [edx+0x918]
    Push(c, c.eax);  // 0053F630 push eax
    CallAt(c, R32(0x922540u), 0x0053F637);  // 0053F631 call [0x00922540]
    c.eax = R32(0x921E04u);  // 0053F637 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x8ACu);  // 0053F63C mov eax, [eax+0x8AC]
    Push(c, c.eax);  // 0053F642 push eax
    CallAt(c, R32(0x922540u), 0x0053F649);  // 0053F643 call [0x00922540]
    c.ecx = R32(0x921E04u);  // 0053F649 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x99Cu);  // 0053F64F mov eax, [ecx+0x99C]
    Push(c, c.eax);  // 0053F655 push eax
    CallAt(c, R32(0x922540u), 0x0053F65C);  // 0053F656 call [0x00922540]
    c.esp = c.esp + 0x14u;  // 0053F65C add esp, 0x14
    Push(c, 0x802660u);  // 0053F65F push 0x802660
    c.ecx = c.esp + 0xCu;  // 0053F664 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0053F66D);  // 0053F668 call 0x0011EB50
    Push(c, 0x0u);  // 0053F66D push 0x00
    Push(c, 0x0u);  // 0053F66F push 0x00
    Push(c, 0x0u);  // 0053F671 push 0x00
    c.edx = c.esp + 0x14u;  // 0053F673 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0053F677 push 0xD786B4C
    Push(c, c.edx);  // 0053F67C push edx
    W32(c.esp + 0x2Cu, 0x2u);  // 0053F67D mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221C4u), 0x0053F68B);  // 0053F685 call [0x009221C4]
    Push(c, c.eax);  // 0053F68B push eax
    CallAt(c, R32(0x922540u), 0x0053F692);  // 0053F68C call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0053F692 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0053F695 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 0053F699 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0053F6A2);  // 0053F69D call 0x0011D640
    Push(c, 0x80267Cu);  // 0053F6A2 push 0x80267C
    c.ecx = c.esp + 0x10u;  // 0053F6A7 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0053F6B0);  // 0053F6AB call 0x0011EB50
    Push(c, 0x0u);  // 0053F6B0 push 0x00
    Push(c, 0x0u);  // 0053F6B2 push 0x00
    Push(c, 0x0u);  // 0053F6B4 push 0x00
    c.eax = c.esp + 0x18u;  // 0053F6B6 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0053F6BA push 0xD786B4C
    Push(c, c.eax);  // 0053F6BF push eax
    W32(c.esp + 0x2Cu, 0x3u);  // 0053F6C0 mov dword ptr [esp+0x2C], 0x03
    CallAt(c, R32(0x9221C4u), 0x0053F6CE);  // 0053F6C8 call [0x009221C4]
    Push(c, c.eax);  // 0053F6CE push eax
    CallAt(c, R32(0x922540u), 0x0053F6D5);  // 0053F6CF call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0053F6D5 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 0053F6D8 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.edi);  // 0053F6DC mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0053F6E5);  // 0053F6E0 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0053F6E5 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0053F6E9 pop edi
    W32(c.fs_base, c.ecx);  // 0053F6EA mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0053F6F1 pop esi
    c.esp = c.esp + 0x14u;  // 0053F6F2 add esp, 0x14
    return Ret(c);  // 0053F6F5 ret
}

// BroLvl_kassrine_Wait_ScrIface_Jump9E8_targetname (005447AD): calls Scr_Wait, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, a tail jump to 0x5447A3, ScrString_CopyAppendInt ("targetname"), the script interface's GScr_GetVehicleNode, the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, BroLvl_kassrine_ScrIface_Jump9E8_ScriptKeyTable_Find, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_Wait, the script interface's Scr_QueueNotify (notify hashes 0x3A6C2307, 0x3E4CCCCD, 0x40800000, 0xBB9D630F, 0xFFFFFFFF); in an SEH frame, its script strings released
void BroLvl_kassrine_Wait_ScrIface_Jump9E8_targetname(X86Context& c) {
    goto loc_005447AD;
loc_005447A3:
    CallAt(c, 0x0011E4F0, 0x005447A8);  // 005447A3 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005447A8 add esp, 0x04
    goto loc_005447B0;  // 005447AB jmp 0x005447B0
loc_005447AD:
    c.ecx = c.ecx;  // 005447AD lea ecx, [ecx]
loc_005447B0:
    Push(c, c.esi);  // 005447B0 push esi
    CallAt(c, 0x0011DB20, 0x005447B6);  // 005447B1 call 0x0011DB20
    c.edi = c.eax;  // 005447B6 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005447B8 add esp, 0x04
    if (c.edi == 0) {  // 005447BD jnz 0x005447C4
        c.edi = 0x922E94u;  // 005447BF mov edi, 0x922E94
    }
    Push(c, 0x3A6C2307u);  // 005447C4 push 0x3A6C2307
    c.ecx = c.edi;  // 005447C9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005447D0);  // 005447CB call 0x0011DB70
    if (c.eax == 0) {  // 005447D2 jnz 0x005447EF
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 005447D4 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x30u, uint8_t((c.edx & 0xFF)));  // 005447DA mov byte ptr [esp+0x30], dl
        c.eax = R32(c.esp + 0x30u);  // 005447DE mov eax, [esp+0x30]
        Push(c, c.eax);  // 005447E2 push eax
        Push(c, 0x3A6C2307u);  // 005447E3 push 0x3A6C2307
        c.ecx = c.edi;  // 005447E8 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005447EF);  // 005447EA call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 005447F2 jz 0x005447FB
        Push(c, 0x3E4CCCCDu);  // 005447F4 push 0x3E4CCCCD
        goto loc_005447A3;  // 005447F9 jmp 0x005447A3
    }
    Push(c, 0x82DDA8u);  // 005447FB push 0x82DDA8
    c.ecx = c.esp + 0x34u;  // 00544800 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x00544809);  // 00544804 call 0x0011EB50
    Push(c, c.ebp);  // 00544809 push ebp
    c.ecx = c.esp + 0x10u;  // 0054480A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0054480E push ecx
    c.edx = c.esp + 0x1Cu;  // 0054480F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00544813 push edx
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 00544814 mov byte ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011B1C0, 0x0054481E);  // 00544819 call 0x0011B1C0
    Push(c, 0x0u);  // 0054481E push 0x00
    Push(c, 0x0u);  // 00544820 push 0x00
    c.ecx = c.esp + 0x44u;  // 00544822 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00544826 push ecx
    Push(c, c.eax);  // 00544827 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 00544828 mov byte ptr [esp+0x3C], 0x04
    CallAt(c, R32(0x9221D0u), 0x00544833);  // 0054482D call [0x009221D0]
    c.esp = c.esp + 0x1Cu;  // 00544833 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 00544836 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 0054483A mov [esp+0x10], eax
    W8(c.esp + 0x20u, uint8_t(0x3u));  // 0054483E mov byte ptr [esp+0x20], 0x03
    CallAt(c, 0x0011D640, 0x00544848);  // 00544843 call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 00544848 lea ecx, [esp+0x30]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 0054484C mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x00544856);  // 00544851 call 0x0011D640
    c.edx = c.esp + 0x10u;  // 00544856 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0054485A push edx
    Push(c, c.esi);  // 0054485B push esi
    CallAt(c, R32(0x92287Cu), 0x00544862);  // 0054485C call [0x0092287C]
    Push(c, c.esi);  // 00544862 push esi
    CallAt(c, R32(0x922880u), 0x00544869);  // 00544863 call [0x00922880]
    c.esp = c.esp + 0xCu;  // 00544869 add esp, 0x0C
    if (c.ebp == 0) {  // 0054486E jnz 0x00544888
        Push(c, c.ecx);  // 00544870 push ecx
        c.eax = c.esp;  // 00544871 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 00544873 mov [esp+0x34], esp
        W32(c.eax, 0x19u);  // 00544877 mov dword ptr [eax], 0x19
        Push(c, c.ecx);  // 0054487D push ecx
        c.eax = c.esp;  // 0054487E mov eax, esp
        W32(c.eax, 0xCu);  // 00544880 mov dword ptr [eax], 0x0C
        goto loc_005448C0;  // 00544886 jmp 0x005448C0
    }
    if (c.ebp == 0x1u) {  // 0054488B jnz 0x005448A5
        Push(c, c.ecx);  // 0054488D push ecx
        c.eax = c.esp;  // 0054488E mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 00544890 mov [esp+0x34], esp
        W32(c.eax, 0x19u);  // 00544894 mov dword ptr [eax], 0x19
        Push(c, c.ecx);  // 0054489A push ecx
        c.eax = c.esp;  // 0054489B mov eax, esp
        W32(c.eax, 0x8u);  // 0054489D mov dword ptr [eax], 0x08
        goto loc_005448C0;  // 005448A3 jmp 0x005448C0
    }
    if (c.ebp != 0x2u) goto loc_005448D5;  // 005448A8 jnz 0x005448D5
    Push(c, c.ecx);  // 005448AA push ecx
    c.eax = c.esp;  // 005448AB mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005448AD mov [esp+0x34], esp
    W32(c.eax, 0x19u);  // 005448B1 mov dword ptr [eax], 0x19
    Push(c, c.ecx);  // 005448B7 push ecx
    c.eax = c.esp;  // 005448B8 mov eax, esp
    W32(c.eax, 0x4u);  // 005448BA mov dword ptr [eax], 0x04
loc_005448C0:
    W32(c.esp + 0x38u, c.esp);  // 005448C0 mov [esp+0x38], esp
    Push(c, c.ecx);  // 005448C4 push ecx
    c.eax = c.esp;  // 005448C5 mov eax, esp
    W32(c.eax, c.esi);  // 005448C7 mov [eax], esi
    W32(c.esp + 0x3Cu, c.esp);  // 005448C9 mov [esp+0x3C], esp
    CallAt(c, 0x005394F0, 0x005448D2);  // 005448CD call 0x005394F0
    c.esp = c.esp + 0xCu;  // 005448D2 add esp, 0x0C
loc_005448D5:
    Push(c, c.esi);  // 005448D5 push esi
    CallAt(c, 0x0011DB20, 0x005448DB);  // 005448D6 call 0x0011DB20
    c.edi = c.eax;  // 005448DB mov edi, eax
    c.esp = c.esp + 0x4u;  // 005448DD add esp, 0x04
    if (c.edi == 0) {  // 005448E2 jnz 0x005448E9
        c.edi = 0x922E94u;  // 005448E4 mov edi, 0x922E94
    }
    Push(c, 0x3A6C2307u);  // 005448E9 push 0x3A6C2307
    c.ecx = c.edi;  // 005448EE mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005448F5);  // 005448F0 call 0x0011DB70
    if (c.eax == 0) {  // 005448F7 jnz 0x00544913
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005448F9 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x30u, uint8_t((c.eax & 0xFF)));  // 005448FE mov byte ptr [esp+0x30], al
        c.ecx = R32(c.esp + 0x30u);  // 00544902 mov ecx, [esp+0x30]
        Push(c, c.ecx);  // 00544906 push ecx
        Push(c, 0x3A6C2307u);  // 00544907 push 0x3A6C2307
        c.ecx = c.edi;  // 0054490C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00544913);  // 0054490E call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 00544913 mov byte ptr [eax], 0x01
    c.eax = 0x485DE552u;  // 00544916 mov eax, 0x485DE552
    Push(c, c.eax);  // 0054491B push eax
    Push(c, c.ecx);  // 0054491C push ecx
    c.eax = c.esp;  // 0054491D mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0054491F mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 00544923 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0054492A);  // 00544925 call 0x0011E570
    Push(c, c.esi);  // 0054492A push esi
    CallAt(c, 0x0011DB20, 0x00544930);  // 0054492B call 0x0011DB20
    c.esi = c.eax;  // 00544930 mov esi, eax
    c.esp = c.esp + 0xCu;  // 00544932 add esp, 0x0C
    if (c.esi == 0) {  // 00544937 jnz 0x0054493E
        c.esi = 0x922E94u;  // 00544939 mov esi, 0x922E94
    }
    Push(c, 0x3A6C2307u);  // 0054493E push 0x3A6C2307
    c.ecx = c.esi;  // 00544943 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0054494A);  // 00544945 call 0x0011DB70
    if (c.eax == 0) {  // 0054494C jnz 0x00544969
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0054494E mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x30u, uint8_t((c.edx & 0xFF)));  // 00544954 mov byte ptr [esp+0x30], dl
        c.eax = R32(c.esp + 0x30u);  // 00544958 mov eax, [esp+0x30]
        Push(c, c.eax);  // 0054495C push eax
        Push(c, 0x3A6C2307u);  // 0054495D push 0x3A6C2307
        c.ecx = c.esi;  // 00544962 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00544969);  // 00544964 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 00544969 mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0x2Cu);  // 0054496C mov eax, [esp+0x2C]
    if (c.eax != 0) goto loc_005449A7;  // 00544972 jnz 0x005449A7
    if (c.ebp != 0x2u) goto loc_005449A7;  // 00544977 jnz 0x005449A7
    Push(c, 0x40800000u);  // 00544979 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x00544983);  // 0054497E call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 00544983 mov eax, [0x00921E04]
    c.esp = c.esp + 0x4u;  // 00544988 add esp, 0x04
    if (c.eax != 0) {  // 0054498D jz 0x00544994
        c.eax = c.eax + 0x4u;  // 0054498F add eax, 0x04
        goto loc_00544996;  // 00544992 jmp 0x00544996
    }
    c.eax = 0u;  // 00544994 xor eax, eax
loc_00544996:
    c.eax = R32(c.eax);  // 00544996 mov eax, [eax]
    Push(c, 0xBB9D630Fu);  // 00544998 push 0xBB9D630F
    Push(c, c.eax);  // 0054499D push eax
    CallAt(c, R32(0x9221A4u), 0x005449A4);  // 0054499E call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005449A4 add esp, 0x08
loc_005449A7:
    c.ecx = c.esp + 0xCu;  // 005449A7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 005449AB mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005449B8);  // 005449B3 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 005449B8 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 005449BC pop edi
    c.esi = Pop(c);  // 005449BD pop esi
    W32(c.fs_base, c.ecx);  // 005449BE mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005449C5 pop ebp
    c.esp = c.esp + 0x18u;  // 005449C6 add esp, 0x18
    return Ret(c);  // 005449C9 ret
}

// BroLvl_kasserine_Event6Hanomag (00544B50): calls the script interface's GScr_SpawnVehicle ("halftrack", "ev06_hanomag", "v_hanomag_desert"), the script interface's GScr_Vehicle_Clear200, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_DisconnectPaths, the script interface's GScr_GetEntArray ("ev07_hanomag_guy_trigger"), Scr_WaitTill, Scr_GetEntArray ("ev07_hanomag_guy"), DynArray_Resize, the script interface's GScr_ForceSpawn, Scr_Free; sets to 1 the bytes +0x48, +0x44 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_HanomagMg42; in an SEH frame, its script strings released
void BroLvl_kasserine_Event6Hanomag(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00544B50 push 0xFFFFFFFF
    Push(c, 0x34A950u);  // 00544B52 push 0x34A950
    c.eax = R32(c.fs_base);  // 00544B57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00544B5D push eax
    W32(c.fs_base, c.esp);  // 00544B5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00544B65 sub esp, 0x34
    Push(c, c.ebx);  // 00544B68 push ebx
    Push(c, c.esi);  // 00544B69 push esi
    Push(c, 0x803CC4u);  // 00544B6A push 0x803CC4
    c.ecx = c.esp + 0x14u;  // 00544B6F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00544B78);  // 00544B73 call 0x0011EB50
    c.ebx = 0u;  // 00544B78 xor ebx, ebx
    Push(c, 0x803CB4u);  // 00544B7A push 0x803CB4
    c.ecx = c.esp + 0x10u;  // 00544B7F lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.ebx);  // 00544B83 mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x00544B8C);  // 00544B87 call 0x0011EB50
    Push(c, 0x803CA0u);  // 00544B8C push 0x803CA0
    c.ecx = c.esp + 0xCu;  // 00544B91 lea ecx, [esp+0x0C]
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 00544B95 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011EB50, 0x00544B9F);  // 00544B9A call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00544B9F xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x7F6198u));  // 00544BA2 movss xmm1, dword ptr [0x007F6198]
    c.eax = R32(0x921E04u);  // 00544BAA mov eax, [0x00921E04]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00544BAF movss [esp+0x24], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00544BB5 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x803C9Cu));  // 00544BBB movss xmm0, dword ptr [0x00803C9C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00544BC3 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x803C98u));  // 00544BC9 movss xmm0, dword ptr [0x00803C98]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00544BD1 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83EDCCu));  // 00544BD7 movss xmm0, dword ptr [0x0083EDCC]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00544BDF movss [esp+0x28], xmm1
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00544BE5 movss [esp+0x38], xmm0
    c.eax = R32(c.eax + 0x900u);  // 00544BEB mov eax, [eax+0x900]
    Push(c, c.eax);  // 00544BF1 push eax
    c.ecx = c.esp + 0x28u;  // 00544BF2 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00544BF6 push ecx
    c.edx = c.esp + 0x38u;  // 00544BF7 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00544BFB push edx
    c.eax = c.esp + 0x1Cu;  // 00544BFC lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00544C00 push eax
    c.ecx = c.esp + 0x1Cu;  // 00544C01 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00544C05 push ecx
    c.edx = c.esp + 0x1Cu;  // 00544C06 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00544C0A push edx
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 00544C0B mov byte ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x9222FCu), 0x00544C16);  // 00544C10 call [0x009222FC]
    c.ecx = R32(0x921E04u);  // 00544C16 mov ecx, [0x00921E04]
    W32(c.ecx + 0x8ECu, c.eax);  // 00544C1C mov [ecx+0x8EC], eax
    c.esp = c.esp + 0x18u;  // 00544C22 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 00544C25 lea ecx, [esp+0x08]
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 00544C29 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011D640, 0x00544C33);  // 00544C2E call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00544C33 lea ecx, [esp+0x0C]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00544C37 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x00544C40);  // 00544C3B call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00544C40 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00544C44 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00544C51);  // 00544C4C call 0x0011D640
    c.edx = R32(0x921E04u);  // 00544C51 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x8ECu);  // 00544C57 mov eax, [edx+0x8EC]
    Push(c, c.eax);  // 00544C5D push eax
    CallAt(c, R32(0x9228B0u), 0x00544C64);  // 00544C5E call [0x009228B0]
    c.eax = R32(0x921E04u);  // 00544C64 mov eax, [0x00921E04]
    c.esi = R32(c.eax + 0x8ECu);  // 00544C69 mov esi, [eax+0x8EC]
    Push(c, 0x10u);  // 00544C6F push 0x10
    CallAt(c, R32(0x922928u), 0x00544C77);  // 00544C71 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00544C77 add esp, 0x08
    if (c.eax != c.ebx) {  // 00544C7C jz 0x00544C97
        W32(c.eax, 0x7F4A1Cu);  // 00544C7E mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x53BEE0u);  // 00544C84 mov dword ptr [eax+0x04], 0x53BEE0
        W32(c.eax + 0x8u, c.esi);  // 00544C8B mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x5u);  // 00544C8E mov dword ptr [eax+0x0C], 0x05
        goto loc_00544C99;  // 00544C95 jmp 0x00544C99
    }
    c.eax = 0u;  // 00544C97 xor eax, eax
loc_00544C99:
    Push(c, c.ebx);  // 00544C99 push ebx
    Push(c, c.eax);  // 00544C9A push eax
    Push(c, c.esi);  // 00544C9B push esi
    Push(c, c.ebx);  // 00544C9C push ebx
    Push(c, c.ebx);  // 00544C9D push ebx
    Push(c, c.ebx);  // 00544C9E push ebx
    CallAt(c, R32(0x92216Cu), 0x00544CA5);  // 00544C9F call [0x0092216C]
    c.ecx = R32(0x921E04u);  // 00544CA5 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x8ECu);  // 00544CAB mov eax, [ecx+0x8EC]
    Push(c, c.eax);  // 00544CB1 push eax
    CallAt(c, R32(0x922570u), 0x00544CB8);  // 00544CB2 call [0x00922570]
    c.esp = c.esp + 0x1Cu;  // 00544CB8 add esp, 0x1C
    Push(c, 0x803C7Cu);  // 00544CBB push 0x803C7C
    c.ecx = c.esp + 0x14u;  // 00544CC0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00544CC9);  // 00544CC4 call 0x0011EB50
    Push(c, c.ebx);  // 00544CC9 push ebx
    Push(c, c.ebx);  // 00544CCA push ebx
    Push(c, c.ebx);  // 00544CCB push ebx
    c.edx = c.esp + 0x1Cu;  // 00544CCC lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00544CD0 push 0xD786B4C
    Push(c, c.edx);  // 00544CD5 push edx
    W32(c.esp + 0x58u, 0x3u);  // 00544CD6 mov dword ptr [esp+0x58], 0x03
    CallAt(c, R32(0x9221C4u), 0x00544CE4);  // 00544CDE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00544CE4 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00544CE7 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00544CEB mov esi, eax
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00544CED mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00544CFA);  // 00544CF5 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00544CFA mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00544CFF push eax
    Push(c, c.ecx);  // 00544D00 push ecx
    c.eax = c.esp;  // 00544D01 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00544D03 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00544D07 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00544D0E);  // 00544D09 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00544D0E add esp, 0x08
    W32(c.esp + 0x18u, c.ebx);  // 00544D11 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00544D15 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 00544D19 mov [esp+0x20], ebx
    Push(c, 0x803C68u);  // 00544D1D push 0x803C68
    c.ecx = c.esp + 0x18u;  // 00544D22 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, 0x4u);  // 00544D26 mov dword ptr [esp+0x48], 0x04
    CallAt(c, 0x0011EB50, 0x00544D33);  // 00544D2E call 0x0011EB50
    Push(c, c.ebx);  // 00544D33 push ebx
    c.ecx = c.esp + 0x1Cu;  // 00544D34 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00544D38 push ecx
    c.eax = 0xD786B4Cu;  // 00544D39 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00544D3E push eax
    c.edx = c.esp + 0x20u;  // 00544D3F lea edx, [esp+0x20]
    Push(c, c.edx);  // 00544D43 push edx
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 00544D44 mov byte ptr [esp+0x54], 0x05
    CallAt(c, 0x0011F5D0, 0x00544D4E);  // 00544D49 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00544D4E add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00544D51 lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 00544D55 mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011D640, 0x00544D5F);  // 00544D5A call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 00544D5F mov eax, [esp+0x20]
    c.ecx = 0u;  // 00544D63 xor ecx, ecx
    c.esi = 0u;  // 00544D65 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00544D69 setnle cl
    if (c.ecx == c.ebx) goto loc_00544DB2;  // 00544D6E jz 0x00544DB2
loc_00544D70:
    if (c.esi < c.eax) {  // 00544D72 jnb 0x00544D7D
        c.eax = R32(c.esp + 0x18u);  // 00544D74 mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 00544D78 lea eax, [eax+esi*4]
        goto loc_00544D95;  // 00544D7B jmp 0x00544D95
    }
    c.eax = c.esi + 0x1u;  // 00544D7D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00544D80 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00544D83 push ecx
    Push(c, c.eax);  // 00544D84 push eax
    c.ecx = c.esp + 0x20u;  // 00544D85 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00544D8E);  // 00544D89 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00544D8E mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 00544D92 lea eax, [edx+esi*4]
loc_00544D95:
    c.eax = R32(c.eax);  // 00544D95 mov eax, [eax]
    Push(c, c.ebx);  // 00544D97 push ebx
    Push(c, c.eax);  // 00544D98 push eax
    CallAt(c, R32(0x922520u), 0x00544D9F);  // 00544D99 call [0x00922520]
    c.eax = R32(c.esp + 0x28u);  // 00544D9F mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 00544DA3 add esp, 0x08
    c.esi = c.esi + 1u;  // 00544DA6 inc esi
    c.ecx = 0u;  // 00544DA7 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00544DAB setl cl
    if (c.ecx != c.ebx) goto loc_00544D70;  // 00544DB0 jnz 0x00544D70
loc_00544DB2:
    c.eax = R32(c.esp + 0x18u);  // 00544DB2 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00544DB8 mov dword ptr [esp+0x44], 0xFFFFFFFF
    if (ua != ub) {  // 00544DC0 jz 0x00544DCB
        Push(c, c.eax);  // 00544DC2 push eax
        CallAt(c, 0x002F5E10, 0x00544DC8);  // 00544DC3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00544DC8 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 00544DCB mov ecx, [esp+0x3C]
    c.esi = Pop(c);  // 00544DCF pop esi
    W32(c.fs_base, c.ecx);  // 00544DD0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00544DD7 pop ebx
    c.esp = c.esp + 0x40u;  // 00544DD8 add esp, 0x40
    return Ret(c);  // 00544DDB ret
}

// BroLvl_kassrine_Free_GetAI_axis (00546ACE): calls Scr_Free (2 times), the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's GScr_IsTouching, DynArray_Resize, the script interface's GScr_IsSentient, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize (2 times), the script interface's GScr_IsTouching, Scr_Wait, a tail jump to 0x546A80; sets to 1 the byte +0x34 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kassrine_Free_GetAI_axis(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_00546ACE;
loc_00546A80:
    c.esi = R32(c.esp + 0x28u);  // 00546A80 mov esi, [esp+0x28]
    if (c.esi != c.ebp) goto loc_00546AD4;  // 00546A86 jnz 0x00546AD4
    if ((c.ebx & 0xFF) == 0) goto loc_00546ADB;  // 00546A8A jz 0x00546ADB
    c.eax = R32(c.esp + 0x14u);  // 00546A8C mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 00546A92 mov byte ptr [esp+0x34], 0x00
    if (ua != ub) {  // 00546A97 jz 0x00546AA2
        Push(c, c.eax);  // 00546A99 push eax
        CallAt(c, 0x002F5E10, 0x00546A9F);  // 00546A9A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00546A9F add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 00546AA2 mov eax, [esp+0x20]
    c.edi = Pop(c);  // 00546AA6 pop edi
    c.esi = Pop(c);  // 00546AA7 pop esi
    ua = c.eax; ub = c.ebp;
    c.ebp = Pop(c);  // 00546AAA pop ebp
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00546AAB mov dword ptr [esp+0x28], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00546AB3 pop ebx
    if (ua != ub) {  // 00546AB4 jz 0x00546ABF
        Push(c, c.eax);  // 00546AB6 push eax
        CallAt(c, 0x002F5E10, 0x00546ABC);  // 00546AB7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00546ABC add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 00546ABF mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 00546AC3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00546ACA add esp, 0x28
    return Ret(c);  // 00546ACD ret
loc_00546ACE:
    c.edi = c.edi;  // 00546ACE mov edi, edi
loc_00546AD0:
    if (c.esi == c.ebp) goto loc_00546AD7;  // 00546AD2 jz 0x00546AD7
loc_00546AD4:
    c.esi = c.esi - 1u;  // 00546AD4 dec esi
    if (c.esi != 0) goto loc_00546AD0;  // 00546AD5 jnz 0x00546AD0
loc_00546AD7:
    W32(c.esp + 0x28u, c.esi);  // 00546AD7 mov [esp+0x28], esi
loc_00546ADB:
    Push(c, 0x83208Cu);  // 00546ADB push 0x83208C
    c.ecx = c.esp + 0x14u;  // 00546AE0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00546AE9);  // 00546AE4 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 00546AE9 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00546AED push edx
    c.eax = c.esp + 0x18u;  // 00546AEE lea eax, [esp+0x18]
    Push(c, c.eax);  // 00546AF2 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 00546AF3 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x9223D0u), 0x00546AFE);  // 00546AF8 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00546AFE add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00546B01 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00546B05 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x00546B0F);  // 00546B0A call 0x0011D640
    c.eax = R32(c.esp + 0x1Cu);  // 00546B0F mov eax, [esp+0x1C]
    if (int32_t(c.eax) <= int32_t(c.ebp)) goto loc_00546C23;  // 00546B15 jle 0x00546C23
    c.edi = 0u;  // 00546B1B xor edi, edi
    c.esi = 0x1u;  // 00546B1D mov esi, 0x01
loc_00546B22:
    c.ebx = c.esi - 0x1u;  // 00546B22 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 00546B27 jnb 0x00546B32
        c.ecx = R32(c.esp + 0x14u);  // 00546B29 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 00546B2D lea eax, [edi+ecx*1]
        goto loc_00546B46;  // 00546B30 jmp 0x00546B46
    }
    c.edx = c.esi + 0x3u;  // 00546B32 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00546B35 push edx
    Push(c, c.esi);  // 00546B36 push esi
    c.ecx = c.esp + 0x1Cu;  // 00546B37 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00546B40);  // 00546B3B call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 00546B40 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 00546B44 add eax, edi
loc_00546B46:
    c.ecx = R32(c.esp + 0x3Cu);  // 00546B46 mov ecx, [esp+0x3C]
    c.eax = R32(c.eax);  // 00546B4A mov eax, [eax]
    Push(c, c.ecx);  // 00546B4C push ecx
    Push(c, c.eax);  // 00546B4D push eax
    CallAt(c, R32(0x922530u), 0x00546B54);  // 00546B4E call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00546B54 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00546C0C;  // 00546B59 jz 0x00546C0C
    if (c.ebx < R32(c.esp + 0x1Cu)) {  // 00546B63 jnb 0x00546B6E
        c.edx = R32(c.esp + 0x14u);  // 00546B65 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 00546B69 lea eax, [edi+edx*1]
        goto loc_00546B83;  // 00546B6C jmp 0x00546B83
    }
    c.eax = c.esi + 0x3u;  // 00546B6E lea eax, [esi+0x03]
    Push(c, c.eax);  // 00546B71 push eax
    Push(c, c.esi);  // 00546B72 push esi
    c.ecx = c.esp + 0x1Cu;  // 00546B73 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00546B7C);  // 00546B77 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 00546B7C mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 00546B80 lea eax, [edi+ecx*1]
loc_00546B83:
    c.eax = R32(c.eax);  // 00546B83 mov eax, [eax]
    Push(c, c.eax);  // 00546B85 push eax
    CallAt(c, R32(0x922220u), 0x00546B8C);  // 00546B86 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 00546B8C add esp, 0x04
    if (c.eax == 0) goto loc_00546C0C;  // 00546B91 jz 0x00546C0C
    if (c.ebx < R32(c.esp + 0x1Cu)) {  // 00546B97 jnb 0x00546BA2
        c.edx = R32(c.esp + 0x14u);  // 00546B99 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 00546B9D lea eax, [edi+edx*1]
        goto loc_00546BB7;  // 00546BA0 jmp 0x00546BB7
    }
    c.eax = c.esi + 0x3u;  // 00546BA2 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00546BA5 push eax
    Push(c, c.esi);  // 00546BA6 push esi
    c.ecx = c.esp + 0x1Cu;  // 00546BA7 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00546BB0);  // 00546BAB call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 00546BB0 mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 00546BB4 lea eax, [edi+ecx*1]
loc_00546BB7:
    c.eax = R32(c.eax);  // 00546BB7 mov eax, [eax]
    Push(c, c.eax);  // 00546BB9 push eax
    CallAt(c, R32(0x922210u), 0x00546BC0);  // 00546BBA call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00546BC0 add esp, 0x04
    if (c.eax == 0) goto loc_00546C0C;  // 00546BC5 jz 0x00546C0C
    if (c.ebx < R32(c.esp + 0x1Cu)) {  // 00546BCB jnb 0x00546BD6
        c.edx = R32(c.esp + 0x14u);  // 00546BCD mov edx, [esp+0x14]
        c.ebp = c.edi + c.edx * 1;  // 00546BD1 lea ebp, [edi+edx*1]
        goto loc_00546BEB;  // 00546BD4 jmp 0x00546BEB
    }
    c.eax = c.esi + 0x3u;  // 00546BD6 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00546BD9 push eax
    Push(c, c.esi);  // 00546BDA push esi
    c.ecx = c.esp + 0x1Cu;  // 00546BDB lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00546BE4);  // 00546BDF call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 00546BE4 mov ecx, [esp+0x14]
    c.ebp = c.edi + c.ecx * 1;  // 00546BE8 lea ebp, [edi+ecx*1]
loc_00546BEB:
    c.ebx = R32(c.esp + 0x28u);  // 00546BEB mov ebx, [esp+0x28]
    c.edx = c.ebx + 0x4u;  // 00546BEF lea edx, [ebx+0x04]
    Push(c, c.edx);  // 00546BF2 push edx
    c.eax = c.ebx + 0x1u;  // 00546BF3 lea eax, [ebx+0x01]
    Push(c, c.eax);  // 00546BF6 push eax
    c.ecx = c.esp + 0x28u;  // 00546BF7 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00546C00);  // 00546BFB call 0x00015A90
    c.ecx = R32(c.ebp);  // 00546C00 mov ecx, [ebp]
    c.edx = R32(c.esp + 0x20u);  // 00546C03 mov edx, [esp+0x20]
    W32(c.edx + c.ebx * 4, c.ecx);  // 00546C07 mov [edx+ebx*4], ecx
    c.ebp = 0u;  // 00546C0A xor ebp, ebp
loc_00546C0C:
    c.eax = R32(c.esp + 0x1Cu);  // 00546C0C mov eax, [esp+0x1C]
    c.esi = c.esi + 1u;  // 00546C10 inc esi
    c.ecx = c.esi - 0x1u;  // 00546C11 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00546C14 add edi, 0x04
    if (int32_t(c.ecx) < int32_t(c.eax)) goto loc_00546B22;  // 00546C19 jl 0x00546B22
    c.esi = R32(c.esp + 0x28u);  // 00546C1F mov esi, [esp+0x28]
loc_00546C23:
    c.edx = R32(0x921E04u);  // 00546C23 mov edx, [0x00921E04]
    c.ecx = R32(c.esp + 0x3Cu);  // 00546C29 mov ecx, [esp+0x3C]
    c.eax = R32(c.edx + 0x7F8u);  // 00546C2D mov eax, [edx+0x7F8]
    Push(c, c.ecx);  // 00546C33 push ecx
    Push(c, c.eax);  // 00546C34 push eax
    CallAt(c, R32(0x922530u), 0x00546C3B);  // 00546C35 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00546C3B add esp, 0x08
    ua = c.esi; ub = c.ebp;
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00546C40 mov bl, al
    if (ua == ub) {  // 00546C42 jnz 0x00546C4C
        if ((c.ebx & 0xFF) != 0) goto loc_00546A80;  // 00546C46 jnz 0x00546A80
    }
    Push(c, 0x3F000000u);  // 00546C4C push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00546C56);  // 00546C51 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00546C56 add esp, 0x04
    goto loc_00546A80;  // 00546C59 jmp 0x00546A80
}

// BroLvl_kasserine_Event2InvasionWindows (00548320): calls Scr_EndOnString ("death"), the script interface's GScr_IsSentient, the script interface's GScr_IsAlive, ScrField_A1635522_KASSRINE, Scr_StartThreadFunctor1, ScrField_A1635522_KASSRINE, ScrObj_SetHandle_D0C, the script interface's Scr_RandomInt, ScrIface_Call1CC ("targetname", "ev02_invasion_use_window00"), BroLvl_kasserine_GoToNodeUntilNear_WaitLoop_531B70, ScrIface_Call1CC ("targetname", "ev02_invasion_use_window01"), BroLvl_kasserine_GoToNodeUntilNear_WaitLoop_531B70, BroLvl_kasserine_Ev02SeekPlayer, the script interface's Ent_SetSightFlags; sets to 1 the bytes +0x24, +0x20 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_Event2InvasionWindows(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00548320 push 0xFFFFFFFF
    Push(c, 0x34AB93u);  // 00548322 push 0x34AB93
    c.eax = R32(c.fs_base);  // 00548327 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0054832D push eax
    W32(c.fs_base, c.esp);  // 0054832E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00548335 sub esp, 0x10
    Push(c, c.esi);  // 00548338 push esi
    Push(c, c.edi);  // 00548339 push edi
    Push(c, 0x0u);  // 0054833A push 0x00
    c.ecx = c.esp + 0x14u;  // 0054833C lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x00548345);  // 00548340 call 0x0011D5D0
    c.esi = R32(c.esp + 0x28u);  // 00548345 mov esi, [esp+0x28]
    Push(c, 0x831F60u);  // 00548349 push 0x831F60
    Push(c, c.ecx);  // 0054834E push ecx
    c.eax = c.esp;  // 0054834F mov eax, esp
    W32(c.esp + 0x28u, 0x0u);  // 00548351 mov dword ptr [esp+0x28], 0x00
    W32(c.esp + 0x14u, c.esp);  // 00548359 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0054835D mov [eax], esi
    CallAt(c, 0x0011D930, 0x00548364);  // 0054835F call 0x0011D930
    Push(c, c.esi);  // 00548364 push esi
    CallAt(c, R32(0x922214u), 0x0054836B);  // 00548365 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0054836B add esp, 0x0C
    if (c.eax == 0) goto loc_0054855F;  // 00548370 jz 0x0054855F
    Push(c, c.esi);  // 00548376 push esi
    CallAt(c, R32(0x922220u), 0x0054837D);  // 00548377 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 0054837D add esp, 0x04
    if (c.eax == 0) goto loc_0054855F;  // 00548382 jz 0x0054855F
    Push(c, c.esi);  // 00548388 push esi
    CallAt(c, R32(0x922210u), 0x0054838F);  // 00548389 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0054838F add esp, 0x04
    if (c.eax == 0) goto loc_0054855F;  // 00548394 jz 0x0054855F
    Push(c, c.ecx);  // 0054839A push ecx
    c.eax = c.esp;  // 0054839B mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0054839D mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 005483A1 mov [eax], esi
    CallAt(c, 0x00537780, 0x005483A8);  // 005483A3 call 0x00537780
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005483A8 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 005483AA add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_0054855F;  // 005483AF jnz 0x0054855F
    c.eax = R32(0x921E04u);  // 005483B5 mov eax, [0x00921E04]
    c.edi = R32(c.eax + 0x92Cu);  // 005483BA mov edi, [eax+0x92C]
    c.edx = R32(0x8C8D20u);  // 005483C0 mov edx, [0x008C8D20]
    c.ecx = 0u;  // 005483C6 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.edx)) ? 1u : 0u);  // 005483CA setl cl
    if (c.ecx == 0) goto loc_0054855F;  // 005483CF jz 0x0054855F
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x96Du)));  // 005483D5 mov cl, byte ptr [eax+0x96D]
    if ((c.ecx & 0xFF) != 0) goto loc_0054855F;  // 005483DD jnz 0x0054855F
    Push(c, c.ecx);  // 005483E3 push ecx
    W32(c.esp + 0x10u, c.esp);  // 005483E4 mov [esp+0x10], esp
    c.edi = c.edi + 1u;  // 005483E8 inc edi
    W32(c.eax + 0x92Cu, c.edi);  // 005483E9 mov [eax+0x92C], edi
    c.eax = c.esp;  // 005483EF mov eax, esp
    Push(c, 0x534040u);  // 005483F1 push 0x534040
    Push(c, 0x0u);  // 005483F6 push 0x00
    Push(c, 0x0u);  // 005483F8 push 0x00
    Push(c, 0x0u);  // 005483FA push 0x00
    Push(c, 0x0u);  // 005483FC push 0x00
    W32(c.eax, c.esi);  // 005483FE mov [eax], esi
    CallAt(c, 0x0011A910, 0x00548405);  // 00548400 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 00548405 add esp, 0x14
    c.eax = c.esp;  // 00548408 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0054840A mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0054840E mov [eax], esi
    CallAt(c, 0x00537780, 0x00548415);  // 00548410 call 0x00537780
    LoadSS(c, 0, R32(0x83F0DCu));  // 00548415 movss xmm0, dword ptr [0x0083F0DC]
    W8(c.eax, uint8_t(0x1u));  // 0054841D mov byte ptr [eax], 0x01
    c.esp = c.esp + 0x4u;  // 00548420 add esp, 0x04
    c.eax = c.esp + 0x8u;  // 00548423 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00548427 push eax
    c.ecx = c.esp + 0x2Cu;  // 00548428 lea ecx, [esp+0x2C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0054842C movss [esp+0x0C], xmm0
    CallAt(c, 0x0011A1E0, 0x00548437);  // 00548432 call 0x0011A1E0
    Push(c, 0x64u);  // 00548437 push 0x64
    CallAt(c, R32(0x92222Cu), 0x0054843F);  // 00548439 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0054843F add esp, 0x04
    if (int32_t(c.eax) < int32_t(0x32u)) {  // 00548445 jnl 0x00548541
        Push(c, 0x82DDA8u);  // 0054844B push 0x82DDA8
        c.ecx = c.esp + 0xCu;  // 00548450 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x00548459);  // 00548454 call 0x0011EB50
        Push(c, 0x803D90u);  // 00548459 push 0x803D90
        c.ecx = c.esp + 0x2Cu;  // 0054845E lea ecx, [esp+0x2C]
        W8(c.esp + 0x24u, uint8_t(0x1u));  // 00548462 mov byte ptr [esp+0x24], 0x01
        CallAt(c, 0x0011EB50, 0x0054846C);  // 00548467 call 0x0011EB50
        c.ecx = c.esp + 0x8u;  // 0054846C lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00548470 push ecx
        c.edx = c.esp + 0x2Cu;  // 00548471 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 00548475 push edx
        c.eax = c.esp + 0x14u;  // 00548476 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0054847A push eax
        W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 0054847B mov byte ptr [esp+0x2C], 0x02
        CallAt(c, 0x0011A310, 0x00548485);  // 00548480 call 0x0011A310
        c.esp = c.esp + 0xCu;  // 00548485 add esp, 0x0C
        c.ecx = c.esp + 0x28u;  // 00548488 lea ecx, [esp+0x28]
        W8(c.esp + 0x20u, uint8_t(0x1u));  // 0054848C mov byte ptr [esp+0x20], 0x01
        CallAt(c, 0x0011D640, 0x00548496);  // 00548491 call 0x0011D640
        c.ecx = c.esp + 0x8u;  // 00548496 lea ecx, [esp+0x08]
        W8(c.esp + 0x20u, uint8_t(0x0u));  // 0054849A mov byte ptr [esp+0x20], 0x00
        CallAt(c, 0x0011D640, 0x005484A4);  // 0054849F call 0x0011D640
        Push(c, c.ecx);  // 005484A4 push ecx
        c.ecx = R32(c.esp + 0x10u);  // 005484A5 mov ecx, [esp+0x10]
        c.eax = c.esp;  // 005484A9 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 005484AB mov [esp+0x2C], esp
        Push(c, c.ecx);  // 005484AF push ecx
        Push(c, c.ecx);  // 005484B0 push ecx
        W32(c.eax, 0x1000u);  // 005484B1 mov dword ptr [eax], 0x1000
        c.eax = c.esp;  // 005484B7 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 005484B9 mov [esp+0x34], esp
        W32(c.eax, c.esi);  // 005484BD mov [eax], esi
        CallAt(c, 0x00531B70, 0x005484C4);  // 005484BF call 0x00531B70
        c.esp = c.esp + 0xCu;  // 005484C4 add esp, 0x0C
        Push(c, 0x82DDA8u);  // 005484C7 push 0x82DDA8
        c.ecx = c.esp + 0xCu;  // 005484CC lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x005484D5);  // 005484D0 call 0x0011EB50
        Push(c, 0x803D74u);  // 005484D5 push 0x803D74
        c.ecx = c.esp + 0x2Cu;  // 005484DA lea ecx, [esp+0x2C]
        W8(c.esp + 0x24u, uint8_t(0x3u));  // 005484DE mov byte ptr [esp+0x24], 0x03
        CallAt(c, 0x0011EB50, 0x005484E8);  // 005484E3 call 0x0011EB50
        c.edx = c.esp + 0x8u;  // 005484E8 lea edx, [esp+0x08]
        Push(c, c.edx);  // 005484EC push edx
        c.eax = c.esp + 0x2Cu;  // 005484ED lea eax, [esp+0x2C]
        Push(c, c.eax);  // 005484F1 push eax
        c.ecx = c.esp + 0x14u;  // 005484F2 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 005484F6 push ecx
        W8(c.esp + 0x2Cu, uint8_t(0x4u));  // 005484F7 mov byte ptr [esp+0x2C], 0x04
        CallAt(c, 0x0011A310, 0x00548501);  // 005484FC call 0x0011A310
        c.edi = R32(c.eax);  // 00548501 mov edi, [eax]
        c.esp = c.esp + 0xCu;  // 00548503 add esp, 0x0C
        c.ecx = c.esp + 0x28u;  // 00548506 lea ecx, [esp+0x28]
        W8(c.esp + 0x20u, uint8_t(0x3u));  // 0054850A mov byte ptr [esp+0x20], 0x03
        CallAt(c, 0x0011D640, 0x00548514);  // 0054850F call 0x0011D640
        c.ecx = c.esp + 0x8u;  // 00548514 lea ecx, [esp+0x08]
        W8(c.esp + 0x20u, uint8_t(0x0u));  // 00548518 mov byte ptr [esp+0x20], 0x00
        CallAt(c, 0x0011D640, 0x00548522);  // 0054851D call 0x0011D640
        Push(c, c.ecx);  // 00548522 push ecx
        c.eax = c.esp;  // 00548523 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 00548525 mov [esp+0x18], esp
        Push(c, c.edi);  // 00548529 push edi
        Push(c, c.ecx);  // 0054852A push ecx
        W32(c.eax, 0x1000u);  // 0054852B mov dword ptr [eax], 0x1000
        c.eax = c.esp;  // 00548531 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 00548533 mov [esp+0x20], esp
        W32(c.eax, c.esi);  // 00548537 mov [eax], esi
        CallAt(c, 0x00531B70, 0x0054853E);  // 00548539 call 0x00531B70
        c.esp = c.esp + 0xCu;  // 0054853E add esp, 0x0C
    }
    Push(c, c.ecx);  // 00548541 push ecx
    c.eax = c.esp;  // 00548542 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00548544 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00548548 mov [eax], esi
    CallAt(c, 0x005405D0, 0x0054854F);  // 0054854A call 0x005405D0
    Push(c, 0x0u);  // 0054854F push 0x00
    Push(c, 0x0u);  // 00548551 push 0x00
    Push(c, 0x0u);  // 00548553 push 0x00
    Push(c, c.esi);  // 00548555 push esi
    CallAt(c, R32(0x9223A0u), 0x0054855C);  // 00548556 call [0x009223A0]
    c.esp = c.esp + 0x14u;  // 0054855C add esp, 0x14
loc_0054855F:
    c.ecx = c.esp + 0x10u;  // 0054855F lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00548563 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00548570);  // 0054856B call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00548570 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00548574 pop edi
    W32(c.fs_base, c.ecx);  // 00548575 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0054857C pop esi
    c.esp = c.esp + 0x1Cu;  // 0054857D add esp, 0x1C
    return Ret(c);  // 00548580 ret
}

// BroLvl_kassrine_Wait_GetEntArray_ev06_pinched_germans (00549850): calls Scr_Wait, Scr_GetEntArray ("ev06_pinched_germans"), DynArray_Resize, the script interface's GScr_ForceSpawn, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitFrames, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; sets to 1 the byte +0x38 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_Event6PinchedGermans, BroLvl_kasserine_Ev06PinchedGermans; in an SEH frame, its script strings released
void BroLvl_kassrine_Wait_GetEntArray_ev06_pinched_germans(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00549850 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00549856 push 0xFFFFFFFF
    Push(c, 0x34AC53u);  // 00549858 push 0x34AC53
    Push(c, c.eax);  // 0054985D push eax
    c.eax = R32(0x921E04u);  // 0054985E mov eax, [0x00921E04]
    W32(c.fs_base, c.esp);  // 00549863 mov fs:[0x00000000], esp
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x960u)));  // 0054986A mov cl, byte ptr [eax+0x960]
    c.esp = c.esp - 0x10u;  // 00549870 sub esp, 0x10
    ua = (c.ecx & 0xFF);
    Push(c, c.ebx);  // 00549875 push ebx
    Push(c, c.ebp);  // 00549876 push ebp
    Push(c, c.esi);  // 00549877 push esi
    Push(c, c.edi);  // 00549878 push edi
    if (ua != 0) goto loc_0054989C;  // 00549879 jnz 0x0054989C
    goto loc_00549880;  // 0054987B jmp 0x00549880
loc_00549880:
    Push(c, 0x3E4CCCCDu);  // 00549880 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0054988A);  // 00549885 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0054988A mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x960u)));  // 0054988F mov cl, byte ptr [eax+0x960]
    c.esp = c.esp + 0x4u;  // 00549895 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00549880;  // 0054989A jz 0x00549880
loc_0054989C:
    c.edi = 0u;  // 0054989C xor edi, edi
    W8(c.eax + 0x8E8u, uint8_t(0x0u));  // 0054989E mov byte ptr [eax+0x8E8], 0x00
    W32(c.esp + 0x14u, c.edi);  // 005498A5 mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.edi);  // 005498A9 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 005498AD mov [esp+0x1C], edi
    Push(c, 0x803CE8u);  // 005498B1 push 0x803CE8
    c.ecx = c.esp + 0x14u;  // 005498B6 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.edi);  // 005498BA mov [esp+0x2C], edi
    CallAt(c, 0x0011EB50, 0x005498C3);  // 005498BE call 0x0011EB50
    Push(c, c.edi);  // 005498C3 push edi
    c.ecx = c.esp + 0x18u;  // 005498C4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005498C8 push ecx
    c.eax = 0x2D36ED4Eu;  // 005498C9 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005498CE push eax
    c.edx = c.esp + 0x1Cu;  // 005498CF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005498D3 push edx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 005498D4 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011F5D0, 0x005498DE);  // 005498D9 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005498DE add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005498E1 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 005498E5 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x005498EF);  // 005498EA call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 005498EF mov ecx, [esp+0x1C]
    c.eax = 0u;  // 005498F3 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 005498F7 setnle al
    if (c.eax == c.edi) goto loc_005499DC;  // 005498FC jz 0x005499DC
    c.esi = 0x1u;  // 00549902 mov esi, 0x01
loc_00549907:
    c.ebx = c.esi - 0x1u;  // 00549907 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 0054990C jnb 0x00549916
        c.eax = R32(c.esp + 0x14u);  // 0054990E mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 00549912 add eax, edi
        goto loc_0054992B;  // 00549914 jmp 0x0054992B
    }
    c.ecx = c.esi + 0x3u;  // 00549916 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00549919 push ecx
    Push(c, c.esi);  // 0054991A push esi
    c.ecx = c.esp + 0x1Cu;  // 0054991B lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00549924);  // 0054991F call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00549924 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 00549928 lea eax, [edi+edx*1]
loc_0054992B:
    c.eax = R32(c.eax);  // 0054992B mov eax, [eax]
    Push(c, 0x0u);  // 0054992D push 0x00
    Push(c, c.eax);  // 0054992F push eax
    CallAt(c, R32(0x922520u), 0x00549936);  // 00549930 call [0x00922520]
    c.ebp = c.eax;  // 00549936 mov ebp, eax
    c.eax = R32(c.esp + 0x24u);  // 00549938 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0054993C add esp, 0x08
    if (c.ebx < c.eax) {  // 00549941 jnb 0x0054994B
        c.eax = R32(c.esp + 0x14u);  // 00549943 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 00549947 add eax, edi
        goto loc_00549960;  // 00549949 jmp 0x00549960
    }
    c.ecx = c.esi + 0x3u;  // 0054994B lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0054994E push ecx
    Push(c, c.esi);  // 0054994F push esi
    c.ecx = c.esp + 0x1Cu;  // 00549950 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00549959);  // 00549954 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00549959 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 0054995D lea eax, [edi+edx*1]
loc_00549960:
    W32(c.eax, c.ebp);  // 00549960 mov [eax], ebp
    if (c.ebx < R32(c.esp + 0x1Cu)) {  // 00549966 jnb 0x00549970
        c.eax = R32(c.esp + 0x14u);  // 00549968 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 0054996C add eax, edi
        goto loc_00549985;  // 0054996E jmp 0x00549985
    }
    c.ecx = c.esi + 0x3u;  // 00549970 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00549973 push ecx
    Push(c, c.esi);  // 00549974 push esi
    c.ecx = c.esp + 0x1Cu;  // 00549975 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0054997E);  // 00549979 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 0054997E mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 00549982 lea eax, [edi+edx*1]
loc_00549985:
    c.ebp = R32(c.eax);  // 00549985 mov ebp, [eax]
    Push(c, 0x10u);  // 00549987 push 0x10
    CallAt(c, R32(0x922928u), 0x0054998F);  // 00549989 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054998F add esp, 0x04
    if (c.eax != 0) {  // 00549994 jz 0x005499AB
        W32(c.eax, 0x7F4A1Cu);  // 00549996 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x539940u);  // 0054999C mov dword ptr [eax+0x04], 0x539940
        W32(c.eax + 0x8u, c.ebp);  // 005499A3 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.ebx);  // 005499A6 mov [eax+0x0C], ebx
        goto loc_005499AD;  // 005499A9 jmp 0x005499AD
    }
    c.eax = 0u;  // 005499AB xor eax, eax
loc_005499AD:
    Push(c, 0x0u);  // 005499AD push 0x00
    Push(c, c.eax);  // 005499AF push eax
    Push(c, c.ebp);  // 005499B0 push ebp
    Push(c, 0x0u);  // 005499B1 push 0x00
    Push(c, 0x0u);  // 005499B3 push 0x00
    Push(c, 0x0u);  // 005499B5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005499BD);  // 005499B7 call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 005499BD mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 005499C1 add esp, 0x18
    c.esi = c.esi + 1u;  // 005499C4 inc esi
    c.edx = 0u;  // 005499C5 xor edx, edx
    c.eax = c.esi - 0x1u;  // 005499C7 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005499CA add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005499CF setl dl
    c.eax = c.edx;  // 005499D2 mov eax, edx
    if (c.eax != 0) goto loc_00549907;  // 005499D6 jnz 0x00549907
loc_005499DC:
    Push(c, 0x0u);  // 005499DC push 0x00
    CallAt(c, 0x0011E540, 0x005499E3);  // 005499DE call 0x0011E540
    c.eax = R32(0x921E04u);  // 005499E3 mov eax, [0x00921E04]
    c.esp = c.esp + 0x4u;  // 005499E8 add esp, 0x04
    if (c.eax != 0) {  // 005499ED jz 0x005499F4
        c.eax = c.eax + 0x4u;  // 005499EF add eax, 0x04
        goto loc_005499F6;  // 005499F2 jmp 0x005499F6
    }
    c.eax = 0u;  // 005499F4 xor eax, eax
loc_005499F6:
    c.esi = R32(c.eax);  // 005499F6 mov esi, [eax]
    Push(c, 0xCu);  // 005499F8 push 0x0C
    CallAt(c, R32(0x922928u), 0x00549A00);  // 005499FA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00549A00 add esp, 0x04
    if (c.eax != 0) {  // 00549A05 jz 0x00549A19
        W32(c.eax, 0x7F5BA0u);  // 00549A07 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x544FD0u);  // 00549A0D mov dword ptr [eax+0x04], 0x544FD0
        W32(c.eax + 0x8u, c.esi);  // 00549A14 mov [eax+0x08], esi
        goto loc_00549A1B;  // 00549A17 jmp 0x00549A1B
    }
    c.eax = 0u;  // 00549A19 xor eax, eax
loc_00549A1B:
    Push(c, 0x0u);  // 00549A1B push 0x00
    Push(c, c.eax);  // 00549A1D push eax
    Push(c, c.esi);  // 00549A1E push esi
    Push(c, 0x0u);  // 00549A1F push 0x00
    Push(c, 0x0u);  // 00549A21 push 0x00
    Push(c, 0x0u);  // 00549A23 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00549A2B);  // 00549A25 call [0x0092216C]
    c.eax = R32(c.esp + 0x2Cu);  // 00549A2B mov eax, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 00549A2F add esp, 0x18
    ua = c.eax;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00549A34 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != 0) {  // 00549A3C jz 0x00549A47
        Push(c, c.eax);  // 00549A3E push eax
        CallAt(c, 0x002F5E10, 0x00549A44);  // 00549A3F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00549A44 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 00549A47 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 00549A4B pop edi
    c.esi = Pop(c);  // 00549A4C pop esi
    c.ebp = Pop(c);  // 00549A4D pop ebp
    W32(c.fs_base, c.ecx);  // 00549A4E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00549A55 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00549A56 add esp, 0x1C
    return Ret(c);  // 00549A59 ret
}

// BroLvl_kassrine_GetEntArray_EndOn_ev03_first_house_cleared (0054F7D0): calls the script interface's GScr_GetEntArray ("ev03_first_house_cleared"), the script interface's Scr_EndOn, Scr_WaitTill, Scr_HashScriptString, the script interface's Scr_QueueNotify, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, Scr_StartThread_ent_str_str_u_u_KASSRINE (notify hashes 0xFFFFFFFF, 0x3D6AC69D, 0x639E6AD3); sets to 1 the byte +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kassrine_GetEntArray_EndOn_ev03_first_house_cleared(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0054F7D0 push 0xFFFFFFFF
    Push(c, 0x34AFE2u);  // 0054F7D2 push 0x34AFE2
    c.eax = R32(c.fs_base);  // 0054F7D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0054F7DD push eax
    W32(c.fs_base, c.esp);  // 0054F7DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0054F7E5 sub esp, 0x0C
    Push(c, c.ebx);  // 0054F7E8 push ebx
    Push(c, c.ebp);  // 0054F7E9 push ebp
    Push(c, c.esi);  // 0054F7EA push esi
    Push(c, c.edi);  // 0054F7EB push edi
    c.ebx = 0u;  // 0054F7EC xor ebx, ebx
    Push(c, 0x8038A8u);  // 0054F7EE push 0x8038A8
    c.ecx = c.esp + 0x18u;  // 0054F7F3 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.ebx);  // 0054F7F7 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x0054F800);  // 0054F7FB call 0x0011EB50
    Push(c, c.ebx);  // 0054F800 push ebx
    Push(c, c.ebx);  // 0054F801 push ebx
    Push(c, c.ebx);  // 0054F802 push ebx
    c.eax = c.esp + 0x20u;  // 0054F803 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0054F807 push 0xD786B4C
    Push(c, c.eax);  // 0054F80C push eax
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0054F80D mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221C4u), 0x0054F818);  // 0054F812 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0054F818 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0054F81B lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 0054F81F mov ebp, eax
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0054F821 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x0054F82A);  // 0054F825 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0054F82A mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 0054F831 jz 0x0054F838
        c.eax = c.eax + 0x4u;  // 0054F833 add eax, 0x04
        goto loc_0054F83A;  // 0054F836 jmp 0x0054F83A
    }
    c.eax = 0u;  // 0054F838 xor eax, eax
loc_0054F83A:
    c.eax = R32(c.eax);  // 0054F83A mov eax, [eax]
    Push(c, 0x3D6AC69Du);  // 0054F83C push 0x3D6AC69D
    Push(c, c.eax);  // 0054F841 push eax
    CallAt(c, R32(0x922188u), 0x0054F848);  // 0054F842 call [0x00922188]
    c.ecx = R32(0x921E04u);  // 0054F848 mov ecx, [0x00921E04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x921u)));  // 0054F84E mov al, byte ptr [ecx+0x921]
    c.esp = c.esp + 0x8u;  // 0054F854 add esp, 0x08
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) goto loc_0054F96E;  // 0054F859 jnz 0x0054F96E
    c.edi = R32(c.esp + 0x38u);  // 0054F85F mov edi, [esp+0x38]
loc_0054F863:
    c.edx = R32(c.esp + 0x2Cu);  // 0054F863 mov edx, [esp+0x2C]
    c.eax = 0xE2A210CFu;  // 0054F867 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0054F86C push eax
    Push(c, c.ecx);  // 0054F86D push ecx
    c.eax = c.esp;  // 0054F86E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0054F870 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0054F874 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0054F87B);  // 0054F876 call 0x0011E570
    c.eax = R32(0x921E04u);  // 0054F87B mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0054F880 add esp, 0x08
    if (c.eax != c.ebx) {  // 0054F885 jz 0x0054F88C
        c.esi = c.eax + 0x4u;  // 0054F887 lea esi, [eax+0x04]
        goto loc_0054F88E;  // 0054F88A jmp 0x0054F88E
    }
    c.esi = 0u;  // 0054F88C xor esi, esi
loc_0054F88E:
    c.eax = c.esp + 0x34u;  // 0054F88E lea eax, [esp+0x34]
    Push(c, c.eax);  // 0054F892 push eax
    c.ecx = c.esp + 0x1Cu;  // 0054F893 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0054F897 push ecx
    CallAt(c, 0x0011D8B0, 0x0054F89D);  // 0054F898 call 0x0011D8B0
    c.eax = R32(c.eax);  // 0054F89D mov eax, [eax]
    c.ecx = R32(c.esi);  // 0054F89F mov ecx, [esi]
    Push(c, c.eax);  // 0054F8A1 push eax
    Push(c, c.ecx);  // 0054F8A2 push ecx
    CallAt(c, R32(0x9221A4u), 0x0054F8A9);  // 0054F8A3 call [0x009221A4]
    c.edx = R32(0x921E04u);  // 0054F8A9 mov edx, [0x00921E04]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x921u)));  // 0054F8AF mov al, byte ptr [edx+0x921]
    c.esp = c.esp + 0x10u;  // 0054F8B5 add esp, 0x10
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) goto loc_0054F95C;  // 0054F8BA jnz 0x0054F95C
    c.eax = 0xE2A210CFu;  // 0054F8C0 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0054F8C5 push eax
    Push(c, c.ecx);  // 0054F8C6 push ecx
    c.eax = c.esp;  // 0054F8C7 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0054F8C9 mov [esp+0x1C], esp
    W32(c.eax, c.ebp);  // 0054F8CD mov [eax], ebp
    CallAt(c, 0x0011E570, 0x0054F8D4);  // 0054F8CF call 0x0011E570
    Push(c, 0x14u);  // 0054F8D4 push 0x14
    CallAt(c, R32(0x922928u), 0x0054F8DC);  // 0054F8D6 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0054F8DC add esp, 0x0C
    if (c.eax != c.ebx) {  // 0054F8E1 jz 0x0054F8FB
        W32(c.eax, 0x8023C8u);  // 0054F8E3 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x54F3B0u);  // 0054F8E9 mov dword ptr [eax+0x04], 0x54F3B0
        W32(c.eax + 0x8u, c.edi);  // 0054F8F0 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 0054F8F3 mov [eax+0x0C], ebx
        W8(c.eax + 0x10u, uint8_t((c.ebx & 0xFF)));  // 0054F8F6 mov byte ptr [eax+0x10], bl
        goto loc_0054F8FD;  // 0054F8F9 jmp 0x0054F8FD
    }
    c.eax = 0u;  // 0054F8FB xor eax, eax
loc_0054F8FD:
    Push(c, c.ebx);  // 0054F8FD push ebx
    Push(c, c.eax);  // 0054F8FE push eax
    Push(c, c.edi);  // 0054F8FF push edi
    Push(c, c.ebx);  // 0054F900 push ebx
    Push(c, c.ebx);  // 0054F901 push ebx
    Push(c, c.ebx);  // 0054F902 push ebx
    CallAt(c, R32(0x92216Cu), 0x0054F909);  // 0054F903 call [0x0092216C]
    Push(c, 0x639E6AD3u);  // 0054F909 push 0x639E6AD3
    Push(c, c.edi);  // 0054F90E push edi
    CallAt(c, R32(0x9221A4u), 0x0054F915);  // 0054F90F call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0054F915 mov eax, [0x00921E04]
    c.esp = c.esp + 0x20u;  // 0054F91A add esp, 0x20
    if (c.eax != c.ebx) {  // 0054F91F jz 0x0054F926
        c.ecx = c.eax + 0x4u;  // 0054F921 lea ecx, [eax+0x04]
        goto loc_0054F928;  // 0054F924 jmp 0x0054F928
    }
    c.ecx = 0u;  // 0054F926 xor ecx, ecx
loc_0054F928:
    c.eax = c.esp + 0x2Cu;  // 0054F928 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0054F92C push eax
    c.edx = c.esp + 0x17u;  // 0054F92D lea edx, [esp+0x17]
    Push(c, c.edx);  // 0054F931 push edx
    c.eax = c.esp + 0x3Cu;  // 0054F932 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0054F936 push eax
    c.edx = c.esp + 0x3Cu;  // 0054F937 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0054F93B push edx
    Push(c, c.ecx);  // 0054F93C push ecx
    c.ecx = R32(c.ecx);  // 0054F93D mov ecx, [ecx]
    c.eax = c.esp;  // 0054F93F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0054F941 mov [esp+0x28], esp
    Push(c, 0x53B780u);  // 0054F945 push 0x53B780
    Push(c, c.ebx);  // 0054F94A push ebx
    Push(c, c.ebx);  // 0054F94B push ebx
    Push(c, c.ebx);  // 0054F94C push ebx
    Push(c, c.ebx);  // 0054F94D push ebx
    W8(c.esp + 0x3Bu, uint8_t((c.ebx & 0xFF)));  // 0054F94E mov byte ptr [esp+0x3B], bl
    W32(c.eax, c.ecx);  // 0054F952 mov [eax], ecx
    CallAt(c, 0x005655D0, 0x0054F959);  // 0054F954 call 0x005655D0
    c.esp = c.esp + 0x28u;  // 0054F959 add esp, 0x28
loc_0054F95C:
    c.edx = R32(0x921E04u);  // 0054F95C mov edx, [0x00921E04]
    if (uint32_t(R8(c.edx + 0x921u)) == (c.ebx & 0xFF)) goto loc_0054F863;  // 0054F968 jz 0x0054F863
loc_0054F96E:
    c.ecx = c.esp + 0x34u;  // 0054F96E lea ecx, [esp+0x34]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0054F972 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0054F97F);  // 0054F97A call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 0054F97F mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 0054F983 pop edi
    c.esi = Pop(c);  // 0054F984 pop esi
    c.ebp = Pop(c);  // 0054F985 pop ebp
    W32(c.fs_base, c.ecx);  // 0054F986 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0054F98D pop ebx
    c.esp = c.esp + 0x18u;  // 0054F98E add esp, 0x18
    return Ret(c);  // 0054F991 ret
}

// BroLvl_kasserine_ClimbIntoHalftrack (005543F0): calls DynArray_Resize, the script interface's GScr_GetNode ("targetname", "ev07_climb_into_halftrack_node"), the script interface's Scr_QueueNotify, the script interface's ScrPathNode_GetOrigin, the script interface's ScrEnt_GetOrigin, the script interface's Scr_DistanceSquared, 0x531C60 (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (2 times), Scr_Free (notify hashes 0xFFFFFFFF, 0x38943749); sets to 1 the bytes +0x5C, +0x58, +0x83D of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_ClimbIntoHalftrack(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 005543F0 push 0xFFFFFFFF
    Push(c, 0x34B2CBu);  // 005543F2 push 0x34B2CB
    c.eax = R32(c.fs_base);  // 005543F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005543FD push eax
    W32(c.fs_base, c.esp);  // 005543FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 00554405 sub esp, 0x40
    Push(c, c.ebx);  // 00554408 push ebx
    Push(c, c.ebp);  // 00554409 push ebp
    c.ebx = 0u;  // 0055440A xor ebx, ebx
    Push(c, c.esi);  // 0055440C push esi
    Push(c, c.edi);  // 0055440D push edi
    W32(c.esp + 0x14u, c.ebx);  // 0055440E mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00554412 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00554416 mov [esp+0x1C], ebx
    Push(c, 0x4u);  // 0055441A push 0x04
    Push(c, 0x1u);  // 0055441C push 0x01
    c.ecx = c.esp + 0x1Cu;  // 0055441E lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.ebx);  // 00554422 mov [esp+0x60], ebx
    CallAt(c, 0x00015A90, 0x0055442B);  // 00554426 call 0x00015A90
    c.esi = R32(c.esp + 0x60u);  // 0055442B mov esi, [esp+0x60]
    c.eax = R32(c.esp + 0x14u);  // 0055442F mov eax, [esp+0x14]
    Push(c, 0x82DDA8u);  // 00554433 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00554438 lea ecx, [esp+0x14]
    W32(c.eax, c.esi);  // 0055443C mov [eax], esi
    CallAt(c, 0x0011EB50, 0x00554443);  // 0055443E call 0x0011EB50
    Push(c, 0x8044DCu);  // 00554443 push 0x8044DC
    c.ecx = c.esp + 0x64u;  // 00554448 lea ecx, [esp+0x64]
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 0055444C mov byte ptr [esp+0x5C], 0x01
    CallAt(c, 0x0011EB50, 0x00554456);  // 00554451 call 0x0011EB50
    Push(c, c.ebx);  // 00554456 push ebx
    Push(c, c.ebx);  // 00554457 push ebx
    c.ecx = c.esp + 0x18u;  // 00554458 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0055445C push ecx
    c.edx = c.esp + 0x6Cu;  // 0055445D lea edx, [esp+0x6C]
    Push(c, c.edx);  // 00554461 push edx
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 00554462 mov byte ptr [esp+0x68], 0x02
    CallAt(c, R32(0x9221CCu), 0x0055446D);  // 00554467 call [0x009221CC]
    c.edi = c.eax;  // 0055446D mov edi, eax
    c.esp = c.esp + 0x10u;  // 0055446F add esp, 0x10
    zf = c.edi == 0xFFFFFFFFu;  // 00554472 cmp edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x60u;  // 00554475 lea ecx, [esp+0x60]
    if (zf) c.edi = c.ebx;  // 00554479 cmovz edi, ebx
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 0055447C mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x00554486);  // 00554481 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00554486 lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 0055448A mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x00554493);  // 0055448E call 0x0011D640
    Push(c, c.esi);  // 00554493 push esi
    CallAt(c, R32(0x922214u), 0x0055449A);  // 00554494 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0055449A add esp, 0x04
    if (c.eax != 0) {  // 0055449F jz 0x005545B5
        Push(c, 0x38943749u);  // 005544A5 push 0x38943749
        Push(c, c.esi);  // 005544AA push esi
        CallAt(c, R32(0x9221A4u), 0x005544B1);  // 005544AB call [0x009221A4]
        c.ebp = R32(c.esp + 0x6Cu);  // 005544B1 mov ebp, [esp+0x6C]
        c.eax = c.esp + 0x40u;  // 005544B5 lea eax, [esp+0x40]
        Push(c, c.ebp);  // 005544B9 push ebp
        Push(c, c.eax);  // 005544BA push eax
        CallAt(c, R32(0x922AB8u), 0x005544C1);  // 005544BB call [0x00922AB8]
        c.ecx = R32(c.eax);  // 005544C1 mov ecx, [eax]
        W32(c.esp + 0x30u, c.ecx);  // 005544C3 mov [esp+0x30], ecx
        c.edx = R32(c.eax + 0x4u);  // 005544C7 mov edx, [eax+0x04]
        W32(c.esp + 0x34u, c.edx);  // 005544CA mov [esp+0x34], edx
        c.eax = R32(c.eax + 0x8u);  // 005544CE mov eax, [eax+0x08]
        c.ecx = c.esp + 0x54u;  // 005544D1 lea ecx, [esp+0x54]
        Push(c, c.esi);  // 005544D5 push esi
        Push(c, c.ecx);  // 005544D6 push ecx
        W32(c.esp + 0x40u, c.eax);  // 005544D7 mov [esp+0x40], eax
        CallAt(c, R32(0x922B20u), 0x005544E1);  // 005544DB call [0x00922B20]
        c.edx = R32(c.eax);  // 005544E1 mov edx, [eax]
        W32(c.esp + 0x44u, c.edx);  // 005544E3 mov [esp+0x44], edx
        c.ecx = R32(c.eax + 0x4u);  // 005544E7 mov ecx, [eax+0x04]
        W32(c.esp + 0x48u, c.ecx);  // 005544EA mov [esp+0x48], ecx
        c.edx = R32(c.eax + 0x8u);  // 005544EE mov edx, [eax+0x08]
        c.eax = c.esp + 0x38u;  // 005544F1 lea eax, [esp+0x38]
        Push(c, c.eax);  // 005544F5 push eax
        c.ecx = c.esp + 0x48u;  // 005544F6 lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 005544FA push ecx
        W32(c.esp + 0x54u, c.edx);  // 005544FB mov [esp+0x54], edx
        CallAt(c, R32(0x92226Cu), 0x00554505);  // 005544FF call [0x0092226C]
        x87_push(c, double(F(0x83EFF8u)));  // 00554505 fld [0x0083EFF8]
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0055450B fxch st1
        c.esp = c.esp + 0x20u;  // 0055450D add esp, 0x20
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00554510 fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00554512 fstp st0
        if (da > db) {  // 00554514 jbe 0x00554542
            Push(c, c.ecx);  // 00554516 push ecx
            c.eax = c.esp;  // 00554517 mov eax, esp
            W32(c.esp + 0x64u, c.esp);  // 00554519 mov [esp+0x64], esp
            Push(c, c.ecx);  // 0055451D push ecx
            W32(c.eax, 0x8u);  // 0055451E mov dword ptr [eax], 0x08
            c.eax = c.esp;  // 00554524 mov eax, esp
            W32(c.esp + 0x68u, c.esp);  // 00554526 mov [esp+0x68], esp
            Push(c, c.ebp);  // 0055452A push ebp
            Push(c, c.ecx);  // 0055452B push ecx
            W32(c.eax, 0x400u);  // 0055452C mov dword ptr [eax], 0x400
            c.eax = c.esp;  // 00554532 mov eax, esp
            W32(c.esp + 0x70u, c.esp);  // 00554534 mov [esp+0x70], esp
            W32(c.eax, c.esi);  // 00554538 mov [eax], esi
            CallAt(c, 0x00531C60, 0x0055453F);  // 0055453A call 0x00531C60
            c.esp = c.esp + 0x10u;  // 0055453F add esp, 0x10
        }
        Push(c, c.ecx);  // 00554542 push ecx
        c.eax = c.esp;  // 00554543 mov eax, esp
        W32(c.esp + 0x64u, c.esp);  // 00554545 mov [esp+0x64], esp
        Push(c, c.ecx);  // 00554549 push ecx
        W32(c.eax, 0x5u);  // 0055454A mov dword ptr [eax], 0x05
        c.eax = c.esp;  // 00554550 mov eax, esp
        W32(c.esp + 0x68u, c.esp);  // 00554552 mov [esp+0x68], esp
        Push(c, c.edi);  // 00554556 push edi
        Push(c, c.ecx);  // 00554557 push ecx
        W32(c.eax, 0x100u);  // 00554558 mov dword ptr [eax], 0x100
        c.eax = c.esp;  // 0055455E mov eax, esp
        W32(c.esp + 0x70u, c.esp);  // 00554560 mov [esp+0x70], esp
        W32(c.eax, c.esi);  // 00554564 mov [eax], esi
        CallAt(c, 0x00531C60, 0x0055456B);  // 00554566 call 0x00531C60
        Push(c, 0x10u);  // 0055456B push 0x10
        CallAt(c, R32(0x922928u), 0x00554573);  // 0055456D call [0x00922928]
        c.esp = c.esp + 0x14u;  // 00554573 add esp, 0x14
        if (c.eax != c.ebx) {  // 00554578 jz 0x005545A2
            c.edx = R32(c.esp + 0x68u);  // 0055457A mov edx, [esp+0x68]
            Push(c, c.ebx);  // 0055457E push ebx
            Push(c, c.eax);  // 0055457F push eax
            Push(c, c.esi);  // 00554580 push esi
            Push(c, c.ebx);  // 00554581 push ebx
            W32(c.eax, 0x7F4A1Cu);  // 00554582 mov dword ptr [eax], 0x7F4A1C
            W32(c.eax + 0x4u, 0x5540E0u);  // 00554588 mov dword ptr [eax+0x04], 0x5540E0
            Push(c, c.ebx);  // 0055458F push ebx
            W32(c.eax + 0x8u, c.esi);  // 00554590 mov [eax+0x08], esi
            Push(c, c.ebx);  // 00554593 push ebx
            W32(c.eax + 0xCu, c.edx);  // 00554594 mov [eax+0x0C], edx
            CallAt(c, R32(0x92216Cu), 0x0055459D);  // 00554597 call [0x0092216C]
            c.esp = c.esp + 0x18u;  // 0055459D add esp, 0x18
            goto loc_005545C1;  // 005545A0 jmp 0x005545C1
        }
        Push(c, c.ebx);  // 005545A2 push ebx
        c.eax = 0u;  // 005545A3 xor eax, eax
        Push(c, c.eax);  // 005545A5 push eax
        Push(c, c.esi);  // 005545A6 push esi
        Push(c, c.ebx);  // 005545A7 push ebx
        Push(c, c.ebx);  // 005545A8 push ebx
        Push(c, c.ebx);  // 005545A9 push ebx
        CallAt(c, R32(0x92216Cu), 0x005545B0);  // 005545AA call [0x0092216C]
        c.esp = c.esp + 0x18u;  // 005545B0 add esp, 0x18
        goto loc_005545C1;  // 005545B3 jmp 0x005545C1
    }
    c.eax = R32(0x921E04u);  // 005545B5 mov eax, [0x00921E04]
    W8(c.eax + 0x83Du, uint8_t(0x1u));  // 005545BA mov byte ptr [eax+0x83D], 0x01
loc_005545C1:
    c.ecx = R32(c.esp + 0x14u);  // 005545C1 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 005545C5 push ecx
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 005545C6 mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x005545D3);  // 005545CE call 0x002F5E10
    c.ecx = R32(c.esp + 0x54u);  // 005545D3 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x4u;  // 005545D7 add esp, 0x04
    c.edi = Pop(c);  // 005545DA pop edi
    c.esi = Pop(c);  // 005545DB pop esi
    c.ebp = Pop(c);  // 005545DC pop ebp
    W32(c.fs_base, c.ecx);  // 005545DD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005545E4 pop ebx
    c.esp = c.esp + 0x4Cu;  // 005545E5 add esp, 0x4C
    return Ret(c);  // 005545E8 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00539570) { decomp::BroLvl_kassrine_EndOn_ScrIface_Jump9E8(ctx); }
DECOMP_FUNC(0053F4F0) { decomp::BroLvl_kasserine_Ev01Medics(ctx); }
DECOMP_FUNC(005447AD) { decomp::BroLvl_kassrine_Wait_ScrIface_Jump9E8_targetname(ctx); }
DECOMP_FUNC(00544B50) { decomp::BroLvl_kasserine_Event6Hanomag(ctx); }
DECOMP_FUNC(00546ACE) { decomp::BroLvl_kassrine_Free_GetAI_axis(ctx); }
DECOMP_FUNC(00548320) { decomp::BroLvl_kasserine_Event2InvasionWindows(ctx); }
DECOMP_FUNC(00549850) { decomp::BroLvl_kassrine_Wait_GetEntArray_ev06_pinched_germans(ctx); }
DECOMP_FUNC(0054F7D0) { decomp::BroLvl_kassrine_GetEntArray_EndOn_ev03_first_house_cleared(ctx); }
DECOMP_FUNC(005543F0) { decomp::BroLvl_kasserine_ClimbIntoHalftrack(ctx); }
