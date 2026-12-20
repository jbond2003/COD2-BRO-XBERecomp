// script / KASSRINE mission section, agent 1 round 77: kassrine level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_kasserine_GetPanzerAndHanomag_WaitOnObjectLoop_535DC0 (00535DC0): the texts kasserine_panzer, kasserine_hanomag, 3700, 3800, 3900; calls ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject, Scr_Wait, BroScr_GetFriendlyChainNode, BroScr_MoveFriendlyChainTrigger; the script interface's 0x922494, 0x9224A4, 0x922618, 0x9224A8; a loop; an SEH frame
void BroLvl_kasserine_GetPanzerAndHanomag_WaitOnObjectLoop_535DC0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00535DC0 push 0xFFFFFFFF
    Push(c, 0x349B5Au);  // 00535DC2 push 0x349B5A
    c.eax = R32(c.fs_base);  // 00535DC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00535DCD push eax
    W32(c.fs_base, c.esp);  // 00535DCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00535DD5 sub esp, 0x0C
    Push(c, c.esi);  // 00535DD8 push esi
    Push(c, 0x8028E8u);  // 00535DD9 push 0x8028E8
    c.ecx = c.esp + 0x8u;  // 00535DDE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00535DE7);  // 00535DE2 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 00535DE7 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00535DEB push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 00535DEC mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x922494u), 0x00535DFA);  // 00535DF4 call [0x00922494]
    c.ecx = R32(0x921E04u);  // 00535DFA mov ecx, [0x00921E04]
    W32(c.ecx + 0x854u, c.eax);  // 00535E00 mov [ecx+0x854], eax
    c.esp = c.esp + 0x4u;  // 00535E06 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 00535E09 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00535E0D mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00535E1A);  // 00535E15 call 0x0011D640
    c.edx = R32(0x921E04u);  // 00535E1A mov edx, [0x00921E04]
    c.esi = R32(c.edx + 0x854u);  // 00535E20 mov esi, [edx+0x854]
    Push(c, 0x0u);  // 00535E26 push 0x00
    Push(c, c.esi);  // 00535E28 push esi
    CallAt(c, R32(0x9224A4u), 0x00535E2F);  // 00535E29 call [0x009224A4]
    Push(c, c.esi);  // 00535E2F push esi
    CallAt(c, 0x0011E780, 0x00535E35);  // 00535E30 call 0x0011E780
    c.esp = c.esp + 0xCu;  // 00535E35 add esp, 0x0C
    Push(c, 0x8028D4u);  // 00535E38 push 0x8028D4
    c.ecx = c.esp + 0xCu;  // 00535E3D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00535E46);  // 00535E41 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00535E46 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00535E4A push eax
    W32(c.esp + 0x1Cu, 0x1u);  // 00535E4B mov dword ptr [esp+0x1C], 0x01
    CallAt(c, R32(0x922494u), 0x00535E59);  // 00535E53 call [0x00922494]
    c.ecx = R32(0x921E04u);  // 00535E59 mov ecx, [0x00921E04]
    W32(c.ecx + 0x900u, c.eax);  // 00535E5F mov [ecx+0x900], eax
    c.esp = c.esp + 0x4u;  // 00535E65 add esp, 0x04
    c.ecx = c.esp + 0x8u;  // 00535E68 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00535E6C mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00535E79);  // 00535E74 call 0x0011D640
    c.edx = R32(0x921E04u);  // 00535E79 mov edx, [0x00921E04]
    c.esi = R32(c.edx + 0x900u);  // 00535E7F mov esi, [edx+0x900]
    Push(c, 0x0u);  // 00535E85 push 0x00
    Push(c, c.esi);  // 00535E87 push esi
    CallAt(c, R32(0x9224A4u), 0x00535E8E);  // 00535E88 call [0x009224A4]
    Push(c, c.esi);  // 00535E8E push esi
    CallAt(c, 0x0011E780, 0x00535E94);  // 00535E8F call 0x0011E780
    Push(c, 0x40200000u);  // 00535E94 push 0x40200000
    CallAt(c, 0x0011E4F0, 0x00535E9E);  // 00535E99 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00535E9E add esp, 0x0C
    c.ecx = c.esp;  // 00535EA1 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00535EA3 mov [esp+0x08], esp
    Push(c, 0x8027C8u);  // 00535EA7 push 0x8027C8
    CallAt(c, 0x0011EB50, 0x00535EB1);  // 00535EAC call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 00535EB1 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00535EB5 push eax
    CallAt(c, 0x001AA3B0, 0x00535EBB);  // 00535EB6 call 0x001AA3B0
    c.edx = R32(0x921E04u);  // 00535EBB mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x7F8u);  // 00535EC1 mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x14u;  // 00535EC7 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00535ECB push ecx
    Push(c, c.eax);  // 00535ECC push eax
    CallAt(c, R32(0x922618u), 0x00535ED3);  // 00535ECD call [0x00922618]
    c.esp = c.esp + 0xCu;  // 00535ED3 add esp, 0x0C
    c.ecx = c.esp;  // 00535ED6 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00535ED8 mov [esp+0x08], esp
    Push(c, 0x8028CCu);  // 00535EDC push 0x8028CC
    CallAt(c, 0x0011EB50, 0x00535EE6);  // 00535EE1 call 0x0011EB50
    CallAt(c, 0x001A7B70, 0x00535EEB);  // 00535EE6 call 0x001A7B70
    c.ecx = c.esp;  // 00535EEB mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00535EED mov [esp+0x08], esp
    Push(c, 0x8028C4u);  // 00535EF1 push 0x8028C4
    CallAt(c, 0x0011EB50, 0x00535EFB);  // 00535EF6 call 0x0011EB50
    CallAt(c, 0x001A7B70, 0x00535F00);  // 00535EFB call 0x001A7B70
    c.eax = R32(0x921E04u);  // 00535F00 mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x871u)));  // 00535F05 mov cl, byte ptr [eax+0x871]
    c.esp = c.esp + 0x4u;  // 00535F0B add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_00535F2E;  // 00535F10 jnz 0x00535F2E
loc_00535F12:
    Push(c, 0x3F800000u);  // 00535F12 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00535F1C);  // 00535F17 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 00535F1C mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x871u)));  // 00535F21 mov cl, byte ptr [eax+0x871]
    c.esp = c.esp + 0x4u;  // 00535F27 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00535F12;  // 00535F2C jz 0x00535F12
loc_00535F2E:
    c.ecx = R32(c.eax + 0x90Cu);  // 00535F2E mov ecx, [eax+0x90C]
    Push(c, c.ecx);  // 00535F34 push ecx
    CallAt(c, R32(0x9224A8u), 0x00535F3B);  // 00535F35 call [0x009224A8]
    c.ecx = R32(c.esp + 0x14u);  // 00535F3B mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 00535F3F add esp, 0x04
    W32(c.fs_base, c.ecx);  // 00535F42 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00535F49 pop esi
    c.esp = c.esp + 0x18u;  // 00535F4A add esp, 0x18
    return Ret(c);  // 00535F4D ret
}

// BroLvl_kasserine_Wait_539820 (00539820): a piece of FUN_005397b0 (+0x70); calls Scr_Wait, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, BroLvl_kassrine_ScrIface_Jump9E8_ScriptKeyTable_Find, Scr_WaitTill; the script interface's 0x922880
void BroLvl_kasserine_Wait_539820(X86Context& c) {
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x8u)));  // 00539820 cvtsi2ss xmm0, [esp+0x08]
    Push(c, c.esi);  // 00539826 push esi
    Push(c, c.edi);  // 00539827 push edi
    Push(c, c.ecx);  // 00539828 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00539829 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x00539833);  // 0053982E call 0x0011E4F0
    c.esi = R32(c.esp + 0x10u);  // 00539833 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00539837 push esi
    CallAt(c, 0x0011DB20, 0x0053983D);  // 00539838 call 0x0011DB20
    c.edi = c.eax;  // 0053983D mov edi, eax
    c.esp = c.esp + 0x8u;  // 0053983F add esp, 0x08
    if (c.edi == 0) {  // 00539844 jnz 0x0053984B
        c.edi = 0x922E94u;  // 00539846 mov edi, 0x922E94
    }
    Push(c, 0x3A6C2307u);  // 0053984B push 0x3A6C2307
    c.ecx = c.edi;  // 00539850 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00539857);  // 00539852 call 0x0011DB70
    if (c.eax == 0) {  // 00539859 jnz 0x00539875
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0053985B mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 00539860 mov byte ptr [esp+0x10], al
        c.ecx = R32(c.esp + 0x10u);  // 00539864 mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 00539868 push ecx
        Push(c, 0x3A6C2307u);  // 00539869 push 0x3A6C2307
        c.ecx = c.edi;  // 0053986E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00539875);  // 00539870 call 0x0011EA10
    }
    Push(c, c.esi);  // 00539875 push esi
    W8(c.eax, uint8_t(0x1u));  // 00539876 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x0053987E);  // 00539879 call 0x0011DB20
    c.edi = c.eax;  // 0053987E mov edi, eax
    c.esp = c.esp + 0x4u;  // 00539880 add esp, 0x04
    if (c.edi == 0) {  // 00539885 jnz 0x0053988C
        c.edi = 0x922E94u;  // 00539887 mov edi, 0x922E94
    }
    Push(c, 0x5597AE36u);  // 0053988C push 0x5597AE36
    c.ecx = c.edi;  // 00539891 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00539898);  // 00539893 call 0x0011DB70
    if (c.eax == 0) {  // 0053989A jnz 0x005398B7
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0053989C mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.edx & 0xFF)));  // 005398A2 mov byte ptr [esp+0x10], dl
        c.eax = R32(c.esp + 0x10u);  // 005398A6 mov eax, [esp+0x10]
        Push(c, c.eax);  // 005398AA push eax
        Push(c, 0x5597AE36u);  // 005398AB push 0x5597AE36
        c.ecx = c.edi;  // 005398B0 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005398B7);  // 005398B2 call 0x0011EA10
    }
    Push(c, c.esi);  // 005398B7 push esi
    W8(c.eax, uint8_t(0x0u));  // 005398B8 mov byte ptr [eax], 0x00
    CallAt(c, R32(0x922880u), 0x005398C1);  // 005398BB call [0x00922880]
    c.eax = c.esp;  // 005398C1 mov eax, esp
    W32(c.eax, 0x19u);  // 005398C3 mov dword ptr [eax], 0x19
    Push(c, c.ecx);  // 005398C9 push ecx
    c.eax = c.esp;  // 005398CA mov eax, esp
    W32(c.eax, 0x5u);  // 005398CC mov dword ptr [eax], 0x05
    Push(c, c.ecx);  // 005398D2 push ecx
    c.eax = c.esp;  // 005398D3 mov eax, esp
    W32(c.eax, c.esi);  // 005398D5 mov [eax], esi
    CallAt(c, 0x005394F0, 0x005398DC);  // 005398D7 call 0x005394F0
    c.esp = c.esp + 0xCu;  // 005398DC add esp, 0x0C
    c.eax = 0x485DE552u;  // 005398DF mov eax, 0x485DE552
    Push(c, c.eax);  // 005398E4 push eax
    Push(c, c.ecx);  // 005398E5 push ecx
    c.eax = c.esp;  // 005398E6 mov eax, esp
    W32(c.eax, c.esi);  // 005398E8 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005398EF);  // 005398EA call 0x0011E570
    Push(c, c.esi);  // 005398EF push esi
    CallAt(c, 0x0011DB20, 0x005398F5);  // 005398F0 call 0x0011DB20
    c.esi = c.eax;  // 005398F5 mov esi, eax
    c.esp = c.esp + 0xCu;  // 005398F7 add esp, 0x0C
    if (c.esi == 0) {  // 005398FC jnz 0x00539903
        c.esi = 0x922E94u;  // 005398FE mov esi, 0x922E94
    }
    Push(c, 0x3A6C2307u);  // 00539903 push 0x3A6C2307
    c.ecx = c.esi;  // 00539908 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0053990F);  // 0053990A call 0x0011DB70
    if (c.eax == 0) {  // 00539911 jnz 0x0053992E
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00539913 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.ecx & 0xFF)));  // 00539919 mov byte ptr [esp+0x10], cl
        c.edx = R32(c.esp + 0x10u);  // 0053991D mov edx, [esp+0x10]
        Push(c, c.edx);  // 00539921 push edx
        Push(c, 0x3A6C2307u);  // 00539922 push 0x3A6C2307
        c.ecx = c.esi;  // 00539927 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0053992E);  // 00539929 call 0x0011EA10
    }
    c.edi = Pop(c);  // 0053992E pop edi
    W8(c.eax, uint8_t(0x0u));  // 0053992F mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00539932 pop esi
    return Ret(c);  // 00539933 ret
}

// BroLvl_kasserine_Event6PinchedGermans_WaitTill_539940 (00539940): the texts ev06_pinched_germans_reverser_trigger, targetname, ev06_pinched_german0, _cover; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, ScrString_AppendInt, ScriptString_ConcatText; the script interface's 0x9221C4, 0x9221CC, 0x922928, 0x92216C; an SEH frame
void BroLvl_kasserine_Event6PinchedGermans_WaitTill_539940(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00539940 push 0xFFFFFFFF
    Push(c, 0x349E0Au);  // 00539942 push 0x349E0A
    c.eax = R32(c.fs_base);  // 00539947 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053994D push eax
    W32(c.fs_base, c.esp);  // 0053994E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00539955 sub esp, 0x0C
    Push(c, c.esi);  // 00539958 push esi
    Push(c, 0x802C24u);  // 00539959 push 0x802C24
    c.ecx = c.esp + 0x8u;  // 0053995E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00539967);  // 00539962 call 0x0011EB50
    Push(c, 0x0u);  // 00539967 push 0x00
    Push(c, 0x0u);  // 00539969 push 0x00
    Push(c, 0x0u);  // 0053996B push 0x00
    c.eax = c.esp + 0x10u;  // 0053996D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00539971 push 0xD786B4C
    Push(c, c.eax);  // 00539976 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00539977 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00539985);  // 0053997F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00539985 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00539988 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0053998C mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0053998E mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0053999B);  // 00539996 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0053999B mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005399A0 push eax
    Push(c, c.ecx);  // 005399A1 push ecx
    c.eax = c.esp;  // 005399A2 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005399A4 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 005399A8 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005399AF);  // 005399AA call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005399AF add esp, 0x08
    Push(c, 0x82DDA8u);  // 005399B2 push 0x82DDA8
    c.ecx = c.esp + 0x8u;  // 005399B7 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005399C0);  // 005399BB call 0x0011EB50
    c.ecx = R32(c.esp + 0x24u);  // 005399C0 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 005399C4 push ecx
    c.edx = c.esp + 0x10u;  // 005399C5 lea edx, [esp+0x10]
    Push(c, 0x802C0Cu);  // 005399C9 push 0x802C0C
    Push(c, c.edx);  // 005399CE push edx
    W32(c.esp + 0x24u, 0x1u);  // 005399CF mov dword ptr [esp+0x24], 0x01
    CallAt(c, 0x0011A7D0, 0x005399DC);  // 005399D7 call 0x0011A7D0
    Push(c, 0x7FAA48u);  // 005399DC push 0x7FAA48
    Push(c, c.eax);  // 005399E1 push eax
    c.eax = c.esp + 0x1Cu;  // 005399E2 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005399E6 push eax
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 005399E7 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011EEC0, 0x005399F1);  // 005399EC call 0x0011EEC0
    Push(c, 0x0u);  // 005399F1 push 0x00
    Push(c, 0x0u);  // 005399F3 push 0x00
    c.ecx = c.esp + 0x24u;  // 005399F5 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005399F9 push ecx
    Push(c, c.eax);  // 005399FA push eax
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 005399FB mov byte ptr [esp+0x40], 0x03
    CallAt(c, R32(0x9221CCu), 0x00539A06);  // 00539A00 call [0x009221CC]
    c.esi = c.eax;  // 00539A06 mov esi, eax
    c.esp = c.esp + 0x28u;  // 00539A08 add esp, 0x28
    if (c.esi == 0xFFFFFFFFu) {  // 00539A0E jnz 0x00539A12
        c.esi = 0u;  // 00539A10 xor esi, esi
    }
    c.ecx = c.esp + 0x8u;  // 00539A12 lea ecx, [esp+0x08]
    W8(c.esp + 0x18u, uint8_t(0x2u));  // 00539A16 mov byte ptr [esp+0x18], 0x02
    CallAt(c, 0x0011D640, 0x00539A20);  // 00539A1B call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00539A20 lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 00539A24 mov byte ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D640, 0x00539A2E);  // 00539A29 call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 00539A2E lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00539A32 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00539A3F);  // 00539A3A call 0x0011D640
    Push(c, 0x14u);  // 00539A3F push 0x14
    CallAt(c, R32(0x922928u), 0x00539A47);  // 00539A41 call [0x00922928]
    c.ecx = R32(c.esp + 0x24u);  // 00539A47 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 00539A4B add esp, 0x04
    if (c.eax != 0) {  // 00539A50 jz 0x00539A6E
        W32(c.eax, 0x8023BCu);  // 00539A52 mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 00539A58 mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.ecx);  // 00539A5F mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.esi);  // 00539A62 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, 0x400u);  // 00539A65 mov dword ptr [eax+0x10], 0x400
        goto loc_00539A70;  // 00539A6C jmp 0x00539A70
    }
    c.eax = 0u;  // 00539A6E xor eax, eax
loc_00539A70:
    Push(c, 0x0u);  // 00539A70 push 0x00
    Push(c, c.eax);  // 00539A72 push eax
    Push(c, c.ecx);  // 00539A73 push ecx
    Push(c, 0x0u);  // 00539A74 push 0x00
    Push(c, 0x0u);  // 00539A76 push 0x00
    Push(c, 0x0u);  // 00539A78 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00539A80);  // 00539A7A call [0x0092216C]
    c.ecx = R32(c.esp + 0x28u);  // 00539A80 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 00539A84 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00539A87 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00539A8E pop esi
    c.esp = c.esp + 0x18u;  // 00539A8F add esp, 0x18
    return Ret(c);  // 00539A92 ret
}

// BroLvl_kasserine_RunOn_53B920 (0053B920): calls Scr_HashScriptString, ScriptString_Copy, BroScr_AnimLoopGuys, Scr_Free, ScriptString_Release; an SEH frame
void BroLvl_kasserine_RunOn_53B920(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0053B920 push 0xFFFFFFFF
    Push(c, 0x349FAAu);  // 0053B922 push 0x349FAA
    c.eax = R32(c.fs_base);  // 0053B927 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053B92D push eax
    W32(c.fs_base, c.esp);  // 0053B92E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0053B935 push ecx
    c.eax = R32(c.esp + 0x44u);  // 0053B936 mov eax, [esp+0x44]
    c.esp = c.esp - 0xCu;  // 0053B93A sub esp, 0x0C
    ua = c.eax;
    W32(c.esp + 0x18u, 0x1u);  // 0053B93F mov dword ptr [esp+0x18], 0x01
    if (ua != 0) {  // 0053B947 jz 0x0053B9C3
        c.ecx = R32(c.esp + 0x40u);  // 0053B949 mov ecx, [esp+0x40]
        c.edx = R32(c.esp + 0x44u);  // 0053B94D mov edx, [esp+0x44]
        c.eax = c.esp;  // 0053B951 mov eax, esp
        W32(c.eax, c.ecx);  // 0053B953 mov [eax], ecx
        c.ecx = R32(c.esp + 0x48u);  // 0053B955 mov ecx, [esp+0x48]
        W32(c.eax + 0x4u, c.edx);  // 0053B959 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x4Cu);  // 0053B95C mov edx, [esp+0x4C]
        Push(c, c.edx);  // 0053B960 push edx
        W32(c.eax + 0x8u, c.ecx);  // 0053B961 mov [eax+0x08], ecx
        Push(c, c.ecx);  // 0053B964 push ecx
        c.ecx = R32(0x922E84u);  // 0053B965 mov ecx, [0x00922E84]
        W32(c.esp + 0x54u, c.esp);  // 0053B96B mov [esp+0x54], esp
        c.eax = c.esp;  // 0053B96F mov eax, esp
        W32(c.eax, c.ecx);  // 0053B971 mov [eax], ecx
        c.eax = R32(c.esp + 0x3Cu);  // 0053B973 mov eax, [esp+0x3C]
        c.ecx = R32(c.esp + 0x40u);  // 0053B977 mov ecx, [esp+0x40]
        c.esp = c.esp - 0xCu;  // 0053B97B sub esp, 0x0C
        c.edx = c.esp;  // 0053B97E mov edx, esp
        W32(c.edx, c.eax);  // 0053B980 mov [edx], eax
        c.eax = R32(c.esp + 0x50u);  // 0053B982 mov eax, [esp+0x50]
        W32(c.edx + 0x4u, c.ecx);  // 0053B986 mov [edx+0x04], ecx
        c.ecx = c.esp + 0x64u;  // 0053B989 lea ecx, [esp+0x64]
        W32(c.edx + 0x8u, c.eax);  // 0053B98D mov [edx+0x08], eax
        Push(c, c.ecx);  // 0053B990 push ecx
        c.edx = c.esp + 0x64u;  // 0053B991 lea edx, [esp+0x64]
        Push(c, c.edx);  // 0053B995 push edx
        CallAt(c, 0x0011D8B0, 0x0053B99B);  // 0053B996 call 0x0011D8B0
        c.eax = R32(c.eax);  // 0053B99B mov eax, [eax]
        c.esp = c.esp + 0x8u;  // 0053B99D add esp, 0x08
        Push(c, c.eax);  // 0053B9A0 push eax
        Push(c, c.ecx);  // 0053B9A1 push ecx
        c.ecx = c.esp;  // 0053B9A2 mov ecx, esp
        W32(c.esp + 0x28u, c.esp);  // 0053B9A4 mov [esp+0x28], esp
        Push(c, 0x922E90u);  // 0053B9A8 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x0053B9B2);  // 0053B9AD call 0x0011D5E0
        c.ecx = R32(c.esp + 0x4Cu);  // 0053B9B2 mov ecx, [esp+0x4C]
        Push(c, c.ecx);  // 0053B9B6 push ecx
        c.edx = c.esp + 0x44u;  // 0053B9B7 lea edx, [esp+0x44]
        Push(c, c.edx);  // 0053B9BB push edx
        c.eax = c.esp + 0x44u;  // 0053B9BC lea eax, [esp+0x44]
        Push(c, c.eax);  // 0053B9C0 push eax
        goto loc_0053BA2D;  // 0053B9C1 jmp 0x0053BA2D
    }
    c.edx = R32(c.esp + 0x40u);  // 0053B9C3 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0053B9C7 mov eax, [esp+0x44]
    c.ecx = c.esp;  // 0053B9CB mov ecx, esp
    W32(c.ecx, c.edx);  // 0053B9CD mov [ecx], edx
    c.edx = R32(c.esp + 0x48u);  // 0053B9CF mov edx, [esp+0x48]
    W32(c.ecx + 0x4u, c.eax);  // 0053B9D3 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x4Cu);  // 0053B9D6 mov eax, [esp+0x4C]
    Push(c, c.eax);  // 0053B9DA push eax
    Push(c, c.ecx);  // 0053B9DB push ecx
    W32(c.ecx + 0x8u, c.edx);  // 0053B9DC mov [ecx+0x08], edx
    c.ecx = R32(0x922E84u);  // 0053B9DF mov ecx, [0x00922E84]
    c.eax = c.esp;  // 0053B9E5 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 0053B9E7 mov [esp+0x54], esp
    W32(c.eax, c.ecx);  // 0053B9EB mov [eax], ecx
    c.eax = R32(c.esp + 0x3Cu);  // 0053B9ED mov eax, [esp+0x3C]
    c.ecx = R32(c.esp + 0x40u);  // 0053B9F1 mov ecx, [esp+0x40]
    c.esp = c.esp - 0xCu;  // 0053B9F5 sub esp, 0x0C
    c.edx = c.esp;  // 0053B9F8 mov edx, esp
    W32(c.edx, c.eax);  // 0053B9FA mov [edx], eax
    c.eax = R32(c.esp + 0x50u);  // 0053B9FC mov eax, [esp+0x50]
    W32(c.edx + 0x4u, c.ecx);  // 0053BA00 mov [edx+0x04], ecx
    c.ecx = R32(0x922E88u);  // 0053BA03 mov ecx, [0x00922E88]
    Push(c, c.ecx);  // 0053BA09 push ecx
    Push(c, c.ecx);  // 0053BA0A push ecx
    c.ecx = c.esp;  // 0053BA0B mov ecx, esp
    W32(c.esp + 0x68u, c.esp);  // 0053BA0D mov [esp+0x68], esp
    Push(c, 0x922E90u);  // 0053BA11 push 0x922E90
    W32(c.edx + 0x8u, c.eax);  // 0053BA16 mov [edx+0x08], eax
    CallAt(c, 0x0011D5E0, 0x0053BA1E);  // 0053BA19 call 0x0011D5E0
    c.edx = R32(c.esp + 0x4Cu);  // 0053BA1E mov edx, [esp+0x4C]
    Push(c, c.edx);  // 0053BA22 push edx
    c.eax = c.esp + 0x44u;  // 0053BA23 lea eax, [esp+0x44]
    Push(c, c.eax);  // 0053BA27 push eax
    c.ecx = c.esp + 0x44u;  // 0053BA28 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0053BA2C push ecx
loc_0053BA2D:
    CallAt(c, 0x00176720, 0x0053BA32);  // 0053BA2D call 0x00176720
    c.eax = R32(c.esp + 0x4Cu);  // 0053BA32 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x34u;  // 0053BA36 add esp, 0x34
    ua = c.eax;
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 0053BA3B mov byte ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0053BA40 jz 0x0053BA4B
        Push(c, c.eax);  // 0053BA42 push eax
        CallAt(c, 0x002F5E10, 0x0053BA48);  // 0053BA43 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0053BA48 add esp, 0x04
    }
    c.ecx = c.esp + 0x44u;  // 0053BA4B lea ecx, [esp+0x44]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0053BA4F mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0053BA5C);  // 0053BA57 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0053BA5C mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0053BA60 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0053BA67 add esp, 0x10
    return Ret(c);  // 0053BA6A ret
}

// BroLvl_kasserine_Wait_54F9A0 (0054F9A0): the texts ev03_ridge_mg_flood_trigger, ev03_stop_ridge_mgers; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, Scr_StartThread_ent_str_f_f_KASSRINE; the script interface's 0x9221C4, 0x922928, 0x92216C, 0x9221A4; an SEH frame
void BroLvl_kasserine_Wait_54F9A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0054F9A0 push 0xFFFFFFFF
    Push(c, 0x34AFFCu);  // 0054F9A2 push 0x34AFFC
    c.eax = R32(c.fs_base);  // 0054F9A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0054F9AD push eax
    W32(c.fs_base, c.esp);  // 0054F9AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0054F9B5 sub esp, 0x10
    Push(c, c.esi);  // 0054F9B8 push esi
    Push(c, c.edi);  // 0054F9B9 push edi
    Push(c, 0x40800000u);  // 0054F9BA push 0x40800000
    CallAt(c, 0x0011E4F0, 0x0054F9C4);  // 0054F9BF call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0054F9C4 add esp, 0x04
    Push(c, 0x804220u);  // 0054F9C7 push 0x804220
    c.ecx = c.esp + 0x10u;  // 0054F9CC lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0054F9D5);  // 0054F9D0 call 0x0011EB50
    Push(c, 0x0u);  // 0054F9D5 push 0x00
    Push(c, 0x0u);  // 0054F9D7 push 0x00
    Push(c, 0x0u);  // 0054F9D9 push 0x00
    c.eax = c.esp + 0x18u;  // 0054F9DB lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0054F9DF push 0xD786B4C
    Push(c, c.eax);  // 0054F9E4 push eax
    W32(c.esp + 0x34u, 0x0u);  // 0054F9E5 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x0054F9F3);  // 0054F9ED call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0054F9F3 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0054F9F6 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0054F9FA mov esi, eax
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0054F9FC mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0054FA09);  // 0054FA04 call 0x0011D640
    Push(c, 0x14u);  // 0054FA09 push 0x14
    CallAt(c, R32(0x922928u), 0x0054FA11);  // 0054FA0B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054FA11 add esp, 0x04
    if (c.eax != 0) {  // 0054FA16 jz 0x0054FA35
        W32(c.eax, 0x8023C8u);  // 0054FA18 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x54F3B0u);  // 0054FA1E mov dword ptr [eax+0x04], 0x54F3B0
        W32(c.eax + 0x8u, c.esi);  // 0054FA25 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x2u);  // 0054FA28 mov dword ptr [eax+0x0C], 0x02
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 0054FA2F mov byte ptr [eax+0x10], 0x00
        goto loc_0054FA37;  // 0054FA33 jmp 0x0054FA37
    }
    c.eax = 0u;  // 0054FA35 xor eax, eax
loc_0054FA37:
    Push(c, 0x0u);  // 0054FA37 push 0x00
    Push(c, c.eax);  // 0054FA39 push eax
    Push(c, c.esi);  // 0054FA3A push esi
    Push(c, 0x0u);  // 0054FA3B push 0x00
    Push(c, 0x0u);  // 0054FA3D push 0x00
    Push(c, 0x0u);  // 0054FA3F push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054FA47);  // 0054FA41 call [0x0092216C]
    c.eax = R32(0x921E04u);  // 0054FA47 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 0054FA4C add esp, 0x18
    if (c.eax != 0) {  // 0054FA51 jz 0x0054FA58
        c.edi = c.eax + 0x4u;  // 0054FA53 lea edi, [eax+0x04]
        goto loc_0054FA5A;  // 0054FA56 jmp 0x0054FA5A
    }
    c.edi = 0u;  // 0054FA58 xor edi, edi
loc_0054FA5A:
    Push(c, 0x804208u);  // 0054FA5A push 0x804208
    c.ecx = c.esp + 0x14u;  // 0054FA5F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0054FA68);  // 0054FA63 call 0x0011EB50
    c.ecx = 0x1u;  // 0054FA68 mov ecx, 0x01
    W32(c.esp + 0x20u, c.ecx);  // 0054FA6D mov [esp+0x20], ecx
    W8(c.esp + 0xBu, uint8_t((c.ecx & 0xFF)));  // 0054FA71 mov byte ptr [esp+0x0B], cl
    c.ecx = c.esp + 0xBu;  // 0054FA75 lea ecx, [esp+0x0B]
    Push(c, c.ecx);  // 0054FA79 push ecx
    Push(c, c.eax);  // 0054FA7A push eax
    c.edx = c.esp + 0x14u;  // 0054FA7B lea edx, [esp+0x14]
    Push(c, c.edx);  // 0054FA7F push edx
    Push(c, c.ecx);  // 0054FA80 push ecx
    c.ecx = R32(c.edi);  // 0054FA81 mov ecx, [edi]
    c.eax = c.esp;  // 0054FA83 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0054FA85 mov [esp+0x24], esp
    Push(c, 0x53B4E0u);  // 0054FA89 push 0x53B4E0
    Push(c, 0x0u);  // 0054FA8E push 0x00
    Push(c, 0x0u);  // 0054FA90 push 0x00
    Push(c, 0x0u);  // 0054FA92 push 0x00
    Push(c, 0x0u);  // 0054FA94 push 0x00
    W32(c.esp + 0x30u, 0x190u);  // 0054FA96 mov dword ptr [esp+0x30], 0x190
    W32(c.eax, c.ecx);  // 0054FA9E mov [eax], ecx
    CallAt(c, 0x00565250, 0x0054FAA5);  // 0054FAA0 call 0x00565250
    c.esp = c.esp + 0x24u;  // 0054FAA5 add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 0054FAA8 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0054FAAC mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0054FAB9);  // 0054FAB4 call 0x0011D640
    Push(c, 0x3E4CCCCDu);  // 0054FAB9 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0054FAC3);  // 0054FABE call 0x0011E4F0
    Push(c, 0x639E6AD3u);  // 0054FAC3 push 0x639E6AD3
    Push(c, c.esi);  // 0054FAC8 push esi
    CallAt(c, R32(0x9221A4u), 0x0054FACF);  // 0054FAC9 call [0x009221A4]
    c.ecx = R32(c.esp + 0x24u);  // 0054FACF mov ecx, [esp+0x24]
    c.esp = c.esp + 0xCu;  // 0054FAD3 add esp, 0x0C
    c.edi = Pop(c);  // 0054FAD6 pop edi
    W32(c.fs_base, c.ecx);  // 0054FAD7 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0054FADE pop esi
    c.esp = c.esp + 0x1Cu;  // 0054FADF add esp, 0x1C
    return Ret(c);  // 0054FAE2 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00535DC0) { decomp::BroLvl_kasserine_GetPanzerAndHanomag_WaitOnObjectLoop_535DC0(ctx); }
DECOMP_FUNC(00539820) { decomp::BroLvl_kasserine_Wait_539820(ctx); }
DECOMP_FUNC(00539940) { decomp::BroLvl_kasserine_Event6PinchedGermans_WaitTill_539940(ctx); }
DECOMP_FUNC(0053B920) { decomp::BroLvl_kasserine_RunOn_53B920(ctx); }
DECOMP_FUNC(0054F9A0) { decomp::BroLvl_kasserine_Wait_54F9A0(ctx); }
