// agent 2, round 21: mission script helpers and looping script threads, drafted by tools/decomp/draft.py and reviewed
// against the game's listing, register for register (src/decomp/regs.h); checked with made-up cases
// (tools/decomp/tests/a2_r21.h) and autotest.py.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// BroScr_SetupGunner3Anims (0019F930): (ent): unless the entity's field from the interface's 0x922e00 is dead
// (0x922214): the anim [0x8cf63c] set (0x922748) and played (0x9225d8: 1, 0.2, 1, 1) and BroScr_Mg42ShootLoop_3
// (0x183c20) started; then the anim [0x8cf630] set and played the same way
void BroScr_SetupGunner3Anims(X86Context& c) {
    Push(c, c.ecx);  // 0019F930 push ecx
    Push(c, c.esi);  // 0019F931 push esi
    c.esi = R32(c.esp + 0xCu);  // 0019F932 mov esi, [esp+0x0C]
    c.eax = c.esp + 0x4u;  // 0019F936 lea eax, [esp+0x04]
    Push(c, c.esi);  // 0019F93A push esi
    Push(c, c.eax);  // 0019F93B push eax
    CallAt(c, R32(0x922E00u), 0x0019F942);  // 0019F93C call [0x00922E00]
    c.eax = R32(c.eax);  // 0019F942 mov eax, [eax]
    Push(c, c.eax);  // 0019F944 push eax
    CallAt(c, R32(0x922214u), 0x0019F94B);  // 0019F945 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0019F94B add esp, 0x0C
    if (c.eax != 0) {  // 0019F950 jz 0x0019F994
        c.ecx = R32(0x8CF63Cu);  // 0019F952 mov ecx, [0x008CF63C]
        Push(c, c.ecx);  // 0019F958 push ecx
        Push(c, c.esi);  // 0019F959 push esi
        CallAt(c, R32(0x922748u), 0x0019F960);  // 0019F95A call [0x00922748]
        c.edx = R32(0x8CF63Cu);  // 0019F960 mov edx, [0x008CF63C]
        Push(c, 0x1u);  // 0019F966 push 0x01
        Push(c, 0x3F800000u);  // 0019F968 push 0x3F800000
        Push(c, 0x3E4CCCCDu);  // 0019F96D push 0x3E4CCCCD
        Push(c, 0x3F800000u);  // 0019F972 push 0x3F800000
        Push(c, c.edx);  // 0019F977 push edx
        Push(c, c.esi);  // 0019F978 push esi
        CallAt(c, R32(0x9225D8u), 0x0019F97F);  // 0019F979 call [0x009225D8]
        c.ecx = R32(c.esp + 0x30u);  // 0019F97F mov ecx, [esp+0x30]
        c.esp = c.esp + 0x1Cu;  // 0019F983 add esp, 0x1C
        c.eax = c.esp;  // 0019F986 mov eax, esp
        W32(c.eax, c.ecx);  // 0019F988 mov [eax], ecx
        Push(c, c.ecx);  // 0019F98A push ecx
        c.eax = c.esp;  // 0019F98B mov eax, esp
        W32(c.eax, c.esi);  // 0019F98D mov [eax], esi
        CallAt(c, 0x00183C20, 0x0019F994);  // 0019F98F call 0x00183C20
    }
    c.edx = R32(0x8CF630u);  // 0019F994 mov edx, [0x008CF630]
    Push(c, c.edx);  // 0019F99A push edx
    Push(c, c.esi);  // 0019F99B push esi
    CallAt(c, R32(0x922748u), 0x0019F9A2);  // 0019F99C call [0x00922748]
    c.eax = R32(0x8CF630u);  // 0019F9A2 mov eax, [0x008CF630]
    Push(c, 0x1u);  // 0019F9A7 push 0x01
    Push(c, 0x3F800000u);  // 0019F9A9 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 0019F9AE push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 0019F9B3 push 0x3F800000
    Push(c, c.eax);  // 0019F9B8 push eax
    Push(c, c.esi);  // 0019F9B9 push esi
    CallAt(c, R32(0x9225D8u), 0x0019F9C0);  // 0019F9BA call [0x009225D8]
    c.esp = c.esp + 0x20u;  // 0019F9C0 add esp, 0x20
    c.esi = Pop(c);  // 0019F9C3 pop esi
    c.ecx = Pop(c);  // 0019F9C4 pop ecx
    return Ret(c);  // 0019F9C5 ret
}

// BroScr_SetFieldPair1A0D30 (001A0D30): (ent, a, b): the entity's key-table fields 0x81f1fdcb and 0x3fd9be84
// (ScrIface_Jump9E8 0x11db20, found 0x11db70 or added KeyTable_Set 0x11ea10, the table at 0x922e94 when none) set to
// a and b
void BroScr_SetFieldPair1A0D30(X86Context& c) {
    Push(c, c.esi);  // 001A0D30 push esi
    Push(c, c.edi);  // 001A0D31 push edi
    c.edi = R32(c.esp + 0xCu);  // 001A0D32 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 001A0D36 push edi
    CallAt(c, 0x0011DB20, 0x001A0D3C);  // 001A0D37 call 0x0011DB20
    c.esi = c.eax;  // 001A0D3C mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A0D3E add esp, 0x04
    if (c.esi == 0) {  // 001A0D43 jnz 0x001A0D4A
        c.esi = 0x922E94u;  // 001A0D45 mov esi, 0x922E94
    }
    Push(c, 0x81F1FDCBu);  // 001A0D4A push 0x81F1FDCB
    c.ecx = c.esi;  // 001A0D4F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A0D56);  // 001A0D51 call 0x0011DB70
    if (c.eax == 0) {  // 001A0D58 jnz 0x001A0D6C
        c.eax = R32(0x922EB4u);  // 001A0D5A mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001A0D5F push eax
        Push(c, 0x81F1FDCBu);  // 001A0D60 push 0x81F1FDCB
        c.ecx = c.esi;  // 001A0D65 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A0D6C);  // 001A0D67 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x10u);  // 001A0D6C mov ecx, [esp+0x10]
    Push(c, c.edi);  // 001A0D70 push edi
    W32(c.eax, c.ecx);  // 001A0D71 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x001A0D78);  // 001A0D73 call 0x0011DB20
    c.esi = c.eax;  // 001A0D78 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A0D7A add esp, 0x04
    if (c.esi == 0) {  // 001A0D7F jnz 0x001A0D86
        c.esi = 0x922E94u;  // 001A0D81 mov esi, 0x922E94
    }
    Push(c, 0x3FD9BE84u);  // 001A0D86 push 0x3FD9BE84
    c.ecx = c.esi;  // 001A0D8B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A0D92);  // 001A0D8D call 0x0011DB70
    if (c.eax == 0) {  // 001A0D94 jnz 0x001A0DB1
        c.eax = R32(0x922EB4u);  // 001A0D96 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001A0D9B push eax
        Push(c, 0x3FD9BE84u);  // 001A0D9C push 0x3FD9BE84
        c.ecx = c.esi;  // 001A0DA1 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A0DA8);  // 001A0DA3 call 0x0011EA10
        c.edx = R32(c.esp + 0x14u);  // 001A0DA8 mov edx, [esp+0x14]
        c.edi = Pop(c);  // 001A0DAC pop edi
        W32(c.eax, c.edx);  // 001A0DAD mov [eax], edx
        c.esi = Pop(c);  // 001A0DAF pop esi
        return Ret(c);  // 001A0DB0 ret
    }
    c.ecx = R32(c.esp + 0x14u);  // 001A0DB1 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 001A0DB5 pop edi
    W32(c.eax, c.ecx);  // 001A0DB6 mov [eax], ecx
    c.esi = Pop(c);  // 001A0DB8 pop esi
    return Ret(c);  // 001A0DB9 ret
}

// BroScr_SetupPatrolAnims (001C2670): (ent): the entity's fields 0x8cb5047a (0xc1165808, then 0x738b1a5) and
// 0xccee5c1 (0x385d90) set with the desired anim pose applied (0x1a2260) in between; then, when the entity's target
// (0x92274c) is alive (0x922214), threads 0x19f390 (on the target) and 0x1b9310 (on the entity) started (0x4b09e0)
void BroScr_SetupPatrolAnims(X86Context& c) {
    Push(c, c.ecx);  // 001C2670 push ecx
    Push(c, c.esi);  // 001C2671 push esi
    Push(c, c.edi);  // 001C2672 push edi
    c.edi = R32(c.esp + 0x10u);  // 001C2673 mov edi, [esp+0x10]
    Push(c, c.edi);  // 001C2677 push edi
    CallAt(c, 0x0011DB20, 0x001C267D);  // 001C2678 call 0x0011DB20
    c.esi = c.eax;  // 001C267D mov esi, eax
    c.esp = c.esp + 0x4u;  // 001C267F add esp, 0x04
    if (c.esi == 0) {  // 001C2684 jnz 0x001C268B
        c.esi = 0x922E94u;  // 001C2686 mov esi, 0x922E94
    }
    Push(c, 0x8CB5047Au);  // 001C268B push 0x8CB5047A
    c.ecx = c.esi;  // 001C2690 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001C2697);  // 001C2692 call 0x0011DB70
    if (c.eax == 0) {  // 001C2699 jnz 0x001C26AD
        c.eax = R32(0x922EB4u);  // 001C269B mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001C26A0 push eax
        Push(c, 0x8CB5047Au);  // 001C26A1 push 0x8CB5047A
        c.ecx = c.esi;  // 001C26A6 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001C26AD);  // 001C26A8 call 0x0011EA10
    }
    W32(c.eax, 0xC1165808u);  // 001C26AD mov dword ptr [eax], 0xC1165808
    Push(c, c.ecx);  // 001C26B3 push ecx
    c.eax = c.esp;  // 001C26B4 mov eax, esp
    W32(c.eax, c.edi);  // 001C26B6 mov [eax], edi
    CallAt(c, 0x001A2260, 0x001C26BD);  // 001C26B8 call 0x001A2260
    Push(c, c.edi);  // 001C26BD push edi
    CallAt(c, 0x0011DB20, 0x001C26C3);  // 001C26BE call 0x0011DB20
    c.esi = c.eax;  // 001C26C3 mov esi, eax
    c.esp = c.esp + 0x8u;  // 001C26C5 add esp, 0x08
    if (c.esi == 0) {  // 001C26CA jnz 0x001C26D1
        c.esi = 0x922E94u;  // 001C26CC mov esi, 0x922E94
    }
    Push(c, 0x8CB5047Au);  // 001C26D1 push 0x8CB5047A
    c.ecx = c.esi;  // 001C26D6 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001C26DD);  // 001C26D8 call 0x0011DB70
    if (c.eax == 0) {  // 001C26DF jnz 0x001C26F3
        c.eax = R32(0x922EB4u);  // 001C26E1 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001C26E6 push eax
        Push(c, 0x8CB5047Au);  // 001C26E7 push 0x8CB5047A
        c.ecx = c.esi;  // 001C26EC mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001C26F3);  // 001C26EE call 0x0011EA10
    }
    Push(c, c.edi);  // 001C26F3 push edi
    W32(c.eax, 0x738B1A5u);  // 001C26F4 mov dword ptr [eax], 0x738B1A5
    CallAt(c, 0x0011DB20, 0x001C26FF);  // 001C26FA call 0x0011DB20
    c.esi = c.eax;  // 001C26FF mov esi, eax
    c.esp = c.esp + 0x4u;  // 001C2701 add esp, 0x04
    if (c.esi == 0) {  // 001C2706 jnz 0x001C270D
        c.esi = 0x922E94u;  // 001C2708 mov esi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001C270D push 0xCCEE5C1
    c.ecx = c.esi;  // 001C2712 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001C2719);  // 001C2714 call 0x0011DB70
    if (c.eax == 0) {  // 001C271B jnz 0x001C272F
        c.eax = R32(0x922EB4u);  // 001C271D mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001C2722 push eax
        Push(c, 0xCCEE5C1u);  // 001C2723 push 0xCCEE5C1
        c.ecx = c.esi;  // 001C2728 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001C272F);  // 001C272A call 0x0011EA10
    }
    Push(c, c.edi);  // 001C272F push edi
    W32(c.eax, 0x385D90u);  // 001C2730 mov dword ptr [eax], 0x385D90
    CallAt(c, R32(0x92274Cu), 0x001C273C);  // 001C2736 call [0x0092274C]
    c.esi = c.eax;  // 001C273C mov esi, eax
    Push(c, c.esi);  // 001C273E push esi
    W32(c.esp + 0x10u, c.esi);  // 001C273F mov [esp+0x10], esi
    CallAt(c, R32(0x922214u), 0x001C2749);  // 001C2743 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 001C2749 add esp, 0x08
    if (c.eax != 0) {  // 001C274E jz 0x001C278E
        c.eax = c.esp + 0x10u;  // 001C2750 lea eax, [esp+0x10]
        Push(c, c.eax);  // 001C2754 push eax
        Push(c, c.ecx);  // 001C2755 push ecx
        c.eax = c.esp;  // 001C2756 mov eax, esp
        Push(c, 0x19F390u);  // 001C2758 push 0x19F390
        Push(c, 0x0u);  // 001C275D push 0x00
        Push(c, 0x0u);  // 001C275F push 0x00
        Push(c, 0x0u);  // 001C2761 push 0x00
        Push(c, 0x0u);  // 001C2763 push 0x00
        W32(c.eax, c.esi);  // 001C2765 mov [eax], esi
        CallAt(c, 0x004B09E0, 0x001C276C);  // 001C2767 call 0x004B09E0
        c.esp = c.esp + 0x1Cu;  // 001C276C add esp, 0x1C
        c.ecx = c.esp + 0x8u;  // 001C276F lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 001C2773 push ecx
        Push(c, c.ecx);  // 001C2774 push ecx
        c.eax = c.esp;  // 001C2775 mov eax, esp
        Push(c, 0x1B9310u);  // 001C2777 push 0x1B9310
        Push(c, 0x0u);  // 001C277C push 0x00
        Push(c, 0x0u);  // 001C277E push 0x00
        Push(c, 0x0u);  // 001C2780 push 0x00
        Push(c, 0x0u);  // 001C2782 push 0x00
        W32(c.eax, c.edi);  // 001C2784 mov [eax], edi
        CallAt(c, 0x004B09E0, 0x001C278B);  // 001C2786 call 0x004B09E0
        c.esp = c.esp + 0x1Cu;  // 001C278B add esp, 0x1C
    }
    c.edi = Pop(c);  // 001C278E pop edi
    c.esi = Pop(c);  // 001C278F pop esi
    c.ecx = Pop(c);  // 001C2790 pop ecx
    return Ret(c);  // 001C2791 ret
}

// BroScr_HoldFlag3B0Loop (0015B7E0): (arg): the player's (+4 of [0x922ee0]) name 0x824f20 noted (0x11d930), the
// record 0xa26502a4 of its table at +0x32c found or added (0x45e6d0, 0x4608a0) and its +0xc flag set; then while the
// player's +0x3b0 is 1: its +0x80c toggled through the interface (0x922a78: 1, then 0) around a wait for notify
// 0x83aa04 on arg (0x11e750) and a wait of 4 (0x11e4f0)
void BroScr_HoldFlag3B0Loop(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x922EE0u);  // 0015B7E0 mov eax, [0x00922EE0]
    c.esp = c.esp - 0x10u;  // 0015B7E5 sub esp, 0x10
    ua = c.eax;
    Push(c, c.ebx);  // 0015B7EA push ebx
    Push(c, c.esi);  // 0015B7EB push esi
    if (ua != 0) {  // 0015B7EC jz 0x0015B7F3
        c.ecx = c.eax + 0x4u;  // 0015B7EE lea ecx, [eax+0x04]
        goto loc_0015B7F5;  // 0015B7F1 jmp 0x0015B7F5
    }
    c.ecx = 0u;  // 0015B7F3 xor ecx, ecx
loc_0015B7F5:
    Push(c, 0x824F20u);  // 0015B7F5 push 0x824F20
    Push(c, c.ecx);  // 0015B7FA push ecx
    c.ecx = R32(c.ecx);  // 0015B7FB mov ecx, [ecx]
    c.eax = c.esp;  // 0015B7FD mov eax, esp
    W32(c.eax, c.ecx);  // 0015B7FF mov [eax], ecx
    CallAt(c, 0x0011D930, 0x0015B806);  // 0015B801 call 0x0011D930
    c.esi = R32(0x922EE0u);  // 0015B806 mov esi, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0015B80C add esp, 0x08
    c.edx = c.esp + 0x8u;  // 0015B80F lea edx, [esp+0x08]
    Push(c, c.edx);  // 0015B813 push edx
    c.eax = c.esp + 0x14u;  // 0015B814 lea eax, [esp+0x14]
    c.esi = c.esi + 0x32Cu;  // 0015B818 add esi, 0x32C
    Push(c, c.eax);  // 0015B81E push eax
    c.ecx = c.esi;  // 0015B81F mov ecx, esi
    W32(c.esp + 0x10u, 0xA26502A4u);  // 0015B821 mov dword ptr [esp+0x10], 0xA26502A4
    CallAt(c, 0x0045E6D0, 0x0015B82E);  // 0015B829 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0015B82E mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0015B831 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0015B837 jnz 0x0015B85E
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0015B839 mov cl, byte ptr [0x00922ED0]
        c.edx = c.esp + 0x10u;  // 0015B83F lea edx, [esp+0x10]
        Push(c, c.edx);  // 0015B843 push edx
        c.eax = c.esp + 0xCu;  // 0015B844 lea eax, [esp+0x0C]
        W8(c.esp + 0x18u, uint8_t((c.ecx & 0xFF)));  // 0015B848 mov byte ptr [esp+0x18], cl
        Push(c, c.eax);  // 0015B84C push eax
        c.ecx = c.esi;  // 0015B84D mov ecx, esi
        W32(c.esp + 0x18u, 0xA26502A4u);  // 0015B84F mov dword ptr [esp+0x18], 0xA26502A4
        CallAt(c, 0x004608A0, 0x0015B85C);  // 0015B857 call 0x004608A0
        c.eax = R32(c.eax);  // 0015B85C mov eax, [eax]
    }
    c.ebx = 0x1u;  // 0015B85E mov ebx, 0x01
    W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 0015B863 mov byte ptr [eax+0x0C], bl
    c.eax = R32(0x922EE0u);  // 0015B866 mov eax, [0x00922EE0]
    if (R32(c.eax + 0x3B0u) != c.ebx) goto loc_0015B8C8;  // 0015B871 jnz 0x0015B8C8
    c.esi = R32(c.esp + 0x1Cu);  // 0015B873 mov esi, [esp+0x1C]
loc_0015B877:
    c.ecx = R32(c.eax + 0x80Cu);  // 0015B877 mov ecx, [eax+0x80C]
    Push(c, c.ebx);  // 0015B87D push ebx
    Push(c, c.ecx);  // 0015B87E push ecx
    CallAt(c, R32(0x922A78u), 0x0015B885);  // 0015B87F call [0x00922A78]
    c.esp = c.esp + 0x8u;  // 0015B885 add esp, 0x08
    Push(c, 0x83AA04u);  // 0015B888 push 0x83AA04
    Push(c, c.ecx);  // 0015B88D push ecx
    c.eax = c.esp;  // 0015B88E mov eax, esp
    W32(c.eax, c.esi);  // 0015B890 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0015B897);  // 0015B892 call 0x0011E750
    c.edx = R32(0x922EE0u);  // 0015B897 mov edx, [0x00922EE0]
    c.eax = R32(c.edx + 0x80Cu);  // 0015B89D mov eax, [edx+0x80C]
    Push(c, 0x0u);  // 0015B8A3 push 0x00
    Push(c, c.eax);  // 0015B8A5 push eax
    CallAt(c, R32(0x922A78u), 0x0015B8AC);  // 0015B8A6 call [0x00922A78]
    Push(c, 0x40800000u);  // 0015B8AC push 0x40800000
    CallAt(c, 0x0011E4F0, 0x0015B8B6);  // 0015B8B1 call 0x0011E4F0
    c.eax = R32(0x922EE0u);  // 0015B8B6 mov eax, [0x00922EE0]
    c.ecx = R32(c.eax + 0x3B0u);  // 0015B8BB mov ecx, [eax+0x3B0]
    c.esp = c.esp + 0x14u;  // 0015B8C1 add esp, 0x14
    if (c.ecx == c.ebx) goto loc_0015B877;  // 0015B8C6 jz 0x0015B877
loc_0015B8C8:
    c.esi = Pop(c);  // 0015B8C8 pop esi
    c.ebx = Pop(c);  // 0015B8C9 pop ebx
    c.esp = c.esp + 0x10u;  // 0015B8CA add esp, 0x10
    return Ret(c);  // 0015B8CD ret
}

// BroScr_StoreEntState (001ACC10): (ent, state): the entity's 0x12993a44 struct (ScriptKeyTable_GetStruct28 0x1e4a20)
// filled from state: +0 the word, +4 and +0x10 three words each, +0x1c, its string at +0x20 copied (0x11d600, or set
// to 0x82d25c when null, 0x11dd20), +0x24 (or [0x8cd7dc] when 0xfefefefe)
void BroScr_StoreEntState(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 001ACC10 push ebx
    Push(c, c.esi);  // 001ACC11 push esi
    c.esi = R32(c.esp + 0xCu);  // 001ACC12 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 001ACC16 push edi
    Push(c, c.esi);  // 001ACC17 push esi
    CallAt(c, 0x0011DB20, 0x001ACC1D);  // 001ACC18 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001ACC1D add esp, 0x04
    if (c.eax == 0) {  // 001ACC22 jnz 0x001ACC29
        c.eax = 0x922E94u;  // 001ACC24 mov eax, 0x922E94
    }
    Push(c, 0x12993A44u);  // 001ACC29 push 0x12993A44
    c.ecx = c.eax;  // 001ACC2E mov ecx, eax
    CallAt(c, 0x001E4A20, 0x001ACC35);  // 001ACC30 call 0x001E4A20
    c.edi = R32(c.esp + 0x14u);  // 001ACC35 mov edi, [esp+0x14]
    c.ecx = R32(c.edi);  // 001ACC39 mov ecx, [edi]
    Push(c, c.esi);  // 001ACC3B push esi
    W32(c.eax, c.ecx);  // 001ACC3C mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x001ACC43);  // 001ACC3E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001ACC43 add esp, 0x04
    if (c.eax == 0) {  // 001ACC48 jnz 0x001ACC4F
        c.eax = 0x922E94u;  // 001ACC4A mov eax, 0x922E94
    }
    Push(c, 0x12993A44u);  // 001ACC4F push 0x12993A44
    c.ecx = c.eax;  // 001ACC54 mov ecx, eax
    c.ebx = c.edi + 0x4u;  // 001ACC56 lea ebx, [edi+0x04]
    CallAt(c, 0x001E4A20, 0x001ACC5E);  // 001ACC59 call 0x001E4A20
    c.edx = R32(c.ebx);  // 001ACC5E mov edx, [ebx]
    c.eax = c.eax + 0x4u;  // 001ACC60 add eax, 0x04
    W32(c.eax, c.edx);  // 001ACC63 mov [eax], edx
    c.ecx = R32(c.ebx + 0x4u);  // 001ACC65 mov ecx, [ebx+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 001ACC68 mov [eax+0x04], ecx
    c.edx = R32(c.ebx + 0x8u);  // 001ACC6B mov edx, [ebx+0x08]
    Push(c, c.esi);  // 001ACC6E push esi
    W32(c.eax + 0x8u, c.edx);  // 001ACC6F mov [eax+0x08], edx
    CallAt(c, 0x0011DB20, 0x001ACC77);  // 001ACC72 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001ACC77 add esp, 0x04
    if (c.eax == 0) {  // 001ACC7C jnz 0x001ACC83
        c.eax = 0x922E94u;  // 001ACC7E mov eax, 0x922E94
    }
    Push(c, 0x12993A44u);  // 001ACC83 push 0x12993A44
    c.ecx = c.eax;  // 001ACC88 mov ecx, eax
    c.ebx = c.edi + 0x10u;  // 001ACC8A lea ebx, [edi+0x10]
    CallAt(c, 0x001E4A20, 0x001ACC92);  // 001ACC8D call 0x001E4A20
    c.ecx = R32(c.ebx);  // 001ACC92 mov ecx, [ebx]
    c.eax = c.eax + 0x10u;  // 001ACC94 add eax, 0x10
    W32(c.eax, c.ecx);  // 001ACC97 mov [eax], ecx
    c.edx = R32(c.ebx + 0x4u);  // 001ACC99 mov edx, [ebx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 001ACC9C mov [eax+0x04], edx
    c.ecx = R32(c.ebx + 0x8u);  // 001ACC9F mov ecx, [ebx+0x08]
    Push(c, c.esi);  // 001ACCA2 push esi
    W32(c.eax + 0x8u, c.ecx);  // 001ACCA3 mov [eax+0x08], ecx
    CallAt(c, 0x0011DB20, 0x001ACCAB);  // 001ACCA6 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001ACCAB add esp, 0x04
    if (c.eax == 0) {  // 001ACCB0 jnz 0x001ACCB7
        c.eax = 0x922E94u;  // 001ACCB2 mov eax, 0x922E94
    }
    Push(c, 0x12993A44u);  // 001ACCB7 push 0x12993A44
    c.ecx = c.eax;  // 001ACCBC mov ecx, eax
    CallAt(c, 0x001E4A20, 0x001ACCC3);  // 001ACCBE call 0x001E4A20
    c.edx = R32(c.edi + 0x1Cu);  // 001ACCC3 mov edx, [edi+0x1C]
    W32(c.eax + 0x1Cu, c.edx);  // 001ACCC6 mov [eax+0x1C], edx
    c.ecx = R32(c.edi + 0x20u);  // 001ACCC9 mov ecx, [edi+0x20]
    ua = c.ecx;
    c.eax = c.edi + 0x20u;  // 001ACCCE lea eax, [edi+0x20]
    if (ua != 0) {  // 001ACCD1 jz 0x001ACCFE
        Push(c, c.eax);  // 001ACCD3 push eax
        Push(c, c.esi);  // 001ACCD4 push esi
        CallAt(c, 0x0011DB20, 0x001ACCDA);  // 001ACCD5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001ACCDA add esp, 0x04
        if (c.eax == 0) {  // 001ACCDF jnz 0x001ACCE6
            c.eax = 0x922E94u;  // 001ACCE1 mov eax, 0x922E94
        }
        Push(c, 0x12993A44u);  // 001ACCE6 push 0x12993A44
        c.ecx = c.eax;  // 001ACCEB mov ecx, eax
        CallAt(c, 0x001E4A20, 0x001ACCF2);  // 001ACCED call 0x001E4A20
        c.ecx = c.eax;  // 001ACCF2 mov ecx, eax
        c.ecx = c.ecx + 0x20u;  // 001ACCF4 add ecx, 0x20
        CallAt(c, 0x0011D600, 0x001ACCFC);  // 001ACCF7 call 0x0011D600
        goto loc_001ACD2B;  // 001ACCFC jmp 0x001ACD2B
    }
    Push(c, 0x82D25Cu);  // 001ACCFE push 0x82D25C
    Push(c, c.esi);  // 001ACD03 push esi
    CallAt(c, 0x0011DB20, 0x001ACD09);  // 001ACD04 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001ACD09 add esp, 0x04
    if (c.eax == 0) {  // 001ACD0E jnz 0x001ACD15
        c.eax = 0x922E94u;  // 001ACD10 mov eax, 0x922E94
    }
    Push(c, 0x12993A44u);  // 001ACD15 push 0x12993A44
    c.ecx = c.eax;  // 001ACD1A mov ecx, eax
    CallAt(c, 0x001E4A20, 0x001ACD21);  // 001ACD1C call 0x001E4A20
    c.ecx = c.eax;  // 001ACD21 mov ecx, eax
    c.ecx = c.ecx + 0x20u;  // 001ACD23 add ecx, 0x20
    CallAt(c, 0x0011DD20, 0x001ACD2B);  // 001ACD26 call 0x0011DD20
loc_001ACD2B:
    ua = R32(c.edi + 0x24u); ub = 0xFEFEFEFEu;
    Push(c, c.esi);  // 001ACD32 push esi
    if (ua != ub) {  // 001ACD33 jz 0x001ACD5C
        CallAt(c, 0x0011DB20, 0x001ACD3A);  // 001ACD35 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001ACD3A add esp, 0x04
        if (c.eax == 0) {  // 001ACD3F jnz 0x001ACD46
            c.eax = 0x922E94u;  // 001ACD41 mov eax, 0x922E94
        }
        Push(c, 0x12993A44u);  // 001ACD46 push 0x12993A44
        c.ecx = c.eax;  // 001ACD4B mov ecx, eax
        CallAt(c, 0x001E4A20, 0x001ACD52);  // 001ACD4D call 0x001E4A20
        c.ecx = R32(c.edi + 0x24u);  // 001ACD52 mov ecx, [edi+0x24]
        W32(c.eax + 0x24u, c.ecx);  // 001ACD55 mov [eax+0x24], ecx
        c.edi = Pop(c);  // 001ACD58 pop edi
        c.esi = Pop(c);  // 001ACD59 pop esi
        c.ebx = Pop(c);  // 001ACD5A pop ebx
        return Ret(c);  // 001ACD5B ret
    }
    c.edi = R32(0x8CD7DCu);  // 001ACD5C mov edi, [0x008CD7DC]
    CallAt(c, 0x0011DB20, 0x001ACD67);  // 001ACD62 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001ACD67 add esp, 0x04
    if (c.eax == 0) {  // 001ACD6C jnz 0x001ACD73
        c.eax = 0x922E94u;  // 001ACD6E mov eax, 0x922E94
    }
    Push(c, 0x12993A44u);  // 001ACD73 push 0x12993A44
    c.ecx = c.eax;  // 001ACD78 mov ecx, eax
    CallAt(c, 0x001E4A20, 0x001ACD7F);  // 001ACD7A call 0x001E4A20
    W32(c.eax + 0x24u, c.edi);  // 001ACD7F mov [eax+0x24], edi
    c.edi = Pop(c);  // 001ACD82 pop edi
    c.esi = Pop(c);  // 001ACD83 pop esi
    c.ebx = Pop(c);  // 001ACD84 pop ebx
    return Ret(c);  // 001ACD85 ret
}

// BroScr_InitAimAndIdle (001D91D0): (ent): field 0xccee5c1 set to 0x385d90 and 0xc1165808 (0x1a00c0, with the string
// 0x826b2c), aim blend times set (0x18c430 with [0x922ea4]), the idle anim played (0x1c5c60), aiming kept at
// [0x9230ec]/[0x92379c] (0x1c5f20), the vehicle speed updated (0x1b2990, zero vector); when that reports a stop:
// field 0x764918ae set with the string 0x826ae8 and 0x1d4a40 run with [0x922e84] and 0x922e90
void BroScr_InitAimAndIdle(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001D91D0 push 0xFFFFFFFF
    Push(c, 0x371B5Du);  // 001D91D2 push 0x371B5D
    c.eax = R32(c.fs_base);  // 001D91D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001D91DD push eax
    W32(c.fs_base, c.esp);  // 001D91DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 001D91E5 sub esp, 0x18
    Push(c, c.esi);  // 001D91E8 push esi
    c.esi = R32(c.esp + 0x2Cu);  // 001D91E9 mov esi, [esp+0x2C]
    Push(c, c.edi);  // 001D91ED push edi
    c.eax = 0x385D90u;  // 001D91EE mov eax, 0x385D90
    Push(c, c.eax);  // 001D91F3 push eax
    c.ecx = 0xC1165808u;  // 001D91F4 mov ecx, 0xC1165808
    Push(c, c.ecx);  // 001D91F9 push ecx
    Push(c, c.ecx);  // 001D91FA push ecx
    c.eax = c.esp;  // 001D91FB mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001D91FD mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 001D9201 mov [eax], esi
    CallAt(c, 0x001A00C0, 0x001D9208);  // 001D9203 call 0x001A00C0
    c.esp = c.esp + 0xCu;  // 001D9208 add esp, 0x0C
    Push(c, 0x826B2Cu);  // 001D920B push 0x826B2C
    c.ecx = c.esp + 0x34u;  // 001D9210 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x001D9219);  // 001D9214 call 0x0011EB50
    Push(c, c.esi);  // 001D9219 push esi
    W32(c.esp + 0x2Cu, 0x0u);  // 001D921A mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011DB20, 0x001D9227);  // 001D9222 call 0x0011DB20
    c.edi = c.eax;  // 001D9227 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D9229 add esp, 0x04
    if (c.edi == 0) {  // 001D922E jnz 0x001D9235
        c.edi = 0x922E94u;  // 001D9230 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001D9235 push 0xCCEE5C1
    c.ecx = c.edi;  // 001D923A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D9241);  // 001D923C call 0x0011DB70
    if (c.eax == 0) {  // 001D9243 jnz 0x001D9257
        c.eax = R32(0x922EB4u);  // 001D9245 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D924A push eax
        Push(c, 0xCCEE5C1u);  // 001D924B push 0xCCEE5C1
        c.ecx = c.edi;  // 001D9250 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D9257);  // 001D9252 call 0x0011EA10
    }
    c.ecx = c.esp + 0x30u;  // 001D9257 lea ecx, [esp+0x30]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 001D925B mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001D9268);  // 001D9263 call 0x0011D640
    c.eax = R32(0x922EA4u);  // 001D9268 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 001D926D push eax
    Push(c, c.eax);  // 001D926E push eax
    CallAt(c, 0x0018C430, 0x001D9274);  // 001D926F call 0x0018C430
    c.esp = c.esp + 0x4u;  // 001D9274 add esp, 0x04
    c.eax = c.esp;  // 001D9277 mov eax, esp
    W32(c.eax, c.esi);  // 001D9279 mov [eax], esi
    CallAt(c, 0x001C5C60, 0x001D9280);  // 001D927B call 0x001C5C60
    c.eax = R32(0x92379Cu);  // 001D9280 mov eax, [0x0092379C]
    c.ecx = R32(0x9230ECu);  // 001D9285 mov ecx, [0x009230EC]
    c.esp = c.esp + 0x4u;  // 001D928B add esp, 0x04
    Push(c, c.eax);  // 001D928E push eax
    Push(c, c.ecx);  // 001D928F push ecx
    Push(c, c.ecx);  // 001D9290 push ecx
    c.eax = c.esp;  // 001D9291 mov eax, esp
    W32(c.eax, c.esi);  // 001D9293 mov [eax], esi
    CallAt(c, 0x001C5F20, 0x001D929A);  // 001D9295 call 0x001C5F20
    c.edx = R32(0x922EBCu);  // 001D929A mov edx, [0x00922EBC]
    c.xmm[0] = X86Xmm{};  // 001D92A0 xorps xmm0, xmm0
    c.esp = c.esp + 0xCu;  // 001D92A3 add esp, 0x0C
    Push(c, c.edx);  // 001D92A6 push edx
    Push(c, c.ecx);  // 001D92A7 push ecx
    c.ecx = R32(0x922E84u);  // 001D92A8 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 001D92AE mov eax, esp
    W32(c.eax, c.ecx);  // 001D92B0 mov [eax], ecx
    c.esp = c.esp - 0xCu;  // 001D92B2 sub esp, 0x0C
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001D92B5 movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 001D92BB mov eax, [esp+0x28]
    c.edx = c.esp;  // 001D92BF mov edx, esp
    W32(c.edx, c.eax);  // 001D92C1 mov [edx], eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 001D92C3 movss [esp+0x2C], xmm0
    c.ecx = R32(c.esp + 0x2Cu);  // 001D92C9 mov ecx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 001D92CD movss [esp+0x30], xmm0
    c.eax = R32(c.esp + 0x30u);  // 001D92D3 mov eax, [esp+0x30]
    W32(c.edx + 0x4u, c.ecx);  // 001D92D7 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 001D92DA push ecx
    W32(c.edx + 0x8u, c.eax);  // 001D92DB mov [edx+0x08], eax
    c.eax = c.esp;  // 001D92DE mov eax, esp
    c.ecx = c.esp + 0x48u;  // 001D92E0 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 001D92E4 push ecx
    W32(c.eax, c.esi);  // 001D92E5 mov [eax], esi
    CallAt(c, 0x001B2990, 0x001D92EC);  // 001D92E7 call 0x001B2990
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4Cu)));  // 001D92EC mov al, byte ptr [esp+0x4C]
    c.esp = c.esp + 0x1Cu;  // 001D92F0 add esp, 0x1C
    if ((c.eax & 0xFF) != 0) {  // 001D92F5 jz 0x001D939B
        Push(c, 0x826AE8u);  // 001D92FB push 0x826AE8
        c.ecx = c.esp + 0x34u;  // 001D9300 lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x001D9309);  // 001D9304 call 0x0011EB50
        Push(c, c.esi);  // 001D9309 push esi
        W32(c.esp + 0x2Cu, 0x1u);  // 001D930A mov dword ptr [esp+0x2C], 0x01
        CallAt(c, 0x0011DB20, 0x001D9317);  // 001D9312 call 0x0011DB20
        c.edi = c.eax;  // 001D9317 mov edi, eax
        c.esp = c.esp + 0x4u;  // 001D9319 add esp, 0x04
        if (c.edi == 0) {  // 001D931E jnz 0x001D9325
            c.edi = 0x922E94u;  // 001D9320 mov edi, 0x922E94
        }
        Push(c, 0x764918AEu);  // 001D9325 push 0x764918AE
        c.ecx = c.edi;  // 001D932A mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001D9331);  // 001D932C call 0x0011DB70
        if (c.eax == 0) {  // 001D9333 jnz 0x001D9347
            c.eax = R32(0x922EB4u);  // 001D9335 mov eax, [0x00922EB4]
            Push(c, c.eax);  // 001D933A push eax
            Push(c, 0x764918AEu);  // 001D933B push 0x764918AE
            c.ecx = c.edi;  // 001D9340 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001D9347);  // 001D9342 call 0x0011EA10
        }
        c.ecx = c.esp + 0x30u;  // 001D9347 lea ecx, [esp+0x30]
        W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 001D934B mov dword ptr [esp+0x28], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x001D9358);  // 001D9353 call 0x0011D640
        c.edx = R32(0x922E84u);  // 001D9358 mov edx, [0x00922E84]
        Push(c, c.ecx);  // 001D935E push ecx
        W32(c.esp + 0x34u, c.esp);  // 001D935F mov [esp+0x34], esp
        c.eax = c.esp;  // 001D9363 mov eax, esp
        Push(c, c.ecx);  // 001D9365 push ecx
        c.ecx = c.esp;  // 001D9366 mov ecx, esp
        W32(c.esp + 0x38u, c.esp);  // 001D9368 mov [esp+0x38], esp
        Push(c, 0x922E90u);  // 001D936C push 0x922E90
        W32(c.eax, c.edx);  // 001D9371 mov [eax], edx
        CallAt(c, 0x0011D5E0, 0x001D9378);  // 001D9373 call 0x0011D5E0
        Push(c, c.ecx);  // 001D9378 push ecx
        W32(c.esp + 0x3Cu, c.esp);  // 001D9379 mov [esp+0x3C], esp
        c.eax = c.esp;  // 001D937D mov eax, esp
        Push(c, c.ecx);  // 001D937F push ecx
        W32(c.eax, 0x0u);  // 001D9380 mov dword ptr [eax], 0x00
        c.eax = c.esp;  // 001D9386 mov eax, esp
        W32(c.eax, c.esi);  // 001D9388 mov [eax], esi
        c.eax = c.esp + 0x40u;  // 001D938A lea eax, [esp+0x40]
        W32(c.esp + 0x40u, c.esp);  // 001D938E mov [esp+0x40], esp
        Push(c, c.eax);  // 001D9392 push eax
        CallAt(c, 0x001D4A40, 0x001D9398);  // 001D9393 call 0x001D4A40
        c.esp = c.esp + 0x14u;  // 001D9398 add esp, 0x14
    }
    c.ecx = R32(c.esp + 0x20u);  // 001D939B mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 001D939F pop edi
    W32(c.fs_base, c.ecx);  // 001D93A0 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 001D93A7 pop esi
    c.esp = c.esp + 0x24u;  // 001D93A8 add esp, 0x24
    return Ret(c);  // 001D93AB ret
}

// BroScr_CountNotifyLoop (00120F10): (ent, a): an int field (0x18ff40) of ent read; then forever: a wait for notify
// 0x83aa58 on a (0x11e750), the text 0x8235c8 + the int (0x11a7d0, 0x11d8b0) passed with the player ([0x922ee0]+4) to
// the interface's 0x9221a4
void BroScr_CountNotifyLoop(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00120F10 push 0xFFFFFFFF
    Push(c, 0x36B24Au);  // 00120F12 push 0x36B24A
    c.eax = R32(c.fs_base);  // 00120F17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00120F1D push eax
    W32(c.fs_base, c.esp);  // 00120F1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00120F25 sub esp, 0x0C
    Push(c, c.esi);  // 00120F28 push esi
    Push(c, c.edi);  // 00120F29 push edi
    Push(c, c.ecx);  // 00120F2A push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00120F2B mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 00120F2F mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00120F31 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00120F35 mov [eax], ecx
    CallAt(c, 0x0018FF40, 0x00120F3C);  // 00120F37 call 0x0018FF40
    c.edi = R32(c.eax);  // 00120F3C mov edi, [eax]
    c.esp = c.esp + 0x4u;  // 00120F3E add esp, 0x04
loc_00120F41:
    c.edx = R32(c.esp + 0x28u);  // 00120F41 mov edx, [esp+0x28]
    Push(c, 0x83AA58u);  // 00120F45 push 0x83AA58
    Push(c, c.ecx);  // 00120F4A push ecx
    c.eax = c.esp;  // 00120F4B mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00120F4D mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 00120F51 mov [eax], edx
    CallAt(c, 0x0011E750, 0x00120F58);  // 00120F53 call 0x0011E750
    c.eax = R32(0x922EE0u);  // 00120F58 mov eax, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 00120F5D add esp, 0x08
    if (c.eax != 0) {  // 00120F62 jz 0x00120F69
        c.esi = c.eax + 0x4u;  // 00120F64 lea esi, [eax+0x04]
        goto loc_00120F6B;  // 00120F67 jmp 0x00120F6B
    }
    c.esi = 0u;  // 00120F69 xor esi, esi
loc_00120F6B:
    Push(c, c.edi);  // 00120F6B push edi
    c.eax = c.esp + 0xCu;  // 00120F6C lea eax, [esp+0x0C]
    Push(c, 0x8235C8u);  // 00120F70 push 0x8235C8
    Push(c, c.eax);  // 00120F75 push eax
    CallAt(c, 0x0011A7D0, 0x00120F7B);  // 00120F76 call 0x0011A7D0
    Push(c, c.eax);  // 00120F7B push eax
    c.ecx = c.esp + 0x20u;  // 00120F7C lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00120F80 push ecx
    W32(c.esp + 0x30u, 0x0u);  // 00120F81 mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D8B0, 0x00120F8E);  // 00120F89 call 0x0011D8B0
    c.eax = R32(c.eax);  // 00120F8E mov eax, [eax]
    c.ecx = R32(c.esi);  // 00120F90 mov ecx, [esi]
    Push(c, c.eax);  // 00120F92 push eax
    Push(c, c.ecx);  // 00120F93 push ecx
    CallAt(c, R32(0x9221A4u), 0x00120F9A);  // 00120F94 call [0x009221A4]
    c.esp = c.esp + 0x1Cu;  // 00120F9A add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 00120F9D lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00120FA1 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00120FAE);  // 00120FA9 call 0x0011D640
    goto loc_00120F41;  // 00120FAE jmp 0x00120F41
}

// BroScr_ToggleTriggersLoop (00121110): (ent, a, b): forever: a wait till 0x823694 (0x11e570) on ent, then triggers a
// and b each given the strings 0x823670 and 0x823648 (0x922548); a wait till 0x823624, then a and b given 0x823608
// and 0x8235e8
void BroScr_ToggleTriggersLoop(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00121110 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00121116 push 0xFFFFFFFF
    Push(c, 0x36B286u);  // 00121118 push 0x36B286
    Push(c, c.eax);  // 0012111D push eax
    W32(c.fs_base, c.esp);  // 0012111E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00121125 sub esp, 0x18
    Push(c, c.ebx);  // 00121128 push ebx
    c.ebx = R32(c.esp + 0x30u);  // 00121129 mov ebx, [esp+0x30]
    Push(c, c.ebp);  // 0012112D push ebp
    Push(c, c.esi);  // 0012112E push esi
    c.esi = R32(c.esp + 0x40u);  // 0012112F mov esi, [esp+0x40]
    Push(c, c.edi);  // 00121133 push edi
    c.edi = R32(c.esp + 0x40u);  // 00121134 mov edi, [esp+0x40]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00121138 or ebp, 0xFFFFFFFF
    goto loc_00121140;  // 0012113B jmp 0x00121140
loc_00121140:
    c.eax = c.esp + 0x1Cu;  // 00121140 lea eax, [esp+0x1C]
    Push(c, 0x823694u);  // 00121144 push 0x823694
    Push(c, c.eax);  // 00121149 push eax
    CallAt(c, 0x0011D890, 0x0012114F);  // 0012114A call 0x0011D890
    c.ecx = R32(c.eax);  // 0012114F mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 00121151 add esp, 0x08
    Push(c, c.ecx);  // 00121154 push ecx
    Push(c, c.ecx);  // 00121155 push ecx
    c.eax = c.esp;  // 00121156 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00121158 mov [esp+0x28], esp
    W32(c.eax, c.ebx);  // 0012115C mov [eax], ebx
    CallAt(c, 0x0011E570, 0x00121163);  // 0012115E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00121163 add esp, 0x08
    Push(c, 0x823670u);  // 00121166 push 0x823670
    c.ecx = c.esp + 0x40u;  // 0012116B lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x00121174);  // 0012116F call 0x0011EB50
    Push(c, 0x0u);  // 00121174 push 0x00
    c.edx = c.esp + 0x40u;  // 00121176 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0012117A push edx
    Push(c, c.edi);  // 0012117B push edi
    W32(c.esp + 0x3Cu, 0x0u);  // 0012117C mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x922548u), 0x0012118A);  // 00121184 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0012118A add esp, 0x0C
    c.ecx = c.esp + 0x3Cu;  // 0012118D lea ecx, [esp+0x3C]
    W32(c.esp + 0x30u, c.ebp);  // 00121191 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x0012119A);  // 00121195 call 0x0011D640
    Push(c, 0x823648u);  // 0012119A push 0x823648
    c.ecx = c.esp + 0x14u;  // 0012119F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x001211A8);  // 001211A3 call 0x0011EB50
    Push(c, 0x0u);  // 001211A8 push 0x00
    c.eax = c.esp + 0x14u;  // 001211AA lea eax, [esp+0x14]
    Push(c, c.eax);  // 001211AE push eax
    Push(c, c.esi);  // 001211AF push esi
    W32(c.esp + 0x3Cu, 0x1u);  // 001211B0 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x922548u), 0x001211BE);  // 001211B8 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 001211BE add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 001211C1 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.ebp);  // 001211C5 mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x001211CE);  // 001211C9 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 001211CE lea ecx, [esp+0x24]
    Push(c, 0x823624u);  // 001211D2 push 0x823624
    Push(c, c.ecx);  // 001211D7 push ecx
    CallAt(c, 0x0011D890, 0x001211DD);  // 001211D8 call 0x0011D890
    c.edx = R32(c.eax);  // 001211DD mov edx, [eax]
    c.esp = c.esp + 0x8u;  // 001211DF add esp, 0x08
    Push(c, c.edx);  // 001211E2 push edx
    Push(c, c.ecx);  // 001211E3 push ecx
    c.eax = c.esp;  // 001211E4 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001211E6 mov [esp+0x28], esp
    W32(c.eax, c.ebx);  // 001211EA mov [eax], ebx
    CallAt(c, 0x0011E570, 0x001211F1);  // 001211EC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 001211F1 add esp, 0x08
    Push(c, 0x823608u);  // 001211F4 push 0x823608
    c.ecx = c.esp + 0x18u;  // 001211F9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00121202);  // 001211FD call 0x0011EB50
    Push(c, 0x0u);  // 00121202 push 0x00
    c.eax = c.esp + 0x18u;  // 00121204 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00121208 push eax
    Push(c, c.edi);  // 00121209 push edi
    W32(c.esp + 0x3Cu, 0x2u);  // 0012120A mov dword ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x922548u), 0x00121218);  // 00121212 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00121218 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 0012121B lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.ebp);  // 0012121F mov [esp+0x30], ebp
    CallAt(c, 0x0011D640, 0x00121228);  // 00121223 call 0x0011D640
    Push(c, 0x8235E8u);  // 00121228 push 0x8235E8
    c.ecx = c.esp + 0x1Cu;  // 0012122D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00121236);  // 00121231 call 0x0011EB50
    Push(c, 0x0u);  // 00121236 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00121238 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0012123C push ecx
    Push(c, c.esi);  // 0012123D push esi
    W32(c.esp + 0x3Cu, 0x3u);  // 0012123E mov dword ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x922548u), 0x0012124C);  // 00121246 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0012124C add esp, 0x0C
    W32(c.esp + 0x30u, c.ebp);  // 0012124F mov [esp+0x30], ebp
    c.ecx = c.esp + 0x18u;  // 00121253 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D640, 0x0012125C);  // 00121257 call 0x0011D640
    goto loc_00121140;  // 0012125C jmp 0x00121140
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0019F930) { decomp::BroScr_SetupGunner3Anims(ctx); }
DECOMP_FUNC(001A0D30) { decomp::BroScr_SetFieldPair1A0D30(ctx); }
DECOMP_FUNC(001C2670) { decomp::BroScr_SetupPatrolAnims(ctx); }
DECOMP_FUNC(0015B7E0) { decomp::BroScr_HoldFlag3B0Loop(ctx); }
DECOMP_FUNC(001ACC10) { decomp::BroScr_StoreEntState(ctx); }
DECOMP_FUNC(001D91D0) { decomp::BroScr_InitAimAndIdle(ctx); }
DECOMP_FUNC(00120F10) { decomp::BroScr_CountNotifyLoop(ctx); }
DECOMP_FUNC(00121110) { decomp::BroScr_ToggleTriggersLoop(ctx); }
