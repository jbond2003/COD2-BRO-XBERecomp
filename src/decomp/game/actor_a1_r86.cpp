// game / actor, agent 1 round 86: the cached route to an actor's goal node, whose search is timed, drafted by tools/decomp/draft.py and reviewed line by line against the
// game's listing (each line keeps the instruction it comes from): the same registers, pushes and return addresses as the
// game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// Sentient_RouteToGoalNodeCached (0020D160): (eax the goal point, stack the sentient; ret 4) -> 1 when there is no goal entity (handle 0 or 0xFFFF, or its slot empty) or the actor (+0x140) is already within the radius 0x201E90 gives (xmm0) and 80 units of height; 0 when the list of failed routes (0x98AB10, AI_PointList_CountMatch) holds this start and goal; else Path_Route's result from a copy of the actor's path (+0x3C0), and a failed search that took more than 0.4 ms is put in the list (AI_PointList_Add) and the sentient's goal node cleared (Sentient_SetGoalNode)
void Sentient_RouteToGoalNodeCached(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 0020D160 push ebp
    c.ebp = c.esp;  // 0020D161 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0020D163 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x434u;  // 0020D166 sub esp, 0x434
    Push(c, c.ebx);  // 0020D16C push ebx
    Push(c, c.esi);  // 0020D16D push esi
    c.ebx = c.eax;  // 0020D16E mov ebx, eax
    Push(c, c.edi);  // 0020D170 push edi
    c.eax = c.esp + 0x78u;  // 0020D171 lea eax, [esp+0x78]
    c.ecx = 0x20u;  // 0020D175 mov ecx, 0x20
    // 0020D17A lea ebx, [ebx] (filler)
loc_0020D180:
    W16(c.eax, uint16_t(0x0u));  // 0020D180 mov word ptr [eax], 0x00
    c.eax = c.eax + 0x1Cu;  // 0020D185 add eax, 0x1C
    c.ecx = c.ecx - 1u;  // 0020D188 dec ecx
    if (c.ecx != 0) goto loc_0020D180;  // 0020D189 jnz 0x0020D180
    c.edi = R32(c.ebp + 0x8u);  // 0020D18B mov edi, [ebp+0x08]
    c.eax = R32(c.edi + 0x4u);  // 0020D18E mov eax, [edi+0x04]
    W32(c.esp + 0x3ECu, 0x0u);  // 0020D191 mov dword ptr [esp+0x3EC], 0x00
    SetLow16(c.eax, uint32_t(R16(c.eax + 0x58u)));  // 0020D19C mov ax, word ptr [eax+0x58]
    if ((c.eax & 0xFFFF) == 0) goto loc_0020D24C;  // 0020D1A3 jz 0x0020D24C
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_0020D24C;  // 0020D1AD jz 0x0020D24C
    c.edx = R32(0x95F4F4u);  // 0020D1B3 mov edx, [0x0095F4F4]
    c.ecx = 0u;  // 0020D1B9 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 0020D1BB mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 0020D1BE shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 0020D1C2 dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 0020D1C3 movzx ecx, cx
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);  // 0020D1C6 mov ecx, [edx+ecx*4+0x08]
    if (c.ecx == 0) goto loc_0020D24C;  // 0020D1CC jz 0x0020D24C
    c.edx = R32(c.ecx + 0x10u);  // 0020D1CE mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 0020D1D1 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 0020D1D6 shl eax, 0x07
    c.eax = c.eax + c.edx;  // 0020D1D9 add eax, edx
    ua = c.eax;
    W32(c.esp + 0x3Cu, c.eax);  // 0020D1DB mov [esp+0x3C], eax
    if (ua == 0) goto loc_0020D24C;  // 0020D1DF jz 0x0020D24C
    Push(c, 0x0u);  // 0020D1E1 push 0x00
    CallAt(c, 0x00201E90, 0x0020D1E8);  // 0020D1E3 call 0x00201E90
    c.eax = R32(c.edi);  // 0020D1E8 mov eax, [edi]
    LoadSS(c, 2, R32(c.ebx + 0x4u));  // 0020D1EA movss xmm2, dword ptr [ebx+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x144u);  // 0020D1EF subss xmm2, [eax+0x144]
    LoadSS(c, 1, R32(c.ebx));  // 0020D1F7 movss xmm1, dword ptr [ebx]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x140u);  // 0020D1FB subss xmm1, [eax+0x140]
    LoadSS(c, 3, R32(c.ebx + 0x8u));  // 0020D203 movss xmm3, dword ptr [ebx+0x08]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.eax + 0x148u);  // 0020D208 subss xmm3, [eax+0x148]
    c.ecx = c.eax + 0x140u;  // 0020D210 lea ecx, [eax+0x140]
    c.xmm[4] = c.xmm[2];  // 0020D216 movaps xmm4, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 0020D219 mulss xmm4, xmm2
    c.xmm[2] = c.xmm[1];  // 0020D21D movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0020D220 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 0020D224 movaps xmm1, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 0020D227 addss xmm4, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0020D22B mulss xmm1, xmm0
    fa = c.xmm[1].f[0]; fb = c.xmm[4].f[0];
    W32(c.esp + 0x1Cu, c.ecx);  // 0020D232 mov [esp+0x1C], ecx
    if (!(fa >= fb)) goto loc_0020D25A;  // 0020D236 jb 0x0020D25A
    LoadSS(c, 1, R32(0x83EB6Cu));  // 0020D238 movss xmm1, dword ptr [0x0083EB6C]
    c.xmm[0] = c.xmm[3];  // 0020D240 movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0020D243 mulss xmm0, xmm3
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_0020D25A;  // 0020D24A jb 0x0020D25A
loc_0020D24C:
    c.eax = 0x1u;  // 0020D24C mov eax, 0x01
    c.edi = Pop(c);  // 0020D251 pop edi
    c.esi = Pop(c);  // 0020D252 pop esi
    c.ebx = Pop(c);  // 0020D253 pop ebx
    c.esp = c.ebp;  // 0020D254 mov esp, ebp
    c.ebp = Pop(c);  // 0020D256 pop ebp
    return Ret(c, 0x4);  // 0020D257 ret 0x04
loc_0020D25A:
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x742u)))));  // 0020D25A movsx ecx, word ptr [edi+0x742]
    c.eax = c.edi + 0x3C0u;  // 0020D261 lea eax, [edi+0x3C0]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x1Cu));  // 0020D267 imul ecx, ecx, 0x1C
    c.edx = c.ecx;  // 0020D26A mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 0020D26C shr ecx, 0x02
    c.esi = c.eax;  // 0020D26F mov esi, eax
    c.edi = c.esp + 0x60u;  // 0020D271 lea edi, [esp+0x60]
    x86_rep_movs(c, kernel::g_base, 4);  // 0020D275 rep movsd
    c.ecx = c.edx;  // 0020D277 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 0020D279 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 0020D27C rep movsb
    c.esi = c.eax + 0x380u;  // 0020D27E lea esi, [eax+0x380]
    c.eax = R32(c.ebp + 0x8u);  // 0020D284 mov eax, [ebp+0x08]
    c.eax = R32(c.eax + 0x4u);  // 0020D287 mov eax, [eax+0x04]
    c.ecx = 0x17u;  // 0020D28A mov ecx, 0x17
    c.edi = c.esp + 0x3E0u;  // 0020D28F lea edi, [esp+0x3E0]
    x86_rep_movs(c, kernel::g_base, 4);  // 0020D296 rep movsd
    SetLow16(c.eax, uint32_t(R16(c.eax + 0x58u)));  // 0020D298 mov ax, word ptr [eax+0x58]
    if ((c.eax & 0xFFFF) != 0) {  // 0020D29F jz 0x0020D2A7
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_0020D2AB;  // 0020D2A5 jnz 0x0020D2AB
    }
    c.esi = 0u;  // 0020D2A7 xor esi, esi
    goto loc_0020D2D9;  // 0020D2A9 jmp 0x0020D2D9
loc_0020D2AB:
    c.edx = R32(0x95F4F4u);  // 0020D2AB mov edx, [0x0095F4F4]
    c.ecx = 0u;  // 0020D2B1 xor ecx, ecx
    SetLow16(c.ecx, (c.eax & 0xFFFF));  // 0020D2B3 mov cx, ax
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);  // 0020D2B6 shr cx, 0x09
    c.ecx = c.ecx - 1u;  // 0020D2BA dec ecx
    c.ecx = (c.ecx & 0xFFFF);  // 0020D2BB movzx ecx, cx
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);  // 0020D2BE mov ecx, [edx+ecx*4+0x08]
    if (c.ecx == 0) {  // 0020D2C4 jnz 0x0020D2CA
        c.esi = 0u;  // 0020D2C6 xor esi, esi
        goto loc_0020D2D9;  // 0020D2C8 jmp 0x0020D2D9
    }
    c.edx = R32(c.ecx + 0x10u);  // 0020D2CA mov edx, [ecx+0x10]
    c.eax = c.eax & 0x1FFu;  // 0020D2CD and eax, 0x1FF
    c.eax = c.eax << 7u;  // 0020D2D2 shl eax, 0x07
    c.eax = c.eax + c.edx;  // 0020D2D5 add eax, edx
    c.esi = c.eax;  // 0020D2D7 mov esi, eax
loc_0020D2D9:
    c.eax = R32(c.esp + 0x1Cu);  // 0020D2D9 mov eax, [esp+0x1C]
    c.ecx = R32(c.eax);  // 0020D2DD mov ecx, [eax]
    LoadSS(c, 1, R32(c.ebx + 0x8u));  // 0020D2DF movss xmm1, dword ptr [ebx+0x08]
    LoadSS(c, 0, R32(c.ebx));  // 0020D2E4 movss xmm0, dword ptr [ebx]
    W32(c.esp + 0x40u, c.ecx);  // 0020D2E8 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 0020D2EC mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 0020D2EF mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x8u);  // 0020D2F3 mov ecx, [eax+0x08]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0020D2F6 movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.ebx + 0x4u));  // 0020D2FC movss xmm1, dword ptr [ebx+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 0020D301 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0xCu);  // 0020D305 mov edx, [eax+0x0C]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0020D308 movss [esp+0x2C], xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0020D30E movss [esp+0x24], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0020D314 movss [esp+0x20], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0020D31A movaps xmm0, [esp+0x20]
    c.eax = c.esp + 0x40u;  // 0020D31F lea eax, [esp+0x40]
    W32(c.esp + 0x4Cu, c.edx);  // 0020D323 mov [esp+0x4C], edx
    Push(c, c.eax);  // 0020D327 push eax
    c.edx = c.esp + 0x24u;  // 0020D328 lea edx, [esp+0x24]
    c.edi = 0x98AB10u;  // 0020D32C mov edi, 0x98AB10
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0020D331 movaps [esp+0x24], xmm0
    CallAt(c, 0x001FE670, 0x0020D33B);  // 0020D336 call 0x001FE670
    if (c.eax != 0) {  // 0020D33D jz 0x0020D34A
        c.eax = 0u;  // 0020D33F xor eax, eax
        c.edi = Pop(c);  // 0020D341 pop edi
        c.esi = Pop(c);  // 0020D342 pop esi
        c.ebx = Pop(c);  // 0020D343 pop ebx
        c.esp = c.ebp;  // 0020D344 mov esp, ebp
        c.ebp = Pop(c);  // 0020D346 pop ebp
        return Ret(c, 0x4);  // 0020D347 ret 0x04
    }
    { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 0020D34A rdtsc
    W32(c.esp + 0x18u, c.eax);  // 0020D34C mov [esp+0x18], eax
    W32(c.esp + 0x58u, c.edx);  // 0020D350 mov [esp+0x58], edx
    c.edx = R32(c.ebp + 0x8u);  // 0020D354 mov edx, [ebp+0x08]
    c.eax = R32(c.edx + 0x4u);  // 0020D357 mov eax, [edx+0x04]
    Push(c, 0x1u);  // 0020D35A push 0x01
    c.ecx = c.esp + 0x44u;  // 0020D35C lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0020D360 push ecx
    c.ecx = R32(c.eax + 0x4u);  // 0020D361 mov ecx, [eax+0x04]
    Push(c, c.esi);  // 0020D364 push esi
    Push(c, c.ecx);  // 0020D365 push ecx
    c.edx = c.esp + 0x70u;  // 0020D366 lea edx, [esp+0x70]
    Push(c, c.edx);  // 0020D36A push edx
    c.eax = c.ebx;  // 0020D36B mov eax, ebx
    CallAt(c, 0x0020C820, 0x0020D372);  // 0020D36D call 0x0020C820
    ua = c.eax;
    W32(c.esp + 0x3Cu, c.eax);  // 0020D374 mov [esp+0x3C], eax
    if (ua == 0) {  // 0020D378 jnz 0x0020D426
        { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 0020D37E rdtsc
        W32(c.esp + 0x5Cu, c.eax);  // 0020D380 mov [esp+0x5C], eax
        W32(c.esp + 0x1Cu, c.edx);  // 0020D384 mov [esp+0x1C], edx
        c.eax = R32(c.esp + 0x1Cu);  // 0020D388 mov eax, [esp+0x1C]
        c.esi = R32(c.esp + 0x18u);  // 0020D38C mov esi, [esp+0x18]
        c.edi = R32(c.esp + 0x5Cu);  // 0020D390 mov edi, [esp+0x5C]
        c.edx = R32(c.esp + 0x58u);  // 0020D394 mov edx, [esp+0x58]
        c.ecx = 0u;  // 0020D398 xor ecx, ecx
        c.eax = 0u;  // 0020D39A xor eax, eax
        c.ecx = c.ecx | c.edi;  // 0020D39C or ecx, edi
        c.eax = c.eax | c.esi;  // 0020D39E or eax, esi
        c.ecx = c.ecx - c.eax;  // 0020D3A0 sub ecx, eax
        ua = c.ecx;
        W32(c.esp + 0x18u, c.ecx);  // 0020D3A4 mov [esp+0x18], ecx
        { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0020D3A8 fild [esp+0x18]
        if (int32_t(ua) < 0) {  // 0020D3AC jnl 0x0020D3B4
            { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0020D3AE fadd [0x0083EB2C]
        }
        { uint32_t ea = (uint32_t)(0x83ED64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0020D3B4 fmul [0x0083ED64]
        x87_push(c, double(F(0x83EC44u)));  // 0020D3BA fld [0x0083EC44]
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0020D3C0 fxch st1
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0020D3C2 fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0020D3C4 fstp st0
        if (da > db) {  // 0020D3C6 jbe 0x0020D40B
            LoadSS(c, 1, R32(c.ebx + 0x8u));  // 0020D3C8 movss xmm1, dword ptr [ebx+0x08]
            LoadSS(c, 0, R32(c.ebx));  // 0020D3CD movss xmm0, dword ptr [ebx]
            W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0020D3D1 movss [esp+0x28], xmm1
            LoadSS(c, 1, R32(c.ebx + 0x4u));  // 0020D3D7 movss xmm1, dword ptr [ebx+0x04]
            W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0020D3DC movss [esp+0x2C], xmm0
            W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0020D3E2 movss [esp+0x24], xmm1
            W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0020D3E8 movss [esp+0x20], xmm0
            { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0020D3EE movaps xmm0, [esp+0x20]
            c.ecx = c.esp + 0x40u;  // 0020D3F3 lea ecx, [esp+0x40]
            Push(c, c.ecx);  // 0020D3F7 push ecx
            c.edi = c.esp + 0x24u;  // 0020D3F8 lea edi, [esp+0x24]
            c.esi = 0x98AB10u;  // 0020D3FC mov esi, 0x98AB10
            { uint32_t ea = (uint32_t)(c.esp + 0x24u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0020D401 movaps [esp+0x24], xmm0
            CallAt(c, 0x001FE4F0, 0x0020D40B);  // 0020D406 call 0x001FE4F0
        }
        c.eax = R32(c.ebp + 0x8u);  // 0020D40B mov eax, [ebp+0x08]
        c.ebx = R32(c.eax + 0x4u);  // 0020D40E mov ebx, [eax+0x04]
        W16(c.esp + 0x18u, uint16_t(0x0u));  // 0020D411 mov word ptr [esp+0x18], 0x00
        c.edx = R32(c.esp + 0x18u);  // 0020D418 mov edx, [esp+0x18]
        Push(c, c.edx);  // 0020D41C push edx
        CallAt(c, 0x00200A00, 0x0020D422);  // 0020D41D call 0x00200A00
        c.eax = R32(c.esp + 0x3Cu);  // 0020D422 mov eax, [esp+0x3C]
    }
    c.edi = Pop(c);  // 0020D426 pop edi
    c.esi = Pop(c);  // 0020D427 pop esi
    c.ebx = Pop(c);  // 0020D428 pop ebx
    c.esp = c.ebp;  // 0020D429 mov esp, ebp
    c.ebp = Pop(c);  // 0020D42B pop ebp
    return Ret(c, 0x4);  // 0020D42C ret 0x04
}
}  // namespace
}  // namespace decomp

DECOMP_FUNC(0020D160) { decomp::Sentient_RouteToGoalNodeCached(ctx); }
