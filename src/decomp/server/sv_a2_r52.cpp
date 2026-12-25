// server / sv, agent 2 round 52: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;


// SV_Map_f (002F3F40): the map command: the mission number from the name, its loading movie or screen, a save's header read for save/ names, the skill, then the level started (0x2F3140) and sv_cheats set for devmap
void SV_Map_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002F3F40 push ebp
    c.ebp = c.esp;  // 002F3F41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 002F3F43 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x208u;  // 002F3F46 sub esp, 0x208
    ua = R32(0x934248u); ub = 0x1u;
    Push(c, c.ebx);  // 002F3F53 push ebx
    Push(c, c.ebp);  // 002F3F54 push ebp
    Push(c, c.esi);  // 002F3F55 push esi
    Push(c, c.edi);  // 002F3F56 push edi
    if (ua <= ub) {  // 002F3F57 jnbe 0x002F3F60
        c.ebp = 0x82DFEBu;  // 002F3F59 mov ebp, 0x82DFEB
        goto loc_002F3F6E;  // 002F3F5E jmp 0x002F3F6E
    }
    c.ebp = R32(0x92DF94u);  // 002F3F60 mov ebp, [0x0092DF94]
    if (c.ebp == 0) goto loc_002F43F1;  // 002F3F68 jz 0x002F43F1
loc_002F3F6E:
    c.eax = R32(0x93F800u);  // 002F3F6E mov eax, [0x0093F800]
    c.eax = R32(c.eax + 0x20u);  // 002F3F73 mov eax, [eax+0x20]
    if (c.eax != 0) {  // 002F3F78 jz 0x002F3F83
        if (c.eax != 0x2u) goto loc_002F43F1;  // 002F3F7D jnz 0x002F43F1
    }
    c.edx = c.esp + 0x18u;  // 002F3F83 lea edx, [esp+0x18]
    c.eax = c.ebp;  // 002F3F87 mov eax, ebp
    c.edx = c.edx - c.ebp;  // 002F3F89 sub edx, ebp
    goto loc_002F3F90;  // 002F3F8B jmp 0x002F3F90
loc_002F3F90:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002F3F90 mov cl, byte ptr [eax]
    W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 002F3F92 mov byte ptr [edx+eax*1], cl
    c.eax = c.eax + 1u;  // 002F3F95 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002F3F90;  // 002F3F98 jnz 0x002F3F90
    c.edi = c.esp + 0x18u;  // 002F3F9A lea edi, [esp+0x18]
    CallAt(c, 0x002A9540, 0x002F3FA3);  // 002F3F9E call 0x002A9540
    c.ebx = R32(0x95F4C4u);  // 002F3FA3 mov ebx, [0x0095F4C4]
    CallAt(c, 0x002C8D60, 0x002F3FAE);  // 002F3FA9 call 0x002C8D60
    SetLow8(c.eax, uint32_t(R8(0x940178u)));  // 002F3FAE mov al, byte ptr [0x00940178]
    if ((c.eax & 0xFF) != 0) goto loc_002F4018;  // 002F3FB5 jnz 0x002F4018
    Push(c, 0xCu);  // 002F3FB7 push 0x0C
    Push(c, 0x82BC60u);  // 002F3FB9 push 0x82BC60
    Push(c, c.ebp);  // 002F3FBE push ebp
    CallAt(c, 0x001F1486, 0x002F3FC4);  // 002F3FBF call 0x001F1486
    c.esp = c.esp + 0xCu;  // 002F3FC4 add esp, 0x0C
    if (c.eax == 0) {  // 002F3FC9 jnz 0x002F3FD7
        CallAt(c, 0x0032EAC0, 0x002F3FD0);  // 002F3FCB call 0x0032EAC0
        c.esi = 0x82BA24u;  // 002F3FD0 mov esi, 0x82BA24
        goto loc_002F400B;  // 002F3FD5 jmp 0x002F400B
    }
    Push(c, 0xCu);  // 002F3FD7 push 0x0C
    Push(c, 0x82BC34u);  // 002F3FD9 push 0x82BC34
    Push(c, c.ebp);  // 002F3FDE push ebp
    CallAt(c, 0x001F1486, 0x002F3FE4);  // 002F3FDF call 0x001F1486
    c.esp = c.esp + 0xCu;  // 002F3FE4 add esp, 0x0C
    if (c.eax == 0) {  // 002F3FE9 jnz 0x002F3FF2
        c.esi = 0x82BA18u;  // 002F3FEB mov esi, 0x82BA18
        goto loc_002F400B;  // 002F3FF0 jmp 0x002F400B
    }
    Push(c, 0xCu);  // 002F3FF2 push 0x0C
    Push(c, 0x82BCC0u);  // 002F3FF4 push 0x82BCC0
    Push(c, c.ebp);  // 002F3FF9 push ebp
    CallAt(c, 0x001F1486, 0x002F3FFF);  // 002F3FFA call 0x001F1486
    c.esp = c.esp + 0xCu;  // 002F3FFF add esp, 0x0C
    if (c.eax != 0) goto loc_002F4018;  // 002F4004 jnz 0x002F4018
    c.esi = 0x82BA0Cu;  // 002F4006 mov esi, 0x82BA0C
loc_002F400B:
    Push(c, 0x82DFEBu);  // 002F400B push 0x82DFEB
    CallAt(c, 0x00332230, 0x002F4015);  // 002F4010 call 0x00332230
    c.esp = c.esp + 0x4u;  // 002F4015 add esp, 0x04
loc_002F4018:
    Push(c, 0xCu);  // 002F4018 push 0x0C
    Push(c, 0x8325D0u);  // 002F401A push 0x8325D0
    Push(c, c.ebp);  // 002F401F push ebp
    CallAt(c, 0x001F1486, 0x002F4025);  // 002F4020 call 0x001F1486
    c.esp = c.esp + 0xCu;  // 002F4025 add esp, 0x0C
    if (c.eax == 0) {  // 002F402A jnz 0x002F4036
        W32(0x8DCE48u, c.eax);  // 002F402C mov [0x008DCE48], eax
        goto loc_002F41F6;  // 002F4031 jmp 0x002F41F6
    }
    Push(c, 0xCu);  // 002F4036 push 0x0C
    Push(c, 0x82BC60u);  // 002F4038 push 0x82BC60
    Push(c, c.ebp);  // 002F403D push ebp
    CallAt(c, 0x001F1486, 0x002F4043);  // 002F403E call 0x001F1486
    c.esp = c.esp + 0xCu;  // 002F4043 add esp, 0x0C
    if (c.eax == 0) {  // 002F4048 jnz 0x002F4059
        c.eax = 0x1u;  // 002F404A mov eax, 0x01
        W32(0x8DCE48u, c.eax);  // 002F404F mov [0x008DCE48], eax
        goto loc_002F41F6;  // 002F4054 jmp 0x002F41F6
    }
    Push(c, 0xCu);  // 002F4059 push 0x0C
    Push(c, 0x833FD8u);  // 002F405B push 0x833FD8
    Push(c, c.ebp);  // 002F4060 push ebp
    CallAt(c, 0x001F1486, 0x002F4066);  // 002F4061 call 0x001F1486
    c.esp = c.esp + 0xCu;  // 002F4066 add esp, 0x0C
    if (c.eax == 0) {  // 002F406B jnz 0x002F407C
        c.eax = 0x2u;  // 002F406D mov eax, 0x02
        W32(0x8DCE48u, c.eax);  // 002F4072 mov [0x008DCE48], eax
        goto loc_002F41F6;  // 002F4077 jmp 0x002F41F6
    }
    Push(c, 0xCu);  // 002F407C push 0x0C
    Push(c, 0x82BC48u);  // 002F407E push 0x82BC48
    Push(c, c.ebp);  // 002F4083 push ebp
    CallAt(c, 0x001F1486, 0x002F4089);  // 002F4084 call 0x001F1486
    c.esp = c.esp + 0xCu;  // 002F4089 add esp, 0x0C
    if (c.eax == 0) {  // 002F408E jnz 0x002F409F
        c.eax = 0x3u;  // 002F4090 mov eax, 0x03
        W32(0x8DCE48u, c.eax);  // 002F4095 mov [0x008DCE48], eax
        goto loc_002F41F6;  // 002F409A jmp 0x002F41F6
    }
    Push(c, 0xCu);  // 002F409F push 0x0C
    Push(c, 0x82BC3Cu);  // 002F40A1 push 0x82BC3C
    Push(c, c.ebp);  // 002F40A6 push ebp
    CallAt(c, 0x001F1486, 0x002F40AC);  // 002F40A7 call 0x001F1486
    c.esp = c.esp + 0xCu;  // 002F40AC add esp, 0x0C
    if (c.eax == 0) {  // 002F40B1 jnz 0x002F40C2
        c.eax = 0x4u;  // 002F40B3 mov eax, 0x04
        W32(0x8DCE48u, c.eax);  // 002F40B8 mov [0x008DCE48], eax
        goto loc_002F41F6;  // 002F40BD jmp 0x002F41F6
    }
    Push(c, 0xCu);  // 002F40C2 push 0x0C
    Push(c, 0x82CC0Cu);  // 002F40C4 push 0x82CC0C
    Push(c, c.ebp);  // 002F40C9 push ebp
    CallAt(c, 0x001F1486, 0x002F40CF);  // 002F40CA call 0x001F1486
    c.esp = c.esp + 0xCu;  // 002F40CF add esp, 0x0C
    if (c.eax == 0) {  // 002F40D4 jnz 0x002F40E5
        c.eax = 0x5u;  // 002F40D6 mov eax, 0x05
        W32(0x8DCE48u, c.eax);  // 002F40DB mov [0x008DCE48], eax
        goto loc_002F41F6;  // 002F40E0 jmp 0x002F41F6
    }
    Push(c, 0xCu);  // 002F40E5 push 0x0C
    Push(c, 0x82BC34u);  // 002F40E7 push 0x82BC34
    Push(c, c.ebp);  // 002F40EC push ebp
    CallAt(c, 0x001F1486, 0x002F40F2);  // 002F40ED call 0x001F1486
    c.esp = c.esp + 0xCu;  // 002F40F2 add esp, 0x0C
    if (c.eax == 0) {  // 002F40F7 jnz 0x002F4108
        c.eax = 0x6u;  // 002F40F9 mov eax, 0x06
        W32(0x8DCE48u, c.eax);  // 002F40FE mov [0x008DCE48], eax
        goto loc_002F41F6;  // 002F4103 jmp 0x002F41F6
    }
    Push(c, 0xCu);  // 002F4108 push 0x0C
    Push(c, 0x82BC28u);  // 002F410A push 0x82BC28
    Push(c, c.ebp);  // 002F410F push ebp
    CallAt(c, 0x001F1486, 0x002F4115);  // 002F4110 call 0x001F1486
    c.esp = c.esp + 0xCu;  // 002F4115 add esp, 0x0C
    if (c.eax == 0) {  // 002F411A jnz 0x002F412B
        c.eax = 0x7u;  // 002F411C mov eax, 0x07
        W32(0x8DCE48u, c.eax);  // 002F4121 mov [0x008DCE48], eax
        goto loc_002F41F6;  // 002F4126 jmp 0x002F41F6
    }
    Push(c, 0xCu);  // 002F412B push 0x0C
    Push(c, 0x82BC20u);  // 002F412D push 0x82BC20
    Push(c, c.ebp);  // 002F4132 push ebp
    CallAt(c, 0x001F1486, 0x002F4138);  // 002F4133 call 0x001F1486
    c.esp = c.esp + 0xCu;  // 002F4138 add esp, 0x0C
    if (c.eax == 0) {  // 002F413D jnz 0x002F414E
        c.eax = 0x8u;  // 002F413F mov eax, 0x08
        W32(0x8DCE48u, c.eax);  // 002F4144 mov [0x008DCE48], eax
        goto loc_002F41F6;  // 002F4149 jmp 0x002F41F6
    }
    Push(c, 0xCu);  // 002F414E push 0x0C
    Push(c, 0x82BCC0u);  // 002F4150 push 0x82BCC0
    Push(c, c.ebp);  // 002F4155 push ebp
    CallAt(c, 0x001F1486, 0x002F415B);  // 002F4156 call 0x001F1486
    c.esp = c.esp + 0xCu;  // 002F415B add esp, 0x0C
    if (c.eax == 0) {  // 002F4160 jnz 0x002F4171
        c.eax = 0x9u;  // 002F4162 mov eax, 0x09
        W32(0x8DCE48u, c.eax);  // 002F4167 mov [0x008DCE48], eax
        goto loc_002F41F6;  // 002F416C jmp 0x002F41F6
    }
    Push(c, 0xCu);  // 002F4171 push 0x0C
    Push(c, 0x82BCB8u);  // 002F4173 push 0x82BCB8
    Push(c, c.ebp);  // 002F4178 push ebp
    CallAt(c, 0x001F1486, 0x002F417E);  // 002F4179 call 0x001F1486
    c.esp = c.esp + 0xCu;  // 002F417E add esp, 0x0C
    if (c.eax == 0) {  // 002F4183 jnz 0x002F4191
        c.eax = 0xAu;  // 002F4185 mov eax, 0x0A
        W32(0x8DCE48u, c.eax);  // 002F418A mov [0x008DCE48], eax
        goto loc_002F41F6;  // 002F418F jmp 0x002F41F6
    }
    Push(c, 0xCu);  // 002F4191 push 0x0C
    Push(c, 0x82BCACu);  // 002F4193 push 0x82BCAC
    Push(c, c.ebp);  // 002F4198 push ebp
    CallAt(c, 0x001F1486, 0x002F419E);  // 002F4199 call 0x001F1486
    c.esp = c.esp + 0xCu;  // 002F419E add esp, 0x0C
    if (c.eax == 0) {  // 002F41A3 jnz 0x002F41B1
        c.eax = 0xBu;  // 002F41A5 mov eax, 0x0B
        W32(0x8DCE48u, c.eax);  // 002F41AA mov [0x008DCE48], eax
        goto loc_002F41F6;  // 002F41AF jmp 0x002F41F6
    }
    Push(c, 0xCu);  // 002F41B1 push 0x0C
    Push(c, 0x82BCA0u);  // 002F41B3 push 0x82BCA0
    Push(c, c.ebp);  // 002F41B8 push ebp
    CallAt(c, 0x001F1486, 0x002F41BE);  // 002F41B9 call 0x001F1486
    c.esp = c.esp + 0xCu;  // 002F41BE add esp, 0x0C
    if (c.eax == 0) {  // 002F41C3 jnz 0x002F41D1
        c.eax = 0xCu;  // 002F41C5 mov eax, 0x0C
        W32(0x8DCE48u, c.eax);  // 002F41CA mov [0x008DCE48], eax
        goto loc_002F41F6;  // 002F41CF jmp 0x002F41F6
    }
    Push(c, 0xCu);  // 002F41D1 push 0x0C
    Push(c, 0x82BC90u);  // 002F41D3 push 0x82BC90
    Push(c, c.ebp);  // 002F41D8 push ebp
    CallAt(c, 0x001F1486, 0x002F41DE);  // 002F41D9 call 0x001F1486
    c.esp = c.esp + 0xCu;  // 002F41DE add esp, 0x0C
    if (c.eax == 0) {  // 002F41E3 jnz 0x002F41F1
        c.eax = 0xDu;  // 002F41E5 mov eax, 0x0D
        W32(0x8DCE48u, c.eax);  // 002F41EA mov [0x008DCE48], eax
        goto loc_002F41F6;  // 002F41EF jmp 0x002F41F6
    }
    c.eax = R32(0x8DCE48u);  // 002F41F1 mov eax, [0x008DCE48]
loc_002F41F6:
    if (int32_t(c.eax) > int32_t(R32(0x8DCE44u))) {  // 002F41FC jle 0x002F4203
        W32(0x8DCE44u, c.eax);  // 002F41FE mov [0x008DCE44], eax
    }
    c.ecx = c.esp + 0x18u;  // 002F4203 lea ecx, [esp+0x18]
    Push(c, 0x832FD8u);  // 002F4207 push 0x832FD8
    Push(c, c.ecx);  // 002F420C push ecx
    CallAt(c, 0x001EFB10, 0x002F4212);  // 002F420D call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 002F4212 add esp, 0x08
    c.edi = c.eax;  // 002F4215 mov edi, eax
    ua = 0u; ub = c.edi;
    c.edi = 0u - c.edi;  // 002F4217 neg edi
    c.edi = (ua < ub) ? 0xFFFFFFFFu : 0u;  // 002F4219 sbb edi, edi
    ua = 0u; ub = c.edi;
    c.edi = 0u - c.edi;  // 002F421B neg edi
    W32(c.esp + 0x14u, c.edi);  // 002F421D mov [esp+0x14], edi
    if (ua == ub) goto loc_002F4348;  // 002F4221 jz 0x002F4348
    Push(c, 0x5u);  // 002F4227 push 0x05
    c.edx = c.esp + 0x1Cu;  // 002F4229 lea edx, [esp+0x1C]
    Push(c, 0x832FD0u);  // 002F422D push 0x832FD0
    Push(c, c.edx);  // 002F4232 push edx
    CallAt(c, 0x000441C0, 0x002F4238);  // 002F4233 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002F4238 add esp, 0x0C
    if (c.eax == 0) goto loc_002F4277;  // 002F423D jz 0x002F4277
    Push(c, 0x5u);  // 002F423F push 0x05
    c.eax = c.esp + 0x1Cu;  // 002F4241 lea eax, [esp+0x1C]
    Push(c, 0x832FC8u);  // 002F4245 push 0x832FC8
    Push(c, c.eax);  // 002F424A push eax
    CallAt(c, 0x000441C0, 0x002F4250);  // 002F424B call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002F4250 add esp, 0x0C
    if (c.eax == 0) goto loc_002F4277;  // 002F4255 jz 0x002F4277
    c.ecx = c.esp + 0x18u;  // 002F4257 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 002F425B push ecx
    Push(c, 0x832FC0u);  // 002F425C push 0x832FC0
    c.esi = 0x80u;  // 002F4261 mov esi, 0x80
    c.edi = c.esp + 0x120u;  // 002F4266 lea edi, [esp+0x120]
    CallAt(c, 0x002A9460, 0x002F4272);  // 002F426D call 0x002A9460
    c.esp = c.esp + 0x8u;  // 002F4272 add esp, 0x08
    goto loc_002F4290;  // 002F4275 jmp 0x002F4290
loc_002F4277:
    c.eax = 0u;  // 002F4277 xor eax, eax
    c.esp = c.esp;  // 002F4279 lea esp, [esp]
loc_002F4280:
    SetLow8(c.ecx, uint32_t(R8(c.esp + c.eax * 1 + 0x18u)));  // 002F4280 mov cl, byte ptr [esp+eax*1+0x18]
    W8(c.esp + c.eax * 1 + 0x118u, uint8_t((c.ecx & 0xFF)));  // 002F4284 mov byte ptr [esp+eax*1+0x118], cl
    c.eax = c.eax + 1u;  // 002F428B inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002F4280;  // 002F428E jnz 0x002F4280
loc_002F4290:
    c.edx = c.esp + 0x118u;  // 002F4290 lea edx, [esp+0x118]
    Push(c, 0x0u);  // 002F4297 push 0x00
    Push(c, c.edx);  // 002F4299 push edx
    CallAt(c, 0x002A1FD0, 0x002F429F);  // 002F429A call 0x002A1FD0
    c.esp = c.esp + 0x8u;  // 002F429F add esp, 0x08
    if (int32_t(c.eax) < 0) goto loc_002F43F1;  // 002F42A4 jl 0x002F43F1
    c.eax = c.esp + 0x10u;  // 002F42AA lea eax, [esp+0x10]
    Push(c, c.eax);  // 002F42AE push eax
    c.ecx = c.esp + 0x11Cu;  // 002F42AF lea ecx, [esp+0x11C]
    Push(c, c.ecx);  // 002F42B6 push ecx
    CallAt(c, 0x002A1FD0, 0x002F42BC);  // 002F42B7 call 0x002A1FD0
    c.ebx = R32(c.esp + 0x18u);  // 002F42BC mov ebx, [esp+0x18]
    c.ebp = uint32_t(R8(c.ebx + 0x4u));  // 002F42C0 movzx ebp, byte ptr [ebx+0x04]
    c.edx = c.ebx + 0x5u;  // 002F42C4 lea edx, [ebx+0x05]
    c.ecx = c.ebp;  // 002F42C7 mov ecx, ebp
    c.eax = c.ecx;  // 002F42C9 mov eax, ecx
    c.ecx = c.ecx >> 2u;  // 002F42CB shr ecx, 0x02
    c.esi = c.edx;  // 002F42CE mov esi, edx
    c.edi = c.esp + 0xA0u;  // 002F42D0 lea edi, [esp+0xA0]
    x86_rep_movs(c, kernel::g_base, 4);  // 002F42D7 rep movsd
    c.ecx = c.eax;  // 002F42D9 mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 002F42DB and ecx, 0x03
    c.esp = c.esp + 0x8u;  // 002F42DE add esp, 0x08
    x86_rep_movs(c, kernel::g_base, 1);  // 002F42E1 rep movsb
    W8(c.esp + c.ebp * 1 + 0x98u, uint8_t(0x0u));  // 002F42E3 mov byte ptr [esp+ebp*1+0x98], 0x00
    c.eax = 0u;  // 002F42EB xor eax, eax
    c.ecx = c.ecx;  // 002F42ED lea ecx, [ecx]
loc_002F42F0:
    SetLow8(c.ecx, uint32_t(R8(c.esp + c.eax * 1 + 0x98u)));  // 002F42F0 mov cl, byte ptr [esp+eax*1+0x98]
    W8(c.esp + c.eax * 1 + 0x18u, uint8_t((c.ecx & 0xFF)));  // 002F42F7 mov byte ptr [esp+eax*1+0x18], cl
    c.eax = c.eax + 1u;  // 002F42FB inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002F42F0;  // 002F42FE jnz 0x002F42F0
    c.eax = uint32_t(R8(c.edx + c.ebp * 1));  // 002F4300 movzx eax, byte ptr [edx+ebp*1]
    c.esi = c.edx + c.ebp * 1 + 0x1u;  // 002F4304 lea esi, [edx+ebp*1+0x01]
    c.ecx = c.eax;  // 002F4308 mov ecx, eax
    c.edx = c.ecx;  // 002F430A mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 002F430C shr ecx, 0x02
    c.edi = c.esp + 0x198u;  // 002F430F lea edi, [esp+0x198]
    x86_rep_movs(c, kernel::g_base, 4);  // 002F4316 rep movsd
    c.ecx = c.edx;  // 002F4318 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 002F431A and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 002F431D rep movsb
    W8(c.esp + c.eax * 1 + 0x198u, uint8_t(0x0u));  // 002F431F mov byte ptr [esp+eax*1+0x198], 0x00
    Push(c, 0x1u);  // 002F4327 push 0x01
    c.eax = c.esp + 0x19Cu;  // 002F4329 lea eax, [esp+0x19C]
    Push(c, c.eax);  // 002F4330 push eax
    Push(c, 0x832FB4u);  // 002F4331 push 0x832FB4
    CallAt(c, 0x0029C030, 0x002F433B);  // 002F4336 call 0x0029C030
    Push(c, c.ebx);  // 002F433B push ebx
    CallAt(c, 0x000428D0, 0x002F4341);  // 002F433C call 0x000428D0
    c.edi = R32(c.esp + 0x24u);  // 002F4341 mov edi, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 002F4345 add esp, 0x10
loc_002F4348:
    Push(c, 0x64u);  // 002F4348 push 0x64
    Push(c, 0x82E058u);  // 002F434A push 0x82E058
    Push(c, 0x832FECu);  // 002F434F push 0x832FEC
    CallAt(c, 0x0029C2D0, 0x002F4359);  // 002F4354 call 0x0029C2D0
    c.eax = R32(0x934248u);  // 002F4359 mov eax, [0x00934248]
    c.esp = c.esp + 0xCu;  // 002F435E add esp, 0x0C
    ua = c.eax;
    c.esi = 0x82DFEBu;  // 002F4363 mov esi, 0x82DFEB
    if (int32_t(ua) != 0) {  // 002F4368 jbe 0x002F4370
        c.esi = R32(0x92DF90u);  // 002F436A mov esi, [0x0092DF90]
    }
    Push(c, 0x2u);  // 002F4370 push 0x02
    Push(c, 0x832FB0u);  // 002F4372 push 0x832FB0
    Push(c, c.esi);  // 002F4377 push esi
    CallAt(c, 0x000441C0, 0x002F437D);  // 002F4378 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002F437D add esp, 0x0C
    if (c.eax == 0) {  // 002F4382 jnz 0x002F4389
        c.esi = c.esi + 0x2u;  // 002F4384 add esi, 0x02
        ua = c.esi; ub = 0u;
        goto loc_002F438B;  // 002F4387 jmp 0x002F438B
    }
    ua = c.esi; ub = 0u;
loc_002F438B:
    if (ua != ub) {  // 002F438B jz 0x002F43A0
        Push(c, 0x1869Fu);  // 002F438D push 0x1869F
        Push(c, 0x832FA8u);  // 002F4392 push 0x832FA8
        Push(c, c.esi);  // 002F4397 push esi
        CallAt(c, 0x000441C0, 0x002F439D);  // 002F4398 call 0x000441C0
        c.esp = c.esp + 0xCu;  // 002F439D add esp, 0x0C
    }
    Push(c, 0x7Fu);  // 002F43A0 push 0x7F
    c.ecx = c.esp + 0x1Cu;  // 002F43A2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 002F43A6 push ecx
    c.edx = c.esp + 0xA0u;  // 002F43A7 lea edx, [esp+0xA0]
    Push(c, c.edx);  // 002F43AE push edx
    CallAt(c, 0x001EED80, 0x002F43B4);  // 002F43AF call 0x001EED80
    c.eax = R32(0x95F8F8u);  // 002F43B4 mov eax, [0x0095F8F8]
    c.esp = c.esp + 0xCu;  // 002F43B9 add esp, 0x0C
    ua = c.eax;
    W8(c.esp + 0x117u, uint8_t(0x0u));  // 002F43BE mov byte ptr [esp+0x117], 0x00
    if (ua != 0) {  // 002F43C6 jz 0x002F43CF
        W32(c.eax + 0xCu, 0xFFFFFFFFu);  // 002F43C8 mov dword ptr [eax+0x0C], 0xFFFFFFFF
    }
    c.eax = c.esp + 0x98u;  // 002F43CF lea eax, [esp+0x98]
    Push(c, c.edi);  // 002F43D6 push edi
    Push(c, c.eax);  // 002F43D7 push eax
    CallAt(c, 0x002F3140, 0x002F43DD);  // 002F43D8 call 0x002F3140
    Push(c, 0x1u);  // 002F43DD push 0x01
    Push(c, 0x82E058u);  // 002F43DF push 0x82E058
    Push(c, 0x8340D0u);  // 002F43E4 push 0x8340D0
    CallAt(c, 0x0029C030, 0x002F43EE);  // 002F43E9 call 0x0029C030
    c.esp = c.esp + 0x14u;  // 002F43EE add esp, 0x14
loc_002F43F1:
    c.edi = Pop(c);  // 002F43F1 pop edi
    c.esi = Pop(c);  // 002F43F2 pop esi
    c.ebp = Pop(c);  // 002F43F3 pop ebp
    c.ebx = Pop(c);  // 002F43F4 pop ebx
    c.esp = c.ebp;  // 002F43F5 mov esp, ebp
    c.ebp = Pop(c);  // 002F43F7 pop ebp
    return Ret(c);  // 002F43F8 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002F3F40) { decomp::SV_Map_f(ctx); }
