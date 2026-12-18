// script / TUNISIA mission section, agent 1 round 66: tunisia functions whose code is the same, instruction for
// instruction, as a mission script function already decompiled (only the addresses differ: the section's own
// callees, globals, keys and return addresses), generated from that function's body with every address moved
// to the copy's own and checked against the copy's listing line by line.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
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

// BroLvl_tunisia_SpawnWithAccuracy_D27C0 (004D29F0): a piece of FUN_004d2080 (+0x740); each entity checked and spawned, its field 0x9A652FCD and script_accuracy set and a key table field set; calls DynArray_Resize, ScrField_Default_9A652FCD, Scr_AddThreadImport, ScrField_script_accuracy, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set; the script interface's 0x922214, 0x922210; a loop (the same code as BroLvl_tunisia_SpawnWithAccuracy_D27C0, 0x004D27C0, of TUNISIA)
void BroLvl_tunisia_SpawnWithAccuracy_D27C0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 004D29F0 push ecx
    c.eax = R32(0x921D6Cu);  // 004D29F1 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x914u);  // 004D29F6 mov ecx, [eax+0x914]
    ua = c.ecx;
    Push(c, c.ebx);  // 004D29FE push ebx
    Push(c, c.ebp);  // 004D29FF push ebp
    Push(c, c.esi);  // 004D2A00 push esi
    Push(c, c.edi);  // 004D2A01 push edi
    if (int32_t(ua) <= 0) goto loc_004D2C0E;  // 004D2A02 jle 0x004D2C0E
    c.edi = 0u;  // 004D2A08 xor edi, edi
    c.esi = 0x1u;  // 004D2A0A mov esi, 0x01
loc_004D2A10:
    c.ebx = c.eax + 0x90Cu;  // 004D2A10 lea ebx, [eax+0x90C]
    c.eax = R32(c.ebx + 0x8u);  // 004D2A16 mov eax, [ebx+0x08]
    c.ebp = c.esi - 0x1u;  // 004D2A19 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 004D2A1E jb 0x004D2A2C
        c.eax = c.esi + 0x3u;  // 004D2A20 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D2A23 push eax
        Push(c, c.esi);  // 004D2A24 push esi
        c.ecx = c.ebx;  // 004D2A25 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004D2A2C);  // 004D2A27 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004D2A2C mov eax, [ebx]
    c.ecx = R32(c.eax + c.edi * 1);  // 004D2A2E mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004D2A31 add eax, edi
    Push(c, c.ecx);  // 004D2A33 push ecx
    CallAt(c, R32(0x922214u), 0x004D2A3A);  // 004D2A34 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D2A3A add esp, 0x04
    if (c.eax == 0) goto loc_004D2BF4;  // 004D2A3F jz 0x004D2BF4
    c.ebx = R32(0x921D6Cu);  // 004D2A45 mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x914u);  // 004D2A4B mov eax, [ebx+0x914]
    c.ebx = c.ebx + 0x90Cu;  // 004D2A51 add ebx, 0x90C
    if (c.ebp >= c.eax) {  // 004D2A59 jb 0x004D2A67
        c.edx = c.esi + 0x3u;  // 004D2A5B lea edx, [esi+0x03]
        Push(c, c.edx);  // 004D2A5E push edx
        Push(c, c.esi);  // 004D2A5F push esi
        c.ecx = c.ebx;  // 004D2A60 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004D2A67);  // 004D2A62 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004D2A67 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 004D2A69 add eax, edi
    c.eax = R32(c.eax);  // 004D2A6B mov eax, [eax]
    Push(c, c.eax);  // 004D2A6D push eax
    CallAt(c, R32(0x922210u), 0x004D2A74);  // 004D2A6E call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004D2A74 add esp, 0x04
    if (c.eax == 0) goto loc_004D2BF4;  // 004D2A79 jz 0x004D2BF4
    c.ebx = R32(0x921D6Cu);  // 004D2A7F mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x914u);  // 004D2A85 mov eax, [ebx+0x914]
    c.ebx = c.ebx + 0x90Cu;  // 004D2A8B add ebx, 0x90C
    if (c.ebp >= c.eax) {  // 004D2A93 jb 0x004D2AA1
        c.eax = c.esi + 0x3u;  // 004D2A95 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D2A98 push eax
        Push(c, c.esi);  // 004D2A99 push esi
        c.ecx = c.ebx;  // 004D2A9A mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004D2AA1);  // 004D2A9C call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004D2AA1 mov eax, [ebx]
    c.edx = R32(c.eax + c.edi * 1);  // 004D2AA3 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004D2AA6 add eax, edi
    Push(c, c.ecx);  // 004D2AA8 push ecx
    c.ecx = c.esp;  // 004D2AA9 mov ecx, esp
    W32(c.ecx, c.edx);  // 004D2AAB mov [ecx], edx
    CallAt(c, 0x001297F0, 0x004D2AB2);  // 004D2AAD call 0x001297F0
    W32(c.eax, 0x1u);  // 004D2AB2 mov dword ptr [eax], 0x01
    c.ebx = R32(0x921D6Cu);  // 004D2AB8 mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x914u);  // 004D2ABE mov eax, [ebx+0x914]
    c.ebx = c.ebx + 0x90Cu;  // 004D2AC4 add ebx, 0x90C
    c.esp = c.esp + 0x4u;  // 004D2ACA add esp, 0x04
    if (c.ebp >= c.eax) {  // 004D2ACF jb 0x004D2ADD
        c.eax = c.esi + 0x3u;  // 004D2AD1 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D2AD4 push eax
        Push(c, c.esi);  // 004D2AD5 push esi
        c.ecx = c.ebx;  // 004D2AD6 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004D2ADD);  // 004D2AD8 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004D2ADD mov eax, [ebx]
    c.edx = R32(c.eax + c.edi * 1);  // 004D2ADF mov edx, [eax+edi*1]
    Push(c, c.ecx);  // 004D2AE2 push ecx
    c.ecx = c.esp;  // 004D2AE3 mov ecx, esp
    Push(c, 0x4CE9D0u);  // 004D2AE5 push 0x4CE9D0
    Push(c, 0x0u);  // 004D2AEA push 0x00
    Push(c, 0x0u);  // 004D2AEC push 0x00
    c.eax = c.eax + c.edi;  // 004D2AEE add eax, edi
    Push(c, 0x0u);  // 004D2AF0 push 0x00
    Push(c, 0x0u);  // 004D2AF2 push 0x00
    W32(c.ecx, c.edx);  // 004D2AF4 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x004D2AFB);  // 004D2AF6 call 0x0011A910
    c.ebx = R32(0x921D6Cu);  // 004D2AFB mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x914u);  // 004D2B01 mov eax, [ebx+0x914]
    c.ebx = c.ebx + 0x90Cu;  // 004D2B07 add ebx, 0x90C
    c.esp = c.esp + 0x18u;  // 004D2B0D add esp, 0x18
    if (c.ebp >= c.eax) {  // 004D2B12 jb 0x004D2B20
        c.eax = c.esi + 0x3u;  // 004D2B14 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D2B17 push eax
        Push(c, c.esi);  // 004D2B18 push esi
        c.ecx = c.ebx;  // 004D2B19 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004D2B20);  // 004D2B1B call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004D2B20 mov eax, [ebx]
    c.edx = R32(c.eax + c.edi * 1);  // 004D2B22 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 004D2B25 add eax, edi
    Push(c, c.ecx);  // 004D2B27 push ecx
    c.ecx = c.esp;  // 004D2B28 mov ecx, esp
    W32(c.ecx, c.edx);  // 004D2B2A mov [ecx], edx
    CallAt(c, 0x00192770, 0x004D2B31);  // 004D2B2C call 0x00192770
    LoadSS(c, 0, R32(0x83F11Cu));  // 004D2B31 movss xmm0, dword ptr [0x0083F11C]
    W32(c.eax, c.xmm[0].u[0]);  // 004D2B39 movss [eax], xmm0
    c.ebx = R32(0x921D6Cu);  // 004D2B3D mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x914u);  // 004D2B43 mov eax, [ebx+0x914]
    c.ebx = c.ebx + 0x90Cu;  // 004D2B49 add ebx, 0x90C
    c.esp = c.esp + 0x4u;  // 004D2B4F add esp, 0x04
    if (c.ebp >= c.eax) {  // 004D2B54 jb 0x004D2B62
        c.eax = c.esi + 0x3u;  // 004D2B56 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004D2B59 push eax
        Push(c, c.esi);  // 004D2B5A push esi
        c.ecx = c.ebx;  // 004D2B5B mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004D2B62);  // 004D2B5D call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004D2B62 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 004D2B64 add eax, edi
    c.eax = R32(c.eax);  // 004D2B66 mov eax, [eax]
    Push(c, c.eax);  // 004D2B68 push eax
    CallAt(c, 0x0011DB20, 0x004D2B6E);  // 004D2B69 call 0x0011DB20
    c.ebx = c.eax;  // 004D2B6E mov ebx, eax
    c.esp = c.esp + 0x4u;  // 004D2B70 add esp, 0x04
    if (c.ebx == 0) {  // 004D2B75 jnz 0x004D2B7C
        c.ebx = 0x922E94u;  // 004D2B77 mov ebx, 0x922E94
    }
    Push(c, 0xEFB05F93u);  // 004D2B7C push 0xEFB05F93
    c.ecx = c.ebx;  // 004D2B81 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x004D2B88);  // 004D2B83 call 0x0011DB70
    if (c.eax == 0) {  // 004D2B8A jnz 0x004D2BAB
        LoadSS(c, 0, R32(0x922EACu));  // 004D2B8C movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004D2B94 movss [esp+0x10], xmm0
        c.ecx = R32(c.esp + 0x10u);  // 004D2B9A mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 004D2B9E push ecx
        Push(c, 0xEFB05F93u);  // 004D2B9F push 0xEFB05F93
        c.ecx = c.ebx;  // 004D2BA4 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x004D2BAB);  // 004D2BA6 call 0x0011EA10
    }
    c.xmm[0] = X86Xmm{};  // 004D2BAB xorps xmm0, xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 004D2BAE movss [eax], xmm0
    c.ebx = R32(0x921D6Cu);  // 004D2BB2 mov ebx, [0x00921D6C]
    c.eax = R32(c.ebx + 0x914u);  // 004D2BB8 mov eax, [ebx+0x914]
    c.ebx = c.ebx + 0x90Cu;  // 004D2BBE add ebx, 0x90C
    if (c.ebp >= c.eax) {  // 004D2BC6 jb 0x004D2BD4
        c.edx = c.esi + 0x3u;  // 004D2BC8 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004D2BCB push edx
        Push(c, c.esi);  // 004D2BCC push esi
        c.ecx = c.ebx;  // 004D2BCD mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004D2BD4);  // 004D2BCF call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004D2BD4 mov eax, [ebx]
    Push(c, c.ecx);  // 004D2BD6 push ecx
    c.ecx = c.esp;  // 004D2BD7 mov ecx, esp
    Push(c, 0x4CEFF0u);  // 004D2BD9 push 0x4CEFF0
    Push(c, 0x0u);  // 004D2BDE push 0x00
    Push(c, 0x0u);  // 004D2BE0 push 0x00
    c.eax = c.eax + c.edi;  // 004D2BE2 add eax, edi
    c.eax = R32(c.eax);  // 004D2BE4 mov eax, [eax]
    Push(c, 0x0u);  // 004D2BE6 push 0x00
    Push(c, 0x0u);  // 004D2BE8 push 0x00
    W32(c.ecx, c.eax);  // 004D2BEA mov [ecx], eax
    CallAt(c, 0x0011A910, 0x004D2BF1);  // 004D2BEC call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004D2BF1 add esp, 0x18
loc_004D2BF4:
    c.eax = R32(0x921D6Cu);  // 004D2BF4 mov eax, [0x00921D6C]
    c.edx = R32(c.eax + 0x914u);  // 004D2BF9 mov edx, [eax+0x914]
    c.esi = c.esi + 1u;  // 004D2BFF inc esi
    c.ecx = c.esi - 0x1u;  // 004D2C00 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 004D2C03 add edi, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_004D2A10;  // 004D2C08 jl 0x004D2A10
loc_004D2C0E:
    c.edi = Pop(c);  // 004D2C0E pop edi
    c.esi = Pop(c);  // 004D2C0F pop esi
    c.ebp = Pop(c);  // 004D2C10 pop ebp
    c.ebx = Pop(c);  // 004D2C11 pop ebx
    c.ecx = Pop(c);  // 004D2C12 pop ecx
    return Ret(c);  // 004D2C13 ret
}

// BroLvl_tunisia_Event3TankwaitFlak2_Notify (004B4FF0): a piece of FUN_004b4f10 (+0xA0); 0x9221A4 on the level object; the script interface's 0x9221A4 (the same code as BroLvl_tunisia_Event3TankwaitFlak2_Notify, 0x004B4FB0, of TUNISIA)
void BroLvl_tunisia_Event3TankwaitFlak2_Notify(X86Context& c) {
    c.eax = R32(0x921D6Cu);  // 004B4FF0 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004B4FF7 jz 0x004B500E
        c.eax = c.eax + 0x4u;  // 004B4FF9 add eax, 0x04
        c.eax = R32(c.eax);  // 004B4FFC mov eax, [eax]
        Push(c, 0xCB47DCE3u);  // 004B4FFE push 0xCB47DCE3
        Push(c, c.eax);  // 004B5003 push eax
        CallAt(c, R32(0x9221A4u), 0x004B500A);  // 004B5004 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 004B500A add esp, 0x08
        return Ret(c);  // 004B500D ret
    }
    c.eax = 0u;  // 004B500E xor eax, eax
    c.eax = R32(c.eax);  // 004B5010 mov eax, [eax]
    Push(c, 0xCB47DCE3u);  // 004B5012 push 0xCB47DCE3
    Push(c, c.eax);  // 004B5017 push eax
    CallAt(c, R32(0x9221A4u), 0x004B501E);  // 004B5018 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004B501E add esp, 0x08
    return Ret(c);  // 004B5021 ret
}

// Bro_tunisia2__event3_NotifyMG42Death (004B5080): the texts tunisia2::event3_NotifyMG42Death; calls Scr_HashName; the script interface's 0x9221A4, 0x9221C0 (the same code as Bro_tunisia2__event3_NotifyMG42Death, 0x004B5030, of TUNISIA)
void Bro_tunisia2__event3_NotifyMG42Death(X86Context& c) {
    Push(c, c.ecx);  // 004B5080 push ecx
    c.eax = R32(0x921D6Cu);  // 004B5081 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004B5088 jz 0x004B508F
        c.eax = c.eax + 0x4u;  // 004B508A add eax, 0x04
        goto loc_004B5091;  // 004B508D jmp 0x004B5091
    }
    c.eax = 0u;  // 004B508F xor eax, eax
loc_004B5091:
    c.eax = R32(c.eax);  // 004B5091 mov eax, [eax]
    Push(c, 0x22C35715u);  // 004B5093 push 0x22C35715
    Push(c, c.eax);  // 004B5098 push eax
    CallAt(c, R32(0x9221A4u), 0x004B509F);  // 004B5099 call [0x009221A4]
    c.ecx = c.esp + 0x8u;  // 004B509F lea ecx, [esp+0x08]
    Push(c, 0x7FD004u);  // 004B50A3 push 0x7FD004
    Push(c, c.ecx);  // 004B50A8 push ecx
    CallAt(c, 0x0011D890, 0x004B50AE);  // 004B50A9 call 0x0011D890
    c.eax = R32(c.eax);  // 004B50AE mov eax, [eax]
    c.edx = R32(c.esp + 0x18u);  // 004B50B0 mov edx, [esp+0x18]
    Push(c, c.eax);  // 004B50B4 push eax
    Push(c, 0x6730AE8u);  // 004B50B5 push 0x6730AE8
    Push(c, c.edx);  // 004B50BA push edx
    CallAt(c, R32(0x9221C0u), 0x004B50C1);  // 004B50BB call [0x009221C0]
    c.esp = c.esp + 0x20u;  // 004B50C1 add esp, 0x20
    return Ret(c);  // 004B50C4 ret
}

// BroLvl_tunisia_Event3TankwaitFlak2_Notify_4B5F10 (004B5F10): a piece of FUN_004b4f10 (+0xA0); 0x9221A4 on the level object; the script interface's 0x9221A4 (the same code as BroLvl_tunisia_Event3TankwaitFlak2_Notify, 0x004B4FB0, of TUNISIA)
void BroLvl_tunisia_Event3TankwaitFlak2_Notify_4B5F10(X86Context& c) {
    c.eax = R32(0x921D6Cu);  // 004B5F10 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004B5F17 jz 0x004B5F2E
        c.eax = c.eax + 0x4u;  // 004B5F19 add eax, 0x04
        c.eax = R32(c.eax);  // 004B5F1C mov eax, [eax]
        Push(c, 0x674430F8u);  // 004B5F1E push 0x674430F8
        Push(c, c.eax);  // 004B5F23 push eax
        CallAt(c, R32(0x9221A4u), 0x004B5F2A);  // 004B5F24 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 004B5F2A add esp, 0x08
        return Ret(c);  // 004B5F2D ret
    }
    c.eax = 0u;  // 004B5F2E xor eax, eax
    c.eax = R32(c.eax);  // 004B5F30 mov eax, [eax]
    Push(c, 0x674430F8u);  // 004B5F32 push 0x674430F8
    Push(c, c.eax);  // 004B5F37 push eax
    CallAt(c, R32(0x9221A4u), 0x004B5F3E);  // 004B5F38 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004B5F3E add esp, 0x08
    return Ret(c);  // 004B5F41 ret
}

// BroLvl_tunisia_Event3TankwaitFlak2_Notify_4B5F50 (004B5F50): a piece of FUN_004b4f10 (+0xA0); 0x9221A4 on the level object; the script interface's 0x9221A4 (the same code as BroLvl_tunisia_Event3TankwaitFlak2_Notify, 0x004B4FB0, of TUNISIA)
void BroLvl_tunisia_Event3TankwaitFlak2_Notify_4B5F50(X86Context& c) {
    c.eax = R32(0x921D6Cu);  // 004B5F50 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004B5F57 jz 0x004B5F6E
        c.eax = c.eax + 0x4u;  // 004B5F59 add eax, 0x04
        c.eax = R32(c.eax);  // 004B5F5C mov eax, [eax]
        Push(c, 0x674450F8u);  // 004B5F5E push 0x674450F8
        Push(c, c.eax);  // 004B5F63 push eax
        CallAt(c, R32(0x9221A4u), 0x004B5F6A);  // 004B5F64 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 004B5F6A add esp, 0x08
        return Ret(c);  // 004B5F6D ret
    }
    c.eax = 0u;  // 004B5F6E xor eax, eax
    c.eax = R32(c.eax);  // 004B5F70 mov eax, [eax]
    Push(c, 0x674450F8u);  // 004B5F72 push 0x674450F8
    Push(c, c.eax);  // 004B5F77 push eax
    CallAt(c, R32(0x9221A4u), 0x004B5F7E);  // 004B5F78 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004B5F7E add esp, 0x08
    return Ret(c);  // 004B5F81 ret
}

// BroLvl_tunisia_Event3TankwaitFlak2_Notify_4B5F90 (004B5F90): a piece of FUN_004b4f10 (+0xA0); 0x9221A4 on the level object; the script interface's 0x9221A4 (the same code as BroLvl_tunisia_Event3TankwaitFlak2_Notify, 0x004B4FB0, of TUNISIA)
void BroLvl_tunisia_Event3TankwaitFlak2_Notify_4B5F90(X86Context& c) {
    c.eax = R32(0x921D6Cu);  // 004B5F90 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004B5F97 jz 0x004B5FAE
        c.eax = c.eax + 0x4u;  // 004B5F99 add eax, 0x04
        c.eax = R32(c.eax);  // 004B5F9C mov eax, [eax]
        Push(c, 0xF9A6C795u);  // 004B5F9E push 0xF9A6C795
        Push(c, c.eax);  // 004B5FA3 push eax
        CallAt(c, R32(0x9221A4u), 0x004B5FAA);  // 004B5FA4 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 004B5FAA add esp, 0x08
        return Ret(c);  // 004B5FAD ret
    }
    c.eax = 0u;  // 004B5FAE xor eax, eax
    c.eax = R32(c.eax);  // 004B5FB0 mov eax, [eax]
    Push(c, 0xF9A6C795u);  // 004B5FB2 push 0xF9A6C795
    Push(c, c.eax);  // 004B5FB7 push eax
    CallAt(c, R32(0x9221A4u), 0x004B5FBE);  // 004B5FB8 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004B5FBE add esp, 0x08
    return Ret(c);  // 004B5FC1 ret
}

// Bro_tunisia3__event8_DestroyTruck1 (004B60E0): the texts tunisia3::event8_DestroyTruck1, event8_truck1, vehicle_explode, p_sta_desert_v_opeltruck_d1; calls Scr_HashName, ScriptString_FromText, ScriptString_Release; the script interface's 0x9221C0, 0x9221C4, 0x9221DC, 0x922548; an SEH frame (the same code as Bro_tunisia3__event8_DestroyTruck1, 0x004B5FD0, of TUNISIA)
void Bro_tunisia3__event8_DestroyTruck1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B60E0 push 0xFFFFFFFF
    Push(c, 0x343752u);  // 004B60E2 push 0x343752
    c.eax = R32(c.fs_base);  // 004B60E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B60ED push eax
    W32(c.fs_base, c.esp);  // 004B60EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004B60F5 sub esp, 0x08
    Push(c, c.esi);  // 004B60F8 push esi
    c.eax = c.esp + 0x4u;  // 004B60F9 lea eax, [esp+0x04]
    Push(c, 0x7FD2C4u);  // 004B60FD push 0x7FD2C4
    Push(c, c.eax);  // 004B6102 push eax
    CallAt(c, 0x0011D890, 0x004B6108);  // 004B6103 call 0x0011D890
    c.eax = R32(c.eax);  // 004B6108 mov eax, [eax]
    c.ecx = R32(c.esp + 0x24u);  // 004B610A mov ecx, [esp+0x24]
    Push(c, c.eax);  // 004B610E push eax
    Push(c, 0xE2A210CFu);  // 004B610F push 0xE2A210CF
    Push(c, c.ecx);  // 004B6114 push ecx
    CallAt(c, R32(0x9221C0u), 0x004B611B);  // 004B6115 call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 004B611B add esp, 0x14
    Push(c, 0x7FD2B4u);  // 004B611E push 0x7FD2B4
    c.ecx = c.esp + 0x8u;  // 004B6123 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004B612C);  // 004B6127 call 0x0011EB50
    Push(c, 0x0u);  // 004B612C push 0x00
    Push(c, 0x0u);  // 004B612E push 0x00
    Push(c, 0x0u);  // 004B6130 push 0x00
    c.edx = c.esp + 0x10u;  // 004B6132 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004B6136 push 0xD786B4C
    Push(c, c.edx);  // 004B613B push edx
    W32(c.esp + 0x28u, 0x0u);  // 004B613C mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x004B614A);  // 004B6144 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004B614A add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004B614D lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004B6151 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B6153 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B6160);  // 004B615B call 0x0011D640
    Push(c, 0x7F4E40u);  // 004B6160 push 0x7F4E40
    c.ecx = c.esp + 0x8u;  // 004B6165 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004B616E);  // 004B6169 call 0x0011EB50
    Push(c, 0x0u);  // 004B616E push 0x00
    Push(c, 0x0u);  // 004B6170 push 0x00
    Push(c, 0x0u);  // 004B6172 push 0x00
    c.eax = c.esp + 0x10u;  // 004B6174 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004B6178 push eax
    Push(c, c.esi);  // 004B6179 push esi
    W32(c.esp + 0x28u, 0x1u);  // 004B617A mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221DCu), 0x004B6188);  // 004B6182 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004B6188 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004B618B lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B618F mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B619C);  // 004B6197 call 0x0011D640
    Push(c, 0x7FD07Cu);  // 004B619C push 0x7FD07C
    c.ecx = c.esp + 0xCu;  // 004B61A1 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004B61AA);  // 004B61A5 call 0x0011EB50
    Push(c, 0x0u);  // 004B61AA push 0x00
    c.ecx = c.esp + 0xCu;  // 004B61AC lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004B61B0 push ecx
    Push(c, c.esi);  // 004B61B1 push esi
    W32(c.esp + 0x20u, 0x2u);  // 004B61B2 mov dword ptr [esp+0x20], 0x02
    CallAt(c, R32(0x922548u), 0x004B61C0);  // 004B61BA call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004B61C0 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004B61C3 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B61C7 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B61D4);  // 004B61CF call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004B61D4 mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 004B61D8 pop esi
    W32(c.fs_base, c.ecx);  // 004B61D9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004B61E0 add esp, 0x14
    return Ret(c);  // 004B61E3 ret
}

// Bro_tunisia3__event8_DestroyTruck1_4B61F0 (004B61F0): the texts tunisia3::event8_DestroyTruck1, event8_truck1, vehicle_explode, p_sta_desert_v_opeltruck_d1; calls Scr_HashName, ScriptString_FromText, ScriptString_Release; the script interface's 0x9221C0, 0x9221C4, 0x9221DC, 0x922548; an SEH frame (the same code as Bro_tunisia3__event8_DestroyTruck1, 0x004B5FD0, of TUNISIA)
void Bro_tunisia3__event8_DestroyTruck1_4B61F0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B61F0 push 0xFFFFFFFF
    Push(c, 0x343774u);  // 004B61F2 push 0x343774
    c.eax = R32(c.fs_base);  // 004B61F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B61FD push eax
    W32(c.fs_base, c.esp);  // 004B61FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004B6205 sub esp, 0x08
    Push(c, c.esi);  // 004B6208 push esi
    c.eax = c.esp + 0x4u;  // 004B6209 lea eax, [esp+0x04]
    Push(c, 0x7FD2F4u);  // 004B620D push 0x7FD2F4
    Push(c, c.eax);  // 004B6212 push eax
    CallAt(c, 0x0011D890, 0x004B6218);  // 004B6213 call 0x0011D890
    c.eax = R32(c.eax);  // 004B6218 mov eax, [eax]
    c.ecx = R32(c.esp + 0x24u);  // 004B621A mov ecx, [esp+0x24]
    Push(c, c.eax);  // 004B621E push eax
    Push(c, 0xE2A210CFu);  // 004B621F push 0xE2A210CF
    Push(c, c.ecx);  // 004B6224 push ecx
    CallAt(c, R32(0x9221C0u), 0x004B622B);  // 004B6225 call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 004B622B add esp, 0x14
    Push(c, 0x7FD2E4u);  // 004B622E push 0x7FD2E4
    c.ecx = c.esp + 0x8u;  // 004B6233 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004B623C);  // 004B6237 call 0x0011EB50
    Push(c, 0x0u);  // 004B623C push 0x00
    Push(c, 0x0u);  // 004B623E push 0x00
    Push(c, 0x0u);  // 004B6240 push 0x00
    c.edx = c.esp + 0x10u;  // 004B6242 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004B6246 push 0xD786B4C
    Push(c, c.edx);  // 004B624B push edx
    W32(c.esp + 0x28u, 0x0u);  // 004B624C mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x004B625A);  // 004B6254 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004B625A add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004B625D lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004B6261 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B6263 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B6270);  // 004B626B call 0x0011D640
    Push(c, 0x7F4E40u);  // 004B6270 push 0x7F4E40
    c.ecx = c.esp + 0x8u;  // 004B6275 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004B627E);  // 004B6279 call 0x0011EB50
    Push(c, 0x0u);  // 004B627E push 0x00
    Push(c, 0x0u);  // 004B6280 push 0x00
    Push(c, 0x0u);  // 004B6282 push 0x00
    c.eax = c.esp + 0x10u;  // 004B6284 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004B6288 push eax
    Push(c, c.esi);  // 004B6289 push esi
    W32(c.esp + 0x28u, 0x1u);  // 004B628A mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221DCu), 0x004B6298);  // 004B6292 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004B6298 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004B629B lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B629F mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B62AC);  // 004B62A7 call 0x0011D640
    Push(c, 0x7FD07Cu);  // 004B62AC push 0x7FD07C
    c.ecx = c.esp + 0xCu;  // 004B62B1 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004B62BA);  // 004B62B5 call 0x0011EB50
    Push(c, 0x0u);  // 004B62BA push 0x00
    c.ecx = c.esp + 0xCu;  // 004B62BC lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004B62C0 push ecx
    Push(c, c.esi);  // 004B62C1 push esi
    W32(c.esp + 0x20u, 0x2u);  // 004B62C2 mov dword ptr [esp+0x20], 0x02
    CallAt(c, R32(0x922548u), 0x004B62D0);  // 004B62CA call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004B62D0 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004B62D3 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B62D7 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B62E4);  // 004B62DF call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004B62E4 mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 004B62E8 pop esi
    W32(c.fs_base, c.ecx);  // 004B62E9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004B62F0 add esp, 0x14
    return Ret(c);  // 004B62F3 ret
}

// Bro_tunisia3__event8_DestroyTruck1_4B6300 (004B6300): the texts tunisia3::event8_DestroyTruck1, event8_truck1, vehicle_explode, p_sta_desert_v_opeltruck_d1; calls Scr_HashName, ScriptString_FromText, ScriptString_Release; the script interface's 0x9221C0, 0x9221C4, 0x9221DC, 0x922548; an SEH frame (the same code as Bro_tunisia3__event8_DestroyTruck1, 0x004B5FD0, of TUNISIA)
void Bro_tunisia3__event8_DestroyTruck1_4B6300(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B6300 push 0xFFFFFFFF
    Push(c, 0x343796u);  // 004B6302 push 0x343796
    c.eax = R32(c.fs_base);  // 004B6307 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B630D push eax
    W32(c.fs_base, c.esp);  // 004B630E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004B6315 sub esp, 0x08
    Push(c, c.esi);  // 004B6318 push esi
    c.eax = c.esp + 0x4u;  // 004B6319 lea eax, [esp+0x04]
    Push(c, 0x7FD340u);  // 004B631D push 0x7FD340
    Push(c, c.eax);  // 004B6322 push eax
    CallAt(c, 0x0011D890, 0x004B6328);  // 004B6323 call 0x0011D890
    c.eax = R32(c.eax);  // 004B6328 mov eax, [eax]
    c.ecx = R32(c.esp + 0x24u);  // 004B632A mov ecx, [esp+0x24]
    Push(c, c.eax);  // 004B632E push eax
    Push(c, 0xE2A210CFu);  // 004B632F push 0xE2A210CF
    Push(c, c.ecx);  // 004B6334 push ecx
    CallAt(c, R32(0x9221C0u), 0x004B633B);  // 004B6335 call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 004B633B add esp, 0x14
    Push(c, 0x7FD334u);  // 004B633E push 0x7FD334
    c.ecx = c.esp + 0x8u;  // 004B6343 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004B634C);  // 004B6347 call 0x0011EB50
    Push(c, 0x0u);  // 004B634C push 0x00
    Push(c, 0x0u);  // 004B634E push 0x00
    Push(c, 0x0u);  // 004B6350 push 0x00
    c.edx = c.esp + 0x10u;  // 004B6352 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004B6356 push 0xD786B4C
    Push(c, c.edx);  // 004B635B push edx
    W32(c.esp + 0x28u, 0x0u);  // 004B635C mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x004B636A);  // 004B6364 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004B636A add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004B636D lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004B6371 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B6373 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B6380);  // 004B637B call 0x0011D640
    Push(c, 0x7F4E40u);  // 004B6380 push 0x7F4E40
    c.ecx = c.esp + 0x8u;  // 004B6385 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004B638E);  // 004B6389 call 0x0011EB50
    Push(c, 0x0u);  // 004B638E push 0x00
    Push(c, 0x0u);  // 004B6390 push 0x00
    Push(c, 0x0u);  // 004B6392 push 0x00
    c.eax = c.esp + 0x10u;  // 004B6394 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004B6398 push eax
    Push(c, c.esi);  // 004B6399 push esi
    W32(c.esp + 0x28u, 0x1u);  // 004B639A mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221DCu), 0x004B63A8);  // 004B63A2 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004B63A8 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004B63AB lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B63AF mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B63BC);  // 004B63B7 call 0x0011D640
    Push(c, 0x7FD314u);  // 004B63BC push 0x7FD314
    c.ecx = c.esp + 0xCu;  // 004B63C1 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004B63CA);  // 004B63C5 call 0x0011EB50
    Push(c, 0x0u);  // 004B63CA push 0x00
    c.ecx = c.esp + 0xCu;  // 004B63CC lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004B63D0 push ecx
    Push(c, c.esi);  // 004B63D1 push esi
    W32(c.esp + 0x20u, 0x2u);  // 004B63D2 mov dword ptr [esp+0x20], 0x02
    CallAt(c, R32(0x922548u), 0x004B63E0);  // 004B63DA call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004B63E0 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004B63E3 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B63E7 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B63F4);  // 004B63EF call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004B63F4 mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 004B63F8 pop esi
    W32(c.fs_base, c.ecx);  // 004B63F9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004B6400 add esp, 0x14
    return Ret(c);  // 004B6403 ret
}

// Bro_tunisia2__DestroyTruck (004B6410): the texts tunisia2::DestroyTruck, vehicle_explode, p_sta_desert_v_opeltruck_d1; calls Scr_HashName, ScrHandle_GetString2B48, ScriptString_Release, ScriptString_FromText; the script interface's 0x9221C0, 0x9221C4, 0x9221DC, 0x922548; an SEH frame (the same code as Bro_tunisia2__DestroyTruck, 0x004B51A0, of TUNISIA)
void Bro_tunisia2__DestroyTruck(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004B6410 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004B6416 push 0xFFFFFFFF
    Push(c, 0x3437B8u);  // 004B6418 push 0x3437B8
    Push(c, c.eax);  // 004B641D push eax
    W32(c.fs_base, c.esp);  // 004B641E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004B6425 sub esp, 0x08
    Push(c, c.ebx);  // 004B6428 push ebx
    c.eax = c.esp + 0x4u;  // 004B6429 lea eax, [esp+0x04]
    Push(c, 0x7FD35Cu);  // 004B642D push 0x7FD35C
    Push(c, c.eax);  // 004B6432 push eax
    CallAt(c, 0x0011D890, 0x004B6438);  // 004B6433 call 0x0011D890
    c.eax = R32(c.eax);  // 004B6438 mov eax, [eax]
    c.ecx = R32(c.esp + 0x24u);  // 004B643A mov ecx, [esp+0x24]
    Push(c, c.eax);  // 004B643E push eax
    Push(c, 0xE2A210CFu);  // 004B643F push 0xE2A210CF
    Push(c, c.ecx);  // 004B6444 push ecx
    CallAt(c, R32(0x9221C0u), 0x004B644B);  // 004B6445 call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 004B644B add esp, 0x14
    c.edx = c.esp + 0x4u;  // 004B644E lea edx, [esp+0x04]
    Push(c, c.edx);  // 004B6452 push edx
    c.ecx = c.esp + 0x20u;  // 004B6453 lea ecx, [esp+0x20]
    CallAt(c, 0x00119E50, 0x004B645C);  // 004B6457 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x4u;  // 004B645F lea ecx, [esp+0x04]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 004B6463 setnz bl
    CallAt(c, 0x0011D640, 0x004B646B);  // 004B6466 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 004B646D pop ebx
    if (ua != 0) {  // 004B646E jz 0x004B6528
        Push(c, c.esi);  // 004B6474 push esi
        c.eax = c.esp + 0x4u;  // 004B6475 lea eax, [esp+0x04]
        Push(c, c.eax);  // 004B6479 push eax
        c.ecx = c.esp + 0x20u;  // 004B647A lea ecx, [esp+0x20]
        CallAt(c, 0x00119E50, 0x004B6483);  // 004B647E call 0x00119E50
        Push(c, 0x0u);  // 004B6483 push 0x00
        Push(c, 0x0u);  // 004B6485 push 0x00
        Push(c, 0x0u);  // 004B6487 push 0x00
        Push(c, 0xD786B4Cu);  // 004B6489 push 0xD786B4C
        Push(c, c.eax);  // 004B648E push eax
        W32(c.esp + 0x28u, 0x0u);  // 004B648F mov dword ptr [esp+0x28], 0x00
        CallAt(c, R32(0x9221C4u), 0x004B649D);  // 004B6497 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 004B649D add esp, 0x14
        c.ecx = c.esp + 0x4u;  // 004B64A0 lea ecx, [esp+0x04]
        c.esi = c.eax;  // 004B64A4 mov esi, eax
        W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B64A6 mov dword ptr [esp+0x14], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x004B64B3);  // 004B64AE call 0x0011D640
        Push(c, 0x7F4E40u);  // 004B64B3 push 0x7F4E40
        c.ecx = c.esp + 0x8u;  // 004B64B8 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x004B64C1);  // 004B64BC call 0x0011EB50
        Push(c, 0x0u);  // 004B64C1 push 0x00
        Push(c, 0x0u);  // 004B64C3 push 0x00
        Push(c, 0x0u);  // 004B64C5 push 0x00
        c.ecx = c.esp + 0x10u;  // 004B64C7 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004B64CB push ecx
        Push(c, c.esi);  // 004B64CC push esi
        W32(c.esp + 0x28u, 0x1u);  // 004B64CD mov dword ptr [esp+0x28], 0x01
        CallAt(c, R32(0x9221DCu), 0x004B64DB);  // 004B64D5 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 004B64DB add esp, 0x14
        c.ecx = c.esp + 0x4u;  // 004B64DE lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B64E2 mov dword ptr [esp+0x14], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x004B64EF);  // 004B64EA call 0x0011D640
        Push(c, 0x7FD314u);  // 004B64EF push 0x7FD314
        c.ecx = c.esp + 0xCu;  // 004B64F4 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x004B64FD);  // 004B64F8 call 0x0011EB50
        Push(c, 0x0u);  // 004B64FD push 0x00
        c.edx = c.esp + 0xCu;  // 004B64FF lea edx, [esp+0x0C]
        Push(c, c.edx);  // 004B6503 push edx
        Push(c, c.esi);  // 004B6504 push esi
        W32(c.esp + 0x20u, 0x2u);  // 004B6505 mov dword ptr [esp+0x20], 0x02
        CallAt(c, R32(0x922548u), 0x004B6513);  // 004B650D call [0x00922548]
        c.esp = c.esp + 0xCu;  // 004B6513 add esp, 0x0C
        c.ecx = c.esp + 0x8u;  // 004B6516 lea ecx, [esp+0x08]
        W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B651A mov dword ptr [esp+0x14], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x004B6527);  // 004B6522 call 0x0011D640
        c.esi = Pop(c);  // 004B6527 pop esi
    }
    c.ecx = R32(c.esp + 0x8u);  // 004B6528 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 004B652C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 004B6533 add esp, 0x14
    return Ret(c);  // 004B6536 ret
}

// Bro_tunisia_utility__PrintBlockadeTextBack (004B8DD0): the texts tunisia_utility::PrintBlockadeTextBack; calls Scr_HashName; the script interface's 0x9221C0, 0x922364 (the same code as Bro_tunisia_utility__PrintBlockadeTextBack, 0x004B8D90, of TUNISIA)
void Bro_tunisia_utility__PrintBlockadeTextBack(X86Context& c) {
    Push(c, c.ecx);  // 004B8DD0 push ecx
    c.eax = c.esp;  // 004B8DD1 lea eax, [esp]
    Push(c, 0x7FD658u);  // 004B8DD4 push 0x7FD658
    Push(c, c.eax);  // 004B8DD9 push eax
    CallAt(c, 0x0011D890, 0x004B8DDF);  // 004B8DDA call 0x0011D890
    c.eax = R32(c.eax);  // 004B8DDF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 004B8DE1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 004B8DE5 push eax
    Push(c, 0xE2A210CFu);  // 004B8DE6 push 0xE2A210CF
    Push(c, c.ecx);  // 004B8DEB push ecx
    CallAt(c, R32(0x9221C0u), 0x004B8DF2);  // 004B8DEC call [0x009221C0]
    Push(c, 0xD864D64Eu);  // 004B8DF2 push 0xD864D64E
    CallAt(c, R32(0x922364u), 0x004B8DFD);  // 004B8DF7 call [0x00922364]
    c.esp = c.esp + 0x1Cu;  // 004B8DFD add esp, 0x1C
    return Ret(c);  // 004B8E00 ret
}

// LevelScript_tunisia_AnimHandles_tunisia_halftrack_passenger2 (004B8E10): (key in ecx, out* in eax, value in edx) the oran_halftrack_passenger2 anim handle table: by the hashed anim name a static handle word read into *out, or set from edx when out is 0 (the same code as LevelScript_oran_AnimHandles_oran_halftrack_passenger2, 0x00467E20, of ORAN)
void LevelScript_tunisia_AnimHandles_tunisia_halftrack_passenger2(X86Context& c) {
    if (c.ecx <= 0x59C9F2C1u) {  // 004B8E16 jnbe 0x004B8F40
        if (c.ecx != 0x59C9F2C1u) {  // 004B8E1C jz 0x004B8F25
            if (c.ecx <= 0x27CB7029u) {  // 004B8E28 jnbe 0x004B8EB8
                if (c.ecx != 0x27CB7029u) {  // 004B8E2E jz 0x004B8E9D
                    if (c.ecx != 0xEE398E4u) {  // 004B8E36 jz 0x004B8E82
                        if (c.ecx != 0xFAAD04Au) {  // 004B8E3E jz 0x004B8E67
                            if (c.ecx != 0x27CB0829u) goto loc_004B8FEE;  // 004B8E46 jnz 0x004B8FEE
                            if (c.eax != 0) {  // 004B8E4E jz 0x004B8E5E
                                c.ecx = R32(0x8C6F98u);  // 004B8E50 mov ecx, [0x008C6F98]
                                W32(c.eax, c.ecx);  // 004B8E56 mov [eax], ecx
                                c.eax = R32(0x8C6F98u);  // 004B8E58 mov eax, [0x008C6F98]
                                return Ret(c);  // 004B8E5D ret
                            }
                            W32(0x8C6F98u, c.edx);  // 004B8E5E mov [0x008C6F98], edx
                            c.eax = c.edx;  // 004B8E64 mov eax, edx
                            return Ret(c);  // 004B8E66 ret
                        }
                        if (c.eax != 0) {  // 004B8E69 jz 0x004B8E79
                            c.edx = R32(0x8C6F5Cu);  // 004B8E6B mov edx, [0x008C6F5C]
                            W32(c.eax, c.edx);  // 004B8E71 mov [eax], edx
                            c.eax = R32(0x8C6F5Cu);  // 004B8E73 mov eax, [0x008C6F5C]
                            return Ret(c);  // 004B8E78 ret
                        }
                        W32(0x8C6F5Cu, c.edx);  // 004B8E79 mov [0x008C6F5C], edx
                        c.eax = c.edx;  // 004B8E7F mov eax, edx
                        return Ret(c);  // 004B8E81 ret
                    }
                    if (c.eax != 0) {  // 004B8E84 jz 0x004B8E94
                        c.ecx = R32(0x8C6F2Cu);  // 004B8E86 mov ecx, [0x008C6F2C]
                        W32(c.eax, c.ecx);  // 004B8E8C mov [eax], ecx
                        c.eax = R32(0x8C6F2Cu);  // 004B8E8E mov eax, [0x008C6F2C]
                        return Ret(c);  // 004B8E93 ret
                    }
                    W32(0x8C6F2Cu, c.edx);  // 004B8E94 mov [0x008C6F2C], edx
                    c.eax = c.edx;  // 004B8E9A mov eax, edx
                    return Ret(c);  // 004B8E9C ret
                }
                if (c.eax != 0) {  // 004B8E9F jz 0x004B8EAF
                    c.edx = R32(0x8C6FBCu);  // 004B8EA1 mov edx, [0x008C6FBC]
                    W32(c.eax, c.edx);  // 004B8EA7 mov [eax], edx
                    c.eax = R32(0x8C6FBCu);  // 004B8EA9 mov eax, [0x008C6FBC]
                    return Ret(c);  // 004B8EAE ret
                }
                W32(0x8C6FBCu, c.edx);  // 004B8EAF mov [0x008C6FBC], edx
                c.eax = c.edx;  // 004B8EB5 mov eax, edx
                return Ret(c);  // 004B8EB7 ret
            }
            if (c.ecx != 0x344FF5EAu) {  // 004B8EBE jz 0x004B8F0A
                if (c.ecx != 0x58110BACu) {  // 004B8EC6 jz 0x004B8EEF
                    if (c.ecx != 0x59B93D59u) goto loc_004B8FEE;  // 004B8ECE jnz 0x004B8FEE
                    if (c.eax != 0) {  // 004B8ED6 jz 0x004B8EE6
                        c.ecx = R32(0x8C6F74u);  // 004B8ED8 mov ecx, [0x008C6F74]
                        W32(c.eax, c.ecx);  // 004B8EDE mov [eax], ecx
                        c.eax = R32(0x8C6F74u);  // 004B8EE0 mov eax, [0x008C6F74]
                        return Ret(c);  // 004B8EE5 ret
                    }
                    W32(0x8C6F74u, c.edx);  // 004B8EE6 mov [0x008C6F74], edx
                    c.eax = c.edx;  // 004B8EEC mov eax, edx
                    return Ret(c);  // 004B8EEE ret
                }
                if (c.eax != 0) {  // 004B8EF1 jz 0x004B8F01
                    c.edx = R32(0x8C6F38u);  // 004B8EF3 mov edx, [0x008C6F38]
                    W32(c.eax, c.edx);  // 004B8EF9 mov [eax], edx
                    c.eax = R32(0x8C6F38u);  // 004B8EFB mov eax, [0x008C6F38]
                    return Ret(c);  // 004B8F00 ret
                }
                W32(0x8C6F38u, c.edx);  // 004B8F01 mov [0x008C6F38], edx
                c.eax = c.edx;  // 004B8F07 mov eax, edx
                return Ret(c);  // 004B8F09 ret
            }
            if (c.eax != 0) {  // 004B8F0C jz 0x004B8F1C
                c.ecx = R32(0x8C6F50u);  // 004B8F0E mov ecx, [0x008C6F50]
                W32(c.eax, c.ecx);  // 004B8F14 mov [eax], ecx
                c.eax = R32(0x8C6F50u);  // 004B8F16 mov eax, [0x008C6F50]
                return Ret(c);  // 004B8F1B ret
            }
            W32(0x8C6F50u, c.edx);  // 004B8F1C mov [0x008C6F50], edx
            c.eax = c.edx;  // 004B8F22 mov eax, edx
            return Ret(c);  // 004B8F24 ret
        }
        if (c.eax != 0) {  // 004B8F27 jz 0x004B8F37
            c.edx = R32(0x8C6F8Cu);  // 004B8F29 mov edx, [0x008C6F8C]
            W32(c.eax, c.edx);  // 004B8F2F mov [eax], edx
            c.eax = R32(0x8C6F8Cu);  // 004B8F31 mov eax, [0x008C6F8C]
            return Ret(c);  // 004B8F36 ret
        }
        W32(0x8C6F8Cu, c.edx);  // 004B8F37 mov [0x008C6F8C], edx
        c.eax = c.edx;  // 004B8F3D mov eax, edx
        return Ret(c);  // 004B8F3F ret
    }
    if (c.ecx <= 0xB77437BFu) {  // 004B8F46 jnbe 0x004B8FD6
        if (c.ecx != 0xB77437BFu) {  // 004B8F4C jz 0x004B8FBB
            if (c.ecx != 0x59C9F2DFu) {  // 004B8F54 jz 0x004B8FA0
                if (c.ecx != 0x6ACDC82Bu) {  // 004B8F5C jz 0x004B8F85
                    if (c.ecx != 0xA63405C6u) goto loc_004B8FEE;  // 004B8F64 jnz 0x004B8FEE
                    if (c.eax != 0) {  // 004B8F6C jz 0x004B8F7C
                        c.ecx = R32(0x8C6F44u);  // 004B8F6E mov ecx, [0x008C6F44]
                        W32(c.eax, c.ecx);  // 004B8F74 mov [eax], ecx
                        c.eax = R32(0x8C6F44u);  // 004B8F76 mov eax, [0x008C6F44]
                        return Ret(c);  // 004B8F7B ret
                    }
                    W32(0x8C6F44u, c.edx);  // 004B8F7C mov [0x008C6F44], edx
                    c.eax = c.edx;  // 004B8F82 mov eax, edx
                    return Ret(c);  // 004B8F84 ret
                }
                if (c.eax != 0) {  // 004B8F87 jz 0x004B8F97
                    c.edx = R32(0x8C6F80u);  // 004B8F89 mov edx, [0x008C6F80]
                    W32(c.eax, c.edx);  // 004B8F8F mov [eax], edx
                    c.eax = R32(0x8C6F80u);  // 004B8F91 mov eax, [0x008C6F80]
                    return Ret(c);  // 004B8F96 ret
                }
                W32(0x8C6F80u, c.edx);  // 004B8F97 mov [0x008C6F80], edx
                c.eax = c.edx;  // 004B8F9D mov eax, edx
                return Ret(c);  // 004B8F9F ret
            }
            if (c.eax != 0) {  // 004B8FA2 jz 0x004B8FB2
                c.ecx = R32(0x8C6FB0u);  // 004B8FA4 mov ecx, [0x008C6FB0]
                W32(c.eax, c.ecx);  // 004B8FAA mov [eax], ecx
                c.eax = R32(0x8C6FB0u);  // 004B8FAC mov eax, [0x008C6FB0]
                return Ret(c);  // 004B8FB1 ret
            }
            W32(0x8C6FB0u, c.edx);  // 004B8FB2 mov [0x008C6FB0], edx
            c.eax = c.edx;  // 004B8FB8 mov eax, edx
            return Ret(c);  // 004B8FBA ret
        }
        if (c.eax != 0) {  // 004B8FBD jz 0x004B8FCD
            c.edx = R32(0x8C6F20u);  // 004B8FBF mov edx, [0x008C6F20]
            W32(c.eax, c.edx);  // 004B8FC5 mov [eax], edx
            c.eax = R32(0x8C6F20u);  // 004B8FC7 mov eax, [0x008C6F20]
            return Ret(c);  // 004B8FCC ret
        }
        W32(0x8C6F20u, c.edx);  // 004B8FCD mov [0x008C6F20], edx
        c.eax = c.edx;  // 004B8FD3 mov eax, edx
        return Ret(c);  // 004B8FD5 ret
    }
    if (c.ecx == 0xF55A0923u) goto loc_004B9027;  // 004B8FDC jz 0x004B9027
    if (c.ecx == 0xF9611E30u) goto loc_004B900C;  // 004B8FE4 jz 0x004B900C
    if (c.ecx == 0xF96E1E30u) goto loc_004B8FF1;  // 004B8FEC jz 0x004B8FF1
loc_004B8FEE:
    c.eax = 0u;  // 004B8FEE xor eax, eax
    return Ret(c);  // 004B8FF0 ret
loc_004B8FF1:
    if (c.eax != 0) {  // 004B8FF3 jz 0x004B9003
        c.ecx = R32(0x8C6FC8u);  // 004B8FF5 mov ecx, [0x008C6FC8]
        W32(c.eax, c.ecx);  // 004B8FFB mov [eax], ecx
        c.eax = R32(0x8C6FC8u);  // 004B8FFD mov eax, [0x008C6FC8]
        return Ret(c);  // 004B9002 ret
    }
    W32(0x8C6FC8u, c.edx);  // 004B9003 mov [0x008C6FC8], edx
    c.eax = c.edx;  // 004B9009 mov eax, edx
    return Ret(c);  // 004B900B ret
loc_004B900C:
    if (c.eax != 0) {  // 004B900E jz 0x004B901E
        c.edx = R32(0x8C6FA4u);  // 004B9010 mov edx, [0x008C6FA4]
        W32(c.eax, c.edx);  // 004B9016 mov [eax], edx
        c.eax = R32(0x8C6FA4u);  // 004B9018 mov eax, [0x008C6FA4]
        return Ret(c);  // 004B901D ret
    }
    W32(0x8C6FA4u, c.edx);  // 004B901E mov [0x008C6FA4], edx
    c.eax = c.edx;  // 004B9024 mov eax, edx
    return Ret(c);  // 004B9026 ret
loc_004B9027:
    if (c.eax != 0) {  // 004B9029 jz 0x004B9039
        c.ecx = R32(0x8C6F68u);  // 004B902B mov ecx, [0x008C6F68]
        W32(c.eax, c.ecx);  // 004B9031 mov [eax], ecx
        c.eax = R32(0x8C6F68u);  // 004B9033 mov eax, [0x008C6F68]
        return Ret(c);  // 004B9038 ret
    }
    W32(0x8C6F68u, c.edx);  // 004B9039 mov [0x008C6F68], edx
    c.eax = c.edx;  // 004B903F mov eax, edx
    return Ret(c);  // 004B9041 ret
}

// LevelScript_tunisia_AnimHandles_tunisia_halftrack_passenger2_4B9050 (004B9050): (key in ecx, out* in eax, value in edx) the oran_halftrack_passenger2 anim handle table: by the hashed anim name a static handle word read into *out, or set from edx when out is 0 (the same code as LevelScript_oran_AnimHandles_oran_halftrack_passenger2, 0x00467E20, of ORAN)
void LevelScript_tunisia_AnimHandles_tunisia_halftrack_passenger2_4B9050(X86Context& c) {
    if (c.ecx <= 0xB47437BFu) {  // 004B9056 jnbe 0x004B9180
        if (c.ecx != 0xB47437BFu) {  // 004B905C jz 0x004B9165
            if (c.ecx <= 0x544FF5EAu) {  // 004B9068 jnbe 0x004B90F8
                if (c.ecx != 0x544FF5EAu) {  // 004B906E jz 0x004B90DD
                    if (c.ecx != 0xEE358E4u) {  // 004B9076 jz 0x004B90C2
                        if (c.ecx != 0x2C23AE4Bu) {  // 004B907E jz 0x004B90A7
                            if (c.ecx != 0x2DC3AE4Bu) goto loc_004B922E;  // 004B9086 jnz 0x004B922E
                            if (c.eax != 0) {  // 004B908E jz 0x004B909E
                                c.ecx = R32(0x8C707Cu);  // 004B9090 mov ecx, [0x008C707C]
                                W32(c.eax, c.ecx);  // 004B9096 mov [eax], ecx
                                c.eax = R32(0x8C707Cu);  // 004B9098 mov eax, [0x008C707C]
                                return Ret(c);  // 004B909D ret
                            }
                            W32(0x8C707Cu, c.edx);  // 004B909E mov [0x008C707C], edx
                            c.eax = c.edx;  // 004B90A4 mov eax, edx
                            return Ret(c);  // 004B90A6 ret
                        }
                        if (c.eax != 0) {  // 004B90A9 jz 0x004B90B9
                            c.edx = R32(0x8C7058u);  // 004B90AB mov edx, [0x008C7058]
                            W32(c.eax, c.edx);  // 004B90B1 mov [eax], edx
                            c.eax = R32(0x8C7058u);  // 004B90B3 mov eax, [0x008C7058]
                            return Ret(c);  // 004B90B8 ret
                        }
                        W32(0x8C7058u, c.edx);  // 004B90B9 mov [0x008C7058], edx
                        c.eax = c.edx;  // 004B90BF mov eax, edx
                        return Ret(c);  // 004B90C1 ret
                    }
                    if (c.eax != 0) {  // 004B90C4 jz 0x004B90D4
                        c.ecx = R32(0x8C6FE0u);  // 004B90C6 mov ecx, [0x008C6FE0]
                        W32(c.eax, c.ecx);  // 004B90CC mov [eax], ecx
                        c.eax = R32(0x8C6FE0u);  // 004B90CE mov eax, [0x008C6FE0]
                        return Ret(c);  // 004B90D3 ret
                    }
                    W32(0x8C6FE0u, c.edx);  // 004B90D4 mov [0x008C6FE0], edx
                    c.eax = c.edx;  // 004B90DA mov eax, edx
                    return Ret(c);  // 004B90DC ret
                }
                if (c.eax != 0) {  // 004B90DF jz 0x004B90EF
                    c.edx = R32(0x8C7004u);  // 004B90E1 mov edx, [0x008C7004]
                    W32(c.eax, c.edx);  // 004B90E7 mov [eax], edx
                    c.eax = R32(0x8C7004u);  // 004B90E9 mov eax, [0x008C7004]
                    return Ret(c);  // 004B90EE ret
                }
                W32(0x8C7004u, c.edx);  // 004B90EF mov [0x008C7004], edx
                c.eax = c.edx;  // 004B90F5 mov eax, edx
                return Ret(c);  // 004B90F7 ret
            }
            if (c.ecx != 0x66CDC82Bu) {  // 004B90FE jz 0x004B914A
                if (c.ecx != 0x6FAAD04Au) {  // 004B9106 jz 0x004B912F
                    if (c.ecx != 0xA63403C6u) goto loc_004B922E;  // 004B910E jnz 0x004B922E
                    if (c.eax != 0) {  // 004B9116 jz 0x004B9126
                        c.ecx = R32(0x8C6FF8u);  // 004B9118 mov ecx, [0x008C6FF8]
                        W32(c.eax, c.ecx);  // 004B911E mov [eax], ecx
                        c.eax = R32(0x8C6FF8u);  // 004B9120 mov eax, [0x008C6FF8]
                        return Ret(c);  // 004B9125 ret
                    }
                    W32(0x8C6FF8u, c.edx);  // 004B9126 mov [0x008C6FF8], edx
                    c.eax = c.edx;  // 004B912C mov eax, edx
                    return Ret(c);  // 004B912E ret
                }
                if (c.eax != 0) {  // 004B9131 jz 0x004B9141
                    c.edx = R32(0x8C7010u);  // 004B9133 mov edx, [0x008C7010]
                    W32(c.eax, c.edx);  // 004B9139 mov [eax], edx
                    c.eax = R32(0x8C7010u);  // 004B913B mov eax, [0x008C7010]
                    return Ret(c);  // 004B9140 ret
                }
                W32(0x8C7010u, c.edx);  // 004B9141 mov [0x008C7010], edx
                c.eax = c.edx;  // 004B9147 mov eax, edx
                return Ret(c);  // 004B9149 ret
            }
            if (c.eax != 0) {  // 004B914C jz 0x004B915C
                c.ecx = R32(0x8C7034u);  // 004B914E mov ecx, [0x008C7034]
                W32(c.eax, c.ecx);  // 004B9154 mov [eax], ecx
                c.eax = R32(0x8C7034u);  // 004B9156 mov eax, [0x008C7034]
                return Ret(c);  // 004B915B ret
            }
            W32(0x8C7034u, c.edx);  // 004B915C mov [0x008C7034], edx
            c.eax = c.edx;  // 004B9162 mov eax, edx
            return Ret(c);  // 004B9164 ret
        }
        if (c.eax != 0) {  // 004B9167 jz 0x004B9177
            c.edx = R32(0x8C6FD4u);  // 004B9169 mov edx, [0x008C6FD4]
            W32(c.eax, c.edx);  // 004B916F mov [eax], edx
            c.eax = R32(0x8C6FD4u);  // 004B9171 mov eax, [0x008C6FD4]
            return Ret(c);  // 004B9176 ret
        }
        W32(0x8C6FD4u, c.edx);  // 004B9177 mov [0x008C6FD4], edx
        c.eax = c.edx;  // 004B917D mov eax, edx
        return Ret(c);  // 004B917F ret
    }
    if (c.ecx <= 0xD9C9F2DEu) {  // 004B9186 jnbe 0x004B9216
        if (c.ecx != 0xD9C9F2DEu) {  // 004B918C jz 0x004B91FB
            if (c.ecx != 0xD8110BADu) {  // 004B9194 jz 0x004B91E0
                if (c.ecx != 0xD9B93D58u) {  // 004B919C jz 0x004B91C5
                    if (c.ecx != 0xD9C9F2C0u) goto loc_004B922E;  // 004B91A4 jnz 0x004B922E
                    if (c.eax != 0) {  // 004B91AC jz 0x004B91BC
                        c.ecx = R32(0x8C7040u);  // 004B91AE mov ecx, [0x008C7040]
                        W32(c.eax, c.ecx);  // 004B91B4 mov [eax], ecx
                        c.eax = R32(0x8C7040u);  // 004B91B6 mov eax, [0x008C7040]
                        return Ret(c);  // 004B91BB ret
                    }
                    W32(0x8C7040u, c.edx);  // 004B91BC mov [0x008C7040], edx
                    c.eax = c.edx;  // 004B91C2 mov eax, edx
                    return Ret(c);  // 004B91C4 ret
                }
                if (c.eax != 0) {  // 004B91C7 jz 0x004B91D7
                    c.edx = R32(0x8C7028u);  // 004B91C9 mov edx, [0x008C7028]
                    W32(c.eax, c.edx);  // 004B91CF mov [eax], edx
                    c.eax = R32(0x8C7028u);  // 004B91D1 mov eax, [0x008C7028]
                    return Ret(c);  // 004B91D6 ret
                }
                W32(0x8C7028u, c.edx);  // 004B91D7 mov [0x008C7028], edx
                c.eax = c.edx;  // 004B91DD mov eax, edx
                return Ret(c);  // 004B91DF ret
            }
            if (c.eax != 0) {  // 004B91E2 jz 0x004B91F2
                c.ecx = R32(0x8C6FECu);  // 004B91E4 mov ecx, [0x008C6FEC]
                W32(c.eax, c.ecx);  // 004B91EA mov [eax], ecx
                c.eax = R32(0x8C6FECu);  // 004B91EC mov eax, [0x008C6FEC]
                return Ret(c);  // 004B91F1 ret
            }
            W32(0x8C6FECu, c.edx);  // 004B91F2 mov [0x008C6FEC], edx
            c.eax = c.edx;  // 004B91F8 mov eax, edx
            return Ret(c);  // 004B91FA ret
        }
        if (c.eax != 0) {  // 004B91FD jz 0x004B920D
            c.edx = R32(0x8C7064u);  // 004B91FF mov edx, [0x008C7064]
            W32(c.eax, c.edx);  // 004B9205 mov [eax], edx
            c.eax = R32(0x8C7064u);  // 004B9207 mov eax, [0x008C7064]
            return Ret(c);  // 004B920C ret
        }
        W32(0x8C7064u, c.edx);  // 004B920D mov [0x008C7064], edx
        c.eax = c.edx;  // 004B9213 mov eax, edx
        return Ret(c);  // 004B9215 ret
    }
    if (c.ecx == 0xF55A092Fu) goto loc_004B9267;  // 004B921C jz 0x004B9267
    if (c.ecx == 0xF9611DAAu) goto loc_004B924C;  // 004B9224 jz 0x004B924C
    if (c.ecx == 0xF96E1DAAu) goto loc_004B9231;  // 004B922C jz 0x004B9231
loc_004B922E:
    c.eax = 0u;  // 004B922E xor eax, eax
    return Ret(c);  // 004B9230 ret
loc_004B9231:
    if (c.eax != 0) {  // 004B9233 jz 0x004B9243
        c.ecx = R32(0x8C7070u);  // 004B9235 mov ecx, [0x008C7070]
        W32(c.eax, c.ecx);  // 004B923B mov [eax], ecx
        c.eax = R32(0x8C7070u);  // 004B923D mov eax, [0x008C7070]
        return Ret(c);  // 004B9242 ret
    }
    W32(0x8C7070u, c.edx);  // 004B9243 mov [0x008C7070], edx
    c.eax = c.edx;  // 004B9249 mov eax, edx
    return Ret(c);  // 004B924B ret
loc_004B924C:
    if (c.eax != 0) {  // 004B924E jz 0x004B925E
        c.edx = R32(0x8C704Cu);  // 004B9250 mov edx, [0x008C704C]
        W32(c.eax, c.edx);  // 004B9256 mov [eax], edx
        c.eax = R32(0x8C704Cu);  // 004B9258 mov eax, [0x008C704C]
        return Ret(c);  // 004B925D ret
    }
    W32(0x8C704Cu, c.edx);  // 004B925E mov [0x008C704C], edx
    c.eax = c.edx;  // 004B9264 mov eax, edx
    return Ret(c);  // 004B9266 ret
loc_004B9267:
    if (c.eax != 0) {  // 004B9269 jz 0x004B9279
        c.ecx = R32(0x8C701Cu);  // 004B926B mov ecx, [0x008C701C]
        W32(c.eax, c.ecx);  // 004B9271 mov [eax], ecx
        c.eax = R32(0x8C701Cu);  // 004B9273 mov eax, [0x008C701C]
        return Ret(c);  // 004B9278 ret
    }
    W32(0x8C701Cu, c.edx);  // 004B9279 mov [0x008C701C], edx
    c.eax = c.edx;  // 004B927F mov eax, edx
    return Ret(c);  // 004B9281 ret
}

// LevelScript_tunisia_AnimHandles_tunisia_halftrack_passenger2_4B9290 (004B9290): (key in ecx, out* in eax, value in edx) the oran_halftrack_passenger2 anim handle table: by the hashed anim name a static handle word read into *out, or set from edx when out is 0 (the same code as LevelScript_oran_AnimHandles_oran_halftrack_passenger2, 0x00467E20, of ORAN)
void LevelScript_tunisia_AnimHandles_tunisia_halftrack_passenger2_4B9290(X86Context& c) {
    if (c.ecx <= 0x99B93D58u) {  // 004B9296 jnbe 0x004B93C0
        if (c.ecx != 0x99B93D58u) {  // 004B929C jz 0x004B93A5
            if (c.ecx <= 0x444FF5EAu) {  // 004B92A8 jnbe 0x004B9338
                if (c.ecx != 0x444FF5EAu) {  // 004B92AE jz 0x004B931D
                    if (c.ecx != 0xEE378E4u) {  // 004B92B6 jz 0x004B9302
                        if (c.ecx != 0x27CB0F29u) {  // 004B92BE jz 0x004B92E7
                            if (c.ecx != 0x27CB7729u) goto loc_004B946E;  // 004B92C6 jnz 0x004B946E
                            if (c.eax != 0) {  // 004B92CE jz 0x004B92DE
                                c.ecx = R32(0x8C7124u);  // 004B92D0 mov ecx, [0x008C7124]
                                W32(c.eax, c.ecx);  // 004B92D6 mov [eax], ecx
                                c.eax = R32(0x8C7124u);  // 004B92D8 mov eax, [0x008C7124]
                                return Ret(c);  // 004B92DD ret
                            }
                            W32(0x8C7124u, c.edx);  // 004B92DE mov [0x008C7124], edx
                            c.eax = c.edx;  // 004B92E4 mov eax, edx
                            return Ret(c);  // 004B92E6 ret
                        }
                        if (c.eax != 0) {  // 004B92E9 jz 0x004B92F9
                            c.edx = R32(0x8C7100u);  // 004B92EB mov edx, [0x008C7100]
                            W32(c.eax, c.edx);  // 004B92F1 mov [eax], edx
                            c.eax = R32(0x8C7100u);  // 004B92F3 mov eax, [0x008C7100]
                            return Ret(c);  // 004B92F8 ret
                        }
                        W32(0x8C7100u, c.edx);  // 004B92F9 mov [0x008C7100], edx
                        c.eax = c.edx;  // 004B92FF mov eax, edx
                        return Ret(c);  // 004B9301 ret
                    }
                    if (c.eax != 0) {  // 004B9304 jz 0x004B9314
                        c.ecx = R32(0x8C7094u);  // 004B9306 mov ecx, [0x008C7094]
                        W32(c.eax, c.ecx);  // 004B930C mov [eax], ecx
                        c.eax = R32(0x8C7094u);  // 004B930E mov eax, [0x008C7094]
                        return Ret(c);  // 004B9313 ret
                    }
                    W32(0x8C7094u, c.edx);  // 004B9314 mov [0x008C7094], edx
                    c.eax = c.edx;  // 004B931A mov eax, edx
                    return Ret(c);  // 004B931C ret
                }
                if (c.eax != 0) {  // 004B931F jz 0x004B932F
                    c.edx = R32(0x8C70B8u);  // 004B9321 mov edx, [0x008C70B8]
                    W32(c.eax, c.edx);  // 004B9327 mov [eax], edx
                    c.eax = R32(0x8C70B8u);  // 004B9329 mov eax, [0x008C70B8]
                    return Ret(c);  // 004B932E ret
                }
                W32(0x8C70B8u, c.edx);  // 004B932F mov [0x008C70B8], edx
                c.eax = c.edx;  // 004B9335 mov eax, edx
                return Ret(c);  // 004B9337 ret
            }
            if (c.ecx != 0x64CDC82Bu) {  // 004B933E jz 0x004B938A
                if (c.ecx != 0x7FAAD04Au) {  // 004B9346 jz 0x004B936F
                    if (c.ecx != 0x98110BADu) goto loc_004B946E;  // 004B934E jnz 0x004B946E
                    if (c.eax != 0) {  // 004B9356 jz 0x004B9366
                        c.ecx = R32(0x8C70A0u);  // 004B9358 mov ecx, [0x008C70A0]
                        W32(c.eax, c.ecx);  // 004B935E mov [eax], ecx
                        c.eax = R32(0x8C70A0u);  // 004B9360 mov eax, [0x008C70A0]
                        return Ret(c);  // 004B9365 ret
                    }
                    W32(0x8C70A0u, c.edx);  // 004B9366 mov [0x008C70A0], edx
                    c.eax = c.edx;  // 004B936C mov eax, edx
                    return Ret(c);  // 004B936E ret
                }
                if (c.eax != 0) {  // 004B9371 jz 0x004B9381
                    c.edx = R32(0x8C70C4u);  // 004B9373 mov edx, [0x008C70C4]
                    W32(c.eax, c.edx);  // 004B9379 mov [eax], edx
                    c.eax = R32(0x8C70C4u);  // 004B937B mov eax, [0x008C70C4]
                    return Ret(c);  // 004B9380 ret
                }
                W32(0x8C70C4u, c.edx);  // 004B9381 mov [0x008C70C4], edx
                c.eax = c.edx;  // 004B9387 mov eax, edx
                return Ret(c);  // 004B9389 ret
            }
            if (c.eax != 0) {  // 004B938C jz 0x004B939C
                c.ecx = R32(0x8C70E8u);  // 004B938E mov ecx, [0x008C70E8]
                W32(c.eax, c.ecx);  // 004B9394 mov [eax], ecx
                c.eax = R32(0x8C70E8u);  // 004B9396 mov eax, [0x008C70E8]
                return Ret(c);  // 004B939B ret
            }
            W32(0x8C70E8u, c.edx);  // 004B939C mov [0x008C70E8], edx
            c.eax = c.edx;  // 004B93A2 mov eax, edx
            return Ret(c);  // 004B93A4 ret
        }
        if (c.eax != 0) {  // 004B93A7 jz 0x004B93B7
            c.edx = R32(0x8C70DCu);  // 004B93A9 mov edx, [0x008C70DC]
            W32(c.eax, c.edx);  // 004B93AF mov [eax], edx
            c.eax = R32(0x8C70DCu);  // 004B93B1 mov eax, [0x008C70DC]
            return Ret(c);  // 004B93B6 ret
        }
        W32(0x8C70DCu, c.edx);  // 004B93B7 mov [0x008C70DC], edx
        c.eax = c.edx;  // 004B93BD mov eax, edx
        return Ret(c);  // 004B93BF ret
    }
    if (c.ecx <= 0xB4F437BFu) {  // 004B93C6 jnbe 0x004B9456
        if (c.ecx != 0xB4F437BFu) {  // 004B93CC jz 0x004B943B
            if (c.ecx != 0x99C9F2C0u) {  // 004B93D4 jz 0x004B9420
                if (c.ecx != 0x99C9F2DEu) {  // 004B93DC jz 0x004B9405
                    if (c.ecx != 0xA63402C6u) goto loc_004B946E;  // 004B93E4 jnz 0x004B946E
                    if (c.eax != 0) {  // 004B93EC jz 0x004B93FC
                        c.ecx = R32(0x8C70ACu);  // 004B93EE mov ecx, [0x008C70AC]
                        W32(c.eax, c.ecx);  // 004B93F4 mov [eax], ecx
                        c.eax = R32(0x8C70ACu);  // 004B93F6 mov eax, [0x008C70AC]
                        return Ret(c);  // 004B93FB ret
                    }
                    W32(0x8C70ACu, c.edx);  // 004B93FC mov [0x008C70AC], edx
                    c.eax = c.edx;  // 004B9402 mov eax, edx
                    return Ret(c);  // 004B9404 ret
                }
                if (c.eax != 0) {  // 004B9407 jz 0x004B9417
                    c.edx = R32(0x8C7118u);  // 004B9409 mov edx, [0x008C7118]
                    W32(c.eax, c.edx);  // 004B940F mov [eax], edx
                    c.eax = R32(0x8C7118u);  // 004B9411 mov eax, [0x008C7118]
                    return Ret(c);  // 004B9416 ret
                }
                W32(0x8C7118u, c.edx);  // 004B9417 mov [0x008C7118], edx
                c.eax = c.edx;  // 004B941D mov eax, edx
                return Ret(c);  // 004B941F ret
            }
            if (c.eax != 0) {  // 004B9422 jz 0x004B9432
                c.ecx = R32(0x8C70F4u);  // 004B9424 mov ecx, [0x008C70F4]
                W32(c.eax, c.ecx);  // 004B942A mov [eax], ecx
                c.eax = R32(0x8C70F4u);  // 004B942C mov eax, [0x008C70F4]
                return Ret(c);  // 004B9431 ret
            }
            W32(0x8C70F4u, c.edx);  // 004B9432 mov [0x008C70F4], edx
            c.eax = c.edx;  // 004B9438 mov eax, edx
            return Ret(c);  // 004B943A ret
        }
        if (c.eax != 0) {  // 004B943D jz 0x004B944D
            c.edx = R32(0x8C7088u);  // 004B943F mov edx, [0x008C7088]
            W32(c.eax, c.edx);  // 004B9445 mov [eax], edx
            c.eax = R32(0x8C7088u);  // 004B9447 mov eax, [0x008C7088]
            return Ret(c);  // 004B944C ret
        }
        W32(0x8C7088u, c.edx);  // 004B944D mov [0x008C7088], edx
        c.eax = c.edx;  // 004B9453 mov eax, edx
        return Ret(c);  // 004B9455 ret
    }
    if (c.ecx == 0xF55A092Du) goto loc_004B94A7;  // 004B945C jz 0x004B94A7
    if (c.ecx == 0xF961FE30u) goto loc_004B948C;  // 004B9464 jz 0x004B948C
    if (c.ecx == 0xF96EFE30u) goto loc_004B9471;  // 004B946C jz 0x004B9471
loc_004B946E:
    c.eax = 0u;  // 004B946E xor eax, eax
    return Ret(c);  // 004B9470 ret
loc_004B9471:
    if (c.eax != 0) {  // 004B9473 jz 0x004B9483
        c.ecx = R32(0x8C7130u);  // 004B9475 mov ecx, [0x008C7130]
        W32(c.eax, c.ecx);  // 004B947B mov [eax], ecx
        c.eax = R32(0x8C7130u);  // 004B947D mov eax, [0x008C7130]
        return Ret(c);  // 004B9482 ret
    }
    W32(0x8C7130u, c.edx);  // 004B9483 mov [0x008C7130], edx
    c.eax = c.edx;  // 004B9489 mov eax, edx
    return Ret(c);  // 004B948B ret
loc_004B948C:
    if (c.eax != 0) {  // 004B948E jz 0x004B949E
        c.edx = R32(0x8C710Cu);  // 004B9490 mov edx, [0x008C710C]
        W32(c.eax, c.edx);  // 004B9496 mov [eax], edx
        c.eax = R32(0x8C710Cu);  // 004B9498 mov eax, [0x008C710C]
        return Ret(c);  // 004B949D ret
    }
    W32(0x8C710Cu, c.edx);  // 004B949E mov [0x008C710C], edx
    c.eax = c.edx;  // 004B94A4 mov eax, edx
    return Ret(c);  // 004B94A6 ret
loc_004B94A7:
    if (c.eax != 0) {  // 004B94A9 jz 0x004B94B9
        c.ecx = R32(0x8C70D0u);  // 004B94AB mov ecx, [0x008C70D0]
        W32(c.eax, c.ecx);  // 004B94B1 mov [eax], ecx
        c.eax = R32(0x8C70D0u);  // 004B94B3 mov eax, [0x008C70D0]
        return Ret(c);  // 004B94B8 ret
    }
    W32(0x8C70D0u, c.edx);  // 004B94B9 mov [0x008C70D0], edx
    c.eax = c.edx;  // 004B94BF mov eax, edx
    return Ret(c);  // 004B94C1 ret
}

// LevelScript_tunisia_AnimHandles_tunisia_halftrack_passenger2_4BA2A0 (004BA2A0): (key in ecx, out* in eax, value in edx) the oran_halftrack_passenger2 anim handle table: by the hashed anim name a static handle word read into *out, or set from edx when out is 0 (the same code as LevelScript_oran_AnimHandles_oran_halftrack_passenger2, 0x00467E20, of ORAN)
void LevelScript_tunisia_AnimHandles_tunisia_halftrack_passenger2_4BA2A0(X86Context& c) {
    if (c.ecx <= 0x99B93D59u) {  // 004BA2A6 jnbe 0x004BA3D0
        if (c.ecx != 0x99B93D59u) {  // 004BA2AC jz 0x004BA3B5
            if (c.ecx <= 0x27CB7329u) {  // 004BA2B8 jnbe 0x004BA348
                if (c.ecx != 0x27CB7329u) {  // 004BA2BE jz 0x004BA32D
                    if (c.ecx != 0x44FF5EAu) {  // 004BA2C6 jz 0x004BA312
                        if (c.ecx != 0xEE3F8E4u) {  // 004BA2CE jz 0x004BA2F7
                            if (c.ecx != 0x27CB0B29u) goto loc_004BA47E;  // 004BA2D6 jnz 0x004BA47E
                            if (c.eax != 0) {  // 004BA2DE jz 0x004BA2EE
                                c.ecx = R32(0x8C7634u);  // 004BA2E0 mov ecx, [0x008C7634]
                                W32(c.eax, c.ecx);  // 004BA2E6 mov [eax], ecx
                                c.eax = R32(0x8C7634u);  // 004BA2E8 mov eax, [0x008C7634]
                                return Ret(c);  // 004BA2ED ret
                            }
                            W32(0x8C7634u, c.edx);  // 004BA2EE mov [0x008C7634], edx
                            c.eax = c.edx;  // 004BA2F4 mov eax, edx
                            return Ret(c);  // 004BA2F6 ret
                        }
                        if (c.eax != 0) {  // 004BA2F9 jz 0x004BA309
                            c.edx = R32(0x8C75C8u);  // 004BA2FB mov edx, [0x008C75C8]
                            W32(c.eax, c.edx);  // 004BA301 mov [eax], edx
                            c.eax = R32(0x8C75C8u);  // 004BA303 mov eax, [0x008C75C8]
                            return Ret(c);  // 004BA308 ret
                        }
                        W32(0x8C75C8u, c.edx);  // 004BA309 mov [0x008C75C8], edx
                        c.eax = c.edx;  // 004BA30F mov eax, edx
                        return Ret(c);  // 004BA311 ret
                    }
                    if (c.eax != 0) {  // 004BA314 jz 0x004BA324
                        c.ecx = R32(0x8C75ECu);  // 004BA316 mov ecx, [0x008C75EC]
                        W32(c.eax, c.ecx);  // 004BA31C mov [eax], ecx
                        c.eax = R32(0x8C75ECu);  // 004BA31E mov eax, [0x008C75EC]
                        return Ret(c);  // 004BA323 ret
                    }
                    W32(0x8C75ECu, c.edx);  // 004BA324 mov [0x008C75EC], edx
                    c.eax = c.edx;  // 004BA32A mov eax, edx
                    return Ret(c);  // 004BA32C ret
                }
                if (c.eax != 0) {  // 004BA32F jz 0x004BA33F
                    c.edx = R32(0x8C7658u);  // 004BA331 mov edx, [0x008C7658]
                    W32(c.eax, c.edx);  // 004BA337 mov [eax], edx
                    c.eax = R32(0x8C7658u);  // 004BA339 mov eax, [0x008C7658]
                    return Ret(c);  // 004BA33E ret
                }
                W32(0x8C7658u, c.edx);  // 004BA33F mov [0x008C7658], edx
                c.eax = c.edx;  // 004BA345 mov eax, edx
                return Ret(c);  // 004BA347 ret
            }
            if (c.ecx != 0x3FAAD04Au) {  // 004BA34E jz 0x004BA39A
                if (c.ecx != 0x6CCDC82Bu) {  // 004BA356 jz 0x004BA37F
                    if (c.ecx != 0x98110BACu) goto loc_004BA47E;  // 004BA35E jnz 0x004BA47E
                    if (c.eax != 0) {  // 004BA366 jz 0x004BA376
                        c.ecx = R32(0x8C75D4u);  // 004BA368 mov ecx, [0x008C75D4]
                        W32(c.eax, c.ecx);  // 004BA36E mov [eax], ecx
                        c.eax = R32(0x8C75D4u);  // 004BA370 mov eax, [0x008C75D4]
                        return Ret(c);  // 004BA375 ret
                    }
                    W32(0x8C75D4u, c.edx);  // 004BA376 mov [0x008C75D4], edx
                    c.eax = c.edx;  // 004BA37C mov eax, edx
                    return Ret(c);  // 004BA37E ret
                }
                if (c.eax != 0) {  // 004BA381 jz 0x004BA391
                    c.edx = R32(0x8C761Cu);  // 004BA383 mov edx, [0x008C761C]
                    W32(c.eax, c.edx);  // 004BA389 mov [eax], edx
                    c.eax = R32(0x8C761Cu);  // 004BA38B mov eax, [0x008C761C]
                    return Ret(c);  // 004BA390 ret
                }
                W32(0x8C761Cu, c.edx);  // 004BA391 mov [0x008C761C], edx
                c.eax = c.edx;  // 004BA397 mov eax, edx
                return Ret(c);  // 004BA399 ret
            }
            if (c.eax != 0) {  // 004BA39C jz 0x004BA3AC
                c.ecx = R32(0x8C75F8u);  // 004BA39E mov ecx, [0x008C75F8]
                W32(c.eax, c.ecx);  // 004BA3A4 mov [eax], ecx
                c.eax = R32(0x8C75F8u);  // 004BA3A6 mov eax, [0x008C75F8]
                return Ret(c);  // 004BA3AB ret
            }
            W32(0x8C75F8u, c.edx);  // 004BA3AC mov [0x008C75F8], edx
            c.eax = c.edx;  // 004BA3B2 mov eax, edx
            return Ret(c);  // 004BA3B4 ret
        }
        if (c.eax != 0) {  // 004BA3B7 jz 0x004BA3C7
            c.edx = R32(0x8C7610u);  // 004BA3B9 mov edx, [0x008C7610]
            W32(c.eax, c.edx);  // 004BA3BF mov [eax], edx
            c.eax = R32(0x8C7610u);  // 004BA3C1 mov eax, [0x008C7610]
            return Ret(c);  // 004BA3C6 ret
        }
        W32(0x8C7610u, c.edx);  // 004BA3C7 mov [0x008C7610], edx
        c.eax = c.edx;  // 004BA3CD mov eax, edx
        return Ret(c);  // 004BA3CF ret
    }
    if (c.ecx <= 0xB6F437BFu) {  // 004BA3D6 jnbe 0x004BA466
        if (c.ecx != 0xB6F437BFu) {  // 004BA3DC jz 0x004BA44B
            if (c.ecx != 0x99C9F2C1u) {  // 004BA3E4 jz 0x004BA430
                if (c.ecx != 0x99C9F2DFu) {  // 004BA3EC jz 0x004BA415
                    if (c.ecx != 0xA63406C6u) goto loc_004BA47E;  // 004BA3F4 jnz 0x004BA47E
                    if (c.eax != 0) {  // 004BA3FC jz 0x004BA40C
                        c.ecx = R32(0x8C75E0u);  // 004BA3FE mov ecx, [0x008C75E0]
                        W32(c.eax, c.ecx);  // 004BA404 mov [eax], ecx
                        c.eax = R32(0x8C75E0u);  // 004BA406 mov eax, [0x008C75E0]
                        return Ret(c);  // 004BA40B ret
                    }
                    W32(0x8C75E0u, c.edx);  // 004BA40C mov [0x008C75E0], edx
                    c.eax = c.edx;  // 004BA412 mov eax, edx
                    return Ret(c);  // 004BA414 ret
                }
                if (c.eax != 0) {  // 004BA417 jz 0x004BA427
                    c.edx = R32(0x8C764Cu);  // 004BA419 mov edx, [0x008C764C]
                    W32(c.eax, c.edx);  // 004BA41F mov [eax], edx
                    c.eax = R32(0x8C764Cu);  // 004BA421 mov eax, [0x008C764C]
                    return Ret(c);  // 004BA426 ret
                }
                W32(0x8C764Cu, c.edx);  // 004BA427 mov [0x008C764C], edx
                c.eax = c.edx;  // 004BA42D mov eax, edx
                return Ret(c);  // 004BA42F ret
            }
            if (c.eax != 0) {  // 004BA432 jz 0x004BA442
                c.ecx = R32(0x8C7628u);  // 004BA434 mov ecx, [0x008C7628]
                W32(c.eax, c.ecx);  // 004BA43A mov [eax], ecx
                c.eax = R32(0x8C7628u);  // 004BA43C mov eax, [0x008C7628]
                return Ret(c);  // 004BA441 ret
            }
            W32(0x8C7628u, c.edx);  // 004BA442 mov [0x008C7628], edx
            c.eax = c.edx;  // 004BA448 mov eax, edx
            return Ret(c);  // 004BA44A ret
        }
        if (c.eax != 0) {  // 004BA44D jz 0x004BA45D
            c.edx = R32(0x8C75BCu);  // 004BA44F mov edx, [0x008C75BC]
            W32(c.eax, c.edx);  // 004BA455 mov [eax], edx
            c.eax = R32(0x8C75BCu);  // 004BA457 mov eax, [0x008C75BC]
            return Ret(c);  // 004BA45C ret
        }
        W32(0x8C75BCu, c.edx);  // 004BA45D mov [0x008C75BC], edx
        c.eax = c.edx;  // 004BA463 mov eax, edx
        return Ret(c);  // 004BA465 ret
    }
    if (c.ecx == 0xF55A0925u) goto loc_004BA4B7;  // 004BA46C jz 0x004BA4B7
    if (c.ecx == 0xF9617E30u) goto loc_004BA49C;  // 004BA474 jz 0x004BA49C
    if (c.ecx == 0xF96E7E30u) goto loc_004BA481;  // 004BA47C jz 0x004BA481
loc_004BA47E:
    c.eax = 0u;  // 004BA47E xor eax, eax
    return Ret(c);  // 004BA480 ret
loc_004BA481:
    if (c.eax != 0) {  // 004BA483 jz 0x004BA493
        c.ecx = R32(0x8C7664u);  // 004BA485 mov ecx, [0x008C7664]
        W32(c.eax, c.ecx);  // 004BA48B mov [eax], ecx
        c.eax = R32(0x8C7664u);  // 004BA48D mov eax, [0x008C7664]
        return Ret(c);  // 004BA492 ret
    }
    W32(0x8C7664u, c.edx);  // 004BA493 mov [0x008C7664], edx
    c.eax = c.edx;  // 004BA499 mov eax, edx
    return Ret(c);  // 004BA49B ret
loc_004BA49C:
    if (c.eax != 0) {  // 004BA49E jz 0x004BA4AE
        c.edx = R32(0x8C7640u);  // 004BA4A0 mov edx, [0x008C7640]
        W32(c.eax, c.edx);  // 004BA4A6 mov [eax], edx
        c.eax = R32(0x8C7640u);  // 004BA4A8 mov eax, [0x008C7640]
        return Ret(c);  // 004BA4AD ret
    }
    W32(0x8C7640u, c.edx);  // 004BA4AE mov [0x008C7640], edx
    c.eax = c.edx;  // 004BA4B4 mov eax, edx
    return Ret(c);  // 004BA4B6 ret
loc_004BA4B7:
    if (c.eax != 0) {  // 004BA4B9 jz 0x004BA4C9
        c.ecx = R32(0x8C7604u);  // 004BA4BB mov ecx, [0x008C7604]
        W32(c.eax, c.ecx);  // 004BA4C1 mov [eax], ecx
        c.eax = R32(0x8C7604u);  // 004BA4C3 mov eax, [0x008C7604]
        return Ret(c);  // 004BA4C8 ret
    }
    W32(0x8C7604u, c.edx);  // 004BA4C9 mov [0x008C7604], edx
    c.eax = c.edx;  // 004BA4CF mov eax, edx
    return Ret(c);  // 004BA4D1 ret
}

// LevelScript_tunisia_AnimHandles_tunisia_halftrack_passenger2_4BA660 (004BA660): (key in ecx, out* in eax, value in edx) the oran_halftrack_passenger2 anim handle table: by the hashed anim name a static handle word read into *out, or set from edx when out is 0 (the same code as LevelScript_oran_AnimHandles_oran_halftrack_passenger2, 0x00467E20, of ORAN)
void LevelScript_tunisia_AnimHandles_tunisia_halftrack_passenger2_4BA660(X86Context& c) {
    if (c.ecx <= 0x27CB0929u) {  // 004BA666 jnbe 0x004BA790
        if (c.ecx != 0x27CB0929u) {  // 004BA66C jz 0x004BA775
            if (c.ecx <= 0x19C9F2C1u) {  // 004BA678 jnbe 0x004BA708
                if (c.ecx != 0x19C9F2C1u) {  // 004BA67E jz 0x004BA6ED
                    if (c.ecx != 0xEE3B8E4u) {  // 004BA686 jz 0x004BA6D2
                        if (c.ecx != 0x18110BACu) {  // 004BA68E jz 0x004BA6B7
                            if (c.ecx != 0x19B93D59u) goto loc_004BA83E;  // 004BA696 jnz 0x004BA83E
                            if (c.eax != 0) {  // 004BA69E jz 0x004BA6AE
                                c.ecx = R32(0x8C773Cu);  // 004BA6A0 mov ecx, [0x008C773C]
                                W32(c.eax, c.ecx);  // 004BA6A6 mov [eax], ecx
                                c.eax = R32(0x8C773Cu);  // 004BA6A8 mov eax, [0x008C773C]
                                return Ret(c);  // 004BA6AD ret
                            }
                            W32(0x8C773Cu, c.edx);  // 004BA6AE mov [0x008C773C], edx
                            c.eax = c.edx;  // 004BA6B4 mov eax, edx
                            return Ret(c);  // 004BA6B6 ret
                        }
                        if (c.eax != 0) {  // 004BA6B9 jz 0x004BA6C9
                            c.edx = R32(0x8C7700u);  // 004BA6BB mov edx, [0x008C7700]
                            W32(c.eax, c.edx);  // 004BA6C1 mov [eax], edx
                            c.eax = R32(0x8C7700u);  // 004BA6C3 mov eax, [0x008C7700]
                            return Ret(c);  // 004BA6C8 ret
                        }
                        W32(0x8C7700u, c.edx);  // 004BA6C9 mov [0x008C7700], edx
                        c.eax = c.edx;  // 004BA6CF mov eax, edx
                        return Ret(c);  // 004BA6D1 ret
                    }
                    if (c.eax != 0) {  // 004BA6D4 jz 0x004BA6E4
                        c.ecx = R32(0x8C76F4u);  // 004BA6D6 mov ecx, [0x008C76F4]
                        W32(c.eax, c.ecx);  // 004BA6DC mov [eax], ecx
                        c.eax = R32(0x8C76F4u);  // 004BA6DE mov eax, [0x008C76F4]
                        return Ret(c);  // 004BA6E3 ret
                    }
                    W32(0x8C76F4u, c.edx);  // 004BA6E4 mov [0x008C76F4], edx
                    c.eax = c.edx;  // 004BA6EA mov eax, edx
                    return Ret(c);  // 004BA6EC ret
                }
                if (c.eax != 0) {  // 004BA6EF jz 0x004BA6FF
                    c.edx = R32(0x8C7754u);  // 004BA6F1 mov edx, [0x008C7754]
                    W32(c.eax, c.edx);  // 004BA6F7 mov [eax], edx
                    c.eax = R32(0x8C7754u);  // 004BA6F9 mov eax, [0x008C7754]
                    return Ret(c);  // 004BA6FE ret
                }
                W32(0x8C7754u, c.edx);  // 004BA6FF mov [0x008C7754], edx
                c.eax = c.edx;  // 004BA705 mov eax, edx
                return Ret(c);  // 004BA707 ret
            }
            if (c.ecx != 0x19C9F2DFu) {  // 004BA70E jz 0x004BA75A
                if (c.ecx != 0x1FAAD04Au) {  // 004BA716 jz 0x004BA73F
                    if (c.ecx != 0x244FF5EAu) goto loc_004BA83E;  // 004BA71E jnz 0x004BA83E
                    if (c.eax != 0) {  // 004BA726 jz 0x004BA736
                        c.ecx = R32(0x8C7718u);  // 004BA728 mov ecx, [0x008C7718]
                        W32(c.eax, c.ecx);  // 004BA72E mov [eax], ecx
                        c.eax = R32(0x8C7718u);  // 004BA730 mov eax, [0x008C7718]
                        return Ret(c);  // 004BA735 ret
                    }
                    W32(0x8C7718u, c.edx);  // 004BA736 mov [0x008C7718], edx
                    c.eax = c.edx;  // 004BA73C mov eax, edx
                    return Ret(c);  // 004BA73E ret
                }
                if (c.eax != 0) {  // 004BA741 jz 0x004BA751
                    c.edx = R32(0x8C7724u);  // 004BA743 mov edx, [0x008C7724]
                    W32(c.eax, c.edx);  // 004BA749 mov [eax], edx
                    c.eax = R32(0x8C7724u);  // 004BA74B mov eax, [0x008C7724]
                    return Ret(c);  // 004BA750 ret
                }
                W32(0x8C7724u, c.edx);  // 004BA751 mov [0x008C7724], edx
                c.eax = c.edx;  // 004BA757 mov eax, edx
                return Ret(c);  // 004BA759 ret
            }
            if (c.eax != 0) {  // 004BA75C jz 0x004BA76C
                c.ecx = R32(0x8C7778u);  // 004BA75E mov ecx, [0x008C7778]
                W32(c.eax, c.ecx);  // 004BA764 mov [eax], ecx
                c.eax = R32(0x8C7778u);  // 004BA766 mov eax, [0x008C7778]
                return Ret(c);  // 004BA76B ret
            }
            W32(0x8C7778u, c.edx);  // 004BA76C mov [0x008C7778], edx
            c.eax = c.edx;  // 004BA772 mov eax, edx
            return Ret(c);  // 004BA774 ret
        }
        if (c.eax != 0) {  // 004BA777 jz 0x004BA787
            c.edx = R32(0x8C7760u);  // 004BA779 mov edx, [0x008C7760]
            W32(c.eax, c.edx);  // 004BA77F mov [eax], edx
            c.eax = R32(0x8C7760u);  // 004BA781 mov eax, [0x008C7760]
            return Ret(c);  // 004BA786 ret
        }
        W32(0x8C7760u, c.edx);  // 004BA787 mov [0x008C7760], edx
        c.eax = c.edx;  // 004BA78D mov eax, edx
        return Ret(c);  // 004BA78F ret
    }
    if (c.ecx <= 0xB7F437BFu) {  // 004BA796 jnbe 0x004BA826
        if (c.ecx != 0xB7F437BFu) {  // 004BA79C jz 0x004BA80B
            if (c.ecx != 0x27CB7129u) {  // 004BA7A4 jz 0x004BA7F0
                if (c.ecx != 0x68CDC82Bu) {  // 004BA7AC jz 0x004BA7D5
                    if (c.ecx != 0xA63404C6u) goto loc_004BA83E;  // 004BA7B4 jnz 0x004BA83E
                    if (c.eax != 0) {  // 004BA7BC jz 0x004BA7CC
                        c.ecx = R32(0x8C770Cu);  // 004BA7BE mov ecx, [0x008C770C]
                        W32(c.eax, c.ecx);  // 004BA7C4 mov [eax], ecx
                        c.eax = R32(0x8C770Cu);  // 004BA7C6 mov eax, [0x008C770C]
                        return Ret(c);  // 004BA7CB ret
                    }
                    W32(0x8C770Cu, c.edx);  // 004BA7CC mov [0x008C770C], edx
                    c.eax = c.edx;  // 004BA7D2 mov eax, edx
                    return Ret(c);  // 004BA7D4 ret
                }
                if (c.eax != 0) {  // 004BA7D7 jz 0x004BA7E7
                    c.edx = R32(0x8C7748u);  // 004BA7D9 mov edx, [0x008C7748]
                    W32(c.eax, c.edx);  // 004BA7DF mov [eax], edx
                    c.eax = R32(0x8C7748u);  // 004BA7E1 mov eax, [0x008C7748]
                    return Ret(c);  // 004BA7E6 ret
                }
                W32(0x8C7748u, c.edx);  // 004BA7E7 mov [0x008C7748], edx
                c.eax = c.edx;  // 004BA7ED mov eax, edx
                return Ret(c);  // 004BA7EF ret
            }
            if (c.eax != 0) {  // 004BA7F2 jz 0x004BA802
                c.ecx = R32(0x8C7784u);  // 004BA7F4 mov ecx, [0x008C7784]
                W32(c.eax, c.ecx);  // 004BA7FA mov [eax], ecx
                c.eax = R32(0x8C7784u);  // 004BA7FC mov eax, [0x008C7784]
                return Ret(c);  // 004BA801 ret
            }
            W32(0x8C7784u, c.edx);  // 004BA802 mov [0x008C7784], edx
            c.eax = c.edx;  // 004BA808 mov eax, edx
            return Ret(c);  // 004BA80A ret
        }
        if (c.eax != 0) {  // 004BA80D jz 0x004BA81D
            c.edx = R32(0x8C76E8u);  // 004BA80F mov edx, [0x008C76E8]
            W32(c.eax, c.edx);  // 004BA815 mov [eax], edx
            c.eax = R32(0x8C76E8u);  // 004BA817 mov eax, [0x008C76E8]
            return Ret(c);  // 004BA81C ret
        }
        W32(0x8C76E8u, c.edx);  // 004BA81D mov [0x008C76E8], edx
        c.eax = c.edx;  // 004BA823 mov eax, edx
        return Ret(c);  // 004BA825 ret
    }
    if (c.ecx == 0xF55A0921u) goto loc_004BA877;  // 004BA82C jz 0x004BA877
    if (c.ecx == 0xF9613E30u) goto loc_004BA85C;  // 004BA834 jz 0x004BA85C
    if (c.ecx == 0xF96E3E30u) goto loc_004BA841;  // 004BA83C jz 0x004BA841
loc_004BA83E:
    c.eax = 0u;  // 004BA83E xor eax, eax
    return Ret(c);  // 004BA840 ret
loc_004BA841:
    if (c.eax != 0) {  // 004BA843 jz 0x004BA853
        c.ecx = R32(0x8C7790u);  // 004BA845 mov ecx, [0x008C7790]
        W32(c.eax, c.ecx);  // 004BA84B mov [eax], ecx
        c.eax = R32(0x8C7790u);  // 004BA84D mov eax, [0x008C7790]
        return Ret(c);  // 004BA852 ret
    }
    W32(0x8C7790u, c.edx);  // 004BA853 mov [0x008C7790], edx
    c.eax = c.edx;  // 004BA859 mov eax, edx
    return Ret(c);  // 004BA85B ret
loc_004BA85C:
    if (c.eax != 0) {  // 004BA85E jz 0x004BA86E
        c.edx = R32(0x8C776Cu);  // 004BA860 mov edx, [0x008C776C]
        W32(c.eax, c.edx);  // 004BA866 mov [eax], edx
        c.eax = R32(0x8C776Cu);  // 004BA868 mov eax, [0x008C776C]
        return Ret(c);  // 004BA86D ret
    }
    W32(0x8C776Cu, c.edx);  // 004BA86E mov [0x008C776C], edx
    c.eax = c.edx;  // 004BA874 mov eax, edx
    return Ret(c);  // 004BA876 ret
loc_004BA877:
    if (c.eax != 0) {  // 004BA879 jz 0x004BA889
        c.ecx = R32(0x8C7730u);  // 004BA87B mov ecx, [0x008C7730]
        W32(c.eax, c.ecx);  // 004BA881 mov [eax], ecx
        c.eax = R32(0x8C7730u);  // 004BA883 mov eax, [0x008C7730]
        return Ret(c);  // 004BA888 ret
    }
    W32(0x8C7730u, c.edx);  // 004BA889 mov [0x008C7730], edx
    c.eax = c.edx;  // 004BA88F mov eax, edx
    return Ret(c);  // 004BA891 ret
}

// BroLvl_tunisia_SetupEvent4Panzer1Targets (004D1C00): the texts event4_panzer_1, tunisia2::event4_AddFriendlyTargetsToTank; calls ScriptString_FromText, ScriptString_Release, ScrIface_Jump9E8, ScriptKeyTable_GetArray, BroScr_AppendIfValidEnt, Scr_HashName, FUN_004ca3d0; the script interface's 0x9221C4, 0x922214, 0x922928, 0x92216C, 0x9221C0; an SEH frame (the same code as BroLvl_tunisia_SetupEvent4Panzer1Targets, 0x004D1AE0, of TUNISIA)
void BroLvl_tunisia_SetupEvent4Panzer1Targets(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004D1C00 push 0xFFFFFFFF
    Push(c, 0x34514Au);  // 004D1C02 push 0x34514A
    c.eax = R32(c.fs_base);  // 004D1C07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004D1C0D push eax
    W32(c.fs_base, c.esp);  // 004D1C0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004D1C15 sub esp, 0x08
    Push(c, c.esi);  // 004D1C18 push esi
    Push(c, 0x7FEE78u);  // 004D1C19 push 0x7FEE78
    c.ecx = c.esp + 0x8u;  // 004D1C1E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004D1C27);  // 004D1C22 call 0x0011EB50
    Push(c, 0x0u);  // 004D1C27 push 0x00
    Push(c, 0x0u);  // 004D1C29 push 0x00
    Push(c, 0x0u);  // 004D1C2B push 0x00
    c.eax = c.esp + 0x10u;  // 004D1C2D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004D1C31 push 0xD786B4C
    Push(c, c.eax);  // 004D1C36 push eax
    W32(c.esp + 0x28u, 0x0u);  // 004D1C37 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x004D1C45);  // 004D1C3F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004D1C45 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004D1C48 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004D1C4C mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004D1C4E mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004D1C5B);  // 004D1C56 call 0x0011D640
    Push(c, c.esi);  // 004D1C5B push esi
    CallAt(c, R32(0x922214u), 0x004D1C62);  // 004D1C5C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004D1C62 add esp, 0x04
    if (c.eax == 0) goto loc_004D1CFC;  // 004D1C67 jz 0x004D1CFC
    Push(c, 0xCu);  // 004D1C6D push 0x0C
    CallAt(c, R32(0x922928u), 0x004D1C75);  // 004D1C6F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004D1C75 add esp, 0x04
    if (c.eax != 0) {  // 004D1C7A jz 0x004D1C8E
        W32(c.eax, 0x7F5BA0u);  // 004D1C7C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4CEFF0u);  // 004D1C82 mov dword ptr [eax+0x04], 0x4CEFF0
        W32(c.eax + 0x8u, c.esi);  // 004D1C89 mov [eax+0x08], esi
        goto loc_004D1C90;  // 004D1C8C jmp 0x004D1C90
    }
    c.eax = 0u;  // 004D1C8E xor eax, eax
loc_004D1C90:
    Push(c, 0x0u);  // 004D1C90 push 0x00
    Push(c, c.eax);  // 004D1C92 push eax
    Push(c, c.esi);  // 004D1C93 push esi
    Push(c, 0x0u);  // 004D1C94 push 0x00
    Push(c, 0x0u);  // 004D1C96 push 0x00
    Push(c, 0x0u);  // 004D1C98 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004D1CA0);  // 004D1C9A call [0x0092216C]
    c.ecx = R32(0x921D6Cu);  // 004D1CA0 mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x6ECu);  // 004D1CA6 mov edx, [ecx+0x6EC]
    c.esp = c.esp + 0x14u;  // 004D1CAC add esp, 0x14
    c.eax = c.esp;  // 004D1CAF mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004D1CB1 mov [esp+0x08], esp
    Push(c, c.esi);  // 004D1CB5 push esi
    W32(c.eax, c.edx);  // 004D1CB6 mov [eax], edx
    CallAt(c, 0x0011DB20, 0x004D1CBD);  // 004D1CB8 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004D1CBD add esp, 0x04
    if (c.eax == 0) {  // 004D1CC2 jnz 0x004D1CC9
        c.eax = 0x922E94u;  // 004D1CC4 mov eax, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004D1CC9 push 0xB527D7F6
    c.ecx = c.eax;  // 004D1CCE mov ecx, eax
    CallAt(c, 0x0045CD50, 0x004D1CD5);  // 004D1CD0 call 0x0045CD50
    Push(c, c.eax);  // 004D1CD5 push eax
    CallAt(c, 0x001A8840, 0x004D1CDB);  // 004D1CD6 call 0x001A8840
    c.eax = c.esp + 0x10u;  // 004D1CDB lea eax, [esp+0x10]
    Push(c, 0x7FEE88u);  // 004D1CDF push 0x7FEE88
    Push(c, c.eax);  // 004D1CE4 push eax
    CallAt(c, 0x0011D890, 0x004D1CEA);  // 004D1CE5 call 0x0011D890
    c.eax = R32(c.eax);  // 004D1CEA mov eax, [eax]
    Push(c, c.eax);  // 004D1CEC push eax
    Push(c, 0xCE270885u);  // 004D1CED push 0xCE270885
    Push(c, c.esi);  // 004D1CF2 push esi
    CallAt(c, R32(0x9221C0u), 0x004D1CF9);  // 004D1CF3 call [0x009221C0]
    c.esp = c.esp + 0x1Cu;  // 004D1CF9 add esp, 0x1C
loc_004D1CFC:
    Push(c, c.ecx);  // 004D1CFC push ecx
    c.eax = c.esp;  // 004D1CFD mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 004D1CFF mov [esp+0x08], esp
    W32(c.eax, c.esi);  // 004D1D03 mov [eax], esi
    CallAt(c, 0x004CA3D0, 0x004D1D0A);  // 004D1D05 call 0x004CA3D0
    c.ecx = R32(c.esp + 0x10u);  // 004D1D0A mov ecx, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 004D1D0E add esp, 0x04
    W32(c.fs_base, c.ecx);  // 004D1D11 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004D1D18 pop esi
    c.esp = c.esp + 0x14u;  // 004D1D19 add esp, 0x14
    return Ret(c);  // 004D1D1C ret
}

// BroLvl_tunisia_DeleteGarbage (004C2D40): the entities named "garbage" read (Scr_GetArgStrings) and each deleted (0x922540), then the array freed (the same code as BroLvl_oran_DeleteGarbage, 0x00472CA0, of ORAN)
void BroLvl_tunisia_DeleteGarbage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C2D40 push 0xFFFFFFFF
    Push(c, 0x34428Du);  // 004C2D42 push 0x34428D
    c.eax = R32(c.fs_base);  // 004C2D47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C2D4D push eax
    W32(c.fs_base, c.esp);  // 004C2D4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004C2D55 sub esp, 0x10
    Push(c, c.ebx);  // 004C2D58 push ebx
    c.ebx = 0u;  // 004C2D59 xor ebx, ebx
    Push(c, c.esi);  // 004C2D5B push esi
    W32(c.esp + 0xCu, c.ebx);  // 004C2D5C mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 004C2D60 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 004C2D64 mov [esp+0x14], ebx
    Push(c, 0x7FCF40u);  // 004C2D68 push 0x7FCF40
    c.ecx = c.esp + 0xCu;  // 004C2D6D lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 004C2D71 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x004C2D7A);  // 004C2D75 call 0x0011EB50
    Push(c, c.ebx);  // 004C2D7A push ebx
    c.ecx = c.esp + 0x10u;  // 004C2D7B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C2D7F push ecx
    c.eax = 0x2D36ED4Eu;  // 004C2D80 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004C2D85 push eax
    c.edx = c.esp + 0x14u;  // 004C2D86 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C2D8A push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 004C2D8B mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x004C2D95);  // 004C2D90 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C2D95 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C2D98 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C2D9C mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C2DA5);  // 004C2DA0 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C2DA5 mov ecx, [esp+0x14]
    c.eax = 0u;  // 004C2DA9 xor eax, eax
    c.esi = 0u;  // 004C2DAB xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C2DAF setnle al
    if (c.eax == c.ebx) goto loc_004C2DF7;  // 004C2DB4 jz 0x004C2DF7
loc_004C2DB6:
    if (c.esi < c.ecx) {  // 004C2DB8 jnb 0x004C2DC3
        c.eax = R32(c.esp + 0xCu);  // 004C2DBA mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2DBE lea eax, [eax+esi*4]
        goto loc_004C2DDB;  // 004C2DC1 jmp 0x004C2DDB
    }
    c.eax = c.esi + 0x1u;  // 004C2DC3 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2DC6 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2DC9 push ecx
    Push(c, c.eax);  // 004C2DCA push eax
    c.ecx = c.esp + 0x14u;  // 004C2DCB lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2DD4);  // 004C2DCF call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2DD4 mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2DD8 lea eax, [edx+esi*4]
loc_004C2DDB:
    c.eax = R32(c.eax);  // 004C2DDB mov eax, [eax]
    Push(c, c.eax);  // 004C2DDD push eax
    CallAt(c, R32(0x922540u), 0x004C2DE4);  // 004C2DDE call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2DE4 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2DE8 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2DEB inc esi
    c.eax = 0u;  // 004C2DEC xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2DF0 setl al
    if (c.eax != c.ebx) goto loc_004C2DB6;  // 004C2DF5 jnz 0x004C2DB6
loc_004C2DF7:
    c.eax = R32(c.esp + 0xCu);  // 004C2DF7 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 004C2DFB pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004C2DFE mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 004C2E06 pop ebx
    if (ua != ub) {  // 004C2E07 jz 0x004C2E12
        Push(c, c.eax);  // 004C2E09 push eax
        CallAt(c, 0x002F5E10, 0x004C2E0F);  // 004C2E0A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C2E0F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 004C2E12 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 004C2E16 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 004C2E1D add esp, 0x1C
    return Ret(c);  // 004C2E20 ret
}

// BroLvl_tunisia_KubelwagenDeath_Push (004C5AE0): a piece of BroLvl_tunisia_KubelwagenDeath (+0x2E0); the entity appended to the slot array 0xE104FD5C; calls ScrField_Slot_E104FD5C, DynArray_PushBack (the same code as BroLvl_tunisia_KubelwagenDeath_Push, 0x004BF180, of TUNISIA)
void BroLvl_tunisia_KubelwagenDeath_Push(X86Context& c) {
    c.eax = c.esp + 0x8u;  // 004C5AE0 lea eax, [esp+0x08]
    Push(c, c.eax);  // 004C5AE4 push eax
    Push(c, c.ecx);  // 004C5AE5 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 004C5AE6 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 004C5AEA mov eax, esp
    W32(c.eax, c.ecx);  // 004C5AEC mov [eax], ecx
    CallAt(c, 0x00146CE0, 0x004C5AF3);  // 004C5AEE call 0x00146CE0
    c.esp = c.esp + 0x4u;  // 004C5AF3 add esp, 0x04
    c.ecx = c.eax;  // 004C5AF6 mov ecx, eax
    CallAt(c, 0x00015B50, 0x004C5AFD);  // 004C5AF8 call 0x00015B50
    return Ret(c);  // 004C5AFD ret
}

// BroLvl_tunisia_TriggersOff (004C7260): each trigger of an array turned off (BroScr_TriggerOff); calls DynArray_Resize, BroScr_TriggerOff, Scr_Free; a loop; an SEH frame (the same code as BroLvl_tunisia_TriggersOff, 0x004C71A0, of TUNISIA)
void BroLvl_tunisia_TriggersOff(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004C7260 push 0xFFFFFFFF
    Push(c, 0x344767u);  // 004C7262 push 0x344767
    c.eax = R32(c.fs_base);  // 004C7267 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C726D push eax
    W32(c.fs_base, c.esp);  // 004C726E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004C7275 push ecx
    Push(c, c.ebx);  // 004C7276 push ebx
    Push(c, c.esi);  // 004C7277 push esi
    Push(c, c.edi);  // 004C7278 push edi
    c.eax = R32(c.esp + 0x24u);  // 004C7279 mov eax, [esp+0x24]
    ua = c.eax;
    W32(c.esp + 0x18u, 0x0u);  // 004C727F mov dword ptr [esp+0x18], 0x00
    if (ua == 0) {  // 004C7287 jnz 0x004C729C
        c.eax = R32(c.esp + 0x20u);  // 004C7289 mov eax, [esp+0x20]
        ua = c.eax;
        W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004C728F mov dword ptr [esp+0x18], 0xFFFFFFFF
        if (ua == 0) goto loc_004C7303;  // 004C7297 jz 0x004C7303
        Push(c, c.eax);  // 004C7299 push eax
        goto loc_004C72FB;  // 004C729A jmp 0x004C72FB
    }
    c.edi = R32(c.esp + 0x28u);  // 004C729C mov edi, [esp+0x28]
    c.ebx = R32(c.esp + 0x20u);  // 004C72A0 mov ebx, [esp+0x20]
    c.eax = 0u;  // 004C72A4 xor eax, eax
    c.esi = 0u;  // 004C72A6 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 004C72AA setnle al
    if (c.eax == 0) goto loc_004C72EE;  // 004C72AF jz 0x004C72EE
loc_004C72B1:
    if (c.esi >= c.edi) {  // 004C72B3 jb 0x004C72CE
        c.eax = c.esi + 0x1u;  // 004C72B5 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 004C72B8 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 004C72BB push ecx
        Push(c, c.eax);  // 004C72BC push eax
        c.ecx = c.esp + 0x28u;  // 004C72BD lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x004C72C6);  // 004C72C1 call 0x00015A90
        c.ebx = R32(c.esp + 0x20u);  // 004C72C6 mov ebx, [esp+0x20]
        c.edi = R32(c.esp + 0x28u);  // 004C72CA mov edi, [esp+0x28]
    }
    c.edx = R32(c.ebx + c.esi * 4);  // 004C72CE mov edx, [ebx+esi*4]
    Push(c, c.ecx);  // 004C72D1 push ecx
    c.eax = c.esp;  // 004C72D2 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004C72D4 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 004C72D8 mov [eax], edx
    CallAt(c, 0x0019B940, 0x004C72DF);  // 004C72DA call 0x0019B940
    c.esp = c.esp + 0x4u;  // 004C72DF add esp, 0x04
    c.esi = c.esi + 1u;  // 004C72E2 inc esi
    c.eax = 0u;  // 004C72E3 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 004C72E7 setl al
    if (c.eax != 0) goto loc_004C72B1;  // 004C72EC jnz 0x004C72B1
loc_004C72EE:
    ua = c.ebx;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004C72F0 mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua == 0) goto loc_004C7303;  // 004C72F8 jz 0x004C7303
    Push(c, c.ebx);  // 004C72FA push ebx
loc_004C72FB:
    CallAt(c, 0x002F5E10, 0x004C7300);  // 004C72FB call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 004C7300 add esp, 0x04
loc_004C7303:
    c.ecx = R32(c.esp + 0x10u);  // 004C7303 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 004C7307 pop edi
    c.esi = Pop(c);  // 004C7308 pop esi
    W32(c.fs_base, c.ecx);  // 004C7309 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C7310 pop ebx
    c.esp = c.esp + 0x10u;  // 004C7311 add esp, 0x10
    return Ret(c);  // 004C7314 ret
}

// BroLvl_tunisia_Event2NoBacktrackOff (004C7420): the event2_nobacktrack triggers read and turned off (FUN_004c71a0); the texts event2_nobacktrack; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, PtrVector_Assign_PROLOGUE_45C270, FUN_004c71a0, Scr_Free; an SEH frame (the same code as BroLvl_tunisia_Event2NoBacktrackOff, 0x004C7360, of TUNISIA)
void BroLvl_tunisia_Event2NoBacktrackOff(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C7420 push 0xFFFFFFFF
    Push(c, 0x34479Bu);  // 004C7422 push 0x34479B
    c.eax = R32(c.fs_base);  // 004C7427 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C742D push eax
    W32(c.fs_base, c.esp);  // 004C742E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004C7435 sub esp, 0x14
    Push(c, c.ebx);  // 004C7438 push ebx
    c.ebx = 0u;  // 004C7439 xor ebx, ebx
    W32(c.esp + 0xCu, c.ebx);  // 004C743B mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 004C743F mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 004C7443 mov [esp+0x14], ebx
    Push(c, 0x7FE780u);  // 004C7447 push 0x7FE780
    c.ecx = c.esp + 0x8u;  // 004C744C lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.ebx);  // 004C7450 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x004C7459);  // 004C7454 call 0x0011EB50
    Push(c, c.ebx);  // 004C7459 push ebx
    c.ecx = c.esp + 0x10u;  // 004C745A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C745E push ecx
    c.eax = 0xD786B4Cu;  // 004C745F mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C7464 push eax
    c.edx = c.esp + 0x10u;  // 004C7465 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004C7469 push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 004C746A mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x004C7474);  // 004C746F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C7474 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004C7477 lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C747B mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C7484);  // 004C747F call 0x0011D640
    if (R32(c.esp + 0x10u) != c.ebx) {  // 004C7488 jz 0x004C74AD
        c.esp = c.esp - 0xCu;  // 004C748A sub esp, 0x0C
        c.ecx = c.esp;  // 004C748D mov ecx, esp
        c.eax = c.esp + 0x18u;  // 004C748F lea eax, [esp+0x18]
        W32(c.esp + 0x14u, c.esp);  // 004C7493 mov [esp+0x14], esp
        Push(c, c.eax);  // 004C7497 push eax
        W32(c.ecx, c.ebx);  // 004C7498 mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebx);  // 004C749A mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.ebx);  // 004C749D mov [ecx+0x08], ebx
        CallAt(c, 0x0045C270, 0x004C74A5);  // 004C74A0 call 0x0045C270
        CallAt(c, 0x004C7260, 0x004C74AA);  // 004C74A5 call 0x004C7260
        c.esp = c.esp + 0xCu;  // 004C74AA add esp, 0x0C
    }
    c.eax = R32(c.esp + 0xCu);  // 004C74AD mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004C74B3 mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != ub) {  // 004C74BB jz 0x004C74C6
        Push(c, c.eax);  // 004C74BD push eax
        CallAt(c, 0x002F5E10, 0x004C74C3);  // 004C74BE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C74C3 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 004C74C6 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 004C74CA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C74D1 pop ebx
    c.esp = c.esp + 0x20u;  // 004C74D2 add esp, 0x20
    return Ret(c);  // 004C74D5 ret
}

// BroLvl_tunisia_Event2NoBacktrackOff_4C89C0 (004C89C0): the event2_nobacktrack triggers read and turned off (FUN_004c71a0); the texts event2_nobacktrack; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, PtrVector_Assign_PROLOGUE_45C270, FUN_004c71a0, Scr_Free; an SEH frame (the same code as BroLvl_tunisia_Event2NoBacktrackOff, 0x004C7360, of TUNISIA)
void BroLvl_tunisia_Event2NoBacktrackOff_4C89C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C89C0 push 0xFFFFFFFF
    Push(c, 0x3448DDu);  // 004C89C2 push 0x3448DD
    c.eax = R32(c.fs_base);  // 004C89C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C89CD push eax
    W32(c.fs_base, c.esp);  // 004C89CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004C89D5 sub esp, 0x14
    Push(c, c.ebx);  // 004C89D8 push ebx
    c.ebx = 0u;  // 004C89D9 xor ebx, ebx
    W32(c.esp + 0xCu, c.ebx);  // 004C89DB mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 004C89DF mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 004C89E3 mov [esp+0x14], ebx
    Push(c, 0x7FE908u);  // 004C89E7 push 0x7FE908
    c.ecx = c.esp + 0x8u;  // 004C89EC lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.ebx);  // 004C89F0 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x004C89F9);  // 004C89F4 call 0x0011EB50
    Push(c, c.ebx);  // 004C89F9 push ebx
    c.ecx = c.esp + 0x10u;  // 004C89FA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C89FE push ecx
    c.eax = 0xD786B4Cu;  // 004C89FF mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C8A04 push eax
    c.edx = c.esp + 0x10u;  // 004C8A05 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004C8A09 push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 004C8A0A mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x004C8A14);  // 004C8A0F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C8A14 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004C8A17 lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C8A1B mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C8A24);  // 004C8A1F call 0x0011D640
    if (R32(c.esp + 0x10u) != c.ebx) {  // 004C8A28 jz 0x004C8A4D
        c.esp = c.esp - 0xCu;  // 004C8A2A sub esp, 0x0C
        c.ecx = c.esp;  // 004C8A2D mov ecx, esp
        c.eax = c.esp + 0x18u;  // 004C8A2F lea eax, [esp+0x18]
        W32(c.esp + 0x14u, c.esp);  // 004C8A33 mov [esp+0x14], esp
        Push(c, c.eax);  // 004C8A37 push eax
        W32(c.ecx, c.ebx);  // 004C8A38 mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebx);  // 004C8A3A mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.ebx);  // 004C8A3D mov [ecx+0x08], ebx
        CallAt(c, 0x0045C270, 0x004C8A45);  // 004C8A40 call 0x0045C270
        CallAt(c, 0x004C71A0, 0x004C8A4A);  // 004C8A45 call 0x004C71A0
        c.esp = c.esp + 0xCu;  // 004C8A4A add esp, 0x0C
    }
    c.eax = R32(c.esp + 0xCu);  // 004C8A4D mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004C8A53 mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != ub) {  // 004C8A5B jz 0x004C8A66
        Push(c, c.eax);  // 004C8A5D push eax
        CallAt(c, 0x002F5E10, 0x004C8A63);  // 004C8A5E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C8A63 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 004C8A66 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 004C8A6A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C8A71 pop ebx
    c.esp = c.esp + 0x20u;  // 004C8A72 add esp, 0x20
    return Ret(c);  // 004C8A75 ret
}

// BroLvl_tunisia_Event2NoBacktrackOff_4C8A80 (004C8A80): the event2_nobacktrack triggers read and turned off (FUN_004c71a0); the texts event2_nobacktrack; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, PtrVector_Assign_PROLOGUE_45C270, FUN_004c71a0, Scr_Free; an SEH frame (the same code as BroLvl_tunisia_Event2NoBacktrackOff, 0x004C7360, of TUNISIA)
void BroLvl_tunisia_Event2NoBacktrackOff_4C8A80(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C8A80 push 0xFFFFFFFF
    Push(c, 0x3448F7u);  // 004C8A82 push 0x3448F7
    c.eax = R32(c.fs_base);  // 004C8A87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C8A8D push eax
    W32(c.fs_base, c.esp);  // 004C8A8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004C8A95 sub esp, 0x14
    Push(c, c.ebx);  // 004C8A98 push ebx
    c.ebx = 0u;  // 004C8A99 xor ebx, ebx
    W32(c.esp + 0xCu, c.ebx);  // 004C8A9B mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 004C8A9F mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 004C8AA3 mov [esp+0x14], ebx
    Push(c, 0x7FE908u);  // 004C8AA7 push 0x7FE908
    c.ecx = c.esp + 0x8u;  // 004C8AAC lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.ebx);  // 004C8AB0 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x004C8AB9);  // 004C8AB4 call 0x0011EB50
    Push(c, c.ebx);  // 004C8AB9 push ebx
    c.ecx = c.esp + 0x10u;  // 004C8ABA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C8ABE push ecx
    c.eax = 0xD786B4Cu;  // 004C8ABF mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C8AC4 push eax
    c.edx = c.esp + 0x10u;  // 004C8AC5 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004C8AC9 push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 004C8ACA mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x004C8AD4);  // 004C8ACF call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C8AD4 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004C8AD7 lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C8ADB mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C8AE4);  // 004C8ADF call 0x0011D640
    if (R32(c.esp + 0x10u) != c.ebx) {  // 004C8AE8 jz 0x004C8B0D
        c.esp = c.esp - 0xCu;  // 004C8AEA sub esp, 0x0C
        c.ecx = c.esp;  // 004C8AED mov ecx, esp
        c.eax = c.esp + 0x18u;  // 004C8AEF lea eax, [esp+0x18]
        W32(c.esp + 0x14u, c.esp);  // 004C8AF3 mov [esp+0x14], esp
        Push(c, c.eax);  // 004C8AF7 push eax
        W32(c.ecx, c.ebx);  // 004C8AF8 mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebx);  // 004C8AFA mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.ebx);  // 004C8AFD mov [ecx+0x08], ebx
        CallAt(c, 0x0045C270, 0x004C8B05);  // 004C8B00 call 0x0045C270
        CallAt(c, 0x004C7260, 0x004C8B0A);  // 004C8B05 call 0x004C7260
        c.esp = c.esp + 0xCu;  // 004C8B0A add esp, 0x0C
    }
    c.eax = R32(c.esp + 0xCu);  // 004C8B0D mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004C8B13 mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != ub) {  // 004C8B1B jz 0x004C8B26
        Push(c, c.eax);  // 004C8B1D push eax
        CallAt(c, 0x002F5E10, 0x004C8B23);  // 004C8B1E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C8B23 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 004C8B26 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 004C8B2A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C8B31 pop ebx
    c.esp = c.esp + 0x20u;  // 004C8B32 add esp, 0x20
    return Ret(c);  // 004C8B35 ret
}

// BroLvl_tunisia_Event2NoBacktrackOff_4C8C30 (004C8C30): the event2_nobacktrack triggers read and turned off (FUN_004c71a0); the texts event2_nobacktrack; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, PtrVector_Assign_PROLOGUE_45C270, FUN_004c71a0, Scr_Free; an SEH frame (the same code as BroLvl_tunisia_Event2NoBacktrackOff, 0x004C7360, of TUNISIA)
void BroLvl_tunisia_Event2NoBacktrackOff_4C8C30(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C8C30 push 0xFFFFFFFF
    Push(c, 0x34492Bu);  // 004C8C32 push 0x34492B
    c.eax = R32(c.fs_base);  // 004C8C37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C8C3D push eax
    W32(c.fs_base, c.esp);  // 004C8C3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004C8C45 sub esp, 0x14
    Push(c, c.ebx);  // 004C8C48 push ebx
    c.ebx = 0u;  // 004C8C49 xor ebx, ebx
    W32(c.esp + 0xCu, c.ebx);  // 004C8C4B mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 004C8C4F mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 004C8C53 mov [esp+0x14], ebx
    Push(c, 0x7FE91Cu);  // 004C8C57 push 0x7FE91C
    c.ecx = c.esp + 0x8u;  // 004C8C5C lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.ebx);  // 004C8C60 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x004C8C69);  // 004C8C64 call 0x0011EB50
    Push(c, c.ebx);  // 004C8C69 push ebx
    c.ecx = c.esp + 0x10u;  // 004C8C6A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C8C6E push ecx
    c.eax = 0xD786B4Cu;  // 004C8C6F mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C8C74 push eax
    c.edx = c.esp + 0x10u;  // 004C8C75 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004C8C79 push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 004C8C7A mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x004C8C84);  // 004C8C7F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C8C84 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004C8C87 lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C8C8B mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C8C94);  // 004C8C8F call 0x0011D640
    if (R32(c.esp + 0x10u) != c.ebx) {  // 004C8C98 jz 0x004C8CBD
        c.esp = c.esp - 0xCu;  // 004C8C9A sub esp, 0x0C
        c.ecx = c.esp;  // 004C8C9D mov ecx, esp
        c.eax = c.esp + 0x18u;  // 004C8C9F lea eax, [esp+0x18]
        W32(c.esp + 0x14u, c.esp);  // 004C8CA3 mov [esp+0x14], esp
        Push(c, c.eax);  // 004C8CA7 push eax
        W32(c.ecx, c.ebx);  // 004C8CA8 mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebx);  // 004C8CAA mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.ebx);  // 004C8CAD mov [ecx+0x08], ebx
        CallAt(c, 0x0045C270, 0x004C8CB5);  // 004C8CB0 call 0x0045C270
        CallAt(c, 0x004C7260, 0x004C8CBA);  // 004C8CB5 call 0x004C7260
        c.esp = c.esp + 0xCu;  // 004C8CBA add esp, 0x0C
    }
    c.eax = R32(c.esp + 0xCu);  // 004C8CBD mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004C8CC3 mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != ub) {  // 004C8CCB jz 0x004C8CD6
        Push(c, c.eax);  // 004C8CCD push eax
        CallAt(c, 0x002F5E10, 0x004C8CD3);  // 004C8CCE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C8CD3 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 004C8CD6 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 004C8CDA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C8CE1 pop ebx
    c.esp = c.esp + 0x20u;  // 004C8CE2 add esp, 0x20
    return Ret(c);  // 004C8CE5 ret
}

// BroLvl_tunisia_Event2NoBacktrackOff_4C8CF0 (004C8CF0): the event2_nobacktrack triggers read and turned off (FUN_004c71a0); the texts event2_nobacktrack; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, PtrVector_Assign_PROLOGUE_45C270, FUN_004c71a0, Scr_Free; an SEH frame (the same code as BroLvl_tunisia_Event2NoBacktrackOff, 0x004C7360, of TUNISIA)
void BroLvl_tunisia_Event2NoBacktrackOff_4C8CF0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C8CF0 push 0xFFFFFFFF
    Push(c, 0x344945u);  // 004C8CF2 push 0x344945
    c.eax = R32(c.fs_base);  // 004C8CF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C8CFD push eax
    W32(c.fs_base, c.esp);  // 004C8CFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004C8D05 sub esp, 0x14
    Push(c, c.ebx);  // 004C8D08 push ebx
    c.ebx = 0u;  // 004C8D09 xor ebx, ebx
    W32(c.esp + 0xCu, c.ebx);  // 004C8D0B mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 004C8D0F mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 004C8D13 mov [esp+0x14], ebx
    Push(c, 0x7FE930u);  // 004C8D17 push 0x7FE930
    c.ecx = c.esp + 0x8u;  // 004C8D1C lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.ebx);  // 004C8D20 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x004C8D29);  // 004C8D24 call 0x0011EB50
    Push(c, c.ebx);  // 004C8D29 push ebx
    c.ecx = c.esp + 0x10u;  // 004C8D2A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C8D2E push ecx
    c.eax = 0xD786B4Cu;  // 004C8D2F mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C8D34 push eax
    c.edx = c.esp + 0x10u;  // 004C8D35 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004C8D39 push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 004C8D3A mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x004C8D44);  // 004C8D3F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C8D44 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004C8D47 lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C8D4B mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C8D54);  // 004C8D4F call 0x0011D640
    if (R32(c.esp + 0x10u) != c.ebx) {  // 004C8D58 jz 0x004C8D7D
        c.esp = c.esp - 0xCu;  // 004C8D5A sub esp, 0x0C
        c.ecx = c.esp;  // 004C8D5D mov ecx, esp
        c.eax = c.esp + 0x18u;  // 004C8D5F lea eax, [esp+0x18]
        W32(c.esp + 0x14u, c.esp);  // 004C8D63 mov [esp+0x14], esp
        Push(c, c.eax);  // 004C8D67 push eax
        W32(c.ecx, c.ebx);  // 004C8D68 mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebx);  // 004C8D6A mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.ebx);  // 004C8D6D mov [ecx+0x08], ebx
        CallAt(c, 0x0045C270, 0x004C8D75);  // 004C8D70 call 0x0045C270
        CallAt(c, 0x004C71A0, 0x004C8D7A);  // 004C8D75 call 0x004C71A0
        c.esp = c.esp + 0xCu;  // 004C8D7A add esp, 0x0C
    }
    c.eax = R32(c.esp + 0xCu);  // 004C8D7D mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004C8D83 mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != ub) {  // 004C8D8B jz 0x004C8D96
        Push(c, c.eax);  // 004C8D8D push eax
        CallAt(c, 0x002F5E10, 0x004C8D93);  // 004C8D8E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C8D93 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 004C8D96 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 004C8D9A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C8DA1 pop ebx
    c.esp = c.esp + 0x20u;  // 004C8DA2 add esp, 0x20
    return Ret(c);  // 004C8DA5 ret
}

// BroLvl_tunisia_Event2NoBacktrackOff_4C8DB0 (004C8DB0): the event2_nobacktrack triggers read and turned off (FUN_004c71a0); the texts event2_nobacktrack; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, PtrVector_Assign_PROLOGUE_45C270, FUN_004c71a0, Scr_Free; an SEH frame (the same code as BroLvl_tunisia_Event2NoBacktrackOff, 0x004C7360, of TUNISIA)
void BroLvl_tunisia_Event2NoBacktrackOff_4C8DB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C8DB0 push 0xFFFFFFFF
    Push(c, 0x34495Fu);  // 004C8DB2 push 0x34495F
    c.eax = R32(c.fs_base);  // 004C8DB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C8DBD push eax
    W32(c.fs_base, c.esp);  // 004C8DBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 004C8DC5 sub esp, 0x14
    Push(c, c.ebx);  // 004C8DC8 push ebx
    c.ebx = 0u;  // 004C8DC9 xor ebx, ebx
    W32(c.esp + 0xCu, c.ebx);  // 004C8DCB mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 004C8DCF mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 004C8DD3 mov [esp+0x14], ebx
    Push(c, 0x7FE930u);  // 004C8DD7 push 0x7FE930
    c.ecx = c.esp + 0x8u;  // 004C8DDC lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.ebx);  // 004C8DE0 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x004C8DE9);  // 004C8DE4 call 0x0011EB50
    Push(c, c.ebx);  // 004C8DE9 push ebx
    c.ecx = c.esp + 0x10u;  // 004C8DEA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C8DEE push ecx
    c.eax = 0xD786B4Cu;  // 004C8DEF mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C8DF4 push eax
    c.edx = c.esp + 0x10u;  // 004C8DF5 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004C8DF9 push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 004C8DFA mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x004C8E04);  // 004C8DFF call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C8E04 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 004C8E07 lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C8E0B mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C8E14);  // 004C8E0F call 0x0011D640
    if (R32(c.esp + 0x10u) != c.ebx) {  // 004C8E18 jz 0x004C8E3D
        c.esp = c.esp - 0xCu;  // 004C8E1A sub esp, 0x0C
        c.ecx = c.esp;  // 004C8E1D mov ecx, esp
        c.eax = c.esp + 0x18u;  // 004C8E1F lea eax, [esp+0x18]
        W32(c.esp + 0x14u, c.esp);  // 004C8E23 mov [esp+0x14], esp
        Push(c, c.eax);  // 004C8E27 push eax
        W32(c.ecx, c.ebx);  // 004C8E28 mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebx);  // 004C8E2A mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.ebx);  // 004C8E2D mov [ecx+0x08], ebx
        CallAt(c, 0x0045C270, 0x004C8E35);  // 004C8E30 call 0x0045C270
        CallAt(c, 0x004C7260, 0x004C8E3A);  // 004C8E35 call 0x004C7260
        c.esp = c.esp + 0xCu;  // 004C8E3A add esp, 0x0C
    }
    c.eax = R32(c.esp + 0xCu);  // 004C8E3D mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004C8E43 mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != ub) {  // 004C8E4B jz 0x004C8E56
        Push(c, c.eax);  // 004C8E4D push eax
        CallAt(c, 0x002F5E10, 0x004C8E53);  // 004C8E4E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C8E53 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 004C8E56 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 004C8E5A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C8E61 pop ebx
    c.esp = c.esp + 0x20u;  // 004C8E62 add esp, 0x20
    return Ret(c);  // 004C8E65 ret
}

// BroLvl_tunisia_AttachDroneDriver (004E71C0): the texts driver, script_model, drone_driver, tag_driver; calls ScriptString_FromRep, ScriptString_Equals, ScrObj_GetString_B18, ScriptString_Release, ScriptString_FromText, ScriptString_Copy, ScrHandle_GetString2C40, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, ScrField_Slot_55576ED6, ScriptString_Assign, ScrField_Slot_D91E5C5B, ScriptString_SetText, ScrField_Slot_E2A39A33, DynArray_PushBack, ScrField_Slot_E104FD5C, Scr_StartThread_ent_ent_str_PROLOGUE; the script interface's 0x922C44, 0x9225F0, 0x9224F4; an SEH frame (the same code as BroLvl_tunisia_AttachDroneDriver, 0x004E6170, of TUNISIA)
void BroLvl_tunisia_AttachDroneDriver(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 004E71C0 push 0xFFFFFFFF
    Push(c, 0x345B60u);  // 004E71C2 push 0x345B60
    c.eax = R32(c.fs_base);  // 004E71C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004E71CD push eax
    W32(c.fs_base, c.esp);  // 004E71CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 004E71D5 sub esp, 0x1C
    Push(c, c.ebx);  // 004E71D8 push ebx
    Push(c, c.esi);  // 004E71D9 push esi
    Push(c, c.edi);  // 004E71DA push edi
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 004E71DB movss xmm1, dword ptr [esp+0x44]
    LoadSS(c, 0, R32(0x922EB8u));  // 004E71E1 movss xmm0, dword ptr [0x00922EB8]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.xmm[1] = X86Xmm{};  // 004E71EC xorps xmm1, xmm1
    SetHigh8(c.eax, LahfOf(fa, fb));  // 004E71EF lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x30u, 0x0u);  // 004E71F3 mov dword ptr [esp+0x30], 0x00
    if (EvenParity(ua & ub)) goto loc_004E7245;  // 004E71FB jp 0x004E7245
    LoadSS(c, 2, R32(c.esp + 0x48u));  // 004E71FD movss xmm2, dword ptr [esp+0x48]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 004E7206 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E7245;  // 004E720A jp 0x004E7245
    LoadSS(c, 2, R32(c.esp + 0x4Cu));  // 004E720C movss xmm2, dword ptr [esp+0x4C]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 004E7215 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E7245;  // 004E7219 jp 0x004E7245
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 004E721B movss [esp+0x1C], xmm1
    c.eax = R32(c.esp + 0x1Cu);  // 004E7221 mov eax, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 004E7225 movss [esp+0x20], xmm1
    c.ecx = R32(c.esp + 0x20u);  // 004E722B mov ecx, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 004E722F movss [esp+0x24], xmm1
    c.edx = R32(c.esp + 0x24u);  // 004E7235 mov edx, [esp+0x24]
    W32(c.esp + 0x44u, c.eax);  // 004E7239 mov [esp+0x44], eax
    W32(c.esp + 0x48u, c.ecx);  // 004E723D mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 004E7241 mov [esp+0x4C], edx
loc_004E7245:
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 004E7245 movss xmm2, dword ptr [esp+0x50]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 004E724E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E729C;  // 004E7252 jp 0x004E729C
    LoadSS(c, 2, R32(c.esp + 0x54u));  // 004E7254 movss xmm2, dword ptr [esp+0x54]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 004E725D lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E729C;  // 004E7261 jp 0x004E729C
    LoadSS(c, 2, R32(c.esp + 0x58u));  // 004E7263 movss xmm2, dword ptr [esp+0x58]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 004E726C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004E729C;  // 004E7270 jp 0x004E729C
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 004E7272 movss [esp+0x1C], xmm1
    c.eax = R32(c.esp + 0x1Cu);  // 004E7278 mov eax, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 004E727C movss [esp+0x20], xmm1
    c.ecx = R32(c.esp + 0x20u);  // 004E7282 mov ecx, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 004E7286 movss [esp+0x24], xmm1
    c.edx = R32(c.esp + 0x24u);  // 004E728C mov edx, [esp+0x24]
    W32(c.esp + 0x50u, c.eax);  // 004E7290 mov [esp+0x50], eax
    W32(c.esp + 0x54u, c.ecx);  // 004E7294 mov [esp+0x54], ecx
    W32(c.esp + 0x58u, c.edx);  // 004E7298 mov [esp+0x58], edx
loc_004E729C:
    Push(c, 0x0u);  // 004E729C push 0x00
    c.ecx = c.esp + 0x14u;  // 004E729E lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x004E72A7);  // 004E72A2 call 0x0011D5D0
    c.eax = c.esp + 0x40u;  // 004E72A7 lea eax, [esp+0x40]
    Push(c, 0x7FC068u);  // 004E72AB push 0x7FC068
    SetLow8(c.ebx, 0x1u);  // 004E72B0 mov bl, 0x01
    Push(c, c.eax);  // 004E72B2 push eax
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 004E72B3 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D7C0, 0x004E72BC);  // 004E72B7 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004E72BC add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004E74E0;  // 004E72C1 jz 0x004E74E0
    c.ecx = c.esp + 0x14u;  // 004E72C7 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004E72CB push ecx
    c.ecx = c.esp + 0x40u;  // 004E72CC lea ecx, [esp+0x40]
    CallAt(c, 0x00119D00, 0x004E72D5);  // 004E72D0 call 0x00119D00
    Push(c, 0x83AB98u);  // 004E72D5 push 0x83AB98
    Push(c, c.eax);  // 004E72DA push eax
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 004E72DB mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D7C0, 0x004E72E5);  // 004E72E0 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004E72E5 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004E72E8 lea ecx, [esp+0x14]
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 004E72EC mov byte ptr [esp+0x0F], al
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 004E72F0 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x004E72F9);  // 004E72F4 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 004E72F9 mov al, byte ptr [esp+0x0F]
    if ((c.eax & 0xFF) != 0) {  // 004E72FF jz 0x004E7380
        Push(c, 0x7FC058u);  // 004E7301 push 0x7FC058
        c.ecx = c.esp + 0x18u;  // 004E7306 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x004E730F);  // 004E730A call 0x0011EB50
        Push(c, c.ecx);  // 004E730F push ecx
        c.edx = c.esp + 0x18u;  // 004E7310 lea edx, [esp+0x18]
        c.ecx = c.esp;  // 004E7314 mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 004E7316 mov [esp+0x1C], esp
        Push(c, c.edx);  // 004E731A push edx
        W8(c.esp + 0x38u, uint8_t(0x3u));  // 004E731B mov byte ptr [esp+0x38], 0x03
        CallAt(c, 0x0011D5E0, 0x004E7325);  // 004E7320 call 0x0011D5E0
        c.esi = R32(c.esp + 0x40u);  // 004E7325 mov esi, [esp+0x40]
        Push(c, c.esi);  // 004E7329 push esi
        CallAt(c, R32(0x922C44u), 0x004E7330);  // 004E732A call [0x00922C44]
        c.esp = c.esp + 0x8u;  // 004E7330 add esp, 0x08
        c.ecx = c.esp + 0x14u;  // 004E7333 lea ecx, [esp+0x14]
        W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 004E7337 mov byte ptr [esp+0x30], bl
        CallAt(c, 0x0011D640, 0x004E7340);  // 004E733B call 0x0011D640
        c.eax = c.esp + 0x14u;  // 004E7340 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004E7344 push eax
        c.ecx = c.esp + 0x40u;  // 004E7345 lea ecx, [esp+0x40]
        CallAt(c, 0x0011A170, 0x004E734E);  // 004E7349 call 0x0011A170
        Push(c, c.eax);  // 004E734E push eax
        c.ecx = c.esp + 0x1Cu;  // 004E734F lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004E7353 push ecx
        W8(c.esp + 0x38u, uint8_t(0x4u));  // 004E7354 mov byte ptr [esp+0x38], 0x04
        CallAt(c, 0x0011D8B0, 0x004E735E);  // 004E7359 call 0x0011D8B0
        c.ecx = R32(0x921D6Cu);  // 004E735E mov ecx, [0x00921D6C]
        c.esp = c.esp + 0x8u;  // 004E7364 add esp, 0x08
        Push(c, c.eax);  // 004E7367 push eax
        c.ecx = c.ecx + 0x238u;  // 004E7368 add ecx, 0x238
        CallAt(c, 0x00461120, 0x004E7373);  // 004E736E call 0x00461120
        Push(c, c.eax);  // 004E7373 push eax
        Push(c, c.esi);  // 004E7374 push esi
        CallAt(c, R32(0x9225F0u), 0x004E737B);  // 004E7375 call [0x009225F0]
        goto loc_004E7423;  // 004E737B jmp 0x004E7423
    }
    c.edx = R32(0x921D6Cu);  // 004E7380 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x7F8u);  // 004E7386 mov eax, [edx+0x7F8]
    c.esi = R32(c.esp + 0x3Cu);  // 004E738C mov esi, [esp+0x3C]
    if (c.esi == c.eax) goto loc_004E7433;  // 004E7392 jz 0x004E7433
    c.eax = c.esp + 0x14u;  // 004E7398 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004E739C push eax
    c.ecx = c.esp + 0x40u;  // 004E739D lea ecx, [esp+0x40]
    CallAt(c, 0x0011A170, 0x004E73A6);  // 004E73A1 call 0x0011A170
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x14u;  // 004E73A9 lea ecx, [esp+0x14]
    W8(c.esp + 0xFu, uint8_t((ua != ub) ? 1u : 0u));  // 004E73AD setnz byte ptr [esp+0x0F]
    CallAt(c, 0x0011D640, 0x004E73B7);  // 004E73B2 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 004E73B7 mov al, byte ptr [esp+0x0F]
    if ((c.eax & 0xFF) != 0) {  // 004E73BD jz 0x004E73F8
        c.ecx = c.esp + 0x14u;  // 004E73BF lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004E73C3 push ecx
        c.ecx = c.esp + 0x40u;  // 004E73C4 lea ecx, [esp+0x40]
        CallAt(c, 0x0011A170, 0x004E73CD);  // 004E73C8 call 0x0011A170
        Push(c, c.eax);  // 004E73CD push eax
        Push(c, c.ecx);  // 004E73CE push ecx
        c.eax = c.esp;  // 004E73CF mov eax, esp
        W8(c.esp + 0x38u, uint8_t(0x5u));  // 004E73D1 mov byte ptr [esp+0x38], 0x05
        W32(c.esp + 0x20u, c.esp);  // 004E73D6 mov [esp+0x20], esp
        W32(c.eax, c.esi);  // 004E73DA mov [eax], esi
        CallAt(c, 0x00129610, 0x004E73E1);  // 004E73DC call 0x00129610
        c.esp = c.esp + 0x4u;  // 004E73E1 add esp, 0x04
        c.ecx = c.eax;  // 004E73E4 mov ecx, eax
        CallAt(c, 0x0011D600, 0x004E73EB);  // 004E73E6 call 0x0011D600
        c.ecx = c.esp + 0x14u;  // 004E73EB lea ecx, [esp+0x14]
        W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 004E73EF mov byte ptr [esp+0x30], bl
        CallAt(c, 0x0011D640, 0x004E73F8);  // 004E73F3 call 0x0011D640
    }
    Push(c, 0x7FC068u);  // 004E73F8 push 0x7FC068
    c.ecx = c.esp + 0x18u;  // 004E73FD lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004E7406);  // 004E7401 call 0x0011EB50
    Push(c, c.ecx);  // 004E7406 push ecx
    c.edx = c.esp + 0x18u;  // 004E7407 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 004E740B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004E740D mov [esp+0x1C], esp
    Push(c, c.edx);  // 004E7411 push edx
    W8(c.esp + 0x38u, uint8_t(0x6u));  // 004E7412 mov byte ptr [esp+0x38], 0x06
    CallAt(c, 0x0011D5E0, 0x004E741C);  // 004E7417 call 0x0011D5E0
    Push(c, c.esi);  // 004E741C push esi
    CallAt(c, R32(0x922C44u), 0x004E7423);  // 004E741D call [0x00922C44]
loc_004E7423:
    c.ecx = c.esp + 0x1Cu;  // 004E7423 lea ecx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 004E7427 add esp, 0x08
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 004E742A mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x004E7433);  // 004E742E call 0x0011D640
loc_004E7433:
    Push(c, 0x7F5C28u);  // 004E7433 push 0x7F5C28
    Push(c, c.ecx);  // 004E7438 push ecx
    c.eax = c.esp;  // 004E7439 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004E743B mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004E743F mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x004E7446);  // 004E7441 call 0x0012CBB0
    c.esp = c.esp + 0x4u;  // 004E7446 add esp, 0x04
    c.ecx = c.eax;  // 004E7449 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004E7450);  // 004E744B call 0x0011DD20
    Push(c, 0x7F5C28u);  // 004E7450 push 0x7F5C28
    c.ecx = c.esp + 0x14u;  // 004E7455 lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x004E745E);  // 004E7459 call 0x0011DD20
    c.edi = R32(c.esp + 0x38u);  // 004E745E mov edi, [esp+0x38]
    c.eax = c.esp + 0x3Cu;  // 004E7462 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 004E7466 push eax
    Push(c, c.ecx);  // 004E7467 push ecx
    c.eax = c.esp;  // 004E7468 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004E746A mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 004E746E mov [eax], edi
    CallAt(c, 0x00146C40, 0x004E7475);  // 004E7470 call 0x00146C40
    c.esp = c.esp + 0x4u;  // 004E7475 add esp, 0x04
    c.ecx = c.eax;  // 004E7478 mov ecx, eax
    CallAt(c, 0x00015B50, 0x004E747F);  // 004E747A call 0x00015B50
    Push(c, 0x0u);  // 004E747F push 0x00
    c.ecx = c.esp + 0x54u;  // 004E7481 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 004E7485 push ecx
    c.edx = c.esp + 0x4Cu;  // 004E7486 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 004E748A push edx
    c.eax = c.esp + 0x1Cu;  // 004E748B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004E748F push eax
    Push(c, c.edi);  // 004E7490 push edi
    Push(c, c.esi);  // 004E7491 push esi
    CallAt(c, R32(0x9224F4u), 0x004E7498);  // 004E7492 call [0x009224F4]
    c.ecx = c.esp + 0x2Cu;  // 004E7498 lea ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 004E749C add esp, 0x18
    Push(c, c.ecx);  // 004E749F push ecx
    Push(c, c.ecx);  // 004E74A0 push ecx
    c.eax = c.esp;  // 004E74A1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esi);  // 004E74A3 mov [esp+0x1C], esi
    W32(c.eax, c.edi);  // 004E74A7 mov [eax], edi
    CallAt(c, 0x00146CE0, 0x004E74AE);  // 004E74A9 call 0x00146CE0
    c.esp = c.esp + 0x4u;  // 004E74AE add esp, 0x04
    c.ecx = c.eax;  // 004E74B1 mov ecx, eax
    CallAt(c, 0x00015B50, 0x004E74B8);  // 004E74B3 call 0x00015B50
    c.edx = c.esp + 0x10u;  // 004E74B8 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004E74BC push edx
    c.eax = c.esp + 0x40u;  // 004E74BD lea eax, [esp+0x40]
    Push(c, c.eax);  // 004E74C1 push eax
    Push(c, c.ecx);  // 004E74C2 push ecx
    c.eax = c.esp;  // 004E74C3 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004E74C5 mov [esp+0x24], esp
    Push(c, 0x4E4F50u);  // 004E74C9 push 0x4E4F50
    Push(c, 0x0u);  // 004E74CE push 0x00
    Push(c, 0x0u);  // 004E74D0 push 0x00
    Push(c, 0x0u);  // 004E74D2 push 0x00
    Push(c, 0x0u);  // 004E74D4 push 0x00
    W32(c.eax, c.edi);  // 004E74D6 mov [eax], edi
    CallAt(c, 0x0045B3B0, 0x004E74DD);  // 004E74D8 call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 004E74DD add esp, 0x20
loc_004E74E0:
    c.ecx = c.esp + 0x10u;  // 004E74E0 lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 004E74E4 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x004E74EE);  // 004E74E9 call 0x0011D640
    c.ecx = c.esp + 0x40u;  // 004E74EE lea ecx, [esp+0x40]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 004E74F2 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004E74FF);  // 004E74FA call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 004E74FF mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 004E7503 pop edi
    c.esi = Pop(c);  // 004E7504 pop esi
    W32(c.fs_base, c.ecx);  // 004E7505 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004E750C pop ebx
    c.esp = c.esp + 0x28u;  // 004E750D add esp, 0x28
    return Ret(c);  // 004E7510 ret
}

// LevelScript_tunisia_ModuleEntry (004E8F30): the level module's entry: the engine's interface table (the second argument) called to register it, the script interface slots (0x922140) and the object callbacks set (Scr_SetObjectCallbacks), the level's functions stored in the table and the anim names (anim_main_*) registered (the same code as LevelScript_prologue_ModuleEntry, 0x004588D0, of PROLOGUE)
void LevelScript_tunisia_ModuleEntry(X86Context& c) {
    Push(c, c.esi);  // 004E8F30 push esi
    c.esi = R32(c.esp + 0xCu);  // 004E8F31 mov esi, [esp+0x0C]
    CallAt(c, R32(c.esi + 0x90u), 0x004E8F3B);  // 004E8F35 call [esi+0x90]
    c.eax = R32(c.esp + 0x8u);  // 004E8F3B mov eax, [esp+0x08]
    Push(c, 0x9Cu);  // 004E8F3F push 0x9C
    W32(c.eax, 0x922140u);  // 004E8F44 mov dword ptr [eax], 0x922140
    Push(c, 0xD1Cu);  // 004E8F4A push 0xD1C
    W8(0x922164u, uint8_t(0x0u));  // 004E8F4F mov byte ptr [0x00922164], 0x00
    CallAt(c, R32(c.esi), 0x004E8F58);  // 004E8F56 call [esi]
    Push(c, c.esi);  // 004E8F58 push esi
    W32(0x922E70u, 0x4D9AB0u);  // 004E8F59 mov dword ptr [0x00922E70], 0x4D9AB0
    CallAt(c, 0x0011F180, 0x004E8F68);  // 004E8F63 call 0x0011F180
    Push(c, c.esi);  // 004E8F68 push esi
    CallAt(c, 0x004E7520, 0x004E8F6E);  // 004E8F69 call 0x004E7520
    Push(c, 0x1DCCA0u);  // 004E8F6E push 0x1DCCA0
    Push(c, 0x83A884u);  // 004E8F73 push 0x83A884
    W32(c.esi + 0x74u, 0x4B3EB0u);  // 004E8F78 mov dword ptr [esi+0x74], 0x4B3EB0
    W32(c.esi + 0x58u, 0x4BAF70u);  // 004E8F7F mov dword ptr [esi+0x58], 0x4BAF70
    W32(c.esi + 0x5Cu, 0x4B3ED0u);  // 004E8F86 mov dword ptr [esi+0x5C], 0x4B3ED0
    W32(c.esi + 0x60u, 0x4B3EE0u);  // 004E8F8D mov dword ptr [esi+0x60], 0x4B3EE0
    W32(c.esi + 0x54u, 0x4BA9A0u);  // 004E8F94 mov dword ptr [esi+0x54], 0x4BA9A0
    W32(c.esi + 0x68u, 0x4B3FA0u);  // 004E8F9B mov dword ptr [esi+0x68], 0x4B3FA0
    W32(c.esi + 0x64u, 0x4B3FB0u);  // 004E8FA2 mov dword ptr [esi+0x64], 0x4B3FB0
    W32(c.esi + 0x6Cu, 0x4BAFA0u);  // 004E8FA9 mov dword ptr [esi+0x6C], 0x4BAFA0
    W32(c.esi + 0x70u, 0x4B3EC0u);  // 004E8FB0 mov dword ptr [esi+0x70], 0x4B3EC0
    W32(c.esi + 0x88u, 0x4B3FC0u);  // 004E8FB7 mov dword ptr [esi+0x88], 0x4B3FC0
    W32(c.esi + 0x8Cu, 0x4E8A10u);  // 004E8FC1 mov dword ptr [esi+0x8C], 0x4E8A10
    W32(c.esi + 0x84u, 0x1ACC10u);  // 004E8FCB mov dword ptr [esi+0x84], 0x1ACC10
    W32(c.esi + 0x80u, 0x4E7D20u);  // 004E8FD5 mov dword ptr [esi+0x80], 0x4E7D20
    CallAt(c, R32(c.esi + 0x94u), 0x004E8FE5);  // 004E8FDF call [esi+0x94]
    Push(c, 0x1DD850u);  // 004E8FE5 push 0x1DD850
    Push(c, 0x83A870u);  // 004E8FEA push 0x83A870
    CallAt(c, R32(c.esi + 0x94u), 0x004E8FF5);  // 004E8FEF call [esi+0x94]
    Push(c, 0x1DCCD0u);  // 004E8FF5 push 0x1DCCD0
    Push(c, 0x83A850u);  // 004E8FFA push 0x83A850
    CallAt(c, R32(c.esi + 0x94u), 0x004E9005);  // 004E8FFF call [esi+0x94]
    Push(c, 0x1DE940u);  // 004E9005 push 0x1DE940
    Push(c, 0x83A834u);  // 004E900A push 0x83A834
    CallAt(c, R32(c.esi + 0x94u), 0x004E9015);  // 004E900F call [esi+0x94]
    Push(c, 0x1D96D0u);  // 004E9015 push 0x1D96D0
    Push(c, 0x83A818u);  // 004E901A push 0x83A818
    CallAt(c, R32(c.esi + 0x94u), 0x004E9025);  // 004E901F call [esi+0x94]
    Push(c, 0x1DCCF0u);  // 004E9025 push 0x1DCCF0
    Push(c, 0x83A800u);  // 004E902A push 0x83A800
    CallAt(c, R32(c.esi + 0x94u), 0x004E9035);  // 004E902F call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 004E9035 add esp, 0x40
    Push(c, 0x1DD870u);  // 004E9038 push 0x1DD870
    Push(c, 0x83A7E8u);  // 004E903D push 0x83A7E8
    CallAt(c, R32(c.esi + 0x94u), 0x004E9048);  // 004E9042 call [esi+0x94]
    Push(c, 0x1DE960u);  // 004E9048 push 0x1DE960
    Push(c, 0x83A7D0u);  // 004E904D push 0x83A7D0
    CallAt(c, R32(c.esi + 0x94u), 0x004E9058);  // 004E9052 call [esi+0x94]
    Push(c, 0x1DD890u);  // 004E9058 push 0x1DD890
    Push(c, 0x83A7B8u);  // 004E905D push 0x83A7B8
    CallAt(c, R32(c.esi + 0x94u), 0x004E9068);  // 004E9062 call [esi+0x94]
    Push(c, 0x1DD8B0u);  // 004E9068 push 0x1DD8B0
    Push(c, 0x83A7A0u);  // 004E906D push 0x83A7A0
    CallAt(c, R32(c.esi + 0x94u), 0x004E9078);  // 004E9072 call [esi+0x94]
    Push(c, 0x1D96F0u);  // 004E9078 push 0x1D96F0
    Push(c, 0x83A784u);  // 004E907D push 0x83A784
    CallAt(c, R32(c.esi + 0x94u), 0x004E9088);  // 004E9082 call [esi+0x94]
    Push(c, 0x1D9710u);  // 004E9088 push 0x1D9710
    Push(c, 0x83A768u);  // 004E908D push 0x83A768
    CallAt(c, R32(c.esi + 0x94u), 0x004E9098);  // 004E9092 call [esi+0x94]
    Push(c, 0x1D9730u);  // 004E9098 push 0x1D9730
    Push(c, 0x83A758u);  // 004E909D push 0x83A758
    CallAt(c, R32(c.esi + 0x94u), 0x004E90A8);  // 004E90A2 call [esi+0x94]
    Push(c, 0x1C79E0u);  // 004E90A8 push 0x1C79E0
    Push(c, 0x83A738u);  // 004E90AD push 0x83A738
    CallAt(c, R32(c.esi + 0x94u), 0x004E90B8);  // 004E90B2 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 004E90B8 add esp, 0x40
    Push(c, 0x1CDB10u);  // 004E90BB push 0x1CDB10
    Push(c, 0x83A728u);  // 004E90C0 push 0x83A728
    CallAt(c, R32(c.esi + 0x94u), 0x004E90CB);  // 004E90C5 call [esi+0x94]
    Push(c, 0x1E3DA0u);  // 004E90CB push 0x1E3DA0
    Push(c, 0x83A714u);  // 004E90D0 push 0x83A714
    CallAt(c, R32(c.esi + 0x94u), 0x004E90DB);  // 004E90D5 call [esi+0x94]
    Push(c, 0x1E3C60u);  // 004E90DB push 0x1E3C60
    Push(c, 0x83A704u);  // 004E90E0 push 0x83A704
    CallAt(c, R32(c.esi + 0x94u), 0x004E90EB);  // 004E90E5 call [esi+0x94]
    Push(c, 0x1DCD10u);  // 004E90EB push 0x1DCD10
    Push(c, 0x83A6F4u);  // 004E90F0 push 0x83A6F4
    CallAt(c, R32(c.esi + 0x94u), 0x004E90FB);  // 004E90F5 call [esi+0x94]
    Push(c, 0x1CDB30u);  // 004E90FB push 0x1CDB30
    Push(c, 0x83A6E0u);  // 004E9100 push 0x83A6E0
    CallAt(c, R32(c.esi + 0x94u), 0x004E910B);  // 004E9105 call [esi+0x94]
    Push(c, 0x1C25F0u);  // 004E910B push 0x1C25F0
    Push(c, 0x83A6C8u);  // 004E9110 push 0x83A6C8
    CallAt(c, R32(c.esi + 0x94u), 0x004E911B);  // 004E9115 call [esi+0x94]
    Push(c, 0x1ACAC0u);  // 004E911B push 0x1ACAC0
    Push(c, 0x83A6ACu);  // 004E9120 push 0x83A6AC
    CallAt(c, R32(c.esi + 0x94u), 0x004E912B);  // 004E9125 call [esi+0x94]
    Push(c, 0x1C7A00u);  // 004E912B push 0x1C7A00
    Push(c, 0x83A69Cu);  // 004E9130 push 0x83A69C
    CallAt(c, R32(c.esi + 0x94u), 0x004E913B);  // 004E9135 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 004E913B add esp, 0x40
    Push(c, 0x1C7A40u);  // 004E913E push 0x1C7A40
    Push(c, 0x7F8C78u);  // 004E9143 push 0x7F8C78
    CallAt(c, R32(c.esi + 0x94u), 0x004E914E);  // 004E9148 call [esi+0x94]
    Push(c, 0x1C7A70u);  // 004E914E push 0x1C7A70
    Push(c, 0x7F8C6Cu);  // 004E9153 push 0x7F8C6C
    CallAt(c, R32(c.esi + 0x94u), 0x004E915E);  // 004E9158 call [esi+0x94]
    Push(c, 0x1C2610u);  // 004E915E push 0x1C2610
    Push(c, 0x7F8C5Cu);  // 004E9163 push 0x7F8C5C
    CallAt(c, R32(c.esi + 0x94u), 0x004E916E);  // 004E9168 call [esi+0x94]
    Push(c, 0x1C2640u);  // 004E916E push 0x1C2640
    Push(c, 0x7F8C4Cu);  // 004E9173 push 0x7F8C4C
    CallAt(c, R32(c.esi + 0x94u), 0x004E917E);  // 004E9178 call [esi+0x94]
    Push(c, 0x1C7AA0u);  // 004E917E push 0x1C7AA0
    Push(c, 0x7F8C3Cu);  // 004E9183 push 0x7F8C3C
    CallAt(c, R32(c.esi + 0x94u), 0x004E918E);  // 004E9188 call [esi+0x94]
    Push(c, 0x1836A0u);  // 004E918E push 0x1836A0
    Push(c, 0x83A5F0u);  // 004E9193 push 0x83A5F0
    CallAt(c, R32(c.esi + 0x94u), 0x004E919E);  // 004E9198 call [esi+0x94]
    Push(c, 0x1836C0u);  // 004E919E push 0x1836C0
    Push(c, 0x83A5C0u);  // 004E91A3 push 0x83A5C0
    CallAt(c, R32(c.esi + 0x94u), 0x004E91AE);  // 004E91A8 call [esi+0x94]
    Push(c, 0x1836E0u);  // 004E91AE push 0x1836E0
    Push(c, 0x83A4FCu);  // 004E91B3 push 0x83A4FC
    CallAt(c, R32(c.esi + 0x94u), 0x004E91BE);  // 004E91B8 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 004E91BE add esp, 0x40
    Push(c, 0x1B8D80u);  // 004E91C1 push 0x1B8D80
    Push(c, 0x7F8C30u);  // 004E91C6 push 0x7F8C30
    CallAt(c, R32(c.esi + 0x94u), 0x004E91D1);  // 004E91CB call [esi+0x94]
    Push(c, 0x1B8D60u);  // 004E91D1 push 0x1B8D60
    Push(c, 0x7F8C24u);  // 004E91D6 push 0x7F8C24
    CallAt(c, R32(c.esi + 0x94u), 0x004E91E1);  // 004E91DB call [esi+0x94]
    Push(c, 0x1B8C80u);  // 004E91E1 push 0x1B8C80
    Push(c, 0x7F8C18u);  // 004E91E6 push 0x7F8C18
    CallAt(c, R32(c.esi + 0x94u), 0x004E91F1);  // 004E91EB call [esi+0x94]
    Push(c, 0x1B8CA0u);  // 004E91F1 push 0x1B8CA0
    Push(c, 0x7F8C08u);  // 004E91F6 push 0x7F8C08
    CallAt(c, R32(c.esi + 0x94u), 0x004E9201);  // 004E91FB call [esi+0x94]
    Push(c, 0x1B8D00u);  // 004E9201 push 0x1B8D00
    Push(c, 0x7F8BFCu);  // 004E9206 push 0x7F8BFC
    CallAt(c, R32(c.esi + 0x94u), 0x004E9211);  // 004E920B call [esi+0x94]
    Push(c, 0x1B8D00u);  // 004E9211 push 0x1B8D00
    Push(c, 0x7F8BECu);  // 004E9216 push 0x7F8BEC
    CallAt(c, R32(c.esi + 0x94u), 0x004E9221);  // 004E921B call [esi+0x94]
    Push(c, 0x1B8D20u);  // 004E9221 push 0x1B8D20
    Push(c, 0x7F8BDCu);  // 004E9226 push 0x7F8BDC
    CallAt(c, R32(c.esi + 0x94u), 0x004E9231);  // 004E922B call [esi+0x94]
    Push(c, 0x1B8D40u);  // 004E9231 push 0x1B8D40
    Push(c, 0x7F8BC8u);  // 004E9236 push 0x7F8BC8
    CallAt(c, R32(c.esi + 0x94u), 0x004E9241);  // 004E923B call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 004E9241 add esp, 0x40
    Push(c, 0x1B8E00u);  // 004E9244 push 0x1B8E00
    Push(c, 0x7F8BBCu);  // 004E9249 push 0x7F8BBC
    CallAt(c, R32(c.esi + 0x94u), 0x004E9254);  // 004E924E call [esi+0x94]
    Push(c, 0x1B8C60u);  // 004E9254 push 0x1B8C60
    Push(c, 0x7F8BACu);  // 004E9259 push 0x7F8BAC
    CallAt(c, R32(c.esi + 0x94u), 0x004E9264);  // 004E925E call [esi+0x94]
    Push(c, 0x1B8E80u);  // 004E9264 push 0x1B8E80
    Push(c, 0x7F8BA0u);  // 004E9269 push 0x7F8BA0
    CallAt(c, R32(c.esi + 0x94u), 0x004E9274);  // 004E926E call [esi+0x94]
    Push(c, 0x1B8CC0u);  // 004E9274 push 0x1B8CC0
    Push(c, 0x7F8B90u);  // 004E9279 push 0x7F8B90
    CallAt(c, R32(c.esi + 0x94u), 0x004E9284);  // 004E927E call [esi+0x94]
    Push(c, 0x1B8CE0u);  // 004E9284 push 0x1B8CE0
    Push(c, 0x7F8B80u);  // 004E9289 push 0x7F8B80
    CallAt(c, R32(c.esi + 0x94u), 0x004E9294);  // 004E928E call [esi+0x94]
    Push(c, 0x1B8DC0u);  // 004E9294 push 0x1B8DC0
    Push(c, 0x7F8B74u);  // 004E9299 push 0x7F8B74
    CallAt(c, R32(c.esi + 0x94u), 0x004E92A4);  // 004E929E call [esi+0x94]
    Push(c, 0x1B8DE0u);  // 004E92A4 push 0x1B8DE0
    Push(c, 0x7F8B68u);  // 004E92A9 push 0x7F8B68
    CallAt(c, R32(c.esi + 0x94u), 0x004E92B4);  // 004E92AE call [esi+0x94]
    Push(c, 0x1B8E60u);  // 004E92B4 push 0x1B8E60
    Push(c, 0x7F8B5Cu);  // 004E92B9 push 0x7F8B5C
    CallAt(c, R32(c.esi + 0x94u), 0x004E92C4);  // 004E92BE call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 004E92C4 add esp, 0x40
    Push(c, 0x1B8E20u);  // 004E92C7 push 0x1B8E20
    Push(c, 0x7F8B54u);  // 004E92CC push 0x7F8B54
    CallAt(c, R32(c.esi + 0x94u), 0x004E92D7);  // 004E92D1 call [esi+0x94]
    Push(c, 0x1B8DA0u);  // 004E92D7 push 0x1B8DA0
    Push(c, 0x7F8B44u);  // 004E92DC push 0x7F8B44
    CallAt(c, R32(c.esi + 0x94u), 0x004E92E7);  // 004E92E1 call [esi+0x94]
    Push(c, 0x1B8E40u);  // 004E92E7 push 0x1B8E40
    Push(c, 0x7F8B38u);  // 004E92EC push 0x7F8B38
    CallAt(c, R32(c.esi + 0x94u), 0x004E92F7);  // 004E92F1 call [esi+0x94]
    Push(c, 0x1B8EA0u);  // 004E92F7 push 0x1B8EA0
    Push(c, 0x7F8B2Cu);  // 004E92FC push 0x7F8B2C
    CallAt(c, R32(c.esi + 0x94u), 0x004E9307);  // 004E9301 call [esi+0x94]
    c.esp = c.esp + 0x20u;  // 004E9307 add esp, 0x20
    c.eax = 0x4E8DF0u;  // 004E930A mov eax, 0x4E8DF0
    c.esi = Pop(c);  // 004E930F pop esi
    return Ret(c);  // 004E9310 ret
}

// AeThreadFunctor4_ent_str_str_i_TUNISIA_Ctor (004E9440): calls ScriptString_Copy; an SEH frame; ret 0x14 (the same code as AeThreadFunctor4_ent_str_str_i_TUNISIA_Ctor, 0x004E9320, of TUNISIA)
void AeThreadFunctor4_ent_str_str_i_TUNISIA_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004E9440 push 0xFFFFFFFF
    Push(c, 0x345C83u);  // 004E9442 push 0x345C83
    c.eax = R32(c.fs_base);  // 004E9447 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004E944D push eax
    W32(c.fs_base, c.esp);  // 004E944E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004E9455 push ecx
    Push(c, c.esi);  // 004E9456 push esi
    c.esi = c.ecx;  // 004E9457 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 004E9459 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 004E945D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 004E9461 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 004E9465 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 004E9468 mov eax, [esp+0x20]
    W32(c.esi, 0x7FCEF0u);  // 004E946C mov dword ptr [esi], 0x7FCEF0
    c.edx = R32(c.ecx);  // 004E9472 mov edx, [ecx]
    Push(c, c.eax);  // 004E9474 push eax
    c.ecx = c.esi + 0xCu;  // 004E9475 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 004E9478 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 004E9480 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x004E9488);  // 004E9483 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 004E9488 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 004E948C push ecx
    c.ecx = c.esi + 0x10u;  // 004E948D lea ecx, [esi+0x10]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 004E9490 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x004E949A);  // 004E9495 call 0x0011D5E0
    c.edx = R32(c.esp + 0x28u);  // 004E949A mov edx, [esp+0x28]
    c.eax = R32(c.edx);  // 004E949E mov eax, [edx]
    c.ecx = R32(c.esp + 0x8u);  // 004E94A0 mov ecx, [esp+0x08]
    W32(c.esi + 0x14u, c.eax);  // 004E94A4 mov [esi+0x14], eax
    c.eax = c.esi;  // 004E94A7 mov eax, esi
    c.esi = Pop(c);  // 004E94A9 pop esi
    W32(c.fs_base, c.ecx);  // 004E94AA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004E94B1 add esp, 0x10
    return Ret(c, 0x14);  // 004E94B4 ret 0x14
}

// BroLvl_tunisia_AnimCallByNames (004BAFA0): (a, b) both names hashed (Scr_HashName) and passed with 0 to BroLvl_prologue_AnimCallByType; the result made a mask (-1 when it is not 0) and anded with the first hash (the same code as BroLvl_prologue_AnimCallByNames, 0x0041BA00, of PROLOGUE)
void BroLvl_tunisia_AnimCallByNames(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 004BAFA0 sub esp, 0x08
    c.eax = R32(c.esp + 0xCu);  // 004BAFA3 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 004BAFA7 push esi
    Push(c, c.eax);  // 004BAFA8 push eax
    c.ecx = c.esp + 0xCu;  // 004BAFA9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004BAFAD push ecx
    W32(c.esp + 0xCu, 0x0u);  // 004BAFAE mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D890, 0x004BAFBB);  // 004BAFB6 call 0x0011D890
    c.edx = R32(c.esp + 0x1Cu);  // 004BAFBB mov edx, [esp+0x1C]
    c.esi = R32(c.eax);  // 004BAFBF mov esi, [eax]
    Push(c, c.edx);  // 004BAFC1 push edx
    c.eax = c.esp + 0x14u;  // 004BAFC2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004BAFC6 push eax
    CallAt(c, 0x0011D890, 0x004BAFCC);  // 004BAFC7 call 0x0011D890
    c.eax = R32(c.eax);  // 004BAFCC mov eax, [eax]
    Push(c, 0x0u);  // 004BAFCE push 0x00
    c.ecx = c.esp + 0x18u;  // 004BAFD0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004BAFD4 push ecx
    Push(c, c.eax);  // 004BAFD5 push eax
    Push(c, c.esi);  // 004BAFD6 push esi
    CallAt(c, 0x004BA8A0, 0x004BAFDC);  // 004BAFD7 call 0x004BA8A0
    c.ecx = R32(c.esp + 0x24u);  // 004BAFDC mov ecx, [esp+0x24]
    c.esp = c.esp + 0x20u;  // 004BAFE0 add esp, 0x20
    c.eax = 0u - c.eax;  // 004BAFE3 neg eax
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 0u;  // 004BAFE5 sbb eax, eax (the carry of the neg: the value was not 0)
    c.eax = c.eax & c.ecx;  // 004BAFE7 and eax, ecx
    c.esi = Pop(c);  // 004BAFE9 pop esi
    c.esp = c.esp + 0x8u;  // 004BAFEA add esp, 0x08
    return Ret(c);  // 004BAFED ret
}

// BroLvl_tunisia_Event4SchreckWest (004C26D0): the texts event4_schreck_spawner, targetname, event4_schreck_destination_west; calls ScriptString_FromText, ScriptString_Release, Scr_StartThread_ent_str_f_f_TUNISIA; the script interface's 0x9221C4, 0x922520, 0x922214, 0x922D94; an SEH frame (the same code as BroLvl_tunisia_Event4SchreckWest, 0x004C25C0, of TUNISIA)
void BroLvl_tunisia_Event4SchreckWest(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004C26D0 push 0xFFFFFFFF
    Push(c, 0x344219u);  // 004C26D2 push 0x344219
    c.eax = R32(c.fs_base);  // 004C26D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C26DD push eax
    W32(c.fs_base, c.esp);  // 004C26DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004C26E5 sub esp, 0x10
    Push(c, c.esi);  // 004C26E8 push esi
    Push(c, c.edi);  // 004C26E9 push edi
    Push(c, 0x7FE310u);  // 004C26EA push 0x7FE310
    c.ecx = c.esp + 0xCu;  // 004C26EF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C26F8);  // 004C26F3 call 0x0011EB50
    Push(c, 0x0u);  // 004C26F8 push 0x00
    Push(c, 0x0u);  // 004C26FA push 0x00
    Push(c, 0x0u);  // 004C26FC push 0x00
    c.eax = c.esp + 0x14u;  // 004C26FE lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 004C2702 push 0xD786B4C
    Push(c, c.eax);  // 004C2707 push eax
    W32(c.esp + 0x34u, 0x0u);  // 004C2708 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x004C2716);  // 004C2710 call [0x009221C4]
    Push(c, 0x0u);  // 004C2716 push 0x00
    Push(c, c.eax);  // 004C2718 push eax
    CallAt(c, R32(0x922520u), 0x004C271F);  // 004C2719 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 004C271F add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 004C2722 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004C2726 mov esi, eax
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004C2728 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004C2735);  // 004C2730 call 0x0011D640
    Push(c, c.esi);  // 004C2735 push esi
    CallAt(c, R32(0x922214u), 0x004C273C);  // 004C2736 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C273C add esp, 0x04
    if (c.eax != 0) {  // 004C2741 jz 0x004C27CA
        Push(c, 0x0u);  // 004C2747 push 0x00
        Push(c, c.esi);  // 004C2749 push esi
        CallAt(c, R32(0x922D94u), 0x004C2750);  // 004C274A call [0x00922D94]
        c.esp = c.esp + 0x8u;  // 004C2750 add esp, 0x08
        Push(c, 0x82DDA8u);  // 004C2753 push 0x82DDA8
        c.ecx = c.esp + 0x14u;  // 004C2758 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x004C2761);  // 004C275C call 0x0011EB50
        c.edi = c.eax;  // 004C2761 mov edi, eax
        Push(c, 0x7FE328u);  // 004C2763 push 0x7FE328
        c.ecx = c.esp + 0x10u;  // 004C2768 lea ecx, [esp+0x10]
        W32(c.esp + 0x24u, 0x1u);  // 004C276C mov dword ptr [esp+0x24], 0x01
        CallAt(c, 0x0011EB50, 0x004C2779);  // 004C2774 call 0x0011EB50
        c.ecx = c.esp + 0x8u;  // 004C2779 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 004C277D push ecx
        Push(c, c.edi);  // 004C277E push edi
        Push(c, c.eax);  // 004C277F push eax
        Push(c, c.ecx);  // 004C2780 push ecx
        c.eax = c.esp;  // 004C2781 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 004C2783 mov [esp+0x24], esp
        Push(c, 0x4BED20u);  // 004C2787 push 0x4BED20
        Push(c, 0x0u);  // 004C278C push 0x00
        Push(c, 0x0u);  // 004C278E push 0x00
        Push(c, 0x0u);  // 004C2790 push 0x00
        Push(c, 0x0u);  // 004C2792 push 0x00
        W8(c.esp + 0x44u, uint8_t(0x2u));  // 004C2794 mov byte ptr [esp+0x44], 0x02
        W32(c.esp + 0x2Cu, 0x5u);  // 004C2799 mov dword ptr [esp+0x2C], 0x05
        W32(c.eax, c.esi);  // 004C27A1 mov [eax], esi
        CallAt(c, 0x004E9500, 0x004C27A8);  // 004C27A3 call 0x004E9500
        c.esp = c.esp + 0x24u;  // 004C27A8 add esp, 0x24
        c.ecx = c.esp + 0xCu;  // 004C27AB lea ecx, [esp+0x0C]
        W8(c.esp + 0x20u, uint8_t(0x1u));  // 004C27AF mov byte ptr [esp+0x20], 0x01
        CallAt(c, 0x0011D640, 0x004C27B9);  // 004C27B4 call 0x0011D640
        c.ecx = c.esp + 0x10u;  // 004C27B9 lea ecx, [esp+0x10]
        W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004C27BD mov dword ptr [esp+0x20], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x004C27CA);  // 004C27C5 call 0x0011D640
    }
    c.ecx = R32(c.esp + 0x18u);  // 004C27CA mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 004C27CE pop edi
    W32(c.fs_base, c.ecx);  // 004C27CF mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004C27D6 pop esi
    c.esp = c.esp + 0x1Cu;  // 004C27D7 add esp, 0x1C
    return Ret(c);  // 004C27DA ret
}

// BroScr_SetWheelSmokeFxCall_TUNISIA (004D9A40): the texts day; calls HashMap_CopyCtor_PROLOGUE_6, HashMap_Dtor_PROLOGUE, StringMap_Index_PROLOGUE_461120, ScriptString_FromText, Scr_SetMenuStrings (the same code as BroScr_SetWheelSmokeFxCall_TUNISIA, 0x004D99D0, of TUNISIA)
void BroScr_SetWheelSmokeFxCall_TUNISIA(X86Context& c) {
    c.esp = c.esp - 0x2Cu;  // 004D9A40 sub esp, 0x2C
    c.eax = R32(0x921D6Cu);  // 004D9A43 mov eax, [0x00921D6C]
    c.eax = c.eax + 0x57Cu;  // 004D9A48 add eax, 0x57C
    Push(c, c.eax);  // 004D9A4D push eax
    c.ecx = c.esp + 0x8u;  // 004D9A4E lea ecx, [esp+0x08]
    CallAt(c, 0x00460D40, 0x004D9A57);  // 004D9A52 call 0x00460D40
    c.ecx = c.esp + 0x4u;  // 004D9A57 lea ecx, [esp+0x04]
    CallAt(c, 0x0045EBE0, 0x004D9A60);  // 004D9A5B call 0x0045EBE0
    c.ecx = R32(0x921D6Cu);  // 004D9A60 mov ecx, [0x00921D6C]
    c.eax = c.esp;  // 004D9A66 lea eax, [esp]
    Push(c, c.eax);  // 004D9A69 push eax
    c.ecx = c.ecx + 0x57Cu;  // 004D9A6A add ecx, 0x57C
    W32(c.esp + 0x4u, 0x438C482Fu);  // 004D9A70 mov dword ptr [esp+0x04], 0x438C482F
    CallAt(c, 0x00461120, 0x004D9A7D);  // 004D9A78 call 0x00461120
    if (R32(c.eax) == 0x0u) {  // 004D9A80 jnz 0x004D9AA8
        Push(c, c.ecx);  // 004D9A82 push ecx
        c.ecx = c.esp;  // 004D9A83 mov ecx, esp
        W32(c.esp + 0x4u, c.esp);  // 004D9A85 mov [esp+0x04], esp
        Push(c, 0x7FF364u);  // 004D9A89 push 0x7FF364
        CallAt(c, 0x0011EB50, 0x004D9A93);  // 004D9A8E call 0x0011EB50
        Push(c, c.ecx);  // 004D9A93 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 004D9A94 mov ecx, [esp+0x38]
        c.eax = c.esp;  // 004D9A98 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 004D9A9A mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 004D9A9E mov [eax], ecx
        CallAt(c, 0x0015D170, 0x004D9AA5);  // 004D9AA0 call 0x0015D170
        c.esp = c.esp + 0x8u;  // 004D9AA5 add esp, 0x08
    }
    c.esp = c.esp + 0x2Cu;  // 004D9AA8 add esp, 0x2C
    return Ret(c);  // 004D9AAB ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004D29F0) { decomp::BroLvl_tunisia_SpawnWithAccuracy_D27C0(ctx); }
DECOMP_FUNC(004B4FF0) { decomp::BroLvl_tunisia_Event3TankwaitFlak2_Notify(ctx); }
DECOMP_FUNC(004B5080) { decomp::Bro_tunisia2__event3_NotifyMG42Death(ctx); }
DECOMP_FUNC(004B5F10) { decomp::BroLvl_tunisia_Event3TankwaitFlak2_Notify_4B5F10(ctx); }
DECOMP_FUNC(004B5F50) { decomp::BroLvl_tunisia_Event3TankwaitFlak2_Notify_4B5F50(ctx); }
DECOMP_FUNC(004B5F90) { decomp::BroLvl_tunisia_Event3TankwaitFlak2_Notify_4B5F90(ctx); }
DECOMP_FUNC(004B60E0) { decomp::Bro_tunisia3__event8_DestroyTruck1(ctx); }
DECOMP_FUNC(004B61F0) { decomp::Bro_tunisia3__event8_DestroyTruck1_4B61F0(ctx); }
DECOMP_FUNC(004B6300) { decomp::Bro_tunisia3__event8_DestroyTruck1_4B6300(ctx); }
DECOMP_FUNC(004B6410) { decomp::Bro_tunisia2__DestroyTruck(ctx); }
DECOMP_FUNC(004B8DD0) { decomp::Bro_tunisia_utility__PrintBlockadeTextBack(ctx); }
DECOMP_FUNC(004B8E10) { decomp::LevelScript_tunisia_AnimHandles_tunisia_halftrack_passenger2(ctx); }
DECOMP_FUNC(004B9050) { decomp::LevelScript_tunisia_AnimHandles_tunisia_halftrack_passenger2_4B9050(ctx); }
DECOMP_FUNC(004B9290) { decomp::LevelScript_tunisia_AnimHandles_tunisia_halftrack_passenger2_4B9290(ctx); }
DECOMP_FUNC(004BA2A0) { decomp::LevelScript_tunisia_AnimHandles_tunisia_halftrack_passenger2_4BA2A0(ctx); }
DECOMP_FUNC(004BA660) { decomp::LevelScript_tunisia_AnimHandles_tunisia_halftrack_passenger2_4BA660(ctx); }
DECOMP_FUNC(004D1C00) { decomp::BroLvl_tunisia_SetupEvent4Panzer1Targets(ctx); }
DECOMP_FUNC(004C2D40) { decomp::BroLvl_tunisia_DeleteGarbage(ctx); }
DECOMP_FUNC(004C5AE0) { decomp::BroLvl_tunisia_KubelwagenDeath_Push(ctx); }
DECOMP_FUNC(004C7260) { decomp::BroLvl_tunisia_TriggersOff(ctx); }
DECOMP_FUNC(004C7420) { decomp::BroLvl_tunisia_Event2NoBacktrackOff(ctx); }
DECOMP_FUNC(004C89C0) { decomp::BroLvl_tunisia_Event2NoBacktrackOff_4C89C0(ctx); }
DECOMP_FUNC(004C8A80) { decomp::BroLvl_tunisia_Event2NoBacktrackOff_4C8A80(ctx); }
DECOMP_FUNC(004C8C30) { decomp::BroLvl_tunisia_Event2NoBacktrackOff_4C8C30(ctx); }
DECOMP_FUNC(004C8CF0) { decomp::BroLvl_tunisia_Event2NoBacktrackOff_4C8CF0(ctx); }
DECOMP_FUNC(004C8DB0) { decomp::BroLvl_tunisia_Event2NoBacktrackOff_4C8DB0(ctx); }
DECOMP_FUNC(004E71C0) { decomp::BroLvl_tunisia_AttachDroneDriver(ctx); }
DECOMP_FUNC(004E8F30) { decomp::LevelScript_tunisia_ModuleEntry(ctx); }
DECOMP_FUNC(004E9440) { decomp::AeThreadFunctor4_ent_str_str_i_TUNISIA_Ctor(ctx); }
DECOMP_FUNC(004BAFA0) { decomp::BroLvl_tunisia_AnimCallByNames(ctx); }
DECOMP_FUNC(004C26D0) { decomp::BroLvl_tunisia_Event4SchreckWest(ctx); }
DECOMP_FUNC(004D9A40) { decomp::BroScr_SetWheelSmokeFxCall_TUNISIA(ctx); }
