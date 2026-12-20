// script / DRAGEETH mission section, agent 1 round 77: drageeth level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_drageeth_teeth_SetCutsceneModels_WaitOnObject_791A90 (00791A90): the texts dragons_teeth_cutscene, c_delaneur2_lod0, c_schmiteur3_lod0, c_kellyeur2_lod0, c_brookeur2_lod0; calls ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject, Scr_WaitFrames; the script interface's 0x922494, 0x9224A4, 0x922548; an SEH frame
void BroLvl_drageeth_teeth_SetCutsceneModels_WaitOnObject_791A90(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00791A90 push 0xFFFFFFFF
    Push(c, 0x369EADu);  // 00791A92 push 0x369EAD
    c.eax = R32(c.fs_base);  // 00791A97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00791A9D push eax
    W32(c.fs_base, c.esp);  // 00791A9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00791AA5 sub esp, 0x08
    Push(c, c.esi);  // 00791AA8 push esi
    Push(c, c.edi);  // 00791AA9 push edi
    Push(c, 0x822450u);  // 00791AAA push 0x822450
    c.ecx = c.esp + 0xCu;  // 00791AAF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00791AB8);  // 00791AB3 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00791AB8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00791ABC push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 00791ABD mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x922494u), 0x00791ACB);  // 00791AC5 call [0x00922494]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00791ACB or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 00791ACE add esp, 0x04
    c.ecx = c.esp + 0x8u;  // 00791AD1 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00791AD5 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 00791AD7 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00791AE0);  // 00791ADB call 0x0011D640
    Push(c, 0x0u);  // 00791AE0 push 0x00
    Push(c, c.esi);  // 00791AE2 push esi
    CallAt(c, R32(0x9224A4u), 0x00791AE9);  // 00791AE3 call [0x009224A4]
    Push(c, c.esi);  // 00791AE9 push esi
    CallAt(c, 0x0011E780, 0x00791AEF);  // 00791AEA call 0x0011E780
    c.esp = c.esp + 0xCu;  // 00791AEF add esp, 0x0C
    Push(c, 0x820630u);  // 00791AF2 push 0x820630
    c.ecx = c.esp + 0xCu;  // 00791AF7 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00791B00);  // 00791AFB call 0x0011EB50
    c.ecx = R32(0x9220D8u);  // 00791B00 mov ecx, [0x009220D8]
    c.eax = R32(c.ecx + 0x914u);  // 00791B06 mov eax, [ecx+0x914]
    Push(c, c.esi);  // 00791B0C push esi
    c.edx = c.esp + 0xCu;  // 00791B0D lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00791B11 push edx
    Push(c, c.eax);  // 00791B12 push eax
    W32(c.esp + 0x24u, 0x1u);  // 00791B13 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x922548u), 0x00791B21);  // 00791B1B call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00791B21 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00791B24 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 00791B28 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00791B31);  // 00791B2C call 0x0011D640
    Push(c, 0x82061Cu);  // 00791B31 push 0x82061C
    c.ecx = c.esp + 0xCu;  // 00791B36 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00791B3F);  // 00791B3A call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 00791B3F mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x8D4u);  // 00791B44 mov eax, [eax+0x8D4]
    Push(c, c.esi);  // 00791B4A push esi
    c.ecx = c.esp + 0xCu;  // 00791B4B lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00791B4F push ecx
    Push(c, c.eax);  // 00791B50 push eax
    W32(c.esp + 0x24u, 0x2u);  // 00791B51 mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x922548u), 0x00791B5F);  // 00791B59 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00791B5F add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00791B62 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 00791B66 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00791B6F);  // 00791B6A call 0x0011D640
    Push(c, 0x820608u);  // 00791B6F push 0x820608
    c.ecx = c.esp + 0xCu;  // 00791B74 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00791B7D);  // 00791B78 call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 00791B7D mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x840u);  // 00791B83 mov eax, [edx+0x840]
    Push(c, c.esi);  // 00791B89 push esi
    c.ecx = c.esp + 0xCu;  // 00791B8A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00791B8E push ecx
    Push(c, c.eax);  // 00791B8F push eax
    W32(c.esp + 0x24u, 0x3u);  // 00791B90 mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x922548u), 0x00791B9E);  // 00791B98 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00791B9E add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00791BA1 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 00791BA5 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00791BAE);  // 00791BA9 call 0x0011D640
    Push(c, 0x8205F4u);  // 00791BAE push 0x8205F4
    c.ecx = c.esp + 0x10u;  // 00791BB3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00791BBC);  // 00791BB7 call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 00791BBC mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x854u);  // 00791BC2 mov eax, [edx+0x854]
    Push(c, c.esi);  // 00791BC8 push esi
    c.ecx = c.esp + 0x10u;  // 00791BC9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00791BCD push ecx
    W32(c.esp + 0x20u, 0x4u);  // 00791BCE mov dword ptr [esp+0x20], 0x04
    Push(c, c.eax);  // 00791BD6 push eax
    CallAt(c, R32(0x922548u), 0x00791BDD);  // 00791BD7 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00791BDD add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00791BE0 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.edi);  // 00791BE4 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00791BED);  // 00791BE8 call 0x0011D640
    Push(c, 0x0u);  // 00791BED push 0x00
    CallAt(c, 0x0011E540, 0x00791BF4);  // 00791BEF call 0x0011E540
    c.ecx = R32(c.esp + 0x14u);  // 00791BF4 mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 00791BF8 add esp, 0x04
    c.edi = Pop(c);  // 00791BFB pop edi
    c.esi = Pop(c);  // 00791BFC pop esi
    W32(c.fs_base, c.ecx);  // 00791BFD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00791C04 add esp, 0x14
    return Ret(c);  // 00791C07 ret
}

// BroLvl_drageeth_WaitNotify_793470 (00793470): the texts Rocket A Main Explo, v2_exp; calls ScrWait_NotifyName, ScriptString_FromText, ScriptString_Release; the script interface's 0x9221DC, 0x922928, 0x92216C, 0x922B20, 0x922444; an SEH frame
void BroLvl_drageeth_WaitNotify_793470(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00793470 push 0xFFFFFFFF
    Push(c, 0x369FF3u);  // 00793472 push 0x369FF3
    c.eax = R32(c.fs_base);  // 00793477 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079347D push eax
    W32(c.fs_base, c.esp);  // 0079347E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00793485 sub esp, 0x1C
    Push(c, c.esi);  // 00793488 push esi
    Push(c, 0x822534u);  // 00793489 push 0x822534
    Push(c, c.ecx);  // 0079348E push ecx
    c.ecx = R32(0x9220D8u);  // 0079348F mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x914u);  // 00793495 mov edx, [ecx+0x914]
    c.eax = c.esp;  // 0079349B mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0079349D mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 007934A1 mov [eax], edx
    CallAt(c, 0x0011E750, 0x007934A8);  // 007934A3 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 007934A8 add esp, 0x08
    Push(c, 0x82252Cu);  // 007934AB push 0x82252C
    c.ecx = c.esp + 0x8u;  // 007934B0 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007934B9);  // 007934B4 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 007934B9 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x880u);  // 007934BE mov eax, [eax+0x880]
    Push(c, 0x0u);  // 007934C4 push 0x00
    Push(c, 0x0u);  // 007934C6 push 0x00
    Push(c, 0x0u);  // 007934C8 push 0x00
    c.ecx = c.esp + 0x10u;  // 007934CA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007934CE push ecx
    Push(c, c.eax);  // 007934CF push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 007934D0 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221DCu), 0x007934DE);  // 007934D8 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007934DE add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 007934E1 lea ecx, [esp+0x04]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 007934E5 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007934F2);  // 007934ED call 0x0011D640
    c.edx = R32(0x9220D8u);  // 007934F2 mov edx, [0x009220D8]
    c.esi = R32(c.edx + 0x880u);  // 007934F8 mov esi, [edx+0x880]
    Push(c, 0xCu);  // 007934FE push 0x0C
    CallAt(c, R32(0x922928u), 0x00793506);  // 00793500 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00793506 add esp, 0x04
    if (c.eax != 0) {  // 0079350B jz 0x0079351F
        W32(c.eax, 0x7F5BA0u);  // 0079350D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x790AC0u);  // 00793513 mov dword ptr [eax+0x04], 0x790AC0
        W32(c.eax + 0x8u, c.esi);  // 0079351A mov [eax+0x08], esi
        goto loc_00793521;  // 0079351D jmp 0x00793521
    }
    c.eax = 0u;  // 0079351F xor eax, eax
loc_00793521:
    Push(c, 0x0u);  // 00793521 push 0x00
    Push(c, c.eax);  // 00793523 push eax
    Push(c, c.esi);  // 00793524 push esi
    Push(c, 0x0u);  // 00793525 push 0x00
    Push(c, 0x0u);  // 00793527 push 0x00
    Push(c, 0x0u);  // 00793529 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00793531);  // 0079352B call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 00793531 mov eax, [0x009220D8]
    c.esi = R32(c.eax + 0x8F8u);  // 00793536 mov esi, [eax+0x8F8]
    Push(c, 0xCu);  // 0079353C push 0x0C
    CallAt(c, R32(0x922928u), 0x00793544);  // 0079353E call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00793544 add esp, 0x1C
    if (c.eax != 0) {  // 00793549 jz 0x0079355D
        W32(c.eax, 0x7F5BA0u);  // 0079354B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x790AC0u);  // 00793551 mov dword ptr [eax+0x04], 0x790AC0
        W32(c.eax + 0x8u, c.esi);  // 00793558 mov [eax+0x08], esi
        goto loc_0079355F;  // 0079355B jmp 0x0079355F
    }
    c.eax = 0u;  // 0079355D xor eax, eax
loc_0079355F:
    Push(c, 0x0u);  // 0079355F push 0x00
    Push(c, c.eax);  // 00793561 push eax
    Push(c, c.esi);  // 00793562 push esi
    Push(c, 0x0u);  // 00793563 push 0x00
    Push(c, 0x0u);  // 00793565 push 0x00
    Push(c, 0x0u);  // 00793567 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079356F);  // 00793569 call [0x0092216C]
    c.ecx = R32(0x9220ECu);  // 0079356F mov ecx, [0x009220EC]
    Push(c, c.ecx);  // 00793575 push ecx
    c.edx = c.esp + 0x30u;  // 00793576 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0079357A push edx
    CallAt(c, R32(0x922B20u), 0x00793581);  // 0079357B call [0x00922B20]
    c.ecx = R32(c.eax);  // 00793581 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 00793583 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 00793587 mov edx, [eax+0x04]
    Push(c, 0x44BB8000u);  // 0079358A push 0x44BB8000
    c.ecx = c.esp + 0x2Cu;  // 0079358F lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00793593 push ecx
    W32(c.esp + 0x34u, c.edx);  // 00793594 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 00793598 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 0079359B push 0x40400000
    Push(c, 0x3ECCCCCDu);  // 007935A0 push 0x3ECCCCCD
    W32(c.esp + 0x40u, c.eax);  // 007935A5 mov [esp+0x40], eax
    CallAt(c, R32(0x922444u), 0x007935AF);  // 007935A9 call [0x00922444]
    c.ecx = R32(c.esp + 0x50u);  // 007935AF mov ecx, [esp+0x50]
    c.esp = c.esp + 0x30u;  // 007935B3 add esp, 0x30
    W32(c.fs_base, c.ecx);  // 007935B6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007935BD pop esi
    c.esp = c.esp + 0x28u;  // 007935BE add esp, 0x28
    return Ret(c);  // 007935C1 ret
}

// BroLvl_drageeth_teeth_LineOnlyOneLeft_WaitTill_79B3D0 (0079B3D0): the texts Thats one of them., dialogue, EIL_E01L14_KEL_ThatsOneOf, Only one left., EIL_ADDL07_SMI_Onlyonelef; calls ScriptString_FromText, BroLvl_drageeth_PrintScriptMessageB, ScriptString_Release, Scr_WaitTill; the script interface's 0x92220C; an SEH frame
void BroLvl_drageeth_teeth_LineOnlyOneLeft_WaitTill_79B3D0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0079B3D0 push 0xFFFFFFFF
    Push(c, 0x36A8E8u);  // 0079B3D2 push 0x36A8E8
    c.eax = R32(c.fs_base);  // 0079B3D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079B3DD push eax
    W32(c.fs_base, c.esp);  // 0079B3DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0079B3E5 sub esp, 0x0C
    LoadSS(c, 0, R32(0x83EBA8u));  // 0079B3E8 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, c.esi);  // 0079B3F0 push esi
    Push(c, c.ecx);  // 0079B3F1 push ecx
    W32(c.esp + 0x8u, c.esp);  // 0079B3F2 mov [esp+0x08], esp
    c.eax = c.esp;  // 0079B3F6 mov eax, esp
    Push(c, c.ecx);  // 0079B3F8 push ecx
    c.ecx = c.esp;  // 0079B3F9 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0079B3FB mov [esp+0x0C], esp
    Push(c, 0x822D48u);  // 0079B3FF push 0x822D48
    W32(c.eax, c.xmm[0].u[0]);  // 0079B404 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0079B40D);  // 0079B408 call 0x0011EB50
    Push(c, c.ecx);  // 0079B40D push ecx
    c.ecx = c.esp;  // 0079B40E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0079B410 mov [esp+0x18], esp
    Push(c, 0x81093Cu);  // 0079B414 push 0x81093C
    W32(c.esp + 0x28u, 0x0u);  // 0079B419 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011EB50, 0x0079B426);  // 0079B421 call 0x0011EB50
    Push(c, c.ecx);  // 0079B426 push ecx
    c.ecx = R32(0x9220D8u);  // 0079B427 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x840u);  // 0079B42D mov edx, [ecx+0x840]
    c.eax = c.esp;  // 0079B433 mov eax, esp
    c.esi = c.esi | 0xFFFFFFFFu;  // 0079B435 or esi, 0xFFFFFFFF
    W32(c.esp + 0x1Cu, c.esp);  // 0079B438 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0079B43C mov [eax], edx
    W32(c.esp + 0x28u, c.esi);  // 0079B43E mov [esp+0x28], esi
    CallAt(c, 0x00797F50, 0x0079B447);  // 0079B442 call 0x00797F50
    c.esp = c.esp + 0x10u;  // 0079B447 add esp, 0x10
    Push(c, 0x81DFBCu);  // 0079B44A push 0x81DFBC
    c.ecx = c.esp + 0x8u;  // 0079B44F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0079B458);  // 0079B453 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079B458 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x840u);  // 0079B45D mov eax, [eax+0x840]
    Push(c, 0x0u);  // 0079B463 push 0x00
    Push(c, 0xC569A492u);  // 0079B465 push 0xC569A492
    c.ecx = c.esp + 0xCu;  // 0079B46A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0079B46E push ecx
    Push(c, c.eax);  // 0079B46F push eax
    W32(c.esp + 0x28u, 0x1u);  // 0079B470 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x92220Cu), 0x0079B47E);  // 0079B478 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0079B47E add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0079B481 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.esi);  // 0079B485 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x0079B48E);  // 0079B489 call 0x0011D640
    c.edx = R32(0x9220D8u);  // 0079B48E mov edx, [0x009220D8]
    c.eax = 0xC569A492u;  // 0079B494 mov eax, 0xC569A492
    Push(c, c.eax);  // 0079B499 push eax
    Push(c, c.ecx);  // 0079B49A push ecx
    c.ecx = R32(c.edx + 0x840u);  // 0079B49B mov ecx, [edx+0x840]
    c.eax = c.esp;  // 0079B4A1 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0079B4A3 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0079B4A7 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0079B4AE);  // 0079B4A9 call 0x0011E570
    LoadSS(c, 0, R32(0x83EBA8u));  // 0079B4AE movss xmm0, dword ptr [0x0083EBA8]
    c.esp = c.esp + 0x4u;  // 0079B4B6 add esp, 0x04
    W32(c.esp + 0x10u, c.esp);  // 0079B4B9 mov [esp+0x10], esp
    c.eax = c.esp;  // 0079B4BD mov eax, esp
    Push(c, c.ecx);  // 0079B4BF push ecx
    c.ecx = c.esp;  // 0079B4C0 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079B4C2 mov [esp+0x14], esp
    Push(c, 0x822D38u);  // 0079B4C6 push 0x822D38
    W32(c.eax, c.xmm[0].u[0]);  // 0079B4CB movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0079B4D4);  // 0079B4CF call 0x0011EB50
    Push(c, c.ecx);  // 0079B4D4 push ecx
    c.ecx = c.esp;  // 0079B4D5 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0079B4D7 mov [esp+0x10], esp
    Push(c, 0x81093Cu);  // 0079B4DB push 0x81093C
    W32(c.esp + 0x28u, 0x2u);  // 0079B4E0 mov dword ptr [esp+0x28], 0x02
    CallAt(c, 0x0011EB50, 0x0079B4ED);  // 0079B4E8 call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 0079B4ED mov edx, [0x009220D8]
    Push(c, c.ecx);  // 0079B4F3 push ecx
    c.ecx = R32(c.edx + 0x8D4u);  // 0079B4F4 mov ecx, [edx+0x8D4]
    c.eax = c.esp;  // 0079B4FA mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0079B4FC mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0079B500 mov [eax], ecx
    W32(c.esp + 0x28u, c.esi);  // 0079B502 mov [esp+0x28], esi
    CallAt(c, 0x00797F50, 0x0079B50B);  // 0079B506 call 0x00797F50
    c.esp = c.esp + 0x10u;  // 0079B50B add esp, 0x10
    Push(c, 0x81DF34u);  // 0079B50E push 0x81DF34
    c.ecx = c.esp + 0xCu;  // 0079B513 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0079B51C);  // 0079B517 call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 0079B51C mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x8D4u);  // 0079B522 mov eax, [edx+0x8D4]
    Push(c, 0x0u);  // 0079B528 push 0x00
    Push(c, 0xC569A492u);  // 0079B52A push 0xC569A492
    c.ecx = c.esp + 0x10u;  // 0079B52F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0079B533 push ecx
    Push(c, c.eax);  // 0079B534 push eax
    W32(c.esp + 0x28u, 0x3u);  // 0079B535 mov dword ptr [esp+0x28], 0x03
    CallAt(c, R32(0x92220Cu), 0x0079B543);  // 0079B53D call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0079B543 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0079B546 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 0079B54A mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x0079B553);  // 0079B54E call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0079B553 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0079B557 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0079B55E pop esi
    c.esp = c.esp + 0x18u;  // 0079B55F add esp, 0x18
    return Ret(c);  // 0079B562 ret
}

// BroLvl_drageeth_teeth_BloomfieldLookat_WaitTill_7A7030 (007A7030): the texts bloomfieldnode, TurnOnLookat, dragons_teeth_zone5; calls ScriptString_FromText, BroLvl_drageeth_GetNodeByTargetname, Scr_WaitTill, BroLvl_drageeth_GetEntArrayFirst, ScriptString_Release; the script interface's 0x922DF4, 0x9223A0, 0x922688, 0x922540, 0x922928, 0x92216C, 0x922494, 0x9224A4; an SEH frame
void BroLvl_drageeth_teeth_BloomfieldLookat_WaitTill_7A7030(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007A7030 push 0xFFFFFFFF
    Push(c, 0x36AE58u);  // 007A7032 push 0x36AE58
    c.eax = R32(c.fs_base);  // 007A7037 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007A703D push eax
    W32(c.fs_base, c.esp);  // 007A703E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 007A7045 sub esp, 0x0C
    c.eax = R32(0x9220D8u);  // 007A7048 mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x854u);  // 007A704D mov ecx, [eax+0x854]
    Push(c, c.esi);  // 007A7053 push esi
    Push(c, 0x40A00000u);  // 007A7054 push 0x40A00000
    Push(c, c.ecx);  // 007A7059 push ecx
    CallAt(c, R32(0x922DF4u), 0x007A7060);  // 007A705A call [0x00922DF4]
    c.edx = R32(0x9220D8u);  // 007A7060 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x854u);  // 007A7066 mov eax, [edx+0x854]
    Push(c, 0x0u);  // 007A706C push 0x00
    Push(c, 0x1u);  // 007A706E push 0x01
    Push(c, 0x1u);  // 007A7070 push 0x01
    Push(c, c.eax);  // 007A7072 push eax
    CallAt(c, R32(0x9223A0u), 0x007A7079);  // 007A7073 call [0x009223A0]
    c.esp = c.esp + 0x14u;  // 007A7079 add esp, 0x14
    c.ecx = c.esp;  // 007A707C mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 007A707E mov [esp+0x0C], esp
    Push(c, 0x8234ACu);  // 007A7082 push 0x8234AC
    CallAt(c, 0x0011EB50, 0x007A708C);  // 007A7087 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 007A708C lea eax, [esp+0x0C]
    Push(c, c.eax);  // 007A7090 push eax
    CallAt(c, 0x00794360, 0x007A7096);  // 007A7091 call 0x00794360
    c.ecx = R32(0x9220D8u);  // 007A7096 mov ecx, [0x009220D8]
    c.ecx = R32(c.ecx + 0x854u);  // 007A709C mov ecx, [ecx+0x854]
    Push(c, c.eax);  // 007A70A2 push eax
    Push(c, c.ecx);  // 007A70A3 push ecx
    CallAt(c, R32(0x922688u), 0x007A70AA);  // 007A70A4 call [0x00922688]
    c.edx = R32(0x9220D8u);  // 007A70AA mov edx, [0x009220D8]
    c.esp = c.esp + 0x10u;  // 007A70B0 add esp, 0x10
    c.eax = 0x32304Cu;  // 007A70B3 mov eax, 0x32304C
    Push(c, c.eax);  // 007A70B8 push eax
    Push(c, c.ecx);  // 007A70B9 push ecx
    c.ecx = R32(c.edx + 0x854u);  // 007A70BA mov ecx, [edx+0x854]
    c.eax = c.esp;  // 007A70C0 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 007A70C2 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 007A70C6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x007A70CD);  // 007A70C8 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 007A70CD add esp, 0x04
    c.ecx = c.esp;  // 007A70D0 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 007A70D2 mov [esp+0x0C], esp
    Push(c, 0x82349Cu);  // 007A70D6 push 0x82349C
    CallAt(c, 0x0011EB50, 0x007A70E0);  // 007A70DB call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 007A70E0 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 007A70E4 push edx
    CallAt(c, 0x007942F0, 0x007A70EA);  // 007A70E5 call 0x007942F0
    c.esi = R32(c.esp + 0x10u);  // 007A70EA mov esi, [esp+0x10]
    c.esp = c.esp + 0x8u;  // 007A70EE add esp, 0x08
    c.eax = 0xE2A210CFu;  // 007A70F1 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 007A70F6 push eax
    Push(c, c.ecx);  // 007A70F7 push ecx
    c.eax = c.esp;  // 007A70F8 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007A70FA mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 007A70FE mov [eax], esi
    CallAt(c, 0x0011E570, 0x007A7105);  // 007A7100 call 0x0011E570
    Push(c, c.esi);  // 007A7105 push esi
    CallAt(c, R32(0x922540u), 0x007A710C);  // 007A7106 call [0x00922540]
    c.eax = R32(0x9220D8u);  // 007A710C mov eax, [0x009220D8]
    c.esp = c.esp + 0xCu;  // 007A7111 add esp, 0x0C
    if (c.eax != 0) {  // 007A7116 jz 0x007A711D
        c.eax = c.eax + 0x4u;  // 007A7118 add eax, 0x04
        goto loc_007A711F;  // 007A711B jmp 0x007A711F
    }
    c.eax = 0u;  // 007A711D xor eax, eax
loc_007A711F:
    c.esi = R32(c.eax);  // 007A711F mov esi, [eax]
    Push(c, 0xCu);  // 007A7121 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A7129);  // 007A7123 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A7129 add esp, 0x04
    if (c.eax != 0) {  // 007A712E jz 0x007A7142
        W32(c.eax, 0x7F5BA0u);  // 007A7130 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7A65A0u);  // 007A7136 mov dword ptr [eax+0x04], 0x7A65A0
        W32(c.eax + 0x8u, c.esi);  // 007A713D mov [eax+0x08], esi
        goto loc_007A7144;  // 007A7140 jmp 0x007A7144
    }
    c.eax = 0u;  // 007A7142 xor eax, eax
loc_007A7144:
    Push(c, 0x0u);  // 007A7144 push 0x00
    Push(c, c.eax);  // 007A7146 push eax
    Push(c, c.esi);  // 007A7147 push esi
    Push(c, 0x0u);  // 007A7148 push 0x00
    Push(c, 0x0u);  // 007A714A push 0x00
    Push(c, 0x0u);  // 007A714C push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A7154);  // 007A714E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007A7154 add esp, 0x18
    Push(c, 0x8226CCu);  // 007A7157 push 0x8226CC
    c.ecx = c.esp + 0x8u;  // 007A715C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007A7165);  // 007A7160 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 007A7165 lea eax, [esp+0x04]
    Push(c, c.eax);  // 007A7169 push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 007A716A mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x922494u), 0x007A7178);  // 007A7172 call [0x00922494]
    Push(c, 0xBF800000u);  // 007A7178 push 0xBF800000
    Push(c, c.eax);  // 007A717D push eax
    CallAt(c, R32(0x9224A4u), 0x007A7184);  // 007A717E call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 007A7184 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 007A7187 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 007A718B mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007A7198);  // 007A7193 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 007A7198 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 007A719C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007A71A3 pop esi
    c.esp = c.esp + 0x18u;  // 007A71A4 add esp, 0x18
    return Ret(c);  // 007A71A7 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00791A90) { decomp::BroLvl_drageeth_teeth_SetCutsceneModels_WaitOnObject_791A90(ctx); }
DECOMP_FUNC(00793470) { decomp::BroLvl_drageeth_WaitNotify_793470(ctx); }
DECOMP_FUNC(0079B3D0) { decomp::BroLvl_drageeth_teeth_LineOnlyOneLeft_WaitTill_79B3D0(ctx); }
DECOMP_FUNC(007A7030) { decomp::BroLvl_drageeth_teeth_BloomfieldLookat_WaitTill_7A7030(ctx); }
