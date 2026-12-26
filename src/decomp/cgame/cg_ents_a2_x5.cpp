// cgame/cg_ents: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// CG_AddTracerLocalEntity (0027EF60)
// a tracer local entity (le): a streak from its trajectory's position (+0x10) now along its direction (+0x28),
// length 0x0083ed04 and width 0x00830f60 for kind 0x20 (+0xa), else the cvars 0x0094ca78 and 0x0094bb78 (nothing
// when either is below 0x0083f02c)
void CG_AddTracerLocalEntity(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 0027EF60 push ebp
    c.ebp = c.esp;  // 0027EF61 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0027EF63 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x38u;  // 0027EF66 sub esp, 0x38
    Push(c, c.esi);  // 0027EF69 push esi
    c.esi = c.eax;  // 0027EF6A mov esi, eax
    ua = uint32_t(R16(c.esi + 0xAu)); ub = 0x20u;
    Push(c, c.edi);  // 0027EF71 push edi
    if (ua == ub) {  // 0027EF72 jnz 0x0027EF92
        LoadSS(c, 0, R32(0x83ED04u));  // 0027EF74 movss xmm0, dword ptr [0x0083ED04]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0027EF7C movss [esp+0x0C], xmm0
        LoadSS(c, 0, R32(0x830F60u));  // 0027EF82 movss xmm0, dword ptr [0x00830F60]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0027EF8A movss [esp+0x10], xmm0
        goto loc_0027EFC0;  // 0027EF90 jmp 0x0027EFC0
    }
    LoadSS(c, 0, R32(0x94CA78u));  // 0027EF92 movss xmm0, dword ptr [0x0094CA78]
    LoadSS(c, 2, R32(0x83F02Cu));  // 0027EF9A movss xmm2, dword ptr [0x0083F02C]
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 1, R32(0x94BB78u));  // 0027EFA5 movss xmm1, dword ptr [0x0094BB78]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0027EFAD movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 0027EFB3 movss [esp+0x10], xmm1
    if (fa > fb) goto loc_0027F03A;  // 0027EFB9 jnbe 0x0027F03A
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) goto loc_0027F03A;  // 0027EFBE jnbe 0x0027F03A
loc_0027EFC0:
    c.eax = R32(0x97253Cu);  // 0027EFC0 mov eax, [0x0097253C]
    c.edi = c.esi + 0x10u;  // 0027EFC5 lea edi, [esi+0x10]
    c.ecx = c.esp + 0x20u;  // 0027EFC8 lea ecx, [esp+0x20]
    CallAt(c, 0x002D62C0, 0x0027EFD1);  // 0027EFCC call 0x002D62C0
    c.esi = c.esi + 0x28u;  // 0027EFD1 add esi, 0x28
    c.edi = c.esp + 0x14u;  // 0027EFD4 lea edi, [esp+0x14]
    CallAt(c, 0x002975C0, 0x0027EFDD);  // 0027EFD8 call 0x002975C0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0027EFDD movss xmm0, dword ptr [esp+0x0C]
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 0027EFE3 movss xmm1, dword ptr [esp+0x14]
    c.eax = R32(c.esp + 0x10u);  // 0027EFE9 mov eax, [esp+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0027EFED mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x20u));  // 0027EFF1 addss xmm1, [esp+0x20]
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0027EFF7 movss [esp+0x30], xmm1
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0027EFFD movss xmm1, dword ptr [esp+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0027F003 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x24u));  // 0027F007 addss xmm1, [esp+0x24]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0027F00D movss [esp+0x34], xmm1
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0027F013 movss xmm1, dword ptr [esp+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0027F019 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x28u));  // 0027F01D addss xmm1, [esp+0x28]
    Push(c, c.eax);  // 0027F023 push eax
    c.ecx = c.esp + 0x34u;  // 0027F024 lea ecx, [esp+0x34]
    c.edx = c.esp + 0x24u;  // 0027F028 lea edx, [esp+0x24]
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 0027F02C movss [esp+0x3C], xmm1
    CallAt(c, 0x0027D850, 0x0027F037);  // 0027F032 call 0x0027D850
    c.esp = c.esp + 0x4u;  // 0027F037 add esp, 0x04
loc_0027F03A:
    c.edi = Pop(c);  // 0027F03A pop edi
    c.esi = Pop(c);  // 0027F03B pop esi
    c.esp = c.ebp;  // 0027F03C mov esp, ebp
    c.ebp = Pop(c);  // 0027F03E pop ebp
    return Ret(c);  // 0027F03F ret
}

// CG_DObjGetTagMatrix (0027F920)
// the tag's matrix of a DObj drawn in the view model's space: the tag's bone matrix times the gun's axis and origin
// (0x972fe4.., origin 0x972fd8) into out; 0 when the DObj has no such tag
void CG_DObjGetTagMatrix(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 0027F920 sub esp, 0x30
    Push(c, c.esi);  // 0027F923 push esi
    c.esi = c.eax;  // 0027F924 mov esi, eax
    c.eax = c.edi;  // 0027F926 mov eax, edi
    CallAt(c, 0x0023AEA0, 0x0027F92D);  // 0027F928 call 0x0023AEA0
    c.esi = c.eax;  // 0027F92D mov esi, eax
    if (int32_t(c.esi) < 0) {  // 0027F931 jnl 0x0027F93A
        c.eax = 0u;  // 0027F933 xor eax, eax
        c.esi = Pop(c);  // 0027F935 pop esi
        c.esp = c.esp + 0x30u;  // 0027F936 add esp, 0x30
        return Ret(c);  // 0027F939 ret
    }
    c.eax = R32(c.edi + 0x20u);  // 0027F93A mov eax, [edi+0x20]
    if (c.eax == 0) {  // 0027F93F jnz 0x0027F96A
        c.eax = uint32_t(R8(c.edi + 0x2Fu));  // 0027F941 movzx eax, byte ptr [edi+0x2F]
        Push(c, 0x21Cu);  // 0027F945 push 0x21C
        c.eax = c.eax << 6u;  // 0027F94A shl eax, 0x06
        Push(c, 0x835354u);  // 0027F94D push 0x835354
        c.eax = c.eax + 0x30u;  // 0027F952 add eax, 0x30
        Push(c, 0x83534Cu);  // 0027F955 push 0x83534C
        Push(c, c.eax);  // 0027F95A push eax
        CallAt(c, 0x00042C20, 0x0027F960);  // 0027F95B call 0x00042C20
        Push(c, c.eax);  // 0027F960 push eax
        Push(c, c.edi);  // 0027F961 push edi
        CallAt(c, 0x00240C00, 0x0027F967);  // 0027F962 call 0x00240C00
        c.esp = c.esp + 0x18u;  // 0027F967 add esp, 0x18
    }
    c.eax = R32(c.edi + 0x20u);  // 0027F96A mov eax, [edi+0x20]
    if (c.eax != 0) {  // 0027F96F jz 0x0027F97C
        c.ecx = uint32_t(R8(c.edi + 0x60u));  // 0027F971 movzx ecx, byte ptr [edi+0x60]
        c.ecx = c.ecx << 6u;  // 0027F975 shl ecx, 0x06
        c.eax = c.ecx + c.eax * 1 + 0x30u;  // 0027F978 lea eax, [ecx+eax*1+0x30]
    }
    LoadSS(c, 0, R32(0x972FE4u));  // 0027F97C movss xmm0, dword ptr [0x00972FE4]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0027F984 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(0x972FE8u));  // 0027F98A movss xmm0, dword ptr [0x00972FE8]
    c.edx = R32(c.esp + 0x38u);  // 0027F992 mov edx, [esp+0x38]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0027F996 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x972FECu));  // 0027F99C movss xmm0, dword ptr [0x00972FEC]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0027F9A4 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x972FF0u));  // 0027F9AA movss xmm0, dword ptr [0x00972FF0]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0027F9B2 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x972FF4u));  // 0027F9B8 movss xmm0, dword ptr [0x00972FF4]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0027F9C0 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x972FF8u));  // 0027F9C6 movss xmm0, dword ptr [0x00972FF8]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0027F9CE movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x972FFCu));  // 0027F9D4 movss xmm0, dword ptr [0x00972FFC]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0027F9DC movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x973000u));  // 0027F9E2 movss xmm0, dword ptr [0x00973000]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0027F9EA movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x973004u));  // 0027F9F0 movss xmm0, dword ptr [0x00973004]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0027F9F8 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x972FD8u));  // 0027F9FE movss xmm0, dword ptr [0x00972FD8]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0027FA06 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x972FDCu));  // 0027FA0C movss xmm0, dword ptr [0x00972FDC]
    c.ecx = c.esi;  // 0027FA14 mov ecx, esi
    c.ecx = c.ecx << 6u;  // 0027FA16 shl ecx, 0x06
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0027FA19 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x972FE0u));  // 0027FA1F movss xmm0, dword ptr [0x00972FE0]
    c.ecx = c.ecx + c.eax;  // 0027FA27 add ecx, eax
    c.eax = c.esp + 0x4u;  // 0027FA29 lea eax, [esp+0x04]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0027FA2D movss [esp+0x30], xmm0
    CallAt(c, 0x00295060, 0x0027FA38);  // 0027FA33 call 0x00295060
    c.eax = 0x1u;  // 0027FA38 mov eax, 0x01
    c.esi = Pop(c);  // 0027FA3D pop esi
    c.esp = c.esp + 0x30u;  // 0027FA3E add esp, 0x30
    return Ret(c);  // 0027FA41 ret
}

// CG_AdjustPositionForMover (0027FAC0)
// Q3's CG_AdjustPositionForMover: in moved to out by what the mover (an entity handle; a mover, type 4, or script
// mover, type 7) moved from from_time to to_time, and what it turned to delta_angles (when given; else zero); out is
// in when the handle is no such entity
void CG_AdjustPositionForMover(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0027FAC0 push ebp
    c.ebp = c.esp;  // 0027FAC1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0027FAC3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x48u;  // 0027FAC6 sub esp, 0x48
    c.eax = R32(c.ebp + 0x18u);  // 0027FAC9 mov eax, [ebp+0x18]
    ua = c.eax;
    Push(c, c.ebx);  // 0027FACE push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0027FACF mov ebx, [ebp+0x08]
    Push(c, c.edi);  // 0027FAD2 push edi
    if (ua != 0) {  // 0027FAD3 jz 0x0027FAE6
        c.xmm[0] = X86Xmm{};  // 0027FAD5 xorps xmm0, xmm0
        W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0027FAD8 movss [eax+0x08], xmm0
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0027FADD movss [eax+0x04], xmm0
        W32(c.eax, c.xmm[0].u[0]);  // 0027FAE2 movss [eax], xmm0
    }
    c.ecx = R32(c.ebp + 0xCu);  // 0027FAE6 mov ecx, [ebp+0x0C]
    c.eax = c.ecx;  // 0027FAE9 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0027FAEB and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0027FB47;  // 0027FAF5 jnl 0x0027FB47
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0027FAF7 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0027FAFE shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0027FB47;  // 0027FB03 jnz 0x0027FB47
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 0027FB05 mov edx, [eax*8+0x97A968]
    if (c.edx == 0) goto loc_0027FB47;  // 0027FB0E jz 0x0027FB47
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0027FC2C;  // 0027FB15 jnl 0x0027FC2C
    if (c.ecx != R32(c.eax * 8 + 0x97A96Cu)) goto loc_0027FC2C;  // 0027FB22 jnz 0x0027FC2C
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0027FB28 mov eax, [eax*8+0x97A968]
    ua = c.eax;
    W32(c.esp + 0x8u, c.eax);  // 0027FB31 mov [esp+0x08], eax
    if (ua == 0) goto loc_0027FC2C;  // 0027FB35 jz 0x0027FC2C
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0027FB3B mov cl, byte ptr [eax]
    if ((c.ecx & 0xFF) == 0x4u) goto loc_0027FB5D;  // 0027FB40 jz 0x0027FB5D
    if ((c.ecx & 0xFF) == 0x7u) goto loc_0027FB5D;  // 0027FB45 jz 0x0027FB5D
loc_0027FB47:
    c.eax = R32(c.ebx);  // 0027FB47 mov eax, [ebx]
    W32(c.esi, c.eax);  // 0027FB49 mov [esi], eax
    c.ecx = R32(c.ebx + 0x4u);  // 0027FB4B mov ecx, [ebx+0x04]
    W32(c.esi + 0x4u, c.ecx);  // 0027FB4E mov [esi+0x04], ecx
    c.edx = R32(c.ebx + 0x8u);  // 0027FB51 mov edx, [ebx+0x08]
    W32(c.esi + 0x8u, c.edx);  // 0027FB54 mov [esi+0x08], edx
    c.edi = Pop(c);  // 0027FB57 pop edi
    c.ebx = Pop(c);  // 0027FB58 pop ebx
    c.esp = c.ebp;  // 0027FB59 mov esp, ebp
    c.ebp = Pop(c);  // 0027FB5B pop ebp
    return Ret(c);  // 0027FB5C ret
loc_0027FB5D:
    c.edi = c.eax + 0x14u;  // 0027FB5D lea edi, [eax+0x14]
    c.eax = R32(c.ebp + 0x10u);  // 0027FB60 mov eax, [ebp+0x10]
    c.ecx = c.esp + 0x20u;  // 0027FB63 lea ecx, [esp+0x20]
    W32(c.esp + 0xCu, c.edi);  // 0027FB67 mov [esp+0x0C], edi
    CallAt(c, 0x002D62C0, 0x0027FB70);  // 0027FB6B call 0x002D62C0
    c.edi = R32(c.esp + 0x8u);  // 0027FB70 mov edi, [esp+0x08]
    c.eax = R32(c.ebp + 0x10u);  // 0027FB74 mov eax, [ebp+0x10]
    c.edi = c.edi + 0x38u;  // 0027FB77 add edi, 0x38
    c.ecx = c.esp + 0x40u;  // 0027FB7A lea ecx, [esp+0x40]
    W32(c.esp + 0x8u, c.edi);  // 0027FB7E mov [esp+0x08], edi
    CallAt(c, 0x002D62C0, 0x0027FB87);  // 0027FB82 call 0x002D62C0
    c.eax = R32(c.ebp + 0x14u);  // 0027FB87 mov eax, [ebp+0x14]
    c.edi = R32(c.esp + 0xCu);  // 0027FB8A mov edi, [esp+0x0C]
    c.ecx = c.esp + 0x10u;  // 0027FB8E lea ecx, [esp+0x10]
    CallAt(c, 0x002D62C0, 0x0027FB97);  // 0027FB92 call 0x002D62C0
    c.eax = R32(c.ebp + 0x14u);  // 0027FB97 mov eax, [ebp+0x14]
    c.edi = R32(c.esp + 0x8u);  // 0027FB9A mov edi, [esp+0x08]
    c.ecx = c.esp + 0x30u;  // 0027FB9E lea ecx, [esp+0x30]
    CallAt(c, 0x002D62C0, 0x0027FBA7);  // 0027FBA2 call 0x002D62C0
    LoadSS(c, 6, R32(c.ebx));  // 0027FBA7 movss xmm6, dword ptr [ebx]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0027FBAB movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);  // 0027FBB1 subss xmm0, [esp+0x20]
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 0027FBB7 movss xmm1, dword ptr [esp+0x14]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x24u);  // 0027FBBD subss xmm1, [esp+0x24]
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 0027FBC3 movss xmm2, dword ptr [esp+0x18]
    c.eax = R32(c.ebp + 0x18u);  // 0027FBC9 mov eax, [ebp+0x18]
    ua = c.eax;
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x28u);  // 0027FBCE subss xmm2, [esp+0x28]
    LoadSS(c, 3, R32(c.esp + 0x30u));  // 0027FBD4 movss xmm3, dword ptr [esp+0x30]
    LoadSS(c, 4, R32(c.esp + 0x34u));  // 0027FBDA movss xmm4, dword ptr [esp+0x34]
    LoadSS(c, 5, R32(c.esp + 0x38u));  // 0027FBE0 movss xmm5, dword ptr [esp+0x38]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esp + 0x40u);  // 0027FBE6 subss xmm3, [esp+0x40]
    c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.esp + 0x44u);  // 0027FBEC subss xmm4, [esp+0x44]
    c.xmm[5].f[0] = c.xmm[5].f[0] - F(c.esp + 0x48u);  // 0027FBF2 subss xmm5, [esp+0x48]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 0027FBF8 addss xmm6, xmm0
    W32(c.esi, c.xmm[6].u[0]);  // 0027FBFC movss [esi], xmm6
    LoadSS(c, 0, R32(c.ebx + 0x4u));  // 0027FC00 movss xmm0, dword ptr [ebx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0027FC05 addss xmm0, xmm1
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 0027FC09 movss [esi+0x04], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x8u));  // 0027FC0E movss xmm0, dword ptr [ebx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0027FC13 addss xmm0, xmm2
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 0027FC17 movss [esi+0x08], xmm0
    if (ua == 0) goto loc_0027FC2C;  // 0027FC1C jz 0x0027FC2C
    W32(c.eax, c.xmm[3].u[0]);  // 0027FC1E movss [eax], xmm3
    W32(c.eax + 0x4u, c.xmm[4].u[0]);  // 0027FC22 movss [eax+0x04], xmm4
    W32(c.eax + 0x8u, c.xmm[5].u[0]);  // 0027FC27 movss [eax+0x08], xmm5
loc_0027FC2C:
    c.edi = Pop(c);  // 0027FC2C pop edi
    c.ebx = Pop(c);  // 0027FC2D pop ebx
    c.esp = c.ebp;  // 0027FC2E mov esp, ebp
    c.ebp = Pop(c);  // 0027FC30 pop ebp
    return Ret(c);  // 0027FC31 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0027EF60) { decomp::exact::CG_AddTracerLocalEntity(ctx); }
DECOMP_FUNC(0027F920) { decomp::exact::CG_DObjGetTagMatrix(ctx); }
DECOMP_FUNC(0027FAC0) { decomp::exact::CG_AdjustPositionForMover(ctx); }
