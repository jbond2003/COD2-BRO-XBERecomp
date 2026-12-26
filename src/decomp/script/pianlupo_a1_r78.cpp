// script / PIANLUPO mission section, agent 1 round 78: pianlupo level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_piano_lupo_WaitTill_606E10 (00606E10): the texts active, done; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x922B20, 0x9222B4, 0x9222BC; an SEH frame
void BroLvl_piano_lupo_WaitTill_606E10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00606E10 push 0xFFFFFFFF
    Push(c, 0x3534B0u);  // 00606E12 push 0x3534B0
    c.eax = R32(c.fs_base);  // 00606E17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00606E1D push eax
    W32(c.fs_base, c.esp);  // 00606E1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00606E25 sub esp, 0x20
    Push(c, c.esi);  // 00606E28 push esi
    Push(c, 0x83AECCu);  // 00606E29 push 0x83AECC
    c.ecx = c.esp + 0x8u;  // 00606E2E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00606E37);  // 00606E32 call 0x0011EB50
    c.eax = R32(0x921F18u);  // 00606E37 mov eax, [0x00921F18]
    Push(c, c.eax);  // 00606E3C push eax
    c.ecx = c.esp + 0x1Cu;  // 00606E3D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00606E41 push ecx
    W32(c.esp + 0x34u, 0x0u);  // 00606E42 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x922B20u), 0x00606E50);  // 00606E4A call [0x00922B20]
    c.edx = R32(c.eax);  // 00606E50 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00606E52 mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 00606E55 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 00606E59 mov edx, [eax+0x08]
    c.eax = c.esp + 0x14u;  // 00606E5C lea eax, [esp+0x14]
    Push(c, c.eax);  // 00606E60 push eax
    W32(c.esp + 0x1Cu, c.ecx);  // 00606E61 mov [esp+0x1C], ecx
    Push(c, 0xAE32C24Bu);  // 00606E65 push 0xAE32C24B
    c.ecx = c.esp + 0x14u;  // 00606E6A lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00606E6E push ecx
    Push(c, 0x1u);  // 00606E6F push 0x01
    W32(c.esp + 0x2Cu, c.edx);  // 00606E71 mov [esp+0x2C], edx
    CallAt(c, R32(0x9222B4u), 0x00606E7B);  // 00606E75 call [0x009222B4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00606E7B or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x18u;  // 00606E7E add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00606E81 lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.esi);  // 00606E85 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00606E8E);  // 00606E89 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00606E8E mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00606E95 jz 0x00606E9C
        c.ecx = c.eax + 0x4u;  // 00606E97 lea ecx, [eax+0x04]
        goto loc_00606E9E;  // 00606E9A jmp 0x00606E9E
    }
    c.ecx = 0u;  // 00606E9C xor ecx, ecx
loc_00606E9E:
    c.edx = R32(c.ecx);  // 00606E9E mov edx, [ecx]
    c.eax = 0xFC720CDEu;  // 00606EA0 mov eax, 0xFC720CDE
    Push(c, c.eax);  // 00606EA5 push eax
    Push(c, c.ecx);  // 00606EA6 push ecx
    c.eax = c.esp;  // 00606EA7 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00606EA9 mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 00606EAD mov [eax], edx
    CallAt(c, 0x0011E570, 0x00606EB4);  // 00606EAF call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00606EB4 add esp, 0x08
    Push(c, 0x83AE34u);  // 00606EB7 push 0x83AE34
    c.ecx = c.esp + 0x8u;  // 00606EBC lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00606EC5);  // 00606EC0 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 00606EC5 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00606EC9 push eax
    Push(c, 0x1u);  // 00606ECA push 0x01
    W32(c.esp + 0x34u, 0x1u);  // 00606ECC mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9222BCu), 0x00606EDA);  // 00606ED4 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00606EDA add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00606EDD lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.esi);  // 00606EE1 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00606EEA);  // 00606EE5 call 0x0011D640
    Push(c, 0x83AECCu);  // 00606EEA push 0x83AECC
    c.ecx = c.esp + 0x8u;  // 00606EEF lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00606EF8);  // 00606EF3 call 0x0011EB50
    c.ecx = R32(0x921F18u);  // 00606EF8 mov ecx, [0x00921F18]
    Push(c, c.ecx);  // 00606EFE push ecx
    c.edx = c.esp + 0x1Cu;  // 00606EFF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00606F03 push edx
    W32(c.esp + 0x34u, 0x2u);  // 00606F04 mov dword ptr [esp+0x34], 0x02
    CallAt(c, R32(0x922B20u), 0x00606F12);  // 00606F0C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00606F12 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00606F14 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00606F17 mov eax, [eax+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 00606F1A mov [esp+0x14], ecx
    c.ecx = c.esp + 0x14u;  // 00606F1E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00606F22 push ecx
    W32(c.esp + 0x1Cu, c.edx);  // 00606F23 mov [esp+0x1C], edx
    Push(c, 0xAE32C24Au);  // 00606F27 push 0xAE32C24A
    c.edx = c.esp + 0x14u;  // 00606F2C lea edx, [esp+0x14]
    Push(c, c.edx);  // 00606F30 push edx
    Push(c, 0x1u);  // 00606F31 push 0x01
    W32(c.esp + 0x2Cu, c.eax);  // 00606F33 mov [esp+0x2C], eax
    CallAt(c, R32(0x9222B4u), 0x00606F3D);  // 00606F37 call [0x009222B4]
    c.esp = c.esp + 0x18u;  // 00606F3D add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00606F40 lea ecx, [esp+0x04]
    W32(c.esp + 0x2Cu, c.esi);  // 00606F44 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00606F4D);  // 00606F48 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00606F4D mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00606F54 jz 0x00606F5B
        c.ecx = c.eax + 0x4u;  // 00606F56 lea ecx, [eax+0x04]
        goto loc_00606F5D;  // 00606F59 jmp 0x00606F5D
    }
    c.ecx = 0u;  // 00606F5B xor ecx, ecx
loc_00606F5D:
    c.eax = 0xFC720CDEu;  // 00606F5D mov eax, 0xFC720CDE
    Push(c, c.eax);  // 00606F62 push eax
    Push(c, c.ecx);  // 00606F63 push ecx
    c.ecx = R32(c.ecx);  // 00606F64 mov ecx, [ecx]
    c.eax = c.esp;  // 00606F66 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00606F68 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00606F6C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00606F73);  // 00606F6E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00606F73 add esp, 0x08
    Push(c, 0x83AE34u);  // 00606F76 push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 00606F7B lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00606F84);  // 00606F7F call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 00606F84 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00606F88 push edx
    Push(c, 0x1u);  // 00606F89 push 0x01
    W32(c.esp + 0x34u, 0x3u);  // 00606F8B mov dword ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9222BCu), 0x00606F99);  // 00606F93 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00606F99 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00606F9C lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, c.esi);  // 00606FA0 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00606FA9);  // 00606FA4 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 00606FA9 mov ecx, [esp+0x24]
    W32(c.fs_base, c.ecx);  // 00606FAD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00606FB4 pop esi
    c.esp = c.esp + 0x2Cu;  // 00606FB5 add esp, 0x2C
    return Ret(c);  // 00606FB8 ret
}

// BroLvl_piano_lupo_WaitLoop_6081D0 (006081D0): calls Scr_Wait; the script interface's 0x9228A4, 0x922230, 0x922B20, 0x922444; a loop
void BroLvl_piano_lupo_WaitLoop_6081D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x20u;  // 006081D0 sub esp, 0x20
    c.eax = R32(0x921F04u);  // 006081D3 mov eax, [0x00921F04]
    c.edx = R32(c.eax + 0x83Cu);  // 006081D8 mov edx, [eax+0x83C]
    Push(c, c.ebx);  // 006081DE push ebx
    c.ebx = 0x1u;  // 006081DF mov ebx, 0x01
    c.edx = c.edx | c.ebx;  // 006081E4 or edx, ebx
    W32(c.eax + 0x83Cu, c.edx);  // 006081E6 mov [eax+0x83C], edx
    c.eax = R32(0x921F04u);  // 006081EC mov eax, [0x00921F04]
    ua = uint32_t(R8(c.eax + 0x83Cu)); ub = (c.ebx & 0xFF);
    LoadSS(c, 0, R32(0x922EACu));  // 006081F7 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 006081FF movss [esp+0x04], xmm0
    if ((ua & ub) == 0) goto loc_00608382;  // 00608205 jz 0x00608382
    Push(c, c.esi);  // 0060820B push esi
    c.esp = c.esp;  // 0060820C lea esp, [esp]
loc_00608210:
    c.eax = R32(c.eax + 0x990u);  // 00608210 mov eax, [eax+0x990]
    Push(c, c.eax);  // 00608216 push eax
    CallAt(c, R32(0x9228A4u), 0x0060821D);  // 00608217 call [0x009228A4]
    x87_push(c, double(F(0x83ECE8u)));  // 0060821D fld [0x0083ECE8]
    c.esp = c.esp + 0x4u;  // 00608223 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00608226 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00608228 fstp st0
    if (da > db) {  // 0060822A jbe 0x00608234
        c.xmm[0] = X86Xmm{};  // 0060822C xorps xmm0, xmm0
        goto loc_006082FE;  // 0060822F jmp 0x006082FE
    }
    c.eax = R32(0x921F04u);  // 00608234 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x990u);  // 00608239 mov eax, [eax+0x990]
    Push(c, c.eax);  // 0060823F push eax
    CallAt(c, R32(0x9228A4u), 0x00608246);  // 00608240 call [0x009228A4]
    x87_push(c, double(F(0x83ECE8u)));  // 00608246 fld [0x0083ECE8]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0060824C fxch st1
    c.esp = c.esp + 0x4u;  // 0060824E add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00608251 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00608253 fstp st0
    if (!(da >= db)) goto loc_00608283;  // 00608255 jb 0x00608283
    c.ecx = R32(0x921F04u);  // 00608257 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x990u);  // 0060825D mov eax, [ecx+0x990]
    Push(c, c.eax);  // 00608263 push eax
    CallAt(c, R32(0x9228A4u), 0x0060826A);  // 00608264 call [0x009228A4]
    x87_push(c, double(F(0x83EF10u)));  // 0060826A fld [0x0083EF10]
    c.esp = c.esp + 0x4u;  // 00608270 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00608273 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00608275 fstp st0
    if (!(da > db)) goto loc_00608283;  // 00608277 jbe 0x00608283
    LoadSS(c, 0, R32(0x7FCA5Cu));  // 00608279 movss xmm0, dword ptr [0x007FCA5C]
    goto loc_006082FE;  // 00608281 jmp 0x006082FE
loc_00608283:
    c.edx = R32(0x921F04u);  // 00608283 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x990u);  // 00608289 mov eax, [edx+0x990]
    Push(c, c.eax);  // 0060828F push eax
    CallAt(c, R32(0x9228A4u), 0x00608296);  // 00608290 call [0x009228A4]
    x87_push(c, double(F(0x83EF10u)));  // 00608296 fld [0x0083EF10]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0060829C fxch st1
    c.esp = c.esp + 0x4u;  // 0060829E add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006082A1 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006082A3 fstp st0
    if (!(da >= db)) goto loc_006082D2;  // 006082A5 jb 0x006082D2
    c.eax = R32(0x921F04u);  // 006082A7 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x990u);  // 006082AC mov eax, [eax+0x990]
    Push(c, c.eax);  // 006082B2 push eax
    CallAt(c, R32(0x9228A4u), 0x006082B9);  // 006082B3 call [0x009228A4]
    x87_push(c, double(F(0x80E3B0u)));  // 006082B9 fld [0x0080E3B0]
    c.esp = c.esp + 0x4u;  // 006082BF add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006082C2 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006082C4 fstp st0
    if (!(da > db)) goto loc_006082D2;  // 006082C6 jbe 0x006082D2
    LoadSS(c, 0, R32(0x83EBF8u));  // 006082C8 movss xmm0, dword ptr [0x0083EBF8]
    goto loc_006082FE;  // 006082D0 jmp 0x006082FE
loc_006082D2:
    c.ecx = R32(0x921F04u);  // 006082D2 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x990u);  // 006082D8 mov eax, [ecx+0x990]
    Push(c, c.eax);  // 006082DE push eax
    CallAt(c, R32(0x9228A4u), 0x006082E5);  // 006082DF call [0x009228A4]
    x87_push(c, double(F(0x80E3B0u)));  // 006082E5 fld [0x0080E3B0]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 006082EB fxch st1
    c.esp = c.esp + 0x4u;  // 006082ED add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006082F0 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006082F2 fstp st0
    if (!(da >= db)) goto loc_00608304;  // 006082F4 jb 0x00608304
    LoadSS(c, 0, R32(0x83ED2Cu));  // 006082F6 movss xmm0, dword ptr [0x0083ED2C]
loc_006082FE:
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 006082FE movss [esp+0x08], xmm0
loc_00608304:
    Push(c, 0x3F800000u);  // 00608304 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x0060830F);  // 00608309 call [0x00922230]
    c.edx = R32(0x921F04u);  // 0060830F mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x7F8u);  // 00608315 mov eax, [edx+0x7F8]
    { uint32_t ea = (uint32_t)(0x83EC44u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0060831B fmul [0x0083EC44]
    { uint32_t ea = (uint32_t)(0x83EDC8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00608321 fadd [0x0083EDC8]
    Push(c, c.eax);  // 00608327 push eax
    c.ecx = c.esp + 0x24u;  // 00608328 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0060832C push ecx
    FstpF(c, c.esp + 0x18u);  // 0060832D fstp [esp+0x18]
    CallAt(c, R32(0x922B20u), 0x00608337);  // 00608331 call [0x00922B20]
    c.edx = R32(c.eax);  // 00608337 mov edx, [eax]
    c.esi = R32(c.esp + 0x18u);  // 00608339 mov esi, [esp+0x18]
    W32(c.esp + 0x1Cu, c.edx);  // 0060833D mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00608341 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 00608344 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x8u);  // 00608348 mov edx, [eax+0x08]
    c.ecx = R32(c.esp + 0x14u);  // 0060834B mov ecx, [esp+0x14]
    Push(c, 0x47C35000u);  // 0060834F push 0x47C35000
    c.eax = c.esp + 0x20u;  // 00608354 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00608358 push eax
    Push(c, c.esi);  // 00608359 push esi
    Push(c, c.ecx);  // 0060835A push ecx
    W32(c.esp + 0x34u, c.edx);  // 0060835B mov [esp+0x34], edx
    CallAt(c, R32(0x922444u), 0x00608365);  // 0060835F call [0x00922444]
    Push(c, c.esi);  // 00608365 push esi
    CallAt(c, 0x0011E4F0, 0x0060836B);  // 00608366 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0060836B mov eax, [0x00921F04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x83Cu)));  // 00608370 mov cl, byte ptr [eax+0x83C]
    c.esp = c.esp + 0x20u;  // 00608376 add esp, 0x20
    if (((c.ebx & 0xFF) & (c.ecx & 0xFF)) != 0) goto loc_00608210;  // 0060837B jnz 0x00608210
    c.esi = Pop(c);  // 00608381 pop esi
loc_00608382:
    c.ebx = Pop(c);  // 00608382 pop ebx
    c.esp = c.esp + 0x20u;  // 00608383 add esp, 0x20
    return Ret(c);  // 00608386 ret
}

// BroLvl_piano_lupo_KubelwagenDeath_WaitTill_6086A0 (006086A0): the texts v_kubelwagen_d1, vehicle_explode, kubel_animroot, kubel_ex, piano_lupo_zone10, ev5_ruins_spawn_trig1, trigger; calls ScriptString_FromText, ScriptString_Release, ScriptString_Copy, Scr_WaitTill, Scr_WaitOnObject, ScrWait_NotifyName; the script interface's 0x922548, 0x9221DC, 0x922C44, 0x922A30, 0x922A34, 0x922494, 0x9221C4, 0x922540; an SEH frame
void BroLvl_piano_lupo_KubelwagenDeath_WaitTill_6086A0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006086A0 push 0xFFFFFFFF
    Push(c, 0x353688u);  // 006086A2 push 0x353688
    c.eax = R32(c.fs_base);  // 006086A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006086AD push eax
    W32(c.fs_base, c.esp);  // 006086AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006086B5 sub esp, 0x0C
    Push(c, c.ebx);  // 006086B8 push ebx
    Push(c, c.esi);  // 006086B9 push esi
    Push(c, c.edi);  // 006086BA push edi
    Push(c, 0x80E414u);  // 006086BB push 0x80E414
    c.ecx = c.esp + 0x10u;  // 006086C0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006086C9);  // 006086C4 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 006086C9 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x844u);  // 006086CE mov eax, [eax+0x844]
    c.esi = R32(c.esp + 0x28u);  // 006086D4 mov esi, [esp+0x28]
    Push(c, c.eax);  // 006086D8 push eax
    c.ecx = c.esp + 0x10u;  // 006086D9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006086DD push ecx
    Push(c, c.esi);  // 006086DE push esi
    W32(c.esp + 0x2Cu, 0x0u);  // 006086DF mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x922548u), 0x006086ED);  // 006086E7 call [0x00922548]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006086ED or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 006086F0 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 006086F3 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.ebx);  // 006086F7 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x00608700);  // 006086FB call 0x0011D640
    Push(c, 0x7F4E40u);  // 00608700 push 0x7F4E40
    c.ecx = c.esp + 0x10u;  // 00608705 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0060870E);  // 00608709 call 0x0011EB50
    Push(c, 0x0u);  // 0060870E push 0x00
    Push(c, 0x0u);  // 00608710 push 0x00
    Push(c, 0x0u);  // 00608712 push 0x00
    c.edx = c.esp + 0x18u;  // 00608714 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00608718 push edx
    Push(c, c.esi);  // 00608719 push esi
    W32(c.esp + 0x34u, 0x1u);  // 0060871A mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221DCu), 0x00608728);  // 00608722 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00608728 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0060872B lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.ebx);  // 0060872F mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x00608738);  // 00608733 call 0x0011D640
    Push(c, 0x80E404u);  // 00608738 push 0x80E404
    c.ecx = c.esp + 0x10u;  // 0060873D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00608746);  // 00608741 call 0x0011EB50
    Push(c, c.ecx);  // 00608746 push ecx
    c.eax = c.esp + 0x10u;  // 00608747 lea eax, [esp+0x10]
    c.ecx = c.esp;  // 0060874B mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0060874D mov [esp+0x18], esp
    Push(c, c.eax);  // 00608751 push eax
    W32(c.esp + 0x28u, 0x2u);  // 00608752 mov dword ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D5E0, 0x0060875F);  // 0060875A call 0x0011D5E0
    Push(c, c.esi);  // 0060875F push esi
    CallAt(c, R32(0x922C44u), 0x00608766);  // 00608760 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00608766 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00608769 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.ebx);  // 0060876D mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x00608776);  // 00608771 call 0x0011D640
    Push(c, 0x80E3F8u);  // 00608776 push 0x80E3F8
    c.ecx = c.esp + 0x10u;  // 0060877B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00608784);  // 0060877F call 0x0011EB50
    c.eax = R32(c.esp + 0xCu);  // 00608784 mov eax, [esp+0x0C]
    ua = c.eax;
    W32(c.esp + 0x20u, 0x3u);  // 0060878A mov dword ptr [esp+0x20], 0x03
    if (ua != 0) {  // 00608792 jz 0x00608799
        c.eax = c.eax + 0x6u;  // 00608794 add eax, 0x06
        goto loc_0060879B;  // 00608797 jmp 0x0060879B
    }
    c.eax = 0u;  // 00608799 xor eax, eax
loc_0060879B:
    Push(c, 0x1u);  // 0060879B push 0x01
    Push(c, 0x0u);  // 0060879D push 0x00
    Push(c, 0x0u);  // 0060879F push 0x00
    Push(c, 0xEE4DB804u);  // 006087A1 push 0xEE4DB804
    Push(c, c.eax);  // 006087A6 push eax
    CallAt(c, R32(0x922A30u), 0x006087AD);  // 006087A7 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 006087AD add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006087B0 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 006087B4 mov edi, eax
    W32(c.esp + 0x20u, c.ebx);  // 006087B6 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x006087BF);  // 006087BA call 0x0011D640
    c.eax = R32(0x921F04u);  // 006087BF mov eax, [0x00921F04]
    if (c.eax != 0) {  // 006087C6 jz 0x006087CD
        c.ecx = c.eax + 0x4u;  // 006087C8 lea ecx, [eax+0x04]
        goto loc_006087CF;  // 006087CB jmp 0x006087CF
    }
    c.ecx = 0u;  // 006087CD xor ecx, ecx
loc_006087CF:
    c.eax = 0xEE4DB804u;  // 006087CF mov eax, 0xEE4DB804
    Push(c, c.eax);  // 006087D4 push eax
    Push(c, c.ecx);  // 006087D5 push ecx
    c.ecx = R32(c.ecx);  // 006087D6 mov ecx, [ecx]
    c.eax = c.esp;  // 006087D8 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006087DA mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006087DE mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006087E5);  // 006087E0 call 0x0011E570
    Push(c, 0x0u);  // 006087E5 push 0x00
    Push(c, 0x46DC0F3Fu);  // 006087E7 push 0x46DC0F3F
    Push(c, c.edi);  // 006087EC push edi
    CallAt(c, R32(0x922A34u), 0x006087F3);  // 006087ED call [0x00922A34]
    c.esp = c.esp + 0x14u;  // 006087F3 add esp, 0x14
    Push(c, 0x80E3E4u);  // 006087F6 push 0x80E3E4
    c.ecx = c.esp + 0x10u;  // 006087FB lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00608804);  // 006087FF call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 00608804 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00608808 push edx
    W32(c.esp + 0x24u, 0x4u);  // 00608809 mov dword ptr [esp+0x24], 0x04
    CallAt(c, R32(0x922494u), 0x00608817);  // 00608811 call [0x00922494]
    Push(c, c.eax);  // 00608817 push eax
    CallAt(c, 0x0011E780, 0x0060881D);  // 00608818 call 0x0011E780
    c.esp = c.esp + 0x8u;  // 0060881D add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00608820 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.ebx);  // 00608824 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x0060882D);  // 00608828 call 0x0011D640
    Push(c, 0x80E3CCu);  // 0060882D push 0x80E3CC
    c.ecx = c.esp + 0x14u;  // 00608832 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060883B);  // 00608836 call 0x0011EB50
    Push(c, 0x83AA58u);  // 0060883B push 0x83AA58
    Push(c, c.ecx);  // 00608840 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00608841 mov [esp+0x1C], esp
    c.edi = c.esp;  // 00608845 mov edi, esp
    Push(c, 0x0u);  // 00608847 push 0x00
    Push(c, 0x0u);  // 00608849 push 0x00
    Push(c, 0x0u);  // 0060884B push 0x00
    c.eax = c.esp + 0x24u;  // 0060884D lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00608851 push 0xD786B4C
    Push(c, c.eax);  // 00608856 push eax
    W32(c.esp + 0x3Cu, 0x5u);  // 00608857 mov dword ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x9221C4u), 0x00608865);  // 0060885F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00608865 add esp, 0x14
    W32(c.edi, c.eax);  // 00608868 mov [edi], eax
    CallAt(c, 0x0011E750, 0x0060886F);  // 0060886A call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0060886F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00608872 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.ebx);  // 00608876 mov [esp+0x20], ebx
    CallAt(c, 0x0011D640, 0x0060887F);  // 0060887A call 0x0011D640
    Push(c, c.esi);  // 0060887F push esi
    CallAt(c, R32(0x922540u), 0x00608886);  // 00608880 call [0x00922540]
    c.ecx = R32(c.esp + 0x1Cu);  // 00608886 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0060888A add esp, 0x04
    c.edi = Pop(c);  // 0060888D pop edi
    c.esi = Pop(c);  // 0060888E pop esi
    W32(c.fs_base, c.ecx);  // 0060888F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00608896 pop ebx
    c.esp = c.esp + 0x18u;  // 00608897 add esp, 0x18
    return Ret(c);  // 0060889A ret
}

// BroLvl_piano_lupo_Wait_60B390 (0060B390): the texts script_model, p_misc_blkbarrel; calls ScriptString_FromText, ScriptString_Release, Mission_Call128430, Scr_Wait; the script interface's 0x922B20, 0x9222F0, 0x922548, 0x922234, 0x922238, 0x92222C, 0x922568; an SEH frame
void BroLvl_piano_lupo_Wait_60B390(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0060B390 push 0xFFFFFFFF
    Push(c, 0x3538BEu);  // 0060B392 push 0x3538BE
    c.eax = R32(c.fs_base);  // 0060B397 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060B39D push eax
    W32(c.fs_base, c.esp);  // 0060B39E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0060B3A5 sub esp, 0x34
    Push(c, c.ebx);  // 0060B3A8 push ebx
    Push(c, c.ebp);  // 0060B3A9 push ebp
    Push(c, c.esi);  // 0060B3AA push esi
    Push(c, c.edi);  // 0060B3AB push edi
    Push(c, 0x83AB98u);  // 0060B3AC push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0060B3B1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060B3BA);  // 0060B3B5 call 0x0011EB50
    c.edi = R32(c.esp + 0x54u);  // 0060B3BA mov edi, [esp+0x54]
    c.eax = c.esp + 0x20u;  // 0060B3BE lea eax, [esp+0x20]
    Push(c, c.edi);  // 0060B3C2 push edi
    Push(c, c.eax);  // 0060B3C3 push eax
    W32(c.esp + 0x54u, 0x0u);  // 0060B3C4 mov dword ptr [esp+0x54], 0x00
    CallAt(c, R32(0x922B20u), 0x0060B3D2);  // 0060B3CC call [0x00922B20]
    c.ecx = R32(c.eax);  // 0060B3D2 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 0060B3D4 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 0060B3D8 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 0060B3DB mov ecx, [0x00921F04]
    W32(c.esp + 0x38u, c.edx);  // 0060B3E1 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0060B3E5 mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.eax);  // 0060B3E8 mov [esp+0x3C], eax
    c.eax = R32(c.ecx + 0x844u);  // 0060B3EC mov eax, [ecx+0x844]
    Push(c, c.eax);  // 0060B3F2 push eax
    c.edx = c.esp + 0x38u;  // 0060B3F3 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0060B3F7 push edx
    c.eax = c.esp + 0x20u;  // 0060B3F8 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0060B3FC push eax
    CallAt(c, R32(0x9222F0u), 0x0060B403);  // 0060B3FD call [0x009222F0]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0060B403 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0060B406 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0060B409 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0060B40D mov esi, eax
    W32(c.esp + 0x4Cu, c.ebx);  // 0060B40F mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x0060B418);  // 0060B413 call 0x0011D640
    Push(c, 0x80E6DCu);  // 0060B418 push 0x80E6DC
    c.ecx = c.esp + 0x14u;  // 0060B41D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060B426);  // 0060B421 call 0x0011EB50
    Push(c, 0x0u);  // 0060B426 push 0x00
    c.ecx = c.esp + 0x14u;  // 0060B428 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0060B42C push ecx
    Push(c, c.esi);  // 0060B42D push esi
    W32(c.esp + 0x58u, 0x1u);  // 0060B42E mov dword ptr [esp+0x58], 0x01
    CallAt(c, R32(0x922548u), 0x0060B43C);  // 0060B436 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0060B43C add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0060B43F lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, c.ebx);  // 0060B443 mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x0060B44C);  // 0060B447 call 0x0011D640
    Push(c, 0x5Au);  // 0060B44C push 0x5A
    Push(c, 0x3Cu);  // 0060B44E push 0x3C
    CallAt(c, R32(0x922234u), 0x0060B456);  // 0060B450 call [0x00922234]
    Push(c, 0x15Eu);  // 0060B456 push 0x15E
    Push(c, 0x1u);  // 0060B45B push 0x01
    c.ebx = c.eax;  // 0060B45D mov ebx, eax
    CallAt(c, R32(0x922234u), 0x0060B465);  // 0060B45F call [0x00922234]
    Push(c, 0x44480000u);  // 0060B465 push 0x44480000
    Push(c, 0x43C80000u);  // 0060B46A push 0x43C80000
    c.ebp = c.eax;  // 0060B46F mov ebp, eax
    CallAt(c, R32(0x922238u), 0x0060B477);  // 0060B471 call [0x00922238]
    FstpF(c, c.esp + 0x34u);  // 0060B477 fstp [esp+0x34]
    Push(c, 0x96u);  // 0060B47B push 0x96
    CallAt(c, R32(0x92222Cu), 0x0060B486);  // 0060B480 call [0x0092222C]
    Push(c, 0x96u);  // 0060B486 push 0x96
    W32(c.esp + 0x34u, c.eax);  // 0060B48B mov [esp+0x34], eax
    CallAt(c, R32(0x92222Cu), 0x0060B495);  // 0060B48F call [0x0092222C]
    Push(c, 0x96u);  // 0060B495 push 0x96
    W32(c.esp + 0x34u, c.eax);  // 0060B49A mov [esp+0x34], eax
    CallAt(c, R32(0x92222Cu), 0x0060B4A4);  // 0060B49E call [0x0092222C]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0060B4A4 cvtsi2ss xmm0, eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0060B4A8 movss [esp+0x3C], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x34u)));  // 0060B4AE cvtsi2ss xmm0, [esp+0x34]
    c.edx = c.esp + 0x5Cu;  // 0060B4B4 lea edx, [esp+0x5C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0060B4B8 movss [esp+0x34], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x38u)));  // 0060B4BE cvtsi2ss xmm0, [esp+0x38]
    Push(c, c.edi);  // 0060B4C4 push edi
    Push(c, c.edx);  // 0060B4C5 push edx
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0060B4C6 movss [esp+0x58], xmm0
    CallAt(c, R32(0x922B20u), 0x0060B4D2);  // 0060B4CC call [0x00922B20]
    c.ecx = R32(c.eax);  // 0060B4D2 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 0060B4D4 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0060B4D8 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0060B4DB mov eax, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x4Cu));  // 0060B4DE movss xmm2, dword ptr [esp+0x4C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x58u));  // 0060B4E4 addss xmm2, [esp+0x58]
    W32(c.esp + 0x50u, c.edx);  // 0060B4EA mov [esp+0x50], edx
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 0060B4EE movss xmm1, dword ptr [esp+0x50]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x3Cu));  // 0060B4F4 addss xmm1, [esp+0x3C]
    W32(c.esp + 0x54u, c.eax);  // 0060B4FA mov [esp+0x54], eax
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 0060B4FE movss xmm0, dword ptr [esp+0x54]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x44u));  // 0060B504 addss xmm0, [esp+0x44]
    c.esp = c.esp + 0x20u;  // 0060B50A add esp, 0x20
    c.ecx = c.esp;  // 0060B50D mov ecx, esp
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 0060B50F movss [esp+0x2C], xmm2
    c.edx = R32(c.esp + 0x2Cu);  // 0060B515 mov edx, [esp+0x2C]
    W32(c.ecx, c.edx);  // 0060B519 mov [ecx], edx
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0060B51B movss [esp+0x30], xmm1
    c.eax = R32(c.esp + 0x30u);  // 0060B521 mov eax, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 0060B525 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x28u);  // 0060B528 mov eax, [esp+0x28]
    Push(c, c.eax);  // 0060B52C push eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0060B52D movss [esp+0x38], xmm0
    c.edx = R32(c.esp + 0x38u);  // 0060B533 mov edx, [esp+0x38]
    W32(c.ecx + 0x8u, c.edx);  // 0060B537 mov [ecx+0x08], edx
    c.xmm[1].f[0] = float(int32_t(c.ebx));  // 0060B53A cvtsi2ss xmm1, ebx
    c.esp = c.esp - 0xCu;  // 0060B53E sub esp, 0x0C
    c.xmm[0].f[0] = float(int32_t(c.ebp));  // 0060B541 cvtsi2ss xmm0, ebp
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0060B545 movss [esp+0x48], xmm1
    c.edx = R32(c.esp + 0x48u);  // 0060B54B mov edx, [esp+0x48]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0060B54F movss [esp+0x4C], xmm0
    c.eax = R32(c.esp + 0x4Cu);  // 0060B555 mov eax, [esp+0x4C]
    c.xmm[0] = X86Xmm{};  // 0060B559 xorps xmm0, xmm0
    c.ecx = c.esp;  // 0060B55C mov ecx, esp
    W32(c.ecx, c.edx);  // 0060B55E mov [ecx], edx
    W32(c.ecx + 0x4u, c.eax);  // 0060B560 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 0060B563 push ecx
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0060B564 movss [esp+0x54], xmm0
    c.edx = R32(c.esp + 0x54u);  // 0060B56A mov edx, [esp+0x54]
    c.eax = c.esp;  // 0060B56E mov eax, esp
    W32(c.ecx + 0x8u, c.edx);  // 0060B570 mov [ecx+0x08], edx
    W32(c.esp + 0x3Cu, c.esp);  // 0060B573 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 0060B577 mov [eax], esi
    CallAt(c, 0x00132D50, 0x0060B57E);  // 0060B579 call 0x00132D50
    Push(c, 0x41200000u);  // 0060B57E push 0x41200000
    CallAt(c, 0x0011E4F0, 0x0060B588);  // 0060B583 call 0x0011E4F0
    Push(c, c.esi);  // 0060B588 push esi
    CallAt(c, R32(0x922568u), 0x0060B58F);  // 0060B589 call [0x00922568]
    c.ecx = R32(c.esp + 0x6Cu);  // 0060B58F mov ecx, [esp+0x6C]
    c.esp = c.esp + 0x28u;  // 0060B593 add esp, 0x28
    c.edi = Pop(c);  // 0060B596 pop edi
    c.esi = Pop(c);  // 0060B597 pop esi
    c.ebp = Pop(c);  // 0060B598 pop ebp
    W32(c.fs_base, c.ecx);  // 0060B599 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0060B5A0 pop ebx
    c.esp = c.esp + 0x40u;  // 0060B5A1 add esp, 0x40
    return Ret(c);  // 0060B5A4 ret
}

// BroLvl_piano_lupo_WaitTillLoop_60BBE0 (0060BBE0): a piece of FUN_0060bae0 (+0x100); the texts kubel; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x922188, 0x9221C4, 0x922BA0, 0x922B20, 0x9224C0; a loop; an SEH frame
void BroLvl_piano_lupo_WaitTillLoop_60BBE0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0060BBE0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0060BBE6 push 0xFFFFFFFF
    Push(c, 0x353916u);  // 0060BBE8 push 0x353916
    Push(c, c.eax);  // 0060BBED push eax
    c.eax = R32(0x921F04u);  // 0060BBEE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0060BBF3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x64u;  // 0060BBFA sub esp, 0x64
    ua = c.eax;
    Push(c, c.ebx);  // 0060BBFF push ebx
    Push(c, c.esi);  // 0060BC00 push esi
    Push(c, c.edi);  // 0060BC01 push edi
    if (ua != 0) {  // 0060BC02 jz 0x0060BC09
        c.eax = c.eax + 0x4u;  // 0060BC04 add eax, 0x04
        goto loc_0060BC0B;  // 0060BC07 jmp 0x0060BC0B
    }
    c.eax = 0u;  // 0060BC09 xor eax, eax
loc_0060BC0B:
    c.eax = R32(c.eax);  // 0060BC0B mov eax, [eax]
    Push(c, 0xC47369F0u);  // 0060BC0D push 0xC47369F0
    Push(c, c.eax);  // 0060BC12 push eax
    CallAt(c, R32(0x922188u), 0x0060BC19);  // 0060BC13 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0060BC19 add esp, 0x08
    Push(c, 0x80E738u);  // 0060BC1C push 0x80E738
    c.ecx = c.esp + 0x10u;  // 0060BC21 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0060BC2A);  // 0060BC25 call 0x0011EB50
    Push(c, 0x0u);  // 0060BC2A push 0x00
    Push(c, 0x0u);  // 0060BC2C push 0x00
    Push(c, 0x0u);  // 0060BC2E push 0x00
    c.eax = c.esp + 0x18u;  // 0060BC30 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0060BC34 push 0xD786B4C
    Push(c, c.eax);  // 0060BC39 push eax
    W32(c.esp + 0x8Cu, 0x0u);  // 0060BC3A mov dword ptr [esp+0x8C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0060BC4B);  // 0060BC45 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060BC4B add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0060BC4E lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0060BC52 mov esi, eax
    W32(c.esp + 0x78u, 0xFFFFFFFFu);  // 0060BC54 mov dword ptr [esp+0x78], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060BC61);  // 0060BC5C call 0x0011D640
    c.eax = R32(c.esp + 0x84u);  // 0060BC61 mov eax, [esp+0x84]
    if (c.eax != 0x1u) goto loc_0060BCF7;  // 0060BC6B jnz 0x0060BCF7
    c.edi = R32(c.esp + 0x80u);  // 0060BC71 mov edi, [esp+0x80]
    c.ebx = 0x54E3B2B6u;  // 0060BC78 mov ebx, 0x54E3B2B6
    c.ecx = c.ecx;  // 0060BC7D lea ecx, [ecx]
loc_0060BC80:
    c.ecx = c.esp + 0x40u;  // 0060BC80 lea ecx, [esp+0x40]
    Push(c, c.esi);  // 0060BC84 push esi
    Push(c, c.ecx);  // 0060BC85 push ecx
    CallAt(c, R32(0x922BA0u), 0x0060BC8C);  // 0060BC86 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0060BC8C mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 0060BC8E mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 0060BC92 mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 0060BC95 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0060BC99 mov edx, [eax+0x08]
    c.eax = c.esp + 0x54u;  // 0060BC9C lea eax, [esp+0x54]
    Push(c, c.esi);  // 0060BCA0 push esi
    Push(c, c.eax);  // 0060BCA1 push eax
    W32(c.esp + 0x28u, c.edx);  // 0060BCA2 mov [esp+0x28], edx
    CallAt(c, R32(0x922B20u), 0x0060BCAC);  // 0060BCA6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0060BCAC mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0060BCAE mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0060BCB2 mov edx, [eax+0x04]
    c.ecx = R32(0x8C9F50u);  // 0060BCB5 mov ecx, [0x008C9F50]
    W32(c.esp + 0x30u, c.edx);  // 0060BCBB mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 0060BCBF mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0060BCC2 push ecx
    c.edx = c.esp + 0x24u;  // 0060BCC3 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0060BCC7 push edx
    W32(c.esp + 0x3Cu, c.eax);  // 0060BCC8 mov [esp+0x3C], eax
    c.eax = c.esp + 0x34u;  // 0060BCCC lea eax, [esp+0x34]
    Push(c, c.eax);  // 0060BCD0 push eax
    Push(c, 0x54E3B2B6u);  // 0060BCD1 push 0x54E3B2B6
    Push(c, c.edi);  // 0060BCD6 push edi
    CallAt(c, R32(0x9224C0u), 0x0060BCDD);  // 0060BCD7 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0060BCDD add esp, 0x24
    Push(c, c.ebx);  // 0060BCE0 push ebx
    Push(c, c.ecx);  // 0060BCE1 push ecx
    c.eax = c.esp;  // 0060BCE2 mov eax, esp
    W32(c.esp + 0x8Cu, c.esp);  // 0060BCE4 mov [esp+0x8C], esp
    W32(c.eax, c.edi);  // 0060BCEB mov [eax], edi
    CallAt(c, 0x0011E570, 0x0060BCF2);  // 0060BCED call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0060BCF2 add esp, 0x08
    goto loc_0060BC80;  // 0060BCF5 jmp 0x0060BC80
loc_0060BCF7:
    if (c.eax != 0x2u) goto loc_0060BD87;  // 0060BCFA jnz 0x0060BD87
    c.edi = R32(c.esp + 0x80u);  // 0060BD00 mov edi, [esp+0x80]
    c.ebx = 0x54E3B2B6u;  // 0060BD07 mov ebx, 0x54E3B2B6
    c.esp = c.esp;  // 0060BD0C lea esp, [esp]
loc_0060BD10:
    c.ecx = c.esp + 0x58u;  // 0060BD10 lea ecx, [esp+0x58]
    Push(c, c.esi);  // 0060BD14 push esi
    Push(c, c.ecx);  // 0060BD15 push ecx
    CallAt(c, R32(0x922BA0u), 0x0060BD1C);  // 0060BD16 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0060BD1C mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0060BD1E mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0060BD22 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0060BD25 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0060BD29 mov edx, [eax+0x08]
    c.eax = c.esp + 0x6Cu;  // 0060BD2C lea eax, [esp+0x6C]
    Push(c, c.esi);  // 0060BD30 push esi
    Push(c, c.eax);  // 0060BD31 push eax
    W32(c.esp + 0x40u, c.edx);  // 0060BD32 mov [esp+0x40], edx
    CallAt(c, R32(0x922B20u), 0x0060BD3C);  // 0060BD36 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0060BD3C mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 0060BD3E mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 0060BD42 mov edx, [eax+0x04]
    c.ecx = R32(0x8C9F5Cu);  // 0060BD45 mov ecx, [0x008C9F5C]
    W32(c.esp + 0x48u, c.edx);  // 0060BD4B mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 0060BD4F mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0060BD52 push ecx
    c.edx = c.esp + 0x3Cu;  // 0060BD53 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0060BD57 push edx
    W32(c.esp + 0x54u, c.eax);  // 0060BD58 mov [esp+0x54], eax
    c.eax = c.esp + 0x4Cu;  // 0060BD5C lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0060BD60 push eax
    Push(c, 0x54E3B2B6u);  // 0060BD61 push 0x54E3B2B6
    Push(c, c.edi);  // 0060BD66 push edi
    CallAt(c, R32(0x9224C0u), 0x0060BD6D);  // 0060BD67 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0060BD6D add esp, 0x24
    Push(c, c.ebx);  // 0060BD70 push ebx
    Push(c, c.ecx);  // 0060BD71 push ecx
    c.eax = c.esp;  // 0060BD72 mov eax, esp
    W32(c.esp + 0x8Cu, c.esp);  // 0060BD74 mov [esp+0x8C], esp
    W32(c.eax, c.edi);  // 0060BD7B mov [eax], edi
    CallAt(c, 0x0011E570, 0x0060BD82);  // 0060BD7D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0060BD82 add esp, 0x08
    goto loc_0060BD10;  // 0060BD85 jmp 0x0060BD10
loc_0060BD87:
    c.ecx = R32(c.esp + 0x70u);  // 0060BD87 mov ecx, [esp+0x70]
    c.edi = Pop(c);  // 0060BD8B pop edi
    c.esi = Pop(c);  // 0060BD8C pop esi
    W32(c.fs_base, c.ecx);  // 0060BD8D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0060BD94 pop ebx
    c.esp = c.esp + 0x70u;  // 0060BD95 add esp, 0x70
    return Ret(c);  // 0060BD98 ret
}

// BroLvl_piano_lupo_TruckDeath_WaitTill_60D230 (0060D230): the texts vehicle_explode, m13, v_m13_d1, opel, v_opeltruck_cover_mons_d1, piano_lupo_zone10, ev5_ruins_spawn_trig1, trigger; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release, ScriptString_Equals, Scr_WaitOnObject, ScrWait_NotifyName; the script interface's 0x9221DC, 0x922548, 0x922494, 0x9221C4, 0x922540; an SEH frame
void BroLvl_piano_lupo_TruckDeath_WaitTill_60D230(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0060D230 push 0xFFFFFFFF
    Push(c, 0x353B12u);  // 0060D232 push 0x353B12
    c.eax = R32(c.fs_base);  // 0060D237 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060D23D push eax
    W32(c.fs_base, c.esp);  // 0060D23E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0060D245 push ecx
    Push(c, c.ebx);  // 0060D246 push ebx
    Push(c, c.esi);  // 0060D247 push esi
    Push(c, c.edi);  // 0060D248 push edi
    c.esi = R32(c.esp + 0x20u);  // 0060D249 mov esi, [esp+0x20]
    c.eax = 0x6730AE8u;  // 0060D24D mov eax, 0x6730AE8
    Push(c, c.eax);  // 0060D252 push eax
    Push(c, c.ecx);  // 0060D253 push ecx
    c.eax = c.esp;  // 0060D254 mov eax, esp
    c.ebx = 0u;  // 0060D256 xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 0060D258 mov [esp+0x20], ebx
    W32(c.esp + 0x14u, c.esp);  // 0060D25C mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0060D260 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0060D267);  // 0060D262 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0060D267 add esp, 0x08
    Push(c, 0x7F4E40u);  // 0060D26A push 0x7F4E40
    c.ecx = c.esp + 0x24u;  // 0060D26F lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0060D278);  // 0060D273 call 0x0011EB50
    Push(c, c.ebx);  // 0060D278 push ebx
    Push(c, c.ebx);  // 0060D279 push ebx
    Push(c, c.ebx);  // 0060D27A push ebx
    c.eax = c.esp + 0x2Cu;  // 0060D27B lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0060D27F push eax
    Push(c, c.esi);  // 0060D280 push esi
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0060D281 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221DCu), 0x0060D28C);  // 0060D286 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0060D28C add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 0060D28F lea ecx, [esp+0x20]
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 0060D293 mov byte ptr [esp+0x18], bl
    CallAt(c, 0x0011D640, 0x0060D29C);  // 0060D297 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0060D29C lea ecx, [esp+0x24]
    Push(c, 0x80E9E8u);  // 0060D2A0 push 0x80E9E8
    Push(c, c.ecx);  // 0060D2A5 push ecx
    CallAt(c, 0x0011D7C0, 0x0060D2AB);  // 0060D2A6 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0060D2AB add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0060D2B0 jz 0x0060D2EE
        Push(c, 0x7FDA48u);  // 0060D2B2 push 0x7FDA48
        c.ecx = c.esp + 0x24u;  // 0060D2B7 lea ecx, [esp+0x24]
        CallAt(c, 0x0011EB50, 0x0060D2C0);  // 0060D2BB call 0x0011EB50
        c.edx = R32(0x921F04u);  // 0060D2C0 mov edx, [0x00921F04]
        c.eax = R32(c.edx + 0x844u);  // 0060D2C6 mov eax, [edx+0x844]
        Push(c, c.eax);  // 0060D2CC push eax
        c.eax = c.esp + 0x24u;  // 0060D2CD lea eax, [esp+0x24]
        Push(c, c.eax);  // 0060D2D1 push eax
        Push(c, c.esi);  // 0060D2D2 push esi
        W8(c.esp + 0x24u, uint8_t(0x2u));  // 0060D2D3 mov byte ptr [esp+0x24], 0x02
        CallAt(c, R32(0x922548u), 0x0060D2DE);  // 0060D2D8 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 0060D2DE add esp, 0x0C
        c.ecx = c.esp + 0x20u;  // 0060D2E1 lea ecx, [esp+0x20]
        W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 0060D2E5 mov byte ptr [esp+0x18], bl
        CallAt(c, 0x0011D640, 0x0060D2EE);  // 0060D2E9 call 0x0011D640
    }
    c.ecx = c.esp + 0x24u;  // 0060D2EE lea ecx, [esp+0x24]
    Push(c, 0x80E9E0u);  // 0060D2F2 push 0x80E9E0
    Push(c, c.ecx);  // 0060D2F7 push ecx
    CallAt(c, 0x0011D7C0, 0x0060D2FD);  // 0060D2F8 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0060D2FD add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0060D302 jz 0x0060D340
        Push(c, 0x80E9C4u);  // 0060D304 push 0x80E9C4
        c.ecx = c.esp + 0x24u;  // 0060D309 lea ecx, [esp+0x24]
        CallAt(c, 0x0011EB50, 0x0060D312);  // 0060D30D call 0x0011EB50
        c.edx = R32(0x921F04u);  // 0060D312 mov edx, [0x00921F04]
        c.eax = R32(c.edx + 0x844u);  // 0060D318 mov eax, [edx+0x844]
        Push(c, c.eax);  // 0060D31E push eax
        c.eax = c.esp + 0x24u;  // 0060D31F lea eax, [esp+0x24]
        Push(c, c.eax);  // 0060D323 push eax
        Push(c, c.esi);  // 0060D324 push esi
        W8(c.esp + 0x24u, uint8_t(0x3u));  // 0060D325 mov byte ptr [esp+0x24], 0x03
        CallAt(c, R32(0x922548u), 0x0060D330);  // 0060D32A call [0x00922548]
        c.esp = c.esp + 0xCu;  // 0060D330 add esp, 0x0C
        c.ecx = c.esp + 0x20u;  // 0060D333 lea ecx, [esp+0x20]
        W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 0060D337 mov byte ptr [esp+0x18], bl
        CallAt(c, 0x0011D640, 0x0060D340);  // 0060D33B call 0x0011D640
    }
    Push(c, 0x80E3E4u);  // 0060D340 push 0x80E3E4
    c.ecx = c.esp + 0x24u;  // 0060D345 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0060D34E);  // 0060D349 call 0x0011EB50
    c.ecx = c.esp + 0x20u;  // 0060D34E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0060D352 push ecx
    W8(c.esp + 0x1Cu, uint8_t(0x4u));  // 0060D353 mov byte ptr [esp+0x1C], 0x04
    CallAt(c, R32(0x922494u), 0x0060D35E);  // 0060D358 call [0x00922494]
    Push(c, c.eax);  // 0060D35E push eax
    CallAt(c, 0x0011E780, 0x0060D364);  // 0060D35F call 0x0011E780
    c.esp = c.esp + 0x8u;  // 0060D364 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0060D367 lea ecx, [esp+0x20]
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 0060D36B mov byte ptr [esp+0x18], bl
    CallAt(c, 0x0011D640, 0x0060D374);  // 0060D36F call 0x0011D640
    Push(c, 0x80E3CCu);  // 0060D374 push 0x80E3CC
    c.ecx = c.esp + 0x24u;  // 0060D379 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0060D382);  // 0060D37D call 0x0011EB50
    Push(c, 0x83AA58u);  // 0060D382 push 0x83AA58
    Push(c, c.ecx);  // 0060D387 push ecx
    W32(c.esp + 0x14u, c.esp);  // 0060D388 mov [esp+0x14], esp
    c.edi = c.esp;  // 0060D38C mov edi, esp
    Push(c, c.ebx);  // 0060D38E push ebx
    Push(c, c.ebx);  // 0060D38F push ebx
    Push(c, c.ebx);  // 0060D390 push ebx
    c.edx = c.esp + 0x34u;  // 0060D391 lea edx, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 0060D395 push 0xD786B4C
    Push(c, c.edx);  // 0060D39A push edx
    W8(c.esp + 0x34u, uint8_t(0x5u));  // 0060D39B mov byte ptr [esp+0x34], 0x05
    CallAt(c, R32(0x9221C4u), 0x0060D3A6);  // 0060D3A0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060D3A6 add esp, 0x14
    W32(c.edi, c.eax);  // 0060D3A9 mov [edi], eax
    CallAt(c, 0x0011E750, 0x0060D3B0);  // 0060D3AB call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0060D3B0 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0060D3B3 lea ecx, [esp+0x20]
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 0060D3B7 mov byte ptr [esp+0x18], bl
    CallAt(c, 0x0011D640, 0x0060D3C0);  // 0060D3BB call 0x0011D640
    Push(c, c.esi);  // 0060D3C0 push esi
    CallAt(c, R32(0x922540u), 0x0060D3C7);  // 0060D3C1 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0060D3C7 add esp, 0x04
    c.ecx = c.esp + 0x24u;  // 0060D3CA lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0060D3CE mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060D3DB);  // 0060D3D6 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0060D3DB mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0060D3DF pop edi
    c.esi = Pop(c);  // 0060D3E0 pop esi
    W32(c.fs_base, c.ecx);  // 0060D3E1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0060D3E8 pop ebx
    c.esp = c.esp + 0x10u;  // 0060D3E9 add esp, 0x10
    return Ret(c);  // 0060D3EC ret
}

// BroLvl_piano_lupo_WaitTillLoop_60EE00 (0060EE00): a piece of FUN_0060e570 (+0x890); the texts ev5_medic_anim_org; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x922188, 0x9221C4, 0x922BA0, 0x922B20, 0x9224C0, 0x9221A4; a loop; an SEH frame
void BroLvl_piano_lupo_WaitTillLoop_60EE00(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0060EE00 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0060EE06 push 0xFFFFFFFF
    Push(c, 0x353CC8u);  // 0060EE08 push 0x353CC8
    Push(c, c.eax);  // 0060EE0D push eax
    c.eax = R32(0x921F04u);  // 0060EE0E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0060EE13 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x64u;  // 0060EE1A sub esp, 0x64
    ua = c.eax;
    Push(c, c.esi);  // 0060EE1F push esi
    Push(c, c.edi);  // 0060EE20 push edi
    if (ua != 0) {  // 0060EE21 jz 0x0060EE28
        c.eax = c.eax + 0x4u;  // 0060EE23 add eax, 0x04
        goto loc_0060EE2A;  // 0060EE26 jmp 0x0060EE2A
    }
    c.eax = 0u;  // 0060EE28 xor eax, eax
loc_0060EE2A:
    c.eax = R32(c.eax);  // 0060EE2A mov eax, [eax]
    Push(c, 0x8A4E4829u);  // 0060EE2C push 0x8A4E4829
    Push(c, c.eax);  // 0060EE31 push eax
    CallAt(c, R32(0x922188u), 0x0060EE38);  // 0060EE32 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0060EE38 add esp, 0x08
    Push(c, 0x80ECB0u);  // 0060EE3B push 0x80ECB0
    c.ecx = c.esp + 0xCu;  // 0060EE40 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0060EE49);  // 0060EE44 call 0x0011EB50
    Push(c, 0x0u);  // 0060EE49 push 0x00
    Push(c, 0x0u);  // 0060EE4B push 0x00
    Push(c, 0x0u);  // 0060EE4D push 0x00
    c.eax = c.esp + 0x14u;  // 0060EE4F lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0060EE53 push 0xD786B4C
    Push(c, c.eax);  // 0060EE58 push eax
    W32(c.esp + 0x88u, 0x0u);  // 0060EE59 mov dword ptr [esp+0x88], 0x00
    CallAt(c, R32(0x9221C4u), 0x0060EE6A);  // 0060EE64 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0060EE6A add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0060EE6D lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0060EE71 mov esi, eax
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 0060EE73 mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060EE80);  // 0060EE7B call 0x0011D640
    c.ecx = R32(0x921F04u);  // 0060EE80 mov ecx, [0x00921F04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x951u)));  // 0060EE86 mov al, byte ptr [ecx+0x951]
    if ((c.eax & 0xFF) == 0) goto loc_0060EF5D;  // 0060EE8E jz 0x0060EF5D
    c.edi = 0x54E3B2B6u;  // 0060EE94 mov edi, 0x54E3B2B6
    c.esp = c.esp;  // 0060EE99 lea esp, [esp]
loc_0060EEA0:
    c.edx = c.esp + 0x3Cu;  // 0060EEA0 lea edx, [esp+0x3C]
    Push(c, c.esi);  // 0060EEA4 push esi
    Push(c, c.edx);  // 0060EEA5 push edx
    CallAt(c, R32(0x922BA0u), 0x0060EEAC);  // 0060EEA6 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0060EEAC mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 0060EEAE mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 0060EEB2 mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 0060EEB5 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 0060EEB9 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x50u;  // 0060EEBC lea ecx, [esp+0x50]
    Push(c, c.esi);  // 0060EEC0 push esi
    Push(c, c.ecx);  // 0060EEC1 push ecx
    W32(c.esp + 0x24u, c.eax);  // 0060EEC2 mov [esp+0x24], eax
    CallAt(c, R32(0x922B20u), 0x0060EECC);  // 0060EEC6 call [0x00922B20]
    c.edx = R32(c.eax);  // 0060EECC mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 0060EECE mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 0060EED2 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 0060EED5 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0060EED9 mov edx, [eax+0x08]
    c.ecx = R32(0x8C9F98u);  // 0060EEDC mov ecx, [0x008C9F98]
    c.eax = R32(0x921F04u);  // 0060EEE2 mov eax, [0x00921F04]
    Push(c, c.ecx);  // 0060EEE7 push ecx
    W32(c.esp + 0x34u, c.edx);  // 0060EEE8 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x958u);  // 0060EEEC mov eax, [eax+0x958]
    c.edx = c.esp + 0x20u;  // 0060EEF2 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0060EEF6 push edx
    c.ecx = c.esp + 0x30u;  // 0060EEF7 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0060EEFB push ecx
    Push(c, 0x54E3B2B6u);  // 0060EEFC push 0x54E3B2B6
    Push(c, c.eax);  // 0060EF01 push eax
    CallAt(c, R32(0x9224C0u), 0x0060EF08);  // 0060EF02 call [0x009224C0]
    c.edx = R32(0x921F04u);  // 0060EF08 mov edx, [0x00921F04]
    c.esp = c.esp + 0x24u;  // 0060EF0E add esp, 0x24
    Push(c, c.edi);  // 0060EF11 push edi
    Push(c, c.ecx);  // 0060EF12 push ecx
    c.ecx = R32(c.edx + 0x958u);  // 0060EF13 mov ecx, [edx+0x958]
    c.eax = c.esp;  // 0060EF19 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0060EF1B mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0060EF1F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0060EF26);  // 0060EF21 call 0x0011E570
    c.eax = R32(0x921F04u);  // 0060EF26 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0060EF2B add esp, 0x08
    if (c.eax != 0) {  // 0060EF30 jz 0x0060EF37
        c.eax = c.eax + 0x4u;  // 0060EF32 add eax, 0x04
        goto loc_0060EF39;  // 0060EF35 jmp 0x0060EF39
    }
    c.eax = 0u;  // 0060EF37 xor eax, eax
loc_0060EF39:
    c.edx = R32(c.eax);  // 0060EF39 mov edx, [eax]
    Push(c, 0x3896F36Fu);  // 0060EF3B push 0x3896F36F
    Push(c, c.edx);  // 0060EF40 push edx
    CallAt(c, R32(0x9221A4u), 0x0060EF47);  // 0060EF41 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0060EF47 mov eax, [0x00921F04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x951u)));  // 0060EF4C mov cl, byte ptr [eax+0x951]
    c.esp = c.esp + 0x8u;  // 0060EF52 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_0060EEA0;  // 0060EF57 jnz 0x0060EEA0
loc_0060EF5D:
    c.ecx = c.esp + 0x54u;  // 0060EF5D lea ecx, [esp+0x54]
    Push(c, c.esi);  // 0060EF61 push esi
    Push(c, c.ecx);  // 0060EF62 push ecx
    CallAt(c, R32(0x922BA0u), 0x0060EF69);  // 0060EF63 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0060EF69 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 0060EF6B mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0060EF6F mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 0060EF72 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 0060EF76 mov edx, [eax+0x08]
    c.eax = c.esp + 0x68u;  // 0060EF79 lea eax, [esp+0x68]
    Push(c, c.esi);  // 0060EF7D push esi
    Push(c, c.eax);  // 0060EF7E push eax
    W32(c.esp + 0x3Cu, c.edx);  // 0060EF7F mov [esp+0x3C], edx
    CallAt(c, R32(0x922B20u), 0x0060EF89);  // 0060EF83 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0060EF89 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 0060EF8B mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 0060EF8F mov edx, [eax+0x04]
    c.ecx = R32(0x8C9F8Cu);  // 0060EF92 mov ecx, [0x008C9F8C]
    W32(c.esp + 0x44u, c.edx);  // 0060EF98 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 0060EF9C mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0060EF9F push ecx
    c.ecx = R32(0x921F04u);  // 0060EFA0 mov ecx, [0x00921F04]
    W32(c.esp + 0x4Cu, c.eax);  // 0060EFA6 mov [esp+0x4C], eax
    c.edx = c.esp + 0x38u;  // 0060EFAA lea edx, [esp+0x38]
    Push(c, c.edx);  // 0060EFAE push edx
    c.edx = R32(c.ecx + 0x958u);  // 0060EFAF mov edx, [ecx+0x958]
    c.eax = c.esp + 0x48u;  // 0060EFB5 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0060EFB9 push eax
    Push(c, 0x54E3B2B6u);  // 0060EFBA push 0x54E3B2B6
    Push(c, c.edx);  // 0060EFBF push edx
    CallAt(c, R32(0x9224C0u), 0x0060EFC6);  // 0060EFC0 call [0x009224C0]
    c.ecx = R32(c.esp + 0x90u);  // 0060EFC6 mov ecx, [esp+0x90]
    c.esp = c.esp + 0x24u;  // 0060EFCD add esp, 0x24
    c.edi = Pop(c);  // 0060EFD0 pop edi
    W32(c.fs_base, c.ecx);  // 0060EFD1 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0060EFD8 pop esi
    c.esp = c.esp + 0x70u;  // 0060EFD9 add esp, 0x70
    return Ret(c);  // 0060EFDC ret
}

// BroLvl_piano_lupo_Event5RuinsWave3Trigger_WaitTill_6139A0 (006139A0): the texts stop_wave2, got past wave 2, ev5_ruins_spawn_trig3, finished spawning; calls Scr_EndOnString, Scr_WaitTill, Scr_HashName, ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName; the script interface's 0x9221A4, 0x9221C4, 0x92252C, 0x922B88, 0x922520, 0x922DF4, 0x922D0C, 0x922928, 0x92216C; an SEH frame
void BroLvl_piano_lupo_Event5RuinsWave3Trigger_WaitTill_6139A0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006139A0 push 0xFFFFFFFF
    Push(c, 0x3540DAu);  // 006139A2 push 0x3540DA
    c.eax = R32(c.fs_base);  // 006139A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006139AD push eax
    W32(c.fs_base, c.esp);  // 006139AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006139B5 push ecx
    c.eax = R32(0x921F04u);  // 006139B6 mov eax, [0x00921F04]
    ua = c.eax;
    Push(c, c.esi);  // 006139BD push esi
    Push(c, c.edi);  // 006139BE push edi
    if (ua != 0) {  // 006139BF jz 0x006139C6
        c.ecx = c.eax + 0x4u;  // 006139C1 lea ecx, [eax+0x04]
        goto loc_006139C8;  // 006139C4 jmp 0x006139C8
    }
    c.ecx = 0u;  // 006139C6 xor ecx, ecx
loc_006139C8:
    Push(c, 0x80F14Cu);  // 006139C8 push 0x80F14C
    Push(c, c.ecx);  // 006139CD push ecx
    c.ecx = R32(c.ecx);  // 006139CE mov ecx, [ecx]
    c.eax = c.esp;  // 006139D0 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006139D2 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 006139D6 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x006139DD);  // 006139D8 call 0x0011D930
    c.edx = R32(c.esp + 0x24u);  // 006139DD mov edx, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 006139E1 add esp, 0x08
    c.eax = 0x6730AE8u;  // 006139E4 mov eax, 0x6730AE8
    Push(c, c.eax);  // 006139E9 push eax
    Push(c, c.ecx);  // 006139EA push ecx
    c.eax = c.esp;  // 006139EB mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006139ED mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 006139F1 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006139F8);  // 006139F3 call 0x0011E570
    c.eax = R32(0x921F04u);  // 006139F8 mov eax, [0x00921F04]
    c.edi = R32(c.eax + 0x85Cu);  // 006139FD mov edi, [eax+0x85C]
    c.esp = c.esp + 0x8u;  // 00613A03 add esp, 0x08
    c.edi = c.edi + 1u;  // 00613A06 inc edi
    W32(c.eax + 0x85Cu, c.edi);  // 00613A07 mov [eax+0x85C], edi
    c.eax = R32(0x921F04u);  // 00613A0D mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x85Cu);  // 00613A12 mov ecx, [eax+0x85C]
    c.edx = 0u;  // 00613A18 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(0x4u)) ? 1u : 0u);  // 00613A1D setnle dl
    c.ecx = c.edx;  // 00613A20 mov ecx, edx
    if (c.ecx != 0) {  // 00613A24 jz 0x00613AB0
        c.esi = c.eax + 0x4u;  // 00613A2A lea esi, [eax+0x04]
        c.eax = c.esp + 0x1Cu;  // 00613A2D lea eax, [esp+0x1C]
        Push(c, 0x80EB9Cu);  // 00613A31 push 0x80EB9C
        Push(c, c.eax);  // 00613A36 push eax
        CallAt(c, 0x0011D890, 0x00613A3C);  // 00613A37 call 0x0011D890
        c.eax = R32(c.eax);  // 00613A3C mov eax, [eax]
        c.esi = R32(c.esi);  // 00613A3E mov esi, [esi]
        Push(c, c.eax);  // 00613A40 push eax
        Push(c, c.esi);  // 00613A41 push esi
        CallAt(c, R32(0x9221A4u), 0x00613A48);  // 00613A42 call [0x009221A4]
        c.esp = c.esp + 0x10u;  // 00613A48 add esp, 0x10
        Push(c, 0x80F158u);  // 00613A4B push 0x80F158
        c.ecx = c.esp + 0x20u;  // 00613A50 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x00613A59);  // 00613A54 call 0x0011EB50
        Push(c, 0x0u);  // 00613A59 push 0x00
        Push(c, 0x0u);  // 00613A5B push 0x00
        Push(c, 0x0u);  // 00613A5D push 0x00
        c.ecx = c.esp + 0x28u;  // 00613A5F lea ecx, [esp+0x28]
        Push(c, 0xD786B4Cu);  // 00613A63 push 0xD786B4C
        Push(c, c.ecx);  // 00613A68 push ecx
        W32(c.esp + 0x28u, 0x0u);  // 00613A69 mov dword ptr [esp+0x28], 0x00
        CallAt(c, R32(0x9221C4u), 0x00613A77);  // 00613A71 call [0x009221C4]
        c.edx = R32(0x921F04u);  // 00613A77 mov edx, [0x00921F04]
        c.ecx = R32(c.edx + 0x7F8u);  // 00613A7D mov ecx, [edx+0x7F8]
        Push(c, c.ecx);  // 00613A83 push ecx
        Push(c, c.eax);  // 00613A84 push eax
        CallAt(c, R32(0x92252Cu), 0x00613A8B);  // 00613A85 call [0x0092252C]
        c.esp = c.esp + 0x1Cu;  // 00613A8B add esp, 0x1C
        c.ecx = c.esp + 0x1Cu;  // 00613A8E lea ecx, [esp+0x1C]
        W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00613A92 mov dword ptr [esp+0x14], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00613A9F);  // 00613A9A call 0x0011D640
        c.ecx = R32(c.esp + 0xCu);  // 00613A9F mov ecx, [esp+0x0C]
        W32(c.fs_base, c.ecx);  // 00613AA3 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 00613AAA pop edi
        c.esi = Pop(c);  // 00613AAB pop esi
        c.esp = c.esp + 0x10u;  // 00613AAC add esp, 0x10
        return Ret(c);  // 00613AAF ret
    }
    c.edi = R32(c.esp + 0x20u);  // 00613AB0 mov edi, [esp+0x20]
    Push(c, c.edi);  // 00613AB4 push edi
    CallAt(c, R32(0x922B88u), 0x00613ABB);  // 00613AB5 call [0x00922B88]
    c.ecx = 0u;  // 00613ABB xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 00613ABD add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00613AC2 setnle cl
    c.eax = c.ecx;  // 00613AC5 mov eax, ecx
    if (c.eax == 0) goto loc_00613B3D;  // 00613AC9 jz 0x00613B3D
    Push(c, 0x0u);  // 00613ACB push 0x00
    Push(c, c.edi);  // 00613ACD push edi
    CallAt(c, R32(0x922520u), 0x00613AD4);  // 00613ACE call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00613AD4 add esp, 0x08
    Push(c, 0x7F6000u);  // 00613AD7 push 0x7F6000
    Push(c, c.ecx);  // 00613ADC push ecx
    c.esi = c.eax;  // 00613ADD mov esi, eax
    c.eax = c.esp;  // 00613ADF mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00613AE1 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00613AE5 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00613AEC);  // 00613AE7 call 0x0011E750
    Push(c, 0x40800000u);  // 00613AEC push 0x40800000
    Push(c, c.esi);  // 00613AF1 push esi
    CallAt(c, R32(0x922DF4u), 0x00613AF8);  // 00613AF2 call [0x00922DF4]
    Push(c, 0x461C4000u);  // 00613AF8 push 0x461C4000
    Push(c, c.esi);  // 00613AFD push esi
    CallAt(c, R32(0x922D0Cu), 0x00613B04);  // 00613AFE call [0x00922D0C]
    Push(c, 0x10u);  // 00613B04 push 0x10
    CallAt(c, R32(0x922928u), 0x00613B0C);  // 00613B06 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00613B0C add esp, 0x1C
    if (c.eax != 0) {  // 00613B11 jz 0x00613B28
        W32(c.eax, 0x7F4A28u);  // 00613B13 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x6139A0u);  // 00613B19 mov dword ptr [eax+0x04], 0x6139A0
        W32(c.eax + 0x8u, c.esi);  // 00613B20 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00613B23 mov [eax+0x0C], edi
        goto loc_00613B2A;  // 00613B26 jmp 0x00613B2A
    }
    c.eax = 0u;  // 00613B28 xor eax, eax
loc_00613B2A:
    Push(c, 0x0u);  // 00613B2A push 0x00
    Push(c, c.eax);  // 00613B2C push eax
    Push(c, c.esi);  // 00613B2D push esi
    Push(c, 0x0u);  // 00613B2E push 0x00
    Push(c, 0x0u);  // 00613B30 push 0x00
    Push(c, 0x0u);  // 00613B32 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00613B3A);  // 00613B34 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00613B3A add esp, 0x18
loc_00613B3D:
    c.ecx = R32(c.esp + 0xCu);  // 00613B3D mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 00613B41 pop edi
    W32(c.fs_base, c.ecx);  // 00613B42 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00613B49 pop esi
    c.esp = c.esp + 0x10u;  // 00613B4A add esp, 0x10
    return Ret(c);  // 00613B4D ret
}

// BroLvl_piano_lupo_WaitLoop_61E6D0 (0061E6D0): the texts axis; calls ScriptString_FromText, ScriptString_Release, DynArray_Resize, Scr_Wait, Scr_Free; the script interface's 0x9223D0, 0x922B20, 0x922B90, 0x922558, 0x922238; a loop; an SEH frame
void BroLvl_piano_lupo_WaitLoop_61E6D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0061E6D0 push 0xFFFFFFFF
    Push(c, 0x354BAAu);  // 0061E6D2 push 0x354BAA
    c.eax = R32(c.fs_base);  // 0061E6D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061E6DD push eax
    W32(c.fs_base, c.esp);  // 0061E6DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0061E6E5 sub esp, 0x28
    Push(c, c.ebx);  // 0061E6E8 push ebx
    c.ebx = 0u;  // 0061E6E9 xor ebx, ebx
    W32(c.esp + 0x8u, c.ebx);  // 0061E6EB mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 0061E6EF mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0061E6F3 mov [esp+0x10], ebx
    Push(c, 0x83208Cu);  // 0061E6F7 push 0x83208C
    c.ecx = c.esp + 0x8u;  // 0061E6FC lea ecx, [esp+0x08]
    W32(c.esp + 0x38u, c.ebx);  // 0061E700 mov [esp+0x38], ebx
    CallAt(c, 0x0011EB50, 0x0061E709);  // 0061E704 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 0061E709 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0061E70D push eax
    c.ecx = c.esp + 0xCu;  // 0061E70E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0061E712 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0061E713 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9223D0u), 0x0061E71E);  // 0061E718 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0061E71E add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 0061E721 lea ecx, [esp+0x04]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 0061E725 mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x0061E72E);  // 0061E729 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0061E72E mov ecx, [esp+0x10]
    c.eax = 0u;  // 0061E732 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0061E736 setnle al
    if (c.eax == c.ebx) goto loc_0061E84F;  // 0061E73B jz 0x0061E84F
    Push(c, c.ebp);  // 0061E741 push ebp
    Push(c, c.esi);  // 0061E742 push esi
    Push(c, c.edi);  // 0061E743 push edi
    c.edi = 0u;  // 0061E744 xor edi, edi
    c.esi = 0x1u;  // 0061E746 mov esi, 0x01
    goto loc_0061E750;  // 0061E74B jmp 0x0061E750
loc_0061E750:
    c.ebp = c.esi - 0x1u;  // 0061E750 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 0061E755 jnb 0x0061E760
        c.edx = R32(c.esp + 0x14u);  // 0061E757 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 0061E75B lea eax, [edi+edx*1]
        goto loc_0061E775;  // 0061E75E jmp 0x0061E775
    }
    c.eax = c.esi + 0x3u;  // 0061E760 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0061E763 push eax
    Push(c, c.esi);  // 0061E764 push esi
    c.ecx = c.esp + 0x1Cu;  // 0061E765 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0061E76E);  // 0061E769 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 0061E76E mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 0061E772 lea eax, [edi+ecx*1]
loc_0061E775:
    c.edx = R32(c.eax);  // 0061E775 mov edx, [eax]
    Push(c, c.edx);  // 0061E777 push edx
    c.eax = c.esp + 0x30u;  // 0061E778 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0061E77C push eax
    CallAt(c, R32(0x922B20u), 0x0061E783);  // 0061E77D call [0x00922B20]
    c.ecx = R32(c.eax);  // 0061E783 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0061E785 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0061E789 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0061E78C mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0061E790 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.eax);  // 0061E793 mov [esp+0x30], eax
    c.eax = R32(c.esp + 0x24u);  // 0061E797 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0061E79B add esp, 0x08
    if (c.ebp < c.eax) {  // 0061E7A0 jnb 0x0061E7AB
        c.ecx = R32(c.esp + 0x14u);  // 0061E7A2 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 0061E7A6 lea eax, [edi+ecx*1]
        goto loc_0061E7BF;  // 0061E7A9 jmp 0x0061E7BF
    }
    c.edx = c.esi + 0x3u;  // 0061E7AB lea edx, [esi+0x03]
    Push(c, c.edx);  // 0061E7AE push edx
    Push(c, c.esi);  // 0061E7AF push esi
    c.ecx = c.esp + 0x1Cu;  // 0061E7B0 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0061E7B9);  // 0061E7B4 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 0061E7B9 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 0061E7BD add eax, edi
loc_0061E7BF:
    c.ecx = R32(c.eax);  // 0061E7BF mov ecx, [eax]
    Push(c, c.ecx);  // 0061E7C1 push ecx
    CallAt(c, R32(0x922B90u), 0x0061E7C8);  // 0061E7C2 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 0061E7C8 add eax, 0x32
    W32(c.esp + 0x14u, c.eax);  // 0061E7CB mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x20u);  // 0061E7CF mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0061E7D3 add esp, 0x04
    if (c.ebp < c.eax) {  // 0061E7D8 jnb 0x0061E7E3
        c.edx = R32(c.esp + 0x14u);  // 0061E7DA mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 0061E7DE lea eax, [edi+edx*1]
        goto loc_0061E7F8;  // 0061E7E1 jmp 0x0061E7F8
    }
    c.eax = c.esi + 0x3u;  // 0061E7E3 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0061E7E6 push eax
    Push(c, c.esi);  // 0061E7E7 push esi
    c.ecx = c.esp + 0x1Cu;  // 0061E7E8 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0061E7F1);  // 0061E7EC call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 0061E7F1 mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 0061E7F5 lea eax, [edi+ecx*1]
loc_0061E7F8:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0061E7F8 fild [esp+0x10]
    c.eax = R32(c.eax);  // 0061E7FC mov eax, [eax]
    c.edx = c.esp + 0x20u;  // 0061E7FE lea edx, [esp+0x20]
    Push(c, c.edx);  // 0061E802 push edx
    FstpF(c, c.esp + 0x14u);  // 0061E803 fstp [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 0061E807 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 0061E80B push ecx
    Push(c, c.eax);  // 0061E80C push eax
    CallAt(c, R32(0x922558u), 0x0061E813);  // 0061E80D call [0x00922558]
    Push(c, 0x3FC00000u);  // 0061E813 push 0x3FC00000
    Push(c, 0x3DCCCCCDu);  // 0061E818 push 0x3DCCCCCD
    CallAt(c, R32(0x922238u), 0x0061E823);  // 0061E81D call [0x00922238]
    FstpF(c, c.esp + 0x10u);  // 0061E823 fstp [esp+0x10]
    c.esp = c.esp + 0x10u;  // 0061E827 add esp, 0x10
    CallAt(c, 0x0011E4F0, 0x0061E82F);  // 0061E82A call 0x0011E4F0
    c.ecx = R32(c.esp + 0x20u);  // 0061E82F mov ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0061E833 add esp, 0x04
    c.esi = c.esi + 1u;  // 0061E836 inc esi
    c.eax = 0u;  // 0061E837 xor eax, eax
    c.edi = c.edi + 0x4u;  // 0061E839 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0061E83C lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0061E841 setl al
    if (c.eax != c.ebx) goto loc_0061E750;  // 0061E846 jnz 0x0061E750
    c.edi = Pop(c);  // 0061E84C pop edi
    c.esi = Pop(c);  // 0061E84D pop esi
    c.ebp = Pop(c);  // 0061E84E pop ebp
loc_0061E84F:
    c.eax = R32(c.esp + 0x8u);  // 0061E84F mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0061E855 mov dword ptr [esp+0x34], 0xFFFFFFFF
    c.ebx = Pop(c);  // 0061E85D pop ebx
    if (ua != ub) {  // 0061E85E jz 0x0061E869
        Push(c, c.eax);  // 0061E860 push eax
        CallAt(c, 0x002F5E10, 0x0061E866);  // 0061E861 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0061E866 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 0061E869 mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 0061E86D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 0061E874 add esp, 0x34
    return Ret(c);  // 0061E877 ret
}

// BroLvl_piano_lupo_WaitNotify_6207F0 (006207F0): the texts ev5_medic, finished spawning; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName; the script interface's 0x9221C4, 0x922520, 0x922928, 0x92216C, 0x9221A4; an SEH frame
void BroLvl_piano_lupo_WaitNotify_6207F0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006207F0 push 0xFFFFFFFF
    Push(c, 0x354E0Cu);  // 006207F2 push 0x354E0C
    c.eax = R32(c.fs_base);  // 006207F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006207FD push eax
    W32(c.fs_base, c.esp);  // 006207FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00620805 push ecx
    Push(c, c.esi);  // 00620806 push esi
    Push(c, 0x810488u);  // 00620807 push 0x810488
    c.ecx = c.esp + 0x8u;  // 0062080C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00620815);  // 00620810 call 0x0011EB50
    Push(c, 0x0u);  // 00620815 push 0x00
    Push(c, 0x0u);  // 00620817 push 0x00
    Push(c, 0x0u);  // 00620819 push 0x00
    c.eax = c.esp + 0x10u;  // 0062081B lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0062081F push 0xD786B4C
    Push(c, c.eax);  // 00620824 push eax
    W32(c.esp + 0x24u, 0x0u);  // 00620825 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x00620833);  // 0062082D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00620833 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00620836 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0062083A mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0062083C mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00620849);  // 00620844 call 0x0011D640
    Push(c, 0x0u);  // 00620849 push 0x00
    Push(c, c.esi);  // 0062084B push esi
    CallAt(c, R32(0x922520u), 0x00620852);  // 0062084C call [0x00922520]
    c.ecx = R32(0x921F04u);  // 00620852 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00620858 add esp, 0x08
    W32(c.ecx + 0x958u, c.eax);  // 0062085B mov [ecx+0x958], eax
    c.edx = R32(0x921F04u);  // 00620861 mov edx, [0x00921F04]
    Push(c, 0x7F6000u);  // 00620867 push 0x7F6000
    Push(c, c.ecx);  // 0062086C push ecx
    c.ecx = R32(c.edx + 0x958u);  // 0062086D mov ecx, [edx+0x958]
    c.eax = c.esp;  // 00620873 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00620875 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00620879 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00620880);  // 0062087B call 0x0011E750
    c.edx = R32(0x921F04u);  // 00620880 mov edx, [0x00921F04]
    c.esi = R32(c.edx + 0x958u);  // 00620886 mov esi, [edx+0x958]
    Push(c, 0xCu);  // 0062088C push 0x0C
    CallAt(c, R32(0x922928u), 0x00620894);  // 0062088E call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00620894 add esp, 0x0C
    if (c.eax != 0) {  // 00620899 jz 0x006208AD
        W32(c.eax, 0x7F5BA0u);  // 0062089B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x613E30u);  // 006208A1 mov dword ptr [eax+0x04], 0x613E30
        W32(c.eax + 0x8u, c.esi);  // 006208A8 mov [eax+0x08], esi
        goto loc_006208AF;  // 006208AB jmp 0x006208AF
    }
    c.eax = 0u;  // 006208AD xor eax, eax
loc_006208AF:
    Push(c, 0x0u);  // 006208AF push 0x00
    Push(c, c.eax);  // 006208B1 push eax
    Push(c, c.esi);  // 006208B2 push esi
    Push(c, 0x0u);  // 006208B3 push 0x00
    Push(c, 0x0u);  // 006208B5 push 0x00
    Push(c, 0x0u);  // 006208B7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006208BF);  // 006208B9 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006208BF mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006208C4 add esp, 0x18
    if (c.eax != 0) {  // 006208C9 jz 0x006208D0
        c.eax = c.eax + 0x4u;  // 006208CB add eax, 0x04
        goto loc_006208D2;  // 006208CE jmp 0x006208D2
    }
    c.eax = 0u;  // 006208D0 xor eax, eax
loc_006208D2:
    c.esi = R32(c.eax);  // 006208D2 mov esi, [eax]
    Push(c, 0xCu);  // 006208D4 push 0x0C
    CallAt(c, R32(0x922928u), 0x006208DC);  // 006208D6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006208DC add esp, 0x04
    if (c.eax != 0) {  // 006208E1 jz 0x006208F5
        W32(c.eax, 0x7F5BA0u);  // 006208E3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60F8C0u);  // 006208E9 mov dword ptr [eax+0x04], 0x60F8C0
        W32(c.eax + 0x8u, c.esi);  // 006208F0 mov [eax+0x08], esi
        goto loc_006208F7;  // 006208F3 jmp 0x006208F7
    }
    c.eax = 0u;  // 006208F5 xor eax, eax
loc_006208F7:
    Push(c, 0x0u);  // 006208F7 push 0x00
    Push(c, c.eax);  // 006208F9 push eax
    Push(c, c.esi);  // 006208FA push esi
    Push(c, 0x0u);  // 006208FB push 0x00
    Push(c, 0x0u);  // 006208FD push 0x00
    Push(c, 0x0u);  // 006208FF push 0x00
    CallAt(c, R32(0x92216Cu), 0x00620907);  // 00620901 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00620907 mov eax, [0x00921F04]
    c.esi = R32(c.eax + 0x958u);  // 0062090C mov esi, [eax+0x958]
    Push(c, 0xCu);  // 00620912 push 0x0C
    CallAt(c, R32(0x922928u), 0x0062091A);  // 00620914 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0062091A add esp, 0x1C
    if (c.eax != 0) {  // 0062091F jz 0x00620933
        W32(c.eax, 0x7F5BA0u);  // 00620921 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60F950u);  // 00620927 mov dword ptr [eax+0x04], 0x60F950
        W32(c.eax + 0x8u, c.esi);  // 0062092E mov [eax+0x08], esi
        goto loc_00620935;  // 00620931 jmp 0x00620935
    }
    c.eax = 0u;  // 00620933 xor eax, eax
loc_00620935:
    Push(c, 0x0u);  // 00620935 push 0x00
    Push(c, c.eax);  // 00620937 push eax
    Push(c, c.esi);  // 00620938 push esi
    Push(c, 0x0u);  // 00620939 push 0x00
    Push(c, 0x0u);  // 0062093B push 0x00
    Push(c, 0x0u);  // 0062093D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00620945);  // 0062093F call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00620945 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0062094A add esp, 0x18
    if (c.eax != 0) {  // 0062094F jz 0x00620956
        c.eax = c.eax + 0x4u;  // 00620951 add eax, 0x04
        goto loc_00620958;  // 00620954 jmp 0x00620958
    }
    c.eax = 0u;  // 00620956 xor eax, eax
loc_00620958:
    c.ecx = R32(c.eax);  // 00620958 mov ecx, [eax]
    Push(c, 0xC5377526u);  // 0062095A push 0xC5377526
    Push(c, c.ecx);  // 0062095F push ecx
    CallAt(c, R32(0x9221A4u), 0x00620966);  // 00620960 call [0x009221A4]
    c.ecx = R32(c.esp + 0x10u);  // 00620966 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x8u;  // 0062096A add esp, 0x08
    W32(c.fs_base, c.ecx);  // 0062096D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00620974 pop esi
    c.esp = c.esp + 0x10u;  // 00620975 add esp, 0x10
    return Ret(c);  // 00620978 ret
}

// BroLvl_piano_lupo_Ev8BunkerTouchTriggers_WaitLoop_623890 (00623890): a piece of BroLvl_piano_lupo_Ev8BunkerTouchTriggers (+0x910); the texts goal; calls Scr_Wait, ScrWait_NotifyName, DynArray_ReserveInt0_PROLOGUE; the script interface's 0x922188, 0x922D0C, 0x922DF4, 0x922D14, 0x922D24, 0x922710, 0x92268C, 0x922688; a loop
void BroLvl_piano_lupo_Ev8BunkerTouchTriggers_WaitLoop_623890(X86Context& c) {
    Push(c, c.ebx);  // 00623890 push ebx
    Push(c, c.esi);  // 00623891 push esi
    c.esi = R32(c.esp + 0xCu);  // 00623892 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 00623896 push edi
    Push(c, 0x6730AE8u);  // 00623897 push 0x6730AE8
    Push(c, c.esi);  // 0062389C push esi
    CallAt(c, R32(0x922188u), 0x006238A3);  // 0062389D call [0x00922188]
    Push(c, 0x3F800000u);  // 006238A3 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006238AD);  // 006238A8 call 0x0011E4F0
    Push(c, 0x47C35000u);  // 006238AD push 0x47C35000
    Push(c, c.esi);  // 006238B2 push esi
    CallAt(c, R32(0x922D0Cu), 0x006238B9);  // 006238B3 call [0x00922D0C]
    Push(c, 0x41000000u);  // 006238B9 push 0x41000000
    Push(c, c.esi);  // 006238BE push esi
    CallAt(c, R32(0x922DF4u), 0x006238C5);  // 006238BF call [0x00922DF4]
    c.ebx = 0x1u;  // 006238C5 mov ebx, 0x01
    Push(c, c.ebx);  // 006238CA push ebx
    Push(c, c.esi);  // 006238CB push esi
    CallAt(c, R32(0x922D14u), 0x006238D2);  // 006238CC call [0x00922D14]
    Push(c, 0x0u);  // 006238D2 push 0x00
    Push(c, c.esi);  // 006238D4 push esi
    CallAt(c, R32(0x922D24u), 0x006238DB);  // 006238D5 call [0x00922D24]
    Push(c, 0xC1165808u);  // 006238DB push 0xC1165808
    Push(c, 0xC1165808u);  // 006238E0 push 0xC1165808
    Push(c, 0x70B89A4u);  // 006238E5 push 0x70B89A4
    Push(c, c.esi);  // 006238EA push esi
    CallAt(c, R32(0x922710u), 0x006238F1);  // 006238EB call [0x00922710]
    Push(c, 0x41200000u);  // 006238F1 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x006238FB);  // 006238F6 call 0x0011E4F0
    c.esp = c.esp + 0x40u;  // 006238FB add esp, 0x40
    Push(c, 0x0u);  // 006238FE push 0x00
    Push(c, c.esi);  // 00623900 push esi
    CallAt(c, R32(0x922D14u), 0x00623907);  // 00623901 call [0x00922D14]
    Push(c, 0x41000000u);  // 00623907 push 0x41000000
    Push(c, c.esi);  // 0062390C push esi
    CallAt(c, R32(0x922DF4u), 0x00623913);  // 0062390D call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 00623913 add esp, 0x10
    Push(c, 0x83AD18u);  // 00623916 push 0x83AD18
    Push(c, c.ecx);  // 0062391B push ecx
    c.eax = c.esp;  // 0062391C mov eax, esp
    W32(c.eax, c.esi);  // 0062391E mov [eax], esi
    CallAt(c, 0x0011E750, 0x00623925);  // 00623920 call 0x0011E750
    Push(c, 0x41000000u);  // 00623925 push 0x41000000
    CallAt(c, 0x0011E4F0, 0x0062392F);  // 0062392A call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0062392F mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x938u);  // 00623934 mov ecx, [eax+0x938]
    c.esp = c.esp + 0xCu;  // 0062393A add esp, 0x0C
    if (c.ecx == c.ebx) goto loc_00623969;  // 0062393F jz 0x00623969
loc_00623941:
    if (R32(c.eax + 0x85Cu) == c.ebx) goto loc_006239E8;  // 00623947 jz 0x006239E8
    Push(c, 0x40000000u);  // 0062394D push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00623957);  // 00623952 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00623957 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x938u);  // 0062395C mov ecx, [eax+0x938]
    c.esp = c.esp + 0x4u;  // 00623962 add esp, 0x04
    if (c.ecx != c.ebx) goto loc_00623941;  // 00623967 jnz 0x00623941
loc_00623969:
    if (uint32_t(R8(c.eax + 0x935u)) != (c.ebx & 0xFF)) goto loc_00623985;  // 0062396F jnz 0x00623985
loc_00623971:
    c.eax = R32(0x921F18u);  // 00623971 mov eax, [0x00921F18]
    Push(c, c.eax);  // 00623976 push eax
    Push(c, c.esi);  // 00623977 push esi
    CallAt(c, R32(0x92268Cu), 0x0062397E);  // 00623978 call [0x0092268C]
    c.esp = c.esp + 0x8u;  // 0062397E add esp, 0x08
    c.edi = Pop(c);  // 00623981 pop edi
    c.esi = Pop(c);  // 00623982 pop esi
    c.ebx = Pop(c);  // 00623983 pop ebx
    return Ret(c);  // 00623984 ret
loc_00623985:
    c.edi = R32(c.eax + 0x8BCu);  // 00623985 mov edi, [eax+0x8BC]
    c.ebx = c.eax + 0x924u;  // 0062398B lea ebx, [eax+0x924]
    if (c.edi >= R32(c.ebx + 0x8u)) {  // 00623994 jb 0x006239A5
        c.edx = c.edi + 0x4u;  // 00623996 lea edx, [edi+0x04]
        Push(c, c.edx);  // 00623999 push edx
        c.eax = c.edi + 0x1u;  // 0062399A lea eax, [edi+0x01]
        Push(c, c.eax);  // 0062399D push eax
        c.ecx = c.ebx;  // 0062399E mov ecx, ebx
        CallAt(c, 0x0045D480, 0x006239A5);  // 006239A0 call 0x0045D480
    }
    c.ecx = R32(c.ebx);  // 006239A5 mov ecx, [ebx]
    c.eax = c.ecx + c.edi * 4;  // 006239A7 lea eax, [ecx+edi*4]
    Push(c, c.eax);  // 006239AA push eax
    Push(c, c.esi);  // 006239AB push esi
    CallAt(c, R32(0x922688u), 0x006239B2);  // 006239AC call [0x00922688]
    c.eax = R32(0x921F04u);  // 006239B2 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x8BCu);  // 006239B7 mov ecx, [eax+0x8BC]
    c.esp = c.esp + 0x8u;  // 006239BD add esp, 0x08
    c.ecx = c.ecx + 1u;  // 006239C0 inc ecx
    W32(c.eax + 0x8BCu, c.ecx);  // 006239C1 mov [eax+0x8BC], ecx
    c.eax = R32(0x921F04u);  // 006239C7 mov eax, [0x00921F04]
    c.edx = R32(c.eax + 0x8BCu);  // 006239CC mov edx, [eax+0x8BC]
    if (int32_t(c.edx) < int32_t(R32(c.eax + 0x92Cu))) goto loc_00623A4F;  // 006239D8 jl 0x00623A4F
    W32(c.eax + 0x8BCu, 0x0u);  // 006239DA mov dword ptr [eax+0x8BC], 0x00
    c.edi = Pop(c);  // 006239E4 pop edi
    c.esi = Pop(c);  // 006239E5 pop esi
    c.ebx = Pop(c);  // 006239E6 pop ebx
    return Ret(c);  // 006239E7 ret
loc_006239E8:
    if (uint32_t(R8(c.eax + 0x935u)) == (c.ebx & 0xFF)) goto loc_00623971;  // 006239EE jz 0x00623971
    c.edi = R32(c.eax + 0x954u);  // 006239F0 mov edi, [eax+0x954]
    c.ebx = c.eax + 0x898u;  // 006239F6 lea ebx, [eax+0x898]
    if (c.edi >= R32(c.ebx + 0x8u)) {  // 006239FF jb 0x00623A10
        c.edx = c.edi + 0x4u;  // 00623A01 lea edx, [edi+0x04]
        Push(c, c.edx);  // 00623A04 push edx
        c.eax = c.edi + 0x1u;  // 00623A05 lea eax, [edi+0x01]
        Push(c, c.eax);  // 00623A08 push eax
        c.ecx = c.ebx;  // 00623A09 mov ecx, ebx
        CallAt(c, 0x0045D480, 0x00623A10);  // 00623A0B call 0x0045D480
    }
    c.ecx = R32(c.ebx);  // 00623A10 mov ecx, [ebx]
    c.eax = c.ecx + c.edi * 4;  // 00623A12 lea eax, [ecx+edi*4]
    Push(c, c.eax);  // 00623A15 push eax
    Push(c, c.esi);  // 00623A16 push esi
    CallAt(c, R32(0x922688u), 0x00623A1D);  // 00623A17 call [0x00922688]
    c.eax = R32(0x921F04u);  // 00623A1D mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x954u);  // 00623A22 mov ecx, [eax+0x954]
    c.esp = c.esp + 0x8u;  // 00623A28 add esp, 0x08
    c.ecx = c.ecx + 1u;  // 00623A2B inc ecx
    W32(c.eax + 0x954u, c.ecx);  // 00623A2C mov [eax+0x954], ecx
    c.eax = R32(0x921F04u);  // 00623A32 mov eax, [0x00921F04]
    c.edx = R32(c.eax + 0x954u);  // 00623A37 mov edx, [eax+0x954]
    if (int32_t(c.edx) < int32_t(R32(c.eax + 0x8A0u))) goto loc_00623A4F;  // 00623A43 jl 0x00623A4F
    W32(c.eax + 0x954u, 0x0u);  // 00623A45 mov dword ptr [eax+0x954], 0x00
loc_00623A4F:
    c.edi = Pop(c);  // 00623A4F pop edi
    c.esi = Pop(c);  // 00623A50 pop esi
    c.ebx = Pop(c);  // 00623A51 pop ebx
    return Ret(c);  // 00623A52 ret
}

// BroLvl_piano_lupo_SpawnPassengers_WaitLoop_62BD29 (0062BD29): a piece of BroLvl_piano_lupo_SpawnPassengers (+0xB19); the texts ev5_mg1_spawner, finished spawning, ev_mg1_guy; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, ScriptString_Copy; the script interface's 0x9221C4, 0x922B8C, 0x922220, 0x922520, 0x922DF4, 0x922D0C, 0x922B54, 0x922710, 0x922928, 0x92216C; a loop
void BroLvl_piano_lupo_SpawnPassengers_WaitLoop_62BD29(X86Context& c) {
    c.esp = c.esp;  // 0062BD29 lea esp, [esp]
loc_0062BD30:
    c.eax = R32(0x921F04u);  // 0062BD30 mov eax, [0x00921F04]
    if (uint32_t(R8(c.eax + 0x994u)) != (c.ebx & 0xFF)) {  // 0062BD3B jz 0x0062BD45
        if (uint32_t(R8(c.eax + 0x934u)) != (c.ebx & 0xFF)) goto loc_0062BD54;  // 0062BD43 jnz 0x0062BD54
    }
    Push(c, 0x3F000000u);  // 0062BD45 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0062BD4F);  // 0062BD4A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0062BD4F add esp, 0x04
    goto loc_0062BD30;  // 0062BD52 jmp 0x0062BD30
loc_0062BD54:
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x91Cu)));  // 0062BD54 cvtsi2ss xmm0, [eax+0x91C]
    Push(c, c.ecx);  // 0062BD5C push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0062BD5D movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0062BD67);  // 0062BD62 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0062BD67 add esp, 0x04
    Push(c, 0x810DDCu);  // 0062BD6A push 0x810DDC
    c.ecx = c.esp + 0xCu;  // 0062BD6F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0062BD78);  // 0062BD73 call 0x0011EB50
    Push(c, 0x0u);  // 0062BD78 push 0x00
    Push(c, 0x0u);  // 0062BD7A push 0x00
    Push(c, 0x0u);  // 0062BD7C push 0x00
    c.ecx = c.esp + 0x14u;  // 0062BD7E lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0062BD82 push 0xD786B4C
    Push(c, c.ecx);  // 0062BD87 push ecx
    W32(c.esp + 0x2Cu, 0x0u);  // 0062BD88 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0062BD96);  // 0062BD90 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0062BD96 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0062BD99 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0062BD9D mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0062BD9F mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062BDAC);  // 0062BDA7 call 0x0011D640
    Push(c, 0x32u);  // 0062BDAC push 0x32
    Push(c, c.esi);  // 0062BDAE push esi
    CallAt(c, R32(0x922B8Cu), 0x0062BDB5);  // 0062BDAF call [0x00922B8C]
    Push(c, c.esi);  // 0062BDB5 push esi
    CallAt(c, R32(0x922220u), 0x0062BDBC);  // 0062BDB6 call [0x00922220]
    c.esp = c.esp + 0xCu;  // 0062BDBC add esp, 0x0C
    if (c.eax != 0) goto loc_0062BED6;  // 0062BDC1 jnz 0x0062BED6
    Push(c, c.eax);  // 0062BDC7 push eax
    Push(c, c.esi);  // 0062BDC8 push esi
    CallAt(c, R32(0x922520u), 0x0062BDCF);  // 0062BDC9 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0062BDCF add esp, 0x08
    Push(c, 0x7F6000u);  // 0062BDD2 push 0x7F6000
    Push(c, c.ecx);  // 0062BDD7 push ecx
    c.esi = c.eax;  // 0062BDD8 mov esi, eax
    c.eax = c.esp;  // 0062BDDA mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0062BDDC mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0062BDE0 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0062BDE7);  // 0062BDE2 call 0x0011E750
    Push(c, 0x40800000u);  // 0062BDE7 push 0x40800000
    Push(c, c.esi);  // 0062BDEC push esi
    CallAt(c, R32(0x922DF4u), 0x0062BDF3);  // 0062BDED call [0x00922DF4]
    Push(c, 0x461C4000u);  // 0062BDF3 push 0x461C4000
    Push(c, c.esi);  // 0062BDF8 push esi
    CallAt(c, R32(0x922D0Cu), 0x0062BDFF);  // 0062BDF9 call [0x00922D0C]
    c.esp = c.esp + 0x18u;  // 0062BDFF add esp, 0x18
    Push(c, 0x810DD0u);  // 0062BE02 push 0x810DD0
    c.ecx = c.esp + 0xCu;  // 0062BE07 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0062BE10);  // 0062BE0B call 0x0011EB50
    Push(c, c.ecx);  // 0062BE10 push ecx
    c.edx = c.esp + 0xCu;  // 0062BE11 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 0062BE15 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0062BE17 mov [esp+0x10], esp
    Push(c, c.edx);  // 0062BE1B push edx
    W32(c.esp + 0x20u, c.ebx);  // 0062BE1C mov [esp+0x20], ebx
    CallAt(c, 0x0011D5E0, 0x0062BE25);  // 0062BE20 call 0x0011D5E0
    Push(c, c.esi);  // 0062BE25 push esi
    CallAt(c, R32(0x922B54u), 0x0062BE2C);  // 0062BE26 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0062BE2C add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0062BE2F lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0062BE33 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062BE40);  // 0062BE3B call 0x0011D640
    Push(c, 0x70B89A4u);  // 0062BE40 push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0062BE45 push 0x70B89A4
    Push(c, 0x70B89A4u);  // 0062BE4A push 0x70B89A4
    Push(c, c.esi);  // 0062BE4F push esi
    CallAt(c, R32(0x922710u), 0x0062BE56);  // 0062BE50 call [0x00922710]
    c.eax = R32(0x921F04u);  // 0062BE56 mov eax, [0x00921F04]
    W32(c.eax + 0x964u, c.esi);  // 0062BE5B mov [eax+0x964], esi
    c.ecx = R32(0x921F04u);  // 0062BE61 mov ecx, [0x00921F04]
    Push(c, 0xCu);  // 0062BE67 push 0x0C
    W8(c.ecx + 0x994u, uint8_t((c.ebx & 0xFF)));  // 0062BE69 mov byte ptr [ecx+0x994], bl
    CallAt(c, R32(0x922928u), 0x0062BE75);  // 0062BE6F call [0x00922928]
    c.esp = c.esp + 0x14u;  // 0062BE75 add esp, 0x14
    if (c.eax != 0) {  // 0062BE7A jz 0x0062BE8E
        W32(c.eax, 0x7F5BA0u);  // 0062BE7C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60F2D0u);  // 0062BE82 mov dword ptr [eax+0x04], 0x60F2D0
        W32(c.eax + 0x8u, c.esi);  // 0062BE89 mov [eax+0x08], esi
        goto loc_0062BE90;  // 0062BE8C jmp 0x0062BE90
    }
    c.eax = 0u;  // 0062BE8E xor eax, eax
loc_0062BE90:
    Push(c, 0x0u);  // 0062BE90 push 0x00
    Push(c, c.eax);  // 0062BE92 push eax
    Push(c, c.esi);  // 0062BE93 push esi
    Push(c, 0x0u);  // 0062BE94 push 0x00
    Push(c, 0x0u);  // 0062BE96 push 0x00
    Push(c, 0x0u);  // 0062BE98 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062BEA0);  // 0062BE9A call [0x0092216C]
    Push(c, 0xCu);  // 0062BEA0 push 0x0C
    CallAt(c, R32(0x922928u), 0x0062BEA8);  // 0062BEA2 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0062BEA8 add esp, 0x1C
    if (c.eax != 0) {  // 0062BEAD jz 0x0062BEC1
        W32(c.eax, 0x7F5BA0u);  // 0062BEAF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x620DA0u);  // 0062BEB5 mov dword ptr [eax+0x04], 0x620DA0
        W32(c.eax + 0x8u, c.esi);  // 0062BEBC mov [eax+0x08], esi
        goto loc_0062BEC3;  // 0062BEBF jmp 0x0062BEC3
    }
    c.eax = 0u;  // 0062BEC1 xor eax, eax
loc_0062BEC3:
    Push(c, 0x0u);  // 0062BEC3 push 0x00
    Push(c, c.eax);  // 0062BEC5 push eax
    Push(c, c.esi);  // 0062BEC6 push esi
    Push(c, 0x0u);  // 0062BEC7 push 0x00
    Push(c, 0x0u);  // 0062BEC9 push 0x00
    Push(c, 0x0u);  // 0062BECB push 0x00
    CallAt(c, R32(0x92216Cu), 0x0062BED3);  // 0062BECD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0062BED3 add esp, 0x18
loc_0062BED6:
    c.ecx = R32(c.esp + 0x10u);  // 0062BED6 mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 0062BEDA pop esi
    W32(c.fs_base, c.ecx);  // 0062BEDB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062BEE2 pop ebx
    c.esp = c.esp + 0x14u;  // 0062BEE3 add esp, 0x14
    return Ret(c);  // 0062BEE6 ret
}

// BroLvl_piano_lupo_Ev5DeadGuy_WaitTill_6580B0 (006580B0): the texts ev5_dead_guy, script_model, c_1stInfsic_01; calls ScriptString_FromText, ScriptString_Release, StringMap_Index_PROLOGUE_461120, Scr_WaitTill; the script interface's 0x9221C4, 0x922B20, 0x9222F0, 0x9225F0, 0x922674, 0x922BA0, 0x922BA4, 0x922928, 0x92216C, 0x922540; an SEH frame
void BroLvl_piano_lupo_Ev5DeadGuy_WaitTill_6580B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006580B0 push 0xFFFFFFFF
    Push(c, 0x35822Au);  // 006580B2 push 0x35822A
    c.eax = R32(c.fs_base);  // 006580B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006580BD push eax
    W32(c.fs_base, c.esp);  // 006580BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 006580C5 sub esp, 0x1C
    Push(c, c.esi);  // 006580C8 push esi
    Push(c, c.edi);  // 006580C9 push edi
    Push(c, 0x812E80u);  // 006580CA push 0x812E80
    c.ecx = c.esp + 0xCu;  // 006580CF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006580D8);  // 006580D3 call 0x0011EB50
    Push(c, 0x0u);  // 006580D8 push 0x00
    Push(c, 0x0u);  // 006580DA push 0x00
    Push(c, 0x0u);  // 006580DC push 0x00
    c.eax = c.esp + 0x14u;  // 006580DE lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 006580E2 push 0xD786B4C
    Push(c, c.eax);  // 006580E7 push eax
    W32(c.esp + 0x40u, 0x0u);  // 006580E8 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9221C4u), 0x006580F6);  // 006580F0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006580F6 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006580F9 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 006580FD mov edi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 006580FF mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0065810C);  // 00658107 call 0x0011D640
    Push(c, 0x83AB98u);  // 0065810C push 0x83AB98
    c.ecx = c.esp + 0xCu;  // 00658111 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0065811A);  // 00658115 call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 0065811A lea ecx, [esp+0x18]
    Push(c, c.edi);  // 0065811E push edi
    Push(c, c.ecx);  // 0065811F push ecx
    W32(c.esp + 0x34u, 0x1u);  // 00658120 mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x922B20u), 0x0065812E);  // 00658128 call [0x00922B20]
    c.edx = R32(c.eax);  // 0065812E mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 00658130 mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 00658134 mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 00658137 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 0065813B mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0065813E push 0x00
    c.eax = c.esp + 0x18u;  // 00658140 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00658144 push eax
    c.ecx = c.esp + 0x18u;  // 00658145 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00658149 push ecx
    W32(c.esp + 0x28u, c.edx);  // 0065814A mov [esp+0x28], edx
    CallAt(c, R32(0x9222F0u), 0x00658154);  // 0065814E call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00658154 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00658157 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0065815B mov esi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0065815D mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0065816A);  // 00658165 call 0x0011D640
    c.ecx = R32(0x921F04u);  // 0065816A mov ecx, [0x00921F04]
    c.edx = c.esp + 0x8u;  // 00658170 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00658174 push edx
    c.ecx = c.ecx + 0x238u;  // 00658175 add ecx, 0x238
    W32(c.esp + 0xCu, 0xC324C26u);  // 0065817B mov dword ptr [esp+0x0C], 0xC324C26
    CallAt(c, 0x00461120, 0x00658188);  // 00658183 call 0x00461120
    Push(c, c.eax);  // 00658188 push eax
    Push(c, c.esi);  // 00658189 push esi
    CallAt(c, R32(0x9225F0u), 0x00658190);  // 0065818A call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 00658190 add esp, 0x08
    Push(c, 0x80CFF4u);  // 00658193 push 0x80CFF4
    c.ecx = c.esp + 0xCu;  // 00658198 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006581A1);  // 0065819C call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 006581A1 lea eax, [esp+0x08]
    Push(c, c.eax);  // 006581A5 push eax
    Push(c, c.esi);  // 006581A6 push esi
    W32(c.esp + 0x34u, 0x2u);  // 006581A7 mov dword ptr [esp+0x34], 0x02
    CallAt(c, R32(0x922674u), 0x006581B5);  // 006581AF call [0x00922674]
    c.esp = c.esp + 0x8u;  // 006581B5 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 006581B8 lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 006581BC mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006581C9);  // 006581C4 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006581C9 lea ecx, [esp+0x18]
    Push(c, c.edi);  // 006581CD push edi
    Push(c, c.ecx);  // 006581CE push ecx
    CallAt(c, R32(0x922BA0u), 0x006581D5);  // 006581CF call [0x00922BA0]
    Push(c, c.ecx);  // 006581D5 push ecx
    c.ecx = R32(c.eax);  // 006581D6 mov ecx, [eax]
    c.edx = c.esp;  // 006581D8 mov edx, esp
    W32(c.edx, c.ecx);  // 006581DA mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 006581DC mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006581DF mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 006581E2 mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 006581E5 mov [edx+0x08], eax
    Push(c, c.esi);  // 006581E8 push esi
    CallAt(c, R32(0x922BA4u), 0x006581EF);  // 006581E9 call [0x00922BA4]
    Push(c, 0xCu);  // 006581EF push 0x0C
    CallAt(c, R32(0x922928u), 0x006581F7);  // 006581F1 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 006581F7 add esp, 0x14
    if (c.eax != 0) {  // 006581FC jz 0x00658210
        W32(c.eax, 0x7F5BA0u);  // 006581FE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x64C920u);  // 00658204 mov dword ptr [eax+0x04], 0x64C920
        W32(c.eax + 0x8u, c.esi);  // 0065820B mov [eax+0x08], esi
        goto loc_00658212;  // 0065820E jmp 0x00658212
    }
    c.eax = 0u;  // 00658210 xor eax, eax
loc_00658212:
    Push(c, 0x0u);  // 00658212 push 0x00
    Push(c, c.eax);  // 00658214 push eax
    Push(c, c.esi);  // 00658215 push esi
    Push(c, 0x0u);  // 00658216 push 0x00
    Push(c, 0x0u);  // 00658218 push 0x00
    Push(c, 0x0u);  // 0065821A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00658222);  // 0065821C call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00658222 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00658227 add esp, 0x18
    if (c.eax != 0) {  // 0065822C jz 0x00658233
        c.ecx = c.eax + 0x4u;  // 0065822E lea ecx, [eax+0x04]
        goto loc_00658235;  // 00658231 jmp 0x00658235
    }
    c.ecx = 0u;  // 00658233 xor ecx, ecx
loc_00658235:
    c.eax = 0xEB5AB27Bu;  // 00658235 mov eax, 0xEB5AB27B
    Push(c, c.eax);  // 0065823A push eax
    Push(c, c.ecx);  // 0065823B push ecx
    c.ecx = R32(c.ecx);  // 0065823C mov ecx, [ecx]
    c.eax = c.esp;  // 0065823E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00658240 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00658244 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0065824B);  // 00658246 call 0x0011E570
    Push(c, c.esi);  // 0065824B push esi
    CallAt(c, R32(0x922540u), 0x00658252);  // 0065824C call [0x00922540]
    c.ecx = R32(c.esp + 0x30u);  // 00658252 mov ecx, [esp+0x30]
    c.esp = c.esp + 0xCu;  // 00658256 add esp, 0x0C
    c.edi = Pop(c);  // 00658259 pop edi
    W32(c.fs_base, c.ecx);  // 0065825A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00658261 pop esi
    c.esp = c.esp + 0x28u;  // 00658262 add esp, 0x28
    return Ret(c);  // 00658265 ret
}

// BroLvl_piano_lupo_Ev2VehicleDrivers_WaitLoop_65A110 (0065A110): the texts ev2_jeep3, ev2_jeep1, ev2_jeep2, tag_driver, ev2_truck1; calls ScriptString_FromText, Scr_StartThread_ent_str_f_f_PIANLUPO_660120, ScriptString_Release, Scr_StartThread_ent_str_f_f_PIANLUPO_6601B0, Scr_Wait; a loop; an SEH frame
void BroLvl_piano_lupo_Ev2VehicleDrivers_WaitLoop_65A110(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0065A110 push 0xFFFFFFFF
    Push(c, 0x358408u);  // 0065A112 push 0x358408
    c.eax = R32(c.fs_base);  // 0065A117 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0065A11D push eax
    W32(c.fs_base, c.esp);  // 0065A11E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0065A125 sub esp, 0x14
    Push(c, c.ebx);  // 0065A128 push ebx
    Push(c, c.esi);  // 0065A129 push esi
    Push(c, c.edi);  // 0065A12A push edi
    Push(c, 0x813118u);  // 0065A12B push 0x813118
    c.ecx = c.esp + 0x14u;  // 0065A130 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065A139);  // 0065A134 call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 0065A139 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0065A13D push ecx
    Push(c, c.eax);  // 0065A13E push eax
    c.eax = R32(0x921F04u);  // 0065A13F mov eax, [0x00921F04]
    c.edx = c.eax + 0x948u;  // 0065A144 lea edx, [eax+0x948]
    c.eax = R32(c.eax + 0x880u);  // 0065A14A mov eax, [eax+0x880]
    Push(c, c.edx);  // 0065A150 push edx
    Push(c, c.ecx);  // 0065A151 push ecx
    c.ecx = c.esp;  // 0065A152 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0065A154 mov [esp+0x2C], esp
    Push(c, 0x657C50u);  // 0065A158 push 0x657C50
    Push(c, 0x0u);  // 0065A15D push 0x00
    Push(c, 0x0u);  // 0065A15F push 0x00
    Push(c, 0x0u);  // 0065A161 push 0x00
    Push(c, 0x0u);  // 0065A163 push 0x00
    W32(c.esp + 0x4Cu, 0x0u);  // 0065A165 mov dword ptr [esp+0x4C], 0x00
    W32(c.esp + 0x30u, 0x26C750FBu);  // 0065A16D mov dword ptr [esp+0x30], 0x26C750FB
    W32(c.ecx, c.eax);  // 0065A175 mov [ecx], eax
    CallAt(c, 0x00660120, 0x0065A17C);  // 0065A177 call 0x00660120
    c.edi = c.edi | 0xFFFFFFFFu;  // 0065A17C or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x24u;  // 0065A17F add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 0065A182 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 0065A186 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0065A18F);  // 0065A18A call 0x0011D640
    Push(c, 0x81310Cu);  // 0065A18F push 0x81310C
    c.ecx = c.esp + 0x10u;  // 0065A194 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0065A19D);  // 0065A198 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0065A19D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0065A1A1 push ecx
    Push(c, c.eax);  // 0065A1A2 push eax
    c.eax = R32(0x921F04u);  // 0065A1A3 mov eax, [0x00921F04]
    c.edx = c.eax + 0x948u;  // 0065A1A8 lea edx, [eax+0x948]
    c.eax = R32(c.eax + 0x854u);  // 0065A1AE mov eax, [eax+0x854]
    Push(c, c.edx);  // 0065A1B4 push edx
    Push(c, c.ecx);  // 0065A1B5 push ecx
    c.ecx = c.esp;  // 0065A1B6 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0065A1B8 mov [esp+0x2C], esp
    Push(c, 0x657C50u);  // 0065A1BC push 0x657C50
    Push(c, 0x0u);  // 0065A1C1 push 0x00
    Push(c, 0x0u);  // 0065A1C3 push 0x00
    Push(c, 0x0u);  // 0065A1C5 push 0x00
    Push(c, 0x0u);  // 0065A1C7 push 0x00
    W32(c.esp + 0x4Cu, 0x1u);  // 0065A1C9 mov dword ptr [esp+0x4C], 0x01
    W32(c.esp + 0x34u, 0xCC200ADEu);  // 0065A1D1 mov dword ptr [esp+0x34], 0xCC200ADE
    W32(c.ecx, c.eax);  // 0065A1D9 mov [ecx], eax
    CallAt(c, 0x00660120, 0x0065A1E0);  // 0065A1DB call 0x00660120
    c.esp = c.esp + 0x24u;  // 0065A1E0 add esp, 0x24
    c.ecx = c.esp + 0xCu;  // 0065A1E3 lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.edi);  // 0065A1E7 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0065A1F0);  // 0065A1EB call 0x0011D640
    Push(c, 0x813100u);  // 0065A1F0 push 0x813100
    c.ecx = c.esp + 0x10u;  // 0065A1F5 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0065A1FE);  // 0065A1F9 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0065A1FE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0065A202 push ecx
    Push(c, c.eax);  // 0065A203 push eax
    c.eax = R32(0x921F04u);  // 0065A204 mov eax, [0x00921F04]
    c.edx = c.eax + 0x948u;  // 0065A209 lea edx, [eax+0x948]
    c.eax = R32(c.eax + 0x8B8u);  // 0065A20F mov eax, [eax+0x8B8]
    Push(c, c.edx);  // 0065A215 push edx
    Push(c, c.ecx);  // 0065A216 push ecx
    c.ecx = c.esp;  // 0065A217 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0065A219 mov [esp+0x2C], esp
    Push(c, 0x657C50u);  // 0065A21D push 0x657C50
    Push(c, 0x0u);  // 0065A222 push 0x00
    Push(c, 0x0u);  // 0065A224 push 0x00
    Push(c, 0x0u);  // 0065A226 push 0x00
    Push(c, 0x0u);  // 0065A228 push 0x00
    W32(c.esp + 0x4Cu, 0x2u);  // 0065A22A mov dword ptr [esp+0x4C], 0x02
    W32(c.esp + 0x34u, 0x8F60E25Cu);  // 0065A232 mov dword ptr [esp+0x34], 0x8F60E25C
    W32(c.ecx, c.eax);  // 0065A23A mov [ecx], eax
    CallAt(c, 0x00660120, 0x0065A241);  // 0065A23C call 0x00660120
    c.esp = c.esp + 0x24u;  // 0065A241 add esp, 0x24
    c.ecx = c.esp + 0xCu;  // 0065A244 lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.edi);  // 0065A248 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0065A251);  // 0065A24C call 0x0011D640
    Push(c, 0x7F5C28u);  // 0065A251 push 0x7F5C28
    c.ecx = c.esp + 0x1Cu;  // 0065A256 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0065A25F);  // 0065A25A call 0x0011EB50
    c.esi = c.eax;  // 0065A25F mov esi, eax
    c.ebx = 0x3u;  // 0065A261 mov ebx, 0x03
    Push(c, 0x8130F4u);  // 0065A266 push 0x8130F4
    c.ecx = c.esp + 0x18u;  // 0065A26B lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 0065A26F mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x0065A278);  // 0065A273 call 0x0011EB50
    Push(c, c.esi);  // 0065A278 push esi
    Push(c, c.eax);  // 0065A279 push eax
    c.eax = R32(0x921F04u);  // 0065A27A mov eax, [0x00921F04]
    c.edx = R32(c.eax + 0x960u);  // 0065A27F mov edx, [eax+0x960]
    c.ecx = c.eax + 0x990u;  // 0065A285 lea ecx, [eax+0x990]
    Push(c, c.ecx);  // 0065A28B push ecx
    Push(c, c.ecx);  // 0065A28C push ecx
    c.ecx = c.esp;  // 0065A28D mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0065A28F mov [esp+0x2C], esp
    Push(c, 0x64C4E0u);  // 0065A293 push 0x64C4E0
    Push(c, 0x0u);  // 0065A298 push 0x00
    Push(c, 0x0u);  // 0065A29A push 0x00
    Push(c, 0x0u);  // 0065A29C push 0x00
    Push(c, 0x0u);  // 0065A29E push 0x00
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 0065A2A0 mov byte ptr [esp+0x4C], 0x04
    W32(c.ecx, c.edx);  // 0065A2A5 mov [ecx], edx
    CallAt(c, 0x006601B0, 0x0065A2AC);  // 0065A2A7 call 0x006601B0
    c.esp = c.esp + 0x24u;  // 0065A2AC add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 0065A2AF lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0065A2B3 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0065A2BC);  // 0065A2B7 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0065A2BC lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.edi);  // 0065A2C0 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0065A2C9);  // 0065A2C4 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0065A2C9 mov eax, [0x00921F04]
    if (int32_t(R32(c.eax + 0x944u)) >= int32_t(c.ebx)) goto loc_0065A2F3;  // 0065A2D4 jnl 0x0065A2F3
loc_0065A2D6:
    Push(c, 0x3F000000u);  // 0065A2D6 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0065A2E0);  // 0065A2DB call 0x0011E4F0
    c.ecx = R32(0x921F04u);  // 0065A2E0 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x944u);  // 0065A2E6 mov eax, [ecx+0x944]
    c.esp = c.esp + 0x4u;  // 0065A2EC add esp, 0x04
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_0065A2D6;  // 0065A2F1 jl 0x0065A2D6
loc_0065A2F3:
    c.ecx = R32(c.esp + 0x20u);  // 0065A2F3 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 0065A2F7 pop edi
    c.esi = Pop(c);  // 0065A2F8 pop esi
    W32(c.fs_base, c.ecx);  // 0065A2F9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0065A300 pop ebx
    c.esp = c.esp + 0x20u;  // 0065A301 add esp, 0x20
    return Ret(c);  // 0065A304 ret
}

// BroLvl_pianlupo_Event9cScene_WaitTill_620B90 (00620B90): a piece of BroLvl_gela_Event9cScene (+0xF30); the texts animdone; calls Scr_WaitTill, ScrField_Slot_B6ABDC5E, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrWait_NotifyName; the script interface's 0x922570, 0x922210, 0x92261C, 0x922620, 0x92250C, 0x9224C0, 0x922688 (the same code as BroLvl_gela_Event9cScene_WaitTill_5D3F70, 0x005D3F70, of GELA)
void BroLvl_pianlupo_Event9cScene_WaitTill_620B90(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921F04u);  // 00620B90 mov eax, [0x00921F04]
    c.esp = c.esp - 0x24u;  // 00620B95 sub esp, 0x24
    ua = c.eax;
    Push(c, c.esi);  // 00620B9A push esi
    Push(c, c.edi);  // 00620B9B push edi
    if (ua != 0) {  // 00620B9C jz 0x00620BA3
        c.ecx = c.eax + 0x4u;  // 00620B9E lea ecx, [eax+0x04]
        goto loc_00620BA5;  // 00620BA1 jmp 0x00620BA5
    }
    c.ecx = 0u;  // 00620BA3 xor ecx, ecx
loc_00620BA5:
    c.eax = 0x13667E49u;  // 00620BA5 mov eax, 0x13667E49
    Push(c, c.eax);  // 00620BAA push eax
    Push(c, c.ecx);  // 00620BAB push ecx
    c.ecx = R32(c.ecx);  // 00620BAC mov ecx, [ecx]
    c.eax = c.esp;  // 00620BAE mov eax, esp
    W32(c.eax, c.ecx);  // 00620BB0 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00620BB7);  // 00620BB2 call 0x0011E570
    c.edi = R32(c.esp + 0x3Cu);  // 00620BB7 mov edi, [esp+0x3C]
    Push(c, c.edi);  // 00620BBB push edi
    CallAt(c, R32(0x922570u), 0x00620BC2);  // 00620BBC call [0x00922570]
    c.esi = R32(c.esp + 0x3Cu);  // 00620BC2 mov esi, [esp+0x3C]
    Push(c, c.esi);  // 00620BC6 push esi
    CallAt(c, R32(0x922210u), 0x00620BCD);  // 00620BC7 call [0x00922210]
    c.esp = c.esp + 0x10u;  // 00620BCD add esp, 0x10
    if (c.eax != 0) {  // 00620BD2 jz 0x00620D0B
        Push(c, c.ecx);  // 00620BD8 push ecx
        c.eax = c.esp;  // 00620BD9 mov eax, esp
        W32(c.eax, c.esi);  // 00620BDB mov [eax], esi
        CallAt(c, 0x0012AD40, 0x00620BE2);  // 00620BDD call 0x0012AD40
        LoadSS(c, 0, R32(0x922EB8u));  // 00620BE2 movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.eax);  // 00620BEA push eax
        c.edx = c.esp + 0x10u;  // 00620BEB lea edx, [esp+0x10]
        Push(c, c.edx);  // 00620BEF push edx
        Push(c, c.edi);  // 00620BF0 push edi
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00620BF1 movss [esp+0x18], xmm0
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00620BF7 movss [esp+0x1C], xmm0
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00620BFD movss [esp+0x20], xmm0
        CallAt(c, R32(0x92261Cu), 0x00620C09);  // 00620C03 call [0x0092261C]
        c.eax = R32(c.esp + 0x18u);  // 00620C09 mov eax, [esp+0x18]
        c.ecx = R32(c.esp + 0x1Cu);  // 00620C0D mov ecx, [esp+0x1C]
        c.edx = R32(c.esp + 0x20u);  // 00620C11 mov edx, [esp+0x20]
        W32(c.esp + 0x30u, c.eax);  // 00620C15 mov [esp+0x30], eax
        c.esp = c.esp + 0xCu;  // 00620C19 add esp, 0x0C
        c.eax = c.esp;  // 00620C1C mov eax, esp
        W32(c.esp + 0x28u, c.ecx);  // 00620C1E mov [esp+0x28], ecx
        W32(c.esp + 0x2Cu, c.edx);  // 00620C22 mov [esp+0x2C], edx
        W32(c.eax, c.esi);  // 00620C26 mov [eax], esi
        CallAt(c, 0x0012AD40, 0x00620C2D);  // 00620C28 call 0x0012AD40
        LoadSS(c, 0, R32(0x922EB8u));  // 00620C2D movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.eax);  // 00620C35 push eax
        c.eax = c.esp + 0x10u;  // 00620C36 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00620C3A push eax
        Push(c, c.edi);  // 00620C3B push edi
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00620C3C movss [esp+0x18], xmm0
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00620C42 movss [esp+0x1C], xmm0
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00620C48 movss [esp+0x20], xmm0
        CallAt(c, R32(0x922620u), 0x00620C54);  // 00620C4E call [0x00922620]
        c.ecx = R32(c.esp + 0x18u);  // 00620C54 mov ecx, [esp+0x18]
        c.edx = R32(c.esp + 0x1Cu);  // 00620C58 mov edx, [esp+0x1C]
        c.eax = R32(c.esp + 0x20u);  // 00620C5C mov eax, [esp+0x20]
        Push(c, c.esi);  // 00620C60 push esi
        W32(c.esp + 0x28u, c.ecx);  // 00620C61 mov [esp+0x28], ecx
        W32(c.esp + 0x2Cu, c.edx);  // 00620C65 mov [esp+0x2C], edx
        W32(c.esp + 0x30u, c.eax);  // 00620C69 mov [esp+0x30], eax
        CallAt(c, R32(0x92250Cu), 0x00620C73);  // 00620C6D call [0x0092250C]
        Push(c, c.esi);  // 00620C73 push esi
        CallAt(c, 0x0011DB20, 0x00620C79);  // 00620C74 call 0x0011DB20
        c.edi = c.eax;  // 00620C79 mov edi, eax
        c.esp = c.esp + 0x18u;  // 00620C7B add esp, 0x18
        if (c.edi == 0) {  // 00620C80 jnz 0x00620C87
            c.edi = 0x922E94u;  // 00620C82 mov edi, 0x922E94
        }
        Push(c, 0x2CD7FBD6u);  // 00620C87 push 0x2CD7FBD6
        c.ecx = c.edi;  // 00620C8C mov ecx, edi
        CallAt(c, 0x0011DB70, 0x00620C93);  // 00620C8E call 0x0011DB70
        if (c.eax == 0) {  // 00620C95 jnz 0x00620CA4
            Push(c, c.eax);  // 00620C97 push eax
            Push(c, 0x2CD7FBD6u);  // 00620C98 push 0x2CD7FBD6
            c.ecx = c.edi;  // 00620C9D mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00620CA4);  // 00620C9F call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00620CA4 mov eax, [eax]
        Push(c, c.eax);  // 00620CA6 push eax
        c.ecx = c.esp + 0x18u;  // 00620CA7 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00620CAB push ecx
        c.edx = c.esp + 0x28u;  // 00620CAC lea edx, [esp+0x28]
        Push(c, c.edx);  // 00620CB0 push edx
        Push(c, 0x54E3B2B6u);  // 00620CB1 push 0x54E3B2B6
        Push(c, c.esi);  // 00620CB6 push esi
        CallAt(c, R32(0x9224C0u), 0x00620CBD);  // 00620CB7 call [0x009224C0]
        c.esp = c.esp + 0x14u;  // 00620CBD add esp, 0x14
        Push(c, 0x83AEA4u);  // 00620CC0 push 0x83AEA4
        Push(c, c.ecx);  // 00620CC5 push ecx
        c.eax = c.esp;  // 00620CC6 mov eax, esp
        W32(c.eax, c.esi);  // 00620CC8 mov [eax], esi
        CallAt(c, 0x0011E750, 0x00620CCF);  // 00620CCA call 0x0011E750
        Push(c, c.esi);  // 00620CCF push esi
        CallAt(c, 0x0011DB20, 0x00620CD5);  // 00620CD0 call 0x0011DB20
        c.edi = c.eax;  // 00620CD5 mov edi, eax
        c.esp = c.esp + 0xCu;  // 00620CD7 add esp, 0x0C
        if (c.edi == 0) {  // 00620CDC jnz 0x00620CE3
            c.edi = 0x922E94u;  // 00620CDE mov edi, 0x922E94
        }
        Push(c, 0x4F6B3C6u);  // 00620CE3 push 0x4F6B3C6
        c.ecx = c.edi;  // 00620CE8 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x00620CEF);  // 00620CEA call 0x0011DB70
        if (c.eax == 0) {  // 00620CF1 jnz 0x00620D00
            Push(c, c.eax);  // 00620CF3 push eax
            Push(c, 0x4F6B3C6u);  // 00620CF4 push 0x4F6B3C6
            c.ecx = c.edi;  // 00620CF9 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00620D00);  // 00620CFB call 0x0011EA10
        }
        Push(c, c.eax);  // 00620D00 push eax
        Push(c, c.esi);  // 00620D01 push esi
        CallAt(c, R32(0x922688u), 0x00620D08);  // 00620D02 call [0x00922688]
        c.esp = c.esp + 0x8u;  // 00620D08 add esp, 0x08
    }
    c.edi = Pop(c);  // 00620D0B pop edi
    c.esi = Pop(c);  // 00620D0C pop esi
    c.esp = c.esp + 0x24u;  // 00620D0D add esp, 0x24
    return Ret(c);  // 00620D10 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00606E10) { decomp::BroLvl_piano_lupo_WaitTill_606E10(ctx); }
DECOMP_FUNC(006081D0) { decomp::BroLvl_piano_lupo_WaitLoop_6081D0(ctx); }
DECOMP_FUNC(006086A0) { decomp::BroLvl_piano_lupo_KubelwagenDeath_WaitTill_6086A0(ctx); }
DECOMP_FUNC(0060B390) { decomp::BroLvl_piano_lupo_Wait_60B390(ctx); }
DECOMP_FUNC(0060BBE0) { decomp::BroLvl_piano_lupo_WaitTillLoop_60BBE0(ctx); }
DECOMP_FUNC(0060D230) { decomp::BroLvl_piano_lupo_TruckDeath_WaitTill_60D230(ctx); }
DECOMP_FUNC(0060EE00) { decomp::BroLvl_piano_lupo_WaitTillLoop_60EE00(ctx); }
DECOMP_FUNC(006139A0) { decomp::BroLvl_piano_lupo_Event5RuinsWave3Trigger_WaitTill_6139A0(ctx); }
DECOMP_FUNC(0061E6D0) { decomp::BroLvl_piano_lupo_WaitLoop_61E6D0(ctx); }
DECOMP_FUNC(006207F0) { decomp::BroLvl_piano_lupo_WaitNotify_6207F0(ctx); }
DECOMP_FUNC(00623890) { decomp::BroLvl_piano_lupo_Ev8BunkerTouchTriggers_WaitLoop_623890(ctx); }
DECOMP_FUNC(0062BD29) { decomp::BroLvl_piano_lupo_SpawnPassengers_WaitLoop_62BD29(ctx); }
DECOMP_FUNC(006580B0) { decomp::BroLvl_piano_lupo_Ev5DeadGuy_WaitTill_6580B0(ctx); }
DECOMP_FUNC(0065A110) { decomp::BroLvl_piano_lupo_Ev2VehicleDrivers_WaitLoop_65A110(ctx); }
DECOMP_FUNC(00620B90) { decomp::BroLvl_pianlupo_Event9cScene_WaitTill_620B90(ctx); }
