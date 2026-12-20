// script / OMAHEACH mission section, agent 1 round 76: omaheach level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}

// BroLvl_omaha_beach_WaitFramesLoop_692F50 (00692F50): calls Scr_EndOnString, Scr_HashScriptString, Scr_WaitFrames; the script interface's 0x9221A4; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_WaitFramesLoop_692F50(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00692F50 push 0xFFFFFFFF
    Push(c, 0x35B79Cu);  // 00692F52 push 0x35B79C
    c.eax = R32(c.fs_base);  // 00692F57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00692F5D push eax
    W32(c.fs_base, c.esp);  // 00692F5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00692F65 push ecx
    Push(c, c.esi);  // 00692F66 push esi
    c.ecx = R32(c.esp + 0x3Cu);  // 00692F67 mov ecx, [esp+0x3C]
    ua = c.ecx;
    W32(c.esp + 0x10u, 0x2u);  // 00692F6D mov dword ptr [esp+0x10], 0x02
    if (ua == 0) goto loc_00692F9A;  // 00692F75 jz 0x00692F9A
    c.eax = R32(0x921F94u);  // 00692F77 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 00692F7E jz 0x00692F85
        c.eax = c.eax + 0x4u;  // 00692F80 add eax, 0x04
        goto loc_00692F87;  // 00692F83 jmp 0x00692F87
    }
    c.eax = 0u;  // 00692F85 xor eax, eax
loc_00692F87:
    c.eax = R32(c.eax);  // 00692F87 mov eax, [eax]
    c.ecx = c.ecx + 0x6u;  // 00692F89 add ecx, 0x06
    Push(c, c.ecx);  // 00692F8C push ecx
    Push(c, c.ecx);  // 00692F8D push ecx
    c.ecx = c.esp;  // 00692F8E mov ecx, esp
    W32(c.ecx, c.eax);  // 00692F90 mov [ecx], eax
    CallAt(c, 0x0011D930, 0x00692F97);  // 00692F92 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 00692F97 add esp, 0x08
loc_00692F9A:
    c.eax = R32(c.esp + 0x38u);  // 00692F9A mov eax, [esp+0x38]
    if (c.eax == 0) goto loc_00693000;  // 00692FA0 jz 0x00693000
    c.eax = R32(0x921F94u);  // 00692FA2 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 00692FA9 jz 0x00692FB0
        c.esi = c.eax + 0x4u;  // 00692FAB lea esi, [eax+0x04]
        goto loc_00692FB2;  // 00692FAE jmp 0x00692FB2
    }
    c.esi = 0u;  // 00692FB0 xor esi, esi
loc_00692FB2:
    c.eax = c.esp + 0x38u;  // 00692FB2 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00692FB6 push eax
    c.ecx = c.esp + 0x8u;  // 00692FB7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00692FBB push ecx
    CallAt(c, 0x0011D8B0, 0x00692FC1);  // 00692FBC call 0x0011D8B0
    c.eax = R32(c.eax);  // 00692FC1 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00692FC3 mov ecx, [esi]
    Push(c, c.eax);  // 00692FC5 push eax
    Push(c, c.ecx);  // 00692FC6 push ecx
    CallAt(c, R32(0x9221A4u), 0x00692FCD);  // 00692FC7 call [0x009221A4]
    c.eax = R32(0x921F94u);  // 00692FCD mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 00692FD2 add esp, 0x10
    if (c.eax != 0) {  // 00692FD7 jz 0x00692FDE
        c.eax = c.eax + 0x4u;  // 00692FD9 add eax, 0x04
        goto loc_00692FE0;  // 00692FDC jmp 0x00692FE0
    }
    c.eax = 0u;  // 00692FDE xor eax, eax
loc_00692FE0:
    c.ecx = R32(c.esp + 0x38u);  // 00692FE0 mov ecx, [esp+0x38]
    ua = c.ecx;
    c.eax = R32(c.eax);  // 00692FE6 mov eax, [eax]
    if (ua != 0) {  // 00692FE8 jz 0x00692FEF
        c.ecx = c.ecx + 0x6u;  // 00692FEA add ecx, 0x06
        goto loc_00692FF1;  // 00692FED jmp 0x00692FF1
    }
    c.ecx = 0u;  // 00692FEF xor ecx, ecx
loc_00692FF1:
    Push(c, c.ecx);  // 00692FF1 push ecx
    Push(c, c.ecx);  // 00692FF2 push ecx
    c.ecx = c.esp;  // 00692FF3 mov ecx, esp
    W32(c.ecx, c.eax);  // 00692FF5 mov [ecx], eax
    CallAt(c, 0x0011D930, 0x00692FFC);  // 00692FF7 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 00692FFC add esp, 0x08
loc_00693000:
    Push(c, 0x0u);  // 00693000 push 0x00
    CallAt(c, 0x0011E540, 0x00693007);  // 00693002 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00693007 add esp, 0x04
    goto loc_00693000;  // 0069300A jmp 0x00693000
}

// BroLvl_omaha_beach_Wait_6963B0 (006963B0): the texts black; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x92248C, 0x922A48, 0x922A50, 0x922A68, 0x9228EC, 0x922A78, 0x92290C; an SEH frame
void BroLvl_omaha_beach_Wait_6963B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006963B0 push 0xFFFFFFFF
    Push(c, 0x35BAA2u);  // 006963B2 push 0x35BAA2
    c.eax = R32(c.fs_base);  // 006963B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006963BD push eax
    W32(c.fs_base, c.esp);  // 006963BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006963C5 sub esp, 0x08
    c.eax = c.esp + 0x4u;  // 006963C8 lea eax, [esp+0x04]
    Push(c, c.eax);  // 006963CC push eax
    CallAt(c, R32(0x92248Cu), 0x006963D3);  // 006963CD call [0x0092248C]
    c.eax = R32(c.eax);  // 006963D3 mov eax, [eax]
    c.ecx = R32(0x921F94u);  // 006963D5 mov ecx, [0x00921F94]
    W32(c.ecx + 0x2E0u, c.eax);  // 006963DB mov [ecx+0x2E0], eax
    c.edx = R32(0x921F94u);  // 006963E1 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x2E0u);  // 006963E7 mov eax, [edx+0x2E0]
    Push(c, 0x0u);  // 006963ED push 0x00
    Push(c, c.eax);  // 006963EF push eax
    CallAt(c, R32(0x922A48u), 0x006963F6);  // 006963F0 call [0x00922A48]
    c.ecx = R32(0x921F94u);  // 006963F6 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x2E0u);  // 006963FC mov edx, [ecx+0x2E0]
    Push(c, 0x0u);  // 00696402 push 0x00
    Push(c, c.edx);  // 00696404 push edx
    CallAt(c, R32(0x922A50u), 0x0069640B);  // 00696405 call [0x00922A50]
    c.eax = R32(0x921F94u);  // 0069640B mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x2E0u);  // 00696410 mov ecx, [eax+0x2E0]
    Push(c, 0x0u);  // 00696416 push 0x00
    Push(c, c.ecx);  // 00696418 push ecx
    CallAt(c, R32(0x922A68u), 0x0069641F);  // 00696419 call [0x00922A68]
    c.esp = c.esp + 0x1Cu;  // 0069641F add esp, 0x1C
    Push(c, 0x7F51F8u);  // 00696422 push 0x7F51F8
    c.ecx = c.esp + 0x4u;  // 00696427 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00696430);  // 0069642B call 0x0011EB50
    c.eax = R32(0x921F94u);  // 00696430 mov eax, [0x00921F94]
    Push(c, 0x1E0u);  // 00696435 push 0x1E0
    Push(c, 0x280u);  // 0069643A push 0x280
    c.edx = c.esp + 0x8u;  // 0069643F lea edx, [esp+0x08]
    c.eax = c.eax + 0x2E0u;  // 00696443 add eax, 0x2E0
    Push(c, c.edx);  // 00696448 push edx
    Push(c, c.eax);  // 00696449 push eax
    W32(c.esp + 0x20u, 0x0u);  // 0069644A mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9228ECu), 0x00696458);  // 00696452 call [0x009228EC]
    c.esp = c.esp + 0x10u;  // 00696458 add esp, 0x10
    c.ecx = c.esp;  // 0069645B lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0069645E mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069646B);  // 00696466 call 0x0011D640
    c.eax = R32(0x921F94u);  // 0069646B mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x2E0u);  // 00696470 mov ecx, [eax+0x2E0]
    Push(c, 0x0u);  // 00696476 push 0x00
    Push(c, c.ecx);  // 00696478 push ecx
    CallAt(c, R32(0x922A78u), 0x0069647F);  // 00696479 call [0x00922A78]
    c.edx = R32(0x921F94u);  // 0069647F mov edx, [0x00921F94]
    c.edx = c.edx + 0x2E0u;  // 00696485 add edx, 0x2E0
    Push(c, 0x3F800000u);  // 0069648B push 0x3F800000
    Push(c, c.edx);  // 00696490 push edx
    CallAt(c, R32(0x92290Cu), 0x00696497);  // 00696491 call [0x0092290C]
    c.eax = R32(0x921F94u);  // 00696497 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x2E0u);  // 0069649C mov ecx, [eax+0x2E0]
    Push(c, 0xFFu);  // 006964A2 push 0xFF
    Push(c, c.ecx);  // 006964A7 push ecx
    CallAt(c, R32(0x922A78u), 0x006964AE);  // 006964A8 call [0x00922A78]
    Push(c, 0x3F800000u);  // 006964AE push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006964B8);  // 006964B3 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x24u);  // 006964B8 mov ecx, [esp+0x24]
    W32(c.fs_base, c.ecx);  // 006964BC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x30u;  // 006964C3 add esp, 0x30
    return Ret(c);  // 006964C6 ret
}

// BroLvl_omaha_beach_RunOnLoop_6969D0 (006969D0): a piece of FUN_006964d0 (+0x500); the texts omaha_boat_drones; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTillArgs; the script interface's 0x922188, 0x9225F0, 0x9225E4; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_RunOnLoop_6969D0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006969D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006969D6 push 0xFFFFFFFF
    Push(c, 0x35BB12u);  // 006969D8 push 0x35BB12
    Push(c, c.eax);  // 006969DD push eax
    W32(c.fs_base, c.esp);  // 006969DE mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 006969E5 push ebx
    Push(c, c.ebp);  // 006969E6 push ebp
    Push(c, c.esi);  // 006969E7 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 006969E8 mov esi, [esp+0x1C]
    Push(c, c.edi);  // 006969EC push edi
    Push(c, 0x6730AE8u);  // 006969ED push 0x6730AE8
    Push(c, c.esi);  // 006969F2 push esi
    CallAt(c, R32(0x922188u), 0x006969F9);  // 006969F3 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006969F9 add esp, 0x08
    Push(c, 0x815B74u);  // 006969FC push 0x815B74
    c.ecx = c.esp + 0x24u;  // 00696A01 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00696A0A);  // 00696A05 call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 00696A0A lea eax, [esp+0x20]
    Push(c, c.eax);  // 00696A0E push eax
    c.edi = 0u;  // 00696A0F xor edi, edi
    Push(c, c.esi);  // 00696A11 push esi
    W32(c.esp + 0x20u, c.edi);  // 00696A12 mov [esp+0x20], edi
    CallAt(c, R32(0x9225F0u), 0x00696A1C);  // 00696A16 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 00696A1C add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 00696A1F lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00696A23 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00696A30);  // 00696A2B call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 00696A30 mov eax, [esp+0x24]
    if (c.eax > 0x6u) goto loc_00696A76;  // 00696A37 jnbe 0x00696A76
    switch (R32(c.eax * 4 + 0x696AD8u)) {  // 00696A39 jmp [eax*4+0x696AD8]
    case 0x696A40u: goto loc_00696A40;
    case 0x696A48u: goto loc_00696A48;
    case 0x696A50u: goto loc_00696A50;
    case 0x696A58u: goto loc_00696A58;
    case 0x696A60u: goto loc_00696A60;
    case 0x696A68u: goto loc_00696A68;
    case 0x696A70u: goto loc_00696A70;
    default: return Jump(c, R32(c.eax * 4 + 0x696AD8u));
    }
loc_00696A40:
    c.edi = R32(0x8CAA78u);  // 00696A40 mov edi, [0x008CAA78]
    goto loc_00696A76;  // 00696A46 jmp 0x00696A76
loc_00696A48:
    c.edi = R32(0x8CAA84u);  // 00696A48 mov edi, [0x008CAA84]
    goto loc_00696A76;  // 00696A4E jmp 0x00696A76
loc_00696A50:
    c.edi = R32(0x8CAA90u);  // 00696A50 mov edi, [0x008CAA90]
    goto loc_00696A76;  // 00696A56 jmp 0x00696A76
loc_00696A58:
    c.edi = R32(0x8CAA9Cu);  // 00696A58 mov edi, [0x008CAA9C]
    goto loc_00696A76;  // 00696A5E jmp 0x00696A76
loc_00696A60:
    c.edi = R32(0x8CAAA8u);  // 00696A60 mov edi, [0x008CAAA8]
    goto loc_00696A76;  // 00696A66 jmp 0x00696A76
loc_00696A68:
    c.edi = R32(0x8CAAC0u);  // 00696A68 mov edi, [0x008CAAC0]
    goto loc_00696A76;  // 00696A6E jmp 0x00696A76
loc_00696A70:
    c.edi = R32(0x8CAAB4u);  // 00696A70 mov edi, [0x008CAAB4]
loc_00696A76:
    c.ebx = 0x199A4u;  // 00696A76 mov ebx, 0x199A4
    c.ebp = 0x54E3B2B6u;  // 00696A7B mov ebp, 0x54E3B2B6
loc_00696A80:
    c.ecx = R32(0x8CAACCu);  // 00696A80 mov ecx, [0x008CAACC]
    Push(c, 0x1u);  // 00696A86 push 0x01
    Push(c, 0x3F800000u);  // 00696A88 push 0x3F800000
    Push(c, 0x3E99999Au);  // 00696A8D push 0x3E99999A
    Push(c, 0x3F800000u);  // 00696A92 push 0x3F800000
    Push(c, c.ecx);  // 00696A97 push ecx
    Push(c, c.edi);  // 00696A98 push edi
    Push(c, 0x54E3B2B6u);  // 00696A99 push 0x54E3B2B6
    Push(c, c.esi);  // 00696A9E push esi
    CallAt(c, R32(0x9225E4u), 0x00696AA5);  // 00696A9F call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 00696AA5 add esp, 0x1C
    c.eax = c.esp;  // 00696AA8 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00696AAA mov [esp+0x28], esp
    Push(c, c.ecx);  // 00696AAE push ecx
    W32(c.eax, 0x0u);  // 00696AAF mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 00696AB5 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00696AB7 mov [esp+0x2C], esp
    Push(c, c.ebx);  // 00696ABB push ebx
    Push(c, c.ebp);  // 00696ABC push ebp
    Push(c, c.ecx);  // 00696ABD push ecx
    W32(c.eax, 0x0u);  // 00696ABE mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 00696AC4 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00696AC6 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 00696ACA mov [eax], esi
    CallAt(c, 0x0011E650, 0x00696AD1);  // 00696ACC call 0x0011E650
    c.esp = c.esp + 0x14u;  // 00696AD1 add esp, 0x14
    goto loc_00696A80;  // 00696AD4 jmp 0x00696A80
}

// BroLvl_omaha_beach_WaitTillLoop_697FA0 (00697FA0): a piece of FUN_00697f00 (+0xA0); the texts SQD_SMI_SIT_13_Reloading; calls Scr_WaitTill, Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x922188, 0x922B94, 0x92255C, 0x9228D4, 0x922B20, 0x922444, 0x92220C; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_WaitTillLoop_697FA0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00697FA0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00697FA6 push 0xFFFFFFFF
    Push(c, 0x35BCA0u);  // 00697FA8 push 0x35BCA0
    Push(c, c.eax);  // 00697FAD push eax
    c.eax = R32(0x921F94u);  // 00697FAE mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 00697FB3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00697FBA sub esp, 0x20
    ua = c.eax;
    Push(c, c.esi);  // 00697FBF push esi
    if (ua != 0) {  // 00697FC0 jz 0x00697FC7
        c.eax = c.eax + 0x4u;  // 00697FC2 add eax, 0x04
        goto loc_00697FC9;  // 00697FC5 jmp 0x00697FC9
    }
    c.eax = 0u;  // 00697FC7 xor eax, eax
loc_00697FC9:
    c.eax = R32(c.eax);  // 00697FC9 mov eax, [eax]
    Push(c, 0x194DF63Du);  // 00697FCB push 0x194DF63D
    Push(c, c.eax);  // 00697FD0 push eax
    CallAt(c, R32(0x922188u), 0x00697FD7);  // 00697FD1 call [0x00922188]
    c.eax = R32(0x921F94u);  // 00697FD7 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x9B0u);  // 00697FDC mov eax, [eax+0x9B0]
    Push(c, 0x6730AE8u);  // 00697FE2 push 0x6730AE8
    Push(c, c.eax);  // 00697FE7 push eax
    CallAt(c, R32(0x922188u), 0x00697FEE);  // 00697FE8 call [0x00922188]
    c.ecx = R32(0x921F94u);  // 00697FEE mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x9B0u);  // 00697FF4 mov edx, [ecx+0x9B0]
    Push(c, 0x989680u);  // 00697FFA push 0x989680
    Push(c, c.edx);  // 00697FFF push edx
    CallAt(c, R32(0x922B94u), 0x00698006);  // 00698000 call [0x00922B94]
    c.eax = R32(0x921F94u);  // 00698006 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x9B0u);  // 0069800B mov eax, [eax+0x9B0]
    Push(c, 0x0u);  // 00698011 push 0x00
    Push(c, c.eax);  // 00698013 push eax
    CallAt(c, R32(0x92255Cu), 0x0069801A);  // 00698014 call [0x0092255C]
    c.esp = c.esp + 0x20u;  // 0069801A add esp, 0x20
    c.esi = 0xAC1C7BACu;  // 0069801D mov esi, 0xAC1C7BAC
loc_00698022:
    Push(c, c.esi);  // 00698022 push esi
    Push(c, c.ecx);  // 00698023 push ecx
    c.ecx = R32(0x921F94u);  // 00698024 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x9B0u);  // 0069802A mov edx, [ecx+0x9B0]
    c.eax = c.esp;  // 00698030 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00698032 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 00698036 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0069803D);  // 00698038 call 0x0011E570
    c.eax = R32(0x921F94u);  // 0069803D mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x9B0u);  // 00698042 mov eax, [eax+0x9B0]
    Push(c, c.eax);  // 00698048 push eax
    CallAt(c, R32(0x9228D4u), 0x0069804F);  // 00698049 call [0x009228D4]
    c.ecx = R32(0x921F94u);  // 0069804F mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x9B0u);  // 00698055 mov edx, [ecx+0x9B0]
    Push(c, c.edx);  // 0069805B push edx
    c.eax = c.esp + 0x28u;  // 0069805C lea eax, [esp+0x28]
    Push(c, c.eax);  // 00698060 push eax
    CallAt(c, R32(0x922B20u), 0x00698067);  // 00698061 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00698067 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 00698069 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 0069806D mov edx, [eax+0x04]
    Push(c, 0x450CA000u);  // 00698070 push 0x450CA000
    c.ecx = c.esp + 0x24u;  // 00698075 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00698079 push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 0069807A mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0069807E mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 00698081 push 0x40000000
    Push(c, 0x3E851EB8u);  // 00698086 push 0x3E851EB8
    W32(c.esp + 0x38u, c.eax);  // 0069808B mov [esp+0x38], eax
    CallAt(c, R32(0x922444u), 0x00698095);  // 0069808F call [0x00922444]
    Push(c, 0x40B9999Au);  // 00698095 push 0x40B9999A
    CallAt(c, 0x0011E4F0, 0x0069809F);  // 0069809A call 0x0011E4F0
    c.esp = c.esp + 0x28u;  // 0069809F add esp, 0x28
    Push(c, 0x8160C8u);  // 006980A2 push 0x8160C8
    c.ecx = c.esp + 0x8u;  // 006980A7 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006980B0);  // 006980AB call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006980B0 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x968u);  // 006980B6 mov eax, [edx+0x968]
    Push(c, 0x0u);  // 006980BC push 0x00
    Push(c, 0x0u);  // 006980BE push 0x00
    c.ecx = c.esp + 0xCu;  // 006980C0 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006980C4 push ecx
    Push(c, c.eax);  // 006980C5 push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 006980C6 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x92220Cu), 0x006980D4);  // 006980CE call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006980D4 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006980D7 lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 006980DB mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006980E8);  // 006980E3 call 0x0011D640
    goto loc_00698022;  // 006980E8 jmp 0x00698022
}

// BroLvl_omaha_beach_Building1Mg_WaitTill_6981F0 (006981F0): the texts targetname, building_1_squad_1, mg_building_1; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x922188, 0x922DF4, 0x9221CC, 0x922688, 0x9221C4, 0x92272C; an SEH frame
void BroLvl_omaha_beach_Building1Mg_WaitTill_6981F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006981F0 push 0xFFFFFFFF
    Push(c, 0x35BCC2u);  // 006981F2 push 0x35BCC2
    c.eax = R32(c.fs_base);  // 006981F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006981FD push eax
    W32(c.fs_base, c.esp);  // 006981FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00698205 sub esp, 0x0C
    Push(c, c.esi);  // 00698208 push esi
    c.esi = R32(c.esp + 0x20u);  // 00698209 mov esi, [esp+0x20]
    Push(c, 0x6730AE8u);  // 0069820D push 0x6730AE8
    Push(c, c.esi);  // 00698212 push esi
    CallAt(c, R32(0x922188u), 0x00698219);  // 00698213 call [0x00922188]
    Push(c, 0x40800000u);  // 00698219 push 0x40800000
    Push(c, c.esi);  // 0069821E push esi
    CallAt(c, R32(0x922DF4u), 0x00698225);  // 0069821F call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 00698225 add esp, 0x10
    Push(c, 0x82DDA8u);  // 00698228 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0069822D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00698236);  // 00698231 call 0x0011EB50
    Push(c, 0x8160F4u);  // 00698236 push 0x8160F4
    c.ecx = c.esp + 0x8u;  // 0069823B lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0x0u);  // 0069823F mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x0069824C);  // 00698247 call 0x0011EB50
    Push(c, 0x0u);  // 0069824C push 0x00
    Push(c, 0x0u);  // 0069824E push 0x00
    c.eax = c.esp + 0x10u;  // 00698250 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00698254 push eax
    c.ecx = c.esp + 0x10u;  // 00698255 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00698259 push ecx
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0069825A mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221CCu), 0x00698265);  // 0069825F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00698265 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 0069826B mov [esp+0x20], eax
    if (ua == ub) {  // 0069826F jnz 0x00698279
        W32(c.esp + 0x20u, 0x0u);  // 00698271 mov dword ptr [esp+0x20], 0x00
    }
    c.edx = c.esp + 0x20u;  // 00698279 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0069827D push edx
    Push(c, c.esi);  // 0069827E push esi
    CallAt(c, R32(0x922688u), 0x00698285);  // 0069827F call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00698285 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00698288 lea ecx, [esp+0x04]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0069828C mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x00698296);  // 00698291 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 00698296 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0069829A mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006982A7);  // 006982A2 call 0x0011D640
    c.eax = 0x32304Cu;  // 006982A7 mov eax, 0x32304C
    Push(c, c.eax);  // 006982AC push eax
    Push(c, c.ecx);  // 006982AD push ecx
    c.eax = c.esp;  // 006982AE mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006982B0 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 006982B4 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006982BB);  // 006982B6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006982BB add esp, 0x08
    Push(c, 0x8160E4u);  // 006982BE push 0x8160E4
    c.ecx = c.esp + 0x10u;  // 006982C3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006982CC);  // 006982C7 call 0x0011EB50
    Push(c, 0x0u);  // 006982CC push 0x00
    Push(c, 0x0u);  // 006982CE push 0x00
    Push(c, 0x0u);  // 006982D0 push 0x00
    c.eax = c.esp + 0x18u;  // 006982D2 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006982D6 push 0xD786B4C
    Push(c, c.eax);  // 006982DB push eax
    W32(c.esp + 0x2Cu, 0x2u);  // 006982DC mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221C4u), 0x006982EA);  // 006982E4 call [0x009221C4]
    Push(c, c.eax);  // 006982EA push eax
    Push(c, c.esi);  // 006982EB push esi
    CallAt(c, R32(0x92272Cu), 0x006982F2);  // 006982EC call [0x0092272C]
    c.esp = c.esp + 0x1Cu;  // 006982F2 add esp, 0x1C
    c.ecx = c.esp + 0xCu;  // 006982F5 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006982F9 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00698306);  // 00698301 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00698306 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0069830A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00698311 pop esi
    c.esp = c.esp + 0x18u;  // 00698312 add esp, 0x18
    return Ret(c);  // 00698315 ret
}

// BroLvl_omaha_beach_Wait_699380 (00699380): the texts omaha_higgins_prop, vehicle_explode; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_WaitTillArgs; the script interface's 0x9225F0, 0x9221DC, 0x9225E4, 0x922540; an SEH frame
void BroLvl_omaha_beach_Wait_699380(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00699380 push 0xFFFFFFFF
    Push(c, 0x35BE04u);  // 00699382 push 0x35BE04
    c.eax = R32(c.fs_base);  // 00699387 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069938D push eax
    W32(c.fs_base, c.esp);  // 0069938E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00699395 push ecx
    Push(c, c.esi);  // 00699396 push esi
    Push(c, c.edi);  // 00699397 push edi
    Push(c, 0x815B18u);  // 00699398 push 0x815B18
    c.ecx = c.esp + 0xCu;  // 0069939D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006993A6);  // 006993A1 call 0x0011EB50
    c.esi = R32(c.esp + 0x1Cu);  // 006993A6 mov esi, [esp+0x1C]
    c.eax = c.esp + 0x8u;  // 006993AA lea eax, [esp+0x08]
    Push(c, c.eax);  // 006993AE push eax
    Push(c, c.esi);  // 006993AF push esi
    W32(c.esp + 0x1Cu, 0x0u);  // 006993B0 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x9225F0u), 0x006993BE);  // 006993B8 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006993BE add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 006993C1 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006993C5 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006993D2);  // 006993CD call 0x0011D640
    c.edi = R32(0x8CAB20u);  // 006993D2 mov edi, [0x008CAB20]
    Push(c, 0x7F4E40u);  // 006993D8 push 0x7F4E40
    c.ecx = c.esp + 0x20u;  // 006993DD lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006993E6);  // 006993E1 call 0x0011EB50
    Push(c, 0x0u);  // 006993E6 push 0x00
    Push(c, 0x0u);  // 006993E8 push 0x00
    Push(c, 0x0u);  // 006993EA push 0x00
    c.ecx = c.esp + 0x28u;  // 006993EC lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006993F0 push ecx
    Push(c, c.esi);  // 006993F1 push esi
    W32(c.esp + 0x28u, 0x1u);  // 006993F2 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221DCu), 0x00699400);  // 006993FA call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00699400 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00699403 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00699407 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00699414);  // 0069940F call 0x0011D640
    Push(c, 0x3E4CCCCDu);  // 00699414 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0069941E);  // 00699419 call 0x0011E4F0
    c.edx = R32(0x8CAB2Cu);  // 0069941E mov edx, [0x008CAB2C]
    Push(c, 0x1u);  // 00699424 push 0x01
    Push(c, 0x3F800000u);  // 00699426 push 0x3F800000
    Push(c, 0x3E99999Au);  // 0069942B push 0x3E99999A
    Push(c, 0x3F800000u);  // 00699430 push 0x3F800000
    Push(c, c.edx);  // 00699435 push edx
    Push(c, c.edi);  // 00699436 push edi
    Push(c, 0x54E3B2B6u);  // 00699437 push 0x54E3B2B6
    Push(c, c.esi);  // 0069943C push esi
    CallAt(c, R32(0x9225E4u), 0x00699443);  // 0069943D call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 00699443 add esp, 0x20
    c.eax = c.esp;  // 00699446 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00699448 mov [esp+0x0C], esp
    Push(c, c.ecx);  // 0069944C push ecx
    W32(c.eax, 0x0u);  // 0069944D mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 00699453 mov eax, esp
    W32(c.eax, 0x0u);  // 00699455 mov dword ptr [eax], 0x00
    W32(c.esp + 0x10u, c.esp);  // 0069945B mov [esp+0x10], esp
    c.eax = 0x199A4u;  // 0069945F mov eax, 0x199A4
    Push(c, c.eax);  // 00699464 push eax
    c.ecx = 0x54E3B2B6u;  // 00699465 mov ecx, 0x54E3B2B6
    Push(c, c.ecx);  // 0069946A push ecx
    Push(c, c.ecx);  // 0069946B push ecx
    c.eax = c.esp;  // 0069946C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0069946E mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00699472 mov [eax], esi
    CallAt(c, 0x0011E650, 0x00699479);  // 00699474 call 0x0011E650
    Push(c, c.esi);  // 00699479 push esi
    CallAt(c, R32(0x922540u), 0x00699480);  // 0069947A call [0x00922540]
    c.ecx = R32(c.esp + 0x24u);  // 00699480 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 00699484 add esp, 0x18
    c.edi = Pop(c);  // 00699487 pop edi
    W32(c.fs_base, c.ecx);  // 00699488 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0069948F pop esi
    c.esp = c.esp + 0x10u;  // 00699490 add esp, 0x10
    return Ret(c);  // 00699493 ret
}

// BroLvl_omaha_beach_RunOnLoop_6B3D60 (006B3D60): the texts death, omaha_lci; calls Scr_EndOnString, ScriptString_FromText, ScriptString_Release, Scr_WaitTillArgs; the script interface's 0x9225F0, 0x922928, 0x92216C, 0x9225E4; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_RunOnLoop_6B3D60(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006B3D60 push 0xFFFFFFFF
    Push(c, 0x35DD39u);  // 006B3D62 push 0x35DD39
    c.eax = R32(c.fs_base);  // 006B3D67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B3D6D push eax
    W32(c.fs_base, c.esp);  // 006B3D6E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006B3D75 push ecx
    Push(c, c.ebx);  // 006B3D76 push ebx
    Push(c, c.ebp);  // 006B3D77 push ebp
    Push(c, c.esi);  // 006B3D78 push esi
    Push(c, c.edi);  // 006B3D79 push edi
    c.esi = R32(c.esp + 0x24u);  // 006B3D7A mov esi, [esp+0x24]
    Push(c, 0x831F60u);  // 006B3D7E push 0x831F60
    Push(c, c.ecx);  // 006B3D83 push ecx
    c.eax = c.esp;  // 006B3D84 mov eax, esp
    W32(c.esp + 0x24u, 0x0u);  // 006B3D86 mov dword ptr [esp+0x24], 0x00
    W32(c.esp + 0x18u, c.esp);  // 006B3D8E mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 006B3D92 mov [eax], esi
    CallAt(c, 0x0011D930, 0x006B3D99);  // 006B3D94 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 006B3D99 add esp, 0x08
    Push(c, 0x815B0Cu);  // 006B3D9C push 0x815B0C
    c.ecx = c.esp + 0x28u;  // 006B3DA1 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006B3DAA);  // 006B3DA5 call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 006B3DAA lea eax, [esp+0x24]
    Push(c, c.eax);  // 006B3DAE push eax
    Push(c, c.esi);  // 006B3DAF push esi
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 006B3DB0 mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9225F0u), 0x006B3DBB);  // 006B3DB5 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006B3DBB add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 006B3DBE lea ecx, [esp+0x24]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 006B3DC2 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x006B3DCC);  // 006B3DC7 call 0x0011D640
    c.ebx = R32(0x8CAC4Cu);  // 006B3DCC mov ebx, [0x008CAC4C]
    Push(c, 0xCu);  // 006B3DD2 push 0x0C
    CallAt(c, R32(0x922928u), 0x006B3DDA);  // 006B3DD4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B3DDA add esp, 0x04
    if (c.eax != 0) {  // 006B3DDF jz 0x006B3DF3
        W32(c.eax, 0x7F5BA0u);  // 006B3DE1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6A8AF0u);  // 006B3DE7 mov dword ptr [eax+0x04], 0x6A8AF0
        W32(c.eax + 0x8u, c.esi);  // 006B3DEE mov [eax+0x08], esi
        goto loc_006B3DF5;  // 006B3DF1 jmp 0x006B3DF5
    }
    c.eax = 0u;  // 006B3DF3 xor eax, eax
loc_006B3DF5:
    Push(c, 0x0u);  // 006B3DF5 push 0x00
    Push(c, c.eax);  // 006B3DF7 push eax
    Push(c, c.esi);  // 006B3DF8 push esi
    Push(c, 0x0u);  // 006B3DF9 push 0x00
    Push(c, 0x0u);  // 006B3DFB push 0x00
    Push(c, 0x0u);  // 006B3DFD push 0x00
    CallAt(c, R32(0x92216Cu), 0x006B3E05);  // 006B3DFF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006B3E05 add esp, 0x18
    c.edi = 0x199A4u;  // 006B3E08 mov edi, 0x199A4
    c.ebp = 0xADC1542Du;  // 006B3E0D mov ebp, 0xADC1542D
loc_006B3E12:
    c.ecx = R32(0x8CAC40u);  // 006B3E12 mov ecx, [0x008CAC40]
    Push(c, 0x1u);  // 006B3E18 push 0x01
    Push(c, 0x3F800000u);  // 006B3E1A push 0x3F800000
    Push(c, 0x3F800000u);  // 006B3E1F push 0x3F800000
    Push(c, 0x3F800000u);  // 006B3E24 push 0x3F800000
    Push(c, c.ecx);  // 006B3E29 push ecx
    Push(c, c.ebx);  // 006B3E2A push ebx
    Push(c, 0xADC1542Du);  // 006B3E2B push 0xADC1542D
    Push(c, c.esi);  // 006B3E30 push esi
    CallAt(c, R32(0x9225E4u), 0x006B3E37);  // 006B3E31 call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 006B3E37 add esp, 0x1C
    c.eax = c.esp;  // 006B3E3A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006B3E3C mov [esp+0x28], esp
    Push(c, c.ecx);  // 006B3E40 push ecx
    W32(c.eax, 0x0u);  // 006B3E41 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 006B3E47 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B3E49 mov [esp+0x2C], esp
    Push(c, c.edi);  // 006B3E4D push edi
    Push(c, c.ebp);  // 006B3E4E push ebp
    Push(c, c.ecx);  // 006B3E4F push ecx
    W32(c.eax, 0x0u);  // 006B3E50 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 006B3E56 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006B3E58 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 006B3E5C mov [eax], esi
    CallAt(c, 0x0011E650, 0x006B3E63);  // 006B3E5E call 0x0011E650
    c.esp = c.esp + 0x14u;  // 006B3E63 add esp, 0x14
    goto loc_006B3E12;  // 006B3E66 jmp 0x006B3E12
}

// BroLvl_omaha_beach_WaitNotifyLoop_6B7F50 (006B7F50): the texts death; calls ScrWait_NotifyName, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_AddThreadImport; a loop
void BroLvl_omaha_beach_WaitNotifyLoop_6B7F50(X86Context& c) {
    Push(c, c.ebx);  // 006B7F50 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 006B7F51 mov ebx, [esp+0x0C]
    Push(c, c.esi);  // 006B7F55 push esi
    Push(c, c.edi);  // 006B7F56 push edi
    Push(c, 0x831F60u);  // 006B7F57 push 0x831F60
    Push(c, c.ecx);  // 006B7F5C push ecx
    c.eax = c.esp;  // 006B7F5D mov eax, esp
    W32(c.eax, c.ebx);  // 006B7F5F mov [eax], ebx
    CallAt(c, 0x0011E750, 0x006B7F66);  // 006B7F61 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006B7F66 add esp, 0x08
    c.esi = 0u;  // 006B7F69 xor esi, esi
    goto loc_006B7F70;  // 006B7F6B jmp 0x006B7F70
loc_006B7F70:
    Push(c, c.ebx);  // 006B7F70 push ebx
    CallAt(c, 0x0011DB20, 0x006B7F76);  // 006B7F71 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006B7F76 add esp, 0x04
    if (c.eax == 0) {  // 006B7F7B jnz 0x006B7F82
        c.eax = 0x922E94u;  // 006B7F7D mov eax, 0x922E94
    }
    Push(c, 0xADC025B7u);  // 006B7F82 push 0xADC025B7
    c.ecx = c.eax;  // 006B7F87 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006B7F8E);  // 006B7F89 call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 006B7F8E mov eax, [eax+0x08]
    c.ecx = 0u;  // 006B7F91 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006B7F95 setl cl
    c.eax = c.ecx;  // 006B7F98 mov eax, ecx
    if (c.eax != 0) {  // 006B7F9C jz 0x006B7FF9
        Push(c, c.ebx);  // 006B7F9E push ebx
        CallAt(c, 0x0011DB20, 0x006B7FA4);  // 006B7F9F call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006B7FA4 add esp, 0x04
        if (c.eax == 0) {  // 006B7FA9 jnz 0x006B7FB0
            c.eax = 0x922E94u;  // 006B7FAB mov eax, 0x922E94
        }
        Push(c, 0xADC025B7u);  // 006B7FB0 push 0xADC025B7
        c.ecx = c.eax;  // 006B7FB5 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x006B7FBC);  // 006B7FB7 call 0x0045CD50
        c.edi = c.eax;  // 006B7FBC mov edi, eax
        if (c.esi >= R32(c.edi + 0x8u)) {  // 006B7FC1 jb 0x006B7FD2
            c.eax = c.esi + 0x1u;  // 006B7FC3 lea eax, [esi+0x01]
            c.ecx = c.eax + 0x3u;  // 006B7FC6 lea ecx, [eax+0x03]
            Push(c, c.ecx);  // 006B7FC9 push ecx
            Push(c, c.eax);  // 006B7FCA push eax
            c.ecx = c.edi;  // 006B7FCB mov ecx, edi
            CallAt(c, 0x00015A90, 0x006B7FD2);  // 006B7FCD call 0x00015A90
        }
        c.edx = R32(c.edi);  // 006B7FD2 mov edx, [edi]
        Push(c, c.ecx);  // 006B7FD4 push ecx
        c.ecx = c.esp;  // 006B7FD5 mov ecx, esp
        Push(c, 0x699250u);  // 006B7FD7 push 0x699250
        Push(c, 0x0u);  // 006B7FDC push 0x00
        c.eax = c.edx + c.esi * 4;  // 006B7FDE lea eax, [edx+esi*4]
        c.eax = R32(c.eax);  // 006B7FE1 mov eax, [eax]
        Push(c, 0x0u);  // 006B7FE3 push 0x00
        Push(c, 0x0u);  // 006B7FE5 push 0x00
        Push(c, 0x0u);  // 006B7FE7 push 0x00
        W32(c.ecx, c.eax);  // 006B7FE9 mov [ecx], eax
        CallAt(c, 0x0011A910, 0x006B7FF0);  // 006B7FEB call 0x0011A910
        c.esp = c.esp + 0x18u;  // 006B7FF0 add esp, 0x18
        c.esi = c.esi + 1u;  // 006B7FF3 inc esi
        goto loc_006B7F70;  // 006B7FF4 jmp 0x006B7F70
    }
    c.edi = Pop(c);  // 006B7FF9 pop edi
    c.esi = Pop(c);  // 006B7FFA pop esi
    c.ebx = Pop(c);  // 006B7FFB pop ebx
    return Ret(c);  // 006B7FFC ret
}

// BroLvl_omaha_beach_GunCrewEjecterLoaderPasser_WaitLoop_6C1370 (006C1370): a piece of BroLvl_omaha_beach_GunCrewEjecterLoaderPasser (+0x8D0); calls Scr_AddThreadImport, ScrIface_Jump9E8, ScriptKeyTable_Find, Scr_Wait, ScrThread_StartFunctor168; the script interface's 0x9223C4; a loop
void BroLvl_omaha_beach_GunCrewEjecterLoaderPasser_WaitLoop_6C1370(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x921F94u);  // 006C1370 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0xA88u);  // 006C1375 mov eax, [eax+0xA88]
    ua = c.eax; ub = 0xFFFFFFFFu;
    Push(c, c.esi);  // 006C137E push esi
    if (ua == ub) {  // 006C137F jnz 0x006C139F
        Push(c, c.ecx);  // 006C1381 push ecx
        c.ecx = R32(c.esp + 0xCu);  // 006C1382 mov ecx, [esp+0x0C]
        c.eax = c.esp;  // 006C1386 mov eax, esp
        Push(c, 0x6C07A0u);  // 006C1388 push 0x6C07A0
        Push(c, 0x0u);  // 006C138D push 0x00
        Push(c, 0x0u);  // 006C138F push 0x00
        Push(c, 0x0u);  // 006C1391 push 0x00
        Push(c, 0x0u);  // 006C1393 push 0x00
        W32(c.eax, c.ecx);  // 006C1395 mov [eax], ecx
        CallAt(c, 0x0011A910, 0x006C139C);  // 006C1397 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 006C139C add esp, 0x18
    }
    c.edx = R32(0x921F94u);  // 006C139F mov edx, [0x00921F94]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x8B0u)));  // 006C13A5 mov al, byte ptr [edx+0x8B0]
    if ((c.eax & 0xFF) == 0) goto loc_006C141D;  // 006C13AD jz 0x006C141D
loc_006C13B0:
    CallAt(c, R32(0x9223C4u), 0x006C13B6);  // 006C13B0 call [0x009223C4]
    c.esi = c.eax;  // 006C13B6 mov esi, eax
    c.eax = R32(0x921F94u);  // 006C13B8 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x4u);  // 006C13BD mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 006C13C0 push ecx
    CallAt(c, 0x0011DB20, 0x006C13C6);  // 006C13C1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006C13C6 add esp, 0x04
    if (c.eax == 0) {  // 006C13CB jnz 0x006C13D2
        c.eax = 0x922E94u;  // 006C13CD mov eax, 0x922E94
    }
    Push(c, 0x662486E7u);  // 006C13D2 push 0x662486E7
    c.ecx = c.eax;  // 006C13D7 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x006C13DE);  // 006C13D9 call 0x0011DB70
    if (c.eax != 0) {  // 006C13E0 jz 0x006C13E6
        c.eax = R32(c.eax);  // 006C13E2 mov eax, [eax]
        goto loc_006C13EB;  // 006C13E4 jmp 0x006C13EB
    }
    c.eax = R32(0x922EC0u);  // 006C13E6 mov eax, [0x00922EC0]
loc_006C13EB:
    c.esi = c.esi + 0xFFFFFFCEu;  // 006C13EB add esi, 0xFFFFFFCE
    if (int32_t(c.eax) >= int32_t(c.esi)) {  // 006C13F0 jl 0x006C1411
        Push(c, 0x3DCCCCCDu);  // 006C13F2 push 0x3DCCCCCD
        CallAt(c, 0x0011E4F0, 0x006C13FC);  // 006C13F7 call 0x0011E4F0
        c.edx = R32(0x921F94u);  // 006C13FC mov edx, [0x00921F94]
        SetLow8(c.eax, uint32_t(R8(c.edx + 0x8B0u)));  // 006C1402 mov al, byte ptr [edx+0x8B0]
        c.esp = c.esp + 0x4u;  // 006C1408 add esp, 0x04
        if ((c.eax & 0xFF) != 0) goto loc_006C13B0;  // 006C140D jnz 0x006C13B0
        goto loc_006C141D;  // 006C140F jmp 0x006C141D
    }
    c.eax = R32(0x921F94u);  // 006C1411 mov eax, [0x00921F94]
    W8(c.eax + 0x8B0u, uint8_t(0x0u));  // 006C1416 mov byte ptr [eax+0x8B0], 0x00
loc_006C141D:
    Push(c, c.ecx);  // 006C141D push ecx
    c.ecx = R32(0x921F94u);  // 006C141E mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x4u);  // 006C1424 mov edx, [ecx+0x04]
    c.eax = c.esp;  // 006C1427 mov eax, esp
    Push(c, 0x699820u);  // 006C1429 push 0x699820
    Push(c, 0x0u);  // 006C142E push 0x00
    Push(c, 0x0u);  // 006C1430 push 0x00
    Push(c, 0x0u);  // 006C1432 push 0x00
    Push(c, 0x0u);  // 006C1434 push 0x00
    W32(c.eax, c.edx);  // 006C1436 mov [eax], edx
    CallAt(c, 0x0011B4D0, 0x006C143D);  // 006C1438 call 0x0011B4D0
    c.esp = c.esp + 0x18u;  // 006C143D add esp, 0x18
    c.esi = Pop(c);  // 006C1440 pop esi
    return Ret(c);  // 006C1441 ret
}

// BroLvl_omaheach_RunOn_6B31D0 (006B31D0): calls DynArray_Resize, ScriptString_Copy, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReach, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_prologue_RunOn_431090, 0x00431090, of PROLOGUE)
void BroLvl_omaheach_RunOn_6B31D0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006B31D0 push 0xFFFFFFFF
    Push(c, 0x35DC59u);  // 006B31D2 push 0x35DC59
    c.eax = R32(c.fs_base);  // 006B31D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B31DD push eax
    W32(c.fs_base, c.esp);  // 006B31DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006B31E5 sub esp, 0x0C
    Push(c, c.ebx);  // 006B31E8 push ebx
    Push(c, c.esi);  // 006B31E9 push esi
    c.ebx = 0u;  // 006B31EA xor ebx, ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 006B31EC mov [esp+0x1C], ebx
    W32(c.esp + 0x8u, c.ebx);  // 006B31F0 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 006B31F4 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006B31F8 mov [esp+0x10], ebx
    Push(c, 0x4u);  // 006B31FC push 0x04
    Push(c, 0x1u);  // 006B31FE push 0x01
    c.ecx = c.esp + 0x10u;  // 006B3200 lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 006B3204 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x00015A90, 0x006B320E);  // 006B3209 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 006B320E mov eax, [esp+0x28]
    c.esi = R32(c.esp + 0x8u);  // 006B3212 mov esi, [esp+0x08]
    c.edx = R32(c.esp + 0x34u);  // 006B3216 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 006B321A push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 006B321B mov ecx, [esp+0x3C]
    W32(c.esi, c.eax);  // 006B321F mov [esi], eax
    c.eax = c.esp;  // 006B3221 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B3223 mov [esp+0x2C], esp
    Push(c, c.edx);  // 006B3227 push edx
    Push(c, c.ecx);  // 006B3228 push ecx
    W32(c.eax, c.ecx);  // 006B3229 mov [eax], ecx
    c.eax = c.esp + 0x3Cu;  // 006B322B lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 006B322F mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006B3231 mov [esp+0x34], esp
    Push(c, c.eax);  // 006B3235 push eax
    CallAt(c, 0x0011D5E0, 0x006B323B);  // 006B3236 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 006B323B mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 006B323F push ecx
    c.esp = c.esp - 0xCu;  // 006B3240 sub esp, 0x0C
    c.ecx = c.esp;  // 006B3243 mov ecx, esp
    c.edx = c.esp + 0x24u;  // 006B3245 lea edx, [esp+0x24]
    W32(c.esp + 0x54u, c.esp);  // 006B3249 mov [esp+0x54], esp
    Push(c, c.edx);  // 006B324D push edx
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 006B324E mov byte ptr [esp+0x3C], 0x02
    W32(c.ecx, c.ebx);  // 006B3253 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 006B3255 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 006B3258 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x006B3260);  // 006B325B call 0x0045C270
    Push(c, c.ecx);  // 006B3260 push ecx
    c.ecx = R32(c.esp + 0x44u);  // 006B3261 mov ecx, [esp+0x44]
    c.eax = c.esp;  // 006B3265 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006B3267 mov [esp+0x48], esp
    W32(c.eax, c.ecx);  // 006B326B mov [eax], ecx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 006B326D mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0016CE40, 0x006B3277);  // 006B3272 call 0x0016CE40
    Push(c, c.esi);  // 006B3277 push esi
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B3278 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x002F5E10, 0x006B3281);  // 006B327C call 0x002F5E10
    c.esp = c.esp + 0x24u;  // 006B3281 add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 006B3284 lea ecx, [esp+0x30]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006B3288 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006B3295);  // 006B3290 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 006B3295 mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 006B3299 pop esi
    W32(c.fs_base, c.ecx);  // 006B329A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B32A1 pop ebx
    c.esp = c.esp + 0x18u;  // 006B32A2 add esp, 0x18
    return Ret(c);  // 006B32A5 ret
}

// BroLvl_omaheach_RunOn_6B4160 (006B4160): calls DynArray_Resize, ScriptString_Copy, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReach, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_prologue_RunOn_431090, 0x00431090, of PROLOGUE)
void BroLvl_omaheach_RunOn_6B4160(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006B4160 push 0xFFFFFFFF
    Push(c, 0x35DDA1u);  // 006B4162 push 0x35DDA1
    c.eax = R32(c.fs_base);  // 006B4167 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B416D push eax
    W32(c.fs_base, c.esp);  // 006B416E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006B4175 sub esp, 0x0C
    Push(c, c.ebx);  // 006B4178 push ebx
    Push(c, c.esi);  // 006B4179 push esi
    c.ebx = 0u;  // 006B417A xor ebx, ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 006B417C mov [esp+0x1C], ebx
    W32(c.esp + 0x8u, c.ebx);  // 006B4180 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 006B4184 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006B4188 mov [esp+0x10], ebx
    Push(c, 0x4u);  // 006B418C push 0x04
    Push(c, 0x1u);  // 006B418E push 0x01
    c.ecx = c.esp + 0x10u;  // 006B4190 lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 006B4194 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x00015A90, 0x006B419E);  // 006B4199 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 006B419E mov eax, [esp+0x28]
    c.esi = R32(c.esp + 0x8u);  // 006B41A2 mov esi, [esp+0x08]
    c.edx = R32(c.esp + 0x34u);  // 006B41A6 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 006B41AA push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 006B41AB mov ecx, [esp+0x3C]
    W32(c.esi, c.eax);  // 006B41AF mov [esi], eax
    c.eax = c.esp;  // 006B41B1 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B41B3 mov [esp+0x2C], esp
    Push(c, c.edx);  // 006B41B7 push edx
    Push(c, c.ecx);  // 006B41B8 push ecx
    W32(c.eax, c.ecx);  // 006B41B9 mov [eax], ecx
    c.eax = c.esp + 0x3Cu;  // 006B41BB lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 006B41BF mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006B41C1 mov [esp+0x34], esp
    Push(c, c.eax);  // 006B41C5 push eax
    CallAt(c, 0x0011D5E0, 0x006B41CB);  // 006B41C6 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 006B41CB mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 006B41CF push ecx
    c.esp = c.esp - 0xCu;  // 006B41D0 sub esp, 0x0C
    c.ecx = c.esp;  // 006B41D3 mov ecx, esp
    c.edx = c.esp + 0x24u;  // 006B41D5 lea edx, [esp+0x24]
    W32(c.esp + 0x54u, c.esp);  // 006B41D9 mov [esp+0x54], esp
    Push(c, c.edx);  // 006B41DD push edx
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 006B41DE mov byte ptr [esp+0x3C], 0x02
    W32(c.ecx, c.ebx);  // 006B41E3 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 006B41E5 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 006B41E8 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x006B41F0);  // 006B41EB call 0x0045C270
    Push(c, c.ecx);  // 006B41F0 push ecx
    c.ecx = R32(c.esp + 0x44u);  // 006B41F1 mov ecx, [esp+0x44]
    c.eax = c.esp;  // 006B41F5 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006B41F7 mov [esp+0x48], esp
    W32(c.eax, c.ecx);  // 006B41FB mov [eax], ecx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 006B41FD mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0016CE40, 0x006B4207);  // 006B4202 call 0x0016CE40
    Push(c, c.esi);  // 006B4207 push esi
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B4208 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x002F5E10, 0x006B4211);  // 006B420C call 0x002F5E10
    c.esp = c.esp + 0x24u;  // 006B4211 add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 006B4214 lea ecx, [esp+0x30]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006B4218 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006B4225);  // 006B4220 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 006B4225 mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 006B4229 pop esi
    W32(c.fs_base, c.ecx);  // 006B422A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B4231 pop ebx
    c.esp = c.esp + 0x18u;  // 006B4232 add esp, 0x18
    return Ret(c);  // 006B4235 ret
}

// BroLvl_omaheach_Wait_6A4850 (006A4850): calls Scr_Wait, DynArray_Resize, ScriptString_Copy, BroScr_AnimSingleAtNode, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_prologue_Wait_430C40, 0x00430C40, of PROLOGUE)
void BroLvl_omaheach_Wait_6A4850(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006A4850 push 0xFFFFFFFF
    Push(c, 0x35CB0Cu);  // 006A4852 push 0x35CB0C
    c.eax = R32(c.fs_base);  // 006A4857 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A485D push eax
    W32(c.fs_base, c.esp);  // 006A485E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006A4865 sub esp, 0x0C
    Push(c, c.ebx);  // 006A4868 push ebx
    c.ecx = R32(c.esp + 0x38u);  // 006A4869 mov ecx, [esp+0x38]
    c.ebx = 0u;  // 006A486D xor ebx, ebx
    W32(c.esp + 0x38u, c.ecx);  // 006A486F mov [esp+0x38], ecx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006A4873 movss xmm0, dword ptr [esp+0x38]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006A4880 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x18u, c.ebx);  // 006A4884 mov [esp+0x18], ebx
    if (EvenParity(ua & ub)) {  // 006A4888 jnp 0x006A4893
        Push(c, c.ecx);  // 006A488A push ecx
        CallAt(c, 0x0011E4F0, 0x006A4890);  // 006A488B call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006A4890 add esp, 0x04
    }
    W32(c.esp + 0x4u, c.ebx);  // 006A4893 mov [esp+0x04], ebx
    W32(c.esp + 0x8u, c.ebx);  // 006A4897 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 006A489B mov [esp+0x0C], ebx
    Push(c, 0x4u);  // 006A489F push 0x04
    Push(c, 0x1u);  // 006A48A1 push 0x01
    c.ecx = c.esp + 0xCu;  // 006A48A3 lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 006A48A7 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x00015A90, 0x006A48B1);  // 006A48AC call 0x00015A90
    c.edx = R32(c.esp + 0x3Cu);  // 006A48B1 mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x4u);  // 006A48B5 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x24u);  // 006A48B9 mov ecx, [esp+0x24]
    Push(c, c.edx);  // 006A48BD push edx
    c.edx = R32(c.esp + 0x34u);  // 006A48BE mov edx, [esp+0x34]
    Push(c, c.ecx);  // 006A48C2 push ecx
    W32(c.eax, c.ecx);  // 006A48C3 mov [eax], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 006A48C5 mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 006A48C9 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006A48CB mov [esp+0x40], esp
    Push(c, c.edx);  // 006A48CF push edx
    Push(c, c.ecx);  // 006A48D0 push ecx
    W32(c.eax, c.ecx);  // 006A48D1 mov [eax], ecx
    c.eax = c.esp + 0x3Cu;  // 006A48D3 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 006A48D7 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 006A48D9 mov [esp+0x48], esp
    Push(c, c.eax);  // 006A48DD push eax
    CallAt(c, 0x0011D5E0, 0x006A48E3);  // 006A48DE call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 006A48E3 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 006A48E7 push ecx
    c.edx = c.esp + 0x18u;  // 006A48E8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006A48EC push edx
    Push(c, c.ecx);  // 006A48ED push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 006A48EE mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 006A48F2 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 006A48F4 mov [esp+0x54], esp
    W32(c.eax, c.ecx);  // 006A48F8 mov [eax], ecx
    CallAt(c, 0x001784C0, 0x006A48FF);  // 006A48FA call 0x001784C0
    c.eax = R32(c.esp + 0x20u);  // 006A48FF mov eax, [esp+0x20]
    c.esp = c.esp + 0x1Cu;  // 006A4903 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 006A4908 mov byte ptr [esp+0x18], bl
    if (ua != ub) {  // 006A490C jz 0x006A4917
        Push(c, c.eax);  // 006A490E push eax
        CallAt(c, 0x002F5E10, 0x006A4914);  // 006A490F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A4914 add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 006A4917 lea ecx, [esp+0x2C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006A491B mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006A4928);  // 006A4923 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006A4928 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 006A492C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A4933 pop ebx
    c.esp = c.esp + 0x18u;  // 006A4934 add esp, 0x18
    return Ret(c);  // 006A4937 ret
}

// BroLvl_omaheach_Wait_6A8DF0 (006A8DF0): calls Scr_Wait, DynArray_Resize, ScriptString_Copy, BroScr_AnimSingleAtNode, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_prologue_Wait_430C40, 0x00430C40, of PROLOGUE)
void BroLvl_omaheach_Wait_6A8DF0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006A8DF0 push 0xFFFFFFFF
    Push(c, 0x35D0A6u);  // 006A8DF2 push 0x35D0A6
    c.eax = R32(c.fs_base);  // 006A8DF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A8DFD push eax
    W32(c.fs_base, c.esp);  // 006A8DFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006A8E05 sub esp, 0x0C
    Push(c, c.ebx);  // 006A8E08 push ebx
    c.ecx = R32(c.esp + 0x38u);  // 006A8E09 mov ecx, [esp+0x38]
    c.ebx = 0u;  // 006A8E0D xor ebx, ebx
    W32(c.esp + 0x38u, c.ecx);  // 006A8E0F mov [esp+0x38], ecx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006A8E13 movss xmm0, dword ptr [esp+0x38]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006A8E20 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x18u, c.ebx);  // 006A8E24 mov [esp+0x18], ebx
    if (EvenParity(ua & ub)) {  // 006A8E28 jnp 0x006A8E33
        Push(c, c.ecx);  // 006A8E2A push ecx
        CallAt(c, 0x0011E4F0, 0x006A8E30);  // 006A8E2B call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006A8E30 add esp, 0x04
    }
    W32(c.esp + 0x4u, c.ebx);  // 006A8E33 mov [esp+0x04], ebx
    W32(c.esp + 0x8u, c.ebx);  // 006A8E37 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 006A8E3B mov [esp+0x0C], ebx
    Push(c, 0x4u);  // 006A8E3F push 0x04
    Push(c, 0x1u);  // 006A8E41 push 0x01
    c.ecx = c.esp + 0xCu;  // 006A8E43 lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 006A8E47 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x00015A90, 0x006A8E51);  // 006A8E4C call 0x00015A90
    c.edx = R32(c.esp + 0x3Cu);  // 006A8E51 mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x4u);  // 006A8E55 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x24u);  // 006A8E59 mov ecx, [esp+0x24]
    Push(c, c.edx);  // 006A8E5D push edx
    c.edx = R32(c.esp + 0x34u);  // 006A8E5E mov edx, [esp+0x34]
    Push(c, c.ecx);  // 006A8E62 push ecx
    W32(c.eax, c.ecx);  // 006A8E63 mov [eax], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 006A8E65 mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 006A8E69 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006A8E6B mov [esp+0x40], esp
    Push(c, c.edx);  // 006A8E6F push edx
    Push(c, c.ecx);  // 006A8E70 push ecx
    W32(c.eax, c.ecx);  // 006A8E71 mov [eax], ecx
    c.eax = c.esp + 0x3Cu;  // 006A8E73 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 006A8E77 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 006A8E79 mov [esp+0x48], esp
    Push(c, c.eax);  // 006A8E7D push eax
    CallAt(c, 0x0011D5E0, 0x006A8E83);  // 006A8E7E call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 006A8E83 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 006A8E87 push ecx
    c.edx = c.esp + 0x18u;  // 006A8E88 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006A8E8C push edx
    Push(c, c.ecx);  // 006A8E8D push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 006A8E8E mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 006A8E92 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 006A8E94 mov [esp+0x54], esp
    W32(c.eax, c.ecx);  // 006A8E98 mov [eax], ecx
    CallAt(c, 0x001784C0, 0x006A8E9F);  // 006A8E9A call 0x001784C0
    c.eax = R32(c.esp + 0x20u);  // 006A8E9F mov eax, [esp+0x20]
    c.esp = c.esp + 0x1Cu;  // 006A8EA3 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 006A8EA8 mov byte ptr [esp+0x18], bl
    if (ua != ub) {  // 006A8EAC jz 0x006A8EB7
        Push(c, c.eax);  // 006A8EAE push eax
        CallAt(c, 0x002F5E10, 0x006A8EB4);  // 006A8EAF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A8EB4 add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 006A8EB7 lea ecx, [esp+0x2C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006A8EBB mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006A8EC8);  // 006A8EC3 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006A8EC8 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 006A8ECC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A8ED3 pop ebx
    c.esp = c.esp + 0x18u;  // 006A8ED4 add esp, 0x18
    return Ret(c);  // 006A8ED7 ret
}

// BroLvl_omaheach_Wait_6AFD90 (006AFD90): calls Scr_Wait, DynArray_Resize, ScriptString_Copy, BroScr_AnimSingleAtNode, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_prologue_Wait_430C40, 0x00430C40, of PROLOGUE)
void BroLvl_omaheach_Wait_6AFD90(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006AFD90 push 0xFFFFFFFF
    Push(c, 0x35D943u);  // 006AFD92 push 0x35D943
    c.eax = R32(c.fs_base);  // 006AFD97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006AFD9D push eax
    W32(c.fs_base, c.esp);  // 006AFD9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006AFDA5 sub esp, 0x0C
    Push(c, c.ebx);  // 006AFDA8 push ebx
    c.ecx = R32(c.esp + 0x38u);  // 006AFDA9 mov ecx, [esp+0x38]
    c.ebx = 0u;  // 006AFDAD xor ebx, ebx
    W32(c.esp + 0x38u, c.ecx);  // 006AFDAF mov [esp+0x38], ecx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006AFDB3 movss xmm0, dword ptr [esp+0x38]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006AFDC0 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x18u, c.ebx);  // 006AFDC4 mov [esp+0x18], ebx
    if (EvenParity(ua & ub)) {  // 006AFDC8 jnp 0x006AFDD3
        Push(c, c.ecx);  // 006AFDCA push ecx
        CallAt(c, 0x0011E4F0, 0x006AFDD0);  // 006AFDCB call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006AFDD0 add esp, 0x04
    }
    W32(c.esp + 0x4u, c.ebx);  // 006AFDD3 mov [esp+0x04], ebx
    W32(c.esp + 0x8u, c.ebx);  // 006AFDD7 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 006AFDDB mov [esp+0x0C], ebx
    Push(c, 0x4u);  // 006AFDDF push 0x04
    Push(c, 0x1u);  // 006AFDE1 push 0x01
    c.ecx = c.esp + 0xCu;  // 006AFDE3 lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 006AFDE7 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x00015A90, 0x006AFDF1);  // 006AFDEC call 0x00015A90
    c.edx = R32(c.esp + 0x3Cu);  // 006AFDF1 mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x4u);  // 006AFDF5 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x24u);  // 006AFDF9 mov ecx, [esp+0x24]
    Push(c, c.edx);  // 006AFDFD push edx
    c.edx = R32(c.esp + 0x34u);  // 006AFDFE mov edx, [esp+0x34]
    Push(c, c.ecx);  // 006AFE02 push ecx
    W32(c.eax, c.ecx);  // 006AFE03 mov [eax], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 006AFE05 mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 006AFE09 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006AFE0B mov [esp+0x40], esp
    Push(c, c.edx);  // 006AFE0F push edx
    Push(c, c.ecx);  // 006AFE10 push ecx
    W32(c.eax, c.ecx);  // 006AFE11 mov [eax], ecx
    c.eax = c.esp + 0x3Cu;  // 006AFE13 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 006AFE17 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 006AFE19 mov [esp+0x48], esp
    Push(c, c.eax);  // 006AFE1D push eax
    CallAt(c, 0x0011D5E0, 0x006AFE23);  // 006AFE1E call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 006AFE23 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 006AFE27 push ecx
    c.edx = c.esp + 0x18u;  // 006AFE28 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006AFE2C push edx
    Push(c, c.ecx);  // 006AFE2D push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 006AFE2E mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 006AFE32 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 006AFE34 mov [esp+0x54], esp
    W32(c.eax, c.ecx);  // 006AFE38 mov [eax], ecx
    CallAt(c, 0x001784C0, 0x006AFE3F);  // 006AFE3A call 0x001784C0
    c.eax = R32(c.esp + 0x20u);  // 006AFE3F mov eax, [esp+0x20]
    c.esp = c.esp + 0x1Cu;  // 006AFE43 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 006AFE48 mov byte ptr [esp+0x18], bl
    if (ua != ub) {  // 006AFE4C jz 0x006AFE57
        Push(c, c.eax);  // 006AFE4E push eax
        CallAt(c, 0x002F5E10, 0x006AFE54);  // 006AFE4F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006AFE54 add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 006AFE57 lea ecx, [esp+0x2C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006AFE5B mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006AFE68);  // 006AFE63 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006AFE68 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 006AFE6C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006AFE73 pop ebx
    c.esp = c.esp + 0x18u;  // 006AFE74 add esp, 0x18
    return Ret(c);  // 006AFE77 ret
}

// BroLvl_omaha_beach_Building1Mg_WaitTill_698320_OMAHEACH (00698320): the texts targetname, building_1_squad_1, mg_building_1; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x922188, 0x922DF4, 0x9221CC, 0x922688, 0x9221C4, 0x92272C; an SEH frame (the same code as BroLvl_omaha_beach_Building1Mg_WaitTill_6981F0, 0x006981F0, of OMAHEACH)
void BroLvl_omaha_beach_Building1Mg_WaitTill_698320_OMAHEACH(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00698320 push 0xFFFFFFFF
    Push(c, 0x35BCE4u);  // 00698322 push 0x35BCE4
    c.eax = R32(c.fs_base);  // 00698327 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069832D push eax
    W32(c.fs_base, c.esp);  // 0069832E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00698335 sub esp, 0x0C
    Push(c, c.esi);  // 00698338 push esi
    c.esi = R32(c.esp + 0x20u);  // 00698339 mov esi, [esp+0x20]
    Push(c, 0x6730AE8u);  // 0069833D push 0x6730AE8
    Push(c, c.esi);  // 00698342 push esi
    CallAt(c, R32(0x922188u), 0x00698349);  // 00698343 call [0x00922188]
    Push(c, 0x40800000u);  // 00698349 push 0x40800000
    Push(c, c.esi);  // 0069834E push esi
    CallAt(c, R32(0x922DF4u), 0x00698355);  // 0069834F call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 00698355 add esp, 0x10
    Push(c, 0x82DDA8u);  // 00698358 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0069835D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00698366);  // 00698361 call 0x0011EB50
    Push(c, 0x816118u);  // 00698366 push 0x816118
    c.ecx = c.esp + 0x8u;  // 0069836B lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0x0u);  // 0069836F mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x0069837C);  // 00698377 call 0x0011EB50
    Push(c, 0x0u);  // 0069837C push 0x00
    Push(c, 0x0u);  // 0069837E push 0x00
    c.eax = c.esp + 0x10u;  // 00698380 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00698384 push eax
    c.ecx = c.esp + 0x10u;  // 00698385 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00698389 push ecx
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0069838A mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221CCu), 0x00698395);  // 0069838F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00698395 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 0069839B mov [esp+0x20], eax
    if (ua == ub) {  // 0069839F jnz 0x006983A9
        W32(c.esp + 0x20u, 0x0u);  // 006983A1 mov dword ptr [esp+0x20], 0x00
    }
    c.edx = c.esp + 0x20u;  // 006983A9 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006983AD push edx
    Push(c, c.esi);  // 006983AE push esi
    CallAt(c, R32(0x922688u), 0x006983B5);  // 006983AF call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006983B5 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 006983B8 lea ecx, [esp+0x04]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 006983BC mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x006983C6);  // 006983C1 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 006983C6 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006983CA mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006983D7);  // 006983D2 call 0x0011D640
    c.eax = 0x32304Cu;  // 006983D7 mov eax, 0x32304C
    Push(c, c.eax);  // 006983DC push eax
    Push(c, c.ecx);  // 006983DD push ecx
    c.eax = c.esp;  // 006983DE mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006983E0 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 006983E4 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006983EB);  // 006983E6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006983EB add esp, 0x08
    Push(c, 0x816108u);  // 006983EE push 0x816108
    c.ecx = c.esp + 0x10u;  // 006983F3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006983FC);  // 006983F7 call 0x0011EB50
    Push(c, 0x0u);  // 006983FC push 0x00
    Push(c, 0x0u);  // 006983FE push 0x00
    Push(c, 0x0u);  // 00698400 push 0x00
    c.eax = c.esp + 0x18u;  // 00698402 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00698406 push 0xD786B4C
    Push(c, c.eax);  // 0069840B push eax
    W32(c.esp + 0x2Cu, 0x2u);  // 0069840C mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221C4u), 0x0069841A);  // 00698414 call [0x009221C4]
    Push(c, c.eax);  // 0069841A push eax
    Push(c, c.esi);  // 0069841B push esi
    CallAt(c, R32(0x92272Cu), 0x00698422);  // 0069841C call [0x0092272C]
    c.esp = c.esp + 0x1Cu;  // 00698422 add esp, 0x1C
    c.ecx = c.esp + 0xCu;  // 00698425 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00698429 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00698436);  // 00698431 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00698436 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0069843A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00698441 pop esi
    c.esp = c.esp + 0x18u;  // 00698442 add esp, 0x18
    return Ret(c);  // 00698445 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00692F50) { decomp::BroLvl_omaha_beach_WaitFramesLoop_692F50(ctx); }
DECOMP_FUNC(006963B0) { decomp::BroLvl_omaha_beach_Wait_6963B0(ctx); }
DECOMP_FUNC(006969D0) { decomp::BroLvl_omaha_beach_RunOnLoop_6969D0(ctx); }
DECOMP_FUNC(00697FA0) { decomp::BroLvl_omaha_beach_WaitTillLoop_697FA0(ctx); }
DECOMP_FUNC(006981F0) { decomp::BroLvl_omaha_beach_Building1Mg_WaitTill_6981F0(ctx); }
DECOMP_FUNC(00699380) { decomp::BroLvl_omaha_beach_Wait_699380(ctx); }
DECOMP_FUNC(006B3D60) { decomp::BroLvl_omaha_beach_RunOnLoop_6B3D60(ctx); }
DECOMP_FUNC(006B7F50) { decomp::BroLvl_omaha_beach_WaitNotifyLoop_6B7F50(ctx); }
DECOMP_FUNC(006C1370) { decomp::BroLvl_omaha_beach_GunCrewEjecterLoaderPasser_WaitLoop_6C1370(ctx); }
DECOMP_FUNC(006B31D0) { decomp::BroLvl_omaheach_RunOn_6B31D0(ctx); }
DECOMP_FUNC(006B4160) { decomp::BroLvl_omaheach_RunOn_6B4160(ctx); }
DECOMP_FUNC(006A4850) { decomp::BroLvl_omaheach_Wait_6A4850(ctx); }
DECOMP_FUNC(006A8DF0) { decomp::BroLvl_omaheach_Wait_6A8DF0(ctx); }
DECOMP_FUNC(006AFD90) { decomp::BroLvl_omaheach_Wait_6AFD90(ctx); }
DECOMP_FUNC(00698320) { decomp::BroLvl_omaha_beach_Building1Mg_WaitTill_698320_OMAHEACH(ctx); }
