// script / TROINA mission section, agent 2 round 32: troina level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_troina_SetupSquadNames (0066A1B0): calls Scr_GetEntArray ("friends"), the script interface's GScr_GetEntArray ("denley"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_d4, the script interface's ScrEnt_SetAnimname ("denley"), the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_82c, Scr_StartThread_ent_i_f_i_i_PROLOGUE, the script interface's ScrActor_SetString_ec ("Pvt. Denley"), the script interface's GScr_GetEntArray ("bloomfield"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_d4, the script interface's ScrEnt_SetAnimname ("bloomfield"), the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_82c, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrActor_SetString_ec ("Pvt. Bloomfield"), the script interface's GScr_GetEntArray ("kelly"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_d4, the script interface's ScrEnt_SetAnimname ("kelly"), the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_82c, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrActor_SetString_ec ("Pvt. Kelly"), the script interface's GScr_GetEntArray ("hawkins"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_d4, the script interface's ScrEnt_SetAnimname ("hawkins"), the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_82c, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrActor_SetString_ec ("Sgt. Hawkins"), the script interface's GScr_GetEntArray ("redshirt"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_d4, the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_82c, ScrField_hed6f4ccc, the script interface's ScrActor_SetString_ec ("Pvt. Peterson"), the script interface's Ent_SetSightFlags (5 times); threads of BroScr_MagicBulletShield; in an SEH frame, its script strings released
void BroLvl_troina_SetupSquadNames(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0066A1B0 push 0xFFFFFFFF
    Push(c, 0x359202u);  // 0066A1B2 push 0x359202
    c.eax = R32(c.fs_base);  // 0066A1B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066A1BD push eax
    W32(c.fs_base, c.esp);  // 0066A1BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0066A1C5 sub esp, 0x0C
    Push(c, c.esi);  // 0066A1C8 push esi
    Push(c, c.edi);  // 0066A1C9 push edi
    Push(c, 0x7F6038u);  // 0066A1CA push 0x7F6038
    c.ecx = c.esp + 0xCu;  // 0066A1CF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0066A1D8);  // 0066A1D3 call 0x0011EB50
    c.ecx = R32(0x921F4Cu);  // 0066A1D8 mov ecx, [0x00921F4C]
    Push(c, 0x0u);  // 0066A1DE push 0x00
    c.ecx = c.ecx + 0x930u;  // 0066A1E0 add ecx, 0x930
    Push(c, c.ecx);  // 0066A1E6 push ecx
    c.eax = 0x2D36ED4Eu;  // 0066A1E7 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0066A1EC push eax
    c.edx = c.esp + 0x14u;  // 0066A1ED lea edx, [esp+0x14]
    Push(c, c.edx);  // 0066A1F1 push edx
    W32(c.esp + 0x2Cu, 0x0u);  // 0066A1F2 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011F5D0, 0x0066A1FF);  // 0066A1FA call 0x0011F5D0
    c.edi = c.edi | 0xFFFFFFFFu;  // 0066A1FF or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0066A202 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0066A205 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.edi);  // 0066A209 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0066A212);  // 0066A20D call 0x0011D640
    Push(c, 0x7F96C0u);  // 0066A212 push 0x7F96C0
    c.ecx = c.esp + 0xCu;  // 0066A217 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0066A220);  // 0066A21B call 0x0011EB50
    Push(c, 0x1u);  // 0066A220 push 0x01
    Push(c, 0x0u);  // 0066A222 push 0x00
    Push(c, 0x0u);  // 0066A224 push 0x00
    c.eax = c.esp + 0x14u;  // 0066A226 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0066A22A push 0xD786B4C
    Push(c, c.eax);  // 0066A22F push eax
    W32(c.esp + 0x30u, 0x1u);  // 0066A230 mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221C4u), 0x0066A23E);  // 0066A238 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0066A23E add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0066A241 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0066A245 mov esi, eax
    W32(c.esp + 0x1Cu, c.edi);  // 0066A247 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0066A250);  // 0066A24B call 0x0011D640
    Push(c, c.esi);  // 0066A250 push esi
    CallAt(c, R32(0x922214u), 0x0066A257);  // 0066A251 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0066A257 add esp, 0x04
    if (c.eax != 0) {  // 0066A25C jz 0x0066A343
        Push(c, 0x42000000u);  // 0066A262 push 0x42000000
        Push(c, c.esi);  // 0066A267 push esi
        CallAt(c, R32(0x922DF4u), 0x0066A26E);  // 0066A268 call [0x00922DF4]
        Push(c, 0x3EB33333u);  // 0066A26E push 0x3EB33333
        Push(c, c.esi);  // 0066A273 push esi
        CallAt(c, R32(0x922C5Cu), 0x0066A27A);  // 0066A274 call [0x00922C5C]
        c.esp = c.esp + 0x10u;  // 0066A27A add esp, 0x10
        Push(c, 0x7F96C0u);  // 0066A27D push 0x7F96C0
        c.ecx = c.esp + 0xCu;  // 0066A282 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x0066A28B);  // 0066A286 call 0x0011EB50
        Push(c, c.ecx);  // 0066A28B push ecx
        c.edx = c.esp + 0xCu;  // 0066A28C lea edx, [esp+0x0C]
        c.ecx = c.esp;  // 0066A290 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 0066A292 mov [esp+0x14], esp
        Push(c, c.edx);  // 0066A296 push edx
        W32(c.esp + 0x24u, 0x2u);  // 0066A297 mov dword ptr [esp+0x24], 0x02
        CallAt(c, 0x0011D5E0, 0x0066A2A4);  // 0066A29F call 0x0011D5E0
        Push(c, c.esi);  // 0066A2A4 push esi
        CallAt(c, R32(0x922C44u), 0x0066A2AB);  // 0066A2A5 call [0x00922C44]
        c.esp = c.esp + 0x8u;  // 0066A2AB add esp, 0x08
        c.ecx = c.esp + 0x8u;  // 0066A2AE lea ecx, [esp+0x08]
        W32(c.esp + 0x1Cu, c.edi);  // 0066A2B2 mov [esp+0x1C], edi
        CallAt(c, 0x0011D640, 0x0066A2BB);  // 0066A2B6 call 0x0011D640
        Push(c, 0x1u);  // 0066A2BB push 0x01
        Push(c, c.esi);  // 0066A2BD push esi
        CallAt(c, R32(0x922D24u), 0x0066A2C4);  // 0066A2BE call [0x00922D24]
        Push(c, 0x4B095440u);  // 0066A2C4 push 0x4B095440
        Push(c, c.esi);  // 0066A2C9 push esi
        CallAt(c, R32(0x922C8Cu), 0x0066A2D0);  // 0066A2CA call [0x00922C8C]
        c.esp = c.esp + 0x10u;  // 0066A2D0 add esp, 0x10
        Push(c, 0x922EBCu);  // 0066A2D3 push 0x922EBC
        Push(c, 0x922EBCu);  // 0066A2D8 push 0x922EBC
        Push(c, 0x922EA4u);  // 0066A2DD push 0x922EA4
        Push(c, 0x922EBCu);  // 0066A2E2 push 0x922EBC
        Push(c, c.ecx);  // 0066A2E7 push ecx
        c.eax = c.esp;  // 0066A2E8 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 0066A2EA mov [esp+0x24], esp
        Push(c, 0x19BBF0u);  // 0066A2EE push 0x19BBF0
        Push(c, 0x0u);  // 0066A2F3 push 0x00
        Push(c, 0x0u);  // 0066A2F5 push 0x00
        Push(c, 0x0u);  // 0066A2F7 push 0x00
        Push(c, 0x0u);  // 0066A2F9 push 0x00
        W32(c.eax, c.esi);  // 0066A2FB mov [eax], esi
        CallAt(c, 0x0045A5B0, 0x0066A302);  // 0066A2FD call 0x0045A5B0
        c.esp = c.esp + 0x28u;  // 0066A302 add esp, 0x28
        Push(c, 0x7F9674u);  // 0066A305 push 0x7F9674
        c.ecx = c.esp + 0xCu;  // 0066A30A lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x0066A313);  // 0066A30E call 0x0011EB50
        Push(c, c.ecx);  // 0066A313 push ecx
        c.eax = c.esp + 0xCu;  // 0066A314 lea eax, [esp+0x0C]
        c.ecx = c.esp;  // 0066A318 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 0066A31A mov [esp+0x14], esp
        Push(c, c.eax);  // 0066A31E push eax
        W32(c.esp + 0x24u, 0x3u);  // 0066A31F mov dword ptr [esp+0x24], 0x03
        CallAt(c, 0x0011D5E0, 0x0066A32C);  // 0066A327 call 0x0011D5E0
        Push(c, c.esi);  // 0066A32C push esi
        CallAt(c, R32(0x922D2Cu), 0x0066A333);  // 0066A32D call [0x00922D2C]
        c.esp = c.esp + 0x8u;  // 0066A333 add esp, 0x08
        c.ecx = c.esp + 0x8u;  // 0066A336 lea ecx, [esp+0x08]
        W32(c.esp + 0x1Cu, c.edi);  // 0066A33A mov [esp+0x1C], edi
        CallAt(c, 0x0011D640, 0x0066A343);  // 0066A33E call 0x0011D640
    }
    c.ecx = R32(0x921F4Cu);  // 0066A343 mov ecx, [0x00921F4C]
    W32(c.ecx + 0x898u, c.esi);  // 0066A349 mov [ecx+0x898], esi
    Push(c, 0x7F602Cu);  // 0066A34F push 0x7F602C
    c.ecx = c.esp + 0xCu;  // 0066A354 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0066A35D);  // 0066A358 call 0x0011EB50
    Push(c, 0x0u);  // 0066A35D push 0x00
    Push(c, 0x0u);  // 0066A35F push 0x00
    Push(c, 0x0u);  // 0066A361 push 0x00
    c.edx = c.esp + 0x14u;  // 0066A363 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0066A367 push 0xD786B4C
    Push(c, c.edx);  // 0066A36C push edx
    W32(c.esp + 0x30u, 0x4u);  // 0066A36D mov dword ptr [esp+0x30], 0x04
    CallAt(c, R32(0x9221C4u), 0x0066A37B);  // 0066A375 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0066A37B add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0066A37E lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0066A382 mov esi, eax
    W32(c.esp + 0x1Cu, c.edi);  // 0066A384 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0066A38D);  // 0066A388 call 0x0011D640
    Push(c, 0x42000000u);  // 0066A38D push 0x42000000
    Push(c, c.esi);  // 0066A392 push esi
    CallAt(c, R32(0x922DF4u), 0x0066A399);  // 0066A393 call [0x00922DF4]
    Push(c, 0x3EB33333u);  // 0066A399 push 0x3EB33333
    Push(c, c.esi);  // 0066A39E push esi
    CallAt(c, R32(0x922C5Cu), 0x0066A3A5);  // 0066A39F call [0x00922C5C]
    c.esp = c.esp + 0x10u;  // 0066A3A5 add esp, 0x10
    Push(c, 0x7F602Cu);  // 0066A3A8 push 0x7F602C
    c.ecx = c.esp + 0xCu;  // 0066A3AD lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0066A3B6);  // 0066A3B1 call 0x0011EB50
    Push(c, c.ecx);  // 0066A3B6 push ecx
    c.eax = c.esp + 0xCu;  // 0066A3B7 lea eax, [esp+0x0C]
    c.ecx = c.esp;  // 0066A3BB mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0066A3BD mov [esp+0x14], esp
    Push(c, c.eax);  // 0066A3C1 push eax
    W32(c.esp + 0x24u, 0x5u);  // 0066A3C2 mov dword ptr [esp+0x24], 0x05
    CallAt(c, 0x0011D5E0, 0x0066A3CF);  // 0066A3CA call 0x0011D5E0
    Push(c, c.esi);  // 0066A3CF push esi
    CallAt(c, R32(0x922C44u), 0x0066A3D6);  // 0066A3D0 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0066A3D6 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0066A3D9 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.edi);  // 0066A3DD mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0066A3E6);  // 0066A3E1 call 0x0011D640
    Push(c, 0x1u);  // 0066A3E6 push 0x01
    Push(c, c.esi);  // 0066A3E8 push esi
    CallAt(c, R32(0x922D24u), 0x0066A3EF);  // 0066A3E9 call [0x00922D24]
    Push(c, 0x4B095440u);  // 0066A3EF push 0x4B095440
    Push(c, c.esi);  // 0066A3F4 push esi
    CallAt(c, R32(0x922C8Cu), 0x0066A3FB);  // 0066A3F5 call [0x00922C8C]
    Push(c, 0x1Cu);  // 0066A3FB push 0x1C
    CallAt(c, R32(0x922928u), 0x0066A403);  // 0066A3FD call [0x00922928]
    c.esp = c.esp + 0x14u;  // 0066A403 add esp, 0x14
    if (c.eax != 0) {  // 0066A408 jz 0x0066A440
        W32(c.eax, 0x7F49F8u);  // 0066A40A mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 0066A410 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.esi);  // 0066A417 mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 0066A41A mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 0066A420 mov [eax+0x0C], ecx
        c.edx = R32(0x922EA4u);  // 0066A423 mov edx, [0x00922EA4]
        W32(c.eax + 0x10u, c.edx);  // 0066A429 mov [eax+0x10], edx
        c.ecx = R32(0x922EBCu);  // 0066A42C mov ecx, [0x00922EBC]
        W32(c.eax + 0x14u, c.ecx);  // 0066A432 mov [eax+0x14], ecx
        c.edx = R32(0x922EBCu);  // 0066A435 mov edx, [0x00922EBC]
        W32(c.eax + 0x18u, c.edx);  // 0066A43B mov [eax+0x18], edx
        goto loc_0066A442;  // 0066A43E jmp 0x0066A442
    }
    c.eax = 0u;  // 0066A440 xor eax, eax
loc_0066A442:
    Push(c, 0x0u);  // 0066A442 push 0x00
    Push(c, c.eax);  // 0066A444 push eax
    Push(c, c.esi);  // 0066A445 push esi
    Push(c, 0x0u);  // 0066A446 push 0x00
    Push(c, 0x0u);  // 0066A448 push 0x00
    Push(c, 0x0u);  // 0066A44A push 0x00
    CallAt(c, R32(0x92216Cu), 0x0066A452);  // 0066A44C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0066A452 add esp, 0x18
    Push(c, 0x7F9664u);  // 0066A455 push 0x7F9664
    c.ecx = c.esp + 0xCu;  // 0066A45A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0066A463);  // 0066A45E call 0x0011EB50
    Push(c, c.ecx);  // 0066A463 push ecx
    c.eax = c.esp + 0xCu;  // 0066A464 lea eax, [esp+0x0C]
    c.ecx = c.esp;  // 0066A468 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0066A46A mov [esp+0x14], esp
    Push(c, c.eax);  // 0066A46E push eax
    W32(c.esp + 0x24u, 0x6u);  // 0066A46F mov dword ptr [esp+0x24], 0x06
    CallAt(c, 0x0011D5E0, 0x0066A47C);  // 0066A477 call 0x0011D5E0
    Push(c, c.esi);  // 0066A47C push esi
    CallAt(c, R32(0x922D2Cu), 0x0066A483);  // 0066A47D call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 0066A483 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0066A486 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.edi);  // 0066A48A mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0066A493);  // 0066A48E call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 0066A493 mov ecx, [0x00921F4C]
    W32(c.ecx + 0x854u, c.esi);  // 0066A499 mov [ecx+0x854], esi
    Push(c, 0x7F6024u);  // 0066A49F push 0x7F6024
    c.ecx = c.esp + 0xCu;  // 0066A4A4 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0066A4AD);  // 0066A4A8 call 0x0011EB50
    Push(c, 0x0u);  // 0066A4AD push 0x00
    Push(c, 0x0u);  // 0066A4AF push 0x00
    Push(c, 0x0u);  // 0066A4B1 push 0x00
    c.edx = c.esp + 0x14u;  // 0066A4B3 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0066A4B7 push 0xD786B4C
    Push(c, c.edx);  // 0066A4BC push edx
    W32(c.esp + 0x30u, 0x7u);  // 0066A4BD mov dword ptr [esp+0x30], 0x07
    CallAt(c, R32(0x9221C4u), 0x0066A4CB);  // 0066A4C5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0066A4CB add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0066A4CE lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0066A4D2 mov esi, eax
    W32(c.esp + 0x1Cu, c.edi);  // 0066A4D4 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0066A4DD);  // 0066A4D8 call 0x0011D640
    Push(c, 0x42000000u);  // 0066A4DD push 0x42000000
    Push(c, c.esi);  // 0066A4E2 push esi
    CallAt(c, R32(0x922DF4u), 0x0066A4E9);  // 0066A4E3 call [0x00922DF4]
    Push(c, 0x3EB33333u);  // 0066A4E9 push 0x3EB33333
    Push(c, c.esi);  // 0066A4EE push esi
    CallAt(c, R32(0x922C5Cu), 0x0066A4F5);  // 0066A4EF call [0x00922C5C]
    c.esp = c.esp + 0x10u;  // 0066A4F5 add esp, 0x10
    Push(c, 0x7F6024u);  // 0066A4F8 push 0x7F6024
    c.ecx = c.esp + 0xCu;  // 0066A4FD lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0066A506);  // 0066A501 call 0x0011EB50
    Push(c, c.ecx);  // 0066A506 push ecx
    c.eax = c.esp + 0xCu;  // 0066A507 lea eax, [esp+0x0C]
    c.ecx = c.esp;  // 0066A50B mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0066A50D mov [esp+0x14], esp
    Push(c, c.eax);  // 0066A511 push eax
    W32(c.esp + 0x24u, 0x8u);  // 0066A512 mov dword ptr [esp+0x24], 0x08
    CallAt(c, 0x0011D5E0, 0x0066A51F);  // 0066A51A call 0x0011D5E0
    Push(c, c.esi);  // 0066A51F push esi
    CallAt(c, R32(0x922C44u), 0x0066A526);  // 0066A520 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0066A526 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0066A529 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.edi);  // 0066A52D mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0066A536);  // 0066A531 call 0x0011D640
    Push(c, 0x1u);  // 0066A536 push 0x01
    Push(c, c.esi);  // 0066A538 push esi
    CallAt(c, R32(0x922D24u), 0x0066A53F);  // 0066A539 call [0x00922D24]
    Push(c, 0x4B095440u);  // 0066A53F push 0x4B095440
    Push(c, c.esi);  // 0066A544 push esi
    CallAt(c, R32(0x922C8Cu), 0x0066A54B);  // 0066A545 call [0x00922C8C]
    Push(c, 0x1Cu);  // 0066A54B push 0x1C
    CallAt(c, R32(0x922928u), 0x0066A553);  // 0066A54D call [0x00922928]
    c.esp = c.esp + 0x14u;  // 0066A553 add esp, 0x14
    if (c.eax != 0) {  // 0066A558 jz 0x0066A590
        W32(c.eax, 0x7F49F8u);  // 0066A55A mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 0066A560 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.esi);  // 0066A567 mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 0066A56A mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 0066A570 mov [eax+0x0C], ecx
        c.edx = R32(0x922EA4u);  // 0066A573 mov edx, [0x00922EA4]
        W32(c.eax + 0x10u, c.edx);  // 0066A579 mov [eax+0x10], edx
        c.ecx = R32(0x922EBCu);  // 0066A57C mov ecx, [0x00922EBC]
        W32(c.eax + 0x14u, c.ecx);  // 0066A582 mov [eax+0x14], ecx
        c.edx = R32(0x922EBCu);  // 0066A585 mov edx, [0x00922EBC]
        W32(c.eax + 0x18u, c.edx);  // 0066A58B mov [eax+0x18], edx
        goto loc_0066A592;  // 0066A58E jmp 0x0066A592
    }
    c.eax = 0u;  // 0066A590 xor eax, eax
loc_0066A592:
    Push(c, 0x0u);  // 0066A592 push 0x00
    Push(c, c.eax);  // 0066A594 push eax
    Push(c, c.esi);  // 0066A595 push esi
    Push(c, 0x0u);  // 0066A596 push 0x00
    Push(c, 0x0u);  // 0066A598 push 0x00
    Push(c, 0x0u);  // 0066A59A push 0x00
    CallAt(c, R32(0x92216Cu), 0x0066A5A2);  // 0066A59C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0066A5A2 add esp, 0x18
    Push(c, 0x7F9658u);  // 0066A5A5 push 0x7F9658
    c.ecx = c.esp + 0xCu;  // 0066A5AA lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0066A5B3);  // 0066A5AE call 0x0011EB50
    Push(c, c.ecx);  // 0066A5B3 push ecx
    c.eax = c.esp + 0xCu;  // 0066A5B4 lea eax, [esp+0x0C]
    c.ecx = c.esp;  // 0066A5B8 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0066A5BA mov [esp+0x14], esp
    Push(c, c.eax);  // 0066A5BE push eax
    W32(c.esp + 0x24u, 0x9u);  // 0066A5BF mov dword ptr [esp+0x24], 0x09
    CallAt(c, 0x0011D5E0, 0x0066A5CC);  // 0066A5C7 call 0x0011D5E0
    Push(c, c.esi);  // 0066A5CC push esi
    CallAt(c, R32(0x922D2Cu), 0x0066A5D3);  // 0066A5CD call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 0066A5D3 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0066A5D6 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.edi);  // 0066A5DA mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0066A5E3);  // 0066A5DE call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 0066A5E3 mov ecx, [0x00921F4C]
    W32(c.ecx + 0x840u, c.esi);  // 0066A5E9 mov [ecx+0x840], esi
    Push(c, 0x7F96D8u);  // 0066A5EF push 0x7F96D8
    c.ecx = c.esp + 0xCu;  // 0066A5F4 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0066A5FD);  // 0066A5F8 call 0x0011EB50
    Push(c, 0x0u);  // 0066A5FD push 0x00
    Push(c, 0x0u);  // 0066A5FF push 0x00
    Push(c, 0x0u);  // 0066A601 push 0x00
    c.edx = c.esp + 0x14u;  // 0066A603 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0066A607 push 0xD786B4C
    Push(c, c.edx);  // 0066A60C push edx
    W32(c.esp + 0x30u, 0xAu);  // 0066A60D mov dword ptr [esp+0x30], 0x0A
    CallAt(c, R32(0x9221C4u), 0x0066A61B);  // 0066A615 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0066A61B add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0066A61E lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0066A622 mov esi, eax
    W32(c.esp + 0x1Cu, c.edi);  // 0066A624 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0066A62D);  // 0066A628 call 0x0011D640
    Push(c, 0x42000000u);  // 0066A62D push 0x42000000
    Push(c, c.esi);  // 0066A632 push esi
    CallAt(c, R32(0x922DF4u), 0x0066A639);  // 0066A633 call [0x00922DF4]
    Push(c, 0x3EB33333u);  // 0066A639 push 0x3EB33333
    Push(c, c.esi);  // 0066A63E push esi
    CallAt(c, R32(0x922C5Cu), 0x0066A645);  // 0066A63F call [0x00922C5C]
    c.esp = c.esp + 0x10u;  // 0066A645 add esp, 0x10
    Push(c, 0x7F96D8u);  // 0066A648 push 0x7F96D8
    c.ecx = c.esp + 0xCu;  // 0066A64D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0066A656);  // 0066A651 call 0x0011EB50
    Push(c, c.ecx);  // 0066A656 push ecx
    c.eax = c.esp + 0xCu;  // 0066A657 lea eax, [esp+0x0C]
    c.ecx = c.esp;  // 0066A65B mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0066A65D mov [esp+0x14], esp
    Push(c, c.eax);  // 0066A661 push eax
    W32(c.esp + 0x24u, 0xBu);  // 0066A662 mov dword ptr [esp+0x24], 0x0B
    CallAt(c, 0x0011D5E0, 0x0066A66F);  // 0066A66A call 0x0011D5E0
    Push(c, c.esi);  // 0066A66F push esi
    CallAt(c, R32(0x922C44u), 0x0066A676);  // 0066A670 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0066A676 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0066A679 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.edi);  // 0066A67D mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0066A686);  // 0066A681 call 0x0011D640
    Push(c, 0x1u);  // 0066A686 push 0x01
    Push(c, c.esi);  // 0066A688 push esi
    CallAt(c, R32(0x922D24u), 0x0066A68F);  // 0066A689 call [0x00922D24]
    Push(c, 0x4B095440u);  // 0066A68F push 0x4B095440
    Push(c, c.esi);  // 0066A694 push esi
    CallAt(c, R32(0x922C8Cu), 0x0066A69B);  // 0066A695 call [0x00922C8C]
    Push(c, 0x1Cu);  // 0066A69B push 0x1C
    CallAt(c, R32(0x922928u), 0x0066A6A3);  // 0066A69D call [0x00922928]
    c.esp = c.esp + 0x14u;  // 0066A6A3 add esp, 0x14
    if (c.eax != 0) {  // 0066A6A8 jz 0x0066A6E0
        W32(c.eax, 0x7F49F8u);  // 0066A6AA mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 0066A6B0 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.esi);  // 0066A6B7 mov [eax+0x08], esi
        c.ecx = R32(0x922EBCu);  // 0066A6BA mov ecx, [0x00922EBC]
        W32(c.eax + 0xCu, c.ecx);  // 0066A6C0 mov [eax+0x0C], ecx
        c.edx = R32(0x922EA4u);  // 0066A6C3 mov edx, [0x00922EA4]
        W32(c.eax + 0x10u, c.edx);  // 0066A6C9 mov [eax+0x10], edx
        c.ecx = R32(0x922EBCu);  // 0066A6CC mov ecx, [0x00922EBC]
        W32(c.eax + 0x14u, c.ecx);  // 0066A6D2 mov [eax+0x14], ecx
        c.edx = R32(0x922EBCu);  // 0066A6D5 mov edx, [0x00922EBC]
        W32(c.eax + 0x18u, c.edx);  // 0066A6DB mov [eax+0x18], edx
        goto loc_0066A6E2;  // 0066A6DE jmp 0x0066A6E2
    }
    c.eax = 0u;  // 0066A6E0 xor eax, eax
loc_0066A6E2:
    Push(c, 0x0u);  // 0066A6E2 push 0x00
    Push(c, c.eax);  // 0066A6E4 push eax
    Push(c, c.esi);  // 0066A6E5 push esi
    Push(c, 0x0u);  // 0066A6E6 push 0x00
    Push(c, 0x0u);  // 0066A6E8 push 0x00
    Push(c, 0x0u);  // 0066A6EA push 0x00
    CallAt(c, R32(0x92216Cu), 0x0066A6F2);  // 0066A6EC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0066A6F2 add esp, 0x18
    Push(c, 0x7F9680u);  // 0066A6F5 push 0x7F9680
    c.ecx = c.esp + 0xCu;  // 0066A6FA lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0066A703);  // 0066A6FE call 0x0011EB50
    Push(c, c.ecx);  // 0066A703 push ecx
    c.eax = c.esp + 0xCu;  // 0066A704 lea eax, [esp+0x0C]
    c.ecx = c.esp;  // 0066A708 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0066A70A mov [esp+0x14], esp
    Push(c, c.eax);  // 0066A70E push eax
    W32(c.esp + 0x24u, 0xCu);  // 0066A70F mov dword ptr [esp+0x24], 0x0C
    CallAt(c, 0x0011D5E0, 0x0066A71C);  // 0066A717 call 0x0011D5E0
    Push(c, c.esi);  // 0066A71C push esi
    CallAt(c, R32(0x922D2Cu), 0x0066A723);  // 0066A71D call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 0066A723 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0066A726 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.edi);  // 0066A72A mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0066A733);  // 0066A72E call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 0066A733 mov ecx, [0x00921F4C]
    W32(c.ecx + 0x8E8u, c.esi);  // 0066A739 mov [ecx+0x8E8], esi
    Push(c, 0x80C900u);  // 0066A73F push 0x80C900
    c.ecx = c.esp + 0xCu;  // 0066A744 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0066A74D);  // 0066A748 call 0x0011EB50
    Push(c, 0x1u);  // 0066A74D push 0x01
    Push(c, 0x0u);  // 0066A74F push 0x00
    Push(c, 0x0u);  // 0066A751 push 0x00
    c.edx = c.esp + 0x14u;  // 0066A753 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0066A757 push 0xD786B4C
    Push(c, c.edx);  // 0066A75C push edx
    W32(c.esp + 0x30u, 0xDu);  // 0066A75D mov dword ptr [esp+0x30], 0x0D
    CallAt(c, R32(0x9221C4u), 0x0066A76B);  // 0066A765 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0066A76B add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0066A76E lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0066A772 mov esi, eax
    W32(c.esp + 0x1Cu, c.edi);  // 0066A774 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0066A77D);  // 0066A778 call 0x0011D640
    Push(c, c.esi);  // 0066A77D push esi
    CallAt(c, R32(0x922214u), 0x0066A784);  // 0066A77E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0066A784 add esp, 0x04
    if (c.eax != 0) {  // 0066A789 jz 0x0066A810
        Push(c, 0x42000000u);  // 0066A78F push 0x42000000
        Push(c, c.esi);  // 0066A794 push esi
        CallAt(c, R32(0x922DF4u), 0x0066A79B);  // 0066A795 call [0x00922DF4]
        Push(c, 0x3EB33333u);  // 0066A79B push 0x3EB33333
        Push(c, c.esi);  // 0066A7A0 push esi
        CallAt(c, R32(0x922C5Cu), 0x0066A7A7);  // 0066A7A1 call [0x00922C5C]
        Push(c, 0x1u);  // 0066A7A7 push 0x01
        Push(c, c.esi);  // 0066A7A9 push esi
        CallAt(c, R32(0x922D24u), 0x0066A7B0);  // 0066A7AA call [0x00922D24]
        Push(c, 0x4B095440u);  // 0066A7B0 push 0x4B095440
        Push(c, c.esi);  // 0066A7B5 push esi
        CallAt(c, R32(0x922C8Cu), 0x0066A7BC);  // 0066A7B6 call [0x00922C8C]
        c.esp = c.esp + 0x1Cu;  // 0066A7BC add esp, 0x1C
        c.eax = c.esp;  // 0066A7BF mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 0066A7C1 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 0066A7C5 mov [eax], esi
        CallAt(c, 0x001929D0, 0x0066A7CC);  // 0066A7C7 call 0x001929D0
        c.esp = c.esp + 0x4u;  // 0066A7CC add esp, 0x04
        Push(c, 0x813CC4u);  // 0066A7CF push 0x813CC4
        c.ecx = c.esp + 0x10u;  // 0066A7D4 lea ecx, [esp+0x10]
        W8(c.eax, uint8_t(0x1u));  // 0066A7D8 mov byte ptr [eax], 0x01
        CallAt(c, 0x0011EB50, 0x0066A7E0);  // 0066A7DB call 0x0011EB50
        Push(c, c.ecx);  // 0066A7E0 push ecx
        c.eax = c.esp + 0x10u;  // 0066A7E1 lea eax, [esp+0x10]
        c.ecx = c.esp;  // 0066A7E5 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 0066A7E7 mov [esp+0x14], esp
        Push(c, c.eax);  // 0066A7EB push eax
        W32(c.esp + 0x24u, 0xEu);  // 0066A7EC mov dword ptr [esp+0x24], 0x0E
        CallAt(c, 0x0011D5E0, 0x0066A7F9);  // 0066A7F4 call 0x0011D5E0
        Push(c, c.esi);  // 0066A7F9 push esi
        CallAt(c, R32(0x922D2Cu), 0x0066A800);  // 0066A7FA call [0x00922D2C]
        c.esp = c.esp + 0x8u;  // 0066A800 add esp, 0x08
        c.ecx = c.esp + 0xCu;  // 0066A803 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.edi);  // 0066A807 mov [esp+0x1C], edi
        CallAt(c, 0x0011D640, 0x0066A810);  // 0066A80B call 0x0011D640
    }
    c.ecx = R32(0x921F4Cu);  // 0066A810 mov ecx, [0x00921F4C]
    Push(c, 0x0u);  // 0066A816 push 0x00
    W32(c.ecx + 0x900u, c.esi);  // 0066A818 mov [ecx+0x900], esi
    c.edx = R32(0x921F4Cu);  // 0066A81E mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0066A824 mov eax, [edx+0x8E8]
    Push(c, 0x1u);  // 0066A82A push 0x01
    Push(c, 0x0u);  // 0066A82C push 0x00
    Push(c, c.eax);  // 0066A82E push eax
    CallAt(c, R32(0x9223A0u), 0x0066A835);  // 0066A82F call [0x009223A0]
    c.ecx = R32(0x921F4Cu);  // 0066A835 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x840u);  // 0066A83B mov edx, [ecx+0x840]
    Push(c, 0x0u);  // 0066A841 push 0x00
    Push(c, 0x1u);  // 0066A843 push 0x01
    Push(c, 0x0u);  // 0066A845 push 0x00
    Push(c, c.edx);  // 0066A847 push edx
    CallAt(c, R32(0x9223A0u), 0x0066A84E);  // 0066A848 call [0x009223A0]
    c.eax = R32(0x921F4Cu);  // 0066A84E mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x854u);  // 0066A853 mov ecx, [eax+0x854]
    Push(c, 0x0u);  // 0066A859 push 0x00
    Push(c, 0x1u);  // 0066A85B push 0x01
    Push(c, 0x0u);  // 0066A85D push 0x00
    Push(c, c.ecx);  // 0066A85F push ecx
    CallAt(c, R32(0x9223A0u), 0x0066A866);  // 0066A860 call [0x009223A0]
    c.edx = R32(0x921F4Cu);  // 0066A866 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x898u);  // 0066A86C mov eax, [edx+0x898]
    Push(c, 0x0u);  // 0066A872 push 0x00
    Push(c, 0x1u);  // 0066A874 push 0x01
    Push(c, 0x0u);  // 0066A876 push 0x00
    Push(c, c.eax);  // 0066A878 push eax
    CallAt(c, R32(0x9223A0u), 0x0066A87F);  // 0066A879 call [0x009223A0]
    c.ecx = R32(0x921F4Cu);  // 0066A87F mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x900u);  // 0066A885 mov edx, [ecx+0x900]
    c.esp = c.esp + 0x40u;  // 0066A88B add esp, 0x40
    Push(c, 0x0u);  // 0066A88E push 0x00
    Push(c, 0x1u);  // 0066A890 push 0x01
    Push(c, 0x0u);  // 0066A892 push 0x00
    Push(c, c.edx);  // 0066A894 push edx
    CallAt(c, R32(0x9223A0u), 0x0066A89B);  // 0066A895 call [0x009223A0]
    c.ecx = R32(c.esp + 0x24u);  // 0066A89B mov ecx, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 0066A89F add esp, 0x10
    c.edi = Pop(c);  // 0066A8A2 pop edi
    W32(c.fs_base, c.ecx);  // 0066A8A3 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0066A8AA pop esi
    c.esp = c.esp + 0x18u;  // 0066A8AB add esp, 0x18
    return Ret(c);  // 0066A8AE ret
}

// BroLvl_troina_GetFunctionByHash (00681440): looks a script function up by its name hash ([esp+4], a tree of compares): writes its four handler words (function and wrapper pointers or 0) through the out pointers [esp+8]..[esp+0x14] that are not null; an unknown hash writes nothing
void BroLvl_troina_GetFunctionByHash(X86Context& c) {
    bool zf = false;  // the zero flag of the compares that the shared jz/jnz below read
    c.eax = R32(c.esp + 0x4u);  // 00681440 mov eax, [esp+0x04]
    if (c.eax > 0x80CAB64Fu) goto loc_006822D3;  // 00681449 jnbe 0x006822D3
    if (c.eax == 0x80CAB64Fu) goto loc_00681590;  // 0068144F jz 0x00681590
    if (c.eax > 0x32222D6Eu) goto loc_00681CC6;  // 0068145A jnbe 0x00681CC6
    if (c.eax == 0x32222D6Eu) goto loc_00681590;  // 00681460 jz 0x00681590
    if (c.eax > 0x185CAC5Bu) goto loc_00681987;  // 0068146B jnbe 0x00681987
    if (c.eax == 0x185CAC5Bu) goto loc_00681590;  // 00681471 jz 0x00681590
    if (c.eax > 0x95A5675u) goto loc_00681795;  // 0068147C jnbe 0x00681795
    if (c.eax == 0x95A5675u) goto loc_00681D7C;  // 00681482 jz 0x00681D7C
    if (c.eax > 0x53FE992u) goto loc_00681688;  // 0068148D jnbe 0x00681688
    if (c.eax == 0x53FE992u) goto loc_0068164B;  // 00681493 jz 0x0068164B
    if (c.eax > 0x398AE8u) goto loc_0068156E;  // 0068149E jnbe 0x0068156E
    if (c.eax == 0x398AE8u) goto loc_00681535;  // 006814A4 jz 0x00681535
    if (c.eax <= 0x32BC4Bu) {  // 006814AF jnbe 0x006814D7
        if (c.eax == 0x32BC4Bu) goto loc_00681B43;  // 006814B1 jz 0x00681B43
        if (c.eax == 0x1B227u) goto loc_00682205;  // 006814BC jz 0x00682205
        if (c.eax == 0x30B1C2u) goto loc_006816C7;  // 006814C7 jz 0x006816C7
        zf = c.eax == 0x325B53u;  // 006814CD cmp eax, 0x325B53
        goto loc_006816C1;  // 006814D2 jmp 0x006816C1
    }
    if (c.eax == 0x339844u) goto loc_00681743;  // 006814DC jz 0x00681743
    if (c.eax == 0x382B25u) goto loc_00681590;  // 006814E7 jz 0x00681590
    zf = c.eax == 0x38B194u;  // 006814ED cmp eax, 0x38B194
loc_006814F2:
    if (!zf) goto loc_006815C8;  // 006814F2 jnz 0x006815C8
loc_006814F8:
    c.eax = R32(c.esp + 0x8u);  // 006814F8 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006814FE jz 0x00681506
        W32(c.eax, 0x0u);  // 00681500 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00681506 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0068150C jz 0x00681514
        W32(c.eax, 0x458F30u);  // 0068150E mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00681514 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0068151A jz 0x00681522
        W32(c.eax, 0x0u);  // 0068151C mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00681522 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006815C8;  // 00681528 jz 0x006815C8
    W32(c.eax, 0x458EC0u);  // 0068152E mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00681534 ret
loc_00681535:
    c.eax = R32(c.esp + 0x8u);  // 00681535 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0068153B jz 0x00681543
        W32(c.eax, 0x0u);  // 0068153D mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00681543 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00681549 jz 0x00681551
        W32(c.eax, 0x458F30u);  // 0068154B mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00681551 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00681557 jz 0x0068155F
        W32(c.eax, 0x0u);  // 00681559 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0068155F mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006815C8;  // 00681565 jz 0x006815C8
    W32(c.eax, 0x458EC0u);  // 00681567 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0068156D ret
loc_0068156E:
    if (c.eax > 0x2F1DFC6u) goto loc_00681604;  // 00681573 jnbe 0x00681604
    if (c.eax == 0x2F1DFC6u) goto loc_00681590;  // 00681579 jz 0x00681590
    if (c.eax == 0x1757A0Eu) goto loc_006815CB;  // 00681580 jz 0x006815CB
    if (c.eax == 0x26E8E55u) goto loc_00681590;  // 00681587 jz 0x00681590
    zf = c.eax == 0x2D62A20u;  // 00681589 cmp eax, 0x2D62A20
loc_0068158E:
    if (!zf) goto loc_006815C8;  // 0068158E jnz 0x006815C8
loc_00681590:
    c.eax = R32(c.esp + 0x8u);  // 00681590 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00681596 jz 0x0068159E
        W32(c.eax, 0x11DA60u);  // 00681598 mov dword ptr [eax], 0x11DA60
    }
    c.eax = R32(c.esp + 0xCu);  // 0068159E mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006815A4 jz 0x006815AC
        W32(c.eax, 0x458F30u);  // 006815A6 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 006815AC mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006815B2 jz 0x006815BA
        W32(c.eax, 0x11DA70u);  // 006815B4 mov dword ptr [eax], 0x11DA70
    }
    c.eax = R32(c.esp + 0x14u);  // 006815BA mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006815C8;  // 006815C0 jz 0x006815C8
    W32(c.eax, 0x458EC0u);  // 006815C2 mov dword ptr [eax], 0x458EC0
loc_006815C8:
    return Ret(c);  // 006815C8 ret
loc_006815C9:
    if (!zf) goto loc_006815C8;  // 006815C9 jnz 0x006815C8
loc_006815CB:
    c.eax = R32(c.esp + 0x8u);  // 006815CB mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006815D1 jz 0x006815D9
        W32(c.eax, 0x11DA40u);  // 006815D3 mov dword ptr [eax], 0x11DA40
    }
    c.eax = R32(c.esp + 0xCu);  // 006815D9 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006815DF jz 0x006815E7
        W32(c.eax, 0x458ED0u);  // 006815E1 mov dword ptr [eax], 0x458ED0
    }
    c.eax = R32(c.esp + 0x10u);  // 006815E7 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006815ED jz 0x006815F5
        W32(c.eax, 0x11DA90u);  // 006815EF mov dword ptr [eax], 0x11DA90
    }
    c.eax = R32(c.esp + 0x14u);  // 006815F5 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006815C8;  // 006815FB jz 0x006815C8
    W32(c.eax, 0x458EC0u);  // 006815FD mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00681603 ret
loc_00681604:
    if (c.eax == 0x3375C37u) goto loc_00681590;  // 00681609 jz 0x00681590
    zf = c.eax == 0x5374CC6u;  // 0068160B cmp eax, 0x5374CC6
loc_00681610:
    if (!zf) goto loc_006815C8;  // 00681610 jnz 0x006815C8
loc_00681612:
    c.eax = R32(c.esp + 0x8u);  // 00681612 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00681618 jz 0x00681620
        W32(c.eax, 0x0u);  // 0068161A mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00681620 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00681626 jz 0x0068162E
        W32(c.eax, 0x458F30u);  // 00681628 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0068162E mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00681634 jz 0x0068163C
        W32(c.eax, 0x0u);  // 00681636 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0068163C mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006815C8;  // 00681642 jz 0x006815C8
    W32(c.eax, 0x458EC0u);  // 00681644 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0068164A ret
loc_0068164B:
    c.eax = R32(c.esp + 0x8u);  // 0068164B mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00681651 jz 0x00681659
        W32(c.eax, 0x0u);  // 00681653 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00681659 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0068165F jz 0x00681667
        W32(c.eax, 0x45E600u);  // 00681661 mov dword ptr [eax], 0x45E600
    }
    c.eax = R32(c.esp + 0x10u);  // 00681667 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0068166D jz 0x00681675
        W32(c.eax, 0x0u);  // 0068166F mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00681675 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006815C8;  // 0068167B jz 0x006815C8
    W32(c.eax, 0x45E660u);  // 00681681 mov dword ptr [eax], 0x45E660
    return Ret(c);  // 00681687 ret
loc_00681688:
    if (c.eax > 0x6F63273u) goto loc_00681715;  // 0068168D jnbe 0x00681715
    if (c.eax == 0x6F63273u) goto loc_00681590;  // 00681693 jz 0x00681590
    if (c.eax > 0x5D2529Au) goto loc_00681704;  // 0068169E jnbe 0x00681704
    if (c.eax == 0x5D2529Au) goto loc_00682C05;  // 006816A0 jz 0x00682C05
    if (c.eax == 0x5903940u) goto loc_00681590;  // 006816AB jz 0x00681590
    if (c.eax == 0x5A82FEDu) goto loc_00681590;  // 006816B6 jz 0x00681590
    zf = c.eax == 0x5C4CEB7u;  // 006816BC cmp eax, 0x5C4CEB7
loc_006816C1:
    if (!zf) goto loc_006815C8;  // 006816C1 jnz 0x006815C8
loc_006816C7:
    c.eax = R32(c.esp + 0x8u);  // 006816C7 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006816CD jz 0x006816D5
        W32(c.eax, 0x0u);  // 006816CF mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 006816D5 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006816DB jz 0x006816E3
        W32(c.eax, 0x45CFD0u);  // 006816DD mov dword ptr [eax], 0x45CFD0
    }
    c.eax = R32(c.esp + 0x10u);  // 006816E3 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006816E9 jz 0x006816F1
        W32(c.eax, 0x0u);  // 006816EB mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 006816F1 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006815C8;  // 006816F7 jz 0x006815C8
    W32(c.eax, 0x45E330u);  // 006816FD mov dword ptr [eax], 0x45E330
    return Ret(c);  // 00681703 ret
loc_00681704:
    if (c.eax == 0x605894Eu) goto loc_006816C7;  // 00681709 jz 0x006816C7
    zf = c.eax == 0x62BEA65u;  // 0068170B cmp eax, 0x62BEA65
    goto loc_00682BFF;  // 00681710 jmp 0x00682BFF
loc_00681715:
    if (c.eax > 0x7355C08u) goto loc_00681780;  // 0068171A jnbe 0x00681780
    if (c.eax == 0x7355C08u) goto loc_006815CB;  // 0068171C jz 0x006815CB
    if (c.eax == 0x70009E5u) goto loc_006815CB;  // 00681727 jz 0x006815CB
    if (c.eax == 0x70B8A34u) goto loc_00681590;  // 00681732 jz 0x00681590
    zf = c.eax == 0x718B2C3u;  // 00681738 cmp eax, 0x718B2C3
loc_0068173D:
    if (!zf) goto loc_006815C8;  // 0068173D jnz 0x006815C8
loc_00681743:
    c.eax = R32(c.esp + 0x8u);  // 00681743 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00681749 jz 0x00681751
        W32(c.eax, 0x0u);  // 0068174B mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00681751 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00681757 jz 0x0068175F
        W32(c.eax, 0x458E20u);  // 00681759 mov dword ptr [eax], 0x458E20
    }
    c.eax = R32(c.esp + 0x10u);  // 0068175F mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00681765 jz 0x0068176D
        W32(c.eax, 0x0u);  // 00681767 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0068176D mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006815C8;  // 00681773 jz 0x006815C8
    W32(c.eax, 0x458EC0u);  // 00681779 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0068177F ret
loc_00681780:
    if (c.eax == 0x86550BEu) goto loc_00681590;  // 00681785 jz 0x00681590
    zf = c.eax == 0x881AAD6u;  // 0068178B cmp eax, 0x881AAD6
    goto loc_0068158E;  // 00681790 jmp 0x0068158E
loc_00681795:
    if (c.eax > 0x12993A44u) goto loc_006818BD;  // 0068179A jnbe 0x006818BD
    if (c.eax == 0x12993A44u) goto loc_00681880;  // 006817A0 jz 0x00681880
    if (c.eax > 0xD60FB3Du) goto loc_0068183E;  // 006817AB jnbe 0x0068183E
    if (c.eax == 0xD60FB3Du) goto loc_00681B43;  // 006817B1 jz 0x00681B43
    if (c.eax <= 0xBFD0E20u) {  // 006817BC jnbe 0x006817E4
        if (c.eax == 0xBFD0E20u) goto loc_00681590;  // 006817BE jz 0x00681590
        if (c.eax == 0xAA8C328u) goto loc_00681743;  // 006817C9 jz 0x00681743
        if (c.eax == 0xAEDCB08u) goto loc_00682C05;  // 006817D4 jz 0x00682C05
        zf = c.eax == 0xBC3EFC4u;  // 006817DA cmp eax, 0xBC3EFC4
        goto loc_0068158E;  // 006817DF jmp 0x0068158E
    }
    if (c.eax == 0xC4D3FA0u) goto loc_00682C05;  // 006817E9 jz 0x00682C05
    if (c.eax == 0xCA29C7Fu) goto loc_00681801;  // 006817F4 jz 0x00681801
    zf = c.eax == 0xCCEE5C1u;  // 006817F6 cmp eax, 0xCCEE5C1
loc_006817FB:
    if (!zf) goto loc_006815C8;  // 006817FB jnz 0x006815C8
loc_00681801:
    c.eax = R32(c.esp + 0x8u);  // 00681801 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00681807 jz 0x0068180F
        W32(c.eax, 0x0u);  // 00681809 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0068180F mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00681815 jz 0x0068181D
        W32(c.eax, 0x458F30u);  // 00681817 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0068181D mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00681823 jz 0x0068182B
        W32(c.eax, 0x0u);  // 00681825 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0068182B mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006815C8;  // 00681831 jz 0x006815C8
    W32(c.eax, 0x458EC0u);  // 00681837 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0068183D ret
loc_0068183E:
    if (c.eax <= 0xF865995u) {  // 00681843 jnbe 0x0068186B
        if (c.eax == 0xF865995u) goto loc_00681590;  // 00681845 jz 0x00681590
        if (c.eax == 0xE22C955u) goto loc_00681590;  // 00681850 jz 0x00681590
        if (c.eax == 0xE297820u) goto loc_00681590;  // 0068185B jz 0x00681590
        zf = c.eax == 0xE625B35u;  // 00681861 cmp eax, 0xE625B35
        goto loc_0068158E;  // 00681866 jmp 0x0068158E
    }
    if (c.eax == 0xFC14A52u) goto loc_00681743;  // 00681870 jz 0x00681743
    zf = c.eax == 0xFEDDBEAu;  // 00681876 cmp eax, 0xFEDDBEA
    goto loc_0068158E;  // 0068187B jmp 0x0068158E
loc_00681880:
    c.eax = R32(c.esp + 0x8u);  // 00681880 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00681886 jz 0x0068188E
        W32(c.eax, 0x0u);  // 00681888 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0068188E mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00681894 jz 0x0068189C
        W32(c.eax, 0x45BC20u);  // 00681896 mov dword ptr [eax], 0x45BC20
    }
    c.eax = R32(c.esp + 0x10u);  // 0068189C mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006818A2 jz 0x006818AA
        W32(c.eax, 0x0u);  // 006818A4 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 006818AA mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006815C8;  // 006818B0 jz 0x006815C8
    W32(c.eax, 0x45BC80u);  // 006818B6 mov dword ptr [eax], 0x45BC80
    return Ret(c);  // 006818BC ret
loc_006818BD:
    if (c.eax <= 0x166FE566u) {  // 006818C2 jnbe 0x0068190C
        if (c.eax == 0x166FE566u) goto loc_006815CB;  // 006818C4 jz 0x006815CB
        if (c.eax <= 0x14B95ADAu) {  // 006818CF jnbe 0x006818F7
            if (c.eax == 0x14B95ADAu) goto loc_00681743;  // 006818D1 jz 0x00681743
            if (c.eax == 0x14264808u) goto loc_006815CB;  // 006818DC jz 0x006815CB
            if (c.eax == 0x142A3D9Eu) goto loc_00682C05;  // 006818E7 jz 0x00682C05
            zf = c.eax == 0x147BEB00u;  // 006818ED cmp eax, 0x147BEB00
            goto loc_0068158E;  // 006818F2 jmp 0x0068158E
        }
        if (c.eax == 0x16246D58u) goto loc_00681590;  // 006818FC jz 0x00681590
        zf = c.eax == 0x1666E7CFu;  // 00681902 cmp eax, 0x1666E7CF
        goto loc_006815C9;  // 00681907 jmp 0x006815C9
    }
    if (c.eax <= 0x175567A8u) {  // 00681911 jnbe 0x00681939
        if (c.eax == 0x175567A8u) goto loc_00681801;  // 00681913 jz 0x00681801
        if (c.eax == 0x16E6CF7Eu) goto loc_00682C05;  // 0068191E jz 0x00682C05
        if (c.eax == 0x17138232u) goto loc_00682C05;  // 00681929 jz 0x00682C05
        zf = c.eax == 0x1751689Cu;  // 0068192F cmp eax, 0x1751689C
        goto loc_0068158E;  // 00681934 jmp 0x0068158E
    }
    if (c.eax != 0x1791F035u) {  // 0068193E jz 0x0068194A
        zf = c.eax == 0x185C2BEBu;  // 00681940 cmp eax, 0x185C2BEB
        goto loc_006821FF;  // 00681945 jmp 0x006821FF
    }
    c.eax = R32(c.esp + 0x8u);  // 0068194A mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00681950 jz 0x00681958
        W32(c.eax, 0x0u);  // 00681952 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00681958 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0068195E jz 0x00681966
        W32(c.eax, 0x45E150u);  // 00681960 mov dword ptr [eax], 0x45E150
    }
    c.eax = R32(c.esp + 0x10u);  // 00681966 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0068196C jz 0x00681974
        W32(c.eax, 0x0u);  // 0068196E mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00681974 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006815C8;  // 0068197A jz 0x006815C8
    W32(c.eax, 0x45E330u);  // 00681980 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 00681986 ret
loc_00681987:
    if (c.eax <= 0x230139DEu) {  // 0068198C jnbe 0x00681AD6
        if (c.eax == 0x230139DEu) goto loc_006814F8;  // 00681992 jz 0x006814F8
        if (c.eax <= 0x1EA97196u) {  // 0068199D jnbe 0x00681A45
            if (c.eax == 0x1EA97196u) goto loc_00681743;  // 006819A3 jz 0x00681743
            if (c.eax <= 0x1B231515u) {  // 006819AE jnbe 0x00681A03
                if (c.eax == 0x1B231515u) goto loc_00682C05;  // 006819B0 jz 0x00682C05
                if (c.eax <= 0x19738AF8u) {  // 006819BB jnbe 0x006819E3
                    if (c.eax == 0x19738AF8u) goto loc_00681743;  // 006819BD jz 0x00681743
                    if (c.eax == 0x185DADCAu) goto loc_00681743;  // 006819C8 jz 0x00681743
                    if (c.eax == 0x18B0887Bu) goto loc_00681743;  // 006819D3 jz 0x00681743
                    zf = c.eax == 0x18CD6AF8u;  // 006819D9 cmp eax, 0x18CD6AF8
                    goto loc_0068158E;  // 006819DE jmp 0x0068158E
                }
                if (c.eax == 0x19A3D654u) goto loc_00681743;  // 006819E8 jz 0x00681743
                if (c.eax == 0x1A7E7545u) goto loc_00682C05;  // 006819F3 jz 0x00682C05
                zf = c.eax == 0x1AA720D8u;  // 006819F9 cmp eax, 0x1AA720D8
                goto loc_0068158E;  // 006819FE jmp 0x0068158E
            }
            if (c.eax <= 0x1DE0C645u) {  // 00681A08 jnbe 0x00681A30
                if (c.eax == 0x1DE0C645u) goto loc_00681801;  // 00681A0A jz 0x00681801
                if (c.eax == 0x1CC418A4u) goto loc_00682C05;  // 00681A15 jz 0x00682C05
                if (c.eax == 0x1CC76848u) goto loc_00682C05;  // 00681A20 jz 0x00682C05
                zf = c.eax == 0x1CCAAAF3u;  // 00681A26 cmp eax, 0x1CCAAAF3
                goto loc_0068158E;  // 00681A2B jmp 0x0068158E
            }
            if (c.eax == 0x1E0D2E88u) goto loc_00682C05;  // 00681A35 jz 0x00682C05
            zf = c.eax == 0x1E46F957u;  // 00681A3B cmp eax, 0x1E46F957
            goto loc_0068173D;  // 00681A40 jmp 0x0068173D
        }
        if (c.eax <= 0x22282CA0u) {  // 00681A4A jnbe 0x00681A94
            if (c.eax == 0x22282CA0u) goto loc_00682C05;  // 00681A4C jz 0x00682C05
            if (c.eax <= 0x210B183Cu) {  // 00681A57 jnbe 0x00681A7F
                if (c.eax == 0x210B183Cu) goto loc_00682C05;  // 00681A59 jz 0x00682C05
                if (c.eax == 0x1EE3F374u) goto loc_00681590;  // 00681A64 jz 0x00681590
                if (c.eax == 0x1FBF2135u) goto loc_00682C05;  // 00681A6F jz 0x00682C05
                zf = c.eax == 0x20B11EFCu;  // 00681A75 cmp eax, 0x20B11EFC
                goto loc_0068158E;  // 00681A7A jmp 0x0068158E
            }
            if (c.eax == 0x217D7784u) goto loc_00681743;  // 00681A84 jz 0x00681743
            zf = c.eax == 0x2181000Bu;  // 00681A8A cmp eax, 0x2181000B
            goto loc_006817FB;  // 00681A8F jmp 0x006817FB
        }
        if (c.eax <= 0x22950D34u) {  // 00681A99 jnbe 0x00681AC1
            if (c.eax == 0x22950D34u) goto loc_00682C05;  // 00681A9B jz 0x00682C05
            if (c.eax == 0x2263CE3Du) goto loc_00681590;  // 00681AA6 jz 0x00681590
            if (c.eax == 0x2266F963u) goto loc_00681590;  // 00681AB1 jz 0x00681590
            zf = c.eax == 0x227464A0u;  // 00681AB7 cmp eax, 0x227464A0
            goto loc_0068158E;  // 00681ABC jmp 0x0068158E
        }
        if (c.eax == 0x2297B461u) goto loc_006815CB;  // 00681AC6 jz 0x006815CB
        zf = c.eax == 0x22CB4CDDu;  // 00681ACC cmp eax, 0x22CB4CDD
        goto loc_00682BFF;  // 00681AD1 jmp 0x00682BFF
    }
    if (c.eax > 0x2CDBAAD4u) goto loc_00681BFC;  // 00681ADB jnbe 0x00681BFC
    if (c.eax == 0x2CDBAAD4u) goto loc_00681743;  // 00681AE1 jz 0x00681743
    if (c.eax > 0x27F6BBD8u) goto loc_00681B80;  // 00681AEC jnbe 0x00681B80
    if (c.eax == 0x27F6BBD8u) goto loc_00681590;  // 00681AF2 jz 0x00681590
    if (c.eax <= 0x262B2A4Bu) {  // 00681AFD jnbe 0x00681B21
        if (c.eax == 0x262B2A4Bu) goto loc_00681743;  // 00681AFF jz 0x00681743
        if (c.eax == 0x236FC839u) goto loc_00681B43;  // 00681B0A jz 0x00681B43
        if (c.eax == 0x257ACBA4u) goto loc_00681590;  // 00681B11 jz 0x00681590
        zf = c.eax == 0x25BF26C6u;  // 00681B17 cmp eax, 0x25BF26C6
        goto loc_006815C9;  // 00681B1C jmp 0x006815C9
    }
    if (c.eax == 0x2663B762u) goto loc_00681590;  // 00681B26 jz 0x00681590
    if (c.eax == 0x27CC2178u) goto loc_00681B43;  // 00681B31 jz 0x00681B43
    zf = c.eax == 0x27ED5A85u;  // 00681B33 cmp eax, 0x27ED5A85
    goto loc_0068158E;  // 00681B38 jmp 0x0068158E
loc_00681B3D:
    if (!zf) goto loc_006815C8;  // 00681B3D jnz 0x006815C8
loc_00681B43:
    c.eax = R32(c.esp + 0x8u);  // 00681B43 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00681B49 jz 0x00681B51
        W32(c.eax, 0x0u);  // 00681B4B mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00681B51 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00681B57 jz 0x00681B5F
        W32(c.eax, 0x458F30u);  // 00681B59 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00681B5F mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00681B65 jz 0x00681B6D
        W32(c.eax, 0x0u);  // 00681B67 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00681B6D mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006815C8;  // 00681B73 jz 0x006815C8
    W32(c.eax, 0x458EC0u);  // 00681B79 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00681B7F ret
loc_00681B80:
    if (c.eax <= 0x2A11980Eu) {  // 00681B85 jnbe 0x00681BA9
        if (c.eax == 0x2A11980Eu) goto loc_00682C05;  // 00681B87 jz 0x00682C05
        if (c.eax == 0x2861269Au) goto loc_00681590;  // 00681B92 jz 0x00681590
        if (c.eax == 0x28667A5Bu) goto loc_00681B43;  // 00681B9D jz 0x00681B43
        zf = c.eax == 0x28CE30A6u;  // 00681B9F cmp eax, 0x28CE30A6
        goto loc_00682BFF;  // 00681BA4 jmp 0x00682BFF
    }
    if (c.eax == 0x2AFA5406u) goto loc_00681801;  // 00681BAE jz 0x00681801
    if (c.eax != 0x2CD69A2Au) goto loc_006815C8;  // 00681BB9 jnz 0x006815C8
    c.eax = R32(c.esp + 0x8u);  // 00681BBF mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00681BC5 jz 0x00681BCD
        W32(c.eax, 0x0u);  // 00681BC7 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00681BCD mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00681BD3 jz 0x00681BDB
        W32(c.eax, 0x45E270u);  // 00681BD5 mov dword ptr [eax], 0x45E270
    }
    c.eax = R32(c.esp + 0x10u);  // 00681BDB mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00681BE1 jz 0x00681BE9
        W32(c.eax, 0x0u);  // 00681BE3 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00681BE9 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006815C8;  // 00681BEF jz 0x006815C8
    W32(c.eax, 0x45E330u);  // 00681BF5 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 00681BFB ret
loc_00681BFC:
    if (c.eax <= 0x2EECEFB8u) {  // 00681C01 jnbe 0x00681C4B
        if (c.eax == 0x2EECEFB8u) goto loc_00681743;  // 00681C03 jz 0x00681743
        if (c.eax <= 0x2DF5BA35u) {  // 00681C0E jnbe 0x00681C36
            if (c.eax == 0x2DF5BA35u) goto loc_00681590;  // 00681C10 jz 0x00681590
            if (c.eax == 0x2D4A70B5u) goto loc_006815CB;  // 00681C1B jz 0x006815CB
            if (c.eax == 0x2D7DB3F6u) goto loc_006814F8;  // 00681C26 jz 0x006814F8
            zf = c.eax == 0x2DAE9972u;  // 00681C2C cmp eax, 0x2DAE9972
            goto loc_00682BFF;  // 00681C31 jmp 0x00682BFF
        }
        if (c.eax == 0x2E267BEBu) goto loc_00681B43;  // 00681C3B jz 0x00681B43
        zf = c.eax == 0x2EBDBC24u;  // 00681C41 cmp eax, 0x2EBDBC24
        goto loc_0068158E;  // 00681C46 jmp 0x0068158E
    }
    if (c.eax <= 0x2F68C7A5u) {  // 00681C50 jnbe 0x00681CB1
        if (c.eax == 0x2F68C7A5u) goto loc_00681B43;  // 00681C52 jz 0x00681B43
        if (c.eax == 0x2F2D9764u) goto loc_00681590;  // 00681C5D jz 0x00681590
        if (c.eax != 0x2F31323Bu) {  // 00681C68 jz 0x00681C74
            zf = c.eax == 0x2F66B4D8u;  // 00681C6A cmp eax, 0x2F66B4D8
            goto loc_0068158E;  // 00681C6F jmp 0x0068158E
        }
        c.eax = R32(c.esp + 0x8u);  // 00681C74 mov eax, [esp+0x08]
        if (c.eax != 0) {  // 00681C7A jz 0x00681C82
            W32(c.eax, 0x0u);  // 00681C7C mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 00681C82 mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 00681C88 jz 0x00681C90
            W32(c.eax, 0x458F30u);  // 00681C8A mov dword ptr [eax], 0x458F30
        }
        c.eax = R32(c.esp + 0x10u);  // 00681C90 mov eax, [esp+0x10]
        if (c.eax != 0) {  // 00681C96 jz 0x00681C9E
            W32(c.eax, 0x0u);  // 00681C98 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 00681C9E mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_006815C8;  // 00681CA4 jz 0x006815C8
        W32(c.eax, 0x458EC0u);  // 00681CAA mov dword ptr [eax], 0x458EC0
        return Ret(c);  // 00681CB0 ret
    }
    if (c.eax == 0x30248704u) goto loc_006814F8;  // 00681CB6 jz 0x006814F8
    zf = c.eax == 0x31AAF853u;  // 00681CBC cmp eax, 0x31AAF853
    goto loc_00681B3D;  // 00681CC1 jmp 0x00681B3D
loc_00681CC6:
    if (c.eax > 0x64D387A6u) goto loc_00681FDA;  // 00681CCB jnbe 0x00681FDA
    if (c.eax == 0x64D387A6u) goto loc_00682C05;  // 00681CD1 jz 0x00682C05
    if (c.eax > 0x4C9E9556u) goto loc_00681E5F;  // 00681CDC jnbe 0x00681E5F
    if (c.eax == 0x4C9E9556u) goto loc_00681B43;  // 00681CE2 jz 0x00681B43
    if (c.eax > 0x41A569D7u) goto loc_00681DCE;  // 00681CED jnbe 0x00681DCE
    if (c.eax == 0x41A569D7u) goto loc_006815CB;  // 00681CF3 jz 0x006815CB
    if (c.eax <= 0x380A75C4u) {  // 00681CFE jnbe 0x00681D53
        if (c.eax == 0x380A75C4u) goto loc_00681590;  // 00681D00 jz 0x00681590
        if (c.eax <= 0x34314719u) {  // 00681D0B jnbe 0x00681D33
            if (c.eax == 0x34314719u) goto loc_00681743;  // 00681D0D jz 0x00681743
            if (c.eax == 0x32292CF8u) goto loc_00681590;  // 00681D18 jz 0x00681590
            if (c.eax == 0x33197128u) goto loc_00682C05;  // 00681D23 jz 0x00682C05
            zf = c.eax == 0x33A4EA6Cu;  // 00681D29 cmp eax, 0x33A4EA6C
            goto loc_0068158E;  // 00681D2E jmp 0x0068158E
        }
        if (c.eax == 0x358AD77Bu) goto loc_00681801;  // 00681D38 jz 0x00681801
        if (c.eax == 0x35EE66AFu) goto loc_006815CB;  // 00681D43 jz 0x006815CB
        zf = c.eax == 0x35F3ABC6u;  // 00681D49 cmp eax, 0x35F3ABC6
        goto loc_00682BFF;  // 00681D4E jmp 0x00682BFF
    }
    if (c.eax > 0x3D130364u) goto loc_00681DB9;  // 00681D58 jnbe 0x00681DB9
    if (c.eax == 0x3D130364u) goto loc_006814F8;  // 00681D5A jz 0x006814F8
    if (c.eax == 0x384AD510u) goto loc_00681D7C;  // 00681D65 jz 0x00681D7C
    if (c.eax == 0x3873520Au) goto loc_006815CB;  // 00681D6C jz 0x006815CB
    zf = c.eax == 0x3BFCF651u;  // 00681D72 cmp eax, 0x3BFCF651
    goto loc_00682BFF;  // 00681D77 jmp 0x00682BFF
loc_00681D7C:
    c.eax = R32(c.esp + 0x8u);  // 00681D7C mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00681D82 jz 0x00681D8A
        W32(c.eax, 0x0u);  // 00681D84 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00681D8A mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00681D90 jz 0x00681D98
        W32(c.eax, 0x458F30u);  // 00681D92 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00681D98 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00681D9E jz 0x00681DA6
        W32(c.eax, 0x0u);  // 00681DA0 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00681DA6 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006815C8;  // 00681DAC jz 0x006815C8
    W32(c.eax, 0x458EC0u);  // 00681DB2 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00681DB8 ret
loc_00681DB9:
    if (c.eax == 0x3DBA7DEAu) goto loc_006815CB;  // 00681DBE jz 0x006815CB
    zf = c.eax == 0x3FD9BE84u;  // 00681DC4 cmp eax, 0x3FD9BE84
    goto loc_006817FB;  // 00681DC9 jmp 0x006817FB
loc_00681DCE:
    if (c.eax <= 0x484FD687u) {  // 00681DD3 jnbe 0x00681E1D
        if (c.eax == 0x484FD687u) goto loc_00681590;  // 00681DD5 jz 0x00681590
        if (c.eax <= 0x460BF109u) {  // 00681DE0 jnbe 0x00681E08
            if (c.eax == 0x460BF109u) goto loc_00681590;  // 00681DE2 jz 0x00681590
            if (c.eax == 0x41A849D7u) goto loc_00682C05;  // 00681DED jz 0x00682C05
            if (c.eax == 0x4225D5C5u) goto loc_00681B43;  // 00681DF8 jz 0x00681B43
            zf = c.eax == 0x42F377F3u;  // 00681DFE cmp eax, 0x42F377F3
            goto loc_006817FB;  // 00681E03 jmp 0x006817FB
        }
        if (c.eax == 0x46861906u) goto loc_00682C05;  // 00681E0D jz 0x00682C05
        zf = c.eax == 0x474F5086u;  // 00681E13 cmp eax, 0x474F5086
        goto loc_00681610;  // 00681E18 jmp 0x00681610
    }
    if (c.eax <= 0x4C202FDEu) {  // 00681E22 jnbe 0x00681E4A
        if (c.eax == 0x4C202FDEu) goto loc_00681743;  // 00681E24 jz 0x00681743
        if (c.eax == 0x4A3B5A6Cu) goto loc_00681590;  // 00681E2F jz 0x00681590
        if (c.eax == 0x4AF51227u) goto loc_00681590;  // 00681E3A jz 0x00681590
        zf = c.eax == 0x4B1FAFE5u;  // 00681E40 cmp eax, 0x4B1FAFE5
        goto loc_0068158E;  // 00681E45 jmp 0x0068158E
    }
    if (c.eax == 0x4C5A47B9u) goto loc_00681590;  // 00681E4F jz 0x00681590
    zf = c.eax == 0x4C7E3571u;  // 00681E55 cmp eax, 0x4C7E3571
    goto loc_0068158E;  // 00681E5A jmp 0x0068158E
loc_00681E5F:
    if (c.eax > 0x599FDCF6u) goto loc_00681F49;  // 00681E64 jnbe 0x00681F49
    if (c.eax == 0x599FDCF6u) goto loc_00681590;  // 00681E6A jz 0x00681590
    if (c.eax > 0x54E90118u) goto loc_00681F07;  // 00681E75 jnbe 0x00681F07
    if (c.eax == 0x54E90118u) goto loc_00681590;  // 00681E7B jz 0x00681590
    if (c.eax <= 0x4F7C0A56u) {  // 00681E86 jnbe 0x00681EAE
        if (c.eax == 0x4F7C0A56u) goto loc_006823B3;  // 00681E88 jz 0x006823B3
        if (c.eax == 0x4CED49F6u) goto loc_006816C7;  // 00681E93 jz 0x006816C7
        if (c.eax == 0x4D917BA7u) goto loc_00681590;  // 00681E9E jz 0x00681590
        zf = c.eax == 0x4DE32B74u;  // 00681EA4 cmp eax, 0x4DE32B74
        goto loc_006817FB;  // 00681EA9 jmp 0x006817FB
    }
    if (c.eax == 0x512D9463u) goto loc_00681ECA;  // 00681EB3 jz 0x00681ECA
    if (c.eax == 0x515816FAu) goto loc_006815CB;  // 00681EBA jz 0x006815CB
    zf = c.eax == 0x521B4BF0u;  // 00681EC0 cmp eax, 0x521B4BF0
    goto loc_0068158E;  // 00681EC5 jmp 0x0068158E
loc_00681ECA:
    c.eax = R32(c.esp + 0x8u);  // 00681ECA mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00681ED0 jz 0x00681ED8
        W32(c.eax, 0x0u);  // 00681ED2 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00681ED8 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00681EDE jz 0x00681EE6
        W32(c.eax, 0x45E1B0u);  // 00681EE0 mov dword ptr [eax], 0x45E1B0
    }
    c.eax = R32(c.esp + 0x10u);  // 00681EE6 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00681EEC jz 0x00681EF4
        W32(c.eax, 0x0u);  // 00681EEE mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00681EF4 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006815C8;  // 00681EFA jz 0x006815C8
    W32(c.eax, 0x45E330u);  // 00681F00 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 00681F06 ret
loc_00681F07:
    if (c.eax <= 0x55576ED6u) {  // 00681F0C jnbe 0x00681F34
        if (c.eax == 0x55576ED6u) goto loc_00682C05;  // 00681F0E jz 0x00682C05
        if (c.eax == 0x552CFCABu) goto loc_00681743;  // 00681F19 jz 0x00681743
        if (c.eax == 0x5553515Du) goto loc_00681B43;  // 00681F24 jz 0x00681B43
        zf = c.eax == 0x555635D6u;  // 00681F2A cmp eax, 0x555635D6
        goto loc_00682BFF;  // 00681F2F jmp 0x00682BFF
    }
    if (c.eax == 0x56AED3DAu) goto loc_00681590;  // 00681F39 jz 0x00681590
    zf = c.eax == 0x58489939u;  // 00681F3F cmp eax, 0x58489939
    goto loc_00682BFF;  // 00681F44 jmp 0x00682BFF
loc_00681F49:
    if (c.eax <= 0x602384D4u) {  // 00681F4E jnbe 0x00681F98
        if (c.eax == 0x602384D4u) goto loc_00681743;  // 00681F50 jz 0x00681743
        if (c.eax <= 0x5E241A2Au) {  // 00681F5B jnbe 0x00681F83
            if (c.eax == 0x5E241A2Au) goto loc_006816C7;  // 00681F5D jz 0x006816C7
            if (c.eax == 0x59CB9DD1u) goto loc_00681801;  // 00681F68 jz 0x00681801
            if (c.eax == 0x5CD3D8B8u) goto loc_00681590;  // 00681F73 jz 0x00681590
            zf = c.eax == 0x5E1A2A0Cu;  // 00681F79 cmp eax, 0x5E1A2A0C
            goto loc_0068158E;  // 00681F7E jmp 0x0068158E
        }
        if (c.eax == 0x5F01D656u) goto loc_00681590;  // 00681F88 jz 0x00681590
        zf = c.eax == 0x60046515u;  // 00681F8E cmp eax, 0x60046515
        goto loc_0068158E;  // 00681F93 jmp 0x0068158E
    }
    if (c.eax <= 0x62271501u) {  // 00681F9D jnbe 0x00681FC5
        if (c.eax == 0x62271501u) goto loc_00681590;  // 00681F9F jz 0x00681590
        if (c.eax == 0x6067ECE3u) goto loc_00681590;  // 00681FAA jz 0x00681590
        if (c.eax == 0x60A41C54u) goto loc_00681590;  // 00681FB5 jz 0x00681590
        zf = c.eax == 0x60D7DF22u;  // 00681FBB cmp eax, 0x60D7DF22
        goto loc_0068158E;  // 00681FC0 jmp 0x0068158E
    }
    if (c.eax == 0x629AFC27u) goto loc_00681590;  // 00681FCA jz 0x00681590
    zf = c.eax == 0x644536D0u;  // 00681FD0 cmp eax, 0x644536D0
    goto loc_0068158E;  // 00681FD5 jmp 0x0068158E
loc_00681FDA:
    if (c.eax <= 0x75F8CAEAu) {  // 00681FDF jnbe 0x00682162
        if (c.eax == 0x75F8CAEAu) goto loc_00682C05;  // 00681FE5 jz 0x00682C05
        if (c.eax <= 0x6DCB7C56u) {  // 00681FF0 jnbe 0x006820D1
            if (c.eax == 0x6DCB7C56u) goto loc_00681612;  // 00681FF6 jz 0x00681612
            if (c.eax <= 0x6937C3B9u) {  // 00682001 jnbe 0x00682056
                if (c.eax == 0x6937C3B9u) goto loc_006815CB;  // 00682003 jz 0x006815CB
                if (c.eax <= 0x66A44409u) {  // 0068200E jnbe 0x00682036
                    if (c.eax == 0x66A44409u) goto loc_006814F8;  // 00682010 jz 0x006814F8
                    if (c.eax == 0x65637EE2u) goto loc_006826BC;  // 0068201B jz 0x006826BC
                    if (c.eax == 0x6671D055u) goto loc_00681B43;  // 00682026 jz 0x00681B43
                    zf = c.eax == 0x66973BEEu;  // 0068202C cmp eax, 0x66973BEE
                    goto loc_006814F2;  // 00682031 jmp 0x006814F2
                }
                if (c.eax == 0x66DB43F0u) goto loc_006815CB;  // 0068203B jz 0x006815CB
                if (c.eax == 0x677E856Bu) goto loc_00681ECA;  // 00682046 jz 0x00681ECA
                zf = c.eax == 0x682EA6E9u;  // 0068204C cmp eax, 0x682EA6E9
                goto loc_006814F2;  // 00682051 jmp 0x006814F2
            }
            if (c.eax <= 0x6C663F49u) {  // 0068205B jnbe 0x006820BC
                if (c.eax == 0x6C663F49u) goto loc_006815CB;  // 0068205D jz 0x006815CB
                if (c.eax == 0x6A80EC39u) goto loc_006815CB;  // 00682068 jz 0x006815CB
                if (c.eax != 0x6BD99ABBu) {  // 00682073 jz 0x0068207F
                    zf = c.eax == 0x6C663E5Fu;  // 00682075 cmp eax, 0x6C663E5F
                    goto loc_006815C9;  // 0068207A jmp 0x006815C9
                }
                c.eax = R32(c.esp + 0x8u);  // 0068207F mov eax, [esp+0x08]
                if (c.eax != 0) {  // 00682085 jz 0x0068208D
                    W32(c.eax, 0x0u);  // 00682087 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 0068208D mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 00682093 jz 0x0068209B
                    W32(c.eax, 0x458F30u);  // 00682095 mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 0068209B mov eax, [esp+0x10]
                if (c.eax != 0) {  // 006820A1 jz 0x006820A9
                    W32(c.eax, 0x0u);  // 006820A3 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 006820A9 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_006815C8;  // 006820AF jz 0x006815C8
                W32(c.eax, 0x458EC0u);  // 006820B5 mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 006820BB ret
            }
            if (c.eax == 0x6CFAD87Au) goto loc_00682C05;  // 006820C1 jz 0x00682C05
            zf = c.eax == 0x6D482943u;  // 006820C7 cmp eax, 0x6D482943
            goto loc_00682BFF;  // 006820CC jmp 0x00682BFF
        }
        if (c.eax <= 0x7212D513u) {  // 006820D6 jnbe 0x00682120
            if (c.eax == 0x7212D513u) goto loc_00681590;  // 006820D8 jz 0x00681590
            if (c.eax <= 0x6FF72745u) {  // 006820E3 jnbe 0x0068210B
                if (c.eax == 0x6FF72745u) goto loc_00682205;  // 006820E5 jz 0x00682205
                if (c.eax == 0x6E62EEDDu) goto loc_006815CB;  // 006820F0 jz 0x006815CB
                if (c.eax == 0x6E688ECDu) goto loc_00681B43;  // 006820FB jz 0x00681B43
                zf = c.eax == 0x6F631B0Eu;  // 00682101 cmp eax, 0x6F631B0E
                goto loc_006817FB;  // 00682106 jmp 0x006817FB
            }
            if (c.eax == 0x70C2E5BBu) goto loc_00681590;  // 00682110 jz 0x00681590
            zf = c.eax == 0x7212D405u;  // 00682116 cmp eax, 0x7212D405
            goto loc_0068158E;  // 0068211B jmp 0x0068158E
        }
        if (c.eax <= 0x75545F54u) {  // 00682125 jnbe 0x0068214D
            if (c.eax == 0x75545F54u) goto loc_00682C05;  // 00682127 jz 0x00682C05
            if (c.eax == 0x72E59FFDu) goto loc_00681801;  // 00682132 jz 0x00681801
            if (c.eax == 0x73623F0Du) goto loc_00681590;  // 0068213D jz 0x00681590
            zf = c.eax == 0x747CDE6Cu;  // 00682143 cmp eax, 0x747CDE6C
            goto loc_0068158E;  // 00682148 jmp 0x0068158E
        }
        if (c.eax == 0x7599373Du) goto loc_00681590;  // 00682152 jz 0x00681590
        zf = c.eax == 0x75C85F71u;  // 00682158 cmp eax, 0x75C85F71
        goto loc_0068173D;  // 0068215D jmp 0x0068173D
    }
    if (c.eax > 0x7B1E85BAu) goto loc_00682242;  // 00682167 jnbe 0x00682242
    if (c.eax == 0x7B1E85BAu) goto loc_00681590;  // 0068216D jz 0x00681590
    if (c.eax <= 0x77F1E6FAu) {  // 00682178 jnbe 0x006821C2
        if (c.eax == 0x77F1E6FAu) goto loc_00681590;  // 0068217A jz 0x00681590
        if (c.eax <= 0x77123D19u) {  // 00682185 jnbe 0x006821AD
            if (c.eax == 0x77123D19u) goto loc_00681590;  // 00682187 jz 0x00681590
            if (c.eax == 0x764918AEu) goto loc_00681801;  // 00682192 jz 0x00681801
            if (c.eax == 0x766FE577u) goto loc_006815CB;  // 0068219D jz 0x006815CB
            zf = c.eax == 0x77123C0Fu;  // 006821A3 cmp eax, 0x77123C0F
            goto loc_0068158E;  // 006821A8 jmp 0x0068158E
        }
        if (c.eax == 0x77749BE9u) goto loc_00681590;  // 006821B2 jz 0x00681590
        zf = c.eax == 0x7790B9A1u;  // 006821B8 cmp eax, 0x7790B9A1
        goto loc_0068158E;  // 006821BD jmp 0x0068158E
    }
    if (c.eax <= 0x7A6BF1DDu) {  // 006821C7 jnbe 0x006821EF
        if (c.eax == 0x7A6BF1DDu) goto loc_00682C05;  // 006821C9 jz 0x00682C05
        if (c.eax == 0x78063481u) goto loc_00681590;  // 006821D4 jz 0x00681590
        if (c.eax == 0x788065EBu) goto loc_00681743;  // 006821DF jz 0x00681743
        zf = c.eax == 0x7954A99Eu;  // 006821E5 cmp eax, 0x7954A99E
        goto loc_0068158E;  // 006821EA jmp 0x0068158E
    }
    if (c.eax == 0x7AB1FDF4u) goto loc_00681590;  // 006821F4 jz 0x00681590
    zf = c.eax == 0x7AEB941Au;  // 006821FA cmp eax, 0x7AEB941A
loc_006821FF:
    if (!zf) goto loc_006815C8;  // 006821FF jnz 0x006815C8
loc_00682205:
    c.eax = R32(c.esp + 0x8u);  // 00682205 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0068220B jz 0x00682213
        W32(c.eax, 0x0u);  // 0068220D mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00682213 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00682219 jz 0x00682221
        W32(c.eax, 0x458E40u);  // 0068221B mov dword ptr [eax], 0x458E40
    }
    c.eax = R32(c.esp + 0x10u);  // 00682221 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00682227 jz 0x0068222F
        W32(c.eax, 0x0u);  // 00682229 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0068222F mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006815C8;  // 00682235 jz 0x006815C8
    W32(c.eax, 0x458F20u);  // 0068223B mov dword ptr [eax], 0x458F20
    return Ret(c);  // 00682241 ret
loc_00682242:
    if (c.eax <= 0x7FA1FC35u) {  // 00682247 jnbe 0x00682291
        if (c.eax == 0x7FA1FC35u) goto loc_00681590;  // 00682249 jz 0x00681590
        if (c.eax <= 0x7C52AC8Eu) {  // 00682254 jnbe 0x0068227C
            if (c.eax == 0x7C52AC8Eu) goto loc_00682C05;  // 00682256 jz 0x00682C05
            if (c.eax == 0x7B6F1CB4u) goto loc_00681743;  // 00682261 jz 0x00681743
            if (c.eax == 0x7B74EA2Fu) goto loc_00681590;  // 0068226C jz 0x00681590
            zf = c.eax == 0x7BC62F6Eu;  // 00682272 cmp eax, 0x7BC62F6E
            goto loc_006817FB;  // 00682277 jmp 0x006817FB
        }
        if (c.eax == 0x7D9F2C49u) goto loc_00681B43;  // 00682281 jz 0x00681B43
        zf = c.eax == 0x7F3C9F90u;  // 00682287 cmp eax, 0x7F3C9F90
        goto loc_0068158E;  // 0068228C jmp 0x0068158E
    }
    if (c.eax <= 0x80658B23u) {  // 00682296 jnbe 0x006822BE
        if (c.eax == 0x80658B23u) goto loc_00681590;  // 00682298 jz 0x00681590
        if (c.eax == 0x8007A3D3u) goto loc_00682C05;  // 006822A3 jz 0x00682C05
        if (c.eax == 0x8035694Du) goto loc_00682C05;  // 006822AE jz 0x00682C05
        zf = c.eax == 0x8064B64Fu;  // 006822B4 cmp eax, 0x8064B64F
        goto loc_00682BFF;  // 006822B9 jmp 0x00682BFF
    }
    if (c.eax == 0x807116C4u) goto loc_006815CB;  // 006822C3 jz 0x006815CB
    zf = c.eax == 0x80BDB846u;  // 006822C9 cmp eax, 0x80BDB846
    goto loc_0068173D;  // 006822CE jmp 0x0068173D
loc_006822D3:
    if (c.eax > 0xBB86CAB1u) goto loc_006828F6;  // 006822D8 jnbe 0x006828F6
    if (c.eax == 0xBB86CAB1u) goto loc_00681590;  // 006822DE jz 0x00681590
    if (c.eax > 0x9F19950Cu) goto loc_006825FD;  // 006822E9 jnbe 0x006825FD
    if (c.eax == 0x9F19950Cu) goto loc_00682C05;  // 006822EF jz 0x00682C05
    if (c.eax > 0x916AA46Cu) goto loc_00682481;  // 006822FA jnbe 0x00682481
    if (c.eax == 0x916AA46Cu) goto loc_00681590;  // 00682300 jz 0x00681590
    if (c.eax > 0x85644AAAu) goto loc_006823F0;  // 0068230B jnbe 0x006823F0
    if (c.eax == 0x85644AAAu) goto loc_006823B3;  // 00682311 jz 0x006823B3
    if (c.eax <= 0x81F1FDCBu) {  // 0068231C jnbe 0x00682371
        if (c.eax == 0x81F1FDCBu) goto loc_00681801;  // 0068231E jz 0x00681801
        if (c.eax <= 0x8135A338u) {  // 00682329 jnbe 0x00682351
            if (c.eax == 0x8135A338u) goto loc_00681590;  // 0068232B jz 0x00681590
            if (c.eax == 0x81047339u) goto loc_00682C05;  // 00682336 jz 0x00682C05
            if (c.eax == 0x8109A0A9u) goto loc_00681590;  // 00682341 jz 0x00681590
            zf = c.eax == 0x810BB259u;  // 00682347 cmp eax, 0x810BB259
            goto loc_0068158E;  // 0068234C jmp 0x0068158E
        }
        if (c.eax == 0x8166D37Cu) goto loc_006815CB;  // 00682356 jz 0x006815CB
        if (c.eax == 0x8177124Fu) goto loc_00681590;  // 00682361 jz 0x00681590
        zf = c.eax == 0x81EA0DD3u;  // 00682367 cmp eax, 0x81EA0DD3
        goto loc_00682BFF;  // 0068236C jmp 0x00682BFF
    }
    if (c.eax <= 0x846E35F4u) {  // 00682376 jnbe 0x0068239E
        if (c.eax == 0x846E35F4u) goto loc_00681590;  // 00682378 jz 0x00681590
        if (c.eax == 0x83048760u) goto loc_00682C05;  // 00682383 jz 0x00682C05
        if (c.eax == 0x838D6A89u) goto loc_006815CB;  // 0068238E jz 0x006815CB
        zf = c.eax == 0x83CCAF2Au;  // 00682394 cmp eax, 0x83CCAF2A
        goto loc_0068173D;  // 00682399 jmp 0x0068173D
    }
    if (c.eax == 0x846E4EEAu) goto loc_00682205;  // 006823A3 jz 0x00682205
    zf = c.eax == 0x8473DD9Du;  // 006823A9 cmp eax, 0x8473DD9D
    goto loc_0068158E;  // 006823AE jmp 0x0068158E
loc_006823B3:
    c.eax = R32(c.esp + 0x8u);  // 006823B3 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006823B9 jz 0x006823C1
        W32(c.eax, 0x0u);  // 006823BB mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 006823C1 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006823C7 jz 0x006823CF
        W32(c.eax, 0x45D030u);  // 006823C9 mov dword ptr [eax], 0x45D030
    }
    c.eax = R32(c.esp + 0x10u);  // 006823CF mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006823D5 jz 0x006823DD
        W32(c.eax, 0x0u);  // 006823D7 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 006823DD mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006815C8;  // 006823E3 jz 0x006815C8
    W32(c.eax, 0x45E330u);  // 006823E9 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 006823EF ret
loc_006823F0:
    if (c.eax <= 0x8BBE4822u) {  // 006823F5 jnbe 0x0068243F
        if (c.eax == 0x8BBE4822u) goto loc_00681590;  // 006823F7 jz 0x00681590
        if (c.eax <= 0x8903EF3Cu) {  // 00682402 jnbe 0x0068242A
            if (c.eax == 0x8903EF3Cu) goto loc_00681743;  // 00682404 jz 0x00681743
            if (c.eax == 0x872C50BFu) goto loc_00681590;  // 0068240F jz 0x00681590
            if (c.eax == 0x88260B0Du) goto loc_00681743;  // 0068241A jz 0x00681743
            zf = c.eax == 0x88C31FB5u;  // 00682420 cmp eax, 0x88C31FB5
            goto loc_0068158E;  // 00682425 jmp 0x0068158E
        }
        if (c.eax == 0x8969D6D6u) goto loc_006816C7;  // 0068242F jz 0x006816C7
        zf = c.eax == 0x8B05303Fu;  // 00682435 cmp eax, 0x8B05303F
        goto loc_006821FF;  // 0068243A jmp 0x006821FF
    }
    if (c.eax <= 0x8EF2AD7Cu) {  // 00682444 jnbe 0x0068246C
        if (c.eax == 0x8EF2AD7Cu) goto loc_00681590;  // 00682446 jz 0x00681590
        if (c.eax == 0x8BBF13FEu) goto loc_00681590;  // 00682451 jz 0x00681590
        if (c.eax == 0x8C05EF86u) goto loc_00681590;  // 0068245C jz 0x00681590
        zf = c.eax == 0x8CB5047Au;  // 00682462 cmp eax, 0x8CB5047A
        goto loc_006817FB;  // 00682467 jmp 0x006817FB
    }
    if (c.eax == 0x900ED884u) goto loc_00681590;  // 00682471 jz 0x00681590
    zf = c.eax == 0x90E6CDC7u;  // 00682477 cmp eax, 0x90E6CDC7
    goto loc_00681B3D;  // 0068247C jmp 0x00681B3D
loc_00682481:
    if (c.eax <= 0x99CB8902u) {  // 00682486 jnbe 0x0068252E
        if (c.eax == 0x99CB8902u) goto loc_00681590;  // 0068248C jz 0x00681590
        if (c.eax <= 0x96F9883Fu) {  // 00682497 jnbe 0x006824EC
            if (c.eax == 0x96F9883Fu) goto loc_00681590;  // 00682499 jz 0x00681590
            if (c.eax <= 0x93C3CF6Cu) {  // 006824A4 jnbe 0x006824CC
                if (c.eax == 0x93C3CF6Cu) goto loc_00681590;  // 006824A6 jz 0x00681590
                if (c.eax == 0x93348A05u) goto loc_006814F8;  // 006824B1 jz 0x006814F8
                if (c.eax == 0x93572AC3u) goto loc_00682C05;  // 006824BC jz 0x00682C05
                zf = c.eax == 0x93655872u;  // 006824C2 cmp eax, 0x93655872
                goto loc_006815C9;  // 006824C7 jmp 0x006815C9
            }
            if (c.eax == 0x94CE2DCBu) goto loc_00681590;  // 006824D1 jz 0x00681590
            if (c.eax == 0x95B9EDC3u) goto loc_00681590;  // 006824DC jz 0x00681590
            zf = c.eax == 0x95EC6A8Du;  // 006824E2 cmp eax, 0x95EC6A8D
            goto loc_0068158E;  // 006824E7 jmp 0x0068158E
        }
        if (c.eax <= 0x98B54D9Fu) {  // 006824F1 jnbe 0x00682519
            if (c.eax == 0x98B54D9Fu) goto loc_006815CB;  // 006824F3 jz 0x006815CB
            if (c.eax == 0x976440C4u) goto loc_00682C05;  // 006824FE jz 0x00682C05
            if (c.eax == 0x97C730FDu) goto loc_00681801;  // 00682509 jz 0x00681801
            zf = c.eax == 0x97C82B3Du;  // 0068250F cmp eax, 0x97C82B3D
            goto loc_0068158E;  // 00682514 jmp 0x0068158E
        }
        if (c.eax == 0x98D8D171u) goto loc_00681743;  // 0068251E jz 0x00681743
        zf = c.eax == 0x99CA82D7u;  // 00682524 cmp eax, 0x99CA82D7
        goto loc_00682BFF;  // 00682529 jmp 0x00682BFF
    }
    if (c.eax <= 0x9C0E3C3Du) {  // 00682533 jnbe 0x0068257D
        if (c.eax == 0x9C0E3C3Du) goto loc_00681590;  // 00682535 jz 0x00681590
        if (c.eax <= 0x9A7145F5u) {  // 00682540 jnbe 0x00682568
            if (c.eax == 0x9A7145F5u) goto loc_006814F8;  // 00682542 jz 0x006814F8
            if (c.eax == 0x99CCF0CCu) goto loc_00681590;  // 0068254D jz 0x00681590
            if (c.eax == 0x9A44DF1Eu) goto loc_006815CB;  // 00682558 jz 0x006815CB
            zf = c.eax == 0x9A652FCDu;  // 0068255E cmp eax, 0x9A652FCD
            goto loc_0068158E;  // 00682563 jmp 0x0068158E
        }
        if (c.eax == 0x9AEC9C1Au) goto loc_00681590;  // 0068256D jz 0x00681590
        zf = c.eax == 0x9AF3E4C4u;  // 00682573 cmp eax, 0x9AF3E4C4
        goto loc_006814F2;  // 00682578 jmp 0x006814F2
    }
    if (c.eax <= 0x9E8B61C4u) {  // 00682582 jnbe 0x006825AA
        if (c.eax == 0x9E8B61C4u) goto loc_00682C05;  // 00682584 jz 0x00682C05
        if (c.eax == 0x9C1519ACu) goto loc_00682C05;  // 0068258F jz 0x00682C05
        if (c.eax == 0x9CAD0B77u) goto loc_00681590;  // 0068259A jz 0x00681590
        zf = c.eax == 0x9DC74345u;  // 006825A0 cmp eax, 0x9DC74345
        goto loc_006814F2;  // 006825A5 jmp 0x006814F2
    }
    if (c.eax == 0x9ECCE58Au) goto loc_006816C7;  // 006825AF jz 0x006816C7
    if (c.eax != 0x9EF08B23u) goto loc_006815C8;  // 006825BA jnz 0x006815C8
    c.eax = R32(c.esp + 0x8u);  // 006825C0 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006825C6 jz 0x006825CE
        W32(c.eax, 0x0u);  // 006825C8 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 006825CE mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006825D4 jz 0x006825DC
        W32(c.eax, 0x45E1B0u);  // 006825D6 mov dword ptr [eax], 0x45E1B0
    }
    c.eax = R32(c.esp + 0x10u);  // 006825DC mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006825E2 jz 0x006825EA
        W32(c.eax, 0x0u);  // 006825E4 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 006825EA mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006815C8;  // 006825F0 jz 0x006815C8
    W32(c.eax, 0x45E330u);  // 006825F6 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 006825FC ret
loc_006825FD:
    if (c.eax > 0xAEE61F94u) goto loc_006827C3;  // 00682602 jnbe 0x006827C3
    if (c.eax == 0xAEE61F94u) goto loc_00682C05;  // 00682608 jz 0x00682C05
    if (c.eax > 0xA7AD4A18u) goto loc_006826F9;  // 00682613 jnbe 0x006826F9
    if (c.eax == 0xA7AD4A18u) goto loc_00681590;  // 00682619 jz 0x00681590
    if (c.eax <= 0xA264FBF5u) {  // 00682624 jnbe 0x00682679
        if (c.eax == 0xA264FBF5u) goto loc_00682C05;  // 00682626 jz 0x00682C05
        if (c.eax <= 0xA171373Fu) {  // 00682631 jnbe 0x00682659
            if (c.eax == 0xA171373Fu) goto loc_006815CB;  // 00682633 jz 0x006815CB
            if (c.eax == 0xA027AABFu) goto loc_00681590;  // 0068263E jz 0x00681590
            if (c.eax == 0xA066A2F6u) goto loc_00682C05;  // 00682649 jz 0x00682C05
            zf = c.eax == 0xA0A79061u;  // 0068264F cmp eax, 0xA0A79061
            goto loc_0068158E;  // 00682654 jmp 0x0068158E
        }
        if (c.eax == 0xA1763CC1u) goto loc_00682C05;  // 0068265E jz 0x00682C05
        if (c.eax == 0xA1930943u) goto loc_00681590;  // 00682669 jz 0x00681590
        zf = c.eax == 0xA22FA6BAu;  // 0068266F cmp eax, 0xA22FA6BA
        goto loc_006815C9;  // 00682674 jmp 0x006815C9
    }
    if (c.eax <= 0xA3B8E90Eu) {  // 0068267E jnbe 0x006826A6
        if (c.eax == 0xA3B8E90Eu) goto loc_006815CB;  // 00682680 jz 0x006815CB
        if (c.eax == 0xA287DC52u) goto loc_00681743;  // 0068268B jz 0x00681743
        if (c.eax == 0xA31C116Eu) goto loc_00681590;  // 00682696 jz 0x00681590
        zf = c.eax == 0xA33A251Du;  // 0068269C cmp eax, 0xA33A251D
        goto loc_00681610;  // 006826A1 jmp 0x00681610
    }
    if (c.eax == 0xA3D681E3u) goto loc_00682C05;  // 006826AB jz 0x00682C05
    zf = c.eax == 0xA78B2C24u;  // 006826B1 cmp eax, 0xA78B2C24
loc_006826B6:
    if (!zf) goto loc_006815C8;  // 006826B6 jnz 0x006815C8
loc_006826BC:
    c.eax = R32(c.esp + 0x8u);  // 006826BC mov eax, [esp+0x08]
    if (c.eax != 0) {  // 006826C2 jz 0x006826CA
        W32(c.eax, 0x0u);  // 006826C4 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 006826CA mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 006826D0 jz 0x006826D8
        W32(c.eax, 0x458F30u);  // 006826D2 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 006826D8 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 006826DE jz 0x006826E6
        W32(c.eax, 0x0u);  // 006826E0 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 006826E6 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006815C8;  // 006826EC jz 0x006815C8
    W32(c.eax, 0x458EC0u);  // 006826F2 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 006826F8 ret
loc_006826F9:
    if (c.eax <= 0xAC835695u) {  // 006826FE jnbe 0x00682748
        if (c.eax == 0xAC835695u) goto loc_00681743;  // 00682700 jz 0x00681743
        if (c.eax <= 0xAA3CDDDEu) {  // 0068270B jnbe 0x00682733
            if (c.eax == 0xAA3CDDDEu) goto loc_00681743;  // 0068270D jz 0x00681743
            if (c.eax == 0xA8CD6CB7u) goto loc_00681590;  // 00682718 jz 0x00681590
            if (c.eax == 0xA8CE4655u) goto loc_00681590;  // 00682723 jz 0x00681590
            zf = c.eax == 0xAA35A0B5u;  // 00682729 cmp eax, 0xAA35A0B5
            goto loc_0068158E;  // 0068272E jmp 0x0068158E
        }
        if (c.eax == 0xAA7E54B7u) goto loc_00681590;  // 00682738 jz 0x00681590
        zf = c.eax == 0xABC1DF0Au;  // 0068273E cmp eax, 0xABC1DF0A
        goto loc_0068158E;  // 00682743 jmp 0x0068158E
    }
    if (c.eax <= 0xAEAE4E0Bu) {  // 0068274D jnbe 0x006827AE
        if (c.eax != 0xAEAE4E0Bu) {  // 0068274F jz 0x00682771
            if (c.eax == 0xAC91E5FBu) goto loc_00681590;  // 00682756 jz 0x00681590
            if (c.eax == 0xAD6D6FD5u) goto loc_00681590;  // 00682761 jz 0x00681590
            zf = c.eax == 0xAD8F34A0u;  // 00682767 cmp eax, 0xAD8F34A0
            goto loc_0068158E;  // 0068276C jmp 0x0068158E
        }
        c.eax = R32(c.esp + 0x8u);  // 00682771 mov eax, [esp+0x08]
        if (c.eax != 0) {  // 00682777 jz 0x0068277F
            W32(c.eax, 0x0u);  // 00682779 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 0068277F mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 00682785 jz 0x0068278D
            W32(c.eax, 0x45E2D0u);  // 00682787 mov dword ptr [eax], 0x45E2D0
        }
        c.eax = R32(c.esp + 0x10u);  // 0068278D mov eax, [esp+0x10]
        if (c.eax != 0) {  // 00682793 jz 0x0068279B
            W32(c.eax, 0x0u);  // 00682795 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 0068279B mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_006815C8;  // 006827A1 jz 0x006815C8
        W32(c.eax, 0x45E330u);  // 006827A7 mov dword ptr [eax], 0x45E330
        return Ret(c);  // 006827AD ret
    }
    if (c.eax == 0xAEB1527Du) goto loc_006814F8;  // 006827B3 jz 0x006814F8
    zf = c.eax == 0xAEE44119u;  // 006827B9 cmp eax, 0xAEE44119
    goto loc_006826B6;  // 006827BE jmp 0x006826B6
loc_006827C3:
    if (c.eax <= 0xB5EA7CDFu) {  // 006827C8 jnbe 0x00682865
        if (c.eax == 0xB5EA7CDFu) goto loc_00681590;  // 006827CE jz 0x00681590
        if (c.eax <= 0xB217897Fu) {  // 006827D9 jnbe 0x00682823
            if (c.eax == 0xB217897Fu) goto loc_00682205;  // 006827DB jz 0x00682205
            if (c.eax <= 0xB0996BDCu) {  // 006827E6 jnbe 0x0068280E
                if (c.eax == 0xB0996BDCu) goto loc_006816C7;  // 006827E8 jz 0x006816C7
                if (c.eax == 0xAF6FD78Fu) goto loc_00681B43;  // 006827F3 jz 0x00681B43
                if (c.eax == 0xAFF32D79u) goto loc_00682C05;  // 006827FE jz 0x00682C05
                zf = c.eax == 0xAFF9C3B8u;  // 00682804 cmp eax, 0xAFF9C3B8
                goto loc_006815C9;  // 00682809 jmp 0x006815C9
            }
            if (c.eax == 0xB13F0C5Eu) goto loc_00682C05;  // 00682813 jz 0x00682C05
            zf = c.eax == 0xB1812439u;  // 00682819 cmp eax, 0xB1812439
            goto loc_006814F2;  // 0068281E jmp 0x006814F2
        }
        if (c.eax <= 0xB3845CC4u) {  // 00682828 jnbe 0x00682850
            if (c.eax == 0xB3845CC4u) goto loc_006815CB;  // 0068282A jz 0x006815CB
            if (c.eax == 0xB2F8556Fu) goto loc_00681743;  // 00682835 jz 0x00681743
            if (c.eax == 0xB31E91B0u) goto loc_00681590;  // 00682840 jz 0x00681590
            zf = c.eax == 0xB330B301u;  // 00682846 cmp eax, 0xB330B301
            goto loc_0068158E;  // 0068284B jmp 0x0068158E
        }
        if (c.eax == 0xB42C3B83u) goto loc_00681590;  // 00682855 jz 0x00681590
        zf = c.eax == 0xB5B3A1F8u;  // 0068285B cmp eax, 0xB5B3A1F8
        goto loc_0068158E;  // 00682860 jmp 0x0068158E
    }
    if (c.eax <= 0xB8826C68u) {  // 0068286A jnbe 0x006828B4
        if (c.eax == 0xB8826C68u) goto loc_00681590;  // 0068286C jz 0x00681590
        if (c.eax <= 0xB6ABDC5Eu) {  // 00682877 jnbe 0x0068289F
            if (c.eax == 0xB6ABDC5Eu) goto loc_00682C05;  // 00682879 jz 0x00682C05
            if (c.eax == 0xB5EF42C3u) goto loc_00681590;  // 00682884 jz 0x00681590
            if (c.eax == 0xB61A7388u) goto loc_00681590;  // 0068288F jz 0x00681590
            zf = c.eax == 0xB66101F1u;  // 00682895 cmp eax, 0xB66101F1
            goto loc_0068158E;  // 0068289A jmp 0x0068158E
        }
        if (c.eax == 0xB7F3F874u) goto loc_00681801;  // 006828A4 jz 0x00681801
        zf = c.eax == 0xB873524Fu;  // 006828AA cmp eax, 0xB873524F
        goto loc_006815C9;  // 006828AF jmp 0x006815C9
    }
    if (c.eax <= 0xB9766E80u) {  // 006828B9 jnbe 0x006828E1
        if (c.eax == 0xB9766E80u) goto loc_00682205;  // 006828BB jz 0x00682205
        if (c.eax == 0xB89AEC99u) goto loc_006823B3;  // 006828C6 jz 0x006823B3
        if (c.eax == 0xB8E86881u) goto loc_006814F8;  // 006828D1 jz 0x006814F8
        zf = c.eax == 0xB8EAFADDu;  // 006828D7 cmp eax, 0xB8EAFADD
        goto loc_00682BFF;  // 006828DC jmp 0x00682BFF
    }
    if (c.eax == 0xBAD1EF6Du) goto loc_00681801;  // 006828E6 jz 0x00681801
    zf = c.eax == 0xBB50E708u;  // 006828EC cmp eax, 0xBB50E708
    goto loc_006817FB;  // 006828F1 jmp 0x006817FB
loc_006828F6:
    if (c.eax > 0xDCE273FBu) goto loc_00682C80;  // 006828FB jnbe 0x00682C80
    if (c.eax == 0xDCE273FBu) goto loc_00681801;  // 00682901 jz 0x00681801
    if (c.eax <= 0xCBA2ABE2u) {  // 0068290C jnbe 0x00682B12
        if (c.eax != 0xCBA2ABE2u) {  // 00682912 jz 0x00682AD5
            if (c.eax <= 0xC3F4BDFCu) {  // 0068291D jnbe 0x006829C5
                if (c.eax == 0xC3F4BDFCu) goto loc_006826BC;  // 00682923 jz 0x006826BC
                if (c.eax <= 0xC0BB2676u) {  // 0068292E jnbe 0x00682983
                    if (c.eax == 0xC0BB2676u) goto loc_00681743;  // 00682930 jz 0x00681743
                    if (c.eax <= 0xBF1ECAAAu) {  // 0068293B jnbe 0x00682963
                        if (c.eax == 0xBF1ECAAAu) goto loc_00682C05;  // 0068293D jz 0x00682C05
                        if (c.eax == 0xBE149B8Cu) goto loc_006815CB;  // 00682948 jz 0x006815CB
                        if (c.eax == 0xBE5F9A9Fu) goto loc_00681590;  // 00682953 jz 0x00681590
                        zf = c.eax == 0xBE944753u;  // 00682959 cmp eax, 0xBE944753
                        goto loc_0068173D;  // 0068295E jmp 0x0068173D
                    }
                    if (c.eax == 0xBF9DC6E4u) goto loc_00681590;  // 00682968 jz 0x00681590
                    if (c.eax == 0xBFC60F36u) goto loc_00681801;  // 00682973 jz 0x00681801
                    zf = c.eax == 0xC07C63AAu;  // 00682979 cmp eax, 0xC07C63AA
                    goto loc_0068158E;  // 0068297E jmp 0x0068158E
                }
                if (c.eax <= 0xC0F54BD4u) {  // 00682988 jnbe 0x006829B0
                    if (c.eax == 0xC0F54BD4u) goto loc_00681743;  // 0068298A jz 0x00681743
                    if (c.eax == 0xC0F54BD1u) goto loc_00681743;  // 00682995 jz 0x00681743
                    if (c.eax == 0xC0F54BD2u) goto loc_00681743;  // 006829A0 jz 0x00681743
                    zf = c.eax == 0xC0F54BD3u;  // 006829A6 cmp eax, 0xC0F54BD3
                    goto loc_0068173D;  // 006829AB jmp 0x0068173D
                }
                if (c.eax == 0xC25F482Cu) goto loc_00682C05;  // 006829B5 jz 0x00682C05
                zf = c.eax == 0xC271A9CFu;  // 006829BB cmp eax, 0xC271A9CF
                goto loc_00682BFF;  // 006829C0 jmp 0x00682BFF
            }
            if (c.eax <= 0xC54B0523u) {  // 006829CA jnbe 0x00682A93
                if (c.eax == 0xC54B0523u) goto loc_00681743;  // 006829D0 jz 0x00681743
                if (c.eax <= 0xC51219A9u) {  // 006829DB jnbe 0x00682A7E
                    if (c.eax == 0xC51219A9u) goto loc_00681B43;  // 006829E1 jz 0x00681B43
                    if (c.eax != 0xC4813666u) {  // 006829EC jz 0x00682A41
                        if (c.eax == 0xC4A03F16u) goto loc_006816C7;  // 006829F3 jz 0x006816C7
                        if (c.eax != 0xC511E266u) goto loc_006815C8;  // 006829FE jnz 0x006815C8
                        c.eax = R32(c.esp + 0x8u);  // 00682A04 mov eax, [esp+0x08]
                        if (c.eax != 0) {  // 00682A0A jz 0x00682A12
                            W32(c.eax, 0x0u);  // 00682A0C mov dword ptr [eax], 0x00
                        }
                        c.eax = R32(c.esp + 0xCu);  // 00682A12 mov eax, [esp+0x0C]
                        if (c.eax != 0) {  // 00682A18 jz 0x00682A20
                            W32(c.eax, 0x458F30u);  // 00682A1A mov dword ptr [eax], 0x458F30
                        }
                        c.eax = R32(c.esp + 0x10u);  // 00682A20 mov eax, [esp+0x10]
                        if (c.eax != 0) {  // 00682A26 jz 0x00682A2E
                            W32(c.eax, 0x0u);  // 00682A28 mov dword ptr [eax], 0x00
                        }
                        c.eax = R32(c.esp + 0x14u);  // 00682A2E mov eax, [esp+0x14]
                        if (c.eax == 0) goto loc_006815C8;  // 00682A34 jz 0x006815C8
                        W32(c.eax, 0x458EC0u);  // 00682A3A mov dword ptr [eax], 0x458EC0
                        return Ret(c);  // 00682A40 ret
                    }
                    c.eax = R32(c.esp + 0x8u);  // 00682A41 mov eax, [esp+0x08]
                    if (c.eax != 0) {  // 00682A47 jz 0x00682A4F
                        W32(c.eax, 0x0u);  // 00682A49 mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0xCu);  // 00682A4F mov eax, [esp+0x0C]
                    if (c.eax != 0) {  // 00682A55 jz 0x00682A5D
                        W32(c.eax, 0x458EF0u);  // 00682A57 mov dword ptr [eax], 0x458EF0
                    }
                    c.eax = R32(c.esp + 0x10u);  // 00682A5D mov eax, [esp+0x10]
                    if (c.eax != 0) {  // 00682A63 jz 0x00682A6B
                        W32(c.eax, 0x0u);  // 00682A65 mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0x14u);  // 00682A6B mov eax, [esp+0x14]
                    if (c.eax == 0) goto loc_006815C8;  // 00682A71 jz 0x006815C8
                    W32(c.eax, 0x458F20u);  // 00682A77 mov dword ptr [eax], 0x458F20
                    return Ret(c);  // 00682A7D ret
                }
                if (c.eax == 0xC5121AEEu) goto loc_006816C7;  // 00682A83 jz 0x006816C7
                zf = c.eax == 0xC548BCB7u;  // 00682A89 cmp eax, 0xC548BCB7
                goto loc_006816C1;  // 00682A8E jmp 0x006816C1
            }
            if (c.eax <= 0xC8B639CEu) {  // 00682A98 jnbe 0x00682AC0
                if (c.eax == 0xC8B639CEu) goto loc_006815CB;  // 00682A9A jz 0x006815CB
                if (c.eax == 0xC6C08C3Fu) goto loc_00681590;  // 00682AA5 jz 0x00681590
                if (c.eax == 0xC786FA48u) goto loc_00681590;  // 00682AB0 jz 0x00681590
                zf = c.eax == 0xC8B638D8u;  // 00682AB6 cmp eax, 0xC8B638D8
                goto loc_006815C9;  // 00682ABB jmp 0x006815C9
            }
            if (c.eax == 0xC904BB71u) goto loc_00681590;  // 00682AC5 jz 0x00681590
            zf = c.eax == 0xCAEBA6A6u;  // 00682ACB cmp eax, 0xCAEBA6A6
            goto loc_006817FB;  // 00682AD0 jmp 0x006817FB
        }
        c.eax = R32(c.esp + 0x8u);  // 00682AD5 mov eax, [esp+0x08]
        if (c.eax != 0) {  // 00682ADB jz 0x00682AE3
            W32(c.eax, 0x0u);  // 00682ADD mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 00682AE3 mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 00682AE9 jz 0x00682AF1
            W32(c.eax, 0x4E9BC0u);  // 00682AEB mov dword ptr [eax], 0x4E9BC0
        }
        c.eax = R32(c.esp + 0x10u);  // 00682AF1 mov eax, [esp+0x10]
        if (c.eax != 0) {  // 00682AF7 jz 0x00682AFF
            W32(c.eax, 0x0u);  // 00682AF9 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 00682AFF mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_006815C8;  // 00682B05 jz 0x006815C8
        W32(c.eax, 0x4E9AA0u);  // 00682B0B mov dword ptr [eax], 0x4E9AA0
        return Ret(c);  // 00682B11 ret
    }
    if (c.eax <= 0xD57E151Du) {  // 00682B17 jnbe 0x00682BBC
        if (c.eax == 0xD57E151Du) goto loc_00681743;  // 00682B1D jz 0x00681743
        if (c.eax <= 0xCE29C482u) {  // 00682B28 jnbe 0x00682B7D
            if (c.eax == 0xCE29C482u) goto loc_00681590;  // 00682B2A jz 0x00681590
            if (c.eax <= 0xCC045C84u) {  // 00682B35 jnbe 0x00682B5D
                if (c.eax == 0xCC045C84u) goto loc_00682205;  // 00682B37 jz 0x00682205
                if (c.eax == 0xCBFBA6D8u) goto loc_00681590;  // 00682B42 jz 0x00681590
                if (c.eax == 0xCBFFAC0Du) goto loc_00681801;  // 00682B4D jz 0x00681801
                zf = c.eax == 0xCC043125u;  // 00682B53 cmp eax, 0xCC043125
                goto loc_00681B3D;  // 00682B58 jmp 0x00681B3D
            }
            if (c.eax == 0xCC2BACA1u) goto loc_00682C05;  // 00682B62 jz 0x00682C05
            if (c.eax == 0xCC9734DCu) goto loc_00681B43;  // 00682B6D jz 0x00681B43
            zf = c.eax == 0xCD84C908u;  // 00682B73 cmp eax, 0xCD84C908
            goto loc_0068158E;  // 00682B78 jmp 0x0068158E
        }
        if (c.eax <= 0xD4133AF2u) {  // 00682B82 jnbe 0x00682BA7
            if (c.eax == 0xD4133AF2u) goto loc_00681590;  // 00682B84 jz 0x00681590
            if (c.eax == 0xCE8A66F4u) goto loc_006815CB;  // 00682B8F jz 0x006815CB
            if (c.eax == 0xCF1E52A5u) goto loc_00681B43;  // 00682B9A jz 0x00681B43
            zf = c.eax == 0xD1C52A4Fu;  // 00682BA0 cmp eax, 0xD1C52A4F
            goto loc_00682BFF;  // 00682BA5 jmp 0x00682BFF
        }
        if (c.eax == 0xD4D42A1Du) goto loc_00681743;  // 00682BAC jz 0x00681743
        zf = c.eax == 0xD553F35Au;  // 00682BB2 cmp eax, 0xD553F35A
        goto loc_0068158E;  // 00682BB7 jmp 0x0068158E
    }
    if (c.eax > 0xD8E13E71u) goto loc_00682C42;  // 00682BC1 jnbe 0x00682C42
    if (c.eax == 0xD8E13E71u) goto loc_00681743;  // 00682BC3 jz 0x00681743
    if (c.eax <= 0xD82F7174u) {  // 00682BCE jnbe 0x00682BEF
        if (c.eax == 0xD82F7174u) goto loc_00681801;  // 00682BD0 jz 0x00681801
        if (c.eax == 0xD66DCF8Cu) goto loc_00681590;  // 00682BDB jz 0x00681590
        if (c.eax == 0xD6EAFAD9u) goto loc_00682C05;  // 00682BE6 jz 0x00682C05
        zf = c.eax == 0xD70ABFB1u;  // 00682BE8 cmp eax, 0xD70ABFB1
        goto loc_00682BFF;  // 00682BED jmp 0x00682BFF
    }
    if (c.eax == 0xD850F89Eu) goto loc_006826BC;  // 00682BF4 jz 0x006826BC
    zf = c.eax == 0xD8DBB2BBu;  // 00682BFA cmp eax, 0xD8DBB2BB
loc_00682BFF:
    if (!zf) goto loc_006815C8;  // 00682BFF jnz 0x006815C8
loc_00682C05:
    c.eax = R32(c.esp + 0x8u);  // 00682C05 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00682C0B jz 0x00682C13
        W32(c.eax, 0x11EFC0u);  // 00682C0D mov dword ptr [eax], 0x11EFC0
    }
    c.eax = R32(c.esp + 0xCu);  // 00682C13 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00682C19 jz 0x00682C21
        W32(c.eax, 0x458E70u);  // 00682C1B mov dword ptr [eax], 0x458E70
    }
    c.eax = R32(c.esp + 0x10u);  // 00682C21 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00682C27 jz 0x00682C2F
        W32(c.eax, 0x11DAC0u);  // 00682C29 mov dword ptr [eax], 0x11DAC0
    }
    c.eax = R32(c.esp + 0x14u);  // 00682C2F mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_006815C8;  // 00682C35 jz 0x006815C8
    W32(c.eax, 0x45BC10u);  // 00682C3B mov dword ptr [eax], 0x45BC10
    return Ret(c);  // 00682C41 ret
loc_00682C42:
    if (c.eax <= 0xDA24DBE7u) {  // 00682C47 jnbe 0x00682C6B
        if (c.eax == 0xDA24DBE7u) goto loc_00681B43;  // 00682C49 jz 0x00681B43
        if (c.eax == 0xD91B375Du) goto loc_00682205;  // 00682C54 jz 0x00682205
        if (c.eax == 0xD91E5C5Bu) goto loc_00682C05;  // 00682C5F jz 0x00682C05
        zf = c.eax == 0xD952B5CFu;  // 00682C61 cmp eax, 0xD952B5CF
        goto loc_00681B3D;  // 00682C66 jmp 0x00681B3D
    }
    if (c.eax == 0xDBCF23C0u) goto loc_00681743;  // 00682C70 jz 0x00681743
    zf = c.eax == 0xDC26B4C4u;  // 00682C76 cmp eax, 0xDC26B4C4
    goto loc_0068173D;  // 00682C7B jmp 0x0068173D
loc_00682C80:
    if (c.eax <= 0xEC05B8E0u) {  // 00682C85 jnbe 0x00682E49
        if (c.eax == 0xEC05B8E0u) goto loc_00682C05;  // 00682C8B jz 0x00682C05
        if (c.eax <= 0xE29137E5u) {  // 00682C96 jnbe 0x00682D7B
            if (c.eax == 0xE29137E5u) goto loc_00681743;  // 00682C9C jz 0x00681743
            if (c.eax <= 0xE057503Bu) {  // 00682CA7 jnbe 0x00682D39
                if (c.eax != 0xE057503Bu) {  // 00682CAD jz 0x00682CFC
                    if (c.eax <= 0xDECA7F50u) {  // 00682CB4 jnbe 0x00682CDC
                        if (c.eax == 0xDECA7F50u) goto loc_006816C7;  // 00682CB6 jz 0x006816C7
                        if (c.eax == 0xDD7E1820u) goto loc_00681590;  // 00682CC1 jz 0x00681590
                        if (c.eax == 0xDDFA2C42u) goto loc_00681743;  // 00682CCC jz 0x00681743
                        zf = c.eax == 0xDE065107u;  // 00682CD2 cmp eax, 0xDE065107
                        goto loc_0068158E;  // 00682CD7 jmp 0x0068158E
                    }
                    if (c.eax == 0xDEDBF624u) goto loc_00681743;  // 00682CE1 jz 0x00681743
                    if (c.eax == 0xDF09FD77u) goto loc_006815CB;  // 00682CEC jz 0x006815CB
                    zf = c.eax == 0xDFE2186Cu;  // 00682CF2 cmp eax, 0xDFE2186C
                    goto loc_00682BFF;  // 00682CF7 jmp 0x00682BFF
                }
                c.eax = R32(c.esp + 0x8u);  // 00682CFC mov eax, [esp+0x08]
                if (c.eax != 0) {  // 00682D02 jz 0x00682D0A
                    W32(c.eax, 0x0u);  // 00682D04 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 00682D0A mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 00682D10 jz 0x00682D18
                    W32(c.eax, 0x458F30u);  // 00682D12 mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 00682D18 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 00682D1E jz 0x00682D26
                    W32(c.eax, 0x0u);  // 00682D20 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 00682D26 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_006815C8;  // 00682D2C jz 0x006815C8
                W32(c.eax, 0x458EC0u);  // 00682D32 mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 00682D38 ret
            }
            if (c.eax <= 0xE104FD5Cu) {  // 00682D3E jnbe 0x00682D66
                if (c.eax == 0xE104FD5Cu) goto loc_006816C7;  // 00682D40 jz 0x006816C7
                if (c.eax == 0xE0B632E1u) goto loc_006814F8;  // 00682D4B jz 0x006814F8
                if (c.eax == 0xE0B632E2u) goto loc_006814F8;  // 00682D56 jz 0x006814F8
                zf = c.eax == 0xE0E46B1Du;  // 00682D5C cmp eax, 0xE0E46B1D
                goto loc_00682BFF;  // 00682D61 jmp 0x00682BFF
            }
            if (c.eax == 0xE223AAD3u) goto loc_00681590;  // 00682D6B jz 0x00681590
            zf = c.eax == 0xE223C6AAu;  // 00682D71 cmp eax, 0xE223C6AA
            goto loc_006815C9;  // 00682D76 jmp 0x006815C9
        }
        if (c.eax <= 0xE5D3A68Du) {  // 00682D80 jnbe 0x00682E07
            if (c.eax == 0xE5D3A68Du) goto loc_00682C05;  // 00682D86 jz 0x00682C05
            if (c.eax <= 0xE337F297u) {  // 00682D91 jnbe 0x00682DF2
                if (c.eax != 0xE337F297u) {  // 00682D93 jz 0x00682DB5
                    if (c.eax == 0xE2A39A33u) goto loc_006816C7;  // 00682D9A jz 0x006816C7
                    if (c.eax == 0xE2C9CCDDu) goto loc_00681590;  // 00682DA5 jz 0x00681590
                    zf = c.eax == 0xE2E8D8A5u;  // 00682DAB cmp eax, 0xE2E8D8A5
                    goto loc_006821FF;  // 00682DB0 jmp 0x006821FF
                }
                c.eax = R32(c.esp + 0x8u);  // 00682DB5 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 00682DBB jz 0x00682DC3
                    W32(c.eax, 0x0u);  // 00682DBD mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 00682DC3 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 00682DC9 jz 0x00682DD1
                    W32(c.eax, 0x45E210u);  // 00682DCB mov dword ptr [eax], 0x45E210
                }
                c.eax = R32(c.esp + 0x10u);  // 00682DD1 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 00682DD7 jz 0x00682DDF
                    W32(c.eax, 0x0u);  // 00682DD9 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 00682DDF mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_006815C8;  // 00682DE5 jz 0x006815C8
                W32(c.eax, 0x45E330u);  // 00682DEB mov dword ptr [eax], 0x45E330
                return Ret(c);  // 00682DF1 ret
            }
            if (c.eax == 0xE33CB884u) goto loc_00682C05;  // 00682DF7 jz 0x00682C05
            zf = c.eax == 0xE5D3774Fu;  // 00682DFD cmp eax, 0xE5D3774F
            goto loc_00682BFF;  // 00682E02 jmp 0x00682BFF
        }
        if (c.eax <= 0xE86F599Au) {  // 00682E0C jnbe 0x00682E34
            if (c.eax == 0xE86F599Au) goto loc_00682C05;  // 00682E0E jz 0x00682C05
            if (c.eax == 0xE5F891D2u) goto loc_00681590;  // 00682E19 jz 0x00681590
            if (c.eax == 0xE6F61FA4u) goto loc_00682C05;  // 00682E24 jz 0x00682C05
            zf = c.eax == 0xE6F61FA7u;  // 00682E2A cmp eax, 0xE6F61FA7
            goto loc_00682BFF;  // 00682E2F jmp 0x00682BFF
        }
        if (c.eax == 0xEA4A313Au) goto loc_00681590;  // 00682E39 jz 0x00681590
        zf = c.eax == 0xEC02FC10u;  // 00682E3F cmp eax, 0xEC02FC10
        goto loc_00682BFF;  // 00682E44 jmp 0x00682BFF
    }
    if (c.eax <= 0xEEAD8089u) {  // 00682E4E jnbe 0x00682EEB
        if (c.eax == 0xEEAD8089u) goto loc_00681B43;  // 00682E54 jz 0x00681B43
        if (c.eax <= 0xEC2BCFDDu) {  // 00682E5F jnbe 0x00682EA9
            if (c.eax == 0xEC2BCFDDu) goto loc_00682C05;  // 00682E61 jz 0x00682C05
            if (c.eax <= 0xEC0B8919u) {  // 00682E6C jnbe 0x00682E94
                if (c.eax == 0xEC0B8919u) goto loc_00682C05;  // 00682E6E jz 0x00682C05
                if (c.eax == 0xEC070BE6u) goto loc_00681590;  // 00682E79 jz 0x00681590
                if (c.eax == 0xEC099BBCu) goto loc_00682C05;  // 00682E84 jz 0x00682C05
                zf = c.eax == 0xEC0A1800u;  // 00682E8A cmp eax, 0xEC0A1800
                goto loc_006815C9;  // 00682E8F jmp 0x006815C9
            }
            if (c.eax == 0xEC0BD591u) goto loc_00682C05;  // 00682E99 jz 0x00682C05
            zf = c.eax == 0xEC299128u;  // 00682E9F cmp eax, 0xEC299128
            goto loc_0068173D;  // 00682EA4 jmp 0x0068173D
        }
        if (c.eax <= 0xEDC6DDD3u) {  // 00682EAE jnbe 0x00682ED6
            if (c.eax == 0xEDC6DDD3u) goto loc_00681535;  // 00682EB0 jz 0x00681535
            if (c.eax == 0xEC5D0F65u) goto loc_00681590;  // 00682EBB jz 0x00681590
            if (c.eax == 0xED4F70C4u) goto loc_00681743;  // 00682EC6 jz 0x00681743
            zf = c.eax == 0xED6F4CCCu;  // 00682ECC cmp eax, 0xED6F4CCC
            goto loc_0068173D;  // 00682ED1 jmp 0x0068173D
        }
        if (c.eax == 0xEE367AFAu) goto loc_00681590;  // 00682EDB jz 0x00681590
        zf = c.eax == 0xEE885A52u;  // 00682EE1 cmp eax, 0xEE885A52
        goto loc_0068158E;  // 00682EE6 jmp 0x0068158E
    }
    if (c.eax <= 0xF8B8E073u) {  // 00682EF0 jnbe 0x00682F3A
        if (c.eax == 0xF8B8E073u) goto loc_006826BC;  // 00682EF2 jz 0x006826BC
        if (c.eax <= 0xF203DF5Eu) {  // 00682EFD jnbe 0x00682F25
            if (c.eax == 0xF203DF5Eu) goto loc_00682C05;  // 00682EFF jz 0x00682C05
            if (c.eax == 0xEEADF3F2u) goto loc_00681B43;  // 00682F0A jz 0x00681B43
            if (c.eax == 0xEF260D98u) goto loc_006816C7;  // 00682F15 jz 0x006816C7
            zf = c.eax == 0xEF6522F9u;  // 00682F1B cmp eax, 0xEF6522F9
            goto loc_00681B3D;  // 00682F20 jmp 0x00681B3D
        }
        if (c.eax == 0xF3B8DCE5u) goto loc_00681590;  // 00682F2A jz 0x00681590
        zf = c.eax == 0xF56955A1u;  // 00682F30 cmp eax, 0xF56955A1
        goto loc_0068158E;  // 00682F35 jmp 0x0068158E
    }
    if (c.eax <= 0xFBAC8485u) {  // 00682F3F jnbe 0x00682F67
        if (c.eax == 0xFBAC8485u) goto loc_00681590;  // 00682F41 jz 0x00681590
        if (c.eax == 0xF8CB7452u) goto loc_00682C05;  // 00682F4C jz 0x00682C05
        if (c.eax == 0xFA79D674u) goto loc_00681801;  // 00682F57 jz 0x00681801
        zf = c.eax == 0xFA9A8384u;  // 00682F5D cmp eax, 0xFA9A8384
        goto loc_0068158E;  // 00682F62 jmp 0x0068158E
    }
    if (c.eax == 0xFD6181BDu) goto loc_00681590;  // 00682F6C jz 0x00681590
    zf = c.eax == 0xFF7C2A57u;  // 00682F72 cmp eax, 0xFF7C2A57
    goto loc_00682BFF;  // 00682F77 jmp 0x00682BFF
}

// LevelScript_troina_CallFunctionByHash (0068B870): calls Scr_StartThread_ent_ent_i_PROLOGUE, Scr_StartThreadFunctor1 (7 times), Scr_StartThread_ent_i_ent_PROLOGUE, Scr_StartThreadFunctor1, Scr_StartThread_ent_ent_PROLOGUE, Scr_StartThreadFunctor1 (2 times); threads of BroScr_SetupStackers, Bro__treefall_callbacked__treefall, Bro__spawner_gmi__KillFriends_MissionFail_OnDamage, Bro__spawner_gmi__KillFriends_Damage_Think, Bro_troina_e2__trig_balcony_german_2, Bro_troina_e2__trig_balcony_german_1, Bro__window_gmi__new_window_break, BroScr_WindowBreakSetup, Bro__spawner_gmi__Allies_Death, BroScr_AiSpawnInit, Bro__util__Switch_Music, Bro_troina_e3__event3_mg_nest_spawn, BroScr_SetupSpawnerTriggers, BroScr_SetupExploders, Bro__spawner_gmi__KillFriends_MissionFail_OnDeath, BroScr_PanzerfaustAmmoBox, BroScr_MgUserGoToNode, Bro_troina_e6__final_cut_scene, BroScr_EmptyFunc, Bro__spawner_gmi__tanksquish, Bro_troina_e6__bomb_use_trig, BroScr_SetupStackers_2, Bro_troina_e3__ev3_radio_damage, Bro__spawner_gmi__friendly_wave_callback, Bro_troina_e6__e6_church_front_1, Bro__spawner_gmi__Axis_Death, BroLvl_troina_BellRing, BroScr_DeleteEnt, BroScr_GetGameSkill
void LevelScript_troina_CallFunctionByHash(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 0068B870 mov eax, [esp+0x04]
    if (c.eax <= 0x82A4A831u) {  // 0068B879 jnbe 0x0068BE5A
        if (c.eax != 0x82A4A831u) {  // 0068B87F jz 0x0068BE39
            if (c.eax <= 0x46AA5E6Eu) {  // 0068B88A jnbe 0x0068BB6E
                if (c.eax != 0x46AA5E6Eu) {  // 0068B890 jz 0x0068BB5C
                    if (c.eax <= 0x18DD75BEu) {  // 0068B89B jnbe 0x0068BA0D
                        if (c.eax != 0x18DD75BEu) {  // 0068B8A1 jz 0x0068B9FB
                            if (c.eax <= 0x76D0D5Cu) {  // 0068B8AC jnbe 0x0068B961
                                if (c.eax != 0x76D0D5Cu) {  // 0068B8B2 jz 0x0068B94F
                                    if (c.eax <= 0x76D0D59u) {  // 0068B8BD jnbe 0x0068B91D
                                        if (c.eax != 0x76D0D59u) {  // 0068B8BF jz 0x0068B90B
                                            if (c.eax != 0x24380Au) {  // 0068B8C6 jz 0x0068B8F9
                                                if (c.eax != 0x3305D88u) {  // 0068B8CD jz 0x0068B8E7
                                                    if (c.eax != 0x515C11Cu) goto loc_0068C39C;  // 0068B8D4 jnz 0x0068C39C
                                                    Push(c, c.ecx);  // 0068B8DA push ecx
                                                    c.eax = c.esp;  // 0068B8DB mov eax, esp
                                                    Push(c, 0x14F560u);  // 0068B8DD push 0x14F560
                                                    goto loc_0068C3C8;  // 0068B8E2 jmp 0x0068C3C8
                                                }
                                                c.edx = c.esp + 0xCu;  // 0068B8E7 lea edx, [esp+0x0C]
                                                Push(c, c.edx);  // 0068B8EB push edx
                                                Push(c, c.ecx);  // 0068B8EC push ecx
                                                c.eax = c.esp;  // 0068B8ED mov eax, esp
                                                Push(c, 0x1288E0u);  // 0068B8EF push 0x1288E0
                                                goto loc_0068C375;  // 0068B8F4 jmp 0x0068C375
                                            }
                                            c.edx = c.esp + 0xCu;  // 0068B8F9 lea edx, [esp+0x0C]
                                            Push(c, c.edx);  // 0068B8FD push edx
                                            Push(c, c.ecx);  // 0068B8FE push ecx
                                            c.eax = c.esp;  // 0068B8FF mov eax, esp
                                            Push(c, 0x19B6B0u);  // 0068B901 push 0x19B6B0
                                            goto loc_0068C375;  // 0068B906 jmp 0x0068C375
                                        }
                                        c.edx = c.esp + 0xCu;  // 0068B90B lea edx, [esp+0x0C]
                                        Push(c, c.edx);  // 0068B90F push edx
                                        Push(c, c.ecx);  // 0068B910 push ecx
                                        c.eax = c.esp;  // 0068B911 mov eax, esp
                                        Push(c, 0x665710u);  // 0068B913 push 0x665710
                                        goto loc_0068C375;  // 0068B918 jmp 0x0068C375
                                    }
                                    ua = c.eax; ub = 0x76D0D5Au;
                                    c.eax = c.eax - 0x76D0D5Au;  // 0068B91D sub eax, 0x76D0D5A
                                    if (ua != ub) {  // 0068B922 jz 0x0068B93D
                                        c.eax = c.eax - 1u;  // 0068B924 dec eax
                                        if (c.eax != 0) goto loc_0068C39C;  // 0068B925 jnz 0x0068C39C
                                        c.edx = c.esp + 0xCu;  // 0068B92B lea edx, [esp+0x0C]
                                        Push(c, c.edx);  // 0068B92F push edx
                                        Push(c, c.ecx);  // 0068B930 push ecx
                                        c.eax = c.esp;  // 0068B931 mov eax, esp
                                        Push(c, 0x6657A0u);  // 0068B933 push 0x6657A0
                                        goto loc_0068C375;  // 0068B938 jmp 0x0068C375
                                    }
                                    c.edx = c.esp + 0xCu;  // 0068B93D lea edx, [esp+0x0C]
                                    Push(c, c.edx);  // 0068B941 push edx
                                    Push(c, c.ecx);  // 0068B942 push ecx
                                    c.eax = c.esp;  // 0068B943 mov eax, esp
                                    Push(c, 0x665740u);  // 0068B945 push 0x665740
                                    goto loc_0068C375;  // 0068B94A jmp 0x0068C375
                                }
                                c.edx = c.esp + 0xCu;  // 0068B94F lea edx, [esp+0x0C]
                                Push(c, c.edx);  // 0068B953 push edx
                                Push(c, c.ecx);  // 0068B954 push ecx
                                c.eax = c.esp;  // 0068B955 mov eax, esp
                                Push(c, 0x6657D0u);  // 0068B957 push 0x6657D0
                                goto loc_0068C375;  // 0068B95C jmp 0x0068C375
                            }
                            if (c.eax <= 0xBC95135u) {  // 0068B966 jnbe 0x0068B9C5
                                if (c.eax != 0xBC95135u) {  // 0068B968 jz 0x0068B99E
                                    ua = c.eax; ub = 0x76D0D5Du;
                                    c.eax = c.eax - 0x76D0D5Du;  // 0068B96A sub eax, 0x76D0D5D
                                    if (ua != ub) {  // 0068B96F jz 0x0068B98C
                                        ua = c.eax; ub = 0x2u;
                                        c.eax = c.eax - 0x2u;  // 0068B971 sub eax, 0x02
                                        if (ua != ub) goto loc_0068C39C;  // 0068B974 jnz 0x0068C39C
                                        c.edx = c.esp + 0xCu;  // 0068B97A lea edx, [esp+0x0C]
                                        Push(c, c.edx);  // 0068B97E push edx
                                        Push(c, c.ecx);  // 0068B97F push ecx
                                        c.eax = c.esp;  // 0068B980 mov eax, esp
                                        Push(c, 0x665830u);  // 0068B982 push 0x665830
                                        goto loc_0068C375;  // 0068B987 jmp 0x0068C375
                                    }
                                    c.edx = c.esp + 0xCu;  // 0068B98C lea edx, [esp+0x0C]
                                    Push(c, c.edx);  // 0068B990 push edx
                                    Push(c, c.ecx);  // 0068B991 push ecx
                                    c.eax = c.esp;  // 0068B992 mov eax, esp
                                    Push(c, 0x665800u);  // 0068B994 push 0x665800
                                    goto loc_0068C375;  // 0068B999 jmp 0x0068C375
                                }
                                c.edx = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 0068B99E cvttss2si edx, [esp+0x14]
                                c.eax = c.esp + 0xCu;  // 0068B9A4 lea eax, [esp+0x0C]
                                Push(c, c.eax);  // 0068B9A8 push eax
                                c.ecx = c.esp + 0x8u;  // 0068B9A9 lea ecx, [esp+0x08]
                                Push(c, c.ecx);  // 0068B9AD push ecx
                                Push(c, c.ecx);  // 0068B9AE push ecx
                                W32(c.esp + 0x10u, c.edx);  // 0068B9AF mov [esp+0x10], edx
                                c.edx = R32(c.esp + 0x14u);  // 0068B9B3 mov edx, [esp+0x14]
                                c.eax = c.esp;  // 0068B9B7 mov eax, esp
                                W32(c.eax, c.edx);  // 0068B9B9 mov [eax], edx
                                Push(c, 0x19B540u);  // 0068B9BB push 0x19B540
                                goto loc_0068BF21;  // 0068B9C0 jmp 0x0068BF21
                            }
                            if (c.eax != 0x14461C1Bu) {  // 0068B9CA jz 0x0068B9E9
                                if (c.eax != 0x18C3A48Cu) goto loc_0068C39C;  // 0068B9D1 jnz 0x0068C39C
                                c.eax = c.esp + 0xCu;  // 0068B9D7 lea eax, [esp+0x0C]
                                Push(c, c.eax);  // 0068B9DB push eax
                                Push(c, c.ecx);  // 0068B9DC push ecx
                                c.eax = c.esp;  // 0068B9DD mov eax, esp
                                Push(c, 0x667620u);  // 0068B9DF push 0x667620
                                goto loc_0068C375;  // 0068B9E4 jmp 0x0068C375
                            }
                            c.edx = c.esp + 0xCu;  // 0068B9E9 lea edx, [esp+0x0C]
                            Push(c, c.edx);  // 0068B9ED push edx
                            Push(c, c.ecx);  // 0068B9EE push ecx
                            c.eax = c.esp;  // 0068B9EF mov eax, esp
                            Push(c, 0x6676B0u);  // 0068B9F1 push 0x6676B0
                            goto loc_0068C375;  // 0068B9F6 jmp 0x0068C375
                        }
                        c.edx = c.esp + 0xCu;  // 0068B9FB lea edx, [esp+0x0C]
                        Push(c, c.edx);  // 0068B9FF push edx
                        Push(c, c.ecx);  // 0068BA00 push ecx
                        c.eax = c.esp;  // 0068BA01 mov eax, esp
                        Push(c, 0x662110u);  // 0068BA03 push 0x662110
                        goto loc_0068C375;  // 0068BA08 jmp 0x0068C375
                    }
                    if (c.eax <= 0x3628E4EBu) {  // 0068BA12 jnbe 0x0068BADA
                        if (c.eax != 0x3628E4EBu) {  // 0068BA18 jz 0x0068BAA5
                            if (c.eax <= 0x34AC1299u) {  // 0068BA23 jnbe 0x0068BA6F
                                if (c.eax != 0x34AC1299u) {  // 0068BA25 jz 0x0068BA5D
                                    if (c.eax != 0x29FC05BCu) {  // 0068BA2C jz 0x0068BA4B
                                        if (c.eax != 0x2E923A6Fu) goto loc_0068C39C;  // 0068BA33 jnz 0x0068C39C
                                        c.edx = c.esp + 0xCu;  // 0068BA39 lea edx, [esp+0x0C]
                                        Push(c, c.edx);  // 0068BA3D push edx
                                        Push(c, c.ecx);  // 0068BA3E push ecx
                                        c.eax = c.esp;  // 0068BA3F mov eax, esp
                                        Push(c, 0x667590u);  // 0068BA41 push 0x667590
                                        goto loc_0068C375;  // 0068BA46 jmp 0x0068C375
                                    }
                                    c.edx = c.esp + 0xCu;  // 0068BA4B lea edx, [esp+0x0C]
                                    Push(c, c.edx);  // 0068BA4F push edx
                                    Push(c, c.ecx);  // 0068BA50 push ecx
                                    c.eax = c.esp;  // 0068BA51 mov eax, esp
                                    Push(c, 0x6656E0u);  // 0068BA53 push 0x6656E0
                                    goto loc_0068C375;  // 0068BA58 jmp 0x0068C375
                                }
                                c.edx = c.esp + 0xCu;  // 0068BA5D lea edx, [esp+0x0C]
                                Push(c, c.edx);  // 0068BA61 push edx
                                Push(c, c.ecx);  // 0068BA62 push ecx
                                c.eax = c.esp;  // 0068BA63 mov eax, esp
                                Push(c, 0x664C10u);  // 0068BA65 push 0x664C10
                                goto loc_0068C375;  // 0068BA6A jmp 0x0068C375
                            }
                            if (c.eax != 0x34AC129Au) {  // 0068BA74 jz 0x0068BA93
                                if (c.eax != 0x35C2CA21u) goto loc_0068C39C;  // 0068BA7B jnz 0x0068C39C
                                c.edx = c.esp + 0xCu;  // 0068BA81 lea edx, [esp+0x0C]
                                Push(c, c.edx);  // 0068BA85 push edx
                                Push(c, c.ecx);  // 0068BA86 push ecx
                                c.eax = c.esp;  // 0068BA87 mov eax, esp
                                Push(c, 0x667080u);  // 0068BA89 push 0x667080
                                goto loc_0068C375;  // 0068BA8E jmp 0x0068C375
                            }
                            c.edx = c.esp + 0xCu;  // 0068BA93 lea edx, [esp+0x0C]
                            Push(c, c.edx);  // 0068BA97 push edx
                            Push(c, c.ecx);  // 0068BA98 push ecx
                            c.eax = c.esp;  // 0068BA99 mov eax, esp
                            Push(c, 0x664BB0u);  // 0068BA9B push 0x664BB0
                            goto loc_0068C375;  // 0068BAA0 jmp 0x0068C375
                        }
                        c.edx = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 0068BAA5 cvttss2si edx, [esp+0x14]
                        c.eax = c.esp + 0x4u;  // 0068BAAB lea eax, [esp+0x04]
                        Push(c, c.eax);  // 0068BAAF push eax
                        c.ecx = c.esp + 0x10u;  // 0068BAB0 lea ecx, [esp+0x10]
                        Push(c, c.ecx);  // 0068BAB4 push ecx
                        Push(c, c.ecx);  // 0068BAB5 push ecx
                        c.eax = c.esp;  // 0068BAB6 mov eax, esp
                        Push(c, 0x123C00u);  // 0068BAB8 push 0x123C00
                        Push(c, 0x0u);  // 0068BABD push 0x00
                        Push(c, 0x0u);  // 0068BABF push 0x00
                        W32(c.esp + 0x1Cu, c.edx);  // 0068BAC1 mov [esp+0x1C], edx
                        c.edx = R32(c.esp + 0x20u);  // 0068BAC5 mov edx, [esp+0x20]
                        Push(c, 0x0u);  // 0068BAC9 push 0x00
                        Push(c, 0x0u);  // 0068BACB push 0x00
                        W32(c.eax, c.edx);  // 0068BACD mov [eax], edx
                        CallAt(c, 0x0045AD90, 0x0068BAD4);  // 0068BACF call 0x0045AD90
                        c.esp = c.esp + 0x20u;  // 0068BAD4 add esp, 0x20
                        SetLow8(c.eax, 0x1u);  // 0068BAD7 mov al, 0x01
                        return Ret(c);  // 0068BAD9 ret
                    }
                    if (c.eax <= 0x3A523A33u) {  // 0068BADF jnbe 0x0068BB26
                        if (c.eax != 0x3A523A33u) {  // 0068BAE1 jz 0x0068BB14
                            if (c.eax != 0x36BB3CEEu) {  // 0068BAE8 jz 0x0068BB02
                                if (c.eax != 0x37332270u) goto loc_0068C39C;  // 0068BAEF jnz 0x0068C39C
                                Push(c, c.ecx);  // 0068BAF5 push ecx
                                c.eax = c.esp;  // 0068BAF6 mov eax, esp
                                Push(c, 0x128FF0u);  // 0068BAF8 push 0x128FF0
                                goto loc_0068C3C8;  // 0068BAFD jmp 0x0068C3C8
                            }
                            c.edx = c.esp + 0xCu;  // 0068BB02 lea edx, [esp+0x0C]
                            Push(c, c.edx);  // 0068BB06 push edx
                            Push(c, c.ecx);  // 0068BB07 push ecx
                            c.eax = c.esp;  // 0068BB08 mov eax, esp
                            Push(c, 0x672410u);  // 0068BB0A push 0x672410
                            goto loc_0068C375;  // 0068BB0F jmp 0x0068C375
                        }
                        c.edx = c.esp + 0xCu;  // 0068BB14 lea edx, [esp+0x0C]
                        Push(c, c.edx);  // 0068BB18 push edx
                        Push(c, c.ecx);  // 0068BB19 push ecx
                        c.eax = c.esp;  // 0068BB1A mov eax, esp
                        Push(c, 0x19B440u);  // 0068BB1C push 0x19B440
                        goto loc_0068C375;  // 0068BB21 jmp 0x0068C375
                    }
                    if (c.eax != 0x3C1BC4F1u) {  // 0068BB2B jz 0x0068BB4A
                        if (c.eax != 0x44C5EBBDu) goto loc_0068C39C;  // 0068BB32 jnz 0x0068C39C
                        c.edx = c.esp + 0xCu;  // 0068BB38 lea edx, [esp+0x0C]
                        Push(c, c.edx);  // 0068BB3C push edx
                        Push(c, c.ecx);  // 0068BB3D push ecx
                        c.eax = c.esp;  // 0068BB3E mov eax, esp
                        Push(c, 0x6683F0u);  // 0068BB40 push 0x6683F0
                        goto loc_0068C375;  // 0068BB45 jmp 0x0068C375
                    }
                    c.edx = c.esp + 0xCu;  // 0068BB4A lea edx, [esp+0x0C]
                    Push(c, c.edx);  // 0068BB4E push edx
                    Push(c, c.ecx);  // 0068BB4F push ecx
                    c.eax = c.esp;  // 0068BB50 mov eax, esp
                    Push(c, 0x664AC0u);  // 0068BB52 push 0x664AC0
                    goto loc_0068C375;  // 0068BB57 jmp 0x0068C375
                }
                c.edx = c.esp + 0xCu;  // 0068BB5C lea edx, [esp+0x0C]
                Push(c, c.edx);  // 0068BB60 push edx
                Push(c, c.ecx);  // 0068BB61 push ecx
                c.eax = c.esp;  // 0068BB62 mov eax, esp
                Push(c, 0x667680u);  // 0068BB64 push 0x667680
                goto loc_0068C375;  // 0068BB69 jmp 0x0068C375
            }
            if (c.eax <= 0x5F233C8Cu) {  // 0068BB73 jnbe 0x0068BCE0
                if (c.eax != 0x5F233C8Cu) {  // 0068BB79 jz 0x0068BCCE
                    if (c.eax <= 0x50FD1050u) {  // 0068BB84 jnbe 0x0068BC38
                        if (c.eax != 0x50FD1050u) {  // 0068BB8A jz 0x0068BC26
                            if (c.eax <= 0x48323C4Eu) {  // 0068BB95 jnbe 0x0068BBE1
                                if (c.eax != 0x48323C4Eu) {  // 0068BB97 jz 0x0068BBCF
                                    if (c.eax != 0x4788C2CEu) {  // 0068BB9E jz 0x0068BBBD
                                        if (c.eax != 0x48323C4Du) goto loc_0068C39C;  // 0068BBA5 jnz 0x0068C39C
                                        c.edx = c.esp + 0xCu;  // 0068BBAB lea edx, [esp+0x0C]
                                        Push(c, c.edx);  // 0068BBAF push edx
                                        Push(c, c.ecx);  // 0068BBB0 push ecx
                                        c.eax = c.esp;  // 0068BBB1 mov eax, esp
                                        Push(c, 0x6674D0u);  // 0068BBB3 push 0x6674D0
                                        goto loc_0068C375;  // 0068BBB8 jmp 0x0068C375
                                    }
                                    c.edx = c.esp + 0xCu;  // 0068BBBD lea edx, [esp+0x0C]
                                    Push(c, c.edx);  // 0068BBC1 push edx
                                    Push(c, c.ecx);  // 0068BBC2 push ecx
                                    c.eax = c.esp;  // 0068BBC3 mov eax, esp
                                    Push(c, 0x665960u);  // 0068BBC5 push 0x665960
                                    goto loc_0068C375;  // 0068BBCA jmp 0x0068C375
                                }
                                c.edx = c.esp + 0xCu;  // 0068BBCF lea edx, [esp+0x0C]
                                Push(c, c.edx);  // 0068BBD3 push edx
                                Push(c, c.ecx);  // 0068BBD4 push ecx
                                c.eax = c.esp;  // 0068BBD5 mov eax, esp
                                Push(c, 0x667530u);  // 0068BBD7 push 0x667530
                                goto loc_0068C375;  // 0068BBDC jmp 0x0068C375
                            }
                            if (c.eax != 0x4D100B0Fu) {  // 0068BBE6 jz 0x0068BC05
                                if (c.eax != 0x50F12942u) goto loc_0068C39C;  // 0068BBED jnz 0x0068C39C
                                c.edx = c.esp + 0xCu;  // 0068BBF3 lea edx, [esp+0x0C]
                                Push(c, c.edx);  // 0068BBF7 push edx
                                Push(c, c.ecx);  // 0068BBF8 push ecx
                                c.eax = c.esp;  // 0068BBF9 mov eax, esp
                                Push(c, 0x665680u);  // 0068BBFB push 0x665680
                                goto loc_0068C375;  // 0068BC00 jmp 0x0068C375
                            }
                            c.edx = R32(c.esp + 0x8u);  // 0068BC05 mov edx, [esp+0x08]
                            Push(c, c.ecx);  // 0068BC09 push ecx
                            c.eax = c.esp;  // 0068BC0A mov eax, esp
                            Push(c, 0x130B50u);  // 0068BC0C push 0x130B50
                            Push(c, 0x0u);  // 0068BC11 push 0x00
                            Push(c, 0x0u);  // 0068BC13 push 0x00
                            Push(c, 0x0u);  // 0068BC15 push 0x00
                            Push(c, 0x0u);  // 0068BC17 push 0x00
                            W32(c.eax, c.edx);  // 0068BC19 mov [eax], edx
                            CallAt(c, 0x0011A910, 0x0068BC20);  // 0068BC1B call 0x0011A910
                            c.esp = c.esp + 0x18u;  // 0068BC20 add esp, 0x18
                            SetLow8(c.eax, 0x1u);  // 0068BC23 mov al, 0x01
                            return Ret(c);  // 0068BC25 ret
                        }
                        c.eax = c.esp + 0xCu;  // 0068BC26 lea eax, [esp+0x0C]
                        Push(c, c.eax);  // 0068BC2A push eax
                        Push(c, c.ecx);  // 0068BC2B push ecx
                        c.eax = c.esp;  // 0068BC2C mov eax, esp
                        Push(c, 0x664B20u);  // 0068BC2E push 0x664B20
                        goto loc_0068C375;  // 0068BC33 jmp 0x0068C375
                    }
                    if (c.eax <= 0x53D0897Bu) {  // 0068BC3D jnbe 0x0068BC98
                        if (c.eax != 0x53D0897Bu) {  // 0068BC3F jz 0x0068BC86
                            if (c.eax != 0x526D4537u) {  // 0068BC46 jz 0x0068BC65
                                if (c.eax != 0x52F7F4AAu) goto loc_0068C39C;  // 0068BC4D jnz 0x0068C39C
                                c.edx = c.esp + 0xCu;  // 0068BC53 lea edx, [esp+0x0C]
                                Push(c, c.edx);  // 0068BC57 push edx
                                Push(c, c.ecx);  // 0068BC58 push ecx
                                c.eax = c.esp;  // 0068BC59 mov eax, esp
                                Push(c, 0x6682D0u);  // 0068BC5B push 0x6682D0
                                goto loc_0068C375;  // 0068BC60 jmp 0x0068C375
                            }
                            c.edx = R32(c.esp + 0x8u);  // 0068BC65 mov edx, [esp+0x08]
                            Push(c, c.ecx);  // 0068BC69 push ecx
                            c.eax = c.esp;  // 0068BC6A mov eax, esp
                            Push(c, 0x18C190u);  // 0068BC6C push 0x18C190
                            Push(c, 0x0u);  // 0068BC71 push 0x00
                            Push(c, 0x0u);  // 0068BC73 push 0x00
                            Push(c, 0x0u);  // 0068BC75 push 0x00
                            Push(c, 0x0u);  // 0068BC77 push 0x00
                            W32(c.eax, c.edx);  // 0068BC79 mov [eax], edx
                            CallAt(c, 0x0011A910, 0x0068BC80);  // 0068BC7B call 0x0011A910
                            c.esp = c.esp + 0x18u;  // 0068BC80 add esp, 0x18
                            SetLow8(c.eax, 0x1u);  // 0068BC83 mov al, 0x01
                            return Ret(c);  // 0068BC85 ret
                        }
                        c.eax = c.esp + 0xCu;  // 0068BC86 lea eax, [esp+0x0C]
                        Push(c, c.eax);  // 0068BC8A push eax
                        Push(c, c.ecx);  // 0068BC8B push ecx
                        c.eax = c.esp;  // 0068BC8C mov eax, esp
                        Push(c, 0x666F90u);  // 0068BC8E push 0x666F90
                        goto loc_0068C375;  // 0068BC93 jmp 0x0068C375
                    }
                    if (c.eax != 0x58FA9317u) {  // 0068BC9D jz 0x0068BCBC
                        if (c.eax != 0x5E745ECEu) goto loc_0068C39C;  // 0068BCA4 jnz 0x0068C39C
                        c.edx = c.esp + 0xCu;  // 0068BCAA lea edx, [esp+0x0C]
                        Push(c, c.edx);  // 0068BCAE push edx
                        Push(c, c.ecx);  // 0068BCAF push ecx
                        c.eax = c.esp;  // 0068BCB0 mov eax, esp
                        Push(c, 0x678760u);  // 0068BCB2 push 0x678760
                        goto loc_0068C375;  // 0068BCB7 jmp 0x0068C375
                    }
                    c.edx = c.esp + 0xCu;  // 0068BCBC lea edx, [esp+0x0C]
                    Push(c, c.edx);  // 0068BCC0 push edx
                    Push(c, c.ecx);  // 0068BCC1 push ecx
                    c.eax = c.esp;  // 0068BCC2 mov eax, esp
                    Push(c, 0x667110u);  // 0068BCC4 push 0x667110
                    goto loc_0068C375;  // 0068BCC9 jmp 0x0068C375
                }
                c.edx = c.esp + 0xCu;  // 0068BCCE lea edx, [esp+0x0C]
                Push(c, c.edx);  // 0068BCD2 push edx
                Push(c, c.ecx);  // 0068BCD3 push ecx
                c.eax = c.esp;  // 0068BCD4 mov eax, esp
                Push(c, 0x667500u);  // 0068BCD6 push 0x667500
                goto loc_0068C375;  // 0068BCDB jmp 0x0068C375
            }
            if (c.eax <= 0x7803136Cu) {  // 0068BCE5 jnbe 0x0068BDA3
                if (c.eax != 0x7803136Cu) {  // 0068BCEB jz 0x0068BD91
                    if (c.eax <= 0x737553FBu) {  // 0068BCF6 jnbe 0x0068BD4C
                        if (c.eax != 0x737553FBu) {  // 0068BCF8 jz 0x0068BD3F
                            if (c.eax != 0x6E3830C1u) {  // 0068BCFF jz 0x0068BD1E
                                if (c.eax != 0x6EF3F2D4u) goto loc_0068C39C;  // 0068BD06 jnz 0x0068C39C
                                c.edx = c.esp + 0xCu;  // 0068BD0C lea edx, [esp+0x0C]
                                Push(c, c.edx);  // 0068BD10 push edx
                                Push(c, c.ecx);  // 0068BD11 push ecx
                                c.eax = c.esp;  // 0068BD12 mov eax, esp
                                Push(c, 0x68B7F0u);  // 0068BD14 push 0x68B7F0
                                goto loc_0068C375;  // 0068BD19 jmp 0x0068C375
                            }
                            c.edx = R32(c.esp + 0x8u);  // 0068BD1E mov edx, [esp+0x08]
                            Push(c, c.ecx);  // 0068BD22 push ecx
                            c.eax = c.esp;  // 0068BD23 mov eax, esp
                            Push(c, 0x154990u);  // 0068BD25 push 0x154990
                            Push(c, 0x0u);  // 0068BD2A push 0x00
                            Push(c, 0x0u);  // 0068BD2C push 0x00
                            Push(c, 0x0u);  // 0068BD2E push 0x00
                            Push(c, 0x0u);  // 0068BD30 push 0x00
                            W32(c.eax, c.edx);  // 0068BD32 mov [eax], edx
                            CallAt(c, 0x0011A910, 0x0068BD39);  // 0068BD34 call 0x0011A910
                            c.esp = c.esp + 0x18u;  // 0068BD39 add esp, 0x18
                            SetLow8(c.eax, 0x1u);  // 0068BD3C mov al, 0x01
                            return Ret(c);  // 0068BD3E ret
                        }
                        Push(c, c.ecx);  // 0068BD3F push ecx
                        c.eax = c.esp;  // 0068BD40 mov eax, esp
                        Push(c, 0x668A80u);  // 0068BD42 push 0x668A80
                        goto loc_0068C3C8;  // 0068BD47 jmp 0x0068C3C8
                    }
                    if (c.eax != 0x752EFAB9u) {  // 0068BD51 jz 0x0068BD7F
                        if (c.eax != 0x75B21E35u) goto loc_0068C39C;  // 0068BD58 jnz 0x0068C39C
                        c.edx = R32(c.esp + 0x8u);  // 0068BD5E mov edx, [esp+0x08]
                        Push(c, c.ecx);  // 0068BD62 push ecx
                        c.eax = c.esp;  // 0068BD63 mov eax, esp
                        Push(c, 0x137D60u);  // 0068BD65 push 0x137D60
                        Push(c, 0x0u);  // 0068BD6A push 0x00
                        Push(c, 0x0u);  // 0068BD6C push 0x00
                        Push(c, 0x0u);  // 0068BD6E push 0x00
                        Push(c, 0x0u);  // 0068BD70 push 0x00
                        W32(c.eax, c.edx);  // 0068BD72 mov [eax], edx
                        CallAt(c, 0x0011A910, 0x0068BD79);  // 0068BD74 call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 0068BD79 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 0068BD7C mov al, 0x01
                        return Ret(c);  // 0068BD7E ret
                    }
                    c.eax = c.esp + 0xCu;  // 0068BD7F lea eax, [esp+0x0C]
                    Push(c, c.eax);  // 0068BD83 push eax
                    Push(c, c.ecx);  // 0068BD84 push ecx
                    c.eax = c.esp;  // 0068BD85 mov eax, esp
                    Push(c, 0x6685D0u);  // 0068BD87 push 0x6685D0
                    goto loc_0068C375;  // 0068BD8C jmp 0x0068C375
                }
                c.edx = c.esp + 0xCu;  // 0068BD91 lea edx, [esp+0x0C]
                Push(c, c.edx);  // 0068BD95 push edx
                Push(c, c.ecx);  // 0068BD96 push ecx
                c.eax = c.esp;  // 0068BD97 mov eax, esp
                Push(c, 0x19B760u);  // 0068BD99 push 0x19B760
                goto loc_0068C375;  // 0068BD9E jmp 0x0068C375
            }
            if (c.eax <= 0x7CCB6F06u) {  // 0068BDA8 jnbe 0x0068BE03
                if (c.eax != 0x7CCB6F06u) {  // 0068BDAA jz 0x0068BDF1
                    if (c.eax != 0x785BD504u) {  // 0068BDB1 jz 0x0068BDDF
                        if (c.eax != 0x7BDB8BFDu) goto loc_0068C39C;  // 0068BDB8 jnz 0x0068C39C
                        c.edx = R32(c.esp + 0x8u);  // 0068BDBE mov edx, [esp+0x08]
                        Push(c, c.ecx);  // 0068BDC2 push ecx
                        c.eax = c.esp;  // 0068BDC3 mov eax, esp
                        Push(c, 0x138BA0u);  // 0068BDC5 push 0x138BA0
                        Push(c, 0x0u);  // 0068BDCA push 0x00
                        Push(c, 0x0u);  // 0068BDCC push 0x00
                        Push(c, 0x0u);  // 0068BDCE push 0x00
                        Push(c, 0x0u);  // 0068BDD0 push 0x00
                        W32(c.eax, c.edx);  // 0068BDD2 mov [eax], edx
                        CallAt(c, 0x0011A910, 0x0068BDD9);  // 0068BDD4 call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 0068BDD9 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 0068BDDC mov al, 0x01
                        return Ret(c);  // 0068BDDE ret
                    }
                    c.eax = c.esp + 0xCu;  // 0068BDDF lea eax, [esp+0x0C]
                    Push(c, c.eax);  // 0068BDE3 push eax
                    Push(c, c.ecx);  // 0068BDE4 push ecx
                    c.eax = c.esp;  // 0068BDE5 mov eax, esp
                    Push(c, 0x667050u);  // 0068BDE7 push 0x667050
                    goto loc_0068C375;  // 0068BDEC jmp 0x0068C375
                }
                c.edx = c.esp + 0xCu;  // 0068BDF1 lea edx, [esp+0x0C]
                Push(c, c.edx);  // 0068BDF5 push edx
                Push(c, c.ecx);  // 0068BDF6 push ecx
                c.eax = c.esp;  // 0068BDF7 mov eax, esp
                Push(c, 0x665860u);  // 0068BDF9 push 0x665860
                goto loc_0068C375;  // 0068BDFE jmp 0x0068C375
            }
            if (c.eax != 0x7D48B756u) {  // 0068BE08 jz 0x0068BE27
                if (c.eax != 0x7F62B01Du) goto loc_0068C39C;  // 0068BE0F jnz 0x0068C39C
                c.edx = c.esp + 0xCu;  // 0068BE15 lea edx, [esp+0x0C]
                Push(c, c.edx);  // 0068BE19 push edx
                Push(c, c.ecx);  // 0068BE1A push ecx
                c.eax = c.esp;  // 0068BE1B mov eax, esp
                Push(c, 0x668240u);  // 0068BE1D push 0x668240
                goto loc_0068C375;  // 0068BE22 jmp 0x0068C375
            }
            c.edx = c.esp + 0xCu;  // 0068BE27 lea edx, [esp+0x0C]
            Push(c, c.edx);  // 0068BE2B push edx
            Push(c, c.ecx);  // 0068BE2C push ecx
            c.eax = c.esp;  // 0068BE2D mov eax, esp
            Push(c, 0x666FF0u);  // 0068BE2F push 0x666FF0
            goto loc_0068C375;  // 0068BE34 jmp 0x0068C375
        }
        c.edx = R32(c.esp + 0x8u);  // 0068BE39 mov edx, [esp+0x08]
        Push(c, c.ecx);  // 0068BE3D push ecx
        c.eax = c.esp;  // 0068BE3E mov eax, esp
        Push(c, 0x1BE170u);  // 0068BE40 push 0x1BE170
        Push(c, 0x0u);  // 0068BE45 push 0x00
        Push(c, 0x0u);  // 0068BE47 push 0x00
        Push(c, 0x0u);  // 0068BE49 push 0x00
        Push(c, 0x0u);  // 0068BE4B push 0x00
        W32(c.eax, c.edx);  // 0068BE4D mov [eax], edx
        CallAt(c, 0x0011A910, 0x0068BE54);  // 0068BE4F call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0068BE54 add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 0068BE57 mov al, 0x01
        return Ret(c);  // 0068BE59 ret
    }
    if (c.eax > 0xC3A3968Au) goto loc_0068C13E;  // 0068BE5F jnbe 0x0068C13E
    if (c.eax == 0xC3A3968Au) goto loc_0068C12C;  // 0068BE65 jz 0x0068C12C
    if (c.eax > 0xA2CA05C2u) goto loc_0068BFFB;  // 0068BE70 jnbe 0x0068BFFB
    if (c.eax == 0xA2CA05C2u) goto loc_0068BFE9;  // 0068BE76 jz 0x0068BFE9
    if (c.eax > 0x9B6266FAu) goto loc_0068BF58;  // 0068BE81 jnbe 0x0068BF58
    if (c.eax == 0x9B6266FAu) goto loc_0068BF46;  // 0068BE87 jz 0x0068BF46
    if (c.eax <= 0x9537FF97u) {  // 0068BE92 jnbe 0x0068BEED
        if (c.eax != 0x9537FF97u) {  // 0068BE94 jz 0x0068BECC
            if (c.eax != 0x8BA2CA74u) {  // 0068BE9B jz 0x0068BEBA
                if (c.eax != 0x92E8FEC2u) goto loc_0068C39C;  // 0068BEA2 jnz 0x0068C39C
                c.eax = c.esp + 0xCu;  // 0068BEA8 lea eax, [esp+0x0C]
                Push(c, c.eax);  // 0068BEAC push eax
                Push(c, c.ecx);  // 0068BEAD push ecx
                c.eax = c.esp;  // 0068BEAE mov eax, esp
                Push(c, 0x6670E0u);  // 0068BEB0 push 0x6670E0
                goto loc_0068C375;  // 0068BEB5 jmp 0x0068C375
            }
            c.edx = c.esp + 0xCu;  // 0068BEBA lea edx, [esp+0x0C]
            Push(c, c.edx);  // 0068BEBE push edx
            Push(c, c.ecx);  // 0068BEBF push ecx
            c.eax = c.esp;  // 0068BEC0 mov eax, esp
            Push(c, 0x668560u);  // 0068BEC2 push 0x668560
            goto loc_0068C375;  // 0068BEC7 jmp 0x0068C375
        }
        c.edx = R32(c.esp + 0x8u);  // 0068BECC mov edx, [esp+0x08]
        Push(c, c.ecx);  // 0068BED0 push ecx
        c.eax = c.esp;  // 0068BED1 mov eax, esp
        Push(c, 0x120E40u);  // 0068BED3 push 0x120E40
        Push(c, 0x0u);  // 0068BED8 push 0x00
        Push(c, 0x0u);  // 0068BEDA push 0x00
        Push(c, 0x0u);  // 0068BEDC push 0x00
        Push(c, 0x0u);  // 0068BEDE push 0x00
        W32(c.eax, c.edx);  // 0068BEE0 mov [eax], edx
        CallAt(c, 0x0011A910, 0x0068BEE7);  // 0068BEE2 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 0068BEE7 add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 0068BEEA mov al, 0x01
        return Ret(c);  // 0068BEEC ret
    }
    if (c.eax == 0x95CB3FA7u) goto loc_0068BF34;  // 0068BEF2 jz 0x0068BF34
    if (c.eax != 0x9AF90F54u) goto loc_0068C39C;  // 0068BEF9 jnz 0x0068C39C
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 0068BEFF cvttss2si eax, [esp+0x14]
    c.ecx = c.esp + 0xCu;  // 0068BF05 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0068BF09 push ecx
    c.edx = c.esp + 0x8u;  // 0068BF0A lea edx, [esp+0x08]
    Push(c, c.edx);  // 0068BF0E push edx
    Push(c, c.ecx);  // 0068BF0F push ecx
    c.ecx = R32(c.esp + 0x14u);  // 0068BF10 mov ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 0068BF14 mov [esp+0x10], eax
    c.eax = c.esp;  // 0068BF18 mov eax, esp
    W32(c.eax, c.ecx);  // 0068BF1A mov [eax], ecx
    Push(c, 0x19B390u);  // 0068BF1C push 0x19B390
loc_0068BF21:
    Push(c, 0x0u);  // 0068BF21 push 0x00
    Push(c, 0x0u);  // 0068BF23 push 0x00
    Push(c, 0x0u);  // 0068BF25 push 0x00
    Push(c, 0x0u);  // 0068BF27 push 0x00
    CallAt(c, 0x0045BBB0, 0x0068BF2E);  // 0068BF29 call 0x0045BBB0
    c.esp = c.esp + 0x20u;  // 0068BF2E add esp, 0x20
    SetLow8(c.eax, 0x1u);  // 0068BF31 mov al, 0x01
    return Ret(c);  // 0068BF33 ret
loc_0068BF34:
    c.edx = c.esp + 0xCu;  // 0068BF34 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0068BF38 push edx
    Push(c, c.ecx);  // 0068BF39 push ecx
    c.eax = c.esp;  // 0068BF3A mov eax, esp
    Push(c, 0x668530u);  // 0068BF3C push 0x668530
    goto loc_0068C375;  // 0068BF41 jmp 0x0068C375
loc_0068BF46:
    c.edx = c.esp + 0xCu;  // 0068BF46 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0068BF4A push edx
    Push(c, c.ecx);  // 0068BF4B push ecx
    c.eax = c.esp;  // 0068BF4C mov eax, esp
    Push(c, 0x6683C0u);  // 0068BF4E push 0x6683C0
    goto loc_0068C375;  // 0068BF53 jmp 0x0068C375
loc_0068BF58:
    if (c.eax <= 0xA1859115u) {  // 0068BF5D jnbe 0x0068BFB3
        if (c.eax != 0xA1859115u) {  // 0068BF5F jz 0x0068BFA1
            if (c.eax != 0x9B91BB86u) {  // 0068BF66 jz 0x0068BF94
                if (c.eax != 0x9EECE3FEu) goto loc_0068C39C;  // 0068BF6D jnz 0x0068C39C
                c.edx = R32(c.esp + 0x8u);  // 0068BF73 mov edx, [esp+0x08]
                Push(c, c.ecx);  // 0068BF77 push ecx
                c.eax = c.esp;  // 0068BF78 mov eax, esp
                Push(c, 0x14F000u);  // 0068BF7A push 0x14F000
                Push(c, 0x0u);  // 0068BF7F push 0x00
                Push(c, 0x0u);  // 0068BF81 push 0x00
                Push(c, 0x0u);  // 0068BF83 push 0x00
                Push(c, 0x0u);  // 0068BF85 push 0x00
                W32(c.eax, c.edx);  // 0068BF87 mov [eax], edx
                CallAt(c, 0x0011A910, 0x0068BF8E);  // 0068BF89 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 0068BF8E add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 0068BF91 mov al, 0x01
                return Ret(c);  // 0068BF93 ret
            }
            Push(c, c.ecx);  // 0068BF94 push ecx
            c.eax = c.esp;  // 0068BF95 mov eax, esp
            Push(c, 0x67CBE0u);  // 0068BF97 push 0x67CBE0
            goto loc_0068C3C8;  // 0068BF9C jmp 0x0068C3C8
        }
        c.edx = c.esp + 0xCu;  // 0068BFA1 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0068BFA5 push edx
        Push(c, c.ecx);  // 0068BFA6 push ecx
        c.eax = c.esp;  // 0068BFA7 mov eax, esp
        Push(c, 0x665890u);  // 0068BFA9 push 0x665890
        goto loc_0068C375;  // 0068BFAE jmp 0x0068C375
    }
    if (c.eax != 0xA2CA05C0u) {  // 0068BFB8 jz 0x0068BFD7
        if (c.eax != 0xA2CA05C1u) goto loc_0068C39C;  // 0068BFBF jnz 0x0068C39C
        c.edx = c.esp + 0xCu;  // 0068BFC5 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0068BFC9 push edx
        Push(c, c.ecx);  // 0068BFCA push ecx
        c.eax = c.esp;  // 0068BFCB mov eax, esp
        Push(c, 0x667440u);  // 0068BFCD push 0x667440
        goto loc_0068C375;  // 0068BFD2 jmp 0x0068C375
    }
    c.edx = c.esp + 0xCu;  // 0068BFD7 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0068BFDB push edx
    Push(c, c.ecx);  // 0068BFDC push ecx
    c.eax = c.esp;  // 0068BFDD mov eax, esp
    Push(c, 0x667470u);  // 0068BFDF push 0x667470
    goto loc_0068C375;  // 0068BFE4 jmp 0x0068C375
loc_0068BFE9:
    c.edx = c.esp + 0xCu;  // 0068BFE9 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0068BFED push edx
    Push(c, c.ecx);  // 0068BFEE push ecx
    c.eax = c.esp;  // 0068BFEF mov eax, esp
    Push(c, 0x667410u);  // 0068BFF1 push 0x667410
    goto loc_0068C375;  // 0068BFF6 jmp 0x0068C375
loc_0068BFFB:
    if (c.eax <= 0xB01F9AA4u) {  // 0068C000 jnbe 0x0068C0A5
        if (c.eax != 0xB01F9AA4u) {  // 0068C006 jz 0x0068C093
            if (c.eax <= 0xA628C7BCu) {  // 0068C011 jnbe 0x0068C05D
                if (c.eax != 0xA628C7BCu) {  // 0068C013 jz 0x0068C04B
                    if (c.eax != 0xA2CA05C7u) {  // 0068C01A jz 0x0068C039
                        if (c.eax != 0xA2F906ABu) goto loc_0068C39C;  // 0068C021 jnz 0x0068C39C
                        c.edx = c.esp + 0xCu;  // 0068C027 lea edx, [esp+0x0C]
                        Push(c, c.edx);  // 0068C02B push edx
                        Push(c, c.ecx);  // 0068C02C push ecx
                        c.eax = c.esp;  // 0068C02D mov eax, esp
                        Push(c, 0x668750u);  // 0068C02F push 0x668750
                        goto loc_0068C375;  // 0068C034 jmp 0x0068C375
                    }
                    c.edx = c.esp + 0xCu;  // 0068C039 lea edx, [esp+0x0C]
                    Push(c, c.edx);  // 0068C03D push edx
                    Push(c, c.ecx);  // 0068C03E push ecx
                    c.eax = c.esp;  // 0068C03F mov eax, esp
                    Push(c, 0x6674A0u);  // 0068C041 push 0x6674A0
                    goto loc_0068C375;  // 0068C046 jmp 0x0068C375
                }
                c.edx = c.esp + 0xCu;  // 0068C04B lea edx, [esp+0x0C]
                Push(c, c.edx);  // 0068C04F push edx
                Push(c, c.ecx);  // 0068C050 push ecx
                c.eax = c.esp;  // 0068C051 mov eax, esp
                Push(c, 0x668420u);  // 0068C053 push 0x668420
                goto loc_0068C375;  // 0068C058 jmp 0x0068C375
            }
            if (c.eax != 0xAA4777A7u) {  // 0068C062 jz 0x0068C081
                if (c.eax != 0xADBE0D94u) goto loc_0068C39C;  // 0068C069 jnz 0x0068C39C
                c.edx = c.esp + 0xCu;  // 0068C06F lea edx, [esp+0x0C]
                Push(c, c.edx);  // 0068C073 push edx
                Push(c, c.ecx);  // 0068C074 push ecx
                c.eax = c.esp;  // 0068C075 mov eax, esp
                Push(c, 0x181CF0u);  // 0068C077 push 0x181CF0
                goto loc_0068C375;  // 0068C07C jmp 0x0068C375
            }
            c.edx = c.esp + 0xCu;  // 0068C081 lea edx, [esp+0x0C]
            Push(c, c.edx);  // 0068C085 push edx
            Push(c, c.ecx);  // 0068C086 push ecx
            c.eax = c.esp;  // 0068C087 mov eax, esp
            Push(c, 0x666F60u);  // 0068C089 push 0x666F60
            goto loc_0068C375;  // 0068C08E jmp 0x0068C375
        }
        c.edx = c.esp + 0xCu;  // 0068C093 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0068C097 push edx
        Push(c, c.ecx);  // 0068C098 push ecx
        c.eax = c.esp;  // 0068C099 mov eax, esp
        Push(c, 0x686CF0u);  // 0068C09B push 0x686CF0
        goto loc_0068C375;  // 0068C0A0 jmp 0x0068C375
    }
    if (c.eax <= 0xB6EC79A2u) {  // 0068C0AA jnbe 0x0068C0F6
        if (c.eax != 0xB6EC79A2u) {  // 0068C0AC jz 0x0068C0E4
            if (c.eax != 0xB2262F09u) {  // 0068C0B3 jz 0x0068C0D2
                if (c.eax != 0xB43563CFu) goto loc_0068C39C;  // 0068C0BA jnz 0x0068C39C
                c.edx = c.esp + 0xCu;  // 0068C0C0 lea edx, [esp+0x0C]
                Push(c, c.edx);  // 0068C0C4 push edx
                Push(c, c.ecx);  // 0068C0C5 push ecx
                c.eax = c.esp;  // 0068C0C6 mov eax, esp
                Push(c, 0x665770u);  // 0068C0C8 push 0x665770
                goto loc_0068C375;  // 0068C0CD jmp 0x0068C375
            }
            c.edx = c.esp + 0xCu;  // 0068C0D2 lea edx, [esp+0x0C]
            Push(c, c.edx);  // 0068C0D6 push edx
            Push(c, c.ecx);  // 0068C0D7 push ecx
            c.eax = c.esp;  // 0068C0D8 mov eax, esp
            Push(c, 0x6656B0u);  // 0068C0DA push 0x6656B0
            goto loc_0068C375;  // 0068C0DF jmp 0x0068C375
        }
        c.edx = c.esp + 0xCu;  // 0068C0E4 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0068C0E8 push edx
        Push(c, c.ecx);  // 0068C0E9 push ecx
        c.eax = c.esp;  // 0068C0EA mov eax, esp
        Push(c, 0x666F30u);  // 0068C0EC push 0x666F30
        goto loc_0068C375;  // 0068C0F1 jmp 0x0068C375
    }
    if (c.eax != 0xBA415588u) {  // 0068C0FB jz 0x0068C11A
        if (c.eax != 0xBCCEB5BEu) goto loc_0068C39C;  // 0068C102 jnz 0x0068C39C
        c.edx = c.esp + 0xCu;  // 0068C108 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0068C10C push edx
        Push(c, c.ecx);  // 0068C10D push ecx
        c.eax = c.esp;  // 0068C10E mov eax, esp
        Push(c, 0x668390u);  // 0068C110 push 0x668390
        goto loc_0068C375;  // 0068C115 jmp 0x0068C375
    }
    c.edx = c.esp + 0xCu;  // 0068C11A lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0068C11E push edx
    Push(c, c.ecx);  // 0068C11F push ecx
    c.eax = c.esp;  // 0068C120 mov eax, esp
    Push(c, 0x665620u);  // 0068C122 push 0x665620
    goto loc_0068C375;  // 0068C127 jmp 0x0068C375
loc_0068C12C:
    c.edx = c.esp + 0xCu;  // 0068C12C lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0068C130 push edx
    Push(c, c.ecx);  // 0068C131 push ecx
    c.eax = c.esp;  // 0068C132 mov eax, esp
    Push(c, 0x18C0B0u);  // 0068C134 push 0x18C0B0
    goto loc_0068C375;  // 0068C139 jmp 0x0068C375
loc_0068C13E:
    if (c.eax <= 0xE505902Du) {  // 0068C143 jnbe 0x0068C292
        if (c.eax != 0xE505902Du) {  // 0068C149 jz 0x0068C280
            if (c.eax <= 0xD9CBC201u) {  // 0068C154 jnbe 0x0068C1F9
                if (c.eax != 0xD9CBC201u) {  // 0068C15A jz 0x0068C1E7
                    if (c.eax <= 0xC69C333Eu) {  // 0068C165 jnbe 0x0068C1B1
                        if (c.eax != 0xC69C333Eu) {  // 0068C167 jz 0x0068C19F
                            if (c.eax != 0xC5195917u) {  // 0068C16E jz 0x0068C18D
                                if (c.eax != 0xC54DC128u) goto loc_0068C39C;  // 0068C175 jnz 0x0068C39C
                                c.edx = c.esp + 0xCu;  // 0068C17B lea edx, [esp+0x0C]
                                Push(c, c.edx);  // 0068C17F push edx
                                Push(c, c.ecx);  // 0068C180 push ecx
                                c.eax = c.esp;  // 0068C181 mov eax, esp
                                Push(c, 0x665650u);  // 0068C183 push 0x665650
                                goto loc_0068C375;  // 0068C188 jmp 0x0068C375
                            }
                            c.edx = c.esp + 0xCu;  // 0068C18D lea edx, [esp+0x0C]
                            Push(c, c.edx);  // 0068C191 push edx
                            Push(c, c.ecx);  // 0068C192 push ecx
                            c.eax = c.esp;  // 0068C193 mov eax, esp
                            Push(c, 0x668450u);  // 0068C195 push 0x668450
                            goto loc_0068C375;  // 0068C19A jmp 0x0068C375
                        }
                        c.edx = c.esp + 0xCu;  // 0068C19F lea edx, [esp+0x0C]
                        Push(c, c.edx);  // 0068C1A3 push edx
                        Push(c, c.ecx);  // 0068C1A4 push ecx
                        c.eax = c.esp;  // 0068C1A5 mov eax, esp
                        Push(c, 0x666FC0u);  // 0068C1A7 push 0x666FC0
                        goto loc_0068C375;  // 0068C1AC jmp 0x0068C375
                    }
                    if (c.eax != 0xC7B9F1E6u) {  // 0068C1B6 jz 0x0068C1D5
                        if (c.eax != 0xC7BFCC8Bu) goto loc_0068C39C;  // 0068C1BD jnz 0x0068C39C
                        c.edx = c.esp + 0xCu;  // 0068C1C3 lea edx, [esp+0x0C]
                        Push(c, c.edx);  // 0068C1C7 push edx
                        Push(c, c.ecx);  // 0068C1C8 push ecx
                        c.eax = c.esp;  // 0068C1C9 mov eax, esp
                        Push(c, 0x6655F0u);  // 0068C1CB push 0x6655F0
                        goto loc_0068C375;  // 0068C1D0 jmp 0x0068C375
                    }
                    c.edx = c.esp + 0xCu;  // 0068C1D5 lea edx, [esp+0x0C]
                    Push(c, c.edx);  // 0068C1D9 push edx
                    Push(c, c.ecx);  // 0068C1DA push ecx
                    c.eax = c.esp;  // 0068C1DB mov eax, esp
                    Push(c, 0x667020u);  // 0068C1DD push 0x667020
                    goto loc_0068C375;  // 0068C1E2 jmp 0x0068C375
                }
                c.edx = c.esp + 0xCu;  // 0068C1E7 lea edx, [esp+0x0C]
                Push(c, c.edx);  // 0068C1EB push edx
                Push(c, c.ecx);  // 0068C1EC push ecx
                c.eax = c.esp;  // 0068C1ED mov eax, esp
                Push(c, 0x668600u);  // 0068C1EF push 0x668600
                goto loc_0068C375;  // 0068C1F4 jmp 0x0068C375
            }
            if (c.eax <= 0xE2262F5Au) {  // 0068C1FE jnbe 0x0068C24A
                if (c.eax != 0xE2262F5Au) {  // 0068C200 jz 0x0068C238
                    if (c.eax != 0xE164BD21u) {  // 0068C207 jz 0x0068C226
                        if (c.eax != 0xE2262F59u) goto loc_0068C39C;  // 0068C20E jnz 0x0068C39C
                        c.edx = c.esp + 0xCu;  // 0068C214 lea edx, [esp+0x0C]
                        Push(c, c.edx);  // 0068C218 push edx
                        Push(c, c.ecx);  // 0068C219 push ecx
                        c.eax = c.esp;  // 0068C21A mov eax, esp
                        Push(c, 0x668270u);  // 0068C21C push 0x668270
                        goto loc_0068C375;  // 0068C221 jmp 0x0068C375
                    }
                    c.edx = c.esp + 0xCu;  // 0068C226 lea edx, [esp+0x0C]
                    Push(c, c.edx);  // 0068C22A push edx
                    Push(c, c.ecx);  // 0068C22B push ecx
                    c.eax = c.esp;  // 0068C22C mov eax, esp
                    Push(c, 0x6670B0u);  // 0068C22E push 0x6670B0
                    goto loc_0068C375;  // 0068C233 jmp 0x0068C375
                }
                c.edx = c.esp + 0xCu;  // 0068C238 lea edx, [esp+0x0C]
                Push(c, c.edx);  // 0068C23C push edx
                Push(c, c.ecx);  // 0068C23D push ecx
                c.eax = c.esp;  // 0068C23E mov eax, esp
                Push(c, 0x6682A0u);  // 0068C240 push 0x6682A0
                goto loc_0068C375;  // 0068C245 jmp 0x0068C375
            }
            if (c.eax != 0xE2262F5Cu) {  // 0068C24F jz 0x0068C26E
                if (c.eax != 0xE2262F5Du) goto loc_0068C39C;  // 0068C256 jnz 0x0068C39C
                c.edx = c.esp + 0xCu;  // 0068C25C lea edx, [esp+0x0C]
                Push(c, c.edx);  // 0068C260 push edx
                Push(c, c.ecx);  // 0068C261 push ecx
                c.eax = c.esp;  // 0068C262 mov eax, esp
                Push(c, 0x668330u);  // 0068C264 push 0x668330
                goto loc_0068C375;  // 0068C269 jmp 0x0068C375
            }
            c.edx = c.esp + 0xCu;  // 0068C26E lea edx, [esp+0x0C]
            Push(c, c.edx);  // 0068C272 push edx
            Push(c, c.ecx);  // 0068C273 push ecx
            c.eax = c.esp;  // 0068C274 mov eax, esp
            Push(c, 0x668300u);  // 0068C276 push 0x668300
            goto loc_0068C375;  // 0068C27B jmp 0x0068C375
        }
        c.edx = c.esp + 0xCu;  // 0068C280 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0068C284 push edx
        Push(c, c.ecx);  // 0068C285 push ecx
        c.eax = c.esp;  // 0068C286 mov eax, esp
        Push(c, 0x668480u);  // 0068C288 push 0x668480
        goto loc_0068C375;  // 0068C28D jmp 0x0068C375
    }
    if (c.eax <= 0xF4514F42u) {  // 0068C297 jnbe 0x0068C333
        if (c.eax != 0xF4514F42u) {  // 0068C29D jz 0x0068C324
            if (c.eax <= 0xF3DFD8AEu) {  // 0068C2A8 jnbe 0x0068C2F4
                if (c.eax != 0xF3DFD8AEu) {  // 0068C2AA jz 0x0068C2E2
                    if (c.eax != 0xE505902Eu) {  // 0068C2B1 jz 0x0068C2D0
                        if (c.eax != 0xE505902Fu) goto loc_0068C39C;  // 0068C2B8 jnz 0x0068C39C
                        c.edx = c.esp + 0xCu;  // 0068C2BE lea edx, [esp+0x0C]
                        Push(c, c.edx);  // 0068C2C2 push edx
                        Push(c, c.ecx);  // 0068C2C3 push ecx
                        c.eax = c.esp;  // 0068C2C4 mov eax, esp
                        Push(c, 0x668500u);  // 0068C2C6 push 0x668500
                        goto loc_0068C375;  // 0068C2CB jmp 0x0068C375
                    }
                    c.edx = c.esp + 0xCu;  // 0068C2D0 lea edx, [esp+0x0C]
                    Push(c, c.edx);  // 0068C2D4 push edx
                    Push(c, c.ecx);  // 0068C2D5 push ecx
                    c.eax = c.esp;  // 0068C2D6 mov eax, esp
                    Push(c, 0x6684D0u);  // 0068C2D8 push 0x6684D0
                    goto loc_0068C375;  // 0068C2DD jmp 0x0068C375
                }
                c.edx = c.esp + 0xCu;  // 0068C2E2 lea edx, [esp+0x0C]
                Push(c, c.edx);  // 0068C2E6 push edx
                Push(c, c.ecx);  // 0068C2E7 push ecx
                c.eax = c.esp;  // 0068C2E8 mov eax, esp
                Push(c, 0x668210u);  // 0068C2EA push 0x668210
                goto loc_0068C375;  // 0068C2EF jmp 0x0068C375
            }
            if (c.eax != 0xF4514F40u) {  // 0068C2F9 jz 0x0068C315
                if (c.eax != 0xF4514F41u) goto loc_0068C39C;  // 0068C300 jnz 0x0068C39C
                c.edx = c.esp + 0xCu;  // 0068C306 lea edx, [esp+0x0C]
                Push(c, c.edx);  // 0068C30A push edx
                Push(c, c.ecx);  // 0068C30B push ecx
                c.eax = c.esp;  // 0068C30C mov eax, esp
                Push(c, 0x664B50u);  // 0068C30E push 0x664B50
                goto loc_0068C375;  // 0068C313 jmp 0x0068C375
            }
            c.edx = c.esp + 0xCu;  // 0068C315 lea edx, [esp+0x0C]
            Push(c, c.edx);  // 0068C319 push edx
            Push(c, c.ecx);  // 0068C31A push ecx
            c.eax = c.esp;  // 0068C31B mov eax, esp
            Push(c, 0x664B80u);  // 0068C31D push 0x664B80
            goto loc_0068C375;  // 0068C322 jmp 0x0068C375
        }
        c.edx = c.esp + 0xCu;  // 0068C324 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0068C328 push edx
        Push(c, c.ecx);  // 0068C329 push ecx
        c.eax = c.esp;  // 0068C32A mov eax, esp
        Push(c, 0x664AF0u);  // 0068C32C push 0x664AF0
        goto loc_0068C375;  // 0068C331 jmp 0x0068C375
    }
    if (c.eax > 0xFD11CF6Au) goto loc_0068C38E;  // 0068C338 jnbe 0x0068C38E
    if (c.eax != 0xFD11CF6Au) {  // 0068C33A jz 0x0068C368
        if (c.eax != 0xF5A3389Eu) {  // 0068C341 jz 0x0068C359
            if (c.eax != 0xFC24251Au) goto loc_0068C39C;  // 0068C348 jnz 0x0068C39C
            c.edx = c.esp + 0xCu;  // 0068C34A lea edx, [esp+0x0C]
            Push(c, c.edx);  // 0068C34E push edx
            Push(c, c.ecx);  // 0068C34F push ecx
            c.eax = c.esp;  // 0068C350 mov eax, esp
            Push(c, 0x6675F0u);  // 0068C352 push 0x6675F0
            goto loc_0068C375;  // 0068C357 jmp 0x0068C375
        }
        c.edx = c.esp + 0xCu;  // 0068C359 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0068C35D push edx
        Push(c, c.ecx);  // 0068C35E push ecx
        c.eax = c.esp;  // 0068C35F mov eax, esp
        Push(c, 0x667560u);  // 0068C361 push 0x667560
        goto loc_0068C375;  // 0068C366 jmp 0x0068C375
    }
    c.edx = c.esp + 0xCu;  // 0068C368 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0068C36C push edx
    Push(c, c.ecx);  // 0068C36D push ecx
    c.eax = c.esp;  // 0068C36E mov eax, esp
    Push(c, 0x6675C0u);  // 0068C370 push 0x6675C0
loc_0068C375:
    c.ecx = R32(c.esp + 0x14u);  // 0068C375 mov ecx, [esp+0x14]
    Push(c, 0x0u);  // 0068C379 push 0x00
    Push(c, 0x0u);  // 0068C37B push 0x00
    Push(c, 0x0u);  // 0068C37D push 0x00
    Push(c, 0x0u);  // 0068C37F push 0x00
    W32(c.eax, c.ecx);  // 0068C381 mov [eax], ecx
    CallAt(c, 0x0045A6D0, 0x0068C388);  // 0068C383 call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 0068C388 add esp, 0x1C
    SetLow8(c.eax, 0x1u);  // 0068C38B mov al, 0x01
    return Ret(c);  // 0068C38D ret
loc_0068C38E:
    if (c.eax == 0xFEB3A855u) goto loc_0068C3C0;  // 0068C393 jz 0x0068C3C0
    if (c.eax == 0xFF04651Eu) goto loc_0068C39F;  // 0068C39A jz 0x0068C39F
loc_0068C39C:
    SetLow8(c.eax, 0u);  // 0068C39C xor al, al
    return Ret(c);  // 0068C39E ret
loc_0068C39F:
    c.edx = R32(c.esp + 0x8u);  // 0068C39F mov edx, [esp+0x08]
    Push(c, c.ecx);  // 0068C3A3 push ecx
    c.eax = c.esp;  // 0068C3A4 mov eax, esp
    Push(c, 0x122CF0u);  // 0068C3A6 push 0x122CF0
    Push(c, 0x0u);  // 0068C3AB push 0x00
    Push(c, 0x0u);  // 0068C3AD push 0x00
    Push(c, 0x0u);  // 0068C3AF push 0x00
    Push(c, 0x0u);  // 0068C3B1 push 0x00
    W32(c.eax, c.edx);  // 0068C3B3 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0068C3BA);  // 0068C3B5 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0068C3BA add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 0068C3BD mov al, 0x01
    return Ret(c);  // 0068C3BF ret
loc_0068C3C0:
    Push(c, c.ecx);  // 0068C3C0 push ecx
    c.eax = c.esp;  // 0068C3C1 mov eax, esp
    Push(c, 0x120B00u);  // 0068C3C3 push 0x120B00
loc_0068C3C8:
    c.ecx = R32(c.esp + 0x10u);  // 0068C3C8 mov ecx, [esp+0x10]
    Push(c, 0x0u);  // 0068C3CC push 0x00
    Push(c, 0x0u);  // 0068C3CE push 0x00
    Push(c, 0x0u);  // 0068C3D0 push 0x00
    Push(c, 0x0u);  // 0068C3D2 push 0x00
    W32(c.eax, c.ecx);  // 0068C3D4 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0068C3DB);  // 0068C3D6 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0068C3DB add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 0068C3DE mov al, 0x01
    return Ret(c);  // 0068C3E0 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0066A1B0) { decomp::BroLvl_troina_SetupSquadNames(ctx); }
DECOMP_FUNC(00681440) { decomp::BroLvl_troina_GetFunctionByHash(ctx); }
DECOMP_FUNC(0068B870) { decomp::LevelScript_troina_CallFunctionByHash(ctx); }
