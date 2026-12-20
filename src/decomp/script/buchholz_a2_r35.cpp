// script / BUCHHOLZ mission section, agent 2 round 35: buchholz level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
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

// BroLvl_buchholz_GetHealth_StartThread_ent_i_PROLOGUE (00764030): calls the script interface's ScrEnt_GetHealth, Scr_StartThread_ent_i_PROLOGUE, the script interface's Scr_EndOn, Scr_WaitTill, the script interface's ScrEnt_SetHealth, Scr_Wait
void BroLvl_buchholz_GetHealth_StartThread_ent_i_PROLOGUE(X86Context& c) {
    Push(c, c.ebx);  // 00764030 push ebx
    Push(c, c.esi);  // 00764031 push esi
    c.esi = R32(c.esp + 0xCu);  // 00764032 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 00764036 push edi
    Push(c, c.esi);  // 00764037 push esi
    CallAt(c, R32(0x922B90u), 0x0076403E);  // 00764038 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 0076403E add esp, 0x04
    W32(c.esp + 0x10u, c.eax);  // 00764041 mov [esp+0x10], eax
    c.eax = c.esp + 0x10u;  // 00764045 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00764049 push eax
    Push(c, c.ecx);  // 0076404A push ecx
    c.eax = c.esp;  // 0076404B mov eax, esp
    Push(c, 0x760710u);  // 0076404D push 0x760710
    Push(c, 0x0u);  // 00764052 push 0x00
    Push(c, 0x0u);  // 00764054 push 0x00
    Push(c, 0x0u);  // 00764056 push 0x00
    Push(c, 0x0u);  // 00764058 push 0x00
    W32(c.eax, c.esi);  // 0076405A mov [eax], esi
    CallAt(c, 0x0045A680, 0x00764061);  // 0076405C call 0x0045A680
    Push(c, 0x7CFBE451u);  // 00764061 push 0x7CFBE451
    Push(c, c.esi);  // 00764066 push esi
    CallAt(c, R32(0x922188u), 0x0076406D);  // 00764067 call [0x00922188]
    c.edi = R32(c.esp + 0x38u);  // 0076406D mov edi, [esp+0x38]
    c.eax = R32(0x922EC0u);  // 00764071 mov eax, [0x00922EC0]
    c.esp = c.esp + 0x24u;  // 00764076 add esp, 0x24
    if (c.edi == c.eax) {  // 0076407B jnz 0x00764082
        c.edi = 0xF4240u;  // 0076407D mov edi, 0xF4240
    }
    c.ebx = 0xCE270885u;  // 00764082 mov ebx, 0xCE270885
loc_00764087:
    Push(c, c.ebx);  // 00764087 push ebx
    Push(c, c.ecx);  // 00764088 push ecx
    c.eax = c.esp;  // 00764089 mov eax, esp
    W32(c.eax, c.esi);  // 0076408B mov [eax], esi
    CallAt(c, 0x0011E570, 0x00764092);  // 0076408D call 0x0011E570
    Push(c, c.edi);  // 00764092 push edi
    Push(c, c.esi);  // 00764093 push esi
    CallAt(c, R32(0x922B94u), 0x0076409A);  // 00764094 call [0x00922B94]
    Push(c, 0x3F000000u);  // 0076409A push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x007640A4);  // 0076409F call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 007640A4 add esp, 0x14
    goto loc_00764087;  // 007640A7 jmp 0x00764087
}

// BroLvl_buchholz_EndOn_GetOrigin (00765320): calls the script interface's Scr_EndOn (3 times), the script interface's ScrEnt_GetOrigin, BroLvl_buchholz_DirectionBetween, the script interface's Scr_QueueNotify, Scr_Wait (notify hash 0x3E800000)
void BroLvl_buchholz_EndOn_GetOrigin(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 00765320 mov eax, [esp+0x10]
    c.esp = c.esp - 0xCu;  // 00765324 sub esp, 0x0C
    Push(c, c.ebx);  // 00765327 push ebx
    Push(c, c.ebp);  // 00765328 push ebp
    Push(c, c.esi);  // 00765329 push esi
    c.esi = R32(c.esp + 0x20u);  // 0076532A mov esi, [esp+0x20]
    Push(c, c.edi);  // 0076532E push edi
    Push(c, c.eax);  // 0076532F push eax
    Push(c, c.esi);  // 00765330 push esi
    CallAt(c, R32(0x922188u), 0x00765337);  // 00765331 call [0x00922188]
    Push(c, 0x6730AE8u);  // 00765337 push 0x6730AE8
    Push(c, c.esi);  // 0076533C push esi
    CallAt(c, R32(0x922188u), 0x00765343);  // 0076533D call [0x00922188]
    c.edi = R32(c.esp + 0x30u);  // 00765343 mov edi, [esp+0x30]
    Push(c, 0x6730AE8u);  // 00765347 push 0x6730AE8
    Push(c, c.edi);  // 0076534C push edi
    CallAt(c, R32(0x922188u), 0x00765353);  // 0076534D call [0x00922188]
    c.ebx = R32(c.esp + 0x48u);  // 00765353 mov ebx, [esp+0x48]
    c.ebp = R32(c.esp + 0x40u);  // 00765357 mov ebp, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 0076535B add esp, 0x18
    c.edi = c.edi;  // 0076535E mov edi, edi
loc_00765360:
    c.ecx = c.esp + 0x10u;  // 00765360 lea ecx, [esp+0x10]
    Push(c, c.esi);  // 00765364 push esi
    Push(c, c.ecx);  // 00765365 push ecx
    CallAt(c, R32(0x922B20u), 0x0076536C);  // 00765366 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0076536C mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 0076536E add esp, 0x08
    Push(c, c.ebx);  // 00765371 push ebx
    c.esp = c.esp - 0xCu;  // 00765372 sub esp, 0x0C
    c.edx = c.esp;  // 00765375 mov edx, esp
    W32(c.edx, c.ecx);  // 00765377 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00765379 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0076537C mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0076537F mov [edx+0x04], ecx
    Push(c, c.ecx);  // 00765382 push ecx
    W32(c.edx + 0x8u, c.eax);  // 00765383 mov [edx+0x08], eax
    c.eax = c.esp;  // 00765386 mov eax, esp
    c.ecx = c.esp + 0x40u;  // 00765388 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0076538C push ecx
    W32(c.eax, c.edi);  // 0076538D mov [eax], edi
    CallAt(c, 0x00762650, 0x00765394);  // 0076538F call 0x00762650
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x44u)));  // 00765394 mov al, byte ptr [esp+0x44]
    c.esp = c.esp + 0x18u;  // 00765398 add esp, 0x18
    if ((c.eax & 0xFF) != 0) {  // 0076539D jz 0x007653AA
        Push(c, c.ebp);  // 0076539F push ebp
        Push(c, c.esi);  // 007653A0 push esi
        CallAt(c, R32(0x9221A4u), 0x007653A7);  // 007653A1 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 007653A7 add esp, 0x08
    }
    Push(c, 0x3E800000u);  // 007653AA push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x007653B4);  // 007653AF call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007653B4 add esp, 0x04
    goto loc_00765360;  // 007653B7 jmp 0x00765360
}

// BroLvl_buchholz_Call_765DD0 (00765DD0): calls 0x762E20; in an SEH frame, its script strings released (the same code as BroLvl_mons1_Call, 0x006E2A40, of MONS1)
void BroLvl_buchholz_Call_765DD0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00765DD0 push 0xFFFFFFFF
    Push(c, 0x367E46u);  // 00765DD2 push 0x367E46
    c.eax = R32(c.fs_base);  // 00765DD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00765DDD push eax
    W32(c.fs_base, c.esp);  // 00765DDE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00765DE5 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 00765DE6 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(0x922EB4u);  // 00765DEE mov ecx, [0x00922EB4]
    c.edx = R32(c.esp + 0x34u);  // 00765DF4 mov edx, [esp+0x34]
    W32(c.esp, c.xmm[0].u[0]);  // 00765DF8 movss [esp], xmm0
    c.eax = R32(c.esp);  // 00765DFD mov eax, [esp]
    Push(c, c.eax);  // 00765E00 push eax
    Push(c, c.ecx);  // 00765E01 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 00765E02 mov ecx, [esp+0x30]
    Push(c, c.edx);  // 00765E06 push edx
    c.edx = R32(c.esp + 0x38u);  // 00765E07 mov edx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 00765E0B sub esp, 0x0C
    c.eax = c.esp;  // 00765E0E mov eax, esp
    W32(c.eax, c.ecx);  // 00765E10 mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 00765E12 mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 00765E16 mov [eax+0x04], edx
    Push(c, c.ecx);  // 00765E19 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00765E1A mov [eax+0x08], ecx
    c.edx = c.esp + 0x40u;  // 00765E1D lea edx, [esp+0x40]
    c.ecx = c.esp;  // 00765E21 mov ecx, esp
    W32(c.esp + 0x50u, c.esp);  // 00765E23 mov [esp+0x50], esp
    Push(c, c.edx);  // 00765E27 push edx
    W32(c.esp + 0x2Cu, 0x0u);  // 00765E28 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D5E0, 0x00765E35);  // 00765E30 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x34u);  // 00765E35 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 00765E39 mov edx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 00765E3D sub esp, 0x0C
    c.eax = c.esp;  // 00765E40 mov eax, esp
    W32(c.eax, c.ecx);  // 00765E42 mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 00765E44 mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 00765E48 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x3Cu);  // 00765E4B mov edx, [esp+0x3C]
    Push(c, c.ecx);  // 00765E4F push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00765E50 mov [eax+0x08], ecx
    c.eax = c.esp;  // 00765E53 mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 00765E55 mov [esp+0x60], esp
    W32(c.eax, c.edx);  // 00765E59 mov [eax], edx
    CallAt(c, 0x00762E20, 0x00765E60);  // 00765E5B call 0x00762E20
    c.esp = c.esp + 0x2Cu;  // 00765E60 add esp, 0x2C
    c.ecx = c.esp + 0x24u;  // 00765E63 lea ecx, [esp+0x24]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00765E67 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00765E74);  // 00765E6F call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00765E74 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00765E78 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00765E7F add esp, 0x10
    return Ret(c);  // 00765E82 ret
}

// BroLvl_buchholz_DynArray_Resize_AnimSingleAtNode (00767900): calls DynArray_Resize, BroScr_AnimSingleAtNode, Scr_Free; sets to 1 the byte +0x20 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_DynArray_Resize_AnimSingleAtNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00767900 push 0xFFFFFFFF
    Push(c, 0x367FA8u);  // 00767902 push 0x367FA8
    c.eax = R32(c.fs_base);  // 00767907 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076790D push eax
    W32(c.fs_base, c.esp);  // 0076790E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00767915 sub esp, 0x0C
    Push(c, c.ebx);  // 00767918 push ebx
    c.ebx = 0u;  // 00767919 xor ebx, ebx
    W32(c.esp + 0x18u, c.ebx);  // 0076791B mov [esp+0x18], ebx
    W32(c.esp + 0x4u, c.ebx);  // 0076791F mov [esp+0x04], ebx
    W32(c.esp + 0x8u, c.ebx);  // 00767923 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00767927 mov [esp+0x0C], ebx
    Push(c, 0x4u);  // 0076792B push 0x04
    Push(c, 0x1u);  // 0076792D push 0x01
    c.ecx = c.esp + 0xCu;  // 0076792F lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00767933 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x00015A90, 0x0076793D);  // 00767938 call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 0076793D mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x38u);  // 00767941 mov edx, [esp+0x38]
    c.eax = R32(c.esp + 0x4u);  // 00767945 mov eax, [esp+0x04]
    Push(c, c.edx);  // 00767949 push edx
    c.edx = R32(c.esp + 0x34u);  // 0076794A mov edx, [esp+0x34]
    Push(c, c.ecx);  // 0076794E push ecx
    W32(c.eax, c.ecx);  // 0076794F mov [eax], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00767951 mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 00767955 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00767957 mov [esp+0x2C], esp
    Push(c, c.edx);  // 0076795B push edx
    Push(c, c.ecx);  // 0076795C push ecx
    W32(c.eax, c.ecx);  // 0076795D mov [eax], ecx
    c.eax = c.esp + 0x3Cu;  // 0076795F lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 00767963 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00767965 mov [esp+0x34], esp
    Push(c, c.eax);  // 00767969 push eax
    CallAt(c, 0x0011D5E0, 0x0076796F);  // 0076796A call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 0076796F mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 00767973 push ecx
    c.edx = c.esp + 0x18u;  // 00767974 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00767978 push edx
    Push(c, c.ecx);  // 00767979 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0076797A mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 0076797E mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00767980 mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 00767984 mov [eax], ecx
    CallAt(c, 0x001784C0, 0x0076798B);  // 00767986 call 0x001784C0
    c.eax = R32(c.esp + 0x20u);  // 0076798B mov eax, [esp+0x20]
    c.esp = c.esp + 0x1Cu;  // 0076798F add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00767994 mov byte ptr [esp+0x18], bl
    if (ua != ub) {  // 00767998 jz 0x007679A3
        Push(c, c.eax);  // 0076799A push eax
        CallAt(c, 0x002F5E10, 0x007679A0);  // 0076799B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007679A0 add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 007679A3 lea ecx, [esp+0x2C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 007679A7 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007679B4);  // 007679AF call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 007679B4 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 007679B8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007679BF pop ebx
    c.esp = c.esp + 0x18u;  // 007679C0 add esp, 0x18
    return Ret(c);  // 007679C3 ret
}

// BroLvl_buchholz_DynArray_Resize_AnimSingleAtNode_767AF0 (00767AF0): calls DynArray_Resize, BroScr_AnimSingleAtNode, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_prologue_DynArray_Resize_AnimSingleAtNode, 0x00431170, of PROLOGUE)
void BroLvl_buchholz_DynArray_Resize_AnimSingleAtNode_767AF0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00767AF0 push 0xFFFFFFFF
    Push(c, 0x367FD4u);  // 00767AF2 push 0x367FD4
    c.eax = R32(c.fs_base);  // 00767AF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00767AFD push eax
    W32(c.fs_base, c.esp);  // 00767AFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00767B05 sub esp, 0x0C
    Push(c, c.esi);  // 00767B08 push esi
    Push(c, c.edi);  // 00767B09 push edi
    c.edi = 0u;  // 00767B0A xor edi, edi
    W32(c.esp + 0x8u, c.edi);  // 00767B0C mov [esp+0x08], edi
    W32(c.esp + 0xCu, c.edi);  // 00767B10 mov [esp+0x0C], edi
    W32(c.esp + 0x10u, c.edi);  // 00767B14 mov [esp+0x10], edi
    Push(c, 0x4u);  // 00767B18 push 0x04
    Push(c, 0x1u);  // 00767B1A push 0x01
    c.ecx = c.esp + 0x10u;  // 00767B1C lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edi);  // 00767B20 mov [esp+0x24], edi
    CallAt(c, 0x00015A90, 0x00767B29);  // 00767B24 call 0x00015A90
    c.eax = R32(c.esp + 0x8u);  // 00767B29 mov eax, [esp+0x08]
    c.esi = R32(c.esp + 0x24u);  // 00767B2D mov esi, [esp+0x24]
    W32(c.eax, c.esi);  // 00767B31 mov [eax], esi
    c.edx = R32(0x922E84u);  // 00767B33 mov edx, [0x00922E84]
    c.ecx = 0u;  // 00767B39 xor ecx, ecx
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00767B3B mov cl, byte ptr [0x00922ED0]
    Push(c, c.ecx);  // 00767B41 push ecx
    Push(c, c.ecx);  // 00767B42 push ecx
    c.eax = c.esp;  // 00767B43 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00767B45 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 00767B49 mov [eax], edx
    c.eax = R32(0x922EA0u);  // 00767B4B mov eax, [0x00922EA0]
    Push(c, c.eax);  // 00767B50 push eax
    Push(c, c.ecx);  // 00767B51 push ecx
    c.ecx = c.esp;  // 00767B52 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00767B54 mov [esp+0x34], esp
    Push(c, 0x922E90u);  // 00767B58 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00767B62);  // 00767B5D call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 00767B62 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 00767B66 push ecx
    c.edx = c.esp + 0x1Cu;  // 00767B67 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00767B6B push edx
    Push(c, c.ecx);  // 00767B6C push ecx
    c.eax = c.esp;  // 00767B6D mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00767B6F mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 00767B73 mov [eax], esi
    CallAt(c, 0x001784C0, 0x00767B7A);  // 00767B75 call 0x001784C0
    c.eax = R32(c.esp + 0x24u);  // 00767B7A mov eax, [esp+0x24]
    c.esp = c.esp + 0x1Cu;  // 00767B7E add esp, 0x1C
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00767B83 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    if (ua != ub) {  // 00767B8B jz 0x00767B96
        Push(c, c.eax);  // 00767B8D push eax
        CallAt(c, 0x002F5E10, 0x00767B93);  // 00767B8E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00767B93 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x14u);  // 00767B96 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 00767B9A pop edi
    W32(c.fs_base, c.ecx);  // 00767B9B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00767BA2 pop esi
    c.esp = c.esp + 0x18u;  // 00767BA3 add esp, 0x18
    return Ret(c);  // 00767BA6 ret
}

// BroLvl_buchholz_EndOn_Wait_ev4_kill_player_dead_vehicle (00769290): calls the script interface's Scr_EndOn, Scr_Wait, BroLvl_buchholz_GetEntArrayFirst ("ev4_kill_player_dead_vehicles"), Scr_WaitTill, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage
void BroLvl_buchholz_EndOn_Wait_ev4_kill_player_dead_vehicle(X86Context& c) {
    c.eax = R32(0x922078u);  // 00769290 mov eax, [0x00922078]
    c.esp = c.esp - 0x14u;  // 00769295 sub esp, 0x14
    if (c.eax != 0) {  // 0076929A jz 0x007692A1
        c.eax = c.eax + 0x4u;  // 0076929C add eax, 0x04
        goto loc_007692A3;  // 0076929F jmp 0x007692A3
    }
    c.eax = 0u;  // 007692A1 xor eax, eax
loc_007692A3:
    c.eax = R32(c.eax);  // 007692A3 mov eax, [eax]
    Push(c, 0xD658E5B3u);  // 007692A5 push 0xD658E5B3
    Push(c, c.eax);  // 007692AA push eax
    CallAt(c, R32(0x922188u), 0x007692B1);  // 007692AB call [0x00922188]
    Push(c, 0x40200000u);  // 007692B1 push 0x40200000
    CallAt(c, 0x0011E4F0, 0x007692BB);  // 007692B6 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 007692BB add esp, 0x08
    c.ecx = c.esp;  // 007692BE mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 007692C0 mov [esp+0x04], esp
    Push(c, 0x820A1Cu);  // 007692C4 push 0x820A1C
    CallAt(c, 0x0011EB50, 0x007692CE);  // 007692C9 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 007692CE lea eax, [esp+0x04]
    Push(c, c.eax);  // 007692D2 push eax
    CallAt(c, 0x00764E40, 0x007692D8);  // 007692D3 call 0x00764E40
    c.esp = c.esp + 0x8u;  // 007692D8 add esp, 0x08
    c.eax = 0xE2A210CFu;  // 007692DB mov eax, 0xE2A210CF
    Push(c, c.eax);  // 007692E0 push eax
    Push(c, c.ecx);  // 007692E1 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 007692E2 mov ecx, [esp+0x08]
    c.eax = c.esp;  // 007692E6 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 007692E8 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 007692EC mov [eax], ecx
    CallAt(c, 0x0011E570, 0x007692F3);  // 007692EE call 0x0011E570
    LoadSS(c, 0, R32(0x922EB8u));  // 007692F3 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(0x92208Cu);  // 007692FB mov edx, [0x0092208C]
    Push(c, c.edx);  // 00769301 push edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00769302 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00769308 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0076930E movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922B90u), 0x0076931A);  // 00769314 call [0x00922B90]
    c.edx = R32(0x92208Cu);  // 0076931A mov edx, [0x0092208C]
    c.eax = c.eax << 1u;  // 00769320 shl eax, 0x01
    W32(c.esp + 0xCu, c.eax);  // 00769322 mov [esp+0x0C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00769326 fild [esp+0x0C]
    c.eax = c.esp + 0x14u;  // 0076932A lea eax, [esp+0x14]
    Push(c, c.eax);  // 0076932E push eax
    FstpF(c, c.esp + 0x10u);  // 0076932F fstp [esp+0x10]
    c.ecx = R32(c.esp + 0x10u);  // 00769333 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 00769337 push ecx
    Push(c, c.edx);  // 00769338 push edx
    CallAt(c, R32(0x922558u), 0x0076933F);  // 00769339 call [0x00922558]
    c.esp = c.esp + 0x2Cu;  // 0076933F add esp, 0x2C
    return Ret(c);  // 00769342 ret
}

// BroLvl_buchholz_Call (00769530): calls 0x767810
void BroLvl_buchholz_Call(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00769530 push ecx
    c.eax = R32(0x922078u);  // 00769531 mov eax, [0x00922078]
    ua = c.eax;
    Push(c, c.esi);  // 00769538 push esi
    if (ua != 0) {  // 00769539 jz 0x00769540
        c.esi = c.eax + 0x4u;  // 0076953B lea esi, [eax+0x04]
        goto loc_00769542;  // 0076953E jmp 0x00769542
    }
    c.esi = 0u;  // 00769540 xor esi, esi
loc_00769542:
    c.xmm[0] = X86Xmm{};  // 00769542 xorps xmm0, xmm0
    Push(c, c.ecx);  // 00769545 push ecx
    c.eax = c.esp;  // 00769546 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00769548 mov [esp+0x08], esp
    Push(c, c.ecx);  // 0076954C push ecx
    W8(c.eax, uint8_t(0x0u));  // 0076954D mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 00769550 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00769552 mov [esp+0x0C], esp
    Push(c, c.ecx);  // 00769556 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 00769557 movss [eax], xmm0
    c.ecx = R32(0x922E84u);  // 0076955B mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00769561 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00769563 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00769567 mov [eax], ecx
    c.edx = R32(0x922EA0u);  // 00769569 mov edx, [0x00922EA0]
    Push(c, c.edx);  // 0076956F push edx
    Push(c, c.ecx);  // 00769570 push ecx
    c.ecx = c.esp;  // 00769571 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00769573 mov [esp+0x18], esp
    Push(c, 0x922E90u);  // 00769577 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00769581);  // 0076957C call 0x0011D5E0
    c.eax = 0xEF6C2D97u;  // 00769581 mov eax, 0xEF6C2D97
    Push(c, c.eax);  // 00769586 push eax
    Push(c, c.ecx);  // 00769587 push ecx
    c.ecx = R32(0x922078u);  // 00769588 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x900u);  // 0076958E mov edx, [ecx+0x900]
    c.eax = c.esp;  // 00769594 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00769596 mov [esp+0x20], esp
    Push(c, c.ecx);  // 0076959A push ecx
    W32(c.eax, c.edx);  // 0076959B mov [eax], edx
    c.ecx = R32(c.esi);  // 0076959D mov ecx, [esi]
    c.eax = c.esp;  // 0076959F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 007695A1 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 007695A5 mov [eax], ecx
    CallAt(c, 0x00767810, 0x007695AC);  // 007695A7 call 0x00767810
    c.esp = c.esp + 0x20u;  // 007695AC add esp, 0x20
    c.esi = Pop(c);  // 007695AF pop esi
    c.ecx = Pop(c);  // 007695B0 pop ecx
    return Ret(c);  // 007695B1 ret
}

// BroLvl_buchholz_GetEntArrayFirst_WaitTill_ev2_player_trigger_spawn_mg4 (0077EF40): calls BroLvl_buchholz_GetEntArrayFirst ("ev2_player_trigger_spawn_mg42guy"), Scr_WaitTill, the script interface's GScr_Delete, BroLvl_buchholz_HashString ("ev2_mg42_guy1"), BroLvl_buchholz_SpawnPathFollowers ("ev2_mg42_guy1"), Scr_Free
void BroLvl_buchholz_GetEntArrayFirst_WaitTill_ev2_player_trigger_spawn_mg4(X86Context& c) {
    c.esp = c.esp - 0x14u;  // 0077EF40 sub esp, 0x14
    c.eax = R32(0x922078u);  // 0077EF43 mov eax, [0x00922078]
    Push(c, c.esi);  // 0077EF48 push esi
    Push(c, c.ecx);  // 0077EF49 push ecx
    c.ecx = c.esp;  // 0077EF4A mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0077EF4C mov [esp+0x08], esp
    Push(c, 0x821770u);  // 0077EF50 push 0x821770
    W8(c.eax + 0x90Eu, uint8_t(0x0u));  // 0077EF55 mov byte ptr [eax+0x90E], 0x00
    CallAt(c, 0x0011EB50, 0x0077EF61);  // 0077EF5C call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 0077EF61 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0077EF65 push ecx
    CallAt(c, 0x00764E40, 0x0077EF6B);  // 0077EF66 call 0x00764E40
    c.esi = R32(c.esp + 0xCu);  // 0077EF6B mov esi, [esp+0x0C]
    c.esp = c.esp + 0x8u;  // 0077EF6F add esp, 0x08
    c.eax = 0xE2A210CFu;  // 0077EF72 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0077EF77 push eax
    Push(c, c.ecx);  // 0077EF78 push ecx
    c.eax = c.esp;  // 0077EF79 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0077EF7B mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0077EF7F mov [eax], esi
    CallAt(c, 0x0011E570, 0x0077EF86);  // 0077EF81 call 0x0011E570
    Push(c, c.esi);  // 0077EF86 push esi
    CallAt(c, R32(0x922540u), 0x0077EF8D);  // 0077EF87 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 0077EF8D add esp, 0x0C
    Push(c, 0x77E220u);  // 0077EF90 push 0x77E220
    c.eax = 0xB9E1265Cu;  // 0077EF95 mov eax, 0xB9E1265C
    Push(c, c.eax);  // 0077EF9A push eax
    Push(c, c.ecx);  // 0077EF9B push ecx
    c.ecx = c.esp;  // 0077EF9C mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0077EF9E mov [esp+0x14], esp
    Push(c, 0x821760u);  // 0077EFA2 push 0x821760
    CallAt(c, 0x0011EB50, 0x0077EFAC);  // 0077EFA7 call 0x0011EB50
    CallAt(c, 0x0077D260, 0x0077EFB1);  // 0077EFAC call 0x0077D260
    LoadSS(c, 0, R32(0x83EE38u));  // 0077EFB1 movss xmm0, dword ptr [0x0083EE38]
    c.esp = c.esp + 0x8u;  // 0077EFB9 add esp, 0x08
    c.eax = c.esp;  // 0077EFBC mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0077EFBE mov [esp+0x0C], esp
    Push(c, c.ecx);  // 0077EFC2 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0077EFC3 movss [eax], xmm0
    W32(c.esp + 0x10u, c.esp);  // 0077EFC7 mov [esp+0x10], esp
    c.eax = c.esp;  // 0077EFCB mov eax, esp
    Push(c, c.ecx);  // 0077EFCD push ecx
    c.ecx = c.esp;  // 0077EFCE mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0077EFD0 mov [esp+0x14], esp
    Push(c, 0x821760u);  // 0077EFD4 push 0x821760
    W32(c.eax, 0x28u);  // 0077EFD9 mov dword ptr [eax], 0x28
    CallAt(c, 0x0011EB50, 0x0077EFE4);  // 0077EFDF call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 0077EFE4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0077EFE8 push edx
    CallAt(c, 0x0077E8F0, 0x0077EFEE);  // 0077EFE9 call 0x0077E8F0
    c.eax = R32(c.esp + 0x1Cu);  // 0077EFEE mov eax, [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 0077EFF2 add esp, 0x10
    if (c.eax != 0) {  // 0077EFF7 jz 0x0077F002
        Push(c, c.eax);  // 0077EFF9 push eax
        CallAt(c, 0x002F5E10, 0x0077EFFF);  // 0077EFFA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077EFFF add esp, 0x04
    }
    c.esi = Pop(c);  // 0077F002 pop esi
    c.esp = c.esp + 0x14u;  // 0077F003 add esp, 0x14
    return Ret(c);  // 0077F006 ret
}

// BroLvl_buchholz_Wait_EndOn (0077F010): calls Scr_Wait, the script interface's Scr_EndOn (3 times), Scr_WaitTill, the script interface's Scr_RandomIntRange, BroLvl_buchholz_HashMapAssignString (3 times)
void BroLvl_buchholz_Wait_EndOn(X86Context& c) {
    Push(c, c.ebx);  // 0077F010 push ebx
    Push(c, c.ebp);  // 0077F011 push ebp
    Push(c, c.esi);  // 0077F012 push esi
    Push(c, c.edi);  // 0077F013 push edi
    Push(c, 0x3E4CCCCDu);  // 0077F014 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0077F01E);  // 0077F019 call 0x0011E4F0
    c.esi = R32(c.esp + 0x18u);  // 0077F01E mov esi, [esp+0x18]
    Push(c, 0xBC55CF1Eu);  // 0077F022 push 0xBC55CF1E
    Push(c, c.esi);  // 0077F027 push esi
    CallAt(c, R32(0x922188u), 0x0077F02E);  // 0077F028 call [0x00922188]
    Push(c, 0xA79D83C5u);  // 0077F02E push 0xA79D83C5
    Push(c, c.esi);  // 0077F033 push esi
    CallAt(c, R32(0x922188u), 0x0077F03A);  // 0077F034 call [0x00922188]
    Push(c, 0x6730AE8u);  // 0077F03A push 0x6730AE8
    Push(c, c.esi);  // 0077F03F push esi
    CallAt(c, R32(0x922188u), 0x0077F046);  // 0077F040 call [0x00922188]
    c.edi = 0x40C72AF4u;  // 0077F046 mov edi, 0x40C72AF4
    c.esp = c.esp + 0x1Cu;  // 0077F04B add esp, 0x1C
    c.ebx = c.edi;  // 0077F04E mov ebx, edi
loc_0077F050:
    Push(c, c.edi);  // 0077F050 push edi
    Push(c, c.ecx);  // 0077F051 push ecx
    c.eax = c.esp;  // 0077F052 mov eax, esp
    W32(c.eax, c.esi);  // 0077F054 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0077F05B);  // 0077F056 call 0x0011E570
    Push(c, 0x800u);  // 0077F05B push 0x800
    Push(c, 0x0u);  // 0077F060 push 0x00
    CallAt(c, R32(0x922234u), 0x0077F068);  // 0077F062 call [0x00922234]
    c.ecx = c.eax;  // 0077F068 mov ecx, eax
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0077F06A cdq
    c.ebp = 0x3u;  // 0077F06B mov ebp, 0x03
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ebp; if (!d) x86_trap(c, 0x77F070, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x77F070, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x77F070, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0077F070 idiv ebp
    c.esp = c.esp + 0x10u;  // 0077F072 add esp, 0x10
    if (c.edx != 0) {  // 0077F077 jz 0x0077F08A
        c.eax = 0x6833DF9u;  // 0077F079 mov eax, 0x6833DF9
        Push(c, c.ebx);  // 0077F07E push ebx
        Push(c, c.eax);  // 0077F07F push eax
        CallAt(c, 0x0077CB10, 0x0077F085);  // 0077F080 call 0x0077CB10
        c.esp = c.esp + 0x8u;  // 0077F085 add esp, 0x08
        goto loc_0077F050;  // 0077F088 jmp 0x0077F050
    }
    c.ecx = c.ecx & 0x80000001u;  // 0077F08A and ecx, 0x80000001
    if (int32_t(c.ecx) < 0) {  // 0077F090 jns 0x0077F097
        c.ecx = c.ecx - 1u;  // 0077F092 dec ecx
        c.ecx = c.ecx | 0xFFFFFFFEu;  // 0077F093 or ecx, 0xFFFFFFFE
        c.ecx = c.ecx + 1u;  // 0077F096 inc ecx
    }
    Push(c, c.ebx);  // 0077F097 push ebx
    if (c.ecx != 0) {  // 0077F098 jz 0x0077F0AA (the zero flag of 0077F08A and, or of 0077F096 inc: ecx as it ends)
        c.eax = 0x1C593687u;  // 0077F09A mov eax, 0x1C593687
        Push(c, c.eax);  // 0077F09F push eax
        CallAt(c, 0x0077CB10, 0x0077F0A5);  // 0077F0A0 call 0x0077CB10
        c.esp = c.esp + 0x8u;  // 0077F0A5 add esp, 0x08
        goto loc_0077F050;  // 0077F0A8 jmp 0x0077F050
    }
    c.eax = 0x7072AE8u;  // 0077F0AA mov eax, 0x7072AE8
    Push(c, c.eax);  // 0077F0AF push eax
    CallAt(c, 0x0077CB10, 0x0077F0B5);  // 0077F0B0 call 0x0077CB10
    c.esp = c.esp + 0x8u;  // 0077F0B5 add esp, 0x08
    goto loc_0077F050;  // 0077F0B8 jmp 0x0077F050
}

// Bro_buchholz_event3__KillMg42GuySpawner (00781B60): calls Scr_HashName ("buchholz_event3::KillMg42GuySpawner"), the script interface's GScr_GetEntVar, BroLvl_buchholz_SpawnedEntsLoop ("ev3_mg42_guy"), 0x781440 ("ev3_mg42_defenders"), Scr_Free, the script interface's GScr_Delete
void Bro_buchholz_event3__KillMg42GuySpawner(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00781B60 sub esp, 0x10
    Push(c, c.esi);  // 00781B63 push esi
    c.eax = c.esp + 0x4u;  // 00781B64 lea eax, [esp+0x04]
    Push(c, 0x821AECu);  // 00781B68 push 0x821AEC
    Push(c, c.eax);  // 00781B6D push eax
    CallAt(c, 0x0011D890, 0x00781B73);  // 00781B6E call 0x0011D890
    c.eax = R32(c.eax);  // 00781B73 mov eax, [eax]
    c.esi = R32(c.esp + 0x20u);  // 00781B75 mov esi, [esp+0x20]
    Push(c, c.eax);  // 00781B79 push eax
    Push(c, 0xE2A210CFu);  // 00781B7A push 0xE2A210CF
    Push(c, c.esi);  // 00781B7F push esi
    CallAt(c, R32(0x9221C0u), 0x00781B86);  // 00781B80 call [0x009221C0]
    c.eax = R32(0x922078u);  // 00781B86 mov eax, [0x00922078]
    c.edx = R32(c.eax + 0x960u);  // 00781B8B mov edx, [eax+0x960]
    c.ecx = 0x3u;  // 00781B91 mov ecx, 0x03
    c.esp = c.esp + 0x14u;  // 00781B96 add esp, 0x14
    if (int32_t(c.edx) > int32_t(c.ecx)) goto loc_00781C07;  // 00781B9B jnle 0x00781C07
    if (int32_t(R32(c.eax + 0x86Cu)) > int32_t(c.ecx)) goto loc_00781C07;  // 00781BA3 jnle 0x00781C07
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x990u)));  // 00781BA5 mov cl, byte ptr [eax+0x990]
    if ((c.ecx & 0xFF) != 0) {  // 00781BAD jz 0x00781BB9
        SetLow8(c.ecx, uint32_t(R8(c.eax + 0x991u)));  // 00781BAF mov cl, byte ptr [eax+0x991]
        if ((c.ecx & 0xFF) != 0) goto loc_00781C07;  // 00781BB7 jnz 0x00781C07
    }
    Push(c, c.ecx);  // 00781BB9 push ecx
    c.ecx = c.esp;  // 00781BBA mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00781BBC mov [esp+0x08], esp
    Push(c, 0x8216B8u);  // 00781BC0 push 0x8216B8
    CallAt(c, 0x0011EB50, 0x00781BCA);  // 00781BC5 call 0x0011EB50
    CallAt(c, 0x0076DCC0, 0x00781BCF);  // 00781BCA call 0x0076DCC0
    c.ecx = c.esp;  // 00781BCF mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00781BD1 mov [esp+0x08], esp
    Push(c, 0x8216C8u);  // 00781BD5 push 0x8216C8
    CallAt(c, 0x0011EB50, 0x00781BDF);  // 00781BDA call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 00781BDF lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00781BE3 push ecx
    CallAt(c, 0x00781440, 0x00781BE9);  // 00781BE4 call 0x00781440
    c.eax = R32(c.esp + 0x10u);  // 00781BE9 mov eax, [esp+0x10]
    c.esp = c.esp + 0x8u;  // 00781BED add esp, 0x08
    if (c.eax != 0) {  // 00781BF2 jz 0x00781BFD
        Push(c, c.eax);  // 00781BF4 push eax
        CallAt(c, 0x002F5E10, 0x00781BFA);  // 00781BF5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00781BFA add esp, 0x04
    }
    Push(c, c.esi);  // 00781BFD push esi
    CallAt(c, R32(0x922540u), 0x00781C04);  // 00781BFE call [0x00922540]
    c.esp = c.esp + 0x4u;  // 00781C04 add esp, 0x04
loc_00781C07:
    c.esi = Pop(c);  // 00781C07 pop esi
    c.esp = c.esp + 0x10u;  // 00781C08 add esp, 0x10
    return Ret(c);  // 00781C0B ret
}

// BroLvl_buchholz_GetEntArrayFirst_WaitTill_event8_start (00782C10): calls BroLvl_buchholz_GetEntArrayFirst ("event8_start"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of Scr_StartThread_ent_BUCHHOLZ_3
void BroLvl_buchholz_GetEntArrayFirst_WaitTill_event8_start(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00782C10 sub esp, 0x08
    Push(c, c.esi);  // 00782C13 push esi
    Push(c, c.ecx);  // 00782C14 push ecx
    c.ecx = c.esp;  // 00782C15 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00782C17 mov [esp+0x08], esp
    Push(c, 0x821C1Cu);  // 00782C1B push 0x821C1C
    CallAt(c, 0x0011EB50, 0x00782C25);  // 00782C20 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00782C25 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00782C29 push eax
    CallAt(c, 0x00764E40, 0x00782C2F);  // 00782C2A call 0x00764E40
    c.esp = c.esp + 0x8u;  // 00782C2F add esp, 0x08
    c.eax = 0xE2A210CFu;  // 00782C32 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00782C37 push eax
    Push(c, c.ecx);  // 00782C38 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00782C39 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 00782C3D mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00782C3F mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00782C43 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00782C4A);  // 00782C45 call 0x0011E570
    c.eax = R32(0x922078u);  // 00782C4A mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 00782C4F add esp, 0x08
    if (c.eax != 0) {  // 00782C54 jz 0x00782C5B
        c.eax = c.eax + 0x4u;  // 00782C56 add eax, 0x04
        goto loc_00782C5D;  // 00782C59 jmp 0x00782C5D
    }
    c.eax = 0u;  // 00782C5B xor eax, eax
loc_00782C5D:
    c.esi = R32(c.eax);  // 00782C5D mov esi, [eax]
    Push(c, 0xCu);  // 00782C5F push 0x0C
    CallAt(c, R32(0x922928u), 0x00782C67);  // 00782C61 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00782C67 add esp, 0x04
    if (c.eax != 0) {  // 00782C6C jz 0x00782C80
        W32(c.eax, 0x7F5BA0u);  // 00782C6E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x782B60u);  // 00782C74 mov dword ptr [eax+0x04], 0x782B60
        W32(c.eax + 0x8u, c.esi);  // 00782C7B mov [eax+0x08], esi
        goto loc_00782C82;  // 00782C7E jmp 0x00782C82
    }
    c.eax = 0u;  // 00782C80 xor eax, eax
loc_00782C82:
    Push(c, 0x0u);  // 00782C82 push 0x00
    Push(c, c.eax);  // 00782C84 push eax
    Push(c, c.esi);  // 00782C85 push esi
    Push(c, 0x0u);  // 00782C86 push 0x00
    Push(c, 0x0u);  // 00782C88 push 0x00
    Push(c, 0x0u);  // 00782C8A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00782C92);  // 00782C8C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00782C92 add esp, 0x18
    c.esi = Pop(c);  // 00782C95 pop esi
    c.esp = c.esp + 0x8u;  // 00782C96 add esp, 0x08
    return Ret(c);  // 00782C99 ret
}

// BroLvl_buchholz_HashMapFindOrInsertB_SpawnPathFollowers_ev4_final_wave_guys (00785890): calls BroLvl_buchholz_HashMapFindOrInsertB, BroLvl_buchholz_SpawnPathFollowers ("ev4_final_wave_guys"), Scr_Free, the script interface's GScr_PlaySoundWithNotify ("BUC_ADDL04_SMI_Theyreall"); in an SEH frame, its script strings released
void BroLvl_buchholz_HashMapFindOrInsertB_SpawnPathFollowers_ev4_final_wave_guys(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00785890 push 0xFFFFFFFF
    Push(c, 0x369315u);  // 00785892 push 0x369315
    c.eax = R32(c.fs_base);  // 00785897 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078589D push eax
    W32(c.fs_base, c.esp);  // 0078589E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 007858A5 sub esp, 0x14
    c.eax = 0xB9E1265Cu;  // 007858A8 mov eax, 0xB9E1265C
    Push(c, 0x785850u);  // 007858AD push 0x785850
    c.ecx = 0x40F2E13u;  // 007858B2 mov ecx, 0x40F2E13
    Push(c, c.eax);  // 007858B7 push eax
    Push(c, c.ecx);  // 007858B8 push ecx
    CallAt(c, 0x0077ADA0, 0x007858BE);  // 007858B9 call 0x0077ADA0
    LoadSS(c, 0, R32(0x83EB3Cu));  // 007858BE movss xmm0, dword ptr [0x0083EB3C]
    c.esp = c.esp + 0x8u;  // 007858C6 add esp, 0x08
    c.eax = c.esp;  // 007858C9 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 007858CB mov [esp+0x08], esp
    Push(c, c.ecx);  // 007858CF push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 007858D0 movss [eax], xmm0
    W32(c.esp + 0xCu, c.esp);  // 007858D4 mov [esp+0x0C], esp
    c.eax = c.esp;  // 007858D8 mov eax, esp
    Push(c, c.ecx);  // 007858DA push ecx
    c.ecx = c.esp;  // 007858DB mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007858DD mov [esp+0x10], esp
    Push(c, 0x8219D4u);  // 007858E1 push 0x8219D4
    W32(c.eax, 0x30u);  // 007858E6 mov dword ptr [eax], 0x30
    CallAt(c, 0x0011EB50, 0x007858F1);  // 007858EC call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 007858F1 lea eax, [esp+0x14]
    Push(c, c.eax);  // 007858F5 push eax
    CallAt(c, 0x0077E8F0, 0x007858FB);  // 007858F6 call 0x0077E8F0
    c.eax = R32(c.esp + 0x18u);  // 007858FB mov eax, [esp+0x18]
    c.esp = c.esp + 0x10u;  // 007858FF add esp, 0x10
    if (c.eax != 0) {  // 00785904 jz 0x0078590F
        Push(c, c.eax);  // 00785906 push eax
        CallAt(c, 0x002F5E10, 0x0078590C);  // 00785907 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0078590C add esp, 0x04
    }
    Push(c, 0x821E94u);  // 0078590F push 0x821E94
    c.ecx = c.esp + 0x4u;  // 00785914 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0078591D);  // 00785918 call 0x0011EB50
    c.ecx = R32(0x922078u);  // 0078591D mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x8D0u);  // 00785923 mov eax, [ecx+0x8D0]
    Push(c, 0x0u);  // 00785929 push 0x00
    Push(c, 0xF7458E42u);  // 0078592B push 0xF7458E42
    c.edx = c.esp + 0x8u;  // 00785930 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00785934 push edx
    Push(c, c.eax);  // 00785935 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00785936 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x92220Cu), 0x00785944);  // 0078593E call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00785944 add esp, 0x10
    c.ecx = c.esp;  // 00785947 lea ecx, [esp]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0078594A mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00785957);  // 00785952 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00785957 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 0078595B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 00785962 add esp, 0x20
    return Ret(c);  // 00785965 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00764030) { decomp::BroLvl_buchholz_GetHealth_StartThread_ent_i_PROLOGUE(ctx); }
DECOMP_FUNC(00765320) { decomp::BroLvl_buchholz_EndOn_GetOrigin(ctx); }
DECOMP_FUNC(00765DD0) { decomp::BroLvl_buchholz_Call_765DD0(ctx); }
DECOMP_FUNC(00767900) { decomp::BroLvl_buchholz_DynArray_Resize_AnimSingleAtNode(ctx); }
DECOMP_FUNC(00767AF0) { decomp::BroLvl_buchholz_DynArray_Resize_AnimSingleAtNode_767AF0(ctx); }
DECOMP_FUNC(00769290) { decomp::BroLvl_buchholz_EndOn_Wait_ev4_kill_player_dead_vehicle(ctx); }
DECOMP_FUNC(00769530) { decomp::BroLvl_buchholz_Call(ctx); }
DECOMP_FUNC(0077EF40) { decomp::BroLvl_buchholz_GetEntArrayFirst_WaitTill_ev2_player_trigger_spawn_mg4(ctx); }
DECOMP_FUNC(0077F010) { decomp::BroLvl_buchholz_Wait_EndOn(ctx); }
DECOMP_FUNC(00781B60) { decomp::Bro_buchholz_event3__KillMg42GuySpawner(ctx); }
DECOMP_FUNC(00782C10) { decomp::BroLvl_buchholz_GetEntArrayFirst_WaitTill_event8_start(ctx); }
DECOMP_FUNC(00785890) { decomp::BroLvl_buchholz_HashMapFindOrInsertB_SpawnPathFollowers_ev4_final_wave_guys(ctx); }
