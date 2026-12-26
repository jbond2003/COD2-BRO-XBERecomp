// script / TROINA mission section, agent 1 round 67: troina functions whose code is the same, instruction for
// instruction, as a mission script function already decompiled (only the addresses differ: the section's own
// callees, globals, keys and return addresses), generated from that function's body with every address moved
// to the copy's own and checked against the copy's listing line by line.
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
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_troina_RunWithOneEntryArray (00675500): a one-entry array made (DynArray_Resize) holding the argument, copied (PtrVector_Assign_PROLOGUE_45C270) and passed to Array_SetFlag1, then freed; in an SEH frame (the same code as BroLvl_oran_RunWithOneEntryArray, 0x00473870, of ORAN)
void BroLvl_troina_RunWithOneEntryArray(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00675500 push 0xFFFFFFFF
    Push(c, 0x359ECEu);  // 00675502 push 0x359ECE
    c.eax = R32(c.fs_base);  // 00675507 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067550D push eax
    W32(c.fs_base, c.esp);  // 0067550E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00675515 sub esp, 0x0C
    Push(c, c.esi);  // 00675518 push esi
    c.esi = 0u;  // 00675519 xor esi, esi
    Push(c, c.edi);  // 0067551B push edi
    W32(c.esp + 0x8u, c.esi);  // 0067551C mov [esp+0x08], esi
    W32(c.esp + 0xCu, c.esi);  // 00675520 mov [esp+0x0C], esi
    W32(c.esp + 0x10u, c.esi);  // 00675524 mov [esp+0x10], esi
    Push(c, 0x4u);  // 00675528 push 0x04
    Push(c, 0x1u);  // 0067552A push 0x01
    c.ecx = c.esp + 0x10u;  // 0067552C lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 00675530 mov [esp+0x24], esi
    CallAt(c, 0x00015A90, 0x00675539);  // 00675534 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 00675539 mov eax, [esp+0x24]
    c.edi = R32(c.esp + 0x8u);  // 0067553D mov edi, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 00675541 sub esp, 0x0C
    c.ecx = c.esp;  // 00675544 mov ecx, esp
    W32(c.edi, c.eax);  // 00675546 mov [edi], eax
    c.edx = c.esp + 0x14u;  // 00675548 lea edx, [esp+0x14]
    W32(c.esp + 0x30u, c.esp);  // 0067554C mov [esp+0x30], esp
    Push(c, c.edx);  // 00675550 push edx
    W32(c.ecx, c.esi);  // 00675551 mov [ecx], esi
    W32(c.ecx + 0x4u, c.esi);  // 00675553 mov [ecx+0x04], esi
    W32(c.ecx + 0x8u, c.esi);  // 00675556 mov [ecx+0x08], esi
    CallAt(c, 0x0045C270, 0x0067555E);  // 00675559 call 0x0045C270
    CallAt(c, 0x00135590, 0x00675563);  // 0067555E call 0x00135590
    Push(c, c.edi);  // 00675563 push edi
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00675564 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x00675571);  // 0067556C call 0x002F5E10
    c.ecx = R32(c.esp + 0x24u);  // 00675571 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 00675575 add esp, 0x10
    c.edi = Pop(c);  // 00675578 pop edi
    W32(c.fs_base, c.ecx);  // 00675579 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00675580 pop esi
    c.esp = c.esp + 0x18u;  // 00675581 add esp, 0x18
    return Ret(c);  // 00675584 ret
}

// BroLvl_troina_RunWithOneEntryArray_675590 (00675590): a one-entry array made (DynArray_Resize) holding the argument, copied (PtrVector_Assign_PROLOGUE_45C270) and passed to Array_SetFlag1, then freed; in an SEH frame (the same code as BroLvl_oran_RunWithOneEntryArray, 0x00473870, of ORAN)
void BroLvl_troina_RunWithOneEntryArray_675590(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00675590 push 0xFFFFFFFF
    Push(c, 0x359EE0u);  // 00675592 push 0x359EE0
    c.eax = R32(c.fs_base);  // 00675597 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067559D push eax
    W32(c.fs_base, c.esp);  // 0067559E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006755A5 sub esp, 0x0C
    Push(c, c.esi);  // 006755A8 push esi
    c.esi = 0u;  // 006755A9 xor esi, esi
    Push(c, c.edi);  // 006755AB push edi
    W32(c.esp + 0x8u, c.esi);  // 006755AC mov [esp+0x08], esi
    W32(c.esp + 0xCu, c.esi);  // 006755B0 mov [esp+0x0C], esi
    W32(c.esp + 0x10u, c.esi);  // 006755B4 mov [esp+0x10], esi
    Push(c, 0x4u);  // 006755B8 push 0x04
    Push(c, 0x1u);  // 006755BA push 0x01
    c.ecx = c.esp + 0x10u;  // 006755BC lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 006755C0 mov [esp+0x24], esi
    CallAt(c, 0x00015A90, 0x006755C9);  // 006755C4 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 006755C9 mov eax, [esp+0x24]
    c.edi = R32(c.esp + 0x8u);  // 006755CD mov edi, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 006755D1 sub esp, 0x0C
    c.ecx = c.esp;  // 006755D4 mov ecx, esp
    W32(c.edi, c.eax);  // 006755D6 mov [edi], eax
    c.edx = c.esp + 0x14u;  // 006755D8 lea edx, [esp+0x14]
    W32(c.esp + 0x30u, c.esp);  // 006755DC mov [esp+0x30], esp
    Push(c, c.edx);  // 006755E0 push edx
    W32(c.ecx, c.esi);  // 006755E1 mov [ecx], esi
    W32(c.ecx + 0x4u, c.esi);  // 006755E3 mov [ecx+0x04], esi
    W32(c.ecx + 0x8u, c.esi);  // 006755E6 mov [ecx+0x08], esi
    CallAt(c, 0x0045C270, 0x006755EE);  // 006755E9 call 0x0045C270
    CallAt(c, 0x001354F0, 0x006755F3);  // 006755EE call 0x001354F0
    Push(c, c.edi);  // 006755F3 push edi
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 006755F4 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x00675601);  // 006755FC call 0x002F5E10
    c.ecx = R32(c.esp + 0x24u);  // 00675601 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 00675605 add esp, 0x10
    c.edi = Pop(c);  // 00675608 pop edi
    W32(c.fs_base, c.ecx);  // 00675609 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00675610 pop esi
    c.esp = c.esp + 0x18u;  // 00675611 add esp, 0x18
    return Ret(c);  // 00675614 ret
}

// BroLvl_troina_FakeTarget (00679E60): the texts fake_target, script_origin; calls ScrField_2E267BEB_IsDefined_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrHandle_GetString2C28, ScrField_2E267BEB_TUNISIA, ScriptString_Equals, ScriptString_Release, ScrObj_GetString_B18, ScriptKeyTable_GetArray, PtrArray_RemoveValue, ScrField_IsSet_484FD687, ScrVec_Call22B20, ScrField_Default_484FD687; the script interface's 0x922210, 0x922268; a loop; an SEH frame (the same code as BroLvl_tunisia_FakeTarget, 0x004CB260, of TUNISIA)
void BroLvl_troina_FakeTarget(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 00679E60 push 0xFFFFFFFF
    Push(c, 0x35A33Du);  // 00679E62 push 0x35A33D
    c.eax = R32(c.fs_base);  // 00679E67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00679E6D push eax
    W32(c.fs_base, c.esp);  // 00679E6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 00679E75 sub esp, 0x2C
    Push(c, c.ebx);  // 00679E78 push ebx
    Push(c, c.esi);  // 00679E79 push esi
    Push(c, c.edi);  // 00679E7A push edi
    W32(c.esp + 0x10u, 0x0u);  // 00679E7B mov dword ptr [esp+0x10], 0x00
    c.edi = R32(c.esp + 0x4Cu);  // 00679E83 mov edi, [esp+0x4C]
    Push(c, c.ecx);  // 00679E87 push ecx
    c.eax = c.esp;  // 00679E88 mov eax, esp
    c.esi = c.esp + 0x13u;  // 00679E8A lea esi, [esp+0x13]
    W32(c.esp + 0x1Cu, c.esp);  // 00679E8E mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 00679E92 mov [eax], edi
    CallAt(c, 0x00669F50, 0x00679E99);  // 00679E94 call 0x00669F50
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00679E99 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00679E9B add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0067A03F;  // 00679EA0 jz 0x0067A03F
    c.eax = c.esp + 0x18u;  // 00679EA6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00679EAA push eax
    Push(c, c.edi);  // 00679EAB push edi
    CallAt(c, 0x0011DB20, 0x00679EB1);  // 00679EAC call 0x0011DB20
    c.esi = c.eax;  // 00679EB1 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00679EB3 add esp, 0x04
    if (c.esi == 0) {  // 00679EB8 jnz 0x00679EBF
        c.esi = 0x922E94u;  // 00679EBA mov esi, 0x922E94
    }
    Push(c, 0x2E267BEBu);  // 00679EBF push 0x2E267BEB
    c.ecx = c.esi;  // 00679EC4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00679ECB);  // 00679EC6 call 0x0011DB70
    if (c.eax == 0) {  // 00679ECD jnz 0x00679EDC
        Push(c, c.eax);  // 00679ECF push eax
        Push(c, 0x2E267BEBu);  // 00679ED0 push 0x2E267BEB
        c.ecx = c.esi;  // 00679ED5 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00679EDC);  // 00679ED7 call 0x0011EA10
    }
    c.ecx = c.eax;  // 00679EDC mov ecx, eax
    CallAt(c, 0x0011A0D0, 0x00679EE3);  // 00679EDE call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ebx = 0x1u;  // 00679EE6 mov ebx, 0x01
    W32(c.esp + 0x40u, 0x0u);  // 00679EEB mov dword ptr [esp+0x40], 0x00
    W32(c.esp + 0x10u, c.ebx);  // 00679EF3 mov [esp+0x10], ebx
    if (ua != ub) {  // 00679EF7 jz 0x00679F3A
        c.ecx = c.esp + 0x14u;  // 00679EF9 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00679EFD push ecx
        Push(c, c.ecx);  // 00679EFE push ecx
        c.eax = c.esp;  // 00679EFF mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 00679F01 mov [esp+0x24], esp
        W32(c.eax, c.edi);  // 00679F05 mov [eax], edi
        CallAt(c, 0x00669F00, 0x00679F0C);  // 00679F07 call 0x00669F00
        c.esp = c.esp + 0x4u;  // 00679F0C add esp, 0x04
        c.ecx = c.eax;  // 00679F0F mov ecx, eax
        CallAt(c, 0x0011A0D0, 0x00679F16);  // 00679F11 call 0x0011A0D0
        W32(c.esp + 0x40u, c.ebx);  // 00679F16 mov [esp+0x40], ebx
        Push(c, 0x7F7958u);  // 00679F1A push 0x7F7958
        c.ebx = 0x3u;  // 00679F1F mov ebx, 0x03
        Push(c, c.eax);  // 00679F24 push eax
        W32(c.esp + 0x18u, c.ebx);  // 00679F25 mov [esp+0x18], ebx
        CallAt(c, 0x0011D7C0, 0x00679F2E);  // 00679F29 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 00679F2E add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0xFu, uint8_t(0x1u));  // 00679F33 mov byte ptr [esp+0x0F], 0x01
        if (ua != 0) goto loc_00679F3F;  // 00679F38 jnz 0x00679F3F
    }
    W8(c.esp + 0xFu, uint8_t(0x0u));  // 00679F3A mov byte ptr [esp+0x0F], 0x00
loc_00679F3F:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x40u, 0x0u);  // 00679F42 mov dword ptr [esp+0x40], 0x00
    if ((ua & ub) != 0) {  // 00679F4A jz 0x00679F5C
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 00679F4C and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x14u;  // 00679F4F lea ecx, [esp+0x14]
        W32(c.esp + 0x10u, c.ebx);  // 00679F53 mov [esp+0x10], ebx
        CallAt(c, 0x0011D640, 0x00679F5C);  // 00679F57 call 0x0011D640
    }
    c.esi = c.esi | 0xFFFFFFFFu;  // 00679F5C or esi, 0xFFFFFFFF
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x40u, c.esi);  // 00679F62 mov [esp+0x40], esi
    if ((ua & ub) != 0) {  // 00679F66 jz 0x00679F74
        c.ecx = c.esp + 0x18u;  // 00679F68 lea ecx, [esp+0x18]
        c.ebx = c.ebx & 0xFFFFFFFEu;  // 00679F6C and ebx, 0xFFFFFFFE
        CallAt(c, 0x0011D640, 0x00679F74);  // 00679F6F call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 00679F74 mov al, byte ptr [esp+0x0F]
    if ((c.eax & 0xFF) != 0) goto loc_0067A0CD;  // 00679F7A jnz 0x0067A0CD
    c.edx = c.esp + 0x18u;  // 00679F80 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00679F84 push edx
    Push(c, c.ecx);  // 00679F85 push ecx
    c.eax = c.esp;  // 00679F86 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00679F88 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 00679F8C mov [eax], edi
    CallAt(c, 0x00669F00, 0x00679F93);  // 00679F8E call 0x00669F00
    c.esp = c.esp + 0x4u;  // 00679F93 add esp, 0x04
    c.ecx = c.eax;  // 00679F96 mov ecx, eax
    CallAt(c, 0x00119D00, 0x00679F9D);  // 00679F98 call 0x00119D00
    Push(c, 0x83AB88u);  // 00679F9D push 0x83AB88
    c.ebx = c.ebx | 0x4u;  // 00679FA2 or ebx, 0x04
    Push(c, c.eax);  // 00679FA5 push eax
    W32(c.esp + 0x48u, 0x2u);  // 00679FA6 mov dword ptr [esp+0x48], 0x02
    W32(c.esp + 0x18u, c.ebx);  // 00679FAE mov [esp+0x18], ebx
    CallAt(c, 0x0011D7C0, 0x00679FB7);  // 00679FB2 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00679FB7 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 00679FBC jnz 0x00679FE1
        Push(c, c.ecx);  // 00679FBE push ecx
        c.eax = c.esp;  // 00679FBF mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 00679FC1 mov [esp+0x20], esp
        W32(c.eax, c.edi);  // 00679FC5 mov [eax], edi
        CallAt(c, 0x00669F00, 0x00679FCC);  // 00679FC7 call 0x00669F00
        c.eax = R32(c.eax);  // 00679FCC mov eax, [eax]
        Push(c, c.eax);  // 00679FCE push eax
        CallAt(c, R32(0x922210u), 0x00679FD5);  // 00679FCF call [0x00922210]
        c.esp = c.esp + 0x8u;  // 00679FD5 add esp, 0x08
        ua = c.eax;
        W8(c.esp + 0xFu, uint8_t(0x1u));  // 00679FDA mov byte ptr [esp+0x0F], 0x01
        if (ua == 0) goto loc_00679FE6;  // 00679FDF jz 0x00679FE6
    }
    W8(c.esp + 0xFu, uint8_t(0x0u));  // 00679FE1 mov byte ptr [esp+0x0F], 0x00
loc_00679FE6:
    ua = (c.ebx & 0xFF); ub = 0x4u;
    W32(c.esp + 0x40u, c.esi);  // 00679FE9 mov [esp+0x40], esi
    if ((ua & ub) != 0) {  // 00679FED jz 0x00679FF8
        c.ecx = c.esp + 0x18u;  // 00679FEF lea ecx, [esp+0x18]
        CallAt(c, 0x0011D640, 0x00679FF8);  // 00679FF3 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 00679FF8 mov al, byte ptr [esp+0x0F]
    Push(c, c.ecx);  // 00679FFC push ecx
    ua = (c.eax & 0xFF);
    c.eax = c.esp;  // 00679FFF mov eax, esp
    W32(c.eax, c.edi);  // 0067A001 mov [eax], edi
    if (ua == 0) goto loc_0067A058;  // 0067A003 jz 0x0067A058
    W32(c.esp + 0x50u, c.esp);  // 0067A005 mov [esp+0x50], esp
    CallAt(c, 0x00669F00, 0x0067A00E);  // 0067A009 call 0x00669F00
    c.eax = R32(c.eax);  // 0067A00E mov eax, [eax]
    c.ecx = c.esp;  // 0067A010 mov ecx, esp
    W32(c.esp + 0x50u, c.esp);  // 0067A012 mov [esp+0x50], esp
    Push(c, c.edi);  // 0067A016 push edi
    W32(c.ecx, c.eax);  // 0067A017 mov [ecx], eax
    CallAt(c, 0x0011DB20, 0x0067A01E);  // 0067A019 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0067A01E add esp, 0x04
    if (c.eax == 0) {  // 0067A023 jnz 0x0067A02A
        c.eax = 0x922E94u;  // 0067A025 mov eax, 0x922E94
    }
    Push(c, 0xC5121AEEu);  // 0067A02A push 0xC5121AEE
    c.ecx = c.eax;  // 0067A02F mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0067A036);  // 0067A031 call 0x0045CD50
    Push(c, c.eax);  // 0067A036 push eax
    CallAt(c, 0x0019BA60, 0x0067A03C);  // 0067A037 call 0x0019BA60
    c.esp = c.esp + 0x8u;  // 0067A03C add esp, 0x08
loc_0067A03F:
    c.eax = R32(c.esp + 0x48u);  // 0067A03F mov eax, [esp+0x48]
    W8(c.eax, uint8_t(0x0u));  // 0067A043 mov byte ptr [eax], 0x00
    c.ecx = R32(c.esp + 0x38u);  // 0067A046 mov ecx, [esp+0x38]
    W32(c.fs_base, c.ecx);  // 0067A04A mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0067A051 pop edi
    c.esi = Pop(c);  // 0067A052 pop esi
    c.ebx = Pop(c);  // 0067A053 pop ebx
    c.esp = c.esp + 0x38u;  // 0067A054 add esp, 0x38
    return Ret(c);  // 0067A057 ret
loc_0067A058:
    c.ecx = c.esp + 0x13u;  // 0067A058 lea ecx, [esp+0x13]
    W32(c.esp + 0x20u, c.esp);  // 0067A05C mov [esp+0x20], esp
    Push(c, c.ecx);  // 0067A060 push ecx
    CallAt(c, 0x0012AB00, 0x0067A066);  // 0067A061 call 0x0012AB00
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0067A066 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0067A068 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0067A0CD;  // 0067A06D jz 0x0067A0CD
    c.edx = c.esp + 0x20u;  // 0067A06F lea edx, [esp+0x20]
    Push(c, c.edx);  // 0067A073 push edx
    Push(c, c.ecx);  // 0067A074 push ecx
    c.eax = c.esp;  // 0067A075 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0067A077 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 0067A07B mov [eax], edi
    CallAt(c, 0x00669F00, 0x0067A082);  // 0067A07D call 0x00669F00
    c.esi = c.eax;  // 0067A082 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0067A084 add esp, 0x04
    c.eax = c.esp + 0x30u;  // 0067A087 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0067A08B push eax
    c.ecx = c.esp + 0x54u;  // 0067A08C lea ecx, [esp+0x54]
    CallAt(c, 0x00119DA0, 0x0067A095);  // 0067A090 call 0x00119DA0
    c.ecx = c.esi;  // 0067A095 mov ecx, esi
    c.ebx = c.eax;  // 0067A097 mov ebx, eax
    CallAt(c, 0x00119DA0, 0x0067A09E);  // 0067A099 call 0x00119DA0
    Push(c, c.ebx);  // 0067A09E push ebx
    Push(c, c.eax);  // 0067A09F push eax
    CallAt(c, R32(0x922268u), 0x0067A0A6);  // 0067A0A0 call [0x00922268]
    c.esp = c.esp + 0x4u;  // 0067A0A6 add esp, 0x04
    c.eax = c.esp;  // 0067A0A9 mov eax, esp
    FstpF(c, c.esp + 0x50u);  // 0067A0AB fstp [esp+0x50]
    W32(c.esp + 0x20u, c.esp);  // 0067A0AF mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 0067A0B3 mov [eax], edi
    CallAt(c, 0x0012AAC0, 0x0067A0BA);  // 0067A0B5 call 0x0012AAC0
    { uint32_t ea = (uint32_t)(c.eax); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0067A0BA fild [eax]
    x87_push(c, double(F(c.esp + 0x50u)));  // 0067A0BC fld [esp+0x50]
    c.esp = c.esp + 0x4u;  // 0067A0C0 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0067A0C3 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0067A0C5 fstp st0
    if (da >= db) goto loc_0067A03F;  // 0067A0C7 jnb 0x0067A03F
loc_0067A0CD:
    c.eax = R32(c.esp + 0x48u);  // 0067A0CD mov eax, [esp+0x48]
    c.ecx = R32(c.esp + 0x38u);  // 0067A0D1 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 0067A0D5 pop edi
    c.esi = Pop(c);  // 0067A0D6 pop esi
    W8(c.eax, uint8_t(0x1u));  // 0067A0D7 mov byte ptr [eax], 0x01
    W32(c.fs_base, c.ecx);  // 0067A0DA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0067A0E1 pop ebx
    c.esp = c.esp + 0x38u;  // 0067A0E2 add esp, 0x38
    return Ret(c);  // 0067A0E5 ret
}

// BroLvl_troina_FlakGunCrew (006841F0): the texts tunisia_flakgun::GuyDeath, tunisia_flakgun::GuyPain; calls ScrHandle_GetString2B48, ScriptString_Release, Scr_GetArgStrings, DynArray_Resize, Scr_HashName, ScrField_0032BC4B_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_GetArray, BroScr_PutGunInHand, Scr_StartThread_ent_ent_i_PROLOGUE, Scr_StartThread_ent_ent_PROLOGUE, Scr_Free; the script interface's 0x922214, 0x922520, 0x9221BC, 0x922E0C, 0x922D94, 0x922C8C, 0x922D14; a loop; an SEH frame (the same code as BroLvl_tunisia_FlakGunCrew, 0x004DC0A0, of TUNISIA)
void BroLvl_troina_FlakGunCrew(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006841F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006841F6 push 0xFFFFFFFF
    Push(c, 0x35AC3Fu);  // 006841F8 push 0x35AC3F
    Push(c, c.eax);  // 006841FD push eax
    W32(c.fs_base, c.esp);  // 006841FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00684205 sub esp, 0x1C
    Push(c, c.ebx);  // 00684208 push ebx
    Push(c, c.ebp);  // 00684209 push ebp
    c.ebp = R32(c.esp + 0x34u);  // 0068420A mov ebp, [esp+0x34]
    Push(c, c.esi);  // 0068420E push esi
    Push(c, c.edi);  // 0068420F push edi
    Push(c, c.ebp);  // 00684210 push ebp
    CallAt(c, R32(0x922214u), 0x00684217);  // 00684211 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00684217 add esp, 0x04
    if (c.eax == 0) goto loc_0068445D;  // 0068421C jz 0x0068445D
    c.eax = c.esp + 0x10u;  // 00684222 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00684226 push eax
    c.ecx = c.esp + 0x40u;  // 00684227 lea ecx, [esp+0x40]
    CallAt(c, 0x00119E50, 0x00684230);  // 0068422B call 0x00119E50
    c.ecx = R32(c.eax);  // 00684230 mov ecx, [eax]
    c.esi = 0u;  // 00684232 xor esi, esi
    ua = c.ecx; ub = c.esi;
    c.ecx = c.esp + 0x10u;  // 00684236 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 0068423A setz bl
    CallAt(c, 0x0011D640, 0x00684242);  // 0068423D call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0068445D;  // 00684244 jnz 0x0068445D
    W32(c.esp + 0x20u, c.esi);  // 0068424A mov [esp+0x20], esi
    W32(c.esp + 0x24u, c.esi);  // 0068424E mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.esi);  // 00684252 mov [esp+0x28], esi
    c.ecx = c.esp + 0x10u;  // 00684256 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0068425A push ecx
    c.ecx = c.esp + 0x40u;  // 0068425B lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.esi);  // 0068425F mov [esp+0x38], esi
    CallAt(c, 0x00119E50, 0x00684268);  // 00684263 call 0x00119E50
    Push(c, c.esi);  // 00684268 push esi
    c.edx = c.esp + 0x24u;  // 00684269 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0068426D push edx
    c.ecx = 0xD786B4Cu;  // 0068426E mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 00684273 push ecx
    Push(c, c.eax);  // 00684274 push eax
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 00684275 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x0068427F);  // 0068427A call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0068427F add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00684282 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00684286 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x0068428F);  // 0068428A call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 0068428F mov ecx, [esp+0x28]
    c.edi = 0u;  // 00684293 xor edi, edi
    c.eax = 0u;  // 00684295 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 00684299 setnle al
    W32(c.esp + 0x10u, c.edi);  // 0068429C mov [esp+0x10], edi
    if (c.eax == c.esi) goto loc_00684444;  // 006842A2 jz 0x00684444
loc_006842A8:
    c.eax = 0u;  // 006842A8 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(0x2u)) ? 1u : 0u);  // 006842AD setnle al
    if (c.eax != c.esi) goto loc_0068442A;  // 006842B2 jnz 0x0068442A
    if (c.edi >= c.ecx) {  // 006842BA jb 0x006842CD
        c.ecx = c.edi + 0x4u;  // 006842BC lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 006842BF push ecx
        c.edx = c.edi + 0x1u;  // 006842C0 lea edx, [edi+0x01]
        Push(c, c.edx);  // 006842C3 push edx
        c.ecx = c.esp + 0x28u;  // 006842C4 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x006842CD);  // 006842C8 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x20u);  // 006842CD mov eax, [esp+0x20]
    c.ebx = c.edi * 4;  // 006842D1 lea ebx, [edi*4]
    c.eax = c.eax + c.ebx;  // 006842D8 add eax, ebx
    c.eax = R32(c.eax);  // 006842DA mov eax, [eax]
    Push(c, c.esi);  // 006842DC push esi
    Push(c, c.eax);  // 006842DD push eax
    CallAt(c, R32(0x922520u), 0x006842E4);  // 006842DE call [0x00922520]
    c.esi = c.eax;  // 006842E4 mov esi, eax
    Push(c, c.esi);  // 006842E6 push esi
    CallAt(c, R32(0x922214u), 0x006842ED);  // 006842E7 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 006842ED add esp, 0x0C
    if (c.eax == 0) goto loc_0068442A;  // 006842F2 jz 0x0068442A
    c.eax = R32(c.esp + 0x40u);  // 006842F8 mov eax, [esp+0x40]
    if (c.eax != R32(0x922EB4u)) {  // 00684302 jz 0x00684314
        Push(c, c.eax);  // 00684304 push eax
        Push(c, 0x6730AE8u);  // 00684305 push 0x6730AE8
        Push(c, c.esi);  // 0068430A push esi
        CallAt(c, R32(0x9221BCu), 0x00684311);  // 0068430B call [0x009221BC]
        c.esp = c.esp + 0xCu;  // 00684311 add esp, 0x0C
    }
    c.ecx = c.esp + 0x14u;  // 00684314 lea ecx, [esp+0x14]
    Push(c, 0x7FF3C0u);  // 00684318 push 0x7FF3C0
    Push(c, c.ecx);  // 0068431D push ecx
    CallAt(c, 0x0011D890, 0x00684323);  // 0068431E call 0x0011D890
    c.eax = R32(c.eax);  // 00684323 mov eax, [eax]
    Push(c, c.eax);  // 00684325 push eax
    Push(c, 0x6730AE8u);  // 00684326 push 0x6730AE8
    Push(c, c.esi);  // 0068432B push esi
    CallAt(c, R32(0x9221BCu), 0x00684332);  // 0068432C call [0x009221BC]
    c.edx = c.esp + 0x2Cu;  // 00684332 lea edx, [esp+0x2C]
    Push(c, 0x7FF3A4u);  // 00684336 push 0x7FF3A4
    Push(c, c.edx);  // 0068433B push edx
    CallAt(c, 0x0011D890, 0x00684341);  // 0068433C call 0x0011D890
    c.eax = R32(c.eax);  // 00684341 mov eax, [eax]
    Push(c, c.eax);  // 00684343 push eax
    Push(c, 0xCE270885u);  // 00684344 push 0xCE270885
    Push(c, c.esi);  // 00684349 push esi
    CallAt(c, R32(0x9221BCu), 0x00684350);  // 0068434A call [0x009221BC]
    c.esp = c.esp + 0x24u;  // 00684350 add esp, 0x24
    c.eax = c.esp;  // 00684353 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00684355 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00684359 mov [eax], esi
    CallAt(c, 0x00669FE0, 0x00684360);  // 0068435B call 0x00669FE0
    Push(c, 0x1u);  // 00684360 push 0x01
    Push(c, c.esi);  // 00684362 push esi
    W32(c.eax, c.ebp);  // 00684363 mov [eax], ebp
    CallAt(c, R32(0x922E0Cu), 0x0068436B);  // 00684365 call [0x00922E0C]
    Push(c, 0x0u);  // 0068436B push 0x00
    Push(c, c.esi);  // 0068436D push esi
    CallAt(c, R32(0x922D94u), 0x00684374);  // 0068436E call [0x00922D94]
    Push(c, 0x41100000u);  // 00684374 push 0x41100000
    Push(c, c.esi);  // 00684379 push esi
    CallAt(c, R32(0x922C8Cu), 0x00684380);  // 0068437A call [0x00922C8C]
    Push(c, 0x1u);  // 00684380 push 0x01
    Push(c, c.esi);  // 00684382 push esi
    CallAt(c, R32(0x922D14u), 0x00684389);  // 00684383 call [0x00922D14]
    Push(c, c.ebp);  // 00684389 push ebp
    CallAt(c, 0x0011DB20, 0x0068438F);  // 0068438A call 0x0011DB20
    c.esp = c.esp + 0x28u;  // 0068438F add esp, 0x28
    if (c.eax == 0) {  // 00684394 jnz 0x0068439B
        c.eax = 0x922E94u;  // 00684396 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 0068439B push 0x5E241A2A
    c.ecx = c.eax;  // 006843A0 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006843A7);  // 006843A2 call 0x0045CD50
    c.ebp = c.eax;  // 006843A7 mov ebp, eax
    if (c.edi >= R32(c.ebp + 0x8u)) {  // 006843AC jb 0x006843BD
        c.eax = c.edi + 0x4u;  // 006843AE lea eax, [edi+0x04]
        Push(c, c.eax);  // 006843B1 push eax
        c.ecx = c.edi + 0x1u;  // 006843B2 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 006843B5 push ecx
        c.ecx = c.ebp;  // 006843B6 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006843BD);  // 006843B8 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006843BD mov eax, [ebp]
    c.eax = c.eax + c.ebx;  // 006843C0 add eax, ebx
    W32(c.eax, c.esi);  // 006843C2 mov [eax], esi
    c.eax = 0x36B1A5u;  // 006843C4 mov eax, 0x36B1A5
    Push(c, c.eax);  // 006843C9 push eax
    Push(c, c.ecx);  // 006843CA push ecx
    c.eax = c.esp;  // 006843CB mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006843CD mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 006843D1 mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x006843D8);  // 006843D3 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 006843D8 add esp, 0x08
    c.edx = c.esp + 0x10u;  // 006843DB lea edx, [esp+0x10]
    Push(c, c.edx);  // 006843DF push edx
    c.eax = c.esp + 0x40u;  // 006843E0 lea eax, [esp+0x40]
    Push(c, c.eax);  // 006843E4 push eax
    Push(c, c.ecx);  // 006843E5 push ecx
    c.eax = c.esp;  // 006843E6 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006843E8 mov [esp+0x28], esp
    Push(c, 0x6837B0u);  // 006843EC push 0x6837B0
    Push(c, 0x0u);  // 006843F1 push 0x00
    Push(c, 0x0u);  // 006843F3 push 0x00
    Push(c, 0x0u);  // 006843F5 push 0x00
    Push(c, 0x0u);  // 006843F7 push 0x00
    W32(c.eax, c.esi);  // 006843F9 mov [eax], esi
    CallAt(c, 0x0045AD90, 0x00684400);  // 006843FB call 0x0045AD90
    c.esp = c.esp + 0x20u;  // 00684400 add esp, 0x20
    c.ecx = c.esp + 0x3Cu;  // 00684403 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00684407 push ecx
    Push(c, c.ecx);  // 00684408 push ecx
    c.eax = c.esp;  // 00684409 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0068440B mov [esp+0x24], esp
    Push(c, 0x683FB0u);  // 0068440F push 0x683FB0
    Push(c, 0x0u);  // 00684414 push 0x00
    Push(c, 0x0u);  // 00684416 push 0x00
    Push(c, 0x0u);  // 00684418 push 0x00
    Push(c, 0x0u);  // 0068441A push 0x00
    W32(c.eax, c.esi);  // 0068441C mov [eax], esi
    CallAt(c, 0x0045A6D0, 0x00684423);  // 0068441E call 0x0045A6D0
    c.ebp = R32(c.esp + 0x58u);  // 00684423 mov ebp, [esp+0x58]
    c.esp = c.esp + 0x1Cu;  // 00684427 add esp, 0x1C
loc_0068442A:
    c.ecx = R32(c.esp + 0x28u);  // 0068442A mov ecx, [esp+0x28]
    c.edi = c.edi + 1u;  // 0068442E inc edi
    c.eax = 0u;  // 0068442F xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 00684433 setl al
    c.esi = 0u;  // 00684436 xor esi, esi
    W32(c.esp + 0x10u, c.edi);  // 00684438 mov [esp+0x10], edi
    if (c.eax != c.esi) goto loc_006842A8;  // 0068443E jnz 0x006842A8
loc_00684444:
    c.eax = R32(c.esp + 0x20u);  // 00684444 mov eax, [esp+0x20]
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0068444A mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua == ub) goto loc_0068445D;  // 00684452 jz 0x0068445D
    Push(c, c.eax);  // 00684454 push eax
    CallAt(c, 0x002F5E10, 0x0068445A);  // 00684455 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0068445A add esp, 0x04
loc_0068445D:
    c.ecx = R32(c.esp + 0x2Cu);  // 0068445D mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 00684461 pop edi
    c.esi = Pop(c);  // 00684462 pop esi
    c.ebp = Pop(c);  // 00684463 pop ebp
    W32(c.fs_base, c.ecx);  // 00684464 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0068446B pop ebx
    c.esp = c.esp + 0x28u;  // 0068446C add esp, 0x28
    return Ret(c);  // 0068446F ret
}

// BroLvl_troina_FlakGunCrew_Threads (00684470): a piece of BroLvl_tunisia_FlakGunCrew (+0x280); the crew threads of BroLvl_tunisia_FlakGunCrew; calls ScrField_5E241A2A_IsDefined_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_StartThread_ent_ent_hash_PROLOGUE; a loop (the same code as BroLvl_tunisia_FlakGunCrew_Threads, 0x004DC320, of TUNISIA)
void BroLvl_troina_FlakGunCrew_Threads(X86Context& c) {
    Push(c, c.ecx);  // 00684470 push ecx
    Push(c, c.ebx);  // 00684471 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00684472 mov ebx, [esp+0x0C]
    Push(c, c.esi);  // 00684476 push esi
    Push(c, c.edi);  // 00684477 push edi
    Push(c, c.ecx);  // 00684478 push ecx
    c.eax = c.esp;  // 00684479 mov eax, esp
    c.esi = c.esp + 0x13u;  // 0068447B lea esi, [esp+0x13]
    W32(c.eax, c.ebx);  // 0068447F mov [eax], ebx
    CallAt(c, 0x00675A80, 0x00684486);  // 00684481 call 0x00675A80
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00684486 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00684488 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_0068452F;  // 0068448D jz 0x0068452F
    c.esi = 0u;  // 00684493 xor esi, esi
loc_00684495:
    Push(c, c.ebx);  // 00684495 push ebx
    CallAt(c, 0x0011DB20, 0x0068449B);  // 00684496 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0068449B add esp, 0x04
    if (c.eax == 0) {  // 006844A0 jnz 0x006844A7
        c.eax = 0x922E94u;  // 006844A2 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 006844A7 push 0x5E241A2A
    c.ecx = c.eax;  // 006844AC mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006844B3);  // 006844AE call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 006844B3 mov eax, [eax+0x08]
    c.ecx = 0u;  // 006844B6 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006844BA setl cl
    c.eax = c.ecx;  // 006844BD mov eax, ecx
    if (c.eax == 0) goto loc_0068452F;  // 006844C1 jz 0x0068452F
    c.edx = c.esp + 0x18u;  // 006844C3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006844C7 push edx
    c.eax = c.esp + 0x18u;  // 006844C8 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006844CC push eax
    Push(c, c.ebx);  // 006844CD push ebx
    CallAt(c, 0x0011DB20, 0x006844D3);  // 006844CE call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006844D3 add esp, 0x04
    if (c.eax == 0) {  // 006844D8 jnz 0x006844DF
        c.eax = 0x922E94u;  // 006844DA mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 006844DF push 0x5E241A2A
    c.ecx = c.eax;  // 006844E4 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006844EB);  // 006844E6 call 0x0045CD50
    c.edi = c.eax;  // 006844EB mov edi, eax
    if (c.esi < R32(c.edi + 0x8u)) {  // 006844F0 jnb 0x006844F9
        c.ecx = R32(c.edi);  // 006844F2 mov ecx, [edi]
        c.eax = c.ecx + c.esi * 4;  // 006844F4 lea eax, [ecx+esi*4]
        goto loc_0068450D;  // 006844F7 jmp 0x0068450D
    }
    c.eax = c.esi + 0x1u;  // 006844F9 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 006844FC lea edx, [eax+0x03]
    Push(c, c.edx);  // 006844FF push edx
    Push(c, c.eax);  // 00684500 push eax
    c.ecx = c.edi;  // 00684501 mov ecx, edi
    CallAt(c, 0x00015A90, 0x00684508);  // 00684503 call 0x00015A90
    c.eax = R32(c.edi);  // 00684508 mov eax, [edi]
    c.eax = c.eax + c.esi * 4;  // 0068450A lea eax, [eax+esi*4]
loc_0068450D:
    c.edx = R32(c.eax);  // 0068450D mov edx, [eax]
    Push(c, c.ecx);  // 0068450F push ecx
    c.ecx = c.esp;  // 00684510 mov ecx, esp
    Push(c, 0x683D20u);  // 00684512 push 0x683D20
    Push(c, 0x0u);  // 00684517 push 0x00
    Push(c, 0x0u);  // 00684519 push 0x00
    Push(c, 0x0u);  // 0068451B push 0x00
    Push(c, 0x0u);  // 0068451D push 0x00
    W32(c.ecx, c.edx);  // 0068451F mov [ecx], edx
    CallAt(c, 0x0045A9D0, 0x00684526);  // 00684521 call 0x0045A9D0
    c.esp = c.esp + 0x20u;  // 00684526 add esp, 0x20
    c.esi = c.esi + 1u;  // 00684529 inc esi
    goto loc_00684495;  // 0068452A jmp 0x00684495
loc_0068452F:
    c.edi = Pop(c);  // 0068452F pop edi
    c.esi = Pop(c);  // 00684530 pop esi
    c.ebx = Pop(c);  // 00684531 pop ebx
    c.ecx = Pop(c);  // 00684532 pop ecx
    return Ret(c);  // 00684533 ret
}

// BroLvl_kasserine_RegisterKey684C10_TROINA (00684C10): keys of the level's map found or inserted; calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2 (the same code as BroLvl_kasserine_RegisterKey551380, 0x00551380, of KASSRINE)
void BroLvl_kasserine_RegisterKey684C10_TROINA(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00684C10 sub esp, 0x10
    c.ecx = R32(0x921F4Cu);  // 00684C13 mov ecx, [0x00921F4C]
    Push(c, c.esi);  // 00684C19 push esi
    Push(c, c.edi);  // 00684C1A push edi
    c.eax = c.esp + 0x8u;  // 00684C1B lea eax, [esp+0x08]
    c.edi = 0x13C3D9C2u;  // 00684C1F mov edi, 0x13C3D9C2
    Push(c, c.eax);  // 00684C24 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00684C25 add ecx, 0x19C
    W32(c.esp + 0x14u, c.edi);  // 00684C2B mov [esp+0x14], edi
    W32(c.esp + 0xCu, 0x13C6249Eu);  // 00684C2F mov dword ptr [esp+0x0C], 0x13C6249E
    CallAt(c, 0x004641E0, 0x00684C3C);  // 00684C37 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 00684C3C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00684C40 push ecx
    c.esi = c.eax;  // 00684C41 mov esi, eax
    c.edx = c.esp + 0xCu;  // 00684C43 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00684C47 push edx
    c.ecx = c.esi;  // 00684C48 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00684C4F);  // 00684C4A call 0x0045E6D0
    c.eax = R32(c.esp + 0x8u);  // 00684C4F mov eax, [esp+0x08]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00684C56 jnz 0x00684C77
        c.eax = c.esp + 0x10u;  // 00684C58 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00684C5C push eax
        c.ecx = c.esp + 0xCu;  // 00684C5D lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00684C61 push ecx
        c.ecx = c.esi;  // 00684C62 mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 00684C64 mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 00684C68 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x00684C75);  // 00684C70 call 0x004608A0
        c.eax = R32(c.eax);  // 00684C75 mov eax, [eax]
    }
    c.edx = R32(0x8CA4BCu);  // 00684C77 mov edx, [0x008CA4BC]
    W32(c.eax + 0xCu, c.edx);  // 00684C7D mov [eax+0x0C], edx
    c.ecx = R32(0x921F4Cu);  // 00684C80 mov ecx, [0x00921F4C]
    c.eax = c.esp + 0x10u;  // 00684C86 lea eax, [esp+0x10]
    c.edi = 0xA4717EACu;  // 00684C8A mov edi, 0xA4717EAC
    Push(c, c.eax);  // 00684C8F push eax
    c.ecx = c.ecx + 0x19Cu;  // 00684C90 add ecx, 0x19C
    W32(c.esp + 0xCu, c.edi);  // 00684C96 mov [esp+0x0C], edi
    W32(c.esp + 0x14u, 0x13C6249Eu);  // 00684C9A mov dword ptr [esp+0x14], 0x13C6249E
    CallAt(c, 0x004641E0, 0x00684CA7);  // 00684CA2 call 0x004641E0
    c.ecx = c.esp + 0x8u;  // 00684CA7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00684CAB push ecx
    c.esi = c.eax;  // 00684CAC mov esi, eax
    c.edx = c.esp + 0x14u;  // 00684CAE lea edx, [esp+0x14]
    Push(c, c.edx);  // 00684CB2 push edx
    c.ecx = c.esi;  // 00684CB3 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00684CBA);  // 00684CB5 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 00684CBA mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00684CC1 jnz 0x00684CE2
        c.eax = c.esp + 0x10u;  // 00684CC3 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00684CC7 push eax
        c.ecx = c.esp + 0xCu;  // 00684CC8 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00684CCC push ecx
        c.ecx = c.esi;  // 00684CCD mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 00684CCF mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 00684CD3 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x00684CE0);  // 00684CDB call 0x004608A0
        c.eax = R32(c.eax);  // 00684CE0 mov eax, [eax]
    }
    c.edx = R32(0x8CA5C4u);  // 00684CE2 mov edx, [0x008CA5C4]
    W32(c.eax + 0xCu, c.edx);  // 00684CE8 mov [eax+0x0C], edx
    c.ecx = R32(0x921F4Cu);  // 00684CEB mov ecx, [0x00921F4C]
    c.eax = c.esp + 0x10u;  // 00684CF1 lea eax, [esp+0x10]
    c.edi = 0xB65F7CEBu;  // 00684CF5 mov edi, 0xB65F7CEB
    Push(c, c.eax);  // 00684CFA push eax
    c.ecx = c.ecx + 0x19Cu;  // 00684CFB add ecx, 0x19C
    W32(c.esp + 0xCu, c.edi);  // 00684D01 mov [esp+0x0C], edi
    W32(c.esp + 0x14u, 0x13C6249Eu);  // 00684D05 mov dword ptr [esp+0x14], 0x13C6249E
    CallAt(c, 0x004641E0, 0x00684D12);  // 00684D0D call 0x004641E0
    c.ecx = c.esp + 0x8u;  // 00684D12 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00684D16 push ecx
    c.esi = c.eax;  // 00684D17 mov esi, eax
    c.edx = c.esp + 0x14u;  // 00684D19 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00684D1D push edx
    c.ecx = c.esi;  // 00684D1E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00684D25);  // 00684D20 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 00684D25 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00684D2C jnz 0x00684D5C
        c.eax = c.esp + 0x10u;  // 00684D2E lea eax, [esp+0x10]
        Push(c, c.eax);  // 00684D32 push eax
        c.ecx = c.esp + 0xCu;  // 00684D33 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00684D37 push ecx
        c.ecx = c.esi;  // 00684D38 mov ecx, esi
        W32(c.esp + 0x18u, c.edi);  // 00684D3A mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, 0x0u);  // 00684D3E mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x00684D4B);  // 00684D46 call 0x004608A0
        c.eax = R32(c.eax);  // 00684D4B mov eax, [eax]
        c.edx = R32(0x8CA60Cu);  // 00684D4D mov edx, [0x008CA60C]
        c.edi = Pop(c);  // 00684D53 pop edi
        W32(c.eax + 0xCu, c.edx);  // 00684D54 mov [eax+0x0C], edx
        c.esi = Pop(c);  // 00684D57 pop esi
        c.esp = c.esp + 0x10u;  // 00684D58 add esp, 0x10
        return Ret(c);  // 00684D5B ret
    }
    c.ecx = R32(0x8CA60Cu);  // 00684D5C mov ecx, [0x008CA60C]
    c.edi = Pop(c);  // 00684D62 pop edi
    W32(c.eax + 0xCu, c.ecx);  // 00684D63 mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 00684D66 pop esi
    c.esp = c.esp + 0x10u;  // 00684D67 add esp, 0x10
    return Ret(c);  // 00684D6A ret
}

// BroLvl_troina_RegisterQuad50Anims (00684D70): calls StringMap_Index_PROLOGUE_461120 ("piano_lupo_quad50"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE_2 (the same code as BroLvl_pianlupo_RegisterQuad50Anims, 0x006530D0, of PIANLUPO) (the same code as BroLvl_pianlupo_RegisterQuad50Anims, 0x00684D70, of PIANLUPO) (the same code as BroLvl_pianlupo_RegisterQuad50Anims, 0x00653180, of PIANLUPO)
void BroLvl_troina_RegisterQuad50Anims(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00684D70 sub esp, 0x10
    c.ecx = R32(0x921F4Cu);  // 00684D73 mov ecx, [0x00921F4C]
    Push(c, c.esi);  // 00684D79 push esi
    Push(c, 0x8134B8u);  // 00684D7A push 0x8134B8
    c.eax = c.esp + 0x8u;  // 00684D7F lea eax, [esp+0x08]
    c.esi = 0x5E2412D7u;  // 00684D83 mov esi, 0x5E2412D7
    Push(c, c.eax);  // 00684D88 push eax
    c.ecx = c.ecx + 0x238u;  // 00684D89 add ecx, 0x238
    W32(c.esp + 0xCu, c.esi);  // 00684D8F mov [esp+0x0C], esi
    CallAt(c, 0x00461120, 0x00684D98);  // 00684D93 call 0x00461120
    c.ecx = c.eax;  // 00684D98 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00684D9F);  // 00684D9A call 0x0011DD20
    c.ecx = c.esp + 0x4u;  // 00684D9F lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00684DA3 push ecx
    c.ecx = R32(0x921F4Cu);  // 00684DA4 mov ecx, [0x00921F4C]
    c.ecx = c.ecx + 0x19Cu;  // 00684DAA add ecx, 0x19C
    W32(c.esp + 0x10u, 0x32AA25u);  // 00684DB0 mov dword ptr [esp+0x10], 0x32AA25
    W32(c.esp + 0x8u, c.esi);  // 00684DB8 mov [esp+0x08], esi
    CallAt(c, 0x004641E0, 0x00684DC1);  // 00684DBC call 0x004641E0
    c.esi = c.eax;  // 00684DC1 mov esi, eax
    c.edx = c.esp + 0xCu;  // 00684DC3 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00684DC7 push edx
    c.eax = c.esp + 0x8u;  // 00684DC8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00684DCC push eax
    c.ecx = c.esi;  // 00684DCD mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00684DD4);  // 00684DCF call 0x0045E6D0
    c.eax = R32(c.esp + 0x4u);  // 00684DD4 mov eax, [esp+0x04]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00684DDB jnz 0x00684E0E
        c.ecx = c.esp + 0xCu;  // 00684DDD lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00684DE1 push ecx
        c.edx = c.esp + 0x8u;  // 00684DE2 lea edx, [esp+0x08]
        Push(c, c.edx);  // 00684DE6 push edx
        c.ecx = c.esi;  // 00684DE7 mov ecx, esi
        W32(c.esp + 0x14u, 0x32AA25u);  // 00684DE9 mov dword ptr [esp+0x14], 0x32AA25
        W32(c.esp + 0x18u, 0x0u);  // 00684DF1 mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x00684DFE);  // 00684DF9 call 0x004608A0
        c.eax = R32(c.eax);  // 00684DFE mov eax, [eax]
        c.ecx = R32(0x8CA6A8u);  // 00684E00 mov ecx, [0x008CA6A8]
        W32(c.eax + 0xCu, c.ecx);  // 00684E06 mov [eax+0x0C], ecx
        c.esi = Pop(c);  // 00684E09 pop esi
        c.esp = c.esp + 0x10u;  // 00684E0A add esp, 0x10
        return Ret(c);  // 00684E0D ret
    }
    c.edx = R32(0x8CA6A8u);  // 00684E0E mov edx, [0x008CA6A8]
    W32(c.eax + 0xCu, c.edx);  // 00684E14 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 00684E17 pop esi
    c.esp = c.esp + 0x10u;  // 00684E18 add esp, 0x10
    return Ret(c);  // 00684E1B ret
}

// BroLvl_troina_SetAmbientTrack (00663B50): the ambient BG_KPASS_EXT set (0x922434); the texts BG_KPASS_EXT; calls ScriptString_FromText, ScriptString_Release; the script interface's 0x922434; an SEH frame (the same code as BroLvl_kasspass_SetAmbientTrack, 0x004EDD30, of KASSPASS)
void BroLvl_troina_SetAmbientTrack(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00663B50 push 0xFFFFFFFF
    Push(c, 0x358BBAu);  // 00663B52 push 0x358BBA
    c.eax = R32(c.fs_base);  // 00663B57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00663B5D push eax
    W32(c.fs_base, c.esp);  // 00663B5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00663B65 push ecx
    Push(c, 0x82BCC0u);  // 00663B66 push 0x82BCC0
    c.ecx = c.esp + 0x4u;  // 00663B6B lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00663B74);  // 00663B6F call 0x0011EB50
    c.eax = c.esp;  // 00663B74 lea eax, [esp]
    Push(c, c.eax);  // 00663B77 push eax
    W32(c.esp + 0x10u, 0x0u);  // 00663B78 mov dword ptr [esp+0x10], 0x00
    CallAt(c, R32(0x922434u), 0x00663B86);  // 00663B80 call [0x00922434]
    c.esp = c.esp + 0x4u;  // 00663B86 add esp, 0x04
    c.ecx = c.esp;  // 00663B89 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00663B8C mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00663B99);  // 00663B94 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00663B99 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00663B9D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00663BA4 add esp, 0x10
    return Ret(c);  // 00663BA7 ret
}

// BroLvl_troina_StartShermansPathB (00663E30): calls the script interface's GScr_GetVehicleNode ("targetname", "event1_shermans_path_b"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's GScr_Vehicle_SetSpeed; sets the level object's byte +0x28; in an SEH frame, its script strings released (the same code as BroLvl_troina_StartShermansPathB, 0x00663D70, of TROINA) (the same code as BroLvl_troina_StartShermansPathB, 0x00663E30, of TROINA) (the same code as BroLvl_troina_StartShermansPathB, 0x00663E30, of TROINA)
void BroLvl_troina_StartShermansPathB(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00663E30 push 0xFFFFFFFF
    Push(c, 0x358C1Au);  // 00663E32 push 0x358C1A
    c.eax = R32(c.fs_base);  // 00663E37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00663E3D push eax
    W32(c.fs_base, c.esp);  // 00663E3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00663E45 sub esp, 0x0C
    Push(c, c.esi);  // 00663E48 push esi
    Push(c, 0x82DDA8u);  // 00663E49 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 00663E4E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00663E57);  // 00663E52 call 0x0011EB50
    Push(c, 0x8138B0u);  // 00663E57 push 0x8138B0
    c.ecx = c.esp + 0x8u;  // 00663E5C lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0x0u);  // 00663E60 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x00663E6D);  // 00663E68 call 0x0011EB50
    Push(c, 0x0u);  // 00663E6D push 0x00
    Push(c, 0x0u);  // 00663E6F push 0x00
    c.eax = c.esp + 0x10u;  // 00663E71 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00663E75 push eax
    c.ecx = c.esp + 0x10u;  // 00663E76 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00663E7A push ecx
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 00663E7B mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221D0u), 0x00663E86);  // 00663E80 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00663E86 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00663E89 lea ecx, [esp+0x04]
    W32(c.esp + 0xCu, c.eax);  // 00663E8D mov [esp+0x0C], eax
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 00663E91 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x00663E9B);  // 00663E96 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 00663E9B lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00663E9F mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00663EAC);  // 00663EA7 call 0x0011D640
    c.esi = R32(c.esp + 0x20u);  // 00663EAC mov esi, [esp+0x20]
    c.edx = c.esp + 0xCu;  // 00663EB0 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00663EB4 push edx
    Push(c, c.esi);  // 00663EB5 push esi
    CallAt(c, R32(0x92287Cu), 0x00663EBC);  // 00663EB6 call [0x0092287C]
    Push(c, c.esi);  // 00663EBC push esi
    CallAt(c, R32(0x922880u), 0x00663EC3);  // 00663EBD call [0x00922880]
    Push(c, 0x41F00000u);  // 00663EC3 push 0x41F00000
    Push(c, 0x40DB3333u);  // 00663EC8 push 0x40DB3333
    Push(c, c.esi);  // 00663ECD push esi
    CallAt(c, R32(0x922890u), 0x00663ED4);  // 00663ECE call [0x00922890]
    c.ecx = R32(c.esp + 0x28u);  // 00663ED4 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 00663ED8 add esp, 0x18
    c.esi = Pop(c);  // 00663EDB pop esi
    W32(c.fs_base, c.ecx);  // 00663EDC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00663EE3 add esp, 0x18
    return Ret(c);  // 00663EE6 ret
}

// Bro_troina_e2__trig_balcony_german_1 (00664C10): calls Scr_HashName ("troina_e2::trig_balcony_german_1"), the script interface's GScr_GetEntVar, BroLvl_troina_BalconyGerman1 (2 times) (the same code as Bro_troina_e2__trig_balcony_german_1, 0x00664BB0, of TROINA) (the same code as Bro_troina_e2__trig_balcony_german_1, 0x00664C10, of TROINA) (the same code as Bro_troina_e2__trig_balcony_german_1, 0x00664C10, of TROINA)
void Bro_troina_e2__trig_balcony_german_1(X86Context& c) {
    Push(c, c.ecx);  // 00664C10 push ecx
    c.eax = c.esp;  // 00664C11 lea eax, [esp]
    Push(c, 0x8139C4u);  // 00664C14 push 0x8139C4
    Push(c, c.eax);  // 00664C19 push eax
    CallAt(c, 0x0011D890, 0x00664C1F);  // 00664C1A call 0x0011D890
    c.eax = R32(c.eax);  // 00664C1F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 00664C21 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 00664C25 push eax
    Push(c, 0xE2A210CFu);  // 00664C26 push 0xE2A210CF
    Push(c, c.ecx);  // 00664C2B push ecx
    CallAt(c, R32(0x9221C0u), 0x00664C32);  // 00664C2C call [0x009221C0]
    c.eax = R32(0x921F4Cu);  // 00664C32 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x14u;  // 00664C37 add esp, 0x14
    if (c.eax != 0) {  // 00664C3C jz 0x00664C52
        c.edx = R32(c.eax + 0x4u);  // 00664C3E mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 00664C41 add eax, 0x04
        Push(c, c.ecx);  // 00664C44 push ecx
        c.ecx = c.esp;  // 00664C45 mov ecx, esp
        W32(c.ecx, c.edx);  // 00664C47 mov [ecx], edx
        CallAt(c, 0x006649A0, 0x00664C4E);  // 00664C49 call 0x006649A0
        c.esp = c.esp + 0x8u;  // 00664C4E add esp, 0x08
        return Ret(c);  // 00664C51 ret
    }
    c.eax = 0u;  // 00664C52 xor eax, eax
    c.edx = R32(c.eax);  // 00664C54 mov edx, [eax]
    Push(c, c.ecx);  // 00664C56 push ecx
    c.ecx = c.esp;  // 00664C57 mov ecx, esp
    W32(c.ecx, c.edx);  // 00664C59 mov [ecx], edx
    CallAt(c, 0x006649A0, 0x00664C60);  // 00664C5B call 0x006649A0
    c.esp = c.esp + 0x8u;  // 00664C60 add esp, 0x08
    return Ret(c);  // 00664C63 ret
}

// BroLvl_troina_NotifyFEF5FC68 (00665620): calls a tail jump to the script interface's Scr_QueueNotify (notify hash 0xA4ED1673) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x006655F0, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00665620, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00665620, of TROINA)
void BroLvl_troina_NotifyFEF5FC68(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00665620 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00665627 jz 0x0066562E
        c.eax = c.eax + 0x4u;  // 00665629 add eax, 0x04
        goto loc_00665630;  // 0066562C jmp 0x00665630
    }
    c.eax = 0u;  // 0066562E xor eax, eax
loc_00665630:
    c.eax = R32(c.eax);  // 00665630 mov eax, [eax]
    W32(c.esp + 0x8u, 0xA4ED1673u);  // 00665632 mov dword ptr [esp+0x08], 0xA4ED1673
    W32(c.esp + 0x4u, c.eax);  // 0066563A mov [esp+0x04], eax
    return Jump(c, R32(0x9221A4u));  // 0066563E jmp [0x009221A4]
}

// BroLvl_troina_NotifyFEF5FC68_665650 (00665650): calls a tail jump to the script interface's Scr_QueueNotify (notify hash 0x42540B79) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x006655F0, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00665650, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00665620, of TROINA)
void BroLvl_troina_NotifyFEF5FC68_665650(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00665650 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00665657 jz 0x0066565E
        c.eax = c.eax + 0x4u;  // 00665659 add eax, 0x04
        goto loc_00665660;  // 0066565C jmp 0x00665660
    }
    c.eax = 0u;  // 0066565E xor eax, eax
loc_00665660:
    c.eax = R32(c.eax);  // 00665660 mov eax, [eax]
    W32(c.esp + 0x8u, 0x42540B79u);  // 00665662 mov dword ptr [esp+0x08], 0x42540B79
    W32(c.esp + 0x4u, c.eax);  // 0066566A mov [esp+0x04], eax
    return Jump(c, R32(0x9221A4u));  // 0066566E jmp [0x009221A4]
}

// BroLvl_troina_NotifyFEF5FC68_665680 (00665680): calls a tail jump to the script interface's Scr_QueueNotify (notify hash 0xB3C86372) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x006655F0, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00665680, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00665620, of TROINA)
void BroLvl_troina_NotifyFEF5FC68_665680(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00665680 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00665687 jz 0x0066568E
        c.eax = c.eax + 0x4u;  // 00665689 add eax, 0x04
        goto loc_00665690;  // 0066568C jmp 0x00665690
    }
    c.eax = 0u;  // 0066568E xor eax, eax
loc_00665690:
    c.eax = R32(c.eax);  // 00665690 mov eax, [eax]
    W32(c.esp + 0x8u, 0xB3C86372u);  // 00665692 mov dword ptr [esp+0x08], 0xB3C86372
    W32(c.esp + 0x4u, c.eax);  // 0066569A mov [esp+0x04], eax
    return Jump(c, R32(0x9221A4u));  // 0066569E jmp [0x009221A4]
}

// BroLvl_troina_NotifyFEF5FC68_6656E0 (006656E0): calls a tail jump to the script interface's Scr_QueueNotify (notify hash 0x13F8959) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x006655F0, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x006656E0, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00665620, of TROINA)
void BroLvl_troina_NotifyFEF5FC68_6656E0(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 006656E0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006656E7 jz 0x006656EE
        c.eax = c.eax + 0x4u;  // 006656E9 add eax, 0x04
        goto loc_006656F0;  // 006656EC jmp 0x006656F0
    }
    c.eax = 0u;  // 006656EE xor eax, eax
loc_006656F0:
    c.eax = R32(c.eax);  // 006656F0 mov eax, [eax]
    W32(c.esp + 0x8u, 0x13F8959u);  // 006656F2 mov dword ptr [esp+0x08], 0x13F8959
    W32(c.esp + 0x4u, c.eax);  // 006656FA mov [esp+0x04], eax
    return Jump(c, R32(0x9221A4u));  // 006656FE jmp [0x009221A4]
}

// BroLvl_troina_NotifyFEF5FC68_665860 (00665860): calls a tail jump to the script interface's Scr_QueueNotify (notify hash 0xDFC55C92) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x006655F0, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00665860, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00665620, of TROINA)
void BroLvl_troina_NotifyFEF5FC68_665860(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00665860 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00665867 jz 0x0066586E
        c.eax = c.eax + 0x4u;  // 00665869 add eax, 0x04
        goto loc_00665870;  // 0066586C jmp 0x00665870
    }
    c.eax = 0u;  // 0066586E xor eax, eax
loc_00665870:
    c.eax = R32(c.eax);  // 00665870 mov eax, [eax]
    W32(c.esp + 0x8u, 0xDFC55C92u);  // 00665872 mov dword ptr [esp+0x08], 0xDFC55C92
    W32(c.esp + 0x4u, c.eax);  // 0066587A mov [esp+0x04], eax
    return Jump(c, R32(0x9221A4u));  // 0066587E jmp [0x009221A4]
}

// BroLvl_troina_NotifyFEF5FC68_666F30 (00666F30): calls a tail jump to the script interface's Scr_QueueNotify (notify hash 0xF7C92E70) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x006655F0, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00666F30, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00665620, of TROINA)
void BroLvl_troina_NotifyFEF5FC68_666F30(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00666F30 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00666F37 jz 0x00666F3E
        c.eax = c.eax + 0x4u;  // 00666F39 add eax, 0x04
        goto loc_00666F40;  // 00666F3C jmp 0x00666F40
    }
    c.eax = 0u;  // 00666F3E xor eax, eax
loc_00666F40:
    c.eax = R32(c.eax);  // 00666F40 mov eax, [eax]
    W32(c.esp + 0x8u, 0xF7C92E70u);  // 00666F42 mov dword ptr [esp+0x08], 0xF7C92E70
    W32(c.esp + 0x4u, c.eax);  // 00666F4A mov [esp+0x04], eax
    return Jump(c, R32(0x9221A4u));  // 00666F4E jmp [0x009221A4]
}

// BroLvl_troina_NotifyFEF5FC68_666F60 (00666F60): calls a tail jump to the script interface's Scr_QueueNotify (notify hash 0xCB80C533) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x006655F0, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00666F60, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00665620, of TROINA)
void BroLvl_troina_NotifyFEF5FC68_666F60(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00666F60 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00666F67 jz 0x00666F6E
        c.eax = c.eax + 0x4u;  // 00666F69 add eax, 0x04
        goto loc_00666F70;  // 00666F6C jmp 0x00666F70
    }
    c.eax = 0u;  // 00666F6E xor eax, eax
loc_00666F70:
    c.eax = R32(c.eax);  // 00666F70 mov eax, [eax]
    W32(c.esp + 0x8u, 0xCB80C533u);  // 00666F72 mov dword ptr [esp+0x08], 0xCB80C533
    W32(c.esp + 0x4u, c.eax);  // 00666F7A mov [esp+0x04], eax
    return Jump(c, R32(0x9221A4u));  // 00666F7E jmp [0x009221A4]
}

// BroLvl_troina_NotifyFEF5FC68_666F90 (00666F90): calls a tail jump to the script interface's Scr_QueueNotify (notify hash 0x4BA165DE) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x006655F0, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00666F90, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00665620, of TROINA)
void BroLvl_troina_NotifyFEF5FC68_666F90(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00666F90 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00666F97 jz 0x00666F9E
        c.eax = c.eax + 0x4u;  // 00666F99 add eax, 0x04
        goto loc_00666FA0;  // 00666F9C jmp 0x00666FA0
    }
    c.eax = 0u;  // 00666F9E xor eax, eax
loc_00666FA0:
    c.eax = R32(c.eax);  // 00666FA0 mov eax, [eax]
    W32(c.esp + 0x8u, 0x4BA165DEu);  // 00666FA2 mov dword ptr [esp+0x08], 0x4BA165DE
    W32(c.esp + 0x4u, c.eax);  // 00666FAA mov [esp+0x04], eax
    return Jump(c, R32(0x9221A4u));  // 00666FAE jmp [0x009221A4]
}

// BroLvl_troina_NotifyFEF5FC68_666FF0 (00666FF0): calls a tail jump to the script interface's Scr_QueueNotify (notify hash 0x6382E6D1) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x006655F0, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00666FF0, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00665620, of TROINA)
void BroLvl_troina_NotifyFEF5FC68_666FF0(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00666FF0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00666FF7 jz 0x00666FFE
        c.eax = c.eax + 0x4u;  // 00666FF9 add eax, 0x04
        goto loc_00667000;  // 00666FFC jmp 0x00667000
    }
    c.eax = 0u;  // 00666FFE xor eax, eax
loc_00667000:
    c.eax = R32(c.eax);  // 00667000 mov eax, [eax]
    W32(c.esp + 0x8u, 0x6382E6D1u);  // 00667002 mov dword ptr [esp+0x08], 0x6382E6D1
    W32(c.esp + 0x4u, c.eax);  // 0066700A mov [esp+0x04], eax
    return Jump(c, R32(0x9221A4u));  // 0066700E jmp [0x009221A4]
}

// BroLvl_troina_NotifyFEF5FC68_667020 (00667020): calls a tail jump to the script interface's Scr_QueueNotify (notify hash 0x62A1800A) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x006655F0, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00667020, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00665620, of TROINA)
void BroLvl_troina_NotifyFEF5FC68_667020(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00667020 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00667027 jz 0x0066702E
        c.eax = c.eax + 0x4u;  // 00667029 add eax, 0x04
        goto loc_00667030;  // 0066702C jmp 0x00667030
    }
    c.eax = 0u;  // 0066702E xor eax, eax
loc_00667030:
    c.eax = R32(c.eax);  // 00667030 mov eax, [eax]
    W32(c.esp + 0x8u, 0x62A1800Au);  // 00667032 mov dword ptr [esp+0x08], 0x62A1800A
    W32(c.esp + 0x4u, c.eax);  // 0066703A mov [esp+0x04], eax
    return Jump(c, R32(0x9221A4u));  // 0066703E jmp [0x009221A4]
}

// BroLvl_troina_NotifyFEF5FC68_667050 (00667050): calls a tail jump to the script interface's Scr_QueueNotify (notify hash 0x9B829F34) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x006655F0, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00667050, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00665620, of TROINA)
void BroLvl_troina_NotifyFEF5FC68_667050(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00667050 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00667057 jz 0x0066705E
        c.eax = c.eax + 0x4u;  // 00667059 add eax, 0x04
        goto loc_00667060;  // 0066705C jmp 0x00667060
    }
    c.eax = 0u;  // 0066705E xor eax, eax
loc_00667060:
    c.eax = R32(c.eax);  // 00667060 mov eax, [eax]
    W32(c.esp + 0x8u, 0x9B829F34u);  // 00667062 mov dword ptr [esp+0x08], 0x9B829F34
    W32(c.esp + 0x4u, c.eax);  // 0066706A mov [esp+0x04], eax
    return Jump(c, R32(0x9221A4u));  // 0066706E jmp [0x009221A4]
}

// BroLvl_troina_NotifyFEF5FC68_667080 (00667080): calls a tail jump to the script interface's Scr_QueueNotify (notify hash 0x96CCF7B5) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x006655F0, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00667080, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00665620, of TROINA)
void BroLvl_troina_NotifyFEF5FC68_667080(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00667080 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00667087 jz 0x0066708E
        c.eax = c.eax + 0x4u;  // 00667089 add eax, 0x04
        goto loc_00667090;  // 0066708C jmp 0x00667090
    }
    c.eax = 0u;  // 0066708E xor eax, eax
loc_00667090:
    c.eax = R32(c.eax);  // 00667090 mov eax, [eax]
    W32(c.esp + 0x8u, 0x96CCF7B5u);  // 00667092 mov dword ptr [esp+0x08], 0x96CCF7B5
    W32(c.esp + 0x4u, c.eax);  // 0066709A mov [esp+0x04], eax
    return Jump(c, R32(0x9221A4u));  // 0066709E jmp [0x009221A4]
}

// BroLvl_troina_NotifyFEF5FC68_6670E0 (006670E0): calls a tail jump to the script interface's Scr_QueueNotify (notify hash 0x31E6C356) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x006655F0, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x006670E0, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00665620, of TROINA)
void BroLvl_troina_NotifyFEF5FC68_6670E0(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 006670E0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006670E7 jz 0x006670EE
        c.eax = c.eax + 0x4u;  // 006670E9 add eax, 0x04
        goto loc_006670F0;  // 006670EC jmp 0x006670F0
    }
    c.eax = 0u;  // 006670EE xor eax, eax
loc_006670F0:
    c.eax = R32(c.eax);  // 006670F0 mov eax, [eax]
    W32(c.esp + 0x8u, 0x31E6C356u);  // 006670F2 mov dword ptr [esp+0x08], 0x31E6C356
    W32(c.esp + 0x4u, c.eax);  // 006670FA mov [esp+0x04], eax
    return Jump(c, R32(0x9221A4u));  // 006670FE jmp [0x009221A4]
}

// BroLvl_troina_NotifyFEF5FC68_667110 (00667110): calls a tail jump to the script interface's Scr_QueueNotify (notify hash 0x600CC19B) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x006655F0, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00667110, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00665620, of TROINA)
void BroLvl_troina_NotifyFEF5FC68_667110(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00667110 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00667117 jz 0x0066711E
        c.eax = c.eax + 0x4u;  // 00667119 add eax, 0x04
        goto loc_00667120;  // 0066711C jmp 0x00667120
    }
    c.eax = 0u;  // 0066711E xor eax, eax
loc_00667120:
    c.eax = R32(c.eax);  // 00667120 mov eax, [eax]
    W32(c.esp + 0x8u, 0x600CC19Bu);  // 00667122 mov dword ptr [esp+0x08], 0x600CC19B
    W32(c.esp + 0x4u, c.eax);  // 0066712A mov [esp+0x04], eax
    return Jump(c, R32(0x9221A4u));  // 0066712E jmp [0x009221A4]
}

// BroLvl_troina_NotifyFEF5FC68_667680 (00667680): calls a tail jump to the script interface's Scr_QueueNotify (notify hash 0xA3829DE1) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x006655F0, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00667680, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00665620, of TROINA)
void BroLvl_troina_NotifyFEF5FC68_667680(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00667680 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00667687 jz 0x0066768E
        c.eax = c.eax + 0x4u;  // 00667689 add eax, 0x04
        goto loc_00667690;  // 0066768C jmp 0x00667690
    }
    c.eax = 0u;  // 0066768E xor eax, eax
loc_00667690:
    c.eax = R32(c.eax);  // 00667690 mov eax, [eax]
    W32(c.esp + 0x8u, 0xA3829DE1u);  // 00667692 mov dword ptr [esp+0x08], 0xA3829DE1
    W32(c.esp + 0x4u, c.eax);  // 0066769A mov [esp+0x04], eax
    return Jump(c, R32(0x9221A4u));  // 0066769E jmp [0x009221A4]
}

// BroLvl_troina_NotifyFEF5FC68_6676B0 (006676B0): calls a tail jump to the script interface's Scr_QueueNotify (notify hash 0x69620C4E) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x006655F0, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x006676B0, of TROINA) (the same code as BroLvl_troina_NotifyFEF5FC68, 0x00665620, of TROINA)
void BroLvl_troina_NotifyFEF5FC68_6676B0(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 006676B0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 006676B7 jz 0x006676BE
        c.eax = c.eax + 0x4u;  // 006676B9 add eax, 0x04
        goto loc_006676C0;  // 006676BC jmp 0x006676C0
    }
    c.eax = 0u;  // 006676BE xor eax, eax
loc_006676C0:
    c.eax = R32(c.eax);  // 006676C0 mov eax, [eax]
    W32(c.esp + 0x8u, 0x69620C4Eu);  // 006676C2 mov dword ptr [esp+0x08], 0x69620C4E
    W32(c.esp + 0x4u, c.eax);  // 006676CA mov [esp+0x04], eax
    return Jump(c, R32(0x9221A4u));  // 006676CE jmp [0x009221A4]
}

// BroLvl_troina_MuzzleFlashShot (00668A90): random checks (0x922188), the fx at tag_flash (0x92261C) and a shot from the tag's position (0x922B20, 0x922414, 0x922268); the texts tag_flash; calls ScriptString_FromText, ScriptString_Release, ScriptString_FromRep; the script interface's 0x922188, 0x92261C, 0x922B20, 0x922414, 0x922268; an SEH frame (the same code as BroLvl_tunisia_MuzzleFlashShot, 0x004B69F0, of TUNISIA)
void BroLvl_troina_MuzzleFlashShot(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 00668A90 push 0xFFFFFFFF
    Push(c, 0x359104u);  // 00668A92 push 0x359104
    c.eax = R32(c.fs_base);  // 00668A97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00668A9D push eax
    W32(c.fs_base, c.esp);  // 00668A9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 00668AA5 sub esp, 0x60
    Push(c, c.ebx);  // 00668AA8 push ebx
    Push(c, c.esi);  // 00668AA9 push esi
    Push(c, c.edi);  // 00668AAA push edi
    c.esi = R32(c.esp + 0x80u);  // 00668AAB mov esi, [esp+0x80]
    Push(c, 0x6730AE8u);  // 00668AB2 push 0x6730AE8
    c.ebx = 0u;  // 00668AB7 xor ebx, ebx
    Push(c, c.esi);  // 00668AB9 push esi
    W32(c.esp + 0x7Cu, c.ebx);  // 00668ABA mov [esp+0x7C], ebx
    CallAt(c, R32(0x922188u), 0x00668AC4);  // 00668ABE call [0x00922188]
    Push(c, 0xA79D83C5u);  // 00668AC4 push 0xA79D83C5
    Push(c, c.esi);  // 00668AC9 push esi
    CallAt(c, R32(0x922188u), 0x00668AD0);  // 00668ACA call [0x00922188]
    LoadSS(c, 0, R32(0x922EB8u));  // 00668AD0 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x98u);  // 00668AD8 mov eax, [esp+0x98]
    c.esp = c.esp + 0x10u;  // 00668ADF add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00668AE4 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00668AEA movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00668AF0 movss [esp+0x20], xmm0
    if (ua != ub) {  // 00668AF6 jz 0x00668B3B
        c.eax = c.esp + 0x88u;  // 00668AF8 lea eax, [esp+0x88]
        Push(c, c.eax);  // 00668AFF push eax
        c.ecx = c.esp + 0x28u;  // 00668B00 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 00668B04 push ecx
        Push(c, c.esi);  // 00668B05 push esi
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00668B06 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00668B0C movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00668B12 movss [esp+0x38], xmm0
        CallAt(c, R32(0x92261Cu), 0x00668B1E);  // 00668B18 call [0x0092261C]
        c.edx = R32(c.esp + 0x30u);  // 00668B1E mov edx, [esp+0x30]
        c.eax = R32(c.esp + 0x34u);  // 00668B22 mov eax, [esp+0x34]
        c.ecx = R32(c.esp + 0x38u);  // 00668B26 mov ecx, [esp+0x38]
        c.esp = c.esp + 0xCu;  // 00668B2A add esp, 0x0C
        W32(c.esp + 0x18u, c.edx);  // 00668B2D mov [esp+0x18], edx
        W32(c.esp + 0x1Cu, c.eax);  // 00668B31 mov [esp+0x1C], eax
        W32(c.esp + 0x20u, c.ecx);  // 00668B35 mov [esp+0x20], ecx
        goto loc_00668BAD;  // 00668B39 jmp 0x00668BAD
    }
    Push(c, 0x838A28u);  // 00668B3B push 0x838A28
    c.ecx = c.esp + 0x84u;  // 00668B40 lea ecx, [esp+0x84]
    CallAt(c, 0x0011EB50, 0x00668B4C);  // 00668B47 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00668B4C movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x80u;  // 00668B54 lea edx, [esp+0x80]
    Push(c, c.edx);  // 00668B5B push edx
    c.eax = c.esp + 0x28u;  // 00668B5C lea eax, [esp+0x28]
    Push(c, c.eax);  // 00668B60 push eax
    Push(c, c.esi);  // 00668B61 push esi
    W8(c.esp + 0x80u, uint8_t(0x1u));  // 00668B62 mov byte ptr [esp+0x80], 0x01
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00668B6A movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00668B70 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00668B76 movss [esp+0x38], xmm0
    CallAt(c, R32(0x92261Cu), 0x00668B82);  // 00668B7C call [0x0092261C]
    c.ecx = R32(c.esp + 0x30u);  // 00668B82 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 00668B86 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 00668B8A mov eax, [esp+0x38]
    W32(c.esp + 0x24u, c.ecx);  // 00668B8E mov [esp+0x24], ecx
    c.esp = c.esp + 0xCu;  // 00668B92 add esp, 0x0C
    c.ecx = c.esp + 0x80u;  // 00668B95 lea ecx, [esp+0x80]
    W32(c.esp + 0x1Cu, c.edx);  // 00668B9C mov [esp+0x1C], edx
    W32(c.esp + 0x20u, c.eax);  // 00668BA0 mov [esp+0x20], eax
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 00668BA4 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x0011D640, 0x00668BAD);  // 00668BA8 call 0x0011D640
loc_00668BAD:
    LoadSS(c, 0, R32(0x922EB8u));  // 00668BAD movss xmm0, dword ptr [0x00922EB8]
    LoadSS(c, 1, R32(c.esp + 0x8Cu));  // 00668BB5 movss xmm1, dword ptr [esp+0x8C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00668BC1 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00668BC5 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00668BCB movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00668BD1 movss [esp+0x14], xmm0
    if (EvenParity(ua & ub)) goto loc_00668C01;  // 00668BD7 jp 0x00668C01
    LoadSS(c, 1, R32(c.esp + 0x90u));  // 00668BD9 movss xmm1, dword ptr [esp+0x90]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00668BE5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00668C01;  // 00668BE9 jp 0x00668C01
    LoadSS(c, 1, R32(c.esp + 0x94u));  // 00668BEB movss xmm1, dword ptr [esp+0x94]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00668BF7 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00668C93;  // 00668BFB jnp 0x00668C93
loc_00668C01:
    c.edi = R32(c.esp + 0x84u);  // 00668C01 mov edi, [esp+0x84]
    c.ecx = c.esp + 0x3Cu;  // 00668C08 lea ecx, [esp+0x3C]
    Push(c, c.edi);  // 00668C0C push edi
    Push(c, c.ecx);  // 00668C0D push ecx
    CallAt(c, R32(0x922B20u), 0x00668C14);  // 00668C0E call [0x00922B20]
    c.edx = R32(c.eax);  // 00668C14 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00668C16 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 00668C19 mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x8u);  // 00668C1D mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 00668C20 movss xmm2, dword ptr [esp+0x2C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x94u));  // 00668C26 addss xmm2, [esp+0x94]
    W32(c.esp + 0x30u, c.ecx);  // 00668C2F mov [esp+0x30], ecx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00668C33 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x98u));  // 00668C39 addss xmm1, [esp+0x98]
    W32(c.esp + 0x34u, c.edx);  // 00668C42 mov [esp+0x34], edx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00668C46 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x9Cu));  // 00668C4C addss xmm0, [esp+0x9C]
    W32(c.esp + 0x94u, c.xmm[2].u[0]);  // 00668C55 movss [esp+0x94], xmm2
    c.eax = R32(c.esp + 0x94u);  // 00668C5E mov eax, [esp+0x94]
    W32(c.esp + 0x98u, c.xmm[1].u[0]);  // 00668C65 movss [esp+0x98], xmm1
    c.ecx = R32(c.esp + 0x98u);  // 00668C6E mov ecx, [esp+0x98]
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 00668C75 movss [esp+0x9C], xmm0
    c.edx = R32(c.esp + 0x9Cu);  // 00668C7E mov edx, [esp+0x9C]
    W32(c.esp + 0x14u, c.eax);  // 00668C85 mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.ecx);  // 00668C89 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 00668C8D mov [esp+0x1C], edx
    goto loc_00668CBD;  // 00668C91 jmp 0x00668CBD
loc_00668C93:
    c.edi = R32(c.esp + 0x84u);  // 00668C93 mov edi, [esp+0x84]
    c.eax = c.esp + 0x8Cu;  // 00668C9A lea eax, [esp+0x8C]
    Push(c, c.edi);  // 00668CA1 push edi
    Push(c, c.eax);  // 00668CA2 push eax
    CallAt(c, R32(0x922B20u), 0x00668CA9);  // 00668CA3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00668CA9 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 00668CAB mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 00668CAF mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 00668CB2 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 00668CB6 mov eax, [eax+0x08]
    W32(c.esp + 0x1Cu, c.eax);  // 00668CB9 mov [esp+0x1C], eax
loc_00668CBD:
    LoadSS(c, 0, R32(0x922EB8u));  // 00668CBD movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x8u;  // 00668CC5 add esp, 0x08
    Push(c, c.ebx);  // 00668CC8 push ebx
    c.ecx = c.esp + 0x6Cu;  // 00668CC9 lea ecx, [esp+0x6C]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00668CCD movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00668CD3 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00668CD9 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.ebx);  // 00668CDF mov [esp+0x5C], ebx
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00668CE3 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00668CE9 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00668CEF movss [esp+0x68], xmm0
    CallAt(c, 0x0011D5D0, 0x00668CFA);  // 00668CF5 call 0x0011D5D0
    Push(c, c.esi);  // 00668CFA push esi
    Push(c, c.ebx);  // 00668CFB push ebx
    c.ecx = c.esp + 0x14u;  // 00668CFC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00668D00 push ecx
    c.edx = c.esp + 0x24u;  // 00668D01 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00668D05 push edx
    c.eax = c.esp + 0x58u;  // 00668D06 lea eax, [esp+0x58]
    Push(c, c.eax);  // 00668D0A push eax
    W8(c.esp + 0x88u, uint8_t(0x2u));  // 00668D0B mov byte ptr [esp+0x88], 0x02
    CallAt(c, R32(0x922414u), 0x00668D19);  // 00668D13 call [0x00922414]
    c.ecx = R32(c.esp + 0x60u);  // 00668D19 mov ecx, [esp+0x60]
    c.edx = R32(c.esp + 0x64u);  // 00668D1D mov edx, [esp+0x64]
    c.eax = R32(c.esp + 0x68u);  // 00668D21 mov eax, [esp+0x68]
    W32(c.esp + 0x44u, c.ecx);  // 00668D25 mov [esp+0x44], ecx
    c.ecx = c.esp + 0x50u;  // 00668D29 lea ecx, [esp+0x50]
    Push(c, c.edi);  // 00668D2D push edi
    Push(c, c.ecx);  // 00668D2E push ecx
    W32(c.esp + 0x50u, c.edx);  // 00668D2F mov [esp+0x50], edx
    W32(c.esp + 0x54u, c.eax);  // 00668D33 mov [esp+0x54], eax
    CallAt(c, R32(0x922B20u), 0x00668D3D);  // 00668D37 call [0x00922B20]
    c.edx = R32(c.eax);  // 00668D3D mov edx, [eax]
    W32(c.esp + 0xA8u, c.edx);  // 00668D3F mov [esp+0xA8], edx
    c.ecx = R32(c.eax + 0x4u);  // 00668D46 mov ecx, [eax+0x04]
    W32(c.esp + 0xACu, c.ecx);  // 00668D49 mov [esp+0xAC], ecx
    c.edx = R32(c.eax + 0x8u);  // 00668D50 mov edx, [eax+0x08]
    c.eax = c.esp + 0xA8u;  // 00668D53 lea eax, [esp+0xA8]
    Push(c, c.eax);  // 00668D5A push eax
    c.ecx = c.esp + 0x50u;  // 00668D5B lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00668D5F push ecx
    W32(c.esp + 0xB8u, c.edx);  // 00668D60 mov [esp+0xB8], edx
    CallAt(c, R32(0x922268u), 0x00668D6D);  // 00668D67 call [0x00922268]
    x87_push(c, double(F(0x83EBF0u)));  // 00668D6D fld [0x0083EBF0]
    c.esi = R32(c.esp + 0xA0u);  // 00668D73 mov esi, [esp+0xA0]
    c.esp = c.esp + 0x24u;  // 00668D7A add esp, 0x24
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00668D7D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00668D7F fstp st0
    c.ecx = c.esp + 0x68u;  // 00668D81 lea ecx, [esp+0x68]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 00668D85 mov byte ptr [esp+0x74], bl
    if (da > db) {  // 00668D89 jbe 0x00668D90
        W8(c.esi, uint8_t(0x1u));  // 00668D8B mov byte ptr [esi], 0x01
        goto loc_00668D92;  // 00668D8E jmp 0x00668D92
    }
    W8(c.esi, uint8_t((c.ebx & 0xFF)));  // 00668D90 mov byte ptr [esi], bl
loc_00668D92:
    CallAt(c, 0x0011D640, 0x00668D97);  // 00668D92 call 0x0011D640
    c.ecx = c.esp + 0x88u;  // 00668D97 lea ecx, [esp+0x88]
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 00668D9E mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00668DAB);  // 00668DA6 call 0x0011D640
    c.ecx = R32(c.esp + 0x6Cu);  // 00668DAB mov ecx, [esp+0x6C]
    c.edi = Pop(c);  // 00668DAF pop edi
    c.eax = c.esi;  // 00668DB0 mov eax, esi
    c.esi = Pop(c);  // 00668DB2 pop esi
    W32(c.fs_base, c.ecx);  // 00668DB3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00668DBA pop ebx
    c.esp = c.esp + 0x6Cu;  // 00668DBB add esp, 0x6C
    return Ret(c);  // 00668DBE ret
}

// LevelScript_kasserine_AnimHandles_kass_m3a1_driver_TROINA (00669B60): (key in ecx, out* in eax, value in edx) the kass_m3a1_driver anim handle table (the same code as LevelScript_kasserine_AnimHandles_kass_m3a1_driver, 0x00536F40, of KASSRINE)
void LevelScript_kasserine_AnimHandles_kass_m3a1_driver_TROINA(X86Context& c) {
    if (c.ecx <= 0xF2951618u) {  // 00669B66 jnbe 0x00669BF2
        if (c.ecx != 0xF2951618u) {  // 00669B6C jz 0x00669BD7
            if (c.ecx != 0x38B194u) {  // 00669B74 jz 0x00669BBC
                if (c.ecx != 0x6F485E11u) {  // 00669B7C jz 0x00669BA1
                    if (c.ecx != 0x7DE0D586u) goto loc_00669C02;  // 00669B84 jnz 0x00669C02
                    if (c.eax != 0) {  // 00669B88 jz 0x00669B98
                        c.ecx = R32(0x8CA690u);  // 00669B8A mov ecx, [0x008CA690]
                        W32(c.eax, c.ecx);  // 00669B90 mov [eax], ecx
                        c.eax = R32(0x8CA690u);  // 00669B92 mov eax, [0x008CA690]
                        return Ret(c);  // 00669B97 ret
                    }
                    W32(0x8CA690u, c.edx);  // 00669B98 mov [0x008CA690], edx
                    c.eax = c.edx;  // 00669B9E mov eax, edx
                    return Ret(c);  // 00669BA0 ret
                }
                if (c.eax != 0) {  // 00669BA3 jz 0x00669BB3
                    c.edx = R32(0x8CA684u);  // 00669BA5 mov edx, [0x008CA684]
                    W32(c.eax, c.edx);  // 00669BAB mov [eax], edx
                    c.eax = R32(0x8CA684u);  // 00669BAD mov eax, [0x008CA684]
                    return Ret(c);  // 00669BB2 ret
                }
                W32(0x8CA684u, c.edx);  // 00669BB3 mov [0x008CA684], edx
                c.eax = c.edx;  // 00669BB9 mov eax, edx
                return Ret(c);  // 00669BBB ret
            }
            if (c.eax != 0) {  // 00669BBE jz 0x00669BCE
                c.ecx = R32(0x8CA69Cu);  // 00669BC0 mov ecx, [0x008CA69C]
                W32(c.eax, c.ecx);  // 00669BC6 mov [eax], ecx
                c.eax = R32(0x8CA69Cu);  // 00669BC8 mov eax, [0x008CA69C]
                return Ret(c);  // 00669BCD ret
            }
            W32(0x8CA69Cu, c.edx);  // 00669BCE mov [0x008CA69C], edx
            c.eax = c.edx;  // 00669BD4 mov eax, edx
            return Ret(c);  // 00669BD6 ret
        }
        if (c.eax != 0) {  // 00669BD9 jz 0x00669BE9
            c.edx = R32(0x8CA66Cu);  // 00669BDB mov edx, [0x008CA66C]
            W32(c.eax, c.edx);  // 00669BE1 mov [eax], edx
            c.eax = R32(0x8CA66Cu);  // 00669BE3 mov eax, [0x008CA66C]
            return Ret(c);  // 00669BE8 ret
        }
        W32(0x8CA66Cu, c.edx);  // 00669BE9 mov [0x008CA66C], edx
        c.eax = c.edx;  // 00669BEF mov eax, edx
        return Ret(c);  // 00669BF1 ret
    }
    if (c.ecx == 0xF2951619u) goto loc_00669C20;  // 00669BF8 jz 0x00669C20
    if (c.ecx == 0xF295161Bu) goto loc_00669C05;  // 00669C00 jz 0x00669C05
loc_00669C02:
    c.eax = 0u;  // 00669C02 xor eax, eax
    return Ret(c);  // 00669C04 ret
loc_00669C05:
    if (c.eax != 0) {  // 00669C07 jz 0x00669C17
        c.ecx = R32(0x8CA660u);  // 00669C09 mov ecx, [0x008CA660]
        W32(c.eax, c.ecx);  // 00669C0F mov [eax], ecx
        c.eax = R32(0x8CA660u);  // 00669C11 mov eax, [0x008CA660]
        return Ret(c);  // 00669C16 ret
    }
    W32(0x8CA660u, c.edx);  // 00669C17 mov [0x008CA660], edx
    c.eax = c.edx;  // 00669C1D mov eax, edx
    return Ret(c);  // 00669C1F ret
loc_00669C20:
    if (c.eax != 0) {  // 00669C22 jz 0x00669C32
        c.edx = R32(0x8CA678u);  // 00669C24 mov edx, [0x008CA678]
        W32(c.eax, c.edx);  // 00669C2A mov [eax], edx
        c.eax = R32(0x8CA678u);  // 00669C2C mov eax, [0x008CA678]
        return Ret(c);  // 00669C31 ret
    }
    W32(0x8CA678u, c.edx);  // 00669C32 mov [0x008CA678], edx
    c.eax = c.edx;  // 00669C38 mov eax, edx
    return Ret(c);  // 00669C3A ret
}

// LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_TROINA (00669C40): (key in ecx, out* in eax, value in edx) the howitzer_m2a1 anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1, 0x004ED000, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_TROINA(X86Context& c) {
    if (c.ecx != 0x3BD74874u) {  // 00669C46 jz 0x00669C4B
        c.eax = 0u;  // 00669C48 xor eax, eax
        return Ret(c);  // 00669C4A ret
    }
    if (c.eax != 0) {  // 00669C4D jz 0x00669C5D
        c.ecx = R32(0x8CA6A8u);  // 00669C4F mov ecx, [0x008CA6A8]
        W32(c.eax, c.ecx);  // 00669C55 mov [eax], ecx
        c.eax = R32(0x8CA6A8u);  // 00669C57 mov eax, [0x008CA6A8]
        return Ret(c);  // 00669C5C ret
    }
    W32(0x8CA6A8u, c.edx);  // 00669C5D mov [0x008CA6A8], edx
    c.eax = c.edx;  // 00669C63 mov eax, edx
    return Ret(c);  // 00669C65 ret
}

// BroLvl_troina_AnimCallByNames (0066A160): (a, b) both names hashed (Scr_HashName) and passed with 0 to BroLvl_prologue_AnimCallByType; the result made a mask (-1 when it is not 0) and anded with the first hash (the same code as BroLvl_prologue_AnimCallByNames, 0x0041BA00, of PROLOGUE)
void BroLvl_troina_AnimCallByNames(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 0066A160 sub esp, 0x08
    c.eax = R32(c.esp + 0xCu);  // 0066A163 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 0066A167 push esi
    Push(c, c.eax);  // 0066A168 push eax
    c.ecx = c.esp + 0xCu;  // 0066A169 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0066A16D push ecx
    W32(c.esp + 0xCu, 0x0u);  // 0066A16E mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D890, 0x0066A17B);  // 0066A176 call 0x0011D890
    c.edx = R32(c.esp + 0x1Cu);  // 0066A17B mov edx, [esp+0x1C]
    c.esi = R32(c.eax);  // 0066A17F mov esi, [eax]
    Push(c, c.edx);  // 0066A181 push edx
    c.eax = c.esp + 0x14u;  // 0066A182 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0066A186 push eax
    CallAt(c, 0x0011D890, 0x0066A18C);  // 0066A187 call 0x0011D890
    c.eax = R32(c.eax);  // 0066A18C mov eax, [eax]
    Push(c, 0x0u);  // 0066A18E push 0x00
    c.ecx = c.esp + 0x18u;  // 0066A190 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0066A194 push ecx
    Push(c, c.eax);  // 0066A195 push eax
    Push(c, c.esi);  // 0066A196 push esi
    CallAt(c, 0x00669C70, 0x0066A19C);  // 0066A197 call 0x00669C70
    c.ecx = R32(c.esp + 0x24u);  // 0066A19C mov ecx, [esp+0x24]
    c.esp = c.esp + 0x20u;  // 0066A1A0 add esp, 0x20
    c.eax = 0u - c.eax;  // 0066A1A3 neg eax
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 0u;  // 0066A1A5 sbb eax, eax (the carry of the neg: the value was not 0)
    c.eax = c.eax & c.ecx;  // 0066A1A7 and eax, ecx
    c.esi = Pop(c);  // 0066A1A9 pop esi
    c.esp = c.esp + 0x8u;  // 0066A1AA add esp, 0x08
    return Ret(c);  // 0066A1AD ret
}

// BroLvl_troina_LocationalTraceSurface (0066A8B0): calls the script interface's GScr_LocationalTraceSurface; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_LocationalTraceSurface, 0x00611670, of PIANLUPO) (the same code as BroLvl_troina_LocationalTraceSurface, 0x0066A8B0, of TROINA) (the same code as BroLvl_troina_LocationalTraceSurface, 0x0066A8B0, of TROINA)
void BroLvl_troina_LocationalTraceSurface(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0066A8B0 push 0xFFFFFFFF
    Push(c, 0x359214u);  // 0066A8B2 push 0x359214
    c.eax = R32(c.fs_base);  // 0066A8B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066A8BD push eax
    W32(c.fs_base, c.esp);  // 0066A8BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 0066A8C5 sub esp, 0x30
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0066A8C8 movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EEACu));  // 0066A8CE addss xmm0, [0x0083EEAC]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB9Cu);  // 0066A8D6 subss xmm0, [0x0083EB9C]
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 0066A8DE movss xmm1, dword ptr [esp+0x44]
    Push(c, c.esi);  // 0066A8E4 push esi
    c.esi = 0u;  // 0066A8E5 xor esi, esi
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 0066A8E7 movss [esp+0x04], xmm1
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 0066A8ED movss xmm1, dword ptr [esp+0x4C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0066A8F3 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0066A8F9 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 0066A901 push esi
    c.ecx = c.esp + 0x34u;  // 0066A902 lea ecx, [esp+0x34]
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0066A906 movss [esp+0x0C], xmm1
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0066A90C movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0066A912 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0066A918 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.esi);  // 0066A91E mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0066A922 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0066A928 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0066A92E movss [esp+0x30], xmm0
    CallAt(c, 0x0011D5D0, 0x0066A939);  // 0066A934 call 0x0011D5D0
    c.eax = R32(0x922E84u);  // 0066A939 mov eax, [0x00922E84]
    Push(c, c.eax);  // 0066A93E push eax
    Push(c, c.esi);  // 0066A93F push esi
    c.ecx = c.esp + 0xCu;  // 0066A940 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0066A944 push ecx
    c.edx = c.esp + 0x54u;  // 0066A945 lea edx, [esp+0x54]
    Push(c, c.edx);  // 0066A949 push edx
    c.eax = c.esp + 0x20u;  // 0066A94A lea eax, [esp+0x20]
    Push(c, c.eax);  // 0066A94E push eax
    W32(c.esp + 0x50u, c.esi);  // 0066A94F mov [esp+0x50], esi
    CallAt(c, R32(0x922414u), 0x0066A959);  // 0066A953 call [0x00922414]
    c.esi = R32(c.esp + 0x58u);  // 0066A959 mov esi, [esp+0x58]
    c.edx = R32(c.esp + 0x28u);  // 0066A95D mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 0066A961 mov eax, [esp+0x2C]
    c.ecx = c.esi;  // 0066A965 mov ecx, esi
    W32(c.ecx, c.edx);  // 0066A967 mov [ecx], edx
    c.edx = R32(c.esp + 0x30u);  // 0066A969 mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 0066A96D mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 0066A970 mov [ecx+0x08], edx
    c.esp = c.esp + 0x14u;  // 0066A973 add esp, 0x14
    c.ecx = c.esp + 0x30u;  // 0066A976 lea ecx, [esp+0x30]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0066A97A mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0066A987);  // 0066A982 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 0066A987 mov ecx, [esp+0x34]
    c.eax = c.esi;  // 0066A98B mov eax, esi
    c.esi = Pop(c);  // 0066A98D pop esi
    W32(c.fs_base, c.ecx);  // 0066A98E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x3Cu;  // 0066A995 add esp, 0x3C
    return Ret(c);  // 0066A998 ret
}

// BroLvl_troina_SetKeyFieldAndNotify (0066DA60): a key table field set, 0x9221A4 and 0x9228D0 called; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x9221A4, 0x9228D0 (the same code as BroLvl_tunisia_SetKeyFieldAndNotify, 0x004BE820, of TUNISIA)
void BroLvl_troina_SetKeyFieldAndNotify(X86Context& c) {
    Push(c, c.esi);  // 0066DA60 push esi
    c.esi = R32(c.esp + 0x8u);  // 0066DA61 mov esi, [esp+0x08]
    Push(c, 0xA79D83C5u);  // 0066DA65 push 0xA79D83C5
    Push(c, c.esi);  // 0066DA6A push esi
    CallAt(c, R32(0x9221A4u), 0x0066DA71);  // 0066DA6B call [0x009221A4]
    Push(c, c.esi);  // 0066DA71 push esi
    CallAt(c, R32(0x9228D0u), 0x0066DA78);  // 0066DA72 call [0x009228D0]
    Push(c, c.esi);  // 0066DA78 push esi
    CallAt(c, 0x0011DB20, 0x0066DA7E);  // 0066DA79 call 0x0011DB20
    c.esi = c.eax;  // 0066DA7E mov esi, eax
    c.esp = c.esp + 0x10u;  // 0066DA80 add esp, 0x10
    if (c.esi == 0) {  // 0066DA85 jnz 0x0066DA8C
        c.esi = 0x922E94u;  // 0066DA87 mov esi, 0x922E94
    }
    Push(c, 0xED4F70C4u);  // 0066DA8C push 0xED4F70C4
    c.ecx = c.esi;  // 0066DA91 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0066DA98);  // 0066DA93 call 0x0011DB70
    if (c.eax == 0) {  // 0066DA9A jnz 0x0066DAB6
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0066DA9C mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x8u, uint8_t((c.eax & 0xFF)));  // 0066DAA1 mov byte ptr [esp+0x08], al
        c.ecx = R32(c.esp + 0x8u);  // 0066DAA5 mov ecx, [esp+0x08]
        Push(c, c.ecx);  // 0066DAA9 push ecx
        Push(c, 0xED4F70C4u);  // 0066DAAA push 0xED4F70C4
        c.ecx = c.esi;  // 0066DAAF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0066DAB6);  // 0066DAB1 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 0066DAB6 mov byte ptr [eax], 0x01
    c.esi = Pop(c);  // 0066DAB9 pop esi
    return Ret(c);  // 0066DABA ret
}

// BroLvl_troina_SetKeyField_BEE60 (0066E050): a piece of FUN_004bed20 (+0x140); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as BroLvl_tunisia_SetKeyField_BEE60, 0x004BEE60, of TUNISIA)
void BroLvl_troina_SetKeyField_BEE60(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0066E050 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0066E054 push esi
    Push(c, c.eax);  // 0066E055 push eax
    CallAt(c, 0x0011DB20, 0x0066E05B);  // 0066E056 call 0x0011DB20
    c.esi = c.eax;  // 0066E05B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0066E05D add esp, 0x04
    if (c.esi == 0) {  // 0066E062 jnz 0x0066E069
        c.esi = 0x922E94u;  // 0066E064 mov esi, 0x922E94
    }
    Push(c, 0x9AF3E4C4u);  // 0066E069 push 0x9AF3E4C4
    c.ecx = c.esi;  // 0066E06E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0066E075);  // 0066E070 call 0x0011DB70
    if (c.eax == 0) {  // 0066E077 jnz 0x0066E086
        Push(c, c.eax);  // 0066E079 push eax
        Push(c, 0x9AF3E4C4u);  // 0066E07A push 0x9AF3E4C4
        c.ecx = c.esi;  // 0066E07F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0066E086);  // 0066E081 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0066E086 pop esi
    return Ret(c);  // 0066E087 ret
}

// LevelScript_troina_ModuleEntry (00690340): the level module's entry: the engine's interface table (the second argument) called to register it, the script interface slots (0x922140) and the object callbacks set (Scr_SetObjectCallbacks), the level's functions stored in the table and the anim names (anim_main_*) registered (the same code as LevelScript_prologue_ModuleEntry, 0x004588D0, of PROLOGUE)
void LevelScript_troina_ModuleEntry(X86Context& c) {
    Push(c, c.esi);  // 00690340 push esi
    c.esi = R32(c.esp + 0xCu);  // 00690341 mov esi, [esp+0x0C]
    CallAt(c, R32(c.esi + 0x90u), 0x0069034B);  // 00690345 call [esi+0x90]
    c.eax = R32(c.esp + 0x8u);  // 0069034B mov eax, [esp+0x08]
    Push(c, 0x9Cu);  // 0069034F push 0x9C
    W32(c.eax, 0x922140u);  // 00690354 mov dword ptr [eax], 0x922140
    Push(c, 0xD1Cu);  // 0069035A push 0xD1C
    W8(0x922164u, uint8_t(0x0u));  // 0069035F mov byte ptr [0x00922164], 0x00
    CallAt(c, R32(c.esi), 0x00690368);  // 00690366 call [esi]
    Push(c, c.esi);  // 00690368 push esi
    W32(0x922E70u, 0x681440u);  // 00690369 mov dword ptr [0x00922E70], 0x681440
    CallAt(c, 0x0011F180, 0x00690378);  // 00690373 call 0x0011F180
    Push(c, c.esi);  // 00690378 push esi
    CallAt(c, 0x006861B0, 0x0069037E);  // 00690379 call 0x006861B0
    Push(c, 0x1DCCA0u);  // 0069037E push 0x1DCCA0
    Push(c, 0x83A884u);  // 00690383 push 0x83A884
    W32(c.esi + 0x74u, 0x662150u);  // 00690388 mov dword ptr [esi+0x74], 0x662150
    W32(c.esi + 0x58u, 0x66A130u);  // 0069038F mov dword ptr [esi+0x58], 0x66A130
    W32(c.esi + 0x5Cu, 0x662170u);  // 00690396 mov dword ptr [esi+0x5C], 0x662170
    W32(c.esi + 0x60u, 0x662180u);  // 0069039D mov dword ptr [esi+0x60], 0x662180
    W32(c.esi + 0x54u, 0x669D10u);  // 006903A4 mov dword ptr [esi+0x54], 0x669D10
    W32(c.esi + 0x68u, 0x662220u);  // 006903AB mov dword ptr [esi+0x68], 0x662220
    W32(c.esi + 0x64u, 0x662230u);  // 006903B2 mov dword ptr [esi+0x64], 0x662230
    W32(c.esi + 0x6Cu, 0x66A160u);  // 006903B9 mov dword ptr [esi+0x6C], 0x66A160
    W32(c.esi + 0x70u, 0x662160u);  // 006903C0 mov dword ptr [esi+0x70], 0x662160
    W32(c.esi + 0x88u, 0x662240u);  // 006903C7 mov dword ptr [esi+0x88], 0x662240
    W32(c.esi + 0x8Cu, 0x686BE0u);  // 006903D1 mov dword ptr [esi+0x8C], 0x686BE0
    W32(c.esi + 0x84u, 0x1ACC10u);  // 006903DB mov dword ptr [esi+0x84], 0x1ACC10
    W32(c.esi + 0x80u, 0x68B870u);  // 006903E5 mov dword ptr [esi+0x80], 0x68B870
    CallAt(c, R32(c.esi + 0x94u), 0x006903F5);  // 006903EF call [esi+0x94]
    Push(c, 0x1DD850u);  // 006903F5 push 0x1DD850
    Push(c, 0x83A870u);  // 006903FA push 0x83A870
    CallAt(c, R32(c.esi + 0x94u), 0x00690405);  // 006903FF call [esi+0x94]
    Push(c, 0x1DCCD0u);  // 00690405 push 0x1DCCD0
    Push(c, 0x83A850u);  // 0069040A push 0x83A850
    CallAt(c, R32(c.esi + 0x94u), 0x00690415);  // 0069040F call [esi+0x94]
    Push(c, 0x1DE940u);  // 00690415 push 0x1DE940
    Push(c, 0x83A834u);  // 0069041A push 0x83A834
    CallAt(c, R32(c.esi + 0x94u), 0x00690425);  // 0069041F call [esi+0x94]
    Push(c, 0x1D96D0u);  // 00690425 push 0x1D96D0
    Push(c, 0x83A818u);  // 0069042A push 0x83A818
    CallAt(c, R32(c.esi + 0x94u), 0x00690435);  // 0069042F call [esi+0x94]
    Push(c, 0x1DCCF0u);  // 00690435 push 0x1DCCF0
    Push(c, 0x83A800u);  // 0069043A push 0x83A800
    CallAt(c, R32(c.esi + 0x94u), 0x00690445);  // 0069043F call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 00690445 add esp, 0x40
    Push(c, 0x1DD870u);  // 00690448 push 0x1DD870
    Push(c, 0x83A7E8u);  // 0069044D push 0x83A7E8
    CallAt(c, R32(c.esi + 0x94u), 0x00690458);  // 00690452 call [esi+0x94]
    Push(c, 0x1DE960u);  // 00690458 push 0x1DE960
    Push(c, 0x83A7D0u);  // 0069045D push 0x83A7D0
    CallAt(c, R32(c.esi + 0x94u), 0x00690468);  // 00690462 call [esi+0x94]
    Push(c, 0x1DD890u);  // 00690468 push 0x1DD890
    Push(c, 0x83A7B8u);  // 0069046D push 0x83A7B8
    CallAt(c, R32(c.esi + 0x94u), 0x00690478);  // 00690472 call [esi+0x94]
    Push(c, 0x1DD8B0u);  // 00690478 push 0x1DD8B0
    Push(c, 0x83A7A0u);  // 0069047D push 0x83A7A0
    CallAt(c, R32(c.esi + 0x94u), 0x00690488);  // 00690482 call [esi+0x94]
    Push(c, 0x1D96F0u);  // 00690488 push 0x1D96F0
    Push(c, 0x83A784u);  // 0069048D push 0x83A784
    CallAt(c, R32(c.esi + 0x94u), 0x00690498);  // 00690492 call [esi+0x94]
    Push(c, 0x1D9710u);  // 00690498 push 0x1D9710
    Push(c, 0x83A768u);  // 0069049D push 0x83A768
    CallAt(c, R32(c.esi + 0x94u), 0x006904A8);  // 006904A2 call [esi+0x94]
    Push(c, 0x1D9730u);  // 006904A8 push 0x1D9730
    Push(c, 0x83A758u);  // 006904AD push 0x83A758
    CallAt(c, R32(c.esi + 0x94u), 0x006904B8);  // 006904B2 call [esi+0x94]
    Push(c, 0x1C79E0u);  // 006904B8 push 0x1C79E0
    Push(c, 0x83A738u);  // 006904BD push 0x83A738
    CallAt(c, R32(c.esi + 0x94u), 0x006904C8);  // 006904C2 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 006904C8 add esp, 0x40
    Push(c, 0x1CDB10u);  // 006904CB push 0x1CDB10
    Push(c, 0x83A728u);  // 006904D0 push 0x83A728
    CallAt(c, R32(c.esi + 0x94u), 0x006904DB);  // 006904D5 call [esi+0x94]
    Push(c, 0x1E3DA0u);  // 006904DB push 0x1E3DA0
    Push(c, 0x83A714u);  // 006904E0 push 0x83A714
    CallAt(c, R32(c.esi + 0x94u), 0x006904EB);  // 006904E5 call [esi+0x94]
    Push(c, 0x1E3C60u);  // 006904EB push 0x1E3C60
    Push(c, 0x83A704u);  // 006904F0 push 0x83A704
    CallAt(c, R32(c.esi + 0x94u), 0x006904FB);  // 006904F5 call [esi+0x94]
    Push(c, 0x1DCD10u);  // 006904FB push 0x1DCD10
    Push(c, 0x83A6F4u);  // 00690500 push 0x83A6F4
    CallAt(c, R32(c.esi + 0x94u), 0x0069050B);  // 00690505 call [esi+0x94]
    Push(c, 0x1CDB30u);  // 0069050B push 0x1CDB30
    Push(c, 0x83A6E0u);  // 00690510 push 0x83A6E0
    CallAt(c, R32(c.esi + 0x94u), 0x0069051B);  // 00690515 call [esi+0x94]
    Push(c, 0x1C25F0u);  // 0069051B push 0x1C25F0
    Push(c, 0x83A6C8u);  // 00690520 push 0x83A6C8
    CallAt(c, R32(c.esi + 0x94u), 0x0069052B);  // 00690525 call [esi+0x94]
    Push(c, 0x1ACAC0u);  // 0069052B push 0x1ACAC0
    Push(c, 0x83A6ACu);  // 00690530 push 0x83A6AC
    CallAt(c, R32(c.esi + 0x94u), 0x0069053B);  // 00690535 call [esi+0x94]
    Push(c, 0x1C7A00u);  // 0069053B push 0x1C7A00
    Push(c, 0x83A69Cu);  // 00690540 push 0x83A69C
    CallAt(c, R32(c.esi + 0x94u), 0x0069054B);  // 00690545 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 0069054B add esp, 0x40
    Push(c, 0x1C7A40u);  // 0069054E push 0x1C7A40
    Push(c, 0x7F8C78u);  // 00690553 push 0x7F8C78
    CallAt(c, R32(c.esi + 0x94u), 0x0069055E);  // 00690558 call [esi+0x94]
    Push(c, 0x1C7A70u);  // 0069055E push 0x1C7A70
    Push(c, 0x7F8C6Cu);  // 00690563 push 0x7F8C6C
    CallAt(c, R32(c.esi + 0x94u), 0x0069056E);  // 00690568 call [esi+0x94]
    Push(c, 0x1C2610u);  // 0069056E push 0x1C2610
    Push(c, 0x7F8C5Cu);  // 00690573 push 0x7F8C5C
    CallAt(c, R32(c.esi + 0x94u), 0x0069057E);  // 00690578 call [esi+0x94]
    Push(c, 0x1C2640u);  // 0069057E push 0x1C2640
    Push(c, 0x7F8C4Cu);  // 00690583 push 0x7F8C4C
    CallAt(c, R32(c.esi + 0x94u), 0x0069058E);  // 00690588 call [esi+0x94]
    Push(c, 0x1C7AA0u);  // 0069058E push 0x1C7AA0
    Push(c, 0x7F8C3Cu);  // 00690593 push 0x7F8C3C
    CallAt(c, R32(c.esi + 0x94u), 0x0069059E);  // 00690598 call [esi+0x94]
    Push(c, 0x1836A0u);  // 0069059E push 0x1836A0
    Push(c, 0x83A5F0u);  // 006905A3 push 0x83A5F0
    CallAt(c, R32(c.esi + 0x94u), 0x006905AE);  // 006905A8 call [esi+0x94]
    Push(c, 0x1836C0u);  // 006905AE push 0x1836C0
    Push(c, 0x83A5C0u);  // 006905B3 push 0x83A5C0
    CallAt(c, R32(c.esi + 0x94u), 0x006905BE);  // 006905B8 call [esi+0x94]
    Push(c, 0x1836E0u);  // 006905BE push 0x1836E0
    Push(c, 0x83A4FCu);  // 006905C3 push 0x83A4FC
    CallAt(c, R32(c.esi + 0x94u), 0x006905CE);  // 006905C8 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 006905CE add esp, 0x40
    Push(c, 0x1B8D80u);  // 006905D1 push 0x1B8D80
    Push(c, 0x7F8C30u);  // 006905D6 push 0x7F8C30
    CallAt(c, R32(c.esi + 0x94u), 0x006905E1);  // 006905DB call [esi+0x94]
    Push(c, 0x1B8D60u);  // 006905E1 push 0x1B8D60
    Push(c, 0x7F8C24u);  // 006905E6 push 0x7F8C24
    CallAt(c, R32(c.esi + 0x94u), 0x006905F1);  // 006905EB call [esi+0x94]
    Push(c, 0x1B8C80u);  // 006905F1 push 0x1B8C80
    Push(c, 0x7F8C18u);  // 006905F6 push 0x7F8C18
    CallAt(c, R32(c.esi + 0x94u), 0x00690601);  // 006905FB call [esi+0x94]
    Push(c, 0x1B8CA0u);  // 00690601 push 0x1B8CA0
    Push(c, 0x7F8C08u);  // 00690606 push 0x7F8C08
    CallAt(c, R32(c.esi + 0x94u), 0x00690611);  // 0069060B call [esi+0x94]
    Push(c, 0x1B8D00u);  // 00690611 push 0x1B8D00
    Push(c, 0x7F8BFCu);  // 00690616 push 0x7F8BFC
    CallAt(c, R32(c.esi + 0x94u), 0x00690621);  // 0069061B call [esi+0x94]
    Push(c, 0x1B8D00u);  // 00690621 push 0x1B8D00
    Push(c, 0x7F8BECu);  // 00690626 push 0x7F8BEC
    CallAt(c, R32(c.esi + 0x94u), 0x00690631);  // 0069062B call [esi+0x94]
    Push(c, 0x1B8D20u);  // 00690631 push 0x1B8D20
    Push(c, 0x7F8BDCu);  // 00690636 push 0x7F8BDC
    CallAt(c, R32(c.esi + 0x94u), 0x00690641);  // 0069063B call [esi+0x94]
    Push(c, 0x1B8D40u);  // 00690641 push 0x1B8D40
    Push(c, 0x7F8BC8u);  // 00690646 push 0x7F8BC8
    CallAt(c, R32(c.esi + 0x94u), 0x00690651);  // 0069064B call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 00690651 add esp, 0x40
    Push(c, 0x1B8E00u);  // 00690654 push 0x1B8E00
    Push(c, 0x7F8BBCu);  // 00690659 push 0x7F8BBC
    CallAt(c, R32(c.esi + 0x94u), 0x00690664);  // 0069065E call [esi+0x94]
    Push(c, 0x1B8C60u);  // 00690664 push 0x1B8C60
    Push(c, 0x7F8BACu);  // 00690669 push 0x7F8BAC
    CallAt(c, R32(c.esi + 0x94u), 0x00690674);  // 0069066E call [esi+0x94]
    Push(c, 0x1B8E80u);  // 00690674 push 0x1B8E80
    Push(c, 0x7F8BA0u);  // 00690679 push 0x7F8BA0
    CallAt(c, R32(c.esi + 0x94u), 0x00690684);  // 0069067E call [esi+0x94]
    Push(c, 0x1B8CC0u);  // 00690684 push 0x1B8CC0
    Push(c, 0x7F8B90u);  // 00690689 push 0x7F8B90
    CallAt(c, R32(c.esi + 0x94u), 0x00690694);  // 0069068E call [esi+0x94]
    Push(c, 0x1B8CE0u);  // 00690694 push 0x1B8CE0
    Push(c, 0x7F8B80u);  // 00690699 push 0x7F8B80
    CallAt(c, R32(c.esi + 0x94u), 0x006906A4);  // 0069069E call [esi+0x94]
    Push(c, 0x1B8DC0u);  // 006906A4 push 0x1B8DC0
    Push(c, 0x7F8B74u);  // 006906A9 push 0x7F8B74
    CallAt(c, R32(c.esi + 0x94u), 0x006906B4);  // 006906AE call [esi+0x94]
    Push(c, 0x1B8DE0u);  // 006906B4 push 0x1B8DE0
    Push(c, 0x7F8B68u);  // 006906B9 push 0x7F8B68
    CallAt(c, R32(c.esi + 0x94u), 0x006906C4);  // 006906BE call [esi+0x94]
    Push(c, 0x1B8E60u);  // 006906C4 push 0x1B8E60
    Push(c, 0x7F8B5Cu);  // 006906C9 push 0x7F8B5C
    CallAt(c, R32(c.esi + 0x94u), 0x006906D4);  // 006906CE call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 006906D4 add esp, 0x40
    Push(c, 0x1B8E20u);  // 006906D7 push 0x1B8E20
    Push(c, 0x7F8B54u);  // 006906DC push 0x7F8B54
    CallAt(c, R32(c.esi + 0x94u), 0x006906E7);  // 006906E1 call [esi+0x94]
    Push(c, 0x1B8DA0u);  // 006906E7 push 0x1B8DA0
    Push(c, 0x7F8B44u);  // 006906EC push 0x7F8B44
    CallAt(c, R32(c.esi + 0x94u), 0x006906F7);  // 006906F1 call [esi+0x94]
    Push(c, 0x1B8E40u);  // 006906F7 push 0x1B8E40
    Push(c, 0x7F8B38u);  // 006906FC push 0x7F8B38
    CallAt(c, R32(c.esi + 0x94u), 0x00690707);  // 00690701 call [esi+0x94]
    Push(c, 0x1B8EA0u);  // 00690707 push 0x1B8EA0
    Push(c, 0x7F8B2Cu);  // 0069070C push 0x7F8B2C
    CallAt(c, R32(c.esi + 0x94u), 0x00690717);  // 00690711 call [esi+0x94]
    c.esp = c.esp + 0x20u;  // 00690717 add esp, 0x20
    c.eax = 0x690200u;  // 0069071A mov eax, 0x690200
    c.esi = Pop(c);  // 0069071F pop esi
    return Ret(c);  // 00690720 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00675500) { decomp::BroLvl_troina_RunWithOneEntryArray(ctx); }
DECOMP_FUNC(00675590) { decomp::BroLvl_troina_RunWithOneEntryArray_675590(ctx); }
DECOMP_FUNC(00679E60) { decomp::BroLvl_troina_FakeTarget(ctx); }
DECOMP_FUNC(006841F0) { decomp::BroLvl_troina_FlakGunCrew(ctx); }
DECOMP_FUNC(00684470) { decomp::BroLvl_troina_FlakGunCrew_Threads(ctx); }
DECOMP_FUNC(00684C10) { decomp::BroLvl_kasserine_RegisterKey684C10_TROINA(ctx); }
DECOMP_FUNC(00684D70) { decomp::BroLvl_troina_RegisterQuad50Anims(ctx); }
DECOMP_FUNC(00663B50) { decomp::BroLvl_troina_SetAmbientTrack(ctx); }
DECOMP_FUNC(00663E30) { decomp::BroLvl_troina_StartShermansPathB(ctx); }
DECOMP_FUNC(00664C10) { decomp::Bro_troina_e2__trig_balcony_german_1(ctx); }
DECOMP_FUNC(00665620) { decomp::BroLvl_troina_NotifyFEF5FC68(ctx); }
DECOMP_FUNC(00665650) { decomp::BroLvl_troina_NotifyFEF5FC68_665650(ctx); }
DECOMP_FUNC(00665680) { decomp::BroLvl_troina_NotifyFEF5FC68_665680(ctx); }
DECOMP_FUNC(006656E0) { decomp::BroLvl_troina_NotifyFEF5FC68_6656E0(ctx); }
DECOMP_FUNC(00665860) { decomp::BroLvl_troina_NotifyFEF5FC68_665860(ctx); }
DECOMP_FUNC(00666F30) { decomp::BroLvl_troina_NotifyFEF5FC68_666F30(ctx); }
DECOMP_FUNC(00666F60) { decomp::BroLvl_troina_NotifyFEF5FC68_666F60(ctx); }
DECOMP_FUNC(00666F90) { decomp::BroLvl_troina_NotifyFEF5FC68_666F90(ctx); }
DECOMP_FUNC(00666FF0) { decomp::BroLvl_troina_NotifyFEF5FC68_666FF0(ctx); }
DECOMP_FUNC(00667020) { decomp::BroLvl_troina_NotifyFEF5FC68_667020(ctx); }
DECOMP_FUNC(00667050) { decomp::BroLvl_troina_NotifyFEF5FC68_667050(ctx); }
DECOMP_FUNC(00667080) { decomp::BroLvl_troina_NotifyFEF5FC68_667080(ctx); }
DECOMP_FUNC(006670E0) { decomp::BroLvl_troina_NotifyFEF5FC68_6670E0(ctx); }
DECOMP_FUNC(00667110) { decomp::BroLvl_troina_NotifyFEF5FC68_667110(ctx); }
DECOMP_FUNC(00667680) { decomp::BroLvl_troina_NotifyFEF5FC68_667680(ctx); }
DECOMP_FUNC(006676B0) { decomp::BroLvl_troina_NotifyFEF5FC68_6676B0(ctx); }
DECOMP_FUNC(00668A90) { decomp::BroLvl_troina_MuzzleFlashShot(ctx); }
DECOMP_FUNC(00669B60) { decomp::LevelScript_kasserine_AnimHandles_kass_m3a1_driver_TROINA(ctx); }
DECOMP_FUNC(00669C40) { decomp::LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_TROINA(ctx); }
DECOMP_FUNC(0066A160) { decomp::BroLvl_troina_AnimCallByNames(ctx); }
DECOMP_FUNC(0066A8B0) { decomp::BroLvl_troina_LocationalTraceSurface(ctx); }
DECOMP_FUNC(0066DA60) { decomp::BroLvl_troina_SetKeyFieldAndNotify(ctx); }
DECOMP_FUNC(0066E050) { decomp::BroLvl_troina_SetKeyField_BEE60(ctx); }
DECOMP_FUNC(00690340) { decomp::LevelScript_troina_ModuleEntry(ctx); }
