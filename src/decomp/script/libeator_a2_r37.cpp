// script / LIBEATOR mission section, agent 2 round 37: libeator level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_libeator_Spawn_PlaySound_script_origin (00567C70): calls the script interface's GScr_Spawn ("script_origin"), the script interface's GScr_PlaySound ("liberator_generator_ocean"), Scr_Wait, the script interface's GameApi_SetEffectParam, Scr_WaitTill, the script interface's GScr_FreeSound, Scr_Wait, the script interface's GameApi_SetEffectParam; in an SEH frame, its script strings released
void BroLvl_libeator_Spawn_PlaySound_script_origin(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00567C70 push 0xFFFFFFFF
    Push(c, 0x34C060u);  // 00567C72 push 0x34C060
    c.eax = R32(c.fs_base);  // 00567C77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00567C7D push eax
    W32(c.fs_base, c.esp);  // 00567C7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00567C85 sub esp, 0x14
    Push(c, c.esi);  // 00567C88 push esi
    Push(c, 0x83AB88u);  // 00567C89 push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 00567C8E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00567C97);  // 00567C92 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 00567C97 mov ecx, [0x00921E54]
    c.ecx = R32(c.ecx + 0xC08u);  // 00567C9D mov ecx, [ecx+0xC08]
    c.xmm[0] = X86Xmm{};  // 00567CA3 xorps xmm0, xmm0
    Push(c, 0x0u);  // 00567CA6 push 0x00
    c.edx = c.esp + 0x10u;  // 00567CA8 lea edx, [esp+0x10]
    c.ecx = c.ecx + 0xFFFFEC78u;  // 00567CAC add ecx, 0xFFFFEC78
    Push(c, c.edx);  // 00567CB2 push edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00567CB3 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00567CB9 movss [esp+0x18], xmm0
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00567CBF cvtsi2ss xmm0, ecx
    Push(c, c.eax);  // 00567CC3 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00567CC4 mov dword ptr [esp+0x2C], 0x00
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00567CCC movss [esp+0x20], xmm0
    CallAt(c, R32(0x9222F0u), 0x00567CD8);  // 00567CD2 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00567CD8 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00567CDB lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00567CDF mov esi, eax
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00567CE1 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00567CEE);  // 00567CE9 call 0x0011D640
    Push(c, 0x805478u);  // 00567CEE push 0x805478
    c.ecx = c.esp + 0x8u;  // 00567CF3 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00567CFC);  // 00567CF7 call 0x0011EB50
    Push(c, 0x0u);  // 00567CFC push 0x00
    Push(c, 0x0u);  // 00567CFE push 0x00
    Push(c, 0x0u);  // 00567D00 push 0x00
    c.eax = c.esp + 0x10u;  // 00567D02 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00567D06 push eax
    Push(c, c.esi);  // 00567D07 push esi
    W32(c.esp + 0x34u, 0x1u);  // 00567D08 mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221DCu), 0x00567D16);  // 00567D10 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00567D16 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00567D19 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00567D1D mov esi, eax
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00567D1F mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00567D2C);  // 00567D27 call 0x0011D640
    Push(c, 0x3F000000u);  // 00567D2C push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00567D36);  // 00567D31 call 0x0011E4F0
    SetLow8(c.eax, uint32_t(R8(0x921E78u)));  // 00567D36 mov al, byte ptr [0x00921E78]
    c.esp = c.esp + 0x4u;  // 00567D3B add esp, 0x04
    if (((c.eax & 0xFF) & 0x1u) == 0) {  // 00567D40 jnz 0x00567D5F
        c.eax = R32(0x921E78u);  // 00567D42 mov eax, [0x00921E78]
        LoadSS(c, 0, R32(0x83ED04u));  // 00567D47 movss xmm0, dword ptr [0x0083ED04]
        c.eax = c.eax | 0x1u;  // 00567D4F or eax, 0x01
        W32(0x921E78u, c.eax);  // 00567D52 mov [0x00921E78], eax
        W32(0x921E74u, c.xmm[0].u[0]);  // 00567D57 movss [0x00921E74], xmm0
    }
    c.ecx = R32(0x921E74u);  // 00567D5F mov ecx, [0x00921E74]
    Push(c, c.ecx);  // 00567D65 push ecx
    Push(c, c.esi);  // 00567D66 push esi
    CallAt(c, R32(0x9221F8u), 0x00567D6D);  // 00567D67 call [0x009221F8]
    c.eax = R32(0x921E54u);  // 00567D6D mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00567D72 add esp, 0x08
    if (c.eax != 0) {  // 00567D77 jz 0x00567D7E
        c.ecx = c.eax + 0x4u;  // 00567D79 lea ecx, [eax+0x04]
        goto loc_00567D80;  // 00567D7C jmp 0x00567D80
    }
    c.ecx = 0u;  // 00567D7E xor ecx, ecx
loc_00567D80:
    c.edx = R32(c.ecx);  // 00567D80 mov edx, [ecx]
    c.eax = 0xB8CE0F2Au;  // 00567D82 mov eax, 0xB8CE0F2A
    Push(c, c.eax);  // 00567D87 push eax
    Push(c, c.ecx);  // 00567D88 push ecx
    c.eax = c.esp;  // 00567D89 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00567D8B mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 00567D8F mov [eax], edx
    CallAt(c, 0x0011E570, 0x00567D96);  // 00567D91 call 0x0011E570
    Push(c, c.esi);  // 00567D96 push esi
    CallAt(c, R32(0x9221F4u), 0x00567D9D);  // 00567D97 call [0x009221F4]
    Push(c, 0x3F000000u);  // 00567D9D push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00567DA7);  // 00567DA2 call 0x0011E4F0
    c.eax = R32(0x921E74u);  // 00567DA7 mov eax, [0x00921E74]
    Push(c, c.eax);  // 00567DAC push eax
    Push(c, c.esi);  // 00567DAD push esi
    CallAt(c, R32(0x9221F8u), 0x00567DB4);  // 00567DAE call [0x009221F8]
    c.ecx = R32(c.esp + 0x30u);  // 00567DB4 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 00567DB8 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00567DBB mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00567DC2 pop esi
    c.esp = c.esp + 0x20u;  // 00567DC3 add esp, 0x20
    return Ret(c);  // 00567DC6 ret
}

// BroLvl_libeator_GetOrigin_MoveTo (0056E500): calls the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, Scr_Wait, the script interface's ScrEnt_GetOrigin, ScrCall_ScrEnt_GetTargetname, BroLvl_liberator_SendMessageC, ScrField_E62840C4_LIBEATOR; in an SEH frame, its script strings released
void BroLvl_libeator_GetOrigin_MoveTo(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 0056E500 push 0xFFFFFFFF
    Push(c, 0x34C307u);  // 0056E502 push 0x34C307
    c.eax = R32(c.fs_base);  // 0056E507 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0056E50D push eax
    W32(c.fs_base, c.esp);  // 0056E50E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 0056E515 sub esp, 0x3C
    c.eax = R32(0x921E54u);  // 0056E518 mov eax, [0x00921E54]
    LoadSS(c, 0, R32(c.eax + 0xA54u));  // 0056E51D movss xmm0, dword ptr [eax+0xA54]
    c.ecx = R32(c.eax + 0xCD0u);  // 0056E525 mov ecx, [eax+0xCD0]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0056E52B movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0xC1Cu));  // 0056E531 movss xmm0, dword ptr [eax+0xC1C]
    Push(c, c.esi);  // 0056E539 push esi
    c.esi = R32(c.esp + 0x50u);  // 0056E53A mov esi, [esp+0x50]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0056E53E movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0xA74u));  // 0056E544 movss xmm0, dword ptr [eax+0xA74]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x805710u);  // 0056E54C subss xmm0, [0x00805710]
    c.eax = c.esp + 0x34u;  // 0056E554 lea eax, [esp+0x34]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0056E558 movss [esp+0x1C], xmm0
    Push(c, c.esi);  // 0056E55E push esi
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 0056E55F cvtsi2ss xmm0, ecx
    Push(c, c.eax);  // 0056E563 push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0056E564 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922B20u), 0x0056E570);  // 0056E56A call [0x00922B20]
    c.ecx = R32(c.eax);  // 0056E570 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056E572 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056E575 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0056E578 push 0x00
    W32(c.esp + 0x1Cu, c.ecx);  // 0056E57A mov [esp+0x1C], ecx
    c.ecx = R32(c.esp + 0x14u);  // 0056E57E mov ecx, [esp+0x14]
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 0056E582 movss xmm2, dword ptr [esp+0x1C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x28u));  // 0056E588 addss xmm2, [esp+0x28]
    Push(c, 0x0u);  // 0056E58E push 0x00
    W32(c.esp + 0x24u, c.edx);  // 0056E590 mov [esp+0x24], edx
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 0056E594 movss xmm1, dword ptr [esp+0x24]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x14u));  // 0056E59A addss xmm1, [esp+0x14]
    Push(c, c.ecx);  // 0056E5A0 push ecx
    c.edx = c.esp + 0x3Cu;  // 0056E5A1 lea edx, [esp+0x3C]
    W32(c.esp + 0x2Cu, c.eax);  // 0056E5A5 mov [esp+0x2C], eax
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0056E5A9 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x38u));  // 0056E5AF addss xmm0, [esp+0x38]
    Push(c, c.edx);  // 0056E5B5 push edx
    Push(c, c.esi);  // 0056E5B6 push esi
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 0056E5B7 movss [esp+0x44], xmm2
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0056E5BD movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0056E5C3 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922794u), 0x0056E5CF);  // 0056E5C9 call [0x00922794]
    c.esp = c.esp + 0x1Cu;  // 0056E5CF add esp, 0x1C
loc_0056E5D2:
    Push(c, 0x3DCCCCCDu);  // 0056E5D2 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0056E5DC);  // 0056E5D7 call 0x0011E4F0
    c.eax = c.esp + 0x38u;  // 0056E5DC lea eax, [esp+0x38]
    Push(c, c.esi);  // 0056E5E0 push esi
    Push(c, c.eax);  // 0056E5E1 push eax
    CallAt(c, R32(0x922B20u), 0x0056E5E8);  // 0056E5E2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0056E5E8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0056E5EA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0056E5ED mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x80570Cu));  // 0056E5F0 movss xmm0, dword ptr [0x0080570C]
    c.esp = c.esp + 0xCu;  // 0056E5F8 add esp, 0x0C
    W32(c.esp + 0x28u, c.ecx);  // 0056E5FB mov [esp+0x28], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x28u);
    W32(c.esp + 0x2Cu, c.edx);  // 0056E604 mov [esp+0x2C], edx
    W32(c.esp + 0x30u, c.eax);  // 0056E608 mov [esp+0x30], eax
    if (!(fa > fb)) goto loc_0056E5D2;  // 0056E60C jbe 0x0056E5D2
    c.ecx = c.esp + 0xCu;  // 0056E60E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0056E612 push ecx
    c.ecx = c.esp + 0x54u;  // 0056E613 lea ecx, [esp+0x54]
    CallAt(c, 0x00119EF0, 0x0056E61C);  // 0056E617 call 0x00119EF0
    Push(c, 0x805700u);  // 0056E61C push 0x805700
    Push(c, c.eax);  // 0056E621 push eax
    W32(c.esp + 0x50u, 0x0u);  // 0056E622 mov dword ptr [esp+0x50], 0x00
    CallAt(c, 0x005B48D0, 0x0056E62F);  // 0056E62A call 0x005B48D0
    c.esp = c.esp + 0x8u;  // 0056E62F add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0056E632 lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 0056E636 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0056E643);  // 0056E63E call 0x0011D640
    Push(c, c.ecx);  // 0056E643 push ecx
    c.eax = c.esp;  // 0056E644 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 0056E646 mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 0056E64A mov [eax], esi
    CallAt(c, 0x0056B720, 0x0056E651);  // 0056E64C call 0x0056B720
    c.ecx = R32(c.esp + 0x44u);  // 0056E651 mov ecx, [esp+0x44]
    c.esp = c.esp + 0x4u;  // 0056E655 add esp, 0x04
    W8(c.eax, uint8_t(0x1u));  // 0056E658 mov byte ptr [eax], 0x01
    W32(c.fs_base, c.ecx);  // 0056E65B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0056E662 pop esi
    c.esp = c.esp + 0x48u;  // 0056E663 add esp, 0x48
    return Ret(c);  // 0056E666 ret
}

// BroLvl_libeator_Default_EF6522F9_Default_EEAD8089 (00572F90): calls ScrField_Default_EF6522F9, ScrField_Default_EEAD8089, the script interface's Scr_EndOn, Scr_WaitTill, ScrField_003768B8_IsDefined_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_FreeSound, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, the script interface's GScr_Delete (4 times)
void BroLvl_libeator_Default_EF6522F9_Default_EEAD8089(X86Context& c) {
    Push(c, c.ebx);  // 00572F90 push ebx
    Push(c, c.ebp);  // 00572F91 push ebp
    Push(c, c.esi);  // 00572F92 push esi
    Push(c, c.edi);  // 00572F93 push edi
    c.edi = R32(c.esp + 0x14u);  // 00572F94 mov edi, [esp+0x14]
    Push(c, c.ecx);  // 00572F98 push ecx
    c.eax = c.esp;  // 00572F99 mov eax, esp
    W32(c.eax, c.edi);  // 00572F9B mov [eax], edi
    CallAt(c, 0x0012E160, 0x00572FA2);  // 00572F9D call 0x0012E160
    c.ebx = R32(c.eax);  // 00572FA2 mov ebx, [eax]
    c.eax = c.esp;  // 00572FA4 mov eax, esp
    W32(c.eax, c.edi);  // 00572FA6 mov [eax], edi
    CallAt(c, 0x0012ED10, 0x00572FAD);  // 00572FA8 call 0x0012ED10
    c.ebp = R32(c.eax);  // 00572FAD mov ebp, [eax]
    Push(c, 0x6730AE8u);  // 00572FAF push 0x6730AE8
    Push(c, c.edi);  // 00572FB4 push edi
    CallAt(c, R32(0x922188u), 0x00572FBB);  // 00572FB5 call [0x00922188]
    c.esp = c.esp + 0xCu;  // 00572FBB add esp, 0x0C
    c.eax = 0x485DE552u;  // 00572FBE mov eax, 0x485DE552
    Push(c, c.eax);  // 00572FC3 push eax
    Push(c, c.ecx);  // 00572FC4 push ecx
    c.eax = c.esp;  // 00572FC5 mov eax, esp
    W32(c.eax, c.edi);  // 00572FC7 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00572FCE);  // 00572FC9 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00572FCE add esp, 0x04
    c.eax = c.esp;  // 00572FD1 mov eax, esp
    c.esi = c.esp + 0x18u;  // 00572FD3 lea esi, [esp+0x18]
    W32(c.eax, c.edi);  // 00572FD7 mov [eax], edi
    CallAt(c, 0x0056AE40, 0x00572FDE);  // 00572FD9 call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00572FDE mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00572FE0 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 00572FE5 jz 0x00573029
        Push(c, c.edi);  // 00572FE7 push edi
        CallAt(c, 0x0011DB20, 0x00572FED);  // 00572FE8 call 0x0011DB20
        c.esi = c.eax;  // 00572FED mov esi, eax
        c.esp = c.esp + 0x4u;  // 00572FEF add esp, 0x04
        if (c.esi == 0) {  // 00572FF4 jnz 0x00572FFB
            c.esi = 0x922E94u;  // 00572FF6 mov esi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 00572FFB push 0x3768B8
        c.ecx = c.esi;  // 00573000 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00573007);  // 00573002 call 0x0011DB70
        if (c.eax == 0) {  // 00573009 jnz 0x0057301D
            c.eax = R32(0x922EC0u);  // 0057300B mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00573010 push eax
            Push(c, 0x3768B8u);  // 00573011 push 0x3768B8
            c.ecx = c.esi;  // 00573016 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0057301D);  // 00573018 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 0057301D mov eax, [eax]
        Push(c, c.eax);  // 0057301F push eax
        CallAt(c, R32(0x9221F4u), 0x00573026);  // 00573020 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 00573026 add esp, 0x04
    }
    Push(c, c.edi);  // 00573029 push edi
    CallAt(c, 0x0011DB20, 0x0057302F);  // 0057302A call 0x0011DB20
    c.esi = c.eax;  // 0057302F mov esi, eax
    c.esp = c.esp + 0x4u;  // 00573031 add esp, 0x04
    if (c.esi == 0) {  // 00573036 jnz 0x0057303D
        c.esi = 0x922E94u;  // 00573038 mov esi, 0x922E94
    }
    Push(c, 0x36B205u);  // 0057303D push 0x36B205
    c.ecx = c.esi;  // 00573042 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00573049);  // 00573044 call 0x0011DB70
    if (c.eax == 0) {  // 0057304B jnz 0x00573062
        c.ecx = c.esp + 0x14u;  // 0057304D lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00573051 push ecx
        Push(c, 0x36B205u);  // 00573052 push 0x36B205
        c.ecx = c.esi;  // 00573057 mov ecx, esi
        W32(c.esp + 0x1Cu, c.eax);  // 00573059 mov [esp+0x1C], eax
        CallAt(c, 0x00458E10, 0x00573062);  // 0057305D call 0x00458E10
    }
    c.esi = R32(c.eax);  // 00573062 mov esi, [eax]
    Push(c, c.ebx);  // 00573064 push ebx
    CallAt(c, R32(0x922214u), 0x0057306B);  // 00573065 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0057306B add esp, 0x04
    if (c.eax != 0) {  // 00573070 jz 0x0057307C
        Push(c, c.ebx);  // 00573072 push ebx
        CallAt(c, R32(0x922540u), 0x00573079);  // 00573073 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00573079 add esp, 0x04
    }
    Push(c, c.ebp);  // 0057307C push ebp
    CallAt(c, R32(0x922214u), 0x00573083);  // 0057307D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00573083 add esp, 0x04
    if (c.eax != 0) {  // 00573088 jz 0x00573094
        Push(c, c.ebp);  // 0057308A push ebp
        CallAt(c, R32(0x922540u), 0x00573091);  // 0057308B call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00573091 add esp, 0x04
    }
    Push(c, c.esi);  // 00573094 push esi
    CallAt(c, R32(0x922540u), 0x0057309B);  // 00573095 call [0x00922540]
    Push(c, c.edi);  // 0057309B push edi
    CallAt(c, R32(0x922540u), 0x005730A2);  // 0057309C call [0x00922540]
    c.esp = c.esp + 0x8u;  // 005730A2 add esp, 0x08
    c.edi = Pop(c);  // 005730A5 pop edi
    c.esi = Pop(c);  // 005730A6 pop esi
    c.ebp = Pop(c);  // 005730A7 pop ebp
    c.ebx = Pop(c);  // 005730A8 pop ebx
    return Ret(c);  // 005730A9 ret
}

// BroLvl_libeator_GetTurretTarget_WaitFrames_You_failed_to_follow_orders (00575530): calls the script interface's Scr_GetTurretTarget, Scr_WaitFrames, ScrCall_SendGameMessageBoldCStr_LIBEATOR ("You failed to follow orders!"), Scr_Wait, Scr_StartThreadFunctor1, the script interface's Scr_GetTurretTarget, the script interface's Scr_QueueNotify, Scr_WaitTill, the script interface's Scr_QueueNotify (2 times) (notify hashes 0x40000000, 0x5E498E49, 0x5E498E46)
void BroLvl_libeator_GetTurretTarget_WaitFrames_You_failed_to_follow_orders(X86Context& c) {
    c.eax = R32(0x921E54u);  // 00575530 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xD7Cu);  // 00575535 mov eax, [eax+0xD7C]
    Push(c, c.esi);  // 0057553B push esi
    Push(c, c.eax);  // 0057553C push eax
    c.esi = 0u;  // 0057553D xor esi, esi
    CallAt(c, R32(0x922588u), 0x00575545);  // 0057553F call [0x00922588]
    c.ecx = R32(0x921E68u);  // 00575545 mov ecx, [0x00921E68]
    c.esp = c.esp + 0x4u;  // 0057554B add esp, 0x04
    if (c.eax != c.ecx) goto loc_005755CF;  // 00575550 jnz 0x005755CF
loc_00575552:
    Push(c, 0x0u);  // 00575552 push 0x00
    CallAt(c, 0x0011E540, 0x00575559);  // 00575554 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00575559 add esp, 0x04
    c.esi = c.esi + 1u;  // 0057555C inc esi
    c.eax = 0u;  // 0057555D xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > int32_t(0x4B0u)) ? 1u : 0u);  // 00575565 setnle al
    if (c.eax == 0) goto loc_005755AF;  // 0057556A jz 0x005755AF
    Push(c, 0x805AD4u);  // 0057556C push 0x805AD4
    CallAt(c, 0x005B45B0, 0x00575576);  // 00575571 call 0x005B45B0
    Push(c, 0x40000000u);  // 00575576 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00575580);  // 0057557B call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 00575580 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00575585 add esp, 0x08
    if (c.eax != 0) {  // 0057558A jz 0x00575591
        c.ecx = c.eax + 0x4u;  // 0057558C lea ecx, [eax+0x04]
        goto loc_00575593;  // 0057558F jmp 0x00575593
    }
    c.ecx = 0u;  // 00575591 xor ecx, ecx
loc_00575593:
    Push(c, c.ecx);  // 00575593 push ecx
    c.ecx = R32(c.ecx);  // 00575594 mov ecx, [ecx]
    c.eax = c.esp;  // 00575596 mov eax, esp
    Push(c, 0x5688A0u);  // 00575598 push 0x5688A0
    Push(c, 0x0u);  // 0057559D push 0x00
    Push(c, 0x0u);  // 0057559F push 0x00
    Push(c, 0x0u);  // 005755A1 push 0x00
    Push(c, 0x0u);  // 005755A3 push 0x00
    W32(c.eax, c.ecx);  // 005755A5 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x005755AC);  // 005755A7 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005755AC add esp, 0x18
loc_005755AF:
    c.edx = R32(0x921E54u);  // 005755AF mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xD7Cu);  // 005755B5 mov eax, [edx+0xD7C]
    Push(c, c.eax);  // 005755BB push eax
    CallAt(c, R32(0x922588u), 0x005755C2);  // 005755BC call [0x00922588]
    c.ecx = R32(0x921E68u);  // 005755C2 mov ecx, [0x00921E68]
    c.esp = c.esp + 0x4u;  // 005755C8 add esp, 0x04
    if (c.eax == c.ecx) goto loc_00575552;  // 005755CD jz 0x00575552
loc_005755CF:
    c.eax = R32(0x921E54u);  // 005755CF mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005755D6 jz 0x005755DD
        c.eax = c.eax + 0x4u;  // 005755D8 add eax, 0x04
        goto loc_005755DF;  // 005755DB jmp 0x005755DF
    }
    c.eax = 0u;  // 005755DD xor eax, eax
loc_005755DF:
    c.eax = R32(c.eax);  // 005755DF mov eax, [eax]
    Push(c, 0x5E498E49u);  // 005755E1 push 0x5E498E49
    Push(c, c.eax);  // 005755E6 push eax
    CallAt(c, R32(0x9221A4u), 0x005755ED);  // 005755E7 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 005755ED mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005755F2 add esp, 0x08
    if (c.eax != 0) {  // 005755F7 jz 0x005755FE
        c.ecx = c.eax + 0x4u;  // 005755F9 lea ecx, [eax+0x04]
        goto loc_00575600;  // 005755FC jmp 0x00575600
    }
    c.ecx = 0u;  // 005755FE xor ecx, ecx
loc_00575600:
    c.eax = 0xC4AADE2Bu;  // 00575600 mov eax, 0xC4AADE2B
    Push(c, c.eax);  // 00575605 push eax
    Push(c, c.ecx);  // 00575606 push ecx
    c.ecx = R32(c.ecx);  // 00575607 mov ecx, [ecx]
    c.eax = c.esp;  // 00575609 mov eax, esp
    W32(c.eax, c.ecx);  // 0057560B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00575612);  // 0057560D call 0x0011E570
    c.eax = R32(0x921E54u);  // 00575612 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00575617 add esp, 0x08
    if (c.eax != 0) {  // 0057561C jz 0x00575635
        c.edx = R32(c.eax + 0x4u);  // 0057561E mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 00575621 add eax, 0x04
        Push(c, 0x5E498E46u);  // 00575624 push 0x5E498E46
        Push(c, c.edx);  // 00575629 push edx
        CallAt(c, R32(0x9221A4u), 0x00575630);  // 0057562A call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 00575630 add esp, 0x08
        c.esi = Pop(c);  // 00575633 pop esi
        return Ret(c);  // 00575634 ret
    }
    c.eax = 0u;  // 00575635 xor eax, eax
    c.edx = R32(c.eax);  // 00575637 mov edx, [eax]
    Push(c, 0x5E498E46u);  // 00575639 push 0x5E498E46
    Push(c, c.edx);  // 0057563E push edx
    CallAt(c, R32(0x9221A4u), 0x00575645);  // 0057563F call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00575645 add esp, 0x08
    c.esi = Pop(c);  // 00575648 pop esi
    return Ret(c);  // 00575649 ret
}

// BroLvl_libeator_GetEntArray_WaitTill_hide_nav (0057F000): calls the script interface's GScr_GetEntArray ("hide_nav"), the script interface's GScr_GetEntArray ("show_nav"), Scr_WaitTill, DynArray_Resize, the script interface's GScr_SetEntFlag400, Scr_WaitTill, DynArray_Resize, the script interface's Ent_ClearFlag400; in an SEH frame, its script strings released
void BroLvl_libeator_GetEntArray_WaitTill_hide_nav(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0057F000 push 0xFFFFFFFF
    Push(c, 0x34CA5Eu);  // 0057F002 push 0x34CA5E
    c.eax = R32(c.fs_base);  // 0057F007 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0057F00D push eax
    W32(c.fs_base, c.esp);  // 0057F00E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0057F015 sub esp, 0x08
    Push(c, c.esi);  // 0057F018 push esi
    Push(c, c.edi);  // 0057F019 push edi
    Push(c, 0x805F5Cu);  // 0057F01A push 0x805F5C
    c.ecx = c.esp + 0xCu;  // 0057F01F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0057F028);  // 0057F023 call 0x0011EB50
    Push(c, 0x0u);  // 0057F028 push 0x00
    Push(c, 0x0u);  // 0057F02A push 0x00
    Push(c, 0x0u);  // 0057F02C push 0x00
    c.eax = c.esp + 0x14u;  // 0057F02E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0057F032 push 0xD786B4C
    Push(c, c.eax);  // 0057F037 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 0057F038 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0057F046);  // 0057F040 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0057F046 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0057F049 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0057F04D mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0057F04F mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0057F05C);  // 0057F057 call 0x0011D640
    Push(c, 0x805F50u);  // 0057F05C push 0x805F50
    c.ecx = c.esp + 0x10u;  // 0057F061 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0057F06A);  // 0057F065 call 0x0011EB50
    Push(c, 0x0u);  // 0057F06A push 0x00
    Push(c, 0x0u);  // 0057F06C push 0x00
    Push(c, 0x0u);  // 0057F06E push 0x00
    c.ecx = c.esp + 0x18u;  // 0057F070 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0057F074 push 0xD786B4C
    Push(c, c.ecx);  // 0057F079 push ecx
    W32(c.esp + 0x2Cu, 0x1u);  // 0057F07A mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0057F088);  // 0057F082 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0057F088 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0057F08B lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 0057F08F mov edi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0057F091 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0057F09E);  // 0057F099 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0057F09E mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0057F0A3 push eax
    Push(c, c.ecx);  // 0057F0A4 push ecx
    c.eax = c.esp;  // 0057F0A5 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0057F0A7 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0057F0AB mov [eax], esi
    CallAt(c, 0x0011E570, 0x0057F0B2);  // 0057F0AD call 0x0011E570
    c.esi = R32(0x921E54u);  // 0057F0B2 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0057F0B8 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0057F0BE add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 0057F0C4 add esp, 0x08
    if (c.eax <= 0x3u) {  // 0057F0CA jnbe 0x0057F0D7
        Push(c, 0x7u);  // 0057F0CC push 0x07
        Push(c, 0x4u);  // 0057F0CE push 0x04
        c.ecx = c.esi;  // 0057F0D0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057F0D7);  // 0057F0D2 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0057F0D7 mov esi, [esi]
    c.esi = c.esi + 0xCu;  // 0057F0D9 add esi, 0x0C
    c.esi = R32(c.esi);  // 0057F0DC mov esi, [esi]
    Push(c, c.esi);  // 0057F0DE push esi
    CallAt(c, R32(0x922568u), 0x0057F0E5);  // 0057F0DF call [0x00922568]
    c.esp = c.esp + 0x4u;  // 0057F0E5 add esp, 0x04
    c.eax = 0xE2A210CFu;  // 0057F0E8 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0057F0ED push eax
    Push(c, c.ecx);  // 0057F0EE push ecx
    c.eax = c.esp;  // 0057F0EF mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0057F0F1 mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 0057F0F5 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0057F0FC);  // 0057F0F7 call 0x0011E570
    c.esi = R32(0x921E54u);  // 0057F0FC mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 0057F102 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0057F108 add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 0057F10E add esp, 0x08
    if (c.eax <= 0x3u) {  // 0057F114 jnbe 0x0057F121
        Push(c, 0x7u);  // 0057F116 push 0x07
        Push(c, 0x4u);  // 0057F118 push 0x04
        c.ecx = c.esi;  // 0057F11A mov ecx, esi
        CallAt(c, 0x00015A90, 0x0057F121);  // 0057F11C call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0057F121 mov esi, [esi]
    c.edx = R32(c.esi + 0xCu);  // 0057F123 mov edx, [esi+0x0C]
    c.esi = c.esi + 0xCu;  // 0057F126 add esi, 0x0C
    Push(c, c.edx);  // 0057F129 push edx
    CallAt(c, R32(0x922564u), 0x0057F130);  // 0057F12A call [0x00922564]
    c.ecx = R32(c.esp + 0x14u);  // 0057F130 mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 0057F134 add esp, 0x04
    c.edi = Pop(c);  // 0057F137 pop edi
    W32(c.fs_base, c.ecx);  // 0057F138 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0057F13F pop esi
    c.esp = c.esp + 0x14u;  // 0057F140 add esp, 0x14
    return Ret(c);  // 0057F143 ret
}

// BroLvl_libeator_EndOn_WaitTill (00582480): calls the script interface's Scr_EndOn, Scr_WaitTill, the script interface's GScr_SetEntFlag400, the script interface's Ent_ClearFlag400, DynArray_Resize, the script interface's GScr_SetEntFlag400, the script interface's Ent_UseBy, the script interface's Scr_QueueNotify, Scr_StartThreadFunctor1 (notify hash 0xC918CF81)
void BroLvl_libeator_EndOn_WaitTill(X86Context& c) {
    c.eax = R32(0x921E54u);  // 00582480 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA64u);  // 00582485 mov eax, [eax+0xA64]
    Push(c, c.esi);  // 0058248B push esi
    Push(c, c.edi);  // 0058248C push edi
    Push(c, 0x6D65A05u);  // 0058248D push 0x6D65A05
    Push(c, c.eax);  // 00582492 push eax
    CallAt(c, R32(0x922188u), 0x00582499);  // 00582493 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00582499 add esp, 0x08
    c.eax = 0xE2A210CFu;  // 0058249C mov eax, 0xE2A210CF
    Push(c, c.eax);  // 005824A1 push eax
    Push(c, c.ecx);  // 005824A2 push ecx
    c.ecx = R32(0x921E54u);  // 005824A3 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xA64u);  // 005824A9 mov edx, [ecx+0xA64]
    c.eax = c.esp;  // 005824AF mov eax, esp
    W32(c.eax, c.edx);  // 005824B1 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005824B8);  // 005824B3 call 0x0011E570
    c.eax = R32(0x921E54u);  // 005824B8 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA7Cu);  // 005824BD mov ecx, [eax+0xA7C]
    Push(c, c.ecx);  // 005824C3 push ecx
    CallAt(c, R32(0x922568u), 0x005824CA);  // 005824C4 call [0x00922568]
    c.edx = R32(0x921E54u);  // 005824CA mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xD7Cu);  // 005824D0 mov eax, [edx+0xD7C]
    Push(c, c.eax);  // 005824D6 push eax
    CallAt(c, R32(0x922564u), 0x005824DD);  // 005824D7 call [0x00922564]
    c.esp = c.esp + 0x10u;  // 005824DD add esp, 0x10
    c.esi = 0x4u;  // 005824E0 mov esi, 0x04
    goto loc_005824F0;  // 005824E5 jmp 0x005824F0
loc_005824F0:
    c.edi = R32(0x921E54u);  // 005824F0 mov edi, [0x00921E54]
    c.eax = R32(c.edi + 0xAE8u);  // 005824F6 mov eax, [edi+0xAE8]
    c.edi = c.edi + 0xAE0u;  // 005824FC add edi, 0xAE0
    if (c.esi < c.eax) {  // 00582504 jnb 0x0058250D
        c.ecx = R32(c.edi);  // 00582506 mov ecx, [edi]
        c.eax = c.ecx + c.esi * 4;  // 00582508 lea eax, [ecx+esi*4]
        goto loc_00582521;  // 0058250B jmp 0x00582521
    }
    c.eax = c.esi + 0x1u;  // 0058250D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00582510 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00582513 push edx
    Push(c, c.eax);  // 00582514 push eax
    c.ecx = c.edi;  // 00582515 mov ecx, edi
    CallAt(c, 0x00015A90, 0x0058251C);  // 00582517 call 0x00015A90
    c.eax = R32(c.edi);  // 0058251C mov eax, [edi]
    c.eax = c.eax + c.esi * 4;  // 0058251E lea eax, [eax+esi*4]
loc_00582521:
    c.ecx = R32(c.eax);  // 00582521 mov ecx, [eax]
    Push(c, c.ecx);  // 00582523 push ecx
    CallAt(c, R32(0x922568u), 0x0058252A);  // 00582524 call [0x00922568]
    c.esp = c.esp + 0x4u;  // 0058252A add esp, 0x04
    c.esi = c.esi + 1u;  // 0058252D inc esi
    if (int32_t(c.esi) < int32_t(0xDu)) goto loc_005824F0;  // 00582531 jl 0x005824F0
    c.edx = R32(0x921E68u);  // 00582533 mov edx, [0x00921E68]
    c.eax = R32(0x921E54u);  // 00582539 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xD7Cu);  // 0058253E mov ecx, [eax+0xD7C]
    Push(c, c.edx);  // 00582544 push edx
    Push(c, c.ecx);  // 00582545 push ecx
    CallAt(c, R32(0x92252Cu), 0x0058254C);  // 00582546 call [0x0092252C]
    c.eax = R32(0x921E54u);  // 0058254C mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00582551 add esp, 0x08
    if (c.eax != 0) {  // 00582556 jz 0x0058255D
        c.eax = c.eax + 0x4u;  // 00582558 add eax, 0x04
        goto loc_0058255F;  // 0058255B jmp 0x0058255F
    }
    c.eax = 0u;  // 0058255D xor eax, eax
loc_0058255F:
    c.edx = R32(c.eax);  // 0058255F mov edx, [eax]
    Push(c, 0xC918CF81u);  // 00582561 push 0xC918CF81
    Push(c, c.edx);  // 00582566 push edx
    CallAt(c, R32(0x9221A4u), 0x0058256D);  // 00582567 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 0058256D mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 00582572 add esp, 0x08
    if (c.eax != 0) {  // 00582577 jz 0x0058257E
        c.eax = c.eax + 0x4u;  // 00582579 add eax, 0x04
        goto loc_00582580;  // 0058257C jmp 0x00582580
    }
    c.eax = 0u;  // 0058257E xor eax, eax
loc_00582580:
    c.eax = R32(c.eax);  // 00582580 mov eax, [eax]
    Push(c, c.ecx);  // 00582582 push ecx
    c.ecx = c.esp;  // 00582583 mov ecx, esp
    Push(c, 0x575650u);  // 00582585 push 0x575650
    Push(c, 0x0u);  // 0058258A push 0x00
    Push(c, 0x0u);  // 0058258C push 0x00
    Push(c, 0x0u);  // 0058258E push 0x00
    Push(c, 0x0u);  // 00582590 push 0x00
    W32(c.ecx, c.eax);  // 00582592 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x00582599);  // 00582594 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00582599 add esp, 0x18
    c.edi = Pop(c);  // 0058259C pop edi
    c.esi = Pop(c);  // 0058259D pop esi
    return Ret(c);  // 0058259E ret
}

// BroLvl_libeator_WaitTillOutputEnt_LIBEATOR_5B4DA0_GetTime (00595760): calls Scr_WaitTillOutputEnt_LIBEATOR_5B4DA0, the script interface's GScr_GetTime (2 times), Scr_Wait, the script interface's Scr_RandomInt, BroLvl_liberator_PlayDialogArray, DynArray_Resize, the script interface's GScr_IsAlive, Scr_Wait, Scr_StartThreadFunctor1
void BroLvl_libeator_WaitTillOutputEnt_LIBEATOR_5B4DA0_GetTime(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00595760 push ecx
    c.eax = R32(0x922EC0u);  // 00595761 mov eax, [0x00922EC0]
    W32(c.esp, c.eax);  // 00595766 mov [esp], eax
    c.eax = R32(0x921E54u);  // 00595769 mov eax, [0x00921E54]
    ua = c.eax;
    Push(c, c.esi);  // 00595770 push esi
    if (ua != 0) {  // 00595771 jz 0x00595778
        c.ecx = c.eax + 0x4u;  // 00595773 lea ecx, [eax+0x04]
        goto loc_0059577A;  // 00595776 jmp 0x0059577A
    }
    c.ecx = 0u;  // 00595778 xor ecx, ecx
loc_0059577A:
    c.edx = c.esp + 0x4u;  // 0059577A lea edx, [esp+0x04]
    Push(c, c.edx);  // 0059577E push edx
    c.eax = 0x4F7B2CCu;  // 0059577F mov eax, 0x4F7B2CC
    Push(c, c.eax);  // 00595784 push eax
    Push(c, c.ecx);  // 00595785 push ecx
    c.ecx = R32(c.ecx);  // 00595786 mov ecx, [ecx]
    c.eax = c.esp;  // 00595788 mov eax, esp
    W32(c.eax, c.ecx);  // 0059578A mov [eax], ecx
    CallAt(c, 0x005B4DA0, 0x00595791);  // 0059578C call 0x005B4DA0
    c.esp = c.esp + 0xCu;  // 00595791 add esp, 0x0C
    CallAt(c, R32(0x9223C4u), 0x0059579A);  // 00595794 call [0x009223C4]
    c.edx = R32(0x921E54u);  // 0059579A mov edx, [0x00921E54]
    c.eax = c.eax - R32(c.edx + 0x960u);  // 005957A0 sub eax, [edx+0x960]
    if (int32_t(c.eax) < int32_t(0x3A98u)) goto loc_0059589B;  // 005957AB jl 0x0059589B
    CallAt(c, R32(0x9223C4u), 0x005957B7);  // 005957B1 call [0x009223C4]
    c.ecx = R32(0x921E54u);  // 005957B7 mov ecx, [0x00921E54]
    Push(c, 0x40A00000u);  // 005957BD push 0x40A00000
    W32(c.ecx + 0x960u, c.eax);  // 005957C2 mov [ecx+0x960], eax
    CallAt(c, 0x0011E4F0, 0x005957CD);  // 005957C8 call 0x0011E4F0
    c.eax = R32(c.esp + 0x8u);  // 005957CD mov eax, [esp+0x08]
    c.esp = c.esp + 0x4u;  // 005957D1 add esp, 0x04
    if (c.eax != 0x6u) {  // 005957D7 jz 0x0059582F
        if (c.eax != 0xCu) goto loc_00595862;  // 005957DC jnz 0x00595862
        c.edx = R32(0x921E54u);  // 005957E2 mov edx, [0x00921E54]
        c.eax = R32(c.edx + 0x9C8u);  // 005957E8 mov eax, [edx+0x9C8]
        c.ecx = 0u;  // 005957EE xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x4u)) ? 1u : 0u);  // 005957F3 setnle cl
        c.eax = c.ecx;  // 005957F6 mov eax, ecx
        if (c.eax != 0) goto loc_0059589B;  // 005957FA jnz 0x0059589B
        Push(c, 0x12u);  // 00595800 push 0x12
        CallAt(c, R32(0x92222Cu), 0x00595808);  // 00595802 call [0x0092222C]
        c.eax = c.eax + 0x15u;  // 00595808 add eax, 0x15
        c.ecx = c.esp;  // 0059580B mov ecx, esp
        Push(c, c.eax);  // 0059580D push eax
        Push(c, c.ecx);  // 0059580E push ecx
        W8(c.ecx, uint8_t(0x0u));  // 0059580F mov byte ptr [ecx], 0x00
        c.eax = c.esp;  // 00595812 mov eax, esp
        W32(c.eax, 0x4u);  // 00595814 mov dword ptr [eax], 0x04
        c.edx = R32(0x921E68u);  // 0059581A mov edx, [0x00921E68]
        Push(c, c.ecx);  // 00595820 push ecx
        c.eax = c.esp;  // 00595821 mov eax, esp
        W32(c.eax, c.edx);  // 00595823 mov [eax], edx
        CallAt(c, 0x00593690, 0x0059582A);  // 00595825 call 0x00593690
        c.esp = c.esp + 0x10u;  // 0059582A add esp, 0x10
        goto loc_00595862;  // 0059582D jmp 0x00595862
    }
    c.esi = R32(0x921E54u);  // 0059582F mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 00595835 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 0059583B add esi, 0xCFC
    if (c.eax <= 0x5u) {  // 00595844 jnbe 0x00595851
        Push(c, 0x9u);  // 00595846 push 0x09
        Push(c, 0x6u);  // 00595848 push 0x06
        c.ecx = c.esi;  // 0059584A mov ecx, esi
        CallAt(c, 0x00015A90, 0x00595851);  // 0059584C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00595851 mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 00595853 add eax, 0x14
    c.eax = R32(c.eax);  // 00595856 mov eax, [eax]
    Push(c, c.eax);  // 00595858 push eax
    CallAt(c, R32(0x922210u), 0x0059585F);  // 00595859 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0059585F add esp, 0x04
loc_00595862:
    Push(c, 0x41700000u);  // 00595862 push 0x41700000
    CallAt(c, 0x0011E4F0, 0x0059586C);  // 00595867 call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 0059586C mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 00595871 add esp, 0x04
    if (c.eax != 0) {  // 00595876 jz 0x0059587D
        c.eax = c.eax + 0x4u;  // 00595878 add eax, 0x04
        goto loc_0059587F;  // 0059587B jmp 0x0059587F
    }
    c.eax = 0u;  // 0059587D xor eax, eax
loc_0059587F:
    c.edx = R32(c.eax);  // 0059587F mov edx, [eax]
    Push(c, c.ecx);  // 00595881 push ecx
    c.ecx = c.esp;  // 00595882 mov ecx, esp
    Push(c, 0x595760u);  // 00595884 push 0x595760
    Push(c, 0x0u);  // 00595889 push 0x00
    Push(c, 0x0u);  // 0059588B push 0x00
    Push(c, 0x0u);  // 0059588D push 0x00
    Push(c, 0x0u);  // 0059588F push 0x00
    W32(c.ecx, c.edx);  // 00595891 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x00595898);  // 00595893 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00595898 add esp, 0x18
loc_0059589B:
    c.esi = Pop(c);  // 0059589B pop esi
    c.ecx = Pop(c);  // 0059589C pop ecx
    return Ret(c);  // 0059589D ret
}

// BroLvl_libeator_Wait_RandomInt (0059A2D0): calls Scr_Wait, the script interface's Scr_RandomInt, DynArray_Resize, BroLvl_liberator_PlayDialogArray, DynArray_Resize, BroLvl_liberator_PlayDialogArray, DynArray_Resize, BroLvl_liberator_PlayDialogArray, DynArray_Resize, BroLvl_liberator_PlayDialogArray
void BroLvl_libeator_Wait_RandomInt(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0059A2D0 push ebx
    Push(c, c.esi);  // 0059A2D1 push esi
    Push(c, c.edi);  // 0059A2D2 push edi
    Push(c, 0x40800000u);  // 0059A2D3 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x0059A2DD);  // 0059A2D8 call 0x0011E4F0
    Push(c, 0x12u);  // 0059A2DD push 0x12
    CallAt(c, R32(0x92222Cu), 0x0059A2E5);  // 0059A2DF call [0x0092222C]
    c.edi = R32(0x921E54u);  // 0059A2E5 mov edi, [0x00921E54]
    c.edi = c.edi + 0xC94u;  // 0059A2EB add edi, 0xC94
    c.esi = c.eax;  // 0059A2F1 mov esi, eax
    c.eax = R32(c.edi + 0x8u);  // 0059A2F3 mov eax, [edi+0x08]
    c.esp = c.esp + 0x8u;  // 0059A2F6 add esp, 0x08
    c.esi = c.esi + 0x15u;  // 0059A2F9 add esi, 0x15
    ua = c.eax;
    c.ebx = 0x4u;  // 0059A2FE mov ebx, 0x04
    if (int32_t(ua) == 0) {  // 0059A303 jnbe 0x0059A30F
        Push(c, c.ebx);  // 0059A305 push ebx
        Push(c, 0x1u);  // 0059A306 push 0x01
        c.ecx = c.edi;  // 0059A308 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0059A30F);  // 0059A30A call 0x00015A90
    }
    c.edi = R32(c.edi);  // 0059A30F mov edi, [edi]
    c.eax = R32(c.edi);  // 0059A311 mov eax, [edi]
    Push(c, c.ecx);  // 0059A313 push ecx
    c.ecx = c.esp;  // 0059A314 mov ecx, esp
    Push(c, c.esi);  // 0059A316 push esi
    Push(c, c.ebx);  // 0059A317 push ebx
    W8(c.ecx, uint8_t(0x1u));  // 0059A318 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 0059A31B push ecx
    c.ecx = c.esp;  // 0059A31C mov ecx, esp
    W32(c.ecx, c.eax);  // 0059A31E mov [ecx], eax
    CallAt(c, 0x00593690, 0x0059A325);  // 0059A320 call 0x00593690
    c.esi = R32(0x921E54u);  // 0059A325 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 0059A32B mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 0059A331 add esi, 0xC94
    c.esp = c.esp + 0x10u;  // 0059A337 add esp, 0x10
    ua = c.eax; ub = 0x3u;
    c.edi = 0xCu;  // 0059A33D mov edi, 0x0C
    c.ebx = 0x4u;  // 0059A342 mov ebx, 0x04
    if (ua <= ub) {  // 0059A347 jnbe 0x0059A353
        Push(c, 0x7u);  // 0059A349 push 0x07
        Push(c, c.ebx);  // 0059A34B push ebx
        c.ecx = c.esi;  // 0059A34C mov ecx, esi
        CallAt(c, 0x00015A90, 0x0059A353);  // 0059A34E call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0059A353 mov esi, [esi]
    Push(c, c.ecx);  // 0059A355 push ecx
    c.eax = c.esp;  // 0059A356 mov eax, esp
    Push(c, c.edi);  // 0059A358 push edi
    c.esi = c.esi + 0xCu;  // 0059A359 add esi, 0x0C
    c.esi = R32(c.esi);  // 0059A35C mov esi, [esi]
    Push(c, c.ebx);  // 0059A35E push ebx
    W8(c.eax, uint8_t(0x1u));  // 0059A35F mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 0059A362 push ecx
    c.eax = c.esp;  // 0059A363 mov eax, esp
    W32(c.eax, c.esi);  // 0059A365 mov [eax], esi
    CallAt(c, 0x00593690, 0x0059A36C);  // 0059A367 call 0x00593690
    c.esi = R32(0x921E54u);  // 0059A36C mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 0059A372 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 0059A378 add esi, 0xC94
    c.esp = c.esp + 0x10u;  // 0059A37E add esp, 0x10
    ua = c.eax; ub = 0x1u;
    c.edi = 0xDu;  // 0059A384 mov edi, 0x0D
    c.ebx = 0x4u;  // 0059A389 mov ebx, 0x04
    if (ua <= ub) {  // 0059A38E jnbe 0x0059A39B
        Push(c, 0x5u);  // 0059A390 push 0x05
        Push(c, 0x2u);  // 0059A392 push 0x02
        c.ecx = c.esi;  // 0059A394 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0059A39B);  // 0059A396 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0059A39B mov esi, [esi]
    Push(c, c.ecx);  // 0059A39D push ecx
    c.eax = c.esp;  // 0059A39E mov eax, esp
    Push(c, c.edi);  // 0059A3A0 push edi
    c.esi = c.esi + 0x4u;  // 0059A3A1 add esi, 0x04
    c.esi = R32(c.esi);  // 0059A3A4 mov esi, [esi]
    Push(c, c.ebx);  // 0059A3A6 push ebx
    W8(c.eax, uint8_t(0x1u));  // 0059A3A7 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 0059A3AA push ecx
    c.eax = c.esp;  // 0059A3AB mov eax, esp
    W32(c.eax, c.esi);  // 0059A3AD mov [eax], esi
    CallAt(c, 0x00593690, 0x0059A3B4);  // 0059A3AF call 0x00593690
    c.esi = R32(0x921E54u);  // 0059A3B4 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 0059A3BA mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 0059A3C0 add esi, 0xC94
    c.esp = c.esp + 0x10u;  // 0059A3C6 add esp, 0x10
    ua = c.eax;
    c.edi = 0xFu;  // 0059A3CB mov edi, 0x0F
    c.ebx = 0x4u;  // 0059A3D0 mov ebx, 0x04
    if (int32_t(ua) == 0) {  // 0059A3D5 jnbe 0x0059A3E1
        Push(c, c.ebx);  // 0059A3D7 push ebx
        Push(c, 0x1u);  // 0059A3D8 push 0x01
        c.ecx = c.esi;  // 0059A3DA mov ecx, esi
        CallAt(c, 0x00015A90, 0x0059A3E1);  // 0059A3DC call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0059A3E1 mov esi, [esi]
    c.eax = R32(c.esi);  // 0059A3E3 mov eax, [esi]
    Push(c, c.ecx);  // 0059A3E5 push ecx
    c.ecx = c.esp;  // 0059A3E6 mov ecx, esp
    Push(c, c.edi);  // 0059A3E8 push edi
    Push(c, c.ebx);  // 0059A3E9 push ebx
    W8(c.ecx, uint8_t(0x1u));  // 0059A3EA mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 0059A3ED push ecx
    c.ecx = c.esp;  // 0059A3EE mov ecx, esp
    W32(c.ecx, c.eax);  // 0059A3F0 mov [ecx], eax
    CallAt(c, 0x00593690, 0x0059A3F7);  // 0059A3F2 call 0x00593690
    c.esp = c.esp + 0x10u;  // 0059A3F7 add esp, 0x10
    c.edi = Pop(c);  // 0059A3FA pop edi
    c.esi = Pop(c);  // 0059A3FB pop esi
    c.ebx = Pop(c);  // 0059A3FC pop ebx
    return Ret(c);  // 0059A3FD ret
}

// BroLvl_libeator_GetTime_GetTurretTarget (0059A760): calls the script interface's GScr_GetTime, the script interface's Scr_GetTurretTarget, the script interface's GScr_GetTime, the script interface's Client_GetButton1, Scr_WaitFrames, the script interface's Scr_GetTurretTarget (2 times), Scr_WaitFrames, the script interface's Scr_GetTurretTarget, DynArray_Resize, BroLvl_liberator_PlayDialogArray, Scr_StartThreadFunctor1
void BroLvl_libeator_GetTime_GetTurretTarget(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0059A760 sub esp, 0x08
    Push(c, c.ebx);  // 0059A763 push ebx
    Push(c, c.esi);  // 0059A764 push esi
    Push(c, c.edi);  // 0059A765 push edi
    SetLow8(c.ebx, 0u);  // 0059A766 xor bl, bl
    CallAt(c, R32(0x9223C4u), 0x0059A76E);  // 0059A768 call [0x009223C4]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0059A76E cvtsi2ss xmm0, eax
    c.eax = R32(0x921E54u);  // 0059A772 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xBA4u);  // 0059A777 mov eax, [eax+0xBA4]
    Push(c, c.eax);  // 0059A77D push eax
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0059A77E movss [esp+0x14], xmm0
    CallAt(c, R32(0x922588u), 0x0059A78A);  // 0059A784 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 0059A78A mov ecx, [0x00921E68]
    c.esp = c.esp + 0x4u;  // 0059A790 add esp, 0x04
    if (c.eax != c.ecx) goto loc_0059A80D;  // 0059A795 jnz 0x0059A80D
loc_0059A797:
    CallAt(c, R32(0x9223C4u), 0x0059A79D);  // 0059A797 call [0x009223C4]
    ua = c.eax; ub = R32(0x922EC0u);
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0059A7A3 cvtsi2ss xmm0, eax
    if (ua == ub) {  // 0059A7A7 jnz 0x0059A7B1
        LoadSS(c, 0, R32(0x922EACu));  // 0059A7A9 movss xmm0, dword ptr [0x00922EAC]
    }
    c.ecx = R32(0x921E68u);  // 0059A7B1 mov ecx, [0x00921E68]
    Push(c, c.ecx);  // 0059A7B7 push ecx
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0059A7B8 movss [esp+0x10], xmm0
    CallAt(c, R32(0x922808u), 0x0059A7C4);  // 0059A7BE call [0x00922808]
    c.esp = c.esp + 0x4u;  // 0059A7C4 add esp, 0x04
    if (c.eax != 0) {  // 0059A7C9 jz 0x0059A7CD
        SetLow8(c.ebx, 0x1u);  // 0059A7CB mov bl, 0x01
    }
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0059A7CD movss xmm0, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x10u);  // 0059A7D3 subss xmm0, [esp+0x10]
    if (c.xmm[0].f[0] > F(0x807528u)) {  // 0059A7E0 jbe 0x0059A7E6
        if ((c.ebx & 0xFF) == 0) goto loc_0059A859;  // 0059A7E4 jz 0x0059A859
    }
    Push(c, 0x0u);  // 0059A7E6 push 0x00
    CallAt(c, 0x0011E540, 0x0059A7ED);  // 0059A7E8 call 0x0011E540
    c.edx = R32(0x921E54u);  // 0059A7ED mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xBA4u);  // 0059A7F3 mov eax, [edx+0xBA4]
    Push(c, c.eax);  // 0059A7F9 push eax
    CallAt(c, R32(0x922588u), 0x0059A800);  // 0059A7FA call [0x00922588]
    c.ecx = R32(0x921E68u);  // 0059A800 mov ecx, [0x00921E68]
    c.esp = c.esp + 0x8u;  // 0059A806 add esp, 0x08
    if (c.eax == c.ecx) goto loc_0059A797;  // 0059A80B jz 0x0059A797
loc_0059A80D:
    c.ecx = R32(0x921E54u);  // 0059A80D mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xBA4u);  // 0059A813 mov eax, [ecx+0xBA4]
    Push(c, c.eax);  // 0059A819 push eax
    CallAt(c, R32(0x922588u), 0x0059A820);  // 0059A81A call [0x00922588]
    c.ecx = R32(0x921E68u);  // 0059A820 mov ecx, [0x00921E68]
    c.esp = c.esp + 0x4u;  // 0059A826 add esp, 0x04
    if (c.eax == c.ecx) goto loc_0059A89C;  // 0059A82B jz 0x0059A89C
    c.ecx = c.ecx;  // 0059A82D lea ecx, [ecx]
loc_0059A830:
    Push(c, 0x0u);  // 0059A830 push 0x00
    CallAt(c, 0x0011E540, 0x0059A837);  // 0059A832 call 0x0011E540
    c.edx = R32(0x921E54u);  // 0059A837 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xBA4u);  // 0059A83D mov eax, [edx+0xBA4]
    Push(c, c.eax);  // 0059A843 push eax
    CallAt(c, R32(0x922588u), 0x0059A84A);  // 0059A844 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 0059A84A mov ecx, [0x00921E68]
    c.esp = c.esp + 0x8u;  // 0059A850 add esp, 0x08
    if (c.eax != c.ecx) goto loc_0059A830;  // 0059A855 jnz 0x0059A830
    goto loc_0059A89C;  // 0059A857 jmp 0x0059A89C
loc_0059A859:
    c.esi = R32(0x921E54u);  // 0059A859 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 0059A85F mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 0059A865 add esi, 0xC94
    ua = c.eax;
    c.edi = 0x2Bu;  // 0059A86D mov edi, 0x2B
    c.ebx = 0x4u;  // 0059A872 mov ebx, 0x04
    if (int32_t(ua) == 0) {  // 0059A877 jnbe 0x0059A883
        Push(c, c.ebx);  // 0059A879 push ebx
        Push(c, 0x1u);  // 0059A87A push 0x01
        c.ecx = c.esi;  // 0059A87C mov ecx, esi
        CallAt(c, 0x00015A90, 0x0059A883);  // 0059A87E call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0059A883 mov esi, [esi]
    c.eax = R32(c.esi);  // 0059A885 mov eax, [esi]
    Push(c, c.ecx);  // 0059A887 push ecx
    c.ecx = c.esp;  // 0059A888 mov ecx, esp
    Push(c, c.edi);  // 0059A88A push edi
    Push(c, c.ebx);  // 0059A88B push ebx
    W8(c.ecx, uint8_t(0x1u));  // 0059A88C mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 0059A88F push ecx
    c.ecx = c.esp;  // 0059A890 mov ecx, esp
    W32(c.ecx, c.eax);  // 0059A892 mov [ecx], eax
    CallAt(c, 0x00593690, 0x0059A899);  // 0059A894 call 0x00593690
    c.esp = c.esp + 0x10u;  // 0059A899 add esp, 0x10
loc_0059A89C:
    c.eax = R32(0x921E54u);  // 0059A89C mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0059A8A3 jz 0x0059A8AA
        c.eax = c.eax + 0x4u;  // 0059A8A5 add eax, 0x04
        goto loc_0059A8AC;  // 0059A8A8 jmp 0x0059A8AC
    }
    c.eax = 0u;  // 0059A8AA xor eax, eax
loc_0059A8AC:
    c.eax = R32(c.eax);  // 0059A8AC mov eax, [eax]
    Push(c, c.ecx);  // 0059A8AE push ecx
    c.ecx = c.esp;  // 0059A8AF mov ecx, esp
    Push(c, 0x59A760u);  // 0059A8B1 push 0x59A760
    Push(c, 0x0u);  // 0059A8B6 push 0x00
    Push(c, 0x0u);  // 0059A8B8 push 0x00
    Push(c, 0x0u);  // 0059A8BA push 0x00
    Push(c, 0x0u);  // 0059A8BC push 0x00
    W32(c.ecx, c.eax);  // 0059A8BE mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0059A8C5);  // 0059A8C0 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0059A8C5 add esp, 0x18
    c.edi = Pop(c);  // 0059A8C8 pop edi
    c.esi = Pop(c);  // 0059A8C9 pop esi
    c.ebx = Pop(c);  // 0059A8CA pop ebx
    c.esp = c.esp + 0x8u;  // 0059A8CB add esp, 0x08
    return Ret(c);  // 0059A8CE ret
}

// BroLvl_libeator_EndOn_StartThreadFunctor1 (0059D4F0): calls the script interface's Scr_EndOn (2 times), Scr_StartThreadFunctor1 (2 times), the script interface's Scr_EndOn, Scr_WaitTill, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, Scr_StartThreadFunctor1
void BroLvl_libeator_EndOn_StartThreadFunctor1(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 0059D4F0 sub esp, 0x30
    Push(c, c.esi);  // 0059D4F3 push esi
    c.esi = R32(c.esp + 0x38u);  // 0059D4F4 mov esi, [esp+0x38]
    Push(c, c.edi);  // 0059D4F8 push edi
    Push(c, 0x6730AE8u);  // 0059D4F9 push 0x6730AE8
    Push(c, c.esi);  // 0059D4FE push esi
    CallAt(c, R32(0x922188u), 0x0059D505);  // 0059D4FF call [0x00922188]
    Push(c, 0xABC3C85Au);  // 0059D505 push 0xABC3C85A
    Push(c, c.esi);  // 0059D50A push esi
    CallAt(c, R32(0x922188u), 0x0059D511);  // 0059D50B call [0x00922188]
    c.esp = c.esp + 0xCu;  // 0059D511 add esp, 0x0C
    c.eax = c.esp;  // 0059D514 mov eax, esp
    Push(c, 0x573B00u);  // 0059D516 push 0x573B00
    Push(c, 0x0u);  // 0059D51B push 0x00
    Push(c, 0x0u);  // 0059D51D push 0x00
    Push(c, 0x0u);  // 0059D51F push 0x00
    Push(c, 0x0u);  // 0059D521 push 0x00
    W32(c.eax, c.esi);  // 0059D523 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0059D52A);  // 0059D525 call 0x0011A910
    c.eax = R32(0x921E54u);  // 0059D52A mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 0059D52F add esp, 0x18
    if (c.eax != 0) {  // 0059D534 jz 0x0059D53B
        c.ecx = c.eax + 0x4u;  // 0059D536 lea ecx, [eax+0x04]
        goto loc_0059D53D;  // 0059D539 jmp 0x0059D53D
    }
    c.ecx = 0u;  // 0059D53B xor ecx, ecx
loc_0059D53D:
    Push(c, c.ecx);  // 0059D53D push ecx
    c.ecx = R32(c.ecx);  // 0059D53E mov ecx, [ecx]
    c.eax = c.esp;  // 0059D540 mov eax, esp
    Push(c, 0x599A60u);  // 0059D542 push 0x599A60
    Push(c, 0x0u);  // 0059D547 push 0x00
    Push(c, 0x0u);  // 0059D549 push 0x00
    Push(c, 0x0u);  // 0059D54B push 0x00
    Push(c, 0x0u);  // 0059D54D push 0x00
    W32(c.eax, c.ecx);  // 0059D54F mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0059D556);  // 0059D551 call 0x0011A910
    c.eax = R32(0x921E54u);  // 0059D556 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 0059D55B add esp, 0x18
    if (c.eax != 0) {  // 0059D560 jz 0x0059D567
        c.eax = c.eax + 0x4u;  // 0059D562 add eax, 0x04
        goto loc_0059D569;  // 0059D565 jmp 0x0059D569
    }
    c.eax = 0u;  // 0059D567 xor eax, eax
loc_0059D569:
    c.eax = R32(c.eax);  // 0059D569 mov eax, [eax]
    Push(c, 0x799424BFu);  // 0059D56B push 0x799424BF
    Push(c, c.eax);  // 0059D570 push eax
    CallAt(c, R32(0x922188u), 0x0059D577);  // 0059D571 call [0x00922188]
    c.eax = R32(0x921E54u);  // 0059D577 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 0059D57C add esp, 0x08
    if (c.eax != 0) {  // 0059D581 jz 0x0059D588
        c.ecx = c.eax + 0x4u;  // 0059D583 lea ecx, [eax+0x04]
        goto loc_0059D58A;  // 0059D586 jmp 0x0059D58A
    }
    c.ecx = 0u;  // 0059D588 xor ecx, ecx
loc_0059D58A:
    c.edx = R32(c.ecx);  // 0059D58A mov edx, [ecx]
    c.eax = 0xF123B299u;  // 0059D58C mov eax, 0xF123B299
    Push(c, c.eax);  // 0059D591 push eax
    Push(c, c.ecx);  // 0059D592 push ecx
    c.eax = c.esp;  // 0059D593 mov eax, esp
    W32(c.eax, c.edx);  // 0059D595 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0059D59C);  // 0059D597 call 0x0011E570
    c.edi = R32(0x8C91ACu);  // 0059D59C mov edi, [0x008C91AC]
    c.eax = c.esp + 0x28u;  // 0059D5A2 lea eax, [esp+0x28]
    Push(c, c.esi);  // 0059D5A6 push esi
    Push(c, c.eax);  // 0059D5A7 push eax
    CallAt(c, R32(0x922BA0u), 0x0059D5AE);  // 0059D5A8 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0059D5AE mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 0059D5B0 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 0059D5B4 mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 0059D5B7 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 0059D5BB mov eax, [eax+0x08]
    c.ecx = c.esp + 0x3Cu;  // 0059D5BE lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 0059D5C2 push esi
    Push(c, c.ecx);  // 0059D5C3 push ecx
    W32(c.esp + 0x28u, c.eax);  // 0059D5C4 mov [esp+0x28], eax
    CallAt(c, R32(0x922B20u), 0x0059D5CE);  // 0059D5C8 call [0x00922B20]
    c.edx = R32(c.eax);  // 0059D5CE mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 0059D5D0 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0059D5D4 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 0059D5D7 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 0059D5DB mov edx, [eax+0x08]
    Push(c, c.edi);  // 0059D5DE push edi
    c.eax = c.esp + 0x24u;  // 0059D5DF lea eax, [esp+0x24]
    Push(c, c.eax);  // 0059D5E3 push eax
    c.ecx = c.esp + 0x34u;  // 0059D5E4 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0059D5E8 push ecx
    Push(c, 0x4C6BAA83u);  // 0059D5E9 push 0x4C6BAA83
    Push(c, c.esi);  // 0059D5EE push esi
    W32(c.esp + 0x48u, c.edx);  // 0059D5EF mov [esp+0x48], edx
    CallAt(c, R32(0x9224C0u), 0x0059D5F9);  // 0059D5F3 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0059D5F9 add esp, 0x2C
    c.eax = 0x4C6BAA83u;  // 0059D5FC mov eax, 0x4C6BAA83
    Push(c, c.eax);  // 0059D601 push eax
    Push(c, c.ecx);  // 0059D602 push ecx
    c.eax = c.esp;  // 0059D603 mov eax, esp
    W32(c.eax, c.esi);  // 0059D605 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0059D60C);  // 0059D607 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 0059D60C add esp, 0x04
    c.eax = c.esp;  // 0059D60F mov eax, esp
    Push(c, 0x56A510u);  // 0059D611 push 0x56A510
    Push(c, 0x0u);  // 0059D616 push 0x00
    Push(c, 0x0u);  // 0059D618 push 0x00
    Push(c, 0x0u);  // 0059D61A push 0x00
    Push(c, 0x0u);  // 0059D61C push 0x00
    W32(c.eax, c.esi);  // 0059D61E mov [eax], esi
    CallAt(c, 0x0011A910, 0x0059D625);  // 0059D620 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0059D625 add esp, 0x18
    c.edi = Pop(c);  // 0059D628 pop edi
    c.esi = Pop(c);  // 0059D629 pop esi
    c.esp = c.esp + 0x30u;  // 0059D62A add esp, 0x30
    return Ret(c);  // 0059D62D ret
}

// BroLvl_libeator_Unlink_ScrIface_Alloc_Bomb_Not_Ready (005B1870): calls the script interface's GScr_Unlink, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitFrames, the script interface's Client_GetButton1, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_PlaySound ("Bomb_Not_Ready"), Scr_Wait; sets to 1 the byte +0xC41 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_libeator_Unlink_ScrIface_Alloc_Bomb_Not_Ready(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005B1870 push 0xFFFFFFFF
    Push(c, 0x34DE9Du);  // 005B1872 push 0x34DE9D
    c.eax = R32(c.fs_base);  // 005B1877 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005B187D push eax
    W32(c.fs_base, c.esp);  // 005B187E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005B1885 push ecx
    c.eax = R32(0x921E54u);  // 005B1886 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA20u);  // 005B188B mov eax, [eax+0xA20]
    Push(c, c.eax);  // 005B1891 push eax
    CallAt(c, R32(0x92250Cu), 0x005B1898);  // 005B1892 call [0x0092250C]
    c.ecx = R32(0x921E54u);  // 005B1898 mov ecx, [0x00921E54]
    W8(c.ecx + 0xC41u, uint8_t(0x1u));  // 005B189E mov byte ptr [ecx+0xC41], 0x01
    c.eax = R32(0x921E54u);  // 005B18A5 mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005B18AA add esp, 0x04
    if (c.eax != 0) {  // 005B18AF jz 0x005B18B6
        c.eax = c.eax + 0x4u;  // 005B18B1 add eax, 0x04
        goto loc_005B18B8;  // 005B18B4 jmp 0x005B18B8
    }
    c.eax = 0u;  // 005B18B6 xor eax, eax
loc_005B18B8:
    Push(c, c.esi);  // 005B18B8 push esi
    c.esi = R32(c.eax);  // 005B18B9 mov esi, [eax]
    Push(c, 0xCu);  // 005B18BB push 0x0C
    CallAt(c, R32(0x922928u), 0x005B18C3);  // 005B18BD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B18C3 add esp, 0x04
    if (c.eax != 0) {  // 005B18C8 jz 0x005B18DC
        W32(c.eax, 0x7F5BA0u);  // 005B18CA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57A740u);  // 005B18D0 mov dword ptr [eax+0x04], 0x57A740
        W32(c.eax + 0x8u, c.esi);  // 005B18D7 mov [eax+0x08], esi
        goto loc_005B18DE;  // 005B18DA jmp 0x005B18DE
    }
    c.eax = 0u;  // 005B18DC xor eax, eax
loc_005B18DE:
    Push(c, 0x0u);  // 005B18DE push 0x00
    Push(c, c.eax);  // 005B18E0 push eax
    Push(c, c.esi);  // 005B18E1 push esi
    Push(c, 0x0u);  // 005B18E2 push 0x00
    Push(c, 0x0u);  // 005B18E4 push 0x00
    Push(c, 0x0u);  // 005B18E6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B18EE);  // 005B18E8 call [0x0092216C]
    c.edx = R32(0x921E54u);  // 005B18EE mov edx, [0x00921E54]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0xC41u)));  // 005B18F4 mov al, byte ptr [edx+0xC41]
    c.esp = c.esp + 0x18u;  // 005B18FA add esp, 0x18
    if ((c.eax & 0xFF) == 0) goto loc_005B19E3;  // 005B18FF jz 0x005B19E3
loc_005B1905:
    Push(c, 0x0u);  // 005B1905 push 0x00
    CallAt(c, 0x0011E540, 0x005B190C);  // 005B1907 call 0x0011E540
    c.eax = R32(0x921E68u);  // 005B190C mov eax, [0x00921E68]
    Push(c, c.eax);  // 005B1911 push eax
    CallAt(c, R32(0x922808u), 0x005B1918);  // 005B1912 call [0x00922808]
    c.esp = c.esp + 0x8u;  // 005B1918 add esp, 0x08
    if (c.eax == 0) goto loc_005B19D0;  // 005B191D jz 0x005B19D0
    c.eax = R32(0x921E54u);  // 005B1923 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xA14u)));  // 005B1928 mov cl, byte ptr [eax+0xA14]
    if ((c.ecx & 0xFF) == 0) goto loc_005B1981;  // 005B1930 jz 0x005B1981
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8A4u)));  // 005B1932 mov cl, byte ptr [eax+0x8A4]
    if ((c.ecx & 0xFF) == 0) goto loc_005B1981;  // 005B193A jz 0x005B1981
    c.esi = R32(c.eax + 0x4u);  // 005B193C mov esi, [eax+0x04]
    Push(c, 0xCu);  // 005B193F push 0x0C
    CallAt(c, R32(0x922928u), 0x005B1947);  // 005B1941 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B1947 add esp, 0x04
    if (c.eax != 0) {  // 005B194C jz 0x005B1960
        W32(c.eax, 0x7F5BA0u);  // 005B194E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5B0840u);  // 005B1954 mov dword ptr [eax+0x04], 0x5B0840
        W32(c.eax + 0x8u, c.esi);  // 005B195B mov [eax+0x08], esi
        goto loc_005B1962;  // 005B195E jmp 0x005B1962
    }
    c.eax = 0u;  // 005B1960 xor eax, eax
loc_005B1962:
    Push(c, 0x0u);  // 005B1962 push 0x00
    Push(c, c.eax);  // 005B1964 push eax
    Push(c, c.esi);  // 005B1965 push esi
    Push(c, 0x0u);  // 005B1966 push 0x00
    Push(c, 0x0u);  // 005B1968 push 0x00
    Push(c, 0x0u);  // 005B196A push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B1972);  // 005B196C call [0x0092216C]
    Push(c, 0x3E19999Au);  // 005B1972 push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x005B197C);  // 005B1977 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 005B197C add esp, 0x1C
    goto loc_005B19D0;  // 005B197F jmp 0x005B19D0
loc_005B1981:
    Push(c, 0x80830Cu);  // 005B1981 push 0x80830C
    c.ecx = c.esp + 0x8u;  // 005B1986 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005B198F);  // 005B198A call 0x0011EB50
    c.edx = R32(0x921E68u);  // 005B198F mov edx, [0x00921E68]
    Push(c, 0x0u);  // 005B1995 push 0x00
    Push(c, 0x0u);  // 005B1997 push 0x00
    Push(c, 0x0u);  // 005B1999 push 0x00
    c.ecx = c.esp + 0x10u;  // 005B199B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005B199F push ecx
    Push(c, c.edx);  // 005B19A0 push edx
    W32(c.esp + 0x24u, 0x0u);  // 005B19A1 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221DCu), 0x005B19AF);  // 005B19A9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005B19AF add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005B19B2 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005B19B6 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B19C3);  // 005B19BE call 0x0011D640
    Push(c, 0x3E19999Au);  // 005B19C3 push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x005B19CD);  // 005B19C8 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B19CD add esp, 0x04
loc_005B19D0:
    c.eax = R32(0x921E54u);  // 005B19D0 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xC41u)));  // 005B19D5 mov cl, byte ptr [eax+0xC41]
    if ((c.ecx & 0xFF) != 0) goto loc_005B1905;  // 005B19DD jnz 0x005B1905
loc_005B19E3:
    c.ecx = R32(c.esp + 0x8u);  // 005B19E3 mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 005B19E7 pop esi
    W32(c.fs_base, c.ecx);  // 005B19E8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005B19EF add esp, 0x10
    return Ret(c);  // 005B19F2 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00567C70) { decomp::BroLvl_libeator_Spawn_PlaySound_script_origin(ctx); }
DECOMP_FUNC(0056E500) { decomp::BroLvl_libeator_GetOrigin_MoveTo(ctx); }
DECOMP_FUNC(00572F90) { decomp::BroLvl_libeator_Default_EF6522F9_Default_EEAD8089(ctx); }
DECOMP_FUNC(00575530) { decomp::BroLvl_libeator_GetTurretTarget_WaitFrames_You_failed_to_follow_orders(ctx); }
DECOMP_FUNC(0057F000) { decomp::BroLvl_libeator_GetEntArray_WaitTill_hide_nav(ctx); }
DECOMP_FUNC(00582480) { decomp::BroLvl_libeator_EndOn_WaitTill(ctx); }
DECOMP_FUNC(00595760) { decomp::BroLvl_libeator_WaitTillOutputEnt_LIBEATOR_5B4DA0_GetTime(ctx); }
DECOMP_FUNC(0059A2D0) { decomp::BroLvl_libeator_Wait_RandomInt(ctx); }
DECOMP_FUNC(0059A760) { decomp::BroLvl_libeator_GetTime_GetTurretTarget(ctx); }
DECOMP_FUNC(0059D4F0) { decomp::BroLvl_libeator_EndOn_StartThreadFunctor1(ctx); }
DECOMP_FUNC(005B1870) { decomp::BroLvl_libeator_Unlink_ScrIface_Alloc_Bomb_Not_Ready(ctx); }
