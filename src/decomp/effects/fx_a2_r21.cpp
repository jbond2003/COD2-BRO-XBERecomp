// agent 2, round 21: fx emitter action runner, drafted by tools/decomp/draft.py and reviewed against the game's
// listing, register for register (src/decomp/regs.h); checked with made-up cases (tools/decomp/tests/a2_r21.h) and
// autotest.py.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// x87 stack slot i
inline double& ST_a2r21(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// FxEmitter_RunActions (0009C7B0): (emitter, time, a, b, flag), this in ecx (the action list: +0 the array, +6 the
// count): the emitter (0x973b0) brought to time (+0xb0, step +0xb4 clamped by [0x7c6490] or from its rate curve
// 0x9c6e0 at +0xb8 when bit 3 of +0xae is clear and the step stays positive); [0x909f10] this; with flag clear each
// action whose window (+4: start, end) holds the time is run (vtable +0); else, or when an action is a spawner
// (+0x14), the emitter's particles are advanced (0x97200, 0x97580) and the actions run per step, then the emitter
// finished (0x979d0) (ret 0x14)
void FxEmitter_RunActions(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0xCu;  // 0009C7B0 sub esp, 0x0C
    Push(c, c.ebx);  // 0009C7B3 push ebx
    Push(c, c.edi);  // 0009C7B4 push edi
    c.edi = R32(c.esp + 0x18u);  // 0009C7B5 mov edi, [esp+0x18]
    c.ebx = c.ecx;  // 0009C7B9 mov ebx, ecx
    c.ecx = c.edi;  // 0009C7BB mov ecx, edi
    CallAt(c, 0x000973B0, 0x0009C7C2);  // 0009C7BD call 0x000973B0
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0009C7C2 movss xmm1, dword ptr [esp+0x20]
    LoadSS(c, 2, R32(0x7C6490u));  // 0009C7C8 movss xmm2, dword ptr [0x007C6490]
    c.eax = 0u;  // 0009C7D0 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.edi + 0xAEu)));  // 0009C7D2 mov al, byte ptr [edi+0xAE]
    c.xmm[0] = c.xmm[1];  // 0009C7D8 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0xB0u);  // 0009C7DB subss xmm0, [edi+0xB0]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0009C7E3 movss [esp+0x10], xmm0
    c.eax = c.eax & 0x8u;  // 0009C7E9 and eax, 0x08
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_0009C88A;  // 0009C7EF jbe 0x0009C88A
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0009C7F5 movss [esp+0x10], xmm2
loc_0009C7FB:
    c.xmm[0] = X86Xmm{};  // 0009C7FB xorps xmm0, xmm0
loc_0009C7FE:
    c.eax = R32(c.esp + 0x28u);  // 0009C7FE mov eax, [esp+0x28]
    ua = c.eax;
    W32(c.edi + 0xB4u, c.xmm[0].u[0]);  // 0009C804 movss [edi+0xB4], xmm0
    W32(c.edi + 0xB0u, c.xmm[1].u[0]);  // 0009C80C movss [edi+0xB0], xmm1
    W32(0x909F10u, c.ebx);  // 0009C814 mov [0x00909F10], ebx
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x6u)))));  // 0009C81A movsx ecx, word ptr [ebx+0x06]
    Push(c, c.ebp);  // 0009C81E push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0009C81F mov ebp, [esp+0x14]
    Push(c, c.esi);  // 0009C823 push esi
    c.esi = R32(c.ebx);  // 0009C824 mov esi, [ebx]
    c.ebx = c.esi + c.ecx * 4;  // 0009C826 lea ebx, [esi+ecx*4]
    W32(c.esp + 0x14u, c.ebx);  // 0009C829 mov [esp+0x14], ebx
    if (ua != 0) goto loc_0009C8DD;  // 0009C82D jnz 0x0009C8DD
    if (c.esi == c.ebx) goto loc_0009C99C;  // 0009C835 jz 0x0009C99C
    goto loc_0009C840;  // 0009C83B jmp 0x0009C840
loc_0009C840:
    c.ecx = R32(c.esi);  // 0009C840 mov ecx, [esi]
    c.eax = R32(c.ecx + 0x14u);  // 0009C842 mov eax, [ecx+0x14]
    if (c.eax != 0) goto loc_0009C8FF;  // 0009C847 jnz 0x0009C8FF
    c.eax = R32(c.ecx + 0x4u);  // 0009C84D mov eax, [ecx+0x04]
    if (!(c.xmm[1].f[0] >= F(c.eax))) goto loc_0009C879;  // 0009C853 jb 0x0009C879
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0009C855 movss xmm0, dword ptr [eax+0x04]
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_0009C879;  // 0009C85D jb 0x0009C879
    c.eax = R32(c.esp + 0x28u);  // 0009C85F mov eax, [esp+0x28]
    c.edx = R32(c.ecx);  // 0009C863 mov edx, [ecx]
    Push(c, c.ebp);  // 0009C865 push ebp
    Push(c, c.eax);  // 0009C866 push eax
    c.eax = R32(c.esp + 0x2Cu);  // 0009C867 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 0009C86B push eax
    Push(c, c.edi);  // 0009C86C push edi
    Push(c, 0x0u);  // 0009C86D push 0x00
    Push(c, 0x0u);  // 0009C86F push 0x00
    CallAt(c, R32(c.edx), 0x0009C873);  // 0009C871 call [edx]
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 0009C873 movss xmm1, dword ptr [esp+0x28]
loc_0009C879:
    c.esi = c.esi + 0x4u;  // 0009C879 add esi, 0x04
    if (c.esi != c.ebx) goto loc_0009C840;  // 0009C87E jnz 0x0009C840
    c.esi = Pop(c);  // 0009C880 pop esi
    c.ebp = Pop(c);  // 0009C881 pop ebp
    c.edi = Pop(c);  // 0009C882 pop edi
    c.ebx = Pop(c);  // 0009C883 pop ebx
    c.esp = c.esp + 0xCu;  // 0009C884 add esp, 0x0C
    return Ret(c, 0x14);  // 0009C887 ret 0x14
loc_0009C88A:
    if (c.eax != 0) goto loc_0009C7FB;  // 0009C88C jnz 0x0009C7FB
    LoadSS(c, 1, R32(c.edi + 0xB4u));  // 0009C892 movss xmm1, dword ptr [edi+0xB4]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_0009C99E;  // 0009C89D jnbe 0x0009C99E
    c.eax = R32(c.edi + 0xB8u);  // 0009C8A3 mov eax, [edi+0xB8]
    Push(c, c.eax);  // 0009C8A9 push eax
    c.ecx = 0x909910u;  // 0009C8AA mov ecx, 0x909910
    CallAt(c, 0x0009C6E0, 0x0009C8B4);  // 0009C8AF call 0x0009C6E0
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST_a2r21(c, 0); }  // 0009C8B4 fst [esp+0x0C]
    x87_push(c, double(F(0x7C6490u)));  // 0009C8B8 fld [0x007C6490]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0009C8BE movss xmm0, dword ptr [esp+0x0C]
    da = ST_a2r21(c, 0); db = ST_a2r21(c, 1); x87_pop(c);  // 0009C8C4 fcomip st0, st1
    { ST_a2r21(c, 0) = ST_a2r21(c, 0); x87_pop(c); }  // 0009C8C6 fstp st0
    if (!(da > db)) {  // 0009C8C8 jnbe 0x0009C8D2
        LoadSS(c, 0, R32(0x7C6490u));  // 0009C8CA movss xmm0, dword ptr [0x007C6490]
    }
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0009C8D2 movss xmm1, dword ptr [esp+0x20]
    goto loc_0009C7FE;  // 0009C8D8 jmp 0x0009C7FE
loc_0009C8DD:
    if (c.esi == c.ebx) goto loc_0009C99C;  // 0009C8DF jz 0x0009C99C
loc_0009C8E5:
    c.ecx = R32(c.esi);  // 0009C8E5 mov ecx, [esi]
    c.eax = R32(c.ecx + 0x14u);  // 0009C8E7 mov eax, [ecx+0x14]
    if (c.eax != 0) goto loc_0009C8FF;  // 0009C8EC jnz 0x0009C8FF
    c.esi = c.esi + 0x4u;  // 0009C8EE add esi, 0x04
    if (c.esi != c.ebx) goto loc_0009C8E5;  // 0009C8F3 jnz 0x0009C8E5
    c.esi = Pop(c);  // 0009C8F5 pop esi
    c.ebp = Pop(c);  // 0009C8F6 pop ebp
    c.edi = Pop(c);  // 0009C8F7 pop edi
    c.ebx = Pop(c);  // 0009C8F8 pop ebx
    c.esp = c.esp + 0xCu;  // 0009C8F9 add esp, 0x0C
    return Ret(c, 0x14);  // 0009C8FC ret 0x14
loc_0009C8FF:
    if (c.esi == c.ebx) goto loc_0009C99C;  // 0009C901 jz 0x0009C99C
    Push(c, c.ebp);  // 0009C907 push ebp
    c.edx = c.esp + 0x14u;  // 0009C908 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0009C90C push edx
    c.eax = c.esp + 0x28u;  // 0009C90D lea eax, [esp+0x28]
    Push(c, c.eax);  // 0009C911 push eax
    c.ecx = c.edi;  // 0009C912 mov ecx, edi
    CallAt(c, 0x00097200, 0x0009C919);  // 0009C914 call 0x00097200
    if (c.eax == 0) goto loc_0009C99C;  // 0009C91B jz 0x0009C99C
    c.ecx = R32(c.esp + 0x20u);  // 0009C921 mov ecx, [esp+0x20]
    ua = c.ecx; ub = R32(c.esp + 0x10u);
    c.ebx = c.esi;  // 0009C929 mov ebx, esi
    W32(c.esp + 0x30u, c.ebx);  // 0009C92B mov [esp+0x30], ebx
    if (ua == ub) goto loc_0009C995;  // 0009C92F jz 0x0009C995
    goto loc_0009C937;  // 0009C931 jmp 0x0009C937
loc_0009C933:
    c.ebx = R32(c.esp + 0x30u);  // 0009C933 mov ebx, [esp+0x30]
loc_0009C937:
    c.esi = R32(c.esp + 0x14u);  // 0009C937 mov esi, [esp+0x14]
    if (c.ebx == c.esi) goto loc_0009C97A;  // 0009C93D jz 0x0009C97A
loc_0009C940:
    c.ecx = R32(c.ebx);  // 0009C940 mov ecx, [ebx]
    c.eax = R32(c.ecx + 0x4u);  // 0009C942 mov eax, [ecx+0x04]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0009C945 movss xmm0, dword ptr [esp+0x28]
    if (!(c.xmm[0].f[0] >= F(c.eax))) goto loc_0009C973;  // 0009C94E jb 0x0009C973
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 0009C950 movss xmm1, dword ptr [eax+0x04]
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_0009C973;  // 0009C958 jb 0x0009C973
    c.eax = R32(c.esp + 0x28u);  // 0009C95A mov eax, [esp+0x28]
    c.edx = R32(c.ecx);  // 0009C95E mov edx, [ecx]
    Push(c, c.ebp);  // 0009C960 push ebp
    Push(c, c.eax);  // 0009C961 push eax
    c.eax = R32(c.esp + 0x2Cu);  // 0009C962 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 0009C966 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 0009C967 mov eax, [esp+0x1C]
    Push(c, c.edi);  // 0009C96B push edi
    Push(c, c.eax);  // 0009C96C push eax
    Push(c, R32(c.esp + 0x34u));  // 0009C96D push [esp+0x34]
    CallAt(c, R32(c.edx), 0x0009C973);  // 0009C971 call [edx]
loc_0009C973:
    c.ebx = c.ebx + 0x4u;  // 0009C973 add ebx, 0x04
    if (c.ebx != c.esi) goto loc_0009C940;  // 0009C978 jnz 0x0009C940
loc_0009C97A:
    c.ecx = c.esp + 0x10u;  // 0009C97A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0009C97E push ecx
    c.edx = c.esp + 0x24u;  // 0009C97F lea edx, [esp+0x24]
    Push(c, c.edx);  // 0009C983 push edx
    c.ecx = c.edi;  // 0009C984 mov ecx, edi
    CallAt(c, 0x00097580, 0x0009C98B);  // 0009C986 call 0x00097580
    c.eax = R32(c.esp + 0x20u);  // 0009C98B mov eax, [esp+0x20]
    if (c.eax != R32(c.esp + 0x10u)) goto loc_0009C933;  // 0009C993 jnz 0x0009C933
loc_0009C995:
    c.ecx = c.edi;  // 0009C995 mov ecx, edi
    CallAt(c, 0x000979D0, 0x0009C99C);  // 0009C997 call 0x000979D0
loc_0009C99C:
    c.esi = Pop(c);  // 0009C99C pop esi
    c.ebp = Pop(c);  // 0009C99D pop ebp
loc_0009C99E:
    c.edi = Pop(c);  // 0009C99E pop edi
    c.ebx = Pop(c);  // 0009C99F pop ebx
    c.esp = c.esp + 0xCu;  // 0009C9A0 add esp, 0x0C
    return Ret(c, 0x14);  // 0009C9A3 ret 0x14
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0009C7B0) { decomp::FxEmitter_RunActions(ctx); }
