// script / ORAN mission section, agent 1 round 47: small oran level script functions that have no PROLOGUE twin,
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. Thread
// starters, script functor runs and constructors, level object (0x921D04) set-up and small allocations.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_oran_NextId (004663D0): (out) the counter at 0x921D24 (8 before its first use, guard bit 1 of 0x921D28) moved on by one, from 15 back to 8, and *out set to it
void BroLvl_oran_NextId(X86Context& c) {
    SetLow8(c.ecx, uint32_t(R8(0x921D28u)));  // 004663D0 mov cl, byte ptr [0x00921D28]
    c.eax = 0x1u;  // 004663D6 mov eax, 0x01
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) != 0) goto loc_004663F8;  // 004663DD jnz 0x004663F8
    W32(0x921D28u, R32(0x921D28u) | c.eax);  // 004663DF or [0x00921D28], eax
    c.ecx = 0x8u;  // 004663E5 mov ecx, 0x08
loc_004663EA:
    c.eax = R32(c.esp + 0x4u);  // 004663EA mov eax, [esp+0x04]
    c.ecx = c.ecx + 1u;  // 004663EE inc ecx
    W32(0x921D24u, c.ecx);  // 004663EF mov [0x00921D24], ecx
    W32(c.eax, c.ecx);  // 004663F5 mov [eax], ecx
    return Ret(c);  // 004663F7 ret
loc_004663F8:
    c.ecx = R32(0x921D24u);  // 004663F8 mov ecx, [0x00921D24]
    if (c.ecx != 0xFu) goto loc_004663EA;  // 00466401 jnz 0x004663EA
    c.eax = R32(c.esp + 0x4u);  // 00466403 mov eax, [esp+0x04]
    c.ecx = 0x8u;  // 00466407 mov ecx, 0x08
    W32(0x921D24u, c.ecx);  // 0046640C mov [0x00921D24], ecx
    W32(c.eax, c.ecx);  // 00466412 mov [eax], ecx
    return Ret(c);  // 00466414 ret
}

// BroLvl_oran_ReadArgs8F4 (00466420): the strings under key 0x2D36ED4E named by the text at 0x7F8C94 read into the level object's (0x921D04) list +0x8F4 (Scr_GetArgStrings); in an SEH frame, the name string released
void BroLvl_oran_ReadArgs8F4(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00466420 push 0xFFFFFFFF
    Push(c, 0x33F1EAu);  // 00466422 push 0x33F1EA
    c.eax = R32(c.fs_base);  // 00466427 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046642D push eax
    W32(c.fs_base, c.esp);  // 0046642E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00466435 push ecx
    Push(c, 0x7F8C94u);  // 00466436 push 0x7F8C94
    c.ecx = c.esp + 0x4u;  // 0046643B lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00466444);  // 0046643F call 0x0011EB50
    c.ecx = R32(0x921D04u);  // 00466444 mov ecx, [0x00921D04]
    Push(c, 0x0u);  // 0046644A push 0x00
    c.ecx = c.ecx + 0x8F4u;  // 0046644C add ecx, 0x8F4
    Push(c, c.ecx);  // 00466452 push ecx
    c.eax = 0x2D36ED4Eu;  // 00466453 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00466458 push eax
    c.edx = c.esp + 0xCu;  // 00466459 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0046645D push edx
    W32(c.esp + 0x1Cu, 0x0u);  // 0046645E mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011F5D0, 0x0046646B);  // 00466466 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0046646B add esp, 0x10
    c.ecx = c.esp;  // 0046646E lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00466471 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046647E);  // 00466479 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0046647E mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00466482 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00466489 add esp, 0x10
    return Ret(c);  // 0046648C ret
}

// BroLvl_oran_FindEnt94C (004664D0): the entity the text at 0x7F8CA8 names under 0xD786B4C (the script interface's 0x9221C4) stored at the level object's (0x921D04) +0x94C; in an SEH frame, the name string released
void BroLvl_oran_FindEnt94C(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004664D0 push 0xFFFFFFFF
    Push(c, 0x33F1FCu);  // 004664D2 push 0x33F1FC
    c.eax = R32(c.fs_base);  // 004664D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004664DD push eax
    W32(c.fs_base, c.esp);  // 004664DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004664E5 push ecx
    Push(c, 0x7F8CA8u);  // 004664E6 push 0x7F8CA8
    c.ecx = c.esp + 0x4u;  // 004664EB lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x004664F4);  // 004664EF call 0x0011EB50
    Push(c, 0x0u);  // 004664F4 push 0x00
    Push(c, 0x0u);  // 004664F6 push 0x00
    Push(c, 0x0u);  // 004664F8 push 0x00
    c.eax = c.esp + 0xCu;  // 004664FA lea eax, [esp+0x0C]
    Push(c, 0xD786B4Cu);  // 004664FE push 0xD786B4C
    Push(c, c.eax);  // 00466503 push eax
    W32(c.esp + 0x20u, 0x0u);  // 00466504 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9221C4u), 0x00466512);  // 0046650C call [0x009221C4]
    c.ecx = R32(0x921D04u);  // 00466512 mov ecx, [0x00921D04]
    W32(c.ecx + 0x94Cu, c.eax);  // 00466518 mov [ecx+0x94C], eax
    c.esp = c.esp + 0x14u;  // 0046651E add esp, 0x14
    c.ecx = c.esp;  // 00466521 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00466524 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00466531);  // 0046652C call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00466531 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00466535 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0046653C add esp, 0x10
    return Ret(c);  // 0046653F ret
}

// BroLvl_oran_Call922B94_Million (00466B60): (a) the script interface's 0x922B94 (a, 1000000)
void BroLvl_oran_Call922B94_Million(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00466B60 mov eax, [esp+0x04]
    Push(c, 0xF4240u);  // 00466B64 push 0xF4240
    Push(c, c.eax);  // 00466B69 push eax
    CallAt(c, R32(0x922B94u), 0x00466B70);  // 00466B6A call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 00466B70 add esp, 0x08
    return Ret(c);  // 00466B73 ret
}

// BroLvl_oran_UpdateAndDelete (00467060): (ent) ScrEnt_UpdateField30B1 on the entity, then the entity deleted (the script interface's 0x922540)
void BroLvl_oran_UpdateAndDelete(X86Context& c) {
    Push(c, c.esi);  // 00467060 push esi
    c.esi = R32(c.esp + 0x8u);  // 00467061 mov esi, [esp+0x08]
    Push(c, c.ecx);  // 00467065 push ecx
    c.eax = c.esp;  // 00467066 mov eax, esp
    W32(c.eax, c.esi);  // 00467068 mov [eax], esi
    CallAt(c, 0x0014B780, 0x0046706F);  // 0046706A call 0x0014B780
    Push(c, c.esi);  // 0046706F push esi
    CallAt(c, R32(0x922540u), 0x00467076);  // 00467070 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 00467076 add esp, 0x08
    c.esi = Pop(c);  // 00467079 pop esi
    return Ret(c);  // 0046707A ret
}

// BroLvl_oran_SetFieldE29137E5 (00467080): (ent, flag) the entity's field E29137E5 (ScrField_Default_E29137E5) set to 1 when the flag byte is set, else 0
void BroLvl_oran_SetFieldE29137E5(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8u)));  // 00467080 mov al, byte ptr [esp+0x08]
    Push(c, c.ecx);  // 00467084 push ecx
    ua = (c.eax & 0xFF);
    c.eax = c.esp;  // 00467087 mov eax, esp
    if (ua != 0) {  // 00467089 jz 0x0046709D
        c.ecx = R32(c.esp + 0x8u);  // 0046708B mov ecx, [esp+0x08]
        W32(c.eax, c.ecx);  // 0046708F mov [eax], ecx
        CallAt(c, 0x0012EF10, 0x00467096);  // 00467091 call 0x0012EF10
        W8(c.eax, uint8_t(0x1u));  // 00467096 mov byte ptr [eax], 0x01
        c.esp = c.esp + 0x4u;  // 00467099 add esp, 0x04
        return Ret(c);  // 0046709C ret
    }
    c.edx = R32(c.esp + 0x8u);  // 0046709D mov edx, [esp+0x08]
    W32(c.eax, c.edx);  // 004670A1 mov [eax], edx
    CallAt(c, 0x0012EF10, 0x004670A8);  // 004670A3 call 0x0012EF10
    W8(c.eax, uint8_t(0x0u));  // 004670A8 mov byte ptr [eax], 0x00
    c.esp = c.esp + 0x4u;  // 004670AB add esp, 0x04
    return Ret(c);  // 004670AE ret
}

// BroLvl_oran_Call922B94_Offset (004670B0): (a, n) when n > 0: n plus the word at 0x8C62A0 and a tail jump to the script interface's 0x922B94 (a, n); otherwise nothing
void BroLvl_oran_Call922B94_Offset(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 004670B0 mov eax, [esp+0x08]
    if (int32_t(c.eax) > 0) {  // 004670B6 jle 0x004670CA
        c.ecx = R32(0x8C62A0u);  // 004670B8 mov ecx, [0x008C62A0]
        c.ecx = c.ecx + c.eax;  // 004670BE add ecx, eax
        W32(c.esp + 0x8u, c.ecx);  // 004670C0 mov [esp+0x08], ecx
        return Jump(c, R32(0x922B94u));  // 004670C4 jmp [0x00922B94]
    }
    return Ret(c);  // 004670CA ret
}

// BroLvl_oran_ClearFlag9D1 (00467E10): the level object's (0x921D04) byte +0x9D1 cleared
void BroLvl_oran_ClearFlag9D1(X86Context& c) {
    c.eax = R32(0x921D04u);  // 00467E10 mov eax, [0x00921D04]
    W8(c.eax + 0x9D1u, uint8_t(0x0u));  // 00467E15 mov byte ptr [eax+0x9D1], 0x00
    return Ret(c);  // 00467E1C ret
}

// BroLvl_oran_EntDelete (0046BA90): (ent) a tail jump to the script interface's 0x922540 (the entity deleted)
void BroLvl_oran_EntDelete(X86Context& c) {
    return Jump(c, R32(0x922540u));  // 0046BA90 jmp [0x00922540]
}

// BroLvl_oran_PlayerAllowAll (0046CF40): (flag) the level object's (0x921D04) player (+0x7F8) given the flag's negation through the script interface's 0x922828, 0x92282C and 0x922830
void BroLvl_oran_PlayerAllowAll(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x4u)));  // 0046CF40 mov cl, byte ptr [esp+0x04]
    c.eax = R32(0x921D04u);  // 0046CF44 mov eax, [0x00921D04]
    ua = (c.ecx & 0xFF);
    c.ecx = R32(c.eax + 0x7F8u);  // 0046CF4B mov ecx, [eax+0x7F8]
    Push(c, c.ebx);  // 0046CF51 push ebx
    SetLow8(c.ebx, (ua == 0) ? 1u : 0u);  // 0046CF52 setz bl
    Push(c, c.ebx);  // 0046CF55 push ebx
    Push(c, c.ecx);  // 0046CF56 push ecx
    CallAt(c, R32(0x922828u), 0x0046CF5D);  // 0046CF57 call [0x00922828]
    c.edx = R32(0x921D04u);  // 0046CF5D mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x7F8u);  // 0046CF63 mov eax, [edx+0x7F8]
    Push(c, c.ebx);  // 0046CF69 push ebx
    Push(c, c.eax);  // 0046CF6A push eax
    CallAt(c, R32(0x92282Cu), 0x0046CF71);  // 0046CF6B call [0x0092282C]
    c.ecx = R32(0x921D04u);  // 0046CF71 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x7F8u);  // 0046CF77 mov edx, [ecx+0x7F8]
    Push(c, c.ebx);  // 0046CF7D push ebx
    Push(c, c.edx);  // 0046CF7E push edx
    CallAt(c, R32(0x922830u), 0x0046CF85);  // 0046CF7F call [0x00922830]
    c.esp = c.esp + 0x18u;  // 0046CF85 add esp, 0x18
    c.ebx = Pop(c);  // 0046CF88 pop ebx
    return Ret(c);  // 0046CF89 ret
}

// BroLvl_oran_SetFieldEDC6DDD3AndRun (00472820): (ent, v) when v is not -1: the entity's field EDC6DDD3 (ScrField_Default_EDC6DDD3) set to v and a thread of 0x46E850 on the entity (Scr_AddThreadImport)
void BroLvl_oran_SetFieldEDC6DDD3AndRun(X86Context& c) {
    Push(c, c.esi);  // 00472820 push esi
    Push(c, c.edi);  // 00472821 push edi
    c.edi = R32(c.esp + 0x10u);  // 00472822 mov edi, [esp+0x10]
    if (c.edi != 0xFFFFFFFFu) {  // 00472829 jz 0x00472854
        c.esi = R32(c.esp + 0xCu);  // 0047282B mov esi, [esp+0x0C]
        Push(c, c.ecx);  // 0047282F push ecx
        c.eax = c.esp;  // 00472830 mov eax, esp
        W32(c.eax, c.esi);  // 00472832 mov [eax], esi
        CallAt(c, 0x0012C270, 0x00472839);  // 00472834 call 0x0012C270
        W32(c.eax, c.edi);  // 00472839 mov [eax], edi
        c.eax = c.esp;  // 0047283B mov eax, esp
        Push(c, 0x46E850u);  // 0047283D push 0x46E850
        Push(c, 0x0u);  // 00472842 push 0x00
        Push(c, 0x0u);  // 00472844 push 0x00
        Push(c, 0x0u);  // 00472846 push 0x00
        Push(c, 0x0u);  // 00472848 push 0x00
        W32(c.eax, c.esi);  // 0047284A mov [eax], esi
        CallAt(c, 0x0011A910, 0x00472851);  // 0047284C call 0x0011A910
        c.esp = c.esp + 0x18u;  // 00472851 add esp, 0x18
    }
    c.edi = Pop(c);  // 00472854 pop edi
    c.esi = Pop(c);  // 00472855 pop esi
    return Ret(c);  // 00472856 ret
}

// BroLvl_oran_SetKeyE3889522 (00472940): (key, flag) the key table 0x11DB20 finds for key (or the default table 0x922E94): its entry E3889522 (ScriptKeyTable_Find, added by KeyTable_Set with the byte at 0x922ED0 when missing) set to the flag byte
void BroLvl_oran_SetKeyE3889522(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00472940 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00472944 push esi
    Push(c, c.eax);  // 00472945 push eax
    CallAt(c, 0x0011DB20, 0x0047294B);  // 00472946 call 0x0011DB20
    c.esi = c.eax;  // 0047294B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0047294D add esp, 0x04
    if (c.esi == 0) {  // 00472952 jnz 0x00472959
        c.esi = 0x922E94u;  // 00472954 mov esi, 0x922E94
    }
    Push(c, 0xE3889522u);  // 00472959 push 0xE3889522
    c.ecx = c.esi;  // 0047295E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00472965);  // 00472960 call 0x0011DB70
    if (c.eax == 0) {  // 00472967 jnz 0x0047298C
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00472969 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x8u, uint8_t((c.ecx & 0xFF)));  // 0047296F mov byte ptr [esp+0x08], cl
        c.edx = R32(c.esp + 0x8u);  // 00472973 mov edx, [esp+0x08]
        Push(c, c.edx);  // 00472977 push edx
        Push(c, 0xE3889522u);  // 00472978 push 0xE3889522
        c.ecx = c.esi;  // 0047297D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00472984);  // 0047297F call 0x0011EA10
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0xCu)));  // 00472984 mov cl, byte ptr [esp+0x0C]
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00472988 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0047298A pop esi
        return Ret(c);  // 0047298B ret
    }
    SetLow8(c.edx, uint32_t(R8(c.esp + 0xCu)));  // 0047298C mov dl, byte ptr [esp+0x0C]
    W8(c.eax, uint8_t((c.edx & 0xFF)));  // 00472990 mov byte ptr [eax], dl
    c.esi = Pop(c);  // 00472992 pop esi
    return Ret(c);  // 00472993 ret
}

// BroLvl_oran_Call474B30 (0047DC10): (name string by value, a, b, c) 0x474B30 (a copy of the name, a, b, c, 100); in an SEH frame, the name released
void BroLvl_oran_Call474B30(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0047DC10 push 0xFFFFFFFF
    Push(c, 0x340988u);  // 0047DC12 push 0x340988
    c.eax = R32(c.fs_base);  // 0047DC17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047DC1D push eax
    W32(c.fs_base, c.esp);  // 0047DC1E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0047DC25 push ecx
    c.edx = R32(c.esp + 0x18u);  // 0047DC26 mov edx, [esp+0x18]
    Push(c, c.ecx);  // 0047DC2A push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0047DC2B mov ecx, [esp+0x20]
    c.eax = c.esp;  // 0047DC2F mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 0047DC31 mov [esp+0x04], esp
    W32(c.eax, 0x64u);  // 0047DC35 mov dword ptr [eax], 0x64
    c.eax = R32(c.esp + 0x24u);  // 0047DC3B mov eax, [esp+0x24]
    Push(c, c.eax);  // 0047DC3F push eax
    Push(c, c.ecx);  // 0047DC40 push ecx
    Push(c, c.edx);  // 0047DC41 push edx
    Push(c, c.ecx);  // 0047DC42 push ecx
    c.eax = c.esp + 0x28u;  // 0047DC43 lea eax, [esp+0x28]
    c.ecx = c.esp;  // 0047DC47 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0047DC49 mov [esp+0x34], esp
    Push(c, c.eax);  // 0047DC4D push eax
    W32(c.esp + 0x24u, 0x0u);  // 0047DC4E mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x0047DC5B);  // 0047DC56 call 0x0011D5E0
    CallAt(c, 0x00474B30, 0x0047DC60);  // 0047DC5B call 0x00474B30
    c.esp = c.esp + 0x14u;  // 0047DC60 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0047DC63 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0047DC67 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047DC74);  // 0047DC6F call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0047DC74 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0047DC78 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0047DC7F add esp, 0x10
    return Ret(c);  // 0047DC82 ret
}

// BroLvl_oran_Call47ACE0_1to5 (00481B50): (a) 0x47ACE0 (a, i) for i from 1 to 5
void BroLvl_oran_Call47ACE0_1to5(X86Context& c) {
    Push(c, c.esi);  // 00481B50 push esi
    Push(c, c.edi);  // 00481B51 push edi
    c.edi = R32(c.esp + 0xCu);  // 00481B52 mov edi, [esp+0x0C]
    c.esi = 0x1u;  // 00481B56 mov esi, 0x01
    goto loc_00481B60;  // 00481B5B jmp 0x00481B60
loc_00481B60:
    Push(c, c.esi);  // 00481B60 push esi
    Push(c, c.ecx);  // 00481B61 push ecx
    c.eax = c.esp;  // 00481B62 mov eax, esp
    W32(c.eax, c.edi);  // 00481B64 mov [eax], edi
    CallAt(c, 0x0047ACE0, 0x00481B6B);  // 00481B66 call 0x0047ACE0
    c.esp = c.esp + 0x8u;  // 00481B6B add esp, 0x08
    c.esi = c.esi + 1u;  // 00481B6E inc esi
    if (int32_t(c.esi) <= int32_t(0x5u)) goto loc_00481B60;  // 00481B72 jle 0x00481B60
    c.edi = Pop(c);  // 00481B74 pop edi
    c.esi = Pop(c);  // 00481B75 pop esi
    return Ret(c);  // 00481B76 ret
}

// BroLvl_oran_Call47C050_Default (00481DC0): (a) 0x47C050 (a, a copy of the string at 0x922E90 (ScriptString_Copy), the float at 0x922EAC)
void BroLvl_oran_Call47C050_Default(X86Context& c) {
    Push(c, c.ecx);  // 00481DC0 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 00481DC1 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp, c.xmm[0].u[0]);  // 00481DC9 movss [esp], xmm0
    c.eax = R32(c.esp);  // 00481DCE mov eax, [esp]
    Push(c, c.eax);  // 00481DD1 push eax
    Push(c, c.ecx);  // 00481DD2 push ecx
    c.ecx = c.esp;  // 00481DD3 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00481DD5 mov [esp+0x08], esp
    Push(c, 0x922E90u);  // 00481DD9 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00481DE3);  // 00481DDE call 0x0011D5E0
    c.ecx = R32(c.esp + 0x10u);  // 00481DE3 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 00481DE7 push ecx
    CallAt(c, 0x0047C050, 0x00481DED);  // 00481DE8 call 0x0047C050
    c.esp = c.esp + 0x10u;  // 00481DED add esp, 0x10
    return Ret(c);  // 00481DF0 ret
}

// BroLvl_oran_Call47C050_Str (00481E00): (a, name string by value) 0x47C050 (a, a copy of the name, the float at 0x922EAC); in an SEH frame, the name released
void BroLvl_oran_Call47C050_Str(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00481E00 push 0xFFFFFFFF
    Push(c, 0x340CB4u);  // 00481E02 push 0x340CB4
    c.eax = R32(c.fs_base);  // 00481E07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00481E0D push eax
    W32(c.fs_base, c.esp);  // 00481E0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00481E15 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 00481E16 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp, c.xmm[0].u[0]);  // 00481E1E movss [esp], xmm0
    c.eax = R32(c.esp);  // 00481E23 mov eax, [esp]
    Push(c, c.eax);  // 00481E26 push eax
    Push(c, c.ecx);  // 00481E27 push ecx
    c.edx = c.esp + 0x20u;  // 00481E28 lea edx, [esp+0x20]
    c.ecx = c.esp;  // 00481E2C mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00481E2E mov [esp+0x08], esp
    Push(c, c.edx);  // 00481E32 push edx
    W32(c.esp + 0x18u, 0x0u);  // 00481E33 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x00481E40);  // 00481E3B call 0x0011D5E0
    c.eax = R32(c.esp + 0x1Cu);  // 00481E40 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 00481E44 push eax
    CallAt(c, 0x0047C050, 0x00481E4A);  // 00481E45 call 0x0047C050
    c.esp = c.esp + 0xCu;  // 00481E4A add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 00481E4D lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00481E51 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00481E5E);  // 00481E59 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00481E5E mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00481E62 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00481E69 add esp, 0x10
    return Ret(c);  // 00481E6C ret
}

// BroLvl_oran_Call47CFE0 (00482000): (name string by value, a) 0x47CFE0 (a copy of the name, a, the float at 0x83EB90); in an SEH frame, the name released
void BroLvl_oran_Call47CFE0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00482000 push 0xFFFFFFFF
    Push(c, 0x340CE8u);  // 00482002 push 0x340CE8
    c.eax = R32(c.fs_base);  // 00482007 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048200D push eax
    W32(c.fs_base, c.esp);  // 0048200E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00482015 push ecx
    LoadSS(c, 0, R32(0x83EB90u));  // 00482016 movss xmm0, dword ptr [0x0083EB90]
    Push(c, c.ecx);  // 0048201E push ecx
    c.eax = c.esp;  // 0048201F mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 00482021 mov [esp+0x04], esp
    W32(c.eax, c.xmm[0].u[0]);  // 00482025 movss [eax], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 00482029 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 0048202D push eax
    Push(c, c.ecx);  // 0048202E push ecx
    c.edx = c.esp + 0x20u;  // 0048202F lea edx, [esp+0x20]
    c.ecx = c.esp;  // 00482033 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00482035 mov [esp+0x24], esp
    Push(c, c.edx);  // 00482039 push edx
    W32(c.esp + 0x1Cu, 0x0u);  // 0048203A mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D5E0, 0x00482047);  // 00482042 call 0x0011D5E0
    CallAt(c, 0x0047CFE0, 0x0048204C);  // 00482047 call 0x0047CFE0
    c.esp = c.esp + 0xCu;  // 0048204C add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 0048204F lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00482053 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00482060);  // 0048205B call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00482060 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00482064 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0048206B add esp, 0x10
    return Ret(c);  // 0048206E ret
}

// BroLvl_oran_Call47D070 (00482070): (name string by value) 0x47D070 (a copy of the name, the float at 0x83EB90); in an SEH frame, the name released
void BroLvl_oran_Call47D070(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00482070 push 0xFFFFFFFF
    Push(c, 0x340CFAu);  // 00482072 push 0x340CFA
    c.eax = R32(c.fs_base);  // 00482077 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048207D push eax
    W32(c.fs_base, c.esp);  // 0048207E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00482085 push ecx
    LoadSS(c, 0, R32(0x83EB90u));  // 00482086 movss xmm0, dword ptr [0x0083EB90]
    Push(c, c.ecx);  // 0048208E push ecx
    c.eax = c.esp;  // 0048208F mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 00482091 mov [esp+0x04], esp
    Push(c, c.ecx);  // 00482095 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 00482096 movss [eax], xmm0
    c.eax = c.esp + 0x1Cu;  // 0048209A lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 0048209E mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004820A0 mov [esp+0x08], esp
    Push(c, c.eax);  // 004820A4 push eax
    W32(c.esp + 0x18u, 0x0u);  // 004820A5 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x004820B2);  // 004820AD call 0x0011D5E0
    CallAt(c, 0x0047D070, 0x004820B7);  // 004820B2 call 0x0047D070
    c.esp = c.esp + 0x8u;  // 004820B7 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004820BA lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 004820BE mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004820CB);  // 004820C6 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 004820CB mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004820CF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004820D6 add esp, 0x10
    return Ret(c);  // 004820D9 ret
}

// BroLvl_oran_StartThread47D170 (00483440): (ent, a, b, c) a thread of 0x47D170 started on ent with a, b, c, the word at 0x922EB4 and false (the function at 0x4B0730)
void BroLvl_oran_StartThread47D170(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00483440 sub esp, 0x08
    c.eax = R32(0x922EB4u);  // 00483443 mov eax, [0x00922EB4]
    c.ecx = c.esp + 0x3u;  // 00483448 lea ecx, [esp+0x03]
    Push(c, c.ecx);  // 0048344C push ecx
    W32(c.esp + 0x8u, c.eax);  // 0048344D mov [esp+0x08], eax
    c.edx = c.esp + 0x8u;  // 00483451 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00483455 push edx
    c.eax = c.esp + 0x20u;  // 00483456 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0048345A push eax
    c.ecx = c.esp + 0x20u;  // 0048345B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0048345F push ecx
    c.edx = c.esp + 0x20u;  // 00483460 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00483464 push edx
    Push(c, c.ecx);  // 00483465 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 00483466 mov ecx, [esp+0x24]
    c.eax = c.esp;  // 0048346A mov eax, esp
    Push(c, 0x47D170u);  // 0048346C push 0x47D170
    Push(c, 0x0u);  // 00483471 push 0x00
    Push(c, 0x0u);  // 00483473 push 0x00
    Push(c, 0x0u);  // 00483475 push 0x00
    Push(c, 0x0u);  // 00483477 push 0x00
    W8(c.esp + 0x2Fu, uint8_t(0x0u));  // 00483479 mov byte ptr [esp+0x2F], 0x00
    W32(c.eax, c.ecx);  // 0048347E mov [eax], ecx
    CallAt(c, 0x004B0730, 0x00483485);  // 00483480 call 0x004B0730
    c.esp = c.esp + 0x34u;  // 00483485 add esp, 0x34
    return Ret(c);  // 00483488 ret
}

// BroLvl_oran_StartThread483440 (00487D50): (ent, a, b, c) a thread of 0x483440 started on ent with a, b, c and the word at 0x922EB4 (the function at 0x4B06C0)
void BroLvl_oran_StartThread483440(X86Context& c) {
    Push(c, c.ecx);  // 00487D50 push ecx
    c.eax = R32(0x922EB4u);  // 00487D51 mov eax, [0x00922EB4]
    c.ecx = c.esp;  // 00487D56 lea ecx, [esp]
    Push(c, c.ecx);  // 00487D59 push ecx
    W32(c.esp + 0x4u, c.eax);  // 00487D5A mov [esp+0x04], eax
    c.edx = c.esp + 0x18u;  // 00487D5E lea edx, [esp+0x18]
    Push(c, c.edx);  // 00487D62 push edx
    c.edx = R32(c.esp + 0x10u);  // 00487D63 mov edx, [esp+0x10]
    c.eax = c.esp + 0x18u;  // 00487D67 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00487D6B push eax
    c.ecx = c.esp + 0x18u;  // 00487D6C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00487D70 push ecx
    Push(c, c.ecx);  // 00487D71 push ecx
    c.eax = c.esp;  // 00487D72 mov eax, esp
    Push(c, 0x483440u);  // 00487D74 push 0x483440
    Push(c, 0x0u);  // 00487D79 push 0x00
    Push(c, 0x0u);  // 00487D7B push 0x00
    Push(c, 0x0u);  // 00487D7D push 0x00
    Push(c, 0x0u);  // 00487D7F push 0x00
    W32(c.eax, c.edx);  // 00487D81 mov [eax], edx
    CallAt(c, 0x004B06C0, 0x00487D88);  // 00487D83 call 0x004B06C0
    c.esp = c.esp + 0x2Cu;  // 00487D88 add esp, 0x2C
    return Ret(c);  // 00487D8B ret
}

// BroLvl_oran_Call485340 (004897F0): (name string by value) 0x485340 (a copy of the string at 0x922E90, a copy of the name, false); in an SEH frame, the name released
void BroLvl_oran_Call485340(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004897F0 push 0xFFFFFFFF
    Push(c, 0x341386u);  // 004897F2 push 0x341386
    c.eax = R32(c.fs_base);  // 004897F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004897FD push eax
    W32(c.fs_base, c.esp);  // 004897FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00489805 sub esp, 0x08
    Push(c, c.ecx);  // 00489808 push ecx
    c.ecx = c.esp;  // 00489809 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0048980B mov [esp+0x04], esp
    Push(c, 0x922E90u);  // 0048980F push 0x922E90
    W32(c.esp + 0x18u, 0x0u);  // 00489814 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x00489821);  // 0048981C call 0x0011D5E0
    Push(c, c.ecx);  // 00489821 push ecx
    c.eax = c.esp + 0x20u;  // 00489822 lea eax, [esp+0x20]
    c.ecx = c.esp;  // 00489826 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00489828 mov [esp+0x0C], esp
    Push(c, c.eax);  // 0048982C push eax
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0048982D mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x00489837);  // 00489832 call 0x0011D5E0
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 00489837 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x00485340, 0x00489841);  // 0048983C call 0x00485340
    c.esp = c.esp + 0x8u;  // 00489841 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00489844 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00489848 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00489855);  // 00489850 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00489855 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00489859 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00489860 add esp, 0x14
    return Ret(c);  // 00489863 ret
}

// BroLvl_oran_StartThread487D50 (00489E80): (ent, a, b) a thread of 0x487D50 started on ent with a, b and false (Scr_StartThread_ent_i_i_b_ORAN)
void BroLvl_oran_StartThread487D50(X86Context& c) {
    Push(c, c.ecx);  // 00489E80 push ecx
    c.eax = c.esp + 0x3u;  // 00489E81 lea eax, [esp+0x03]
    Push(c, c.eax);  // 00489E85 push eax
    c.ecx = c.esp + 0x14u;  // 00489E86 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00489E8A push ecx
    c.edx = c.esp + 0x14u;  // 00489E8B lea edx, [esp+0x14]
    Push(c, c.edx);  // 00489E8F push edx
    Push(c, c.ecx);  // 00489E90 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 00489E91 mov ecx, [esp+0x18]
    c.eax = c.esp;  // 00489E95 mov eax, esp
    Push(c, 0x487D50u);  // 00489E97 push 0x487D50
    Push(c, 0x0u);  // 00489E9C push 0x00
    Push(c, 0x0u);  // 00489E9E push 0x00
    Push(c, 0x0u);  // 00489EA0 push 0x00
    Push(c, 0x0u);  // 00489EA2 push 0x00
    W8(c.esp + 0x27u, uint8_t(0x0u));  // 00489EA4 mov byte ptr [esp+0x27], 0x00
    W32(c.eax, c.ecx);  // 00489EA9 mov [eax], ecx
    CallAt(c, 0x004B0650, 0x00489EB0);  // 00489EAB call 0x004B0650
    c.esp = c.esp + 0x28u;  // 00489EB0 add esp, 0x28
    return Ret(c);  // 00489EB3 ret
}

// BroLvl_oran_Call489100_Default (0048AAC0): (a) 0x489100 (a, the byte at 0x922ED0)
void BroLvl_oran_Call489100_Default(X86Context& c) {
    c.eax = 0u;  // 0048AAC0 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0048AAC2 mov al, byte ptr [0x00922ED0]
    Push(c, c.eax);  // 0048AAC7 push eax
    Push(c, c.ecx);  // 0048AAC8 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 0048AAC9 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 0048AACD mov eax, esp
    W32(c.eax, c.ecx);  // 0048AACF mov [eax], ecx
    CallAt(c, 0x00489100, 0x0048AAD6);  // 0048AAD1 call 0x00489100
    c.esp = c.esp + 0x8u;  // 0048AAD6 add esp, 0x08
    return Ret(c);  // 0048AAD9 ret
}

// BroLvl_oran_StartThread489870 (0048AAE0): (ent, a, b) a thread of 0x489870 started on ent with a and b (Scr_StartThread_ent_ent_ent_ORAN)
void BroLvl_oran_StartThread489870(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 0048AAE0 mov edx, [esp+0x04]
    c.eax = c.esp + 0xCu;  // 0048AAE4 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0048AAE8 push eax
    c.ecx = c.esp + 0xCu;  // 0048AAE9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0048AAED push ecx
    Push(c, c.ecx);  // 0048AAEE push ecx
    c.eax = c.esp;  // 0048AAEF mov eax, esp
    Push(c, 0x489870u);  // 0048AAF1 push 0x489870
    Push(c, 0x0u);  // 0048AAF6 push 0x00
    Push(c, 0x0u);  // 0048AAF8 push 0x00
    Push(c, 0x0u);  // 0048AAFA push 0x00
    Push(c, 0x0u);  // 0048AAFC push 0x00
    W32(c.eax, c.edx);  // 0048AAFE mov [eax], edx
    CallAt(c, 0x004B0D60, 0x0048AB05);  // 0048AB00 call 0x004B0D60
    c.esp = c.esp + 0x20u;  // 0048AB05 add esp, 0x20
    return Ret(c);  // 0048AB08 ret
}

// BroLvl_oran_Call489F40_False (0048ACE0): (a) 0x489F40 (a, false)
void BroLvl_oran_Call489F40_False(X86Context& c) {
    Push(c, c.ecx);  // 0048ACE0 push ecx
    c.eax = c.esp;  // 0048ACE1 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0048ACE3 mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0x8u);  // 0048ACE6 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0048ACEA push eax
    CallAt(c, 0x00489F40, 0x0048ACF0);  // 0048ACEB call 0x00489F40
    c.esp = c.esp + 0x8u;  // 0048ACF0 add esp, 0x08
    return Ret(c);  // 0048ACF3 ret
}

// BroLvl_oran_Call48A280_False (0048AD00): (a) 0x48A280 (a, false)
void BroLvl_oran_Call48A280_False(X86Context& c) {
    Push(c, c.ecx);  // 0048AD00 push ecx
    c.eax = c.esp;  // 0048AD01 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0048AD03 mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0x8u);  // 0048AD06 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0048AD0A push eax
    CallAt(c, 0x0048A280, 0x0048AD10);  // 0048AD0B call 0x0048A280
    c.esp = c.esp + 0x8u;  // 0048AD10 add esp, 0x08
    return Ret(c);  // 0048AD13 ret
}

// BroLvl_oran_StartThread489870_Default (0048AD20): (ent, a) a thread of 0x489870 started on ent with a and the float at 0x922EAC (Scr_StartThread_ent_ent_ent_ORAN)
void BroLvl_oran_StartThread489870_Default(X86Context& c) {
    Push(c, c.ecx);  // 0048AD20 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0048AD21 mov eax, [esp+0x0C]
    LoadSS(c, 0, R32(0x922EACu));  // 0048AD25 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = c.esp;  // 0048AD2D lea ecx, [esp]
    Push(c, c.ecx);  // 0048AD30 push ecx
    c.edx = c.esp + 0x10u;  // 0048AD31 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0048AD35 push edx
    Push(c, c.ecx);  // 0048AD36 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 0048AD37 mov ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.eax);  // 0048AD3B mov [esp+0x18], eax
    c.eax = c.esp;  // 0048AD3F mov eax, esp
    Push(c, 0x489870u);  // 0048AD41 push 0x489870
    Push(c, 0x0u);  // 0048AD46 push 0x00
    Push(c, 0x0u);  // 0048AD48 push 0x00
    Push(c, 0x0u);  // 0048AD4A push 0x00
    Push(c, 0x0u);  // 0048AD4C push 0x00
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0048AD4E movss [esp+0x20], xmm0
    W32(c.eax, c.ecx);  // 0048AD54 mov [eax], ecx
    CallAt(c, 0x004B0D60, 0x0048AD5B);  // 0048AD56 call 0x004B0D60
    c.esp = c.esp + 0x24u;  // 0048AD5B add esp, 0x24
    return Ret(c);  // 0048AD5E ret
}

// BroLvl_oran_Call489F40_All (0048AD60): 0x489F40 (i, false) for each i below the count at 0x8C6228 (read again after each call)
void BroLvl_oran_Call489F40_All(X86Context& c) {
    c.eax = R32(0x8C6228u);  // 0048AD60 mov eax, [0x008C6228]
    Push(c, c.esi);  // 0048AD65 push esi
    c.esi = 0u;  // 0048AD66 xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_0048AD89;  // 0048AD6A jle 0x0048AD89
    c.esp = c.esp;  // 0048AD6C lea esp, [esp]
loc_0048AD70:
    Push(c, c.ecx);  // 0048AD70 push ecx
    c.eax = c.esp;  // 0048AD71 mov eax, esp
    Push(c, c.esi);  // 0048AD73 push esi
    W8(c.eax, uint8_t(0x0u));  // 0048AD74 mov byte ptr [eax], 0x00
    CallAt(c, 0x00489F40, 0x0048AD7C);  // 0048AD77 call 0x00489F40
    c.eax = R32(0x8C6228u);  // 0048AD7C mov eax, [0x008C6228]
    c.esp = c.esp + 0x8u;  // 0048AD81 add esp, 0x08
    c.esi = c.esi + 1u;  // 0048AD84 inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0048AD70;  // 0048AD87 jl 0x0048AD70
loc_0048AD89:
    c.esi = Pop(c);  // 0048AD89 pop esi
    return Ret(c);  // 0048AD8A ret
}

// BroLvl_oran_Call48A280_All (0048AD90): 0x48A280 (i, false) for each i below the count at 0x8C622C (read again after each call)
void BroLvl_oran_Call48A280_All(X86Context& c) {
    c.eax = R32(0x8C622Cu);  // 0048AD90 mov eax, [0x008C622C]
    Push(c, c.esi);  // 0048AD95 push esi
    c.esi = 0u;  // 0048AD96 xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_0048ADB9;  // 0048AD9A jle 0x0048ADB9
    c.esp = c.esp;  // 0048AD9C lea esp, [esp]
loc_0048ADA0:
    Push(c, c.ecx);  // 0048ADA0 push ecx
    c.eax = c.esp;  // 0048ADA1 mov eax, esp
    Push(c, c.esi);  // 0048ADA3 push esi
    W8(c.eax, uint8_t(0x0u));  // 0048ADA4 mov byte ptr [eax], 0x00
    CallAt(c, 0x0048A280, 0x0048ADAC);  // 0048ADA7 call 0x0048A280
    c.eax = R32(0x8C622Cu);  // 0048ADAC mov eax, [0x008C622C]
    c.esp = c.esp + 0x8u;  // 0048ADB1 add esp, 0x08
    c.esi = c.esi + 1u;  // 0048ADB4 inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0048ADA0;  // 0048ADB7 jl 0x0048ADA0
loc_0048ADB9:
    c.esi = Pop(c);  // 0048ADB9 pop esi
    return Ret(c);  // 0048ADBA ret
}

// BroLvl_oran_StartOnce48DFD0 (0048E590): unless the level object's (0x921D04) byte +0x9D0 is set: 0x475810 when its byte +0x994 is 0 or the byte at 0x922ED0 (then +0x994 set to 1), 0x48A650, a thread of 0x48DFD0 on the level object's entity (+4, Scr_AddThreadImport) and +0x9D0 set to 1
void BroLvl_oran_StartOnce48DFD0(X86Context& c) {
    c.eax = R32(0x921D04u);  // 0048E590 mov eax, [0x00921D04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x9D0u)));  // 0048E595 mov cl, byte ptr [eax+0x9D0]
    if ((c.ecx & 0xFF) != 0) goto loc_0048E600;  // 0048E59D jnz 0x0048E600
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x994u)));  // 0048E59F mov al, byte ptr [eax+0x994]
    if ((c.eax & 0xFF) != uint32_t(R8(0x922ED0u))) {  // 0048E5AB jz 0x0048E5B1
        if ((c.eax & 0xFF) != 0) goto loc_0048E5C2;  // 0048E5AF jnz 0x0048E5C2
    }
    CallAt(c, 0x00475810, 0x0048E5B6);  // 0048E5B1 call 0x00475810
    c.eax = R32(0x921D04u);  // 0048E5B6 mov eax, [0x00921D04]
    W8(c.eax + 0x994u, uint8_t(0x1u));  // 0048E5BB mov byte ptr [eax+0x994], 0x01
loc_0048E5C2:
    CallAt(c, 0x0048A650, 0x0048E5C7);  // 0048E5C2 call 0x0048A650
    c.eax = R32(0x921D04u);  // 0048E5C7 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0048E5CE jz 0x0048E5D5
        c.ecx = c.eax + 0x4u;  // 0048E5D0 lea ecx, [eax+0x04]
        goto loc_0048E5D7;  // 0048E5D3 jmp 0x0048E5D7
    }
    c.ecx = 0u;  // 0048E5D5 xor ecx, ecx
loc_0048E5D7:
    Push(c, c.ecx);  // 0048E5D7 push ecx
    c.ecx = R32(c.ecx);  // 0048E5D8 mov ecx, [ecx]
    c.eax = c.esp;  // 0048E5DA mov eax, esp
    Push(c, 0x48DFD0u);  // 0048E5DC push 0x48DFD0
    Push(c, 0x0u);  // 0048E5E1 push 0x00
    Push(c, 0x0u);  // 0048E5E3 push 0x00
    Push(c, 0x0u);  // 0048E5E5 push 0x00
    Push(c, 0x0u);  // 0048E5E7 push 0x00
    W32(c.eax, c.ecx);  // 0048E5E9 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0048E5F0);  // 0048E5EB call 0x0011A910
    c.edx = R32(0x921D04u);  // 0048E5F0 mov edx, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 0048E5F6 add esp, 0x18
    W8(c.edx + 0x9D0u, uint8_t(0x1u));  // 0048E5F9 mov byte ptr [edx+0x9D0], 0x01
loc_0048E600:
    return Ret(c);  // 0048E600 ret
}

// BroLvl_oran_SetEntHashAndRun (0048F580): (ent) the text at 0x7FAD2C hashed (Scr_HashName), the script interface's 0x9221C0 (ent, 0xE2A210CF, the hash), then 0x48E590
void BroLvl_oran_SetEntHashAndRun(X86Context& c) {
    Push(c, c.ecx);  // 0048F580 push ecx
    c.eax = c.esp;  // 0048F581 lea eax, [esp]
    Push(c, 0x7FAD2Cu);  // 0048F584 push 0x7FAD2C
    Push(c, c.eax);  // 0048F589 push eax
    CallAt(c, 0x0011D890, 0x0048F58F);  // 0048F58A call 0x0011D890
    c.eax = R32(c.eax);  // 0048F58F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0048F591 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0048F595 push eax
    Push(c, 0xE2A210CFu);  // 0048F596 push 0xE2A210CF
    Push(c, c.ecx);  // 0048F59B push ecx
    CallAt(c, R32(0x9221C0u), 0x0048F5A2);  // 0048F59C call [0x009221C0]
    CallAt(c, 0x0048E590, 0x0048F5A7);  // 0048F5A2 call 0x0048E590
    c.esp = c.esp + 0x18u;  // 0048F5A7 add esp, 0x18
    return Ret(c);  // 0048F5AA ret
}

// BroLvl_oran_StartThread48F5B0 (00491330): a thread of 0x48F5B0 on the level object's (0x921D04) entity (+4) (Scr_AddThreadImport)
void BroLvl_oran_StartThread48F5B0(X86Context& c) {
    c.eax = R32(0x921D04u);  // 00491330 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 00491337 jz 0x0049133E
        c.eax = c.eax + 0x4u;  // 00491339 add eax, 0x04
        goto loc_00491340;  // 0049133C jmp 0x00491340
    }
    c.eax = 0u;  // 0049133E xor eax, eax
loc_00491340:
    c.eax = R32(c.eax);  // 00491340 mov eax, [eax]
    Push(c, c.ecx);  // 00491342 push ecx
    c.ecx = c.esp;  // 00491343 mov ecx, esp
    Push(c, 0x48F5B0u);  // 00491345 push 0x48F5B0
    Push(c, 0x0u);  // 0049134A push 0x00
    Push(c, 0x0u);  // 0049134C push 0x00
    Push(c, 0x0u);  // 0049134E push 0x00
    Push(c, 0x0u);  // 00491350 push 0x00
    W32(c.ecx, c.eax);  // 00491352 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00491359);  // 00491354 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00491359 add esp, 0x18
    return Ret(c);  // 0049135C ret
}

// BroLvl_oran_StartThread4937D0 (00493860): (ent, a, b, c) a thread of 0x4937D0 started on ent with a, the floats at 0x83EDA4 and 0x83EB68, b and c (Scr_StartThread_ent_i_f_f_i_i_i_ORAN)
void BroLvl_oran_StartThread4937D0(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00493860 sub esp, 0x08
    LoadSS(c, 0, R32(0x83EDA4u));  // 00493863 movss xmm0, dword ptr [0x0083EDA4]
    c.eax = c.esp + 0x1Cu;  // 0049386B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0049386F push eax
    c.ecx = c.esp + 0x4u;  // 00493870 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00493874 push ecx
    c.edx = c.esp + 0x20u;  // 00493875 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00493879 push edx
    c.eax = c.esp + 0x10u;  // 0049387A lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049387E push eax
    c.ecx = c.esp + 0x24u;  // 0049387F lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00493883 push ecx
    c.edx = c.esp + 0x24u;  // 00493884 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00493888 push edx
    Push(c, c.ecx);  // 00493889 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 0049388A mov ecx, [esp+0x28]
    c.eax = c.esp;  // 0049388E mov eax, esp
    Push(c, 0x4937D0u);  // 00493890 push 0x4937D0
    Push(c, 0x0u);  // 00493895 push 0x00
    Push(c, 0x0u);  // 00493897 push 0x00
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00493899 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x83EB68u));  // 0049389F movss xmm0, dword ptr [0x0083EB68]
    Push(c, 0x0u);  // 004938A7 push 0x00
    Push(c, 0x0u);  // 004938A9 push 0x00
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004938AB movss [esp+0x34], xmm0
    W32(c.eax, c.ecx);  // 004938B1 mov [eax], ecx
    CallAt(c, 0x004B0540, 0x004938B8);  // 004938B3 call 0x004B0540
    c.esp = c.esp + 0x38u;  // 004938B8 add esp, 0x38
    return Ret(c);  // 004938BB ret
}

// BroLvl_oran_RunSetup49F670 (0049F670): 0x498890, 0x498F80, 0x4995B0 and 0x499BE0 called, then a tail jump to 0x49A2D0
void BroLvl_oran_RunSetup49F670(X86Context& c) {
    CallAt(c, 0x00498890, 0x0049F675);  // 0049F670 call 0x00498890
    CallAt(c, 0x00498F80, 0x0049F67A);  // 0049F675 call 0x00498F80
    CallAt(c, 0x004995B0, 0x0049F67F);  // 0049F67A call 0x004995B0
    CallAt(c, 0x00499BE0, 0x0049F684);  // 0049F67F call 0x00499BE0
    return Jump(c, 0x0049A2D0);  // 0049F684 jmp 0x0049A2D0
}

// BroLvl_oran_StartThread49B260 (0049F6F0): a thread of 0x49B260 on the level object's (0x921D04) entity (+4) (Scr_AddThreadImport)
void BroLvl_oran_StartThread49B260(X86Context& c) {
    c.eax = R32(0x921D04u);  // 0049F6F0 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0049F6F7 jz 0x0049F6FE
        c.eax = c.eax + 0x4u;  // 0049F6F9 add eax, 0x04
        goto loc_0049F700;  // 0049F6FC jmp 0x0049F700
    }
    c.eax = 0u;  // 0049F6FE xor eax, eax
loc_0049F700:
    c.eax = R32(c.eax);  // 0049F700 mov eax, [eax]
    Push(c, c.ecx);  // 0049F702 push ecx
    c.ecx = c.esp;  // 0049F703 mov ecx, esp
    Push(c, 0x49B260u);  // 0049F705 push 0x49B260
    Push(c, 0x0u);  // 0049F70A push 0x00
    Push(c, 0x0u);  // 0049F70C push 0x00
    Push(c, 0x0u);  // 0049F70E push 0x00
    Push(c, 0x0u);  // 0049F710 push 0x00
    W32(c.ecx, c.eax);  // 0049F712 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0049F719);  // 0049F714 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0049F719 add esp, 0x18
    return Ret(c);  // 0049F71C ret
}

// BroLvl_oran_RunSetupAll (004A3440): 0x4951A0, 0x495F10, 0x4960D0, 0x496290, 0x496320, 0x4963B0, 0x498390, 0x498890, 0x498F80, 0x4995B0, 0x499BE0 and 0x49A2D0 called, then a tail jump to 0x49A9C0
void BroLvl_oran_RunSetupAll(X86Context& c) {
    CallAt(c, 0x004951A0, 0x004A3445);  // 004A3440 call 0x004951A0
    CallAt(c, 0x00495F10, 0x004A344A);  // 004A3445 call 0x00495F10
    CallAt(c, 0x004960D0, 0x004A344F);  // 004A344A call 0x004960D0
    CallAt(c, 0x00496290, 0x004A3454);  // 004A344F call 0x00496290
    CallAt(c, 0x00496320, 0x004A3459);  // 004A3454 call 0x00496320
    CallAt(c, 0x004963B0, 0x004A345E);  // 004A3459 call 0x004963B0
    CallAt(c, 0x00498390, 0x004A3463);  // 004A345E call 0x00498390
    CallAt(c, 0x00498890, 0x004A3468);  // 004A3463 call 0x00498890
    CallAt(c, 0x00498F80, 0x004A346D);  // 004A3468 call 0x00498F80
    CallAt(c, 0x004995B0, 0x004A3472);  // 004A346D call 0x004995B0
    CallAt(c, 0x00499BE0, 0x004A3477);  // 004A3472 call 0x00499BE0
    CallAt(c, 0x0049A2D0, 0x004A347C);  // 004A3477 call 0x0049A2D0
    return Jump(c, 0x0049A9C0);  // 004A347C jmp 0x0049A9C0
}

// PtrArray_EraseAt_ORAN (004AFB70): (pos) thiscall on an array {data, ?, count}: unless pos is the end, the words after pos moved down one and the count lowered (ret 4)
void PtrArray_EraseAt_ORAN(X86Context& c) {
    c.eax = R32(c.ecx + 0x8u);  // 004AFB70 mov eax, [ecx+0x08]
    c.edx = R32(c.ecx);  // 004AFB73 mov edx, [ecx]
    c.edx = c.edx + c.eax * 4;  // 004AFB75 lea edx, [edx+eax*4]
    c.eax = R32(c.esp + 0x4u);  // 004AFB78 mov eax, [esp+0x04]
    if (c.eax == c.edx) goto loc_004AFB98;  // 004AFB7E jz 0x004AFB98
    c.edx = c.edx + 0xFFFFFFFCu;  // 004AFB80 add edx, 0xFFFFFFFC
    if (c.eax == c.edx) goto loc_004AFB95;  // 004AFB85 jz 0x004AFB95
    Push(c, c.esi);  // 004AFB87 push esi
loc_004AFB88:
    c.esi = R32(c.eax + 0x4u);  // 004AFB88 mov esi, [eax+0x04]
    W32(c.eax, c.esi);  // 004AFB8B mov [eax], esi
    c.eax = c.eax + 0x4u;  // 004AFB8D add eax, 0x04
    if (c.eax != c.edx) goto loc_004AFB88;  // 004AFB92 jnz 0x004AFB88
    c.esi = Pop(c);  // 004AFB94 pop esi
loc_004AFB95:
    W32(c.ecx + 0x8u, R32(c.ecx + 0x8u) - 1u);  // 004AFB95 dec [ecx+0x08]
loc_004AFB98:
    return Ret(c, 0x4);  // 004AFB98 ret 0x04
}

// AeThreadFunctor7_ent_u_ent_u_ent_u_u_Invoke_ORAN (004AFBE0): runs a script functor (entity, word, entity, word, entity, word, word): its function (+4) called with copies of its arguments (+8 .. +0x20)
void AeThreadFunctor7_ent_u_ent_u_ent_u_u_Invoke_ORAN(X86Context& c) {
    c.eax = R32(c.ecx + 0x20u);  // 004AFBE0 mov eax, [ecx+0x20]
    c.edx = R32(c.ecx + 0x1Cu);  // 004AFBE3 mov edx, [ecx+0x1C]
    Push(c, c.eax);  // 004AFBE6 push eax
    Push(c, c.edx);  // 004AFBE7 push edx
    c.edx = R32(c.ecx + 0x18u);  // 004AFBE8 mov edx, [ecx+0x18]
    Push(c, c.ecx);  // 004AFBEB push ecx
    c.eax = c.esp;  // 004AFBEC mov eax, esp
    W32(c.eax, c.edx);  // 004AFBEE mov [eax], edx
    c.eax = R32(c.ecx + 0x14u);  // 004AFBF0 mov eax, [ecx+0x14]
    c.edx = R32(c.ecx + 0x10u);  // 004AFBF3 mov edx, [ecx+0x10]
    Push(c, c.eax);  // 004AFBF6 push eax
    Push(c, c.ecx);  // 004AFBF7 push ecx
    c.eax = c.esp;  // 004AFBF8 mov eax, esp
    W32(c.eax, c.edx);  // 004AFBFA mov [eax], edx
    c.eax = R32(c.ecx + 0xCu);  // 004AFBFC mov eax, [ecx+0x0C]
    c.edx = R32(c.ecx + 0x8u);  // 004AFBFF mov edx, [ecx+0x08]
    Push(c, c.eax);  // 004AFC02 push eax
    Push(c, c.ecx);  // 004AFC03 push ecx
    c.eax = c.esp;  // 004AFC04 mov eax, esp
    W32(c.eax, c.edx);  // 004AFC06 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x004AFC0B);  // 004AFC08 call [ecx+0x04]
    c.esp = c.esp + 0x1Cu;  // 004AFC0B add esp, 0x1C
    return Ret(c);  // 004AFC0E ret
}

// AeThreadFunctor4_ent_u_str_u_ORAN_Ctor (004AFC10): constructs a script functor (entity, word, string, word): vtable 0x7F8F34, the function and arguments stored, the string copied (ScriptString_Copy) (ret 0x14)
void AeThreadFunctor4_ent_u_str_u_ORAN_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004AFC10 push 0xFFFFFFFF
    Push(c, 0x343138u);  // 004AFC12 push 0x343138
    c.eax = R32(c.fs_base);  // 004AFC17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004AFC1D push eax
    W32(c.fs_base, c.esp);  // 004AFC1E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004AFC25 push ecx
    Push(c, c.esi);  // 004AFC26 push esi
    c.esi = c.ecx;  // 004AFC27 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 004AFC29 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 004AFC2D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 004AFC31 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 004AFC35 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 004AFC38 mov eax, [esp+0x20]
    W32(c.esi, 0x7F8F34u);  // 004AFC3C mov dword ptr [esi], 0x7F8F34
    c.edx = R32(c.ecx);  // 004AFC42 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 004AFC44 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 004AFC47 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 004AFC49 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 004AFC4D mov [esi+0x0C], ecx
    Push(c, c.edx);  // 004AFC50 push edx
    c.ecx = c.esi + 0x10u;  // 004AFC51 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 004AFC54 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x004AFC61);  // 004AFC5C call 0x0011D5E0
    c.eax = R32(c.esp + 0x28u);  // 004AFC61 mov eax, [esp+0x28]
    c.ecx = R32(c.eax);  // 004AFC65 mov ecx, [eax]
    W32(c.esi + 0x14u, c.ecx);  // 004AFC67 mov [esi+0x14], ecx
    c.ecx = R32(c.esp + 0x8u);  // 004AFC6A mov ecx, [esp+0x08]
    c.eax = c.esi;  // 004AFC6E mov eax, esi
    c.esi = Pop(c);  // 004AFC70 pop esi
    W32(c.fs_base, c.ecx);  // 004AFC71 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004AFC78 add esp, 0x10
    return Ret(c, 0x14);  // 004AFC7B ret 0x14
}

// AeThreadFunctor4_ent_u_str_u_Invoke_ORAN (004AFC80): runs a script functor (entity, word, string, word): its function (+4) called with copies of its arguments, the string (+0x10) copied (ScriptString_Copy)
void AeThreadFunctor4_ent_u_str_u_Invoke_ORAN(X86Context& c) {
    Push(c, c.ecx);  // 004AFC80 push ecx
    Push(c, c.esi);  // 004AFC81 push esi
    c.esi = c.ecx;  // 004AFC82 mov esi, ecx
    c.eax = R32(c.esi + 0x14u);  // 004AFC84 mov eax, [esi+0x14]
    Push(c, c.eax);  // 004AFC87 push eax
    Push(c, c.ecx);  // 004AFC88 push ecx
    c.edx = c.esi + 0x10u;  // 004AFC89 lea edx, [esi+0x10]
    c.ecx = c.esp;  // 004AFC8C mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 004AFC8E mov [esp+0x0C], esp
    Push(c, c.edx);  // 004AFC92 push edx
    CallAt(c, 0x0011D5E0, 0x004AFC98);  // 004AFC93 call 0x0011D5E0
    c.eax = R32(c.esi + 0xCu);  // 004AFC98 mov eax, [esi+0x0C]
    Push(c, c.eax);  // 004AFC9B push eax
    Push(c, c.ecx);  // 004AFC9C push ecx
    c.ecx = R32(c.esi + 0x8u);  // 004AFC9D mov ecx, [esi+0x08]
    c.eax = c.esp;  // 004AFCA0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004AFCA2 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 004AFCA6 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x004AFCAB);  // 004AFCA8 call [esi+0x04]
    c.esp = c.esp + 0x10u;  // 004AFCAB add esp, 0x10
    c.esi = Pop(c);  // 004AFCAE pop esi
    c.ecx = Pop(c);  // 004AFCAF pop ecx
    return Ret(c);  // 004AFCB0 ret
}

// AeThreadFunctor4_ent_u_ent_b_Invoke_ORAN (004AFCC0): runs a script functor (entity, word, entity, bool): its function (+4) called with copies of its arguments (+8, +0xC, +0x10, the byte +0x14)
void AeThreadFunctor4_ent_u_ent_b_Invoke_ORAN(X86Context& c) {
    c.edx = R32(c.ecx + 0x10u);  // 004AFCC0 mov edx, [ecx+0x10]
    c.eax = 0u;  // 004AFCC3 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x14u)));  // 004AFCC5 mov al, byte ptr [ecx+0x14]
    Push(c, c.eax);  // 004AFCC8 push eax
    Push(c, c.ecx);  // 004AFCC9 push ecx
    c.eax = c.esp;  // 004AFCCA mov eax, esp
    W32(c.eax, c.edx);  // 004AFCCC mov [eax], edx
    c.eax = R32(c.ecx + 0xCu);  // 004AFCCE mov eax, [ecx+0x0C]
    c.edx = R32(c.ecx + 0x8u);  // 004AFCD1 mov edx, [ecx+0x08]
    Push(c, c.eax);  // 004AFCD4 push eax
    Push(c, c.ecx);  // 004AFCD5 push ecx
    c.eax = c.esp;  // 004AFCD6 mov eax, esp
    W32(c.eax, c.edx);  // 004AFCD8 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x004AFCDD);  // 004AFCDA call [ecx+0x04]
    c.esp = c.esp + 0x10u;  // 004AFCDD add esp, 0x10
    return Ret(c);  // 004AFCE0 ret
}

// AeThreadFunctor5_ent_u_ent_b_u_Invoke_ORAN (004AFCF0): runs a script functor (entity, word, entity, bool, word): its function (+4) called with copies of its arguments (+8, +0xC, +0x10, the byte +0x14, +0x18)
void AeThreadFunctor5_ent_u_ent_b_u_Invoke_ORAN(X86Context& c) {
    c.eax = R32(c.ecx + 0x18u);  // 004AFCF0 mov eax, [ecx+0x18]
    c.edx = 0u;  // 004AFCF3 xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x14u)));  // 004AFCF5 mov dl, byte ptr [ecx+0x14]
    Push(c, c.eax);  // 004AFCF8 push eax
    Push(c, c.edx);  // 004AFCF9 push edx
    c.edx = R32(c.ecx + 0x10u);  // 004AFCFA mov edx, [ecx+0x10]
    Push(c, c.ecx);  // 004AFCFD push ecx
    c.eax = c.esp;  // 004AFCFE mov eax, esp
    W32(c.eax, c.edx);  // 004AFD00 mov [eax], edx
    c.eax = R32(c.ecx + 0xCu);  // 004AFD02 mov eax, [ecx+0x0C]
    c.edx = R32(c.ecx + 0x8u);  // 004AFD05 mov edx, [ecx+0x08]
    Push(c, c.eax);  // 004AFD08 push eax
    Push(c, c.ecx);  // 004AFD09 push ecx
    c.eax = c.esp;  // 004AFD0A mov eax, esp
    W32(c.eax, c.edx);  // 004AFD0C mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x004AFD11);  // 004AFD0E call [ecx+0x04]
    c.esp = c.esp + 0x14u;  // 004AFD11 add esp, 0x14
    return Ret(c);  // 004AFD14 ret
}

// AeThreadFunctor6_ent_u_ent_b_u_b_Invoke_ORAN (004AFD20): runs a script functor (entity, word, entity, bool, word, bool): its function (+4) called with copies of its arguments (+8, +0xC, +0x10, the byte +0x14, +0x18, the byte +0x1C)
void AeThreadFunctor6_ent_u_ent_b_u_b_Invoke_ORAN(X86Context& c) {
    c.edx = R32(c.ecx + 0x18u);  // 004AFD20 mov edx, [ecx+0x18]
    c.eax = 0u;  // 004AFD23 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x1Cu)));  // 004AFD25 mov al, byte ptr [ecx+0x1C]
    Push(c, c.eax);  // 004AFD28 push eax
    c.eax = 0u;  // 004AFD29 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x14u)));  // 004AFD2B mov al, byte ptr [ecx+0x14]
    Push(c, c.edx);  // 004AFD2E push edx
    c.edx = R32(c.ecx + 0x10u);  // 004AFD2F mov edx, [ecx+0x10]
    Push(c, c.eax);  // 004AFD32 push eax
    Push(c, c.ecx);  // 004AFD33 push ecx
    c.eax = c.esp;  // 004AFD34 mov eax, esp
    W32(c.eax, c.edx);  // 004AFD36 mov [eax], edx
    c.eax = R32(c.ecx + 0xCu);  // 004AFD38 mov eax, [ecx+0x0C]
    c.edx = R32(c.ecx + 0x8u);  // 004AFD3B mov edx, [ecx+0x08]
    Push(c, c.eax);  // 004AFD3E push eax
    Push(c, c.ecx);  // 004AFD3F push ecx
    c.eax = c.esp;  // 004AFD40 mov eax, esp
    W32(c.eax, c.edx);  // 004AFD42 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x004AFD47);  // 004AFD44 call [ecx+0x04]
    c.esp = c.esp + 0x18u;  // 004AFD47 add esp, 0x18
    return Ret(c);  // 004AFD4A ret
}

// AeThreadFunctor7_ent_str_u_u_u_u_u_Invoke_ORAN (004AFDE0): runs a script functor (entity, string, five words): its function (+4) called with copies of its arguments, the string (+0xC) copied (ScriptString_Copy)
void AeThreadFunctor7_ent_str_u_u_u_u_u_Invoke_ORAN(X86Context& c) {
    Push(c, c.ecx);  // 004AFDE0 push ecx
    Push(c, c.esi);  // 004AFDE1 push esi
    c.esi = c.ecx;  // 004AFDE2 mov esi, ecx
    c.eax = R32(c.esi + 0x20u);  // 004AFDE4 mov eax, [esi+0x20]
    c.ecx = R32(c.esi + 0x1Cu);  // 004AFDE7 mov ecx, [esi+0x1C]
    c.edx = R32(c.esi + 0x18u);  // 004AFDEA mov edx, [esi+0x18]
    Push(c, c.eax);  // 004AFDED push eax
    c.eax = R32(c.esi + 0x14u);  // 004AFDEE mov eax, [esi+0x14]
    Push(c, c.ecx);  // 004AFDF1 push ecx
    c.ecx = R32(c.esi + 0x10u);  // 004AFDF2 mov ecx, [esi+0x10]
    Push(c, c.edx);  // 004AFDF5 push edx
    Push(c, c.eax);  // 004AFDF6 push eax
    Push(c, c.ecx);  // 004AFDF7 push ecx
    Push(c, c.ecx);  // 004AFDF8 push ecx
    c.edx = c.esi + 0xCu;  // 004AFDF9 lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 004AFDFC mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004AFDFE mov [esp+0x1C], esp
    Push(c, c.edx);  // 004AFE02 push edx
    CallAt(c, 0x0011D5E0, 0x004AFE08);  // 004AFE03 call 0x0011D5E0
    Push(c, c.ecx);  // 004AFE08 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 004AFE09 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 004AFE0C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004AFE0E mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 004AFE12 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x004AFE17);  // 004AFE14 call [esi+0x04]
    c.esp = c.esp + 0x1Cu;  // 004AFE17 add esp, 0x1C
    c.esi = Pop(c);  // 004AFE1A pop esi
    c.ecx = Pop(c);  // 004AFE1B pop ecx
    return Ret(c);  // 004AFE1C ret
}

// AeThreadFunctor3_ent_u_str_Invoke_ORAN (004B00A0): runs a script functor (entity, word, string): its function (+4) called with copies of its arguments, the string (+0x10) copied (ScriptString_Copy)
void AeThreadFunctor3_ent_u_str_Invoke_ORAN(X86Context& c) {
    Push(c, c.ecx);  // 004B00A0 push ecx
    Push(c, c.esi);  // 004B00A1 push esi
    c.esi = c.ecx;  // 004B00A2 mov esi, ecx
    Push(c, c.ecx);  // 004B00A4 push ecx
    c.eax = c.esi + 0x10u;  // 004B00A5 lea eax, [esi+0x10]
    c.ecx = c.esp;  // 004B00A8 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004B00AA mov [esp+0x08], esp
    Push(c, c.eax);  // 004B00AE push eax
    CallAt(c, 0x0011D5E0, 0x004B00B4);  // 004B00AF call 0x0011D5E0
    c.ecx = R32(c.esi + 0xCu);  // 004B00B4 mov ecx, [esi+0x0C]
    c.edx = R32(c.esi + 0x8u);  // 004B00B7 mov edx, [esi+0x08]
    Push(c, c.ecx);  // 004B00BA push ecx
    Push(c, c.ecx);  // 004B00BB push ecx
    c.eax = c.esp;  // 004B00BC mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004B00BE mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 004B00C2 mov [eax], edx
    CallAt(c, R32(c.esi + 0x4u), 0x004B00C7);  // 004B00C4 call [esi+0x04]
    c.esp = c.esp + 0xCu;  // 004B00C7 add esp, 0x0C
    c.esi = Pop(c);  // 004B00CA pop esi
    c.ecx = Pop(c);  // 004B00CB pop ecx
    return Ret(c);  // 004B00CC ret
}

// AeThreadFunctor3_ent_b_u_Invoke_ORAN (004B00D0): runs a script functor (entity, bool, word): its function (+4) called with copies of its arguments (+8, the byte +0xC, +0x10)
void AeThreadFunctor3_ent_b_u_Invoke_ORAN(X86Context& c) {
    c.eax = R32(c.ecx + 0x10u);  // 004B00D0 mov eax, [ecx+0x10]
    c.edx = 0u;  // 004B00D3 xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0xCu)));  // 004B00D5 mov dl, byte ptr [ecx+0x0C]
    Push(c, c.eax);  // 004B00D8 push eax
    Push(c, c.edx);  // 004B00D9 push edx
    c.edx = R32(c.ecx + 0x8u);  // 004B00DA mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 004B00DD push ecx
    c.eax = c.esp;  // 004B00DE mov eax, esp
    W32(c.eax, c.edx);  // 004B00E0 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x004B00E5);  // 004B00E2 call [ecx+0x04]
    c.esp = c.esp + 0xCu;  // 004B00E5 add esp, 0x0C
    return Ret(c);  // 004B00E8 ret
}

// AeThreadFunctor5_ent_u_ent_ent_u_Invoke_ORAN (004B00F0): runs a script functor (entity, word, entity, entity, word): its function (+4) called with copies of its arguments (+8 .. +0x18)
void AeThreadFunctor5_ent_u_ent_ent_u_Invoke_ORAN(X86Context& c) {
    c.eax = R32(c.ecx + 0x18u);  // 004B00F0 mov eax, [ecx+0x18]
    c.edx = R32(c.ecx + 0x14u);  // 004B00F3 mov edx, [ecx+0x14]
    Push(c, c.eax);  // 004B00F6 push eax
    Push(c, c.ecx);  // 004B00F7 push ecx
    c.eax = c.esp;  // 004B00F8 mov eax, esp
    W32(c.eax, c.edx);  // 004B00FA mov [eax], edx
    c.edx = R32(c.ecx + 0x10u);  // 004B00FC mov edx, [ecx+0x10]
    Push(c, c.ecx);  // 004B00FF push ecx
    c.eax = c.esp;  // 004B0100 mov eax, esp
    W32(c.eax, c.edx);  // 004B0102 mov [eax], edx
    c.eax = R32(c.ecx + 0xCu);  // 004B0104 mov eax, [ecx+0x0C]
    c.edx = R32(c.ecx + 0x8u);  // 004B0107 mov edx, [ecx+0x08]
    Push(c, c.eax);  // 004B010A push eax
    Push(c, c.ecx);  // 004B010B push ecx
    c.eax = c.esp;  // 004B010C mov eax, esp
    W32(c.eax, c.edx);  // 004B010E mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x004B0113);  // 004B0110 call [ecx+0x04]
    c.esp = c.esp + 0x14u;  // 004B0113 add esp, 0x14
    return Ret(c);  // 004B0116 ret
}

// AeThreadFunctor4_ent_u_vec_vec_Invoke_ORAN (004B02D0): runs a script functor (entity, word, vector, vector): its function (+4) called with copies of its arguments (+8, +0xC, the vectors +0x10 and +0x1C by value)
void AeThreadFunctor4_ent_u_vec_vec_Invoke_ORAN(X86Context& c) {
    Push(c, c.esi);  // 004B02D0 push esi
    c.esp = c.esp - 0xCu;  // 004B02D1 sub esp, 0x0C
    c.eax = c.ecx + 0x1Cu;  // 004B02D4 lea eax, [ecx+0x1C]
    c.esi = R32(c.eax);  // 004B02D7 mov esi, [eax]
    c.edx = c.esp;  // 004B02D9 mov edx, esp
    W32(c.edx, c.esi);  // 004B02DB mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 004B02DD mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004B02E0 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.esi);  // 004B02E3 mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.eax);  // 004B02E6 mov [edx+0x08], eax
    c.edx = c.ecx + 0x10u;  // 004B02E9 lea edx, [ecx+0x10]
    c.esi = R32(c.edx);  // 004B02EC mov esi, [edx]
    c.esp = c.esp - 0xCu;  // 004B02EE sub esp, 0x0C
    c.eax = c.esp;  // 004B02F1 mov eax, esp
    W32(c.eax, c.esi);  // 004B02F3 mov [eax], esi
    c.esi = R32(c.edx + 0x4u);  // 004B02F5 mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 004B02F8 mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.esi);  // 004B02FB mov [eax+0x04], esi
    W32(c.eax + 0x8u, c.edx);  // 004B02FE mov [eax+0x08], edx
    c.eax = R32(c.ecx + 0xCu);  // 004B0301 mov eax, [ecx+0x0C]
    c.edx = R32(c.ecx + 0x8u);  // 004B0304 mov edx, [ecx+0x08]
    Push(c, c.eax);  // 004B0307 push eax
    Push(c, c.ecx);  // 004B0308 push ecx
    c.eax = c.esp;  // 004B0309 mov eax, esp
    W32(c.eax, c.edx);  // 004B030B mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x004B0310);  // 004B030D call [ecx+0x04]
    c.esp = c.esp + 0x20u;  // 004B0310 add esp, 0x20
    c.esi = Pop(c);  // 004B0313 pop esi
    return Ret(c);  // 004B0314 ret
}

// PtrPairs_NewZeroed_ORAN (004B0340): (n, ?) n 8-byte pairs allocated (Scr_Alloc, alignment 4) and zeroed; the block returned (ret 8)
void PtrPairs_NewZeroed_ORAN(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 004B0340 push esi
    c.esi = R32(c.esp + 0x8u);  // 004B0341 mov esi, [esp+0x08]
    c.esi = c.esi << 3u;  // 004B0345 shl esi, 0x03
    Push(c, 0x4u);  // 004B0348 push 0x04
    Push(c, c.esi);  // 004B034A push esi
    CallAt(c, 0x002FB3D0, 0x004B0350);  // 004B034B call 0x002FB3D0
    c.edx = c.esi + c.eax * 1;  // 004B0350 lea edx, [esi+eax*1]
    c.esp = c.esp + 0x8u;  // 004B0353 add esp, 0x08
    ua = c.eax; ub = c.edx;
    c.ecx = c.eax;  // 004B0358 mov ecx, eax
    if (ua == ub) goto loc_004B0370;  // 004B035A jz 0x004B0370
    c.esi = 0u;  // 004B035C xor esi, esi
    c.edi = c.edi;  // 004B035E mov edi, edi
loc_004B0360:
    if (c.ecx != c.esi) {  // 004B0362 jz 0x004B0369
        W32(c.ecx, c.esi);  // 004B0364 mov [ecx], esi
        W32(c.ecx + 0x4u, c.esi);  // 004B0366 mov [ecx+0x04], esi
    }
    c.ecx = c.ecx + 0x8u;  // 004B0369 add ecx, 0x08
    if (c.ecx != c.edx) goto loc_004B0360;  // 004B036E jnz 0x004B0360
loc_004B0370:
    c.esi = Pop(c);  // 004B0370 pop esi
    return Ret(c, 0x8);  // 004B0371 ret 0x08
}

// PtrPairs_NewZeroed1_ORAN (004B0380): (n) n 8-byte pairs allocated (Scr_Alloc, alignment 4) and zeroed; the block returned (ret 4)
void PtrPairs_NewZeroed1_ORAN(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 004B0380 push esi
    c.esi = R32(c.esp + 0x8u);  // 004B0381 mov esi, [esp+0x08]
    c.esi = c.esi << 3u;  // 004B0385 shl esi, 0x03
    Push(c, 0x4u);  // 004B0388 push 0x04
    Push(c, c.esi);  // 004B038A push esi
    CallAt(c, 0x002FB3D0, 0x004B0390);  // 004B038B call 0x002FB3D0
    c.edx = c.esi + c.eax * 1;  // 004B0390 lea edx, [esi+eax*1]
    c.esp = c.esp + 0x8u;  // 004B0393 add esp, 0x08
    ua = c.eax; ub = c.edx;
    c.ecx = c.eax;  // 004B0398 mov ecx, eax
    if (ua == ub) goto loc_004B03B0;  // 004B039A jz 0x004B03B0
    c.esi = 0u;  // 004B039C xor esi, esi
    c.edi = c.edi;  // 004B039E mov edi, edi
loc_004B03A0:
    if (c.ecx != c.esi) {  // 004B03A2 jz 0x004B03A9
        W32(c.ecx, c.esi);  // 004B03A4 mov [ecx], esi
        W32(c.ecx + 0x4u, c.esi);  // 004B03A6 mov [ecx+0x04], esi
    }
    c.ecx = c.ecx + 0x8u;  // 004B03A9 add ecx, 0x08
    if (c.ecx != c.edx) goto loc_004B03A0;  // 004B03AE jnz 0x004B03A0
loc_004B03B0:
    c.esi = Pop(c);  // 004B03B0 pop esi
    return Ret(c, 0x4);  // 004B03B1 ret 0x04
}

// Entries16_New_ORAN (004B03C0): (n) n 16-byte entries allocated (Scr_Alloc, alignment 4), each set to -1, the byte at 0x922ED0, 0, 0; the block returned (ret 4)
void Entries16_New_ORAN(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 004B03C0 push esi
    c.esi = R32(c.esp + 0x8u);  // 004B03C1 mov esi, [esp+0x08]
    c.esi = c.esi << 4u;  // 004B03C5 shl esi, 0x04
    Push(c, 0x4u);  // 004B03C8 push 0x04
    Push(c, c.esi);  // 004B03CA push esi
    CallAt(c, 0x002FB3D0, 0x004B03D0);  // 004B03CB call 0x002FB3D0
    c.esi = c.esi + c.eax;  // 004B03D0 add esi, eax
    c.esp = c.esp + 0x8u;  // 004B03D2 add esp, 0x08
    ua = c.eax; ub = c.esi;
    c.ecx = c.eax;  // 004B03D7 mov ecx, eax
    if (ua == ub) goto loc_004B0401;  // 004B03D9 jz 0x004B0401
    Push(c, c.edi);  // 004B03DB push edi
    c.edi = 0u;  // 004B03DC xor edi, edi
    c.edi = c.edi;  // 004B03DE mov edi, edi
loc_004B03E0:
    if (c.ecx != c.edi) {  // 004B03E2 jz 0x004B03F9
        W32(c.ecx, 0xFFFFFFFFu);  // 004B03E4 mov dword ptr [ecx], 0xFFFFFFFF
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 004B03EA mov dl, byte ptr [0x00922ED0]
        W8(c.ecx + 0x4u, uint8_t((c.edx & 0xFF)));  // 004B03F0 mov byte ptr [ecx+0x04], dl
        W32(c.ecx + 0x8u, c.edi);  // 004B03F3 mov [ecx+0x08], edi
        W32(c.ecx + 0xCu, c.edi);  // 004B03F6 mov [ecx+0x0C], edi
    }
    c.ecx = c.ecx + 0x10u;  // 004B03F9 add ecx, 0x10
    if (c.ecx != c.esi) goto loc_004B03E0;  // 004B03FE jnz 0x004B03E0
    c.edi = Pop(c);  // 004B0400 pop edi
loc_004B0401:
    c.esi = Pop(c);  // 004B0401 pop esi
    return Ret(c, 0x4);  // 004B0402 ret 0x04
}

// Scr_StartThread_ent_b_u_ORAN (004B0B70): a script functor (entity, bool, word; vtable 0x7F8FA0) made with memory from the script interface's 0x922928 (none when it gives none) and started through 0x92216C with the other arguments
void Scr_StartThread_ent_b_u_ORAN(X86Context& c) {
    Push(c, 0x14u);  // 004B0B70 push 0x14
    CallAt(c, R32(0x922928u), 0x004B0B78);  // 004B0B72 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 004B0B78 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 004B0B7C add esp, 0x04
    if (c.eax != 0) {  // 004B0B81 jz 0x004B0BA7
        c.edx = R32(c.esp + 0x14u);  // 004B0B83 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 004B0B87 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 004B0B8A mov edx, [esp+0x1C]
        W32(c.eax, 0x7F8FA0u);  // 004B0B8E mov dword ptr [eax], 0x7F8FA0
        W32(c.eax + 0x8u, c.ecx);  // 004B0B94 mov [eax+0x08], ecx
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 004B0B97 mov dl, byte ptr [edx]
        W8(c.eax + 0xCu, uint8_t((c.edx & 0xFF)));  // 004B0B99 mov byte ptr [eax+0x0C], dl
        c.edx = R32(c.esp + 0x20u);  // 004B0B9C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 004B0BA0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 004B0BA2 mov [eax+0x10], edx
        goto loc_004B0BA9;  // 004B0BA5 jmp 0x004B0BA9
    }
    c.eax = 0u;  // 004B0BA7 xor eax, eax
loc_004B0BA9:
    c.edx = R32(c.esp + 0x4u);  // 004B0BA9 mov edx, [esp+0x04]
    Push(c, c.edx);  // 004B0BAD push edx
    c.edx = R32(c.esp + 0xCu);  // 004B0BAE mov edx, [esp+0x0C]
    Push(c, c.eax);  // 004B0BB2 push eax
    c.eax = R32(c.esp + 0x18u);  // 004B0BB3 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 004B0BB7 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 004B0BB8 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 004B0BBC push eax
    Push(c, c.ecx);  // 004B0BBD push ecx
    Push(c, c.edx);  // 004B0BBE push edx
    CallAt(c, R32(0x92216Cu), 0x004B0BC5);  // 004B0BBF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004B0BC5 add esp, 0x18
    return Ret(c);  // 004B0BC8 ret
}

// PtrTree_NewHead_ORAN (004B12E0): a 0x14-byte node allocated (Scr_Alloc, alignment 4) with its first two words pointing at itself (a tree's head node)
void PtrTree_NewHead_ORAN(X86Context& c) {
    Push(c, 0x4u);  // 004B12E0 push 0x04
    Push(c, 0x14u);  // 004B12E2 push 0x14
    CallAt(c, 0x002FB3D0, 0x004B12E9);  // 004B12E4 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 004B12E9 add esp, 0x08
    if (c.eax != 0) {  // 004B12EE jz 0x004B12F2
        W32(c.eax, c.eax);  // 004B12F0 mov [eax], eax
    }
    c.ecx = c.eax + 0x4u;  // 004B12F2 lea ecx, [eax+0x04]
    if (c.ecx != 0) {  // 004B12F7 jz 0x004B12FB
        W32(c.ecx, c.eax);  // 004B12F9 mov [ecx], eax
    }
    return Ret(c);  // 004B12FB ret
}

// PtrTree_NewNode12_ORAN (004B1330): (a, b, value*) a 0x14-byte node allocated (Scr_Alloc, alignment 4), when there is one: a and b in its first two words and the 12 bytes at value after them (ret 0xC)
void PtrTree_NewNode12_ORAN(X86Context& c) {
    Push(c, 0x4u);  // 004B1330 push 0x04
    Push(c, 0x14u);  // 004B1332 push 0x14
    CallAt(c, 0x002FB3D0, 0x004B1339);  // 004B1334 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 004B1339 add esp, 0x08
    if (c.eax != 0) {  // 004B133E jz 0x004B1366
        c.edx = R32(c.esp + 0x8u);  // 004B1340 mov edx, [esp+0x08]
        c.ecx = R32(c.esp + 0x4u);  // 004B1344 mov ecx, [esp+0x04]
        W32(c.eax, c.ecx);  // 004B1348 mov [eax], ecx
        W32(c.eax + 0x4u, c.edx);  // 004B134A mov [eax+0x04], edx
        c.edx = R32(c.esp + 0xCu);  // 004B134D mov edx, [esp+0x0C]
        Push(c, c.esi);  // 004B1351 push esi
        c.esi = R32(c.edx);  // 004B1352 mov esi, [edx]
        c.ecx = c.eax + 0x8u;  // 004B1354 lea ecx, [eax+0x08]
        W32(c.ecx, c.esi);  // 004B1357 mov [ecx], esi
        c.esi = R32(c.edx + 0x4u);  // 004B1359 mov esi, [edx+0x04]
        W32(c.ecx + 0x4u, c.esi);  // 004B135C mov [ecx+0x04], esi
        c.edx = R32(c.edx + 0x8u);  // 004B135F mov edx, [edx+0x08]
        W32(c.ecx + 0x8u, c.edx);  // 004B1362 mov [ecx+0x08], edx
        c.esi = Pop(c);  // 004B1365 pop esi
    }
    return Ret(c, 0xC);  // 004B1366 ret 0x0C
}

// Vector36_At_ORAN (004B1610): (i) thiscall on a vector {data, ?, count} of 36-byte elements: the address of element i, the vector grown first (the function at 0x4B1040 with i + 1 and i + 4) when i is not below the count (ret 4)
void Vector36_At_ORAN(X86Context& c) {
    Push(c, c.esi);  // 004B1610 push esi
    c.esi = R32(c.esp + 0x8u);  // 004B1611 mov esi, [esp+0x08]
    Push(c, c.edi);  // 004B1615 push edi
    c.edi = c.ecx;  // 004B1616 mov edi, ecx
    if (c.esi < R32(c.edi + 0x8u)) {  // 004B161B jnb 0x004B162A
        c.ecx = R32(c.edi);  // 004B161D mov ecx, [edi]
        c.eax = c.esi + c.esi * 8;  // 004B161F lea eax, [esi+esi*8]
        c.edi = Pop(c);  // 004B1622 pop edi
        c.eax = c.ecx + c.eax * 4;  // 004B1623 lea eax, [ecx+eax*4]
        c.esi = Pop(c);  // 004B1626 pop esi
        return Ret(c, 0x4);  // 004B1627 ret 0x04
    }
    c.edx = c.esi + 0x4u;  // 004B162A lea edx, [esi+0x04]
    Push(c, c.edx);  // 004B162D push edx
    c.eax = c.esi + 0x1u;  // 004B162E lea eax, [esi+0x01]
    Push(c, c.eax);  // 004B1631 push eax
    c.ecx = c.edi;  // 004B1632 mov ecx, edi
    CallAt(c, 0x004B1040, 0x004B1639);  // 004B1634 call 0x004B1040
    c.edx = R32(c.edi);  // 004B1639 mov edx, [edi]
    c.ecx = c.esi + c.esi * 8;  // 004B163B lea ecx, [esi+esi*8]
    c.edi = Pop(c);  // 004B163E pop edi
    c.eax = c.edx + c.ecx * 4;  // 004B163F lea eax, [edx+ecx*4]
    c.esi = Pop(c);  // 004B1642 pop esi
    return Ret(c, 0x4);  // 004B1643 ret 0x04
}

// BroLvl_oran_FreeOwned (004B1650): thiscall: the block in [ecx], when there is one, freed (Scr_Free)
void BroLvl_oran_FreeOwned(X86Context& c) {
    c.eax = R32(c.ecx);  // 004B1650 mov eax, [ecx]
    if (c.eax != 0) {  // 004B1654 jz 0x004B165D
        Push(c, c.eax);  // 004B1656 push eax
        CallAt(c, 0x002F5E10, 0x004B165C);  // 004B1657 call 0x002F5E10
        c.ecx = Pop(c);  // 004B165C pop ecx
    }
    return Ret(c);  // 004B165D ret
}

// AeThreadFunctor2_ent_ptrvec_ORAN_Ctor (004B1660): constructs a script functor (entity, vector): vtable 0x7F9A78, the function and the entity stored, the vector copied (PtrVector_Assign_PROLOGUE_45C270) (ret 0xC)
void AeThreadFunctor2_ent_ptrvec_ORAN_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B1660 push 0xFFFFFFFF
    Push(c, 0x343138u);  // 004B1662 push 0x343138
    c.eax = R32(c.fs_base);  // 004B1667 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B166D push eax
    W32(c.fs_base, c.esp);  // 004B166E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B1675 push ecx
    Push(c, c.esi);  // 004B1676 push esi
    c.esi = c.ecx;  // 004B1677 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 004B1679 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 004B167D mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 004B1681 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 004B1685 mov [esi+0x04], ecx
    W32(c.esi, 0x7F9A78u);  // 004B1688 mov dword ptr [esi], 0x7F9A78
    c.ecx = R32(c.edx);  // 004B168E mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 004B1690 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 004B1694 mov [esi+0x08], ecx
    c.eax = 0u;  // 004B1697 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 004B1699 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 004B169C push edx
    W32(c.esp + 0x14u, c.eax);  // 004B169D mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 004B16A1 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 004B16A3 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 004B16A6 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x004B16AE);  // 004B16A9 call 0x0045C270
    c.ecx = R32(c.esp + 0x8u);  // 004B16AE mov ecx, [esp+0x08]
    c.eax = c.esi;  // 004B16B2 mov eax, esi
    c.esi = Pop(c);  // 004B16B4 pop esi
    W32(c.fs_base, c.ecx);  // 004B16B5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004B16BC add esp, 0x10
    return Ret(c, 0xC);  // 004B16BF ret 0x0C
}

// Entries24_New_ORAN (004B1780): (n) n 24-byte entries allocated (Scr_Alloc, alignment 4), each set to 0, 0, 0, the byte at 0x922ED0, 0, 0; the block returned (ret 4)
void Entries24_New_ORAN(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004B1780 mov eax, [esp+0x04]
    Push(c, c.esi);  // 004B1784 push esi
    c.esi = c.eax + c.eax * 2;  // 004B1785 lea esi, [eax+eax*2]
    c.esi = c.esi << 3u;  // 004B1788 shl esi, 0x03
    Push(c, 0x4u);  // 004B178B push 0x04
    Push(c, c.esi);  // 004B178D push esi
    CallAt(c, 0x002FB3D0, 0x004B1793);  // 004B178E call 0x002FB3D0
    c.esi = c.esi + c.eax;  // 004B1793 add esi, eax
    c.esp = c.esp + 0x8u;  // 004B1795 add esp, 0x08
    if (c.eax == c.esi) goto loc_004B17CB;  // 004B179A jz 0x004B17CB
    Push(c, c.edi);  // 004B179C push edi
    c.ecx = c.eax + 0x8u;  // 004B179D lea ecx, [eax+0x08]
    c.edi = 0u;  // 004B17A0 xor edi, edi
loc_004B17A2:
    c.edx = c.ecx - 0x8u;  // 004B17A2 lea edx, [ecx-0x08]
    if (c.edx != 0) {  // 004B17A7 jz 0x004B17C0
        W32(c.ecx - 0x8u, c.edi);  // 004B17A9 mov [ecx-0x08], edi
        W32(c.ecx - 0x4u, c.edi);  // 004B17AC mov [ecx-0x04], edi
        W32(c.ecx, c.edi);  // 004B17AF mov [ecx], edi
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 004B17B1 mov dl, byte ptr [0x00922ED0]
        W8(c.ecx + 0x4u, uint8_t((c.edx & 0xFF)));  // 004B17B7 mov byte ptr [ecx+0x04], dl
        W32(c.ecx + 0x8u, c.edi);  // 004B17BA mov [ecx+0x08], edi
        W32(c.ecx + 0xCu, c.edi);  // 004B17BD mov [ecx+0x0C], edi
    }
    c.ecx = c.ecx + 0x18u;  // 004B17C0 add ecx, 0x18
    c.edx = c.ecx - 0x8u;  // 004B17C3 lea edx, [ecx-0x08]
    if (c.edx != c.esi) goto loc_004B17A2;  // 004B17C8 jnz 0x004B17A2
    c.edi = Pop(c);  // 004B17CA pop edi
loc_004B17CB:
    c.esi = Pop(c);  // 004B17CB pop esi
    return Ret(c, 0x4);  // 004B17CC ret 0x04
}

// AeThreadFunctor2_ent_ptrvec_Invoke_ORAN (004B17D0): runs a script functor (entity, vector): its function (+4) called with its entity (+8) and a copy of its vector (+0xC, PtrVector_Assign_PROLOGUE_45C270)
void AeThreadFunctor2_ent_ptrvec_Invoke_ORAN(X86Context& c) {
    Push(c, c.ecx);  // 004B17D0 push ecx
    Push(c, c.esi);  // 004B17D1 push esi
    c.esp = c.esp - 0xCu;  // 004B17D2 sub esp, 0x0C
    c.eax = 0u;  // 004B17D5 xor eax, eax
    c.esi = c.ecx;  // 004B17D7 mov esi, ecx
    c.ecx = c.esp;  // 004B17D9 mov ecx, esp
    W32(c.ecx, c.eax);  // 004B17DB mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 004B17DD mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 004B17E0 mov [ecx+0x08], eax
    c.eax = c.esi + 0xCu;  // 004B17E3 lea eax, [esi+0x0C]
    W32(c.esp + 0x10u, c.esp);  // 004B17E6 mov [esp+0x10], esp
    Push(c, c.eax);  // 004B17EA push eax
    CallAt(c, 0x0045C270, 0x004B17F0);  // 004B17EB call 0x0045C270
    Push(c, c.ecx);  // 004B17F0 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 004B17F1 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 004B17F4 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004B17F6 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 004B17FA mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x004B17FF);  // 004B17FC call [esi+0x04]
    c.esp = c.esp + 0x10u;  // 004B17FF add esp, 0x10
    c.esi = Pop(c);  // 004B1802 pop esi
    c.ecx = Pop(c);  // 004B1803 pop ecx
    return Ret(c);  // 004B1804 ret
}

// Vector24_At_ORAN (004B1CF0): (i) thiscall on a vector {data, ?, count} of 24-byte elements: the address of element i, the vector grown first (the function at 0x4B1AD0 with i + 1 and i + 4) when i is not below the count (ret 4)
void Vector24_At_ORAN(X86Context& c) {
    Push(c, c.esi);  // 004B1CF0 push esi
    c.esi = R32(c.esp + 0x8u);  // 004B1CF1 mov esi, [esp+0x08]
    Push(c, c.edi);  // 004B1CF5 push edi
    c.edi = c.ecx;  // 004B1CF6 mov edi, ecx
    if (c.esi < R32(c.edi + 0x8u)) {  // 004B1CFB jnb 0x004B1D0A
        c.ecx = R32(c.edi);  // 004B1CFD mov ecx, [edi]
        c.eax = c.esi + c.esi * 2;  // 004B1CFF lea eax, [esi+esi*2]
        c.edi = Pop(c);  // 004B1D02 pop edi
        c.eax = c.ecx + c.eax * 8;  // 004B1D03 lea eax, [ecx+eax*8]
        c.esi = Pop(c);  // 004B1D06 pop esi
        return Ret(c, 0x4);  // 004B1D07 ret 0x04
    }
    c.edx = c.esi + 0x4u;  // 004B1D0A lea edx, [esi+0x04]
    Push(c, c.edx);  // 004B1D0D push edx
    c.eax = c.esi + 0x1u;  // 004B1D0E lea eax, [esi+0x01]
    Push(c, c.eax);  // 004B1D11 push eax
    c.ecx = c.edi;  // 004B1D12 mov ecx, edi
    CallAt(c, 0x004B1AD0, 0x004B1D19);  // 004B1D14 call 0x004B1AD0
    c.edx = R32(c.edi);  // 004B1D19 mov edx, [edi]
    c.ecx = c.esi + c.esi * 2;  // 004B1D1B lea ecx, [esi+esi*2]
    c.edi = Pop(c);  // 004B1D1E pop edi
    c.eax = c.edx + c.ecx * 8;  // 004B1D1F lea eax, [edx+ecx*8]
    c.esi = Pop(c);  // 004B1D22 pop esi
    return Ret(c, 0x4);  // 004B1D23 ret 0x04
}

// PtrMap_Index_ORAN (004B2B20): (key*) thiscall on a map: the key looked up (the function at 0x4B19E0); when it is not there an entry (the key, false, the float at 0x922EAC) inserted (the function at 0x4B2870); the address of the entry's value (+0xC) returned (ret 4)
void PtrMap_Index_ORAN(X86Context& c) {
    c.esp = c.esp - 0x1Cu;  // 004B2B20 sub esp, 0x1C
    Push(c, c.esi);  // 004B2B23 push esi
    Push(c, c.edi);  // 004B2B24 push edi
    c.edi = R32(c.esp + 0x28u);  // 004B2B25 mov edi, [esp+0x28]
    Push(c, c.edi);  // 004B2B29 push edi
    c.eax = c.esp + 0x2Cu;  // 004B2B2A lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004B2B2E push eax
    c.esi = c.ecx;  // 004B2B2F mov esi, ecx
    CallAt(c, 0x004B19E0, 0x004B2B36);  // 004B2B31 call 0x004B19E0
    c.eax = R32(c.esp + 0x28u);  // 004B2B36 mov eax, [esp+0x28]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004B2B3D jnz 0x004B2B7B
        c.ecx = R32(c.edi);  // 004B2B3F mov ecx, [edi]
        LoadSS(c, 0, R32(0x922EACu));  // 004B2B41 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x18u, c.ecx);  // 004B2B49 mov [esp+0x18], ecx
        W8(c.esp + 0x8u, uint8_t(0x0u));  // 004B2B4D mov byte ptr [esp+0x08], 0x00
        c.edx = R32(c.esp + 0x8u);  // 004B2B52 mov edx, [esp+0x08]
        c.ecx = c.esp + 0x18u;  // 004B2B56 lea ecx, [esp+0x18]
        W32(c.esp + 0x1Cu, c.edx);  // 004B2B5A mov [esp+0x1C], edx
        Push(c, c.ecx);  // 004B2B5E push ecx
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004B2B5F movss [esp+0x10], xmm0
        c.eax = R32(c.esp + 0x10u);  // 004B2B65 mov eax, [esp+0x10]
        c.edx = c.esp + 0x14u;  // 004B2B69 lea edx, [esp+0x14]
        Push(c, c.edx);  // 004B2B6D push edx
        c.ecx = c.esi;  // 004B2B6E mov ecx, esi
        W32(c.esp + 0x28u, c.eax);  // 004B2B70 mov [esp+0x28], eax
        CallAt(c, 0x004B2870, 0x004B2B79);  // 004B2B74 call 0x004B2870
        c.eax = R32(c.eax);  // 004B2B79 mov eax, [eax]
    }
    c.edi = Pop(c);  // 004B2B7B pop edi
    c.eax = c.eax + 0xCu;  // 004B2B7C add eax, 0x0C
    c.esi = Pop(c);  // 004B2B7F pop esi
    c.esp = c.esp + 0x1Cu;  // 004B2B80 add esp, 0x1C
    return Ret(c, 0x4);  // 004B2B83 ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004663D0) { decomp::BroLvl_oran_NextId(ctx); }
DECOMP_FUNC(00466420) { decomp::BroLvl_oran_ReadArgs8F4(ctx); }
DECOMP_FUNC(004664D0) { decomp::BroLvl_oran_FindEnt94C(ctx); }
DECOMP_FUNC(00466B60) { decomp::BroLvl_oran_Call922B94_Million(ctx); }
DECOMP_FUNC(00467060) { decomp::BroLvl_oran_UpdateAndDelete(ctx); }
DECOMP_FUNC(00467080) { decomp::BroLvl_oran_SetFieldE29137E5(ctx); }
DECOMP_FUNC(004670B0) { decomp::BroLvl_oran_Call922B94_Offset(ctx); }
DECOMP_FUNC(00467E10) { decomp::BroLvl_oran_ClearFlag9D1(ctx); }
DECOMP_FUNC(0046BA90) { decomp::BroLvl_oran_EntDelete(ctx); }
DECOMP_FUNC(0046CF40) { decomp::BroLvl_oran_PlayerAllowAll(ctx); }
DECOMP_FUNC(00472820) { decomp::BroLvl_oran_SetFieldEDC6DDD3AndRun(ctx); }
DECOMP_FUNC(00472940) { decomp::BroLvl_oran_SetKeyE3889522(ctx); }
DECOMP_FUNC(0047DC10) { decomp::BroLvl_oran_Call474B30(ctx); }
DECOMP_FUNC(00481B50) { decomp::BroLvl_oran_Call47ACE0_1to5(ctx); }
DECOMP_FUNC(00481DC0) { decomp::BroLvl_oran_Call47C050_Default(ctx); }
DECOMP_FUNC(00481E00) { decomp::BroLvl_oran_Call47C050_Str(ctx); }
DECOMP_FUNC(00482000) { decomp::BroLvl_oran_Call47CFE0(ctx); }
DECOMP_FUNC(00482070) { decomp::BroLvl_oran_Call47D070(ctx); }
DECOMP_FUNC(00483440) { decomp::BroLvl_oran_StartThread47D170(ctx); }
DECOMP_FUNC(00487D50) { decomp::BroLvl_oran_StartThread483440(ctx); }
DECOMP_FUNC(004897F0) { decomp::BroLvl_oran_Call485340(ctx); }
DECOMP_FUNC(00489E80) { decomp::BroLvl_oran_StartThread487D50(ctx); }
DECOMP_FUNC(0048AAC0) { decomp::BroLvl_oran_Call489100_Default(ctx); }
DECOMP_FUNC(0048AAE0) { decomp::BroLvl_oran_StartThread489870(ctx); }
DECOMP_FUNC(0048ACE0) { decomp::BroLvl_oran_Call489F40_False(ctx); }
DECOMP_FUNC(0048AD00) { decomp::BroLvl_oran_Call48A280_False(ctx); }
DECOMP_FUNC(0048AD20) { decomp::BroLvl_oran_StartThread489870_Default(ctx); }
DECOMP_FUNC(0048AD60) { decomp::BroLvl_oran_Call489F40_All(ctx); }
DECOMP_FUNC(0048AD90) { decomp::BroLvl_oran_Call48A280_All(ctx); }
DECOMP_FUNC(0048E590) { decomp::BroLvl_oran_StartOnce48DFD0(ctx); }
DECOMP_FUNC(0048F580) { decomp::BroLvl_oran_SetEntHashAndRun(ctx); }
DECOMP_FUNC(00491330) { decomp::BroLvl_oran_StartThread48F5B0(ctx); }
DECOMP_FUNC(00493860) { decomp::BroLvl_oran_StartThread4937D0(ctx); }
DECOMP_FUNC(0049F670) { decomp::BroLvl_oran_RunSetup49F670(ctx); }
DECOMP_FUNC(0049F6F0) { decomp::BroLvl_oran_StartThread49B260(ctx); }
DECOMP_FUNC(004A3440) { decomp::BroLvl_oran_RunSetupAll(ctx); }
DECOMP_FUNC(004AFB70) { decomp::PtrArray_EraseAt_ORAN(ctx); }
DECOMP_FUNC(004AFBE0) { decomp::AeThreadFunctor7_ent_u_ent_u_ent_u_u_Invoke_ORAN(ctx); }
DECOMP_FUNC(004AFC10) { decomp::AeThreadFunctor4_ent_u_str_u_ORAN_Ctor(ctx); }
DECOMP_FUNC(004AFC80) { decomp::AeThreadFunctor4_ent_u_str_u_Invoke_ORAN(ctx); }
DECOMP_FUNC(004AFCC0) { decomp::AeThreadFunctor4_ent_u_ent_b_Invoke_ORAN(ctx); }
DECOMP_FUNC(004AFCF0) { decomp::AeThreadFunctor5_ent_u_ent_b_u_Invoke_ORAN(ctx); }
DECOMP_FUNC(004AFD20) { decomp::AeThreadFunctor6_ent_u_ent_b_u_b_Invoke_ORAN(ctx); }
DECOMP_FUNC(004AFDE0) { decomp::AeThreadFunctor7_ent_str_u_u_u_u_u_Invoke_ORAN(ctx); }
DECOMP_FUNC(004B00A0) { decomp::AeThreadFunctor3_ent_u_str_Invoke_ORAN(ctx); }
DECOMP_FUNC(004B00D0) { decomp::AeThreadFunctor3_ent_b_u_Invoke_ORAN(ctx); }
DECOMP_FUNC(004B00F0) { decomp::AeThreadFunctor5_ent_u_ent_ent_u_Invoke_ORAN(ctx); }
DECOMP_FUNC(004B02D0) { decomp::AeThreadFunctor4_ent_u_vec_vec_Invoke_ORAN(ctx); }
DECOMP_FUNC(004B0340) { decomp::PtrPairs_NewZeroed_ORAN(ctx); }
DECOMP_FUNC(004B0380) { decomp::PtrPairs_NewZeroed1_ORAN(ctx); }
DECOMP_FUNC(004B03C0) { decomp::Entries16_New_ORAN(ctx); }
DECOMP_FUNC(004B0B70) { decomp::Scr_StartThread_ent_b_u_ORAN(ctx); }
DECOMP_FUNC(004B12E0) { decomp::PtrTree_NewHead_ORAN(ctx); }
DECOMP_FUNC(004B1330) { decomp::PtrTree_NewNode12_ORAN(ctx); }
DECOMP_FUNC(004B1610) { decomp::Vector36_At_ORAN(ctx); }
DECOMP_FUNC(004B1650) { decomp::BroLvl_oran_FreeOwned(ctx); }
DECOMP_FUNC(004B1660) { decomp::AeThreadFunctor2_ent_ptrvec_ORAN_Ctor(ctx); }
DECOMP_FUNC(004B1780) { decomp::Entries24_New_ORAN(ctx); }
DECOMP_FUNC(004B17D0) { decomp::AeThreadFunctor2_ent_ptrvec_Invoke_ORAN(ctx); }
DECOMP_FUNC(004B1CF0) { decomp::Vector24_At_ORAN(ctx); }
DECOMP_FUNC(004B2B20) { decomp::PtrMap_Index_ORAN(ctx); }
