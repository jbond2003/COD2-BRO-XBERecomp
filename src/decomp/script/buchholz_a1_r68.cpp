// script / BUCHHOLZ mission section, agent 1 round 68: buchholz functions whose code is the same, instruction for
// instruction, as a mission script function already decompiled (only the addresses differ: the section's own
// callees, globals, keys and return addresses), generated from that function's body with every address moved
// to the copy's own and checked against the copy's listing line by line.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_buchholz_Ev2Barn1 (00784F10): calls Scr_StartThread_ent_str_f_KASSPASS ("ev2_node_path_1a"), Scr_StartThread_ent_str_f_KASSPASS ("ev2_node_path_1b"), Scr_StartThread_ent_str_f_KASSPASS ("ev2_node_path_1c"), BroLvl_buchholz_GetEntArrayCall_1 ("ev2_barn1_door_right"), BroLvl_buchholz_GetEntArrayCall_1 ("ev2_barn1_door_left"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, PtrVector_Assign_PROLOGUE_45C270 ("ev2_barn1_clear"), BroLvl_buchholz_BarnDoorsOpen; threads of BroLvl_buchholz_Ev2Group1; in an SEH frame, its script strings released (the same code as BroLvl_buchholz_Ev2Barn1, 0x00782CA0, of BUCHHOLZ)
void BroLvl_buchholz_Ev2Barn1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00784F10 push 0xFFFFFFFF
    Push(c, 0x369303u);  // 00784F12 push 0x369303
    c.eax = R32(c.fs_base);  // 00784F17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00784F1D push eax
    W32(c.fs_base, c.esp);  // 00784F1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00784F25 sub esp, 0x10
    Push(c, c.ebx);  // 00784F28 push ebx
    Push(c, c.esi);  // 00784F29 push esi
    Push(c, c.edi);  // 00784F2A push edi
    Push(c, 0x821E80u);  // 00784F2B push 0x821E80
    c.ecx = c.esp + 0x14u;  // 00784F30 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00784F39);  // 00784F34 call 0x0011EB50
    c.edx = R32(0x922078u);  // 00784F39 mov edx, [0x00922078]
    c.ecx = c.esp + 0xFu;  // 00784F3F lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 00784F43 push ecx
    Push(c, c.eax);  // 00784F44 push eax
    Push(c, c.ecx);  // 00784F45 push ecx
    c.ecx = R32(c.edx + 0x868u);  // 00784F46 mov ecx, [edx+0x868]
    c.eax = c.esp;  // 00784F4C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00784F4E mov [esp+0x20], esp
    Push(c, 0x76AF00u);  // 00784F52 push 0x76AF00
    Push(c, 0x0u);  // 00784F57 push 0x00
    Push(c, 0x0u);  // 00784F59 push 0x00
    Push(c, 0x0u);  // 00784F5B push 0x00
    c.ebx = 0x1u;  // 00784F5D mov ebx, 0x01
    Push(c, 0x0u);  // 00784F62 push 0x00
    W32(c.esp + 0x44u, 0x0u);  // 00784F64 mov dword ptr [esp+0x44], 0x00
    W8(c.esp + 0x2Fu, uint8_t((c.ebx & 0xFF)));  // 00784F6C mov byte ptr [esp+0x2F], bl
    W32(c.eax, c.ecx);  // 00784F70 mov [eax], ecx
    CallAt(c, 0x0052CDC0, 0x00784F77);  // 00784F72 call 0x0052CDC0
    c.esi = c.esi | 0xFFFFFFFFu;  // 00784F77 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x20u;  // 00784F7A add esp, 0x20
    c.ecx = c.esp + 0x10u;  // 00784F7D lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 00784F81 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00784F8A);  // 00784F85 call 0x0011D640
    Push(c, 0x821E6Cu);  // 00784F8A push 0x821E6C
    c.ecx = c.esp + 0x14u;  // 00784F8F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00784F98);  // 00784F93 call 0x0011EB50
    c.edx = c.esp + 0xFu;  // 00784F98 lea edx, [esp+0x0F]
    Push(c, c.edx);  // 00784F9C push edx
    Push(c, c.eax);  // 00784F9D push eax
    Push(c, c.ecx);  // 00784F9E push ecx
    c.ecx = R32(0x922078u);  // 00784F9F mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x930u);  // 00784FA5 mov edx, [ecx+0x930]
    c.eax = c.esp;  // 00784FAB mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00784FAD mov [esp+0x20], esp
    Push(c, 0x76AF00u);  // 00784FB1 push 0x76AF00
    Push(c, 0x0u);  // 00784FB6 push 0x00
    Push(c, 0x0u);  // 00784FB8 push 0x00
    Push(c, 0x0u);  // 00784FBA push 0x00
    Push(c, 0x0u);  // 00784FBC push 0x00
    W32(c.esp + 0x44u, c.ebx);  // 00784FBE mov [esp+0x44], ebx
    W8(c.esp + 0x2Fu, uint8_t((c.ebx & 0xFF)));  // 00784FC2 mov byte ptr [esp+0x2F], bl
    W32(c.eax, c.edx);  // 00784FC6 mov [eax], edx
    CallAt(c, 0x0052CDC0, 0x00784FCD);  // 00784FC8 call 0x0052CDC0
    c.esp = c.esp + 0x20u;  // 00784FCD add esp, 0x20
    c.ecx = c.esp + 0x10u;  // 00784FD0 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 00784FD4 mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00784FDD);  // 00784FD8 call 0x0011D640
    Push(c, 0x821E58u);  // 00784FDD push 0x821E58
    c.ecx = c.esp + 0x14u;  // 00784FE2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00784FEB);  // 00784FE6 call 0x0011EB50
    c.edx = R32(0x922078u);  // 00784FEB mov edx, [0x00922078]
    c.ecx = c.esp + 0xFu;  // 00784FF1 lea ecx, [esp+0x0F]
    Push(c, c.ecx);  // 00784FF5 push ecx
    Push(c, c.eax);  // 00784FF6 push eax
    Push(c, c.ecx);  // 00784FF7 push ecx
    c.ecx = R32(c.edx + 0x8D0u);  // 00784FF8 mov ecx, [edx+0x8D0]
    c.eax = c.esp;  // 00784FFE mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00785000 mov [esp+0x20], esp
    Push(c, 0x76AF00u);  // 00785004 push 0x76AF00
    Push(c, 0x0u);  // 00785009 push 0x00
    Push(c, 0x0u);  // 0078500B push 0x00
    Push(c, 0x0u);  // 0078500D push 0x00
    Push(c, 0x0u);  // 0078500F push 0x00
    W32(c.esp + 0x44u, 0x2u);  // 00785011 mov dword ptr [esp+0x44], 0x02
    W8(c.esp + 0x2Fu, uint8_t((c.ebx & 0xFF)));  // 00785019 mov byte ptr [esp+0x2F], bl
    W32(c.eax, c.ecx);  // 0078501D mov [eax], ecx
    CallAt(c, 0x0052CDC0, 0x00785024);  // 0078501F call 0x0052CDC0
    c.esp = c.esp + 0x20u;  // 00785024 add esp, 0x20
    c.ecx = c.esp + 0x10u;  // 00785027 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.esi);  // 0078502B mov [esp+0x24], esi
    CallAt(c, 0x0011D640, 0x00785034);  // 0078502F call 0x0011D640
    Push(c, c.ecx);  // 00785034 push ecx
    c.ecx = c.esp;  // 00785035 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00785037 mov [esp+0x18], esp
    Push(c, 0x821E40u);  // 0078503B push 0x821E40
    CallAt(c, 0x0011EB50, 0x00785045);  // 00785040 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 00785045 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00785049 push edx
    CallAt(c, 0x00764E40, 0x0078504F);  // 0078504A call 0x00764E40
    c.esp = c.esp + 0x4u;  // 0078504F add esp, 0x04
    c.ecx = c.esp;  // 00785052 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00785054 mov [esp+0x14], esp
    Push(c, 0x821E2Cu);  // 00785058 push 0x821E2C
    CallAt(c, 0x0011EB50, 0x00785062);  // 0078505D call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00785062 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00785066 push eax
    CallAt(c, 0x00764E40, 0x0078506C);  // 00785067 call 0x00764E40
    c.eax = R32(0x922078u);  // 0078506C mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 00785071 add esp, 0x08
    if (c.eax != 0) {  // 00785076 jz 0x0078507D
        c.eax = c.eax + 0x4u;  // 00785078 add eax, 0x04
        goto loc_0078507F;  // 0078507B jmp 0x0078507F
    }
    c.eax = 0u;  // 0078507D xor eax, eax
loc_0078507F:
    c.edi = R32(c.eax);  // 0078507F mov edi, [eax]
    Push(c, 0xCu);  // 00785081 push 0x0C
    CallAt(c, R32(0x922928u), 0x00785089);  // 00785083 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00785089 add esp, 0x04
    if (c.eax != 0) {  // 0078508E jz 0x007850A2
        W32(c.eax, 0x7F5BA0u);  // 00785090 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7848B0u);  // 00785096 mov dword ptr [eax+0x04], 0x7848B0
        W32(c.eax + 0x8u, c.edi);  // 0078509D mov [eax+0x08], edi
        goto loc_007850A4;  // 007850A0 jmp 0x007850A4
    }
    c.eax = 0u;  // 007850A2 xor eax, eax
loc_007850A4:
    Push(c, 0x0u);  // 007850A4 push 0x00
    Push(c, c.eax);  // 007850A6 push eax
    Push(c, c.edi);  // 007850A7 push edi
    Push(c, 0x0u);  // 007850A8 push 0x00
    Push(c, 0x0u);  // 007850AA push 0x00
    Push(c, 0x0u);  // 007850AC push 0x00
    CallAt(c, R32(0x92216Cu), 0x007850B4);  // 007850AE call [0x0092216C]
    c.eax = R32(0x922078u);  // 007850B4 mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 007850B9 add esp, 0x18
    if (c.eax != 0) {  // 007850BE jz 0x007850C5
        c.edi = c.eax + 0x4u;  // 007850C0 lea edi, [eax+0x04]
        goto loc_007850C7;  // 007850C3 jmp 0x007850C7
    }
    c.edi = 0u;  // 007850C5 xor edi, edi
loc_007850C7:
    c.edx = R32(c.esp + 0x14u);  // 007850C7 mov edx, [esp+0x14]
    Push(c, c.ecx);  // 007850CB push ecx
    c.ecx = R32(c.esp + 0x14u);  // 007850CC mov ecx, [esp+0x14]
    c.eax = c.esp;  // 007850D0 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007850D2 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 007850D6 push ecx
    W32(c.eax, c.ecx);  // 007850D7 mov [eax], ecx
    W32(c.esp + 0x20u, c.esp);  // 007850D9 mov [esp+0x20], esp
    c.eax = c.esp;  // 007850DD mov eax, esp
    Push(c, c.ecx);  // 007850DF push ecx
    c.ecx = c.esp;  // 007850E0 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 007850E2 mov [esp+0x24], esp
    Push(c, 0x821E1Cu);  // 007850E6 push 0x821E1C
    W32(c.eax, c.edx);  // 007850EB mov [eax], edx
    CallAt(c, 0x0011EB50, 0x007850F2);  // 007850ED call 0x0011EB50
    c.eax = R32(0x922078u);  // 007850F2 mov eax, [0x00922078]
    c.esp = c.esp - 0xCu;  // 007850F7 sub esp, 0x0C
    c.ecx = c.esp;  // 007850FA mov ecx, esp
    c.eax = c.eax + 0x91Cu;  // 007850FC add eax, 0x91C
    W32(c.esp + 0x2Cu, c.esp);  // 00785101 mov [esp+0x2C], esp
    Push(c, c.eax);  // 00785105 push eax
    W32(c.esp + 0x40u, 0x3u);  // 00785106 mov dword ptr [esp+0x40], 0x03
    W32(c.ecx, 0x0u);  // 0078510E mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 00785114 mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 0078511B mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x00785127);  // 00785122 call 0x0045C270
    Push(c, c.ecx);  // 00785127 push ecx
    c.ecx = R32(c.edi);  // 00785128 mov ecx, [edi]
    c.eax = c.esp;  // 0078512A mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0078512C mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 00785130 mov [eax], ecx
    W32(c.esp + 0x40u, c.esi);  // 00785132 mov [esp+0x40], esi
    CallAt(c, 0x00773040, 0x0078513B);  // 00785136 call 0x00773040
    c.ecx = R32(c.esp + 0x38u);  // 0078513B mov ecx, [esp+0x38]
    c.esp = c.esp + 0x1Cu;  // 0078513F add esp, 0x1C
    c.edi = Pop(c);  // 00785142 pop edi
    c.esi = Pop(c);  // 00785143 pop esi
    W32(c.fs_base, c.ecx);  // 00785144 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0078514B pop ebx
    c.esp = c.esp + 0x1Cu;  // 0078514C add esp, 0x1C
    return Ret(c);  // 0078514F ret
}

// BroLvl_buchholz_StartLevelThreads (00785850): calls Scr_StartThreadFunctor1 (the same code as BroLvl_buchholz_StartLevelThreads, 0x00784A20, of BUCHHOLZ)
void BroLvl_buchholz_StartLevelThreads(X86Context& c) {
    c.eax = R32(0x922078u);  // 00785850 mov eax, [0x00922078]
    if (c.eax != 0) {  // 00785857 jz 0x0078585E
        c.ecx = c.eax + 0x4u;  // 00785859 lea ecx, [eax+0x04]
        goto loc_00785860;  // 0078585C jmp 0x00785860
    }
    c.ecx = 0u;  // 0078585E xor ecx, ecx
loc_00785860:
    Push(c, c.ecx);  // 00785860 push ecx
    c.ecx = R32(c.ecx);  // 00785861 mov ecx, [ecx]
    c.eax = c.esp;  // 00785863 mov eax, esp
    Push(c, 0x7851D0u);  // 00785865 push 0x7851D0
    Push(c, 0x0u);  // 0078586A push 0x00
    Push(c, 0x0u);  // 0078586C push 0x00
    Push(c, 0x0u);  // 0078586E push 0x00
    Push(c, 0x0u);  // 00785870 push 0x00
    W32(c.eax, c.ecx);  // 00785872 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00785879);  // 00785874 call 0x0011A910
    c.eax = R32(c.esp + 0x1Cu);  // 00785879 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x18u;  // 0078587D add esp, 0x18
    W32(c.eax, 0x0u);  // 00785880 mov dword ptr [eax], 0x00
    return Ret(c);  // 00785886 ret
}

// BroLvl_buchholz_HashString (0077D260): calls Scr_HashScriptString, 0x77ADA0; in an SEH frame, its script strings released (the same code as BroLvl_buchholz_HashString, 0x0077D1F0, of BUCHHOLZ)
void BroLvl_buchholz_HashString(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0077D260 push 0xFFFFFFFF
    Push(c, 0x368DA8u);  // 0077D262 push 0x368DA8
    c.eax = R32(c.fs_base);  // 0077D267 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077D26D push eax
    W32(c.fs_base, c.esp);  // 0077D26E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0077D275 push ecx
    c.eax = c.esp + 0x14u;  // 0077D276 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0077D27A push eax
    c.ecx = c.esp + 0x4u;  // 0077D27B lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0077D27F push ecx
    W32(c.esp + 0x14u, 0x0u);  // 0077D280 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D8B0, 0x0077D28D);  // 0077D288 call 0x0011D8B0
    c.edx = R32(c.esp + 0x24u);  // 0077D28D mov edx, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 0077D291 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0077D295 push edx
    c.edx = R32(c.eax);  // 0077D296 mov edx, [eax]
    Push(c, c.ecx);  // 0077D298 push ecx
    Push(c, c.edx);  // 0077D299 push edx
    CallAt(c, 0x0077ADA0, 0x0077D29F);  // 0077D29A call 0x0077ADA0
    c.esp = c.esp + 0x14u;  // 0077D29F add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0077D2A2 lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0077D2A6 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077D2B3);  // 0077D2AE call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0077D2B3 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0077D2B7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0077D2BE add esp, 0x10
    return Ret(c);  // 0077D2C1 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00784F10) { decomp::BroLvl_buchholz_Ev2Barn1(ctx); }
DECOMP_FUNC(00785850) { decomp::BroLvl_buchholz_StartLevelThreads(ctx); }
DECOMP_FUNC(0077D260) { decomp::BroLvl_buchholz_HashString(ctx); }
