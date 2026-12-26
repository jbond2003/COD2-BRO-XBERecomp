// script / ORAN mission section, agent 1 round 80: oran level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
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

// BroLvl_oran_BigExplosion_WaitTill_4729A0 (004729A0): the texts bigexplosion, plane_explosion; calls Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrHandle_GetString2C28, ScriptString_Equals, ScriptString_Release, Scr_WaitFrames, Scr_StartThread_ent_vec_PROLOGUE; the script interface's 0x9221A4, 0x922928, 0x92216C, 0x922540, 0x922B20; an SEH frame
void BroLvl_oran_BigExplosion_WaitTill_4729A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004729A0 push 0xFFFFFFFF
    Push(c, 0x33FE27u);  // 004729A2 push 0x33FE27
    c.eax = R32(c.fs_base);  // 004729A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004729AD push eax
    W32(c.fs_base, c.esp);  // 004729AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 004729B5 sub esp, 0x1C
    Push(c, c.ebx);  // 004729B8 push ebx
    Push(c, c.esi);  // 004729B9 push esi
    Push(c, c.edi);  // 004729BA push edi
    c.edi = R32(c.esp + 0x38u);  // 004729BB mov edi, [esp+0x38]
    c.eax = 0x8AB1D0Cu;  // 004729BF mov eax, 0x8AB1D0C
    Push(c, c.eax);  // 004729C4 push eax
    Push(c, c.ecx);  // 004729C5 push ecx
    c.eax = c.esp;  // 004729C6 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 004729C8 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 004729CC mov [eax], edi
    CallAt(c, 0x0011E570, 0x004729D3);  // 004729CE call 0x0011E570
    Push(c, c.edi);  // 004729D3 push edi
    CallAt(c, 0x0011DB20, 0x004729D9);  // 004729D4 call 0x0011DB20
    c.esi = c.eax;  // 004729D9 mov esi, eax
    c.esp = c.esp + 0xCu;  // 004729DB add esp, 0x0C
    if (c.esi == 0) {  // 004729E0 jnz 0x004729E7
        c.esi = 0x922E94u;  // 004729E2 mov esi, 0x922E94
    }
    Push(c, 0xE3889522u);  // 004729E7 push 0xE3889522
    c.ecx = c.esi;  // 004729EC mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004729F3);  // 004729EE call 0x0011DB70
    if (c.eax == 0) {  // 004729F5 jnz 0x00472A11
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004729F7 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 004729FC mov byte ptr [esp+0x0C], al
        c.ecx = R32(c.esp + 0xCu);  // 00472A00 mov ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00472A04 push ecx
        Push(c, 0xE3889522u);  // 00472A05 push 0xE3889522
        c.ecx = c.esi;  // 00472A0A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00472A11);  // 00472A0C call 0x0011EA10
    }
    Push(c, c.edi);  // 00472A11 push edi
    W8(c.eax, uint8_t(0x0u));  // 00472A12 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x00472A1A);  // 00472A15 call 0x0011DB20
    c.esi = c.eax;  // 00472A1A mov esi, eax
    c.esp = c.esp + 0x4u;  // 00472A1C add esp, 0x04
    if (c.esi == 0) {  // 00472A21 jnz 0x00472A28
        c.esi = 0x922E94u;  // 00472A23 mov esi, 0x922E94
    }
    Push(c, 0x16257847u);  // 00472A28 push 0x16257847
    c.ecx = c.esi;  // 00472A2D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00472A34);  // 00472A2F call 0x0011DB70
    if (c.eax == 0) {  // 00472A36 jnz 0x00472A53
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00472A38 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.edx & 0xFF)));  // 00472A3E mov byte ptr [esp+0x0C], dl
        c.eax = R32(c.esp + 0xCu);  // 00472A42 mov eax, [esp+0x0C]
        Push(c, c.eax);  // 00472A46 push eax
        Push(c, 0x16257847u);  // 00472A47 push 0x16257847
        c.ecx = c.esi;  // 00472A4C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00472A53);  // 00472A4E call 0x0011EA10
    }
    Push(c, c.edi);  // 00472A53 push edi
    W8(c.eax, uint8_t(0x0u));  // 00472A54 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x00472A5C);  // 00472A57 call 0x0011DB20
    c.esi = c.eax;  // 00472A5C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00472A5E add esp, 0x04
    if (c.esi == 0) {  // 00472A63 jnz 0x00472A6A
        c.esi = 0x922E94u;  // 00472A65 mov esi, 0x922E94
    }
    Push(c, 0x1E04C0EBu);  // 00472A6A push 0x1E04C0EB
    c.ecx = c.esi;  // 00472A6F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00472A76);  // 00472A71 call 0x0011DB70
    if (c.eax == 0) {  // 00472A78 jnz 0x00472A87
        Push(c, c.eax);  // 00472A7A push eax
        Push(c, 0x1E04C0EBu);  // 00472A7B push 0x1E04C0EB
        c.ecx = c.esi;  // 00472A80 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00472A87);  // 00472A82 call 0x0011EA10
    }
    c.ecx = R32(0x922E84u);  // 00472A87 mov ecx, [0x00922E84]
    Push(c, 0x710AFFEFu);  // 00472A8D push 0x710AFFEF
    Push(c, c.edi);  // 00472A92 push edi
    W32(c.eax, c.ecx);  // 00472A93 mov [eax], ecx
    CallAt(c, R32(0x9221A4u), 0x00472A9B);  // 00472A95 call [0x009221A4]
    Push(c, c.edi);  // 00472A9B push edi
    CallAt(c, 0x0011DB20, 0x00472AA1);  // 00472A9C call 0x0011DB20
    c.esi = c.eax;  // 00472AA1 mov esi, eax
    c.esp = c.esp + 0xCu;  // 00472AA3 add esp, 0x0C
    if (c.esi == 0) {  // 00472AA8 jnz 0x00472AAF
        c.esi = 0x922E94u;  // 00472AAA mov esi, 0x922E94
    }
    Push(c, 0x19C98AF3u);  // 00472AAF push 0x19C98AF3
    c.ecx = c.esi;  // 00472AB4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00472ABB);  // 00472AB6 call 0x0011DB70
    if (c.eax == 0) {  // 00472ABD jnz 0x00472ADA
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00472ABF mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.edx & 0xFF)));  // 00472AC5 mov byte ptr [esp+0x0C], dl
        c.eax = R32(c.esp + 0xCu);  // 00472AC9 mov eax, [esp+0x0C]
        Push(c, c.eax);  // 00472ACD push eax
        Push(c, 0x19C98AF3u);  // 00472ACE push 0x19C98AF3
        c.ecx = c.esi;  // 00472AD3 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00472ADA);  // 00472AD5 call 0x0011EA10
    }
    c.ecx = c.esp + 0xCu;  // 00472ADA lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00472ADE push ecx
    c.ecx = c.esp + 0x3Cu;  // 00472ADF lea ecx, [esp+0x3C]
    W8(c.eax, uint8_t(0x0u));  // 00472AE3 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011A0D0, 0x00472AEB);  // 00472AE6 call 0x0011A0D0
    Push(c, 0x7F9A4Cu);  // 00472AEB push 0x7F9A4C
    Push(c, c.eax);  // 00472AF0 push eax
    W32(c.esp + 0x38u, 0x0u);  // 00472AF1 mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D7C0, 0x00472AFE);  // 00472AF9 call 0x0011D7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 00472AFE or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00472B01 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00472B04 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00472B08 mov bl, al
    W32(c.esp + 0x30u, c.esi);  // 00472B0A mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00472B13);  // 00472B0E call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00472B7F;  // 00472B15 jz 0x00472B7F
    c.eax = R32(0x921D04u);  // 00472B17 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 00472B1E jz 0x00472B25
        c.eax = c.eax + 0x4u;  // 00472B20 add eax, 0x04
        goto loc_00472B27;  // 00472B23 jmp 0x00472B27
    }
    c.eax = 0u;  // 00472B25 xor eax, eax
loc_00472B27:
    c.esi = R32(c.eax);  // 00472B27 mov esi, [eax]
    Push(c, 0xCu);  // 00472B29 push 0x0C
    CallAt(c, R32(0x922928u), 0x00472B31);  // 00472B2B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00472B31 add esp, 0x04
    if (c.eax != 0) {  // 00472B36 jz 0x00472B4A
        W32(c.eax, 0x7F5BA0u);  // 00472B38 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x466720u);  // 00472B3E mov dword ptr [eax+0x04], 0x466720
        W32(c.eax + 0x8u, c.esi);  // 00472B45 mov [eax+0x08], esi
        goto loc_00472B4C;  // 00472B48 jmp 0x00472B4C
    }
    c.eax = 0u;  // 00472B4A xor eax, eax
loc_00472B4C:
    Push(c, 0x0u);  // 00472B4C push 0x00
    Push(c, c.eax);  // 00472B4E push eax
    Push(c, c.esi);  // 00472B4F push esi
    Push(c, 0x0u);  // 00472B50 push 0x00
    Push(c, 0x0u);  // 00472B52 push 0x00
    Push(c, 0x0u);  // 00472B54 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00472B5C);  // 00472B56 call [0x0092216C]
    Push(c, 0x0u);  // 00472B5C push 0x00
    CallAt(c, 0x0011E540, 0x00472B63);  // 00472B5E call 0x0011E540
    Push(c, c.edi);  // 00472B63 push edi
    CallAt(c, R32(0x922540u), 0x00472B6A);  // 00472B64 call [0x00922540]
    c.esp = c.esp + 0x20u;  // 00472B6A add esp, 0x20
    c.ecx = R32(c.esp + 0x28u);  // 00472B6D mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 00472B71 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00472B78 pop edi
    c.esi = Pop(c);  // 00472B79 pop esi
    c.ebx = Pop(c);  // 00472B7A pop ebx
    c.esp = c.esp + 0x28u;  // 00472B7B add esp, 0x28
    return Ret(c);  // 00472B7E ret
loc_00472B7F:
    c.edx = c.esp + 0xCu;  // 00472B7F lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00472B83 push edx
    c.ecx = c.esp + 0x3Cu;  // 00472B84 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011A0D0, 0x00472B8D);  // 00472B88 call 0x0011A0D0
    Push(c, 0x7F9A3Cu);  // 00472B8D push 0x7F9A3C
    Push(c, c.eax);  // 00472B92 push eax
    W32(c.esp + 0x38u, 0x1u);  // 00472B93 mov dword ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D7C0, 0x00472BA0);  // 00472B9B call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00472BA0 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00472BA3 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00472BA7 mov bl, al
    W32(c.esp + 0x30u, c.esi);  // 00472BA9 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00472BB2);  // 00472BAD call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00472C1C;  // 00472BB4 jz 0x00472C1C
    c.eax = R32(0x921D04u);  // 00472BB6 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 00472BBD jz 0x00472BC4
        c.esi = c.eax + 0x4u;  // 00472BBF lea esi, [eax+0x04]
        goto loc_00472BC6;  // 00472BC2 jmp 0x00472BC6
    }
    c.esi = 0u;  // 00472BC4 xor esi, esi
loc_00472BC6:
    c.eax = c.esp + 0x1Cu;  // 00472BC6 lea eax, [esp+0x1C]
    Push(c, c.edi);  // 00472BCA push edi
    Push(c, c.eax);  // 00472BCB push eax
    CallAt(c, R32(0x922B20u), 0x00472BD2);  // 00472BCC call [0x00922B20]
    c.ecx = R32(c.eax);  // 00472BD2 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00472BD4 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00472BD7 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00472BDA add esp, 0x08
    W32(c.esp + 0x10u, c.ecx);  // 00472BDD mov [esp+0x10], ecx
    c.ecx = c.esp + 0x10u;  // 00472BE1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00472BE5 push ecx
    Push(c, c.ecx);  // 00472BE6 push ecx
    W32(c.esp + 0x40u, c.esp);  // 00472BE7 mov [esp+0x40], esp
    W32(c.esp + 0x20u, c.eax);  // 00472BEB mov [esp+0x20], eax
    c.eax = c.esp;  // 00472BEF mov eax, esp
    Push(c, 0x467410u);  // 00472BF1 push 0x467410
    Push(c, 0x0u);  // 00472BF6 push 0x00
    Push(c, 0x0u);  // 00472BF8 push 0x00
    W32(c.esp + 0x28u, c.edx);  // 00472BFA mov [esp+0x28], edx
    c.edx = R32(c.esi);  // 00472BFE mov edx, [esi]
    Push(c, 0x0u);  // 00472C00 push 0x00
    Push(c, 0x0u);  // 00472C02 push 0x00
    W32(c.eax, c.edx);  // 00472C04 mov [eax], edx
    CallAt(c, 0x0045A540, 0x00472C0B);  // 00472C06 call 0x0045A540
    Push(c, 0x0u);  // 00472C0B push 0x00
    CallAt(c, 0x0011E540, 0x00472C12);  // 00472C0D call 0x0011E540
    Push(c, c.edi);  // 00472C12 push edi
    CallAt(c, R32(0x922540u), 0x00472C19);  // 00472C13 call [0x00922540]
    c.esp = c.esp + 0x24u;  // 00472C19 add esp, 0x24
loc_00472C1C:
    c.ecx = R32(c.esp + 0x28u);  // 00472C1C mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 00472C20 pop edi
    c.esi = Pop(c);  // 00472C21 pop esi
    W32(c.fs_base, c.ecx);  // 00472C22 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00472C29 pop ebx
    c.esp = c.esp + 0x28u;  // 00472C2A add esp, 0x28
    return Ret(c);  // 00472C2D ret
}

// BroLvl_oran_WaitLoop_473AB0 (00473AB0): a piece of FUN_00473a20 (+0x90); the texts red_shirt; calls DynArray_Resize, Scr_Wait, ScriptString_FromText, BroLvl_oran_SpawnSquadMember, FUN_001bc150; the script interface's 0x922188, 0x922214, 0x922210; a loop; no return of its own (runs on or jumps on)
void BroLvl_oran_WaitLoop_473AB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x921D04u);  // 00473AB0 mov eax, [0x00921D04]
    c.esp = c.esp - 0x8u;  // 00473AB5 sub esp, 0x08
    ua = c.eax;
    Push(c, c.ebx);  // 00473ABA push ebx
    Push(c, c.ebp);  // 00473ABB push ebp
    Push(c, c.esi);  // 00473ABC push esi
    Push(c, c.edi);  // 00473ABD push edi
    if (ua != 0) {  // 00473ABE jz 0x00473AC5
        c.eax = c.eax + 0x4u;  // 00473AC0 add eax, 0x04
        goto loc_00473AC7;  // 00473AC3 jmp 0x00473AC7
    }
    c.eax = 0u;  // 00473AC5 xor eax, eax
loc_00473AC7:
    c.eax = R32(c.eax);  // 00473AC7 mov eax, [eax]
    Push(c, 0x2268ED0u);  // 00473AC9 push 0x2268ED0
    Push(c, c.eax);  // 00473ACE push eax
    CallAt(c, R32(0x922188u), 0x00473AD5);  // 00473ACF call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00473AD5 add esp, 0x08
    goto loc_00473AE0;  // 00473AD8 jmp 0x00473AE0
loc_00473AE0:
    c.eax = R32(0x921D04u);  // 00473AE0 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x94Cu);  // 00473AE5 mov ecx, [eax+0x94C]
    Push(c, c.ecx);  // 00473AEB push ecx
    CallAt(c, R32(0x922214u), 0x00473AF2);  // 00473AEC call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00473AF2 add esp, 0x04
    if (c.eax == 0) goto loc_00473CE9;  // 00473AF7 jz 0x00473CE9
    c.ebx = R32(0x921D04u);  // 00473AFD mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x8D0u);  // 00473B03 mov eax, [ebx+0x8D0]
    c.edx = 0u;  // 00473B09 xor edx, edx
    c.esi = 0u;  // 00473B0B xor esi, esi
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00473B0F setnle dl
    c.eax = c.edx;  // 00473B12 mov eax, edx
    if (c.eax == 0) goto loc_00473CE9;  // 00473B16 jz 0x00473CE9
    c.esp = c.esp;  // 00473B1C lea esp, [esp]
loc_00473B20:
    c.eax = R32(c.ebx + 0x8D0u);  // 00473B20 mov eax, [ebx+0x8D0]
    c.ebx = c.ebx + 0x8C8u;  // 00473B26 add ebx, 0x8C8
    if (c.esi >= c.eax) {  // 00473B2E jb 0x00473B3F
        c.eax = c.esi + 0x1u;  // 00473B30 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00473B33 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00473B36 push ecx
        Push(c, c.eax);  // 00473B37 push eax
        c.ecx = c.ebx;  // 00473B38 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00473B3F);  // 00473B3A call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00473B3F mov eax, [ebx]
    c.edi = c.esi * 4;  // 00473B41 lea edi, [esi*4]
    c.eax = c.eax + c.edi;  // 00473B48 add eax, edi
    c.eax = R32(c.eax);  // 00473B4A mov eax, [eax]
    Push(c, c.eax);  // 00473B4C push eax
    CallAt(c, R32(0x922210u), 0x00473B53);  // 00473B4D call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00473B53 add esp, 0x04
    if (c.eax != 0) {  // 00473B58 jz 0x00473B93
        c.ebx = R32(0x921D04u);  // 00473B5A mov ebx, [0x00921D04]
        c.eax = R32(c.ebx + 0x8D0u);  // 00473B60 mov eax, [ebx+0x8D0]
        c.ebx = c.ebx + 0x8C8u;  // 00473B66 add ebx, 0x8C8
        if (c.esi >= c.eax) {  // 00473B6E jb 0x00473B7F
            c.eax = c.esi + 0x1u;  // 00473B70 lea eax, [esi+0x01]
            c.edx = c.eax + 0x3u;  // 00473B73 lea edx, [eax+0x03]
            Push(c, c.edx);  // 00473B76 push edx
            Push(c, c.eax);  // 00473B77 push eax
            c.ecx = c.ebx;  // 00473B78 mov ecx, ebx
            CallAt(c, 0x00015A90, 0x00473B7F);  // 00473B7A call 0x00015A90
        }
        c.eax = R32(c.ebx);  // 00473B7F mov eax, [ebx]
        c.eax = c.eax + c.edi;  // 00473B81 add eax, edi
        c.eax = R32(c.eax);  // 00473B83 mov eax, [eax]
        Push(c, c.eax);  // 00473B85 push eax
        CallAt(c, R32(0x922214u), 0x00473B8C);  // 00473B86 call [0x00922214]
        c.esp = c.esp + 0x4u;  // 00473B8C add esp, 0x04
        if (c.eax != 0) goto loc_00473BEE;  // 00473B91 jnz 0x00473BEE
    }
    c.ebx = R32(0x921D04u);  // 00473B93 mov ebx, [0x00921D04]
    if (int32_t(c.esi) < int32_t(R32(c.ebx + 0x980u))) goto loc_00473C15;  // 00473B9F jl 0x00473C15
    c.ecx = R32(c.ebx + 0x8D0u);  // 00473BA1 mov ecx, [ebx+0x8D0]
    ua = c.esi; ub = c.ecx;
    c.edi = c.ebx + 0x8D0u;  // 00473BA9 lea edi, [ebx+0x8D0]
    c.edx = c.esi;  // 00473BAF mov edx, esi
    if (ua >= ub) goto loc_00473BF4;  // 00473BB1 jnb 0x00473BF4
    c.eax = R32(c.ebx + 0x8C8u);  // 00473BB3 mov eax, [ebx+0x8C8]
    c.ecx = c.eax + c.ecx * 4;  // 00473BB9 lea ecx, [eax+ecx*4]
    if (c.eax == c.ecx) goto loc_00473BF4;  // 00473BBE jz 0x00473BF4
loc_00473BC0:
    if (c.edx != 0) {  // 00473BC2 jz 0x00473BCE
        c.eax = c.eax + 0x4u;  // 00473BC4 add eax, 0x04
        c.edx = c.edx - 1u;  // 00473BC7 dec edx
        if (c.eax != c.ecx) goto loc_00473BC0;  // 00473BCA jnz 0x00473BC0
        goto loc_00473BF4;  // 00473BCC jmp 0x00473BF4
    }
    if (c.eax == c.ecx) goto loc_00473BF4;  // 00473BD0 jz 0x00473BF4
    c.ecx = c.ecx + 0xFFFFFFFCu;  // 00473BD2 add ecx, 0xFFFFFFFC
    if (c.eax == c.ecx) goto loc_00473BEC;  // 00473BD7 jz 0x00473BEC
    c.esp = c.esp;  // 00473BD9 lea esp, [esp]
loc_00473BE0:
    c.edx = R32(c.eax + 0x4u);  // 00473BE0 mov edx, [eax+0x04]
    W32(c.eax, c.edx);  // 00473BE3 mov [eax], edx
    c.eax = c.eax + 0x4u;  // 00473BE5 add eax, 0x04
    if (c.eax != c.ecx) goto loc_00473BE0;  // 00473BEA jnz 0x00473BE0
loc_00473BEC:
    W32(c.edi, R32(c.edi) - 1u);  // 00473BEC dec [edi]
loc_00473BEE:
    c.ebx = R32(0x921D04u);  // 00473BEE mov ebx, [0x00921D04]
loc_00473BF4:
    c.eax = R32(c.ebx + 0x8D0u);  // 00473BF4 mov eax, [ebx+0x8D0]
    c.esi = c.esi + 1u;  // 00473BFA inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_00473B20;  // 00473BFD jl 0x00473B20
    Push(c, 0x40000000u);  // 00473C03 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00473C0D);  // 00473C08 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00473C0D add esp, 0x04
    goto loc_00473AE0;  // 00473C10 jmp 0x00473AE0
loc_00473C15:
    Push(c, c.ecx);  // 00473C15 push ecx
    W32(c.esp + 0x14u, c.esp);  // 00473C16 mov [esp+0x14], esp
    c.eax = c.esp;  // 00473C1A mov eax, esp
    Push(c, c.ecx);  // 00473C1C push ecx
    c.ecx = c.esp;  // 00473C1D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00473C1F mov [esp+0x18], esp
    Push(c, 0x7F9690u);  // 00473C23 push 0x7F9690
    W8(c.eax, uint8_t(0x1u));  // 00473C28 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00473C30);  // 00473C2B call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 00473C30 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00473C34 push eax
    CallAt(c, 0x00473A20, 0x00473C3A);  // 00473C35 call 0x00473A20
    c.edi = R32(0x921D04u);  // 00473C3A mov edi, [0x00921D04]
    c.edi = c.edi + 0x8C8u;  // 00473C40 add edi, 0x8C8
    c.ebp = c.eax;  // 00473C46 mov ebp, eax
    c.eax = R32(c.edi + 0x8u);  // 00473C48 mov eax, [edi+0x08]
    c.esp = c.esp + 0xCu;  // 00473C4B add esp, 0x0C
    if (c.esi >= c.eax) {  // 00473C50 jb 0x00473C61
        c.ecx = c.esi + 0x4u;  // 00473C52 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00473C55 push ecx
        c.edx = c.esi + 0x1u;  // 00473C56 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00473C59 push edx
        c.ecx = c.edi;  // 00473C5A mov ecx, edi
        CallAt(c, 0x00015A90, 0x00473C61);  // 00473C5C call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00473C61 mov eax, [edi]
    c.ecx = R32(c.ebp);  // 00473C63 mov ecx, [ebp]
    c.ebx = c.esi * 4;  // 00473C66 lea ebx, [esi*4]
    c.eax = c.eax + c.ebx;  // 00473C6D add eax, ebx
    W32(c.eax, c.ecx);  // 00473C6F mov [eax], ecx
    c.edi = R32(0x921D04u);  // 00473C71 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x8D0u);  // 00473C77 mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 00473C7D add edi, 0x8C8
    if (c.esi >= c.eax) {  // 00473C85 jb 0x00473C96
        c.edx = c.esi + 0x4u;  // 00473C87 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00473C8A push edx
        c.eax = c.esi + 0x1u;  // 00473C8B lea eax, [esi+0x01]
        Push(c, c.eax);  // 00473C8E push eax
        c.ecx = c.edi;  // 00473C8F mov ecx, edi
        CallAt(c, 0x00015A90, 0x00473C96);  // 00473C91 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00473C96 mov eax, [edi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00473C98 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00473C9B add eax, ebx
    Push(c, c.ecx);  // 00473C9D push ecx
    CallAt(c, R32(0x922214u), 0x00473CA4);  // 00473C9E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00473CA4 add esp, 0x04
    if (c.eax == 0) goto loc_00473CE9;  // 00473CA9 jz 0x00473CE9
    c.eax = R32(0x921D04u);  // 00473CAB mov eax, [0x00921D04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x15Cu)));  // 00473CB0 mov cl, byte ptr [eax+0x15C]
    if ((c.ecx & 0xFF) == 0) goto loc_00473CE9;  // 00473CB8 jz 0x00473CE9
    c.edi = c.eax + 0x8C8u;  // 00473CBA lea edi, [eax+0x8C8]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00473CC3 jb 0x00473CD2
        c.edx = c.esi + 0x4u;  // 00473CC5 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00473CC8 push edx
        c.esi = c.esi + 1u;  // 00473CC9 inc esi
        Push(c, c.esi);  // 00473CCA push esi
        c.ecx = c.edi;  // 00473CCB mov ecx, edi
        CallAt(c, 0x00015A90, 0x00473CD2);  // 00473CCD call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00473CD2 mov eax, [edi]
    Push(c, c.ecx);  // 00473CD4 push ecx
    c.eax = c.eax + c.ebx;  // 00473CD5 add eax, ebx
    c.eax = R32(c.eax);  // 00473CD7 mov eax, [eax]
    c.ecx = c.esp;  // 00473CD9 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00473CDB mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 00473CDF mov [ecx], eax
    CallAt(c, 0x001BC150, 0x00473CE6);  // 00473CE1 call 0x001BC150
    c.esp = c.esp + 0x4u;  // 00473CE6 add esp, 0x04
loc_00473CE9:
    Push(c, 0x40000000u);  // 00473CE9 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00473CF3);  // 00473CEE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00473CF3 add esp, 0x04
    goto loc_00473AE0;  // 00473CF6 jmp 0x00473AE0
}

// BroLvl_oran_SetCutsceneModels_WaitFrames_476320 (00476320): the texts hawkins, bloomfield, kelly, denley, oran_Cutscene, c_hawkafr1_lod0, c_brookafr1_lod0, c_kellyafr1_lod0, c_vicafr1_lod0; calls ScriptString_FromText, BroLvl_oran_SpawnSquadMember_473990, DynArray_Resize, ScriptString_Release, Scr_WaitFrames; the script interface's 0x922494, 0x922548; an SEH frame
void BroLvl_oran_SetCutsceneModels_WaitFrames_476320(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00476320 push 0xFFFFFFFF
    Push(c, 0x3401FEu);  // 00476322 push 0x3401FE
    c.eax = R32(c.fs_base);  // 00476327 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047632D push eax
    W32(c.fs_base, c.esp);  // 0047632E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00476335 sub esp, 0x08
    Push(c, c.ebx);  // 00476338 push ebx
    Push(c, c.esi);  // 00476339 push esi
    Push(c, c.edi);  // 0047633A push edi
    Push(c, c.ecx);  // 0047633B push ecx
    c.ecx = c.esp;  // 0047633C mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0047633E mov [esp+0x10], esp
    Push(c, 0x7F96D8u);  // 00476342 push 0x7F96D8
    CallAt(c, 0x0011EB50, 0x0047634C);  // 00476347 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0047634C lea eax, [esp+0x10]
    Push(c, c.eax);  // 00476350 push eax
    CallAt(c, 0x00473990, 0x00476356);  // 00476351 call 0x00473990
    c.esi = R32(0x921D04u);  // 00476356 mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 0047635C add esi, 0x8C8
    c.edi = c.eax;  // 00476362 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 00476364 mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 00476367 add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 0047636C jnbe 0x00476379
        Push(c, 0x4u);  // 0047636E push 0x04
        Push(c, 0x1u);  // 00476370 push 0x01
        c.ecx = c.esi;  // 00476372 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00476379);  // 00476374 call 0x00015A90
    }
    c.ecx = R32(c.edi);  // 00476379 mov ecx, [edi]
    c.esi = R32(c.esi);  // 0047637B mov esi, [esi]
    Push(c, c.ecx);  // 0047637D push ecx
    W32(c.esi, c.ecx);  // 0047637E mov [esi], ecx
    c.ecx = c.esp;  // 00476380 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00476382 mov [esp+0x10], esp
    Push(c, 0x7F602Cu);  // 00476386 push 0x7F602C
    CallAt(c, 0x0011EB50, 0x00476390);  // 0047638B call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 00476390 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00476394 push edx
    CallAt(c, 0x00473990, 0x0047639A);  // 00476395 call 0x00473990
    c.esi = R32(0x921D04u);  // 0047639A mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 004763A0 add esi, 0x8C8
    c.edi = c.eax;  // 004763A6 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004763A8 mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 004763AB add esp, 0x08
    if (c.eax <= 0x1u) {  // 004763B1 jnbe 0x004763BE
        Push(c, 0x5u);  // 004763B3 push 0x05
        Push(c, 0x2u);  // 004763B5 push 0x02
        c.ecx = c.esi;  // 004763B7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004763BE);  // 004763B9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004763BE mov eax, [esi]
    c.ecx = R32(c.edi);  // 004763C0 mov ecx, [edi]
    Push(c, c.ecx);  // 004763C2 push ecx
    c.eax = c.eax + 0x4u;  // 004763C3 add eax, 0x04
    W32(c.eax, c.ecx);  // 004763C6 mov [eax], ecx
    c.ecx = c.esp;  // 004763C8 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004763CA mov [esp+0x10], esp
    Push(c, 0x7F6024u);  // 004763CE push 0x7F6024
    CallAt(c, 0x0011EB50, 0x004763D8);  // 004763D3 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 004763D8 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004763DC push edx
    CallAt(c, 0x00473990, 0x004763E2);  // 004763DD call 0x00473990
    c.esi = R32(0x921D04u);  // 004763E2 mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 004763E8 add esi, 0x8C8
    c.edi = c.eax;  // 004763EE mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004763F0 mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 004763F3 add esp, 0x08
    if (c.eax <= 0x2u) {  // 004763F9 jnbe 0x00476406
        Push(c, 0x6u);  // 004763FB push 0x06
        Push(c, 0x3u);  // 004763FD push 0x03
        c.ecx = c.esi;  // 004763FF mov ecx, esi
        CallAt(c, 0x00015A90, 0x00476406);  // 00476401 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00476406 mov eax, [esi]
    c.ecx = R32(c.edi);  // 00476408 mov ecx, [edi]
    Push(c, c.ecx);  // 0047640A push ecx
    c.eax = c.eax + 0x8u;  // 0047640B add eax, 0x08
    W32(c.eax, c.ecx);  // 0047640E mov [eax], ecx
    c.ecx = c.esp;  // 00476410 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00476412 mov [esp+0x10], esp
    Push(c, 0x7F96C0u);  // 00476416 push 0x7F96C0
    CallAt(c, 0x0011EB50, 0x00476420);  // 0047641B call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 00476420 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00476424 push edx
    CallAt(c, 0x00473990, 0x0047642A);  // 00476425 call 0x00473990
    c.esi = R32(0x921D04u);  // 0047642A mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 00476430 add esi, 0x8C8
    c.edi = c.eax;  // 00476436 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 00476438 mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 0047643B add esp, 0x08
    if (c.eax <= 0x3u) {  // 00476441 jnbe 0x0047644E
        Push(c, 0x7u);  // 00476443 push 0x07
        Push(c, 0x4u);  // 00476445 push 0x04
        c.ecx = c.esi;  // 00476447 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0047644E);  // 00476449 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0047644E mov eax, [esi]
    c.ecx = R32(c.edi);  // 00476450 mov ecx, [edi]
    c.eax = c.eax + 0xCu;  // 00476452 add eax, 0x0C
    W32(c.eax, c.ecx);  // 00476455 mov [eax], ecx
    Push(c, 0x7F9000u);  // 00476457 push 0x7F9000
    c.ecx = c.esp + 0x10u;  // 0047645C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00476465);  // 00476460 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 00476465 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00476469 push edx
    W32(c.esp + 0x20u, 0x0u);  // 0047646A mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x922494u), 0x00476478);  // 00476472 call [0x00922494]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00476478 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 0047647B add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 0047647E lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00476482 mov edi, eax
    W32(c.esp + 0x1Cu, c.ebx);  // 00476484 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x0047648D);  // 00476488 call 0x0011D640
    Push(c, 0x7F9048u);  // 0047648D push 0x7F9048
    c.ecx = c.esp + 0x10u;  // 00476492 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0047649B);  // 00476496 call 0x0011EB50
    c.esi = R32(0x921D04u);  // 0047649B mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004764A1 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004764A7 add esi, 0x8C8
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0x1u);  // 004764AF mov dword ptr [esp+0x1C], 0x01
    if (int32_t(ua) == 0) {  // 004764B7 jnbe 0x004764C4
        Push(c, 0x4u);  // 004764B9 push 0x04
        Push(c, 0x1u);  // 004764BB push 0x01
        c.ecx = c.esi;  // 004764BD mov ecx, esi
        CallAt(c, 0x00015A90, 0x004764C4);  // 004764BF call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004764C4 mov esi, [esi]
    c.eax = R32(c.esi);  // 004764C6 mov eax, [esi]
    Push(c, c.edi);  // 004764C8 push edi
    c.ecx = c.esp + 0x10u;  // 004764C9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004764CD push ecx
    Push(c, c.eax);  // 004764CE push eax
    CallAt(c, R32(0x922548u), 0x004764D5);  // 004764CF call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004764D5 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 004764D8 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.ebx);  // 004764DC mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x004764E5);  // 004764E0 call 0x0011D640
    Push(c, 0x7F9034u);  // 004764E5 push 0x7F9034
    c.ecx = c.esp + 0x10u;  // 004764EA lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004764F3);  // 004764EE call 0x0011EB50
    c.esi = R32(0x921D04u);  // 004764F3 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004764F9 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004764FF add esi, 0x8C8
    ua = c.eax; ub = 0x1u;
    W32(c.esp + 0x1Cu, 0x2u);  // 00476508 mov dword ptr [esp+0x1C], 0x02
    if (ua <= ub) {  // 00476510 jnbe 0x0047651D
        Push(c, 0x5u);  // 00476512 push 0x05
        Push(c, 0x2u);  // 00476514 push 0x02
        c.ecx = c.esi;  // 00476516 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0047651D);  // 00476518 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0047651D mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 0047651F add eax, 0x04
    c.eax = R32(c.eax);  // 00476522 mov eax, [eax]
    Push(c, c.edi);  // 00476524 push edi
    c.edx = c.esp + 0x10u;  // 00476525 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00476529 push edx
    Push(c, c.eax);  // 0047652A push eax
    CallAt(c, R32(0x922548u), 0x00476531);  // 0047652B call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00476531 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00476534 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.ebx);  // 00476538 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x00476541);  // 0047653C call 0x0011D640
    Push(c, 0x7F9020u);  // 00476541 push 0x7F9020
    c.ecx = c.esp + 0x10u;  // 00476546 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0047654F);  // 0047654A call 0x0011EB50
    c.esi = R32(0x921D04u);  // 0047654F mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00476555 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 0047655B add esi, 0x8C8
    ua = c.eax; ub = 0x2u;
    W32(c.esp + 0x1Cu, 0x3u);  // 00476564 mov dword ptr [esp+0x1C], 0x03
    if (ua <= ub) {  // 0047656C jnbe 0x00476579
        Push(c, 0x6u);  // 0047656E push 0x06
        Push(c, 0x3u);  // 00476570 push 0x03
        c.ecx = c.esi;  // 00476572 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00476579);  // 00476574 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00476579 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 0047657B add eax, 0x08
    c.eax = R32(c.eax);  // 0047657E mov eax, [eax]
    Push(c, c.edi);  // 00476580 push edi
    c.ecx = c.esp + 0x10u;  // 00476581 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00476585 push ecx
    Push(c, c.eax);  // 00476586 push eax
    CallAt(c, R32(0x922548u), 0x0047658D);  // 00476587 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0047658D add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00476590 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.ebx);  // 00476594 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x0047659D);  // 00476598 call 0x0011D640
    Push(c, 0x7F9010u);  // 0047659D push 0x7F9010
    c.ecx = c.esp + 0x14u;  // 004765A2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004765AB);  // 004765A6 call 0x0011EB50
    c.esi = R32(0x921D04u);  // 004765AB mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004765B1 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004765B7 add esi, 0x8C8
    ua = c.eax; ub = 0x3u;
    W32(c.esp + 0x1Cu, 0x4u);  // 004765C0 mov dword ptr [esp+0x1C], 0x04
    if (ua <= ub) {  // 004765C8 jnbe 0x004765D5
        Push(c, 0x7u);  // 004765CA push 0x07
        Push(c, 0x4u);  // 004765CC push 0x04
        c.ecx = c.esi;  // 004765CE mov ecx, esi
        CallAt(c, 0x00015A90, 0x004765D5);  // 004765D0 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004765D5 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 004765D7 add eax, 0x0C
    c.eax = R32(c.eax);  // 004765DA mov eax, [eax]
    Push(c, c.edi);  // 004765DC push edi
    c.edx = c.esp + 0x14u;  // 004765DD lea edx, [esp+0x14]
    Push(c, c.edx);  // 004765E1 push edx
    Push(c, c.eax);  // 004765E2 push eax
    CallAt(c, R32(0x922548u), 0x004765E9);  // 004765E3 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004765E9 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004765EC lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.ebx);  // 004765F0 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x004765F9);  // 004765F4 call 0x0011D640
    Push(c, 0x0u);  // 004765F9 push 0x00
    CallAt(c, 0x0011E540, 0x00476600);  // 004765FB call 0x0011E540
    c.ecx = R32(c.esp + 0x18u);  // 00476600 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 00476604 add esp, 0x04
    c.edi = Pop(c);  // 00476607 pop edi
    c.esi = Pop(c);  // 00476608 pop esi
    W32(c.fs_base, c.ecx);  // 00476609 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00476610 pop ebx
    c.esp = c.esp + 0x14u;  // 00476611 add esp, 0x14
    return Ret(c);  // 00476614 ret
}

// BroLvl_oran_Event1MgGuy_WaitLoop_476A50 (00476A50): the texts event1_mg1_spawner, mg1guy, event1_mg1; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_GetArgStrings, DynArray_Resize, Mission_Call128430_Undef, Scr_WaitFrames, Scr_Free; the script interface's 0x9221C4, 0x9221A4, 0x922540, 0x922214, 0x922210; a loop; an SEH frame
void BroLvl_oran_Event1MgGuy_WaitLoop_476A50(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00476A50 push 0xFFFFFFFF
    Push(c, 0x340294u);  // 00476A52 push 0x340294
    c.eax = R32(c.fs_base);  // 00476A57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00476A5D push eax
    W32(c.fs_base, c.esp);  // 00476A5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00476A65 sub esp, 0x20
    Push(c, c.ebx);  // 00476A68 push ebx
    Push(c, c.ebp);  // 00476A69 push ebp
    Push(c, c.esi);  // 00476A6A push esi
    Push(c, c.edi);  // 00476A6B push edi
    Push(c, 0x7F9C54u);  // 00476A6C push 0x7F9C54
    c.ecx = c.esp + 0x14u;  // 00476A71 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00476A7A);  // 00476A75 call 0x0011EB50
    c.ebx = 0u;  // 00476A7A xor ebx, ebx
    Push(c, c.ebx);  // 00476A7C push ebx
    Push(c, c.ebx);  // 00476A7D push ebx
    Push(c, c.ebx);  // 00476A7E push ebx
    c.eax = c.esp + 0x1Cu;  // 00476A7F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00476A83 push 0xD786B4C
    Push(c, c.eax);  // 00476A88 push eax
    W32(c.esp + 0x4Cu, c.ebx);  // 00476A89 mov [esp+0x4C], ebx
    CallAt(c, R32(0x9221C4u), 0x00476A93);  // 00476A8D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00476A93 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00476A96 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00476A9A mov esi, eax
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00476A9C mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00476AA9);  // 00476AA4 call 0x0011D640
    Push(c, 0xC34930Du);  // 00476AA9 push 0xC34930D
    Push(c, c.esi);  // 00476AAE push esi
    CallAt(c, R32(0x9221A4u), 0x00476AB5);  // 00476AAF call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 00476AB5 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00476ABF);  // 00476ABA call 0x0011E4F0
    Push(c, c.esi);  // 00476ABF push esi
    CallAt(c, R32(0x922540u), 0x00476AC6);  // 00476AC0 call [0x00922540]
    c.esp = c.esp + 0x10u;  // 00476AC6 add esp, 0x10
    W32(c.esp + 0x18u, c.ebx);  // 00476AC9 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00476ACD mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 00476AD1 mov [esp+0x20], ebx
    c.esi = 0x1u;  // 00476AD5 mov esi, 0x01
    Push(c, 0x7F9C4Cu);  // 00476ADA push 0x7F9C4C
    c.ecx = c.esp + 0x14u;  // 00476ADF lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.esi);  // 00476AE3 mov [esp+0x3C], esi
    CallAt(c, 0x0011EB50, 0x00476AEC);  // 00476AE7 call 0x0011EB50
    Push(c, c.ebx);  // 00476AEC push ebx
    c.ecx = c.esp + 0x1Cu;  // 00476AED lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00476AF1 push ecx
    c.eax = 0xD786B4Cu;  // 00476AF2 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00476AF7 push eax
    c.edx = c.esp + 0x1Cu;  // 00476AF8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00476AFC push edx
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 00476AFD mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011F5D0, 0x00476B07);  // 00476B02 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00476B07 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00476B0A lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00476B0E mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x00476B18);  // 00476B13 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 00476B18 mov ecx, [esp+0x20]
    c.eax = 0u;  // 00476B1C xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00476B20 setnle al
    if (c.eax == c.ebx) goto loc_00476C45;  // 00476B25 jz 0x00476C45
    c.edi = 0u;  // 00476B2B xor edi, edi
    c.ecx = c.ecx;  // 00476B2D lea ecx, [ecx]
loc_00476B30:
    c.ebp = c.esi - 0x1u;  // 00476B30 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00476B35 jnb 0x00476B3F
        c.eax = R32(c.esp + 0x18u);  // 00476B37 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 00476B3B add eax, edi
        goto loc_00476B54;  // 00476B3D jmp 0x00476B54
    }
    c.ecx = c.esi + 0x3u;  // 00476B3F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00476B42 push ecx
    Push(c, c.esi);  // 00476B43 push esi
    c.ecx = c.esp + 0x20u;  // 00476B44 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00476B4D);  // 00476B48 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00476B4D mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 00476B51 lea eax, [edi+edx*1]
loc_00476B54:
    c.eax = R32(c.eax);  // 00476B54 mov eax, [eax]
    Push(c, c.eax);  // 00476B56 push eax
    CallAt(c, R32(0x922214u), 0x00476B5D);  // 00476B57 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00476B5D add esp, 0x04
    if (c.eax == 0) goto loc_00476C2B;  // 00476B62 jz 0x00476C2B
    if (c.ebp < R32(c.esp + 0x20u)) {  // 00476B6C jnb 0x00476B77
        c.ecx = R32(c.esp + 0x18u);  // 00476B6E mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 00476B72 lea eax, [edi+ecx*1]
        goto loc_00476B8B;  // 00476B75 jmp 0x00476B8B
    }
    c.edx = c.esi + 0x3u;  // 00476B77 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00476B7A push edx
    Push(c, c.esi);  // 00476B7B push esi
    c.ecx = c.esp + 0x20u;  // 00476B7C lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00476B85);  // 00476B80 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 00476B85 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 00476B89 add eax, edi
loc_00476B8B:
    c.eax = R32(c.eax);  // 00476B8B mov eax, [eax]
    Push(c, c.eax);  // 00476B8D push eax
    CallAt(c, R32(0x922210u), 0x00476B94);  // 00476B8E call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00476B94 add esp, 0x04
    if (c.eax == 0) goto loc_00476C2B;  // 00476B99 jz 0x00476C2B
    LoadSS(c, 0, R32(0x7F6180u));  // 00476B9F movss xmm0, dword ptr [0x007F6180]
    Push(c, c.ecx);  // 00476BA7 push ecx
    c.eax = c.esp;  // 00476BA8 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00476BAA movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB34u));  // 00476BAE movss xmm0, dword ptr [0x0083EB34]
    ua = c.ebp; ub = R32(c.esp + 0x24u);
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00476BBA movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x83EB28u));  // 00476BC0 movss xmm0, dword ptr [0x0083EB28]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00476BC8 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00476BCE movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x18u, c.esp);  // 00476BD6 mov [esp+0x18], esp
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00476BDA movss [esp+0x30], xmm0
    if (ua < ub) {  // 00476BE0 jnb 0x00476BEB
        c.ecx = R32(c.esp + 0x1Cu);  // 00476BE2 mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 00476BE6 lea eax, [edi+ecx*1]
        goto loc_00476BFF;  // 00476BE9 jmp 0x00476BFF
    }
    c.edx = c.esi + 0x3u;  // 00476BEB lea edx, [esi+0x03]
    Push(c, c.edx);  // 00476BEE push edx
    Push(c, c.esi);  // 00476BEF push esi
    c.ecx = c.esp + 0x24u;  // 00476BF0 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00476BF9);  // 00476BF4 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 00476BF9 mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 00476BFD add eax, edi
loc_00476BFF:
    c.edx = R32(c.esp + 0x28u);  // 00476BFF mov edx, [esp+0x28]
    c.eax = R32(c.eax);  // 00476C03 mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 00476C05 sub esp, 0x0C
    c.ecx = c.esp;  // 00476C08 mov ecx, esp
    W32(c.ecx, c.edx);  // 00476C0A mov [ecx], edx
    c.edx = R32(c.esp + 0x38u);  // 00476C0C mov edx, [esp+0x38]
    W32(c.ecx + 0x4u, c.edx);  // 00476C10 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x3Cu);  // 00476C13 mov edx, [esp+0x3C]
    Push(c, c.ecx);  // 00476C17 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00476C18 mov [ecx+0x08], edx
    c.ecx = c.esp;  // 00476C1B mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00476C1D mov [esp+0x28], esp
    W32(c.ecx, c.eax);  // 00476C21 mov [ecx], eax
    CallAt(c, 0x00132B40, 0x00476C28);  // 00476C23 call 0x00132B40
    c.esp = c.esp + 0x14u;  // 00476C28 add esp, 0x14
loc_00476C2B:
    c.ecx = R32(c.esp + 0x20u);  // 00476C2B mov ecx, [esp+0x20]
    c.esi = c.esi + 1u;  // 00476C2F inc esi
    c.eax = 0u;  // 00476C30 xor eax, eax
    c.edi = c.edi + 0x4u;  // 00476C32 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00476C35 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00476C3A setl al
    if (c.eax != c.ebx) goto loc_00476B30;  // 00476C3F jnz 0x00476B30
loc_00476C45:
    Push(c, c.ebx);  // 00476C45 push ebx
    CallAt(c, 0x0011E540, 0x00476C4B);  // 00476C46 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00476C4B add esp, 0x04
    Push(c, 0x7F9C40u);  // 00476C4E push 0x7F9C40
    c.ecx = c.esp + 0x18u;  // 00476C53 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00476C5C);  // 00476C57 call 0x0011EB50
    Push(c, c.ebx);  // 00476C5C push ebx
    Push(c, c.ebx);  // 00476C5D push ebx
    Push(c, c.ebx);  // 00476C5E push ebx
    c.eax = c.esp + 0x20u;  // 00476C5F lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00476C63 push 0xD786B4C
    Push(c, c.eax);  // 00476C68 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 00476C69 mov byte ptr [esp+0x4C], 0x03
    CallAt(c, R32(0x9221C4u), 0x00476C74);  // 00476C6E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00476C74 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00476C77 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00476C7B mov esi, eax
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00476C7D mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x00476C87);  // 00476C82 call 0x0011D640
    Push(c, c.esi);  // 00476C87 push esi
    CallAt(c, R32(0x922540u), 0x00476C8E);  // 00476C88 call [0x00922540]
    c.eax = R32(c.esp + 0x1Cu);  // 00476C8E mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00476C92 add esp, 0x04
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00476C97 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 00476C9F jz 0x00476CAA
        Push(c, c.eax);  // 00476CA1 push eax
        CallAt(c, 0x002F5E10, 0x00476CA7);  // 00476CA2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00476CA7 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 00476CAA mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 00476CAE pop edi
    c.esi = Pop(c);  // 00476CAF pop esi
    c.ebp = Pop(c);  // 00476CB0 pop ebp
    W32(c.fs_base, c.ecx);  // 00476CB1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00476CB8 pop ebx
    c.esp = c.esp + 0x2Cu;  // 00476CB9 add esp, 0x2C
    return Ret(c);  // 00476CBC ret
}

// BroLvl_oran_FlakGunners_WaitLoop_481880 (00481880): a piece of BroLvl_oran_FlakGunners (+0x360); calls ScriptString_FromRep, ScrField_Default_DBCF23C0, BroLvl_oran_AxisSafeSpots, BroLvl_oran_FacePoint, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_Wait; the script interface's 0x922188, 0x922928, 0x92216C, 0x922214, 0x922210, 0x922B20, 0x92226C, 0x9228CC; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_oran_FlakGunners_WaitLoop_481880(X86Context& c) {
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 00481880 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00481886 push 0xFFFFFFFF
    Push(c, 0x340C80u);  // 00481888 push 0x340C80
    Push(c, c.eax);  // 0048188D push eax
    W32(c.fs_base, c.esp);  // 0048188E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x7Cu;  // 00481895 sub esp, 0x7C
    Push(c, c.ebp);  // 00481898 push ebp
    c.ebp = R32(c.esp + 0x90u);  // 00481899 mov ebp, [esp+0x90]
    Push(c, c.esi);  // 004818A0 push esi
    Push(c, c.edi);  // 004818A1 push edi
    Push(c, 0xD379F522u);  // 004818A2 push 0xD379F522
    Push(c, c.ebp);  // 004818A7 push ebp
    CallAt(c, R32(0x922188u), 0x004818AE);  // 004818A8 call [0x00922188]
    Push(c, 0x6730AE8u);  // 004818AE push 0x6730AE8
    Push(c, c.ebp);  // 004818B3 push ebp
    CallAt(c, R32(0x922188u), 0x004818BA);  // 004818B4 call [0x00922188]
    Push(c, 0xCu);  // 004818BA push 0x0C
    CallAt(c, R32(0x922928u), 0x004818C2);  // 004818BC call [0x00922928]
    c.esp = c.esp + 0x14u;  // 004818C2 add esp, 0x14
    if (c.eax != 0) {  // 004818C7 jz 0x004818DB
        W32(c.eax, 0x7F5BA0u);  // 004818C9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x472860u);  // 004818CF mov dword ptr [eax+0x04], 0x472860
        W32(c.eax + 0x8u, c.ebp);  // 004818D6 mov [eax+0x08], ebp
        goto loc_004818DD;  // 004818D9 jmp 0x004818DD
    }
    c.eax = 0u;  // 004818DB xor eax, eax
loc_004818DD:
    Push(c, 0x0u);  // 004818DD push 0x00
    Push(c, c.eax);  // 004818DF push eax
    Push(c, c.ebp);  // 004818E0 push ebp
    Push(c, 0x0u);  // 004818E1 push 0x00
    Push(c, 0x0u);  // 004818E3 push 0x00
    Push(c, 0x0u);  // 004818E5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004818ED);  // 004818E7 call [0x0092216C]
    LoadSS(c, 0, R32(0x922EB8u));  // 004818ED movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x18u;  // 004818F5 add esp, 0x18
    Push(c, 0x0u);  // 004818F8 push 0x00
    c.ecx = c.esp + 0x88u;  // 004818FA lea ecx, [esp+0x88]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00481901 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00481907 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0048190D movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, 0x0u);  // 00481913 mov dword ptr [esp+0x78], 0x00
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0048191B movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 00481921 movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0048192A movss [esp+0x84], xmm0
    CallAt(c, 0x0011D5D0, 0x00481938);  // 00481933 call 0x0011D5D0
    W32(c.esp + 0x90u, 0x0u);  // 00481938 mov dword ptr [esp+0x90], 0x00
loc_00481943:
    Push(c, c.ecx);  // 00481943 push ecx
    c.eax = c.esp;  // 00481944 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00481946 mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 0048194A mov [eax], ebp
    CallAt(c, 0x0012D210, 0x00481951);  // 0048194C call 0x0012D210
    W8(c.eax, uint8_t(0x0u));  // 00481951 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 00481954 mov eax, esp
    W32(c.eax, c.ebp);  // 00481956 mov [eax], ebp
    c.eax = c.esp + 0x28u;  // 00481958 lea eax, [esp+0x28]
    W32(c.esp + 0x18u, c.esp);  // 0048195C mov [esp+0x18], esp
    Push(c, c.eax);  // 00481960 push eax
    CallAt(c, 0x0047A8E0, 0x00481966);  // 00481961 call 0x0047A8E0
    c.edi = R32(c.eax);  // 00481966 mov edi, [eax]
    c.esp = c.esp + 0x8u;  // 00481968 add esp, 0x08
    goto loc_00481970;  // 0048196B jmp 0x00481970
loc_00481970:
    Push(c, c.edi);  // 00481970 push edi
    CallAt(c, R32(0x922214u), 0x00481977);  // 00481971 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00481977 add esp, 0x04
    if (c.eax == 0) goto loc_00481AE6;  // 0048197C jz 0x00481AE6
    Push(c, c.edi);  // 00481982 push edi
    CallAt(c, R32(0x922210u), 0x00481989);  // 00481983 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00481989 add esp, 0x04
    if (c.eax == 0) goto loc_00481AE6;  // 0048198E jz 0x00481AE6
    c.eax = R32(0x8C627Cu);  // 00481994 mov eax, [0x008C627C]
    W32(c.esp + 0x10u, c.eax);  // 00481999 mov [esp+0x10], eax
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0048199D movss xmm0, dword ptr [esp+0x10]
    c.ecx = c.esp + 0x4Cu;  // 004819A3 lea ecx, [esp+0x4C]
    W32(c.esp + 0x14u, c.eax);  // 004819A7 mov [esp+0x14], eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 004819AB mulss xmm0, [esp+0x14]
    Push(c, c.edi);  // 004819B1 push edi
    Push(c, c.ecx);  // 004819B2 push ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004819B3 movss [esp+0x20], xmm0
    CallAt(c, R32(0x922B20u), 0x004819BF);  // 004819B9 call [0x00922B20]
    c.edx = R32(c.eax);  // 004819BF mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 004819C1 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 004819C5 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 004819C8 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 004819CC mov edx, [eax+0x08]
    c.eax = c.esp + 0x60u;  // 004819CF lea eax, [esp+0x60]
    Push(c, c.ebp);  // 004819D3 push ebp
    Push(c, c.eax);  // 004819D4 push eax
    W32(c.esp + 0x40u, c.edx);  // 004819D5 mov [esp+0x40], edx
    CallAt(c, R32(0x922B20u), 0x004819DF);  // 004819D9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004819DF mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 004819E1 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 004819E5 mov edx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 004819E8 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 004819EC mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 004819EF lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004819F3 push ecx
    c.edx = c.esp + 0x48u;  // 004819F4 lea edx, [esp+0x48]
    Push(c, c.edx);  // 004819F8 push edx
    W32(c.esp + 0x54u, c.eax);  // 004819F9 mov [esp+0x54], eax
    CallAt(c, R32(0x92226Cu), 0x00481A03);  // 004819FD call [0x0092226C]
    c.eax = R32(c.esp + 0x30u);  // 00481A03 mov eax, [esp+0x30]
    W32(c.esp + 0x2Cu, c.eax);  // 00481A07 mov [esp+0x2C], eax
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 00481A0B fld [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 00481A0F add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00481A12 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00481A14 fstp st0
    if (da > db) {  // 00481A16 jbe 0x00481A1F
        c.eax = 0x1u;  // 00481A18 mov eax, 0x01
        goto loc_00481A21;  // 00481A1D jmp 0x00481A21
    }
    c.eax = 0u;  // 00481A1F xor eax, eax
loc_00481A21:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00481A21 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00481A2C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00481AE6;  // 00481A30 jnp 0x00481AE6
    Push(c, c.ecx);  // 00481A36 push ecx
    c.eax = c.esp;  // 00481A37 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00481A39 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00481A3D push ecx
    W32(c.eax, c.edi);  // 00481A3E mov [eax], edi
    c.eax = c.esp;  // 00481A40 mov eax, esp
    c.ecx = c.esp + 0x17u;  // 00481A42 lea ecx, [esp+0x17]
    W32(c.esp + 0x1Cu, c.esp);  // 00481A46 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00481A4A push ecx
    W32(c.eax, c.ebp);  // 00481A4B mov [eax], ebp
    CallAt(c, 0x00466C40, 0x00481A52);  // 00481A4D call 0x00466C40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00481A52 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00481A54 add esp, 0x0C
    if ((c.ecx & 0xFF) != 0) goto loc_00481AE6;  // 00481A59 jnz 0x00481AE6
    Push(c, c.ecx);  // 00481A5F push ecx
    c.eax = c.esp;  // 00481A60 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00481A62 mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 00481A66 mov [eax], ebp
    CallAt(c, 0x0012D210, 0x00481A6D);  // 00481A68 call 0x0012D210
    Push(c, c.edi);  // 00481A6D push edi
    W8(c.eax, uint8_t(0x1u));  // 00481A6E mov byte ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x00481A76);  // 00481A71 call 0x0011DB20
    c.esi = c.eax;  // 00481A76 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00481A78 add esp, 0x08
    if (c.esi == 0) {  // 00481A7D jnz 0x00481A84
        c.esi = 0x922E94u;  // 00481A7F mov esi, 0x922E94
    }
    Push(c, 0xA3E9607Cu);  // 00481A84 push 0xA3E9607C
    c.ecx = c.esi;  // 00481A89 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00481A90);  // 00481A8B call 0x0011DB70
    if (c.eax == 0) {  // 00481A92 jnz 0x00481AAF
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00481A94 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x1Cu, uint8_t((c.edx & 0xFF)));  // 00481A9A mov byte ptr [esp+0x1C], dl
        c.eax = R32(c.esp + 0x1Cu);  // 00481A9E mov eax, [esp+0x1C]
        Push(c, c.eax);  // 00481AA2 push eax
        Push(c, 0xA3E9607Cu);  // 00481AA3 push 0xA3E9607C
        c.ecx = c.esi;  // 00481AA8 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00481AAF);  // 00481AAA call 0x0011EA10
    }
    c.xmm[0] = X86Xmm{};  // 00481AAF xorps xmm0, xmm0
    c.ecx = c.esp + 0x40u;  // 00481AB2 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00481AB6 push ecx
    Push(c, c.edi);  // 00481AB7 push edi
    Push(c, c.ebp);  // 00481AB8 push ebp
    W8(c.eax, uint8_t(0x1u));  // 00481AB9 mov byte ptr [eax], 0x01
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00481ABC movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00481AC2 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00481AC8 movss [esp+0x54], xmm0
    CallAt(c, R32(0x9228CCu), 0x00481AD4);  // 00481ACE call [0x009228CC]
    Push(c, 0x3D4CCCCDu);  // 00481AD4 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x00481ADE);  // 00481AD9 call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 00481ADE add esp, 0x10
    goto loc_00481970;  // 00481AE1 jmp 0x00481970
loc_00481AE6:
    Push(c, c.edi);  // 00481AE6 push edi
    CallAt(c, R32(0x922214u), 0x00481AED);  // 00481AE7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00481AED add esp, 0x04
    if (c.eax != 0) {  // 00481AF2 jz 0x00481B36
        Push(c, c.edi);  // 00481AF4 push edi
        CallAt(c, 0x0011DB20, 0x00481AFA);  // 00481AF5 call 0x0011DB20
        c.esi = c.eax;  // 00481AFA mov esi, eax
        c.esp = c.esp + 0x4u;  // 00481AFC add esp, 0x04
        if (c.esi == 0) {  // 00481B01 jnz 0x00481B08
            c.esi = 0x922E94u;  // 00481B03 mov esi, 0x922E94
        }
        Push(c, 0xA3E9607Cu);  // 00481B08 push 0xA3E9607C
        c.ecx = c.esi;  // 00481B0D mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00481B14);  // 00481B0F call 0x0011DB70
        if (c.eax == 0) {  // 00481B16 jnz 0x00481B33
            SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00481B18 mov dl, byte ptr [0x00922ED0]
            W8(c.esp + 0x20u, uint8_t((c.edx & 0xFF)));  // 00481B1E mov byte ptr [esp+0x20], dl
            c.eax = R32(c.esp + 0x20u);  // 00481B22 mov eax, [esp+0x20]
            Push(c, c.eax);  // 00481B26 push eax
            Push(c, 0xA3E9607Cu);  // 00481B27 push 0xA3E9607C
            c.ecx = c.esi;  // 00481B2C mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00481B33);  // 00481B2E call 0x0011EA10
        }
        W8(c.eax, uint8_t(0x0u));  // 00481B33 mov byte ptr [eax], 0x00
    }
    Push(c, 0x3D4CCCCDu);  // 00481B36 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x00481B40);  // 00481B3B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00481B40 add esp, 0x04
    goto loc_00481943;  // 00481B43 jmp 0x00481943
}

// BroLvl_oran_Event4Hangar2MoveUp_Wait_492B80 (00492B80): the texts door_hanger1_lower, targetname, node_door_hanger1_lower, node_event4_hanger2_moveup_0_1, node_event4_hanger2_moveup_0_2, node_event4_hanger2_moveup_0_3; calls ScriptString_FromText, DynArray_Resize, BroLvl_oran_SoldierOpenDoor, ScriptString_Release, Scr_Wait; the script interface's 0x9221C4, 0x9221CC, 0x922688; an SEH frame
void BroLvl_oran_Event4Hangar2MoveUp_Wait_492B80(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00492B80 push 0xFFFFFFFF
    Push(c, 0x341B41u);  // 00492B82 push 0x341B41
    c.eax = R32(c.fs_base);  // 00492B87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00492B8D push eax
    W32(c.fs_base, c.esp);  // 00492B8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00492B95 sub esp, 0x18
    Push(c, c.ebx);  // 00492B98 push ebx
    Push(c, c.ebp);  // 00492B99 push ebp
    Push(c, c.esi);  // 00492B9A push esi
    Push(c, c.edi);  // 00492B9B push edi
    Push(c, 0x7FB128u);  // 00492B9C push 0x7FB128
    c.ecx = c.esp + 0x1Cu;  // 00492BA1 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00492BAA);  // 00492BA5 call 0x0011EB50
    Push(c, 0x82DDA8u);  // 00492BAA push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00492BAF lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, 0x0u);  // 00492BB3 mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011EB50, 0x00492BC0);  // 00492BBB call 0x0011EB50
    Push(c, 0x7FB110u);  // 00492BC0 push 0x7FB110
    c.ecx = c.esp + 0x14u;  // 00492BC5 lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00492BC9 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011EB50, 0x00492BD3);  // 00492BCE call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00492BD3 xorps xmm0, xmm0
    c.ebp = R32(0x922E84u);  // 00492BD6 mov ebp, [0x00922E84]
    Push(c, 0x0u);  // 00492BDC push 0x00
    Push(c, 0x0u);  // 00492BDE push 0x00
    Push(c, 0x0u);  // 00492BE0 push 0x00
    c.eax = c.esp + 0x24u;  // 00492BE2 lea eax, [esp+0x24]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00492BE6 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83EB64u));  // 00492BEC movss xmm0, dword ptr [0x0083EB64]
    Push(c, 0xD786B4Cu);  // 00492BF4 push 0xD786B4C
    Push(c, c.eax);  // 00492BF9 push eax
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 00492BFA mov byte ptr [esp+0x44], 0x02
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00492BFF movss [esp+0x34], xmm0
    CallAt(c, R32(0x9221C4u), 0x00492C0B);  // 00492C05 call [0x009221C4]
    Push(c, 0x0u);  // 00492C0B push 0x00
    Push(c, 0x0u);  // 00492C0D push 0x00
    c.ecx = c.esp + 0x30u;  // 00492C0F lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00492C13 push ecx
    c.edx = c.esp + 0x30u;  // 00492C14 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00492C18 push edx
    c.ebx = c.eax;  // 00492C19 mov ebx, eax
    CallAt(c, R32(0x9221CCu), 0x00492C21);  // 00492C1B call [0x009221CC]
    c.esi = c.eax;  // 00492C21 mov esi, eax
    c.esp = c.esp + 0x24u;  // 00492C23 add esp, 0x24
    if (c.esi == 0xFFFFFFFFu) {  // 00492C29 jnz 0x00492C2D
        c.esi = 0u;  // 00492C2B xor esi, esi
    }
    c.edi = R32(0x921D04u);  // 00492C2D mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x8D0u);  // 00492C33 mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 00492C39 add edi, 0x8C8
    if (c.eax <= 0x1u) {  // 00492C42 jnbe 0x00492C4F
        Push(c, 0x5u);  // 00492C44 push 0x05
        Push(c, 0x2u);  // 00492C46 push 0x02
        c.ecx = c.edi;  // 00492C48 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00492C4F);  // 00492C4A call 0x00015A90
    }
    c.ecx = R32(0x922EB4u);  // 00492C4F mov ecx, [0x00922EB4]
    c.eax = R32(c.edi);  // 00492C55 mov eax, [edi]
    c.edx = R32(c.esp + 0x24u);  // 00492C57 mov edx, [esp+0x24]
    Push(c, c.ecx);  // 00492C5B push ecx
    Push(c, c.edx);  // 00492C5C push edx
    Push(c, c.ecx);  // 00492C5D push ecx
    c.ecx = c.esp;  // 00492C5E mov ecx, esp
    c.eax = c.eax + 0x4u;  // 00492C60 add eax, 0x04
    c.eax = R32(c.eax);  // 00492C63 mov eax, [eax]
    W32(c.ecx, c.ebp);  // 00492C65 mov [ecx], ebp
    c.ecx = R32(c.esp + 0x2Cu);  // 00492C67 mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00492C6B push ecx
    Push(c, c.ecx);  // 00492C6C push ecx
    c.ecx = c.esp;  // 00492C6D mov ecx, esp
    Push(c, c.esi);  // 00492C6F push esi
    W32(c.ecx, c.ebx);  // 00492C70 mov [ecx], ebx
    Push(c, c.ecx);  // 00492C72 push ecx
    c.ecx = c.esp;  // 00492C73 mov ecx, esp
    W32(c.ecx, c.eax);  // 00492C75 mov [ecx], eax
    CallAt(c, 0x004906C0, 0x00492C7C);  // 00492C77 call 0x004906C0
    c.esp = c.esp + 0x1Cu;  // 00492C7C add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00492C7F lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00492C83 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x00492C8D);  // 00492C88 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00492C8D lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 00492C91 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x00492C9B);  // 00492C96 call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 00492C9B or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x18u;  // 00492C9E lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edi);  // 00492CA2 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x00492CAB);  // 00492CA6 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00492CAB push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00492CB0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00492CB9);  // 00492CB4 call 0x0011EB50
    Push(c, 0x7FB0F0u);  // 00492CB9 push 0x7FB0F0
    c.ecx = c.esp + 0x18u;  // 00492CBE lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, 0x3u);  // 00492CC2 mov dword ptr [esp+0x34], 0x03
    CallAt(c, 0x0011EB50, 0x00492CCF);  // 00492CCA call 0x0011EB50
    c.ebp = 0u;  // 00492CCF xor ebp, ebp
    Push(c, c.ebp);  // 00492CD1 push ebp
    Push(c, c.ebp);  // 00492CD2 push ebp
    c.edx = c.esp + 0x18u;  // 00492CD3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00492CD7 push edx
    c.eax = c.esp + 0x20u;  // 00492CD8 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00492CDC push eax
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 00492CDD mov byte ptr [esp+0x40], 0x04
    CallAt(c, R32(0x9221CCu), 0x00492CE8);  // 00492CE2 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00492CE8 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 00492CED mov [esp+0x18], eax
    if (ua == ub) {  // 00492CF1 jnz 0x00492CF7
        W32(c.esp + 0x18u, c.ebp);  // 00492CF3 mov [esp+0x18], ebp
    }
    c.esi = R32(0x921D04u);  // 00492CF7 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00492CFD mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00492D03 add esi, 0x8C8
    if (c.eax <= 0x1u) {  // 00492D0C jnbe 0x00492D19
        Push(c, 0x5u);  // 00492D0E push 0x05
        Push(c, 0x2u);  // 00492D10 push 0x02
        c.ecx = c.esi;  // 00492D12 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00492D19);  // 00492D14 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00492D19 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 00492D1B add eax, 0x04
    c.eax = R32(c.eax);  // 00492D1E mov eax, [eax]
    c.ecx = c.esp + 0x18u;  // 00492D20 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00492D24 push ecx
    Push(c, c.eax);  // 00492D25 push eax
    CallAt(c, R32(0x922688u), 0x00492D2C);  // 00492D26 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00492D2C add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00492D2F lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 00492D33 mov byte ptr [esp+0x30], 0x03
    CallAt(c, 0x0011D640, 0x00492D3D);  // 00492D38 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00492D3D lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.edi);  // 00492D41 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x00492D4A);  // 00492D45 call 0x0011D640
    Push(c, 0x3F000000u);  // 00492D4A push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00492D54);  // 00492D4F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00492D54 add esp, 0x04
    Push(c, 0x82DDA8u);  // 00492D57 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00492D5C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00492D65);  // 00492D60 call 0x0011EB50
    Push(c, 0x7FB0D0u);  // 00492D65 push 0x7FB0D0
    c.ecx = c.esp + 0x18u;  // 00492D6A lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, 0x5u);  // 00492D6E mov dword ptr [esp+0x34], 0x05
    CallAt(c, 0x0011EB50, 0x00492D7B);  // 00492D76 call 0x0011EB50
    Push(c, c.ebp);  // 00492D7B push ebp
    Push(c, c.ebp);  // 00492D7C push ebp
    c.edx = c.esp + 0x18u;  // 00492D7D lea edx, [esp+0x18]
    Push(c, c.edx);  // 00492D81 push edx
    c.eax = c.esp + 0x20u;  // 00492D82 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00492D86 push eax
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 00492D87 mov byte ptr [esp+0x40], 0x06
    CallAt(c, R32(0x9221CCu), 0x00492D92);  // 00492D8C call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00492D92 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 00492D97 mov [esp+0x18], eax
    if (ua == ub) {  // 00492D9B jnz 0x00492DA1
        W32(c.esp + 0x18u, c.ebp);  // 00492D9D mov [esp+0x18], ebp
    }
    c.esi = R32(0x921D04u);  // 00492DA1 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00492DA7 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00492DAD add esi, 0x8C8
    if (c.eax <= 0x2u) {  // 00492DB6 jnbe 0x00492DC3
        Push(c, 0x6u);  // 00492DB8 push 0x06
        Push(c, 0x3u);  // 00492DBA push 0x03
        c.ecx = c.esi;  // 00492DBC mov ecx, esi
        CallAt(c, 0x00015A90, 0x00492DC3);  // 00492DBE call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00492DC3 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 00492DC5 add eax, 0x08
    c.eax = R32(c.eax);  // 00492DC8 mov eax, [eax]
    c.ecx = c.esp + 0x18u;  // 00492DCA lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00492DCE push ecx
    Push(c, c.eax);  // 00492DCF push eax
    CallAt(c, R32(0x922688u), 0x00492DD6);  // 00492DD0 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00492DD6 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00492DD9 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x5u));  // 00492DDD mov byte ptr [esp+0x30], 0x05
    CallAt(c, 0x0011D640, 0x00492DE7);  // 00492DE2 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00492DE7 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.edi);  // 00492DEB mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x00492DF4);  // 00492DEF call 0x0011D640
    Push(c, 0x3F000000u);  // 00492DF4 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00492DFE);  // 00492DF9 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00492DFE add esp, 0x04
    Push(c, 0x82DDA8u);  // 00492E01 push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 00492E06 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00492E0F);  // 00492E0A call 0x0011EB50
    c.ebx = 0x7u;  // 00492E0F mov ebx, 0x07
    Push(c, 0x7FB0B0u);  // 00492E14 push 0x7FB0B0
    c.ecx = c.esp + 0x24u;  // 00492E19 lea ecx, [esp+0x24]
    W32(c.esp + 0x34u, c.ebx);  // 00492E1D mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x00492E26);  // 00492E21 call 0x0011EB50
    Push(c, c.ebp);  // 00492E26 push ebp
    Push(c, c.ebp);  // 00492E27 push ebp
    c.edx = c.esp + 0x2Cu;  // 00492E28 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00492E2C push edx
    c.eax = c.esp + 0x2Cu;  // 00492E2D lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00492E31 push eax
    W8(c.esp + 0x40u, uint8_t(0x8u));  // 00492E32 mov byte ptr [esp+0x40], 0x08
    CallAt(c, R32(0x9221CCu), 0x00492E3D);  // 00492E37 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00492E3D add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x1Cu, c.eax);  // 00492E42 mov [esp+0x1C], eax
    if (ua == ub) {  // 00492E46 jnz 0x00492E4C
        W32(c.esp + 0x1Cu, c.ebp);  // 00492E48 mov [esp+0x1C], ebp
    }
    c.esi = R32(0x921D04u);  // 00492E4C mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00492E52 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00492E58 add esi, 0x8C8
    if (c.eax <= 0x3u) {  // 00492E61 jnbe 0x00492E6D
        Push(c, c.ebx);  // 00492E63 push ebx
        Push(c, 0x4u);  // 00492E64 push 0x04
        c.ecx = c.esi;  // 00492E66 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00492E6D);  // 00492E68 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00492E6D mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 00492E6F add eax, 0x0C
    c.eax = R32(c.eax);  // 00492E72 mov eax, [eax]
    c.ecx = c.esp + 0x1Cu;  // 00492E74 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00492E78 push ecx
    Push(c, c.eax);  // 00492E79 push eax
    CallAt(c, R32(0x922688u), 0x00492E80);  // 00492E7A call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00492E80 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 00492E83 lea ecx, [esp+0x20]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00492E87 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x00492E90);  // 00492E8B call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 00492E90 lea ecx, [esp+0x24]
    W32(c.esp + 0x30u, c.edi);  // 00492E94 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x00492E9D);  // 00492E98 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 00492E9D mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 00492EA1 pop edi
    c.esi = Pop(c);  // 00492EA2 pop esi
    c.ebp = Pop(c);  // 00492EA3 pop ebp
    W32(c.fs_base, c.ecx);  // 00492EA4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00492EAB pop ebx
    c.esp = c.esp + 0x24u;  // 00492EAC add esp, 0x24
    return Ret(c);  // 00492EAF ret
}

// BroLvl_oran_WaitTillLoop_49AC70 (0049AC70): a piece of FUN_0049a9c0 (+0x2B0); the texts tag_gunner; calls ScriptString_FromText, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptString_Release, Scr_WaitTill; the script interface's 0x922620, 0x92261C, 0x9224C0; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_oran_WaitTillLoop_49AC70(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0049AC70 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0049AC76 push 0xFFFFFFFF
    Push(c, 0x341DDDu);  // 0049AC78 push 0x341DDD
    Push(c, c.eax);  // 0049AC7D push eax
    c.eax = R32(0x921D04u);  // 0049AC7E mov eax, [0x00921D04]
    W32(c.fs_base, c.esp);  // 0049AC83 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x84u;  // 0049AC8A sub esp, 0x84
    Push(c, c.ebx);  // 0049AC90 push ebx
    Push(c, c.ebp);  // 0049AC91 push ebp
    c.ebp = R32(c.esp + 0xA0u);  // 0049AC92 mov ebp, [esp+0xA0]
    W8(c.eax + 0x855u, uint8_t(0x1u));  // 0049AC99 mov byte ptr [eax+0x855], 0x01
    c.ecx = R32(0x921D04u);  // 0049ACA0 mov ecx, [0x00921D04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x855u)));  // 0049ACA6 mov al, byte ptr [ecx+0x855]
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 0049ACAE push esi
    Push(c, c.edi);  // 0049ACAF push edi
    c.edi = R32(c.esp + 0xA4u);  // 0049ACB0 mov edi, [esp+0xA4]
    if (ua == 0) goto loc_0049AE5C;  // 0049ACB7 jz 0x0049AE5C
    W32(c.esp + 0x1Cu, 0x18774CFFu);  // 0049ACBD mov dword ptr [esp+0x1C], 0x18774CFF
    W32(c.esp + 0x18u, 0x3AA339EDu);  // 0049ACC5 mov dword ptr [esp+0x18], 0x3AA339ED
    c.ebx = 0x54E3B2B6u;  // 0049ACCD mov ebx, 0x54E3B2B6
loc_0049ACD2:
    Push(c, 0x7FA47Cu);  // 0049ACD2 push 0x7FA47C
    c.ecx = c.esp + 0x14u;  // 0049ACD7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0049ACE0);  // 0049ACDB call 0x0011EB50
    Push(c, 0x7FA47Cu);  // 0049ACE0 push 0x7FA47C
    c.ecx = c.esp + 0x2Cu;  // 0049ACE5 lea ecx, [esp+0x2C]
    W32(c.esp + 0xA0u, 0x0u);  // 0049ACE9 mov dword ptr [esp+0xA0], 0x00
    CallAt(c, 0x0011EB50, 0x0049ACF9);  // 0049ACF4 call 0x0011EB50
    c.ecx = R32(0x921D04u);  // 0049ACF9 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049ACFF lea edx, [esp+0x18]
    Push(c, c.edx);  // 0049AD03 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049AD04 add ecx, 0x19C
    W8(c.esp + 0xA0u, uint8_t(0x1u));  // 0049AD0A mov byte ptr [esp+0xA0], 0x01
    CallAt(c, 0x004641E0, 0x0049AD17);  // 0049AD12 call 0x004641E0
    c.esi = c.eax;  // 0049AD17 mov esi, eax
    c.eax = c.esp + 0x1Cu;  // 0049AD19 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0049AD1D push eax
    c.ecx = c.esp + 0x18u;  // 0049AD1E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0049AD22 push ecx
    c.ecx = c.esi;  // 0049AD23 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049AD2A);  // 0049AD25 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0049AD2A mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0049AD2D mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0049AD33 jnz 0x0049AD5F
        c.edx = c.esp + 0x20u;  // 0049AD35 lea edx, [esp+0x20]
        Push(c, c.edx);  // 0049AD39 push edx
        c.eax = c.esp + 0x88u;  // 0049AD3A lea eax, [esp+0x88]
        Push(c, c.eax);  // 0049AD41 push eax
        c.ecx = c.esi;  // 0049AD42 mov ecx, esi
        W32(c.esp + 0x28u, 0x18774CFFu);  // 0049AD44 mov dword ptr [esp+0x28], 0x18774CFF
        W32(c.esp + 0x2Cu, 0x0u);  // 0049AD4C mov dword ptr [esp+0x2C], 0x00
        CallAt(c, 0x004608A0, 0x0049AD59);  // 0049AD54 call 0x004608A0
        c.eax = R32(c.eax);  // 0049AD59 mov eax, [eax]
        W32(c.esp + 0x14u, c.eax);  // 0049AD5B mov [esp+0x14], eax
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 0049AD5F movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.eax + 0xCu);  // 0049AD67 mov esi, [eax+0x0C]
    c.ecx = c.esp + 0x10u;  // 0049AD6A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0049AD6E push ecx
    c.edx = c.esp + 0x48u;  // 0049AD6F lea edx, [esp+0x48]
    Push(c, c.edx);  // 0049AD73 push edx
    Push(c, c.ebp);  // 0049AD74 push ebp
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0049AD75 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0049AD7B movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0049AD81 movss [esp+0x58], xmm0
    CallAt(c, R32(0x922620u), 0x0049AD8D);  // 0049AD87 call [0x00922620]
    c.eax = R32(c.esp + 0x50u);  // 0049AD8D mov eax, [esp+0x50]
    c.ecx = R32(c.esp + 0x54u);  // 0049AD91 mov ecx, [esp+0x54]
    LoadSS(c, 0, R32(0x922EB8u));  // 0049AD95 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x58u);  // 0049AD9D mov edx, [esp+0x58]
    W32(c.esp + 0x78u, c.eax);  // 0049ADA1 mov [esp+0x78], eax
    c.eax = c.esp + 0x34u;  // 0049ADA5 lea eax, [esp+0x34]
    W32(c.esp + 0x7Cu, c.ecx);  // 0049ADA9 mov [esp+0x7C], ecx
    Push(c, c.eax);  // 0049ADAD push eax
    c.ecx = c.esp + 0x3Cu;  // 0049ADAE lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0049ADB2 push ecx
    Push(c, c.ebp);  // 0049ADB3 push ebp
    W32(c.esp + 0x8Cu, c.edx);  // 0049ADB4 mov [esp+0x8C], edx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0049ADBB movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0049ADC1 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0049ADC7 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92261Cu), 0x0049ADD3);  // 0049ADCD call [0x0092261C]
    c.edx = R32(c.esp + 0x44u);  // 0049ADD3 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 0049ADD7 mov eax, [esp+0x48]
    c.ecx = R32(c.esp + 0x4Cu);  // 0049ADDB mov ecx, [esp+0x4C]
    Push(c, c.esi);  // 0049ADDF push esi
    W32(c.esp + 0x7Cu, c.edx);  // 0049ADE0 mov [esp+0x7C], edx
    c.edx = c.esp + 0x88u;  // 0049ADE4 lea edx, [esp+0x88]
    Push(c, c.edx);  // 0049ADEB push edx
    W32(c.esp + 0x84u, c.eax);  // 0049ADEC mov [esp+0x84], eax
    c.eax = c.esp + 0x80u;  // 0049ADF3 lea eax, [esp+0x80]
    Push(c, c.eax);  // 0049ADFA push eax
    Push(c, 0x54E3B2B6u);  // 0049ADFB push 0x54E3B2B6
    Push(c, c.edi);  // 0049AE00 push edi
    W32(c.esp + 0x94u, c.ecx);  // 0049AE01 mov [esp+0x94], ecx
    CallAt(c, R32(0x9224C0u), 0x0049AE0E);  // 0049AE08 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0049AE0E add esp, 0x2C
    c.ecx = c.esp + 0x28u;  // 0049AE11 lea ecx, [esp+0x28]
    W8(c.esp + 0x9Cu, uint8_t(0x0u));  // 0049AE15 mov byte ptr [esp+0x9C], 0x00
    CallAt(c, 0x0011D640, 0x0049AE22);  // 0049AE1D call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0049AE22 lea ecx, [esp+0x10]
    W32(c.esp + 0x9Cu, 0xFFFFFFFFu);  // 0049AE26 mov dword ptr [esp+0x9C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049AE36);  // 0049AE31 call 0x0011D640
    Push(c, c.ebx);  // 0049AE36 push ebx
    Push(c, c.ecx);  // 0049AE37 push ecx
    c.eax = c.esp;  // 0049AE38 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 0049AE3A mov [esp+0x58], esp
    W32(c.eax, c.edi);  // 0049AE3E mov [eax], edi
    CallAt(c, 0x0011E570, 0x0049AE45);  // 0049AE40 call 0x0011E570
    c.ecx = R32(0x921D04u);  // 0049AE45 mov ecx, [0x00921D04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x855u)));  // 0049AE4B mov al, byte ptr [ecx+0x855]
    c.esp = c.esp + 0x8u;  // 0049AE51 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0049ACD2;  // 0049AE56 jnz 0x0049ACD2
loc_0049AE5C:
    W32(c.esp + 0x18u, 0x18774CFFu);  // 0049AE5C mov dword ptr [esp+0x18], 0x18774CFF
    W32(c.esp + 0x1Cu, 0x3AA339EDu);  // 0049AE64 mov dword ptr [esp+0x1C], 0x3AA339ED
    c.ebx = 0x54E3B2B6u;  // 0049AE6C mov ebx, 0x54E3B2B6
loc_0049AE71:
    Push(c, 0x7FA47Cu);  // 0049AE71 push 0x7FA47C
    c.ecx = c.esp + 0x18u;  // 0049AE76 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0049AE7F);  // 0049AE7A call 0x0011EB50
    c.ecx = R32(0x921D04u);  // 0049AE7F mov ecx, [0x00921D04]
    c.edx = c.esp + 0x1Cu;  // 0049AE85 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0049AE89 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049AE8A add ecx, 0x19C
    W32(c.esp + 0xA0u, 0x2u);  // 0049AE90 mov dword ptr [esp+0xA0], 0x02
    CallAt(c, 0x004641E0, 0x0049AEA0);  // 0049AE9B call 0x004641E0
    c.esi = c.eax;  // 0049AEA0 mov esi, eax
    c.eax = c.esp + 0x18u;  // 0049AEA2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0049AEA6 push eax
    c.ecx = c.esp + 0x14u;  // 0049AEA7 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0049AEAB push ecx
    c.ecx = c.esi;  // 0049AEAC mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049AEB3);  // 0049AEAE call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0049AEB3 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0049AEB6 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0049AEBC jnz 0x0049AEE8
        c.edx = c.esp + 0x20u;  // 0049AEBE lea edx, [esp+0x20]
        Push(c, c.edx);  // 0049AEC2 push edx
        c.eax = c.esp + 0x90u;  // 0049AEC3 lea eax, [esp+0x90]
        Push(c, c.eax);  // 0049AECA push eax
        c.ecx = c.esi;  // 0049AECB mov ecx, esi
        W32(c.esp + 0x28u, 0x18774CFFu);  // 0049AECD mov dword ptr [esp+0x28], 0x18774CFF
        W32(c.esp + 0x2Cu, 0x0u);  // 0049AED5 mov dword ptr [esp+0x2C], 0x00
        CallAt(c, 0x004608A0, 0x0049AEE2);  // 0049AEDD call 0x004608A0
        c.eax = R32(c.eax);  // 0049AEE2 mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 0049AEE4 mov [esp+0x10], eax
    }
    c.esi = R32(c.eax + 0xCu);  // 0049AEE8 mov esi, [eax+0x0C]
    LoadSS(c, 0, R32(0x7FB604u));  // 0049AEEB movss xmm0, dword ptr [0x007FB604]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0049AEF3 movss [esp+0x78], xmm0
    LoadSS(c, 0, R32(0x7FA954u));  // 0049AEF9 movss xmm0, dword ptr [0x007FA954]
    c.ecx = c.esp + 0x14u;  // 0049AF01 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0049AF05 push ecx
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0049AF06 movss [esp+0x80], xmm0
    LoadSS(c, 0, R32(0x83F184u));  // 0049AF0F movss xmm0, dword ptr [0x0083F184]
    c.edx = c.esp + 0x3Cu;  // 0049AF17 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0049AF1B push edx
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0049AF1C movss [esp+0x88], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0049AF25 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebp);  // 0049AF2D push ebp
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0049AF2E movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0049AF34 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0049AF3A movss [esp+0x4C], xmm0
    CallAt(c, R32(0x92261Cu), 0x0049AF46);  // 0049AF40 call [0x0092261C]
    c.eax = R32(c.esp + 0x44u);  // 0049AF46 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0049AF4A mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 0049AF4E mov edx, [esp+0x4C]
    Push(c, c.esi);  // 0049AF52 push esi
    W32(c.esp + 0x64u, c.eax);  // 0049AF53 mov [esp+0x64], eax
    c.eax = c.esp + 0x88u;  // 0049AF57 lea eax, [esp+0x88]
    Push(c, c.eax);  // 0049AF5E push eax
    W32(c.esp + 0x6Cu, c.ecx);  // 0049AF5F mov [esp+0x6C], ecx
    c.ecx = c.esp + 0x68u;  // 0049AF63 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0049AF67 push ecx
    Push(c, 0x54E3B2B6u);  // 0049AF68 push 0x54E3B2B6
    Push(c, c.edi);  // 0049AF6D push edi
    W32(c.esp + 0x7Cu, c.edx);  // 0049AF6E mov [esp+0x7C], edx
    CallAt(c, R32(0x9224C0u), 0x0049AF78);  // 0049AF72 call [0x009224C0]
    c.esp = c.esp + 0x20u;  // 0049AF78 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 0049AF7B lea ecx, [esp+0x14]
    W32(c.esp + 0x9Cu, 0xFFFFFFFFu);  // 0049AF7F mov dword ptr [esp+0x9C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049AF8F);  // 0049AF8A call 0x0011D640
    Push(c, c.ebx);  // 0049AF8F push ebx
    Push(c, c.ecx);  // 0049AF90 push ecx
    c.eax = c.esp;  // 0049AF91 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 0049AF93 mov [esp+0x58], esp
    W32(c.eax, c.edi);  // 0049AF97 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0049AF9E);  // 0049AF99 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0049AF9E add esp, 0x08
    goto loc_0049AE71;  // 0049AFA1 jmp 0x0049AE71
}

// BroLvl_oran_WaitTill_49D4A0 (0049D4A0): the texts script_model; calls Scr_WaitTill, ScrHandle_GetString2C40, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScrField_Slot_D91E5C5B, ScriptString_Release, ScrObj_GetString_B18, ScriptString_Equals, ScrField_IsSet_55576ED6, ScrField_Slot_55576ED6, ScriptString_Copy; the script interface's 0x922188, 0x9224C8, 0x92250C, 0x922620, 0x92261C, 0x9224C0, 0x922A44, 0x922C44, 0x9221A4; an SEH frame
void BroLvl_oran_WaitTill_49D4A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0049D4A0 push 0xFFFFFFFF
    Push(c, 0x341F89u);  // 0049D4A2 push 0x341F89
    c.eax = R32(c.fs_base);  // 0049D4A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0049D4AD push eax
    W32(c.fs_base, c.esp);  // 0049D4AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 0049D4B5 sub esp, 0x40
    Push(c, c.ebx);  // 0049D4B8 push ebx
    Push(c, c.esi);  // 0049D4B9 push esi
    c.esi = R32(c.esp + 0x5Cu);  // 0049D4BA mov esi, [esp+0x5C]
    Push(c, c.edi);  // 0049D4BE push edi
    Push(c, 0x78DBE561u);  // 0049D4BF push 0x78DBE561
    Push(c, c.esi);  // 0049D4C4 push esi
    CallAt(c, R32(0x922188u), 0x0049D4CB);  // 0049D4C5 call [0x00922188]
    Push(c, 0x6730AE8u);  // 0049D4CB push 0x6730AE8
    Push(c, c.esi);  // 0049D4D0 push esi
    CallAt(c, R32(0x922188u), 0x0049D4D7);  // 0049D4D1 call [0x00922188]
    c.edi = R32(c.esp + 0x6Cu);  // 0049D4D7 mov edi, [esp+0x6C]
    Push(c, 0x6730AE8u);  // 0049D4DB push 0x6730AE8
    Push(c, c.edi);  // 0049D4E0 push edi
    CallAt(c, R32(0x922188u), 0x0049D4E7);  // 0049D4E1 call [0x00922188]
    Push(c, 0x78DBE561u);  // 0049D4E7 push 0x78DBE561
    Push(c, c.edi);  // 0049D4EC push edi
    CallAt(c, R32(0x922188u), 0x0049D4F3);  // 0049D4ED call [0x00922188]
    c.esp = c.esp + 0x20u;  // 0049D4F3 add esp, 0x20
    c.eax = 0xD6E32CDu;  // 0049D4F6 mov eax, 0xD6E32CD
    Push(c, c.eax);  // 0049D4FB push eax
    Push(c, c.ecx);  // 0049D4FC push ecx
    c.eax = c.esp;  // 0049D4FD mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 0049D4FF mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 0049D503 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0049D50A);  // 0049D505 call 0x0011E570
    Push(c, c.esi);  // 0049D50A push esi
    CallAt(c, R32(0x9224C8u), 0x0049D511);  // 0049D50B call [0x009224C8]
    Push(c, c.esi);  // 0049D511 push esi
    CallAt(c, R32(0x92250Cu), 0x0049D518);  // 0049D512 call [0x0092250C]
    c.esp = c.esp + 0x10u;  // 0049D518 add esp, 0x10
    c.eax = c.esp + 0x18u;  // 0049D51B lea eax, [esp+0x18]
    Push(c, c.eax);  // 0049D51F push eax
    c.ecx = c.esp + 0x64u;  // 0049D520 lea ecx, [esp+0x64]
    CallAt(c, 0x0011A170, 0x0049D529);  // 0049D524 call 0x0011A170
    Push(c, c.eax);  // 0049D529 push eax
    c.ecx = c.esp + 0x20u;  // 0049D52A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0049D52E push ecx
    W32(c.esp + 0x5Cu, 0x0u);  // 0049D52F mov dword ptr [esp+0x5C], 0x00
    W32(c.esp + 0x64u, 0x140AAA8Fu);  // 0049D537 mov dword ptr [esp+0x64], 0x140AAA8F
    CallAt(c, 0x0011D8B0, 0x0049D544);  // 0049D53F call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 0049D544 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049D54A add esp, 0x08
    Push(c, c.eax);  // 0049D54D push eax
    c.ecx = c.ecx + 0x19Cu;  // 0049D54E add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0049D559);  // 0049D554 call 0x004641E0
    c.ebx = c.eax;  // 0049D559 mov ebx, eax
    c.edx = c.esp + 0x5Cu;  // 0049D55B lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0049D55F push edx
    c.eax = c.esp + 0x10u;  // 0049D560 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049D564 push eax
    c.ecx = c.ebx;  // 0049D565 mov ecx, ebx
    CallAt(c, 0x0045E6D0, 0x0049D56C);  // 0049D567 call 0x0045E6D0
    c.ecx = R32(c.ebx + 0x8u);  // 0049D56C mov ecx, [ebx+0x08]
    c.eax = R32(c.esp + 0xCu);  // 0049D56F mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 0049D575 jnz 0x0049D59A
        c.ecx = c.esp + 0xCu;  // 0049D577 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0049D57B push ecx
        c.edx = c.esp + 0x24u;  // 0049D57C lea edx, [esp+0x24]
        Push(c, c.edx);  // 0049D580 push edx
        c.ecx = c.ebx;  // 0049D581 mov ecx, ebx
        W32(c.esp + 0x14u, 0x140AAA8Fu);  // 0049D583 mov dword ptr [esp+0x14], 0x140AAA8F
        W32(c.esp + 0x18u, 0x0u);  // 0049D58B mov dword ptr [esp+0x18], 0x00
        CallAt(c, 0x004608A0, 0x0049D598);  // 0049D593 call 0x004608A0
        c.eax = R32(c.eax);  // 0049D598 mov eax, [eax]
    }
    c.ebx = R32(c.eax + 0xCu);  // 0049D59A mov ebx, [eax+0x0C]
    Push(c, c.ecx);  // 0049D59D push ecx
    c.eax = c.esp;  // 0049D59E mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 0049D5A0 mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 0049D5A4 mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049D5AB);  // 0049D5A6 call 0x0012CBB0
    LoadSS(c, 0, R32(0x922EB8u));  // 0049D5AB movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0049D5B3 push eax
    c.eax = c.esp + 0x14u;  // 0049D5B4 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0049D5B8 push eax
    Push(c, c.edi);  // 0049D5B9 push edi
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0049D5BA movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0049D5C0 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0049D5C6 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922620u), 0x0049D5D2);  // 0049D5CC call [0x00922620]
    c.eax = R32(c.esp + 0x24u);  // 0049D5D2 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x1Cu);  // 0049D5D6 mov ecx, [esp+0x1C]
    c.edx = R32(c.esp + 0x20u);  // 0049D5DA mov edx, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 0049D5DE add esp, 0x0C
    W32(c.esp + 0x40u, c.eax);  // 0049D5E1 mov [esp+0x40], eax
    c.eax = c.esp;  // 0049D5E5 mov eax, esp
    W32(c.esp + 0x38u, c.ecx);  // 0049D5E7 mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 0049D5EB mov [esp+0x3C], edx
    W32(c.esp + 0x60u, c.esp);  // 0049D5EF mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 0049D5F3 mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049D5FA);  // 0049D5F5 call 0x0012CBB0
    LoadSS(c, 0, R32(0x922EB8u));  // 0049D5FA movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0049D602 push eax
    c.ecx = c.esp + 0x30u;  // 0049D603 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0049D607 push ecx
    Push(c, c.edi);  // 0049D608 push edi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0049D609 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0049D60F movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0049D615 movss [esp+0x40], xmm0
    CallAt(c, R32(0x92261Cu), 0x0049D621);  // 0049D61B call [0x0092261C]
    c.edx = R32(c.esp + 0x38u);  // 0049D621 mov edx, [esp+0x38]
    c.eax = R32(c.esp + 0x3Cu);  // 0049D625 mov eax, [esp+0x3C]
    c.ecx = R32(c.esp + 0x40u);  // 0049D629 mov ecx, [esp+0x40]
    Push(c, c.ebx);  // 0049D62D push ebx
    W32(c.esp + 0x54u, c.edx);  // 0049D62E mov [esp+0x54], edx
    c.edx = c.esp + 0x48u;  // 0049D632 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0049D636 push edx
    W32(c.esp + 0x5Cu, c.eax);  // 0049D637 mov [esp+0x5C], eax
    c.eax = c.esp + 0x58u;  // 0049D63B lea eax, [esp+0x58]
    Push(c, c.eax);  // 0049D63F push eax
    Push(c, 0x54E3B2B6u);  // 0049D640 push 0x54E3B2B6
    Push(c, c.esi);  // 0049D645 push esi
    W32(c.esp + 0x6Cu, c.ecx);  // 0049D646 mov [esp+0x6C], ecx
    CallAt(c, R32(0x9224C0u), 0x0049D650);  // 0049D64A call [0x009224C0]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0049D650 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x24u;  // 0049D653 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 0049D656 lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, c.edi);  // 0049D65A mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x0049D663);  // 0049D65E call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0049D663 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0049D668 push eax
    Push(c, c.ecx);  // 0049D669 push ecx
    c.eax = c.esp;  // 0049D66A mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 0049D66C mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 0049D670 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0049D677);  // 0049D672 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0049D677 add esp, 0x08
    c.ecx = c.esp + 0x5Cu;  // 0049D67A lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0049D67E push ecx
    c.ecx = c.esp + 0x64u;  // 0049D67F lea ecx, [esp+0x64]
    CallAt(c, 0x00119D00, 0x0049D688);  // 0049D683 call 0x00119D00
    Push(c, 0x83AB98u);  // 0049D688 push 0x83AB98
    Push(c, c.eax);  // 0049D68D push eax
    W32(c.esp + 0x5Cu, 0x1u);  // 0049D68E mov dword ptr [esp+0x5C], 0x01
    CallAt(c, 0x0011D7C0, 0x0049D69B);  // 0049D696 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0049D69B add esp, 0x08
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0049D69E mov bl, al
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 0049D6A0 neg bl
    SetLow8(c.ebx, (c.ebx & 0xFFu) != 0 ? 0xFFu : 0u);  // 0049D6A2 sbb bl, bl (the carry of the neg: the value was not 0)
    c.ecx = c.esp + 0x5Cu;  // 0049D6A4 lea ecx, [esp+0x5C]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 0049D6A8 inc bl
    W32(c.esp + 0x54u, c.edi);  // 0049D6AA mov [esp+0x54], edi
    CallAt(c, 0x0011D640, 0x0049D6B3);  // 0049D6AE call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0049D6B5 jz 0x0049D6C1
        Push(c, c.esi);  // 0049D6B7 push esi
        CallAt(c, R32(0x922A44u), 0x0049D6BE);  // 0049D6B8 call [0x00922A44]
        c.esp = c.esp + 0x4u;  // 0049D6BE add esp, 0x04
    }
    Push(c, c.ecx);  // 0049D6C1 push ecx
    W32(c.esp + 0x64u, c.esp);  // 0049D6C2 mov [esp+0x64], esp
    c.eax = c.esp;  // 0049D6C6 mov eax, esp
    c.edx = c.esp + 0x64u;  // 0049D6C8 lea edx, [esp+0x64]
    Push(c, c.edx);  // 0049D6CC push edx
    W32(c.eax, c.esi);  // 0049D6CD mov [eax], esi
    CallAt(c, 0x00129640, 0x0049D6D4);  // 0049D6CF call 0x00129640
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0049D6D4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0049D6D6 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 0049D6DB jz 0x0049D701
        Push(c, c.ecx);  // 0049D6DD push ecx
        c.eax = c.esp;  // 0049D6DE mov eax, esp
        W32(c.esp + 0x60u, c.esp);  // 0049D6E0 mov [esp+0x60], esp
        W32(c.eax, c.esi);  // 0049D6E4 mov [eax], esi
        CallAt(c, 0x00129610, 0x0049D6EB);  // 0049D6E6 call 0x00129610
        c.ecx = c.esp;  // 0049D6EB mov ecx, esp
        W32(c.esp + 0x60u, c.esp);  // 0049D6ED mov [esp+0x60], esp
        Push(c, c.eax);  // 0049D6F1 push eax
        CallAt(c, 0x0011D5E0, 0x0049D6F7);  // 0049D6F2 call 0x0011D5E0
        Push(c, c.esi);  // 0049D6F7 push esi
        CallAt(c, R32(0x922C44u), 0x0049D6FE);  // 0049D6F8 call [0x00922C44]
        c.esp = c.esp + 0x8u;  // 0049D6FE add esp, 0x08
    }
    Push(c, 0x996A3647u);  // 0049D701 push 0x996A3647
    Push(c, c.esi);  // 0049D706 push esi
    CallAt(c, R32(0x9221A4u), 0x0049D70D);  // 0049D707 call [0x009221A4]
    c.ecx = R32(c.esp + 0x54u);  // 0049D70D mov ecx, [esp+0x54]
    c.esp = c.esp + 0x8u;  // 0049D711 add esp, 0x08
    c.edi = Pop(c);  // 0049D714 pop edi
    c.esi = Pop(c);  // 0049D715 pop esi
    W32(c.fs_base, c.ecx);  // 0049D716 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0049D71D pop ebx
    c.esp = c.esp + 0x4Cu;  // 0049D71E add esp, 0x4C
    return Ret(c);  // 0049D721 ret
}

// BroLvl_oran_Event4Hangar1_WaitTill_4AF0E0 (004AF0E0): the texts targetname, node_event4_start_0, door_hanger1_0, hanger1_kick_0, spawner_hanger1, node_event4_hanger1_lower_stairs_, trigger_event4_hanger1_player_in_hanger; calls BroLvl_oran_Event4StartHangars, ScriptString_FromText, DynArray_Resize, Scr_StartThread_ent_i_f_f_i_i_i_ORAN, ScriptString_Release, BroLvl_oran_SpawnFourField602384D4, BroLvl_oran_WaitTill_480920, BroLvl_oran_StartThread4742A0, Scr_WaitTill, BroLvl_oran_Event4Hangar1Stairs, BroLvl_oran_Event4Hangar2, BroLvl_oran_Event4Hangar3, BroLvl_oran_Event4Hangar4; the script interface's 0x9221CC, 0x9221C4, 0x922928, 0x92216C; an SEH frame
void BroLvl_oran_Event4Hangar1_WaitTill_4AF0E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004AF0E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004AF0E6 push 0xFFFFFFFF
    Push(c, 0x34307Cu);  // 004AF0E8 push 0x34307C
    Push(c, c.eax);  // 004AF0ED push eax
    c.eax = R32(0x921D04u);  // 004AF0EE mov eax, [0x00921D04]
    W32(c.fs_base, c.esp);  // 004AF0F3 mov fs:[0x00000000], esp
    c.eax = R32(c.eax + 0x95Cu);  // 004AF0FA mov eax, [eax+0x95C]
    c.esp = c.esp - 0x2Cu;  // 004AF100 sub esp, 0x2C
    c.ecx = 0u;  // 004AF103 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x3u)) ? 1u : 0u);  // 004AF108 setl cl
    Push(c, c.ebx);  // 004AF10B push ebx
    c.ebx = 0u;  // 004AF10C xor ebx, ebx
    Push(c, c.esi);  // 004AF10E push esi
    c.eax = c.ecx;  // 004AF10F mov eax, ecx
    if (c.eax != c.ebx) {  // 004AF113 jz 0x004AF37C
        CallAt(c, 0x0049BCD0, 0x004AF11E);  // 004AF119 call 0x0049BCD0
        Push(c, 0x82DDA8u);  // 004AF11E push 0x82DDA8
        c.ecx = c.esp + 0x24u;  // 004AF123 lea ecx, [esp+0x24]
        CallAt(c, 0x0011EB50, 0x004AF12C);  // 004AF127 call 0x0011EB50
        Push(c, 0x7FCE88u);  // 004AF12C push 0x7FCE88
        c.ecx = c.esp + 0x20u;  // 004AF131 lea ecx, [esp+0x20]
        W32(c.esp + 0x40u, c.ebx);  // 004AF135 mov [esp+0x40], ebx
        CallAt(c, 0x0011EB50, 0x004AF13E);  // 004AF139 call 0x0011EB50
        Push(c, 0x7FAE90u);  // 004AF13E push 0x7FAE90
        c.ecx = c.esp + 0x1Cu;  // 004AF143 lea ecx, [esp+0x1C]
        W8(c.esp + 0x40u, uint8_t(0x1u));  // 004AF147 mov byte ptr [esp+0x40], 0x01
        CallAt(c, 0x0011EB50, 0x004AF151);  // 004AF14C call 0x0011EB50
        Push(c, 0x82DDA8u);  // 004AF151 push 0x82DDA8
        c.ecx = c.esp + 0x18u;  // 004AF156 lea ecx, [esp+0x18]
        W8(c.esp + 0x40u, uint8_t(0x2u));  // 004AF15A mov byte ptr [esp+0x40], 0x02
        CallAt(c, 0x0011EB50, 0x004AF164);  // 004AF15F call 0x0011EB50
        Push(c, 0x7FCE78u);  // 004AF164 push 0x7FCE78
        c.ecx = c.esp + 0x14u;  // 004AF169 lea ecx, [esp+0x14]
        W8(c.esp + 0x40u, uint8_t(0x3u));  // 004AF16D mov byte ptr [esp+0x40], 0x03
        CallAt(c, 0x0011EB50, 0x004AF177);  // 004AF172 call 0x0011EB50
        Push(c, c.ebx);  // 004AF177 push ebx
        Push(c, c.ebx);  // 004AF178 push ebx
        c.edx = c.esp + 0x28u;  // 004AF179 lea edx, [esp+0x28]
        Push(c, c.edx);  // 004AF17D push edx
        c.eax = c.esp + 0x28u;  // 004AF17E lea eax, [esp+0x28]
        Push(c, c.eax);  // 004AF182 push eax
        W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 004AF183 mov byte ptr [esp+0x4C], 0x04
        CallAt(c, R32(0x9221CCu), 0x004AF18E);  // 004AF188 call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 004AF18E add esp, 0x10
        ua = c.eax; ub = 0xFFFFFFFFu;
        W32(c.esp + 0x8u, c.eax);  // 004AF194 mov [esp+0x08], eax
        if (ua == ub) {  // 004AF198 jnz 0x004AF19E
            W32(c.esp + 0x8u, c.ebx);  // 004AF19A mov [esp+0x08], ebx
        }
        c.xmm[0] = X86Xmm{};  // 004AF19E xorps xmm0, xmm0
        Push(c, c.ebx);  // 004AF1A1 push ebx
        Push(c, c.ebx);  // 004AF1A2 push ebx
        Push(c, c.ebx);  // 004AF1A3 push ebx
        c.ecx = c.esp + 0x24u;  // 004AF1A4 lea ecx, [esp+0x24]
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004AF1A8 movss [esp+0x30], xmm0
        LoadSS(c, 0, R32(0x83EB64u));  // 004AF1AE movss xmm0, dword ptr [0x0083EB64]
        Push(c, 0xD786B4Cu);  // 004AF1B6 push 0xD786B4C
        Push(c, c.ecx);  // 004AF1BB push ecx
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004AF1BC movss [esp+0x3C], xmm0
        CallAt(c, R32(0x9221C4u), 0x004AF1C8);  // 004AF1C2 call [0x009221C4]
        Push(c, c.ebx);  // 004AF1C8 push ebx
        Push(c, c.ebx);  // 004AF1C9 push ebx
        c.edx = c.esp + 0x30u;  // 004AF1CA lea edx, [esp+0x30]
        W32(c.esp + 0x48u, c.eax);  // 004AF1CE mov [esp+0x48], eax
        Push(c, c.edx);  // 004AF1D2 push edx
        c.eax = c.esp + 0x30u;  // 004AF1D3 lea eax, [esp+0x30]
        Push(c, c.eax);  // 004AF1D7 push eax
        CallAt(c, R32(0x9221CCu), 0x004AF1DE);  // 004AF1D8 call [0x009221CC]
        c.esp = c.esp + 0x24u;  // 004AF1DE add esp, 0x24
        ua = c.eax; ub = 0xFFFFFFFFu;
        W32(c.esp + 0xCu, c.eax);  // 004AF1E4 mov [esp+0x0C], eax
        if (ua == ub) {  // 004AF1E8 jnz 0x004AF1EE
            W32(c.esp + 0xCu, c.ebx);  // 004AF1EA mov [esp+0x0C], ebx
        }
        c.esi = R32(0x921D04u);  // 004AF1EE mov esi, [0x00921D04]
        c.eax = R32(c.esi + 0x8D0u);  // 004AF1F4 mov eax, [esi+0x8D0]
        c.esi = c.esi + 0x8C8u;  // 004AF1FA add esi, 0x8C8
        if (c.eax <= c.ebx) {  // 004AF202 jnbe 0x004AF20F
            Push(c, 0x4u);  // 004AF204 push 0x04
            Push(c, 0x1u);  // 004AF206 push 0x01
            c.ecx = c.esi;  // 004AF208 mov ecx, esi
            CallAt(c, 0x00015A90, 0x004AF20F);  // 004AF20A call 0x00015A90
        }
        c.ecx = R32(c.esi);  // 004AF20F mov ecx, [esi]
        c.edx = c.esp + 0x8u;  // 004AF211 lea edx, [esp+0x08]
        Push(c, c.edx);  // 004AF215 push edx
        c.eax = c.esp + 0x28u;  // 004AF216 lea eax, [esp+0x28]
        Push(c, c.eax);  // 004AF21A push eax
        Push(c, 0x922E84u);  // 004AF21B push 0x922E84
        c.edx = c.esp + 0x34u;  // 004AF220 lea edx, [esp+0x34]
        Push(c, c.edx);  // 004AF224 push edx
        c.eax = c.esp + 0x3Cu;  // 004AF225 lea eax, [esp+0x3C]
        Push(c, c.eax);  // 004AF229 push eax
        c.edx = c.esp + 0x20u;  // 004AF22A lea edx, [esp+0x20]
        Push(c, c.edx);  // 004AF22E push edx
        Push(c, c.ecx);  // 004AF22F push ecx
        c.ecx = R32(c.ecx);  // 004AF230 mov ecx, [ecx]
        c.eax = c.esp;  // 004AF232 mov eax, esp
        W32(c.esp + 0x4Cu, c.esp);  // 004AF234 mov [esp+0x4C], esp
        Push(c, 0x4937D0u);  // 004AF238 push 0x4937D0
        Push(c, c.ebx);  // 004AF23D push ebx
        Push(c, c.ebx);  // 004AF23E push ebx
        Push(c, c.ebx);  // 004AF23F push ebx
        Push(c, c.ebx);  // 004AF240 push ebx
        W32(c.eax, c.ecx);  // 004AF241 mov [eax], ecx
        CallAt(c, 0x004B0540, 0x004AF248);  // 004AF243 call 0x004B0540
        c.esp = c.esp + 0x30u;  // 004AF248 add esp, 0x30
        c.ecx = c.esp + 0x10u;  // 004AF24B lea ecx, [esp+0x10]
        W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 004AF24F mov byte ptr [esp+0x3C], 0x03
        CallAt(c, 0x0011D640, 0x004AF259);  // 004AF254 call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 004AF259 lea ecx, [esp+0x14]
        W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 004AF25D mov byte ptr [esp+0x3C], 0x02
        CallAt(c, 0x0011D640, 0x004AF267);  // 004AF262 call 0x0011D640
        c.ecx = c.esp + 0x18u;  // 004AF267 lea ecx, [esp+0x18]
        W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 004AF26B mov byte ptr [esp+0x3C], 0x01
        CallAt(c, 0x0011D640, 0x004AF275);  // 004AF270 call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 004AF275 lea ecx, [esp+0x1C]
        W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004AF279 mov byte ptr [esp+0x3C], bl
        CallAt(c, 0x0011D640, 0x004AF282);  // 004AF27D call 0x0011D640
        c.ecx = c.esp + 0x20u;  // 004AF282 lea ecx, [esp+0x20]
        W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 004AF286 mov dword ptr [esp+0x3C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x004AF293);  // 004AF28E call 0x0011D640
        Push(c, c.ecx);  // 004AF293 push ecx
        c.eax = c.esp;  // 004AF294 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 004AF296 mov [esp+0x34], esp
        W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 004AF29A mov byte ptr [eax], bl
        CallAt(c, 0x004753A0, 0x004AF2A1);  // 004AF29C call 0x004753A0
        c.esp = c.esp + 0x4u;  // 004AF2A1 add esp, 0x04
        CallAt(c, 0x00480920, 0x004AF2A9);  // 004AF2A4 call 0x00480920
        Push(c, 0x7FC6CCu);  // 004AF2A9 push 0x7FC6CC
        c.ecx = c.esp + 0x24u;  // 004AF2AE lea ecx, [esp+0x24]
        CallAt(c, 0x0011EB50, 0x004AF2B7);  // 004AF2B2 call 0x0011EB50
        Push(c, c.ebx);  // 004AF2B7 push ebx
        Push(c, c.ebx);  // 004AF2B8 push ebx
        Push(c, c.ebx);  // 004AF2B9 push ebx
        c.edx = c.esp + 0x2Cu;  // 004AF2BA lea edx, [esp+0x2C]
        Push(c, 0xD786B4Cu);  // 004AF2BE push 0xD786B4C
        Push(c, c.edx);  // 004AF2C3 push edx
        W32(c.esp + 0x50u, 0x5u);  // 004AF2C4 mov dword ptr [esp+0x50], 0x05
        CallAt(c, R32(0x9221C4u), 0x004AF2D2);  // 004AF2CC call [0x009221C4]
        c.ecx = R32(0x921D04u);  // 004AF2D2 mov ecx, [0x00921D04]
        W32(c.ecx + 0x94Cu, c.eax);  // 004AF2D8 mov [ecx+0x94C], eax
        c.esp = c.esp + 0x14u;  // 004AF2DE add esp, 0x14
        c.ecx = c.esp + 0x20u;  // 004AF2E1 lea ecx, [esp+0x20]
        W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 004AF2E5 mov dword ptr [esp+0x3C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x004AF2F2);  // 004AF2ED call 0x0011D640
        LoadSS(c, 0, R32(0x83EB24u));  // 004AF2F2 movss xmm0, dword ptr [0x0083EB24]
        Push(c, c.ecx);  // 004AF2FA push ecx
        W32(c.esp + 0x34u, c.esp);  // 004AF2FB mov [esp+0x34], esp
        c.eax = c.esp;  // 004AF2FF mov eax, esp
        Push(c, c.ecx);  // 004AF301 push ecx
        c.ecx = c.esp;  // 004AF302 mov ecx, esp
        W32(c.esp + 0x38u, c.esp);  // 004AF304 mov [esp+0x38], esp
        Push(c, 0x7FCE54u);  // 004AF308 push 0x7FCE54
        W32(c.eax, c.xmm[0].u[0]);  // 004AF30D movss [eax], xmm0
        CallAt(c, 0x0011EB50, 0x004AF316);  // 004AF311 call 0x0011EB50
        CallAt(c, 0x0047D7A0, 0x004AF31B);  // 004AF316 call 0x0047D7A0
        c.esp = c.esp + 0x8u;  // 004AF31B add esp, 0x08
        Push(c, 0x7F9308u);  // 004AF31E push 0x7F9308
        c.ecx = c.esp + 0x24u;  // 004AF323 lea ecx, [esp+0x24]
        CallAt(c, 0x0011EB50, 0x004AF32C);  // 004AF327 call 0x0011EB50
        W32(c.esp + 0x3Cu, 0x6u);  // 004AF32C mov dword ptr [esp+0x3C], 0x06
        c.eax = 0xE2A210CFu;  // 004AF334 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 004AF339 push eax
        Push(c, c.ecx);  // 004AF33A push ecx
        W32(c.esp + 0x38u, c.esp);  // 004AF33B mov [esp+0x38], esp
        c.esi = c.esp;  // 004AF33F mov esi, esp
        Push(c, c.ebx);  // 004AF341 push ebx
        Push(c, c.ebx);  // 004AF342 push ebx
        Push(c, c.ebx);  // 004AF343 push ebx
        c.edx = c.esp + 0x34u;  // 004AF344 lea edx, [esp+0x34]
        Push(c, 0xD786B4Cu);  // 004AF348 push 0xD786B4C
        Push(c, c.edx);  // 004AF34D push edx
        CallAt(c, R32(0x9221C4u), 0x004AF354);  // 004AF34E call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 004AF354 add esp, 0x14
        W32(c.esi, c.eax);  // 004AF357 mov [esi], eax
        CallAt(c, 0x0011E570, 0x004AF35E);  // 004AF359 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 004AF35E add esp, 0x08
        c.ecx = c.esp + 0x20u;  // 004AF361 lea ecx, [esp+0x20]
        W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 004AF365 mov dword ptr [esp+0x3C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x004AF372);  // 004AF36D call 0x0011D640
        CallAt(c, 0x004A04B0, 0x004AF377);  // 004AF372 call 0x004A04B0
        CallAt(c, 0x004A1450, 0x004AF37C);  // 004AF377 call 0x004A1450
    }
    CallAt(c, 0x004940D0, 0x004AF381);  // 004AF37C call 0x004940D0
    CallAt(c, 0x004AD970, 0x004AF386);  // 004AF381 call 0x004AD970
    c.eax = R32(0x921D04u);  // 004AF386 mov eax, [0x00921D04]
    if (c.eax != c.ebx) {  // 004AF38D jz 0x004AF394
        c.eax = c.eax + 0x4u;  // 004AF38F add eax, 0x04
        goto loc_004AF396;  // 004AF392 jmp 0x004AF396
    }
    c.eax = 0u;  // 004AF394 xor eax, eax
loc_004AF396:
    c.esi = R32(c.eax);  // 004AF396 mov esi, [eax]
    Push(c, 0xCu);  // 004AF398 push 0x0C
    CallAt(c, R32(0x922928u), 0x004AF3A0);  // 004AF39A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004AF3A0 add esp, 0x04
    if (c.eax != c.ebx) {  // 004AF3A5 jz 0x004AF3B9
        W32(c.eax, 0x7F5BA0u);  // 004AF3A7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x46E320u);  // 004AF3AD mov dword ptr [eax+0x04], 0x46E320
        W32(c.eax + 0x8u, c.esi);  // 004AF3B4 mov [eax+0x08], esi
        goto loc_004AF3BB;  // 004AF3B7 jmp 0x004AF3BB
    }
    c.eax = 0u;  // 004AF3B9 xor eax, eax
loc_004AF3BB:
    Push(c, c.ebx);  // 004AF3BB push ebx
    Push(c, c.eax);  // 004AF3BC push eax
    Push(c, c.esi);  // 004AF3BD push esi
    Push(c, c.ebx);  // 004AF3BE push ebx
    Push(c, c.ebx);  // 004AF3BF push ebx
    Push(c, c.ebx);  // 004AF3C0 push ebx
    CallAt(c, R32(0x92216Cu), 0x004AF3C7);  // 004AF3C1 call [0x0092216C]
    c.ecx = R32(c.esp + 0x4Cu);  // 004AF3C7 mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 004AF3CB add esp, 0x18
    c.esi = Pop(c);  // 004AF3CE pop esi
    W32(c.fs_base, c.ecx);  // 004AF3CF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004AF3D6 pop ebx
    c.esp = c.esp + 0x38u;  // 004AF3D7 add esp, 0x38
    return Ret(c);  // 004AF3DA ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004729A0) { decomp::BroLvl_oran_BigExplosion_WaitTill_4729A0(ctx); }
DECOMP_FUNC(00473AB0) { decomp::BroLvl_oran_WaitLoop_473AB0(ctx); }
DECOMP_FUNC(00476320) { decomp::BroLvl_oran_SetCutsceneModels_WaitFrames_476320(ctx); }
DECOMP_FUNC(00476A50) { decomp::BroLvl_oran_Event1MgGuy_WaitLoop_476A50(ctx); }
DECOMP_FUNC(00481880) { decomp::BroLvl_oran_FlakGunners_WaitLoop_481880(ctx); }
DECOMP_FUNC(00492B80) { decomp::BroLvl_oran_Event4Hangar2MoveUp_Wait_492B80(ctx); }
DECOMP_FUNC(0049AC70) { decomp::BroLvl_oran_WaitTillLoop_49AC70(ctx); }
DECOMP_FUNC(0049D4A0) { decomp::BroLvl_oran_WaitTill_49D4A0(ctx); }
DECOMP_FUNC(004AF0E0) { decomp::BroLvl_oran_Event4Hangar1_WaitTill_4AF0E0(ctx); }
