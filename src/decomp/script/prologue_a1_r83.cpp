// script / PROLOGUE mission section, agent 1 round 83: prologue level script functions (one per code shape; the functions of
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
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_prologue_SetupSquad_WaitNotifyLoop_428A10 (00428A10): the texts friends, bloomfield, kelly, allen, King, finished spawning, Pvt. Allen, c_1stInffall_Lod1_Multi_3A, Cpl. Bloomfield, Cpl. Kelly, delaney, Lt. Delaney; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, ScriptString_FromRep, DynArray_Resize, ScrHandle_GetString2B50, ScriptString_Equals, ScrValue_GetString267C, ScriptString_Assign, ScriptString_AppendText, Scr_StartThread_ent_i_f_i_i_PROLOGUE, ScrWait_NotifyName, ScriptString_Copy, ScrIface_Jump9E8, ScriptKeyTable_GetString, ScriptString_SetText, ScriptKeyTable_Find, KeyTable_Set, ScrField_hasweapon, BroScr_PutGunInHand; the script interface's 0x92222C, 0x9221C4, 0x922DF4, 0x922C5C, 0x922C44, 0x922D24, 0x922C8C, 0x922928, 0x92216C, 0x922D2C, 0x922548, 0x92254C; a loop; an SEH frame
void BroLvl_prologue_SetupSquad_WaitNotifyLoop_428A10(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00428A10 push 0xFFFFFFFF
    Push(c, 0x33BA4Cu);  // 00428A12 push 0x33BA4C
    c.eax = R32(c.fs_base);  // 00428A17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00428A1D push eax
    W32(c.fs_base, c.esp);  // 00428A1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00428A25 sub esp, 0x10
    Push(c, c.ebx);  // 00428A28 push ebx
    Push(c, c.ebp);  // 00428A29 push ebp
    Push(c, c.esi);  // 00428A2A push esi
    Push(c, c.edi);  // 00428A2B push edi
    Push(c, 0x7F6038u);  // 00428A2C push 0x7F6038
    c.ecx = c.esp + 0x14u;  // 00428A31 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00428A3A);  // 00428A35 call 0x0011EB50
    c.ecx = R32(0x921CBCu);  // 00428A3A mov ecx, [0x00921CBC]
    Push(c, 0x0u);  // 00428A40 push 0x00
    c.ecx = c.ecx + 0x880u;  // 00428A42 add ecx, 0x880
    Push(c, c.ecx);  // 00428A48 push ecx
    c.eax = 0x2D36ED4Eu;  // 00428A49 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00428A4E push eax
    c.edx = c.esp + 0x1Cu;  // 00428A4F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00428A53 push edx
    W32(c.esp + 0x38u, 0x0u);  // 00428A54 mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011F5D0, 0x00428A61);  // 00428A5C call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00428A61 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00428A64 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00428A68 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00428A75);  // 00428A70 call 0x0011D640
    Push(c, 0x0u);  // 00428A75 push 0x00
    c.ecx = c.esp + 0x18u;  // 00428A77 lea ecx, [esp+0x18]
    CallAt(c, 0x0011D5D0, 0x00428A80);  // 00428A7B call 0x0011D5D0
    c.ecx = R32(0x921CBCu);  // 00428A80 mov ecx, [0x00921CBC]
    c.eax = R32(c.ecx + 0x888u);  // 00428A86 mov eax, [ecx+0x888]
    c.edx = 0u;  // 00428A8C xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00428A90 setnle dl
    c.ebx = 0x1u;  // 00428A93 mov ebx, 0x01
    W32(c.esp + 0x28u, c.ebx);  // 00428A98 mov [esp+0x28], ebx
    c.eax = c.edx;  // 00428A9C mov eax, edx
    if (c.eax == 0) goto loc_00428C1F;  // 00428AA0 jz 0x00428C1F
    c.ebp = 0u;  // 00428AA6 xor ebp, ebp
    c.esi = c.ebx;  // 00428AA8 mov esi, ebx
    c.ebx = c.ebx;  // 00428AAA lea ebx, [ebx]
loc_00428AB0:
    c.edi = c.ecx + 0x880u;  // 00428AB0 lea edi, [ecx+0x880]
    c.ecx = R32(c.edi + 0x8u);  // 00428AB6 mov ecx, [edi+0x08]
    c.eax = c.esi - 0x1u;  // 00428AB9 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00428ABE jb 0x00428ACC
        c.eax = c.esi + 0x3u;  // 00428AC0 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00428AC3 push eax
        Push(c, c.esi);  // 00428AC4 push esi
        c.ecx = c.edi;  // 00428AC5 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00428ACC);  // 00428AC7 call 0x00015A90
    }
    c.ecx = R32(c.edi);  // 00428ACC mov ecx, [edi]
    c.edx = c.esp + 0x10u;  // 00428ACE lea edx, [esp+0x10]
    c.ecx = c.ecx + c.ebp;  // 00428AD2 add ecx, ebp
    Push(c, c.edx);  // 00428AD4 push edx
    CallAt(c, 0x00119EF0, 0x00428ADA);  // 00428AD5 call 0x00119EF0
    c.eax = c.esp + 0x10u;  // 00428ADA lea eax, [esp+0x10]
    Push(c, 0x7F602Cu);  // 00428ADE push 0x7F602C
    Push(c, c.eax);  // 00428AE3 push eax
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 00428AE4 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D7C0, 0x00428AEE);  // 00428AE9 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00428AEE add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00428BE6;  // 00428AF3 jnz 0x00428BE6
    c.ecx = c.esp + 0x10u;  // 00428AF9 lea ecx, [esp+0x10]
    Push(c, 0x7F6024u);  // 00428AFD push 0x7F6024
    Push(c, c.ecx);  // 00428B02 push ecx
    CallAt(c, 0x0011D7C0, 0x00428B08);  // 00428B03 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00428B08 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00428BE6;  // 00428B0D jnz 0x00428BE6
    c.edx = c.esp + 0x10u;  // 00428B13 lea edx, [esp+0x10]
    Push(c, 0x7F601Cu);  // 00428B17 push 0x7F601C
    Push(c, c.edx);  // 00428B1C push edx
    CallAt(c, 0x0011D7C0, 0x00428B22);  // 00428B1D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00428B22 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00428BE6;  // 00428B27 jnz 0x00428BE6
    Push(c, 0x64u);  // 00428B2D push 0x64
    CallAt(c, R32(0x92222Cu), 0x00428B35);  // 00428B2F call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 00428B35 add esp, 0x04
    if (int32_t(c.eax) < int32_t(0x46u)) {  // 00428B3B jnl 0x00428B88
        c.eax = c.esp + 0x18u;  // 00428B3D lea eax, [esp+0x18]
        Push(c, 0x4E39B9Du);  // 00428B41 push 0x4E39B9D
        Push(c, c.eax);  // 00428B46 push eax
        CallAt(c, 0x0011A560, 0x00428B4C);  // 00428B47 call 0x0011A560
        c.esp = c.esp + 0x8u;  // 00428B4C add esp, 0x08
        Push(c, c.eax);  // 00428B4F push eax
        c.ecx = c.esp + 0x18u;  // 00428B50 lea ecx, [esp+0x18]
        W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 00428B54 mov byte ptr [esp+0x2C], 0x03
        CallAt(c, 0x0011D600, 0x00428B5E);  // 00428B59 call 0x0011D600
        c.ecx = c.esp + 0x18u;  // 00428B5E lea ecx, [esp+0x18]
        W8(c.esp + 0x28u, uint8_t(0x2u));  // 00428B62 mov byte ptr [esp+0x28], 0x02
        CallAt(c, 0x0011D640, 0x00428B6C);  // 00428B67 call 0x0011D640
        Push(c, 0x82D6E4u);  // 00428B6C push 0x82D6E4
        c.ecx = c.esp + 0x18u;  // 00428B71 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EBC0, 0x00428B7A);  // 00428B75 call 0x0011EBC0
        Push(c, 0x7F6014u);  // 00428B7A push 0x7F6014
        c.ecx = c.esp + 0x18u;  // 00428B7F lea ecx, [esp+0x18]
        CallAt(c, 0x0011EBC0, 0x00428B88);  // 00428B83 call 0x0011EBC0
    }
    c.edi = R32(0x921CBCu);  // 00428B88 mov edi, [0x00921CBC]
    c.ecx = R32(c.edi + 0x888u);  // 00428B8E mov ecx, [edi+0x888]
    c.edi = c.edi + 0x880u;  // 00428B94 add edi, 0x880
    c.eax = c.esi - 0x1u;  // 00428B9A lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00428B9F jb 0x00428BAD
        c.ecx = c.esi + 0x3u;  // 00428BA1 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00428BA4 push ecx
        Push(c, c.esi);  // 00428BA5 push esi
        c.ecx = c.edi;  // 00428BA6 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00428BAD);  // 00428BA8 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00428BAD mov eax, [edi]
    c.edx = R32(c.eax + c.ebp * 1);  // 00428BAF mov edx, [eax+ebp*1]
    Push(c, 0x922EBCu);  // 00428BB2 push 0x922EBC
    Push(c, 0x922EBCu);  // 00428BB7 push 0x922EBC
    Push(c, 0x922EA4u);  // 00428BBC push 0x922EA4
    Push(c, 0x922EBCu);  // 00428BC1 push 0x922EBC
    Push(c, c.ecx);  // 00428BC6 push ecx
    c.ecx = c.esp;  // 00428BC7 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00428BC9 mov [esp+0x30], esp
    Push(c, 0x19BBF0u);  // 00428BCD push 0x19BBF0
    Push(c, 0x0u);  // 00428BD2 push 0x00
    Push(c, 0x0u);  // 00428BD4 push 0x00
    c.eax = c.eax + c.ebp;  // 00428BD6 add eax, ebp
    Push(c, 0x0u);  // 00428BD8 push 0x00
    Push(c, 0x0u);  // 00428BDA push 0x00
    W32(c.ecx, c.edx);  // 00428BDC mov [ecx], edx
    CallAt(c, 0x0045A5B0, 0x00428BE3);  // 00428BDE call 0x0045A5B0
    c.esp = c.esp + 0x28u;  // 00428BE3 add esp, 0x28
loc_00428BE6:
    c.ecx = c.esp + 0x10u;  // 00428BE6 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00428BEA mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00428BF3);  // 00428BEE call 0x0011D640
    c.ecx = R32(0x921CBCu);  // 00428BF3 mov ecx, [0x00921CBC]
    c.eax = R32(c.ecx + 0x888u);  // 00428BF9 mov eax, [ecx+0x888]
    c.esi = c.esi + 1u;  // 00428BFF inc esi
    W32(c.esp + 0x1Cu, c.ecx);  // 00428C00 mov [esp+0x1C], ecx
    c.ecx = 0u;  // 00428C04 xor ecx, ecx
    c.ebp = c.ebp + 0x4u;  // 00428C06 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 00428C09 lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 00428C0E setl cl
    c.eax = c.ecx;  // 00428C11 mov eax, ecx
    ua = c.eax;
    c.ecx = R32(c.esp + 0x1Cu);  // 00428C15 mov ecx, [esp+0x1C]
    if (ua != 0) goto loc_00428AB0;  // 00428C19 jnz 0x00428AB0
loc_00428C1F:
    Push(c, 0x7F601Cu);  // 00428C1F push 0x7F601C
    c.ecx = c.esp + 0x14u;  // 00428C24 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00428C2D);  // 00428C28 call 0x0011EB50
    Push(c, 0x0u);  // 00428C2D push 0x00
    Push(c, 0x0u);  // 00428C2F push 0x00
    Push(c, 0x0u);  // 00428C31 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00428C33 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00428C37 push 0xD786B4C
    Push(c, c.eax);  // 00428C3C push eax
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 00428C3D mov byte ptr [esp+0x3C], 0x04
    CallAt(c, R32(0x9221C4u), 0x00428C48);  // 00428C42 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00428C48 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00428C4B lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00428C4F mov esi, eax
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00428C51 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00428C5A);  // 00428C55 call 0x0011D640
    Push(c, 0x7F6000u);  // 00428C5A push 0x7F6000
    Push(c, c.ecx);  // 00428C5F push ecx
    c.eax = c.esp;  // 00428C60 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00428C62 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00428C66 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00428C6D);  // 00428C68 call 0x0011E750
    Push(c, 0x42000000u);  // 00428C6D push 0x42000000
    Push(c, c.esi);  // 00428C72 push esi
    CallAt(c, R32(0x922DF4u), 0x00428C79);  // 00428C73 call [0x00922DF4]
    Push(c, 0x3F000000u);  // 00428C79 push 0x3F000000
    Push(c, c.esi);  // 00428C7E push esi
    CallAt(c, R32(0x922C5Cu), 0x00428C85);  // 00428C7F call [0x00922C5C]
    c.esp = c.esp + 0x18u;  // 00428C85 add esp, 0x18
    Push(c, 0x7F601Cu);  // 00428C88 push 0x7F601C
    c.ecx = c.esp + 0x14u;  // 00428C8D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00428C96);  // 00428C91 call 0x0011EB50
    Push(c, c.ecx);  // 00428C96 push ecx
    c.edx = c.esp + 0x14u;  // 00428C97 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00428C9B mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00428C9D mov [esp+0x20], esp
    Push(c, c.edx);  // 00428CA1 push edx
    W8(c.esp + 0x30u, uint8_t(0x5u));  // 00428CA2 mov byte ptr [esp+0x30], 0x05
    CallAt(c, 0x0011D5E0, 0x00428CAC);  // 00428CA7 call 0x0011D5E0
    Push(c, c.esi);  // 00428CAC push esi
    CallAt(c, R32(0x922C44u), 0x00428CB3);  // 00428CAD call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00428CB3 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00428CB6 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00428CBA mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00428CC3);  // 00428CBE call 0x0011D640
    Push(c, 0x7F601Cu);  // 00428CC3 push 0x7F601C
    Push(c, c.esi);  // 00428CC8 push esi
    CallAt(c, 0x0011DB20, 0x00428CCE);  // 00428CC9 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00428CCE add esp, 0x04
    if (c.eax == 0) {  // 00428CD3 jnz 0x00428CDA
        c.eax = 0x922E94u;  // 00428CD5 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 00428CDA push 0x555635D6
    c.ecx = c.eax;  // 00428CDF mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00428CE6);  // 00428CE1 call 0x00458DA0
    c.ecx = c.eax;  // 00428CE6 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00428CED);  // 00428CE8 call 0x0011DD20
    Push(c, c.ebx);  // 00428CED push ebx
    Push(c, c.esi);  // 00428CEE push esi
    CallAt(c, R32(0x922D24u), 0x00428CF5);  // 00428CEF call [0x00922D24]
    Push(c, 0x4B095440u);  // 00428CF5 push 0x4B095440
    Push(c, c.esi);  // 00428CFA push esi
    CallAt(c, R32(0x922C8Cu), 0x00428D01);  // 00428CFB call [0x00922C8C]
    Push(c, 0x1Cu);  // 00428D01 push 0x1C
    CallAt(c, R32(0x922928u), 0x00428D09);  // 00428D03 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 00428D09 add esp, 0x14
    ua = c.eax;
    c.edi = 0x19BBF0u;  // 00428D0E mov edi, 0x19BBF0
    if (ua != 0) {  // 00428D13 jz 0x00428D47
        W32(c.eax, 0x7F49F8u);  // 00428D15 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, c.edi);  // 00428D1B mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00428D1E mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 00428D21 mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 00428D27 mov [eax+0x0C], ecx
        c.edx = R32(0x922EA4u);  // 00428D2A mov edx, [0x00922EA4]
        W32(c.eax + 0x10u, c.edx);  // 00428D30 mov [eax+0x10], edx
        c.ecx = R32(0x922EBCu);  // 00428D33 mov ecx, [0x00922EBC]
        W32(c.eax + 0x14u, c.ecx);  // 00428D39 mov [eax+0x14], ecx
        c.edx = R32(0x922EBCu);  // 00428D3C mov edx, [0x00922EBC]
        W32(c.eax + 0x18u, c.edx);  // 00428D42 mov [eax+0x18], edx
        goto loc_00428D49;  // 00428D45 jmp 0x00428D49
    }
    c.eax = 0u;  // 00428D47 xor eax, eax
loc_00428D49:
    Push(c, 0x0u);  // 00428D49 push 0x00
    Push(c, c.eax);  // 00428D4B push eax
    Push(c, c.esi);  // 00428D4C push esi
    Push(c, 0x0u);  // 00428D4D push 0x00
    Push(c, 0x0u);  // 00428D4F push 0x00
    Push(c, 0x0u);  // 00428D51 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00428D59);  // 00428D53 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00428D59 add esp, 0x18
    Push(c, 0x7F5FF4u);  // 00428D5C push 0x7F5FF4
    c.ecx = c.esp + 0x14u;  // 00428D61 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00428D6A);  // 00428D65 call 0x0011EB50
    Push(c, c.ecx);  // 00428D6A push ecx
    c.eax = c.esp + 0x14u;  // 00428D6B lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00428D6F mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00428D71 mov [esp+0x20], esp
    Push(c, c.eax);  // 00428D75 push eax
    W8(c.esp + 0x30u, uint8_t(0x6u));  // 00428D76 mov byte ptr [esp+0x30], 0x06
    CallAt(c, 0x0011D5E0, 0x00428D80);  // 00428D7B call 0x0011D5E0
    Push(c, c.esi);  // 00428D80 push esi
    CallAt(c, R32(0x922D2Cu), 0x00428D87);  // 00428D81 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 00428D87 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00428D8A lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00428D8E mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00428D97);  // 00428D92 call 0x0011D640
    c.ecx = R32(0x921CBCu);  // 00428D97 mov ecx, [0x00921CBC]
    W32(c.ecx + 0x85Cu, c.esi);  // 00428D9D mov [ecx+0x85C], esi
    Push(c, 0x7F5FD8u);  // 00428DA3 push 0x7F5FD8
    c.ecx = c.esp + 0x14u;  // 00428DA8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00428DB1);  // 00428DAC call 0x0011EB50
    Push(c, 0x0u);  // 00428DB1 push 0x00
    c.edx = c.esp + 0x14u;  // 00428DB3 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00428DB7 push edx
    Push(c, c.esi);  // 00428DB8 push esi
    W8(c.esp + 0x34u, uint8_t(0x7u));  // 00428DB9 mov byte ptr [esp+0x34], 0x07
    CallAt(c, R32(0x922548u), 0x00428DC4);  // 00428DBE call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00428DC4 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00428DC7 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00428DCB mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00428DD4);  // 00428DCF call 0x0011D640
    Push(c, 0x0u);  // 00428DD4 push 0x00
    Push(c, c.esi);  // 00428DD6 push esi
    CallAt(c, R32(0x92254Cu), 0x00428DDD);  // 00428DD7 call [0x0092254C]
    c.esp = c.esp + 0x8u;  // 00428DDD add esp, 0x08
    Push(c, 0x7F602Cu);  // 00428DE0 push 0x7F602C
    c.ecx = c.esp + 0x14u;  // 00428DE5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00428DEE);  // 00428DE9 call 0x0011EB50
    Push(c, 0x0u);  // 00428DEE push 0x00
    Push(c, 0x0u);  // 00428DF0 push 0x00
    Push(c, 0x0u);  // 00428DF2 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00428DF4 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00428DF8 push 0xD786B4C
    Push(c, c.eax);  // 00428DFD push eax
    W8(c.esp + 0x3Cu, uint8_t(0x8u));  // 00428DFE mov byte ptr [esp+0x3C], 0x08
    CallAt(c, R32(0x9221C4u), 0x00428E09);  // 00428E03 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00428E09 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00428E0C lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00428E10 mov esi, eax
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00428E12 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00428E1B);  // 00428E16 call 0x0011D640
    Push(c, 0x42000000u);  // 00428E1B push 0x42000000
    Push(c, c.esi);  // 00428E20 push esi
    CallAt(c, R32(0x922DF4u), 0x00428E27);  // 00428E21 call [0x00922DF4]
    Push(c, 0x3F000000u);  // 00428E27 push 0x3F000000
    Push(c, c.esi);  // 00428E2C push esi
    CallAt(c, R32(0x922C5Cu), 0x00428E33);  // 00428E2D call [0x00922C5C]
    c.esp = c.esp + 0x10u;  // 00428E33 add esp, 0x10
    Push(c, 0x7F602Cu);  // 00428E36 push 0x7F602C
    c.ecx = c.esp + 0x14u;  // 00428E3B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00428E44);  // 00428E3F call 0x0011EB50
    Push(c, c.ecx);  // 00428E44 push ecx
    c.edx = c.esp + 0x14u;  // 00428E45 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00428E49 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00428E4B mov [esp+0x20], esp
    Push(c, c.edx);  // 00428E4F push edx
    W8(c.esp + 0x30u, uint8_t(0x9u));  // 00428E50 mov byte ptr [esp+0x30], 0x09
    CallAt(c, 0x0011D5E0, 0x00428E5A);  // 00428E55 call 0x0011D5E0
    Push(c, c.esi);  // 00428E5A push esi
    CallAt(c, R32(0x922C44u), 0x00428E61);  // 00428E5B call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00428E61 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00428E64 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00428E68 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00428E71);  // 00428E6C call 0x0011D640
    Push(c, 0x7F602Cu);  // 00428E71 push 0x7F602C
    Push(c, c.esi);  // 00428E76 push esi
    CallAt(c, 0x0011DB20, 0x00428E7C);  // 00428E77 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00428E7C add esp, 0x04
    if (c.eax == 0) {  // 00428E81 jnz 0x00428E88
        c.eax = 0x922E94u;  // 00428E83 mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 00428E88 push 0x555635D6
    c.ecx = c.eax;  // 00428E8D mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00428E94);  // 00428E8F call 0x00458DA0
    c.ecx = c.eax;  // 00428E94 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00428E9B);  // 00428E96 call 0x0011DD20
    Push(c, c.ebx);  // 00428E9B push ebx
    Push(c, c.esi);  // 00428E9C push esi
    CallAt(c, R32(0x922D24u), 0x00428EA3);  // 00428E9D call [0x00922D24]
    Push(c, 0x4B095440u);  // 00428EA3 push 0x4B095440
    Push(c, c.esi);  // 00428EA8 push esi
    CallAt(c, R32(0x922C8Cu), 0x00428EAF);  // 00428EA9 call [0x00922C8C]
    Push(c, 0x1Cu);  // 00428EAF push 0x1C
    CallAt(c, R32(0x922928u), 0x00428EB7);  // 00428EB1 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 00428EB7 add esp, 0x14
    if (c.eax != 0) {  // 00428EBC jz 0x00428EF0
        W32(c.eax, 0x7F49F8u);  // 00428EBE mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, c.edi);  // 00428EC4 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00428EC7 mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 00428ECA mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 00428ED0 mov [eax+0x0C], ecx
        c.edx = R32(0x922EA4u);  // 00428ED3 mov edx, [0x00922EA4]
        W32(c.eax + 0x10u, c.edx);  // 00428ED9 mov [eax+0x10], edx
        c.ecx = R32(0x922EBCu);  // 00428EDC mov ecx, [0x00922EBC]
        W32(c.eax + 0x14u, c.ecx);  // 00428EE2 mov [eax+0x14], ecx
        c.edx = R32(0x922EBCu);  // 00428EE5 mov edx, [0x00922EBC]
        W32(c.eax + 0x18u, c.edx);  // 00428EEB mov [eax+0x18], edx
        goto loc_00428EF2;  // 00428EEE jmp 0x00428EF2
    }
    c.eax = 0u;  // 00428EF0 xor eax, eax
loc_00428EF2:
    Push(c, 0x0u);  // 00428EF2 push 0x00
    Push(c, c.eax);  // 00428EF4 push eax
    Push(c, c.esi);  // 00428EF5 push esi
    Push(c, 0x0u);  // 00428EF6 push 0x00
    Push(c, 0x0u);  // 00428EF8 push 0x00
    Push(c, 0x0u);  // 00428EFA push 0x00
    CallAt(c, R32(0x92216Cu), 0x00428F02);  // 00428EFC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00428F02 add esp, 0x18
    Push(c, 0x7F5FC8u);  // 00428F05 push 0x7F5FC8
    c.ecx = c.esp + 0x14u;  // 00428F0A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00428F13);  // 00428F0E call 0x0011EB50
    Push(c, c.ecx);  // 00428F13 push ecx
    c.eax = c.esp + 0x14u;  // 00428F14 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00428F18 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00428F1A mov [esp+0x20], esp
    Push(c, c.eax);  // 00428F1E push eax
    W8(c.esp + 0x30u, uint8_t(0xAu));  // 00428F1F mov byte ptr [esp+0x30], 0x0A
    CallAt(c, 0x0011D5E0, 0x00428F29);  // 00428F24 call 0x0011D5E0
    Push(c, c.esi);  // 00428F29 push esi
    CallAt(c, R32(0x922D2Cu), 0x00428F30);  // 00428F2A call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 00428F30 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00428F33 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00428F37 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00428F40);  // 00428F3B call 0x0011D640
    c.ecx = R32(0x921CBCu);  // 00428F40 mov ecx, [0x00921CBC]
    W32(c.ecx + 0x848u, c.esi);  // 00428F46 mov [ecx+0x848], esi
    Push(c, 0x7F6024u);  // 00428F4C push 0x7F6024
    c.ecx = c.esp + 0x14u;  // 00428F51 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00428F5A);  // 00428F55 call 0x0011EB50
    Push(c, 0x0u);  // 00428F5A push 0x00
    Push(c, 0x0u);  // 00428F5C push 0x00
    Push(c, 0x0u);  // 00428F5E push 0x00
    c.edx = c.esp + 0x1Cu;  // 00428F60 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00428F64 push 0xD786B4C
    Push(c, c.edx);  // 00428F69 push edx
    W8(c.esp + 0x3Cu, uint8_t(0xBu));  // 00428F6A mov byte ptr [esp+0x3C], 0x0B
    CallAt(c, R32(0x9221C4u), 0x00428F75);  // 00428F6F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00428F75 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00428F78 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00428F7C mov esi, eax
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00428F7E mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00428F87);  // 00428F82 call 0x0011D640
    Push(c, 0x42000000u);  // 00428F87 push 0x42000000
    Push(c, c.esi);  // 00428F8C push esi
    CallAt(c, R32(0x922DF4u), 0x00428F93);  // 00428F8D call [0x00922DF4]
    Push(c, 0x3F000000u);  // 00428F93 push 0x3F000000
    Push(c, c.esi);  // 00428F98 push esi
    CallAt(c, R32(0x922C5Cu), 0x00428F9F);  // 00428F99 call [0x00922C5C]
    c.esp = c.esp + 0x10u;  // 00428F9F add esp, 0x10
    Push(c, 0x7F6024u);  // 00428FA2 push 0x7F6024
    c.ecx = c.esp + 0x14u;  // 00428FA7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00428FB0);  // 00428FAB call 0x0011EB50
    Push(c, c.ecx);  // 00428FB0 push ecx
    c.eax = c.esp + 0x14u;  // 00428FB1 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00428FB5 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00428FB7 mov [esp+0x20], esp
    Push(c, c.eax);  // 00428FBB push eax
    W8(c.esp + 0x30u, uint8_t(0xCu));  // 00428FBC mov byte ptr [esp+0x30], 0x0C
    CallAt(c, 0x0011D5E0, 0x00428FC6);  // 00428FC1 call 0x0011D5E0
    Push(c, c.esi);  // 00428FC6 push esi
    CallAt(c, R32(0x922C44u), 0x00428FCD);  // 00428FC7 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00428FCD add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00428FD0 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00428FD4 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00428FDD);  // 00428FD8 call 0x0011D640
    Push(c, 0x7F6024u);  // 00428FDD push 0x7F6024
    Push(c, c.esi);  // 00428FE2 push esi
    CallAt(c, 0x0011DB20, 0x00428FE8);  // 00428FE3 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00428FE8 add esp, 0x04
    if (c.eax == 0) {  // 00428FED jnz 0x00428FF4
        c.eax = 0x922E94u;  // 00428FEF mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 00428FF4 push 0x555635D6
    c.ecx = c.eax;  // 00428FF9 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00429000);  // 00428FFB call 0x00458DA0
    c.ecx = c.eax;  // 00429000 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00429007);  // 00429002 call 0x0011DD20
    Push(c, c.ebx);  // 00429007 push ebx
    Push(c, c.esi);  // 00429008 push esi
    CallAt(c, R32(0x922D24u), 0x0042900F);  // 00429009 call [0x00922D24]
    Push(c, 0x4B095440u);  // 0042900F push 0x4B095440
    Push(c, c.esi);  // 00429014 push esi
    CallAt(c, R32(0x922C8Cu), 0x0042901B);  // 00429015 call [0x00922C8C]
    Push(c, 0x1Cu);  // 0042901B push 0x1C
    CallAt(c, R32(0x922928u), 0x00429023);  // 0042901D call [0x00922928]
    c.esp = c.esp + 0x14u;  // 00429023 add esp, 0x14
    if (c.eax != 0) {  // 00429028 jz 0x0042905C
        W32(c.eax, 0x7F49F8u);  // 0042902A mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, c.edi);  // 00429030 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00429033 mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 00429036 mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 0042903C mov [eax+0x0C], ecx
        c.edx = R32(0x922EA4u);  // 0042903F mov edx, [0x00922EA4]
        W32(c.eax + 0x10u, c.edx);  // 00429045 mov [eax+0x10], edx
        c.ecx = R32(0x922EBCu);  // 00429048 mov ecx, [0x00922EBC]
        W32(c.eax + 0x14u, c.ecx);  // 0042904E mov [eax+0x14], ecx
        c.edx = R32(0x922EBCu);  // 00429051 mov edx, [0x00922EBC]
        W32(c.eax + 0x18u, c.edx);  // 00429057 mov [eax+0x18], edx
        goto loc_0042905E;  // 0042905A jmp 0x0042905E
    }
    c.eax = 0u;  // 0042905C xor eax, eax
loc_0042905E:
    Push(c, 0x0u);  // 0042905E push 0x00
    Push(c, c.eax);  // 00429060 push eax
    Push(c, c.esi);  // 00429061 push esi
    Push(c, 0x0u);  // 00429062 push 0x00
    Push(c, 0x0u);  // 00429064 push 0x00
    Push(c, 0x0u);  // 00429066 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0042906E);  // 00429068 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0042906E add esp, 0x18
    Push(c, 0x7F5FBCu);  // 00429071 push 0x7F5FBC
    c.ecx = c.esp + 0x14u;  // 00429076 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0042907F);  // 0042907A call 0x0011EB50
    Push(c, c.ecx);  // 0042907F push ecx
    c.eax = c.esp + 0x14u;  // 00429080 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00429084 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00429086 mov [esp+0x20], esp
    Push(c, c.eax);  // 0042908A push eax
    W8(c.esp + 0x30u, uint8_t(0xDu));  // 0042908B mov byte ptr [esp+0x30], 0x0D
    CallAt(c, 0x0011D5E0, 0x00429095);  // 00429090 call 0x0011D5E0
    Push(c, c.esi);  // 00429095 push esi
    CallAt(c, R32(0x922D2Cu), 0x0042909C);  // 00429096 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 0042909C add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0042909F lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 004290A3 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x004290AC);  // 004290A7 call 0x0011D640
    c.ecx = R32(0x921CBCu);  // 004290AC mov ecx, [0x00921CBC]
    W32(c.ecx + 0x840u, c.esi);  // 004290B2 mov [ecx+0x840], esi
    c.edx = R32(0x921CBCu);  // 004290B8 mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x844u);  // 004290BE mov eax, [edx+0x844]
    if (c.eax != 0) goto loc_004292DE;  // 004290C6 jnz 0x004292DE
    Push(c, 0x7F5FB4u);  // 004290CC push 0x7F5FB4
    c.ecx = c.esp + 0x14u;  // 004290D1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004290DA);  // 004290D5 call 0x0011EB50
    Push(c, 0x0u);  // 004290DA push 0x00
    Push(c, 0x0u);  // 004290DC push 0x00
    Push(c, 0x0u);  // 004290DE push 0x00
    c.eax = c.esp + 0x1Cu;  // 004290E0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004290E4 push 0xD786B4C
    Push(c, c.eax);  // 004290E9 push eax
    W8(c.esp + 0x3Cu, uint8_t(0xEu));  // 004290EA mov byte ptr [esp+0x3C], 0x0E
    CallAt(c, R32(0x9221C4u), 0x004290F5);  // 004290EF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004290F5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004290F8 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004290FC mov esi, eax
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 004290FE mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00429107);  // 00429102 call 0x0011D640
    Push(c, 0x42000000u);  // 00429107 push 0x42000000
    Push(c, c.esi);  // 0042910C push esi
    CallAt(c, R32(0x922DF4u), 0x00429113);  // 0042910D call [0x00922DF4]
    Push(c, 0x3F000000u);  // 00429113 push 0x3F000000
    Push(c, c.esi);  // 00429118 push esi
    CallAt(c, R32(0x922C5Cu), 0x0042911F);  // 00429119 call [0x00922C5C]
    c.esp = c.esp + 0x10u;  // 0042911F add esp, 0x10
    Push(c, 0x7F5FB4u);  // 00429122 push 0x7F5FB4
    c.ecx = c.esp + 0x14u;  // 00429127 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00429130);  // 0042912B call 0x0011EB50
    Push(c, c.ecx);  // 00429130 push ecx
    c.edx = c.esp + 0x14u;  // 00429131 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00429135 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00429137 mov [esp+0x20], esp
    Push(c, c.edx);  // 0042913B push edx
    W8(c.esp + 0x30u, uint8_t(0xFu));  // 0042913C mov byte ptr [esp+0x30], 0x0F
    CallAt(c, 0x0011D5E0, 0x00429146);  // 00429141 call 0x0011D5E0
    Push(c, c.esi);  // 00429146 push esi
    CallAt(c, R32(0x922C44u), 0x0042914D);  // 00429147 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0042914D add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00429150 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00429154 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0042915D);  // 00429158 call 0x0011D640
    Push(c, 0x7F5FB4u);  // 0042915D push 0x7F5FB4
    Push(c, c.esi);  // 00429162 push esi
    CallAt(c, 0x0011DB20, 0x00429168);  // 00429163 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00429168 add esp, 0x04
    if (c.eax == 0) {  // 0042916D jnz 0x00429174
        c.eax = 0x922E94u;  // 0042916F mov eax, 0x922E94
    }
    Push(c, 0x555635D6u);  // 00429174 push 0x555635D6
    c.ecx = c.eax;  // 00429179 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00429180);  // 0042917B call 0x00458DA0
    c.ecx = c.eax;  // 00429180 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00429187);  // 00429182 call 0x0011DD20
    Push(c, c.ebx);  // 00429187 push ebx
    Push(c, c.esi);  // 00429188 push esi
    CallAt(c, R32(0x922D24u), 0x0042918F);  // 00429189 call [0x00922D24]
    Push(c, 0x4B095440u);  // 0042918F push 0x4B095440
    Push(c, c.esi);  // 00429194 push esi
    CallAt(c, R32(0x922C8Cu), 0x0042919B);  // 00429195 call [0x00922C8C]
    Push(c, 0x1Cu);  // 0042919B push 0x1C
    CallAt(c, R32(0x922928u), 0x004291A3);  // 0042919D call [0x00922928]
    c.esp = c.esp + 0x14u;  // 004291A3 add esp, 0x14
    if (c.eax != 0) {  // 004291A8 jz 0x004291DC
        W32(c.eax, 0x7F49F8u);  // 004291AA mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, c.edi);  // 004291B0 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 004291B3 mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 004291B6 mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 004291BC mov [eax+0x0C], ecx
        c.edx = R32(0x922EA4u);  // 004291BF mov edx, [0x00922EA4]
        W32(c.eax + 0x10u, c.edx);  // 004291C5 mov [eax+0x10], edx
        c.ecx = R32(0x922EBCu);  // 004291C8 mov ecx, [0x00922EBC]
        W32(c.eax + 0x14u, c.ecx);  // 004291CE mov [eax+0x14], ecx
        c.edx = R32(0x922EBCu);  // 004291D1 mov edx, [0x00922EBC]
        W32(c.eax + 0x18u, c.edx);  // 004291D7 mov [eax+0x18], edx
        goto loc_004291DE;  // 004291DA jmp 0x004291DE
    }
    c.eax = 0u;  // 004291DC xor eax, eax
loc_004291DE:
    Push(c, 0x0u);  // 004291DE push 0x00
    Push(c, c.eax);  // 004291E0 push eax
    Push(c, c.esi);  // 004291E1 push esi
    Push(c, 0x0u);  // 004291E2 push 0x00
    Push(c, 0x0u);  // 004291E4 push 0x00
    Push(c, 0x0u);  // 004291E6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004291EE);  // 004291E8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004291EE add esp, 0x18
    Push(c, 0x7F5FA8u);  // 004291F1 push 0x7F5FA8
    c.ecx = c.esp + 0x14u;  // 004291F6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004291FF);  // 004291FA call 0x0011EB50
    Push(c, c.ecx);  // 004291FF push ecx
    c.eax = c.esp + 0x14u;  // 00429200 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00429204 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00429206 mov [esp+0x20], esp
    Push(c, c.eax);  // 0042920A push eax
    W8(c.esp + 0x30u, uint8_t(0x10u));  // 0042920B mov byte ptr [esp+0x30], 0x10
    CallAt(c, 0x0011D5E0, 0x00429215);  // 00429210 call 0x0011D5E0
    Push(c, c.esi);  // 00429215 push esi
    CallAt(c, R32(0x922D2Cu), 0x0042921C);  // 00429216 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 0042921C add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0042921F lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00429223 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0042922C);  // 00429227 call 0x0011D640
    Push(c, c.esi);  // 0042922C push esi
    CallAt(c, 0x0011DB20, 0x00429232);  // 0042922D call 0x0011DB20
    c.edi = c.eax;  // 00429232 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00429234 add esp, 0x04
    if (c.edi == 0) {  // 00429239 jnz 0x00429240
        c.edi = 0x922E94u;  // 0042923B mov edi, 0x922E94
    }
    Push(c, 0xA58909FBu);  // 00429240 push 0xA58909FB
    c.ecx = c.edi;  // 00429245 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0042924C);  // 00429247 call 0x0011DB70
    if (c.eax == 0) {  // 0042924E jnz 0x00429262
        c.eax = R32(0x922EC0u);  // 00429250 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00429255 push eax
        Push(c, 0xA58909FBu);  // 00429256 push 0xA58909FB
        c.ecx = c.edi;  // 0042925B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00429262);  // 0042925D call 0x0011EA10
    }
    Push(c, c.esi);  // 00429262 push esi
    W32(c.eax, 0x0u);  // 00429263 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x0042926E);  // 00429269 call 0x0011DB20
    c.edi = c.eax;  // 0042926E mov edi, eax
    c.esp = c.esp + 0x4u;  // 00429270 add esp, 0x04
    if (c.edi == 0) {  // 00429275 jnz 0x0042927C
        c.edi = 0x922E94u;  // 00429277 mov edi, 0x922E94
    }
    Push(c, 0x5D927CA7u);  // 0042927C push 0x5D927CA7
    c.ecx = c.edi;  // 00429281 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00429288);  // 00429283 call 0x0011DB70
    if (c.eax == 0) {  // 0042928A jnz 0x0042929E
        c.eax = R32(0x922EC0u);  // 0042928C mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00429291 push eax
        Push(c, 0x5D927CA7u);  // 00429292 push 0x5D927CA7
        c.ecx = c.edi;  // 00429297 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0042929E);  // 00429299 call 0x0011EA10
    }
    W32(c.eax, 0x0u);  // 0042929E mov dword ptr [eax], 0x00
    c.ecx = R32(0x921CBCu);  // 004292A4 mov ecx, [0x00921CBC]
    Push(c, c.ecx);  // 004292AA push ecx
    c.eax = c.esp;  // 004292AB mov eax, esp
    W32(c.ecx + 0x88Cu, c.esi);  // 004292AD mov [ecx+0x88C], esi
    W32(c.esp + 0x20u, c.esp);  // 004292B3 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004292B7 mov [eax], esi
    CallAt(c, 0x001951F0, 0x004292BE);  // 004292B9 call 0x001951F0
    W32(c.eax, 0x0u);  // 004292BE mov dword ptr [eax], 0x00
    c.esp = c.esp + 0x4u;  // 004292C4 add esp, 0x04
    c.eax = 0x36B1A5u;  // 004292C7 mov eax, 0x36B1A5
    Push(c, c.eax);  // 004292CC push eax
    Push(c, c.ecx);  // 004292CD push ecx
    c.eax = c.esp;  // 004292CE mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004292D0 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004292D4 mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x004292DB);  // 004292D6 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 004292DB add esp, 0x08
loc_004292DE:
    c.ecx = c.esp + 0x14u;  // 004292DE lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 004292E2 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004292EF);  // 004292EA call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 004292EF mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 004292F3 pop edi
    c.esi = Pop(c);  // 004292F4 pop esi
    c.ebp = Pop(c);  // 004292F5 pop ebp
    W32(c.fs_base, c.ecx);  // 004292F6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004292FD pop ebx
    c.esp = c.esp + 0x1Cu;  // 004292FE add esp, 0x1C
    return Ret(c);  // 00429301 ret
}

// BroLvl_prologue_StukaFlyby_Wait_429E70 (00429E70): the texts Stuka, stuka_prologue, noturrets, script_model, stuka_leftwing_prologue, Stuka_FlyBy_1, Stuka_FlyBy_2, script_origin, plane_fire_trail; calls ScriptString_FromText, ScriptString_Release, ScrField_vehicletype, ScriptString_SetText, ScriptString_Copy, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_FromRep, Anim_HasFloat_807116C4, Anim_GetFloat_807116C4, Scr_StartThread_ent_str_f_PROLOGUE, Scr_Wait, Scr_WaitFrames, Scr_WaitTill; the script interface's 0x9222FC, 0x922C2C, 0x922928, 0x92216C, 0x922B20, 0x9222F0, 0x9224FC, 0x922548, 0x922B94, 0x92287C, 0x922568, 0x92222C, 0x922564, 0x922880, 0x9221DC, 0x922170, 0x9221F4, 0x922540; an SEH frame
void BroLvl_prologue_StukaFlyby_Wait_429E70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00429E70 push 0xFFFFFFFF
    Push(c, 0x33BB34u);  // 00429E72 push 0x33BB34
    c.eax = R32(c.fs_base);  // 00429E77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00429E7D push eax
    W32(c.fs_base, c.esp);  // 00429E7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00429E85 sub esp, 0x38
    Push(c, c.ebx);  // 00429E88 push ebx
    Push(c, c.ebp);  // 00429E89 push ebp
    Push(c, c.esi);  // 00429E8A push esi
    Push(c, c.edi);  // 00429E8B push edi
    Push(c, 0x7F60D0u);  // 00429E8C push 0x7F60D0
    c.ecx = c.esp + 0x24u;  // 00429E91 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00429E9A);  // 00429E95 call 0x0011EB50
    c.ebx = 0u;  // 00429E9A xor ebx, ebx
    Push(c, 0x7F60D0u);  // 00429E9C push 0x7F60D0
    c.ecx = c.esp + 0x20u;  // 00429EA1 lea ecx, [esp+0x20]
    W32(c.esp + 0x54u, c.ebx);  // 00429EA5 mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x00429EAE);  // 00429EA9 call 0x0011EB50
    Push(c, 0x7F60C0u);  // 00429EAE push 0x7F60C0
    c.ecx = c.esp + 0x1Cu;  // 00429EB3 lea ecx, [esp+0x1C]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 00429EB7 mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011EB50, 0x00429EC1);  // 00429EBC call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00429EC1 xorps xmm0, xmm0
    Push(c, c.ebx);  // 00429EC4 push ebx
    c.eax = c.esp + 0x28u;  // 00429EC5 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00429EC9 push eax
    c.ecx = c.esp + 0x38u;  // 00429ECA lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00429ECE push ecx
    c.edx = c.esp + 0x2Cu;  // 00429ECF lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00429ED3 push edx
    c.eax = c.esp + 0x2Cu;  // 00429ED4 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00429ED8 push eax
    c.ecx = c.esp + 0x2Cu;  // 00429ED9 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00429EDD push ecx
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 00429EDE mov byte ptr [esp+0x68], 0x02
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00429EE3 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00429EE9 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00429EEF movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00429EF5 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00429EFB movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00429F01 movss [esp+0x50], xmm0
    CallAt(c, R32(0x9222FCu), 0x00429F0D);  // 00429F07 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 00429F0D add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 00429F10 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00429F14 mov esi, eax
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 00429F16 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x00429F20);  // 00429F1B call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00429F20 lea ecx, [esp+0x1C]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00429F24 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x00429F2D);  // 00429F28 call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00429F2D or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x20u;  // 00429F30 lea ecx, [esp+0x20]
    W32(c.esp + 0x50u, c.ebp);  // 00429F34 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x00429F3D);  // 00429F38 call 0x0011D640
    Push(c, 0x7F60D0u);  // 00429F3D push 0x7F60D0
    Push(c, c.ecx);  // 00429F42 push ecx
    c.eax = c.esp;  // 00429F43 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00429F45 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 00429F49 mov [eax], esi
    CallAt(c, 0x0018EC80, 0x00429F50);  // 00429F4B call 0x0018EC80
    c.esp = c.esp + 0x4u;  // 00429F50 add esp, 0x04
    c.ecx = c.eax;  // 00429F53 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00429F5A);  // 00429F55 call 0x0011DD20
    Push(c, 0x7F60B4u);  // 00429F5A push 0x7F60B4
    c.ecx = c.esp + 0x24u;  // 00429F5F lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00429F68);  // 00429F63 call 0x0011EB50
    Push(c, c.ecx);  // 00429F68 push ecx
    c.edx = c.esp + 0x24u;  // 00429F69 lea edx, [esp+0x24]
    c.ecx = c.esp;  // 00429F6D mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00429F6F mov [esp+0x20], esp
    c.edi = 0x3u;  // 00429F73 mov edi, 0x03
    Push(c, c.edx);  // 00429F78 push edx
    W32(c.esp + 0x58u, c.edi);  // 00429F79 mov [esp+0x58], edi
    CallAt(c, 0x0011D5E0, 0x00429F82);  // 00429F7D call 0x0011D5E0
    Push(c, c.esi);  // 00429F82 push esi
    CallAt(c, R32(0x922C2Cu), 0x00429F89);  // 00429F83 call [0x00922C2C]
    c.esp = c.esp + 0x8u;  // 00429F89 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 00429F8C lea ecx, [esp+0x20]
    W32(c.esp + 0x50u, c.ebp);  // 00429F90 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x00429F99);  // 00429F94 call 0x0011D640
    Push(c, 0x18u);  // 00429F99 push 0x18
    CallAt(c, R32(0x922928u), 0x00429FA1);  // 00429F9B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00429FA1 add esp, 0x04
    if (c.eax != c.ebx) {  // 00429FA6 jz 0x00429FC9
        W32(c.eax, 0x7F4AC4u);  // 00429FA8 mov dword ptr [eax], 0x7F4AC4
        W32(c.eax + 0x4u, 0x1529C0u);  // 00429FAE mov dword ptr [eax+0x04], 0x1529C0
        W32(c.eax + 0x8u, c.esi);  // 00429FB5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00429FB8 mov [eax+0x0C], edi
        c.ecx = R32(0x922EBCu);  // 00429FBB mov ecx, [0x00922EBC]
        W32(c.eax + 0x10u, c.ecx);  // 00429FC1 mov [eax+0x10], ecx
        W8(c.eax + 0x14u, uint8_t((c.ebx & 0xFF)));  // 00429FC4 mov byte ptr [eax+0x14], bl
        goto loc_00429FCB;  // 00429FC7 jmp 0x00429FCB
    }
    c.eax = 0u;  // 00429FC9 xor eax, eax
loc_00429FCB:
    Push(c, c.ebx);  // 00429FCB push ebx
    Push(c, c.eax);  // 00429FCC push eax
    Push(c, c.esi);  // 00429FCD push esi
    Push(c, c.ebx);  // 00429FCE push ebx
    Push(c, c.ebx);  // 00429FCF push ebx
    Push(c, c.ebx);  // 00429FD0 push ebx
    CallAt(c, R32(0x92216Cu), 0x00429FD7);  // 00429FD1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00429FD7 add esp, 0x18
    Push(c, 0x83AB98u);  // 00429FDA push 0x83AB98
    c.ecx = c.esp + 0x24u;  // 00429FDF lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00429FE8);  // 00429FE3 call 0x0011EB50
    c.edx = c.esp + 0x24u;  // 00429FE8 lea edx, [esp+0x24]
    Push(c, c.esi);  // 00429FEC push esi
    Push(c, c.edx);  // 00429FED push edx
    W32(c.esp + 0x58u, 0x4u);  // 00429FEE mov dword ptr [esp+0x58], 0x04
    CallAt(c, R32(0x922B20u), 0x00429FFC);  // 00429FF6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00429FFC mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 00429FFE mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0042A002 mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 0042A005 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0042A009 mov eax, [eax+0x08]
    Push(c, c.ebx);  // 0042A00C push ebx
    c.ecx = c.esp + 0x3Cu;  // 0042A00D lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0042A011 push ecx
    c.edx = c.esp + 0x30u;  // 0042A012 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0042A016 push edx
    W32(c.esp + 0x4Cu, c.eax);  // 0042A017 mov [esp+0x4C], eax
    CallAt(c, R32(0x9222F0u), 0x0042A021);  // 0042A01B call [0x009222F0]
    Push(c, c.esi);  // 0042A021 push esi
    c.ebp = c.eax;  // 0042A022 mov ebp, eax
    CallAt(c, 0x0011DB20, 0x0042A029);  // 0042A024 call 0x0011DB20
    c.edi = c.eax;  // 0042A029 mov edi, eax
    c.esp = c.esp + 0x18u;  // 0042A02B add esp, 0x18
    if (c.edi == c.ebx) {  // 0042A030 jnz 0x0042A037
        c.edi = 0x922E94u;  // 0042A032 mov edi, 0x922E94
    }
    Push(c, 0x7C43E15u);  // 0042A037 push 0x7C43E15
    c.ecx = c.edi;  // 0042A03C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0042A043);  // 0042A03E call 0x0011DB70
    if (c.eax == c.ebx) {  // 0042A045 jnz 0x0042A054
        Push(c, c.ebx);  // 0042A047 push ebx
        Push(c, 0x7C43E15u);  // 0042A048 push 0x7C43E15
        c.ecx = c.edi;  // 0042A04D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0042A054);  // 0042A04F call 0x0011EA10
    }
    W32(c.eax, c.ebp);  // 0042A054 mov [eax], ebp
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0042A056 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x20u;  // 0042A059 lea ecx, [esp+0x20]
    W32(c.esp + 0x50u, c.ebp);  // 0042A05D mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x0042A066);  // 0042A061 call 0x0011D640
    Push(c, c.esi);  // 0042A066 push esi
    CallAt(c, 0x0011DB20, 0x0042A06C);  // 0042A067 call 0x0011DB20
    c.edi = c.eax;  // 0042A06C mov edi, eax
    c.esp = c.esp + 0x4u;  // 0042A06E add esp, 0x04
    if (c.edi == c.ebx) {  // 0042A073 jnz 0x0042A07A
        c.edi = 0x922E94u;  // 0042A075 mov edi, 0x922E94
    }
    Push(c, 0x7C43E15u);  // 0042A07A push 0x7C43E15
    c.ecx = c.edi;  // 0042A07F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0042A086);  // 0042A081 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0042A088 jnz 0x0042A097
        Push(c, c.ebx);  // 0042A08A push ebx
        Push(c, 0x7C43E15u);  // 0042A08B push 0x7C43E15
        c.ecx = c.edi;  // 0042A090 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0042A097);  // 0042A092 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0042A097 mov eax, [eax]
    Push(c, c.esi);  // 0042A099 push esi
    Push(c, c.eax);  // 0042A09A push eax
    CallAt(c, R32(0x9224FCu), 0x0042A0A1);  // 0042A09B call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 0042A0A1 add esp, 0x08
    Push(c, 0x7F609Cu);  // 0042A0A4 push 0x7F609C
    c.ecx = c.esp + 0x24u;  // 0042A0A9 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0042A0B2);  // 0042A0AD call 0x0011EB50
    Push(c, c.esi);  // 0042A0B2 push esi
    W32(c.esp + 0x54u, 0x5u);  // 0042A0B3 mov dword ptr [esp+0x54], 0x05
    CallAt(c, 0x0011DB20, 0x0042A0C0);  // 0042A0BB call 0x0011DB20
    c.edi = c.eax;  // 0042A0C0 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0042A0C2 add esp, 0x04
    if (c.edi == c.ebx) {  // 0042A0C7 jnz 0x0042A0CE
        c.edi = 0x922E94u;  // 0042A0C9 mov edi, 0x922E94
    }
    Push(c, 0x7C43E15u);  // 0042A0CE push 0x7C43E15
    c.ecx = c.edi;  // 0042A0D3 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0042A0DA);  // 0042A0D5 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0042A0DC jnz 0x0042A0EB
        Push(c, c.ebx);  // 0042A0DE push ebx
        Push(c, 0x7C43E15u);  // 0042A0DF push 0x7C43E15
        c.ecx = c.edi;  // 0042A0E4 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0042A0EB);  // 0042A0E6 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0042A0EB mov eax, [eax]
    Push(c, c.ebx);  // 0042A0ED push ebx
    c.ecx = c.esp + 0x24u;  // 0042A0EE lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0042A0F2 push ecx
    Push(c, c.eax);  // 0042A0F3 push eax
    CallAt(c, R32(0x922548u), 0x0042A0FA);  // 0042A0F4 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0042A0FA add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 0042A0FD lea ecx, [esp+0x20]
    W32(c.esp + 0x50u, c.ebp);  // 0042A101 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x0042A10A);  // 0042A105 call 0x0011D640
    Push(c, 0xF4240u);  // 0042A10A push 0xF4240
    Push(c, c.esi);  // 0042A10F push esi
    CallAt(c, R32(0x922B94u), 0x0042A116);  // 0042A110 call [0x00922B94]
    Push(c, 0x10u);  // 0042A116 push 0x10
    CallAt(c, R32(0x922928u), 0x0042A11E);  // 0042A118 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0042A11E add esp, 0x0C
    if (c.eax != c.ebx) {  // 0042A123 jz 0x0042A13E
        W32(c.eax, 0x7F4A1Cu);  // 0042A125 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x4263F0u);  // 0042A12B mov dword ptr [eax+0x04], 0x4263F0
        W32(c.eax + 0x8u, c.esi);  // 0042A132 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x186A0u);  // 0042A135 mov dword ptr [eax+0x0C], 0x186A0
        goto loc_0042A140;  // 0042A13C jmp 0x0042A140
    }
    c.eax = 0u;  // 0042A13E xor eax, eax
loc_0042A140:
    Push(c, c.ebx);  // 0042A140 push ebx
    Push(c, c.eax);  // 0042A141 push eax
    Push(c, c.esi);  // 0042A142 push esi
    Push(c, c.ebx);  // 0042A143 push ebx
    Push(c, c.ebx);  // 0042A144 push ebx
    Push(c, c.ebx);  // 0042A145 push ebx
    CallAt(c, R32(0x92216Cu), 0x0042A14C);  // 0042A146 call [0x0092216C]
    Push(c, c.esi);  // 0042A14C push esi
    CallAt(c, 0x0011DB20, 0x0042A152);  // 0042A14D call 0x0011DB20
    c.edi = c.eax;  // 0042A152 mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 0042A154 add esp, 0x1C
    if (c.edi == c.ebx) {  // 0042A159 jnz 0x0042A160
        c.edi = 0x922E94u;  // 0042A15B mov edi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 0042A160 push 0xFD2768EA
    c.ecx = c.edi;  // 0042A165 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0042A16C);  // 0042A167 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0042A16E jnz 0x0042A17D
        Push(c, c.ebp);  // 0042A170 push ebp
        Push(c, 0xFD2768EAu);  // 0042A171 push 0xFD2768EA
        c.ecx = c.edi;  // 0042A176 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0042A17D);  // 0042A178 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x5Cu);  // 0042A17D mov edx, [esp+0x5C]
    W32(c.eax, c.edx);  // 0042A181 mov [eax], edx
    c.eax = c.esp + 0x5Cu;  // 0042A183 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 0042A187 push eax
    Push(c, c.esi);  // 0042A188 push esi
    CallAt(c, R32(0x92287Cu), 0x0042A18F);  // 0042A189 call [0x0092287C]
    LoadSS(c, 0, R32(0x922EACu));  // 0042A18F movss xmm0, dword ptr [0x00922EAC]
    c.esp = c.esp + 0x8u;  // 0042A197 add esp, 0x08
    Push(c, c.ebx);  // 0042A19A push ebx
    c.ecx = c.esp + 0x18u;  // 0042A19B lea ecx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0042A19F movss [esp+0x1C], xmm0
    CallAt(c, 0x0011D5D0, 0x0042A1AA);  // 0042A1A5 call 0x0011D5D0
    Push(c, c.esi);  // 0042A1AA push esi
    W32(c.esp + 0x54u, 0x6u);  // 0042A1AB mov dword ptr [esp+0x54], 0x06
    CallAt(c, R32(0x922568u), 0x0042A1B9);  // 0042A1B3 call [0x00922568]
    Push(c, c.esi);  // 0042A1B9 push esi
    CallAt(c, 0x0011DB20, 0x0042A1BF);  // 0042A1BA call 0x0011DB20
    c.edi = c.eax;  // 0042A1BF mov edi, eax
    c.esp = c.esp + 0x8u;  // 0042A1C1 add esp, 0x08
    if (c.edi == c.ebx) {  // 0042A1C6 jnz 0x0042A1CD
        c.edi = 0x922E94u;  // 0042A1C8 mov edi, 0x922E94
    }
    Push(c, 0x7C43E15u);  // 0042A1CD push 0x7C43E15
    c.ecx = c.edi;  // 0042A1D2 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0042A1D9);  // 0042A1D4 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0042A1DB jnz 0x0042A1EA
        Push(c, c.ebx);  // 0042A1DD push ebx
        Push(c, 0x7C43E15u);  // 0042A1DE push 0x7C43E15
        c.ecx = c.edi;  // 0042A1E3 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0042A1EA);  // 0042A1E5 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0042A1EA mov eax, [eax]
    Push(c, c.eax);  // 0042A1EC push eax
    CallAt(c, R32(0x922568u), 0x0042A1F3);  // 0042A1ED call [0x00922568]
    c.ecx = R32(c.esp + 0x60u);  // 0042A1F3 mov ecx, [esp+0x60]
    Push(c, c.ecx);  // 0042A1F7 push ecx
    c.edx = c.esp + 0x1Bu;  // 0042A1F8 lea edx, [esp+0x1B]
    Push(c, c.edx);  // 0042A1FC push edx
    CallAt(c, 0x00198BF0, 0x0042A202);  // 0042A1FD call 0x00198BF0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0042A202 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 0042A204 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_0042A286;  // 0042A209 jz 0x0042A286
    c.eax = R32(c.esp + 0x5Cu);  // 0042A20B mov eax, [esp+0x5C]
    Push(c, c.eax);  // 0042A20F push eax
    c.ecx = c.esp + 0x17u;  // 0042A210 lea ecx, [esp+0x17]
    Push(c, c.ecx);  // 0042A214 push ecx
    CallAt(c, 0x00198BF0, 0x0042A21A);  // 0042A215 call 0x00198BF0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0042A21A mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0042A21C add esp, 0x08
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 0042A221 jz 0x0042A23B
        c.edx = R32(c.esp + 0x5Cu);  // 0042A223 mov edx, [esp+0x5C]
        Push(c, c.edx);  // 0042A227 push edx
        c.eax = c.esp + 0x24u;  // 0042A228 lea eax, [esp+0x24]
        Push(c, c.eax);  // 0042A22C push eax
        CallAt(c, 0x0018B540, 0x0042A232);  // 0042A22D call 0x0018B540
        c.ecx = R32(c.eax);  // 0042A232 mov ecx, [eax]
        c.esp = c.esp + 0x8u;  // 0042A234 add esp, 0x08
        W32(c.esp + 0x18u, c.ecx);  // 0042A237 mov [esp+0x18], ecx
    }
    Push(c, 0x64u);  // 0042A23B push 0x64
    CallAt(c, R32(0x92222Cu), 0x0042A243);  // 0042A23D call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0042A243 add esp, 0x04
    ua = c.eax; ub = 0x32u;
    c.ecx = c.esp + 0x14u;  // 0042A249 lea ecx, [esp+0x14]
    if (int32_t(ua) < int32_t(ub)) {  // 0042A24D jnl 0x0042A256
        Push(c, 0x7F4F38u);  // 0042A24F push 0x7F4F38
        goto loc_0042A25B;  // 0042A254 jmp 0x0042A25B
    }
    Push(c, 0x7F608Cu);  // 0042A256 push 0x7F608C
loc_0042A25B:
    CallAt(c, 0x0011DD20, 0x0042A260);  // 0042A25B call 0x0011DD20
    c.edx = c.esp + 0x18u;  // 0042A260 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0042A264 push edx
    c.eax = c.esp + 0x18u;  // 0042A265 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0042A269 push eax
    Push(c, c.ecx);  // 0042A26A push ecx
    c.eax = c.esp;  // 0042A26B mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0042A26D mov [esp+0x2C], esp
    Push(c, 0x4207B0u);  // 0042A271 push 0x4207B0
    Push(c, c.ebx);  // 0042A276 push ebx
    Push(c, c.ebx);  // 0042A277 push ebx
    Push(c, c.ebx);  // 0042A278 push ebx
    Push(c, c.ebx);  // 0042A279 push ebx
    W32(c.eax, c.esi);  // 0042A27A mov [eax], esi
    CallAt(c, 0x0045AC20, 0x0042A281);  // 0042A27C call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 0042A281 add esp, 0x20
    goto loc_0042A2D9;  // 0042A284 jmp 0x0042A2D9
loc_0042A286:
    Push(c, 0x64u);  // 0042A286 push 0x64
    CallAt(c, R32(0x92222Cu), 0x0042A28E);  // 0042A288 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0042A28E add esp, 0x04
    ua = c.eax; ub = 0x32u;
    c.ecx = c.esp + 0x14u;  // 0042A294 lea ecx, [esp+0x14]
    if (int32_t(ua) < int32_t(ub)) {  // 0042A298 jnl 0x0042A2A1
        Push(c, 0x7F4F38u);  // 0042A29A push 0x7F4F38
        goto loc_0042A2A6;  // 0042A29F jmp 0x0042A2A6
    }
    Push(c, 0x7F608Cu);  // 0042A2A1 push 0x7F608C
loc_0042A2A6:
    CallAt(c, 0x0011DD20, 0x0042A2AB);  // 0042A2A6 call 0x0011DD20
    c.ecx = c.esp + 0x18u;  // 0042A2AB lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0042A2AF push ecx
    c.edx = c.esp + 0x18u;  // 0042A2B0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0042A2B4 push edx
    Push(c, c.ecx);  // 0042A2B5 push ecx
    c.eax = c.esp;  // 0042A2B6 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0042A2B8 mov [esp+0x2C], esp
    Push(c, 0x4207B0u);  // 0042A2BC push 0x4207B0
    Push(c, c.ebx);  // 0042A2C1 push ebx
    Push(c, c.ebx);  // 0042A2C2 push ebx
    Push(c, c.ebx);  // 0042A2C3 push ebx
    Push(c, c.ebx);  // 0042A2C4 push ebx
    W32(c.eax, c.esi);  // 0042A2C5 mov [eax], esi
    CallAt(c, 0x0045AC20, 0x0042A2CC);  // 0042A2C7 call 0x0045AC20
    Push(c, 0x40800000u);  // 0042A2CC push 0x40800000
    CallAt(c, 0x0011E4F0, 0x0042A2D6);  // 0042A2D1 call 0x0011E4F0
    c.esp = c.esp + 0x24u;  // 0042A2D6 add esp, 0x24
loc_0042A2D9:
    Push(c, c.esi);  // 0042A2D9 push esi
    CallAt(c, R32(0x922564u), 0x0042A2E0);  // 0042A2DA call [0x00922564]
    Push(c, c.esi);  // 0042A2E0 push esi
    CallAt(c, 0x0011DB20, 0x0042A2E6);  // 0042A2E1 call 0x0011DB20
    c.edi = c.eax;  // 0042A2E6 mov edi, eax
    c.esp = c.esp + 0x8u;  // 0042A2E8 add esp, 0x08
    if (c.edi == c.ebx) {  // 0042A2ED jnz 0x0042A2F4
        c.edi = 0x922E94u;  // 0042A2EF mov edi, 0x922E94
    }
    Push(c, 0x7C43E15u);  // 0042A2F4 push 0x7C43E15
    c.ecx = c.edi;  // 0042A2F9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0042A300);  // 0042A2FB call 0x0011DB70
    if (c.eax == c.ebx) {  // 0042A302 jnz 0x0042A311
        Push(c, c.ebx);  // 0042A304 push ebx
        Push(c, 0x7C43E15u);  // 0042A305 push 0x7C43E15
        c.ecx = c.edi;  // 0042A30A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0042A311);  // 0042A30C call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0042A311 mov eax, [eax]
    Push(c, c.eax);  // 0042A313 push eax
    CallAt(c, R32(0x922564u), 0x0042A31A);  // 0042A314 call [0x00922564]
    Push(c, c.esi);  // 0042A31A push esi
    CallAt(c, R32(0x922880u), 0x0042A321);  // 0042A31B call [0x00922880]
    Push(c, 0x64u);  // 0042A321 push 0x64
    CallAt(c, R32(0x92222Cu), 0x0042A329);  // 0042A323 call [0x0092222C]
    c.esp = c.esp + 0xCu;  // 0042A329 add esp, 0x0C
    if (int32_t(c.eax) < int32_t(0x46u)) {  // 0042A32F jnl 0x0042A381
        Push(c, 0x10u);  // 0042A331 push 0x10
        CallAt(c, R32(0x922928u), 0x0042A339);  // 0042A333 call [0x00922928]
        c.esp = c.esp + 0x4u;  // 0042A339 add esp, 0x04
        if (c.eax != c.ebx) {  // 0042A33E jz 0x0042A36B
            Push(c, c.ebx);  // 0042A340 push ebx
            Push(c, c.eax);  // 0042A341 push eax
            Push(c, c.esi);  // 0042A342 push esi
            Push(c, c.ebx);  // 0042A343 push ebx
            W32(c.eax, 0x7F4A7Cu);  // 0042A344 mov dword ptr [eax], 0x7F4A7C
            W32(c.eax + 0x4u, 0x44B2C0u);  // 0042A34A mov dword ptr [eax+0x04], 0x44B2C0
            W32(c.eax + 0x8u, c.esi);  // 0042A351 mov [eax+0x08], esi
            Push(c, c.ebx);  // 0042A354 push ebx
            Push(c, c.ebx);  // 0042A355 push ebx
            W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 0042A356 mov byte ptr [eax+0x0C], bl
            W8(c.eax + 0xDu, uint8_t(0x1u));  // 0042A359 mov byte ptr [eax+0x0D], 0x01
            CallAt(c, R32(0x92216Cu), 0x0042A363);  // 0042A35D call [0x0092216C]
            c.esp = c.esp + 0x18u;  // 0042A363 add esp, 0x18
            goto loc_0042A4B0;  // 0042A366 jmp 0x0042A4B0
        }
        Push(c, c.ebx);  // 0042A36B push ebx
        c.eax = 0u;  // 0042A36C xor eax, eax
        Push(c, c.eax);  // 0042A36E push eax
        Push(c, c.esi);  // 0042A36F push esi
        Push(c, c.ebx);  // 0042A370 push ebx
        Push(c, c.ebx);  // 0042A371 push ebx
        Push(c, c.ebx);  // 0042A372 push ebx
        CallAt(c, R32(0x92216Cu), 0x0042A379);  // 0042A373 call [0x0092216C]
        c.esp = c.esp + 0x18u;  // 0042A379 add esp, 0x18
        goto loc_0042A4B0;  // 0042A37C jmp 0x0042A4B0
    }
    Push(c, c.ebx);  // 0042A381 push ebx
    CallAt(c, 0x0011E540, 0x0042A387);  // 0042A382 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0042A387 add esp, 0x04
    Push(c, 0x83AB88u);  // 0042A38A push 0x83AB88
    c.ecx = c.esp + 0x24u;  // 0042A38F lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0042A398);  // 0042A393 call 0x0011EB50
    c.eax = c.esp + 0x3Cu;  // 0042A398 lea eax, [esp+0x3C]
    Push(c, c.esi);  // 0042A39C push esi
    Push(c, c.eax);  // 0042A39D push eax
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 0042A39E mov byte ptr [esp+0x58], 0x07
    CallAt(c, R32(0x922B20u), 0x0042A3A9);  // 0042A3A3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0042A3A9 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0042A3AB mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0042A3AE mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 0042A3B1 mov [esp+0x2C], ecx
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 0042A3B5 movss xmm2, dword ptr [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 0042A3BB mov [esp+0x30], edx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 0042A3BF movss xmm1, dword ptr [esp+0x30]
    Push(c, c.ebx);  // 0042A3C5 push ebx
    c.ecx = c.esp + 0x3Cu;  // 0042A3C6 lea ecx, [esp+0x3C]
    W32(c.esp + 0x38u, c.eax);  // 0042A3CA mov [esp+0x38], eax
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 0042A3CE movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 0042A3D4 addss xmm0, [0x007E5BF0]
    Push(c, c.ecx);  // 0042A3DC push ecx
    c.edx = c.esp + 0x30u;  // 0042A3DD lea edx, [esp+0x30]
    Push(c, c.edx);  // 0042A3E1 push edx
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 0042A3E2 movss [esp+0x44], xmm2
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0042A3E8 movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0042A3EE movss [esp+0x4C], xmm0
    CallAt(c, R32(0x9222F0u), 0x0042A3FA);  // 0042A3F4 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0042A3FA add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 0042A3FD lea ecx, [esp+0x20]
    c.edi = c.eax;  // 0042A401 mov edi, eax
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 0042A403 mov byte ptr [esp+0x50], 0x06
    CallAt(c, 0x0011D640, 0x0042A40D);  // 0042A408 call 0x0011D640
    Push(c, c.esi);  // 0042A40D push esi
    Push(c, c.edi);  // 0042A40E push edi
    CallAt(c, R32(0x9224FCu), 0x0042A415);  // 0042A40F call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 0042A415 add esp, 0x08
    Push(c, 0x7F5E14u);  // 0042A418 push 0x7F5E14
    c.ecx = c.esp + 0x24u;  // 0042A41D lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0042A426);  // 0042A421 call 0x0011EB50
    Push(c, c.ebx);  // 0042A426 push ebx
    Push(c, c.ebx);  // 0042A427 push ebx
    Push(c, c.ebx);  // 0042A428 push ebx
    c.eax = c.esp + 0x2Cu;  // 0042A429 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0042A42D push eax
    Push(c, c.edi);  // 0042A42E push edi
    W8(c.esp + 0x64u, uint8_t(0x8u));  // 0042A42F mov byte ptr [esp+0x64], 0x08
    CallAt(c, R32(0x9221DCu), 0x0042A43A);  // 0042A434 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0042A43A add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 0042A43D lea ecx, [esp+0x20]
    c.ebp = c.eax;  // 0042A441 mov ebp, eax
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 0042A443 mov byte ptr [esp+0x50], 0x06
    CallAt(c, 0x0011D640, 0x0042A44D);  // 0042A448 call 0x0011D640
    Push(c, 0x10u);  // 0042A44D push 0x10
    CallAt(c, R32(0x922928u), 0x0042A455);  // 0042A44F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0042A455 add esp, 0x04
    if (c.eax != c.ebx) {  // 0042A45A jz 0x0042A472
        W32(c.eax, 0x7F4ADCu);  // 0042A45C mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x4269C0u);  // 0042A462 mov dword ptr [eax+0x04], 0x4269C0
        W32(c.eax + 0x8u, c.esi);  // 0042A469 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 0042A46C mov byte ptr [eax+0x0C], 0x01
        goto loc_0042A474;  // 0042A470 jmp 0x0042A474
    }
    c.eax = 0u;  // 0042A472 xor eax, eax
loc_0042A474:
    Push(c, c.eax);  // 0042A474 push eax
    Push(c, 0x485DE552u);  // 0042A475 push 0x485DE552
    Push(c, c.esi);  // 0042A47A push esi
    Push(c, c.esi);  // 0042A47B push esi
    Push(c, c.ebx);  // 0042A47C push ebx
    Push(c, c.ebx);  // 0042A47D push ebx
    Push(c, c.ebx);  // 0042A47E push ebx
    CallAt(c, R32(0x922170u), 0x0042A485);  // 0042A47F call [0x00922170]
    c.esp = c.esp + 0x1Cu;  // 0042A485 add esp, 0x1C
    c.eax = 0x485DE552u;  // 0042A488 mov eax, 0x485DE552
    Push(c, c.eax);  // 0042A48D push eax
    Push(c, c.ecx);  // 0042A48E push ecx
    c.eax = c.esp;  // 0042A48F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0042A491 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0042A495 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0042A49C);  // 0042A497 call 0x0011E570
    Push(c, c.ebp);  // 0042A49C push ebp
    CallAt(c, R32(0x9221F4u), 0x0042A4A3);  // 0042A49D call [0x009221F4]
    Push(c, c.edi);  // 0042A4A3 push edi
    CallAt(c, R32(0x922540u), 0x0042A4AA);  // 0042A4A4 call [0x00922540]
    c.esp = c.esp + 0x10u;  // 0042A4AA add esp, 0x10
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0042A4AD or ebp, 0xFFFFFFFF
loc_0042A4B0:
    c.ecx = c.esp + 0x14u;  // 0042A4B0 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.ebp);  // 0042A4B4 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x0042A4BD);  // 0042A4B8 call 0x0011D640
    c.ecx = R32(c.esp + 0x48u);  // 0042A4BD mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 0042A4C1 pop edi
    c.esi = Pop(c);  // 0042A4C2 pop esi
    c.ebp = Pop(c);  // 0042A4C3 pop ebp
    W32(c.fs_base, c.ecx);  // 0042A4C4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0042A4CB pop ebx
    c.esp = c.esp + 0x44u;  // 0042A4CC add esp, 0x44
    return Ret(c);  // 0042A4CF ret
}

// BroLvl_prologue_Event4Scene_WaitLoop_436A40 (00436A40): the texts black, 800, g_gravity, md_983, md_977, _spawner_gmi::Axis_Death, _spawner_gmi::Allies_Death, md_979, md_978, event6_axis_group1, default, Bip01 L Foot, Oran; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_GetArgStrings, DynArray_Resize, Scr_HashName, Mission_Call13BE00_Level, DynArray_Resize4_PROLOGUE, Scr_Free; the script interface's 0x92248C, 0x922A48, 0x922A50, 0x922A68, 0x9228EC, 0x922A78, 0x92290C, 0x92255C, 0x9222E4, 0x922540, 0x9221C4, 0x922588, 0x922214, 0x9221C0, 0x922B20, 0x922B90, 0x922558, 0x922A14, 0x922A18, 0x922A1C, 0x922A20, 0x922624, 0x9226F8, 0x922928, 0x922710, 0x92216C, 0x9227FC, 0x92261C, 0x922284, 0x922434; a loop; an SEH frame
void BroLvl_prologue_Event4Scene_WaitLoop_436A40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00436A40 push 0xFFFFFFFF
    Push(c, 0x33C757u);  // 00436A42 push 0x33C757
    c.eax = R32(c.fs_base);  // 00436A47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00436A4D push eax
    W32(c.fs_base, c.esp);  // 00436A4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xD8u;  // 00436A55 sub esp, 0xD8
    Push(c, c.ebx);  // 00436A5B push ebx
    Push(c, c.ebp);  // 00436A5C push ebp
    Push(c, c.esi);  // 00436A5D push esi
    c.eax = c.esp + 0x30u;  // 00436A5E lea eax, [esp+0x30]
    Push(c, c.edi);  // 00436A62 push edi
    c.esi = c.esi | 0xFFFFFFFFu;  // 00436A63 or esi, 0xFFFFFFFF
    Push(c, c.eax);  // 00436A66 push eax
    W32(c.esp + 0x28u, c.esi);  // 00436A67 mov [esp+0x28], esi
    CallAt(c, R32(0x92248Cu), 0x00436A71);  // 00436A6B call [0x0092248C]
    c.eax = R32(c.eax);  // 00436A71 mov eax, [eax]
    c.ebp = 0u;  // 00436A73 xor ebp, ebp
    Push(c, c.ebp);  // 00436A75 push ebp
    Push(c, c.eax);  // 00436A76 push eax
    W32(c.esp + 0x30u, c.eax);  // 00436A77 mov [esp+0x30], eax
    CallAt(c, R32(0x922A48u), 0x00436A81);  // 00436A7B call [0x00922A48]
    c.ecx = R32(c.esp + 0x30u);  // 00436A81 mov ecx, [esp+0x30]
    Push(c, c.ebp);  // 00436A85 push ebp
    Push(c, c.ecx);  // 00436A86 push ecx
    CallAt(c, R32(0x922A50u), 0x00436A8D);  // 00436A87 call [0x00922A50]
    c.edx = R32(c.esp + 0x38u);  // 00436A8D mov edx, [esp+0x38]
    Push(c, c.ebp);  // 00436A91 push ebp
    Push(c, c.edx);  // 00436A92 push edx
    CallAt(c, R32(0x922A68u), 0x00436A99);  // 00436A93 call [0x00922A68]
    c.esp = c.esp + 0x1Cu;  // 00436A99 add esp, 0x1C
    Push(c, 0x7F51F8u);  // 00436A9C push 0x7F51F8
    c.ecx = c.esp + 0x14u;  // 00436AA1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00436AAA);  // 00436AA5 call 0x0011EB50
    Push(c, 0x1E0u);  // 00436AAA push 0x1E0
    Push(c, 0x280u);  // 00436AAF push 0x280
    c.eax = c.esp + 0x18u;  // 00436AB4 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00436AB8 push eax
    c.ecx = c.esp + 0x30u;  // 00436AB9 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00436ABD push ecx
    W32(c.esp + 0x100u, c.ebp);  // 00436ABE mov [esp+0x100], ebp
    CallAt(c, R32(0x9228ECu), 0x00436ACB);  // 00436AC5 call [0x009228EC]
    c.esp = c.esp + 0x10u;  // 00436ACB add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00436ACE lea ecx, [esp+0x10]
    W32(c.esp + 0xF0u, c.esi);  // 00436AD2 mov [esp+0xF0], esi
    CallAt(c, 0x0011D640, 0x00436ADE);  // 00436AD9 call 0x0011D640
    c.edx = R32(c.esp + 0x24u);  // 00436ADE mov edx, [esp+0x24]
    Push(c, c.ebp);  // 00436AE2 push ebp
    Push(c, c.edx);  // 00436AE3 push edx
    CallAt(c, R32(0x922A78u), 0x00436AEA);  // 00436AE4 call [0x00922A78]
    c.eax = c.esp + 0x2Cu;  // 00436AEA lea eax, [esp+0x2C]
    Push(c, 0x3F800000u);  // 00436AEE push 0x3F800000
    Push(c, c.eax);  // 00436AF3 push eax
    CallAt(c, R32(0x92290Cu), 0x00436AFA);  // 00436AF4 call [0x0092290C]
    c.ecx = R32(c.esp + 0x34u);  // 00436AFA mov ecx, [esp+0x34]
    Push(c, 0xFFu);  // 00436AFE push 0xFF
    Push(c, c.ecx);  // 00436B03 push ecx
    CallAt(c, R32(0x922A78u), 0x00436B0A);  // 00436B04 call [0x00922A78]
    c.edx = R32(0x921CBCu);  // 00436B0A mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x848u);  // 00436B10 mov eax, [edx+0x848]
    Push(c, c.ebp);  // 00436B16 push ebp
    Push(c, c.eax);  // 00436B17 push eax
    CallAt(c, R32(0x92255Cu), 0x00436B1E);  // 00436B18 call [0x0092255C]
    Push(c, 0x3F800000u);  // 00436B1E push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00436B28);  // 00436B23 call 0x0011E4F0
    Push(c, 0x833668u);  // 00436B28 push 0x833668
    Push(c, 0x83365Cu);  // 00436B2D push 0x83365C
    CallAt(c, R32(0x9222E4u), 0x00436B38);  // 00436B32 call [0x009222E4]
    Push(c, 0x40000000u);  // 00436B38 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00436B42);  // 00436B3D call 0x0011E4F0
    c.esp = c.esp + 0x30u;  // 00436B42 add esp, 0x30
    W32(c.esp + 0x38u, c.ebp);  // 00436B45 mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 00436B49 mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 00436B4D mov [esp+0x40], ebp
    Push(c, 0x7F6AACu);  // 00436B51 push 0x7F6AAC
    c.ecx = c.esp + 0x14u;  // 00436B56 lea ecx, [esp+0x14]
    W32(c.esp + 0xF4u, 0x1u);  // 00436B5A mov dword ptr [esp+0xF4], 0x01
    CallAt(c, 0x0011EB50, 0x00436B6A);  // 00436B65 call 0x0011EB50
    Push(c, c.ebp);  // 00436B6A push ebp
    c.ecx = c.esp + 0x3Cu;  // 00436B6B lea ecx, [esp+0x3C]
    c.eax = 0xEE2890D4u;  // 00436B6F mov eax, 0xEE2890D4
    Push(c, c.ecx);  // 00436B74 push ecx
    W8(c.esp + 0xF8u, uint8_t(0x2u));  // 00436B75 mov byte ptr [esp+0xF8], 0x02
    Push(c, c.eax);  // 00436B7D push eax
    c.edx = c.esp + 0x1Cu;  // 00436B7E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00436B82 push edx
    CallAt(c, 0x0011F5D0, 0x00436B88);  // 00436B83 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00436B88 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00436B8B lea ecx, [esp+0x10]
    W8(c.esp + 0xF0u, uint8_t(0x1u));  // 00436B8F mov byte ptr [esp+0xF0], 0x01
    CallAt(c, 0x0011D640, 0x00436B9C);  // 00436B97 call 0x0011D640
    c.eax = R32(c.esp + 0x40u);  // 00436B9C mov eax, [esp+0x40]
    c.ecx = 0u;  // 00436BA0 xor ecx, ecx
    c.esi = 0u;  // 00436BA2 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 00436BA6 setnle cl
    if (c.ecx == c.ebp) goto loc_00436BF1;  // 00436BAB jz 0x00436BF1
    c.ecx = c.ecx;  // 00436BAD lea ecx, [ecx]
loc_00436BB0:
    if (c.esi < c.eax) {  // 00436BB2 jnb 0x00436BBD
        c.eax = R32(c.esp + 0x38u);  // 00436BB4 mov eax, [esp+0x38]
        c.eax = c.eax + c.esi * 4;  // 00436BB8 lea eax, [eax+esi*4]
        goto loc_00436BD5;  // 00436BBB jmp 0x00436BD5
    }
    c.eax = c.esi + 0x1u;  // 00436BBD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00436BC0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00436BC3 push ecx
    Push(c, c.eax);  // 00436BC4 push eax
    c.ecx = c.esp + 0x40u;  // 00436BC5 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x00436BCE);  // 00436BC9 call 0x00015A90
    c.edx = R32(c.esp + 0x38u);  // 00436BCE mov edx, [esp+0x38]
    c.eax = c.edx + c.esi * 4;  // 00436BD2 lea eax, [edx+esi*4]
loc_00436BD5:
    c.eax = R32(c.eax);  // 00436BD5 mov eax, [eax]
    Push(c, c.eax);  // 00436BD7 push eax
    CallAt(c, R32(0x922540u), 0x00436BDE);  // 00436BD8 call [0x00922540]
    c.eax = R32(c.esp + 0x44u);  // 00436BDE mov eax, [esp+0x44]
    c.esp = c.esp + 0x4u;  // 00436BE2 add esp, 0x04
    c.esi = c.esi + 1u;  // 00436BE5 inc esi
    c.ecx = 0u;  // 00436BE6 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00436BEA setl cl
    if (c.ecx != c.ebp) goto loc_00436BB0;  // 00436BEF jnz 0x00436BB0
loc_00436BF1:
    Push(c, 0x7F6AA4u);  // 00436BF1 push 0x7F6AA4
    c.ecx = c.esp + 0x14u;  // 00436BF6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00436BFF);  // 00436BFA call 0x0011EB50
    Push(c, c.ebp);  // 00436BFF push ebp
    Push(c, c.ebp);  // 00436C00 push ebp
    Push(c, c.ebp);  // 00436C01 push ebp
    c.eax = c.esp + 0x1Cu;  // 00436C02 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00436C06 push 0xD786B4C
    c.ebx = 0x3u;  // 00436C0B mov ebx, 0x03
    Push(c, c.eax);  // 00436C10 push eax
    W8(c.esp + 0x104u, uint8_t((c.ebx & 0xFF)));  // 00436C11 mov byte ptr [esp+0x104], bl
    CallAt(c, R32(0x9221C4u), 0x00436C1E);  // 00436C18 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00436C1E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00436C21 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00436C25 mov edi, eax
    W8(c.esp + 0xF0u, uint8_t(0x1u));  // 00436C27 mov byte ptr [esp+0xF0], 0x01
    CallAt(c, 0x0011D640, 0x00436C34);  // 00436C2F call 0x0011D640
    Push(c, c.edi);  // 00436C34 push edi
    CallAt(c, R32(0x922588u), 0x00436C3B);  // 00436C35 call [0x00922588]
    c.esi = c.eax;  // 00436C3B mov esi, eax
    Push(c, c.esi);  // 00436C3D push esi
    CallAt(c, R32(0x922214u), 0x00436C44);  // 00436C3E call [0x00922214]
    c.esp = c.esp + 0x8u;  // 00436C44 add esp, 0x08
    if (c.eax != 0) {  // 00436C49 jz 0x00436CE5
        c.ecx = c.esp + 0x34u;  // 00436C4F lea ecx, [esp+0x34]
        Push(c, 0x7F51B0u);  // 00436C53 push 0x7F51B0
        Push(c, c.ecx);  // 00436C58 push ecx
        CallAt(c, 0x0011D890, 0x00436C5E);  // 00436C59 call 0x0011D890
        c.eax = R32(c.eax);  // 00436C5E mov eax, [eax]
        Push(c, c.eax);  // 00436C60 push eax
        Push(c, 0x6730AE8u);  // 00436C61 push 0x6730AE8
        Push(c, c.esi);  // 00436C66 push esi
        CallAt(c, R32(0x9221C0u), 0x00436C6D);  // 00436C67 call [0x009221C0]
        c.edx = c.esp + 0x48u;  // 00436C6D lea edx, [esp+0x48]
        Push(c, 0x7F5194u);  // 00436C71 push 0x7F5194
        Push(c, c.edx);  // 00436C76 push edx
        CallAt(c, 0x0011D890, 0x00436C7C);  // 00436C77 call 0x0011D890
        c.eax = R32(c.eax);  // 00436C7C mov eax, [eax]
        Push(c, c.eax);  // 00436C7E push eax
        Push(c, 0x6730AE8u);  // 00436C7F push 0x6730AE8
        Push(c, c.esi);  // 00436C84 push esi
        CallAt(c, R32(0x9221C0u), 0x00436C8B);  // 00436C85 call [0x009221C0]
        c.eax = c.esp + 0xB0u;  // 00436C8B lea eax, [esp+0xB0]
        Push(c, c.esi);  // 00436C92 push esi
        Push(c, c.eax);  // 00436C93 push eax
        CallAt(c, R32(0x922B20u), 0x00436C9A);  // 00436C94 call [0x00922B20]
        c.ecx = R32(c.eax);  // 00436C9A mov ecx, [eax]
        W32(c.esp + 0x74u, c.ecx);  // 00436C9C mov [esp+0x74], ecx
        c.edx = R32(c.eax + 0x4u);  // 00436CA0 mov edx, [eax+0x04]
        W32(c.esp + 0x78u, c.edx);  // 00436CA3 mov [esp+0x78], edx
        c.eax = R32(c.eax + 0x8u);  // 00436CA7 mov eax, [eax+0x08]
        Push(c, c.esi);  // 00436CAA push esi
        W32(c.esp + 0x80u, c.eax);  // 00436CAB mov [esp+0x80], eax
        CallAt(c, R32(0x922B90u), 0x00436CB8);  // 00436CB2 call [0x00922B90]
        c.eax = c.eax + 0x32u;  // 00436CB8 add eax, 0x32
        W32(c.esp + 0x48u, c.eax);  // 00436CBB mov [esp+0x48], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x48u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00436CBF fild [esp+0x48]
        c.ecx = c.esp + 0x78u;  // 00436CC3 lea ecx, [esp+0x78]
        Push(c, c.ecx);  // 00436CC7 push ecx
        FstpF(c, c.esp + 0x4Cu);  // 00436CC8 fstp [esp+0x4C]
        c.edx = R32(c.esp + 0x4Cu);  // 00436CCC mov edx, [esp+0x4C]
        Push(c, c.edx);  // 00436CD0 push edx
        Push(c, c.esi);  // 00436CD1 push esi
        CallAt(c, R32(0x922558u), 0x00436CD8);  // 00436CD2 call [0x00922558]
        c.esp = c.esp + 0x40u;  // 00436CD8 add esp, 0x40
        Push(c, c.esi);  // 00436CDB push esi
        CallAt(c, R32(0x922540u), 0x00436CE2);  // 00436CDC call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00436CE2 add esp, 0x04
    }
    Push(c, c.edi);  // 00436CE5 push edi
    CallAt(c, R32(0x922540u), 0x00436CEC);  // 00436CE6 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 00436CEC add esp, 0x04
    Push(c, 0x7F6A9Cu);  // 00436CEF push 0x7F6A9C
    c.ecx = c.esp + 0x14u;  // 00436CF4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00436CFD);  // 00436CF8 call 0x0011EB50
    Push(c, c.ebp);  // 00436CFD push ebp
    c.ecx = c.esp + 0x3Cu;  // 00436CFE lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00436D02 push ecx
    c.eax = 0xEE2890D4u;  // 00436D03 mov eax, 0xEE2890D4
    Push(c, c.eax);  // 00436D08 push eax
    c.edx = c.esp + 0x1Cu;  // 00436D09 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00436D0D push edx
    W8(c.esp + 0x100u, uint8_t(0x4u));  // 00436D0E mov byte ptr [esp+0x100], 0x04
    CallAt(c, 0x0011F5D0, 0x00436D1B);  // 00436D16 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00436D1B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00436D1E lea ecx, [esp+0x10]
    W8(c.esp + 0xF0u, uint8_t(0x1u));  // 00436D22 mov byte ptr [esp+0xF0], 0x01
    CallAt(c, 0x0011D640, 0x00436D2F);  // 00436D2A call 0x0011D640
    c.eax = R32(c.esp + 0x40u);  // 00436D2F mov eax, [esp+0x40]
    c.ecx = 0u;  // 00436D33 xor ecx, ecx
    c.esi = 0u;  // 00436D35 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 00436D39 setnle cl
    if (c.ecx == c.ebp) goto loc_00436D81;  // 00436D3E jz 0x00436D81
loc_00436D40:
    if (c.esi < c.eax) {  // 00436D42 jnb 0x00436D4D
        c.eax = R32(c.esp + 0x38u);  // 00436D44 mov eax, [esp+0x38]
        c.eax = c.eax + c.esi * 4;  // 00436D48 lea eax, [eax+esi*4]
        goto loc_00436D65;  // 00436D4B jmp 0x00436D65
    }
    c.eax = c.esi + 0x1u;  // 00436D4D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00436D50 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00436D53 push ecx
    Push(c, c.eax);  // 00436D54 push eax
    c.ecx = c.esp + 0x40u;  // 00436D55 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x00436D5E);  // 00436D59 call 0x00015A90
    c.edx = R32(c.esp + 0x38u);  // 00436D5E mov edx, [esp+0x38]
    c.eax = c.edx + c.esi * 4;  // 00436D62 lea eax, [edx+esi*4]
loc_00436D65:
    c.eax = R32(c.eax);  // 00436D65 mov eax, [eax]
    Push(c, c.eax);  // 00436D67 push eax
    CallAt(c, R32(0x922540u), 0x00436D6E);  // 00436D68 call [0x00922540]
    c.eax = R32(c.esp + 0x44u);  // 00436D6E mov eax, [esp+0x44]
    c.esp = c.esp + 0x4u;  // 00436D72 add esp, 0x04
    c.esi = c.esi + 1u;  // 00436D75 inc esi
    c.ecx = 0u;  // 00436D76 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00436D7A setl cl
    if (c.ecx != c.ebp) goto loc_00436D40;  // 00436D7F jnz 0x00436D40
loc_00436D81:
    Push(c, 0x7F6A94u);  // 00436D81 push 0x7F6A94
    c.ecx = c.esp + 0x14u;  // 00436D86 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00436D8F);  // 00436D8A call 0x0011EB50
    Push(c, c.ebp);  // 00436D8F push ebp
    Push(c, c.ebp);  // 00436D90 push ebp
    Push(c, c.ebp);  // 00436D91 push ebp
    c.eax = c.esp + 0x1Cu;  // 00436D92 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00436D96 push 0xD786B4C
    Push(c, c.eax);  // 00436D9B push eax
    W8(c.esp + 0x104u, uint8_t(0x5u));  // 00436D9C mov byte ptr [esp+0x104], 0x05
    CallAt(c, R32(0x9221C4u), 0x00436DAA);  // 00436DA4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00436DAA add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00436DAD lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00436DB1 mov edi, eax
    W8(c.esp + 0xF0u, uint8_t(0x1u));  // 00436DB3 mov byte ptr [esp+0xF0], 0x01
    CallAt(c, 0x0011D640, 0x00436DC0);  // 00436DBB call 0x0011D640
    Push(c, c.edi);  // 00436DC0 push edi
    CallAt(c, R32(0x922588u), 0x00436DC7);  // 00436DC1 call [0x00922588]
    c.esi = c.eax;  // 00436DC7 mov esi, eax
    Push(c, c.esi);  // 00436DC9 push esi
    CallAt(c, R32(0x922214u), 0x00436DD0);  // 00436DCA call [0x00922214]
    c.esp = c.esp + 0x8u;  // 00436DD0 add esp, 0x08
    if (c.eax != 0) {  // 00436DD5 jz 0x00436E71
        c.ecx = c.esp + 0x34u;  // 00436DDB lea ecx, [esp+0x34]
        Push(c, 0x7F51B0u);  // 00436DDF push 0x7F51B0
        Push(c, c.ecx);  // 00436DE4 push ecx
        CallAt(c, 0x0011D890, 0x00436DEA);  // 00436DE5 call 0x0011D890
        c.eax = R32(c.eax);  // 00436DEA mov eax, [eax]
        Push(c, c.eax);  // 00436DEC push eax
        Push(c, 0x6730AE8u);  // 00436DED push 0x6730AE8
        Push(c, c.esi);  // 00436DF2 push esi
        CallAt(c, R32(0x9221C0u), 0x00436DF9);  // 00436DF3 call [0x009221C0]
        c.edx = c.esp + 0x48u;  // 00436DF9 lea edx, [esp+0x48]
        Push(c, 0x7F5194u);  // 00436DFD push 0x7F5194
        Push(c, c.edx);  // 00436E02 push edx
        CallAt(c, 0x0011D890, 0x00436E08);  // 00436E03 call 0x0011D890
        c.eax = R32(c.eax);  // 00436E08 mov eax, [eax]
        Push(c, c.eax);  // 00436E0A push eax
        Push(c, 0x6730AE8u);  // 00436E0B push 0x6730AE8
        Push(c, c.esi);  // 00436E10 push esi
        CallAt(c, R32(0x9221C0u), 0x00436E17);  // 00436E11 call [0x009221C0]
        c.eax = c.esp + 0xB0u;  // 00436E17 lea eax, [esp+0xB0]
        Push(c, c.esi);  // 00436E1E push esi
        Push(c, c.eax);  // 00436E1F push eax
        CallAt(c, R32(0x922B20u), 0x00436E26);  // 00436E20 call [0x00922B20]
        c.ecx = R32(c.eax);  // 00436E26 mov ecx, [eax]
        W32(c.esp + 0x74u, c.ecx);  // 00436E28 mov [esp+0x74], ecx
        c.edx = R32(c.eax + 0x4u);  // 00436E2C mov edx, [eax+0x04]
        W32(c.esp + 0x78u, c.edx);  // 00436E2F mov [esp+0x78], edx
        c.eax = R32(c.eax + 0x8u);  // 00436E33 mov eax, [eax+0x08]
        Push(c, c.esi);  // 00436E36 push esi
        W32(c.esp + 0x80u, c.eax);  // 00436E37 mov [esp+0x80], eax
        CallAt(c, R32(0x922B90u), 0x00436E44);  // 00436E3E call [0x00922B90]
        c.eax = c.eax + 0x32u;  // 00436E44 add eax, 0x32
        W32(c.esp + 0x48u, c.eax);  // 00436E47 mov [esp+0x48], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x48u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00436E4B fild [esp+0x48]
        c.ecx = c.esp + 0x78u;  // 00436E4F lea ecx, [esp+0x78]
        Push(c, c.ecx);  // 00436E53 push ecx
        FstpF(c, c.esp + 0x4Cu);  // 00436E54 fstp [esp+0x4C]
        c.edx = R32(c.esp + 0x4Cu);  // 00436E58 mov edx, [esp+0x4C]
        Push(c, c.edx);  // 00436E5C push edx
        Push(c, c.esi);  // 00436E5D push esi
        CallAt(c, R32(0x922558u), 0x00436E64);  // 00436E5E call [0x00922558]
        c.esp = c.esp + 0x40u;  // 00436E64 add esp, 0x40
        Push(c, c.esi);  // 00436E67 push esi
        CallAt(c, R32(0x922540u), 0x00436E6E);  // 00436E68 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00436E6E add esp, 0x04
    }
    Push(c, c.edi);  // 00436E71 push edi
    CallAt(c, R32(0x922540u), 0x00436E78);  // 00436E72 call [0x00922540]
    c.ecx = c.esp;  // 00436E78 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 00436E7A mov [esp+0x38], esp
    Push(c, 0x7F6A80u);  // 00436E7E push 0x7F6A80
    CallAt(c, 0x0011EB50, 0x00436E88);  // 00436E83 call 0x0011EB50
    CallAt(c, 0x0013BFC0, 0x00436E8D);  // 00436E88 call 0x0013BFC0
    Push(c, 0x3FE00000u);  // 00436E8D push 0x3FE00000
    CallAt(c, R32(0x922A14u), 0x00436E98);  // 00436E92 call [0x00922A14]
    Push(c, 0x3F8CCCCDu);  // 00436E98 push 0x3F8CCCCD
    CallAt(c, R32(0x922A18u), 0x00436EA3);  // 00436E9D call [0x00922A18]
    Push(c, 0x3FA00000u);  // 00436EA3 push 0x3FA00000
    CallAt(c, R32(0x922A1Cu), 0x00436EAE);  // 00436EA8 call [0x00922A1C]
    Push(c, 0x4u);  // 00436EAE push 0x04
    CallAt(c, R32(0x922A20u), 0x00436EB6);  // 00436EB0 call [0x00922A20]
    c.esp = c.esp + 0x14u;  // 00436EB6 add esp, 0x14
    W32(c.esp + 0x18u, c.ebp);  // 00436EB9 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 00436EBD mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 00436EC1 mov [esp+0x20], ebp
    W32(c.esp + 0x28u, c.ebp);  // 00436EC5 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 00436EC9 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 00436ECD mov [esp+0x30], ebp
    Push(c, 0x4u);  // 00436ED1 push 0x04
    Push(c, 0x1u);  // 00436ED3 push 0x01
    c.ecx = c.esp + 0x20u;  // 00436ED5 lea ecx, [esp+0x20]
    W8(c.esp + 0xF8u, uint8_t(0x7u));  // 00436ED9 mov byte ptr [esp+0xF8], 0x07
    CallAt(c, 0x0045CAD0, 0x00436EE6);  // 00436EE1 call 0x0045CAD0
    LoadSS(c, 0, R32(0x83EAF8u));  // 00436EE6 movss xmm0, dword ptr [0x0083EAF8]
    c.esi = R32(c.esp + 0x18u);  // 00436EEE mov esi, [esp+0x18]
    Push(c, 0x4u);  // 00436EF2 push 0x04
    Push(c, 0x1u);  // 00436EF4 push 0x01
    c.ecx = c.esp + 0x30u;  // 00436EF6 lea ecx, [esp+0x30]
    W32(c.esi, c.xmm[0].u[0]);  // 00436EFA movss [esi], xmm0
    CallAt(c, 0x0045CAD0, 0x00436F03);  // 00436EFE call 0x0045CAD0
    ua = R32(c.esp + 0x20u); ub = 0x1u;
    c.edi = R32(c.esp + 0x28u);  // 00436F08 mov edi, [esp+0x28]
    LoadSS(c, 0, R32(0x83EB20u));  // 00436F0C movss xmm0, dword ptr [0x0083EB20]
    W32(c.edi, c.xmm[0].u[0]);  // 00436F14 movss [edi], xmm0
    if (ua <= ub) {  // 00436F18 jnbe 0x00436F2B
        Push(c, 0x5u);  // 00436F1A push 0x05
        Push(c, 0x2u);  // 00436F1C push 0x02
        c.ecx = c.esp + 0x20u;  // 00436F1E lea ecx, [esp+0x20]
        CallAt(c, 0x0045CAD0, 0x00436F27);  // 00436F22 call 0x0045CAD0
        c.esi = R32(c.esp + 0x18u);  // 00436F27 mov esi, [esp+0x18]
    }
    ua = R32(c.esp + 0x30u); ub = 0x1u;
    LoadSS(c, 0, R32(0x83EB24u));  // 00436F30 movss xmm0, dword ptr [0x0083EB24]
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 00436F38 movss [esi+0x04], xmm0
    if (ua <= ub) {  // 00436F3D jnbe 0x00436F50
        Push(c, 0x5u);  // 00436F3F push 0x05
        Push(c, 0x2u);  // 00436F41 push 0x02
        c.ecx = c.esp + 0x30u;  // 00436F43 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x00436F4C);  // 00436F47 call 0x0045CAD0
        c.edi = R32(c.esp + 0x28u);  // 00436F4C mov edi, [esp+0x28]
    }
    ua = R32(c.esp + 0x20u); ub = 0x2u;
    LoadSS(c, 0, R32(0x83EBA8u));  // 00436F55 movss xmm0, dword ptr [0x0083EBA8]
    W32(c.edi + 0x4u, c.xmm[0].u[0]);  // 00436F5D movss [edi+0x04], xmm0
    if (ua <= ub) {  // 00436F62 jnbe 0x00436F74
        Push(c, 0x6u);  // 00436F64 push 0x06
        Push(c, c.ebx);  // 00436F66 push ebx
        c.ecx = c.esp + 0x20u;  // 00436F67 lea ecx, [esp+0x20]
        CallAt(c, 0x0045CAD0, 0x00436F70);  // 00436F6B call 0x0045CAD0
        c.esi = R32(c.esp + 0x18u);  // 00436F70 mov esi, [esp+0x18]
    }
    ua = R32(c.esp + 0x30u); ub = 0x2u;
    LoadSS(c, 0, R32(0x83EBA8u));  // 00436F79 movss xmm0, dword ptr [0x0083EBA8]
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 00436F81 movss [esi+0x08], xmm0
    if (ua <= ub) {  // 00436F86 jnbe 0x00436F98
        Push(c, 0x6u);  // 00436F88 push 0x06
        Push(c, c.ebx);  // 00436F8A push ebx
        c.ecx = c.esp + 0x30u;  // 00436F8B lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x00436F94);  // 00436F8F call 0x0045CAD0
        c.edi = R32(c.esp + 0x28u);  // 00436F94 mov edi, [esp+0x28]
    }
    ua = R32(c.esp + 0x20u); ub = c.ebx;
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00436F9C movss xmm0, dword ptr [0x0083EC9C]
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 00436FA4 movss [edi+0x08], xmm0
    if (ua <= ub) {  // 00436FA9 jnbe 0x00436FBC
        Push(c, 0x7u);  // 00436FAB push 0x07
        Push(c, 0x4u);  // 00436FAD push 0x04
        c.ecx = c.esp + 0x20u;  // 00436FAF lea ecx, [esp+0x20]
        CallAt(c, 0x0045CAD0, 0x00436FB8);  // 00436FB3 call 0x0045CAD0
        c.esi = R32(c.esp + 0x18u);  // 00436FB8 mov esi, [esp+0x18]
    }
    ua = R32(c.esp + 0x30u); ub = c.ebx;
    LoadSS(c, 0, R32(0x83EB24u));  // 00436FC0 movss xmm0, dword ptr [0x0083EB24]
    W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 00436FC8 movss [esi+0x0C], xmm0
    if (ua <= ub) {  // 00436FCD jnbe 0x00436FE0
        Push(c, 0x7u);  // 00436FCF push 0x07
        Push(c, 0x4u);  // 00436FD1 push 0x04
        c.ecx = c.esp + 0x30u;  // 00436FD3 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x00436FDC);  // 00436FD7 call 0x0045CAD0
        c.edi = R32(c.esp + 0x28u);  // 00436FDC mov edi, [esp+0x28]
    }
    ua = R32(c.esp + 0x20u); ub = 0x4u;
    LoadSS(c, 0, R32(0x83EB24u));  // 00436FE5 movss xmm0, dword ptr [0x0083EB24]
    W32(c.edi + 0xCu, c.xmm[0].u[0]);  // 00436FED movss [edi+0x0C], xmm0
    if (ua <= ub) {  // 00436FF2 jnbe 0x00437005
        Push(c, 0x8u);  // 00436FF4 push 0x08
        Push(c, 0x5u);  // 00436FF6 push 0x05
        c.ecx = c.esp + 0x20u;  // 00436FF8 lea ecx, [esp+0x20]
        CallAt(c, 0x0045CAD0, 0x00437001);  // 00436FFC call 0x0045CAD0
        c.esi = R32(c.esp + 0x18u);  // 00437001 mov esi, [esp+0x18]
    }
    ua = R32(c.esp + 0x30u); ub = 0x4u;
    LoadSS(c, 0, R32(0x83EC24u));  // 0043700A movss xmm0, dword ptr [0x0083EC24]
    W32(c.esi + 0x10u, c.xmm[0].u[0]);  // 00437012 movss [esi+0x10], xmm0
    if (ua <= ub) {  // 00437017 jnbe 0x0043702A
        Push(c, 0x8u);  // 00437019 push 0x08
        Push(c, 0x5u);  // 0043701B push 0x05
        c.ecx = c.esp + 0x30u;  // 0043701D lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x00437026);  // 00437021 call 0x0045CAD0
        c.edi = R32(c.esp + 0x28u);  // 00437026 mov edi, [esp+0x28]
    }
    ua = R32(c.esp + 0x20u); ub = 0x5u;
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0043702F movss xmm0, dword ptr [0x0083EC9C]
    W32(c.edi + 0x10u, c.xmm[0].u[0]);  // 00437037 movss [edi+0x10], xmm0
    if (ua <= ub) {  // 0043703C jnbe 0x0043704F
        Push(c, 0x9u);  // 0043703E push 0x09
        Push(c, 0x6u);  // 00437040 push 0x06
        c.ecx = c.esp + 0x20u;  // 00437042 lea ecx, [esp+0x20]
        CallAt(c, 0x0045CAD0, 0x0043704B);  // 00437046 call 0x0045CAD0
        c.esi = R32(c.esp + 0x18u);  // 0043704B mov esi, [esp+0x18]
    }
    ua = R32(c.esp + 0x30u); ub = 0x5u;
    LoadSS(c, 0, R32(0x83EBA8u));  // 00437054 movss xmm0, dword ptr [0x0083EBA8]
    W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 0043705C movss [esi+0x14], xmm0
    if (ua <= ub) {  // 00437061 jnbe 0x00437074
        Push(c, 0x9u);  // 00437063 push 0x09
        Push(c, 0x6u);  // 00437065 push 0x06
        c.ecx = c.esp + 0x30u;  // 00437067 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x00437070);  // 0043706B call 0x0045CAD0
        c.edi = R32(c.esp + 0x28u);  // 00437070 mov edi, [esp+0x28]
    }
    ua = R32(c.esp + 0x20u); ub = c.ebp;
    LoadSS(c, 0, R32(0x83EB24u));  // 00437078 movss xmm0, dword ptr [0x0083EB24]
    W32(c.edi + 0x14u, c.xmm[0].u[0]);  // 00437080 movss [edi+0x14], xmm0
    if (ua <= ub) {  // 00437085 jnbe 0x00437098
        Push(c, 0x4u);  // 00437087 push 0x04
        Push(c, 0x1u);  // 00437089 push 0x01
        c.ecx = c.esp + 0x20u;  // 0043708B lea ecx, [esp+0x20]
        CallAt(c, 0x0045CAD0, 0x00437094);  // 0043708F call 0x0045CAD0
        c.esi = R32(c.esp + 0x18u);  // 00437094 mov esi, [esp+0x18]
    }
    if (R32(c.esp + 0x30u) <= c.ebp) {  // 0043709C jnbe 0x004370AF
        Push(c, 0x4u);  // 0043709E push 0x04
        Push(c, 0x1u);  // 004370A0 push 0x01
        c.ecx = c.esp + 0x30u;  // 004370A2 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x004370AB);  // 004370A6 call 0x0045CAD0
        c.edi = R32(c.esp + 0x28u);  // 004370AB mov edi, [esp+0x28]
    }
    if (R32(c.esp + 0x20u) > 0x1u) {  // 004370B4 jbe 0x004370BB
        c.eax = c.esi + 0x4u;  // 004370B6 lea eax, [esi+0x04]
        goto loc_004370CF;  // 004370B9 jmp 0x004370CF
    }
    Push(c, 0x5u);  // 004370BB push 0x05
    Push(c, 0x2u);  // 004370BD push 0x02
    c.ecx = c.esp + 0x20u;  // 004370BF lea ecx, [esp+0x20]
    CallAt(c, 0x0045CAD0, 0x004370C8);  // 004370C3 call 0x0045CAD0
    c.eax = R32(c.esp + 0x18u);  // 004370C8 mov eax, [esp+0x18]
    c.eax = c.eax + 0x4u;  // 004370CC add eax, 0x04
loc_004370CF:
    x87_push(c, double(F(c.edi)));  // 004370CF fld [edi]
    Push(c, 0x831F70u);  // 004370D1 push 0x831F70
    { uint32_t ea = (uint32_t)(c.eax); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004370D6 fadd [eax]
    c.ecx = c.esp + 0x14u;  // 004370D8 lea ecx, [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esi); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004370DC fadd [esi]
    FstpF(c, c.esp + 0x18u);  // 004370DE fstp [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004370E7);  // 004370E2 call 0x0011EB50
    c.eax = R32(c.esp + 0x14u);  // 004370E7 mov eax, [esp+0x14]
    c.edx = R32(0x921CD0u);  // 004370EB mov edx, [0x00921CD0]
    Push(c, c.eax);  // 004370F1 push eax
    c.ecx = c.esp + 0x14u;  // 004370F2 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004370F6 push ecx
    Push(c, c.edx);  // 004370F7 push edx
    W8(c.esp + 0xFCu, uint8_t(0x8u));  // 004370F8 mov byte ptr [esp+0xFC], 0x08
    CallAt(c, R32(0x922624u), 0x00437106);  // 00437100 call [0x00922624]
    c.esp = c.esp + 0xCu;  // 00437106 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00437109 lea ecx, [esp+0x10]
    W8(c.esp + 0xF0u, uint8_t(0x7u));  // 0043710D mov byte ptr [esp+0xF0], 0x07
    CallAt(c, 0x0011D640, 0x0043711A);  // 00437115 call 0x0011D640
    c.edx = R32(c.esp + 0x20u);  // 0043711A mov edx, [esp+0x20]
    c.eax = 0u;  // 0043711E xor eax, eax
    c.esi = 0u;  // 00437120 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 00437124 setnle al
    SetLow8(c.ebx, 0x1u);  // 00437127 mov bl, 0x01
    if (c.eax == c.ebp) goto loc_004376B1;  // 0043712B jz 0x004376B1
    goto loc_00437137;  // 00437131 jmp 0x00437137
loc_00437133:
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x14u)));  // 00437133 mov bl, byte ptr [esp+0x14]
loc_00437137:
    if (c.esi != 0) goto loc_004371FC;  // 00437139 jnz 0x004371FC
    c.xmm[0] = X86Xmm{};  // 0043713F xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB64u));  // 00437142 movss xmm1, dword ptr [0x0083EB64]
    c.eax = R32(0x921CBCu);  // 0043714A mov eax, [0x00921CBC]
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 0043714F movss [esp+0xB8], xmm0
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 00437158 movss [esp+0xC0], xmm0
    LoadSS(c, 0, R32(0x7F6A7Cu));  // 00437161 movss xmm0, dword ptr [0x007F6A7C]
    W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 00437169 movss [esp+0xC4], xmm0
    LoadSS(c, 0, R32(0x7F5124u));  // 00437172 movss xmm0, dword ptr [0x007F5124]
    Push(c, 0x1u);  // 0043717A push 0x01
    W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 0043717C movss [esp+0xCC], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 00437185 movss xmm0, dword ptr [0x007E5BF0]
    c.ecx = c.esp + 0xBCu;  // 0043718D lea ecx, [esp+0xBC]
    Push(c, c.ecx);  // 00437194 push ecx
    c.edx = c.esp + 0xCCu;  // 00437195 lea edx, [esp+0xCC]
    W32(c.esp + 0xC4u, c.xmm[1].u[0]);  // 0043719C movss [esp+0xC4], xmm1
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 004371A5 movss [esp+0xD4], xmm0
    c.eax = R32(c.eax + 0x848u);  // 004371AE mov eax, [eax+0x848]
    Push(c, c.edx);  // 004371B4 push edx
    Push(c, c.eax);  // 004371B5 push eax
    CallAt(c, R32(0x9226F8u), 0x004371BC);  // 004371B6 call [0x009226F8]
    c.eax = R32(0x921CBCu);  // 004371BC mov eax, [0x00921CBC]
    c.esp = c.esp + 0x10u;  // 004371C1 add esp, 0x10
    if (c.eax != 0) {  // 004371C6 jz 0x004371CD
        c.eax = c.eax + 0x4u;  // 004371C8 add eax, 0x04
        goto loc_004371CF;  // 004371CB jmp 0x004371CF
    }
    c.eax = 0u;  // 004371CD xor eax, eax
loc_004371CF:
    c.edi = R32(c.eax);  // 004371CF mov edi, [eax]
    Push(c, 0x10u);  // 004371D1 push 0x10
    CallAt(c, R32(0x922928u), 0x004371D9);  // 004371D3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004371D9 add esp, 0x04
    if (c.eax == 0) goto loc_00437259;  // 004371DE jz 0x00437259
    c.ecx = R32(c.esp + 0xFCu);  // 004371E0 mov ecx, [esp+0xFC]
    W32(c.eax, 0x7F4A28u);  // 004371E7 mov dword ptr [eax], 0x7F4A28
    W32(c.eax + 0x4u, 0x41F3A0u);  // 004371ED mov dword ptr [eax+0x04], 0x41F3A0
    W32(c.eax + 0x8u, c.edi);  // 004371F4 mov [eax+0x08], edi
    W32(c.eax + 0xCu, c.ecx);  // 004371F7 mov [eax+0x0C], ecx
    goto loc_0043725B;  // 004371FA jmp 0x0043725B
loc_004371FC:
    if (c.esi != 0x2u) goto loc_0043726E;  // 004371FF jnz 0x0043726E
    c.edx = R32(0x921CBCu);  // 00437201 mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x848u);  // 00437207 mov eax, [edx+0x848]
    Push(c, 0x70B89A4u);  // 0043720D push 0x70B89A4
    Push(c, 0x70B89A4u);  // 00437212 push 0x70B89A4
    Push(c, 0x70B89A4u);  // 00437217 push 0x70B89A4
    Push(c, c.eax);  // 0043721C push eax
    CallAt(c, R32(0x922710u), 0x00437223);  // 0043721D call [0x00922710]
    c.eax = R32(0x921CBCu);  // 00437223 mov eax, [0x00921CBC]
    c.edi = R32(c.eax + 0x848u);  // 00437228 mov edi, [eax+0x848]
    Push(c, 0x10u);  // 0043722E push 0x10
    CallAt(c, R32(0x922928u), 0x00437236);  // 00437230 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 00437236 add esp, 0x14
    if (c.eax == 0) goto loc_00437259;  // 0043723B jz 0x00437259
    c.ecx = R32(c.esp + 0xFCu);  // 0043723D mov ecx, [esp+0xFC]
    W32(c.eax, 0x7F4A28u);  // 00437244 mov dword ptr [eax], 0x7F4A28
    W32(c.eax + 0x4u, 0x42F090u);  // 0043724A mov dword ptr [eax+0x04], 0x42F090
    W32(c.eax + 0x8u, c.edi);  // 00437251 mov [eax+0x08], edi
    W32(c.eax + 0xCu, c.ecx);  // 00437254 mov [eax+0x0C], ecx
    goto loc_0043725B;  // 00437257 jmp 0x0043725B
loc_00437259:
    c.eax = 0u;  // 00437259 xor eax, eax
loc_0043725B:
    Push(c, 0x0u);  // 0043725B push 0x00
    Push(c, c.eax);  // 0043725D push eax
    Push(c, c.edi);  // 0043725E push edi
    Push(c, 0x0u);  // 0043725F push 0x00
    Push(c, 0x0u);  // 00437261 push 0x00
    Push(c, 0x0u);  // 00437263 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0043726B);  // 00437265 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0043726B add esp, 0x18
loc_0043726E:
    ua = (c.ebx & 0xFF);
    c.edx = R32(c.esp + 0x24u);  // 00437270 mov edx, [esp+0x24]
    if (ua == 0) goto loc_004375EE;  // 00437274 jz 0x004375EE
    Push(c, 0xFFu);  // 0043727A push 0xFF
    Push(c, c.edx);  // 0043727F push edx
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 00437280 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x922A78u), 0x0043728B);  // 00437285 call [0x00922A78]
    c.eax = R32(c.esp + 0x28u);  // 0043728B mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 0043728F add esp, 0x08
    if (c.esi >= c.eax) {  // 00437294 jb 0x004372A7
        c.ecx = c.esi + 0x4u;  // 00437296 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00437299 push ecx
        c.edx = c.esi + 0x1u;  // 0043729A lea edx, [esi+0x01]
        Push(c, c.edx);  // 0043729D push edx
        c.ecx = c.esp + 0x20u;  // 0043729E lea ecx, [esp+0x20]
        CallAt(c, 0x0045CAD0, 0x004372A7);  // 004372A2 call 0x0045CAD0
    }
    c.eax = R32(c.esp + 0x18u);  // 004372A7 mov eax, [esp+0x18]
    c.edi = c.eax + c.esi * 4;  // 004372AB lea edi, [eax+esi*4]
    c.eax = c.edi;  // 004372AE mov eax, edi
    c.ecx = R32(c.eax);  // 004372B0 mov ecx, [eax]
    c.edx = c.ecx;  // 004372B2 mov edx, ecx
    Push(c, c.edx);  // 004372B4 push edx
    c.eax = c.esp + 0x28u;  // 004372B5 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004372B9 push eax
    W32(c.esp + 0x88u, c.ecx);  // 004372BA mov [esp+0x88], ecx
    CallAt(c, R32(0x92290Cu), 0x004372C7);  // 004372C1 call [0x0092290C]
    c.ecx = R32(c.esp + 0x2Cu);  // 004372C7 mov ecx, [esp+0x2C]
    Push(c, 0x0u);  // 004372CB push 0x00
    Push(c, c.ecx);  // 004372CD push ecx
    CallAt(c, R32(0x922A78u), 0x004372D4);  // 004372CE call [0x00922A78]
    c.esp = c.esp + 0x10u;  // 004372D4 add esp, 0x10
    if (c.esi == 0x2u) {  // 004372DA jnz 0x00437385
        LoadSS(c, 0, R32(0x7F6A08u));  // 004372E0 movss xmm0, dword ptr [0x007F6A08]
        c.eax = R32(0x921CD0u);  // 004372E8 mov eax, [0x00921CD0]
        W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 004372ED movss [esp+0xD0], xmm0
        LoadSS(c, 0, R32(0x7F6A78u));  // 004372F6 movss xmm0, dword ptr [0x007F6A78]
        c.edx = c.esp + 0xD0u;  // 004372FE lea edx, [esp+0xD0]
        Push(c, c.edx);  // 00437305 push edx
        W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 00437306 movss [esp+0xD8], xmm0
        LoadSS(c, 0, R32(0x7F6A74u));  // 0043730F movss xmm0, dword ptr [0x007F6A74]
        Push(c, c.eax);  // 00437317 push eax
        SetLow8(c.ebx, 0x1u);  // 00437318 mov bl, 0x01
        W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 0043731A movss [esp+0xE0], xmm0
        CallAt(c, R32(0x9227FCu), 0x00437329);  // 00437323 call [0x009227FC]
        LoadSS(c, 0, R32(0x7F6A70u));  // 00437329 movss xmm0, dword ptr [0x007F6A70]
        W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 00437331 movss [esp+0x9C], xmm0
        LoadSS(c, 0, R32(0x7F6A6Cu));  // 0043733A movss xmm0, dword ptr [0x007F6A6C]
        c.ecx = R32(c.esp + 0x9Cu);  // 00437342 mov ecx, [esp+0x9C]
        W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 00437349 movss [esp+0xA0], xmm0
        LoadSS(c, 0, R32(0x7F6A74u));  // 00437352 movss xmm0, dword ptr [0x007F6A74]
        c.edx = R32(c.esp + 0xA0u);  // 0043735A mov edx, [esp+0xA0]
        W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 00437361 movss [esp+0xA4], xmm0
        c.eax = R32(c.esp + 0xA4u);  // 0043736A mov eax, [esp+0xA4]
        c.esp = c.esp + 0x8u;  // 00437371 add esp, 0x08
        W32(c.esp + 0x50u, c.ecx);  // 00437374 mov [esp+0x50], ecx
        W32(c.esp + 0x54u, c.edx);  // 00437378 mov [esp+0x54], edx
        W32(c.esp + 0x58u, c.eax);  // 0043737C mov [esp+0x58], eax
        goto loc_00437531;  // 00437380 jmp 0x00437531
    }
    Push(c, 0x83C65Cu);  // 00437385 push 0x83C65C
    c.ecx = c.esp + 0x14u;  // 0043738A lea ecx, [esp+0x14]
    SetLow8(c.ebx, 0u);  // 0043738E xor bl, bl
    CallAt(c, 0x0011EB50, 0x00437395);  // 00437390 call 0x0011EB50
    c.ecx = R32(0x921CBCu);  // 00437395 mov ecx, [0x00921CBC]
    c.eax = R32(c.ecx + 0x848u);  // 0043739B mov eax, [ecx+0x848]
    LoadSS(c, 0, R32(0x922EB8u));  // 004373A1 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x10u;  // 004373A9 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004373AD push edx
    c.ecx = c.esp + 0x60u;  // 004373AE lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 004373B2 push ecx
    Push(c, c.eax);  // 004373B3 push eax
    W8(c.esp + 0xFCu, uint8_t(0x9u));  // 004373B4 mov byte ptr [esp+0xFC], 0x09
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 004373BC movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 004373C2 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 004373C8 movss [esp+0x70], xmm0
    CallAt(c, R32(0x92261Cu), 0x004373D4);  // 004373CE call [0x0092261C]
    c.ecx = R32(c.esp + 0x70u);  // 004373D4 mov ecx, [esp+0x70]
    c.edx = R32(c.esp + 0x68u);  // 004373D8 mov edx, [esp+0x68]
    c.eax = R32(c.esp + 0x6Cu);  // 004373DC mov eax, [esp+0x6C]
    W32(c.esp + 0xC0u, c.ecx);  // 004373E0 mov [esp+0xC0], ecx
    c.esp = c.esp + 0xCu;  // 004373E7 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004373EA lea ecx, [esp+0x10]
    W32(c.esp + 0xACu, c.edx);  // 004373EE mov [esp+0xAC], edx
    W32(c.esp + 0xB0u, c.eax);  // 004373F5 mov [esp+0xB0], eax
    W8(c.esp + 0xF0u, uint8_t(0x7u));  // 004373FC mov byte ptr [esp+0xF0], 0x07
    CallAt(c, 0x0011D640, 0x00437409);  // 00437404 call 0x0011D640
    c.edx = R32(c.esp + 0xFCu);  // 00437409 mov edx, [esp+0xFC]
    Push(c, c.edx);  // 00437410 push edx
    c.eax = c.esp + 0xE0u;  // 00437411 lea eax, [esp+0xE0]
    Push(c, c.eax);  // 00437418 push eax
    CallAt(c, R32(0x922B20u), 0x0043741F);  // 00437419 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0043741F mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00437421 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00437424 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0xBCu));  // 00437427 movss xmm0, dword ptr [esp+0xBC]
    LoadSS(c, 1, R32(c.esp + 0xB8u));  // 00437430 movss xmm1, dword ptr [esp+0xB8]
    LoadSS(c, 2, R32(c.esp + 0xB4u));  // 00437439 movss xmm2, dword ptr [esp+0xB4]
    W32(c.esp + 0xA8u, c.ecx);  // 00437442 mov [esp+0xA8], ecx
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0xA8u);  // 00437449 subss xmm2, [esp+0xA8]
    W32(c.esp + 0xACu, c.edx);  // 00437452 mov [esp+0xAC], edx
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xACu);  // 00437459 subss xmm1, [esp+0xAC]
    c.ecx = c.esp + 0x90u;  // 00437462 lea ecx, [esp+0x90]
    W32(c.esp + 0xB0u, c.eax);  // 00437469 mov [esp+0xB0], eax
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xB0u);  // 00437470 subss xmm0, [esp+0xB0]
    Push(c, c.ecx);  // 00437479 push ecx
    c.edx = c.esp + 0x74u;  // 0043747A lea edx, [esp+0x74]
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 0043747E movss [esp+0x9C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00437487 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 0043748F push edx
    W32(c.esp + 0x98u, c.xmm[2].u[0]);  // 00437490 movss [esp+0x98], xmm2
    W32(c.esp + 0x9Cu, c.xmm[1].u[0]);  // 00437499 movss [esp+0x9C], xmm1
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 004374A2 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 004374A8 movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 004374AE movss [esp+0x80], xmm0
    CallAt(c, R32(0x922284u), 0x004374BD);  // 004374B7 call [0x00922284]
    c.edx = R32(c.esp + 0x80u);  // 004374BD mov edx, [esp+0x80]
    c.eax = R32(c.esp + 0x78u);  // 004374C4 mov eax, [esp+0x78]
    c.ecx = R32(c.esp + 0x7Cu);  // 004374C8 mov ecx, [esp+0x7C]
    W32(c.esp + 0x8Cu, c.edx);  // 004374CC mov [esp+0x8C], edx
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 004374D3 movss xmm0, dword ptr [esp+0x8C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EE48u);  // 004374DC subss xmm0, [0x0083EE48]
    W32(c.esp + 0x84u, c.eax);  // 004374E4 mov [esp+0x84], eax
    LoadSS(c, 2, R32(c.esp + 0x84u));  // 004374EB movss xmm2, dword ptr [esp+0x84]
    W32(c.esp + 0x88u, c.ecx);  // 004374F4 mov [esp+0x88], ecx
    LoadSS(c, 1, R32(c.esp + 0x88u));  // 004374FB movss xmm1, dword ptr [esp+0x88]
    W32(c.esp + 0x54u, c.xmm[2].u[0]);  // 00437504 movss [esp+0x54], xmm2
    c.eax = R32(c.esp + 0x54u);  // 0043750A mov eax, [esp+0x54]
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 0043750E movss [esp+0x58], xmm1
    c.ecx = R32(c.esp + 0x58u);  // 00437514 mov ecx, [esp+0x58]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00437518 movss [esp+0x5C], xmm0
    c.edx = R32(c.esp + 0x5Cu);  // 0043751E mov edx, [esp+0x5C]
    c.esp = c.esp + 0x10u;  // 00437522 add esp, 0x10
    W32(c.esp + 0x50u, c.eax);  // 00437525 mov [esp+0x50], eax
    W32(c.esp + 0x54u, c.ecx);  // 00437529 mov [esp+0x54], ecx
    W32(c.esp + 0x58u, c.edx);  // 0043752D mov [esp+0x58], edx
loc_00437531:
    c.eax = R32(0x921CBCu);  // 00437531 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00437538 jz 0x0043753F
        c.ebp = c.eax + 0x4u;  // 0043753A lea ebp, [eax+0x04]
        goto loc_00437541;  // 0043753D jmp 0x00437541
    }
    c.ebp = 0u;  // 0043753F xor ebp, ebp
loc_00437541:
    if (c.esi >= R32(c.esp + 0x20u)) {  // 00437545 jb 0x0043755F
        c.eax = c.esi + 0x4u;  // 00437547 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0043754A push eax
        c.ecx = c.esi + 0x1u;  // 0043754B lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0043754E push ecx
        c.ecx = c.esp + 0x20u;  // 0043754F lea ecx, [esp+0x20]
        CallAt(c, 0x0045CAD0, 0x00437558);  // 00437553 call 0x0045CAD0
        c.edx = R32(c.esp + 0x18u);  // 00437558 mov edx, [esp+0x18]
        c.edi = c.edx + c.esi * 4;  // 0043755C lea edi, [edx+esi*4]
    }
    if (c.esi >= R32(c.esp + 0x30u)) {  // 00437563 jb 0x00437576
        c.ecx = c.esi + 0x4u;  // 00437565 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00437568 push ecx
        c.edx = c.esi + 0x1u;  // 00437569 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0043756C push edx
        c.ecx = c.esp + 0x30u;  // 0043756D lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x00437576);  // 00437571 call 0x0045CAD0
    }
    c.eax = R32(c.esp + 0x28u);  // 00437576 mov eax, [esp+0x28]
    LoadSS(c, 0, R32(c.edi));  // 0043757A movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + c.esi * 4));  // 0043757E addss xmm0, [eax+esi*4]
    c.ebp = R32(c.ebp);  // 00437583 mov ebp, [ebp]
    c.eax = c.eax + c.esi * 4;  // 00437586 lea eax, [eax+esi*4]
    Push(c, 0x20u);  // 00437589 push 0x20
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0043758B movss [esp+0x88], xmm0
    CallAt(c, R32(0x922928u), 0x0043759A);  // 00437594 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0043759A add esp, 0x04
    if (c.eax != 0) {  // 0043759F jz 0x004375D7
        c.edx = R32(c.esp + 0x50u);  // 004375A1 mov edx, [esp+0x50]
        c.ecx = c.eax + 0xCu;  // 004375A5 lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F4C08u);  // 004375A8 mov dword ptr [eax], 0x7F4C08
        W32(c.eax + 0x4u, 0x41F4A0u);  // 004375AE mov dword ptr [eax+0x04], 0x41F4A0
        W32(c.eax + 0x8u, c.ebp);  // 004375B5 mov [eax+0x08], ebp
        W32(c.ecx, c.edx);  // 004375B8 mov [ecx], edx
        c.edx = R32(c.esp + 0x54u);  // 004375BA mov edx, [esp+0x54]
        W32(c.ecx + 0x4u, c.edx);  // 004375BE mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x58u);  // 004375C1 mov edx, [esp+0x58]
        W32(c.ecx + 0x8u, c.edx);  // 004375C5 mov [ecx+0x08], edx
        c.ecx = R32(c.esp + 0x84u);  // 004375C8 mov ecx, [esp+0x84]
        W32(c.eax + 0x18u, c.ecx);  // 004375CF mov [eax+0x18], ecx
        W8(c.eax + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 004375D2 mov byte ptr [eax+0x1C], bl
        goto loc_004375D9;  // 004375D5 jmp 0x004375D9
    }
    c.eax = 0u;  // 004375D7 xor eax, eax
loc_004375D9:
    Push(c, 0x0u);  // 004375D9 push 0x00
    Push(c, c.eax);  // 004375DB push eax
    Push(c, c.ebp);  // 004375DC push ebp
    Push(c, 0x0u);  // 004375DD push 0x00
    Push(c, 0x0u);  // 004375DF push 0x00
    Push(c, 0x0u);  // 004375E1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004375E9);  // 004375E3 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004375E9 add esp, 0x18
    goto loc_00437648;  // 004375EC jmp 0x00437648
loc_004375EE:
    Push(c, 0x0u);  // 004375EE push 0x00
    Push(c, c.edx);  // 004375F0 push edx
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 004375F1 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, R32(0x922A78u), 0x004375FC);  // 004375F6 call [0x00922A78]
    c.eax = R32(c.esp + 0x28u);  // 004375FC mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 00437600 add esp, 0x08
    if (c.esi >= c.eax) {  // 00437605 jb 0x00437618
        c.ecx = c.esi + 0x4u;  // 00437607 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0043760A push ecx
        c.edx = c.esi + 0x1u;  // 0043760B lea edx, [esi+0x01]
        Push(c, c.edx);  // 0043760E push edx
        c.ecx = c.esp + 0x20u;  // 0043760F lea ecx, [esp+0x20]
        CallAt(c, 0x0045CAD0, 0x00437618);  // 00437613 call 0x0045CAD0
    }
    c.eax = R32(c.esp + 0x18u);  // 00437618 mov eax, [esp+0x18]
    c.edi = c.eax + c.esi * 4;  // 0043761C lea edi, [eax+esi*4]
    c.eax = c.edi;  // 0043761F mov eax, edi
    c.ecx = R32(c.eax);  // 00437621 mov ecx, [eax]
    c.edx = c.ecx;  // 00437623 mov edx, ecx
    Push(c, c.edx);  // 00437625 push edx
    c.eax = c.esp + 0x28u;  // 00437626 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0043762A push eax
    W32(c.esp + 0x3Cu, c.ecx);  // 0043762B mov [esp+0x3C], ecx
    CallAt(c, R32(0x92290Cu), 0x00437635);  // 0043762F call [0x0092290C]
    c.ecx = R32(c.esp + 0x2Cu);  // 00437635 mov ecx, [esp+0x2C]
    Push(c, 0xFFu);  // 00437639 push 0xFF
    Push(c, c.ecx);  // 0043763E push ecx
    CallAt(c, R32(0x922A78u), 0x00437645);  // 0043763F call [0x00922A78]
    c.esp = c.esp + 0x10u;  // 00437645 add esp, 0x10
loc_00437648:
    if (c.esi >= R32(c.esp + 0x20u)) {  // 0043764C jb 0x00437666
        c.edx = c.esi + 0x4u;  // 0043764E lea edx, [esi+0x04]
        Push(c, c.edx);  // 00437651 push edx
        c.eax = c.esi + 0x1u;  // 00437652 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00437655 push eax
        c.ecx = c.esp + 0x20u;  // 00437656 lea ecx, [esp+0x20]
        CallAt(c, 0x0045CAD0, 0x0043765F);  // 0043765A call 0x0045CAD0
        c.ecx = R32(c.esp + 0x18u);  // 0043765F mov ecx, [esp+0x18]
        c.edi = c.ecx + c.esi * 4;  // 00437663 lea edi, [ecx+esi*4]
    }
    c.edx = R32(c.edi);  // 00437666 mov edx, [edi]
    Push(c, c.edx);  // 00437668 push edx
    CallAt(c, 0x0011E4F0, 0x0043766E);  // 00437669 call 0x0011E4F0
    c.eax = R32(c.esp + 0x34u);  // 0043766E mov eax, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 00437672 add esp, 0x04
    if (c.esi >= c.eax) {  // 00437677 jb 0x0043768A
        c.ecx = c.esi + 0x4u;  // 00437679 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0043767C push ecx
        c.edx = c.esi + 0x1u;  // 0043767D lea edx, [esi+0x01]
        Push(c, c.edx);  // 00437680 push edx
        c.ecx = c.esp + 0x30u;  // 00437681 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x0043768A);  // 00437685 call 0x0045CAD0
    }
    c.eax = R32(c.esp + 0x28u);  // 0043768A mov eax, [esp+0x28]
    c.ecx = R32(c.eax + c.esi * 4);  // 0043768E mov ecx, [eax+esi*4]
    c.eax = c.eax + c.esi * 4;  // 00437691 lea eax, [eax+esi*4]
    Push(c, c.ecx);  // 00437694 push ecx
    CallAt(c, 0x0011E4F0, 0x0043769A);  // 00437695 call 0x0011E4F0
    c.edx = R32(c.esp + 0x24u);  // 0043769A mov edx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 0043769E add esp, 0x04
    c.esi = c.esi + 1u;  // 004376A1 inc esi
    c.eax = 0u;  // 004376A2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 004376A6 setl al
    if (c.eax != 0) goto loc_00437133;  // 004376AB jnz 0x00437133
loc_004376B1:
    Push(c, 0x7F6A64u);  // 004376B1 push 0x7F6A64
    c.ecx = c.esp + 0x18u;  // 004376B6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004376BF);  // 004376BA call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 004376BF lea edx, [esp+0x14]
    Push(c, c.edx);  // 004376C3 push edx
    W8(c.esp + 0xF4u, uint8_t(0xAu));  // 004376C4 mov byte ptr [esp+0xF4], 0x0A
    CallAt(c, R32(0x922434u), 0x004376D2);  // 004376CC call [0x00922434]
    c.esp = c.esp + 0x4u;  // 004376D2 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 004376D5 lea ecx, [esp+0x14]
    W8(c.esp + 0xF0u, uint8_t(0x7u));  // 004376D9 mov byte ptr [esp+0xF0], 0x07
    CallAt(c, 0x0011D640, 0x004376E6);  // 004376E1 call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 004376E6 mov eax, [esp+0x28]
    ua = c.eax;
    W8(c.esp + 0xF0u, uint8_t(0x6u));  // 004376EC mov byte ptr [esp+0xF0], 0x06
    if (ua != 0) {  // 004376F4 jz 0x004376FF
        Push(c, c.eax);  // 004376F6 push eax
        CallAt(c, 0x002F5E10, 0x004376FC);  // 004376F7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004376FC add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 004376FF mov eax, [esp+0x18]
    ua = c.eax;
    W8(c.esp + 0xF0u, uint8_t(0x1u));  // 00437705 mov byte ptr [esp+0xF0], 0x01
    if (ua != 0) {  // 0043770D jz 0x00437718
        Push(c, c.eax);  // 0043770F push eax
        CallAt(c, 0x002F5E10, 0x00437715);  // 00437710 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00437715 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x38u);  // 00437718 mov eax, [esp+0x38]
    ua = c.eax;
    W32(c.esp + 0xF0u, 0xFFFFFFFFu);  // 0043771E mov dword ptr [esp+0xF0], 0xFFFFFFFF
    if (ua != 0) {  // 00437729 jz 0x00437734
        Push(c, c.eax);  // 0043772B push eax
        CallAt(c, 0x002F5E10, 0x00437731);  // 0043772C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00437731 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xE8u);  // 00437734 mov ecx, [esp+0xE8]
    c.edi = Pop(c);  // 0043773B pop edi
    c.esi = Pop(c);  // 0043773C pop esi
    c.ebp = Pop(c);  // 0043773D pop ebp
    W32(c.fs_base, c.ecx);  // 0043773E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00437745 pop ebx
    c.esp = c.esp + 0xE4u;  // 00437746 add esp, 0xE4
    return Ret(c);  // 0043774C ret
}

// BroLvl_prologue_Event4Tiger_WaitTill_443570 (00443570): the texts targetname, event4_tiger1_path1, tiger_nodam, event4_tiger1, v_tiger_europe, prologue::Vehicle_TankDeath, event4_tiger1_targets, event4_tiger_tread_blow, vehicle_explode_b_p1, v_tiger_d2, event4_tiger1_target1, PRO_E04L08_BLO_MaybeIfWeM, bazooka_bitch, script_origin, artillery_generic, fake_target_nodamage; calls ScriptString_FromText, ScriptString_Release, ScrField_vehicletype, ScriptString_SetText, Scr_HashName, Scr_GetArgStrings, PtrVector_Assign_PROLOGUE_45C270, BroLvl_prologue_AddToKeyArray, Scr_WaitTill, BroLvl_prologue_FriendlyChainThink, Scr_Wait, FUN_00432a80, Scr_StartThread_ent_str_PROLOGUE, ScrField_script_fxid, ScriptString_Copy, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_Free; the script interface's 0x9221D0, 0x9222FC, 0x9221BC, 0x92287C, 0x922928, 0x92216C, 0x922B94, 0x922880, 0x922570, 0x9221C4, 0x9221DC, 0x922548, 0x9221A4, 0x922B20, 0x9222F0, 0x922C2C; an SEH frame
void BroLvl_prologue_Event4Tiger_WaitTill_443570(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00443570 push 0xFFFFFFFF
    Push(c, 0x33CCD1u);  // 00443572 push 0x33CCD1
    c.eax = R32(c.fs_base);  // 00443577 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0044357D push eax
    W32(c.fs_base, c.esp);  // 0044357E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00443585 sub esp, 0x34
    Push(c, c.ebx);  // 00443588 push ebx
    Push(c, c.ebp);  // 00443589 push ebp
    Push(c, c.esi);  // 0044358A push esi
    Push(c, c.edi);  // 0044358B push edi
    Push(c, 0x82DDA8u);  // 0044358C push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00443591 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0044359A);  // 00443595 call 0x0011EB50
    c.ebp = 0u;  // 0044359A xor ebp, ebp
    Push(c, 0x7F7A3Cu);  // 0044359C push 0x7F7A3C
    c.ecx = c.esp + 0x14u;  // 004435A1 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.ebp);  // 004435A5 mov [esp+0x50], ebp
    CallAt(c, 0x0011EB50, 0x004435AE);  // 004435A9 call 0x0011EB50
    Push(c, c.ebp);  // 004435AE push ebp
    Push(c, c.ebp);  // 004435AF push ebp
    c.eax = c.esp + 0x1Cu;  // 004435B0 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004435B4 push eax
    c.ecx = c.esp + 0x1Cu;  // 004435B5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004435B9 push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 004435BA mov byte ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221D0u), 0x004435C5);  // 004435BF call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004435C5 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004435C8 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 004435CC mov [esp+0x1C], eax
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 004435D0 mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x004435DA);  // 004435D5 call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 004435DA or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 004435DD lea ecx, [esp+0x14]
    W32(c.esp + 0x4Cu, c.edi);  // 004435E1 mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x004435EA);  // 004435E5 call 0x0011D640
    Push(c, 0x7F7A30u);  // 004435EA push 0x7F7A30
    c.ecx = c.esp + 0x1Cu;  // 004435EF lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004435F8);  // 004435F3 call 0x0011EB50
    Push(c, 0x7F6418u);  // 004435F8 push 0x7F6418
    c.ecx = c.esp + 0x14u;  // 004435FD lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0x2u);  // 00443601 mov dword ptr [esp+0x50], 0x02
    CallAt(c, 0x0011EB50, 0x0044360E);  // 00443609 call 0x0011EB50
    SetLow8(c.ebx, 0x3u);  // 0044360E mov bl, 0x03
    Push(c, 0x7F7A20u);  // 00443610 push 0x7F7A20
    c.ecx = c.esp + 0x18u;  // 00443615 lea ecx, [esp+0x18]
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 00443619 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011EB50, 0x00443622);  // 0044361D call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00443622 xorps xmm0, xmm0
    c.edx = R32(0x921CBCu);  // 00443625 mov edx, [0x00921CBC]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0044362B movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00443631 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00443637 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0044363D movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00443643 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00443649 movss [esp+0x40], xmm0
    c.eax = R32(c.edx + 0x864u);  // 0044364F mov eax, [edx+0x864]
    Push(c, c.eax);  // 00443655 push eax
    c.eax = c.esp + 0x30u;  // 00443656 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0044365A push eax
    c.ecx = c.esp + 0x40u;  // 0044365B lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0044365F push ecx
    c.edx = c.esp + 0x24u;  // 00443660 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00443664 push edx
    c.eax = c.esp + 0x20u;  // 00443665 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00443669 push eax
    c.ecx = c.esp + 0x28u;  // 0044366A lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0044366E push ecx
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 0044366F mov byte ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9222FCu), 0x0044367A);  // 00443674 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 0044367A add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0044367D lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00443681 mov esi, eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00443683 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x0044368C);  // 00443687 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0044368C lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 00443690 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D640, 0x0044369A);  // 00443695 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0044369A lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.edi);  // 0044369E mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x004436A7);  // 004436A2 call 0x0011D640
    Push(c, 0x7F7A30u);  // 004436A7 push 0x7F7A30
    Push(c, c.ecx);  // 004436AC push ecx
    c.eax = c.esp;  // 004436AD mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004436AF mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004436B3 mov [eax], esi
    CallAt(c, 0x0018EC80, 0x004436BA);  // 004436B5 call 0x0018EC80
    c.esp = c.esp + 0x4u;  // 004436BA add esp, 0x04
    c.ecx = c.eax;  // 004436BD mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004436C4);  // 004436BF call 0x0011DD20
    c.edx = c.esp + 0x18u;  // 004436C4 lea edx, [esp+0x18]
    Push(c, 0x7F5148u);  // 004436C8 push 0x7F5148
    Push(c, c.edx);  // 004436CD push edx
    CallAt(c, 0x0011D890, 0x004436D3);  // 004436CE call 0x0011D890
    c.eax = R32(c.eax);  // 004436D3 mov eax, [eax]
    Push(c, c.eax);  // 004436D5 push eax
    Push(c, 0x6730AE8u);  // 004436D6 push 0x6730AE8
    Push(c, c.esi);  // 004436DB push esi
    CallAt(c, R32(0x9221BCu), 0x004436E2);  // 004436DC call [0x009221BC]
    c.eax = c.esp + 0x30u;  // 004436E2 lea eax, [esp+0x30]
    Push(c, c.eax);  // 004436E6 push eax
    Push(c, c.esi);  // 004436E7 push esi
    CallAt(c, R32(0x92287Cu), 0x004436EE);  // 004436E8 call [0x0092287C]
    c.eax = R32(0x921CBCu);  // 004436EE mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x844u);  // 004436F3 mov ecx, [eax+0x844]
    c.esp = c.esp + 0x1Cu;  // 004436F9 add esp, 0x1C
    if (c.ecx == 0x4E43DFD6u) goto loc_00443825;  // 00443702 jz 0x00443825
    LoadSS(c, 0, R32(0x83EBA8u));  // 00443708 movss xmm0, dword ptr [0x0083EBA8]
    c.edi = R32(c.eax + 0x4u);  // 00443710 mov edi, [eax+0x04]
    Push(c, 0x14u);  // 00443713 push 0x14
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00443715 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922928u), 0x00443721);  // 0044371B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00443721 add esp, 0x04
    if (c.eax != c.ebp) {  // 00443726 jz 0x00443748
        c.ecx = R32(c.esp + 0x18u);  // 00443728 mov ecx, [esp+0x18]
        W32(c.eax, 0x7F49ECu);  // 0044372C mov dword ptr [eax], 0x7F49EC
        W32(c.eax + 0x4u, 0x41BC10u);  // 00443732 mov dword ptr [eax+0x04], 0x41BC10
        W32(c.eax + 0x8u, c.edi);  // 00443739 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x4u);  // 0044373C mov dword ptr [eax+0x0C], 0x04
        W32(c.eax + 0x10u, c.ecx);  // 00443743 mov [eax+0x10], ecx
        goto loc_0044374A;  // 00443746 jmp 0x0044374A
    }
    c.eax = 0u;  // 00443748 xor eax, eax
loc_0044374A:
    Push(c, c.ebp);  // 0044374A push ebp
    Push(c, c.eax);  // 0044374B push eax
    Push(c, c.edi);  // 0044374C push edi
    Push(c, c.ebp);  // 0044374D push ebp
    Push(c, c.ebp);  // 0044374E push ebp
    Push(c, c.ebp);  // 0044374F push ebp
    CallAt(c, R32(0x92216Cu), 0x00443756);  // 00443750 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00443756 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 0044375B add esp, 0x18
    if (c.eax != c.ebp) {  // 00443760 jz 0x00443767
        c.eax = c.eax + 0x4u;  // 00443762 add eax, 0x04
        goto loc_00443769;  // 00443765 jmp 0x00443769
    }
    c.eax = 0u;  // 00443767 xor eax, eax
loc_00443769:
    c.edi = R32(c.eax);  // 00443769 mov edi, [eax]
    Push(c, 0xCu);  // 0044376B push 0x0C
    CallAt(c, R32(0x922928u), 0x00443773);  // 0044376D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00443773 add esp, 0x04
    if (c.eax != c.ebp) {  // 00443778 jz 0x0044378C
        W32(c.eax, 0x7F5BA0u);  // 0044377A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x42D800u);  // 00443780 mov dword ptr [eax+0x04], 0x42D800
        W32(c.eax + 0x8u, c.edi);  // 00443787 mov [eax+0x08], edi
        goto loc_0044378E;  // 0044378A jmp 0x0044378E
    }
    c.eax = 0u;  // 0044378C xor eax, eax
loc_0044378E:
    Push(c, c.ebp);  // 0044378E push ebp
    Push(c, c.eax);  // 0044378F push eax
    Push(c, c.edi);  // 00443790 push edi
    Push(c, c.ebp);  // 00443791 push ebp
    Push(c, c.ebp);  // 00443792 push ebp
    Push(c, c.ebp);  // 00443793 push ebp
    CallAt(c, R32(0x92216Cu), 0x0044379A);  // 00443794 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 0044379A mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 0044379F add esp, 0x18
    if (c.eax != c.ebp) {  // 004437A4 jz 0x004437AB
        c.eax = c.eax + 0x4u;  // 004437A6 add eax, 0x04
        goto loc_004437AD;  // 004437A9 jmp 0x004437AD
    }
    c.eax = 0u;  // 004437AB xor eax, eax
loc_004437AD:
    c.edi = R32(c.eax);  // 004437AD mov edi, [eax]
    Push(c, 0xCu);  // 004437AF push 0x0C
    CallAt(c, R32(0x922928u), 0x004437B7);  // 004437B1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004437B7 add esp, 0x04
    if (c.eax != c.ebp) {  // 004437BC jz 0x004437D0
        W32(c.eax, 0x7F5BA0u);  // 004437BE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x434CB0u);  // 004437C4 mov dword ptr [eax+0x04], 0x434CB0
        W32(c.eax + 0x8u, c.edi);  // 004437CB mov [eax+0x08], edi
        goto loc_004437D2;  // 004437CE jmp 0x004437D2
    }
    c.eax = 0u;  // 004437D0 xor eax, eax
loc_004437D2:
    Push(c, c.ebp);  // 004437D2 push ebp
    Push(c, c.eax);  // 004437D3 push eax
    Push(c, c.edi);  // 004437D4 push edi
    Push(c, c.ebp);  // 004437D5 push ebp
    Push(c, c.ebp);  // 004437D6 push ebp
    Push(c, c.ebp);  // 004437D7 push ebp
    CallAt(c, R32(0x92216Cu), 0x004437DE);  // 004437D8 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 004437DE mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 004437E3 add esp, 0x18
    if (c.eax != c.ebp) {  // 004437E8 jz 0x004437EF
        c.eax = c.eax + 0x4u;  // 004437EA add eax, 0x04
        goto loc_004437F1;  // 004437ED jmp 0x004437F1
    }
    c.eax = 0u;  // 004437EF xor eax, eax
loc_004437F1:
    c.edi = R32(c.eax);  // 004437F1 mov edi, [eax]
    Push(c, 0xCu);  // 004437F3 push 0x0C
    CallAt(c, R32(0x922928u), 0x004437FB);  // 004437F5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004437FB add esp, 0x04
    if (c.eax != c.ebp) {  // 00443800 jz 0x00443814
        W32(c.eax, 0x7F5BA0u);  // 00443802 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x41DCF0u);  // 00443808 mov dword ptr [eax+0x04], 0x41DCF0
        W32(c.eax + 0x8u, c.edi);  // 0044380F mov [eax+0x08], edi
        goto loc_00443816;  // 00443812 jmp 0x00443816
    }
    c.eax = 0u;  // 00443814 xor eax, eax
loc_00443816:
    Push(c, c.ebp);  // 00443816 push ebp
    Push(c, c.eax);  // 00443817 push eax
    Push(c, c.edi);  // 00443818 push edi
    Push(c, c.ebp);  // 00443819 push ebp
    Push(c, c.ebp);  // 0044381A push ebp
    Push(c, c.ebp);  // 0044381B push ebp
    CallAt(c, R32(0x92216Cu), 0x00443822);  // 0044381C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00443822 add esp, 0x18
loc_00443825:
    Push(c, 0xBB8u);  // 00443825 push 0xBB8
    Push(c, c.esi);  // 0044382A push esi
    CallAt(c, R32(0x922B94u), 0x00443831);  // 0044382B call [0x00922B94]
    Push(c, c.esi);  // 00443831 push esi
    CallAt(c, R32(0x922880u), 0x00443838);  // 00443832 call [0x00922880]
    c.esp = c.esp + 0xCu;  // 00443838 add esp, 0x0C
    W32(c.esp + 0x20u, c.ebp);  // 0044383B mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 0044383F mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 00443843 mov [esp+0x28], ebp
    c.ebx = 0x5u;  // 00443847 mov ebx, 0x05
    Push(c, 0x7F7A08u);  // 0044384C push 0x7F7A08
    c.ecx = c.esp + 0x1Cu;  // 00443851 lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, c.ebx);  // 00443855 mov [esp+0x50], ebx
    CallAt(c, 0x0011EB50, 0x0044385E);  // 00443859 call 0x0011EB50
    Push(c, c.ebp);  // 0044385E push ebp
    c.edx = c.esp + 0x24u;  // 0044385F lea edx, [esp+0x24]
    Push(c, c.edx);  // 00443863 push edx
    c.eax = 0xD786B4Cu;  // 00443864 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00443869 push eax
    c.eax = c.esp + 0x24u;  // 0044386A lea eax, [esp+0x24]
    Push(c, c.eax);  // 0044386E push eax
    W8(c.esp + 0x5Cu, uint8_t(0x6u));  // 0044386F mov byte ptr [esp+0x5C], 0x06
    CallAt(c, 0x0011F5D0, 0x00443879);  // 00443874 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00443879 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0044387C lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00443880 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00443889);  // 00443884 call 0x0011D640
    c.esp = c.esp - 0xCu;  // 00443889 sub esp, 0x0C
    c.ecx = c.esp;  // 0044388C mov ecx, esp
    c.edx = c.esp + 0x2Cu;  // 0044388E lea edx, [esp+0x2C]
    W32(c.esp + 0x24u, c.esp);  // 00443892 mov [esp+0x24], esp
    Push(c, c.edx);  // 00443896 push edx
    W32(c.ecx, c.ebp);  // 00443897 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 00443899 mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 0044389C mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x004438A4);  // 0044389F call 0x0045C270
    Push(c, c.ecx);  // 004438A4 push ecx
    c.eax = c.esp;  // 004438A5 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004438A7 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 004438AB mov [eax], esi
    CallAt(c, 0x0043FBD0, 0x004438B2);  // 004438AD call 0x0043FBD0
    LoadSS(c, 0, R32(0x83F1F8u));  // 004438B2 movss xmm0, dword ptr [0x0083F1F8]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004438BA movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 004438C0 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, 0x14u);  // 004438C8 push 0x14
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004438CA movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922928u), 0x004438D6);  // 004438D0 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 004438D6 add esp, 0x14
    if (c.eax != c.ebp) {  // 004438DB jz 0x004438FD
        c.ecx = R32(c.esp + 0x18u);  // 004438DD mov ecx, [esp+0x18]
        c.edx = R32(c.esp + 0x14u);  // 004438E1 mov edx, [esp+0x14]
        W32(c.eax, 0x7F4A64u);  // 004438E5 mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x43D4F0u);  // 004438EB mov dword ptr [eax+0x04], 0x43D4F0
        W32(c.eax + 0x8u, c.esi);  // 004438F2 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 004438F5 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 004438F8 mov [eax+0x10], edx
        goto loc_004438FF;  // 004438FB jmp 0x004438FF
    }
    c.eax = 0u;  // 004438FD xor eax, eax
loc_004438FF:
    Push(c, c.ebp);  // 004438FF push ebp
    Push(c, c.eax);  // 00443900 push eax
    Push(c, c.esi);  // 00443901 push esi
    Push(c, c.ebp);  // 00443902 push ebp
    Push(c, c.ebp);  // 00443903 push ebp
    Push(c, c.ebp);  // 00443904 push ebp
    CallAt(c, R32(0x92216Cu), 0x0044390B);  // 00443905 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0044390B add esp, 0x18
    c.eax = 0x485DE552u;  // 0044390E mov eax, 0x485DE552
    Push(c, c.eax);  // 00443913 push eax
    Push(c, c.ecx);  // 00443914 push ecx
    c.eax = c.esp;  // 00443915 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00443917 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0044391B mov [eax], esi
    CallAt(c, 0x0011E570, 0x00443922);  // 0044391D call 0x0011E570
    Push(c, c.esi);  // 00443922 push esi
    CallAt(c, R32(0x922570u), 0x00443929);  // 00443923 call [0x00922570]
    c.ecx = R32(0x921CBCu);  // 00443929 mov ecx, [0x00921CBC]
    c.eax = R32(c.ecx + 0x844u);  // 0044392F mov eax, [ecx+0x844]
    c.esp = c.esp + 0xCu;  // 00443935 add esp, 0x0C
    if (c.eax != 0x4E43DFD6u) {  // 0044393D jz 0x004439C7
        c.eax = 0xF19B8DDAu;  // 00443943 mov eax, 0xF19B8DDA
        Push(c, c.eax);  // 00443948 push eax
        Push(c, c.ecx);  // 00443949 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 0044394A mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 0044394D mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 0044394F mov [esp+0x20], esp
        W32(c.eax, c.ecx);  // 00443953 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0044395A);  // 00443955 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0044395A add esp, 0x08
        Push(c, 0x7F79F0u);  // 0044395D push 0x7F79F0
        c.ecx = c.esp + 0x1Cu;  // 00443962 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x0044396B);  // 00443966 call 0x0011EB50
        Push(c, c.ebp);  // 0044396B push ebp
        Push(c, c.ebp);  // 0044396C push ebp
        Push(c, c.ebp);  // 0044396D push ebp
        c.edx = c.esp + 0x24u;  // 0044396E lea edx, [esp+0x24]
        Push(c, 0xD786B4Cu);  // 00443972 push 0xD786B4C
        Push(c, c.edx);  // 00443977 push edx
        W8(c.esp + 0x60u, uint8_t(0x7u));  // 00443978 mov byte ptr [esp+0x60], 0x07
        CallAt(c, R32(0x9221C4u), 0x00443983);  // 0044397D call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 00443983 add esp, 0x14
        c.ecx = c.esp + 0x18u;  // 00443986 lea ecx, [esp+0x18]
        c.edi = c.eax;  // 0044398A mov edi, eax
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0044398C mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x00443995);  // 00443990 call 0x0011D640
        Push(c, 0x7F79D8u);  // 00443995 push 0x7F79D8
        c.ecx = c.esp + 0x1Cu;  // 0044399A lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x004439A3);  // 0044399E call 0x0011EB50
        Push(c, c.ebp);  // 004439A3 push ebp
        Push(c, c.ebp);  // 004439A4 push ebp
        Push(c, c.ebp);  // 004439A5 push ebp
        c.eax = c.esp + 0x24u;  // 004439A6 lea eax, [esp+0x24]
        Push(c, c.eax);  // 004439AA push eax
        Push(c, c.edi);  // 004439AB push edi
        W8(c.esp + 0x60u, uint8_t(0x8u));  // 004439AC mov byte ptr [esp+0x60], 0x08
        CallAt(c, R32(0x9221DCu), 0x004439B7);  // 004439B1 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 004439B7 add esp, 0x14
        c.ecx = c.esp + 0x18u;  // 004439BA lea ecx, [esp+0x18]
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004439BE mov byte ptr [esp+0x4C], bl
        CallAt(c, 0x0011D640, 0x004439C7);  // 004439C2 call 0x0011D640
    }
    Push(c, 0x7F79CCu);  // 004439C7 push 0x7F79CC
    c.ecx = c.esp + 0x1Cu;  // 004439CC lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004439D5);  // 004439D0 call 0x0011EB50
    Push(c, c.ebp);  // 004439D5 push ebp
    c.ecx = c.esp + 0x1Cu;  // 004439D6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004439DA push ecx
    Push(c, c.esi);  // 004439DB push esi
    W8(c.esp + 0x58u, uint8_t(0x9u));  // 004439DC mov byte ptr [esp+0x58], 0x09
    CallAt(c, R32(0x922548u), 0x004439E7);  // 004439E1 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004439E7 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 004439EA lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004439EE mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x004439F7);  // 004439F2 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 004439F7 mov eax, [0x00921CBC]
    if (R32(c.eax + 0x844u) == 0x4E43DFD6u) goto loc_00443BB8;  // 00443A06 jz 0x00443BB8
    c.edx = R32(c.eax + 0x4u);  // 00443A0C mov edx, [eax+0x04]
    c.ecx = 0xC602EC50u;  // 00443A0F mov ecx, 0xC602EC50
    Push(c, c.ecx);  // 00443A14 push ecx
    Push(c, c.ecx);  // 00443A15 push ecx
    c.ecx = c.esp;  // 00443A16 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00443A18 mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 00443A1C mov [ecx], edx
    CallAt(c, 0x0011E570, 0x00443A23);  // 00443A1E call 0x0011E570
    c.eax = R32(0x921CBCu);  // 00443A23 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00443A28 add esp, 0x08
    if (c.eax != c.ebp) {  // 00443A2D jz 0x00443A34
        c.ecx = c.eax + 0x4u;  // 00443A2F lea ecx, [eax+0x04]
        goto loc_00443A36;  // 00443A32 jmp 0x00443A36
    }
    c.ecx = 0u;  // 00443A34 xor ecx, ecx
loc_00443A36:
    c.eax = 0xE0E566AFu;  // 00443A36 mov eax, 0xE0E566AF
    Push(c, c.eax);  // 00443A3B push eax
    Push(c, c.ecx);  // 00443A3C push ecx
    c.ecx = R32(c.ecx);  // 00443A3D mov ecx, [ecx]
    c.eax = c.esp;  // 00443A3F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00443A41 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00443A45 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00443A4C);  // 00443A47 call 0x0011E570
    c.ecx = R32(0x921CBCu);  // 00443A4C mov ecx, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00443A52 add esp, 0x08
    if (c.ecx != c.ebp) {  // 00443A57 jz 0x00443A5E
        c.ecx = c.ecx + 0x4u;  // 00443A59 add ecx, 0x04
        goto loc_00443A60;  // 00443A5C jmp 0x00443A60
    }
    c.ecx = 0u;  // 00443A5E xor ecx, ecx
loc_00443A60:
    LoadSS(c, 0, R32(0x83EB98u));  // 00443A60 movss xmm0, dword ptr [0x0083EB98]
    Push(c, c.ecx);  // 00443A68 push ecx
    c.eax = c.esp;  // 00443A69 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00443A6B mov [esp+0x1C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 00443A6F movss [eax], xmm0
    c.edx = R32(c.ecx);  // 00443A73 mov edx, [ecx]
    Push(c, c.ecx);  // 00443A75 push ecx
    c.eax = c.esp;  // 00443A76 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00443A78 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 00443A7C mov [eax], edx
    CallAt(c, 0x0041BE80, 0x00443A83);  // 00443A7E call 0x0041BE80
    Push(c, 0x40000000u);  // 00443A83 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00443A8D);  // 00443A88 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00443A8D add esp, 0x0C
    Push(c, 0x7F79B4u);  // 00443A90 push 0x7F79B4
    c.ecx = c.esp + 0x1Cu;  // 00443A95 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00443A9E);  // 00443A99 call 0x0011EB50
    Push(c, c.ebp);  // 00443A9E push ebp
    Push(c, c.ebp);  // 00443A9F push ebp
    Push(c, c.ebp);  // 00443AA0 push ebp
    c.eax = c.esp + 0x24u;  // 00443AA1 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00443AA5 push 0xD786B4C
    Push(c, c.eax);  // 00443AAA push eax
    W8(c.esp + 0x60u, uint8_t(0xAu));  // 00443AAB mov byte ptr [esp+0x60], 0x0A
    CallAt(c, R32(0x9221C4u), 0x00443AB6);  // 00443AB0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00443AB6 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00443AB9 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 00443ABD mov edi, eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00443ABF mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00443AC8);  // 00443AC3 call 0x0011D640
    LoadSS(c, 0, R32(0x922EACu));  // 00443AC8 movss xmm0, dword ptr [0x00922EAC]
    c.edx = R32(0x922EC0u);  // 00443AD0 mov edx, [0x00922EC0]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00443AD6 movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 00443ADC mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 00443AE0 push ecx
    Push(c, c.edx);  // 00443AE1 push edx
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 00443AE2 mov byte ptr [esp+0x1C], 0x00
    c.eax = R32(c.esp + 0x1Cu);  // 00443AE7 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 00443AEB push eax
    Push(c, c.ecx);  // 00443AEC push ecx
    c.eax = c.esp;  // 00443AED mov eax, esp
    W32(c.eax, c.edi);  // 00443AEF mov [eax], edi
    Push(c, c.ecx);  // 00443AF1 push ecx
    c.eax = c.esp;  // 00443AF2 mov eax, esp
    W32(c.eax, c.esi);  // 00443AF4 mov [eax], esi
    CallAt(c, 0x00432A80, 0x00443AFB);  // 00443AF6 call 0x00432A80
    Push(c, 0x3F800000u);  // 00443AFB push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00443B05);  // 00443B00 call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 00443B05 add esp, 0x18
    Push(c, 0x7F7998u);  // 00443B08 push 0x7F7998
    c.ecx = c.esp + 0x1Cu;  // 00443B0D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00443B16);  // 00443B11 call 0x0011EB50
    Push(c, c.eax);  // 00443B16 push eax
    Push(c, c.ecx);  // 00443B17 push ecx
    c.ecx = R32(0x921CBCu);  // 00443B18 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x848u);  // 00443B1E mov edx, [ecx+0x848]
    c.eax = c.esp;  // 00443B24 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00443B26 mov [esp+0x1C], esp
    Push(c, 0x425640u);  // 00443B2A push 0x425640
    Push(c, c.ebp);  // 00443B2F push ebp
    Push(c, c.ebp);  // 00443B30 push ebp
    Push(c, c.ebp);  // 00443B31 push ebp
    Push(c, c.ebp);  // 00443B32 push ebp
    W8(c.esp + 0x68u, uint8_t(0xBu));  // 00443B33 mov byte ptr [esp+0x68], 0x0B
    W32(c.eax, c.edx);  // 00443B38 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x00443B3F);  // 00443B3A call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00443B3F add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 00443B42 lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00443B46 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00443B4F);  // 00443B4A call 0x0011D640
    Push(c, 0x3F800000u);  // 00443B4F push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00443B59);  // 00443B54 call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 00443B59 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 00443B5E add esp, 0x04
    if (c.eax != c.ebp) {  // 00443B63 jz 0x00443B6A
        c.eax = c.eax + 0x4u;  // 00443B65 add eax, 0x04
        goto loc_00443B6C;  // 00443B68 jmp 0x00443B6C
    }
    c.eax = 0u;  // 00443B6A xor eax, eax
loc_00443B6C:
    c.eax = R32(c.eax);  // 00443B6C mov eax, [eax]
    Push(c, 0x8D4BAC3u);  // 00443B6E push 0x8D4BAC3
    Push(c, c.eax);  // 00443B73 push eax
    CallAt(c, R32(0x9221A4u), 0x00443B7A);  // 00443B74 call [0x009221A4]
    c.eax = R32(0x921CBCu);  // 00443B7A mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00443B7F add esp, 0x08
    if (c.eax != c.ebp) {  // 00443B84 jz 0x00443B8B
        c.ecx = c.eax + 0x4u;  // 00443B86 lea ecx, [eax+0x04]
        goto loc_00443B8D;  // 00443B89 jmp 0x00443B8D
    }
    c.ecx = 0u;  // 00443B8B xor ecx, ecx
loc_00443B8D:
    LoadSS(c, 0, R32(0x7F4D98u));  // 00443B8D movss xmm0, dword ptr [0x007F4D98]
    Push(c, c.ecx);  // 00443B95 push ecx
    c.eax = c.esp;  // 00443B96 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00443B98 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00443B9C push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 00443B9D movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 00443BA1 mov ecx, [ecx]
    c.eax = c.esp;  // 00443BA3 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00443BA5 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00443BA9 mov [eax], ecx
    CallAt(c, 0x0041BE80, 0x00443BB0);  // 00443BAB call 0x0041BE80
    c.eax = R32(0x921CBCu);  // 00443BB0 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00443BB5 add esp, 0x08
loc_00443BB8:
    if (c.eax != c.ebp) {  // 00443BBA jz 0x00443BC1
        c.ecx = c.eax + 0x4u;  // 00443BBC lea ecx, [eax+0x04]
        goto loc_00443BC3;  // 00443BBF jmp 0x00443BC3
    }
    c.ecx = 0u;  // 00443BC1 xor ecx, ecx
loc_00443BC3:
    c.edx = R32(c.ecx);  // 00443BC3 mov edx, [ecx]
    c.eax = 0xFFCF34E7u;  // 00443BC5 mov eax, 0xFFCF34E7
    Push(c, c.eax);  // 00443BCA push eax
    Push(c, c.ecx);  // 00443BCB push ecx
    c.eax = c.esp;  // 00443BCC mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00443BCE mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 00443BD2 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00443BD9);  // 00443BD4 call 0x0011E570
    Push(c, 0x318562C7u);  // 00443BD9 push 0x318562C7
    Push(c, c.esi);  // 00443BDE push esi
    CallAt(c, R32(0x9221A4u), 0x00443BE5);  // 00443BDF call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00443BE5 add esp, 0x10
    Push(c, 0x7F6428u);  // 00443BE8 push 0x7F6428
    c.ecx = c.esp + 0x1Cu;  // 00443BED lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00443BF6);  // 00443BF1 call 0x0011EB50
    Push(c, c.ebp);  // 00443BF6 push ebp
    Push(c, c.ebp);  // 00443BF7 push ebp
    Push(c, c.ebp);  // 00443BF8 push ebp
    c.eax = c.esp + 0x24u;  // 00443BF9 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00443BFD push 0xD786B4C
    Push(c, c.eax);  // 00443C02 push eax
    W8(c.esp + 0x60u, uint8_t(0xCu));  // 00443C03 mov byte ptr [esp+0x60], 0x0C
    CallAt(c, R32(0x9221C4u), 0x00443C0E);  // 00443C08 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00443C0E add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00443C11 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 00443C15 mov edi, eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00443C17 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00443C20);  // 00443C1B call 0x0011D640
    Push(c, 0x83AB88u);  // 00443C20 push 0x83AB88
    c.ecx = c.esp + 0x1Cu;  // 00443C25 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00443C2E);  // 00443C29 call 0x0011EB50
    c.ecx = c.esp + 0x2Cu;  // 00443C2E lea ecx, [esp+0x2C]
    Push(c, c.edi);  // 00443C32 push edi
    Push(c, c.ecx);  // 00443C33 push ecx
    W8(c.esp + 0x54u, uint8_t(0xDu));  // 00443C34 mov byte ptr [esp+0x54], 0x0D
    CallAt(c, R32(0x922B20u), 0x00443C3F);  // 00443C39 call [0x00922B20]
    c.edx = R32(c.eax);  // 00443C3F mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 00443C41 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 00443C45 mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 00443C48 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 00443C4C mov edx, [eax+0x08]
    Push(c, c.ebp);  // 00443C4F push ebp
    c.eax = c.esp + 0x44u;  // 00443C50 lea eax, [esp+0x44]
    Push(c, c.eax);  // 00443C54 push eax
    c.ecx = c.esp + 0x28u;  // 00443C55 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00443C59 push ecx
    W32(c.esp + 0x54u, c.edx);  // 00443C5A mov [esp+0x54], edx
    CallAt(c, R32(0x9222F0u), 0x00443C64);  // 00443C5E call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00443C64 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00443C67 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 00443C6B mov edi, eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00443C6D mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00443C76);  // 00443C71 call 0x0011D640
    Push(c, 0x7F50F0u);  // 00443C76 push 0x7F50F0
    Push(c, c.ecx);  // 00443C7B push ecx
    c.eax = c.esp;  // 00443C7C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00443C7E mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 00443C82 mov [eax], edi
    CallAt(c, 0x00197520, 0x00443C89);  // 00443C84 call 0x00197520
    c.esp = c.esp + 0x4u;  // 00443C89 add esp, 0x04
    c.ecx = c.eax;  // 00443C8C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00443C93);  // 00443C8E call 0x0011DD20
    Push(c, 0x7F7980u);  // 00443C93 push 0x7F7980
    c.ecx = c.esp + 0x1Cu;  // 00443C98 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00443CA1);  // 00443C9C call 0x0011EB50
    Push(c, c.ecx);  // 00443CA1 push ecx
    c.edx = c.esp + 0x1Cu;  // 00443CA2 lea edx, [esp+0x1C]
    c.ecx = c.esp;  // 00443CA6 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00443CA8 mov [esp+0x18], esp
    Push(c, c.edx);  // 00443CAC push edx
    W8(c.esp + 0x54u, uint8_t(0xEu));  // 00443CAD mov byte ptr [esp+0x54], 0x0E
    CallAt(c, 0x0011D5E0, 0x00443CB7);  // 00443CB2 call 0x0011D5E0
    Push(c, c.edi);  // 00443CB7 push edi
    CallAt(c, R32(0x922C2Cu), 0x00443CBE);  // 00443CB8 call [0x00922C2C]
    c.esp = c.esp + 0x8u;  // 00443CBE add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00443CC1 lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00443CC5 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x00443CCE);  // 00443CC9 call 0x0011D640
    Push(c, c.esi);  // 00443CCE push esi
    CallAt(c, 0x0011DB20, 0x00443CD4);  // 00443CCF call 0x0011DB20
    c.ebp = c.eax;  // 00443CD4 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 00443CD6 add esp, 0x04
    if (c.ebp == 0) {  // 00443CDB jnz 0x00443CE2
        c.ebp = 0x922E94u;  // 00443CDD mov ebp, 0x922E94
    }
    Push(c, 0xB6525DFu);  // 00443CE2 push 0xB6525DF
    c.ecx = c.ebp;  // 00443CE7 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00443CEE);  // 00443CE9 call 0x0011DB70
    if (c.eax == 0) {  // 00443CF0 jnz 0x00443D04
        c.eax = R32(0x922EC0u);  // 00443CF2 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00443CF7 push eax
        Push(c, 0xB6525DFu);  // 00443CF8 push 0xB6525DF
        c.ecx = c.ebp;  // 00443CFD mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00443D04);  // 00443CFF call 0x0011EA10
    }
    W32(c.eax, 0x0u);  // 00443D04 mov dword ptr [eax], 0x00
    LoadSS(c, 0, R32(0x922EACu));  // 00443D0A movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(0x922EC0u);  // 00443D12 mov ecx, [0x00922EC0]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00443D18 movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 00443D1E mov eax, [esp+0x18]
    Push(c, c.eax);  // 00443D22 push eax
    Push(c, c.ecx);  // 00443D23 push ecx
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 00443D24 mov byte ptr [esp+0x1C], 0x00
    c.edx = R32(c.esp + 0x1Cu);  // 00443D29 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 00443D2D push edx
    Push(c, c.ecx);  // 00443D2E push ecx
    c.eax = c.esp;  // 00443D2F mov eax, esp
    W32(c.eax, c.edi);  // 00443D31 mov [eax], edi
    Push(c, c.ecx);  // 00443D33 push ecx
    c.eax = c.esp;  // 00443D34 mov eax, esp
    W32(c.eax, c.esi);  // 00443D36 mov [eax], esi
    CallAt(c, 0x00432A80, 0x00443D3D);  // 00443D38 call 0x00432A80
    c.eax = R32(0x921CBCu);  // 00443D3D mov eax, [0x00921CBC]
    c.esp = c.esp + 0x14u;  // 00443D42 add esp, 0x14
    if (c.eax != 0) {  // 00443D47 jz 0x00443D4E
        c.eax = c.eax + 0x4u;  // 00443D49 add eax, 0x04
        goto loc_00443D50;  // 00443D4C jmp 0x00443D50
    }
    c.eax = 0u;  // 00443D4E xor eax, eax
loc_00443D50:
    c.eax = R32(c.eax);  // 00443D50 mov eax, [eax]
    Push(c, 0x84DCF0AFu);  // 00443D52 push 0x84DCF0AF
    Push(c, c.eax);  // 00443D57 push eax
    CallAt(c, R32(0x9221A4u), 0x00443D5E);  // 00443D58 call [0x009221A4]
    LoadSS(c, 0, R32(0x83F1F8u));  // 00443D5E movss xmm0, dword ptr [0x0083F1F8]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00443D66 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00443D6C movss xmm0, dword ptr [0x0083EC9C]
    Push(c, 0x14u);  // 00443D74 push 0x14
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00443D76 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922928u), 0x00443D82);  // 00443D7C call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00443D82 add esp, 0x0C
    if (c.eax != 0) {  // 00443D87 jz 0x00443DA9
        c.ecx = R32(c.esp + 0x18u);  // 00443D89 mov ecx, [esp+0x18]
        c.edx = R32(c.esp + 0x14u);  // 00443D8D mov edx, [esp+0x14]
        W32(c.eax, 0x7F4A64u);  // 00443D91 mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x43D4F0u);  // 00443D97 mov dword ptr [eax+0x04], 0x43D4F0
        W32(c.eax + 0x8u, c.esi);  // 00443D9E mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00443DA1 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 00443DA4 mov [eax+0x10], edx
        goto loc_00443DAB;  // 00443DA7 jmp 0x00443DAB
    }
    c.eax = 0u;  // 00443DA9 xor eax, eax
loc_00443DAB:
    Push(c, 0x0u);  // 00443DAB push 0x00
    Push(c, c.eax);  // 00443DAD push eax
    Push(c, c.esi);  // 00443DAE push esi
    Push(c, 0x0u);  // 00443DAF push 0x00
    Push(c, 0x0u);  // 00443DB1 push 0x00
    Push(c, 0x0u);  // 00443DB3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00443DBB);  // 00443DB5 call [0x0092216C]
    c.eax = R32(c.esp + 0x38u);  // 00443DBB mov eax, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 00443DBF add esp, 0x18
    ua = c.eax;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 00443DC4 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua != 0) {  // 00443DCC jz 0x00443DD7
        Push(c, c.eax);  // 00443DCE push eax
        CallAt(c, 0x002F5E10, 0x00443DD4);  // 00443DCF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00443DD4 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 00443DD7 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 00443DDB pop edi
    c.esi = Pop(c);  // 00443DDC pop esi
    c.ebp = Pop(c);  // 00443DDD pop ebp
    W32(c.fs_base, c.ecx);  // 00443DDE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00443DE5 pop ebx
    c.esp = c.esp + 0x40u;  // 00443DE6 add esp, 0x40
    return Ret(c);  // 00443DE9 ret
}

// BroLvl_prologue_Event3House1_WaitTillLoop_4443A0 (004443A0): the texts event3_axis_group1, event3_first_battle_mortar, event3_house1_spawner, PRO_E03L01_BLO_AcrossTheR, event3_house1_explosion, event3_house1_guy, Bip01 Spine1, Pro_E03L02_KEL_InTheBuild, event3_splash_cowbell, artillery_water, event3_first_house_germans_ai, event3_wall1_mortar, targetname, event3_bloomfield_spot1; calls ScriptString_FromText, Scr_StartThread_ent_str_str_i_str_str_PROLOGUE, ScriptString_Release, Scr_WaitTill, BroLvl_prologue_FriendlyChainThink, AeThreadFunctor4_ent_vec_vec_vec_PROLOGUE_Ctor, Scr_StartThread_ent_str_PROLOGUE, Scr_Wait, Scr_StartThread_ent_vec_f_str_PROLOGUE, BroLvl_prologue_Call_425640, Scr_StartThread_ent_str_f_f_PROLOGUE, Mission_Call15C390Then16FA40_Undef, Scr_StartThread_ent_vec_f_f_b_PROLOGUE; the script interface's 0x922928, 0x92216C, 0x9221C4, 0x9221A4, 0x922540, 0x922214, 0x9221DC, 0x922B20, 0x9221CC, 0x922E0C, 0x922D1C, 0x922D14, 0x922D24, 0x922688; a loop; an SEH frame
void BroLvl_prologue_Event3House1_WaitTillLoop_4443A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004443A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004443A6 push 0xFFFFFFFF
    Push(c, 0x33CDB7u);  // 004443A8 push 0x33CDB7
    Push(c, c.eax);  // 004443AD push eax
    c.eax = R32(0x921CBCu);  // 004443AE mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 004443B3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 004443BA sub esp, 0x44
    ua = c.eax;
    Push(c, c.ebp);  // 004443BF push ebp
    Push(c, c.esi);  // 004443C0 push esi
    Push(c, c.edi);  // 004443C1 push edi
    if (ua != 0) {  // 004443C2 jz 0x004443C9
        c.eax = c.eax + 0x4u;  // 004443C4 add eax, 0x04
        goto loc_004443CB;  // 004443C7 jmp 0x004443CB
    }
    c.eax = 0u;  // 004443C9 xor eax, eax
loc_004443CB:
    c.esi = R32(c.eax);  // 004443CB mov esi, [eax]
    Push(c, 0xCu);  // 004443CD push 0x0C
    CallAt(c, R32(0x922928u), 0x004443D5);  // 004443CF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004443D5 add esp, 0x04
    if (c.eax != 0) {  // 004443DA jz 0x004443EE
        W32(c.eax, 0x7F5BA0u);  // 004443DC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x442B60u);  // 004443E2 mov dword ptr [eax+0x04], 0x442B60
        W32(c.eax + 0x8u, c.esi);  // 004443E9 mov [eax+0x08], esi
        goto loc_004443F0;  // 004443EC jmp 0x004443F0
    }
    c.eax = 0u;  // 004443EE xor eax, eax
loc_004443F0:
    Push(c, 0x0u);  // 004443F0 push 0x00
    Push(c, c.eax);  // 004443F2 push eax
    Push(c, c.esi);  // 004443F3 push esi
    Push(c, 0x0u);  // 004443F4 push 0x00
    Push(c, 0x0u);  // 004443F6 push 0x00
    Push(c, 0x0u);  // 004443F8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00444400);  // 004443FA call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00444400 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00444405 add esp, 0x18
    if (c.eax != 0) {  // 0044440A jz 0x00444411
        c.eax = c.eax + 0x4u;  // 0044440C add eax, 0x04
        goto loc_00444413;  // 0044440F jmp 0x00444413
    }
    c.eax = 0u;  // 00444411 xor eax, eax
loc_00444413:
    c.esi = R32(c.eax);  // 00444413 mov esi, [eax]
    Push(c, 0xCu);  // 00444415 push 0x0C
    CallAt(c, R32(0x922928u), 0x0044441D);  // 00444417 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044441D add esp, 0x04
    if (c.eax != 0) {  // 00444422 jz 0x00444436
        W32(c.eax, 0x7F5BA0u);  // 00444424 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x434570u);  // 0044442A mov dword ptr [eax+0x04], 0x434570
        W32(c.eax + 0x8u, c.esi);  // 00444431 mov [eax+0x08], esi
        goto loc_00444438;  // 00444434 jmp 0x00444438
    }
    c.eax = 0u;  // 00444436 xor eax, eax
loc_00444438:
    Push(c, 0x0u);  // 00444438 push 0x00
    Push(c, c.eax);  // 0044443A push eax
    Push(c, c.esi);  // 0044443B push esi
    Push(c, 0x0u);  // 0044443C push 0x00
    Push(c, 0x0u);  // 0044443E push 0x00
    Push(c, 0x0u);  // 00444440 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00444448);  // 00444442 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00444448 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 0044444D add esp, 0x18
    if (c.eax != 0) {  // 00444452 jz 0x00444459
        c.esi = c.eax + 0x4u;  // 00444454 lea esi, [eax+0x04]
        goto loc_0044445B;  // 00444457 jmp 0x0044445B
    }
    c.esi = 0u;  // 00444459 xor esi, esi
loc_0044445B:
    Push(c, 0x7F7B90u);  // 0044445B push 0x7F7B90
    c.ecx = c.esp + 0x14u;  // 00444460 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00444469);  // 00444464 call 0x0011EB50
    Push(c, 0x922E90u);  // 00444469 push 0x922E90
    Push(c, 0x922E90u);  // 0044446E push 0x922E90
    Push(c, 0x922EBCu);  // 00444473 push 0x922EBC
    Push(c, 0x922E90u);  // 00444478 push 0x922E90
    Push(c, c.eax);  // 0044447D push eax
    Push(c, c.ecx);  // 0044447E push ecx
    c.ecx = R32(c.esi);  // 0044447F mov ecx, [esi]
    c.eax = c.esp;  // 00444481 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00444483 mov [esp+0x3C], esp
    Push(c, 0x159530u);  // 00444487 push 0x159530
    Push(c, 0x0u);  // 0044448C push 0x00
    Push(c, 0x0u);  // 0044448E push 0x00
    Push(c, 0x0u);  // 00444490 push 0x00
    Push(c, 0x0u);  // 00444492 push 0x00
    W32(c.esp + 0x84u, 0x0u);  // 00444494 mov dword ptr [esp+0x84], 0x00
    W32(c.eax, c.ecx);  // 0044449F mov [eax], ecx
    CallAt(c, 0x0045AF50, 0x004444A6);  // 004444A1 call 0x0045AF50
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004444A6 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x2Cu;  // 004444A9 add esp, 0x2C
    c.ecx = c.esp + 0x10u;  // 004444AC lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.ebp);  // 004444B0 mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x004444B9);  // 004444B4 call 0x0011D640
    Push(c, 0x7F7B74u);  // 004444B9 push 0x7F7B74
    c.ecx = c.esp + 0x14u;  // 004444BE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004444C7);  // 004444C2 call 0x0011EB50
    Push(c, 0x0u);  // 004444C7 push 0x00
    Push(c, 0x0u);  // 004444C9 push 0x00
    Push(c, 0x0u);  // 004444CB push 0x00
    c.edx = c.esp + 0x1Cu;  // 004444CD lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004444D1 push 0xD786B4C
    Push(c, c.edx);  // 004444D6 push edx
    W32(c.esp + 0x6Cu, 0x1u);  // 004444D7 mov dword ptr [esp+0x6C], 0x01
    CallAt(c, R32(0x9221C4u), 0x004444E5);  // 004444DF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004444E5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004444E8 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004444EC mov esi, eax
    W32(c.esp + 0x58u, c.ebp);  // 004444EE mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x004444F7);  // 004444F2 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 004444F7 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004444FC push eax
    Push(c, c.ecx);  // 004444FD push ecx
    c.eax = c.esp;  // 004444FE mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00444500 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 00444504 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0044450B);  // 00444506 call 0x0011E570
    c.eax = R32(0x921CBCu);  // 0044450B mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00444510 add esp, 0x08
    if (c.eax != 0) {  // 00444515 jz 0x0044451C
        c.ecx = c.eax + 0x4u;  // 00444517 lea ecx, [eax+0x04]
        goto loc_0044451E;  // 0044451A jmp 0x0044451E
    }
    c.ecx = 0u;  // 0044451C xor ecx, ecx
loc_0044451E:
    LoadSS(c, 0, R32(0x7F4DF8u));  // 0044451E movss xmm0, dword ptr [0x007F4DF8]
    Push(c, c.ecx);  // 00444526 push ecx
    c.eax = c.esp;  // 00444527 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00444529 mov [esp+0x28], esp
    Push(c, c.ecx);  // 0044452D push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0044452E movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 00444532 mov ecx, [ecx]
    c.eax = c.esp;  // 00444534 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00444536 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0044453A mov [eax], ecx
    CallAt(c, 0x0041BE80, 0x00444541);  // 0044453C call 0x0041BE80
    c.eax = R32(0x921CBCu);  // 00444541 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00444546 add esp, 0x08
    if (c.eax != 0) {  // 0044454B jz 0x00444552
        c.eax = c.eax + 0x4u;  // 0044454D add eax, 0x04
        goto loc_00444554;  // 00444550 jmp 0x00444554
    }
    c.eax = 0u;  // 00444552 xor eax, eax
loc_00444554:
    LoadSS(c, 0, R32(0x7F7B70u));  // 00444554 movss xmm0, dword ptr [0x007F7B70]
    LoadSS(c, 1, R32(0x7F7B6Cu));  // 0044455C movss xmm1, dword ptr [0x007F7B6C]
    c.esi = R32(c.eax);  // 00444564 mov esi, [eax]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00444566 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 0044456C movss xmm0, dword ptr [0x007E5BF0]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00444574 movss [esp+0x30], xmm0
    c.xmm[0] = X86Xmm{};  // 0044457A xorps xmm0, xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0044457D movss [esp+0x34], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00444583 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7F7B68u));  // 00444589 movss xmm0, dword ptr [0x007F7B68]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00444591 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F7B64u));  // 00444597 movss xmm0, dword ptr [0x007F7B64]
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 0044459F movss [esp+0x38], xmm1
    LoadSS(c, 1, R32(0x7F7B60u));  // 004445A5 movss xmm1, dword ptr [0x007F7B60]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 004445AD movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x83F19Cu));  // 004445B3 movss xmm0, dword ptr [0x0083F19C]
    Push(c, 0x30u);  // 004445BB push 0x30
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 004445BD movss [esp+0x40], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004445C3 movss [esp+0x50], xmm0
    W32(c.esp + 0x14u, c.esi);  // 004445C9 mov [esp+0x14], esi
    CallAt(c, R32(0x922928u), 0x004445D3);  // 004445CD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004445D3 add esp, 0x04
    if (c.eax != 0) {  // 004445D8 jz 0x004445FC
        c.edx = c.esp + 0x2Cu;  // 004445DA lea edx, [esp+0x2C]
        Push(c, c.edx);  // 004445DE push edx
        c.ecx = c.esp + 0x3Cu;  // 004445DF lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 004445E3 push ecx
        c.edx = c.esp + 0x4Cu;  // 004445E4 lea edx, [esp+0x4C]
        Push(c, c.edx);  // 004445E8 push edx
        c.ecx = c.esp + 0x1Cu;  // 004445E9 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004445ED push ecx
        Push(c, 0x42F940u);  // 004445EE push 0x42F940
        c.ecx = c.eax;  // 004445F3 mov ecx, eax
        CallAt(c, 0x00459540, 0x004445FA);  // 004445F5 call 0x00459540
        goto loc_004445FE;  // 004445FA jmp 0x004445FE
    }
    c.eax = 0u;  // 004445FC xor eax, eax
loc_004445FE:
    Push(c, 0x0u);  // 004445FE push 0x00
    Push(c, c.eax);  // 00444600 push eax
    Push(c, c.esi);  // 00444601 push esi
    Push(c, 0x0u);  // 00444602 push 0x00
    Push(c, 0x0u);  // 00444604 push 0x00
    Push(c, 0x0u);  // 00444606 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0044460E);  // 00444608 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0044460E add esp, 0x18
    Push(c, 0x7F7B48u);  // 00444611 push 0x7F7B48
    c.ecx = c.esp + 0x14u;  // 00444616 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0044461F);  // 0044461A call 0x0011EB50
    Push(c, 0x0u);  // 0044461F push 0x00
    Push(c, 0x0u);  // 00444621 push 0x00
    Push(c, 0x0u);  // 00444623 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00444625 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00444629 push 0xD786B4C
    Push(c, c.edx);  // 0044462E push edx
    W32(c.esp + 0x6Cu, 0x2u);  // 0044462F mov dword ptr [esp+0x6C], 0x02
    CallAt(c, R32(0x9221C4u), 0x0044463D);  // 00444637 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0044463D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00444640 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00444644 mov esi, eax
    W32(c.esp + 0x58u, c.ebp);  // 00444646 mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x0044464F);  // 0044464A call 0x0011D640
    Push(c, 0xC34930Du);  // 0044464F push 0xC34930D
    Push(c, c.esi);  // 00444654 push esi
    CallAt(c, R32(0x9221A4u), 0x0044465B);  // 00444655 call [0x009221A4]
    Push(c, c.esi);  // 0044465B push esi
    CallAt(c, R32(0x922540u), 0x00444662);  // 0044465C call [0x00922540]
    c.esp = c.esp + 0xCu;  // 00444662 add esp, 0x0C
    Push(c, 0x7F7B2Cu);  // 00444665 push 0x7F7B2C
    c.ecx = c.esp + 0x14u;  // 0044466A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00444673);  // 0044466E call 0x0011EB50
    Push(c, c.eax);  // 00444673 push eax
    Push(c, c.ecx);  // 00444674 push ecx
    c.ecx = R32(0x921CBCu);  // 00444675 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x848u);  // 0044467B mov edx, [ecx+0x848]
    c.eax = c.esp;  // 00444681 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00444683 mov [esp+0x2C], esp
    Push(c, 0x425640u);  // 00444687 push 0x425640
    Push(c, 0x0u);  // 0044468C push 0x00
    Push(c, 0x0u);  // 0044468E push 0x00
    Push(c, 0x0u);  // 00444690 push 0x00
    Push(c, 0x0u);  // 00444692 push 0x00
    W32(c.esp + 0x74u, 0x3u);  // 00444694 mov dword ptr [esp+0x74], 0x03
    W32(c.eax, c.edx);  // 0044469C mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x004446A3);  // 0044469E call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 004446A3 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 004446A6 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.ebp);  // 004446AA mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x004446B3);  // 004446AE call 0x0011D640
    c.eax = R32(0x921CBCu);  // 004446B3 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 004446BA jz 0x004446C1
        c.eax = c.eax + 0x4u;  // 004446BC add eax, 0x04
        goto loc_004446C3;  // 004446BF jmp 0x004446C3
    }
    c.eax = 0u;  // 004446C1 xor eax, eax
loc_004446C3:
    c.esi = R32(c.eax);  // 004446C3 mov esi, [eax]
    Push(c, 0xCu);  // 004446C5 push 0x0C
    CallAt(c, R32(0x922928u), 0x004446CD);  // 004446C7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004446CD add esp, 0x04
    if (c.eax != 0) {  // 004446D2 jz 0x004446E6
        W32(c.eax, 0x7F5BA0u);  // 004446D4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x43EAA0u);  // 004446DA mov dword ptr [eax+0x04], 0x43EAA0
        W32(c.eax + 0x8u, c.esi);  // 004446E1 mov [eax+0x08], esi
        goto loc_004446E8;  // 004446E4 jmp 0x004446E8
    }
    c.eax = 0u;  // 004446E6 xor eax, eax
loc_004446E8:
    Push(c, 0x0u);  // 004446E8 push 0x00
    Push(c, c.eax);  // 004446EA push eax
    Push(c, c.esi);  // 004446EB push esi
    Push(c, 0x0u);  // 004446EC push 0x00
    Push(c, 0x0u);  // 004446EE push 0x00
    Push(c, 0x0u);  // 004446F0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004446F8);  // 004446F2 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 004446F8 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 004446FD add esp, 0x18
    if (c.eax != 0) {  // 00444702 jz 0x00444709
        c.esi = c.eax + 0x4u;  // 00444704 lea esi, [eax+0x04]
        goto loc_0044470B;  // 00444707 jmp 0x0044470B
    }
    c.esi = 0u;  // 00444709 xor esi, esi
loc_0044470B:
    Push(c, 0x7F7B14u);  // 0044470B push 0x7F7B14
    c.ecx = c.esp + 0x14u;  // 00444710 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00444719);  // 00444714 call 0x0011EB50
    Push(c, c.eax);  // 00444719 push eax
    Push(c, c.ecx);  // 0044471A push ecx
    c.ecx = R32(c.esi);  // 0044471B mov ecx, [esi]
    c.eax = c.esp;  // 0044471D mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0044471F mov [esp+0x2C], esp
    Push(c, 0x42C2D0u);  // 00444723 push 0x42C2D0
    Push(c, 0x0u);  // 00444728 push 0x00
    Push(c, 0x0u);  // 0044472A push 0x00
    Push(c, 0x0u);  // 0044472C push 0x00
    Push(c, 0x0u);  // 0044472E push 0x00
    W32(c.esp + 0x74u, 0x4u);  // 00444730 mov dword ptr [esp+0x74], 0x04
    W32(c.eax, c.ecx);  // 00444738 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0044473F);  // 0044473A call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0044473F add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00444742 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.ebp);  // 00444746 mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x0044474F);  // 0044474A call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 0044474F push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00444759);  // 00444754 call 0x0011E4F0
    c.edx = R32(0x921CBCu);  // 00444759 mov edx, [0x00921CBC]
    W32(c.edx + 0x8C4u, 0x0u);  // 0044475F mov dword ptr [edx+0x8C4], 0x00
    c.eax = R32(0x921CBCu);  // 00444769 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 0044476E add esp, 0x04
    if (c.eax != 0) {  // 00444773 jz 0x0044477A
        c.eax = c.eax + 0x4u;  // 00444775 add eax, 0x04
        goto loc_0044477C;  // 00444778 jmp 0x0044477C
    }
    c.eax = 0u;  // 0044477A xor eax, eax
loc_0044477C:
    c.esi = R32(c.eax);  // 0044477C mov esi, [eax]
    Push(c, 0xCu);  // 0044477E push 0x0C
    CallAt(c, R32(0x922928u), 0x00444786);  // 00444780 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00444786 add esp, 0x04
    if (c.eax != 0) {  // 0044478B jz 0x0044479F
        W32(c.eax, 0x7F5BA0u);  // 0044478D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x41D320u);  // 00444793 mov dword ptr [eax+0x04], 0x41D320
        W32(c.eax + 0x8u, c.esi);  // 0044479A mov [eax+0x08], esi
        goto loc_004447A1;  // 0044479D jmp 0x004447A1
    }
    c.eax = 0u;  // 0044479F xor eax, eax
loc_004447A1:
    Push(c, 0x0u);  // 004447A1 push 0x00
    Push(c, c.eax);  // 004447A3 push eax
    Push(c, c.esi);  // 004447A4 push esi
    Push(c, 0x0u);  // 004447A5 push 0x00
    Push(c, 0x0u);  // 004447A7 push 0x00
    Push(c, 0x0u);  // 004447A9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004447B1);  // 004447AB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004447B1 add esp, 0x18
    Push(c, 0x7F7B00u);  // 004447B4 push 0x7F7B00
    c.ecx = c.esp + 0x14u;  // 004447B9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004447C2);  // 004447BD call 0x0011EB50
    Push(c, 0x0u);  // 004447C2 push 0x00
    Push(c, 0x0u);  // 004447C4 push 0x00
    Push(c, 0x0u);  // 004447C6 push 0x00
    c.eax = c.esp + 0x1Cu;  // 004447C8 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004447CC push 0xD786B4C
    Push(c, c.eax);  // 004447D1 push eax
    W32(c.esp + 0x6Cu, 0x5u);  // 004447D2 mov dword ptr [esp+0x6C], 0x05
    CallAt(c, R32(0x9221C4u), 0x004447E0);  // 004447DA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004447E0 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004447E3 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004447E7 mov esi, eax
    W32(c.esp + 0x58u, c.ebp);  // 004447E9 mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x004447F2);  // 004447ED call 0x0011D640
    Push(c, c.esi);  // 004447F2 push esi
    CallAt(c, R32(0x922214u), 0x004447F9);  // 004447F3 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004447F9 add esp, 0x04
    if (c.eax != 0) {  // 004447FE jz 0x0044487F
        Push(c, 0x7F6214u);  // 00444800 push 0x7F6214
        c.ecx = c.esp + 0x24u;  // 00444805 lea ecx, [esp+0x24]
        CallAt(c, 0x0011EB50, 0x0044480E);  // 00444809 call 0x0011EB50
        LoadSS(c, 0, R32(0x7F6180u));  // 0044480E movss xmm0, dword ptr [0x007F6180]
        Push(c, c.eax);  // 00444816 push eax
        c.ecx = c.esp + 0x14u;  // 00444817 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0044481B push ecx
        c.edx = c.esp + 0x4Cu;  // 0044481C lea edx, [esp+0x4C]
        Push(c, c.edx);  // 00444820 push edx
        Push(c, c.ecx);  // 00444821 push ecx
        c.eax = c.esp;  // 00444822 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 00444824 mov [esp+0x34], esp
        Push(c, 0x132BB0u);  // 00444828 push 0x132BB0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0044482D movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(0x83EB3Cu));  // 00444833 movss xmm0, dword ptr [0x0083EB3C]
        Push(c, 0x0u);  // 0044483B push 0x00
        W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0044483D movss [esp+0x5C], xmm0
        LoadSS(c, 0, R32(0x83EFB4u));  // 00444843 movss xmm0, dword ptr [0x0083EFB4]
        Push(c, 0x0u);  // 0044484B push 0x00
        W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0044484D movss [esp+0x64], xmm0
        c.xmm[0] = X86Xmm{};  // 00444853 xorps xmm0, xmm0
        Push(c, 0x0u);  // 00444856 push 0x00
        Push(c, 0x0u);  // 00444858 push 0x00
        W32(c.esp + 0x7Cu, 0x6u);  // 0044485A mov dword ptr [esp+0x7C], 0x06
        W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00444862 movss [esp+0x70], xmm0
        W32(c.eax, c.esi);  // 00444868 mov [eax], esi
        CallAt(c, 0x0045B220, 0x0044486F);  // 0044486A call 0x0045B220
        c.esp = c.esp + 0x24u;  // 0044486F add esp, 0x24
        c.ecx = c.esp + 0x20u;  // 00444872 lea ecx, [esp+0x20]
        W32(c.esp + 0x58u, c.ebp);  // 00444876 mov [esp+0x58], ebp
        CallAt(c, 0x0011D640, 0x0044487F);  // 0044487A call 0x0011D640
    }
    c.eax = R32(0x921CBCu);  // 0044487F mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00444886 jz 0x0044488D
        c.eax = c.eax + 0x4u;  // 00444888 add eax, 0x04
        goto loc_0044488F;  // 0044488B jmp 0x0044488F
    }
    c.eax = 0u;  // 0044488D xor eax, eax
loc_0044488F:
    c.esi = R32(c.eax);  // 0044488F mov esi, [eax]
    Push(c, 0xCu);  // 00444891 push 0x0C
    CallAt(c, R32(0x922928u), 0x00444899);  // 00444893 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00444899 add esp, 0x04
    if (c.eax != 0) {  // 0044489E jz 0x004448B2
        W32(c.eax, 0x7F5BA0u);  // 004448A0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x41DB80u);  // 004448A6 mov dword ptr [eax+0x04], 0x41DB80
        W32(c.eax + 0x8u, c.esi);  // 004448AD mov [eax+0x08], esi
        goto loc_004448B4;  // 004448B0 jmp 0x004448B4
    }
    c.eax = 0u;  // 004448B2 xor eax, eax
loc_004448B4:
    Push(c, 0x0u);  // 004448B4 push 0x00
    Push(c, c.eax);  // 004448B6 push eax
    Push(c, c.esi);  // 004448B7 push esi
    Push(c, 0x0u);  // 004448B8 push 0x00
    Push(c, 0x0u);  // 004448BA push 0x00
    Push(c, 0x0u);  // 004448BC push 0x00
    CallAt(c, R32(0x92216Cu), 0x004448C4);  // 004448BE call [0x0092216C]
    Push(c, 0x40400000u);  // 004448C4 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x004448CE);  // 004448C9 call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 004448CE add esp, 0x18
    c.ecx = c.esp;  // 004448D1 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004448D3 mov [esp+0x28], esp
    Push(c, 0x7F7AE4u);  // 004448D7 push 0x7F7AE4
    CallAt(c, 0x0011EB50, 0x004448E1);  // 004448DC call 0x0011EB50
    Push(c, c.ecx);  // 004448E1 push ecx
    c.ecx = R32(0x921CBCu);  // 004448E2 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x840u);  // 004448E8 mov edx, [ecx+0x840]
    c.eax = c.esp;  // 004448EE mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004448F0 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 004448F4 mov [eax], edx
    CallAt(c, 0x00425640, 0x004448FB);  // 004448F6 call 0x00425640
    c.esp = c.esp + 0x8u;  // 004448FB add esp, 0x08
    Push(c, 0x7F7ACCu);  // 004448FE push 0x7F7ACC
    c.ecx = c.esp + 0x14u;  // 00444903 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0044490C);  // 00444907 call 0x0011EB50
    Push(c, 0x0u);  // 0044490C push 0x00
    Push(c, 0x0u);  // 0044490E push 0x00
    Push(c, 0x0u);  // 00444910 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00444912 lea eax, [esp+0x1C]
    Push(c, 0x93C97595u);  // 00444916 push 0x93C97595
    Push(c, c.eax);  // 0044491B push eax
    W32(c.esp + 0x6Cu, 0x7u);  // 0044491C mov dword ptr [esp+0x6C], 0x07
    CallAt(c, R32(0x9221C4u), 0x0044492A);  // 00444924 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0044492A add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0044492D lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00444931 mov esi, eax
    W32(c.esp + 0x58u, c.ebp);  // 00444933 mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x0044493C);  // 00444937 call 0x0011D640
    Push(c, 0x7F7ABCu);  // 0044493C push 0x7F7ABC
    c.ecx = c.esp + 0x14u;  // 00444941 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0044494A);  // 00444945 call 0x0011EB50
    Push(c, 0x0u);  // 0044494A push 0x00
    Push(c, 0x0u);  // 0044494C push 0x00
    Push(c, 0x0u);  // 0044494E push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00444950 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00444954 push ecx
    Push(c, c.esi);  // 00444955 push esi
    W32(c.esp + 0x6Cu, 0x8u);  // 00444956 mov dword ptr [esp+0x6C], 0x08
    CallAt(c, R32(0x9221DCu), 0x00444964);  // 0044495E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00444964 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00444967 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.ebp);  // 0044496B mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x00444974);  // 0044496F call 0x0011D640
    c.ecx = R32(0x921CBCu);  // 00444974 mov ecx, [0x00921CBC]
    c.eax = R32(c.ecx + 0x8C4u);  // 0044497A mov eax, [ecx+0x8C4]
    ua = c.eax;
    c.esi = 0x14u;  // 00444982 mov esi, 0x14
    if (ua != 0) goto loc_004449B0;  // 00444987 jnz 0x004449B0
    c.esp = c.esp;  // 00444989 lea esp, [esp]
loc_00444990:
    Push(c, 0x3F800000u);  // 00444990 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0044499A);  // 00444995 call 0x0011E4F0
    c.ecx = R32(0x921CBCu);  // 0044499A mov ecx, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 004449A0 add esp, 0x04
    c.esi = c.esi - 1u;  // 004449A3 dec esi
    if (c.esi == 0) goto loc_004449B0;  // 004449A4 jz 0x004449B0
    c.eax = R32(c.ecx + 0x8C4u);  // 004449A6 mov eax, [ecx+0x8C4]
    if (c.eax == 0) goto loc_00444990;  // 004449AE jz 0x00444990
loc_004449B0:
    if (c.ecx != 0) {  // 004449B2 jz 0x004449B9
        c.eax = c.ecx + 0x4u;  // 004449B4 lea eax, [ecx+0x04]
        goto loc_004449BB;  // 004449B7 jmp 0x004449BB
    }
    c.eax = 0u;  // 004449B9 xor eax, eax
loc_004449BB:
    c.eax = R32(c.eax);  // 004449BB mov eax, [eax]
    Push(c, 0x546F1B91u);  // 004449BD push 0x546F1B91
    Push(c, c.eax);  // 004449C2 push eax
    CallAt(c, R32(0x9221A4u), 0x004449C9);  // 004449C3 call [0x009221A4]
    c.eax = R32(0x921CBCu);  // 004449C9 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 004449CE add esp, 0x08
    if (c.eax != 0) {  // 004449D3 jz 0x004449DA
        c.esi = c.eax + 0x4u;  // 004449D5 lea esi, [eax+0x04]
        goto loc_004449DC;  // 004449D8 jmp 0x004449DC
    }
    c.esi = 0u;  // 004449DA xor esi, esi
loc_004449DC:
    Push(c, 0x7F7B90u);  // 004449DC push 0x7F7B90
    c.ecx = c.esp + 0x24u;  // 004449E1 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004449EA);  // 004449E5 call 0x0011EB50
    c.edx = R32(c.esi);  // 004449EA mov edx, [esi]
    Push(c, c.eax);  // 004449EC push eax
    Push(c, c.ecx);  // 004449ED push ecx
    c.eax = c.esp;  // 004449EE mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004449F0 mov [esp+0x2C], esp
    Push(c, 0x13C0D0u);  // 004449F4 push 0x13C0D0
    Push(c, 0x0u);  // 004449F9 push 0x00
    Push(c, 0x0u);  // 004449FB push 0x00
    Push(c, 0x0u);  // 004449FD push 0x00
    Push(c, 0x0u);  // 004449FF push 0x00
    W32(c.esp + 0x74u, 0x9u);  // 00444A01 mov dword ptr [esp+0x74], 0x09
    W32(c.eax, c.edx);  // 00444A09 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x00444A10);  // 00444A0B call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00444A10 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 00444A13 lea ecx, [esp+0x20]
    W32(c.esp + 0x58u, c.ebp);  // 00444A17 mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x00444A20);  // 00444A1B call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00444A20 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00444A27 jz 0x00444A2E
        c.esi = c.eax + 0x4u;  // 00444A29 lea esi, [eax+0x04]
        goto loc_00444A30;  // 00444A2C jmp 0x00444A30
    }
    c.esi = 0u;  // 00444A2E xor esi, esi
loc_00444A30:
    Push(c, 0x7F7B90u);  // 00444A30 push 0x7F7B90
    c.ecx = c.esp + 0x28u;  // 00444A35 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00444A3E);  // 00444A39 call 0x0011EB50
    LoadSS(c, 0, R32(0x83ECE8u));  // 00444A3E movss xmm0, dword ptr [0x0083ECE8]
    c.ecx = c.esp + 0x20u;  // 00444A46 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00444A4A push ecx
    c.edx = c.esp + 0x14u;  // 00444A4B lea edx, [esp+0x14]
    Push(c, c.edx);  // 00444A4F push edx
    Push(c, c.eax);  // 00444A50 push eax
    Push(c, c.ecx);  // 00444A51 push ecx
    c.ecx = R32(c.esi);  // 00444A52 mov ecx, [esi]
    c.eax = c.esp;  // 00444A54 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00444A56 mov [esp+0x38], esp
    Push(c, 0x4309B0u);  // 00444A5A push 0x4309B0
    Push(c, 0x0u);  // 00444A5F push 0x00
    Push(c, 0x0u);  // 00444A61 push 0x00
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00444A63 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00444A69 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, 0x0u);  // 00444A71 push 0x00
    Push(c, 0x0u);  // 00444A73 push 0x00
    W32(c.esp + 0x7Cu, 0xAu);  // 00444A75 mov dword ptr [esp+0x7C], 0x0A
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00444A7D movss [esp+0x34], xmm0
    W32(c.eax, c.ecx);  // 00444A83 mov [eax], ecx
    CallAt(c, 0x0045B190, 0x00444A8A);  // 00444A85 call 0x0045B190
    c.esp = c.esp + 0x24u;  // 00444A8A add esp, 0x24
    c.ecx = c.esp + 0x24u;  // 00444A8D lea ecx, [esp+0x24]
    W32(c.esp + 0x58u, c.ebp);  // 00444A91 mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x00444A9A);  // 00444A95 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00444A9A mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00444AA1 jz 0x00444AA8
        c.eax = c.eax + 0x4u;  // 00444AA3 add eax, 0x04
        goto loc_00444AAA;  // 00444AA6 jmp 0x00444AAA
    }
    c.eax = 0u;  // 00444AA8 xor eax, eax
loc_00444AAA:
    c.eax = R32(c.eax);  // 00444AAA mov eax, [eax]
    Push(c, 0x4E7DAD4Eu);  // 00444AAC push 0x4E7DAD4E
    Push(c, c.eax);  // 00444AB1 push eax
    CallAt(c, R32(0x9221A4u), 0x00444AB8);  // 00444AB2 call [0x009221A4]
    Push(c, 0x3F800000u);  // 00444AB8 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00444AC2);  // 00444ABD call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 00444AC2 mov eax, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 00444AC7 add esp, 0x0C
    if (c.eax != 0) {  // 00444ACC jz 0x00444AD3
        c.esi = c.eax + 0x4u;  // 00444ACE lea esi, [eax+0x04]
        goto loc_00444AD5;  // 00444AD1 jmp 0x00444AD5
    }
    c.esi = 0u;  // 00444AD3 xor esi, esi
loc_00444AD5:
    Push(c, 0x7F7A9Cu);  // 00444AD5 push 0x7F7A9C
    c.ecx = c.esp + 0x14u;  // 00444ADA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00444AE3);  // 00444ADE call 0x0011EB50
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00444AE3 movss xmm0, dword ptr [0x0083EC9C]
    c.edx = c.esp + 0x24u;  // 00444AEB lea edx, [esp+0x24]
    Push(c, c.edx);  // 00444AEF push edx
    c.edx = R32(c.esi);  // 00444AF0 mov edx, [esi]
    c.ecx = c.esp + 0x24u;  // 00444AF2 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00444AF6 push ecx
    Push(c, c.eax);  // 00444AF7 push eax
    Push(c, c.ecx);  // 00444AF8 push ecx
    c.eax = c.esp;  // 00444AF9 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00444AFB mov [esp+0x38], esp
    Push(c, 0x4309B0u);  // 00444AFF push 0x4309B0
    Push(c, 0x0u);  // 00444B04 push 0x00
    Push(c, 0x0u);  // 00444B06 push 0x00
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00444B08 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00444B0E movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x0u);  // 00444B16 push 0x00
    Push(c, 0x0u);  // 00444B18 push 0x00
    W32(c.esp + 0x7Cu, 0xBu);  // 00444B1A mov dword ptr [esp+0x7C], 0x0B
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00444B22 movss [esp+0x44], xmm0
    W32(c.eax, c.edx);  // 00444B28 mov [eax], edx
    CallAt(c, 0x0045B190, 0x00444B2F);  // 00444B2A call 0x0045B190
    c.esp = c.esp + 0x24u;  // 00444B2F add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 00444B32 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.ebp);  // 00444B36 mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x00444B3F);  // 00444B3A call 0x0011D640
    Push(c, 0x7F7A88u);  // 00444B3F push 0x7F7A88
    c.ecx = c.esp + 0x14u;  // 00444B44 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00444B4D);  // 00444B48 call 0x0011EB50
    Push(c, 0x0u);  // 00444B4D push 0x00
    Push(c, 0x0u);  // 00444B4F push 0x00
    Push(c, 0x0u);  // 00444B51 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00444B53 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00444B57 push 0xD786B4C
    Push(c, c.eax);  // 00444B5C push eax
    W32(c.esp + 0x6Cu, 0xCu);  // 00444B5D mov dword ptr [esp+0x6C], 0x0C
    CallAt(c, R32(0x9221C4u), 0x00444B6B);  // 00444B65 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00444B6B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00444B6E lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00444B72 mov esi, eax
    W32(c.esp + 0x58u, c.ebp);  // 00444B74 mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x00444B7D);  // 00444B78 call 0x0011D640
    c.eax = 0xD4F7F8B4u;  // 00444B7D mov eax, 0xD4F7F8B4
    Push(c, c.eax);  // 00444B82 push eax
    Push(c, c.ecx);  // 00444B83 push ecx
    c.eax = c.esp;  // 00444B84 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00444B86 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 00444B8A mov [eax], esi
    CallAt(c, 0x00171450, 0x00444B91);  // 00444B8C call 0x00171450
    Push(c, 0x3FC00000u);  // 00444B91 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x00444B9B);  // 00444B96 call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 00444B9B mov eax, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 00444BA0 add esp, 0x0C
    if (c.eax != 0) {  // 00444BA5 jz 0x00444BAC
        c.edi = c.eax + 0x4u;  // 00444BA7 lea edi, [eax+0x04]
        goto loc_00444BAE;  // 00444BAA jmp 0x00444BAE
    }
    c.edi = 0u;  // 00444BAC xor edi, edi
loc_00444BAE:
    LoadSS(c, 0, R32(0x83EBA8u));  // 00444BAE movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp + 0x38u;  // 00444BB6 lea ecx, [esp+0x38]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00444BBA movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83ED04u));  // 00444BC0 movss xmm0, dword ptr [0x0083ED04]
    Push(c, c.esi);  // 00444BC8 push esi
    Push(c, c.ecx);  // 00444BC9 push ecx
    W8(c.esp + 0x17u, uint8_t(0x1u));  // 00444BCA mov byte ptr [esp+0x17], 0x01
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00444BCF movss [esp+0x28], xmm0
    CallAt(c, R32(0x922B20u), 0x00444BDB);  // 00444BD5 call [0x00922B20]
    c.edx = R32(c.eax);  // 00444BDB mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00444BDD mov ecx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 00444BE0 add esp, 0x08
    W32(c.esp + 0x44u, c.edx);  // 00444BE3 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0x8u);  // 00444BE7 mov edx, [eax+0x08]
    W32(c.esp + 0x48u, c.ecx);  // 00444BEA mov [esp+0x48], ecx
    c.eax = c.esp + 0xFu;  // 00444BEE lea eax, [esp+0x0F]
    Push(c, c.eax);  // 00444BF2 push eax
    c.ecx = c.esp + 0x28u;  // 00444BF3 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00444BF7 push ecx
    W32(c.esp + 0x54u, c.edx);  // 00444BF8 mov [esp+0x54], edx
    c.edx = c.esp + 0x28u;  // 00444BFC lea edx, [esp+0x28]
    Push(c, c.edx);  // 00444C00 push edx
    c.eax = c.esp + 0x50u;  // 00444C01 lea eax, [esp+0x50]
    Push(c, c.eax);  // 00444C05 push eax
    Push(c, c.ecx);  // 00444C06 push ecx
    c.ecx = R32(c.edi);  // 00444C07 mov ecx, [edi]
    c.eax = c.esp;  // 00444C09 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00444C0B mov [esp+0x3C], esp
    Push(c, 0x425700u);  // 00444C0F push 0x425700
    Push(c, 0x0u);  // 00444C14 push 0x00
    Push(c, 0x0u);  // 00444C16 push 0x00
    Push(c, 0x0u);  // 00444C18 push 0x00
    Push(c, 0x0u);  // 00444C1A push 0x00
    W32(c.eax, c.ecx);  // 00444C1C mov [eax], ecx
    CallAt(c, 0x0045B080, 0x00444C23);  // 00444C1E call 0x0045B080
    c.eax = R32(0x921CBCu);  // 00444C23 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x28u;  // 00444C28 add esp, 0x28
    if (c.eax != 0) {  // 00444C2D jz 0x00444C34
        c.ecx = c.eax + 0x4u;  // 00444C2F lea ecx, [eax+0x04]
        goto loc_00444C36;  // 00444C32 jmp 0x00444C36
    }
    c.ecx = 0u;  // 00444C34 xor ecx, ecx
loc_00444C36:
    LoadSS(c, 0, R32(0x7F4DE8u));  // 00444C36 movss xmm0, dword ptr [0x007F4DE8]
    Push(c, c.ecx);  // 00444C3E push ecx
    c.eax = c.esp;  // 00444C3F mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00444C41 mov [esp+0x2C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 00444C45 movss [eax], xmm0
    c.edx = R32(c.ecx);  // 00444C49 mov edx, [ecx]
    Push(c, c.ecx);  // 00444C4B push ecx
    c.eax = c.esp;  // 00444C4C mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00444C4E mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 00444C52 mov [eax], edx
    CallAt(c, 0x0041BE80, 0x00444C59);  // 00444C54 call 0x0041BE80
    c.esp = c.esp + 0x8u;  // 00444C59 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00444C5C push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00444C61 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00444C6A);  // 00444C65 call 0x0011EB50
    Push(c, 0x7F5ED0u);  // 00444C6A push 0x7F5ED0
    c.ecx = c.esp + 0x18u;  // 00444C6F lea ecx, [esp+0x18]
    W32(c.esp + 0x5Cu, 0xDu);  // 00444C73 mov dword ptr [esp+0x5C], 0x0D
    CallAt(c, 0x0011EB50, 0x00444C80);  // 00444C7B call 0x0011EB50
    Push(c, 0x0u);  // 00444C80 push 0x00
    Push(c, 0x0u);  // 00444C82 push 0x00
    c.eax = c.esp + 0x20u;  // 00444C84 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00444C88 push eax
    c.ecx = c.esp + 0x20u;  // 00444C89 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00444C8D push ecx
    W8(c.esp + 0x68u, uint8_t(0xEu));  // 00444C8E mov byte ptr [esp+0x68], 0x0E
    CallAt(c, R32(0x9221CCu), 0x00444C99);  // 00444C93 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00444C99 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x1Cu, c.eax);  // 00444C9E mov [esp+0x1C], eax
    if (ua == ub) {  // 00444CA2 jnz 0x00444CAC
        W32(c.esp + 0x1Cu, 0x0u);  // 00444CA4 mov dword ptr [esp+0x1C], 0x00
    }
    c.ecx = c.esp + 0x14u;  // 00444CAC lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0xDu));  // 00444CB0 mov byte ptr [esp+0x58], 0x0D
    CallAt(c, 0x0011D640, 0x00444CBA);  // 00444CB5 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00444CBA lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.ebp);  // 00444CBE mov [esp+0x58], ebp
    CallAt(c, 0x0011D640, 0x00444CC7);  // 00444CC2 call 0x0011D640
    c.edx = R32(0x921CBCu);  // 00444CC7 mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x848u);  // 00444CCD mov eax, [edx+0x848]
    Push(c, 0x1u);  // 00444CD3 push 0x01
    Push(c, c.eax);  // 00444CD5 push eax
    CallAt(c, R32(0x922E0Cu), 0x00444CDC);  // 00444CD6 call [0x00922E0C]
    c.ecx = R32(0x921CBCu);  // 00444CDC mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x848u);  // 00444CE2 mov edx, [ecx+0x848]
    Push(c, 0x0u);  // 00444CE8 push 0x00
    Push(c, c.edx);  // 00444CEA push edx
    CallAt(c, R32(0x922D1Cu), 0x00444CF1);  // 00444CEB call [0x00922D1C]
    c.eax = R32(0x921CBCu);  // 00444CF1 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x848u);  // 00444CF6 mov ecx, [eax+0x848]
    Push(c, 0x1u);  // 00444CFC push 0x01
    Push(c, c.ecx);  // 00444CFE push ecx
    CallAt(c, R32(0x922D14u), 0x00444D05);  // 00444CFF call [0x00922D14]
    c.edx = R32(0x921CBCu);  // 00444D05 mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x848u);  // 00444D0B mov eax, [edx+0x848]
    Push(c, 0x0u);  // 00444D11 push 0x00
    Push(c, c.eax);  // 00444D13 push eax
    CallAt(c, R32(0x922D24u), 0x00444D1A);  // 00444D14 call [0x00922D24]
    c.edx = R32(0x921CBCu);  // 00444D1A mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x848u);  // 00444D20 mov eax, [edx+0x848]
    c.ecx = c.esp + 0x3Cu;  // 00444D26 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00444D2A push ecx
    Push(c, c.eax);  // 00444D2B push eax
    CallAt(c, R32(0x922688u), 0x00444D32);  // 00444D2C call [0x00922688]
    c.ecx = R32(c.esp + 0x78u);  // 00444D32 mov ecx, [esp+0x78]
    c.esp = c.esp + 0x28u;  // 00444D36 add esp, 0x28
    c.edi = Pop(c);  // 00444D39 pop edi
    c.esi = Pop(c);  // 00444D3A pop esi
    W32(c.fs_base, c.ecx);  // 00444D3B mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00444D42 pop ebp
    c.esp = c.esp + 0x50u;  // 00444D43 add esp, 0x50
    return Ret(c);  // 00444D46 ret
}

// BroLvl_prologue_Event5Bombers_WaitTillLoop_44515D (0044515D): a piece of BroLvl_prologue_Event5Bombers (+0x19D); the texts Bombers_Detail, Bombers_Bombs, script_model, v_a20, Bomber_Dive; calls DynArray_Resize4_PROLOGUE, ScriptString_Release, Scr_WaitTill, ScriptString_FromText, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetArrayCopy, Scr_Wait, ScrField_hce29c482, DynArray_Resize, Scr_Alloc, Scr_Free; the script interface's 0x9221E4, 0x92222C, 0x9222F0, 0x922928, 0x92216C, 0x922548, 0x922230; a loop
void BroLvl_prologue_Event5Bombers_WaitTillLoop_44515D(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0044515D lea ecx, [ecx]
    c.esi = R32(c.eax);  // 00445160 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 00445165 jnbe 0x00445172
        Push(c, 0x4u);  // 00445167 push 0x04
        Push(c, 0x1u);  // 00445169 push 0x01
        c.ecx = c.esi;  // 0044516B mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00445172);  // 0044516D call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 00445172 mov esi, [esi]
    Push(c, c.ebp);  // 00445174 push ebp
    Push(c, c.ebp);  // 00445175 push ebp
    Push(c, 0xAC6B7235u);  // 00445176 push 0xAC6B7235
    c.eax = c.esp + 0x24u;  // 0044517B lea eax, [esp+0x24]
    Push(c, c.eax);  // 0044517F push eax
    Push(c, c.edi);  // 00445180 push edi
    CallAt(c, R32(0x9221E4u), 0x00445187);  // 00445181 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00445187 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0044518A lea ecx, [esp+0x18]
    W32(c.esi, c.eax);  // 0044518E mov [esi], eax
    W8(c.esp + 0x98u, uint8_t(0x0u));  // 00445190 mov byte ptr [esp+0x98], 0x00
    CallAt(c, 0x0011D640, 0x0044519D);  // 00445198 call 0x0011D640
    c.eax = 0xAC6B7235u;  // 0044519D mov eax, 0xAC6B7235
    Push(c, c.eax);  // 004451A2 push eax
    Push(c, c.ecx);  // 004451A3 push ecx
    c.eax = c.esp;  // 004451A4 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004451A6 mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 004451AA mov [eax], edi
    CallAt(c, 0x0011E570, 0x004451B1);  // 004451AC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004451B1 add esp, 0x08
    Push(c, 0x7F7C18u);  // 004451B4 push 0x7F7C18
    c.ecx = c.esp + 0x1Cu;  // 004451B9 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004451C2);  // 004451BD call 0x0011EB50
    c.ebx = 0x5u;  // 004451C2 mov ebx, 0x05
    Push(c, c.edi);  // 004451C7 push edi
    W8(c.esp + 0x9Cu, uint8_t((c.ebx & 0xFF)));  // 004451C8 mov byte ptr [esp+0x9C], bl
    CallAt(c, 0x0011DB20, 0x004451D4);  // 004451CF call 0x0011DB20
    c.esi = c.eax;  // 004451D4 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004451D6 add esp, 0x04
    if (c.esi == c.ebp) {  // 004451DB jnz 0x004451E2
        c.esi = 0x922E94u;  // 004451DD mov esi, 0x922E94
    }
    Push(c, 0x78250ED9u);  // 004451E2 push 0x78250ED9
    c.ecx = c.esi;  // 004451E7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004451EE);  // 004451E9 call 0x0011DB70
    if (c.eax == c.ebp) {  // 004451F0 jnz 0x00445230
        W32(c.esp + 0x84u, c.ebp);  // 004451F2 mov [esp+0x84], ebp
        W32(c.esp + 0x88u, c.ebp);  // 004451F9 mov [esp+0x88], ebp
        W32(c.esp + 0x8Cu, c.ebp);  // 00445200 mov [esp+0x8C], ebp
        c.ecx = c.esp + 0x84u;  // 00445207 lea ecx, [esp+0x84]
        Push(c, c.ecx);  // 0044520E push ecx
        Push(c, 0x78250ED9u);  // 0044520F push 0x78250ED9
        c.ecx = c.esi;  // 00445214 mov ecx, esi
        W8(c.esp + 0xA0u, uint8_t(0x6u));  // 00445216 mov byte ptr [esp+0xA0], 0x06
        CallAt(c, 0x0045CBA0, 0x00445223);  // 0044521E call 0x0045CBA0
        W8(c.esp + 0x98u, uint8_t((c.ebx & 0xFF)));  // 00445223 mov byte ptr [esp+0x98], bl
        c.ebx = c.ebx;  // 0044522A lea ebx, [ebx]
    }
    c.esi = R32(c.eax);  // 00445230 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 00445236 jnbe 0x00445242
        Push(c, c.ebx);  // 00445238 push ebx
        Push(c, 0x2u);  // 00445239 push 0x02
        c.ecx = c.esi;  // 0044523B mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00445242);  // 0044523D call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 00445242 mov esi, [esi]
    Push(c, c.ebp);  // 00445244 push ebp
    Push(c, c.ebp);  // 00445245 push ebp
    Push(c, 0xAC6B7236u);  // 00445246 push 0xAC6B7236
    c.edx = c.esp + 0x24u;  // 0044524B lea edx, [esp+0x24]
    Push(c, c.edx);  // 0044524F push edx
    Push(c, c.edi);  // 00445250 push edi
    c.esi = c.esi + 0x4u;  // 00445251 add esi, 0x04
    CallAt(c, R32(0x9221E4u), 0x0044525A);  // 00445254 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0044525A add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0044525D lea ecx, [esp+0x18]
    W32(c.esi, c.eax);  // 00445261 mov [esi], eax
    W8(c.esp + 0x98u, uint8_t(0x0u));  // 00445263 mov byte ptr [esp+0x98], 0x00
    CallAt(c, 0x0011D640, 0x00445270);  // 0044526B call 0x0011D640
    c.eax = 0xAC6B7236u;  // 00445270 mov eax, 0xAC6B7236
    Push(c, c.eax);  // 00445275 push eax
    Push(c, c.ecx);  // 00445276 push ecx
    c.eax = c.esp;  // 00445277 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00445279 mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 0044527D mov [eax], edi
    CallAt(c, 0x0011E570, 0x00445284);  // 0044527F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00445284 add esp, 0x08
    Push(c, 0x7F7C08u);  // 00445287 push 0x7F7C08
    c.ecx = c.esp + 0x1Cu;  // 0044528C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00445295);  // 00445290 call 0x0011EB50
    SetLow8(c.ebx, 0x7u);  // 00445295 mov bl, 0x07
    Push(c, c.edi);  // 00445297 push edi
    W8(c.esp + 0x9Cu, uint8_t((c.ebx & 0xFF)));  // 00445298 mov byte ptr [esp+0x9C], bl
    CallAt(c, 0x0011DB20, 0x004452A4);  // 0044529F call 0x0011DB20
    c.esi = c.eax;  // 004452A4 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004452A6 add esp, 0x04
    if (c.esi == c.ebp) {  // 004452AB jnz 0x004452B2
        c.esi = 0x922E94u;  // 004452AD mov esi, 0x922E94
    }
    Push(c, 0x78250ED9u);  // 004452B2 push 0x78250ED9
    c.ecx = c.esi;  // 004452B7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004452BE);  // 004452B9 call 0x0011DB70
    if (c.eax == c.ebp) {  // 004452C0 jnz 0x00445300
        W32(c.esp + 0x84u, c.ebp);  // 004452C2 mov [esp+0x84], ebp
        W32(c.esp + 0x88u, c.ebp);  // 004452C9 mov [esp+0x88], ebp
        W32(c.esp + 0x8Cu, c.ebp);  // 004452D0 mov [esp+0x8C], ebp
        c.eax = c.esp + 0x84u;  // 004452D7 lea eax, [esp+0x84]
        Push(c, c.eax);  // 004452DE push eax
        Push(c, 0x78250ED9u);  // 004452DF push 0x78250ED9
        c.ecx = c.esi;  // 004452E4 mov ecx, esi
        W8(c.esp + 0xA0u, uint8_t(0x8u));  // 004452E6 mov byte ptr [esp+0xA0], 0x08
        CallAt(c, 0x0045CBA0, 0x004452F3);  // 004452EE call 0x0045CBA0
        W8(c.esp + 0x98u, uint8_t((c.ebx & 0xFF)));  // 004452F3 mov byte ptr [esp+0x98], bl
        c.ebx = c.ebx;  // 004452FA lea ebx, [ebx]
    }
    c.esi = R32(c.eax);  // 00445300 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 00445306 jnbe 0x00445313
        Push(c, 0x6u);  // 00445308 push 0x06
        Push(c, 0x3u);  // 0044530A push 0x03
        c.ecx = c.esi;  // 0044530C mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00445313);  // 0044530E call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 00445313 mov esi, [esi]
    Push(c, c.ebp);  // 00445315 push ebp
    Push(c, c.ebp);  // 00445316 push ebp
    Push(c, 0xAC6B7237u);  // 00445317 push 0xAC6B7237
    c.ecx = c.esp + 0x24u;  // 0044531C lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00445320 push ecx
    Push(c, c.edi);  // 00445321 push edi
    c.esi = c.esi + 0x8u;  // 00445322 add esi, 0x08
    CallAt(c, R32(0x9221E4u), 0x0044532B);  // 00445325 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0044532B add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0044532E lea ecx, [esp+0x18]
    W32(c.esi, c.eax);  // 00445332 mov [esi], eax
    W8(c.esp + 0x98u, uint8_t(0x0u));  // 00445334 mov byte ptr [esp+0x98], 0x00
    CallAt(c, 0x0011D640, 0x00445341);  // 0044533C call 0x0011D640
    c.eax = 0xAC6B7237u;  // 00445341 mov eax, 0xAC6B7237
    Push(c, c.eax);  // 00445346 push eax
    Push(c, c.ecx);  // 00445347 push ecx
    c.eax = c.esp;  // 00445348 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0044534A mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 0044534E mov [eax], edi
    CallAt(c, 0x0011E570, 0x00445355);  // 00445350 call 0x0011E570
    LoadSS(c, 0, R32(0x7F7C04u));  // 00445355 movss xmm0, dword ptr [0x007F7C04]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0044535D movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x7F7C00u));  // 00445363 movss xmm0, dword ptr [0x007F7C00]
    c.edx = R32(c.esp + 0x2Cu);  // 0044536B mov edx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0044536F movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x7F7BFCu));  // 00445375 movss xmm0, dword ptr [0x007F7BFC]
    c.eax = R32(c.esp + 0x30u);  // 0044537D mov eax, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00445381 movss [esp+0x34], xmm0
    c.ecx = R32(c.esp + 0x34u);  // 00445387 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 0044538B add esp, 0x08
    W32(c.esp + 0x3Cu, c.edx);  // 0044538E mov [esp+0x3C], edx
    W32(c.esp + 0x40u, c.eax);  // 00445392 mov [esp+0x40], eax
    W32(c.esp + 0x44u, c.ecx);  // 00445396 mov [esp+0x44], ecx
    W32(c.esp + 0x18u, 0xFFFFD8F0u);  // 0044539A mov dword ptr [esp+0x18], 0xFFFFD8F0
    W32(c.esp + 0x10u, c.ebp);  // 004453A2 mov [esp+0x10], ebp
loc_004453A6:
    c.edx = R32(c.esp + 0x10u);  // 004453A6 mov edx, [esp+0x10]
    c.eax = 0u;  // 004453AA xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 004453AE setnle al
    if (c.eax != c.ebp) {  // 004453B3 jz 0x00445453
        Push(c, 0x1F4u);  // 004453B9 push 0x1F4
        CallAt(c, R32(0x92222Cu), 0x004453C4);  // 004453BE call [0x0092222C]
        Push(c, 0x1F4u);  // 004453C4 push 0x1F4
        c.esi = c.eax;  // 004453C9 mov esi, eax
        CallAt(c, R32(0x92222Cu), 0x004453D1);  // 004453CB call [0x0092222C]
        Push(c, 0x1F4u);  // 004453D1 push 0x1F4
        c.edi = c.eax;  // 004453D6 mov edi, eax
        CallAt(c, R32(0x92222Cu), 0x004453DE);  // 004453D8 call [0x0092222C]
        LoadSS(c, 2, R32(c.esp + 0x38u));  // 004453DE movss xmm2, dword ptr [esp+0x38]
        c.edx = 0x1F4u;  // 004453E4 mov edx, 0x1F4
        c.edx = c.edx - c.eax;  // 004453E9 sub edx, eax
        c.ecx = 0x1F4u;  // 004453EB mov ecx, 0x1F4
        c.ecx = c.ecx - c.esi;  // 004453F0 sub ecx, esi
        c.eax = 0xFFFFED40u;  // 004453F2 mov eax, 0xFFFFED40
        c.eax = c.eax - c.edi;  // 004453F7 sub eax, edi
        c.edi = R32(c.esp + 0x20u);  // 004453F9 mov edi, [esp+0x20]
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 004453FD cvtsi2ss xmm0, eax
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x30u));  // 00445401 addss xmm0, [esp+0x30]
        c.xmm[1].f[0] = float(int32_t(c.ecx));  // 00445407 cvtsi2ss xmm1, ecx
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x34u));  // 0044540B addss xmm1, [esp+0x34]
        W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 00445411 movss [esp+0x58], xmm1
        c.eax = R32(c.esp + 0x58u);  // 00445417 mov eax, [esp+0x58]
        c.xmm[3].f[0] = float(int32_t(c.edx));  // 0044541B cvtsi2ss xmm3, edx
        W32(c.esp + 0x34u, c.eax);  // 0044541F mov [esp+0x34], eax
        c.eax = R32(c.esp + 0x24u);  // 00445423 mov eax, [esp+0x24]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00445427 addss xmm2, xmm3
        c.esp = c.esp + 0xCu;  // 0044542B add esp, 0x0C
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0044542E movss [esp+0x48], xmm0
        c.edx = R32(c.esp + 0x48u);  // 00445434 mov edx, [esp+0x48]
        W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 00445438 movss [esp+0x50], xmm2
        c.ecx = R32(c.esp + 0x50u);  // 0044543E mov ecx, [esp+0x50]
        c.eax = c.eax + 0xC8u;  // 00445442 add eax, 0xC8
        W32(c.esp + 0x24u, c.edx);  // 00445447 mov [esp+0x24], edx
        W32(c.esp + 0x2Cu, c.ecx);  // 0044544B mov [esp+0x2C], ecx
        W32(c.esp + 0x18u, c.eax);  // 0044544F mov [esp+0x18], eax
    }
    c.ebx = 0u;  // 00445453 xor ebx, ebx
loc_00445455:
    if (c.ebx == 0x1u) {  // 00445458 jnz 0x004454F0
        Push(c, 0x12Cu);  // 0044545E push 0x12C
        CallAt(c, R32(0x92222Cu), 0x00445469);  // 00445463 call [0x0092222C]
        Push(c, 0x1F4u);  // 00445469 push 0x1F4
        c.esi = c.eax;  // 0044546E mov esi, eax
        CallAt(c, R32(0x92222Cu), 0x00445476);  // 00445470 call [0x0092222C]
        Push(c, 0xC8u);  // 00445476 push 0xC8
        c.edi = c.eax;  // 0044547B mov edi, eax
        CallAt(c, R32(0x92222Cu), 0x00445483);  // 0044547D call [0x0092222C]
        LoadSS(c, 2, R32(c.esp + 0x38u));  // 00445483 movss xmm2, dword ptr [esp+0x38]
        c.edx = 0xC8u;  // 00445489 mov edx, 0xC8
        c.edx = c.edx - c.eax;  // 0044548E sub edx, eax
        c.eax = 0xFFFFFC50u;  // 00445490 mov eax, 0xFFFFFC50
        c.eax = c.eax - c.edi;  // 00445495 sub eax, edi
        c.edi = R32(c.esp + 0x20u);  // 00445497 mov edi, [esp+0x20]
        c.ecx = 0xFFFFFC0Cu;  // 0044549B mov ecx, 0xFFFFFC0C
        c.esp = c.esp + 0xCu;  // 004454A0 add esp, 0x0C
        c.ecx = c.ecx - c.esi;  // 004454A3 sub ecx, esi
        c.xmm[3].f[0] = float(int32_t(c.edx));  // 004454A5 cvtsi2ss xmm3, edx
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 004454A9 cvtsi2ss xmm0, eax
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 004454AD addss xmm0, [esp+0x24]
        c.xmm[1].f[0] = float(int32_t(c.ecx));  // 004454B3 cvtsi2ss xmm1, ecx
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x28u));  // 004454B7 addss xmm1, [esp+0x28]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 004454BD addss xmm2, xmm3
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004454C1 movss [esp+0x54], xmm0
        c.edx = R32(c.esp + 0x54u);  // 004454C7 mov edx, [esp+0x54]
        W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 004454CB movss [esp+0x58], xmm1
        c.eax = R32(c.esp + 0x58u);  // 004454D1 mov eax, [esp+0x58]
        W32(c.esp + 0x5Cu, c.xmm[2].u[0]);  // 004454D5 movss [esp+0x5C], xmm2
        c.ecx = R32(c.esp + 0x5Cu);  // 004454DB mov ecx, [esp+0x5C]
        W32(c.esp + 0x3Cu, c.edx);  // 004454DF mov [esp+0x3C], edx
        W32(c.esp + 0x40u, c.eax);  // 004454E3 mov [esp+0x40], eax
        W32(c.esp + 0x44u, c.ecx);  // 004454E7 mov [esp+0x44], ecx
        goto loc_0044557C;  // 004454EB jmp 0x0044557C
    }
    if (c.ebx == 0x2u) {  // 004454F3 jnz 0x00445564
        Push(c, 0x12Cu);  // 004454F5 push 0x12C
        CallAt(c, R32(0x92222Cu), 0x00445500);  // 004454FA call [0x0092222C]
        Push(c, 0xC8u);  // 00445500 push 0xC8
        c.esi = c.eax;  // 00445505 mov esi, eax
        CallAt(c, R32(0x92222Cu), 0x0044550D);  // 00445507 call [0x0092222C]
        LoadSS(c, 1, R32(c.esp + 0x34u));  // 0044550D movss xmm1, dword ptr [esp+0x34]
        c.edx = 0xC8u;  // 00445513 mov edx, 0xC8
        c.edx = c.edx - c.eax;  // 00445518 sub edx, eax
        c.xmm[2].f[0] = float(int32_t(c.edx));  // 0044551A cvtsi2ss xmm2, edx
        c.eax = 0x3A4u;  // 0044551E mov eax, 0x3A4
        c.esp = c.esp + 0x8u;  // 00445523 add esp, 0x08
        c.eax = c.eax - c.esi;  // 00445526 sub eax, esi
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00445528 addss xmm1, xmm2
        LoadSS(c, 2, R32(c.esp + 0x24u));  // 0044552C movss xmm2, dword ptr [esp+0x24]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(0x7F7BF8u);  // 00445532 subss xmm2, [0x007F7BF8]
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0044553A cvtsi2ss xmm0, eax
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 0044553E addss xmm0, [esp+0x28]
        W32(c.esp + 0x60u, c.xmm[2].u[0]);  // 00445544 movss [esp+0x60], xmm2
        c.ecx = R32(c.esp + 0x60u);  // 0044554A mov ecx, [esp+0x60]
        W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0044554E movss [esp+0x64], xmm0
        c.edx = R32(c.esp + 0x64u);  // 00445554 mov edx, [esp+0x64]
        W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 00445558 movss [esp+0x68], xmm1
        c.eax = R32(c.esp + 0x68u);  // 0044555E mov eax, [esp+0x68]
        goto loc_00445570;  // 00445562 jmp 0x00445570
    }
    c.ecx = R32(c.esp + 0x24u);  // 00445564 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 00445568 mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 0044556C mov eax, [esp+0x2C]
loc_00445570:
    W32(c.esp + 0x3Cu, c.ecx);  // 00445570 mov [esp+0x3C], ecx
    W32(c.esp + 0x40u, c.edx);  // 00445574 mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 00445578 mov [esp+0x44], eax
loc_0044557C:
    Push(c, 0x83AB98u);  // 0044557C push 0x83AB98
    c.ecx = c.esp + 0x20u;  // 00445581 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0044558A);  // 00445585 call 0x0011EB50
    Push(c, c.ebp);  // 0044558A push ebp
    c.ecx = c.esp + 0x40u;  // 0044558B lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0044558F push ecx
    c.edx = c.esp + 0x24u;  // 00445590 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00445594 push edx
    W8(c.esp + 0xA4u, uint8_t(0x9u));  // 00445595 mov byte ptr [esp+0xA4], 0x09
    CallAt(c, R32(0x9222F0u), 0x004455A3);  // 0044559D call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 004455A3 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 004455A6 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 004455AA mov esi, eax
    W8(c.esp + 0x98u, uint8_t(0x0u));  // 004455AC mov byte ptr [esp+0x98], 0x00
    CallAt(c, 0x0011D640, 0x004455B9);  // 004455B4 call 0x0011D640
    if (R32(c.esp + 0x10u) != c.ebp) goto loc_004457A3;  // 004455BD jnz 0x004457A3
    if (c.ebx != c.ebp) goto loc_004457E3;  // 004455C5 jnz 0x004457E3
    c.eax = R32(0x921CBCu);  // 004455CB mov eax, [0x00921CBC]
    if (c.eax != c.ebp) {  // 004455D2 jz 0x004455D9
        c.eax = c.eax + 0x4u;  // 004455D4 add eax, 0x04
        goto loc_004455DB;  // 004455D7 jmp 0x004455DB
    }
    c.eax = 0u;  // 004455D9 xor eax, eax
loc_004455DB:
    LoadSS(c, 0, R32(0x7F7BF4u));  // 004455DB movss xmm0, dword ptr [0x007F7BF4]
    c.edi = R32(c.eax);  // 004455E3 mov edi, [eax]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 004455E5 movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(0x7F7BF0u));  // 004455EB movss xmm0, dword ptr [0x007F7BF0]
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 004455F3 movss [esp+0x70], xmm0
    LoadSS(c, 0, R32(0x83EC64u));  // 004455F9 movss xmm0, dword ptr [0x0083EC64]
    Push(c, 0x20u);  // 00445601 push 0x20
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00445603 movss [esp+0x78], xmm0
    CallAt(c, R32(0x922928u), 0x0044560F);  // 00445609 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044560F add esp, 0x04
    if (c.eax != c.ebp) {  // 00445614 jz 0x00445649
        c.edx = R32(c.esp + 0x6Cu);  // 00445616 mov edx, [esp+0x6C]
        W32(c.eax, 0x7F4BB4u);  // 0044561A mov dword ptr [eax], 0x7F4BB4
        W32(c.eax + 0x4u, 0x431AD0u);  // 00445620 mov dword ptr [eax+0x04], 0x431AD0
        W32(c.eax + 0x8u, c.edi);  // 00445627 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0044562A mov [eax+0x0C], esi
        c.ecx = c.eax + 0x10u;  // 0044562D lea ecx, [eax+0x10]
        W32(c.ecx, c.edx);  // 00445630 mov [ecx], edx
        c.edx = R32(c.esp + 0x70u);  // 00445632 mov edx, [esp+0x70]
        W32(c.ecx + 0x4u, c.edx);  // 00445636 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x74u);  // 00445639 mov edx, [esp+0x74]
        W32(c.ecx + 0x8u, c.edx);  // 0044563D mov [ecx+0x08], edx
        W32(c.eax + 0x1Cu, 0x31C1F88Bu);  // 00445640 mov dword ptr [eax+0x1C], 0x31C1F88B
        goto loc_0044564B;  // 00445647 jmp 0x0044564B
    }
    c.eax = 0u;  // 00445649 xor eax, eax
loc_0044564B:
    Push(c, c.ebp);  // 0044564B push ebp
    Push(c, c.eax);  // 0044564C push eax
    Push(c, c.edi);  // 0044564D push edi
    Push(c, c.ebp);  // 0044564E push ebp
    Push(c, c.ebp);  // 0044564F push ebp
    Push(c, c.ebp);  // 00445650 push ebp
    CallAt(c, R32(0x92216Cu), 0x00445657);  // 00445651 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00445657 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 0044565C add esp, 0x18
    if (c.eax != c.ebp) {  // 00445661 jz 0x00445668
        c.eax = c.eax + 0x4u;  // 00445663 add eax, 0x04
        goto loc_0044566A;  // 00445666 jmp 0x0044566A
    }
    c.eax = 0u;  // 00445668 xor eax, eax
loc_0044566A:
    LoadSS(c, 0, R32(0x7F7BECu));  // 0044566A movss xmm0, dword ptr [0x007F7BEC]
    c.edi = R32(c.eax);  // 00445672 mov edi, [eax]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00445674 movss [esp+0x78], xmm0
    LoadSS(c, 0, R32(0x7F7BE8u));  // 0044567A movss xmm0, dword ptr [0x007F7BE8]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00445682 movss [esp+0x7C], xmm0
    LoadSS(c, 0, R32(0x83EBECu));  // 00445688 movss xmm0, dword ptr [0x0083EBEC]
    Push(c, 0x20u);  // 00445690 push 0x20
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 00445692 movss [esp+0x84], xmm0
    CallAt(c, R32(0x922928u), 0x004456A1);  // 0044569B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004456A1 add esp, 0x04
    if (c.eax != c.ebp) {  // 004456A6 jz 0x004456DE
        c.edx = R32(c.esp + 0x78u);  // 004456A8 mov edx, [esp+0x78]
        W32(c.eax, 0x7F4BB4u);  // 004456AC mov dword ptr [eax], 0x7F4BB4
        W32(c.eax + 0x4u, 0x431AD0u);  // 004456B2 mov dword ptr [eax+0x04], 0x431AD0
        W32(c.eax + 0x8u, c.edi);  // 004456B9 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 004456BC mov [eax+0x0C], esi
        c.ecx = c.eax + 0x10u;  // 004456BF lea ecx, [eax+0x10]
        W32(c.ecx, c.edx);  // 004456C2 mov [ecx], edx
        c.edx = R32(c.esp + 0x7Cu);  // 004456C4 mov edx, [esp+0x7C]
        W32(c.ecx + 0x4u, c.edx);  // 004456C8 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x80u);  // 004456CB mov edx, [esp+0x80]
        W32(c.ecx + 0x8u, c.edx);  // 004456D2 mov [ecx+0x08], edx
        W32(c.eax + 0x1Cu, 0x31C1F88Bu);  // 004456D5 mov dword ptr [eax+0x1C], 0x31C1F88B
        goto loc_004456E0;  // 004456DC jmp 0x004456E0
    }
    c.eax = 0u;  // 004456DE xor eax, eax
loc_004456E0:
    Push(c, c.ebp);  // 004456E0 push ebp
    Push(c, c.eax);  // 004456E1 push eax
    Push(c, c.edi);  // 004456E2 push edi
    Push(c, c.ebp);  // 004456E3 push ebp
    Push(c, c.ebp);  // 004456E4 push ebp
    Push(c, c.ebp);  // 004456E5 push ebp
    CallAt(c, R32(0x92216Cu), 0x004456EC);  // 004456E6 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 004456EC mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 004456F1 add esp, 0x18
    if (c.eax != c.ebp) {  // 004456F6 jz 0x004456FD
        c.eax = c.eax + 0x4u;  // 004456F8 add eax, 0x04
        goto loc_004456FF;  // 004456FB jmp 0x004456FF
    }
    c.eax = 0u;  // 004456FD xor eax, eax
loc_004456FF:
    LoadSS(c, 0, R32(0x7F7BE4u));  // 004456FF movss xmm0, dword ptr [0x007F7BE4]
    c.edi = R32(c.eax);  // 00445707 mov edi, [eax]
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 00445709 movss [esp+0x84], xmm0
    LoadSS(c, 0, R32(0x7F7BE0u));  // 00445712 movss xmm0, dword ptr [0x007F7BE0]
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0044571A movss [esp+0x88], xmm0
    LoadSS(c, 0, R32(0x7F7BDCu));  // 00445723 movss xmm0, dword ptr [0x007F7BDC]
    Push(c, 0x20u);  // 0044572B push 0x20
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0044572D movss [esp+0x90], xmm0
    CallAt(c, R32(0x922928u), 0x0044573C);  // 00445736 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044573C add esp, 0x04
    if (c.eax != c.ebp) {  // 00445741 jz 0x0044578F
        c.edx = R32(c.esp + 0x84u);  // 00445743 mov edx, [esp+0x84]
        Push(c, c.ebp);  // 0044574A push ebp
        Push(c, c.eax);  // 0044574B push eax
        W32(c.eax, 0x7F4BB4u);  // 0044574C mov dword ptr [eax], 0x7F4BB4
        W32(c.eax + 0x4u, 0x431AD0u);  // 00445752 mov dword ptr [eax+0x04], 0x431AD0
        W32(c.eax + 0x8u, c.edi);  // 00445759 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0044575C mov [eax+0x0C], esi
        c.ecx = c.eax + 0x10u;  // 0044575F lea ecx, [eax+0x10]
        W32(c.ecx, c.edx);  // 00445762 mov [ecx], edx
        c.edx = R32(c.esp + 0x90u);  // 00445764 mov edx, [esp+0x90]
        Push(c, c.edi);  // 0044576B push edi
        Push(c, c.ebp);  // 0044576C push ebp
        W32(c.ecx + 0x4u, c.edx);  // 0044576D mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x9Cu);  // 00445770 mov edx, [esp+0x9C]
        Push(c, c.ebp);  // 00445777 push ebp
        Push(c, c.ebp);  // 00445778 push ebp
        W32(c.ecx + 0x8u, c.edx);  // 00445779 mov [ecx+0x08], edx
        W32(c.eax + 0x1Cu, 0x31C1F88Bu);  // 0044577C mov dword ptr [eax+0x1C], 0x31C1F88B
        CallAt(c, R32(0x92216Cu), 0x00445789);  // 00445783 call [0x0092216C]
        c.edi = R32(c.esp + 0x2Cu);  // 00445789 mov edi, [esp+0x2C]
        goto loc_004457E0;  // 0044578D jmp 0x004457E0
    }
    Push(c, c.ebp);  // 0044578F push ebp
    c.eax = 0u;  // 00445790 xor eax, eax
    Push(c, c.eax);  // 00445792 push eax
    Push(c, c.edi);  // 00445793 push edi
    Push(c, c.ebp);  // 00445794 push ebp
    Push(c, c.ebp);  // 00445795 push ebp
    Push(c, c.ebp);  // 00445796 push ebp
    CallAt(c, R32(0x92216Cu), 0x0044579D);  // 00445797 call [0x0092216C]
    c.edi = R32(c.esp + 0x2Cu);  // 0044579D mov edi, [esp+0x2C]
    goto loc_004457E0;  // 004457A1 jmp 0x004457E0
loc_004457A3:
    if (R32(c.esp + 0x10u) != 0x1u) goto loc_004457E3;  // 004457A8 jnz 0x004457E3
    if (c.ebx != c.ebp) goto loc_004457E3;  // 004457AC jnz 0x004457E3
    Push(c, 0x10u);  // 004457AE push 0x10
    CallAt(c, R32(0x922928u), 0x004457B6);  // 004457B0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004457B6 add esp, 0x04
    if (c.eax != c.ebp) {  // 004457BB jz 0x004457D2
        W32(c.eax, 0x7F4A28u);  // 004457BD mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x436520u);  // 004457C3 mov dword ptr [eax+0x04], 0x436520
        W32(c.eax + 0x8u, c.esi);  // 004457CA mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 004457CD mov [eax+0x0C], edi
        goto loc_004457D4;  // 004457D0 jmp 0x004457D4
    }
    c.eax = 0u;  // 004457D2 xor eax, eax
loc_004457D4:
    Push(c, c.ebp);  // 004457D4 push ebp
    Push(c, c.eax);  // 004457D5 push eax
    Push(c, c.esi);  // 004457D6 push esi
    Push(c, c.ebp);  // 004457D7 push ebp
    Push(c, c.ebp);  // 004457D8 push ebp
    Push(c, c.ebp);  // 004457D9 push ebp
    CallAt(c, R32(0x92216Cu), 0x004457E0);  // 004457DA call [0x0092216C]
loc_004457E0:
    c.esp = c.esp + 0x18u;  // 004457E0 add esp, 0x18
loc_004457E3:
    Push(c, 0x7F7BD4u);  // 004457E3 push 0x7F7BD4
    c.ecx = c.esp + 0x24u;  // 004457E8 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004457F1);  // 004457EC call 0x0011EB50
    c.eax = R32(0x921CBCu);  // 004457F1 mov eax, [0x00921CBC]
    c.eax = R32(c.eax + 0x864u);  // 004457F6 mov eax, [eax+0x864]
    Push(c, c.eax);  // 004457FC push eax
    c.ecx = c.esp + 0x24u;  // 004457FD lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00445801 push ecx
    Push(c, c.esi);  // 00445802 push esi
    W8(c.esp + 0xA4u, uint8_t(0xAu));  // 00445803 mov byte ptr [esp+0xA4], 0x0A
    CallAt(c, R32(0x922548u), 0x00445811);  // 0044580B call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00445811 add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 00445814 lea ecx, [esp+0x20]
    W8(c.esp + 0x98u, uint8_t(0x0u));  // 00445818 mov byte ptr [esp+0x98], 0x00
    CallAt(c, 0x0011D640, 0x00445825);  // 00445820 call 0x0011D640
    Push(c, 0x10u);  // 00445825 push 0x10
    CallAt(c, R32(0x922928u), 0x0044582D);  // 00445827 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044582D add esp, 0x04
    if (c.eax != c.ebp) {  // 00445832 jz 0x0044584D
        c.edx = R32(c.esp + 0x18u);  // 00445834 mov edx, [esp+0x18]
        W32(c.eax, 0x7F4A1Cu);  // 00445838 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x444050u);  // 0044583E mov dword ptr [eax+0x04], 0x444050
        W32(c.eax + 0x8u, c.esi);  // 00445845 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 00445848 mov [eax+0x0C], edx
        goto loc_0044584F;  // 0044584B jmp 0x0044584F
    }
    c.eax = 0u;  // 0044584D xor eax, eax
loc_0044584F:
    Push(c, c.ebp);  // 0044584F push ebp
    Push(c, c.eax);  // 00445850 push eax
    Push(c, c.esi);  // 00445851 push esi
    Push(c, c.ebp);  // 00445852 push ebp
    Push(c, c.ebp);  // 00445853 push ebp
    Push(c, c.ebp);  // 00445854 push ebp
    CallAt(c, R32(0x92216Cu), 0x0044585B);  // 00445855 call [0x0092216C]
    Push(c, 0x3DCCCCCDu);  // 0044585B push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00445865);  // 00445860 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00445865 add esp, 0x1C
    c.ebx = c.ebx + 1u;  // 00445868 inc ebx
    c.eax = 0u;  // 00445869 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0x3u)) ? 1u : 0u);  // 0044586E setl al
    if (c.eax != c.ebp) goto loc_00445455;  // 00445873 jnz 0x00445455
    c.eax = R32(c.esp + 0x10u);  // 00445879 mov eax, [esp+0x10]
    c.eax = c.eax + 1u;  // 0044587D inc eax
    c.ecx = 0u;  // 0044587E xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x3u)) ? 1u : 0u);  // 00445883 setl cl
    W32(c.esp + 0x10u, c.eax);  // 00445886 mov [esp+0x10], eax
    c.eax = c.ecx;  // 0044588A mov eax, ecx
    if (c.eax != c.ebp) goto loc_004453A6;  // 0044588E jnz 0x004453A6
    Push(c, c.ecx);  // 00445894 push ecx
    c.eax = c.esp;  // 00445895 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00445897 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0044589B mov [eax], esi
    CallAt(c, 0x0018F890, 0x004458A2);  // 0044589D call 0x0018F890
    c.esp = c.esp + 0x4u;  // 004458A2 add esp, 0x04
    Push(c, 0x7F7BC8u);  // 004458A5 push 0x7F7BC8
    c.ecx = c.esp + 0x24u;  // 004458AA lea ecx, [esp+0x24]
    W32(c.eax, 0x10u);  // 004458AE mov dword ptr [eax], 0x10
    CallAt(c, 0x0011EB50, 0x004458B9);  // 004458B4 call 0x0011EB50
    SetLow8(c.ebx, 0xBu);  // 004458B9 mov bl, 0x0B
    Push(c, c.esi);  // 004458BB push esi
    W8(c.esp + 0x9Cu, uint8_t((c.ebx & 0xFF)));  // 004458BC mov byte ptr [esp+0x9C], bl
    CallAt(c, 0x0011DB20, 0x004458C8);  // 004458C3 call 0x0011DB20
    c.edi = c.eax;  // 004458C8 mov edi, eax
    c.esp = c.esp + 0x4u;  // 004458CA add esp, 0x04
    if (c.edi == c.ebp) {  // 004458CF jnz 0x004458D6
        c.edi = 0x922E94u;  // 004458D1 mov edi, 0x922E94
    }
    Push(c, 0x78250ED9u);  // 004458D6 push 0x78250ED9
    c.ecx = c.edi;  // 004458DB mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004458E2);  // 004458DD call 0x0011DB70
    if (c.eax == c.ebp) {  // 004458E4 jnz 0x00445920
        W32(c.esp + 0x84u, c.ebp);  // 004458E6 mov [esp+0x84], ebp
        W32(c.esp + 0x88u, c.ebp);  // 004458ED mov [esp+0x88], ebp
        W32(c.esp + 0x8Cu, c.ebp);  // 004458F4 mov [esp+0x8C], ebp
        c.edx = c.esp + 0x84u;  // 004458FB lea edx, [esp+0x84]
        Push(c, c.edx);  // 00445902 push edx
        Push(c, 0x78250ED9u);  // 00445903 push 0x78250ED9
        c.ecx = c.edi;  // 00445908 mov ecx, edi
        W8(c.esp + 0xA0u, uint8_t(0xCu));  // 0044590A mov byte ptr [esp+0xA0], 0x0C
        CallAt(c, 0x0045CBA0, 0x00445917);  // 00445912 call 0x0045CBA0
        W8(c.esp + 0x98u, uint8_t((c.ebx & 0xFF)));  // 00445917 mov byte ptr [esp+0x98], bl
        c.edi = c.edi;  // 0044591E mov edi, edi
    }
    c.edi = R32(c.eax);  // 00445920 mov edi, [eax]
    if (R32(c.edi + 0x8u) <= c.ebp) {  // 00445925 jnbe 0x00445932
        Push(c, 0x4u);  // 00445927 push 0x04
        Push(c, 0x1u);  // 00445929 push 0x01
        c.ecx = c.edi;  // 0044592B mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x00445932);  // 0044592D call 0x0045CAD0
    }
    c.edi = R32(c.edi);  // 00445932 mov edi, [edi]
    Push(c, c.ebp);  // 00445934 push ebp
    Push(c, c.ebp);  // 00445935 push ebp
    Push(c, c.ebp);  // 00445936 push ebp
    c.eax = c.esp + 0x2Cu;  // 00445937 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0044593B push eax
    Push(c, c.esi);  // 0044593C push esi
    CallAt(c, R32(0x9221E4u), 0x00445943);  // 0044593D call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00445943 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 00445946 lea ecx, [esp+0x20]
    W32(c.edi, c.eax);  // 0044594A mov [edi], eax
    W8(c.esp + 0x98u, uint8_t(0x0u));  // 0044594C mov byte ptr [esp+0x98], 0x00
    CallAt(c, 0x0011D640, 0x00445959);  // 00445954 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00445959 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00445963);  // 0044595E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00445963 add esp, 0x04
    W32(c.esp + 0x24u, c.ebp);  // 00445966 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 0044596A mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 0044596E mov [esp+0x2C], ebp
    c.eax = R32(c.esp + 0x38u);  // 00445972 mov eax, [esp+0x38]
    c.ebx = 0u;  // 00445976 xor ebx, ebx
    c.ecx = 0u;  // 00445978 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0044597C setnle cl
    W8(c.esp + 0x98u, uint8_t(0xDu));  // 0044597F mov byte ptr [esp+0x98], 0x0D
    W32(c.esp + 0x18u, c.ebx);  // 00445987 mov [esp+0x18], ebx
    if (c.ecx == c.ebp) goto loc_00445ADB;  // 0044598D jz 0x00445ADB
loc_00445993:
    c.ecx = 0u;  // 00445993 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00445997 setnle cl
    if (c.ecx == 0) goto loc_00445AC7;  // 0044599C jz 0x00445AC7
    c.esi = 0u;  // 004459A2 xor esi, esi
    W32(c.esp + 0x1Cu, c.esi);  // 004459A4 mov [esp+0x1C], esi
    c.ebp = 0x1u;  // 004459A8 mov ebp, 0x01
    c.ecx = c.ecx;  // 004459AD lea ecx, [ecx]
loc_004459B0:
    c.edi = c.ebp - 0x1u;  // 004459B0 lea edi, [ebp-0x01]
    if (c.edi < c.eax) {  // 004459B5 jnb 0x004459C0
        c.ecx = R32(c.esp + 0x30u);  // 004459B7 mov ecx, [esp+0x30]
        c.eax = c.esi + c.ecx * 1;  // 004459BB lea eax, [esi+ecx*1]
        goto loc_004459D4;  // 004459BE jmp 0x004459D4
    }
    c.edx = c.ebp + 0x3u;  // 004459C0 lea edx, [ebp+0x03]
    Push(c, c.edx);  // 004459C3 push edx
    Push(c, c.ebp);  // 004459C4 push ebp
    c.ecx = c.esp + 0x38u;  // 004459C5 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x004459CE);  // 004459C9 call 0x00015A90
    c.eax = R32(c.esp + 0x30u);  // 004459CE mov eax, [esp+0x30]
    c.eax = c.eax + c.esi;  // 004459D2 add eax, esi
loc_004459D4:
    c.edx = R32(c.eax);  // 004459D4 mov edx, [eax]
    Push(c, c.ecx);  // 004459D6 push ecx
    c.ecx = c.esp;  // 004459D7 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004459D9 mov [esp+0x24], esp
    W32(c.ecx, c.edx);  // 004459DD mov [ecx], edx
    CallAt(c, 0x0018F890, 0x004459E4);  // 004459DF call 0x0018F890
    c.edx = R32(c.eax);  // 004459E4 mov edx, [eax]
    c.ecx = c.ebx + 0x1u;  // 004459E6 lea ecx, [ebx+0x01]
    c.esp = c.esp + 0x4u;  // 004459E9 add esp, 0x04
    if (c.edx != c.ecx) goto loc_00445AA3;  // 004459EE jnz 0x00445AA3
    if (c.edi >= R32(c.esp + 0x38u)) {  // 004459F8 jb 0x00445A08
        c.edx = c.ebp + 0x3u;  // 004459FA lea edx, [ebp+0x03]
        Push(c, c.edx);  // 004459FD push edx
        Push(c, c.ebp);  // 004459FE push ebp
        c.ecx = c.esp + 0x38u;  // 004459FF lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x00445A08);  // 00445A03 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x30u);  // 00445A08 mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x2Cu);  // 00445A0C mov edx, [esp+0x2C]
    c.ecx = c.esi + c.eax * 1;  // 00445A10 lea ecx, [esi+eax*1]
    ua = c.edx; ub = R32(c.esp + 0x28u);
    W32(c.esp + 0x20u, c.ecx);  // 00445A17 mov [esp+0x20], ecx
    if (ua < ub) goto loc_00445A8D;  // 00445A1B jb 0x00445A8D
    c.ebx = c.edx;  // 00445A1D mov ebx, edx
    c.ebx = c.ebx + 0x4u;  // 00445A1F add ebx, 0x04
    c.edi = c.ebx * 4;  // 00445A22 lea edi, [ebx*4]
    Push(c, 0x4u);  // 00445A29 push 0x04
    Push(c, c.edi);  // 00445A2B push edi
    CallAt(c, 0x002FB3D0, 0x00445A31);  // 00445A2C call 0x002FB3D0
    c.esi = c.eax;  // 00445A31 mov esi, eax
    c.ecx = c.edi + c.esi * 1;  // 00445A33 lea ecx, [edi+esi*1]
    c.esp = c.esp + 0x8u;  // 00445A36 add esp, 0x08
    if (c.esi == c.ecx) goto loc_00445A51;  // 00445A3B jz 0x00445A51
    c.ecx = c.ecx;  // 00445A3D lea ecx, [ecx]
loc_00445A40:
    if (c.eax != 0) {  // 00445A42 jz 0x00445A4A
        W32(c.eax, 0x0u);  // 00445A44 mov dword ptr [eax], 0x00
    }
    c.eax = c.eax + 0x4u;  // 00445A4A add eax, 0x04
    if (c.eax != c.ecx) goto loc_00445A40;  // 00445A4F jnz 0x00445A40
loc_00445A51:
    c.edx = R32(c.esp + 0x2Cu);  // 00445A51 mov edx, [esp+0x2C]
    if (int32_t(c.edx) == 0) goto loc_00445A6C;  // 00445A57 jbe 0x00445A6C
    c.ecx = R32(c.esp + 0x24u);  // 00445A59 mov ecx, [esp+0x24]
    c.eax = c.esi;  // 00445A5D mov eax, esi
    c.ecx = c.ecx - c.esi;  // 00445A5F sub ecx, esi
loc_00445A61:
    c.edi = R32(c.ecx + c.eax * 1);  // 00445A61 mov edi, [ecx+eax*1]
    W32(c.eax, c.edi);  // 00445A64 mov [eax], edi
    c.eax = c.eax + 0x4u;  // 00445A66 add eax, 0x04
    c.edx = c.edx - 1u;  // 00445A69 dec edx
    if (c.edx != 0) goto loc_00445A61;  // 00445A6A jnz 0x00445A61
loc_00445A6C:
    c.eax = R32(c.esp + 0x24u);  // 00445A6C mov eax, [esp+0x24]
    if (c.eax != 0) {  // 00445A72 jz 0x00445A7D
        Push(c, c.eax);  // 00445A74 push eax
        CallAt(c, 0x002F5E10, 0x00445A7A);  // 00445A75 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00445A7A add esp, 0x04
    }
    W32(c.esp + 0x24u, c.esi);  // 00445A7D mov [esp+0x24], esi
    c.esi = R32(c.esp + 0x1Cu);  // 00445A81 mov esi, [esp+0x1C]
    W32(c.esp + 0x28u, c.ebx);  // 00445A85 mov [esp+0x28], ebx
    c.ebx = R32(c.esp + 0x18u);  // 00445A89 mov ebx, [esp+0x18]
loc_00445A8D:
    c.eax = R32(c.esp + 0x20u);  // 00445A8D mov eax, [esp+0x20]
    c.ecx = R32(c.eax);  // 00445A91 mov ecx, [eax]
    c.eax = R32(c.esp + 0x2Cu);  // 00445A93 mov eax, [esp+0x2C]
    c.edx = R32(c.esp + 0x24u);  // 00445A97 mov edx, [esp+0x24]
    W32(c.edx + c.eax * 4, c.ecx);  // 00445A9B mov [edx+eax*4], ecx
    c.eax = c.eax + 1u;  // 00445A9E inc eax
    W32(c.esp + 0x2Cu, c.eax);  // 00445A9F mov [esp+0x2C], eax
loc_00445AA3:
    c.eax = R32(c.esp + 0x38u);  // 00445AA3 mov eax, [esp+0x38]
    c.ebp = c.ebp + 1u;  // 00445AA7 inc ebp
    c.edx = 0u;  // 00445AA8 xor edx, edx
    c.esi = c.esi + 0x4u;  // 00445AAA add esi, 0x04
    c.ecx = c.ebp - 0x1u;  // 00445AAD lea ecx, [ebp-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 00445AB2 setl dl
    W32(c.esp + 0x1Cu, c.esi);  // 00445AB5 mov [esp+0x1C], esi
    c.ecx = c.edx;  // 00445AB9 mov ecx, edx
    if (c.ecx != 0) goto loc_004459B0;  // 00445ABD jnz 0x004459B0
    c.ebp = R32(c.esp + 0x2Cu);  // 00445AC3 mov ebp, [esp+0x2C]
loc_00445AC7:
    c.ebx = c.ebx + 1u;  // 00445AC7 inc ebx
    c.ecx = 0u;  // 00445AC8 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 00445ACC setl cl
    W32(c.esp + 0x18u, c.ebx);  // 00445ACF mov [esp+0x18], ebx
    if (c.ecx != 0) goto loc_00445993;  // 00445AD5 jnz 0x00445993
loc_00445ADB:
    c.esi = 0u;  // 00445ADB xor esi, esi
    c.edi = 0x7AD8C8F5u;  // 00445ADD mov edi, 0x7AD8C8F5
loc_00445AE2:
    c.eax = R32(0x921CBCu);  // 00445AE2 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00445AE9 jz 0x00445AF0
        c.ecx = c.eax + 0x4u;  // 00445AEB lea ecx, [eax+0x04]
        goto loc_00445AF2;  // 00445AEE jmp 0x00445AF2
    }
    c.ecx = 0u;  // 00445AF0 xor ecx, ecx
loc_00445AF2:
    Push(c, c.edi);  // 00445AF2 push edi
    Push(c, c.ecx);  // 00445AF3 push ecx
    c.ecx = R32(c.ecx);  // 00445AF4 mov ecx, [ecx]
    c.eax = c.esp;  // 00445AF6 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00445AF8 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00445AFC mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00445B03);  // 00445AFE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00445B03 add esp, 0x08
    c.esi = c.esi + 1u;  // 00445B06 inc esi
    c.eax = 0u;  // 00445B07 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0xAu)) ? 1u : 0u);  // 00445B0C setl al
    if (c.eax != 0) goto loc_00445AE2;  // 00445B11 jnz 0x00445AE2
    c.esi = 0u;  // 00445B13 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebp) > 0) ? 1u : 0u);  // 00445B17 setnle al
    if (c.eax == 0) goto loc_00445BC4;  // 00445B1C jz 0x00445BC4
    c.ebx = 0x425170u;  // 00445B22 mov ebx, 0x425170
loc_00445B27:
    c.eax = R32(0x921CBCu);  // 00445B27 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00445B2E jz 0x00445B35
        c.edi = c.eax + 0x4u;  // 00445B30 lea edi, [eax+0x04]
        goto loc_00445B37;  // 00445B33 jmp 0x00445B37
    }
    c.edi = 0u;  // 00445B35 xor edi, edi
loc_00445B37:
    if (c.esi >= c.ebp) {  // 00445B39 jb 0x00445B50
        c.eax = c.esi + 0x1u;  // 00445B3B lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00445B3E lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00445B41 push ecx
        Push(c, c.eax);  // 00445B42 push eax
        c.ecx = c.esp + 0x2Cu;  // 00445B43 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00445B4C);  // 00445B47 call 0x00015A90
        c.ebp = R32(c.esp + 0x2Cu);  // 00445B4C mov ebp, [esp+0x2C]
    }
    c.edx = R32(c.esp + 0x24u);  // 00445B50 mov edx, [esp+0x24]
    c.edi = R32(c.edi);  // 00445B54 mov edi, [edi]
    c.eax = c.edx + c.esi * 4;  // 00445B56 lea eax, [edx+esi*4]
    Push(c, 0x10u);  // 00445B59 push 0x10
    W32(c.esp + 0x24u, c.eax);  // 00445B5B mov [esp+0x24], eax
    CallAt(c, R32(0x922928u), 0x00445B65);  // 00445B5F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00445B65 add esp, 0x04
    if (c.eax != 0) {  // 00445B6A jz 0x00445B83
        c.ecx = R32(c.esp + 0x20u);  // 00445B6C mov ecx, [esp+0x20]
        W32(c.eax, 0x7F4A28u);  // 00445B70 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, c.ebx);  // 00445B76 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.edi);  // 00445B79 mov [eax+0x08], edi
        c.edx = R32(c.ecx);  // 00445B7C mov edx, [ecx]
        W32(c.eax + 0xCu, c.edx);  // 00445B7E mov [eax+0x0C], edx
        goto loc_00445B85;  // 00445B81 jmp 0x00445B85
    }
    c.eax = 0u;  // 00445B83 xor eax, eax
loc_00445B85:
    Push(c, 0x0u);  // 00445B85 push 0x00
    Push(c, c.eax);  // 00445B87 push eax
    Push(c, c.edi);  // 00445B88 push edi
    Push(c, 0x0u);  // 00445B89 push 0x00
    Push(c, 0x0u);  // 00445B8B push 0x00
    Push(c, 0x0u);  // 00445B8D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00445B95);  // 00445B8F call [0x0092216C]
    Push(c, 0x3F800000u);  // 00445B95 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x00445BA0);  // 00445B9A call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00445BA0 fadd [0x0083EB20]
    c.esp = c.esp + 0x18u;  // 00445BA6 add esp, 0x18
    FstpF(c, c.esp);  // 00445BA9 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00445BB1);  // 00445BAC call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00445BB1 add esp, 0x04
    c.esi = c.esi + 1u;  // 00445BB4 inc esi
    c.eax = 0u;  // 00445BB5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebp)) ? 1u : 0u);  // 00445BB9 setl al
    if (c.eax != 0) goto loc_00445B27;  // 00445BBE jnz 0x00445B27
loc_00445BC4:
    c.eax = R32(0x921CBCu);  // 00445BC4 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00445BCB jz 0x00445BD2
        c.eax = c.eax + 0x4u;  // 00445BCD add eax, 0x04
        goto loc_00445BD4;  // 00445BD0 jmp 0x00445BD4
    }
    c.eax = 0u;  // 00445BD2 xor eax, eax
loc_00445BD4:
    c.esi = R32(c.eax);  // 00445BD4 mov esi, [eax]
    Push(c, 0xCu);  // 00445BD6 push 0x0C
    CallAt(c, R32(0x922928u), 0x00445BDE);  // 00445BD8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00445BDE add esp, 0x04
    if (c.eax != 0) {  // 00445BE3 jz 0x00445BF7
        W32(c.eax, 0x7F5BA0u);  // 00445BE5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x42EA10u);  // 00445BEB mov dword ptr [eax+0x04], 0x42EA10
        W32(c.eax + 0x8u, c.esi);  // 00445BF2 mov [eax+0x08], esi
        goto loc_00445BF9;  // 00445BF5 jmp 0x00445BF9
    }
    c.eax = 0u;  // 00445BF7 xor eax, eax
loc_00445BF9:
    Push(c, 0x0u);  // 00445BF9 push 0x00
    Push(c, c.eax);  // 00445BFB push eax
    Push(c, c.esi);  // 00445BFC push esi
    Push(c, 0x0u);  // 00445BFD push 0x00
    Push(c, 0x0u);  // 00445BFF push 0x00
    Push(c, 0x0u);  // 00445C01 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00445C09);  // 00445C03 call [0x0092216C]
    c.eax = R32(c.esp + 0x3Cu);  // 00445C09 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 00445C0D add esp, 0x18
    ua = c.eax;
    W8(c.esp + 0x98u, uint8_t(0x0u));  // 00445C12 mov byte ptr [esp+0x98], 0x00
    if (ua != 0) {  // 00445C1A jz 0x00445C25
        Push(c, c.eax);  // 00445C1C push eax
        CallAt(c, 0x002F5E10, 0x00445C22);  // 00445C1D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00445C22 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x30u);  // 00445C25 mov eax, [esp+0x30]
    ua = c.eax;
    W32(c.esp + 0x98u, 0xFFFFFFFFu);  // 00445C2B mov dword ptr [esp+0x98], 0xFFFFFFFF
    if (ua != 0) {  // 00445C36 jz 0x00445C41
        Push(c, c.eax);  // 00445C38 push eax
        CallAt(c, 0x002F5E10, 0x00445C3E);  // 00445C39 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00445C3E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x90u);  // 00445C41 mov ecx, [esp+0x90]
    c.edi = Pop(c);  // 00445C48 pop edi
    c.esi = Pop(c);  // 00445C49 pop esi
    c.ebp = Pop(c);  // 00445C4A pop ebp
    W32(c.fs_base, c.ecx);  // 00445C4B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00445C52 pop ebx
    c.esp = c.esp + 0x8Cu;  // 00445C53 add esp, 0x8C
    return Ret(c);  // 00445C59 ret
}

// BroLvl_prologue_Event1Dozer_WaitTill_44D390 (0044D390): the texts event1_dozer, targetname, event1_dozer_path, event1_dozerpanzer, event1_dozerpanzer_path, script_origin, v_dozerblade, event1_dozer_blade, md_12, md_7, dust_sherman; calls ScriptString_FromText, ScriptString_Release, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrField_dynamic_model, ScriptString_SetText, ScriptString_Copy, ScrNative_CallWithString4010, Scr_WaitTill; the script interface's 0x9221C4, 0x9221D0, 0x92287C, 0x9222F0, 0x922BA4, 0x922B54, 0x922B20, 0x922B24, 0x922BA0, 0x9224FC, 0x922928, 0x92216C, 0x922880, 0x9228B0, 0x9221DC, 0x9221F4; an SEH frame
void BroLvl_prologue_Event1Dozer_WaitTill_44D390(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0044D390 push 0xFFFFFFFF
    Push(c, 0x33D412u);  // 0044D392 push 0x33D412
    c.eax = R32(c.fs_base);  // 0044D397 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0044D39D push eax
    W32(c.fs_base, c.esp);  // 0044D39E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0044D3A5 sub esp, 0x28
    Push(c, c.ebx);  // 0044D3A8 push ebx
    Push(c, c.ebp);  // 0044D3A9 push ebp
    Push(c, c.esi);  // 0044D3AA push esi
    Push(c, c.edi);  // 0044D3AB push edi
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0044D3AC or ebx, 0xFFFFFFFF
    Push(c, 0x7F8230u);  // 0044D3AF push 0x7F8230
    c.ecx = c.esp + 0x18u;  // 0044D3B4 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.ebx);  // 0044D3B8 mov [esp+0x14], ebx
    CallAt(c, 0x0011EB50, 0x0044D3C1);  // 0044D3BC call 0x0011EB50
    Push(c, 0x0u);  // 0044D3C1 push 0x00
    Push(c, 0x0u);  // 0044D3C3 push 0x00
    Push(c, 0x0u);  // 0044D3C5 push 0x00
    c.eax = c.esp + 0x20u;  // 0044D3C7 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0044D3CB push 0xD786B4C
    Push(c, c.eax);  // 0044D3D0 push eax
    W32(c.esp + 0x54u, 0x0u);  // 0044D3D1 mov dword ptr [esp+0x54], 0x00
    CallAt(c, R32(0x9221C4u), 0x0044D3DF);  // 0044D3D9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0044D3DF add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0044D3E2 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0044D3E6 mov esi, eax
    W32(c.esp + 0x40u, c.ebx);  // 0044D3E8 mov [esp+0x40], ebx
    CallAt(c, 0x0011D640, 0x0044D3F1);  // 0044D3EC call 0x0011D640
    Push(c, 0x82DDA8u);  // 0044D3F1 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0044D3F6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0044D3FF);  // 0044D3FA call 0x0011EB50
    Push(c, 0x7F821Cu);  // 0044D3FF push 0x7F821C
    c.ecx = c.esp + 0x18u;  // 0044D404 lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, 0x1u);  // 0044D408 mov dword ptr [esp+0x44], 0x01
    CallAt(c, 0x0011EB50, 0x0044D415);  // 0044D410 call 0x0011EB50
    Push(c, 0x0u);  // 0044D415 push 0x00
    Push(c, 0x0u);  // 0044D417 push 0x00
    c.ecx = c.esp + 0x20u;  // 0044D419 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0044D41D push ecx
    c.edx = c.esp + 0x20u;  // 0044D41E lea edx, [esp+0x20]
    Push(c, c.edx);  // 0044D422 push edx
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 0044D423 mov byte ptr [esp+0x50], 0x02
    CallAt(c, R32(0x9221D0u), 0x0044D42E);  // 0044D428 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0044D42E add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0044D431 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 0044D435 mov [esp+0x10], eax
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0044D439 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x0044D443);  // 0044D43E call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0044D443 lea ecx, [esp+0x18]
    W32(c.esp + 0x40u, c.ebx);  // 0044D447 mov [esp+0x40], ebx
    CallAt(c, 0x0011D640, 0x0044D450);  // 0044D44B call 0x0011D640
    Push(c, c.esi);  // 0044D450 push esi
    CallAt(c, 0x0011DB20, 0x0044D456);  // 0044D451 call 0x0011DB20
    c.edi = c.eax;  // 0044D456 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0044D458 add esp, 0x04
    if (c.edi == 0) {  // 0044D45D jnz 0x0044D464
        c.edi = 0x922E94u;  // 0044D45F mov edi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 0044D464 push 0xFD2768EA
    c.ecx = c.edi;  // 0044D469 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0044D470);  // 0044D46B call 0x0011DB70
    if (c.eax == 0) {  // 0044D472 jnz 0x0044D481
        Push(c, c.ebx);  // 0044D474 push ebx
        Push(c, 0xFD2768EAu);  // 0044D475 push 0xFD2768EA
        c.ecx = c.edi;  // 0044D47A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0044D481);  // 0044D47C call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x10u);  // 0044D481 mov ecx, [esp+0x10]
    c.edx = c.esp + 0x10u;  // 0044D485 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0044D489 push edx
    Push(c, c.esi);  // 0044D48A push esi
    W32(c.eax, c.ecx);  // 0044D48B mov [eax], ecx
    CallAt(c, R32(0x92287Cu), 0x0044D493);  // 0044D48D call [0x0092287C]
    c.esp = c.esp + 0x8u;  // 0044D493 add esp, 0x08
    Push(c, 0x7F7338u);  // 0044D496 push 0x7F7338
    c.ecx = c.esp + 0x1Cu;  // 0044D49B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0044D4A4);  // 0044D49F call 0x0011EB50
    Push(c, 0x0u);  // 0044D4A4 push 0x00
    Push(c, 0x0u);  // 0044D4A6 push 0x00
    Push(c, 0x0u);  // 0044D4A8 push 0x00
    c.eax = c.esp + 0x24u;  // 0044D4AA lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0044D4AE push 0xD786B4C
    Push(c, c.eax);  // 0044D4B3 push eax
    W32(c.esp + 0x54u, 0x3u);  // 0044D4B4 mov dword ptr [esp+0x54], 0x03
    CallAt(c, R32(0x9221C4u), 0x0044D4C2);  // 0044D4BC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0044D4C2 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0044D4C5 lea ecx, [esp+0x18]
    c.ebp = c.eax;  // 0044D4C9 mov ebp, eax
    W32(c.esp + 0x40u, c.ebx);  // 0044D4CB mov [esp+0x40], ebx
    CallAt(c, 0x0011D640, 0x0044D4D4);  // 0044D4CF call 0x0011D640
    Push(c, 0x82DDA8u);  // 0044D4D4 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0044D4D9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0044D4E2);  // 0044D4DD call 0x0011EB50
    c.ebx = 0x4u;  // 0044D4E2 mov ebx, 0x04
    Push(c, 0x7F8204u);  // 0044D4E7 push 0x7F8204
    c.ecx = c.esp + 0x1Cu;  // 0044D4EC lea ecx, [esp+0x1C]
    W32(c.esp + 0x44u, c.ebx);  // 0044D4F0 mov [esp+0x44], ebx
    CallAt(c, 0x0011EB50, 0x0044D4F9);  // 0044D4F4 call 0x0011EB50
    Push(c, 0x0u);  // 0044D4F9 push 0x00
    Push(c, 0x0u);  // 0044D4FB push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0044D4FD lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0044D501 push ecx
    c.edx = c.esp + 0x24u;  // 0044D502 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0044D506 push edx
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 0044D507 mov byte ptr [esp+0x50], 0x05
    CallAt(c, R32(0x9221D0u), 0x0044D512);  // 0044D50C call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0044D512 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0044D515 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 0044D519 mov [esp+0x10], eax
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0044D51D mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0044D526);  // 0044D521 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0044D526 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0044D52A mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0044D537);  // 0044D532 call 0x0011D640
    Push(c, c.ebp);  // 0044D537 push ebp
    CallAt(c, 0x0011DB20, 0x0044D53D);  // 0044D538 call 0x0011DB20
    c.edi = c.eax;  // 0044D53D mov edi, eax
    c.esp = c.esp + 0x4u;  // 0044D53F add esp, 0x04
    if (c.edi == 0) {  // 0044D544 jnz 0x0044D54B
        c.edi = 0x922E94u;  // 0044D546 mov edi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 0044D54B push 0xFD2768EA
    c.ecx = c.edi;  // 0044D550 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0044D557);  // 0044D552 call 0x0011DB70
    if (c.eax == 0) {  // 0044D559 jnz 0x0044D569
        Push(c, 0xFFFFFFFFu);  // 0044D55B push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 0044D55D push 0xFD2768EA
        c.ecx = c.edi;  // 0044D562 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0044D569);  // 0044D564 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x10u);  // 0044D569 mov ecx, [esp+0x10]
    c.edx = c.esp + 0x10u;  // 0044D56D lea edx, [esp+0x10]
    Push(c, c.edx);  // 0044D571 push edx
    Push(c, c.ebp);  // 0044D572 push ebp
    W32(c.eax, c.ecx);  // 0044D573 mov [eax], ecx
    CallAt(c, R32(0x92287Cu), 0x0044D57B);  // 0044D575 call [0x0092287C]
    c.eax = R32(0x921CBCu);  // 0044D57B mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x844u);  // 0044D580 mov ecx, [eax+0x844]
    c.ebx = 0x392E691Bu;  // 0044D586 mov ebx, 0x392E691B
    c.esp = c.esp + 0x8u;  // 0044D58B add esp, 0x08
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.esp + 0x18u;  // 0044D590 lea ecx, [esp+0x18]
    if (ua == ub) {  // 0044D594 jnz 0x0044D686
        Push(c, 0x83AB88u);  // 0044D59A push 0x83AB88
        CallAt(c, 0x0011EB50, 0x0044D5A4);  // 0044D59F call 0x0011EB50
        LoadSS(c, 0, R32(0x7F8200u));  // 0044D5A4 movss xmm0, dword ptr [0x007F8200]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0044D5AC movss [esp+0x20], xmm0
        LoadSS(c, 0, R32(0x7F65D0u));  // 0044D5B2 movss xmm0, dword ptr [0x007F65D0]
        Push(c, 0x0u);  // 0044D5BA push 0x00
        c.ecx = c.esp + 0x24u;  // 0044D5BC lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0044D5C0 push ecx
        c.edx = c.esp + 0x20u;  // 0044D5C1 lea edx, [esp+0x20]
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0044D5C5 movss [esp+0x2C], xmm0
        LoadSS(c, 0, R32(0x7F81FCu));  // 0044D5CB movss xmm0, dword ptr [0x007F81FC]
        Push(c, c.edx);  // 0044D5D3 push edx
        W32(c.esp + 0x4Cu, 0x6u);  // 0044D5D4 mov dword ptr [esp+0x4C], 0x06
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0044D5DC movss [esp+0x34], xmm0
        CallAt(c, R32(0x9222F0u), 0x0044D5E8);  // 0044D5E2 call [0x009222F0]
        c.esp = c.esp + 0xCu;  // 0044D5E8 add esp, 0x0C
        c.ecx = c.esp + 0x18u;  // 0044D5EB lea ecx, [esp+0x18]
        c.edi = c.eax;  // 0044D5EF mov edi, eax
        W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0044D5F1 mov dword ptr [esp+0x40], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0044D5FE);  // 0044D5F9 call 0x0011D640
        c.xmm[0] = X86Xmm{};  // 0044D5FE xorps xmm0, xmm0
        c.esp = c.esp - 0xCu;  // 0044D601 sub esp, 0x0C
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0044D604 movss [esp+0x2C], xmm0
        c.ecx = R32(c.esp + 0x2Cu);  // 0044D60A mov ecx, [esp+0x2C]
        c.eax = c.esp;  // 0044D60E mov eax, esp
        W32(c.eax, c.ecx);  // 0044D610 mov [eax], ecx
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0044D612 movss [esp+0x30], xmm0
        c.edx = R32(c.esp + 0x30u);  // 0044D618 mov edx, [esp+0x30]
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0044D61C movss [esp+0x34], xmm0
        c.ecx = R32(c.esp + 0x34u);  // 0044D622 mov ecx, [esp+0x34]
        W32(c.eax + 0x4u, c.edx);  // 0044D626 mov [eax+0x04], edx
        Push(c, c.edi);  // 0044D629 push edi
        W32(c.eax + 0x8u, c.ecx);  // 0044D62A mov [eax+0x08], ecx
        CallAt(c, R32(0x922BA4u), 0x0044D633);  // 0044D62D call [0x00922BA4]
        c.esp = c.esp + 0x10u;  // 0044D633 add esp, 0x10
        Push(c, 0x7F81ECu);  // 0044D636 push 0x7F81EC
        Push(c, c.ecx);  // 0044D63B push ecx
        c.eax = c.esp;  // 0044D63C mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 0044D63E mov [esp+0x20], esp
        W32(c.eax, c.edi);  // 0044D642 mov [eax], edi
        CallAt(c, 0x0012BAF0, 0x0044D649);  // 0044D644 call 0x0012BAF0
        c.esp = c.esp + 0x4u;  // 0044D649 add esp, 0x04
        c.ecx = c.eax;  // 0044D64C mov ecx, eax
        CallAt(c, 0x0011DD20, 0x0044D653);  // 0044D64E call 0x0011DD20
        Push(c, 0x7F5E38u);  // 0044D653 push 0x7F5E38
        c.ecx = c.esp + 0x1Cu;  // 0044D658 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x0044D661);  // 0044D65C call 0x0011EB50
        Push(c, c.ecx);  // 0044D661 push ecx
        c.edx = c.esp + 0x1Cu;  // 0044D662 lea edx, [esp+0x1C]
        c.ecx = c.esp;  // 0044D666 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 0044D668 mov [esp+0x18], esp
        Push(c, c.edx);  // 0044D66C push edx
        W32(c.esp + 0x48u, 0x7u);  // 0044D66D mov dword ptr [esp+0x48], 0x07
        CallAt(c, 0x0011D5E0, 0x0044D67A);  // 0044D675 call 0x0011D5E0
        Push(c, c.edi);  // 0044D67A push edi
        CallAt(c, R32(0x922B54u), 0x0044D681);  // 0044D67B call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 0044D681 add esp, 0x08
        goto loc_0044D6B3;  // 0044D684 jmp 0x0044D6B3
    }
    Push(c, 0x7F5E38u);  // 0044D686 push 0x7F5E38
    CallAt(c, 0x0011EB50, 0x0044D690);  // 0044D68B call 0x0011EB50
    Push(c, 0x0u);  // 0044D690 push 0x00
    Push(c, 0x0u);  // 0044D692 push 0x00
    Push(c, 0x0u);  // 0044D694 push 0x00
    c.eax = c.esp + 0x24u;  // 0044D696 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0044D69A push 0xD786B4C
    Push(c, c.eax);  // 0044D69F push eax
    W32(c.esp + 0x54u, 0x8u);  // 0044D6A0 mov dword ptr [esp+0x54], 0x08
    CallAt(c, R32(0x9221C4u), 0x0044D6AE);  // 0044D6A8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0044D6AE add esp, 0x14
    c.edi = c.eax;  // 0044D6B1 mov edi, eax
loc_0044D6B3:
    c.ecx = c.esp + 0x18u;  // 0044D6B3 lea ecx, [esp+0x18]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0044D6B7 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0044D6C4);  // 0044D6BF call 0x0011D640
    c.ecx = R32(0x921CBCu);  // 0044D6C4 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x894u);  // 0044D6CA mov edx, [ecx+0x894]
    Push(c, c.edx);  // 0044D6D0 push edx
    Push(c, c.ecx);  // 0044D6D1 push ecx
    c.eax = c.esp;  // 0044D6D2 mov eax, esp
    W32(c.eax, c.edi);  // 0044D6D4 mov [eax], edi
    c.eax = c.esp + 0x20u;  // 0044D6D6 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0044D6DA push eax
    CallAt(c, 0x00134100, 0x0044D6E0);  // 0044D6DB call 0x00134100
    c.ecx = c.esp + 0x38u;  // 0044D6E0 lea ecx, [esp+0x38]
    Push(c, c.esi);  // 0044D6E4 push esi
    Push(c, c.ecx);  // 0044D6E5 push ecx
    CallAt(c, R32(0x922B20u), 0x0044D6EC);  // 0044D6E6 call [0x00922B20]
    c.edx = R32(c.eax);  // 0044D6EC mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0044D6EE mov ecx, [eax+0x04]
    c.edi = R32(c.esp + 0x2Cu);  // 0044D6F1 mov edi, [esp+0x2C]
    W32(c.esp + 0x34u, c.edx);  // 0044D6F5 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 0044D6F9 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 0044D6FC movss xmm2, dword ptr [esp+0x34]
    W32(c.esp + 0x38u, c.ecx);  // 0044D702 mov [esp+0x38], ecx
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 0044D706 movss xmm1, dword ptr [esp+0x38]
    W32(c.esp + 0x3Cu, c.edx);  // 0044D70C mov [esp+0x3C], edx
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 0044D710 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB00u));  // 0044D716 addss xmm0, [0x0083EB00]
    c.esp = c.esp + 0x8u;  // 0044D71E add esp, 0x08
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 0044D721 movss [esp+0x2C], xmm2
    c.ecx = R32(c.esp + 0x2Cu);  // 0044D727 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 0044D72B mov eax, esp
    W32(c.eax, c.ecx);  // 0044D72D mov [eax], ecx
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0044D72F movss [esp+0x30], xmm1
    c.edx = R32(c.esp + 0x30u);  // 0044D735 mov edx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0044D739 movss [esp+0x34], xmm0
    c.ecx = R32(c.esp + 0x34u);  // 0044D73F mov ecx, [esp+0x34]
    W32(c.eax + 0x4u, c.edx);  // 0044D743 mov [eax+0x04], edx
    Push(c, c.edi);  // 0044D746 push edi
    W32(c.eax + 0x8u, c.ecx);  // 0044D747 mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x0044D750);  // 0044D74A call [0x00922B24]
    c.edx = c.esp + 0x3Cu;  // 0044D750 lea edx, [esp+0x3C]
    Push(c, c.esi);  // 0044D754 push esi
    Push(c, c.edx);  // 0044D755 push edx
    CallAt(c, R32(0x922BA0u), 0x0044D75C);  // 0044D756 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0044D75C mov edx, [eax]
    c.esp = c.esp + 0xCu;  // 0044D75E add esp, 0x0C
    c.ecx = c.esp;  // 0044D761 mov ecx, esp
    W32(c.ecx, c.edx);  // 0044D763 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0044D765 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0044D768 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0044D76B mov [ecx+0x04], edx
    Push(c, c.edi);  // 0044D76E push edi
    W32(c.ecx + 0x8u, c.eax);  // 0044D76F mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0044D778);  // 0044D772 call [0x00922BA4]
    Push(c, c.esi);  // 0044D778 push esi
    Push(c, c.edi);  // 0044D779 push edi
    CallAt(c, R32(0x9224FCu), 0x0044D780);  // 0044D77A call [0x009224FC]
    Push(c, 0xCu);  // 0044D780 push 0x0C
    CallAt(c, R32(0x922928u), 0x0044D788);  // 0044D782 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0044D788 add esp, 0x1C
    if (c.eax != 0) {  // 0044D78D jz 0x0044D7A1
        W32(c.eax, 0x7F5BA0u);  // 0044D78F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x41CE90u);  // 0044D795 mov dword ptr [eax+0x04], 0x41CE90
        W32(c.eax + 0x8u, c.esi);  // 0044D79C mov [eax+0x08], esi
        goto loc_0044D7A3;  // 0044D79F jmp 0x0044D7A3
    }
    c.eax = 0u;  // 0044D7A1 xor eax, eax
loc_0044D7A3:
    Push(c, 0x0u);  // 0044D7A3 push 0x00
    Push(c, c.eax);  // 0044D7A5 push eax
    Push(c, c.esi);  // 0044D7A6 push esi
    Push(c, 0x0u);  // 0044D7A7 push 0x00
    Push(c, 0x0u);  // 0044D7A9 push 0x00
    Push(c, 0x0u);  // 0044D7AB push 0x00
    CallAt(c, R32(0x92216Cu), 0x0044D7B3);  // 0044D7AD call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 0044D7B3 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x844u);  // 0044D7B8 mov ecx, [eax+0x844]
    c.esp = c.esp + 0x18u;  // 0044D7BE add esp, 0x18
    if (c.ecx != c.ebx) {  // 0044D7C3 jz 0x0044D7E4
        c.edx = R32(c.eax + 0x4u);  // 0044D7C5 mov edx, [eax+0x04]
        c.ecx = 0xD06E3679u;  // 0044D7C8 mov ecx, 0xD06E3679
        Push(c, c.ecx);  // 0044D7CD push ecx
        Push(c, c.ecx);  // 0044D7CE push ecx
        c.ecx = c.esp;  // 0044D7CF mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 0044D7D1 mov [esp+0x20], esp
        W32(c.ecx, c.edx);  // 0044D7D5 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0044D7DC);  // 0044D7D7 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0044D7DC add esp, 0x08
        goto loc_0044D946;  // 0044D7DF jmp 0x0044D946
    }
    Push(c, 0x82DDA8u);  // 0044D7E4 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0044D7E9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0044D7F2);  // 0044D7ED call 0x0011EB50
    Push(c, 0x7F81E4u);  // 0044D7F2 push 0x7F81E4
    c.ecx = c.esp + 0x1Cu;  // 0044D7F7 lea ecx, [esp+0x1C]
    W32(c.esp + 0x44u, 0x9u);  // 0044D7FB mov dword ptr [esp+0x44], 0x09
    CallAt(c, 0x0011EB50, 0x0044D808);  // 0044D803 call 0x0011EB50
    Push(c, 0x0u);  // 0044D808 push 0x00
    Push(c, 0x0u);  // 0044D80A push 0x00
    c.eax = c.esp + 0x1Cu;  // 0044D80C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0044D810 push eax
    c.ecx = c.esp + 0x24u;  // 0044D811 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0044D815 push ecx
    W8(c.esp + 0x50u, uint8_t(0xAu));  // 0044D816 mov byte ptr [esp+0x50], 0x0A
    CallAt(c, R32(0x9221D0u), 0x0044D821);  // 0044D81B call [0x009221D0]
    Push(c, c.esi);  // 0044D821 push esi
    c.ebx = c.eax;  // 0044D822 mov ebx, eax
    CallAt(c, 0x0011DB20, 0x0044D829);  // 0044D824 call 0x0011DB20
    c.edi = c.eax;  // 0044D829 mov edi, eax
    c.esp = c.esp + 0x14u;  // 0044D82B add esp, 0x14
    if (c.edi == 0) {  // 0044D830 jnz 0x0044D837
        c.edi = 0x922E94u;  // 0044D832 mov edi, 0x922E94
    }
    Push(c, 0x714CEA67u);  // 0044D837 push 0x714CEA67
    c.ecx = c.edi;  // 0044D83C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0044D843);  // 0044D83E call 0x0011DB70
    if (c.eax == 0) {  // 0044D845 jnz 0x0044D855
        Push(c, 0xFFFFFFFFu);  // 0044D847 push 0xFFFFFFFF
        Push(c, 0x714CEA67u);  // 0044D849 push 0x714CEA67
        c.ecx = c.edi;  // 0044D84E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0044D855);  // 0044D850 call 0x0011EA10
    }
    c.ecx = c.esp + 0x18u;  // 0044D855 lea ecx, [esp+0x18]
    W32(c.eax, c.ebx);  // 0044D859 mov [eax], ebx
    W8(c.esp + 0x40u, uint8_t(0x9u));  // 0044D85B mov byte ptr [esp+0x40], 0x09
    CallAt(c, 0x0011D640, 0x0044D865);  // 0044D860 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0044D865 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0044D869 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0044D876);  // 0044D871 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0044D876 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0044D87B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0044D884);  // 0044D87F call 0x0011EB50
    Push(c, 0x7F81DCu);  // 0044D884 push 0x7F81DC
    c.ecx = c.esp + 0x1Cu;  // 0044D889 lea ecx, [esp+0x1C]
    W32(c.esp + 0x44u, 0xBu);  // 0044D88D mov dword ptr [esp+0x44], 0x0B
    CallAt(c, 0x0011EB50, 0x0044D89A);  // 0044D895 call 0x0011EB50
    Push(c, 0x0u);  // 0044D89A push 0x00
    Push(c, 0x0u);  // 0044D89C push 0x00
    c.edx = c.esp + 0x1Cu;  // 0044D89E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0044D8A2 push edx
    c.eax = c.esp + 0x24u;  // 0044D8A3 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0044D8A7 push eax
    W8(c.esp + 0x50u, uint8_t(0xCu));  // 0044D8A8 mov byte ptr [esp+0x50], 0x0C
    CallAt(c, R32(0x9221D0u), 0x0044D8B3);  // 0044D8AD call [0x009221D0]
    Push(c, c.ebp);  // 0044D8B3 push ebp
    c.ebx = c.eax;  // 0044D8B4 mov ebx, eax
    CallAt(c, 0x0011DB20, 0x0044D8BB);  // 0044D8B6 call 0x0011DB20
    c.edi = c.eax;  // 0044D8BB mov edi, eax
    c.esp = c.esp + 0x14u;  // 0044D8BD add esp, 0x14
    if (c.edi == 0) {  // 0044D8C2 jnz 0x0044D8C9
        c.edi = 0x922E94u;  // 0044D8C4 mov edi, 0x922E94
    }
    Push(c, 0x714CEA67u);  // 0044D8C9 push 0x714CEA67
    c.ecx = c.edi;  // 0044D8CE mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0044D8D5);  // 0044D8D0 call 0x0011DB70
    if (c.eax == 0) {  // 0044D8D7 jnz 0x0044D8E7
        Push(c, 0xFFFFFFFFu);  // 0044D8D9 push 0xFFFFFFFF
        Push(c, 0x714CEA67u);  // 0044D8DB push 0x714CEA67
        c.ecx = c.edi;  // 0044D8E0 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0044D8E7);  // 0044D8E2 call 0x0011EA10
    }
    c.ecx = c.esp + 0x18u;  // 0044D8E7 lea ecx, [esp+0x18]
    W32(c.eax, c.ebx);  // 0044D8EB mov [eax], ebx
    W8(c.esp + 0x40u, uint8_t(0xBu));  // 0044D8ED mov byte ptr [esp+0x40], 0x0B
    CallAt(c, 0x0011D640, 0x0044D8F7);  // 0044D8F2 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0044D8F7 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0044D8FB mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0044D908);  // 0044D903 call 0x0011D640
    Push(c, 0x10u);  // 0044D908 push 0x10
    CallAt(c, R32(0x922928u), 0x0044D910);  // 0044D90A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044D910 add esp, 0x04
    if (c.eax != 0) {  // 0044D915 jz 0x0044D931
        W32(c.eax, 0x7F4A7Cu);  // 0044D917 mov dword ptr [eax], 0x7F4A7C
        W32(c.eax + 0x4u, 0x44B2C0u);  // 0044D91D mov dword ptr [eax+0x04], 0x44B2C0
        W32(c.eax + 0x8u, c.ebp);  // 0044D924 mov [eax+0x08], ebp
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 0044D927 mov byte ptr [eax+0x0C], 0x00
        W8(c.eax + 0xDu, uint8_t(0x0u));  // 0044D92B mov byte ptr [eax+0x0D], 0x00
        goto loc_0044D933;  // 0044D92F jmp 0x0044D933
    }
    c.eax = 0u;  // 0044D931 xor eax, eax
loc_0044D933:
    Push(c, 0x0u);  // 0044D933 push 0x00
    Push(c, c.eax);  // 0044D935 push eax
    Push(c, c.ebp);  // 0044D936 push ebp
    Push(c, 0x0u);  // 0044D937 push 0x00
    Push(c, 0x0u);  // 0044D939 push 0x00
    Push(c, 0x0u);  // 0044D93B push 0x00
    CallAt(c, R32(0x92216Cu), 0x0044D943);  // 0044D93D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0044D943 add esp, 0x18
loc_0044D946:
    Push(c, 0x10u);  // 0044D946 push 0x10
    CallAt(c, R32(0x922928u), 0x0044D94E);  // 0044D948 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044D94E add esp, 0x04
    if (c.eax != 0) {  // 0044D953 jz 0x0044D96F
        W32(c.eax, 0x7F4A7Cu);  // 0044D955 mov dword ptr [eax], 0x7F4A7C
        W32(c.eax + 0x4u, 0x44B2C0u);  // 0044D95B mov dword ptr [eax+0x04], 0x44B2C0
        W32(c.eax + 0x8u, c.esi);  // 0044D962 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 0044D965 mov byte ptr [eax+0x0C], 0x00
        W8(c.eax + 0xDu, uint8_t(0x1u));  // 0044D969 mov byte ptr [eax+0x0D], 0x01
        goto loc_0044D971;  // 0044D96D jmp 0x0044D971
    }
    c.eax = 0u;  // 0044D96F xor eax, eax
loc_0044D971:
    Push(c, 0x0u);  // 0044D971 push 0x00
    Push(c, c.eax);  // 0044D973 push eax
    Push(c, c.esi);  // 0044D974 push esi
    Push(c, 0x0u);  // 0044D975 push 0x00
    Push(c, 0x0u);  // 0044D977 push 0x00
    Push(c, 0x0u);  // 0044D979 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0044D981);  // 0044D97B call [0x0092216C]
    Push(c, c.esi);  // 0044D981 push esi
    CallAt(c, R32(0x922880u), 0x0044D988);  // 0044D982 call [0x00922880]
    LoadSS(c, 0, R32(0x83EB24u));  // 0044D988 movss xmm0, dword ptr [0x0083EB24]
    Push(c, 0x10u);  // 0044D990 push 0x10
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0044D992 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922928u), 0x0044D99E);  // 0044D998 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 0044D99E add esp, 0x20
    if (c.eax != 0) {  // 0044D9A3 jz 0x0044D9BE
        c.ecx = R32(c.esp + 0x18u);  // 0044D9A5 mov ecx, [esp+0x18]
        W32(c.eax, 0x7F4A70u);  // 0044D9A9 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x420850u);  // 0044D9AF mov dword ptr [eax+0x04], 0x420850
        W32(c.eax + 0x8u, c.esi);  // 0044D9B6 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 0044D9B9 mov [eax+0x0C], ecx
        goto loc_0044D9C0;  // 0044D9BC jmp 0x0044D9C0
    }
    c.eax = 0u;  // 0044D9BE xor eax, eax
loc_0044D9C0:
    Push(c, 0x0u);  // 0044D9C0 push 0x00
    Push(c, c.eax);  // 0044D9C2 push eax
    Push(c, c.esi);  // 0044D9C3 push esi
    Push(c, 0x0u);  // 0044D9C4 push 0x00
    Push(c, 0x0u);  // 0044D9C6 push 0x00
    Push(c, 0x0u);  // 0044D9C8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0044D9D0);  // 0044D9CA call [0x0092216C]
    Push(c, c.ebp);  // 0044D9D0 push ebp
    CallAt(c, R32(0x922880u), 0x0044D9D7);  // 0044D9D1 call [0x00922880]
    Push(c, c.ebp);  // 0044D9D7 push ebp
    CallAt(c, R32(0x9228B0u), 0x0044D9DE);  // 0044D9D8 call [0x009228B0]
    c.esp = c.esp + 0x20u;  // 0044D9DE add esp, 0x20
    Push(c, 0x7F81CCu);  // 0044D9E1 push 0x7F81CC
    c.ecx = c.esp + 0x20u;  // 0044D9E6 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0044D9EF);  // 0044D9EA call 0x0011EB50
    Push(c, 0x0u);  // 0044D9EF push 0x00
    Push(c, 0x1u);  // 0044D9F1 push 0x01
    Push(c, 0x75C3B1BCu);  // 0044D9F3 push 0x75C3B1BC
    c.edx = c.esp + 0x28u;  // 0044D9F8 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0044D9FC push edx
    Push(c, c.ebp);  // 0044D9FD push ebp
    W32(c.esp + 0x54u, 0xDu);  // 0044D9FE mov dword ptr [esp+0x54], 0x0D
    CallAt(c, R32(0x9221DCu), 0x0044DA0C);  // 0044DA06 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0044DA0C add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0044DA0F lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 0044DA13 mov esi, eax
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0044DA15 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0044DA22);  // 0044DA1D call 0x0011D640
    c.eax = 0x485DE552u;  // 0044DA22 mov eax, 0x485DE552
    Push(c, c.eax);  // 0044DA27 push eax
    Push(c, c.ecx);  // 0044DA28 push ecx
    c.eax = c.esp;  // 0044DA29 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0044DA2B mov [esp+0x20], esp
    W32(c.eax, c.ebp);  // 0044DA2F mov [eax], ebp
    CallAt(c, 0x0011E570, 0x0044DA36);  // 0044DA31 call 0x0011E570
    Push(c, c.esi);  // 0044DA36 push esi
    CallAt(c, R32(0x9221F4u), 0x0044DA3D);  // 0044DA37 call [0x009221F4]
    c.ecx = R32(c.esp + 0x44u);  // 0044DA3D mov ecx, [esp+0x44]
    c.esp = c.esp + 0xCu;  // 0044DA41 add esp, 0x0C
    c.edi = Pop(c);  // 0044DA44 pop edi
    c.esi = Pop(c);  // 0044DA45 pop esi
    c.ebp = Pop(c);  // 0044DA46 pop ebp
    W32(c.fs_base, c.ecx);  // 0044DA47 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0044DA4E pop ebx
    c.esp = c.esp + 0x34u;  // 0044DA4F add esp, 0x34
    return Ret(c);  // 0044DA52 ret
}

// BroLvl_prologue_WaitOnObject_44FDE0 (0044FDE0): a piece of FUN_0044fc20 (+0x1C0); the texts event1_ai, event1_jeep2, prologue_zone06, event4_player_at_bridge, event3_mg_chain, event4_start, event3_player_in_mortar, event3_mg_nest, event4_mg42, event3_chain2, event3_chain4_cover, event3_chain5, event4_shutdown_drones3, jl913, md_1009, jl1001, event3_sheman1_path1, event3_sherman1, targetname, jl645, event3_sheman2_path2, event3_sherman2, jl929; calls ScriptString_FromText, ScriptString_FromRep, BroLvl_prologue_SpawnGroup, BroLvl_prologue_FindZone_WaitOnObject, Scr_WaitOnObject, BroLvl_prologue_SpawnGroup_437A90, ScriptString_Release, BroLvl_prologue_TriggerByTargetname, ScriptString_Copy, BroLvl_prologue_SpawnVehicleDrone, ScrField_h147beb00, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_WaitTill; the script interface's 0x922928, 0x92216C, 0x9224A4, 0x9221C4, 0x922214, 0x922540, 0x922B54, 0x9221D0; an SEH frame
void BroLvl_prologue_WaitOnObject_44FDE0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0044FDE0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0044FDE6 push 0xFFFFFFFF
    Push(c, 0x33D5DAu);  // 0044FDE8 push 0x33D5DA
    Push(c, c.eax);  // 0044FDED push eax
    c.eax = R32(0x921CBCu);  // 0044FDEE mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 0044FDF3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0044FDFA sub esp, 0x0C
    ua = c.eax;
    Push(c, c.ebx);  // 0044FDFF push ebx
    Push(c, c.ebp);  // 0044FE00 push ebp
    Push(c, c.esi);  // 0044FE01 push esi
    Push(c, c.edi);  // 0044FE02 push edi
    if (ua != 0) {  // 0044FE03 jz 0x0044FE0A
        c.eax = c.eax + 0x4u;  // 0044FE05 add eax, 0x04
        goto loc_0044FE0C;  // 0044FE08 jmp 0x0044FE0C
    }
    c.eax = 0u;  // 0044FE0A xor eax, eax
loc_0044FE0C:
    LoadSS(c, 0, R32(0x83EB98u));  // 0044FE0C movss xmm0, dword ptr [0x0083EB98]
    c.esi = R32(c.eax);  // 0044FE14 mov esi, [eax]
    Push(c, 0x10u);  // 0044FE16 push 0x10
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0044FE18 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x0044FE24);  // 0044FE1E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044FE24 add esp, 0x04
    if (c.eax != 0) {  // 0044FE29 jz 0x0044FE44
        c.ecx = R32(c.esp + 0x14u);  // 0044FE2B mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4A70u);  // 0044FE2F mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x41A690u);  // 0044FE35 mov dword ptr [eax+0x04], 0x41A690
        W32(c.eax + 0x8u, c.esi);  // 0044FE3C mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 0044FE3F mov [eax+0x0C], ecx
        goto loc_0044FE46;  // 0044FE42 jmp 0x0044FE46
    }
    c.eax = 0u;  // 0044FE44 xor eax, eax
loc_0044FE46:
    Push(c, 0x0u);  // 0044FE46 push 0x00
    Push(c, c.eax);  // 0044FE48 push eax
    Push(c, c.esi);  // 0044FE49 push esi
    Push(c, 0x0u);  // 0044FE4A push 0x00
    Push(c, 0x0u);  // 0044FE4C push 0x00
    Push(c, 0x0u);  // 0044FE4E push 0x00
    CallAt(c, R32(0x92216Cu), 0x0044FE56);  // 0044FE50 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 0044FE56 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 0044FE5B add esp, 0x18
    if (c.eax != 0) {  // 0044FE60 jz 0x0044FE67
        c.esi = c.eax + 0x4u;  // 0044FE62 lea esi, [eax+0x04]
        goto loc_0044FE69;  // 0044FE65 jmp 0x0044FE69
    }
    c.esi = 0u;  // 0044FE67 xor esi, esi
loc_0044FE69:
    Push(c, c.ecx);  // 0044FE69 push ecx
    W32(c.esp + 0x18u, c.esp);  // 0044FE6A mov [esp+0x18], esp
    c.eax = c.esp;  // 0044FE6E mov eax, esp
    Push(c, c.ecx);  // 0044FE70 push ecx
    c.ecx = c.esp;  // 0044FE71 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0044FE73 mov [esp+0x1C], esp
    Push(c, 0x7F6070u);  // 0044FE77 push 0x7F6070
    W8(c.eax, uint8_t(0x1u));  // 0044FE7C mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0044FE84);  // 0044FE7F call 0x0011EB50
    Push(c, c.ecx);  // 0044FE84 push ecx
    c.ecx = c.esp;  // 0044FE85 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0044FE87 mov [esp+0x1C], esp
    Push(c, 0x0u);  // 0044FE8B push 0x00
    W32(c.esp + 0x34u, 0x0u);  // 0044FE8D mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D5D0, 0x0044FE9A);  // 0044FE95 call 0x0011D5D0
    c.edx = R32(c.esi);  // 0044FE9A mov edx, [esi]
    Push(c, c.ecx);  // 0044FE9C push ecx
    c.eax = c.esp;  // 0044FE9D mov eax, esp
    c.edi = c.edi | 0xFFFFFFFFu;  // 0044FE9F or edi, 0xFFFFFFFF
    W32(c.esp + 0x24u, c.esp);  // 0044FEA2 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 0044FEA6 mov [eax], edx
    W32(c.esp + 0x34u, c.edi);  // 0044FEA8 mov [esp+0x34], edi
    CallAt(c, 0x0042FD40, 0x0044FEB1);  // 0044FEAC call 0x0042FD40
    c.eax = R32(0x921CBCu);  // 0044FEB1 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x10u;  // 0044FEB6 add esp, 0x10
    if (c.eax != 0) {  // 0044FEBB jz 0x0044FEC2
        c.esi = c.eax + 0x4u;  // 0044FEBD lea esi, [eax+0x04]
        goto loc_0044FEC4;  // 0044FEC0 jmp 0x0044FEC4
    }
    c.esi = 0u;  // 0044FEC2 xor esi, esi
loc_0044FEC4:
    Push(c, c.ecx);  // 0044FEC4 push ecx
    W32(c.esp + 0x18u, c.esp);  // 0044FEC5 mov [esp+0x18], esp
    c.eax = c.esp;  // 0044FEC9 mov eax, esp
    Push(c, c.ecx);  // 0044FECB push ecx
    c.ecx = c.esp;  // 0044FECC mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0044FECE mov [esp+0x1C], esp
    Push(c, 0x7F6678u);  // 0044FED2 push 0x7F6678
    W8(c.eax, uint8_t(0x1u));  // 0044FED7 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0044FEDF);  // 0044FEDA call 0x0011EB50
    Push(c, c.ecx);  // 0044FEDF push ecx
    c.ecx = c.esp;  // 0044FEE0 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0044FEE2 mov [esp+0x1C], esp
    Push(c, 0x0u);  // 0044FEE6 push 0x00
    W32(c.esp + 0x34u, 0x1u);  // 0044FEE8 mov dword ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D5D0, 0x0044FEF5);  // 0044FEF0 call 0x0011D5D0
    Push(c, c.ecx);  // 0044FEF5 push ecx
    c.ecx = R32(c.esi);  // 0044FEF6 mov ecx, [esi]
    c.eax = c.esp;  // 0044FEF8 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0044FEFA mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0044FEFE mov [eax], ecx
    W32(c.esp + 0x34u, c.edi);  // 0044FF00 mov [esp+0x34], edi
    CallAt(c, 0x0042FD40, 0x0044FF09);  // 0044FF04 call 0x0042FD40
    c.eax = R32(0x921CBCu);  // 0044FF09 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x10u;  // 0044FF0E add esp, 0x10
    if (c.eax != 0) {  // 0044FF13 jz 0x0044FF1A
        c.esi = c.eax + 0x4u;  // 0044FF15 lea esi, [eax+0x04]
        goto loc_0044FF1C;  // 0044FF18 jmp 0x0044FF1C
    }
    c.esi = 0u;  // 0044FF1A xor esi, esi
loc_0044FF1C:
    Push(c, c.ecx);  // 0044FF1C push ecx
    c.ecx = c.esp;  // 0044FF1D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0044FF1F mov [esp+0x18], esp
    Push(c, 0x7F807Cu);  // 0044FF23 push 0x7F807C
    CallAt(c, 0x0011EB50, 0x0044FF2D);  // 0044FF28 call 0x0011EB50
    c.edx = R32(c.esi);  // 0044FF2D mov edx, [esi]
    Push(c, c.ecx);  // 0044FF2F push ecx
    c.eax = c.esp;  // 0044FF30 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0044FF32 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0044FF36 mov [eax], edx
    CallAt(c, 0x00421760, 0x0044FF3D);  // 0044FF38 call 0x00421760
    c.eax = R32(0x921CBCu);  // 0044FF3D mov eax, [0x00921CBC]
    c.eax = R32(c.eax + 0x864u);  // 0044FF42 mov eax, [eax+0x864]
    Push(c, 0x0u);  // 0044FF48 push 0x00
    Push(c, c.eax);  // 0044FF4A push eax
    CallAt(c, R32(0x9224A4u), 0x0044FF51);  // 0044FF4B call [0x009224A4]
    c.ecx = R32(0x921CBCu);  // 0044FF51 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x864u);  // 0044FF57 mov edx, [ecx+0x864]
    Push(c, c.edx);  // 0044FF5D push edx
    CallAt(c, 0x0011E780, 0x0044FF63);  // 0044FF5E call 0x0011E780
    c.eax = R32(0x921CBCu);  // 0044FF63 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x14u;  // 0044FF68 add esp, 0x14
    if (c.eax != 0) {  // 0044FF6D jz 0x0044FF74
        c.eax = c.eax + 0x4u;  // 0044FF6F add eax, 0x04
        goto loc_0044FF76;  // 0044FF72 jmp 0x0044FF76
    }
    c.eax = 0u;  // 0044FF74 xor eax, eax
loc_0044FF76:
    c.esi = R32(c.eax);  // 0044FF76 mov esi, [eax]
    Push(c, 0x10u);  // 0044FF78 push 0x10
    CallAt(c, R32(0x922928u), 0x0044FF80);  // 0044FF7A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0044FF80 add esp, 0x04
    if (c.eax != 0) {  // 0044FF85 jz 0x0044FFA0
        W32(c.eax, 0x7F4A1Cu);  // 0044FF87 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x4216B0u);  // 0044FF8D mov dword ptr [eax+0x04], 0x4216B0
        W32(c.eax + 0x8u, c.esi);  // 0044FF94 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xBu);  // 0044FF97 mov dword ptr [eax+0x0C], 0x0B
        goto loc_0044FFA2;  // 0044FF9E jmp 0x0044FFA2
    }
    c.eax = 0u;  // 0044FFA0 xor eax, eax
loc_0044FFA2:
    Push(c, 0x0u);  // 0044FFA2 push 0x00
    Push(c, c.eax);  // 0044FFA4 push eax
    Push(c, c.esi);  // 0044FFA5 push esi
    Push(c, 0x0u);  // 0044FFA6 push 0x00
    Push(c, 0x0u);  // 0044FFA8 push 0x00
    Push(c, 0x0u);  // 0044FFAA push 0x00
    CallAt(c, R32(0x92216Cu), 0x0044FFB2);  // 0044FFAC call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 0044FFB2 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 0044FFB7 add esp, 0x18
    if (c.eax != 0) {  // 0044FFBC jz 0x0044FFC3
        c.esi = c.eax + 0x4u;  // 0044FFBE lea esi, [eax+0x04]
        goto loc_0044FFC5;  // 0044FFC1 jmp 0x0044FFC5
    }
    c.esi = 0u;  // 0044FFC3 xor esi, esi
loc_0044FFC5:
    Push(c, c.ecx);  // 0044FFC5 push ecx
    c.ecx = c.esp;  // 0044FFC6 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0044FFC8 mov [esp+0x18], esp
    Push(c, 0x7F7F58u);  // 0044FFCC push 0x7F7F58
    CallAt(c, 0x0011EB50, 0x0044FFD6);  // 0044FFD1 call 0x0011EB50
    Push(c, c.ecx);  // 0044FFD6 push ecx
    c.ecx = R32(c.esi);  // 0044FFD7 mov ecx, [esi]
    c.eax = c.esp;  // 0044FFD9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0044FFDB mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0044FFDF mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0044FFE6);  // 0044FFE1 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0044FFE6 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0044FFEB add esp, 0x08
    if (c.eax != 0) {  // 0044FFF0 jz 0x0044FFF7
        c.esi = c.eax + 0x4u;  // 0044FFF2 lea esi, [eax+0x04]
        goto loc_0044FFF9;  // 0044FFF5 jmp 0x0044FFF9
    }
    c.esi = 0u;  // 0044FFF7 xor esi, esi
loc_0044FFF9:
    Push(c, c.ecx);  // 0044FFF9 push ecx
    c.ecx = c.esp;  // 0044FFFA mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0044FFFC mov [esp+0x18], esp
    Push(c, 0x7F7FE0u);  // 00450000 push 0x7F7FE0
    CallAt(c, 0x0011EB50, 0x0045000A);  // 00450005 call 0x0011EB50
    c.edx = R32(c.esi);  // 0045000A mov edx, [esi]
    Push(c, c.ecx);  // 0045000C push ecx
    c.eax = c.esp;  // 0045000D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0045000F mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00450013 mov [eax], edx
    CallAt(c, 0x00437A90, 0x0045001A);  // 00450015 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0045001A mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0045001F add esp, 0x08
    if (c.eax != 0) {  // 00450024 jz 0x0045002B
        c.esi = c.eax + 0x4u;  // 00450026 lea esi, [eax+0x04]
        goto loc_0045002D;  // 00450029 jmp 0x0045002D
    }
    c.esi = 0u;  // 0045002B xor esi, esi
loc_0045002D:
    Push(c, c.ecx);  // 0045002D push ecx
    c.ecx = c.esp;  // 0045002E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00450030 mov [esp+0x18], esp
    Push(c, 0x7F8000u);  // 00450034 push 0x7F8000
    CallAt(c, 0x0011EB50, 0x0045003E);  // 00450039 call 0x0011EB50
    Push(c, c.ecx);  // 0045003E push ecx
    c.ecx = R32(c.esi);  // 0045003F mov ecx, [esi]
    c.eax = c.esp;  // 00450041 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00450043 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00450047 mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0045004E);  // 00450049 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0045004E mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00450053 add esp, 0x08
    if (c.eax != 0) {  // 00450058 jz 0x0045005F
        c.esi = c.eax + 0x4u;  // 0045005A lea esi, [eax+0x04]
        goto loc_00450061;  // 0045005D jmp 0x00450061
    }
    c.esi = 0u;  // 0045005F xor esi, esi
loc_00450061:
    Push(c, c.ecx);  // 00450061 push ecx
    c.ecx = c.esp;  // 00450062 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00450064 mov [esp+0x18], esp
    Push(c, 0x7F7600u);  // 00450068 push 0x7F7600
    CallAt(c, 0x0011EB50, 0x00450072);  // 0045006D call 0x0011EB50
    c.edx = R32(c.esi);  // 00450072 mov edx, [esi]
    Push(c, c.ecx);  // 00450074 push ecx
    c.eax = c.esp;  // 00450075 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00450077 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0045007B mov [eax], edx
    CallAt(c, 0x00437A90, 0x00450082);  // 0045007D call 0x00437A90
    c.eax = R32(0x921CBCu);  // 00450082 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00450087 add esp, 0x08
    if (c.eax != 0) {  // 0045008C jz 0x00450093
        c.esi = c.eax + 0x4u;  // 0045008E lea esi, [eax+0x04]
        goto loc_00450095;  // 00450091 jmp 0x00450095
    }
    c.esi = 0u;  // 00450093 xor esi, esi
loc_00450095:
    Push(c, c.ecx);  // 00450095 push ecx
    c.ecx = c.esp;  // 00450096 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00450098 mov [esp+0x18], esp
    Push(c, 0x7F763Cu);  // 0045009C push 0x7F763C
    CallAt(c, 0x0011EB50, 0x004500A6);  // 004500A1 call 0x0011EB50
    Push(c, c.ecx);  // 004500A6 push ecx
    c.ecx = R32(c.esi);  // 004500A7 mov ecx, [esi]
    c.eax = c.esp;  // 004500A9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004500AB mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004500AF mov [eax], ecx
    CallAt(c, 0x00437A90, 0x004500B6);  // 004500B1 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 004500B6 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 004500BB add esp, 0x08
    if (c.eax != 0) {  // 004500C0 jz 0x004500C7
        c.esi = c.eax + 0x4u;  // 004500C2 lea esi, [eax+0x04]
        goto loc_004500C9;  // 004500C5 jmp 0x004500C9
    }
    c.esi = 0u;  // 004500C7 xor esi, esi
loc_004500C9:
    Push(c, c.ecx);  // 004500C9 push ecx
    c.ecx = c.esp;  // 004500CA mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004500CC mov [esp+0x18], esp
    Push(c, 0x7F7F1Cu);  // 004500D0 push 0x7F7F1C
    CallAt(c, 0x0011EB50, 0x004500DA);  // 004500D5 call 0x0011EB50
    c.edx = R32(c.esi);  // 004500DA mov edx, [esi]
    Push(c, c.ecx);  // 004500DC push ecx
    c.eax = c.esp;  // 004500DD mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004500DF mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 004500E3 mov [eax], edx
    CallAt(c, 0x00437A90, 0x004500EA);  // 004500E5 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 004500EA mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 004500EF add esp, 0x08
    if (c.eax != 0) {  // 004500F4 jz 0x004500FB
        c.esi = c.eax + 0x4u;  // 004500F6 lea esi, [eax+0x04]
        goto loc_004500FD;  // 004500F9 jmp 0x004500FD
    }
    c.esi = 0u;  // 004500FB xor esi, esi
loc_004500FD:
    Push(c, c.ecx);  // 004500FD push ecx
    c.ecx = c.esp;  // 004500FE mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00450100 mov [esp+0x18], esp
    Push(c, 0x7F85C8u);  // 00450104 push 0x7F85C8
    CallAt(c, 0x0011EB50, 0x0045010E);  // 00450109 call 0x0011EB50
    Push(c, c.ecx);  // 0045010E push ecx
    c.ecx = R32(c.esi);  // 0045010F mov ecx, [esi]
    c.eax = c.esp;  // 00450111 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00450113 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00450117 mov [eax], ecx
    CallAt(c, 0x00437A90, 0x0045011E);  // 00450119 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 0045011E mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00450123 add esp, 0x08
    if (c.eax != 0) {  // 00450128 jz 0x0045012F
        c.esi = c.eax + 0x4u;  // 0045012A lea esi, [eax+0x04]
        goto loc_00450131;  // 0045012D jmp 0x00450131
    }
    c.esi = 0u;  // 0045012F xor esi, esi
loc_00450131:
    Push(c, c.ecx);  // 00450131 push ecx
    c.ecx = c.esp;  // 00450132 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00450134 mov [esp+0x18], esp
    Push(c, 0x7F85B4u);  // 00450138 push 0x7F85B4
    CallAt(c, 0x0011EB50, 0x00450142);  // 0045013D call 0x0011EB50
    c.edx = R32(c.esi);  // 00450142 mov edx, [esi]
    Push(c, c.ecx);  // 00450144 push ecx
    c.eax = c.esp;  // 00450145 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00450147 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0045014B mov [eax], edx
    CallAt(c, 0x00437A90, 0x00450152);  // 0045014D call 0x00437A90
    c.eax = R32(0x921CBCu);  // 00450152 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00450157 add esp, 0x08
    if (c.eax != 0) {  // 0045015C jz 0x00450163
        c.esi = c.eax + 0x4u;  // 0045015E lea esi, [eax+0x04]
        goto loc_00450165;  // 00450161 jmp 0x00450165
    }
    c.esi = 0u;  // 00450163 xor esi, esi
loc_00450165:
    Push(c, c.ecx);  // 00450165 push ecx
    c.ecx = c.esp;  // 00450166 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00450168 mov [esp+0x18], esp
    Push(c, 0x7F7618u);  // 0045016C push 0x7F7618
    CallAt(c, 0x0011EB50, 0x00450176);  // 00450171 call 0x0011EB50
    Push(c, c.ecx);  // 00450176 push ecx
    c.ecx = R32(c.esi);  // 00450177 mov ecx, [esi]
    c.eax = c.esp;  // 00450179 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0045017B mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0045017F mov [eax], ecx
    CallAt(c, 0x00437A90, 0x00450186);  // 00450181 call 0x00437A90
    c.eax = R32(0x921CBCu);  // 00450186 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0045018B add esp, 0x08
    if (c.eax != 0) {  // 00450190 jz 0x00450197
        c.esi = c.eax + 0x4u;  // 00450192 lea esi, [eax+0x04]
        goto loc_00450199;  // 00450195 jmp 0x00450199
    }
    c.esi = 0u;  // 00450197 xor esi, esi
loc_00450199:
    Push(c, c.ecx);  // 00450199 push ecx
    c.ecx = c.esp;  // 0045019A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0045019C mov [esp+0x18], esp
    Push(c, 0x7F7F9Cu);  // 004501A0 push 0x7F7F9C
    CallAt(c, 0x0011EB50, 0x004501AA);  // 004501A5 call 0x0011EB50
    c.edx = R32(c.esi);  // 004501AA mov edx, [esi]
    Push(c, c.ecx);  // 004501AC push ecx
    c.eax = c.esp;  // 004501AD mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004501AF mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 004501B3 mov [eax], edx
    CallAt(c, 0x00437A90, 0x004501BA);  // 004501B5 call 0x00437A90
    c.esp = c.esp + 0x8u;  // 004501BA add esp, 0x08
    Push(c, 0x7F85ACu);  // 004501BD push 0x7F85AC
    c.ecx = c.esp + 0x14u;  // 004501C2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004501CB);  // 004501C6 call 0x0011EB50
    Push(c, 0x0u);  // 004501CB push 0x00
    Push(c, 0x0u);  // 004501CD push 0x00
    Push(c, 0x0u);  // 004501CF push 0x00
    c.eax = c.esp + 0x1Cu;  // 004501D1 lea eax, [esp+0x1C]
    Push(c, 0xEE2890D4u);  // 004501D5 push 0xEE2890D4
    Push(c, c.eax);  // 004501DA push eax
    W32(c.esp + 0x38u, 0x2u);  // 004501DB mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221C4u), 0x004501E9);  // 004501E3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004501E9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004501EC lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004501F0 mov esi, eax
    W32(c.esp + 0x24u, c.edi);  // 004501F2 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x004501FB);  // 004501F6 call 0x0011D640
    Push(c, c.esi);  // 004501FB push esi
    CallAt(c, R32(0x922214u), 0x00450202);  // 004501FC call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00450202 add esp, 0x04
    if (c.eax != 0) {  // 00450207 jz 0x00450213
        Push(c, c.esi);  // 00450209 push esi
        CallAt(c, R32(0x922540u), 0x00450210);  // 0045020A call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00450210 add esp, 0x04
    }
    Push(c, 0x7F85A4u);  // 00450213 push 0x7F85A4
    c.ecx = c.esp + 0x14u;  // 00450218 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00450221);  // 0045021C call 0x0011EB50
    Push(c, 0x0u);  // 00450221 push 0x00
    Push(c, 0x0u);  // 00450223 push 0x00
    Push(c, 0x0u);  // 00450225 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00450227 lea ecx, [esp+0x1C]
    Push(c, 0xEE2890D4u);  // 0045022B push 0xEE2890D4
    Push(c, c.ecx);  // 00450230 push ecx
    W32(c.esp + 0x38u, 0x3u);  // 00450231 mov dword ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221C4u), 0x0045023F);  // 00450239 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0045023F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00450242 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00450246 mov esi, eax
    W32(c.esp + 0x24u, c.edi);  // 00450248 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x00450251);  // 0045024C call 0x0011D640
    Push(c, c.esi);  // 00450251 push esi
    CallAt(c, R32(0x922214u), 0x00450258);  // 00450252 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00450258 add esp, 0x04
    if (c.eax != 0) {  // 0045025D jz 0x00450269
        Push(c, c.esi);  // 0045025F push esi
        CallAt(c, R32(0x922540u), 0x00450266);  // 00450260 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00450266 add esp, 0x04
    }
    c.eax = R32(0x921CBCu);  // 00450269 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00450270 jz 0x00450277
        c.esi = c.eax + 0x4u;  // 00450272 lea esi, [eax+0x04]
        goto loc_00450279;  // 00450275 jmp 0x00450279
    }
    c.esi = 0u;  // 00450277 xor esi, esi
loc_00450279:
    Push(c, c.ecx);  // 00450279 push ecx
    c.ecx = c.esp;  // 0045027A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0045027C mov [esp+0x18], esp
    Push(c, 0x7F859Cu);  // 00450280 push 0x7F859C
    CallAt(c, 0x0011EB50, 0x0045028A);  // 00450285 call 0x0011EB50
    c.edx = R32(c.esi);  // 0045028A mov edx, [esi]
    Push(c, c.ecx);  // 0045028C push ecx
    c.eax = c.esp;  // 0045028D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0045028F mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00450293 mov [eax], edx
    CallAt(c, 0x00431600, 0x0045029A);  // 00450295 call 0x00431600
    c.eax = R32(0x921CBCu);  // 0045029A mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0045029F add esp, 0x08
    if (c.eax != 0) {  // 004502A4 jz 0x004502AB
        c.esi = c.eax + 0x4u;  // 004502A6 lea esi, [eax+0x04]
        goto loc_004502AD;  // 004502A9 jmp 0x004502AD
    }
    c.esi = 0u;  // 004502AB xor esi, esi
loc_004502AD:
    c.edx = R32(0x922EA4u);  // 004502AD mov edx, [0x00922EA4]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 004502B3 mov byte ptr [esp+0x14], 0x00
    c.eax = R32(c.esp + 0x14u);  // 004502B8 mov eax, [esp+0x14]
    Push(c, c.eax);  // 004502BC push eax
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 004502BD mov byte ptr [esp+0x18], 0x00
    c.ecx = R32(c.esp + 0x18u);  // 004502C2 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 004502C6 push ecx
    Push(c, c.edx);  // 004502C7 push edx
    Push(c, c.ecx);  // 004502C8 push ecx
    c.ecx = c.esp;  // 004502C9 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004502CB mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 004502CF push 0x922E90
    CallAt(c, 0x0011D5E0, 0x004502D9);  // 004502D4 call 0x0011D5E0
    Push(c, c.ecx);  // 004502D9 push ecx
    c.eax = c.esp;  // 004502DA mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004502DC mov [esp+0x24], esp
    W32(c.eax, 0xBB8u);  // 004502E0 mov dword ptr [eax], 0xBB8
    c.eax = R32(0x922EA4u);  // 004502E6 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 004502EB push eax
    Push(c, c.ecx);  // 004502EC push ecx
    c.ecx = c.esp;  // 004502ED mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004502EF mov [esp+0x2C], esp
    Push(c, 0x7F77CCu);  // 004502F3 push 0x7F77CC
    W32(c.esp + 0x44u, 0x4u);  // 004502F8 mov dword ptr [esp+0x44], 0x04
    CallAt(c, 0x0011EB50, 0x00450305);  // 00450300 call 0x0011EB50
    c.eax = 0x1668B852u;  // 00450305 mov eax, 0x1668B852
    Push(c, c.eax);  // 0045030A push eax
    Push(c, c.ecx);  // 0045030B push ecx
    c.ecx = R32(c.esi);  // 0045030C mov ecx, [esi]
    c.eax = c.esp;  // 0045030E mov eax, esp
    c.edx = c.esp + 0x38u;  // 00450310 lea edx, [esp+0x38]
    W32(c.esp + 0x38u, c.esp);  // 00450314 mov [esp+0x38], esp
    Push(c, c.edx);  // 00450318 push edx
    W32(c.eax, c.ecx);  // 00450319 mov [eax], ecx
    W32(c.esp + 0x4Cu, c.edi);  // 0045031B mov [esp+0x4C], edi
    CallAt(c, 0x0044E120, 0x00450324);  // 0045031F call 0x0044E120
    c.esp = c.esp + 0x28u;  // 00450324 add esp, 0x28
    Push(c, 0x7F51E8u);  // 00450327 push 0x7F51E8
    c.ecx = c.esp + 0x14u;  // 0045032C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00450335);  // 00450330 call 0x0011EB50
    Push(c, c.ecx);  // 00450335 push ecx
    c.eax = c.esp + 0x14u;  // 00450336 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 0045033A mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0045033C mov [esp+0x1C], esp
    Push(c, c.eax);  // 00450340 push eax
    W32(c.esp + 0x2Cu, 0x5u);  // 00450341 mov dword ptr [esp+0x2C], 0x05
    CallAt(c, 0x0011D5E0, 0x0045034E);  // 00450349 call 0x0011D5E0
    c.esi = R32(c.esp + 0x18u);  // 0045034E mov esi, [esp+0x18]
    Push(c, c.esi);  // 00450352 push esi
    CallAt(c, R32(0x922B54u), 0x00450359);  // 00450353 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00450359 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0045035C lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edi);  // 00450360 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x00450369);  // 00450364 call 0x0011D640
    Push(c, c.ecx);  // 00450369 push ecx
    c.eax = c.esp;  // 0045036A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0045036C mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00450370 mov [eax], esi
    CallAt(c, 0x0012DA10, 0x00450377);  // 00450372 call 0x0012DA10
    Push(c, 0x10u);  // 00450377 push 0x10
    W32(c.eax, 0x0u);  // 00450379 mov dword ptr [eax], 0x00
    CallAt(c, R32(0x922928u), 0x00450385);  // 0045037F call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00450385 add esp, 0x08
    if (c.eax != 0) {  // 0045038A jz 0x004503A5
        W32(c.eax, 0x7F4A1Cu);  // 0045038C mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x4263F0u);  // 00450392 mov dword ptr [eax+0x04], 0x4263F0
        W32(c.eax + 0x8u, c.esi);  // 00450399 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x186A0u);  // 0045039C mov dword ptr [eax+0x0C], 0x186A0
        goto loc_004503A7;  // 004503A3 jmp 0x004503A7
    }
    c.eax = 0u;  // 004503A5 xor eax, eax
loc_004503A7:
    Push(c, 0x0u);  // 004503A7 push 0x00
    Push(c, c.eax);  // 004503A9 push eax
    Push(c, c.esi);  // 004503AA push esi
    Push(c, 0x0u);  // 004503AB push 0x00
    Push(c, 0x0u);  // 004503AD push 0x00
    Push(c, 0x0u);  // 004503AF push 0x00
    CallAt(c, R32(0x92216Cu), 0x004503B7);  // 004503B1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004503B7 add esp, 0x18
    Push(c, 0x82DDA8u);  // 004503BA push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004503BF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004503C8);  // 004503C3 call 0x0011EB50
    c.ebx = 0x6u;  // 004503C8 mov ebx, 0x06
    Push(c, 0x7F8594u);  // 004503CD push 0x7F8594
    c.ecx = c.esp + 0x14u;  // 004503D2 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebx);  // 004503D6 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x004503DF);  // 004503DA call 0x0011EB50
    Push(c, 0x0u);  // 004503DF push 0x00
    Push(c, 0x0u);  // 004503E1 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 004503E3 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004503E7 push ecx
    c.edx = c.esp + 0x1Cu;  // 004503E8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004503EC push edx
    W8(c.esp + 0x34u, uint8_t(0x7u));  // 004503ED mov byte ptr [esp+0x34], 0x07
    CallAt(c, R32(0x9221D0u), 0x004503F8);  // 004503F2 call [0x009221D0]
    Push(c, c.esi);  // 004503F8 push esi
    c.ebp = c.eax;  // 004503F9 mov ebp, eax
    CallAt(c, 0x0011DB20, 0x00450400);  // 004503FB call 0x0011DB20
    c.edi = c.eax;  // 00450400 mov edi, eax
    c.esp = c.esp + 0x14u;  // 00450402 add esp, 0x14
    if (c.edi == 0) {  // 00450407 jnz 0x0045040E
        c.edi = 0x922E94u;  // 00450409 mov edi, 0x922E94
    }
    Push(c, 0x714CEA67u);  // 0045040E push 0x714CEA67
    c.ecx = c.edi;  // 00450413 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0045041A);  // 00450415 call 0x0011DB70
    if (c.eax == 0) {  // 0045041C jnz 0x0045042C
        Push(c, 0xFFFFFFFFu);  // 0045041E push 0xFFFFFFFF
        Push(c, 0x714CEA67u);  // 00450420 push 0x714CEA67
        c.ecx = c.edi;  // 00450425 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0045042C);  // 00450427 call 0x0011EA10
    }
    c.ecx = c.esp + 0x10u;  // 0045042C lea ecx, [esp+0x10]
    W32(c.eax, c.ebp);  // 00450430 mov [eax], ebp
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00450432 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x0045043B);  // 00450436 call 0x0011D640
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0045043B or ebx, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 0045043E lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.ebx);  // 00450442 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x0045044B);  // 00450446 call 0x0011D640
    Push(c, 0xCu);  // 0045044B push 0x0C
    CallAt(c, R32(0x922928u), 0x00450453);  // 0045044D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00450453 add esp, 0x04
    if (c.eax != 0) {  // 00450458 jz 0x0045046C
        W32(c.eax, 0x7F5BA0u);  // 0045045A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x421590u);  // 00450460 mov dword ptr [eax+0x04], 0x421590
        W32(c.eax + 0x8u, c.esi);  // 00450467 mov [eax+0x08], esi
        goto loc_0045046E;  // 0045046A jmp 0x0045046E
    }
    c.eax = 0u;  // 0045046C xor eax, eax
loc_0045046E:
    Push(c, 0x0u);  // 0045046E push 0x00
    Push(c, c.eax);  // 00450470 push eax
    Push(c, c.esi);  // 00450471 push esi
    Push(c, 0x0u);  // 00450472 push 0x00
    Push(c, 0x0u);  // 00450474 push 0x00
    Push(c, 0x0u);  // 00450476 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0045047E);  // 00450478 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 0045047E mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00450483 add esp, 0x18
    if (c.eax != 0) {  // 00450488 jz 0x0045048F
        c.esi = c.eax + 0x4u;  // 0045048A lea esi, [eax+0x04]
        goto loc_00450491;  // 0045048D jmp 0x00450491
    }
    c.esi = 0u;  // 0045048F xor esi, esi
loc_00450491:
    c.edx = R32(0x922EA4u);  // 00450491 mov edx, [0x00922EA4]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00450497 mov byte ptr [esp+0x14], 0x00
    c.eax = R32(c.esp + 0x14u);  // 0045049C mov eax, [esp+0x14]
    Push(c, c.eax);  // 004504A0 push eax
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 004504A1 mov byte ptr [esp+0x18], 0x00
    c.ecx = R32(c.esp + 0x18u);  // 004504A6 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 004504AA push ecx
    Push(c, c.edx);  // 004504AB push edx
    Push(c, c.ecx);  // 004504AC push ecx
    c.ecx = c.esp;  // 004504AD mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004504AF mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 004504B3 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x004504BD);  // 004504B8 call 0x0011D5E0
    Push(c, c.ecx);  // 004504BD push ecx
    c.eax = c.esp;  // 004504BE mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004504C0 mov [esp+0x28], esp
    W32(c.eax, 0xBB8u);  // 004504C4 mov dword ptr [eax], 0xBB8
    c.eax = R32(0x922EA4u);  // 004504CA mov eax, [0x00922EA4]
    Push(c, c.eax);  // 004504CF push eax
    Push(c, c.ecx);  // 004504D0 push ecx
    c.ecx = c.esp;  // 004504D1 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 004504D3 mov [esp+0x30], esp
    Push(c, 0x7F779Cu);  // 004504D7 push 0x7F779C
    W32(c.esp + 0x44u, 0x8u);  // 004504DC mov dword ptr [esp+0x44], 0x08
    CallAt(c, 0x0011EB50, 0x004504E9);  // 004504E4 call 0x0011EB50
    c.eax = 0x1668B852u;  // 004504E9 mov eax, 0x1668B852
    Push(c, c.eax);  // 004504EE push eax
    Push(c, c.ecx);  // 004504EF push ecx
    c.ecx = R32(c.esi);  // 004504F0 mov ecx, [esi]
    c.eax = c.esp;  // 004504F2 mov eax, esp
    c.edx = c.esp + 0x34u;  // 004504F4 lea edx, [esp+0x34]
    W32(c.esp + 0x3Cu, c.esp);  // 004504F8 mov [esp+0x3C], esp
    Push(c, c.edx);  // 004504FC push edx
    W32(c.eax, c.ecx);  // 004504FD mov [eax], ecx
    W32(c.esp + 0x4Cu, c.ebx);  // 004504FF mov [esp+0x4C], ebx
    CallAt(c, 0x0044E120, 0x00450508);  // 00450503 call 0x0044E120
    c.esp = c.esp + 0x28u;  // 00450508 add esp, 0x28
    Push(c, 0x7F778Cu);  // 0045050B push 0x7F778C
    c.ecx = c.esp + 0x18u;  // 00450510 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00450519);  // 00450514 call 0x0011EB50
    Push(c, c.ecx);  // 00450519 push ecx
    c.eax = c.esp + 0x18u;  // 0045051A lea eax, [esp+0x18]
    c.ecx = c.esp;  // 0045051E mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00450520 mov [esp+0x1C], esp
    Push(c, c.eax);  // 00450524 push eax
    W32(c.esp + 0x2Cu, 0x9u);  // 00450525 mov dword ptr [esp+0x2C], 0x09
    CallAt(c, 0x0011D5E0, 0x00450532);  // 0045052D call 0x0011D5E0
    c.esi = R32(c.esp + 0x14u);  // 00450532 mov esi, [esp+0x14]
    Push(c, c.esi);  // 00450536 push esi
    CallAt(c, R32(0x922B54u), 0x0045053D);  // 00450537 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0045053D add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00450540 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.ebx);  // 00450544 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x0045054D);  // 00450548 call 0x0011D640
    Push(c, c.ecx);  // 0045054D push ecx
    c.eax = c.esp;  // 0045054E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00450550 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00450554 mov [eax], esi
    CallAt(c, 0x0012DA10, 0x0045055B);  // 00450556 call 0x0012DA10
    Push(c, 0x10u);  // 0045055B push 0x10
    W32(c.eax, 0x0u);  // 0045055D mov dword ptr [eax], 0x00
    CallAt(c, R32(0x922928u), 0x00450569);  // 00450563 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00450569 add esp, 0x08
    if (c.eax != 0) {  // 0045056E jz 0x00450589
        W32(c.eax, 0x7F4A1Cu);  // 00450570 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x4263F0u);  // 00450576 mov dword ptr [eax+0x04], 0x4263F0
        W32(c.eax + 0x8u, c.esi);  // 0045057D mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1ADB0u);  // 00450580 mov dword ptr [eax+0x0C], 0x1ADB0
        goto loc_0045058B;  // 00450587 jmp 0x0045058B
    }
    c.eax = 0u;  // 00450589 xor eax, eax
loc_0045058B:
    Push(c, 0x0u);  // 0045058B push 0x00
    Push(c, c.eax);  // 0045058D push eax
    Push(c, c.esi);  // 0045058E push esi
    Push(c, 0x0u);  // 0045058F push 0x00
    Push(c, 0x0u);  // 00450591 push 0x00
    Push(c, 0x0u);  // 00450593 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0045059B);  // 00450595 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045059B add esp, 0x18
    Push(c, 0x82DDA8u);  // 0045059E push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004505A3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004505AC);  // 004505A7 call 0x0011EB50
    Push(c, 0x7F81B8u);  // 004505AC push 0x7F81B8
    c.ecx = c.esp + 0x18u;  // 004505B1 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, 0xAu);  // 004505B5 mov dword ptr [esp+0x28], 0x0A
    CallAt(c, 0x0011EB50, 0x004505C2);  // 004505BD call 0x0011EB50
    Push(c, 0x0u);  // 004505C2 push 0x00
    Push(c, 0x0u);  // 004505C4 push 0x00
    c.ecx = c.esp + 0x18u;  // 004505C6 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004505CA push ecx
    c.edx = c.esp + 0x20u;  // 004505CB lea edx, [esp+0x20]
    Push(c, c.edx);  // 004505CF push edx
    W8(c.esp + 0x34u, uint8_t(0xBu));  // 004505D0 mov byte ptr [esp+0x34], 0x0B
    CallAt(c, R32(0x9221D0u), 0x004505DB);  // 004505D5 call [0x009221D0]
    Push(c, c.esi);  // 004505DB push esi
    c.ebp = c.eax;  // 004505DC mov ebp, eax
    CallAt(c, 0x0011DB20, 0x004505E3);  // 004505DE call 0x0011DB20
    c.edi = c.eax;  // 004505E3 mov edi, eax
    c.esp = c.esp + 0x14u;  // 004505E5 add esp, 0x14
    if (c.edi == 0) {  // 004505EA jnz 0x004505F1
        c.edi = 0x922E94u;  // 004505EC mov edi, 0x922E94
    }
    Push(c, 0x714CEA67u);  // 004505F1 push 0x714CEA67
    c.ecx = c.edi;  // 004505F6 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004505FD);  // 004505F8 call 0x0011DB70
    if (c.eax == 0) {  // 004505FF jnz 0x0045060E
        Push(c, c.ebx);  // 00450601 push ebx
        Push(c, 0x714CEA67u);  // 00450602 push 0x714CEA67
        c.ecx = c.edi;  // 00450607 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0045060E);  // 00450609 call 0x0011EA10
    }
    c.ecx = c.esp + 0x14u;  // 0045060E lea ecx, [esp+0x14]
    W32(c.eax, c.ebp);  // 00450612 mov [eax], ebp
    W8(c.esp + 0x24u, uint8_t(0xAu));  // 00450614 mov byte ptr [esp+0x24], 0x0A
    CallAt(c, 0x0011D640, 0x0045061E);  // 00450619 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0045061E lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.ebx);  // 00450622 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x0045062B);  // 00450626 call 0x0011D640
    Push(c, 0xCu);  // 0045062B push 0x0C
    CallAt(c, R32(0x922928u), 0x00450633);  // 0045062D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00450633 add esp, 0x04
    if (c.eax != 0) {  // 00450638 jz 0x0045064C
        W32(c.eax, 0x7F5BA0u);  // 0045063A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x421590u);  // 00450640 mov dword ptr [eax+0x04], 0x421590
        W32(c.eax + 0x8u, c.esi);  // 00450647 mov [eax+0x08], esi
        goto loc_0045064E;  // 0045064A jmp 0x0045064E
    }
    c.eax = 0u;  // 0045064C xor eax, eax
loc_0045064E:
    Push(c, 0x0u);  // 0045064E push 0x00
    Push(c, c.eax);  // 00450650 push eax
    Push(c, c.esi);  // 00450651 push esi
    Push(c, 0x0u);  // 00450652 push 0x00
    Push(c, 0x0u);  // 00450654 push 0x00
    Push(c, 0x0u);  // 00450656 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0045065E);  // 00450658 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 0045065E mov eax, [0x00921CBC]
    W8(c.eax + 0x260u, uint8_t(0x0u));  // 00450663 mov byte ptr [eax+0x260], 0x00
    c.eax = R32(0x921CBCu);  // 0045066A mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 0045066F add esp, 0x18
    if (c.eax != 0) {  // 00450674 jz 0x0045067B
        c.ecx = c.eax + 0x4u;  // 00450676 lea ecx, [eax+0x04]
        goto loc_0045067D;  // 00450679 jmp 0x0045067D
    }
    c.ecx = 0u;  // 0045067B xor ecx, ecx
loc_0045067D:
    c.eax = 0xD06E3679u;  // 0045067D mov eax, 0xD06E3679
    Push(c, c.eax);  // 00450682 push eax
    Push(c, c.ecx);  // 00450683 push ecx
    c.ecx = R32(c.ecx);  // 00450684 mov ecx, [ecx]
    c.eax = c.esp;  // 00450686 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00450688 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0045068C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00450693);  // 0045068E call 0x0011E570
    c.eax = R32(0x921CBCu);  // 00450693 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00450698 add esp, 0x08
    if (c.eax != 0) {  // 0045069D jz 0x004506A4
        c.eax = c.eax + 0x4u;  // 0045069F add eax, 0x04
        goto loc_004506A6;  // 004506A2 jmp 0x004506A6
    }
    c.eax = 0u;  // 004506A4 xor eax, eax
loc_004506A6:
    c.esi = R32(c.eax);  // 004506A6 mov esi, [eax]
    Push(c, 0xCu);  // 004506A8 push 0x0C
    CallAt(c, R32(0x922928u), 0x004506B0);  // 004506AA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004506B0 add esp, 0x04
    if (c.eax != 0) {  // 004506B5 jz 0x004506C9
        W32(c.eax, 0x7F5BA0u);  // 004506B7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4492C0u);  // 004506BD mov dword ptr [eax+0x04], 0x4492C0
        W32(c.eax + 0x8u, c.esi);  // 004506C4 mov [eax+0x08], esi
        goto loc_004506CB;  // 004506C7 jmp 0x004506CB
    }
    c.eax = 0u;  // 004506C9 xor eax, eax
loc_004506CB:
    Push(c, 0x0u);  // 004506CB push 0x00
    Push(c, c.eax);  // 004506CD push eax
    Push(c, c.esi);  // 004506CE push esi
    Push(c, 0x0u);  // 004506CF push 0x00
    Push(c, 0x0u);  // 004506D1 push 0x00
    Push(c, 0x0u);  // 004506D3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004506DB);  // 004506D5 call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 004506DB mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 004506DF add esp, 0x18
    c.edi = Pop(c);  // 004506E2 pop edi
    c.esi = Pop(c);  // 004506E3 pop esi
    c.ebp = Pop(c);  // 004506E4 pop ebp
    W32(c.fs_base, c.ecx);  // 004506E5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004506EC pop ebx
    c.esp = c.esp + 0x18u;  // 004506ED add esp, 0x18
    return Ret(c);  // 004506F0 ret
}

// BroLvl_prologue_Event1Truck_WaitTill_450BD0 (00450BD0): a piece of BroLvl_prologue_Event1Truck (+0x4D0); the texts event1_stuka3_path, script_origin, event1_aa_2, plane_explode_a_effect, plane_fire_trail, targetname, md_47, plane_explode_ground_a_effect; calls ScriptString_Copy, ScriptString_FromText, BroLvl_prologue_SpawnVehicleDrone, ScriptString_Release, ScrIface_Jump9E8, BroLvl_prologue_KeyTable_GetArrayOrAdd, DynArray_Resize4_PROLOGUE, Scr_WaitTill, ScriptKeyTable_Find, KeyTable_Set, ScrEnt_UpdateField30B1, Scr_Wait, Scr_StartThread_ent_arrent_vec_i_PROLOGUE, BroLvl_prologue_ArtilleryFireLoop; the script interface's 0x922B20, 0x9222F0, 0x9224FC, 0x922928, 0x92216C, 0x9221C4, 0x9221EC, 0x9221DC, 0x922BA0, 0x922290, 0x922B38, 0x92250C, 0x9227B8, 0x9227A4, 0x9221D0, 0x922888, 0x9221A4, 0x922444, 0x9221F4, 0x922540; an SEH frame
void BroLvl_prologue_Event1Truck_WaitTill_450BD0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00450BD0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00450BD6 push 0xFFFFFFFF
    Push(c, 0x33D678u);  // 00450BD8 push 0x33D678
    Push(c, c.eax);  // 00450BDD push eax
    c.eax = R32(0x921CBCu);  // 00450BDE mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 00450BE3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 00450BEA sub esp, 0x48
    ua = c.eax;
    Push(c, c.ebx);  // 00450BEF push ebx
    Push(c, c.ebp);  // 00450BF0 push ebp
    Push(c, c.esi);  // 00450BF1 push esi
    Push(c, c.edi);  // 00450BF2 push edi
    if (ua != 0) {  // 00450BF3 jz 0x00450BFA
        c.esi = c.eax + 0x4u;  // 00450BF5 lea esi, [eax+0x04]
        goto loc_00450BFC;  // 00450BF8 jmp 0x00450BFC
    }
    c.esi = 0u;  // 00450BFA xor esi, esi
loc_00450BFC:
    c.edx = R32(0x922EA4u);  // 00450BFC mov edx, [0x00922EA4]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00450C02 mov byte ptr [esp+0x14], 0x00
    c.eax = R32(c.esp + 0x14u);  // 00450C07 mov eax, [esp+0x14]
    Push(c, c.eax);  // 00450C0B push eax
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 00450C0C mov byte ptr [esp+0x18], 0x00
    c.ecx = R32(c.esp + 0x18u);  // 00450C11 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 00450C15 push ecx
    Push(c, c.edx);  // 00450C16 push edx
    Push(c, c.ecx);  // 00450C17 push ecx
    c.ecx = c.esp;  // 00450C18 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00450C1A mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 00450C1E push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00450C28);  // 00450C23 call 0x0011D5E0
    LoadSS(c, 0, R32(0x7C6490u));  // 00450C28 movss xmm0, dword ptr [0x007C6490]
    Push(c, c.ecx);  // 00450C30 push ecx
    c.eax = c.esp;  // 00450C31 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00450C33 mov [esp+0x24], esp
    Push(c, c.ecx);  // 00450C37 push ecx
    W32(c.eax, 0x2710u);  // 00450C38 mov dword ptr [eax], 0x2710
    W32(c.esp + 0x28u, c.esp);  // 00450C3E mov [esp+0x28], esp
    c.eax = c.esp;  // 00450C42 mov eax, esp
    Push(c, c.ecx);  // 00450C44 push ecx
    c.ecx = c.esp;  // 00450C45 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00450C47 mov [esp+0x2C], esp
    Push(c, 0x7F864Cu);  // 00450C4B push 0x7F864C
    W32(c.esp + 0x80u, 0x0u);  // 00450C50 mov dword ptr [esp+0x80], 0x00
    W32(c.eax, c.xmm[0].u[0]);  // 00450C5B movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00450C64);  // 00450C5F call 0x0011EB50
    c.eax = 0x229C91ACu;  // 00450C64 mov eax, 0x229C91AC
    Push(c, c.eax);  // 00450C69 push eax
    Push(c, c.ecx);  // 00450C6A push ecx
    c.ecx = R32(c.esi);  // 00450C6B mov ecx, [esi]
    c.eax = c.esp;  // 00450C6D mov eax, esp
    c.edx = c.esp + 0x38u;  // 00450C6F lea edx, [esp+0x38]
    W32(c.esp + 0x38u, c.esp);  // 00450C73 mov [esp+0x38], esp
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00450C77 or ebp, 0xFFFFFFFF
    Push(c, c.edx);  // 00450C7A push edx
    W32(c.eax, c.ecx);  // 00450C7B mov [eax], ecx
    W32(c.esp + 0x88u, c.ebp);  // 00450C7D mov [esp+0x88], ebp
    CallAt(c, 0x0044E120, 0x00450C89);  // 00450C84 call 0x0044E120
    c.esp = c.esp + 0x28u;  // 00450C89 add esp, 0x28
    Push(c, 0x83AB88u);  // 00450C8C push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00450C91 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00450C9A);  // 00450C95 call 0x0011EB50
    c.esi = R32(c.esp + 0x14u);  // 00450C9A mov esi, [esp+0x14]
    c.eax = c.esp + 0x4Cu;  // 00450C9E lea eax, [esp+0x4C]
    Push(c, c.esi);  // 00450CA2 push esi
    Push(c, c.eax);  // 00450CA3 push eax
    W32(c.esp + 0x68u, 0x1u);  // 00450CA4 mov dword ptr [esp+0x68], 0x01
    CallAt(c, R32(0x922B20u), 0x00450CB2);  // 00450CAC call [0x00922B20]
    c.ecx = R32(c.eax);  // 00450CB2 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00450CB4 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00450CB7 mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 00450CBA mov [esp+0x24], ecx
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 00450CBE movss xmm2, dword ptr [esp+0x24]
    W32(c.esp + 0x28u, c.edx);  // 00450CC4 mov [esp+0x28], edx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00450CC8 movss xmm1, dword ptr [esp+0x28]
    Push(c, 0x0u);  // 00450CCE push 0x00
    c.ecx = c.esp + 0x34u;  // 00450CD0 lea ecx, [esp+0x34]
    W32(c.esp + 0x30u, c.eax);  // 00450CD4 mov [esp+0x30], eax
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00450CD8 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 00450CDE addss xmm0, [0x007E5BF0]
    Push(c, c.ecx);  // 00450CE6 push ecx
    c.edx = c.esp + 0x20u;  // 00450CE7 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00450CEB push edx
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 00450CEC movss [esp+0x3C], xmm2
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 00450CF2 movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00450CF8 movss [esp+0x44], xmm0
    CallAt(c, R32(0x9222F0u), 0x00450D04);  // 00450CFE call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00450D04 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00450D07 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 00450D0B mov ebx, eax
    W32(c.esp + 0x60u, c.ebp);  // 00450D0D mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x00450D16);  // 00450D11 call 0x0011D640
    Push(c, c.esi);  // 00450D16 push esi
    Push(c, c.ebx);  // 00450D17 push ebx
    CallAt(c, R32(0x9224FCu), 0x00450D1E);  // 00450D18 call [0x009224FC]
    c.eax = R32(0x921CBCu);  // 00450D1E mov eax, [0x00921CBC]
    c.eax = R32(c.eax + 0x850u);  // 00450D23 mov eax, [eax+0x850]
    Push(c, c.esi);  // 00450D29 push esi
    Push(c, c.eax);  // 00450D2A push eax
    CallAt(c, R32(0x9224FCu), 0x00450D31);  // 00450D2B call [0x009224FC]
    LoadSS(c, 0, R32(0x83ECA0u));  // 00450D31 movss xmm0, dword ptr [0x0083ECA0]
    Push(c, 0x10u);  // 00450D39 push 0x10
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00450D3B movss [esp+0x28], xmm0
    CallAt(c, R32(0x922928u), 0x00450D47);  // 00450D41 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 00450D47 add esp, 0x14
    if (c.eax != 0) {  // 00450D4C jz 0x00450D67
        c.ecx = R32(c.esp + 0x14u);  // 00450D4E mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4A70u);  // 00450D52 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x420850u);  // 00450D58 mov dword ptr [eax+0x04], 0x420850
        W32(c.eax + 0x8u, c.esi);  // 00450D5F mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00450D62 mov [eax+0x0C], ecx
        goto loc_00450D69;  // 00450D65 jmp 0x00450D69
    }
    c.eax = 0u;  // 00450D67 xor eax, eax
loc_00450D69:
    Push(c, 0x0u);  // 00450D69 push 0x00
    Push(c, c.eax);  // 00450D6B push eax
    Push(c, c.esi);  // 00450D6C push esi
    Push(c, 0x0u);  // 00450D6D push 0x00
    Push(c, 0x0u);  // 00450D6F push 0x00
    Push(c, 0x0u);  // 00450D71 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00450D79);  // 00450D73 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00450D79 add esp, 0x18
    Push(c, 0x7F65C0u);  // 00450D7C push 0x7F65C0
    c.ecx = c.esp + 0x14u;  // 00450D81 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00450D8A);  // 00450D85 call 0x0011EB50
    Push(c, 0x0u);  // 00450D8A push 0x00
    Push(c, 0x0u);  // 00450D8C push 0x00
    Push(c, 0x0u);  // 00450D8E push 0x00
    c.edx = c.esp + 0x1Cu;  // 00450D90 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00450D94 push 0xD786B4C
    Push(c, c.edx);  // 00450D99 push edx
    W32(c.esp + 0x74u, 0x2u);  // 00450D9A mov dword ptr [esp+0x74], 0x02
    CallAt(c, R32(0x9221C4u), 0x00450DA8);  // 00450DA2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00450DA8 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00450DAB lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00450DAF mov edi, eax
    W32(c.esp + 0x60u, c.ebp);  // 00450DB1 mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x00450DBA);  // 00450DB5 call 0x0011D640
    LoadSS(c, 0, R32(0x83EB20u));  // 00450DBA movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00450DC2 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x7BD0C8u));  // 00450DC8 movss xmm0, dword ptr [0x007BD0C8]
    Push(c, 0x18u);  // 00450DD0 push 0x18
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00450DD2 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x00450DDE);  // 00450DD8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00450DDE add esp, 0x04
    if (c.eax != 0) {  // 00450DE3 jz 0x00450E08
        c.ecx = R32(c.esp + 0x14u);  // 00450DE5 mov ecx, [esp+0x14]
        c.edx = R32(c.esp + 0x10u);  // 00450DE9 mov edx, [esp+0x10]
        W32(c.eax, 0x7F4A4Cu);  // 00450DED mov dword ptr [eax], 0x7F4A4C
        W32(c.eax + 0x4u, 0x425ED0u);  // 00450DF3 mov dword ptr [eax+0x04], 0x425ED0
        W32(c.eax + 0x8u, c.edi);  // 00450DFA mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00450DFD mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ecx);  // 00450E00 mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.edx);  // 00450E03 mov [eax+0x14], edx
        goto loc_00450E0A;  // 00450E06 jmp 0x00450E0A
    }
    c.eax = 0u;  // 00450E08 xor eax, eax
loc_00450E0A:
    Push(c, 0x0u);  // 00450E0A push 0x00
    Push(c, c.eax);  // 00450E0C push eax
    Push(c, c.edi);  // 00450E0D push edi
    Push(c, 0x0u);  // 00450E0E push 0x00
    Push(c, 0x0u);  // 00450E10 push 0x00
    Push(c, 0x0u);  // 00450E12 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00450E1A);  // 00450E14 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00450E1A mov eax, [0x00921CBC]
    c.eax = R32(c.eax + 0x850u);  // 00450E1F mov eax, [eax+0x850]
    Push(c, c.eax);  // 00450E25 push eax
    CallAt(c, 0x0011DB20, 0x00450E2B);  // 00450E26 call 0x0011DB20
    c.esp = c.esp + 0x1Cu;  // 00450E2B add esp, 0x1C
    if (c.eax == 0) {  // 00450E30 jnz 0x00450E37
        c.eax = 0x922E94u;  // 00450E32 mov eax, 0x922E94
    }
    Push(c, 0x78250ED9u);  // 00450E37 push 0x78250ED9
    c.ecx = c.eax;  // 00450E3C mov ecx, eax
    CallAt(c, 0x0045CC20, 0x00450E43);  // 00450E3E call 0x0045CC20
    c.edi = c.eax;  // 00450E43 mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 00450E45 mov eax, [edi+0x08]
    if (int32_t(c.eax) == 0) {  // 00450E4A jnbe 0x00450E57
        Push(c, 0x4u);  // 00450E4C push 0x04
        Push(c, 0x1u);  // 00450E4E push 0x01
        c.ecx = c.edi;  // 00450E50 mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x00450E57);  // 00450E52 call 0x0045CAD0
    }
    c.edi = R32(c.edi);  // 00450E57 mov edi, [edi]
    c.eax = R32(c.edi);  // 00450E59 mov eax, [edi]
    Push(c, c.eax);  // 00450E5B push eax
    CallAt(c, R32(0x9221ECu), 0x00450E62);  // 00450E5C call [0x009221EC]
    c.esp = c.esp + 0x4u;  // 00450E62 add esp, 0x04
    c.eax = 0xE09C7AE1u;  // 00450E65 mov eax, 0xE09C7AE1
    Push(c, c.eax);  // 00450E6A push eax
    Push(c, c.ecx);  // 00450E6B push ecx
    c.eax = c.esp;  // 00450E6C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00450E6E mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00450E72 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00450E79);  // 00450E74 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00450E79 add esp, 0x08
    Push(c, 0x7F6A48u);  // 00450E7C push 0x7F6A48
    c.ecx = c.esp + 0x14u;  // 00450E81 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00450E8A);  // 00450E85 call 0x0011EB50
    Push(c, 0x0u);  // 00450E8A push 0x00
    Push(c, 0x0u);  // 00450E8C push 0x00
    Push(c, 0x0u);  // 00450E8E push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00450E90 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00450E94 push ecx
    Push(c, c.ebx);  // 00450E95 push ebx
    W32(c.esp + 0x74u, 0x3u);  // 00450E96 mov dword ptr [esp+0x74], 0x03
    CallAt(c, R32(0x9221DCu), 0x00450EA4);  // 00450E9E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00450EA4 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00450EA7 lea ecx, [esp+0x10]
    W32(c.esp + 0x60u, c.ebp);  // 00450EAB mov [esp+0x60], ebp
    CallAt(c, 0x0011D640, 0x00450EB4);  // 00450EAF call 0x0011D640
    c.edx = R32(0x921CBCu);  // 00450EB4 mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x850u);  // 00450EBA mov eax, [edx+0x850]
    Push(c, c.eax);  // 00450EC0 push eax
    CallAt(c, 0x0011DB20, 0x00450EC6);  // 00450EC1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00450EC6 add esp, 0x04
    if (c.eax == 0) {  // 00450ECB jnz 0x00450ED2
        c.eax = 0x922E94u;  // 00450ECD mov eax, 0x922E94
    }
    Push(c, 0x78250ED9u);  // 00450ED2 push 0x78250ED9
    c.ecx = c.eax;  // 00450ED7 mov ecx, eax
    CallAt(c, 0x0045CC20, 0x00450EDE);  // 00450ED9 call 0x0045CC20
    c.edi = c.eax;  // 00450EDE mov edi, eax
    if (R32(c.edi + 0x8u) <= 0x1u) {  // 00450EE4 jnbe 0x00450EF1
        Push(c, 0x5u);  // 00450EE6 push 0x05
        Push(c, 0x2u);  // 00450EE8 push 0x02
        c.ecx = c.edi;  // 00450EEA mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x00450EF1);  // 00450EEC call 0x0045CAD0
    }
    c.eax = R32(c.edi);  // 00450EF1 mov eax, [edi]
    c.eax = c.eax + 0x4u;  // 00450EF3 add eax, 0x04
    c.eax = R32(c.eax);  // 00450EF6 mov eax, [eax]
    Push(c, c.eax);  // 00450EF8 push eax
    CallAt(c, R32(0x9221ECu), 0x00450EFF);  // 00450EF9 call [0x009221EC]
    c.eax = c.esp + 0x50u;  // 00450EFF lea eax, [esp+0x50]
    Push(c, c.esi);  // 00450F03 push esi
    Push(c, c.eax);  // 00450F04 push eax
    CallAt(c, R32(0x922BA0u), 0x00450F0B);  // 00450F05 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00450F0B mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00450F0D movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x34u, c.ecx);  // 00450F15 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 00450F19 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 00450F1C mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 00450F20 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x34u;  // 00450F23 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00450F27 push ecx
    c.edx = c.esp + 0x2Cu;  // 00450F28 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00450F2C push edx
    W32(c.esp + 0x44u, c.eax);  // 00450F2D mov [esp+0x44], eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00450F31 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00450F37 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00450F3D movss [esp+0x38], xmm0
    CallAt(c, R32(0x922290u), 0x00450F49);  // 00450F43 call [0x00922290]
    c.eax = R32(c.esp + 0x30u);  // 00450F49 mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x34u);  // 00450F4D mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 00450F51 mov edx, [esp+0x38]
    Push(c, c.esi);  // 00450F55 push esi
    W32(c.esp + 0x40u, c.eax);  // 00450F56 mov [esp+0x40], eax
    W32(c.esp + 0x44u, c.ecx);  // 00450F5A mov [esp+0x44], ecx
    W32(c.esp + 0x48u, c.edx);  // 00450F5E mov [esp+0x48], edx
    CallAt(c, R32(0x922B38u), 0x00450F68);  // 00450F62 call [0x00922B38]
    FstpF(c, c.esp + 0x2Cu);  // 00450F68 fstp [esp+0x2C]
    LoadSS(c, 3, R32(c.esp + 0x2Cu));  // 00450F6C movss xmm3, dword ptr [esp+0x2C]
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 00450F72 movss xmm0, dword ptr [esp+0x48]
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 00450F78 movss xmm1, dword ptr [esp+0x44]
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 00450F7E movss xmm2, dword ptr [esp+0x40]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00450F84 mulss xmm0, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00450F88 mulss xmm1, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00450F8C mulss xmm2, xmm3
    LoadSS(c, 3, R32(0x83EC24u));  // 00450F90 movss xmm3, dword ptr [0x0083EC24]
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 00450F98 movss [esp+0x58], xmm2
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 00450F9E movss [esp+0x5C], xmm1
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00450FA4 movss [esp+0x60], xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00450FAA mulss xmm0, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00450FAE mulss xmm1, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00450FB2 mulss xmm2, xmm3
    Push(c, c.esi);  // 00450FB6 push esi
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 00450FB7 movss [esp+0x50], xmm2
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 00450FBD movss [esp+0x54], xmm1
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00450FC3 movss [esp+0x58], xmm0
    CallAt(c, 0x0011DB20, 0x00450FCE);  // 00450FC9 call 0x0011DB20
    c.edi = c.eax;  // 00450FCE mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 00450FD0 add esp, 0x1C
    if (c.edi == 0) {  // 00450FD5 jnz 0x00450FDC
        c.edi = 0x922E94u;  // 00450FD7 mov edi, 0x922E94
    }
    Push(c, 0x7C43E15u);  // 00450FDC push 0x7C43E15
    c.ecx = c.edi;  // 00450FE1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00450FE8);  // 00450FE3 call 0x0011DB70
    if (c.eax == 0) {  // 00450FEA jnz 0x00450FF9
        Push(c, c.eax);  // 00450FEC push eax
        Push(c, 0x7C43E15u);  // 00450FED push 0x7C43E15
        c.ecx = c.edi;  // 00450FF2 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00450FF9);  // 00450FF4 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00450FF9 mov eax, [eax]
    Push(c, c.eax);  // 00450FFB push eax
    CallAt(c, R32(0x92250Cu), 0x00451002);  // 00450FFC call [0x0092250C]
    Push(c, c.esi);  // 00451002 push esi
    CallAt(c, 0x0011DB20, 0x00451008);  // 00451003 call 0x0011DB20
    c.edi = c.eax;  // 00451008 mov edi, eax
    c.esp = c.esp + 0x8u;  // 0045100A add esp, 0x08
    if (c.edi == 0) {  // 0045100F jnz 0x00451016
        c.edi = 0x922E94u;  // 00451011 mov edi, 0x922E94
    }
    Push(c, 0x7C43E15u);  // 00451016 push 0x7C43E15
    c.ecx = c.edi;  // 0045101B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00451022);  // 0045101D call 0x0011DB70
    if (c.eax == 0) {  // 00451024 jnz 0x00451033
        Push(c, c.eax);  // 00451026 push eax
        Push(c, 0x7C43E15u);  // 00451027 push 0x7C43E15
        c.ecx = c.edi;  // 0045102C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00451033);  // 0045102E call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00451033 mov eax, [eax]
    Push(c, 0x0u);  // 00451035 push 0x00
    Push(c, 0x0u);  // 00451037 push 0x00
    Push(c, 0x40A00000u);  // 00451039 push 0x40A00000
    c.ecx = c.esp + 0x40u;  // 0045103E lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00451042 push ecx
    Push(c, c.eax);  // 00451043 push eax
    CallAt(c, R32(0x9227B8u), 0x0045104A);  // 00451044 call [0x009227B8]
    Push(c, c.esi);  // 0045104A push esi
    CallAt(c, 0x0011DB20, 0x00451050);  // 0045104B call 0x0011DB20
    c.edi = c.eax;  // 00451050 mov edi, eax
    c.esp = c.esp + 0x18u;  // 00451052 add esp, 0x18
    if (c.edi == 0) {  // 00451057 jnz 0x0045105E
        c.edi = 0x922E94u;  // 00451059 mov edi, 0x922E94
    }
    Push(c, 0x7C43E15u);  // 0045105E push 0x7C43E15
    c.ecx = c.edi;  // 00451063 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0045106A);  // 00451065 call 0x0011DB70
    if (c.eax == 0) {  // 0045106C jnz 0x0045107B
        Push(c, c.eax);  // 0045106E push eax
        Push(c, 0x7C43E15u);  // 0045106F push 0x7C43E15
        c.ecx = c.edi;  // 00451074 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0045107B);  // 00451076 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0045107B mov eax, [eax]
    Push(c, 0x40A00000u);  // 0045107D push 0x40A00000
    c.edx = c.esp + 0x44u;  // 00451082 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00451086 push edx
    Push(c, c.eax);  // 00451087 push eax
    CallAt(c, R32(0x9227A4u), 0x0045108E);  // 00451088 call [0x009227A4]
    c.esp = c.esp + 0x8u;  // 0045108E add esp, 0x08
    c.eax = c.esp;  // 00451091 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00451093 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00451097 mov [eax], esi
    CallAt(c, 0x0014B780, 0x0045109E);  // 00451099 call 0x0014B780
    c.esp = c.esp + 0x4u;  // 0045109E add esp, 0x04
    Push(c, 0x7F5E14u);  // 004510A1 push 0x7F5E14
    c.ecx = c.esp + 0x14u;  // 004510A6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004510AF);  // 004510AA call 0x0011EB50
    Push(c, 0x0u);  // 004510AF push 0x00
    Push(c, 0x0u);  // 004510B1 push 0x00
    Push(c, 0x0u);  // 004510B3 push 0x00
    c.eax = c.esp + 0x1Cu;  // 004510B5 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004510B9 push eax
    Push(c, c.ebx);  // 004510BA push ebx
    W32(c.esp + 0x74u, 0x4u);  // 004510BB mov dword ptr [esp+0x74], 0x04
    CallAt(c, R32(0x9221DCu), 0x004510C9);  // 004510C3 call [0x009221DC]
    c.edi = c.edi | 0xFFFFFFFFu;  // 004510C9 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004510CC add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004510CF lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 004510D3 mov ebp, eax
    W32(c.esp + 0x60u, c.edi);  // 004510D5 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x004510DE);  // 004510D9 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004510DE push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004510E3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004510EC);  // 004510E7 call 0x0011EB50
    Push(c, 0x7F5E0Cu);  // 004510EC push 0x7F5E0C
    c.ecx = c.esp + 0x14u;  // 004510F1 lea ecx, [esp+0x14]
    W32(c.esp + 0x64u, 0x5u);  // 004510F5 mov dword ptr [esp+0x64], 0x05
    CallAt(c, 0x0011EB50, 0x00451102);  // 004510FD call 0x0011EB50
    Push(c, 0x0u);  // 00451102 push 0x00
    Push(c, 0x0u);  // 00451104 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00451106 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0045110A push ecx
    c.edx = c.esp + 0x1Cu;  // 0045110B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0045110F push edx
    W8(c.esp + 0x70u, uint8_t(0x6u));  // 00451110 mov byte ptr [esp+0x70], 0x06
    CallAt(c, R32(0x9221D0u), 0x0045111B);  // 00451115 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0045111B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0045111E lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 00451122 mov [esp+0x18], eax
    W8(c.esp + 0x60u, uint8_t(0x5u));  // 00451126 mov byte ptr [esp+0x60], 0x05
    CallAt(c, 0x0011D640, 0x00451130);  // 0045112B call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00451130 lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, c.edi);  // 00451134 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x0045113D);  // 00451138 call 0x0011D640
    c.eax = c.esp + 0x18u;  // 0045113D lea eax, [esp+0x18]
    Push(c, c.eax);  // 00451141 push eax
    Push(c, c.esi);  // 00451142 push esi
    CallAt(c, R32(0x922888u), 0x00451149);  // 00451143 call [0x00922888]
    Push(c, 0x40000000u);  // 00451149 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00451153);  // 0045114E call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 00451153 mov eax, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 00451158 add esp, 0x0C
    if (c.eax != 0) {  // 0045115D jz 0x00451164
        c.edi = c.eax + 0x4u;  // 0045115F lea edi, [eax+0x04]
        goto loc_00451166;  // 00451162 jmp 0x00451166
    }
    c.edi = 0u;  // 00451164 xor edi, edi
loc_00451166:
    c.ecx = R32(0x921CD0u);  // 00451166 mov ecx, [0x00921CD0]
    Push(c, c.ecx);  // 0045116C push ecx
    c.edx = c.esp + 0x50u;  // 0045116D lea edx, [esp+0x50]
    Push(c, c.edx);  // 00451171 push edx
    W32(c.esp + 0x1Cu, 0x2u);  // 00451172 mov dword ptr [esp+0x1C], 0x02
    CallAt(c, R32(0x922B20u), 0x00451180);  // 0045117A call [0x00922B20]
    c.ecx = R32(c.eax);  // 00451180 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00451182 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00451185 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00451188 add esp, 0x08
    W32(c.esp + 0x28u, c.ecx);  // 0045118B mov [esp+0x28], ecx
    W32(c.esp + 0x30u, c.eax);  // 0045118F mov [esp+0x30], eax
    c.eax = R32(0x921CBCu);  // 00451193 mov eax, [0x00921CBC]
    c.ecx = c.esp + 0x14u;  // 00451198 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0045119C push ecx
    W32(c.esp + 0x30u, c.edx);  // 0045119D mov [esp+0x30], edx
    c.edx = c.esp + 0x2Cu;  // 004511A1 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004511A5 push edx
    c.eax = c.eax + 0x880u;  // 004511A6 add eax, 0x880
    Push(c, c.eax);  // 004511AB push eax
    Push(c, c.ecx);  // 004511AC push ecx
    c.ecx = R32(c.edi);  // 004511AD mov ecx, [edi]
    c.eax = c.esp;  // 004511AF mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004511B1 mov [esp+0x20], esp
    Push(c, 0x4314E0u);  // 004511B5 push 0x4314E0
    Push(c, 0x0u);  // 004511BA push 0x00
    Push(c, 0x0u);  // 004511BC push 0x00
    Push(c, 0x0u);  // 004511BE push 0x00
    Push(c, 0x0u);  // 004511C0 push 0x00
    W32(c.eax, c.ecx);  // 004511C2 mov [eax], ecx
    CallAt(c, 0x0045DE60, 0x004511C9);  // 004511C4 call 0x0045DE60
    c.esp = c.esp + 0x24u;  // 004511C9 add esp, 0x24
    c.eax = 0x1EAC1477u;  // 004511CC mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004511D1 push eax
    Push(c, c.ecx);  // 004511D2 push ecx
    c.eax = c.esp;  // 004511D3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004511D5 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004511D9 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004511E0);  // 004511DB call 0x0011E570
    c.eax = R32(0x921CBCu);  // 004511E0 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 004511E5 add esp, 0x08
    if (c.eax != 0) {  // 004511EA jz 0x004511F1
        c.eax = c.eax + 0x4u;  // 004511EC add eax, 0x04
        goto loc_004511F3;  // 004511EF jmp 0x004511F3
    }
    c.eax = 0u;  // 004511F1 xor eax, eax
loc_004511F3:
    c.edi = R32(c.eax);  // 004511F3 mov edi, [eax]
    Push(c, 0x10u);  // 004511F5 push 0x10
    CallAt(c, R32(0x922928u), 0x004511FD);  // 004511F7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004511FD add esp, 0x04
    if (c.eax != 0) {  // 00451202 jz 0x0045121D
        W32(c.eax, 0x7F4A1Cu);  // 00451204 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x4230C0u);  // 0045120A mov dword ptr [eax+0x04], 0x4230C0
        W32(c.eax + 0x8u, c.edi);  // 00451211 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x2u);  // 00451214 mov dword ptr [eax+0x0C], 0x02
        goto loc_0045121F;  // 0045121B jmp 0x0045121F
    }
    c.eax = 0u;  // 0045121D xor eax, eax
loc_0045121F:
    Push(c, 0x0u);  // 0045121F push 0x00
    Push(c, c.eax);  // 00451221 push eax
    Push(c, c.edi);  // 00451222 push edi
    Push(c, 0x0u);  // 00451223 push 0x00
    Push(c, 0x0u);  // 00451225 push 0x00
    Push(c, 0x0u);  // 00451227 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0045122F);  // 00451229 call [0x0092216C]
    Push(c, 0x22A5E972u);  // 0045122F push 0x22A5E972
    Push(c, c.esi);  // 00451234 push esi
    CallAt(c, R32(0x9221A4u), 0x0045123B);  // 00451235 call [0x009221A4]
    c.edx = c.esp + 0x6Cu;  // 0045123B lea edx, [esp+0x6C]
    Push(c, c.esi);  // 0045123F push esi
    Push(c, c.edx);  // 00451240 push edx
    CallAt(c, R32(0x922B20u), 0x00451247);  // 00451241 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00451247 mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 00451249 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 0045124D mov edx, [eax+0x04]
    Push(c, 0x44FA0000u);  // 00451250 push 0x44FA0000
    c.ecx = c.esp + 0x54u;  // 00451255 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 00451259 push ecx
    W32(c.esp + 0x5Cu, c.edx);  // 0045125A mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 0045125E mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 00451261 push 0x40000000
    Push(c, 0x3F800000u);  // 00451266 push 0x3F800000
    W32(c.esp + 0x68u, c.eax);  // 0045126B mov [esp+0x68], eax
    CallAt(c, R32(0x922444u), 0x00451275);  // 0045126F call [0x00922444]
    Push(c, 0xCu);  // 00451275 push 0x0C
    CallAt(c, R32(0x922928u), 0x0045127D);  // 00451277 call [0x00922928]
    c.esp = c.esp + 0x3Cu;  // 0045127D add esp, 0x3C
    if (c.eax != 0) {  // 00451282 jz 0x00451296
        W32(c.eax, 0x7F5BA0u);  // 00451284 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x16C9D0u);  // 0045128A mov dword ptr [eax+0x04], 0x16C9D0
        W32(c.eax + 0x8u, c.esi);  // 00451291 mov [eax+0x08], esi
        goto loc_00451298;  // 00451294 jmp 0x00451298
    }
    c.eax = 0u;  // 00451296 xor eax, eax
loc_00451298:
    Push(c, 0x0u);  // 00451298 push 0x00
    Push(c, c.eax);  // 0045129A push eax
    Push(c, c.esi);  // 0045129B push esi
    Push(c, 0x0u);  // 0045129C push 0x00
    Push(c, 0x0u);  // 0045129E push 0x00
    Push(c, 0x0u);  // 004512A0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004512A8);  // 004512A2 call [0x0092216C]
    Push(c, c.ebp);  // 004512A8 push ebp
    CallAt(c, R32(0x9221F4u), 0x004512AF);  // 004512A9 call [0x009221F4]
    c.esp = c.esp + 0x1Cu;  // 004512AF add esp, 0x1C
    Push(c, 0x7F862Cu);  // 004512B2 push 0x7F862C
    c.ecx = c.esp + 0x18u;  // 004512B7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004512C0);  // 004512BB call 0x0011EB50
    Push(c, 0x0u);  // 004512C0 push 0x00
    Push(c, 0x0u);  // 004512C2 push 0x00
    Push(c, 0x0u);  // 004512C4 push 0x00
    c.edx = c.esp + 0x20u;  // 004512C6 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004512CA push edx
    Push(c, c.ebx);  // 004512CB push ebx
    W32(c.esp + 0x74u, 0x7u);  // 004512CC mov dword ptr [esp+0x74], 0x07
    CallAt(c, R32(0x9221DCu), 0x004512DA);  // 004512D4 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004512DA add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004512DD lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 004512E1 mov ebp, eax
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 004512E3 mov dword ptr [esp+0x60], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004512F0);  // 004512EB call 0x0011D640
    c.eax = R32(0x921CBCu);  // 004512F0 mov eax, [0x00921CBC]
    c.eax = R32(c.eax + 0x850u);  // 004512F5 mov eax, [eax+0x850]
    Push(c, c.eax);  // 004512FB push eax
    CallAt(c, 0x0011DB20, 0x00451301);  // 004512FC call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00451301 add esp, 0x04
    if (c.eax == 0) {  // 00451306 jnz 0x0045130D
        c.eax = 0x922E94u;  // 00451308 mov eax, 0x922E94
    }
    Push(c, 0x78250ED9u);  // 0045130D push 0x78250ED9
    c.ecx = c.eax;  // 00451312 mov ecx, eax
    CallAt(c, 0x0045CC20, 0x00451319);  // 00451314 call 0x0045CC20
    c.edi = c.eax;  // 00451319 mov edi, eax
    if (R32(c.edi + 0x8u) <= 0x2u) {  // 0045131F jnbe 0x0045132C
        Push(c, 0x6u);  // 00451321 push 0x06
        Push(c, 0x3u);  // 00451323 push 0x03
        c.ecx = c.edi;  // 00451325 mov ecx, edi
        CallAt(c, 0x0045CAD0, 0x0045132C);  // 00451327 call 0x0045CAD0
    }
    c.eax = R32(c.edi);  // 0045132C mov eax, [edi]
    c.eax = c.eax + 0x8u;  // 0045132E add eax, 0x08
    c.eax = R32(c.eax);  // 00451331 mov eax, [eax]
    Push(c, c.eax);  // 00451333 push eax
    CallAt(c, R32(0x9221ECu), 0x0045133A);  // 00451334 call [0x009221EC]
    c.eax = R32(0x921CBCu);  // 0045133A mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 0045133F add esp, 0x04
    if (c.eax != 0) {  // 00451344 jz 0x0045134B
        c.ecx = c.eax + 0x4u;  // 00451346 lea ecx, [eax+0x04]
        goto loc_0045134D;  // 00451349 jmp 0x0045134D
    }
    c.ecx = 0u;  // 0045134B xor ecx, ecx
loc_0045134D:
    Push(c, c.ecx);  // 0045134D push ecx
    c.eax = c.esp;  // 0045134E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00451350 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00451354 push ecx
    W32(c.eax, c.esi);  // 00451355 mov [eax], esi
    c.ecx = R32(c.ecx);  // 00451357 mov ecx, [ecx]
    c.eax = c.esp;  // 00451359 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0045135B mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0045135F mov [eax], ecx
    CallAt(c, 0x00429310, 0x00451366);  // 00451361 call 0x00429310
    c.esp = c.esp + 0x8u;  // 00451366 add esp, 0x08
    c.eax = 0x485DE552u;  // 00451369 mov eax, 0x485DE552
    Push(c, c.eax);  // 0045136E push eax
    Push(c, c.ecx);  // 0045136F push ecx
    c.eax = c.esp;  // 00451370 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00451372 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00451376 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0045137D);  // 00451378 call 0x0011E570
    Push(c, c.ebp);  // 0045137D push ebp
    CallAt(c, R32(0x9221F4u), 0x00451384);  // 0045137E call [0x009221F4]
    Push(c, 0x40A00000u);  // 00451384 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0045138E);  // 00451389 call 0x0011E4F0
    Push(c, c.ebx);  // 0045138E push ebx
    CallAt(c, R32(0x922540u), 0x00451395);  // 0045138F call [0x00922540]
    c.ecx = R32(c.esp + 0x6Cu);  // 00451395 mov ecx, [esp+0x6C]
    c.esp = c.esp + 0x14u;  // 00451399 add esp, 0x14
    c.edi = Pop(c);  // 0045139C pop edi
    c.esi = Pop(c);  // 0045139D pop esi
    c.ebp = Pop(c);  // 0045139E pop ebp
    W32(c.fs_base, c.ecx);  // 0045139F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004513A6 pop ebx
    c.esp = c.esp + 0x54u;  // 004513A7 add esp, 0x54
    return Ret(c);  // 004513AA ret
}

// BroLvl_prologue_Event1Jeep1_Wait_4513B0 (004513B0): the texts event1_jeep1, event1_drones1b, event1_jeep1_driver, tag_driver, event1_jeep1_passenger, event1_jeep1_passenger_ai, tag_passenger, targetname, event1_jeep1_path, md_29, Event1_JeepDriveUp, event1_drones; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_StartThread_ent_str_PROLOGUE, ScrField_hasweapon, BroScr_PutGunInHand, ScriptString_Copy, BroLvl_prologue_SwapLodModel, Scr_WaitFrames, Scr_WaitTill, Scr_GetArgStrings, Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE, Scr_HashName, Scr_Free; the script interface's 0x9221C4, 0x922520, 0x9224F4, 0x922928, 0x92216C, 0x922B54, 0x922684, 0x9221A4, 0x9221D0, 0x92287C, 0x922880, 0x9228B0, 0x9221DC, 0x92289C; an SEH frame
void BroLvl_prologue_Event1Jeep1_Wait_4513B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004513B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004513B6 push 0xFFFFFFFF
    Push(c, 0x33D6FAu);  // 004513B8 push 0x33D6FA
    Push(c, c.eax);  // 004513BD push eax
    c.eax = R32(0x921CBCu);  // 004513BE mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 004513C3 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x844u);  // 004513CA mov ecx, [eax+0x844]
    c.esp = c.esp - 0x40u;  // 004513D0 sub esp, 0x40
    ua = c.ecx; ub = 0x392E691Bu;
    Push(c, c.ebx);  // 004513D9 push ebx
    Push(c, c.ebp);  // 004513DA push ebp
    Push(c, c.esi);  // 004513DB push esi
    Push(c, c.edi);  // 004513DC push edi
    if (ua != ub) {  // 004513DD jz 0x004513EC
        Push(c, 0x40C00000u);  // 004513DF push 0x40C00000
        CallAt(c, 0x0011E4F0, 0x004513E9);  // 004513E4 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 004513E9 add esp, 0x04
    }
    Push(c, 0x7F6608u);  // 004513EC push 0x7F6608
    c.ecx = c.esp + 0x18u;  // 004513F1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004513FA);  // 004513F5 call 0x0011EB50
    c.ebp = 0u;  // 004513FA xor ebp, ebp
    Push(c, c.ebp);  // 004513FC push ebp
    Push(c, c.ebp);  // 004513FD push ebp
    Push(c, c.ebp);  // 004513FE push ebp
    c.ecx = c.esp + 0x20u;  // 004513FF lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00451403 push 0xD786B4C
    Push(c, c.ecx);  // 00451408 push ecx
    W32(c.esp + 0x6Cu, c.ebp);  // 00451409 mov [esp+0x6C], ebp
    CallAt(c, R32(0x9221C4u), 0x00451413);  // 0045140D call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00451413 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00451416 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00451419 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0045141D mov esi, eax
    W32(c.esp + 0x58u, c.ebx);  // 0045141F mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x00451428);  // 00451423 call 0x0011D640
    Push(c, c.esi);  // 00451428 push esi
    CallAt(c, 0x0011DB20, 0x0045142E);  // 00451429 call 0x0011DB20
    c.edi = c.eax;  // 0045142E mov edi, eax
    c.esp = c.esp + 0x4u;  // 00451430 add esp, 0x04
    if (c.edi == c.ebp) {  // 00451435 jnz 0x0045143C
        c.edi = 0x922E94u;  // 00451437 mov edi, 0x922E94
    }
    Push(c, 0xF895A04Cu);  // 0045143C push 0xF895A04C
    c.ecx = c.edi;  // 00451441 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00451448);  // 00451443 call 0x0011DB70
    if (c.eax == c.ebp) {  // 0045144A jnz 0x0045145E
        c.eax = R32(0x922EB4u);  // 0045144C mov eax, [0x00922EB4]
        Push(c, c.eax);  // 00451451 push eax
        Push(c, 0xF895A04Cu);  // 00451452 push 0xF895A04C
        c.ecx = c.edi;  // 00451457 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0045145E);  // 00451459 call 0x0011EA10
    }
    W32(c.eax, 0xE2AAA9BEu);  // 0045145E mov dword ptr [eax], 0xE2AAA9BE
    c.edi = R32(0x921CBCu);  // 00451464 mov edi, [0x00921CBC]
    if (c.edi != c.ebp) {  // 0045146C jz 0x00451473
        c.edi = c.edi + 0x4u;  // 0045146E add edi, 0x04
        goto loc_00451475;  // 00451471 jmp 0x00451475
    }
    c.edi = 0u;  // 00451473 xor edi, edi
loc_00451475:
    Push(c, 0x7F72A4u);  // 00451475 push 0x7F72A4
    c.ecx = c.esp + 0x1Cu;  // 0045147A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00451483);  // 0045147E call 0x0011EB50
    c.edx = R32(c.edi);  // 00451483 mov edx, [edi]
    Push(c, c.eax);  // 00451485 push eax
    Push(c, c.ecx);  // 00451486 push ecx
    c.eax = c.esp;  // 00451487 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00451489 mov [esp+0x2C], esp
    Push(c, 0x135ED0u);  // 0045148D push 0x135ED0
    Push(c, c.ebp);  // 00451492 push ebp
    Push(c, c.ebp);  // 00451493 push ebp
    Push(c, c.ebp);  // 00451494 push ebp
    Push(c, c.ebp);  // 00451495 push ebp
    W32(c.esp + 0x74u, 0x1u);  // 00451496 mov dword ptr [esp+0x74], 0x01
    W32(c.eax, c.edx);  // 0045149E mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x004514A5);  // 004514A0 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 004514A5 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 004514A8 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.ebx);  // 004514AC mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x004514B5);  // 004514B0 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 004514B5 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x844u);  // 004514BA mov ecx, [eax+0x844]
    c.edi = 0u;  // 004514C0 xor edi, edi
    if (c.ecx == 0x392E691Bu) goto loc_00451795;  // 004514C8 jz 0x00451795
    Push(c, 0x7F86B0u);  // 004514CE push 0x7F86B0
    c.ecx = c.esp + 0x18u;  // 004514D3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004514DC);  // 004514D7 call 0x0011EB50
    Push(c, c.edi);  // 004514DC push edi
    Push(c, c.edi);  // 004514DD push edi
    Push(c, c.edi);  // 004514DE push edi
    c.eax = c.esp + 0x20u;  // 004514DF lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004514E3 push 0xD786B4C
    Push(c, c.eax);  // 004514E8 push eax
    W32(c.esp + 0x6Cu, 0x2u);  // 004514E9 mov dword ptr [esp+0x6C], 0x02
    CallAt(c, R32(0x9221C4u), 0x004514F7);  // 004514F1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004514F7 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004514FA lea ecx, [esp+0x14]
    c.edi = c.eax;  // 004514FE mov edi, eax
    W32(c.esp + 0x58u, c.ebx);  // 00451500 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x00451509);  // 00451504 call 0x0011D640
    Push(c, 0x0u);  // 00451509 push 0x00
    Push(c, c.edi);  // 0045150B push edi
    CallAt(c, R32(0x922520u), 0x00451512);  // 0045150C call [0x00922520]
    Push(c, 0x3E800000u);  // 00451512 push 0x3E800000
    c.edi = c.eax;  // 00451517 mov edi, eax
    CallAt(c, 0x0011E4F0, 0x0045151E);  // 00451519 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0045151E add esp, 0x0C
    Push(c, 0x7F5C28u);  // 00451521 push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 00451526 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0045152F);  // 0045152A call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0045152F xorps xmm0, xmm0
    Push(c, 0x0u);  // 00451532 push 0x00
    c.ecx = c.esp + 0x3Cu;  // 00451534 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00451538 push ecx
    c.edx = c.esp + 0x4Cu;  // 00451539 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0045153D push edx
    c.eax = c.esp + 0x20u;  // 0045153E lea eax, [esp+0x20]
    Push(c, c.eax);  // 00451542 push eax
    Push(c, c.esi);  // 00451543 push esi
    Push(c, c.edi);  // 00451544 push edi
    W32(c.esp + 0x70u, 0x3u);  // 00451545 mov dword ptr [esp+0x70], 0x03
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0045154D movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00451553 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00451559 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0045155F movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00451565 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0045156B movss [esp+0x64], xmm0
    CallAt(c, R32(0x9224F4u), 0x00451577);  // 00451571 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 00451577 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0045157A lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.ebx);  // 0045157E mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x00451587);  // 00451582 call 0x0011D640
    Push(c, c.ecx);  // 00451587 push ecx
    c.eax = c.esp;  // 00451588 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0045158A mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 0045158E mov [eax], edi
    CallAt(c, 0x001951F0, 0x00451595);  // 00451590 call 0x001951F0
    W32(c.eax, 0x0u);  // 00451595 mov dword ptr [eax], 0x00
    c.esp = c.esp + 0x4u;  // 0045159B add esp, 0x04
    c.eax = 0x36B1A5u;  // 0045159E mov eax, 0x36B1A5
    Push(c, c.eax);  // 004515A3 push eax
    Push(c, c.ecx);  // 004515A4 push ecx
    c.eax = c.esp;  // 004515A5 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004515A7 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 004515AB mov [eax], edi
    CallAt(c, 0x001AD3F0, 0x004515B2);  // 004515AD call 0x001AD3F0
    Push(c, 0x14u);  // 004515B2 push 0x14
    CallAt(c, R32(0x922928u), 0x004515BA);  // 004515B4 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 004515BA add esp, 0x0C
    if (c.eax != 0) {  // 004515BF jz 0x004515DD
        W32(c.eax, 0x7F4A88u);  // 004515C1 mov dword ptr [eax], 0x7F4A88
        W32(c.eax + 0x4u, 0x423240u);  // 004515C7 mov dword ptr [eax+0x04], 0x423240
        W32(c.eax + 0x8u, c.edi);  // 004515CE mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 004515D1 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, 0xF1BB6FDu);  // 004515D4 mov dword ptr [eax+0x10], 0xF1BB6FD
        goto loc_004515DF;  // 004515DB jmp 0x004515DF
    }
    c.eax = 0u;  // 004515DD xor eax, eax
loc_004515DF:
    Push(c, 0x0u);  // 004515DF push 0x00
    Push(c, c.eax);  // 004515E1 push eax
    Push(c, c.edi);  // 004515E2 push edi
    Push(c, 0x0u);  // 004515E3 push 0x00
    Push(c, 0x0u);  // 004515E5 push 0x00
    Push(c, 0x0u);  // 004515E7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004515EF);  // 004515E9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004515EF add esp, 0x18
    Push(c, 0x7F8698u);  // 004515F2 push 0x7F8698
    c.ecx = c.esp + 0x18u;  // 004515F7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00451600);  // 004515FB call 0x0011EB50
    Push(c, 0x0u);  // 00451600 push 0x00
    Push(c, 0x0u);  // 00451602 push 0x00
    Push(c, 0x0u);  // 00451604 push 0x00
    c.ecx = c.esp + 0x20u;  // 00451606 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0045160A push 0xD786B4C
    Push(c, c.ecx);  // 0045160F push ecx
    W32(c.esp + 0x6Cu, 0x4u);  // 00451610 mov dword ptr [esp+0x6C], 0x04
    CallAt(c, R32(0x9221C4u), 0x0045161E);  // 00451618 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0045161E add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00451621 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 00451625 mov ebp, eax
    W32(c.esp + 0x58u, c.ebx);  // 00451627 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x00451630);  // 0045162B call 0x0011D640
    Push(c, 0x0u);  // 00451630 push 0x00
    Push(c, c.ebp);  // 00451632 push ebp
    CallAt(c, R32(0x922520u), 0x00451639);  // 00451633 call [0x00922520]
    Push(c, 0x3E19999Au);  // 00451639 push 0x3E19999A
    c.ebp = c.eax;  // 0045163E mov ebp, eax
    CallAt(c, 0x0011E4F0, 0x00451645);  // 00451640 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00451645 add esp, 0x0C
    Push(c, 0x7F6688u);  // 00451648 push 0x7F6688
    c.ecx = c.esp + 0x18u;  // 0045164D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00451656);  // 00451651 call 0x0011EB50
    Push(c, c.ecx);  // 00451656 push ecx
    c.edx = c.esp + 0x18u;  // 00451657 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0045165B mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0045165D mov [esp+0x28], esp
    Push(c, c.edx);  // 00451661 push edx
    W32(c.esp + 0x60u, 0x5u);  // 00451662 mov dword ptr [esp+0x60], 0x05
    CallAt(c, 0x0011D5E0, 0x0045166F);  // 0045166A call 0x0011D5E0
    Push(c, c.ebp);  // 0045166F push ebp
    CallAt(c, R32(0x922B54u), 0x00451676);  // 00451670 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00451676 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00451679 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.ebx);  // 0045167D mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x00451686);  // 00451681 call 0x0011D640
    LoadSS(c, 0, R32(0x7F8694u));  // 00451686 movss xmm0, dword ptr [0x007F8694]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0045168E movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x7F8690u));  // 00451694 movss xmm0, dword ptr [0x007F8690]
    c.eax = c.esp + 0x44u;  // 0045169C lea eax, [esp+0x44]
    Push(c, c.eax);  // 004516A0 push eax
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004516A1 movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x7F507Cu));  // 004516A7 movss xmm0, dword ptr [0x007F507C]
    Push(c, c.ebp);  // 004516AF push ebp
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004516B0 movss [esp+0x54], xmm0
    CallAt(c, R32(0x922684u), 0x004516BC);  // 004516B6 call [0x00922684]
    Push(c, 0x3DCCCCCDu);  // 004516BC push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004516C6);  // 004516C1 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004516C6 add esp, 0x0C
    Push(c, 0x7F5C18u);  // 004516C9 push 0x7F5C18
    c.ecx = c.esp + 0x18u;  // 004516CE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004516D7);  // 004516D2 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 004516D7 xorps xmm0, xmm0
    Push(c, 0x0u);  // 004516DA push 0x00
    c.ecx = c.esp + 0x48u;  // 004516DC lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 004516E0 push ecx
    c.edx = c.esp + 0x40u;  // 004516E1 lea edx, [esp+0x40]
    Push(c, c.edx);  // 004516E5 push edx
    c.eax = c.esp + 0x20u;  // 004516E6 lea eax, [esp+0x20]
    W32(c.esp + 0x64u, 0x6u);  // 004516EA mov dword ptr [esp+0x64], 0x06
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004516F2 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004516F8 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004516FE movss [esp+0x58], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00451704 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0045170A movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00451710 movss [esp+0x4C], xmm0
    Push(c, c.eax);  // 00451716 push eax
    Push(c, c.esi);  // 00451717 push esi
    Push(c, c.ebp);  // 00451718 push ebp
    CallAt(c, R32(0x9224F4u), 0x0045171F);  // 00451719 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 0045171F add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 00451722 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.ebx);  // 00451726 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x0045172F);  // 0045172A call 0x0011D640
    Push(c, 0x14u);  // 0045172F push 0x14
    CallAt(c, R32(0x922928u), 0x00451737);  // 00451731 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00451737 add esp, 0x04
    if (c.eax != 0) {  // 0045173C jz 0x0045175A
        W32(c.eax, 0x7F4A88u);  // 0045173E mov dword ptr [eax], 0x7F4A88
        W32(c.eax + 0x4u, 0x423240u);  // 00451744 mov dword ptr [eax+0x04], 0x423240
        W32(c.eax + 0x8u, c.ebp);  // 0045174B mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.esi);  // 0045174E mov [eax+0x0C], esi
        W32(c.eax + 0x10u, 0x517103C1u);  // 00451751 mov dword ptr [eax+0x10], 0x517103C1
        goto loc_0045175C;  // 00451758 jmp 0x0045175C
    }
    c.eax = 0u;  // 0045175A xor eax, eax
loc_0045175C:
    Push(c, 0x0u);  // 0045175C push 0x00
    Push(c, c.eax);  // 0045175E push eax
    Push(c, c.ebp);  // 0045175F push ebp
    Push(c, 0x0u);  // 00451760 push 0x00
    Push(c, 0x0u);  // 00451762 push 0x00
    Push(c, 0x0u);  // 00451764 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0045176C);  // 00451766 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045176C add esp, 0x18
    c.eax = 0xE2DE2626u;  // 0045176F mov eax, 0xE2DE2626
    Push(c, c.eax);  // 00451774 push eax
    Push(c, c.ecx);  // 00451775 push ecx
    c.eax = c.esp;  // 00451776 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00451778 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 0045177C push ecx
    W8(c.eax, uint8_t(0x1u));  // 0045177D mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 00451780 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00451782 mov [esp+0x30], esp
    W32(c.eax, c.ebp);  // 00451786 mov [eax], ebp
    CallAt(c, 0x0043D730, 0x0045178D);  // 00451788 call 0x0043D730
    c.eax = R32(0x921CBCu);  // 0045178D mov eax, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 00451792 add esp, 0x0C
loc_00451795:
    if (c.eax != 0) {  // 00451797 jz 0x0045179E
        c.eax = c.eax + 0x4u;  // 00451799 add eax, 0x04
        goto loc_004517A0;  // 0045179C jmp 0x004517A0
    }
    c.eax = 0u;  // 0045179E xor eax, eax
loc_004517A0:
    c.eax = R32(c.eax);  // 004517A0 mov eax, [eax]
    Push(c, 0xCBF2AB37u);  // 004517A2 push 0xCBF2AB37
    Push(c, c.eax);  // 004517A7 push eax
    CallAt(c, R32(0x9221A4u), 0x004517AE);  // 004517A8 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004517AE add esp, 0x08
    Push(c, 0x82DDA8u);  // 004517B1 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004517B6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004517BF);  // 004517BA call 0x0011EB50
    Push(c, 0x7F867Cu);  // 004517BF push 0x7F867C
    c.ecx = c.esp + 0x18u;  // 004517C4 lea ecx, [esp+0x18]
    W32(c.esp + 0x5Cu, 0x7u);  // 004517C8 mov dword ptr [esp+0x5C], 0x07
    CallAt(c, 0x0011EB50, 0x004517D5);  // 004517D0 call 0x0011EB50
    Push(c, 0x0u);  // 004517D5 push 0x00
    Push(c, 0x0u);  // 004517D7 push 0x00
    c.ecx = c.esp + 0x20u;  // 004517D9 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004517DD push ecx
    c.edx = c.esp + 0x20u;  // 004517DE lea edx, [esp+0x20]
    Push(c, c.edx);  // 004517E2 push edx
    W8(c.esp + 0x68u, uint8_t(0x8u));  // 004517E3 mov byte ptr [esp+0x68], 0x08
    CallAt(c, R32(0x9221D0u), 0x004517EE);  // 004517E8 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004517EE add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004517F1 lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.eax);  // 004517F5 mov [esp+0x1C], eax
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 004517F9 mov byte ptr [esp+0x58], 0x07
    CallAt(c, 0x0011D640, 0x00451803);  // 004517FE call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00451803 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.ebx);  // 00451807 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x00451810);  // 0045180B call 0x0011D640
    Push(c, c.esi);  // 00451810 push esi
    CallAt(c, 0x0011DB20, 0x00451816);  // 00451811 call 0x0011DB20
    c.ebx = c.eax;  // 00451816 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 00451818 add esp, 0x04
    if (c.ebx == 0) {  // 0045181D jnz 0x00451824
        c.ebx = 0x922E94u;  // 0045181F mov ebx, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 00451824 push 0xFD2768EA
    c.ecx = c.ebx;  // 00451829 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x00451830);  // 0045182B call 0x0011DB70
    if (c.eax == 0) {  // 00451832 jnz 0x00451842
        Push(c, 0xFFFFFFFFu);  // 00451834 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 00451836 push 0xFD2768EA
        c.ecx = c.ebx;  // 0045183B mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x00451842);  // 0045183D call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 00451842 mov ecx, [esp+0x1C]
    W32(c.eax, c.ecx);  // 00451846 mov [eax], ecx
    c.edx = R32(0x921CBCu);  // 00451848 mov edx, [0x00921CBC]
    if (R32(c.edx + 0x844u) == 0x392E691Bu) {  // 00451858 jnz 0x004518F6
        Push(c, 0x82DDA8u);  // 0045185E push 0x82DDA8
        c.ecx = c.esp + 0x18u;  // 00451863 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0045186C);  // 00451867 call 0x0011EB50
        Push(c, 0x7F8674u);  // 0045186C push 0x7F8674
        c.ecx = c.esp + 0x1Cu;  // 00451871 lea ecx, [esp+0x1C]
        W32(c.esp + 0x5Cu, 0x9u);  // 00451875 mov dword ptr [esp+0x5C], 0x09
        CallAt(c, 0x0011EB50, 0x00451882);  // 0045187D call 0x0011EB50
        Push(c, 0x0u);  // 00451882 push 0x00
        Push(c, 0x0u);  // 00451884 push 0x00
        c.eax = c.esp + 0x1Cu;  // 00451886 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0045188A push eax
        c.ecx = c.esp + 0x24u;  // 0045188B lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0045188F push ecx
        W8(c.esp + 0x68u, uint8_t(0xAu));  // 00451890 mov byte ptr [esp+0x68], 0x0A
        CallAt(c, R32(0x9221D0u), 0x0045189B);  // 00451895 call [0x009221D0]
        Push(c, c.esi);  // 0045189B push esi
        W32(c.esp + 0x34u, c.eax);  // 0045189C mov [esp+0x34], eax
        CallAt(c, 0x0011DB20, 0x004518A5);  // 004518A0 call 0x0011DB20
        c.ebx = c.eax;  // 004518A5 mov ebx, eax
        c.esp = c.esp + 0x14u;  // 004518A7 add esp, 0x14
        if (c.ebx == 0) {  // 004518AC jnz 0x004518B3
            c.ebx = 0x922E94u;  // 004518AE mov ebx, 0x922E94
        }
        Push(c, 0x714CEA67u);  // 004518B3 push 0x714CEA67
        c.ecx = c.ebx;  // 004518B8 mov ecx, ebx
        CallAt(c, 0x0011DB70, 0x004518BF);  // 004518BA call 0x0011DB70
        if (c.eax == 0) {  // 004518C1 jnz 0x004518D1
            Push(c, 0xFFFFFFFFu);  // 004518C3 push 0xFFFFFFFF
            Push(c, 0x714CEA67u);  // 004518C5 push 0x714CEA67
            c.ecx = c.ebx;  // 004518CA mov ecx, ebx
            CallAt(c, 0x0011EA10, 0x004518D1);  // 004518CC call 0x0011EA10
        }
        c.edx = R32(c.esp + 0x20u);  // 004518D1 mov edx, [esp+0x20]
        c.ecx = c.esp + 0x18u;  // 004518D5 lea ecx, [esp+0x18]
        W32(c.eax, c.edx);  // 004518D9 mov [eax], edx
        W8(c.esp + 0x58u, uint8_t(0x9u));  // 004518DB mov byte ptr [esp+0x58], 0x09
        CallAt(c, 0x0011D640, 0x004518E5);  // 004518E0 call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 004518E5 lea ecx, [esp+0x14]
        W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 004518E9 mov dword ptr [esp+0x58], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x004518F6);  // 004518F1 call 0x0011D640
    }
    Push(c, 0xCu);  // 004518F6 push 0x0C
    CallAt(c, R32(0x922928u), 0x004518FE);  // 004518F8 call [0x00922928]
    c.ebx = 0u;  // 004518FE xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 00451900 add esp, 0x04
    if (c.eax != c.ebx) {  // 00451905 jz 0x00451919
        W32(c.eax, 0x7F5BA0u);  // 00451907 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x44ECE0u);  // 0045190D mov dword ptr [eax+0x04], 0x44ECE0
        W32(c.eax + 0x8u, c.esi);  // 00451914 mov [eax+0x08], esi
        goto loc_0045191B;  // 00451917 jmp 0x0045191B
    }
    c.eax = 0u;  // 00451919 xor eax, eax
loc_0045191B:
    Push(c, c.ebx);  // 0045191B push ebx
    Push(c, c.eax);  // 0045191C push eax
    Push(c, c.esi);  // 0045191D push esi
    Push(c, c.ebx);  // 0045191E push ebx
    Push(c, c.ebx);  // 0045191F push ebx
    Push(c, c.ebx);  // 00451920 push ebx
    CallAt(c, R32(0x92216Cu), 0x00451927);  // 00451921 call [0x0092216C]
    c.eax = c.esp + 0x34u;  // 00451927 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0045192B push eax
    Push(c, c.esi);  // 0045192C push esi
    CallAt(c, R32(0x92287Cu), 0x00451933);  // 0045192D call [0x0092287C]
    Push(c, c.esi);  // 00451933 push esi
    CallAt(c, R32(0x922880u), 0x0045193A);  // 00451934 call [0x00922880]
    Push(c, c.ebx);  // 0045193A push ebx
    CallAt(c, 0x0011E540, 0x00451940);  // 0045193B call 0x0011E540
    Push(c, c.esi);  // 00451940 push esi
    CallAt(c, R32(0x9228B0u), 0x00451947);  // 00451941 call [0x009228B0]
    c.ecx = R32(0x921CBCu);  // 00451947 mov ecx, [0x00921CBC]
    c.eax = R32(c.ecx + 0x844u);  // 0045194D mov eax, [ecx+0x844]
    c.esp = c.esp + 0x2Cu;  // 00451953 add esp, 0x2C
    if (c.eax == 0x392E691Bu) {  // 0045195B jnz 0x00451987
        c.eax = 0x485DE552u;  // 0045195D mov eax, 0x485DE552
        Push(c, c.eax);  // 00451962 push eax
        Push(c, c.ecx);  // 00451963 push ecx
        c.eax = c.esp;  // 00451964 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 00451966 mov [esp+0x2C], esp
        W32(c.eax, c.esi);  // 0045196A mov [eax], esi
        CallAt(c, 0x0011E570, 0x00451971);  // 0045196C call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00451971 add esp, 0x08
        c.ecx = R32(c.esp + 0x50u);  // 00451974 mov ecx, [esp+0x50]
        W32(c.fs_base, c.ecx);  // 00451978 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0045197F pop edi
        c.esi = Pop(c);  // 00451980 pop esi
        c.ebp = Pop(c);  // 00451981 pop ebp
        c.ebx = Pop(c);  // 00451982 pop ebx
        c.esp = c.esp + 0x4Cu;  // 00451983 add esp, 0x4C
        return Ret(c);  // 00451986 ret
    }
    Push(c, 0x40B00000u);  // 00451987 push 0x40B00000
    CallAt(c, 0x0011E4F0, 0x00451991);  // 0045198C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00451991 add esp, 0x04
    Push(c, 0x7F8660u);  // 00451994 push 0x7F8660
    c.ecx = c.esp + 0x1Cu;  // 00451999 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004519A2);  // 0045199D call 0x0011EB50
    Push(c, c.ebx);  // 004519A2 push ebx
    Push(c, c.ebx);  // 004519A3 push ebx
    Push(c, c.ebx);  // 004519A4 push ebx
    c.edx = c.esp + 0x24u;  // 004519A5 lea edx, [esp+0x24]
    Push(c, c.edx);  // 004519A9 push edx
    Push(c, c.esi);  // 004519AA push esi
    W32(c.esp + 0x6Cu, 0xBu);  // 004519AB mov dword ptr [esp+0x6C], 0x0B
    CallAt(c, R32(0x9221DCu), 0x004519B9);  // 004519B3 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004519B9 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004519BC lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 004519C0 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004519CD);  // 004519C8 call 0x0011D640
    c.eax = 0x485DE552u;  // 004519CD mov eax, 0x485DE552
    Push(c, c.eax);  // 004519D2 push eax
    Push(c, c.ecx);  // 004519D3 push ecx
    c.eax = c.esp;  // 004519D4 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004519D6 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 004519DA mov [eax], esi
    CallAt(c, 0x0011E570, 0x004519E1);  // 004519DC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004519E1 add esp, 0x08
    W32(c.esp + 0x2Cu, c.ebx);  // 004519E4 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 004519E8 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 004519EC mov [esp+0x34], ebx
    Push(c, 0x7F72A4u);  // 004519F0 push 0x7F72A4
    c.ecx = c.esp + 0x1Cu;  // 004519F5 lea ecx, [esp+0x1C]
    W32(c.esp + 0x5Cu, 0xCu);  // 004519F9 mov dword ptr [esp+0x5C], 0x0C
    CallAt(c, 0x0011EB50, 0x00451A06);  // 00451A01 call 0x0011EB50
    Push(c, c.ebx);  // 00451A06 push ebx
    c.ecx = c.esp + 0x30u;  // 00451A07 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00451A0B push ecx
    c.eax = 0xD786B4Cu;  // 00451A0C mov eax, 0xD786B4C
    Push(c, c.eax);  // 00451A11 push eax
    c.edx = c.esp + 0x24u;  // 00451A12 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00451A16 push edx
    W8(c.esp + 0x68u, uint8_t(0xDu));  // 00451A17 mov byte ptr [esp+0x68], 0x0D
    CallAt(c, 0x0011F5D0, 0x00451A21);  // 00451A1C call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00451A21 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00451A24 lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t(0xCu));  // 00451A28 mov byte ptr [esp+0x58], 0x0C
    CallAt(c, 0x0011D640, 0x00451A32);  // 00451A2D call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00451A32 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00451A39 jz 0x00451A3E
        c.ebx = c.eax + 0x4u;  // 00451A3B lea ebx, [eax+0x04]
    }
    Push(c, 0x7F6644u);  // 00451A3E push 0x7F6644
    c.ecx = c.esp + 0x28u;  // 00451A43 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00451A4C);  // 00451A47 call 0x0011EB50
    LoadSS(c, 0, R32(0x83F1F8u));  // 00451A4C movss xmm0, dword ptr [0x0083F1F8]
    c.ecx = c.esp + 0x13u;  // 00451A54 lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 00451A58 push ecx
    c.edx = c.esp + 0x24u;  // 00451A59 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00451A5D push edx
    c.ecx = c.esp + 0x20u;  // 00451A5E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00451A62 push ecx
    c.edx = c.esp + 0x20u;  // 00451A63 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00451A67 push edx
    Push(c, c.eax);  // 00451A68 push eax
    c.eax = c.esp + 0x40u;  // 00451A69 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00451A6D push eax
    Push(c, c.ecx);  // 00451A6E push ecx
    c.ecx = R32(c.ebx);  // 00451A6F mov ecx, [ebx]
    c.eax = c.esp;  // 00451A71 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 00451A73 mov [esp+0x44], esp
    Push(c, 0x173710u);  // 00451A77 push 0x173710
    Push(c, 0x0u);  // 00451A7C push 0x00
    Push(c, 0x0u);  // 00451A7E push 0x00
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00451A80 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 00451A86 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, 0x0u);  // 00451A8E push 0x00
    Push(c, 0x0u);  // 00451A90 push 0x00
    W8(c.esp + 0x88u, uint8_t(0xEu));  // 00451A92 mov byte ptr [esp+0x88], 0x0E
    W8(c.esp + 0x43u, uint8_t(0x0u));  // 00451A9A mov byte ptr [esp+0x43], 0x00
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00451A9F movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, 0x0u);  // 00451AA5 mov dword ptr [esp+0x44], 0x00
    W32(c.eax, c.ecx);  // 00451AAD mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00451AB4);  // 00451AAF call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 00451AB4 add esp, 0x30
    c.ecx = c.esp + 0x24u;  // 00451AB7 lea ecx, [esp+0x24]
    W8(c.esp + 0x58u, uint8_t(0xCu));  // 00451ABB mov byte ptr [esp+0x58], 0x0C
    CallAt(c, 0x0011D640, 0x00451AC5);  // 00451AC0 call 0x0011D640
    c.edx = c.esp + 0x28u;  // 00451AC5 lea edx, [esp+0x28]
    Push(c, 0x7F5C28u);  // 00451AC9 push 0x7F5C28
    Push(c, c.edx);  // 00451ACE push edx
    CallAt(c, 0x0011D890, 0x00451AD4);  // 00451ACF call 0x0011D890
    Push(c, 0x14u);  // 00451AD4 push 0x14
    c.ebx = c.eax;  // 00451AD6 mov ebx, eax
    CallAt(c, R32(0x922928u), 0x00451ADE);  // 00451AD8 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00451ADE add esp, 0x0C
    if (c.eax != 0) {  // 00451AE3 jz 0x00451AFF
        W32(c.eax, 0x7F4A88u);  // 00451AE5 mov dword ptr [eax], 0x7F4A88
        W32(c.eax + 0x4u, 0x441F90u);  // 00451AEB mov dword ptr [eax+0x04], 0x441F90
        W32(c.eax + 0x8u, c.edi);  // 00451AF2 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00451AF5 mov [eax+0x0C], esi
        c.ecx = R32(c.ebx);  // 00451AF8 mov ecx, [ebx]
        W32(c.eax + 0x10u, c.ecx);  // 00451AFA mov [eax+0x10], ecx
        goto loc_00451B01;  // 00451AFD jmp 0x00451B01
    }
    c.eax = 0u;  // 00451AFF xor eax, eax
loc_00451B01:
    Push(c, 0x0u);  // 00451B01 push 0x00
    Push(c, c.eax);  // 00451B03 push eax
    Push(c, c.edi);  // 00451B04 push edi
    Push(c, 0x0u);  // 00451B05 push 0x00
    Push(c, 0x0u);  // 00451B07 push 0x00
    Push(c, 0x0u);  // 00451B09 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00451B11);  // 00451B0B call [0x0092216C]
    c.edx = c.esp + 0x40u;  // 00451B11 lea edx, [esp+0x40]
    Push(c, 0x7F5C18u);  // 00451B15 push 0x7F5C18
    Push(c, c.edx);  // 00451B1A push edx
    CallAt(c, 0x0011D890, 0x00451B20);  // 00451B1B call 0x0011D890
    Push(c, 0x14u);  // 00451B20 push 0x14
    c.edi = c.eax;  // 00451B22 mov edi, eax
    CallAt(c, R32(0x922928u), 0x00451B2A);  // 00451B24 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 00451B2A add esp, 0x24
    if (c.eax != 0) {  // 00451B2F jz 0x00451B4B
        W32(c.eax, 0x7F4A88u);  // 00451B31 mov dword ptr [eax], 0x7F4A88
        W32(c.eax + 0x4u, 0x441F90u);  // 00451B37 mov dword ptr [eax+0x04], 0x441F90
        W32(c.eax + 0x8u, c.ebp);  // 00451B3E mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.esi);  // 00451B41 mov [eax+0x0C], esi
        c.ecx = R32(c.edi);  // 00451B44 mov ecx, [edi]
        W32(c.eax + 0x10u, c.ecx);  // 00451B46 mov [eax+0x10], ecx
        goto loc_00451B4D;  // 00451B49 jmp 0x00451B4D
    }
    c.eax = 0u;  // 00451B4B xor eax, eax
loc_00451B4D:
    Push(c, 0x0u);  // 00451B4D push 0x00
    Push(c, c.eax);  // 00451B4F push eax
    Push(c, c.ebp);  // 00451B50 push ebp
    Push(c, 0x0u);  // 00451B51 push 0x00
    Push(c, 0x0u);  // 00451B53 push 0x00
    Push(c, 0x0u);  // 00451B55 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00451B5D);  // 00451B57 call [0x0092216C]
    Push(c, 0x3F000000u);  // 00451B5D push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00451B67);  // 00451B62 call 0x0011E4F0
    Push(c, c.esi);  // 00451B67 push esi
    CallAt(c, R32(0x92289Cu), 0x00451B6E);  // 00451B68 call [0x0092289C]
    c.eax = R32(c.esp + 0x4Cu);  // 00451B6E mov eax, [esp+0x4C]
    c.esp = c.esp + 0x20u;  // 00451B72 add esp, 0x20
    ua = c.eax;
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 00451B77 mov dword ptr [esp+0x58], 0xFFFFFFFF
    if (ua != 0) {  // 00451B7F jz 0x00451B8A
        Push(c, c.eax);  // 00451B81 push eax
        CallAt(c, 0x002F5E10, 0x00451B87);  // 00451B82 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00451B87 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x50u);  // 00451B8A mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 00451B8E pop edi
    c.esi = Pop(c);  // 00451B8F pop esi
    c.ebp = Pop(c);  // 00451B90 pop ebp
    W32(c.fs_base, c.ecx);  // 00451B91 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00451B98 pop ebx
    c.esp = c.esp + 0x4Cu;  // 00451B99 add esp, 0x4C
    return Ret(c);  // 00451B9C ret
}

// BroLvl_prologue_Event2Start_RunOn_456050 (00456050): the texts event1_ai, event1_jeep2, prologue_zone04, event2_chain1, artillery_dirt, artillery_distant_buidling, targetname, event2_kick_door; calls ScriptString_FromText, ScriptString_FromRep, BroLvl_prologue_SpawnGroup, BroLvl_prologue_FindZone_WaitOnObject, BroLvl_prologue_TriggerByTargetname, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120, ScriptString_SetText, ScriptString_Release; the script interface's 0x922928, 0x92216C, 0x92232C, 0x9221CC, 0x922AC0, 0x922AB8, 0x9226F8, 0x922688; an SEH frame
void BroLvl_prologue_Event2Start_RunOn_456050(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00456050 push ebp
    c.ebp = c.esp;  // 00456051 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 00456053 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 00456056 push 0xFFFFFFFF
    Push(c, 0x33DB16u);  // 00456058 push 0x33DB16
    c.eax = R32(c.fs_base);  // 0045605D mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00456063 push eax
    W32(c.fs_base, c.esp);  // 00456064 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 0045606B sub esp, 0x38
    c.eax = R32(0x921CBCu);  // 0045606E mov eax, [0x00921CBC]
    Push(c, c.ebp);  // 00456073 push ebp
    c.ebp = 0u;  // 00456074 xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    Push(c, c.esi);  // 00456078 push esi
    Push(c, c.edi);  // 00456079 push edi
    if (ua != ub) {  // 0045607A jz 0x00456081
        c.eax = c.eax + 0x4u;  // 0045607C add eax, 0x04
        goto loc_00456083;  // 0045607F jmp 0x00456083
    }
    c.eax = 0u;  // 00456081 xor eax, eax
loc_00456083:
    LoadSS(c, 0, R32(0x83EB98u));  // 00456083 movss xmm0, dword ptr [0x0083EB98]
    c.esi = R32(c.eax);  // 0045608B mov esi, [eax]
    Push(c, 0x10u);  // 0045608D push 0x10
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0045608F movss [esp+0x20], xmm0
    CallAt(c, R32(0x922928u), 0x0045609B);  // 00456095 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045609B add esp, 0x04
    if (c.eax != c.ebp) {  // 004560A0 jz 0x004560BB
        c.ecx = R32(c.esp + 0x1Cu);  // 004560A2 mov ecx, [esp+0x1C]
        W32(c.eax, 0x7F4A70u);  // 004560A6 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x41A690u);  // 004560AC mov dword ptr [eax+0x04], 0x41A690
        W32(c.eax + 0x8u, c.esi);  // 004560B3 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 004560B6 mov [eax+0x0C], ecx
        goto loc_004560BD;  // 004560B9 jmp 0x004560BD
    }
    c.eax = 0u;  // 004560BB xor eax, eax
loc_004560BD:
    Push(c, c.ebp);  // 004560BD push ebp
    Push(c, c.eax);  // 004560BE push eax
    Push(c, c.esi);  // 004560BF push esi
    Push(c, c.ebp);  // 004560C0 push ebp
    Push(c, c.ebp);  // 004560C1 push ebp
    Push(c, c.ebp);  // 004560C2 push ebp
    CallAt(c, R32(0x92216Cu), 0x004560C9);  // 004560C3 call [0x0092216C]
    Push(c, 0x6DDF84D0u);  // 004560C9 push 0x6DDF84D0
    CallAt(c, R32(0x92232Cu), 0x004560D4);  // 004560CE call [0x0092232C]
    c.esp = c.esp + 0x1Cu;  // 004560D4 add esp, 0x1C
    if (int32_t(c.eax) > 0) {  // 004560D9 jle 0x004560E8
        c.edx = R32(0x921CBCu);  // 004560DB mov edx, [0x00921CBC]
        W8(c.edx + 0x858u, uint8_t(0x1u));  // 004560E1 mov byte ptr [edx+0x858], 0x01
    }
    c.eax = R32(0x921CBCu);  // 004560E8 mov eax, [0x00921CBC]
    if (c.eax != c.ebp) {  // 004560EF jz 0x004560F6
        c.esi = c.eax + 0x4u;  // 004560F1 lea esi, [eax+0x04]
        goto loc_004560F8;  // 004560F4 jmp 0x004560F8
    }
    c.esi = 0u;  // 004560F6 xor esi, esi
loc_004560F8:
    Push(c, c.ecx);  // 004560F8 push ecx
    W32(c.esp + 0x20u, c.esp);  // 004560F9 mov [esp+0x20], esp
    c.eax = c.esp;  // 004560FD mov eax, esp
    Push(c, c.ecx);  // 004560FF push ecx
    c.ecx = c.esp;  // 00456100 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00456102 mov [esp+0x24], esp
    Push(c, 0x7F6070u);  // 00456106 push 0x7F6070
    W8(c.eax, uint8_t(0x1u));  // 0045610B mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00456113);  // 0045610E call 0x0011EB50
    Push(c, c.ecx);  // 00456113 push ecx
    c.ecx = c.esp;  // 00456114 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00456116 mov [esp+0x1C], esp
    Push(c, c.ebp);  // 0045611A push ebp
    W32(c.esp + 0x5Cu, c.ebp);  // 0045611B mov [esp+0x5C], ebp
    CallAt(c, 0x0011D5D0, 0x00456124);  // 0045611F call 0x0011D5D0
    Push(c, c.ecx);  // 00456124 push ecx
    c.ecx = R32(c.esi);  // 00456125 mov ecx, [esi]
    c.eax = c.esp;  // 00456127 mov eax, esp
    c.edi = c.edi | 0xFFFFFFFFu;  // 00456129 or edi, 0xFFFFFFFF
    W32(c.esp + 0x2Cu, c.esp);  // 0045612C mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 00456130 mov [eax], ecx
    W32(c.esp + 0x5Cu, c.edi);  // 00456132 mov [esp+0x5C], edi
    CallAt(c, 0x0042FD40, 0x0045613B);  // 00456136 call 0x0042FD40
    c.eax = R32(0x921CBCu);  // 0045613B mov eax, [0x00921CBC]
    c.esp = c.esp + 0x10u;  // 00456140 add esp, 0x10
    if (c.eax != c.ebp) {  // 00456145 jz 0x0045614C
        c.esi = c.eax + 0x4u;  // 00456147 lea esi, [eax+0x04]
        goto loc_0045614E;  // 0045614A jmp 0x0045614E
    }
    c.esi = 0u;  // 0045614C xor esi, esi
loc_0045614E:
    Push(c, c.ecx);  // 0045614E push ecx
    W32(c.esp + 0x20u, c.esp);  // 0045614F mov [esp+0x20], esp
    c.eax = c.esp;  // 00456153 mov eax, esp
    Push(c, c.ecx);  // 00456155 push ecx
    c.ecx = c.esp;  // 00456156 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00456158 mov [esp+0x24], esp
    Push(c, 0x7F6678u);  // 0045615C push 0x7F6678
    W8(c.eax, uint8_t(0x1u));  // 00456161 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00456169);  // 00456164 call 0x0011EB50
    Push(c, c.ecx);  // 00456169 push ecx
    c.ecx = c.esp;  // 0045616A mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0045616C mov [esp+0x1C], esp
    Push(c, c.ebp);  // 00456170 push ebp
    W32(c.esp + 0x5Cu, 0x1u);  // 00456171 mov dword ptr [esp+0x5C], 0x01
    CallAt(c, 0x0011D5D0, 0x0045617E);  // 00456179 call 0x0011D5D0
    c.edx = R32(c.esi);  // 0045617E mov edx, [esi]
    Push(c, c.ecx);  // 00456180 push ecx
    c.eax = c.esp;  // 00456181 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00456183 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 00456187 mov [eax], edx
    W32(c.esp + 0x5Cu, c.edi);  // 00456189 mov [esp+0x5C], edi
    CallAt(c, 0x0042FD40, 0x00456192);  // 0045618D call 0x0042FD40
    c.eax = R32(0x921CBCu);  // 00456192 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x10u;  // 00456197 add esp, 0x10
    if (c.eax != c.ebp) {  // 0045619C jz 0x004561A3
        c.esi = c.eax + 0x4u;  // 0045619E lea esi, [eax+0x04]
        goto loc_004561A5;  // 004561A1 jmp 0x004561A5
    }
    c.esi = 0u;  // 004561A3 xor esi, esi
loc_004561A5:
    Push(c, c.ecx);  // 004561A5 push ecx
    c.ecx = c.esp;  // 004561A6 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004561A8 mov [esp+0x20], esp
    Push(c, 0x7F8A28u);  // 004561AC push 0x7F8A28
    CallAt(c, 0x0011EB50, 0x004561B6);  // 004561B1 call 0x0011EB50
    Push(c, c.ecx);  // 004561B6 push ecx
    c.ecx = R32(c.esi);  // 004561B7 mov ecx, [esi]
    c.eax = c.esp;  // 004561B9 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004561BB mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 004561BF mov [eax], ecx
    CallAt(c, 0x00421760, 0x004561C6);  // 004561C1 call 0x00421760
    c.eax = R32(0x921CBCu);  // 004561C6 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 004561CB add esp, 0x08
    if (c.eax != c.ebp) {  // 004561D0 jz 0x004561D7
        c.eax = c.eax + 0x4u;  // 004561D2 add eax, 0x04
        goto loc_004561D9;  // 004561D5 jmp 0x004561D9
    }
    c.eax = 0u;  // 004561D7 xor eax, eax
loc_004561D9:
    c.esi = R32(c.eax);  // 004561D9 mov esi, [eax]
    Push(c, 0x10u);  // 004561DB push 0x10
    CallAt(c, R32(0x922928u), 0x004561E3);  // 004561DD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004561E3 add esp, 0x04
    if (c.eax != c.ebp) {  // 004561E8 jz 0x00456203
        W32(c.eax, 0x7F4A1Cu);  // 004561EA mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x4216B0u);  // 004561F0 mov dword ptr [eax+0x04], 0x4216B0
        W32(c.eax + 0x8u, c.esi);  // 004561F7 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x3u);  // 004561FA mov dword ptr [eax+0x0C], 0x03
        goto loc_00456205;  // 00456201 jmp 0x00456205
    }
    c.eax = 0u;  // 00456203 xor eax, eax
loc_00456205:
    Push(c, c.ebp);  // 00456205 push ebp
    Push(c, c.eax);  // 00456206 push eax
    Push(c, c.esi);  // 00456207 push esi
    Push(c, c.ebp);  // 00456208 push ebp
    Push(c, c.ebp);  // 00456209 push ebp
    Push(c, c.ebp);  // 0045620A push ebp
    CallAt(c, R32(0x92216Cu), 0x00456211);  // 0045620B call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00456211 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00456216 add esp, 0x18
    if (c.eax != c.ebp) {  // 0045621B jz 0x00456222
        c.esi = c.eax + 0x4u;  // 0045621D lea esi, [eax+0x04]
        goto loc_00456224;  // 00456220 jmp 0x00456224
    }
    c.esi = 0u;  // 00456222 xor esi, esi
loc_00456224:
    Push(c, c.ecx);  // 00456224 push ecx
    c.ecx = c.esp;  // 00456225 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00456227 mov [esp+0x20], esp
    Push(c, 0x7F89D8u);  // 0045622B push 0x7F89D8
    CallAt(c, 0x0011EB50, 0x00456235);  // 00456230 call 0x0011EB50
    c.edx = R32(c.esi);  // 00456235 mov edx, [esi]
    Push(c, c.ecx);  // 00456237 push ecx
    c.eax = c.esp;  // 00456238 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0045623A mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 0045623E mov [eax], edx
    CallAt(c, 0x00431600, 0x00456245);  // 00456240 call 0x00431600
    c.esi = R32(0x921CBCu);  // 00456245 mov esi, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0045624B add esp, 0x08
    c.eax = c.esp + 0x1Cu;  // 0045624E lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00456252 push eax
    c.ecx = c.esp + 0x14u;  // 00456253 lea ecx, [esp+0x14]
    c.esi = c.esi + 0x2E8u;  // 00456257 add esi, 0x2E8
    Push(c, c.ecx);  // 0045625D push ecx
    c.edi = 0xD4F7F8B4u;  // 0045625E mov edi, 0xD4F7F8B4
    c.ecx = c.esi;  // 00456263 mov ecx, esi
    W32(c.esp + 0x24u, c.edi);  // 00456265 mov [esp+0x24], edi
    CallAt(c, 0x0045E6D0, 0x0045626E);  // 00456269 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0045626E mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00456271 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 00456277 jnz 0x0045629A
        c.edx = R32(0x922EC0u);  // 00456279 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x1Cu;  // 0045627F lea eax, [esp+0x1C]
        Push(c, c.eax);  // 00456283 push eax
        c.ecx = c.esp + 0x14u;  // 00456284 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00456288 push ecx
        c.ecx = c.esi;  // 00456289 mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 0045628B mov [esp+0x24], edi
        W32(c.esp + 0x28u, c.edx);  // 0045628F mov [esp+0x28], edx
        CallAt(c, 0x004608A0, 0x00456298);  // 00456293 call 0x004608A0
        c.eax = R32(c.eax);  // 00456298 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebp);  // 0045629A mov [eax+0x0C], ebp
    c.esi = R32(0x921CBCu);  // 0045629D mov esi, [0x00921CBC]
    c.edx = c.esp + 0x1Cu;  // 004562A3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004562A7 push edx
    c.eax = c.esp + 0x14u;  // 004562A8 lea eax, [esp+0x14]
    c.esi = c.esi + 0x208u;  // 004562AC add esi, 0x208
    Push(c, c.eax);  // 004562B2 push eax
    c.ecx = c.esi;  // 004562B3 mov ecx, esi
    W32(c.esp + 0x24u, c.edi);  // 004562B5 mov [esp+0x24], edi
    CallAt(c, 0x0045E6D0, 0x004562BE);  // 004562B9 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 004562BE mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 004562C1 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 004562C7 jnz 0x004562EA
        c.ecx = R32(0x922EC0u);  // 004562C9 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x1Cu;  // 004562CF lea edx, [esp+0x1C]
        Push(c, c.edx);  // 004562D3 push edx
        c.eax = c.esp + 0x14u;  // 004562D4 lea eax, [esp+0x14]
        W32(c.esp + 0x24u, c.ecx);  // 004562D8 mov [esp+0x24], ecx
        Push(c, c.eax);  // 004562DC push eax
        c.ecx = c.esi;  // 004562DD mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 004562DF mov [esp+0x24], edi
        CallAt(c, 0x004608A0, 0x004562E8);  // 004562E3 call 0x004608A0
        c.eax = R32(c.eax);  // 004562E8 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x2u);  // 004562EA mov dword ptr [eax+0x0C], 0x02
    c.esi = R32(0x921CBCu);  // 004562F1 mov esi, [0x00921CBC]
    c.ecx = c.esp + 0x1Cu;  // 004562F7 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004562FB push ecx
    c.edx = c.esp + 0x14u;  // 004562FC lea edx, [esp+0x14]
    c.esi = c.esi + 0x71Cu;  // 00456300 add esi, 0x71C
    Push(c, c.edx);  // 00456306 push edx
    c.ecx = c.esi;  // 00456307 mov ecx, esi
    W32(c.esp + 0x24u, c.edi);  // 00456309 mov [esp+0x24], edi
    CallAt(c, 0x0045E6D0, 0x00456312);  // 0045630D call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00456312 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00456315 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0045631B jnz 0x0045633D
        c.eax = R32(0x922EC0u);  // 0045631D mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x1Cu;  // 00456322 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00456326 push ecx
        c.edx = c.esp + 0x14u;  // 00456327 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0045632B push edx
        c.ecx = c.esi;  // 0045632C mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 0045632E mov [esp+0x24], edi
        W32(c.esp + 0x28u, c.eax);  // 00456332 mov [esp+0x28], eax
        CallAt(c, 0x004608A0, 0x0045633B);  // 00456336 call 0x004608A0
        c.eax = R32(c.eax);  // 0045633B mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebp);  // 0045633D mov [eax+0x0C], ebp
    c.ecx = R32(0x921CBCu);  // 00456340 mov ecx, [0x00921CBC]
    Push(c, 0x7F7C7Cu);  // 00456346 push 0x7F7C7C
    c.eax = c.esp + 0x20u;  // 0045634B lea eax, [esp+0x20]
    Push(c, c.eax);  // 0045634F push eax
    c.ecx = c.ecx + 0x488u;  // 00456350 add ecx, 0x488
    W32(c.esp + 0x24u, c.edi);  // 00456356 mov [esp+0x24], edi
    CallAt(c, 0x00461120, 0x0045635F);  // 0045635A call 0x00461120
    c.ecx = c.eax;  // 0045635F mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00456366);  // 00456361 call 0x0011DD20
    c.esi = R32(0x921CBCu);  // 00456366 mov esi, [0x00921CBC]
    c.ecx = c.esp + 0x1Cu;  // 0045636C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00456370 push ecx
    c.edx = c.esp + 0x14u;  // 00456371 lea edx, [esp+0x14]
    c.esi = c.esi + 0x2E8u;  // 00456375 add esi, 0x2E8
    c.edi = 0x6BE56F34u;  // 0045637B mov edi, 0x6BE56F34
    Push(c, c.edx);  // 00456380 push edx
    c.ecx = c.esi;  // 00456381 mov ecx, esi
    W32(c.esp + 0x24u, c.edi);  // 00456383 mov [esp+0x24], edi
    CallAt(c, 0x0045E6D0, 0x0045638C);  // 00456387 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0045638C mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0045638F mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 00456395 jnz 0x004563B7
        c.eax = R32(0x922EC0u);  // 00456397 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x1Cu;  // 0045639C lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004563A0 push ecx
        c.edx = c.esp + 0x14u;  // 004563A1 lea edx, [esp+0x14]
        Push(c, c.edx);  // 004563A5 push edx
        c.ecx = c.esi;  // 004563A6 mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 004563A8 mov [esp+0x24], edi
        W32(c.esp + 0x28u, c.eax);  // 004563AC mov [esp+0x28], eax
        CallAt(c, 0x004608A0, 0x004563B5);  // 004563B0 call 0x004608A0
        c.eax = R32(c.eax);  // 004563B5 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x5u);  // 004563B7 mov dword ptr [eax+0x0C], 0x05
    c.esi = R32(0x921CBCu);  // 004563BE mov esi, [0x00921CBC]
    c.eax = c.esp + 0x1Cu;  // 004563C4 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004563C8 push eax
    c.ecx = c.esp + 0x14u;  // 004563C9 lea ecx, [esp+0x14]
    c.esi = c.esi + 0x208u;  // 004563CD add esi, 0x208
    Push(c, c.ecx);  // 004563D3 push ecx
    c.ecx = c.esi;  // 004563D4 mov ecx, esi
    W32(c.esp + 0x24u, c.edi);  // 004563D6 mov [esp+0x24], edi
    CallAt(c, 0x0045E6D0, 0x004563DF);  // 004563DA call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 004563DF mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 004563E2 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 004563E8 jnz 0x0045640B
        c.edx = R32(0x922EC0u);  // 004563EA mov edx, [0x00922EC0]
        c.eax = c.esp + 0x1Cu;  // 004563F0 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 004563F4 push eax
        c.ecx = c.esp + 0x14u;  // 004563F5 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 004563F9 push ecx
        c.ecx = c.esi;  // 004563FA mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 004563FC mov [esp+0x24], edi
        W32(c.esp + 0x28u, c.edx);  // 00456400 mov [esp+0x28], edx
        CallAt(c, 0x004608A0, 0x00456409);  // 00456404 call 0x004608A0
        c.eax = R32(c.eax);  // 00456409 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0xAu);  // 0045640B mov dword ptr [eax+0x0C], 0x0A
    c.ecx = R32(0x921CBCu);  // 00456412 mov ecx, [0x00921CBC]
    Push(c, 0x7F7D50u);  // 00456418 push 0x7F7D50
    c.edx = c.esp + 0x20u;  // 0045641D lea edx, [esp+0x20]
    Push(c, c.edx);  // 00456421 push edx
    c.ecx = c.ecx + 0x488u;  // 00456422 add ecx, 0x488
    W32(c.esp + 0x24u, c.edi);  // 00456428 mov [esp+0x24], edi
    CallAt(c, 0x00461120, 0x00456431);  // 0045642C call 0x00461120
    c.ecx = c.eax;  // 00456431 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00456438);  // 00456433 call 0x0011DD20
    c.esi = R32(0x921CBCu);  // 00456438 mov esi, [0x00921CBC]
    c.eax = c.esp + 0x1Cu;  // 0045643E lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00456442 push eax
    c.ecx = c.esp + 0x14u;  // 00456443 lea ecx, [esp+0x14]
    c.esi = c.esi + 0x2E8u;  // 00456447 add esi, 0x2E8
    Push(c, c.ecx);  // 0045644D push ecx
    c.edi = 0x6C6A45C5u;  // 0045644E mov edi, 0x6C6A45C5
    c.ecx = c.esi;  // 00456453 mov ecx, esi
    W32(c.esp + 0x24u, c.edi);  // 00456455 mov [esp+0x24], edi
    CallAt(c, 0x0045E6D0, 0x0045645E);  // 00456459 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0045645E mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00456461 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 00456467 jnz 0x0045648A
        c.edx = R32(0x922EC0u);  // 00456469 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x1Cu;  // 0045646F lea eax, [esp+0x1C]
        Push(c, c.eax);  // 00456473 push eax
        c.ecx = c.esp + 0x14u;  // 00456474 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00456478 push ecx
        c.ecx = c.esi;  // 00456479 mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 0045647B mov [esp+0x24], edi
        W32(c.esp + 0x28u, c.edx);  // 0045647F mov [esp+0x28], edx
        CallAt(c, 0x004608A0, 0x00456488);  // 00456483 call 0x004608A0
        c.eax = R32(c.eax);  // 00456488 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x3u);  // 0045648A mov dword ptr [eax+0x0C], 0x03
    c.esi = R32(0x921CBCu);  // 00456491 mov esi, [0x00921CBC]
    c.edx = c.esp + 0x1Cu;  // 00456497 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0045649B push edx
    c.eax = c.esp + 0x14u;  // 0045649C lea eax, [esp+0x14]
    c.esi = c.esi + 0x208u;  // 004564A0 add esi, 0x208
    Push(c, c.eax);  // 004564A6 push eax
    c.ecx = c.esi;  // 004564A7 mov ecx, esi
    W32(c.esp + 0x24u, c.edi);  // 004564A9 mov [esp+0x24], edi
    CallAt(c, 0x0045E6D0, 0x004564B2);  // 004564AD call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 004564B2 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 004564B5 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 004564BB jnz 0x004564DE
        c.ecx = R32(0x922EC0u);  // 004564BD mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x1Cu;  // 004564C3 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 004564C7 push edx
        c.eax = c.esp + 0x14u;  // 004564C8 lea eax, [esp+0x14]
        W32(c.esp + 0x24u, c.ecx);  // 004564CC mov [esp+0x24], ecx
        Push(c, c.eax);  // 004564D0 push eax
        c.ecx = c.esi;  // 004564D1 mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 004564D3 mov [esp+0x24], edi
        CallAt(c, 0x004608A0, 0x004564DC);  // 004564D7 call 0x004608A0
        c.eax = R32(c.eax);  // 004564DC mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x8u);  // 004564DE mov dword ptr [eax+0x0C], 0x08
    c.esi = R32(0x921CBCu);  // 004564E5 mov esi, [0x00921CBC]
    c.ecx = c.esp + 0x1Cu;  // 004564EB lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004564EF push ecx
    c.edx = c.esp + 0x14u;  // 004564F0 lea edx, [esp+0x14]
    c.esi = c.esi + 0x71Cu;  // 004564F4 add esi, 0x71C
    Push(c, c.edx);  // 004564FA push edx
    c.ecx = c.esi;  // 004564FB mov ecx, esi
    W32(c.esp + 0x24u, c.edi);  // 004564FD mov [esp+0x24], edi
    CallAt(c, 0x0045E6D0, 0x00456506);  // 00456501 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00456506 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00456509 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0045650F jnz 0x00456531
        c.eax = R32(0x922EC0u);  // 00456511 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x1Cu;  // 00456516 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0045651A push ecx
        c.edx = c.esp + 0x14u;  // 0045651B lea edx, [esp+0x14]
        Push(c, c.edx);  // 0045651F push edx
        c.ecx = c.esi;  // 00456520 mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 00456522 mov [esp+0x24], edi
        W32(c.esp + 0x28u, c.eax);  // 00456526 mov [esp+0x28], eax
        CallAt(c, 0x004608A0, 0x0045652F);  // 0045652A call 0x004608A0
        c.eax = R32(c.eax);  // 0045652F mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebp);  // 00456531 mov [eax+0x0C], ebp
    c.ecx = R32(0x921CBCu);  // 00456534 mov ecx, [0x00921CBC]
    Push(c, 0x7F7C7Cu);  // 0045653A push 0x7F7C7C
    c.eax = c.esp + 0x20u;  // 0045653F lea eax, [esp+0x20]
    Push(c, c.eax);  // 00456543 push eax
    c.ecx = c.ecx + 0x488u;  // 00456544 add ecx, 0x488
    W32(c.esp + 0x24u, c.edi);  // 0045654A mov [esp+0x24], edi
    CallAt(c, 0x00461120, 0x00456553);  // 0045654E call 0x00461120
    c.ecx = c.eax;  // 00456553 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0045655A);  // 00456555 call 0x0011DD20
    Push(c, 0x82DDA8u);  // 0045655A push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0045655F lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00456568);  // 00456563 call 0x0011EB50
    Push(c, 0x7F6724u);  // 00456568 push 0x7F6724
    c.ecx = c.esp + 0x14u;  // 0045656D lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0x2u);  // 00456571 mov dword ptr [esp+0x50], 0x02
    CallAt(c, 0x0011EB50, 0x0045657E);  // 00456579 call 0x0011EB50
    Push(c, c.ebp);  // 0045657E push ebp
    Push(c, c.ebp);  // 0045657F push ebp
    c.ecx = c.esp + 0x24u;  // 00456580 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00456584 push ecx
    c.edx = c.esp + 0x1Cu;  // 00456585 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00456589 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 0045658A mov byte ptr [esp+0x5C], 0x03
    CallAt(c, R32(0x9221CCu), 0x00456595);  // 0045658F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00456595 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0xCu, c.eax);  // 0045659B mov [esp+0x0C], eax
    if (ua == ub) {  // 0045659F jnz 0x004565A5
        W32(c.esp + 0xCu, c.ebp);  // 004565A1 mov [esp+0x0C], ebp
    }
    c.ecx = c.esp + 0x10u;  // 004565A5 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 004565A9 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D640, 0x004565B3);  // 004565AE call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004565B3 lea ecx, [esp+0x1C]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 004565B7 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004565C4);  // 004565BF call 0x0011D640
    c.eax = R32(c.esp + 0xCu);  // 004565C4 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 004565C8 push eax
    c.ecx = c.esp + 0x2Cu;  // 004565C9 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004565CD push ecx
    CallAt(c, R32(0x922AC0u), 0x004565D4);  // 004565CE call [0x00922AC0]
    c.edx = R32(c.eax);  // 004565D4 mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 004565D6 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 004565DA mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 004565DD mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 004565E1 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x14u);  // 004565E4 mov eax, [esp+0x14]
    Push(c, c.eax);  // 004565E8 push eax
    c.ecx = c.esp + 0x40u;  // 004565E9 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 004565ED push ecx
    W32(c.esp + 0x34u, c.edx);  // 004565EE mov [esp+0x34], edx
    CallAt(c, R32(0x922AB8u), 0x004565F8);  // 004565F2 call [0x00922AB8]
    c.edx = R32(c.eax);  // 004565F8 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 004565FA mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 004565FE mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 00456601 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 00456605 mov edx, [eax+0x08]
    Push(c, 0x1u);  // 00456608 push 0x01
    W32(c.esp + 0x2Cu, c.edx);  // 0045660A mov [esp+0x2C], edx
    c.edx = R32(0x921CBCu);  // 0045660E mov edx, [0x00921CBC]
    c.eax = c.esp + 0x30u;  // 00456614 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00456618 push eax
    c.eax = R32(c.edx + 0x85Cu);  // 00456619 mov eax, [edx+0x85C]
    c.ecx = c.esp + 0x28u;  // 0045661F lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00456623 push ecx
    Push(c, c.eax);  // 00456624 push eax
    CallAt(c, R32(0x9226F8u), 0x0045662B);  // 00456625 call [0x009226F8]
    c.edx = R32(0x921CBCu);  // 0045662B mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x85Cu);  // 00456631 mov eax, [edx+0x85C]
    c.ecx = c.esp + 0x2Cu;  // 00456637 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0045663B push ecx
    Push(c, c.eax);  // 0045663C push eax
    CallAt(c, R32(0x922688u), 0x00456643);  // 0045663D call [0x00922688]
    c.ecx = R32(0x921CBCu);  // 00456643 mov ecx, [0x00921CBC]
    W8(c.ecx + 0x260u, uint8_t(0x0u));  // 00456649 mov byte ptr [ecx+0x260], 0x00
    c.edx = R32(0x921CBCu);  // 00456650 mov edx, [0x00921CBC]
    c.esi = R32(c.edx + 0x4u);  // 00456656 mov esi, [edx+0x04]
    Push(c, 0xCu);  // 00456659 push 0x0C
    CallAt(c, R32(0x922928u), 0x00456661);  // 0045665B call [0x00922928]
    c.esp = c.esp + 0x2Cu;  // 00456661 add esp, 0x2C
    if (c.eax != c.ebp) {  // 00456666 jz 0x0045667A
        W32(c.eax, 0x7F5BA0u);  // 00456668 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x455D70u);  // 0045666E mov dword ptr [eax+0x04], 0x455D70
        W32(c.eax + 0x8u, c.esi);  // 00456675 mov [eax+0x08], esi
        goto loc_0045667C;  // 00456678 jmp 0x0045667C
    }
    c.eax = 0u;  // 0045667A xor eax, eax
loc_0045667C:
    Push(c, c.ebp);  // 0045667C push ebp
    Push(c, c.eax);  // 0045667D push eax
    Push(c, c.esi);  // 0045667E push esi
    Push(c, c.ebp);  // 0045667F push ebp
    Push(c, c.ebp);  // 00456680 push ebp
    Push(c, c.ebp);  // 00456681 push ebp
    CallAt(c, R32(0x92216Cu), 0x00456688);  // 00456682 call [0x0092216C]
    c.ecx = R32(c.esp + 0x5Cu);  // 00456688 mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x18u;  // 0045668C add esp, 0x18
    c.edi = Pop(c);  // 0045668F pop edi
    W32(c.fs_base, c.ecx);  // 00456690 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00456697 pop esi
    c.ebp = Pop(c);  // 00456698 pop ebp
    c.esp = c.ebp;  // 00456699 mov esp, ebp
    c.ebp = Pop(c);  // 0045669B pop ebp
    return Ret(c);  // 0045669C ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00428A10) { decomp::BroLvl_prologue_SetupSquad_WaitNotifyLoop_428A10(ctx); }
DECOMP_FUNC(00429E70) { decomp::BroLvl_prologue_StukaFlyby_Wait_429E70(ctx); }
DECOMP_FUNC(00436A40) { decomp::BroLvl_prologue_Event4Scene_WaitLoop_436A40(ctx); }
DECOMP_FUNC(00443570) { decomp::BroLvl_prologue_Event4Tiger_WaitTill_443570(ctx); }
DECOMP_FUNC(004443A0) { decomp::BroLvl_prologue_Event3House1_WaitTillLoop_4443A0(ctx); }
DECOMP_FUNC(0044515D) { decomp::BroLvl_prologue_Event5Bombers_WaitTillLoop_44515D(ctx); }
DECOMP_FUNC(0044D390) { decomp::BroLvl_prologue_Event1Dozer_WaitTill_44D390(ctx); }
DECOMP_FUNC(0044FDE0) { decomp::BroLvl_prologue_WaitOnObject_44FDE0(ctx); }
DECOMP_FUNC(00450BD0) { decomp::BroLvl_prologue_Event1Truck_WaitTill_450BD0(ctx); }
DECOMP_FUNC(004513B0) { decomp::BroLvl_prologue_Event1Jeep1_Wait_4513B0(ctx); }
DECOMP_FUNC(00456050) { decomp::BroLvl_prologue_Event2Start_RunOn_456050(ctx); }
