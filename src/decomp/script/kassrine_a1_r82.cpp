// script / KASSRINE mission section, agent 1 round 82: kassrine level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_kasserine_Ev07DestroyBridge_WaitTill_53A370 (0053A370): the texts event7, ev06_destroy_bridge, ev07_destroy_bridge_target, bldg_exp_b, Building_explo; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_Wait; the script interface's 0x922A30, 0x9221C4, 0x922928, 0x92216C, 0x922BA0, 0x922290, 0x922B20, 0x922444, 0x9221E0, 0x9221DC, 0x922A34, 0x9221A4; an SEH frame
void BroLvl_kasserine_Ev07DestroyBridge_WaitTill_53A370(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0053A370 push 0xFFFFFFFF
    Push(c, 0x349E60u);  // 0053A372 push 0x349E60
    c.eax = R32(c.fs_base);  // 0053A377 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053A37D push eax
    W32(c.fs_base, c.esp);  // 0053A37E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0053A385 sub esp, 0x2C
    Push(c, c.ebp);  // 0053A388 push ebp
    Push(c, c.esi);  // 0053A389 push esi
    Push(c, c.edi);  // 0053A38A push edi
    Push(c, 0x7FAF88u);  // 0053A38B push 0x7FAF88
    c.ecx = c.esp + 0x10u;  // 0053A390 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0053A399);  // 0053A394 call 0x0011EB50
    c.eax = R32(c.esp + 0xCu);  // 0053A399 mov eax, [esp+0x0C]
    ua = c.eax;
    W32(c.esp + 0x40u, 0x0u);  // 0053A39F mov dword ptr [esp+0x40], 0x00
    if (ua != 0) {  // 0053A3A7 jz 0x0053A3AE
        c.eax = c.eax + 0x6u;  // 0053A3A9 add eax, 0x06
        goto loc_0053A3B0;  // 0053A3AC jmp 0x0053A3B0
    }
    c.eax = 0u;  // 0053A3AE xor eax, eax
loc_0053A3B0:
    Push(c, 0x1u);  // 0053A3B0 push 0x01
    Push(c, 0x0u);  // 0053A3B2 push 0x00
    Push(c, 0x0u);  // 0053A3B4 push 0x00
    Push(c, 0x5B1AF321u);  // 0053A3B6 push 0x5B1AF321
    Push(c, c.eax);  // 0053A3BB push eax
    CallAt(c, R32(0x922A30u), 0x0053A3C2);  // 0053A3BC call [0x00922A30]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0053A3C2 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0053A3C5 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0053A3C8 lea ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.eax);  // 0053A3CC mov [esp+0x10], eax
    W32(c.esp + 0x40u, c.ebp);  // 0053A3D0 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x0053A3D9);  // 0053A3D4 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0053A3D9 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0053A3E0 jz 0x0053A3E7
        c.ecx = c.eax + 0x4u;  // 0053A3E2 lea ecx, [eax+0x04]
        goto loc_0053A3E9;  // 0053A3E5 jmp 0x0053A3E9
    }
    c.ecx = 0u;  // 0053A3E7 xor ecx, ecx
loc_0053A3E9:
    c.eax = 0x5B1AF321u;  // 0053A3E9 mov eax, 0x5B1AF321
    Push(c, c.eax);  // 0053A3EE push eax
    Push(c, c.ecx);  // 0053A3EF push ecx
    c.ecx = R32(c.ecx);  // 0053A3F0 mov ecx, [ecx]
    c.eax = c.esp;  // 0053A3F2 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0053A3F4 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0053A3F8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0053A3FF);  // 0053A3FA call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0053A3FF add esp, 0x08
    Push(c, 0x802CA0u);  // 0053A402 push 0x802CA0
    c.ecx = c.esp + 0x10u;  // 0053A407 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0053A410);  // 0053A40B call 0x0011EB50
    Push(c, 0x0u);  // 0053A410 push 0x00
    Push(c, 0x0u);  // 0053A412 push 0x00
    Push(c, 0x0u);  // 0053A414 push 0x00
    c.edx = c.esp + 0x18u;  // 0053A416 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0053A41A push 0xD786B4C
    Push(c, c.edx);  // 0053A41F push edx
    W32(c.esp + 0x54u, 0x1u);  // 0053A420 mov dword ptr [esp+0x54], 0x01
    CallAt(c, R32(0x9221C4u), 0x0053A42E);  // 0053A428 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0053A42E add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0053A431 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0053A435 mov esi, eax
    W32(c.esp + 0x40u, c.ebp);  // 0053A437 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x0053A440);  // 0053A43B call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0053A440 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0053A445 push eax
    Push(c, c.ecx);  // 0053A446 push ecx
    c.eax = c.esp;  // 0053A447 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0053A449 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0053A44D mov [eax], esi
    CallAt(c, 0x0011E570, 0x0053A454);  // 0053A44F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0053A454 add esp, 0x08
    Push(c, 0x802C84u);  // 0053A457 push 0x802C84
    c.ecx = c.esp + 0x10u;  // 0053A45C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0053A465);  // 0053A460 call 0x0011EB50
    Push(c, 0x0u);  // 0053A465 push 0x00
    Push(c, 0x0u);  // 0053A467 push 0x00
    Push(c, 0x0u);  // 0053A469 push 0x00
    c.eax = c.esp + 0x18u;  // 0053A46B lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0053A46F push 0xD786B4C
    Push(c, c.eax);  // 0053A474 push eax
    W32(c.esp + 0x54u, 0x2u);  // 0053A475 mov dword ptr [esp+0x54], 0x02
    CallAt(c, R32(0x9221C4u), 0x0053A483);  // 0053A47D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0053A483 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0053A486 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0053A48A mov esi, eax
    W32(c.esp + 0x40u, c.ebp);  // 0053A48C mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x0053A495);  // 0053A490 call 0x0011D640
    c.ecx = R32(0x921E04u);  // 0053A495 mov ecx, [0x00921E04]
    c.edi = R32(c.ecx + 0x924u);  // 0053A49B mov edi, [ecx+0x924]
    Push(c, 0x14u);  // 0053A4A1 push 0x14
    CallAt(c, R32(0x922928u), 0x0053A4A9);  // 0053A4A3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0053A4A9 add esp, 0x04
    if (c.eax != 0) {  // 0053A4AE jz 0x0053A4C9
        W32(c.eax, 0x802434u);  // 0053A4B0 mov dword ptr [eax], 0x802434
        W32(c.eax + 0x4u, 0x539570u);  // 0053A4B6 mov dword ptr [eax+0x04], 0x539570
        W32(c.eax + 0x8u, c.edi);  // 0053A4BD mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0053A4C0 mov [eax+0x0C], esi
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 0053A4C3 mov byte ptr [eax+0x10], 0x01
        goto loc_0053A4CB;  // 0053A4C7 jmp 0x0053A4CB
    }
    c.eax = 0u;  // 0053A4C9 xor eax, eax
loc_0053A4CB:
    Push(c, 0x0u);  // 0053A4CB push 0x00
    Push(c, c.eax);  // 0053A4CD push eax
    Push(c, c.edi);  // 0053A4CE push edi
    Push(c, 0x0u);  // 0053A4CF push 0x00
    Push(c, 0x0u);  // 0053A4D1 push 0x00
    Push(c, 0x0u);  // 0053A4D3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053A4DB);  // 0053A4D5 call [0x0092216C]
    c.edx = R32(0x921E04u);  // 0053A4DB mov edx, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0053A4E1 add esp, 0x18
    c.eax = 0xF394BDFAu;  // 0053A4E4 mov eax, 0xF394BDFA
    Push(c, c.eax);  // 0053A4E9 push eax
    Push(c, c.ecx);  // 0053A4EA push ecx
    c.ecx = R32(c.edx + 0x924u);  // 0053A4EB mov ecx, [edx+0x924]
    c.eax = c.esp;  // 0053A4F1 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0053A4F3 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0053A4F7 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0053A4FE);  // 0053A4F9 call 0x0011E570
    c.edx = c.esp + 0x34u;  // 0053A4FE lea edx, [esp+0x34]
    Push(c, c.esi);  // 0053A502 push esi
    Push(c, c.edx);  // 0053A503 push edx
    CallAt(c, R32(0x922BA0u), 0x0053A50A);  // 0053A504 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0053A50A mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0053A50C movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x30u, c.ecx);  // 0053A514 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0053A518 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0053A51B mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0053A51F mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 0053A522 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0053A526 push ecx
    c.edx = c.esp + 0x28u;  // 0053A527 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0053A52B push edx
    W32(c.esp + 0x40u, c.eax);  // 0053A52C mov [esp+0x40], eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0053A530 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0053A536 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0053A53C movss [esp+0x34], xmm0
    CallAt(c, R32(0x922290u), 0x0053A548);  // 0053A542 call [0x00922290]
    c.eax = c.esp + 0x44u;  // 0053A548 lea eax, [esp+0x44]
    Push(c, c.esi);  // 0053A54C push esi
    Push(c, c.eax);  // 0053A54D push eax
    CallAt(c, R32(0x922B20u), 0x0053A554);  // 0053A54E call [0x00922B20]
    c.ecx = R32(c.eax);  // 0053A554 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 0053A556 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 0053A55A mov edx, [eax+0x04]
    Push(c, 0x450CA000u);  // 0053A55D push 0x450CA000
    c.ecx = c.esp + 0x44u;  // 0053A562 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0053A566 push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 0053A567 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 0053A56B mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 0053A56E push 0x40000000
    Push(c, 0x3EB851ECu);  // 0053A573 push 0x3EB851EC
    W32(c.esp + 0x58u, c.eax);  // 0053A578 mov [esp+0x58], eax
    CallAt(c, R32(0x922444u), 0x0053A582);  // 0053A57C call [0x00922444]
    c.esp = c.esp + 0x30u;  // 0053A582 add esp, 0x30
    Push(c, 0x802C78u);  // 0053A585 push 0x802C78
    c.ecx = c.esp + 0x10u;  // 0053A58A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0053A593);  // 0053A58E call 0x0011EB50
    c.edx = R32(c.esp + 0x14u);  // 0053A593 mov edx, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 0053A597 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0053A59B mov ecx, [esp+0x1C]
    Push(c, 0x0u);  // 0053A59F push 0x00
    W32(c.esp + 0x24u, c.edx);  // 0053A5A1 mov [esp+0x24], edx
    Push(c, 0x0u);  // 0053A5A5 push 0x00
    c.edx = c.esp + 0x28u;  // 0053A5A7 lea edx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.eax);  // 0053A5AB mov [esp+0x2C], eax
    Push(c, c.edx);  // 0053A5AF push edx
    c.eax = c.esp + 0x18u;  // 0053A5B0 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0053A5B4 push eax
    Push(c, c.esi);  // 0053A5B5 push esi
    W32(c.esp + 0x54u, 0x3u);  // 0053A5B6 mov dword ptr [esp+0x54], 0x03
    W32(c.esp + 0x3Cu, c.ecx);  // 0053A5BE mov [esp+0x3C], ecx
    CallAt(c, R32(0x9221E0u), 0x0053A5C8);  // 0053A5C2 call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 0053A5C8 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0053A5CB lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.ebp);  // 0053A5CF mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x0053A5D8);  // 0053A5D3 call 0x0011D640
    Push(c, 0x802C68u);  // 0053A5D8 push 0x802C68
    c.ecx = c.esp + 0x10u;  // 0053A5DD lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0053A5E6);  // 0053A5E1 call 0x0011EB50
    W32(c.esp + 0x40u, 0x4u);  // 0053A5E6 mov dword ptr [esp+0x40], 0x04
    Push(c, 0x0u);  // 0053A5EE push 0x00
    Push(c, 0x0u);  // 0053A5F0 push 0x00
    Push(c, 0x0u);  // 0053A5F2 push 0x00
    c.ecx = c.esp + 0x18u;  // 0053A5F4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0053A5F8 push ecx
    Push(c, c.esi);  // 0053A5F9 push esi
    CallAt(c, R32(0x9221DCu), 0x0053A600);  // 0053A5FA call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0053A600 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0053A603 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.ebp);  // 0053A607 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x0053A610);  // 0053A60B call 0x0011D640
    c.eax = R32(0x921E04u);  // 0053A610 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0053A617 jz 0x0053A61E
        c.eax = c.eax + 0x4u;  // 0053A619 add eax, 0x04
        goto loc_0053A620;  // 0053A61C jmp 0x0053A620
    }
    c.eax = 0u;  // 0053A61E xor eax, eax
loc_0053A620:
    c.esi = R32(c.eax);  // 0053A620 mov esi, [eax]
    Push(c, 0x10u);  // 0053A622 push 0x10
    CallAt(c, R32(0x922928u), 0x0053A62A);  // 0053A624 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0053A62A add esp, 0x04
    ua = c.eax;
    c.edi = 0x1A9BF0u;  // 0053A62F mov edi, 0x1A9BF0
    if (ua != 0) {  // 0053A634 jz 0x0053A64B
        W32(c.eax, 0x7F4A1Cu);  // 0053A636 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 0053A63C mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0053A63F mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xB8u);  // 0053A642 mov dword ptr [eax+0x0C], 0xB8
        goto loc_0053A64D;  // 0053A649 jmp 0x0053A64D
    }
    c.eax = 0u;  // 0053A64B xor eax, eax
loc_0053A64D:
    Push(c, 0x0u);  // 0053A64D push 0x00
    Push(c, c.eax);  // 0053A64F push eax
    Push(c, c.esi);  // 0053A650 push esi
    Push(c, 0x0u);  // 0053A651 push 0x00
    Push(c, 0x0u);  // 0053A653 push 0x00
    Push(c, 0x0u);  // 0053A655 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053A65D);  // 0053A657 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0053A65D mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0053A662 add esp, 0x18
    if (c.eax != 0) {  // 0053A667 jz 0x0053A66E
        c.eax = c.eax + 0x4u;  // 0053A669 add eax, 0x04
        goto loc_0053A670;  // 0053A66C jmp 0x0053A670
    }
    c.eax = 0u;  // 0053A66E xor eax, eax
loc_0053A670:
    c.esi = R32(c.eax);  // 0053A670 mov esi, [eax]
    Push(c, 0x10u);  // 0053A672 push 0x10
    CallAt(c, R32(0x922928u), 0x0053A67A);  // 0053A674 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0053A67A add esp, 0x04
    if (c.eax != 0) {  // 0053A67F jz 0x0053A696
        W32(c.eax, 0x7F4A1Cu);  // 0053A681 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 0053A687 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0053A68A mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xB9u);  // 0053A68D mov dword ptr [eax+0x0C], 0xB9
        goto loc_0053A698;  // 0053A694 jmp 0x0053A698
    }
    c.eax = 0u;  // 0053A696 xor eax, eax
loc_0053A698:
    Push(c, 0x0u);  // 0053A698 push 0x00
    Push(c, c.eax);  // 0053A69A push eax
    Push(c, c.esi);  // 0053A69B push esi
    Push(c, 0x0u);  // 0053A69C push 0x00
    Push(c, 0x0u);  // 0053A69E push 0x00
    Push(c, 0x0u);  // 0053A6A0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053A6A8);  // 0053A6A2 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0053A6A8 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0053A6AD add esp, 0x18
    if (c.eax != 0) {  // 0053A6B2 jz 0x0053A6B9
        c.eax = c.eax + 0x4u;  // 0053A6B4 add eax, 0x04
        goto loc_0053A6BB;  // 0053A6B7 jmp 0x0053A6BB
    }
    c.eax = 0u;  // 0053A6B9 xor eax, eax
loc_0053A6BB:
    c.esi = R32(c.eax);  // 0053A6BB mov esi, [eax]
    Push(c, 0x10u);  // 0053A6BD push 0x10
    CallAt(c, R32(0x922928u), 0x0053A6C5);  // 0053A6BF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0053A6C5 add esp, 0x04
    if (c.eax != 0) {  // 0053A6CA jz 0x0053A6E1
        W32(c.eax, 0x7F4A1Cu);  // 0053A6CC mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 0053A6D2 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0053A6D5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xBAu);  // 0053A6D8 mov dword ptr [eax+0x0C], 0xBA
        goto loc_0053A6E3;  // 0053A6DF jmp 0x0053A6E3
    }
    c.eax = 0u;  // 0053A6E1 xor eax, eax
loc_0053A6E3:
    Push(c, 0x0u);  // 0053A6E3 push 0x00
    Push(c, c.eax);  // 0053A6E5 push eax
    Push(c, c.esi);  // 0053A6E6 push esi
    Push(c, 0x0u);  // 0053A6E7 push 0x00
    Push(c, 0x0u);  // 0053A6E9 push 0x00
    Push(c, 0x0u);  // 0053A6EB push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053A6F3);  // 0053A6ED call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0053A6F3 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0053A6F8 add esp, 0x18
    if (c.eax != 0) {  // 0053A6FD jz 0x0053A704
        c.eax = c.eax + 0x4u;  // 0053A6FF add eax, 0x04
        goto loc_0053A706;  // 0053A702 jmp 0x0053A706
    }
    c.eax = 0u;  // 0053A704 xor eax, eax
loc_0053A706:
    c.esi = R32(c.eax);  // 0053A706 mov esi, [eax]
    Push(c, 0x10u);  // 0053A708 push 0x10
    CallAt(c, R32(0x922928u), 0x0053A710);  // 0053A70A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0053A710 add esp, 0x04
    if (c.eax != 0) {  // 0053A715 jz 0x0053A72C
        W32(c.eax, 0x7F4A1Cu);  // 0053A717 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 0053A71D mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0053A720 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xBBu);  // 0053A723 mov dword ptr [eax+0x0C], 0xBB
        goto loc_0053A72E;  // 0053A72A jmp 0x0053A72E
    }
    c.eax = 0u;  // 0053A72C xor eax, eax
loc_0053A72E:
    Push(c, 0x0u);  // 0053A72E push 0x00
    Push(c, c.eax);  // 0053A730 push eax
    Push(c, c.esi);  // 0053A731 push esi
    Push(c, 0x0u);  // 0053A732 push 0x00
    Push(c, 0x0u);  // 0053A734 push 0x00
    Push(c, 0x0u);  // 0053A736 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053A73E);  // 0053A738 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0053A73E mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0053A743 add esp, 0x18
    if (c.eax != 0) {  // 0053A748 jz 0x0053A74F
        c.eax = c.eax + 0x4u;  // 0053A74A add eax, 0x04
        goto loc_0053A751;  // 0053A74D jmp 0x0053A751
    }
    c.eax = 0u;  // 0053A74F xor eax, eax
loc_0053A751:
    c.esi = R32(c.eax);  // 0053A751 mov esi, [eax]
    Push(c, 0x10u);  // 0053A753 push 0x10
    CallAt(c, R32(0x922928u), 0x0053A75B);  // 0053A755 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0053A75B add esp, 0x04
    if (c.eax != 0) {  // 0053A760 jz 0x0053A777
        W32(c.eax, 0x7F4A1Cu);  // 0053A762 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 0053A768 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0053A76B mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xBCu);  // 0053A76E mov dword ptr [eax+0x0C], 0xBC
        goto loc_0053A779;  // 0053A775 jmp 0x0053A779
    }
    c.eax = 0u;  // 0053A777 xor eax, eax
loc_0053A779:
    Push(c, 0x0u);  // 0053A779 push 0x00
    Push(c, c.eax);  // 0053A77B push eax
    Push(c, c.esi);  // 0053A77C push esi
    Push(c, 0x0u);  // 0053A77D push 0x00
    Push(c, 0x0u);  // 0053A77F push 0x00
    Push(c, 0x0u);  // 0053A781 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053A789);  // 0053A783 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0053A789 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0053A78E add esp, 0x18
    if (c.eax != 0) {  // 0053A793 jz 0x0053A79A
        c.eax = c.eax + 0x4u;  // 0053A795 add eax, 0x04
        goto loc_0053A79C;  // 0053A798 jmp 0x0053A79C
    }
    c.eax = 0u;  // 0053A79A xor eax, eax
loc_0053A79C:
    c.esi = R32(c.eax);  // 0053A79C mov esi, [eax]
    Push(c, 0x10u);  // 0053A79E push 0x10
    CallAt(c, R32(0x922928u), 0x0053A7A6);  // 0053A7A0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0053A7A6 add esp, 0x04
    if (c.eax != 0) {  // 0053A7AB jz 0x0053A7C2
        W32(c.eax, 0x7F4A1Cu);  // 0053A7AD mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 0053A7B3 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0053A7B6 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xBFu);  // 0053A7B9 mov dword ptr [eax+0x0C], 0xBF
        goto loc_0053A7C4;  // 0053A7C0 jmp 0x0053A7C4
    }
    c.eax = 0u;  // 0053A7C2 xor eax, eax
loc_0053A7C4:
    Push(c, 0x0u);  // 0053A7C4 push 0x00
    Push(c, c.eax);  // 0053A7C6 push eax
    Push(c, c.esi);  // 0053A7C7 push esi
    Push(c, 0x0u);  // 0053A7C8 push 0x00
    Push(c, 0x0u);  // 0053A7CA push 0x00
    Push(c, 0x0u);  // 0053A7CC push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053A7D4);  // 0053A7CE call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0053A7D4 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0053A7D9 add esp, 0x18
    if (c.eax != 0) {  // 0053A7DE jz 0x0053A7E5
        c.eax = c.eax + 0x4u;  // 0053A7E0 add eax, 0x04
        goto loc_0053A7E7;  // 0053A7E3 jmp 0x0053A7E7
    }
    c.eax = 0u;  // 0053A7E5 xor eax, eax
loc_0053A7E7:
    c.esi = R32(c.eax);  // 0053A7E7 mov esi, [eax]
    Push(c, 0x10u);  // 0053A7E9 push 0x10
    CallAt(c, R32(0x922928u), 0x0053A7F1);  // 0053A7EB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0053A7F1 add esp, 0x04
    if (c.eax != 0) {  // 0053A7F6 jz 0x0053A80D
        W32(c.eax, 0x7F4A1Cu);  // 0053A7F8 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 0053A7FE mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0053A801 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xC0u);  // 0053A804 mov dword ptr [eax+0x0C], 0xC0
        goto loc_0053A80F;  // 0053A80B jmp 0x0053A80F
    }
    c.eax = 0u;  // 0053A80D xor eax, eax
loc_0053A80F:
    Push(c, 0x0u);  // 0053A80F push 0x00
    Push(c, c.eax);  // 0053A811 push eax
    Push(c, c.esi);  // 0053A812 push esi
    Push(c, 0x0u);  // 0053A813 push 0x00
    Push(c, 0x0u);  // 0053A815 push 0x00
    Push(c, 0x0u);  // 0053A817 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053A81F);  // 0053A819 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0053A81F mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0053A824 add esp, 0x18
    if (c.eax != 0) {  // 0053A829 jz 0x0053A830
        c.eax = c.eax + 0x4u;  // 0053A82B add eax, 0x04
        goto loc_0053A832;  // 0053A82E jmp 0x0053A832
    }
    c.eax = 0u;  // 0053A830 xor eax, eax
loc_0053A832:
    c.esi = R32(c.eax);  // 0053A832 mov esi, [eax]
    Push(c, 0x10u);  // 0053A834 push 0x10
    CallAt(c, R32(0x922928u), 0x0053A83C);  // 0053A836 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0053A83C add esp, 0x04
    if (c.eax != 0) {  // 0053A841 jz 0x0053A858
        W32(c.eax, 0x7F4A1Cu);  // 0053A843 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 0053A849 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0053A84C mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xC1u);  // 0053A84F mov dword ptr [eax+0x0C], 0xC1
        goto loc_0053A85A;  // 0053A856 jmp 0x0053A85A
    }
    c.eax = 0u;  // 0053A858 xor eax, eax
loc_0053A85A:
    Push(c, 0x0u);  // 0053A85A push 0x00
    Push(c, c.eax);  // 0053A85C push eax
    Push(c, c.esi);  // 0053A85D push esi
    Push(c, 0x0u);  // 0053A85E push 0x00
    Push(c, 0x0u);  // 0053A860 push 0x00
    Push(c, 0x0u);  // 0053A862 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053A86A);  // 0053A864 call [0x0092216C]
    c.edx = R32(c.esp + 0x28u);  // 0053A86A mov edx, [esp+0x28]
    Push(c, 0x0u);  // 0053A86E push 0x00
    Push(c, 0xF95C2FCFu);  // 0053A870 push 0xF95C2FCF
    Push(c, c.edx);  // 0053A875 push edx
    CallAt(c, R32(0x922A34u), 0x0053A87C);  // 0053A876 call [0x00922A34]
    c.eax = R32(0x921E04u);  // 0053A87C mov eax, [0x00921E04]
    c.esp = c.esp + 0x24u;  // 0053A881 add esp, 0x24
    if (c.eax != 0) {  // 0053A886 jz 0x0053A88D
        c.ecx = c.eax + 0x4u;  // 0053A888 lea ecx, [eax+0x04]
        goto loc_0053A88F;  // 0053A88B jmp 0x0053A88F
    }
    c.ecx = 0u;  // 0053A88D xor ecx, ecx
loc_0053A88F:
    c.eax = 0xF95C2FCFu;  // 0053A88F mov eax, 0xF95C2FCF
    Push(c, c.eax);  // 0053A894 push eax
    Push(c, c.ecx);  // 0053A895 push ecx
    c.ecx = R32(c.ecx);  // 0053A896 mov ecx, [ecx]
    c.eax = c.esp;  // 0053A898 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0053A89A mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0053A89E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0053A8A5);  // 0053A8A0 call 0x0011E570
    Push(c, 0x3F800000u);  // 0053A8A5 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0053A8AF);  // 0053A8AA call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0053A8AF mov eax, [0x00921E04]
    c.esp = c.esp + 0xCu;  // 0053A8B4 add esp, 0x0C
    if (c.eax != 0) {  // 0053A8B9 jz 0x0053A8C0
        c.eax = c.eax + 0x4u;  // 0053A8BB add eax, 0x04
        goto loc_0053A8C2;  // 0053A8BE jmp 0x0053A8C2
    }
    c.eax = 0u;  // 0053A8C0 xor eax, eax
loc_0053A8C2:
    c.edx = R32(c.eax);  // 0053A8C2 mov edx, [eax]
    Push(c, 0xD12D0826u);  // 0053A8C4 push 0xD12D0826
    Push(c, c.edx);  // 0053A8C9 push edx
    CallAt(c, R32(0x9221A4u), 0x0053A8D0);  // 0053A8CA call [0x009221A4]
    c.ecx = R32(c.esp + 0x40u);  // 0053A8D0 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x8u;  // 0053A8D4 add esp, 0x08
    c.edi = Pop(c);  // 0053A8D7 pop edi
    c.esi = Pop(c);  // 0053A8D8 pop esi
    W32(c.fs_base, c.ecx);  // 0053A8D9 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0053A8E0 pop ebp
    c.esp = c.esp + 0x38u;  // 0053A8E1 add esp, 0x38
    return Ret(c);  // 0053A8E4 ret
}

// BroLvl_kasserine_SetupSquad_WaitNotify_53EF70 (0053EF70): the texts sgt_hawkins_intro, finished spawning, pvt_denley_intro, pvt_bloomfield, pvt_kelly, ev02_buddy00, hawk, denley, bloom, kelly; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, DynArray_Resize, ScriptString_Copy; the script interface's 0x9221C4, 0x922520, 0x922C44, 0x92255C, 0x922928, 0x92216C, 0x9221A4; an SEH frame
void BroLvl_kasserine_SetupSquad_WaitNotify_53EF70(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0053EF70 push 0xFFFFFFFF
    Push(c, 0x34A486u);  // 0053EF72 push 0x34A486
    c.eax = R32(c.fs_base);  // 0053EF77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053EF7D push eax
    W32(c.fs_base, c.esp);  // 0053EF7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0053EF85 sub esp, 0x08
    Push(c, c.ebx);  // 0053EF88 push ebx
    Push(c, c.esi);  // 0053EF89 push esi
    Push(c, c.edi);  // 0053EF8A push edi
    Push(c, 0x803788u);  // 0053EF8B push 0x803788
    c.ecx = c.esp + 0x10u;  // 0053EF90 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0053EF99);  // 0053EF94 call 0x0011EB50
    Push(c, 0x0u);  // 0053EF99 push 0x00
    Push(c, 0x0u);  // 0053EF9B push 0x00
    Push(c, 0x0u);  // 0053EF9D push 0x00
    c.eax = c.esp + 0x18u;  // 0053EF9F lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0053EFA3 push 0xD786B4C
    Push(c, c.eax);  // 0053EFA8 push eax
    W32(c.esp + 0x30u, 0x0u);  // 0053EFA9 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x0053EFB7);  // 0053EFB1 call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 0053EFB7 mov ecx, [0x00921E04]
    W32(c.ecx + 0x890u, c.eax);  // 0053EFBD mov [ecx+0x890], eax
    c.esi = c.esi | 0xFFFFFFFFu;  // 0053EFC3 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0053EFC6 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0053EFC9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0053EFCD mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0053EFD6);  // 0053EFD1 call 0x0011D640
    c.edx = R32(0x921E04u);  // 0053EFD6 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 0053EFDC mov eax, [edx+0x890]
    Push(c, 0x0u);  // 0053EFE2 push 0x00
    Push(c, c.eax);  // 0053EFE4 push eax
    CallAt(c, R32(0x922520u), 0x0053EFEB);  // 0053EFE5 call [0x00922520]
    c.ecx = R32(0x921E04u);  // 0053EFEB mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0053EFF1 add esp, 0x08
    W32(c.ecx + 0x890u, c.eax);  // 0053EFF4 mov [ecx+0x890], eax
    c.edx = R32(0x921E04u);  // 0053EFFA mov edx, [0x00921E04]
    Push(c, 0x7F6000u);  // 0053F000 push 0x7F6000
    Push(c, c.ecx);  // 0053F005 push ecx
    c.ecx = R32(c.edx + 0x890u);  // 0053F006 mov ecx, [edx+0x890]
    c.eax = c.esp;  // 0053F00C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0053F00E mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0053F012 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0053F019);  // 0053F014 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0053F019 add esp, 0x08
    Push(c, 0x803774u);  // 0053F01C push 0x803774
    c.ecx = c.esp + 0x10u;  // 0053F021 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0053F02A);  // 0053F025 call 0x0011EB50
    Push(c, 0x0u);  // 0053F02A push 0x00
    Push(c, 0x0u);  // 0053F02C push 0x00
    Push(c, 0x0u);  // 0053F02E push 0x00
    c.edx = c.esp + 0x18u;  // 0053F030 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0053F034 push 0xD786B4C
    Push(c, c.edx);  // 0053F039 push edx
    W32(c.esp + 0x30u, 0x1u);  // 0053F03A mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221C4u), 0x0053F048);  // 0053F042 call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 0053F048 mov ecx, [0x00921E04]
    W32(c.ecx + 0x934u, c.eax);  // 0053F04E mov [ecx+0x934], eax
    c.esp = c.esp + 0x14u;  // 0053F054 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0053F057 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0053F05B mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0053F064);  // 0053F05F call 0x0011D640
    c.edx = R32(0x921E04u);  // 0053F064 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 0053F06A mov eax, [edx+0x934]
    Push(c, 0x0u);  // 0053F070 push 0x00
    Push(c, c.eax);  // 0053F072 push eax
    CallAt(c, R32(0x922520u), 0x0053F079);  // 0053F073 call [0x00922520]
    c.ecx = R32(0x921E04u);  // 0053F079 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0053F07F add esp, 0x08
    W32(c.ecx + 0x934u, c.eax);  // 0053F082 mov [ecx+0x934], eax
    c.edx = R32(0x921E04u);  // 0053F088 mov edx, [0x00921E04]
    Push(c, 0x7F6000u);  // 0053F08E push 0x7F6000
    Push(c, c.ecx);  // 0053F093 push ecx
    c.ecx = R32(c.edx + 0x934u);  // 0053F094 mov ecx, [edx+0x934]
    c.eax = c.esp;  // 0053F09A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0053F09C mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0053F0A0 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0053F0A7);  // 0053F0A2 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0053F0A7 add esp, 0x08
    Push(c, 0x802BD0u);  // 0053F0AA push 0x802BD0
    c.ecx = c.esp + 0x10u;  // 0053F0AF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0053F0B8);  // 0053F0B3 call 0x0011EB50
    Push(c, 0x0u);  // 0053F0B8 push 0x00
    W32(c.esp + 0x20u, 0x2u);  // 0053F0BA mov dword ptr [esp+0x20], 0x02
    Push(c, 0x0u);  // 0053F0C2 push 0x00
    Push(c, 0x0u);  // 0053F0C4 push 0x00
    c.edx = c.esp + 0x18u;  // 0053F0C6 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0053F0CA push 0xD786B4C
    Push(c, c.edx);  // 0053F0CF push edx
    CallAt(c, R32(0x9221C4u), 0x0053F0D6);  // 0053F0D0 call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 0053F0D6 mov ecx, [0x00921E04]
    W32(c.ecx + 0x860u, c.eax);  // 0053F0DC mov [ecx+0x860], eax
    c.esp = c.esp + 0x14u;  // 0053F0E2 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0053F0E5 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0053F0E9 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0053F0F2);  // 0053F0ED call 0x0011D640
    c.edx = R32(0x921E04u);  // 0053F0F2 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 0053F0F8 mov eax, [edx+0x860]
    Push(c, 0x0u);  // 0053F0FE push 0x00
    Push(c, c.eax);  // 0053F100 push eax
    CallAt(c, R32(0x922520u), 0x0053F107);  // 0053F101 call [0x00922520]
    c.ecx = R32(0x921E04u);  // 0053F107 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0053F10D add esp, 0x08
    W32(c.ecx + 0x860u, c.eax);  // 0053F110 mov [ecx+0x860], eax
    c.edx = R32(0x921E04u);  // 0053F116 mov edx, [0x00921E04]
    Push(c, 0x7F6000u);  // 0053F11C push 0x7F6000
    Push(c, c.ecx);  // 0053F121 push ecx
    c.ecx = R32(c.edx + 0x860u);  // 0053F122 mov ecx, [edx+0x860]
    c.eax = c.esp;  // 0053F128 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0053F12A mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0053F12E mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0053F135);  // 0053F130 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0053F135 add esp, 0x08
    Push(c, 0x803768u);  // 0053F138 push 0x803768
    c.ecx = c.esp + 0x10u;  // 0053F13D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0053F146);  // 0053F141 call 0x0011EB50
    Push(c, 0x0u);  // 0053F146 push 0x00
    Push(c, 0x0u);  // 0053F148 push 0x00
    Push(c, 0x0u);  // 0053F14A push 0x00
    c.edx = c.esp + 0x18u;  // 0053F14C lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0053F150 push 0xD786B4C
    Push(c, c.edx);  // 0053F155 push edx
    W32(c.esp + 0x30u, 0x3u);  // 0053F156 mov dword ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221C4u), 0x0053F164);  // 0053F15E call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 0053F164 mov ecx, [0x00921E04]
    W32(c.ecx + 0x848u, c.eax);  // 0053F16A mov [ecx+0x848], eax
    c.esp = c.esp + 0x14u;  // 0053F170 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0053F173 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0053F177 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0053F180);  // 0053F17B call 0x0011D640
    c.edx = R32(0x921E04u);  // 0053F180 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x848u);  // 0053F186 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 0053F18C push 0x00
    Push(c, c.eax);  // 0053F18E push eax
    CallAt(c, R32(0x922520u), 0x0053F195);  // 0053F18F call [0x00922520]
    c.ecx = R32(0x921E04u);  // 0053F195 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0053F19B add esp, 0x08
    W32(c.ecx + 0x848u, c.eax);  // 0053F19E mov [ecx+0x848], eax
    c.edx = R32(0x921E04u);  // 0053F1A4 mov edx, [0x00921E04]
    Push(c, 0x7F6000u);  // 0053F1AA push 0x7F6000
    Push(c, c.ecx);  // 0053F1AF push ecx
    c.ecx = R32(c.edx + 0x848u);  // 0053F1B0 mov ecx, [edx+0x848]
    c.eax = c.esp;  // 0053F1B6 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0053F1B8 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0053F1BC mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0053F1C3);  // 0053F1BE call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0053F1C3 add esp, 0x08
    Push(c, 0x803758u);  // 0053F1C6 push 0x803758
    c.ecx = c.esp + 0x10u;  // 0053F1CB lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0053F1D4);  // 0053F1CF call 0x0011EB50
    Push(c, 0x0u);  // 0053F1D4 push 0x00
    Push(c, 0x0u);  // 0053F1D6 push 0x00
    Push(c, 0x0u);  // 0053F1D8 push 0x00
    c.edx = c.esp + 0x18u;  // 0053F1DA lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0053F1DE push 0xD786B4C
    Push(c, c.edx);  // 0053F1E3 push edx
    W32(c.esp + 0x30u, 0x4u);  // 0053F1E4 mov dword ptr [esp+0x30], 0x04
    CallAt(c, R32(0x9221C4u), 0x0053F1F2);  // 0053F1EC call [0x009221C4]
    c.edi = R32(0x921E04u);  // 0053F1F2 mov edi, [0x00921E04]
    c.edi = c.edi + 0x884u;  // 0053F1F8 add edi, 0x884
    c.ebx = c.eax;  // 0053F1FE mov ebx, eax
    c.eax = R32(c.edi + 0x8u);  // 0053F200 mov eax, [edi+0x08]
    c.esp = c.esp + 0x14u;  // 0053F203 add esp, 0x14
    if (int32_t(c.eax) == 0) {  // 0053F208 jnbe 0x0053F215
        Push(c, 0x4u);  // 0053F20A push 0x04
        Push(c, 0x1u);  // 0053F20C push 0x01
        c.ecx = c.edi;  // 0053F20E mov ecx, edi
        CallAt(c, 0x00015A90, 0x0053F215);  // 0053F210 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 0053F215 mov edi, [edi]
    c.ecx = c.esp + 0xCu;  // 0053F217 lea ecx, [esp+0x0C]
    W32(c.edi, c.ebx);  // 0053F21B mov [edi], ebx
    W32(c.esp + 0x1Cu, c.esi);  // 0053F21D mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0053F226);  // 0053F221 call 0x0011D640
    c.edi = R32(0x921E04u);  // 0053F226 mov edi, [0x00921E04]
    c.eax = R32(c.edi + 0x88Cu);  // 0053F22C mov eax, [edi+0x88C]
    c.edi = c.edi + 0x884u;  // 0053F232 add edi, 0x884
    if (int32_t(c.eax) == 0) {  // 0053F23A jnbe 0x0053F247
        Push(c, 0x4u);  // 0053F23C push 0x04
        Push(c, 0x1u);  // 0053F23E push 0x01
        c.ecx = c.edi;  // 0053F240 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0053F247);  // 0053F242 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 0053F247 mov edi, [edi]
    c.eax = R32(c.edi);  // 0053F249 mov eax, [edi]
    Push(c, 0x0u);  // 0053F24B push 0x00
    Push(c, c.eax);  // 0053F24D push eax
    CallAt(c, R32(0x922520u), 0x0053F254);  // 0053F24E call [0x00922520]
    c.edi = R32(0x921E04u);  // 0053F254 mov edi, [0x00921E04]
    c.edi = c.edi + 0x884u;  // 0053F25A add edi, 0x884
    c.ebx = c.eax;  // 0053F260 mov ebx, eax
    c.eax = R32(c.edi + 0x8u);  // 0053F262 mov eax, [edi+0x08]
    c.esp = c.esp + 0x8u;  // 0053F265 add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 0053F26A jnbe 0x0053F277
        Push(c, 0x4u);  // 0053F26C push 0x04
        Push(c, 0x1u);  // 0053F26E push 0x01
        c.ecx = c.edi;  // 0053F270 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0053F277);  // 0053F272 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 0053F277 mov edi, [edi]
    W32(c.edi, c.ebx);  // 0053F279 mov [edi], ebx
    c.edi = R32(0x921E04u);  // 0053F27B mov edi, [0x00921E04]
    c.eax = R32(c.edi + 0x88Cu);  // 0053F281 mov eax, [edi+0x88C]
    c.edi = c.edi + 0x884u;  // 0053F287 add edi, 0x884
    if (int32_t(c.eax) == 0) {  // 0053F28F jnbe 0x0053F29C
        Push(c, 0x4u);  // 0053F291 push 0x04
        Push(c, 0x1u);  // 0053F293 push 0x01
        c.ecx = c.edi;  // 0053F295 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0053F29C);  // 0053F297 call 0x00015A90
    }
    c.ecx = R32(c.edi);  // 0053F29C mov ecx, [edi]
    Push(c, 0x7F6000u);  // 0053F29E push 0x7F6000
    Push(c, c.ecx);  // 0053F2A3 push ecx
    c.ecx = R32(c.ecx);  // 0053F2A4 mov ecx, [ecx]
    c.eax = c.esp;  // 0053F2A6 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0053F2A8 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0053F2AC mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0053F2B3);  // 0053F2AE call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0053F2B3 add esp, 0x08
    Push(c, 0x803750u);  // 0053F2B6 push 0x803750
    c.ecx = c.esp + 0x10u;  // 0053F2BB lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0053F2C4);  // 0053F2BF call 0x0011EB50
    c.edi = R32(0x921E04u);  // 0053F2C4 mov edi, [0x00921E04]
    Push(c, c.ecx);  // 0053F2CA push ecx
    c.edx = c.esp + 0x10u;  // 0053F2CB lea edx, [esp+0x10]
    c.ecx = c.esp;  // 0053F2CF mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0053F2D1 mov [esp+0x14], esp
    Push(c, c.edx);  // 0053F2D5 push edx
    W32(c.esp + 0x24u, 0x5u);  // 0053F2D6 mov dword ptr [esp+0x24], 0x05
    c.edi = c.edi + 0x890u;  // 0053F2DE add edi, 0x890
    CallAt(c, 0x0011D5E0, 0x0053F2E9);  // 0053F2E4 call 0x0011D5E0
    c.eax = R32(c.edi);  // 0053F2E9 mov eax, [edi]
    Push(c, c.eax);  // 0053F2EB push eax
    CallAt(c, R32(0x922C44u), 0x0053F2F2);  // 0053F2EC call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0053F2F2 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0053F2F5 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0053F2F9 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0053F302);  // 0053F2FD call 0x0011D640
    Push(c, 0x7F96C0u);  // 0053F302 push 0x7F96C0
    c.ecx = c.esp + 0x10u;  // 0053F307 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0053F310);  // 0053F30B call 0x0011EB50
    c.edi = R32(0x921E04u);  // 0053F310 mov edi, [0x00921E04]
    Push(c, c.ecx);  // 0053F316 push ecx
    c.edx = c.esp + 0x10u;  // 0053F317 lea edx, [esp+0x10]
    c.ecx = c.esp;  // 0053F31B mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0053F31D mov [esp+0x14], esp
    Push(c, c.edx);  // 0053F321 push edx
    W32(c.esp + 0x24u, 0x6u);  // 0053F322 mov dword ptr [esp+0x24], 0x06
    c.edi = c.edi + 0x934u;  // 0053F32A add edi, 0x934
    CallAt(c, 0x0011D5E0, 0x0053F335);  // 0053F330 call 0x0011D5E0
    c.eax = R32(c.edi);  // 0053F335 mov eax, [edi]
    Push(c, c.eax);  // 0053F337 push eax
    CallAt(c, R32(0x922C44u), 0x0053F33E);  // 0053F338 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0053F33E add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0053F341 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0053F345 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0053F34E);  // 0053F349 call 0x0011D640
    Push(c, 0x803748u);  // 0053F34E push 0x803748
    c.ecx = c.esp + 0x10u;  // 0053F353 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0053F35C);  // 0053F357 call 0x0011EB50
    c.edi = R32(0x921E04u);  // 0053F35C mov edi, [0x00921E04]
    Push(c, c.ecx);  // 0053F362 push ecx
    c.edx = c.esp + 0x10u;  // 0053F363 lea edx, [esp+0x10]
    c.ecx = c.esp;  // 0053F367 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0053F369 mov [esp+0x14], esp
    Push(c, c.edx);  // 0053F36D push edx
    W32(c.esp + 0x24u, 0x7u);  // 0053F36E mov dword ptr [esp+0x24], 0x07
    c.edi = c.edi + 0x860u;  // 0053F376 add edi, 0x860
    CallAt(c, 0x0011D5E0, 0x0053F381);  // 0053F37C call 0x0011D5E0
    c.eax = R32(c.edi);  // 0053F381 mov eax, [edi]
    Push(c, c.eax);  // 0053F383 push eax
    CallAt(c, R32(0x922C44u), 0x0053F38A);  // 0053F384 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0053F38A add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0053F38D lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0053F391 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0053F39A);  // 0053F395 call 0x0011D640
    Push(c, 0x7F6024u);  // 0053F39A push 0x7F6024
    c.ecx = c.esp + 0x10u;  // 0053F39F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0053F3A8);  // 0053F3A3 call 0x0011EB50
    c.edi = R32(0x921E04u);  // 0053F3A8 mov edi, [0x00921E04]
    Push(c, c.ecx);  // 0053F3AE push ecx
    c.edx = c.esp + 0x10u;  // 0053F3AF lea edx, [esp+0x10]
    c.ecx = c.esp;  // 0053F3B3 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0053F3B5 mov [esp+0x14], esp
    W32(c.esp + 0x20u, 0x8u);  // 0053F3B9 mov dword ptr [esp+0x20], 0x08
    c.edi = c.edi + 0x848u;  // 0053F3C1 add edi, 0x848
    Push(c, c.edx);  // 0053F3C7 push edx
    CallAt(c, 0x0011D5E0, 0x0053F3CD);  // 0053F3C8 call 0x0011D5E0
    c.eax = R32(c.edi);  // 0053F3CD mov eax, [edi]
    Push(c, c.eax);  // 0053F3CF push eax
    CallAt(c, R32(0x922C44u), 0x0053F3D6);  // 0053F3D0 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0053F3D6 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0053F3D9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0053F3DD mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0053F3E6);  // 0053F3E1 call 0x0011D640
    c.ecx = R32(0x921E04u);  // 0053F3E6 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x890u);  // 0053F3EC mov edx, [ecx+0x890]
    Push(c, 0x0u);  // 0053F3F2 push 0x00
    Push(c, c.edx);  // 0053F3F4 push edx
    CallAt(c, R32(0x92255Cu), 0x0053F3FB);  // 0053F3F5 call [0x0092255C]
    c.eax = R32(0x921E04u);  // 0053F3FB mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x934u);  // 0053F400 mov ecx, [eax+0x934]
    Push(c, 0x0u);  // 0053F406 push 0x00
    Push(c, c.ecx);  // 0053F408 push ecx
    CallAt(c, R32(0x92255Cu), 0x0053F40F);  // 0053F409 call [0x0092255C]
    c.edx = R32(0x921E04u);  // 0053F40F mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 0053F415 mov eax, [edx+0x860]
    Push(c, 0x0u);  // 0053F41B push 0x00
    Push(c, c.eax);  // 0053F41D push eax
    CallAt(c, R32(0x92255Cu), 0x0053F424);  // 0053F41E call [0x0092255C]
    c.ecx = R32(0x921E04u);  // 0053F424 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x848u);  // 0053F42A mov edx, [ecx+0x848]
    Push(c, 0x0u);  // 0053F430 push 0x00
    Push(c, c.edx);  // 0053F432 push edx
    CallAt(c, R32(0x92255Cu), 0x0053F439);  // 0053F433 call [0x0092255C]
    c.eax = R32(0x921E04u);  // 0053F439 mov eax, [0x00921E04]
    c.esi = R32(c.eax + 0x890u);  // 0053F43E mov esi, [eax+0x890]
    Push(c, 0xCu);  // 0053F444 push 0x0C
    CallAt(c, R32(0x922928u), 0x0053F44C);  // 0053F446 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 0053F44C add esp, 0x24
    ua = c.eax;
    c.edi = 0x533F70u;  // 0053F451 mov edi, 0x533F70
    if (ua != 0) {  // 0053F456 jz 0x0053F466
        W32(c.eax, 0x7F5BA0u);  // 0053F458 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 0053F45E mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0053F461 mov [eax+0x08], esi
        goto loc_0053F468;  // 0053F464 jmp 0x0053F468
    }
    c.eax = 0u;  // 0053F466 xor eax, eax
loc_0053F468:
    Push(c, 0x0u);  // 0053F468 push 0x00
    Push(c, c.eax);  // 0053F46A push eax
    Push(c, c.esi);  // 0053F46B push esi
    Push(c, 0x0u);  // 0053F46C push 0x00
    Push(c, 0x0u);  // 0053F46E push 0x00
    Push(c, 0x0u);  // 0053F470 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053F478);  // 0053F472 call [0x0092216C]
    c.ecx = R32(0x921E04u);  // 0053F478 mov ecx, [0x00921E04]
    c.esi = R32(c.ecx + 0x934u);  // 0053F47E mov esi, [ecx+0x934]
    Push(c, 0xCu);  // 0053F484 push 0x0C
    CallAt(c, R32(0x922928u), 0x0053F48C);  // 0053F486 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0053F48C add esp, 0x1C
    if (c.eax != 0) {  // 0053F491 jz 0x0053F4A1
        W32(c.eax, 0x7F5BA0u);  // 0053F493 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 0053F499 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0053F49C mov [eax+0x08], esi
        goto loc_0053F4A3;  // 0053F49F jmp 0x0053F4A3
    }
    c.eax = 0u;  // 0053F4A1 xor eax, eax
loc_0053F4A3:
    Push(c, 0x0u);  // 0053F4A3 push 0x00
    Push(c, c.eax);  // 0053F4A5 push eax
    Push(c, c.esi);  // 0053F4A6 push esi
    Push(c, 0x0u);  // 0053F4A7 push 0x00
    Push(c, 0x0u);  // 0053F4A9 push 0x00
    Push(c, 0x0u);  // 0053F4AB push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053F4B3);  // 0053F4AD call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0053F4B3 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0053F4B8 add esp, 0x18
    if (c.eax != 0) {  // 0053F4BD jz 0x0053F4C4
        c.eax = c.eax + 0x4u;  // 0053F4BF add eax, 0x04
        goto loc_0053F4C6;  // 0053F4C2 jmp 0x0053F4C6
    }
    c.eax = 0u;  // 0053F4C4 xor eax, eax
loc_0053F4C6:
    c.edx = R32(c.eax);  // 0053F4C6 mov edx, [eax]
    Push(c, 0x5BD86D7Cu);  // 0053F4C8 push 0x5BD86D7C
    Push(c, c.edx);  // 0053F4CD push edx
    CallAt(c, R32(0x9221A4u), 0x0053F4D4);  // 0053F4CE call [0x009221A4]
    c.ecx = R32(c.esp + 0x1Cu);  // 0053F4D4 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 0053F4D8 add esp, 0x08
    c.edi = Pop(c);  // 0053F4DB pop edi
    c.esi = Pop(c);  // 0053F4DC pop esi
    W32(c.fs_base, c.ecx);  // 0053F4DD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0053F4E4 pop ebx
    c.esp = c.esp + 0x14u;  // 0053F4E5 add esp, 0x14
    return Ret(c);  // 0053F4E8 ret
}

// BroLvl_kasserine_WaitLoop_5489CD (005489CD): a piece of FUN_00548590 (+0x43D); the texts ev03_create_buddies, sgt_hawkins, finished spawning, pvt_denley_for_ev03, ev03_medic, ev03_wounded_at_start, wounded_soldier, ev03_medic_and_wounded_node, ev03_medic_hes_dead_jim, kass_woundedA_short; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, Scr_WaitTill, ScrWait_NotifyName, BroLvl_kasserine_SpawnDroneModel, ScriptString_Copy, DynArray_Resize, Scr_HashName, Scr_StartThread_ent_arrent_hash_vec_vec_b_str_KASSRINE, Scr_Free; the script interface's 0x922B20, 0x9224A8, 0x9221C4, 0x922540, 0x9221A4, 0x922520, 0x92255C, 0x922CAC, 0x922CA4, 0x92254C, 0x922B90, 0x922928, 0x92216C, 0x922C44, 0x922BA0; a loop
void BroLvl_kasserine_WaitLoop_5489CD(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.ecx = c.ecx;  // 005489CD lea ecx, [ecx]
loc_005489D0:
    c.edx = R32(0x921E18u);  // 005489D0 mov edx, [0x00921E18]
    Push(c, c.edx);  // 005489D6 push edx
    c.eax = c.esp + 0x40u;  // 005489D7 lea eax, [esp+0x40]
    Push(c, c.eax);  // 005489DB push eax
    CallAt(c, R32(0x922B20u), 0x005489E2);  // 005489DC call [0x00922B20]
    c.ecx = R32(c.eax);  // 005489E2 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005489E4 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005489E7 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x803E4Cu));  // 005489EA movss xmm0, dword ptr [0x00803E4C]
    c.esp = c.esp + 0x8u;  // 005489F2 add esp, 0x08
    W32(c.esp + 0x24u, c.ecx);  // 005489F5 mov [esp+0x24], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x24u);
    W32(c.esp + 0x28u, c.edx);  // 005489FE mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 00548A02 mov [esp+0x2C], eax
    if (fa > fb) goto loc_00548A4F;  // 00548A06 jnbe 0x00548A4F
    c.ecx = R32(0x921E18u);  // 00548A08 mov ecx, [0x00921E18]
    Push(c, c.ecx);  // 00548A0E push ecx
    c.edx = c.esp + 0x4Cu;  // 00548A0F lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00548A13 push edx
    CallAt(c, R32(0x922B20u), 0x00548A1A);  // 00548A14 call [0x00922B20]
    c.edx = R32(c.eax + 0x4u);  // 00548A1A mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 00548A1D mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 00548A1F mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x803E48u));  // 00548A22 movss xmm0, dword ptr [0x00803E48]
    c.esp = c.esp + 0x8u;  // 00548A2A add esp, 0x08
    W32(c.esp + 0x34u, c.edx);  // 00548A2D mov [esp+0x34], edx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x34u);
    W32(c.esp + 0x30u, c.ecx);  // 00548A36 mov [esp+0x30], ecx
    W32(c.esp + 0x38u, c.eax);  // 00548A3A mov [esp+0x38], eax
    if (fa > fb) goto loc_00548A4F;  // 00548A3E jnbe 0x00548A4F
    Push(c, 0x3E800000u);  // 00548A40 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00548A4A);  // 00548A45 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00548A4A add esp, 0x04
    goto loc_005489D0;  // 00548A4D jmp 0x005489D0
loc_00548A4F:
    c.ecx = R32(0x921E04u);  // 00548A4F mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x900u);  // 00548A55 mov eax, [ecx+0x900]
    Push(c, c.eax);  // 00548A5B push eax
    CallAt(c, R32(0x9224A8u), 0x00548A62);  // 00548A5C call [0x009224A8]
    c.esp = c.esp + 0x4u;  // 00548A62 add esp, 0x04
    Push(c, 0x803E34u);  // 00548A65 push 0x803E34
    c.ecx = c.esp + 0x18u;  // 00548A6A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00548A73);  // 00548A6E call 0x0011EB50
    Push(c, c.ebx);  // 00548A73 push ebx
    Push(c, c.ebx);  // 00548A74 push ebx
    Push(c, c.ebx);  // 00548A75 push ebx
    c.edx = c.esp + 0x20u;  // 00548A76 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00548A7A push 0xD786B4C
    Push(c, c.edx);  // 00548A7F push edx
    W32(c.esp + 0x88u, 0x2u);  // 00548A80 mov dword ptr [esp+0x88], 0x02
    CallAt(c, R32(0x9221C4u), 0x00548A91);  // 00548A8B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00548A91 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00548A94 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00548A98 mov esi, eax
    W32(c.esp + 0x74u, c.edi);  // 00548A9A mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x00548AA3);  // 00548A9E call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00548AA3 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00548AA8 push eax
    Push(c, c.ecx);  // 00548AA9 push ecx
    c.eax = c.esp;  // 00548AAA mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00548AAC mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00548AB0 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00548AB7);  // 00548AB2 call 0x0011E570
    c.eax = R32(0x921E04u);  // 00548AB7 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x8D8u);  // 00548ABC mov eax, [eax+0x8D8]
    Push(c, c.eax);  // 00548AC2 push eax
    CallAt(c, R32(0x922540u), 0x00548AC9);  // 00548AC3 call [0x00922540]
    c.ecx = R32(0x921E04u);  // 00548AC9 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x990u);  // 00548ACF mov eax, [ecx+0x990]
    Push(c, c.eax);  // 00548AD5 push eax
    CallAt(c, R32(0x922540u), 0x00548ADC);  // 00548AD6 call [0x00922540]
    c.edx = R32(0x921E04u);  // 00548ADC mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x8E0u);  // 00548AE2 mov eax, [edx+0x8E0]
    Push(c, c.eax);  // 00548AE8 push eax
    CallAt(c, R32(0x922540u), 0x00548AEF);  // 00548AE9 call [0x00922540]
    c.eax = R32(0x921E04u);  // 00548AEF mov eax, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 00548AF4 add esp, 0x14
    if (c.eax != c.ebx) {  // 00548AF9 jz 0x00548B00
        c.eax = c.eax + 0x4u;  // 00548AFB add eax, 0x04
        goto loc_00548B02;  // 00548AFE jmp 0x00548B02
    }
    c.eax = 0u;  // 00548B00 xor eax, eax
loc_00548B02:
    c.eax = R32(c.eax);  // 00548B02 mov eax, [eax]
    Push(c, 0x57A1ECB3u);  // 00548B04 push 0x57A1ECB3
    Push(c, c.eax);  // 00548B09 push eax
    CallAt(c, R32(0x9221A4u), 0x00548B10);  // 00548B0A call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00548B10 add esp, 0x08
    Push(c, 0x803E28u);  // 00548B13 push 0x803E28
    c.ecx = c.esp + 0x18u;  // 00548B18 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00548B21);  // 00548B1C call 0x0011EB50
    Push(c, c.ebx);  // 00548B21 push ebx
    Push(c, c.ebx);  // 00548B22 push ebx
    Push(c, c.ebx);  // 00548B23 push ebx
    c.eax = c.esp + 0x20u;  // 00548B24 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00548B28 push 0xD786B4C
    Push(c, c.eax);  // 00548B2D push eax
    W32(c.esp + 0x88u, 0x3u);  // 00548B2E mov dword ptr [esp+0x88], 0x03
    CallAt(c, R32(0x9221C4u), 0x00548B3F);  // 00548B39 call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 00548B3F mov ecx, [0x00921E04]
    W32(c.ecx + 0x890u, c.eax);  // 00548B45 mov [ecx+0x890], eax
    c.esp = c.esp + 0x14u;  // 00548B4B add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00548B4E lea ecx, [esp+0x14]
    W32(c.esp + 0x74u, c.edi);  // 00548B52 mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x00548B5B);  // 00548B56 call 0x0011D640
    c.edx = R32(0x921E04u);  // 00548B5B mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 00548B61 mov eax, [edx+0x890]
    Push(c, c.ebx);  // 00548B67 push ebx
    Push(c, c.eax);  // 00548B68 push eax
    CallAt(c, R32(0x922520u), 0x00548B6F);  // 00548B69 call [0x00922520]
    c.ecx = R32(0x921E04u);  // 00548B6F mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00548B75 add esp, 0x08
    W32(c.ecx + 0x890u, c.eax);  // 00548B78 mov [ecx+0x890], eax
    c.edx = R32(0x921E04u);  // 00548B7E mov edx, [0x00921E04]
    Push(c, 0x7F6000u);  // 00548B84 push 0x7F6000
    Push(c, c.ecx);  // 00548B89 push ecx
    c.ecx = R32(c.edx + 0x890u);  // 00548B8A mov ecx, [edx+0x890]
    c.eax = c.esp;  // 00548B90 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00548B92 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00548B96 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00548B9D);  // 00548B98 call 0x0011E750
    c.edx = R32(0x921E04u);  // 00548B9D mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 00548BA3 mov eax, [edx+0x890]
    Push(c, c.ebx);  // 00548BA9 push ebx
    Push(c, c.eax);  // 00548BAA push eax
    CallAt(c, R32(0x92255Cu), 0x00548BB1);  // 00548BAB call [0x0092255C]
    c.eax = R32(0x921E04u);  // 00548BB1 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x890u);  // 00548BB6 mov ecx, [eax+0x890]
    Push(c, c.ebx);  // 00548BBC push ebx
    Push(c, c.ecx);  // 00548BBD push ecx
    CallAt(c, R32(0x922CACu), 0x00548BC4);  // 00548BBE call [0x00922CAC]
    c.edx = R32(0x921E04u);  // 00548BC4 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 00548BCA mov eax, [edx+0x890]
    Push(c, c.edi);  // 00548BD0 push edi
    Push(c, c.eax);  // 00548BD1 push eax
    CallAt(c, R32(0x922CA4u), 0x00548BD8);  // 00548BD2 call [0x00922CA4]
    c.eax = R32(0x921E04u);  // 00548BD8 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x88Cu);  // 00548BDD mov ecx, [eax+0x88C]
    c.eax = c.eax + 0x88Cu;  // 00548BE3 add eax, 0x88C
    c.esp = c.esp + 0x20u;  // 00548BE8 add esp, 0x20
    if (c.ecx == c.ebx) goto loc_00548BFD;  // 00548BED jz 0x00548BFD
loc_00548BF0:
    c.ecx = R32(c.eax);  // 00548BF0 mov ecx, [eax]
    if (c.ecx != c.ebx) {  // 00548BF4 jz 0x00548BF9
        c.ecx = c.ecx - 1u;  // 00548BF6 dec ecx
        W32(c.eax, c.ecx);  // 00548BF7 mov [eax], ecx
    }
    if (R32(c.eax) != c.ebx) goto loc_00548BF0;  // 00548BFB jnz 0x00548BF0
loc_00548BFD:
    Push(c, 0x802BBCu);  // 00548BFD push 0x802BBC
    c.ecx = c.esp + 0x18u;  // 00548C02 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00548C0B);  // 00548C06 call 0x0011EB50
    Push(c, c.ebx);  // 00548C0B push ebx
    Push(c, c.ebx);  // 00548C0C push ebx
    Push(c, c.ebx);  // 00548C0D push ebx
    c.ecx = c.esp + 0x20u;  // 00548C0E lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00548C12 push 0xD786B4C
    Push(c, c.ecx);  // 00548C17 push ecx
    W32(c.esp + 0x88u, 0x4u);  // 00548C18 mov dword ptr [esp+0x88], 0x04
    CallAt(c, R32(0x9221C4u), 0x00548C29);  // 00548C23 call [0x009221C4]
    c.edx = R32(0x921E04u);  // 00548C29 mov edx, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 00548C2F add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00548C32 lea ecx, [esp+0x14]
    W32(c.edx + 0x934u, c.eax);  // 00548C36 mov [edx+0x934], eax
    W32(c.esp + 0x74u, c.edi);  // 00548C3C mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x00548C45);  // 00548C40 call 0x0011D640
    c.eax = R32(0x921E04u);  // 00548C45 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x934u);  // 00548C4A mov eax, [eax+0x934]
    Push(c, c.ebx);  // 00548C50 push ebx
    Push(c, c.eax);  // 00548C51 push eax
    CallAt(c, R32(0x922520u), 0x00548C58);  // 00548C52 call [0x00922520]
    c.ecx = R32(0x921E04u);  // 00548C58 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00548C5E add esp, 0x08
    W32(c.ecx + 0x934u, c.eax);  // 00548C61 mov [ecx+0x934], eax
    c.edx = R32(0x921E04u);  // 00548C67 mov edx, [0x00921E04]
    Push(c, 0x7F6000u);  // 00548C6D push 0x7F6000
    Push(c, c.ecx);  // 00548C72 push ecx
    c.ecx = R32(c.edx + 0x934u);  // 00548C73 mov ecx, [edx+0x934]
    c.eax = c.esp;  // 00548C79 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00548C7B mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00548C7F mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00548C86);  // 00548C81 call 0x0011E750
    c.edx = R32(0x921E04u);  // 00548C86 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 00548C8C mov eax, [edx+0x934]
    Push(c, c.ebx);  // 00548C92 push ebx
    Push(c, c.eax);  // 00548C93 push eax
    CallAt(c, R32(0x922CACu), 0x00548C9A);  // 00548C94 call [0x00922CAC]
    c.ecx = R32(0x921E04u);  // 00548C9A mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x934u);  // 00548CA0 mov edx, [ecx+0x934]
    Push(c, 0xFFFFFFFEu);  // 00548CA6 push 0xFFFFFFFE
    Push(c, c.edx);  // 00548CA8 push edx
    CallAt(c, R32(0x922CA4u), 0x00548CAF);  // 00548CA9 call [0x00922CA4]
    c.eax = R32(0x921E04u);  // 00548CAF mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x934u);  // 00548CB4 mov eax, [eax+0x934]
    Push(c, c.ebx);  // 00548CBA push ebx
    Push(c, c.eax);  // 00548CBB push eax
    CallAt(c, R32(0x92255Cu), 0x00548CC2);  // 00548CBC call [0x0092255C]
    c.esp = c.esp + 0x20u;  // 00548CC2 add esp, 0x20
    Push(c, 0x803E1Cu);  // 00548CC5 push 0x803E1C
    c.ecx = c.esp + 0x18u;  // 00548CCA lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00548CD3);  // 00548CCE call 0x0011EB50
    Push(c, c.ebx);  // 00548CD3 push ebx
    Push(c, c.ebx);  // 00548CD4 push ebx
    Push(c, c.ebx);  // 00548CD5 push ebx
    c.ecx = c.esp + 0x20u;  // 00548CD6 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00548CDA push 0xD786B4C
    Push(c, c.ecx);  // 00548CDF push ecx
    W32(c.esp + 0x88u, 0x5u);  // 00548CE0 mov dword ptr [esp+0x88], 0x05
    CallAt(c, R32(0x9221C4u), 0x00548CF1);  // 00548CEB call [0x009221C4]
    c.edx = R32(0x921E04u);  // 00548CF1 mov edx, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 00548CF7 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00548CFA lea ecx, [esp+0x14]
    W32(c.edx + 0x994u, c.eax);  // 00548CFE mov [edx+0x994], eax
    W32(c.esp + 0x74u, c.edi);  // 00548D04 mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x00548D0D);  // 00548D08 call 0x0011D640
    c.eax = R32(0x921E04u);  // 00548D0D mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x994u);  // 00548D12 mov eax, [eax+0x994]
    Push(c, c.ebx);  // 00548D18 push ebx
    Push(c, c.eax);  // 00548D19 push eax
    CallAt(c, R32(0x922520u), 0x00548D20);  // 00548D1A call [0x00922520]
    c.ecx = R32(0x921E04u);  // 00548D20 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00548D26 add esp, 0x08
    Push(c, 0x7F6000u);  // 00548D29 push 0x7F6000
    Push(c, c.ecx);  // 00548D2E push ecx
    W32(c.ecx + 0x994u, c.eax);  // 00548D2F mov [ecx+0x994], eax
    c.edx = R32(0x921E04u);  // 00548D35 mov edx, [0x00921E04]
    W32(c.esp + 0x1Cu, c.esp);  // 00548D3B mov [esp+0x1C], esp
    c.eax = c.esp;  // 00548D3F mov eax, esp
    c.ecx = R32(c.edx + 0x994u);  // 00548D41 mov ecx, [edx+0x994]
    W32(c.eax, c.ecx);  // 00548D47 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00548D4E);  // 00548D49 call 0x0011E750
    c.edx = R32(0x921E04u);  // 00548D4E mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x994u);  // 00548D54 mov eax, [edx+0x994]
    Push(c, c.ebx);  // 00548D5A push ebx
    Push(c, c.eax);  // 00548D5B push eax
    CallAt(c, R32(0x92254Cu), 0x00548D62);  // 00548D5C call [0x0092254C]
    c.eax = R32(0x921E04u);  // 00548D62 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x994u);  // 00548D67 mov ecx, [eax+0x994]
    Push(c, c.ecx);  // 00548D6D push ecx
    CallAt(c, R32(0x922B90u), 0x00548D74);  // 00548D6E call [0x00922B90]
    c.edx = R32(0x921E04u);  // 00548D74 mov edx, [0x00921E04]
    LoadSS(c, 0, R32(0x83EB20u));  // 00548D7A movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.edx + 0x994u);  // 00548D82 mov esi, [edx+0x994]
    Push(c, 0x1Cu);  // 00548D88 push 0x1C
    c.ebp = c.eax;  // 00548D8A mov ebp, eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00548D8C movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922928u), 0x00548D98);  // 00548D92 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00548D98 add esp, 0x18
    if (c.eax != c.ebx) {  // 00548D9D jz 0x00548DC9
        c.ecx = R32(c.esp + 0x14u);  // 00548D9F mov ecx, [esp+0x14]
        W32(c.eax, 0x7F49F8u);  // 00548DA3 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 00548DA9 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.esi);  // 00548DB0 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x2710u);  // 00548DB3 mov dword ptr [eax+0x0C], 0x2710
        W32(c.eax + 0x10u, c.ecx);  // 00548DBA mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.ebp);  // 00548DBD mov [eax+0x14], ebp
        W32(c.eax + 0x18u, 0x1u);  // 00548DC0 mov dword ptr [eax+0x18], 0x01
        goto loc_00548DCB;  // 00548DC7 jmp 0x00548DCB
    }
    c.eax = 0u;  // 00548DC9 xor eax, eax
loc_00548DCB:
    Push(c, c.ebx);  // 00548DCB push ebx
    Push(c, c.eax);  // 00548DCC push eax
    Push(c, c.esi);  // 00548DCD push esi
    Push(c, c.ebx);  // 00548DCE push ebx
    Push(c, c.ebx);  // 00548DCF push ebx
    Push(c, c.ebx);  // 00548DD0 push ebx
    CallAt(c, R32(0x92216Cu), 0x00548DD7);  // 00548DD1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00548DD7 add esp, 0x18
    Push(c, 0x803E04u);  // 00548DDA push 0x803E04
    c.ecx = c.esp + 0x18u;  // 00548DDF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00548DE8);  // 00548DE3 call 0x0011EB50
    Push(c, c.ebx);  // 00548DE8 push ebx
    Push(c, c.ebx);  // 00548DE9 push ebx
    Push(c, c.ebx);  // 00548DEA push ebx
    c.edx = c.esp + 0x20u;  // 00548DEB lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00548DEF push 0xD786B4C
    Push(c, c.edx);  // 00548DF4 push edx
    W32(c.esp + 0x88u, 0x6u);  // 00548DF5 mov dword ptr [esp+0x88], 0x06
    CallAt(c, R32(0x9221C4u), 0x00548E06);  // 00548E00 call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 00548E06 mov ecx, [0x00921E04]
    W32(c.ecx + 0x8BCu, c.eax);  // 00548E0C mov [ecx+0x8BC], eax
    c.esp = c.esp + 0x14u;  // 00548E12 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00548E15 lea ecx, [esp+0x14]
    W32(c.esp + 0x74u, c.edi);  // 00548E19 mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x00548E22);  // 00548E1D call 0x0011D640
    Push(c, c.ecx);  // 00548E22 push ecx
    c.eax = c.esp;  // 00548E23 mov eax, esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 00548E25 mov byte ptr [eax], bl
    c.edx = R32(0x921E04u);  // 00548E27 mov edx, [0x00921E04]
    W32(c.esp + 0x18u, c.esp);  // 00548E2D mov [esp+0x18], esp
    Push(c, c.ecx);  // 00548E31 push ecx
    c.ecx = R32(c.edx + 0x8BCu);  // 00548E32 mov ecx, [edx+0x8BC]
    c.eax = c.esp;  // 00548E38 mov eax, esp
    c.edx = c.esp + 0x24u;  // 00548E3A lea edx, [esp+0x24]
    W32(c.esp + 0x1Cu, c.esp);  // 00548E3E mov [esp+0x1C], esp
    Push(c, c.edx);  // 00548E42 push edx
    W32(c.eax, c.ecx);  // 00548E43 mov [eax], ecx
    CallAt(c, 0x00532520, 0x00548E4A);  // 00548E45 call 0x00532520
    c.ecx = R32(0x921E04u);  // 00548E4A mov ecx, [0x00921E04]
    c.eax = R32(c.eax);  // 00548E50 mov eax, [eax]
    c.esp = c.esp + 0xCu;  // 00548E52 add esp, 0x0C
    W32(c.ecx + 0x8BCu, c.eax);  // 00548E55 mov [ecx+0x8BC], eax
    Push(c, 0x803E1Cu);  // 00548E5B push 0x803E1C
    c.ecx = c.esp + 0x18u;  // 00548E60 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00548E69);  // 00548E64 call 0x0011EB50
    c.esi = R32(0x921E04u);  // 00548E69 mov esi, [0x00921E04]
    Push(c, c.ecx);  // 00548E6F push ecx
    c.edx = c.esp + 0x18u;  // 00548E70 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 00548E74 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00548E76 mov [esp+0x20], esp
    Push(c, c.edx);  // 00548E7A push edx
    W32(c.esp + 0x7Cu, 0x7u);  // 00548E7B mov dword ptr [esp+0x7C], 0x07
    c.esi = c.esi + 0x994u;  // 00548E83 add esi, 0x994
    CallAt(c, 0x0011D5E0, 0x00548E8E);  // 00548E89 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00548E8E mov eax, [esi]
    Push(c, c.eax);  // 00548E90 push eax
    CallAt(c, R32(0x922C44u), 0x00548E97);  // 00548E91 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00548E97 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00548E9A lea ecx, [esp+0x14]
    W32(c.esp + 0x74u, c.edi);  // 00548E9E mov [esp+0x74], edi
    CallAt(c, 0x0011D640, 0x00548EA7);  // 00548EA2 call 0x0011D640
    Push(c, 0x803DF4u);  // 00548EA7 push 0x803DF4
    c.ecx = c.esp + 0x18u;  // 00548EAC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00548EB5);  // 00548EB0 call 0x0011EB50
    c.esi = R32(0x921E04u);  // 00548EB5 mov esi, [0x00921E04]
    Push(c, c.ecx);  // 00548EBB push ecx
    c.edx = c.esp + 0x18u;  // 00548EBC lea edx, [esp+0x18]
    c.ecx = c.esp;  // 00548EC0 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00548EC2 mov [esp+0x20], esp
    Push(c, c.edx);  // 00548EC6 push edx
    W32(c.esp + 0x7Cu, 0x8u);  // 00548EC7 mov dword ptr [esp+0x7C], 0x08
    c.esi = c.esi + 0x8BCu;  // 00548ECF add esi, 0x8BC
    CallAt(c, 0x0011D5E0, 0x00548EDA);  // 00548ED5 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00548EDA mov eax, [esi]
    Push(c, c.eax);  // 00548EDC push eax
    CallAt(c, R32(0x922C44u), 0x00548EE3);  // 00548EDD call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00548EE3 add esp, 0x08
    W32(c.esp + 0x74u, c.edi);  // 00548EE6 mov [esp+0x74], edi
    c.ecx = c.esp + 0x14u;  // 00548EEA lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x00548EF3);  // 00548EEE call 0x0011D640
    W32(c.esp + 0x24u, c.ebx);  // 00548EF3 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00548EF7 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00548EFB mov [esp+0x2C], ebx
    Push(c, 0x4u);  // 00548EFF push 0x04
    Push(c, 0x1u);  // 00548F01 push 0x01
    c.ecx = c.esp + 0x2Cu;  // 00548F03 lea ecx, [esp+0x2C]
    W32(c.esp + 0x7Cu, 0x9u);  // 00548F07 mov dword ptr [esp+0x7C], 0x09
    CallAt(c, 0x00015A90, 0x00548F14);  // 00548F0F call 0x00015A90
    c.ecx = R32(0x921E04u);  // 00548F14 mov ecx, [0x00921E04]
    ua = R32(c.esp + 0x2Cu); ub = 0x1u;
    c.edx = R32(c.ecx + 0x994u);  // 00548F1F mov edx, [ecx+0x994]
    c.esi = R32(c.esp + 0x24u);  // 00548F25 mov esi, [esp+0x24]
    W32(c.esi, c.edx);  // 00548F29 mov [esi], edx
    if (ua <= ub) {  // 00548F2B jnbe 0x00548F3E
        Push(c, 0x5u);  // 00548F2D push 0x05
        Push(c, 0x2u);  // 00548F2F push 0x02
        c.ecx = c.esp + 0x2Cu;  // 00548F31 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00548F3A);  // 00548F35 call 0x00015A90
        c.esi = R32(c.esp + 0x24u);  // 00548F3A mov esi, [esp+0x24]
    }
    c.eax = R32(0x921E04u);  // 00548F3E mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x8BCu);  // 00548F43 mov ecx, [eax+0x8BC]
    W32(c.esi + 0x4u, c.ecx);  // 00548F49 mov [esi+0x04], ecx
    Push(c, 0x803DD8u);  // 00548F4C push 0x803DD8
    c.ecx = c.esp + 0x18u;  // 00548F51 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00548F5A);  // 00548F55 call 0x0011EB50
    Push(c, c.ebx);  // 00548F5A push ebx
    Push(c, c.ebx);  // 00548F5B push ebx
    Push(c, c.ebx);  // 00548F5C push ebx
    c.edx = c.esp + 0x20u;  // 00548F5D lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00548F61 push 0xD786B4C
    Push(c, c.edx);  // 00548F66 push edx
    W8(c.esp + 0x88u, uint8_t(0xAu));  // 00548F67 mov byte ptr [esp+0x88], 0x0A
    CallAt(c, R32(0x9221C4u), 0x00548F75);  // 00548F6F call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 00548F75 mov ecx, [0x00921E04]
    W32(c.ecx + 0x8C8u, c.eax);  // 00548F7B mov [ecx+0x8C8], eax
    c.esp = c.esp + 0x14u;  // 00548F81 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00548F84 lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t(0x9u));  // 00548F88 mov byte ptr [esp+0x74], 0x09
    CallAt(c, 0x0011D640, 0x00548F92);  // 00548F8D call 0x0011D640
    c.eax = R32(0x921E04u);  // 00548F92 mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 00548F99 jz 0x00548FA4
        c.eax = c.eax + 0x4u;  // 00548F9B add eax, 0x04
        W32(c.esp + 0x14u, c.eax);  // 00548F9E mov [esp+0x14], eax
        goto loc_00548FA8;  // 00548FA2 jmp 0x00548FA8
    }
    W32(c.esp + 0x14u, c.ebx);  // 00548FA4 mov [esp+0x14], ebx
loc_00548FA8:
    Push(c, 0x803DC0u);  // 00548FA8 push 0x803DC0
    c.ecx = c.esp + 0x1Cu;  // 00548FAD lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00548FB6);  // 00548FB1 call 0x0011EB50
    c.ebp = c.eax;  // 00548FB6 mov ebp, eax
    c.edx = R32(0x921E04u);  // 00548FB8 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x8C8u);  // 00548FBE mov eax, [edx+0x8C8]
    Push(c, c.eax);  // 00548FC4 push eax
    c.ecx = c.esp + 0x58u;  // 00548FC5 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00548FC9 push ecx
    W8(c.esp + 0x7Cu, uint8_t(0xBu));  // 00548FCA mov byte ptr [esp+0x7C], 0x0B
    W8(c.esp + 0x1Bu, uint8_t((c.ebx & 0xFF)));  // 00548FCF mov byte ptr [esp+0x1B], bl
    CallAt(c, R32(0x922BA0u), 0x00548FD9);  // 00548FD3 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00548FD9 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00548FDB mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 00548FDE mov [esp+0x38], edx
    c.edx = R32(c.eax + 0x8u);  // 00548FE2 mov edx, [eax+0x08]
    c.eax = R32(0x921E04u);  // 00548FE5 mov eax, [0x00921E04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00548FEA mov [esp+0x3C], ecx
    c.ecx = R32(c.eax + 0x8C8u);  // 00548FEE mov ecx, [eax+0x8C8]
    W32(c.esp + 0x40u, c.edx);  // 00548FF4 mov [esp+0x40], edx
    Push(c, c.ecx);  // 00548FF8 push ecx
    c.edx = c.esp + 0x6Cu;  // 00548FF9 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 00548FFD push edx
    CallAt(c, R32(0x922B20u), 0x00549004);  // 00548FFE call [0x00922B20]
    c.ecx = R32(c.eax);  // 00549004 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00549006 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00549009 mov eax, [eax+0x08]
    c.esp = c.esp + 0x10u;  // 0054900C add esp, 0x10
    Push(c, c.ebp);  // 0054900F push ebp
    W32(c.esp + 0x40u, c.ecx);  // 00549010 mov [esp+0x40], ecx
    c.ecx = c.esp + 0x17u;  // 00549014 lea ecx, [esp+0x17]
    Push(c, c.ecx);  // 00549018 push ecx
    W32(c.esp + 0x48u, c.edx);  // 00549019 mov [esp+0x48], edx
    c.edx = c.esp + 0x38u;  // 0054901D lea edx, [esp+0x38]
    Push(c, c.edx);  // 00549021 push edx
    W32(c.esp + 0x50u, c.eax);  // 00549022 mov [esp+0x50], eax
    c.eax = c.esp + 0x48u;  // 00549026 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0054902A push eax
    c.ecx = c.esp + 0x30u;  // 0054902B lea ecx, [esp+0x30]
    Push(c, 0x803DACu);  // 0054902F push 0x803DAC
    Push(c, c.ecx);  // 00549034 push ecx
    CallAt(c, 0x0011D890, 0x0054903A);  // 00549035 call 0x0011D890
    c.esp = c.esp + 0x8u;  // 0054903A add esp, 0x08
    Push(c, c.eax);  // 0054903D push eax
    c.edx = c.esp + 0x38u;  // 0054903E lea edx, [esp+0x38]
    Push(c, c.edx);  // 00549042 push edx
    Push(c, c.ecx);  // 00549043 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 00549044 mov ecx, [esp+0x30]
    c.edx = R32(c.ecx);  // 00549048 mov edx, [ecx]
    c.eax = c.esp;  // 0054904A mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0054904C mov [esp+0x38], esp
    Push(c, 0x53B920u);  // 00549050 push 0x53B920
    Push(c, c.ebx);  // 00549055 push ebx
    Push(c, c.ebx);  // 00549056 push ebx
    Push(c, c.ebx);  // 00549057 push ebx
    Push(c, c.ebx);  // 00549058 push ebx
    W32(c.eax, c.edx);  // 00549059 mov [eax], edx
    CallAt(c, 0x00565D30, 0x00549060);  // 0054905B call 0x00565D30
    c.esp = c.esp + 0x30u;  // 00549060 add esp, 0x30
    c.ecx = c.esp + 0x18u;  // 00549063 lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t(0x9u));  // 00549067 mov byte ptr [esp+0x74], 0x09
    CallAt(c, 0x0011D640, 0x00549071);  // 0054906C call 0x0011D640
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0x74u, c.edi);  // 00549073 mov [esp+0x74], edi
    if (ua != ub) {  // 00549077 jz 0x00549082
        Push(c, c.esi);  // 00549079 push esi
        CallAt(c, 0x002F5E10, 0x0054907F);  // 0054907A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0054907F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x6Cu);  // 00549082 mov ecx, [esp+0x6C]
    c.edi = Pop(c);  // 00549086 pop edi
    c.esi = Pop(c);  // 00549087 pop esi
    c.ebp = Pop(c);  // 00549088 pop ebp
    W32(c.fs_base, c.ecx);  // 00549089 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00549090 pop ebx
    c.esp = c.esp + 0x68u;  // 00549091 add esp, 0x68
    return Ret(c);  // 00549094 ret
}

// BroLvl_kasserine_Event6DestroySecondExit_WaitTillLoop_54A6F0 (0054A6F0): the texts ev06_destroy_second_exit, panzeriv, ev06_panzer02, v_panzeriv, targetname, ev06_panzer_path2_00, ev06_second_exit_tank_target, bldg_exp_a, Building_explo, ev06_second_exit_rubble, ev06_second_exit_blocked; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, BroLvl_kasserine_TankInitField629AFC27, Scr_Wait, Scr_GetArgStrings, DynArray_Resize, BroScr_TriggerOn, Scr_HashName, Scr_Free; the script interface's 0x9221C4, 0x9222FC, 0x9221D0, 0x92287C, 0x922880, 0x922928, 0x92216C, 0x922BA0, 0x922290, 0x922B20, 0x922444, 0x9221E0, 0x9221DC, 0x922570, 0x9221A4; a loop; an SEH frame
void BroLvl_kasserine_Event6DestroySecondExit_WaitTillLoop_54A6F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0054A6F0 push 0xFFFFFFFF
    Push(c, 0x34AD45u);  // 0054A6F2 push 0x34AD45
    c.eax = R32(c.fs_base);  // 0054A6F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0054A6FD push eax
    W32(c.fs_base, c.esp);  // 0054A6FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 0054A705 sub esp, 0x44
    Push(c, c.ebx);  // 0054A708 push ebx
    Push(c, c.ebp);  // 0054A709 push ebp
    Push(c, c.esi);  // 0054A70A push esi
    Push(c, c.edi);  // 0054A70B push edi
    Push(c, 0x803FC8u);  // 0054A70C push 0x803FC8
    c.ecx = c.esp + 0x14u;  // 0054A711 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0054A71A);  // 0054A715 call 0x0011EB50
    Push(c, 0x0u);  // 0054A71A push 0x00
    Push(c, 0x0u);  // 0054A71C push 0x00
    Push(c, 0x0u);  // 0054A71E push 0x00
    c.eax = c.esp + 0x1Cu;  // 0054A720 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0054A724 push 0xD786B4C
    Push(c, c.eax);  // 0054A729 push eax
    W32(c.esp + 0x70u, 0x0u);  // 0054A72A mov dword ptr [esp+0x70], 0x00
    CallAt(c, R32(0x9221C4u), 0x0054A738);  // 0054A732 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0054A738 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0054A73B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0054A73E lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0054A742 mov esi, eax
    W32(c.esp + 0x5Cu, c.ebp);  // 0054A744 mov [esp+0x5C], ebp
    CallAt(c, 0x0011D640, 0x0054A74D);  // 0054A748 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0054A74D mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0054A752 push eax
    Push(c, c.ecx);  // 0054A753 push ecx
    c.eax = c.esp;  // 0054A754 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0054A756 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0054A75A mov [eax], esi
    CallAt(c, 0x0011E570, 0x0054A761);  // 0054A75C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0054A761 add esp, 0x08
    Push(c, 0x7F755Cu);  // 0054A764 push 0x7F755C
    c.ecx = c.esp + 0x1Cu;  // 0054A769 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0054A772);  // 0054A76D call 0x0011EB50
    Push(c, 0x803FB8u);  // 0054A772 push 0x803FB8
    c.ecx = c.esp + 0x18u;  // 0054A777 lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, 0x1u);  // 0054A77B mov dword ptr [esp+0x60], 0x01
    CallAt(c, 0x0011EB50, 0x0054A788);  // 0054A783 call 0x0011EB50
    SetLow8(c.ebx, 0x2u);  // 0054A788 mov bl, 0x02
    Push(c, 0x7F782Cu);  // 0054A78A push 0x7F782C
    c.ecx = c.esp + 0x14u;  // 0054A78F lea ecx, [esp+0x14]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0054A793 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011EB50, 0x0054A79C);  // 0054A797 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0054A79C xorps xmm0, xmm0
    c.ecx = R32(0x921E04u);  // 0054A79F mov ecx, [0x00921E04]
    LoadSS(c, 1, R32(0x83EF30u));  // 0054A7A5 movss xmm1, dword ptr [0x0083EF30]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0054A7AD movss [esp+0x30], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0054A7B3 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x803FB4u));  // 0054A7B9 movss xmm0, dword ptr [0x00803FB4]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0054A7C1 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x803FB0u));  // 0054A7C7 movss xmm0, dword ptr [0x00803FB0]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0054A7CF movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x802B7Cu));  // 0054A7D5 movss xmm0, dword ptr [0x00802B7C]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0054A7DD movss [esp+0x34], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0054A7E3 movss [esp+0x44], xmm0
    c.eax = R32(c.ecx + 0x854u);  // 0054A7E9 mov eax, [ecx+0x854]
    Push(c, c.eax);  // 0054A7EF push eax
    c.edx = c.esp + 0x34u;  // 0054A7F0 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0054A7F4 push edx
    c.eax = c.esp + 0x44u;  // 0054A7F5 lea eax, [esp+0x44]
    Push(c, c.eax);  // 0054A7F9 push eax
    c.ecx = c.esp + 0x24u;  // 0054A7FA lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0054A7FE push ecx
    c.edx = c.esp + 0x24u;  // 0054A7FF lea edx, [esp+0x24]
    Push(c, c.edx);  // 0054A803 push edx
    c.eax = c.esp + 0x24u;  // 0054A804 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0054A808 push eax
    W8(c.esp + 0x74u, uint8_t(0x3u));  // 0054A809 mov byte ptr [esp+0x74], 0x03
    CallAt(c, R32(0x9222FCu), 0x0054A814);  // 0054A80E call [0x009222FC]
    c.ecx = R32(0x921E04u);  // 0054A814 mov ecx, [0x00921E04]
    W32(c.ecx + 0x97Cu, c.eax);  // 0054A81A mov [ecx+0x97C], eax
    c.esp = c.esp + 0x18u;  // 0054A820 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0054A823 lea ecx, [esp+0x10]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0054A827 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x0054A830);  // 0054A82B call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0054A830 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 0054A834 mov byte ptr [esp+0x5C], 0x01
    CallAt(c, 0x0011D640, 0x0054A83E);  // 0054A839 call 0x0011D640
    W32(c.esp + 0x5Cu, c.ebp);  // 0054A83E mov [esp+0x5C], ebp
    c.ecx = c.esp + 0x18u;  // 0054A842 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x0054A84B);  // 0054A846 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 0054A84B xorps xmm0, xmm0
    Push(c, c.ecx);  // 0054A84E push ecx
    c.eax = c.esp;  // 0054A84F mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0054A851 movss [eax], xmm0
    W32(c.esp + 0x1Cu, c.esp);  // 0054A855 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0054A859 push ecx
    c.eax = c.esp;  // 0054A85A mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0054A85C mov byte ptr [eax], 0x00
    c.edx = R32(0x921E04u);  // 0054A85F mov edx, [0x00921E04]
    W32(c.esp + 0x20u, c.esp);  // 0054A865 mov [esp+0x20], esp
    Push(c, c.ecx);  // 0054A869 push ecx
    c.ecx = R32(c.edx + 0x97Cu);  // 0054A86A mov ecx, [edx+0x97C]
    c.eax = c.esp;  // 0054A870 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0054A872 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0054A876 mov [eax], ecx
    CallAt(c, 0x00549E00, 0x0054A87D);  // 0054A878 call 0x00549E00
    c.esp = c.esp + 0xCu;  // 0054A87D add esp, 0x0C
    Push(c, 0x82DDA8u);  // 0054A880 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0054A885 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0054A88E);  // 0054A889 call 0x0011EB50
    Push(c, 0x803F98u);  // 0054A88E push 0x803F98
    c.ecx = c.esp + 0x1Cu;  // 0054A893 lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, 0x4u);  // 0054A897 mov dword ptr [esp+0x60], 0x04
    CallAt(c, 0x0011EB50, 0x0054A8A4);  // 0054A89F call 0x0011EB50
    Push(c, 0x0u);  // 0054A8A4 push 0x00
    Push(c, 0x0u);  // 0054A8A6 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0054A8A8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0054A8AC push edx
    c.eax = c.esp + 0x24u;  // 0054A8AD lea eax, [esp+0x24]
    Push(c, c.eax);  // 0054A8B1 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x5u));  // 0054A8B2 mov byte ptr [esp+0x6C], 0x05
    CallAt(c, R32(0x9221D0u), 0x0054A8BD);  // 0054A8B7 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0054A8BD add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0054A8C0 lea ecx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.eax);  // 0054A8C4 mov [esp+0x1C], eax
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 0054A8C8 mov byte ptr [esp+0x5C], 0x04
    CallAt(c, 0x0011D640, 0x0054A8D2);  // 0054A8CD call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0054A8D2 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.ebp);  // 0054A8D6 mov [esp+0x5C], ebp
    CallAt(c, 0x0011D640, 0x0054A8DF);  // 0054A8DA call 0x0011D640
    c.ecx = R32(0x921E04u);  // 0054A8DF mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x97Cu);  // 0054A8E5 mov eax, [ecx+0x97C]
    c.edx = c.esp + 0x1Cu;  // 0054A8EB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0054A8EF push edx
    Push(c, c.eax);  // 0054A8F0 push eax
    CallAt(c, R32(0x92287Cu), 0x0054A8F7);  // 0054A8F1 call [0x0092287C]
    c.eax = R32(0x921E04u);  // 0054A8F7 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x97Cu);  // 0054A8FC mov eax, [eax+0x97C]
    Push(c, c.eax);  // 0054A902 push eax
    CallAt(c, R32(0x922880u), 0x0054A909);  // 0054A903 call [0x00922880]
    c.esp = c.esp + 0xCu;  // 0054A909 add esp, 0x0C
    Push(c, 0x803F78u);  // 0054A90C push 0x803F78
    c.ecx = c.esp + 0x1Cu;  // 0054A911 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0054A91A);  // 0054A915 call 0x0011EB50
    Push(c, 0x0u);  // 0054A91A push 0x00
    Push(c, 0x0u);  // 0054A91C push 0x00
    Push(c, 0x0u);  // 0054A91E push 0x00
    c.ecx = c.esp + 0x24u;  // 0054A920 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0054A924 push 0xD786B4C
    Push(c, c.ecx);  // 0054A929 push ecx
    W32(c.esp + 0x70u, 0x6u);  // 0054A92A mov dword ptr [esp+0x70], 0x06
    CallAt(c, R32(0x9221C4u), 0x0054A938);  // 0054A932 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0054A938 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0054A93B lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0054A93F mov esi, eax
    W32(c.esp + 0x5Cu, c.ebp);  // 0054A941 mov [esp+0x5C], ebp
    CallAt(c, 0x0011D640, 0x0054A94A);  // 0054A945 call 0x0011D640
    c.edx = R32(0x921E04u);  // 0054A94A mov edx, [0x00921E04]
    c.edi = R32(c.edx + 0x97Cu);  // 0054A950 mov edi, [edx+0x97C]
    Push(c, 0x14u);  // 0054A956 push 0x14
    CallAt(c, R32(0x922928u), 0x0054A95E);  // 0054A958 call [0x00922928]
    c.ebx = 0u;  // 0054A95E xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 0054A960 add esp, 0x04
    if (c.eax != c.ebx) {  // 0054A965 jz 0x0054A980
        W32(c.eax, 0x802434u);  // 0054A967 mov dword ptr [eax], 0x802434
        W32(c.eax + 0x4u, 0x539570u);  // 0054A96D mov dword ptr [eax+0x04], 0x539570
        W32(c.eax + 0x8u, c.edi);  // 0054A974 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0054A977 mov [eax+0x0C], esi
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 0054A97A mov byte ptr [eax+0x10], 0x01
        goto loc_0054A982;  // 0054A97E jmp 0x0054A982
    }
    c.eax = 0u;  // 0054A980 xor eax, eax
loc_0054A982:
    Push(c, c.ebx);  // 0054A982 push ebx
    Push(c, c.eax);  // 0054A983 push eax
    Push(c, c.edi);  // 0054A984 push edi
    Push(c, c.ebx);  // 0054A985 push ebx
    Push(c, c.ebx);  // 0054A986 push ebx
    Push(c, c.ebx);  // 0054A987 push ebx
    CallAt(c, R32(0x92216Cu), 0x0054A98E);  // 0054A988 call [0x0092216C]
    c.eax = c.esp + 0x60u;  // 0054A98E lea eax, [esp+0x60]
    Push(c, c.esi);  // 0054A992 push esi
    Push(c, c.eax);  // 0054A993 push eax
    CallAt(c, R32(0x922BA0u), 0x0054A99A);  // 0054A994 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0054A99A mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0054A99C movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x5Cu, c.ecx);  // 0054A9A4 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0054A9A8 mov edx, [eax+0x04]
    W32(c.esp + 0x60u, c.edx);  // 0054A9AB mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 0054A9AF mov eax, [eax+0x08]
    c.ecx = c.esp + 0x5Cu;  // 0054A9B2 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0054A9B6 push ecx
    c.edx = c.esp + 0x54u;  // 0054A9B7 lea edx, [esp+0x54]
    Push(c, c.edx);  // 0054A9BB push edx
    W32(c.esp + 0x6Cu, c.eax);  // 0054A9BC mov [esp+0x6C], eax
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0054A9C0 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0054A9C6 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0054A9CC movss [esp+0x60], xmm0
    CallAt(c, R32(0x922290u), 0x0054A9D8);  // 0054A9D2 call [0x00922290]
    c.eax = c.esp + 0x70u;  // 0054A9D8 lea eax, [esp+0x70]
    Push(c, c.esi);  // 0054A9DC push esi
    Push(c, c.eax);  // 0054A9DD push eax
    CallAt(c, R32(0x922B20u), 0x0054A9E4);  // 0054A9DE call [0x00922B20]
    c.ecx = R32(c.eax);  // 0054A9E4 mov ecx, [eax]
    W32(c.esp + 0x6Cu, c.ecx);  // 0054A9E6 mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0054A9EA mov edx, [eax+0x04]
    Push(c, 0x450CA000u);  // 0054A9ED push 0x450CA000
    c.ecx = c.esp + 0x70u;  // 0054A9F2 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 0054A9F6 push ecx
    W32(c.esp + 0x78u, c.edx);  // 0054A9F7 mov [esp+0x78], edx
    c.eax = R32(c.eax + 0x8u);  // 0054A9FB mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 0054A9FE push 0x40000000
    Push(c, 0x3EB851ECu);  // 0054AA03 push 0x3EB851EC
    W32(c.esp + 0x84u, c.eax);  // 0054AA08 mov [esp+0x84], eax
    CallAt(c, R32(0x922444u), 0x0054AA15);  // 0054AA0F call [0x00922444]
    c.esp = c.esp + 0x40u;  // 0054AA15 add esp, 0x40
    Push(c, 0x803B98u);  // 0054AA18 push 0x803B98
    c.ecx = c.esp + 0x1Cu;  // 0054AA1D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0054AA26);  // 0054AA21 call 0x0011EB50
    c.edx = R32(c.esp + 0x30u);  // 0054AA26 mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 0054AA2A mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 0054AA2E mov ecx, [esp+0x38]
    Push(c, c.ebx);  // 0054AA32 push ebx
    W32(c.esp + 0x40u, c.edx);  // 0054AA33 mov [esp+0x40], edx
    Push(c, c.ebx);  // 0054AA37 push ebx
    c.edx = c.esp + 0x44u;  // 0054AA38 lea edx, [esp+0x44]
    W32(c.esp + 0x48u, c.eax);  // 0054AA3C mov [esp+0x48], eax
    Push(c, c.edx);  // 0054AA40 push edx
    c.eax = c.esp + 0x24u;  // 0054AA41 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0054AA45 push eax
    Push(c, c.esi);  // 0054AA46 push esi
    W32(c.esp + 0x70u, 0x7u);  // 0054AA47 mov dword ptr [esp+0x70], 0x07
    W32(c.esp + 0x58u, c.ecx);  // 0054AA4F mov [esp+0x58], ecx
    CallAt(c, R32(0x9221E0u), 0x0054AA59);  // 0054AA53 call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 0054AA59 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0054AA5C lea ecx, [esp+0x18]
    W32(c.esp + 0x5Cu, c.ebp);  // 0054AA60 mov [esp+0x5C], ebp
    CallAt(c, 0x0011D640, 0x0054AA69);  // 0054AA64 call 0x0011D640
    Push(c, 0x802C68u);  // 0054AA69 push 0x802C68
    c.ecx = c.esp + 0x1Cu;  // 0054AA6E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0054AA77);  // 0054AA72 call 0x0011EB50
    Push(c, c.ebx);  // 0054AA77 push ebx
    Push(c, c.ebx);  // 0054AA78 push ebx
    Push(c, c.ebx);  // 0054AA79 push ebx
    c.ecx = c.esp + 0x24u;  // 0054AA7A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0054AA7E push ecx
    Push(c, c.esi);  // 0054AA7F push esi
    W32(c.esp + 0x70u, 0x8u);  // 0054AA80 mov dword ptr [esp+0x70], 0x08
    CallAt(c, R32(0x9221DCu), 0x0054AA8E);  // 0054AA88 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0054AA8E add esp, 0x14
    W32(c.esp + 0x5Cu, c.ebp);  // 0054AA91 mov [esp+0x5C], ebp
    c.ecx = c.esp + 0x18u;  // 0054AA95 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x0054AA9E);  // 0054AA99 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0054AA9E mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 0054AAA5 jz 0x0054AAAC
        c.eax = c.eax + 0x4u;  // 0054AAA7 add eax, 0x04
        goto loc_0054AAAE;  // 0054AAAA jmp 0x0054AAAE
    }
    c.eax = 0u;  // 0054AAAC xor eax, eax
loc_0054AAAE:
    c.esi = R32(c.eax);  // 0054AAAE mov esi, [eax]
    Push(c, 0x10u);  // 0054AAB0 push 0x10
    CallAt(c, R32(0x922928u), 0x0054AAB8);  // 0054AAB2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054AAB8 add esp, 0x04
    ua = c.eax; ub = c.ebx;
    c.edi = 0x1A9BF0u;  // 0054AABD mov edi, 0x1A9BF0
    if (ua != ub) {  // 0054AAC2 jz 0x0054AAD9
        W32(c.eax, 0x7F4A1Cu);  // 0054AAC4 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 0054AACA mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0054AACD mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xAFu);  // 0054AAD0 mov dword ptr [eax+0x0C], 0xAF
        goto loc_0054AADB;  // 0054AAD7 jmp 0x0054AADB
    }
    c.eax = 0u;  // 0054AAD9 xor eax, eax
loc_0054AADB:
    Push(c, c.ebx);  // 0054AADB push ebx
    Push(c, c.eax);  // 0054AADC push eax
    Push(c, c.esi);  // 0054AADD push esi
    Push(c, c.ebx);  // 0054AADE push ebx
    Push(c, c.ebx);  // 0054AADF push ebx
    Push(c, c.ebx);  // 0054AAE0 push ebx
    CallAt(c, R32(0x92216Cu), 0x0054AAE7);  // 0054AAE1 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0054AAE7 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0054AAEC add esp, 0x18
    if (c.eax != c.ebx) {  // 0054AAF1 jz 0x0054AAF8
        c.eax = c.eax + 0x4u;  // 0054AAF3 add eax, 0x04
        goto loc_0054AAFA;  // 0054AAF6 jmp 0x0054AAFA
    }
    c.eax = 0u;  // 0054AAF8 xor eax, eax
loc_0054AAFA:
    c.esi = R32(c.eax);  // 0054AAFA mov esi, [eax]
    Push(c, 0x10u);  // 0054AAFC push 0x10
    CallAt(c, R32(0x922928u), 0x0054AB04);  // 0054AAFE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054AB04 add esp, 0x04
    if (c.eax != c.ebx) {  // 0054AB09 jz 0x0054AB20
        W32(c.eax, 0x7F4A1Cu);  // 0054AB0B mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 0054AB11 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0054AB14 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xB0u);  // 0054AB17 mov dword ptr [eax+0x0C], 0xB0
        goto loc_0054AB22;  // 0054AB1E jmp 0x0054AB22
    }
    c.eax = 0u;  // 0054AB20 xor eax, eax
loc_0054AB22:
    Push(c, c.ebx);  // 0054AB22 push ebx
    Push(c, c.eax);  // 0054AB23 push eax
    Push(c, c.esi);  // 0054AB24 push esi
    Push(c, c.ebx);  // 0054AB25 push ebx
    Push(c, c.ebx);  // 0054AB26 push ebx
    Push(c, c.ebx);  // 0054AB27 push ebx
    CallAt(c, R32(0x92216Cu), 0x0054AB2E);  // 0054AB28 call [0x0092216C]
    Push(c, 0x3F000000u);  // 0054AB2E push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0054AB38);  // 0054AB33 call 0x0011E4F0
    c.edx = R32(0x921E04u);  // 0054AB38 mov edx, [0x00921E04]
    W8(c.edx + 0x8DCu, uint8_t(0x0u));  // 0054AB3E mov byte ptr [edx+0x8DC], 0x00
    c.esp = c.esp + 0x1Cu;  // 0054AB45 add esp, 0x1C
    W32(c.esp + 0x24u, c.ebx);  // 0054AB48 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0054AB4C mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 0054AB50 mov [esp+0x2C], ebx
    c.ebx = 0x9u;  // 0054AB54 mov ebx, 0x09
    Push(c, 0x803F60u);  // 0054AB59 push 0x803F60
    c.ecx = c.esp + 0x1Cu;  // 0054AB5E lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.ebx);  // 0054AB62 mov [esp+0x60], ebx
    CallAt(c, 0x0011EB50, 0x0054AB6B);  // 0054AB66 call 0x0011EB50
    Push(c, 0x0u);  // 0054AB6B push 0x00
    c.ecx = c.esp + 0x28u;  // 0054AB6D lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0054AB71 push ecx
    c.eax = 0xD786B4Cu;  // 0054AB72 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0054AB77 push eax
    c.edx = c.esp + 0x24u;  // 0054AB78 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0054AB7C push edx
    W8(c.esp + 0x6Cu, uint8_t(0xAu));  // 0054AB7D mov byte ptr [esp+0x6C], 0x0A
    CallAt(c, 0x0011F5D0, 0x0054AB87);  // 0054AB82 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0054AB87 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0054AB8A lea ecx, [esp+0x18]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0054AB8E mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x0054AB97);  // 0054AB92 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 0054AB97 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 0054AB9B xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 0054AB9F setnle al
    if (c.eax == 0) goto loc_0054AC2F;  // 0054ABA4 jz 0x0054AC2F
    c.edi = 0u;  // 0054ABAA xor edi, edi
    c.esi = 0x1u;  // 0054ABAC mov esi, 0x01
loc_0054ABB1:
    c.ebx = c.esi - 0x1u;  // 0054ABB1 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 0054ABB6 jnb 0x0054ABC0
        c.eax = R32(c.esp + 0x24u);  // 0054ABB8 mov eax, [esp+0x24]
        c.eax = c.eax + c.edi;  // 0054ABBC add eax, edi
        goto loc_0054ABD5;  // 0054ABBE jmp 0x0054ABD5
    }
    c.ecx = c.esi + 0x3u;  // 0054ABC0 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0054ABC3 push ecx
    Push(c, c.esi);  // 0054ABC4 push esi
    c.ecx = c.esp + 0x2Cu;  // 0054ABC5 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0054ABCE);  // 0054ABC9 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 0054ABCE mov edx, [esp+0x24]
    c.eax = c.edi + c.edx * 1;  // 0054ABD2 lea eax, [edi+edx*1]
loc_0054ABD5:
    c.eax = R32(c.eax);  // 0054ABD5 mov eax, [eax]
    Push(c, c.ecx);  // 0054ABD7 push ecx
    c.ecx = c.esp;  // 0054ABD8 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0054ABDA mov [esp+0x1C], esp
    W32(c.ecx, c.eax);  // 0054ABDE mov [ecx], eax
    CallAt(c, 0x0019B940, 0x0054ABE5);  // 0054ABE0 call 0x0019B940
    c.eax = R32(c.esp + 0x30u);  // 0054ABE5 mov eax, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 0054ABE9 add esp, 0x04
    if (c.ebx < c.eax) {  // 0054ABEE jnb 0x0054ABF9
        c.ecx = R32(c.esp + 0x24u);  // 0054ABF0 mov ecx, [esp+0x24]
        c.eax = c.edi + c.ecx * 1;  // 0054ABF4 lea eax, [edi+ecx*1]
        goto loc_0054AC0D;  // 0054ABF7 jmp 0x0054AC0D
    }
    c.edx = c.esi + 0x3u;  // 0054ABF9 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0054ABFC push edx
    Push(c, c.esi);  // 0054ABFD push esi
    c.ecx = c.esp + 0x2Cu;  // 0054ABFE lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0054AC07);  // 0054AC02 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 0054AC07 mov eax, [esp+0x24]
    c.eax = c.eax + c.edi;  // 0054AC0B add eax, edi
loc_0054AC0D:
    c.eax = R32(c.eax);  // 0054AC0D mov eax, [eax]
    Push(c, c.eax);  // 0054AC0F push eax
    CallAt(c, R32(0x922570u), 0x0054AC16);  // 0054AC10 call [0x00922570]
    c.ecx = R32(c.esp + 0x30u);  // 0054AC16 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 0054AC1A add esp, 0x04
    c.esi = c.esi + 1u;  // 0054AC1D inc esi
    c.eax = 0u;  // 0054AC1E xor eax, eax
    c.edi = c.edi + 0x4u;  // 0054AC20 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0054AC23 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0054AC28 setl al
    if (c.eax != 0) goto loc_0054ABB1;  // 0054AC2D jnz 0x0054ABB1
loc_0054AC2F:
    Push(c, 0x3F800000u);  // 0054AC2F push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0054AC39);  // 0054AC34 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0054AC39 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x97Cu);  // 0054AC3E mov eax, [eax+0x97C]
    Push(c, 0x551E356Eu);  // 0054AC44 push 0x551E356E
    Push(c, c.eax);  // 0054AC49 push eax
    CallAt(c, R32(0x9221A4u), 0x0054AC50);  // 0054AC4A call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0054AC50 mov eax, [0x00921E04]
    c.esp = c.esp + 0xCu;  // 0054AC55 add esp, 0x0C
    if (c.eax != 0) {  // 0054AC5A jz 0x0054AC61
        c.esi = c.eax + 0x4u;  // 0054AC5C lea esi, [eax+0x04]
        goto loc_0054AC63;  // 0054AC5F jmp 0x0054AC63
    }
    c.esi = 0u;  // 0054AC61 xor esi, esi
loc_0054AC63:
    c.ecx = c.esp + 0x20u;  // 0054AC63 lea ecx, [esp+0x20]
    Push(c, 0x803F44u);  // 0054AC67 push 0x803F44
    Push(c, c.ecx);  // 0054AC6C push ecx
    CallAt(c, 0x0011D890, 0x0054AC72);  // 0054AC6D call 0x0011D890
    c.eax = R32(c.eax);  // 0054AC72 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0054AC74 mov ecx, [esi]
    Push(c, c.eax);  // 0054AC76 push eax
    Push(c, c.ecx);  // 0054AC77 push ecx
    CallAt(c, R32(0x9221A4u), 0x0054AC7E);  // 0054AC78 call [0x009221A4]
    c.eax = R32(c.esp + 0x34u);  // 0054AC7E mov eax, [esp+0x34]
    c.esp = c.esp + 0x10u;  // 0054AC82 add esp, 0x10
    ua = c.eax;
    W32(c.esp + 0x5Cu, c.ebp);  // 0054AC87 mov [esp+0x5C], ebp
    if (ua != 0) {  // 0054AC8B jz 0x0054AC96
        Push(c, c.eax);  // 0054AC8D push eax
        CallAt(c, 0x002F5E10, 0x0054AC93);  // 0054AC8E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0054AC93 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x54u);  // 0054AC96 mov ecx, [esp+0x54]
    c.edi = Pop(c);  // 0054AC9A pop edi
    c.esi = Pop(c);  // 0054AC9B pop esi
    c.ebp = Pop(c);  // 0054AC9C pop ebp
    W32(c.fs_base, c.ecx);  // 0054AC9D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0054ACA4 pop ebx
    c.esp = c.esp + 0x50u;  // 0054ACA5 add esp, 0x50
    return Ret(c);  // 0054ACA8 ret
}

// BroLvl_kasserine_Ev02GermanTruck_WaitLoop_552480 (00552480): the texts halftrack, ev02_german_truck00, v_hanomag_desert, hanomag_dude, finished spawning, passenger1, passenger2, passenger3, passenger4, passenger5, passenger6, tag_passenger1, tag_passenger2, tag_passenger3, tag_passenger4, tag_passenger5, tag_passenger6; calls DynArray_Resize, Scr_Wait, ScriptString_FromText, ScriptString_Release, ScrString_AppendInt, ScrWait_NotifyName, ScriptString_Copy, ScrField_Slot_B6ABDC5E, ScriptString_SetText, ScrField_hasweapon, BroScr_PutGunInHand; the script interface's 0x922928, 0x92216C, 0x9222FC, 0x9221C4, 0x922520, 0x922C44, 0x9224F4, 0x9221A4; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_kasserine_Ev02GermanTruck_WaitLoop_552480(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00552480 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00552486 push 0xFFFFFFFF
    Push(c, 0x34B186u);  // 00552488 push 0x34B186
    Push(c, c.eax);  // 0055248D push eax
    W32(c.fs_base, c.esp);  // 0055248E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 00552495 sub esp, 0x40
    Push(c, c.ebx);  // 00552498 push ebx
    Push(c, c.ebp);  // 00552499 push ebp
    Push(c, c.esi);  // 0055249A push esi
    c.esi = R32(0x921E04u);  // 0055249B mov esi, [0x00921E04]
    c.eax = R32(c.esi + 0x88Cu);  // 005524A1 mov eax, [esi+0x88C]
    c.esi = c.esi + 0x884u;  // 005524A7 add esi, 0x884
    c.ebx = 0u;  // 005524AD xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.edi);  // 005524B1 push edi
    if (ua <= ub) {  // 005524B2 jnbe 0x005524BF
        Push(c, 0x4u);  // 005524B4 push 0x04
        Push(c, 0x1u);  // 005524B6 push 0x01
        c.ecx = c.esi;  // 005524B8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005524BF);  // 005524BA call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005524BF mov esi, [esi]
    c.esi = R32(c.esi);  // 005524C1 mov esi, [esi]
    Push(c, 0xCu);  // 005524C3 push 0x0C
    CallAt(c, R32(0x922928u), 0x005524CB);  // 005524C5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005524CB add esp, 0x04
    ua = c.eax; ub = c.ebx;
    c.edi = 0x531FB0u;  // 005524D0 mov edi, 0x531FB0
    if (ua != ub) {  // 005524D5 jz 0x005524E5
        W32(c.eax, 0x7F5BA0u);  // 005524D7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 005524DD mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005524E0 mov [eax+0x08], esi
        goto loc_005524E7;  // 005524E3 jmp 0x005524E7
    }
    c.eax = 0u;  // 005524E5 xor eax, eax
loc_005524E7:
    Push(c, c.ebx);  // 005524E7 push ebx
    Push(c, c.eax);  // 005524E8 push eax
    Push(c, c.esi);  // 005524E9 push esi
    Push(c, c.ebx);  // 005524EA push ebx
    Push(c, c.ebx);  // 005524EB push ebx
    Push(c, c.ebx);  // 005524EC push ebx
    CallAt(c, R32(0x92216Cu), 0x005524F3);  // 005524ED call [0x0092216C]
    c.esi = R32(0x921E04u);  // 005524F3 mov esi, [0x00921E04]
    c.eax = R32(c.esi + 0x88Cu);  // 005524F9 mov eax, [esi+0x88C]
    c.esi = c.esi + 0x884u;  // 005524FF add esi, 0x884
    c.esp = c.esp + 0x18u;  // 00552505 add esp, 0x18
    if (c.eax <= 0x1u) {  // 0055250B jnbe 0x00552518
        Push(c, 0x5u);  // 0055250D push 0x05
        Push(c, 0x2u);  // 0055250F push 0x02
        c.ecx = c.esi;  // 00552511 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00552518);  // 00552513 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00552518 mov eax, [esi]
    c.esi = R32(c.eax + 0x4u);  // 0055251A mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 0055251D add eax, 0x04
    Push(c, 0xCu);  // 00552520 push 0x0C
    CallAt(c, R32(0x922928u), 0x00552528);  // 00552522 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00552528 add esp, 0x04
    if (c.eax != c.ebx) {  // 0055252D jz 0x0055253D
        W32(c.eax, 0x7F5BA0u);  // 0055252F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 00552535 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00552538 mov [eax+0x08], esi
        goto loc_0055253F;  // 0055253B jmp 0x0055253F
    }
    c.eax = 0u;  // 0055253D xor eax, eax
loc_0055253F:
    Push(c, c.ebx);  // 0055253F push ebx
    Push(c, c.eax);  // 00552540 push eax
    Push(c, c.esi);  // 00552541 push esi
    Push(c, c.ebx);  // 00552542 push ebx
    Push(c, c.ebx);  // 00552543 push ebx
    Push(c, c.ebx);  // 00552544 push ebx
    CallAt(c, R32(0x92216Cu), 0x0055254B);  // 00552545 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0055254B mov eax, [0x00921E04]
    c.esi = R32(c.eax + 0x848u);  // 00552550 mov esi, [eax+0x848]
    Push(c, 0xCu);  // 00552556 push 0x0C
    CallAt(c, R32(0x922928u), 0x0055255E);  // 00552558 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0055255E add esp, 0x1C
    if (c.eax != c.ebx) {  // 00552563 jz 0x00552573
        W32(c.eax, 0x7F5BA0u);  // 00552565 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 0055256B mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0055256E mov [eax+0x08], esi
        goto loc_00552575;  // 00552571 jmp 0x00552575
    }
    c.eax = 0u;  // 00552573 xor eax, eax
loc_00552575:
    Push(c, c.ebx);  // 00552575 push ebx
    Push(c, c.eax);  // 00552576 push eax
    Push(c, c.esi);  // 00552577 push esi
    Push(c, c.ebx);  // 00552578 push ebx
    Push(c, c.ebx);  // 00552579 push ebx
    Push(c, c.ebx);  // 0055257A push ebx
    CallAt(c, R32(0x92216Cu), 0x00552581);  // 0055257B call [0x0092216C]
    c.ecx = R32(0x921E04u);  // 00552581 mov ecx, [0x00921E04]
    c.esi = R32(c.ecx + 0x860u);  // 00552587 mov esi, [ecx+0x860]
    Push(c, 0xCu);  // 0055258D push 0x0C
    CallAt(c, R32(0x922928u), 0x00552595);  // 0055258F call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00552595 add esp, 0x1C
    if (c.eax != c.ebx) {  // 0055259A jz 0x005525AA
        W32(c.eax, 0x7F5BA0u);  // 0055259C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 005525A2 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005525A5 mov [eax+0x08], esi
        goto loc_005525AC;  // 005525A8 jmp 0x005525AC
    }
    c.eax = 0u;  // 005525AA xor eax, eax
loc_005525AC:
    Push(c, c.ebx);  // 005525AC push ebx
    Push(c, c.eax);  // 005525AD push eax
    Push(c, c.esi);  // 005525AE push esi
    Push(c, c.ebx);  // 005525AF push ebx
    Push(c, c.ebx);  // 005525B0 push ebx
    Push(c, c.ebx);  // 005525B1 push ebx
    CallAt(c, R32(0x92216Cu), 0x005525B8);  // 005525B2 call [0x0092216C]
    Push(c, 0x41700000u);  // 005525B8 push 0x41700000
    CallAt(c, 0x0011E4F0, 0x005525C2);  // 005525BD call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 005525C2 add esp, 0x1C
    Push(c, 0x803CC4u);  // 005525C5 push 0x803CC4
    c.ecx = c.esp + 0x20u;  // 005525CA lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005525D3);  // 005525CE call 0x0011EB50
    Push(c, 0x8043F4u);  // 005525D3 push 0x8043F4
    c.ecx = c.esp + 0x1Cu;  // 005525D8 lea ecx, [esp+0x1C]
    W32(c.esp + 0x5Cu, c.ebx);  // 005525DC mov [esp+0x5C], ebx
    CallAt(c, 0x0011EB50, 0x005525E5);  // 005525E0 call 0x0011EB50
    Push(c, 0x803CA0u);  // 005525E5 push 0x803CA0
    c.ecx = c.esp + 0x18u;  // 005525EA lea ecx, [esp+0x18]
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 005525EE mov byte ptr [esp+0x5C], 0x01
    CallAt(c, 0x0011EB50, 0x005525F8);  // 005525F3 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005525F8 xorps xmm0, xmm0
    c.edx = R32(0x921E04u);  // 005525FB mov edx, [0x00921E04]
    LoadSS(c, 1, R32(0x83EB64u));  // 00552601 movss xmm1, dword ptr [0x0083EB64]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00552609 movss [esp+0x20], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0055260F movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x8043F0u));  // 00552615 movss xmm0, dword ptr [0x008043F0]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0055261D movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x8043ECu));  // 00552623 movss xmm0, dword ptr [0x008043EC]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0055262B movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x8043E8u));  // 00552631 movss xmm0, dword ptr [0x008043E8]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00552639 movss [esp+0x24], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0055263F movss [esp+0x34], xmm0
    c.eax = R32(c.edx + 0x900u);  // 00552645 mov eax, [edx+0x900]
    Push(c, c.eax);  // 0055264B push eax
    c.eax = c.esp + 0x24u;  // 0055264C lea eax, [esp+0x24]
    Push(c, c.eax);  // 00552650 push eax
    c.ecx = c.esp + 0x34u;  // 00552651 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00552655 push ecx
    c.edx = c.esp + 0x28u;  // 00552656 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0055265A push edx
    c.eax = c.esp + 0x28u;  // 0055265B lea eax, [esp+0x28]
    Push(c, c.eax);  // 0055265F push eax
    c.ecx = c.esp + 0x28u;  // 00552660 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00552664 push ecx
    W8(c.esp + 0x70u, uint8_t(0x2u));  // 00552665 mov byte ptr [esp+0x70], 0x02
    CallAt(c, R32(0x9222FCu), 0x00552670);  // 0055266A call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 00552670 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 00552673 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 00552677 mov [esp+0x10], eax
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 0055267B mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x00552685);  // 00552680 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00552685 lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 00552689 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x00552693);  // 0055268E call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 00552693 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x1Cu;  // 00552696 lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, c.edi);  // 0055269A mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x005526A3);  // 0055269E call 0x0011D640
    W32(c.esp + 0x38u, c.ebx);  // 005526A3 mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 005526A7 mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 005526AB mov [esp+0x40], ebx
    W32(c.esp + 0x44u, c.ebx);  // 005526AF mov [esp+0x44], ebx
    W32(c.esp + 0x48u, c.ebx);  // 005526B3 mov [esp+0x48], ebx
    W32(c.esp + 0x4Cu, c.ebx);  // 005526B7 mov [esp+0x4C], ebx
    c.esi = 0u;  // 005526BB xor esi, esi
    c.ecx = c.ecx;  // 005526BD lea ecx, [ecx]
loc_005526C0:
    Push(c, c.esi);  // 005526C0 push esi
    c.edx = c.esp + 0x20u;  // 005526C1 lea edx, [esp+0x20]
    Push(c, 0x8043D8u);  // 005526C5 push 0x8043D8
    Push(c, c.edx);  // 005526CA push edx
    CallAt(c, 0x0011A7D0, 0x005526D0);  // 005526CB call 0x0011A7D0
    Push(c, c.ebx);  // 005526D0 push ebx
    Push(c, c.ebx);  // 005526D1 push ebx
    Push(c, c.ebx);  // 005526D2 push ebx
    Push(c, 0xD786B4Cu);  // 005526D3 push 0xD786B4C
    Push(c, c.eax);  // 005526D8 push eax
    W32(c.esp + 0x78u, 0x3u);  // 005526D9 mov dword ptr [esp+0x78], 0x03
    CallAt(c, R32(0x9221C4u), 0x005526E7);  // 005526E1 call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 005526E7 add esp, 0x20
    c.ecx = c.esp + 0x1Cu;  // 005526EA lea ecx, [esp+0x1C]
    W32(c.esp + c.esi * 4 + 0x38u, c.eax);  // 005526EE mov [esp+esi*4+0x38], eax
    W32(c.esp + 0x58u, c.edi);  // 005526F2 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x005526FB);  // 005526F6 call 0x0011D640
    c.eax = R32(c.esp + c.esi * 4 + 0x38u);  // 005526FB mov eax, [esp+esi*4+0x38]
    Push(c, c.ebx);  // 005526FF push ebx
    Push(c, c.eax);  // 00552700 push eax
    CallAt(c, R32(0x922520u), 0x00552707);  // 00552701 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00552707 add esp, 0x08
    Push(c, 0x7F6000u);  // 0055270A push 0x7F6000
    Push(c, c.ecx);  // 0055270F push ecx
    W32(c.esp + c.esi * 4 + 0x40u, c.eax);  // 00552710 mov [esp+esi*4+0x40], eax
    c.ecx = R32(c.esp + c.esi * 4 + 0x40u);  // 00552714 mov ecx, [esp+esi*4+0x40]
    c.eax = c.esp;  // 00552718 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0055271A mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0055271E mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00552725);  // 00552720 call 0x0011E750
    c.ebp = R32(c.esp + c.esi * 4 + 0x40u);  // 00552725 mov ebp, [esp+esi*4+0x40]
    Push(c, 0xCu);  // 00552729 push 0x0C
    CallAt(c, R32(0x922928u), 0x00552731);  // 0055272B call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00552731 add esp, 0x0C
    if (c.eax != c.ebx) {  // 00552736 jz 0x0055274A
        W32(c.eax, 0x7F5BA0u);  // 00552738 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x531FB0u);  // 0055273E mov dword ptr [eax+0x04], 0x531FB0
        W32(c.eax + 0x8u, c.ebp);  // 00552745 mov [eax+0x08], ebp
        goto loc_0055274C;  // 00552748 jmp 0x0055274C
    }
    c.eax = 0u;  // 0055274A xor eax, eax
loc_0055274C:
    Push(c, c.ebx);  // 0055274C push ebx
    Push(c, c.eax);  // 0055274D push eax
    Push(c, c.ebp);  // 0055274E push ebp
    Push(c, c.ebx);  // 0055274F push ebx
    Push(c, c.ebx);  // 00552750 push ebx
    Push(c, c.ebx);  // 00552751 push ebx
    CallAt(c, R32(0x92216Cu), 0x00552758);  // 00552752 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00552758 add esp, 0x18
    c.esi = c.esi + 1u;  // 0055275B inc esi
    c.eax = 0u;  // 0055275C xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x6u)) ? 1u : 0u);  // 00552761 setl al
    if (c.eax != c.ebx) goto loc_005526C0;  // 00552766 jnz 0x005526C0
    Push(c, 0x7FC0B0u);  // 0055276C push 0x7FC0B0
    c.ecx = c.esp + 0x20u;  // 00552771 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0055277A);  // 00552775 call 0x0011EB50
    Push(c, c.ecx);  // 0055277A push ecx
    c.edx = c.esp + 0x20u;  // 0055277B lea edx, [esp+0x20]
    c.ecx = c.esp;  // 0055277F mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00552781 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00552785 push edx
    W32(c.esp + 0x60u, 0x4u);  // 00552786 mov dword ptr [esp+0x60], 0x04
    CallAt(c, 0x0011D5E0, 0x00552793);  // 0055278E call 0x0011D5E0
    c.esi = R32(c.esp + 0x3Cu);  // 00552793 mov esi, [esp+0x3C]
    Push(c, c.esi);  // 00552797 push esi
    CallAt(c, R32(0x922C44u), 0x0055279E);  // 00552798 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0055279E add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 005527A1 lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, c.edi);  // 005527A5 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x005527AE);  // 005527A9 call 0x0011D640
    Push(c, 0x7FC0A4u);  // 005527AE push 0x7FC0A4
    c.ecx = c.esp + 0x20u;  // 005527B3 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005527BC);  // 005527B7 call 0x0011EB50
    Push(c, c.ecx);  // 005527BC push ecx
    c.eax = c.esp + 0x20u;  // 005527BD lea eax, [esp+0x20]
    c.ecx = c.esp;  // 005527C1 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005527C3 mov [esp+0x1C], esp
    Push(c, c.eax);  // 005527C7 push eax
    W32(c.esp + 0x60u, 0x5u);  // 005527C8 mov dword ptr [esp+0x60], 0x05
    CallAt(c, 0x0011D5E0, 0x005527D5);  // 005527D0 call 0x0011D5E0
    c.ebp = R32(c.esp + 0x40u);  // 005527D5 mov ebp, [esp+0x40]
    Push(c, c.ebp);  // 005527D9 push ebp
    CallAt(c, R32(0x922C44u), 0x005527E0);  // 005527DA call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005527E0 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 005527E3 lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, c.edi);  // 005527E7 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x005527F0);  // 005527EB call 0x0011D640
    Push(c, 0x7FC088u);  // 005527F0 push 0x7FC088
    c.ecx = c.esp + 0x20u;  // 005527F5 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005527FE);  // 005527F9 call 0x0011EB50
    Push(c, c.ecx);  // 005527FE push ecx
    c.edx = c.esp + 0x20u;  // 005527FF lea edx, [esp+0x20]
    c.ecx = c.esp;  // 00552803 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00552805 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00552809 push edx
    W32(c.esp + 0x60u, 0x6u);  // 0055280A mov dword ptr [esp+0x60], 0x06
    CallAt(c, 0x0011D5E0, 0x00552817);  // 00552812 call 0x0011D5E0
    c.ebx = R32(c.esp + 0x44u);  // 00552817 mov ebx, [esp+0x44]
    Push(c, c.ebx);  // 0055281B push ebx
    CallAt(c, R32(0x922C44u), 0x00552822);  // 0055281C call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00552822 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00552825 lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, c.edi);  // 00552829 mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x00552832);  // 0055282D call 0x0011D640
    Push(c, 0x7FC07Cu);  // 00552832 push 0x7FC07C
    c.ecx = c.esp + 0x20u;  // 00552837 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00552840);  // 0055283B call 0x0011EB50
    Push(c, c.ecx);  // 00552840 push ecx
    c.eax = c.esp + 0x20u;  // 00552841 lea eax, [esp+0x20]
    c.ecx = c.esp;  // 00552845 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00552847 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0055284B push eax
    W32(c.esp + 0x60u, 0x7u);  // 0055284C mov dword ptr [esp+0x60], 0x07
    CallAt(c, 0x0011D5E0, 0x00552859);  // 00552854 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x48u);  // 00552859 mov ecx, [esp+0x48]
    Push(c, c.ecx);  // 0055285D push ecx
    CallAt(c, R32(0x922C44u), 0x00552864);  // 0055285E call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00552864 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00552867 lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, c.edi);  // 0055286B mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x00552874);  // 0055286F call 0x0011D640
    Push(c, 0x7FC070u);  // 00552874 push 0x7FC070
    c.ecx = c.esp + 0x20u;  // 00552879 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00552882);  // 0055287D call 0x0011EB50
    Push(c, c.ecx);  // 00552882 push ecx
    W32(c.esp + 0x5Cu, 0x8u);  // 00552883 mov dword ptr [esp+0x5C], 0x08
    c.ecx = c.esp;  // 0055288B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0055288D mov [esp+0x1C], esp
    c.edx = c.esp + 0x20u;  // 00552891 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00552895 push edx
    CallAt(c, 0x0011D5E0, 0x0055289B);  // 00552896 call 0x0011D5E0
    c.eax = R32(c.esp + 0x4Cu);  // 0055289B mov eax, [esp+0x4C]
    Push(c, c.eax);  // 0055289F push eax
    CallAt(c, R32(0x922C44u), 0x005528A6);  // 005528A0 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005528A6 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 005528A9 lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, c.edi);  // 005528AD mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x005528B6);  // 005528B1 call 0x0011D640
    Push(c, 0x8043CCu);  // 005528B6 push 0x8043CC
    c.ecx = c.esp + 0x20u;  // 005528BB lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005528C4);  // 005528BF call 0x0011EB50
    Push(c, c.ecx);  // 005528C4 push ecx
    c.edx = c.esp + 0x20u;  // 005528C5 lea edx, [esp+0x20]
    c.ecx = c.esp;  // 005528C9 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005528CB mov [esp+0x1C], esp
    Push(c, c.edx);  // 005528CF push edx
    W32(c.esp + 0x60u, 0x9u);  // 005528D0 mov dword ptr [esp+0x60], 0x09
    CallAt(c, 0x0011D5E0, 0x005528DD);  // 005528D8 call 0x0011D5E0
    c.eax = R32(c.esp + 0x50u);  // 005528DD mov eax, [esp+0x50]
    Push(c, c.eax);  // 005528E1 push eax
    CallAt(c, R32(0x922C44u), 0x005528E8);  // 005528E2 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005528E8 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 005528EB lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, c.edi);  // 005528EF mov [esp+0x58], edi
    CallAt(c, 0x0011D640, 0x005528F8);  // 005528F3 call 0x0011D640
    Push(c, 0x7FC0BCu);  // 005528F8 push 0x7FC0BC
    Push(c, c.ecx);  // 005528FD push ecx
    c.eax = c.esp;  // 005528FE mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00552900 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00552904 mov [eax], esi
    CallAt(c, 0x0012AD40, 0x0055290B);  // 00552906 call 0x0012AD40
    c.esp = c.esp + 0x4u;  // 0055290B add esp, 0x04
    c.ecx = c.eax;  // 0055290E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00552915);  // 00552910 call 0x0011DD20
    Push(c, 0x7F5C08u);  // 00552915 push 0x7F5C08
    Push(c, c.ecx);  // 0055291A push ecx
    c.eax = c.esp;  // 0055291B mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0055291D mov [esp+0x24], esp
    W32(c.eax, c.ebp);  // 00552921 mov [eax], ebp
    CallAt(c, 0x0012AD40, 0x00552928);  // 00552923 call 0x0012AD40
    c.esp = c.esp + 0x4u;  // 00552928 add esp, 0x04
    c.ecx = c.eax;  // 0055292B mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00552932);  // 0055292D call 0x0011DD20
    Push(c, 0x7FC094u);  // 00552932 push 0x7FC094
    Push(c, c.ecx);  // 00552937 push ecx
    c.eax = c.esp;  // 00552938 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0055293A mov [esp+0x24], esp
    W32(c.eax, c.ebx);  // 0055293E mov [eax], ebx
    CallAt(c, 0x0012AD40, 0x00552945);  // 00552940 call 0x0012AD40
    c.esp = c.esp + 0x4u;  // 00552945 add esp, 0x04
    c.ecx = c.eax;  // 00552948 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0055294F);  // 0055294A call 0x0011DD20
    Push(c, 0x7F5BF8u);  // 0055294F push 0x7F5BF8
    Push(c, c.ecx);  // 00552954 push ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 00552955 mov ecx, [esp+0x4C]
    c.eax = c.esp;  // 00552959 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0055295B mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0055295F mov [eax], ecx
    CallAt(c, 0x0012AD40, 0x00552966);  // 00552961 call 0x0012AD40
    c.esp = c.esp + 0x4u;  // 00552966 add esp, 0x04
    c.ecx = c.eax;  // 00552969 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00552970);  // 0055296B call 0x0011DD20
    c.edx = R32(c.esp + 0x48u);  // 00552970 mov edx, [esp+0x48]
    Push(c, 0x7F5BE8u);  // 00552974 push 0x7F5BE8
    Push(c, c.ecx);  // 00552979 push ecx
    c.eax = c.esp;  // 0055297A mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0055297C mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 00552980 mov [eax], edx
    CallAt(c, 0x0012AD40, 0x00552987);  // 00552982 call 0x0012AD40
    c.esp = c.esp + 0x4u;  // 00552987 add esp, 0x04
    c.ecx = c.eax;  // 0055298A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00552991);  // 0055298C call 0x0011DD20
    Push(c, 0x7F5BD8u);  // 00552991 push 0x7F5BD8
    Push(c, c.ecx);  // 00552996 push ecx
    c.ecx = R32(c.esp + 0x54u);  // 00552997 mov ecx, [esp+0x54]
    c.eax = c.esp;  // 0055299B mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0055299D mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 005529A1 mov [eax], ecx
    CallAt(c, 0x0012AD40, 0x005529A8);  // 005529A3 call 0x0012AD40
    c.esp = c.esp + 0x4u;  // 005529A8 add esp, 0x04
    c.ecx = c.eax;  // 005529AB mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005529B2);  // 005529AD call 0x0011DD20
    c.edi = 0u;  // 005529B2 xor edi, edi
    c.ebx = 0x36B1A5u;  // 005529B4 mov ebx, 0x36B1A5
    c.ebp = 0x550560u;  // 005529B9 mov ebp, 0x550560
    c.edi = c.edi;  // 005529BE mov edi, edi
loc_005529C0:
    c.esi = 0u;  // 005529C0 xor esi, esi
loc_005529C2:
    c.edx = R32(c.esp + c.esi * 4 + 0x38u);  // 005529C2 mov edx, [esp+esi*4+0x38]
    Push(c, c.ecx);  // 005529C6 push ecx
    c.eax = c.esp;  // 005529C7 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005529C9 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 005529CD mov [eax], edx
    CallAt(c, 0x001951F0, 0x005529D4);  // 005529CF call 0x001951F0
    c.esp = c.esp + 0x4u;  // 005529D4 add esp, 0x04
    Push(c, c.ebx);  // 005529D7 push ebx
    Push(c, c.ecx);  // 005529D8 push ecx
    c.ecx = R32(c.esp + c.esi * 4 + 0x40u);  // 005529D9 mov ecx, [esp+esi*4+0x40]
    W32(c.eax, 0x0u);  // 005529DD mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 005529E3 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005529E5 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 005529E9 mov [eax], ecx
    CallAt(c, 0x001AD3F0, 0x005529F0);  // 005529EB call 0x001AD3F0
    c.xmm[0] = X86Xmm{};  // 005529F0 xorps xmm0, xmm0
    c.edx = R32(c.esp + c.esi * 4 + 0x40u);  // 005529F3 mov edx, [esp+esi*4+0x40]
    c.esp = c.esp + 0x4u;  // 005529F7 add esp, 0x04
    c.eax = c.esp;  // 005529FA mov eax, esp
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005529FC movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00552A02 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00552A08 movss [esp+0x38], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00552A0E movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00552A14 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00552A1A movss [esp+0x2C], xmm0
    W32(c.esp + 0x20u, c.esp);  // 00552A20 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 00552A24 mov [eax], edx
    CallAt(c, 0x0012AD40, 0x00552A2B);  // 00552A26 call 0x0012AD40
    Push(c, 0x0u);  // 00552A2B push 0x00
    c.ecx = c.esp + 0x34u;  // 00552A2D lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00552A31 push ecx
    c.ecx = R32(c.esp + c.esi * 4 + 0x44u);  // 00552A32 mov ecx, [esp+esi*4+0x44]
    c.edx = c.esp + 0x2Cu;  // 00552A36 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00552A3A push edx
    Push(c, c.eax);  // 00552A3B push eax
    c.eax = R32(c.esp + 0x24u);  // 00552A3C mov eax, [esp+0x24]
    Push(c, c.eax);  // 00552A40 push eax
    Push(c, c.ecx);  // 00552A41 push ecx
    CallAt(c, R32(0x9224F4u), 0x00552A48);  // 00552A42 call [0x009224F4]
    c.esp = c.esp + 0x1Cu;  // 00552A48 add esp, 0x1C
    c.esi = c.esi + 1u;  // 00552A4B inc esi
    if (int32_t(c.esi) < int32_t(0x6u)) goto loc_005529C2;  // 00552A4F jl 0x005529C2
    if (int32_t(c.edi) > int32_t(0x5u)) {  // 00552A58 jle 0x00552A5C
        c.edi = 0u;  // 00552A5A xor edi, edi
    }
    c.esi = R32(c.esp + c.edi * 4 + 0x38u);  // 00552A5C mov esi, [esp+edi*4+0x38]
    Push(c, 0x14u);  // 00552A60 push 0x14
    CallAt(c, R32(0x922928u), 0x00552A68);  // 00552A62 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00552A68 add esp, 0x04
    if (c.eax != 0) {  // 00552A6D jz 0x00552A87
        c.edx = R32(c.esp + 0x10u);  // 00552A6F mov edx, [esp+0x10]
        W32(c.eax, 0x7F4C8Cu);  // 00552A73 mov dword ptr [eax], 0x7F4C8C
        W32(c.eax + 0x4u, c.ebp);  // 00552A79 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 00552A7C mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00552A7F mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.edx);  // 00552A82 mov [eax+0x10], edx
        goto loc_00552A89;  // 00552A85 jmp 0x00552A89
    }
    c.eax = 0u;  // 00552A87 xor eax, eax
loc_00552A89:
    Push(c, 0x0u);  // 00552A89 push 0x00
    Push(c, c.eax);  // 00552A8B push eax
    Push(c, c.esi);  // 00552A8C push esi
    Push(c, 0x0u);  // 00552A8D push 0x00
    Push(c, 0x0u);  // 00552A8F push 0x00
    Push(c, 0x0u);  // 00552A91 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00552A99);  // 00552A93 call [0x0092216C]
    Push(c, 0x3F800000u);  // 00552A99 push 0x3F800000
    c.edi = c.edi + 1u;  // 00552A9E inc edi
    CallAt(c, 0x0011E4F0, 0x00552AA4);  // 00552A9F call 0x0011E4F0
    c.eax = R32(c.esp + 0x2Cu);  // 00552AA4 mov eax, [esp+0x2C]
    Push(c, 0x834EF0C2u);  // 00552AA8 push 0x834EF0C2
    Push(c, c.eax);  // 00552AAD push eax
    CallAt(c, R32(0x9221A4u), 0x00552AB4);  // 00552AAE call [0x009221A4]
    Push(c, 0x41000000u);  // 00552AB4 push 0x41000000
    CallAt(c, 0x0011E4F0, 0x00552ABE);  // 00552AB9 call 0x0011E4F0
    c.esp = c.esp + 0x28u;  // 00552ABE add esp, 0x28
    goto loc_005529C0;  // 00552AC1 jmp 0x005529C0
}

// BroLvl_kasserine_Event3HawkinsGetShot_Wait_552AD0 (00552AD0): the texts targetname, ev03_hawkins_get_shot_node01, crouch_to_hide, sniper_dead, hide_idle, hide_to_crouch; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, ScrHandle_GetString2C40, Scr_HashName, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, Scr_WaitTillArgs, DynArray_Resize, Scr_StartThread_ent_arrent_hash_vec_vec_b_str_KASSRINE, Scr_WaitTill, Scr_Free; the script interface's 0x9221CC, 0x922AC0, 0x922B20, 0x9224C0; an SEH frame
void BroLvl_kasserine_Event3HawkinsGetShot_Wait_552AD0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00552AD0 push 0xFFFFFFFF
    Push(c, 0x34B1CFu);  // 00552AD2 push 0x34B1CF
    c.eax = R32(c.fs_base);  // 00552AD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00552ADD push eax
    W32(c.fs_base, c.esp);  // 00552ADE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xA0u;  // 00552AE5 sub esp, 0xA0
    Push(c, c.ebx);  // 00552AEB push ebx
    Push(c, c.ebp);  // 00552AEC push ebp
    Push(c, c.esi);  // 00552AED push esi
    Push(c, c.edi);  // 00552AEE push edi
    Push(c, 0x82DDA8u);  // 00552AEF push 0x82DDA8
    c.ecx = c.esp + 0x30u;  // 00552AF4 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x00552AFD);  // 00552AF8 call 0x0011EB50
    c.ebx = 0u;  // 00552AFD xor ebx, ebx
    Push(c, 0x804448u);  // 00552AFF push 0x804448
    c.ecx = c.esp + 0x2Cu;  // 00552B04 lea ecx, [esp+0x2C]
    W32(c.esp + 0xBCu, c.ebx);  // 00552B08 mov [esp+0xBC], ebx
    CallAt(c, 0x0011EB50, 0x00552B14);  // 00552B0F call 0x0011EB50
    Push(c, c.ebx);  // 00552B14 push ebx
    Push(c, c.ebx);  // 00552B15 push ebx
    c.eax = c.esp + 0x34u;  // 00552B16 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00552B1A push eax
    c.ecx = c.esp + 0x34u;  // 00552B1B lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00552B1F push ecx
    W8(c.esp + 0xC8u, uint8_t(0x1u));  // 00552B20 mov byte ptr [esp+0xC8], 0x01
    CallAt(c, R32(0x9221CCu), 0x00552B2E);  // 00552B28 call [0x009221CC]
    c.edi = c.eax;  // 00552B2E mov edi, eax
    c.esp = c.esp + 0x10u;  // 00552B30 add esp, 0x10
    c.ecx = c.esp + 0x28u;  // 00552B36 lea ecx, [esp+0x28]
    if (c.edi == 0xFFFFFFFFu) c.edi = c.ebx;  // 00552B3A cmovz edi, ebx (flags of 00552B33 cmp edi, 0xFFFFFFFF)
    W8(c.esp + 0xB8u, uint8_t((c.ebx & 0xFF)));  // 00552B3D mov byte ptr [esp+0xB8], bl
    CallAt(c, 0x0011D640, 0x00552B49);  // 00552B44 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 00552B49 lea ecx, [esp+0x2C]
    W32(c.esp + 0xB8u, 0xFFFFFFFFu);  // 00552B4D mov dword ptr [esp+0xB8], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00552B5D);  // 00552B58 call 0x0011D640
    Push(c, 0x40000000u);  // 00552B5D push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00552B67);  // 00552B62 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 00552B67 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x4u;  // 00552B6D add esp, 0x04
    c.edx = c.esp + 0x28u;  // 00552B70 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00552B74 push edx
    c.ecx = c.ecx + 0x934u;  // 00552B75 add ecx, 0x934
    CallAt(c, 0x0011A170, 0x00552B80);  // 00552B7B call 0x0011A170
    c.esi = c.eax;  // 00552B80 mov esi, eax
    c.eax = c.esp + 0x58u;  // 00552B82 lea eax, [esp+0x58]
    Push(c, 0x804438u);  // 00552B86 push 0x804438
    Push(c, c.eax);  // 00552B8B push eax
    W32(c.esp + 0xC0u, 0x2u);  // 00552B8C mov dword ptr [esp+0xC0], 0x02
    CallAt(c, 0x0011D890, 0x00552B9C);  // 00552B97 call 0x0011D890
    c.ecx = c.esp + 0x1Cu;  // 00552B9C lea ecx, [esp+0x1C]
    Push(c, c.esi);  // 00552BA0 push esi
    Push(c, c.ecx);  // 00552BA1 push ecx
    c.ebp = c.eax;  // 00552BA2 mov ebp, eax
    CallAt(c, 0x0011D8B0, 0x00552BA9);  // 00552BA4 call 0x0011D8B0
    c.ecx = R32(0x921E04u);  // 00552BA9 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 00552BAF add esp, 0x10
    Push(c, c.eax);  // 00552BB2 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00552BB3 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00552BBE);  // 00552BB9 call 0x004641E0
    c.esi = c.eax;  // 00552BBE mov esi, eax
    Push(c, c.ebp);  // 00552BC0 push ebp
    c.edx = c.esp + 0x30u;  // 00552BC1 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00552BC5 push edx
    c.ecx = c.esi;  // 00552BC6 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00552BCD);  // 00552BC8 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00552BCD mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x2Cu);  // 00552BD0 mov eax, [esp+0x2C]
    if (c.eax == c.ecx) {  // 00552BD6 jnz 0x00552BF6
        c.eax = R32(c.ebp);  // 00552BD8 mov eax, [ebp]
        c.ecx = c.esp + 0x4Cu;  // 00552BDB lea ecx, [esp+0x4C]
        Push(c, c.ecx);  // 00552BDF push ecx
        c.edx = c.esp + 0x30u;  // 00552BE0 lea edx, [esp+0x30]
        Push(c, c.edx);  // 00552BE4 push edx
        c.ecx = c.esi;  // 00552BE5 mov ecx, esi
        W32(c.esp + 0x54u, c.eax);  // 00552BE7 mov [esp+0x54], eax
        W32(c.esp + 0x58u, c.ebx);  // 00552BEB mov [esp+0x58], ebx
        CallAt(c, 0x004608A0, 0x00552BF4);  // 00552BEF call 0x004608A0
        c.eax = R32(c.eax);  // 00552BF4 mov eax, [eax]
    }
    c.esi = R32(c.eax + 0xCu);  // 00552BF6 mov esi, [eax+0x0C]
    c.eax = c.esp + 0x84u;  // 00552BF9 lea eax, [esp+0x84]
    Push(c, c.edi);  // 00552C00 push edi
    Push(c, c.eax);  // 00552C01 push eax
    CallAt(c, R32(0x922AC0u), 0x00552C08);  // 00552C02 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 00552C08 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 00552C0A mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 00552C0E mov edx, [eax+0x04]
    c.ecx = R32(0x921E04u);  // 00552C11 mov ecx, [0x00921E04]
    W32(c.esp + 0x4Cu, c.edx);  // 00552C17 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 00552C1B mov eax, [eax+0x08]
    W32(c.esp + 0x50u, c.eax);  // 00552C1E mov [esp+0x50], eax
    c.edx = R32(c.ecx + 0x934u);  // 00552C22 mov edx, [ecx+0x934]
    Push(c, c.edx);  // 00552C28 push edx
    c.eax = c.esp + 0x84u;  // 00552C29 lea eax, [esp+0x84]
    Push(c, c.eax);  // 00552C30 push eax
    CallAt(c, R32(0x922B20u), 0x00552C37);  // 00552C31 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00552C37 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00552C39 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00552C3C mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.ecx);  // 00552C3F mov [esp+0x44], ecx
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 00552C43 movss xmm0, dword ptr [esp+0x44]
    c.ecx = R32(0x921E04u);  // 00552C49 mov ecx, [0x00921E04]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00552C4F movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x804434u));  // 00552C55 movss xmm0, dword ptr [0x00804434]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00552C5D movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x804430u));  // 00552C63 movss xmm0, dword ptr [0x00804430]
    Push(c, c.esi);  // 00552C6B push esi
    W32(c.esp + 0x4Cu, c.edx);  // 00552C6C mov [esp+0x4C], edx
    W32(c.esp + 0x50u, c.eax);  // 00552C70 mov [esp+0x50], eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00552C74 movss [esp+0x38], xmm0
    c.eax = R32(c.ecx + 0x934u);  // 00552C7A mov eax, [ecx+0x934]
    c.edx = c.esp + 0x54u;  // 00552C80 lea edx, [esp+0x54]
    Push(c, c.edx);  // 00552C84 push edx
    c.ecx = c.esp + 0x34u;  // 00552C85 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00552C89 push ecx
    Push(c, 0xCE00786Eu);  // 00552C8A push 0xCE00786E
    Push(c, c.eax);  // 00552C8F push eax
    CallAt(c, R32(0x9224C0u), 0x00552C96);  // 00552C90 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00552C96 add esp, 0x24
    c.ecx = c.esp + 0x28u;  // 00552C99 lea ecx, [esp+0x28]
    W32(c.esp + 0xB8u, 0xFFFFFFFFu);  // 00552C9D mov dword ptr [esp+0xB8], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00552CAD);  // 00552CA8 call 0x0011D640
    Push(c, c.ecx);  // 00552CAD push ecx
    c.eax = c.esp;  // 00552CAE mov eax, esp
    W32(c.eax, c.ebx);  // 00552CB0 mov [eax], ebx
    W32(c.esp + 0x18u, c.esp);  // 00552CB2 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00552CB6 push ecx
    c.eax = c.esp;  // 00552CB7 mov eax, esp
    W32(c.eax, c.ebx);  // 00552CB9 mov [eax], ebx
    c.edx = R32(0x921E04u);  // 00552CBB mov edx, [0x00921E04]
    W32(c.esp + 0x1Cu, c.esp);  // 00552CC1 mov [esp+0x1C], esp
    c.eax = 0x199A4u;  // 00552CC5 mov eax, 0x199A4
    Push(c, c.eax);  // 00552CCA push eax
    c.ecx = 0xCE00786Eu;  // 00552CCB mov ecx, 0xCE00786E
    Push(c, c.ecx);  // 00552CD0 push ecx
    Push(c, c.ecx);  // 00552CD1 push ecx
    c.ecx = R32(c.edx + 0x934u);  // 00552CD2 mov ecx, [edx+0x934]
    c.eax = c.esp;  // 00552CD8 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00552CDA mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00552CDE mov [eax], ecx
    CallAt(c, 0x0011E650, 0x00552CE5);  // 00552CE0 call 0x0011E650
    c.esp = c.esp + 0x14u;  // 00552CE5 add esp, 0x14
    W32(c.esp + 0x34u, c.ebx);  // 00552CE8 mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 00552CEC mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 00552CF0 mov [esp+0x3C], ebx
    Push(c, 0x4u);  // 00552CF4 push 0x04
    Push(c, 0x1u);  // 00552CF6 push 0x01
    c.ecx = c.esp + 0x3Cu;  // 00552CF8 lea ecx, [esp+0x3C]
    W32(c.esp + 0xC0u, 0x3u);  // 00552CFC mov dword ptr [esp+0xC0], 0x03
    CallAt(c, 0x00015A90, 0x00552D0C);  // 00552D07 call 0x00015A90
    c.edx = R32(0x921E04u);  // 00552D0C mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 00552D12 mov eax, [edx+0x934]
    c.ecx = R32(c.esp + 0x34u);  // 00552D18 mov ecx, [esp+0x34]
    W32(c.ecx, c.eax);  // 00552D1C mov [ecx], eax
    c.eax = R32(0x921E04u);  // 00552D1E mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 00552D25 jz 0x00552D2C
        c.ebp = c.eax + 0x4u;  // 00552D27 lea ebp, [eax+0x04]
        goto loc_00552D2E;  // 00552D2A jmp 0x00552D2E
    }
    c.ebp = 0u;  // 00552D2C xor ebp, ebp
loc_00552D2E:
    Push(c, 0x804424u);  // 00552D2E push 0x804424
    c.ecx = c.esp + 0x30u;  // 00552D33 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x00552D3C);  // 00552D37 call 0x0011EB50
    c.esi = c.eax;  // 00552D3C mov esi, eax
    c.edx = c.esp + 0x78u;  // 00552D3E lea edx, [esp+0x78]
    Push(c, c.edi);  // 00552D42 push edi
    Push(c, c.edx);  // 00552D43 push edx
    W8(c.esp + 0xC0u, uint8_t(0x4u));  // 00552D44 mov byte ptr [esp+0xC0], 0x04
    W8(c.esp + 0x1Bu, uint8_t((c.ebx & 0xFF)));  // 00552D4C mov byte ptr [esp+0x1B], bl
    CallAt(c, R32(0x922AC0u), 0x00552D56);  // 00552D50 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 00552D56 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00552D58 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00552D5B mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.ecx);  // 00552D5E mov [esp+0x48], ecx
    c.ecx = R32(0x921E04u);  // 00552D62 mov ecx, [0x00921E04]
    W32(c.esp + 0x4Cu, c.edx);  // 00552D68 mov [esp+0x4C], edx
    c.edx = R32(c.ecx + 0x934u);  // 00552D6C mov edx, [ecx+0x934]
    W32(c.esp + 0x50u, c.eax);  // 00552D72 mov [esp+0x50], eax
    Push(c, c.edx);  // 00552D76 push edx
    c.eax = c.esp + 0x90u;  // 00552D77 lea eax, [esp+0x90]
    Push(c, c.eax);  // 00552D7E push eax
    CallAt(c, R32(0x922B20u), 0x00552D85);  // 00552D7F call [0x00922B20]
    c.ecx = R32(c.eax);  // 00552D85 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00552D87 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00552D8A mov eax, [eax+0x08]
    c.esp = c.esp + 0x10u;  // 00552D8D add esp, 0x10
    W32(c.esp + 0x1Cu, c.ecx);  // 00552D90 mov [esp+0x1C], ecx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00552D94 movss xmm0, dword ptr [esp+0x1C]
    Push(c, c.esi);  // 00552D9A push esi
    W32(c.esp + 0x24u, c.edx);  // 00552D9B mov [esp+0x24], edx
    c.ecx = c.esp + 0x17u;  // 00552D9F lea ecx, [esp+0x17]
    Push(c, c.ecx);  // 00552DA3 push ecx
    W32(c.esp + 0x2Cu, c.eax);  // 00552DA4 mov [esp+0x2C], eax
    c.edx = c.esp + 0x48u;  // 00552DA8 lea edx, [esp+0x48]
    Push(c, c.edx);  // 00552DAC push edx
    c.eax = c.esp + 0x28u;  // 00552DAD lea eax, [esp+0x28]
    Push(c, c.eax);  // 00552DB1 push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00552DB2 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x804434u));  // 00552DB8 movss xmm0, dword ptr [0x00804434]
    c.ecx = c.esp + 0x24u;  // 00552DC0 lea ecx, [esp+0x24]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00552DC4 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x804430u));  // 00552DCA movss xmm0, dword ptr [0x00804430]
    Push(c, 0x804418u);  // 00552DD2 push 0x804418
    Push(c, c.ecx);  // 00552DD7 push ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00552DD8 movss [esp+0x3C], xmm0
    CallAt(c, 0x0011D890, 0x00552DE3);  // 00552DDE call 0x0011D890
    c.esp = c.esp + 0x8u;  // 00552DE3 add esp, 0x08
    Push(c, c.eax);  // 00552DE6 push eax
    c.edx = c.esp + 0x48u;  // 00552DE7 lea edx, [esp+0x48]
    Push(c, c.edx);  // 00552DEB push edx
    Push(c, c.ecx);  // 00552DEC push ecx
    c.ecx = R32(c.ebp);  // 00552DED mov ecx, [ebp]
    c.eax = c.esp;  // 00552DF0 mov eax, esp
    W32(c.esp + 0x74u, c.esp);  // 00552DF2 mov [esp+0x74], esp
    Push(c, 0x53B920u);  // 00552DF6 push 0x53B920
    Push(c, c.ebx);  // 00552DFB push ebx
    Push(c, c.ebx);  // 00552DFC push ebx
    Push(c, c.ebx);  // 00552DFD push ebx
    Push(c, c.ebx);  // 00552DFE push ebx
    W32(c.eax, c.ecx);  // 00552DFF mov [eax], ecx
    CallAt(c, 0x00565D30, 0x00552E06);  // 00552E01 call 0x00565D30
    c.esp = c.esp + 0x30u;  // 00552E06 add esp, 0x30
    c.ecx = c.esp + 0x2Cu;  // 00552E09 lea ecx, [esp+0x2C]
    W8(c.esp + 0xB8u, uint8_t(0x3u));  // 00552E0D mov byte ptr [esp+0xB8], 0x03
    CallAt(c, 0x0011D640, 0x00552E1A);  // 00552E15 call 0x0011D640
    c.eax = R32(0x921E04u);  // 00552E1A mov eax, [0x00921E04]
    if (c.eax != c.ebx) {  // 00552E21 jz 0x00552E28
        c.ecx = c.eax + 0x4u;  // 00552E23 lea ecx, [eax+0x04]
        goto loc_00552E2A;  // 00552E26 jmp 0x00552E2A
    }
    c.ecx = 0u;  // 00552E28 xor ecx, ecx
loc_00552E2A:
    c.edx = R32(c.ecx);  // 00552E2A mov edx, [ecx]
    c.eax = 0xA00232DDu;  // 00552E2C mov eax, 0xA00232DD
    Push(c, c.eax);  // 00552E31 push eax
    Push(c, c.ecx);  // 00552E32 push ecx
    c.eax = c.esp;  // 00552E33 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00552E35 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00552E39 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00552E40);  // 00552E3B call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00552E40 add esp, 0x04
    c.eax = c.esp;  // 00552E43 mov eax, esp
    W32(c.eax, c.ebx);  // 00552E45 mov [eax], ebx
    W32(c.esp + 0x18u, c.esp);  // 00552E47 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00552E4B push ecx
    c.eax = c.esp;  // 00552E4C mov eax, esp
    W32(c.eax, c.ebx);  // 00552E4E mov [eax], ebx
    W32(c.esp + 0x1Cu, c.esp);  // 00552E50 mov [esp+0x1C], esp
    c.eax = 0x199A4u;  // 00552E54 mov eax, 0x199A4
    Push(c, c.eax);  // 00552E59 push eax
    c.ecx = 0x7C70A61Eu;  // 00552E5A mov ecx, 0x7C70A61E
    Push(c, c.ecx);  // 00552E5F push ecx
    Push(c, c.ecx);  // 00552E60 push ecx
    c.ecx = R32(0x921E04u);  // 00552E61 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x934u);  // 00552E67 mov edx, [ecx+0x934]
    c.eax = c.esp;  // 00552E6D mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00552E6F mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00552E73 mov [eax], edx
    CallAt(c, 0x0011E650, 0x00552E7A);  // 00552E75 call 0x0011E650
    c.ecx = R32(0x921E04u);  // 00552E7A mov ecx, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 00552E80 add esp, 0x14
    c.eax = c.esp + 0x54u;  // 00552E83 lea eax, [esp+0x54]
    Push(c, c.eax);  // 00552E87 push eax
    c.ecx = c.ecx + 0x934u;  // 00552E88 add ecx, 0x934
    CallAt(c, 0x0011A170, 0x00552E93);  // 00552E8E call 0x0011A170
    c.esi = c.eax;  // 00552E93 mov esi, eax
    c.ecx = c.esp + 0x74u;  // 00552E95 lea ecx, [esp+0x74]
    Push(c, 0x804408u);  // 00552E99 push 0x804408
    Push(c, c.ecx);  // 00552E9E push ecx
    W8(c.esp + 0xC0u, uint8_t(0x5u));  // 00552E9F mov byte ptr [esp+0xC0], 0x05
    CallAt(c, 0x0011D890, 0x00552EAC);  // 00552EA7 call 0x0011D890
    c.edx = c.esp + 0x54u;  // 00552EAC lea edx, [esp+0x54]
    Push(c, c.esi);  // 00552EB0 push esi
    Push(c, c.edx);  // 00552EB1 push edx
    c.ebp = c.eax;  // 00552EB2 mov ebp, eax
    CallAt(c, 0x0011D8B0, 0x00552EB9);  // 00552EB4 call 0x0011D8B0
    c.ecx = R32(0x921E04u);  // 00552EB9 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x10u;  // 00552EBF add esp, 0x10
    Push(c, c.eax);  // 00552EC2 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00552EC3 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00552ECE);  // 00552EC9 call 0x004641E0
    c.esi = c.eax;  // 00552ECE mov esi, eax
    Push(c, c.ebp);  // 00552ED0 push ebp
    c.eax = c.esp + 0x30u;  // 00552ED1 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00552ED5 push eax
    c.ecx = c.esi;  // 00552ED6 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00552EDD);  // 00552ED8 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00552EDD mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x2Cu);  // 00552EE0 mov eax, [esp+0x2C]
    if (c.eax == c.ecx) {  // 00552EE6 jnz 0x00552F09
        c.ecx = R32(c.ebp);  // 00552EE8 mov ecx, [ebp]
        c.edx = c.esp + 0x14u;  // 00552EEB lea edx, [esp+0x14]
        Push(c, c.edx);  // 00552EEF push edx
        c.eax = c.esp + 0x94u;  // 00552EF0 lea eax, [esp+0x94]
        W32(c.esp + 0x18u, c.ecx);  // 00552EF7 mov [esp+0x18], ecx
        Push(c, c.eax);  // 00552EFB push eax
        c.ecx = c.esi;  // 00552EFC mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00552EFE mov [esp+0x20], ebx
        CallAt(c, 0x004608A0, 0x00552F07);  // 00552F02 call 0x004608A0
        c.eax = R32(c.eax);  // 00552F07 mov eax, [eax]
    }
    c.esi = R32(c.eax + 0xCu);  // 00552F09 mov esi, [eax+0x0C]
    c.ecx = c.esp + 0x98u;  // 00552F0C lea ecx, [esp+0x98]
    Push(c, c.edi);  // 00552F13 push edi
    Push(c, c.ecx);  // 00552F14 push ecx
    CallAt(c, R32(0x922AC0u), 0x00552F1B);  // 00552F15 call [0x00922AC0]
    c.edx = R32(c.eax);  // 00552F1B mov edx, [eax]
    W32(c.esp + 0x70u, c.edx);  // 00552F1D mov [esp+0x70], edx
    c.ecx = R32(c.eax + 0x4u);  // 00552F21 mov ecx, [eax+0x04]
    W32(c.esp + 0x74u, c.ecx);  // 00552F24 mov [esp+0x74], ecx
    c.edx = R32(c.eax + 0x8u);  // 00552F28 mov edx, [eax+0x08]
    c.eax = R32(0x921E04u);  // 00552F2B mov eax, [0x00921E04]
    W32(c.esp + 0x78u, c.edx);  // 00552F30 mov [esp+0x78], edx
    c.ecx = R32(c.eax + 0x934u);  // 00552F34 mov ecx, [eax+0x934]
    Push(c, c.ecx);  // 00552F3A push ecx
    c.edx = c.esp + 0xB0u;  // 00552F3B lea edx, [esp+0xB0]
    Push(c, c.edx);  // 00552F42 push edx
    CallAt(c, R32(0x922B20u), 0x00552F49);  // 00552F43 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00552F49 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00552F4B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00552F4E mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 00552F51 mov [esp+0x2C], ecx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00552F55 movss xmm0, dword ptr [esp+0x2C]
    c.ecx = R32(0x921E04u);  // 00552F5B mov ecx, [0x00921E04]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00552F61 movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(0x804434u));  // 00552F67 movss xmm0, dword ptr [0x00804434]
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00552F6F movss [esp+0x70], xmm0
    LoadSS(c, 0, R32(0x804430u));  // 00552F75 movss xmm0, dword ptr [0x00804430]
    Push(c, c.esi);  // 00552F7D push esi
    W32(c.esp + 0x34u, c.edx);  // 00552F7E mov [esp+0x34], edx
    W32(c.esp + 0x38u, c.eax);  // 00552F82 mov [esp+0x38], eax
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00552F86 movss [esp+0x78], xmm0
    c.eax = R32(c.ecx + 0x934u);  // 00552F8C mov eax, [ecx+0x934]
    c.edx = c.esp + 0x7Cu;  // 00552F92 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 00552F96 push edx
    c.ecx = c.esp + 0x74u;  // 00552F97 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 00552F9B push ecx
    Push(c, 0xCE00786Eu);  // 00552F9C push 0xCE00786E
    Push(c, c.eax);  // 00552FA1 push eax
    CallAt(c, R32(0x9224C0u), 0x00552FA8);  // 00552FA2 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00552FA8 add esp, 0x24
    c.ecx = c.esp + 0x54u;  // 00552FAB lea ecx, [esp+0x54]
    W8(c.esp + 0xB8u, uint8_t(0x3u));  // 00552FAF mov byte ptr [esp+0xB8], 0x03
    CallAt(c, 0x0011D640, 0x00552FBC);  // 00552FB7 call 0x0011D640
    Push(c, c.ecx);  // 00552FBC push ecx
    c.eax = c.esp;  // 00552FBD mov eax, esp
    W32(c.eax, c.ebx);  // 00552FBF mov [eax], ebx
    W32(c.esp + 0x18u, c.esp);  // 00552FC1 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00552FC5 push ecx
    c.eax = c.esp;  // 00552FC6 mov eax, esp
    W32(c.eax, c.ebx);  // 00552FC8 mov [eax], ebx
    c.edx = R32(0x921E04u);  // 00552FCA mov edx, [0x00921E04]
    W32(c.esp + 0x1Cu, c.esp);  // 00552FD0 mov [esp+0x1C], esp
    c.eax = 0x199A4u;  // 00552FD4 mov eax, 0x199A4
    Push(c, c.eax);  // 00552FD9 push eax
    c.ecx = 0xCE00786Eu;  // 00552FDA mov ecx, 0xCE00786E
    Push(c, c.ecx);  // 00552FDF push ecx
    Push(c, c.ecx);  // 00552FE0 push ecx
    c.ecx = R32(c.edx + 0x934u);  // 00552FE1 mov ecx, [edx+0x934]
    c.eax = c.esp;  // 00552FE7 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00552FE9 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00552FED mov [eax], ecx
    CallAt(c, 0x0011E650, 0x00552FF4);  // 00552FEF call 0x0011E650
    c.edx = R32(c.esp + 0x48u);  // 00552FF4 mov edx, [esp+0x48]
    Push(c, c.edx);  // 00552FF8 push edx
    W32(c.esp + 0xD0u, 0xFFFFFFFFu);  // 00552FF9 mov dword ptr [esp+0xD0], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x00553009);  // 00553004 call 0x002F5E10
    c.ecx = R32(c.esp + 0xC8u);  // 00553009 mov ecx, [esp+0xC8]
    c.esp = c.esp + 0x18u;  // 00553010 add esp, 0x18
    c.edi = Pop(c);  // 00553013 pop edi
    c.esi = Pop(c);  // 00553014 pop esi
    c.ebp = Pop(c);  // 00553015 pop ebp
    W32(c.fs_base, c.ecx);  // 00553016 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0055301D pop ebx
    c.esp = c.esp + 0xACu;  // 0055301E add esp, 0xAC
    return Ret(c);  // 00553024 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0053A370) { decomp::BroLvl_kasserine_Ev07DestroyBridge_WaitTill_53A370(ctx); }
DECOMP_FUNC(0053EF70) { decomp::BroLvl_kasserine_SetupSquad_WaitNotify_53EF70(ctx); }
DECOMP_FUNC(005489CD) { decomp::BroLvl_kasserine_WaitLoop_5489CD(ctx); }
DECOMP_FUNC(0054A6F0) { decomp::BroLvl_kasserine_Event6DestroySecondExit_WaitTillLoop_54A6F0(ctx); }
DECOMP_FUNC(00552480) { decomp::BroLvl_kasserine_Ev02GermanTruck_WaitLoop_552480(ctx); }
DECOMP_FUNC(00552AD0) { decomp::BroLvl_kasserine_Event3HawkinsGetShot_Wait_552AD0(ctx); }
