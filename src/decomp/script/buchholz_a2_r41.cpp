// script / BUCHHOLZ mission section, agent 2 round 41: buchholz level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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
// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_buchholz_Ev3FollowTank (0076C1B0): calls BroLvl_buchholz_AllowedStancesLoopC, BroLvl_buchholz_FollowTankAiSettings ("walkdist"), BroLvl_buchholz_GetEntArrayFirst ("ev3_followtank_path_left"), BroLvl_buchholz_GetEntArrayFirst ("ev3_followtank_path_right"), Mission_SetKeyCall151370 (2 times), DynArray_Resize (2 times), the script interface's ScrActor_GetFloat_d4, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, the script interface's ScrActor_SetFloat_d4, DynArray_Resize (3 times), Mission_Call158AA0_Level
void BroLvl_buchholz_Ev3FollowTank(X86Context& c) {
    c.esp = c.esp - 0x14u;  // 0076C1B0 sub esp, 0x14
    Push(c, c.ebx);  // 0076C1B3 push ebx
    Push(c, c.ebp);  // 0076C1B4 push ebp
    Push(c, c.esi);  // 0076C1B5 push esi
    Push(c, c.edi);  // 0076C1B6 push edi
    c.eax = 0x738B1A5u;  // 0076C1B7 mov eax, 0x738B1A5
    Push(c, c.eax);  // 0076C1BC push eax
    c.ecx = 0x70B89A4u;  // 0076C1BD mov ecx, 0x70B89A4
    c.edx = 0xC1165808u;  // 0076C1C2 mov edx, 0xC1165808
    Push(c, c.ecx);  // 0076C1C7 push ecx
    Push(c, c.edx);  // 0076C1C8 push edx
    CallAt(c, 0x0076AA10, 0x0076C1CE);  // 0076C1C9 call 0x0076AA10
    c.eax = R32(0x922078u);  // 0076C1CE mov eax, [0x00922078]
    c.esp = c.esp + 0xCu;  // 0076C1D3 add esp, 0x0C
    if (c.eax != 0) {  // 0076C1D8 jz 0x0076C1DF
        c.esi = c.eax + 0x4u;  // 0076C1DA lea esi, [eax+0x04]
        goto loc_0076C1E1;  // 0076C1DD jmp 0x0076C1E1
    }
    c.esi = 0u;  // 0076C1DF xor esi, esi
loc_0076C1E1:
    Push(c, c.ecx);  // 0076C1E1 push ecx
    W32(c.esp + 0x20u, c.esp);  // 0076C1E2 mov [esp+0x20], esp
    c.eax = c.esp;  // 0076C1E6 mov eax, esp
    Push(c, c.ecx);  // 0076C1E8 push ecx
    c.ecx = c.esp;  // 0076C1E9 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0076C1EB mov [esp+0x24], esp
    Push(c, 0x820894u);  // 0076C1EF push 0x820894
    W32(c.eax, 0xFAu);  // 0076C1F4 mov dword ptr [eax], 0xFA
    CallAt(c, 0x0011EB50, 0x0076C1FF);  // 0076C1FA call 0x0011EB50
    Push(c, c.ecx);  // 0076C1FF push ecx
    c.ecx = R32(c.esi);  // 0076C200 mov ecx, [esi]
    c.eax = c.esp;  // 0076C202 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0076C204 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0076C208 mov [eax], ecx
    CallAt(c, 0x00767440, 0x0076C20F);  // 0076C20A call 0x00767440
    c.esp = c.esp + 0x8u;  // 0076C20F add esp, 0x08
    c.ecx = c.esp;  // 0076C212 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0076C214 mov [esp+0x20], esp
    Push(c, 0x820C40u);  // 0076C218 push 0x820C40
    CallAt(c, 0x0011EB50, 0x0076C222);  // 0076C21D call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0076C222 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0076C226 push edx
    CallAt(c, 0x00764E40, 0x0076C22C);  // 0076C227 call 0x00764E40
    c.esp = c.esp + 0x4u;  // 0076C22C add esp, 0x04
    c.ecx = c.esp;  // 0076C22F mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0076C231 mov [esp+0x20], esp
    Push(c, 0x820C24u);  // 0076C235 push 0x820C24
    CallAt(c, 0x0011EB50, 0x0076C23F);  // 0076C23A call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 0076C23F lea eax, [esp+0x18]
    Push(c, c.eax);  // 0076C243 push eax
    CallAt(c, 0x00764E40, 0x0076C249);  // 0076C244 call 0x00764E40
    c.ecx = R32(0x922078u);  // 0076C249 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x878u);  // 0076C24F mov edx, [ecx+0x878]
    c.esp = c.esp + 0x4u;  // 0076C255 add esp, 0x04
    c.eax = c.esp;  // 0076C258 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0076C25A mov [esp+0x20], esp
    Push(c, c.ecx);  // 0076C25E push ecx
    W32(c.eax, c.edx);  // 0076C25F mov [eax], edx
    c.eax = c.esp;  // 0076C261 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0076C263 mov [esp+0x24], esp
    Push(c, c.ecx);  // 0076C267 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0076C268 mov ecx, [esp+0x1C]
    W32(c.eax, 0x96u);  // 0076C26C mov dword ptr [eax], 0x96
    c.eax = c.esp;  // 0076C272 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0076C274 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0076C278 mov [eax], ecx
    CallAt(c, 0x00156A60, 0x0076C27F);  // 0076C27A call 0x00156A60
    c.edx = R32(0x922078u);  // 0076C27F mov edx, [0x00922078]
    c.ecx = R32(c.edx + 0x878u);  // 0076C285 mov ecx, [edx+0x878]
    c.edx = R32(c.esp + 0x20u);  // 0076C28B mov edx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 0076C28F add esp, 0x08
    c.eax = c.esp;  // 0076C292 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0076C294 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0076C298 mov [eax], ecx
    Push(c, c.ecx);  // 0076C29A push ecx
    c.eax = c.esp;  // 0076C29B mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0076C29D mov [esp+0x24], esp
    Push(c, c.ecx);  // 0076C2A1 push ecx
    W32(c.eax, 0x96u);  // 0076C2A2 mov dword ptr [eax], 0x96
    c.eax = c.esp;  // 0076C2A8 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0076C2AA mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 0076C2AE mov [eax], edx
    CallAt(c, 0x00156A60, 0x0076C2B5);  // 0076C2B0 call 0x00156A60
    c.eax = R32(0x922078u);  // 0076C2B5 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 0076C2BA mov ecx, [eax+0x924]
    c.edx = 0u;  // 0076C2C0 xor edx, edx
    c.esp = c.esp + 0xCu;  // 0076C2C2 add esp, 0x0C
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 0076C2C7 setnle dl
    c.ecx = c.edx;  // 0076C2CA mov ecx, edx
    if (c.ecx == 0) goto loc_0076C4B9;  // 0076C2CE jz 0x0076C4B9
    c.edi = 0u;  // 0076C2D4 xor edi, edi
    c.esi = 0x1u;  // 0076C2D6 mov esi, 0x01
    goto loc_0076C2E0;  // 0076C2DB jmp 0x0076C2E0
loc_0076C2E0:
    c.ebx = c.eax + 0x91Cu;  // 0076C2E0 lea ebx, [eax+0x91C]
    c.eax = R32(c.ebx + 0x8u);  // 0076C2E6 mov eax, [ebx+0x08]
    c.ebp = c.esi - 0x1u;  // 0076C2E9 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 0076C2EE jb 0x0076C2FC
        c.eax = c.esi + 0x3u;  // 0076C2F0 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0076C2F3 push eax
        Push(c, c.esi);  // 0076C2F4 push esi
        c.ecx = c.ebx;  // 0076C2F5 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0076C2FC);  // 0076C2F7 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0076C2FC mov eax, [ebx]
    c.ecx = R32(c.eax + c.edi * 1);  // 0076C2FE mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0076C301 add eax, edi
    Push(c, c.ecx);  // 0076C303 push ecx
    CallAt(c, R32(0x922214u), 0x0076C30A);  // 0076C304 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0076C30A add esp, 0x04
    if (c.eax == 0) goto loc_0076C49F;  // 0076C30F jz 0x0076C49F
    c.ebx = R32(0x922078u);  // 0076C315 mov ebx, [0x00922078]
    c.eax = R32(c.ebx + 0x924u);  // 0076C31B mov eax, [ebx+0x924]
    c.ebx = c.ebx + 0x91Cu;  // 0076C321 add ebx, 0x91C
    if (c.ebp >= c.eax) {  // 0076C329 jb 0x0076C337
        c.edx = c.esi + 0x3u;  // 0076C32B lea edx, [esi+0x03]
        Push(c, c.edx);  // 0076C32E push edx
        Push(c, c.esi);  // 0076C32F push esi
        c.ecx = c.ebx;  // 0076C330 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0076C337);  // 0076C332 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0076C337 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 0076C339 add eax, edi
    c.eax = R32(c.eax);  // 0076C33B mov eax, [eax]
    Push(c, c.eax);  // 0076C33D push eax
    CallAt(c, R32(0x922C58u), 0x0076C344);  // 0076C33E call [0x00922C58]
    FstpF(c, c.esp + 0x20u);  // 0076C344 fstp [esp+0x20]
    c.ebx = R32(0x922078u);  // 0076C348 mov ebx, [0x00922078]
    c.eax = R32(c.ebx + 0x924u);  // 0076C34E mov eax, [ebx+0x924]
    c.ebx = c.ebx + 0x91Cu;  // 0076C354 add ebx, 0x91C
    c.esp = c.esp + 0x4u;  // 0076C35A add esp, 0x04
    if (c.ebp >= c.eax) {  // 0076C35F jb 0x0076C36D
        c.ecx = c.esi + 0x3u;  // 0076C361 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0076C364 push ecx
        Push(c, c.esi);  // 0076C365 push esi
        c.ecx = c.ebx;  // 0076C366 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0076C36D);  // 0076C368 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0076C36D mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 0076C36F add eax, edi
    c.eax = R32(c.eax);  // 0076C371 mov eax, [eax]
    Push(c, c.eax);  // 0076C373 push eax
    CallAt(c, 0x0011DB20, 0x0076C379);  // 0076C374 call 0x0011DB20
    c.ebx = c.eax;  // 0076C379 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 0076C37B add esp, 0x04
    if (c.ebx == 0) {  // 0076C380 jnz 0x0076C387
        c.ebx = 0x922E94u;  // 0076C382 mov ebx, 0x922E94
    }
    Push(c, 0xD83409u);  // 0076C387 push 0xD83409
    c.ecx = c.ebx;  // 0076C38C mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x0076C393);  // 0076C38E call 0x0011DB70
    if (c.eax == 0) {  // 0076C395 jnz 0x0076C3B6
        LoadSS(c, 0, R32(0x922EACu));  // 0076C397 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0076C39F movss [esp+0x18], xmm0
        c.edx = R32(c.esp + 0x18u);  // 0076C3A5 mov edx, [esp+0x18]
        Push(c, c.edx);  // 0076C3A9 push edx
        Push(c, 0xD83409u);  // 0076C3AA push 0xD83409
        c.ecx = c.ebx;  // 0076C3AF mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x0076C3B6);  // 0076C3B1 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0076C3B6 mov ecx, [esp+0x1C]
    W32(c.eax, c.ecx);  // 0076C3BA mov [eax], ecx
    c.ebx = R32(0x922078u);  // 0076C3BC mov ebx, [0x00922078]
    c.eax = R32(c.ebx + 0x924u);  // 0076C3C2 mov eax, [ebx+0x924]
    c.ebx = c.ebx + 0x91Cu;  // 0076C3C8 add ebx, 0x91C
    if (c.ebp >= c.eax) {  // 0076C3D0 jb 0x0076C3DE
        c.edx = c.esi + 0x3u;  // 0076C3D2 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0076C3D5 push edx
        Push(c, c.esi);  // 0076C3D6 push esi
        c.ecx = c.ebx;  // 0076C3D7 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0076C3DE);  // 0076C3D9 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0076C3DE mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 0076C3E0 add eax, edi
    c.eax = R32(c.eax);  // 0076C3E2 mov eax, [eax]
    Push(c, 0x3F800000u);  // 0076C3E4 push 0x3F800000
    Push(c, c.eax);  // 0076C3E9 push eax
    CallAt(c, R32(0x922C5Cu), 0x0076C3F0);  // 0076C3EA call [0x00922C5C]
    c.eax = R32(0x922078u);  // 0076C3F0 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 0076C3F5 mov ecx, [eax+0x924]
    c.ebx = c.eax + 0x91Cu;  // 0076C3FB lea ebx, [eax+0x91C]
    c.esp = c.esp + 0x8u;  // 0076C401 add esp, 0x08
    if (c.ebp >= c.ecx) {  // 0076C406 jb 0x0076C419
        c.ecx = c.esi + 0x3u;  // 0076C408 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0076C40B push ecx
        Push(c, c.esi);  // 0076C40C push esi
        c.ecx = c.ebx;  // 0076C40D mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0076C414);  // 0076C40F call 0x00015A90
        c.eax = R32(0x922078u);  // 0076C414 mov eax, [0x00922078]
    }
    c.ecx = R32(c.ebx);  // 0076C419 mov ecx, [ebx]
    c.edx = R32(c.eax + 0x870u);  // 0076C41B mov edx, [eax+0x870]
    c.ecx = c.ecx + c.edi;  // 0076C421 add ecx, edi
    c.ecx = R32(c.ecx);  // 0076C423 mov ecx, [ecx]
    if (c.ecx == c.edx) goto loc_0076C4A4;  // 0076C427 jz 0x0076C4A4
    c.edx = c.esi - 0x1u;  // 0076C429 lea edx, [esi-0x01]
    c.edx = c.edx & 0x80000001u;  // 0076C42C and edx, 0x80000001
    if (int32_t(c.edx) < 0) {  // 0076C432 jns 0x0076C439
        c.edx = c.edx - 1u;  // 0076C434 dec edx
        c.edx = c.edx | 0xFFFFFFFEu;  // 0076C435 or edx, 0xFFFFFFFE
        c.edx = c.edx + 1u;  // 0076C438 inc edx
    }
    c.ebx = c.eax + 0x91Cu;  // 0076C439 lea ebx, [eax+0x91C]
    c.eax = R32(c.ebx + 0x8u);  // 0076C43F mov eax, [ebx+0x08]
    if (c.edx == 0) goto loc_0076C46B;  // 0076C442 jz 0x0076C46B (the zero flag of 0076C42C and, or of 0076C438 inc: edx as it ends)
    if (c.ebp >= c.eax) {  // 0076C446 jb 0x0076C454
        c.eax = c.esi + 0x3u;  // 0076C448 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0076C44B push eax
        Push(c, c.esi);  // 0076C44C push esi
        c.ecx = c.ebx;  // 0076C44D mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0076C454);  // 0076C44F call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0076C454 mov eax, [ebx]
    c.edx = R32(c.eax + c.edi * 1);  // 0076C456 mov edx, [eax+edi*1]
    Push(c, c.ecx);  // 0076C459 push ecx
    c.eax = c.eax + c.edi;  // 0076C45A add eax, edi
    c.ecx = c.esp;  // 0076C45C mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0076C45E mov [esp+0x24], esp
    W32(c.ecx, c.edx);  // 0076C462 mov [ecx], edx
    Push(c, c.ecx);  // 0076C464 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0076C465 mov ecx, [esp+0x18]
    goto loc_0076C48F;  // 0076C469 jmp 0x0076C48F
loc_0076C46B:
    if (c.ebp >= c.eax) {  // 0076C46D jb 0x0076C47B
        c.edx = c.esi + 0x3u;  // 0076C46F lea edx, [esi+0x03]
        Push(c, c.edx);  // 0076C472 push edx
        Push(c, c.esi);  // 0076C473 push esi
        c.ecx = c.ebx;  // 0076C474 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0076C47B);  // 0076C476 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0076C47B mov eax, [ebx]
    Push(c, c.ecx);  // 0076C47D push ecx
    c.eax = c.eax + c.edi;  // 0076C47E add eax, edi
    c.eax = R32(c.eax);  // 0076C480 mov eax, [eax]
    c.ecx = c.esp;  // 0076C482 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0076C484 mov [esp+0x24], esp
    W32(c.ecx, c.eax);  // 0076C488 mov [ecx], eax
    Push(c, c.ecx);  // 0076C48A push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0076C48B mov ecx, [esp+0x1C]
loc_0076C48F:
    c.eax = c.esp;  // 0076C48F mov eax, esp
    W32(c.eax, c.ecx);  // 0076C491 mov [eax], ecx
    W32(c.esp + 0x28u, c.esp);  // 0076C493 mov [esp+0x28], esp
    CallAt(c, 0x0015AA50, 0x0076C49C);  // 0076C497 call 0x0015AA50
    c.esp = c.esp + 0x8u;  // 0076C49C add esp, 0x08
loc_0076C49F:
    c.eax = R32(0x922078u);  // 0076C49F mov eax, [0x00922078]
loc_0076C4A4:
    c.ecx = R32(c.eax + 0x924u);  // 0076C4A4 mov ecx, [eax+0x924]
    c.esi = c.esi + 1u;  // 0076C4AA inc esi
    c.edx = c.esi - 0x1u;  // 0076C4AB lea edx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0076C4AE add edi, 0x04
    if (int32_t(c.edx) < int32_t(c.ecx)) goto loc_0076C2E0;  // 0076C4B3 jl 0x0076C2E0
loc_0076C4B9:
    c.edi = Pop(c);  // 0076C4B9 pop edi
    c.esi = Pop(c);  // 0076C4BA pop esi
    c.ebp = Pop(c);  // 0076C4BB pop ebp
    c.ebx = Pop(c);  // 0076C4BC pop ebx
    c.esp = c.esp + 0x14u;  // 0076C4BD add esp, 0x14
    return Ret(c);  // 0076C4C0 ret
}

// BroLvl_buchholz_IsAI_IsAlive_gas_man (0076E5D0): calls the script interface's GScr_IsAI, the script interface's GScr_IsAlive, the script interface's Scr_EndOn, Scr_WaitTill, the script interface's ScrSentient_SetInt_30, the script interface's ScrActor_SetInt_7e8, the script interface's ScrEnt_SetAnimname ("gas_man"), the script interface's GScr_GetTagOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("p_lvl_gascan_B"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's Ent_AttachToTagChecked, BroLvl_buchholz_GetEntArrayFirst ("tag_turret", "player_tank"), ScrIface_GetVec3_61C, BroLvl_buchholz_WaitTill_7602E0, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_ent_hash_str_ent_ent_b_BUCHHOLZ (notify hashes 0xFFFFFFFF, 0x3AA3972D, 0x57535F7D, 0x9C0F4C1A); sets to 1 the bytes +0x34, +0x908 of an object it holds (the level object for a notify); threads of BroScr_AnimLoopAtNodeArrayCall_BUCHHOLZ; in an SEH frame, its script strings released
void BroLvl_buchholz_IsAI_IsAlive_gas_man(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0076E5D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0076E5D6 push 0xFFFFFFFF
    Push(c, 0x3685FDu);  // 0076E5D8 push 0x3685FD
    Push(c, c.eax);  // 0076E5DD push eax
    W32(c.fs_base, c.esp);  // 0076E5DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0076E5E5 sub esp, 0x24
    Push(c, c.esi);  // 0076E5E8 push esi
    c.esi = R32(c.esp + 0x38u);  // 0076E5E9 mov esi, [esp+0x38]
    Push(c, c.edi);  // 0076E5ED push edi
    Push(c, c.esi);  // 0076E5EE push esi
    CallAt(c, R32(0x92221Cu), 0x0076E5F5);  // 0076E5EF call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 0076E5F5 add esp, 0x04
    if (c.eax == 0) goto loc_0076E99A;  // 0076E5FA jz 0x0076E99A
    Push(c, c.esi);  // 0076E600 push esi
    CallAt(c, R32(0x922210u), 0x0076E607);  // 0076E601 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0076E607 add esp, 0x04
    if (c.eax == 0) goto loc_0076E99A;  // 0076E60C jz 0x0076E99A
    Push(c, 0x6730AE8u);  // 0076E612 push 0x6730AE8
    Push(c, c.esi);  // 0076E617 push esi
    CallAt(c, R32(0x922188u), 0x0076E61E);  // 0076E618 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0076E61E add esp, 0x08
    c.eax = 0x32304Cu;  // 0076E621 mov eax, 0x32304C
    Push(c, c.eax);  // 0076E626 push eax
    Push(c, c.ecx);  // 0076E627 push ecx
    c.eax = c.esp;  // 0076E628 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0076E62A mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0076E62E mov [eax], esi
    CallAt(c, 0x0011E570, 0x0076E635);  // 0076E630 call 0x0011E570
    Push(c, 0x1u);  // 0076E635 push 0x01
    Push(c, c.esi);  // 0076E637 push esi
    CallAt(c, R32(0x922E0Cu), 0x0076E63E);  // 0076E638 call [0x00922E0C]
    Push(c, 0x1u);  // 0076E63E push 0x01
    Push(c, c.esi);  // 0076E640 push esi
    CallAt(c, R32(0x922D14u), 0x0076E647);  // 0076E641 call [0x00922D14]
    c.esp = c.esp + 0x18u;  // 0076E647 add esp, 0x18
    Push(c, 0x820DFCu);  // 0076E64A push 0x820DFC
    c.ecx = c.esp + 0xCu;  // 0076E64F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0076E658);  // 0076E653 call 0x0011EB50
    Push(c, c.ecx);  // 0076E658 push ecx
    c.eax = c.esp + 0xCu;  // 0076E659 lea eax, [esp+0x0C]
    c.ecx = c.esp;  // 0076E65D mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0076E65F mov [esp+0x10], esp
    Push(c, c.eax);  // 0076E663 push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 0076E664 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D5E0, 0x0076E671);  // 0076E66C call 0x0011D5E0
    Push(c, c.esi);  // 0076E671 push esi
    CallAt(c, R32(0x922C44u), 0x0076E678);  // 0076E672 call [0x00922C44]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0076E678 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0076E67B add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0076E67E lea ecx, [esp+0x08]
    W32(c.esp + 0x34u, c.edi);  // 0076E682 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x0076E68B);  // 0076E686 call 0x0011D640
    Push(c, 0x7F6438u);  // 0076E68B push 0x7F6438
    c.ecx = c.esp + 0x10u;  // 0076E690 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0076E699);  // 0076E694 call 0x0011EB50
    Push(c, 0x83AB98u);  // 0076E699 push 0x83AB98
    c.ecx = c.esp + 0xCu;  // 0076E69E lea ecx, [esp+0x0C]
    W32(c.esp + 0x38u, 0x1u);  // 0076E6A2 mov dword ptr [esp+0x38], 0x01
    CallAt(c, 0x0011EB50, 0x0076E6AF);  // 0076E6AA call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0076E6AF movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0xCu;  // 0076E6B7 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0076E6BB push ecx
    c.edx = c.esp + 0x18u;  // 0076E6BC lea edx, [esp+0x18]
    Push(c, c.edx);  // 0076E6C0 push edx
    Push(c, c.esi);  // 0076E6C1 push esi
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 0076E6C2 mov byte ptr [esp+0x40], 0x02
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0076E6C7 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0076E6CD movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0076E6D3 movss [esp+0x28], xmm0
    CallAt(c, R32(0x92261Cu), 0x0076E6DF);  // 0076E6D9 call [0x0092261C]
    c.eax = R32(c.esp + 0x20u);  // 0076E6DF mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 0076E6E3 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 0076E6E7 mov edx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.eax);  // 0076E6EB mov [esp+0x2C], eax
    Push(c, 0x0u);  // 0076E6EF push 0x00
    c.eax = c.esp + 0x30u;  // 0076E6F1 lea eax, [esp+0x30]
    W32(c.esp + 0x34u, c.ecx);  // 0076E6F5 mov [esp+0x34], ecx
    Push(c, c.eax);  // 0076E6F9 push eax
    c.ecx = c.esp + 0x1Cu;  // 0076E6FA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0076E6FE push ecx
    W32(c.esp + 0x40u, c.edx);  // 0076E6FF mov [esp+0x40], edx
    CallAt(c, R32(0x9222F0u), 0x0076E709);  // 0076E703 call [0x009222F0]
    c.edx = R32(0x922078u);  // 0076E709 mov edx, [0x00922078]
    c.esp = c.esp + 0x18u;  // 0076E70F add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0076E712 lea ecx, [esp+0x08]
    W32(c.edx + 0x904u, c.eax);  // 0076E716 mov [edx+0x904], eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0076E71C mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x0076E726);  // 0076E721 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0076E726 lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.edi);  // 0076E72A mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x0076E733);  // 0076E72E call 0x0011D640
    Push(c, 0x820DECu);  // 0076E733 push 0x820DEC
    c.ecx = c.esp + 0x10u;  // 0076E738 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0076E741);  // 0076E73C call 0x0011EB50
    c.eax = R32(0x922078u);  // 0076E741 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x904u);  // 0076E746 mov eax, [eax+0x904]
    Push(c, 0x0u);  // 0076E74C push 0x00
    c.ecx = c.esp + 0x10u;  // 0076E74E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0076E752 push ecx
    Push(c, c.eax);  // 0076E753 push eax
    W32(c.esp + 0x40u, 0x3u);  // 0076E754 mov dword ptr [esp+0x40], 0x03
    CallAt(c, R32(0x922548u), 0x0076E762);  // 0076E75C call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0076E762 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0076E765 lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.edi);  // 0076E769 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x0076E772);  // 0076E76D call 0x0011D640
    c.edx = R32(0x922078u);  // 0076E772 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x904u);  // 0076E778 mov eax, [edx+0x904]
    Push(c, c.eax);  // 0076E77E push eax
    c.ecx = c.esp + 0x24u;  // 0076E77F lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0076E783 push ecx
    CallAt(c, R32(0x922BA0u), 0x0076E78A);  // 0076E784 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0076E78A mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0076E78C mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 0076E78F mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x8u);  // 0076E793 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 0076E796 movss xmm2, dword ptr [esp+0x1C]
    W32(c.esp + 0x20u, c.ecx);  // 0076E79C mov [esp+0x20], ecx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0076E7A0 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB64u));  // 0076E7A6 addss xmm0, [0x0083EB64]
    Push(c, c.ecx);  // 0076E7AE push ecx
    W32(c.esp + 0x28u, c.edx);  // 0076E7AF mov [esp+0x28], edx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 0076E7B3 movss xmm1, dword ptr [esp+0x28]
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 0076E7B9 movss [esp+0x20], xmm2
    c.ecx = R32(c.esp + 0x20u);  // 0076E7BF mov ecx, [esp+0x20]
    c.eax = c.esp;  // 0076E7C3 mov eax, esp
    W32(c.eax, c.ecx);  // 0076E7C5 mov [eax], ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0076E7C7 movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 0076E7CD mov edx, [esp+0x24]
    W32(c.eax + 0x4u, c.edx);  // 0076E7D1 mov [eax+0x04], edx
    c.edx = R32(0x922078u);  // 0076E7D4 mov edx, [0x00922078]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0076E7DA movss [esp+0x28], xmm1
    c.ecx = R32(c.esp + 0x28u);  // 0076E7E0 mov ecx, [esp+0x28]
    W32(c.eax + 0x8u, c.ecx);  // 0076E7E4 mov [eax+0x08], ecx
    c.eax = R32(c.edx + 0x904u);  // 0076E7E7 mov eax, [edx+0x904]
    Push(c, c.eax);  // 0076E7ED push eax
    CallAt(c, R32(0x922BA4u), 0x0076E7F4);  // 0076E7EE call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0076E7F4 add esp, 0x10
    Push(c, 0x7F6438u);  // 0076E7F7 push 0x7F6438
    c.ecx = c.esp + 0x10u;  // 0076E7FC lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0076E805);  // 0076E800 call 0x0011EB50
    c.ecx = R32(0x922078u);  // 0076E805 mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x904u);  // 0076E80B mov eax, [ecx+0x904]
    c.edx = c.esp + 0xCu;  // 0076E811 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0076E815 push edx
    Push(c, c.esi);  // 0076E816 push esi
    Push(c, c.eax);  // 0076E817 push eax
    W32(c.esp + 0x40u, 0x4u);  // 0076E818 mov dword ptr [esp+0x40], 0x04
    CallAt(c, R32(0x9224F8u), 0x0076E826);  // 0076E820 call [0x009224F8]
    c.esp = c.esp + 0xCu;  // 0076E826 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0076E829 lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.edi);  // 0076E82D mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x0076E836);  // 0076E831 call 0x0011D640
    Push(c, 0x838A48u);  // 0076E836 push 0x838A48
    c.ecx = c.esp + 0x10u;  // 0076E83B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0076E844);  // 0076E83F call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 0076E844 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0076E848 push eax
    Push(c, c.ecx);  // 0076E849 push ecx
    c.ecx = c.esp;  // 0076E84A mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0076E84C mov [esp+0x10], esp
    Push(c, 0x82DD9Cu);  // 0076E850 push 0x82DD9C
    W32(c.esp + 0x40u, 0x5u);  // 0076E855 mov dword ptr [esp+0x40], 0x05
    CallAt(c, 0x0011EB50, 0x0076E862);  // 0076E85D call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 0076E862 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0076E866 push ecx
    CallAt(c, 0x00764E40, 0x0076E86C);  // 0076E867 call 0x00764E40
    c.esp = c.esp + 0x8u;  // 0076E86C add esp, 0x08
    Push(c, c.eax);  // 0076E86F push eax
    c.edx = c.esp + 0x28u;  // 0076E870 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0076E874 push edx
    CallAt(c, 0x0011A4A0, 0x0076E87A);  // 0076E875 call 0x0011A4A0
    c.esp = c.esp + 0xCu;  // 0076E87A add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0076E87D lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.edi);  // 0076E881 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x0076E88A);  // 0076E885 call 0x0011D640
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 0076E88A movss xmm2, dword ptr [esp+0x20]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x820DE8u));  // 0076E890 addss xmm2, [0x00820DE8]
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 0076E898 movss xmm1, dword ptr [esp+0x24]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0076E89E movss xmm0, dword ptr [esp+0x28]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x820DE4u);  // 0076E8A4 subss xmm1, [0x00820DE4]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x820DE0u);  // 0076E8AC subss xmm0, [0x00820DE0]
    c.esp = c.esp - 0xCu;  // 0076E8B4 sub esp, 0x0C
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 0076E8B7 movss [esp+0x20], xmm2
    c.ecx = R32(c.esp + 0x20u);  // 0076E8BD mov ecx, [esp+0x20]
    c.eax = c.esp;  // 0076E8C1 mov eax, esp
    W32(c.eax, c.ecx);  // 0076E8C3 mov [eax], ecx
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0076E8C5 movss [esp+0x24], xmm1
    c.edx = R32(c.esp + 0x24u);  // 0076E8CB mov edx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0076E8CF movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 0076E8D5 mov ecx, [esp+0x28]
    W32(c.eax + 0x4u, c.edx);  // 0076E8D9 mov [eax+0x04], edx
    Push(c, c.ecx);  // 0076E8DC push ecx
    W32(c.eax + 0x8u, c.ecx);  // 0076E8DD mov [eax+0x08], ecx
    c.eax = c.esp;  // 0076E8E0 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0076E8E2 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0076E8E6 mov [eax], esi
    CallAt(c, 0x007602E0, 0x0076E8ED);  // 0076E8E8 call 0x007602E0
    Push(c, 0x3AA3972Du);  // 0076E8ED push 0x3AA3972D
    Push(c, c.esi);  // 0076E8F2 push esi
    CallAt(c, R32(0x9221A4u), 0x0076E8F9);  // 0076E8F3 call [0x009221A4]
    Push(c, 0xCu);  // 0076E8F9 push 0x0C
    CallAt(c, R32(0x922928u), 0x0076E901);  // 0076E8FB call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0076E901 add esp, 0x1C
    if (c.eax != 0) {  // 0076E906 jz 0x0076E91A
        W32(c.eax, 0x7F5BA0u);  // 0076E908 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x76CF40u);  // 0076E90E mov dword ptr [eax+0x04], 0x76CF40
        W32(c.eax + 0x8u, c.esi);  // 0076E915 mov [eax+0x08], esi
        goto loc_0076E91C;  // 0076E918 jmp 0x0076E91C
    }
    c.eax = 0u;  // 0076E91A xor eax, eax
loc_0076E91C:
    Push(c, 0x0u);  // 0076E91C push 0x00
    Push(c, c.eax);  // 0076E91E push eax
    Push(c, c.esi);  // 0076E91F push esi
    Push(c, 0x0u);  // 0076E920 push 0x00
    Push(c, 0x0u);  // 0076E922 push 0x00
    Push(c, 0x0u);  // 0076E924 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0076E92C);  // 0076E926 call [0x0092216C]
    c.edx = R32(0x922078u);  // 0076E92C mov edx, [0x00922078]
    W8(c.edx + 0x908u, uint8_t(0x1u));  // 0076E932 mov byte ptr [edx+0x908], 0x01
    c.eax = R32(0x922078u);  // 0076E939 mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 0076E93E add esp, 0x18
    if (c.eax != 0) {  // 0076E943 jz 0x0076E94A
        c.eax = c.eax + 0x4u;  // 0076E945 add eax, 0x04
        goto loc_0076E94C;  // 0076E948 jmp 0x0076E94C
    }
    c.eax = 0u;  // 0076E94A xor eax, eax
loc_0076E94C:
    Push(c, 0x922E84u);  // 0076E94C push 0x922E84
    Push(c, 0x922EA0u);  // 0076E951 push 0x922EA0
    c.ecx = c.esp + 0x14u;  // 0076E956 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0076E95A push ecx
    Push(c, 0x922E90u);  // 0076E95B push 0x922E90
    c.edx = c.esp + 0x18u;  // 0076E960 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0076E964 push edx
    c.edx = R32(c.eax);  // 0076E965 mov edx, [eax]
    c.ecx = c.esp + 0x50u;  // 0076E967 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0076E96B push ecx
    Push(c, c.ecx);  // 0076E96C push ecx
    c.ecx = c.esp;  // 0076E96D mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0076E96F mov [esp+0x2C], esp
    Push(c, 0x767A30u);  // 0076E973 push 0x767A30
    Push(c, 0x0u);  // 0076E978 push 0x00
    Push(c, 0x0u);  // 0076E97A push 0x00
    Push(c, 0x0u);  // 0076E97C push 0x00
    Push(c, 0x0u);  // 0076E97E push 0x00
    W32(c.esp + 0x3Cu, 0x57535F7Du);  // 0076E980 mov dword ptr [esp+0x3C], 0x57535F7D
    W32(c.esp + 0x38u, 0x9C0F4C1Au);  // 0076E988 mov dword ptr [esp+0x38], 0x9C0F4C1A
    W32(c.ecx, c.edx);  // 0076E990 mov [ecx], edx
    CallAt(c, 0x0078AB20, 0x0076E997);  // 0076E992 call 0x0078AB20
    c.esp = c.esp + 0x30u;  // 0076E997 add esp, 0x30
loc_0076E99A:
    c.ecx = R32(c.esp + 0x2Cu);  // 0076E99A mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 0076E99E pop edi
    W32(c.fs_base, c.ecx);  // 0076E99F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0076E9A6 pop esi
    c.esp = c.esp + 0x30u;  // 0076E9A7 add esp, 0x30
    return Ret(c);  // 0076E9AA ret
}

// BroLvl_buchholz_Ev12FuelCarFires (00771290): calls ScrCall_ScrEnt_GetTarget, BroLvl_buchholz_GetEntArrayFirst, the script interface's GScr_ConnectPaths, the script interface's G_StartCodNote, the script interface's GScr_PlaySound ("fuel_car_exp"), the script interface's GScr_SetModel ("o_prp_fuelcar_d1"), the script interface's GScr_StopSound (2 times), Scr_Wait, BroLvl_buchholz_GetEntArrayFirst ("ev12_treefire_1"), the script interface's GScr_PlaySound ("fire_ruin_plume_md_f25"), the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_PlaySound ("fire_ruin_plume_md_f25"), BroLvl_buchholz_GetEntArrayFirst ("fire_ruin_plume_md_f25", "ev12_treefire_2"), the script interface's GScr_PlaySound, Scr_WaitTill, the script interface's GScr_PlaySound ("fuel_car_exp2"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, Scr_Wait, BroLvl_buchholz_GetEntArrayFirst ("fire_ruin_plume_md_f25", "ev12_treefire_3"), the script interface's GScr_PlaySound; threads of BroLvl_buchholz_TrainCars; in an SEH frame, its script strings released
void BroLvl_buchholz_Ev12FuelCarFires(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00771290 push 0xFFFFFFFF
    Push(c, 0x3687EFu);  // 00771292 push 0x3687EF
    c.eax = R32(c.fs_base);  // 00771297 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077129D push eax
    W32(c.fs_base, c.esp);  // 0077129E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 007712A5 sub esp, 0x38
    Push(c, c.ebx);  // 007712A8 push ebx
    Push(c, c.esi);  // 007712A9 push esi
    Push(c, c.edi);  // 007712AA push edi
    Push(c, c.ecx);  // 007712AB push ecx
    c.eax = c.esp;  // 007712AC mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 007712AE mov [esp+0x18], esp
    Push(c, c.eax);  // 007712B2 push eax
    c.ecx = c.esp + 0x5Cu;  // 007712B3 lea ecx, [esp+0x5C]
    CallAt(c, 0x00119E50, 0x007712BC);  // 007712B7 call 0x00119E50
    c.ecx = c.esp + 0x18u;  // 007712BC lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007712C0 push ecx
    CallAt(c, 0x00764E40, 0x007712C6);  // 007712C1 call 0x00764E40
    c.eax = R32(c.eax);  // 007712C6 mov eax, [eax]
    Push(c, c.eax);  // 007712C8 push eax
    CallAt(c, R32(0x922574u), 0x007712CF);  // 007712C9 call [0x00922574]
    c.edx = R32(c.esp + 0x64u);  // 007712CF mov edx, [esp+0x64]
    Push(c, 0x0u);  // 007712D3 push 0x00
    Push(c, 0xF95C2FCFu);  // 007712D5 push 0xF95C2FCF
    Push(c, c.edx);  // 007712DA push edx
    CallAt(c, R32(0x922A34u), 0x007712E1);  // 007712DB call [0x00922A34]
    c.esp = c.esp + 0x18u;  // 007712E1 add esp, 0x18
    Push(c, 0x820E84u);  // 007712E4 push 0x820E84
    c.ecx = c.esp + 0x10u;  // 007712E9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007712F2);  // 007712ED call 0x0011EB50
    c.edi = R32(c.esp + 0x54u);  // 007712F2 mov edi, [esp+0x54]
    Push(c, 0x0u);  // 007712F6 push 0x00
    Push(c, 0x0u);  // 007712F8 push 0x00
    Push(c, 0x0u);  // 007712FA push 0x00
    c.eax = c.esp + 0x18u;  // 007712FC lea eax, [esp+0x18]
    Push(c, c.eax);  // 00771300 push eax
    Push(c, c.edi);  // 00771301 push edi
    W32(c.esp + 0x60u, 0x0u);  // 00771302 mov dword ptr [esp+0x60], 0x00
    CallAt(c, R32(0x9221DCu), 0x00771310);  // 0077130A call [0x009221DC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00771310 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00771313 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00771316 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 0077131A mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x00771323);  // 0077131E call 0x0011D640
    Push(c, 0x820E24u);  // 00771323 push 0x820E24
    c.ecx = c.esp + 0x10u;  // 00771328 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00771331);  // 0077132C call 0x0011EB50
    Push(c, 0x0u);  // 00771331 push 0x00
    c.ecx = c.esp + 0x10u;  // 00771333 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00771337 push ecx
    Push(c, c.edi);  // 00771338 push edi
    W32(c.esp + 0x58u, 0x1u);  // 00771339 mov dword ptr [esp+0x58], 0x01
    CallAt(c, R32(0x922548u), 0x00771347);  // 00771341 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00771347 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0077134A lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 0077134E mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x00771357);  // 00771352 call 0x0011D640
    c.edx = R32(c.esp + 0x5Cu);  // 00771357 mov edx, [esp+0x5C]
    Push(c, c.edx);  // 0077135B push edx
    CallAt(c, R32(0x9221ECu), 0x00771362);  // 0077135C call [0x009221EC]
    c.eax = R32(c.esp + 0x64u);  // 00771362 mov eax, [esp+0x64]
    Push(c, c.eax);  // 00771366 push eax
    CallAt(c, R32(0x9221ECu), 0x0077136D);  // 00771367 call [0x009221EC]
    Push(c, 0x3F800000u);  // 0077136D push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00771377);  // 00771372 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00771377 add esp, 0x08
    c.ecx = c.esp;  // 0077137A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0077137C mov [esp+0x18], esp
    Push(c, 0x820E74u);  // 00771380 push 0x820E74
    CallAt(c, 0x0011EB50, 0x0077138A);  // 00771385 call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 0077138A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0077138E push ecx
    CallAt(c, 0x00764E40, 0x00771394);  // 0077138F call 0x00764E40
    c.esp = c.esp + 0x8u;  // 00771394 add esp, 0x08
    Push(c, 0x801F90u);  // 00771397 push 0x801F90
    c.ecx = c.esp + 0x10u;  // 0077139C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007713A5);  // 007713A0 call 0x0011EB50
    c.ebx = R32(c.esp + 0x14u);  // 007713A5 mov ebx, [esp+0x14]
    Push(c, 0x0u);  // 007713A9 push 0x00
    Push(c, 0x0u);  // 007713AB push 0x00
    Push(c, 0x0u);  // 007713AD push 0x00
    c.edx = c.esp + 0x18u;  // 007713AF lea edx, [esp+0x18]
    W32(c.esp + 0x58u, 0x2u);  // 007713B3 mov dword ptr [esp+0x58], 0x02
    Push(c, c.edx);  // 007713BB push edx
    Push(c, c.ebx);  // 007713BC push ebx
    CallAt(c, R32(0x9221DCu), 0x007713C3);  // 007713BD call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007713C3 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 007713C6 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 007713CA mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x007713D3);  // 007713CE call 0x0011D640
    Push(c, 0x83AB88u);  // 007713D3 push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 007713D8 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007713E1);  // 007713DC call 0x0011EB50
    c.eax = c.esp + 0x38u;  // 007713E1 lea eax, [esp+0x38]
    Push(c, c.ebx);  // 007713E5 push ebx
    Push(c, c.eax);  // 007713E6 push eax
    W32(c.esp + 0x54u, 0x3u);  // 007713E7 mov dword ptr [esp+0x54], 0x03
    CallAt(c, R32(0x922B20u), 0x007713F5);  // 007713EF call [0x00922B20]
    c.ecx = R32(c.eax);  // 007713F5 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 007713F7 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 007713FA mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 007713FD mov [esp+0x28], ecx
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 00771401 movss xmm2, dword ptr [esp+0x28]
    W32(c.esp + 0x2Cu, c.edx);  // 00771407 mov [esp+0x2C], edx
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0077140B movss xmm1, dword ptr [esp+0x2C]
    Push(c, 0x0u);  // 00771411 push 0x00
    c.ecx = c.esp + 0x38u;  // 00771413 lea ecx, [esp+0x38]
    W32(c.esp + 0x34u, c.eax);  // 00771417 mov [esp+0x34], eax
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0077141B movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB90u);  // 00771421 subss xmm0, [0x0083EB90]
    Push(c, c.ecx);  // 00771429 push ecx
    c.edx = c.esp + 0x1Cu;  // 0077142A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0077142E push edx
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 0077142F movss [esp+0x40], xmm2
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00771435 movss [esp+0x44], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0077143B movss [esp+0x48], xmm0
    CallAt(c, R32(0x9222F0u), 0x00771447);  // 00771441 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00771447 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0077144A lea ecx, [esp+0x0C]
    c.ebx = c.eax;  // 0077144E mov ebx, eax
    W32(c.esp + 0x4Cu, c.esi);  // 00771450 mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x00771459);  // 00771454 call 0x0011D640
    Push(c, 0x801F90u);  // 00771459 push 0x801F90
    c.ecx = c.esp + 0x10u;  // 0077145E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00771467);  // 00771462 call 0x0011EB50
    Push(c, 0x0u);  // 00771467 push 0x00
    Push(c, 0x0u);  // 00771469 push 0x00
    Push(c, 0x0u);  // 0077146B push 0x00
    c.eax = c.esp + 0x18u;  // 0077146D lea eax, [esp+0x18]
    Push(c, c.eax);  // 00771471 push eax
    Push(c, c.ebx);  // 00771472 push ebx
    W32(c.esp + 0x60u, 0x4u);  // 00771473 mov dword ptr [esp+0x60], 0x04
    CallAt(c, R32(0x9221DCu), 0x00771481);  // 0077147B call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00771481 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00771484 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 00771488 mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x00771491);  // 0077148C call 0x0011D640
    Push(c, 0x801F90u);  // 00771491 push 0x801F90
    c.ecx = c.esp + 0x10u;  // 00771496 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0077149F);  // 0077149A call 0x0011EB50
    Push(c, c.ecx);  // 0077149F push ecx
    c.ecx = c.esp;  // 007714A0 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007714A2 mov [esp+0x18], esp
    Push(c, 0x820E64u);  // 007714A6 push 0x820E64
    W32(c.esp + 0x54u, 0x5u);  // 007714AB mov dword ptr [esp+0x54], 0x05
    CallAt(c, 0x0011EB50, 0x007714B8);  // 007714B3 call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 007714B8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007714BC push ecx
    CallAt(c, 0x00764E40, 0x007714C2);  // 007714BD call 0x00764E40
    c.eax = R32(c.eax);  // 007714C2 mov eax, [eax]
    Push(c, 0x0u);  // 007714C4 push 0x00
    Push(c, 0x0u);  // 007714C6 push 0x00
    Push(c, 0x0u);  // 007714C8 push 0x00
    c.edx = c.esp + 0x20u;  // 007714CA lea edx, [esp+0x20]
    Push(c, c.edx);  // 007714CE push edx
    Push(c, c.eax);  // 007714CF push eax
    CallAt(c, R32(0x9221DCu), 0x007714D6);  // 007714D0 call [0x009221DC]
    c.esp = c.esp + 0x1Cu;  // 007714D6 add esp, 0x1C
    c.ecx = c.esp + 0xCu;  // 007714D9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 007714DD mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x007714E6);  // 007714E1 call 0x0011D640
    c.eax = R32(0x922078u);  // 007714E6 mov eax, [0x00922078]
    if (c.eax != 0) {  // 007714ED jz 0x007714F4
        c.ecx = c.eax + 0x4u;  // 007714EF lea ecx, [eax+0x04]
        goto loc_007714F6;  // 007714F2 jmp 0x007714F6
    }
    c.ecx = 0u;  // 007714F4 xor ecx, ecx
loc_007714F6:
    c.eax = 0xF95C2FCFu;  // 007714F6 mov eax, 0xF95C2FCF
    Push(c, c.eax);  // 007714FB push eax
    Push(c, c.ecx);  // 007714FC push ecx
    c.ecx = R32(c.ecx);  // 007714FD mov ecx, [ecx]
    c.eax = c.esp;  // 007714FF mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00771501 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00771505 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0077150C);  // 00771507 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0077150C add esp, 0x08
    Push(c, 0x820E54u);  // 0077150F push 0x820E54
    c.ecx = c.esp + 0x10u;  // 00771514 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0077151D);  // 00771518 call 0x0011EB50
    Push(c, 0x0u);  // 0077151D push 0x00
    Push(c, 0x0u);  // 0077151F push 0x00
    Push(c, 0x0u);  // 00771521 push 0x00
    c.edx = c.esp + 0x18u;  // 00771523 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00771527 push edx
    Push(c, c.edi);  // 00771528 push edi
    W32(c.esp + 0x60u, 0x6u);  // 00771529 mov dword ptr [esp+0x60], 0x06
    CallAt(c, R32(0x9221DCu), 0x00771537);  // 00771531 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00771537 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0077153A lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.esi);  // 0077153E mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x00771547);  // 00771542 call 0x0011D640
    c.eax = R32(0x922078u);  // 00771547 mov eax, [0x00922078]
    if (c.eax != 0) {  // 0077154E jz 0x00771557
        c.eax = c.eax + 0x4u;  // 00771550 add eax, 0x04
        c.ecx = c.eax;  // 00771553 mov ecx, eax
        goto loc_0077155B;  // 00771555 jmp 0x0077155B
    }
    c.eax = 0u;  // 00771557 xor eax, eax
    c.ecx = 0u;  // 00771559 xor ecx, ecx
loc_0077155B:
    c.edi = R32(c.eax);  // 0077155B mov edi, [eax]
    c.ebx = R32(c.ecx);  // 0077155D mov ebx, [ecx]
    Push(c, 0xCu);  // 0077155F push 0x0C
    CallAt(c, R32(0x922928u), 0x00771567);  // 00771561 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00771567 add esp, 0x04
    if (c.eax != 0) {  // 0077156C jz 0x00771580
        W32(c.eax, 0x7F5BA0u);  // 0077156E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x770900u);  // 00771574 mov dword ptr [eax+0x04], 0x770900
        W32(c.eax + 0x8u, c.edi);  // 0077157B mov [eax+0x08], edi
        goto loc_00771582;  // 0077157E jmp 0x00771582
    }
    c.eax = 0u;  // 00771580 xor eax, eax
loc_00771582:
    Push(c, c.eax);  // 00771582 push eax
    Push(c, 0x281EA37Bu);  // 00771583 push 0x281EA37B
    Push(c, c.ebx);  // 00771588 push ebx
    Push(c, c.edi);  // 00771589 push edi
    Push(c, 0x0u);  // 0077158A push 0x00
    Push(c, 0x0u);  // 0077158C push 0x00
    Push(c, 0x0u);  // 0077158E push 0x00
    CallAt(c, R32(0x922170u), 0x00771596);  // 00771590 call [0x00922170]
    Push(c, 0x3F800000u);  // 00771596 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x007715A0);  // 0077159B call 0x0011E4F0
    c.esp = c.esp + 0x20u;  // 007715A0 add esp, 0x20
    Push(c, 0x801F90u);  // 007715A3 push 0x801F90
    c.ecx = c.esp + 0x14u;  // 007715A8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007715B1);  // 007715AC call 0x0011EB50
    Push(c, c.ecx);  // 007715B1 push ecx
    c.ecx = c.esp;  // 007715B2 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007715B4 mov [esp+0x1C], esp
    Push(c, 0x820E44u);  // 007715B8 push 0x820E44
    W32(c.esp + 0x54u, 0x7u);  // 007715BD mov dword ptr [esp+0x54], 0x07
    CallAt(c, 0x0011EB50, 0x007715CA);  // 007715C5 call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 007715CA lea eax, [esp+0x20]
    Push(c, c.eax);  // 007715CE push eax
    CallAt(c, 0x00764E40, 0x007715D4);  // 007715CF call 0x00764E40
    c.eax = R32(c.eax);  // 007715D4 mov eax, [eax]
    Push(c, 0x0u);  // 007715D6 push 0x00
    Push(c, 0x0u);  // 007715D8 push 0x00
    Push(c, 0x0u);  // 007715DA push 0x00
    c.ecx = c.esp + 0x24u;  // 007715DC lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 007715E0 push ecx
    Push(c, c.eax);  // 007715E1 push eax
    CallAt(c, R32(0x9221DCu), 0x007715E8);  // 007715E2 call [0x009221DC]
    c.esp = c.esp + 0x1Cu;  // 007715E8 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 007715EB lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, c.esi);  // 007715EF mov [esp+0x4C], esi
    CallAt(c, 0x0011D640, 0x007715F8);  // 007715F3 call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 007715F8 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 007715FC pop edi
    c.esi = Pop(c);  // 007715FD pop esi
    W32(c.fs_base, c.ecx);  // 007715FE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00771605 pop ebx
    c.esp = c.esp + 0x44u;  // 00771606 add esp, 0x44
    return Ret(c);  // 00771609 ret
}

// Bro_buchholz_event3__House2_Trigger (00780550): calls Scr_HashName ("buchholz_event3::House2_Trigger"), the script interface's GScr_GetEntVar, BroLvl_buchholz_GetEntArrayFirst ("ev3_followtank_path_left"), Mission_Call158AA0_Level, DynArray_Resize (2 times), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, the script interface's ScrActor_SetFloat_d4, the script interface's Scr_QueueNotify, Scr_HashScriptString ("ev3_house2_guys"), BroLvl_buchholz_HashMapFindOrInsertB, Scr_HashScriptString ("ev3_house2_guys"), BroLvl_buchholz_HashMapFindOrInsertB, BroLvl_buchholz_SpawnPathFollowersCall_1 ("ev3_house2_guys"), DynArray_Resize, the script interface's ScrActor_SetFloat_7e4, DynArray_Resize, the script interface's ScrSentient_SetFloat_18, Scr_Free (notify hashes 0xFFFFFFFF, 0xE2A210CF, 0xCE651527, 0x47C35000, 0x41A00000); threads of BroLvl_buchholz_Ev3House2Guys; in an SEH frame, its script strings released
void Bro_buchholz_event3__House2_Trigger(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00780550 push 0xFFFFFFFF
    Push(c, 0x368FFFu);  // 00780552 push 0x368FFF
    c.eax = R32(c.fs_base);  // 00780557 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078055D push eax
    W32(c.fs_base, c.esp);  // 0078055E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00780565 sub esp, 0x1C
    Push(c, c.ebx);  // 00780568 push ebx
    Push(c, c.ebp);  // 00780569 push ebp
    Push(c, c.esi);  // 0078056A push esi
    Push(c, c.edi);  // 0078056B push edi
    c.eax = c.esp + 0x10u;  // 0078056C lea eax, [esp+0x10]
    Push(c, 0x821914u);  // 00780570 push 0x821914
    Push(c, c.eax);  // 00780575 push eax
    CallAt(c, 0x0011D890, 0x0078057B);  // 00780576 call 0x0011D890
    c.eax = R32(c.eax);  // 0078057B mov eax, [eax]
    c.ecx = R32(c.esp + 0x44u);  // 0078057D mov ecx, [esp+0x44]
    Push(c, c.eax);  // 00780581 push eax
    Push(c, 0xE2A210CFu);  // 00780582 push 0xE2A210CF
    Push(c, c.ecx);  // 00780587 push ecx
    CallAt(c, R32(0x9221C0u), 0x0078058E);  // 00780588 call [0x009221C0]
    c.esp = c.esp + 0x10u;  // 0078058E add esp, 0x10
    c.ecx = c.esp;  // 00780591 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00780593 mov [esp+0x14], esp
    Push(c, 0x820C40u);  // 00780597 push 0x820C40
    CallAt(c, 0x0011EB50, 0x007805A1);  // 0078059C call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 007805A1 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007805A5 push edx
    CallAt(c, 0x00764E40, 0x007805AB);  // 007805A6 call 0x00764E40
    c.ecx = R32(0x922078u);  // 007805AB mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x870u);  // 007805B1 mov edx, [ecx+0x870]
    c.esp = c.esp + 0x4u;  // 007805B7 add esp, 0x04
    c.eax = c.esp;  // 007805BA mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007805BC mov [esp+0x1C], esp
    Push(c, c.ecx);  // 007805C0 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 007805C1 mov ecx, [esp+0x18]
    W32(c.eax, c.edx);  // 007805C5 mov [eax], edx
    c.eax = c.esp;  // 007805C7 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 007805C9 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 007805CD mov [eax], ecx
    CallAt(c, 0x0015AA50, 0x007805D4);  // 007805CF call 0x0015AA50
    c.eax = R32(0x922078u);  // 007805D4 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 007805D9 mov ecx, [eax+0x924]
    c.edx = 0u;  // 007805DF xor edx, edx
    c.esp = c.esp + 0x8u;  // 007805E1 add esp, 0x08
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 007805E6 setnle dl
    c.ecx = c.edx;  // 007805E9 mov ecx, edx
    if (c.ecx == 0) goto loc_00780704;  // 007805ED jz 0x00780704
    c.ebx = 0u;  // 007805F3 xor ebx, ebx
    c.esi = 0x1u;  // 007805F5 mov esi, 0x01
    c.ebx = c.ebx;  // 007805FA lea ebx, [ebx]
loc_00780600:
    c.edi = c.eax + 0x91Cu;  // 00780600 lea edi, [eax+0x91C]
    c.eax = R32(c.edi + 0x8u);  // 00780606 mov eax, [edi+0x08]
    c.ebp = c.esi - 0x1u;  // 00780609 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 0078060E jb 0x0078061C
        c.eax = c.esi + 0x3u;  // 00780610 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00780613 push eax
        Push(c, c.esi);  // 00780614 push esi
        c.ecx = c.edi;  // 00780615 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0078061C);  // 00780617 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0078061C mov eax, [edi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0078061E mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00780621 add eax, ebx
    Push(c, c.ecx);  // 00780623 push ecx
    CallAt(c, R32(0x922214u), 0x0078062A);  // 00780624 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0078062A add esp, 0x04
    if (c.eax != 0) {  // 0078062F jz 0x007806E1
        c.edi = R32(0x922078u);  // 00780635 mov edi, [0x00922078]
        c.eax = R32(c.edi + 0x924u);  // 0078063B mov eax, [edi+0x924]
        c.edi = c.edi + 0x91Cu;  // 00780641 add edi, 0x91C
        if (c.ebp >= c.eax) {  // 00780649 jb 0x00780657
            c.edx = c.esi + 0x3u;  // 0078064B lea edx, [esi+0x03]
            Push(c, c.edx);  // 0078064E push edx
            Push(c, c.esi);  // 0078064F push esi
            c.ecx = c.edi;  // 00780650 mov ecx, edi
            CallAt(c, 0x00015A90, 0x00780657);  // 00780652 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 00780657 mov eax, [edi]
        c.eax = c.eax + c.ebx;  // 00780659 add eax, ebx
        c.eax = R32(c.eax);  // 0078065B mov eax, [eax]
        Push(c, c.eax);  // 0078065D push eax
        CallAt(c, 0x0011DB20, 0x00780663);  // 0078065E call 0x0011DB20
        c.edi = c.eax;  // 00780663 mov edi, eax
        c.esp = c.esp + 0x4u;  // 00780665 add esp, 0x04
        if (c.edi == 0) {  // 0078066A jnz 0x00780671
            c.edi = 0x922E94u;  // 0078066C mov edi, 0x922E94
        }
        Push(c, 0xD83409u);  // 00780671 push 0xD83409
        c.ecx = c.edi;  // 00780676 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x0078067D);  // 00780678 call 0x0011DB70
        if (c.eax == 0) {  // 0078067F jnz 0x007806A0
            LoadSS(c, 0, R32(0x922EACu));  // 00780681 movss xmm0, dword ptr [0x00922EAC]
            W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00780689 movss [esp+0x10], xmm0
            c.eax = R32(c.esp + 0x10u);  // 0078068F mov eax, [esp+0x10]
            Push(c, c.eax);  // 00780693 push eax
            Push(c, 0xD83409u);  // 00780694 push 0xD83409
            c.ecx = c.edi;  // 00780699 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x007806A0);  // 0078069B call 0x0011EA10
        }
        c.edi = R32(0x922078u);  // 007806A0 mov edi, [0x00922078]
        LoadSS(c, 0, R32(c.eax));  // 007806A6 movss xmm0, dword ptr [eax]
        c.eax = R32(c.edi + 0x924u);  // 007806AA mov eax, [edi+0x924]
        c.edi = c.edi + 0x91Cu;  // 007806B0 add edi, 0x91C
        ua = c.ebp; ub = c.eax;
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 007806B8 movss [esp+0x14], xmm0
        if (ua >= ub) {  // 007806BE jb 0x007806CC
            c.ecx = c.esi + 0x3u;  // 007806C0 lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 007806C3 push ecx
            Push(c, c.esi);  // 007806C4 push esi
            c.ecx = c.edi;  // 007806C5 mov ecx, edi
            CallAt(c, 0x00015A90, 0x007806CC);  // 007806C7 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 007806CC mov eax, [edi]
        c.edx = R32(c.esp + 0x14u);  // 007806CE mov edx, [esp+0x14]
        c.eax = c.eax + c.ebx;  // 007806D2 add eax, ebx
        c.eax = R32(c.eax);  // 007806D4 mov eax, [eax]
        Push(c, c.edx);  // 007806D6 push edx
        Push(c, c.eax);  // 007806D7 push eax
        CallAt(c, R32(0x922C5Cu), 0x007806DE);  // 007806D8 call [0x00922C5C]
        c.esp = c.esp + 0x8u;  // 007806DE add esp, 0x08
    }
    c.eax = R32(0x922078u);  // 007806E1 mov eax, [0x00922078]
    c.edi = R32(c.eax + 0x924u);  // 007806E6 mov edi, [eax+0x924]
    c.esi = c.esi + 1u;  // 007806EC inc esi
    c.edx = 0u;  // 007806ED xor edx, edx
    c.ecx = c.esi - 0x1u;  // 007806EF lea ecx, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 007806F2 add ebx, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.edi)) ? 1u : 0u);  // 007806F7 setl dl
    c.ecx = c.edx;  // 007806FA mov ecx, edx
    if (c.ecx != 0) goto loc_00780600;  // 007806FE jnz 0x00780600
loc_00780704:
    c.eax = R32(c.eax + 0x4u);  // 00780704 mov eax, [eax+0x04]
    Push(c, 0xCE651527u);  // 00780707 push 0xCE651527
    Push(c, c.eax);  // 0078070C push eax
    CallAt(c, R32(0x9221A4u), 0x00780713);  // 0078070D call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00780713 add esp, 0x08
    Push(c, 0x820C5Cu);  // 00780716 push 0x820C5C
    c.ecx = c.esp + 0x14u;  // 0078071B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00780724);  // 0078071F call 0x0011EB50
    c.esi = 0xA5CEA129u;  // 00780724 mov esi, 0xA5CEA129
    c.eax = c.esp + 0x10u;  // 00780729 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0078072D push eax
    c.ecx = c.esp + 0x1Cu;  // 0078072E lea ecx, [esp+0x1C]
    c.edi = 0u;  // 00780732 xor edi, edi
    Push(c, c.ecx);  // 00780734 push ecx
    W32(c.esp + 0x3Cu, c.edi);  // 00780735 mov [esp+0x3C], edi
    CallAt(c, 0x0011D8B0, 0x0078073E);  // 00780739 call 0x0011D8B0
    c.edx = R32(c.eax);  // 0078073E mov edx, [eax]
    Push(c, 0x76C4D0u);  // 00780740 push 0x76C4D0
    Push(c, c.esi);  // 00780745 push esi
    Push(c, c.edx);  // 00780746 push edx
    CallAt(c, 0x0077ADA0, 0x0078074C);  // 00780747 call 0x0077ADA0
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0078074C or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0078074F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00780752 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.ebp);  // 00780756 mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x0078075F);  // 0078075A call 0x0011D640
    Push(c, 0x820C5Cu);  // 0078075F push 0x820C5C
    c.ecx = c.esp + 0x18u;  // 00780764 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0078076D);  // 00780768 call 0x0011EB50
    c.esi = 0xB9E1265Cu;  // 0078076D mov esi, 0xB9E1265C
    c.eax = c.esp + 0x14u;  // 00780772 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00780776 push eax
    c.ecx = c.esp + 0x20u;  // 00780777 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0078077B push ecx
    W32(c.esp + 0x3Cu, 0x1u);  // 0078077C mov dword ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D8B0, 0x00780789);  // 00780784 call 0x0011D8B0
    c.edx = R32(c.eax);  // 00780789 mov edx, [eax]
    Push(c, 0x77E6F0u);  // 0078078B push 0x77E6F0
    Push(c, c.esi);  // 00780790 push esi
    Push(c, c.edx);  // 00780791 push edx
    CallAt(c, 0x0077ADA0, 0x00780797);  // 00780792 call 0x0077ADA0
    c.esp = c.esp + 0x14u;  // 00780797 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0078079A lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.ebp);  // 0078079E mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x007807A7);  // 007807A2 call 0x0011D640
    Push(c, c.ecx);  // 007807A7 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 007807A8 mov [esp+0x1C], esp
    c.eax = c.esp;  // 007807AC mov eax, esp
    Push(c, c.ecx);  // 007807AE push ecx
    c.ecx = c.esp;  // 007807AF mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 007807B1 mov [esp+0x20], esp
    Push(c, 0x820C5Cu);  // 007807B5 push 0x820C5C
    W32(c.eax, 0x20u);  // 007807BA mov dword ptr [eax], 0x20
    CallAt(c, 0x0011EB50, 0x007807C5);  // 007807C0 call 0x0011EB50
    c.eax = c.esp + 0x28u;  // 007807C5 lea eax, [esp+0x28]
    Push(c, c.eax);  // 007807C9 push eax
    CallAt(c, 0x0077F700, 0x007807CF);  // 007807CA call 0x0077F700
    c.esp = c.esp + 0xCu;  // 007807CF add esp, 0x0C
    c.eax = R32(c.esp + 0x28u);  // 007807D2 mov eax, [esp+0x28]
    c.ecx = 0u;  // 007807D6 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 007807DA setnle cl
    W32(c.esp + 0x34u, 0x2u);  // 007807DD mov dword ptr [esp+0x34], 0x02
    if (c.ecx == c.edi) goto loc_0078087A;  // 007807E7 jz 0x0078087A
    c.esi = 0x1u;  // 007807ED mov esi, 0x01
loc_007807F2:
    c.ebx = c.esi - 0x1u;  // 007807F2 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 007807F7 jnb 0x00780802
        c.ecx = R32(c.esp + 0x20u);  // 007807F9 mov ecx, [esp+0x20]
        c.eax = c.edi + c.ecx * 1;  // 007807FD lea eax, [edi+ecx*1]
        goto loc_00780816;  // 00780800 jmp 0x00780816
    }
    c.edx = c.esi + 0x3u;  // 00780802 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00780805 push edx
    Push(c, c.esi);  // 00780806 push esi
    c.ecx = c.esp + 0x28u;  // 00780807 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00780810);  // 0078080B call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 00780810 mov eax, [esp+0x20]
    c.eax = c.eax + c.edi;  // 00780814 add eax, edi
loc_00780816:
    c.ecx = R32(c.eax);  // 00780816 mov ecx, [eax]
    Push(c, 0x47C35000u);  // 00780818 push 0x47C35000
    Push(c, c.ecx);  // 0078081D push ecx
    CallAt(c, R32(0x922D0Cu), 0x00780824);  // 0078081E call [0x00922D0C]
    c.eax = R32(c.esp + 0x30u);  // 00780824 mov eax, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 00780828 add esp, 0x08
    if (c.ebx < c.eax) {  // 0078082D jnb 0x00780838
        c.edx = R32(c.esp + 0x20u);  // 0078082F mov edx, [esp+0x20]
        c.eax = c.edi + c.edx * 1;  // 00780833 lea eax, [edi+edx*1]
        goto loc_0078084D;  // 00780836 jmp 0x0078084D
    }
    c.eax = c.esi + 0x3u;  // 00780838 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0078083B push eax
    Push(c, c.esi);  // 0078083C push esi
    c.ecx = c.esp + 0x28u;  // 0078083D lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00780846);  // 00780841 call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 00780846 mov ecx, [esp+0x20]
    c.eax = c.edi + c.ecx * 1;  // 0078084A lea eax, [edi+ecx*1]
loc_0078084D:
    c.edx = R32(c.eax);  // 0078084D mov edx, [eax]
    Push(c, 0x41A00000u);  // 0078084F push 0x41A00000
    Push(c, c.edx);  // 00780854 push edx
    CallAt(c, R32(0x922DF4u), 0x0078085B);  // 00780855 call [0x00922DF4]
    c.eax = R32(c.esp + 0x30u);  // 0078085B mov eax, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 0078085F add esp, 0x08
    c.esi = c.esi + 1u;  // 00780862 inc esi
    c.edx = 0u;  // 00780863 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 00780865 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00780868 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0078086D setl dl
    c.ecx = c.edx;  // 00780870 mov ecx, edx
    if (c.ecx != 0) goto loc_007807F2;  // 00780874 jnz 0x007807F2
loc_0078087A:
    c.eax = R32(c.esp + 0x20u);  // 0078087A mov eax, [esp+0x20]
    ua = c.eax;
    W32(c.esp + 0x34u, c.ebp);  // 00780880 mov [esp+0x34], ebp
    if (ua != 0) {  // 00780884 jz 0x0078088F
        Push(c, c.eax);  // 00780886 push eax
        CallAt(c, 0x002F5E10, 0x0078088C);  // 00780887 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0078088C add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 0078088F mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 00780893 pop edi
    c.esi = Pop(c);  // 00780894 pop esi
    c.ebp = Pop(c);  // 00780895 pop ebp
    W32(c.fs_base, c.ecx);  // 00780896 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0078089D pop ebx
    c.esp = c.esp + 0x28u;  // 0078089E add esp, 0x28
    return Ret(c);  // 007808A1 ret
}

// BroLvl_buchholz_Barnes359PlayerAhead (00787070): calls the script interface's GScr_GetVehicleNode ("targetname", "barnes359"), BroLvl_buchholz_SpawnSherman, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Vehicle_StartPath, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_DynArray_Resize_StartThread_ent_vec_vec_f_TROINA, the script interface's GScr_FindZone ("buchholz_zone05"), Scr_WaitOnObject, BroLvl_buchholz_GetEntArrayFirst ("ev4_trigger_player_ahead"), the script interface's GScr_Delete, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_SentientsInArray, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x40 of an object it holds (the level object for a notify); threads of BroLvl_buchholz_Ev4FinalTriggers; in an SEH frame, its script strings released
void BroLvl_buchholz_Barnes359PlayerAhead(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00787070 push 0xFFFFFFFF
    Push(c, 0x36945Bu);  // 00787072 push 0x36945B
    c.eax = R32(c.fs_base);  // 00787077 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078707D push eax
    W32(c.fs_base, c.esp);  // 0078707E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00787085 sub esp, 0x20
    Push(c, c.ebx);  // 00787088 push ebx
    Push(c, c.esi);  // 00787089 push esi
    Push(c, 0x82DDA8u);  // 0078708A push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0078708F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00787098);  // 00787093 call 0x0011EB50
    c.ebx = 0u;  // 00787098 xor ebx, ebx
    Push(c, 0x821F80u);  // 0078709A push 0x821F80
    c.ecx = c.esp + 0xCu;  // 0078709F lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.ebx);  // 007870A3 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x007870AC);  // 007870A7 call 0x0011EB50
    Push(c, c.ebx);  // 007870AC push ebx
    Push(c, c.ebx);  // 007870AD push ebx
    c.eax = c.esp + 0x14u;  // 007870AE lea eax, [esp+0x14]
    Push(c, c.eax);  // 007870B2 push eax
    c.ecx = c.esp + 0x14u;  // 007870B3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 007870B7 push ecx
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 007870B8 mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9221D0u), 0x007870C3);  // 007870BD call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 007870C3 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 007870C6 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 007870CA mov esi, eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 007870CC mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x007870D5);  // 007870D0 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 007870D5 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 007870D9 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007870E6);  // 007870E1 call 0x0011D640
    c.eax = R32(0x922078u);  // 007870E6 mov eax, [0x00922078]
    if (c.eax != c.ebx) {  // 007870ED jz 0x007870F4
        c.ecx = c.eax + 0x4u;  // 007870EF lea ecx, [eax+0x04]
        goto loc_007870F6;  // 007870F2 jmp 0x007870F6
    }
    c.ecx = 0u;  // 007870F4 xor ecx, ecx
loc_007870F6:
    Push(c, c.ecx);  // 007870F6 push ecx
    c.eax = c.esp;  // 007870F7 mov eax, esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 007870F9 mov byte ptr [eax], bl
    c.edx = R32(c.ecx);  // 007870FB mov edx, [ecx]
    W32(c.esp + 0x10u, c.esp);  // 007870FD mov [esp+0x10], esp
    c.eax = c.eax | 0xFFFFFFFFu;  // 00787101 or eax, 0xFFFFFFFF
    Push(c, c.esi);  // 00787104 push esi
    Push(c, c.eax);  // 00787105 push eax
    Push(c, c.ecx);  // 00787106 push ecx
    c.eax = c.esp;  // 00787107 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00787109 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0078710D mov [eax], edx
    CallAt(c, 0x00785C20, 0x00787114);  // 0078710F call 0x00785C20
    c.eax = R32(0x922078u);  // 00787114 mov eax, [0x00922078]
    c.esp = c.esp + 0x10u;  // 00787119 add esp, 0x10
    if (c.eax != c.ebx) {  // 0078711E jz 0x00787125
        c.ecx = c.eax + 0x4u;  // 00787120 lea ecx, [eax+0x04]
        goto loc_00787127;  // 00787123 jmp 0x00787127
    }
    c.ecx = 0u;  // 00787125 xor ecx, ecx
loc_00787127:
    c.eax = 0x4E286D9u;  // 00787127 mov eax, 0x4E286D9
    Push(c, c.eax);  // 0078712C push eax
    Push(c, c.ecx);  // 0078712D push ecx
    c.ecx = R32(c.ecx);  // 0078712E mov ecx, [ecx]
    c.eax = c.esp;  // 00787130 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00787132 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00787136 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0078713D);  // 00787138 call 0x0011E570
    c.edx = R32(0x922078u);  // 0078713D mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x878u);  // 00787143 mov eax, [edx+0x878]
    Push(c, c.eax);  // 00787149 push eax
    CallAt(c, 0x0011DB20, 0x0078714F);  // 0078714A call 0x0011DB20
    c.esi = c.eax;  // 0078714F mov esi, eax
    c.esp = c.esp + 0xCu;  // 00787151 add esp, 0x0C
    if (c.esi == c.ebx) {  // 00787156 jnz 0x0078715D
        c.esi = 0x922E94u;  // 00787158 mov esi, 0x922E94
    }
    Push(c, 0xAA24D8BAu);  // 0078715D push 0xAA24D8BA
    c.ecx = c.esi;  // 00787162 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00787169);  // 00787164 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0078716B jnz 0x0078717F
        c.eax = R32(0x922EC0u);  // 0078716D mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00787172 push eax
        Push(c, 0xAA24D8BAu);  // 00787173 push 0xAA24D8BA
        c.ecx = c.esi;  // 00787178 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0078717F);  // 0078717A call 0x0011EA10
    }
    W32(c.eax, 0x5u);  // 0078717F mov dword ptr [eax], 0x05
    c.eax = R32(0x922078u);  // 00787185 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x878u);  // 0078718A mov eax, [eax+0x878]
    Push(c, c.eax);  // 00787190 push eax
    CallAt(c, R32(0x922880u), 0x00787197);  // 00787191 call [0x00922880]
    c.ecx = R32(0x922078u);  // 00787197 mov ecx, [0x00922078]
    c.esi = R32(c.ecx + 0x878u);  // 0078719D mov esi, [ecx+0x878]
    Push(c, 0x10u);  // 007871A3 push 0x10
    CallAt(c, R32(0x922928u), 0x007871AB);  // 007871A5 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 007871AB add esp, 0x08
    if (c.eax != c.ebx) {  // 007871B0 jz 0x007871CB
        W32(c.eax, 0x7F4B00u);  // 007871B2 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x77CD50u);  // 007871B8 mov dword ptr [eax+0x04], 0x77CD50
        W32(c.eax + 0x8u, c.esi);  // 007871BF mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xCD170A70u);  // 007871C2 mov dword ptr [eax+0x0C], 0xCD170A70
        goto loc_007871CD;  // 007871C9 jmp 0x007871CD
    }
    c.eax = 0u;  // 007871CB xor eax, eax
loc_007871CD:
    Push(c, c.ebx);  // 007871CD push ebx
    Push(c, c.eax);  // 007871CE push eax
    Push(c, c.esi);  // 007871CF push esi
    Push(c, c.ebx);  // 007871D0 push ebx
    Push(c, c.ebx);  // 007871D1 push ebx
    Push(c, c.ebx);  // 007871D2 push ebx
    CallAt(c, R32(0x92216Cu), 0x007871D9);  // 007871D3 call [0x0092216C]
    LoadSS(c, 0, R32(0x821FB0u));  // 007871D9 movss xmm0, dword ptr [0x00821FB0]
    c.eax = R32(0x922078u);  // 007871E1 mov eax, [0x00922078]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 007871E6 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F7C00u));  // 007871EC movss xmm0, dword ptr [0x007F7C00]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 007871F4 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83ECD8u));  // 007871FA movss xmm0, dword ptr [0x0083ECD8]
    c.esp = c.esp + 0x18u;  // 00787202 add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00787207 movss [esp+0x24], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0078720D movss [esp+0x10], xmm0
    c.xmm[0] = X86Xmm{};  // 00787213 xorps xmm0, xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00787216 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0078721C movss [esp+0x18], xmm0
    if (ua != ub) {  // 00787222 jz 0x00787229
        c.ecx = c.eax + 0x4u;  // 00787224 lea ecx, [eax+0x04]
        goto loc_0078722B;  // 00787227 jmp 0x0078722B
    }
    c.ecx = 0u;  // 00787229 xor ecx, ecx
loc_0078722B:
    c.esp = c.esp - 0xCu;  // 0078722B sub esp, 0x0C
    c.eax = c.esp;  // 0078722E mov eax, esp
    W32(c.eax, c.ebx);  // 00787230 mov [eax], ebx
    W32(c.eax + 0x4u, c.ebx);  // 00787232 mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebx);  // 00787235 mov [eax+0x08], ebx
    c.edx = 0u;  // 00787238 xor edx, edx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0078723A mov dl, byte ptr [0x00922ED0]
    W32(c.esp + 0x18u, c.esp);  // 00787240 mov [esp+0x18], esp
    Push(c, c.edx);  // 00787244 push edx
    c.edx = R32(c.esp + 0x20u);  // 00787245 mov edx, [esp+0x20]
    c.esp = c.esp - 0xCu;  // 00787249 sub esp, 0x0C
    c.eax = c.esp;  // 0078724C mov eax, esp
    W32(c.eax, c.edx);  // 0078724E mov [eax], edx
    c.edx = R32(c.esp + 0x30u);  // 00787250 mov edx, [esp+0x30]
    W32(c.eax + 0x4u, c.edx);  // 00787254 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x34u);  // 00787257 mov edx, [esp+0x34]
    W32(c.eax + 0x8u, c.edx);  // 0078725B mov [eax+0x08], edx
    c.edx = R32(c.esp + 0x38u);  // 0078725E mov edx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 00787262 sub esp, 0x0C
    c.eax = c.esp;  // 00787265 mov eax, esp
    W32(c.eax, c.edx);  // 00787267 mov [eax], edx
    c.edx = R32(c.esp + 0x48u);  // 00787269 mov edx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 0078726D mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x4Cu);  // 00787270 mov edx, [esp+0x4C]
    Push(c, c.ecx);  // 00787274 push ecx
    c.ecx = R32(c.ecx);  // 00787275 mov ecx, [ecx]
    W32(c.eax + 0x8u, c.edx);  // 00787277 mov [eax+0x08], edx
    c.eax = c.esp;  // 0078727A mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0078727C mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 00787280 mov [eax], ecx
    CallAt(c, 0x00769CD0, 0x00787287);  // 00787282 call 0x00769CD0
    c.esp = c.esp + 0x2Cu;  // 00787287 add esp, 0x2C
    Push(c, 0x820ED8u);  // 0078728A push 0x820ED8
    c.ecx = c.esp + 0x10u;  // 0078728F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00787298);  // 00787293 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 00787298 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0078729C push edx
    W32(c.esp + 0x34u, 0x2u);  // 0078729D mov dword ptr [esp+0x34], 0x02
    CallAt(c, R32(0x922494u), 0x007872AB);  // 007872A5 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 007872AB add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 007872AE lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 007872B2 mov esi, eax
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 007872B4 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007872C1);  // 007872BC call 0x0011D640
    Push(c, c.esi);  // 007872C1 push esi
    CallAt(c, 0x0011E780, 0x007872C7);  // 007872C2 call 0x0011E780
    c.ecx = c.esp;  // 007872C7 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007872C9 mov [esp+0x10], esp
    Push(c, 0x821F14u);  // 007872CD push 0x821F14
    CallAt(c, 0x0011EB50, 0x007872D7);  // 007872D2 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 007872D7 lea eax, [esp+0x10]
    Push(c, c.eax);  // 007872DB push eax
    CallAt(c, 0x00764E40, 0x007872E1);  // 007872DC call 0x00764E40
    c.ecx = R32(c.eax);  // 007872E1 mov ecx, [eax]
    Push(c, c.ecx);  // 007872E3 push ecx
    CallAt(c, R32(0x922540u), 0x007872EA);  // 007872E4 call [0x00922540]
    c.eax = R32(0x922078u);  // 007872EA mov eax, [0x00922078]
    c.esp = c.esp + 0xCu;  // 007872EF add esp, 0x0C
    if (c.eax != c.ebx) {  // 007872F4 jz 0x007872FB
        c.eax = c.eax + 0x4u;  // 007872F6 add eax, 0x04
        goto loc_007872FD;  // 007872F9 jmp 0x007872FD
    }
    c.eax = 0u;  // 007872FB xor eax, eax
loc_007872FD:
    c.esi = R32(c.eax);  // 007872FD mov esi, [eax]
    Push(c, 0xCu);  // 007872FF push 0x0C
    CallAt(c, R32(0x922928u), 0x00787307);  // 00787301 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00787307 add esp, 0x04
    if (c.eax != c.ebx) {  // 0078730C jz 0x00787320
        W32(c.eax, 0x7F5BA0u);  // 0078730E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x771D50u);  // 00787314 mov dword ptr [eax+0x04], 0x771D50
        W32(c.eax + 0x8u, c.esi);  // 0078731B mov [eax+0x08], esi
        goto loc_00787322;  // 0078731E jmp 0x00787322
    }
    c.eax = 0u;  // 00787320 xor eax, eax
loc_00787322:
    Push(c, c.ebx);  // 00787322 push ebx
    Push(c, c.eax);  // 00787323 push eax
    Push(c, c.esi);  // 00787324 push esi
    Push(c, c.ebx);  // 00787325 push ebx
    Push(c, c.ebx);  // 00787326 push ebx
    Push(c, c.ebx);  // 00787327 push ebx
    CallAt(c, R32(0x92216Cu), 0x0078732E);  // 00787328 call [0x0092216C]
    c.edx = R32(0x92208Cu);  // 0078732E mov edx, [0x0092208C]
    c.esp = c.esp + 0x14u;  // 00787334 add esp, 0x14
    c.eax = c.esp;  // 00787337 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00787339 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 0078733D mov [eax], edx
    CallAt(c, 0x00767300, 0x00787344);  // 0078733F call 0x00767300
    c.eax = R32(0x922078u);  // 00787344 mov eax, [0x00922078]
    c.esp = c.esp + 0x4u;  // 00787349 add esp, 0x04
    if (c.eax != c.ebx) {  // 0078734E jz 0x00787355
        c.eax = c.eax + 0x4u;  // 00787350 add eax, 0x04
        goto loc_00787357;  // 00787353 jmp 0x00787357
    }
    c.eax = 0u;  // 00787355 xor eax, eax
loc_00787357:
    c.esi = R32(c.eax);  // 00787357 mov esi, [eax]
    Push(c, 0xCu);  // 00787359 push 0x0C
    CallAt(c, R32(0x922928u), 0x00787361);  // 0078735B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00787361 add esp, 0x04
    if (c.eax != c.ebx) {  // 00787366 jz 0x0078737A
        W32(c.eax, 0x7F5BA0u);  // 00787368 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7844E0u);  // 0078736E mov dword ptr [eax+0x04], 0x7844E0
        W32(c.eax + 0x8u, c.esi);  // 00787375 mov [eax+0x08], esi
        goto loc_0078737C;  // 00787378 jmp 0x0078737C
    }
    c.eax = 0u;  // 0078737A xor eax, eax
loc_0078737C:
    Push(c, c.ebx);  // 0078737C push ebx
    Push(c, c.eax);  // 0078737D push eax
    Push(c, c.esi);  // 0078737E push esi
    Push(c, c.ebx);  // 0078737F push ebx
    Push(c, c.ebx);  // 00787380 push ebx
    Push(c, c.ebx);  // 00787381 push ebx
    CallAt(c, R32(0x92216Cu), 0x00787388);  // 00787382 call [0x0092216C]
    c.ecx = R32(c.esp + 0x40u);  // 00787388 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 0078738C add esp, 0x18
    c.esi = Pop(c);  // 0078738F pop esi
    W32(c.fs_base, c.ecx);  // 00787390 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00787397 pop ebx
    c.esp = c.esp + 0x2Cu;  // 00787398 add esp, 0x2C
    return Ret(c);  // 0078739B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0076C1B0) { decomp::BroLvl_buchholz_Ev3FollowTank(ctx); }
DECOMP_FUNC(0076E5D0) { decomp::BroLvl_buchholz_IsAI_IsAlive_gas_man(ctx); }
DECOMP_FUNC(00771290) { decomp::BroLvl_buchholz_Ev12FuelCarFires(ctx); }
DECOMP_FUNC(00780550) { decomp::Bro_buchholz_event3__House2_Trigger(ctx); }
DECOMP_FUNC(00787070) { decomp::BroLvl_buchholz_Barnes359PlayerAhead(ctx); }
