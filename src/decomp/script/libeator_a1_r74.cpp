// script / LIBEATOR mission section, agent 1 round 74: libeator level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_liberator_WaitTill_567DD0 (00567DD0): a piece of FUN_00567c70 (+0x160); calls Scr_WaitTill; the script interface's 0x922188, 0x9221A4
void BroLvl_liberator_WaitTill_567DD0(X86Context& c) {
    c.eax = R32(0x921E54u);  // 00567DD0 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00567DD7 jz 0x00567DDE
        c.eax = c.eax + 0x4u;  // 00567DD9 add eax, 0x04
        goto loc_00567DE0;  // 00567DDC jmp 0x00567DE0
    }
    c.eax = 0u;  // 00567DDE xor eax, eax
loc_00567DE0:
    c.eax = R32(c.eax);  // 00567DE0 mov eax, [eax]
    Push(c, 0x9573C605u);  // 00567DE2 push 0x9573C605
    Push(c, c.eax);  // 00567DE7 push eax
    CallAt(c, R32(0x922188u), 0x00567DEE);  // 00567DE8 call [0x00922188]
    c.eax = R32(0x921E54u);  // 00567DEE mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00567DF3 add esp, 0x08
    if (c.eax != 0) {  // 00567DF8 jz 0x00567DFF
        c.ecx = c.eax + 0x4u;  // 00567DFA lea ecx, [eax+0x04]
        goto loc_00567E01;  // 00567DFD jmp 0x00567E01
    }
    c.ecx = 0u;  // 00567DFF xor ecx, ecx
loc_00567E01:
    c.eax = 0x418CF5Eu;  // 00567E01 mov eax, 0x418CF5E
    Push(c, c.eax);  // 00567E06 push eax
    Push(c, c.ecx);  // 00567E07 push ecx
    c.ecx = R32(c.ecx);  // 00567E08 mov ecx, [ecx]
    c.eax = c.esp;  // 00567E0A mov eax, esp
    W32(c.eax, c.ecx);  // 00567E0C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00567E13);  // 00567E0E call 0x0011E570
    c.eax = R32(0x921E54u);  // 00567E13 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00567E18 add esp, 0x08
    if (c.eax != 0) {  // 00567E1D jz 0x00567E24
        c.eax = c.eax + 0x4u;  // 00567E1F add eax, 0x04
        goto loc_00567E26;  // 00567E22 jmp 0x00567E26
    }
    c.eax = 0u;  // 00567E24 xor eax, eax
loc_00567E26:
    c.edx = R32(c.eax);  // 00567E26 mov edx, [eax]
    Push(c, 0x9573C605u);  // 00567E28 push 0x9573C605
    Push(c, c.edx);  // 00567E2D push edx
    CallAt(c, R32(0x9221A4u), 0x00567E34);  // 00567E2E call [0x009221A4]
    c.eax = R32(0x921E54u);  // 00567E34 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xD7Cu);  // 00567E39 mov ecx, [eax+0xD7C]
    Push(c, 0x6D65A05u);  // 00567E3F push 0x6D65A05
    Push(c, c.ecx);  // 00567E44 push ecx
    CallAt(c, R32(0x9221A4u), 0x00567E4B);  // 00567E45 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00567E4B add esp, 0x10
    return Ret(c);  // 00567E4E ret
}

// BroLvl_liberator_WaitTill_568AF0 (00568AF0): a piece of FUN_00568a10 (+0xE0); calls Scr_WaitTill; the script interface's 0x922588, 0x9221A4
void BroLvl_liberator_WaitTill_568AF0(X86Context& c) {
    c.eax = R32(0x921E54u);  // 00568AF0 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xD7Cu);  // 00568AF5 mov eax, [eax+0xD7C]
    Push(c, c.eax);  // 00568AFB push eax
    CallAt(c, R32(0x922588u), 0x00568B02);  // 00568AFC call [0x00922588]
    c.ecx = R32(0x921E68u);  // 00568B02 mov ecx, [0x00921E68]
    c.esp = c.esp + 0x4u;  // 00568B08 add esp, 0x04
    if (c.eax == c.ecx) goto loc_00568B34;  // 00568B0D jz 0x00568B34
    c.eax = R32(0x921E54u);  // 00568B0F mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00568B16 jz 0x00568B1D
        c.eax = c.eax + 0x4u;  // 00568B18 add eax, 0x04
        goto loc_00568B1F;  // 00568B1B jmp 0x00568B1F
    }
    c.eax = 0u;  // 00568B1D xor eax, eax
loc_00568B1F:
    c.edx = R32(c.eax);  // 00568B1F mov edx, [eax]
    c.ecx = 0xC918CF81u;  // 00568B21 mov ecx, 0xC918CF81
    Push(c, c.ecx);  // 00568B26 push ecx
    Push(c, c.ecx);  // 00568B27 push ecx
    c.ecx = c.esp;  // 00568B28 mov ecx, esp
    W32(c.ecx, c.edx);  // 00568B2A mov [ecx], edx
    CallAt(c, 0x0011E570, 0x00568B31);  // 00568B2C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00568B31 add esp, 0x08
loc_00568B34:
    c.eax = R32(0x921E54u);  // 00568B34 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00568B3B jz 0x00568B52
        c.eax = c.eax + 0x4u;  // 00568B3D add eax, 0x04
        c.eax = R32(c.eax);  // 00568B40 mov eax, [eax]
        Push(c, 0x5E498E4Bu);  // 00568B42 push 0x5E498E4B
        Push(c, c.eax);  // 00568B47 push eax
        CallAt(c, R32(0x9221A4u), 0x00568B4E);  // 00568B48 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 00568B4E add esp, 0x08
        return Ret(c);  // 00568B51 ret
    }
    c.eax = 0u;  // 00568B52 xor eax, eax
    c.eax = R32(c.eax);  // 00568B54 mov eax, [eax]
    Push(c, 0x5E498E4Bu);  // 00568B56 push 0x5E498E4B
    Push(c, c.eax);  // 00568B5B push eax
    CallAt(c, R32(0x9221A4u), 0x00568B62);  // 00568B5C call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00568B62 add esp, 0x08
    return Ret(c);  // 00568B65 ret
}

// BroLvl_liberator_WaitFramesLoop_568C90 (00568C90): a piece of FUN_00568a10 (+0x280); calls Scr_WaitFrames; the script interface's 0x922588, 0x9221A4; a loop
void BroLvl_liberator_WaitFramesLoop_568C90(X86Context& c) {
    c.eax = R32(0x921E54u);  // 00568C90 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xCD4u);  // 00568C95 mov eax, [eax+0xCD4]
    Push(c, c.eax);  // 00568C9B push eax
    CallAt(c, R32(0x922588u), 0x00568CA2);  // 00568C9C call [0x00922588]
    c.ecx = R32(0x921E68u);  // 00568CA2 mov ecx, [0x00921E68]
    c.esp = c.esp + 0x4u;  // 00568CA8 add esp, 0x04
    if (c.eax != c.ecx) goto loc_00568CD7;  // 00568CAD jnz 0x00568CD7
loc_00568CB0:
    Push(c, 0x0u);  // 00568CB0 push 0x00
    CallAt(c, 0x0011E540, 0x00568CB7);  // 00568CB2 call 0x0011E540
    c.ecx = R32(0x921E54u);  // 00568CB7 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xCD4u);  // 00568CBD mov eax, [ecx+0xCD4]
    Push(c, c.eax);  // 00568CC3 push eax
    CallAt(c, R32(0x922588u), 0x00568CCA);  // 00568CC4 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 00568CCA mov ecx, [0x00921E68]
    c.esp = c.esp + 0x8u;  // 00568CD0 add esp, 0x08
    if (c.eax == c.ecx) goto loc_00568CB0;  // 00568CD5 jz 0x00568CB0
loc_00568CD7:
    c.eax = R32(0x921E54u);  // 00568CD7 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00568CDE jz 0x00568CF6
        c.edx = R32(c.eax + 0x4u);  // 00568CE0 mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 00568CE3 add eax, 0x04
        Push(c, 0x485E9011u);  // 00568CE6 push 0x485E9011
        Push(c, c.edx);  // 00568CEB push edx
        CallAt(c, R32(0x9221A4u), 0x00568CF2);  // 00568CEC call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 00568CF2 add esp, 0x08
        return Ret(c);  // 00568CF5 ret
    }
    c.eax = 0u;  // 00568CF6 xor eax, eax
    c.edx = R32(c.eax);  // 00568CF8 mov edx, [eax]
    Push(c, 0x485E9011u);  // 00568CFA push 0x485E9011
    Push(c, c.edx);  // 00568CFF push edx
    CallAt(c, R32(0x9221A4u), 0x00568D06);  // 00568D00 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00568D06 add esp, 0x08
    return Ret(c);  // 00568D09 ret
}

// BroLvl_liberator_WaitLoop_568D90 (00568D90): a piece of FUN_00568a10 (+0x380); calls Scr_Wait; the script interface's 0x922188, 0x922B20, 0x922558; a loop
void BroLvl_liberator_WaitLoop_568D90(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921E54u);  // 00568D90 mov eax, [0x00921E54]
    c.esp = c.esp - 0x18u;  // 00568D95 sub esp, 0x18
    ua = c.eax;
    Push(c, c.esi);  // 00568D9A push esi
    if (ua != 0) {  // 00568D9B jz 0x00568DA2
        c.eax = c.eax + 0x4u;  // 00568D9D add eax, 0x04
        goto loc_00568DA4;  // 00568DA0 jmp 0x00568DA4
    }
    c.eax = 0u;  // 00568DA2 xor eax, eax
loc_00568DA4:
    c.eax = R32(c.eax);  // 00568DA4 mov eax, [eax]
    Push(c, 0x7D1E69EDu);  // 00568DA6 push 0x7D1E69ED
    Push(c, c.eax);  // 00568DAB push eax
    CallAt(c, R32(0x922188u), 0x00568DB2);  // 00568DAC call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00568DB2 add esp, 0x08
    c.esi = 0x14u;  // 00568DB5 mov esi, 0x14
    c.ebx = c.ebx;  // 00568DBA lea ebx, [ebx]
loc_00568DC0:
    c.eax = R32(0x921E68u);  // 00568DC0 mov eax, [0x00921E68]
    Push(c, c.eax);  // 00568DC5 push eax
    c.ecx = c.esp + 0x14u;  // 00568DC6 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00568DCA push ecx
    CallAt(c, R32(0x922B20u), 0x00568DD1);  // 00568DCB call [0x00922B20]
    c.edx = R32(c.eax);  // 00568DD1 mov edx, [eax]
    W32(c.esp + 0xCu, c.edx);  // 00568DD3 mov [esp+0x0C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00568DD7 mov ecx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 00568DDA mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x8u);  // 00568DDE mov edx, [eax+0x08]
    c.ecx = R32(0x921E68u);  // 00568DE1 mov ecx, [0x00921E68]
    c.eax = c.esp + 0xCu;  // 00568DE7 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00568DEB push eax
    Push(c, 0x3F800000u);  // 00568DEC push 0x3F800000
    Push(c, c.ecx);  // 00568DF1 push ecx
    W32(c.esp + 0x20u, c.edx);  // 00568DF2 mov [esp+0x20], edx
    CallAt(c, R32(0x922558u), 0x00568DFC);  // 00568DF6 call [0x00922558]
    Push(c, 0x3DCCCCCDu);  // 00568DFC push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00568E06);  // 00568E01 call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 00568E06 add esp, 0x18
    c.esi = c.esi - 1u;  // 00568E09 dec esi
    if (c.esi != 0) goto loc_00568DC0;  // 00568E0A jnz 0x00568DC0
    c.esi = Pop(c);  // 00568E0C pop esi
    c.esp = c.esp + 0x18u;  // 00568E0D add esp, 0x18
    return Ret(c);  // 00568E10 ret
}

// BroLvl_liberator_Wait_569550 (00569550): the texts Bombay_Wind_Up, Bombay_Wind; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x9221DC; an SEH frame
void BroLvl_liberator_Wait_569550(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00569550 push 0xFFFFFFFF
    Push(c, 0x34C170u);  // 00569552 push 0x34C170
    c.eax = R32(c.fs_base);  // 00569557 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056955D push eax
    W32(c.fs_base, c.esp);  // 0056955E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00569565 sub esp, 0x08
    Push(c, 0x8055ACu);  // 00569568 push 0x8055AC
    c.ecx = c.esp + 0x4u;  // 0056956D lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00569576);  // 00569571 call 0x0011EB50
    c.eax = R32(0x921E54u);  // 00569576 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA18u);  // 0056957B mov eax, [eax+0xA18]
    Push(c, 0x0u);  // 00569581 push 0x00
    Push(c, 0x0u);  // 00569583 push 0x00
    Push(c, 0x0u);  // 00569585 push 0x00
    c.ecx = c.esp + 0xCu;  // 00569587 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0056958B push ecx
    Push(c, c.eax);  // 0056958C push eax
    W32(c.esp + 0x24u, 0x0u);  // 0056958D mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221DCu), 0x0056959B);  // 00569595 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0056959B add esp, 0x14
    c.ecx = c.esp;  // 0056959E lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005695A1 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005695AE);  // 005695A9 call 0x0011D640
    Push(c, 0x4100CCCDu);  // 005695AE push 0x4100CCCD
    CallAt(c, 0x0011E4F0, 0x005695B8);  // 005695B3 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005695B8 add esp, 0x04
    Push(c, 0x8055A0u);  // 005695BB push 0x8055A0
    c.ecx = c.esp + 0x8u;  // 005695C0 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005695C9);  // 005695C4 call 0x0011EB50
    c.edx = R32(0x921E54u);  // 005695C9 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA18u);  // 005695CF mov eax, [edx+0xA18]
    Push(c, 0x0u);  // 005695D5 push 0x00
    Push(c, 0x0u);  // 005695D7 push 0x00
    Push(c, 0x0u);  // 005695D9 push 0x00
    c.ecx = c.esp + 0x10u;  // 005695DB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005695DF push ecx
    Push(c, c.eax);  // 005695E0 push eax
    W32(c.esp + 0x24u, 0x1u);  // 005695E1 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9221DCu), 0x005695EF);  // 005695E9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005695EF add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005695F2 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005695F6 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00569603);  // 005695FE call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00569603 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00569607 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0056960E add esp, 0x14
    return Ret(c);  // 00569611 ret
}

// BroLvl_liberator_WaitTillLoop_56A5D0 (0056A5D0): calls Scr_WaitTill; the script interface's 0x922188, 0x922BA0, 0x922B20, 0x9224C0; a loop; no return of its own (runs on or jumps on)
void BroLvl_liberator_WaitTillLoop_56A5D0(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 0056A5D0 sub esp, 0x30
    Push(c, c.ebx);  // 0056A5D3 push ebx
    Push(c, c.esi);  // 0056A5D4 push esi
    c.esi = R32(c.esp + 0x3Cu);  // 0056A5D5 mov esi, [esp+0x3C]
    Push(c, c.edi);  // 0056A5D9 push edi
    Push(c, 0x6730AE8u);  // 0056A5DA push 0x6730AE8
    Push(c, c.esi);  // 0056A5DF push esi
    CallAt(c, R32(0x922188u), 0x0056A5E6);  // 0056A5E0 call [0x00922188]
    c.ebx = 0x6A3BCC1u;  // 0056A5E6 mov ebx, 0x6A3BCC1
loc_0056A5EB:
    c.edi = R32(0x8C911Cu);  // 0056A5EB mov edi, [0x008C911C]
    c.esp = c.esp + 0x8u;  // 0056A5F1 add esp, 0x08
    c.eax = c.esp + 0x24u;  // 0056A5F4 lea eax, [esp+0x24]
    Push(c, c.esi);  // 0056A5F8 push esi
    Push(c, c.eax);  // 0056A5F9 push eax
    CallAt(c, R32(0x922BA0u), 0x0056A600);  // 0056A5FA call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0056A600 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 0056A602 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 0056A606 mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 0056A609 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 0056A60D mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 0056A610 lea ecx, [esp+0x38]
    Push(c, c.esi);  // 0056A614 push esi
    Push(c, c.ecx);  // 0056A615 push ecx
    W32(c.esp + 0x24u, c.eax);  // 0056A616 mov [esp+0x24], eax
    CallAt(c, R32(0x922B20u), 0x0056A620);  // 0056A61A call [0x00922B20]
    c.edx = R32(c.eax);  // 0056A620 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 0056A622 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 0056A626 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 0056A629 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0056A62D mov edx, [eax+0x08]
    Push(c, c.edi);  // 0056A630 push edi
    c.eax = c.esp + 0x20u;  // 0056A631 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0056A635 push eax
    c.ecx = c.esp + 0x30u;  // 0056A636 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0056A63A push ecx
    Push(c, 0x6A3BCC1u);  // 0056A63B push 0x6A3BCC1
    Push(c, c.esi);  // 0056A640 push esi
    W32(c.esp + 0x44u, c.edx);  // 0056A641 mov [esp+0x44], edx
    CallAt(c, R32(0x9224C0u), 0x0056A64B);  // 0056A645 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0056A64B add esp, 0x24
    Push(c, c.ebx);  // 0056A64E push ebx
    Push(c, c.ecx);  // 0056A64F push ecx
    c.eax = c.esp;  // 0056A650 mov eax, esp
    W32(c.eax, c.esi);  // 0056A652 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0056A659);  // 0056A654 call 0x0011E570
    goto loc_0056A5EB;  // 0056A659 jmp 0x0056A5EB
}

// BroLvl_liberator_Wait_56BD20 (0056BD20): a piece of FUN_0056bcb0 (+0x70); calls Scr_Wait, ScrField_003768B8_IsDefined_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x9221F4, 0x922540
void BroLvl_liberator_Wait_56BD20(X86Context& c) {
    Push(c, c.esi);  // 0056BD20 push esi
    Push(c, c.edi);  // 0056BD21 push edi
    Push(c, 0x3F800000u);  // 0056BD22 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0056BD2C);  // 0056BD27 call 0x0011E4F0
    c.edi = R32(c.esp + 0x10u);  // 0056BD2C mov edi, [esp+0x10]
    c.eax = c.esp;  // 0056BD30 mov eax, esp
    c.esi = c.esp + 0x10u;  // 0056BD32 lea esi, [esp+0x10]
    W32(c.eax, c.edi);  // 0056BD36 mov [eax], edi
    CallAt(c, 0x0056AE40, 0x0056BD3D);  // 0056BD38 call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0056BD3D mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0056BD3F add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0056BD44 jz 0x0056BD88
        Push(c, c.edi);  // 0056BD46 push edi
        CallAt(c, 0x0011DB20, 0x0056BD4C);  // 0056BD47 call 0x0011DB20
        c.esi = c.eax;  // 0056BD4C mov esi, eax
        c.esp = c.esp + 0x4u;  // 0056BD4E add esp, 0x04
        if (c.esi == 0) {  // 0056BD53 jnz 0x0056BD5A
            c.esi = 0x922E94u;  // 0056BD55 mov esi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 0056BD5A push 0x3768B8
        c.ecx = c.esi;  // 0056BD5F mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0056BD66);  // 0056BD61 call 0x0011DB70
        if (c.eax == 0) {  // 0056BD68 jnz 0x0056BD7C
            c.eax = R32(0x922EC0u);  // 0056BD6A mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0056BD6F push eax
            Push(c, 0x3768B8u);  // 0056BD70 push 0x3768B8
            c.ecx = c.esi;  // 0056BD75 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0056BD7C);  // 0056BD77 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 0056BD7C mov eax, [eax]
        Push(c, c.eax);  // 0056BD7E push eax
        CallAt(c, R32(0x9221F4u), 0x0056BD85);  // 0056BD7F call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0056BD85 add esp, 0x04
    }
    Push(c, c.edi);  // 0056BD88 push edi
    CallAt(c, R32(0x922540u), 0x0056BD8F);  // 0056BD89 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0056BD8F add esp, 0x04
    c.edi = Pop(c);  // 0056BD92 pop edi
    c.esi = Pop(c);  // 0056BD93 pop esi
    return Ret(c);  // 0056BD94 ret
}

// BroLvl_liberator_WaitTill_56E210 (0056E210): the texts I shot my baddie down! ->; calls Scr_WaitTill, Scr_Wait, ScrHandle_GetString2B50, BroLvl_liberator_SendMessageB, ScriptString_Release; the script interface's 0x9221A4; an SEH frame
void BroLvl_liberator_WaitTill_56E210(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0056E210 push 0xFFFFFFFF
    Push(c, 0x34C2D1u);  // 0056E212 push 0x34C2D1
    c.eax = R32(c.fs_base);  // 0056E217 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056E21D push eax
    W32(c.fs_base, c.esp);  // 0056E21E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0056E225 sub esp, 0x08
    c.eax = 0x6730AE8u;  // 0056E228 mov eax, 0x6730AE8
    Push(c, c.eax);  // 0056E22D push eax
    Push(c, c.ecx);  // 0056E22E push ecx
    c.ecx = R32(c.esp + 0x24u);  // 0056E22F mov ecx, [esp+0x24]
    c.eax = c.esp;  // 0056E233 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0056E235 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0056E239 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0056E240);  // 0056E23B call 0x0011E570
    Push(c, 0x3F800000u);  // 0056E240 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0056E24A);  // 0056E245 call 0x0011E4F0
    c.edx = R32(c.esp + 0x24u);  // 0056E24A mov edx, [esp+0x24]
    Push(c, 0xB6A4530u);  // 0056E24E push 0xB6A4530
    Push(c, c.edx);  // 0056E253 push edx
    CallAt(c, R32(0x9221A4u), 0x0056E25A);  // 0056E254 call [0x009221A4]
    c.esp = c.esp + 0x14u;  // 0056E25A add esp, 0x14
    c.eax = c.esp;  // 0056E25D lea eax, [esp]
    Push(c, c.eax);  // 0056E260 push eax
    c.ecx = c.esp + 0x20u;  // 0056E261 lea ecx, [esp+0x20]
    CallAt(c, 0x00119EF0, 0x0056E26A);  // 0056E265 call 0x00119EF0
    Push(c, c.eax);  // 0056E26A push eax
    Push(c, 0x8056CCu);  // 0056E26B push 0x8056CC
    W32(c.esp + 0x18u, 0x0u);  // 0056E270 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x005B4720, 0x0056E27D);  // 0056E278 call 0x005B4720
    c.esp = c.esp + 0x8u;  // 0056E27D add esp, 0x08
    c.ecx = c.esp;  // 0056E280 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0056E283 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0056E290);  // 0056E28B call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0056E290 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0056E294 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0056E29B add esp, 0x14
    return Ret(c);  // 0056E29E ret
}

// BroLvl_liberator_WaitTill_5708C0 (005708C0): a piece of FUN_005703b0 (+0x510); calls ScrField_003768B8_IsDefined_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_WaitTill; the script interface's 0x9221F4
void BroLvl_liberator_WaitTill_5708C0(X86Context& c) {
    Push(c, c.esi);  // 005708C0 push esi
    Push(c, c.edi);  // 005708C1 push edi
    c.edi = R32(c.esp + 0x10u);  // 005708C2 mov edi, [esp+0x10]
    Push(c, c.ecx);  // 005708C6 push ecx
    c.eax = c.esp;  // 005708C7 mov eax, esp
    c.esi = c.esp + 0x14u;  // 005708C9 lea esi, [esp+0x14]
    W32(c.eax, c.edi);  // 005708CD mov [eax], edi
    CallAt(c, 0x0056AE40, 0x005708D4);  // 005708CF call 0x0056AE40
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 005708D4 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 005708D6 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_0057093B;  // 005708DB jz 0x0057093B
    Push(c, c.edi);  // 005708DD push edi
    CallAt(c, 0x0011DB20, 0x005708E3);  // 005708DE call 0x0011DB20
    c.esi = c.eax;  // 005708E3 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005708E5 add esp, 0x04
    if (c.esi == 0) {  // 005708EA jnz 0x005708F1
        c.esi = 0x922E94u;  // 005708EC mov esi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 005708F1 push 0x3768B8
    c.ecx = c.esi;  // 005708F6 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005708FD);  // 005708F8 call 0x0011DB70
    if (c.eax == 0) {  // 005708FF jnz 0x00570913
        c.eax = R32(0x922EC0u);  // 00570901 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00570906 push eax
        Push(c, 0x3768B8u);  // 00570907 push 0x3768B8
        c.ecx = c.esi;  // 0057090C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00570913);  // 0057090E call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 00570913 mov esi, [eax]
    c.eax = 0x6730AE8u;  // 00570915 mov eax, 0x6730AE8
    Push(c, c.eax);  // 0057091A push eax
    Push(c, c.ecx);  // 0057091B push ecx
    c.eax = c.esp;  // 0057091C mov eax, esp
    W32(c.eax, c.edi);  // 0057091E mov [eax], edi
    CallAt(c, 0x0011E570, 0x00570925);  // 00570920 call 0x0011E570
    c.eax = R32(0x922EC0u);  // 00570925 mov eax, [0x00922EC0]
    c.esp = c.esp + 0x8u;  // 0057092A add esp, 0x08
    if (c.esi == c.eax) goto loc_0057093B;  // 0057092F jz 0x0057093B
    Push(c, c.esi);  // 00570931 push esi
    CallAt(c, R32(0x9221F4u), 0x00570938);  // 00570932 call [0x009221F4]
    c.esp = c.esp + 0x4u;  // 00570938 add esp, 0x04
loc_0057093B:
    c.edi = Pop(c);  // 0057093B pop edi
    c.esi = Pop(c);  // 0057093C pop esi
    return Ret(c);  // 0057093D ret
}

// BroLvl_liberator_WaitTill_573B00 (00573B00): a piece of FUN_005739c0 (+0x140); calls Scr_WaitTill, Scr_AddThreadImport; the script interface's 0x922188
void BroLvl_liberator_WaitTill_573B00(X86Context& c) {
    c.eax = R32(0x921E54u);  // 00573B00 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 00573B07 jz 0x00573B0E
        c.eax = c.eax + 0x4u;  // 00573B09 add eax, 0x04
        goto loc_00573B10;  // 00573B0C jmp 0x00573B10
    }
    c.eax = 0u;  // 00573B0E xor eax, eax
loc_00573B10:
    c.eax = R32(c.eax);  // 00573B10 mov eax, [eax]
    Push(c, 0xF123B299u);  // 00573B12 push 0xF123B299
    Push(c, c.eax);  // 00573B17 push eax
    CallAt(c, R32(0x922188u), 0x00573B1E);  // 00573B18 call [0x00922188]
    c.eax = R32(0x921E54u);  // 00573B1E mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00573B23 add esp, 0x08
    if (c.eax != 0) {  // 00573B28 jz 0x00573B2F
        c.ecx = c.eax + 0x4u;  // 00573B2A lea ecx, [eax+0x04]
        goto loc_00573B31;  // 00573B2D jmp 0x00573B31
    }
    c.ecx = 0u;  // 00573B2F xor ecx, ecx
loc_00573B31:
    c.eax = 0x799424BFu;  // 00573B31 mov eax, 0x799424BF
    Push(c, c.eax);  // 00573B36 push eax
    Push(c, c.ecx);  // 00573B37 push ecx
    c.ecx = R32(c.ecx);  // 00573B38 mov ecx, [ecx]
    c.eax = c.esp;  // 00573B3A mov eax, esp
    W32(c.eax, c.ecx);  // 00573B3C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00573B43);  // 00573B3E call 0x0011E570
    c.edx = R32(c.esp + 0xCu);  // 00573B43 mov edx, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00573B47 add esp, 0x04
    c.eax = c.esp;  // 00573B4A mov eax, esp
    Push(c, 0x56A510u);  // 00573B4C push 0x56A510
    Push(c, 0x0u);  // 00573B51 push 0x00
    Push(c, 0x0u);  // 00573B53 push 0x00
    Push(c, 0x0u);  // 00573B55 push 0x00
    Push(c, 0x0u);  // 00573B57 push 0x00
    W32(c.eax, c.edx);  // 00573B59 mov [eax], edx
    CallAt(c, 0x0011A910, 0x00573B60);  // 00573B5B call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00573B60 add esp, 0x18
    return Ret(c);  // 00573B63 ret
}

// BroLvl_liberator_WaitTill_574080 (00574080): a piece of FUN_005739c0 (+0x6C0); calls Scr_WaitTill, Scr_WaitFrames, Scr_AddThreadImport
void BroLvl_liberator_WaitTill_574080(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921E54u);  // 00574080 mov eax, [0x00921E54]
    ua = c.eax;
    Push(c, c.esi);  // 00574087 push esi
    if (ua != 0) {  // 00574088 jz 0x0057408F
        c.ecx = c.eax + 0x4u;  // 0057408A lea ecx, [eax+0x04]
        goto loc_00574091;  // 0057408D jmp 0x00574091
    }
    c.ecx = 0u;  // 0057408F xor ecx, ecx
loc_00574091:
    c.eax = 0x2465537Du;  // 00574091 mov eax, 0x2465537D
    Push(c, c.eax);  // 00574096 push eax
    Push(c, c.ecx);  // 00574097 push ecx
    c.ecx = R32(c.ecx);  // 00574098 mov ecx, [ecx]
    c.eax = c.esp;  // 0057409A mov eax, esp
    W32(c.eax, c.ecx);  // 0057409C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005740A3);  // 0057409E call 0x0011E570
    c.esi = R32(c.esp + 0x10u);  // 005740A3 mov esi, [esp+0x10]
    c.esp = c.esp + 0x8u;  // 005740A7 add esp, 0x08
    c.eax = 0xE2A210CFu;  // 005740AA mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005740AF push eax
    Push(c, c.ecx);  // 005740B0 push ecx
    c.eax = c.esp;  // 005740B1 mov eax, esp
    W32(c.eax, c.esi);  // 005740B3 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005740BA);  // 005740B5 call 0x0011E570
    c.edx = R32(0x921E54u);  // 005740BA mov edx, [0x00921E54]
    Push(c, 0x0u);  // 005740C0 push 0x00
    W32(c.edx + 0x9F8u, 0x4u);  // 005740C2 mov dword ptr [edx+0x9F8], 0x04
    CallAt(c, 0x0011E540, 0x005740D1);  // 005740CC call 0x0011E540
    c.esp = c.esp + 0x8u;  // 005740D1 add esp, 0x08
    c.eax = c.esp;  // 005740D4 mov eax, esp
    Push(c, 0x574080u);  // 005740D6 push 0x574080
    Push(c, 0x0u);  // 005740DB push 0x00
    Push(c, 0x0u);  // 005740DD push 0x00
    Push(c, 0x0u);  // 005740DF push 0x00
    Push(c, 0x0u);  // 005740E1 push 0x00
    W32(c.eax, c.esi);  // 005740E3 mov [eax], esi
    CallAt(c, 0x0011A910, 0x005740EA);  // 005740E5 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005740EA add esp, 0x18
    c.esi = Pop(c);  // 005740ED pop esi
    return Ret(c);  // 005740EE ret
}

// BroLvl_liberator_Wait_599610 (00599610): a piece of FUN_00599580 (+0x90); calls Scr_Wait, DynArray_Resize, BroLvl_liberator_PlayDialogArray
void BroLvl_liberator_Wait_599610(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921E54u);  // 00599610 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x860u)));  // 00599615 mov cl, byte ptr [eax+0x860]
    ua = (c.ecx & 0xFF);
    Push(c, c.ebx);  // 0059961D push ebx
    Push(c, c.esi);  // 0059961E push esi
    Push(c, c.edi);  // 0059961F push edi
    if (ua == 0) {  // 00599620 jnz 0x00599690
        Push(c, 0x3E800000u);  // 00599622 push 0x3E800000
        W8(c.eax + 0x860u, uint8_t(0x1u));  // 00599627 mov byte ptr [eax+0x860], 0x01
        CallAt(c, 0x0011E4F0, 0x00599633);  // 0059962E call 0x0011E4F0
        c.esi = R32(0x921E54u);  // 00599633 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xC9Cu);  // 00599639 mov eax, [esi+0xC9C]
        c.esi = c.esi + 0xC94u;  // 0059963F add esi, 0xC94
        c.esp = c.esp + 0x4u;  // 00599645 add esp, 0x04
        ua = c.eax;
        c.edi = 0x8u;  // 0059964A mov edi, 0x08
        c.ebx = 0x7u;  // 0059964F mov ebx, 0x07
        if (int32_t(ua) == 0) {  // 00599654 jnbe 0x00599661
            Push(c, 0x4u);  // 00599656 push 0x04
            Push(c, 0x1u);  // 00599658 push 0x01
            c.ecx = c.esi;  // 0059965A mov ecx, esi
            CallAt(c, 0x00015A90, 0x00599661);  // 0059965C call 0x00015A90
        }
        c.esi = R32(c.esi);  // 00599661 mov esi, [esi]
        c.eax = R32(c.esi);  // 00599663 mov eax, [esi]
        Push(c, c.ecx);  // 00599665 push ecx
        c.ecx = c.esp;  // 00599666 mov ecx, esp
        Push(c, c.edi);  // 00599668 push edi
        Push(c, c.ebx);  // 00599669 push ebx
        W8(c.ecx, uint8_t(0x1u));  // 0059966A mov byte ptr [ecx], 0x01
        Push(c, c.ecx);  // 0059966D push ecx
        c.ecx = c.esp;  // 0059966E mov ecx, esp
        W32(c.ecx, c.eax);  // 00599670 mov [ecx], eax
        CallAt(c, 0x00593690, 0x00599677);  // 00599672 call 0x00593690
        Push(c, 0x41200000u);  // 00599677 push 0x41200000
        CallAt(c, 0x0011E4F0, 0x00599681);  // 0059967C call 0x0011E4F0
        c.eax = R32(0x921E54u);  // 00599681 mov eax, [0x00921E54]
        c.esp = c.esp + 0x14u;  // 00599686 add esp, 0x14
        W8(c.eax + 0x860u, uint8_t(0x0u));  // 00599689 mov byte ptr [eax+0x860], 0x00
    }
    c.edi = Pop(c);  // 00599690 pop edi
    c.esi = Pop(c);  // 00599691 pop esi
    c.ebx = Pop(c);  // 00599692 pop ebx
    return Ret(c);  // 00599693 ret
}

// BroLvl_liberator_Wait_5996A0 (005996A0): calls Scr_Wait, DynArray_Resize, Scr_StartThread_ent_ent_ent_KASSPASS
void BroLvl_liberator_Wait_5996A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 005996A0 sub esp, 0x08
    Push(c, c.esi);  // 005996A3 push esi
    Push(c, 0x3F800000u);  // 005996A4 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005996AE);  // 005996A9 call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 005996AE mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005996B4 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005996BA add esi, 0xC94
    c.esp = c.esp + 0x4u;  // 005996C0 add esp, 0x04
    ua = c.eax; ub = 0x1u;
    W32(c.esp + 0x4u, 0x9u);  // 005996C6 mov dword ptr [esp+0x04], 0x09
    W32(c.esp + 0x8u, 0x7u);  // 005996CE mov dword ptr [esp+0x08], 0x07
    if (ua <= ub) {  // 005996D6 jnbe 0x005996E3
        Push(c, 0x5u);  // 005996D8 push 0x05
        Push(c, 0x2u);  // 005996DA push 0x02
        c.ecx = c.esi;  // 005996DC mov ecx, esi
        CallAt(c, 0x00015A90, 0x005996E3);  // 005996DE call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005996E3 mov eax, [esi]
    c.ecx = c.esp + 0x4u;  // 005996E5 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 005996E9 push ecx
    c.edx = c.esp + 0xCu;  // 005996EA lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005996EE push edx
    Push(c, c.ecx);  // 005996EF push ecx
    c.ecx = c.esp;  // 005996F0 mov ecx, esp
    Push(c, 0x597C00u);  // 005996F2 push 0x597C00
    Push(c, 0x0u);  // 005996F7 push 0x00
    Push(c, 0x0u);  // 005996F9 push 0x00
    c.eax = c.eax + 0x4u;  // 005996FB add eax, 0x04
    c.eax = R32(c.eax);  // 005996FE mov eax, [eax]
    Push(c, 0x0u);  // 00599700 push 0x00
    Push(c, 0x0u);  // 00599702 push 0x00
    W32(c.ecx, c.eax);  // 00599704 mov [ecx], eax
    CallAt(c, 0x0052CBD0, 0x0059970B);  // 00599706 call 0x0052CBD0
    c.ecx = R32(0x921E54u);  // 0059970B mov ecx, [0x00921E54]
    c.esp = c.esp + 0x20u;  // 00599711 add esp, 0x20
    W8(c.ecx + 0x8A5u, uint8_t(0x1u));  // 00599714 mov byte ptr [ecx+0x8A5], 0x01
    c.esi = Pop(c);  // 0059971B pop esi
    c.esp = c.esp + 0x8u;  // 0059971C add esp, 0x08
    return Ret(c);  // 0059971F ret
}

// BroLvl_liberator_LevelScript_liberator_SetImportCallbacks_RunOn_599D60 (00599D60): a piece of LevelScript_liberator_SetImportCallbacks (+0x80); calls DynArray_Resize, BroLvl_liberator_PlayDialogArray
void BroLvl_liberator_LevelScript_liberator_SetImportCallbacks_RunOn_599D60(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x921E54u);  // 00599D60 mov eax, [0x00921E54]
    ua = uint32_t(R8(c.eax + 0xD34u)); ub = 0x1u;
    Push(c, c.ebp);  // 00599D6C push ebp
    Push(c, c.esi);  // 00599D6D push esi
    Push(c, c.edi);  // 00599D6E push edi
    if (ua != ub) {  // 00599D6F jz 0x00599DC0
        W8(c.eax + 0xD34u, uint8_t(0x1u));  // 00599D71 mov byte ptr [eax+0xD34], 0x01
        c.esi = R32(0x921E54u);  // 00599D78 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xC9Cu);  // 00599D7E mov eax, [esi+0xC9C]
        c.esi = c.esi + 0xC94u;  // 00599D84 add esi, 0xC94
        ua = c.eax; ub = 0x1u;
        c.edi = 0x10u;  // 00599D8D mov edi, 0x10
        c.ebp = 0x4u;  // 00599D92 mov ebp, 0x04
        if (ua <= ub) {  // 00599D97 jnbe 0x00599DA4
            Push(c, 0x5u);  // 00599D99 push 0x05
            Push(c, 0x2u);  // 00599D9B push 0x02
            c.ecx = c.esi;  // 00599D9D mov ecx, esi
            CallAt(c, 0x00015A90, 0x00599DA4);  // 00599D9F call 0x00015A90
        }
        c.eax = R32(c.esi);  // 00599DA4 mov eax, [esi]
        Push(c, c.ecx);  // 00599DA6 push ecx
        c.ecx = c.esp;  // 00599DA7 mov ecx, esp
        Push(c, c.edi);  // 00599DA9 push edi
        c.eax = c.eax + 0x4u;  // 00599DAA add eax, 0x04
        c.eax = R32(c.eax);  // 00599DAD mov eax, [eax]
        Push(c, c.ebp);  // 00599DAF push ebp
        W8(c.ecx, uint8_t(0x1u));  // 00599DB0 mov byte ptr [ecx], 0x01
        Push(c, c.ecx);  // 00599DB3 push ecx
        c.ecx = c.esp;  // 00599DB4 mov ecx, esp
        W32(c.ecx, c.eax);  // 00599DB6 mov [ecx], eax
        CallAt(c, 0x00593690, 0x00599DBD);  // 00599DB8 call 0x00593690
        c.esp = c.esp + 0x10u;  // 00599DBD add esp, 0x10
    }
    c.edi = Pop(c);  // 00599DC0 pop edi
    c.esi = Pop(c);  // 00599DC1 pop esi
    c.ebp = Pop(c);  // 00599DC2 pop ebp
    return Ret(c);  // 00599DC3 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00567DD0) { decomp::BroLvl_liberator_WaitTill_567DD0(ctx); }
DECOMP_FUNC(00568AF0) { decomp::BroLvl_liberator_WaitTill_568AF0(ctx); }
DECOMP_FUNC(00568C90) { decomp::BroLvl_liberator_WaitFramesLoop_568C90(ctx); }
DECOMP_FUNC(00568D90) { decomp::BroLvl_liberator_WaitLoop_568D90(ctx); }
DECOMP_FUNC(00569550) { decomp::BroLvl_liberator_Wait_569550(ctx); }
DECOMP_FUNC(0056A5D0) { decomp::BroLvl_liberator_WaitTillLoop_56A5D0(ctx); }
DECOMP_FUNC(0056BD20) { decomp::BroLvl_liberator_Wait_56BD20(ctx); }
DECOMP_FUNC(0056E210) { decomp::BroLvl_liberator_WaitTill_56E210(ctx); }
DECOMP_FUNC(005708C0) { decomp::BroLvl_liberator_WaitTill_5708C0(ctx); }
DECOMP_FUNC(00573B00) { decomp::BroLvl_liberator_WaitTill_573B00(ctx); }
DECOMP_FUNC(00574080) { decomp::BroLvl_liberator_WaitTill_574080(ctx); }
DECOMP_FUNC(00599610) { decomp::BroLvl_liberator_Wait_599610(ctx); }
DECOMP_FUNC(005996A0) { decomp::BroLvl_liberator_Wait_5996A0(ctx); }
DECOMP_FUNC(00599D60) { decomp::BroLvl_liberator_LevelScript_liberator_SetImportCallbacks_RunOn_599D60(ctx); }
