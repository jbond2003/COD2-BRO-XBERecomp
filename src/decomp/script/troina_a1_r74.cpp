// script / TROINA mission section, agent 1 round 74: troina level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_troina_WaitLoop_668F10 (00668F10): a piece of FUN_00668e60 (+0xB0); calls Scr_Wait; the script interface's 0x9221A4, 0x922188; a loop; no return of its own (runs on or jumps on)
void BroLvl_troina_WaitLoop_668F10(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x922EB4u);  // 00668F10 mov eax, [0x00922EB4]
    Push(c, c.esi);  // 00668F15 push esi
    c.esi = R32(c.esp + 0x34u);  // 00668F16 mov esi, [esp+0x34]
    ua = c.esi; ub = c.eax;
    Push(c, c.edi);  // 00668F1C push edi
    if (ua != ub) {  // 00668F1D jz 0x00668F36
        c.edi = R32(c.esp + 0xCu);  // 00668F1F mov edi, [esp+0x0C]
        Push(c, c.esi);  // 00668F23 push esi
        Push(c, c.edi);  // 00668F24 push edi
        CallAt(c, R32(0x9221A4u), 0x00668F2B);  // 00668F25 call [0x009221A4]
        Push(c, c.esi);  // 00668F2B push esi
        Push(c, c.edi);  // 00668F2C push edi
        CallAt(c, R32(0x922188u), 0x00668F33);  // 00668F2D call [0x00922188]
        c.esp = c.esp + 0x10u;  // 00668F33 add esp, 0x10
    }
    c.esi = R32(c.esp + 0x34u);  // 00668F36 mov esi, [esp+0x34]
    if (c.esi == R32(0x922EB4u)) goto loc_00668F80;  // 00668F40 jz 0x00668F80
    c.eax = R32(0x921F4Cu);  // 00668F42 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00668F49 jz 0x00668F50
        c.eax = c.eax + 0x4u;  // 00668F4B add eax, 0x04
        goto loc_00668F52;  // 00668F4E jmp 0x00668F52
    }
    c.eax = 0u;  // 00668F50 xor eax, eax
loc_00668F52:
    c.eax = R32(c.eax);  // 00668F52 mov eax, [eax]
    Push(c, c.esi);  // 00668F54 push esi
    Push(c, c.eax);  // 00668F55 push eax
    CallAt(c, R32(0x9221A4u), 0x00668F5C);  // 00668F56 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 00668F5C mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00668F61 add esp, 0x08
    if (c.eax != 0) {  // 00668F66 jz 0x00668F6D
        c.eax = c.eax + 0x4u;  // 00668F68 add eax, 0x04
        goto loc_00668F6F;  // 00668F6B jmp 0x00668F6F
    }
    c.eax = 0u;  // 00668F6D xor eax, eax
loc_00668F6F:
    c.eax = R32(c.eax);  // 00668F6F mov eax, [eax]
    Push(c, c.esi);  // 00668F71 push esi
    Push(c, c.eax);  // 00668F72 push eax
    CallAt(c, R32(0x922188u), 0x00668F79);  // 00668F73 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00668F79 add esp, 0x08
    c.esp = c.esp;  // 00668F7C lea esp, [esp]
loc_00668F80:
    Push(c, 0x3D4CCCCDu);  // 00668F80 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x00668F8A);  // 00668F85 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00668F8A add esp, 0x04
    goto loc_00668F80;  // 00668F8D jmp 0x00668F80
}

// BroLvl_troina_WaitTill_669460 (00669460): calls Scr_WaitTill, ScriptString_Release; the script interface's 0x92220C; an SEH frame
void BroLvl_troina_WaitTill_669460(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00669460 push 0xFFFFFFFF
    Push(c, 0x35916Eu);  // 00669462 push 0x35916E
    c.eax = R32(c.fs_base);  // 00669467 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066946D push eax
    W32(c.fs_base, c.esp);  // 0066946E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00669475 push ecx
    Push(c, c.esi);  // 00669476 push esi
    c.ecx = R32(c.esp + 0x1Cu);  // 00669477 mov ecx, [esp+0x1C]
    Push(c, 0x0u);  // 0066947B push 0x00
    Push(c, 0x3A873F32u);  // 0066947D push 0x3A873F32
    c.eax = c.esp + 0x28u;  // 00669482 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00669486 push eax
    Push(c, c.ecx);  // 00669487 push ecx
    W32(c.esp + 0x20u, 0x0u);  // 00669488 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x00669496);  // 00669490 call [0x0092220C]
    c.eax = R32(0x921F4Cu);  // 00669496 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x10u;  // 0066949B add esp, 0x10
    if (c.eax != 0) {  // 006694A0 jz 0x006694A7
        c.ecx = c.eax + 0x4u;  // 006694A2 lea ecx, [eax+0x04]
        goto loc_006694A9;  // 006694A5 jmp 0x006694A9
    }
    c.ecx = 0u;  // 006694A7 xor ecx, ecx
loc_006694A9:
    c.edx = R32(c.ecx);  // 006694A9 mov edx, [ecx]
    c.eax = 0x3A873F32u;  // 006694AB mov eax, 0x3A873F32
    Push(c, c.eax);  // 006694B0 push eax
    Push(c, c.ecx);  // 006694B1 push ecx
    c.eax = c.esp;  // 006694B2 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006694B4 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 006694B8 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006694BF);  // 006694BA call 0x0011E570
    c.esi = R32(c.esp + 0x20u);  // 006694BF mov esi, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 006694C3 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 006694C6 lea ecx, [esp+0x20]
    W8(c.esi, uint8_t(0x1u));  // 006694CA mov byte ptr [esi], 0x01
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006694CD mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006694DA);  // 006694D5 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 006694DA mov ecx, [esp+0x08]
    c.eax = c.esi;  // 006694DE mov eax, esi
    W32(c.fs_base, c.ecx);  // 006694E0 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006694E7 pop esi
    c.esp = c.esp + 0x10u;  // 006694E8 add esp, 0x10
    return Ret(c);  // 006694EB ret
}

// BroLvl_troina_WaitOnObject_66C390 (0066C390): the texts TRO_E04L07_HAW_ToThatBuil; calls Scr_WaitOnObject, ScriptString_FromText, ScriptString_Release, FUN_00667140; the script interface's 0x92220C; an SEH frame
void BroLvl_troina_WaitOnObject_66C390(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0066C390 push 0xFFFFFFFF
    Push(c, 0x35943Au);  // 0066C392 push 0x35943A
    c.eax = R32(c.fs_base);  // 0066C397 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066C39D push eax
    W32(c.fs_base, c.esp);  // 0066C39E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0066C3A5 sub esp, 0x08
    c.eax = R32(0x921F4Cu);  // 0066C3A8 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x90Cu);  // 0066C3AD mov ecx, [eax+0x90C]
    Push(c, c.ecx);  // 0066C3B3 push ecx
    CallAt(c, 0x0011E780, 0x0066C3B9);  // 0066C3B4 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 0066C3B9 add esp, 0x04
    Push(c, 0x813E2Cu);  // 0066C3BC push 0x813E2C
    c.ecx = c.esp + 0x4u;  // 0066C3C1 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0066C3CA);  // 0066C3C5 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0066C3CA mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0066C3D0 mov eax, [edx+0x8E8]
    Push(c, 0x0u);  // 0066C3D6 push 0x00
    Push(c, 0x3A873F32u);  // 0066C3D8 push 0x3A873F32
    c.ecx = c.esp + 0x8u;  // 0066C3DD lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0066C3E1 push ecx
    Push(c, c.eax);  // 0066C3E2 push eax
    W32(c.esp + 0x20u, 0x0u);  // 0066C3E3 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x0066C3F1);  // 0066C3EB call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0066C3F1 add esp, 0x10
    c.ecx = c.esp;  // 0066C3F4 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0066C3F7 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0066C404);  // 0066C3FF call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0066C404 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0066C40B jz 0x0066C412
        c.eax = c.eax + 0x4u;  // 0066C40D add eax, 0x04
        goto loc_0066C414;  // 0066C410 jmp 0x0066C414
    }
    c.eax = 0u;  // 0066C412 xor eax, eax
loc_0066C414:
    c.edx = R32(c.eax);  // 0066C414 mov edx, [eax]
    Push(c, c.ecx);  // 0066C416 push ecx
    c.ecx = c.esp;  // 0066C417 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0066C419 mov [esp+0x08], esp
    W32(c.ecx, c.edx);  // 0066C41D mov [ecx], edx
    CallAt(c, 0x00667140, 0x0066C424);  // 0066C41F call 0x00667140
    c.ecx = R32(c.esp + 0xCu);  // 0066C424 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0066C428 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0066C42F add esp, 0x18
    return Ret(c);  // 0066C432 ret
}

// BroLvl_troina_RunOn_66DCE0 (0066DCE0): calls ScriptString_Copy, FUN_00668e60; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_troina_RunOn_66DCE0(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    Push(c, 0xFFFFFFFFu);  // 0066DCE0 push 0xFFFFFFFF
    Push(c, 0x3595FEu);  // 0066DCE2 push 0x3595FE
    c.eax = R32(c.fs_base);  // 0066DCE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066DCED push eax
    W32(c.fs_base, c.esp);  // 0066DCEE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0066DCF5 push ecx
    c.eax = R32(0x922EB4u);  // 0066DCF6 mov eax, [0x00922EB4]
    c.ecx = R32(0x922EC4u);  // 0066DCFB mov ecx, [0x00922EC4]
    c.edx = R32(0x922EC8u);  // 0066DD01 mov edx, [0x00922EC8]
    Push(c, c.eax);  // 0066DD07 push eax
    Push(c, c.eax);  // 0066DD08 push eax
    c.esp = c.esp - 0xCu;  // 0066DD09 sub esp, 0x0C
    c.eax = c.esp;  // 0066DD0C mov eax, esp
    W32(c.eax, c.ecx);  // 0066DD0E mov [eax], ecx
    c.ecx = R32(0x922ECCu);  // 0066DD10 mov ecx, [0x00922ECC]
    W32(c.eax + 0x4u, c.edx);  // 0066DD16 mov [eax+0x04], edx
    Push(c, c.ecx);  // 0066DD19 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 0066DD1A mov [eax+0x08], ecx
    c.edx = c.esp + 0x3Cu;  // 0066DD1D lea edx, [esp+0x3C]
    c.ecx = c.esp;  // 0066DD21 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0066DD23 mov [esp+0x18], esp
    Push(c, c.edx);  // 0066DD27 push edx
    W32(c.esp + 0x28u, 0x0u);  // 0066DD28 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D5E0, 0x0066DD35);  // 0066DD30 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x30u);  // 0066DD35 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 0066DD39 mov edx, [esp+0x34]
    c.esp = c.esp - 0xCu;  // 0066DD3D sub esp, 0x0C
    c.eax = c.esp;  // 0066DD40 mov eax, esp
    W32(c.eax, c.ecx);  // 0066DD42 mov [eax], ecx
    c.ecx = R32(c.esp + 0x44u);  // 0066DD44 mov ecx, [esp+0x44]
    W32(c.eax + 0x4u, c.edx);  // 0066DD48 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x38u);  // 0066DD4B mov edx, [esp+0x38]
    Push(c, c.ecx);  // 0066DD4F push ecx
    W32(c.eax + 0x8u, c.ecx);  // 0066DD50 mov [eax+0x08], ecx
    c.eax = c.esp;  // 0066DD53 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0066DD55 mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 0066DD59 mov [eax], edx
    CallAt(c, 0x00668E60, 0x0066DD60);  // 0066DD5B call 0x00668E60
    x86_trap(c, 0x66DD60, "int3"); } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // 0066DD60 int3
}

// BroLvl_troina_RunOn_66DD70 (0066DD70): a piece of FUN_0066dce0 (+0x90); calls ScriptString_Copy, FUN_00668e60; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_troina_RunOn_66DD70(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    c.eax = R32(c.fs_base);  // 0066DD70 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0066DD76 push 0xFFFFFFFF
    Push(c, 0x359610u);  // 0066DD78 push 0x359610
    Push(c, c.eax);  // 0066DD7D push eax
    W32(c.fs_base, c.esp);  // 0066DD7E mov fs:[0x00000000], esp
    c.eax = R32(0x922EB4u);  // 0066DD85 mov eax, [0x00922EB4]
    c.ecx = R32(c.esp + 0x24u);  // 0066DD8A mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 0066DD8E mov edx, [esp+0x28]
    Push(c, c.eax);  // 0066DD92 push eax
    Push(c, c.eax);  // 0066DD93 push eax
    c.esp = c.esp - 0xCu;  // 0066DD94 sub esp, 0x0C
    c.eax = c.esp;  // 0066DD97 mov eax, esp
    W32(c.eax, c.ecx);  // 0066DD99 mov [eax], ecx
    c.ecx = R32(c.esp + 0x40u);  // 0066DD9B mov ecx, [esp+0x40]
    W32(c.eax + 0x4u, c.edx);  // 0066DD9F mov [eax+0x04], edx
    Push(c, c.ecx);  // 0066DDA2 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 0066DDA3 mov [eax+0x08], ecx
    c.edx = c.esp + 0x38u;  // 0066DDA6 lea edx, [esp+0x38]
    c.ecx = c.esp;  // 0066DDAA mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0066DDAC mov [esp+0x3C], esp
    Push(c, c.edx);  // 0066DDB0 push edx
    W32(c.esp + 0x24u, 0x0u);  // 0066DDB1 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x0066DDBE);  // 0066DDB9 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x2Cu);  // 0066DDBE mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 0066DDC2 mov edx, [esp+0x30]
    c.esp = c.esp - 0xCu;  // 0066DDC6 sub esp, 0x0C
    c.eax = c.esp;  // 0066DDC9 mov eax, esp
    W32(c.eax, c.ecx);  // 0066DDCB mov [eax], ecx
    c.ecx = R32(c.esp + 0x40u);  // 0066DDCD mov ecx, [esp+0x40]
    W32(c.eax + 0x4u, c.edx);  // 0066DDD1 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x34u);  // 0066DDD4 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 0066DDD8 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 0066DDD9 mov [eax+0x08], ecx
    c.eax = c.esp;  // 0066DDDC mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0066DDDE mov [esp+0x4C], esp
    W32(c.eax, c.edx);  // 0066DDE2 mov [eax], edx
    CallAt(c, 0x00668E60, 0x0066DDE9);  // 0066DDE4 call 0x00668E60
    x86_trap(c, 0x66DDE9, "int3"); } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // 0066DDE9 int3
}

// BroLvl_troina_Event6Final_WaitNotify_674640 (00674640): a piece of BroLvl_troina_Event6Final (+0xAD0); the texts flak88_destroyed; calls ScrWait_NotifyName, sub_00674120, BroLvl_troina_SetAmbientTrack
void BroLvl_troina_Event6Final_WaitNotify_674640(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00674640 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00674647 jz 0x0067464E
        c.ecx = c.eax + 0x4u;  // 00674649 lea ecx, [eax+0x04]
        goto loc_00674650;  // 0067464C jmp 0x00674650
    }
    c.ecx = 0u;  // 0067464E xor ecx, ecx
loc_00674650:
    Push(c, 0x813728u);  // 00674650 push 0x813728
    Push(c, c.ecx);  // 00674655 push ecx
    c.ecx = R32(c.ecx);  // 00674656 mov ecx, [ecx]
    c.eax = c.esp;  // 00674658 mov eax, esp
    W32(c.eax, c.ecx);  // 0067465A mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00674661);  // 0067465C call 0x0011E750
    c.eax = R32(0x921F4Cu);  // 00674661 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00674666 add esp, 0x08
    if (c.eax != 0) {  // 0067466B jz 0x00674672
        c.ecx = c.eax + 0x4u;  // 0067466D lea ecx, [eax+0x04]
        goto loc_00674674;  // 00674670 jmp 0x00674674
    }
    c.ecx = 0u;  // 00674672 xor ecx, ecx
loc_00674674:
    c.edx = R32(c.ecx);  // 00674674 mov edx, [ecx]
    Push(c, c.ecx);  // 00674676 push ecx
    c.eax = c.esp;  // 00674677 mov eax, esp
    W32(c.eax, c.edx);  // 00674679 mov [eax], edx
    CallAt(c, 0x00674120, 0x00674680);  // 0067467B call 0x00674120
    c.eax = R32(0x921F4Cu);  // 00674680 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 00674685 add esp, 0x04
    if (c.eax != 0) {  // 0067468A jz 0x0067469D
        c.eax = c.eax + 0x4u;  // 0067468C add eax, 0x04
        c.eax = R32(c.eax);  // 0067468F mov eax, [eax]
        Push(c, c.ecx);  // 00674691 push ecx
        c.ecx = c.esp;  // 00674692 mov ecx, esp
        W32(c.ecx, c.eax);  // 00674694 mov [ecx], eax
        CallAt(c, 0x00663B50, 0x0067469B);  // 00674696 call 0x00663B50
        c.ecx = Pop(c);  // 0067469B pop ecx
        return Ret(c);  // 0067469C ret
    }
    c.eax = 0u;  // 0067469D xor eax, eax
    c.eax = R32(c.eax);  // 0067469F mov eax, [eax]
    Push(c, c.ecx);  // 006746A1 push ecx
    c.ecx = c.esp;  // 006746A2 mov ecx, esp
    W32(c.ecx, c.eax);  // 006746A4 mov [ecx], eax
    CallAt(c, 0x00663B50, 0x006746AB);  // 006746A6 call 0x00663B50
    c.ecx = Pop(c);  // 006746AB pop ecx
    return Ret(c);  // 006746AC ret
}

// BroLvl_troina_WaitTill_676750 (00676750): a piece of FUN_00676600 (+0x150); the texts player_can_run; calls Scr_EndOnString, Scr_WaitTill, FUN_00670370; no return of its own (runs on or jumps on)
void BroLvl_troina_WaitTill_676750(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00676750 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00676757 jz 0x0067675E
        c.ecx = c.eax + 0x4u;  // 00676759 lea ecx, [eax+0x04]
        goto loc_00676760;  // 0067675C jmp 0x00676760
    }
    c.ecx = 0u;  // 0067675E xor ecx, ecx
loc_00676760:
    Push(c, 0x814824u);  // 00676760 push 0x814824
    Push(c, c.ecx);  // 00676765 push ecx
    c.ecx = R32(c.ecx);  // 00676766 mov ecx, [ecx]
    c.eax = c.esp;  // 00676768 mov eax, esp
    W32(c.eax, c.ecx);  // 0067676A mov [eax], ecx
    CallAt(c, 0x0011D930, 0x00676771);  // 0067676C call 0x0011D930
    c.eax = R32(0x921F4Cu);  // 00676771 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00676776 add esp, 0x08
    if (c.eax != 0) {  // 0067677B jz 0x00676782
        c.ecx = c.eax + 0x4u;  // 0067677D lea ecx, [eax+0x04]
        goto loc_00676784;  // 00676780 jmp 0x00676784
    }
    c.ecx = 0u;  // 00676782 xor ecx, ecx
loc_00676784:
    c.edx = R32(c.ecx);  // 00676784 mov edx, [ecx]
    c.eax = 0xFEF5FC68u;  // 00676786 mov eax, 0xFEF5FC68
    Push(c, c.eax);  // 0067678B push eax
    Push(c, c.ecx);  // 0067678C push ecx
    c.eax = c.esp;  // 0067678D mov eax, esp
    W32(c.eax, c.edx);  // 0067678F mov [eax], edx
    CallAt(c, 0x0011E570, 0x00676796);  // 00676791 call 0x0011E570
    c.eax = R32(0x921F4Cu);  // 00676796 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0067679B add esp, 0x08
    if (c.eax != 0) {  // 006767A0 jz 0x006767A7
        c.eax = c.eax + 0x4u;  // 006767A2 add eax, 0x04
        goto loc_006767A9;  // 006767A5 jmp 0x006767A9
    }
    c.eax = 0u;  // 006767A7 xor eax, eax
loc_006767A9:
    c.eax = R32(c.eax);  // 006767A9 mov eax, [eax]
    Push(c, c.ecx);  // 006767AB push ecx
    c.ecx = c.esp;  // 006767AC mov ecx, esp
    W32(c.ecx, c.eax);  // 006767AE mov [ecx], eax
    CallAt(c, 0x00670370, 0x006767B5);  // 006767B0 call 0x00670370
    x86_trap(c, 0x6767B5, "int3");  // 006767B5 int3
}

// BroLvl_piano_lupo_RunOn_674D50_TROINA (00674D50): calls ScriptString_Copy, FUN_00626dd0, ScriptString_Release; an SEH frame (the same code as BroLvl_piano_lupo_RunOn_626EC0, 0x00626EC0, of PIANLUPO)
void BroLvl_piano_lupo_RunOn_674D50_TROINA(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00674D50 push 0xFFFFFFFF
    Push(c, 0x359DE4u);  // 00674D52 push 0x359DE4
    c.eax = R32(c.fs_base);  // 00674D57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00674D5D push eax
    W32(c.fs_base, c.esp);  // 00674D5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00674D65 push ecx
    c.eax = R32(0x922EA4u);  // 00674D66 mov eax, [0x00922EA4]
    c.edx = R32(c.esp + 0x20u);  // 00674D6B mov edx, [esp+0x20]
    Push(c, c.eax);  // 00674D6F push eax
    Push(c, c.ecx);  // 00674D70 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00674D71 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 00674D75 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00674D77 mov [esp+0x08], esp
    Push(c, c.edx);  // 00674D7B push edx
    Push(c, c.ecx);  // 00674D7C push ecx
    W32(c.eax, c.ecx);  // 00674D7D mov [eax], ecx
    c.eax = c.esp + 0x2Cu;  // 00674D7F lea eax, [esp+0x2C]
    c.ecx = c.esp;  // 00674D83 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00674D85 mov [esp+0x34], esp
    Push(c, c.eax);  // 00674D89 push eax
    W32(c.esp + 0x20u, 0x0u);  // 00674D8A mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D5E0, 0x00674D97);  // 00674D92 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x28u);  // 00674D97 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x24u);  // 00674D9B mov edx, [esp+0x24]
    Push(c, c.ecx);  // 00674D9F push ecx
    Push(c, c.ecx);  // 00674DA0 push ecx
    c.eax = c.esp;  // 00674DA1 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00674DA3 mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 00674DA7 mov [eax], edx
    CallAt(c, 0x00674C60, 0x00674DAE);  // 00674DA9 call 0x00674C60
    c.esp = c.esp + 0x18u;  // 00674DAE add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 00674DB1 lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00674DB5 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00674DC2);  // 00674DBD call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00674DC2 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00674DC6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00674DCD add esp, 0x10
    return Ret(c);  // 00674DD0 ret
}

// BroLvl_piano_lupo_RunOn_675010_TROINA (00675010): calls ScriptString_Copy, FUN_00674F10, ScriptString_Release; an SEH frame (the same code as BroLvl_piano_lupo_RunOn_627130, 0x00627130, of PIANLUPO)
void BroLvl_piano_lupo_RunOn_675010_TROINA(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00675010 push 0xFFFFFFFF
    Push(c, 0x359E22u);  // 00675012 push 0x359E22
    c.eax = R32(c.fs_base);  // 00675017 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067501D push eax
    W32(c.fs_base, c.esp);  // 0067501E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00675025 push ecx
    c.eax = R32(0x922EA4u);  // 00675026 mov eax, [0x00922EA4]
    c.edx = R32(c.esp + 0x20u);  // 0067502B mov edx, [esp+0x20]
    Push(c, c.eax);  // 0067502F push eax
    Push(c, c.ecx);  // 00675030 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00675031 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 00675035 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00675037 mov [esp+0x08], esp
    Push(c, c.ecx);  // 0067503B push ecx
    W32(c.eax, c.ecx);  // 0067503C mov [eax], ecx
    c.eax = c.esp;  // 0067503E mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00675040 mov [esp+0x30], esp
    Push(c, c.ecx);  // 00675044 push ecx
    W32(c.eax, c.edx);  // 00675045 mov [eax], edx
    c.eax = c.esp + 0x2Cu;  // 00675047 lea eax, [esp+0x2C]
    c.ecx = c.esp;  // 0067504B mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0067504D mov [esp+0x34], esp
    Push(c, c.eax);  // 00675051 push eax
    W32(c.esp + 0x20u, 0x0u);  // 00675052 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D5E0, 0x0067505F);  // 0067505A call 0x0011D5E0
    c.ecx = R32(c.esp + 0x28u);  // 0067505F mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x24u);  // 00675063 mov edx, [esp+0x24]
    Push(c, c.ecx);  // 00675067 push ecx
    Push(c, c.ecx);  // 00675068 push ecx
    c.eax = c.esp;  // 00675069 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0067506B mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 0067506F mov [eax], edx
    CallAt(c, 0x00674F10, 0x00675076);  // 00675071 call 0x00674F10
    c.esp = c.esp + 0x18u;  // 00675076 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 00675079 lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0067507D mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0067508A);  // 00675085 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0067508A mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0067508E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00675095 add esp, 0x10
    return Ret(c);  // 00675098 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00668F10) { decomp::BroLvl_troina_WaitLoop_668F10(ctx); }
DECOMP_FUNC(00669460) { decomp::BroLvl_troina_WaitTill_669460(ctx); }
DECOMP_FUNC(0066C390) { decomp::BroLvl_troina_WaitOnObject_66C390(ctx); }
DECOMP_FUNC(0066DCE0) { decomp::BroLvl_troina_RunOn_66DCE0(ctx); }
DECOMP_FUNC(0066DD70) { decomp::BroLvl_troina_RunOn_66DD70(ctx); }
DECOMP_FUNC(00674640) { decomp::BroLvl_troina_Event6Final_WaitNotify_674640(ctx); }
DECOMP_FUNC(00676750) { decomp::BroLvl_troina_WaitTill_676750(ctx); }
DECOMP_FUNC(00674D50) { decomp::BroLvl_piano_lupo_RunOn_674D50_TROINA(ctx); }
DECOMP_FUNC(00675010) { decomp::BroLvl_piano_lupo_RunOn_675010_TROINA(ctx); }
