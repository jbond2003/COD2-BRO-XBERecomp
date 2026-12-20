// script / BUCHHOLZ mission section, agent 2 round 32: buchholz level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_buchholz_SetupSquadNames (00766170): calls BroLvl_buchholz_GetEntArrayFirst ("co"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Ent_Set29C, the script interface's ScrActor_SetString_ec ("Cpt. Delaney"), the script interface's ScrEnt_SetAnimname ("delaney"), DynArray_PushBack, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, BroLvl_buchholz_GetEntArrayFirst ("bloomfield"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Ent_Set29C, the script interface's ScrActor_SetString_ec ("Cpl. Bloomfield"), the script interface's ScrEnt_SetAnimname ("bloomfield"), DynArray_PushBack, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, BroLvl_buchholz_GetEntArrayFirst ("smith"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Ent_Set29C, the script interface's ScrActor_SetString_ec ("Cpl. Smith"), the script interface's ScrEnt_SetAnimname ("smith"), DynArray_PushBack, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, BroLvl_buchholz_GetEntArrayFirst ("kelly"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Ent_Set29C, the script interface's ScrActor_SetString_ec ("Sgt. Kelly"), the script interface's ScrEnt_SetAnimname ("kelly"), DynArray_PushBack, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, BroLvl_buchholz_GetEntArrayFirst ("soldier1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_SetAnimname ("soldier1"), DynArray_PushBack, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, the script interface's ScrActor_SetInt_7e8 (5 times), the script interface's ScrActor_SetInt_1308 (5 times), the script interface's ScrSentient_SetFloat_18 (5 times); in an SEH frame, its script strings released
void BroLvl_buchholz_SetupSquadNames(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00766170 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00766176 push 0xFFFFFFFF
    Push(c, 0x367ED6u);  // 00766178 push 0x367ED6
    Push(c, c.eax);  // 0076617D push eax
    c.eax = R32(0x922078u);  // 0076617E mov eax, [0x00922078]
    W32(c.fs_base, c.esp);  // 00766183 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x86Cu);  // 0076618A mov ecx, [eax+0x86C]
    c.esp = c.esp - 0x8u;  // 00766190 sub esp, 0x08
    ua = c.ecx; ub = 0x7u;
    Push(c, c.ebx);  // 00766196 push ebx
    Push(c, c.ebp);  // 00766197 push ebp
    Push(c, c.esi);  // 00766198 push esi
    Push(c, c.edi);  // 00766199 push edi
    if (ua == ub) goto loc_007669C2;  // 0076619A jz 0x007669C2
    Push(c, c.ecx);  // 007661A0 push ecx
    c.ecx = c.esp;  // 007661A1 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007661A3 mov [esp+0x14], esp
    Push(c, 0x8207D0u);  // 007661A7 push 0x8207D0
    CallAt(c, 0x0011EB50, 0x007661B1);  // 007661AC call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 007661B1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 007661B5 push ecx
    CallAt(c, 0x00764E40, 0x007661BB);  // 007661B6 call 0x00764E40
    c.edx = R32(c.eax);  // 007661BB mov edx, [eax]
    c.eax = R32(0x922078u);  // 007661BD mov eax, [0x00922078]
    W32(c.eax + 0x870u, c.edx);  // 007661C2 mov [eax+0x870], edx
    c.ecx = R32(0x922078u);  // 007661C8 mov ecx, [0x00922078]
    c.esi = R32(c.ecx + 0x870u);  // 007661CE mov esi, [ecx+0x870]
    Push(c, 0xCu);  // 007661D4 push 0x0C
    CallAt(c, R32(0x922928u), 0x007661DC);  // 007661D6 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 007661DC add esp, 0x0C
    if (c.eax != 0) {  // 007661E1 jz 0x007661F5
        W32(c.eax, 0x7F5BA0u);  // 007661E3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x761900u);  // 007661E9 mov dword ptr [eax+0x04], 0x761900
        W32(c.eax + 0x8u, c.esi);  // 007661F0 mov [eax+0x08], esi
        goto loc_007661F7;  // 007661F3 jmp 0x007661F7
    }
    c.eax = 0u;  // 007661F5 xor eax, eax
loc_007661F7:
    Push(c, 0x0u);  // 007661F7 push 0x00
    Push(c, c.eax);  // 007661F9 push eax
    Push(c, c.esi);  // 007661FA push esi
    Push(c, 0x0u);  // 007661FB push 0x00
    Push(c, 0x0u);  // 007661FD push 0x00
    Push(c, 0x0u);  // 007661FF push 0x00
    CallAt(c, R32(0x92216Cu), 0x00766207);  // 00766201 call [0x0092216C]
    c.edx = R32(0x922078u);  // 00766207 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x870u);  // 0076620D mov eax, [edx+0x870]
    Push(c, 0x0u);  // 00766213 push 0x00
    Push(c, c.eax);  // 00766215 push eax
    CallAt(c, R32(0x92255Cu), 0x0076621C);  // 00766216 call [0x0092255C]
    c.esp = c.esp + 0x20u;  // 0076621C add esp, 0x20
    Push(c, 0x8207C0u);  // 0076621F push 0x8207C0
    c.ecx = c.esp + 0x14u;  // 00766224 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0076622D);  // 00766228 call 0x0011EB50
    c.esi = R32(0x922078u);  // 0076622D mov esi, [0x00922078]
    Push(c, c.ecx);  // 00766233 push ecx
    c.eax = c.esp + 0x14u;  // 00766234 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00766238 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0076623A mov [esp+0x18], esp
    Push(c, c.eax);  // 0076623E push eax
    W32(c.esp + 0x28u, 0x0u);  // 0076623F mov dword ptr [esp+0x28], 0x00
    c.esi = c.esi + 0x870u;  // 00766247 add esi, 0x870
    CallAt(c, 0x0011D5E0, 0x00766252);  // 0076624D call 0x0011D5E0
    c.ecx = R32(c.esi);  // 00766252 mov ecx, [esi]
    Push(c, c.ecx);  // 00766254 push ecx
    CallAt(c, R32(0x922D2Cu), 0x0076625B);  // 00766255 call [0x00922D2C]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0076625B or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0076625E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00766261 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.edi);  // 00766265 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x0076626E);  // 00766269 call 0x0011D640
    Push(c, 0x7F5FB4u);  // 0076626E push 0x7F5FB4
    c.ecx = c.esp + 0x14u;  // 00766273 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0076627C);  // 00766277 call 0x0011EB50
    c.esi = R32(0x922078u);  // 0076627C mov esi, [0x00922078]
    Push(c, c.ecx);  // 00766282 push ecx
    c.edx = c.esp + 0x14u;  // 00766283 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00766287 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00766289 mov [esp+0x18], esp
    Push(c, c.edx);  // 0076628D push edx
    W32(c.esp + 0x28u, 0x1u);  // 0076628E mov dword ptr [esp+0x28], 0x01
    c.esi = c.esi + 0x870u;  // 00766296 add esi, 0x870
    CallAt(c, 0x0011D5E0, 0x007662A1);  // 0076629C call 0x0011D5E0
    c.eax = R32(c.esi);  // 007662A1 mov eax, [esi]
    Push(c, c.eax);  // 007662A3 push eax
    CallAt(c, R32(0x922C44u), 0x007662AA);  // 007662A4 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 007662AA add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 007662AD lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.edi);  // 007662B1 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x007662BA);  // 007662B5 call 0x0011D640
    c.eax = R32(0x922078u);  // 007662BA mov eax, [0x00922078]
    c.edx = c.eax + 0x870u;  // 007662BF lea edx, [eax+0x870]
    c.ecx = c.eax + 0x91Cu;  // 007662C5 lea ecx, [eax+0x91C]
    Push(c, c.edx);  // 007662CB push edx
    CallAt(c, 0x00015B50, 0x007662D1);  // 007662CC call 0x00015B50
    c.eax = R32(0x922078u);  // 007662D1 mov eax, [0x00922078]
    c.esi = R32(c.eax + 0x870u);  // 007662D6 mov esi, [eax+0x870]
    Push(c, 0xCu);  // 007662DC push 0x0C
    c.ebx = c.esi;  // 007662DE mov ebx, esi
    CallAt(c, R32(0x922928u), 0x007662E6);  // 007662E0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007662E6 add esp, 0x04
    ua = c.eax;
    c.ebp = 0x760770u;  // 007662EB mov ebp, 0x760770
    if (ua != 0) {  // 007662F0 jz 0x00766300
        W32(c.eax, 0x7F5BA0u);  // 007662F2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 007662F8 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 007662FB mov [eax+0x08], esi
        goto loc_00766302;  // 007662FE jmp 0x00766302
    }
    c.eax = 0u;  // 00766300 xor eax, eax
loc_00766302:
    Push(c, c.eax);  // 00766302 push eax
    Push(c, 0x6730AE8u);  // 00766303 push 0x6730AE8
    Push(c, c.ebx);  // 00766308 push ebx
    Push(c, c.esi);  // 00766309 push esi
    Push(c, 0x0u);  // 0076630A push 0x00
    Push(c, 0x0u);  // 0076630C push 0x00
    Push(c, 0x0u);  // 0076630E push 0x00
    CallAt(c, R32(0x922170u), 0x00766316);  // 00766310 call [0x00922170]
    c.esp = c.esp + 0x18u;  // 00766316 add esp, 0x18
    c.ecx = c.esp;  // 00766319 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0076631B mov [esp+0x18], esp
    Push(c, 0x7F602Cu);  // 0076631F push 0x7F602C
    CallAt(c, 0x0011EB50, 0x00766329);  // 00766324 call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 00766329 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0076632D push ecx
    CallAt(c, 0x00764E40, 0x00766333);  // 0076632E call 0x00764E40
    c.edx = R32(c.eax);  // 00766333 mov edx, [eax]
    c.eax = R32(0x922078u);  // 00766335 mov eax, [0x00922078]
    W32(c.eax + 0x874u, c.edx);  // 0076633A mov [eax+0x874], edx
    c.ecx = R32(0x922078u);  // 00766340 mov ecx, [0x00922078]
    c.esi = R32(c.ecx + 0x874u);  // 00766346 mov esi, [ecx+0x874]
    Push(c, 0xCu);  // 0076634C push 0x0C
    CallAt(c, R32(0x922928u), 0x00766354);  // 0076634E call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00766354 add esp, 0x0C
    if (c.eax != 0) {  // 00766359 jz 0x0076636D
        W32(c.eax, 0x7F5BA0u);  // 0076635B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x761900u);  // 00766361 mov dword ptr [eax+0x04], 0x761900
        W32(c.eax + 0x8u, c.esi);  // 00766368 mov [eax+0x08], esi
        goto loc_0076636F;  // 0076636B jmp 0x0076636F
    }
    c.eax = 0u;  // 0076636D xor eax, eax
loc_0076636F:
    Push(c, 0x0u);  // 0076636F push 0x00
    Push(c, c.eax);  // 00766371 push eax
    Push(c, c.esi);  // 00766372 push esi
    Push(c, 0x0u);  // 00766373 push 0x00
    Push(c, 0x0u);  // 00766375 push 0x00
    Push(c, 0x0u);  // 00766377 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0076637F);  // 00766379 call [0x0092216C]
    c.edx = R32(0x922078u);  // 0076637F mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x874u);  // 00766385 mov eax, [edx+0x874]
    Push(c, 0x0u);  // 0076638B push 0x00
    Push(c, c.eax);  // 0076638D push eax
    CallAt(c, R32(0x92255Cu), 0x00766394);  // 0076638E call [0x0092255C]
    c.esp = c.esp + 0x20u;  // 00766394 add esp, 0x20
    Push(c, 0x7F5FC8u);  // 00766397 push 0x7F5FC8
    c.ecx = c.esp + 0x14u;  // 0076639C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007663A5);  // 007663A0 call 0x0011EB50
    c.esi = R32(0x922078u);  // 007663A5 mov esi, [0x00922078]
    Push(c, c.ecx);  // 007663AB push ecx
    c.eax = c.esp + 0x14u;  // 007663AC lea eax, [esp+0x14]
    c.ecx = c.esp;  // 007663B0 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007663B2 mov [esp+0x18], esp
    Push(c, c.eax);  // 007663B6 push eax
    W32(c.esp + 0x28u, 0x2u);  // 007663B7 mov dword ptr [esp+0x28], 0x02
    c.esi = c.esi + 0x874u;  // 007663BF add esi, 0x874
    CallAt(c, 0x0011D5E0, 0x007663CA);  // 007663C5 call 0x0011D5E0
    c.ecx = R32(c.esi);  // 007663CA mov ecx, [esi]
    Push(c, c.ecx);  // 007663CC push ecx
    CallAt(c, R32(0x922D2Cu), 0x007663D3);  // 007663CD call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 007663D3 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 007663D6 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.edi);  // 007663DA mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x007663E3);  // 007663DE call 0x0011D640
    Push(c, 0x7F602Cu);  // 007663E3 push 0x7F602C
    c.ecx = c.esp + 0x14u;  // 007663E8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007663F1);  // 007663EC call 0x0011EB50
    c.esi = R32(0x922078u);  // 007663F1 mov esi, [0x00922078]
    Push(c, c.ecx);  // 007663F7 push ecx
    c.edx = c.esp + 0x14u;  // 007663F8 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 007663FC mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007663FE mov [esp+0x18], esp
    Push(c, c.edx);  // 00766402 push edx
    W32(c.esp + 0x28u, 0x3u);  // 00766403 mov dword ptr [esp+0x28], 0x03
    c.esi = c.esi + 0x874u;  // 0076640B add esi, 0x874
    CallAt(c, 0x0011D5E0, 0x00766416);  // 00766411 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00766416 mov eax, [esi]
    Push(c, c.eax);  // 00766418 push eax
    CallAt(c, R32(0x922C44u), 0x0076641F);  // 00766419 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0076641F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00766422 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.edi);  // 00766426 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x0076642F);  // 0076642A call 0x0011D640
    c.eax = R32(0x922078u);  // 0076642F mov eax, [0x00922078]
    c.edx = c.eax + 0x874u;  // 00766434 lea edx, [eax+0x874]
    c.ecx = c.eax + 0x91Cu;  // 0076643A lea ecx, [eax+0x91C]
    Push(c, c.edx);  // 00766440 push edx
    CallAt(c, 0x00015B50, 0x00766446);  // 00766441 call 0x00015B50
    c.eax = R32(0x922078u);  // 00766446 mov eax, [0x00922078]
    c.esi = R32(c.eax + 0x874u);  // 0076644B mov esi, [eax+0x874]
    Push(c, 0xCu);  // 00766451 push 0x0C
    c.ebx = c.esi;  // 00766453 mov ebx, esi
    CallAt(c, R32(0x922928u), 0x0076645B);  // 00766455 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0076645B add esp, 0x04
    if (c.eax != 0) {  // 00766460 jz 0x00766470
        W32(c.eax, 0x7F5BA0u);  // 00766462 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 00766468 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 0076646B mov [eax+0x08], esi
        goto loc_00766472;  // 0076646E jmp 0x00766472
    }
    c.eax = 0u;  // 00766470 xor eax, eax
loc_00766472:
    Push(c, c.eax);  // 00766472 push eax
    Push(c, 0x6730AE8u);  // 00766473 push 0x6730AE8
    Push(c, c.ebx);  // 00766478 push ebx
    Push(c, c.esi);  // 00766479 push esi
    Push(c, 0x0u);  // 0076647A push 0x00
    Push(c, 0x0u);  // 0076647C push 0x00
    Push(c, 0x0u);  // 0076647E push 0x00
    CallAt(c, R32(0x922170u), 0x00766486);  // 00766480 call [0x00922170]
    c.esp = c.esp + 0x18u;  // 00766486 add esp, 0x18
    c.ecx = c.esp;  // 00766489 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0076648B mov [esp+0x18], esp
    Push(c, 0x816A7Cu);  // 0076648F push 0x816A7C
    CallAt(c, 0x0011EB50, 0x00766499);  // 00766494 call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 00766499 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0076649D push ecx
    CallAt(c, 0x00764E40, 0x007664A3);  // 0076649E call 0x00764E40
    c.edx = R32(c.eax);  // 007664A3 mov edx, [eax]
    c.eax = R32(0x922078u);  // 007664A5 mov eax, [0x00922078]
    W32(c.eax + 0x8D0u, c.edx);  // 007664AA mov [eax+0x8D0], edx
    c.ecx = R32(0x922078u);  // 007664B0 mov ecx, [0x00922078]
    c.esi = R32(c.ecx + 0x8D0u);  // 007664B6 mov esi, [ecx+0x8D0]
    Push(c, 0xCu);  // 007664BC push 0x0C
    CallAt(c, R32(0x922928u), 0x007664C4);  // 007664BE call [0x00922928]
    c.esp = c.esp + 0xCu;  // 007664C4 add esp, 0x0C
    if (c.eax != 0) {  // 007664C9 jz 0x007664DD
        W32(c.eax, 0x7F5BA0u);  // 007664CB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x761900u);  // 007664D1 mov dword ptr [eax+0x04], 0x761900
        W32(c.eax + 0x8u, c.esi);  // 007664D8 mov [eax+0x08], esi
        goto loc_007664DF;  // 007664DB jmp 0x007664DF
    }
    c.eax = 0u;  // 007664DD xor eax, eax
loc_007664DF:
    Push(c, 0x0u);  // 007664DF push 0x00
    Push(c, c.eax);  // 007664E1 push eax
    Push(c, c.esi);  // 007664E2 push esi
    Push(c, 0x0u);  // 007664E3 push 0x00
    Push(c, 0x0u);  // 007664E5 push 0x00
    Push(c, 0x0u);  // 007664E7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007664EF);  // 007664E9 call [0x0092216C]
    c.edx = R32(0x922078u);  // 007664EF mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x8D0u);  // 007664F5 mov eax, [edx+0x8D0]
    Push(c, 0x0u);  // 007664FB push 0x00
    Push(c, c.eax);  // 007664FD push eax
    CallAt(c, R32(0x92255Cu), 0x00766504);  // 007664FE call [0x0092255C]
    c.esp = c.esp + 0x20u;  // 00766504 add esp, 0x20
    Push(c, 0x81EAC0u);  // 00766507 push 0x81EAC0
    c.ecx = c.esp + 0x14u;  // 0076650C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00766515);  // 00766510 call 0x0011EB50
    c.esi = R32(0x922078u);  // 00766515 mov esi, [0x00922078]
    Push(c, c.ecx);  // 0076651B push ecx
    c.eax = c.esp + 0x14u;  // 0076651C lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00766520 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00766522 mov [esp+0x18], esp
    Push(c, c.eax);  // 00766526 push eax
    W32(c.esp + 0x28u, 0x4u);  // 00766527 mov dword ptr [esp+0x28], 0x04
    c.esi = c.esi + 0x8D0u;  // 0076652F add esi, 0x8D0
    CallAt(c, 0x0011D5E0, 0x0076653A);  // 00766535 call 0x0011D5E0
    c.ecx = R32(c.esi);  // 0076653A mov ecx, [esi]
    Push(c, c.ecx);  // 0076653C push ecx
    CallAt(c, R32(0x922D2Cu), 0x00766543);  // 0076653D call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 00766543 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00766546 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.edi);  // 0076654A mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x00766553);  // 0076654E call 0x0011D640
    Push(c, 0x816A7Cu);  // 00766553 push 0x816A7C
    c.ecx = c.esp + 0x14u;  // 00766558 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00766561);  // 0076655C call 0x0011EB50
    c.esi = R32(0x922078u);  // 00766561 mov esi, [0x00922078]
    Push(c, c.ecx);  // 00766567 push ecx
    c.edx = c.esp + 0x14u;  // 00766568 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0076656C mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0076656E mov [esp+0x18], esp
    Push(c, c.edx);  // 00766572 push edx
    W32(c.esp + 0x28u, 0x5u);  // 00766573 mov dword ptr [esp+0x28], 0x05
    c.esi = c.esi + 0x8D0u;  // 0076657B add esi, 0x8D0
    CallAt(c, 0x0011D5E0, 0x00766586);  // 00766581 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00766586 mov eax, [esi]
    Push(c, c.eax);  // 00766588 push eax
    CallAt(c, R32(0x922C44u), 0x0076658F);  // 00766589 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0076658F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00766592 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.edi);  // 00766596 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x0076659F);  // 0076659A call 0x0011D640
    c.eax = R32(0x922078u);  // 0076659F mov eax, [0x00922078]
    c.edx = c.eax + 0x8D0u;  // 007665A4 lea edx, [eax+0x8D0]
    c.ecx = c.eax + 0x91Cu;  // 007665AA lea ecx, [eax+0x91C]
    Push(c, c.edx);  // 007665B0 push edx
    CallAt(c, 0x00015B50, 0x007665B6);  // 007665B1 call 0x00015B50
    c.eax = R32(0x922078u);  // 007665B6 mov eax, [0x00922078]
    c.esi = R32(c.eax + 0x8D0u);  // 007665BB mov esi, [eax+0x8D0]
    Push(c, 0xCu);  // 007665C1 push 0x0C
    c.ebx = c.esi;  // 007665C3 mov ebx, esi
    CallAt(c, R32(0x922928u), 0x007665CB);  // 007665C5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007665CB add esp, 0x04
    if (c.eax != 0) {  // 007665D0 jz 0x007665E0
        W32(c.eax, 0x7F5BA0u);  // 007665D2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 007665D8 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 007665DB mov [eax+0x08], esi
        goto loc_007665E2;  // 007665DE jmp 0x007665E2
    }
    c.eax = 0u;  // 007665E0 xor eax, eax
loc_007665E2:
    Push(c, c.eax);  // 007665E2 push eax
    Push(c, 0x6730AE8u);  // 007665E3 push 0x6730AE8
    Push(c, c.ebx);  // 007665E8 push ebx
    Push(c, c.esi);  // 007665E9 push esi
    Push(c, 0x0u);  // 007665EA push 0x00
    Push(c, 0x0u);  // 007665EC push 0x00
    Push(c, 0x0u);  // 007665EE push 0x00
    CallAt(c, R32(0x922170u), 0x007665F6);  // 007665F0 call [0x00922170]
    c.esp = c.esp + 0x18u;  // 007665F6 add esp, 0x18
    c.ecx = c.esp;  // 007665F9 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007665FB mov [esp+0x18], esp
    Push(c, 0x7F6024u);  // 007665FF push 0x7F6024
    CallAt(c, 0x0011EB50, 0x00766609);  // 00766604 call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 00766609 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0076660D push ecx
    CallAt(c, 0x00764E40, 0x00766613);  // 0076660E call 0x00764E40
    c.edx = R32(c.eax);  // 00766613 mov edx, [eax]
    c.eax = R32(0x922078u);  // 00766615 mov eax, [0x00922078]
    W32(c.eax + 0x868u, c.edx);  // 0076661A mov [eax+0x868], edx
    c.ecx = R32(0x922078u);  // 00766620 mov ecx, [0x00922078]
    c.esi = R32(c.ecx + 0x868u);  // 00766626 mov esi, [ecx+0x868]
    Push(c, 0xCu);  // 0076662C push 0x0C
    CallAt(c, R32(0x922928u), 0x00766634);  // 0076662E call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00766634 add esp, 0x0C
    if (c.eax != 0) {  // 00766639 jz 0x0076664D
        W32(c.eax, 0x7F5BA0u);  // 0076663B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x761900u);  // 00766641 mov dword ptr [eax+0x04], 0x761900
        W32(c.eax + 0x8u, c.esi);  // 00766648 mov [eax+0x08], esi
        goto loc_0076664F;  // 0076664B jmp 0x0076664F
    }
    c.eax = 0u;  // 0076664D xor eax, eax
loc_0076664F:
    Push(c, 0x0u);  // 0076664F push 0x00
    Push(c, c.eax);  // 00766651 push eax
    Push(c, c.esi);  // 00766652 push esi
    Push(c, 0x0u);  // 00766653 push 0x00
    Push(c, 0x0u);  // 00766655 push 0x00
    Push(c, 0x0u);  // 00766657 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0076665F);  // 00766659 call [0x0092216C]
    c.edx = R32(0x922078u);  // 0076665F mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x868u);  // 00766665 mov eax, [edx+0x868]
    Push(c, 0x0u);  // 0076666B push 0x00
    Push(c, c.eax);  // 0076666D push eax
    CallAt(c, R32(0x92255Cu), 0x00766674);  // 0076666E call [0x0092255C]
    c.esp = c.esp + 0x20u;  // 00766674 add esp, 0x20
    Push(c, 0x81EAB4u);  // 00766677 push 0x81EAB4
    c.ecx = c.esp + 0x14u;  // 0076667C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00766685);  // 00766680 call 0x0011EB50
    c.esi = R32(0x922078u);  // 00766685 mov esi, [0x00922078]
    Push(c, c.ecx);  // 0076668B push ecx
    c.eax = c.esp + 0x14u;  // 0076668C lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00766690 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00766692 mov [esp+0x18], esp
    Push(c, c.eax);  // 00766696 push eax
    W32(c.esp + 0x28u, 0x6u);  // 00766697 mov dword ptr [esp+0x28], 0x06
    c.esi = c.esi + 0x868u;  // 0076669F add esi, 0x868
    CallAt(c, 0x0011D5E0, 0x007666AA);  // 007666A5 call 0x0011D5E0
    c.ecx = R32(c.esi);  // 007666AA mov ecx, [esi]
    Push(c, c.ecx);  // 007666AC push ecx
    CallAt(c, R32(0x922D2Cu), 0x007666B3);  // 007666AD call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 007666B3 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 007666B6 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.edi);  // 007666BA mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x007666C3);  // 007666BE call 0x0011D640
    Push(c, 0x7F6024u);  // 007666C3 push 0x7F6024
    c.ecx = c.esp + 0x14u;  // 007666C8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007666D1);  // 007666CC call 0x0011EB50
    c.esi = R32(0x922078u);  // 007666D1 mov esi, [0x00922078]
    Push(c, c.ecx);  // 007666D7 push ecx
    c.edx = c.esp + 0x14u;  // 007666D8 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 007666DC mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007666DE mov [esp+0x18], esp
    Push(c, c.edx);  // 007666E2 push edx
    W32(c.esp + 0x28u, 0x7u);  // 007666E3 mov dword ptr [esp+0x28], 0x07
    c.esi = c.esi + 0x868u;  // 007666EB add esi, 0x868
    CallAt(c, 0x0011D5E0, 0x007666F6);  // 007666F1 call 0x0011D5E0
    c.eax = R32(c.esi);  // 007666F6 mov eax, [esi]
    Push(c, c.eax);  // 007666F8 push eax
    CallAt(c, R32(0x922C44u), 0x007666FF);  // 007666F9 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 007666FF add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00766702 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.edi);  // 00766706 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x0076670F);  // 0076670A call 0x0011D640
    c.eax = R32(0x922078u);  // 0076670F mov eax, [0x00922078]
    c.edx = c.eax + 0x868u;  // 00766714 lea edx, [eax+0x868]
    c.ecx = c.eax + 0x91Cu;  // 0076671A lea ecx, [eax+0x91C]
    Push(c, c.edx);  // 00766720 push edx
    CallAt(c, 0x00015B50, 0x00766726);  // 00766721 call 0x00015B50
    c.eax = R32(0x922078u);  // 00766726 mov eax, [0x00922078]
    c.esi = R32(c.eax + 0x868u);  // 0076672B mov esi, [eax+0x868]
    Push(c, 0xCu);  // 00766731 push 0x0C
    c.ebx = c.esi;  // 00766733 mov ebx, esi
    CallAt(c, R32(0x922928u), 0x0076673B);  // 00766735 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0076673B add esp, 0x04
    if (c.eax != 0) {  // 00766740 jz 0x00766750
        W32(c.eax, 0x7F5BA0u);  // 00766742 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 00766748 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 0076674B mov [eax+0x08], esi
        goto loc_00766752;  // 0076674E jmp 0x00766752
    }
    c.eax = 0u;  // 00766750 xor eax, eax
loc_00766752:
    Push(c, c.eax);  // 00766752 push eax
    Push(c, 0x6730AE8u);  // 00766753 push 0x6730AE8
    Push(c, c.ebx);  // 00766758 push ebx
    Push(c, c.esi);  // 00766759 push esi
    Push(c, 0x0u);  // 0076675A push 0x00
    Push(c, 0x0u);  // 0076675C push 0x00
    Push(c, 0x0u);  // 0076675E push 0x00
    CallAt(c, R32(0x922170u), 0x00766766);  // 00766760 call [0x00922170]
    c.esp = c.esp + 0x18u;  // 00766766 add esp, 0x18
    c.ecx = c.esp;  // 00766769 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0076676B mov [esp+0x18], esp
    Push(c, 0x8207B4u);  // 0076676F push 0x8207B4
    CallAt(c, 0x0011EB50, 0x00766779);  // 00766774 call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 00766779 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0076677D push ecx
    CallAt(c, 0x00764E40, 0x00766783);  // 0076677E call 0x00764E40
    c.edx = R32(c.eax);  // 00766783 mov edx, [eax]
    c.eax = R32(0x922078u);  // 00766785 mov eax, [0x00922078]
    W32(c.eax + 0x930u, c.edx);  // 0076678A mov [eax+0x930], edx
    c.ecx = R32(0x922078u);  // 00766790 mov ecx, [0x00922078]
    c.esi = R32(c.ecx + 0x930u);  // 00766796 mov esi, [ecx+0x930]
    Push(c, 0xCu);  // 0076679C push 0x0C
    CallAt(c, R32(0x922928u), 0x007667A4);  // 0076679E call [0x00922928]
    c.esp = c.esp + 0xCu;  // 007667A4 add esp, 0x0C
    if (c.eax != 0) {  // 007667A9 jz 0x007667BD
        W32(c.eax, 0x7F5BA0u);  // 007667AB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x761900u);  // 007667B1 mov dword ptr [eax+0x04], 0x761900
        W32(c.eax + 0x8u, c.esi);  // 007667B8 mov [eax+0x08], esi
        goto loc_007667BF;  // 007667BB jmp 0x007667BF
    }
    c.eax = 0u;  // 007667BD xor eax, eax
loc_007667BF:
    Push(c, 0x0u);  // 007667BF push 0x00
    Push(c, c.eax);  // 007667C1 push eax
    Push(c, c.esi);  // 007667C2 push esi
    Push(c, 0x0u);  // 007667C3 push 0x00
    Push(c, 0x0u);  // 007667C5 push 0x00
    Push(c, 0x0u);  // 007667C7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007667CF);  // 007667C9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007667CF add esp, 0x18
    Push(c, 0x8207B4u);  // 007667D2 push 0x8207B4
    c.ecx = c.esp + 0x14u;  // 007667D7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007667E0);  // 007667DB call 0x0011EB50
    c.esi = R32(0x922078u);  // 007667E0 mov esi, [0x00922078]
    Push(c, c.ecx);  // 007667E6 push ecx
    c.edx = c.esp + 0x14u;  // 007667E7 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 007667EB mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007667ED mov [esp+0x18], esp
    Push(c, c.edx);  // 007667F1 push edx
    W32(c.esp + 0x28u, 0x8u);  // 007667F2 mov dword ptr [esp+0x28], 0x08
    c.esi = c.esi + 0x930u;  // 007667FA add esi, 0x930
    CallAt(c, 0x0011D5E0, 0x00766805);  // 00766800 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00766805 mov eax, [esi]
    Push(c, c.eax);  // 00766807 push eax
    CallAt(c, R32(0x922C44u), 0x0076680E);  // 00766808 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0076680E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00766811 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.edi);  // 00766815 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x0076681E);  // 00766819 call 0x0011D640
    c.eax = R32(0x922078u);  // 0076681E mov eax, [0x00922078]
    c.ecx = c.eax + 0x930u;  // 00766823 lea ecx, [eax+0x930]
    Push(c, c.ecx);  // 00766829 push ecx
    c.ecx = c.eax + 0x91Cu;  // 0076682A lea ecx, [eax+0x91C]
    CallAt(c, 0x00015B50, 0x00766835);  // 00766830 call 0x00015B50
    c.edx = R32(0x922078u);  // 00766835 mov edx, [0x00922078]
    c.esi = R32(c.edx + 0x930u);  // 0076683B mov esi, [edx+0x930]
    Push(c, 0xCu);  // 00766841 push 0x0C
    CallAt(c, R32(0x922928u), 0x00766849);  // 00766843 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00766849 add esp, 0x04
    if (c.eax != 0) {  // 0076684E jz 0x0076685E
        W32(c.eax, 0x7F5BA0u);  // 00766850 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 00766856 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 00766859 mov [eax+0x08], esi
        goto loc_00766860;  // 0076685C jmp 0x00766860
    }
    c.eax = 0u;  // 0076685E xor eax, eax
loc_00766860:
    Push(c, c.eax);  // 00766860 push eax
    Push(c, 0x6730AE8u);  // 00766861 push 0x6730AE8
    Push(c, c.esi);  // 00766866 push esi
    Push(c, c.esi);  // 00766867 push esi
    Push(c, 0x0u);  // 00766868 push 0x00
    Push(c, 0x0u);  // 0076686A push 0x00
    Push(c, 0x0u);  // 0076686C push 0x00
    CallAt(c, R32(0x922170u), 0x00766874);  // 0076686E call [0x00922170]
    c.eax = R32(0x922078u);  // 00766874 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x868u);  // 00766879 mov ecx, [eax+0x868]
    Push(c, 0x1u);  // 0076687F push 0x01
    Push(c, c.ecx);  // 00766881 push ecx
    CallAt(c, R32(0x922D14u), 0x00766888);  // 00766882 call [0x00922D14]
    c.edx = R32(0x922078u);  // 00766888 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x874u);  // 0076688E mov eax, [edx+0x874]
    Push(c, 0x1u);  // 00766894 push 0x01
    Push(c, c.eax);  // 00766896 push eax
    CallAt(c, R32(0x922D14u), 0x0076689D);  // 00766897 call [0x00922D14]
    c.ecx = R32(0x922078u);  // 0076689D mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x870u);  // 007668A3 mov edx, [ecx+0x870]
    Push(c, 0x1u);  // 007668A9 push 0x01
    Push(c, c.edx);  // 007668AB push edx
    CallAt(c, R32(0x922D14u), 0x007668B2);  // 007668AC call [0x00922D14]
    c.eax = R32(0x922078u);  // 007668B2 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x8D0u);  // 007668B7 mov ecx, [eax+0x8D0]
    Push(c, 0x1u);  // 007668BD push 0x01
    Push(c, c.ecx);  // 007668BF push ecx
    CallAt(c, R32(0x922D14u), 0x007668C6);  // 007668C0 call [0x00922D14]
    c.edx = R32(0x922078u);  // 007668C6 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x930u);  // 007668CC mov eax, [edx+0x930]
    Push(c, 0x1u);  // 007668D2 push 0x01
    Push(c, c.eax);  // 007668D4 push eax
    CallAt(c, R32(0x922D14u), 0x007668DB);  // 007668D5 call [0x00922D14]
    c.ecx = R32(0x922078u);  // 007668DB mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x868u);  // 007668E1 mov edx, [ecx+0x868]
    c.esp = c.esp + 0x44u;  // 007668E7 add esp, 0x44
    Push(c, 0x0u);  // 007668EA push 0x00
    Push(c, c.edx);  // 007668EC push edx
    CallAt(c, R32(0x922D24u), 0x007668F3);  // 007668ED call [0x00922D24]
    c.eax = R32(0x922078u);  // 007668F3 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x874u);  // 007668F8 mov ecx, [eax+0x874]
    Push(c, 0x0u);  // 007668FE push 0x00
    Push(c, c.ecx);  // 00766900 push ecx
    CallAt(c, R32(0x922D24u), 0x00766907);  // 00766901 call [0x00922D24]
    c.edx = R32(0x922078u);  // 00766907 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x870u);  // 0076690D mov eax, [edx+0x870]
    Push(c, 0x0u);  // 00766913 push 0x00
    Push(c, c.eax);  // 00766915 push eax
    CallAt(c, R32(0x922D24u), 0x0076691C);  // 00766916 call [0x00922D24]
    c.ecx = R32(0x922078u);  // 0076691C mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x8D0u);  // 00766922 mov edx, [ecx+0x8D0]
    Push(c, 0x0u);  // 00766928 push 0x00
    Push(c, c.edx);  // 0076692A push edx
    CallAt(c, R32(0x922D24u), 0x00766931);  // 0076692B call [0x00922D24]
    c.eax = R32(0x922078u);  // 00766931 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x930u);  // 00766936 mov ecx, [eax+0x930]
    Push(c, 0x0u);  // 0076693C push 0x00
    Push(c, c.ecx);  // 0076693E push ecx
    CallAt(c, R32(0x922D24u), 0x00766945);  // 0076693F call [0x00922D24]
    c.edx = R32(0x922078u);  // 00766945 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x868u);  // 0076694B mov eax, [edx+0x868]
    Push(c, 0x3F800000u);  // 00766951 push 0x3F800000
    Push(c, c.eax);  // 00766956 push eax
    CallAt(c, R32(0x922DF4u), 0x0076695D);  // 00766957 call [0x00922DF4]
    c.ecx = R32(0x922078u);  // 0076695D mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x874u);  // 00766963 mov edx, [ecx+0x874]
    Push(c, 0x3F800000u);  // 00766969 push 0x3F800000
    Push(c, c.edx);  // 0076696E push edx
    CallAt(c, R32(0x922DF4u), 0x00766975);  // 0076696F call [0x00922DF4]
    c.eax = R32(0x922078u);  // 00766975 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x870u);  // 0076697A mov ecx, [eax+0x870]
    Push(c, 0x3F800000u);  // 00766980 push 0x3F800000
    Push(c, c.ecx);  // 00766985 push ecx
    CallAt(c, R32(0x922DF4u), 0x0076698C);  // 00766986 call [0x00922DF4]
    c.edx = R32(0x922078u);  // 0076698C mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x8D0u);  // 00766992 mov eax, [edx+0x8D0]
    c.esp = c.esp + 0x40u;  // 00766998 add esp, 0x40
    Push(c, 0x3F800000u);  // 0076699B push 0x3F800000
    Push(c, c.eax);  // 007669A0 push eax
    CallAt(c, R32(0x922DF4u), 0x007669A7);  // 007669A1 call [0x00922DF4]
    Push(c, 0x3F800000u);  // 007669A7 push 0x3F800000
    c.ecx = R32(0x922078u);  // 007669AC mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x930u);  // 007669B2 mov edx, [ecx+0x930]
    Push(c, c.edx);  // 007669B8 push edx
    CallAt(c, R32(0x922DF4u), 0x007669BF);  // 007669B9 call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 007669BF add esp, 0x10
loc_007669C2:
    c.ecx = R32(c.esp + 0x18u);  // 007669C2 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 007669C6 pop edi
    c.esi = Pop(c);  // 007669C7 pop esi
    c.ebp = Pop(c);  // 007669C8 pop ebp
    W32(c.fs_base, c.ecx);  // 007669C9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007669D0 pop ebx
    c.esp = c.esp + 0x14u;  // 007669D1 add esp, 0x14
    return Ret(c);  // 007669D4 ret
}

// BroLvl_buchholz_GetFunctionByHash (007755E0): looks a script function up by its name hash ([esp+4], a tree of compares): writes its four handler words (function and wrapper pointers or 0) through the out pointers [esp+8]..[esp+0x14] that are not null; an unknown hash writes nothing
void BroLvl_buchholz_GetFunctionByHash(X86Context& c) {
    bool zf = false;  // the zero flag of the compares that the shared jz/jnz below read
    c.eax = R32(c.esp + 0x4u);  // 007755E0 mov eax, [esp+0x04]
    if (c.eax > 0x80CAB64Fu) goto loc_0077652E;  // 007755E9 jnbe 0x0077652E
    if (c.eax == 0x80CAB64Fu) goto loc_007758ED;  // 007755EF jz 0x007758ED
    if (c.eax > 0x2F68C7A5u) goto loc_00775E65;  // 007755FA jnbe 0x00775E65
    if (c.eax == 0x2F68C7A5u) goto loc_00775CBC;  // 00775600 jz 0x00775CBC
    if (c.eax > 0x185CAC5Bu) goto loc_00775B12;  // 0077560B jnbe 0x00775B12
    if (c.eax == 0x185CAC5Bu) goto loc_007758ED;  // 00775611 jz 0x007758ED
    if (c.eax > 0x95A5675u) goto loc_007758A9;  // 0077561C jnbe 0x007758A9
    if (c.eax == 0x95A5675u) goto loc_00775F1B;  // 00775622 jz 0x00775F1B
    if (c.eax > 0x5374CC6u) goto loc_00775799;  // 0077562D jnbe 0x00775799
    if (c.eax == 0x5374CC6u) goto loc_00775FF0;  // 00775633 jz 0x00775FF0
    if (c.eax > 0x398AE8u) goto loc_0077574C;  // 0077563E jnbe 0x0077574C
    if (c.eax == 0x398AE8u) goto loc_0077570F;  // 00775644 jz 0x0077570F
    if (c.eax > 0x32BC4Bu) goto loc_007756B1;  // 0077564F jnbe 0x007756B1
    if (c.eax == 0x32BC4Bu) goto loc_00775CBC;  // 00775651 jz 0x00775CBC
    if (c.eax == 0x1B227u) goto loc_00776AF9;  // 0077565C jz 0x00776AF9
    if (c.eax == 0x30B1C2u) goto loc_00775674;  // 00775667 jz 0x00775674
    zf = c.eax == 0x325B53u;  // 00775669 cmp eax, 0x325B53
loc_0077566E:
    if (!zf) goto loc_0077723C;  // 0077566E jnz 0x0077723C
loc_00775674:
    c.eax = R32(c.esp + 0x8u);  // 00775674 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0077567A jz 0x00775682
        W32(c.eax, 0x0u);  // 0077567C mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00775682 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00775688 jz 0x00775690
        W32(c.eax, 0x45CFD0u);  // 0077568A mov dword ptr [eax], 0x45CFD0
    }
    c.eax = R32(c.esp + 0x10u);  // 00775690 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00775696 jz 0x0077569E
        W32(c.eax, 0x0u);  // 00775698 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0077569E mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0077723C;  // 007756A4 jz 0x0077723C
    W32(c.eax, 0x45E330u);  // 007756AA mov dword ptr [eax], 0x45E330
    return Ret(c);  // 007756B0 ret
loc_007756B1:
    if (c.eax == 0x339844u) goto loc_0077585E;  // 007756B6 jz 0x0077585E
    if (c.eax == 0x382B25u) goto loc_007758ED;  // 007756C1 jz 0x007758ED
    zf = c.eax == 0x38B194u;  // 007756C7 cmp eax, 0x38B194
loc_007756CC:
    if (!zf) goto loc_0077723C;  // 007756CC jnz 0x0077723C
loc_007756D2:
    c.eax = R32(c.esp + 0x8u);  // 007756D2 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007756D8 jz 0x007756E0
        W32(c.eax, 0x0u);  // 007756DA mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 007756E0 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007756E6 jz 0x007756EE
        W32(c.eax, 0x458F30u);  // 007756E8 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 007756EE mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007756F4 jz 0x007756FC
        W32(c.eax, 0x0u);  // 007756F6 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007756FC mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0077723C;  // 00775702 jz 0x0077723C
    W32(c.eax, 0x458EC0u);  // 00775708 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0077570E ret
loc_0077570F:
    c.eax = R32(c.esp + 0x8u);  // 0077570F mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00775715 jz 0x0077571D
        W32(c.eax, 0x0u);  // 00775717 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0077571D mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00775723 jz 0x0077572B
        W32(c.eax, 0x458F30u);  // 00775725 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0077572B mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00775731 jz 0x00775739
        W32(c.eax, 0x0u);  // 00775733 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00775739 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0077723C;  // 0077573F jz 0x0077723C
    W32(c.eax, 0x458EC0u);  // 00775745 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0077574B ret
loc_0077574C:
    if (c.eax <= 0x2D62A20u) {  // 00775751 jnbe 0x00775779
        if (c.eax == 0x2D62A20u) goto loc_007758ED;  // 00775753 jz 0x007758ED
        if (c.eax == 0xD83409u) goto loc_00775A5A;  // 0077575E jz 0x00775A5A
        if (c.eax == 0x1757A0Eu) goto loc_00775A5A;  // 00775769 jz 0x00775A5A
        zf = c.eax == 0x26E8E55u;  // 0077576F cmp eax, 0x26E8E55
        goto loc_007758E7;  // 00775774 jmp 0x007758E7
    }
    if (c.eax == 0x2F1DFC6u) goto loc_007758ED;  // 0077577E jz 0x007758ED
    if (c.eax == 0x3375C37u) goto loc_007758ED;  // 00775789 jz 0x007758ED
    zf = c.eax == 0x4DEF1E4u;  // 0077578F cmp eax, 0x4DEF1E4
    goto loc_00776AF3;  // 00775794 jmp 0x00776AF3
loc_00775799:
    if (c.eax <= 0x6F63273u) {  // 0077579E jnbe 0x00775830
        if (c.eax == 0x6F63273u) goto loc_007758ED;  // 007757A4 jz 0x007758ED
        if (c.eax <= 0x5C4CEB7u) {  // 007757AF jnbe 0x00775810
            if (c.eax == 0x5C4CEB7u) goto loc_00775674;  // 007757B1 jz 0x00775674
            if (c.eax != 0x53FE992u) {  // 007757BC jz 0x007757D3
                if (c.eax == 0x5903940u) goto loc_007758ED;  // 007757C3 jz 0x007758ED
                zf = c.eax == 0x5A82FEDu;  // 007757C9 cmp eax, 0x5A82FED
                goto loc_007758E7;  // 007757CE jmp 0x007758E7
            }
            c.eax = R32(c.esp + 0x8u);  // 007757D3 mov eax, [esp+0x08]
            if (c.eax != 0) {  // 007757D9 jz 0x007757E1
                W32(c.eax, 0x0u);  // 007757DB mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 007757E1 mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 007757E7 jz 0x007757EF
                W32(c.eax, 0x45E600u);  // 007757E9 mov dword ptr [eax], 0x45E600
            }
            c.eax = R32(c.esp + 0x10u);  // 007757EF mov eax, [esp+0x10]
            if (c.eax != 0) {  // 007757F5 jz 0x007757FD
                W32(c.eax, 0x0u);  // 007757F7 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 007757FD mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_0077723C;  // 00775803 jz 0x0077723C
            W32(c.eax, 0x45E660u);  // 00775809 mov dword ptr [eax], 0x45E660
            return Ret(c);  // 0077580F ret
        }
        if (c.eax == 0x5D2529Au) goto loc_00777204;  // 00775815 jz 0x00777204
        if (c.eax == 0x605894Eu) goto loc_00775674;  // 00775820 jz 0x00775674
        zf = c.eax == 0x62BEA65u;  // 00775826 cmp eax, 0x62BEA65
        goto loc_00777202;  // 0077582B jmp 0x00777202
    }
    if (c.eax > 0x7355C08u) goto loc_0077589B;  // 00775835 jnbe 0x0077589B
    if (c.eax == 0x7355C08u) goto loc_00775A5A;  // 00775837 jz 0x00775A5A
    if (c.eax == 0x70009E5u) goto loc_00775A5A;  // 00775842 jz 0x00775A5A
    if (c.eax == 0x70B8A34u) goto loc_007758ED;  // 0077584D jz 0x007758ED
    zf = c.eax == 0x718B2C3u;  // 00775853 cmp eax, 0x718B2C3
loc_00775858:
    if (!zf) goto loc_0077723C;  // 00775858 jnz 0x0077723C
loc_0077585E:
    c.eax = R32(c.esp + 0x8u);  // 0077585E mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00775864 jz 0x0077586C
        W32(c.eax, 0x0u);  // 00775866 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 0077586C mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00775872 jz 0x0077587A
        W32(c.eax, 0x458E20u);  // 00775874 mov dword ptr [eax], 0x458E20
    }
    c.eax = R32(c.esp + 0x10u);  // 0077587A mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00775880 jz 0x00775888
        W32(c.eax, 0x0u);  // 00775882 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00775888 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0077723C;  // 0077588E jz 0x0077723C
    W32(c.eax, 0x458EC0u);  // 00775894 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0077589A ret
loc_0077589B:
    if (c.eax == 0x86550BEu) goto loc_007758ED;  // 007758A0 jz 0x007758ED
    zf = c.eax == 0x881AAD6u;  // 007758A2 cmp eax, 0x881AAD6
    goto loc_007758E7;  // 007758A7 jmp 0x007758E7
loc_007758A9:
    if (c.eax > 0xFEDDBEAu) goto loc_007759C6;  // 007758AE jnbe 0x007759C6
    if (c.eax == 0xFEDDBEAu) goto loc_007758ED;  // 007758B4 jz 0x007758ED
    if (c.eax > 0xD60FB3Du) goto loc_00775984;  // 007758BB jnbe 0x00775984
    if (c.eax == 0xD60FB3Du) goto loc_00775CBC;  // 007758C1 jz 0x00775CBC
    if (c.eax > 0xBFD0E20u) goto loc_0077592A;  // 007758CC jnbe 0x0077592A
    if (c.eax == 0xBFD0E20u) goto loc_007758ED;  // 007758CE jz 0x007758ED
    if (c.eax == 0xAA8C328u) goto loc_0077585E;  // 007758D5 jz 0x0077585E
    if (c.eax == 0xAEDCB08u) goto loc_00777204;  // 007758DC jz 0x00777204
    zf = c.eax == 0xBC3EFC4u;  // 007758E2 cmp eax, 0xBC3EFC4
loc_007758E7:
    if (!zf) goto loc_0077723C;  // 007758E7 jnz 0x0077723C
loc_007758ED:
    c.eax = R32(c.esp + 0x8u);  // 007758ED mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007758F3 jz 0x007758FB
        W32(c.eax, 0x11DA60u);  // 007758F5 mov dword ptr [eax], 0x11DA60
    }
    c.eax = R32(c.esp + 0xCu);  // 007758FB mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00775901 jz 0x00775909
        W32(c.eax, 0x458F30u);  // 00775903 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00775909 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0077590F jz 0x00775917
        W32(c.eax, 0x11DA70u);  // 00775911 mov dword ptr [eax], 0x11DA70
    }
    c.eax = R32(c.esp + 0x14u);  // 00775917 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0077723C;  // 0077591D jz 0x0077723C
    W32(c.eax, 0x458EC0u);  // 00775923 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00775929 ret
loc_0077592A:
    if (c.eax == 0xC4D3FA0u) goto loc_00777204;  // 0077592F jz 0x00777204
    if (c.eax == 0xCA29C7Fu) goto loc_00775947;  // 0077593A jz 0x00775947
    zf = c.eax == 0xCCEE5C1u;  // 0077593C cmp eax, 0xCCEE5C1
loc_00775941:
    if (!zf) goto loc_0077723C;  // 00775941 jnz 0x0077723C
loc_00775947:
    c.eax = R32(c.esp + 0x8u);  // 00775947 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0077594D jz 0x00775955
        W32(c.eax, 0x0u);  // 0077594F mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00775955 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0077595B jz 0x00775963
        W32(c.eax, 0x458F30u);  // 0077595D mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00775963 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00775969 jz 0x00775971
        W32(c.eax, 0x0u);  // 0077596B mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00775971 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0077723C;  // 00775977 jz 0x0077723C
    W32(c.eax, 0x458EC0u);  // 0077597D mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00775983 ret
loc_00775984:
    if (c.eax <= 0xF0525EDu) {  // 00775989 jnbe 0x007759B1
        if (c.eax == 0xF0525EDu) goto loc_0077585E;  // 0077598B jz 0x0077585E
        if (c.eax == 0xE22C955u) goto loc_007758ED;  // 00775996 jz 0x007758ED
        if (c.eax == 0xE297820u) goto loc_007758ED;  // 007759A1 jz 0x007758ED
        zf = c.eax == 0xE625B35u;  // 007759A7 cmp eax, 0xE625B35
        goto loc_007758E7;  // 007759AC jmp 0x007758E7
    }
    if (c.eax == 0xF865995u) goto loc_007758ED;  // 007759B6 jz 0x007758ED
    zf = c.eax == 0xFC14A52u;  // 007759BC cmp eax, 0xFC14A52
    goto loc_00775858;  // 007759C1 jmp 0x00775858
loc_007759C6:
    if (c.eax > 0x166FE566u) goto loc_00775A97;  // 007759CB jnbe 0x00775A97
    if (c.eax == 0x166FE566u) goto loc_00775A5A;  // 007759D1 jz 0x00775A5A
    if (c.eax <= 0x147BEB00u) {  // 007759DC jnbe 0x00775A39
        if (c.eax == 0x147BEB00u) goto loc_007758ED;  // 007759DE jz 0x007758ED
        if (c.eax != 0x12993A44u) {  // 007759E9 jz 0x007759FC
            if (c.eax == 0x14264808u) goto loc_00775A5A;  // 007759F0 jz 0x00775A5A
            zf = c.eax == 0x142A3D9Eu;  // 007759F2 cmp eax, 0x142A3D9E
            goto loc_00777202;  // 007759F7 jmp 0x00777202
        }
        c.eax = R32(c.esp + 0x8u);  // 007759FC mov eax, [esp+0x08]
        if (c.eax != 0) {  // 00775A02 jz 0x00775A0A
            W32(c.eax, 0x0u);  // 00775A04 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 00775A0A mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 00775A10 jz 0x00775A18
            W32(c.eax, 0x45BC20u);  // 00775A12 mov dword ptr [eax], 0x45BC20
        }
        c.eax = R32(c.esp + 0x10u);  // 00775A18 mov eax, [esp+0x10]
        if (c.eax != 0) {  // 00775A1E jz 0x00775A26
            W32(c.eax, 0x0u);  // 00775A20 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 00775A26 mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_0077723C;  // 00775A2C jz 0x0077723C
        W32(c.eax, 0x45BC80u);  // 00775A32 mov dword ptr [eax], 0x45BC80
        return Ret(c);  // 00775A38 ret
    }
    if (c.eax == 0x14B95ADAu) goto loc_0077585E;  // 00775A3E jz 0x0077585E
    if (c.eax == 0x16246D58u) goto loc_007758ED;  // 00775A49 jz 0x007758ED
    zf = c.eax == 0x1666E7CFu;  // 00775A4F cmp eax, 0x1666E7CF
loc_00775A54:
    if (!zf) goto loc_0077723C;  // 00775A54 jnz 0x0077723C
loc_00775A5A:
    c.eax = R32(c.esp + 0x8u);  // 00775A5A mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00775A60 jz 0x00775A68
        W32(c.eax, 0x11DA40u);  // 00775A62 mov dword ptr [eax], 0x11DA40
    }
    c.eax = R32(c.esp + 0xCu);  // 00775A68 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00775A6E jz 0x00775A76
        W32(c.eax, 0x458ED0u);  // 00775A70 mov dword ptr [eax], 0x458ED0
    }
    c.eax = R32(c.esp + 0x10u);  // 00775A76 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00775A7C jz 0x00775A84
        W32(c.eax, 0x11DA90u);  // 00775A7E mov dword ptr [eax], 0x11DA90
    }
    c.eax = R32(c.esp + 0x14u);  // 00775A84 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0077723C;  // 00775A8A jz 0x0077723C
    W32(c.eax, 0x458EC0u);  // 00775A90 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00775A96 ret
loc_00775A97:
    if (c.eax <= 0x175567A8u) {  // 00775A9C jnbe 0x00775AC4
        if (c.eax == 0x175567A8u) goto loc_00775947;  // 00775A9E jz 0x00775947
        if (c.eax == 0x16E6CF7Eu) goto loc_00777204;  // 00775AA9 jz 0x00777204
        if (c.eax == 0x17138232u) goto loc_00777204;  // 00775AB4 jz 0x00777204
        zf = c.eax == 0x1751689Cu;  // 00775ABA cmp eax, 0x1751689C
        goto loc_007758E7;  // 00775ABF jmp 0x007758E7
    }
    if (c.eax != 0x1791F035u) {  // 00775AC9 jz 0x00775AD5
        zf = c.eax == 0x185C2BEBu;  // 00775ACB cmp eax, 0x185C2BEB
        goto loc_00776AF3;  // 00775AD0 jmp 0x00776AF3
    }
    c.eax = R32(c.esp + 0x8u);  // 00775AD5 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00775ADB jz 0x00775AE3
        W32(c.eax, 0x0u);  // 00775ADD mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00775AE3 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00775AE9 jz 0x00775AF1
        W32(c.eax, 0x45E150u);  // 00775AEB mov dword ptr [eax], 0x45E150
    }
    c.eax = R32(c.esp + 0x10u);  // 00775AF1 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00775AF7 jz 0x00775AFF
        W32(c.eax, 0x0u);  // 00775AF9 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00775AFF mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0077723C;  // 00775B05 jz 0x0077723C
    W32(c.eax, 0x45E330u);  // 00775B0B mov dword ptr [eax], 0x45E330
    return Ret(c);  // 00775B11 ret
loc_00775B12:
    if (c.eax <= 0x2297B461u) {  // 00775B17 jnbe 0x00775C6C
        if (c.eax == 0x2297B461u) goto loc_00775A5A;  // 00775B1D jz 0x00775A5A
        if (c.eax <= 0x1E46F957u) {  // 00775B28 jnbe 0x00775BD0
            if (c.eax == 0x1E46F957u) goto loc_0077585E;  // 00775B2E jz 0x0077585E
            if (c.eax <= 0x1AA720D8u) {  // 00775B39 jnbe 0x00775B8E
                if (c.eax == 0x1AA720D8u) goto loc_007758ED;  // 00775B3B jz 0x007758ED
                if (c.eax <= 0x19738AF8u) {  // 00775B46 jnbe 0x00775B6E
                    if (c.eax == 0x19738AF8u) goto loc_0077585E;  // 00775B48 jz 0x0077585E
                    if (c.eax == 0x185DADCAu) goto loc_0077585E;  // 00775B53 jz 0x0077585E
                    if (c.eax == 0x18B0887Bu) goto loc_0077585E;  // 00775B5E jz 0x0077585E
                    zf = c.eax == 0x18CD6AF8u;  // 00775B64 cmp eax, 0x18CD6AF8
                    goto loc_007758E7;  // 00775B69 jmp 0x007758E7
                }
                if (c.eax == 0x19A3D654u) goto loc_0077585E;  // 00775B73 jz 0x0077585E
                if (c.eax == 0x1A7E7545u) goto loc_00777204;  // 00775B7E jz 0x00777204
                zf = c.eax == 0x1AA449DDu;  // 00775B84 cmp eax, 0x1AA449DD
                goto loc_007758E7;  // 00775B89 jmp 0x007758E7
            }
            if (c.eax <= 0x1CCAAAF3u) {  // 00775B93 jnbe 0x00775BBB
                if (c.eax == 0x1CCAAAF3u) goto loc_007758ED;  // 00775B95 jz 0x007758ED
                if (c.eax == 0x1B231515u) goto loc_00777204;  // 00775BA0 jz 0x00777204
                if (c.eax == 0x1CC418A4u) goto loc_00777204;  // 00775BAB jz 0x00777204
                zf = c.eax == 0x1CC76848u;  // 00775BB1 cmp eax, 0x1CC76848
                goto loc_00777202;  // 00775BB6 jmp 0x00777202
            }
            if (c.eax == 0x1DE0C645u) goto loc_00775947;  // 00775BC0 jz 0x00775947
            zf = c.eax == 0x1E0D2E88u;  // 00775BC6 cmp eax, 0x1E0D2E88
            goto loc_00777202;  // 00775BCB jmp 0x00777202
        }
        if (c.eax <= 0x217D7784u) {  // 00775BD5 jnbe 0x00775C2A
            if (c.eax == 0x217D7784u) goto loc_0077585E;  // 00775BD7 jz 0x0077585E
            if (c.eax <= 0x1FBF2135u) {  // 00775BE2 jnbe 0x00775C0A
                if (c.eax == 0x1FBF2135u) goto loc_00777204;  // 00775BE4 jz 0x00777204
                if (c.eax == 0x1EA97196u) goto loc_0077585E;  // 00775BEF jz 0x0077585E
                if (c.eax == 0x1EE3F374u) goto loc_007758ED;  // 00775BFA jz 0x007758ED
                zf = c.eax == 0x1EF653F9u;  // 00775C00 cmp eax, 0x1EF653F9
                goto loc_0077566E;  // 00775C05 jmp 0x0077566E
            }
            if (c.eax == 0x20B11EFCu) goto loc_007758ED;  // 00775C0F jz 0x007758ED
            if (c.eax == 0x21023515u) goto loc_007758ED;  // 00775C1A jz 0x007758ED
            zf = c.eax == 0x210B183Cu;  // 00775C20 cmp eax, 0x210B183C
            goto loc_00777202;  // 00775C25 jmp 0x00777202
        }
        if (c.eax <= 0x2266F963u) {  // 00775C2F jnbe 0x00775C57
            if (c.eax == 0x2266F963u) goto loc_007758ED;  // 00775C31 jz 0x007758ED
            if (c.eax == 0x2181000Bu) goto loc_00775947;  // 00775C3C jz 0x00775947
            if (c.eax == 0x22282CA0u) goto loc_00777204;  // 00775C47 jz 0x00777204
            zf = c.eax == 0x2263CE3Du;  // 00775C4D cmp eax, 0x2263CE3D
            goto loc_007758E7;  // 00775C52 jmp 0x007758E7
        }
        if (c.eax == 0x227464A0u) goto loc_007758ED;  // 00775C5C jz 0x007758ED
        zf = c.eax == 0x22950D34u;  // 00775C62 cmp eax, 0x22950D34
        goto loc_00777202;  // 00775C67 jmp 0x00777202
    }
    if (c.eax > 0x2A11980Eu) goto loc_00775D53;  // 00775C71 jnbe 0x00775D53
    if (c.eax == 0x2A11980Eu) goto loc_00777204;  // 00775C77 jz 0x00777204
    if (c.eax > 0x2663B762u) goto loc_00775D15;  // 00775C82 jnbe 0x00775D15
    if (c.eax == 0x2663B762u) goto loc_007758ED;  // 00775C88 jz 0x007758ED
    if (c.eax > 0x257ACBA4u) goto loc_00775CF9;  // 00775C93 jnbe 0x00775CF9
    if (c.eax == 0x257ACBA4u) goto loc_007758ED;  // 00775C95 jz 0x007758ED
    if (c.eax == 0x22CB4CDDu) goto loc_00777204;  // 00775CA0 jz 0x00777204
    if (c.eax == 0x230139DEu) goto loc_007756D2;  // 00775CAB jz 0x007756D2
    zf = c.eax == 0x236FC839u;  // 00775CB1 cmp eax, 0x236FC839
loc_00775CB6:
    if (!zf) goto loc_0077723C;  // 00775CB6 jnz 0x0077723C
loc_00775CBC:
    c.eax = R32(c.esp + 0x8u);  // 00775CBC mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00775CC2 jz 0x00775CCA
        W32(c.eax, 0x0u);  // 00775CC4 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00775CCA mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00775CD0 jz 0x00775CD8
        W32(c.eax, 0x458F30u);  // 00775CD2 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00775CD8 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00775CDE jz 0x00775CE6
        W32(c.eax, 0x0u);  // 00775CE0 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00775CE6 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0077723C;  // 00775CEC jz 0x0077723C
    W32(c.eax, 0x458EC0u);  // 00775CF2 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00775CF8 ret
loc_00775CF9:
    if (c.eax == 0x25BF26C6u) goto loc_00775A5A;  // 00775CFE jz 0x00775A5A
    if (c.eax == 0x262A34CEu) goto loc_00775CBC;  // 00775D09 jz 0x00775CBC
    zf = c.eax == 0x262B2A4Bu;  // 00775D0B cmp eax, 0x262B2A4B
    goto loc_00775858;  // 00775D10 jmp 0x00775858
loc_00775D15:
    if (c.eax <= 0x2861269Au) {  // 00775D1A jnbe 0x00775D3E
        if (c.eax == 0x2861269Au) goto loc_007758ED;  // 00775D1C jz 0x007758ED
        if (c.eax == 0x27CC2178u) goto loc_00775CBC;  // 00775D27 jz 0x00775CBC
        if (c.eax == 0x27ED5A85u) goto loc_007758ED;  // 00775D2E jz 0x007758ED
        zf = c.eax == 0x27F6BBD8u;  // 00775D34 cmp eax, 0x27F6BBD8
        goto loc_007758E7;  // 00775D39 jmp 0x007758E7
    }
    if (c.eax == 0x28667A5Bu) goto loc_00775CBC;  // 00775D43 jz 0x00775CBC
    zf = c.eax == 0x28CE30A6u;  // 00775D49 cmp eax, 0x28CE30A6
    goto loc_00777202;  // 00775D4E jmp 0x00777202
loc_00775D53:
    if (c.eax <= 0x2E267BEBu) {  // 00775D58 jnbe 0x00775DEA
        if (c.eax == 0x2E267BEBu) goto loc_00775CBC;  // 00775D5E jz 0x00775CBC
        if (c.eax <= 0x2D4A70B5u) {  // 00775D69 jnbe 0x00775DCA
            if (c.eax == 0x2D4A70B5u) goto loc_00775A5A;  // 00775D6B jz 0x00775A5A
            if (c.eax == 0x2AFA5406u) goto loc_00775947;  // 00775D76 jz 0x00775947
            if (c.eax != 0x2CD69A2Au) {  // 00775D81 jz 0x00775D8D
                zf = c.eax == 0x2CDBAAD4u;  // 00775D83 cmp eax, 0x2CDBAAD4
                goto loc_00775858;  // 00775D88 jmp 0x00775858
            }
            c.eax = R32(c.esp + 0x8u);  // 00775D8D mov eax, [esp+0x08]
            if (c.eax != 0) {  // 00775D93 jz 0x00775D9B
                W32(c.eax, 0x0u);  // 00775D95 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 00775D9B mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 00775DA1 jz 0x00775DA9
                W32(c.eax, 0x45E270u);  // 00775DA3 mov dword ptr [eax], 0x45E270
            }
            c.eax = R32(c.esp + 0x10u);  // 00775DA9 mov eax, [esp+0x10]
            if (c.eax != 0) {  // 00775DAF jz 0x00775DB7
                W32(c.eax, 0x0u);  // 00775DB1 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 00775DB7 mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_0077723C;  // 00775DBD jz 0x0077723C
            W32(c.eax, 0x45E330u);  // 00775DC3 mov dword ptr [eax], 0x45E330
            return Ret(c);  // 00775DC9 ret
        }
        if (c.eax == 0x2D7DB3F6u) goto loc_007756D2;  // 00775DCF jz 0x007756D2
        if (c.eax == 0x2DAE9972u) goto loc_00777204;  // 00775DDA jz 0x00777204
        zf = c.eax == 0x2DF5BA35u;  // 00775DE0 cmp eax, 0x2DF5BA35
        goto loc_007758E7;  // 00775DE5 jmp 0x007758E7
    }
    if (c.eax <= 0x2F2D9764u) {  // 00775DEF jnbe 0x00775E17
        if (c.eax == 0x2F2D9764u) goto loc_007758ED;  // 00775DF1 jz 0x007758ED
        if (c.eax == 0x2EBDBC24u) goto loc_007758ED;  // 00775DFC jz 0x007758ED
        if (c.eax == 0x2EECEFB8u) goto loc_0077585E;  // 00775E07 jz 0x0077585E
        zf = c.eax == 0x2F258724u;  // 00775E0D cmp eax, 0x2F258724
        goto loc_007758E7;  // 00775E12 jmp 0x007758E7
    }
    if (c.eax != 0x2F31323Bu) {  // 00775E1C jz 0x00775E28
        zf = c.eax == 0x2F66B4D8u;  // 00775E1E cmp eax, 0x2F66B4D8
        goto loc_007758E7;  // 00775E23 jmp 0x007758E7
    }
    c.eax = R32(c.esp + 0x8u);  // 00775E28 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00775E2E jz 0x00775E36
        W32(c.eax, 0x0u);  // 00775E30 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00775E36 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00775E3C jz 0x00775E44
        W32(c.eax, 0x458F30u);  // 00775E3E mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00775E44 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00775E4A jz 0x00775E52
        W32(c.eax, 0x0u);  // 00775E4C mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00775E52 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0077723C;  // 00775E58 jz 0x0077723C
    W32(c.eax, 0x458EC0u);  // 00775E5E mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00775E64 ret
loc_00775E65:
    if (c.eax > 0x629AFC27u) goto loc_0077620A;  // 00775E6A jnbe 0x0077620A
    if (c.eax == 0x629AFC27u) goto loc_007758ED;  // 00775E70 jz 0x007758ED
    if (c.eax > 0x4C202FDEu) goto loc_00776042;  // 00775E7B jnbe 0x00776042
    if (c.eax == 0x4C202FDEu) goto loc_0077585E;  // 00775E81 jz 0x0077585E
    if (c.eax > 0x3D130364u) goto loc_00775F6D;  // 00775E8C jnbe 0x00775F6D
    if (c.eax == 0x3D130364u) goto loc_007756D2;  // 00775E92 jz 0x007756D2
    if (c.eax <= 0x358AD77Bu) {  // 00775E9D jnbe 0x00775EF2
        if (c.eax == 0x358AD77Bu) goto loc_00775947;  // 00775E9F jz 0x00775947
        if (c.eax <= 0x32292CF8u) {  // 00775EAA jnbe 0x00775ED2
            if (c.eax == 0x32292CF8u) goto loc_007758ED;  // 00775EAC jz 0x007758ED
            if (c.eax == 0x30248704u) goto loc_007756D2;  // 00775EB7 jz 0x007756D2
            if (c.eax == 0x31AAF853u) goto loc_00775CBC;  // 00775EC2 jz 0x00775CBC
            zf = c.eax == 0x32222D6Eu;  // 00775EC8 cmp eax, 0x32222D6E
            goto loc_007758E7;  // 00775ECD jmp 0x007758E7
        }
        if (c.eax == 0x33197128u) goto loc_00777204;  // 00775ED7 jz 0x00777204
        if (c.eax == 0x33A4EA6Cu) goto loc_007758ED;  // 00775EE2 jz 0x007758ED
        zf = c.eax == 0x34314719u;  // 00775EE8 cmp eax, 0x34314719
        goto loc_00775858;  // 00775EED jmp 0x00775858
    }
    if (c.eax > 0x384AD510u) goto loc_00775F58;  // 00775EF7 jnbe 0x00775F58
    if (c.eax == 0x384AD510u) goto loc_00775F1B;  // 00775EF9 jz 0x00775F1B
    if (c.eax == 0x35EE66AFu) goto loc_00775A5A;  // 00775F00 jz 0x00775A5A
    if (c.eax == 0x35F3ABC6u) goto loc_00777204;  // 00775F0B jz 0x00777204
    zf = c.eax == 0x380A75C4u;  // 00775F11 cmp eax, 0x380A75C4
    goto loc_007758E7;  // 00775F16 jmp 0x007758E7
loc_00775F1B:
    c.eax = R32(c.esp + 0x8u);  // 00775F1B mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00775F21 jz 0x00775F29
        W32(c.eax, 0x0u);  // 00775F23 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00775F29 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00775F2F jz 0x00775F37
        W32(c.eax, 0x458F30u);  // 00775F31 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00775F37 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00775F3D jz 0x00775F45
        W32(c.eax, 0x0u);  // 00775F3F mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00775F45 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0077723C;  // 00775F4B jz 0x0077723C
    W32(c.eax, 0x458EC0u);  // 00775F51 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00775F57 ret
loc_00775F58:
    if (c.eax == 0x3873520Au) goto loc_00775A5A;  // 00775F5D jz 0x00775A5A
    zf = c.eax == 0x3BFCF651u;  // 00775F63 cmp eax, 0x3BFCF651
    goto loc_00777202;  // 00775F68 jmp 0x00777202
loc_00775F6D:
    if (c.eax <= 0x460BF109u) {  // 00775F72 jnbe 0x00775FC7
        if (c.eax == 0x460BF109u) goto loc_007758ED;  // 00775F74 jz 0x007758ED
        if (c.eax <= 0x41A569D7u) {  // 00775F7F jnbe 0x00775FA7
            if (c.eax == 0x41A569D7u) goto loc_00775A5A;  // 00775F81 jz 0x00775A5A
            if (c.eax == 0x3D396AD0u) goto loc_00777204;  // 00775F8C jz 0x00777204
            if (c.eax == 0x3DBA7DEAu) goto loc_00775A5A;  // 00775F97 jz 0x00775A5A
            zf = c.eax == 0x3FD9BE84u;  // 00775F9D cmp eax, 0x3FD9BE84
            goto loc_00775941;  // 00775FA2 jmp 0x00775941
        }
        if (c.eax == 0x41A849D7u) goto loc_00777204;  // 00775FAC jz 0x00777204
        if (c.eax == 0x4225D5C5u) goto loc_00775CBC;  // 00775FB7 jz 0x00775CBC
        zf = c.eax == 0x42F377F3u;  // 00775FBD cmp eax, 0x42F377F3
        goto loc_00775941;  // 00775FC2 jmp 0x00775941
    }
    if (c.eax > 0x4A3B5A6Cu) goto loc_0077602D;  // 00775FCC jnbe 0x0077602D
    if (c.eax == 0x4A3B5A6Cu) goto loc_007758ED;  // 00775FCE jz 0x007758ED
    if (c.eax == 0x46861906u) goto loc_00777204;  // 00775FD9 jz 0x00777204
    if (c.eax == 0x474F5086u) goto loc_00775FF0;  // 00775FE4 jz 0x00775FF0
    zf = c.eax == 0x484FD687u;  // 00775FE6 cmp eax, 0x484FD687
    goto loc_007758E7;  // 00775FEB jmp 0x007758E7
loc_00775FF0:
    c.eax = R32(c.esp + 0x8u);  // 00775FF0 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00775FF6 jz 0x00775FFE
        W32(c.eax, 0x0u);  // 00775FF8 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00775FFE mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00776004 jz 0x0077600C
        W32(c.eax, 0x458F30u);  // 00776006 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 0077600C mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00776012 jz 0x0077601A
        W32(c.eax, 0x0u);  // 00776014 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 0077601A mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0077723C;  // 00776020 jz 0x0077723C
    W32(c.eax, 0x458EC0u);  // 00776026 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 0077602C ret
loc_0077602D:
    if (c.eax == 0x4AF51227u) goto loc_007758ED;  // 00776032 jz 0x007758ED
    zf = c.eax == 0x4B1FAFE5u;  // 00776038 cmp eax, 0x4B1FAFE5
    goto loc_007758E7;  // 0077603D jmp 0x007758E7
loc_00776042:
    if (c.eax > 0x55576ED6u) goto loc_0077616E;  // 00776047 jnbe 0x0077616E
    if (c.eax == 0x55576ED6u) goto loc_00777204;  // 0077604D jz 0x00777204
    if (c.eax > 0x512D9463u) goto loc_0077612C;  // 00776058 jnbe 0x0077612C
    if (c.eax == 0x512D9463u) goto loc_007760EF;  // 0077605E jz 0x007760EF
    if (c.eax <= 0x4CED49F6u) {  // 00776069 jnbe 0x00776091
        if (c.eax == 0x4CED49F6u) goto loc_00775674;  // 0077606B jz 0x00775674
        if (c.eax == 0x4C5A47B9u) goto loc_007758ED;  // 00776076 jz 0x007758ED
        if (c.eax == 0x4C7E3571u) goto loc_007758ED;  // 00776081 jz 0x007758ED
        zf = c.eax == 0x4C9E9556u;  // 00776087 cmp eax, 0x4C9E9556
        goto loc_00775CB6;  // 0077608C jmp 0x00775CB6
    }
    if (c.eax == 0x4D917BA7u) goto loc_007758ED;  // 00776096 jz 0x007758ED
    if (c.eax == 0x4DE32B74u) goto loc_00775947;  // 007760A1 jz 0x00775947
    if (c.eax != 0x4F7C0A56u) goto loc_0077723C;  // 007760AC jnz 0x0077723C
loc_007760B2:
    c.eax = R32(c.esp + 0x8u);  // 007760B2 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007760B8 jz 0x007760C0
        W32(c.eax, 0x0u);  // 007760BA mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 007760C0 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007760C6 jz 0x007760CE
        W32(c.eax, 0x45D030u);  // 007760C8 mov dword ptr [eax], 0x45D030
    }
    c.eax = R32(c.esp + 0x10u);  // 007760CE mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007760D4 jz 0x007760DC
        W32(c.eax, 0x0u);  // 007760D6 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007760DC mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0077723C;  // 007760E2 jz 0x0077723C
    W32(c.eax, 0x45E330u);  // 007760E8 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 007760EE ret
loc_007760EF:
    c.eax = R32(c.esp + 0x8u);  // 007760EF mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007760F5 jz 0x007760FD
        W32(c.eax, 0x0u);  // 007760F7 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 007760FD mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00776103 jz 0x0077610B
        W32(c.eax, 0x45E1B0u);  // 00776105 mov dword ptr [eax], 0x45E1B0
    }
    c.eax = R32(c.esp + 0x10u);  // 0077610B mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00776111 jz 0x00776119
        W32(c.eax, 0x0u);  // 00776113 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00776119 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0077723C;  // 0077611F jz 0x0077723C
    W32(c.eax, 0x45E330u);  // 00776125 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 0077612B ret
loc_0077612C:
    if (c.eax <= 0x552CFCABu) {  // 00776131 jnbe 0x00776159
        if (c.eax == 0x552CFCABu) goto loc_0077585E;  // 00776133 jz 0x0077585E
        if (c.eax == 0x515816FAu) goto loc_00775A5A;  // 0077613E jz 0x00775A5A
        if (c.eax == 0x521B4BF0u) goto loc_007758ED;  // 00776149 jz 0x007758ED
        zf = c.eax == 0x54E90118u;  // 0077614F cmp eax, 0x54E90118
        goto loc_007758E7;  // 00776154 jmp 0x007758E7
    }
    if (c.eax == 0x5553515Du) goto loc_00775CBC;  // 0077615E jz 0x00775CBC
    zf = c.eax == 0x555635D6u;  // 00776164 cmp eax, 0x555635D6
    goto loc_00777202;  // 00776169 jmp 0x00777202
loc_0077616E:
    if (c.eax <= 0x5F01D656u) {  // 00776173 jnbe 0x007761C8
        if (c.eax == 0x5F01D656u) goto loc_007758ED;  // 00776175 jz 0x007758ED
        if (c.eax <= 0x59CB9DD1u) {  // 00776180 jnbe 0x007761A8
            if (c.eax == 0x59CB9DD1u) goto loc_00775947;  // 00776182 jz 0x00775947
            if (c.eax == 0x56AED3DAu) goto loc_007758ED;  // 0077618D jz 0x007758ED
            if (c.eax == 0x58489939u) goto loc_00777204;  // 00776198 jz 0x00777204
            zf = c.eax == 0x599FDCF6u;  // 0077619E cmp eax, 0x599FDCF6
            goto loc_007758E7;  // 007761A3 jmp 0x007758E7
        }
        if (c.eax == 0x5CD3D8B8u) goto loc_007758ED;  // 007761AD jz 0x007758ED
        if (c.eax == 0x5E1A2A0Cu) goto loc_007758ED;  // 007761B8 jz 0x007758ED
        zf = c.eax == 0x5E241A2Au;  // 007761BE cmp eax, 0x5E241A2A
        goto loc_0077566E;  // 007761C3 jmp 0x0077566E
    }
    if (c.eax <= 0x60A41C54u) {  // 007761CD jnbe 0x007761F5
        if (c.eax == 0x60A41C54u) goto loc_007758ED;  // 007761CF jz 0x007758ED
        if (c.eax == 0x60046515u) goto loc_007758ED;  // 007761DA jz 0x007758ED
        if (c.eax == 0x602384D4u) goto loc_0077585E;  // 007761E5 jz 0x0077585E
        zf = c.eax == 0x6067ECE3u;  // 007761EB cmp eax, 0x6067ECE3
        goto loc_007758E7;  // 007761F0 jmp 0x007758E7
    }
    if (c.eax == 0x60D7DF22u) goto loc_007758ED;  // 007761FA jz 0x007758ED
    zf = c.eax == 0x62271501u;  // 00776200 cmp eax, 0x62271501
    goto loc_007758E7;  // 00776205 jmp 0x007758E7
loc_0077620A:
    if (c.eax > 0x7599373Du) goto loc_007763E5;  // 0077620F jnbe 0x007763E5
    if (c.eax == 0x7599373Du) goto loc_007758ED;  // 00776215 jz 0x007758ED
    if (c.eax > 0x6C663F49u) goto loc_00776343;  // 00776220 jnbe 0x00776343
    if (c.eax == 0x6C663F49u) goto loc_00775A5A;  // 00776226 jz 0x00775A5A
    if (c.eax > 0x66DB43F0u) goto loc_007762C8;  // 00776231 jnbe 0x007762C8
    if (c.eax == 0x66DB43F0u) goto loc_00775A5A;  // 00776237 jz 0x00775A5A
    if (c.eax > 0x65E5EDA6u) goto loc_007762A8;  // 00776242 jnbe 0x007762A8
    if (c.eax == 0x65E5EDA6u) goto loc_007758ED;  // 00776244 jz 0x007758ED
    if (c.eax == 0x644536D0u) goto loc_007758ED;  // 0077624F jz 0x007758ED
    if (c.eax == 0x64D387A6u) goto loc_00777204;  // 0077625A jz 0x00777204
    zf = c.eax == 0x65637EE2u;  // 00776260 cmp eax, 0x65637EE2
loc_00776265:
    if (!zf) goto loc_0077723C;  // 00776265 jnz 0x0077723C
loc_0077626B:
    c.eax = R32(c.esp + 0x8u);  // 0077626B mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00776271 jz 0x00776279
        W32(c.eax, 0x0u);  // 00776273 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00776279 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0077627F jz 0x00776287
        W32(c.eax, 0x458F30u);  // 00776281 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00776287 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 0077628D jz 0x00776295
        W32(c.eax, 0x0u);  // 0077628F mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00776295 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0077723C;  // 0077629B jz 0x0077723C
    W32(c.eax, 0x458EC0u);  // 007762A1 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 007762A7 ret
loc_007762A8:
    if (c.eax == 0x6671D055u) goto loc_00775CBC;  // 007762AD jz 0x00775CBC
    if (c.eax == 0x66973BEEu) goto loc_007756D2;  // 007762B8 jz 0x007756D2
    zf = c.eax == 0x66A44409u;  // 007762BE cmp eax, 0x66A44409
    goto loc_007756CC;  // 007762C3 jmp 0x007756CC
loc_007762C8:
    if (c.eax <= 0x6A80EC39u) {  // 007762CD jnbe 0x007762F5
        if (c.eax == 0x6A80EC39u) goto loc_00775A5A;  // 007762CF jz 0x00775A5A
        if (c.eax == 0x677E856Bu) goto loc_007760EF;  // 007762DA jz 0x007760EF
        if (c.eax == 0x682EA6E9u) goto loc_007756D2;  // 007762E5 jz 0x007756D2
        zf = c.eax == 0x6937C3B9u;  // 007762EB cmp eax, 0x6937C3B9
        goto loc_00775A54;  // 007762F0 jmp 0x00775A54
    }
    if (c.eax != 0x6BD99ABBu) {  // 007762FA jz 0x00776306
        zf = c.eax == 0x6C663E5Fu;  // 007762FC cmp eax, 0x6C663E5F
        goto loc_00775A54;  // 00776301 jmp 0x00775A54
    }
    c.eax = R32(c.esp + 0x8u);  // 00776306 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0077630C jz 0x00776314
        W32(c.eax, 0x0u);  // 0077630E mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00776314 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 0077631A jz 0x00776322
        W32(c.eax, 0x458F30u);  // 0077631C mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 00776322 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00776328 jz 0x00776330
        W32(c.eax, 0x0u);  // 0077632A mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00776330 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0077723C;  // 00776336 jz 0x0077723C
    W32(c.eax, 0x458EC0u);  // 0077633C mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 00776342 ret
loc_00776343:
    if (c.eax <= 0x70C2E5BBu) {  // 00776348 jnbe 0x007763A3
        if (c.eax == 0x70C2E5BBu) goto loc_007758ED;  // 0077634A jz 0x007758ED
        if (c.eax <= 0x6E62EEDDu) {  // 00776355 jnbe 0x00776383
            if (c.eax == 0x6E62EEDDu) goto loc_00775A5A;  // 00776357 jz 0x00775A5A
            if (c.eax == 0x6CFAD87Au) goto loc_00777204;  // 00776362 jz 0x00777204
            if (c.eax == 0x6D482943u) goto loc_00777204;  // 0077636D jz 0x00777204
            if (c.eax != 0x6DCB7C56u) goto loc_0077723C;  // 00776378 jnz 0x0077723C
            goto loc_00775FF0;  // 0077637E jmp 0x00775FF0
        }
        if (c.eax == 0x6E688ECDu) goto loc_00775CBC;  // 00776388 jz 0x00775CBC
        if (c.eax == 0x6F631B0Eu) goto loc_00775947;  // 00776393 jz 0x00775947
        zf = c.eax == 0x6FF72745u;  // 00776399 cmp eax, 0x6FF72745
        goto loc_00776AF3;  // 0077639E jmp 0x00776AF3
    }
    if (c.eax <= 0x73623F0Du) {  // 007763A8 jnbe 0x007763D0
        if (c.eax == 0x73623F0Du) goto loc_007758ED;  // 007763AA jz 0x007758ED
        if (c.eax == 0x7212D405u) goto loc_007758ED;  // 007763B5 jz 0x007758ED
        if (c.eax == 0x7212D513u) goto loc_007758ED;  // 007763C0 jz 0x007758ED
        zf = c.eax == 0x72E59FFDu;  // 007763C6 cmp eax, 0x72E59FFD
        goto loc_00775941;  // 007763CB jmp 0x00775941
    }
    if (c.eax == 0x747CDE6Cu) goto loc_007758ED;  // 007763D5 jz 0x007758ED
    zf = c.eax == 0x75545F54u;  // 007763DB cmp eax, 0x75545F54
    goto loc_00777202;  // 007763E0 jmp 0x00777202
loc_007763E5:
    if (c.eax <= 0x7AEB941Au) {  // 007763EA jnbe 0x00776492
        if (c.eax == 0x7AEB941Au) goto loc_00776AF9;  // 007763F0 jz 0x00776AF9
        if (c.eax <= 0x7790B9A1u) {  // 007763FB jnbe 0x00776450
            if (c.eax == 0x7790B9A1u) goto loc_007758ED;  // 007763FD jz 0x007758ED
            if (c.eax <= 0x766FE577u) {  // 00776408 jnbe 0x00776430
                if (c.eax == 0x766FE577u) goto loc_00775A5A;  // 0077640A jz 0x00775A5A
                if (c.eax == 0x75C85F71u) goto loc_0077585E;  // 00776415 jz 0x0077585E
                if (c.eax == 0x75F8CAEAu) goto loc_00777204;  // 00776420 jz 0x00777204
                zf = c.eax == 0x764918AEu;  // 00776426 cmp eax, 0x764918AE
                goto loc_00775941;  // 0077642B jmp 0x00775941
            }
            if (c.eax == 0x77123C0Fu) goto loc_007758ED;  // 00776435 jz 0x007758ED
            if (c.eax == 0x77123D19u) goto loc_007758ED;  // 00776440 jz 0x007758ED
            zf = c.eax == 0x77749BE9u;  // 00776446 cmp eax, 0x77749BE9
            goto loc_007758E7;  // 0077644B jmp 0x007758E7
        }
        if (c.eax <= 0x7954A99Eu) {  // 00776455 jnbe 0x0077647D
            if (c.eax == 0x7954A99Eu) goto loc_007758ED;  // 00776457 jz 0x007758ED
            if (c.eax == 0x77F1E6FAu) goto loc_007758ED;  // 00776462 jz 0x007758ED
            if (c.eax == 0x78063481u) goto loc_007758ED;  // 0077646D jz 0x007758ED
            zf = c.eax == 0x788065EBu;  // 00776473 cmp eax, 0x788065EB
            goto loc_00775858;  // 00776478 jmp 0x00775858
        }
        if (c.eax == 0x7A6BF1DDu) goto loc_00777204;  // 00776482 jz 0x00777204
        zf = c.eax == 0x7AB1FDF4u;  // 00776488 cmp eax, 0x7AB1FDF4
        goto loc_007758E7;  // 0077648D jmp 0x007758E7
    }
    if (c.eax <= 0x7FA1FC35u) {  // 00776497 jnbe 0x007764EC
        if (c.eax == 0x7FA1FC35u) goto loc_007758ED;  // 00776499 jz 0x007758ED
        if (c.eax <= 0x7BC62F6Eu) {  // 007764A4 jnbe 0x007764CC
            if (c.eax == 0x7BC62F6Eu) goto loc_00775947;  // 007764A6 jz 0x00775947
            if (c.eax == 0x7B1E85BAu) goto loc_007758ED;  // 007764B1 jz 0x007758ED
            if (c.eax == 0x7B6F1CB4u) goto loc_0077585E;  // 007764BC jz 0x0077585E
            zf = c.eax == 0x7B74EA2Fu;  // 007764C2 cmp eax, 0x7B74EA2F
            goto loc_007758E7;  // 007764C7 jmp 0x007758E7
        }
        if (c.eax == 0x7C52AC8Eu) goto loc_00777204;  // 007764D1 jz 0x00777204
        if (c.eax == 0x7D9F2C49u) goto loc_00775CBC;  // 007764DC jz 0x00775CBC
        zf = c.eax == 0x7F3C9F90u;  // 007764E2 cmp eax, 0x7F3C9F90
        goto loc_007758E7;  // 007764E7 jmp 0x007758E7
    }
    if (c.eax <= 0x80658B23u) {  // 007764F1 jnbe 0x00776519
        if (c.eax == 0x80658B23u) goto loc_007758ED;  // 007764F3 jz 0x007758ED
        if (c.eax == 0x8007A3D3u) goto loc_00777204;  // 007764FE jz 0x00777204
        if (c.eax == 0x8035694Du) goto loc_00777204;  // 00776509 jz 0x00777204
        zf = c.eax == 0x8064B64Fu;  // 0077650F cmp eax, 0x8064B64F
        goto loc_00777202;  // 00776514 jmp 0x00777202
    }
    if (c.eax == 0x807116C4u) goto loc_00775A5A;  // 0077651E jz 0x00775A5A
    zf = c.eax == 0x80BDB846u;  // 00776524 cmp eax, 0x80BDB846
    goto loc_00775858;  // 00776529 jmp 0x00775858
loc_0077652E:
    if (c.eax > 0xBE149B8Cu) goto loc_00776B4B;  // 00776533 jnbe 0x00776B4B
    if (c.eax == 0xBE149B8Cu) goto loc_00775A5A;  // 00776539 jz 0x00775A5A
    if (c.eax <= 0xA027AABFu) {  // 00776544 jnbe 0x0077682C
        if (c.eax == 0xA027AABFu) goto loc_007758ED;  // 0077654A jz 0x007758ED
        if (c.eax <= 0x93348A05u) {  // 00776555 jnbe 0x007766AA
            if (c.eax == 0x93348A05u) goto loc_007756D2;  // 0077655B jz 0x007756D2
            if (c.eax <= 0x85644AAAu) {  // 00776566 jnbe 0x0077660E
                if (c.eax == 0x85644AAAu) goto loc_007760B2;  // 0077656C jz 0x007760B2
                if (c.eax <= 0x81F1FDCBu) {  // 00776577 jnbe 0x007765CC
                    if (c.eax == 0x81F1FDCBu) goto loc_00775947;  // 00776579 jz 0x00775947
                    if (c.eax <= 0x8135A338u) {  // 00776584 jnbe 0x007765AC
                        if (c.eax == 0x8135A338u) goto loc_007758ED;  // 00776586 jz 0x007758ED
                        if (c.eax == 0x81047339u) goto loc_00777204;  // 00776591 jz 0x00777204
                        if (c.eax == 0x8109A0A9u) goto loc_007758ED;  // 0077659C jz 0x007758ED
                        zf = c.eax == 0x810BB259u;  // 007765A2 cmp eax, 0x810BB259
                        goto loc_007758E7;  // 007765A7 jmp 0x007758E7
                    }
                    if (c.eax == 0x8166D37Cu) goto loc_00775A5A;  // 007765B1 jz 0x00775A5A
                    if (c.eax == 0x8177124Fu) goto loc_007758ED;  // 007765BC jz 0x007758ED
                    zf = c.eax == 0x81EA0DD3u;  // 007765C2 cmp eax, 0x81EA0DD3
                    goto loc_00777202;  // 007765C7 jmp 0x00777202
                }
                if (c.eax <= 0x846E35F4u) {  // 007765D1 jnbe 0x007765F9
                    if (c.eax == 0x846E35F4u) goto loc_007758ED;  // 007765D3 jz 0x007758ED
                    if (c.eax == 0x83048760u) goto loc_00777204;  // 007765DE jz 0x00777204
                    if (c.eax == 0x838D6A89u) goto loc_00775A5A;  // 007765E9 jz 0x00775A5A
                    zf = c.eax == 0x83CCAF2Au;  // 007765EF cmp eax, 0x83CCAF2A
                    goto loc_00775858;  // 007765F4 jmp 0x00775858
                }
                if (c.eax == 0x846E4EEAu) goto loc_00776AF9;  // 007765FE jz 0x00776AF9
                zf = c.eax == 0x8473DD9Du;  // 00776604 cmp eax, 0x8473DD9D
                goto loc_007758E7;  // 00776609 jmp 0x007758E7
            }
            if (c.eax <= 0x8BBF13FEu) {  // 00776613 jnbe 0x00776668
                if (c.eax == 0x8BBF13FEu) goto loc_007758ED;  // 00776615 jz 0x007758ED
                if (c.eax <= 0x8903EF3Cu) {  // 00776620 jnbe 0x00776648
                    if (c.eax == 0x8903EF3Cu) goto loc_0077585E;  // 00776622 jz 0x0077585E
                    if (c.eax == 0x872C50BFu) goto loc_007758ED;  // 0077662D jz 0x007758ED
                    if (c.eax == 0x88260B0Du) goto loc_0077585E;  // 00776638 jz 0x0077585E
                    zf = c.eax == 0x88C31FB5u;  // 0077663E cmp eax, 0x88C31FB5
                    goto loc_007758E7;  // 00776643 jmp 0x007758E7
                }
                if (c.eax == 0x8969D6D6u) goto loc_00775674;  // 0077664D jz 0x00775674
                if (c.eax == 0x8B05303Fu) goto loc_00776AF9;  // 00776658 jz 0x00776AF9
                zf = c.eax == 0x8BBE4822u;  // 0077665E cmp eax, 0x8BBE4822
                goto loc_007758E7;  // 00776663 jmp 0x007758E7
            }
            if (c.eax <= 0x900ED884u) {  // 0077666D jnbe 0x00776695
                if (c.eax == 0x900ED884u) goto loc_007758ED;  // 0077666F jz 0x007758ED
                if (c.eax == 0x8C05EF86u) goto loc_007758ED;  // 0077667A jz 0x007758ED
                if (c.eax == 0x8CB5047Au) goto loc_00775947;  // 00776685 jz 0x00775947
                zf = c.eax == 0x8EF2AD7Cu;  // 0077668B cmp eax, 0x8EF2AD7C
                goto loc_007758E7;  // 00776690 jmp 0x007758E7
            }
            if (c.eax == 0x90E6CDC7u) goto loc_00775CBC;  // 0077669A jz 0x00775CBC
            zf = c.eax == 0x916AA46Cu;  // 007766A0 cmp eax, 0x916AA46C
            goto loc_007758E7;  // 007766A5 jmp 0x007758E7
        }
        if (c.eax <= 0x99CCF0CCu) {  // 007766AF jnbe 0x00776757
            if (c.eax == 0x99CCF0CCu) goto loc_007758ED;  // 007766B5 jz 0x007758ED
            if (c.eax <= 0x976440C4u) {  // 007766C0 jnbe 0x00776715
                if (c.eax == 0x976440C4u) goto loc_00777204;  // 007766C2 jz 0x00777204
                if (c.eax <= 0x94CE2DCBu) {  // 007766CD jnbe 0x007766F5
                    if (c.eax == 0x94CE2DCBu) goto loc_007758ED;  // 007766CF jz 0x007758ED
                    if (c.eax == 0x93572AC3u) goto loc_00777204;  // 007766DA jz 0x00777204
                    if (c.eax == 0x93655872u) goto loc_00775A5A;  // 007766E5 jz 0x00775A5A
                    zf = c.eax == 0x93C3CF6Cu;  // 007766EB cmp eax, 0x93C3CF6C
                    goto loc_007758E7;  // 007766F0 jmp 0x007758E7
                }
                if (c.eax == 0x95B9EDC3u) goto loc_007758ED;  // 007766FA jz 0x007758ED
                if (c.eax == 0x95EC6A8Du) goto loc_007758ED;  // 00776705 jz 0x007758ED
                zf = c.eax == 0x96F9883Fu;  // 0077670B cmp eax, 0x96F9883F
                goto loc_007758E7;  // 00776710 jmp 0x007758E7
            }
            if (c.eax <= 0x98D8D171u) {  // 0077671A jnbe 0x00776742
                if (c.eax == 0x98D8D171u) goto loc_0077585E;  // 0077671C jz 0x0077585E
                if (c.eax == 0x97C730FDu) goto loc_00775947;  // 00776727 jz 0x00775947
                if (c.eax == 0x97C82B3Du) goto loc_007758ED;  // 00776732 jz 0x007758ED
                zf = c.eax == 0x98B54D9Fu;  // 00776738 cmp eax, 0x98B54D9F
                goto loc_00775A54;  // 0077673D jmp 0x00775A54
            }
            if (c.eax == 0x99CA82D7u) goto loc_00777204;  // 00776747 jz 0x00777204
            zf = c.eax == 0x99CB8902u;  // 0077674D cmp eax, 0x99CB8902
            goto loc_007758E7;  // 00776752 jmp 0x007758E7
        }
        if (c.eax <= 0x9C1519ACu) {  // 0077675C jnbe 0x007767B1
            if (c.eax == 0x9C1519ACu) goto loc_00777204;  // 0077675E jz 0x00777204
            if (c.eax <= 0x9A7145F5u) {  // 00776769 jnbe 0x00776791
                if (c.eax == 0x9A7145F5u) goto loc_007756D2;  // 0077676B jz 0x007756D2
                if (c.eax == 0x9A44DF1Eu) goto loc_00775A5A;  // 00776776 jz 0x00775A5A
                if (c.eax == 0x9A652FCDu) goto loc_007758ED;  // 00776781 jz 0x007758ED
                zf = c.eax == 0x9A6E4D8Au;  // 00776787 cmp eax, 0x9A6E4D8A
                goto loc_00776AF3;  // 0077678C jmp 0x00776AF3
            }
            if (c.eax == 0x9AEC9C1Au) goto loc_007758ED;  // 00776796 jz 0x007758ED
            if (c.eax == 0x9AF3E4C4u) goto loc_007756D2;  // 007767A1 jz 0x007756D2
            zf = c.eax == 0x9C0E3C3Du;  // 007767A7 cmp eax, 0x9C0E3C3D
            goto loc_007758E7;  // 007767AC jmp 0x007758E7
        }
        if (c.eax <= 0x9ECCE58Au) {  // 007767B6 jnbe 0x007767DE
            if (c.eax == 0x9ECCE58Au) goto loc_00775674;  // 007767B8 jz 0x00775674
            if (c.eax == 0x9CAD0B77u) goto loc_007758ED;  // 007767C3 jz 0x007758ED
            if (c.eax == 0x9DC74345u) goto loc_007756D2;  // 007767CE jz 0x007756D2
            zf = c.eax == 0x9E8B61C4u;  // 007767D4 cmp eax, 0x9E8B61C4
            goto loc_00777202;  // 007767D9 jmp 0x00777202
        }
        if (c.eax != 0x9EF08B23u) {  // 007767E3 jz 0x007767EF
            zf = c.eax == 0x9F19950Cu;  // 007767E5 cmp eax, 0x9F19950C
            goto loc_00777202;  // 007767EA jmp 0x00777202
        }
        c.eax = R32(c.esp + 0x8u);  // 007767EF mov eax, [esp+0x08]
        if (c.eax != 0) {  // 007767F5 jz 0x007767FD
            W32(c.eax, 0x0u);  // 007767F7 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 007767FD mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 00776803 jz 0x0077680B
            W32(c.eax, 0x45E1B0u);  // 00776805 mov dword ptr [eax], 0x45E1B0
        }
        c.eax = R32(c.esp + 0x10u);  // 0077680B mov eax, [esp+0x10]
        if (c.eax != 0) {  // 00776811 jz 0x00776819
            W32(c.eax, 0x0u);  // 00776813 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 00776819 mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_0077723C;  // 0077681F jz 0x0077723C
        W32(c.eax, 0x45E330u);  // 00776825 mov dword ptr [eax], 0x45E330
        return Ret(c);  // 0077682B ret
    }
    if (c.eax <= 0xAF6FD78Fu) {  // 00776831 jnbe 0x007769C4
        if (c.eax == 0xAF6FD78Fu) goto loc_00775CBC;  // 00776837 jz 0x00775CBC
        if (c.eax <= 0xA8CD6CB7u) {  // 00776842 jnbe 0x007768EA
            if (c.eax == 0xA8CD6CB7u) goto loc_007758ED;  // 00776848 jz 0x007758ED
            if (c.eax <= 0xA287DC52u) {  // 00776853 jnbe 0x007768A8
                if (c.eax == 0xA287DC52u) goto loc_0077585E;  // 00776855 jz 0x0077585E
                if (c.eax <= 0xA1763CC1u) {  // 00776860 jnbe 0x00776888
                    if (c.eax == 0xA1763CC1u) goto loc_00777204;  // 00776862 jz 0x00777204
                    if (c.eax == 0xA066A2F6u) goto loc_00777204;  // 0077686D jz 0x00777204
                    if (c.eax == 0xA0A79061u) goto loc_007758ED;  // 00776878 jz 0x007758ED
                    zf = c.eax == 0xA171373Fu;  // 0077687E cmp eax, 0xA171373F
                    goto loc_00775A54;  // 00776883 jmp 0x00775A54
                }
                if (c.eax == 0xA1930943u) goto loc_007758ED;  // 0077688D jz 0x007758ED
                if (c.eax == 0xA22FA6BAu) goto loc_00775A5A;  // 00776898 jz 0x00775A5A
                zf = c.eax == 0xA264FBF5u;  // 0077689E cmp eax, 0xA264FBF5
                goto loc_00777202;  // 007768A3 jmp 0x00777202
            }
            if (c.eax <= 0xA3D681E3u) {  // 007768AD jnbe 0x007768D5
                if (c.eax == 0xA3D681E3u) goto loc_00777204;  // 007768AF jz 0x00777204
                if (c.eax == 0xA31C116Eu) goto loc_007758ED;  // 007768BA jz 0x007758ED
                if (c.eax == 0xA33A251Du) goto loc_00775FF0;  // 007768C5 jz 0x00775FF0
                zf = c.eax == 0xA3B8E90Eu;  // 007768CB cmp eax, 0xA3B8E90E
                goto loc_00775A54;  // 007768D0 jmp 0x00775A54
            }
            if (c.eax == 0xA78B2C24u) goto loc_0077626B;  // 007768DA jz 0x0077626B
            zf = c.eax == 0xA7AD4A18u;  // 007768E0 cmp eax, 0xA7AD4A18
            goto loc_007758E7;  // 007768E5 jmp 0x007758E7
        }
        if (c.eax <= 0xAC91E5FBu) {  // 007768EF jnbe 0x00776944
            if (c.eax == 0xAC91E5FBu) goto loc_007758ED;  // 007768F1 jz 0x007758ED
            if (c.eax <= 0xAA3CDDDEu) {  // 007768FC jnbe 0x00776924
                if (c.eax == 0xAA3CDDDEu) goto loc_0077585E;  // 007768FE jz 0x0077585E
                if (c.eax == 0xA8CE4655u) goto loc_007758ED;  // 00776909 jz 0x007758ED
                if (c.eax == 0xAA24D8BAu) goto loc_007758ED;  // 00776914 jz 0x007758ED
                zf = c.eax == 0xAA35A0B5u;  // 0077691A cmp eax, 0xAA35A0B5
                goto loc_007758E7;  // 0077691F jmp 0x007758E7
            }
            if (c.eax == 0xAA7E54B7u) goto loc_007758ED;  // 00776929 jz 0x007758ED
            if (c.eax == 0xABC1DF0Au) goto loc_007758ED;  // 00776934 jz 0x007758ED
            zf = c.eax == 0xAC835695u;  // 0077693A cmp eax, 0xAC835695
            goto loc_00775858;  // 0077693F jmp 0x00775858
        }
        if (c.eax <= 0xAEB1527Du) {  // 00776949 jnbe 0x007769AF
            if (c.eax == 0xAEB1527Du) goto loc_007756D2;  // 0077694B jz 0x007756D2
            if (c.eax == 0xAD6D6FD5u) goto loc_007758ED;  // 00776956 jz 0x007758ED
            if (c.eax == 0xAD8F34A0u) goto loc_007758ED;  // 00776961 jz 0x007758ED
            if (c.eax != 0xAEAE4E0Bu) goto loc_0077723C;  // 0077696C jnz 0x0077723C
            c.eax = R32(c.esp + 0x8u);  // 00776972 mov eax, [esp+0x08]
            if (c.eax != 0) {  // 00776978 jz 0x00776980
                W32(c.eax, 0x0u);  // 0077697A mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 00776980 mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 00776986 jz 0x0077698E
                W32(c.eax, 0x45E2D0u);  // 00776988 mov dword ptr [eax], 0x45E2D0
            }
            c.eax = R32(c.esp + 0x10u);  // 0077698E mov eax, [esp+0x10]
            if (c.eax != 0) {  // 00776994 jz 0x0077699C
                W32(c.eax, 0x0u);  // 00776996 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 0077699C mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_0077723C;  // 007769A2 jz 0x0077723C
            W32(c.eax, 0x45E330u);  // 007769A8 mov dword ptr [eax], 0x45E330
            return Ret(c);  // 007769AE ret
        }
        if (c.eax == 0xAEE44119u) goto loc_0077626B;  // 007769B4 jz 0x0077626B
        zf = c.eax == 0xAEE61F94u;  // 007769BA cmp eax, 0xAEE61F94
        goto loc_00777202;  // 007769BF jmp 0x00777202
    }
    if (c.eax <= 0xB5EA7CDFu) {  // 007769C9 jnbe 0x00776A71
        if (c.eax == 0xB5EA7CDFu) goto loc_007758ED;  // 007769CF jz 0x007758ED
        if (c.eax <= 0xB2F8556Fu) {  // 007769DA jnbe 0x00776A2F
            if (c.eax == 0xB2F8556Fu) goto loc_0077585E;  // 007769DC jz 0x0077585E
            if (c.eax <= 0xB13F0C5Eu) {  // 007769E7 jnbe 0x00776A0F
                if (c.eax == 0xB13F0C5Eu) goto loc_00777204;  // 007769E9 jz 0x00777204
                if (c.eax == 0xAFF32D79u) goto loc_00777204;  // 007769F4 jz 0x00777204
                if (c.eax == 0xAFF9C3B8u) goto loc_00775A5A;  // 007769FF jz 0x00775A5A
                zf = c.eax == 0xB0996BDCu;  // 00776A05 cmp eax, 0xB0996BDC
                goto loc_0077566E;  // 00776A0A jmp 0x0077566E
            }
            if (c.eax == 0xB1812439u) goto loc_007756D2;  // 00776A14 jz 0x007756D2
            if (c.eax == 0xB210968Eu) goto loc_0077570F;  // 00776A1F jz 0x0077570F
            zf = c.eax == 0xB217897Fu;  // 00776A25 cmp eax, 0xB217897F
            goto loc_00776AF3;  // 00776A2A jmp 0x00776AF3
        }
        if (c.eax <= 0xB42C3B83u) {  // 00776A34 jnbe 0x00776A5C
            if (c.eax == 0xB42C3B83u) goto loc_007758ED;  // 00776A36 jz 0x007758ED
            if (c.eax == 0xB31E91B0u) goto loc_007758ED;  // 00776A41 jz 0x007758ED
            if (c.eax == 0xB330B301u) goto loc_007758ED;  // 00776A4C jz 0x007758ED
            zf = c.eax == 0xB3845CC4u;  // 00776A52 cmp eax, 0xB3845CC4
            goto loc_00775A54;  // 00776A57 jmp 0x00775A54
        }
        if (c.eax == 0xB527D7F6u) goto loc_00775674;  // 00776A61 jz 0x00775674
        zf = c.eax == 0xB5B3A1F8u;  // 00776A67 cmp eax, 0xB5B3A1F8
        goto loc_007758E7;  // 00776A6C jmp 0x007758E7
    }
    if (c.eax <= 0xB89AEC99u) {  // 00776A76 jnbe 0x00776ACB
        if (c.eax == 0xB89AEC99u) goto loc_007760B2;  // 00776A78 jz 0x007760B2
        if (c.eax <= 0xB6ABDC5Eu) {  // 00776A83 jnbe 0x00776AAB
            if (c.eax == 0xB6ABDC5Eu) goto loc_00777204;  // 00776A85 jz 0x00777204
            if (c.eax == 0xB5EF42C3u) goto loc_007758ED;  // 00776A90 jz 0x007758ED
            if (c.eax == 0xB61A7388u) goto loc_007758ED;  // 00776A9B jz 0x007758ED
            zf = c.eax == 0xB66101F1u;  // 00776AA1 cmp eax, 0xB66101F1
            goto loc_007758E7;  // 00776AA6 jmp 0x007758E7
        }
        if (c.eax == 0xB7F3F874u) goto loc_00775947;  // 00776AB0 jz 0x00775947
        if (c.eax == 0xB873524Fu) goto loc_00775A5A;  // 00776ABB jz 0x00775A5A
        zf = c.eax == 0xB8826C68u;  // 00776AC1 cmp eax, 0xB8826C68
        goto loc_007758E7;  // 00776AC6 jmp 0x007758E7
    }
    if (c.eax > 0xBAD1EF6Du) goto loc_00776B36;  // 00776AD0 jnbe 0x00776B36
    if (c.eax == 0xBAD1EF6Du) goto loc_00775947;  // 00776AD2 jz 0x00775947
    if (c.eax == 0xB8E86881u) goto loc_007756D2;  // 00776ADD jz 0x007756D2
    if (c.eax == 0xB8EAFADDu) goto loc_00777204;  // 00776AE8 jz 0x00777204
    zf = c.eax == 0xB9766E80u;  // 00776AEE cmp eax, 0xB9766E80
loc_00776AF3:
    if (!zf) goto loc_0077723C;  // 00776AF3 jnz 0x0077723C
loc_00776AF9:
    c.eax = R32(c.esp + 0x8u);  // 00776AF9 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 00776AFF jz 0x00776B07
        W32(c.eax, 0x0u);  // 00776B01 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 00776B07 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00776B0D jz 0x00776B15
        W32(c.eax, 0x458E40u);  // 00776B0F mov dword ptr [eax], 0x458E40
    }
    c.eax = R32(c.esp + 0x10u);  // 00776B15 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00776B1B jz 0x00776B23
        W32(c.eax, 0x0u);  // 00776B1D mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 00776B23 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0077723C;  // 00776B29 jz 0x0077723C
    W32(c.eax, 0x458F20u);  // 00776B2F mov dword ptr [eax], 0x458F20
    return Ret(c);  // 00776B35 ret
loc_00776B36:
    if (c.eax == 0xBB50E708u) goto loc_00775947;  // 00776B3B jz 0x00775947
    zf = c.eax == 0xBB86CAB1u;  // 00776B41 cmp eax, 0xBB86CAB1
    goto loc_007758E7;  // 00776B46 jmp 0x007758E7
loc_00776B4B:
    if (c.eax <= 0xDD7E1820u) {  // 00776B50 jnbe 0x00776EB6
        if (c.eax == 0xDD7E1820u) goto loc_007758ED;  // 00776B56 jz 0x007758ED
        if (c.eax <= 0xCBA2ABE2u) {  // 00776B61 jnbe 0x00776D6D
            if (c.eax != 0xCBA2ABE2u) {  // 00776B67 jz 0x00776D30
                if (c.eax <= 0xC4813666u) {  // 00776B72 jnbe 0x00776C57
                    if (c.eax != 0xC4813666u) {  // 00776B78 jz 0x00776C1A
                        if (c.eax <= 0xC0F54BD1u) {  // 00776B83 jnbe 0x00776BD8
                            if (c.eax == 0xC0F54BD1u) goto loc_0077585E;  // 00776B85 jz 0x0077585E
                            if (c.eax <= 0xBF9DC6E4u) {  // 00776B90 jnbe 0x00776BB8
                                if (c.eax == 0xBF9DC6E4u) goto loc_007758ED;  // 00776B92 jz 0x007758ED
                                if (c.eax == 0xBE5F9A9Fu) goto loc_007758ED;  // 00776B9D jz 0x007758ED
                                if (c.eax == 0xBE944753u) goto loc_0077585E;  // 00776BA8 jz 0x0077585E
                                zf = c.eax == 0xBF1ECAAAu;  // 00776BAE cmp eax, 0xBF1ECAAA
                                goto loc_00777202;  // 00776BB3 jmp 0x00777202
                            }
                            if (c.eax == 0xBFC60F36u) goto loc_00775947;  // 00776BBD jz 0x00775947
                            if (c.eax == 0xC07C63AAu) goto loc_007758ED;  // 00776BC8 jz 0x007758ED
                            zf = c.eax == 0xC0BB2676u;  // 00776BCE cmp eax, 0xC0BB2676
                            goto loc_00775858;  // 00776BD3 jmp 0x00775858
                        }
                        if (c.eax <= 0xC25F482Cu) {  // 00776BDD jnbe 0x00776C05
                            if (c.eax == 0xC25F482Cu) goto loc_00777204;  // 00776BDF jz 0x00777204
                            if (c.eax == 0xC0F54BD2u) goto loc_0077585E;  // 00776BEA jz 0x0077585E
                            if (c.eax == 0xC0F54BD3u) goto loc_0077585E;  // 00776BF5 jz 0x0077585E
                            zf = c.eax == 0xC0F54BD4u;  // 00776BFB cmp eax, 0xC0F54BD4
                            goto loc_00775858;  // 00776C00 jmp 0x00775858
                        }
                        if (c.eax == 0xC271A9CFu) goto loc_00777204;  // 00776C0A jz 0x00777204
                        zf = c.eax == 0xC3F4BDFCu;  // 00776C10 cmp eax, 0xC3F4BDFC
                        goto loc_00776265;  // 00776C15 jmp 0x00776265
                    }
                    c.eax = R32(c.esp + 0x8u);  // 00776C1A mov eax, [esp+0x08]
                    if (c.eax != 0) {  // 00776C20 jz 0x00776C28
                        W32(c.eax, 0x0u);  // 00776C22 mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0xCu);  // 00776C28 mov eax, [esp+0x0C]
                    if (c.eax != 0) {  // 00776C2E jz 0x00776C36
                        W32(c.eax, 0x458EF0u);  // 00776C30 mov dword ptr [eax], 0x458EF0
                    }
                    c.eax = R32(c.esp + 0x10u);  // 00776C36 mov eax, [esp+0x10]
                    if (c.eax != 0) {  // 00776C3C jz 0x00776C44
                        W32(c.eax, 0x0u);  // 00776C3E mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0x14u);  // 00776C44 mov eax, [esp+0x14]
                    if (c.eax == 0) goto loc_0077723C;  // 00776C4A jz 0x0077723C
                    W32(c.eax, 0x458F20u);  // 00776C50 mov dword ptr [eax], 0x458F20
                    return Ret(c);  // 00776C56 ret
                }
                if (c.eax <= 0xC786FA48u) {  // 00776C5C jnbe 0x00776CEE
                    if (c.eax == 0xC786FA48u) goto loc_007758ED;  // 00776C62 jz 0x007758ED
                    if (c.eax <= 0xC5121AEEu) {  // 00776C6D jnbe 0x00776CCE
                        if (c.eax == 0xC5121AEEu) goto loc_00775674;  // 00776C6F jz 0x00775674
                        if (c.eax == 0xC4A03F16u) goto loc_00775674;  // 00776C7A jz 0x00775674
                        if (c.eax != 0xC511E266u) {  // 00776C85 jz 0x00776C91
                            zf = c.eax == 0xC51219A9u;  // 00776C87 cmp eax, 0xC51219A9
                            goto loc_00775CB6;  // 00776C8C jmp 0x00775CB6
                        }
                        c.eax = R32(c.esp + 0x8u);  // 00776C91 mov eax, [esp+0x08]
                        if (c.eax != 0) {  // 00776C97 jz 0x00776C9F
                            W32(c.eax, 0x0u);  // 00776C99 mov dword ptr [eax], 0x00
                        }
                        c.eax = R32(c.esp + 0xCu);  // 00776C9F mov eax, [esp+0x0C]
                        if (c.eax != 0) {  // 00776CA5 jz 0x00776CAD
                            W32(c.eax, 0x458F30u);  // 00776CA7 mov dword ptr [eax], 0x458F30
                        }
                        c.eax = R32(c.esp + 0x10u);  // 00776CAD mov eax, [esp+0x10]
                        if (c.eax != 0) {  // 00776CB3 jz 0x00776CBB
                            W32(c.eax, 0x0u);  // 00776CB5 mov dword ptr [eax], 0x00
                        }
                        c.eax = R32(c.esp + 0x14u);  // 00776CBB mov eax, [esp+0x14]
                        if (c.eax == 0) goto loc_0077723C;  // 00776CC1 jz 0x0077723C
                        W32(c.eax, 0x458EC0u);  // 00776CC7 mov dword ptr [eax], 0x458EC0
                        return Ret(c);  // 00776CCD ret
                    }
                    if (c.eax == 0xC548BCB7u) goto loc_00775674;  // 00776CD3 jz 0x00775674
                    if (c.eax == 0xC54B0523u) goto loc_0077585E;  // 00776CDE jz 0x0077585E
                    zf = c.eax == 0xC6C08C3Fu;  // 00776CE4 cmp eax, 0xC6C08C3F
                    goto loc_007758E7;  // 00776CE9 jmp 0x007758E7
                }
                if (c.eax <= 0xC8CE86D6u) {  // 00776CF3 jnbe 0x00776D1B
                    if (c.eax == 0xC8CE86D6u) goto loc_0077585E;  // 00776CF5 jz 0x0077585E
                    if (c.eax == 0xC80D9FF0u) goto loc_007758ED;  // 00776D00 jz 0x007758ED
                    if (c.eax == 0xC8B638D8u) goto loc_00775A5A;  // 00776D0B jz 0x00775A5A
                    zf = c.eax == 0xC8B639CEu;  // 00776D11 cmp eax, 0xC8B639CE
                    goto loc_00775A54;  // 00776D16 jmp 0x00775A54
                }
                if (c.eax == 0xC904BB71u) goto loc_007758ED;  // 00776D20 jz 0x007758ED
                zf = c.eax == 0xCAEBA6A6u;  // 00776D26 cmp eax, 0xCAEBA6A6
                goto loc_00775941;  // 00776D2B jmp 0x00775941
            }
            c.eax = R32(c.esp + 0x8u);  // 00776D30 mov eax, [esp+0x08]
            if (c.eax != 0) {  // 00776D36 jz 0x00776D3E
                W32(c.eax, 0x0u);  // 00776D38 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 00776D3E mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 00776D44 jz 0x00776D4C
                W32(c.eax, 0x4E9BC0u);  // 00776D46 mov dword ptr [eax], 0x4E9BC0
            }
            c.eax = R32(c.esp + 0x10u);  // 00776D4C mov eax, [esp+0x10]
            if (c.eax != 0) {  // 00776D52 jz 0x00776D5A
                W32(c.eax, 0x0u);  // 00776D54 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 00776D5A mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_0077723C;  // 00776D60 jz 0x0077723C
            W32(c.eax, 0x4E9AA0u);  // 00776D66 mov dword ptr [eax], 0x4E9AA0
            return Ret(c);  // 00776D6C ret
        }
        if (c.eax <= 0xD57E151Du) {  // 00776D72 jnbe 0x00776E1A
            if (c.eax == 0xD57E151Du) goto loc_0077585E;  // 00776D78 jz 0x0077585E
            if (c.eax <= 0xCE29C482u) {  // 00776D83 jnbe 0x00776DD8
                if (c.eax == 0xCE29C482u) goto loc_007758ED;  // 00776D85 jz 0x007758ED
                if (c.eax <= 0xCC045C84u) {  // 00776D90 jnbe 0x00776DB8
                    if (c.eax == 0xCC045C84u) goto loc_00776AF9;  // 00776D92 jz 0x00776AF9
                    if (c.eax == 0xCBFBA6D8u) goto loc_007758ED;  // 00776D9D jz 0x007758ED
                    if (c.eax == 0xCBFFAC0Du) goto loc_00775947;  // 00776DA8 jz 0x00775947
                    zf = c.eax == 0xCC043125u;  // 00776DAE cmp eax, 0xCC043125
                    goto loc_00775CB6;  // 00776DB3 jmp 0x00775CB6
                }
                if (c.eax == 0xCC2BACA1u) goto loc_00777204;  // 00776DBD jz 0x00777204
                if (c.eax == 0xCC9734DCu) goto loc_00775CBC;  // 00776DC8 jz 0x00775CBC
                zf = c.eax == 0xCD84C908u;  // 00776DCE cmp eax, 0xCD84C908
                goto loc_007758E7;  // 00776DD3 jmp 0x007758E7
            }
            if (c.eax <= 0xD4133AF2u) {  // 00776DDD jnbe 0x00776E05
                if (c.eax == 0xD4133AF2u) goto loc_007758ED;  // 00776DDF jz 0x007758ED
                if (c.eax == 0xCE8A66F4u) goto loc_00775A5A;  // 00776DEA jz 0x00775A5A
                if (c.eax == 0xCF1E52A5u) goto loc_00775CBC;  // 00776DF5 jz 0x00775CBC
                zf = c.eax == 0xD1C52A4Fu;  // 00776DFB cmp eax, 0xD1C52A4F
                goto loc_00777202;  // 00776E00 jmp 0x00777202
            }
            if (c.eax == 0xD4D42A1Du) goto loc_0077585E;  // 00776E0A jz 0x0077585E
            zf = c.eax == 0xD553F35Au;  // 00776E10 cmp eax, 0xD553F35A
            goto loc_007758E7;  // 00776E15 jmp 0x007758E7
        }
        if (c.eax <= 0xD91B375Du) {  // 00776E1F jnbe 0x00776E74
            if (c.eax == 0xD91B375Du) goto loc_00776AF9;  // 00776E21 jz 0x00776AF9
            if (c.eax <= 0xD82F7174u) {  // 00776E2C jnbe 0x00776E54
                if (c.eax == 0xD82F7174u) goto loc_00775947;  // 00776E2E jz 0x00775947
                if (c.eax == 0xD66DCF8Cu) goto loc_007758ED;  // 00776E39 jz 0x007758ED
                if (c.eax == 0xD6EAFAD9u) goto loc_00777204;  // 00776E44 jz 0x00777204
                zf = c.eax == 0xD70ABFB1u;  // 00776E4A cmp eax, 0xD70ABFB1
                goto loc_00777202;  // 00776E4F jmp 0x00777202
            }
            if (c.eax == 0xD850F89Eu) goto loc_0077626B;  // 00776E59 jz 0x0077626B
            if (c.eax == 0xD8DBB2BBu) goto loc_00777204;  // 00776E64 jz 0x00777204
            zf = c.eax == 0xD8E13E71u;  // 00776E6A cmp eax, 0xD8E13E71
            goto loc_00775858;  // 00776E6F jmp 0x00775858
        }
        if (c.eax <= 0xDBCF23C0u) {  // 00776E79 jnbe 0x00776EA1
            if (c.eax == 0xDBCF23C0u) goto loc_0077585E;  // 00776E7B jz 0x0077585E
            if (c.eax == 0xD91E5C5Bu) goto loc_00777204;  // 00776E86 jz 0x00777204
            if (c.eax == 0xD952B5CFu) goto loc_00775CBC;  // 00776E91 jz 0x00775CBC
            zf = c.eax == 0xDA24DBE7u;  // 00776E97 cmp eax, 0xDA24DBE7
            goto loc_00775CB6;  // 00776E9C jmp 0x00775CB6
        }
        if (c.eax == 0xDC26B4C4u) goto loc_0077585E;  // 00776EA6 jz 0x0077585E
        zf = c.eax == 0xDCE273FBu;  // 00776EAC cmp eax, 0xDCE273FB
        goto loc_00775941;  // 00776EB1 jmp 0x00775941
    }
    if (c.eax <= 0xEC070BE6u) {  // 00776EBB jnbe 0x0077708A
        if (c.eax == 0xEC070BE6u) goto loc_007758ED;  // 00776EC1 jz 0x007758ED
        if (c.eax <= 0xE29137E5u) {  // 00776ECC jnbe 0x00776FB1
            if (c.eax == 0xE29137E5u) goto loc_0077585E;  // 00776ED2 jz 0x0077585E
            if (c.eax <= 0xE057503Bu) {  // 00776EDD jnbe 0x00776F6F
                if (c.eax != 0xE057503Bu) {  // 00776EE3 jz 0x00776F32
                    if (c.eax <= 0xDEDBF624u) {  // 00776EEA jnbe 0x00776F12
                        if (c.eax == 0xDEDBF624u) goto loc_0077585E;  // 00776EEC jz 0x0077585E
                        if (c.eax == 0xDDFA2C42u) goto loc_0077585E;  // 00776EF7 jz 0x0077585E
                        if (c.eax == 0xDE065107u) goto loc_007758ED;  // 00776F02 jz 0x007758ED
                        zf = c.eax == 0xDECA7F50u;  // 00776F08 cmp eax, 0xDECA7F50
                        goto loc_0077566E;  // 00776F0D jmp 0x0077566E
                    }
                    if (c.eax == 0xDF09FD77u) goto loc_00775A5A;  // 00776F17 jz 0x00775A5A
                    if (c.eax == 0xDF26A293u) goto loc_0077585E;  // 00776F22 jz 0x0077585E
                    zf = c.eax == 0xDFE2186Cu;  // 00776F28 cmp eax, 0xDFE2186C
                    goto loc_00777202;  // 00776F2D jmp 0x00777202
                }
                c.eax = R32(c.esp + 0x8u);  // 00776F32 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 00776F38 jz 0x00776F40
                    W32(c.eax, 0x0u);  // 00776F3A mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 00776F40 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 00776F46 jz 0x00776F4E
                    W32(c.eax, 0x458F30u);  // 00776F48 mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 00776F4E mov eax, [esp+0x10]
                if (c.eax != 0) {  // 00776F54 jz 0x00776F5C
                    W32(c.eax, 0x0u);  // 00776F56 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 00776F5C mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_0077723C;  // 00776F62 jz 0x0077723C
                W32(c.eax, 0x458EC0u);  // 00776F68 mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 00776F6E ret
            }
            if (c.eax <= 0xE104FD5Cu) {  // 00776F74 jnbe 0x00776F9C
                if (c.eax == 0xE104FD5Cu) goto loc_00775674;  // 00776F76 jz 0x00775674
                if (c.eax == 0xE0B632E1u) goto loc_007756D2;  // 00776F81 jz 0x007756D2
                if (c.eax == 0xE0B632E2u) goto loc_007756D2;  // 00776F8C jz 0x007756D2
                zf = c.eax == 0xE0E46B1Du;  // 00776F92 cmp eax, 0xE0E46B1D
                goto loc_00777202;  // 00776F97 jmp 0x00777202
            }
            if (c.eax == 0xE223AAD3u) goto loc_007758ED;  // 00776FA1 jz 0x007758ED
            zf = c.eax == 0xE223C6AAu;  // 00776FA7 cmp eax, 0xE223C6AA
            goto loc_00775A54;  // 00776FAC jmp 0x00775A54
        }
        if (c.eax <= 0xE5F891D2u) {  // 00776FB6 jnbe 0x00777048
            if (c.eax == 0xE5F891D2u) goto loc_007758ED;  // 00776FBC jz 0x007758ED
            if (c.eax <= 0xE337F297u) {  // 00776FC7 jnbe 0x00777028
                if (c.eax != 0xE337F297u) {  // 00776FC9 jz 0x00776FEB
                    if (c.eax == 0xE2A39A33u) goto loc_00775674;  // 00776FD0 jz 0x00775674
                    if (c.eax == 0xE2C9CCDDu) goto loc_007758ED;  // 00776FDB jz 0x007758ED
                    zf = c.eax == 0xE2E8D8A5u;  // 00776FE1 cmp eax, 0xE2E8D8A5
                    goto loc_00776AF3;  // 00776FE6 jmp 0x00776AF3
                }
                c.eax = R32(c.esp + 0x8u);  // 00776FEB mov eax, [esp+0x08]
                if (c.eax != 0) {  // 00776FF1 jz 0x00776FF9
                    W32(c.eax, 0x0u);  // 00776FF3 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 00776FF9 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 00776FFF jz 0x00777007
                    W32(c.eax, 0x45E210u);  // 00777001 mov dword ptr [eax], 0x45E210
                }
                c.eax = R32(c.esp + 0x10u);  // 00777007 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 0077700D jz 0x00777015
                    W32(c.eax, 0x0u);  // 0077700F mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 00777015 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_0077723C;  // 0077701B jz 0x0077723C
                W32(c.eax, 0x45E330u);  // 00777021 mov dword ptr [eax], 0x45E330
                return Ret(c);  // 00777027 ret
            }
            if (c.eax == 0xE33CB884u) goto loc_00777204;  // 0077702D jz 0x00777204
            if (c.eax == 0xE5D3774Fu) goto loc_00777204;  // 00777038 jz 0x00777204
            zf = c.eax == 0xE5D3A68Du;  // 0077703E cmp eax, 0xE5D3A68D
            goto loc_00777202;  // 00777043 jmp 0x00777202
        }
        if (c.eax <= 0xEA4A313Au) {  // 0077704D jnbe 0x00777075
            if (c.eax == 0xEA4A313Au) goto loc_007758ED;  // 0077704F jz 0x007758ED
            if (c.eax == 0xE6F61FA4u) goto loc_00777204;  // 0077705A jz 0x00777204
            if (c.eax == 0xE6F61FA7u) goto loc_00777204;  // 00777065 jz 0x00777204
            zf = c.eax == 0xE86F599Au;  // 0077706B cmp eax, 0xE86F599A
            goto loc_00777202;  // 00777070 jmp 0x00777202
        }
        if (c.eax == 0xEC02FC10u) goto loc_00777204;  // 0077707A jz 0x00777204
        zf = c.eax == 0xEC05B8E0u;  // 00777080 cmp eax, 0xEC05B8E0
        goto loc_00777202;  // 00777085 jmp 0x00777202
    }
    if (c.eax <= 0xEF6522F9u) {  // 0077708F jnbe 0x00777137
        if (c.eax == 0xEF6522F9u) goto loc_00775CBC;  // 00777095 jz 0x00775CBC
        if (c.eax <= 0xED6F4CCCu) {  // 007770A0 jnbe 0x007770F5
            if (c.eax == 0xED6F4CCCu) goto loc_0077585E;  // 007770A2 jz 0x0077585E
            if (c.eax <= 0xEC0BD591u) {  // 007770AD jnbe 0x007770D5
                if (c.eax == 0xEC0BD591u) goto loc_00777204;  // 007770AF jz 0x00777204
                if (c.eax == 0xEC099BBCu) goto loc_00777204;  // 007770BA jz 0x00777204
                if (c.eax == 0xEC0A1800u) goto loc_00775A5A;  // 007770C5 jz 0x00775A5A
                zf = c.eax == 0xEC0B8919u;  // 007770CB cmp eax, 0xEC0B8919
                goto loc_00777202;  // 007770D0 jmp 0x00777202
            }
            if (c.eax == 0xEC299128u) goto loc_0077585E;  // 007770DA jz 0x0077585E
            if (c.eax == 0xEC2BCFDDu) goto loc_00777204;  // 007770E5 jz 0x00777204
            zf = c.eax == 0xEC5D0F65u;  // 007770EB cmp eax, 0xEC5D0F65
            goto loc_007758E7;  // 007770F0 jmp 0x007758E7
        }
        if (c.eax <= 0xEEAD8089u) {  // 007770FA jnbe 0x00777122
            if (c.eax == 0xEEAD8089u) goto loc_00775CBC;  // 007770FC jz 0x00775CBC
            if (c.eax == 0xEDC6DDD3u) goto loc_0077570F;  // 00777107 jz 0x0077570F
            if (c.eax == 0xEE367AFAu) goto loc_007758ED;  // 00777112 jz 0x007758ED
            zf = c.eax == 0xEE885A52u;  // 00777118 cmp eax, 0xEE885A52
            goto loc_007758E7;  // 0077711D jmp 0x007758E7
        }
        if (c.eax == 0xEEADF3F2u) goto loc_00775CBC;  // 00777127 jz 0x00775CBC
        zf = c.eax == 0xEF260D98u;  // 0077712D cmp eax, 0xEF260D98
        goto loc_0077566E;  // 00777132 jmp 0x0077566E
    }
    if (c.eax <= 0xFA79D674u) {  // 0077713C jnbe 0x007771C7
        if (c.eax == 0xFA79D674u) goto loc_00775947;  // 00777142 jz 0x00775947
        if (c.eax <= 0xF8063D02u) {  // 0077714D jnbe 0x00777175
            if (c.eax == 0xF8063D02u) goto loc_007758ED;  // 0077714F jz 0x007758ED
            if (c.eax == 0xF203DF5Eu) goto loc_00777204;  // 0077715A jz 0x00777204
            if (c.eax == 0xF3B8DCE5u) goto loc_007758ED;  // 00777165 jz 0x007758ED
            zf = c.eax == 0xF56955A1u;  // 0077716B cmp eax, 0xF56955A1
            goto loc_007758E7;  // 00777170 jmp 0x007758E7
        }
        if (c.eax != 0xF8256860u) {  // 0077717A jz 0x0077718E
            if (c.eax == 0xF8B8E073u) goto loc_0077626B;  // 00777181 jz 0x0077626B
            zf = c.eax == 0xF8CB7452u;  // 00777187 cmp eax, 0xF8CB7452
            goto loc_00777202;  // 0077718C jmp 0x00777202
        }
        c.eax = R32(c.esp + 0x8u);  // 0077718E mov eax, [esp+0x08]
        if (c.eax != 0) {  // 00777194 jz 0x0077719C
            W32(c.eax, 0x0u);  // 00777196 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 0077719C mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 007771A2 jz 0x007771AA
            W32(c.eax, 0x78B180u);  // 007771A4 mov dword ptr [eax], 0x78B180
        }
        c.eax = R32(c.esp + 0x10u);  // 007771AA mov eax, [esp+0x10]
        if (c.eax != 0) {  // 007771B0 jz 0x007771B8
            W32(c.eax, 0x0u);  // 007771B2 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 007771B8 mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_0077723C;  // 007771BE jz 0x0077723C
        W32(c.eax, 0x78B1E0u);  // 007771C0 mov dword ptr [eax], 0x78B1E0
        return Ret(c);  // 007771C6 ret
    }
    if (c.eax <= 0xFD6181BDu) {  // 007771CC jnbe 0x007771F6
        if (c.eax == 0xFD6181BDu) goto loc_007758ED;  // 007771CE jz 0x007758ED
        if (c.eax == 0xFA9A8384u) goto loc_007758ED;  // 007771D9 jz 0x007758ED
        if (c.eax == 0xFBAC8485u) goto loc_007758ED;  // 007771E4 jz 0x007758ED
        if (c.eax != 0xFD2768EAu) goto loc_0077723C;  // 007771EF jnz 0x0077723C
        goto loc_0077570F;  // 007771F1 jmp 0x0077570F
    }
    if (c.eax == 0xFE0595E6u) goto loc_00777204;  // 007771FB jz 0x00777204
    zf = c.eax == 0xFF7C2A57u;  // 007771FD cmp eax, 0xFF7C2A57
loc_00777202:
    if (!zf) goto loc_0077723C;  // 00777202 jnz 0x0077723C
loc_00777204:
    c.eax = R32(c.esp + 0x8u);  // 00777204 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0077720A jz 0x00777212
        W32(c.eax, 0x11EFC0u);  // 0077720C mov dword ptr [eax], 0x11EFC0
    }
    c.eax = R32(c.esp + 0xCu);  // 00777212 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 00777218 jz 0x00777220
        W32(c.eax, 0x458E70u);  // 0077721A mov dword ptr [eax], 0x458E70
    }
    c.eax = R32(c.esp + 0x10u);  // 00777220 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 00777226 jz 0x0077722E
        W32(c.eax, 0x11DAC0u);  // 00777228 mov dword ptr [eax], 0x11DAC0
    }
    c.eax = R32(c.esp + 0x14u);  // 0077722E mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_0077723C;  // 00777234 jz 0x0077723C
    W32(c.eax, 0x45BC10u);  // 00777236 mov dword ptr [eax], 0x45BC10
loc_0077723C:
    return Ret(c);  // 0077723C ret
}

// BroLvl_buchholz_EnemySightedDialogue (0077C090): calls BroLvl_buchholz_HashMapFindAssignString, DynArray_ReserveString_PROLOGUE, BroLvl_buchholz_HashMapFindAssignString ("Generic_ENEMYSIGHTED_German_9_buc"), DynArray_ReserveString_PROLOGUE, BroLvl_buchholz_HashMapFindAssignString ("Generic_ENEMYSIGHTED_German_11_buc"), DynArray_ReserveString_PROLOGUE, BroLvl_buchholz_HashMapFindAssignString ("Generic_ENEMYSIGHTED_German_12_buc"), DynArray_ReserveString_PROLOGUE, BroLvl_buchholz_HashMapFindAssignString ("Generic_ENEMYSIGHTED_German_10_buc"), DynArray_ReserveString_PROLOGUE, BroLvl_buchholz_HashMapFindAssignString ("Generic_ENEMYSIGHTED_German_13_buc"), DynArray_ReserveString_PROLOGUE, BroLvl_buchholz_HashMapFindAssignString ("Generic_ENEMYSIGHTED_German_14_buc"), DynArray_ReserveString_PROLOGUE, BroLvl_buchholz_HashMapFindAssignString ("Generic_ENEMYSIGHTED_German_15_buc"), DynArray_ReserveString_PROLOGUE, BroLvl_buchholz_HashMapFindAssignString ("Generic_ENEMYSIGHTED_German_8_buc"), DynArray_ReserveString_PROLOGUE, BroLvl_buchholz_HashMapFindAssignString ("Generic_UNDERSUPPRESSION_German_117_buc"), DynArray_ReserveString_PROLOGUE, BroLvl_buchholz_HashMapFindAssignString ("Generic_UNDERSUPPRESSION_German_116_buc"), DynArray_ReserveString_PROLOGUE, BroLvl_buchholz_HashMapFindAssignString ("Generic_UNDERSUPPRESSION_German_115_buc"), DynArray_ReserveString_PROLOGUE, BroLvl_buchholz_HashMapFindAssignString ("Generic_UNDERSUPPRESSION_German_114_buc"), DynArray_ReserveString_PROLOGUE, BroLvl_buchholz_HashMapFindAssignString ("Generic_UNDERSUPPRESSION_German_18_buc"), DynArray_ReserveString_PROLOGUE, HashMap_Index_BUCHHOLZ_78E280 ("Generic_UNDERSUPPRESSION_German_15_buc"), BroLvl_buchholz_HashMapFindAssignString, DynArray_ReserveString_PROLOGUE, HashMap_Index_BUCHHOLZ_78E280 ("SQD_BLO_MVT_08_MoveMove"), BroLvl_buchholz_HashMapFindAssignString, DynArray_ReserveString_PROLOGUE, HashMap_Index_BUCHHOLZ_78E280 ("SQD_BLO_MVT_07_MoveUp"), BroLvl_buchholz_HashMapFindAssignString, DynArray_ReserveString_PROLOGUE, HashMap_Index_BUCHHOLZ_78E280 ("SQD_BLO_MVT_06_MoveIt"), BroLvl_buchholz_HashMapFindAssignString, DynArray_ReserveString_PROLOGUE, HashMap_Index_BUCHHOLZ_78E280 ("SQD_BLO_MVT_04_LetsGo"), BroLvl_buchholz_HashMapFindAssignString, DynArray_ReserveString_PROLOGUE, HashMap_Index_BUCHHOLZ_78E280 ("SQD_BLO_MVT_03_KeepMoving"), BroLvl_buchholz_HashMapFindAssignString, DynArray_ReserveString_PROLOGUE, HashMap_Index_BUCHHOLZ_78E280 ("SQD_BLO_MVT_02_HustleItUp"), BroLvl_buchholz_HashMapFindAssignString, DynArray_ReserveString_PROLOGUE, HashMap_Index_BUCHHOLZ_78E280 ("SQD_DEN_SUP_08_PourItOn"), BroLvl_buchholz_HashMapFindAssignString, DynArray_ReserveString_PROLOGUE, HashMap_Index_BUCHHOLZ_78E280 ("SQD_DEN_SUP_06_LetEmHaveI"), BroLvl_buchholz_HashMapFindAssignString, DynArray_ReserveString_PROLOGUE, HashMap_Index_BUCHHOLZ_78E280 ("SQD_DEN_SUP_05_KeepUpTheF"), BroLvl_buchholz_HashMapFindAssignString, DynArray_ReserveString_PROLOGUE, HashMap_Index_BUCHHOLZ_78E280 ("SQD_DEN_SUP_04_KeepShooti"), BroLvl_buchholz_HashMapFindAssignString, DynArray_ReserveString_PROLOGUE, HashMap_Index_BUCHHOLZ_78E280 ("SQD_DEN_SUP_03_KeepFiring"), BroLvl_buchholz_HashMapFindAssignString, DynArray_ReserveString_PROLOGUE, HashMap_Index_BUCHHOLZ_78E280 ("SQD_DEN_SUP_01_DontLetUp"), BroLvl_buchholz_HashMapFindAssignString, DynArray_ReserveString_PROLOGUE, HashMap_Index_BUCHHOLZ_78E280 ("SQD_KEL_INA_02_Incoming"), BroLvl_buchholz_HashMapFindAssignString, DynArray_ReserveString_PROLOGUE, HashMap_Index_BUCHHOLZ_78E280 ("SQD_BLO_INA_02_Incoming"), BroLvl_buchholz_HashMapFindAssignString, DynArray_ReserveString_PROLOGUE, BroLvl_buchholz_HashMapFindAssignString ("SQD_SMI_INA_02_Incoming"), DynArray_ReserveString_PROLOGUE, BroLvl_buchholz_HashMapFindAssignString ("SQD_SMI_SIT_16_WatchTheWi"), DynArray_ReserveString_PROLOGUE, BroLvl_buchholz_HashMapFindAssignString ("SQD_SMI_SIT_14_SecondFloo"), DynArray_ReserveString_PROLOGUE, BroLvl_buchholz_HashMapFindAssignString, DynArray_ReserveString_PROLOGUE, BroLvl_buchholz_HashMapFindAssignString, DynArray_ReserveString_PROLOGUE, BroLvl_buchholz_HashMapFindAssignString, DynArray_ReserveString_PROLOGUE, BroLvl_buchholz_HashMapFindAssignString, DynArray_ReserveString_PROLOGUE, BroLvl_buchholz_HashMapFindAssignString, DynArray_ReserveString_PROLOGUE, BroLvl_buchholz_HashMapFindAssignString ("SQD_DEN_SIT_16_WatchTheWi"), DynArray_ReserveString_PROLOGUE, the script interface's GameApi_EntList190Disable, Scr_StartThreadFunctor1 ("artillery_snow"), BroLvl_buchholz_SpawnOriginForward; threads of BroScr_StartLoopingFx
void BroLvl_buchholz_EnemySightedDialogue(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 0077C090 sub esp, 0x08
    c.ecx = R32(0x922078u);  // 0077C093 mov ecx, [0x00922078]
    Push(c, c.ebx);  // 0077C099 push ebx
    Push(c, c.ebp);  // 0077C09A push ebp
    Push(c, c.esi);  // 0077C09B push esi
    Push(c, c.edi);  // 0077C09C push edi
    c.eax = c.esp + 0x10u;  // 0077C09D lea eax, [esp+0x10]
    c.edi = 0xB310618u;  // 0077C0A1 mov edi, 0xB310618
    Push(c, c.eax);  // 0077C0A6 push eax
    c.ecx = c.ecx + 0x87Cu;  // 0077C0A7 add ecx, 0x87C
    W32(c.esp + 0x14u, c.edi);  // 0077C0AD mov [esp+0x14], edi
    CallAt(c, 0x0078D350, 0x0077C0B6);  // 0077C0B1 call 0x0078D350
    c.esi = c.eax;  // 0077C0B6 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x7u) {  // 0077C0BC jnbe 0x0077C0C9
        Push(c, 0xBu);  // 0077C0BE push 0x0B
        Push(c, 0x8u);  // 0077C0C0 push 0x08
        c.ecx = c.esi;  // 0077C0C2 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C0C9);  // 0077C0C4 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C0C9 mov ecx, [esi]
    c.ecx = c.ecx + 0x1Cu;  // 0077C0CB add ecx, 0x1C
    Push(c, 0x8215A0u);  // 0077C0CE push 0x8215A0
    CallAt(c, 0x0011DD20, 0x0077C0D8);  // 0077C0D3 call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 0077C0D8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0077C0DC push ecx
    c.ecx = R32(0x922078u);  // 0077C0DD mov ecx, [0x00922078]
    c.ecx = c.ecx + 0x87Cu;  // 0077C0E3 add ecx, 0x87C
    W32(c.esp + 0x14u, c.edi);  // 0077C0E9 mov [esp+0x14], edi
    CallAt(c, 0x0078D350, 0x0077C0F2);  // 0077C0ED call 0x0078D350
    c.esi = c.eax;  // 0077C0F2 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x6u) {  // 0077C0F8 jnbe 0x0077C105
        Push(c, 0xAu);  // 0077C0FA push 0x0A
        Push(c, 0x7u);  // 0077C0FC push 0x07
        c.ecx = c.esi;  // 0077C0FE mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C105);  // 0077C100 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C105 mov ecx, [esi]
    c.ecx = c.ecx + 0x18u;  // 0077C107 add ecx, 0x18
    Push(c, 0x82157Cu);  // 0077C10A push 0x82157C
    CallAt(c, 0x0011DD20, 0x0077C114);  // 0077C10F call 0x0011DD20
    c.ecx = R32(0x922078u);  // 0077C114 mov ecx, [0x00922078]
    c.edx = c.esp + 0x10u;  // 0077C11A lea edx, [esp+0x10]
    Push(c, c.edx);  // 0077C11E push edx
    c.ecx = c.ecx + 0x87Cu;  // 0077C11F add ecx, 0x87C
    W32(c.esp + 0x14u, c.edi);  // 0077C125 mov [esp+0x14], edi
    CallAt(c, 0x0078D350, 0x0077C12E);  // 0077C129 call 0x0078D350
    c.esi = c.eax;  // 0077C12E mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x5u) {  // 0077C134 jnbe 0x0077C141
        Push(c, 0x9u);  // 0077C136 push 0x09
        Push(c, 0x6u);  // 0077C138 push 0x06
        c.ecx = c.esi;  // 0077C13A mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C141);  // 0077C13C call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C141 mov ecx, [esi]
    c.ecx = c.ecx + 0x14u;  // 0077C143 add ecx, 0x14
    Push(c, 0x821558u);  // 0077C146 push 0x821558
    CallAt(c, 0x0011DD20, 0x0077C150);  // 0077C14B call 0x0011DD20
    c.ecx = R32(0x922078u);  // 0077C150 mov ecx, [0x00922078]
    c.eax = c.esp + 0x10u;  // 0077C156 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0077C15A push eax
    c.ecx = c.ecx + 0x87Cu;  // 0077C15B add ecx, 0x87C
    W32(c.esp + 0x14u, c.edi);  // 0077C161 mov [esp+0x14], edi
    CallAt(c, 0x0078D350, 0x0077C16A);  // 0077C165 call 0x0078D350
    c.esi = c.eax;  // 0077C16A mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x4u) {  // 0077C170 jnbe 0x0077C17D
        Push(c, 0x8u);  // 0077C172 push 0x08
        Push(c, 0x5u);  // 0077C174 push 0x05
        c.ecx = c.esi;  // 0077C176 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C17D);  // 0077C178 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C17D mov ecx, [esi]
    c.ecx = c.ecx + 0x10u;  // 0077C17F add ecx, 0x10
    Push(c, 0x821534u);  // 0077C182 push 0x821534
    CallAt(c, 0x0011DD20, 0x0077C18C);  // 0077C187 call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 0077C18C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0077C190 push ecx
    c.ecx = R32(0x922078u);  // 0077C191 mov ecx, [0x00922078]
    c.ecx = c.ecx + 0x87Cu;  // 0077C197 add ecx, 0x87C
    W32(c.esp + 0x14u, c.edi);  // 0077C19D mov [esp+0x14], edi
    CallAt(c, 0x0078D350, 0x0077C1A6);  // 0077C1A1 call 0x0078D350
    c.esi = c.eax;  // 0077C1A6 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0077C1A8 mov eax, [esi+0x08]
    c.ebx = 0x3u;  // 0077C1AB mov ebx, 0x03
    if (c.eax <= c.ebx) {  // 0077C1B2 jnbe 0x0077C1BF
        Push(c, 0x7u);  // 0077C1B4 push 0x07
        Push(c, 0x4u);  // 0077C1B6 push 0x04
        c.ecx = c.esi;  // 0077C1B8 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C1BF);  // 0077C1BA call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C1BF mov ecx, [esi]
    c.ecx = c.ecx + 0xCu;  // 0077C1C1 add ecx, 0x0C
    Push(c, 0x821510u);  // 0077C1C4 push 0x821510
    CallAt(c, 0x0011DD20, 0x0077C1CE);  // 0077C1C9 call 0x0011DD20
    c.ecx = R32(0x922078u);  // 0077C1CE mov ecx, [0x00922078]
    c.edx = c.esp + 0x10u;  // 0077C1D4 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0077C1D8 push edx
    c.ecx = c.ecx + 0x87Cu;  // 0077C1D9 add ecx, 0x87C
    W32(c.esp + 0x14u, c.edi);  // 0077C1DF mov [esp+0x14], edi
    CallAt(c, 0x0078D350, 0x0077C1E8);  // 0077C1E3 call 0x0078D350
    c.esi = c.eax;  // 0077C1E8 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0077C1EA mov eax, [esi+0x08]
    c.ebp = 0x2u;  // 0077C1ED mov ebp, 0x02
    if (c.eax <= c.ebp) {  // 0077C1F4 jnbe 0x0077C200
        Push(c, 0x6u);  // 0077C1F6 push 0x06
        Push(c, c.ebx);  // 0077C1F8 push ebx
        c.ecx = c.esi;  // 0077C1F9 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C200);  // 0077C1FB call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C200 mov ecx, [esi]
    c.ecx = c.ecx + 0x8u;  // 0077C202 add ecx, 0x08
    Push(c, 0x8214ECu);  // 0077C205 push 0x8214EC
    CallAt(c, 0x0011DD20, 0x0077C20F);  // 0077C20A call 0x0011DD20
    c.ecx = R32(0x922078u);  // 0077C20F mov ecx, [0x00922078]
    c.eax = c.esp + 0x10u;  // 0077C215 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0077C219 push eax
    c.ecx = c.ecx + 0x87Cu;  // 0077C21A add ecx, 0x87C
    W32(c.esp + 0x14u, c.edi);  // 0077C220 mov [esp+0x14], edi
    CallAt(c, 0x0078D350, 0x0077C229);  // 0077C224 call 0x0078D350
    c.esi = c.eax;  // 0077C229 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 0077C22F jnbe 0x0077C23B
        Push(c, 0x5u);  // 0077C231 push 0x05
        Push(c, c.ebp);  // 0077C233 push ebp
        c.ecx = c.esi;  // 0077C234 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C23B);  // 0077C236 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C23B mov ecx, [esi]
    c.ecx = c.ecx + 0x4u;  // 0077C23D add ecx, 0x04
    Push(c, 0x8214C8u);  // 0077C240 push 0x8214C8
    CallAt(c, 0x0011DD20, 0x0077C24A);  // 0077C245 call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 0077C24A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0077C24E push ecx
    c.ecx = R32(0x922078u);  // 0077C24F mov ecx, [0x00922078]
    c.ecx = c.ecx + 0x87Cu;  // 0077C255 add ecx, 0x87C
    W32(c.esp + 0x14u, c.edi);  // 0077C25B mov [esp+0x14], edi
    CallAt(c, 0x0078D350, 0x0077C264);  // 0077C25F call 0x0078D350
    c.esi = c.eax;  // 0077C264 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0077C266 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0077C26B jnbe 0x0077C278
        Push(c, 0x4u);  // 0077C26D push 0x04
        Push(c, 0x1u);  // 0077C26F push 0x01
        c.ecx = c.esi;  // 0077C271 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C278);  // 0077C273 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C278 mov ecx, [esi]
    Push(c, 0x8214A4u);  // 0077C27A push 0x8214A4
    CallAt(c, 0x0011DD20, 0x0077C284);  // 0077C27F call 0x0011DD20
    c.ecx = R32(0x922078u);  // 0077C284 mov ecx, [0x00922078]
    c.edx = c.esp + 0x10u;  // 0077C28A lea edx, [esp+0x10]
    c.edi = 0xBBE76952u;  // 0077C28E mov edi, 0xBBE76952
    Push(c, c.edx);  // 0077C293 push edx
    c.ecx = c.ecx + 0x87Cu;  // 0077C294 add ecx, 0x87C
    W32(c.esp + 0x14u, c.edi);  // 0077C29A mov [esp+0x14], edi
    CallAt(c, 0x0078D350, 0x0077C2A3);  // 0077C29E call 0x0078D350
    c.esi = c.eax;  // 0077C2A3 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x5u) {  // 0077C2A9 jnbe 0x0077C2B6
        Push(c, 0x9u);  // 0077C2AB push 0x09
        Push(c, 0x6u);  // 0077C2AD push 0x06
        c.ecx = c.esi;  // 0077C2AF mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C2B6);  // 0077C2B1 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C2B6 mov ecx, [esi]
    c.ecx = c.ecx + 0x14u;  // 0077C2B8 add ecx, 0x14
    Push(c, 0x82147Cu);  // 0077C2BB push 0x82147C
    CallAt(c, 0x0011DD20, 0x0077C2C5);  // 0077C2C0 call 0x0011DD20
    c.ecx = R32(0x922078u);  // 0077C2C5 mov ecx, [0x00922078]
    c.eax = c.esp + 0x10u;  // 0077C2CB lea eax, [esp+0x10]
    Push(c, c.eax);  // 0077C2CF push eax
    c.ecx = c.ecx + 0x87Cu;  // 0077C2D0 add ecx, 0x87C
    W32(c.esp + 0x14u, c.edi);  // 0077C2D6 mov [esp+0x14], edi
    CallAt(c, 0x0078D350, 0x0077C2DF);  // 0077C2DA call 0x0078D350
    c.esi = c.eax;  // 0077C2DF mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x4u) {  // 0077C2E5 jnbe 0x0077C2F2
        Push(c, 0x8u);  // 0077C2E7 push 0x08
        Push(c, 0x5u);  // 0077C2E9 push 0x05
        c.ecx = c.esi;  // 0077C2EB mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C2F2);  // 0077C2ED call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C2F2 mov ecx, [esi]
    c.ecx = c.ecx + 0x10u;  // 0077C2F4 add ecx, 0x10
    Push(c, 0x821454u);  // 0077C2F7 push 0x821454
    CallAt(c, 0x0011DD20, 0x0077C301);  // 0077C2FC call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 0077C301 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0077C305 push ecx
    c.ecx = R32(0x922078u);  // 0077C306 mov ecx, [0x00922078]
    c.ecx = c.ecx + 0x87Cu;  // 0077C30C add ecx, 0x87C
    W32(c.esp + 0x14u, c.edi);  // 0077C312 mov [esp+0x14], edi
    CallAt(c, 0x0078D350, 0x0077C31B);  // 0077C316 call 0x0078D350
    c.esi = c.eax;  // 0077C31B mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 0077C320 jnbe 0x0077C32D
        Push(c, 0x7u);  // 0077C322 push 0x07
        Push(c, 0x4u);  // 0077C324 push 0x04
        c.ecx = c.esi;  // 0077C326 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C32D);  // 0077C328 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C32D mov ecx, [esi]
    c.ecx = c.ecx + 0xCu;  // 0077C32F add ecx, 0x0C
    Push(c, 0x82142Cu);  // 0077C332 push 0x82142C
    CallAt(c, 0x0011DD20, 0x0077C33C);  // 0077C337 call 0x0011DD20
    c.ecx = R32(0x922078u);  // 0077C33C mov ecx, [0x00922078]
    c.edx = c.esp + 0x10u;  // 0077C342 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0077C346 push edx
    c.ecx = c.ecx + 0x87Cu;  // 0077C347 add ecx, 0x87C
    W32(c.esp + 0x14u, c.edi);  // 0077C34D mov [esp+0x14], edi
    CallAt(c, 0x0078D350, 0x0077C356);  // 0077C351 call 0x0078D350
    c.esi = c.eax;  // 0077C356 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 0077C35B jnbe 0x0077C367
        Push(c, 0x6u);  // 0077C35D push 0x06
        Push(c, c.ebx);  // 0077C35F push ebx
        c.ecx = c.esi;  // 0077C360 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C367);  // 0077C362 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C367 mov ecx, [esi]
    c.ecx = c.ecx + 0x8u;  // 0077C369 add ecx, 0x08
    Push(c, 0x821404u);  // 0077C36C push 0x821404
    CallAt(c, 0x0011DD20, 0x0077C376);  // 0077C371 call 0x0011DD20
    c.ecx = R32(0x922078u);  // 0077C376 mov ecx, [0x00922078]
    c.eax = c.esp + 0x10u;  // 0077C37C lea eax, [esp+0x10]
    Push(c, c.eax);  // 0077C380 push eax
    c.ecx = c.ecx + 0x87Cu;  // 0077C381 add ecx, 0x87C
    W32(c.esp + 0x14u, c.edi);  // 0077C387 mov [esp+0x14], edi
    CallAt(c, 0x0078D350, 0x0077C390);  // 0077C38B call 0x0078D350
    c.esi = c.eax;  // 0077C390 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 0077C396 jnbe 0x0077C3A2
        Push(c, 0x5u);  // 0077C398 push 0x05
        Push(c, c.ebp);  // 0077C39A push ebp
        c.ecx = c.esi;  // 0077C39B mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C3A2);  // 0077C39D call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C3A2 mov ecx, [esi]
    c.ecx = c.ecx + 0x4u;  // 0077C3A4 add ecx, 0x04
    Push(c, 0x8213DCu);  // 0077C3A7 push 0x8213DC
    CallAt(c, 0x0011DD20, 0x0077C3B1);  // 0077C3AC call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 0077C3B1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0077C3B5 push ecx
    c.ecx = R32(0x922078u);  // 0077C3B6 mov ecx, [0x00922078]
    c.ecx = c.ecx + 0x87Cu;  // 0077C3BC add ecx, 0x87C
    W32(c.esp + 0x14u, c.edi);  // 0077C3C2 mov [esp+0x14], edi
    CallAt(c, 0x0078D350, 0x0077C3CB);  // 0077C3C6 call 0x0078D350
    c.esi = c.eax;  // 0077C3CB mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0077C3CD mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0077C3D2 jnbe 0x0077C3DF
        Push(c, 0x4u);  // 0077C3D4 push 0x04
        Push(c, 0x1u);  // 0077C3D6 push 0x01
        c.ecx = c.esi;  // 0077C3D8 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C3DF);  // 0077C3DA call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C3DF mov ecx, [esi]
    Push(c, 0x8213B4u);  // 0077C3E1 push 0x8213B4
    CallAt(c, 0x0011DD20, 0x0077C3EB);  // 0077C3E6 call 0x0011DD20
    c.ecx = R32(0x922078u);  // 0077C3EB mov ecx, [0x00922078]
    c.edx = c.esp + 0x10u;  // 0077C3F1 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0077C3F5 push edx
    c.eax = c.esp + 0x18u;  // 0077C3F6 lea eax, [esp+0x18]
    c.edi = 0xE3C75D90u;  // 0077C3FA mov edi, 0xE3C75D90
    c.ebp = 0x1C593687u;  // 0077C3FF mov ebp, 0x1C593687
    Push(c, c.eax);  // 0077C404 push eax
    c.ecx = c.ecx + 0x8A8u;  // 0077C405 add ecx, 0x8A8
    W32(c.esp + 0x18u, c.edi);  // 0077C40B mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.ebp);  // 0077C40F mov [esp+0x1C], ebp
    CallAt(c, 0x0078E280, 0x0077C418);  // 0077C413 call 0x0078E280
    c.ecx = c.eax;  // 0077C418 mov ecx, eax
    CallAt(c, 0x0078D350, 0x0077C41F);  // 0077C41A call 0x0078D350
    c.esi = c.eax;  // 0077C41F mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x5u) {  // 0077C425 jnbe 0x0077C432
        Push(c, 0x9u);  // 0077C427 push 0x09
        Push(c, 0x6u);  // 0077C429 push 0x06
        c.ecx = c.esi;  // 0077C42B mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C432);  // 0077C42D call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C432 mov ecx, [esi]
    c.ecx = c.ecx + 0x14u;  // 0077C434 add ecx, 0x14
    Push(c, 0x7F58B4u);  // 0077C437 push 0x7F58B4
    CallAt(c, 0x0011DD20, 0x0077C441);  // 0077C43C call 0x0011DD20
    c.ecx = c.esp + 0x14u;  // 0077C441 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0077C445 push ecx
    c.ecx = R32(0x922078u);  // 0077C446 mov ecx, [0x00922078]
    c.edx = c.esp + 0x14u;  // 0077C44C lea edx, [esp+0x14]
    Push(c, c.edx);  // 0077C450 push edx
    c.ecx = c.ecx + 0x8A8u;  // 0077C451 add ecx, 0x8A8
    W32(c.esp + 0x1Cu, c.edi);  // 0077C457 mov [esp+0x1C], edi
    W32(c.esp + 0x18u, c.ebp);  // 0077C45B mov [esp+0x18], ebp
    CallAt(c, 0x0078E280, 0x0077C464);  // 0077C45F call 0x0078E280
    c.ecx = c.eax;  // 0077C464 mov ecx, eax
    CallAt(c, 0x0078D350, 0x0077C46B);  // 0077C466 call 0x0078D350
    c.esi = c.eax;  // 0077C46B mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x4u) {  // 0077C471 jnbe 0x0077C47E
        Push(c, 0x8u);  // 0077C473 push 0x08
        Push(c, 0x5u);  // 0077C475 push 0x05
        c.ecx = c.esi;  // 0077C477 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C47E);  // 0077C479 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C47E mov ecx, [esi]
    c.ecx = c.ecx + 0x10u;  // 0077C480 add ecx, 0x10
    Push(c, 0x7F58CCu);  // 0077C483 push 0x7F58CC
    CallAt(c, 0x0011DD20, 0x0077C48D);  // 0077C488 call 0x0011DD20
    c.eax = c.esp + 0x14u;  // 0077C48D lea eax, [esp+0x14]
    Push(c, c.eax);  // 0077C491 push eax
    c.ecx = c.esp + 0x14u;  // 0077C492 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0077C496 push ecx
    c.ecx = R32(0x922078u);  // 0077C497 mov ecx, [0x00922078]
    c.ecx = c.ecx + 0x8A8u;  // 0077C49D add ecx, 0x8A8
    W32(c.esp + 0x1Cu, c.edi);  // 0077C4A3 mov [esp+0x1C], edi
    W32(c.esp + 0x18u, c.ebp);  // 0077C4A7 mov [esp+0x18], ebp
    CallAt(c, 0x0078E280, 0x0077C4B0);  // 0077C4AB call 0x0078E280
    c.ecx = c.eax;  // 0077C4B0 mov ecx, eax
    CallAt(c, 0x0078D350, 0x0077C4B7);  // 0077C4B2 call 0x0078D350
    c.esi = c.eax;  // 0077C4B7 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 0077C4BC jnbe 0x0077C4C9
        Push(c, 0x7u);  // 0077C4BE push 0x07
        Push(c, 0x4u);  // 0077C4C0 push 0x04
        c.ecx = c.esi;  // 0077C4C2 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C4C9);  // 0077C4C4 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C4C9 mov ecx, [esi]
    c.ecx = c.ecx + 0xCu;  // 0077C4CB add ecx, 0x0C
    Push(c, 0x7F58E4u);  // 0077C4CE push 0x7F58E4
    CallAt(c, 0x0011DD20, 0x0077C4D8);  // 0077C4D3 call 0x0011DD20
    c.ecx = R32(0x922078u);  // 0077C4D8 mov ecx, [0x00922078]
    c.edx = c.esp + 0x14u;  // 0077C4DE lea edx, [esp+0x14]
    Push(c, c.edx);  // 0077C4E2 push edx
    c.eax = c.esp + 0x14u;  // 0077C4E3 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0077C4E7 push eax
    c.ecx = c.ecx + 0x8A8u;  // 0077C4E8 add ecx, 0x8A8
    W32(c.esp + 0x1Cu, c.edi);  // 0077C4EE mov [esp+0x1C], edi
    W32(c.esp + 0x18u, c.ebp);  // 0077C4F2 mov [esp+0x18], ebp
    CallAt(c, 0x0078E280, 0x0077C4FB);  // 0077C4F6 call 0x0078E280
    c.ecx = c.eax;  // 0077C4FB mov ecx, eax
    CallAt(c, 0x0078D350, 0x0077C502);  // 0077C4FD call 0x0078D350
    c.esi = c.eax;  // 0077C502 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 0077C508 jnbe 0x0077C514
        Push(c, 0x6u);  // 0077C50A push 0x06
        Push(c, c.ebx);  // 0077C50C push ebx
        c.ecx = c.esi;  // 0077C50D mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C514);  // 0077C50F call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C514 mov ecx, [esi]
    c.ecx = c.ecx + 0x8u;  // 0077C516 add ecx, 0x08
    Push(c, 0x7F5914u);  // 0077C519 push 0x7F5914
    CallAt(c, 0x0011DD20, 0x0077C523);  // 0077C51E call 0x0011DD20
    c.ecx = c.esp + 0x14u;  // 0077C523 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0077C527 push ecx
    c.ecx = R32(0x922078u);  // 0077C528 mov ecx, [0x00922078]
    c.edx = c.esp + 0x14u;  // 0077C52E lea edx, [esp+0x14]
    Push(c, c.edx);  // 0077C532 push edx
    c.ecx = c.ecx + 0x8A8u;  // 0077C533 add ecx, 0x8A8
    W32(c.esp + 0x1Cu, c.edi);  // 0077C539 mov [esp+0x1C], edi
    W32(c.esp + 0x18u, c.ebp);  // 0077C53D mov [esp+0x18], ebp
    CallAt(c, 0x0078E280, 0x0077C546);  // 0077C541 call 0x0078E280
    c.ecx = c.eax;  // 0077C546 mov ecx, eax
    CallAt(c, 0x0078D350, 0x0077C54D);  // 0077C548 call 0x0078D350
    c.esi = c.eax;  // 0077C54D mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 0077C553 jnbe 0x0077C560
        Push(c, 0x5u);  // 0077C555 push 0x05
        Push(c, 0x2u);  // 0077C557 push 0x02
        c.ecx = c.esi;  // 0077C559 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C560);  // 0077C55B call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C560 mov ecx, [esi]
    c.ecx = c.ecx + 0x4u;  // 0077C562 add ecx, 0x04
    Push(c, 0x7F592Cu);  // 0077C565 push 0x7F592C
    CallAt(c, 0x0011DD20, 0x0077C56F);  // 0077C56A call 0x0011DD20
    c.eax = c.esp + 0x14u;  // 0077C56F lea eax, [esp+0x14]
    Push(c, c.eax);  // 0077C573 push eax
    c.ecx = c.esp + 0x14u;  // 0077C574 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0077C578 push ecx
    c.ecx = R32(0x922078u);  // 0077C579 mov ecx, [0x00922078]
    c.ecx = c.ecx + 0x8A8u;  // 0077C57F add ecx, 0x8A8
    W32(c.esp + 0x1Cu, c.edi);  // 0077C585 mov [esp+0x1C], edi
    W32(c.esp + 0x18u, c.ebp);  // 0077C589 mov [esp+0x18], ebp
    CallAt(c, 0x0078E280, 0x0077C592);  // 0077C58D call 0x0078E280
    c.ecx = c.eax;  // 0077C592 mov ecx, eax
    CallAt(c, 0x0078D350, 0x0077C599);  // 0077C594 call 0x0078D350
    c.esi = c.eax;  // 0077C599 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0077C59B mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0077C5A0 jnbe 0x0077C5AD
        Push(c, 0x4u);  // 0077C5A2 push 0x04
        Push(c, 0x1u);  // 0077C5A4 push 0x01
        c.ecx = c.esi;  // 0077C5A6 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C5AD);  // 0077C5A8 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C5AD mov ecx, [esi]
    Push(c, 0x7F5948u);  // 0077C5AF push 0x7F5948
    CallAt(c, 0x0011DD20, 0x0077C5B9);  // 0077C5B4 call 0x0011DD20
    c.ecx = R32(0x922078u);  // 0077C5B9 mov ecx, [0x00922078]
    c.edx = c.esp + 0x14u;  // 0077C5BF lea edx, [esp+0x14]
    Push(c, c.edx);  // 0077C5C3 push edx
    c.eax = c.esp + 0x14u;  // 0077C5C4 lea eax, [esp+0x14]
    c.ebx = 0xB086F30u;  // 0077C5C8 mov ebx, 0xB086F30
    c.edi = 0xCCF134C0u;  // 0077C5CD mov edi, 0xCCF134C0
    Push(c, c.eax);  // 0077C5D2 push eax
    c.ecx = c.ecx + 0x8A8u;  // 0077C5D3 add ecx, 0x8A8
    W32(c.esp + 0x1Cu, c.ebx);  // 0077C5D9 mov [esp+0x1C], ebx
    W32(c.esp + 0x18u, c.edi);  // 0077C5DD mov [esp+0x18], edi
    CallAt(c, 0x0078E280, 0x0077C5E6);  // 0077C5E1 call 0x0078E280
    c.ecx = c.eax;  // 0077C5E6 mov ecx, eax
    CallAt(c, 0x0078D350, 0x0077C5ED);  // 0077C5E8 call 0x0078D350
    c.esi = c.eax;  // 0077C5ED mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x5u) {  // 0077C5F3 jnbe 0x0077C600
        Push(c, 0x9u);  // 0077C5F5 push 0x09
        Push(c, 0x6u);  // 0077C5F7 push 0x06
        c.ecx = c.esi;  // 0077C5F9 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C600);  // 0077C5FB call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C600 mov ecx, [esi]
    c.ecx = c.ecx + 0x14u;  // 0077C602 add ecx, 0x14
    Push(c, 0x82139Cu);  // 0077C605 push 0x82139C
    CallAt(c, 0x0011DD20, 0x0077C60F);  // 0077C60A call 0x0011DD20
    c.ecx = c.esp + 0x14u;  // 0077C60F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0077C613 push ecx
    c.ecx = R32(0x922078u);  // 0077C614 mov ecx, [0x00922078]
    c.edx = c.esp + 0x14u;  // 0077C61A lea edx, [esp+0x14]
    Push(c, c.edx);  // 0077C61E push edx
    c.ecx = c.ecx + 0x8A8u;  // 0077C61F add ecx, 0x8A8
    W32(c.esp + 0x1Cu, c.ebx);  // 0077C625 mov [esp+0x1C], ebx
    W32(c.esp + 0x18u, c.edi);  // 0077C629 mov [esp+0x18], edi
    CallAt(c, 0x0078E280, 0x0077C632);  // 0077C62D call 0x0078E280
    c.ecx = c.eax;  // 0077C632 mov ecx, eax
    CallAt(c, 0x0078D350, 0x0077C639);  // 0077C634 call 0x0078D350
    c.esi = c.eax;  // 0077C639 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x4u) {  // 0077C63F jnbe 0x0077C64C
        Push(c, 0x8u);  // 0077C641 push 0x08
        Push(c, 0x5u);  // 0077C643 push 0x05
        c.ecx = c.esi;  // 0077C645 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C64C);  // 0077C647 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C64C mov ecx, [esi]
    c.ecx = c.ecx + 0x10u;  // 0077C64E add ecx, 0x10
    Push(c, 0x80A464u);  // 0077C651 push 0x80A464
    CallAt(c, 0x0011DD20, 0x0077C65B);  // 0077C656 call 0x0011DD20
    c.eax = c.esp + 0x14u;  // 0077C65B lea eax, [esp+0x14]
    Push(c, c.eax);  // 0077C65F push eax
    c.ecx = c.esp + 0x14u;  // 0077C660 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0077C664 push ecx
    c.ecx = R32(0x922078u);  // 0077C665 mov ecx, [0x00922078]
    c.ecx = c.ecx + 0x8A8u;  // 0077C66B add ecx, 0x8A8
    W32(c.esp + 0x1Cu, c.ebx);  // 0077C671 mov [esp+0x1C], ebx
    W32(c.esp + 0x18u, c.edi);  // 0077C675 mov [esp+0x18], edi
    CallAt(c, 0x0078E280, 0x0077C67E);  // 0077C679 call 0x0078E280
    c.ecx = c.eax;  // 0077C67E mov ecx, eax
    CallAt(c, 0x0078D350, 0x0077C685);  // 0077C680 call 0x0078D350
    c.esi = c.eax;  // 0077C685 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x3u) {  // 0077C68B jnbe 0x0077C698
        Push(c, 0x7u);  // 0077C68D push 0x07
        Push(c, 0x4u);  // 0077C68F push 0x04
        c.ecx = c.esi;  // 0077C691 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C698);  // 0077C693 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C698 mov ecx, [esi]
    c.ecx = c.ecx + 0xCu;  // 0077C69A add ecx, 0x0C
    Push(c, 0x821380u);  // 0077C69D push 0x821380
    CallAt(c, 0x0011DD20, 0x0077C6A7);  // 0077C6A2 call 0x0011DD20
    c.ecx = R32(0x922078u);  // 0077C6A7 mov ecx, [0x00922078]
    c.edx = c.esp + 0x14u;  // 0077C6AD lea edx, [esp+0x14]
    Push(c, c.edx);  // 0077C6B1 push edx
    c.eax = c.esp + 0x14u;  // 0077C6B2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0077C6B6 push eax
    c.ecx = c.ecx + 0x8A8u;  // 0077C6B7 add ecx, 0x8A8
    W32(c.esp + 0x1Cu, c.ebx);  // 0077C6BD mov [esp+0x1C], ebx
    W32(c.esp + 0x18u, c.edi);  // 0077C6C1 mov [esp+0x18], edi
    CallAt(c, 0x0078E280, 0x0077C6CA);  // 0077C6C5 call 0x0078E280
    c.ecx = c.eax;  // 0077C6CA mov ecx, eax
    CallAt(c, 0x0078D350, 0x0077C6D1);  // 0077C6CC call 0x0078D350
    c.esi = c.eax;  // 0077C6D1 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 0077C6D7 jnbe 0x0077C6E4
        Push(c, 0x6u);  // 0077C6D9 push 0x06
        Push(c, 0x3u);  // 0077C6DB push 0x03
        c.ecx = c.esi;  // 0077C6DD mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C6E4);  // 0077C6DF call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C6E4 mov ecx, [esi]
    c.ecx = c.ecx + 0x8u;  // 0077C6E6 add ecx, 0x08
    Push(c, 0x821364u);  // 0077C6E9 push 0x821364
    CallAt(c, 0x0011DD20, 0x0077C6F3);  // 0077C6EE call 0x0011DD20
    c.ecx = c.esp + 0x14u;  // 0077C6F3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0077C6F7 push ecx
    c.ecx = R32(0x922078u);  // 0077C6F8 mov ecx, [0x00922078]
    c.edx = c.esp + 0x14u;  // 0077C6FE lea edx, [esp+0x14]
    Push(c, c.edx);  // 0077C702 push edx
    c.ecx = c.ecx + 0x8A8u;  // 0077C703 add ecx, 0x8A8
    W32(c.esp + 0x1Cu, c.ebx);  // 0077C709 mov [esp+0x1C], ebx
    W32(c.esp + 0x18u, c.edi);  // 0077C70D mov [esp+0x18], edi
    CallAt(c, 0x0078E280, 0x0077C716);  // 0077C711 call 0x0078E280
    c.ecx = c.eax;  // 0077C716 mov ecx, eax
    CallAt(c, 0x0078D350, 0x0077C71D);  // 0077C718 call 0x0078D350
    c.esi = c.eax;  // 0077C71D mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 0077C723 jnbe 0x0077C730
        Push(c, 0x5u);  // 0077C725 push 0x05
        Push(c, 0x2u);  // 0077C727 push 0x02
        c.ecx = c.esi;  // 0077C729 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C730);  // 0077C72B call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C730 mov ecx, [esi]
    c.ecx = c.ecx + 0x4u;  // 0077C732 add ecx, 0x04
    Push(c, 0x821348u);  // 0077C735 push 0x821348
    CallAt(c, 0x0011DD20, 0x0077C73F);  // 0077C73A call 0x0011DD20
    c.eax = c.esp + 0x14u;  // 0077C73F lea eax, [esp+0x14]
    Push(c, c.eax);  // 0077C743 push eax
    c.ecx = c.esp + 0x14u;  // 0077C744 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0077C748 push ecx
    c.ecx = R32(0x922078u);  // 0077C749 mov ecx, [0x00922078]
    c.ecx = c.ecx + 0x8A8u;  // 0077C74F add ecx, 0x8A8
    W32(c.esp + 0x1Cu, c.ebx);  // 0077C755 mov [esp+0x1C], ebx
    W32(c.esp + 0x18u, c.edi);  // 0077C759 mov [esp+0x18], edi
    CallAt(c, 0x0078E280, 0x0077C762);  // 0077C75D call 0x0078E280
    c.ecx = c.eax;  // 0077C762 mov ecx, eax
    CallAt(c, 0x0078D350, 0x0077C769);  // 0077C764 call 0x0078D350
    c.esi = c.eax;  // 0077C769 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0077C76B mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0077C770 jnbe 0x0077C77D
        Push(c, 0x4u);  // 0077C772 push 0x04
        Push(c, 0x1u);  // 0077C774 push 0x01
        c.ecx = c.esi;  // 0077C776 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C77D);  // 0077C778 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C77D mov ecx, [esi]
    Push(c, 0x82132Cu);  // 0077C77F push 0x82132C
    CallAt(c, 0x0011DD20, 0x0077C789);  // 0077C784 call 0x0011DD20
    c.ecx = R32(0x922078u);  // 0077C789 mov ecx, [0x00922078]
    c.edx = c.esp + 0x14u;  // 0077C78F lea edx, [esp+0x14]
    Push(c, c.edx);  // 0077C793 push edx
    c.eax = c.esp + 0x14u;  // 0077C794 lea eax, [esp+0x14]
    c.edi = 0x40C72AF4u;  // 0077C798 mov edi, 0x40C72AF4
    Push(c, c.eax);  // 0077C79D push eax
    c.ecx = c.ecx + 0x8A8u;  // 0077C79E add ecx, 0x8A8
    W32(c.esp + 0x1Cu, c.edi);  // 0077C7A4 mov [esp+0x1C], edi
    W32(c.esp + 0x18u, 0x6833DF9u);  // 0077C7A8 mov dword ptr [esp+0x18], 0x6833DF9
    CallAt(c, 0x0078E280, 0x0077C7B5);  // 0077C7B0 call 0x0078E280
    c.ecx = c.eax;  // 0077C7B5 mov ecx, eax
    CallAt(c, 0x0078D350, 0x0077C7BC);  // 0077C7B7 call 0x0078D350
    c.esi = c.eax;  // 0077C7BC mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0077C7BE mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0077C7C3 jnbe 0x0077C7D0
        Push(c, 0x4u);  // 0077C7C5 push 0x04
        Push(c, 0x1u);  // 0077C7C7 push 0x01
        c.ecx = c.esi;  // 0077C7C9 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C7D0);  // 0077C7CB call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C7D0 mov ecx, [esi]
    Push(c, 0x7FB878u);  // 0077C7D2 push 0x7FB878
    CallAt(c, 0x0011DD20, 0x0077C7DC);  // 0077C7D7 call 0x0011DD20
    c.ecx = c.esp + 0x14u;  // 0077C7DC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0077C7E0 push ecx
    c.ecx = R32(0x922078u);  // 0077C7E1 mov ecx, [0x00922078]
    c.edx = c.esp + 0x14u;  // 0077C7E7 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0077C7EB push edx
    c.ecx = c.ecx + 0x8A8u;  // 0077C7EC add ecx, 0x8A8
    W32(c.esp + 0x1Cu, c.edi);  // 0077C7F2 mov [esp+0x1C], edi
    W32(c.esp + 0x18u, c.ebp);  // 0077C7F6 mov [esp+0x18], ebp
    CallAt(c, 0x0078E280, 0x0077C7FF);  // 0077C7FA call 0x0078E280
    c.ecx = c.eax;  // 0077C7FF mov ecx, eax
    CallAt(c, 0x0078D350, 0x0077C806);  // 0077C801 call 0x0078D350
    c.esi = c.eax;  // 0077C806 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0077C808 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0077C80D jnbe 0x0077C81A
        Push(c, 0x4u);  // 0077C80F push 0x04
        Push(c, 0x1u);  // 0077C811 push 0x01
        c.ecx = c.esi;  // 0077C813 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C81A);  // 0077C815 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C81A mov ecx, [esi]
    Push(c, 0x7F599Cu);  // 0077C81C push 0x7F599C
    CallAt(c, 0x0011DD20, 0x0077C826);  // 0077C821 call 0x0011DD20
    c.eax = c.esp + 0x14u;  // 0077C826 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0077C82A push eax
    c.ecx = c.esp + 0x14u;  // 0077C82B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0077C82F push ecx
    c.ecx = R32(0x922078u);  // 0077C830 mov ecx, [0x00922078]
    c.ecx = c.ecx + 0x8A8u;  // 0077C836 add ecx, 0x8A8
    W32(c.esp + 0x1Cu, c.edi);  // 0077C83C mov [esp+0x1C], edi
    W32(c.esp + 0x18u, 0x7072AE8u);  // 0077C840 mov dword ptr [esp+0x18], 0x7072AE8
    CallAt(c, 0x0078E280, 0x0077C84D);  // 0077C848 call 0x0078E280
    c.ecx = c.eax;  // 0077C84D mov ecx, eax
    CallAt(c, 0x0078D350, 0x0077C854);  // 0077C84F call 0x0078D350
    c.esi = c.eax;  // 0077C854 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0077C856 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0077C85B jnbe 0x0077C868
        Push(c, 0x4u);  // 0077C85D push 0x04
        Push(c, 0x1u);  // 0077C85F push 0x01
        c.ecx = c.esi;  // 0077C861 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C868);  // 0077C863 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C868 mov ecx, [esi]
    Push(c, 0x81C928u);  // 0077C86A push 0x81C928
    CallAt(c, 0x0011DD20, 0x0077C874);  // 0077C86F call 0x0011DD20
    c.ecx = R32(0x922078u);  // 0077C874 mov ecx, [0x00922078]
    c.edx = c.esp + 0x14u;  // 0077C87A lea edx, [esp+0x14]
    c.edi = 0x7ECD05EEu;  // 0077C87E mov edi, 0x7ECD05EE
    Push(c, c.edx);  // 0077C883 push edx
    c.ecx = c.ecx + 0x87Cu;  // 0077C884 add ecx, 0x87C
    W32(c.esp + 0x18u, c.edi);  // 0077C88A mov [esp+0x18], edi
    CallAt(c, 0x0078D350, 0x0077C893);  // 0077C88E call 0x0078D350
    c.esi = c.eax;  // 0077C893 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x8u) {  // 0077C899 jnbe 0x0077C8A6
        Push(c, 0xCu);  // 0077C89B push 0x0C
        Push(c, 0x9u);  // 0077C89D push 0x09
        c.ecx = c.esi;  // 0077C89F mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C8A6);  // 0077C8A1 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C8A6 mov ecx, [esi]
    c.ecx = c.ecx + 0x20u;  // 0077C8A8 add ecx, 0x20
    Push(c, 0x81A6ECu);  // 0077C8AB push 0x81A6EC
    CallAt(c, 0x0011DD20, 0x0077C8B5);  // 0077C8B0 call 0x0011DD20
    c.ecx = R32(0x922078u);  // 0077C8B5 mov ecx, [0x00922078]
    c.eax = c.esp + 0x14u;  // 0077C8BB lea eax, [esp+0x14]
    Push(c, c.eax);  // 0077C8BF push eax
    c.ecx = c.ecx + 0x87Cu;  // 0077C8C0 add ecx, 0x87C
    W32(c.esp + 0x18u, c.edi);  // 0077C8C6 mov [esp+0x18], edi
    CallAt(c, 0x0078D350, 0x0077C8CF);  // 0077C8CA call 0x0078D350
    c.esi = c.eax;  // 0077C8CF mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x7u) {  // 0077C8D5 jnbe 0x0077C8E2
        Push(c, 0xBu);  // 0077C8D7 push 0x0B
        Push(c, 0x8u);  // 0077C8D9 push 0x08
        c.ecx = c.esi;  // 0077C8DB mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C8E2);  // 0077C8DD call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C8E2 mov ecx, [esi]
    c.ecx = c.ecx + 0x1Cu;  // 0077C8E4 add ecx, 0x1C
    Push(c, 0x821310u);  // 0077C8E7 push 0x821310
    CallAt(c, 0x0011DD20, 0x0077C8F1);  // 0077C8EC call 0x0011DD20
    c.ecx = c.esp + 0x14u;  // 0077C8F1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0077C8F5 push ecx
    c.ecx = R32(0x922078u);  // 0077C8F6 mov ecx, [0x00922078]
    c.ecx = c.ecx + 0x87Cu;  // 0077C8FC add ecx, 0x87C
    W32(c.esp + 0x18u, c.edi);  // 0077C902 mov [esp+0x18], edi
    CallAt(c, 0x0078D350, 0x0077C90B);  // 0077C906 call 0x0078D350
    c.esi = c.eax;  // 0077C90B mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x6u) {  // 0077C911 jnbe 0x0077C91E
        Push(c, 0xAu);  // 0077C913 push 0x0A
        Push(c, 0x7u);  // 0077C915 push 0x07
        c.ecx = c.esi;  // 0077C917 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C91E);  // 0077C919 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C91E mov ecx, [esi]
    c.ecx = c.ecx + 0x18u;  // 0077C920 add ecx, 0x18
    Push(c, 0x8212FCu);  // 0077C923 push 0x8212FC
    CallAt(c, 0x0011DD20, 0x0077C92D);  // 0077C928 call 0x0011DD20
    c.ecx = R32(0x922078u);  // 0077C92D mov ecx, [0x00922078]
    c.edx = c.esp + 0x14u;  // 0077C933 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0077C937 push edx
    c.ecx = c.ecx + 0x87Cu;  // 0077C938 add ecx, 0x87C
    W32(c.esp + 0x18u, c.edi);  // 0077C93E mov [esp+0x18], edi
    CallAt(c, 0x0078D350, 0x0077C947);  // 0077C942 call 0x0078D350
    c.esi = c.eax;  // 0077C947 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x5u) {  // 0077C94D jnbe 0x0077C95A
        Push(c, 0x9u);  // 0077C94F push 0x09
        Push(c, 0x6u);  // 0077C951 push 0x06
        c.ecx = c.esi;  // 0077C953 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C95A);  // 0077C955 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C95A mov ecx, [esi]
    c.ecx = c.ecx + 0x14u;  // 0077C95C add ecx, 0x14
    Push(c, 0x8212E8u);  // 0077C95F push 0x8212E8
    CallAt(c, 0x0011DD20, 0x0077C969);  // 0077C964 call 0x0011DD20
    c.ecx = R32(0x922078u);  // 0077C969 mov ecx, [0x00922078]
    c.eax = c.esp + 0x14u;  // 0077C96F lea eax, [esp+0x14]
    Push(c, c.eax);  // 0077C973 push eax
    c.ecx = c.ecx + 0x87Cu;  // 0077C974 add ecx, 0x87C
    W32(c.esp + 0x18u, c.edi);  // 0077C97A mov [esp+0x18], edi
    CallAt(c, 0x0078D350, 0x0077C983);  // 0077C97E call 0x0078D350
    c.esi = c.eax;  // 0077C983 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x4u) {  // 0077C989 jnbe 0x0077C996
        Push(c, 0x8u);  // 0077C98B push 0x08
        Push(c, 0x5u);  // 0077C98D push 0x05
        c.ecx = c.esi;  // 0077C98F mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C996);  // 0077C991 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C996 mov ecx, [esi]
    c.ecx = c.ecx + 0x10u;  // 0077C998 add ecx, 0x10
    Push(c, 0x8212D4u);  // 0077C99B push 0x8212D4
    CallAt(c, 0x0011DD20, 0x0077C9A5);  // 0077C9A0 call 0x0011DD20
    c.ecx = c.esp + 0x14u;  // 0077C9A5 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0077C9A9 push ecx
    c.ecx = R32(0x922078u);  // 0077C9AA mov ecx, [0x00922078]
    c.ecx = c.ecx + 0x87Cu;  // 0077C9B0 add ecx, 0x87C
    W32(c.esp + 0x18u, c.edi);  // 0077C9B6 mov [esp+0x18], edi
    CallAt(c, 0x0078D350, 0x0077C9BF);  // 0077C9BA call 0x0078D350
    c.esi = c.eax;  // 0077C9BF mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x3u) {  // 0077C9C5 jnbe 0x0077C9D2
        Push(c, 0x7u);  // 0077C9C7 push 0x07
        Push(c, 0x4u);  // 0077C9C9 push 0x04
        c.ecx = c.esi;  // 0077C9CB mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077C9D2);  // 0077C9CD call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077C9D2 mov ecx, [esi]
    c.ecx = c.ecx + 0xCu;  // 0077C9D4 add ecx, 0x0C
    Push(c, 0x8212C0u);  // 0077C9D7 push 0x8212C0
    CallAt(c, 0x0011DD20, 0x0077C9E1);  // 0077C9DC call 0x0011DD20
    c.ecx = R32(0x922078u);  // 0077C9E1 mov ecx, [0x00922078]
    c.edx = c.esp + 0x14u;  // 0077C9E7 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0077C9EB push edx
    c.ecx = c.ecx + 0x87Cu;  // 0077C9EC add ecx, 0x87C
    W32(c.esp + 0x18u, c.edi);  // 0077C9F2 mov [esp+0x18], edi
    CallAt(c, 0x0078D350, 0x0077C9FB);  // 0077C9F6 call 0x0078D350
    c.esi = c.eax;  // 0077C9FB mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 0077CA01 jnbe 0x0077CA0E
        Push(c, 0x6u);  // 0077CA03 push 0x06
        Push(c, 0x3u);  // 0077CA05 push 0x03
        c.ecx = c.esi;  // 0077CA07 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077CA0E);  // 0077CA09 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077CA0E mov ecx, [esi]
    c.ecx = c.ecx + 0x8u;  // 0077CA10 add ecx, 0x08
    Push(c, 0x8212B0u);  // 0077CA13 push 0x8212B0
    CallAt(c, 0x0011DD20, 0x0077CA1D);  // 0077CA18 call 0x0011DD20
    c.ecx = R32(0x922078u);  // 0077CA1D mov ecx, [0x00922078]
    c.eax = c.esp + 0x14u;  // 0077CA23 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0077CA27 push eax
    c.ecx = c.ecx + 0x87Cu;  // 0077CA28 add ecx, 0x87C
    W32(c.esp + 0x18u, c.edi);  // 0077CA2E mov [esp+0x18], edi
    CallAt(c, 0x0078D350, 0x0077CA37);  // 0077CA32 call 0x0078D350
    c.esi = c.eax;  // 0077CA37 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 0077CA3D jnbe 0x0077CA4A
        Push(c, 0x5u);  // 0077CA3F push 0x05
        Push(c, 0x2u);  // 0077CA41 push 0x02
        c.ecx = c.esi;  // 0077CA43 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077CA4A);  // 0077CA45 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077CA4A mov ecx, [esi]
    c.ecx = c.ecx + 0x4u;  // 0077CA4C add ecx, 0x04
    Push(c, 0x821294u);  // 0077CA4F push 0x821294
    CallAt(c, 0x0011DD20, 0x0077CA59);  // 0077CA54 call 0x0011DD20
    c.ecx = c.esp + 0x14u;  // 0077CA59 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0077CA5D push ecx
    c.ecx = R32(0x922078u);  // 0077CA5E mov ecx, [0x00922078]
    c.ecx = c.ecx + 0x87Cu;  // 0077CA64 add ecx, 0x87C
    W32(c.esp + 0x18u, c.edi);  // 0077CA6A mov [esp+0x18], edi
    CallAt(c, 0x0078D350, 0x0077CA73);  // 0077CA6E call 0x0078D350
    c.esi = c.eax;  // 0077CA73 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0077CA75 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0077CA7A jnbe 0x0077CA87
        Push(c, 0x4u);  // 0077CA7C push 0x04
        Push(c, 0x1u);  // 0077CA7E push 0x01
        c.ecx = c.esi;  // 0077CA80 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x0077CA87);  // 0077CA82 call 0x0045C2E0
    }
    c.ecx = R32(c.esi);  // 0077CA87 mov ecx, [esi]
    Push(c, 0x8150D8u);  // 0077CA89 push 0x8150D8
    CallAt(c, 0x0011DD20, 0x0077CA93);  // 0077CA8E call 0x0011DD20
    Push(c, 0xA6C1AAA8u);  // 0077CA93 push 0xA6C1AAA8
    CallAt(c, R32(0x922204u), 0x0077CA9E);  // 0077CA98 call [0x00922204]
    c.ecx = R32(0x922078u);  // 0077CA9E mov ecx, [0x00922078]
    c.esp = c.esp + 0x4u;  // 0077CAA4 add esp, 0x04
    Push(c, 0x821284u);  // 0077CAA7 push 0x821284
    c.ecx = c.ecx + 0x6E8u;  // 0077CAAC add ecx, 0x6E8
    CallAt(c, 0x0011DD20, 0x0077CAB7);  // 0077CAB2 call 0x0011DD20
    c.eax = R32(0x922078u);  // 0077CAB7 mov eax, [0x00922078]
    if (c.eax != 0) {  // 0077CABE jz 0x0077CAC5
        c.ecx = c.eax + 0x4u;  // 0077CAC0 lea ecx, [eax+0x04]
        goto loc_0077CAC7;  // 0077CAC3 jmp 0x0077CAC7
    }
    c.ecx = 0u;  // 0077CAC5 xor ecx, ecx
loc_0077CAC7:
    c.edx = R32(c.ecx);  // 0077CAC7 mov edx, [ecx]
    Push(c, c.ecx);  // 0077CAC9 push ecx
    c.eax = c.esp;  // 0077CACA mov eax, esp
    Push(c, 0x164750u);  // 0077CACC push 0x164750
    Push(c, 0x0u);  // 0077CAD1 push 0x00
    Push(c, 0x0u);  // 0077CAD3 push 0x00
    Push(c, 0x0u);  // 0077CAD5 push 0x00
    Push(c, 0x0u);  // 0077CAD7 push 0x00
    W32(c.eax, c.edx);  // 0077CAD9 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0077CAE0);  // 0077CADB call 0x0011A910
    c.eax = R32(0x922078u);  // 0077CAE0 mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 0077CAE5 add esp, 0x18
    if (c.eax != 0) {  // 0077CAEA jz 0x0077CAF1
        c.eax = c.eax + 0x4u;  // 0077CAEC add eax, 0x04
        goto loc_0077CAF3;  // 0077CAEF jmp 0x0077CAF3
    }
    c.eax = 0u;  // 0077CAF1 xor eax, eax
loc_0077CAF3:
    c.eax = R32(c.eax);  // 0077CAF3 mov eax, [eax]
    Push(c, c.ecx);  // 0077CAF5 push ecx
    c.ecx = c.esp;  // 0077CAF6 mov ecx, esp
    W32(c.ecx, c.eax);  // 0077CAF8 mov [ecx], eax
    CallAt(c, 0x00761740, 0x0077CAFF);  // 0077CAFA call 0x00761740
    c.esp = c.esp + 0x4u;  // 0077CAFF add esp, 0x04
    c.edi = Pop(c);  // 0077CB02 pop edi
    c.esi = Pop(c);  // 0077CB03 pop esi
    c.ebp = Pop(c);  // 0077CB04 pop ebp
    c.ebx = Pop(c);  // 0077CB05 pop ebx
    c.esp = c.esp + 0x8u;  // 0077CB06 add esp, 0x08
    return Ret(c);  // 0077CB09 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00766170) { decomp::BroLvl_buchholz_SetupSquadNames(ctx); }
DECOMP_FUNC(007755E0) { decomp::BroLvl_buchholz_GetFunctionByHash(ctx); }
DECOMP_FUNC(0077C090) { decomp::BroLvl_buchholz_EnemySightedDialogue(ctx); }
