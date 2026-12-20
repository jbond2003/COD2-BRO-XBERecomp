// script / TROINA mission section, agent 2 round 37: troina level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_troina_SetLod0Characters (006641F0): calls the script interface's GScr_FindZone ("Troina_LOD0_Characters"), the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, the script interface's GScr_SetModel ("c_kellysic1_lod0"), the script interface's GScr_SetModel ("c_brooksic1_lod0"), the script interface's GScr_SetModel ("c_hawksic1_lod0"), the script interface's GScr_SetModel ("c_vicsic1_lod0"); in an SEH frame, its script strings released
void BroLvl_troina_SetLod0Characters(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006641F0 push 0xFFFFFFFF
    Push(c, 0x358C86u);  // 006641F2 push 0x358C86
    c.eax = R32(c.fs_base);  // 006641F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006641FD push eax
    W32(c.fs_base, c.esp);  // 006641FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00664205 sub esp, 0x08
    Push(c, c.esi);  // 00664208 push esi
    Push(c, c.edi);  // 00664209 push edi
    Push(c, 0x8138FCu);  // 0066420A push 0x8138FC
    c.ecx = c.esp + 0xCu;  // 0066420F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00664218);  // 00664213 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00664218 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0066421C push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 0066421D mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x922494u), 0x0066422B);  // 00664225 call [0x00922494]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0066422B or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 0066422E add esp, 0x04
    c.ecx = c.esp + 0x8u;  // 00664231 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00664235 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 00664237 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00664240);  // 0066423B call 0x0011D640
    Push(c, 0x0u);  // 00664240 push 0x00
    Push(c, c.esi);  // 00664242 push esi
    CallAt(c, R32(0x9224A4u), 0x00664249);  // 00664243 call [0x009224A4]
    Push(c, c.esi);  // 00664249 push esi
    CallAt(c, 0x0011E780, 0x0066424F);  // 0066424A call 0x0011E780
    c.esp = c.esp + 0xCu;  // 0066424F add esp, 0x0C
    Push(c, 0x8138E8u);  // 00664252 push 0x8138E8
    c.ecx = c.esp + 0xCu;  // 00664257 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00664260);  // 0066425B call 0x0011EB50
    c.ecx = R32(0x921F4Cu);  // 00664260 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x840u);  // 00664266 mov eax, [ecx+0x840]
    Push(c, c.esi);  // 0066426C push esi
    c.edx = c.esp + 0xCu;  // 0066426D lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00664271 push edx
    Push(c, c.eax);  // 00664272 push eax
    W32(c.esp + 0x24u, 0x1u);  // 00664273 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x922548u), 0x00664281);  // 0066427B call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00664281 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00664284 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 00664288 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00664291);  // 0066428C call 0x0011D640
    Push(c, 0x80F0FCu);  // 00664291 push 0x80F0FC
    c.ecx = c.esp + 0xCu;  // 00664296 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0066429F);  // 0066429A call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 0066429F mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x854u);  // 006642A4 mov eax, [eax+0x854]
    Push(c, c.esi);  // 006642AA push esi
    c.ecx = c.esp + 0xCu;  // 006642AB lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006642AF push ecx
    Push(c, c.eax);  // 006642B0 push eax
    W32(c.esp + 0x24u, 0x2u);  // 006642B1 mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x922548u), 0x006642BF);  // 006642B9 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006642BF add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 006642C2 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 006642C6 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x006642CF);  // 006642CA call 0x0011D640
    Push(c, 0x80F110u);  // 006642CF push 0x80F110
    c.ecx = c.esp + 0xCu;  // 006642D4 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006642DD);  // 006642D8 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 006642DD mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 006642E3 mov eax, [edx+0x8E8]
    Push(c, c.esi);  // 006642E9 push esi
    c.ecx = c.esp + 0xCu;  // 006642EA lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006642EE push ecx
    Push(c, c.eax);  // 006642EF push eax
    W32(c.esp + 0x24u, 0x3u);  // 006642F0 mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x922548u), 0x006642FE);  // 006642F8 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006642FE add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00664301 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 00664305 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0066430E);  // 00664309 call 0x0011D640
    Push(c, 0x80F0ECu);  // 0066430E push 0x80F0EC
    c.ecx = c.esp + 0x10u;  // 00664313 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0066431C);  // 00664317 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0066431C mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x898u);  // 00664322 mov eax, [edx+0x898]
    Push(c, c.esi);  // 00664328 push esi
    c.ecx = c.esp + 0x10u;  // 00664329 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0066432D push ecx
    W32(c.esp + 0x20u, 0x4u);  // 0066432E mov dword ptr [esp+0x20], 0x04
    Push(c, c.eax);  // 00664336 push eax
    CallAt(c, R32(0x922548u), 0x0066433D);  // 00664337 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0066433D add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00664340 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.edi);  // 00664344 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0066434D);  // 00664348 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0066434D mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00664351 pop edi
    c.esi = Pop(c);  // 00664352 pop esi
    W32(c.fs_base, c.ecx);  // 00664353 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0066435A add esp, 0x14
    return Ret(c);  // 0066435D ret
}

// BroLvl_troina_Event4Rubble (00666DE0): calls Scr_WaitOnObject, the script interface's GScr_GetEntArray ("rubble_start"), the script interface's GScr_GetEntArray ("rubble_end"), the script interface's GScr_GetEntArray ("event4_rubble"), the script interface's GScr_LinkTo, the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo; in an SEH frame, its script strings released
void BroLvl_troina_Event4Rubble(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00666DE0 push 0xFFFFFFFF
    Push(c, 0x358F46u);  // 00666DE2 push 0x358F46
    c.eax = R32(c.fs_base);  // 00666DE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00666DED push eax
    W32(c.fs_base, c.esp);  // 00666DEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00666DF5 sub esp, 0x1C
    c.eax = R32(0x921F4Cu);  // 00666DF8 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x90Cu);  // 00666DFD mov ecx, [eax+0x90C]
    Push(c, c.ebx);  // 00666E03 push ebx
    Push(c, c.esi);  // 00666E04 push esi
    Push(c, c.edi);  // 00666E05 push edi
    Push(c, c.ecx);  // 00666E06 push ecx
    CallAt(c, 0x0011E780, 0x00666E0C);  // 00666E07 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 00666E0C add esp, 0x04
    Push(c, 0x813BB0u);  // 00666E0F push 0x813BB0
    c.ecx = c.esp + 0x10u;  // 00666E14 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00666E1D);  // 00666E18 call 0x0011EB50
    Push(c, 0x0u);  // 00666E1D push 0x00
    Push(c, 0x0u);  // 00666E1F push 0x00
    Push(c, 0x0u);  // 00666E21 push 0x00
    c.edx = c.esp + 0x18u;  // 00666E23 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00666E27 push 0xD786B4C
    Push(c, c.edx);  // 00666E2C push edx
    W32(c.esp + 0x44u, 0x0u);  // 00666E2D mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x9221C4u), 0x00666E3B);  // 00666E35 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00666E3B add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00666E3E lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 00666E42 mov esi, eax
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00666E44 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00666E51);  // 00666E4C call 0x0011D640
    Push(c, 0x813BA4u);  // 00666E51 push 0x813BA4
    c.ecx = c.esp + 0x10u;  // 00666E56 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00666E5F);  // 00666E5A call 0x0011EB50
    Push(c, 0x0u);  // 00666E5F push 0x00
    Push(c, 0x0u);  // 00666E61 push 0x00
    Push(c, 0x0u);  // 00666E63 push 0x00
    c.eax = c.esp + 0x18u;  // 00666E65 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00666E69 push 0xD786B4C
    Push(c, c.eax);  // 00666E6E push eax
    W32(c.esp + 0x44u, 0x1u);  // 00666E6F mov dword ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9221C4u), 0x00666E7D);  // 00666E77 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00666E7D add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00666E80 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00666E84 mov edi, eax
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00666E86 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00666E93);  // 00666E8E call 0x0011D640
    Push(c, 0x813B94u);  // 00666E93 push 0x813B94
    c.ecx = c.esp + 0x10u;  // 00666E98 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00666EA1);  // 00666E9C call 0x0011EB50
    Push(c, 0x0u);  // 00666EA1 push 0x00
    Push(c, 0x0u);  // 00666EA3 push 0x00
    Push(c, 0x0u);  // 00666EA5 push 0x00
    c.ecx = c.esp + 0x18u;  // 00666EA7 lea ecx, [esp+0x18]
    Push(c, 0x2D36ED4Eu);  // 00666EAB push 0x2D36ED4E
    Push(c, c.ecx);  // 00666EB0 push ecx
    W32(c.esp + 0x44u, 0x2u);  // 00666EB1 mov dword ptr [esp+0x44], 0x02
    CallAt(c, R32(0x9221C4u), 0x00666EBF);  // 00666EB9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00666EBF add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00666EC2 lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 00666EC6 mov ebx, eax
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00666EC8 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00666ED5);  // 00666ED0 call 0x0011D640
    Push(c, c.esi);  // 00666ED5 push esi
    Push(c, c.ebx);  // 00666ED6 push ebx
    CallAt(c, R32(0x9224FCu), 0x00666EDD);  // 00666ED7 call [0x009224FC]
    c.edx = c.esp + 0x24u;  // 00666EDD lea edx, [esp+0x24]
    Push(c, c.edi);  // 00666EE1 push edi
    Push(c, c.edx);  // 00666EE2 push edx
    CallAt(c, R32(0x922B20u), 0x00666EE9);  // 00666EE3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00666EE9 mov ecx, [eax]
    Push(c, 0x0u);  // 00666EEB push 0x00
    W32(c.esp + 0x24u, c.ecx);  // 00666EED mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00666EF1 mov edx, [eax+0x04]
    Push(c, 0x0u);  // 00666EF4 push 0x00
    Push(c, 0x3DCCCCCDu);  // 00666EF6 push 0x3DCCCCCD
    c.ecx = c.esp + 0x2Cu;  // 00666EFB lea ecx, [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 00666EFF mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 00666F03 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00666F06 push ecx
    Push(c, c.esi);  // 00666F07 push esi
    W32(c.esp + 0x3Cu, c.eax);  // 00666F08 mov [esp+0x3C], eax
    CallAt(c, R32(0x922794u), 0x00666F12);  // 00666F0C call [0x00922794]
    c.esp = c.esp + 0x24u;  // 00666F12 add esp, 0x24
    c.edi = Pop(c);  // 00666F15 pop edi
    c.ecx = R32(c.esp + 0x24u);  // 00666F16 mov ecx, [esp+0x24]
    c.esi = Pop(c);  // 00666F1A pop esi
    c.ebx = Pop(c);  // 00666F1B pop ebx
    W32(c.fs_base, c.ecx);  // 00666F1C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00666F23 add esp, 0x28
    return Ret(c);  // 00666F26 ret
}

// BroLvl_troina_GetOrigin_AnimScriptedNoNotify (00667FB0): calls the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's Scr_RandomIntRange, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill
void BroLvl_troina_GetOrigin_AnimScriptedNoNotify(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x34u;  // 00667FB0 sub esp, 0x34
    c.eax = R32(c.esp + 0x3Cu);  // 00667FB3 mov eax, [esp+0x3C]
    Push(c, c.ebx);  // 00667FB7 push ebx
    Push(c, c.ebp);  // 00667FB8 push ebp
    Push(c, c.esi);  // 00667FB9 push esi
    Push(c, c.edi);  // 00667FBA push edi
    c.edi = 0u;  // 00667FBB xor edi, edi
    c.ebx = 0u;  // 00667FBD xor ebx, ebx
    ua = c.eax; ub = c.edi;
    c.eax = c.eax - c.edi;  // 00667FBF sub eax, edi
    W32(c.esp + 0x10u, c.edi);  // 00667FC1 mov [esp+0x10], edi
    if (ua != ub) {  // 00667FC5 jz 0x00667FDB
        c.eax = c.eax - 1u;  // 00667FC7 dec eax
        if (c.eax != 0) goto loc_00667FEB;  // 00667FC8 jnz 0x00667FEB
        c.eax = R32(0x8CA63Cu);  // 00667FCA mov eax, [0x008CA63C]
        c.ebx = R32(0x8CA648u);  // 00667FCF mov ebx, [0x008CA648]
        W32(c.esp + 0x10u, c.eax);  // 00667FD5 mov [esp+0x10], eax
        goto loc_00667FEB;  // 00667FD9 jmp 0x00667FEB
    }
    c.ecx = R32(0x8CA63Cu);  // 00667FDB mov ecx, [0x008CA63C]
    c.ebx = R32(0x8CA654u);  // 00667FE1 mov ebx, [0x008CA654]
    W32(c.esp + 0x10u, c.ecx);  // 00667FE7 mov [esp+0x10], ecx
loc_00667FEB:
    c.esi = R32(c.esp + 0x48u);  // 00667FEB mov esi, [esp+0x48]
    c.ebp = 0xD8F46512u;  // 00667FEF mov ebp, 0xD8F46512
loc_00667FF4:
    c.edx = c.esp + 0x20u;  // 00667FF4 lea edx, [esp+0x20]
    Push(c, c.esi);  // 00667FF8 push esi
    Push(c, c.edx);  // 00667FF9 push edx
    CallAt(c, R32(0x922B20u), 0x00668000);  // 00667FFA call [0x00922B20]
    c.ecx = R32(c.eax);  // 00668000 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 00668002 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00668006 mov edx, [eax+0x04]
    Push(c, c.ebx);  // 00668009 push ebx
    W32(c.esp + 0x24u, c.edx);  // 0066800A mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 0066800E mov eax, [eax+0x08]
    c.ecx = c.esp + 0x5Cu;  // 00668011 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00668015 push ecx
    c.edx = c.esp + 0x24u;  // 00668016 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0066801A push edx
    Push(c, 0xD8F46512u);  // 0066801B push 0xD8F46512
    Push(c, c.esi);  // 00668020 push esi
    W32(c.esp + 0x38u, c.eax);  // 00668021 mov [esp+0x38], eax
    CallAt(c, R32(0x9224C0u), 0x0066802B);  // 00668025 call [0x009224C0]
    c.esp = c.esp + 0x1Cu;  // 0066802B add esp, 0x1C
    Push(c, c.ebp);  // 0066802E push ebp
    Push(c, c.ecx);  // 0066802F push ecx
    c.eax = c.esp;  // 00668030 mov eax, esp
    W32(c.eax, c.esi);  // 00668032 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00668039);  // 00668034 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00668039 add esp, 0x08
    c.edi = c.edi + 1u;  // 0066803C inc edi
    c.eax = 0u;  // 0066803D xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0xBu)) ? 1u : 0u);  // 00668042 setl al
    if (c.eax != 0) goto loc_00667FF4;  // 00668047 jnz 0x00667FF4
    c.edi = 0xD8F46512u;  // 00668049 mov edi, 0xD8F46512
    c.edi = c.edi;  // 0066804E mov edi, edi
loc_00668050:
    Push(c, 0x9u);  // 00668050 push 0x09
    Push(c, 0x0u);  // 00668052 push 0x00
    CallAt(c, R32(0x922234u), 0x0066805A);  // 00668054 call [0x00922234]
    c.esp = c.esp + 0x8u;  // 0066805A add esp, 0x08
    if (int32_t(c.eax) < 0) goto loc_0066806F;  // 0066805F jl 0x0066806F
    if (int32_t(c.eax) > int32_t(0x9u)) goto loc_0066806F;  // 00668064 jnle 0x0066806F
    c.eax = R32(0x8CA630u);  // 00668066 mov eax, [0x008CA630]
    W32(c.esp + 0x10u, c.eax);  // 0066806B mov [esp+0x10], eax
loc_0066806F:
    c.ecx = c.esp + 0x2Cu;  // 0066806F lea ecx, [esp+0x2C]
    Push(c, c.esi);  // 00668073 push esi
    Push(c, c.ecx);  // 00668074 push ecx
    CallAt(c, R32(0x922BA0u), 0x0066807B);  // 00668075 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0066807B mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 0066807D mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00668081 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 00668084 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x8u);  // 00668088 mov edx, [eax+0x08]
    c.eax = c.esp + 0x40u;  // 0066808B lea eax, [esp+0x40]
    Push(c, c.esi);  // 0066808F push esi
    Push(c, c.eax);  // 00668090 push eax
    W32(c.esp + 0x2Cu, c.edx);  // 00668091 mov [esp+0x2C], edx
    CallAt(c, R32(0x922B20u), 0x0066809B);  // 00668095 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0066809B mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 0066809D mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 006680A1 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x20u);  // 006680A4 mov ecx, [esp+0x20]
    W32(c.esp + 0x34u, c.edx);  // 006680A8 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 006680AC mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006680AF push ecx
    c.edx = c.esp + 0x28u;  // 006680B0 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006680B4 push edx
    W32(c.esp + 0x40u, c.eax);  // 006680B5 mov [esp+0x40], eax
    c.eax = c.esp + 0x38u;  // 006680B9 lea eax, [esp+0x38]
    Push(c, c.eax);  // 006680BD push eax
    Push(c, 0xD8F46512u);  // 006680BE push 0xD8F46512
    Push(c, c.esi);  // 006680C3 push esi
    CallAt(c, R32(0x9224C0u), 0x006680CA);  // 006680C4 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 006680CA add esp, 0x24
    Push(c, c.edi);  // 006680CD push edi
    Push(c, c.ecx);  // 006680CE push ecx
    c.eax = c.esp;  // 006680CF mov eax, esp
    W32(c.eax, c.esi);  // 006680D1 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006680D8);  // 006680D3 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006680D8 add esp, 0x08
    goto loc_00668050;  // 006680DB jmp 0x00668050
}

// BroLvl_troina_WaitTill_Ent_StopScriptedAnim (0066B180): calls Scr_WaitTill, the script interface's Ent_StopScriptedAnim, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, the script interface's GScr_Unlink, BroLvl_troina_SetGoalNodeIfAlive; in an SEH frame, its script strings released
void BroLvl_troina_WaitTill_Ent_StopScriptedAnim(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0066B180 push 0xFFFFFFFF
    Push(c, 0x35930Au);  // 0066B182 push 0x35930A
    c.eax = R32(c.fs_base);  // 0066B187 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066B18D push eax
    W32(c.fs_base, c.esp);  // 0066B18E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0066B195 sub esp, 0x34
    Push(c, c.esi);  // 0066B198 push esi
    Push(c, c.edi);  // 0066B199 push edi
    c.eax = R32(0x921F4Cu);  // 0066B19A mov eax, [0x00921F4C]
    ua = c.eax;
    W32(c.esp + 0x44u, 0x1u);  // 0066B1A1 mov dword ptr [esp+0x44], 0x01
    if (ua != 0) {  // 0066B1A9 jz 0x0066B1B0
        c.ecx = c.eax + 0x4u;  // 0066B1AB lea ecx, [eax+0x04]
        goto loc_0066B1B2;  // 0066B1AE jmp 0x0066B1B2
    }
    c.ecx = 0u;  // 0066B1B0 xor ecx, ecx
loc_0066B1B2:
    c.eax = 0xBD492B57u;  // 0066B1B2 mov eax, 0xBD492B57
    Push(c, c.eax);  // 0066B1B7 push eax
    Push(c, c.ecx);  // 0066B1B8 push ecx
    c.ecx = R32(c.ecx);  // 0066B1B9 mov ecx, [ecx]
    c.eax = c.esp;  // 0066B1BB mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0066B1BD mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0066B1C1 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0066B1C8);  // 0066B1C3 call 0x0011E570
    c.esi = R32(c.esp + 0x58u);  // 0066B1C8 mov esi, [esp+0x58]
    Push(c, c.esi);  // 0066B1CC push esi
    CallAt(c, R32(0x9224C8u), 0x0066B1D3);  // 0066B1CD call [0x009224C8]
    LoadSS(c, 0, R32(0x922EB8u));  // 0066B1D3 movss xmm0, dword ptr [0x00922EB8]
    c.edi = R32(c.esp + 0x58u);  // 0066B1DB mov edi, [esp+0x58]
    c.edx = c.esp + 0x60u;  // 0066B1DF lea edx, [esp+0x60]
    Push(c, c.edx);  // 0066B1E3 push edx
    c.eax = c.esp + 0x1Cu;  // 0066B1E4 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0066B1E8 push eax
    Push(c, c.edi);  // 0066B1E9 push edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0066B1EA movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0066B1F0 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0066B1F6 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x0066B202);  // 0066B1FC call [0x00922620]
    c.ecx = R32(c.esp + 0x24u);  // 0066B202 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 0066B206 mov edx, [esp+0x28]
    LoadSS(c, 0, R32(0x922EB8u));  // 0066B20A movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x2Cu);  // 0066B212 mov eax, [esp+0x2C]
    W32(c.esp + 0x3Cu, c.ecx);  // 0066B216 mov [esp+0x3C], ecx
    c.ecx = c.esp + 0x6Cu;  // 0066B21A lea ecx, [esp+0x6C]
    W32(c.esp + 0x40u, c.edx);  // 0066B21E mov [esp+0x40], edx
    Push(c, c.ecx);  // 0066B222 push ecx
    c.edx = c.esp + 0x34u;  // 0066B223 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0066B227 push edx
    Push(c, c.edi);  // 0066B228 push edi
    W32(c.esp + 0x50u, c.eax);  // 0066B229 mov [esp+0x50], eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0066B22D movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0066B233 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0066B239 movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x0066B245);  // 0066B23F call [0x0092261C]
    c.eax = R32(c.esp + 0x3Cu);  // 0066B245 mov eax, [esp+0x3C]
    c.ecx = R32(c.esp + 0x40u);  // 0066B249 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0066B24D mov edx, [esp+0x44]
    W32(c.esp + 0x54u, c.eax);  // 0066B251 mov [esp+0x54], eax
    c.eax = R32(c.esp + 0x7Cu);  // 0066B255 mov eax, [esp+0x7C]
    Push(c, c.eax);  // 0066B259 push eax
    W32(c.esp + 0x5Cu, c.ecx);  // 0066B25A mov [esp+0x5C], ecx
    c.ecx = c.esp + 0x4Cu;  // 0066B25E lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0066B262 push ecx
    W32(c.esp + 0x64u, c.edx);  // 0066B263 mov [esp+0x64], edx
    c.edx = c.esp + 0x5Cu;  // 0066B267 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0066B26B push edx
    Push(c, 0xD8F46512u);  // 0066B26C push 0xD8F46512
    Push(c, c.esi);  // 0066B271 push esi
    CallAt(c, R32(0x9224C0u), 0x0066B278);  // 0066B272 call [0x009224C0]
    Push(c, c.esi);  // 0066B278 push esi
    CallAt(c, R32(0x92250Cu), 0x0066B27F);  // 0066B279 call [0x0092250C]
    c.eax = R32(c.esp + 0x98u);  // 0066B27F mov eax, [esp+0x98]
    c.esp = c.esp + 0x3Cu;  // 0066B286 add esp, 0x3C
    if (c.eax != 0) {  // 0066B28B jz 0x0066B2B4
        Push(c, c.ecx);  // 0066B28D push ecx
        c.eax = c.esp + 0x60u;  // 0066B28E lea eax, [esp+0x60]
        c.ecx = c.esp;  // 0066B292 mov ecx, esp
        W32(c.esp + 0x5Cu, c.esp);  // 0066B294 mov [esp+0x5C], esp
        Push(c, c.eax);  // 0066B298 push eax
        CallAt(c, 0x0011D5E0, 0x0066B29E);  // 0066B299 call 0x0011D5E0
        Push(c, c.ecx);  // 0066B29E push ecx
        c.eax = c.esp;  // 0066B29F mov eax, esp
        c.ecx = c.esp + 0x60u;  // 0066B2A1 lea ecx, [esp+0x60]
        W32(c.esp + 0x60u, c.esp);  // 0066B2A5 mov [esp+0x60], esp
        Push(c, c.ecx);  // 0066B2A9 push ecx
        W32(c.eax, c.esi);  // 0066B2AA mov [eax], esi
        CallAt(c, 0x00669390, 0x0066B2B1);  // 0066B2AC call 0x00669390
        c.esp = c.esp + 0xCu;  // 0066B2B1 add esp, 0x0C
    }
    c.ecx = c.esp + 0x54u;  // 0066B2B4 lea ecx, [esp+0x54]
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 0066B2B8 mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x0066B2C2);  // 0066B2BD call 0x0011D640
    c.ecx = c.esp + 0x5Cu;  // 0066B2C2 lea ecx, [esp+0x5C]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0066B2C6 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0066B2D3);  // 0066B2CE call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 0066B2D3 mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 0066B2D7 pop edi
    W32(c.fs_base, c.ecx);  // 0066B2D8 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0066B2DF pop esi
    c.esp = c.esp + 0x40u;  // 0066B2E0 add esp, 0x40
    return Ret(c);  // 0066B2E3 ret
}

// BroLvl_troina_WaitTill_Ent_StopScriptedAnim_66D6A0 (0066D6A0): calls Scr_WaitTill, the script interface's Ent_StopScriptedAnim, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, the script interface's GScr_Unlink, BroLvl_troina_SetGoalNodeIfAlive; in an SEH frame, its script strings released (the same code as BroLvl_troina_WaitTill_Ent_StopScriptedAnim, 0x0066B180, of TROINA)
void BroLvl_troina_WaitTill_Ent_StopScriptedAnim_66D6A0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0066D6A0 push 0xFFFFFFFF
    Push(c, 0x359596u);  // 0066D6A2 push 0x359596
    c.eax = R32(c.fs_base);  // 0066D6A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066D6AD push eax
    W32(c.fs_base, c.esp);  // 0066D6AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0066D6B5 sub esp, 0x34
    Push(c, c.esi);  // 0066D6B8 push esi
    Push(c, c.edi);  // 0066D6B9 push edi
    c.eax = R32(0x921F4Cu);  // 0066D6BA mov eax, [0x00921F4C]
    ua = c.eax;
    W32(c.esp + 0x44u, 0x1u);  // 0066D6C1 mov dword ptr [esp+0x44], 0x01
    if (ua != 0) {  // 0066D6C9 jz 0x0066D6D0
        c.ecx = c.eax + 0x4u;  // 0066D6CB lea ecx, [eax+0x04]
        goto loc_0066D6D2;  // 0066D6CE jmp 0x0066D6D2
    }
    c.ecx = 0u;  // 0066D6D0 xor ecx, ecx
loc_0066D6D2:
    c.eax = 0xE4453987u;  // 0066D6D2 mov eax, 0xE4453987
    Push(c, c.eax);  // 0066D6D7 push eax
    Push(c, c.ecx);  // 0066D6D8 push ecx
    c.ecx = R32(c.ecx);  // 0066D6D9 mov ecx, [ecx]
    c.eax = c.esp;  // 0066D6DB mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0066D6DD mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0066D6E1 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0066D6E8);  // 0066D6E3 call 0x0011E570
    c.esi = R32(c.esp + 0x58u);  // 0066D6E8 mov esi, [esp+0x58]
    Push(c, c.esi);  // 0066D6EC push esi
    CallAt(c, R32(0x9224C8u), 0x0066D6F3);  // 0066D6ED call [0x009224C8]
    LoadSS(c, 0, R32(0x922EB8u));  // 0066D6F3 movss xmm0, dword ptr [0x00922EB8]
    c.edi = R32(c.esp + 0x58u);  // 0066D6FB mov edi, [esp+0x58]
    c.edx = c.esp + 0x60u;  // 0066D6FF lea edx, [esp+0x60]
    Push(c, c.edx);  // 0066D703 push edx
    c.eax = c.esp + 0x1Cu;  // 0066D704 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0066D708 push eax
    Push(c, c.edi);  // 0066D709 push edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0066D70A movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0066D710 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0066D716 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x0066D722);  // 0066D71C call [0x00922620]
    c.ecx = R32(c.esp + 0x24u);  // 0066D722 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 0066D726 mov edx, [esp+0x28]
    LoadSS(c, 0, R32(0x922EB8u));  // 0066D72A movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x2Cu);  // 0066D732 mov eax, [esp+0x2C]
    W32(c.esp + 0x3Cu, c.ecx);  // 0066D736 mov [esp+0x3C], ecx
    c.ecx = c.esp + 0x6Cu;  // 0066D73A lea ecx, [esp+0x6C]
    W32(c.esp + 0x40u, c.edx);  // 0066D73E mov [esp+0x40], edx
    Push(c, c.ecx);  // 0066D742 push ecx
    c.edx = c.esp + 0x34u;  // 0066D743 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0066D747 push edx
    Push(c, c.edi);  // 0066D748 push edi
    W32(c.esp + 0x50u, c.eax);  // 0066D749 mov [esp+0x50], eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0066D74D movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0066D753 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0066D759 movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x0066D765);  // 0066D75F call [0x0092261C]
    c.eax = R32(c.esp + 0x3Cu);  // 0066D765 mov eax, [esp+0x3C]
    c.ecx = R32(c.esp + 0x40u);  // 0066D769 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0066D76D mov edx, [esp+0x44]
    W32(c.esp + 0x54u, c.eax);  // 0066D771 mov [esp+0x54], eax
    c.eax = R32(c.esp + 0x7Cu);  // 0066D775 mov eax, [esp+0x7C]
    Push(c, c.eax);  // 0066D779 push eax
    W32(c.esp + 0x5Cu, c.ecx);  // 0066D77A mov [esp+0x5C], ecx
    c.ecx = c.esp + 0x4Cu;  // 0066D77E lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0066D782 push ecx
    W32(c.esp + 0x64u, c.edx);  // 0066D783 mov [esp+0x64], edx
    c.edx = c.esp + 0x5Cu;  // 0066D787 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0066D78B push edx
    Push(c, 0xD8F46512u);  // 0066D78C push 0xD8F46512
    Push(c, c.esi);  // 0066D791 push esi
    CallAt(c, R32(0x9224C0u), 0x0066D798);  // 0066D792 call [0x009224C0]
    Push(c, c.esi);  // 0066D798 push esi
    CallAt(c, R32(0x92250Cu), 0x0066D79F);  // 0066D799 call [0x0092250C]
    c.eax = R32(c.esp + 0x98u);  // 0066D79F mov eax, [esp+0x98]
    c.esp = c.esp + 0x3Cu;  // 0066D7A6 add esp, 0x3C
    if (c.eax != 0) {  // 0066D7AB jz 0x0066D7D4
        Push(c, c.ecx);  // 0066D7AD push ecx
        c.eax = c.esp + 0x60u;  // 0066D7AE lea eax, [esp+0x60]
        c.ecx = c.esp;  // 0066D7B2 mov ecx, esp
        W32(c.esp + 0x5Cu, c.esp);  // 0066D7B4 mov [esp+0x5C], esp
        Push(c, c.eax);  // 0066D7B8 push eax
        CallAt(c, 0x0011D5E0, 0x0066D7BE);  // 0066D7B9 call 0x0011D5E0
        Push(c, c.ecx);  // 0066D7BE push ecx
        c.eax = c.esp;  // 0066D7BF mov eax, esp
        c.ecx = c.esp + 0x60u;  // 0066D7C1 lea ecx, [esp+0x60]
        W32(c.esp + 0x60u, c.esp);  // 0066D7C5 mov [esp+0x60], esp
        Push(c, c.ecx);  // 0066D7C9 push ecx
        W32(c.eax, c.esi);  // 0066D7CA mov [eax], esi
        CallAt(c, 0x00669390, 0x0066D7D1);  // 0066D7CC call 0x00669390
        c.esp = c.esp + 0xCu;  // 0066D7D1 add esp, 0x0C
    }
    c.ecx = c.esp + 0x54u;  // 0066D7D4 lea ecx, [esp+0x54]
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 0066D7D8 mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x0066D7E2);  // 0066D7DD call 0x0011D640
    c.ecx = c.esp + 0x5Cu;  // 0066D7E2 lea ecx, [esp+0x5C]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0066D7E6 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0066D7F3);  // 0066D7EE call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 0066D7F3 mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 0066D7F7 pop edi
    W32(c.fs_base, c.ecx);  // 0066D7F8 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0066D7FF pop esi
    c.esp = c.esp + 0x40u;  // 0066D800 add esp, 0x40
    return Ret(c);  // 0066D803 ret
}

// BroLvl_troina_EndOn_ScrIface_Alloc_flak_fire_explode (00672460): calls the script interface's Scr_EndOn, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("flak_fire_explode"), the script interface's GScr_PlaySound ("bldg_ember"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("TRO_ADDL20_BLO_Whatthe"); in an SEH frame, its script strings released
void BroLvl_troina_EndOn_ScrIface_Alloc_flak_fire_explode(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00672460 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00672466 push 0xFFFFFFFF
    Push(c, 0x359B18u);  // 00672468 push 0x359B18
    Push(c, c.eax);  // 0067246D push eax
    c.eax = R32(0x921F4Cu);  // 0067246E mov eax, [0x00921F4C]
    W32(c.fs_base, c.esp);  // 00672473 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0067247A sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 0067247F push esi
    if (ua != 0) {  // 00672480 jz 0x00672487
        c.eax = c.eax + 0x4u;  // 00672482 add eax, 0x04
        goto loc_00672489;  // 00672485 jmp 0x00672489
    }
    c.eax = 0u;  // 00672487 xor eax, eax
loc_00672489:
    c.eax = R32(c.eax);  // 00672489 mov eax, [eax]
    Push(c, 0xFCC71074u);  // 0067248B push 0xFCC71074
    Push(c, c.eax);  // 00672490 push eax
    CallAt(c, R32(0x922188u), 0x00672497);  // 00672491 call [0x00922188]
    c.eax = R32(0x921F4Cu);  // 00672497 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0067249C add esp, 0x08
    if (c.eax != 0) {  // 006724A1 jz 0x006724A8
        c.eax = c.eax + 0x4u;  // 006724A3 add eax, 0x04
        goto loc_006724AA;  // 006724A6 jmp 0x006724AA
    }
    c.eax = 0u;  // 006724A8 xor eax, eax
loc_006724AA:
    c.esi = R32(c.eax);  // 006724AA mov esi, [eax]
    Push(c, 0xCu);  // 006724AC push 0x0C
    CallAt(c, R32(0x922928u), 0x006724B4);  // 006724AE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006724B4 add esp, 0x04
    if (c.eax != 0) {  // 006724B9 jz 0x006724CD
        W32(c.eax, 0x7F5BA0u);  // 006724BB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6678A0u);  // 006724C1 mov dword ptr [eax+0x04], 0x6678A0
        W32(c.eax + 0x8u, c.esi);  // 006724C8 mov [eax+0x08], esi
        goto loc_006724CF;  // 006724CB jmp 0x006724CF
    }
    c.eax = 0u;  // 006724CD xor eax, eax
loc_006724CF:
    Push(c, 0x0u);  // 006724CF push 0x00
    Push(c, c.eax);  // 006724D1 push eax
    Push(c, c.esi);  // 006724D2 push esi
    Push(c, 0x0u);  // 006724D3 push 0x00
    Push(c, 0x0u);  // 006724D5 push 0x00
    Push(c, 0x0u);  // 006724D7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006724DF);  // 006724D9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006724DF add esp, 0x18
    Push(c, 0x813BD4u);  // 006724E2 push 0x813BD4
    c.ecx = c.esp + 0x8u;  // 006724E7 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006724F0);  // 006724EB call 0x0011EB50
    Push(c, 0x0u);  // 006724F0 push 0x00
    Push(c, 0x0u);  // 006724F2 push 0x00
    Push(c, 0x0u);  // 006724F4 push 0x00
    c.eax = c.esp + 0x10u;  // 006724F6 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 006724FA push 0xD786B4C
    Push(c, c.eax);  // 006724FF push eax
    W32(c.esp + 0x28u, 0x0u);  // 00672500 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x0067250E);  // 00672508 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0067250E add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00672511 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00672515 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00672517 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00672524);  // 0067251F call 0x0011D640
    Push(c, 0x81451Cu);  // 00672524 push 0x81451C
    c.ecx = c.esp + 0x8u;  // 00672529 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00672532);  // 0067252D call 0x0011EB50
    Push(c, 0x0u);  // 00672532 push 0x00
    Push(c, 0x0u);  // 00672534 push 0x00
    Push(c, 0x0u);  // 00672536 push 0x00
    c.ecx = c.esp + 0x10u;  // 00672538 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0067253C push ecx
    Push(c, c.esi);  // 0067253D push esi
    W32(c.esp + 0x28u, 0x1u);  // 0067253E mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221DCu), 0x0067254C);  // 00672546 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0067254C add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0067254F lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00672553 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00672560);  // 0067255B call 0x0011D640
    Push(c, 0x3FC00000u);  // 00672560 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0067256A);  // 00672565 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0067256A add esp, 0x04
    Push(c, 0x814504u);  // 0067256D push 0x814504
    c.ecx = c.esp + 0xCu;  // 00672572 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0067257B);  // 00672576 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0067257B mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x854u);  // 00672581 mov eax, [edx+0x854]
    Push(c, 0x0u);  // 00672587 push 0x00
    Push(c, 0x3A873F32u);  // 00672589 push 0x3A873F32
    c.ecx = c.esp + 0x10u;  // 0067258E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00672592 push ecx
    Push(c, c.eax);  // 00672593 push eax
    W32(c.esp + 0x24u, 0x2u);  // 00672594 mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x92220Cu), 0x006725A2);  // 0067259C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006725A2 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006725A5 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006725A9 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006725B6);  // 006725B1 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 006725B6 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 006725BA mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006725C1 pop esi
    c.esp = c.esp + 0x14u;  // 006725C2 add esp, 0x14
    return Ret(c);  // 006725C5 ret
}

// BroLvl_troina_DynArray_Resize_IsAlive (00675B90): calls DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, Scr_StartThread_ent_vec_vec_f_TROINA, 0x66E3D0
void BroLvl_troina_DynArray_Resize_IsAlive(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00675B90 sub esp, 0x08
    c.eax = R32(0x921F4Cu);  // 00675B93 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x938u);  // 00675B98 mov ecx, [eax+0x938]
    Push(c, c.ebx);  // 00675B9E push ebx
    c.edx = 0u;  // 00675B9F xor edx, edx
    Push(c, c.esi);  // 00675BA1 push esi
    c.esi = 0u;  // 00675BA2 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 00675BA6 setnle dl
    Push(c, c.edi);  // 00675BA9 push edi
    W32(c.esp + 0xCu, c.esi);  // 00675BAA mov [esp+0x0C], esi
    c.ecx = c.edx;  // 00675BAE mov ecx, edx
    if (c.ecx == 0) goto loc_00675C6F;  // 00675BB2 jz 0x00675C6F
    goto loc_00675BC0;  // 00675BB8 jmp 0x00675BC0
loc_00675BC0:
    c.ebx = c.eax + 0x930u;  // 00675BC0 lea ebx, [eax+0x930]
    if (c.esi >= R32(c.ebx + 0x8u)) {  // 00675BC9 jb 0x00675BDA
        c.eax = c.esi + 0x4u;  // 00675BCB lea eax, [esi+0x04]
        Push(c, c.eax);  // 00675BCE push eax
        c.ecx = c.esi + 0x1u;  // 00675BCF lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00675BD2 push ecx
        c.ecx = c.ebx;  // 00675BD3 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00675BDA);  // 00675BD5 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00675BDA mov eax, [ebx]
    c.edi = c.esi * 4;  // 00675BDC lea edi, [esi*4]
    c.eax = c.eax + c.edi;  // 00675BE3 add eax, edi
    c.eax = R32(c.eax);  // 00675BE5 mov eax, [eax]
    Push(c, c.eax);  // 00675BE7 push eax
    CallAt(c, R32(0x922210u), 0x00675BEE);  // 00675BE8 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00675BEE add esp, 0x04
    if (c.eax != 0) {  // 00675BF3 jz 0x00675C4E
        c.ebx = R32(0x921F4Cu);  // 00675BF5 mov ebx, [0x00921F4C]
        c.eax = R32(c.ebx + 0x938u);  // 00675BFB mov eax, [ebx+0x938]
        c.ebx = c.ebx + 0x930u;  // 00675C01 add ebx, 0x930
        if (c.esi >= c.eax) {  // 00675C09 jb 0x00675C1A
            c.edx = c.esi + 0x4u;  // 00675C0B lea edx, [esi+0x04]
            Push(c, c.edx);  // 00675C0E push edx
            c.eax = c.esi + 0x1u;  // 00675C0F lea eax, [esi+0x01]
            Push(c, c.eax);  // 00675C12 push eax
            c.ecx = c.ebx;  // 00675C13 mov ecx, ebx
            CallAt(c, 0x00015A90, 0x00675C1A);  // 00675C15 call 0x00015A90
        }
        c.eax = R32(c.ebx);  // 00675C1A mov eax, [ebx]
        c.ecx = c.esp + 0xCu;  // 00675C1C lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 00675C20 push ecx
        c.edx = c.esp + 0x2Cu;  // 00675C21 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 00675C25 push edx
        c.edx = R32(c.eax + c.edi * 1);  // 00675C26 mov edx, [eax+edi*1]
        c.ecx = c.esp + 0x24u;  // 00675C29 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 00675C2D push ecx
        Push(c, c.ecx);  // 00675C2E push ecx
        c.ecx = c.esp;  // 00675C2F mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 00675C31 mov [esp+0x20], esp
        Push(c, 0x66E3D0u);  // 00675C35 push 0x66E3D0
        Push(c, 0x0u);  // 00675C3A push 0x00
        Push(c, 0x0u);  // 00675C3C push 0x00
        c.eax = c.eax + c.edi;  // 00675C3E add eax, edi
        Push(c, 0x0u);  // 00675C40 push 0x00
        Push(c, 0x0u);  // 00675C42 push 0x00
        W32(c.ecx, c.edx);  // 00675C44 mov [ecx], edx
        CallAt(c, 0x00690B90, 0x00675C4B);  // 00675C46 call 0x00690B90
        c.esp = c.esp + 0x24u;  // 00675C4B add esp, 0x24
    }
    c.eax = R32(0x921F4Cu);  // 00675C4E mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x938u);  // 00675C53 mov ecx, [eax+0x938]
    c.esi = c.esi + 1u;  // 00675C59 inc esi
    c.edx = 0u;  // 00675C5A xor edx, edx
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00675C5E setl dl
    W32(c.esp + 0xCu, c.esi);  // 00675C61 mov [esp+0x0C], esi
    c.ecx = c.edx;  // 00675C65 mov ecx, edx
    if (c.ecx != 0) goto loc_00675BC0;  // 00675C69 jnz 0x00675BC0
loc_00675C6F:
    c.edx = R32(c.esp + 0x2Cu);  // 00675C6F mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 00675C73 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00675C74 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 00675C78 mov eax, esp
    W32(c.eax, 0x0u);  // 00675C7A mov dword ptr [eax], 0x00
    W32(c.esp + 0x14u, c.esp);  // 00675C80 mov [esp+0x14], esp
    c.esp = c.esp - 0xCu;  // 00675C84 sub esp, 0x0C
    c.eax = c.esp;  // 00675C87 mov eax, esp
    W32(c.eax, c.ecx);  // 00675C89 mov [eax], ecx
    c.ecx = R32(c.esp + 0x40u);  // 00675C8B mov ecx, [esp+0x40]
    W32(c.eax + 0x4u, c.edx);  // 00675C8F mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00675C92 mov [eax+0x08], ecx
    c.eax = R32(c.esp + 0x2Cu);  // 00675C95 mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x30u);  // 00675C99 mov ecx, [esp+0x30]
    c.esp = c.esp - 0xCu;  // 00675C9D sub esp, 0x0C
    c.edx = c.esp;  // 00675CA0 mov edx, esp
    W32(c.edx, c.eax);  // 00675CA2 mov [edx], eax
    c.eax = R32(c.esp + 0x40u);  // 00675CA4 mov eax, [esp+0x40]
    W32(c.edx + 0x4u, c.ecx);  // 00675CA8 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 00675CAB push ecx
    c.ecx = R32(0x921F4Cu);  // 00675CAC mov ecx, [0x00921F4C]
    W32(c.edx + 0x8u, c.eax);  // 00675CB2 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x7F8u);  // 00675CB5 mov edx, [ecx+0x7F8]
    c.eax = c.esp;  // 00675CBB mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00675CBD mov [esp+0x48], esp
    W32(c.eax, c.edx);  // 00675CC1 mov [eax], edx
    CallAt(c, 0x0066E3D0, 0x00675CC8);  // 00675CC3 call 0x0066E3D0
    c.esp = c.esp + 0x20u;  // 00675CC8 add esp, 0x20
    c.edi = Pop(c);  // 00675CCB pop edi
    c.esi = Pop(c);  // 00675CCC pop esi
    c.ebx = Pop(c);  // 00675CCD pop ebx
    c.esp = c.esp + 0x8u;  // 00675CCE add esp, 0x08
    return Ret(c);  // 00675CD1 ret
}

// BroLvl_troina_WaitTill_ScrIface_Alloc_TRO_E02L01_HAW_AlrightLet (00676600): calls Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySoundWithNotify ("TRO_E02L01_HAW_AlrightLet"), Scr_WaitTill, Scr_Wait, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x3A873F32, 0x40A00000, 0x4787CC35); in an SEH frame, its script strings released
void BroLvl_troina_WaitTill_ScrIface_Alloc_TRO_E02L01_HAW_AlrightLet(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00676600 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00676606 push 0xFFFFFFFF
    Push(c, 0x359FD8u);  // 00676608 push 0x359FD8
    Push(c, c.eax);  // 0067660D push eax
    c.eax = R32(0x921F4Cu);  // 0067660E mov eax, [0x00921F4C]
    W32(c.fs_base, c.esp);  // 00676613 mov fs:[0x00000000], esp
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8F9u)));  // 0067661A mov cl, byte ptr [eax+0x8F9]
    c.esp = c.esp - 0x8u;  // 00676620 sub esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.ebx);  // 00676625 push ebx
    Push(c, c.esi);  // 00676626 push esi
    if (ua == 0) {  // 00676627 jnz 0x00676648
        c.eax = R32(c.eax + 0x4u);  // 00676629 mov eax, [eax+0x04]
        c.ecx = 0x6F2CF251u;  // 0067662C mov ecx, 0x6F2CF251
        Push(c, c.ecx);  // 00676631 push ecx
        Push(c, c.ecx);  // 00676632 push ecx
        c.ecx = c.esp;  // 00676633 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 00676635 mov [esp+0x14], esp
        W32(c.ecx, c.eax);  // 00676639 mov [ecx], eax
        CallAt(c, 0x0011E570, 0x00676640);  // 0067663B call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 00676640 mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 00676645 add esp, 0x08
    }
    if (c.eax != 0) {  // 0067664A jz 0x00676651
        c.eax = c.eax + 0x4u;  // 0067664C add eax, 0x04
        goto loc_00676653;  // 0067664F jmp 0x00676653
    }
    c.eax = 0u;  // 00676651 xor eax, eax
loc_00676653:
    c.esi = R32(c.eax);  // 00676653 mov esi, [eax]
    Push(c, 0xCu);  // 00676655 push 0x0C
    CallAt(c, R32(0x922928u), 0x0067665D);  // 00676657 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0067665D add esp, 0x04
    if (c.eax != 0) {  // 00676662 jz 0x00676676
        W32(c.eax, 0x7F5BA0u);  // 00676664 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x66F1B0u);  // 0067666A mov dword ptr [eax+0x04], 0x66F1B0
        W32(c.eax + 0x8u, c.esi);  // 00676671 mov [eax+0x08], esi
        goto loc_00676678;  // 00676674 jmp 0x00676678
    }
    c.eax = 0u;  // 00676676 xor eax, eax
loc_00676678:
    Push(c, 0x0u);  // 00676678 push 0x00
    Push(c, c.eax);  // 0067667A push eax
    Push(c, c.esi);  // 0067667B push esi
    Push(c, 0x0u);  // 0067667C push 0x00
    Push(c, 0x0u);  // 0067667E push 0x00
    Push(c, 0x0u);  // 00676680 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00676688);  // 00676682 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00676688 add esp, 0x18
    Push(c, 0x814808u);  // 0067668B push 0x814808
    c.ecx = c.esp + 0xCu;  // 00676690 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00676699);  // 00676694 call 0x0011EB50
    c.ecx = R32(0x921F4Cu);  // 00676699 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x8E8u);  // 0067669F mov eax, [ecx+0x8E8]
    Push(c, 0x0u);  // 006766A5 push 0x00
    Push(c, 0x3A873F32u);  // 006766A7 push 0x3A873F32
    c.edx = c.esp + 0x10u;  // 006766AC lea edx, [esp+0x10]
    Push(c, c.edx);  // 006766B0 push edx
    Push(c, c.eax);  // 006766B1 push eax
    W32(c.esp + 0x28u, 0x0u);  // 006766B2 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x92220Cu), 0x006766C0);  // 006766BA call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006766C0 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.ecx = c.esp + 0x8u;  // 006766C6 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006766CA setnz bl
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006766CD mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006766DA);  // 006766D5 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006766DC jz 0x00676703
        c.eax = 0x3A873F32u;  // 006766DE mov eax, 0x3A873F32
        Push(c, c.eax);  // 006766E3 push eax
        Push(c, c.ecx);  // 006766E4 push ecx
        c.ecx = R32(0x921F4Cu);  // 006766E5 mov ecx, [0x00921F4C]
        c.edx = R32(c.ecx + 0x8E8u);  // 006766EB mov edx, [ecx+0x8E8]
        c.eax = c.esp;  // 006766F1 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 006766F3 mov [esp+0x14], esp
        W32(c.eax, c.edx);  // 006766F7 mov [eax], edx
        CallAt(c, 0x0011E570, 0x006766FE);  // 006766F9 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 006766FE add esp, 0x08
        goto loc_00676710;  // 00676701 jmp 0x00676710
    }
    Push(c, 0x40A00000u);  // 00676703 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0067670D);  // 00676708 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0067670D add esp, 0x04
loc_00676710:
    c.eax = R32(0x921F4Cu);  // 00676710 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00676717 jz 0x0067671E
        c.eax = c.eax + 0x4u;  // 00676719 add eax, 0x04
        goto loc_00676720;  // 0067671C jmp 0x00676720
    }
    c.eax = 0u;  // 0067671E xor eax, eax
loc_00676720:
    c.eax = R32(c.eax);  // 00676720 mov eax, [eax]
    Push(c, 0x4787CC35u);  // 00676722 push 0x4787CC35
    Push(c, c.eax);  // 00676727 push eax
    CallAt(c, R32(0x9221A4u), 0x0067672E);  // 00676728 call [0x009221A4]
    c.ecx = R32(c.esp + 0x18u);  // 0067672E mov ecx, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 00676732 add esp, 0x08
    c.esi = Pop(c);  // 00676735 pop esi
    W32(c.fs_base, c.ecx);  // 00676736 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0067673D pop ebx
    c.esp = c.esp + 0x14u;  // 0067673E add esp, 0x14
    return Ret(c);  // 00676741 ret
}

// BroLvl_troina_Event5BonusDrones (006781D0): calls Scr_WaitOnObject, Scr_GetEntArray ("event5_bonus_drone"), Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE ("ally_drones_run"), Scr_Free; sets to 1 the bytes +0x44, +0x3B of an object it holds (the level object for a notify); threads of BroScr_DronePathsStartAllCall_6; in an SEH frame, its script strings released
void BroLvl_troina_Event5BonusDrones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006781D0 push 0xFFFFFFFF
    Push(c, 0x35A174u);  // 006781D2 push 0x35A174
    c.eax = R32(c.fs_base);  // 006781D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006781DD push eax
    W32(c.fs_base, c.esp);  // 006781DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 006781E5 sub esp, 0x24
    c.eax = R32(0x921F4Cu);  // 006781E8 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8C8u);  // 006781ED mov ecx, [eax+0x8C8]
    Push(c, c.ebx);  // 006781F3 push ebx
    Push(c, c.esi);  // 006781F4 push esi
    Push(c, c.ecx);  // 006781F5 push ecx
    CallAt(c, 0x0011E780, 0x006781FB);  // 006781F6 call 0x0011E780
    c.ebx = 0u;  // 006781FB xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 006781FD add esp, 0x04
    W32(c.esp + 0x20u, c.ebx);  // 00678200 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 00678204 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00678208 mov [esp+0x28], ebx
    Push(c, 0x8149F0u);  // 0067820C push 0x8149F0
    c.ecx = c.esp + 0x10u;  // 00678211 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebx);  // 00678215 mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x0067821E);  // 00678219 call 0x0011EB50
    Push(c, c.ebx);  // 0067821E push ebx
    c.edx = c.esp + 0x24u;  // 0067821F lea edx, [esp+0x24]
    Push(c, c.edx);  // 00678223 push edx
    c.eax = 0xD786B4Cu;  // 00678224 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00678229 push eax
    c.eax = c.esp + 0x18u;  // 0067822A lea eax, [esp+0x18]
    Push(c, c.eax);  // 0067822E push eax
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0067822F mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011F5D0, 0x00678239);  // 00678234 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00678239 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0067823C lea ecx, [esp+0x0C]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00678240 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00678249);  // 00678244 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 00678249 mov eax, [0x00921F4C]
    if (c.eax != c.ebx) {  // 00678250 jz 0x00678257
        c.esi = c.eax + 0x4u;  // 00678252 lea esi, [eax+0x04]
        goto loc_00678259;  // 00678255 jmp 0x00678259
    }
    c.esi = 0u;  // 00678257 xor esi, esi
loc_00678259:
    Push(c, 0x81473Cu);  // 00678259 push 0x81473C
    c.ecx = c.esp + 0x1Cu;  // 0067825E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00678267);  // 00678262 call 0x0011EB50
    LoadSS(c, 0, R32(0x7BD0C8u));  // 00678267 movss xmm0, dword ptr [0x007BD0C8]
    c.ecx = c.esp + 0xBu;  // 0067826F lea ecx, [esp+0x0B]
    Push(c, c.ecx);  // 00678273 push ecx
    c.edx = c.esp + 0x10u;  // 00678274 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00678278 push edx
    c.ecx = c.esp + 0x18u;  // 00678279 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0067827D push ecx
    c.edx = c.esp + 0x20u;  // 0067827E lea edx, [esp+0x20]
    Push(c, c.edx);  // 00678282 push edx
    Push(c, c.eax);  // 00678283 push eax
    c.eax = c.esp + 0x34u;  // 00678284 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00678288 push eax
    Push(c, c.ecx);  // 00678289 push ecx
    c.ecx = R32(c.esi);  // 0067828A mov ecx, [esi]
    c.eax = c.esp;  // 0067828C mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0067828E mov [esp+0x38], esp
    Push(c, 0x173710u);  // 00678292 push 0x173710
    Push(c, c.ebx);  // 00678297 push ebx
    Push(c, c.ebx);  // 00678298 push ebx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00678299 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 0067829F movss xmm0, dword ptr [0x0083EBA8]
    Push(c, c.ebx);  // 006782A7 push ebx
    Push(c, c.ebx);  // 006782A8 push ebx
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 006782A9 mov byte ptr [esp+0x64], 0x02
    W8(c.esp + 0x3Bu, uint8_t(0x1u));  // 006782AE mov byte ptr [esp+0x3B], 0x01
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006782B3 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, 0x3u);  // 006782B9 mov dword ptr [esp+0x44], 0x03
    W32(c.eax, c.ecx);  // 006782C1 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x006782C8);  // 006782C3 call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 006782C8 add esp, 0x30
    c.ecx = c.esp + 0x18u;  // 006782CB lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006782CF mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x006782D8);  // 006782D3 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 006782D8 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 006782DE mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 006782E6 jz 0x006782F1
        Push(c, c.eax);  // 006782E8 push eax
        CallAt(c, 0x002F5E10, 0x006782EE);  // 006782E9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006782EE add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 006782F1 mov ecx, [esp+0x2C]
    c.esi = Pop(c);  // 006782F5 pop esi
    W32(c.fs_base, c.ecx);  // 006782F6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006782FD pop ebx
    c.esp = c.esp + 0x30u;  // 006782FE add esp, 0x30
    return Ret(c);  // 00678301 ret
}

// BroLvl_troina_Event5DoorShoulderOpen (0067C1C0): calls the script interface's GScr_GetEntArray ("event5_door_shoulderopen"), the script interface's GScr_GetNode ("targetname", "event5_door_kicknode"), the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_MVT_04_LetsGo"), Scr_Wait, BroLvl_troina_KickOpenDoor; sets to 1 the byte +0x1C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_troina_Event5DoorShoulderOpen(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0067C1C0 push 0xFFFFFFFF
    Push(c, 0x35A5C1u);  // 0067C1C2 push 0x35A5C1
    c.eax = R32(c.fs_base);  // 0067C1C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067C1CD push eax
    W32(c.fs_base, c.esp);  // 0067C1CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0067C1D5 sub esp, 0x0C
    Push(c, c.esi);  // 0067C1D8 push esi
    Push(c, c.edi);  // 0067C1D9 push edi
    Push(c, 0x814C80u);  // 0067C1DA push 0x814C80
    c.ecx = c.esp + 0xCu;  // 0067C1DF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0067C1E8);  // 0067C1E3 call 0x0011EB50
    Push(c, 0x0u);  // 0067C1E8 push 0x00
    Push(c, 0x0u);  // 0067C1EA push 0x00
    Push(c, 0x0u);  // 0067C1EC push 0x00
    c.eax = c.esp + 0x14u;  // 0067C1EE lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0067C1F2 push 0xD786B4C
    Push(c, c.eax);  // 0067C1F7 push eax
    W32(c.esp + 0x30u, 0x0u);  // 0067C1F8 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x0067C206);  // 0067C200 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0067C206 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0067C209 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 0067C20D mov edi, eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0067C20F mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0067C21C);  // 0067C217 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0067C21C push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0067C221 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0067C22A);  // 0067C225 call 0x0011EB50
    Push(c, 0x814C68u);  // 0067C22A push 0x814C68
    c.ecx = c.esp + 0xCu;  // 0067C22F lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, 0x1u);  // 0067C233 mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0011EB50, 0x0067C240);  // 0067C23B call 0x0011EB50
    Push(c, 0x0u);  // 0067C240 push 0x00
    Push(c, 0x0u);  // 0067C242 push 0x00
    c.ecx = c.esp + 0x14u;  // 0067C244 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0067C248 push ecx
    c.edx = c.esp + 0x14u;  // 0067C249 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0067C24D push edx
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 0067C24E mov byte ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221CCu), 0x0067C259);  // 0067C253 call [0x009221CC]
    c.esi = c.eax;  // 0067C259 mov esi, eax
    c.esp = c.esp + 0x10u;  // 0067C25B add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 0067C261 jnz 0x0067C265
        c.esi = 0u;  // 0067C263 xor esi, esi
    }
    c.ecx = c.esp + 0x8u;  // 0067C265 lea ecx, [esp+0x08]
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0067C269 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D640, 0x0067C273);  // 0067C26E call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0067C273 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0067C277 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0067C284);  // 0067C27F call 0x0011D640
    Push(c, 0x80A924u);  // 0067C284 push 0x80A924
    c.ecx = c.esp + 0x14u;  // 0067C289 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0067C292);  // 0067C28D call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 0067C292 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8E8u);  // 0067C297 mov eax, [eax+0x8E8]
    Push(c, 0x0u);  // 0067C29D push 0x00
    Push(c, 0x3A873F32u);  // 0067C29F push 0x3A873F32
    c.ecx = c.esp + 0x18u;  // 0067C2A4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0067C2A8 push ecx
    Push(c, c.eax);  // 0067C2A9 push eax
    W32(c.esp + 0x2Cu, 0x3u);  // 0067C2AA mov dword ptr [esp+0x2C], 0x03
    CallAt(c, R32(0x92220Cu), 0x0067C2B8);  // 0067C2B2 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0067C2B8 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0067C2BB lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0067C2BF mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0067C2CC);  // 0067C2C7 call 0x0011D640
    Push(c, 0x40400000u);  // 0067C2CC push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0067C2D6);  // 0067C2D1 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0067C2D6 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 0067C2DB add esp, 0x04
    if (c.eax != 0) {  // 0067C2E0 jz 0x0067C2E7
        c.ecx = c.eax + 0x4u;  // 0067C2E2 lea ecx, [eax+0x04]
        goto loc_0067C2E9;  // 0067C2E5 jmp 0x0067C2E9
    }
    c.ecx = 0u;  // 0067C2E7 xor ecx, ecx
loc_0067C2E9:
    Push(c, c.ecx);  // 0067C2E9 push ecx
    c.eax = c.esp;  // 0067C2EA mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0067C2EC mov byte ptr [eax], 0x00
    W32(c.esp + 0x10u, c.esp);  // 0067C2EF mov [esp+0x10], esp
    Push(c, c.ecx);  // 0067C2F3 push ecx
    c.eax = c.esp;  // 0067C2F4 mov eax, esp
    W32(c.eax, c.edi);  // 0067C2F6 mov [eax], edi
    c.edx = R32(0x922E84u);  // 0067C2F8 mov edx, [0x00922E84]
    W32(c.esp + 0x14u, c.esp);  // 0067C2FE mov [esp+0x14], esp
    Push(c, c.ecx);  // 0067C302 push ecx
    c.eax = c.esp;  // 0067C303 mov eax, esp
    W32(c.eax, c.edx);  // 0067C305 mov [eax], edx
    c.edx = R32(0x921F4Cu);  // 0067C307 mov edx, [0x00921F4C]
    c.edx = R32(c.edx + 0x8E8u);  // 0067C30D mov edx, [edx+0x8E8]
    W32(c.esp + 0x18u, c.esp);  // 0067C313 mov [esp+0x18], esp
    Push(c, c.esi);  // 0067C317 push esi
    Push(c, c.ecx);  // 0067C318 push ecx
    c.eax = c.esp;  // 0067C319 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0067C31B mov [esp+0x20], esp
    Push(c, c.ecx);  // 0067C31F push ecx
    W32(c.eax, c.edx);  // 0067C320 mov [eax], edx
    c.ecx = R32(c.ecx);  // 0067C322 mov ecx, [ecx]
    c.eax = c.esp;  // 0067C324 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0067C326 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0067C32A mov [eax], ecx
    CallAt(c, 0x0067A170, 0x0067C331);  // 0067C32C call 0x0067A170
    c.ecx = R32(c.esp + 0x2Cu);  // 0067C331 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 0067C335 add esp, 0x18
    c.edi = Pop(c);  // 0067C338 pop edi
    W32(c.fs_base, c.ecx);  // 0067C339 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0067C340 pop esi
    c.esp = c.esp + 0x18u;  // 0067C341 add esp, 0x18
    return Ret(c);  // 0067C344 ret
}

// BroLvl_troina_WaitOnObject_StartThreadFunctor1 (00680260): calls Scr_WaitOnObject, Scr_StartThreadFunctor1 (5 times); threads of BroLvl_troina_Event6ChurchInterior, BroLvl_troina_Event6FlakBomb
void BroLvl_troina_WaitOnObject_StartThreadFunctor1(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 00680260 mov eax, [0x00921F4C]
    W32(c.eax + 0x844u, 0x0u);  // 00680265 mov dword ptr [eax+0x844], 0x00
    c.ecx = R32(0x921F4Cu);  // 0068026F mov ecx, [0x00921F4C]
    W8(c.ecx + 0x924u, uint8_t(0x0u));  // 00680275 mov byte ptr [ecx+0x924], 0x00
    c.edx = R32(0x921F4Cu);  // 0068027C mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x914u);  // 00680282 mov eax, [edx+0x914]
    Push(c, c.eax);  // 00680288 push eax
    CallAt(c, 0x0011E780, 0x0068028E);  // 00680289 call 0x0011E780
    c.eax = R32(0x921F4Cu);  // 0068028E mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 00680293 add esp, 0x04
    if (c.eax != 0) {  // 00680298 jz 0x0068029F
        c.ecx = c.eax + 0x4u;  // 0068029A lea ecx, [eax+0x04]
        goto loc_006802A1;  // 0068029D jmp 0x006802A1
    }
    c.ecx = 0u;  // 0068029F xor ecx, ecx
loc_006802A1:
    Push(c, c.ecx);  // 006802A1 push ecx
    c.ecx = R32(c.ecx);  // 006802A2 mov ecx, [ecx]
    c.eax = c.esp;  // 006802A4 mov eax, esp
    Push(c, 0x67E650u);  // 006802A6 push 0x67E650
    Push(c, 0x0u);  // 006802AB push 0x00
    Push(c, 0x0u);  // 006802AD push 0x00
    Push(c, 0x0u);  // 006802AF push 0x00
    Push(c, 0x0u);  // 006802B1 push 0x00
    W32(c.eax, c.ecx);  // 006802B3 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x006802BA);  // 006802B5 call 0x0011A910
    c.eax = R32(0x921F4Cu);  // 006802BA mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 006802BF add esp, 0x18
    if (c.eax != 0) {  // 006802C4 jz 0x006802CB
        c.ecx = c.eax + 0x4u;  // 006802C6 lea ecx, [eax+0x04]
        goto loc_006802CD;  // 006802C9 jmp 0x006802CD
    }
    c.ecx = 0u;  // 006802CB xor ecx, ecx
loc_006802CD:
    c.edx = R32(c.ecx);  // 006802CD mov edx, [ecx]
    Push(c, c.ecx);  // 006802CF push ecx
    c.eax = c.esp;  // 006802D0 mov eax, esp
    Push(c, 0x67EE60u);  // 006802D2 push 0x67EE60
    Push(c, 0x0u);  // 006802D7 push 0x00
    Push(c, 0x0u);  // 006802D9 push 0x00
    Push(c, 0x0u);  // 006802DB push 0x00
    Push(c, 0x0u);  // 006802DD push 0x00
    W32(c.eax, c.edx);  // 006802DF mov [eax], edx
    CallAt(c, 0x0011A910, 0x006802E6);  // 006802E1 call 0x0011A910
    c.eax = R32(0x921F4Cu);  // 006802E6 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 006802EB add esp, 0x18
    if (c.eax != 0) {  // 006802F0 jz 0x006802F7
        c.ecx = c.eax + 0x4u;  // 006802F2 lea ecx, [eax+0x04]
        goto loc_006802F9;  // 006802F5 jmp 0x006802F9
    }
    c.ecx = 0u;  // 006802F7 xor ecx, ecx
loc_006802F9:
    Push(c, c.ecx);  // 006802F9 push ecx
    c.ecx = R32(c.ecx);  // 006802FA mov ecx, [ecx]
    c.eax = c.esp;  // 006802FC mov eax, esp
    Push(c, 0x67F560u);  // 006802FE push 0x67F560
    Push(c, 0x0u);  // 00680303 push 0x00
    Push(c, 0x0u);  // 00680305 push 0x00
    Push(c, 0x0u);  // 00680307 push 0x00
    Push(c, 0x0u);  // 00680309 push 0x00
    W32(c.eax, c.ecx);  // 0068030B mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00680312);  // 0068030D call 0x0011A910
    c.eax = R32(0x921F4Cu);  // 00680312 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00680317 add esp, 0x18
    if (c.eax != 0) {  // 0068031C jz 0x00680323
        c.ecx = c.eax + 0x4u;  // 0068031E lea ecx, [eax+0x04]
        goto loc_00680325;  // 00680321 jmp 0x00680325
    }
    c.ecx = 0u;  // 00680323 xor ecx, ecx
loc_00680325:
    c.edx = R32(c.ecx);  // 00680325 mov edx, [ecx]
    Push(c, c.ecx);  // 00680327 push ecx
    c.eax = c.esp;  // 00680328 mov eax, esp
    Push(c, 0x6793D0u);  // 0068032A push 0x6793D0
    Push(c, 0x0u);  // 0068032F push 0x00
    Push(c, 0x0u);  // 00680331 push 0x00
    Push(c, 0x0u);  // 00680333 push 0x00
    Push(c, 0x0u);  // 00680335 push 0x00
    W32(c.eax, c.edx);  // 00680337 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0068033E);  // 00680339 call 0x0011A910
    c.eax = R32(0x921F4Cu);  // 0068033E mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00680343 add esp, 0x18
    if (c.eax != 0) {  // 00680348 jz 0x0068034F
        c.eax = c.eax + 0x4u;  // 0068034A add eax, 0x04
        goto loc_00680351;  // 0068034D jmp 0x00680351
    }
    c.eax = 0u;  // 0068034F xor eax, eax
loc_00680351:
    c.eax = R32(c.eax);  // 00680351 mov eax, [eax]
    Push(c, c.ecx);  // 00680353 push ecx
    c.ecx = c.esp;  // 00680354 mov ecx, esp
    Push(c, 0x674640u);  // 00680356 push 0x674640
    Push(c, 0x0u);  // 0068035B push 0x00
    Push(c, 0x0u);  // 0068035D push 0x00
    Push(c, 0x0u);  // 0068035F push 0x00
    Push(c, 0x0u);  // 00680361 push 0x00
    W32(c.ecx, c.eax);  // 00680363 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0068036A);  // 00680365 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0068036A add esp, 0x18
    return Ret(c);  // 0068036D ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006641F0) { decomp::BroLvl_troina_SetLod0Characters(ctx); }
DECOMP_FUNC(00666DE0) { decomp::BroLvl_troina_Event4Rubble(ctx); }
DECOMP_FUNC(00667FB0) { decomp::BroLvl_troina_GetOrigin_AnimScriptedNoNotify(ctx); }
DECOMP_FUNC(0066B180) { decomp::BroLvl_troina_WaitTill_Ent_StopScriptedAnim(ctx); }
DECOMP_FUNC(0066D6A0) { decomp::BroLvl_troina_WaitTill_Ent_StopScriptedAnim_66D6A0(ctx); }
DECOMP_FUNC(00672460) { decomp::BroLvl_troina_EndOn_ScrIface_Alloc_flak_fire_explode(ctx); }
DECOMP_FUNC(00675B90) { decomp::BroLvl_troina_DynArray_Resize_IsAlive(ctx); }
DECOMP_FUNC(00676600) { decomp::BroLvl_troina_WaitTill_ScrIface_Alloc_TRO_E02L01_HAW_AlrightLet(ctx); }
DECOMP_FUNC(006781D0) { decomp::BroLvl_troina_Event5BonusDrones(ctx); }
DECOMP_FUNC(0067C1C0) { decomp::BroLvl_troina_Event5DoorShoulderOpen(ctx); }
DECOMP_FUNC(00680260) { decomp::BroLvl_troina_WaitOnObject_StartThreadFunctor1(ctx); }
