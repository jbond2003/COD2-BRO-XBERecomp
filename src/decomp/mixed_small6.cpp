// Small free functions of the engine (ngl matrices and lights, particle actions, bounds), game script builtins, hud
// components and the CRT qsort (a1).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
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
// repe cmpsb: bytes compared while equal and ecx is not 0; z is 0 when the last pair was equal (kept when ecx was 0)
inline void RepeCmpsb(X86Context& c, uint32_t& z) {
    const int32_t d = c.df ? -1 : 1;
    while (c.ecx) {
        const uint8_t x = R8(c.esi), y = R8(c.edi);
        c.esi += d;
        c.edi += d;
        c.ecx--;
        z = x == y ? 0u : 1u;
        if (z) break;
    }
}

// GScr_SetDvarTimer: a timer slot (the first argument's index into 0x94cc88, 0x7c bytes each) set from the time in seconds given: an error (0x2a93d0 with 0x8323c0 or 0x8323ac) when not above 0 or above the constant at 0x83eb3c, then +0x20 its +0x1c, +0x24 the level time (0x98540c) and +0x28 the time times 1000 (0x83eb9c) plus 0.5 (0x83eb24), truncated
void GScr_SetDvarTimer(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002F5F90 mov eax, [esp+0x04]
    c.xmm[1] = X86Xmm{};  // 002F5F94 xorps xmm1, xmm1
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002F5F97 movss xmm0, dword ptr [esp+0x08]
    Push(c, c.esi);  // 002F5F9D push esi
    c.esi = R32(c.eax);  // 002F5F9E mov esi, [eax]
    c.esi = uint32_t(int32_t(c.esi) * int32_t(0x7Cu));  // 002F5FA0 imul esi, esi, 0x7C
    c.esi = c.esi + 0x94CC88u;  // 002F5FA3 add esi, 0x94CC88
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {  // 002F5FAC jb 0x002F5FBF
        x87_push(c, double(F(c.esp + 0xCu)));  // 002F5FAE fld [esp+0x0C]
        c.esp = c.esp - 0x8u;  // 002F5FB2 sub esp, 0x08
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002F5FB5 fstp [esp]
        Push(c, 0x8323C0u);  // 002F5FB8 push 0x8323C0
        goto loc_002F5FD7;  // 002F5FBD jmp 0x002F5FD7
    }
    if (!(c.xmm[0].f[0] > F(0x83EB3Cu))) goto loc_002F5FE5;  // 002F5FC6 jbe 0x002F5FE5
    x87_push(c, double(F(c.esp + 0xCu)));  // 002F5FC8 fld [esp+0x0C]
    c.esp = c.esp - 0x8u;  // 002F5FCC sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002F5FCF fstp [esp]
    Push(c, 0x8323ACu);  // 002F5FD2 push 0x8323AC
loc_002F5FD7:
    CallAt(c, 0x002A93D0, 0x002F5FDC);  // 002F5FD7 call 0x002A93D0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002F5FDC movss xmm0, dword ptr [esp+0x18]
    c.esp = c.esp + 0xCu;  // 002F5FE2 add esp, 0x0C
loc_002F5FE5:
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 002F5FE5 mulss xmm0, [0x0083EB9C]
    c.eax = R32(c.esi + 0x1Cu);  // 002F5FED mov eax, [esi+0x1C]
    c.ecx = R32(0x98540Cu);  // 002F5FF0 mov ecx, [0x0098540C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB24u);  // 002F5FF6 addss xmm0, [0x0083EB24]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002F5FFE cvttss2si edx, xmm0
    W32(c.esi + 0x24u, c.ecx);  // 002F6002 mov [esi+0x24], ecx
    W32(c.esi + 0x28u, c.edx);  // 002F6005 mov [esi+0x28], edx
    W32(c.esi + 0x20u, c.eax);  // 002F6008 mov [esi+0x20], eax
    c.esi = Pop(c);  // 002F600B pop esi
    return Ret(c);  // 002F600C ret
}

// HudCompGrenadeCook_Update: the grenade cook hud component's update (0x3166a0): its two pictures' colours (+0x5c, +0x60 methods, 0.45 and 0.6 alpha) by whether it is shown, and its meter's fill (+0x9c, +0xb0 methods) from the cook time against the fuse (x87, the constants at 0x83ee10 and 0x83ec64)
void HudCompGrenadeCook_Update(X86Context& c) {
    uint32_t ua = 0;
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00319030 movss xmm0, dword ptr [esp+0x08]
    c.esp = c.esp - 0x8u;  // 00319036 sub esp, 0x08
    Push(c, c.ebx);  // 00319039 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x10u)));  // 0031903A mov bl, byte ptr [esp+0x10]
    Push(c, c.esi);  // 0031903E push esi
    c.esi = c.ecx;  // 0031903F mov esi, ecx
    c.edx = R32(c.esi + 0x8u);  // 00319041 mov edx, [esi+0x08]
    Push(c, c.edi);  // 00319044 push edi
    SetLow8(c.eax, (c.ebx & 0xFF));  // 00319045 mov al, bl
    CallAt(c, 0x003166A0, 0x0031904C);  // 00319047 call 0x003166A0
    ua = (c.ebx & 0xFF);
    Push(c, 0x3F19999Au);  // 0031904E push 0x3F19999A
    if (ua != 0) {  // 00319053 jz 0x00319076
        c.ecx = R32(c.esi + 0xCu);  // 00319055 mov ecx, [esi+0x0C]
        c.eax = R32(c.ecx);  // 00319058 mov eax, [ecx]
        Push(c, 0x3EE66667u);  // 0031905A push 0x3EE66667
        CallAt(c, R32(c.eax + 0x5Cu), 0x00319062);  // 0031905F call [eax+0x5C]
        c.ecx = R32(c.esi + 0x10u);  // 00319062 mov ecx, [esi+0x10]
        c.edx = R32(c.ecx);  // 00319065 mov edx, [ecx]
        Push(c, 0x3F19999Au);  // 00319067 push 0x3F19999A
        Push(c, 0x3EE66667u);  // 0031906C push 0x3EE66667
        CallAt(c, R32(c.edx + 0x5Cu), 0x00319074);  // 00319071 call [edx+0x5C]
        goto loc_0031908B;  // 00319074 jmp 0x0031908B
    }
    c.ecx = R32(c.esi + 0x10u);  // 00319076 mov ecx, [esi+0x10]
    c.eax = R32(c.ecx);  // 00319079 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x60u), 0x0031907E);  // 0031907B call [eax+0x60]
    c.ecx = R32(c.esi + 0xCu);  // 0031907E mov ecx, [esi+0x0C]
    c.edx = R32(c.ecx);  // 00319081 mov edx, [ecx]
    Push(c, 0x3F19999Au);  // 00319083 push 0x3F19999A
    CallAt(c, R32(c.edx + 0x60u), 0x0031908B);  // 00319088 call [edx+0x60]
loc_0031908B:
    c.ecx = R32(c.esi + 0x8u);  // 0031908B mov ecx, [esi+0x08]
    c.eax = R32(c.esi + 0xCu);  // 0031908E mov eax, [esi+0x0C]
    c.edx = R32(c.ecx);  // 00319091 mov edx, [ecx]
    c.ebx = R32(c.eax);  // 00319093 mov ebx, [eax]
    c.edi = c.ecx;  // 00319095 mov edi, ecx
    CallAt(c, R32(c.edx + 0x9Cu), 0x0031909D);  // 00319097 call [edx+0x9C]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0031909D fstp [esp+0x0C]
    c.eax = R32(c.edi);  // 003190A1 mov eax, [edi]
    c.ecx = c.edi;  // 003190A3 mov ecx, edi
    CallAt(c, R32(c.eax + 0xB0u), 0x003190AB);  // 003190A5 call [eax+0xB0]
    { uint32_t ea = (uint32_t)(0x83EE10u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 003190AB fmul [0x0083EE10]
    Push(c, c.ecx);  // 003190B1 push ecx
    c.ecx = R32(c.esi + 0xCu);  // 003190B2 mov ecx, [esi+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 003190B5 fsubr [esp+0x10]
    FstpF(c, c.esp);  // 003190B9 fstp [esp]
    CallAt(c, R32(c.ebx + 0x80u), 0x003190C2);  // 003190BC call [ebx+0x80]
    c.ecx = R32(c.esi + 0x8u);  // 003190C2 mov ecx, [esi+0x08]
    c.edx = R32(c.esi + 0x10u);  // 003190C5 mov edx, [esi+0x10]
    c.eax = R32(c.ecx);  // 003190C8 mov eax, [ecx]
    c.ebx = R32(c.edx);  // 003190CA mov ebx, [edx]
    c.edi = c.ecx;  // 003190CC mov edi, ecx
    CallAt(c, R32(c.eax + 0xB0u), 0x003190D4);  // 003190CE call [eax+0xB0]
    { uint32_t ea = (uint32_t)(0x83EE08u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 003190D4 fmul [0x0083EE08]
    c.edx = R32(c.edi);  // 003190DA mov edx, [edi]
    c.ecx = c.edi;  // 003190DC mov ecx, edi
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 003190DE fstp [esp+0x0C]
    CallAt(c, R32(c.edx + 0x9Cu), 0x003190E8);  // 003190E2 call [edx+0x9C]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 003190E8 fadd [esp+0x0C]
    Push(c, c.ecx);  // 003190EC push ecx
    c.ecx = R32(c.esi + 0x10u);  // 003190ED mov ecx, [esi+0x10]
    FstpF(c, c.esp);  // 003190F0 fstp [esp]
    CallAt(c, R32(c.ebx + 0x80u), 0x003190F9);  // 003190F3 call [ebx+0x80]
    c.edi = Pop(c);  // 003190F9 pop edi
    c.esi = Pop(c);  // 003190FA pop esi
    c.ebx = Pop(c);  // 003190FB pop ebx
    c.esp = c.esp + 0x8u;  // 003190FC add esp, 0x08
    return Ret(c, 0x8);  // 003190FF ret 0x08
}

// InGameScreens_LayoutOverlay: the dialog overlay's layout for the button count given: its buttons' sizes (+0xc4 method) and the overlay's height set (+0x7c method, 320 wide) from the count, with the line spacing constants at 0x83ecb0, 0x83edc0 and 0x83edb8 (x87)
void InGameScreens_LayoutOverlay(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 00313E40 sub esp, 0x08
    ua = (c.eax & 0xFF);
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x44u)));  // 00313E45 mov al, byte ptr [esi+0x44]
    if (ua != 0) {  // 00313E48 jz 0x00313E4E
        SetLow8(c.eax, (c.eax & 0xFF) | 0x10u);  // 00313E4A or al, 0x10
        goto loc_00313E50;  // 00313E4C jmp 0x00313E50
    }
    SetLow8(c.eax, (c.eax & 0xFF) & 0xEFu);  // 00313E4E and al, 0xEF
loc_00313E50:
    W8(c.esi + 0x44u, uint8_t((c.eax & 0xFF)));  // 00313E50 mov byte ptr [esi+0x44], al
    c.eax = 0u;  // 00313E53 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x44u)));  // 00313E55 mov al, byte ptr [esi+0x44]
    c.eax = c.eax >> 2u;  // 00313E58 shr eax, 0x02
    if (((c.eax & 0xFF) & 0x1u) == 0) {  // 00313E5D jnz 0x00313F11
        c.ecx = R32(c.esi + 0x28u);  // 00313E63 mov ecx, [esi+0x28]
        c.edx = R32(c.ecx);  // 00313E66 mov edx, [ecx]
        Push(c, c.ebx);  // 00313E68 push ebx
        Push(c, c.ebp);  // 00313E69 push ebp
        Push(c, c.edi);  // 00313E6A push edi
        c.edi = 0u;  // 00313E6B xor edi, edi
        CallAt(c, R32(c.edx + 0xC4u), 0x00313E73);  // 00313E6D call [edx+0xC4]
        if (int32_t(c.eax) > 0) {  // 00313E75 jle 0x00313E85
            c.ecx = R32(c.esi + 0x28u);  // 00313E77 mov ecx, [esi+0x28]
            c.eax = R32(c.ecx);  // 00313E7A mov eax, [ecx]
            CallAt(c, R32(c.eax + 0xC4u), 0x00313E82);  // 00313E7C call [eax+0xC4]
            c.edi = c.eax;  // 00313E82 mov edi, eax
            c.edi = c.edi + 1u;  // 00313E84 inc edi
        }
        c.ecx = R32(c.esi + 0x2Cu);  // 00313E85 mov ecx, [esi+0x2C]
        c.edx = R32(c.ecx);  // 00313E88 mov edx, [ecx]
        CallAt(c, R32(c.edx + 0xC4u), 0x00313E90);  // 00313E8A call [edx+0xC4]
        c.ecx = R32(c.esi + 0x28u);  // 00313E90 mov ecx, [esi+0x28]
        c.ebp = c.eax;  // 00313E93 mov ebp, eax
        c.eax = R32(c.ecx);  // 00313E95 mov eax, [ecx]
        c.ebx = 0u;  // 00313E97 xor ebx, ebx
        CallAt(c, R32(c.eax + 0xC4u), 0x00313E9F);  // 00313E99 call [eax+0xC4]
        if (int32_t(c.eax) > 0) {  // 00313EA1 jle 0x00313EB1
            c.ecx = R32(c.esi + 0x28u);  // 00313EA3 mov ecx, [esi+0x28]
            c.edx = R32(c.ecx);  // 00313EA6 mov edx, [ecx]
            CallAt(c, R32(c.edx + 0xC4u), 0x00313EAE);  // 00313EA8 call [edx+0xC4]
            c.ebx = c.eax;  // 00313EAE mov ebx, eax
            c.ebx = c.ebx + 1u;  // 00313EB0 inc ebx
        }
        c.eax = R32(c.esp + 0x18u);  // 00313EB1 mov eax, [esp+0x18]
        c.ecx = R32(c.esi + 0x2Cu);  // 00313EB5 mov ecx, [esi+0x2C]
        c.ebp = c.ebp + c.ebx;  // 00313EB8 add ebp, ebx
        c.ebp = c.ebp + c.eax;  // 00313EBA add ebp, eax
        c.eax = R32(c.ecx);  // 00313EBC mov eax, [ecx]
        W32(c.esp + 0x18u, c.ebp);  // 00313EBE mov [esp+0x18], ebp
        { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00313EC2 fild [esp+0x18]
        c.edx = c.edi + c.edi * 4 + 0x3Cu;  // 00313EC6 lea edx, [edi+edi*4+0x3C]
        c.edx = c.edx << 2u;  // 00313ECA shl edx, 0x02
        W32(c.esp + 0x18u, c.edx);  // 00313ECD mov [esp+0x18], edx
        { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00313ED1 fadd [0x0083ECB0]
        Push(c, c.ecx);  // 00313ED7 push ecx
        { uint32_t ea = (uint32_t)(0x83EDC0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00313ED8 fmul [0x0083EDC0]
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST(c, 0); }  // 00313EDE fst [esp+0x10]
        { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00313EE2 fild [esp+0x1C]
        { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (s - d)); x87_pop(c); }  // 00313EE6 fsubrp st1, st0
        FstpF(c, c.esp);  // 00313EE8 fstp [esp]
        Push(c, 0x43A00000u);  // 00313EEB push 0x43A00000
        CallAt(c, R32(c.eax + 0x7Cu), 0x00313EF3);  // 00313EF0 call [eax+0x7C]
        { uint32_t ea = (uint32_t)(0x83EDB8u); x87_push(c, kernel::G<double>(ea)); }  // 00313EF3 fld [0x0083EDB8]
        c.ecx = R32(c.esi + 0x28u);  // 00313EF9 mov ecx, [esi+0x28]
        { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 00313EFC fsub [esp+0x0C]
        c.eax = R32(c.ecx);  // 00313F00 mov eax, [ecx]
        Push(c, c.ecx);  // 00313F02 push ecx
        FstpF(c, c.esp);  // 00313F03 fstp [esp]
        Push(c, 0x43A00000u);  // 00313F06 push 0x43A00000
        CallAt(c, R32(c.eax + 0x7Cu), 0x00313F0E);  // 00313F0B call [eax+0x7C]
        c.edi = Pop(c);  // 00313F0E pop edi
        c.ebp = Pop(c);  // 00313F0F pop ebp
        c.ebx = Pop(c);  // 00313F10 pop ebx
    }
    c.esp = c.esp + 0x8u;  // 00313F11 add esp, 0x08
    return Ret(c, 0x4);  // 00313F14 ret 0x04
}

// Bounds_AddPoint4: an aligned 4-lane point (ecx) added to the bounds at eax (mins +0, maxs +0x10): each lane below the minimum or above the maximum moved out to it (packed compares and shuffles; lane 3 kept)
void Bounds_AddPoint4(X86Context& c) {
    Push(c, c.ebp);  // 00029380 push ebp
    c.ebp = c.esp;  // 00029381 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00029383 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00029386 sub esp, 0x10
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00029389 movaps xmm1, [eax]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0002938C movaps xmm0, [ecx]
    c.xmm[2] = c.xmm[1];  // 0002938F movaps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00029392 movaps [esp], xmm0
    { c.xmm[2].u[0] = sse_cmp(c.xmm[2].f[0], c.xmm[0].f[0], 2); }  // 00029396 cmpss xmm2, xmm0, 0x02
    W32(c.esp, c.xmm[2].u[0]);  // 0002939B movss [esp], xmm2
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000293A0 movaps xmm2, [esp]
    { c.edx = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 000293A4 movmskps edx, xmm2
    SetLow8(c.edx, (c.edx & 0xFF) ^ 0xFFu);  // 000293A7 xor dl, 0xFF
    if (((c.edx & 0xFF) & 0x1u) != 0) {  // 000293AD jz 0x000293BA
        { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 000293AF shufps xmm0, xmm1, 0x50
        { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[2]; c.xmm[0].u[3] = b.u[3]; }  // 000293B3 shufps xmm0, xmm1, 0xE8
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000293B7 movaps [eax], xmm0
    }
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000293BA movaps xmm1, [ecx]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000293BD movaps xmm0, [eax]
    c.xmm[2] = c.xmm[1];  // 000293C0 movaps xmm2, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[2].u[i] = sse_cmp(c.xmm[2].f[i], v.f[i], 1); }  // 000293C3 cmpps xmm2, xmm0, 0x01
    { c.edx = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 000293C7 movmskps edx, xmm2
    if (((c.edx & 0xFF) & 0x2u) != 0) {  // 000293CD jz 0x000293DD
        c.xmm[2] = c.xmm[0];  // 000293CF movaps xmm2, xmm0
        { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000293D2 shufps xmm2, xmm1, 0x50
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[3]; }  // 000293D6 shufps xmm2, xmm0, 0xE8
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000293DA movaps [eax], xmm2
    }
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000293DD movaps xmm1, [ecx]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000293E0 movaps xmm0, [eax]
    c.xmm[2] = c.xmm[1];  // 000293E3 movaps xmm2, xmm1
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) c.xmm[2].u[i] = sse_cmp(c.xmm[2].f[i], v.f[i], 1); }  // 000293E6 cmpps xmm2, xmm0, 0x01
    { c.edx = (uint32_t)((c.xmm[2].u[0] >> 31) | (c.xmm[2].u[1] >> 31) << 1 | (c.xmm[2].u[2] >> 31) << 2 | (c.xmm[2].u[3] >> 31) << 3); }  // 000293EA movmskps edx, xmm2
    if (((c.edx & 0xFF) & 0x4u) != 0) {  // 000293F0 jz 0x000293FD
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[3]; c.xmm[1].u[3] = b.u[3]; }  // 000293F2 shufps xmm1, xmm0, 0xFA
        { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[2]; }  // 000293F6 shufps xmm0, xmm1, 0x84
        { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000293FA movaps [eax], xmm0
    }
    { uint32_t ea = (uint32_t)(c.eax + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000293FD movaps xmm1, [eax+0x10]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00029401 movaps xmm0, [ecx]
    c.xmm[2] = c.xmm[0];  // 00029404 movaps xmm2, xmm0
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00029407 movaps [esp], xmm1
    { c.xmm[2].u[0] = sse_cmp(c.xmm[2].f[0], c.xmm[1].f[0], 2); }  // 0002940B cmpss xmm2, xmm1, 0x02
    W32(c.esp, c.xmm[2].u[0]);  // 00029410 movss [esp], xmm2
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00029415 movaps xmm1, [esp]
    { c.edx = (uint32_t)((c.xmm[1].u[0] >> 31) | (c.xmm[1].u[1] >> 31) << 1 | (c.xmm[1].u[2] >> 31) << 2 | (c.xmm[1].u[3] >> 31) << 3); }  // 00029419 movmskps edx, xmm1
    SetLow8(c.edx, (c.edx & 0xFF) ^ 0xFFu);  // 0002941C xor dl, 0xFF
    if (((c.edx & 0xFF) & 0x1u) != 0) {  // 00029422 jz 0x00029434
        { uint32_t ea = (uint32_t)(c.eax + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00029424 movaps xmm1, [eax+0x10]
        { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 00029428 shufps xmm0, xmm1, 0x50
        { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[2]; c.xmm[0].u[3] = b.u[3]; }  // 0002942C shufps xmm0, xmm1, 0xE8
        { uint32_t ea = (uint32_t)(c.eax + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00029430 movaps [eax+0x10], xmm0
    }
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00029434 movaps xmm1, [ecx]
    { uint32_t ea = (uint32_t)(c.eax + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00029437 movaps xmm0, [eax+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 0002943B cmpps xmm0, xmm1, 0x01
    { c.edx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 0002943F movmskps edx, xmm0
    if (((c.edx & 0xFF) & 0x2u) != 0) {  // 00029445 jz 0x0002945A
        { uint32_t ea = (uint32_t)(c.eax + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00029447 movaps xmm0, [eax+0x10]
        c.xmm[2] = c.xmm[0];  // 0002944B movaps xmm2, xmm0
        { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 0002944E shufps xmm2, xmm1, 0x50
        { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[3]; }  // 00029452 shufps xmm2, xmm0, 0xE8
        { uint32_t ea = (uint32_t)(c.eax + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00029456 movaps [eax+0x10], xmm2
    }
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0002945A movaps xmm1, [ecx]
    { uint32_t ea = (uint32_t)(c.eax + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0002945D movaps xmm0, [eax+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) c.xmm[0].u[i] = sse_cmp(c.xmm[0].f[i], v.f[i], 1); }  // 00029461 cmpps xmm0, xmm1, 0x01
    { c.ecx = (uint32_t)((c.xmm[0].u[0] >> 31) | (c.xmm[0].u[1] >> 31) << 1 | (c.xmm[0].u[2] >> 31) << 2 | (c.xmm[0].u[3] >> 31) << 3); }  // 00029465 movmskps ecx, xmm0
    if (((c.ecx & 0xFF) & 0x4u) != 0) {  // 0002946B jz 0x0002947D
        { uint32_t ea = (uint32_t)(c.eax + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0002946D movaps xmm0, [eax+0x10]
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[3]; c.xmm[1].u[3] = b.u[3]; }  // 00029471 shufps xmm1, xmm0, 0xFA
        { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[2]; }  // 00029475 shufps xmm0, xmm1, 0x84
        { uint32_t ea = (uint32_t)(c.eax + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00029479 movaps [eax+0x10], xmm0
    }
    c.esp = c.ebp;  // 0002947D mov esp, ebp
    c.ebp = Pop(c);  // 0002947F pop ebp
    return Ret(c);  // 00029480 ret
}

// GScr_SetEntityHealthFraction: an entity handle's health from a fraction: above the constant at 0x83eb20 it is clamped to it; not above 0 an error (0x2a93d0, 0x832168, the value as a double, the +0x224 name and the classname +0x264 or 0x832314); then +0x350 = max(1, trunc(max health * fraction + 0.5)), the max health being the client's +0x580 or the entity's +0x354; an error (0x832110) instead when that is not above 0
void GScr_SetEntityHealthFraction(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA830 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA834 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA836 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA958;  // 002FA840 jnl 0x002FA958
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA846 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA84D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA958;  // 002FA852 jnz 0x002FA958
    Push(c, c.esi);  // 002FA858 push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002FA859 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_002FA957;  // 002FA862 jz 0x002FA957
    LoadSS(c, 1, R32(0x83EB20u));  // 002FA868 movss xmm1, dword ptr [0x0083EB20]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002FA870 movss xmm0, dword ptr [esp+0x0C]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 002FA879 jbe 0x002FA883
        W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 002FA87B movss [esp+0x0C], xmm1
        goto loc_002FA8D1;  // 002FA881 jmp 0x002FA8D1
    }
    c.xmm[1] = X86Xmm{};  // 002FA883 xorps xmm1, xmm1
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_002FA8D7;  // 002FA889 jb 0x002FA8D7
    c.eax = R32(c.esi + 0x264u);  // 002FA88B mov eax, [esi+0x264]
    if (c.eax == 0) goto loc_002FA8AD;  // 002FA893 jz 0x002FA8AD
    c.eax = c.eax + 0x6u;  // 002FA895 add eax, 0x06
    if (c.eax == 0) goto loc_002FA8AD;  // 002FA898 jz 0x002FA8AD
    c.eax = R32(c.esi + 0x264u);  // 002FA89A mov eax, [esi+0x264]
    if (c.eax != 0) {  // 002FA8A2 jz 0x002FA8A9
        c.eax = c.eax + 0x6u;  // 002FA8A4 add eax, 0x06
        goto loc_002FA8B2;  // 002FA8A7 jmp 0x002FA8B2
    }
    c.eax = 0u;  // 002FA8A9 xor eax, eax
    goto loc_002FA8B2;  // 002FA8AB jmp 0x002FA8B2
loc_002FA8AD:
    c.eax = 0x832314u;  // 002FA8AD mov eax, 0x832314
loc_002FA8B2:
    c.ecx = R32(c.esi + 0x224u);  // 002FA8B2 mov ecx, [esi+0x224]
    x87_push(c, double(F(c.esp + 0xCu)));  // 002FA8B8 fld [esp+0x0C]
    Push(c, c.eax);  // 002FA8BC push eax
    Push(c, c.ecx);  // 002FA8BD push ecx
    c.esp = c.esp - 0x8u;  // 002FA8BE sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 002FA8C1 fstp [esp]
    Push(c, 0x832168u);  // 002FA8C4 push 0x832168
    CallAt(c, 0x002A93D0, 0x002FA8CE);  // 002FA8C9 call 0x002A93D0
    c.esp = c.esp + 0x14u;  // 002FA8CE add esp, 0x14
loc_002FA8D1:
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002FA8D1 movss xmm0, dword ptr [esp+0x0C]
loc_002FA8D7:
    c.eax = R32(c.esi + 0x23Cu);  // 002FA8D7 mov eax, [esi+0x23C]
    if (c.eax != 0) {  // 002FA8DF jz 0x002FA8EB
        c.xmm[1].f[0] = float(int32_t(R32(c.eax + 0x580u)));  // 002FA8E1 cvtsi2ss xmm1, [eax+0x580]
        goto loc_002FA8F9;  // 002FA8E9 jmp 0x002FA8F9
    }
    c.eax = R32(c.esi + 0x354u);  // 002FA8EB mov eax, [esi+0x354]
    if (int32_t(c.eax) <= 0) goto loc_002FA91B;  // 002FA8F3 jle 0x002FA91B
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 002FA8F5 cvtsi2ss xmm1, eax
loc_002FA8F9:
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002FA8F9 mulss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(0x83EB24u);  // 002FA8FD addss xmm1, [0x0083EB24]
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 002FA905 cvttss2si eax, xmm1
    if (int32_t(c.eax) < int32_t(0x1u)) {  // 002FA90C jnl 0x002FA913
        c.eax = 0x1u;  // 002FA90E mov eax, 0x01
    }
    W32(c.esi + 0x350u, c.eax);  // 002FA913 mov [esi+0x350], eax
    c.esi = Pop(c);  // 002FA919 pop esi
    return Ret(c);  // 002FA91A ret
loc_002FA91B:
    c.eax = R32(c.esi + 0x264u);  // 002FA91B mov eax, [esi+0x264]
    if (c.eax == 0) goto loc_002FA93D;  // 002FA923 jz 0x002FA93D
    c.eax = c.eax + 0x6u;  // 002FA925 add eax, 0x06
    if (c.eax == 0) goto loc_002FA93D;  // 002FA928 jz 0x002FA93D
    c.eax = R32(c.esi + 0x264u);  // 002FA92A mov eax, [esi+0x264]
    if (c.eax != 0) {  // 002FA932 jz 0x002FA939
        c.eax = c.eax + 0x6u;  // 002FA934 add eax, 0x06
        goto loc_002FA942;  // 002FA937 jmp 0x002FA942
    }
    c.eax = 0u;  // 002FA939 xor eax, eax
    goto loc_002FA942;  // 002FA93B jmp 0x002FA942
loc_002FA93D:
    c.eax = 0x832314u;  // 002FA93D mov eax, 0x832314
loc_002FA942:
    c.esi = R32(c.esi + 0x224u);  // 002FA942 mov esi, [esi+0x224]
    Push(c, c.eax);  // 002FA948 push eax
    Push(c, c.esi);  // 002FA949 push esi
    Push(c, 0x832110u);  // 002FA94A push 0x832110
    CallAt(c, 0x002A93D0, 0x002FA954);  // 002FA94F call 0x002A93D0
    c.esp = c.esp + 0xCu;  // 002FA954 add esp, 0x0C
loc_002FA957:
    c.esi = Pop(c);  // 002FA957 pop esi
loc_002FA958:
    return Ret(c);  // 002FA958 ret
}

// UIPanel_BuildTransform: a panel node's transform (four rows) from its position, size and the zero vector at 0x922eb8, each row through 0x316480
void UIPanel_BuildTransform(X86Context& c) {
    Push(c, c.ebp);  // 00321430 push ebp
    c.ebp = c.esp;  // 00321431 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00321433 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 00321436 sub esp, 0x28
    LoadSS(c, 0, R32(0x922EB8u));  // 00321439 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebx);  // 00321441 push ebx
    c.ebx = R32(c.ebp + 0xCu);  // 00321442 mov ebx, [ebp+0x0C]
    Push(c, c.edi);  // 00321445 push edi
    c.ecx = c.esi;  // 00321446 mov ecx, esi
    c.eax = c.ebx;  // 00321448 mov eax, ebx
    c.edi = c.esp + 0x14u;  // 0032144A lea edi, [esp+0x14]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0032144E movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00321454 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0032145A movss [esp+0x1C], xmm0
    CallAt(c, 0x00316480, 0x00321465);  // 00321460 call 0x00316480
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 00321465 movss xmm1, dword ptr [esp+0x1C]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0032146B movss xmm0, dword ptr [esp+0x14]
    c.eax = R32(c.ebp + 0x8u);  // 00321471 mov eax, [ebp+0x08]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00321474 movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0032147A movss xmm1, dword ptr [esp+0x18]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00321480 movss [esp+0x2C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00321486 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0032148C movss [esp+0x24], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00321492 movaps xmm0, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00321497 movups [eax], xmm0
    c.ecx = c.esi;  // 0032149A mov ecx, esi
    c.eax = c.ebx;  // 0032149C mov eax, ebx
    CallAt(c, 0x00316480, 0x003214A3);  // 0032149E call 0x00316480
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 003214A3 movss xmm1, dword ptr [esp+0x1C]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 003214A9 movss xmm0, dword ptr [esp+0x14]
    c.ecx = R32(c.ebp + 0x8u);  // 003214AF mov ecx, [ebp+0x08]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 003214B2 movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 003214B8 movss xmm1, dword ptr [esp+0x18]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 003214BE movss [esp+0x2C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 003214C4 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 003214CA movss [esp+0x24], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 003214D0 movaps xmm0, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 003214D5 movaps [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 003214DA mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x24u);  // 003214DE mov eax, [esp+0x24]
    c.ecx = c.ecx + 0x10u;  // 003214E2 add ecx, 0x10
    W32(c.ecx, c.edx);  // 003214E5 mov [ecx], edx
    c.edx = R32(c.esp + 0x28u);  // 003214E7 mov edx, [esp+0x28]
    W32(c.ecx + 0x4u, c.eax);  // 003214EB mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x2Cu);  // 003214EE mov eax, [esp+0x2C]
    W32(c.ecx + 0x8u, c.edx);  // 003214F2 mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 003214F5 mov [ecx+0x0C], eax
    c.ecx = c.esi;  // 003214F8 mov ecx, esi
    c.eax = c.ebx;  // 003214FA mov eax, ebx
    CallAt(c, 0x00316480, 0x00321501);  // 003214FC call 0x00316480
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 00321501 movss xmm1, dword ptr [esp+0x1C]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00321507 movss xmm0, dword ptr [esp+0x14]
    c.ecx = R32(c.ebp + 0x8u);  // 0032150D mov ecx, [ebp+0x08]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00321510 movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00321516 movss xmm1, dword ptr [esp+0x18]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0032151C movss [esp+0x2C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00321522 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00321528 movss [esp+0x24], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0032152E movaps xmm0, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00321533 movaps [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 00321538 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x24u);  // 0032153C mov eax, [esp+0x24]
    c.ecx = c.ecx + 0x20u;  // 00321540 add ecx, 0x20
    W32(c.ecx, c.edx);  // 00321543 mov [ecx], edx
    c.edx = R32(c.esp + 0x28u);  // 00321545 mov edx, [esp+0x28]
    W32(c.ecx + 0x4u, c.eax);  // 00321549 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x2Cu);  // 0032154C mov eax, [esp+0x2C]
    W32(c.ecx + 0x8u, c.edx);  // 00321550 mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 00321553 mov [ecx+0x0C], eax
    c.ecx = c.esi;  // 00321556 mov ecx, esi
    c.eax = c.ebx;  // 00321558 mov eax, ebx
    CallAt(c, 0x00316480, 0x0032155F);  // 0032155A call 0x00316480
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0032155F movss xmm1, dword ptr [esp+0x1C]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00321565 movss xmm0, dword ptr [esp+0x14]
    c.ecx = R32(c.ebp + 0x8u);  // 0032156B mov ecx, [ebp+0x08]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0032156E movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00321574 movss xmm1, dword ptr [esp+0x18]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0032157A movss [esp+0x2C], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00321580 movss [esp+0x24], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00321586 movss [esp+0x20], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0032158C movaps xmm0, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00321591 movaps [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 00321596 mov edx, [esp+0x20]
    c.ecx = c.ecx + 0x30u;  // 0032159A add ecx, 0x30
    W32(c.ecx, c.edx);  // 0032159D mov [ecx], edx
    c.eax = R32(c.esp + 0x24u);  // 0032159F mov eax, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 003215A3 mov edx, [esp+0x28]
    W32(c.ecx + 0x4u, c.eax);  // 003215A7 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x2Cu);  // 003215AA mov eax, [esp+0x2C]
    W32(c.ecx + 0x8u, c.edx);  // 003215AE mov [ecx+0x08], edx
    c.edi = Pop(c);  // 003215B1 pop edi
    W32(c.ecx + 0xCu, c.eax);  // 003215B2 mov [ecx+0x0C], eax
    c.ebx = Pop(c);  // 003215B5 pop ebx
    c.esp = c.ebp;  // 003215B6 mov esp, ebp
    c.ebp = Pop(c);  // 003215B8 pop ebp
    return Ret(c);  // 003215B9 ret
}

// HudCompGrenadeCook_Setup: the grenade cook component's pictures (the names at 0x82dd.., through 0x321650) and its meter set up: sizes, positions and colours (their +0x78, +0x8c, +0x9c, +0xa0 methods) with the x87 layout constants
void HudCompGrenadeCook_Setup(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 00324330 sub esp, 0x08
    Push(c, c.ebx);  // 00324333 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 00324334 mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 00324338 push ebp
    Push(c, c.esi);  // 00324339 push esi
    Push(c, c.edi);  // 0032433A push edi
    c.edi = c.ecx;  // 0032433B mov edi, ecx
    Push(c, 0x82DE68u);  // 0032433D push 0x82DE68
    c.eax = c.ebx;  // 00324342 mov eax, ebx
    c.esi = c.edi + 0x8u;  // 00324344 lea esi, [edi+0x08]
    CallAt(c, 0x00321650, 0x0032434C);  // 00324347 call 0x00321650
    W32(c.esi, c.eax);  // 0032434C mov [esi], eax
    Push(c, 0x82DE58u);  // 0032434E push 0x82DE58
    c.eax = c.ebx;  // 00324353 mov eax, ebx
    CallAt(c, 0x00321650, 0x0032435A);  // 00324355 call 0x00321650
    W32(c.edi + 0xCu, c.eax);  // 0032435A mov [edi+0x0C], eax
    Push(c, 0x82DE48u);  // 0032435D push 0x82DE48
    c.eax = c.ebx;  // 00324362 mov eax, ebx
    CallAt(c, 0x00321650, 0x00324369);  // 00324364 call 0x00321650
    W32(c.edi + 0x10u, c.eax);  // 00324369 mov [edi+0x10], eax
    Push(c, 0x82DE38u);  // 0032436C push 0x82DE38
    c.eax = c.ebx;  // 00324371 mov eax, ebx
    CallAt(c, 0x00321650, 0x00324378);  // 00324373 call 0x00321650
    W32(c.edi + 0x14u, c.eax);  // 00324378 mov [edi+0x14], eax
    Push(c, 0x82DE28u);  // 0032437B push 0x82DE28
    c.eax = c.ebx;  // 00324380 mov eax, ebx
    CallAt(c, 0x00321650, 0x00324387);  // 00324382 call 0x00321650
    W32(c.edi + 0x18u, c.eax);  // 00324387 mov [edi+0x18], eax
    Push(c, 0x82DE18u);  // 0032438A push 0x82DE18
    c.eax = c.ebx;  // 0032438F mov eax, ebx
    CallAt(c, 0x00321650, 0x00324396);  // 00324391 call 0x00321650
    W32(c.edi + 0x1Cu, c.eax);  // 00324396 mov [edi+0x1C], eax
    Push(c, 0x82DE08u);  // 00324399 push 0x82DE08
    c.eax = c.ebx;  // 0032439E mov eax, ebx
    CallAt(c, 0x00321650, 0x003243A5);  // 003243A0 call 0x00321650
    W32(c.edi + 0x20u, c.eax);  // 003243A5 mov [edi+0x20], eax
    c.edx = R32(c.eax);  // 003243A8 mov edx, [eax]
    c.ecx = c.eax;  // 003243AA mov ecx, eax
    CallAt(c, R32(c.edx + 0x9Cu), 0x003243B2);  // 003243AC call [edx+0x9C]
    x87_push(c, double(F(0x83EC64u)));  // 003243B2 fld [0x0083EC64]
    c.ecx = R32(c.edi + 0x20u);  // 003243B8 mov ecx, [edi+0x20]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 003243BB fsub st0, st1
    c.eax = R32(c.ecx);  // 003243BD mov eax, [ecx]
    FstpF(c, c.esp + 0x14u);  // 003243BF fstp [esp+0x14]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 003243C3 fstp st0
    CallAt(c, R32(c.eax + 0xA0u), 0x003243CB);  // 003243C5 call [eax+0xA0]
    { uint32_t ea = (uint32_t)(0x83EED4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 003243CB fsubr [0x0083EED4]
    W32(c.esp + 0x1Cu, 0x6u);  // 003243D1 mov dword ptr [esp+0x1C], 0x06
    FstpF(c, c.esp + 0x10u);  // 003243D9 fstp [esp+0x10]
    c.ecx = c.ecx;  // 003243DD lea ecx, [ecx]
loc_003243E0:
    c.ecx = R32(c.esi);  // 003243E0 mov ecx, [esi]
    c.eax = R32(c.ecx);  // 003243E2 mov eax, [ecx]
    c.edx = c.ecx;  // 003243E4 mov edx, ecx
    c.ebp = R32(c.edx);  // 003243E6 mov ebp, [edx]
    c.ebx = c.ecx;  // 003243E8 mov ebx, ecx
    CallAt(c, R32(c.eax + 0xA0u), 0x003243F0);  // 003243EA call [eax+0xA0]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 003243F0 fadd [esp+0x10]
    c.edx = R32(c.ebx);  // 003243F4 mov edx, [ebx]
    Push(c, c.ecx);  // 003243F6 push ecx
    c.ecx = c.ebx;  // 003243F7 mov ecx, ebx
    FstpF(c, c.esp);  // 003243F9 fstp [esp]
    CallAt(c, R32(c.edx + 0x9Cu), 0x00324402);  // 003243FC call [edx+0x9C]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00324402 fadd [esp+0x18]
    Push(c, c.ecx);  // 00324406 push ecx
    c.ecx = R32(c.esi);  // 00324407 mov ecx, [esi]
    FstpF(c, c.esp);  // 00324409 fstp [esp]
    CallAt(c, R32(c.ebp + 0x8Cu), 0x00324412);  // 0032440C call [ebp+0x8C]
    c.ecx = R32(c.esi);  // 00324412 mov ecx, [esi]
    c.eax = R32(c.ecx);  // 00324414 mov eax, [ecx]
    Push(c, 0x42C80000u);  // 00324416 push 0x42C80000
    CallAt(c, R32(c.eax + 0x78u), 0x0032441E);  // 0032441B call [eax+0x78]
    c.eax = R32(c.esp + 0x1Cu);  // 0032441E mov eax, [esp+0x1C]
    c.esi = c.esi + 0x4u;  // 00324422 add esi, 0x04
    c.eax = c.eax - 1u;  // 00324425 dec eax
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.eax);  // 00324426 mov [esp+0x1C], eax
    if (ua != 0) goto loc_003243E0;  // 0032442A jnz 0x003243E0
    c.eax = R32(c.edi + 0x20u);  // 0032442C mov eax, [edi+0x20]
    c.ebx = R32(c.eax);  // 0032442F mov ebx, [eax]
    c.esi = c.eax;  // 00324431 mov esi, eax
    c.ecx = c.eax;  // 00324433 mov ecx, eax
    CallAt(c, R32(c.ebx + 0xA0u), 0x0032443B);  // 00324435 call [ebx+0xA0]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0032443B fadd [esp+0x10]
    c.edx = R32(c.esi);  // 0032443F mov edx, [esi]
    Push(c, c.ecx);  // 00324441 push ecx
    c.ecx = c.esi;  // 00324442 mov ecx, esi
    FstpF(c, c.esp);  // 00324444 fstp [esp]
    CallAt(c, R32(c.edx + 0x9Cu), 0x0032444D);  // 00324447 call [edx+0x9C]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0032444D fadd [esp+0x18]
    Push(c, c.ecx);  // 00324451 push ecx
    c.ecx = R32(c.edi + 0x20u);  // 00324452 mov ecx, [edi+0x20]
    FstpF(c, c.esp);  // 00324455 fstp [esp]
    CallAt(c, R32(c.ebx + 0x8Cu), 0x0032445E);  // 00324458 call [ebx+0x8C]
    c.edi = R32(c.edi + 0x20u);  // 0032445E mov edi, [edi+0x20]
    c.eax = R32(c.edi);  // 00324461 mov eax, [edi]
    Push(c, 0x42C80000u);  // 00324463 push 0x42C80000
    c.ecx = c.edi;  // 00324468 mov ecx, edi
    CallAt(c, R32(c.eax + 0x78u), 0x0032446D);  // 0032446A call [eax+0x78]
    c.edi = Pop(c);  // 0032446D pop edi
    c.esi = Pop(c);  // 0032446E pop esi
    c.ebp = Pop(c);  // 0032446F pop ebp
    c.ebx = Pop(c);  // 00324470 pop ebx
    c.esp = c.esp + 0x8u;  // 00324471 add esp, 0x08
    return Ret(c, 0x4);  // 00324474 ret 0x04
}

// HudCompTankIcon_Setup: the tank icon component's five pictures (the names 0x82dd6c..0x82dd3c through 0x321650) set up: sizes, positions and colours through their +0x8c, +0x9c, +0xa0 and +0xb4 methods with the x87 layout constants
void HudCompTankIcon_Setup(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x24u;  // 00324140 sub esp, 0x24
    Push(c, c.ebx);  // 00324143 push ebx
    Push(c, c.esi);  // 00324144 push esi
    Push(c, c.edi);  // 00324145 push edi
    c.edi = R32(c.esp + 0x34u);  // 00324146 mov edi, [esp+0x34]
    Push(c, 0x82DD6Cu);  // 0032414A push 0x82DD6C
    c.eax = c.edi;  // 0032414F mov eax, edi
    c.esi = c.ecx;  // 00324151 mov esi, ecx
    CallAt(c, 0x00321650, 0x00324158);  // 00324153 call 0x00321650
    W32(c.esi + 0x8u, c.eax);  // 00324158 mov [esi+0x08], eax
    Push(c, 0x82DD60u);  // 0032415B push 0x82DD60
    c.eax = c.edi;  // 00324160 mov eax, edi
    c.ebx = c.esi + 0xCu;  // 00324162 lea ebx, [esi+0x0C]
    CallAt(c, 0x00321650, 0x0032416A);  // 00324165 call 0x00321650
    W32(c.ebx, c.eax);  // 0032416A mov [ebx], eax
    Push(c, 0x82DD54u);  // 0032416C push 0x82DD54
    c.eax = c.edi;  // 00324171 mov eax, edi
    CallAt(c, 0x00321650, 0x00324178);  // 00324173 call 0x00321650
    W32(c.esi + 0x10u, c.eax);  // 00324178 mov [esi+0x10], eax
    Push(c, 0x82DD48u);  // 0032417B push 0x82DD48
    c.eax = c.edi;  // 00324180 mov eax, edi
    CallAt(c, 0x00321650, 0x00324187);  // 00324182 call 0x00321650
    W32(c.esi + 0x14u, c.eax);  // 00324187 mov [esi+0x14], eax
    Push(c, 0x82DD3Cu);  // 0032418A push 0x82DD3C
    c.eax = c.edi;  // 0032418F mov eax, edi
    CallAt(c, 0x00321650, 0x00324196);  // 00324191 call 0x00321650
    c.ecx = R32(c.esi + 0x8u);  // 00324196 mov ecx, [esi+0x08]
    W32(c.esi + 0x18u, c.eax);  // 00324199 mov [esi+0x18], eax
    c.eax = R32(c.ecx);  // 0032419C mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x9Cu), 0x003241A4);  // 0032419E call [eax+0x9C]
    FstpF(c, c.esp + 0xCu);  // 003241A4 fstp [esp+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 003241A8 mov ecx, [esi+0x08]
    c.edx = R32(c.ecx);  // 003241AB mov edx, [ecx]
    CallAt(c, R32(c.edx + 0xA0u), 0x003241B3);  // 003241AD call [edx+0xA0]
    FstpF(c, c.esp + 0x34u);  // 003241B3 fstp [esp+0x34]
    c.edi = 0u;  // 003241B7 xor edi, edi
    c.esp = c.esp;  // 003241B9 lea esp, [esp]
loc_003241C0:
    c.ecx = R32(c.ebx);  // 003241C0 mov ecx, [ebx]
    c.eax = R32(c.ecx);  // 003241C2 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x9Cu), 0x003241CA);  // 003241C4 call [eax+0x9C]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 003241CA fsubr [esp+0x0C]
    c.ecx = R32(c.ebx);  // 003241CE mov ecx, [ebx]
    c.edx = R32(c.ecx);  // 003241D0 mov edx, [ecx]
    FstpF(c, c.esp + c.edi + 0x10u);  // 003241D2 fstp [esp+edi*1+0x10]
    CallAt(c, R32(c.edx + 0xA0u), 0x003241DC);  // 003241D6 call [edx+0xA0]
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 003241DC fsubr [esp+0x34]
    c.edi = c.edi + 0x4u;  // 003241E0 add edi, 0x04
    c.ebx = c.ebx + 0x4u;  // 003241E3 add ebx, 0x04
    ua = c.edi; ub = 0x10u;
    FstpF(c, c.esp + c.edi + 0x1Cu);  // 003241E9 fstp [esp+edi*1+0x1C]
    if (int32_t(ua) < int32_t(ub)) goto loc_003241C0;  // 003241ED jl 0x003241C0
    c.ecx = R32(c.esi + 0x8u);  // 003241EF mov ecx, [esi+0x08]
    c.eax = R32(c.ecx);  // 003241F2 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0xB4u), 0x003241FA);  // 003241F4 call [eax+0xB4]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 003241FA fmul [0x0083EB24]
    c.edi = R32(c.esi + 0x8u);  // 00324200 mov edi, [esi+0x08]
    c.ebx = R32(c.edi);  // 00324203 mov ebx, [edi]
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 00324205 fsubr [esp+0x34]
    c.edx = c.ebx;  // 00324209 mov edx, ebx
    c.ecx = c.edi;  // 0032420B mov ecx, edi
    { uint32_t ea = (uint32_t)(0x83EED4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 0032420D fsubr [0x0083EED4]
    FstpF(c, c.esp + 0x34u);  // 00324213 fstp [esp+0x34]
    CallAt(c, R32(c.edx + 0xA0u), 0x0032421D);  // 00324217 call [edx+0xA0]
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0032421D fadd [esp+0x34]
    c.eax = R32(c.edi);  // 00324221 mov eax, [edi]
    Push(c, c.ecx);  // 00324223 push ecx
    c.ecx = c.edi;  // 00324224 mov ecx, edi
    FstpF(c, c.esp);  // 00324226 fstp [esp]
    CallAt(c, R32(c.eax + 0x9Cu), 0x0032422F);  // 00324229 call [eax+0x9C]
    x87_push(c, double(F(0x83EC64u)));  // 0032422F fld [0x0083EC64]
    Push(c, c.ecx);  // 00324235 push ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 00324236 fsub [esp+0x14]
    c.ecx = c.edi;  // 0032423A mov ecx, edi
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 0032423C faddp st1, st0
    FstpF(c, c.esp);  // 0032423E fstp [esp]
    CallAt(c, R32(c.ebx + 0x8Cu), 0x00324247);  // 00324241 call [ebx+0x8C]
    c.edi = c.esi + 0x1Cu;  // 00324247 lea edi, [esi+0x1C]
    c.ebx = 0u;  // 0032424A xor ebx, ebx
    c.esp = c.esp;  // 0032424C lea esp, [esp]
loc_00324250:
    c.ecx = R32(c.esi + 0x8u);  // 00324250 mov ecx, [esi+0x08]
    c.edx = R32(c.ecx);  // 00324253 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x9Cu), 0x0032425B);  // 00324255 call [edx+0x9C]
    { uint32_t ea = (uint32_t)(c.esp + c.ebx + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0032425B fsub [esp+ebx*1+0x10]
    FstpF(c, c.edi);  // 0032425F fstp [edi]
    c.ecx = R32(c.esi + 0x8u);  // 00324261 mov ecx, [esi+0x08]
    c.eax = R32(c.ecx);  // 00324264 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0xA0u), 0x0032426C);  // 00324266 call [eax+0xA0]
    { uint32_t ea = (uint32_t)(c.esp + c.ebx + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 0032426C fsub [esp+ebx*1+0x20]
    c.ecx = R32(c.edi - 0x10u);  // 00324270 mov ecx, [edi-0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 00324273 fst [esp+0x34]
    c.eax = R32(c.esp + 0x34u);  // 00324277 mov eax, [esp+0x34]
    FstpF(c, c.edi + 0x10u);  // 0032427B fstp [edi+0x10]
    c.edx = R32(c.ecx);  // 0032427E mov edx, [ecx]
    Push(c, c.eax);  // 00324280 push eax
    c.eax = R32(c.edi);  // 00324281 mov eax, [edi]
    Push(c, c.eax);  // 00324283 push eax
    CallAt(c, R32(c.edx + 0x8Cu), 0x0032428A);  // 00324284 call [edx+0x8C]
    c.ebx = c.ebx + 0x4u;  // 0032428A add ebx, 0x04
    c.edi = c.edi + 0x4u;  // 0032428D add edi, 0x04
    if (int32_t(c.ebx) < int32_t(0x10u)) goto loc_00324250;  // 00324293 jl 0x00324250
    c.edi = Pop(c);  // 00324295 pop edi
    W32(c.esi + 0x3Cu, 0x4u);  // 00324296 mov dword ptr [esi+0x3C], 0x04
    c.esi = Pop(c);  // 0032429D pop esi
    c.ebx = Pop(c);  // 0032429E pop ebx
    c.esp = c.esp + 0x24u;  // 0032429F add esp, 0x24
    return Ret(c, 0x4);  // 003242A2 ret 0x04
}

// HudCompWeaponName_Draw: the weapon name hud element's draw (its +0x10 method first): unless the hud is off (0x972610 bit 0x100000), the current weapon's (0x947fa4 below 0x95f4d4, enabled in 0x972940) name fading by the time since it changed (0x83eb90, 0x83eb94), its text set and drawn through its +0x78, +0x84, +0x88 and +0xd0 methods; an error (0x2a93d0) for a bad weapon
void HudCompWeaponName_Draw(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ecx);  // 00311430 push ecx
    Push(c, c.esi);  // 00311431 push esi
    c.esi = c.ecx;  // 00311432 mov esi, ecx
    c.eax = R32(c.esi);  // 00311434 mov eax, [esi]
    CallAt(c, R32(c.eax + 0x10u), 0x00311439);  // 00311436 call [eax+0x10]
    if ((c.eax & 0xFF) == 0) goto loc_00311593;  // 0031143B jz 0x00311593
    c.ecx = R32(0x94C23Cu);  // 00311441 mov ecx, [0x0094C23C]
    c.edx = R32(0x97253Cu);  // 00311447 mov edx, [0x0097253C]
    c.xmm[1] = X86Xmm{};  // 0031144D xorps xmm1, xmm1
    c.ecx = c.ecx - c.edx;  // 00311450 sub ecx, edx
    c.ecx = c.ecx + 0x708u;  // 00311452 add ecx, 0x708
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00311458 cvtsi2ss xmm0, ecx
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_003115A3;  // 0031145F jnbe 0x003115A3
    if ((R32(0x972610u) & 0x100000u) != 0) goto loc_003115A3;  // 0031146F jnz 0x003115A3
    c.eax = R32(0x947FA4u);  // 00311475 mov eax, [0x00947FA4]
    ua = c.eax;
    Push(c, c.ebx);  // 0031147C push ebx
    Push(c, c.edi);  // 0031147D push edi
    c.edi = R32(0x972ACCu);  // 0031147E mov edi, [0x00972ACC]
    if (int32_t(ua) < 0) goto loc_003114B1;  // 00311484 jl 0x003114B1
    if (int32_t(c.eax) >= int32_t(R32(0x95F4D4u))) goto loc_003114B1;  // 0031148C jnl 0x003114B1
    c.ecx = c.eax;  // 0031148E mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 00311490 and ecx, 0x1F
    c.edx = 0x1u;  // 00311493 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 00311498 shl edx, cl
    c.ecx = c.eax;  // 0031149A mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 0031149C sar ecx, 0x05
    if ((R32(c.ecx * 4 + 0x972940u) & c.edx) == 0) goto loc_003114B1;  // 003114A6 jz 0x003114B1
    c.edx = R32(0x95F4D8u);  // 003114A8 mov edx, [0x0095F4D8]
    c.edi = R32(c.edx + c.eax * 4);  // 003114AE mov edi, [edx+eax*4]
loc_003114B1:
    if (c.edi == 0) goto loc_00311598;  // 003114B3 jz 0x00311598
    if (R32(c.edi) == 0x0u) goto loc_00311598;  // 003114BC jz 0x00311598
    LoadSS(c, 1, R32(0x83EB90u));  // 003114C2 movss xmm1, dword ptr [0x0083EB90]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB94u);  // 003114CD mulss xmm0, [0x0083EB94]
    if (fa <= fb) {  // 003114D5 jnbe 0x003114DF
        LoadSS(c, 0, R32(0x83EB20u));  // 003114D7 movss xmm0, dword ptr [0x0083EB20]
    }
    c.ecx = R32(c.esi + 0x8u);  // 003114DF mov ecx, [esi+0x08]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 003114E2 movss [esp+0x0C], xmm0
    c.ebx = R32(c.esp + 0xCu);  // 003114E8 mov ebx, [esp+0x0C]
    W8(c.esi + 0x14u, uint8_t(0x0u));  // 003114EC mov byte ptr [esi+0x14], 0x00
    c.eax = R32(c.ecx);  // 003114F0 mov eax, [ecx]
    Push(c, c.ebx);  // 003114F2 push ebx
    CallAt(c, R32(c.eax + 0x88u), 0x003114F9);  // 003114F3 call [eax+0x88]
    c.ecx = R32(c.esi + 0xCu);  // 003114F9 mov ecx, [esi+0x0C]
    c.edx = R32(c.ecx);  // 003114FC mov edx, [ecx]
    Push(c, c.ebx);  // 003114FE push ebx
    CallAt(c, R32(c.edx + 0x78u), 0x00311502);  // 003114FF call [edx+0x78]
    c.eax = R32(c.edi);  // 00311502 mov eax, [edi]
    if (R32(c.esi + 0x10u) == c.eax) goto loc_00311591;  // 00311507 jz 0x00311591
    c.ecx = R32(c.edi + 0x90u);  // 0031150D mov ecx, [edi+0x90]
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0xC4u));  // 00311513 imul eax, eax, 0xC4
    if (uint32_t(R8(c.ecx)) != 0x0u) {  // 0031151C jz 0x0031153B
        c.edx = R32(c.eax + 0x976038u);  // 0031151E mov edx, [eax+0x976038]
        c.eax = R32(c.eax + 0x976034u);  // 00311524 mov eax, [eax+0x976034]
        Push(c, c.edx);  // 0031152A push edx
        Push(c, c.eax);  // 0031152B push eax
        Push(c, 0x82DDD8u);  // 0031152C push 0x82DDD8
        CallAt(c, 0x002A93D0, 0x00311536);  // 00311531 call 0x002A93D0
        c.esp = c.esp + 0xCu;  // 00311536 add esp, 0x0C
        goto loc_0031154F;  // 00311539 jmp 0x0031154F
    }
    c.ecx = R32(c.eax + 0x976034u);  // 0031153B mov ecx, [eax+0x976034]
    Push(c, c.ecx);  // 00311541 push ecx
    Push(c, 0x82DDD4u);  // 00311542 push 0x82DDD4
    CallAt(c, 0x002A93D0, 0x0031154C);  // 00311547 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 0031154C add esp, 0x08
loc_0031154F:
    c.ecx = R32(c.esi + 0x8u);  // 0031154F mov ecx, [esi+0x08]
    c.edx = R32(c.ecx);  // 00311552 mov edx, [ecx]
    Push(c, c.eax);  // 00311554 push eax
    CallAt(c, R32(c.edx + 0x78u), 0x00311558);  // 00311555 call [edx+0x78]
    c.ecx = R32(c.esi + 0x8u);  // 00311558 mov ecx, [esi+0x08]
    c.eax = R32(c.ecx);  // 0031155B mov eax, [ecx]
    CallAt(c, R32(c.eax + 0xD0u), 0x00311563);  // 0031155D call [eax+0xD0]
    { uint32_t ea = (uint32_t)(0x83EBB8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00311563 fadd [0x0083EBB8]
    c.ecx = R32(c.esi + 0xCu);  // 00311569 mov ecx, [esi+0x0C]
    x87_push(c, double(F(0x83EC7Cu)));  // 0031156C fld [0x0083EC7C]
    c.edx = R32(c.ecx);  // 00311572 mov edx, [ecx]
    Push(c, 0x43C08000u);  // 00311574 push 0x43C08000
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }  // 00311579 fsub st0, st1
    Push(c, 0x44084000u);  // 0031157B push 0x44084000
    Push(c, 0x43B68000u);  // 00311580 push 0x43B68000
    Push(c, c.ecx);  // 00311585 push ecx
    FstpF(c, c.esp);  // 00311586 fstp [esp]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00311589 fstp st0
    CallAt(c, R32(c.edx + 0x84u), 0x00311591);  // 0031158B call [edx+0x84]
loc_00311591:
    c.edi = Pop(c);  // 00311591 pop edi
    c.ebx = Pop(c);  // 00311592 pop ebx
loc_00311593:
    c.esi = Pop(c);  // 00311593 pop esi
    c.ecx = Pop(c);  // 00311594 pop ecx
    return Ret(c, 0x4);  // 00311595 ret 0x04
loc_00311598:
    c.edi = Pop(c);  // 00311598 pop edi
    c.ebx = Pop(c);  // 00311599 pop ebx
    W8(c.esi + 0x14u, uint8_t(0x1u));  // 0031159A mov byte ptr [esi+0x14], 0x01
    c.esi = Pop(c);  // 0031159E pop esi
    c.ecx = Pop(c);  // 0031159F pop ecx
    return Ret(c, 0x4);  // 003115A0 ret 0x04
loc_003115A3:
    W8(c.esi + 0x14u, uint8_t(0x1u));  // 003115A3 mov byte ptr [esi+0x14], 0x01
    c.esi = Pop(c);  // 003115A7 pop esi
    c.ecx = Pop(c);  // 003115A8 pop ecx
    return Ret(c, 0x4);  // 003115A9 ret 0x04
}

// GScr_GetActorThreatBias: an entity handle's actor (+0x244): a float from its team's bias bits (the team's bit through 0x1fa570 and 0x1fa510 over the three other teams) on the x87 stack; the constant at 0x83eafc for a bad handle or no actor
void GScr_GetActorThreatBias(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F9080 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F9084 mov eax, ecx
    c.esp = c.esp - 0x14u;  // 002F9086 sub esp, 0x14
    c.eax = c.eax & 0xFFFu;  // 002F9089 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.ebx);  // 002F9093 push ebx
    if (int32_t(ua) >= int32_t(ub)) goto loc_002F90B1;  // 002F9094 jnl 0x002F90B1
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F9096 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F909D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F90B1;  // 002F90A2 jnz 0x002F90B1
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F90A4 mov eax, [eax*8+0x97A968]
    c.ebx = 0u;  // 002F90AB xor ebx, ebx
    if (c.eax != c.ebx) goto loc_002F90BC;  // 002F90AF jnz 0x002F90BC
loc_002F90B1:
    x87_push(c, double(F(0x83EAFCu)));  // 002F90B1 fld [0x0083EAFC]
    c.ebx = Pop(c);  // 002F90B7 pop ebx
    c.esp = c.esp + 0x14u;  // 002F90B8 add esp, 0x14
    return Ret(c);  // 002F90BB ret
loc_002F90BC:
    Push(c, c.edi);  // 002F90BC push edi
    c.edi = R32(c.eax + 0x244u);  // 002F90BD mov edi, [eax+0x244]
    if (c.edi == c.ebx) {  // 002F90C5 jnz 0x002F90D3
        x87_push(c, double(F(0x83EAFCu)));  // 002F90C7 fld [0x0083EAFC]
        c.edi = Pop(c);  // 002F90CD pop edi
        c.ebx = Pop(c);  // 002F90CE pop ebx
        c.esp = c.esp + 0x14u;  // 002F90CF add esp, 0x14
        return Ret(c);  // 002F90D2 ret
    }
    c.eax = R32(c.edi + 0x4u);  // 002F90D3 mov eax, [edi+0x04]
    Push(c, c.ebp);  // 002F90D6 push ebp
    Push(c, c.esi);  // 002F90D7 push esi
    c.esi = 0x1u;  // 002F90D8 mov esi, 0x01
    W32(c.esp + 0x18u, c.esi);  // 002F90DD mov [esp+0x18], esi
    W32(c.esp + 0x10u, c.ebx);  // 002F90E1 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, 0x2u);  // 002F90E5 mov dword ptr [esp+0x14], 0x02
    W32(c.esp + 0x1Cu, c.ebx);  // 002F90ED mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 002F90F1 mov [esp+0x20], ebx
    c.ebp = R32(c.esp + c.eax * 4 + 0x10u);  // 002F90F5 mov ebp, [esp+eax*4+0x10]
    c.ecx = c.ebp;  // 002F90F9 mov ecx, ebp
    c.esi = c.esi << (c.ecx & 31);  // 002F90FB shl esi, cl
    CallAt(c, 0x001FA570, 0x002F9102);  // 002F90FD call 0x001FA570
    if (c.eax == 0) {  // 002F9104 jnz 0x002F9114
        x87_push(c, double(F(0x83EE84u)));  // 002F9106 fld [0x0083EE84]
        c.esi = Pop(c);  // 002F910C pop esi
        c.ebp = Pop(c);  // 002F910D pop ebp
        c.edi = Pop(c);  // 002F910E pop edi
        c.ebx = Pop(c);  // 002F910F pop ebx
        c.esp = c.esp + 0x14u;  // 002F9110 add esp, 0x14
        return Ret(c);  // 002F9113 ret
    }
    ua = c.ebp; ub = c.ebx;
    LoadSS(c, 4, R32(0x83EE84u));  // 002F9116 movss xmm4, dword ptr [0x0083EE84]
    W32(c.esp + 0x28u, c.xmm[4].u[0]);  // 002F911E movss [esp+0x28], xmm4
    if (ua == ub) {  // 002F9124 jnz 0x002F9134
        x87_push(c, double(F(0x83EAFCu)));  // 002F9126 fld [0x0083EAFC]
        c.esi = Pop(c);  // 002F912C pop esi
        c.ebp = Pop(c);  // 002F912D pop ebp
        c.edi = Pop(c);  // 002F912E pop edi
        c.ebx = Pop(c);  // 002F912F pop ebx
        c.esp = c.esp + 0x14u;  // 002F9130 add esp, 0x14
        return Ret(c);  // 002F9133 ret
    }
    c.edi = R32(c.edi);  // 002F9134 mov edi, [edi]
    LoadSS(c, 5, R32(c.edi + 0x140u));  // 002F9136 movss xmm5, dword ptr [edi+0x140]
    LoadSS(c, 6, R32(c.edi + 0x144u));  // 002F913E movss xmm6, dword ptr [edi+0x144]
    LoadSS(c, 7, R32(c.edi + 0x148u));  // 002F9146 movss xmm7, dword ptr [edi+0x148]
    CallAt(c, 0x001FA570, 0x002F9153);  // 002F914E call 0x001FA570
    c.ebp = c.eax;  // 002F9153 mov ebp, eax
    if (c.ebp == c.ebx) goto loc_002F9206;  // 002F9157 jz 0x002F9206
    c.ebx = R32(c.edi + 0x240u);  // 002F915D mov ebx, [edi+0x240]
loc_002F9163:
    c.eax = R32(0x985378u);  // 002F9163 mov eax, [0x00985378]
    c.ecx = c.ebp;  // 002F9168 mov ecx, ebp
    c.ecx = c.ecx - c.eax;  // 002F916A sub ecx, eax
    c.eax = 0x2AAAAAABu;  // 002F916C mov eax, 0x2AAAAAAB
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 002F9171 imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 002F9173 sar edx, 0x04
    c.eax = c.edx;  // 002F9176 mov eax, edx
    c.eax = c.eax >> 31u;  // 002F9178 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 002F917B add eax, edx
    c.ecx = c.eax + c.eax * 4;  // 002F917D lea ecx, [eax+eax*4]
    c.ecx = c.ecx << 4u;  // 002F9180 shl ecx, 0x04
    c.eax = R32(c.ecx + c.ebx * 1 + 0x868u);  // 002F9183 mov eax, [ecx+ebx*1+0x868]
    if (int32_t(c.eax) <= 0) goto loc_002F91ED;  // 002F918C jle 0x002F91ED
    c.eax = R32(c.ebp);  // 002F918E mov eax, [ebp]
    if ((uint32_t(R8(c.eax + 0x2A4u)) & 0x2u) != 0) goto loc_002F91ED;  // 002F9198 jnz 0x002F91ED
    c.ecx = R32(c.ebp + 0x30u);  // 002F919A mov ecx, [ebp+0x30]
    if (c.ecx != 0) goto loc_002F91ED;  // 002F919F jnz 0x002F91ED
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 002F91A1 movss xmm0, dword ptr [eax+0x140]
    LoadSS(c, 2, R32(c.eax + 0x148u));  // 002F91A9 movss xmm2, dword ptr [eax+0x148]
    LoadSS(c, 1, R32(c.eax + 0x144u));  // 002F91B1 movss xmm1, dword ptr [eax+0x144]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];  // 002F91B9 subss xmm0, xmm5
    c.xmm[3] = c.xmm[0];  // 002F91BD movaps xmm3, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[6].f[0];  // 002F91C0 subss xmm1, xmm6
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[7].f[0];  // 002F91C4 subss xmm2, xmm7
    c.xmm[0] = c.xmm[2];  // 002F91C8 movaps xmm0, xmm2
    c.xmm[2] = c.xmm[1];  // 002F91CB movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 002F91CE mulss xmm2, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];  // 002F91D2 mulss xmm0, xmm0
    c.xmm[1] = c.xmm[3];  // 002F91D6 movaps xmm1, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002F91D9 addss xmm0, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 002F91DD mulss xmm1, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 002F91E1 addss xmm0, xmm1
    if (!(c.xmm[4].f[0] > c.xmm[0].f[0])) goto loc_002F91ED;  // 002F91E8 jbe 0x002F91ED
    c.xmm[4] = c.xmm[0];  // 002F91EA movaps xmm4, xmm0
loc_002F91ED:
    c.edi = c.esi;  // 002F91ED mov edi, esi
    c.eax = c.ebp;  // 002F91EF mov eax, ebp
    CallAt(c, 0x001FA510, 0x002F91F6);  // 002F91F1 call 0x001FA510
    c.ebp = c.eax;  // 002F91F6 mov ebp, eax
    if (c.ebp != 0) goto loc_002F9163;  // 002F91FA jnz 0x002F9163
    W32(c.esp + 0x28u, c.xmm[4].u[0]);  // 002F9200 movss [esp+0x28], xmm4
loc_002F9206:
    x87_push(c, double(F(c.esp + 0x28u)));  // 002F9206 fld [esp+0x28]
    c.esi = Pop(c);  // 002F920A pop esi
    c.ebp = Pop(c);  // 002F920B pop ebp
    c.edi = Pop(c);  // 002F920C pop edi
    c.ebx = Pop(c);  // 002F920D pop ebx
    c.esp = c.esp + 0x14u;  // 002F920E add esp, 0x14
    return Ret(c);  // 002F9211 ret
}

// GScr_EntityPlayFx: an entity handle's effect from the script arguments (0x11d5d0, 0x11d600 with 0x9655a4): the three tag names 0x831f70, 0x831f68, 0x831f60 looked up (0x2c39a0), the time scaled (0x83eb9c, 0x83eb24, truncated) and the effect started (0x2770f0); an error (0x2a93d0) for a bad tag; the script string released (0x11d640)
void GScr_EntityPlayFx(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00300160 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00300164 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00300166 and eax, 0xFFF
    c.esp = c.esp - 0x8u;  // 0030016B sub esp, 0x08
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0030030F;  // 00300173 jnl 0x0030030F
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00300179 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00300180 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0030030F;  // 00300185 jnz 0x0030030F
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0030018B mov eax, [eax*8+0x97A968]
    ua = c.eax;
    W32(c.esp + 0x4u, c.eax);  // 00300194 mov [esp+0x04], eax
    if (ua == 0) goto loc_0030030F;  // 00300198 jz 0x0030030F
    Push(c, c.ebp);  // 0030019E push ebp
    Push(c, c.esi);  // 0030019F push esi
    Push(c, c.edi);  // 003001A0 push edi
    Push(c, 0x0u);  // 003001A1 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 003001A3 lea ecx, [esp+0x1C]
    c.ebp = 0x1u;  // 003001A7 mov ebp, 0x01
    CallAt(c, 0x0011D5D0, 0x003001B1);  // 003001AC call 0x0011D5D0
    Push(c, 0x9655A4u);  // 003001B1 push 0x9655A4
    c.ecx = c.esp + 0x1Cu;  // 003001B6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D600, 0x003001BF);  // 003001BA call 0x0011D600
    c.eax = R32(c.esp + 0x18u);  // 003001BF mov eax, [esp+0x18]
    if (c.eax == 0) goto loc_003001D1;  // 003001C5 jz 0x003001D1
    c.eax = c.eax + 0x6u;  // 003001C7 add eax, 0x06
    if (c.eax == 0) goto loc_003001D1;  // 003001CA jz 0x003001D1
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00300214;  // 003001CF jnz 0x00300214
loc_003001D1:
    Push(c, c.ebx);  // 003001D1 push ebx
    Push(c, 0x0u);  // 003001D2 push 0x00
    Push(c, 0x1u);  // 003001D4 push 0x01
    Push(c, 0x230u);  // 003001D6 push 0x230
    Push(c, 0x831F70u);  // 003001DB push 0x831F70
    c.ebx = 0x2u;  // 003001E0 mov ebx, 0x02
    CallAt(c, 0x002C39A0, 0x003001EA);  // 003001E5 call 0x002C39A0
    Push(c, 0x0u);  // 003001EA push 0x00
    Push(c, 0x1u);  // 003001EC push 0x01
    Push(c, 0x230u);  // 003001EE push 0x230
    Push(c, 0x831F68u);  // 003001F3 push 0x831F68
    CallAt(c, 0x002C39A0, 0x003001FD);  // 003001F8 call 0x002C39A0
    Push(c, 0x0u);  // 003001FD push 0x00
    Push(c, 0x1u);  // 003001FF push 0x01
    Push(c, 0x230u);  // 00300201 push 0x230
    Push(c, 0x831F60u);  // 00300206 push 0x831F60
    CallAt(c, 0x002C39A0, 0x00300210);  // 0030020B call 0x002C39A0
    c.esp = c.esp + 0x30u;  // 00300210 add esp, 0x30
    c.ebx = Pop(c);  // 00300213 pop ebx
loc_00300214:
    c.eax = R32(c.esp + 0x1Cu);  // 00300214 mov eax, [esp+0x1C]
    c.eax = R32(c.eax);  // 00300218 mov eax, [eax]
    if (c.eax != 0) {  // 0030021C jz 0x00300223
        c.esi = c.eax + 0x6u;  // 0030021E lea esi, [eax+0x06]
        goto loc_00300225;  // 00300221 jmp 0x00300225
    }
    c.esi = 0u;  // 00300223 xor esi, esi
loc_00300225:
    c.edi = 0x831F70u;  // 00300225 mov edi, 0x831F70
    c.ecx = 0x8u;  // 0030022A mov ecx, 0x08
    c.edx = 0u;  // 0030022F xor edx, edx
    ua = c.edx;
    RepeCmpsb(c, ua);  // 00300231 repe cmpsb
    if (ua == 0) {  // 00300233 jnz 0x0030023C
        c.ebp = 0x1u;  // 00300235 mov ebp, 0x01
        goto loc_0030027E;  // 0030023A jmp 0x0030027E
    }
    if (c.eax != 0) {  // 0030023E jz 0x00300245
        c.esi = c.eax + 0x6u;  // 00300240 lea esi, [eax+0x06]
        goto loc_00300247;  // 00300243 jmp 0x00300247
    }
    c.esi = 0u;  // 00300245 xor esi, esi
loc_00300247:
    c.edi = 0x831F68u;  // 00300247 mov edi, 0x831F68
    c.ecx = 0x5u;  // 0030024C mov ecx, 0x05
    c.edx = 0u;  // 00300251 xor edx, edx
    ua = c.edx;
    RepeCmpsb(c, ua);  // 00300253 repe cmpsb
    if (ua == 0) {  // 00300255 jnz 0x0030025E
        c.ebp = 0x2u;  // 00300257 mov ebp, 0x02
        goto loc_0030027E;  // 0030025C jmp 0x0030027E
    }
    if (c.eax != 0) {  // 00300260 jz 0x00300267
        c.esi = c.eax + 0x6u;  // 00300262 lea esi, [eax+0x06]
        goto loc_00300269;  // 00300265 jmp 0x00300269
    }
    c.esi = 0u;  // 00300267 xor esi, esi
loc_00300269:
    c.edi = 0x831F60u;  // 00300269 mov edi, 0x831F60
    c.ecx = 0x6u;  // 0030026E mov ecx, 0x06
    c.eax = 0u;  // 00300273 xor eax, eax
    ua = c.eax;
    RepeCmpsb(c, ua);  // 00300275 repe cmpsb
    if (ua != 0) goto loc_0030027E;  // 00300277 jnz 0x0030027E
    c.ebp = 0x3u;  // 00300279 mov ebp, 0x03
loc_0030027E:
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0030027E movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 00300284 mulss xmm0, [0x0083EB9C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB24u);  // 0030028C addss xmm0, [0x0083EB24]
    c.edi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00300294 cvttss2si edi, xmm0
    ua = c.edi;
    W32(c.esp + 0xCu, c.edi);  // 0030029A mov [esp+0x0C], edi
    if (int32_t(ua) >= 0) {  // 0030029E jl 0x003002A8
        if (int32_t(c.edi) <= int32_t(0xEA60u)) goto loc_003002C5;  // 003002A6 jle 0x003002C5
    }
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 003002A8 fild [esp+0x0C]
    c.esp = c.esp - 0x8u;  // 003002AC sub esp, 0x08
    { uint32_t ea = (uint32_t)(0x83EB4Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 003002AF fmul [0x0083EB4C]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 003002B5 fstp [esp]
    Push(c, 0x831F38u);  // 003002B8 push 0x831F38
    CallAt(c, 0x002A93D0, 0x003002C2);  // 003002BD call 0x002A93D0
    c.esp = c.esp + 0xCu;  // 003002C2 add esp, 0x0C
loc_003002C5:
    c.esi = c.ebp;  // 003002C5 mov esi, ebp
    c.esi = uint32_t(int32_t(c.esi) * int32_t(0x7Cu));  // 003002C7 imul esi, esi, 0x7C
    c.esi = c.esi + 0x975B44u;  // 003002CA add esi, 0x975B44
    CallAt(c, 0x002770F0, 0x003002D5);  // 003002D0 call 0x002770F0
    c.eax = R32(c.esp + 0x10u);  // 003002D5 mov eax, [esp+0x10]
    c.ecx = R32(c.eax + 0x23Cu);  // 003002D9 mov ecx, [eax+0x23C]
    W32(c.ecx + 0x4F4u, c.ebp);  // 003002DF mov [ecx+0x4F4], ebp
    c.edx = R32(c.eax + 0x23Cu);  // 003002E5 mov edx, [eax+0x23C]
    c.ecx = R32(0x98540Cu);  // 003002EB mov ecx, [0x0098540C]
    W32(c.edx + 0x4F8u, c.ecx);  // 003002F1 mov [edx+0x4F8], ecx
    c.edx = R32(c.eax + 0x23Cu);  // 003002F7 mov edx, [eax+0x23C]
    c.ecx = c.esp + 0x18u;  // 003002FD lea ecx, [esp+0x18]
    W32(c.edx + 0x4FCu, c.edi);  // 00300301 mov [edx+0x4FC], edi
    CallAt(c, 0x0011D640, 0x0030030C);  // 00300307 call 0x0011D640
    c.edi = Pop(c);  // 0030030C pop edi
    c.esi = Pop(c);  // 0030030D pop esi
    c.ebp = Pop(c);  // 0030030E pop ebp
loc_0030030F:
    c.esp = c.esp + 0x8u;  // 0030030F add esp, 0x08
    return Ret(c);  // 00300312 ret
}

// apsActionOrientedMove_Apply: the 'OMov' particle action: position += velocity * delta; the rotation quaternion (+0x91) advanced by the angular velocity (+0x9a, rotated by it through 0x9f6c0) times delta / 2 and renormalised (ret 0x18)
void apsActionOrientedMove_Apply(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000A18F0 push ebp
    c.ebp = c.esp;  // 000A18F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A18F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 000A18F6 sub esp, 0x54
    c.ecx = R32(c.ebp + 0x10u);  // 000A18F9 mov ecx, [ebp+0x10]
    c.eax = uint32_t(R8(c.ecx + 0x97u));  // 000A18FC movzx eax, byte ptr [ecx+0x97]
    c.edx = R32(c.ebp + 0xCu);  // 000A1903 mov edx, [ebp+0x0C]
    Push(c, c.ebx);  // 000A1906 push ebx
    c.ebx = R32(c.ecx + 0x88u);  // 000A1907 mov ebx, [ecx+0x88]
    Push(c, c.esi);  // 000A190D push esi
    c.esi = uint32_t(R8(c.ecx + 0x91u));  // 000A190E movzx esi, byte ptr [ecx+0x91]
    c.ecx = uint32_t(R8(c.ecx + 0x9Au));  // 000A1915 movzx ecx, byte ptr [ecx+0x9A]
    Push(c, c.edi);  // 000A191C push edi
    c.edi = R32(c.ebp + 0x8u);  // 000A191D mov edi, [ebp+0x08]
    c.eax = c.eax + c.edi;  // 000A1920 add eax, edi
    c.ecx = c.ecx + c.edi;  // 000A1922 add ecx, edi
    c.esi = c.esi + c.edi;  // 000A1924 add esi, edi
    ua = c.edi; ub = c.edx;
    W32(c.esp + 0x10u, c.eax);  // 000A1928 mov [esp+0x10], eax
    W32(c.esp + 0x14u, c.ecx);  // 000A192C mov [esp+0x14], ecx
    if (ua == ub) goto loc_000A1B4E;  // 000A1930 jz 0x000A1B4E
    LoadSS(c, 0, R32(c.ebp + 0x1Cu));  // 000A1936 movss xmm0, dword ptr [ebp+0x1C]
    c.xmm[1].u[0] = c.xmm[0].u[0];  // 000A193B movss xmm1, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB24u);  // 000A193F mulss xmm0, [0x0083EB24]
    { X86Xmm a = c.xmm[1], b = c.xmm[1]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000A1947 shufps xmm1, xmm1, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A194B movaps [esp+0x50], xmm1
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 000A1950 movss [esp+0x28], xmm0
    goto loc_000A1965;  // 000A1956 jmp 0x000A1965
loc_000A1958:
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A1958 movaps xmm1, [esp+0x50]
    c.ecx = R32(c.esp + 0x14u);  // 000A195D mov ecx, [esp+0x14]
    c.eax = R32(c.esp + 0x10u);  // 000A1961 mov eax, [esp+0x10]
loc_000A1965:
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A1965 movups xmm0, [eax]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000A1968 mulps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.edi); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000A196B movups xmm1, [edi]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000A196E addps xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 000A1971 movss xmm0, dword ptr [esp+0x3C]
    c.eax = c.esp + 0x30u;  // 000A1977 lea eax, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000A197B movups [eax], xmm1
    c.eax = R32(c.esp + 0x30u);  // 000A197E mov eax, [esp+0x30]
    c.edx = c.edi;  // 000A1982 mov edx, edi
    W32(c.edx, c.eax);  // 000A1984 mov [edx], eax
    c.eax = R32(c.esp + 0x34u);  // 000A1986 mov eax, [esp+0x34]
    W32(c.edx + 0x4u, c.eax);  // 000A198A mov [edx+0x04], eax
    c.eax = R32(c.esp + 0x38u);  // 000A198D mov eax, [esp+0x38]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 000A1991 movss [esp+0x3C], xmm0
    W32(c.edx + 0x8u, c.eax);  // 000A1997 mov [edx+0x08], eax
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000A199A movups xmm0, [ecx]
    c.ecx = c.esp + 0x40u;  // 000A199D lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 000A19A1 push ecx
    c.ecx = c.esi;  // 000A19A2 mov ecx, esi
    { uint32_t ea = (uint32_t)(c.esp + 0x44u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000A19A4 movaps [esp+0x44], xmm0
    CallAt(c, 0x0009F6C0, 0x000A19AE);  // 000A19A9 call 0x0009F6C0
    LoadSS(c, 4, R32(c.esp + 0x44u));  // 000A19AE movss xmm4, dword ptr [esp+0x44]
    LoadSS(c, 5, R32(c.esp + 0x40u));  // 000A19B4 movss xmm5, dword ptr [esp+0x40]
    c.xmm[7] = X86Xmm{};  // 000A19BA xorps xmm7, xmm7
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 000A19BD movss xmm0, dword ptr [esi+0x08]
    LoadSS(c, 1, R32(c.esi + 0xCu));  // 000A19C2 movss xmm1, dword ptr [esi+0x0C]
    LoadSS(c, 6, R32(c.esp + 0x48u));  // 000A19C7 movss xmm6, dword ptr [esp+0x48]
    LoadSS(c, 2, R32(c.esi + 0x8u));  // 000A19CD movss xmm2, dword ptr [esi+0x08]
    LoadSS(c, 3, R32(c.esi + 0x8u));  // 000A19D2 movss xmm3, dword ptr [esi+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[5].f[0];  // 000A19D7 mulss xmm1, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 000A19DB mulss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A19DF addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi));  // 000A19E3 movss xmm1, dword ptr [esi]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[7].f[0];  // 000A19E7 mulss xmm1, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A19EB addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 000A19EF movss xmm1, dword ptr [esi+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[5].f[0];  // 000A19F4 mulss xmm2, xmm5
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[6].f[0];  // 000A19F8 mulss xmm1, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000A19FC subss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 000A1A00 movss xmm1, dword ptr [esi+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[7].f[0];  // 000A1A05 mulss xmm1, xmm7
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 000A1A09 subss xmm1, xmm2
    LoadSS(c, 2, R32(c.esi));  // 000A1A0D movss xmm2, dword ptr [esi]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[6].f[0];  // 000A1A11 mulss xmm2, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 000A1A15 addss xmm1, xmm2
    LoadSS(c, 2, R32(c.esi + 0xCu));  // 000A1A19 movss xmm2, dword ptr [esi+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 000A1A1E mulss xmm2, xmm4
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[7].f[0];  // 000A1A22 mulss xmm3, xmm7
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 000A1A26 addss xmm1, xmm2
    LoadSS(c, 2, R32(c.esi + 0x4u));  // 000A1A2A movss xmm2, dword ptr [esi+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[5].f[0];  // 000A1A2F mulss xmm2, xmm5
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[3].f[0];  // 000A1A33 addss xmm2, xmm3
    LoadSS(c, 3, R32(c.esi));  // 000A1A37 movss xmm3, dword ptr [esi]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[4].f[0];  // 000A1A3B mulss xmm3, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 000A1A3F subss xmm2, xmm3
    LoadSS(c, 3, R32(c.esi + 0xCu));  // 000A1A43 movss xmm3, dword ptr [esi+0x0C]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[6].f[0];  // 000A1A48 mulss xmm3, xmm6
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[3].f[0];  // 000A1A4C addss xmm2, xmm3
    LoadSS(c, 3, R32(c.esi + 0xCu));  // 000A1A50 movss xmm3, dword ptr [esi+0x0C]
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[7].f[0];  // 000A1A55 mulss xmm3, xmm7
    LoadSS(c, 7, R32(c.esi));  // 000A1A59 movss xmm7, dword ptr [esi]
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[5].f[0];  // 000A1A5D mulss xmm7, xmm5
    LoadSS(c, 5, R32(c.esi + 0x4u));  // 000A1A61 movss xmm5, dword ptr [esi+0x04]
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];  // 000A1A66 mulss xmm5, xmm4
    LoadSS(c, 4, R32(c.esi + 0x8u));  // 000A1A6A movss xmm4, dword ptr [esi+0x08]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[7].f[0];  // 000A1A6F subss xmm3, xmm7
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[6].f[0];  // 000A1A73 mulss xmm4, xmm6
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[5].f[0];  // 000A1A77 subss xmm3, xmm5
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 000A1A7B subss xmm3, xmm4
    LoadSS(c, 4, R32(c.esp + 0x28u));  // 000A1A7F movss xmm4, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 000A1A85 mulss xmm0, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];  // 000A1A89 mulss xmm1, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 000A1A8D mulss xmm2, xmm4
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[4].f[0];  // 000A1A91 mulss xmm3, xmm4
    LoadSS(c, 4, R32(c.esi));  // 000A1A95 movss xmm4, dword ptr [esi]
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 000A1A99 addss xmm4, xmm0
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 000A1A9D movss xmm0, dword ptr [esi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 000A1AA2 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi + 0x8u));  // 000A1AA6 movss xmm1, dword ptr [esi+0x08]
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 000A1AAB movss [esp+0x18], xmm4
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 000A1AB1 movss [esp+0x20], xmm0
    x87_push(c, double(F(c.esp + 0x18u)));  // 000A1AB7 fld [esp+0x18]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 000A1ABB addss xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A1ABF fmul [esp+0x18]
    LoadSS(c, 2, R32(c.esi + 0xCu));  // 000A1AC3 movss xmm2, dword ptr [esi+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[3].f[0];  // 000A1AC8 addss xmm2, xmm3
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 000A1ACC movss [esp+0x1C], xmm2
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 000A1AD2 fld [esp+0x1C]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 000A1AD6 movss [esp+0x24], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A1ADC fmul [esp+0x1C]
    c.eax = R32(c.esp + 0x10u);  // 000A1AE0 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 000A1AE4 mov ecx, [esp+0x14]
    c.eax = c.eax + c.ebx;  // 000A1AE8 add eax, ebx
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 000A1AEA faddp st1, st0
    W32(c.esp + 0x10u, c.eax);  // 000A1AEC mov [esp+0x10], eax
    x87_push(c, double(F(c.esp + 0x20u)));  // 000A1AF0 fld [esp+0x20]
    c.eax = R32(c.ebp + 0xCu);  // 000A1AF4 mov eax, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A1AF7 fmul [esp+0x20]
    c.edi = c.edi + c.ebx;  // 000A1AFB add edi, ebx
    c.ecx = c.ecx + c.ebx;  // 000A1AFD add ecx, ebx
    W32(c.esp + 0x14u, c.ecx);  // 000A1AFF mov [esp+0x14], ecx
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 000A1B03 faddp st1, st0
    x87_push(c, double(F(c.esp + 0x24u)));  // 000A1B05 fld [esp+0x24]
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 000A1B09 fmul [esp+0x24]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 000A1B0D faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000A1B0F fsqrt
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s / d)); }  // 000A1B11 fdivr [0x0083EB20]
    FstpF(c, c.esp + 0x2Cu);  // 000A1B17 fstp [esp+0x2C]
    LoadSS(c, 3, R32(c.esp + 0x2Cu));  // 000A1B1B movss xmm3, dword ptr [esp+0x2C]
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];  // 000A1B21 mulss xmm4, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];  // 000A1B25 mulss xmm0, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];  // 000A1B29 mulss xmm1, xmm3
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 000A1B2D mulss xmm2, xmm3
    W32(c.esi, c.xmm[4].u[0]);  // 000A1B31 movss [esi], xmm4
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 000A1B35 movss [esi+0x04], xmm0
    W32(c.esi + 0x8u, c.xmm[1].u[0]);  // 000A1B3A movss [esi+0x08], xmm1
    W32(c.esi + 0xCu, c.xmm[2].u[0]);  // 000A1B3F movss [esi+0x0C], xmm2
    c.esi = c.esi + c.ebx;  // 000A1B44 add esi, ebx
    if (c.edi != c.eax) goto loc_000A1958;  // 000A1B48 jnz 0x000A1958
loc_000A1B4E:
    c.edi = Pop(c);  // 000A1B4E pop edi
    c.esi = Pop(c);  // 000A1B4F pop esi
    c.ebx = Pop(c);  // 000A1B50 pop ebx
    c.esp = c.ebp;  // 000A1B51 mov esp, ebp
    c.ebp = Pop(c);  // 000A1B53 pop ebp
    return Ret(c, 0x18);  // 000A1B54 ret 0x18
}

// UIText_MeasureWord: a word's width (word in eax; kind, scale and button scale on the stack; result in xmm0) with its button tokens: its text (0x11eb50, 0x11d700, 0x11e290) measured in the kind's font (0x95f8d4, 0x65f00) and each '~' token (0x315620) as glyphs in the button font (0x95f8dc) at the button scale, x87 (2^32 added for a negative count)
void UIText_MeasureWord(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00320B00 mov cl, byte ptr [eax]
    c.xmm[0] = X86Xmm{};  // 00320B02 xorps xmm0, xmm0
    c.esp = c.esp - 0x24u;  // 00320B05 sub esp, 0x24
    if ((c.ecx & 0xFF) == 0) goto loc_00320CD3;  // 00320B0A jz 0x00320CD3
    Push(c, c.ebx);  // 00320B10 push ebx
    Push(c, c.ebp);  // 00320B11 push ebp
    Push(c, c.esi);  // 00320B12 push esi
    Push(c, c.edi);  // 00320B13 push edi
    Push(c, c.eax);  // 00320B14 push eax
    c.ecx = c.esp + 0x18u;  // 00320B15 lea ecx, [esp+0x18]
    c.esi = 0u;  // 00320B19 xor esi, esi
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00320B1B movss [esp+0x14], xmm0
    CallAt(c, 0x0011EB50, 0x00320B26);  // 00320B21 call 0x0011EB50
loc_00320B26:
    Push(c, 0x7Eu);  // 00320B26 push 0x7E
    Push(c, c.esi);  // 00320B28 push esi
    c.ecx = c.esp + 0x1Cu;  // 00320B29 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D700, 0x00320B32);  // 00320B2D call 0x0011D700
    c.ebx = c.eax;  // 00320B32 mov ebx, eax
    if (c.ebx == 0xFFFFFFFFu) goto loc_00320C45;  // 00320B37 jz 0x00320C45
    c.eax = c.eax - c.esi;  // 00320B3D sub eax, esi
    Push(c, c.eax);  // 00320B3F push eax
    Push(c, c.esi);  // 00320B40 push esi
    c.ecx = c.esp + 0x28u;  // 00320B41 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00320B45 push ecx
    c.ecx = c.esp + 0x20u;  // 00320B46 lea ecx, [esp+0x20]
    CallAt(c, 0x0011E290, 0x00320B4F);  // 00320B4A call 0x0011E290
    c.eax = R32(c.eax);  // 00320B4F mov eax, [eax]
    if (c.eax == 0) goto loc_00320BAB;  // 00320B53 jz 0x00320BAB
    c.eax = c.eax + 0x6u;  // 00320B55 add eax, 0x06
    if (c.eax == 0) goto loc_00320BAB;  // 00320B58 jz 0x00320BAB
    c.ecx = R32(c.esp + 0x38u);  // 00320B5A mov ecx, [esp+0x38]
    if (c.ecx == 0x8u) goto loc_00320BAB;  // 00320B61 jz 0x00320BAB
    if (c.ecx != 0x7u) {  // 00320B66 jz 0x00320B71
        c.ecx = R32(c.ecx * 4 + 0x95F8D4u);  // 00320B68 mov ecx, [ecx*4+0x95F8D4]
        goto loc_00320B73;  // 00320B6F jmp 0x00320B73
    }
    c.ecx = 0u;  // 00320B71 xor ecx, ecx
loc_00320B73:
    c.edx = R32(c.esp + 0x3Cu);  // 00320B73 mov edx, [esp+0x3C]
    Push(c, c.edx);  // 00320B77 push edx
    Push(c, c.edx);  // 00320B78 push edx
    c.edx = c.esp + 0x34u;  // 00320B79 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00320B7D push edx
    c.edx = c.esp + 0x24u;  // 00320B7E lea edx, [esp+0x24]
    Push(c, c.edx);  // 00320B82 push edx
    Push(c, c.eax);  // 00320B83 push eax
    Push(c, c.ecx);  // 00320B84 push ecx
    CallAt(c, 0x00065F00, 0x00320B8A);  // 00320B85 call 0x00065F00
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00320B8A fild [esp+0x30]
    c.eax = R32(c.esp + 0x30u);  // 00320B8E mov eax, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 00320B92 add esp, 0x18
    if (int32_t(c.eax) < 0) {  // 00320B97 jnl 0x00320B9F
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00320B99 fadd [0x0083EB2C]
    }
    FstpF(c, c.esp + 0x1Cu);  // 00320B9F fstp [esp+0x1C]
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00320BA3 movss xmm0, dword ptr [esp+0x1C]
    goto loc_00320BAE;  // 00320BA9 jmp 0x00320BAE
loc_00320BAB:
    c.xmm[0] = X86Xmm{};  // 00320BAB xorps xmm0, xmm0
loc_00320BAE:
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x10u);  // 00320BAE addss xmm0, [esp+0x10]
    c.ecx = c.esp + 0x20u;  // 00320BB4 lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00320BB8 movss [esp+0x10], xmm0
    CallAt(c, 0x0011D640, 0x00320BC3);  // 00320BBE call 0x0011D640
    c.ebp = R32(c.esp + 0x14u);  // 00320BC3 mov ebp, [esp+0x14]
    if (c.ebp != 0) {  // 00320BC9 jz 0x00320BD0
        c.eax = c.ebp + 0x6u;  // 00320BCB lea eax, [ebp+0x06]
        goto loc_00320BD2;  // 00320BCE jmp 0x00320BD2
    }
    c.eax = 0u;  // 00320BD0 xor eax, eax
loc_00320BD2:
    c.edi = c.eax + c.ebx * 1;  // 00320BD2 lea edi, [eax+ebx*1]
    c.esi = c.esp + 0x24u;  // 00320BD5 lea esi, [esp+0x24]
    CallAt(c, 0x00315620, 0x00320BDE);  // 00320BD9 call 0x00315620
    c.esi = c.eax;  // 00320BDE mov esi, eax
    c.eax = R32(c.esp + 0x24u);  // 00320BE0 mov eax, [esp+0x24]
    c.esi = c.esi + c.ebx;  // 00320BE4 add esi, ebx
    if (c.eax != 0) {  // 00320BE8 jz 0x00320C2C
        c.edx = R32(c.esp + 0x40u);  // 00320BEA mov edx, [esp+0x40]
        c.ecx = R32(0x95F8DCu);  // 00320BEE mov ecx, [0x0095F8DC]
        Push(c, c.edx);  // 00320BF4 push edx
        Push(c, c.edx);  // 00320BF5 push edx
        c.edx = c.esp + 0x38u;  // 00320BF6 lea edx, [esp+0x38]
        Push(c, c.edx);  // 00320BFA push edx
        c.edx = c.esp + 0x34u;  // 00320BFB lea edx, [esp+0x34]
        Push(c, c.edx);  // 00320BFF push edx
        Push(c, c.eax);  // 00320C00 push eax
        Push(c, c.ecx);  // 00320C01 push ecx
        CallAt(c, 0x00065F00, 0x00320C07);  // 00320C02 call 0x00065F00
        { uint32_t ea = (uint32_t)(c.esp + 0x40u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00320C07 fild [esp+0x40]
        c.eax = R32(c.esp + 0x40u);  // 00320C0B mov eax, [esp+0x40]
        c.esp = c.esp + 0x18u;  // 00320C0F add esp, 0x18
        if (int32_t(c.eax) < 0) {  // 00320C14 jnl 0x00320C1C
            { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00320C16 fadd [0x0083EB2C]
        }
        c.ebp = R32(c.esp + 0x14u);  // 00320C1C mov ebp, [esp+0x14]
        FstpF(c, c.esp + 0x1Cu);  // 00320C20 fstp [esp+0x1C]
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00320C24 movss xmm0, dword ptr [esp+0x1C]
        goto loc_00320C2F;  // 00320C2A jmp 0x00320C2F
    }
    c.xmm[0] = X86Xmm{};  // 00320C2C xorps xmm0, xmm0
loc_00320C2F:
    ua = c.esi;
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x10u);  // 00320C31 addss xmm0, [esp+0x10]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00320C37 movss [esp+0x10], xmm0
    if (int32_t(ua) >= 0) goto loc_00320B26;  // 00320C3D jnl 0x00320B26
    goto loc_00320C49;  // 00320C43 jmp 0x00320C49
loc_00320C45:
    c.ebp = R32(c.esp + 0x14u);  // 00320C45 mov ebp, [esp+0x14]
loc_00320C49:
    if (c.esi == 0) goto loc_00320C9C;  // 00320C4B jz 0x00320C9C
    if (c.ebp != 0) {  // 00320C4F jz 0x00320C57
        c.eax = uint32_t(R16(c.ebp + 0x2u));  // 00320C51 movzx eax, word ptr [ebp+0x02]
        goto loc_00320C59;  // 00320C55 jmp 0x00320C59
    }
    c.eax = 0u;  // 00320C57 xor eax, eax
loc_00320C59:
    c.eax = c.eax - c.esi;  // 00320C59 sub eax, esi
    Push(c, c.eax);  // 00320C5B push eax
    Push(c, c.esi);  // 00320C5C push esi
    c.ecx = c.esp + 0x30u;  // 00320C5D lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00320C61 push ecx
    c.ecx = c.esp + 0x20u;  // 00320C62 lea ecx, [esp+0x20]
    CallAt(c, 0x0011E290, 0x00320C6B);  // 00320C66 call 0x0011E290
    c.eax = R32(c.eax);  // 00320C6B mov eax, [eax]
    if (c.eax != 0) {  // 00320C6F jz 0x00320C76
        c.edx = c.eax + 0x6u;  // 00320C71 lea edx, [eax+0x06]
        goto loc_00320C78;  // 00320C74 jmp 0x00320C78
    }
    c.edx = 0u;  // 00320C76 xor edx, edx
loc_00320C78:
    c.eax = R32(c.esp + 0x3Cu);  // 00320C78 mov eax, [esp+0x3C]
    Push(c, c.eax);  // 00320C7C push eax
    c.eax = R32(c.esp + 0x3Cu);  // 00320C7D mov eax, [esp+0x3C]
    CallAt(c, 0x0030F950, 0x00320C86);  // 00320C81 call 0x0030F950
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00320C86 fadd [esp+0x14]
    c.esp = c.esp + 0x4u;  // 00320C8A add esp, 0x04
    c.ecx = c.esp + 0x28u;  // 00320C8D lea ecx, [esp+0x28]
    FstpF(c, c.esp + 0x10u);  // 00320C91 fstp [esp+0x10]
    CallAt(c, 0x0011D640, 0x00320C9A);  // 00320C95 call 0x0011D640
    goto loc_00320CC0;  // 00320C9A jmp 0x00320CC0
loc_00320C9C:
    if (c.ebp != 0) {  // 00320C9E jz 0x00320CA5
        c.edx = c.ebp + 0x6u;  // 00320CA0 lea edx, [ebp+0x06]
        goto loc_00320CA7;  // 00320CA3 jmp 0x00320CA7
    }
    c.edx = 0u;  // 00320CA5 xor edx, edx
loc_00320CA7:
    c.ecx = R32(c.esp + 0x3Cu);  // 00320CA7 mov ecx, [esp+0x3C]
    c.eax = R32(c.esp + 0x38u);  // 00320CAB mov eax, [esp+0x38]
    Push(c, c.ecx);  // 00320CAF push ecx
    CallAt(c, 0x0030F950, 0x00320CB5);  // 00320CB0 call 0x0030F950
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00320CB5 fadd [esp+0x14]
    c.esp = c.esp + 0x4u;  // 00320CB9 add esp, 0x04
    FstpF(c, c.esp + 0x10u);  // 00320CBC fstp [esp+0x10]
loc_00320CC0:
    c.ecx = c.esp + 0x14u;  // 00320CC0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x00320CC9);  // 00320CC4 call 0x0011D640
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00320CC9 movss xmm0, dword ptr [esp+0x10]
    c.edi = Pop(c);  // 00320CCF pop edi
    c.esi = Pop(c);  // 00320CD0 pop esi
    c.ebp = Pop(c);  // 00320CD1 pop ebp
    c.ebx = Pop(c);  // 00320CD2 pop ebx
loc_00320CD3:
    c.esp = c.esp + 0x24u;  // 00320CD3 add esp, 0x24
    return Ret(c);  // 00320CD6 ret
}

// FxEmitter_AdvanceParticles: a particle range advanced: each particle's age (+0x95) plus the pass time (0x909ed0) and the bounds accumulator (0x909ee0 min, 0x909ef0 max) grown by its extent (flag 2 of +0x84: size +0x8d times sqrt 2; flag 4: sizes +0x8e/+0x93; else 1); the next range returned empty (ret 8)
void FxEmitter_AdvanceParticles(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00097580 push ebp
    c.ebp = c.esp;  // 00097581 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00097583 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 00097586 sub esp, 0x14
    c.eax = R32(c.ecx + 0xBCu);  // 00097589 mov eax, [ecx+0xBC]
    ua = c.eax;
    Push(c, c.ebx);  // 00097591 push ebx
    Push(c, c.esi);  // 00097592 push esi
    Push(c, c.edi);  // 00097593 push edi
    if (ua == 0) goto loc_000977F9;  // 00097594 jz 0x000977F9
    c.edx = uint32_t(R8(c.ecx + 0x95u));  // 0009759A movzx edx, byte ptr [ecx+0x95]
    c.eax = R32(0x909EC8u);  // 000975A1 mov eax, [0x00909EC8]
    c.ebx = R32(c.ecx + 0x84u);  // 000975A6 mov ebx, [ecx+0x84]
    c.edi = R32(0x909ECCu);  // 000975AC mov edi, [0x00909ECC]
    c.esi = R32(c.ecx + 0x88u);  // 000975B2 mov esi, [ecx+0x88]
    c.edx = c.edx + c.eax;  // 000975B8 add edx, eax
    if (((c.ebx & 0xFF) & 0x2u) == 0) goto loc_0009768C;  // 000975BD jz 0x0009768C
    c.ecx = uint32_t(R8(c.ecx + 0x8Du));  // 000975C3 movzx ecx, byte ptr [ecx+0x8D]
    c.ecx = c.ecx + c.eax;  // 000975CA add ecx, eax
    if (c.eax == c.edi) goto loc_000977E3;  // 000975CE jz 0x000977E3
    LoadSS(c, 4, R32(0x83F1F0u));  // 000975D4 movss xmm4, dword ptr [0x0083F1F0]
    c.esp = c.esp;  // 000975DC lea esp, [esp]
loc_000975E0:
    LoadSS(c, 0, R32(c.edx));  // 000975E0 movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x909ED0u);  // 000975E4 addss xmm0, [0x00909ED0]
    W32(c.edx, c.xmm[0].u[0]);  // 000975EC movss [edx], xmm0
    LoadSS(c, 0, R32(c.ecx));  // 000975F0 movss xmm0, dword ptr [ecx]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000975F4 movups xmm1, [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 000975F7 mulss xmm0, xmm4
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 000975FB movss xmm0, xmm0
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000975FF shufps xmm0, xmm0, 0x00
    c.xmm[2] = c.xmm[0];  // 00097603 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 00097606 shufps xmm2, xmm0, 0x00
    c.xmm[3] = c.xmm[2];  // 0009760A movaps xmm3, xmm2
    { uint32_t ea = (uint32_t)(0x909EF0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0009760D movaps xmm2, [0x00909EF0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a + b; } }  // 00097614 addps xmm3, xmm1
    { uint32_t ea = (uint32_t)(0x909EE0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00097617 movaps xmm1, [0x00909EE0]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_max(a, b); } }  // 0009761E maxps xmm2, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 00097621 movaps [esp+0x10], xmm2
    c.ebx = R32(c.esp + 0x10u);  // 00097626 mov ebx, [esp+0x10]
    W32(0x909EF0u, c.ebx);  // 0009762A mov [0x00909EF0], ebx
    c.ebx = R32(c.esp + 0x14u);  // 00097630 mov ebx, [esp+0x14]
    W32(0x909EF4u, c.ebx);  // 00097634 mov [0x00909EF4], ebx
    c.ebx = R32(c.esp + 0x18u);  // 0009763A mov ebx, [esp+0x18]
    W32(0x909EF8u, c.ebx);  // 0009763E mov [0x00909EF8], ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 00097644 mov ebx, [esp+0x1C]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_min(a, b); } }  // 00097648 minps xmm1, xmm3
    { uint32_t ea = (uint32_t)(0x909EE0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0009764B movaps [0x00909EE0], xmm1
    W32(0x909EFCu, c.ebx);  // 00097652 mov [0x00909EFC], ebx
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00097658 movups xmm3, [eax]
    c.xmm[5] = c.xmm[0];  // 0009765B movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[0]; c.xmm[5].u[1] = a.u[0]; c.xmm[5].u[2] = b.u[0]; c.xmm[5].u[3] = b.u[0]; }  // 0009765E shufps xmm5, xmm0, 0x00
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a - b; } }  // 00097662 subps xmm3, xmm5
    c.eax = c.eax + c.esi;  // 00097665 add eax, esi
    c.ecx = c.ecx + c.esi;  // 00097667 add ecx, esi
    c.edx = c.edx + c.esi;  // 00097669 add edx, esi
    ua = c.eax; ub = c.edi;
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_min(a, b); } }  // 0009766D minps xmm1, xmm3
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_max(a, b); } }  // 00097670 maxps xmm2, xmm3
    { uint32_t ea = (uint32_t)(0x909EE0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00097673 movaps [0x00909EE0], xmm1
    { uint32_t ea = (uint32_t)(0x909EF0u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 0009767A movaps [0x00909EF0], xmm2
    if (ua != ub) goto loc_000975E0;  // 00097681 jnz 0x000975E0
    goto loc_000977E3;  // 00097687 jmp 0x000977E3
loc_0009768C:
    if (((c.ebx & 0xFF) & 0x4u) == 0) goto loc_00097764;  // 0009768F jz 0x00097764
    c.ebx = uint32_t(R8(c.ecx + 0x8Eu));  // 00097695 movzx ebx, byte ptr [ecx+0x8E]
    c.ecx = uint32_t(R8(c.ecx + 0x93u));  // 0009769C movzx ecx, byte ptr [ecx+0x93]
    c.ebx = c.ebx + c.eax;  // 000976A3 add ebx, eax
    c.ecx = c.ecx + c.eax;  // 000976A5 add ecx, eax
    if (c.eax == c.edi) goto loc_000977E3;  // 000976A9 jz 0x000977E3
    LoadSS(c, 4, R32(0x83EB24u));  // 000976AF movss xmm4, dword ptr [0x0083EB24]
    goto loc_000976C0;  // 000976B7 jmp 0x000976C0
loc_000976C0:
    LoadSS(c, 0, R32(c.edx));  // 000976C0 movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x909ED0u);  // 000976C4 addss xmm0, [0x00909ED0]
    W32(c.edx, c.xmm[0].u[0]);  // 000976CC movss [edx], xmm0
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000976D0 movups xmm0, [eax]
    c.xmm[1] = c.xmm[0];  // 000976D3 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[0]; }  // 000976D6 shufps xmm1, xmm0, 0x10
    c.xmm[2] = c.xmm[1];  // 000976DA movaps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000976DD movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[0]; }  // 000976E0 shufps xmm1, xmm0, 0x10
    c.xmm[3] = c.xmm[1];  // 000976E4 movaps xmm3, xmm1
    LoadSS(c, 1, R32(c.ecx));  // 000976E7 movss xmm1, dword ptr [ecx]
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000976EB shufps xmm2, xmm0, 0xA8
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[2]; c.xmm[3].u[3] = b.u[2]; }  // 000976EF shufps xmm3, xmm0, 0xA8
    LoadSS(c, 0, R32(c.ebx));  // 000976F3 movss xmm0, dword ptr [ebx]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 000976FA jbe 0x00097709
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];  // 000976FC mulss xmm1, xmm4
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 00097700 addss xmm1, xmm0
        c.xmm[0] = c.xmm[1];  // 00097704 movaps xmm0, xmm1
        goto loc_00097711;  // 00097707 jmp 0x00097711
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];  // 00097709 mulss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0009770D addss xmm0, xmm1
loc_00097711:
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 00097711 movss xmm0, xmm0
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00097715 shufps xmm0, xmm0, 0x00
    c.xmm[1] = c.xmm[0];  // 00097719 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0009771C shufps xmm1, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 00097720 subps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00097723 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00097726 shufps xmm1, xmm0, 0x00
    c.xmm[0] = c.xmm[1];  // 0009772A movaps xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x909EE0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0009772D movaps xmm1, [0x00909EE0]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_min(a, b); } }  // 00097734 minps xmm1, xmm2
    { uint32_t ea = (uint32_t)(0x909EE0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00097737 movaps [0x00909EE0], xmm1
    { uint32_t ea = (uint32_t)(0x909EF0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0009773E movaps xmm1, [0x00909EF0]
    c.eax = c.eax + c.esi;  // 00097745 add eax, esi
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00097747 addps xmm0, xmm3
    c.ebx = c.ebx + c.esi;  // 0009774A add ebx, esi
    c.ecx = c.ecx + c.esi;  // 0009774C add ecx, esi
    c.edx = c.edx + c.esi;  // 0009774E add edx, esi
    ua = c.eax; ub = c.edi;
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 00097752 maxps xmm1, xmm0
    { uint32_t ea = (uint32_t)(0x909EF0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00097755 movaps [0x00909EF0], xmm1
    if (ua != ub) goto loc_000976C0;  // 0009775C jnz 0x000976C0
    goto loc_000977E3;  // 00097762 jmp 0x000977E3
loc_00097764:
    if (c.eax == c.edi) goto loc_000977E3;  // 00097766 jz 0x000977E3
    LoadSS(c, 3, R32(0x83EB20u));  // 00097768 movss xmm3, dword ptr [0x0083EB20]
    { X86Xmm a = c.xmm[3], b = c.xmm[3]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 00097770 shufps xmm3, xmm3, 0x00
    c.xmm[4] = c.xmm[3];  // 00097774 movaps xmm4, xmm3
    { X86Xmm a = c.xmm[4], b = c.xmm[3]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 00097777 shufps xmm4, xmm3, 0x00
    goto loc_00097780;  // 0009777B jmp 0x00097780
loc_00097780:
    LoadSS(c, 0, R32(c.edx));  // 00097780 movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x909ED0u);  // 00097784 addss xmm0, [0x00909ED0]
    W32(c.edx, c.xmm[0].u[0]);  // 0009778C movss [edx], xmm0
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00097790 movups xmm0, [eax]
    c.xmm[1] = c.xmm[0];  // 00097793 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[0]; }  // 00097796 shufps xmm1, xmm0, 0x10
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0009779A shufps xmm1, xmm0, 0xA8
    c.xmm[2] = c.xmm[0];  // 0009779E movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[0]; }  // 000977A1 shufps xmm2, xmm0, 0x10
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000977A5 shufps xmm2, xmm0, 0xA8
    c.xmm[0] = c.xmm[3];  // 000977A9 movaps xmm0, xmm3
    { X86Xmm a = c.xmm[0], b = c.xmm[3]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000977AC shufps xmm0, xmm3, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a - b; } }  // 000977B0 subps xmm1, xmm0
    c.xmm[0] = c.xmm[4];  // 000977B3 movaps xmm0, xmm4
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000977B6 addps xmm0, xmm2
    { uint32_t ea = (uint32_t)(0x909EE0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000977B9 movaps xmm2, [0x00909EE0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_min(a, b); } }  // 000977C0 minps xmm2, xmm1
    { uint32_t ea = (uint32_t)(0x909EF0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000977C3 movaps xmm1, [0x00909EF0]
    c.eax = c.eax + c.esi;  // 000977CA add eax, esi
    c.edx = c.edx + c.esi;  // 000977CC add edx, esi
    ua = c.eax; ub = c.edi;
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 000977D0 maxps xmm1, xmm0
    { uint32_t ea = (uint32_t)(0x909EE0u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 000977D3 movaps [0x00909EE0], xmm2
    { uint32_t ea = (uint32_t)(0x909EF0u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000977DA movaps [0x00909EF0], xmm1
    if (ua != ub) goto loc_00097780;  // 000977E1 jnz 0x00097780
loc_000977E3:
    c.ecx = R32(c.ebp + 0xCu);  // 000977E3 mov ecx, [ebp+0x0C]
    c.edx = R32(c.ebp + 0x8u);  // 000977E6 mov edx, [ebp+0x08]
    c.eax = 0u;  // 000977E9 xor eax, eax
    W32(c.ecx, c.eax);  // 000977EB mov [ecx], eax
    W32(c.edx, c.eax);  // 000977ED mov [edx], eax
    W32(0x909ECCu, c.eax);  // 000977EF mov [0x00909ECC], eax
    W32(0x909EC8u, c.eax);  // 000977F4 mov [0x00909EC8], eax
loc_000977F9:
    c.edi = Pop(c);  // 000977F9 pop edi
    c.esi = Pop(c);  // 000977FA pop esi
    c.ebx = Pop(c);  // 000977FB pop ebx
    c.esp = c.ebp;  // 000977FC mov esp, ebp
    c.ebp = Pop(c);  // 000977FE pop ebp
    return Ret(c, 0x8);  // 000977FF ret 0x08
}

// nglComputeObjectLights: up to four object lights of the current light set for the node, at its bounding sphere's centre (0x6ffc0): directions = -light direction in object space (0x49750, lane 3 0), colours r[4], g[4], b[4] (one lane per light), then the set's ambient; unused slots zero (ret 0xc)
void nglComputeObjectLights(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00070200 push ebp
    c.ebp = c.esp;  // 00070201 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00070203 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xC4u;  // 00070206 sub esp, 0xC4
    Push(c, c.ebx);  // 0007020C push ebx
    Push(c, c.esi);  // 0007020D push esi
    Push(c, c.edi);  // 0007020E push edi
    c.ebx = R32(c.ebp + 0x8u);  // 0007020F mov ebx, [ebp+0x08]
    c.ecx = c.ebx;  // 00070212 mov ecx, ebx
    c.edx = R32(c.ecx);  // 00070214 mov edx, [ecx]
    W32(c.esp + 0x50u, c.edx);  // 00070216 mov [esp+0x50], edx
    c.edx = R32(c.ecx + 0x4u);  // 0007021A mov edx, [ecx+0x04]
    W32(c.esp + 0x54u, c.edx);  // 0007021D mov [esp+0x54], edx
    c.edx = R32(c.ecx + 0x8u);  // 00070221 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00070224 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x58u, c.edx);  // 00070227 mov [esp+0x58], edx
    W32(c.esp + 0x5Cu, c.ecx);  // 0007022B mov [esp+0x5C], ecx
    c.eax = R32(c.ebx + 0x88u);  // 0007022F mov eax, [ebx+0x88]
    { uint32_t ea = (uint32_t)(c.eax + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00070235 movaps xmm0, [eax+0x20]
    c.edx = c.ebx + 0x10u;  // 00070239 lea edx, [ebx+0x10]
    c.ecx = R32(c.edx);  // 0007023C mov ecx, [edx]
    W32(c.esp + 0x40u, c.ecx);  // 0007023E mov [esp+0x40], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00070242 mov ecx, [edx+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 00070245 mov [esp+0x44], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00070249 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0007024C mov edx, [edx+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0007024F movaps xmm2, [esp+0x50]
    W32(c.esp + 0x48u, c.ecx);  // 00070254 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 00070258 mov [esp+0x4C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0007025C movaps xmm3, [esp+0x40]
    c.ecx = c.ebx + 0x20u;  // 00070261 lea ecx, [ebx+0x20]
    c.edx = R32(c.ecx);  // 00070264 mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 00070266 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 0007026A mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0007026D mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 00070271 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00070274 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 00070277 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.ecx);  // 0007027B mov [esp+0x3C], ecx
    c.edx = c.ebx + 0x30u;  // 0007027F lea edx, [ebx+0x30]
    c.ecx = R32(c.edx);  // 00070282 mov ecx, [edx]
    W32(c.esp + 0x20u, c.ecx);  // 00070284 mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00070288 mov ecx, [edx+0x04]
    c.eax = c.eax + 0x20u;  // 0007028B add eax, 0x20
    c.eax = R32(0x902E44u);  // 0007028E mov eax, [0x00902E44]
    c.eax = R32(c.eax + 0x20u);  // 00070293 mov eax, [eax+0x20]
    W32(c.esp + 0x24u, c.ecx);  // 00070296 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0007029A mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0007029D mov edx, [edx+0x0C]
    c.xmm[1] = c.xmm[0];  // 000702A0 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000702A3 shufps xmm1, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000702A7 mulps xmm2, xmm1
    W32(c.esp + 0x28u, c.ecx);  // 000702AA mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 000702AE mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000702B2 movaps xmm1, [esp+0x20]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000702B7 addps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 000702BA movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000702BD shufps xmm2, xmm0, 0x55
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000702C1 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 000702C4 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000702C7 shufps xmm2, xmm0, 0xAA
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000702CB movaps xmm0, [esp+0x30]
    c.esi = 0u;  // 000702D0 xor esi, esi
    ua = c.eax;
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000702D4 addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000702D7 mulps xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000702DA addps xmm1, xmm0
    W32(c.esp + 0x14u, c.esi);  // 000702DD mov [esp+0x14], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000702E1 movaps [esp+0x50], xmm1
    W32(c.esp + 0x18u, c.eax);  // 000702E6 mov [esp+0x18], eax
    if (ua == 0) goto loc_00070460;  // 000702EA jz 0x00070460
    c.ecx = R32(c.ebp + 0xCu);  // 000702F0 mov ecx, [ebp+0x0C]
    c.edi = R32(c.ebp + 0x10u);  // 000702F3 mov edi, [ebp+0x10]
    W32(c.esp + 0x1Cu, c.ecx);  // 000702F6 mov [esp+0x1C], ecx
    c.edi = c.edi + 0x20u;  // 000702FA add edi, 0x20
    goto loc_00070310;  // 000702FD jmp 0x00070310
loc_000702FF:
    c.esi = R32(c.esp + 0x14u);  // 000702FF mov esi, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 00070303 mov eax, [esp+0x18]
    goto loc_00070310;  // 00070307 jmp 0x00070310
loc_00070310:
    if (c.eax == R32(0x902E44u)) goto loc_0007045B;  // 00070316 jz 0x0007045B
    c.ecx = R32(c.eax + 0x28u);  // 0007031C mov ecx, [eax+0x28]
    ua = c.ecx; ub = 0x0u;
    c.ecx = c.ecx - 0x0u;  // 0007031F sub ecx, 0x00
    if (ua != ub) {  // 00070322 jz 0x00070330
        c.ecx = c.ecx - 1u;  // 00070324 dec ecx
        if (c.ecx != 0) {  // 00070325 jz 0x0007032B
            c.esi = 0u;  // 00070327 xor esi, esi
            goto loc_0007034A;  // 00070329 jmp 0x0007034A
        }
        c.esi = R32(c.eax + 0x2Cu);  // 0007032B mov esi, [eax+0x2C]
        goto loc_0007034A;  // 0007032E jmp 0x0007034A
    }
    c.eax = R32(c.eax + 0x2Cu);  // 00070330 mov eax, [eax+0x2C]
    c.edx = c.esp + 0x50u;  // 00070333 lea edx, [esp+0x50]
    Push(c, c.edx);  // 00070337 push edx
    Push(c, c.eax);  // 00070338 push eax
    c.ecx = c.esp + 0x78u;  // 00070339 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 0007033D push ecx
    CallAt(c, 0x0006FFC0, 0x00070343);  // 0007033E call 0x0006FFC0
    c.esp = c.esp + 0xCu;  // 00070343 add esp, 0x0C
    c.esi = c.esp + 0x70u;  // 00070346 lea esi, [esp+0x70]
loc_0007034A:
    { uint32_t ea = (uint32_t)(c.esi); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0007034A movaps xmm1, [esi]
    { uint32_t ea = (uint32_t)(0x7BEAC0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0007034D movaps xmm0, [0x007BEAC0]
    c.edx = c.esp + 0x90u;  // 00070354 lea edx, [esp+0x90]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a ^ b; } }  // 0007035B xorps xmm0, xmm1
    Push(c, c.edx);  // 0007035E push edx
    c.ecx = c.ebx;  // 0007035F mov ecx, ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x64u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00070361 movaps [esp+0x64], xmm0
    CallAt(c, 0x00049750, 0x0007036B);  // 00070366 call 0x00049750
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0007036B movaps xmm0, [esp+0x60]
    c.ecx = c.eax;  // 00070370 mov ecx, eax
    c.edx = R32(c.ecx);  // 00070372 mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 00070374 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 00070378 mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0007037B mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 0007037F mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00070382 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 00070385 mov [esp+0x38], edx
    c.edx = c.eax + 0x10u;  // 00070389 lea edx, [eax+0x10]
    W32(c.esp + 0x3Cu, c.ecx);  // 0007038C mov [esp+0x3C], ecx
    c.ecx = R32(c.edx);  // 00070390 mov ecx, [edx]
    W32(c.esp + 0x40u, c.ecx);  // 00070392 mov [esp+0x40], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00070396 mov ecx, [edx+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 00070399 mov [esp+0x44], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0007039D mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000703A0 mov edx, [edx+0x0C]
    c.eax = c.eax + 0x20u;  // 000703A3 add eax, 0x20
    W32(c.esp + 0x48u, c.ecx);  // 000703A6 mov [esp+0x48], ecx
    c.ecx = R32(c.eax);  // 000703AA mov ecx, [eax]
    c.xmm[1] = c.xmm[0];  // 000703AC movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000703AF shufps xmm1, xmm0, 0x00
    c.xmm[2] = c.xmm[1];  // 000703B3 movaps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000703B6 movaps xmm1, [esp+0x30]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000703BB mulps xmm1, xmm2
    W32(c.esp + 0x4Cu, c.edx);  // 000703BE mov [esp+0x4C], edx
    c.edx = R32(c.eax + 0x4u);  // 000703C2 mov edx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000703C5 movaps xmm3, [esp+0x40]
    W32(c.esp + 0x20u, c.ecx);  // 000703CA mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000703CE mov ecx, [eax+0x08]
    c.xmm[2] = c.xmm[0];  // 000703D1 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000703D4 shufps xmm2, xmm0, 0x55
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000703D8 mulps xmm3, xmm2
    W32(c.esp + 0x24u, c.edx);  // 000703DB mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 000703DF mov edx, [eax+0x0C]
    c.xmm[2] = c.xmm[0];  // 000703E2 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000703E5 shufps xmm2, xmm0, 0xAA
    W32(c.esp + 0x28u, c.ecx);  // 000703E9 mov [esp+0x28], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 000703ED mov ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.edx);  // 000703F1 mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000703F5 movaps xmm0, [esp+0x20]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000703FA mulps xmm0, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000703FD addps xmm1, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00070400 addps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 00070403 movaps xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x7BEB40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00070406 movaps xmm1, [0x007BEB40]
    c.xmm[2] = c.xmm[0];  // 0007040D movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 00070410 shufps xmm2, xmm1, 0x0A
    { X86Xmm a = c.xmm[0], b = c.xmm[2]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[2]; }  // 00070414 shufps xmm0, xmm2, 0x84
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00070418 movups [ecx], xmm0
    c.eax = R32(c.esi + 0x10u);  // 0007041B mov eax, [esi+0x10]
    W32(c.edi - 0x20u, c.eax);  // 0007041E mov [edi-0x20], eax
    c.edx = R32(c.esi + 0x14u);  // 00070421 mov edx, [esi+0x14]
    W32(c.edi - 0x10u, c.edx);  // 00070424 mov [edi-0x10], edx
    c.eax = R32(c.esi + 0x18u);  // 00070427 mov eax, [esi+0x18]
    W32(c.edi, c.eax);  // 0007042A mov [edi], eax
    c.eax = R32(c.esp + 0x14u);  // 0007042C mov eax, [esp+0x14]
    c.eax = c.eax + 1u;  // 00070430 inc eax
    c.ecx = c.ecx + 0x10u;  // 00070431 add ecx, 0x10
    c.edi = c.edi + 0x4u;  // 00070434 add edi, 0x04
    ua = c.eax; ub = 0x4u;
    W32(c.esp + 0x14u, c.eax);  // 0007043A mov [esp+0x14], eax
    W32(c.esp + 0x1Cu, c.ecx);  // 0007043E mov [esp+0x1C], ecx
    if (ua != ub) {  // 00070442 jz 0x00070457
        c.ecx = R32(c.esp + 0x18u);  // 00070444 mov ecx, [esp+0x18]
        c.eax = R32(c.ecx + 0x20u);  // 00070448 mov eax, [ecx+0x20]
        ua = c.eax;
        W32(c.esp + 0x18u, c.eax);  // 0007044D mov [esp+0x18], eax
        if (ua != 0) goto loc_000702FF;  // 00070451 jnz 0x000702FF
    }
    c.esi = R32(c.esp + 0x14u);  // 00070457 mov esi, [esp+0x14]
loc_0007045B:
    if (int32_t(c.esi) >= int32_t(0x4u)) goto loc_000704BC;  // 0007045E jnl 0x000704BC
loc_00070460:
    c.edx = R32(c.ebp + 0x10u);  // 00070460 mov edx, [ebp+0x10]
    c.ebx = R32(c.ebp + 0xCu);  // 00070463 mov ebx, [ebp+0x0C]
    c.xmm[0] = X86Xmm{};  // 00070466 xorps xmm0, xmm0
    c.eax = c.esi;  // 00070469 mov eax, esi
    c.eax = c.eax << 4u;  // 0007046B shl eax, 0x04
    c.ecx = c.edx + c.esi * 4 + 0x20u;  // 0007046E lea ecx, [edx+esi*4+0x20]
    c.edx = 0x4u;  // 00070472 mov edx, 0x04
    c.eax = c.eax + c.ebx;  // 00070477 add eax, ebx
    c.edx = c.edx - c.esi;  // 00070479 sub edx, esi
    goto loc_00070480;  // 0007047B jmp 0x00070480
loc_00070480:
    c.edi = R32(0x7BEB20u);  // 00070480 mov edi, [0x007BEB20]
    c.esi = c.eax;  // 00070486 mov esi, eax
    W32(c.esi, c.edi);  // 00070488 mov [esi], edi
    c.edi = R32(0x7BEB24u);  // 0007048A mov edi, [0x007BEB24]
    W32(c.esi + 0x4u, c.edi);  // 00070490 mov [esi+0x04], edi
    c.edi = R32(0x7BEB28u);  // 00070493 mov edi, [0x007BEB28]
    W32(c.esi + 0x8u, c.edi);  // 00070499 mov [esi+0x08], edi
    c.edi = R32(0x7BEB2Cu);  // 0007049C mov edi, [0x007BEB2C]
    W32(c.esi + 0xCu, c.edi);  // 000704A2 mov [esi+0x0C], edi
    W32(c.ecx - 0x20u, c.xmm[0].u[0]);  // 000704A5 movss [ecx-0x20], xmm0
    W32(c.ecx - 0x10u, c.xmm[0].u[0]);  // 000704AA movss [ecx-0x10], xmm0
    W32(c.ecx, c.xmm[0].u[0]);  // 000704AF movss [ecx], xmm0
    c.eax = c.eax + 0x10u;  // 000704B3 add eax, 0x10
    c.ecx = c.ecx + 0x4u;  // 000704B6 add ecx, 0x04
    c.edx = c.edx - 1u;  // 000704B9 dec edx
    if (c.edx != 0) goto loc_00070480;  // 000704BA jnz 0x00070480
loc_000704BC:
    c.eax = R32(0x902E44u);  // 000704BC mov eax, [0x00902E44]
    c.ecx = R32(c.ebp + 0x10u);  // 000704C1 mov ecx, [ebp+0x10]
    c.eax = c.eax + 0x60u;  // 000704C4 add eax, 0x60
    c.edx = R32(c.eax);  // 000704C7 mov edx, [eax]
    c.ecx = c.ecx + 0x30u;  // 000704C9 add ecx, 0x30
    W32(c.ecx, c.edx);  // 000704CC mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 000704CE mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 000704D1 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 000704D4 mov edx, [eax+0x08]
    c.edi = Pop(c);  // 000704D7 pop edi
    W32(c.ecx + 0x8u, c.edx);  // 000704D8 mov [ecx+0x08], edx
    c.eax = R32(c.eax + 0xCu);  // 000704DB mov eax, [eax+0x0C]
    c.esi = Pop(c);  // 000704DE pop esi
    W32(c.ecx + 0xCu, c.eax);  // 000704DF mov [ecx+0x0C], eax
    c.ebx = Pop(c);  // 000704E2 pop ebx
    c.esp = c.ebp;  // 000704E3 mov esp, ebp
    c.ebp = Pop(c);  // 000704E5 pop ebp
    return Ret(c);  // 000704E6 ret
}

// CRT_qsort: qsort: the array (base, count, size) sorted with the compare function, as the CRT does (a partition stack of 30 levels, short runs by selection through 0x1ef810, swaps byte by byte)
void CRT_qsort(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 001EF880 mov eax, [esp+0x08]
    c.esp = c.esp - 0x100u;  // 001EF884 sub esp, 0x100
    if (c.eax < 0x2u) goto loc_001EFAFC;  // 001EF88D jb 0x001EFAFC
    Push(c, c.ebp);  // 001EF893 push ebp
    c.ebp = R32(c.esp + 0x110u);  // 001EF894 mov ebp, [esp+0x110]
    if (c.ebp == 0) goto loc_001EFAFB;  // 001EF89D jz 0x001EFAFB
    Push(c, c.ebx);  // 001EF8A3 push ebx
    c.ebx = R32(c.esp + 0x10Cu);  // 001EF8A4 mov ebx, [esp+0x10C]
    Push(c, c.esi);  // 001EF8AB push esi
    c.esi = c.eax - 0x1u;  // 001EF8AC lea esi, [eax-0x01]
    c.esi = uint32_t(int32_t(c.esi) * int32_t(c.ebp));  // 001EF8AF imul esi, ebp
    c.esi = c.esi + c.ebx;  // 001EF8B2 add esi, ebx
    W32(c.esp + 0x14u, 0x0u);  // 001EF8B4 mov dword ptr [esp+0x14], 0x00
    W32(c.esp + 0xCu, c.ebx);  // 001EF8BC mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.esi);  // 001EF8C0 mov [esp+0x10], esi
    Push(c, c.edi);  // 001EF8C4 push edi
loc_001EF8C5:
    c.eax = c.esi;  // 001EF8C5 mov eax, esi
    c.eax = c.eax - c.ebx;  // 001EF8C7 sub eax, ebx
    c.edx = 0u;  // 001EF8C9 xor edx, edx
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.ebp; if (!d) x86_trap(c, 0x1EF8CB, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0x1EF8CB, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 001EF8CB div ebp
    c.eax = c.eax + 1u;  // 001EF8CD inc eax
    if (c.eax > 0x8u) goto loc_001EF90F;  // 001EF8D1 jnbe 0x001EF90F
    c.eax = R32(c.esp + 0x120u);  // 001EF8D3 mov eax, [esp+0x120]
    Push(c, c.eax);  // 001EF8DA push eax
    Push(c, c.ebp);  // 001EF8DB push ebp
    Push(c, c.ebx);  // 001EF8DC push ebx
    c.eax = c.esi;  // 001EF8DD mov eax, esi
    CallAt(c, 0x001EF810, 0x001EF8E4);  // 001EF8DF call 0x001EF810
    c.esp = c.esp + 0xCu;  // 001EF8E4 add esp, 0x0C
loc_001EF8E7:
    c.eax = R32(c.esp + 0x18u);  // 001EF8E7 mov eax, [esp+0x18]
    c.eax = c.eax - 1u;  // 001EF8EB dec eax
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 001EF8EC mov [esp+0x18], eax
    if (int32_t(ua) < 0) goto loc_001EFAF8;  // 001EF8F0 js 0x001EFAF8
    c.edx = R32(c.esp + c.eax * 4 + 0x20u);  // 001EF8F6 mov edx, [esp+eax*4+0x20]
    c.eax = R32(c.esp + c.eax * 4 + 0x98u);  // 001EF8FA mov eax, [esp+eax*4+0x98]
    W32(c.esp + 0x10u, c.edx);  // 001EF901 mov [esp+0x10], edx
    W32(c.esp + 0x14u, c.eax);  // 001EF905 mov [esp+0x14], eax
    c.ebx = c.edx;  // 001EF909 mov ebx, edx
    c.esi = c.eax;  // 001EF90B mov esi, eax
    goto loc_001EF8C5;  // 001EF90D jmp 0x001EF8C5
loc_001EF90F:
    c.eax = c.eax >> 1u;  // 001EF90F shr eax, 0x01
    c.eax = uint32_t(int32_t(c.eax) * int32_t(c.ebp));  // 001EF911 imul eax, ebp
    c.eax = c.eax + c.ebx;  // 001EF914 add eax, ebx
    c.edi = c.eax;  // 001EF916 mov edi, eax
    Push(c, c.edi);  // 001EF918 push edi
    Push(c, c.ebx);  // 001EF919 push ebx
    CallAt(c, R32(c.esp + 0x128u), 0x001EF921);  // 001EF91A call [esp+0x128]
    c.esp = c.esp + 0x8u;  // 001EF921 add esp, 0x08
    if (int32_t(c.eax) <= 0) goto loc_001EF94A;  // 001EF926 jle 0x001EF94A
    ua = c.ebx; ub = c.edi;
    c.eax = c.edi;  // 001EF92A mov eax, edi
    if (ua == ub) goto loc_001EF94A;  // 001EF92C jz 0x001EF94A
    c.ecx = c.ebx;  // 001EF92E mov ecx, ebx
    c.ecx = c.ecx - c.edi;  // 001EF930 sub ecx, edi
    c.esi = c.ebp;  // 001EF932 mov esi, ebp
loc_001EF934:
    SetLow8(c.ebx, uint32_t(R8(c.eax)));  // 001EF934 mov bl, byte ptr [eax]
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.eax * 1)));  // 001EF936 mov dl, byte ptr [ecx+eax*1]
    W8(c.ecx + c.eax * 1, uint8_t((c.ebx & 0xFF)));  // 001EF939 mov byte ptr [ecx+eax*1], bl
    W8(c.eax, uint8_t((c.edx & 0xFF)));  // 001EF93C mov byte ptr [eax], dl
    c.eax = c.eax + 1u;  // 001EF93E inc eax
    c.esi = c.esi - 1u;  // 001EF93F dec esi
    if (c.esi != 0) goto loc_001EF934;  // 001EF940 jnz 0x001EF934
    c.ebx = R32(c.esp + 0x10u);  // 001EF942 mov ebx, [esp+0x10]
    c.esi = R32(c.esp + 0x14u);  // 001EF946 mov esi, [esp+0x14]
loc_001EF94A:
    Push(c, c.esi);  // 001EF94A push esi
    Push(c, c.ebx);  // 001EF94B push ebx
    CallAt(c, R32(c.esp + 0x128u), 0x001EF953);  // 001EF94C call [esp+0x128]
    c.esp = c.esp + 0x8u;  // 001EF953 add esp, 0x08
    if (int32_t(c.eax) <= 0) goto loc_001EF97C;  // 001EF958 jle 0x001EF97C
    ua = c.ebx; ub = c.esi;
    c.eax = c.esi;  // 001EF95C mov eax, esi
    if (ua == ub) goto loc_001EF97C;  // 001EF95E jz 0x001EF97C
    c.ecx = c.ebx;  // 001EF960 mov ecx, ebx
    c.ecx = c.ecx - c.esi;  // 001EF962 sub ecx, esi
    c.esi = c.ebp;  // 001EF964 mov esi, ebp
loc_001EF966:
    SetLow8(c.ebx, uint32_t(R8(c.eax)));  // 001EF966 mov bl, byte ptr [eax]
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.eax * 1)));  // 001EF968 mov dl, byte ptr [ecx+eax*1]
    W8(c.ecx + c.eax * 1, uint8_t((c.ebx & 0xFF)));  // 001EF96B mov byte ptr [ecx+eax*1], bl
    W8(c.eax, uint8_t((c.edx & 0xFF)));  // 001EF96E mov byte ptr [eax], dl
    c.eax = c.eax + 1u;  // 001EF970 inc eax
    c.esi = c.esi - 1u;  // 001EF971 dec esi
    if (c.esi != 0) goto loc_001EF966;  // 001EF972 jnz 0x001EF966
    c.ebx = R32(c.esp + 0x10u);  // 001EF974 mov ebx, [esp+0x10]
    c.esi = R32(c.esp + 0x14u);  // 001EF978 mov esi, [esp+0x14]
loc_001EF97C:
    Push(c, c.esi);  // 001EF97C push esi
    Push(c, c.edi);  // 001EF97D push edi
    CallAt(c, R32(c.esp + 0x128u), 0x001EF985);  // 001EF97E call [esp+0x128]
    c.esp = c.esp + 0x8u;  // 001EF985 add esp, 0x08
    if (int32_t(c.eax) <= 0) goto loc_001EF9AA;  // 001EF98A jle 0x001EF9AA
    ua = c.edi; ub = c.esi;
    c.eax = c.esi;  // 001EF98E mov eax, esi
    if (ua == ub) goto loc_001EF9AA;  // 001EF990 jz 0x001EF9AA
    c.ecx = c.edi;  // 001EF992 mov ecx, edi
    c.ecx = c.ecx - c.esi;  // 001EF994 sub ecx, esi
    c.esi = c.ebp;  // 001EF996 mov esi, ebp
loc_001EF998:
    SetLow8(c.ebx, uint32_t(R8(c.eax)));  // 001EF998 mov bl, byte ptr [eax]
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.eax * 1)));  // 001EF99A mov dl, byte ptr [ecx+eax*1]
    W8(c.ecx + c.eax * 1, uint8_t((c.ebx & 0xFF)));  // 001EF99D mov byte ptr [ecx+eax*1], bl
    W8(c.eax, uint8_t((c.edx & 0xFF)));  // 001EF9A0 mov byte ptr [eax], dl
    c.eax = c.eax + 1u;  // 001EF9A2 inc eax
    c.esi = c.esi - 1u;  // 001EF9A3 dec esi
    if (c.esi != 0) goto loc_001EF998;  // 001EF9A4 jnz 0x001EF998
    c.ebx = R32(c.esp + 0x10u);  // 001EF9A6 mov ebx, [esp+0x10]
loc_001EF9AA:
    c.esi = R32(c.esp + 0x14u);  // 001EF9AA mov esi, [esp+0x14]
    c.edi = c.edi;  // 001EF9AE mov edi, edi
loc_001EF9B0:
    if (c.edi <= c.ebx) goto loc_001EF9D0;  // 001EF9B2 jbe 0x001EF9D0
loc_001EF9B4:
    c.ebx = c.ebx + c.ebp;  // 001EF9B4 add ebx, ebp
    if (c.ebx >= c.edi) goto loc_001EF9D0;  // 001EF9B8 jnb 0x001EF9D0
    Push(c, c.edi);  // 001EF9BA push edi
    Push(c, c.ebx);  // 001EF9BB push ebx
    CallAt(c, R32(c.esp + 0x128u), 0x001EF9C3);  // 001EF9BC call [esp+0x128]
    c.esp = c.esp + 0x8u;  // 001EF9C3 add esp, 0x08
    if (int32_t(c.eax) <= 0) goto loc_001EF9B4;  // 001EF9C8 jle 0x001EF9B4
    if (c.edi > c.ebx) goto loc_001EF9F0;  // 001EF9CC jnbe 0x001EF9F0
    c.edi = c.edi;  // 001EF9CE mov edi, edi
loc_001EF9D0:
    c.eax = R32(c.esp + 0x14u);  // 001EF9D0 mov eax, [esp+0x14]
    c.ebx = c.ebx + c.ebp;  // 001EF9D4 add ebx, ebp
    if (c.ebx > c.eax) goto loc_001EF9F0;  // 001EF9D8 jnbe 0x001EF9F0
    Push(c, c.edi);  // 001EF9DA push edi
    Push(c, c.ebx);  // 001EF9DB push ebx
    CallAt(c, R32(c.esp + 0x128u), 0x001EF9E3);  // 001EF9DC call [esp+0x128]
    c.esp = c.esp + 0x8u;  // 001EF9E3 add esp, 0x08
    if (int32_t(c.eax) <= 0) goto loc_001EF9D0;  // 001EF9E8 jle 0x001EF9D0
    c.ebx = c.ebx;  // 001EF9EA lea ebx, [ebx]
loc_001EF9F0:
    c.esi = c.esi - c.ebp;  // 001EF9F0 sub esi, ebp
    if (c.esi > c.edi) {  // 001EF9F4 jbe 0x001EFA06
        Push(c, c.edi);  // 001EF9F6 push edi
        Push(c, c.esi);  // 001EF9F7 push esi
        CallAt(c, R32(c.esp + 0x128u), 0x001EF9FF);  // 001EF9F8 call [esp+0x128]
        c.esp = c.esp + 0x8u;  // 001EF9FF add esp, 0x08
        if (int32_t(c.eax) > 0) goto loc_001EF9F0;  // 001EFA04 jnle 0x001EF9F0
    }
    ua = c.ebx; ub = c.esi;
    if (c.ebx > c.esi) goto loc_001EFA4C;  // 001EFA08 jnbe 0x001EFA4C
    c.eax = c.esi;  // 001EFA0A mov eax, esi
    if (ua == ub) goto loc_001EFA3D;  // 001EFA0C jz 0x001EFA3D
    c.ecx = R32(c.esp + 0x11Cu);  // 001EFA0E mov ecx, [esp+0x11C]
    c.ebp = c.ebx;  // 001EFA15 mov ebp, ebx
    c.ebp = c.ebp - c.esi;  // 001EFA17 sub ebp, esi
    W32(c.esp + 0x1Cu, c.ecx);  // 001EFA19 mov [esp+0x1C], ecx
    c.ecx = c.ecx;  // 001EFA1D lea ecx, [ecx]
loc_001EFA20:
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebp * 1)));  // 001EFA20 mov cl, byte ptr [eax+ebp*1]
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 001EFA23 mov dl, byte ptr [eax]
    W8(c.eax + c.ebp * 1, uint8_t((c.edx & 0xFF)));  // 001EFA25 mov byte ptr [eax+ebp*1], dl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001EFA28 mov byte ptr [eax], cl
    c.ecx = R32(c.esp + 0x1Cu);  // 001EFA2A mov ecx, [esp+0x1C]
    c.eax = c.eax + 1u;  // 001EFA2E inc eax
    c.ecx = c.ecx - 1u;  // 001EFA2F dec ecx
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.ecx);  // 001EFA30 mov [esp+0x1C], ecx
    if (ua != 0) goto loc_001EFA20;  // 001EFA34 jnz 0x001EFA20
    c.ebp = R32(c.esp + 0x11Cu);  // 001EFA36 mov ebp, [esp+0x11C]
loc_001EFA3D:
    if (c.edi != c.esi) goto loc_001EF9B0;  // 001EFA3F jnz 0x001EF9B0
    c.edi = c.ebx;  // 001EFA45 mov edi, ebx
    goto loc_001EF9B0;  // 001EFA47 jmp 0x001EF9B0
loc_001EFA4C:
    c.esi = c.esi + c.ebp;  // 001EFA4C add esi, ebp
    if (c.edi >= c.esi) goto loc_001EFA70;  // 001EFA50 jnb 0x001EFA70
loc_001EFA52:
    c.esi = c.esi - c.ebp;  // 001EFA52 sub esi, ebp
    if (c.esi <= c.edi) goto loc_001EFA70;  // 001EFA56 jbe 0x001EFA70
    Push(c, c.edi);  // 001EFA58 push edi
    Push(c, c.esi);  // 001EFA59 push esi
    CallAt(c, R32(c.esp + 0x128u), 0x001EFA61);  // 001EFA5A call [esp+0x128]
    c.esp = c.esp + 0x8u;  // 001EFA61 add esp, 0x08
    if (c.eax == 0) goto loc_001EFA52;  // 001EFA66 jz 0x001EFA52
    if (c.edi < c.esi) goto loc_001EFA8A;  // 001EFA6A jb 0x001EFA8A
    c.esp = c.esp;  // 001EFA6C lea esp, [esp]
loc_001EFA70:
    c.eax = R32(c.esp + 0x10u);  // 001EFA70 mov eax, [esp+0x10]
    c.esi = c.esi - c.ebp;  // 001EFA74 sub esi, ebp
    if (c.esi <= c.eax) goto loc_001EFA8E;  // 001EFA78 jbe 0x001EFA8E
    Push(c, c.edi);  // 001EFA7A push edi
    Push(c, c.esi);  // 001EFA7B push esi
    CallAt(c, R32(c.esp + 0x128u), 0x001EFA83);  // 001EFA7C call [esp+0x128]
    c.esp = c.esp + 0x8u;  // 001EFA83 add esp, 0x08
    if (c.eax == 0) goto loc_001EFA70;  // 001EFA88 jz 0x001EFA70
loc_001EFA8A:
    c.eax = R32(c.esp + 0x10u);  // 001EFA8A mov eax, [esp+0x10]
loc_001EFA8E:
    c.edx = R32(c.esp + 0x14u);  // 001EFA8E mov edx, [esp+0x14]
    c.ecx = c.edx;  // 001EFA92 mov ecx, edx
    c.edi = c.esi;  // 001EFA94 mov edi, esi
    c.ecx = c.ecx - c.ebx;  // 001EFA96 sub ecx, ebx
    c.edi = c.edi - c.eax;  // 001EFA98 sub edi, eax
    if (int32_t(c.edi) >= int32_t(c.ecx)) {  // 001EFA9C jl 0x001EFACB
        if (c.eax < c.esi) {  // 001EFAA0 jnb 0x001EFAB6
            c.ecx = R32(c.esp + 0x18u);  // 001EFAA2 mov ecx, [esp+0x18]
            W32(c.esp + c.ecx * 4 + 0x20u, c.eax);  // 001EFAA6 mov [esp+ecx*4+0x20], eax
            W32(c.esp + c.ecx * 4 + 0x98u, c.esi);  // 001EFAAA mov [esp+ecx*4+0x98], esi
            c.ecx = c.ecx + 1u;  // 001EFAB1 inc ecx
            W32(c.esp + 0x18u, c.ecx);  // 001EFAB2 mov [esp+0x18], ecx
        }
        if (c.ebx >= c.edx) goto loc_001EF8E7;  // 001EFAB8 jnb 0x001EF8E7
        c.esi = R32(c.esp + 0x14u);  // 001EFABE mov esi, [esp+0x14]
        W32(c.esp + 0x10u, c.ebx);  // 001EFAC2 mov [esp+0x10], ebx
        goto loc_001EF8C5;  // 001EFAC6 jmp 0x001EF8C5
    }
    if (c.ebx < c.edx) {  // 001EFACD jnb 0x001EFAE3
        c.ecx = R32(c.esp + 0x18u);  // 001EFACF mov ecx, [esp+0x18]
        W32(c.esp + c.ecx * 4 + 0x20u, c.ebx);  // 001EFAD3 mov [esp+ecx*4+0x20], ebx
        W32(c.esp + c.ecx * 4 + 0x98u, c.edx);  // 001EFAD7 mov [esp+ecx*4+0x98], edx
        c.ecx = c.ecx + 1u;  // 001EFADE inc ecx
        W32(c.esp + 0x18u, c.ecx);  // 001EFADF mov [esp+0x18], ecx
    }
    if (c.eax >= c.esi) goto loc_001EF8E7;  // 001EFAE5 jnb 0x001EF8E7
    c.ebx = R32(c.esp + 0x10u);  // 001EFAEB mov ebx, [esp+0x10]
    W32(c.esp + 0x14u, c.esi);  // 001EFAEF mov [esp+0x14], esi
    goto loc_001EF8C5;  // 001EFAF3 jmp 0x001EF8C5
loc_001EFAF8:
    c.edi = Pop(c);  // 001EFAF8 pop edi
    c.esi = Pop(c);  // 001EFAF9 pop esi
    c.ebx = Pop(c);  // 001EFAFA pop ebx
loc_001EFAFB:
    c.ebp = Pop(c);  // 001EFAFB pop ebp
loc_001EFAFC:
    c.esp = c.esp + 0x100u;  // 001EFAFC add esp, 0x100
    return Ret(c);  // 001EFB02 ret
}

// nglNode_GetWorldViewRotation: a mesh draw's world matrix (at its start) times the scene's view matrix, in packed SSE, written to the output given and returned (ret 4)
void nglNode_GetWorldViewRotation(X86Context& c) {
    Push(c, c.ebp);  // 00049280 push ebp
    c.ebp = c.esp;  // 00049281 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00049283 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x64u;  // 00049286 sub esp, 0x64
    Push(c, c.ebx);  // 00049289 push ebx
    Push(c, c.esi);  // 0004928A push esi
    Push(c, c.edi);  // 0004928B push edi
    c.eax = c.ecx;  // 0004928C mov eax, ecx
    c.esi = R32(c.eax);  // 0004928E mov esi, [eax]
    W32(c.esp + 0x10u, c.esi);  // 00049290 mov [esp+0x10], esi
    c.esi = R32(c.eax + 0x4u);  // 00049294 mov esi, [eax+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00049297 mov [esp+0x14], esi
    c.esi = R32(c.eax + 0x8u);  // 0004929B mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0004929E mov eax, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 000492A1 mov [esp+0x1C], eax
    c.edx = R32(0x90259Cu);  // 000492A5 mov edx, [0x0090259C]
    W32(c.esp + 0x18u, c.esi);  // 000492AB mov [esp+0x18], esi
    c.eax = c.ecx + 0x10u;  // 000492AF lea eax, [ecx+0x10]
    c.esi = R32(c.eax);  // 000492B2 mov esi, [eax]
    W32(c.esp + 0x50u, c.esi);  // 000492B4 mov [esp+0x50], esi
    c.esi = R32(c.eax + 0x4u);  // 000492B8 mov esi, [eax+0x04]
    W32(c.esp + 0x54u, c.esi);  // 000492BB mov [esp+0x54], esi
    c.esi = R32(c.eax + 0x8u);  // 000492BF mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000492C2 mov eax, [eax+0x0C]
    W32(c.esp + 0x5Cu, c.eax);  // 000492C5 mov [esp+0x5C], eax
    W32(c.esp + 0x58u, c.esi);  // 000492C9 mov [esp+0x58], esi
    c.eax = c.ecx + 0x20u;  // 000492CD lea eax, [ecx+0x20]
    c.esi = R32(c.eax);  // 000492D0 mov esi, [eax]
    W32(c.esp + 0x60u, c.esi);  // 000492D2 mov [esp+0x60], esi
    c.esi = R32(c.eax + 0x4u);  // 000492D6 mov esi, [eax+0x04]
    W32(c.esp + 0x64u, c.esi);  // 000492D9 mov [esp+0x64], esi
    c.esi = R32(c.eax + 0x8u);  // 000492DD mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000492E0 mov eax, [eax+0x0C]
    W32(c.esp + 0x6Cu, c.eax);  // 000492E3 mov [esp+0x6C], eax
    c.edx = c.edx + 0x150u;  // 000492E7 add edx, 0x150
    W32(c.esp + 0x68u, c.esi);  // 000492ED mov [esp+0x68], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000492F1 movaps xmm0, [esp+0x10]
    c.eax = c.edx;  // 000492F6 mov eax, edx
    c.esi = R32(c.eax);  // 000492F8 mov esi, [eax]
    W32(c.esp + 0x40u, c.esi);  // 000492FA mov [esp+0x40], esi
    c.esi = R32(c.eax + 0x4u);  // 000492FE mov esi, [eax+0x04]
    W32(c.esp + 0x44u, c.esi);  // 00049301 mov [esp+0x44], esi
    c.esi = R32(c.eax + 0x8u);  // 00049305 mov esi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00049308 mov eax, [eax+0x0C]
    W32(c.esp + 0x4Cu, c.eax);  // 0004930B mov [esp+0x4C], eax
    W32(c.esp + 0x48u, c.esi);  // 0004930F mov [esp+0x48], esi
    c.esi = c.edx + 0x10u;  // 00049313 lea esi, [edx+0x10]
    c.eax = c.esi;  // 00049316 mov eax, esi
    c.edi = R32(c.eax);  // 00049318 mov edi, [eax]
    W32(c.esp + 0x30u, c.edi);  // 0004931A mov [esp+0x30], edi
    c.edi = R32(c.eax + 0x4u);  // 0004931E mov edi, [eax+0x04]
    W32(c.esp + 0x34u, c.edi);  // 00049321 mov [esp+0x34], edi
    c.edi = R32(c.eax + 0x8u);  // 00049325 mov edi, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00049328 mov eax, [eax+0x0C]
    W32(c.esp + 0x3Cu, c.eax);  // 0004932B mov [esp+0x3C], eax
    W32(c.esp + 0x38u, c.edi);  // 0004932F mov [esp+0x38], edi
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00049333 movaps xmm3, [esp+0x30]
    c.edi = c.edx + 0x20u;  // 00049338 lea edi, [edx+0x20]
    c.eax = c.edi;  // 0004933B mov eax, edi
    c.ebx = R32(c.eax);  // 0004933D mov ebx, [eax]
    W32(c.esp + 0x20u, c.ebx);  // 0004933F mov [esp+0x20], ebx
    c.ebx = R32(c.eax + 0x4u);  // 00049343 mov ebx, [eax+0x04]
    W32(c.esp + 0x24u, c.ebx);  // 00049346 mov [esp+0x24], ebx
    c.ebx = R32(c.eax + 0x8u);  // 0004934A mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0004934D mov eax, [eax+0x0C]
    c.xmm[1] = c.xmm[0];  // 00049350 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 00049353 shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x2Cu, c.eax);  // 00049357 mov [esp+0x2C], eax
    W32(c.esp + 0x28u, c.ebx);  // 0004935B mov [esp+0x28], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0004935F movaps xmm2, [esp+0x20]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00049364 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00049367 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0004936A shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0004936E mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 00049371 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 00049374 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00049378 movaps xmm0, [esp+0x40]
    c.eax = c.edx;  // 0004937D mov eax, edx
    c.ebx = R32(c.eax);  // 0004937F mov ebx, [eax]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00049381 mulps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00049384 addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00049387 addps xmm0, xmm2
    W32(c.esp + 0x20u, c.ebx);  // 0004938A mov [esp+0x20], ebx
    c.ebx = R32(c.eax + 0x4u);  // 0004938E mov ebx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00049391 movaps [esp+0x10], xmm0
    W32(c.esp + 0x24u, c.ebx);  // 00049396 mov [esp+0x24], ebx
    c.ebx = R32(c.eax + 0x8u);  // 0004939A mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0004939D mov eax, [eax+0x0C]
    W32(c.esp + 0x2Cu, c.eax);  // 000493A0 mov [esp+0x2C], eax
    W32(c.esp + 0x28u, c.ebx);  // 000493A4 mov [esp+0x28], ebx
    c.eax = c.esi;  // 000493A8 mov eax, esi
    c.ebx = R32(c.eax);  // 000493AA mov ebx, [eax]
    W32(c.esp + 0x30u, c.ebx);  // 000493AC mov [esp+0x30], ebx
    c.ebx = R32(c.eax + 0x4u);  // 000493B0 mov ebx, [eax+0x04]
    W32(c.esp + 0x34u, c.ebx);  // 000493B3 mov [esp+0x34], ebx
    c.ebx = R32(c.eax + 0x8u);  // 000493B7 mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000493BA mov eax, [eax+0x0C]
    W32(c.esp + 0x3Cu, c.eax);  // 000493BD mov [esp+0x3C], eax
    W32(c.esp + 0x38u, c.ebx);  // 000493C1 mov [esp+0x38], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000493C5 movaps xmm3, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000493CA movaps xmm0, [esp+0x50]
    c.eax = c.edi;  // 000493CF mov eax, edi
    c.ebx = R32(c.eax);  // 000493D1 mov ebx, [eax]
    W32(c.esp + 0x40u, c.ebx);  // 000493D3 mov [esp+0x40], ebx
    c.ebx = R32(c.eax + 0x4u);  // 000493D7 mov ebx, [eax+0x04]
    W32(c.esp + 0x44u, c.ebx);  // 000493DA mov [esp+0x44], ebx
    c.ebx = R32(c.eax + 0x8u);  // 000493DE mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000493E1 mov eax, [eax+0x0C]
    W32(c.esp + 0x4Cu, c.eax);  // 000493E4 mov [esp+0x4C], eax
    W32(c.esp + 0x48u, c.ebx);  // 000493E8 mov [esp+0x48], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000493EC movaps xmm2, [esp+0x40]
    c.eax = c.edx;  // 000493F1 mov eax, edx
    c.ebx = R32(c.eax);  // 000493F3 mov ebx, [eax]
    W32(c.esp + 0x30u, c.ebx);  // 000493F5 mov [esp+0x30], ebx
    c.ebx = R32(c.eax + 0x4u);  // 000493F9 mov ebx, [eax+0x04]
    W32(c.esp + 0x34u, c.ebx);  // 000493FC mov [esp+0x34], ebx
    c.ebx = R32(c.eax + 0x8u);  // 00049400 mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00049403 mov eax, [eax+0x0C]
    W32(c.esp + 0x3Cu, c.eax);  // 00049406 mov [esp+0x3C], eax
    W32(c.esp + 0x38u, c.ebx);  // 0004940A mov [esp+0x38], ebx
    c.eax = c.esi;  // 0004940E mov eax, esi
    c.ebx = R32(c.eax);  // 00049410 mov ebx, [eax]
    W32(c.esp + 0x40u, c.ebx);  // 00049412 mov [esp+0x40], ebx
    c.ebx = R32(c.eax + 0x4u);  // 00049416 mov ebx, [eax+0x04]
    c.xmm[1] = c.xmm[0];  // 00049419 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0004941C shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00049420 mulps xmm2, xmm1
    W32(c.esp + 0x44u, c.ebx);  // 00049423 mov [esp+0x44], ebx
    c.ebx = R32(c.eax + 0x8u);  // 00049427 mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0004942A mov eax, [eax+0x0C]
    c.xmm[1] = c.xmm[0];  // 0004942D movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 00049430 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00049434 mulps xmm3, xmm1
    W32(c.esp + 0x4Cu, c.eax);  // 00049437 mov [esp+0x4C], eax
    c.xmm[1] = c.xmm[0];  // 0004943B movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0004943E shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00049442 movaps xmm0, [esp+0x20]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00049447 mulps xmm0, xmm1
    W32(c.esp + 0x48u, c.ebx);  // 0004944A mov [esp+0x48], ebx
    c.eax = c.edi;  // 0004944E mov eax, edi
    c.ebx = R32(c.eax);  // 00049450 mov ebx, [eax]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00049452 addps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00049455 movaps xmm3, [esp+0x40]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0004945A addps xmm0, xmm2
    W32(c.esp + 0x50u, c.ebx);  // 0004945D mov [esp+0x50], ebx
    c.ebx = R32(c.eax + 0x4u);  // 00049461 mov ebx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00049464 movaps [esp+0x20], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00049469 movaps xmm0, [esp+0x60]
    W32(c.esp + 0x54u, c.ebx);  // 0004946E mov [esp+0x54], ebx
    c.ebx = R32(c.eax + 0x8u);  // 00049472 mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00049475 mov eax, [eax+0x0C]
    c.xmm[1] = c.xmm[0];  // 00049478 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0004947B shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x58u, c.ebx);  // 0004947F mov [esp+0x58], ebx
    W32(c.esp + 0x5Cu, c.eax);  // 00049483 mov [esp+0x5C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00049487 movaps xmm2, [esp+0x50]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0004948C mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 0004948F movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 00049492 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00049496 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 00049499 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0004949C shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000494A0 movaps xmm0, [esp+0x30]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000494A5 mulps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000494A8 addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000494AB addps xmm0, xmm2
    c.ebx = R32(c.esp + 0x10u);  // 000494AE mov ebx, [esp+0x10]
    c.eax = R32(c.ebp + 0x8u);  // 000494B2 mov eax, [ebp+0x08]
    W32(c.eax, c.ebx);  // 000494B5 mov [eax], ebx
    c.ebx = R32(c.esp + 0x14u);  // 000494B7 mov ebx, [esp+0x14]
    W32(c.eax + 0x4u, c.ebx);  // 000494BB mov [eax+0x04], ebx
    c.ebx = R32(c.esp + 0x18u);  // 000494BE mov ebx, [esp+0x18]
    W32(c.eax + 0x8u, c.ebx);  // 000494C2 mov [eax+0x08], ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 000494C5 mov ebx, [esp+0x1C]
    W32(c.eax + 0xCu, c.ebx);  // 000494C9 mov [eax+0x0C], ebx
    c.ebx = R32(c.esp + 0x20u);  // 000494CC mov ebx, [esp+0x20]
    c.eax = c.eax + 0x10u;  // 000494D0 add eax, 0x10
    W32(c.eax, c.ebx);  // 000494D3 mov [eax], ebx
    c.ebx = R32(c.esp + 0x24u);  // 000494D5 mov ebx, [esp+0x24]
    W32(c.eax + 0x4u, c.ebx);  // 000494D9 mov [eax+0x04], ebx
    c.ebx = R32(c.esp + 0x28u);  // 000494DC mov ebx, [esp+0x28]
    W32(c.eax + 0x8u, c.ebx);  // 000494E0 mov [eax+0x08], ebx
    c.ebx = R32(c.esp + 0x2Cu);  // 000494E3 mov ebx, [esp+0x2C]
    W32(c.eax + 0xCu, c.ebx);  // 000494E7 mov [eax+0x0C], ebx
    c.eax = R32(c.ebp + 0x8u);  // 000494EA mov eax, [ebp+0x08]
    c.eax = c.eax + 0x20u;  // 000494ED add eax, 0x20
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000494F0 movaps [esp+0x60], xmm0
    c.ebx = R32(c.esp + 0x60u);  // 000494F5 mov ebx, [esp+0x60]
    W32(c.eax, c.ebx);  // 000494F9 mov [eax], ebx
    c.ebx = R32(c.esp + 0x64u);  // 000494FB mov ebx, [esp+0x64]
    W32(c.eax + 0x4u, c.ebx);  // 000494FF mov [eax+0x04], ebx
    c.ebx = R32(c.esp + 0x68u);  // 00049502 mov ebx, [esp+0x68]
    W32(c.eax + 0x8u, c.ebx);  // 00049506 mov [eax+0x08], ebx
    c.ebx = R32(c.esp + 0x6Cu);  // 00049509 mov ebx, [esp+0x6C]
    W32(c.eax + 0xCu, c.ebx);  // 0004950D mov [eax+0x0C], ebx
    c.eax = c.edx;  // 00049510 mov eax, edx
    c.ebx = R32(c.eax);  // 00049512 mov ebx, [eax]
    { uint32_t ea = (uint32_t)(c.ecx + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00049514 movaps xmm0, [ecx+0x30]
    W32(c.esp + 0x40u, c.ebx);  // 00049518 mov [esp+0x40], ebx
    c.ebx = R32(c.eax + 0x4u);  // 0004951C mov ebx, [eax+0x04]
    W32(c.esp + 0x44u, c.ebx);  // 0004951F mov [esp+0x44], ebx
    c.ebx = R32(c.eax + 0x8u);  // 00049523 mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 00049526 mov eax, [eax+0x0C]
    W32(c.esp + 0x4Cu, c.eax);  // 00049529 mov [esp+0x4C], eax
    c.eax = R32(c.esi);  // 0004952D mov eax, [esi]
    W32(c.esp + 0x50u, c.eax);  // 0004952F mov [esp+0x50], eax
    c.eax = R32(c.esi + 0x4u);  // 00049533 mov eax, [esi+0x04]
    W32(c.esp + 0x54u, c.eax);  // 00049536 mov [esp+0x54], eax
    c.eax = R32(c.esi + 0x8u);  // 0004953A mov eax, [esi+0x08]
    W32(c.esp + 0x58u, c.eax);  // 0004953D mov [esp+0x58], eax
    c.eax = R32(c.esi + 0xCu);  // 00049541 mov eax, [esi+0x0C]
    W32(c.esp + 0x5Cu, c.eax);  // 00049544 mov [esp+0x5C], eax
    c.eax = R32(c.edi);  // 00049548 mov eax, [edi]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0004954A movaps xmm3, [esp+0x50]
    W32(c.esp + 0x60u, c.eax);  // 0004954F mov [esp+0x60], eax
    c.eax = R32(c.edi + 0x4u);  // 00049553 mov eax, [edi+0x04]
    W32(c.esp + 0x64u, c.eax);  // 00049556 mov [esp+0x64], eax
    c.eax = R32(c.edi + 0x8u);  // 0004955A mov eax, [edi+0x08]
    W32(c.esp + 0x68u, c.eax);  // 0004955D mov [esp+0x68], eax
    c.eax = R32(c.edi + 0xCu);  // 00049561 mov eax, [edi+0x0C]
    W32(c.esp + 0x6Cu, c.eax);  // 00049564 mov [esp+0x6C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00049568 movaps xmm2, [esp+0x60]
    c.edx = c.edx + 0x30u;  // 0004956D add edx, 0x30
    c.eax = R32(c.edx);  // 00049570 mov eax, [edx]
    W32(c.esp + 0x30u, c.eax);  // 00049572 mov [esp+0x30], eax
    c.eax = R32(c.edx + 0x4u);  // 00049576 mov eax, [edx+0x04]
    c.xmm[1] = c.xmm[0];  // 00049579 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0004957C shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 00049580 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00049583 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 00049586 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 0004958A mulps xmm3, xmm1
    W32(c.esp + 0x34u, c.eax);  // 0004958D mov [esp+0x34], eax
    c.eax = R32(c.edx + 0x8u);  // 00049591 mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00049594 mov edx, [edx+0x0C]
    c.xmm[1] = c.xmm[0];  // 00049597 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0004959A shufps xmm1, xmm0, 0x00
    W32(c.esp + 0x48u, c.ebx);  // 0004959E mov [esp+0x48], ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000495A2 movaps xmm0, [esp+0x40]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000495A7 mulps xmm0, xmm1
    W32(c.esp + 0x38u, c.eax);  // 000495AA mov [esp+0x38], eax
    c.eax = R32(c.ebp + 0x8u);  // 000495AE mov eax, [ebp+0x08]
    W32(c.esp + 0x3Cu, c.edx);  // 000495B1 mov [esp+0x3C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000495B5 movaps xmm1, [esp+0x30]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000495BA addps xmm1, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000495BD addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000495C0 addps xmm1, xmm2
    c.edi = Pop(c);  // 000495C3 pop edi
    c.esi = Pop(c);  // 000495C4 pop esi
    { uint32_t ea = (uint32_t)(c.eax + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000495C5 movups [eax+0x30], xmm1
    c.ebx = Pop(c);  // 000495C9 pop ebx
    c.esp = c.ebp;  // 000495CA mov esp, ebp
    c.ebp = Pop(c);  // 000495CC pop ebp
    return Ret(c, 0x4);  // 000495CD ret 0x04
}

// FxMatrix_Multiply: out = a * b for 4x4 row matrices with an affine last column (rows 0-2 rotated by b, row 3 moved by b's row 3), packed SSE, all four lanes
void FxMatrix_Multiply(X86Context& c) {
    Push(c, c.ebp);  // 00095FD0 push ebp
    c.ebp = c.esp;  // 00095FD1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00095FD3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x94u;  // 00095FD6 sub esp, 0x94
    Push(c, c.ebx);  // 00095FDC push ebx
    Push(c, c.esi);  // 00095FDD push esi
    Push(c, c.edi);  // 00095FDE push edi
    c.eax = R32(c.ebp + 0xCu);  // 00095FDF mov eax, [ebp+0x0C]
    c.ecx = c.eax;  // 00095FE2 mov ecx, eax
    c.edx = R32(c.ecx);  // 00095FE4 mov edx, [ecx]
    W32(c.esp + 0x60u, c.edx);  // 00095FE6 mov [esp+0x60], edx
    c.edx = R32(c.ecx + 0x4u);  // 00095FEA mov edx, [ecx+0x04]
    W32(c.esp + 0x64u, c.edx);  // 00095FED mov [esp+0x64], edx
    c.edx = R32(c.ecx + 0x8u);  // 00095FF1 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00095FF4 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x6Cu, c.ecx);  // 00095FF7 mov [esp+0x6C], ecx
    W32(c.esp + 0x68u, c.edx);  // 00095FFB mov [esp+0x68], edx
    c.edx = c.eax + 0x10u;  // 00095FFF lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 00096002 mov ecx, [edx]
    W32(c.esp + 0x50u, c.ecx);  // 00096004 mov [esp+0x50], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00096008 mov ecx, [edx+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 0009600B mov [esp+0x54], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0009600F mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00096012 mov edx, [edx+0x0C]
    W32(c.esp + 0x58u, c.ecx);  // 00096015 mov [esp+0x58], ecx
    c.eax = c.eax + 0x20u;  // 00096019 add eax, 0x20
    c.ecx = R32(c.eax);  // 0009601C mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 0009601E mov [esp+0x30], ecx
    W32(c.esp + 0x5Cu, c.edx);  // 00096022 mov [esp+0x5C], edx
    c.edx = R32(c.eax + 0x4u);  // 00096026 mov edx, [eax+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 00096029 mov ecx, [eax+0x08]
    W32(c.esp + 0x38u, c.ecx);  // 0009602C mov [esp+0x38], ecx
    W32(c.esp + 0x34u, c.edx);  // 00096030 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0xCu);  // 00096034 mov edx, [eax+0x0C]
    c.ebx = R32(c.ebp + 0x10u);  // 00096037 mov ebx, [ebp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0009603A movaps xmm0, [esp+0x60]
    W32(c.esp + 0x3Cu, c.edx);  // 0009603F mov [esp+0x3C], edx
    c.eax = c.ebx;  // 00096043 mov eax, ebx
    c.ecx = R32(c.eax);  // 00096045 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00096047 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0009604A mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0009604E mov ecx, [eax+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 00096051 mov [esp+0x18], ecx
    W32(c.esp + 0x14u, c.edx);  // 00096055 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 00096059 mov edx, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 0009605C mov [esp+0x1C], edx
    c.eax = c.ebx + 0x10u;  // 00096060 lea eax, [ebx+0x10]
    c.ecx = c.eax;  // 00096063 mov ecx, eax
    c.edx = R32(c.ecx);  // 00096065 mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 00096067 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 0009606B mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0009606E mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 00096072 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00096075 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x2Cu, c.ecx);  // 00096078 mov [esp+0x2C], ecx
    W32(c.esp + 0x28u, c.edx);  // 0009607C mov [esp+0x28], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00096080 movaps xmm3, [esp+0x20]
    c.edx = c.ebx + 0x20u;  // 00096085 lea edx, [ebx+0x20]
    c.ecx = c.edx;  // 00096088 mov ecx, edx
    c.esi = R32(c.ecx);  // 0009608A mov esi, [ecx]
    W32(c.esp + 0x40u, c.esi);  // 0009608C mov [esp+0x40], esi
    c.esi = R32(c.ecx + 0x4u);  // 00096090 mov esi, [ecx+0x04]
    W32(c.esp + 0x44u, c.esi);  // 00096093 mov [esp+0x44], esi
    c.esi = R32(c.ecx + 0x8u);  // 00096097 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009609A mov ecx, [ecx+0x0C]
    c.xmm[1] = c.xmm[0];  // 0009609D movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000960A0 shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x4Cu, c.ecx);  // 000960A4 mov [esp+0x4C], ecx
    W32(c.esp + 0x48u, c.esi);  // 000960A8 mov [esp+0x48], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000960AC movaps xmm2, [esp+0x40]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000960B1 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000960B4 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 000960B7 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000960BB mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 000960BE movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000960C1 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000960C5 movaps xmm0, [esp+0x10]
    c.ecx = c.ebx;  // 000960CA mov ecx, ebx
    c.esi = R32(c.ecx);  // 000960CC mov esi, [ecx]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000960CE mulps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000960D1 addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000960D4 addps xmm0, xmm2
    W32(c.esp + 0x40u, c.esi);  // 000960D7 mov [esp+0x40], esi
    c.esi = R32(c.ecx + 0x4u);  // 000960DB mov esi, [ecx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000960DE movaps [esp+0x60], xmm0
    W32(c.esp + 0x44u, c.esi);  // 000960E3 mov [esp+0x44], esi
    c.esi = R32(c.ecx + 0x8u);  // 000960E7 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000960EA mov ecx, [ecx+0x0C]
    W32(c.esp + 0x4Cu, c.ecx);  // 000960ED mov [esp+0x4C], ecx
    W32(c.esp + 0x48u, c.esi);  // 000960F1 mov [esp+0x48], esi
    c.ecx = c.eax;  // 000960F5 mov ecx, eax
    c.esi = R32(c.ecx);  // 000960F7 mov esi, [ecx]
    W32(c.esp + 0x20u, c.esi);  // 000960F9 mov [esp+0x20], esi
    c.esi = R32(c.ecx + 0x4u);  // 000960FD mov esi, [ecx+0x04]
    W32(c.esp + 0x24u, c.esi);  // 00096100 mov [esp+0x24], esi
    c.esi = R32(c.ecx + 0x8u);  // 00096104 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00096107 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x2Cu, c.ecx);  // 0009610A mov [esp+0x2C], ecx
    W32(c.esp + 0x28u, c.esi);  // 0009610E mov [esp+0x28], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 00096112 movaps xmm3, [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00096117 movaps xmm0, [esp+0x50]
    c.ecx = c.edx;  // 0009611C mov ecx, edx
    c.esi = R32(c.ecx);  // 0009611E mov esi, [ecx]
    W32(c.esp + 0x10u, c.esi);  // 00096120 mov [esp+0x10], esi
    c.esi = R32(c.ecx + 0x4u);  // 00096124 mov esi, [ecx+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00096127 mov [esp+0x14], esi
    c.esi = R32(c.ecx + 0x8u);  // 0009612B mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009612E mov ecx, [ecx+0x0C]
    W32(c.esp + 0x1Cu, c.ecx);  // 00096131 mov [esp+0x1C], ecx
    W32(c.esp + 0x18u, c.esi);  // 00096135 mov [esp+0x18], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00096139 movaps xmm2, [esp+0x10]
    c.ecx = c.ebx;  // 0009613E mov ecx, ebx
    c.esi = R32(c.ecx);  // 00096140 mov esi, [ecx]
    W32(c.esp + 0x20u, c.esi);  // 00096142 mov [esp+0x20], esi
    c.esi = R32(c.ecx + 0x4u);  // 00096146 mov esi, [ecx+0x04]
    W32(c.esp + 0x24u, c.esi);  // 00096149 mov [esp+0x24], esi
    c.esi = R32(c.ecx + 0x8u);  // 0009614D mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00096150 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x2Cu, c.ecx);  // 00096153 mov [esp+0x2C], ecx
    W32(c.esp + 0x28u, c.esi);  // 00096157 mov [esp+0x28], esi
    c.ecx = c.eax;  // 0009615B mov ecx, eax
    c.esi = R32(c.ecx);  // 0009615D mov esi, [ecx]
    W32(c.esp + 0x10u, c.esi);  // 0009615F mov [esp+0x10], esi
    c.esi = R32(c.ecx + 0x4u);  // 00096163 mov esi, [ecx+0x04]
    c.xmm[1] = c.xmm[0];  // 00096166 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 00096169 shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0009616D mulps xmm2, xmm1
    W32(c.esp + 0x14u, c.esi);  // 00096170 mov [esp+0x14], esi
    c.esi = R32(c.ecx + 0x8u);  // 00096174 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00096177 mov ecx, [ecx+0x0C]
    c.xmm[1] = c.xmm[0];  // 0009617A movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 0009617D shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00096181 mulps xmm3, xmm1
    W32(c.esp + 0x1Cu, c.ecx);  // 00096184 mov [esp+0x1C], ecx
    c.xmm[1] = c.xmm[0];  // 00096188 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0009618B shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0009618F movaps xmm0, [esp+0x40]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00096194 mulps xmm0, xmm1
    W32(c.esp + 0x18u, c.esi);  // 00096197 mov [esp+0x18], esi
    c.ecx = c.edx;  // 0009619B mov ecx, edx
    c.esi = R32(c.ecx);  // 0009619D mov esi, [ecx]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0009619F addps xmm0, xmm3
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000961A2 movaps xmm3, [esp+0x10]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000961A7 addps xmm0, xmm2
    W32(c.esp + 0x50u, c.esi);  // 000961AA mov [esp+0x50], esi
    c.esi = R32(c.ecx + 0x4u);  // 000961AE mov esi, [ecx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000961B1 movaps [esp+0x40], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000961B6 movaps xmm0, [esp+0x30]
    W32(c.esp + 0x54u, c.esi);  // 000961BB mov [esp+0x54], esi
    c.esi = R32(c.ecx + 0x8u);  // 000961BF mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000961C2 mov ecx, [ecx+0x0C]
    c.xmm[1] = c.xmm[0];  // 000961C5 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000961C8 shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x58u, c.esi);  // 000961CC mov [esp+0x58], esi
    W32(c.esp + 0x5Cu, c.ecx);  // 000961D0 mov [esp+0x5C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000961D4 movaps xmm2, [esp+0x50]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000961D9 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000961DC movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 000961DF shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000961E3 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 000961E6 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000961E9 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000961ED movaps xmm0, [esp+0x20]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000961F2 mulps xmm0, xmm1
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000961F5 addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 000961F8 addps xmm0, xmm2
    c.ecx = R32(c.esp + 0x60u);  // 000961FB mov ecx, [esp+0x60]
    W32(c.esp + 0x70u, c.ecx);  // 000961FF mov [esp+0x70], ecx
    c.ecx = R32(c.esp + 0x64u);  // 00096203 mov ecx, [esp+0x64]
    W32(c.esp + 0x74u, c.ecx);  // 00096207 mov [esp+0x74], ecx
    c.ecx = R32(c.esp + 0x68u);  // 0009620B mov ecx, [esp+0x68]
    W32(c.esp + 0x78u, c.ecx);  // 0009620F mov [esp+0x78], ecx
    c.ecx = R32(c.esp + 0x6Cu);  // 00096213 mov ecx, [esp+0x6C]
    W32(c.esp + 0x7Cu, c.ecx);  // 00096217 mov [esp+0x7C], ecx
    c.ecx = R32(c.esp + 0x40u);  // 0009621B mov ecx, [esp+0x40]
    W32(c.esp + 0x80u, c.ecx);  // 0009621F mov [esp+0x80], ecx
    c.ecx = R32(c.esp + 0x44u);  // 00096226 mov ecx, [esp+0x44]
    W32(c.esp + 0x84u, c.ecx);  // 0009622A mov [esp+0x84], ecx
    c.ecx = R32(c.esp + 0x48u);  // 00096231 mov ecx, [esp+0x48]
    W32(c.esp + 0x88u, c.ecx);  // 00096235 mov [esp+0x88], ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 0009623C mov ecx, [esp+0x4C]
    c.edi = R32(c.ebp + 0x8u);  // 00096240 mov edi, [ebp+0x08]
    W32(c.esp + 0x8Cu, c.ecx);  // 00096243 mov [esp+0x8C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0009624A movaps [esp+0x30], xmm0
    c.ecx = R32(c.esp + 0x30u);  // 0009624F mov ecx, [esp+0x30]
    W32(c.esp + 0x90u, c.ecx);  // 00096253 mov [esp+0x90], ecx
    c.ecx = R32(c.esp + 0x34u);  // 0009625A mov ecx, [esp+0x34]
    W32(c.esp + 0x94u, c.ecx);  // 0009625E mov [esp+0x94], ecx
    c.ecx = R32(c.esp + 0x38u);  // 00096265 mov ecx, [esp+0x38]
    W32(c.esp + 0x98u, c.ecx);  // 00096269 mov [esp+0x98], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00096270 mov ecx, [esp+0x3C]
    W32(c.esp + 0x9Cu, c.ecx);  // 00096274 mov [esp+0x9C], ecx
    c.ecx = 0xCu;  // 0009627B mov ecx, 0x0C
    c.esi = c.esp + 0x70u;  // 00096280 lea esi, [esp+0x70]
    x86_rep_movs(c, kernel::g_base, 4);  // 00096284 rep movsd
    c.ecx = c.ebx;  // 00096286 mov ecx, ebx
    c.esi = R32(c.ecx);  // 00096288 mov esi, [ecx]
    W32(c.esp + 0x10u, c.esi);  // 0009628A mov [esp+0x10], esi
    c.esi = R32(c.ecx + 0x4u);  // 0009628E mov esi, [ecx+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00096291 mov [esp+0x14], esi
    c.esi = R32(c.ecx + 0x8u);  // 00096295 mov esi, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00096298 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x1Cu, c.ecx);  // 0009629B mov [esp+0x1C], ecx
    c.ecx = R32(c.eax);  // 0009629F mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 000962A1 mov [esp+0x50], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000962A5 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 000962A8 mov [esp+0x54], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000962AC mov ecx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000962AF mov eax, [eax+0x0C]
    W32(c.esp + 0x58u, c.ecx);  // 000962B2 mov [esp+0x58], ecx
    c.ecx = R32(c.edx);  // 000962B6 mov ecx, [edx]
    W32(c.esp + 0x5Cu, c.eax);  // 000962B8 mov [esp+0x5C], eax
    c.eax = R32(c.edx + 0x4u);  // 000962BC mov eax, [edx+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000962BF movaps xmm3, [esp+0x50]
    W32(c.esp + 0x30u, c.ecx);  // 000962C4 mov [esp+0x30], ecx
    c.ecx = R32(c.edx + 0x8u);  // 000962C8 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000962CB mov edx, [edx+0x0C]
    c.ebx = c.ebx + 0x30u;  // 000962CE add ebx, 0x30
    W32(c.esp + 0x34u, c.eax);  // 000962D1 mov [esp+0x34], eax
    c.eax = R32(c.ebx);  // 000962D5 mov eax, [ebx]
    W32(c.esp + 0x38u, c.ecx);  // 000962D7 mov [esp+0x38], ecx
    c.ecx = R32(c.ebx + 0x4u);  // 000962DB mov ecx, [ebx+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 000962DE mov [esp+0x24], ecx
    c.ecx = R32(c.ebp + 0xCu);  // 000962E2 mov ecx, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(c.ecx + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000962E5 movaps xmm0, [ecx+0x30]
    c.xmm[1] = c.xmm[0];  // 000962E9 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000962EC shufps xmm1, xmm0, 0xAA
    W32(c.esp + 0x3Cu, c.edx);  // 000962F0 mov [esp+0x3C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000962F4 movaps xmm2, [esp+0x30]
    c.edx = R32(c.ebx + 0x8u);  // 000962F9 mov edx, [ebx+0x08]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000962FC mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000962FF movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 00096302 shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 00096306 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 00096309 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0009630C shufps xmm1, xmm0, 0x00
    W32(c.esp + 0x20u, c.eax);  // 00096310 mov [esp+0x20], eax
    c.eax = R32(c.ebx + 0xCu);  // 00096314 mov eax, [ebx+0x0C]
    W32(c.esp + 0x18u, c.esi);  // 00096317 mov [esp+0x18], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0009631B movaps xmm0, [esp+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 00096320 mulps xmm0, xmm1
    W32(c.esp + 0x28u, c.edx);  // 00096323 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 00096327 mov [esp+0x2C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0009632B movaps xmm1, [esp+0x20]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00096330 addps xmm1, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00096333 addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00096336 addps xmm1, xmm2
    c.edx = R32(c.ebp + 0x8u);  // 00096339 mov edx, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0009633C movaps [esp+0x30], xmm1
    c.eax = R32(c.esp + 0x30u);  // 00096341 mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x34u);  // 00096345 mov ecx, [esp+0x34]
    c.edx = c.edx + 0x30u;  // 00096349 add edx, 0x30
    W32(c.edx, c.eax);  // 0009634C mov [edx], eax
    c.eax = R32(c.esp + 0x38u);  // 0009634E mov eax, [esp+0x38]
    W32(c.edx + 0x4u, c.ecx);  // 00096352 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00096355 mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 00096359 pop edi
    W32(c.edx + 0x8u, c.eax);  // 0009635A mov [edx+0x08], eax
    c.esi = Pop(c);  // 0009635D pop esi
    W32(c.edx + 0xCu, c.ecx);  // 0009635E mov [edx+0x0C], ecx
    c.ebx = Pop(c);  // 00096361 pop ebx
    c.esp = c.ebp;  // 00096362 mov esp, ebp
    c.ebp = Pop(c);  // 00096364 pop ebp
    return Ret(c);  // 00096365 ret
}

// FE_ScaleCrossIcons: the cross icons' (ten groups from +8 of the object, each item's +0x20 list of +0x28 count) corner coordinates (+0x40, +0x54, +0x68, ...) scaled about the centre given by one of the two factors at 0x83eb58 / 0x83eb80 (by the flag argument), when the object has its +0x30 set (ret 8)
void FE_ScaleCrossIcons(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.ecx + 0x30u);  // 003176F0 mov eax, [ecx+0x30]
    if (c.eax == 0) goto loc_00317ABC;  // 003176F5 jz 0x00317ABC
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 003176FB movss xmm0, dword ptr [esp+0x08]
    LoadSS(c, 2, R32(0x83EB58u));  // 00317701 movss xmm2, dword ptr [0x0083EB58]
    LoadSS(c, 3, R32(0x83EB80u));  // 00317709 movss xmm3, dword ptr [0x0083EB80]
    Push(c, c.ebx);  // 00317711 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x8u)));  // 00317712 mov bl, byte ptr [esp+0x08]
    Push(c, c.ebp);  // 00317716 push ebp
    Push(c, c.esi);  // 00317717 push esi
    Push(c, c.edi);  // 00317718 push edi
    c.edi = c.ecx + 0x8u;  // 00317719 lea edi, [ecx+0x08]
    c.ebp = 0xAu;  // 0031771C mov ebp, 0x0A
loc_00317721:
    ua = (c.ebx & 0xFF);
    c.edx = R32(c.edi);  // 00317723 mov edx, [edi]
    c.xmm[1] = c.xmm[2];  // 00317725 movaps xmm1, xmm2
    if (ua == 0) {  // 00317728 jnz 0x0031772D
        c.xmm[1] = c.xmm[3];  // 0031772A movaps xmm1, xmm3
    }
    c.eax = R32(c.edx + 0x28u);  // 0031772D mov eax, [edx+0x28]
    c.esi = 0u;  // 00317730 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_003177A6;  // 00317734 jbe 0x003177A6
    goto loc_00317740;  // 00317736 jmp 0x00317740
loc_00317740:
    c.eax = R32(c.edx + 0x20u);  // 00317740 mov eax, [edx+0x20]
    c.eax = R32(c.eax + c.esi * 4);  // 00317743 mov eax, [eax+esi*4]
    LoadSS(c, 4, R32(c.eax + 0x40u));  // 00317746 movss xmm4, dword ptr [eax+0x40]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 0031774B subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0031774F mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00317753 addss xmm4, xmm0
    W32(c.eax + 0x40u, c.xmm[4].u[0]);  // 00317757 movss [eax+0x40], xmm4
    LoadSS(c, 4, R32(c.eax + 0x54u));  // 0031775C movss xmm4, dword ptr [eax+0x54]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00317761 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00317765 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00317769 addss xmm4, xmm0
    W32(c.eax + 0x54u, c.xmm[4].u[0]);  // 0031776D movss [eax+0x54], xmm4
    LoadSS(c, 4, R32(c.eax + 0x68u));  // 00317772 movss xmm4, dword ptr [eax+0x68]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00317777 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0031777B mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 0031777F addss xmm4, xmm0
    W32(c.eax + 0x68u, c.xmm[4].u[0]);  // 00317783 movss [eax+0x68], xmm4
    LoadSS(c, 4, R32(c.eax + 0x7Cu));  // 00317788 movss xmm4, dword ptr [eax+0x7C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 0031778D subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00317791 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00317795 addss xmm4, xmm0
    W32(c.eax + 0x7Cu, c.xmm[4].u[0]);  // 00317799 movss [eax+0x7C], xmm4
    c.eax = R32(c.edx + 0x28u);  // 0031779E mov eax, [edx+0x28]
    c.esi = c.esi + 1u;  // 003177A1 inc esi
    if (c.esi < c.eax) goto loc_00317740;  // 003177A4 jb 0x00317740
loc_003177A6:
    LoadSS(c, 4, R32(c.edx + 0x14u));  // 003177A6 movss xmm4, dword ptr [edx+0x14]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 003177AB subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 003177AF mulss xmm4, xmm1
    c.edi = c.edi + 0x4u;  // 003177B3 add edi, 0x04
    c.ebp = c.ebp - 1u;  // 003177B6 dec ebp
    ua = c.ebp;
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 003177B7 addss xmm4, xmm0
    W32(c.edx + 0x14u, c.xmm[4].u[0]);  // 003177BB movss [edx+0x14], xmm4
    if (ua != 0) goto loc_00317721;  // 003177C0 jnz 0x00317721
    ua = (c.ebx & 0xFF);
    c.edx = R32(c.ecx + 0x30u);  // 003177C8 mov edx, [ecx+0x30]
    c.xmm[1] = c.xmm[2];  // 003177CB movaps xmm1, xmm2
    if (ua == 0) {  // 003177CE jnz 0x003177D3
        c.xmm[1] = c.xmm[3];  // 003177D0 movaps xmm1, xmm3
    }
    c.eax = R32(c.edx + 0x28u);  // 003177D3 mov eax, [edx+0x28]
    c.esi = 0u;  // 003177D6 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_00317846;  // 003177DA jbe 0x00317846
    c.esp = c.esp;  // 003177DC lea esp, [esp]
loc_003177E0:
    c.eax = R32(c.edx + 0x20u);  // 003177E0 mov eax, [edx+0x20]
    c.eax = R32(c.eax + c.esi * 4);  // 003177E3 mov eax, [eax+esi*4]
    LoadSS(c, 4, R32(c.eax + 0x40u));  // 003177E6 movss xmm4, dword ptr [eax+0x40]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 003177EB subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 003177EF mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 003177F3 addss xmm4, xmm0
    W32(c.eax + 0x40u, c.xmm[4].u[0]);  // 003177F7 movss [eax+0x40], xmm4
    LoadSS(c, 4, R32(c.eax + 0x54u));  // 003177FC movss xmm4, dword ptr [eax+0x54]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00317801 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00317805 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00317809 addss xmm4, xmm0
    W32(c.eax + 0x54u, c.xmm[4].u[0]);  // 0031780D movss [eax+0x54], xmm4
    LoadSS(c, 4, R32(c.eax + 0x68u));  // 00317812 movss xmm4, dword ptr [eax+0x68]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00317817 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0031781B mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 0031781F addss xmm4, xmm0
    W32(c.eax + 0x68u, c.xmm[4].u[0]);  // 00317823 movss [eax+0x68], xmm4
    LoadSS(c, 4, R32(c.eax + 0x7Cu));  // 00317828 movss xmm4, dword ptr [eax+0x7C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 0031782D subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00317831 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00317835 addss xmm4, xmm0
    W32(c.eax + 0x7Cu, c.xmm[4].u[0]);  // 00317839 movss [eax+0x7C], xmm4
    c.eax = R32(c.edx + 0x28u);  // 0031783E mov eax, [edx+0x28]
    c.esi = c.esi + 1u;  // 00317841 inc esi
    if (c.esi < c.eax) goto loc_003177E0;  // 00317844 jb 0x003177E0
loc_00317846:
    ua = (c.ebx & 0xFF);
    LoadSS(c, 4, R32(c.edx + 0x14u));  // 00317848 movss xmm4, dword ptr [edx+0x14]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 0031784D subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00317851 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00317855 addss xmm4, xmm0
    W32(c.edx + 0x14u, c.xmm[4].u[0]);  // 00317859 movss [edx+0x14], xmm4
    c.edx = R32(c.ecx + 0x34u);  // 0031785E mov edx, [ecx+0x34]
    c.xmm[1] = c.xmm[2];  // 00317861 movaps xmm1, xmm2
    if (ua == 0) {  // 00317864 jnz 0x00317869
        c.xmm[1] = c.xmm[3];  // 00317866 movaps xmm1, xmm3
    }
    c.eax = R32(c.edx + 0x28u);  // 00317869 mov eax, [edx+0x28]
    c.esi = 0u;  // 0031786C xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_003178D8;  // 00317870 jbe 0x003178D8
loc_00317872:
    c.eax = R32(c.edx + 0x20u);  // 00317872 mov eax, [edx+0x20]
    c.eax = R32(c.eax + c.esi * 4);  // 00317875 mov eax, [eax+esi*4]
    LoadSS(c, 4, R32(c.eax + 0x40u));  // 00317878 movss xmm4, dword ptr [eax+0x40]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 0031787D subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00317881 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00317885 addss xmm4, xmm0
    W32(c.eax + 0x40u, c.xmm[4].u[0]);  // 00317889 movss [eax+0x40], xmm4
    LoadSS(c, 4, R32(c.eax + 0x54u));  // 0031788E movss xmm4, dword ptr [eax+0x54]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00317893 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00317897 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 0031789B addss xmm4, xmm0
    W32(c.eax + 0x54u, c.xmm[4].u[0]);  // 0031789F movss [eax+0x54], xmm4
    LoadSS(c, 4, R32(c.eax + 0x68u));  // 003178A4 movss xmm4, dword ptr [eax+0x68]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 003178A9 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 003178AD mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 003178B1 addss xmm4, xmm0
    W32(c.eax + 0x68u, c.xmm[4].u[0]);  // 003178B5 movss [eax+0x68], xmm4
    LoadSS(c, 4, R32(c.eax + 0x7Cu));  // 003178BA movss xmm4, dword ptr [eax+0x7C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 003178BF subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 003178C3 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 003178C7 addss xmm4, xmm0
    W32(c.eax + 0x7Cu, c.xmm[4].u[0]);  // 003178CB movss [eax+0x7C], xmm4
    c.eax = R32(c.edx + 0x28u);  // 003178D0 mov eax, [edx+0x28]
    c.esi = c.esi + 1u;  // 003178D3 inc esi
    if (c.esi < c.eax) goto loc_00317872;  // 003178D6 jb 0x00317872
loc_003178D8:
    ua = (c.ebx & 0xFF);
    LoadSS(c, 4, R32(c.edx + 0x14u));  // 003178DA movss xmm4, dword ptr [edx+0x14]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 003178DF subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 003178E3 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 003178E7 addss xmm4, xmm0
    W32(c.edx + 0x14u, c.xmm[4].u[0]);  // 003178EB movss [edx+0x14], xmm4
    c.edx = R32(c.ecx + 0x38u);  // 003178F0 mov edx, [ecx+0x38]
    c.xmm[1] = c.xmm[2];  // 003178F3 movaps xmm1, xmm2
    if (ua == 0) {  // 003178F6 jnz 0x003178FB
        c.xmm[1] = c.xmm[3];  // 003178F8 movaps xmm1, xmm3
    }
    c.eax = R32(c.edx + 0x28u);  // 003178FB mov eax, [edx+0x28]
    c.esi = 0u;  // 003178FE xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_0031796A;  // 00317902 jbe 0x0031796A
loc_00317904:
    c.eax = R32(c.edx + 0x20u);  // 00317904 mov eax, [edx+0x20]
    c.eax = R32(c.eax + c.esi * 4);  // 00317907 mov eax, [eax+esi*4]
    LoadSS(c, 4, R32(c.eax + 0x40u));  // 0031790A movss xmm4, dword ptr [eax+0x40]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 0031790F subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00317913 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00317917 addss xmm4, xmm0
    W32(c.eax + 0x40u, c.xmm[4].u[0]);  // 0031791B movss [eax+0x40], xmm4
    LoadSS(c, 4, R32(c.eax + 0x54u));  // 00317920 movss xmm4, dword ptr [eax+0x54]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00317925 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00317929 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 0031792D addss xmm4, xmm0
    W32(c.eax + 0x54u, c.xmm[4].u[0]);  // 00317931 movss [eax+0x54], xmm4
    LoadSS(c, 4, R32(c.eax + 0x68u));  // 00317936 movss xmm4, dword ptr [eax+0x68]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 0031793B subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 0031793F mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00317943 addss xmm4, xmm0
    W32(c.eax + 0x68u, c.xmm[4].u[0]);  // 00317947 movss [eax+0x68], xmm4
    LoadSS(c, 4, R32(c.eax + 0x7Cu));  // 0031794C movss xmm4, dword ptr [eax+0x7C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00317951 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00317955 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00317959 addss xmm4, xmm0
    W32(c.eax + 0x7Cu, c.xmm[4].u[0]);  // 0031795D movss [eax+0x7C], xmm4
    c.eax = R32(c.edx + 0x28u);  // 00317962 mov eax, [edx+0x28]
    c.esi = c.esi + 1u;  // 00317965 inc esi
    if (c.esi < c.eax) goto loc_00317904;  // 00317968 jb 0x00317904
loc_0031796A:
    ua = (c.ebx & 0xFF);
    LoadSS(c, 4, R32(c.edx + 0x14u));  // 0031796C movss xmm4, dword ptr [edx+0x14]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00317971 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00317975 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00317979 addss xmm4, xmm0
    W32(c.edx + 0x14u, c.xmm[4].u[0]);  // 0031797D movss [edx+0x14], xmm4
    c.edx = R32(c.ecx + 0x3Cu);  // 00317982 mov edx, [ecx+0x3C]
    c.xmm[1] = c.xmm[2];  // 00317985 movaps xmm1, xmm2
    if (ua == 0) {  // 00317988 jnz 0x0031798D
        c.xmm[1] = c.xmm[3];  // 0031798A movaps xmm1, xmm3
    }
    c.eax = R32(c.edx + 0x28u);  // 0031798D mov eax, [edx+0x28]
    c.esi = 0u;  // 00317990 xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_00317A06;  // 00317994 jbe 0x00317A06
    goto loc_003179A0;  // 00317996 jmp 0x003179A0
loc_003179A0:
    c.eax = R32(c.edx + 0x20u);  // 003179A0 mov eax, [edx+0x20]
    c.eax = R32(c.eax + c.esi * 4);  // 003179A3 mov eax, [eax+esi*4]
    LoadSS(c, 4, R32(c.eax + 0x40u));  // 003179A6 movss xmm4, dword ptr [eax+0x40]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 003179AB subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 003179AF mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 003179B3 addss xmm4, xmm0
    W32(c.eax + 0x40u, c.xmm[4].u[0]);  // 003179B7 movss [eax+0x40], xmm4
    LoadSS(c, 4, R32(c.eax + 0x54u));  // 003179BC movss xmm4, dword ptr [eax+0x54]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 003179C1 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 003179C5 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 003179C9 addss xmm4, xmm0
    W32(c.eax + 0x54u, c.xmm[4].u[0]);  // 003179CD movss [eax+0x54], xmm4
    LoadSS(c, 4, R32(c.eax + 0x68u));  // 003179D2 movss xmm4, dword ptr [eax+0x68]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 003179D7 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 003179DB mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 003179DF addss xmm4, xmm0
    W32(c.eax + 0x68u, c.xmm[4].u[0]);  // 003179E3 movss [eax+0x68], xmm4
    LoadSS(c, 4, R32(c.eax + 0x7Cu));  // 003179E8 movss xmm4, dword ptr [eax+0x7C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 003179ED subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 003179F1 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 003179F5 addss xmm4, xmm0
    W32(c.eax + 0x7Cu, c.xmm[4].u[0]);  // 003179F9 movss [eax+0x7C], xmm4
    c.eax = R32(c.edx + 0x28u);  // 003179FE mov eax, [edx+0x28]
    c.esi = c.esi + 1u;  // 00317A01 inc esi
    if (c.esi < c.eax) goto loc_003179A0;  // 00317A04 jb 0x003179A0
loc_00317A06:
    LoadSS(c, 4, R32(c.edx + 0x14u));  // 00317A06 movss xmm4, dword ptr [edx+0x14]
    c.edi = Pop(c);  // 00317A0B pop edi
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 00317A0C subss xmm4, xmm0
    c.esi = Pop(c);  // 00317A10 pop esi
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];  // 00317A11 mulss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[0].f[0];  // 00317A15 addss xmm4, xmm0
    c.ebp = Pop(c);  // 00317A19 pop ebp
    W32(c.edx + 0x14u, c.xmm[4].u[0]);  // 00317A1A movss [edx+0x14], xmm4
    c.ecx = R32(c.ecx + 0x40u);  // 00317A1F mov ecx, [ecx+0x40]
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 00317A24 pop ebx
    c.xmm[1] = c.xmm[2];  // 00317A25 movaps xmm1, xmm2
    if (ua == 0) {  // 00317A28 jnz 0x00317A2D
        c.xmm[1] = c.xmm[3];  // 00317A2A movaps xmm1, xmm3
    }
    c.eax = R32(c.ecx + 0x28u);  // 00317A2D mov eax, [ecx+0x28]
    c.edx = 0u;  // 00317A30 xor edx, edx
    if (int32_t(c.eax) == 0) goto loc_00317AA6;  // 00317A34 jbe 0x00317AA6
    goto loc_00317A40;  // 00317A36 jmp 0x00317A40
loc_00317A40:
    c.eax = R32(c.ecx + 0x20u);  // 00317A40 mov eax, [ecx+0x20]
    c.eax = R32(c.eax + c.edx * 4);  // 00317A43 mov eax, [eax+edx*4]
    LoadSS(c, 2, R32(c.eax + 0x40u));  // 00317A46 movss xmm2, dword ptr [eax+0x40]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00317A4B subss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00317A4F mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 00317A53 addss xmm2, xmm0
    W32(c.eax + 0x40u, c.xmm[2].u[0]);  // 00317A57 movss [eax+0x40], xmm2
    LoadSS(c, 2, R32(c.eax + 0x54u));  // 00317A5C movss xmm2, dword ptr [eax+0x54]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00317A61 subss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00317A65 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 00317A69 addss xmm2, xmm0
    W32(c.eax + 0x54u, c.xmm[2].u[0]);  // 00317A6D movss [eax+0x54], xmm2
    LoadSS(c, 2, R32(c.eax + 0x68u));  // 00317A72 movss xmm2, dword ptr [eax+0x68]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00317A77 subss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00317A7B mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 00317A7F addss xmm2, xmm0
    W32(c.eax + 0x68u, c.xmm[2].u[0]);  // 00317A83 movss [eax+0x68], xmm2
    LoadSS(c, 2, R32(c.eax + 0x7Cu));  // 00317A88 movss xmm2, dword ptr [eax+0x7C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00317A8D subss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00317A91 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 00317A95 addss xmm2, xmm0
    W32(c.eax + 0x7Cu, c.xmm[2].u[0]);  // 00317A99 movss [eax+0x7C], xmm2
    c.eax = R32(c.ecx + 0x28u);  // 00317A9E mov eax, [ecx+0x28]
    c.edx = c.edx + 1u;  // 00317AA1 inc edx
    if (c.edx < c.eax) goto loc_00317A40;  // 00317AA4 jb 0x00317A40
loc_00317AA6:
    LoadSS(c, 2, R32(c.ecx + 0x14u));  // 00317AA6 movss xmm2, dword ptr [ecx+0x14]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 00317AAB subss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00317AAF mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[0].f[0];  // 00317AB3 addss xmm2, xmm0
    W32(c.ecx + 0x14u, c.xmm[2].u[0]);  // 00317AB7 movss [ecx+0x14], xmm2
loc_00317ABC:
    return Ret(c, 0x8);  // 00317ABC ret 0x08
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(00029380) { Bounds_AddPoint4(ctx); }
DECOMP_FUNC(00049280) { nglNode_GetWorldViewRotation(ctx); }
DECOMP_FUNC(00070200) { nglComputeObjectLights(ctx); }
DECOMP_FUNC(00095FD0) { FxMatrix_Multiply(ctx); }
DECOMP_FUNC(00097580) { FxEmitter_AdvanceParticles(ctx); }
DECOMP_FUNC(000A18F0) { apsActionOrientedMove_Apply(ctx); }
DECOMP_FUNC(001EF880) { CRT_qsort(ctx); }
DECOMP_FUNC(002F5F90) { GScr_SetDvarTimer(ctx); }
DECOMP_FUNC(002F9080) { GScr_GetActorThreatBias(ctx); }
DECOMP_FUNC(002FA830) { GScr_SetEntityHealthFraction(ctx); }
DECOMP_FUNC(00300160) { GScr_EntityPlayFx(ctx); }
DECOMP_FUNC(00311430) { HudCompWeaponName_Draw(ctx); }
DECOMP_FUNC(00313E40) { InGameScreens_LayoutOverlay(ctx); }
DECOMP_FUNC(003176F0) { FE_ScaleCrossIcons(ctx); }
DECOMP_FUNC(00319030) { HudCompGrenadeCook_Update(ctx); }
DECOMP_FUNC(00320B00) { UIText_MeasureWord(ctx); }
DECOMP_FUNC(00321430) { UIPanel_BuildTransform(ctx); }
DECOMP_FUNC(00324140) { HudCompTankIcon_Setup(ctx); }
DECOMP_FUNC(00324330) { HudCompGrenadeCook_Setup(ctx); }
