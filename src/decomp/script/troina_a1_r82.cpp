// script / TROINA mission section, agent 1 round 82: troina level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_troina_WaitTill_66C440 (0066C440): a piece of FUN_0066c390 (+0xB0); the texts event4_mortar_kelly, event4_mortar_bloomfield, targetname, jl67, event4_mortar_denley, event4_mortar_redshirt, event4_mortar_hawkins_a, event4_mortar_hawkins; calls Scr_WaitTill, ScriptString_FromText, BroLvl_troina_SetGoalNodeIfAlive, ScriptString_Release, Scr_StartThread_ent_anim_b_vec_TROINA, Scr_Wait; the script interface's 0x922188, 0x922DF4, 0x9221CC, 0x922AC0, 0x922210, 0x9221A4; an SEH frame
void BroLvl_troina_WaitTill_66C440(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0066C440 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0066C446 push 0xFFFFFFFF
    Push(c, 0x359474u);  // 0066C448 push 0x359474
    Push(c, c.eax);  // 0066C44D push eax
    c.eax = R32(0x921F4Cu);  // 0066C44E mov eax, [0x00921F4C]
    W32(c.fs_base, c.esp);  // 0066C453 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0066C45A sub esp, 0x34
    ua = c.eax;
    Push(c, c.ebx);  // 0066C45F push ebx
    Push(c, c.esi);  // 0066C460 push esi
    if (ua != 0) {  // 0066C461 jz 0x0066C468
        c.eax = c.eax + 0x4u;  // 0066C463 add eax, 0x04
        goto loc_0066C46A;  // 0066C466 jmp 0x0066C46A
    }
    c.eax = 0u;  // 0066C468 xor eax, eax
loc_0066C46A:
    c.eax = R32(c.eax);  // 0066C46A mov eax, [eax]
    Push(c, 0xD6CD4B2Du);  // 0066C46C push 0xD6CD4B2D
    Push(c, c.eax);  // 0066C471 push eax
    CallAt(c, R32(0x922188u), 0x0066C478);  // 0066C472 call [0x00922188]
    c.eax = R32(0x921F4Cu);  // 0066C478 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x909u)));  // 0066C47D mov cl, byte ptr [eax+0x909]
    c.esp = c.esp + 0x8u;  // 0066C483 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 0066C488 jnz 0x0066C4A9
        c.eax = R32(c.eax + 0x4u);  // 0066C48A mov eax, [eax+0x04]
        c.ecx = 0x65920EAAu;  // 0066C48D mov ecx, 0x65920EAA
        Push(c, c.ecx);  // 0066C492 push ecx
        Push(c, c.ecx);  // 0066C493 push ecx
        c.ecx = c.esp;  // 0066C494 mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0066C496 mov [esp+0x1C], esp
        W32(c.ecx, c.eax);  // 0066C49A mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0066C4A1);  // 0066C49C call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 0066C4A1 mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 0066C4A6 add esp, 0x08
    }
    c.ecx = R32(c.eax + 0x8E8u);  // 0066C4A9 mov ecx, [eax+0x8E8]
    Push(c, 0x42800000u);  // 0066C4AF push 0x42800000
    Push(c, c.ecx);  // 0066C4B4 push ecx
    CallAt(c, R32(0x922DF4u), 0x0066C4BB);  // 0066C4B5 call [0x00922DF4]
    c.esp = c.esp + 0x4u;  // 0066C4BB add esp, 0x04
    c.ecx = c.esp;  // 0066C4BE mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0066C4C0 mov [esp+0x18], esp
    Push(c, 0x813AFCu);  // 0066C4C4 push 0x813AFC
    CallAt(c, 0x0011EB50, 0x0066C4CE);  // 0066C4C9 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0066C4CE mov edx, [0x00921F4C]
    Push(c, c.ecx);  // 0066C4D4 push ecx
    c.ecx = R32(c.edx + 0x8E8u);  // 0066C4D5 mov ecx, [edx+0x8E8]
    c.eax = c.esp;  // 0066C4DB mov eax, esp
    c.edx = c.esp + 0x13u;  // 0066C4DD lea edx, [esp+0x13]
    W32(c.esp + 0x1Cu, c.esp);  // 0066C4E1 mov [esp+0x1C], esp
    Push(c, c.edx);  // 0066C4E5 push edx
    W32(c.eax, c.ecx);  // 0066C4E6 mov [eax], ecx
    CallAt(c, 0x00669390, 0x0066C4ED);  // 0066C4E8 call 0x00669390
    c.esp = c.esp + 0x8u;  // 0066C4ED add esp, 0x08
    c.ecx = c.esp;  // 0066C4F0 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0066C4F2 mov [esp+0x18], esp
    Push(c, 0x813AE0u);  // 0066C4F6 push 0x813AE0
    CallAt(c, 0x0011EB50, 0x0066C500);  // 0066C4FB call 0x0011EB50
    Push(c, c.ecx);  // 0066C500 push ecx
    c.ecx = R32(0x921F4Cu);  // 0066C501 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x854u);  // 0066C507 mov edx, [ecx+0x854]
    c.eax = c.esp;  // 0066C50D mov eax, esp
    W32(c.eax, c.edx);  // 0066C50F mov [eax], edx
    c.eax = c.esp + 0x13u;  // 0066C511 lea eax, [esp+0x13]
    W32(c.esp + 0x1Cu, c.esp);  // 0066C515 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0066C519 push eax
    CallAt(c, 0x00669390, 0x0066C51F);  // 0066C51A call 0x00669390
    c.ecx = R32(0x8CE418u);  // 0066C51F mov ecx, [0x008CE418]
    c.esp = c.esp + 0xCu;  // 0066C525 add esp, 0x0C
    W32(c.esp + 0xCu, c.ecx);  // 0066C528 mov [esp+0x0C], ecx
    Push(c, 0x82DDA8u);  // 0066C52C push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0066C531 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0066C53A);  // 0066C535 call 0x0011EB50
    Push(c, 0x813AE0u);  // 0066C53A push 0x813AE0
    c.ecx = c.esp + 0x14u;  // 0066C53F lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, 0x0u);  // 0066C543 mov dword ptr [esp+0x48], 0x00
    CallAt(c, 0x0011EB50, 0x0066C550);  // 0066C54B call 0x0011EB50
    Push(c, 0x0u);  // 0066C550 push 0x00
    Push(c, 0x0u);  // 0066C552 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0066C554 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0066C558 push edx
    c.eax = c.esp + 0x1Cu;  // 0066C559 lea eax, [esp+0x1C]
    SetLow8(c.ebx, 0x1u);  // 0066C55D mov bl, 0x01
    Push(c, c.eax);  // 0066C55F push eax
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0066C560 mov byte ptr [esp+0x54], bl
    CallAt(c, R32(0x9221CCu), 0x0066C56A);  // 0066C564 call [0x009221CC]
    c.esi = c.eax;  // 0066C56A mov esi, eax
    c.esp = c.esp + 0x10u;  // 0066C56C add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 0066C572 jnz 0x0066C576
        c.esi = 0u;  // 0066C574 xor esi, esi
    }
    c.ecx = c.esp + 0x10u;  // 0066C576 lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 0066C57A mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x0066C584);  // 0066C57F call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0066C584 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0066C588 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0066C595);  // 0066C590 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0066C595 lea ecx, [esp+0x24]
    Push(c, c.esi);  // 0066C599 push esi
    Push(c, c.ecx);  // 0066C59A push ecx
    CallAt(c, R32(0x922AC0u), 0x0066C5A1);  // 0066C59B call [0x00922AC0]
    c.edx = R32(c.eax);  // 0066C5A1 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0066C5A3 mov ecx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 0066C5A6 add esp, 0x08
    W32(c.esp + 0x18u, c.edx);  // 0066C5A9 mov [esp+0x18], edx
    c.edx = R32(c.eax + 0x8u);  // 0066C5AD mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 0066C5B0 movss xmm2, dword ptr [esp+0x18]
    W32(c.esp + 0x1Cu, c.ecx);  // 0066C5B6 mov [esp+0x1C], ecx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0066C5BA movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB60u));  // 0066C5C0 addss xmm0, [0x0083EB60]
    W32(c.esp + 0x20u, c.edx);  // 0066C5C8 mov [esp+0x20], edx
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0066C5CC movss xmm1, dword ptr [esp+0x20]
    c.eax = c.esp + 0x18u;  // 0066C5D2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0066C5D6 push eax
    c.ecx = c.esp + 0xFu;  // 0066C5D7 lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 0066C5DB push ecx
    c.edx = c.esp + 0x14u;  // 0066C5DC lea edx, [esp+0x14]
    Push(c, c.edx);  // 0066C5E0 push edx
    Push(c, c.ecx);  // 0066C5E1 push ecx
    c.ecx = R32(0x921F4Cu);  // 0066C5E2 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x854u);  // 0066C5E8 mov edx, [ecx+0x854]
    c.eax = c.esp;  // 0066C5EE mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0066C5F0 mov [esp+0x24], esp
    Push(c, 0x665990u);  // 0066C5F4 push 0x665990
    Push(c, 0x0u);  // 0066C5F9 push 0x00
    Push(c, 0x0u);  // 0066C5FB push 0x00
    Push(c, 0x0u);  // 0066C5FD push 0x00
    Push(c, 0x0u);  // 0066C5FF push 0x00
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 0066C601 movss [esp+0x3C], xmm2
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0066C607 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0066C60D movss [esp+0x44], xmm1
    W8(c.esp + 0x2Fu, uint8_t((c.ebx & 0xFF)));  // 0066C613 mov byte ptr [esp+0x2F], bl
    W32(c.eax, c.edx);  // 0066C617 mov [eax], edx
    CallAt(c, 0x00690E40, 0x0066C61E);  // 0066C619 call 0x00690E40
    c.esp = c.esp + 0x20u;  // 0066C61E add esp, 0x20
    c.ecx = c.esp;  // 0066C621 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0066C623 mov [esp+0x18], esp
    Push(c, 0x813E14u);  // 0066C627 push 0x813E14
    CallAt(c, 0x0011EB50, 0x0066C631);  // 0066C62C call 0x0011EB50
    Push(c, c.ecx);  // 0066C631 push ecx
    c.ecx = R32(0x921F4Cu);  // 0066C632 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x840u);  // 0066C638 mov edx, [ecx+0x840]
    c.eax = c.esp;  // 0066C63E mov eax, esp
    W32(c.eax, c.edx);  // 0066C640 mov [eax], edx
    c.eax = c.esp + 0x13u;  // 0066C642 lea eax, [esp+0x13]
    W32(c.esp + 0x1Cu, c.esp);  // 0066C646 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0066C64A push eax
    CallAt(c, 0x00669390, 0x0066C650);  // 0066C64B call 0x00669390
    c.ecx = R32(0x921F4Cu);  // 0066C650 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x864u);  // 0066C656 mov eax, [ecx+0x864]
    c.esp = c.esp + 0xCu;  // 0066C65C add esp, 0x0C
    if (c.eax == 0) {  // 0066C661 jnz 0x0066C696
        Push(c, c.ecx);  // 0066C663 push ecx
        c.ecx = c.esp;  // 0066C664 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 0066C666 mov [esp+0x18], esp
        Push(c, 0x813E60u);  // 0066C66A push 0x813E60
        CallAt(c, 0x0011EB50, 0x0066C674);  // 0066C66F call 0x0011EB50
        c.edx = R32(0x921F4Cu);  // 0066C674 mov edx, [0x00921F4C]
        Push(c, c.ecx);  // 0066C67A push ecx
        c.ecx = R32(c.edx + 0x898u);  // 0066C67B mov ecx, [edx+0x898]
        c.eax = c.esp;  // 0066C681 mov eax, esp
        c.edx = c.esp + 0x13u;  // 0066C683 lea edx, [esp+0x13]
        W32(c.esp + 0x1Cu, c.esp);  // 0066C687 mov [esp+0x1C], esp
        Push(c, c.edx);  // 0066C68B push edx
        W32(c.eax, c.ecx);  // 0066C68C mov [eax], ecx
        CallAt(c, 0x00669390, 0x0066C693);  // 0066C68E call 0x00669390
        c.esp = c.esp + 0xCu;  // 0066C693 add esp, 0x0C
    }
    c.eax = R32(0x921F4Cu);  // 0066C696 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x900u);  // 0066C69B mov eax, [eax+0x900]
    Push(c, c.eax);  // 0066C6A1 push eax
    CallAt(c, R32(0x922210u), 0x0066C6A8);  // 0066C6A2 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0066C6A8 add esp, 0x04
    if (c.eax != 0) {  // 0066C6AD jz 0x0066C6E2
        Push(c, c.ecx);  // 0066C6AF push ecx
        c.ecx = c.esp;  // 0066C6B0 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 0066C6B2 mov [esp+0x18], esp
        Push(c, 0x813AC8u);  // 0066C6B6 push 0x813AC8
        CallAt(c, 0x0011EB50, 0x0066C6C0);  // 0066C6BB call 0x0011EB50
        Push(c, c.ecx);  // 0066C6C0 push ecx
        c.ecx = R32(0x921F4Cu);  // 0066C6C1 mov ecx, [0x00921F4C]
        c.edx = R32(c.ecx + 0x900u);  // 0066C6C7 mov edx, [ecx+0x900]
        c.eax = c.esp;  // 0066C6CD mov eax, esp
        W32(c.eax, c.edx);  // 0066C6CF mov [eax], edx
        c.eax = c.esp + 0x13u;  // 0066C6D1 lea eax, [esp+0x13]
        W32(c.esp + 0x1Cu, c.esp);  // 0066C6D5 mov [esp+0x1C], esp
        Push(c, c.eax);  // 0066C6D9 push eax
        CallAt(c, 0x00669390, 0x0066C6DF);  // 0066C6DA call 0x00669390
        c.esp = c.esp + 0xCu;  // 0066C6DF add esp, 0x0C
    }
    c.eax = 0x32304Cu;  // 0066C6E2 mov eax, 0x32304C
    Push(c, c.eax);  // 0066C6E7 push eax
    Push(c, c.ecx);  // 0066C6E8 push ecx
    c.ecx = R32(0x921F4Cu);  // 0066C6E9 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x8E8u);  // 0066C6EF mov edx, [ecx+0x8E8]
    c.eax = c.esp;  // 0066C6F5 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0066C6F7 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0066C6FB mov [eax], edx
    CallAt(c, 0x0011E570, 0x0066C702);  // 0066C6FD call 0x0011E570
    c.eax = R32(0x921F4Cu);  // 0066C702 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8E8u);  // 0066C707 mov ecx, [eax+0x8E8]
    Push(c, 0x42000000u);  // 0066C70D push 0x42000000
    Push(c, c.ecx);  // 0066C712 push ecx
    CallAt(c, R32(0x922DF4u), 0x0066C719);  // 0066C713 call [0x00922DF4]
    c.esp = c.esp + 0xCu;  // 0066C719 add esp, 0x0C
    c.ecx = c.esp;  // 0066C71C mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0066C71E mov [esp+0x18], esp
    Push(c, 0x813E48u);  // 0066C722 push 0x813E48
    CallAt(c, 0x0011EB50, 0x0066C72C);  // 0066C727 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0066C72C mov edx, [0x00921F4C]
    Push(c, c.ecx);  // 0066C732 push ecx
    c.ecx = R32(c.edx + 0x8E8u);  // 0066C733 mov ecx, [edx+0x8E8]
    c.eax = c.esp;  // 0066C739 mov eax, esp
    c.edx = c.esp + 0x13u;  // 0066C73B lea edx, [esp+0x13]
    W32(c.esp + 0x1Cu, c.esp);  // 0066C73F mov [esp+0x1C], esp
    Push(c, c.edx);  // 0066C743 push edx
    W32(c.eax, c.ecx);  // 0066C744 mov [eax], ecx
    CallAt(c, 0x00669390, 0x0066C74B);  // 0066C746 call 0x00669390
    c.esp = c.esp + 0xCu;  // 0066C74B add esp, 0x0C
    c.eax = 0x32304Cu;  // 0066C74E mov eax, 0x32304C
    Push(c, c.eax);  // 0066C753 push eax
    Push(c, c.ecx);  // 0066C754 push ecx
    c.ecx = R32(0x921F4Cu);  // 0066C755 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x8E8u);  // 0066C75B mov edx, [ecx+0x8E8]
    c.eax = c.esp;  // 0066C761 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0066C763 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0066C767 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0066C76E);  // 0066C769 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 0066C76E add esp, 0x04
    c.ecx = c.esp;  // 0066C771 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0066C773 mov [esp+0x18], esp
    Push(c, 0x813B10u);  // 0066C777 push 0x813B10
    CallAt(c, 0x0011EB50, 0x0066C781);  // 0066C77C call 0x0011EB50
    Push(c, c.ecx);  // 0066C781 push ecx
    c.ecx = R32(0x921F4Cu);  // 0066C782 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x8E8u);  // 0066C788 mov edx, [ecx+0x8E8]
    c.eax = c.esp;  // 0066C78E mov eax, esp
    W32(c.eax, c.edx);  // 0066C790 mov [eax], edx
    c.eax = c.esp + 0x13u;  // 0066C792 lea eax, [esp+0x13]
    W32(c.esp + 0x1Cu, c.esp);  // 0066C796 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0066C79A push eax
    CallAt(c, 0x00669390, 0x0066C7A0);  // 0066C79B call 0x00669390
    c.ecx = R32(0x8CE424u);  // 0066C7A0 mov ecx, [0x008CE424]
    c.esp = c.esp + 0xCu;  // 0066C7A6 add esp, 0x0C
    W32(c.esp + 0xCu, c.ecx);  // 0066C7A9 mov [esp+0x0C], ecx
    Push(c, 0x82DDA8u);  // 0066C7AD push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0066C7B2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0066C7BB);  // 0066C7B6 call 0x0011EB50
    Push(c, 0x813B10u);  // 0066C7BB push 0x813B10
    c.ecx = c.esp + 0x18u;  // 0066C7C0 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, 0x2u);  // 0066C7C4 mov dword ptr [esp+0x48], 0x02
    CallAt(c, 0x0011EB50, 0x0066C7D1);  // 0066C7CC call 0x0011EB50
    Push(c, 0x0u);  // 0066C7D1 push 0x00
    Push(c, 0x0u);  // 0066C7D3 push 0x00
    c.edx = c.esp + 0x18u;  // 0066C7D5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0066C7D9 push edx
    c.eax = c.esp + 0x20u;  // 0066C7DA lea eax, [esp+0x20]
    Push(c, c.eax);  // 0066C7DE push eax
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 0066C7DF mov byte ptr [esp+0x54], 0x03
    CallAt(c, R32(0x9221CCu), 0x0066C7EA);  // 0066C7E4 call [0x009221CC]
    c.esi = c.eax;  // 0066C7EA mov esi, eax
    c.esp = c.esp + 0x10u;  // 0066C7EC add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 0066C7F2 jnz 0x0066C7F6
        c.esi = 0u;  // 0066C7F4 xor esi, esi
    }
    c.ecx = c.esp + 0x14u;  // 0066C7F6 lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 0066C7FA mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x0066C804);  // 0066C7FF call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0066C804 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0066C808 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0066C815);  // 0066C810 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0066C815 lea ecx, [esp+0x24]
    Push(c, c.esi);  // 0066C819 push esi
    Push(c, c.ecx);  // 0066C81A push ecx
    CallAt(c, R32(0x922AC0u), 0x0066C821);  // 0066C81B call [0x00922AC0]
    c.edx = R32(c.eax);  // 0066C821 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0066C823 mov ecx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 0066C826 add esp, 0x08
    W32(c.esp + 0x18u, c.edx);  // 0066C829 mov [esp+0x18], edx
    c.edx = R32(c.eax + 0x8u);  // 0066C82D mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 0066C830 movss xmm2, dword ptr [esp+0x18]
    W32(c.esp + 0x1Cu, c.ecx);  // 0066C836 mov [esp+0x1C], ecx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0066C83A movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB60u));  // 0066C840 addss xmm0, [0x0083EB60]
    W32(c.esp + 0x20u, c.edx);  // 0066C848 mov [esp+0x20], edx
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0066C84C movss xmm1, dword ptr [esp+0x20]
    c.eax = c.esp + 0x18u;  // 0066C852 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0066C856 push eax
    c.ecx = c.esp + 0xFu;  // 0066C857 lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 0066C85B push ecx
    c.edx = c.esp + 0x14u;  // 0066C85C lea edx, [esp+0x14]
    Push(c, c.edx);  // 0066C860 push edx
    Push(c, c.ecx);  // 0066C861 push ecx
    c.ecx = R32(0x921F4Cu);  // 0066C862 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x8E8u);  // 0066C868 mov edx, [ecx+0x8E8]
    c.eax = c.esp;  // 0066C86E mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0066C870 mov [esp+0x24], esp
    Push(c, 0x665990u);  // 0066C874 push 0x665990
    Push(c, 0x0u);  // 0066C879 push 0x00
    Push(c, 0x0u);  // 0066C87B push 0x00
    Push(c, 0x0u);  // 0066C87D push 0x00
    Push(c, 0x0u);  // 0066C87F push 0x00
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 0066C881 movss [esp+0x3C], xmm2
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0066C887 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0066C88D movss [esp+0x44], xmm1
    W8(c.esp + 0x2Fu, uint8_t((c.ebx & 0xFF)));  // 0066C893 mov byte ptr [esp+0x2F], bl
    W32(c.eax, c.edx);  // 0066C897 mov [eax], edx
    CallAt(c, 0x00690E40, 0x0066C89E);  // 0066C899 call 0x00690E40
    c.esp = c.esp + 0x20u;  // 0066C89E add esp, 0x20
    c.ecx = c.esp;  // 0066C8A1 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0066C8A3 mov [esp+0x18], esp
    Push(c, 0x813AFCu);  // 0066C8A7 push 0x813AFC
    CallAt(c, 0x0011EB50, 0x0066C8B1);  // 0066C8AC call 0x0011EB50
    Push(c, c.ecx);  // 0066C8B1 push ecx
    c.ecx = R32(0x921F4Cu);  // 0066C8B2 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x840u);  // 0066C8B8 mov edx, [ecx+0x840]
    c.eax = c.esp;  // 0066C8BE mov eax, esp
    W32(c.eax, c.edx);  // 0066C8C0 mov [eax], edx
    c.eax = c.esp + 0x13u;  // 0066C8C2 lea eax, [esp+0x13]
    W32(c.esp + 0x1Cu, c.esp);  // 0066C8C6 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0066C8CA push eax
    CallAt(c, 0x00669390, 0x0066C8D0);  // 0066C8CB call 0x00669390
    c.ecx = R32(0x8CE544u);  // 0066C8D0 mov ecx, [0x008CE544]
    c.esp = c.esp + 0xCu;  // 0066C8D6 add esp, 0x0C
    W32(c.esp + 0xCu, c.ecx);  // 0066C8D9 mov [esp+0x0C], ecx
    Push(c, 0x82DDA8u);  // 0066C8DD push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0066C8E2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0066C8EB);  // 0066C8E6 call 0x0011EB50
    Push(c, 0x813AFCu);  // 0066C8EB push 0x813AFC
    c.ecx = c.esp + 0x18u;  // 0066C8F0 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, 0x4u);  // 0066C8F4 mov dword ptr [esp+0x48], 0x04
    CallAt(c, 0x0011EB50, 0x0066C901);  // 0066C8FC call 0x0011EB50
    Push(c, 0x0u);  // 0066C901 push 0x00
    Push(c, 0x0u);  // 0066C903 push 0x00
    c.edx = c.esp + 0x18u;  // 0066C905 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0066C909 push edx
    c.eax = c.esp + 0x20u;  // 0066C90A lea eax, [esp+0x20]
    Push(c, c.eax);  // 0066C90E push eax
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 0066C90F mov byte ptr [esp+0x54], 0x05
    CallAt(c, R32(0x9221CCu), 0x0066C91A);  // 0066C914 call [0x009221CC]
    c.esi = c.eax;  // 0066C91A mov esi, eax
    c.esp = c.esp + 0x10u;  // 0066C91C add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 0066C922 jnz 0x0066C926
        c.esi = 0u;  // 0066C924 xor esi, esi
    }
    c.ecx = c.esp + 0x14u;  // 0066C926 lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 0066C92A mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011D640, 0x0066C934);  // 0066C92F call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0066C934 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0066C938 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0066C945);  // 0066C940 call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 0066C945 lea ecx, [esp+0x30]
    Push(c, c.esi);  // 0066C949 push esi
    Push(c, c.ecx);  // 0066C94A push ecx
    CallAt(c, R32(0x922AC0u), 0x0066C951);  // 0066C94B call [0x00922AC0]
    c.edx = R32(c.eax);  // 0066C951 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0066C953 mov ecx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 0066C956 add esp, 0x08
    W32(c.esp + 0x18u, c.edx);  // 0066C959 mov [esp+0x18], edx
    c.edx = R32(c.eax + 0x8u);  // 0066C95D mov edx, [eax+0x08]
    W32(c.esp + 0x1Cu, c.ecx);  // 0066C960 mov [esp+0x1C], ecx
    c.eax = c.esp + 0x18u;  // 0066C964 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0066C968 push eax
    c.ecx = c.esp + 0xFu;  // 0066C969 lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 0066C96D push ecx
    W32(c.esp + 0x28u, c.edx);  // 0066C96E mov [esp+0x28], edx
    c.edx = c.esp + 0x14u;  // 0066C972 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0066C976 push edx
    Push(c, c.ecx);  // 0066C977 push ecx
    c.ecx = R32(0x921F4Cu);  // 0066C978 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x840u);  // 0066C97E mov edx, [ecx+0x840]
    c.eax = c.esp;  // 0066C984 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0066C986 mov [esp+0x24], esp
    Push(c, 0x665990u);  // 0066C98A push 0x665990
    Push(c, 0x0u);  // 0066C98F push 0x00
    Push(c, 0x0u);  // 0066C991 push 0x00
    Push(c, 0x0u);  // 0066C993 push 0x00
    Push(c, 0x0u);  // 0066C995 push 0x00
    W8(c.esp + 0x2Fu, uint8_t((c.ebx & 0xFF)));  // 0066C997 mov byte ptr [esp+0x2F], bl
    W32(c.eax, c.edx);  // 0066C99B mov [eax], edx
    CallAt(c, 0x00690E40, 0x0066C9A2);  // 0066C99D call 0x00690E40
    c.esp = c.esp + 0x24u;  // 0066C9A2 add esp, 0x24
    c.eax = 0x32304Cu;  // 0066C9A5 mov eax, 0x32304C
    Push(c, c.eax);  // 0066C9AA push eax
    Push(c, c.ecx);  // 0066C9AB push ecx
    c.ecx = R32(0x921F4Cu);  // 0066C9AC mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x8E8u);  // 0066C9B2 mov edx, [ecx+0x8E8]
    c.eax = c.esp;  // 0066C9B8 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0066C9BA mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0066C9BE mov [eax], edx
    CallAt(c, 0x0011E570, 0x0066C9C5);  // 0066C9C0 call 0x0011E570
    Push(c, 0x3FC00000u);  // 0066C9C5 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0066C9CF);  // 0066C9CA call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0066C9CF mov eax, [0x00921F4C]
    W8(c.eax + 0x8E1u, uint8_t((c.ebx & 0xFF)));  // 0066C9D4 mov byte ptr [eax+0x8E1], bl
    c.ecx = R32(0x921F4Cu);  // 0066C9DA mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x4u);  // 0066C9E0 mov edx, [ecx+0x04]
    Push(c, 0xD6CD4B2Du);  // 0066C9E3 push 0xD6CD4B2D
    Push(c, c.edx);  // 0066C9E8 push edx
    CallAt(c, R32(0x9221A4u), 0x0066C9EF);  // 0066C9E9 call [0x009221A4]
    c.ecx = R32(c.esp + 0x50u);  // 0066C9EF mov ecx, [esp+0x50]
    c.esp = c.esp + 0x14u;  // 0066C9F3 add esp, 0x14
    c.esi = Pop(c);  // 0066C9F6 pop esi
    W32(c.fs_base, c.ecx);  // 0066C9F7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0066C9FE pop ebx
    c.esp = c.esp + 0x40u;  // 0066C9FF add esp, 0x40
    return Ret(c);  // 0066CA02 ret
}

// BroLvl_troina_Event6Shermans_WaitOnObject_66CE90 (0066CE90): a piece of BroLvl_troina_Event6Shermans (+0x3A0); the texts event6_axis_3_a, event6_axis_3_b, event6_axis_3_c, event6_axis_3_d, targetname, day_380, reached_wait_node, stop magic bullet shield; calls Scr_WaitOnObject, ScriptString_FromText, ScriptString_Release, Scr_Wait, ScrWait_NotifyName, Scr_HashName; the script interface's 0x922188, 0x922C8C, 0x922210, 0x9221C4, 0x922520, 0x922928, 0x92216C, 0x9221D0, 0x922888, 0x9221A4, 0x922B90, 0x922558; an SEH frame
void BroLvl_troina_Event6Shermans_WaitOnObject_66CE90(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0066CE90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0066CE96 push 0xFFFFFFFF
    Push(c, 0x359532u);  // 0066CE98 push 0x359532
    Push(c, c.eax);  // 0066CE9D push eax
    c.eax = R32(0x921F4Cu);  // 0066CE9E mov eax, [0x00921F4C]
    W32(c.fs_base, c.esp);  // 0066CEA3 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x88Cu);  // 0066CEAA mov ecx, [eax+0x88C]
    c.esp = c.esp - 0x20u;  // 0066CEB0 sub esp, 0x20
    Push(c, c.ebx);  // 0066CEB3 push ebx
    Push(c, c.ebp);  // 0066CEB4 push ebp
    Push(c, c.esi);  // 0066CEB5 push esi
    Push(c, c.edi);  // 0066CEB6 push edi
    Push(c, c.ecx);  // 0066CEB7 push ecx
    CallAt(c, 0x0011E780, 0x0066CEBD);  // 0066CEB8 call 0x0011E780
    c.edx = R32(c.esp + 0x44u);  // 0066CEBD mov edx, [esp+0x44]
    Push(c, 0x6730AE8u);  // 0066CEC1 push 0x6730AE8
    Push(c, c.edx);  // 0066CEC6 push edx
    CallAt(c, R32(0x922188u), 0x0066CECD);  // 0066CEC7 call [0x00922188]
    c.eax = R32(0x921F4Cu);  // 0066CECD mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8E8u);  // 0066CED2 mov ecx, [eax+0x8E8]
    Push(c, 0x0u);  // 0066CED8 push 0x00
    Push(c, c.ecx);  // 0066CEDA push ecx
    CallAt(c, R32(0x922C8Cu), 0x0066CEE1);  // 0066CEDB call [0x00922C8C]
    c.edx = R32(0x921F4Cu);  // 0066CEE1 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x854u);  // 0066CEE7 mov eax, [edx+0x854]
    Push(c, 0x0u);  // 0066CEED push 0x00
    Push(c, c.eax);  // 0066CEEF push eax
    CallAt(c, R32(0x922C8Cu), 0x0066CEF6);  // 0066CEF0 call [0x00922C8C]
    c.ecx = R32(0x921F4Cu);  // 0066CEF6 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x840u);  // 0066CEFC mov edx, [ecx+0x840]
    Push(c, 0x0u);  // 0066CF02 push 0x00
    Push(c, c.edx);  // 0066CF04 push edx
    CallAt(c, R32(0x922C8Cu), 0x0066CF0B);  // 0066CF05 call [0x00922C8C]
    c.eax = R32(0x921F4Cu);  // 0066CF0B mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x900u);  // 0066CF10 mov eax, [eax+0x900]
    Push(c, c.eax);  // 0066CF16 push eax
    CallAt(c, R32(0x922210u), 0x0066CF1D);  // 0066CF17 call [0x00922210]
    c.esp = c.esp + 0x28u;  // 0066CF1D add esp, 0x28
    if (c.eax != 0) {  // 0066CF22 jz 0x0066CF3C
        c.ecx = R32(0x921F4Cu);  // 0066CF24 mov ecx, [0x00921F4C]
        c.edx = R32(c.ecx + 0x900u);  // 0066CF2A mov edx, [ecx+0x900]
        Push(c, 0x0u);  // 0066CF30 push 0x00
        Push(c, c.edx);  // 0066CF32 push edx
        CallAt(c, R32(0x922C8Cu), 0x0066CF39);  // 0066CF33 call [0x00922C8C]
        c.esp = c.esp + 0x8u;  // 0066CF39 add esp, 0x08
    }
    Push(c, 0x813EE0u);  // 0066CF3C push 0x813EE0
    c.ecx = c.esp + 0x44u;  // 0066CF41 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x0066CF4A);  // 0066CF45 call 0x0011EB50
    Push(c, 0x0u);  // 0066CF4A push 0x00
    Push(c, 0x0u);  // 0066CF4C push 0x00
    Push(c, 0x0u);  // 0066CF4E push 0x00
    c.eax = c.esp + 0x4Cu;  // 0066CF50 lea eax, [esp+0x4C]
    Push(c, 0xD786B4Cu);  // 0066CF54 push 0xD786B4C
    Push(c, c.eax);  // 0066CF59 push eax
    W32(c.esp + 0x4Cu, 0x0u);  // 0066CF5A mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0066CF68);  // 0066CF62 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0066CF68 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0066CF6B add esp, 0x14
    c.ecx = c.esp + 0x40u;  // 0066CF6E lea ecx, [esp+0x40]
    c.edi = c.eax;  // 0066CF72 mov edi, eax
    W32(c.esp + 0x38u, c.esi);  // 0066CF74 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x0066CF7D);  // 0066CF78 call 0x0011D640
    Push(c, 0x0u);  // 0066CF7D push 0x00
    Push(c, c.edi);  // 0066CF7F push edi
    CallAt(c, R32(0x922520u), 0x0066CF86);  // 0066CF80 call [0x00922520]
    Push(c, 0x1Cu);  // 0066CF86 push 0x1C
    c.edi = c.eax;  // 0066CF88 mov edi, eax
    CallAt(c, R32(0x922928u), 0x0066CF90);  // 0066CF8A call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0066CF90 add esp, 0x0C
    if (c.eax != 0) {  // 0066CF95 jz 0x0066CFCD
        W32(c.eax, 0x7F49F8u);  // 0066CF97 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 0066CF9D mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.edi);  // 0066CFA4 mov [eax+0x08], edi
        c.ecx = R32(0x922EBCu);  // 0066CFA7 mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 0066CFAD mov [eax+0x0C], ecx
        c.edx = R32(0x922EA4u);  // 0066CFB0 mov edx, [0x00922EA4]
        W32(c.eax + 0x10u, c.edx);  // 0066CFB6 mov [eax+0x10], edx
        c.ecx = R32(0x922EBCu);  // 0066CFB9 mov ecx, [0x00922EBC]
        W32(c.eax + 0x14u, c.ecx);  // 0066CFBF mov [eax+0x14], ecx
        c.edx = R32(0x922EBCu);  // 0066CFC2 mov edx, [0x00922EBC]
        W32(c.eax + 0x18u, c.edx);  // 0066CFC8 mov [eax+0x18], edx
        goto loc_0066CFCF;  // 0066CFCB jmp 0x0066CFCF
    }
    c.eax = 0u;  // 0066CFCD xor eax, eax
loc_0066CFCF:
    Push(c, 0x0u);  // 0066CFCF push 0x00
    Push(c, c.eax);  // 0066CFD1 push eax
    Push(c, c.edi);  // 0066CFD2 push edi
    Push(c, 0x0u);  // 0066CFD3 push 0x00
    Push(c, 0x0u);  // 0066CFD5 push 0x00
    Push(c, 0x0u);  // 0066CFD7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0066CFDF);  // 0066CFD9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0066CFDF add esp, 0x18
    Push(c, 0x813ED0u);  // 0066CFE2 push 0x813ED0
    c.ecx = c.esp + 0x44u;  // 0066CFE7 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x0066CFF0);  // 0066CFEB call 0x0011EB50
    Push(c, 0x0u);  // 0066CFF0 push 0x00
    Push(c, 0x0u);  // 0066CFF2 push 0x00
    Push(c, 0x0u);  // 0066CFF4 push 0x00
    c.eax = c.esp + 0x4Cu;  // 0066CFF6 lea eax, [esp+0x4C]
    Push(c, 0xD786B4Cu);  // 0066CFFA push 0xD786B4C
    Push(c, c.eax);  // 0066CFFF push eax
    W32(c.esp + 0x4Cu, 0x1u);  // 0066D000 mov dword ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0066D00E);  // 0066D008 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0066D00E add esp, 0x14
    c.ecx = c.esp + 0x40u;  // 0066D011 lea ecx, [esp+0x40]
    c.ebx = c.eax;  // 0066D015 mov ebx, eax
    W32(c.esp + 0x38u, c.esi);  // 0066D017 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x0066D020);  // 0066D01B call 0x0011D640
    Push(c, 0x0u);  // 0066D020 push 0x00
    Push(c, c.ebx);  // 0066D022 push ebx
    CallAt(c, R32(0x922520u), 0x0066D029);  // 0066D023 call [0x00922520]
    Push(c, 0x1Cu);  // 0066D029 push 0x1C
    c.ebx = c.eax;  // 0066D02B mov ebx, eax
    CallAt(c, R32(0x922928u), 0x0066D033);  // 0066D02D call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0066D033 add esp, 0x0C
    if (c.eax != 0) {  // 0066D038 jz 0x0066D070
        W32(c.eax, 0x7F49F8u);  // 0066D03A mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 0066D040 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.ebx);  // 0066D047 mov [eax+0x08], ebx
        c.ecx = R32(0x922EBCu);  // 0066D04A mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 0066D050 mov [eax+0x0C], ecx
        c.edx = R32(0x922EA4u);  // 0066D053 mov edx, [0x00922EA4]
        W32(c.eax + 0x10u, c.edx);  // 0066D059 mov [eax+0x10], edx
        c.ecx = R32(0x922EBCu);  // 0066D05C mov ecx, [0x00922EBC]
        W32(c.eax + 0x14u, c.ecx);  // 0066D062 mov [eax+0x14], ecx
        c.edx = R32(0x922EBCu);  // 0066D065 mov edx, [0x00922EBC]
        W32(c.eax + 0x18u, c.edx);  // 0066D06B mov [eax+0x18], edx
        goto loc_0066D072;  // 0066D06E jmp 0x0066D072
    }
    c.eax = 0u;  // 0066D070 xor eax, eax
loc_0066D072:
    Push(c, 0x0u);  // 0066D072 push 0x00
    Push(c, c.eax);  // 0066D074 push eax
    Push(c, c.ebx);  // 0066D075 push ebx
    Push(c, 0x0u);  // 0066D076 push 0x00
    Push(c, 0x0u);  // 0066D078 push 0x00
    Push(c, 0x0u);  // 0066D07A push 0x00
    CallAt(c, R32(0x92216Cu), 0x0066D082);  // 0066D07C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0066D082 add esp, 0x18
    Push(c, 0x813EC0u);  // 0066D085 push 0x813EC0
    c.ecx = c.esp + 0x44u;  // 0066D08A lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x0066D093);  // 0066D08E call 0x0011EB50
    Push(c, 0x0u);  // 0066D093 push 0x00
    Push(c, 0x0u);  // 0066D095 push 0x00
    Push(c, 0x0u);  // 0066D097 push 0x00
    c.eax = c.esp + 0x4Cu;  // 0066D099 lea eax, [esp+0x4C]
    Push(c, 0xD786B4Cu);  // 0066D09D push 0xD786B4C
    Push(c, c.eax);  // 0066D0A2 push eax
    W32(c.esp + 0x4Cu, 0x2u);  // 0066D0A3 mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x9221C4u), 0x0066D0B1);  // 0066D0AB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0066D0B1 add esp, 0x14
    c.ecx = c.esp + 0x40u;  // 0066D0B4 lea ecx, [esp+0x40]
    c.ebp = c.eax;  // 0066D0B8 mov ebp, eax
    W32(c.esp + 0x38u, c.esi);  // 0066D0BA mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x0066D0C3);  // 0066D0BE call 0x0011D640
    Push(c, 0x0u);  // 0066D0C3 push 0x00
    Push(c, c.ebp);  // 0066D0C5 push ebp
    CallAt(c, R32(0x922520u), 0x0066D0CC);  // 0066D0C6 call [0x00922520]
    Push(c, 0x1Cu);  // 0066D0CC push 0x1C
    c.ebp = c.eax;  // 0066D0CE mov ebp, eax
    CallAt(c, R32(0x922928u), 0x0066D0D6);  // 0066D0D0 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0066D0D6 add esp, 0x0C
    if (c.eax != 0) {  // 0066D0DB jz 0x0066D113
        W32(c.eax, 0x7F49F8u);  // 0066D0DD mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 0066D0E3 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.ebp);  // 0066D0EA mov [eax+0x08], ebp
        c.ecx = R32(0x922EBCu);  // 0066D0ED mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 0066D0F3 mov [eax+0x0C], ecx
        c.edx = R32(0x922EA4u);  // 0066D0F6 mov edx, [0x00922EA4]
        W32(c.eax + 0x10u, c.edx);  // 0066D0FC mov [eax+0x10], edx
        c.ecx = R32(0x922EBCu);  // 0066D0FF mov ecx, [0x00922EBC]
        W32(c.eax + 0x14u, c.ecx);  // 0066D105 mov [eax+0x14], ecx
        c.edx = R32(0x922EBCu);  // 0066D108 mov edx, [0x00922EBC]
        W32(c.eax + 0x18u, c.edx);  // 0066D10E mov [eax+0x18], edx
        goto loc_0066D115;  // 0066D111 jmp 0x0066D115
    }
    c.eax = 0u;  // 0066D113 xor eax, eax
loc_0066D115:
    Push(c, 0x0u);  // 0066D115 push 0x00
    Push(c, c.eax);  // 0066D117 push eax
    Push(c, c.ebp);  // 0066D118 push ebp
    Push(c, 0x0u);  // 0066D119 push 0x00
    Push(c, 0x0u);  // 0066D11B push 0x00
    Push(c, 0x0u);  // 0066D11D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0066D125);  // 0066D11F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0066D125 add esp, 0x18
    Push(c, 0x813EB0u);  // 0066D128 push 0x813EB0
    c.ecx = c.esp + 0x44u;  // 0066D12D lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x0066D136);  // 0066D131 call 0x0011EB50
    Push(c, 0x0u);  // 0066D136 push 0x00
    Push(c, 0x0u);  // 0066D138 push 0x00
    Push(c, 0x0u);  // 0066D13A push 0x00
    c.eax = c.esp + 0x4Cu;  // 0066D13C lea eax, [esp+0x4C]
    Push(c, 0xD786B4Cu);  // 0066D140 push 0xD786B4C
    Push(c, c.eax);  // 0066D145 push eax
    W32(c.esp + 0x4Cu, 0x3u);  // 0066D146 mov dword ptr [esp+0x4C], 0x03
    CallAt(c, R32(0x9221C4u), 0x0066D154);  // 0066D14E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0066D154 add esp, 0x14
    c.ecx = c.esp + 0x40u;  // 0066D157 lea ecx, [esp+0x40]
    c.esi = c.eax;  // 0066D15B mov esi, eax
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0066D15D mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0066D16A);  // 0066D165 call 0x0011D640
    Push(c, 0x0u);  // 0066D16A push 0x00
    Push(c, c.esi);  // 0066D16C push esi
    CallAt(c, R32(0x922520u), 0x0066D173);  // 0066D16D call [0x00922520]
    Push(c, 0x1Cu);  // 0066D173 push 0x1C
    c.esi = c.eax;  // 0066D175 mov esi, eax
    CallAt(c, R32(0x922928u), 0x0066D17D);  // 0066D177 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0066D17D add esp, 0x0C
    if (c.eax != 0) {  // 0066D182 jz 0x0066D1BA
        W32(c.eax, 0x7F49F8u);  // 0066D184 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 0066D18A mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.esi);  // 0066D191 mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 0066D194 mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 0066D19A mov [eax+0x0C], ecx
        c.edx = R32(0x922EA4u);  // 0066D19D mov edx, [0x00922EA4]
        W32(c.eax + 0x10u, c.edx);  // 0066D1A3 mov [eax+0x10], edx
        c.ecx = R32(0x922EBCu);  // 0066D1A6 mov ecx, [0x00922EBC]
        W32(c.eax + 0x14u, c.ecx);  // 0066D1AC mov [eax+0x14], ecx
        c.edx = R32(0x922EBCu);  // 0066D1AF mov edx, [0x00922EBC]
        W32(c.eax + 0x18u, c.edx);  // 0066D1B5 mov [eax+0x18], edx
        goto loc_0066D1BC;  // 0066D1B8 jmp 0x0066D1BC
    }
    c.eax = 0u;  // 0066D1BA xor eax, eax
loc_0066D1BC:
    Push(c, 0x0u);  // 0066D1BC push 0x00
    Push(c, c.eax);  // 0066D1BE push eax
    Push(c, c.esi);  // 0066D1BF push esi
    Push(c, 0x0u);  // 0066D1C0 push 0x00
    Push(c, 0x0u);  // 0066D1C2 push 0x00
    Push(c, 0x0u);  // 0066D1C4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0066D1CC);  // 0066D1C6 call [0x0092216C]
    Push(c, 0x40000000u);  // 0066D1CC push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0066D1D6);  // 0066D1D1 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0066D1D6 add esp, 0x1C
    Push(c, 0x82DDA8u);  // 0066D1D9 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0066D1DE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0066D1E7);  // 0066D1E2 call 0x0011EB50
    Push(c, 0x813EA8u);  // 0066D1E7 push 0x813EA8
    c.ecx = c.esp + 0x44u;  // 0066D1EC lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, 0x4u);  // 0066D1F0 mov dword ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011EB50, 0x0066D1FD);  // 0066D1F8 call 0x0011EB50
    Push(c, 0x0u);  // 0066D1FD push 0x00
    Push(c, 0x0u);  // 0066D1FF push 0x00
    c.eax = c.esp + 0x18u;  // 0066D201 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0066D205 push eax
    c.ecx = c.esp + 0x4Cu;  // 0066D206 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0066D20A push ecx
    W8(c.esp + 0x48u, uint8_t(0x5u));  // 0066D20B mov byte ptr [esp+0x48], 0x05
    CallAt(c, R32(0x9221D0u), 0x0066D216);  // 0066D210 call [0x009221D0]
    c.edx = R32(0x921F4Cu);  // 0066D216 mov edx, [0x00921F4C]
    c.ecx = c.esp + 0x24u;  // 0066D21C lea ecx, [esp+0x24]
    W32(c.esp + 0x24u, c.eax);  // 0066D220 mov [esp+0x24], eax
    c.eax = R32(c.edx + 0x944u);  // 0066D224 mov eax, [edx+0x944]
    Push(c, c.ecx);  // 0066D22A push ecx
    Push(c, c.eax);  // 0066D22B push eax
    CallAt(c, R32(0x922888u), 0x0066D232);  // 0066D22C call [0x00922888]
    c.esp = c.esp + 0x18u;  // 0066D232 add esp, 0x18
    c.ecx = c.esp + 0x40u;  // 0066D235 lea ecx, [esp+0x40]
    W8(c.esp + 0x38u, uint8_t(0x4u));  // 0066D239 mov byte ptr [esp+0x38], 0x04
    CallAt(c, 0x0011D640, 0x0066D243);  // 0066D23E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0066D243 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0066D247 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0066D254);  // 0066D24F call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 0066D254 mov edx, [0x00921F4C]
    Push(c, 0x83ABE8u);  // 0066D25A push 0x83ABE8
    Push(c, c.ecx);  // 0066D25F push ecx
    c.ecx = R32(c.edx + 0x944u);  // 0066D260 mov ecx, [edx+0x944]
    c.eax = c.esp;  // 0066D266 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0066D268 mov [esp+0x48], esp
    W32(c.eax, c.ecx);  // 0066D26C mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0066D273);  // 0066D26E call 0x0011E750
    Push(c, 0x3F800000u);  // 0066D273 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0066D27D);  // 0066D278 call 0x0011E4F0
    c.edx = c.esp + 0x4Cu;  // 0066D27D lea edx, [esp+0x4C]
    Push(c, 0x7F64F4u);  // 0066D281 push 0x7F64F4
    Push(c, c.edx);  // 0066D286 push edx
    CallAt(c, 0x0011D890, 0x0066D28C);  // 0066D287 call 0x0011D890
    c.eax = R32(c.eax);  // 0066D28C mov eax, [eax]
    Push(c, c.eax);  // 0066D28E push eax
    Push(c, c.edi);  // 0066D28F push edi
    CallAt(c, R32(0x9221A4u), 0x0066D296);  // 0066D290 call [0x009221A4]
    c.ecx = c.esp + 0x5Cu;  // 0066D296 lea ecx, [esp+0x5C]
    Push(c, 0x7F64F4u);  // 0066D29A push 0x7F64F4
    Push(c, c.ecx);  // 0066D29F push ecx
    CallAt(c, 0x0011D890, 0x0066D2A5);  // 0066D2A0 call 0x0011D890
    c.edx = R32(c.eax);  // 0066D2A5 mov edx, [eax]
    Push(c, c.edx);  // 0066D2A7 push edx
    Push(c, c.ebx);  // 0066D2A8 push ebx
    CallAt(c, R32(0x9221A4u), 0x0066D2AF);  // 0066D2A9 call [0x009221A4]
    c.eax = c.esp + 0x6Cu;  // 0066D2AF lea eax, [esp+0x6C]
    Push(c, 0x7F64F4u);  // 0066D2B3 push 0x7F64F4
    Push(c, c.eax);  // 0066D2B8 push eax
    CallAt(c, 0x0011D890, 0x0066D2BE);  // 0066D2B9 call 0x0011D890
    c.ecx = R32(c.eax);  // 0066D2BE mov ecx, [eax]
    Push(c, c.ecx);  // 0066D2C0 push ecx
    Push(c, c.ebp);  // 0066D2C1 push ebp
    CallAt(c, R32(0x9221A4u), 0x0066D2C8);  // 0066D2C2 call [0x009221A4]
    c.edx = c.esp + 0x7Cu;  // 0066D2C8 lea edx, [esp+0x7C]
    Push(c, 0x7F64F4u);  // 0066D2CC push 0x7F64F4
    Push(c, c.edx);  // 0066D2D1 push edx
    CallAt(c, 0x0011D890, 0x0066D2D7);  // 0066D2D2 call 0x0011D890
    c.eax = R32(c.eax);  // 0066D2D7 mov eax, [eax]
    c.esp = c.esp + 0x44u;  // 0066D2D9 add esp, 0x44
    Push(c, c.eax);  // 0066D2DC push eax
    Push(c, c.esi);  // 0066D2DD push esi
    CallAt(c, R32(0x9221A4u), 0x0066D2E4);  // 0066D2DE call [0x009221A4]
    Push(c, c.edi);  // 0066D2E4 push edi
    CallAt(c, R32(0x922210u), 0x0066D2EB);  // 0066D2E5 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 0066D2EB add esp, 0x0C
    if (c.eax != 0) {  // 0066D2F0 jz 0x0066D32D
        c.xmm[0] = X86Xmm{};  // 0066D2F2 xorps xmm0, xmm0
        Push(c, c.edi);  // 0066D2F5 push edi
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0066D2F6 movss [esp+0x1C], xmm0
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0066D2FC movss [esp+0x20], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0066D302 movss [esp+0x24], xmm0
        CallAt(c, R32(0x922B90u), 0x0066D30E);  // 0066D308 call [0x00922B90]
        c.esp = c.esp + 0x4u;  // 0066D30E add esp, 0x04
        c.ecx = c.esp + 0x18u;  // 0066D311 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0066D315 push ecx
        c.eax = c.eax + 0x64u;  // 0066D316 add eax, 0x64
        Push(c, c.ecx);  // 0066D319 push ecx
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0066D31A cvtsi2ss xmm0, eax
        W32(c.esp, c.xmm[0].u[0]);  // 0066D31E movss [esp], xmm0
        Push(c, c.edi);  // 0066D323 push edi
        CallAt(c, R32(0x922558u), 0x0066D32A);  // 0066D324 call [0x00922558]
        c.esp = c.esp + 0xCu;  // 0066D32A add esp, 0x0C
    }
    Push(c, 0x3F800000u);  // 0066D32D push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0066D337);  // 0066D332 call 0x0011E4F0
    Push(c, c.ebx);  // 0066D337 push ebx
    CallAt(c, R32(0x922210u), 0x0066D33E);  // 0066D338 call [0x00922210]
    c.esp = c.esp + 0x8u;  // 0066D33E add esp, 0x08
    if (c.eax != 0) {  // 0066D343 jz 0x0066D380
        c.xmm[0] = X86Xmm{};  // 0066D345 xorps xmm0, xmm0
        Push(c, c.ebx);  // 0066D348 push ebx
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0066D349 movss [esp+0x1C], xmm0
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0066D34F movss [esp+0x20], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0066D355 movss [esp+0x24], xmm0
        CallAt(c, R32(0x922B90u), 0x0066D361);  // 0066D35B call [0x00922B90]
        c.esp = c.esp + 0x4u;  // 0066D361 add esp, 0x04
        c.edx = c.esp + 0x18u;  // 0066D364 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0066D368 push edx
        c.eax = c.eax + 0x64u;  // 0066D369 add eax, 0x64
        Push(c, c.ecx);  // 0066D36C push ecx
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0066D36D cvtsi2ss xmm0, eax
        W32(c.esp, c.xmm[0].u[0]);  // 0066D371 movss [esp], xmm0
        Push(c, c.ebx);  // 0066D376 push ebx
        CallAt(c, R32(0x922558u), 0x0066D37D);  // 0066D377 call [0x00922558]
        c.esp = c.esp + 0xCu;  // 0066D37D add esp, 0x0C
    }
    Push(c, 0x3F800000u);  // 0066D380 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0066D38A);  // 0066D385 call 0x0011E4F0
    Push(c, c.ebp);  // 0066D38A push ebp
    CallAt(c, R32(0x922210u), 0x0066D391);  // 0066D38B call [0x00922210]
    c.esp = c.esp + 0x8u;  // 0066D391 add esp, 0x08
    if (c.eax != 0) {  // 0066D396 jz 0x0066D3D3
        c.xmm[0] = X86Xmm{};  // 0066D398 xorps xmm0, xmm0
        Push(c, c.ebp);  // 0066D39B push ebp
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0066D39C movss [esp+0x1C], xmm0
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0066D3A2 movss [esp+0x20], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0066D3A8 movss [esp+0x24], xmm0
        CallAt(c, R32(0x922B90u), 0x0066D3B4);  // 0066D3AE call [0x00922B90]
        c.esp = c.esp + 0x4u;  // 0066D3B4 add esp, 0x04
        c.ecx = c.esp + 0x18u;  // 0066D3B7 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0066D3BB push ecx
        c.eax = c.eax + 0x64u;  // 0066D3BC add eax, 0x64
        Push(c, c.ecx);  // 0066D3BF push ecx
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0066D3C0 cvtsi2ss xmm0, eax
        W32(c.esp, c.xmm[0].u[0]);  // 0066D3C4 movss [esp], xmm0
        Push(c, c.ebp);  // 0066D3C9 push ebp
        CallAt(c, R32(0x922558u), 0x0066D3D0);  // 0066D3CA call [0x00922558]
        c.esp = c.esp + 0xCu;  // 0066D3D0 add esp, 0x0C
    }
    Push(c, 0x3F800000u);  // 0066D3D3 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0066D3DD);  // 0066D3D8 call 0x0011E4F0
    Push(c, c.esi);  // 0066D3DD push esi
    CallAt(c, R32(0x922210u), 0x0066D3E4);  // 0066D3DE call [0x00922210]
    c.esp = c.esp + 0x8u;  // 0066D3E4 add esp, 0x08
    if (c.eax != 0) {  // 0066D3E9 jz 0x0066D426
        c.xmm[0] = X86Xmm{};  // 0066D3EB xorps xmm0, xmm0
        Push(c, c.esi);  // 0066D3EE push esi
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0066D3EF movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0066D3F5 movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0066D3FB movss [esp+0x30], xmm0
        CallAt(c, R32(0x922B90u), 0x0066D407);  // 0066D401 call [0x00922B90]
        c.esp = c.esp + 0x4u;  // 0066D407 add esp, 0x04
        c.edx = c.esp + 0x24u;  // 0066D40A lea edx, [esp+0x24]
        Push(c, c.edx);  // 0066D40E push edx
        c.eax = c.eax + 0x64u;  // 0066D40F add eax, 0x64
        Push(c, c.ecx);  // 0066D412 push ecx
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0066D413 cvtsi2ss xmm0, eax
        W32(c.esp, c.xmm[0].u[0]);  // 0066D417 movss [esp], xmm0
        Push(c, c.esi);  // 0066D41C push esi
        CallAt(c, R32(0x922558u), 0x0066D423);  // 0066D41D call [0x00922558]
        c.esp = c.esp + 0xCu;  // 0066D423 add esp, 0x0C
    }
    c.ecx = R32(c.esp + 0x30u);  // 0066D426 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 0066D42A pop edi
    c.esi = Pop(c);  // 0066D42B pop esi
    c.ebp = Pop(c);  // 0066D42C pop ebp
    W32(c.fs_base, c.ecx);  // 0066D42D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0066D434 pop ebx
    c.esp = c.esp + 0x2Cu;  // 0066D435 add esp, 0x2C
    return Ret(c);  // 0066D438 ret
}

// BroLvl_troina_Event6ChurchBattle_WaitLoop_673610 (00673610): the texts e6_church_front_1_guys, e6_church_front_2_guys, event6_grp_6a_guys, event6_grp_6b_guys, event6_grp_6c_guys, event6_grp_6d_guys, church_battle_1, church_battle_2, church_battle_3, axis; calls ScriptString_FromText, BroLvl_troina_DamageAliveInArray, Scr_Wait, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Free; the script interface's 0x922210, 0x922540, 0x9223D0; a loop; an SEH frame
void BroLvl_troina_Event6ChurchBattle_WaitLoop_673610(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00673610 push 0xFFFFFFFF
    Push(c, 0x359C60u);  // 00673612 push 0x359C60
    c.eax = R32(c.fs_base);  // 00673617 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067361D push eax
    W32(c.fs_base, c.esp);  // 0067361E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00673625 sub esp, 0x10
    Push(c, c.ebx);  // 00673628 push ebx
    Push(c, c.ebp);  // 00673629 push ebp
    c.ebx = 0u;  // 0067362A xor ebx, ebx
    Push(c, c.esi);  // 0067362C push esi
    Push(c, c.edi);  // 0067362D push edi
    W32(c.esp + 0x14u, c.ebx);  // 0067362E mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00673632 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00673636 mov [esp+0x1C], ebx
    Push(c, c.ecx);  // 0067363A push ecx
    c.ecx = c.esp;  // 0067363B mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0067363D mov [esp+0x14], esp
    Push(c, 0x814654u);  // 00673641 push 0x814654
    W32(c.esp + 0x30u, c.ebx);  // 00673646 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0067364F);  // 0067364A call 0x0011EB50
    CallAt(c, 0x00673420, 0x00673654);  // 0067364F call 0x00673420
    Push(c, 0x3E800000u);  // 00673654 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0067365E);  // 00673659 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0067365E add esp, 0x04
    c.ecx = c.esp;  // 00673661 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00673663 mov [esp+0x14], esp
    Push(c, 0x81463Cu);  // 00673667 push 0x81463C
    CallAt(c, 0x0011EB50, 0x00673671);  // 0067366C call 0x0011EB50
    CallAt(c, 0x00673420, 0x00673676);  // 00673671 call 0x00673420
    Push(c, 0x3E800000u);  // 00673676 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00673680);  // 0067367B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00673680 add esp, 0x04
    c.ecx = c.esp;  // 00673683 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00673685 mov [esp+0x14], esp
    Push(c, 0x814628u);  // 00673689 push 0x814628
    CallAt(c, 0x0011EB50, 0x00673693);  // 0067368E call 0x0011EB50
    CallAt(c, 0x00673420, 0x00673698);  // 00673693 call 0x00673420
    Push(c, 0x3E800000u);  // 00673698 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006736A2);  // 0067369D call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006736A2 add esp, 0x04
    c.ecx = c.esp;  // 006736A5 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006736A7 mov [esp+0x14], esp
    Push(c, 0x814614u);  // 006736AB push 0x814614
    CallAt(c, 0x0011EB50, 0x006736B5);  // 006736B0 call 0x0011EB50
    CallAt(c, 0x00673420, 0x006736BA);  // 006736B5 call 0x00673420
    Push(c, 0x3E800000u);  // 006736BA push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006736C4);  // 006736BF call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006736C4 add esp, 0x04
    c.ecx = c.esp;  // 006736C7 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006736C9 mov [esp+0x14], esp
    Push(c, 0x814600u);  // 006736CD push 0x814600
    CallAt(c, 0x0011EB50, 0x006736D7);  // 006736D2 call 0x0011EB50
    CallAt(c, 0x00673420, 0x006736DC);  // 006736D7 call 0x00673420
    Push(c, 0x3E800000u);  // 006736DC push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006736E6);  // 006736E1 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006736E6 add esp, 0x04
    c.ecx = c.esp;  // 006736E9 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006736EB mov [esp+0x14], esp
    Push(c, 0x8145ECu);  // 006736EF push 0x8145EC
    CallAt(c, 0x0011EB50, 0x006736F9);  // 006736F4 call 0x0011EB50
    CallAt(c, 0x00673420, 0x006736FE);  // 006736F9 call 0x00673420
    c.esp = c.esp + 0x4u;  // 006736FE add esp, 0x04
    Push(c, 0x8145DCu);  // 00673701 push 0x8145DC
    c.ecx = c.esp + 0x14u;  // 00673706 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067370F);  // 0067370A call 0x0011EB50
    Push(c, c.ebx);  // 0067370F push ebx
    c.ecx = c.esp + 0x18u;  // 00673710 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00673714 push ecx
    c.eax = 0x2D36ED4Eu;  // 00673715 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0067371A push eax
    c.edx = c.esp + 0x1Cu;  // 0067371B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0067371F push edx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00673720 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011F5D0, 0x0067372A);  // 00673725 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0067372A add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0067372D lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00673731 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0067373A);  // 00673735 call 0x0011D640
    c.eax = R32(c.esp + 0x1Cu);  // 0067373A mov eax, [esp+0x1C]
    c.ecx = 0u;  // 0067373E xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00673742 setnle cl
    if (c.ecx == c.ebx) goto loc_006737DD;  // 00673747 jz 0x006737DD
    c.edi = 0u;  // 0067374D xor edi, edi
    c.esi = 0x1u;  // 0067374F mov esi, 0x01
loc_00673754:
    c.ebp = c.esi - 0x1u;  // 00673754 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 00673759 jnb 0x00673763
        c.eax = R32(c.esp + 0x14u);  // 0067375B mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 0067375F add eax, edi
        goto loc_00673778;  // 00673761 jmp 0x00673778
    }
    c.ecx = c.esi + 0x3u;  // 00673763 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00673766 push ecx
    Push(c, c.esi);  // 00673767 push esi
    c.ecx = c.esp + 0x1Cu;  // 00673768 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00673771);  // 0067376C call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00673771 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 00673775 lea eax, [edi+edx*1]
loc_00673778:
    c.eax = R32(c.eax);  // 00673778 mov eax, [eax]
    Push(c, c.eax);  // 0067377A push eax
    CallAt(c, R32(0x922210u), 0x00673781);  // 0067377B call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00673781 add esp, 0x04
    if (c.eax == 0) goto loc_006737C1;  // 00673786 jz 0x006737C1
    if (c.ebp < R32(c.esp + 0x1Cu)) {  // 0067378C jnb 0x00673796
        c.eax = R32(c.esp + 0x14u);  // 0067378E mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 00673792 add eax, edi
        goto loc_006737AB;  // 00673794 jmp 0x006737AB
    }
    c.ecx = c.esi + 0x3u;  // 00673796 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00673799 push ecx
    Push(c, c.esi);  // 0067379A push esi
    c.ecx = c.esp + 0x1Cu;  // 0067379B lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006737A4);  // 0067379F call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 006737A4 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 006737A8 lea eax, [edi+edx*1]
loc_006737AB:
    c.eax = R32(c.eax);  // 006737AB mov eax, [eax]
    Push(c, c.eax);  // 006737AD push eax
    CallAt(c, R32(0x922540u), 0x006737B4);  // 006737AE call [0x00922540]
    Push(c, 0x3D4CCCCDu);  // 006737B4 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x006737BE);  // 006737B9 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 006737BE add esp, 0x08
loc_006737C1:
    c.eax = R32(c.esp + 0x1Cu);  // 006737C1 mov eax, [esp+0x1C]
    c.esi = c.esi + 1u;  // 006737C5 inc esi
    c.edx = 0u;  // 006737C6 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 006737C8 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006737CB add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 006737D0 setl dl
    c.ecx = c.edx;  // 006737D3 mov ecx, edx
    if (c.ecx != c.ebx) goto loc_00673754;  // 006737D7 jnz 0x00673754
loc_006737DD:
    Push(c, 0x8145CCu);  // 006737DD push 0x8145CC
    c.ecx = c.esp + 0x14u;  // 006737E2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006737EB);  // 006737E6 call 0x0011EB50
    Push(c, c.ebx);  // 006737EB push ebx
    c.ecx = c.esp + 0x18u;  // 006737EC lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006737F0 push ecx
    c.eax = 0x2D36ED4Eu;  // 006737F1 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006737F6 push eax
    c.edx = c.esp + 0x1Cu;  // 006737F7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006737FB push edx
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 006737FC mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011F5D0, 0x00673806);  // 00673801 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00673806 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00673809 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0067380D mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00673816);  // 00673811 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 00673816 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 0067381A xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0067381E setnle al
    if (c.eax == c.ebx) goto loc_006738B9;  // 00673823 jz 0x006738B9
    c.edi = 0u;  // 00673829 xor edi, edi
    c.esi = 0x1u;  // 0067382B mov esi, 0x01
loc_00673830:
    c.ebp = c.esi - 0x1u;  // 00673830 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00673835 jnb 0x0067383F
        c.eax = R32(c.esp + 0x14u);  // 00673837 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 0067383B add eax, edi
        goto loc_00673854;  // 0067383D jmp 0x00673854
    }
    c.ecx = c.esi + 0x3u;  // 0067383F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00673842 push ecx
    Push(c, c.esi);  // 00673843 push esi
    c.ecx = c.esp + 0x1Cu;  // 00673844 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0067384D);  // 00673848 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 0067384D mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 00673851 lea eax, [edi+edx*1]
loc_00673854:
    c.eax = R32(c.eax);  // 00673854 mov eax, [eax]
    Push(c, c.eax);  // 00673856 push eax
    CallAt(c, R32(0x922210u), 0x0067385D);  // 00673857 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0067385D add esp, 0x04
    if (c.eax == 0) goto loc_0067389D;  // 00673862 jz 0x0067389D
    if (c.ebp < R32(c.esp + 0x1Cu)) {  // 00673868 jnb 0x00673872
        c.eax = R32(c.esp + 0x14u);  // 0067386A mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 0067386E add eax, edi
        goto loc_00673887;  // 00673870 jmp 0x00673887
    }
    c.ecx = c.esi + 0x3u;  // 00673872 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00673875 push ecx
    Push(c, c.esi);  // 00673876 push esi
    c.ecx = c.esp + 0x1Cu;  // 00673877 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00673880);  // 0067387B call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00673880 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 00673884 lea eax, [edi+edx*1]
loc_00673887:
    c.eax = R32(c.eax);  // 00673887 mov eax, [eax]
    Push(c, c.eax);  // 00673889 push eax
    CallAt(c, R32(0x922540u), 0x00673890);  // 0067388A call [0x00922540]
    Push(c, 0x3D4CCCCDu);  // 00673890 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x0067389A);  // 00673895 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 0067389A add esp, 0x08
loc_0067389D:
    c.ecx = R32(c.esp + 0x1Cu);  // 0067389D mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 006738A1 inc esi
    c.edx = 0u;  // 006738A2 xor edx, edx
    c.eax = c.esi - 0x1u;  // 006738A4 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006738A7 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 006738AC setl dl
    c.eax = c.edx;  // 006738AF mov eax, edx
    if (c.eax != c.ebx) goto loc_00673830;  // 006738B3 jnz 0x00673830
loc_006738B9:
    Push(c, 0x8145BCu);  // 006738B9 push 0x8145BC
    c.ecx = c.esp + 0x14u;  // 006738BE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006738C7);  // 006738C2 call 0x0011EB50
    Push(c, c.ebx);  // 006738C7 push ebx
    c.ecx = c.esp + 0x18u;  // 006738C8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006738CC push ecx
    c.eax = 0x2D36ED4Eu;  // 006738CD mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006738D2 push eax
    c.edx = c.esp + 0x1Cu;  // 006738D3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006738D7 push edx
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 006738D8 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011F5D0, 0x006738E2);  // 006738DD call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006738E2 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006738E5 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 006738E9 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x006738F2);  // 006738ED call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 006738F2 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 006738F6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006738FA setnle al
    if (c.eax == c.ebx) goto loc_00673999;  // 006738FF jz 0x00673999
    c.edi = 0u;  // 00673905 xor edi, edi
    c.esi = 0x1u;  // 00673907 mov esi, 0x01
    c.esp = c.esp;  // 0067390C lea esp, [esp]
loc_00673910:
    c.ebp = c.esi - 0x1u;  // 00673910 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00673915 jnb 0x0067391F
        c.eax = R32(c.esp + 0x14u);  // 00673917 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 0067391B add eax, edi
        goto loc_00673934;  // 0067391D jmp 0x00673934
    }
    c.ecx = c.esi + 0x3u;  // 0067391F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00673922 push ecx
    Push(c, c.esi);  // 00673923 push esi
    c.ecx = c.esp + 0x1Cu;  // 00673924 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0067392D);  // 00673928 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 0067392D mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 00673931 lea eax, [edi+edx*1]
loc_00673934:
    c.eax = R32(c.eax);  // 00673934 mov eax, [eax]
    Push(c, c.eax);  // 00673936 push eax
    CallAt(c, R32(0x922210u), 0x0067393D);  // 00673937 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0067393D add esp, 0x04
    if (c.eax == 0) goto loc_0067397D;  // 00673942 jz 0x0067397D
    if (c.ebp < R32(c.esp + 0x1Cu)) {  // 00673948 jnb 0x00673952
        c.eax = R32(c.esp + 0x14u);  // 0067394A mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 0067394E add eax, edi
        goto loc_00673967;  // 00673950 jmp 0x00673967
    }
    c.ecx = c.esi + 0x3u;  // 00673952 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00673955 push ecx
    Push(c, c.esi);  // 00673956 push esi
    c.ecx = c.esp + 0x1Cu;  // 00673957 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00673960);  // 0067395B call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00673960 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 00673964 lea eax, [edi+edx*1]
loc_00673967:
    c.eax = R32(c.eax);  // 00673967 mov eax, [eax]
    Push(c, c.eax);  // 00673969 push eax
    CallAt(c, R32(0x922540u), 0x00673970);  // 0067396A call [0x00922540]
    Push(c, 0x3D4CCCCDu);  // 00673970 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x0067397A);  // 00673975 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 0067397A add esp, 0x08
loc_0067397D:
    c.ecx = R32(c.esp + 0x1Cu);  // 0067397D mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 00673981 inc esi
    c.edx = 0u;  // 00673982 xor edx, edx
    c.eax = c.esi - 0x1u;  // 00673984 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00673987 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 0067398C setl dl
    c.eax = c.edx;  // 0067398F mov eax, edx
    if (c.eax != c.ebx) goto loc_00673910;  // 00673993 jnz 0x00673910
loc_00673999:
    Push(c, 0x8145ECu);  // 00673999 push 0x8145EC
    c.ecx = c.esp + 0x14u;  // 0067399E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006739A7);  // 006739A2 call 0x0011EB50
    Push(c, c.ebx);  // 006739A7 push ebx
    c.ecx = c.esp + 0x18u;  // 006739A8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006739AC push ecx
    c.eax = 0x2D36ED4Eu;  // 006739AD mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006739B2 push eax
    c.edx = c.esp + 0x1Cu;  // 006739B3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006739B7 push edx
    W8(c.esp + 0x38u, uint8_t(0x4u));  // 006739B8 mov byte ptr [esp+0x38], 0x04
    CallAt(c, 0x0011F5D0, 0x006739C2);  // 006739BD call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006739C2 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006739C5 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 006739C9 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x006739D2);  // 006739CD call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 006739D2 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 006739D6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006739DA setnle al
    if (c.eax == c.ebx) goto loc_00673A79;  // 006739DF jz 0x00673A79
    c.edi = 0u;  // 006739E5 xor edi, edi
    c.esi = 0x1u;  // 006739E7 mov esi, 0x01
    c.esp = c.esp;  // 006739EC lea esp, [esp]
loc_006739F0:
    c.ebp = c.esi - 0x1u;  // 006739F0 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006739F5 jnb 0x006739FF
        c.eax = R32(c.esp + 0x14u);  // 006739F7 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 006739FB add eax, edi
        goto loc_00673A14;  // 006739FD jmp 0x00673A14
    }
    c.ecx = c.esi + 0x3u;  // 006739FF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00673A02 push ecx
    Push(c, c.esi);  // 00673A03 push esi
    c.ecx = c.esp + 0x1Cu;  // 00673A04 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00673A0D);  // 00673A08 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00673A0D mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 00673A11 lea eax, [edi+edx*1]
loc_00673A14:
    c.eax = R32(c.eax);  // 00673A14 mov eax, [eax]
    Push(c, c.eax);  // 00673A16 push eax
    CallAt(c, R32(0x922210u), 0x00673A1D);  // 00673A17 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00673A1D add esp, 0x04
    if (c.eax == 0) goto loc_00673A5D;  // 00673A22 jz 0x00673A5D
    if (c.ebp < R32(c.esp + 0x1Cu)) {  // 00673A28 jnb 0x00673A32
        c.eax = R32(c.esp + 0x14u);  // 00673A2A mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 00673A2E add eax, edi
        goto loc_00673A47;  // 00673A30 jmp 0x00673A47
    }
    c.ecx = c.esi + 0x3u;  // 00673A32 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00673A35 push ecx
    Push(c, c.esi);  // 00673A36 push esi
    c.ecx = c.esp + 0x1Cu;  // 00673A37 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00673A40);  // 00673A3B call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00673A40 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 00673A44 lea eax, [edi+edx*1]
loc_00673A47:
    c.eax = R32(c.eax);  // 00673A47 mov eax, [eax]
    Push(c, c.eax);  // 00673A49 push eax
    CallAt(c, R32(0x922540u), 0x00673A50);  // 00673A4A call [0x00922540]
    Push(c, 0x3D4CCCCDu);  // 00673A50 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x00673A5A);  // 00673A55 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00673A5A add esp, 0x08
loc_00673A5D:
    c.ecx = R32(c.esp + 0x1Cu);  // 00673A5D mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 00673A61 inc esi
    c.edx = 0u;  // 00673A62 xor edx, edx
    c.eax = c.esi - 0x1u;  // 00673A64 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00673A67 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00673A6C setl dl
    c.eax = c.edx;  // 00673A6F mov eax, edx
    if (c.eax != c.ebx) goto loc_006739F0;  // 00673A73 jnz 0x006739F0
loc_00673A79:
    Push(c, 0x83208Cu);  // 00673A79 push 0x83208C
    c.ecx = c.esp + 0x14u;  // 00673A7E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00673A87);  // 00673A82 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 00673A87 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00673A8B push eax
    c.ecx = c.esp + 0x18u;  // 00673A8C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00673A90 push ecx
    W8(c.esp + 0x30u, uint8_t(0x5u));  // 00673A91 mov byte ptr [esp+0x30], 0x05
    CallAt(c, R32(0x9223D0u), 0x00673A9C);  // 00673A96 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00673A9C add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00673A9F lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00673AA3 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00673AAC);  // 00673AA7 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 00673AAC mov ecx, [esp+0x1C]
    c.eax = 0u;  // 00673AB0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00673AB4 setnle al
    if (c.eax == c.ebx) goto loc_00673B41;  // 00673AB9 jz 0x00673B41
    c.edi = 0u;  // 00673ABF xor edi, edi
    c.esi = 0x1u;  // 00673AC1 mov esi, 0x01
loc_00673AC6:
    c.ebp = c.esi - 0x1u;  // 00673AC6 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00673ACB jnb 0x00673AD6
        c.edx = R32(c.esp + 0x14u);  // 00673ACD mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 00673AD1 lea eax, [edi+edx*1]
        goto loc_00673AEB;  // 00673AD4 jmp 0x00673AEB
    }
    c.eax = c.esi + 0x3u;  // 00673AD6 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00673AD9 push eax
    Push(c, c.esi);  // 00673ADA push esi
    c.ecx = c.esp + 0x1Cu;  // 00673ADB lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00673AE4);  // 00673ADF call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 00673AE4 mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 00673AE8 lea eax, [edi+ecx*1]
loc_00673AEB:
    c.eax = R32(c.eax);  // 00673AEB mov eax, [eax]
    Push(c, c.eax);  // 00673AED push eax
    CallAt(c, R32(0x922210u), 0x00673AF4);  // 00673AEE call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00673AF4 add esp, 0x04
    if (c.eax == 0) goto loc_00673B2B;  // 00673AF9 jz 0x00673B2B
    if (c.ebp < R32(c.esp + 0x1Cu)) {  // 00673AFF jnb 0x00673B0A
        c.edx = R32(c.esp + 0x14u);  // 00673B01 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 00673B05 lea eax, [edi+edx*1]
        goto loc_00673B1F;  // 00673B08 jmp 0x00673B1F
    }
    c.eax = c.esi + 0x3u;  // 00673B0A lea eax, [esi+0x03]
    Push(c, c.eax);  // 00673B0D push eax
    Push(c, c.esi);  // 00673B0E push esi
    c.ecx = c.esp + 0x1Cu;  // 00673B0F lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00673B18);  // 00673B13 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 00673B18 mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 00673B1C lea eax, [edi+ecx*1]
loc_00673B1F:
    c.eax = R32(c.eax);  // 00673B1F mov eax, [eax]
    Push(c, c.eax);  // 00673B21 push eax
    CallAt(c, R32(0x922540u), 0x00673B28);  // 00673B22 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 00673B28 add esp, 0x04
loc_00673B2B:
    c.ecx = R32(c.esp + 0x1Cu);  // 00673B2B mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 00673B2F inc esi
    c.eax = 0u;  // 00673B30 xor eax, eax
    c.edi = c.edi + 0x4u;  // 00673B32 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00673B35 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00673B3A setl al
    if (c.eax != c.ebx) goto loc_00673AC6;  // 00673B3F jnz 0x00673AC6
loc_00673B41:
    c.eax = R32(c.esp + 0x14u);  // 00673B41 mov eax, [esp+0x14]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00673B47 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != ub) {  // 00673B4F jz 0x00673B5A
        Push(c, c.eax);  // 00673B51 push eax
        CallAt(c, 0x002F5E10, 0x00673B57);  // 00673B52 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00673B57 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 00673B5A mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 00673B5E pop edi
    c.esi = Pop(c);  // 00673B5F pop esi
    c.ebp = Pop(c);  // 00673B60 pop ebp
    W32(c.fs_base, c.ecx);  // 00673B61 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00673B68 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00673B69 add esp, 0x1C
    return Ret(c);  // 00673B6C ret
}

// BroLvl_troina_Event6Final_WaitTill_674120 (00674120): a piece of BroLvl_troina_Event6Final (+0x5B0); the texts script_origin, bloomfield, hawkins, kelly, TroEvt14, TRO_E14_L, TRO_E14_R; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release, ScriptString_Copy, Scr_Wait; the script interface's 0x922B20, 0x9222F0, 0x9224FC, 0x922848, 0x92284C, 0x922928, 0x92216C, 0x922C44, 0x922A30, 0x9221E8, 0x922A34, 0x9221EC, 0x9221A4; an SEH frame
void BroLvl_troina_Event6Final_WaitTill_674120(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00674120 mov eax, fs:[0x00000000]
    c.ecx = R32(0x921F4Cu);  // 00674126 mov ecx, [0x00921F4C]
    Push(c, 0xFFFFFFFFu);  // 0067412C push 0xFFFFFFFF
    Push(c, 0x359D14u);  // 0067412E push 0x359D14
    Push(c, c.eax);  // 00674133 push eax
    W32(c.fs_base, c.esp);  // 00674134 mov fs:[0x00000000], esp
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x926u)));  // 0067413B mov al, byte ptr [ecx+0x926]
    c.esp = c.esp - 0x30u;  // 00674141 sub esp, 0x30
    ua = (c.eax & 0xFF);
    Push(c, c.ebx);  // 00674146 push ebx
    Push(c, c.ebp);  // 00674147 push ebp
    Push(c, c.esi);  // 00674148 push esi
    Push(c, c.edi);  // 00674149 push edi
    if (ua == 0) {  // 0067414A jnz 0x00674166
        c.eax = 0x683B8044u;  // 0067414C mov eax, 0x683B8044
        Push(c, c.eax);  // 00674151 push eax
        Push(c, c.ecx);  // 00674152 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 00674153 mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 00674156 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 00674158 mov [esp+0x20], esp
        W32(c.eax, c.ecx);  // 0067415C mov [eax], ecx
        CallAt(c, 0x0011E570, 0x00674163);  // 0067415E call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00674163 add esp, 0x08
    }
    Push(c, 0x83AB88u);  // 00674166 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 0067416B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00674174);  // 0067416F call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 00674174 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x7F8u);  // 0067417A mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 00674180 push eax
    c.ecx = c.esp + 0x2Cu;  // 00674181 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00674185 push ecx
    W32(c.esp + 0x50u, 0x0u);  // 00674186 mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x922B20u), 0x00674194);  // 0067418E call [0x00922B20]
    c.edx = R32(c.eax);  // 00674194 mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 00674196 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 0067419A mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 0067419D mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 006741A1 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 006741A4 push 0x00
    c.eax = c.esp + 0x28u;  // 006741A6 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006741AA push eax
    c.ecx = c.esp + 0x20u;  // 006741AB lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006741AF push ecx
    W32(c.esp + 0x38u, c.edx);  // 006741B0 mov [esp+0x38], edx
    CallAt(c, R32(0x9222F0u), 0x006741BA);  // 006741B4 call [0x009222F0]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 006741BA or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006741BD add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006741C0 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006741C4 mov esi, eax
    W32(c.esp + 0x48u, c.ebp);  // 006741C6 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x006741CF);  // 006741CA call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 006741CF mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x7F8u);  // 006741D5 mov eax, [edx+0x7F8]
    Push(c, c.esi);  // 006741DB push esi
    Push(c, c.eax);  // 006741DC push eax
    CallAt(c, R32(0x9224FCu), 0x006741E3);  // 006741DD call [0x009224FC]
    c.ebx = 0x1u;  // 006741E3 mov ebx, 0x01
    Push(c, c.ebx);  // 006741E8 push ebx
    CallAt(c, R32(0x922848u), 0x006741EF);  // 006741E9 call [0x00922848]
    c.esp = c.esp + 0xCu;  // 006741EF add esp, 0x0C
    CallAt(c, R32(0x92284Cu), 0x006741F8);  // 006741F2 call [0x0092284C]
    c.eax = R32(0x921F4Cu);  // 006741F8 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006741FF jz 0x00674206
        c.eax = c.eax + 0x4u;  // 00674201 add eax, 0x04
        goto loc_00674208;  // 00674204 jmp 0x00674208
    }
    c.eax = 0u;  // 00674206 xor eax, eax
loc_00674208:
    LoadSS(c, 0, R32(0x83EAF4u));  // 00674208 movss xmm0, dword ptr [0x0083EAF4]
    c.esi = R32(c.eax);  // 00674210 mov esi, [eax]
    Push(c, 0x14u);  // 00674212 push 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00674214 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x00674220);  // 0067421A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00674220 add esp, 0x04
    if (c.eax != 0) {  // 00674225 jz 0x00674243
        c.ecx = R32(c.esp + 0x10u);  // 00674227 mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4BE4u);  // 0067422B mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 00674231 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 00674238 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 0067423B mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t((c.ebx & 0xFF)));  // 0067423E mov byte ptr [eax+0x10], bl
        goto loc_00674245;  // 00674241 jmp 0x00674245
    }
    c.eax = 0u;  // 00674243 xor eax, eax
loc_00674245:
    Push(c, 0x0u);  // 00674245 push 0x00
    Push(c, c.eax);  // 00674247 push eax
    Push(c, c.esi);  // 00674248 push esi
    Push(c, 0x0u);  // 00674249 push 0x00
    Push(c, 0x0u);  // 0067424B push 0x00
    Push(c, 0x0u);  // 0067424D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00674255);  // 0067424F call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 00674255 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0067425A add esp, 0x18
    if (c.eax != 0) {  // 0067425F jz 0x00674266
        c.eax = c.eax + 0x4u;  // 00674261 add eax, 0x04
        goto loc_00674268;  // 00674264 jmp 0x00674268
    }
    c.eax = 0u;  // 00674266 xor eax, eax
loc_00674268:
    c.esi = R32(c.eax);  // 00674268 mov esi, [eax]
    Push(c, 0xCu);  // 0067426A push 0x0C
    CallAt(c, R32(0x922928u), 0x00674272);  // 0067426C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00674272 add esp, 0x04
    if (c.eax != 0) {  // 00674277 jz 0x0067428B
        W32(c.eax, 0x7F5BA0u);  // 00674279 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x667A40u);  // 0067427F mov dword ptr [eax+0x04], 0x667A40
        W32(c.eax + 0x8u, c.esi);  // 00674286 mov [eax+0x08], esi
        goto loc_0067428D;  // 00674289 jmp 0x0067428D
    }
    c.eax = 0u;  // 0067428B xor eax, eax
loc_0067428D:
    Push(c, 0x0u);  // 0067428D push 0x00
    Push(c, c.eax);  // 0067428F push eax
    Push(c, c.esi);  // 00674290 push esi
    Push(c, 0x0u);  // 00674291 push 0x00
    Push(c, 0x0u);  // 00674293 push 0x00
    Push(c, 0x0u);  // 00674295 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0067429D);  // 00674297 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0067429D add esp, 0x18
    Push(c, 0x7F602Cu);  // 006742A0 push 0x7F602C
    c.ecx = c.esp + 0x14u;  // 006742A5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006742AE);  // 006742A9 call 0x0011EB50
    c.esi = R32(0x921F4Cu);  // 006742AE mov esi, [0x00921F4C]
    Push(c, c.ecx);  // 006742B4 push ecx
    c.edx = c.esp + 0x14u;  // 006742B5 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 006742B9 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006742BB mov [esp+0x1C], esp
    Push(c, c.edx);  // 006742BF push edx
    W32(c.esp + 0x50u, c.ebx);  // 006742C0 mov [esp+0x50], ebx
    c.esi = c.esi + 0x854u;  // 006742C4 add esi, 0x854
    CallAt(c, 0x0011D5E0, 0x006742CF);  // 006742CA call 0x0011D5E0
    c.eax = R32(c.esi);  // 006742CF mov eax, [esi]
    Push(c, c.eax);  // 006742D1 push eax
    CallAt(c, R32(0x922C44u), 0x006742D8);  // 006742D2 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006742D8 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006742DB lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.ebp);  // 006742DF mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x006742E8);  // 006742E3 call 0x0011D640
    Push(c, 0x7F96D8u);  // 006742E8 push 0x7F96D8
    c.ecx = c.esp + 0x14u;  // 006742ED lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006742F6);  // 006742F1 call 0x0011EB50
    c.esi = R32(0x921F4Cu);  // 006742F6 mov esi, [0x00921F4C]
    Push(c, c.ecx);  // 006742FC push ecx
    c.edx = c.esp + 0x14u;  // 006742FD lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00674301 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00674303 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00674307 push edx
    W32(c.esp + 0x50u, 0x2u);  // 00674308 mov dword ptr [esp+0x50], 0x02
    c.esi = c.esi + 0x8E8u;  // 00674310 add esi, 0x8E8
    CallAt(c, 0x0011D5E0, 0x0067431B);  // 00674316 call 0x0011D5E0
    c.eax = R32(c.esi);  // 0067431B mov eax, [esi]
    Push(c, c.eax);  // 0067431D push eax
    CallAt(c, R32(0x922C44u), 0x00674324);  // 0067431E call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00674324 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00674327 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.ebp);  // 0067432B mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x00674334);  // 0067432F call 0x0011D640
    Push(c, 0x7F6024u);  // 00674334 push 0x7F6024
    c.ecx = c.esp + 0x14u;  // 00674339 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00674342);  // 0067433D call 0x0011EB50
    c.esi = R32(0x921F4Cu);  // 00674342 mov esi, [0x00921F4C]
    Push(c, c.ecx);  // 00674348 push ecx
    c.edx = c.esp + 0x14u;  // 00674349 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0067434D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0067434F mov [esp+0x1C], esp
    Push(c, c.edx);  // 00674353 push edx
    W32(c.esp + 0x50u, 0x3u);  // 00674354 mov dword ptr [esp+0x50], 0x03
    c.esi = c.esi + 0x840u;  // 0067435C add esi, 0x840
    CallAt(c, 0x0011D5E0, 0x00674367);  // 00674362 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00674367 mov eax, [esi]
    Push(c, c.eax);  // 00674369 push eax
    CallAt(c, R32(0x922C44u), 0x00674370);  // 0067436A call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00674370 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00674373 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.ebp);  // 00674377 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x00674380);  // 0067437B call 0x0011D640
    Push(c, 0x8146F4u);  // 00674380 push 0x8146F4
    c.ecx = c.esp + 0x14u;  // 00674385 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067438E);  // 00674389 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 0067438E mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x48u, 0x4u);  // 00674394 mov dword ptr [esp+0x48], 0x04
    if (ua != 0) {  // 0067439C jz 0x006743A3
        c.eax = c.eax + 0x6u;  // 0067439E add eax, 0x06
        goto loc_006743A5;  // 006743A1 jmp 0x006743A5
    }
    c.eax = 0u;  // 006743A3 xor eax, eax
loc_006743A5:
    Push(c, c.ebx);  // 006743A5 push ebx
    Push(c, 0x3F000000u);  // 006743A6 push 0x3F000000
    Push(c, 0x3F000000u);  // 006743AB push 0x3F000000
    Push(c, 0x5B1AF321u);  // 006743B0 push 0x5B1AF321
    Push(c, c.eax);  // 006743B5 push eax
    CallAt(c, R32(0x922A30u), 0x006743BC);  // 006743B6 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 006743BC add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006743BF lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 006743C3 mov [esp+0x18], eax
    W32(c.esp + 0x48u, c.ebp);  // 006743C7 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x006743D0);  // 006743CB call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 006743D0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006743D7 jz 0x006743DE
        c.ecx = c.eax + 0x4u;  // 006743D9 lea ecx, [eax+0x04]
        goto loc_006743E0;  // 006743DC jmp 0x006743E0
    }
    c.ecx = 0u;  // 006743DE xor ecx, ecx
loc_006743E0:
    c.eax = 0x5B1AF321u;  // 006743E0 mov eax, 0x5B1AF321
    Push(c, c.eax);  // 006743E5 push eax
    Push(c, c.ecx);  // 006743E6 push ecx
    c.ecx = R32(c.ecx);  // 006743E7 mov ecx, [ecx]
    c.eax = c.esp;  // 006743E9 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006743EB mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006743EF mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006743F6);  // 006743F1 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006743F6 add esp, 0x08
    Push(c, 0x83AB88u);  // 006743F9 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 006743FE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00674407);  // 00674402 call 0x0011EB50
    c.edx = R32(0x921F60u);  // 00674407 mov edx, [0x00921F60]
    Push(c, c.edx);  // 0067440D push edx
    c.eax = c.esp + 0x38u;  // 0067440E lea eax, [esp+0x38]
    Push(c, c.eax);  // 00674412 push eax
    W32(c.esp + 0x50u, 0x5u);  // 00674413 mov dword ptr [esp+0x50], 0x05
    CallAt(c, R32(0x922B20u), 0x00674421);  // 0067441B call [0x00922B20]
    c.ecx = R32(c.eax);  // 00674421 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00674423 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00674426 mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 00674429 mov [esp+0x24], ecx
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 0067442D movss xmm2, dword ptr [esp+0x24]
    W32(c.esp + 0x28u, c.edx);  // 00674433 mov [esp+0x28], edx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00674437 movss xmm1, dword ptr [esp+0x28]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x7E5BF0u);  // 0067443D subss xmm1, [0x007E5BF0]
    Push(c, 0x0u);  // 00674445 push 0x00
    c.ecx = c.esp + 0x34u;  // 00674447 lea ecx, [esp+0x34]
    W32(c.esp + 0x30u, c.eax);  // 0067444B mov [esp+0x30], eax
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0067444F movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB3Cu));  // 00674455 addss xmm0, [0x0083EB3C]
    Push(c, c.ecx);  // 0067445D push ecx
    c.edx = c.esp + 0x20u;  // 0067445E lea edx, [esp+0x20]
    Push(c, c.edx);  // 00674462 push edx
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 00674463 movss [esp+0x3C], xmm2
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 00674469 movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0067446F movss [esp+0x44], xmm0
    CallAt(c, R32(0x9222F0u), 0x0067447B);  // 00674475 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0067447B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0067447E lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00674482 mov esi, eax
    W32(c.esp + 0x48u, c.ebp);  // 00674484 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x0067448D);  // 00674488 call 0x0011D640
    Push(c, 0x83AB88u);  // 0067448D push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00674492 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067449B);  // 00674496 call 0x0011EB50
    c.eax = R32(0x921F60u);  // 0067449B mov eax, [0x00921F60]
    Push(c, c.eax);  // 006744A0 push eax
    c.ecx = c.esp + 0x38u;  // 006744A1 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006744A5 push ecx
    W32(c.esp + 0x50u, 0x6u);  // 006744A6 mov dword ptr [esp+0x50], 0x06
    CallAt(c, R32(0x922B20u), 0x006744B4);  // 006744AE call [0x00922B20]
    c.edx = R32(c.eax);  // 006744B4 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006744B6 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 006744B9 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 006744BD mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 006744C0 movss xmm2, dword ptr [esp+0x24]
    W32(c.esp + 0x28u, c.ecx);  // 006744C6 mov [esp+0x28], ecx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 006744CA movss xmm1, dword ptr [esp+0x28]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x7E5BF0u));  // 006744D0 addss xmm1, [0x007E5BF0]
    Push(c, 0x0u);  // 006744D8 push 0x00
    c.eax = c.esp + 0x34u;  // 006744DA lea eax, [esp+0x34]
    W32(c.esp + 0x30u, c.edx);  // 006744DE mov [esp+0x30], edx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 006744E2 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB3Cu));  // 006744E8 addss xmm0, [0x0083EB3C]
    Push(c, c.eax);  // 006744F0 push eax
    c.ecx = c.esp + 0x20u;  // 006744F1 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006744F5 push ecx
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 006744F6 movss [esp+0x3C], xmm2
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 006744FC movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00674502 movss [esp+0x44], xmm0
    CallAt(c, R32(0x9222F0u), 0x0067450E);  // 00674508 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0067450E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00674511 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00674515 mov edi, eax
    W32(c.esp + 0x48u, c.ebp);  // 00674517 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x00674520);  // 0067451B call 0x0011D640
    Push(c, 0x8146E8u);  // 00674520 push 0x8146E8
    c.ecx = c.esp + 0x14u;  // 00674525 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067452E);  // 00674529 call 0x0011EB50
    Push(c, 0x0u);  // 0067452E push 0x00
    Push(c, 0x25635B90u);  // 00674530 push 0x25635B90
    c.edx = c.esp + 0x18u;  // 00674535 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00674539 push edx
    Push(c, c.esi);  // 0067453A push esi
    W32(c.esp + 0x58u, 0x7u);  // 0067453B mov dword ptr [esp+0x58], 0x07
    CallAt(c, R32(0x9221E8u), 0x00674549);  // 00674543 call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 00674549 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0067454C lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 00674550 mov ebx, eax
    W32(c.esp + 0x48u, c.ebp);  // 00674552 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x0067455B);  // 00674556 call 0x0011D640
    c.eax = 0x25635B90u;  // 0067455B mov eax, 0x25635B90
    Push(c, c.eax);  // 00674560 push eax
    Push(c, c.ecx);  // 00674561 push ecx
    c.eax = c.esp;  // 00674562 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00674564 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00674568 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0067456F);  // 0067456A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0067456F add esp, 0x08
    Push(c, 0x8146DCu);  // 00674572 push 0x8146DC
    c.ecx = c.esp + 0x18u;  // 00674577 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00674580);  // 0067457B call 0x0011EB50
    Push(c, 0x0u);  // 00674580 push 0x00
    Push(c, 0x25635B90u);  // 00674582 push 0x25635B90
    c.eax = c.esp + 0x1Cu;  // 00674587 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0067458B push eax
    Push(c, c.edi);  // 0067458C push edi
    W32(c.esp + 0x58u, 0x8u);  // 0067458D mov dword ptr [esp+0x58], 0x08
    CallAt(c, R32(0x9221E8u), 0x0067459B);  // 00674595 call [0x009221E8]
    c.esp = c.esp + 0x10u;  // 0067459B add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0067459E lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006745A2 mov esi, eax
    W32(c.esp + 0x48u, c.ebp);  // 006745A4 mov [esp+0x48], ebp
    CallAt(c, 0x0011D640, 0x006745AD);  // 006745A8 call 0x0011D640
    c.eax = 0x25635B90u;  // 006745AD mov eax, 0x25635B90
    Push(c, c.eax);  // 006745B2 push eax
    Push(c, c.ecx);  // 006745B3 push ecx
    c.eax = c.esp;  // 006745B4 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006745B6 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 006745BA mov [eax], edi
    CallAt(c, 0x0011E570, 0x006745C1);  // 006745BC call 0x0011E570
    c.ecx = R32(c.esp + 0x20u);  // 006745C1 mov ecx, [esp+0x20]
    Push(c, 0x0u);  // 006745C5 push 0x00
    Push(c, 0xF95C2FCFu);  // 006745C7 push 0xF95C2FCF
    Push(c, c.ecx);  // 006745CC push ecx
    CallAt(c, R32(0x922A34u), 0x006745D3);  // 006745CD call [0x00922A34]
    Push(c, c.ebx);  // 006745D3 push ebx
    CallAt(c, R32(0x9221ECu), 0x006745DA);  // 006745D4 call [0x009221EC]
    Push(c, c.esi);  // 006745DA push esi
    CallAt(c, R32(0x9221ECu), 0x006745E1);  // 006745DB call [0x009221EC]
    Push(c, 0x41700000u);  // 006745E1 push 0x41700000
    CallAt(c, 0x0011E4F0, 0x006745EB);  // 006745E6 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 006745EB mov eax, [0x00921F4C]
    c.esp = c.esp + 0x20u;  // 006745F0 add esp, 0x20
    if (c.eax != 0) {  // 006745F5 jz 0x006745FC
        c.eax = c.eax + 0x4u;  // 006745F7 add eax, 0x04
        goto loc_006745FE;  // 006745FA jmp 0x006745FE
    }
    c.eax = 0u;  // 006745FC xor eax, eax
loc_006745FE:
    c.edx = R32(c.eax);  // 006745FE mov edx, [eax]
    Push(c, 0xD66816C5u);  // 00674600 push 0xD66816C5
    Push(c, c.edx);  // 00674605 push edx
    CallAt(c, R32(0x9221A4u), 0x0067460C);  // 00674606 call [0x009221A4]
    Push(c, 0x40A00000u);  // 0067460C push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00674616);  // 00674611 call 0x0011E4F0
    Push(c, 0x40C00000u);  // 00674616 push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x00674620);  // 0067461B call 0x0011E4F0
    c.ecx = R32(c.esp + 0x50u);  // 00674620 mov ecx, [esp+0x50]
    c.esp = c.esp + 0x10u;  // 00674624 add esp, 0x10
    c.edi = Pop(c);  // 00674627 pop edi
    c.esi = Pop(c);  // 00674628 pop esi
    c.ebp = Pop(c);  // 00674629 pop ebp
    W32(c.fs_base, c.ecx);  // 0067462A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00674631 pop ebx
    c.esp = c.esp + 0x3Cu;  // 00674632 add esp, 0x3C
    return Ret(c);  // 00674635 ret
}

// BroLvl_troina_Event6FlakBomb_WaitTill_6793D0 (006793D0): the texts script_origin, bomb_use_trig, event6_bomb, plant_bomb, flak88_d1, fire_nosmk_plume_sm_a, flak88_smoke, flak88_exp, vehicle_explode, flak88_destroyed; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, BroLvl_troina_Wait_667EC0, BroLvl_troina_CoverDustFx_2, Scr_Wait, Scr_HashName; the script interface's 0x9222F0, 0x922B24, 0x9221C4, 0x9225C0, 0x922544, 0x9221DC, 0x922928, 0x92216C, 0x922540, 0x922B90, 0x922558, 0x922548, 0x922B20, 0x922444, 0x9221A4; an SEH frame
void BroLvl_troina_Event6FlakBomb_WaitTill_6793D0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006793D0 push 0xFFFFFFFF
    Push(c, 0x35A2CEu);  // 006793D2 push 0x35A2CE
    c.eax = R32(c.fs_base);  // 006793D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006793DD push eax
    W32(c.fs_base, c.esp);  // 006793DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 006793E5 sub esp, 0x30
    LoadSS(c, 0, R32(0x814AD4u));  // 006793E8 movss xmm0, dword ptr [0x00814AD4]
    Push(c, c.ebx);  // 006793F0 push ebx
    Push(c, c.ebp);  // 006793F1 push ebp
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006793F2 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x814AD0u));  // 006793F8 movss xmm0, dword ptr [0x00814AD0]
    c.eax = R32(c.esp + 0x20u);  // 00679400 mov eax, [esp+0x20]
    Push(c, c.esi);  // 00679404 push esi
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00679405 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x7FA91Cu));  // 0067940B movss xmm0, dword ptr [0x007FA91C]
    c.ecx = R32(c.esp + 0x28u);  // 00679413 mov ecx, [esp+0x28]
    Push(c, c.edi);  // 00679417 push edi
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00679418 movss [esp+0x30], xmm0
    c.edx = R32(c.esp + 0x30u);  // 0067941E mov edx, [esp+0x30]
    W32(c.esp + 0x20u, c.ecx);  // 00679422 mov [esp+0x20], ecx
    Push(c, 0x83AB88u);  // 00679426 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 0067942B lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.eax);  // 0067942F mov [esp+0x20], eax
    W32(c.esp + 0x28u, c.edx);  // 00679433 mov [esp+0x28], edx
    CallAt(c, 0x0011EB50, 0x0067943C);  // 00679437 call 0x0011EB50
    Push(c, 0x0u);  // 0067943C push 0x00
    c.eax = c.esp + 0x20u;  // 0067943E lea eax, [esp+0x20]
    Push(c, c.eax);  // 00679442 push eax
    c.ecx = c.esp + 0x18u;  // 00679443 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00679447 push ecx
    W32(c.esp + 0x54u, 0x0u);  // 00679448 mov dword ptr [esp+0x54], 0x00
    CallAt(c, R32(0x9222F0u), 0x00679456);  // 00679450 call [0x009222F0]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00679456 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 00679459 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0067945C lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 00679460 mov ebp, eax
    W32(c.esp + 0x48u, c.esi);  // 00679462 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0067946B);  // 00679466 call 0x0011D640
    c.eax = R32(c.esp + 0x1Cu);  // 0067946B mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 0067946F mov ecx, [esp+0x20]
    c.esp = c.esp - 0xCu;  // 00679473 sub esp, 0x0C
    c.edx = c.esp;  // 00679476 mov edx, esp
    W32(c.edx, c.eax);  // 00679478 mov [edx], eax
    c.eax = R32(c.esp + 0x30u);  // 0067947A mov eax, [esp+0x30]
    W32(c.edx + 0x4u, c.ecx);  // 0067947E mov [edx+0x04], ecx
    Push(c, c.ebp);  // 00679481 push ebp
    W32(c.edx + 0x8u, c.eax);  // 00679482 mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x0067948B);  // 00679485 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 0067948B add esp, 0x10
    Push(c, 0x814AC0u);  // 0067948E push 0x814AC0
    c.ecx = c.esp + 0x14u;  // 00679493 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067949C);  // 00679497 call 0x0011EB50
    Push(c, 0x0u);  // 0067949C push 0x00
    Push(c, 0x0u);  // 0067949E push 0x00
    Push(c, 0x0u);  // 006794A0 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006794A2 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006794A6 push 0xD786B4C
    Push(c, c.ecx);  // 006794AB push ecx
    W32(c.esp + 0x5Cu, 0x1u);  // 006794AC mov dword ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221C4u), 0x006794BA);  // 006794B4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006794BA add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006794BD lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006794C1 mov ebx, eax
    W32(c.esp + 0x48u, c.esi);  // 006794C3 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x006794CC);  // 006794C7 call 0x0011D640
    Push(c, 0xE42B4EF1u);  // 006794CC push 0xE42B4EF1
    Push(c, c.ebx);  // 006794D1 push ebx
    CallAt(c, R32(0x9225C0u), 0x006794D8);  // 006794D2 call [0x009225C0]
    c.eax = R32(0x921F4Cu);  // 006794D8 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x908u)));  // 006794DD mov cl, byte ptr [eax+0x908]
    c.esp = c.esp + 0x8u;  // 006794E3 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 006794E8 jnz 0x00679504
        c.edx = R32(c.eax + 0x4u);  // 006794EA mov edx, [eax+0x04]
        c.ecx = 0x19F3D9F5u;  // 006794ED mov ecx, 0x19F3D9F5
        Push(c, c.ecx);  // 006794F2 push ecx
        Push(c, c.ecx);  // 006794F3 push ecx
        c.ecx = c.esp;  // 006794F4 mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 006794F6 mov [esp+0x1C], esp
        W32(c.ecx, c.edx);  // 006794FA mov [ecx], edx
        CallAt(c, 0x0011E570, 0x00679501);  // 006794FC call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00679501 add esp, 0x08
    }
    Push(c, 0x814AB4u);  // 00679504 push 0x814AB4
    c.ecx = c.esp + 0x14u;  // 00679509 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00679512);  // 0067950D call 0x0011EB50
    Push(c, 0x0u);  // 00679512 push 0x00
    Push(c, 0x0u);  // 00679514 push 0x00
    Push(c, 0x0u);  // 00679516 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00679518 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0067951C push 0xD786B4C
    Push(c, c.eax);  // 00679521 push eax
    W32(c.esp + 0x5Cu, 0x2u);  // 00679522 mov dword ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x9221C4u), 0x00679530);  // 0067952A call [0x009221C4]
    c.edi = c.eax;  // 00679530 mov edi, eax
    c.esp = c.esp + 0x14u;  // 00679532 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00679535 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.edi);  // 00679539 mov [esp+0x14], edi
    W32(c.esp + 0x48u, c.esi);  // 0067953D mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x00679546);  // 00679541 call 0x0011D640
    Push(c, 0x0u);  // 00679546 push 0x00
    Push(c, c.edi);  // 00679548 push edi
    CallAt(c, R32(0x922544u), 0x0067954F);  // 00679549 call [0x00922544]
    c.ecx = R32(0x921F4Cu);  // 0067954F mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00679555 add esp, 0x08
    W8(c.ecx + 0x924u, uint8_t(0x1u));  // 00679558 mov byte ptr [ecx+0x924], 0x01
    Push(c, 0x7FFCB4u);  // 0067955F push 0x7FFCB4
    c.ecx = c.esp + 0x14u;  // 00679564 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067956D);  // 00679568 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0067956D mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x888u);  // 00679573 mov eax, [edx+0x888]
    Push(c, 0x0u);  // 00679579 push 0x00
    Push(c, 0x0u);  // 0067957B push 0x00
    Push(c, 0x0u);  // 0067957D push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0067957F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00679583 push ecx
    Push(c, c.eax);  // 00679584 push eax
    W32(c.esp + 0x5Cu, 0x3u);  // 00679585 mov dword ptr [esp+0x5C], 0x03
    CallAt(c, R32(0x9221DCu), 0x00679593);  // 0067958D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00679593 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00679596 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 0067959A mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x006795A3);  // 0067959E call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 006795A3 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006795AA jz 0x006795B1
        c.eax = c.eax + 0x4u;  // 006795AC add eax, 0x04
        goto loc_006795B3;  // 006795AF jmp 0x006795B3
    }
    c.eax = 0u;  // 006795B1 xor eax, eax
loc_006795B3:
    c.edi = R32(c.eax);  // 006795B3 mov edi, [eax]
    Push(c, 0xCu);  // 006795B5 push 0x0C
    CallAt(c, R32(0x922928u), 0x006795BD);  // 006795B7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006795BD add esp, 0x04
    if (c.eax != 0) {  // 006795C2 jz 0x006795D6
        W32(c.eax, 0x7F5BA0u);  // 006795C4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x673B70u);  // 006795CA mov dword ptr [eax+0x04], 0x673B70
        W32(c.eax + 0x8u, c.edi);  // 006795D1 mov [eax+0x08], edi
        goto loc_006795D8;  // 006795D4 jmp 0x006795D8
    }
    c.eax = 0u;  // 006795D6 xor eax, eax
loc_006795D8:
    Push(c, 0x0u);  // 006795D8 push 0x00
    Push(c, c.eax);  // 006795DA push eax
    Push(c, c.edi);  // 006795DB push edi
    Push(c, 0x0u);  // 006795DC push 0x00
    Push(c, 0x0u);  // 006795DE push 0x00
    Push(c, 0x0u);  // 006795E0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006795E8);  // 006795E2 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 006795E8 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 006795ED add esp, 0x18
    if (c.eax != 0) {  // 006795F2 jz 0x006795F9
        c.eax = c.eax + 0x4u;  // 006795F4 add eax, 0x04
        goto loc_006795FB;  // 006795F7 jmp 0x006795FB
    }
    c.eax = 0u;  // 006795F9 xor eax, eax
loc_006795FB:
    c.edi = R32(c.eax);  // 006795FB mov edi, [eax]
    Push(c, 0xCu);  // 006795FD push 0x0C
    CallAt(c, R32(0x922928u), 0x00679605);  // 006795FF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00679605 add esp, 0x04
    if (c.eax != 0) {  // 0067960A jz 0x0067961E
        W32(c.eax, 0x7F5BA0u);  // 0067960C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x673610u);  // 00679612 mov dword ptr [eax+0x04], 0x673610
        W32(c.eax + 0x8u, c.edi);  // 00679619 mov [eax+0x08], edi
        goto loc_00679620;  // 0067961C jmp 0x00679620
    }
    c.eax = 0u;  // 0067961E xor eax, eax
loc_00679620:
    Push(c, 0x0u);  // 00679620 push 0x00
    Push(c, c.eax);  // 00679622 push eax
    Push(c, c.edi);  // 00679623 push edi
    Push(c, 0x0u);  // 00679624 push 0x00
    Push(c, 0x0u);  // 00679626 push 0x00
    Push(c, 0x0u);  // 00679628 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00679630);  // 0067962A call [0x0092216C]
    Push(c, c.ebx);  // 00679630 push ebx
    CallAt(c, R32(0x922540u), 0x00679637);  // 00679631 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00679637 add esp, 0x18
    c.eax = c.esp;  // 0067963A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0067963C mov [esp+0x14], esp
    W32(c.eax, 0x5u);  // 00679640 mov dword ptr [eax], 0x05
    CallAt(c, 0x00667EC0, 0x0067964B);  // 00679646 call 0x00667EC0
    c.xmm[0] = X86Xmm{};  // 0067964B xorps xmm0, xmm0
    c.edx = R32(0x921F4Cu);  // 0067964E mov edx, [0x00921F4C]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00679654 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0067965A movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00679660 movss [esp+0x34], xmm0
    c.eax = R32(c.edx + 0x888u);  // 00679666 mov eax, [edx+0x888]
    Push(c, c.eax);  // 0067966C push eax
    CallAt(c, R32(0x922B90u), 0x00679673);  // 0067966D call [0x00922B90]
    c.ecx = R32(0x921F4Cu);  // 00679673 mov ecx, [0x00921F4C]
    c.eax = c.eax + 0x3E8u;  // 00679679 add eax, 0x3E8
    W32(c.esp + 0x18u, c.eax);  // 0067967E mov [esp+0x18], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00679682 fild [esp+0x18]
    c.eax = R32(c.ecx + 0x888u);  // 00679686 mov eax, [ecx+0x888]
    c.edx = c.esp + 0x30u;  // 0067968C lea edx, [esp+0x30]
    Push(c, c.edx);  // 00679690 push edx
    FstpF(c, c.esp + 0x1Cu);  // 00679691 fstp [esp+0x1C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00679695 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00679699 push ecx
    Push(c, c.eax);  // 0067969A push eax
    CallAt(c, R32(0x922558u), 0x006796A1);  // 0067969B call [0x00922558]
    c.esp = c.esp + 0x14u;  // 006796A1 add esp, 0x14
    Push(c, 0x7FDE28u);  // 006796A4 push 0x7FDE28
    c.ecx = c.esp + 0x14u;  // 006796A9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006796B2);  // 006796AD call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 006796B2 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x914u);  // 006796B7 mov ecx, [eax+0x914]
    c.eax = R32(c.eax + 0x888u);  // 006796BD mov eax, [eax+0x888]
    Push(c, c.ecx);  // 006796C3 push ecx
    c.edx = c.esp + 0x14u;  // 006796C4 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006796C8 push edx
    Push(c, c.eax);  // 006796C9 push eax
    W32(c.esp + 0x54u, 0x4u);  // 006796CA mov dword ptr [esp+0x54], 0x04
    CallAt(c, R32(0x922548u), 0x006796D8);  // 006796D2 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006796D8 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 006796DB lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 006796DF mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x006796E8);  // 006796E3 call 0x0011D640
    Push(c, 0x814A9Cu);  // 006796E8 push 0x814A9C
    c.ecx = c.esp + 0x14u;  // 006796ED lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006796F6);  // 006796F1 call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 006796F6 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x888u);  // 006796FB mov eax, [eax+0x888]
    Push(c, 0x0u);  // 00679701 push 0x00
    Push(c, 0x0u);  // 00679703 push 0x00
    Push(c, 0x0u);  // 00679705 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00679707 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0067970B push ecx
    Push(c, c.eax);  // 0067970C push eax
    W32(c.esp + 0x5Cu, 0x5u);  // 0067970D mov dword ptr [esp+0x5C], 0x05
    CallAt(c, R32(0x9221DCu), 0x0067971B);  // 00679715 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0067971B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0067971E lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 00679722 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0067972B);  // 00679726 call 0x0011D640
    Push(c, 0x814A8Cu);  // 0067972B push 0x814A8C
    c.ecx = c.esp + 0x14u;  // 00679730 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00679739);  // 00679734 call 0x0011EB50
    Push(c, 0x0u);  // 00679739 push 0x00
    Push(c, 0x0u);  // 0067973B push 0x00
    Push(c, 0x0u);  // 0067973D push 0x00
    c.edx = c.esp + 0x1Cu;  // 0067973F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00679743 push edx
    W32(c.esp + 0x58u, 0x6u);  // 00679744 mov dword ptr [esp+0x58], 0x06
    Push(c, c.ebp);  // 0067974C push ebp
    CallAt(c, R32(0x9221DCu), 0x00679753);  // 0067974D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00679753 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00679756 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 0067975A mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x00679763);  // 0067975E call 0x0011D640
    Push(c, 0x814A80u);  // 00679763 push 0x814A80
    c.ecx = c.esp + 0x14u;  // 00679768 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00679771);  // 0067976C call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 00679771 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x888u);  // 00679776 mov eax, [eax+0x888]
    Push(c, 0x0u);  // 0067977C push 0x00
    Push(c, 0x0u);  // 0067977E push 0x00
    Push(c, 0x0u);  // 00679780 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00679782 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00679786 push ecx
    Push(c, c.eax);  // 00679787 push eax
    W32(c.esp + 0x5Cu, 0x7u);  // 00679788 mov dword ptr [esp+0x5C], 0x07
    CallAt(c, R32(0x9221DCu), 0x00679796);  // 00679790 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00679796 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00679799 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 0067979D mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x006797A6);  // 006797A1 call 0x0011D640
    Push(c, 0x7F4E40u);  // 006797A6 push 0x7F4E40
    c.ecx = c.esp + 0x14u;  // 006797AB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006797B4);  // 006797AF call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 006797B4 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x888u);  // 006797BA mov eax, [edx+0x888]
    Push(c, 0x0u);  // 006797C0 push 0x00
    Push(c, 0x0u);  // 006797C2 push 0x00
    Push(c, 0x0u);  // 006797C4 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006797C6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006797CA push ecx
    Push(c, c.eax);  // 006797CB push eax
    W32(c.esp + 0x5Cu, 0x8u);  // 006797CC mov dword ptr [esp+0x5C], 0x08
    CallAt(c, R32(0x9221DCu), 0x006797DA);  // 006797D4 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006797DA add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006797DD lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 006797E1 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x006797EA);  // 006797E5 call 0x0011D640
    c.edx = R32(0x921F60u);  // 006797EA mov edx, [0x00921F60]
    Push(c, c.edx);  // 006797F0 push edx
    c.eax = c.esp + 0x38u;  // 006797F1 lea eax, [esp+0x38]
    Push(c, c.eax);  // 006797F5 push eax
    CallAt(c, R32(0x922B20u), 0x006797FC);  // 006797F6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006797FC mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 006797FE mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 00679802 mov edx, [eax+0x04]
    Push(c, 0x437A0000u);  // 00679805 push 0x437A0000
    c.ecx = c.esp + 0x34u;  // 0067980A lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0067980E push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 0067980F mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 00679813 mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 00679816 push 0x40000000
    Push(c, 0x3F000000u);  // 0067981B push 0x3F000000
    W32(c.esp + 0x48u, c.eax);  // 00679820 mov [esp+0x48], eax
    CallAt(c, R32(0x922444u), 0x0067982A);  // 00679824 call [0x00922444]
    c.eax = R32(0x921F4Cu);  // 0067982A mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0067982F add esp, 0x18
    if (c.eax != 0) {  // 00679834 jz 0x0067983B
        c.eax = c.eax + 0x4u;  // 00679836 add eax, 0x04
        goto loc_0067983D;  // 00679839 jmp 0x0067983D
    }
    c.eax = 0u;  // 0067983B xor eax, eax
loc_0067983D:
    c.edx = R32(c.eax);  // 0067983D mov edx, [eax]
    Push(c, c.ecx);  // 0067983F push ecx
    c.ecx = c.esp;  // 00679840 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00679842 mov [esp+0x14], esp
    W32(c.ecx, c.edx);  // 00679846 mov [ecx], edx
    CallAt(c, 0x00674990, 0x0067984D);  // 00679848 call 0x00674990
    c.eax = R32(c.esp + 0x18u);  // 0067984D mov eax, [esp+0x18]
    Push(c, c.eax);  // 00679851 push eax
    CallAt(c, R32(0x922540u), 0x00679858);  // 00679852 call [0x00922540]
    Push(c, 0x40000000u);  // 00679858 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00679862);  // 0067985D call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 00679862 mov eax, [0x00921F4C]
    c.esp = c.esp + 0xCu;  // 00679867 add esp, 0x0C
    if (c.eax != 0) {  // 0067986C jz 0x00679873
        c.esi = c.eax + 0x4u;  // 0067986E lea esi, [eax+0x04]
        goto loc_00679875;  // 00679871 jmp 0x00679875
    }
    c.esi = 0u;  // 00679873 xor esi, esi
loc_00679875:
    c.ecx = c.esp + 0x18u;  // 00679875 lea ecx, [esp+0x18]
    Push(c, 0x813728u);  // 00679879 push 0x813728
    Push(c, c.ecx);  // 0067987E push ecx
    CallAt(c, 0x0011D890, 0x00679884);  // 0067987F call 0x0011D890
    c.edx = R32(c.eax);  // 00679884 mov edx, [eax]
    c.eax = R32(c.esi);  // 00679886 mov eax, [esi]
    Push(c, c.edx);  // 00679888 push edx
    Push(c, c.eax);  // 00679889 push eax
    CallAt(c, R32(0x9221A4u), 0x00679890);  // 0067988A call [0x009221A4]
    c.ecx = R32(c.esp + 0x50u);  // 00679890 mov ecx, [esp+0x50]
    c.esp = c.esp + 0x10u;  // 00679894 add esp, 0x10
    c.edi = Pop(c);  // 00679897 pop edi
    c.esi = Pop(c);  // 00679898 pop esi
    c.ebp = Pop(c);  // 00679899 pop ebp
    W32(c.fs_base, c.ecx);  // 0067989A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006798A1 pop ebx
    c.esp = c.esp + 0x3Cu;  // 006798A2 add esp, 0x3C
    return Ret(c);  // 006798A5 ret
}

// BroLvl_troina_FlakDeath_RunOnLoop_679A00 (00679A00): the texts flak88_d1, vehicle_explode; calls ScrField_5E241A2A_IsDefined_TROINA, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Mission_Call128430_Undef, ScriptString_FromText, ScriptString_Release; the script interface's 0x922210, 0x922E0C, 0x922B94, 0x92250C, 0x922B20, 0x922280, 0x922B90, 0x922558, 0x922548, 0x9221DC, 0x922444; a loop; an SEH frame
void BroLvl_troina_FlakDeath_RunOnLoop_679A00(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00679A00 push 0xFFFFFFFF
    Push(c, 0x35A2E8u);  // 00679A02 push 0x35A2E8
    c.eax = R32(c.fs_base);  // 00679A07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00679A0D push eax
    W32(c.fs_base, c.esp);  // 00679A0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x74u;  // 00679A15 sub esp, 0x74
    Push(c, c.ebx);  // 00679A18 push ebx
    Push(c, c.ebp);  // 00679A19 push ebp
    c.ebp = R32(c.esp + 0x8Cu);  // 00679A1A mov ebp, [esp+0x8C]
    Push(c, c.esi);  // 00679A21 push esi
    Push(c, c.edi);  // 00679A22 push edi
    Push(c, c.ecx);  // 00679A23 push ecx
    c.eax = c.esp;  // 00679A24 mov eax, esp
    c.esi = c.esp + 0x17u;  // 00679A26 lea esi, [esp+0x17]
    W32(c.esp + 0x18u, c.esp);  // 00679A2A mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 00679A2E mov [eax], ebp
    CallAt(c, 0x00675A80, 0x00679A35);  // 00679A30 call 0x00675A80
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00679A35 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00679A37 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_00679D36;  // 00679A3C jz 0x00679D36
    LoadSS(c, 0, R32(0x922EB8u));  // 00679A42 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00679A4A movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00679A50 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00679A56 movss [esp+0x20], xmm0
    c.ebx = 0u;  // 00679A5C xor ebx, ebx
    c.esi = 0x1u;  // 00679A5E mov esi, 0x01
loc_00679A63:
    Push(c, c.ebp);  // 00679A63 push ebp
    CallAt(c, 0x0011DB20, 0x00679A69);  // 00679A64 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00679A69 add esp, 0x04
    if (c.eax == 0) {  // 00679A6E jnz 0x00679A75
        c.eax = 0x922E94u;  // 00679A70 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 00679A75 push 0x5E241A2A
    c.ecx = c.eax;  // 00679A7A mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00679A81);  // 00679A7C call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 00679A81 mov eax, [eax+0x08]
    c.edx = 0u;  // 00679A84 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 00679A86 lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 00679A8B setl dl
    c.eax = c.edx;  // 00679A8E mov eax, edx
    if (c.eax == 0) goto loc_00679D36;  // 00679A92 jz 0x00679D36
    Push(c, c.ebp);  // 00679A98 push ebp
    CallAt(c, 0x0011DB20, 0x00679A9E);  // 00679A99 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00679A9E add esp, 0x04
    if (c.eax == 0) {  // 00679AA3 jnz 0x00679AAA
        c.eax = 0x922E94u;  // 00679AA5 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 00679AAA push 0x5E241A2A
    c.ecx = c.eax;  // 00679AAF mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00679AB6);  // 00679AB1 call 0x0045CD50
    c.edi = c.eax;  // 00679AB6 mov edi, eax
    c.ecx = R32(c.edi + 0x8u);  // 00679AB8 mov ecx, [edi+0x08]
    c.eax = c.esi - 0x1u;  // 00679ABB lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00679AC0 jb 0x00679ACE
        c.eax = c.esi + 0x3u;  // 00679AC2 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00679AC5 push eax
        Push(c, c.esi);  // 00679AC6 push esi
        c.ecx = c.edi;  // 00679AC7 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00679ACE);  // 00679AC9 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00679ACE mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 00679AD0 add eax, ebx
    c.eax = R32(c.eax);  // 00679AD2 mov eax, [eax]
    Push(c, c.eax);  // 00679AD4 push eax
    CallAt(c, R32(0x922210u), 0x00679ADB);  // 00679AD5 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00679ADB add esp, 0x04
    if (c.eax != 0) {  // 00679AE0 jz 0x00679B2B
        Push(c, c.ebp);  // 00679AE2 push ebp
        CallAt(c, 0x0011DB20, 0x00679AE8);  // 00679AE3 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00679AE8 add esp, 0x04
        if (c.eax == 0) {  // 00679AED jnz 0x00679AF4
            c.eax = 0x922E94u;  // 00679AEF mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 00679AF4 push 0x5E241A2A
        c.ecx = c.eax;  // 00679AF9 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x00679B00);  // 00679AFB call 0x0045CD50
        c.edi = c.eax;  // 00679B00 mov edi, eax
        c.ecx = R32(c.edi + 0x8u);  // 00679B02 mov ecx, [edi+0x08]
        c.eax = c.esi - 0x1u;  // 00679B05 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 00679B0A jb 0x00679B18
            c.ecx = c.esi + 0x3u;  // 00679B0C lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 00679B0F push ecx
            Push(c, c.esi);  // 00679B10 push esi
            c.ecx = c.edi;  // 00679B11 mov ecx, edi
            CallAt(c, 0x00015A90, 0x00679B18);  // 00679B13 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 00679B18 mov eax, [edi]
        c.edx = R32(c.eax + c.ebx * 1);  // 00679B1A mov edx, [eax+ebx*1]
        c.eax = c.eax + c.ebx;  // 00679B1D add eax, ebx
        Push(c, 0x0u);  // 00679B1F push 0x00
        Push(c, c.edx);  // 00679B21 push edx
        CallAt(c, R32(0x922E0Cu), 0x00679B28);  // 00679B22 call [0x00922E0C]
        c.esp = c.esp + 0x8u;  // 00679B28 add esp, 0x08
    }
    Push(c, c.ebp);  // 00679B2B push ebp
    CallAt(c, 0x0011DB20, 0x00679B31);  // 00679B2C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00679B31 add esp, 0x04
    if (c.eax == 0) {  // 00679B36 jnz 0x00679B3D
        c.eax = 0x922E94u;  // 00679B38 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 00679B3D push 0x5E241A2A
    c.ecx = c.eax;  // 00679B42 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00679B49);  // 00679B44 call 0x0045CD50
    c.edi = c.eax;  // 00679B49 mov edi, eax
    c.ecx = R32(c.edi + 0x8u);  // 00679B4B mov ecx, [edi+0x08]
    c.eax = c.esi - 0x1u;  // 00679B4E lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00679B53 jb 0x00679B61
        c.eax = c.esi + 0x3u;  // 00679B55 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00679B58 push eax
        Push(c, c.esi);  // 00679B59 push esi
        c.ecx = c.edi;  // 00679B5A mov ecx, edi
        CallAt(c, 0x00015A90, 0x00679B61);  // 00679B5C call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00679B61 mov eax, [edi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00679B63 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00679B66 add eax, ebx
    Push(c, 0x19u);  // 00679B68 push 0x19
    Push(c, c.ecx);  // 00679B6A push ecx
    CallAt(c, R32(0x922B94u), 0x00679B71);  // 00679B6B call [0x00922B94]
    Push(c, c.ebp);  // 00679B71 push ebp
    CallAt(c, 0x0011DB20, 0x00679B77);  // 00679B72 call 0x0011DB20
    c.esp = c.esp + 0xCu;  // 00679B77 add esp, 0x0C
    if (c.eax == 0) {  // 00679B7C jnz 0x00679B83
        c.eax = 0x922E94u;  // 00679B7E mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 00679B83 push 0x5E241A2A
    c.ecx = c.eax;  // 00679B88 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00679B8F);  // 00679B8A call 0x0045CD50
    c.edi = c.eax;  // 00679B8F mov edi, eax
    c.ecx = R32(c.edi + 0x8u);  // 00679B91 mov ecx, [edi+0x08]
    c.eax = c.esi - 0x1u;  // 00679B94 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00679B99 jb 0x00679BA7
        c.edx = c.esi + 0x3u;  // 00679B9B lea edx, [esi+0x03]
        Push(c, c.edx);  // 00679B9E push edx
        Push(c, c.esi);  // 00679B9F push esi
        c.ecx = c.edi;  // 00679BA0 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00679BA7);  // 00679BA2 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00679BA7 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 00679BA9 add eax, ebx
    c.eax = R32(c.eax);  // 00679BAB mov eax, [eax]
    Push(c, c.eax);  // 00679BAD push eax
    CallAt(c, R32(0x92250Cu), 0x00679BB4);  // 00679BAE call [0x0092250C]
    c.eax = c.esp + 0x64u;  // 00679BB4 lea eax, [esp+0x64]
    Push(c, c.ebp);  // 00679BB8 push ebp
    Push(c, c.eax);  // 00679BB9 push eax
    CallAt(c, R32(0x922B20u), 0x00679BC0);  // 00679BBA call [0x00922B20]
    c.ecx = R32(c.eax);  // 00679BC0 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00679BC2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00679BC5 mov eax, [eax+0x08]
    Push(c, c.ebp);  // 00679BC8 push ebp
    W32(c.esp + 0x40u, c.ecx);  // 00679BC9 mov [esp+0x40], ecx
    W32(c.esp + 0x44u, c.edx);  // 00679BCD mov [esp+0x44], edx
    W32(c.esp + 0x48u, c.eax);  // 00679BD1 mov [esp+0x48], eax
    CallAt(c, 0x0011DB20, 0x00679BDA);  // 00679BD5 call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 00679BDA add esp, 0x10
    if (c.eax == 0) {  // 00679BDF jnz 0x00679BE6
        c.eax = 0x922E94u;  // 00679BE1 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 00679BE6 push 0x5E241A2A
    c.ecx = c.eax;  // 00679BEB mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00679BF2);  // 00679BED call 0x0045CD50
    c.edi = c.eax;  // 00679BF2 mov edi, eax
    c.ecx = R32(c.edi + 0x8u);  // 00679BF4 mov ecx, [edi+0x08]
    c.eax = c.esi - 0x1u;  // 00679BF7 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00679BFC jb 0x00679C0A
        c.ecx = c.esi + 0x3u;  // 00679BFE lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00679C01 push ecx
        Push(c, c.esi);  // 00679C02 push esi
        c.ecx = c.edi;  // 00679C03 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00679C0A);  // 00679C05 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00679C0A mov eax, [edi]
    c.edx = R32(c.eax + c.ebx * 1);  // 00679C0C mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00679C0F add eax, ebx
    Push(c, c.edx);  // 00679C11 push edx
    c.eax = c.esp + 0x70u;  // 00679C12 lea eax, [esp+0x70]
    Push(c, c.eax);  // 00679C16 push eax
    CallAt(c, R32(0x922B20u), 0x00679C1D);  // 00679C17 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00679C1D mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00679C1F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00679C22 mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 00679C25 mov [esp+0x2C], ecx
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 00679C29 movss xmm2, dword ptr [esp+0x2C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x38u);  // 00679C2F subss xmm2, [esp+0x38]
    W32(c.esp + 0x30u, c.edx);  // 00679C35 mov [esp+0x30], edx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00679C39 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x3Cu);  // 00679C3F subss xmm1, [esp+0x3C]
    W32(c.esp + 0x34u, c.eax);  // 00679C45 mov [esp+0x34], eax
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00679C49 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 00679C4F subss xmm0, [esp+0x40]
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 00679C55 movss [esp+0x44], xmm2
    c.ecx = R32(c.esp + 0x44u);  // 00679C5B mov ecx, [esp+0x44]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00679C5F movss [esp+0x4C], xmm0
    c.eax = R32(c.esp + 0x4Cu);  // 00679C65 mov eax, [esp+0x4C]
    c.xmm[0] = X86Xmm{};  // 00679C69 xorps xmm0, xmm0
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 00679C6C movss [esp+0x48], xmm1
    c.edx = R32(c.esp + 0x48u);  // 00679C72 mov edx, [esp+0x48]
    W32(c.esp + 0x20u, c.ecx);  // 00679C76 mov [esp+0x20], ecx
    c.ecx = c.esp + 0x20u;  // 00679C7A lea ecx, [esp+0x20]
    W32(c.esp + 0x24u, c.edx);  // 00679C7E mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.eax);  // 00679C82 mov [esp+0x28], eax
    Push(c, c.ecx);  // 00679C86 push ecx
    c.edx = c.esp + 0x54u;  // 00679C87 lea edx, [esp+0x54]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00679C8B movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00679C91 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 00679C99 push edx
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00679C9A movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00679CA0 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00679CA6 movss [esp+0x60], xmm0
    CallAt(c, R32(0x922280u), 0x00679CB2);  // 00679CAC call [0x00922280]
    LoadSS(c, 0, R32(0x7F6180u));  // 00679CB2 movss xmm0, dword ptr [0x007F6180]
    c.esp = c.esp + 0xCu;  // 00679CBA add esp, 0x0C
    c.eax = c.esp;  // 00679CBD mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00679CBF movss [eax], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 00679CC3 mov ecx, [esp+0x1C]
    c.edx = R32(c.esp + 0x20u);  // 00679CC7 mov edx, [esp+0x20]
    W32(c.esp + 0x18u, c.esp);  // 00679CCB mov [esp+0x18], esp
    c.esp = c.esp - 0xCu;  // 00679CCF sub esp, 0x0C
    c.eax = c.esp;  // 00679CD2 mov eax, esp
    W32(c.eax, c.ecx);  // 00679CD4 mov [eax], ecx
    c.ecx = R32(c.esp + 0x30u);  // 00679CD6 mov ecx, [esp+0x30]
    W32(c.eax + 0x4u, c.edx);  // 00679CDA mov [eax+0x04], edx
    Push(c, c.ebp);  // 00679CDD push ebp
    W32(c.eax + 0x8u, c.ecx);  // 00679CDE mov [eax+0x08], ecx
    CallAt(c, 0x0011DB20, 0x00679CE6);  // 00679CE1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00679CE6 add esp, 0x04
    if (c.eax == 0) {  // 00679CEB jnz 0x00679CF2
        c.eax = 0x922E94u;  // 00679CED mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 00679CF2 push 0x5E241A2A
    c.ecx = c.eax;  // 00679CF7 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00679CFE);  // 00679CF9 call 0x0045CD50
    c.edi = c.eax;  // 00679CFE mov edi, eax
    c.ecx = R32(c.edi + 0x8u);  // 00679D00 mov ecx, [edi+0x08]
    c.eax = c.esi - 0x1u;  // 00679D03 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00679D08 jb 0x00679D16
        c.edx = c.esi + 0x3u;  // 00679D0A lea edx, [esi+0x03]
        Push(c, c.edx);  // 00679D0D push edx
        Push(c, c.esi);  // 00679D0E push esi
        c.ecx = c.edi;  // 00679D0F mov ecx, edi
        CallAt(c, 0x00015A90, 0x00679D16);  // 00679D11 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00679D16 mov eax, [edi]
    Push(c, c.ecx);  // 00679D18 push ecx
    c.eax = c.eax + c.ebx;  // 00679D19 add eax, ebx
    c.eax = R32(c.eax);  // 00679D1B mov eax, [eax]
    c.ecx = c.esp;  // 00679D1D mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00679D1F mov [esp+0x28], esp
    W32(c.ecx, c.eax);  // 00679D23 mov [ecx], eax
    CallAt(c, 0x00132B40, 0x00679D2A);  // 00679D25 call 0x00132B40
    c.esp = c.esp + 0x14u;  // 00679D2A add esp, 0x14
    c.esi = c.esi + 1u;  // 00679D2D inc esi
    c.ebx = c.ebx + 0x4u;  // 00679D2E add ebx, 0x04
    goto loc_00679A63;  // 00679D31 jmp 0x00679A63
loc_00679D36:
    c.ecx = c.esp + 0x6Cu;  // 00679D36 lea ecx, [esp+0x6C]
    Push(c, c.ebp);  // 00679D3A push ebp
    Push(c, c.ecx);  // 00679D3B push ecx
    CallAt(c, R32(0x922B20u), 0x00679D42);  // 00679D3C call [0x00922B20]
    c.edx = R32(c.eax);  // 00679D42 mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 00679D44 mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 00679D48 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 00679D4B mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 00679D4F mov edx, [eax+0x08]
    Push(c, c.ebp);  // 00679D52 push ebp
    W32(c.esp + 0x5Cu, c.edx);  // 00679D53 mov [esp+0x5C], edx
    CallAt(c, R32(0x922B90u), 0x00679D5D);  // 00679D57 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 00679D5D add eax, 0x32
    W32(c.esp + 0x20u, c.eax);  // 00679D60 mov [esp+0x20], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00679D64 fild [esp+0x20]
    c.eax = c.esp + 0x54u;  // 00679D68 lea eax, [esp+0x54]
    Push(c, c.eax);  // 00679D6C push eax
    FstpF(c, c.esp + 0x24u);  // 00679D6D fstp [esp+0x24]
    c.ecx = R32(c.esp + 0x24u);  // 00679D71 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 00679D75 push ecx
    Push(c, c.ebp);  // 00679D76 push ebp
    CallAt(c, R32(0x922558u), 0x00679D7D);  // 00679D77 call [0x00922558]
    c.esp = c.esp + 0x18u;  // 00679D7D add esp, 0x18
    Push(c, 0x7FDE28u);  // 00679D80 push 0x7FDE28
    c.ecx = c.esp + 0x18u;  // 00679D85 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00679D8E);  // 00679D89 call 0x0011EB50
    Push(c, 0x0u);  // 00679D8E push 0x00
    c.edx = c.esp + 0x18u;  // 00679D90 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00679D94 push edx
    Push(c, c.ebp);  // 00679D95 push ebp
    W32(c.esp + 0x98u, 0x0u);  // 00679D96 mov dword ptr [esp+0x98], 0x00
    CallAt(c, R32(0x922548u), 0x00679DA7);  // 00679DA1 call [0x00922548]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00679DA7 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 00679DAA add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00679DAD lea ecx, [esp+0x14]
    W32(c.esp + 0x8Cu, c.esi);  // 00679DB1 mov [esp+0x8C], esi
    CallAt(c, 0x0011D640, 0x00679DBD);  // 00679DB8 call 0x0011D640
    Push(c, 0x7F4E40u);  // 00679DBD push 0x7F4E40
    c.ecx = c.esp + 0x18u;  // 00679DC2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00679DCB);  // 00679DC6 call 0x0011EB50
    Push(c, 0x0u);  // 00679DCB push 0x00
    Push(c, 0x0u);  // 00679DCD push 0x00
    Push(c, 0x0u);  // 00679DCF push 0x00
    c.eax = c.esp + 0x20u;  // 00679DD1 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00679DD5 push eax
    Push(c, c.ebp);  // 00679DD6 push ebp
    W32(c.esp + 0xA0u, 0x1u);  // 00679DD7 mov dword ptr [esp+0xA0], 0x01
    CallAt(c, R32(0x9221DCu), 0x00679DE8);  // 00679DE2 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00679DE8 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00679DEB lea ecx, [esp+0x14]
    W32(c.esp + 0x8Cu, c.esi);  // 00679DEF mov [esp+0x8C], esi
    CallAt(c, 0x0011D640, 0x00679DFB);  // 00679DF6 call 0x0011D640
    c.ecx = c.esp + 0x78u;  // 00679DFB lea ecx, [esp+0x78]
    Push(c, c.ebp);  // 00679DFF push ebp
    Push(c, c.ecx);  // 00679E00 push ecx
    CallAt(c, R32(0x922B20u), 0x00679E07);  // 00679E01 call [0x00922B20]
    c.edx = R32(c.eax);  // 00679E07 mov edx, [eax]
    W32(c.esp + 0x5Cu, c.edx);  // 00679E09 mov [esp+0x5C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00679E0D mov ecx, [eax+0x04]
    W32(c.esp + 0x60u, c.ecx);  // 00679E10 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x8u);  // 00679E14 mov edx, [eax+0x08]
    Push(c, 0x44834000u);  // 00679E17 push 0x44834000
    c.eax = c.esp + 0x60u;  // 00679E1C lea eax, [esp+0x60]
    Push(c, c.eax);  // 00679E20 push eax
    Push(c, 0x40400000u);  // 00679E21 push 0x40400000
    Push(c, 0x3E800000u);  // 00679E26 push 0x3E800000
    W32(c.esp + 0x74u, c.edx);  // 00679E2B mov [esp+0x74], edx
    CallAt(c, R32(0x922444u), 0x00679E35);  // 00679E2F call [0x00922444]
    c.ecx = R32(c.esp + 0x9Cu);  // 00679E35 mov ecx, [esp+0x9C]
    c.esp = c.esp + 0x18u;  // 00679E3C add esp, 0x18
    c.edi = Pop(c);  // 00679E3F pop edi
    c.esi = Pop(c);  // 00679E40 pop esi
    c.ebp = Pop(c);  // 00679E41 pop ebp
    W32(c.fs_base, c.ecx);  // 00679E42 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00679E49 pop ebx
    c.esp = c.esp + 0x80u;  // 00679E4A add esp, 0x80
    return Ret(c);  // 00679E50 ret
}

// BroLvl_troina_Event6ChurchInterior_WaitTill_67FDB0 (0067FDB0): a piece of BroLvl_troina_Event6ChurchInterior (+0x850); the texts ev5_chain_2, ev5_hawkins_2, GEN_ENE_YURI_01, event5_ambush1_completed, event5_ambush1_axis, ev5_chain_3, ev5_hawkins_3, ev5_chain_4, ev5_hawkins_4, event5_ambush2_completed, event5_ambush2_axis, jl105, day_707, CheckPoint_5; calls Scr_WaitTill, ScriptString_FromText, Scr_StartThread_ent_str_f_f_TUNISIA_4E95F0, ScriptString_Release, Scr_Wait, BroLvl_troina_WaitLoop_67A560, BroLvl_troina_PlaySoundWithNotify_SQD_HAW_MVT_08_MoveMove, BroLvl_troina_Event5ExitHall; the script interface's 0x92220C, 0x9221A4, 0x922320; an SEH frame
void BroLvl_troina_Event6ChurchInterior_WaitTill_67FDB0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0067FDB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0067FDB6 push 0xFFFFFFFF
    Push(c, 0x35AADDu);  // 0067FDB8 push 0x35AADD
    Push(c, c.eax);  // 0067FDBD push eax
    c.eax = R32(0x921F4Cu);  // 0067FDBE mov eax, [0x00921F4C]
    W32(c.fs_base, c.esp);  // 0067FDC3 mov fs:[0x00000000], esp
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8B2u)));  // 0067FDCA mov cl, byte ptr [eax+0x8B2]
    c.esp = c.esp - 0x14u;  // 0067FDD0 sub esp, 0x14
    ua = (c.ecx & 0xFF);
    Push(c, c.ebx);  // 0067FDD5 push ebx
    Push(c, c.ebp);  // 0067FDD6 push ebp
    Push(c, c.esi);  // 0067FDD7 push esi
    Push(c, c.edi);  // 0067FDD8 push edi
    if (ua == 0) {  // 0067FDD9 jnz 0x0067FDFA
        c.eax = R32(c.eax + 0x4u);  // 0067FDDB mov eax, [eax+0x04]
        c.ecx = 0xCF2DF61Cu;  // 0067FDDE mov ecx, 0xCF2DF61C
        Push(c, c.ecx);  // 0067FDE3 push ecx
        Push(c, c.ecx);  // 0067FDE4 push ecx
        c.ecx = c.esp;  // 0067FDE5 mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 0067FDE7 mov [esp+0x24], esp
        W32(c.ecx, c.eax);  // 0067FDEB mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0067FDF2);  // 0067FDED call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 0067FDF2 mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 0067FDF7 add esp, 0x08
    }
    if (c.eax != 0) {  // 0067FDFC jz 0x0067FE03
        c.edi = c.eax + 0x4u;  // 0067FDFE lea edi, [eax+0x04]
        goto loc_0067FE05;  // 0067FE01 jmp 0x0067FE05
    }
    c.edi = 0u;  // 0067FE03 xor edi, edi
loc_0067FE05:
    Push(c, 0x815338u);  // 0067FE05 push 0x815338
    c.ecx = c.esp + 0x20u;  // 0067FE0A lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0067FE13);  // 0067FE0E call 0x0011EB50
    c.esi = c.eax;  // 0067FE13 mov esi, eax
    Push(c, 0x815328u);  // 0067FE15 push 0x815328
    c.ecx = c.esp + 0x1Cu;  // 0067FE1A lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, 0x0u);  // 0067FE1E mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011EB50, 0x0067FE2B);  // 0067FE26 call 0x0011EB50
    c.edx = R32(c.edi);  // 0067FE2B mov edx, [edi]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0067FE2D movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp + 0x10u;  // 0067FE35 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0067FE39 push ecx
    Push(c, c.esi);  // 0067FE3A push esi
    Push(c, c.eax);  // 0067FE3B push eax
    Push(c, c.ecx);  // 0067FE3C push ecx
    c.eax = c.esp;  // 0067FE3D mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0067FE3F mov [esp+0x30], esp
    Push(c, 0x6676E0u);  // 0067FE43 push 0x6676E0
    Push(c, 0x0u);  // 0067FE48 push 0x00
    Push(c, 0x0u);  // 0067FE4A push 0x00
    Push(c, 0x0u);  // 0067FE4C push 0x00
    Push(c, 0x0u);  // 0067FE4E push 0x00
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 0067FE50 mov byte ptr [esp+0x50], 0x01
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0067FE55 movss [esp+0x34], xmm0
    W32(c.eax, c.edx);  // 0067FE5B mov [eax], edx
    CallAt(c, 0x004E95F0, 0x0067FE62);  // 0067FE5D call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 0067FE62 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 0067FE65 lea ecx, [esp+0x18]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 0067FE69 mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x0067FE73);  // 0067FE6E call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0067FE73 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x1Cu;  // 0067FE76 lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.ebp);  // 0067FE7A mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0067FE83);  // 0067FE7E call 0x0011D640
    Push(c, 0x40C00000u);  // 0067FE83 push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x0067FE8D);  // 0067FE88 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0067FE8D add esp, 0x04
    Push(c, 0x815318u);  // 0067FE90 push 0x815318
    c.ecx = c.esp + 0x14u;  // 0067FE95 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067FE9E);  // 0067FE99 call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 0067FE9E mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x900u);  // 0067FEA3 mov eax, [eax+0x900]
    Push(c, 0x0u);  // 0067FEA9 push 0x00
    Push(c, 0x3A873F32u);  // 0067FEAB push 0x3A873F32
    c.ecx = c.esp + 0x18u;  // 0067FEB0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0067FEB4 push ecx
    Push(c, c.eax);  // 0067FEB5 push eax
    W32(c.esp + 0x3Cu, 0x2u);  // 0067FEB6 mov dword ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x92220Cu), 0x0067FEC4);  // 0067FEBE call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0067FEC4 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0067FEC7 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebp);  // 0067FECB mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0067FED4);  // 0067FECF call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0067FED4 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0067FEDB jz 0x0067FEE2
        c.esi = c.eax + 0x4u;  // 0067FEDD lea esi, [eax+0x04]
        goto loc_0067FEE4;  // 0067FEE0 jmp 0x0067FEE4
    }
    c.esi = 0u;  // 0067FEE2 xor esi, esi
loc_0067FEE4:
    Push(c, c.ecx);  // 0067FEE4 push ecx
    c.ecx = c.esp;  // 0067FEE5 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0067FEE7 mov [esp+0x24], esp
    Push(c, 0x8152FCu);  // 0067FEEB push 0x8152FC
    CallAt(c, 0x0011EB50, 0x0067FEF5);  // 0067FEF0 call 0x0011EB50
    Push(c, c.ecx);  // 0067FEF5 push ecx
    W32(c.esp + 0x24u, c.esp);  // 0067FEF6 mov [esp+0x24], esp
    c.eax = c.esp;  // 0067FEFA mov eax, esp
    Push(c, c.ecx);  // 0067FEFC push ecx
    c.ecx = c.esp;  // 0067FEFD mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0067FEFF mov [esp+0x28], esp
    Push(c, 0x814A44u);  // 0067FF03 push 0x814A44
    W32(c.esp + 0x3Cu, 0x3u);  // 0067FF08 mov dword ptr [esp+0x3C], 0x03
    W32(c.eax, 0x1u);  // 0067FF10 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0067FF1B);  // 0067FF16 call 0x0011EB50
    c.edx = R32(c.esi);  // 0067FF1B mov edx, [esi]
    Push(c, c.ecx);  // 0067FF1D push ecx
    c.eax = c.esp;  // 0067FF1E mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0067FF20 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 0067FF24 mov [eax], edx
    W32(c.esp + 0x3Cu, c.ebp);  // 0067FF26 mov [esp+0x3C], ebp
    CallAt(c, 0x0067A560, 0x0067FF2F);  // 0067FF2A call 0x0067A560
    c.eax = R32(0x921F4Cu);  // 0067FF2F mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0067FF34 add esp, 0x10
    if (c.eax != 0) {  // 0067FF39 jz 0x0067FF40
        c.eax = c.eax + 0x4u;  // 0067FF3B add eax, 0x04
        goto loc_0067FF42;  // 0067FF3E jmp 0x0067FF42
    }
    c.eax = 0u;  // 0067FF40 xor eax, eax
loc_0067FF42:
    c.eax = R32(c.eax);  // 0067FF42 mov eax, [eax]
    Push(c, 0xCF2DF61Fu);  // 0067FF44 push 0xCF2DF61F
    Push(c, c.eax);  // 0067FF49 push eax
    CallAt(c, R32(0x9221A4u), 0x0067FF50);  // 0067FF4A call [0x009221A4]
    c.edi = R32(0x921F4Cu);  // 0067FF50 mov edi, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0067FF56 add esp, 0x08
    if (c.edi != 0) {  // 0067FF5B jz 0x0067FF62
        c.edi = c.edi + 0x4u;  // 0067FF5D add edi, 0x04
        goto loc_0067FF64;  // 0067FF60 jmp 0x0067FF64
    }
    c.edi = 0u;  // 0067FF62 xor edi, edi
loc_0067FF64:
    Push(c, 0x8152F0u);  // 0067FF64 push 0x8152F0
    c.ecx = c.esp + 0x14u;  // 0067FF69 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067FF72);  // 0067FF6D call 0x0011EB50
    c.esi = c.eax;  // 0067FF72 mov esi, eax
    c.ebx = 0x4u;  // 0067FF74 mov ebx, 0x04
    Push(c, 0x8152E0u);  // 0067FF79 push 0x8152E0
    c.ecx = c.esp + 0x1Cu;  // 0067FF7E lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.ebx);  // 0067FF82 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0067FF8B);  // 0067FF86 call 0x0011EB50
    c.edx = R32(c.edi);  // 0067FF8B mov edx, [edi]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0067FF8D movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp + 0x1Cu;  // 0067FF95 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0067FF99 push ecx
    Push(c, c.esi);  // 0067FF9A push esi
    Push(c, c.eax);  // 0067FF9B push eax
    Push(c, c.ecx);  // 0067FF9C push ecx
    c.eax = c.esp;  // 0067FF9D mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0067FF9F mov [esp+0x30], esp
    Push(c, 0x6676E0u);  // 0067FFA3 push 0x6676E0
    Push(c, 0x0u);  // 0067FFA8 push 0x00
    Push(c, 0x0u);  // 0067FFAA push 0x00
    Push(c, 0x0u);  // 0067FFAC push 0x00
    Push(c, 0x0u);  // 0067FFAE push 0x00
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 0067FFB0 mov byte ptr [esp+0x50], 0x05
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0067FFB5 movss [esp+0x40], xmm0
    W32(c.eax, c.edx);  // 0067FFBB mov [eax], edx
    CallAt(c, 0x004E95F0, 0x0067FFC2);  // 0067FFBD call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 0067FFC2 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 0067FFC5 lea ecx, [esp+0x18]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0067FFC9 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0067FFD2);  // 0067FFCD call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0067FFD2 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebp);  // 0067FFD6 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0067FFDF);  // 0067FFDA call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0067FFDF mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x876u)));  // 0067FFE4 mov cl, byte ptr [eax+0x876]
    if ((c.ecx & 0xFF) == 0) {  // 0067FFEC jnz 0x0068000D
        c.eax = R32(c.eax + 0x4u);  // 0067FFEE mov eax, [eax+0x04]
        c.ecx = 0xDDE343DBu;  // 0067FFF1 mov ecx, 0xDDE343DB
        Push(c, c.ecx);  // 0067FFF6 push ecx
        Push(c, c.ecx);  // 0067FFF7 push ecx
        c.ecx = c.esp;  // 0067FFF8 mov ecx, esp
        W32(c.esp + 0x28u, c.esp);  // 0067FFFA mov [esp+0x28], esp
        W32(c.ecx, c.eax);  // 0067FFFE mov [ecx], eax
        CallAt(c, 0x0011E570, 0x00680005);  // 00680000 call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 00680005 mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 0068000A add esp, 0x08
    }
    if (c.eax != 0) {  // 0068000F jz 0x00680016
        c.edi = c.eax + 0x4u;  // 00680011 lea edi, [eax+0x04]
        goto loc_00680018;  // 00680014 jmp 0x00680018
    }
    c.edi = 0u;  // 00680016 xor edi, edi
loc_00680018:
    Push(c, 0x8152D4u);  // 00680018 push 0x8152D4
    c.ecx = c.esp + 0x14u;  // 0068001D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00680026);  // 00680021 call 0x0011EB50
    c.esi = c.eax;  // 00680026 mov esi, eax
    c.ebx = 0x6u;  // 00680028 mov ebx, 0x06
    Push(c, 0x8152C4u);  // 0068002D push 0x8152C4
    c.ecx = c.esp + 0x1Cu;  // 00680032 lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.ebx);  // 00680036 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0068003F);  // 0068003A call 0x0011EB50
    c.edx = R32(c.edi);  // 0068003F mov edx, [edi]
    LoadSS(c, 0, R32(0x83EBA8u));  // 00680041 movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp + 0x1Cu;  // 00680049 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0068004D push ecx
    Push(c, c.esi);  // 0068004E push esi
    Push(c, c.eax);  // 0068004F push eax
    Push(c, c.ecx);  // 00680050 push ecx
    c.eax = c.esp;  // 00680051 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00680053 mov [esp+0x30], esp
    Push(c, 0x6676E0u);  // 00680057 push 0x6676E0
    Push(c, 0x0u);  // 0068005C push 0x00
    Push(c, 0x0u);  // 0068005E push 0x00
    Push(c, 0x0u);  // 00680060 push 0x00
    Push(c, 0x0u);  // 00680062 push 0x00
    W8(c.esp + 0x50u, uint8_t(0x7u));  // 00680064 mov byte ptr [esp+0x50], 0x07
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00680069 movss [esp+0x40], xmm0
    W32(c.eax, c.edx);  // 0068006F mov [eax], edx
    CallAt(c, 0x004E95F0, 0x00680076);  // 00680071 call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 00680076 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 00680079 lea ecx, [esp+0x18]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0068007D mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x00680086);  // 00680081 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00680086 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebp);  // 0068008A mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x00680093);  // 0068008E call 0x0011D640
    Push(c, 0x40000000u);  // 00680093 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0068009D);  // 00680098 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0068009D mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 006800A2 add esp, 0x04
    if (c.eax != 0) {  // 006800A7 jz 0x006800AE
        c.esi = c.eax + 0x4u;  // 006800A9 lea esi, [eax+0x04]
        goto loc_006800B0;  // 006800AC jmp 0x006800B0
    }
    c.esi = 0u;  // 006800AE xor esi, esi
loc_006800B0:
    Push(c, c.ecx);  // 006800B0 push ecx
    c.ecx = c.esp;  // 006800B1 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006800B3 mov [esp+0x24], esp
    Push(c, 0x8152A8u);  // 006800B7 push 0x8152A8
    CallAt(c, 0x0011EB50, 0x006800C1);  // 006800BC call 0x0011EB50
    Push(c, c.ecx);  // 006800C1 push ecx
    W32(c.esp + 0x24u, c.esp);  // 006800C2 mov [esp+0x24], esp
    c.eax = c.esp;  // 006800C6 mov eax, esp
    Push(c, c.ecx);  // 006800C8 push ecx
    c.ecx = c.esp;  // 006800C9 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 006800CB mov [esp+0x28], esp
    Push(c, 0x814A30u);  // 006800CF push 0x814A30
    W32(c.esp + 0x3Cu, 0x8u);  // 006800D4 mov dword ptr [esp+0x3C], 0x08
    W32(c.eax, 0x1u);  // 006800DC mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x006800E7);  // 006800E2 call 0x0011EB50
    Push(c, c.ecx);  // 006800E7 push ecx
    c.ecx = R32(c.esi);  // 006800E8 mov ecx, [esi]
    c.eax = c.esp;  // 006800EA mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006800EC mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 006800F0 mov [eax], ecx
    W32(c.esp + 0x3Cu, c.ebp);  // 006800F2 mov [esp+0x3C], ebp
    CallAt(c, 0x0067A560, 0x006800FB);  // 006800F6 call 0x0067A560
    c.eax = R32(0x921F4Cu);  // 006800FB mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 00680100 add esp, 0x10
    if (c.eax != 0) {  // 00680105 jz 0x0068010C
        c.eax = c.eax + 0x4u;  // 00680107 add eax, 0x04
        goto loc_0068010E;  // 0068010A jmp 0x0068010E
    }
    c.eax = 0u;  // 0068010C xor eax, eax
loc_0068010E:
    c.edx = R32(c.eax);  // 0068010E mov edx, [eax]
    Push(c, c.ecx);  // 00680110 push ecx
    c.ecx = c.esp;  // 00680111 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00680113 mov [esp+0x24], esp
    W32(c.ecx, c.edx);  // 00680117 mov [ecx], edx
    CallAt(c, 0x006673A0, 0x0068011E);  // 00680119 call 0x006673A0
    Push(c, 0x3F800000u);  // 0068011E push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00680128);  // 00680123 call 0x0011E4F0
    c.edi = R32(0x921F4Cu);  // 00680128 mov edi, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0068012E add esp, 0x08
    if (c.edi != 0) {  // 00680133 jz 0x0068013A
        c.edi = c.edi + 0x4u;  // 00680135 add edi, 0x04
        goto loc_0068013C;  // 00680138 jmp 0x0068013C
    }
    c.edi = 0u;  // 0068013A xor edi, edi
loc_0068013C:
    Push(c, 0x8152A0u);  // 0068013C push 0x8152A0
    c.ecx = c.esp + 0x14u;  // 00680141 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0068014A);  // 00680145 call 0x0011EB50
    c.esi = c.eax;  // 0068014A mov esi, eax
    c.ebx = 0x9u;  // 0068014C mov ebx, 0x09
    Push(c, 0x815298u);  // 00680151 push 0x815298
    c.ecx = c.esp + 0x1Cu;  // 00680156 lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.ebx);  // 0068015A mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x00680163);  // 0068015E call 0x0011EB50
    c.edx = R32(c.edi);  // 00680163 mov edx, [edi]
    LoadSS(c, 0, R32(0x83EBA8u));  // 00680165 movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp + 0x1Cu;  // 0068016D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00680171 push ecx
    Push(c, c.esi);  // 00680172 push esi
    Push(c, c.eax);  // 00680173 push eax
    Push(c, c.ecx);  // 00680174 push ecx
    c.eax = c.esp;  // 00680175 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00680177 mov [esp+0x30], esp
    Push(c, 0x6676E0u);  // 0068017B push 0x6676E0
    Push(c, 0x0u);  // 00680180 push 0x00
    Push(c, 0x0u);  // 00680182 push 0x00
    Push(c, 0x0u);  // 00680184 push 0x00
    Push(c, 0x0u);  // 00680186 push 0x00
    W8(c.esp + 0x50u, uint8_t(0xAu));  // 00680188 mov byte ptr [esp+0x50], 0x0A
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0068018D movss [esp+0x40], xmm0
    W32(c.eax, c.edx);  // 00680193 mov [eax], edx
    CallAt(c, 0x004E95F0, 0x0068019A);  // 00680195 call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 0068019A add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 0068019D lea ecx, [esp+0x18]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006801A1 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006801AA);  // 006801A5 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006801AA lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebp);  // 006801AE mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x006801B7);  // 006801B2 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 006801B7 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x942u)));  // 006801BC mov cl, byte ptr [eax+0x942]
    if ((c.ecx & 0xFF) == 0) {  // 006801C4 jnz 0x006801E0
        c.eax = R32(c.eax + 0x4u);  // 006801C6 mov eax, [eax+0x04]
        c.ecx = 0xDD60B77Bu;  // 006801C9 mov ecx, 0xDD60B77B
        Push(c, c.ecx);  // 006801CE push ecx
        Push(c, c.ecx);  // 006801CF push ecx
        c.ecx = c.esp;  // 006801D0 mov ecx, esp
        W32(c.esp + 0x28u, c.esp);  // 006801D2 mov [esp+0x28], esp
        W32(c.ecx, c.eax);  // 006801D6 mov [ecx], eax
        CallAt(c, 0x0011E570, 0x006801DD);  // 006801D8 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 006801DD add esp, 0x08
    }
    Push(c, 0x815288u);  // 006801E0 push 0x815288
    c.ecx = c.esp + 0x18u;  // 006801E5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006801EE);  // 006801E9 call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 006801EE mov eax, [esp+0x14]
    ua = c.eax;
    W32(c.esp + 0x2Cu, 0xBu);  // 006801F4 mov dword ptr [esp+0x2C], 0x0B
    if (ua != 0) {  // 006801FC jz 0x00680203
        c.eax = c.eax + 0x6u;  // 006801FE add eax, 0x06
        goto loc_00680205;  // 00680201 jmp 0x00680205
    }
    c.eax = 0u;  // 00680203 xor eax, eax
loc_00680205:
    Push(c, c.eax);  // 00680205 push eax
    CallAt(c, R32(0x922320u), 0x0068020C);  // 00680206 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 0068020C add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 0068020F lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.ebp);  // 00680213 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x0068021C);  // 00680217 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0068021C mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00680223 jz 0x0068022A
        c.eax = c.eax + 0x4u;  // 00680225 add eax, 0x04
        goto loc_0068022C;  // 00680228 jmp 0x0068022C
    }
    c.eax = 0u;  // 0068022A xor eax, eax
loc_0068022C:
    c.edx = R32(c.eax);  // 0068022C mov edx, [eax]
    Push(c, c.ecx);  // 0068022E push ecx
    c.ecx = c.esp;  // 0068022F mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00680231 mov [esp+0x24], esp
    W32(c.ecx, c.edx);  // 00680235 mov [ecx], edx
    CallAt(c, 0x0067CDA0, 0x0068023C);  // 00680237 call 0x0067CDA0
    c.ecx = R32(c.esp + 0x28u);  // 0068023C mov ecx, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 00680240 add esp, 0x04
    c.edi = Pop(c);  // 00680243 pop edi
    c.esi = Pop(c);  // 00680244 pop esi
    c.ebp = Pop(c);  // 00680245 pop ebp
    W32(c.fs_base, c.ecx);  // 00680246 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0068024D pop ebx
    c.esp = c.esp + 0x20u;  // 0068024E add esp, 0x20
    return Ret(c);  // 00680251 ret
}

// BroLvl_troina_Event5Ambush_WaitTillLoop_688650 (00688650): the texts event5_a1, event5_ambush1_axis, event5_a1_spawned, day_830, event5_house_german, event4b_battle_guys, event5_ambush2_axis, event4b_battle_guys_spawned; calls Scr_WaitTill, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, ScriptString_Copy, Scr_Wait, Scr_Free; the script interface's 0x922520, 0x922214, 0x922C1C, 0x922B54, 0x9221C4, 0x922D74, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_troina_Event5Ambush_WaitTillLoop_688650(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00688650 push 0xFFFFFFFF
    Push(c, 0x35AF1Du);  // 00688652 push 0x35AF1D
    c.eax = R32(c.fs_base);  // 00688657 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0068865D push eax
    W32(c.fs_base, c.esp);  // 0068865E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00688665 sub esp, 0x24
    Push(c, c.ebx);  // 00688668 push ebx
    Push(c, c.ebp);  // 00688669 push ebp
    c.ebp = 0u;  // 0068866A xor ebp, ebp
    Push(c, c.esi);  // 0068866C push esi
    Push(c, c.edi);  // 0068866D push edi
    W32(c.esp + 0x28u, c.ebp);  // 0068866E mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 00688672 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 00688676 mov [esp+0x30], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 0068867A mov [esp+0x3C], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 0068867E mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 00688682 mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 00688686 mov [esp+0x24], ebp
    c.ecx = R32(0x921F4Cu);  // 0068868A mov ecx, [0x00921F4C]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x8B2u)));  // 00688690 mov al, byte ptr [ecx+0x8B2]
    ua = (c.eax & 0xFF);
    SetLow8(c.ebx, 0x1u);  // 00688698 mov bl, 0x01
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0068869A mov byte ptr [esp+0x3C], bl
    if (ua == 0) {  // 0068869E jnz 0x006886BA
        c.eax = 0xCF2DF61Cu;  // 006886A0 mov eax, 0xCF2DF61C
        Push(c, c.eax);  // 006886A5 push eax
        Push(c, c.ecx);  // 006886A6 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 006886A7 mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 006886AA mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 006886AC mov [esp+0x1C], esp
        W32(c.eax, c.ecx);  // 006886B0 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x006886B7);  // 006886B2 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 006886B7 add esp, 0x08
    }
    Push(c, 0x8156BCu);  // 006886BA push 0x8156BC
    c.ecx = c.esp + 0x14u;  // 006886BF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006886C8);  // 006886C3 call 0x0011EB50
    Push(c, c.ebp);  // 006886C8 push ebp
    c.edx = c.esp + 0x20u;  // 006886C9 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006886CD push edx
    c.eax = 0xD786B4Cu;  // 006886CE mov eax, 0xD786B4C
    Push(c, c.eax);  // 006886D3 push eax
    c.eax = c.esp + 0x1Cu;  // 006886D4 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006886D8 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 006886D9 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011F5D0, 0x006886E3);  // 006886DE call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006886E3 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006886E6 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006886EA mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006886F3);  // 006886EE call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 006886F3 mov eax, [esp+0x24]
    c.ecx = 0u;  // 006886F7 xor ecx, ecx
    c.esi = 0u;  // 006886F9 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 006886FD setnle cl
    if (c.ecx == c.ebp) goto loc_006887D1;  // 00688702 jz 0x006887D1
loc_00688708:
    if (c.esi < c.eax) {  // 0068870A jnb 0x00688715
        c.ecx = R32(c.esp + 0x1Cu);  // 0068870C mov ecx, [esp+0x1C]
        c.eax = c.ecx + c.esi * 4;  // 00688710 lea eax, [ecx+esi*4]
        goto loc_0068872D;  // 00688713 jmp 0x0068872D
    }
    c.eax = c.esi + 0x1u;  // 00688715 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00688718 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0068871B push edx
    Push(c, c.eax);  // 0068871C push eax
    c.ecx = c.esp + 0x24u;  // 0068871D lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00688726);  // 00688721 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 00688726 mov eax, [esp+0x1C]
    c.eax = c.eax + c.esi * 4;  // 0068872A lea eax, [eax+esi*4]
loc_0068872D:
    c.eax = R32(c.eax);  // 0068872D mov eax, [eax]
    Push(c, c.ebp);  // 0068872F push ebp
    Push(c, c.eax);  // 00688730 push eax
    CallAt(c, R32(0x922520u), 0x00688737);  // 00688731 call [0x00922520]
    c.edi = c.eax;  // 00688737 mov edi, eax
    Push(c, c.edi);  // 00688739 push edi
    CallAt(c, R32(0x922214u), 0x00688740);  // 0068873A call [0x00922214]
    c.esp = c.esp + 0xCu;  // 00688740 add esp, 0x0C
    if (c.eax != 0) {  // 00688745 jz 0x006887BD
        Push(c, 0x814A44u);  // 00688747 push 0x814A44
        c.ecx = c.esp + 0x14u;  // 0068874C lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x00688755);  // 00688750 call 0x0011EB50
        Push(c, c.ecx);  // 00688755 push ecx
        c.edx = c.esp + 0x14u;  // 00688756 lea edx, [esp+0x14]
        c.ecx = c.esp;  // 0068875A mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0068875C mov [esp+0x1C], esp
        Push(c, c.edx);  // 00688760 push edx
        W8(c.esp + 0x44u, uint8_t(0x3u));  // 00688761 mov byte ptr [esp+0x44], 0x03
        CallAt(c, 0x0011D5E0, 0x0068876B);  // 00688766 call 0x0011D5E0
        Push(c, c.edi);  // 0068876B push edi
        CallAt(c, R32(0x922C1Cu), 0x00688772);  // 0068876C call [0x00922C1C]
        c.esp = c.esp + 0x8u;  // 00688772 add esp, 0x08
        c.ecx = c.esp + 0x10u;  // 00688775 lea ecx, [esp+0x10]
        W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00688779 mov byte ptr [esp+0x3C], bl
        CallAt(c, 0x0011D640, 0x00688782);  // 0068877D call 0x0011D640
        Push(c, 0x8156A8u);  // 00688782 push 0x8156A8
        c.ecx = c.esp + 0x18u;  // 00688787 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x00688790);  // 0068878B call 0x0011EB50
        Push(c, c.ecx);  // 00688790 push ecx
        c.eax = c.esp + 0x18u;  // 00688791 lea eax, [esp+0x18]
        c.ecx = c.esp;  // 00688795 mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 00688797 mov [esp+0x1C], esp
        Push(c, c.eax);  // 0068879B push eax
        W8(c.esp + 0x44u, uint8_t(0x4u));  // 0068879C mov byte ptr [esp+0x44], 0x04
        CallAt(c, 0x0011D5E0, 0x006887A6);  // 006887A1 call 0x0011D5E0
        Push(c, c.edi);  // 006887A6 push edi
        CallAt(c, R32(0x922B54u), 0x006887AD);  // 006887A7 call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 006887AD add esp, 0x08
        c.ecx = c.esp + 0x14u;  // 006887B0 lea ecx, [esp+0x14]
        W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006887B4 mov byte ptr [esp+0x3C], bl
        CallAt(c, 0x0011D640, 0x006887BD);  // 006887B8 call 0x0011D640
    }
    c.eax = R32(c.esp + 0x24u);  // 006887BD mov eax, [esp+0x24]
    c.esi = c.esi + 1u;  // 006887C1 inc esi
    c.ecx = 0u;  // 006887C2 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006887C6 setl cl
    if (c.ecx != c.ebp) goto loc_00688708;  // 006887CB jnz 0x00688708
loc_006887D1:
    Push(c, 0x8156A0u);  // 006887D1 push 0x8156A0
    c.ecx = c.esp + 0x18u;  // 006887D6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006887DF);  // 006887DA call 0x0011EB50
    Push(c, c.ebp);  // 006887DF push ebp
    Push(c, c.ebp);  // 006887E0 push ebp
    Push(c, c.ebp);  // 006887E1 push ebp
    c.ecx = c.esp + 0x20u;  // 006887E2 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006887E6 push 0xD786B4C
    Push(c, c.ecx);  // 006887EB push ecx
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 006887EC mov byte ptr [esp+0x50], 0x05
    CallAt(c, R32(0x9221C4u), 0x006887F7);  // 006887F1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006887F7 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006887FA lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006887FE mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x00688807);  // 00688802 call 0x0011D640
    if (c.esi >= R32(c.esp + 0x24u)) {  // 0068880B jb 0x0068881E
        c.eax = c.esi + 0x4u;  // 0068880D lea eax, [esi+0x04]
        Push(c, c.eax);  // 00688810 push eax
        c.ecx = c.esi + 0x1u;  // 00688811 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00688814 push ecx
        c.ecx = c.esp + 0x24u;  // 00688815 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x0068881E);  // 00688819 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x1Cu);  // 0068881E mov edx, [esp+0x1C]
    c.eax = c.edx + c.esi * 4;  // 00688822 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 00688825 mov eax, [eax]
    Push(c, c.ebp);  // 00688827 push ebp
    Push(c, c.eax);  // 00688828 push eax
    CallAt(c, R32(0x922520u), 0x0068882F);  // 00688829 call [0x00922520]
    Push(c, 0x3E800000u);  // 0068882F push 0x3E800000
    c.esi = c.eax;  // 00688834 mov esi, eax
    CallAt(c, 0x0011E4F0, 0x0068883B);  // 00688836 call 0x0011E4F0
    c.ecx = R32(0x921F4Cu);  // 0068883B mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x7F8u);  // 00688841 mov edx, [ecx+0x7F8]
    c.esp = c.esp + 0x8u;  // 00688847 add esp, 0x08
    c.eax = c.esp;  // 0068884A mov eax, esp
    Push(c, c.esi);  // 0068884C push esi
    W32(c.eax, c.edx);  // 0068884D mov [eax], edx
    CallAt(c, R32(0x922D74u), 0x00688855);  // 0068884F call [0x00922D74]
    c.esp = c.esp + 0x8u;  // 00688855 add esp, 0x08
    Push(c, 0x81568Cu);  // 00688858 push 0x81568C
    c.ecx = c.esp + 0x18u;  // 0068885D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00688866);  // 00688861 call 0x0011EB50
    Push(c, c.ecx);  // 00688866 push ecx
    c.eax = c.esp + 0x18u;  // 00688867 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 0068886B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0068886D mov [esp+0x1C], esp
    Push(c, c.eax);  // 00688871 push eax
    W8(c.esp + 0x44u, uint8_t(0x6u));  // 00688872 mov byte ptr [esp+0x44], 0x06
    CallAt(c, 0x0011D5E0, 0x0068887C);  // 00688877 call 0x0011D5E0
    Push(c, c.esi);  // 0068887C push esi
    CallAt(c, R32(0x922C1Cu), 0x00688883);  // 0068887D call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00688883 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00688886 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0068888A mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x00688893);  // 0068888E call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 00688893 mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x907u)));  // 00688898 mov cl, byte ptr [eax+0x907]
    if ((c.ecx & 0xFF) == 0) {  // 006888A0 jnz 0x006888BC
        c.edx = R32(c.eax + 0x4u);  // 006888A2 mov edx, [eax+0x04]
        c.ecx = 0xCF2DF61Fu;  // 006888A5 mov ecx, 0xCF2DF61F
        Push(c, c.ecx);  // 006888AA push ecx
        Push(c, c.ecx);  // 006888AB push ecx
        c.ecx = c.esp;  // 006888AC mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 006888AE mov [esp+0x20], esp
        W32(c.ecx, c.edx);  // 006888B2 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x006888B9);  // 006888B4 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 006888B9 add esp, 0x08
    }
    Push(c, 0x815678u);  // 006888BC push 0x815678
    c.ecx = c.esp + 0x18u;  // 006888C1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006888CA);  // 006888C5 call 0x0011EB50
    Push(c, c.ebp);  // 006888CA push ebp
    c.ecx = c.esp + 0x20u;  // 006888CB lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006888CF push ecx
    c.eax = 0x2D36ED4Eu;  // 006888D0 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006888D5 push eax
    c.edx = c.esp + 0x20u;  // 006888D6 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006888DA push edx
    W8(c.esp + 0x4Cu, uint8_t(0x7u));  // 006888DB mov byte ptr [esp+0x4C], 0x07
    CallAt(c, 0x0011F5D0, 0x006888E5);  // 006888E0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006888E5 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006888E8 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006888EC mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006888F5);  // 006888F0 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 006888F5 mov eax, [esp+0x24]
    c.ecx = 0u;  // 006888F9 xor ecx, ecx
    c.edi = 0u;  // 006888FB xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 006888FF setnle cl
    if (c.ecx == c.ebp) goto loc_006889D9;  // 00688904 jz 0x006889D9
    c.ebx = c.ebx;  // 0068890A lea ebx, [ebx]
loc_00688910:
    if (c.edi < c.eax) {  // 00688912 jnb 0x0068891D
        c.eax = R32(c.esp + 0x1Cu);  // 00688914 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi * 4;  // 00688918 lea eax, [eax+edi*4]
        goto loc_00688935;  // 0068891B jmp 0x00688935
    }
    c.eax = c.edi + 0x1u;  // 0068891D lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 00688920 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00688923 push ecx
    Push(c, c.eax);  // 00688924 push eax
    c.ecx = c.esp + 0x24u;  // 00688925 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0068892E);  // 00688929 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 0068892E mov edx, [esp+0x1C]
    c.eax = c.edx + c.edi * 4;  // 00688932 lea eax, [edx+edi*4]
loc_00688935:
    c.eax = R32(c.eax);  // 00688935 mov eax, [eax]
    Push(c, c.ebp);  // 00688937 push ebp
    Push(c, c.eax);  // 00688938 push eax
    CallAt(c, R32(0x922520u), 0x0068893F);  // 00688939 call [0x00922520]
    c.esi = c.eax;  // 0068893F mov esi, eax
    Push(c, c.esi);  // 00688941 push esi
    CallAt(c, R32(0x922214u), 0x00688948);  // 00688942 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 00688948 add esp, 0x0C
    if (c.eax != 0) {  // 0068894D jz 0x006889C5
        Push(c, 0x814A30u);  // 0068894F push 0x814A30
        c.ecx = c.esp + 0x18u;  // 00688954 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0068895D);  // 00688958 call 0x0011EB50
        Push(c, c.ecx);  // 0068895D push ecx
        c.eax = c.esp + 0x18u;  // 0068895E lea eax, [esp+0x18]
        c.ecx = c.esp;  // 00688962 mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 00688964 mov [esp+0x1C], esp
        Push(c, c.eax);  // 00688968 push eax
        W8(c.esp + 0x44u, uint8_t(0x8u));  // 00688969 mov byte ptr [esp+0x44], 0x08
        CallAt(c, 0x0011D5E0, 0x00688973);  // 0068896E call 0x0011D5E0
        Push(c, c.esi);  // 00688973 push esi
        CallAt(c, R32(0x922C1Cu), 0x0068897A);  // 00688974 call [0x00922C1C]
        c.esp = c.esp + 0x8u;  // 0068897A add esp, 0x08
        c.ecx = c.esp + 0x14u;  // 0068897D lea ecx, [esp+0x14]
        W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00688981 mov byte ptr [esp+0x3C], bl
        CallAt(c, 0x0011D640, 0x0068898A);  // 00688985 call 0x0011D640
        Push(c, 0x81565Cu);  // 0068898A push 0x81565C
        c.ecx = c.esp + 0x14u;  // 0068898F lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x00688998);  // 00688993 call 0x0011EB50
        Push(c, c.ecx);  // 00688998 push ecx
        c.edx = c.esp + 0x14u;  // 00688999 lea edx, [esp+0x14]
        c.ecx = c.esp;  // 0068899D mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0068899F mov [esp+0x1C], esp
        Push(c, c.edx);  // 006889A3 push edx
        W8(c.esp + 0x44u, uint8_t(0x9u));  // 006889A4 mov byte ptr [esp+0x44], 0x09
        CallAt(c, 0x0011D5E0, 0x006889AE);  // 006889A9 call 0x0011D5E0
        Push(c, c.esi);  // 006889AE push esi
        CallAt(c, R32(0x922B54u), 0x006889B5);  // 006889AF call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 006889B5 add esp, 0x08
        c.ecx = c.esp + 0x10u;  // 006889B8 lea ecx, [esp+0x10]
        W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006889BC mov byte ptr [esp+0x3C], bl
        CallAt(c, 0x0011D640, 0x006889C5);  // 006889C0 call 0x0011D640
    }
    c.eax = R32(c.esp + 0x24u);  // 006889C5 mov eax, [esp+0x24]
    c.edi = c.edi + 1u;  // 006889C9 inc edi
    c.ecx = 0u;  // 006889CA xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 006889CE setl cl
    if (c.ecx != c.ebp) goto loc_00688910;  // 006889D3 jnz 0x00688910
loc_006889D9:
    c.eax = R32(0x921F4Cu);  // 006889D9 mov eax, [0x00921F4C]
    if (c.eax != c.ebp) {  // 006889E0 jz 0x006889E7
        c.eax = c.eax + 0x4u;  // 006889E2 add eax, 0x04
        goto loc_006889E9;  // 006889E5 jmp 0x006889E9
    }
    c.eax = 0u;  // 006889E7 xor eax, eax
loc_006889E9:
    c.esi = R32(c.eax);  // 006889E9 mov esi, [eax]
    Push(c, 0xCu);  // 006889EB push 0x0C
    CallAt(c, R32(0x922928u), 0x006889F3);  // 006889ED call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006889F3 add esp, 0x04
    if (c.eax != c.ebp) {  // 006889F8 jz 0x00688A0C
        W32(c.eax, 0x7F5BA0u);  // 006889FA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x67B870u);  // 00688A00 mov dword ptr [eax+0x04], 0x67B870
        W32(c.eax + 0x8u, c.esi);  // 00688A07 mov [eax+0x08], esi
        goto loc_00688A0E;  // 00688A0A jmp 0x00688A0E
    }
    c.eax = 0u;  // 00688A0C xor eax, eax
loc_00688A0E:
    Push(c, c.ebp);  // 00688A0E push ebp
    Push(c, c.eax);  // 00688A0F push eax
    Push(c, c.esi);  // 00688A10 push esi
    Push(c, c.ebp);  // 00688A11 push ebp
    Push(c, c.ebp);  // 00688A12 push ebp
    Push(c, c.ebp);  // 00688A13 push ebp
    CallAt(c, R32(0x92216Cu), 0x00688A1A);  // 00688A14 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 00688A1A mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00688A1F add esp, 0x18
    if (c.eax != c.ebp) {  // 00688A24 jz 0x00688A2B
        c.eax = c.eax + 0x4u;  // 00688A26 add eax, 0x04
        goto loc_00688A2D;  // 00688A29 jmp 0x00688A2D
    }
    c.eax = 0u;  // 00688A2B xor eax, eax
loc_00688A2D:
    c.esi = R32(c.eax);  // 00688A2D mov esi, [eax]
    Push(c, 0xCu);  // 00688A2F push 0x0C
    CallAt(c, R32(0x922928u), 0x00688A37);  // 00688A31 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00688A37 add esp, 0x04
    if (c.eax != c.ebp) {  // 00688A3C jz 0x00688A50
        W32(c.eax, 0x7F5BA0u);  // 00688A3E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x687450u);  // 00688A44 mov dword ptr [eax+0x04], 0x687450
        W32(c.eax + 0x8u, c.esi);  // 00688A4B mov [eax+0x08], esi
        goto loc_00688A52;  // 00688A4E jmp 0x00688A52
    }
    c.eax = 0u;  // 00688A50 xor eax, eax
loc_00688A52:
    Push(c, c.ebp);  // 00688A52 push ebp
    Push(c, c.eax);  // 00688A53 push eax
    Push(c, c.esi);  // 00688A54 push esi
    Push(c, c.ebp);  // 00688A55 push ebp
    Push(c, c.ebp);  // 00688A56 push ebp
    Push(c, c.ebp);  // 00688A57 push ebp
    CallAt(c, R32(0x92216Cu), 0x00688A5E);  // 00688A58 call [0x0092216C]
    c.eax = R32(c.esp + 0x34u);  // 00688A5E mov eax, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00688A62 add esp, 0x18
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 00688A67 mov byte ptr [esp+0x3C], 0x00
    if (ua != ub) {  // 00688A6C jz 0x00688A77
        Push(c, c.eax);  // 00688A6E push eax
        CallAt(c, 0x002F5E10, 0x00688A74);  // 00688A6F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00688A74 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 00688A77 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 00688A7B pop edi
    c.esi = Pop(c);  // 00688A7C pop esi
    c.ebp = Pop(c);  // 00688A7D pop ebp
    W32(c.fs_base, c.ecx);  // 00688A7E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00688A85 pop ebx
    c.esp = c.esp + 0x30u;  // 00688A86 add esp, 0x30
    return Ret(c);  // 00688A89 ret
}

// BroLvl_troina_WaitOnObject_68DF50 (0068DF50): the texts targetname, tank_dismount_1, tank_dismount_2, tank_dismount_3, hawk_dismount_goal, redshirt_dismount_goal; calls Scr_WaitOnObject, FUN_0066ab20, ScriptString_FromText, ScriptString_Release; the script interface's 0x922928, 0x92216C, 0x9227F4, 0x9227FC, 0x9221CC, 0x922AB8, 0x9226F8, 0x922688, 0x922848; an SEH frame
void BroLvl_troina_WaitOnObject_68DF50(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0068DF50 push 0xFFFFFFFF
    Push(c, 0x35B33Bu);  // 0068DF52 push 0x35B33B
    c.eax = R32(c.fs_base);  // 0068DF57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0068DF5D push eax
    W32(c.fs_base, c.esp);  // 0068DF5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 0068DF65 sub esp, 0x30
    c.eax = R32(0x921F4Cu);  // 0068DF68 mov eax, [0x00921F4C]
    ua = c.eax;
    Push(c, c.ebx);  // 0068DF6F push ebx
    Push(c, c.esi);  // 0068DF70 push esi
    W32(c.esp + 0x8u, 0x0u);  // 0068DF71 mov dword ptr [esp+0x08], 0x00
    if (ua != 0) {  // 0068DF79 jz 0x0068DF80
        c.eax = c.eax + 0x4u;  // 0068DF7B add eax, 0x04
        goto loc_0068DF82;  // 0068DF7E jmp 0x0068DF82
    }
    c.eax = 0u;  // 0068DF80 xor eax, eax
loc_0068DF82:
    c.esi = R32(c.eax);  // 0068DF82 mov esi, [eax]
    Push(c, 0xCu);  // 0068DF84 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068DF8C);  // 0068DF86 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068DF8C add esp, 0x04
    if (c.eax != 0) {  // 0068DF91 jz 0x0068DFA5
        W32(c.eax, 0x7F5BA0u);  // 0068DF93 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x662B80u);  // 0068DF99 mov dword ptr [eax+0x04], 0x662B80
        W32(c.eax + 0x8u, c.esi);  // 0068DFA0 mov [eax+0x08], esi
        goto loc_0068DFA7;  // 0068DFA3 jmp 0x0068DFA7
    }
    c.eax = 0u;  // 0068DFA5 xor eax, eax
loc_0068DFA7:
    Push(c, 0x0u);  // 0068DFA7 push 0x00
    Push(c, c.eax);  // 0068DFA9 push eax
    Push(c, c.esi);  // 0068DFAA push esi
    Push(c, 0x0u);  // 0068DFAB push 0x00
    Push(c, 0x0u);  // 0068DFAD push 0x00
    Push(c, 0x0u);  // 0068DFAF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0068DFB7);  // 0068DFB1 call [0x0092216C]
    LoadSS(c, 0, R32(0x815948u));  // 0068DFB7 movss xmm0, dword ptr [0x00815948]
    c.ecx = R32(0x921F60u);  // 0068DFBF mov ecx, [0x00921F60]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0068DFC5 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x815944u));  // 0068DFCB movss xmm0, dword ptr [0x00815944]
    c.eax = c.esp + 0x2Cu;  // 0068DFD3 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0068DFD7 push eax
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0068DFD8 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7E5BF4u));  // 0068DFDE movss xmm0, dword ptr [0x007E5BF4]
    Push(c, c.ecx);  // 0068DFE6 push ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0068DFE7 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x9227F4u), 0x0068DFF3);  // 0068DFED call [0x009227F4]
    c.eax = R32(0x921F60u);  // 0068DFF3 mov eax, [0x00921F60]
    c.xmm[0] = X86Xmm{};  // 0068DFF8 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB64u));  // 0068DFFB movss xmm1, dword ptr [0x0083EB64]
    c.edx = c.esp + 0x34u;  // 0068E003 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0068E007 push edx
    Push(c, c.eax);  // 0068E008 push eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0068E009 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0068E00F movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0068E015 movss [esp+0x44], xmm0
    CallAt(c, R32(0x9227FCu), 0x0068E021);  // 0068E01B call [0x009227FC]
    c.ecx = R32(0x921F4Cu);  // 0068E021 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x8E4u);  // 0068E027 mov edx, [ecx+0x8E4]
    Push(c, c.edx);  // 0068E02D push edx
    CallAt(c, 0x0011E780, 0x0068E033);  // 0068E02E call 0x0011E780
    c.eax = R32(0x921F4Cu);  // 0068E033 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x2Cu;  // 0068E038 add esp, 0x2C
    if (c.eax != 0) {  // 0068E03D jz 0x0068E044
        c.ecx = c.eax + 0x4u;  // 0068E03F lea ecx, [eax+0x04]
        goto loc_0068E046;  // 0068E042 jmp 0x0068E046
    }
    c.ecx = 0u;  // 0068E044 xor ecx, ecx
loc_0068E046:
    Push(c, c.ecx);  // 0068E046 push ecx
    c.ecx = R32(c.ecx);  // 0068E047 mov ecx, [ecx]
    c.eax = c.esp;  // 0068E049 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0068E04B mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0068E04F mov [eax], ecx
    CallAt(c, 0x0066AB20, 0x0068E056);  // 0068E051 call 0x0066AB20
    c.esp = c.esp + 0x4u;  // 0068E056 add esp, 0x04
    Push(c, 0x82DDA8u);  // 0068E059 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0068E05E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0068E067);  // 0068E062 call 0x0011EB50
    Push(c, 0x813FD8u);  // 0068E067 push 0x813FD8
    c.ecx = c.esp + 0x10u;  // 0068E06C lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, 0x0u);  // 0068E070 mov dword ptr [esp+0x44], 0x00
    CallAt(c, 0x0011EB50, 0x0068E07D);  // 0068E078 call 0x0011EB50
    Push(c, 0x0u);  // 0068E07D push 0x00
    Push(c, 0x0u);  // 0068E07F push 0x00
    c.edx = c.esp + 0x18u;  // 0068E081 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0068E085 push edx
    c.eax = c.esp + 0x18u;  // 0068E086 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0068E08A push eax
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 0068E08B mov byte ptr [esp+0x50], 0x01
    CallAt(c, R32(0x9221CCu), 0x0068E096);  // 0068E090 call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0068E096 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0068E099 add esp, 0x10
    if (c.eax == c.esi) {  // 0068E09E jnz 0x0068E0A2
        c.eax = 0u;  // 0068E0A0 xor eax, eax
    }
    c.ecx = c.esp + 0xCu;  // 0068E0A2 lea ecx, [esp+0x0C]
    W32(c.esp + 0x8u, c.eax);  // 0068E0A6 mov [esp+0x08], eax
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 0068E0AA mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x0068E0B4);  // 0068E0AF call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0068E0B4 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.esi);  // 0068E0B8 mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x0068E0C1);  // 0068E0BC call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0068E0C1 mov ecx, [esp+0x08]
    c.xmm[0] = X86Xmm{};  // 0068E0C5 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0068E0C8 push ecx
    c.edx = c.esp + 0x30u;  // 0068E0C9 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0068E0CD push edx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0068E0CE movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0068E0D4 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0068E0DA movss [esp+0x24], xmm0
    CallAt(c, R32(0x922AB8u), 0x0068E0E6);  // 0068E0E0 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0068E0E6 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0068E0E8 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0068E0EC mov edx, [eax+0x04]
    c.ecx = R32(0x921F4Cu);  // 0068E0EF mov ecx, [0x00921F4C]
    W32(c.esp + 0x2Cu, c.edx);  // 0068E0F5 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0068E0F9 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0068E0FC push 0x01
    W32(c.esp + 0x34u, c.eax);  // 0068E0FE mov [esp+0x34], eax
    c.eax = R32(c.ecx + 0x898u);  // 0068E102 mov eax, [ecx+0x898]
    c.edx = c.esp + 0x20u;  // 0068E108 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0068E10C push edx
    c.ecx = c.esp + 0x30u;  // 0068E10D lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0068E111 push ecx
    Push(c, c.eax);  // 0068E112 push eax
    CallAt(c, R32(0x9226F8u), 0x0068E119);  // 0068E113 call [0x009226F8]
    c.edx = R32(0x921F4Cu);  // 0068E119 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x898u);  // 0068E11F mov eax, [edx+0x898]
    c.ecx = c.esp + 0x20u;  // 0068E125 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0068E129 push ecx
    Push(c, c.eax);  // 0068E12A push eax
    CallAt(c, R32(0x922688u), 0x0068E131);  // 0068E12B call [0x00922688]
    c.esp = c.esp + 0x20u;  // 0068E131 add esp, 0x20
    Push(c, 0x82DDA8u);  // 0068E134 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0068E139 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0068E142);  // 0068E13D call 0x0011EB50
    c.ebx = 0x2u;  // 0068E142 mov ebx, 0x02
    Push(c, 0x813FC8u);  // 0068E147 push 0x813FC8
    c.ecx = c.esp + 0x14u;  // 0068E14C lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebx);  // 0068E150 mov [esp+0x44], ebx
    CallAt(c, 0x0011EB50, 0x0068E159);  // 0068E154 call 0x0011EB50
    Push(c, 0x0u);  // 0068E159 push 0x00
    Push(c, 0x0u);  // 0068E15B push 0x00
    c.edx = c.esp + 0x14u;  // 0068E15D lea edx, [esp+0x14]
    Push(c, c.edx);  // 0068E161 push edx
    c.eax = c.esp + 0x1Cu;  // 0068E162 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0068E166 push eax
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 0068E167 mov byte ptr [esp+0x50], 0x03
    CallAt(c, R32(0x9221CCu), 0x0068E172);  // 0068E16C call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068E172 add esp, 0x10
    if (c.eax == c.esi) {  // 0068E177 jnz 0x0068E17B
        c.eax = 0u;  // 0068E179 xor eax, eax
    }
    c.ecx = c.esp + 0x10u;  // 0068E17B lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 0068E17F mov [esp+0x08], eax
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0068E183 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0068E18C);  // 0068E187 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0068E18C lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.esi);  // 0068E190 mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x0068E199);  // 0068E194 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0068E199 mov ecx, [esp+0x08]
    c.xmm[0] = X86Xmm{};  // 0068E19D xorps xmm0, xmm0
    Push(c, c.ecx);  // 0068E1A0 push ecx
    c.edx = c.esp + 0x30u;  // 0068E1A1 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0068E1A5 push edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0068E1A6 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0068E1AC movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0068E1B2 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922AB8u), 0x0068E1BE);  // 0068E1B8 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0068E1BE mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 0068E1C0 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0068E1C4 mov edx, [eax+0x04]
    c.ecx = R32(0x921F4Cu);  // 0068E1C7 mov ecx, [0x00921F4C]
    W32(c.esp + 0x20u, c.edx);  // 0068E1CD mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 0068E1D1 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0068E1D4 push 0x01
    W32(c.esp + 0x28u, c.eax);  // 0068E1D6 mov [esp+0x28], eax
    c.eax = R32(c.ecx + 0x854u);  // 0068E1DA mov eax, [ecx+0x854]
    c.edx = c.esp + 0x2Cu;  // 0068E1E0 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0068E1E4 push edx
    c.ecx = c.esp + 0x24u;  // 0068E1E5 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0068E1E9 push ecx
    Push(c, c.eax);  // 0068E1EA push eax
    CallAt(c, R32(0x9226F8u), 0x0068E1F1);  // 0068E1EB call [0x009226F8]
    c.edx = R32(0x921F4Cu);  // 0068E1F1 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x854u);  // 0068E1F7 mov eax, [edx+0x854]
    c.ecx = c.esp + 0x20u;  // 0068E1FD lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0068E201 push ecx
    Push(c, c.eax);  // 0068E202 push eax
    CallAt(c, R32(0x922688u), 0x0068E209);  // 0068E203 call [0x00922688]
    c.esp = c.esp + 0x20u;  // 0068E209 add esp, 0x20
    Push(c, 0x82DDA8u);  // 0068E20C push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0068E211 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0068E21A);  // 0068E215 call 0x0011EB50
    c.ebx = 0x4u;  // 0068E21A mov ebx, 0x04
    Push(c, 0x813FB8u);  // 0068E21F push 0x813FB8
    c.ecx = c.esp + 0x14u;  // 0068E224 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebx);  // 0068E228 mov [esp+0x44], ebx
    CallAt(c, 0x0011EB50, 0x0068E231);  // 0068E22C call 0x0011EB50
    Push(c, 0x0u);  // 0068E231 push 0x00
    Push(c, 0x0u);  // 0068E233 push 0x00
    c.edx = c.esp + 0x14u;  // 0068E235 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0068E239 push edx
    c.eax = c.esp + 0x1Cu;  // 0068E23A lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0068E23E push eax
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 0068E23F mov byte ptr [esp+0x50], 0x05
    CallAt(c, R32(0x9221CCu), 0x0068E24A);  // 0068E244 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068E24A add esp, 0x10
    if (c.eax == c.esi) {  // 0068E24F jnz 0x0068E253
        c.eax = 0u;  // 0068E251 xor eax, eax
    }
    c.ecx = c.esp + 0x10u;  // 0068E253 lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 0068E257 mov [esp+0x08], eax
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0068E25B mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0068E264);  // 0068E25F call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0068E264 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.esi);  // 0068E268 mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x0068E271);  // 0068E26C call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0068E271 mov ecx, [esp+0x08]
    c.xmm[0] = X86Xmm{};  // 0068E275 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0068E278 push ecx
    c.edx = c.esp + 0x30u;  // 0068E279 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0068E27D push edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0068E27E movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0068E284 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0068E28A movss [esp+0x30], xmm0
    CallAt(c, R32(0x922AB8u), 0x0068E296);  // 0068E290 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0068E296 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 0068E298 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0068E29C mov edx, [eax+0x04]
    c.ecx = R32(0x921F4Cu);  // 0068E29F mov ecx, [0x00921F4C]
    W32(c.esp + 0x20u, c.edx);  // 0068E2A5 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 0068E2A9 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0068E2AC push 0x01
    W32(c.esp + 0x28u, c.eax);  // 0068E2AE mov [esp+0x28], eax
    c.eax = R32(c.ecx + 0x840u);  // 0068E2B2 mov eax, [ecx+0x840]
    c.edx = c.esp + 0x2Cu;  // 0068E2B8 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0068E2BC push edx
    c.ecx = c.esp + 0x24u;  // 0068E2BD lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0068E2C1 push ecx
    Push(c, c.eax);  // 0068E2C2 push eax
    CallAt(c, R32(0x9226F8u), 0x0068E2C9);  // 0068E2C3 call [0x009226F8]
    c.edx = R32(0x921F4Cu);  // 0068E2C9 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x840u);  // 0068E2CF mov eax, [edx+0x840]
    c.ecx = c.esp + 0x20u;  // 0068E2D5 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0068E2D9 push ecx
    Push(c, c.eax);  // 0068E2DA push eax
    CallAt(c, R32(0x922688u), 0x0068E2E1);  // 0068E2DB call [0x00922688]
    c.esp = c.esp + 0x20u;  // 0068E2E1 add esp, 0x20
    Push(c, 0x82DDA8u);  // 0068E2E4 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0068E2E9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0068E2F2);  // 0068E2ED call 0x0011EB50
    c.ebx = 0x6u;  // 0068E2F2 mov ebx, 0x06
    Push(c, 0x813FA4u);  // 0068E2F7 push 0x813FA4
    c.ecx = c.esp + 0x14u;  // 0068E2FC lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebx);  // 0068E300 mov [esp+0x44], ebx
    CallAt(c, 0x0011EB50, 0x0068E309);  // 0068E304 call 0x0011EB50
    Push(c, 0x0u);  // 0068E309 push 0x00
    Push(c, 0x0u);  // 0068E30B push 0x00
    c.edx = c.esp + 0x14u;  // 0068E30D lea edx, [esp+0x14]
    Push(c, c.edx);  // 0068E311 push edx
    c.eax = c.esp + 0x1Cu;  // 0068E312 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0068E316 push eax
    W8(c.esp + 0x50u, uint8_t(0x7u));  // 0068E317 mov byte ptr [esp+0x50], 0x07
    CallAt(c, R32(0x9221CCu), 0x0068E322);  // 0068E31C call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068E322 add esp, 0x10
    if (c.eax == c.esi) {  // 0068E327 jnz 0x0068E32B
        c.eax = 0u;  // 0068E329 xor eax, eax
    }
    c.ecx = c.esp + 0x10u;  // 0068E32B lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 0068E32F mov [esp+0x08], eax
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0068E333 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0068E33C);  // 0068E337 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0068E33C lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.esi);  // 0068E340 mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x0068E349);  // 0068E344 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0068E349 mov ecx, [esp+0x08]
    c.xmm[0] = X86Xmm{};  // 0068E34D xorps xmm0, xmm0
    Push(c, c.ecx);  // 0068E350 push ecx
    c.edx = c.esp + 0x30u;  // 0068E351 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0068E355 push edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0068E356 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0068E35C movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0068E362 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922AB8u), 0x0068E36E);  // 0068E368 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0068E36E mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 0068E370 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0068E374 mov edx, [eax+0x04]
    c.ecx = R32(0x921F4Cu);  // 0068E377 mov ecx, [0x00921F4C]
    W32(c.esp + 0x20u, c.edx);  // 0068E37D mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 0068E381 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0068E384 push 0x01
    W32(c.esp + 0x28u, c.eax);  // 0068E386 mov [esp+0x28], eax
    c.eax = R32(c.ecx + 0x8E8u);  // 0068E38A mov eax, [ecx+0x8E8]
    c.edx = c.esp + 0x2Cu;  // 0068E390 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0068E394 push edx
    c.ecx = c.esp + 0x24u;  // 0068E395 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0068E399 push ecx
    Push(c, c.eax);  // 0068E39A push eax
    CallAt(c, R32(0x9226F8u), 0x0068E3A1);  // 0068E39B call [0x009226F8]
    c.edx = R32(0x921F4Cu);  // 0068E3A1 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0068E3A7 mov eax, [edx+0x8E8]
    c.ecx = c.esp + 0x20u;  // 0068E3AD lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0068E3B1 push ecx
    Push(c, c.eax);  // 0068E3B2 push eax
    CallAt(c, R32(0x922688u), 0x0068E3B9);  // 0068E3B3 call [0x00922688]
    c.esp = c.esp + 0x20u;  // 0068E3B9 add esp, 0x20
    Push(c, 0x82DDA8u);  // 0068E3BC push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0068E3C1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0068E3CA);  // 0068E3C5 call 0x0011EB50
    c.ebx = 0x8u;  // 0068E3CA mov ebx, 0x08
    Push(c, 0x813F8Cu);  // 0068E3CF push 0x813F8C
    c.ecx = c.esp + 0x14u;  // 0068E3D4 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebx);  // 0068E3D8 mov [esp+0x44], ebx
    CallAt(c, 0x0011EB50, 0x0068E3E1);  // 0068E3DC call 0x0011EB50
    Push(c, 0x0u);  // 0068E3E1 push 0x00
    Push(c, 0x0u);  // 0068E3E3 push 0x00
    c.edx = c.esp + 0x14u;  // 0068E3E5 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0068E3E9 push edx
    c.eax = c.esp + 0x1Cu;  // 0068E3EA lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0068E3EE push eax
    W8(c.esp + 0x50u, uint8_t(0x9u));  // 0068E3EF mov byte ptr [esp+0x50], 0x09
    CallAt(c, R32(0x9221CCu), 0x0068E3FA);  // 0068E3F4 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0068E3FA add esp, 0x10
    if (c.eax == c.esi) {  // 0068E3FF jnz 0x0068E403
        c.eax = 0u;  // 0068E401 xor eax, eax
    }
    c.ecx = c.esp + 0x10u;  // 0068E403 lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, c.eax);  // 0068E407 mov [esp+0x08], eax
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0068E40B mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0068E414);  // 0068E40F call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0068E414 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.esi);  // 0068E418 mov [esp+0x40], esi
    CallAt(c, 0x0011D640, 0x0068E421);  // 0068E41C call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0068E421 mov ecx, [esp+0x08]
    c.xmm[0] = X86Xmm{};  // 0068E425 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0068E428 push ecx
    c.edx = c.esp + 0x30u;  // 0068E429 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0068E42D push edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0068E42E movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0068E434 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0068E43A movss [esp+0x30], xmm0
    CallAt(c, R32(0x922AB8u), 0x0068E446);  // 0068E440 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0068E446 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 0068E448 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0068E44C mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 0068E44F mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 0068E453 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0068E456 push 0x01
    W32(c.esp + 0x28u, c.eax);  // 0068E458 mov [esp+0x28], eax
    c.eax = R32(0x921F4Cu);  // 0068E45C mov eax, [0x00921F4C]
    c.ecx = c.esp + 0x2Cu;  // 0068E461 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0068E465 push ecx
    c.ecx = R32(c.eax + 0x900u);  // 0068E466 mov ecx, [eax+0x900]
    c.edx = c.esp + 0x24u;  // 0068E46C lea edx, [esp+0x24]
    Push(c, c.edx);  // 0068E470 push edx
    Push(c, c.ecx);  // 0068E471 push ecx
    CallAt(c, R32(0x9226F8u), 0x0068E478);  // 0068E472 call [0x009226F8]
    c.eax = R32(0x921F4Cu);  // 0068E478 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x900u);  // 0068E47D mov ecx, [eax+0x900]
    c.edx = c.esp + 0x20u;  // 0068E483 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0068E487 push edx
    Push(c, c.ecx);  // 0068E488 push ecx
    CallAt(c, R32(0x922688u), 0x0068E48F);  // 0068E489 call [0x00922688]
    c.eax = R32(0x921F4Cu);  // 0068E48F mov eax, [0x00921F4C]
    c.esp = c.esp + 0x20u;  // 0068E494 add esp, 0x20
    if (c.eax != 0) {  // 0068E499 jz 0x0068E4A0
        c.eax = c.eax + 0x4u;  // 0068E49B add eax, 0x04
        goto loc_0068E4A2;  // 0068E49E jmp 0x0068E4A2
    }
    c.eax = 0u;  // 0068E4A0 xor eax, eax
loc_0068E4A2:
    c.esi = R32(c.eax);  // 0068E4A2 mov esi, [eax]
    Push(c, 0xCu);  // 0068E4A4 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068E4AC);  // 0068E4A6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068E4AC add esp, 0x04
    if (c.eax != 0) {  // 0068E4B1 jz 0x0068E4C5
        W32(c.eax, 0x7F5BA0u);  // 0068E4B3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x676600u);  // 0068E4B9 mov dword ptr [eax+0x04], 0x676600
        W32(c.eax + 0x8u, c.esi);  // 0068E4C0 mov [eax+0x08], esi
        goto loc_0068E4C7;  // 0068E4C3 jmp 0x0068E4C7
    }
    c.eax = 0u;  // 0068E4C5 xor eax, eax
loc_0068E4C7:
    Push(c, 0x0u);  // 0068E4C7 push 0x00
    Push(c, c.eax);  // 0068E4C9 push eax
    Push(c, c.esi);  // 0068E4CA push esi
    Push(c, 0x0u);  // 0068E4CB push 0x00
    Push(c, 0x0u);  // 0068E4CD push 0x00
    Push(c, 0x0u);  // 0068E4CF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0068E4D7);  // 0068E4D1 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 0068E4D7 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0068E4DC add esp, 0x18
    if (c.eax != 0) {  // 0068E4E1 jz 0x0068E4E8
        c.eax = c.eax + 0x4u;  // 0068E4E3 add eax, 0x04
        goto loc_0068E4EA;  // 0068E4E6 jmp 0x0068E4EA
    }
    c.eax = 0u;  // 0068E4E8 xor eax, eax
loc_0068E4EA:
    c.esi = R32(c.eax);  // 0068E4EA mov esi, [eax]
    Push(c, 0xCu);  // 0068E4EC push 0x0C
    CallAt(c, R32(0x922928u), 0x0068E4F4);  // 0068E4EE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068E4F4 add esp, 0x04
    if (c.eax != 0) {  // 0068E4F9 jz 0x0068E50D
        W32(c.eax, 0x7F5BA0u);  // 0068E4FB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x68DE50u);  // 0068E501 mov dword ptr [eax+0x04], 0x68DE50
        W32(c.eax + 0x8u, c.esi);  // 0068E508 mov [eax+0x08], esi
        goto loc_0068E50F;  // 0068E50B jmp 0x0068E50F
    }
    c.eax = 0u;  // 0068E50D xor eax, eax
loc_0068E50F:
    Push(c, 0x0u);  // 0068E50F push 0x00
    Push(c, c.eax);  // 0068E511 push eax
    Push(c, c.esi);  // 0068E512 push esi
    Push(c, 0x0u);  // 0068E513 push 0x00
    Push(c, 0x0u);  // 0068E515 push 0x00
    Push(c, 0x0u);  // 0068E517 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0068E51F);  // 0068E519 call [0x0092216C]
    Push(c, 0x0u);  // 0068E51F push 0x00
    CallAt(c, R32(0x922848u), 0x0068E527);  // 0068E521 call [0x00922848]
    c.ecx = R32(c.esp + 0x54u);  // 0068E527 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x1Cu;  // 0068E52B add esp, 0x1C
    c.esi = Pop(c);  // 0068E52E pop esi
    W32(c.fs_base, c.ecx);  // 0068E52F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0068E536 pop ebx
    c.esp = c.esp + 0x3Cu;  // 0068E537 add esp, 0x3C
    return Ret(c);  // 0068E53A ret
}

// BroLvl_troina_Event1Panzerfaust_WaitLoop_68E540 (0068E540): the texts event1_panzerfaust_launch, script_model, bazooka_projectile; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, DynArray_Resize, Mission_Call128430_Undef, Scr_WaitTill; the script interface's 0x9221C4, 0x922B20, 0x922B24, 0x922284, 0x9222F0, 0x922548, 0x922BA4, 0x922794, 0x922928, 0x92216C, 0x922540, 0x922B90, 0x922558, 0x92250C; a loop; an SEH frame
void BroLvl_troina_Event1Panzerfaust_WaitLoop_68E540(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0068E540 push 0xFFFFFFFF
    Push(c, 0x35B35Du);  // 0068E542 push 0x35B35D
    c.eax = R32(c.fs_base);  // 0068E547 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0068E54D push eax
    W32(c.fs_base, c.esp);  // 0068E54E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 0068E555 sub esp, 0x40
    Push(c, c.ebx);  // 0068E558 push ebx
    Push(c, c.ebp);  // 0068E559 push ebp
    Push(c, c.esi);  // 0068E55A push esi
    Push(c, c.edi);  // 0068E55B push edi
    Push(c, 0x815960u);  // 0068E55C push 0x815960
    c.ecx = c.esp + 0x14u;  // 0068E561 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0068E56A);  // 0068E565 call 0x0011EB50
    Push(c, 0x0u);  // 0068E56A push 0x00
    Push(c, 0x0u);  // 0068E56C push 0x00
    Push(c, 0x0u);  // 0068E56E push 0x00
    c.eax = c.esp + 0x1Cu;  // 0068E570 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0068E574 push 0xD786B4C
    Push(c, c.eax);  // 0068E579 push eax
    W32(c.esp + 0x6Cu, 0x0u);  // 0068E57A mov dword ptr [esp+0x6C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0068E588);  // 0068E582 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0068E588 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0068E58B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0068E58E lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0068E592 mov esi, eax
    W32(c.esp + 0x58u, c.ebx);  // 0068E594 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x0068E59D);  // 0068E598 call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 0068E59D mov ecx, [0x00921F4C]
    c.edi = R32(c.ecx + 0x86Cu);  // 0068E5A3 mov edi, [ecx+0x86C]
    c.edx = c.esp + 0x2Cu;  // 0068E5A9 lea edx, [esp+0x2C]
    Push(c, c.edi);  // 0068E5AD push edi
    Push(c, c.edx);  // 0068E5AE push edx
    CallAt(c, R32(0x922B20u), 0x0068E5B5);  // 0068E5AF call [0x00922B20]
    c.ecx = R32(c.eax);  // 0068E5B5 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0068E5B7 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0068E5BA mov eax, [eax+0x08]
    W32(c.esp + 0x1Cu, c.ecx);  // 0068E5BD mov [esp+0x1C], ecx
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 0068E5C1 movss xmm2, dword ptr [esp+0x1C]
    Push(c, c.ecx);  // 0068E5C7 push ecx
    W32(c.esp + 0x24u, c.edx);  // 0068E5C8 mov [esp+0x24], edx
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 0068E5CC movss xmm1, dword ptr [esp+0x24]
    W32(c.esp + 0x28u, c.eax);  // 0068E5D2 mov [esp+0x28], eax
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0068E5D6 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EC30u));  // 0068E5DC addss xmm0, [0x0083EC30]
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 0068E5E4 movss [esp+0x20], xmm2
    c.edx = R32(c.esp + 0x20u);  // 0068E5EA mov edx, [esp+0x20]
    c.ecx = c.esp;  // 0068E5EE mov ecx, esp
    W32(c.ecx, c.edx);  // 0068E5F0 mov [ecx], edx
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0068E5F2 movss [esp+0x24], xmm1
    c.eax = R32(c.esp + 0x24u);  // 0068E5F8 mov eax, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0068E5FC movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 0068E602 mov edx, [esp+0x28]
    W32(c.ecx + 0x4u, c.eax);  // 0068E606 mov [ecx+0x04], eax
    Push(c, c.edi);  // 0068E609 push edi
    W32(c.ecx + 0x8u, c.edx);  // 0068E60A mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0068E613);  // 0068E60D call [0x00922B24]
    c.eax = c.esp + 0x48u;  // 0068E613 lea eax, [esp+0x48]
    Push(c, c.esi);  // 0068E617 push esi
    Push(c, c.eax);  // 0068E618 push eax
    CallAt(c, R32(0x922B20u), 0x0068E61F);  // 0068E619 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0068E61F mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0068E621 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0068E624 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.ecx);  // 0068E627 mov [esp+0x38], ecx
    c.ecx = c.esp + 0x5Cu;  // 0068E62B lea ecx, [esp+0x5C]
    Push(c, c.edi);  // 0068E62F push edi
    Push(c, c.ecx);  // 0068E630 push ecx
    W32(c.esp + 0x44u, c.edx);  // 0068E631 mov [esp+0x44], edx
    W32(c.esp + 0x48u, c.eax);  // 0068E635 mov [esp+0x48], eax
    CallAt(c, R32(0x922B20u), 0x0068E63F);  // 0068E639 call [0x00922B20]
    c.edx = R32(c.eax);  // 0068E63F mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0068E641 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0068E644 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 0068E648 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 0068E64B movss xmm2, dword ptr [esp+0x34]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x40u);  // 0068E651 subss xmm2, [esp+0x40]
    W32(c.esp + 0x3Cu, c.edx);  // 0068E657 mov [esp+0x3C], edx
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 0068E65B movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x48u);  // 0068E661 subss xmm0, [esp+0x48]
    W32(c.esp + 0x38u, c.ecx);  // 0068E667 mov [esp+0x38], ecx
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 0068E66B movss xmm1, dword ptr [esp+0x38]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x44u);  // 0068E671 subss xmm1, [esp+0x44]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0068E677 movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0068E67D movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 0068E685 movss [esp+0x4C], xmm2
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 0068E68B movss [esp+0x50], xmm1
    c.eax = c.esp + 0x4Cu;  // 0068E691 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0068E695 push eax
    c.ecx = c.esp + 0x38u;  // 0068E696 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0068E69A push ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0068E69B movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0068E6A1 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0068E6A7 movss [esp+0x44], xmm0
    CallAt(c, R32(0x922284u), 0x0068E6B3);  // 0068E6AD call [0x00922284]
    c.edx = R32(c.esp + 0x3Cu);  // 0068E6B3 mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 0068E6B7 mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 0068E6BB mov ecx, [esp+0x44]
    W32(c.esp + 0x48u, c.edx);  // 0068E6BF mov [esp+0x48], edx
    LoadSS(c, 2, R32(c.esp + 0x48u));  // 0068E6C3 movss xmm2, dword ptr [esp+0x48]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83EB64u));  // 0068E6C9 addss xmm2, [0x0083EB64]
    W32(c.esp + 0x50u, c.ecx);  // 0068E6D1 mov [esp+0x50], ecx
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 0068E6D5 movss xmm0, dword ptr [esp+0x50]
    c.esp = c.esp + 0x28u;  // 0068E6DB add esp, 0x28
    W32(c.esp + 0x24u, c.eax);  // 0068E6DE mov [esp+0x24], eax
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 0068E6E2 movss xmm1, dword ptr [esp+0x24]
    Push(c, 0x83AB98u);  // 0068E6E8 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0068E6ED lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 0068E6F1 movss [esp+0x24], xmm2
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0068E6F7 movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0068E6FD movss [esp+0x2C], xmm0
    CallAt(c, 0x0011EB50, 0x0068E708);  // 0068E703 call 0x0011EB50
    c.edx = c.esp + 0x44u;  // 0068E708 lea edx, [esp+0x44]
    Push(c, c.esi);  // 0068E70C push esi
    Push(c, c.edx);  // 0068E70D push edx
    W32(c.esp + 0x60u, 0x1u);  // 0068E70E mov dword ptr [esp+0x60], 0x01
    CallAt(c, R32(0x922B20u), 0x0068E71C);  // 0068E716 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0068E71C mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 0068E71E mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 0068E722 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0068E725 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0068E729 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0068E72C push 0x00
    c.ecx = c.esp + 0x38u;  // 0068E72E lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0068E732 push ecx
    c.edx = c.esp + 0x20u;  // 0068E733 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0068E737 push edx
    W32(c.esp + 0x48u, c.eax);  // 0068E738 mov [esp+0x48], eax
    CallAt(c, R32(0x9222F0u), 0x0068E742);  // 0068E73C call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0068E742 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0068E745 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0068E749 mov esi, eax
    W32(c.esp + 0x58u, c.ebx);  // 0068E74B mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x0068E754);  // 0068E74F call 0x0011D640
    Push(c, 0x81594Cu);  // 0068E754 push 0x81594C
    c.ecx = c.esp + 0x14u;  // 0068E759 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0068E762);  // 0068E75D call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 0068E762 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x920u);  // 0068E767 mov eax, [eax+0x920]
    Push(c, c.eax);  // 0068E76D push eax
    c.ecx = c.esp + 0x14u;  // 0068E76E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0068E772 push ecx
    Push(c, c.esi);  // 0068E773 push esi
    W32(c.esp + 0x64u, 0x2u);  // 0068E774 mov dword ptr [esp+0x64], 0x02
    CallAt(c, R32(0x922548u), 0x0068E782);  // 0068E77C call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0068E782 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0068E785 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.ebx);  // 0068E789 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x0068E792);  // 0068E78D call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 0068E792 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 0068E796 mov ecx, [esp+0x24]
    c.esp = c.esp - 0xCu;  // 0068E79A sub esp, 0x0C
    c.edx = c.esp;  // 0068E79D mov edx, esp
    W32(c.edx, c.eax);  // 0068E79F mov [edx], eax
    c.eax = R32(c.esp + 0x34u);  // 0068E7A1 mov eax, [esp+0x34]
    W32(c.edx + 0x4u, c.ecx);  // 0068E7A5 mov [edx+0x04], ecx
    Push(c, c.esi);  // 0068E7A8 push esi
    W32(c.edx + 0x8u, c.eax);  // 0068E7A9 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0068E7B2);  // 0068E7AC call [0x00922BA4]
    c.ecx = c.esp + 0x54u;  // 0068E7B2 lea ecx, [esp+0x54]
    Push(c, c.edi);  // 0068E7B6 push edi
    Push(c, c.ecx);  // 0068E7B7 push ecx
    CallAt(c, R32(0x922B20u), 0x0068E7BE);  // 0068E7B8 call [0x00922B20]
    c.edx = R32(c.eax);  // 0068E7BE mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 0068E7C0 mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 0068E7C4 mov ecx, [eax+0x04]
    Push(c, 0x0u);  // 0068E7C7 push 0x00
    Push(c, 0x0u);  // 0068E7C9 push 0x00
    W32(c.esp + 0x50u, c.ecx);  // 0068E7CB mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x8u);  // 0068E7CF mov edx, [eax+0x08]
    Push(c, 0x3F800000u);  // 0068E7D2 push 0x3F800000
    c.eax = c.esp + 0x50u;  // 0068E7D7 lea eax, [esp+0x50]
    Push(c, c.eax);  // 0068E7DB push eax
    Push(c, c.esi);  // 0068E7DC push esi
    W32(c.esp + 0x60u, c.edx);  // 0068E7DD mov [esp+0x60], edx
    CallAt(c, R32(0x922794u), 0x0068E7E7);  // 0068E7E1 call [0x00922794]
    Push(c, 0xCu);  // 0068E7E7 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068E7EF);  // 0068E7E9 call [0x00922928]
    c.esp = c.esp + 0x30u;  // 0068E7EF add esp, 0x30
    if (c.eax != 0) {  // 0068E7F4 jz 0x0068E808
        W32(c.eax, 0x7F5BA0u);  // 0068E7F6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6647C0u);  // 0068E7FC mov dword ptr [eax+0x04], 0x6647C0
        W32(c.eax + 0x8u, c.esi);  // 0068E803 mov [eax+0x08], esi
        goto loc_0068E80A;  // 0068E806 jmp 0x0068E80A
    }
    c.eax = 0u;  // 0068E808 xor eax, eax
loc_0068E80A:
    Push(c, 0x0u);  // 0068E80A push 0x00
    Push(c, c.eax);  // 0068E80C push eax
    Push(c, c.esi);  // 0068E80D push esi
    Push(c, 0x0u);  // 0068E80E push 0x00
    Push(c, 0x0u);  // 0068E810 push 0x00
    Push(c, 0x0u);  // 0068E812 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0068E81A);  // 0068E814 call [0x0092216C]
    Push(c, 0x3F800000u);  // 0068E81A push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0068E824);  // 0068E81F call 0x0011E4F0
    Push(c, c.esi);  // 0068E824 push esi
    CallAt(c, R32(0x922540u), 0x0068E82B);  // 0068E825 call [0x00922540]
    c.ecx = R32(0x921F4Cu);  // 0068E82B mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x86Cu);  // 0068E831 mov edx, [ecx+0x86C]
    Push(c, c.edx);  // 0068E837 push edx
    c.eax = c.esp + 0x68u;  // 0068E838 lea eax, [esp+0x68]
    Push(c, c.eax);  // 0068E83C push eax
    CallAt(c, R32(0x922B20u), 0x0068E843);  // 0068E83D call [0x00922B20]
    c.ecx = R32(c.eax);  // 0068E843 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0068E845 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0068E848 mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 0068E84B mov [esp+0x3C], ecx
    LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 0068E84F movss xmm2, dword ptr [esp+0x3C]
    W32(c.esp + 0x40u, c.edx);  // 0068E855 mov [esp+0x40], edx
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 0068E859 movss xmm1, dword ptr [esp+0x40]
    W32(c.esp + 0x44u, c.eax);  // 0068E85F mov [esp+0x44], eax
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0068E863 movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBC4u));  // 0068E869 addss xmm0, [0x0083EBC4]
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 0068E871 movss [esp+0x48], xmm2
    c.ecx = R32(c.esp + 0x48u);  // 0068E877 mov ecx, [esp+0x48]
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 0068E87B movss [esp+0x4C], xmm1
    c.edx = R32(c.esp + 0x4Cu);  // 0068E881 mov edx, [esp+0x4C]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0068E885 movss [esp+0x50], xmm0
    c.xmm[0] = X86Xmm{};  // 0068E88B xorps xmm0, xmm0
    c.eax = R32(c.esp + 0x50u);  // 0068E88E mov eax, [esp+0x50]
    W32(c.esp + 0x3Cu, c.ecx);  // 0068E892 mov [esp+0x3C], ecx
    c.ecx = R32(0x921F4Cu);  // 0068E896 mov ecx, [0x00921F4C]
    W32(c.esp + 0x40u, c.edx);  // 0068E89C mov [esp+0x40], edx
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0068E8A0 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0068E8A6 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0068E8AC movss [esp+0x5C], xmm0
    c.edx = R32(c.ecx + 0x86Cu);  // 0068E8B2 mov edx, [ecx+0x86C]
    Push(c, c.edx);  // 0068E8B8 push edx
    W32(c.esp + 0x48u, c.eax);  // 0068E8B9 mov [esp+0x48], eax
    CallAt(c, R32(0x922B90u), 0x0068E8C3);  // 0068E8BD call [0x00922B90]
    c.eax = c.eax + 0x3E8u;  // 0068E8C3 add eax, 0x3E8
    W32(c.esp + 0x3Cu, c.eax);  // 0068E8C8 mov [esp+0x3C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x3Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0068E8CC fild [esp+0x3C]
    c.eax = R32(0x921F4Cu);  // 0068E8D0 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x86Cu);  // 0068E8D5 mov eax, [eax+0x86C]
    c.ecx = c.esp + 0x58u;  // 0068E8DB lea ecx, [esp+0x58]
    FstpF(c, c.esp + 0x3Cu);  // 0068E8DF fstp [esp+0x3C]
    c.edx = R32(c.esp + 0x3Cu);  // 0068E8E3 mov edx, [esp+0x3C]
    Push(c, c.ecx);  // 0068E8E7 push ecx
    Push(c, c.edx);  // 0068E8E8 push edx
    Push(c, c.eax);  // 0068E8E9 push eax
    CallAt(c, R32(0x922558u), 0x0068E8F0);  // 0068E8EA call [0x00922558]
    c.eax = R32(0x921F4Cu);  // 0068E8F0 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x500u);  // 0068E8F5 mov ecx, [eax+0x500]
    c.edx = 0u;  // 0068E8FB xor edx, edx
    c.esp = c.esp + 0x38u;  // 0068E8FD add esp, 0x38
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 0068E902 setnle dl
    c.ecx = c.edx;  // 0068E905 mov ecx, edx
    if (c.ecx == 0) goto loc_0068EA4F;  // 0068E909 jz 0x0068EA4F
    c.edi = 0u;  // 0068E90F xor edi, edi
    c.esi = 0x1u;  // 0068E911 mov esi, 0x01
    goto loc_0068E920;  // 0068E916 jmp 0x0068E920
loc_0068E920:
    c.ebx = c.eax + 0x4F8u;  // 0068E920 lea ebx, [eax+0x4F8]
    c.eax = R32(c.ebx + 0x8u);  // 0068E926 mov eax, [ebx+0x08]
    c.ebp = c.esi - 0x1u;  // 0068E929 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 0068E92E jb 0x0068E93C
        c.eax = c.esi + 0x3u;  // 0068E930 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0068E933 push eax
        Push(c, c.esi);  // 0068E934 push esi
        c.ecx = c.ebx;  // 0068E935 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0068E93C);  // 0068E937 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0068E93C mov eax, [ebx]
    c.ecx = R32(c.eax + c.edi * 1);  // 0068E93E mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0068E941 add eax, edi
    Push(c, c.ecx);  // 0068E943 push ecx
    c.edx = c.esp + 0x48u;  // 0068E944 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0068E948 push edx
    CallAt(c, R32(0x922B20u), 0x0068E94F);  // 0068E949 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0068E94F mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0068E951 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0068E954 mov eax, [eax+0x08]
    c.ebx = R32(0x921F4Cu);  // 0068E957 mov ebx, [0x00921F4C]
    c.ebx = c.ebx + 0x4F8u;  // 0068E95D add ebx, 0x4F8
    W32(c.esp + 0x30u, c.eax);  // 0068E963 mov [esp+0x30], eax
    c.eax = R32(c.ebx + 0x8u);  // 0068E967 mov eax, [ebx+0x08]
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0068E96A movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 0068E970 subss xmm0, [esp+0x24]
    W32(c.esp + 0x28u, c.ecx);  // 0068E976 mov [esp+0x28], ecx
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 0068E97A movss xmm2, dword ptr [esp+0x28]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x1Cu);  // 0068E980 subss xmm2, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.edx);  // 0068E986 mov [esp+0x2C], edx
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0068E98A movss xmm1, dword ptr [esp+0x2C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x20u);  // 0068E990 subss xmm1, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 0068E996 add esp, 0x08
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 0068E99B movss [esp+0x2C], xmm2
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0068E9A1 movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0068E9A7 movss [esp+0x34], xmm0
    if (ua >= ub) {  // 0068E9AD jb 0x0068E9BB
        c.ecx = c.esi + 0x3u;  // 0068E9AF lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0068E9B2 push ecx
        Push(c, c.esi);  // 0068E9B3 push esi
        c.ecx = c.ebx;  // 0068E9B4 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0068E9BB);  // 0068E9B6 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0068E9BB mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 0068E9BD add eax, edi
    c.eax = R32(c.eax);  // 0068E9BF mov eax, [eax]
    Push(c, c.eax);  // 0068E9C1 push eax
    CallAt(c, R32(0x92250Cu), 0x0068E9C8);  // 0068E9C2 call [0x0092250C]
    LoadSS(c, 0, R32(0x7F6180u));  // 0068E9C8 movss xmm0, dword ptr [0x007F6180]
    c.eax = c.esp;  // 0068E9D0 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0068E9D2 movss [eax], xmm0
    c.ebx = R32(0x921F4Cu);  // 0068E9D6 mov ebx, [0x00921F4C]
    c.eax = R32(c.ebx + 0x500u);  // 0068E9DC mov eax, [ebx+0x500]
    c.ebx = c.ebx + 0x4F8u;  // 0068E9E2 add ebx, 0x4F8
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x14u, c.esp);  // 0068E9EA mov [esp+0x14], esp
    if (ua >= ub) {  // 0068E9EE jb 0x0068E9FC
        c.edx = c.esi + 0x3u;  // 0068E9F0 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0068E9F3 push edx
        Push(c, c.esi);  // 0068E9F4 push esi
        c.ecx = c.ebx;  // 0068E9F5 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0068E9FC);  // 0068E9F7 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x30u);  // 0068E9FC mov edx, [esp+0x30]
    c.eax = R32(c.ebx);  // 0068EA00 mov eax, [ebx]
    c.esp = c.esp - 0xCu;  // 0068EA02 sub esp, 0x0C
    c.ecx = c.esp;  // 0068EA05 mov ecx, esp
    W32(c.ecx, c.edx);  // 0068EA07 mov [ecx], edx
    c.edx = R32(c.esp + 0x40u);  // 0068EA09 mov edx, [esp+0x40]
    W32(c.ecx + 0x4u, c.edx);  // 0068EA0D mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x44u);  // 0068EA10 mov edx, [esp+0x44]
    Push(c, c.ecx);  // 0068EA14 push ecx
    c.eax = c.eax + c.edi;  // 0068EA15 add eax, edi
    c.eax = R32(c.eax);  // 0068EA17 mov eax, [eax]
    W32(c.ecx + 0x8u, c.edx);  // 0068EA19 mov [ecx+0x08], edx
    c.ecx = c.esp;  // 0068EA1C mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0068EA1E mov [esp+0x24], esp
    W32(c.ecx, c.eax);  // 0068EA22 mov [ecx], eax
    CallAt(c, 0x00132B40, 0x0068EA29);  // 0068EA24 call 0x00132B40
    c.eax = R32(0x921F4Cu);  // 0068EA29 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x500u);  // 0068EA2E mov ecx, [eax+0x500]
    c.esp = c.esp + 0x14u;  // 0068EA34 add esp, 0x14
    c.esi = c.esi + 1u;  // 0068EA37 inc esi
    c.ebx = 0u;  // 0068EA38 xor ebx, ebx
    c.edi = c.edi + 0x4u;  // 0068EA3A add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0068EA3D lea edx, [esi-0x01]
    SetLow8(c.ebx, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0068EA42 setl bl
    c.ecx = c.ebx;  // 0068EA45 mov ecx, ebx
    if (c.ecx != 0) goto loc_0068E920;  // 0068EA49 jnz 0x0068E920
loc_0068EA4F:
    c.esi = R32(c.eax + 0x4u);  // 0068EA4F mov esi, [eax+0x04]
    Push(c, 0xCu);  // 0068EA52 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068EA5A);  // 0068EA54 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068EA5A add esp, 0x04
    if (c.eax != 0) {  // 0068EA5F jz 0x0068EA73
        W32(c.eax, 0x7F5BA0u);  // 0068EA61 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x68DE80u);  // 0068EA67 mov dword ptr [eax+0x04], 0x68DE80
        W32(c.eax + 0x8u, c.esi);  // 0068EA6E mov [eax+0x08], esi
        goto loc_0068EA75;  // 0068EA71 jmp 0x0068EA75
    }
    c.eax = 0u;  // 0068EA73 xor eax, eax
loc_0068EA75:
    Push(c, 0x0u);  // 0068EA75 push 0x00
    Push(c, c.eax);  // 0068EA77 push eax
    Push(c, c.esi);  // 0068EA78 push esi
    Push(c, 0x0u);  // 0068EA79 push 0x00
    Push(c, 0x0u);  // 0068EA7B push 0x00
    Push(c, 0x0u);  // 0068EA7D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0068EA85);  // 0068EA7F call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 0068EA85 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8A8u);  // 0068EA8A mov ecx, [eax+0x8A8]
    c.esp = c.esp + 0x18u;  // 0068EA90 add esp, 0x18
    if (c.ecx == 0) {  // 0068EA95 jnz 0x0068EAB1
        c.eax = R32(c.eax + 0x4u);  // 0068EA97 mov eax, [eax+0x04]
        c.ecx = 0xAA564E06u;  // 0068EA9A mov ecx, 0xAA564E06
        Push(c, c.ecx);  // 0068EA9F push ecx
        Push(c, c.ecx);  // 0068EAA0 push ecx
        c.ecx = c.esp;  // 0068EAA1 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 0068EAA3 mov [esp+0x18], esp
        W32(c.ecx, c.eax);  // 0068EAA7 mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0068EAAE);  // 0068EAA9 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0068EAAE add esp, 0x08
    }
    Push(c, 0x3F400000u);  // 0068EAB1 push 0x3F400000
    CallAt(c, 0x0011E4F0, 0x0068EABB);  // 0068EAB6 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0068EABB mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x500u);  // 0068EAC0 mov ecx, [eax+0x500]
    c.esp = c.esp + 0x4u;  // 0068EAC6 add esp, 0x04
    c.esi = 0u;  // 0068EAC9 xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_0068EB12;  // 0068EACD jle 0x0068EB12
loc_0068EAD0:
    c.edi = c.eax + 0x4F8u;  // 0068EAD0 lea edi, [eax+0x4F8]
    if (c.esi < R32(c.edi + 0x8u)) {  // 0068EAD9 jnb 0x0068EAE2
        c.ecx = R32(c.edi);  // 0068EADB mov ecx, [edi]
        c.eax = c.ecx + c.esi * 4;  // 0068EADD lea eax, [ecx+esi*4]
        goto loc_0068EAF6;  // 0068EAE0 jmp 0x0068EAF6
    }
    c.eax = c.esi + 0x1u;  // 0068EAE2 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 0068EAE5 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0068EAE8 push edx
    Push(c, c.eax);  // 0068EAE9 push eax
    c.ecx = c.edi;  // 0068EAEA mov ecx, edi
    CallAt(c, 0x00015A90, 0x0068EAF1);  // 0068EAEC call 0x00015A90
    c.eax = R32(c.edi);  // 0068EAF1 mov eax, [edi]
    c.eax = c.eax + c.esi * 4;  // 0068EAF3 lea eax, [eax+esi*4]
loc_0068EAF6:
    c.ecx = R32(c.eax);  // 0068EAF6 mov ecx, [eax]
    Push(c, c.ecx);  // 0068EAF8 push ecx
    CallAt(c, R32(0x922540u), 0x0068EAFF);  // 0068EAF9 call [0x00922540]
    c.eax = R32(0x921F4Cu);  // 0068EAFF mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x500u);  // 0068EB04 mov ecx, [eax+0x500]
    c.esp = c.esp + 0x4u;  // 0068EB0A add esp, 0x04
    c.esi = c.esi + 1u;  // 0068EB0D inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_0068EAD0;  // 0068EB10 jl 0x0068EAD0
loc_0068EB12:
    c.ecx = R32(c.esp + 0x50u);  // 0068EB12 mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 0068EB16 pop edi
    c.esi = Pop(c);  // 0068EB17 pop esi
    c.ebp = Pop(c);  // 0068EB18 pop ebp
    W32(c.fs_base, c.ecx);  // 0068EB19 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0068EB20 pop ebx
    c.esp = c.esp + 0x4Cu;  // 0068EB21 add esp, 0x4C
    return Ret(c);  // 0068EB24 ret
}

// BroLvl_troina_LevelScript_troina_InternalMain_WaitLoop_68FD50 (0068FD50): the texts artist, create_spline_files, player, garbage, r_znear, 13000, r_zfar; calls BroLvl_troina_SetupEvent1AllyDummies, Bro__load_gmi__main, Nop_0011FF70, BroLvl_kasserine_RegisterKey684C10_TROINA, BroLvl_troina_RegisterQuad50Anims, BroLvl_troina_InitZones, ScriptString_FromText, ScriptString_Release, BroLvl_troina_StartFromCheckpointCvar, Scr_AddThreadImport, Scr_Wait, BroLvl_troina_SetupDrones, Scr_GetArgStrings, DynArray_Resize, Scr_Free; the script interface's 0x9222DC, 0x922A14, 0x922A18, 0x922A1C, 0x922A20, 0x922928, 0x92216C, 0x9221C4, 0x922540, 0x9222E4, 0x922A08, 0x922A10; a loop; an SEH frame
void BroLvl_troina_LevelScript_troina_InternalMain_WaitLoop_68FD50(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0068FD50 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0068FD56 push 0xFFFFFFFF
    Push(c, 0x35B49Fu);  // 0068FD58 push 0x35B49F
    Push(c, c.eax);  // 0068FD5D push eax
    W32(c.fs_base, c.esp);  // 0068FD5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0068FD65 sub esp, 0x10
    Push(c, c.ebx);  // 0068FD68 push ebx
    Push(c, c.esi);  // 0068FD69 push esi
    Push(c, 0x7F4CC4u);  // 0068FD6A push 0x7F4CC4
    CallAt(c, R32(0x9222DCu), 0x0068FD75);  // 0068FD6F call [0x009222DC]
    c.esp = c.esp + 0x4u;  // 0068FD75 add esp, 0x04
    if (int32_t(c.eax) > 0) goto loc_006901D3;  // 0068FD7A jnle 0x006901D3
    Push(c, 0x802344u);  // 0068FD80 push 0x802344
    CallAt(c, R32(0x9222DCu), 0x0068FD8B);  // 0068FD85 call [0x009222DC]
    c.esp = c.esp + 0x4u;  // 0068FD8B add esp, 0x04
    if (int32_t(c.eax) > 0) {  // 0068FD90 jle 0x0068FDC4
        c.eax = R32(0x921F4Cu);  // 0068FD92 mov eax, [0x00921F4C]
        c.ebx = 0u;  // 0068FD97 xor ebx, ebx
        if (c.eax != c.ebx) {  // 0068FD9B jz 0x0068FDA0
            c.ebx = c.eax + 0x4u;  // 0068FD9D lea ebx, [eax+0x04]
        }
        Push(c, c.ecx);  // 0068FDA0 push ecx
        c.ecx = R32(c.ebx);  // 0068FDA1 mov ecx, [ebx]
        c.eax = c.esp;  // 0068FDA3 mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 0068FDA5 mov [esp+0x0C], esp
        W32(c.eax, c.ecx);  // 0068FDA9 mov [eax], ecx
        CallAt(c, 0x0066E090, 0x0068FDB0);  // 0068FDAB call 0x0066E090
        c.esp = c.esp + 0x4u;  // 0068FDB0 add esp, 0x04
        c.ecx = R32(c.esp + 0x18u);  // 0068FDB3 mov ecx, [esp+0x18]
        W32(c.fs_base, c.ecx);  // 0068FDB7 mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 0068FDBE pop esi
        c.ebx = Pop(c);  // 0068FDBF pop ebx
        c.esp = c.esp + 0x1Cu;  // 0068FDC0 add esp, 0x1C
        return Ret(c);  // 0068FDC3 ret
    }
    c.edx = R32(0x921F4Cu);  // 0068FDC4 mov edx, [0x00921F4C]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0068FDCA movss xmm0, dword ptr [0x0083EBA8]
    W32(c.edx + 0x5ACu, c.xmm[0].u[0]);  // 0068FDD2 movss [edx+0x5AC], xmm0
    CallAt(c, 0x00148D10, 0x0068FDDF);  // 0068FDDA call 0x00148D10
    CallAt(c, 0x0011FF70, 0x0068FDE4);  // 0068FDDF call 0x0011FF70
    CallAt(c, 0x00684C10, 0x0068FDE9);  // 0068FDE4 call 0x00684C10
    CallAt(c, 0x00684D70, 0x0068FDEE);  // 0068FDE9 call 0x00684D70
    c.eax = R32(0x921F4Cu);  // 0068FDEE mov eax, [0x00921F4C]
    c.ebx = 0u;  // 0068FDF3 xor ebx, ebx
    if (c.eax != c.ebx) {  // 0068FDF7 jz 0x0068FDFE
        c.ecx = c.eax + 0x4u;  // 0068FDF9 lea ecx, [eax+0x04]
        goto loc_0068FE00;  // 0068FDFC jmp 0x0068FE00
    }
    c.ecx = 0u;  // 0068FDFE xor ecx, ecx
loc_0068FE00:
    Push(c, c.ecx);  // 0068FE00 push ecx
    c.ecx = R32(c.ecx);  // 0068FE01 mov ecx, [ecx]
    c.eax = c.esp;  // 0068FE03 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0068FE05 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0068FE09 mov [eax], ecx
    CallAt(c, 0x006623B0, 0x0068FE10);  // 0068FE0B call 0x006623B0
    Push(c, 0x3F400000u);  // 0068FE10 push 0x3F400000
    CallAt(c, R32(0x922A14u), 0x0068FE1B);  // 0068FE15 call [0x00922A14]
    Push(c, 0x3F8CCCCDu);  // 0068FE1B push 0x3F8CCCCD
    CallAt(c, R32(0x922A18u), 0x0068FE26);  // 0068FE20 call [0x00922A18]
    Push(c, 0x3F8CCCCDu);  // 0068FE26 push 0x3F8CCCCD
    CallAt(c, R32(0x922A1Cu), 0x0068FE31);  // 0068FE2B call [0x00922A1C]
    Push(c, 0x4u);  // 0068FE31 push 0x04
    CallAt(c, R32(0x922A20u), 0x0068FE39);  // 0068FE33 call [0x00922A20]
    c.edx = R32(0x921F4Cu);  // 0068FE39 mov edx, [0x00921F4C]
    W8(c.edx + 0x964u, uint8_t((c.ebx & 0xFF)));  // 0068FE3F mov byte ptr [edx+0x964], bl
    c.eax = R32(0x921F4Cu);  // 0068FE45 mov eax, [0x00921F4C]
    W8(c.eax + 0x89Fu, uint8_t((c.ebx & 0xFF)));  // 0068FE4A mov byte ptr [eax+0x89F], bl
    c.ecx = R32(0x921F4Cu);  // 0068FE50 mov ecx, [0x00921F4C]
    W32(c.ecx + 0x8C0u, c.ebx);  // 0068FE56 mov [ecx+0x8C0], ebx
    c.edx = R32(0x921F4Cu);  // 0068FE5C mov edx, [0x00921F4C]
    W32(c.edx + 0x948u, c.ebx);  // 0068FE62 mov [edx+0x948], ebx
    c.eax = R32(0x921F4Cu);  // 0068FE68 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x14u;  // 0068FE6D add esp, 0x14
    if (c.eax != c.ebx) {  // 0068FE72 jz 0x0068FE79
        c.eax = c.eax + 0x4u;  // 0068FE74 add eax, 0x04
        goto loc_0068FE7B;  // 0068FE77 jmp 0x0068FE7B
    }
    c.eax = 0u;  // 0068FE79 xor eax, eax
loc_0068FE7B:
    c.esi = R32(c.eax);  // 0068FE7B mov esi, [eax]
    Push(c, 0xCu);  // 0068FE7D push 0x0C
    CallAt(c, R32(0x922928u), 0x0068FE85);  // 0068FE7F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068FE85 add esp, 0x04
    if (c.eax != c.ebx) {  // 0068FE8A jz 0x0068FE9E
        W32(c.eax, 0x7F5BA0u);  // 0068FE8C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6620C0u);  // 0068FE92 mov dword ptr [eax+0x04], 0x6620C0
        W32(c.eax + 0x8u, c.esi);  // 0068FE99 mov [eax+0x08], esi
        goto loc_0068FEA0;  // 0068FE9C jmp 0x0068FEA0
    }
    c.eax = 0u;  // 0068FE9E xor eax, eax
loc_0068FEA0:
    Push(c, c.ebx);  // 0068FEA0 push ebx
    Push(c, c.eax);  // 0068FEA1 push eax
    Push(c, c.esi);  // 0068FEA2 push esi
    Push(c, c.ebx);  // 0068FEA3 push ebx
    Push(c, c.ebx);  // 0068FEA4 push ebx
    Push(c, c.ebx);  // 0068FEA5 push ebx
    CallAt(c, R32(0x92216Cu), 0x0068FEAC);  // 0068FEA6 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 0068FEAC mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0068FEB1 add esp, 0x18
    if (c.eax != c.ebx) {  // 0068FEB6 jz 0x0068FEBD
        c.eax = c.eax + 0x4u;  // 0068FEB8 add eax, 0x04
        goto loc_0068FEBF;  // 0068FEBB jmp 0x0068FEBF
    }
    c.eax = 0u;  // 0068FEBD xor eax, eax
loc_0068FEBF:
    c.esi = R32(c.eax);  // 0068FEBF mov esi, [eax]
    Push(c, 0xCu);  // 0068FEC1 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068FEC9);  // 0068FEC3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068FEC9 add esp, 0x04
    if (c.eax != c.ebx) {  // 0068FECE jz 0x0068FEE2
        W32(c.eax, 0x7F5BA0u);  // 0068FED0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x66A1B0u);  // 0068FED6 mov dword ptr [eax+0x04], 0x66A1B0
        W32(c.eax + 0x8u, c.esi);  // 0068FEDD mov [eax+0x08], esi
        goto loc_0068FEE4;  // 0068FEE0 jmp 0x0068FEE4
    }
    c.eax = 0u;  // 0068FEE2 xor eax, eax
loc_0068FEE4:
    Push(c, c.ebx);  // 0068FEE4 push ebx
    Push(c, c.eax);  // 0068FEE5 push eax
    Push(c, c.esi);  // 0068FEE6 push esi
    Push(c, c.ebx);  // 0068FEE7 push ebx
    Push(c, c.ebx);  // 0068FEE8 push ebx
    Push(c, c.ebx);  // 0068FEE9 push ebx
    CallAt(c, R32(0x92216Cu), 0x0068FEF0);  // 0068FEEA call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 0068FEF0 mov eax, [0x00921F4C]
    W32(c.eax + 0x158u, 0x1u);  // 0068FEF5 mov dword ptr [eax+0x158], 0x01
    c.ecx = R32(0x921F4Cu);  // 0068FEFF mov ecx, [0x00921F4C]
    W8(c.ecx + 0x5Cu, uint8_t(0x1u));  // 0068FF05 mov byte ptr [ecx+0x5C], 0x01
    c.edx = R32(0x921F4Cu);  // 0068FF09 mov edx, [0x00921F4C]
    W32(c.edx + 0x18Cu, 0x662250u);  // 0068FF0F mov dword ptr [edx+0x18C], 0x662250
    c.eax = R32(0x921F4Cu);  // 0068FF19 mov eax, [0x00921F4C]
    W8(c.eax + 0x8F0u, uint8_t((c.ebx & 0xFF)));  // 0068FF1E mov byte ptr [eax+0x8F0], bl
    c.eax = R32(0x921F4Cu);  // 0068FF24 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0068FF29 add esp, 0x18
    if (c.eax != c.ebx) {  // 0068FF2E jz 0x0068FF35
        c.eax = c.eax + 0x4u;  // 0068FF30 add eax, 0x04
        goto loc_0068FF37;  // 0068FF33 jmp 0x0068FF37
    }
    c.eax = 0u;  // 0068FF35 xor eax, eax
loc_0068FF37:
    c.esi = R32(c.eax);  // 0068FF37 mov esi, [eax]
    Push(c, 0xCu);  // 0068FF39 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068FF41);  // 0068FF3B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068FF41 add esp, 0x04
    if (c.eax != c.ebx) {  // 0068FF46 jz 0x0068FF5A
        W32(c.eax, 0x7F5BA0u);  // 0068FF48 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x66E2A0u);  // 0068FF4E mov dword ptr [eax+0x04], 0x66E2A0
        W32(c.eax + 0x8u, c.esi);  // 0068FF55 mov [eax+0x08], esi
        goto loc_0068FF5C;  // 0068FF58 jmp 0x0068FF5C
    }
    c.eax = 0u;  // 0068FF5A xor eax, eax
loc_0068FF5C:
    Push(c, c.ebx);  // 0068FF5C push ebx
    Push(c, c.eax);  // 0068FF5D push eax
    Push(c, c.esi);  // 0068FF5E push esi
    Push(c, c.ebx);  // 0068FF5F push ebx
    Push(c, c.ebx);  // 0068FF60 push ebx
    Push(c, c.ebx);  // 0068FF61 push ebx
    CallAt(c, R32(0x92216Cu), 0x0068FF68);  // 0068FF62 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0068FF68 add esp, 0x18
    Push(c, 0x83AC1Cu);  // 0068FF6B push 0x83AC1C
    c.ecx = c.esp + 0xCu;  // 0068FF70 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0068FF79);  // 0068FF74 call 0x0011EB50
    Push(c, c.ebx);  // 0068FF79 push ebx
    Push(c, c.ebx);  // 0068FF7A push ebx
    Push(c, c.ebx);  // 0068FF7B push ebx
    c.ecx = c.esp + 0x14u;  // 0068FF7C lea ecx, [esp+0x14]
    Push(c, 0xA106E9BDu);  // 0068FF80 push 0xA106E9BD
    Push(c, c.ecx);  // 0068FF85 push ecx
    W32(c.esp + 0x34u, c.ebx);  // 0068FF86 mov [esp+0x34], ebx
    CallAt(c, R32(0x9221C4u), 0x0068FF90);  // 0068FF8A call [0x009221C4]
    c.edx = R32(0x921F4Cu);  // 0068FF90 mov edx, [0x00921F4C]
    c.esp = c.esp + 0x14u;  // 0068FF96 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0068FF99 lea ecx, [esp+0x08]
    W32(c.edx + 0x7F8u, c.eax);  // 0068FF9D mov [edx+0x7F8], eax
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0068FFA3 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0068FFB0);  // 0068FFAB call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0068FFB0 mov eax, [0x00921F4C]
    W32(c.eax + 0x91Cu, 0x1u);  // 0068FFB5 mov dword ptr [eax+0x91C], 0x01
    c.eax = R32(0x921F4Cu);  // 0068FFBF mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 0068FFC6 jz 0x0068FFCD
        c.ecx = c.eax + 0x4u;  // 0068FFC8 lea ecx, [eax+0x04]
        goto loc_0068FFCF;  // 0068FFCB jmp 0x0068FFCF
    }
    c.ecx = 0u;  // 0068FFCD xor ecx, ecx
loc_0068FFCF:
    Push(c, c.ecx);  // 0068FFCF push ecx
    c.ecx = R32(c.ecx);  // 0068FFD0 mov ecx, [ecx]
    c.eax = c.esp;  // 0068FFD2 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0068FFD4 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0068FFD8 mov [eax], ecx
    CallAt(c, 0x0068EB30, 0x0068FFDF);  // 0068FFDA call 0x0068EB30
    c.eax = R32(0x921F4Cu);  // 0068FFDF mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x849u)));  // 0068FFE4 mov cl, byte ptr [eax+0x849]
    c.esp = c.esp + 0x4u;  // 0068FFEA add esp, 0x04
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) {  // 0068FFEF jnz 0x0069000E
        c.edx = R32(c.eax + 0x4u);  // 0068FFF1 mov edx, [eax+0x04]
        Push(c, c.ecx);  // 0068FFF4 push ecx
        c.ecx = c.esp;  // 0068FFF5 mov ecx, esp
        W32(c.esp + 0xCu, c.esp);  // 0068FFF7 mov [esp+0x0C], esp
        Push(c, 0x68F9C0u);  // 0068FFFB push 0x68F9C0
        Push(c, c.ebx);  // 00690000 push ebx
        Push(c, c.ebx);  // 00690001 push ebx
        Push(c, c.ebx);  // 00690002 push ebx
        Push(c, c.ebx);  // 00690003 push ebx
        W32(c.ecx, c.edx);  // 00690004 mov [ecx], edx
        CallAt(c, 0x0011A910, 0x0069000B);  // 00690006 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0069000B add esp, 0x18
    }
    Push(c, 0x3DCCCCCDu);  // 0069000E push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00690018);  // 00690013 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 00690018 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0069001D add esp, 0x04
    if (c.eax != c.ebx) {  // 00690022 jz 0x00690029
        c.eax = c.eax + 0x4u;  // 00690024 add eax, 0x04
        goto loc_0069002B;  // 00690027 jmp 0x0069002B
    }
    c.eax = 0u;  // 00690029 xor eax, eax
loc_0069002B:
    c.esi = R32(c.eax);  // 0069002B mov esi, [eax]
    Push(c, 0xCu);  // 0069002D push 0x0C
    CallAt(c, R32(0x922928u), 0x00690035);  // 0069002F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00690035 add esp, 0x04
    if (c.eax != c.ebx) {  // 0069003A jz 0x0069004E
        W32(c.eax, 0x7F5BA0u);  // 0069003C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x662B80u);  // 00690042 mov dword ptr [eax+0x04], 0x662B80
        W32(c.eax + 0x8u, c.esi);  // 00690049 mov [eax+0x08], esi
        goto loc_00690050;  // 0069004C jmp 0x00690050
    }
    c.eax = 0u;  // 0069004E xor eax, eax
loc_00690050:
    Push(c, c.ebx);  // 00690050 push ebx
    Push(c, c.eax);  // 00690051 push eax
    Push(c, c.esi);  // 00690052 push esi
    Push(c, c.ebx);  // 00690053 push ebx
    Push(c, c.ebx);  // 00690054 push ebx
    Push(c, c.ebx);  // 00690055 push ebx
    CallAt(c, R32(0x92216Cu), 0x0069005C);  // 00690056 call [0x0092216C]
    c.ecx = R32(0x921F4Cu);  // 0069005C mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00690062 add esp, 0x18
    if (c.ecx != c.ebx) {  // 00690067 jz 0x0069006E
        c.ecx = c.ecx + 0x4u;  // 00690069 add ecx, 0x04
        goto loc_00690070;  // 0069006C jmp 0x00690070
    }
    c.ecx = 0u;  // 0069006E xor ecx, ecx
loc_00690070:
    Push(c, c.ecx);  // 00690070 push ecx
    c.ecx = R32(c.ecx);  // 00690071 mov ecx, [ecx]
    c.eax = c.esp;  // 00690073 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00690075 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00690079 mov [eax], ecx
    CallAt(c, 0x00684540, 0x00690080);  // 0069007B call 0x00684540
    Push(c, 0x3F800000u);  // 00690080 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0069008A);  // 00690085 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 0069008A add esp, 0x08
    W32(c.esp + 0xCu, c.ebx);  // 0069008D mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00690091 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00690095 mov [esp+0x14], ebx
    Push(c, 0x7F8AD4u);  // 00690099 push 0x7F8AD4
    c.ecx = c.esp + 0xCu;  // 0069009E lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, 0x1u);  // 006900A2 mov dword ptr [esp+0x24], 0x01
    CallAt(c, 0x0011EB50, 0x006900AF);  // 006900AA call 0x0011EB50
    Push(c, c.ebx);  // 006900AF push ebx
    c.edx = c.esp + 0x10u;  // 006900B0 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006900B4 push edx
    c.eax = 0xD786B4Cu;  // 006900B5 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006900BA push eax
    c.eax = c.esp + 0x14u;  // 006900BB lea eax, [esp+0x14]
    Push(c, c.eax);  // 006900BF push eax
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 006900C0 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011F5D0, 0x006900CA);  // 006900C5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006900CA add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006900CD lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 006900D1 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D640, 0x006900DB);  // 006900D6 call 0x0011D640
    c.eax = R32(c.esp + 0x14u);  // 006900DB mov eax, [esp+0x14]
    if (int32_t(c.eax) <= int32_t(c.ebx)) goto loc_00690131;  // 006900E1 jle 0x00690131
    c.ecx = 0u;  // 006900E3 xor ecx, ecx
    c.esi = 0u;  // 006900E5 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 006900E9 setnle cl
    if (c.ecx == c.ebx) goto loc_00690131;  // 006900EE jz 0x00690131
loc_006900F0:
    if (c.esi < c.eax) {  // 006900F2 jnb 0x006900FD
        c.ecx = R32(c.esp + 0xCu);  // 006900F4 mov ecx, [esp+0x0C]
        c.eax = c.ecx + c.esi * 4;  // 006900F8 lea eax, [ecx+esi*4]
        goto loc_00690115;  // 006900FB jmp 0x00690115
    }
    c.eax = c.esi + 0x1u;  // 006900FD lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00690100 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00690103 push edx
    Push(c, c.eax);  // 00690104 push eax
    c.ecx = c.esp + 0x14u;  // 00690105 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x0069010E);  // 00690109 call 0x00015A90
    c.eax = R32(c.esp + 0xCu);  // 0069010E mov eax, [esp+0x0C]
    c.eax = c.eax + c.esi * 4;  // 00690112 lea eax, [eax+esi*4]
loc_00690115:
    c.eax = R32(c.eax);  // 00690115 mov eax, [eax]
    Push(c, c.eax);  // 00690117 push eax
    CallAt(c, R32(0x922540u), 0x0069011E);  // 00690118 call [0x00922540]
    c.eax = R32(c.esp + 0x18u);  // 0069011E mov eax, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 00690122 add esp, 0x04
    c.esi = c.esi + 1u;  // 00690125 inc esi
    c.ecx = 0u;  // 00690126 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0069012A setl cl
    if (c.ecx != c.ebx) goto loc_006900F0;  // 0069012F jnz 0x006900F0
loc_00690131:
    c.eax = R32(0x921F4Cu);  // 00690131 mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 00690138 jz 0x0069013F
        c.eax = c.eax + 0x4u;  // 0069013A add eax, 0x04
        goto loc_00690141;  // 0069013D jmp 0x00690141
    }
    c.eax = 0u;  // 0069013F xor eax, eax
loc_00690141:
    c.esi = R32(c.eax);  // 00690141 mov esi, [eax]
    Push(c, 0xCu);  // 00690143 push 0x0C
    CallAt(c, R32(0x922928u), 0x0069014B);  // 00690145 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0069014B add esp, 0x04
    if (c.eax != c.ebx) {  // 00690150 jz 0x00690164
        W32(c.eax, 0x7F5BA0u);  // 00690152 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x662790u);  // 00690158 mov dword ptr [eax+0x04], 0x662790
        W32(c.eax + 0x8u, c.esi);  // 0069015F mov [eax+0x08], esi
        goto loc_00690166;  // 00690162 jmp 0x00690166
    }
    c.eax = 0u;  // 00690164 xor eax, eax
loc_00690166:
    Push(c, c.ebx);  // 00690166 push ebx
    Push(c, c.eax);  // 00690167 push eax
    Push(c, c.esi);  // 00690168 push esi
    Push(c, c.ebx);  // 00690169 push ebx
    Push(c, c.ebx);  // 0069016A push ebx
    Push(c, c.ebx);  // 0069016B push ebx
    CallAt(c, R32(0x92216Cu), 0x00690172);  // 0069016C call [0x0092216C]
    Push(c, 0x8159D4u);  // 00690172 push 0x8159D4
    Push(c, 0x83C35Cu);  // 00690177 push 0x83C35C
    CallAt(c, R32(0x9222E4u), 0x00690182);  // 0069017C call [0x009222E4]
    Push(c, 0x8159CCu);  // 00690182 push 0x8159CC
    Push(c, 0x83C34Cu);  // 00690187 push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x00690192);  // 0069018C call [0x009222E4]
    Push(c, 0x45FA0000u);  // 00690192 push 0x45FA0000
    Push(c, 0x44160000u);  // 00690197 push 0x44160000
    CallAt(c, R32(0x922A08u), 0x006901A2);  // 0069019C call [0x00922A08]
    Push(c, 0x3EFCED91u);  // 006901A2 push 0x3EFCED91
    Push(c, 0x3EED0E56u);  // 006901A7 push 0x3EED0E56
    Push(c, 0x3ED4FDF4u);  // 006901AC push 0x3ED4FDF4
    CallAt(c, R32(0x922A10u), 0x006901B7);  // 006901B1 call [0x00922A10]
    c.eax = R32(c.esp + 0x48u);  // 006901B7 mov eax, [esp+0x48]
    c.esp = c.esp + 0x3Cu;  // 006901BB add esp, 0x3C
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006901C0 mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua == ub) goto loc_006901D3;  // 006901C8 jz 0x006901D3
    Push(c, c.eax);  // 006901CA push eax
    CallAt(c, 0x002F5E10, 0x006901D0);  // 006901CB call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 006901D0 add esp, 0x04
loc_006901D3:
    c.ecx = R32(c.esp + 0x18u);  // 006901D3 mov ecx, [esp+0x18]
    c.esi = Pop(c);  // 006901D7 pop esi
    W32(c.fs_base, c.ecx);  // 006901D8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006901DF pop ebx
    c.esp = c.esp + 0x1Cu;  // 006901E0 add esp, 0x1C
    return Ret(c);  // 006901E3 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0066C440) { decomp::BroLvl_troina_WaitTill_66C440(ctx); }
DECOMP_FUNC(0066CE90) { decomp::BroLvl_troina_Event6Shermans_WaitOnObject_66CE90(ctx); }
DECOMP_FUNC(00673610) { decomp::BroLvl_troina_Event6ChurchBattle_WaitLoop_673610(ctx); }
DECOMP_FUNC(00674120) { decomp::BroLvl_troina_Event6Final_WaitTill_674120(ctx); }
DECOMP_FUNC(006793D0) { decomp::BroLvl_troina_Event6FlakBomb_WaitTill_6793D0(ctx); }
DECOMP_FUNC(00679A00) { decomp::BroLvl_troina_FlakDeath_RunOnLoop_679A00(ctx); }
DECOMP_FUNC(0067FDB0) { decomp::BroLvl_troina_Event6ChurchInterior_WaitTill_67FDB0(ctx); }
DECOMP_FUNC(00688650) { decomp::BroLvl_troina_Event5Ambush_WaitTillLoop_688650(ctx); }
DECOMP_FUNC(0068DF50) { decomp::BroLvl_troina_WaitOnObject_68DF50(ctx); }
DECOMP_FUNC(0068E540) { decomp::BroLvl_troina_Event1Panzerfaust_WaitLoop_68E540(ctx); }
DECOMP_FUNC(0068FD50) { decomp::BroLvl_troina_LevelScript_troina_InternalMain_WaitLoop_68FD50(ctx); }
