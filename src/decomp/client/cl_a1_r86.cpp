// client / cl, agent 1 round 86: the client's frame, the loading screen's icon, pump and progress, and the "two years"
// card, most of them following the time stamp counter, drafted by tools/decomp/draft.py and reviewed line by line against the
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
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// SCR_UpdateLoadingIcon (002960A0): (stack: a byte, draw the frames too) the loading icon's frame (0x95F604, 0 to 7) moved on by the time since the last call (time stamp at 0x98B6D8, taken on the first call: bit 0 of 0x98B6E0), one frame for each 0.15 s gathered in 0x98AD40; then the icon drawn (SCR_DrawLoadingIcon) twice, or, with the byte set, once within a frame of its own (nglBeginFrame, the clear, nglEndFrame)
void SCR_UpdateLoadingIcon(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    bool borrow = false;
    SetLow8(c.eax, uint32_t(R8(0x98B6E0u)));  // 002960A0 mov al, byte ptr [0x0098B6E0]
    c.esp = c.esp - 0x8u;  // 002960A5 sub esp, 0x08
    ua = (c.eax & 0xFF); ub = 0x1u;
    Push(c, c.ebx);  // 002960AA push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x10u)));  // 002960AB mov bl, byte ptr [esp+0x10]
    Push(c, c.esi);  // 002960AF push esi
    Push(c, c.edi);  // 002960B0 push edi
    if ((ua & ub) == 0) {  // 002960B1 jnz 0x002960D6
        W32(0x98B6E0u, R32(0x98B6E0u) | 0x1u);  // 002960B3 or dword ptr [0x0098B6E0], 0x01
        { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 002960BA rdtsc
        W32(c.esp + 0xCu, c.eax);  // 002960BC mov [esp+0x0C], eax
        W32(c.esp + 0x18u, c.edx);  // 002960C0 mov [esp+0x18], edx
        c.eax = R32(c.esp + 0xCu);  // 002960C4 mov eax, [esp+0x0C]
        c.esi = R32(c.esp + 0x18u);  // 002960C8 mov esi, [esp+0x18]
        c.edi = 0u;  // 002960CC xor edi, edi
        c.ecx = 0u;  // 002960CE xor ecx, ecx
        c.edi = c.edi | c.eax;  // 002960D0 or edi, eax
        c.esi = c.esi | c.ecx;  // 002960D2 or esi, ecx
        goto loc_002960E2;  // 002960D4 jmp 0x002960E2
    }
    c.esi = R32(0x98B6DCu);  // 002960D6 mov esi, [0x0098B6DC]
    c.edi = R32(0x98B6D8u);  // 002960DC mov edi, [0x0098B6D8]
loc_002960E2:
    Push(c, c.ebp);  // 002960E2 push ebp
    { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 002960E3 rdtsc
    W32(c.esp + 0x10u, c.eax);  // 002960E5 mov [esp+0x10], eax
    W32(c.esp + 0x1Cu, c.edx);  // 002960E9 mov [esp+0x1C], edx
    c.eax = R32(c.esp + 0x10u);  // 002960ED mov eax, [esp+0x10]
    c.edx = R32(c.esp + 0x1Cu);  // 002960F1 mov edx, [esp+0x1C]
    c.ebp = 0u;  // 002960F5 xor ebp, ebp
    c.ecx = 0u;  // 002960F7 xor ecx, ecx
    c.ecx = c.ecx | c.eax;  // 002960F9 or ecx, eax
    c.edx = c.edx | c.ebp;  // 002960FB or edx, ebp
    c.ebp = c.ecx;  // 002960FD mov ebp, ecx
    borrow = c.ebp < c.edi;  // the subtraction carry, taken by the sbb
    c.ebp = c.ebp - c.edi;  // 002960FF sub ebp, edi
    c.eax = c.edx;  // 00296101 mov eax, edx
    c.eax = c.eax - c.esi - (borrow ? 1u : 0u);  // 00296103 sbb eax, esi
    c.esi = c.eax;  // 00296105 mov esi, eax
    c.eax = c.eax & 0x7FFFFFFFu;  // 00296107 and eax, 0x7FFFFFFF
    W32(c.esp + 0x10u, c.ebp);  // 0029610C mov [esp+0x10], ebp
    W32(c.esp + 0x14u, c.eax);  // 00296110 mov [esp+0x14], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int64_t)kernel::G<uint64_t>(ea)); }  // 00296114 fild [esp+0x10]
    c.esi = c.esi & 0x80000000u;  // 00296118 and esi, 0x80000000
    W32(c.esp + 0x14u, c.esi);  // 0029611E mov [esp+0x14], esi
    W32(c.esp + 0x10u, 0x0u);  // 00296122 mov dword ptr [esp+0x10], 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int64_t)kernel::G<uint64_t>(ea)); }  // 0029612A fild [esp+0x10]
    c.eax = 0u;  // 0029612E xor eax, eax
    c.ebp = Pop(c);  // 00296130 pop ebp
    { ST(c, 0) = -ST(c, 0); }  // 00296131 fchs
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00296133 faddp st1, st0
    FstpF(c, c.esp + 0x18u);  // 00296135 fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x18u)));  // 00296139 fld [esp+0x18]
    { uint32_t ea = (uint32_t)(0x83ED30u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0029613D fdiv [0x0083ED30]
    { uint32_t ea = (uint32_t)(0x83EB4Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00296143 fmul [0x0083EB4C]
    { uint32_t ea = (uint32_t)(0x98AD40u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00296149 fadd [0x0098AD40]
    FstpF(c, 0x98AD40u);  // 0029614F fstp [0x0098AD40]
    x87_push(c, double(F(0x83ED2Cu)));  // 00296155 fld [0x0083ED2C]
    x87_push(c, double(F(0x98AD40u)));  // 0029615B fld [0x0098AD40]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00296161 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00296163 fstp st0
    if (!(da >= db)) goto loc_00296189;  // 00296165 jb 0x00296189
    LoadSS(c, 1, R32(0x83ED2Cu));  // 00296167 movss xmm1, dword ptr [0x0083ED2C]
    LoadSS(c, 0, R32(0x98AD40u));  // 0029616F movss xmm0, dword ptr [0x0098AD40]
loc_00296177:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00296177 subss xmm0, xmm1
    c.eax = c.eax + 1u;  // 0029617B inc eax
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) goto loc_00296177;  // 0029617F jnb 0x00296177
    W32(0x98AD40u, c.xmm[0].u[0]);  // 00296181 movss [0x0098AD40], xmm0
loc_00296189:
    c.esi = R32(0x95F604u);  // 00296189 mov esi, [0x0095F604]
    c.esi = c.esi + c.eax;  // 0029618F add esi, eax
    c.esi = c.esi & 0x7u;  // 00296191 and esi, 0x07
    ua = (c.ebx & 0xFF);
    W32(0x95F604u, c.esi);  // 00296196 mov [0x0095F604], esi
    W32(0x98B6D8u, c.ecx);  // 0029619C mov [0x0098B6D8], ecx
    W32(0x98B6DCu, c.edx);  // 002961A2 mov [0x0098B6DC], edx
    if (ua != 0) {  // 002961A8 jz 0x002961AF
        CallAt(c, 0x00064660, 0x002961AF);  // 002961AA call 0x00064660
    }
    ua = (c.ebx & 0xFF);
    c.eax = 0x2u;  // 002961B1 mov eax, 0x02
    if (ua != 0) {  // 002961B6 jz 0x002961BD
        c.eax = 0x1u;  // 002961B8 mov eax, 0x01
    }
    if (int32_t(c.eax) <= 0) goto loc_002961F1;  // 002961BF jle 0x002961F1
    c.esi = c.eax;  // 002961C1 mov esi, eax
loc_002961C3:
    if ((c.ebx & 0xFF) != 0) {  // 002961C5 jz 0x002961E0
        CallAt(c, 0x00064690, 0x002961CC);  // 002961C7 call 0x00064690
        Push(c, 0xF3u);  // 002961CC push 0xF3
        CallAt(c, 0x0005E430, 0x002961D6);  // 002961D1 call 0x0005E430
        Push(c, 0x0u);  // 002961D6 push 0x00
        CallAt(c, 0x0005E490, 0x002961DD);  // 002961D8 call 0x0005E490
        c.esp = c.esp + 0x8u;  // 002961DD add esp, 0x08
    }
    CallAt(c, 0x00292E60, 0x002961E5);  // 002961E0 call 0x00292E60
    if ((c.ebx & 0xFF) != 0) {  // 002961E7 jz 0x002961EE
        CallAt(c, 0x00064EC0, 0x002961EE);  // 002961E9 call 0x00064EC0
    }
    c.esi = c.esi - 1u;  // 002961EE dec esi
    if (c.esi != 0) goto loc_002961C3;  // 002961EF jnz 0x002961C3
loc_002961F1:
    c.edi = Pop(c);  // 002961F1 pop edi
    c.esi = Pop(c);  // 002961F2 pop esi
    c.ebx = Pop(c);  // 002961F3 pop ebx
    c.esp = c.esp + 0x8u;  // 002961F4 add esp, 0x08
    return Ret(c);  // 002961F7 ret
}

// SCR_UpdateLoadingIcon_2 (00298170): (bl: draw the frames too) as SCR_UpdateLoadingIcon with a clock of its own (0x98BA58, 0x98BA60, 0x98AD3C) and the loading text (SCR_DrawLoadingText) drawn before the icon
void SCR_UpdateLoadingIcon_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    bool borrow = false;
    SetLow8(c.eax, uint32_t(R8(0x98BA60u)));  // 00298170 mov al, byte ptr [0x0098BA60]
    c.esp = c.esp - 0xCu;  // 00298175 sub esp, 0x0C
    ua = (c.eax & 0xFF); ub = 0x1u;
    Push(c, c.esi);  // 0029817A push esi
    Push(c, c.edi);  // 0029817B push edi
    if ((ua & ub) == 0) {  // 0029817C jnz 0x002981A1
        W32(0x98BA60u, R32(0x98BA60u) | 0x1u);  // 0029817E or dword ptr [0x0098BA60], 0x01
        { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 00298185 rdtsc
        W32(c.esp + 0xCu, c.eax);  // 00298187 mov [esp+0x0C], eax
        W32(c.esp + 0x8u, c.edx);  // 0029818B mov [esp+0x08], edx
        c.eax = R32(c.esp + 0xCu);  // 0029818F mov eax, [esp+0x0C]
        c.esi = R32(c.esp + 0x8u);  // 00298193 mov esi, [esp+0x08]
        c.edi = 0u;  // 00298197 xor edi, edi
        c.ecx = 0u;  // 00298199 xor ecx, ecx
        c.edi = c.edi | c.eax;  // 0029819B or edi, eax
        c.esi = c.esi | c.ecx;  // 0029819D or esi, ecx
        goto loc_002981AD;  // 0029819F jmp 0x002981AD
    }
    c.esi = R32(0x98BA5Cu);  // 002981A1 mov esi, [0x0098BA5C]
    c.edi = R32(0x98BA58u);  // 002981A7 mov edi, [0x0098BA58]
loc_002981AD:
    Push(c, c.ebp);  // 002981AD push ebp
    { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 002981AE rdtsc
    W32(c.esp + 0xCu, c.eax);  // 002981B0 mov [esp+0x0C], eax
    W32(c.esp + 0x10u, c.edx);  // 002981B4 mov [esp+0x10], edx
    c.edx = R32(c.esp + 0x10u);  // 002981B8 mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0xCu);  // 002981BC mov eax, [esp+0x0C]
    c.ebp = 0u;  // 002981C0 xor ebp, ebp
    c.ecx = 0u;  // 002981C2 xor ecx, ecx
    c.ecx = c.ecx | c.eax;  // 002981C4 or ecx, eax
    c.edx = c.edx | c.ebp;  // 002981C6 or edx, ebp
    c.ebp = c.ecx;  // 002981C8 mov ebp, ecx
    borrow = c.ebp < c.edi;  // the subtraction carry, taken by the sbb
    c.ebp = c.ebp - c.edi;  // 002981CA sub ebp, edi
    c.eax = c.edx;  // 002981CC mov eax, edx
    c.eax = c.eax - c.esi - (borrow ? 1u : 0u);  // 002981CE sbb eax, esi
    c.esi = c.eax;  // 002981D0 mov esi, eax
    c.eax = c.eax & 0x7FFFFFFFu;  // 002981D2 and eax, 0x7FFFFFFF
    W32(c.esp + 0x10u, c.ebp);  // 002981D7 mov [esp+0x10], ebp
    W32(c.esp + 0x14u, c.eax);  // 002981DB mov [esp+0x14], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int64_t)kernel::G<uint64_t>(ea)); }  // 002981DF fild [esp+0x10]
    c.esi = c.esi & 0x80000000u;  // 002981E3 and esi, 0x80000000
    W32(c.esp + 0x10u, 0x0u);  // 002981E9 mov dword ptr [esp+0x10], 0x00
    W32(c.esp + 0x14u, c.esi);  // 002981F1 mov [esp+0x14], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int64_t)kernel::G<uint64_t>(ea)); }  // 002981F5 fild [esp+0x10]
    c.eax = 0u;  // 002981F9 xor eax, eax
    c.ebp = Pop(c);  // 002981FB pop ebp
    { ST(c, 0) = -ST(c, 0); }  // 002981FC fchs
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002981FE faddp st1, st0
    FstpF(c, c.esp + 0xCu);  // 00298200 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00298204 fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x83ED30u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00298208 fdiv [0x0083ED30]
    { uint32_t ea = (uint32_t)(0x83EB4Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0029820E fmul [0x0083EB4C]
    { uint32_t ea = (uint32_t)(0x98AD3Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00298214 fadd [0x0098AD3C]
    FstpF(c, 0x98AD3Cu);  // 0029821A fstp [0x0098AD3C]
    x87_push(c, double(F(0x83ED2Cu)));  // 00298220 fld [0x0083ED2C]
    x87_push(c, double(F(0x98AD3Cu)));  // 00298226 fld [0x0098AD3C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0029822C fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0029822E fstp st0
    if (!(da >= db)) goto loc_00298254;  // 00298230 jb 0x00298254
    LoadSS(c, 1, R32(0x83ED2Cu));  // 00298232 movss xmm1, dword ptr [0x0083ED2C]
    LoadSS(c, 0, R32(0x98AD3Cu));  // 0029823A movss xmm0, dword ptr [0x0098AD3C]
loc_00298242:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00298242 subss xmm0, xmm1
    c.eax = c.eax + 1u;  // 00298246 inc eax
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) goto loc_00298242;  // 0029824A jnb 0x00298242
    W32(0x98AD3Cu, c.xmm[0].u[0]);  // 0029824C movss [0x0098AD3C], xmm0
loc_00298254:
    c.esi = R32(0x95F604u);  // 00298254 mov esi, [0x0095F604]
    c.esi = c.esi + c.eax;  // 0029825A add esi, eax
    c.esi = c.esi & 0x7u;  // 0029825C and esi, 0x07
    ua = (c.ebx & 0xFF);
    W32(0x95F604u, c.esi);  // 00298261 mov [0x0095F604], esi
    W32(0x98BA58u, c.ecx);  // 00298267 mov [0x0098BA58], ecx
    W32(0x98BA5Cu, c.edx);  // 0029826D mov [0x0098BA5C], edx
    if (ua != 0) {  // 00298273 jz 0x0029827A
        CallAt(c, 0x00064660, 0x0029827A);  // 00298275 call 0x00064660
    }
    ua = (c.ebx & 0xFF);
    c.eax = 0x2u;  // 0029827C mov eax, 0x02
    if (ua != 0) {  // 00298281 jz 0x00298288
        c.eax = 0x1u;  // 00298283 mov eax, 0x01
    }
    if (int32_t(c.eax) <= 0) goto loc_002982C3;  // 0029828A jle 0x002982C3
    c.esi = c.eax;  // 0029828C mov esi, eax
    // 0029828E mov edi, edi (filler)
loc_00298290:
    if ((c.ebx & 0xFF) != 0) {  // 00298292 jz 0x002982AD
        CallAt(c, 0x00064690, 0x00298299);  // 00298294 call 0x00064690
        Push(c, 0xF3u);  // 00298299 push 0xF3
        CallAt(c, 0x0005E430, 0x002982A3);  // 0029829E call 0x0005E430
        Push(c, 0x0u);  // 002982A3 push 0x00
        CallAt(c, 0x0005E490, 0x002982AA);  // 002982A5 call 0x0005E490
        c.esp = c.esp + 0x8u;  // 002982AA add esp, 0x08
    }
    CallAt(c, 0x00296200, 0x002982B2);  // 002982AD call 0x00296200
    CallAt(c, 0x00292E60, 0x002982B7);  // 002982B2 call 0x00292E60
    if ((c.ebx & 0xFF) != 0) {  // 002982B9 jz 0x002982C0
        CallAt(c, 0x00064EC0, 0x002982C0);  // 002982BB call 0x00064EC0
    }
    c.esi = c.esi - 1u;  // 002982C0 dec esi
    if (c.esi != 0) goto loc_00298290;  // 002982C1 jnz 0x00298290
loc_002982C3:
    c.edi = Pop(c);  // 002982C3 pop edi
    c.esi = Pop(c);  // 002982C4 pop esi
    c.esp = c.esp + 0xCu;  // 002982C5 add esp, 0x0C
    return Ret(c);  // 002982C8 ret
}

// CL_Frame (002F2630): (eax the frame's ms) the client's frame, with cl_running (0x947704) set: with no reload just done (0x92BDF8, cleared), a disconnected client without a server (sv_running 0x93FCF0) has its sounds stopped, once (0x92BDF4 bit 1), and g_reloading set to 0; a movie capture (cl_avidemo 0x9284E0, connected or cl_forceavidemo 0x929BF4) runs its screenshot command and makes the frame time 1000 / fps times timescale, at least 1; the time added to the real time (0x92BE98) and kept as the frame's (0x92BE9C); connected and not paused, the commands and the packet made (CL_CreateNewCommands, CL_WritePacket), an error without a valid snapshot (0x960160), the server time copied; the screen drawn (0x2F1E60), the file requests served, the sound updated (S_UpdateChannels, S_CheckWaveBankNotifies), the stream position set from the player's cell and the streams updated; the sound crossfade, effects, rumble and ambient emitters given the frame's seconds, 0 when paused (cl_paused 0x93FCD8); the entity list 0x97A8C0 compacted and the frame count 0x92BE8C raised
void CL_Frame(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002F2630 push ebp
    c.ebp = c.esp;  // 002F2631 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002F2633 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 002F2636 sub esp, 0x18
    Push(c, c.ebx);  // 002F2639 push ebx
    Push(c, c.esi);  // 002F263A push esi
    c.esi = c.eax;  // 002F263B mov esi, eax
    c.eax = R32(0x947704u);  // 002F263D mov eax, [0x00947704]
    c.ecx = R32(c.eax + 0x20u);  // 002F2642 mov ecx, [eax+0x20]
    if (c.ecx == 0) goto loc_002F2884;  // 002F2647 jz 0x002F2884
    c.eax = R32(0x92BDF8u);  // 002F264D mov eax, [0x0092BDF8]
    if (c.eax != 0) {  // 002F2654 jz 0x002F2662
        W32(0x92BDF8u, 0x0u);  // 002F2656 mov dword ptr [0x0092BDF8], 0x00
        goto loc_002F26AF;  // 002F2660 jmp 0x002F26AF
    }
    c.eax = R32(0x92BDF0u);  // 002F2662 mov eax, [0x0092BDF0]
    if (c.eax != 0) goto loc_002F26AF;  // 002F2669 jnz 0x002F26AF
    if ((uint32_t(R8(0x92BDF4u)) & 0x2u) != 0) goto loc_002F26AF;  // 002F2672 jnz 0x002F26AF
    c.ecx = R32(0x93FCF0u);  // 002F2674 mov ecx, [0x0093FCF0]
    c.eax = R32(c.ecx + 0x20u);  // 002F267A mov eax, [ecx+0x20]
    if (c.eax != 0) goto loc_002F26AF;  // 002F267F jnz 0x002F26AF
    c.ebx = R32(0x95F4C4u);  // 002F2681 mov ebx, [0x0095F4C4]
    CallAt(c, 0x002C8D60, 0x002F268C);  // 002F2687 call 0x002C8D60
    W32(0x92BDF4u, 0x2u);  // 002F268C mov dword ptr [0x0092BDF4], 0x02
    CallAt(c, 0x000C53B0, 0x002F269B);  // 002F2696 call 0x000C53B0
    Push(c, 0x1u);  // 002F269B push 0x01
    Push(c, 0x82E098u);  // 002F269D push 0x82E098
    Push(c, 0x82C89Cu);  // 002F26A2 push 0x82C89C
    CallAt(c, 0x0029C030, 0x002F26AC);  // 002F26A7 call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002F26AC add esp, 0x0C
loc_002F26AF:
    c.edx = R32(0x9284E0u);  // 002F26AF mov edx, [0x009284E0]
    c.eax = R32(c.edx + 0x20u);  // 002F26B5 mov eax, [edx+0x20]
    if (c.eax == 0) goto loc_002F271E;  // 002F26BA jz 0x002F271E
    if (c.esi == 0) goto loc_002F271E;  // 002F26BE jz 0x002F271E
    if (R32(0x92BDF0u) != 0x2u) {  // 002F26C7 jz 0x002F26D6
        c.ecx = R32(0x929BF4u);  // 002F26C9 mov ecx, [0x00929BF4]
        c.edx = R32(c.ecx + 0x20u);  // 002F26CF mov edx, [ecx+0x20]
        if (c.edx == 0) goto loc_002F26E9;  // 002F26D4 jz 0x002F26E9
    }
    ua = c.eax;
    c.ebx = 0x834494u;  // 002F26D8 mov ebx, 0x834494
    if (int32_t(ua) <= 0) {  // 002F26DD jnle 0x002F26E4
        c.ebx = 0x83447Cu;  // 002F26DF mov ebx, 0x83447C
    }
    CallAt(c, 0x002C6140, 0x002F26E9);  // 002F26E4 call 0x002C6140
loc_002F26E9:
    c.edx = R32(0x9284E0u);  // 002F26E9 mov edx, [0x009284E0]
    c.eax = R32(c.edx + 0x20u);  // 002F26EF mov eax, [edx+0x20]
    LoadSS(c, 1, R32(0x83EB9Cu));  // 002F26F2 movss xmm1, dword ptr [0x0083EB9C]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002F26FA cdq
    c.eax = c.eax ^ c.edx;  // 002F26FB xor eax, edx
    c.eax = c.eax - c.edx;  // 002F26FD sub eax, edx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002F26FF cvtsi2ss xmm0, eax
    c.eax = R32(0x93FCE4u);  // 002F2703 mov eax, [0x0093FCE4]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002F2708 divss xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x1Cu));  // 002F270C mulss xmm1, [eax+0x1C]
    c.esi = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 002F2711 cvttss2si esi, xmm1
    if (c.esi != 0) goto loc_002F271E;  // 002F2717 jnz 0x002F271E
    c.esi = 0x1u;  // 002F2719 mov esi, 0x01
loc_002F271E:
    c.edx = R32(0x92BE98u);  // 002F271E mov edx, [0x0092BE98]
    c.ecx = R32(0x92BE90u);  // 002F2724 mov ecx, [0x0092BE90]
    c.eax = R32(0x92BDF0u);  // 002F272A mov eax, [0x0092BDF0]
    c.edx = c.edx + c.ecx;  // 002F272F add edx, ecx
    ua = c.eax; ub = 0x2u;
    W32(0x92BE9Cu, c.esi);  // 002F2734 mov [0x0092BE9C], esi
    W32(0x92BE98u, c.edx);  // 002F273A mov [0x0092BE98], edx
    if (ua != ub) goto loc_002F27A4;  // 002F2740 jnz 0x002F27A4
    c.edx = R32(0x93FCF0u);  // 002F2742 mov edx, [0x0093FCF0]
    c.eax = R32(c.edx + 0x20u);  // 002F2748 mov eax, [edx+0x20]
    if (c.eax != 0) {  // 002F274D jz 0x002F275A
        c.eax = R32(0x93FCD8u);  // 002F274F mov eax, [0x0093FCD8]
        if (R32(c.eax + 0x20u) == 0x1u) goto loc_002F277D;  // 002F2758 jz 0x002F277D
    }
    CallAt(c, 0x002CD450, 0x002F275F);  // 002F275A call 0x002CD450
    c.eax = R32(0x92BDF0u);  // 002F275F mov eax, [0x0092BDF0]
    if (c.eax == 0x3u) goto loc_002F2778;  // 002F2767 jz 0x002F2778
    if (c.eax == 0x4u) goto loc_002F2778;  // 002F276C jz 0x002F2778
    CallAt(c, 0x002B37E0, 0x002F2773);  // 002F276E call 0x002B37E0
    c.eax = R32(0x92BDF0u);  // 002F2773 mov eax, [0x0092BDF0]
loc_002F2778:
    if (c.eax != 0x2u) goto loc_002F27A4;  // 002F277B jnz 0x002F27A4
loc_002F277D:
    c.eax = R32(0x960160u);  // 002F277D mov eax, [0x00960160]
    if (c.eax == 0) {  // 002F2784 jnz 0x002F2795
        Push(c, 0x8351DCu);  // 002F2786 push 0x8351DC
        Push(c, 0x1u);  // 002F278B push 0x01
        CallAt(c, 0x002938F0, 0x002F2792);  // 002F278D call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002F2792 add esp, 0x08
    }
    c.eax = R32(0x92F094u);  // 002F2795 mov eax, [0x0092F094]
    W32(0x9606B0u, c.eax);  // 002F279A mov [0x009606B0], eax
    W32(0x9606B4u, c.eax);  // 002F279F mov [0x009606B4], eax
loc_002F27A4:
    CallAt(c, 0x002F1E60, 0x002F27A9);  // 002F27A4 call 0x002F1E60
    c.edx = R32(0x93FCD8u);  // 002F27A9 mov edx, [0x0093FCD8]
    c.ebx = R32(c.edx + 0x20u);  // 002F27AF mov ebx, [edx+0x20]
    c.ecx = 0u;  // 002F27B2 xor ecx, ecx
    SetLow8(c.ecx, (c.ebx != 0) ? 1u : 0u);  // 002F27B6 setnz cl
    c.ecx = c.ecx - 1u;  // 002F27B9 dec ecx
    c.ecx = c.ecx & c.esi;  // 002F27BA and ecx, esi
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002F27BC cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 002F27C0 mulss xmm0, [0x0083EB4C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002F27C8 movss [esp+0x0C], xmm0
    CallAt(c, 0x000CA690, 0x002F27D3);  // 002F27CE call 0x000CA690
    c.eax = R32(0x95F4C4u);  // 002F27D3 mov eax, [0x0095F4C4]
    Push(c, c.eax);  // 002F27D8 push eax
    CallAt(c, 0x002C8C20, 0x002F27DE);  // 002F27D9 call 0x002C8C20
    c.ecx = R32(0x95F4C0u);  // 002F27DE mov ecx, [0x0095F4C0]
    Push(c, c.ecx);  // 002F27E4 push ecx
    CallAt(c, 0x002C8F60, 0x002F27EA);  // 002F27E5 call 0x002C8F60
    c.eax = R32(0x95E608u);  // 002F27EA mov eax, [0x0095E608]
    if (c.eax != 0) {  // 002F27F1 jz 0x002F2837
        c.edx = R32(0x95F534u);  // 002F27F3 mov edx, [0x0095F534]
        c.eax = R32(c.edx + 0x4u);  // 002F27F9 mov eax, [edx+0x04]
        c.eax = c.eax + 0x140u;  // 002F27FC add eax, 0x140
        c.ecx = R32(c.eax);  // 002F2801 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 002F2803 mov edx, [eax+0x04]
        W32(c.esp + 0x10u, c.ecx);  // 002F2806 mov [esp+0x10], ecx
        c.ecx = R32(c.eax + 0x8u);  // 002F280A mov ecx, [eax+0x08]
        W32(c.esp + 0x14u, c.edx);  // 002F280D mov [esp+0x14], edx
        c.edx = R32(c.eax + 0xCu);  // 002F2811 mov edx, [eax+0x0C]
        c.eax = c.esp + 0x10u;  // 002F2814 lea eax, [esp+0x10]
        W32(c.esp + 0x1Cu, c.edx);  // 002F2818 mov [esp+0x1C], edx
        Push(c, 0x0u);  // 002F281C push 0x00
        Push(c, c.eax);  // 002F281E push eax
        c.edx = c.eax;  // 002F281F mov edx, eax
        W32(c.esp + 0x20u, c.ecx);  // 002F2821 mov [esp+0x20], ecx
        CallAt(c, 0x0023CC80, 0x002F282A);  // 002F2825 call 0x0023CC80
        c.ecx = R32(0x95F640u);  // 002F282A mov ecx, [0x0095F640]
        Push(c, c.eax);  // 002F2830 push eax
        Push(c, c.ecx);  // 002F2831 push ecx
        CallAt(c, 0x002914F0, 0x002F2837);  // 002F2832 call 0x002914F0
    }
    c.eax = R32(0x95F638u);  // 002F2837 mov eax, [0x0095F638]
    CallAt(c, 0x00292C20, 0x002F2841);  // 002F283C call 0x00292C20
    c.esi = R32(c.esp + 0xCu);  // 002F2841 mov esi, [esp+0x0C]
    c.eax = R32(0x95F4CCu);  // 002F2845 mov eax, [0x0095F4CC]
    Push(c, c.esi);  // 002F284A push esi
    CallAt(c, 0x002C8830, 0x002F2850);  // 002F284B call 0x002C8830
    c.eax = R32(0x95F5B4u);  // 002F2850 mov eax, [0x0095F5B4]
    Push(c, c.esi);  // 002F2855 push esi
    CallAt(c, 0x002A5980, 0x002F285B);  // 002F2856 call 0x002A5980
    c.edx = R32(0x95F5C4u);  // 002F285B mov edx, [0x0095F5C4]
    Push(c, c.esi);  // 002F2861 push esi
    Push(c, c.edx);  // 002F2862 push edx
    CallAt(c, 0x00298810, 0x002F2868);  // 002F2863 call 0x00298810
    c.eax = R32(0x95F4F8u);  // 002F2868 mov eax, [0x0095F4F8]
    Push(c, c.esi);  // 002F286D push esi
    Push(c, c.eax);  // 002F286E push eax
    CallAt(c, 0x002EA4F0, 0x002F2874);  // 002F286F call 0x002EA4F0
    c.eax = 0x97A8C0u;  // 002F2874 mov eax, 0x97A8C0
    CallAt(c, 0x0024B140, 0x002F287E);  // 002F2879 call 0x0024B140
    W32(0x92BE8Cu, R32(0x92BE8Cu) + 1u);  // 002F287E inc [0x0092BE8C]
loc_002F2884:
    c.esi = Pop(c);  // 002F2884 pop esi
    c.ebx = Pop(c);  // 002F2885 pop ebx
    c.esp = c.ebp;  // 002F2886 mov esp, ebp
    c.ebp = Pop(c);  // 002F2888 pop ebp
    return Ret(c);  // 002F2889 ret
}

// SCR_DrawLoadingScreen (0032EAC0): Ghidra's name; the INGAME_TWO_YEARS card between missions: a black 640 x 480 quad and a text object of the string centred at y 230, drawn in frames of its own until five seconds have passed by the time stamp counter, the text's alpha (method +0x88) rising over the first two seconds, full to the third and falling to the fifth
void SCR_DrawLoadingScreen(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x7Cu;  // 0032EAC0 sub esp, 0x7C
    Push(c, c.esi);  // 0032EAC3 push esi
    c.eax = c.esp + 0x1Cu;  // 0032EAC4 lea eax, [esp+0x1C]
    Push(c, c.edi);  // 0032EAC8 push edi
    Push(c, c.eax);  // 0032EAC9 push eax
    CallAt(c, 0x0005DDB0, 0x0032EACF);  // 0032EACA call 0x0005DDB0
    Push(c, 0x43F00000u);  // 0032EACF push 0x43F00000
    Push(c, 0x44200000u);  // 0032EAD4 push 0x44200000
    Push(c, 0x0u);  // 0032EAD9 push 0x00
    c.ecx = c.esp + 0x30u;  // 0032EADB lea ecx, [esp+0x30]
    Push(c, 0x0u);  // 0032EADF push 0x00
    Push(c, c.ecx);  // 0032EAE1 push ecx
    CallAt(c, 0x0005DED0, 0x0032EAE7);  // 0032EAE2 call 0x0005DED0
    c.edx = c.esp + 0x38u;  // 0032EAE7 lea edx, [esp+0x38]
    Push(c, 0xFF000000u);  // 0032EAEB push 0xFF000000
    Push(c, c.edx);  // 0032EAF0 push edx
    CallAt(c, 0x0005DEB0, 0x0032EAF6);  // 0032EAF1 call 0x0005DEB0
    c.eax = c.esp + 0x40u;  // 0032EAF6 lea eax, [esp+0x40]
    Push(c, 0x43960000u);  // 0032EAFA push 0x43960000
    Push(c, c.eax);  // 0032EAFF push eax
    CallAt(c, 0x0005DF20, 0x0032EB05);  // 0032EB00 call 0x0005DF20
    c.esi = R32(0x95F5D8u);  // 0032EB05 mov esi, [0x0095F5D8]
    c.edi = 0x82D018u;  // 0032EB0B mov edi, 0x82D018
    c.esp = c.esp + 0x28u;  // 0032EB10 add esp, 0x28
    c.eax = c.edi;  // 0032EB13 mov eax, edi
    CallAt(c, 0x00024440, 0x0032EB1A);  // 0032EB15 call 0x00024440
    Push(c, c.eax);  // 0032EB1A push eax
    c.eax = c.esi;  // 0032EB1B mov eax, esi
    CallAt(c, 0x002984F0, 0x0032EB22);  // 0032EB1D call 0x002984F0
    if (c.eax == 0) goto loc_0032EB32;  // 0032EB24 jz 0x0032EB32
    c.edi = R32(c.eax + 0x8u);  // 0032EB26 mov edi, [eax+0x08]
    if (c.edi != 0) goto loc_0032EB32;  // 0032EB2B jnz 0x0032EB32
    c.edi = 0x8379B4u;  // 0032EB2D mov edi, 0x8379B4
loc_0032EB32:
    Push(c, 0x60u);  // 0032EB32 push 0x60
    CallAt(c, 0x00042C10, 0x0032EB39);  // 0032EB34 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0032EB39 add esp, 0x04
    if (c.eax != 0) {  // 0032EB3E jz 0x0032EB78
        W8(c.esp + 0x8u, uint8_t(0xB2u));  // 0032EB40 mov byte ptr [esp+0x08], 0xB2
        W8(c.esp + 0x9u, uint8_t(0xCFu));  // 0032EB45 mov byte ptr [esp+0x09], 0xCF
        W8(c.esp + 0xAu, uint8_t(0xD2u));  // 0032EB4A mov byte ptr [esp+0x0A], 0xD2
        W8(c.esp + 0xBu, uint8_t(0xFFu));  // 0032EB4F mov byte ptr [esp+0x0B], 0xFF
        c.ecx = R32(c.esp + 0x8u);  // 0032EB54 mov ecx, [esp+0x08]
        Push(c, c.ecx);  // 0032EB58 push ecx
        Push(c, 0x0u);  // 0032EB59 push 0x00
        Push(c, 0x10u);  // 0032EB5B push 0x10
        Push(c, 0x3FD9999Au);  // 0032EB5D push 0x3FD9999A
        Push(c, 0x7u);  // 0032EB62 push 0x07
        Push(c, 0x0u);  // 0032EB64 push 0x00
        Push(c, 0x0u);  // 0032EB66 push 0x00
        Push(c, 0x0u);  // 0032EB68 push 0x00
        Push(c, c.edi);  // 0032EB6A push edi
        Push(c, 0x3u);  // 0032EB6B push 0x03
        c.esi = c.eax;  // 0032EB6D mov esi, eax
        CallAt(c, 0x00315B10, 0x0032EB74);  // 0032EB6F call 0x00315B10
        c.esi = c.eax;  // 0032EB74 mov esi, eax
        goto loc_0032EB7A;  // 0032EB76 jmp 0x0032EB7A
    }
    c.esi = 0u;  // 0032EB78 xor esi, esi
loc_0032EB7A:
    c.edx = R32(c.esi);  // 0032EB7A mov edx, [esi]
    c.ecx = c.esi;  // 0032EB7C mov ecx, esi
    CallAt(c, R32(c.edx + 0xD0u), 0x0032EB84);  // 0032EB7E call [edx+0xD0]
    CallAt(c, 0x001F0BF4, 0x0032EB89);  // 0032EB84 call 0x001F0BF4
    c.edx = R32(c.esi);  // 0032EB89 mov edx, [esi]
    c.ecx = 0x280u;  // 0032EB8B mov ecx, 0x280
    c.ecx = c.ecx - c.eax;  // 0032EB90 sub ecx, eax
    W32(c.esp + 0xCu, c.ecx);  // 0032EB92 mov [esp+0x0C], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0032EB96 fild [esp+0x0C]
    Push(c, 0x43660000u);  // 0032EB9A push 0x43660000
    Push(c, c.ecx);  // 0032EB9F push ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0032EBA0 fstp [esp+0x20]
    c.ecx = c.esi;  // 0032EBA4 mov ecx, esi
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, kernel::G<double>(ea)); }  // 0032EBA6 fld [esp+0x20]
    { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 0032EBAA fmul [0x0083ECB0]
    FstpF(c, c.esp + 0x14u);  // 0032EBB0 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 0032EBB4 fld [esp+0x14]
    FstpF(c, c.esp);  // 0032EBB8 fstp [esp]
    CallAt(c, R32(c.edx + 0x7Cu), 0x0032EBBE);  // 0032EBBB call [edx+0x7C]
    c.edx = R32(c.esi);  // 0032EBBE mov edx, [esi]
    Push(c, 0x0u);  // 0032EBC0 push 0x00
    c.ecx = c.esi;  // 0032EBC2 mov ecx, esi
    CallAt(c, R32(c.edx + 0x88u), 0x0032EBCA);  // 0032EBC4 call [edx+0x88]
    { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 0032EBCA rdtsc
    W32(c.esp + 0x8u, c.eax);  // 0032EBCC mov [esp+0x08], eax
    W32(c.esp + 0xCu, c.edx);  // 0032EBD0 mov [esp+0x0C], edx
    c.eax = R32(c.esp + 0xCu);  // 0032EBD4 mov eax, [esp+0x0C]
    c.eax = R32(c.esp + 0x8u);  // 0032EBD8 mov eax, [esp+0x08]
    c.xmm[0] = X86Xmm{};  // 0032EBDC xorps xmm0, xmm0
    c.edi = 0u;  // 0032EBDF xor edi, edi
    c.edi = c.edi | c.eax;  // 0032EBE1 or edi, eax
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0032EBE3 movss [esp+0x08], xmm0
loc_0032EBE9:
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0032EBE9 movss [esp+0x0C], xmm0
loc_0032EBF0:
    c.eax = R32(c.esp + 0xCu);  // 0032EBF0 mov eax, [esp+0x0C]
    c.edx = R32(c.esi);  // 0032EBF4 mov edx, [esi]
    Push(c, c.eax);  // 0032EBF6 push eax
    c.ecx = c.esi;  // 0032EBF7 mov ecx, esi
    CallAt(c, R32(c.edx + 0x88u), 0x0032EBFF);  // 0032EBF9 call [edx+0x88]
    CallAt(c, 0x00064690, 0x0032EC04);  // 0032EBFF call 0x00064690
    Push(c, 0x0u);  // 0032EC04 push 0x00
    CallAt(c, 0x00062FC0, 0x0032EC0B);  // 0032EC06 call 0x00062FC0
    Push(c, 0xF3u);  // 0032EC0B push 0xF3
    CallAt(c, 0x0005E430, 0x0032EC15);  // 0032EC10 call 0x0005E430
    Push(c, 0x0u);  // 0032EC15 push 0x00
    CallAt(c, 0x0005E490, 0x0032EC1C);  // 0032EC17 call 0x0005E490
    c.ecx = c.esp + 0x2Cu;  // 0032EC1C lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0032EC20 push ecx
    CallAt(c, 0x0005E270, 0x0032EC26);  // 0032EC21 call 0x0005E270
    CallAt(c, 0x0005E730, 0x0032EC2B);  // 0032EC26 call 0x0005E730
    Push(c, 0x0u);  // 0032EC2B push 0x00
    CallAt(c, 0x00062FC0, 0x0032EC32);  // 0032EC2D call 0x00062FC0
    Push(c, 0x0u);  // 0032EC32 push 0x00
    CallAt(c, 0x0005E430, 0x0032EC39);  // 0032EC34 call 0x0005E430
    c.edx = R32(c.esi);  // 0032EC39 mov edx, [esi]
    c.esp = c.esp + 0x18u;  // 0032EC3B add esp, 0x18
    c.ecx = c.esi;  // 0032EC3E mov ecx, esi
    CallAt(c, R32(c.edx + 0x3Cu), 0x0032EC43);  // 0032EC40 call [edx+0x3C]
    CallAt(c, 0x0005E730, 0x0032EC48);  // 0032EC43 call 0x0005E730
    CallAt(c, 0x00064EC0, 0x0032EC4D);  // 0032EC48 call 0x00064EC0
    CallAt(c, 0x000CA690, 0x0032EC52);  // 0032EC4D call 0x000CA690
    { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 0032EC52 rdtsc
    W32(c.esp + 0x14u, c.eax);  // 0032EC54 mov [esp+0x14], eax
    W32(c.esp + 0x10u, c.edx);  // 0032EC58 mov [esp+0x10], edx
    c.edx = R32(c.esp + 0x14u);  // 0032EC5C mov edx, [esp+0x14]
    c.eax = 0u;  // 0032EC60 xor eax, eax
    c.eax = c.eax | c.edx;  // 0032EC62 or eax, edx
    c.edx = c.eax;  // 0032EC64 mov edx, eax
    c.edx = c.edx - c.edi;  // 0032EC66 sub edx, edi
    W32(c.esp + 0x18u, c.edx);  // 0032EC68 mov [esp+0x18], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0032EC6C fild [esp+0x18]
    c.ecx = R32(c.esp + 0x10u);  // 0032EC70 mov ecx, [esp+0x10]
    c.edi = c.eax;  // 0032EC74 mov edi, eax
    FstpF(c, c.esp + 0x18u);  // 0032EC76 fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x18u)));  // 0032EC7A fld [esp+0x18]
    { uint32_t ea = (uint32_t)(0x83ED30u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0032EC7E fdiv [0x0083ED30]
    FstpF(c, c.esp + 0x18u);  // 0032EC84 fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x18u)));  // 0032EC88 fld [esp+0x18]
    { uint32_t ea = (uint32_t)(0x83EF88u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 0032EC8C fmul [0x0083EF88]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0032EC92 fadd [esp+0x08]
    FstpF(c, c.esp + 0x8u);  // 0032EC96 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 0032EC9A fld [esp+0x08]
    x87_push(c, double(F(0x83EBA8u)));  // 0032EC9E fld [0x0083EBA8]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0032ECA4 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0032ECA6 fstp st0
    if (da > db) {  // 0032ECA8 jbe 0x0032ECBD
        x87_push(c, double(F(c.esp + 0x8u)));  // 0032ECAA fld [esp+0x08]
        { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 0032ECAE fmul [0x0083ECB0]
        FstpF(c, c.esp + 0xCu);  // 0032ECB4 fstp [esp+0x0C]
        goto loc_0032EBF0;  // 0032ECB8 jmp 0x0032EBF0
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0032ECBD movss xmm0, dword ptr [esp+0x08]
    LoadSS(c, 1, R32(0x83EC9Cu));  // 0032ECC3 movss xmm1, dword ptr [0x0083EC9C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0032ECCE jbe 0x0032ECDD
        LoadSS(c, 0, R32(0x83EB20u));  // 0032ECD0 movss xmm0, dword ptr [0x0083EB20]
        goto loc_0032EBE9;  // 0032ECD8 jmp 0x0032EBE9
    }
    LoadSS(c, 1, R32(0x83ECE8u));  // 0032ECDD movss xmm1, dword ptr [0x0083ECE8]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0032ECE8 jbe 0x0032ED09
        x87_push(c, double(F(c.esp + 0x8u)));  // 0032ECEA fld [esp+0x08]
        { uint32_t ea = (uint32_t)(0x83EC9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0032ECEE fsub [0x0083EC9C]
        { uint32_t ea = (uint32_t)(0x83ECB0u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 0032ECF4 fmul [0x0083ECB0]
        { uint32_t ea = (uint32_t)(0x83EB10u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 0032ECFA fsubr [0x0083EB10]
        FstpF(c, c.esp + 0xCu);  // 0032ED00 fstp [esp+0x0C]
        goto loc_0032EBF0;  // 0032ED04 jmp 0x0032EBF0
    }
    c.edi = Pop(c);  // 0032ED09 pop edi
    c.esi = Pop(c);  // 0032ED0A pop esi
    c.esp = c.esp + 0x7Cu;  // 0032ED0B add esp, 0x7C
    return Ret(c);  // 0032ED0E ret
}

// SCR_LoadingPump (00331FB0): while a loading movie plays (0x95F454, unless 0x95F916): the ms since the last call (time stamp at 0x95F468) added to the movie's clock (0x95F45C) and the movie moved on by them times 1.015 (SCR_UpdateLoadingSubtitle), then the file requests served (0xCA690)
void SCR_LoadingPump(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x95F916u)));  // 00331FB0 mov al, byte ptr [0x0095F916]
    c.esp = c.esp - 0x8u;  // 00331FB5 sub esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0033202B;  // 00331FBA jnz 0x0033202B
    c.eax = R32(0x95F454u);  // 00331FBC mov eax, [0x0095F454]
    if (c.eax == 0) goto loc_0033202B;  // 00331FC3 jz 0x0033202B
    { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 00331FC5 rdtsc
    W32(c.esp + 0x4u, c.eax);  // 00331FC7 mov [esp+0x04], eax
    W32(c.esp, c.edx);  // 00331FCB mov [esp], edx
    c.edx = R32(c.esp + 0x4u);  // 00331FCE mov edx, [esp+0x04]
    c.ecx = R32(c.esp);  // 00331FD2 mov ecx, [esp]
    c.ecx = R32(0x95F468u);  // 00331FD5 mov ecx, [0x0095F468]
    LoadSS(c, 1, R32(0x95F45Cu));  // 00331FDB movss xmm1, dword ptr [0x0095F45C]
    c.eax = 0u;  // 00331FE3 xor eax, eax
    c.eax = c.eax | c.edx;  // 00331FE5 or eax, edx
    c.edx = c.eax;  // 00331FE7 mov edx, eax
    c.edx = c.edx - c.ecx;  // 00331FE9 sub edx, ecx
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00331FEB cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED64u));  // 00331FEF mulss xmm0, [0x0083ED64]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00331FF7 movss [esp+0x04], xmm0
    x87_push(c, double(F(c.esp + 0x4u)));  // 00331FFD fld [esp+0x04]
    { uint32_t ea = (uint32_t)(0x83EFE8u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 00332001 fmul [0x0083EFE8]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00332007 addss xmm1, xmm0
    W32(0x95F468u, c.eax);  // 0033200B mov [0x0095F468], eax
    W32(0x95F45Cu, c.xmm[1].u[0]);  // 00332010 movss [0x0095F45C], xmm1
    CallAt(c, 0x001F0BF4, 0x0033201D);  // 00332018 call 0x001F0BF4
    Push(c, c.eax);  // 0033201D push eax
    CallAt(c, 0x00331F70, 0x00332023);  // 0033201E call 0x00331F70
    c.esp = c.esp + 0xCu;  // 00332023 add esp, 0x0C
    return Jump(c, 0x000CA690);  // 00332026 jmp 0x000CA690
loc_0033202B:
    c.esp = c.esp + 0x8u;  // 0033202B add esp, 0x08
    return Ret(c);  // 0033202E ret
}

// LoadingScreen_SetProgress (0033AC80): (stack the progress, ret 4) the loading screen of the mission (0x8DCE48) told the progress: up to 0 the training one (SCR_UpdateLoadingDots, esi), 1 to 5 Africa's (LoadAfricaMenu_SetProgress), 6 to 8 Sicily's (LoadSicilyMenu_SetProgress), later the third campaign's (LoadingMenu_SetProgress), each reached by a jump with the screen from the manager 0x95F8FC's list in eax
void LoadingScreen_SetProgress(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x8DCE48u);  // 0033AC80 mov eax, [0x008DCE48]
    if (int32_t(c.eax) <= 0) {  // 0033AC87 jnle 0x0033AC9E
        c.eax = R32(0x95F8FCu);  // 0033AC89 mov eax, [0x0095F8FC]
        c.ecx = R32(c.eax + 0x4u);  // 0033AC8E mov ecx, [eax+0x04]
        Push(c, c.esi);  // 0033AC91 push esi
        c.esi = R32(c.ecx + 0x14u);  // 0033AC92 mov esi, [ecx+0x14]
        CallAt(c, 0x0033AC10, 0x0033AC9A);  // 0033AC95 call 0x0033AC10
        c.esi = Pop(c);  // 0033AC9A pop esi
        return Ret(c, 0x4);  // 0033AC9B ret 0x04
    }
    if (int32_t(c.eax) <= int32_t(0x5u)) {  // 0033ACA1 jnle 0x0033ACB3
        c.eax = R32(0x95F8FCu);  // 0033ACA3 mov eax, [0x0095F8FC]
        c.ecx = R32(c.eax + 0x4u);  // 0033ACA8 mov ecx, [eax+0x04]
        c.eax = R32(c.ecx + 0xCu);  // 0033ACAB mov eax, [ecx+0x0C]
        return Jump(c, 0x003134E0);  // 0033ACAE jmp 0x003134E0
    }
    ua = c.eax; ub = 0x8u;
    c.eax = R32(0x95F8FCu);  // 0033ACB6 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0033ACBB mov ecx, [eax+0x04]
    if (int32_t(ua) <= int32_t(ub)) {  // 0033ACBE jnle 0x0033ACC8
        c.eax = R32(c.ecx + 0x10u);  // 0033ACC0 mov eax, [ecx+0x10]
        return Jump(c, 0x00313240);  // 0033ACC3 jmp 0x00313240
    }
    c.eax = R32(c.ecx + 0x8u);  // 0033ACC8 mov eax, [ecx+0x08]
    return Jump(c, 0x00313790);  // 0033ACCB jmp 0x00313790
}
}  // namespace
}  // namespace decomp

DECOMP_FUNC(002960A0) { decomp::SCR_UpdateLoadingIcon(ctx); }
DECOMP_FUNC(00298170) { decomp::SCR_UpdateLoadingIcon_2(ctx); }
DECOMP_FUNC(002F2630) { decomp::CL_Frame(ctx); }
DECOMP_FUNC(0032EAC0) { decomp::SCR_DrawLoadingScreen(ctx); }
DECOMP_FUNC(00331FB0) { decomp::SCR_LoadingPump(ctx); }
DECOMP_FUNC(0033AC80) { decomp::LoadingScreen_SetProgress(ctx); }
