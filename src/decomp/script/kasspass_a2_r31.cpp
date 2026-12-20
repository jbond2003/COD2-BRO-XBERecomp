// script / KASSPASS mission section, agent 2 round 31: kasspass level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_kasserine_pass_AttachDriverPassenger (00513410): calls the script interface's GScr_GetTagOrigin ("tag_driver", "driver"), BroScr_SpawnDrone, the script interface's ScrEnt_SetAnimname ("driver"), the script interface's GScr_DetachAll, the script interface's GScr_GetTagOrigin ("tag_passenger", "passenger"), BroScr_SpawnDrone, the script interface's ScrEnt_SetAnimname ("passenger"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's ScrEnt_SetAnimname ("driver"), ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, the script interface's GScr_LinkToTagWithOffset ("tag_driver"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's ScrEnt_SetAnimname ("passenger"), ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, the script interface's GScr_LinkToTagWithOffset ("tag_passenger"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrCall_ScrEnt_GetGroupname, Scr_HashScriptString, EntArrayMap_Index_KASSPASS, DynArray_PushBack, ScrCall_ScrEnt_GetGroupname, Scr_HashScriptString, EntArrayMap_Index_KASSPASS, DynArray_PushBack, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x58 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_pass_JeepDriverUntilEnd, BroLvl_kasserine_pass_JeepPassengerUntilEnd; in an SEH frame, its script strings released
void BroLvl_kasserine_pass_AttachDriverPassenger(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00513410 push 0xFFFFFFFF
    Push(c, 0x3480C2u);  // 00513412 push 0x3480C2
    c.eax = R32(c.fs_base);  // 00513417 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0051341D push eax
    W32(c.fs_base, c.esp);  // 0051341E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 00513425 sub esp, 0x2C
    Push(c, c.ebx);  // 00513428 push ebx
    Push(c, c.ebp);  // 00513429 push ebp
    Push(c, c.esi);  // 0051342A push esi
    Push(c, c.edi);  // 0051342B push edi
    Push(c, 0x7F5C28u);  // 0051342C push 0x7F5C28
    c.ecx = c.esp + 0x14u;  // 00513431 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0051343A);  // 00513435 call 0x0011EB50
    c.eax = R32(0x922EC0u);  // 0051343A mov eax, [0x00922EC0]
    Push(c, c.eax);  // 0051343F push eax
    Push(c, c.ecx);  // 00513440 push ecx
    c.ecx = c.esp;  // 00513441 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00513443 mov [esp+0x20], esp
    Push(c, 0x7FC068u);  // 00513447 push 0x7FC068
    W32(c.esp + 0x50u, 0x0u);  // 0051344C mov dword ptr [esp+0x50], 0x00
    CallAt(c, 0x0011EB50, 0x00513459);  // 00513454 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00513459 movss xmm0, dword ptr [0x00922EB8]
    c.edi = R32(c.esp + 0x54u);  // 00513461 mov edi, [esp+0x54]
    c.ecx = c.esp + 0x18u;  // 00513465 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00513469 push ecx
    c.edx = c.esp + 0x30u;  // 0051346A lea edx, [esp+0x30]
    Push(c, c.edx);  // 0051346E push edx
    Push(c, c.edi);  // 0051346F push edi
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 00513470 mov byte ptr [esp+0x58], 0x01
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00513475 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0051347B movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00513481 movss [esp+0x40], xmm0
    CallAt(c, R32(0x92261Cu), 0x0051348D);  // 00513487 call [0x0092261C]
    c.ecx = R32(c.esp + 0x38u);  // 0051348D mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 00513491 mov edx, [esp+0x3C]
    c.eax = c.esp;  // 00513495 mov eax, esp
    W32(c.eax, c.ecx);  // 00513497 mov [eax], ecx
    c.ecx = R32(c.esp + 0x40u);  // 00513499 mov ecx, [esp+0x40]
    W32(c.eax + 0x4u, c.edx);  // 0051349D mov [eax+0x04], edx
    c.edx = c.esp + 0x30u;  // 005134A0 lea edx, [esp+0x30]
    Push(c, c.edx);  // 005134A4 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 005134A5 mov byte ptr [esp+0x5C], 0x00
    W32(c.eax + 0x8u, c.ecx);  // 005134AA mov [eax+0x08], ecx
    CallAt(c, 0x00169810, 0x005134B2);  // 005134AD call 0x00169810
    c.esi = R32(c.eax);  // 005134B2 mov esi, [eax]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 005134B4 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x18u;  // 005134B7 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 005134BA lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.esi);  // 005134BE mov [esp+0x14], esi
    W32(c.esp + 0x44u, c.ebx);  // 005134C2 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x005134CB);  // 005134C6 call 0x0011D640
    Push(c, 0x7FC068u);  // 005134CB push 0x7FC068
    c.ecx = c.esp + 0x14u;  // 005134D0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005134D9);  // 005134D4 call 0x0011EB50
    Push(c, c.ecx);  // 005134D9 push ecx
    c.eax = c.esp + 0x14u;  // 005134DA lea eax, [esp+0x14]
    c.ecx = c.esp;  // 005134DE mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 005134E0 mov [esp+0x20], esp
    Push(c, c.eax);  // 005134E4 push eax
    W32(c.esp + 0x4Cu, 0x2u);  // 005134E5 mov dword ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D5E0, 0x005134F2);  // 005134ED call 0x0011D5E0
    Push(c, c.esi);  // 005134F2 push esi
    CallAt(c, R32(0x922C44u), 0x005134F9);  // 005134F3 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005134F9 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005134FC lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebx);  // 00513500 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x00513509);  // 00513504 call 0x0011D640
    Push(c, c.esi);  // 00513509 push esi
    CallAt(c, R32(0x9224E0u), 0x00513510);  // 0051350A call [0x009224E0]
    c.esp = c.esp + 0x4u;  // 00513510 add esp, 0x04
    Push(c, 0x7F5C18u);  // 00513513 push 0x7F5C18
    c.ecx = c.esp + 0x14u;  // 00513518 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00513521);  // 0051351C call 0x0011EB50
    c.ecx = R32(0x922EC0u);  // 00513521 mov ecx, [0x00922EC0]
    Push(c, c.ecx);  // 00513527 push ecx
    Push(c, c.ecx);  // 00513528 push ecx
    c.ecx = c.esp;  // 00513529 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0051352B mov [esp+0x24], esp
    Push(c, 0x7FB8B4u);  // 0051352F push 0x7FB8B4
    W32(c.esp + 0x50u, 0x3u);  // 00513534 mov dword ptr [esp+0x50], 0x03
    CallAt(c, 0x0011EB50, 0x00513541);  // 0051353C call 0x0011EB50
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 00513541 mov byte ptr [esp+0x4C], 0x04
    LoadSS(c, 0, R32(0x922EB8u));  // 00513546 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x18u;  // 0051354E lea edx, [esp+0x18]
    Push(c, c.edx);  // 00513552 push edx
    c.eax = c.esp + 0x30u;  // 00513553 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00513557 push eax
    Push(c, c.edi);  // 00513558 push edi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00513559 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0051355F movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00513565 movss [esp+0x40], xmm0
    CallAt(c, R32(0x92261Cu), 0x00513571);  // 0051356B call [0x0092261C]
    c.edx = R32(c.esp + 0x38u);  // 00513571 mov edx, [esp+0x38]
    c.eax = R32(c.esp + 0x3Cu);  // 00513575 mov eax, [esp+0x3C]
    c.ecx = c.esp;  // 00513579 mov ecx, esp
    W32(c.ecx, c.edx);  // 0051357B mov [ecx], edx
    c.edx = R32(c.esp + 0x40u);  // 0051357D mov edx, [esp+0x40]
    W32(c.ecx + 0x4u, c.eax);  // 00513581 mov [ecx+0x04], eax
    c.eax = c.esp + 0x34u;  // 00513584 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00513588 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 00513589 mov byte ptr [esp+0x5C], 0x03
    W32(c.ecx + 0x8u, c.edx);  // 0051358E mov [ecx+0x08], edx
    CallAt(c, 0x00169810, 0x00513596);  // 00513591 call 0x00169810
    c.ebp = R32(c.eax);  // 00513596 mov ebp, [eax]
    c.esp = c.esp + 0x18u;  // 00513598 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0051359B lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.ebp);  // 0051359F mov [esp+0x18], ebp
    W32(c.esp + 0x44u, c.ebx);  // 005135A3 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x005135AC);  // 005135A7 call 0x0011D640
    Push(c, 0x7FB8B4u);  // 005135AC push 0x7FB8B4
    c.ecx = c.esp + 0x14u;  // 005135B1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005135BA);  // 005135B5 call 0x0011EB50
    Push(c, c.ecx);  // 005135BA push ecx
    c.edx = c.esp + 0x14u;  // 005135BB lea edx, [esp+0x14]
    c.ecx = c.esp;  // 005135BF mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005135C1 mov [esp+0x24], esp
    Push(c, c.edx);  // 005135C5 push edx
    W32(c.esp + 0x4Cu, 0x5u);  // 005135C6 mov dword ptr [esp+0x4C], 0x05
    CallAt(c, 0x0011D5E0, 0x005135D3);  // 005135CE call 0x0011D5E0
    Push(c, c.ebp);  // 005135D3 push ebp
    CallAt(c, R32(0x922C44u), 0x005135DA);  // 005135D4 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005135DA add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005135DD lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebx);  // 005135E1 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x005135EA);  // 005135E5 call 0x0011D640
    c.eax = c.esp + 0x30u;  // 005135EA lea eax, [esp+0x30]
    Push(c, c.edi);  // 005135EE push edi
    Push(c, c.eax);  // 005135EF push eax
    CallAt(c, R32(0x922BA0u), 0x005135F6);  // 005135F0 call [0x00922BA0]
    c.edx = R32(c.eax);  // 005135F6 mov edx, [eax]
    Push(c, c.ecx);  // 005135F8 push ecx
    c.ecx = c.esp;  // 005135F9 mov ecx, esp
    W32(c.ecx, c.edx);  // 005135FB mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 005135FD mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00513600 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00513603 mov [ecx+0x04], edx
    Push(c, c.esi);  // 00513606 push esi
    W32(c.ecx + 0x8u, c.eax);  // 00513607 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x00513610);  // 0051360A call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 00513610 add esp, 0x10
    Push(c, 0x7FC068u);  // 00513613 push 0x7FC068
    c.ecx = c.esp + 0x14u;  // 00513618 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00513621);  // 0051361C call 0x0011EB50
    Push(c, c.ecx);  // 00513621 push ecx
    c.edx = c.esp + 0x14u;  // 00513622 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00513626 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00513628 mov [esp+0x24], esp
    Push(c, c.edx);  // 0051362C push edx
    W32(c.esp + 0x4Cu, 0x6u);  // 0051362D mov dword ptr [esp+0x4C], 0x06
    CallAt(c, 0x0011D5E0, 0x0051363A);  // 00513635 call 0x0011D5E0
    Push(c, c.esi);  // 0051363A push esi
    CallAt(c, R32(0x922C44u), 0x00513641);  // 0051363B call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00513641 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00513644 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebx);  // 00513648 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x00513651);  // 0051364C call 0x0011D640
    c.eax = c.esp + 0x10u;  // 00513651 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00513655 push eax
    c.ecx = c.esp + 0x18u;  // 00513656 lea ecx, [esp+0x18]
    CallAt(c, 0x0011A170, 0x0051365F);  // 0051365A call 0x0011A170
    Push(c, c.eax);  // 0051365F push eax
    c.ecx = c.esp + 0x24u;  // 00513660 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00513664 push ecx
    W32(c.esp + 0x4Cu, 0x7u);  // 00513665 mov dword ptr [esp+0x4C], 0x07
    CallAt(c, 0x0011D8B0, 0x00513672);  // 0051366D call 0x0011D8B0
    c.ecx = R32(0x921DBCu);  // 00513672 mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 00513678 add esp, 0x08
    Push(c, c.eax);  // 0051367B push eax
    c.ecx = c.ecx + 0x238u;  // 0051367C add ecx, 0x238
    CallAt(c, 0x00461120, 0x00513687);  // 00513682 call 0x00461120
    Push(c, c.eax);  // 00513687 push eax
    Push(c, c.esi);  // 00513688 push esi
    CallAt(c, R32(0x9225F0u), 0x0051368F);  // 00513689 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0051368F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00513692 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebx);  // 00513696 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x0051369F);  // 0051369A call 0x0011D640
    Push(c, 0x7F5C28u);  // 0051369F push 0x7F5C28
    c.ecx = c.esp + 0x14u;  // 005136A4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005136AD);  // 005136A8 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005136AD xorps xmm0, xmm0
    Push(c, 0x0u);  // 005136B0 push 0x00
    c.edx = c.esp + 0x28u;  // 005136B2 lea edx, [esp+0x28]
    Push(c, c.edx);  // 005136B6 push edx
    c.eax = c.esp + 0x38u;  // 005136B7 lea eax, [esp+0x38]
    Push(c, c.eax);  // 005136BB push eax
    c.ecx = c.esp + 0x1Cu;  // 005136BC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005136C0 push ecx
    Push(c, c.edi);  // 005136C1 push edi
    Push(c, c.esi);  // 005136C2 push esi
    W32(c.esp + 0x5Cu, 0x8u);  // 005136C3 mov dword ptr [esp+0x5C], 0x08
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005136CB movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005136D1 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 005136D7 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005136DD movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005136E3 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005136E9 movss [esp+0x50], xmm0
    CallAt(c, R32(0x9224F4u), 0x005136F5);  // 005136EF call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005136F5 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 005136F8 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebx);  // 005136FC mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x00513705);  // 00513700 call 0x0011D640
    c.edx = c.esp + 0x30u;  // 00513705 lea edx, [esp+0x30]
    Push(c, c.edi);  // 00513709 push edi
    Push(c, c.edx);  // 0051370A push edx
    CallAt(c, R32(0x922BA0u), 0x00513711);  // 0051370B call [0x00922BA0]
    c.edx = R32(c.eax);  // 00513711 mov edx, [eax]
    Push(c, c.ecx);  // 00513713 push ecx
    c.ecx = c.esp;  // 00513714 mov ecx, esp
    W32(c.ecx, c.edx);  // 00513716 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00513718 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0051371B mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0051371E mov [ecx+0x04], edx
    Push(c, c.ebp);  // 00513721 push ebp
    W32(c.ecx + 0x8u, c.eax);  // 00513722 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0051372B);  // 00513725 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0051372B add esp, 0x10
    Push(c, 0x7FB8B4u);  // 0051372E push 0x7FB8B4
    c.ecx = c.esp + 0x14u;  // 00513733 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0051373C);  // 00513737 call 0x0011EB50
    Push(c, c.ecx);  // 0051373C push ecx
    c.edx = c.esp + 0x14u;  // 0051373D lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00513741 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00513743 mov [esp+0x24], esp
    Push(c, c.edx);  // 00513747 push edx
    W32(c.esp + 0x4Cu, 0x9u);  // 00513748 mov dword ptr [esp+0x4C], 0x09
    CallAt(c, 0x0011D5E0, 0x00513755);  // 00513750 call 0x0011D5E0
    Push(c, c.ebp);  // 00513755 push ebp
    CallAt(c, R32(0x922C44u), 0x0051375C);  // 00513756 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0051375C add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0051375F lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebx);  // 00513763 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x0051376C);  // 00513767 call 0x0011D640
    c.eax = c.esp + 0x10u;  // 0051376C lea eax, [esp+0x10]
    Push(c, c.eax);  // 00513770 push eax
    c.ecx = c.esp + 0x1Cu;  // 00513771 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011A170, 0x0051377A);  // 00513775 call 0x0011A170
    W32(c.esp + 0x44u, 0xAu);  // 0051377A mov dword ptr [esp+0x44], 0x0A
    Push(c, c.eax);  // 00513782 push eax
    c.ecx = c.esp + 0x24u;  // 00513783 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00513787 push ecx
    CallAt(c, 0x0011D8B0, 0x0051378D);  // 00513788 call 0x0011D8B0
    c.ecx = R32(0x921DBCu);  // 0051378D mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 00513793 add esp, 0x08
    Push(c, c.eax);  // 00513796 push eax
    c.ecx = c.ecx + 0x238u;  // 00513797 add ecx, 0x238
    CallAt(c, 0x00461120, 0x005137A2);  // 0051379D call 0x00461120
    Push(c, c.eax);  // 005137A2 push eax
    Push(c, c.ebp);  // 005137A3 push ebp
    CallAt(c, R32(0x9225F0u), 0x005137AA);  // 005137A4 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 005137AA add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005137AD lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebx);  // 005137B1 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x005137BA);  // 005137B5 call 0x0011D640
    Push(c, 0x7F5C18u);  // 005137BA push 0x7F5C18
    c.ecx = c.esp + 0x14u;  // 005137BF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005137C8);  // 005137C3 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005137C8 xorps xmm0, xmm0
    Push(c, 0x0u);  // 005137CB push 0x00
    c.edx = c.esp + 0x34u;  // 005137CD lea edx, [esp+0x34]
    Push(c, c.edx);  // 005137D1 push edx
    c.eax = c.esp + 0x2Cu;  // 005137D2 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 005137D6 push eax
    c.ecx = c.esp + 0x1Cu;  // 005137D7 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005137DB push ecx
    Push(c, c.edi);  // 005137DC push edi
    Push(c, c.ebp);  // 005137DD push ebp
    W32(c.esp + 0x5Cu, 0xBu);  // 005137DE mov dword ptr [esp+0x5C], 0x0B
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005137E6 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005137EC movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 005137F2 movss [esp+0x50], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005137F8 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005137FE movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00513804 movss [esp+0x44], xmm0
    CallAt(c, R32(0x9224F4u), 0x00513810);  // 0051380A call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 00513810 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00513813 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebx);  // 00513817 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x00513820);  // 0051381B call 0x0011D640
    Push(c, 0x10u);  // 00513820 push 0x10
    CallAt(c, R32(0x922928u), 0x00513828);  // 00513822 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00513828 add esp, 0x04
    if (c.eax != 0) {  // 0051382D jz 0x00513844
        W32(c.eax, 0x7F4A28u);  // 0051382F mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x50F760u);  // 00513835 mov dword ptr [eax+0x04], 0x50F760
        W32(c.eax + 0x8u, c.esi);  // 0051383C mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0051383F mov [eax+0x0C], edi
        goto loc_00513846;  // 00513842 jmp 0x00513846
    }
    c.eax = 0u;  // 00513844 xor eax, eax
loc_00513846:
    Push(c, 0x0u);  // 00513846 push 0x00
    Push(c, c.eax);  // 00513848 push eax
    Push(c, c.esi);  // 00513849 push esi
    Push(c, 0x0u);  // 0051384A push 0x00
    Push(c, 0x0u);  // 0051384C push 0x00
    Push(c, 0x0u);  // 0051384E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00513856);  // 00513850 call [0x0092216C]
    Push(c, 0x10u);  // 00513856 push 0x10
    CallAt(c, R32(0x922928u), 0x0051385E);  // 00513858 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0051385E add esp, 0x1C
    if (c.eax != 0) {  // 00513863 jz 0x0051387A
        W32(c.eax, 0x7F4A28u);  // 00513865 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x50F4A0u);  // 0051386B mov dword ptr [eax+0x04], 0x50F4A0
        W32(c.eax + 0x8u, c.ebp);  // 00513872 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.edi);  // 00513875 mov [eax+0x0C], edi
        goto loc_0051387C;  // 00513878 jmp 0x0051387C
    }
    c.eax = 0u;  // 0051387A xor eax, eax
loc_0051387C:
    Push(c, 0x0u);  // 0051387C push 0x00
    Push(c, c.eax);  // 0051387E push eax
    Push(c, c.ebp);  // 0051387F push ebp
    Push(c, 0x0u);  // 00513880 push 0x00
    Push(c, 0x0u);  // 00513882 push 0x00
    Push(c, 0x0u);  // 00513884 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0051388C);  // 00513886 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0051388C add esp, 0x18
    c.edx = c.esp + 0x10u;  // 0051388F lea edx, [esp+0x10]
    Push(c, c.edx);  // 00513893 push edx
    c.ecx = c.esp + 0x50u;  // 00513894 lea ecx, [esp+0x50]
    CallAt(c, 0x0011A030, 0x0051389D);  // 00513898 call 0x0011A030
    Push(c, c.eax);  // 0051389D push eax
    c.eax = c.esp + 0x24u;  // 0051389E lea eax, [esp+0x24]
    Push(c, c.eax);  // 005138A2 push eax
    W32(c.esp + 0x4Cu, 0xCu);  // 005138A3 mov dword ptr [esp+0x4C], 0x0C
    CallAt(c, 0x0011D8B0, 0x005138B0);  // 005138AB call 0x0011D8B0
    c.ecx = R32(0x921DBCu);  // 005138B0 mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 005138B6 add esp, 0x08
    Push(c, c.eax);  // 005138B9 push eax
    c.ecx = c.ecx + 0x934u;  // 005138BA add ecx, 0x934
    CallAt(c, 0x0052F760, 0x005138C5);  // 005138C0 call 0x0052F760
    c.ecx = c.esp + 0x14u;  // 005138C5 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005138C9 push ecx
    c.ecx = c.eax;  // 005138CA mov ecx, eax
    CallAt(c, 0x00015B50, 0x005138D1);  // 005138CC call 0x00015B50
    c.ecx = c.esp + 0x10u;  // 005138D1 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebx);  // 005138D5 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x005138DE);  // 005138D9 call 0x0011D640
    c.edx = c.esp + 0x14u;  // 005138DE lea edx, [esp+0x14]
    Push(c, c.edx);  // 005138E2 push edx
    c.ecx = c.esp + 0x50u;  // 005138E3 lea ecx, [esp+0x50]
    CallAt(c, 0x0011A030, 0x005138EC);  // 005138E7 call 0x0011A030
    Push(c, c.eax);  // 005138EC push eax
    c.eax = c.esp + 0x24u;  // 005138ED lea eax, [esp+0x24]
    Push(c, c.eax);  // 005138F1 push eax
    W32(c.esp + 0x4Cu, 0xDu);  // 005138F2 mov dword ptr [esp+0x4C], 0x0D
    CallAt(c, 0x0011D8B0, 0x005138FF);  // 005138FA call 0x0011D8B0
    c.ecx = R32(0x921DBCu);  // 005138FF mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 00513905 add esp, 0x08
    Push(c, c.eax);  // 00513908 push eax
    c.ecx = c.ecx + 0x934u;  // 00513909 add ecx, 0x934
    CallAt(c, 0x0052F760, 0x00513914);  // 0051390F call 0x0052F760
    c.ecx = c.esp + 0x18u;  // 00513914 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00513918 push ecx
    c.ecx = c.eax;  // 00513919 mov ecx, eax
    CallAt(c, 0x00015B50, 0x00513920);  // 0051391B call 0x00015B50
    c.ecx = c.esp + 0x14u;  // 00513920 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebx);  // 00513924 mov [esp+0x44], ebx
    CallAt(c, 0x0011D640, 0x0051392D);  // 00513928 call 0x0011D640
    Push(c, c.edi);  // 0051392D push edi
    CallAt(c, 0x0011DB20, 0x00513933);  // 0051392E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00513933 add esp, 0x04
    if (c.eax == 0) {  // 00513938 jnz 0x0051393F
        c.eax = 0x922E94u;  // 0051393A mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 0051393F push 0x2D315AF3
    c.ecx = c.eax;  // 00513944 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0051394B);  // 00513946 call 0x0045CD50
    c.ebx = c.eax;  // 0051394B mov ebx, eax
    c.eax = R32(c.ebx + 0x8u);  // 0051394D mov eax, [ebx+0x08]
    if (int32_t(c.eax) == 0) {  // 00513952 jnbe 0x0051395F
        Push(c, 0x4u);  // 00513954 push 0x04
        Push(c, 0x1u);  // 00513956 push 0x01
        c.ecx = c.ebx;  // 00513958 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0051395F);  // 0051395A call 0x00015A90
    }
    c.ebx = R32(c.ebx);  // 0051395F mov ebx, [ebx]
    Push(c, c.edi);  // 00513961 push edi
    W32(c.ebx, c.esi);  // 00513962 mov [ebx], esi
    CallAt(c, 0x0011DB20, 0x00513969);  // 00513964 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00513969 add esp, 0x04
    if (c.eax == 0) {  // 0051396E jnz 0x00513975
        c.eax = 0x922E94u;  // 00513970 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 00513975 push 0x2D315AF3
    c.ecx = c.eax;  // 0051397A mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00513981);  // 0051397C call 0x0045CD50
    c.esi = c.eax;  // 00513981 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 00513987 jnbe 0x00513994
        Push(c, 0x5u);  // 00513989 push 0x05
        Push(c, 0x2u);  // 0051398B push 0x02
        c.ecx = c.esi;  // 0051398D mov ecx, esi
        CallAt(c, 0x00015A90, 0x00513994);  // 0051398F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00513994 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 00513996 add eax, 0x04
    Push(c, 0xCu);  // 00513999 push 0x0C
    W32(c.eax, c.ebp);  // 0051399B mov [eax], ebp
    CallAt(c, R32(0x922928u), 0x005139A3);  // 0051399D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005139A3 add esp, 0x04
    if (c.eax != 0) {  // 005139A8 jz 0x005139BC
        W32(c.eax, 0x7F5BA0u);  // 005139AA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x50B8D0u);  // 005139B0 mov dword ptr [eax+0x04], 0x50B8D0
        W32(c.eax + 0x8u, c.edi);  // 005139B7 mov [eax+0x08], edi
        goto loc_005139BE;  // 005139BA jmp 0x005139BE
    }
    c.eax = 0u;  // 005139BC xor eax, eax
loc_005139BE:
    Push(c, 0x0u);  // 005139BE push 0x00
    Push(c, c.eax);  // 005139C0 push eax
    Push(c, c.edi);  // 005139C1 push edi
    Push(c, 0x0u);  // 005139C2 push 0x00
    Push(c, 0x0u);  // 005139C4 push 0x00
    Push(c, 0x0u);  // 005139C6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005139CE);  // 005139C8 call [0x0092216C]
    c.ecx = R32(c.esp + 0x54u);  // 005139CE mov ecx, [esp+0x54]
    c.esp = c.esp + 0x18u;  // 005139D2 add esp, 0x18
    c.edi = Pop(c);  // 005139D5 pop edi
    c.esi = Pop(c);  // 005139D6 pop esi
    c.ebp = Pop(c);  // 005139D7 pop ebp
    W32(c.fs_base, c.ecx);  // 005139D8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005139DF pop ebx
    c.esp = c.esp + 0x38u;  // 005139E0 add esp, 0x38
    return Ret(c);  // 005139E3 ret
}

// BroLvl_kasserine_pass_AttachPlayerToVehicle (005139F0): calls DynArray_Resize4_PROLOGUE (6 times), BroLvl_prologue_DynArray4_At, DynArray_Resize4_PROLOGUE, the script interface's GScr_GetTagOrigin ("tag_player", "tag_guy0", "passenger0"), BroScr_SpawnDrone, the script interface's ScrEnt_SetAnimname, ScrCall_ScrEnt_GetGroupname, Scr_HashScriptString, EntArrayMap_Index_KASSPASS, DynArray_PushBack, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, DynArray_PushBack, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, Scr_StartThread_ent_str_f_f_KASSPASS, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; sets to 1 the bytes +0x70, +0x70, +0x70 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_pass_StuartPassengerDrive; in an SEH frame, its script strings released
void BroLvl_kasserine_pass_AttachPlayerToVehicle(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005139F0 push 0xFFFFFFFF
    Push(c, 0x34810Cu);  // 005139F2 push 0x34810C
    c.eax = R32(c.fs_base);  // 005139F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005139FD push eax
    W32(c.fs_base, c.esp);  // 005139FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 00513A05 sub esp, 0x58
    Push(c, c.ebx);  // 00513A08 push ebx
    Push(c, c.ebp);  // 00513A09 push ebp
    c.ebp = 0u;  // 00513A0A xor ebp, ebp
    Push(c, c.esi);  // 00513A0C push esi
    Push(c, c.edi);  // 00513A0D push edi
    W32(c.esp + 0x38u, c.ebp);  // 00513A0E mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 00513A12 mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 00513A16 mov [esp+0x40], ebp
    c.eax = R32(c.esp + 0x7Cu);  // 00513A1A mov eax, [esp+0x7C]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x70u, c.ebp);  // 00513A20 mov [esp+0x70], ebp
    if (ua == ub) {  // 00513A24 jnz 0x00513A5D
        Push(c, 0x4u);  // 00513A26 push 0x04
        Push(c, 0x1u);  // 00513A28 push 0x01
        c.ecx = c.esp + 0x40u;  // 00513A2A lea ecx, [esp+0x40]
        CallAt(c, 0x0045CAD0, 0x00513A33);  // 00513A2E call 0x0045CAD0
        ua = R32(c.esp + 0x40u); ub = 0x1u;
        c.eax = R32(c.esp + 0x38u);  // 00513A38 mov eax, [esp+0x38]
        W32(c.eax, 0x2u);  // 00513A3C mov dword ptr [eax], 0x02
        if (ua <= ub) {  // 00513A42 jnbe 0x00513A55
            Push(c, 0x5u);  // 00513A44 push 0x05
            Push(c, 0x2u);  // 00513A46 push 0x02
            c.ecx = c.esp + 0x40u;  // 00513A48 lea ecx, [esp+0x40]
            CallAt(c, 0x0045CAD0, 0x00513A51);  // 00513A4C call 0x0045CAD0
            c.eax = R32(c.esp + 0x38u);  // 00513A51 mov eax, [esp+0x38]
        }
        c.eax = c.eax + 0x4u;  // 00513A55 add eax, 0x04
        goto loc_00513AE6;  // 00513A58 jmp 0x00513AE6
    }
    c.esi = 0x1u;  // 00513A5D mov esi, 0x01
    if (c.eax == c.esi) {  // 00513A64 jnz 0x00513A9E
        Push(c, 0x4u);  // 00513A66 push 0x04
        Push(c, c.esi);  // 00513A68 push esi
        c.ecx = c.esp + 0x40u;  // 00513A69 lea ecx, [esp+0x40]
        CallAt(c, 0x0045CAD0, 0x00513A72);  // 00513A6D call 0x0045CAD0
        ua = R32(c.esp + 0x40u); ub = c.esi;
        c.eax = R32(c.esp + 0x38u);  // 00513A76 mov eax, [esp+0x38]
        W32(c.eax, 0x2u);  // 00513A7A mov dword ptr [eax], 0x02
        if (ua <= ub) {  // 00513A80 jnbe 0x00513A93
            Push(c, 0x5u);  // 00513A82 push 0x05
            Push(c, 0x2u);  // 00513A84 push 0x02
            c.ecx = c.esp + 0x40u;  // 00513A86 lea ecx, [esp+0x40]
            CallAt(c, 0x0045CAD0, 0x00513A8F);  // 00513A8A call 0x0045CAD0
            c.eax = R32(c.esp + 0x38u);  // 00513A8F mov eax, [esp+0x38]
        }
        c.eax = c.eax + 0x4u;  // 00513A93 add eax, 0x04
        W32(c.eax, 0x5u);  // 00513A96 mov dword ptr [eax], 0x05
        goto loc_00513AEC;  // 00513A9C jmp 0x00513AEC
    }
    if (c.eax == 0x2u) {  // 00513AA1 jnz 0x00513AD7
        Push(c, 0x4u);  // 00513AA3 push 0x04
        Push(c, c.esi);  // 00513AA5 push esi
        c.ecx = c.esp + 0x40u;  // 00513AA6 lea ecx, [esp+0x40]
        CallAt(c, 0x0045CAD0, 0x00513AAF);  // 00513AAA call 0x0045CAD0
        ua = R32(c.esp + 0x40u); ub = c.esi;
        c.eax = R32(c.esp + 0x38u);  // 00513AB3 mov eax, [esp+0x38]
        W32(c.eax, 0x3u);  // 00513AB7 mov dword ptr [eax], 0x03
        if (ua <= ub) {  // 00513ABD jnbe 0x00513AD0
            Push(c, 0x5u);  // 00513ABF push 0x05
            Push(c, 0x2u);  // 00513AC1 push 0x02
            c.ecx = c.esp + 0x40u;  // 00513AC3 lea ecx, [esp+0x40]
            CallAt(c, 0x0045CAD0, 0x00513ACC);  // 00513AC7 call 0x0045CAD0
            c.eax = R32(c.esp + 0x38u);  // 00513ACC mov eax, [esp+0x38]
        }
        c.eax = c.eax + 0x4u;  // 00513AD0 add eax, 0x04
        W32(c.eax, c.esi);  // 00513AD3 mov [eax], esi
        goto loc_00513AEC;  // 00513AD5 jmp 0x00513AEC
    }
    if (c.eax != 0x3u) goto loc_00513AEC;  // 00513ADA jnz 0x00513AEC
    Push(c, c.ebp);  // 00513ADC push ebp
    c.ecx = c.esp + 0x3Cu;  // 00513ADD lea ecx, [esp+0x3C]
    CallAt(c, 0x0045CF10, 0x00513AE6);  // 00513AE1 call 0x0045CF10
loc_00513AE6:
    W32(c.eax, 0x7u);  // 00513AE6 mov dword ptr [eax], 0x07
loc_00513AEC:
    c.edx = R32(c.esp + 0x40u);  // 00513AEC mov edx, [esp+0x40]
    c.ebx = R32(c.esp + 0x78u);  // 00513AF0 mov ebx, [esp+0x78]
    c.eax = 0u;  // 00513AF4 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 00513AF8 setnle al
    if (c.eax == c.ebp) goto loc_00513DC1;  // 00513AFD jz 0x00513DC1
loc_00513B03:
    if (c.ebp < R32(c.esp + 0x40u)) {  // 00513B07 jnb 0x00513B12
        c.eax = R32(c.esp + 0x38u);  // 00513B09 mov eax, [esp+0x38]
        c.eax = c.eax + c.ebp * 4;  // 00513B0D lea eax, [eax+ebp*4]
        goto loc_00513B2A;  // 00513B10 jmp 0x00513B2A
    }
    c.eax = c.ebp + 0x1u;  // 00513B12 lea eax, [ebp+0x01]
    c.ecx = c.eax + 0x3u;  // 00513B15 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00513B18 push ecx
    Push(c, c.eax);  // 00513B19 push eax
    c.ecx = c.esp + 0x40u;  // 00513B1A lea ecx, [esp+0x40]
    CallAt(c, 0x0045CAD0, 0x00513B23);  // 00513B1E call 0x0045CAD0
    c.edx = R32(c.esp + 0x38u);  // 00513B23 mov edx, [esp+0x38]
    c.eax = c.edx + c.ebp * 4;  // 00513B27 lea eax, [edx+ebp*4]
loc_00513B2A:
    c.esi = R32(c.eax);  // 00513B2A mov esi, [eax]
    Push(c, 0x0u);  // 00513B2C push 0x00
    c.ecx = c.esp + 0x80u;  // 00513B2E lea ecx, [esp+0x80]
    W32(c.esp + 0x28u, c.esi);  // 00513B35 mov [esp+0x28], esi
    CallAt(c, 0x0011D5D0, 0x00513B3E);  // 00513B39 call 0x0011D5D0
    ua = c.esi; ub = 0x7u;
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 00513B41 mov byte ptr [esp+0x70], 0x01
    if (ua == ub) {  // 00513B46 jnz 0x00513B5B
        Push(c, 0x838A54u);  // 00513B48 push 0x838A54
        c.ecx = c.esp + 0x80u;  // 00513B4D lea ecx, [esp+0x80]
        CallAt(c, 0x0011DD20, 0x00513B59);  // 00513B54 call 0x0011DD20
        goto loc_00513B8E;  // 00513B59 jmp 0x00513B8E
    }
    Push(c, c.esi);  // 00513B5B push esi
    c.eax = c.esp + 0x1Cu;  // 00513B5C lea eax, [esp+0x1C]
    Push(c, 0x80188Cu);  // 00513B60 push 0x80188C
    Push(c, c.eax);  // 00513B65 push eax
    CallAt(c, 0x0011A7D0, 0x00513B6B);  // 00513B66 call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 00513B6B add esp, 0x0C
    Push(c, c.eax);  // 00513B6E push eax
    c.ecx = c.esp + 0x80u;  // 00513B6F lea ecx, [esp+0x80]
    W8(c.esp + 0x74u, uint8_t(0x2u));  // 00513B76 mov byte ptr [esp+0x74], 0x02
    CallAt(c, 0x0011D600, 0x00513B80);  // 00513B7B call 0x0011D600
    c.ecx = c.esp + 0x18u;  // 00513B80 lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 00513B84 mov byte ptr [esp+0x70], 0x01
    CallAt(c, 0x0011D640, 0x00513B8E);  // 00513B89 call 0x0011D640
loc_00513B8E:
    Push(c, c.esi);  // 00513B8E push esi
    c.ecx = c.esp + 0x18u;  // 00513B8F lea ecx, [esp+0x18]
    Push(c, 0x801880u);  // 00513B93 push 0x801880
    Push(c, c.ecx);  // 00513B98 push ecx
    CallAt(c, 0x0011A7D0, 0x00513B9E);  // 00513B99 call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 00513B9E add esp, 0x0C
    c.edx = R32(0x922EC0u);  // 00513BA1 mov edx, [0x00922EC0]
    Push(c, c.edx);  // 00513BA7 push edx
    Push(c, c.ecx);  // 00513BA8 push ecx
    c.eax = c.esp + 0x1Cu;  // 00513BA9 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 00513BAD mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00513BAF mov [esp+0x18], esp
    Push(c, c.eax);  // 00513BB3 push eax
    W8(c.esp + 0x7Cu, uint8_t(0x3u));  // 00513BB4 mov byte ptr [esp+0x7C], 0x03
    CallAt(c, 0x0011D5E0, 0x00513BBE);  // 00513BB9 call 0x0011D5E0
    LoadSS(c, 0, R32(0x922EB8u));  // 00513BBE movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x84u;  // 00513BC6 lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 00513BCD push ecx
    c.edx = c.esp + 0x50u;  // 00513BCE lea edx, [esp+0x50]
    Push(c, c.edx);  // 00513BD2 push edx
    Push(c, c.ebx);  // 00513BD3 push ebx
    W8(c.esp + 0x84u, uint8_t(0x4u));  // 00513BD4 mov byte ptr [esp+0x84], 0x04
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00513BDC movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00513BE2 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00513BE8 movss [esp+0x60], xmm0
    CallAt(c, R32(0x92261Cu), 0x00513BF4);  // 00513BEE call [0x0092261C]
    c.ecx = R32(c.esp + 0x58u);  // 00513BF4 mov ecx, [esp+0x58]
    c.edx = R32(c.esp + 0x5Cu);  // 00513BF8 mov edx, [esp+0x5C]
    c.eax = c.esp;  // 00513BFC mov eax, esp
    W32(c.eax, c.ecx);  // 00513BFE mov [eax], ecx
    c.ecx = R32(c.esp + 0x60u);  // 00513C00 mov ecx, [esp+0x60]
    W32(c.eax + 0x4u, c.edx);  // 00513C04 mov [eax+0x04], edx
    c.edx = c.esp + 0x3Cu;  // 00513C07 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00513C0B push edx
    W8(c.esp + 0x88u, uint8_t(0x3u));  // 00513C0C mov byte ptr [esp+0x88], 0x03
    W32(c.eax + 0x8u, c.ecx);  // 00513C14 mov [eax+0x08], ecx
    CallAt(c, 0x00169810, 0x00513C1C);  // 00513C17 call 0x00169810
    c.esi = R32(c.eax);  // 00513C1C mov esi, [eax]
    c.esp = c.esp + 0x14u;  // 00513C1E add esp, 0x14
    c.eax = c.esp + 0x18u;  // 00513C21 lea eax, [esp+0x18]
    c.ecx = c.esp;  // 00513C25 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00513C27 mov [esp+0x30], esp
    Push(c, c.eax);  // 00513C2B push eax
    W32(c.esp + 0x18u, c.esi);  // 00513C2C mov [esp+0x18], esi
    CallAt(c, 0x0011D5E0, 0x00513C35);  // 00513C30 call 0x0011D5E0
    Push(c, c.esi);  // 00513C35 push esi
    CallAt(c, R32(0x922C44u), 0x00513C3C);  // 00513C36 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00513C3C add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00513C3F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00513C43 push ecx
    c.ecx = c.esp + 0x7Cu;  // 00513C44 lea ecx, [esp+0x7C]
    CallAt(c, 0x0011A030, 0x00513C4D);  // 00513C48 call 0x0011A030
    Push(c, c.eax);  // 00513C4D push eax
    c.edx = c.esp + 0x34u;  // 00513C4E lea edx, [esp+0x34]
    Push(c, c.edx);  // 00513C52 push edx
    W8(c.esp + 0x78u, uint8_t(0x5u));  // 00513C53 mov byte ptr [esp+0x78], 0x05
    CallAt(c, 0x0011D8B0, 0x00513C5D);  // 00513C58 call 0x0011D8B0
    c.ecx = R32(0x921DBCu);  // 00513C5D mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 00513C63 add esp, 0x08
    Push(c, c.eax);  // 00513C66 push eax
    c.ecx = c.ecx + 0x934u;  // 00513C67 add ecx, 0x934
    CallAt(c, 0x0052F760, 0x00513C72);  // 00513C6D call 0x0052F760
    c.ecx = c.esp + 0x10u;  // 00513C72 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00513C76 push ecx
    c.ecx = c.eax;  // 00513C77 mov ecx, eax
    CallAt(c, 0x00015B50, 0x00513C7E);  // 00513C79 call 0x00015B50
    c.ecx = c.esp + 0x1Cu;  // 00513C7E lea ecx, [esp+0x1C]
    W8(c.esp + 0x70u, uint8_t(0x3u));  // 00513C82 mov byte ptr [esp+0x70], 0x03
    CallAt(c, 0x0011D640, 0x00513C8C);  // 00513C87 call 0x0011D640
    Push(c, c.ebx);  // 00513C8C push ebx
    CallAt(c, 0x0011DB20, 0x00513C92);  // 00513C8D call 0x0011DB20
    c.edi = c.eax;  // 00513C92 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00513C94 add esp, 0x04
    if (c.edi == 0) {  // 00513C99 jnz 0x00513CA0
        c.edi = 0x922E94u;  // 00513C9B mov edi, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 00513CA0 push 0x2D315AF3
    c.ecx = c.edi;  // 00513CA5 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00513CAC);  // 00513CA7 call 0x0011DB70
    c.ecx = 0u;  // 00513CAC xor ecx, ecx
    if (c.eax == c.ecx) {  // 00513CB0 jnz 0x00513CE0
        W32(c.esp + 0x50u, c.ecx);  // 00513CB2 mov [esp+0x50], ecx
        W32(c.esp + 0x54u, c.ecx);  // 00513CB6 mov [esp+0x54], ecx
        W32(c.esp + 0x58u, c.ecx);  // 00513CBA mov [esp+0x58], ecx
        c.edx = c.esp + 0x50u;  // 00513CBE lea edx, [esp+0x50]
        Push(c, c.edx);  // 00513CC2 push edx
        Push(c, 0x2D315AF3u);  // 00513CC3 push 0x2D315AF3
        c.ecx = c.edi;  // 00513CC8 mov ecx, edi
        W8(c.esp + 0x78u, uint8_t(0x6u));  // 00513CCA mov byte ptr [esp+0x78], 0x06
        CallAt(c, 0x0045CC80, 0x00513CD4);  // 00513CCF call 0x0045CC80
        W8(c.esp + 0x70u, uint8_t(0x3u));  // 00513CD4 mov byte ptr [esp+0x70], 0x03
        c.esp = c.esp;  // 00513CD9 lea esp, [esp]
    }
    c.ecx = R32(c.eax);  // 00513CE0 mov ecx, [eax]
    c.eax = c.esp + 0x10u;  // 00513CE2 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00513CE6 push eax
    CallAt(c, 0x00015B50, 0x00513CEC);  // 00513CE7 call 0x00015B50
    c.ecx = c.esp + 0x5Cu;  // 00513CEC lea ecx, [esp+0x5C]
    Push(c, c.ebx);  // 00513CF0 push ebx
    Push(c, c.ecx);  // 00513CF1 push ecx
    CallAt(c, R32(0x922BA0u), 0x00513CF8);  // 00513CF2 call [0x00922BA0]
    Push(c, c.ecx);  // 00513CF8 push ecx
    c.ecx = R32(c.eax);  // 00513CF9 mov ecx, [eax]
    c.edx = c.esp;  // 00513CFB mov edx, esp
    W32(c.edx, c.ecx);  // 00513CFD mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00513CFF mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00513D02 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 00513D05 mov [edx+0x04], ecx
    Push(c, c.esi);  // 00513D08 push esi
    W32(c.edx + 0x8u, c.eax);  // 00513D09 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x00513D12);  // 00513D0C call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 00513D12 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 00513D15 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00513D19 push ecx
    c.ecx = c.esp + 0x14u;  // 00513D1A lea ecx, [esp+0x14]
    CallAt(c, 0x0011A170, 0x00513D23);  // 00513D1E call 0x0011A170
    Push(c, c.eax);  // 00513D23 push eax
    c.edx = c.esp + 0x38u;  // 00513D24 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00513D28 push edx
    W8(c.esp + 0x78u, uint8_t(0x7u));  // 00513D29 mov byte ptr [esp+0x78], 0x07
    CallAt(c, 0x0011D8B0, 0x00513D33);  // 00513D2E call 0x0011D8B0
    c.ecx = R32(0x921DBCu);  // 00513D33 mov ecx, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 00513D39 add esp, 0x08
    Push(c, c.eax);  // 00513D3C push eax
    c.ecx = c.ecx + 0x238u;  // 00513D3D add ecx, 0x238
    CallAt(c, 0x00461120, 0x00513D48);  // 00513D43 call 0x00461120
    Push(c, c.eax);  // 00513D48 push eax
    Push(c, c.esi);  // 00513D49 push esi
    CallAt(c, R32(0x9225F0u), 0x00513D50);  // 00513D4A call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 00513D50 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 00513D53 lea ecx, [esp+0x20]
    W8(c.esp + 0x70u, uint8_t(0x3u));  // 00513D57 mov byte ptr [esp+0x70], 0x03
    CallAt(c, 0x0011D640, 0x00513D61);  // 00513D5C call 0x0011D640
    c.eax = c.esp + 0x7Cu;  // 00513D61 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 00513D65 push eax
    c.ecx = c.esp + 0x28u;  // 00513D66 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00513D6A push ecx
    c.edx = c.esp + 0x80u;  // 00513D6B lea edx, [esp+0x80]
    Push(c, c.edx);  // 00513D72 push edx
    Push(c, c.ecx);  // 00513D73 push ecx
    c.eax = c.esp;  // 00513D74 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00513D76 mov [esp+0x3C], esp
    Push(c, 0x50F170u);  // 00513D7A push 0x50F170
    Push(c, 0x0u);  // 00513D7F push 0x00
    Push(c, 0x0u);  // 00513D81 push 0x00
    Push(c, 0x0u);  // 00513D83 push 0x00
    Push(c, 0x0u);  // 00513D85 push 0x00
    W32(c.eax, c.esi);  // 00513D87 mov [eax], esi
    CallAt(c, 0x0052C6D0, 0x00513D8E);  // 00513D89 call 0x0052C6D0
    c.esp = c.esp + 0x24u;  // 00513D8E add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 00513D91 lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 00513D95 mov byte ptr [esp+0x70], 0x01
    CallAt(c, 0x0011D640, 0x00513D9F);  // 00513D9A call 0x0011D640
    c.ecx = c.esp + 0x7Cu;  // 00513D9F lea ecx, [esp+0x7C]
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 00513DA3 mov byte ptr [esp+0x70], 0x00
    CallAt(c, 0x0011D640, 0x00513DAD);  // 00513DA8 call 0x0011D640
    c.edx = R32(c.esp + 0x40u);  // 00513DAD mov edx, [esp+0x40]
    c.ebp = c.ebp + 1u;  // 00513DB1 inc ebp
    c.eax = 0u;  // 00513DB2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(c.edx)) ? 1u : 0u);  // 00513DB6 setl al
    if (c.eax != 0) goto loc_00513B03;  // 00513DBB jnz 0x00513B03
loc_00513DC1:
    Push(c, 0xCu);  // 00513DC1 push 0x0C
    CallAt(c, R32(0x922928u), 0x00513DC9);  // 00513DC3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00513DC9 add esp, 0x04
    if (c.eax != 0) {  // 00513DCE jz 0x00513DE2
        W32(c.eax, 0x7F5BA0u);  // 00513DD0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x50B8D0u);  // 00513DD6 mov dword ptr [eax+0x04], 0x50B8D0
        W32(c.eax + 0x8u, c.ebx);  // 00513DDD mov [eax+0x08], ebx
        goto loc_00513DE4;  // 00513DE0 jmp 0x00513DE4
    }
    c.eax = 0u;  // 00513DE2 xor eax, eax
loc_00513DE4:
    Push(c, 0x0u);  // 00513DE4 push 0x00
    Push(c, c.eax);  // 00513DE6 push eax
    Push(c, c.ebx);  // 00513DE7 push ebx
    Push(c, 0x0u);  // 00513DE8 push 0x00
    Push(c, 0x0u);  // 00513DEA push 0x00
    Push(c, 0x0u);  // 00513DEC push 0x00
    CallAt(c, R32(0x92216Cu), 0x00513DF4);  // 00513DEE call [0x0092216C]
    c.eax = R32(c.esp + 0x50u);  // 00513DF4 mov eax, [esp+0x50]
    c.esp = c.esp + 0x18u;  // 00513DF8 add esp, 0x18
    ua = c.eax;
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 00513DFD mov dword ptr [esp+0x70], 0xFFFFFFFF
    if (ua != 0) {  // 00513E05 jz 0x00513E10
        Push(c, c.eax);  // 00513E07 push eax
        CallAt(c, 0x002F5E10, 0x00513E0D);  // 00513E08 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00513E0D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x68u);  // 00513E10 mov ecx, [esp+0x68]
    c.edi = Pop(c);  // 00513E14 pop edi
    c.esi = Pop(c);  // 00513E15 pop esi
    c.ebp = Pop(c);  // 00513E16 pop ebp
    W32(c.fs_base, c.ecx);  // 00513E17 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00513E1E pop ebx
    c.esp = c.esp + 0x64u;  // 00513E1F add esp, 0x64
    return Ret(c);  // 00513E22 ret
}

// BroLvl_kasserine_pass_SetupWalkDrones (00518F50): calls StringMap_Index_PROLOGUE_461120 ("kasspass_walk_drones"), HashMap_Index_PROLOGUE_4642B0 ("c_1stinfafr_lod1_multi_4"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_4642B0 ("c_1stinfafr_lod1_multi_4"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_4642B0 ("worldmodel_m1"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_4642B0 ("G_TOMP_world"), StringMap_Index_PROLOGUE_461230, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_KASSPASS_530090, EntArrayMap_Index_KASSPASS_52F830, DynArray_Reserve_KASSPASS, HashMap_Index_KASSPASS_530090, EntArrayMap_Index_KASSPASS_52F830, DynArray_Reserve_KASSPASS, HashMap_Index_KASSPASS_530090, EntArrayMap_Index_KASSPASS_52F830, DynArray_Reserve_KASSPASS, StringMap_Index_PROLOGUE_461120 ("kasspass_walk_drones"), HashMap_Index_PROLOGUE_4642B0 ("c_1stInfafr_Multi_4"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_4642B0 ("c_1stInfafr_Multi_4"), StringMap_Index_PROLOGUE_461230, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4642B0 ("worldmodel_m1"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_4642B0 ("G_TOMP_world"), StringMap_Index_PROLOGUE_461230, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, HashMap_Index_KASSPASS_530090, EntArrayMap_Index_KASSPASS_52F830, DynArray_Reserve_KASSPASS
void BroLvl_kasserine_pass_SetupWalkDrones(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x10u;  // 00518F50 sub esp, 0x10
    c.ecx = R32(0x921DBCu);  // 00518F53 mov ecx, [0x00921DBC]
    Push(c, c.ebp);  // 00518F59 push ebp
    Push(c, c.esi);  // 00518F5A push esi
    Push(c, c.edi);  // 00518F5B push edi
    Push(c, 0x7FFA40u);  // 00518F5C push 0x7FFA40
    c.eax = c.esp + 0x10u;  // 00518F61 lea eax, [esp+0x10]
    c.esi = 0x8B756127u;  // 00518F65 mov esi, 0x8B756127
    Push(c, c.eax);  // 00518F6A push eax
    c.ecx = c.ecx + 0x238u;  // 00518F6B add ecx, 0x238
    W32(c.esp + 0x14u, c.esi);  // 00518F71 mov [esp+0x14], esi
    CallAt(c, 0x00461120, 0x00518F7A);  // 00518F75 call 0x00461120
    c.ecx = c.eax;  // 00518F7A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00518F81);  // 00518F7C call 0x0011DD20
    Push(c, 0x801BACu);  // 00518F81 push 0x801BAC
    c.ecx = c.esp + 0x10u;  // 00518F86 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00518F8A push ecx
    c.ecx = R32(0x921DBCu);  // 00518F8B mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x1Cu;  // 00518F91 lea edx, [esp+0x1C]
    c.edi = 0u;  // 00518F95 xor edi, edi
    Push(c, c.edx);  // 00518F97 push edx
    c.ecx = c.ecx + 0x814u;  // 00518F98 add ecx, 0x814
    W32(c.esp + 0x18u, c.edi);  // 00518F9E mov [esp+0x18], edi
    W32(c.esp + 0x20u, c.esi);  // 00518FA2 mov [esp+0x20], esi
    CallAt(c, 0x004642B0, 0x00518FAB);  // 00518FA6 call 0x004642B0
    c.ecx = c.eax;  // 00518FAB mov ecx, eax
    CallAt(c, 0x00461230, 0x00518FB2);  // 00518FAD call 0x00461230
    c.ecx = c.eax;  // 00518FB2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00518FB9);  // 00518FB4 call 0x0011DD20
    Push(c, 0x801BACu);  // 00518FB9 push 0x801BAC
    c.eax = c.esp + 0x18u;  // 00518FBE lea eax, [esp+0x18]
    Push(c, c.eax);  // 00518FC2 push eax
    c.ecx = c.esp + 0x14u;  // 00518FC3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00518FC7 push ecx
    c.ecx = R32(0x921DBCu);  // 00518FC8 mov ecx, [0x00921DBC]
    c.ebp = 0x1u;  // 00518FCE mov ebp, 0x01
    c.ecx = c.ecx + 0x814u;  // 00518FD3 add ecx, 0x814
    W32(c.esp + 0x20u, c.ebp);  // 00518FD9 mov [esp+0x20], ebp
    W32(c.esp + 0x18u, c.esi);  // 00518FDD mov [esp+0x18], esi
    CallAt(c, 0x004642B0, 0x00518FE6);  // 00518FE1 call 0x004642B0
    c.ecx = c.eax;  // 00518FE6 mov ecx, eax
    CallAt(c, 0x00461230, 0x00518FED);  // 00518FE8 call 0x00461230
    c.ecx = c.eax;  // 00518FED mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00518FF4);  // 00518FEF call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 00518FF4 mov ecx, [0x00921DBC]
    Push(c, 0x7F8584u);  // 00518FFA push 0x7F8584
    c.edx = c.esp + 0x18u;  // 00518FFF lea edx, [esp+0x18]
    Push(c, c.edx);  // 00519003 push edx
    c.eax = c.esp + 0x14u;  // 00519004 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00519008 push eax
    c.ecx = c.ecx + 0x274u;  // 00519009 add ecx, 0x274
    W32(c.esp + 0x20u, c.edi);  // 0051900F mov [esp+0x20], edi
    W32(c.esp + 0x18u, c.esi);  // 00519013 mov [esp+0x18], esi
    CallAt(c, 0x004642B0, 0x0051901C);  // 00519017 call 0x004642B0
    c.ecx = c.eax;  // 0051901C mov ecx, eax
    CallAt(c, 0x00461230, 0x00519023);  // 0051901E call 0x00461230
    c.ecx = c.eax;  // 00519023 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051902A);  // 00519025 call 0x0011DD20
    Push(c, 0x7F8574u);  // 0051902A push 0x7F8574
    c.ecx = c.esp + 0x18u;  // 0051902F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00519033 push ecx
    c.ecx = R32(0x921DBCu);  // 00519034 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x14u;  // 0051903A lea edx, [esp+0x14]
    Push(c, c.edx);  // 0051903E push edx
    c.ecx = c.ecx + 0x274u;  // 0051903F add ecx, 0x274
    W32(c.esp + 0x20u, c.ebp);  // 00519045 mov [esp+0x20], ebp
    W32(c.esp + 0x18u, c.esi);  // 00519049 mov [esp+0x18], esi
    CallAt(c, 0x004642B0, 0x00519052);  // 0051904D call 0x004642B0
    c.ecx = c.eax;  // 00519052 mov ecx, eax
    CallAt(c, 0x00461230, 0x00519059);  // 00519054 call 0x00461230
    c.ecx = c.eax;  // 00519059 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00519060);  // 0051905B call 0x0011DD20
    c.edi = R32(0x921DBCu);  // 00519060 mov edi, [0x00921DBC]
    c.eax = c.esp + 0x14u;  // 00519066 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0051906A push eax
    c.ecx = c.esp + 0x10u;  // 0051906B lea ecx, [esp+0x10]
    c.edi = c.edi + 0x7C8u;  // 0051906F add edi, 0x7C8
    Push(c, c.ecx);  // 00519075 push ecx
    c.ecx = c.edi;  // 00519076 mov ecx, edi
    W32(c.esp + 0x1Cu, c.esi);  // 00519078 mov [esp+0x1C], esi
    CallAt(c, 0x0045E6D0, 0x00519081);  // 0051907C call 0x0045E6D0
    c.eax = R32(c.esp + 0xCu);  // 00519081 mov eax, [esp+0x0C]
    if (c.eax == R32(c.edi + 0x8u)) {  // 00519088 jnz 0x005190AB
        c.edx = R32(0x922EC0u);  // 0051908A mov edx, [0x00922EC0]
        c.eax = c.esp + 0x14u;  // 00519090 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00519094 push eax
        c.ecx = c.esp + 0x10u;  // 00519095 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00519099 push ecx
        c.ecx = c.edi;  // 0051909A mov ecx, edi
        W32(c.esp + 0x1Cu, c.esi);  // 0051909C mov [esp+0x1C], esi
        W32(c.esp + 0x20u, c.edx);  // 005190A0 mov [esp+0x20], edx
        CallAt(c, 0x004608A0, 0x005190A9);  // 005190A4 call 0x004608A0
        c.eax = R32(c.eax);  // 005190A9 mov eax, [eax]
    }
    c.edx = R32(0x8C8714u);  // 005190AB mov edx, [0x008C8714]
    W32(c.eax + 0xCu, c.edx);  // 005190B1 mov [eax+0x0C], edx
    Push(c, c.ebx);  // 005190B4 push ebx
    c.eax = c.esp + 0x18u;  // 005190B5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005190B9 push eax
    c.ecx = c.esp + 0x14u;  // 005190BA lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005190BE push ecx
    c.ecx = R32(0x921DBCu);  // 005190BF mov ecx, [0x00921DBC]
    c.ebx = 0x6E28ADC5u;  // 005190C5 mov ebx, 0x6E28ADC5
    c.ecx = c.ecx + 0x744u;  // 005190CA add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 005190D0 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.esi);  // 005190D4 mov [esp+0x18], esi
    CallAt(c, 0x00464380, 0x005190DD);  // 005190D8 call 0x00464380
    c.ecx = c.eax;  // 005190DD mov ecx, eax
    CallAt(c, 0x004612F0, 0x005190E4);  // 005190DF call 0x004612F0
    c.edi = c.eax;  // 005190E4 mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 005190E6 mov eax, [edi+0x08]
    if (int32_t(c.eax) == 0) {  // 005190EB jnbe 0x005190F7
        Push(c, 0x4u);  // 005190ED push 0x04
        Push(c, c.ebp);  // 005190EF push ebp
        c.ecx = c.edi;  // 005190F0 mov ecx, edi
        CallAt(c, 0x0045D480, 0x005190F7);  // 005190F2 call 0x0045D480
    }
    c.edi = R32(c.edi);  // 005190F7 mov edi, [edi]
    c.edx = R32(0x8C86FCu);  // 005190F9 mov edx, [0x008C86FC]
    c.eax = c.esp + 0x18u;  // 005190FF lea eax, [esp+0x18]
    Push(c, c.eax);  // 00519103 push eax
    c.ecx = c.esp + 0x14u;  // 00519104 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00519108 push ecx
    W32(c.edi, c.edx);  // 00519109 mov [edi], edx
    c.ecx = R32(0x921DBCu);  // 0051910B mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x744u;  // 00519111 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 00519117 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.esi);  // 0051911B mov [esp+0x18], esi
    CallAt(c, 0x00464380, 0x00519124);  // 0051911F call 0x00464380
    c.ecx = c.eax;  // 00519124 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0051912B);  // 00519126 call 0x004612F0
    c.edi = c.eax;  // 0051912B mov edi, eax
    if (R32(c.edi + 0x8u) <= c.ebp) {  // 00519130 jnbe 0x0051913D
        Push(c, 0x5u);  // 00519132 push 0x05
        Push(c, 0x2u);  // 00519134 push 0x02
        c.ecx = c.edi;  // 00519136 mov ecx, edi
        CallAt(c, 0x0045D480, 0x0051913D);  // 00519138 call 0x0045D480
    }
    c.eax = R32(c.edi);  // 0051913D mov eax, [edi]
    c.edx = R32(0x8C86F0u);  // 0051913F mov edx, [0x008C86F0]
    c.eax = c.eax + 0x4u;  // 00519145 add eax, 0x04
    W32(c.eax, c.edx);  // 00519148 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 0051914A lea eax, [esp+0x18]
    Push(c, c.eax);  // 0051914E push eax
    c.ecx = c.esp + 0x14u;  // 0051914F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00519153 push ecx
    c.ecx = R32(0x921DBCu);  // 00519154 mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x744u;  // 0051915A add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 00519160 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.esi);  // 00519164 mov [esp+0x18], esi
    CallAt(c, 0x00464380, 0x0051916D);  // 00519168 call 0x00464380
    c.ecx = c.eax;  // 0051916D mov ecx, eax
    CallAt(c, 0x004612F0, 0x00519174);  // 0051916F call 0x004612F0
    c.edi = c.eax;  // 00519174 mov edi, eax
    if (R32(c.edi + 0x8u) <= 0x2u) {  // 0051917A jnbe 0x00519187
        Push(c, 0x6u);  // 0051917C push 0x06
        Push(c, 0x3u);  // 0051917E push 0x03
        c.ecx = c.edi;  // 00519180 mov ecx, edi
        CallAt(c, 0x0045D480, 0x00519187);  // 00519182 call 0x0045D480
    }
    c.eax = R32(c.edi);  // 00519187 mov eax, [edi]
    c.edx = R32(0x8C86E4u);  // 00519189 mov edx, [0x008C86E4]
    c.eax = c.eax + 0x8u;  // 0051918F add eax, 0x08
    W32(c.eax, c.edx);  // 00519192 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 00519194 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00519198 push eax
    c.ecx = c.esp + 0x14u;  // 00519199 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0051919D push ecx
    c.ecx = R32(0x921DBCu);  // 0051919E mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x2A8u;  // 005191A4 add ecx, 0x2A8
    W32(c.esp + 0x20u, c.ebx);  // 005191AA mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.esi);  // 005191AE mov [esp+0x18], esi
    CallAt(c, 0x00530090, 0x005191B7);  // 005191B2 call 0x00530090
    c.ecx = c.eax;  // 005191B7 mov ecx, eax
    CallAt(c, 0x0052F830, 0x005191BE);  // 005191B9 call 0x0052F830
    c.edi = c.eax;  // 005191BE mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 005191C0 mov eax, [edi+0x08]
    if (int32_t(c.eax) == 0) {  // 005191C5 jnbe 0x005191D1
        Push(c, 0x4u);  // 005191C7 push 0x04
        Push(c, c.ebp);  // 005191C9 push ebp
        c.ecx = c.edi;  // 005191CA mov ecx, edi
        CallAt(c, 0x0052D530, 0x005191D1);  // 005191CC call 0x0052D530
    }
    c.edi = R32(c.edi);  // 005191D1 mov edi, [edi]
    LoadSS(c, 0, R32(0x83EC84u));  // 005191D3 movss xmm0, dword ptr [0x0083EC84]
    c.edx = c.esp + 0x18u;  // 005191DB lea edx, [esp+0x18]
    W32(c.edi, c.xmm[0].u[0]);  // 005191DF movss [edi], xmm0
    c.ecx = R32(0x921DBCu);  // 005191E3 mov ecx, [0x00921DBC]
    Push(c, c.edx);  // 005191E9 push edx
    c.eax = c.esp + 0x14u;  // 005191EA lea eax, [esp+0x14]
    Push(c, c.eax);  // 005191EE push eax
    c.ecx = c.ecx + 0x2A8u;  // 005191EF add ecx, 0x2A8
    W32(c.esp + 0x20u, c.ebx);  // 005191F5 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.esi);  // 005191F9 mov [esp+0x18], esi
    CallAt(c, 0x00530090, 0x00519202);  // 005191FD call 0x00530090
    c.ecx = c.eax;  // 00519202 mov ecx, eax
    CallAt(c, 0x0052F830, 0x00519209);  // 00519204 call 0x0052F830
    c.edi = c.eax;  // 00519209 mov edi, eax
    if (R32(c.edi + 0x8u) <= c.ebp) {  // 0051920E jnbe 0x0051921B
        Push(c, 0x5u);  // 00519210 push 0x05
        Push(c, 0x2u);  // 00519212 push 0x02
        c.ecx = c.edi;  // 00519214 mov ecx, edi
        CallAt(c, 0x0052D530, 0x0051921B);  // 00519216 call 0x0052D530
    }
    c.eax = R32(c.edi);  // 0051921B mov eax, [edi]
    LoadSS(c, 0, R32(0x83EC84u));  // 0051921D movss xmm0, dword ptr [0x0083EC84]
    c.eax = c.eax + 0x4u;  // 00519225 add eax, 0x04
    c.ecx = c.esp + 0x18u;  // 00519228 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0051922C push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0051922D movss [eax], xmm0
    c.ecx = R32(0x921DBCu);  // 00519231 mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x14u;  // 00519237 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0051923B push edx
    c.ecx = c.ecx + 0x2A8u;  // 0051923C add ecx, 0x2A8
    W32(c.esp + 0x20u, c.ebx);  // 00519242 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.esi);  // 00519246 mov [esp+0x18], esi
    CallAt(c, 0x00530090, 0x0051924F);  // 0051924A call 0x00530090
    c.ecx = c.eax;  // 0051924F mov ecx, eax
    CallAt(c, 0x0052F830, 0x00519256);  // 00519251 call 0x0052F830
    c.esi = c.eax;  // 00519256 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 0051925C jnbe 0x00519269
        Push(c, 0x6u);  // 0051925E push 0x06
        Push(c, 0x3u);  // 00519260 push 0x03
        c.ecx = c.esi;  // 00519262 mov ecx, esi
        CallAt(c, 0x0052D530, 0x00519269);  // 00519264 call 0x0052D530
    }
    c.eax = R32(c.esi);  // 00519269 mov eax, [esi]
    LoadSS(c, 0, R32(0x83EC84u));  // 0051926B movss xmm0, dword ptr [0x0083EC84]
    c.eax = c.eax + 0x8u;  // 00519273 add eax, 0x08
    W32(c.eax, c.xmm[0].u[0]);  // 00519276 movss [eax], xmm0
    c.ecx = R32(0x921DBCu);  // 0051927A mov ecx, [0x00921DBC]
    Push(c, 0x7FFA40u);  // 00519280 push 0x7FFA40
    c.eax = c.esp + 0x1Cu;  // 00519285 lea eax, [esp+0x1C]
    c.esi = 0xE357E126u;  // 00519289 mov esi, 0xE357E126
    Push(c, c.eax);  // 0051928E push eax
    c.ecx = c.ecx + 0x238u;  // 0051928F add ecx, 0x238
    W32(c.esp + 0x20u, c.esi);  // 00519295 mov [esp+0x20], esi
    CallAt(c, 0x00461120, 0x0051929E);  // 00519299 call 0x00461120
    c.ecx = c.eax;  // 0051929E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005192A5);  // 005192A0 call 0x0011DD20
    Push(c, 0x7F9BD8u);  // 005192A5 push 0x7F9BD8
    c.ecx = c.esp + 0x1Cu;  // 005192AA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005192AE push ecx
    c.ecx = R32(0x921DBCu);  // 005192AF mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x18u;  // 005192B5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005192B9 push edx
    c.ecx = c.ecx + 0x814u;  // 005192BA add ecx, 0x814
    W32(c.esp + 0x24u, 0x0u);  // 005192C0 mov dword ptr [esp+0x24], 0x00
    W32(c.esp + 0x1Cu, c.esi);  // 005192C8 mov [esp+0x1C], esi
    CallAt(c, 0x004642B0, 0x005192D1);  // 005192CC call 0x004642B0
    c.ecx = c.eax;  // 005192D1 mov ecx, eax
    CallAt(c, 0x00461230, 0x005192D8);  // 005192D3 call 0x00461230
    c.ecx = c.eax;  // 005192D8 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005192DF);  // 005192DA call 0x0011DD20
    Push(c, 0x7F9BD8u);  // 005192DF push 0x7F9BD8
    c.eax = c.esp + 0x1Cu;  // 005192E4 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005192E8 push eax
    c.ecx = c.esp + 0x18u;  // 005192E9 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005192ED push ecx
    c.ecx = R32(0x921DBCu);  // 005192EE mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x814u;  // 005192F4 add ecx, 0x814
    W32(c.esp + 0x24u, c.ebp);  // 005192FA mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.esi);  // 005192FE mov [esp+0x1C], esi
    CallAt(c, 0x004642B0, 0x00519307);  // 00519302 call 0x004642B0
    c.ecx = c.eax;  // 00519307 mov ecx, eax
    CallAt(c, 0x00461230, 0x0051930E);  // 00519309 call 0x00461230
    c.ecx = c.eax;  // 0051930E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00519315);  // 00519310 call 0x0011DD20
    c.edi = R32(0x921DBCu);  // 00519315 mov edi, [0x00921DBC]
    c.edx = c.esp + 0x18u;  // 0051931B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051931F push edx
    c.eax = c.esp + 0x14u;  // 00519320 lea eax, [esp+0x14]
    c.edi = c.edi + 0x7C8u;  // 00519324 add edi, 0x7C8
    Push(c, c.eax);  // 0051932A push eax
    c.ecx = c.edi;  // 0051932B mov ecx, edi
    W32(c.esp + 0x20u, c.esi);  // 0051932D mov [esp+0x20], esi
    CallAt(c, 0x0045E6D0, 0x00519336);  // 00519331 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 00519336 mov eax, [esp+0x10]
    if (c.eax == R32(c.edi + 0x8u)) {  // 0051933D jnz 0x00519360
        c.ecx = R32(0x922EC0u);  // 0051933F mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x18u;  // 00519345 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00519349 push edx
        c.eax = c.esp + 0x14u;  // 0051934A lea eax, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 0051934E mov [esp+0x20], ecx
        Push(c, c.eax);  // 00519352 push eax
        c.ecx = c.edi;  // 00519353 mov ecx, edi
        W32(c.esp + 0x20u, c.esi);  // 00519355 mov [esp+0x20], esi
        CallAt(c, 0x004608A0, 0x0051935E);  // 00519359 call 0x004608A0
        c.eax = R32(c.eax);  // 0051935E mov eax, [eax]
    }
    c.ecx = R32(0x8C8714u);  // 00519360 mov ecx, [0x008C8714]
    W32(c.eax + 0xCu, c.ecx);  // 00519366 mov [eax+0x0C], ecx
    c.ecx = R32(0x921DBCu);  // 00519369 mov ecx, [0x00921DBC]
    Push(c, 0x7F8584u);  // 0051936F push 0x7F8584
    c.edx = c.esp + 0x1Cu;  // 00519374 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00519378 push edx
    c.eax = c.esp + 0x18u;  // 00519379 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0051937D push eax
    c.ecx = c.ecx + 0x274u;  // 0051937E add ecx, 0x274
    W32(c.esp + 0x24u, 0x0u);  // 00519384 mov dword ptr [esp+0x24], 0x00
    W32(c.esp + 0x1Cu, c.esi);  // 0051938C mov [esp+0x1C], esi
    CallAt(c, 0x004642B0, 0x00519395);  // 00519390 call 0x004642B0
    c.ecx = c.eax;  // 00519395 mov ecx, eax
    CallAt(c, 0x00461230, 0x0051939C);  // 00519397 call 0x00461230
    c.ecx = c.eax;  // 0051939C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005193A3);  // 0051939E call 0x0011DD20
    Push(c, 0x7F8574u);  // 005193A3 push 0x7F8574
    c.ecx = c.esp + 0x1Cu;  // 005193A8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005193AC push ecx
    c.ecx = R32(0x921DBCu);  // 005193AD mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x18u;  // 005193B3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005193B7 push edx
    c.ecx = c.ecx + 0x274u;  // 005193B8 add ecx, 0x274
    W32(c.esp + 0x24u, c.ebp);  // 005193BE mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.esi);  // 005193C2 mov [esp+0x1C], esi
    CallAt(c, 0x004642B0, 0x005193CB);  // 005193C6 call 0x004642B0
    c.ecx = c.eax;  // 005193CB mov ecx, eax
    CallAt(c, 0x00461230, 0x005193D2);  // 005193CD call 0x00461230
    c.ecx = c.eax;  // 005193D2 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005193D9);  // 005193D4 call 0x0011DD20
    c.eax = c.esp + 0x18u;  // 005193D9 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005193DD push eax
    c.ecx = c.esp + 0x14u;  // 005193DE lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005193E2 push ecx
    c.ecx = R32(0x921DBCu);  // 005193E3 mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x744u;  // 005193E9 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 005193EF mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.esi);  // 005193F3 mov [esp+0x18], esi
    CallAt(c, 0x00464380, 0x005193FC);  // 005193F7 call 0x00464380
    c.ecx = c.eax;  // 005193FC mov ecx, eax
    CallAt(c, 0x004612F0, 0x00519403);  // 005193FE call 0x004612F0
    c.edi = c.eax;  // 00519403 mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 00519405 mov eax, [edi+0x08]
    if (int32_t(c.eax) == 0) {  // 0051940A jnbe 0x00519416
        Push(c, 0x4u);  // 0051940C push 0x04
        Push(c, c.ebp);  // 0051940E push ebp
        c.ecx = c.edi;  // 0051940F mov ecx, edi
        CallAt(c, 0x0045D480, 0x00519416);  // 00519411 call 0x0045D480
    }
    c.edi = R32(c.edi);  // 00519416 mov edi, [edi]
    c.edx = R32(0x8C8708u);  // 00519418 mov edx, [0x008C8708]
    c.eax = c.esp + 0x18u;  // 0051941E lea eax, [esp+0x18]
    Push(c, c.eax);  // 00519422 push eax
    c.ecx = c.esp + 0x14u;  // 00519423 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00519427 push ecx
    W32(c.edi, c.edx);  // 00519428 mov [edi], edx
    c.ecx = R32(0x921DBCu);  // 0051942A mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x2A8u;  // 00519430 add ecx, 0x2A8
    W32(c.esp + 0x20u, c.ebx);  // 00519436 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.esi);  // 0051943A mov [esp+0x18], esi
    CallAt(c, 0x00530090, 0x00519443);  // 0051943E call 0x00530090
    c.ecx = c.eax;  // 00519443 mov ecx, eax
    CallAt(c, 0x0052F830, 0x0051944A);  // 00519445 call 0x0052F830
    c.esi = c.eax;  // 0051944A mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0051944C mov eax, [esi+0x08]
    ua = c.eax;
    c.ebx = Pop(c);  // 00519451 pop ebx
    if (int32_t(ua) == 0) {  // 00519452 jnbe 0x0051945E
        Push(c, 0x4u);  // 00519454 push 0x04
        Push(c, c.ebp);  // 00519456 push ebp
        c.ecx = c.esi;  // 00519457 mov ecx, esi
        CallAt(c, 0x0052D530, 0x0051945E);  // 00519459 call 0x0052D530
    }
    c.esi = R32(c.esi);  // 0051945E mov esi, [esi]
    LoadSS(c, 0, R32(0x83EDCCu));  // 00519460 movss xmm0, dword ptr [0x0083EDCC]
    c.edi = Pop(c);  // 00519468 pop edi
    W32(c.esi, c.xmm[0].u[0]);  // 00519469 movss [esi], xmm0
    c.esi = Pop(c);  // 0051946D pop esi
    c.ebp = Pop(c);  // 0051946E pop ebp
    c.esp = c.esp + 0x10u;  // 0051946F add esp, 0x10
    return Ret(c);  // 00519472 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00513410) { decomp::BroLvl_kasserine_pass_AttachDriverPassenger(ctx); }
DECOMP_FUNC(005139F0) { decomp::BroLvl_kasserine_pass_AttachPlayerToVehicle(ctx); }
DECOMP_FUNC(00518F50) { decomp::BroLvl_kasserine_pass_SetupWalkDrones(ctx); }
