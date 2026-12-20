// script / EILEDORF mission section, agent 2 round 32: eiledorf level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_eilendorf_RaftGuys (00743BD0): calls the script interface's ScrActor_SetString_ec ("guy A raft B"), the script interface's ScrEnt_SetAnimname ("genguyaraftb"), the script interface's GScr_GetEntArray ("paddle_a_raft_b"), the script interface's GScr_GetTagOrigin ("tag_weapon_left"), the script interface's ScrEnt_SetOrigin, the script interface's GScr_GetTagAngles ("tag_weapon_left"), the script interface's ScrEnt_SetAngles, the script interface's Ent_AttachToTagChecked ("tag_weapon_left"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("genguyaraftc"), the script interface's ScrActor_SetString_ec ("guy A raft C"), the script interface's ScrEnt_SetAnimname ("genguyaraftc"), the script interface's GScr_GetEntArray ("genguybraftc"), the script interface's ScrActor_SetString_ec ("guy B raft C"), the script interface's ScrEnt_SetAnimname ("genguybraftc"), the script interface's GScr_GetEntArray ("paddle_b_raft_c"), the script interface's GScr_GetTagOrigin ("tag_weapon_left"), the script interface's ScrEnt_SetOrigin, the script interface's GScr_GetTagAngles ("tag_weapon_left"), the script interface's ScrEnt_SetAngles, the script interface's Ent_AttachToTagChecked, the script interface's GScr_GetEntArray ("genguycraftc"), the script interface's ScrActor_SetString_ec ("guy C raft c"), the script interface's ScrEnt_SetAnimname ("genguycraftc"), the script interface's GScr_GetEntArray ("paddle_c_raft_c"), the script interface's GScr_GetTagOrigin ("tag_weapon_left"), the script interface's ScrEnt_SetOrigin, the script interface's GScr_GetTagAngles ("tag_weapon_left"), the script interface's ScrEnt_SetAngles, the script interface's Ent_AttachToTagChecked, the script interface's GScr_GetEntArray ("genguyaraftd"), the script interface's ScrActor_SetString_ec ("guy A raft D"), the script interface's ScrEnt_SetAnimname ("genguyaraftd"), the script interface's GScr_GetEntArray ("genguybraftd"), the script interface's ScrActor_SetString_ec ("guy B raft D"), the script interface's ScrEnt_SetAnimname ("genguybraftd"), the script interface's GScr_GetEntArray ("paddle_b_raft_d"), the script interface's GScr_GetTagOrigin ("tag_weapon_left"), the script interface's ScrEnt_SetOrigin, the script interface's GScr_GetTagAngles ("tag_weapon_left"), the script interface's ScrEnt_SetAngles, the script interface's Ent_AttachToTagChecked ("tag_weapon_left"), the script interface's GScr_GetEntArray ("genguycraftd"), the script interface's ScrActor_SetString_ec ("guy C raft D"), the script interface's ScrEnt_SetAnimname ("genguycraftd"), the script interface's GScr_GetEntArray ("paddle_c_raft_d"), the script interface's GScr_GetTagOrigin ("tag_weapon_left"), the script interface's ScrEnt_SetOrigin, the script interface's GScr_GetTagAngles ("tag_weapon_left"), the script interface's ScrEnt_SetAngles, the script interface's Ent_AttachToTagChecked ("tag_weapon_left"), the script interface's ScrActor_SetString_ec ("redshirt sergeant"), the script interface's ScrEnt_SetAnimname ("redshirtsergeant"), the script interface's GScr_GetEntArray ("paddle_redshirt_sergeant"), the script interface's GScr_GetTagOrigin ("tag_weapon_left"), the script interface's ScrEnt_SetOrigin, the script interface's GScr_GetTagAngles ("tag_weapon_left"), the script interface's ScrEnt_SetAngles, the script interface's Ent_AttachToTagChecked ("tag_weapon_left"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("paddle_smith"), the script interface's GScr_GetTagOrigin ("tag_weapon_left"), the script interface's ScrEnt_SetOrigin, the script interface's GScr_GetTagAngles ("tag_weapon_left"), the script interface's ScrEnt_SetAngles, the script interface's Ent_AttachToTagChecked ("tag_weapon_left"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("raft"), the script interface's ScrEnt_SetAnimname ("raft"), the script interface's GScr_GetEntArray ("raftb"), the script interface's ScrEnt_SetAnimname ("raftb"), the script interface's GScr_GetEntArray ("raftc"), the script interface's ScrEnt_SetAnimname ("raftc"), the script interface's GScr_GetEntArray ("raftd"), the script interface's ScrEnt_SetAnimname ("raftd"); in an SEH frame, its script strings released
void BroLvl_eilendorf_RaftGuys(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00743BD0 push 0xFFFFFFFF
    Push(c, 0x365EC8u);  // 00743BD2 push 0x365EC8
    c.eax = R32(c.fs_base);  // 00743BD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00743BDD push eax
    W32(c.fs_base, c.esp);  // 00743BDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00743BE5 sub esp, 0x18
    Push(c, c.ebx);  // 00743BE8 push ebx
    Push(c, c.esi);  // 00743BE9 push esi
    Push(c, c.edi);  // 00743BEA push edi
    Push(c, 0x81EB84u);  // 00743BEB push 0x81EB84
    c.ecx = c.esp + 0x10u;  // 00743BF0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00743BF9);  // 00743BF4 call 0x0011EB50
    c.esi = R32(0x922030u);  // 00743BF9 mov esi, [0x00922030]
    Push(c, c.ecx);  // 00743BFF push ecx
    c.eax = c.esp + 0x10u;  // 00743C00 lea eax, [esp+0x10]
    c.ecx = c.esp;  // 00743C04 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00743C06 mov [esp+0x18], esp
    Push(c, c.eax);  // 00743C0A push eax
    W32(c.esp + 0x34u, 0x0u);  // 00743C0B mov dword ptr [esp+0x34], 0x00
    c.esi = c.esi + 0x964u;  // 00743C13 add esi, 0x964
    CallAt(c, 0x0011D5E0, 0x00743C1E);  // 00743C19 call 0x0011D5E0
    c.ecx = R32(c.esi);  // 00743C1E mov ecx, [esi]
    Push(c, c.ecx);  // 00743C20 push ecx
    CallAt(c, R32(0x922D2Cu), 0x00743C27);  // 00743C21 call [0x00922D2C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00743C27 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00743C2A add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00743C2D lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 00743C31 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00743C3A);  // 00743C35 call 0x0011D640
    Push(c, 0x81E558u);  // 00743C3A push 0x81E558
    c.ecx = c.esp + 0x10u;  // 00743C3F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00743C48);  // 00743C43 call 0x0011EB50
    c.edi = R32(0x922030u);  // 00743C48 mov edi, [0x00922030]
    Push(c, c.ecx);  // 00743C4E push ecx
    c.edx = c.esp + 0x10u;  // 00743C4F lea edx, [esp+0x10]
    c.ecx = c.esp;  // 00743C53 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00743C55 mov [esp+0x18], esp
    Push(c, c.edx);  // 00743C59 push edx
    W32(c.esp + 0x34u, 0x1u);  // 00743C5A mov dword ptr [esp+0x34], 0x01
    c.edi = c.edi + 0x964u;  // 00743C62 add edi, 0x964
    CallAt(c, 0x0011D5E0, 0x00743C6D);  // 00743C68 call 0x0011D5E0
    c.eax = R32(c.edi);  // 00743C6D mov eax, [edi]
    Push(c, c.eax);  // 00743C6F push eax
    CallAt(c, R32(0x922C44u), 0x00743C76);  // 00743C70 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00743C76 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00743C79 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 00743C7D mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00743C86);  // 00743C81 call 0x0011D640
    Push(c, 0x81E4C4u);  // 00743C86 push 0x81E4C4
    c.ecx = c.esp + 0x10u;  // 00743C8B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00743C94);  // 00743C8F call 0x0011EB50
    Push(c, 0x0u);  // 00743C94 push 0x00
    Push(c, 0x0u);  // 00743C96 push 0x00
    Push(c, 0x0u);  // 00743C98 push 0x00
    c.ecx = c.esp + 0x18u;  // 00743C9A lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00743C9E push 0xD786B4C
    Push(c, c.ecx);  // 00743CA3 push ecx
    W32(c.esp + 0x40u, 0x2u);  // 00743CA4 mov dword ptr [esp+0x40], 0x02
    CallAt(c, R32(0x9221C4u), 0x00743CB2);  // 00743CAC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00743CB2 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00743CB5 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00743CB9 mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 00743CBB mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00743CC4);  // 00743CBF call 0x0011D640
    Push(c, 0x831E28u);  // 00743CC4 push 0x831E28
    c.ecx = c.esp + 0x10u;  // 00743CC9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00743CD2);  // 00743CCD call 0x0011EB50
    c.edx = R32(0x922030u);  // 00743CD2 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x964u);  // 00743CD8 mov eax, [edx+0x964]
    LoadSS(c, 0, R32(0x922EB8u));  // 00743CDE movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0xCu;  // 00743CE6 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00743CEA push ecx
    c.edx = c.esp + 0x1Cu;  // 00743CEB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00743CEF push edx
    Push(c, c.eax);  // 00743CF0 push eax
    W32(c.esp + 0x38u, 0x3u);  // 00743CF1 mov dword ptr [esp+0x38], 0x03
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00743CF9 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00743CFF movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00743D05 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92261Cu), 0x00743D11);  // 00743D0B call [0x0092261C]
    c.ecx = R32(c.esp + 0x24u);  // 00743D11 mov ecx, [esp+0x24]
    c.eax = c.esp;  // 00743D15 mov eax, esp
    W32(c.eax, c.ecx);  // 00743D17 mov [eax], ecx
    c.edx = R32(c.esp + 0x28u);  // 00743D19 mov edx, [esp+0x28]
    c.ecx = R32(c.esp + 0x2Cu);  // 00743D1D mov ecx, [esp+0x2C]
    W32(c.eax + 0x4u, c.edx);  // 00743D21 mov [eax+0x04], edx
    Push(c, c.edi);  // 00743D24 push edi
    W32(c.eax + 0x8u, c.ecx);  // 00743D25 mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x00743D2E);  // 00743D28 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 00743D2E add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00743D31 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 00743D35 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00743D3E);  // 00743D39 call 0x0011D640
    Push(c, 0x831E28u);  // 00743D3E push 0x831E28
    c.ecx = c.esp + 0x10u;  // 00743D43 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00743D4C);  // 00743D47 call 0x0011EB50
    c.edx = R32(0x922030u);  // 00743D4C mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x964u);  // 00743D52 mov eax, [edx+0x964]
    LoadSS(c, 0, R32(0x922EB8u));  // 00743D58 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0xCu;  // 00743D60 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00743D64 push ecx
    c.edx = c.esp + 0x1Cu;  // 00743D65 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00743D69 push edx
    Push(c, c.eax);  // 00743D6A push eax
    W32(c.esp + 0x38u, 0x4u);  // 00743D6B mov dword ptr [esp+0x38], 0x04
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00743D73 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00743D79 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00743D7F movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x00743D8B);  // 00743D85 call [0x00922620]
    c.ecx = R32(c.esp + 0x24u);  // 00743D8B mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 00743D8F mov edx, [esp+0x28]
    c.eax = c.esp;  // 00743D93 mov eax, esp
    W32(c.eax, c.ecx);  // 00743D95 mov [eax], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00743D97 mov ecx, [esp+0x2C]
    W32(c.eax + 0x4u, c.edx);  // 00743D9B mov [eax+0x04], edx
    Push(c, c.edi);  // 00743D9E push edi
    W32(c.eax + 0x8u, c.ecx);  // 00743D9F mov [eax+0x08], ecx
    CallAt(c, R32(0x922BA4u), 0x00743DA8);  // 00743DA2 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 00743DA8 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00743DAB lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 00743DAF mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00743DB8);  // 00743DB3 call 0x0011D640
    Push(c, 0x831E28u);  // 00743DB8 push 0x831E28
    c.ecx = c.esp + 0x10u;  // 00743DBD lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00743DC6);  // 00743DC1 call 0x0011EB50
    c.edx = R32(0x922030u);  // 00743DC6 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x964u);  // 00743DCC mov eax, [edx+0x964]
    c.ecx = c.esp + 0xCu;  // 00743DD2 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00743DD6 push ecx
    Push(c, c.eax);  // 00743DD7 push eax
    Push(c, c.edi);  // 00743DD8 push edi
    W32(c.esp + 0x38u, 0x5u);  // 00743DD9 mov dword ptr [esp+0x38], 0x05
    CallAt(c, R32(0x9224F8u), 0x00743DE7);  // 00743DE1 call [0x009224F8]
    c.esp = c.esp + 0xCu;  // 00743DE7 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00743DEA lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 00743DEE mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00743DF7);  // 00743DF2 call 0x0011D640
    c.edx = R32(0x922030u);  // 00743DF7 mov edx, [0x00922030]
    c.ebx = R32(c.edx + 0x964u);  // 00743DFD mov ebx, [edx+0x964]
    Push(c, 0x10u);  // 00743E03 push 0x10
    CallAt(c, R32(0x922928u), 0x00743E0B);  // 00743E05 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00743E0B add esp, 0x04
    if (c.eax != 0) {  // 00743E10 jz 0x00743E27
        W32(c.eax, 0x7F4A28u);  // 00743E12 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x741DB0u);  // 00743E18 mov dword ptr [eax+0x04], 0x741DB0
        W32(c.eax + 0x8u, c.ebx);  // 00743E1F mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.edi);  // 00743E22 mov [eax+0x0C], edi
        goto loc_00743E29;  // 00743E25 jmp 0x00743E29
    }
    c.eax = 0u;  // 00743E27 xor eax, eax
loc_00743E29:
    Push(c, 0x0u);  // 00743E29 push 0x00
    Push(c, c.eax);  // 00743E2B push eax
    Push(c, c.ebx);  // 00743E2C push ebx
    Push(c, 0x0u);  // 00743E2D push 0x00
    Push(c, 0x0u);  // 00743E2F push 0x00
    Push(c, 0x0u);  // 00743E31 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00743E39);  // 00743E33 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00743E39 add esp, 0x18
    Push(c, 0x81E548u);  // 00743E3C push 0x81E548
    c.ecx = c.esp + 0x10u;  // 00743E41 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00743E4A);  // 00743E45 call 0x0011EB50
    Push(c, 0x0u);  // 00743E4A push 0x00
    Push(c, 0x0u);  // 00743E4C push 0x00
    Push(c, 0x0u);  // 00743E4E push 0x00
    c.eax = c.esp + 0x18u;  // 00743E50 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00743E54 push 0xD786B4C
    Push(c, c.eax);  // 00743E59 push eax
    W32(c.esp + 0x40u, 0x6u);  // 00743E5A mov dword ptr [esp+0x40], 0x06
    CallAt(c, R32(0x9221C4u), 0x00743E68);  // 00743E62 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00743E68 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00743E6B lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00743E6F mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 00743E71 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00743E7A);  // 00743E75 call 0x0011D640
    Push(c, 0x81EB74u);  // 00743E7A push 0x81EB74
    c.ecx = c.esp + 0x10u;  // 00743E7F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00743E88);  // 00743E83 call 0x0011EB50
    Push(c, c.ecx);  // 00743E88 push ecx
    c.edx = c.esp + 0x10u;  // 00743E89 lea edx, [esp+0x10]
    c.ecx = c.esp;  // 00743E8D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00743E8F mov [esp+0x18], esp
    Push(c, c.edx);  // 00743E93 push edx
    W32(c.esp + 0x34u, 0x7u);  // 00743E94 mov dword ptr [esp+0x34], 0x07
    CallAt(c, 0x0011D5E0, 0x00743EA1);  // 00743E9C call 0x0011D5E0
    Push(c, c.edi);  // 00743EA1 push edi
    CallAt(c, R32(0x922D2Cu), 0x00743EA8);  // 00743EA2 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 00743EA8 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00743EAB lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 00743EAF mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00743EB8);  // 00743EB3 call 0x0011D640
    Push(c, 0x81E548u);  // 00743EB8 push 0x81E548
    c.ecx = c.esp + 0x10u;  // 00743EBD lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00743EC6);  // 00743EC1 call 0x0011EB50
    Push(c, c.ecx);  // 00743EC6 push ecx
    c.eax = c.esp + 0x10u;  // 00743EC7 lea eax, [esp+0x10]
    c.ecx = c.esp;  // 00743ECB mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00743ECD mov [esp+0x18], esp
    Push(c, c.eax);  // 00743ED1 push eax
    W32(c.esp + 0x34u, 0x8u);  // 00743ED2 mov dword ptr [esp+0x34], 0x08
    CallAt(c, 0x0011D5E0, 0x00743EDF);  // 00743EDA call 0x0011D5E0
    Push(c, c.edi);  // 00743EDF push edi
    CallAt(c, R32(0x922C44u), 0x00743EE6);  // 00743EE0 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00743EE6 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00743EE9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 00743EED mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00743EF6);  // 00743EF1 call 0x0011D640
    Push(c, 0x81E538u);  // 00743EF6 push 0x81E538
    c.ecx = c.esp + 0x10u;  // 00743EFB lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00743F04);  // 00743EFF call 0x0011EB50
    Push(c, 0x0u);  // 00743F04 push 0x00
    Push(c, 0x0u);  // 00743F06 push 0x00
    Push(c, 0x0u);  // 00743F08 push 0x00
    c.ecx = c.esp + 0x18u;  // 00743F0A lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00743F0E push 0xD786B4C
    Push(c, c.ecx);  // 00743F13 push ecx
    W32(c.esp + 0x40u, 0x9u);  // 00743F14 mov dword ptr [esp+0x40], 0x09
    CallAt(c, R32(0x9221C4u), 0x00743F22);  // 00743F1C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00743F22 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00743F25 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00743F29 mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 00743F2B mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00743F34);  // 00743F2F call 0x0011D640
    Push(c, 0x81EB64u);  // 00743F34 push 0x81EB64
    c.ecx = c.esp + 0x10u;  // 00743F39 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00743F42);  // 00743F3D call 0x0011EB50
    W32(c.esp + 0x2Cu, 0xAu);  // 00743F42 mov dword ptr [esp+0x2C], 0x0A
    Push(c, c.ecx);  // 00743F4A push ecx
    c.edx = c.esp + 0x10u;  // 00743F4B lea edx, [esp+0x10]
    c.ecx = c.esp;  // 00743F4F mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00743F51 mov [esp+0x18], esp
    Push(c, c.edx);  // 00743F55 push edx
    CallAt(c, 0x0011D5E0, 0x00743F5B);  // 00743F56 call 0x0011D5E0
    Push(c, c.edi);  // 00743F5B push edi
    CallAt(c, R32(0x922D2Cu), 0x00743F62);  // 00743F5C call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 00743F62 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00743F65 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 00743F69 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00743F72);  // 00743F6D call 0x0011D640
    Push(c, 0x81E538u);  // 00743F72 push 0x81E538
    c.ecx = c.esp + 0x10u;  // 00743F77 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00743F80);  // 00743F7B call 0x0011EB50
    Push(c, c.ecx);  // 00743F80 push ecx
    c.eax = c.esp + 0x10u;  // 00743F81 lea eax, [esp+0x10]
    c.ecx = c.esp;  // 00743F85 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00743F87 mov [esp+0x18], esp
    Push(c, c.eax);  // 00743F8B push eax
    W32(c.esp + 0x34u, 0xBu);  // 00743F8C mov dword ptr [esp+0x34], 0x0B
    CallAt(c, 0x0011D5E0, 0x00743F99);  // 00743F94 call 0x0011D5E0
    Push(c, c.edi);  // 00743F99 push edi
    CallAt(c, R32(0x922C44u), 0x00743FA0);  // 00743F9A call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00743FA0 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00743FA3 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 00743FA7 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00743FB0);  // 00743FAB call 0x0011D640
    Push(c, 0x81E488u);  // 00743FB0 push 0x81E488
    c.ecx = c.esp + 0x10u;  // 00743FB5 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00743FBE);  // 00743FB9 call 0x0011EB50
    Push(c, 0x0u);  // 00743FBE push 0x00
    Push(c, 0x0u);  // 00743FC0 push 0x00
    Push(c, 0x0u);  // 00743FC2 push 0x00
    c.ecx = c.esp + 0x18u;  // 00743FC4 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00743FC8 push 0xD786B4C
    Push(c, c.ecx);  // 00743FCD push ecx
    W32(c.esp + 0x40u, 0xCu);  // 00743FCE mov dword ptr [esp+0x40], 0x0C
    CallAt(c, R32(0x9221C4u), 0x00743FDC);  // 00743FD6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00743FDC add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00743FDF lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 00743FE3 mov ebx, eax
    W32(c.esp + 0x2Cu, c.esi);  // 00743FE5 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00743FEE);  // 00743FE9 call 0x0011D640
    Push(c, 0x831E28u);  // 00743FEE push 0x831E28
    c.ecx = c.esp + 0x10u;  // 00743FF3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00743FFC);  // 00743FF7 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00743FFC movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0xCu;  // 00744004 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00744008 push edx
    c.eax = c.esp + 0x1Cu;  // 00744009 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0074400D push eax
    Push(c, c.edi);  // 0074400E push edi
    W32(c.esp + 0x38u, 0xDu);  // 0074400F mov dword ptr [esp+0x38], 0x0D
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00744017 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0074401D movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00744023 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92261Cu), 0x0074402F);  // 00744029 call [0x0092261C]
    c.edx = R32(c.esp + 0x24u);  // 0074402F mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 00744033 mov eax, [esp+0x28]
    c.ecx = c.esp;  // 00744037 mov ecx, esp
    W32(c.ecx, c.edx);  // 00744039 mov [ecx], edx
    c.edx = R32(c.esp + 0x2Cu);  // 0074403B mov edx, [esp+0x2C]
    W32(c.ecx + 0x4u, c.eax);  // 0074403F mov [ecx+0x04], eax
    Push(c, c.ebx);  // 00744042 push ebx
    W32(c.ecx + 0x8u, c.edx);  // 00744043 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0074404C);  // 00744046 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 0074404C add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0074404F lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 00744053 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0074405C);  // 00744057 call 0x0011D640
    Push(c, 0x831E28u);  // 0074405C push 0x831E28
    c.ecx = c.esp + 0x10u;  // 00744061 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074406A);  // 00744065 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0074406A movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x2Cu, 0xEu);  // 00744072 mov dword ptr [esp+0x2C], 0x0E
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0074407A movss [esp+0x18], xmm0
    c.eax = c.esp + 0xCu;  // 00744080 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00744084 push eax
    c.ecx = c.esp + 0x1Cu;  // 00744085 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00744089 push ecx
    Push(c, c.edi);  // 0074408A push edi
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0074408B movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00744091 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x0074409D);  // 00744097 call [0x00922620]
    c.eax = R32(c.esp + 0x24u);  // 0074409D mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 007440A1 mov ecx, [esp+0x28]
    c.edx = c.esp;  // 007440A5 mov edx, esp
    W32(c.edx, c.eax);  // 007440A7 mov [edx], eax
    c.eax = R32(c.esp + 0x2Cu);  // 007440A9 mov eax, [esp+0x2C]
    W32(c.edx + 0x4u, c.ecx);  // 007440AD mov [edx+0x04], ecx
    Push(c, c.ebx);  // 007440B0 push ebx
    W32(c.edx + 0x8u, c.eax);  // 007440B1 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x007440BA);  // 007440B4 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 007440BA add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 007440BD lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 007440C1 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x007440CA);  // 007440C5 call 0x0011D640
    Push(c, 0x7F644Cu);  // 007440CA push 0x7F644C
    c.ecx = c.esp + 0x10u;  // 007440CF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007440D8);  // 007440D3 call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 007440D8 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 007440DC push ecx
    Push(c, c.edi);  // 007440DD push edi
    Push(c, c.ebx);  // 007440DE push ebx
    W32(c.esp + 0x38u, 0xFu);  // 007440DF mov dword ptr [esp+0x38], 0x0F
    CallAt(c, R32(0x9224F8u), 0x007440ED);  // 007440E7 call [0x009224F8]
    c.esp = c.esp + 0xCu;  // 007440ED add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 007440F0 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 007440F4 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x007440FD);  // 007440F8 call 0x0011D640
    Push(c, 0x81E528u);  // 007440FD push 0x81E528
    c.ecx = c.esp + 0x10u;  // 00744102 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074410B);  // 00744106 call 0x0011EB50
    Push(c, 0x0u);  // 0074410B push 0x00
    Push(c, 0x0u);  // 0074410D push 0x00
    Push(c, 0x0u);  // 0074410F push 0x00
    c.edx = c.esp + 0x18u;  // 00744111 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00744115 push 0xD786B4C
    Push(c, c.edx);  // 0074411A push edx
    W32(c.esp + 0x40u, 0x10u);  // 0074411B mov dword ptr [esp+0x40], 0x10
    CallAt(c, R32(0x9221C4u), 0x00744129);  // 00744123 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00744129 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0074412C lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00744130 mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 00744132 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0074413B);  // 00744136 call 0x0011D640
    Push(c, 0x81EB54u);  // 0074413B push 0x81EB54
    c.ecx = c.esp + 0x10u;  // 00744140 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00744149);  // 00744144 call 0x0011EB50
    Push(c, c.ecx);  // 00744149 push ecx
    c.eax = c.esp + 0x10u;  // 0074414A lea eax, [esp+0x10]
    c.ecx = c.esp;  // 0074414E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00744150 mov [esp+0x18], esp
    Push(c, c.eax);  // 00744154 push eax
    W32(c.esp + 0x34u, 0x11u);  // 00744155 mov dword ptr [esp+0x34], 0x11
    CallAt(c, 0x0011D5E0, 0x00744162);  // 0074415D call 0x0011D5E0
    Push(c, c.edi);  // 00744162 push edi
    CallAt(c, R32(0x922D2Cu), 0x00744169);  // 00744163 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 00744169 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0074416C lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 00744170 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744179);  // 00744174 call 0x0011D640
    Push(c, 0x81E528u);  // 00744179 push 0x81E528
    c.ecx = c.esp + 0x10u;  // 0074417E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00744187);  // 00744182 call 0x0011EB50
    Push(c, c.ecx);  // 00744187 push ecx
    c.edx = c.esp + 0x10u;  // 00744188 lea edx, [esp+0x10]
    c.ecx = c.esp;  // 0074418C mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0074418E mov [esp+0x18], esp
    Push(c, c.edx);  // 00744192 push edx
    W32(c.esp + 0x34u, 0x12u);  // 00744193 mov dword ptr [esp+0x34], 0x12
    CallAt(c, 0x0011D5E0, 0x007441A0);  // 0074419B call 0x0011D5E0
    Push(c, c.edi);  // 007441A0 push edi
    CallAt(c, R32(0x922C44u), 0x007441A7);  // 007441A1 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 007441A7 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 007441AA lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 007441AE mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x007441B7);  // 007441B2 call 0x0011D640
    Push(c, 0x81E478u);  // 007441B7 push 0x81E478
    c.ecx = c.esp + 0x10u;  // 007441BC lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007441C5);  // 007441C0 call 0x0011EB50
    Push(c, 0x0u);  // 007441C5 push 0x00
    Push(c, 0x0u);  // 007441C7 push 0x00
    Push(c, 0x0u);  // 007441C9 push 0x00
    c.eax = c.esp + 0x18u;  // 007441CB lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 007441CF push 0xD786B4C
    Push(c, c.eax);  // 007441D4 push eax
    W32(c.esp + 0x40u, 0x13u);  // 007441D5 mov dword ptr [esp+0x40], 0x13
    CallAt(c, R32(0x9221C4u), 0x007441E3);  // 007441DD call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007441E3 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 007441E6 lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 007441EA mov ebx, eax
    W32(c.esp + 0x2Cu, c.esi);  // 007441EC mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x007441F5);  // 007441F0 call 0x0011D640
    Push(c, 0x831E28u);  // 007441F5 push 0x831E28
    c.ecx = c.esp + 0x10u;  // 007441FA lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00744203);  // 007441FE call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00744203 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0xCu;  // 0074420B lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0074420F push ecx
    c.edx = c.esp + 0x1Cu;  // 00744210 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00744214 push edx
    Push(c, c.edi);  // 00744215 push edi
    W32(c.esp + 0x38u, 0x14u);  // 00744216 mov dword ptr [esp+0x38], 0x14
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0074421E movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00744224 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0074422A movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92261Cu), 0x00744236);  // 00744230 call [0x0092261C]
    c.ecx = R32(c.esp + 0x24u);  // 00744236 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 0074423A mov edx, [esp+0x28]
    c.eax = c.esp;  // 0074423E mov eax, esp
    W32(c.eax, c.ecx);  // 00744240 mov [eax], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00744242 mov ecx, [esp+0x2C]
    W32(c.eax + 0x4u, c.edx);  // 00744246 mov [eax+0x04], edx
    Push(c, c.ebx);  // 00744249 push ebx
    W32(c.eax + 0x8u, c.ecx);  // 0074424A mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x00744253);  // 0074424D call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 00744253 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00744256 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 0074425A mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744263);  // 0074425E call 0x0011D640
    Push(c, 0x831E28u);  // 00744263 push 0x831E28
    c.ecx = c.esp + 0x10u;  // 00744268 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00744271);  // 0074426C call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00744271 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0xCu;  // 00744279 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0074427D push edx
    c.eax = c.esp + 0x1Cu;  // 0074427E lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00744282 push eax
    Push(c, c.edi);  // 00744283 push edi
    W32(c.esp + 0x38u, 0x15u);  // 00744284 mov dword ptr [esp+0x38], 0x15
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0074428C movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00744292 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00744298 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x007442A4);  // 0074429E call [0x00922620]
    c.edx = R32(c.esp + 0x24u);  // 007442A4 mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 007442A8 mov eax, [esp+0x28]
    c.ecx = c.esp;  // 007442AC mov ecx, esp
    W32(c.ecx, c.edx);  // 007442AE mov [ecx], edx
    c.edx = R32(c.esp + 0x2Cu);  // 007442B0 mov edx, [esp+0x2C]
    W32(c.ecx + 0x4u, c.eax);  // 007442B4 mov [ecx+0x04], eax
    Push(c, c.ebx);  // 007442B7 push ebx
    W32(c.ecx + 0x8u, c.edx);  // 007442B8 mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x007442C1);  // 007442BB call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 007442C1 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 007442C4 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 007442C8 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x007442D1);  // 007442CC call 0x0011D640
    Push(c, 0x7F644Cu);  // 007442D1 push 0x7F644C
    c.ecx = c.esp + 0x10u;  // 007442D6 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007442DF);  // 007442DA call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 007442DF lea eax, [esp+0x0C]
    Push(c, c.eax);  // 007442E3 push eax
    Push(c, c.edi);  // 007442E4 push edi
    Push(c, c.ebx);  // 007442E5 push ebx
    W32(c.esp + 0x38u, 0x16u);  // 007442E6 mov dword ptr [esp+0x38], 0x16
    CallAt(c, R32(0x9224F8u), 0x007442F4);  // 007442EE call [0x009224F8]
    c.esp = c.esp + 0xCu;  // 007442F4 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 007442F7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 007442FB mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744304);  // 007442FF call 0x0011D640
    Push(c, 0x81E504u);  // 00744304 push 0x81E504
    c.ecx = c.esp + 0x10u;  // 00744309 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00744312);  // 0074430D call 0x0011EB50
    Push(c, 0x0u);  // 00744312 push 0x00
    Push(c, 0x0u);  // 00744314 push 0x00
    Push(c, 0x0u);  // 00744316 push 0x00
    c.ecx = c.esp + 0x18u;  // 00744318 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0074431C push 0xD786B4C
    Push(c, c.ecx);  // 00744321 push ecx
    W32(c.esp + 0x40u, 0x17u);  // 00744322 mov dword ptr [esp+0x40], 0x17
    CallAt(c, R32(0x9221C4u), 0x00744330);  // 0074432A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00744330 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00744333 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00744337 mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 00744339 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744342);  // 0074433D call 0x0011D640
    Push(c, 0x81EB44u);  // 00744342 push 0x81EB44
    c.ecx = c.esp + 0x10u;  // 00744347 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00744350);  // 0074434B call 0x0011EB50
    Push(c, c.ecx);  // 00744350 push ecx
    c.edx = c.esp + 0x10u;  // 00744351 lea edx, [esp+0x10]
    c.ecx = c.esp;  // 00744355 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00744357 mov [esp+0x18], esp
    Push(c, c.edx);  // 0074435B push edx
    W32(c.esp + 0x34u, 0x18u);  // 0074435C mov dword ptr [esp+0x34], 0x18
    CallAt(c, 0x0011D5E0, 0x00744369);  // 00744364 call 0x0011D5E0
    Push(c, c.edi);  // 00744369 push edi
    CallAt(c, R32(0x922D2Cu), 0x00744370);  // 0074436A call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 00744370 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00744373 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 00744377 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744380);  // 0074437B call 0x0011D640
    Push(c, 0x81E504u);  // 00744380 push 0x81E504
    c.ecx = c.esp + 0x10u;  // 00744385 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074438E);  // 00744389 call 0x0011EB50
    Push(c, c.ecx);  // 0074438E push ecx
    c.eax = c.esp + 0x10u;  // 0074438F lea eax, [esp+0x10]
    c.ecx = c.esp;  // 00744393 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00744395 mov [esp+0x18], esp
    Push(c, c.eax);  // 00744399 push eax
    W32(c.esp + 0x34u, 0x19u);  // 0074439A mov dword ptr [esp+0x34], 0x19
    CallAt(c, 0x0011D5E0, 0x007443A7);  // 007443A2 call 0x0011D5E0
    Push(c, c.edi);  // 007443A7 push edi
    CallAt(c, R32(0x922C44u), 0x007443AE);  // 007443A8 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 007443AE add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 007443B1 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 007443B5 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x007443BE);  // 007443B9 call 0x0011D640
    Push(c, 0x81E4F4u);  // 007443BE push 0x81E4F4
    c.ecx = c.esp + 0x10u;  // 007443C3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007443CC);  // 007443C7 call 0x0011EB50
    Push(c, 0x0u);  // 007443CC push 0x00
    Push(c, 0x0u);  // 007443CE push 0x00
    Push(c, 0x0u);  // 007443D0 push 0x00
    c.ecx = c.esp + 0x18u;  // 007443D2 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 007443D6 push 0xD786B4C
    Push(c, c.ecx);  // 007443DB push ecx
    W32(c.esp + 0x40u, 0x1Au);  // 007443DC mov dword ptr [esp+0x40], 0x1A
    CallAt(c, R32(0x9221C4u), 0x007443EA);  // 007443E4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007443EA add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 007443ED lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 007443F1 mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 007443F3 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x007443FC);  // 007443F7 call 0x0011D640
    Push(c, 0x81EB34u);  // 007443FC push 0x81EB34
    c.ecx = c.esp + 0x10u;  // 00744401 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074440A);  // 00744405 call 0x0011EB50
    Push(c, c.ecx);  // 0074440A push ecx
    c.edx = c.esp + 0x10u;  // 0074440B lea edx, [esp+0x10]
    c.ecx = c.esp;  // 0074440F mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00744411 mov [esp+0x18], esp
    Push(c, c.edx);  // 00744415 push edx
    W32(c.esp + 0x34u, 0x1Bu);  // 00744416 mov dword ptr [esp+0x34], 0x1B
    CallAt(c, 0x0011D5E0, 0x00744423);  // 0074441E call 0x0011D5E0
    Push(c, c.edi);  // 00744423 push edi
    CallAt(c, R32(0x922D2Cu), 0x0074442A);  // 00744424 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 0074442A add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0074442D lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 00744431 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0074443A);  // 00744435 call 0x0011D640
    Push(c, 0x81E4F4u);  // 0074443A push 0x81E4F4
    c.ecx = c.esp + 0x10u;  // 0074443F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00744448);  // 00744443 call 0x0011EB50
    Push(c, c.ecx);  // 00744448 push ecx
    c.eax = c.esp + 0x10u;  // 00744449 lea eax, [esp+0x10]
    c.ecx = c.esp;  // 0074444D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0074444F mov [esp+0x18], esp
    Push(c, c.eax);  // 00744453 push eax
    W32(c.esp + 0x34u, 0x1Cu);  // 00744454 mov dword ptr [esp+0x34], 0x1C
    CallAt(c, 0x0011D5E0, 0x00744461);  // 0074445C call 0x0011D5E0
    Push(c, c.edi);  // 00744461 push edi
    CallAt(c, R32(0x922C44u), 0x00744468);  // 00744462 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00744468 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0074446B lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 0074446F mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744478);  // 00744473 call 0x0011D640
    Push(c, 0x81E468u);  // 00744478 push 0x81E468
    c.ecx = c.esp + 0x10u;  // 0074447D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00744486);  // 00744481 call 0x0011EB50
    Push(c, 0x0u);  // 00744486 push 0x00
    Push(c, 0x0u);  // 00744488 push 0x00
    Push(c, 0x0u);  // 0074448A push 0x00
    c.ecx = c.esp + 0x18u;  // 0074448C lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00744490 push 0xD786B4C
    Push(c, c.ecx);  // 00744495 push ecx
    W32(c.esp + 0x40u, 0x1Du);  // 00744496 mov dword ptr [esp+0x40], 0x1D
    CallAt(c, R32(0x9221C4u), 0x007444A4);  // 0074449E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007444A4 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 007444A7 lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 007444AB mov ebx, eax
    W32(c.esp + 0x2Cu, c.esi);  // 007444AD mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x007444B6);  // 007444B1 call 0x0011D640
    Push(c, 0x831E28u);  // 007444B6 push 0x831E28
    c.ecx = c.esp + 0x10u;  // 007444BB lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007444C4);  // 007444BF call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 007444C4 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0xCu;  // 007444CC lea edx, [esp+0x0C]
    Push(c, c.edx);  // 007444D0 push edx
    c.eax = c.esp + 0x1Cu;  // 007444D1 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 007444D5 push eax
    Push(c, c.edi);  // 007444D6 push edi
    W32(c.esp + 0x38u, 0x1Eu);  // 007444D7 mov dword ptr [esp+0x38], 0x1E
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007444DF movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007444E5 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007444EB movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92261Cu), 0x007444F7);  // 007444F1 call [0x0092261C]
    c.edx = R32(c.esp + 0x24u);  // 007444F7 mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 007444FB mov eax, [esp+0x28]
    c.ecx = c.esp;  // 007444FF mov ecx, esp
    W32(c.ecx, c.edx);  // 00744501 mov [ecx], edx
    c.edx = R32(c.esp + 0x2Cu);  // 00744503 mov edx, [esp+0x2C]
    W32(c.ecx + 0x4u, c.eax);  // 00744507 mov [ecx+0x04], eax
    Push(c, c.ebx);  // 0074450A push ebx
    W32(c.ecx + 0x8u, c.edx);  // 0074450B mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x00744514);  // 0074450E call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 00744514 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00744517 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 0074451B mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744524);  // 0074451F call 0x0011D640
    Push(c, 0x831E28u);  // 00744524 push 0x831E28
    c.ecx = c.esp + 0x10u;  // 00744529 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00744532);  // 0074452D call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00744532 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0xCu;  // 0074453A lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0074453E push eax
    c.ecx = c.esp + 0x1Cu;  // 0074453F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00744543 push ecx
    Push(c, c.edi);  // 00744544 push edi
    W32(c.esp + 0x38u, 0x1Fu);  // 00744545 mov dword ptr [esp+0x38], 0x1F
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0074454D movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00744553 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00744559 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x00744565);  // 0074455F call [0x00922620]
    c.eax = R32(c.esp + 0x24u);  // 00744565 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 00744569 mov ecx, [esp+0x28]
    c.edx = c.esp;  // 0074456D mov edx, esp
    W32(c.edx, c.eax);  // 0074456F mov [edx], eax
    c.eax = R32(c.esp + 0x2Cu);  // 00744571 mov eax, [esp+0x2C]
    W32(c.edx + 0x4u, c.ecx);  // 00744575 mov [edx+0x04], ecx
    Push(c, c.ebx);  // 00744578 push ebx
    W32(c.edx + 0x8u, c.eax);  // 00744579 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x00744582);  // 0074457C call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 00744582 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00744585 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 00744589 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744592);  // 0074458D call 0x0011D640
    Push(c, 0x831E28u);  // 00744592 push 0x831E28
    c.ecx = c.esp + 0x10u;  // 00744597 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007445A0);  // 0074459B call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 007445A0 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 007445A4 push ecx
    Push(c, c.edi);  // 007445A5 push edi
    Push(c, c.ebx);  // 007445A6 push ebx
    W32(c.esp + 0x38u, 0x20u);  // 007445A7 mov dword ptr [esp+0x38], 0x20
    CallAt(c, R32(0x9224F8u), 0x007445B5);  // 007445AF call [0x009224F8]
    c.esp = c.esp + 0xCu;  // 007445B5 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 007445B8 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 007445BC mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x007445C5);  // 007445C0 call 0x0011D640
    Push(c, 0x81E4E4u);  // 007445C5 push 0x81E4E4
    c.ecx = c.esp + 0x10u;  // 007445CA lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007445D3);  // 007445CE call 0x0011EB50
    Push(c, 0x0u);  // 007445D3 push 0x00
    Push(c, 0x0u);  // 007445D5 push 0x00
    Push(c, 0x0u);  // 007445D7 push 0x00
    c.edx = c.esp + 0x18u;  // 007445D9 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 007445DD push 0xD786B4C
    Push(c, c.edx);  // 007445E2 push edx
    W32(c.esp + 0x40u, 0x21u);  // 007445E3 mov dword ptr [esp+0x40], 0x21
    CallAt(c, R32(0x9221C4u), 0x007445F1);  // 007445EB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007445F1 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 007445F4 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 007445F8 mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 007445FA mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744603);  // 007445FE call 0x0011D640
    Push(c, 0x81EB24u);  // 00744603 push 0x81EB24
    c.ecx = c.esp + 0x10u;  // 00744608 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00744611);  // 0074460C call 0x0011EB50
    Push(c, c.ecx);  // 00744611 push ecx
    c.eax = c.esp + 0x10u;  // 00744612 lea eax, [esp+0x10]
    c.ecx = c.esp;  // 00744616 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00744618 mov [esp+0x18], esp
    Push(c, c.eax);  // 0074461C push eax
    W32(c.esp + 0x34u, 0x22u);  // 0074461D mov dword ptr [esp+0x34], 0x22
    CallAt(c, 0x0011D5E0, 0x0074462A);  // 00744625 call 0x0011D5E0
    Push(c, c.edi);  // 0074462A push edi
    CallAt(c, R32(0x922D2Cu), 0x00744631);  // 0074462B call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 00744631 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00744634 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 00744638 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744641);  // 0074463C call 0x0011D640
    Push(c, 0x81E4E4u);  // 00744641 push 0x81E4E4
    c.ecx = c.esp + 0x10u;  // 00744646 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074464F);  // 0074464A call 0x0011EB50
    Push(c, c.ecx);  // 0074464F push ecx
    W32(c.esp + 0x30u, 0x23u);  // 00744650 mov dword ptr [esp+0x30], 0x23
    c.ecx = c.esp;  // 00744658 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0074465A mov [esp+0x18], esp
    c.edx = c.esp + 0x10u;  // 0074465E lea edx, [esp+0x10]
    Push(c, c.edx);  // 00744662 push edx
    CallAt(c, 0x0011D5E0, 0x00744668);  // 00744663 call 0x0011D5E0
    Push(c, c.edi);  // 00744668 push edi
    CallAt(c, R32(0x922C44u), 0x0074466F);  // 00744669 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0074466F add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00744672 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 00744676 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0074467F);  // 0074467A call 0x0011D640
    Push(c, 0x81E458u);  // 0074467F push 0x81E458
    c.ecx = c.esp + 0x10u;  // 00744684 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074468D);  // 00744688 call 0x0011EB50
    Push(c, 0x0u);  // 0074468D push 0x00
    Push(c, 0x0u);  // 0074468F push 0x00
    Push(c, 0x0u);  // 00744691 push 0x00
    c.eax = c.esp + 0x18u;  // 00744693 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00744697 push 0xD786B4C
    Push(c, c.eax);  // 0074469C push eax
    W32(c.esp + 0x40u, 0x24u);  // 0074469D mov dword ptr [esp+0x40], 0x24
    CallAt(c, R32(0x9221C4u), 0x007446AB);  // 007446A5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007446AB add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 007446AE lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 007446B2 mov ebx, eax
    W32(c.esp + 0x2Cu, c.esi);  // 007446B4 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x007446BD);  // 007446B8 call 0x0011D640
    Push(c, 0x831E28u);  // 007446BD push 0x831E28
    c.ecx = c.esp + 0x10u;  // 007446C2 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007446CB);  // 007446C6 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 007446CB movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0xCu;  // 007446D3 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 007446D7 push ecx
    c.edx = c.esp + 0x1Cu;  // 007446D8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 007446DC push edx
    Push(c, c.edi);  // 007446DD push edi
    W32(c.esp + 0x38u, 0x25u);  // 007446DE mov dword ptr [esp+0x38], 0x25
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007446E6 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007446EC movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007446F2 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92261Cu), 0x007446FE);  // 007446F8 call [0x0092261C]
    c.ecx = R32(c.esp + 0x24u);  // 007446FE mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 00744702 mov edx, [esp+0x28]
    c.eax = c.esp;  // 00744706 mov eax, esp
    W32(c.eax, c.ecx);  // 00744708 mov [eax], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 0074470A mov ecx, [esp+0x2C]
    W32(c.eax + 0x4u, c.edx);  // 0074470E mov [eax+0x04], edx
    Push(c, c.ebx);  // 00744711 push ebx
    W32(c.eax + 0x8u, c.ecx);  // 00744712 mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x0074471B);  // 00744715 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 0074471B add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0074471E lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 00744722 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0074472B);  // 00744726 call 0x0011D640
    Push(c, 0x831E28u);  // 0074472B push 0x831E28
    c.ecx = c.esp + 0x10u;  // 00744730 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00744739);  // 00744734 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00744739 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0xCu;  // 00744741 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00744745 push edx
    c.eax = c.esp + 0x1Cu;  // 00744746 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0074474A push eax
    Push(c, c.edi);  // 0074474B push edi
    W32(c.esp + 0x38u, 0x26u);  // 0074474C mov dword ptr [esp+0x38], 0x26
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00744754 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0074475A movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00744760 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x0074476C);  // 00744766 call [0x00922620]
    c.edx = R32(c.esp + 0x24u);  // 0074476C mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 00744770 mov eax, [esp+0x28]
    c.ecx = c.esp;  // 00744774 mov ecx, esp
    W32(c.ecx, c.edx);  // 00744776 mov [ecx], edx
    c.edx = R32(c.esp + 0x2Cu);  // 00744778 mov edx, [esp+0x2C]
    W32(c.ecx + 0x4u, c.eax);  // 0074477C mov [ecx+0x04], eax
    Push(c, c.ebx);  // 0074477F push ebx
    W32(c.ecx + 0x8u, c.edx);  // 00744780 mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x00744789);  // 00744783 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 00744789 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0074478C lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 00744790 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744799);  // 00744794 call 0x0011D640
    Push(c, 0x831E28u);  // 00744799 push 0x831E28
    c.ecx = c.esp + 0x10u;  // 0074479E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007447A7);  // 007447A2 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 007447A7 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 007447AB push eax
    Push(c, c.edi);  // 007447AC push edi
    Push(c, c.ebx);  // 007447AD push ebx
    W32(c.esp + 0x38u, 0x27u);  // 007447AE mov dword ptr [esp+0x38], 0x27
    CallAt(c, R32(0x9224F8u), 0x007447BC);  // 007447B6 call [0x009224F8]
    c.esp = c.esp + 0xCu;  // 007447BC add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 007447BF lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 007447C3 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x007447CC);  // 007447C7 call 0x0011D640
    Push(c, 0x81EB10u);  // 007447CC push 0x81EB10
    c.ecx = c.esp + 0x10u;  // 007447D1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007447DA);  // 007447D5 call 0x0011EB50
    c.edi = R32(0x922030u);  // 007447DA mov edi, [0x00922030]
    Push(c, c.ecx);  // 007447E0 push ecx
    c.edx = c.esp + 0x10u;  // 007447E1 lea edx, [esp+0x10]
    c.ecx = c.esp;  // 007447E5 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007447E7 mov [esp+0x18], esp
    Push(c, c.edx);  // 007447EB push edx
    W32(c.esp + 0x34u, 0x28u);  // 007447EC mov dword ptr [esp+0x34], 0x28
    c.edi = c.edi + 0x948u;  // 007447F4 add edi, 0x948
    CallAt(c, 0x0011D5E0, 0x007447FF);  // 007447FA call 0x0011D5E0
    c.eax = R32(c.edi);  // 007447FF mov eax, [edi]
    Push(c, c.eax);  // 00744801 push eax
    CallAt(c, R32(0x922D2Cu), 0x00744808);  // 00744802 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 00744808 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0074480B lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 0074480F mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744818);  // 00744813 call 0x0011D640
    Push(c, 0x81E514u);  // 00744818 push 0x81E514
    c.ecx = c.esp + 0x10u;  // 0074481D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00744826);  // 00744821 call 0x0011EB50
    c.edi = R32(0x922030u);  // 00744826 mov edi, [0x00922030]
    Push(c, c.ecx);  // 0074482C push ecx
    c.edx = c.esp + 0x10u;  // 0074482D lea edx, [esp+0x10]
    c.ecx = c.esp;  // 00744831 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00744833 mov [esp+0x18], esp
    Push(c, c.edx);  // 00744837 push edx
    W32(c.esp + 0x34u, 0x29u);  // 00744838 mov dword ptr [esp+0x34], 0x29
    c.edi = c.edi + 0x948u;  // 00744840 add edi, 0x948
    CallAt(c, 0x0011D5E0, 0x0074484B);  // 00744846 call 0x0011D5E0
    c.eax = R32(c.edi);  // 0074484B mov eax, [edi]
    Push(c, c.eax);  // 0074484D push eax
    CallAt(c, R32(0x922C44u), 0x00744854);  // 0074484E call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00744854 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00744857 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 0074485B mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744864);  // 0074485F call 0x0011D640
    Push(c, 0x81E4A8u);  // 00744864 push 0x81E4A8
    c.ecx = c.esp + 0x10u;  // 00744869 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00744872);  // 0074486D call 0x0011EB50
    Push(c, 0x0u);  // 00744872 push 0x00
    Push(c, 0x0u);  // 00744874 push 0x00
    Push(c, 0x0u);  // 00744876 push 0x00
    c.ecx = c.esp + 0x18u;  // 00744878 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0074487C push 0xD786B4C
    Push(c, c.ecx);  // 00744881 push ecx
    W32(c.esp + 0x40u, 0x2Au);  // 00744882 mov dword ptr [esp+0x40], 0x2A
    CallAt(c, R32(0x9221C4u), 0x00744890);  // 0074488A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00744890 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00744893 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00744897 mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 00744899 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x007448A2);  // 0074489D call 0x0011D640
    Push(c, 0x831E28u);  // 007448A2 push 0x831E28
    c.ecx = c.esp + 0x10u;  // 007448A7 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007448B0);  // 007448AB call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 007448B0 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(0x922030u);  // 007448B8 mov edx, [0x00922030]
    W32(c.esp + 0x2Cu, 0x2Bu);  // 007448BE mov dword ptr [esp+0x2C], 0x2B
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 007448C6 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 007448CC movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 007448D2 movss [esp+0x20], xmm0
    c.eax = R32(c.edx + 0x948u);  // 007448D8 mov eax, [edx+0x948]
    c.ecx = c.esp + 0xCu;  // 007448DE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 007448E2 push ecx
    c.edx = c.esp + 0x1Cu;  // 007448E3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 007448E7 push edx
    Push(c, c.eax);  // 007448E8 push eax
    CallAt(c, R32(0x92261Cu), 0x007448EF);  // 007448E9 call [0x0092261C]
    c.ecx = R32(c.esp + 0x24u);  // 007448EF mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 007448F3 mov edx, [esp+0x28]
    c.eax = c.esp;  // 007448F7 mov eax, esp
    W32(c.eax, c.ecx);  // 007448F9 mov [eax], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 007448FB mov ecx, [esp+0x2C]
    W32(c.eax + 0x4u, c.edx);  // 007448FF mov [eax+0x04], edx
    Push(c, c.edi);  // 00744902 push edi
    W32(c.eax + 0x8u, c.ecx);  // 00744903 mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x0074490C);  // 00744906 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 0074490C add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0074490F lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 00744913 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0074491C);  // 00744917 call 0x0011D640
    Push(c, 0x831E28u);  // 0074491C push 0x831E28
    c.ecx = c.esp + 0x10u;  // 00744921 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0074492A);  // 00744925 call 0x0011EB50
    c.edx = R32(0x922030u);  // 0074492A mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x948u);  // 00744930 mov eax, [edx+0x948]
    LoadSS(c, 0, R32(0x922EB8u));  // 00744936 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0xCu;  // 0074493E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00744942 push ecx
    c.edx = c.esp + 0x1Cu;  // 00744943 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00744947 push edx
    Push(c, c.eax);  // 00744948 push eax
    W32(c.esp + 0x38u, 0x2Cu);  // 00744949 mov dword ptr [esp+0x38], 0x2C
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00744951 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00744957 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0074495D movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x00744969);  // 00744963 call [0x00922620]
    c.ecx = R32(c.esp + 0x24u);  // 00744969 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 0074496D mov edx, [esp+0x28]
    c.eax = c.esp;  // 00744971 mov eax, esp
    W32(c.eax, c.ecx);  // 00744973 mov [eax], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00744975 mov ecx, [esp+0x2C]
    W32(c.eax + 0x4u, c.edx);  // 00744979 mov [eax+0x04], edx
    Push(c, c.edi);  // 0074497C push edi
    W32(c.eax + 0x8u, c.ecx);  // 0074497D mov [eax+0x08], ecx
    CallAt(c, R32(0x922BA4u), 0x00744986);  // 00744980 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 00744986 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00744989 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 0074498D mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744996);  // 00744991 call 0x0011D640
    Push(c, 0x831E28u);  // 00744996 push 0x831E28
    c.ecx = c.esp + 0x10u;  // 0074499B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007449A4);  // 0074499F call 0x0011EB50
    c.edx = R32(0x922030u);  // 007449A4 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x948u);  // 007449AA mov eax, [edx+0x948]
    c.ecx = c.esp + 0xCu;  // 007449B0 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 007449B4 push ecx
    Push(c, c.eax);  // 007449B5 push eax
    Push(c, c.edi);  // 007449B6 push edi
    W32(c.esp + 0x38u, 0x2Du);  // 007449B7 mov dword ptr [esp+0x38], 0x2D
    CallAt(c, R32(0x9224F8u), 0x007449C5);  // 007449BF call [0x009224F8]
    c.esp = c.esp + 0xCu;  // 007449C5 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 007449C8 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 007449CC mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x007449D5);  // 007449D0 call 0x0011D640
    c.edx = R32(0x922030u);  // 007449D5 mov edx, [0x00922030]
    c.ebx = R32(c.edx + 0x948u);  // 007449DB mov ebx, [edx+0x948]
    Push(c, 0x10u);  // 007449E1 push 0x10
    CallAt(c, R32(0x922928u), 0x007449E9);  // 007449E3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007449E9 add esp, 0x04
    if (c.eax != 0) {  // 007449EE jz 0x00744A05
        W32(c.eax, 0x7F4A28u);  // 007449F0 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x741DB0u);  // 007449F6 mov dword ptr [eax+0x04], 0x741DB0
        W32(c.eax + 0x8u, c.ebx);  // 007449FD mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.edi);  // 00744A00 mov [eax+0x0C], edi
        goto loc_00744A07;  // 00744A03 jmp 0x00744A07
    }
    c.eax = 0u;  // 00744A05 xor eax, eax
loc_00744A07:
    Push(c, 0x0u);  // 00744A07 push 0x00
    Push(c, c.eax);  // 00744A09 push eax
    Push(c, c.ebx);  // 00744A0A push ebx
    Push(c, 0x0u);  // 00744A0B push 0x00
    Push(c, 0x0u);  // 00744A0D push 0x00
    Push(c, 0x0u);  // 00744A0F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00744A17);  // 00744A11 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00744A17 add esp, 0x18
    Push(c, 0x81E498u);  // 00744A1A push 0x81E498
    c.ecx = c.esp + 0x10u;  // 00744A1F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00744A28);  // 00744A23 call 0x0011EB50
    Push(c, 0x0u);  // 00744A28 push 0x00
    Push(c, 0x0u);  // 00744A2A push 0x00
    Push(c, 0x0u);  // 00744A2C push 0x00
    c.eax = c.esp + 0x18u;  // 00744A2E lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00744A32 push 0xD786B4C
    Push(c, c.eax);  // 00744A37 push eax
    W32(c.esp + 0x40u, 0x2Eu);  // 00744A38 mov dword ptr [esp+0x40], 0x2E
    CallAt(c, R32(0x9221C4u), 0x00744A46);  // 00744A40 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00744A46 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00744A49 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00744A4D mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 00744A4F mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744A58);  // 00744A53 call 0x0011D640
    Push(c, 0x831E28u);  // 00744A58 push 0x831E28
    c.ecx = c.esp + 0x10u;  // 00744A5D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00744A66);  // 00744A61 call 0x0011EB50
    c.ecx = R32(0x922030u);  // 00744A66 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 00744A6C mov eax, [ecx+0x908]
    LoadSS(c, 0, R32(0x922EB8u));  // 00744A72 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0xCu;  // 00744A7A lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00744A7E push edx
    c.ecx = c.esp + 0x1Cu;  // 00744A7F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00744A83 push ecx
    Push(c, c.eax);  // 00744A84 push eax
    W32(c.esp + 0x38u, 0x2Fu);  // 00744A85 mov dword ptr [esp+0x38], 0x2F
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00744A8D movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00744A93 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00744A99 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92261Cu), 0x00744AA5);  // 00744A9F call [0x0092261C]
    c.eax = R32(c.esp + 0x24u);  // 00744AA5 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 00744AA9 mov ecx, [esp+0x28]
    c.edx = c.esp;  // 00744AAD mov edx, esp
    W32(c.edx, c.eax);  // 00744AAF mov [edx], eax
    c.eax = R32(c.esp + 0x2Cu);  // 00744AB1 mov eax, [esp+0x2C]
    W32(c.edx + 0x4u, c.ecx);  // 00744AB5 mov [edx+0x04], ecx
    Push(c, c.edi);  // 00744AB8 push edi
    W32(c.edx + 0x8u, c.eax);  // 00744AB9 mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x00744AC2);  // 00744ABC call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 00744AC2 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00744AC5 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 00744AC9 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744AD2);  // 00744ACD call 0x0011D640
    Push(c, 0x831E28u);  // 00744AD2 push 0x831E28
    c.ecx = c.esp + 0x10u;  // 00744AD7 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00744AE0);  // 00744ADB call 0x0011EB50
    c.ecx = R32(0x922030u);  // 00744AE0 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 00744AE6 mov eax, [ecx+0x908]
    LoadSS(c, 0, R32(0x922EB8u));  // 00744AEC movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0xCu;  // 00744AF4 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00744AF8 push edx
    c.ecx = c.esp + 0x1Cu;  // 00744AF9 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00744AFD push ecx
    Push(c, c.eax);  // 00744AFE push eax
    W32(c.esp + 0x38u, 0x30u);  // 00744AFF mov dword ptr [esp+0x38], 0x30
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00744B07 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00744B0D movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00744B13 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x00744B1F);  // 00744B19 call [0x00922620]
    c.eax = R32(c.esp + 0x24u);  // 00744B1F mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 00744B23 mov ecx, [esp+0x28]
    c.edx = c.esp;  // 00744B27 mov edx, esp
    W32(c.edx, c.eax);  // 00744B29 mov [edx], eax
    c.eax = R32(c.esp + 0x2Cu);  // 00744B2B mov eax, [esp+0x2C]
    W32(c.edx + 0x4u, c.ecx);  // 00744B2F mov [edx+0x04], ecx
    Push(c, c.edi);  // 00744B32 push edi
    W32(c.edx + 0x8u, c.eax);  // 00744B33 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x00744B3C);  // 00744B36 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 00744B3C add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00744B3F lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 00744B43 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744B4C);  // 00744B47 call 0x0011D640
    Push(c, 0x831E28u);  // 00744B4C push 0x831E28
    c.ecx = c.esp + 0x10u;  // 00744B51 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00744B5A);  // 00744B55 call 0x0011EB50
    c.ecx = R32(0x922030u);  // 00744B5A mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 00744B60 mov eax, [ecx+0x908]
    c.edx = c.esp + 0xCu;  // 00744B66 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00744B6A push edx
    Push(c, c.eax);  // 00744B6B push eax
    Push(c, c.edi);  // 00744B6C push edi
    W32(c.esp + 0x38u, 0x31u);  // 00744B6D mov dword ptr [esp+0x38], 0x31
    CallAt(c, R32(0x9224F8u), 0x00744B7B);  // 00744B75 call [0x009224F8]
    c.esp = c.esp + 0xCu;  // 00744B7B add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00744B7E lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 00744B82 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744B8B);  // 00744B86 call 0x0011D640
    c.eax = R32(0x922030u);  // 00744B8B mov eax, [0x00922030]
    c.ebx = R32(c.eax + 0x908u);  // 00744B90 mov ebx, [eax+0x908]
    Push(c, 0x10u);  // 00744B96 push 0x10
    CallAt(c, R32(0x922928u), 0x00744B9E);  // 00744B98 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00744B9E add esp, 0x04
    if (c.eax != 0) {  // 00744BA3 jz 0x00744BBA
        W32(c.eax, 0x7F4A28u);  // 00744BA5 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x741DB0u);  // 00744BAB mov dword ptr [eax+0x04], 0x741DB0
        W32(c.eax + 0x8u, c.ebx);  // 00744BB2 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.edi);  // 00744BB5 mov [eax+0x0C], edi
        goto loc_00744BBC;  // 00744BB8 jmp 0x00744BBC
    }
    c.eax = 0u;  // 00744BBA xor eax, eax
loc_00744BBC:
    Push(c, 0x0u);  // 00744BBC push 0x00
    Push(c, c.eax);  // 00744BBE push eax
    Push(c, c.ebx);  // 00744BBF push ebx
    Push(c, 0x0u);  // 00744BC0 push 0x00
    Push(c, 0x0u);  // 00744BC2 push 0x00
    Push(c, 0x0u);  // 00744BC4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00744BCC);  // 00744BC6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00744BCC add esp, 0x18
    Push(c, 0x815EC8u);  // 00744BCF push 0x815EC8
    c.ecx = c.esp + 0x10u;  // 00744BD4 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00744BDD);  // 00744BD8 call 0x0011EB50
    Push(c, 0x0u);  // 00744BDD push 0x00
    Push(c, 0x0u);  // 00744BDF push 0x00
    Push(c, 0x0u);  // 00744BE1 push 0x00
    c.ecx = c.esp + 0x18u;  // 00744BE3 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00744BE7 push 0xD786B4C
    Push(c, c.ecx);  // 00744BEC push ecx
    W32(c.esp + 0x40u, 0x32u);  // 00744BED mov dword ptr [esp+0x40], 0x32
    CallAt(c, R32(0x9221C4u), 0x00744BFB);  // 00744BF5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00744BFB add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00744BFE lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00744C02 mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 00744C04 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744C0D);  // 00744C08 call 0x0011D640
    Push(c, 0x815EC8u);  // 00744C0D push 0x815EC8
    c.ecx = c.esp + 0x10u;  // 00744C12 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00744C1B);  // 00744C16 call 0x0011EB50
    Push(c, c.ecx);  // 00744C1B push ecx
    c.edx = c.esp + 0x10u;  // 00744C1C lea edx, [esp+0x10]
    c.ecx = c.esp;  // 00744C20 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00744C22 mov [esp+0x18], esp
    Push(c, c.edx);  // 00744C26 push edx
    W32(c.esp + 0x34u, 0x33u);  // 00744C27 mov dword ptr [esp+0x34], 0x33
    CallAt(c, 0x0011D5E0, 0x00744C34);  // 00744C2F call 0x0011D5E0
    Push(c, c.edi);  // 00744C34 push edi
    CallAt(c, R32(0x922C44u), 0x00744C3B);  // 00744C35 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00744C3B add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00744C3E lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 00744C42 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744C4B);  // 00744C46 call 0x0011D640
    Push(c, 0x81E4DCu);  // 00744C4B push 0x81E4DC
    c.ecx = c.esp + 0x10u;  // 00744C50 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00744C59);  // 00744C54 call 0x0011EB50
    Push(c, 0x0u);  // 00744C59 push 0x00
    Push(c, 0x0u);  // 00744C5B push 0x00
    Push(c, 0x0u);  // 00744C5D push 0x00
    c.eax = c.esp + 0x18u;  // 00744C5F lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00744C63 push 0xD786B4C
    Push(c, c.eax);  // 00744C68 push eax
    W32(c.esp + 0x40u, 0x34u);  // 00744C69 mov dword ptr [esp+0x40], 0x34
    CallAt(c, R32(0x9221C4u), 0x00744C77);  // 00744C71 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00744C77 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00744C7A lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00744C7E mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 00744C80 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744C89);  // 00744C84 call 0x0011D640
    Push(c, 0x81E4DCu);  // 00744C89 push 0x81E4DC
    c.ecx = c.esp + 0x10u;  // 00744C8E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00744C97);  // 00744C92 call 0x0011EB50
    Push(c, c.ecx);  // 00744C97 push ecx
    c.edx = c.esp + 0x10u;  // 00744C98 lea edx, [esp+0x10]
    c.ecx = c.esp;  // 00744C9C mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00744C9E mov [esp+0x18], esp
    Push(c, c.edx);  // 00744CA2 push edx
    W32(c.esp + 0x34u, 0x35u);  // 00744CA3 mov dword ptr [esp+0x34], 0x35
    CallAt(c, 0x0011D5E0, 0x00744CB0);  // 00744CAB call 0x0011D5E0
    Push(c, c.edi);  // 00744CB0 push edi
    CallAt(c, R32(0x922C44u), 0x00744CB7);  // 00744CB1 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00744CB7 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00744CBA lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 00744CBE mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744CC7);  // 00744CC2 call 0x0011D640
    Push(c, 0x81E4D4u);  // 00744CC7 push 0x81E4D4
    c.ecx = c.esp + 0x10u;  // 00744CCC lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00744CD5);  // 00744CD0 call 0x0011EB50
    W32(c.esp + 0x2Cu, 0x36u);  // 00744CD5 mov dword ptr [esp+0x2C], 0x36
    Push(c, 0x0u);  // 00744CDD push 0x00
    Push(c, 0x0u);  // 00744CDF push 0x00
    Push(c, 0x0u);  // 00744CE1 push 0x00
    c.eax = c.esp + 0x18u;  // 00744CE3 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00744CE7 push 0xD786B4C
    Push(c, c.eax);  // 00744CEC push eax
    CallAt(c, R32(0x9221C4u), 0x00744CF3);  // 00744CED call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00744CF3 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00744CF6 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00744CFA mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 00744CFC mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744D05);  // 00744D00 call 0x0011D640
    Push(c, 0x81E4D4u);  // 00744D05 push 0x81E4D4
    c.ecx = c.esp + 0x10u;  // 00744D0A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00744D13);  // 00744D0E call 0x0011EB50
    Push(c, c.ecx);  // 00744D13 push ecx
    c.edx = c.esp + 0x10u;  // 00744D14 lea edx, [esp+0x10]
    c.ecx = c.esp;  // 00744D18 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00744D1A mov [esp+0x18], esp
    Push(c, c.edx);  // 00744D1E push edx
    W32(c.esp + 0x34u, 0x37u);  // 00744D1F mov dword ptr [esp+0x34], 0x37
    CallAt(c, 0x0011D5E0, 0x00744D2C);  // 00744D27 call 0x0011D5E0
    Push(c, c.edi);  // 00744D2C push edi
    CallAt(c, R32(0x922C44u), 0x00744D33);  // 00744D2D call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00744D33 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00744D36 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 00744D3A mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744D43);  // 00744D3E call 0x0011D640
    Push(c, 0x81EB08u);  // 00744D43 push 0x81EB08
    c.ecx = c.esp + 0x10u;  // 00744D48 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00744D51);  // 00744D4C call 0x0011EB50
    Push(c, 0x0u);  // 00744D51 push 0x00
    Push(c, 0x0u);  // 00744D53 push 0x00
    Push(c, 0x0u);  // 00744D55 push 0x00
    c.eax = c.esp + 0x18u;  // 00744D57 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00744D5B push 0xD786B4C
    Push(c, c.eax);  // 00744D60 push eax
    W32(c.esp + 0x40u, 0x38u);  // 00744D61 mov dword ptr [esp+0x40], 0x38
    CallAt(c, R32(0x9221C4u), 0x00744D6F);  // 00744D69 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00744D6F add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00744D72 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00744D76 mov edi, eax
    W32(c.esp + 0x2Cu, c.esi);  // 00744D78 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744D81);  // 00744D7C call 0x0011D640
    Push(c, 0x81EB08u);  // 00744D81 push 0x81EB08
    c.ecx = c.esp + 0x14u;  // 00744D86 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00744D8F);  // 00744D8A call 0x0011EB50
    Push(c, c.ecx);  // 00744D8F push ecx
    c.edx = c.esp + 0x14u;  // 00744D90 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00744D94 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00744D96 mov [esp+0x18], esp
    Push(c, c.edx);  // 00744D9A push edx
    W32(c.esp + 0x34u, 0x39u);  // 00744D9B mov dword ptr [esp+0x34], 0x39
    CallAt(c, 0x0011D5E0, 0x00744DA8);  // 00744DA3 call 0x0011D5E0
    Push(c, c.edi);  // 00744DA8 push edi
    CallAt(c, R32(0x922C44u), 0x00744DAF);  // 00744DA9 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00744DAF add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00744DB2 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.esi);  // 00744DB6 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00744DBF);  // 00744DBA call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 00744DBF mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 00744DC3 pop edi
    c.esi = Pop(c);  // 00744DC4 pop esi
    W32(c.fs_base, c.ecx);  // 00744DC5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00744DCC pop ebx
    c.esp = c.esp + 0x24u;  // 00744DCD add esp, 0x24
    return Ret(c);  // 00744DD0 ret
}

// LevelScript_eilendorf_CallFunctionByHash (0075D7D0): calls Scr_StartThreadFunctor1, Scr_StartThread_ent_ent_i_PROLOGUE, Scr_StartThreadFunctor1 (7 times), Scr_StartThread_ent_i_ent_PROLOGUE, Scr_StartThread_ent_ent_PROLOGUE, Scr_StartThreadFunctor1 (2 times); threads of BroScr_SetupStackers, Bro__treefall_callbacked__treefall, Bro__spawner_gmi__KillFriends_MissionFail_OnDamage, Bro__spawner_gmi__KillFriends_Damage_Think, Bro_eilendorf__spawn_cemetary_guys, Bro_eilendorf__cemetary_germans2a_trigger, Bro_eilendorf__right_nb_approach2, Bro_eilendorf__spawn_trench3a_guys, Bro_eilendorf__spawn_cemetary5, Bro_eilendorf__last_bunker_downstairs, Bro_eilendorf__last_bunker_exit, Bro_eilendorf__spawn_cemetary4, Bro_eilendorf__sherman_proximity_trigger, Bro_eilendorf__left_nb_approach2, Bro__window_gmi__new_window_break, Bro_eilendorf__north_trench_trig4b, Bro__spawner_gmi__Allies_Death, BroScr_WindowBreakSetup, Bro_eilendorf__last_bunker_approach, Bro_eilendorf__leaving_last_bunker, BroScr_AiSpawnInit, Bro_eilendorf__left_nb_approach, Bro__util__Switch_Music, Bro_eilendorf__north_trench_trig6, Bro_eilendorf__north_trench_trig5, BroScr_SetupSpawnerTriggers, BroScr_SetupExploders, BroScr_PanzerfaustAmmoBox, Bro__spawner_gmi__KillFriends_MissionFail_OnDeath, Bro_eilendorf__right_nb_approach, Bro_eilendorf__spawn_trench1_guys, BroScr_MgUserGoToNode, BroScr_EmptyFunc, Bro_eilendorf__spawn_trench1b_guys, Bro__spawner_gmi__tanksquish, BroScr_SetupStackers_2, Bro__spawner_gmi__friendly_wave_callback, Bro_eilendorf__event4_rally_area, Bro_eilendorf__trench3_start, Bro_eilendorf__north_trench_fight3_auto_on, Bro_eilendorf__center_nb_approach, Bro_eilendorf__block_cemetery, Bro__spawner_gmi__Axis_Death, Bro_eilendorf__last_bunker_entry, Bro_eilendorf__spawn_lb_down_germans1, Bro_eilendorf__last_bunker_downstairs2, BroScr_DeleteEnt, BroScr_GetGameSkill
void LevelScript_eilendorf_CallFunctionByHash(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 0075D7D0 mov eax, [esp+0x04]
    if (c.eax <= 0x5A2DAF43u) {  // 0075D7D9 jnbe 0x0075DB54
        if (c.eax != 0x5A2DAF43u) {  // 0075D7DF jz 0x0075DB42
            if (c.eax <= 0x3628E4EBu) {  // 0075D7EA jnbe 0x0075D9B6
                if (c.eax != 0x3628E4EBu) {  // 0075D7F0 jz 0x0075D981
                    if (c.eax <= 0x1A91B003u) {  // 0075D7FB jnbe 0x0075D8E1
                        if (c.eax != 0x1A91B003u) {  // 0075D801 jz 0x0075D8CF
                            if (c.eax <= 0xBC95135u) {  // 0075D80C jnbe 0x0075D871
                                if (c.eax != 0xBC95135u) {  // 0075D80E jz 0x0075D85A
                                    if (c.eax != 0x24380Au) {  // 0075D815 jz 0x0075D848
                                        if (c.eax != 0x3305D88u) {  // 0075D81C jz 0x0075D836
                                            if (c.eax != 0x515C11Cu) goto loc_0075DE6A;  // 0075D823 jnz 0x0075DE6A
                                            Push(c, c.ecx);  // 0075D829 push ecx
                                            c.eax = c.esp;  // 0075D82A mov eax, esp
                                            Push(c, 0x14F560u);  // 0075D82C push 0x14F560
                                            goto loc_0075DE96;  // 0075D831 jmp 0x0075DE96
                                        }
                                        c.edx = c.esp + 0xCu;  // 0075D836 lea edx, [esp+0x0C]
                                        Push(c, c.edx);  // 0075D83A push edx
                                        Push(c, c.ecx);  // 0075D83B push ecx
                                        c.eax = c.esp;  // 0075D83C mov eax, esp
                                        Push(c, 0x1288E0u);  // 0075D83E push 0x1288E0
                                        goto loc_0075DE43;  // 0075D843 jmp 0x0075DE43
                                    }
                                    c.edx = c.esp + 0xCu;  // 0075D848 lea edx, [esp+0x0C]
                                    Push(c, c.edx);  // 0075D84C push edx
                                    Push(c, c.ecx);  // 0075D84D push ecx
                                    c.eax = c.esp;  // 0075D84E mov eax, esp
                                    Push(c, 0x19B6B0u);  // 0075D850 push 0x19B6B0
                                    goto loc_0075DE43;  // 0075D855 jmp 0x0075DE43
                                }
                                c.eax = c.esp + 0xCu;  // 0075D85A lea eax, [esp+0x0C]
                                Push(c, c.eax);  // 0075D85E push eax
                                c.ecx = c.esp + 0x8u;  // 0075D85F lea ecx, [esp+0x08]
                                Push(c, c.ecx);  // 0075D863 push ecx
                                Push(c, c.ecx);  // 0075D864 push ecx
                                c.eax = c.esp;  // 0075D865 mov eax, esp
                                Push(c, 0x19B540u);  // 0075D867 push 0x19B540
                                goto loc_0075DD01;  // 0075D86C jmp 0x0075DD01
                            }
                            if (c.eax != 0xF55E602u) {  // 0075D876 jz 0x0075D8BD
                                if (c.eax != 0x10DAE86Au) {  // 0075D87D jz 0x0075D89C
                                    if (c.eax != 0x1130C75Au) goto loc_0075DE6A;  // 0075D884 jnz 0x0075DE6A
                                    c.eax = c.esp + 0xCu;  // 0075D88A lea eax, [esp+0x0C]
                                    Push(c, c.eax);  // 0075D88E push eax
                                    Push(c, c.ecx);  // 0075D88F push ecx
                                    c.eax = c.esp;  // 0075D890 mov eax, esp
                                    Push(c, 0x75CA20u);  // 0075D892 push 0x75CA20
                                    goto loc_0075DE43;  // 0075D897 jmp 0x0075DE43
                                }
                                c.edx = R32(c.esp + 0x8u);  // 0075D89C mov edx, [esp+0x08]
                                Push(c, c.ecx);  // 0075D8A0 push ecx
                                c.eax = c.esp;  // 0075D8A1 mov eax, esp
                                Push(c, 0x74AD70u);  // 0075D8A3 push 0x74AD70
                                Push(c, 0x0u);  // 0075D8A8 push 0x00
                                Push(c, 0x0u);  // 0075D8AA push 0x00
                                Push(c, 0x0u);  // 0075D8AC push 0x00
                                Push(c, 0x0u);  // 0075D8AE push 0x00
                                W32(c.eax, c.edx);  // 0075D8B0 mov [eax], edx
                                CallAt(c, 0x0011A910, 0x0075D8B7);  // 0075D8B2 call 0x0011A910
                                c.esp = c.esp + 0x18u;  // 0075D8B7 add esp, 0x18
                                SetLow8(c.eax, 0x1u);  // 0075D8BA mov al, 0x01
                                return Ret(c);  // 0075D8BC ret
                            }
                            c.eax = c.esp + 0xCu;  // 0075D8BD lea eax, [esp+0x0C]
                            Push(c, c.eax);  // 0075D8C1 push eax
                            Push(c, c.ecx);  // 0075D8C2 push ecx
                            c.eax = c.esp;  // 0075D8C3 mov eax, esp
                            Push(c, 0x73FBF0u);  // 0075D8C5 push 0x73FBF0
                            goto loc_0075DE43;  // 0075D8CA jmp 0x0075DE43
                        }
                        c.edx = c.esp + 0xCu;  // 0075D8CF lea edx, [esp+0x0C]
                        Push(c, c.edx);  // 0075D8D3 push edx
                        Push(c, c.ecx);  // 0075D8D4 push ecx
                        c.eax = c.esp;  // 0075D8D5 mov eax, esp
                        Push(c, 0x74BFF0u);  // 0075D8D7 push 0x74BFF0
                        goto loc_0075DE43;  // 0075D8DC jmp 0x0075DE43
                    }
                    if (c.eax <= 0x29C0917Bu) {  // 0075D8E6 jnbe 0x0075D94B
                        if (c.eax != 0x29C0917Bu) {  // 0075D8E8 jz 0x0075D939
                            if (c.eax != 0x1F8F97E5u) {  // 0075D8EF jz 0x0075D927
                                if (c.eax != 0x2692F83Cu) {  // 0075D8F6 jz 0x0075D915
                                    if (c.eax != 0x29C0917Au) goto loc_0075DE6A;  // 0075D8FD jnz 0x0075DE6A
                                    c.edx = c.esp + 0xCu;  // 0075D903 lea edx, [esp+0x0C]
                                    Push(c, c.edx);  // 0075D907 push edx
                                    Push(c, c.ecx);  // 0075D908 push ecx
                                    c.eax = c.esp;  // 0075D909 mov eax, esp
                                    Push(c, 0x73F430u);  // 0075D90B push 0x73F430
                                    goto loc_0075DE43;  // 0075D910 jmp 0x0075DE43
                                }
                                c.edx = c.esp + 0xCu;  // 0075D915 lea edx, [esp+0x0C]
                                Push(c, c.edx);  // 0075D919 push edx
                                Push(c, c.ecx);  // 0075D91A push ecx
                                c.eax = c.esp;  // 0075D91B mov eax, esp
                                Push(c, 0x73F7F0u);  // 0075D91D push 0x73F7F0
                                goto loc_0075DE43;  // 0075D922 jmp 0x0075DE43
                            }
                            c.edx = c.esp + 0xCu;  // 0075D927 lea edx, [esp+0x0C]
                            Push(c, c.edx);  // 0075D92B push edx
                            Push(c, c.ecx);  // 0075D92C push ecx
                            c.eax = c.esp;  // 0075D92D mov eax, esp
                            Push(c, 0x73F890u);  // 0075D92F push 0x73F890
                            goto loc_0075DE43;  // 0075D934 jmp 0x0075DE43
                        }
                        c.edx = c.esp + 0xCu;  // 0075D939 lea edx, [esp+0x0C]
                        Push(c, c.edx);  // 0075D93D push edx
                        Push(c, c.ecx);  // 0075D93E push ecx
                        c.eax = c.esp;  // 0075D93F mov eax, esp
                        Push(c, 0x73F3E0u);  // 0075D941 push 0x73F3E0
                        goto loc_0075DE43;  // 0075D946 jmp 0x0075DE43
                    }
                    if (c.eax != 0x2D0458F9u) {  // 0075D950 jz 0x0075D96F
                        if (c.eax != 0x2FA8F8E9u) goto loc_0075DE6A;  // 0075D957 jnz 0x0075DE6A
                        c.edx = c.esp + 0xCu;  // 0075D95D lea edx, [esp+0x0C]
                        Push(c, c.edx);  // 0075D961 push edx
                        Push(c, c.ecx);  // 0075D962 push ecx
                        c.eax = c.esp;  // 0075D963 mov eax, esp
                        Push(c, 0x7460E0u);  // 0075D965 push 0x7460E0
                        goto loc_0075DE43;  // 0075D96A jmp 0x0075DE43
                    }
                    c.edx = c.esp + 0xCu;  // 0075D96F lea edx, [esp+0x0C]
                    Push(c, c.edx);  // 0075D973 push edx
                    Push(c, c.ecx);  // 0075D974 push ecx
                    c.eax = c.esp;  // 0075D975 mov eax, esp
                    Push(c, 0x73FBA0u);  // 0075D977 push 0x73FBA0
                    goto loc_0075DE43;  // 0075D97C jmp 0x0075DE43
                }
                c.edx = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 0075D981 cvttss2si edx, [esp+0x14]
                c.eax = c.esp + 0x4u;  // 0075D987 lea eax, [esp+0x04]
                Push(c, c.eax);  // 0075D98B push eax
                c.ecx = c.esp + 0x10u;  // 0075D98C lea ecx, [esp+0x10]
                Push(c, c.ecx);  // 0075D990 push ecx
                Push(c, c.ecx);  // 0075D991 push ecx
                c.eax = c.esp;  // 0075D992 mov eax, esp
                Push(c, 0x123C00u);  // 0075D994 push 0x123C00
                Push(c, 0x0u);  // 0075D999 push 0x00
                Push(c, 0x0u);  // 0075D99B push 0x00
                W32(c.esp + 0x1Cu, c.edx);  // 0075D99D mov [esp+0x1C], edx
                c.edx = R32(c.esp + 0x20u);  // 0075D9A1 mov edx, [esp+0x20]
                Push(c, 0x0u);  // 0075D9A5 push 0x00
                Push(c, 0x0u);  // 0075D9A7 push 0x00
                W32(c.eax, c.edx);  // 0075D9A9 mov [eax], edx
                CallAt(c, 0x0045AD90, 0x0075D9B0);  // 0075D9AB call 0x0045AD90
                c.esp = c.esp + 0x20u;  // 0075D9B0 add esp, 0x20
                SetLow8(c.eax, 0x1u);  // 0075D9B3 mov al, 0x01
                return Ret(c);  // 0075D9B5 ret
            }
            if (c.eax <= 0x4D100B0Fu) {  // 0075D9BB jnbe 0x0075DA97
                if (c.eax != 0x4D100B0Fu) {  // 0075D9C1 jz 0x0075DA76
                    if (c.eax <= 0x45F22EBEu) {  // 0075D9CC jnbe 0x0075DA40
                        if (c.eax != 0x45F22EBEu) {  // 0075D9CE jz 0x0075DA2E
                            if (c.eax != 0x37332270u) {  // 0075D9D5 jz 0x0075DA0D
                                if (c.eax != 0x3A523A33u) {  // 0075D9DC jz 0x0075D9FB
                                    if (c.eax != 0x45B5E829u) goto loc_0075DE6A;  // 0075D9E3 jnz 0x0075DE6A
                                    c.eax = c.esp + 0xCu;  // 0075D9E9 lea eax, [esp+0x0C]
                                    Push(c, c.eax);  // 0075D9ED push eax
                                    Push(c, c.ecx);  // 0075D9EE push ecx
                                    c.eax = c.esp;  // 0075D9EF mov eax, esp
                                    Push(c, 0x74C950u);  // 0075D9F1 push 0x74C950
                                    goto loc_0075DE43;  // 0075D9F6 jmp 0x0075DE43
                                }
                                c.edx = c.esp + 0xCu;  // 0075D9FB lea edx, [esp+0x0C]
                                Push(c, c.edx);  // 0075D9FF push edx
                                Push(c, c.ecx);  // 0075DA00 push ecx
                                c.eax = c.esp;  // 0075DA01 mov eax, esp
                                Push(c, 0x19B440u);  // 0075DA03 push 0x19B440
                                goto loc_0075DE43;  // 0075DA08 jmp 0x0075DE43
                            }
                            c.edx = R32(c.esp + 0x8u);  // 0075DA0D mov edx, [esp+0x08]
                            Push(c, c.ecx);  // 0075DA11 push ecx
                            c.eax = c.esp;  // 0075DA12 mov eax, esp
                            Push(c, 0x128FF0u);  // 0075DA14 push 0x128FF0
                            Push(c, 0x0u);  // 0075DA19 push 0x00
                            Push(c, 0x0u);  // 0075DA1B push 0x00
                            Push(c, 0x0u);  // 0075DA1D push 0x00
                            Push(c, 0x0u);  // 0075DA1F push 0x00
                            W32(c.eax, c.edx);  // 0075DA21 mov [eax], edx
                            CallAt(c, 0x0011A910, 0x0075DA28);  // 0075DA23 call 0x0011A910
                            c.esp = c.esp + 0x18u;  // 0075DA28 add esp, 0x18
                            SetLow8(c.eax, 0x1u);  // 0075DA2B mov al, 0x01
                            return Ret(c);  // 0075DA2D ret
                        }
                        c.eax = c.esp + 0xCu;  // 0075DA2E lea eax, [esp+0x0C]
                        Push(c, c.eax);  // 0075DA32 push eax
                        Push(c, c.ecx);  // 0075DA33 push ecx
                        c.eax = c.esp;  // 0075DA34 mov eax, esp
                        Push(c, 0x73E1B0u);  // 0075DA36 push 0x73E1B0
                        goto loc_0075DE43;  // 0075DA3B jmp 0x0075DE43
                    }
                    if (c.eax != 0x4630B2DAu) {  // 0075DA45 jz 0x0075DA64
                        if (c.eax != 0x4C07F0D3u) goto loc_0075DE6A;  // 0075DA4C jnz 0x0075DE6A
                        c.edx = c.esp + 0xCu;  // 0075DA52 lea edx, [esp+0x0C]
                        Push(c, c.edx);  // 0075DA56 push edx
                        Push(c, c.ecx);  // 0075DA57 push ecx
                        c.eax = c.esp;  // 0075DA58 mov eax, esp
                        Push(c, 0x74CB50u);  // 0075DA5A push 0x74CB50
                        goto loc_0075DE43;  // 0075DA5F jmp 0x0075DE43
                    }
                    c.edx = c.esp + 0xCu;  // 0075DA64 lea edx, [esp+0x0C]
                    Push(c, c.edx);  // 0075DA68 push edx
                    Push(c, c.ecx);  // 0075DA69 push ecx
                    c.eax = c.esp;  // 0075DA6A mov eax, esp
                    Push(c, 0x74CCB0u);  // 0075DA6C push 0x74CCB0
                    goto loc_0075DE43;  // 0075DA71 jmp 0x0075DE43
                }
                c.edx = R32(c.esp + 0x8u);  // 0075DA76 mov edx, [esp+0x08]
                Push(c, c.ecx);  // 0075DA7A push ecx
                c.eax = c.esp;  // 0075DA7B mov eax, esp
                Push(c, 0x130B50u);  // 0075DA7D push 0x130B50
                Push(c, 0x0u);  // 0075DA82 push 0x00
                Push(c, 0x0u);  // 0075DA84 push 0x00
                Push(c, 0x0u);  // 0075DA86 push 0x00
                Push(c, 0x0u);  // 0075DA88 push 0x00
                W32(c.eax, c.edx);  // 0075DA8A mov [eax], edx
                CallAt(c, 0x0011A910, 0x0075DA91);  // 0075DA8C call 0x0011A910
                c.esp = c.esp + 0x18u;  // 0075DA91 add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 0075DA94 mov al, 0x01
                return Ret(c);  // 0075DA96 ret
            }
            if (c.eax <= 0x5A2DAF40u) {  // 0075DA9C jnbe 0x0075DB10
                if (c.eax != 0x5A2DAF40u) {  // 0075DA9E jz 0x0075DAFE
                    if (c.eax != 0x51BCECA8u) {  // 0075DAA5 jz 0x0075DAEC
                        if (c.eax != 0x526D4537u) {  // 0075DAAC jz 0x0075DACB
                            if (c.eax != 0x596822C6u) goto loc_0075DE6A;  // 0075DAB3 jnz 0x0075DE6A
                            c.eax = c.esp + 0xCu;  // 0075DAB9 lea eax, [esp+0x0C]
                            Push(c, c.eax);  // 0075DABD push eax
                            Push(c, c.ecx);  // 0075DABE push ecx
                            c.eax = c.esp;  // 0075DABF mov eax, esp
                            Push(c, 0x74CDB0u);  // 0075DAC1 push 0x74CDB0
                            goto loc_0075DE43;  // 0075DAC6 jmp 0x0075DE43
                        }
                        c.edx = R32(c.esp + 0x8u);  // 0075DACB mov edx, [esp+0x08]
                        Push(c, c.ecx);  // 0075DACF push ecx
                        c.eax = c.esp;  // 0075DAD0 mov eax, esp
                        Push(c, 0x18C190u);  // 0075DAD2 push 0x18C190
                        Push(c, 0x0u);  // 0075DAD7 push 0x00
                        Push(c, 0x0u);  // 0075DAD9 push 0x00
                        Push(c, 0x0u);  // 0075DADB push 0x00
                        Push(c, 0x0u);  // 0075DADD push 0x00
                        W32(c.eax, c.edx);  // 0075DADF mov [eax], edx
                        CallAt(c, 0x0011A910, 0x0075DAE6);  // 0075DAE1 call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 0075DAE6 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 0075DAE9 mov al, 0x01
                        return Ret(c);  // 0075DAEB ret
                    }
                    c.eax = c.esp + 0xCu;  // 0075DAEC lea eax, [esp+0x0C]
                    Push(c, c.eax);  // 0075DAF0 push eax
                    Push(c, c.ecx);  // 0075DAF1 push ecx
                    c.eax = c.esp;  // 0075DAF2 mov eax, esp
                    Push(c, 0x73DA00u);  // 0075DAF4 push 0x73DA00
                    goto loc_0075DE43;  // 0075DAF9 jmp 0x0075DE43
                }
                c.edx = c.esp + 0xCu;  // 0075DAFE lea edx, [esp+0x0C]
                Push(c, c.edx);  // 0075DB02 push edx
                Push(c, c.ecx);  // 0075DB03 push ecx
                c.eax = c.esp;  // 0075DB04 mov eax, esp
                Push(c, 0x74CA10u);  // 0075DB06 push 0x74CA10
                goto loc_0075DE43;  // 0075DB0B jmp 0x0075DE43
            }
            ua = c.eax; ub = 0x5A2DAF41u;
            c.eax = c.eax - 0x5A2DAF41u;  // 0075DB10 sub eax, 0x5A2DAF41
            if (ua != ub) {  // 0075DB15 jz 0x0075DB30
                c.eax = c.eax - 1u;  // 0075DB17 dec eax
                if (c.eax != 0) goto loc_0075DE6A;  // 0075DB18 jnz 0x0075DE6A
                c.edx = c.esp + 0xCu;  // 0075DB1E lea edx, [esp+0x0C]
                Push(c, c.edx);  // 0075DB22 push edx
                Push(c, c.ecx);  // 0075DB23 push ecx
                c.eax = c.esp;  // 0075DB24 mov eax, esp
                Push(c, 0x73F7A0u);  // 0075DB26 push 0x73F7A0
                goto loc_0075DE43;  // 0075DB2B jmp 0x0075DE43
            }
            c.edx = c.esp + 0xCu;  // 0075DB30 lea edx, [esp+0x0C]
            Push(c, c.edx);  // 0075DB34 push edx
            Push(c, c.ecx);  // 0075DB35 push ecx
            c.eax = c.esp;  // 0075DB36 mov eax, esp
            Push(c, 0x74CA70u);  // 0075DB38 push 0x74CA70
            goto loc_0075DE43;  // 0075DB3D jmp 0x0075DE43
        }
        c.edx = c.esp + 0xCu;  // 0075DB42 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0075DB46 push edx
        Push(c, c.ecx);  // 0075DB47 push ecx
        c.eax = c.esp;  // 0075DB48 mov eax, esp
        Push(c, 0x74C9B0u);  // 0075DB4A push 0x74C9B0
        goto loc_0075DE43;  // 0075DB4F jmp 0x0075DE43
    }
    if (c.eax > 0x9EECE3FEu) goto loc_0075DD31;  // 0075DB59 jnbe 0x0075DD31
    if (c.eax == 0x9EECE3FEu) goto loc_0075DD24;  // 0075DB5F jz 0x0075DD24
    if (c.eax <= 0x807AAF31u) {  // 0075DB6A jnbe 0x0075DC3F
        if (c.eax != 0x807AAF31u) {  // 0075DB70 jz 0x0075DC2D
            if (c.eax <= 0x75B21E35u) {  // 0075DB7B jnbe 0x0075DBFC
                if (c.eax != 0x75B21E35u) {  // 0075DB7D jz 0x0075DBDB
                    ua = c.eax; ub = 0x5A2DAF47u;
                    c.eax = c.eax - 0x5A2DAF47u;  // 0075DB7F sub eax, 0x5A2DAF47
                    if (ua != ub) {  // 0075DB84 jz 0x0075DBC9
                        ua = c.eax; ub = 0x7u;
                        c.eax = c.eax - 0x7u;  // 0075DB86 sub eax, 0x07
                        if (ua != ub) {  // 0075DB89 jz 0x0075DBB7
                            ua = c.eax; ub = 0x140A8173u;
                            c.eax = c.eax - 0x140A8173u;  // 0075DB8B sub eax, 0x140A8173
                            if (ua != ub) goto loc_0075DE6A;  // 0075DB90 jnz 0x0075DE6A
                            c.edx = R32(c.esp + 0x8u);  // 0075DB96 mov edx, [esp+0x08]
                            Push(c, c.ecx);  // 0075DB9A push ecx
                            c.eax = c.esp;  // 0075DB9B mov eax, esp
                            Push(c, 0x154990u);  // 0075DB9D push 0x154990
                            Push(c, 0x0u);  // 0075DBA2 push 0x00
                            Push(c, 0x0u);  // 0075DBA4 push 0x00
                            Push(c, 0x0u);  // 0075DBA6 push 0x00
                            Push(c, 0x0u);  // 0075DBA8 push 0x00
                            W32(c.eax, c.edx);  // 0075DBAA mov [eax], edx
                            CallAt(c, 0x0011A910, 0x0075DBB1);  // 0075DBAC call 0x0011A910
                            c.esp = c.esp + 0x18u;  // 0075DBB1 add esp, 0x18
                            SetLow8(c.eax, 0x1u);  // 0075DBB4 mov al, 0x01
                            return Ret(c);  // 0075DBB6 ret
                        }
                        c.eax = c.esp + 0xCu;  // 0075DBB7 lea eax, [esp+0x0C]
                        Push(c, c.eax);  // 0075DBBB push eax
                        Push(c, c.ecx);  // 0075DBBC push ecx
                        c.eax = c.esp;  // 0075DBBD mov eax, esp
                        Push(c, 0x74CAE0u);  // 0075DBBF push 0x74CAE0
                        goto loc_0075DE43;  // 0075DBC4 jmp 0x0075DE43
                    }
                    c.edx = c.esp + 0xCu;  // 0075DBC9 lea edx, [esp+0x0C]
                    Push(c, c.edx);  // 0075DBCD push edx
                    Push(c, c.ecx);  // 0075DBCE push ecx
                    c.eax = c.esp;  // 0075DBCF mov eax, esp
                    Push(c, 0x74C880u);  // 0075DBD1 push 0x74C880
                    goto loc_0075DE43;  // 0075DBD6 jmp 0x0075DE43
                }
                c.edx = R32(c.esp + 0x8u);  // 0075DBDB mov edx, [esp+0x08]
                Push(c, c.ecx);  // 0075DBDF push ecx
                c.eax = c.esp;  // 0075DBE0 mov eax, esp
                Push(c, 0x137D60u);  // 0075DBE2 push 0x137D60
                Push(c, 0x0u);  // 0075DBE7 push 0x00
                Push(c, 0x0u);  // 0075DBE9 push 0x00
                Push(c, 0x0u);  // 0075DBEB push 0x00
                Push(c, 0x0u);  // 0075DBED push 0x00
                W32(c.eax, c.edx);  // 0075DBEF mov [eax], edx
                CallAt(c, 0x0011A910, 0x0075DBF6);  // 0075DBF1 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 0075DBF6 add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 0075DBF9 mov al, 0x01
                return Ret(c);  // 0075DBFB ret
            }
            if (c.eax != 0x7803136Cu) {  // 0075DC01 jz 0x0075DC1B
                if (c.eax != 0x7BDB8BFDu) goto loc_0075DE6A;  // 0075DC08 jnz 0x0075DE6A
                Push(c, c.ecx);  // 0075DC0E push ecx
                c.eax = c.esp;  // 0075DC0F mov eax, esp
                Push(c, 0x138BA0u);  // 0075DC11 push 0x138BA0
                goto loc_0075DE96;  // 0075DC16 jmp 0x0075DE96
            }
            c.edx = c.esp + 0xCu;  // 0075DC1B lea edx, [esp+0x0C]
            Push(c, c.edx);  // 0075DC1F push edx
            Push(c, c.ecx);  // 0075DC20 push ecx
            c.eax = c.esp;  // 0075DC21 mov eax, esp
            Push(c, 0x19B760u);  // 0075DC23 push 0x19B760
            goto loc_0075DE43;  // 0075DC28 jmp 0x0075DE43
        }
        c.edx = c.esp + 0xCu;  // 0075DC2D lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0075DC31 push edx
        Push(c, c.ecx);  // 0075DC32 push ecx
        c.eax = c.esp;  // 0075DC33 mov eax, esp
        Push(c, 0x74CE30u);  // 0075DC35 push 0x74CE30
        goto loc_0075DE43;  // 0075DC3A jmp 0x0075DE43
    }
    if (c.eax <= 0x9537FF97u) {  // 0075DC44 jnbe 0x0075DCCB
        if (c.eax != 0x9537FF97u) {  // 0075DC4A jz 0x0075DCAA
            if (c.eax != 0x808BD3CEu) {  // 0075DC51 jz 0x0075DC98
                if (c.eax != 0x82A4A831u) {  // 0075DC58 jz 0x0075DC77
                    if (c.eax != 0x8728C409u) goto loc_0075DE6A;  // 0075DC5F jnz 0x0075DE6A
                    c.edx = c.esp + 0xCu;  // 0075DC65 lea edx, [esp+0x0C]
                    Push(c, c.edx);  // 0075DC69 push edx
                    Push(c, c.ecx);  // 0075DC6A push ecx
                    c.eax = c.esp;  // 0075DC6B mov eax, esp
                    Push(c, 0x73F390u);  // 0075DC6D push 0x73F390
                    goto loc_0075DE43;  // 0075DC72 jmp 0x0075DE43
                }
                c.edx = R32(c.esp + 0x8u);  // 0075DC77 mov edx, [esp+0x08]
                Push(c, c.ecx);  // 0075DC7B push ecx
                c.eax = c.esp;  // 0075DC7C mov eax, esp
                Push(c, 0x1BE170u);  // 0075DC7E push 0x1BE170
                Push(c, 0x0u);  // 0075DC83 push 0x00
                Push(c, 0x0u);  // 0075DC85 push 0x00
                Push(c, 0x0u);  // 0075DC87 push 0x00
                Push(c, 0x0u);  // 0075DC89 push 0x00
                W32(c.eax, c.edx);  // 0075DC8B mov [eax], edx
                CallAt(c, 0x0011A910, 0x0075DC92);  // 0075DC8D call 0x0011A910
                c.esp = c.esp + 0x18u;  // 0075DC92 add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 0075DC95 mov al, 0x01
                return Ret(c);  // 0075DC97 ret
            }
            c.eax = c.esp + 0xCu;  // 0075DC98 lea eax, [esp+0x0C]
            Push(c, c.eax);  // 0075DC9C push eax
            Push(c, c.ecx);  // 0075DC9D push ecx
            c.eax = c.esp;  // 0075DC9E mov eax, esp
            Push(c, 0x73DAB0u);  // 0075DCA0 push 0x73DAB0
            goto loc_0075DE43;  // 0075DCA5 jmp 0x0075DE43
        }
        c.edx = R32(c.esp + 0x8u);  // 0075DCAA mov edx, [esp+0x08]
        Push(c, c.ecx);  // 0075DCAE push ecx
        c.eax = c.esp;  // 0075DCAF mov eax, esp
        Push(c, 0x120E40u);  // 0075DCB1 push 0x120E40
        Push(c, 0x0u);  // 0075DCB6 push 0x00
        Push(c, 0x0u);  // 0075DCB8 push 0x00
        Push(c, 0x0u);  // 0075DCBA push 0x00
        Push(c, 0x0u);  // 0075DCBC push 0x00
        W32(c.eax, c.edx);  // 0075DCBE mov [eax], edx
        CallAt(c, 0x0011A910, 0x0075DCC5);  // 0075DCC0 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0075DCC5 add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 0075DCC8 mov al, 0x01
        return Ret(c);  // 0075DCCA ret
    }
    if (c.eax != 0x9AF90F54u) {  // 0075DCD0 jz 0x0075DCEF
        if (c.eax != 0x9C91B003u) goto loc_0075DE6A;  // 0075DCD7 jnz 0x0075DE6A
        c.eax = c.esp + 0xCu;  // 0075DCDD lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0075DCE1 push eax
        Push(c, c.ecx);  // 0075DCE2 push ecx
        c.eax = c.esp;  // 0075DCE3 mov eax, esp
        Push(c, 0x73F480u);  // 0075DCE5 push 0x73F480
        goto loc_0075DE43;  // 0075DCEA jmp 0x0075DE43
    }
    c.eax = c.esp + 0xCu;  // 0075DCEF lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0075DCF3 push eax
    c.ecx = c.esp + 0x8u;  // 0075DCF4 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0075DCF8 push ecx
    Push(c, c.ecx);  // 0075DCF9 push ecx
    c.eax = c.esp;  // 0075DCFA mov eax, esp
    Push(c, 0x19B390u);  // 0075DCFC push 0x19B390
loc_0075DD01:
    c.edx = uint32_t(sse_cvtt(F(c.esp + 0x24u)));  // 0075DD01 cvttss2si edx, [esp+0x24]
    Push(c, 0x0u);  // 0075DD07 push 0x00
    Push(c, 0x0u);  // 0075DD09 push 0x00
    W32(c.esp + 0x1Cu, c.edx);  // 0075DD0B mov [esp+0x1C], edx
    c.edx = R32(c.esp + 0x20u);  // 0075DD0F mov edx, [esp+0x20]
    Push(c, 0x0u);  // 0075DD13 push 0x00
    Push(c, 0x0u);  // 0075DD15 push 0x00
    W32(c.eax, c.edx);  // 0075DD17 mov [eax], edx
    CallAt(c, 0x0045BBB0, 0x0075DD1E);  // 0075DD19 call 0x0045BBB0
    c.esp = c.esp + 0x20u;  // 0075DD1E add esp, 0x20
    SetLow8(c.eax, 0x1u);  // 0075DD21 mov al, 0x01
    return Ret(c);  // 0075DD23 ret
loc_0075DD24:
    Push(c, c.ecx);  // 0075DD24 push ecx
    c.eax = c.esp;  // 0075DD25 mov eax, esp
    Push(c, 0x14F000u);  // 0075DD27 push 0x14F000
    goto loc_0075DE96;  // 0075DD2C jmp 0x0075DE96
loc_0075DD31:
    if (c.eax <= 0xC3A3968Au) {  // 0075DD36 jnbe 0x0075DDEB
        if (c.eax != 0xC3A3968Au) {  // 0075DD3C jz 0x0075DDDC
            if (c.eax <= 0xAFAA8B0Eu) {  // 0075DD47 jnbe 0x0075DDAC
                if (c.eax != 0xAFAA8B0Eu) {  // 0075DD49 jz 0x0075DD9A
                    if (c.eax != 0x9F318AEDu) {  // 0075DD50 jz 0x0075DD88
                        if (c.eax != 0xA5FC251Bu) {  // 0075DD57 jz 0x0075DD76
                            if (c.eax != 0xADBE0D94u) goto loc_0075DE6A;  // 0075DD5E jnz 0x0075DE6A
                            c.edx = c.esp + 0xCu;  // 0075DD64 lea edx, [esp+0x0C]
                            Push(c, c.edx);  // 0075DD68 push edx
                            Push(c, c.ecx);  // 0075DD69 push ecx
                            c.eax = c.esp;  // 0075DD6A mov eax, esp
                            Push(c, 0x181CF0u);  // 0075DD6C push 0x181CF0
                            goto loc_0075DE43;  // 0075DD71 jmp 0x0075DE43
                        }
                        c.edx = c.esp + 0xCu;  // 0075DD76 lea edx, [esp+0x0C]
                        Push(c, c.edx);  // 0075DD7A push edx
                        Push(c, c.ecx);  // 0075DD7B push ecx
                        c.eax = c.esp;  // 0075DD7C mov eax, esp
                        Push(c, 0x73EDA0u);  // 0075DD7E push 0x73EDA0
                        goto loc_0075DE43;  // 0075DD83 jmp 0x0075DE43
                    }
                    c.edx = c.esp + 0xCu;  // 0075DD88 lea edx, [esp+0x0C]
                    Push(c, c.edx);  // 0075DD8C push edx
                    Push(c, c.ecx);  // 0075DD8D push ecx
                    c.eax = c.esp;  // 0075DD8E mov eax, esp
                    Push(c, 0x73F5D0u);  // 0075DD90 push 0x73F5D0
                    goto loc_0075DE43;  // 0075DD95 jmp 0x0075DE43
                }
                c.edx = c.esp + 0xCu;  // 0075DD9A lea edx, [esp+0x0C]
                Push(c, c.edx);  // 0075DD9E push edx
                Push(c, c.ecx);  // 0075DD9F push ecx
                c.eax = c.esp;  // 0075DDA0 mov eax, esp
                Push(c, 0x73F710u);  // 0075DDA2 push 0x73F710
                goto loc_0075DE43;  // 0075DDA7 jmp 0x0075DE43
            }
            if (c.eax != 0xBE1EB4A9u) {  // 0075DDB1 jz 0x0075DDCD
                if (c.eax != 0xC0193E90u) goto loc_0075DE6A;  // 0075DDB8 jnz 0x0075DE6A
                c.edx = c.esp + 0xCu;  // 0075DDBE lea edx, [esp+0x0C]
                Push(c, c.edx);  // 0075DDC2 push edx
                Push(c, c.ecx);  // 0075DDC3 push ecx
                c.eax = c.esp;  // 0075DDC4 mov eax, esp
                Push(c, 0x74CD30u);  // 0075DDC6 push 0x74CD30
                goto loc_0075DE43;  // 0075DDCB jmp 0x0075DE43
            }
            c.edx = c.esp + 0xCu;  // 0075DDCD lea edx, [esp+0x0C]
            Push(c, c.edx);  // 0075DDD1 push edx
            Push(c, c.ecx);  // 0075DDD2 push ecx
            c.eax = c.esp;  // 0075DDD3 mov eax, esp
            Push(c, 0x73F340u);  // 0075DDD5 push 0x73F340
            goto loc_0075DE43;  // 0075DDDA jmp 0x0075DE43
        }
        c.edx = c.esp + 0xCu;  // 0075DDDC lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0075DDE0 push edx
        Push(c, c.ecx);  // 0075DDE1 push ecx
        c.eax = c.esp;  // 0075DDE2 mov eax, esp
        Push(c, 0x18C0B0u);  // 0075DDE4 push 0x18C0B0
        goto loc_0075DE43;  // 0075DDE9 jmp 0x0075DE43
    }
    if (c.eax > 0xF55160B3u) goto loc_0075DE5C;  // 0075DDF0 jnbe 0x0075DE5C
    if (c.eax != 0xF55160B3u) {  // 0075DDF2 jz 0x0075DE36
        if (c.eax != 0xD25F07B6u) {  // 0075DDF9 jz 0x0075DE27
            if (c.eax != 0xF13E60ADu) {  // 0075DE00 jz 0x0075DE18
                if (c.eax != 0xF1F9881Au) goto loc_0075DE6A;  // 0075DE07 jnz 0x0075DE6A
                c.edx = c.esp + 0xCu;  // 0075DE09 lea edx, [esp+0x0C]
                Push(c, c.edx);  // 0075DE0D push edx
                Push(c, c.ecx);  // 0075DE0E push ecx
                c.eax = c.esp;  // 0075DE0F mov eax, esp
                Push(c, 0x74CBC0u);  // 0075DE11 push 0x74CBC0
                goto loc_0075DE43;  // 0075DE16 jmp 0x0075DE43
            }
            c.edx = c.esp + 0xCu;  // 0075DE18 lea edx, [esp+0x0C]
            Push(c, c.edx);  // 0075DE1C push edx
            Push(c, c.ecx);  // 0075DE1D push ecx
            c.eax = c.esp;  // 0075DE1E mov eax, esp
            Push(c, 0x74CC30u);  // 0075DE20 push 0x74CC30
            goto loc_0075DE43;  // 0075DE25 jmp 0x0075DE43
        }
        c.edx = c.esp + 0xCu;  // 0075DE27 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0075DE2B push edx
        Push(c, c.ecx);  // 0075DE2C push ecx
        c.eax = c.esp;  // 0075DE2D mov eax, esp
        Push(c, 0x73F840u);  // 0075DE2F push 0x73F840
        goto loc_0075DE43;  // 0075DE34 jmp 0x0075DE43
    }
    c.edx = c.esp + 0xCu;  // 0075DE36 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0075DE3A push edx
    Push(c, c.ecx);  // 0075DE3B push ecx
    c.eax = c.esp;  // 0075DE3C mov eax, esp
    Push(c, 0x73F770u);  // 0075DE3E push 0x73F770
loc_0075DE43:
    c.ecx = R32(c.esp + 0x14u);  // 0075DE43 mov ecx, [esp+0x14]
    Push(c, 0x0u);  // 0075DE47 push 0x00
    Push(c, 0x0u);  // 0075DE49 push 0x00
    Push(c, 0x0u);  // 0075DE4B push 0x00
    Push(c, 0x0u);  // 0075DE4D push 0x00
    W32(c.eax, c.ecx);  // 0075DE4F mov [eax], ecx
    CallAt(c, 0x0045A6D0, 0x0075DE56);  // 0075DE51 call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 0075DE56 add esp, 0x1C
    SetLow8(c.eax, 0x1u);  // 0075DE59 mov al, 0x01
    return Ret(c);  // 0075DE5B ret
loc_0075DE5C:
    if (c.eax == 0xFEB3A855u) goto loc_0075DE8E;  // 0075DE61 jz 0x0075DE8E
    if (c.eax == 0xFF04651Eu) goto loc_0075DE6D;  // 0075DE68 jz 0x0075DE6D
loc_0075DE6A:
    SetLow8(c.eax, 0u);  // 0075DE6A xor al, al
    return Ret(c);  // 0075DE6C ret
loc_0075DE6D:
    c.edx = R32(c.esp + 0x8u);  // 0075DE6D mov edx, [esp+0x08]
    Push(c, c.ecx);  // 0075DE71 push ecx
    c.eax = c.esp;  // 0075DE72 mov eax, esp
    Push(c, 0x122CF0u);  // 0075DE74 push 0x122CF0
    Push(c, 0x0u);  // 0075DE79 push 0x00
    Push(c, 0x0u);  // 0075DE7B push 0x00
    Push(c, 0x0u);  // 0075DE7D push 0x00
    Push(c, 0x0u);  // 0075DE7F push 0x00
    W32(c.eax, c.edx);  // 0075DE81 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0075DE88);  // 0075DE83 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0075DE88 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 0075DE8B mov al, 0x01
    return Ret(c);  // 0075DE8D ret
loc_0075DE8E:
    Push(c, c.ecx);  // 0075DE8E push ecx
    c.eax = c.esp;  // 0075DE8F mov eax, esp
    Push(c, 0x120B00u);  // 0075DE91 push 0x120B00
loc_0075DE96:
    c.ecx = R32(c.esp + 0x10u);  // 0075DE96 mov ecx, [esp+0x10]
    Push(c, 0x0u);  // 0075DE9A push 0x00
    Push(c, 0x0u);  // 0075DE9C push 0x00
    Push(c, 0x0u);  // 0075DE9E push 0x00
    Push(c, 0x0u);  // 0075DEA0 push 0x00
    W32(c.eax, c.ecx);  // 0075DEA2 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0075DEA9);  // 0075DEA4 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0075DEA9 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 0075DEAC mov al, 0x01
    return Ret(c);  // 0075DEAE ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00743BD0) { decomp::BroLvl_eilendorf_RaftGuys(ctx); }
DECOMP_FUNC(0075D7D0) { decomp::LevelScript_eilendorf_CallFunctionByHash(ctx); }
