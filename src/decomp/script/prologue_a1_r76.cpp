// script / PROLOGUE mission section, agent 1 round 76: prologue level script functions (one per code shape; the functions of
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
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_prologue_WaitTillLoop_41E4A0 (0041E4A0): the texts collision_for_flak, jl830; calls ScriptString_FromText, ScriptString_Release, BroScr_TriggerOff, Scr_WaitTill, BroScr_TriggerOn; the script interface's 0x9221C4, 0x922588; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_prologue_WaitTillLoop_41E4A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0041E4A0 push 0xFFFFFFFF
    Push(c, 0x33B3C6u);  // 0041E4A2 push 0x33B3C6
    c.eax = R32(c.fs_base);  // 0041E4A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0041E4AD push eax
    W32(c.fs_base, c.esp);  // 0041E4AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0041E4B5 sub esp, 0x08
    Push(c, c.ebx);  // 0041E4B8 push ebx
    Push(c, c.ebp);  // 0041E4B9 push ebp
    Push(c, c.esi);  // 0041E4BA push esi
    Push(c, c.edi);  // 0041E4BB push edi
    Push(c, 0x7F5068u);  // 0041E4BC push 0x7F5068
    c.ecx = c.esp + 0x14u;  // 0041E4C1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0041E4CA);  // 0041E4C5 call 0x0011EB50
    Push(c, 0x0u);  // 0041E4CA push 0x00
    Push(c, 0x0u);  // 0041E4CC push 0x00
    Push(c, 0x0u);  // 0041E4CE push 0x00
    c.eax = c.esp + 0x1Cu;  // 0041E4D0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0041E4D4 push 0xD786B4C
    Push(c, c.eax);  // 0041E4D9 push eax
    W32(c.esp + 0x34u, 0x0u);  // 0041E4DA mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x0041E4E8);  // 0041E4E2 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0041E4E8 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0041E4EB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0041E4EE lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0041E4F2 mov esi, eax
    W32(c.esp + 0x20u, c.ebp);  // 0041E4F4 mov [esp+0x20], ebp
    CallAt(c, 0x0011D640, 0x0041E4FD);  // 0041E4F8 call 0x0011D640
    Push(c, c.ecx);  // 0041E4FD push ecx
    c.eax = c.esp;  // 0041E4FE mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0041E500 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0041E504 mov [eax], esi
    CallAt(c, 0x0019B830, 0x0041E50B);  // 0041E506 call 0x0019B830
    c.esp = c.esp + 0x4u;  // 0041E50B add esp, 0x04
    Push(c, 0x7F5060u);  // 0041E50E push 0x7F5060
    c.ecx = c.esp + 0x18u;  // 0041E513 lea ecx, [esp+0x18]
    SetLow8(c.ebx, 0u);  // 0041E517 xor bl, bl
    CallAt(c, 0x0011EB50, 0x0041E51E);  // 0041E519 call 0x0011EB50
    Push(c, 0x0u);  // 0041E51E push 0x00
    Push(c, 0x0u);  // 0041E520 push 0x00
    Push(c, 0x0u);  // 0041E522 push 0x00
    c.ecx = c.esp + 0x20u;  // 0041E524 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0041E528 push 0xD786B4C
    Push(c, c.ecx);  // 0041E52D push ecx
    W32(c.esp + 0x34u, 0x1u);  // 0041E52E mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x0041E53C);  // 0041E536 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0041E53C add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0041E53F lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0041E543 mov edi, eax
    W32(c.esp + 0x20u, c.ebp);  // 0041E545 mov [esp+0x20], ebp
    CallAt(c, 0x0011D640, 0x0041E54E);  // 0041E549 call 0x0011D640
    c.ebp = 0x2B740DD3u;  // 0041E54E mov ebp, 0x2B740DD3
loc_0041E553:
    Push(c, c.ebp);  // 0041E553 push ebp
    Push(c, c.ecx);  // 0041E554 push ecx
    c.eax = c.esp;  // 0041E555 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0041E557 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0041E55B mov [eax], edi
    CallAt(c, 0x0011E570, 0x0041E562);  // 0041E55D call 0x0011E570
    Push(c, c.edi);  // 0041E562 push edi
    CallAt(c, R32(0x922588u), 0x0041E569);  // 0041E563 call [0x00922588]
    c.ecx = R32(0x921CD0u);  // 0041E569 mov ecx, [0x00921CD0]
    c.esp = c.esp + 0xCu;  // 0041E56F add esp, 0x0C
    if (c.eax == c.ecx) {  // 0041E574 jnz 0x0041E58F
        if ((c.ebx & 0xFF) != 0) goto loc_0041E553;  // 0041E578 jnz 0x0041E553
        Push(c, c.ecx);  // 0041E57A push ecx
        c.eax = c.esp;  // 0041E57B mov eax, esp
        SetLow8(c.ebx, 0x1u);  // 0041E57D mov bl, 0x01
        W32(c.esp + 0x14u, c.esp);  // 0041E57F mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 0041E583 mov [eax], esi
        CallAt(c, 0x0019B940, 0x0041E58A);  // 0041E585 call 0x0019B940
        c.esp = c.esp + 0x4u;  // 0041E58A add esp, 0x04
        goto loc_0041E553;  // 0041E58D jmp 0x0041E553
    }
    if ((c.ebx & 0xFF) == 0) goto loc_0041E553;  // 0041E591 jz 0x0041E553
    Push(c, c.ecx);  // 0041E593 push ecx
    c.eax = c.esp;  // 0041E594 mov eax, esp
    SetLow8(c.ebx, 0u);  // 0041E596 xor bl, bl
    W32(c.esp + 0x14u, c.esp);  // 0041E598 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0041E59C mov [eax], esi
    CallAt(c, 0x0019B830, 0x0041E5A3);  // 0041E59E call 0x0019B830
    c.esp = c.esp + 0x4u;  // 0041E5A3 add esp, 0x04
    goto loc_0041E553;  // 0041E5A6 jmp 0x0041E553
}

// BroLvl_prologue_WaitFramesLoop_41F2A0 (0041F2A0): a piece of FUN_0041f1a0 (+0x100); the texts timescale; calls Scr_WaitFrames, Scr_Wait; the script interface's 0x9221A4, 0x922188, 0x9222E0, 0x9222EC; a loop
void BroLvl_prologue_WaitFramesLoop_41F2A0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921CBCu);  // 0041F2A0 mov eax, [0x00921CBC]
    ua = c.eax;
    Push(c, c.esi);  // 0041F2A7 push esi
    if (ua != 0) {  // 0041F2A8 jz 0x0041F2AF
        c.eax = c.eax + 0x4u;  // 0041F2AA add eax, 0x04
        goto loc_0041F2B1;  // 0041F2AD jmp 0x0041F2B1
    }
    c.eax = 0u;  // 0041F2AF xor eax, eax
loc_0041F2B1:
    c.eax = R32(c.eax);  // 0041F2B1 mov eax, [eax]
    Push(c, 0xAA3E1EECu);  // 0041F2B3 push 0xAA3E1EEC
    Push(c, c.eax);  // 0041F2B8 push eax
    CallAt(c, R32(0x9221A4u), 0x0041F2BF);  // 0041F2B9 call [0x009221A4]
    Push(c, 0x0u);  // 0041F2BF push 0x00
    CallAt(c, 0x0011E540, 0x0041F2C6);  // 0041F2C1 call 0x0011E540
    c.eax = R32(0x921CBCu);  // 0041F2C6 mov eax, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 0041F2CB add esp, 0x0C
    if (c.eax != 0) {  // 0041F2D0 jz 0x0041F2D7
        c.eax = c.eax + 0x4u;  // 0041F2D2 add eax, 0x04
        goto loc_0041F2D9;  // 0041F2D5 jmp 0x0041F2D9
    }
    c.eax = 0u;  // 0041F2D7 xor eax, eax
loc_0041F2D9:
    c.eax = R32(c.eax);  // 0041F2D9 mov eax, [eax]
    Push(c, 0xAA3E1EECu);  // 0041F2DB push 0xAA3E1EEC
    Push(c, c.eax);  // 0041F2E0 push eax
    CallAt(c, R32(0x922188u), 0x0041F2E7);  // 0041F2E1 call [0x00922188]
    c.ecx = R32(c.esp + 0x1Cu);  // 0041F2E7 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 0041F2EB add esp, 0x08
    W32(c.esp + 0x14u, c.ecx);  // 0041F2EE mov [esp+0x14], ecx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0041F2F2 movss xmm0, dword ptr [esp+0x14]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0041F2FF lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041F303 jnp 0x0041F30E
        Push(c, c.ecx);  // 0041F305 push ecx
        CallAt(c, 0x0011E4F0, 0x0041F30B);  // 0041F306 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0041F30B add esp, 0x04
    }
    Push(c, 0x837C3Cu);  // 0041F30E push 0x837C3C
    CallAt(c, R32(0x9222E0u), 0x0041F319);  // 0041F313 call [0x009222E0]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0041F319 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB5Cu));  // 0041F31F mulss xmm0, [0x0083EB5C]
    FstpF(c, c.esp + 0x18u);  // 0041F327 fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x10u)));  // 0041F32B fld [esp+0x10]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0041F32F cvttss2si eax, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0041F333 fsub [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 0041F337 mov [esp+0x14], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)(int32_t)kernel::G<uint32_t>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s)); }  // 0041F33B fidiv [esp+0x14]
    c.esp = c.esp + 0x4u;  // 0041F33F add esp, 0x04
    ua = c.eax;
    FstpF(c, c.esp + 0x10u);  // 0041F344 fstp [esp+0x10]
    if (int32_t(ua) <= 0) goto loc_0041F37C;  // 0041F348 jle 0x0041F37C
    c.esi = c.eax;  // 0041F34A mov esi, eax
    c.esp = c.esp;  // 0041F34C lea esp, [esp]
loc_0041F350:
    x87_push(c, double(F(c.esp + 0x10u)));  // 0041F350 fld [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0041F354 fadd [esp+0x14]
    FstpF(c, c.esp + 0x14u);  // 0041F358 fstp [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 0041F35C mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 0041F360 push ecx
    Push(c, 0x837C3Cu);  // 0041F361 push 0x837C3C
    CallAt(c, R32(0x9222ECu), 0x0041F36C);  // 0041F366 call [0x009222EC]
    Push(c, 0x3D4CCCCDu);  // 0041F36C push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x0041F376);  // 0041F371 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0041F376 add esp, 0x0C
    c.esi = c.esi - 1u;  // 0041F379 dec esi
    if (c.esi != 0) goto loc_0041F350;  // 0041F37A jnz 0x0041F350
loc_0041F37C:
    c.edx = R32(c.esp + 0xCu);  // 0041F37C mov edx, [esp+0x0C]
    Push(c, c.edx);  // 0041F380 push edx
    Push(c, 0x837C3Cu);  // 0041F381 push 0x837C3C
    CallAt(c, R32(0x9222ECu), 0x0041F38C);  // 0041F386 call [0x009222EC]
    c.esp = c.esp + 0x8u;  // 0041F38C add esp, 0x08
    c.esi = Pop(c);  // 0041F38F pop esi
    return Ret(c);  // 0041F390 ret
}

// BroLvl_prologue_WaitTillLoop_420A70 (00420A70): the texts sherman3a; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_Wait; the script interface's 0x9221C4, 0x9228CC, 0x922B90, 0x9228D4, 0x922230; a loop; an SEH frame
void BroLvl_prologue_WaitTillLoop_420A70(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00420A70 push 0xFFFFFFFF
    Push(c, 0x33B592u);  // 00420A72 push 0x33B592
    c.eax = R32(c.fs_base);  // 00420A77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00420A7D push eax
    W32(c.fs_base, c.esp);  // 00420A7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00420A85 sub esp, 0x10
    Push(c, c.esi);  // 00420A88 push esi
    Push(c, c.edi);  // 00420A89 push edi
    Push(c, 0x7F51DCu);  // 00420A8A push 0x7F51DC
    c.ecx = c.esp + 0xCu;  // 00420A8F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00420A98);  // 00420A93 call 0x0011EB50
    Push(c, 0x0u);  // 00420A98 push 0x00
    Push(c, 0x0u);  // 00420A9A push 0x00
    Push(c, 0x0u);  // 00420A9C push 0x00
    c.eax = c.esp + 0x14u;  // 00420A9E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00420AA2 push 0xD786B4C
    Push(c, c.eax);  // 00420AA7 push eax
    W32(c.esp + 0x34u, 0x0u);  // 00420AA8 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x00420AB6);  // 00420AB0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00420AB6 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00420AB9 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00420ABD mov esi, eax
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00420ABF mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00420ACC);  // 00420AC7 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 00420ACC xorps xmm0, xmm0
    c.edi = R32(c.esp + 0x28u);  // 00420ACF mov edi, [esp+0x28]
    c.ecx = c.esp + 0xCu;  // 00420AD3 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00420AD7 push ecx
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00420AD8 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00420ADE movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 00420AE4 movss xmm0, dword ptr [0x007E5BF0]
    Push(c, c.esi);  // 00420AEC push esi
    Push(c, c.edi);  // 00420AED push edi
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00420AEE movss [esp+0x20], xmm0
    CallAt(c, R32(0x9228CCu), 0x00420AFA);  // 00420AF4 call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 00420AFA add esp, 0x0C
    c.eax = 0x36CA8C2Cu;  // 00420AFD mov eax, 0x36CA8C2C
    Push(c, c.eax);  // 00420B02 push eax
    Push(c, c.ecx);  // 00420B03 push ecx
    c.eax = c.esp;  // 00420B04 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00420B06 mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 00420B0A mov [eax], edi
    CallAt(c, 0x0011E570, 0x00420B11);  // 00420B0C call 0x0011E570
    Push(c, c.esi);  // 00420B11 push esi
    CallAt(c, R32(0x922B90u), 0x00420B18);  // 00420B12 call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 00420B18 add esp, 0x0C
    if (int32_t(c.eax) <= 0) goto loc_00420B51;  // 00420B1D jle 0x00420B51
loc_00420B20:
    Push(c, c.edi);  // 00420B20 push edi
    CallAt(c, R32(0x9228D4u), 0x00420B27);  // 00420B21 call [0x009228D4]
    Push(c, 0x40400000u);  // 00420B27 push 0x40400000
    CallAt(c, R32(0x922230u), 0x00420B32);  // 00420B2C call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00420B32 fadd [0x0083EBA8]
    c.esp = c.esp + 0x4u;  // 00420B38 add esp, 0x04
    FstpF(c, c.esp);  // 00420B3B fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00420B43);  // 00420B3E call 0x0011E4F0
    Push(c, c.esi);  // 00420B43 push esi
    CallAt(c, R32(0x922B90u), 0x00420B4A);  // 00420B44 call [0x00922B90]
    c.esp = c.esp + 0x8u;  // 00420B4A add esp, 0x08
    if (int32_t(c.eax) > 0) goto loc_00420B20;  // 00420B4F jnle 0x00420B20
loc_00420B51:
    c.ecx = R32(c.esp + 0x18u);  // 00420B51 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00420B55 pop edi
    W32(c.fs_base, c.ecx);  // 00420B56 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00420B5D pop esi
    c.esp = c.esp + 0x1Cu;  // 00420B5E add esp, 0x1C
    return Ret(c);  // 00420B61 ret
}

// BroLvl_prologue_WaitTill_424220 (00424220): a piece of FUN_00423f80 (+0x2A0); the texts Wounded_Soldier; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x922188, 0x9221DC; an SEH frame
void BroLvl_prologue_WaitTill_424220(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00424220 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00424226 push 0xFFFFFFFF
    Push(c, 0x33B6EDu);  // 00424228 push 0x33B6ED
    Push(c, c.eax);  // 0042422D push eax
    W32(c.fs_base, c.esp);  // 0042422E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00424235 push esi
    c.esi = R32(c.esp + 0x14u);  // 00424236 mov esi, [esp+0x14]
    Push(c, c.edi);  // 0042423A push edi
    Push(c, 0x6730AE8u);  // 0042423B push 0x6730AE8
    Push(c, c.esi);  // 00424240 push esi
    CallAt(c, R32(0x922188u), 0x00424247);  // 00424241 call [0x00922188]
    Push(c, c.esi);  // 00424247 push esi
    CallAt(c, 0x0011DB20, 0x0042424D);  // 00424248 call 0x0011DB20
    c.edi = c.eax;  // 0042424D mov edi, eax
    c.esp = c.esp + 0xCu;  // 0042424F add esp, 0x0C
    if (c.edi == 0) {  // 00424254 jnz 0x0042425B
        c.edi = 0x922E94u;  // 00424256 mov edi, 0x922E94
    }
    Push(c, 0x408E5187u);  // 0042425B push 0x408E5187
    c.ecx = c.edi;  // 00424260 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00424267);  // 00424262 call 0x0011DB70
    if (c.eax == 0) {  // 00424269 jnz 0x0042427D
        c.eax = R32(0x922EC0u);  // 0042426B mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00424270 push eax
        Push(c, 0x408E5187u);  // 00424271 push 0x408E5187
        c.ecx = c.edi;  // 00424276 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0042427D);  // 00424278 call 0x0011EA10
    }
    Push(c, 0x7F5CACu);  // 0042427D push 0x7F5CAC
    c.ecx = c.esp + 0x1Cu;  // 00424282 lea ecx, [esp+0x1C]
    W32(c.eax, 0x1u);  // 00424286 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00424291);  // 0042428C call 0x0011EB50
    Push(c, 0x0u);  // 00424291 push 0x00
    Push(c, 0x0u);  // 00424293 push 0x00
    Push(c, 0x4DCDBD16u);  // 00424295 push 0x4DCDBD16
    c.eax = c.esp + 0x24u;  // 0042429A lea eax, [esp+0x24]
    Push(c, c.eax);  // 0042429E push eax
    Push(c, c.esi);  // 0042429F push esi
    W32(c.esp + 0x24u, 0x0u);  // 004242A0 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221DCu), 0x004242AE);  // 004242A8 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004242AE add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004242B1 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004242B5 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004242C2);  // 004242BD call 0x0011D640
    c.eax = 0x4DCDBD16u;  // 004242C2 mov eax, 0x4DCDBD16
    Push(c, c.eax);  // 004242C7 push eax
    Push(c, c.ecx);  // 004242C8 push ecx
    c.eax = c.esp;  // 004242C9 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004242CB mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004242CF mov [eax], esi
    CallAt(c, 0x0011E570, 0x004242D6);  // 004242D1 call 0x0011E570
    Push(c, c.esi);  // 004242D6 push esi
    CallAt(c, 0x0011DB20, 0x004242DC);  // 004242D7 call 0x0011DB20
    c.esi = c.eax;  // 004242DC mov esi, eax
    c.esp = c.esp + 0xCu;  // 004242DE add esp, 0x0C
    if (c.esi == 0) {  // 004242E3 jnz 0x004242EA
        c.esi = 0x922E94u;  // 004242E5 mov esi, 0x922E94
    }
    Push(c, 0x408E5187u);  // 004242EA push 0x408E5187
    c.ecx = c.esi;  // 004242EF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004242F6);  // 004242F1 call 0x0011DB70
    if (c.eax == 0) {  // 004242F8 jnz 0x0042430C
        c.eax = R32(0x922EC0u);  // 004242FA mov eax, [0x00922EC0]
        Push(c, c.eax);  // 004242FF push eax
        Push(c, 0x408E5187u);  // 00424300 push 0x408E5187
        c.ecx = c.esi;  // 00424305 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0042430C);  // 00424307 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x8u);  // 0042430C mov ecx, [esp+0x08]
    c.edi = Pop(c);  // 00424310 pop edi
    W32(c.eax, 0x0u);  // 00424311 mov dword ptr [eax], 0x00
    W32(c.fs_base, c.ecx);  // 00424317 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0042431E pop esi
    c.esp = c.esp + 0xCu;  // 0042431F add esp, 0x0C
    return Ret(c);  // 00424322 ret
}

// BroLvl_prologue_FlakBurstAt_Wait_427AA0 (00427AA0): the texts script_origin, flak_burst; calls ScriptString_FromText, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_Release, Scr_Wait, Scr_WaitTill; the script interface's 0x922B20, 0x9222F0, 0x9221DC, 0x922540; an SEH frame
void BroLvl_prologue_FlakBurstAt_Wait_427AA0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00427AA0 push 0xFFFFFFFF
    Push(c, 0x33B924u);  // 00427AA2 push 0x33B924
    c.eax = R32(c.fs_base);  // 00427AA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00427AAD push eax
    W32(c.fs_base, c.esp);  // 00427AAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00427AB5 sub esp, 0x1C
    Push(c, c.esi);  // 00427AB8 push esi
    Push(c, 0x83AB88u);  // 00427AB9 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 00427ABE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00427AC7);  // 00427AC2 call 0x0011EB50
    c.eax = R32(c.esp + 0x34u);  // 00427AC7 mov eax, [esp+0x34]
    Push(c, c.eax);  // 00427ACB push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00427ACC mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011DB20, 0x00427AD9);  // 00427AD4 call 0x0011DB20
    c.esi = c.eax;  // 00427AD9 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00427ADB add esp, 0x04
    if (c.esi == 0) {  // 00427AE0 jnz 0x00427AE7
        c.esi = 0x922E94u;  // 00427AE2 mov esi, 0x922E94
    }
    Push(c, 0xD60D0AEu);  // 00427AE7 push 0xD60D0AE
    c.ecx = c.esi;  // 00427AEC mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00427AF3);  // 00427AEE call 0x0011DB70
    if (c.eax == 0) {  // 00427AF5 jnz 0x00427B04
        Push(c, c.eax);  // 00427AF7 push eax
        Push(c, 0xD60D0AEu);  // 00427AF8 push 0xD60D0AE
        c.ecx = c.esi;  // 00427AFD mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00427B04);  // 00427AFF call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 00427B04 mov ecx, [eax]
    Push(c, c.ecx);  // 00427B06 push ecx
    c.edx = c.esp + 0x18u;  // 00427B07 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00427B0B push edx
    CallAt(c, R32(0x922B20u), 0x00427B12);  // 00427B0C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00427B12 mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 00427B14 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x4u);  // 00427B18 mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 00427B1B mov [esp+0x14], edx
    c.eax = R32(c.eax + 0x8u);  // 00427B1F mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00427B22 push 0x00
    c.ecx = c.esp + 0x14u;  // 00427B24 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00427B28 push ecx
    c.edx = c.esp + 0x14u;  // 00427B29 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00427B2D push edx
    W32(c.esp + 0x24u, c.eax);  // 00427B2E mov [esp+0x24], eax
    CallAt(c, R32(0x9222F0u), 0x00427B38);  // 00427B32 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00427B38 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00427B3B lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00427B3F mov esi, eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00427B41 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00427B4E);  // 00427B49 call 0x0011D640
    Push(c, 0x3E800000u);  // 00427B4E push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00427B58);  // 00427B53 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00427B58 add esp, 0x04
    Push(c, 0x7F5DC0u);  // 00427B5B push 0x7F5DC0
    c.ecx = c.esp + 0x38u;  // 00427B60 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x00427B69);  // 00427B64 call 0x0011EB50
    Push(c, 0x0u);  // 00427B69 push 0x00
    Push(c, 0x0u);  // 00427B6B push 0x00
    Push(c, 0x2C5B1495u);  // 00427B6D push 0x2C5B1495
    c.eax = c.esp + 0x40u;  // 00427B72 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00427B76 push eax
    Push(c, c.esi);  // 00427B77 push esi
    W32(c.esp + 0x3Cu, 0x1u);  // 00427B78 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221DCu), 0x00427B86);  // 00427B80 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00427B86 add esp, 0x14
    c.ecx = c.esp + 0x34u;  // 00427B89 lea ecx, [esp+0x34]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00427B8D mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00427B9A);  // 00427B95 call 0x0011D640
    c.eax = 0x2C5B1495u;  // 00427B9A mov eax, 0x2C5B1495
    Push(c, c.eax);  // 00427B9F push eax
    Push(c, c.ecx);  // 00427BA0 push ecx
    c.eax = c.esp;  // 00427BA1 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00427BA3 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 00427BA7 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00427BAE);  // 00427BA9 call 0x0011E570
    Push(c, c.esi);  // 00427BAE push esi
    CallAt(c, R32(0x922540u), 0x00427BB5);  // 00427BAF call [0x00922540]
    c.ecx = R32(c.esp + 0x2Cu);  // 00427BB5 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0xCu;  // 00427BB9 add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 00427BBC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00427BC3 pop esi
    c.esp = c.esp + 0x28u;  // 00427BC4 add esp, 0x28
    return Ret(c);  // 00427BC7 ret
}

// BroLvl_prologue_Wait_430C40 (00430C40): calls Scr_Wait, DynArray_Resize, ScriptString_Copy, BroScr_AnimSingleAtNode, Scr_Free, ScriptString_Release; an SEH frame
void BroLvl_prologue_Wait_430C40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00430C40 push 0xFFFFFFFF
    Push(c, 0x33C0D2u);  // 00430C42 push 0x33C0D2
    c.eax = R32(c.fs_base);  // 00430C47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00430C4D push eax
    W32(c.fs_base, c.esp);  // 00430C4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00430C55 sub esp, 0x0C
    Push(c, c.ebx);  // 00430C58 push ebx
    c.ecx = R32(c.esp + 0x38u);  // 00430C59 mov ecx, [esp+0x38]
    c.ebx = 0u;  // 00430C5D xor ebx, ebx
    W32(c.esp + 0x38u, c.ecx);  // 00430C5F mov [esp+0x38], ecx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00430C63 movss xmm0, dword ptr [esp+0x38]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00430C70 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x18u, c.ebx);  // 00430C74 mov [esp+0x18], ebx
    if (EvenParity(ua & ub)) {  // 00430C78 jnp 0x00430C83
        Push(c, c.ecx);  // 00430C7A push ecx
        CallAt(c, 0x0011E4F0, 0x00430C80);  // 00430C7B call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00430C80 add esp, 0x04
    }
    W32(c.esp + 0x4u, c.ebx);  // 00430C83 mov [esp+0x04], ebx
    W32(c.esp + 0x8u, c.ebx);  // 00430C87 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00430C8B mov [esp+0x0C], ebx
    Push(c, 0x4u);  // 00430C8F push 0x04
    Push(c, 0x1u);  // 00430C91 push 0x01
    c.ecx = c.esp + 0xCu;  // 00430C93 lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00430C97 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x00015A90, 0x00430CA1);  // 00430C9C call 0x00015A90
    c.edx = R32(c.esp + 0x3Cu);  // 00430CA1 mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x4u);  // 00430CA5 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x24u);  // 00430CA9 mov ecx, [esp+0x24]
    Push(c, c.edx);  // 00430CAD push edx
    c.edx = R32(c.esp + 0x34u);  // 00430CAE mov edx, [esp+0x34]
    Push(c, c.ecx);  // 00430CB2 push ecx
    W32(c.eax, c.ecx);  // 00430CB3 mov [eax], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00430CB5 mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 00430CB9 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00430CBB mov [esp+0x40], esp
    Push(c, c.edx);  // 00430CBF push edx
    Push(c, c.ecx);  // 00430CC0 push ecx
    W32(c.eax, c.ecx);  // 00430CC1 mov [eax], ecx
    c.eax = c.esp + 0x3Cu;  // 00430CC3 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 00430CC7 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 00430CC9 mov [esp+0x48], esp
    Push(c, c.eax);  // 00430CCD push eax
    CallAt(c, 0x0011D5E0, 0x00430CD3);  // 00430CCE call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 00430CD3 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 00430CD7 push ecx
    c.edx = c.esp + 0x18u;  // 00430CD8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00430CDC push edx
    Push(c, c.ecx);  // 00430CDD push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00430CDE mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 00430CE2 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 00430CE4 mov [esp+0x54], esp
    W32(c.eax, c.ecx);  // 00430CE8 mov [eax], ecx
    CallAt(c, 0x001784C0, 0x00430CEF);  // 00430CEA call 0x001784C0
    c.eax = R32(c.esp + 0x20u);  // 00430CEF mov eax, [esp+0x20]
    c.esp = c.esp + 0x1Cu;  // 00430CF3 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00430CF8 mov byte ptr [esp+0x18], bl
    if (ua != ub) {  // 00430CFC jz 0x00430D07
        Push(c, c.eax);  // 00430CFE push eax
        CallAt(c, 0x002F5E10, 0x00430D04);  // 00430CFF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00430D04 add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 00430D07 lea ecx, [esp+0x2C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00430D0B mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00430D18);  // 00430D13 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00430D18 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00430D1C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00430D23 pop ebx
    c.esp = c.esp + 0x18u;  // 00430D24 add esp, 0x18
    return Ret(c);  // 00430D27 ret
}

// BroLvl_prologue_RunOn_430FB0 (00430FB0): calls DynArray_Resize, ScriptString_Copy, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReachEnt, Scr_Free, ScriptString_Release; an SEH frame
void BroLvl_prologue_RunOn_430FB0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00430FB0 push 0xFFFFFFFF
    Push(c, 0x33C14Au);  // 00430FB2 push 0x33C14A
    c.eax = R32(c.fs_base);  // 00430FB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00430FBD push eax
    W32(c.fs_base, c.esp);  // 00430FBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00430FC5 sub esp, 0x0C
    Push(c, c.ebx);  // 00430FC8 push ebx
    Push(c, c.esi);  // 00430FC9 push esi
    c.ebx = 0u;  // 00430FCA xor ebx, ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00430FCC mov [esp+0x1C], ebx
    W32(c.esp + 0x8u, c.ebx);  // 00430FD0 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00430FD4 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00430FD8 mov [esp+0x10], ebx
    Push(c, 0x4u);  // 00430FDC push 0x04
    Push(c, 0x1u);  // 00430FDE push 0x01
    c.ecx = c.esp + 0x10u;  // 00430FE0 lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 00430FE4 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x00015A90, 0x00430FEE);  // 00430FE9 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 00430FEE mov eax, [esp+0x28]
    c.esi = R32(c.esp + 0x8u);  // 00430FF2 mov esi, [esp+0x08]
    c.edx = R32(c.esp + 0x34u);  // 00430FF6 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 00430FFA push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00430FFB mov ecx, [esp+0x3C]
    W32(c.esi, c.eax);  // 00430FFF mov [esi], eax
    c.eax = c.esp;  // 00431001 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00431003 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 00431007 push ecx
    W32(c.eax, c.ecx);  // 00431008 mov [eax], ecx
    c.eax = c.esp;  // 0043100A mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0043100C mov [esp+0x30], esp
    Push(c, c.ecx);  // 00431010 push ecx
    W32(c.eax, c.edx);  // 00431011 mov [eax], edx
    c.eax = c.esp + 0x3Cu;  // 00431013 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 00431017 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 00431019 mov [esp+0x34], esp
    Push(c, c.eax);  // 0043101D push eax
    CallAt(c, 0x0011D5E0, 0x00431023);  // 0043101E call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 00431023 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 00431027 push ecx
    c.esp = c.esp - 0xCu;  // 00431028 sub esp, 0x0C
    c.ecx = c.esp;  // 0043102B mov ecx, esp
    c.edx = c.esp + 0x24u;  // 0043102D lea edx, [esp+0x24]
    W32(c.esp + 0x54u, c.esp);  // 00431031 mov [esp+0x54], esp
    Push(c, c.edx);  // 00431035 push edx
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 00431036 mov byte ptr [esp+0x3C], 0x02
    W32(c.ecx, c.ebx);  // 0043103B mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0043103D mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00431040 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00431048);  // 00431043 call 0x0045C270
    Push(c, c.ecx);  // 00431048 push ecx
    c.ecx = R32(c.esp + 0x44u);  // 00431049 mov ecx, [esp+0x44]
    c.eax = c.esp;  // 0043104D mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0043104F mov [esp+0x48], esp
    W32(c.eax, c.ecx);  // 00431053 mov [eax], ecx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00431055 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0016CF80, 0x0043105F);  // 0043105A call 0x0016CF80
    Push(c, c.esi);  // 0043105F push esi
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 00431060 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x002F5E10, 0x00431069);  // 00431064 call 0x002F5E10
    c.esp = c.esp + 0x24u;  // 00431069 add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 0043106C lea ecx, [esp+0x30]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00431070 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0043107D);  // 00431078 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0043107D mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 00431081 pop esi
    W32(c.fs_base, c.ecx);  // 00431082 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00431089 pop ebx
    c.esp = c.esp + 0x18u;  // 0043108A add esp, 0x18
    return Ret(c);  // 0043108D ret
}

// BroLvl_prologue_RunOn_431090 (00431090): calls DynArray_Resize, ScriptString_Copy, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReach, Scr_Free, ScriptString_Release; an SEH frame
void BroLvl_prologue_RunOn_431090(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00431090 push 0xFFFFFFFF
    Push(c, 0x33C16Cu);  // 00431092 push 0x33C16C
    c.eax = R32(c.fs_base);  // 00431097 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0043109D push eax
    W32(c.fs_base, c.esp);  // 0043109E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004310A5 sub esp, 0x0C
    Push(c, c.ebx);  // 004310A8 push ebx
    Push(c, c.esi);  // 004310A9 push esi
    c.ebx = 0u;  // 004310AA xor ebx, ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 004310AC mov [esp+0x1C], ebx
    W32(c.esp + 0x8u, c.ebx);  // 004310B0 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 004310B4 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 004310B8 mov [esp+0x10], ebx
    Push(c, 0x4u);  // 004310BC push 0x04
    Push(c, 0x1u);  // 004310BE push 0x01
    c.ecx = c.esp + 0x10u;  // 004310C0 lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 004310C4 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x00015A90, 0x004310CE);  // 004310C9 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 004310CE mov eax, [esp+0x28]
    c.esi = R32(c.esp + 0x8u);  // 004310D2 mov esi, [esp+0x08]
    c.edx = R32(c.esp + 0x34u);  // 004310D6 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 004310DA push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 004310DB mov ecx, [esp+0x3C]
    W32(c.esi, c.eax);  // 004310DF mov [esi], eax
    c.eax = c.esp;  // 004310E1 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004310E3 mov [esp+0x2C], esp
    Push(c, c.edx);  // 004310E7 push edx
    Push(c, c.ecx);  // 004310E8 push ecx
    W32(c.eax, c.ecx);  // 004310E9 mov [eax], ecx
    c.eax = c.esp + 0x3Cu;  // 004310EB lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 004310EF mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 004310F1 mov [esp+0x34], esp
    Push(c, c.eax);  // 004310F5 push eax
    CallAt(c, 0x0011D5E0, 0x004310FB);  // 004310F6 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 004310FB mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 004310FF push ecx
    c.esp = c.esp - 0xCu;  // 00431100 sub esp, 0x0C
    c.ecx = c.esp;  // 00431103 mov ecx, esp
    c.edx = c.esp + 0x24u;  // 00431105 lea edx, [esp+0x24]
    W32(c.esp + 0x54u, c.esp);  // 00431109 mov [esp+0x54], esp
    Push(c, c.edx);  // 0043110D push edx
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 0043110E mov byte ptr [esp+0x3C], 0x02
    W32(c.ecx, c.ebx);  // 00431113 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00431115 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00431118 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00431120);  // 0043111B call 0x0045C270
    Push(c, c.ecx);  // 00431120 push ecx
    c.ecx = R32(c.esp + 0x44u);  // 00431121 mov ecx, [esp+0x44]
    c.eax = c.esp;  // 00431125 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00431127 mov [esp+0x48], esp
    W32(c.eax, c.ecx);  // 0043112B mov [eax], ecx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0043112D mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0016CE40, 0x00431137);  // 00431132 call 0x0016CE40
    Push(c, c.esi);  // 00431137 push esi
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 00431138 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x002F5E10, 0x00431141);  // 0043113C call 0x002F5E10
    c.esp = c.esp + 0x24u;  // 00431141 add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 00431144 lea ecx, [esp+0x30]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00431148 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00431155);  // 00431150 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00431155 mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 00431159 pop esi
    W32(c.fs_base, c.ecx);  // 0043115A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00431161 pop ebx
    c.esp = c.esp + 0x18u;  // 00431162 add esp, 0x18
    return Ret(c);  // 00431165 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0041E4A0) { decomp::BroLvl_prologue_WaitTillLoop_41E4A0(ctx); }
DECOMP_FUNC(0041F2A0) { decomp::BroLvl_prologue_WaitFramesLoop_41F2A0(ctx); }
DECOMP_FUNC(00420A70) { decomp::BroLvl_prologue_WaitTillLoop_420A70(ctx); }
DECOMP_FUNC(00424220) { decomp::BroLvl_prologue_WaitTill_424220(ctx); }
DECOMP_FUNC(00427AA0) { decomp::BroLvl_prologue_FlakBurstAt_Wait_427AA0(ctx); }
DECOMP_FUNC(00430C40) { decomp::BroLvl_prologue_Wait_430C40(ctx); }
DECOMP_FUNC(00430FB0) { decomp::BroLvl_prologue_RunOn_430FB0(ctx); }
DECOMP_FUNC(00431090) { decomp::BroLvl_prologue_RunOn_431090(ctx); }
