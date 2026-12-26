// anim/dobj: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// DObj_GetBoneBasePose (00237CD0)
// DObj_GetBoneBasePose (stdcall: object, bone): the bone's base pose (0x30 bytes each at parts +4, count +0; an
// index out of range taken as 0); past the last bone the first model's skeleton's (+0x20) +4
void DObj_GetBoneBasePose(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00237CD0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00237CD1 mov ebx, [esp+0x08]
    c.eax = uint32_t(R8(c.ebx + 0x2Eu));  // 00237CD5 movzx eax, byte ptr [ebx+0x2E]
    Push(c, c.ebp);  // 00237CD9 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 00237CDA mov ebp, [esp+0x10]
    Push(c, c.esi);  // 00237CDE push esi
    Push(c, c.edi);  // 00237CDF push edi
    c.esi = 0u;  // 00237CE0 xor esi, esi
    c.edi = 0u;  // 00237CE2 xor edi, edi
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 00237CE6 mov [esp+0x18], eax
    if (int32_t(ua) <= 0) goto loc_00237D2D;  // 00237CEA jle 0x00237D2D
    c.ebx = c.ebx + 0x38u;  // 00237CEC add ebx, 0x38
loc_00237CF0:
    c.edx = R32(c.ebx);  // 00237CF0 mov edx, [ebx]
    c.eax = 0u;  // 00237CF2 xor eax, eax
    ua = R32(c.edx + 0x24u); ub = c.eax;
    c.ecx = c.edx + 0x24u;  // 00237CF7 lea ecx, [edx+0x24]
    if (ua != ub) goto loc_00237D09;  // 00237CFA jnz 0x00237D09
    // 00237CFC lea esp, [esp] (filler)
loc_00237D00:
    c.ecx = c.ecx + 0x4u;  // 00237D00 add ecx, 0x04
    c.eax = c.eax + 1u;  // 00237D03 inc eax
    if (R32(c.ecx) == 0x0u) goto loc_00237D00;  // 00237D07 jz 0x00237D00
loc_00237D09:
    c.eax = R32(c.edx + c.eax * 4 + 0x24u);  // 00237D09 mov eax, [edx+eax*4+0x24]
    c.ecx = R32(c.eax + 0x8u);  // 00237D0D mov ecx, [eax+0x08]
    c.eax = R32(c.ecx + 0x10u);  // 00237D10 mov eax, [ecx+0x10]
    c.edx = c.ebp;  // 00237D13 mov edx, ebp
    c.edx = c.edx - c.esi;  // 00237D15 sub edx, esi
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_00237D3D;  // 00237D19 jl 0x00237D3D
    c.esi = c.esi + c.eax;  // 00237D1B add esi, eax
    c.eax = R32(c.esp + 0x18u);  // 00237D1D mov eax, [esp+0x18]
    c.edi = c.edi + 1u;  // 00237D21 inc edi
    c.ebx = c.ebx + 0x4u;  // 00237D22 add ebx, 0x04
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_00237CF0;  // 00237D27 jl 0x00237CF0
    c.ebx = R32(c.esp + 0x14u);  // 00237D29 mov ebx, [esp+0x14]
loc_00237D2D:
    c.eax = R32(c.ebx + 0x38u);  // 00237D2D mov eax, [ebx+0x38]
    c.eax = R32(c.eax + 0x20u);  // 00237D30 mov eax, [eax+0x20]
    c.eax = R32(c.eax + 0x4u);  // 00237D33 mov eax, [eax+0x04]
    c.edi = Pop(c);  // 00237D36 pop edi
    c.esi = Pop(c);  // 00237D37 pop esi
    c.ebp = Pop(c);  // 00237D38 pop ebp
    c.ebx = Pop(c);  // 00237D39 pop ebx
    return Ret(c, 0x8);  // 00237D3A ret 0x08
loc_00237D3D:
    c.edx = R32(c.ecx);  // 00237D3D mov edx, [ecx]
    c.ebp = c.ebp - c.esi;  // 00237D3F sub ebp, esi
    c.eax = c.ebp;  // 00237D41 mov eax, ebp
    if (c.eax >= c.edx) {  // 00237D45 jb 0x00237D49
        c.eax = 0u;  // 00237D47 xor eax, eax
    }
    c.edx = R32(c.ecx + 0x4u);  // 00237D49 mov edx, [ecx+0x04]
    c.edi = Pop(c);  // 00237D4C pop edi
    c.eax = c.eax + c.eax * 2;  // 00237D4D lea eax, [eax+eax*2]
    c.esi = Pop(c);  // 00237D50 pop esi
    c.eax = c.eax << 4u;  // 00237D51 shl eax, 0x04
    c.ebp = Pop(c);  // 00237D54 pop ebp
    c.eax = c.eax + c.edx;  // 00237D55 add eax, edx
    c.ebx = Pop(c);  // 00237D57 pop ebx
    return Ret(c, 0x8);  // 00237D58 ret 0x08
}

// XModel_GetBoneCount (0023B1E0)
// XModel_GetBoneCount (cdecl: model): the bone count (+0x10) of the first level's parts' skeleton (+8), 0 without one
void XModel_GetBoneCount(X86Context& c) {
    Push(c, c.esi);  // 0023B1E0 push esi
    Push(c, c.edi);  // 0023B1E1 push edi
    c.edi = R32(c.esp + 0xCu);  // 0023B1E2 mov edi, [esp+0x0C]
    c.esi = R32(c.edi + 0x24u);  // 0023B1E6 mov esi, [edi+0x24]
    c.eax = c.edi + 0x24u;  // 0023B1E9 lea eax, [edi+0x24]
    c.edx = 0u;  // 0023B1EC xor edx, edx
    if (c.esi != 0) goto loc_0023B201;  // 0023B1F0 jnz 0x0023B201
    c.ecx = c.eax;  // 0023B1F2 mov ecx, eax
    Push(c, c.ebx);  // 0023B1F4 push ebx
loc_0023B1F5:
    c.ebx = R32(c.ecx + 0x4u);  // 0023B1F5 mov ebx, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 0023B1F8 add ecx, 0x04
    c.edx = c.edx + 1u;  // 0023B1FB inc edx
    if (c.ebx == 0) goto loc_0023B1F5;  // 0023B1FE jz 0x0023B1F5
    c.ebx = Pop(c);  // 0023B200 pop ebx
loc_0023B201:
    c.ecx = R32(c.edi + c.edx * 4 + 0x24u);  // 0023B201 mov ecx, [edi+edx*4+0x24]
    c.edx = R32(c.ecx + 0x8u);  // 0023B205 mov edx, [ecx+0x08]
    if (c.edx == 0) goto loc_0023B22A;  // 0023B20A jz 0x0023B22A
    c.ecx = 0u;  // 0023B20C xor ecx, ecx
    if (c.esi != 0) goto loc_0023B21D;  // 0023B210 jnz 0x0023B21D
loc_0023B212:
    c.edx = R32(c.eax + 0x4u);  // 0023B212 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 0023B215 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 0023B218 inc ecx
    if (c.edx == 0) goto loc_0023B212;  // 0023B21B jz 0x0023B212
loc_0023B21D:
    c.edx = R32(c.edi + c.ecx * 4 + 0x24u);  // 0023B21D mov edx, [edi+ecx*4+0x24]
    c.eax = R32(c.edx + 0x8u);  // 0023B221 mov eax, [edx+0x08]
    c.eax = R32(c.eax + 0x10u);  // 0023B224 mov eax, [eax+0x10]
    c.edi = Pop(c);  // 0023B227 pop edi
    c.esi = Pop(c);  // 0023B228 pop esi
    return Ret(c);  // 0023B229 ret
loc_0023B22A:
    c.edi = Pop(c);  // 0023B22A pop edi
    c.eax = 0u;  // 0023B22B xor eax, eax
    c.esi = Pop(c);  // 0023B22D pop esi
    return Ret(c);  // 0023B22E ret
}

// DObj_GetTransformedBounds (0023D7B0)
// DObj_GetTransformedBounds (axis in eax; cdecl: object, &mins, &maxs): the bounds, from 0x82eed0 / 0x83ef2c, of
// each model's box (+0x38 on, count +0x2e; the box at the model's start) turned by the axis, in the game's aligned
// frame. eax maxs
void DObj_GetTransformedBounds(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0023D7B0 push ebp
    c.ebp = c.esp;  // 0023D7B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0023D7B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x34u;  // 0023D7B6 sub esp, 0x34
    LoadSS(c, 0, R32(0x82EED0u));  // 0023D7B9 movss xmm0, dword ptr [0x0082EED0]
    Push(c, c.ebx);  // 0023D7C1 push ebx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0023D7C2 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0023D7C8 movss [esp+0x10], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0023D7CE movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0023D7D4 movss [esp+0x08], xmm0
    c.xmm[0] = M128(c.esp + 0x8u);  // 0023D7DA movaps xmm0, [esp+0x08]
    Push(c, c.esi);  // 0023D7DF push esi
    c.esi = c.eax;  // 0023D7E0 mov esi, eax
    c.eax = R32(c.ebp + 0x8u);  // 0023D7E2 mov eax, [ebp+0x08]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x2Eu)));  // 0023D7E5 mov cl, byte ptr [eax+0x2E]
    M128(c.esp + 0x1Cu) = c.xmm[0];  // 0023D7E8 movaps [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EF2Cu));  // 0023D7ED movss xmm0, dword ptr [0x0083EF2C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0023D7F5 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0023D7FB movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0023D801 movss [esp+0x10], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0023D807 movss [esp+0x0C], xmm0
    c.xmm[0] = M128(c.esp + 0xCu);  // 0023D80D movaps xmm0, [esp+0x0C]
    c.ebx = 0u;  // 0023D812 xor ebx, ebx
    ua = (c.ecx & 0xFF);
    Push(c, c.edi);  // 0023D816 push edi
    M128(c.esp + 0x30u) = c.xmm[0];  // 0023D817 movaps [esp+0x30], xmm0
    if (int8_t(ua) == 0) goto loc_0023D849;  // 0023D81C jbe 0x0023D849
    c.eax = c.eax + 0x38u;  // 0023D81E add eax, 0x38
    W32(c.esp + 0xCu, c.eax);  // 0023D821 mov [esp+0x0C], eax
loc_0023D825:
    c.ecx = R32(c.esp + 0xCu);  // 0023D825 mov ecx, [esp+0x0C]
    c.edi = R32(c.ecx);  // 0023D829 mov edi, [ecx]
    c.eax = c.esp + 0x20u;  // 0023D82B lea eax, [esp+0x20]
    Push(c, c.eax);  // 0023D82F push eax
    CallAt(c, 0x0023C400, 0x0023D835);  // 0023D830 call 0x0023C400
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 0x4u);  // 0023D835 add dword ptr [esp+0x10], 0x04
    c.edx = R32(c.ebp + 0x8u);  // 0023D83A mov edx, [ebp+0x08]
    c.eax = uint32_t(R8(c.edx + 0x2Eu));  // 0023D83D movzx eax, byte ptr [edx+0x2E]
    c.esp = c.esp + 0x4u;  // 0023D841 add esp, 0x04
    c.ebx = c.ebx + 1u;  // 0023D844 inc ebx
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_0023D825;  // 0023D847 jl 0x0023D825
loc_0023D849:
    c.ecx = R32(c.ebp + 0xCu);  // 0023D849 mov ecx, [ebp+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0023D84C movss xmm0, dword ptr [esp+0x20]
    c.eax = R32(c.ebp + 0x10u);  // 0023D852 mov eax, [ebp+0x10]
    W32(c.ecx, c.xmm[0].u[0]);  // 0023D855 movss [ecx], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0023D859 movss xmm0, dword ptr [esp+0x30]
    W32(c.eax, c.xmm[0].u[0]);  // 0023D85F movss [eax], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0023D863 movss xmm0, dword ptr [esp+0x24]
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 0023D869 movss [ecx+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0023D86E movss xmm0, dword ptr [esp+0x34]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0023D874 movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0023D879 movss xmm0, dword ptr [esp+0x28]
    c.edi = Pop(c);  // 0023D87F pop edi
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 0023D880 movss [ecx+0x08], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0023D885 movss xmm0, dword ptr [esp+0x34]
    c.esi = Pop(c);  // 0023D88B pop esi
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0023D88C movss [eax+0x08], xmm0
    c.ebx = Pop(c);  // 0023D891 pop ebx
    c.esp = c.ebp;  // 0023D892 mov esp, ebp
    c.ebp = Pop(c);  // 0023D894 pop ebp
    return Ret(c);  // 0023D895 ret
}

// XModel_CalcBoneChildren (0023DB60)
// XModel_CalcBoneChildren (cdecl: model, matrices, parent): every bone after the parent (the first level's parts' +8
// skeleton: count +0x10, 12-byte entries from +0x14 with the parent at +8) whose parent it is gets its matrix (0x40
// bytes each) from its base pose (0x30 bytes each from the parts' +4, count +0) under the parent's matrix
// (PoseUnderParent through BoneMatrix_Load and BoneMatrix_Store), then its own children the same way; with parent -1
// the root bones take their pose alone. Returns the bone count. esp the function's entry esp
void XModel_CalcBoneChildren(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0023DB60 push ebp
    c.ebp = c.esp;  // 0023DB61 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0023DB63 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x174u;  // 0023DB66 sub esp, 0x174
    c.edx = R32(c.ebp + 0x8u);  // 0023DB6C mov edx, [ebp+0x08]
    Push(c, c.ebx);  // 0023DB6F push ebx
    Push(c, c.esi);  // 0023DB70 push esi
    c.esi = R32(c.edx + 0x24u);  // 0023DB71 mov esi, [edx+0x24]
    c.eax = c.edx + 0x24u;  // 0023DB74 lea eax, [edx+0x24]
    c.ecx = 0u;  // 0023DB77 xor ecx, ecx
    ua = c.esi;
    Push(c, c.edi);  // 0023DB7B push edi
    if (ua != 0) goto loc_0023DB8B;  // 0023DB7C jnz 0x0023DB8B
    // 0023DB7E mov edi, edi (filler)
loc_0023DB80:
    c.esi = R32(c.eax + 0x4u);  // 0023DB80 mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 0023DB83 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 0023DB86 inc ecx
    if (c.esi == 0) goto loc_0023DB80;  // 0023DB89 jz 0x0023DB80
loc_0023DB8B:
    c.eax = R32(c.edx + c.ecx * 4 + 0x24u);  // 0023DB8B mov eax, [edx+ecx*4+0x24]
    c.esi = R32(c.eax + 0x8u);  // 0023DB8F mov esi, [eax+0x08]
    c.ebx = R32(c.ebp + 0x10u);  // 0023DB92 mov ebx, [ebp+0x10]
    c.eax = R32(c.esi + 0x10u);  // 0023DB95 mov eax, [esi+0x10]
    c.ebx = c.ebx + 1u;  // 0023DB98 inc ebx
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x2Cu, c.esi);  // 0023DB9B mov [esp+0x2C], esi
    W32(c.esp + 0x10u, c.eax);  // 0023DB9F mov [esp+0x10], eax
    if (int32_t(ua) >= int32_t(ub)) goto loc_0023DEF5;  // 0023DBA3 jnl 0x0023DEF5
    c.eax = R32(c.ebp + 0xCu);  // 0023DBA9 mov eax, [ebp+0x0C]
    c.edi = c.ebx;  // 0023DBAC mov edi, ebx
    c.edi = c.edi << 6u;  // 0023DBAE shl edi, 0x06
    c.edi = c.edi + c.eax;  // 0023DBB1 add edi, eax
    W32(c.esp + 0xCu, c.edi);  // 0023DBB3 mov [esp+0x0C], edi
loc_0023DBB7:
    ua = c.ebx; ub = R32(c.esi + 0x10u);
    c.eax = c.ebx;  // 0023DBBA mov eax, ebx
    if (ua >= ub) {  // 0023DBBC jb 0x0023DBC0
        c.eax = 0u;  // 0023DBBE xor eax, eax
    }
    c.edx = R32(c.esi + 0x14u);  // 0023DBC0 mov edx, [esi+0x14]
    c.ecx = c.eax + c.eax * 2;  // 0023DBC3 lea ecx, [eax+eax*2]
    c.eax = R32(c.edx + c.ecx * 4 + 0x8u);  // 0023DBC6 mov eax, [edx+ecx*4+0x08]
    if (c.eax != R32(c.ebp + 0x10u)) goto loc_0023DEE1;  // 0023DBCD jnz 0x0023DEE1
    if (int32_t(c.eax) >= 0) {  // 0023DBD5 jl 0x0023DE0C
        c.edx = R32(c.ebp + 0xCu);  // 0023DBDB mov edx, [ebp+0x0C]
        c.eax = c.eax << 6u;  // 0023DBDE shl eax, 0x06
        c.eax = c.eax + c.edx;  // 0023DBE1 add eax, edx
        c.ecx = c.esp + 0x100u;  // 0023DBE3 lea ecx, [esp+0x100]
        CallAt(c, 0x0029C790, 0x0023DBEF);  // 0023DBEA call 0x0029C790
        ua = c.ebx; ub = R32(c.esi);
        c.eax = c.ebx;  // 0023DBF1 mov eax, ebx
        if (ua >= ub) {  // 0023DBF3 jb 0x0023DBF7
            c.eax = 0u;  // 0023DBF5 xor eax, eax
        }
        c.edx = R32(c.esi + 0x4u);  // 0023DBF7 mov edx, [esi+0x04]
        c.xmm[0] = M128(c.esp + 0x120u);  // 0023DBFA movaps xmm0, [esp+0x120]
        c.eax = c.eax + c.eax * 2;  // 0023DC02 lea eax, [eax+eax*2]
        c.eax = c.eax << 4u;  // 0023DC05 shl eax, 0x04
        c.eax = c.eax + c.edx;  // 0023DC08 add eax, edx
        c.ecx = c.eax;  // 0023DC0A mov ecx, eax
        c.edx = R32(c.ecx);  // 0023DC0C mov edx, [ecx]
        W32(c.esp + 0x14u, c.edx);  // 0023DC0E mov [esp+0x14], edx
        c.edx = R32(c.ecx + 0x4u);  // 0023DC12 mov edx, [ecx+0x04]
        c.ecx = R32(c.ecx + 0x8u);  // 0023DC15 mov ecx, [ecx+0x08]
        W32(c.esp + 0x1Cu, c.ecx);  // 0023DC18 mov [esp+0x1C], ecx
        LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0023DC1C movss xmm1, dword ptr [esp+0x1C]
        W32(c.esp + 0x18u, c.edx);  // 0023DC22 mov [esp+0x18], edx
        ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 0023DC26 shufps xmm1, xmm1, 0x00
        c.edx = c.eax + 0xCu;  // 0023DC2A lea edx, [eax+0x0C]
        c.ecx = R32(c.edx);  // 0023DC2D mov ecx, [edx]
        W32(c.esp + 0x20u, c.ecx);  // 0023DC2F mov [esp+0x20], ecx
        c.ecx = R32(c.edx + 0x4u);  // 0023DC33 mov ecx, [edx+0x04]
        c.edx = R32(c.edx + 0x8u);  // 0023DC36 mov edx, [edx+0x08]
        c.xmm[2] = c.xmm[0];  // 0023DC39 movaps xmm2, xmm0
        MulPs(c.xmm[2], c.xmm[1]);  // 0023DC3C mulps xmm2, xmm1
        c.xmm[1] = M128(c.esp + 0x110u);  // 0023DC3F movaps xmm1, [esp+0x110]
        c.xmm[4] = c.xmm[2];  // 0023DC47 movaps xmm4, xmm2
        LoadSS(c, 2, R32(c.esp + 0x18u));  // 0023DC4A movss xmm2, dword ptr [esp+0x18]
        ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 0023DC50 shufps xmm2, xmm2, 0x00
        c.xmm[3] = c.xmm[1];  // 0023DC54 movaps xmm3, xmm1
        MulPs(c.xmm[3], c.xmm[2]);  // 0023DC57 mulps xmm3, xmm2
        c.xmm[2] = M128(c.esp + 0x100u);  // 0023DC5A movaps xmm2, [esp+0x100]
        c.xmm[5] = c.xmm[3];  // 0023DC62 movaps xmm5, xmm3
        LoadSS(c, 3, R32(c.esp + 0x14u));  // 0023DC65 movss xmm3, dword ptr [esp+0x14]
        ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 0023DC6B shufps xmm3, xmm3, 0x00
        W32(c.esp + 0x24u, c.ecx);  // 0023DC6F mov [esp+0x24], ecx
        W32(c.esp + 0x28u, c.edx);  // 0023DC73 mov [esp+0x28], edx
        c.xmm[6] = c.xmm[2];  // 0023DC77 movaps xmm6, xmm2
        MulPs(c.xmm[6], c.xmm[3]);  // 0023DC7A mulps xmm6, xmm3
        LoadSS(c, 3, R32(c.esp + 0x28u));  // 0023DC7D movss xmm3, dword ptr [esp+0x28]
        AddPs(c.xmm[6], c.xmm[5]);  // 0023DC83 addps xmm6, xmm5
        AddPs(c.xmm[6], c.xmm[4]);  // 0023DC86 addps xmm6, xmm4
        ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 0023DC89 shufps xmm3, xmm3, 0x00
        M128(c.esp + 0x80u) = c.xmm[6];  // 0023DC8D movaps [esp+0x80], xmm6
        c.ecx = c.eax + 0x18u;  // 0023DC95 lea ecx, [eax+0x18]
        c.edx = R32(c.ecx);  // 0023DC98 mov edx, [ecx]
        W32(c.esp + 0x30u, c.edx);  // 0023DC9A mov [esp+0x30], edx
        c.edx = R32(c.ecx + 0x4u);  // 0023DC9E mov edx, [ecx+0x04]
        c.ecx = R32(c.ecx + 0x8u);  // 0023DCA1 mov ecx, [ecx+0x08]
        c.xmm[4] = c.xmm[0];  // 0023DCA4 movaps xmm4, xmm0
        MulPs(c.xmm[4], c.xmm[3]);  // 0023DCA7 mulps xmm4, xmm3
        LoadSS(c, 3, R32(c.esp + 0x24u));  // 0023DCAA movss xmm3, dword ptr [esp+0x24]
        ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 0023DCB0 shufps xmm3, xmm3, 0x00
        c.xmm[5] = c.xmm[1];  // 0023DCB4 movaps xmm5, xmm1
        MulPs(c.xmm[5], c.xmm[3]);  // 0023DCB7 mulps xmm5, xmm3
        LoadSS(c, 3, R32(c.esp + 0x20u));  // 0023DCBA movss xmm3, dword ptr [esp+0x20]
        ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 0023DCC0 shufps xmm3, xmm3, 0x00
        c.xmm[6] = c.xmm[2];  // 0023DCC4 movaps xmm6, xmm2
        MulPs(c.xmm[6], c.xmm[3]);  // 0023DCC7 mulps xmm6, xmm3
        AddPs(c.xmm[6], c.xmm[5]);  // 0023DCCA addps xmm6, xmm5
        AddPs(c.xmm[6], c.xmm[4]);  // 0023DCCD addps xmm6, xmm4
        W32(c.esp + 0x38u, c.ecx);  // 0023DCD0 mov [esp+0x38], ecx
        LoadSS(c, 3, R32(c.esp + 0x38u));  // 0023DCD4 movss xmm3, dword ptr [esp+0x38]
        c.ecx = R32(c.esp + 0x84u);  // 0023DCDA mov ecx, [esp+0x84]
        ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 0023DCE1 shufps xmm3, xmm3, 0x00
        W32(c.esp + 0x34u, c.edx);  // 0023DCE5 mov [esp+0x34], edx
        c.edx = R32(c.esp + 0x80u);  // 0023DCE9 mov edx, [esp+0x80]
        c.xmm[4] = c.xmm[0];  // 0023DCF0 movaps xmm4, xmm0
        MulPs(c.xmm[4], c.xmm[3]);  // 0023DCF3 mulps xmm4, xmm3
        LoadSS(c, 3, R32(c.esp + 0x34u));  // 0023DCF6 movss xmm3, dword ptr [esp+0x34]
        ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 0023DCFC shufps xmm3, xmm3, 0x00
        M128(c.esp + 0x70u) = c.xmm[6];  // 0023DD00 movaps [esp+0x70], xmm6
        c.xmm[5] = c.xmm[1];  // 0023DD05 movaps xmm5, xmm1
        MulPs(c.xmm[5], c.xmm[3]);  // 0023DD08 mulps xmm5, xmm3
        LoadSS(c, 3, R32(c.esp + 0x30u));  // 0023DD0B movss xmm3, dword ptr [esp+0x30]
        ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 0023DD11 shufps xmm3, xmm3, 0x00
        c.xmm[6] = c.xmm[2];  // 0023DD15 movaps xmm6, xmm2
        MulPs(c.xmm[6], c.xmm[3]);  // 0023DD18 mulps xmm6, xmm3
        W32(c.esp + 0xC0u, c.edx);  // 0023DD1B mov [esp+0xC0], edx
        c.edx = R32(c.esp + 0x88u);  // 0023DD22 mov edx, [esp+0x88]
        AddPs(c.xmm[6], c.xmm[5]);  // 0023DD29 addps xmm6, xmm5
        AddPs(c.xmm[6], c.xmm[4]);  // 0023DD2C addps xmm6, xmm4
        M128(c.esp + 0x60u) = c.xmm[6];  // 0023DD2F movaps [esp+0x60], xmm6
        W32(c.esp + 0xC4u, c.ecx);  // 0023DD34 mov [esp+0xC4], ecx
        W32(c.esp + 0xC8u, c.edx);  // 0023DD3B mov [esp+0xC8], edx
        c.ecx = R32(c.esp + 0x8Cu);  // 0023DD42 mov ecx, [esp+0x8C]
        LoadSS(c, 3, R32(c.eax + 0x2Cu));  // 0023DD49 movss xmm3, dword ptr [eax+0x2C]
        c.edx = R32(c.esp + 0x70u);  // 0023DD4E mov edx, [esp+0x70]
        W32(c.esp + 0xCCu, c.ecx);  // 0023DD52 mov [esp+0xCC], ecx
        c.ecx = R32(c.esp + 0x74u);  // 0023DD59 mov ecx, [esp+0x74]
        W32(c.esp + 0xD4u, c.ecx);  // 0023DD5D mov [esp+0xD4], ecx
        c.ecx = R32(c.esp + 0x7Cu);  // 0023DD64 mov ecx, [esp+0x7C]
        ShufPs(c.xmm[3], c.xmm[3], 0x00u);  // 0023DD68 shufps xmm3, xmm3, 0x00
        MulPs(c.xmm[0], c.xmm[3]);  // 0023DD6C mulps xmm0, xmm3
        c.xmm[3] = c.xmm[0];  // 0023DD6F movaps xmm3, xmm0
        LoadSS(c, 0, R32(c.eax + 0x28u));  // 0023DD72 movss xmm0, dword ptr [eax+0x28]
        ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0023DD77 shufps xmm0, xmm0, 0x00
        MulPs(c.xmm[1], c.xmm[0]);  // 0023DD7B mulps xmm1, xmm0
        LoadSS(c, 0, R32(c.eax + 0x24u));  // 0023DD7E movss xmm0, dword ptr [eax+0x24]
        W32(c.esp + 0xD0u, c.edx);  // 0023DD83 mov [esp+0xD0], edx
        c.edx = R32(c.esp + 0x78u);  // 0023DD8A mov edx, [esp+0x78]
        W32(c.esp + 0xDCu, c.ecx);  // 0023DD8E mov [esp+0xDC], ecx
        c.ecx = R32(c.esp + 0x64u);  // 0023DD95 mov ecx, [esp+0x64]
        ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0023DD99 shufps xmm0, xmm0, 0x00
        MulPs(c.xmm[2], c.xmm[0]);  // 0023DD9D mulps xmm2, xmm0
        c.xmm[0] = M128(c.esp + 0x130u);  // 0023DDA0 movaps xmm0, [esp+0x130]
        W32(c.esp + 0xD8u, c.edx);  // 0023DDA8 mov [esp+0xD8], edx
        c.edx = R32(c.esp + 0x60u);  // 0023DDAF mov edx, [esp+0x60]
        W32(c.esp + 0xE4u, c.ecx);  // 0023DDB3 mov [esp+0xE4], ecx
        c.ecx = R32(c.esp + 0x6Cu);  // 0023DDBA mov ecx, [esp+0x6C]
        AddPs(c.xmm[0], c.xmm[2]);  // 0023DDBE addps xmm0, xmm2
        W32(c.esp + 0xE0u, c.edx);  // 0023DDC1 mov [esp+0xE0], edx
        c.edx = R32(c.esp + 0x68u);  // 0023DDC8 mov edx, [esp+0x68]
        W32(c.esp + 0xECu, c.ecx);  // 0023DDCC mov [esp+0xEC], ecx
        AddPs(c.xmm[0], c.xmm[1]);  // 0023DDD3 addps xmm0, xmm1
        AddPs(c.xmm[0], c.xmm[3]);  // 0023DDD6 addps xmm0, xmm3
        c.ecx = c.esp + 0xC0u;  // 0023DDD9 lea ecx, [esp+0xC0]
        c.eax = c.edi;  // 0023DDE0 mov eax, edi
        W32(c.esp + 0xE8u, c.edx);  // 0023DDE2 mov [esp+0xE8], edx
        M128(c.esp + 0xF0u) = c.xmm[0];  // 0023DDE9 movaps [esp+0xF0], xmm0
        CallAt(c, 0x0029C9E0, 0x0023DDF6);  // 0023DDF1 call 0x0029C9E0
        c.edx = R32(c.ebp + 0xCu);  // 0023DDF6 mov edx, [ebp+0x0C]
        c.eax = R32(c.ebp + 0x8u);  // 0023DDF9 mov eax, [ebp+0x08]
        Push(c, c.ebx);  // 0023DDFC push ebx
        Push(c, c.edx);  // 0023DDFD push edx
        Push(c, c.eax);  // 0023DDFE push eax
        CallAt(c, 0x0023DB60, 0x0023DE04);  // 0023DDFF call 0x0023DB60
        c.esp = c.esp + 0xCu;  // 0023DE04 add esp, 0x0C
        goto loc_0023DEE1;  // 0023DE07 jmp 0x0023DEE1
    }
    ua = c.ebx; ub = R32(c.esi);
    c.eax = c.ebx;  // 0023DE0E mov eax, ebx
    if (ua >= ub) {  // 0023DE10 jb 0x0023DE14
        c.eax = 0u;  // 0023DE12 xor eax, eax
    }
    c.ecx = R32(c.esi + 0x4u);  // 0023DE14 mov ecx, [esi+0x04]
    c.eax = c.eax + c.eax * 2;  // 0023DE17 lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 0023DE1A shl eax, 0x04
    c.eax = c.eax + c.ecx;  // 0023DE1D add eax, ecx
    c.esi = c.eax;  // 0023DE1F mov esi, eax
    c.ecx = 0x9u;  // 0023DE21 mov ecx, 0x09
    c.edi = c.esp + 0x9Cu;  // 0023DE26 lea edi, [esp+0x9C]
    x86_rep_movs(c, kernel::g_base, 4);  // 0023DE2D rep movsd
    c.ecx = R32(c.esp + 0x9Cu);  // 0023DE2F mov ecx, [esp+0x9C]
    c.edx = R32(c.esp + 0xA0u);  // 0023DE36 mov edx, [esp+0xA0]
    W32(c.esp + 0x48u, c.ecx);  // 0023DE3D mov [esp+0x48], ecx
    c.ecx = R32(c.esp + 0xA4u);  // 0023DE41 mov ecx, [esp+0xA4]
    W32(c.esp + 0x4Cu, c.edx);  // 0023DE48 mov [esp+0x4C], edx
    c.edx = R32(c.esp + 0xA8u);  // 0023DE4C mov edx, [esp+0xA8]
    W32(c.esp + 0x50u, c.ecx);  // 0023DE53 mov [esp+0x50], ecx
    c.ecx = R32(c.esp + 0xACu);  // 0023DE57 mov ecx, [esp+0xAC]
    W32(c.esp + 0x3Cu, c.edx);  // 0023DE5E mov [esp+0x3C], edx
    c.edx = R32(c.esp + 0xB0u);  // 0023DE62 mov edx, [esp+0xB0]
    W32(c.esp + 0x40u, c.ecx);  // 0023DE69 mov [esp+0x40], ecx
    c.ecx = R32(c.esp + 0xB4u);  // 0023DE6D mov ecx, [esp+0xB4]
    W32(c.esp + 0x44u, c.edx);  // 0023DE74 mov [esp+0x44], edx
    c.edx = R32(c.esp + 0xB8u);  // 0023DE78 mov edx, [esp+0xB8]
    W32(c.esp + 0x54u, c.ecx);  // 0023DE7F mov [esp+0x54], ecx
    c.ecx = R32(c.esp + 0xBCu);  // 0023DE83 mov ecx, [esp+0xBC]
    W32(c.esp + 0x58u, c.edx);  // 0023DE8A mov [esp+0x58], edx
    W32(c.esp + 0x5Cu, c.ecx);  // 0023DE8E mov [esp+0x5C], ecx
    c.edx = c.esp + 0x48u;  // 0023DE92 lea edx, [esp+0x48]
    c.xmm[0] = M128(c.edx);  // 0023DE96 movups xmm0, [edx]
    M128(c.esp + 0x140u) = c.xmm[0];  // 0023DE99 movaps [esp+0x140], xmm0
    c.ecx = c.esp + 0x3Cu;  // 0023DEA1 lea ecx, [esp+0x3C]
    c.xmm[0] = M128(c.ecx);  // 0023DEA5 movups xmm0, [ecx]
    M128(c.esp + 0x150u) = c.xmm[0];  // 0023DEA8 movaps [esp+0x150], xmm0
    c.edx = c.esp + 0x54u;  // 0023DEB0 lea edx, [esp+0x54]
    c.xmm[0] = M128(c.edx);  // 0023DEB4 movups xmm0, [edx]
    M128(c.esp + 0x160u) = c.xmm[0];  // 0023DEB7 movaps [esp+0x160], xmm0
    c.xmm[0] = M128(c.eax + 0x24u);  // 0023DEBF movups xmm0, [eax+0x24]
    c.eax = R32(c.esp + 0xCu);  // 0023DEC3 mov eax, [esp+0x0C]
    c.ecx = c.esp + 0x140u;  // 0023DEC7 lea ecx, [esp+0x140]
    M128(c.esp + 0x170u) = c.xmm[0];  // 0023DECE movaps [esp+0x170], xmm0
    CallAt(c, 0x0029C9E0, 0x0023DEDB);  // 0023DED6 call 0x0029C9E0
    c.esi = R32(c.esp + 0x2Cu);  // 0023DEDB mov esi, [esp+0x2C]
    c.edi = c.eax;  // 0023DEDF mov edi, eax
loc_0023DEE1:
    c.eax = R32(c.esp + 0x10u);  // 0023DEE1 mov eax, [esp+0x10]
    c.ebx = c.ebx + 1u;  // 0023DEE5 inc ebx
    c.edi = c.edi + 0x40u;  // 0023DEE6 add edi, 0x40
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0xCu, c.edi);  // 0023DEEB mov [esp+0x0C], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_0023DBB7;  // 0023DEEF jl 0x0023DBB7
loc_0023DEF5:
    c.edi = Pop(c);  // 0023DEF5 pop edi
    c.esi = Pop(c);  // 0023DEF6 pop esi
    c.ebx = Pop(c);  // 0023DEF7 pop ebx
    c.esp = c.ebp;  // 0023DEF8 mov esp, ebp
    c.ebp = Pop(c);  // 0023DEFA pop ebp
    return Ret(c);  // 0023DEFB ret
}

// DObj_UpdateSkeleton (00240D70)
// DObj_UpdateSkeleton (cdecl: object, bone): the skeleton again after a bone (counted over all models) changed. The
// bone's model (one past the last counts as model 0) has the bone's descendants recomputed (0x23db60, with the
// bone's index in that model), the models after it their whole skeletons (0x23df00), each hanging from its parent
// bone (+0x58, 0xff none) of the matrices (+0x20, 0x40 bytes each from +0x30). eax as the game leaves it
void DObj_UpdateSkeleton(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 00240D70 sub esp, 0x10
    Push(c, c.ebx);  // 00240D73 push ebx
    Push(c, c.ebp);  // 00240D74 push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 00240D75 mov ebp, [esp+0x1C]
    c.eax = R32(c.ebp + 0x20u);  // 00240D79 mov eax, [ebp+0x20]
    W32(c.esp + 0x14u, c.eax);  // 00240D7C mov [esp+0x14], eax
    c.eax = uint32_t(R8(c.ebp + 0x2Eu));  // 00240D80 movzx eax, byte ptr [ebp+0x2E]
    c.ebx = 0u;  // 00240D84 xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 00240D88 push esi
    Push(c, c.edi);  // 00240D89 push edi
    W32(c.esp + 0x14u, c.ebx);  // 00240D8A mov [esp+0x14], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00240D8E mov [esp+0x10], ebx
    W32(c.esp + 0x18u, c.eax);  // 00240D92 mov [esp+0x18], eax
    if (int32_t(ua) <= int32_t(ub)) goto loc_00240E61;  // 00240D96 jle 0x00240E61
    c.ebp = c.ebp + 0x38u;  // 00240D9C add ebp, 0x38
loc_00240DA0:
    c.edi = R32(c.ebp);  // 00240DA0 mov edi, [ebp]
    c.esi = R32(c.edi + 0x24u);  // 00240DA3 mov esi, [edi+0x24]
    c.eax = c.edi + 0x24u;  // 00240DA6 lea eax, [edi+0x24]
    c.edx = 0u;  // 00240DA9 xor edx, edx
    if (c.esi != 0) goto loc_00240DBA;  // 00240DAD jnz 0x00240DBA
    c.ecx = c.eax;  // 00240DAF mov ecx, eax
loc_00240DB1:
    c.ecx = c.ecx + 0x4u;  // 00240DB1 add ecx, 0x04
    c.edx = c.edx + 1u;  // 00240DB4 inc edx
    if (R32(c.ecx) == 0x0u) goto loc_00240DB1;  // 00240DB8 jz 0x00240DB1
loc_00240DBA:
    c.ecx = R32(c.edi + c.edx * 4 + 0x24u);  // 00240DBA mov ecx, [edi+edx*4+0x24]
    c.edx = R32(c.ecx + 0x8u);  // 00240DBE mov edx, [ecx+0x08]
    if (c.edx == 0) goto loc_00240DE7;  // 00240DC3 jz 0x00240DE7
    c.ecx = 0u;  // 00240DC5 xor ecx, ecx
    if (c.esi != 0) goto loc_00240DDB;  // 00240DC9 jnz 0x00240DDB
    goto loc_00240DD0;  // 00240DCB jmp 0x00240DD0
loc_00240DD0:
    c.edx = R32(c.eax + 0x4u);  // 00240DD0 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 00240DD3 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 00240DD6 inc ecx
    if (c.edx == 0) goto loc_00240DD0;  // 00240DD9 jz 0x00240DD0
loc_00240DDB:
    c.edx = R32(c.edi + c.ecx * 4 + 0x24u);  // 00240DDB mov edx, [edi+ecx*4+0x24]
    c.eax = R32(c.edx + 0x8u);  // 00240DDF mov eax, [edx+0x08]
    c.eax = R32(c.eax + 0x10u);  // 00240DE2 mov eax, [eax+0x10]
    goto loc_00240DE9;  // 00240DE5 jmp 0x00240DE9
loc_00240DE7:
    c.eax = 0u;  // 00240DE7 xor eax, eax
loc_00240DE9:
    c.ecx = R32(c.esp + 0x10u);  // 00240DE9 mov ecx, [esp+0x10]
    c.eax = c.eax + c.ecx;  // 00240DED add eax, ecx
    if (int32_t(R32(c.esp + 0x28u)) < int32_t(c.eax)) goto loc_00240E55;  // 00240DF3 jl 0x00240E55
    c.esi = R32(c.edi + 0x24u);  // 00240DF5 mov esi, [edi+0x24]
    c.eax = c.edi + 0x24u;  // 00240DF8 lea eax, [edi+0x24]
    c.edx = 0u;  // 00240DFB xor edx, edx
    if (c.esi != 0) goto loc_00240E0C;  // 00240DFF jnz 0x00240E0C
    c.ecx = c.eax;  // 00240E01 mov ecx, eax
loc_00240E03:
    c.ecx = c.ecx + 0x4u;  // 00240E03 add ecx, 0x04
    c.edx = c.edx + 1u;  // 00240E06 inc edx
    if (R32(c.ecx) == 0x0u) goto loc_00240E03;  // 00240E0A jz 0x00240E03
loc_00240E0C:
    c.edx = R32(c.edi + c.edx * 4 + 0x24u);  // 00240E0C mov edx, [edi+edx*4+0x24]
    c.ecx = R32(c.edx + 0x8u);  // 00240E10 mov ecx, [edx+0x08]
    if (c.ecx == 0) goto loc_00240E37;  // 00240E15 jz 0x00240E37
    c.ecx = 0u;  // 00240E17 xor ecx, ecx
    if (c.esi != 0) goto loc_00240E2B;  // 00240E1B jnz 0x00240E2B
    // 00240E1D lea ecx, [ecx] (filler)
loc_00240E20:
    c.edx = R32(c.eax + 0x4u);  // 00240E20 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 00240E23 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 00240E26 inc ecx
    if (c.edx == 0) goto loc_00240E20;  // 00240E29 jz 0x00240E20
loc_00240E2B:
    c.eax = R32(c.edi + c.ecx * 4 + 0x24u);  // 00240E2B mov eax, [edi+ecx*4+0x24]
    c.ecx = R32(c.eax + 0x8u);  // 00240E2F mov ecx, [eax+0x08]
    c.eax = R32(c.ecx + 0x10u);  // 00240E32 mov eax, [ecx+0x10]
    goto loc_00240E39;  // 00240E35 jmp 0x00240E39
loc_00240E37:
    c.eax = 0u;  // 00240E37 xor eax, eax
loc_00240E39:
    c.edi = R32(c.esp + 0x10u);  // 00240E39 mov edi, [esp+0x10]
    c.edi = c.edi + c.eax;  // 00240E3D add edi, eax
    c.eax = R32(c.esp + 0x18u);  // 00240E3F mov eax, [esp+0x18]
    c.ebx = c.ebx + 1u;  // 00240E43 inc ebx
    c.ebp = c.ebp + 0x4u;  // 00240E44 add ebp, 0x04
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x10u, c.edi);  // 00240E49 mov [esp+0x10], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_00240DA0;  // 00240E4D jl 0x00240DA0
    goto loc_00240E5D;  // 00240E53 jmp 0x00240E5D
loc_00240E55:
    c.eax = R32(c.esp + 0x18u);  // 00240E55 mov eax, [esp+0x18]
    W32(c.esp + 0x14u, c.ebx);  // 00240E59 mov [esp+0x14], ebx
loc_00240E5D:
    c.ebp = R32(c.esp + 0x24u);  // 00240E5D mov ebp, [esp+0x24]
loc_00240E61:
    c.ecx = R32(c.esp + 0x14u);  // 00240E61 mov ecx, [esp+0x14]
    if (int32_t(c.ecx) >= int32_t(c.eax)) goto loc_00240EED;  // 00240E67 jnl 0x00240EED
    c.ebx = 0xFFFFFFA0u;  // 00240E6D mov ebx, 0xFFFFFFA0
    c.esi = c.ecx + c.ebp * 1 + 0x60u;  // 00240E72 lea esi, [ecx+ebp*1+0x60]
    c.edi = c.ebp + c.ecx * 4 + 0x38u;  // 00240E76 lea edi, [ebp+ecx*4+0x38]
    c.ebx = c.ebx - c.ebp;  // 00240E7A sub ebx, ebp
    // 00240E7C lea esp, [esp] (filler)
loc_00240E80:
    SetLow8(c.eax, uint32_t(R8(c.esi - 0x8u)));  // 00240E80 mov al, byte ptr [esi-0x08]
    c.ecx = 0u;  // 00240E83 xor ecx, ecx
    if ((c.eax & 0xFF) != 0xFFu) {  // 00240E87 jz 0x00240E99
        c.edx = (c.eax & 0xFF);  // 00240E89 movzx edx, al
        c.eax = R32(c.esp + 0x1Cu);  // 00240E8C mov eax, [esp+0x1C]
        c.edx = c.edx << 6u;  // 00240E90 shl edx, 0x06
        c.ecx = c.edx + c.eax * 1 + 0x30u;  // 00240E93 lea ecx, [edx+eax*1+0x30]
        goto loc_00240E9D;  // 00240E97 jmp 0x00240E9D
    }
    c.eax = R32(c.esp + 0x1Cu);  // 00240E99 mov eax, [esp+0x1C]
loc_00240E9D:
    c.ebp = R32(c.esp + 0x14u);  // 00240E9D mov ebp, [esp+0x14]
    c.edx = c.ebx + c.esi * 1;  // 00240EA1 lea edx, [ebx+esi*1]
    ua = c.edx; ub = c.ebp;
    c.edx = uint32_t(R8(c.esi));  // 00240EA6 movzx edx, byte ptr [esi]
    if (ua == ub) {  // 00240EA9 jnz 0x00240EC6
        c.ecx = R32(c.esp + 0x28u);  // 00240EAB mov ecx, [esp+0x28]
        c.ecx = c.ecx - R32(c.esp + 0x10u);  // 00240EAF sub ecx, [esp+0x10]
        Push(c, c.ecx);  // 00240EB3 push ecx
        c.ecx = R32(c.edi);  // 00240EB4 mov ecx, [edi]
        c.edx = c.edx << 6u;  // 00240EB6 shl edx, 0x06
        c.eax = c.edx + c.eax * 1 + 0x30u;  // 00240EB9 lea eax, [edx+eax*1+0x30]
        Push(c, c.eax);  // 00240EBD push eax
        Push(c, c.ecx);  // 00240EBE push ecx
        CallAt(c, 0x0023DB60, 0x00240EC4);  // 00240EBF call 0x0023DB60
        goto loc_00240ED7;  // 00240EC4 jmp 0x00240ED7
    }
    Push(c, c.ecx);  // 00240EC6 push ecx
    c.ecx = R32(c.edi);  // 00240EC7 mov ecx, [edi]
    c.edx = c.edx << 6u;  // 00240EC9 shl edx, 0x06
    c.eax = c.edx + c.eax * 1 + 0x30u;  // 00240ECC lea eax, [edx+eax*1+0x30]
    Push(c, c.eax);  // 00240ED0 push eax
    Push(c, c.ecx);  // 00240ED1 push ecx
    CallAt(c, 0x0023DF00, 0x00240ED7);  // 00240ED2 call 0x0023DF00
loc_00240ED7:
    c.eax = R32(c.esp + 0x30u);  // 00240ED7 mov eax, [esp+0x30]
    c.ecx = uint32_t(R8(c.eax + 0x2Eu));  // 00240EDB movzx ecx, byte ptr [eax+0x2E]
    c.esp = c.esp + 0xCu;  // 00240EDF add esp, 0x0C
    c.edi = c.edi + 0x4u;  // 00240EE2 add edi, 0x04
    c.esi = c.esi + 1u;  // 00240EE5 inc esi
    c.edx = c.ebx + c.esi * 1;  // 00240EE6 lea edx, [ebx+esi*1]
    if (int32_t(c.edx) < int32_t(c.ecx)) goto loc_00240E80;  // 00240EEB jl 0x00240E80
loc_00240EED:
    c.edi = Pop(c);  // 00240EED pop edi
    c.esi = Pop(c);  // 00240EEE pop esi
    c.ebp = Pop(c);  // 00240EEF pop ebp
    c.ebx = Pop(c);  // 00240EF0 pop ebx
    c.esp = c.esp + 0x10u;  // 00240EF1 add esp, 0x10
    return Ret(c);  // 00240EF4 ret
}

// DObj_CalcBasePose (00240F00)
// DObj_CalcBasePose (cdecl: object, its slot written): each model's (+0x38, count +0x2e) base pose through
// 0x23df00, from its bone (+0x60, 0x40 bytes each from +0x20's +0x30) and its parent's (+0x58, 0xff none)
void DObj_CalcBasePose(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 00240F00 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00240F01 mov ebx, [esp+0x08]
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x2Eu)));  // 00240F05 mov al, byte ptr [ebx+0x2E]
    ua = (c.eax & 0xFF);
    Push(c, c.ebp);  // 00240F0A push ebp
    c.ebp = R32(c.ebx + 0x20u);  // 00240F0B mov ebp, [ebx+0x20]
    if (int8_t(ua) == 0) goto loc_00240F62;  // 00240F0E jbe 0x00240F62
    Push(c, c.esi);  // 00240F10 push esi
    c.eax = 0xFFFFFFA0u;  // 00240F11 mov eax, 0xFFFFFFA0
    c.eax = c.eax - c.ebx;  // 00240F16 sub eax, ebx
    Push(c, c.edi);  // 00240F18 push edi
    c.esi = c.ebx + 0x60u;  // 00240F19 lea esi, [ebx+0x60]
    c.edi = c.ebx + 0x38u;  // 00240F1C lea edi, [ebx+0x38]
    W32(c.esp + 0x14u, c.eax);  // 00240F1F mov [esp+0x14], eax
loc_00240F23:
    SetLow8(c.ecx, uint32_t(R8(c.esi - 0x8u)));  // 00240F23 mov cl, byte ptr [esi-0x08]
    c.eax = 0u;  // 00240F26 xor eax, eax
    if ((c.ecx & 0xFF) != 0xFFu) {  // 00240F2B jz 0x00240F37
        c.eax = (c.ecx & 0xFF);  // 00240F2D movzx eax, cl
        c.eax = c.eax << 6u;  // 00240F30 shl eax, 0x06
        c.eax = c.eax + c.ebp * 1 + 0x30u;  // 00240F33 lea eax, [eax+ebp*1+0x30]
    }
    c.ecx = uint32_t(R8(c.esi));  // 00240F37 movzx ecx, byte ptr [esi]
    Push(c, c.eax);  // 00240F3A push eax
    c.eax = R32(c.edi);  // 00240F3B mov eax, [edi]
    c.ecx = c.ecx << 6u;  // 00240F3D shl ecx, 0x06
    c.edx = c.ecx + c.ebp * 1 + 0x30u;  // 00240F40 lea edx, [ecx+ebp*1+0x30]
    Push(c, c.edx);  // 00240F44 push edx
    Push(c, c.eax);  // 00240F45 push eax
    CallAt(c, 0x0023DF00, 0x00240F4B);  // 00240F46 call 0x0023DF00
    c.ecx = R32(c.esp + 0x20u);  // 00240F4B mov ecx, [esp+0x20]
    c.edx = uint32_t(R8(c.ebx + 0x2Eu));  // 00240F4F movzx edx, byte ptr [ebx+0x2E]
    c.esp = c.esp + 0xCu;  // 00240F53 add esp, 0x0C
    c.edi = c.edi + 0x4u;  // 00240F56 add edi, 0x04
    c.esi = c.esi + 1u;  // 00240F59 inc esi
    c.ecx = c.ecx + c.esi;  // 00240F5A add ecx, esi
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_00240F23;  // 00240F5E jl 0x00240F23
    c.edi = Pop(c);  // 00240F60 pop edi
    c.esi = Pop(c);  // 00240F61 pop esi
loc_00240F62:
    c.ebp = Pop(c);  // 00240F62 pop ebp
    c.ebx = Pop(c);  // 00240F63 pop ebx
    return Ret(c);  // 00240F64 ret
}

// XModel_GetLodParts (00014260)
// XModel_GetLodParts (level in eax, model in edx): the parts (+8) of that level, or of the first one with parts for a
// negative level
void XModel_GetLodParts(X86Context& c) {
    if (int32_t(c.eax) >= 0) goto loc_0001428D;  // 00014262 jnl 0x0001428D
    c.eax = c.edx + 0x24u;  // 00014264 lea eax, [edx+0x24]
    Push(c, c.esi);  // 00014267 push esi
    c.esi = R32(c.eax);  // 00014268 mov esi, [eax]
    c.ecx = 0u;  // 0001426A xor ecx, ecx
    if (c.esi != 0) goto loc_00014284;  // 0001426E jnz 0x00014284
loc_00014270:
    c.esi = R32(c.eax + 0x4u);  // 00014270 mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 00014273 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 00014276 inc ecx
    if (c.esi == 0) goto loc_00014270;  // 00014279 jz 0x00014270
    c.eax = R32(c.edx + c.ecx * 4 + 0x24u);  // 0001427B mov eax, [edx+ecx*4+0x24]
    c.eax = R32(c.eax + 0x8u);  // 0001427F mov eax, [eax+0x08]
    c.esi = Pop(c);  // 00014282 pop esi
    return Ret(c);  // 00014283 ret
loc_00014284:
    c.ecx = R32(c.edx + c.ecx * 4 + 0x24u);  // 00014284 mov ecx, [edx+ecx*4+0x24]
    c.eax = R32(c.ecx + 0x8u);  // 00014288 mov eax, [ecx+0x08]
    c.esi = Pop(c);  // 0001428B pop esi
    return Ret(c);  // 0001428C ret
loc_0001428D:
    c.edx = R32(c.edx + c.eax * 4 + 0x24u);  // 0001428D mov edx, [edx+eax*4+0x24]
    c.eax = R32(c.edx + 0x8u);  // 00014291 mov eax, [edx+0x08]
    return Ret(c);  // 00014294 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00237CD0) { decomp::exact::DObj_GetBoneBasePose(ctx); }
DECOMP_FUNC(0023B1E0) { decomp::exact::XModel_GetBoneCount(ctx); }
DECOMP_FUNC(0023D7B0) { decomp::exact::DObj_GetTransformedBounds(ctx); }
DECOMP_FUNC(0023DB60) { decomp::exact::XModel_CalcBoneChildren(ctx); }
DECOMP_FUNC(00240D70) { decomp::exact::DObj_UpdateSkeleton(ctx); }
DECOMP_FUNC(00240F00) { decomp::exact::DObj_CalcBasePose(ctx); }
DECOMP_FUNC(00014260) { decomp::exact::XModel_GetLodParts(ctx); }
