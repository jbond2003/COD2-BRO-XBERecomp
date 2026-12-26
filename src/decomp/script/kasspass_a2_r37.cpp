// script / KASSPASS mission section, agent 2 round 37: kasspass level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_kasspass_GetCvarInt_ScrString_FromIntB_r_zfar (004EF280): calls the script interface's GScr_GetCvarInt ("r_zfar"), ScrString_FromIntB, the script interface's GScr_SetCvar ("r_zfar"), Scr_WaitFrames, ScrString_FromIntB, the script interface's GScr_SetCvar ("r_zfar"), Scr_WaitFrames, ScrString_FromIntB, the script interface's GScr_SetCvar ("r_zfar"); in an SEH frame, its script strings released
void BroLvl_kasspass_GetCvarInt_ScrString_FromIntB_r_zfar(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004EF280 push 0xFFFFFFFF
    Push(c, 0x34610Cu);  // 004EF282 push 0x34610C
    c.eax = R32(c.fs_base);  // 004EF287 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004EF28D push eax
    W32(c.fs_base, c.esp);  // 004EF28E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004EF295 push ecx
    Push(c, c.esi);  // 004EF296 push esi
    Push(c, c.edi);  // 004EF297 push edi
    Push(c, 0x83C34Cu);  // 004EF298 push 0x83C34C
    CallAt(c, R32(0x9222DCu), 0x004EF2A3);  // 004EF29D call [0x009222DC]
    c.edi = R32(c.esp + 0x24u);  // 004EF2A3 mov edi, [esp+0x24]
    c.esi = c.eax;  // 004EF2A7 mov esi, eax
    c.eax = 0u;  // 004EF2A9 xor eax, eax
    c.esp = c.esp + 0x4u;  // 004EF2AB add esp, 0x04
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.esi)) ? 1u : 0u);  // 004EF2B0 setnle al
    if (c.eax == 0) goto loc_004EF31F;  // 004EF2B5 jz 0x004EF31F
    c.eax = 0u;  // 004EF2B7 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 004EF2BB setl al
    if (c.eax == 0) goto loc_004EF387;  // 004EF2C0 jz 0x004EF387
loc_004EF2C6:
    Push(c, c.esi);  // 004EF2C6 push esi
    c.ecx = c.esp + 0x24u;  // 004EF2C7 lea ecx, [esp+0x24]
    CallAt(c, 0x0011DF90, 0x004EF2D0);  // 004EF2CB call 0x0011DF90
    c.eax = R32(c.eax);  // 004EF2D0 mov eax, [eax]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 004EF2D4 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) {  // 004EF2DC jz 0x004EF2E3
        c.eax = c.eax + 0x6u;  // 004EF2DE add eax, 0x06
        goto loc_004EF2E5;  // 004EF2E1 jmp 0x004EF2E5
    }
    c.eax = 0u;  // 004EF2E3 xor eax, eax
loc_004EF2E5:
    Push(c, c.eax);  // 004EF2E5 push eax
    Push(c, 0x83C34Cu);  // 004EF2E6 push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x004EF2F1);  // 004EF2EB call [0x009222E4]
    c.esp = c.esp + 0x8u;  // 004EF2F1 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004EF2F4 lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004EF2F8 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EF305);  // 004EF300 call 0x0011D640
    Push(c, 0x0u);  // 004EF305 push 0x00
    CallAt(c, 0x0011E540, 0x004EF30C);  // 004EF307 call 0x0011E540
    c.esi = c.esi + 0x18u;  // 004EF30C add esi, 0x18
    c.eax = 0u;  // 004EF30F xor eax, eax
    c.esp = c.esp + 0x4u;  // 004EF311 add esp, 0x04
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 004EF316 setl al
    if (c.eax != 0) goto loc_004EF2C6;  // 004EF31B jnz 0x004EF2C6
    goto loc_004EF387;  // 004EF31D jmp 0x004EF387
loc_004EF31F:
    c.eax = 0u;  // 004EF31F xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > int32_t(c.edi)) ? 1u : 0u);  // 004EF323 setnle al
    if (c.eax == 0) goto loc_004EF387;  // 004EF328 jz 0x004EF387
    c.ebx = c.ebx;  // 004EF32A lea ebx, [ebx]
loc_004EF330:
    Push(c, c.esi);  // 004EF330 push esi
    c.ecx = c.esp + 0x24u;  // 004EF331 lea ecx, [esp+0x24]
    CallAt(c, 0x0011DF90, 0x004EF33A);  // 004EF335 call 0x0011DF90
    c.eax = R32(c.eax);  // 004EF33A mov eax, [eax]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x1u);  // 004EF33E mov dword ptr [esp+0x14], 0x01
    if (ua != 0) {  // 004EF346 jz 0x004EF34D
        c.eax = c.eax + 0x6u;  // 004EF348 add eax, 0x06
        goto loc_004EF34F;  // 004EF34B jmp 0x004EF34F
    }
    c.eax = 0u;  // 004EF34D xor eax, eax
loc_004EF34F:
    Push(c, c.eax);  // 004EF34F push eax
    Push(c, 0x83C34Cu);  // 004EF350 push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x004EF35B);  // 004EF355 call [0x009222E4]
    c.esp = c.esp + 0x8u;  // 004EF35B add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004EF35E lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004EF362 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EF36F);  // 004EF36A call 0x0011D640
    Push(c, 0x0u);  // 004EF36F push 0x00
    CallAt(c, 0x0011E540, 0x004EF376);  // 004EF371 call 0x0011E540
    c.esi = c.esi - 0x18u;  // 004EF376 sub esi, 0x18
    c.eax = 0u;  // 004EF379 xor eax, eax
    c.esp = c.esp + 0x4u;  // 004EF37B add esp, 0x04
    SetLow8(c.eax, (int32_t(c.esi) > int32_t(c.edi)) ? 1u : 0u);  // 004EF380 setnle al
    if (c.eax != 0) goto loc_004EF330;  // 004EF385 jnz 0x004EF330
loc_004EF387:
    Push(c, c.edi);  // 004EF387 push edi
    c.ecx = c.esp + 0xCu;  // 004EF388 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011DF90, 0x004EF391);  // 004EF38C call 0x0011DF90
    c.eax = R32(c.eax);  // 004EF391 mov eax, [eax]
    ua = c.eax;
    c.edi = Pop(c);  // 004EF395 pop edi
    W32(c.esp + 0x10u, 0x2u);  // 004EF396 mov dword ptr [esp+0x10], 0x02
    c.esi = Pop(c);  // 004EF39E pop esi
    if (ua != 0) {  // 004EF39F jz 0x004EF3A6
        c.eax = c.eax + 0x6u;  // 004EF3A1 add eax, 0x06
        goto loc_004EF3A8;  // 004EF3A4 jmp 0x004EF3A8
    }
    c.eax = 0u;  // 004EF3A6 xor eax, eax
loc_004EF3A8:
    Push(c, c.eax);  // 004EF3A8 push eax
    Push(c, 0x83C34Cu);  // 004EF3A9 push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x004EF3B4);  // 004EF3AE call [0x009222E4]
    c.esp = c.esp + 0x8u;  // 004EF3B4 add esp, 0x08
    c.ecx = c.esp;  // 004EF3B7 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 004EF3BA mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004EF3C7);  // 004EF3C2 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 004EF3C7 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004EF3CB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004EF3D2 add esp, 0x10
    return Ret(c);  // 004EF3D5 ret
}

// BroLvl_kasspass_EndOn_GetEntArray_ev5_sdk_target (004F1160): calls the script interface's Scr_EndOn, the script interface's GScr_GetEntArray ("ev5_sdk_target"), the script interface's GScr_Vehicle_SetTurretTargetEnt, the script interface's ScrEnt_GetOrigin, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's Scr_RandomFloatRange (2 times), the script interface's GScr_MoveTo; in an SEH frame, its script strings released
void BroLvl_kasspass_EndOn_GetEntArray_ev5_sdk_target(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F1160 push 0xFFFFFFFF
    Push(c, 0x346314u);  // 004F1162 push 0x346314
    c.eax = R32(c.fs_base);  // 004F1167 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F116D push eax
    W32(c.fs_base, c.esp);  // 004F116E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 004F1175 sub esp, 0x30
    Push(c, c.esi);  // 004F1178 push esi
    Push(c, c.edi);  // 004F1179 push edi
    c.edi = R32(c.esp + 0x48u);  // 004F117A mov edi, [esp+0x48]
    Push(c, 0x6730AE8u);  // 004F117E push 0x6730AE8
    Push(c, c.edi);  // 004F1183 push edi
    CallAt(c, R32(0x922188u), 0x004F118A);  // 004F1184 call [0x00922188]
    LoadSS(c, 0, R32(0x922EB8u));  // 004F118A movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x8u;  // 004F1192 add esp, 0x08
    Push(c, 0x7FFFC0u);  // 004F1195 push 0x7FFFC0
    c.ecx = c.esp + 0x4Cu;  // 004F119A lea ecx, [esp+0x4C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 004F119E movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004F11A4 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004F11AA movss [esp+0x14], xmm0
    CallAt(c, 0x0011EB50, 0x004F11B5);  // 004F11B0 call 0x0011EB50
    Push(c, 0x0u);  // 004F11B5 push 0x00
    Push(c, 0x0u);  // 004F11B7 push 0x00
    Push(c, 0x0u);  // 004F11B9 push 0x00
    c.eax = c.esp + 0x54u;  // 004F11BB lea eax, [esp+0x54]
    Push(c, 0xD786B4Cu);  // 004F11BF push 0xD786B4C
    Push(c, c.eax);  // 004F11C4 push eax
    W32(c.esp + 0x54u, 0x0u);  // 004F11C5 mov dword ptr [esp+0x54], 0x00
    CallAt(c, R32(0x9221C4u), 0x004F11D3);  // 004F11CD call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004F11D3 add esp, 0x14
    c.ecx = c.esp + 0x48u;  // 004F11D6 lea ecx, [esp+0x48]
    c.esi = c.eax;  // 004F11DA mov esi, eax
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 004F11DC mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F11E9);  // 004F11E4 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 004F11E9 xorps xmm0, xmm0
    c.ecx = c.esp + 0x20u;  // 004F11EC lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004F11F0 push ecx
    Push(c, c.esi);  // 004F11F1 push esi
    Push(c, c.edi);  // 004F11F2 push edi
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004F11F3 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004F11F9 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004F11FF movss [esp+0x34], xmm0
    CallAt(c, R32(0x9228CCu), 0x004F120B);  // 004F1205 call [0x009228CC]
    c.edx = c.esp + 0x38u;  // 004F120B lea edx, [esp+0x38]
    Push(c, c.esi);  // 004F120F push esi
    Push(c, c.edx);  // 004F1210 push edx
    CallAt(c, R32(0x922B20u), 0x004F1217);  // 004F1211 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004F1217 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004F1219 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004F121C mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.eax);  // 004F121F mov [esp+0x30], eax
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 004F1223 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBE8u);  // 004F1229 subss xmm0, [0x0083EBE8]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004F1231 movss [esp+0x3C], xmm0
    c.edi = R32(c.esp + 0x3Cu);  // 004F1237 mov edi, [esp+0x3C]
    c.esp = c.esp + 0x14u;  // 004F123B add esp, 0x14
    W32(c.esp + 0x14u, c.ecx);  // 004F123E mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.edx);  // 004F1242 mov [esp+0x18], edx
    goto loc_004F1250;  // 004F1246 jmp 0x004F1250
loc_004F1250:
    Push(c, 0x3F000000u);  // 004F1250 push 0x3F000000
    CallAt(c, R32(0x922230u), 0x004F125B);  // 004F1255 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F125B fadd [0x0083EB24]
    FstpF(c, c.esp);  // 004F1261 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004F1269);  // 004F1264 call 0x0011E4F0
    Push(c, 0x43800000u);  // 004F1269 push 0x43800000
    Push(c, 0xC3800000u);  // 004F126E push 0xC3800000
    CallAt(c, R32(0x922238u), 0x004F1279);  // 004F1273 call [0x00922238]
    Push(c, 0x43800000u);  // 004F1279 push 0x43800000
    FstpF(c, c.esp + 0x3Cu);  // 004F127E fstp [esp+0x3C]
    Push(c, 0xC3800000u);  // 004F1282 push 0xC3800000
    CallAt(c, R32(0x922238u), 0x004F128D);  // 004F1287 call [0x00922238]
    x87_push(c, double(F(c.esp + 0x40u)));  // 004F128D fld [esp+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F1291 fadd [esp+0x28]
    Push(c, 0x0u);  // 004F1295 push 0x00
    Push(c, 0x0u);  // 004F1297 push 0x00
    Push(c, 0x3E800000u);  // 004F1299 push 0x3E800000
    FstpF(c, c.esp + 0x40u);  // 004F129E fstp [esp+0x40]
    c.ecx = R32(c.esp + 0x40u);  // 004F12A2 mov ecx, [esp+0x40]
    c.eax = c.esp + 0x28u;  // 004F12A6 lea eax, [esp+0x28]
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004F12AA fadd [esp+0x38]
    Push(c, c.eax);  // 004F12AE push eax
    Push(c, c.esi);  // 004F12AF push esi
    FstpF(c, c.esp + 0x4Cu);  // 004F12B0 fstp [esp+0x4C]
    c.edx = R32(c.esp + 0x4Cu);  // 004F12B4 mov edx, [esp+0x4C]
    W32(c.esp + 0x30u, c.ecx);  // 004F12B8 mov [esp+0x30], ecx
    W32(c.esp + 0x34u, c.edx);  // 004F12BC mov [esp+0x34], edx
    W32(c.esp + 0x38u, c.edi);  // 004F12C0 mov [esp+0x38], edi
    CallAt(c, R32(0x922794u), 0x004F12CA);  // 004F12C4 call [0x00922794]
    c.esp = c.esp + 0x28u;  // 004F12CA add esp, 0x28
    goto loc_004F1250;  // 004F12CD jmp 0x004F1250
}

// BroLvl_kasspass_UseAnimTree_EndOn_kasspass_jeep_sniped (004F18C0): calls the script interface's GScr_UseAnimTree ("kasspass_jeep_sniped"), the script interface's Scr_EndOn, the script interface's GScr_GetTagAngles ("tag_driver", "tag_driver"), the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; sets to 1 the byte +0x50 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasspass_UseAnimTree_EndOn_kasspass_jeep_sniped(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F18C0 push 0xFFFFFFFF
    Push(c, 0x346372u);  // 004F18C2 push 0x346372
    c.eax = R32(c.fs_base);  // 004F18C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F18CD push eax
    W32(c.fs_base, c.esp);  // 004F18CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 004F18D5 sub esp, 0x38
    Push(c, c.ebx);  // 004F18D8 push ebx
    Push(c, c.ebp);  // 004F18D9 push ebp
    Push(c, c.esi);  // 004F18DA push esi
    Push(c, c.edi);  // 004F18DB push edi
    Push(c, 0x7FFA88u);  // 004F18DC push 0x7FFA88
    c.ecx = c.esp + 0x14u;  // 004F18E1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004F18EA);  // 004F18E5 call 0x0011EB50
    c.esi = R32(c.esp + 0x58u);  // 004F18EA mov esi, [esp+0x58]
    c.eax = c.esp + 0x10u;  // 004F18EE lea eax, [esp+0x10]
    Push(c, c.eax);  // 004F18F2 push eax
    Push(c, c.esi);  // 004F18F3 push esi
    W32(c.esp + 0x58u, 0x0u);  // 004F18F4 mov dword ptr [esp+0x58], 0x00
    CallAt(c, R32(0x9225F0u), 0x004F1902);  // 004F18FC call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 004F1902 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004F1905 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 004F1909 mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F1916);  // 004F1911 call 0x0011D640
    Push(c, 0x6088A08u);  // 004F1916 push 0x6088A08
    Push(c, c.esi);  // 004F191B push esi
    CallAt(c, R32(0x922188u), 0x004F1922);  // 004F191C call [0x00922188]
    c.ebp = R32(0x8C81F8u);  // 004F1922 mov ebp, [0x008C81F8]
    c.edi = R32(c.esp + 0x64u);  // 004F1928 mov edi, [esp+0x64]
    c.ebx = 0x54E3B2B6u;  // 004F192C mov ebx, 0x54E3B2B6
loc_004F1931:
    c.esp = c.esp + 0x8u;  // 004F1931 add esp, 0x08
    Push(c, 0x7F5C28u);  // 004F1934 push 0x7F5C28
    c.ecx = c.esp + 0x18u;  // 004F1939 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004F1942);  // 004F193D call 0x0011EB50
    Push(c, 0x7F5C28u);  // 004F1942 push 0x7F5C28
    c.ecx = c.esp + 0x5Cu;  // 004F1947 lea ecx, [esp+0x5C]
    W32(c.esp + 0x54u, 0x1u);  // 004F194B mov dword ptr [esp+0x54], 0x01
    CallAt(c, 0x0011EB50, 0x004F1958);  // 004F1953 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 004F1958 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x14u;  // 004F1960 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004F1964 push ecx
    c.edx = c.esp + 0x1Cu;  // 004F1965 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004F1969 push edx
    Push(c, c.edi);  // 004F196A push edi
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 004F196B mov byte ptr [esp+0x5C], 0x02
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004F1970 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004F1976 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004F197C movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x004F1988);  // 004F1982 call [0x00922620]
    c.eax = R32(c.esp + 0x24u);  // 004F1988 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 004F198C mov ecx, [esp+0x28]
    LoadSS(c, 0, R32(0x922EB8u));  // 004F1990 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x2Cu);  // 004F1998 mov edx, [esp+0x2C]
    W32(c.esp + 0x3Cu, c.eax);  // 004F199C mov [esp+0x3C], eax
    c.eax = c.esp + 0x64u;  // 004F19A0 lea eax, [esp+0x64]
    W32(c.esp + 0x40u, c.ecx);  // 004F19A4 mov [esp+0x40], ecx
    Push(c, c.eax);  // 004F19A8 push eax
    c.ecx = c.esp + 0x34u;  // 004F19A9 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004F19AD push ecx
    Push(c, c.edi);  // 004F19AE push edi
    W32(c.esp + 0x50u, c.edx);  // 004F19AF mov [esp+0x50], edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004F19B3 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004F19B9 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004F19BF movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x004F19CB);  // 004F19C5 call [0x0092261C]
    c.edx = R32(c.esp + 0x3Cu);  // 004F19CB mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 004F19CF mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 004F19D3 mov ecx, [esp+0x44]
    Push(c, c.ebp);  // 004F19D7 push ebp
    W32(c.esp + 0x58u, c.edx);  // 004F19D8 mov [esp+0x58], edx
    c.edx = c.esp + 0x4Cu;  // 004F19DC lea edx, [esp+0x4C]
    Push(c, c.edx);  // 004F19E0 push edx
    W32(c.esp + 0x60u, c.eax);  // 004F19E1 mov [esp+0x60], eax
    c.eax = c.esp + 0x5Cu;  // 004F19E5 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 004F19E9 push eax
    Push(c, 0x54E3B2B6u);  // 004F19EA push 0x54E3B2B6
    Push(c, c.esi);  // 004F19EF push esi
    W32(c.esp + 0x70u, c.ecx);  // 004F19F0 mov [esp+0x70], ecx
    CallAt(c, R32(0x9224C0u), 0x004F19FA);  // 004F19F4 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 004F19FA add esp, 0x2C
    c.ecx = c.esp + 0x58u;  // 004F19FD lea ecx, [esp+0x58]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 004F1A01 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x004F1A0B);  // 004F1A06 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004F1A0B lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 004F1A0F mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F1A1C);  // 004F1A17 call 0x0011D640
    Push(c, c.ebx);  // 004F1A1C push ebx
    Push(c, c.ecx);  // 004F1A1D push ecx
    c.eax = c.esp;  // 004F1A1E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004F1A20 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004F1A24 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004F1A2B);  // 004F1A26 call 0x0011E570
    goto loc_004F1931;  // 004F1A2B jmp 0x004F1931
}

// BroLvl_kasserine_pass_HowitzerShell (004F2630): calls Scr_WaitTill, the script interface's GScr_IsAlive, the script interface's GScr_Attach ("Tag_Weapon_Right", "Howitzer105_shell"), the script interface's Ent_StopScriptedAnim, the script interface's Ent_SetSightFlags, Scr_Wait, ScrField_hasweapon, BroScr_PutGunInHand, the script interface's ScrSentient_SetFloat_18, the script interface's GScr_SetGoalPosFromNode, the script interface's Scr_QueueNotify, Scr_Wait, the script interface's ScrActor_SetInt_7e8 (notify hashes 0xFFFFFFFF, 0x3F800000, 0x8B10F692); sets to 1 the byte +0x20 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_pass_HowitzerShell(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004F2630 push 0xFFFFFFFF
    Push(c, 0x34646Cu);  // 004F2632 push 0x34646C
    c.eax = R32(c.fs_base);  // 004F2637 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F263D push eax
    W32(c.fs_base, c.esp);  // 004F263E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004F2645 sub esp, 0x08
    Push(c, c.esi);  // 004F2648 push esi
    c.eax = 0xB660FB48u;  // 004F2649 mov eax, 0xB660FB48
    Push(c, c.eax);  // 004F264E push eax
    Push(c, c.ecx);  // 004F264F push ecx
    c.ecx = R32(c.esp + 0x24u);  // 004F2650 mov ecx, [esp+0x24]
    c.eax = c.esp;  // 004F2654 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004F2656 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004F265A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004F2661);  // 004F265C call 0x0011E570
    c.esi = R32(c.esp + 0x28u);  // 004F2661 mov esi, [esp+0x28]
    Push(c, c.esi);  // 004F2665 push esi
    CallAt(c, R32(0x922210u), 0x004F266C);  // 004F2666 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 004F266C add esp, 0x0C
    if (c.eax != 0) {  // 004F2671 jz 0x004F2759
        if (R32(c.esp + 0x28u) == 0x1u) {  // 004F267C jnz 0x004F26DA
            Push(c, 0x8000B4u);  // 004F267E push 0x8000B4
            c.ecx = c.esp + 0x8u;  // 004F2683 lea ecx, [esp+0x08]
            CallAt(c, 0x0011EB50, 0x004F268C);  // 004F2687 call 0x0011EB50
            Push(c, 0x8000A0u);  // 004F268C push 0x8000A0
            c.ecx = c.esp + 0x20u;  // 004F2691 lea ecx, [esp+0x20]
            W32(c.esp + 0x18u, 0x0u);  // 004F2695 mov dword ptr [esp+0x18], 0x00
            CallAt(c, 0x0011EB50, 0x004F26A2);  // 004F269D call 0x0011EB50
            c.edx = c.esp + 0x4u;  // 004F26A2 lea edx, [esp+0x04]
            Push(c, c.edx);  // 004F26A6 push edx
            c.eax = c.esp + 0x20u;  // 004F26A7 lea eax, [esp+0x20]
            Push(c, c.eax);  // 004F26AB push eax
            Push(c, c.esi);  // 004F26AC push esi
            W8(c.esp + 0x20u, uint8_t(0x1u));  // 004F26AD mov byte ptr [esp+0x20], 0x01
            CallAt(c, R32(0x9224D8u), 0x004F26B8);  // 004F26B2 call [0x009224D8]
            c.esp = c.esp + 0xCu;  // 004F26B8 add esp, 0x0C
            c.ecx = c.esp + 0x1Cu;  // 004F26BB lea ecx, [esp+0x1C]
            W8(c.esp + 0x14u, uint8_t(0x0u));  // 004F26BF mov byte ptr [esp+0x14], 0x00
            CallAt(c, 0x0011D640, 0x004F26C9);  // 004F26C4 call 0x0011D640
            c.ecx = c.esp + 0x4u;  // 004F26C9 lea ecx, [esp+0x04]
            W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004F26CD mov dword ptr [esp+0x14], 0xFFFFFFFF
            CallAt(c, 0x0011D640, 0x004F26DA);  // 004F26D5 call 0x0011D640
        }
        Push(c, c.esi);  // 004F26DA push esi
        CallAt(c, R32(0x9224C8u), 0x004F26E1);  // 004F26DB call [0x009224C8]
        Push(c, 0x0u);  // 004F26E1 push 0x00
        Push(c, 0x0u);  // 004F26E3 push 0x00
        Push(c, 0x0u);  // 004F26E5 push 0x00
        Push(c, c.esi);  // 004F26E7 push esi
        CallAt(c, R32(0x9223A0u), 0x004F26EE);  // 004F26E8 call [0x009223A0]
        Push(c, 0x0u);  // 004F26EE push 0x00
        CallAt(c, 0x0011E4F0, 0x004F26F5);  // 004F26F0 call 0x0011E4F0
        c.esp = c.esp + 0x14u;  // 004F26F5 add esp, 0x14
        c.eax = c.esp;  // 004F26F8 mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 004F26FA mov [esp+0x0C], esp
        W32(c.eax, c.esi);  // 004F26FE mov [eax], esi
        CallAt(c, 0x001951F0, 0x004F2705);  // 004F2700 call 0x001951F0
        W32(c.eax, 0x1u);  // 004F2705 mov dword ptr [eax], 0x01
        c.esp = c.esp + 0x4u;  // 004F270B add esp, 0x04
        c.eax = 0x7151174u;  // 004F270E mov eax, 0x7151174
        Push(c, c.eax);  // 004F2713 push eax
        Push(c, c.ecx);  // 004F2714 push ecx
        c.eax = c.esp;  // 004F2715 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 004F2717 mov [esp+0x10], esp
        W32(c.eax, c.esi);  // 004F271B mov [eax], esi
        CallAt(c, 0x001AD3F0, 0x004F2722);  // 004F271D call 0x001AD3F0
        Push(c, 0x3F800000u);  // 004F2722 push 0x3F800000
        Push(c, c.esi);  // 004F2727 push esi
        CallAt(c, R32(0x922DF4u), 0x004F272E);  // 004F2728 call [0x00922DF4]
        c.ecx = c.esp + 0x34u;  // 004F272E lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 004F2732 push ecx
        Push(c, c.esi);  // 004F2733 push esi
        CallAt(c, R32(0x922688u), 0x004F273A);  // 004F2734 call [0x00922688]
        Push(c, 0x8B10F692u);  // 004F273A push 0x8B10F692
        Push(c, c.esi);  // 004F273F push esi
        CallAt(c, R32(0x9221A4u), 0x004F2746);  // 004F2740 call [0x009221A4]
        Push(c, 0x0u);  // 004F2746 push 0x00
        CallAt(c, 0x0011E4F0, 0x004F274D);  // 004F2748 call 0x0011E4F0
        Push(c, 0x0u);  // 004F274D push 0x00
        Push(c, c.esi);  // 004F274F push esi
        CallAt(c, R32(0x922D14u), 0x004F2756);  // 004F2750 call [0x00922D14]
        c.esp = c.esp + 0x2Cu;  // 004F2756 add esp, 0x2C
    }
    c.ecx = R32(c.esp + 0xCu);  // 004F2759 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 004F275D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004F2764 pop esi
    c.esp = c.esp + 0x14u;  // 004F2765 add esp, 0x14
    return Ret(c);  // 004F2768 ret
}

// BroLvl_kasspass_pass_ObjectivesMeetCommander_Wait_escort_engineers_objective_c_Wait_Wait_Wait_molloy2829 (004F4E60): calls BroLvl_kasspass_pass_ObjectivesMeetCommander_Wait_escort_engineers_objective_c_Wait_Wait, Scr_Wait, the script interface's Scr_QueueNotify, Scr_Wait (6 times), the script interface's Scr_QueueNotify, Scr_Wait (3 times), the script interface's GScr_GetEntArray ("molloy2829"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x605D2365, 0xD08EA204); in an SEH frame, its script strings released
void BroLvl_kasspass_pass_ObjectivesMeetCommander_Wait_escort_engineers_objective_c_Wait_Wait_Wait_molloy2829(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004F4E60 push 0xFFFFFFFF
    Push(c, 0x3465AEu);  // 004F4E62 push 0x3465AE
    c.eax = R32(c.fs_base);  // 004F4E67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004F4E6D push eax
    W32(c.fs_base, c.esp);  // 004F4E6E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004F4E75 push ecx
    c.eax = R32(0x921DBCu);  // 004F4E76 mov eax, [0x00921DBC]
    Push(c, c.esi);  // 004F4E7B push esi
    Push(c, c.edi);  // 004F4E7C push edi
    Push(c, c.ecx);  // 004F4E7D push ecx
    c.ecx = R32(c.esp + 0x20u);  // 004F4E7E mov ecx, [esp+0x20]
    W32(c.eax + 0x9D0u, 0x3u);  // 004F4E82 mov dword ptr [eax+0x9D0], 0x03
    c.eax = c.esp;  // 004F4E8C mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F4E8E mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004F4E92 mov [eax], ecx
    CallAt(c, 0x004EEFF0, 0x004F4E99);  // 004F4E94 call 0x004EEFF0
    Push(c, 0x0u);  // 004F4E99 push 0x00
    CallAt(c, 0x0011E4F0, 0x004F4EA0);  // 004F4E9B call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004F4EA0 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 004F4EA5 add esp, 0x08
    if (c.eax != 0) {  // 004F4EAA jz 0x004F4EB1
        c.eax = c.eax + 0x4u;  // 004F4EAC add eax, 0x04
        goto loc_004F4EB3;  // 004F4EAF jmp 0x004F4EB3
    }
    c.eax = 0u;  // 004F4EB1 xor eax, eax
loc_004F4EB3:
    c.eax = R32(c.eax);  // 004F4EB3 mov eax, [eax]
    Push(c, 0x605D2365u);  // 004F4EB5 push 0x605D2365
    Push(c, c.eax);  // 004F4EBA push eax
    CallAt(c, R32(0x9221A4u), 0x004F4EC1);  // 004F4EBB call [0x009221A4]
    Push(c, 0x0u);  // 004F4EC1 push 0x00
    CallAt(c, 0x0011E4F0, 0x004F4EC8);  // 004F4EC3 call 0x0011E4F0
    Push(c, 0x0u);  // 004F4EC8 push 0x00
    CallAt(c, 0x0011E4F0, 0x004F4ECF);  // 004F4ECA call 0x0011E4F0
    Push(c, 0x0u);  // 004F4ECF push 0x00
    CallAt(c, 0x0011E4F0, 0x004F4ED6);  // 004F4ED1 call 0x0011E4F0
    Push(c, 0x0u);  // 004F4ED6 push 0x00
    CallAt(c, 0x0011E4F0, 0x004F4EDD);  // 004F4ED8 call 0x0011E4F0
    Push(c, 0x0u);  // 004F4EDD push 0x00
    CallAt(c, 0x0011E4F0, 0x004F4EE4);  // 004F4EDF call 0x0011E4F0
    Push(c, 0x0u);  // 004F4EE4 push 0x00
    CallAt(c, 0x0011E4F0, 0x004F4EEB);  // 004F4EE6 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 004F4EEB mov eax, [0x00921DBC]
    c.esp = c.esp + 0x20u;  // 004F4EF0 add esp, 0x20
    if (c.eax != 0) {  // 004F4EF5 jz 0x004F4EFC
        c.eax = c.eax + 0x4u;  // 004F4EF7 add eax, 0x04
        goto loc_004F4EFE;  // 004F4EFA jmp 0x004F4EFE
    }
    c.eax = 0u;  // 004F4EFC xor eax, eax
loc_004F4EFE:
    c.eax = R32(c.eax);  // 004F4EFE mov eax, [eax]
    Push(c, 0xD08EA204u);  // 004F4F00 push 0xD08EA204
    Push(c, c.eax);  // 004F4F05 push eax
    CallAt(c, R32(0x9221A4u), 0x004F4F0C);  // 004F4F06 call [0x009221A4]
    Push(c, 0x0u);  // 004F4F0C push 0x00
    CallAt(c, 0x0011E4F0, 0x004F4F13);  // 004F4F0E call 0x0011E4F0
    Push(c, 0x0u);  // 004F4F13 push 0x00
    CallAt(c, 0x0011E4F0, 0x004F4F1A);  // 004F4F15 call 0x0011E4F0
    Push(c, 0x0u);  // 004F4F1A push 0x00
    CallAt(c, 0x0011E4F0, 0x004F4F21);  // 004F4F1C call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 004F4F21 add esp, 0x14
    Push(c, 0x800184u);  // 004F4F24 push 0x800184
    c.ecx = c.esp + 0x20u;  // 004F4F29 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004F4F32);  // 004F4F2D call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 004F4F32 mov eax, [0x00921DBC]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 004F4F39 mov dword ptr [esp+0x14], 0x00
    if (ua != 0) {  // 004F4F41 jz 0x004F4F48
        c.esi = c.eax + 0x4u;  // 004F4F43 lea esi, [eax+0x04]
        goto loc_004F4F4A;  // 004F4F46 jmp 0x004F4F4A
    }
    c.esi = 0u;  // 004F4F48 xor esi, esi
loc_004F4F4A:
    Push(c, 0x0u);  // 004F4F4A push 0x00
    Push(c, 0x0u);  // 004F4F4C push 0x00
    Push(c, 0x0u);  // 004F4F4E push 0x00
    c.edx = c.esp + 0x28u;  // 004F4F50 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 004F4F54 push 0xD786B4C
    Push(c, c.edx);  // 004F4F59 push edx
    CallAt(c, R32(0x9221C4u), 0x004F4F60);  // 004F4F5A call [0x009221C4]
    c.esi = R32(c.esi);  // 004F4F60 mov esi, [esi]
    Push(c, 0x10u);  // 004F4F62 push 0x10
    c.edi = c.eax;  // 004F4F64 mov edi, eax
    CallAt(c, R32(0x922928u), 0x004F4F6C);  // 004F4F66 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 004F4F6C add esp, 0x18
    if (c.eax != 0) {  // 004F4F71 jz 0x004F4F88
        W32(c.eax, 0x7F4A28u);  // 004F4F73 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x4F29E0u);  // 004F4F79 mov dword ptr [eax+0x04], 0x4F29E0
        W32(c.eax + 0x8u, c.esi);  // 004F4F80 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 004F4F83 mov [eax+0x0C], edi
        goto loc_004F4F8A;  // 004F4F86 jmp 0x004F4F8A
    }
    c.eax = 0u;  // 004F4F88 xor eax, eax
loc_004F4F8A:
    Push(c, 0x0u);  // 004F4F8A push 0x00
    Push(c, c.eax);  // 004F4F8C push eax
    Push(c, c.esi);  // 004F4F8D push esi
    Push(c, 0x0u);  // 004F4F8E push 0x00
    Push(c, 0x0u);  // 004F4F90 push 0x00
    Push(c, 0x0u);  // 004F4F92 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004F4F9A);  // 004F4F94 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004F4F9A add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 004F4F9D lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004F4FA1 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004F4FAE);  // 004F4FA9 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 004F4FAE mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 004F4FB2 pop edi
    W32(c.fs_base, c.ecx);  // 004F4FB3 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004F4FBA pop esi
    c.esp = c.esp + 0x10u;  // 004F4FBB add esp, 0x10
    return Ret(c);  // 004F4FBE ret
}

// BroLvl_kasspass_Wait_pass_PlayDialogWithNotify_KPA_ADDL05_HAW_Getonthat5 (004F5210): calls Scr_Wait, BroLvl_kasserine_pass_PlayDialogWithNotify ("KPA_ADDL05_HAW_Getonthat5"), Scr_Wait, BroLvl_kasserine_pass_PlayDialogWithNotify ("KPA_ADDL08_DEN_SargeWeain"), Scr_Wait, BroLvl_kasserine_pass_PlayDialogWithNotify ("KPA_ADDL09_HAW_Shutthehel"), BroLvl_kasserine_pass_PlayDialogWithNotify ("KPA_ADDL05_HAW_Ineedyouon"), Scr_Wait, BroLvl_kasserine_pass_PlayDialogWithNotify ("KPA_ADDL07_HAW_Holdyourpo")
void BroLvl_kasspass_Wait_pass_PlayDialogWithNotify_KPA_ADDL05_HAW_Getonthat5(X86Context& c) {
    Push(c, c.ecx);  // 004F5210 push ecx
    c.eax = R32(0x921DBCu);  // 004F5211 mov eax, [0x00921DBC]
    Push(c, 0x41700000u);  // 004F5216 push 0x41700000
    W8(c.eax + 0x84Du, uint8_t(0x0u));  // 004F521B mov byte ptr [eax+0x84D], 0x00
    CallAt(c, 0x0011E4F0, 0x004F5227);  // 004F5222 call 0x0011E4F0
    c.ecx = R32(0x921DBCu);  // 004F5227 mov ecx, [0x00921DBC]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x84Du)));  // 004F522D mov al, byte ptr [ecx+0x84D]
    c.esp = c.esp + 0x4u;  // 004F5233 add esp, 0x04
    if ((c.eax & 0xFF) == 0) {  // 004F5238 jnz 0x004F5272
        Push(c, c.ecx);  // 004F523A push ecx
        W32(c.esp + 0x4u, c.esp);  // 004F523B mov [esp+0x04], esp
        c.eax = c.esp;  // 004F523F mov eax, esp
        Push(c, c.ecx);  // 004F5241 push ecx
        c.ecx = c.esp;  // 004F5242 mov ecx, esp
        W32(c.esp + 0x8u, c.esp);  // 004F5244 mov [esp+0x08], esp
        Push(c, 0x80023Cu);  // 004F5248 push 0x80023C
        W8(c.eax, uint8_t(0x1u));  // 004F524D mov byte ptr [eax], 0x01
        CallAt(c, 0x0011EB50, 0x004F5255);  // 004F5250 call 0x0011EB50
        c.edx = R32(0x921DBCu);  // 004F5255 mov edx, [0x00921DBC]
        Push(c, c.ecx);  // 004F525B push ecx
        c.ecx = R32(c.edx + 0x880u);  // 004F525C mov ecx, [edx+0x880]
        c.eax = c.esp;  // 004F5262 mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 004F5264 mov [esp+0x0C], esp
        W32(c.eax, c.ecx);  // 004F5268 mov [eax], ecx
        CallAt(c, 0x004F4900, 0x004F526F);  // 004F526A call 0x004F4900
        c.esp = c.esp + 0xCu;  // 004F526F add esp, 0x0C
    }
    Push(c, 0x40E00000u);  // 004F5272 push 0x40E00000
    CallAt(c, 0x0011E4F0, 0x004F527C);  // 004F5277 call 0x0011E4F0
    W32(c.esp + 0x4u, c.esp);  // 004F527C mov [esp+0x04], esp
    c.eax = c.esp;  // 004F5280 mov eax, esp
    Push(c, c.ecx);  // 004F5282 push ecx
    c.ecx = c.esp;  // 004F5283 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004F5285 mov [esp+0x08], esp
    Push(c, 0x800220u);  // 004F5289 push 0x800220
    W8(c.eax, uint8_t(0x1u));  // 004F528E mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x004F5296);  // 004F5291 call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 004F5296 mov edx, [0x00921DBC]
    Push(c, c.ecx);  // 004F529C push ecx
    c.ecx = R32(c.edx + 0x974u);  // 004F529D mov ecx, [edx+0x974]
    c.eax = c.esp;  // 004F52A3 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F52A5 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004F52A9 mov [eax], ecx
    CallAt(c, 0x004F4900, 0x004F52B0);  // 004F52AB call 0x004F4900
    Push(c, 0x3DCCCCCDu);  // 004F52B0 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004F52BA);  // 004F52B5 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004F52BA add esp, 0x0C
    W32(c.esp + 0x4u, c.esp);  // 004F52BD mov [esp+0x04], esp
    c.eax = c.esp;  // 004F52C1 mov eax, esp
    Push(c, c.ecx);  // 004F52C3 push ecx
    c.ecx = c.esp;  // 004F52C4 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004F52C6 mov [esp+0x08], esp
    Push(c, 0x800204u);  // 004F52CA push 0x800204
    W8(c.eax, uint8_t(0x1u));  // 004F52CF mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x004F52D7);  // 004F52D2 call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 004F52D7 mov edx, [0x00921DBC]
    Push(c, c.ecx);  // 004F52DD push ecx
    c.ecx = R32(c.edx + 0x880u);  // 004F52DE mov ecx, [edx+0x880]
    c.eax = c.esp;  // 004F52E4 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F52E6 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004F52EA mov [eax], ecx
    CallAt(c, 0x004F4900, 0x004F52F1);  // 004F52EC call 0x004F4900
    c.edx = R32(0x921DBCu);  // 004F52F1 mov edx, [0x00921DBC]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x84Du)));  // 004F52F7 mov al, byte ptr [edx+0x84D]
    c.esp = c.esp + 0xCu;  // 004F52FD add esp, 0x0C
    if ((c.eax & 0xFF) == 0) {  // 004F5302 jnz 0x004F533C
        Push(c, c.ecx);  // 004F5304 push ecx
        W32(c.esp + 0x4u, c.esp);  // 004F5305 mov [esp+0x04], esp
        c.eax = c.esp;  // 004F5309 mov eax, esp
        Push(c, c.ecx);  // 004F530B push ecx
        c.ecx = c.esp;  // 004F530C mov ecx, esp
        W32(c.esp + 0x8u, c.esp);  // 004F530E mov [esp+0x08], esp
        Push(c, 0x8001E8u);  // 004F5312 push 0x8001E8
        W8(c.eax, uint8_t(0x1u));  // 004F5317 mov byte ptr [eax], 0x01
        CallAt(c, 0x0011EB50, 0x004F531F);  // 004F531A call 0x0011EB50
        Push(c, c.ecx);  // 004F531F push ecx
        c.ecx = R32(0x921DBCu);  // 004F5320 mov ecx, [0x00921DBC]
        c.edx = R32(c.ecx + 0x880u);  // 004F5326 mov edx, [ecx+0x880]
        c.eax = c.esp;  // 004F532C mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 004F532E mov [esp+0x0C], esp
        W32(c.eax, c.edx);  // 004F5332 mov [eax], edx
        CallAt(c, 0x004F4900, 0x004F5339);  // 004F5334 call 0x004F4900
        c.esp = c.esp + 0xCu;  // 004F5339 add esp, 0x0C
    }
    Push(c, 0x41200000u);  // 004F533C push 0x41200000
    CallAt(c, 0x0011E4F0, 0x004F5346);  // 004F5341 call 0x0011E4F0
    W32(c.esp + 0x4u, c.esp);  // 004F5346 mov [esp+0x04], esp
    c.eax = c.esp;  // 004F534A mov eax, esp
    Push(c, c.ecx);  // 004F534C push ecx
    c.ecx = c.esp;  // 004F534D mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004F534F mov [esp+0x08], esp
    Push(c, 0x8001CCu);  // 004F5353 push 0x8001CC
    W8(c.eax, uint8_t(0x1u));  // 004F5358 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x004F5360);  // 004F535B call 0x0011EB50
    Push(c, c.ecx);  // 004F5360 push ecx
    c.ecx = R32(0x921DBCu);  // 004F5361 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x880u);  // 004F5367 mov edx, [ecx+0x880]
    c.eax = c.esp;  // 004F536D mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004F536F mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 004F5373 mov [eax], edx
    CallAt(c, 0x004F4900, 0x004F537A);  // 004F5375 call 0x004F4900
    c.esp = c.esp + 0x10u;  // 004F537A add esp, 0x10
    return Ret(c);  // 004F537D ret
}

// BroLvl_kasserine_pass_VehicleExplode (004FB0E0): calls ScrCall_ScrEnt_GetModel, ScrField_Slot_D6EAFAD9 ("_d1"), ScrField_Slot_D70ABFB1 ("explo_metal_rand"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, ScrField_Slot_CC2BACA1 ("vehicle_explode"), ScrField_Slot_D6EAFAD9, the script interface's GScr_SetModel, ScrField_Slot_CC2BACA1, the script interface's GScr_PlaySound; sets to 1 the byte +0x20 of an object it holds (the level object for a notify); threads of BroScr_VehicleDeathThink; in an SEH frame, its script strings released
void BroLvl_kasserine_pass_VehicleExplode(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004FB0E0 push 0xFFFFFFFF
    Push(c, 0x346AA2u);  // 004FB0E2 push 0x346AA2
    c.eax = R32(c.fs_base);  // 004FB0E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FB0ED push eax
    W32(c.fs_base, c.esp);  // 004FB0EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004FB0F5 sub esp, 0x0C
    Push(c, c.esi);  // 004FB0F8 push esi
    c.eax = c.esp + 0x8u;  // 004FB0F9 lea eax, [esp+0x08]
    Push(c, c.eax);  // 004FB0FD push eax
    c.ecx = c.esp + 0x24u;  // 004FB0FE lea ecx, [esp+0x24]
    CallAt(c, 0x00119DE0, 0x004FB107);  // 004FB102 call 0x00119DE0
    Push(c, 0x800180u);  // 004FB107 push 0x800180
    Push(c, c.eax);  // 004FB10C push eax
    c.ecx = c.esp + 0xCu;  // 004FB10D lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004FB111 push ecx
    W32(c.esp + 0x24u, 0x0u);  // 004FB112 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EEC0, 0x004FB11F);  // 004FB11A call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 004FB11F add esp, 0x0C
    c.esi = R32(c.esp + 0x20u);  // 004FB122 mov esi, [esp+0x20]
    Push(c, c.eax);  // 004FB126 push eax
    Push(c, c.ecx);  // 004FB127 push ecx
    c.eax = c.esp;  // 004FB128 mov eax, esp
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 004FB12A mov byte ptr [esp+0x20], 0x01
    W32(c.esp + 0x14u, c.esp);  // 004FB12F mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 004FB133 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004FB13A);  // 004FB135 call 0x0012CF80
    c.esp = c.esp + 0x4u;  // 004FB13A add esp, 0x04
    c.ecx = c.eax;  // 004FB13D mov ecx, eax
    CallAt(c, 0x0011D600, 0x004FB144);  // 004FB13F call 0x0011D600
    c.ecx = c.esp + 0x4u;  // 004FB144 lea ecx, [esp+0x04]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 004FB148 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x004FB152);  // 004FB14D call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 004FB152 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004FB156 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FB163);  // 004FB15E call 0x0011D640
    Push(c, 0x8007A8u);  // 004FB163 push 0x8007A8
    Push(c, c.ecx);  // 004FB168 push ecx
    c.eax = c.esp;  // 004FB169 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004FB16B mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 004FB16F mov [eax], esi
    CallAt(c, 0x0012E570, 0x004FB176);  // 004FB171 call 0x0012E570
    c.esp = c.esp + 0x4u;  // 004FB176 add esp, 0x04
    c.ecx = c.eax;  // 004FB179 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004FB180);  // 004FB17B call 0x0011DD20
    Push(c, 0xCu);  // 004FB180 push 0x0C
    CallAt(c, R32(0x922928u), 0x004FB188);  // 004FB182 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004FB188 add esp, 0x04
    if (c.eax != 0) {  // 004FB18D jz 0x004FB1A1
        W32(c.eax, 0x7F5BA0u);  // 004FB18F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x13EBC0u);  // 004FB195 mov dword ptr [eax+0x04], 0x13EBC0
        W32(c.eax + 0x8u, c.esi);  // 004FB19C mov [eax+0x08], esi
        goto loc_004FB1A3;  // 004FB19F jmp 0x004FB1A3
    }
    c.eax = 0u;  // 004FB1A1 xor eax, eax
loc_004FB1A3:
    Push(c, 0x0u);  // 004FB1A3 push 0x00
    Push(c, c.eax);  // 004FB1A5 push eax
    Push(c, c.esi);  // 004FB1A6 push esi
    Push(c, 0x0u);  // 004FB1A7 push 0x00
    Push(c, 0x0u);  // 004FB1A9 push 0x00
    Push(c, 0x0u);  // 004FB1AB push 0x00
    CallAt(c, R32(0x92216Cu), 0x004FB1B3);  // 004FB1AD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004FB1B3 add esp, 0x18
    c.eax = 0x10A95EAEu;  // 004FB1B6 mov eax, 0x10A95EAE
    Push(c, c.eax);  // 004FB1BB push eax
    Push(c, c.ecx);  // 004FB1BC push ecx
    c.eax = c.esp;  // 004FB1BD mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004FB1BF mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 004FB1C3 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004FB1CA);  // 004FB1C5 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004FB1CA add esp, 0x08
    Push(c, 0x7F4E40u);  // 004FB1CD push 0x7F4E40
    Push(c, c.ecx);  // 004FB1D2 push ecx
    c.eax = c.esp;  // 004FB1D3 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004FB1D5 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 004FB1D9 mov [eax], esi
    CallAt(c, 0x0012BC60, 0x004FB1E0);  // 004FB1DB call 0x0012BC60
    c.esp = c.esp + 0x4u;  // 004FB1E0 add esp, 0x04
    c.ecx = c.eax;  // 004FB1E3 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004FB1EA);  // 004FB1E5 call 0x0011DD20
    Push(c, c.ecx);  // 004FB1EA push ecx
    c.eax = c.esp;  // 004FB1EB mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004FB1ED mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004FB1F1 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004FB1F8);  // 004FB1F3 call 0x0012CF80
    Push(c, 0x0u);  // 004FB1F8 push 0x00
    Push(c, c.eax);  // 004FB1FA push eax
    Push(c, c.esi);  // 004FB1FB push esi
    CallAt(c, R32(0x922548u), 0x004FB202);  // 004FB1FC call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004FB202 add esp, 0x0C
    c.eax = c.esp;  // 004FB205 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004FB207 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004FB20B mov [eax], esi
    CallAt(c, 0x0012BC60, 0x004FB212);  // 004FB20D call 0x0012BC60
    Push(c, 0x0u);  // 004FB212 push 0x00
    Push(c, 0x0u);  // 004FB214 push 0x00
    Push(c, 0x2C5B1495u);  // 004FB216 push 0x2C5B1495
    Push(c, c.eax);  // 004FB21B push eax
    Push(c, c.esi);  // 004FB21C push esi
    CallAt(c, R32(0x9221DCu), 0x004FB223);  // 004FB21D call [0x009221DC]
    c.ecx = R32(c.esp + 0x28u);  // 004FB223 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 004FB227 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 004FB22A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004FB231 pop esi
    c.esp = c.esp + 0x18u;  // 004FB232 add esp, 0x18
    return Ret(c);  // 004FB235 ret
}

// BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find (004FF420): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_Wait, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, 0x4FF360, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_Wait, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0xC5DC77E2, 0x54E3B2B6); in an SEH frame, its script strings released
void BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004FF420 push 0xFFFFFFFF
    Push(c, 0x34704Eu);  // 004FF422 push 0x34704E
    c.eax = R32(c.fs_base);  // 004FF427 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FF42D push eax
    W32(c.fs_base, c.esp);  // 004FF42E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 004FF435 sub esp, 0x30
    Push(c, c.esi);  // 004FF438 push esi
    Push(c, c.edi);  // 004FF439 push edi
    c.esi = R32(c.esp + 0x48u);  // 004FF43A mov esi, [esp+0x48]
    Push(c, c.esi);  // 004FF43E push esi
    W32(c.esp + 0x44u, 0x0u);  // 004FF43F mov dword ptr [esp+0x44], 0x00
    CallAt(c, 0x0011DB20, 0x004FF44C);  // 004FF447 call 0x0011DB20
    c.edi = c.eax;  // 004FF44C mov edi, eax
    c.esp = c.esp + 0x4u;  // 004FF44E add esp, 0x04
    if (c.edi == 0) {  // 004FF453 jnz 0x004FF45A
        c.edi = 0x922E94u;  // 004FF455 mov edi, 0x922E94
    }
    Push(c, 0xC5DC77E2u);  // 004FF45A push 0xC5DC77E2
    c.ecx = c.edi;  // 004FF45F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004FF466);  // 004FF461 call 0x0011DB70
    if (c.eax == 0) {  // 004FF468 jnz 0x004FF484
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004FF46A mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x48u, uint8_t((c.eax & 0xFF)));  // 004FF46F mov byte ptr [esp+0x48], al
        c.ecx = R32(c.esp + 0x48u);  // 004FF473 mov ecx, [esp+0x48]
        Push(c, c.ecx);  // 004FF477 push ecx
        Push(c, 0xC5DC77E2u);  // 004FF478 push 0xC5DC77E2
        c.ecx = c.edi;  // 004FF47D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004FF484);  // 004FF47F call 0x0011EA10
    }
    Push(c, 0x0u);  // 004FF484 push 0x00
    W8(c.eax, uint8_t(0x1u));  // 004FF486 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011E4F0, 0x004FF48E);  // 004FF489 call 0x0011E4F0
    c.edx = c.esp + 0x24u;  // 004FF48E lea edx, [esp+0x24]
    Push(c, c.esi);  // 004FF492 push esi
    Push(c, c.edx);  // 004FF493 push edx
    CallAt(c, R32(0x922BA0u), 0x004FF49A);  // 004FF494 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 004FF49A mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 004FF49C mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 004FF4A0 mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 004FF4A3 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 004FF4A7 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 004FF4AA lea ecx, [esp+0x38]
    Push(c, c.esi);  // 004FF4AE push esi
    Push(c, c.ecx);  // 004FF4AF push ecx
    W32(c.esp + 0x24u, c.eax);  // 004FF4B0 mov [esp+0x24], eax
    CallAt(c, R32(0x922B20u), 0x004FF4BA);  // 004FF4B4 call [0x00922B20]
    c.edx = R32(c.eax);  // 004FF4BA mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 004FF4BC mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 004FF4C0 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 004FF4C3 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004FF4C7 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x60u);  // 004FF4CA mov eax, [esp+0x60]
    Push(c, c.eax);  // 004FF4CE push eax
    c.ecx = c.esp + 0x20u;  // 004FF4CF lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004FF4D3 push ecx
    W32(c.esp + 0x38u, c.edx);  // 004FF4D4 mov [esp+0x38], edx
    c.edx = c.esp + 0x30u;  // 004FF4D8 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004FF4DC push edx
    Push(c, 0xA5C7736u);  // 004FF4DD push 0xA5C7736
    Push(c, c.esi);  // 004FF4E2 push esi
    CallAt(c, R32(0x9224C0u), 0x004FF4E9);  // 004FF4E3 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 004FF4E9 add esp, 0x24
    c.eax = c.esp;  // 004FF4EC mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 004FF4EE mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 004FF4F2 mov [eax], esi
    CallAt(c, 0x004FF360, 0x004FF4F9);  // 004FF4F4 call 0x004FF360
    Push(c, c.esi);  // 004FF4F9 push esi
    CallAt(c, 0x0011DB20, 0x004FF4FF);  // 004FF4FA call 0x0011DB20
    c.edi = c.eax;  // 004FF4FF mov edi, eax
    c.esp = c.esp + 0x8u;  // 004FF501 add esp, 0x08
    if (c.edi == 0) {  // 004FF506 jnz 0x004FF50D
        c.edi = 0x922E94u;  // 004FF508 mov edi, 0x922E94
    }
    Push(c, 0xC5DC77E2u);  // 004FF50D push 0xC5DC77E2
    c.ecx = c.edi;  // 004FF512 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004FF519);  // 004FF514 call 0x0011DB70
    if (c.eax == 0) {  // 004FF51B jnz 0x004FF537
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004FF51D mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x48u, uint8_t((c.eax & 0xFF)));  // 004FF522 mov byte ptr [esp+0x48], al
        c.ecx = R32(c.esp + 0x48u);  // 004FF526 mov ecx, [esp+0x48]
        Push(c, c.ecx);  // 004FF52A push ecx
        Push(c, 0xC5DC77E2u);  // 004FF52B push 0xC5DC77E2
        c.ecx = c.edi;  // 004FF530 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x004FF537);  // 004FF532 call 0x0011EA10
    }
    Push(c, 0x0u);  // 004FF537 push 0x00
    W8(c.eax, uint8_t(0x0u));  // 004FF539 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011E4F0, 0x004FF541);  // 004FF53C call 0x0011E4F0
    Push(c, 0x54E3B2B6u);  // 004FF541 push 0x54E3B2B6
    Push(c, c.esi);  // 004FF546 push esi
    CallAt(c, R32(0x9221A4u), 0x004FF54D);  // 004FF547 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 004FF54D add esp, 0x0C
    c.ecx = c.esp + 0x50u;  // 004FF550 lea ecx, [esp+0x50]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 004FF554 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FF561);  // 004FF55C call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 004FF561 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 004FF565 pop edi
    W32(c.fs_base, c.ecx);  // 004FF566 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004FF56D pop esi
    c.esp = c.esp + 0x3Cu;  // 004FF56E add esp, 0x3C
    return Ret(c);  // 004FF571 ret
}

// BroLvl_kasserine_pass_StopScriptedTargetting (00500220): calls the script interface's Scr_EndOn, Scr_EndOnString ("stop scripted targetting"), Scr_GetEntArray ("e3_tiger_targets"), the script interface's Scr_RandomInt, DynArray_Resize, BroLvl_kasserine_pass_ForceKillOnDeath, the script interface's Scr_RandomFloat, Scr_Wait; sets to 1 the byte +0x34 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_pass_StopScriptedTargetting(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00500220 push 0xFFFFFFFF
    Push(c, 0x3470EAu);  // 00500222 push 0x3470EA
    c.eax = R32(c.fs_base);  // 00500227 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050022D push eax
    W32(c.fs_base, c.esp);  // 0050022E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00500235 sub esp, 0x10
    Push(c, c.ebx);  // 00500238 push ebx
    Push(c, c.esi);  // 00500239 push esi
    Push(c, c.edi);  // 0050023A push edi
    c.edi = R32(c.esp + 0x2Cu);  // 0050023B mov edi, [esp+0x2C]
    Push(c, 0x6730AE8u);  // 0050023F push 0x6730AE8
    Push(c, c.edi);  // 00500244 push edi
    CallAt(c, R32(0x922188u), 0x0050024B);  // 00500245 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0050024B add esp, 0x08
    Push(c, 0x800B80u);  // 0050024E push 0x800B80
    Push(c, c.ecx);  // 00500253 push ecx
    c.eax = c.esp;  // 00500254 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00500256 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 0050025A mov [eax], edi
    CallAt(c, 0x0011D930, 0x00500261);  // 0050025C call 0x0011D930
    c.ebx = 0u;  // 00500261 xor ebx, ebx
    c.esp = c.esp + 0x8u;  // 00500263 add esp, 0x08
    W32(c.esp + 0x10u, c.ebx);  // 00500266 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0050026A mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 0050026E mov [esp+0x18], ebx
    Push(c, 0x800BC0u);  // 00500272 push 0x800BC0
    c.ecx = c.esp + 0x30u;  // 00500277 lea ecx, [esp+0x30]
    W32(c.esp + 0x28u, c.ebx);  // 0050027B mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x00500284);  // 0050027F call 0x0011EB50
    Push(c, c.ebx);  // 00500284 push ebx
    c.ecx = c.esp + 0x14u;  // 00500285 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00500289 push ecx
    c.eax = 0xD786B4Cu;  // 0050028A mov eax, 0xD786B4C
    Push(c, c.eax);  // 0050028F push eax
    c.edx = c.esp + 0x38u;  // 00500290 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00500294 push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00500295 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x0050029F);  // 0050029A call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0050029F add esp, 0x10
    c.ecx = c.esp + 0x2Cu;  // 005002A2 lea ecx, [esp+0x2C]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 005002A6 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x005002AF);  // 005002AA call 0x0011D640
loc_005002B0:
    c.eax = R32(c.esp + 0x18u);  // 005002B0 mov eax, [esp+0x18]
    Push(c, c.eax);  // 005002B4 push eax
    CallAt(c, R32(0x92222Cu), 0x005002BB);  // 005002B5 call [0x0092222C]
    LoadSS(c, 0, R32(0x83EBC4u));  // 005002BB movss xmm0, dword ptr [0x0083EBC4]
    c.esi = c.eax;  // 005002C3 mov esi, eax
    c.eax = c.esp;  // 005002C5 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005002C7 mov [esp+0x30], esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 005002CB mov byte ptr [eax], bl
    Push(c, c.ecx);  // 005002CD push ecx
    c.eax = c.esp;  // 005002CE mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005002D0 mov [esp+0x34], esp
    W32(c.eax, c.xmm[0].u[0]);  // 005002D4 movss [eax], xmm0
    Push(c, c.ecx);  // 005002D8 push ecx
    c.eax = c.esp;  // 005002D9 mov eax, esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 005002DB mov byte ptr [eax], bl
    ua = c.esi; ub = R32(c.esp + 0x24u);
    W32(c.esp + 0x38u, c.esp);  // 005002E1 mov [esp+0x38], esp
    if (ua >= ub) {  // 005002E5 jb 0x005002F8
        c.edx = c.esi + 0x4u;  // 005002E7 lea edx, [esi+0x04]
        Push(c, c.edx);  // 005002EA push edx
        c.eax = c.esi + 0x1u;  // 005002EB lea eax, [esi+0x01]
        Push(c, c.eax);  // 005002EE push eax
        c.ecx = c.esp + 0x24u;  // 005002EF lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x005002F8);  // 005002F3 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 005002F8 mov ecx, [esp+0x1C]
    c.edx = R32(c.ecx + c.esi * 4);  // 005002FC mov edx, [ecx+esi*4]
    Push(c, c.ecx);  // 005002FF push ecx
    c.eax = c.ecx + c.esi * 4;  // 00500300 lea eax, [ecx+esi*4]
    c.ecx = c.esp;  // 00500303 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00500305 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 00500309 push ecx
    c.eax = c.esp;  // 0050030A mov eax, esp
    W32(c.ecx, c.edx);  // 0050030C mov [ecx], edx
    W32(c.esp + 0x40u, c.esp);  // 0050030E mov [esp+0x40], esp
    W32(c.eax, c.edi);  // 00500312 mov [eax], edi
    CallAt(c, 0x004F99F0, 0x00500319);  // 00500314 call 0x004F99F0
    Push(c, 0x40400000u);  // 00500319 push 0x40400000
    CallAt(c, R32(0x922230u), 0x00500324);  // 0050031E call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00500324 fadd [0x0083EBA8]
    c.esp = c.esp + 0x14u;  // 0050032A add esp, 0x14
    FstpF(c, c.esp);  // 0050032D fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00500335);  // 00500330 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00500335 add esp, 0x04
    goto loc_005002B0;  // 00500338 jmp 0x005002B0
}

// BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find_end (00506F1D): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0 ("end"), ScrField_801B0287_KASSPASS ("end"); in an SEH frame, its script strings released
void BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find_end(X86Context& c) {
    c.ecx = c.ecx;  // 00506F1D lea ecx, [ecx]
loc_00506F20:
    Push(c, c.esi);  // 00506F20 push esi
    CallAt(c, 0x0011DB20, 0x00506F26);  // 00506F21 call 0x0011DB20
    c.edi = c.eax;  // 00506F26 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00506F28 add esp, 0x04
    if (c.edi == 0) {  // 00506F2D jnz 0x00506F34
        c.edi = 0x922E94u;  // 00506F2F mov edi, 0x922E94
    }
    Push(c, 0xC5DC77E2u);  // 00506F34 push 0xC5DC77E2
    c.ecx = c.edi;  // 00506F39 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00506F40);  // 00506F3B call 0x0011DB70
    if (c.eax == 0) {  // 00506F42 jnz 0x00506F5F
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00506F44 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x58u, uint8_t((c.ecx & 0xFF)));  // 00506F4A mov byte ptr [esp+0x58], cl
        c.edx = R32(c.esp + 0x58u);  // 00506F4E mov edx, [esp+0x58]
        Push(c, c.edx);  // 00506F52 push edx
        Push(c, 0xC5DC77E2u);  // 00506F53 push 0xC5DC77E2
        c.ecx = c.edi;  // 00506F58 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00506F5F);  // 00506F5A call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_0050701F;  // 00506F62 jnz 0x0050701F
    c.eax = c.esp + 0x30u;  // 00506F68 lea eax, [esp+0x30]
    Push(c, c.esi);  // 00506F6C push esi
    Push(c, c.eax);  // 00506F6D push eax
    CallAt(c, R32(0x922BA0u), 0x00506F74);  // 00506F6E call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00506F74 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 00506F76 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 00506F7A mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 00506F7D mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 00506F81 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x44u;  // 00506F84 lea ecx, [esp+0x44]
    Push(c, c.esi);  // 00506F88 push esi
    Push(c, c.ecx);  // 00506F89 push ecx
    W32(c.esp + 0x30u, c.eax);  // 00506F8A mov [esp+0x30], eax
    CallAt(c, R32(0x922B20u), 0x00506F94);  // 00506F8E call [0x00922B20]
    c.edx = R32(c.eax);  // 00506F94 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 00506F96 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 00506F9A mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 00506F9D mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 00506FA1 mov edx, [eax+0x08]
    Push(c, c.ebp);  // 00506FA4 push ebp
    c.eax = c.esp + 0x2Cu;  // 00506FA5 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00506FA9 push eax
    c.ecx = c.esp + 0x3Cu;  // 00506FAA lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00506FAE push ecx
    Push(c, 0x59C142F9u);  // 00506FAF push 0x59C142F9
    Push(c, c.esi);  // 00506FB4 push esi
    W32(c.esp + 0x50u, c.edx);  // 00506FB5 mov [esp+0x50], edx
    CallAt(c, R32(0x9224C0u), 0x00506FBF);  // 00506FB9 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00506FBF add esp, 0x24
    Push(c, 0x82DFEBu);  // 00506FC2 push 0x82DFEB
    c.ecx = c.esp + 0x10u;  // 00506FC7 lea ecx, [esp+0x10]
    CallAt(c, 0x0011DD20, 0x00506FD0);  // 00506FCB call 0x0011DD20
    c.edx = c.esp + 0xCu;  // 00506FD0 lea edx, [esp+0x0C]
    Push(c, 0x832B28u);  // 00506FD4 push 0x832B28
    Push(c, c.edx);  // 00506FD9 push edx
    CallAt(c, 0x0011D7C0, 0x00506FDF);  // 00506FDA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00506FDF add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00506F20;  // 00506FE4 jnz 0x00506F20
    c.edi = 0x59C142F9u;  // 00506FEA mov edi, 0x59C142F9
loc_00506FF0:
    c.eax = c.esp + 0xCu;  // 00506FF0 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00506FF4 push eax
    Push(c, c.edi);  // 00506FF5 push edi
    Push(c, c.ecx);  // 00506FF6 push ecx
    c.eax = c.esp;  // 00506FF7 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00506FF9 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00506FFD mov [eax], esi
    CallAt(c, 0x004B14F0, 0x00507004);  // 00506FFF call 0x004B14F0
    c.ecx = c.esp + 0x18u;  // 00507004 lea ecx, [esp+0x18]
    Push(c, 0x832B28u);  // 00507008 push 0x832B28
    Push(c, c.ecx);  // 0050700D push ecx
    CallAt(c, 0x0011D7C0, 0x00507013);  // 0050700E call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 00507013 add esp, 0x14
    if ((c.eax & 0xFF) == 0) goto loc_00506FF0;  // 00507018 jz 0x00506FF0
    goto loc_00506F20;  // 0050701A jmp 0x00506F20
loc_0050701F:
    Push(c, c.ecx);  // 0050701F push ecx
    c.eax = c.esp;  // 00507020 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 00507022 mov [esp+0x5C], esp
    W32(c.eax, c.esi);  // 00507026 mov [eax], esi
    CallAt(c, 0x004F2EE0, 0x0050702D);  // 00507028 call 0x004F2EE0
    c.esp = c.esp + 0x4u;  // 0050702D add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 00507030 lea ecx, [esp+0x10]
    W8(c.eax, uint8_t(0x1u));  // 00507034 mov byte ptr [eax], 0x01
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 00507037 mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D640, 0x00507041);  // 0050703C call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00507041 lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 00507045 mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00507052);  // 0050704D call 0x0011D640
    c.ecx = R32(c.esp + 0x48u);  // 00507052 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 00507056 pop edi
    c.esi = Pop(c);  // 00507057 pop esi
    W32(c.fs_base, c.ecx);  // 00507058 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0050705F pop ebp
    c.esp = c.esp + 0x48u;  // 00507060 add esp, 0x48
    return Ret(c);  // 00507063 ret
}

// BroLvl_kasspass_ScrWait_NotifyName_ScrIface_Jump9E8_reached_end_node (0050B8D0): calls ScrWait_NotifyName ("reached_end_node"), ScrIface_Jump9E8, ScriptKeyTable_GetArray, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_Delete
void BroLvl_kasspass_ScrWait_NotifyName_ScrIface_Jump9E8_reached_end_node(X86Context& c) {
    Push(c, c.ebx);  // 0050B8D0 push ebx
    Push(c, c.ebp);  // 0050B8D1 push ebp
    Push(c, c.esi);  // 0050B8D2 push esi
    c.esi = R32(c.esp + 0x10u);  // 0050B8D3 mov esi, [esp+0x10]
    Push(c, c.edi);  // 0050B8D7 push edi
    Push(c, 0x83ABFCu);  // 0050B8D8 push 0x83ABFC
    Push(c, c.ecx);  // 0050B8DD push ecx
    c.eax = c.esp;  // 0050B8DE mov eax, esp
    W32(c.eax, c.esi);  // 0050B8E0 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0050B8E7);  // 0050B8E2 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0050B8E7 add esp, 0x08
    c.ebp = 0u;  // 0050B8EA xor ebp, ebp
    c.edi = 0x1u;  // 0050B8EC mov edi, 0x01
loc_0050B8F1:
    Push(c, c.esi);  // 0050B8F1 push esi
    CallAt(c, 0x0011DB20, 0x0050B8F7);  // 0050B8F2 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0050B8F7 add esp, 0x04
    if (c.eax == 0) {  // 0050B8FC jnz 0x0050B903
        c.eax = 0x922E94u;  // 0050B8FE mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 0050B903 push 0x2D315AF3
    c.ecx = c.eax;  // 0050B908 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0050B90F);  // 0050B90A call 0x0045CD50
    c.edx = R32(c.eax + 0x8u);  // 0050B90F mov edx, [eax+0x08]
    c.ecx = c.edi - 0x1u;  // 0050B912 lea ecx, [edi-0x01]
    if (int32_t(c.ecx) < int32_t(c.edx)) {  // 0050B917 jnl 0x0050B9B9
        Push(c, c.esi);  // 0050B91D push esi
        CallAt(c, 0x0011DB20, 0x0050B923);  // 0050B91E call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0050B923 add esp, 0x04
        if (c.eax == 0) {  // 0050B928 jnz 0x0050B92F
            c.eax = 0x922E94u;  // 0050B92A mov eax, 0x922E94
        }
        Push(c, 0x2D315AF3u);  // 0050B92F push 0x2D315AF3
        c.ecx = c.eax;  // 0050B934 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0050B93B);  // 0050B936 call 0x0045CD50
        c.esi = c.eax;  // 0050B93B mov esi, eax
        c.eax = R32(c.esi + 0x8u);  // 0050B93D mov eax, [esi+0x08]
        c.ebx = c.edi - 0x1u;  // 0050B940 lea ebx, [edi-0x01]
        if (c.ebx >= c.eax) {  // 0050B945 jb 0x0050B953
            c.edx = c.edi + 0x3u;  // 0050B947 lea edx, [edi+0x03]
            Push(c, c.edx);  // 0050B94A push edx
            Push(c, c.edi);  // 0050B94B push edi
            c.ecx = c.esi;  // 0050B94C mov ecx, esi
            CallAt(c, 0x00015A90, 0x0050B953);  // 0050B94E call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0050B953 mov eax, [esi]
        c.eax = c.eax + c.ebp;  // 0050B955 add eax, ebp
        c.eax = R32(c.eax);  // 0050B957 mov eax, [eax]
        Push(c, c.eax);  // 0050B959 push eax
        CallAt(c, R32(0x922214u), 0x0050B960);  // 0050B95A call [0x00922214]
        c.esp = c.esp + 0x4u;  // 0050B960 add esp, 0x04
        if (c.eax != 0) {  // 0050B965 jz 0x0050B9AC
            c.ecx = R32(c.esp + 0x14u);  // 0050B967 mov ecx, [esp+0x14]
            Push(c, c.ecx);  // 0050B96B push ecx
            CallAt(c, 0x0011DB20, 0x0050B971);  // 0050B96C call 0x0011DB20
            c.esp = c.esp + 0x4u;  // 0050B971 add esp, 0x04
            if (c.eax == 0) {  // 0050B976 jnz 0x0050B97D
                c.eax = 0x922E94u;  // 0050B978 mov eax, 0x922E94
            }
            Push(c, 0x2D315AF3u);  // 0050B97D push 0x2D315AF3
            c.ecx = c.eax;  // 0050B982 mov ecx, eax
            CallAt(c, 0x0045CD50, 0x0050B989);  // 0050B984 call 0x0045CD50
            c.esi = c.eax;  // 0050B989 mov esi, eax
            if (c.ebx >= R32(c.esi + 0x8u)) {  // 0050B98E jb 0x0050B99C
                c.edx = c.edi + 0x3u;  // 0050B990 lea edx, [edi+0x03]
                Push(c, c.edx);  // 0050B993 push edx
                Push(c, c.edi);  // 0050B994 push edi
                c.ecx = c.esi;  // 0050B995 mov ecx, esi
                CallAt(c, 0x00015A90, 0x0050B99C);  // 0050B997 call 0x00015A90
            }
            c.eax = R32(c.esi);  // 0050B99C mov eax, [esi]
            c.eax = c.eax + c.ebp;  // 0050B99E add eax, ebp
            c.eax = R32(c.eax);  // 0050B9A0 mov eax, [eax]
            Push(c, c.eax);  // 0050B9A2 push eax
            CallAt(c, R32(0x922540u), 0x0050B9A9);  // 0050B9A3 call [0x00922540]
            c.esp = c.esp + 0x4u;  // 0050B9A9 add esp, 0x04
        }
        c.esi = R32(c.esp + 0x14u);  // 0050B9AC mov esi, [esp+0x14]
        c.edi = c.edi + 1u;  // 0050B9B0 inc edi
        c.ebp = c.ebp + 0x4u;  // 0050B9B1 add ebp, 0x04
        goto loc_0050B8F1;  // 0050B9B4 jmp 0x0050B8F1
    }
    c.edi = Pop(c);  // 0050B9B9 pop edi
    c.esi = Pop(c);  // 0050B9BA pop esi
    c.ebp = Pop(c);  // 0050B9BB pop ebp
    c.ebx = Pop(c);  // 0050B9BC pop ebx
    return Ret(c);  // 0050B9BD ret
}

// BroLvl_kasserine_pass_Event1RoadGuy (0050C2B0): calls Scr_Wait, Scr_GetEntArray ("e1_guy_on_the_damn_road"), Scr_StartThread_ent_arrent_str_i_f_f_f_f_b_KASSPASS ("event1_drones_running"), Scr_Free; sets to 1 the bytes +0x4C, +0x43 of an object it holds (the level object for a notify); threads of BroScr_DronePathsStartAll; in an SEH frame, its script strings released
void BroLvl_kasserine_pass_Event1RoadGuy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0050C2B0 push 0xFFFFFFFF
    Push(c, 0x347B67u);  // 0050C2B2 push 0x347B67
    c.eax = R32(c.fs_base);  // 0050C2B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050C2BD push eax
    W32(c.fs_base, c.esp);  // 0050C2BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0050C2C5 sub esp, 0x2C
    Push(c, c.ebx);  // 0050C2C8 push ebx
    Push(c, c.esi);  // 0050C2C9 push esi
    Push(c, 0x41700000u);  // 0050C2CA push 0x41700000
    CallAt(c, 0x0011E4F0, 0x0050C2D4);  // 0050C2CF call 0x0011E4F0
    c.ebx = 0u;  // 0050C2D4 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 0050C2D6 add esp, 0x04
    W32(c.esp + 0x28u, c.ebx);  // 0050C2D9 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 0050C2DD mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 0050C2E1 mov [esp+0x30], ebx
    Push(c, 0x801580u);  // 0050C2E5 push 0x801580
    c.ecx = c.esp + 0x10u;  // 0050C2EA lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebx);  // 0050C2EE mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x0050C2F7);  // 0050C2F2 call 0x0011EB50
    Push(c, c.ebx);  // 0050C2F7 push ebx
    c.ecx = c.esp + 0x2Cu;  // 0050C2F8 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0050C2FC push ecx
    c.eax = 0xD786B4Cu;  // 0050C2FD mov eax, 0xD786B4C
    Push(c, c.eax);  // 0050C302 push eax
    c.edx = c.esp + 0x18u;  // 0050C303 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0050C307 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0050C308 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011F5D0, 0x0050C312);  // 0050C30D call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0050C312 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0050C315 lea ecx, [esp+0x0C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0050C319 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x0050C322);  // 0050C31D call 0x0011D640
    c.eax = R32(0x921DBCu);  // 0050C322 mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 0050C329 jz 0x0050C330
        c.esi = c.eax + 0x4u;  // 0050C32B lea esi, [eax+0x04]
        goto loc_0050C332;  // 0050C32E jmp 0x0050C332
    }
    c.esi = 0u;  // 0050C330 xor esi, esi
loc_0050C332:
    Push(c, 0x800B38u);  // 0050C332 push 0x800B38
    c.ecx = c.esp + 0x24u;  // 0050C337 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0050C340);  // 0050C33B call 0x0011EB50
    c.ecx = R32(0x922EC0u);  // 0050C340 mov ecx, [0x00922EC0]
    LoadSS(c, 0, R32(0x922EACu));  // 0050C346 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x1Cu, c.ecx);  // 0050C34E mov [esp+0x1C], ecx
    c.edx = c.esp + 0xBu;  // 0050C352 lea edx, [esp+0x0B]
    Push(c, c.edx);  // 0050C356 push edx
    c.ecx = c.esp + 0x10u;  // 0050C357 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0050C35B push ecx
    c.edx = c.esp + 0x18u;  // 0050C35C lea edx, [esp+0x18]
    Push(c, c.edx);  // 0050C360 push edx
    c.ecx = c.esp + 0x20u;  // 0050C361 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0050C365 push ecx
    c.edx = c.esp + 0x28u;  // 0050C366 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0050C36A push edx
    c.ecx = c.esp + 0x30u;  // 0050C36B lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0050C36F push ecx
    Push(c, c.eax);  // 0050C370 push eax
    c.edx = c.esp + 0x44u;  // 0050C371 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0050C375 push edx
    Push(c, c.ecx);  // 0050C376 push ecx
    c.ecx = R32(c.esi);  // 0050C377 mov ecx, [esi]
    c.eax = c.esp;  // 0050C379 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0050C37B mov [esp+0x48], esp
    Push(c, 0x171F80u);  // 0050C37F push 0x171F80
    Push(c, c.ebx);  // 0050C384 push ebx
    Push(c, c.ebx);  // 0050C385 push ebx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0050C386 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0050C38C movss [esp+0x40], xmm0
    c.xmm[0] = X86Xmm{};  // 0050C392 xorps xmm0, xmm0
    Push(c, c.ebx);  // 0050C395 push ebx
    Push(c, c.ebx);  // 0050C396 push ebx
    W8(c.esp + 0x74u, uint8_t(0x2u));  // 0050C397 mov byte ptr [esp+0x74], 0x02
    W8(c.esp + 0x43u, uint8_t(0x1u));  // 0050C39C mov byte ptr [esp+0x43], 0x01
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0050C3A1 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0050C3A7 movss [esp+0x50], xmm0
    W32(c.eax, c.ecx);  // 0050C3AD mov [eax], ecx
    CallAt(c, 0x0052DCA0, 0x0050C3B4);  // 0050C3AF call 0x0052DCA0
    c.esp = c.esp + 0x38u;  // 0050C3B4 add esp, 0x38
    c.ecx = c.esp + 0x20u;  // 0050C3B7 lea ecx, [esp+0x20]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0050C3BB mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x0050C3C4);  // 0050C3BF call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 0050C3C4 mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0050C3CA mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != ub) {  // 0050C3D2 jz 0x0050C3DD
        Push(c, c.eax);  // 0050C3D4 push eax
        CallAt(c, 0x002F5E10, 0x0050C3DA);  // 0050C3D5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0050C3DA add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 0050C3DD mov ecx, [esp+0x34]
    c.esi = Pop(c);  // 0050C3E1 pop esi
    W32(c.fs_base, c.ecx);  // 0050C3E2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0050C3E9 pop ebx
    c.esp = c.esp + 0x38u;  // 0050C3EA add esp, 0x38
    return Ret(c);  // 0050C3ED ret
}

// BroLvl_kasspass_Start_pass_SpawnKelly_Etc (005205A0): calls Scr_StartThreadFunctor1 (2 times), ScrWait_NotifyName ("done_spawning_kelly"), Scr_StartThreadFunctor1, ScrWait_NotifyName ("done_spawning_obryant"), Scr_StartThreadFunctor1; threads of BroLvl_kasserine_pass_SpawnKelly, BroLvl_kasserine_pass_SpawnObryant, BroLvl_kasserine_pass_Event8HawkinsJeep
void BroLvl_kasspass_Start_pass_SpawnKelly_Etc(X86Context& c) {
    c.eax = R32(0x921DBCu);  // 005205A0 mov eax, [0x00921DBC]
    if (c.eax != 0) {  // 005205A7 jz 0x005205AE
        c.ecx = c.eax + 0x4u;  // 005205A9 lea ecx, [eax+0x04]
        goto loc_005205B0;  // 005205AC jmp 0x005205B0
    }
    c.ecx = 0u;  // 005205AE xor ecx, ecx
loc_005205B0:
    Push(c, c.ecx);  // 005205B0 push ecx
    c.ecx = R32(c.ecx);  // 005205B1 mov ecx, [ecx]
    c.eax = c.esp;  // 005205B3 mov eax, esp
    Push(c, 0x4F2240u);  // 005205B5 push 0x4F2240
    Push(c, 0x0u);  // 005205BA push 0x00
    Push(c, 0x0u);  // 005205BC push 0x00
    Push(c, 0x0u);  // 005205BE push 0x00
    Push(c, 0x0u);  // 005205C0 push 0x00
    W32(c.eax, c.ecx);  // 005205C2 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x005205C9);  // 005205C4 call 0x0011A910
    c.eax = R32(0x921DBCu);  // 005205C9 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 005205CE add esp, 0x18
    if (c.eax != 0) {  // 005205D3 jz 0x005205DA
        c.ecx = c.eax + 0x4u;  // 005205D5 lea ecx, [eax+0x04]
        goto loc_005205DC;  // 005205D8 jmp 0x005205DC
    }
    c.ecx = 0u;  // 005205DA xor ecx, ecx
loc_005205DC:
    c.edx = R32(c.ecx);  // 005205DC mov edx, [ecx]
    Push(c, c.ecx);  // 005205DE push ecx
    c.eax = c.esp;  // 005205DF mov eax, esp
    Push(c, 0x504270u);  // 005205E1 push 0x504270
    Push(c, 0x0u);  // 005205E6 push 0x00
    Push(c, 0x0u);  // 005205E8 push 0x00
    Push(c, 0x0u);  // 005205EA push 0x00
    Push(c, 0x0u);  // 005205EC push 0x00
    W32(c.eax, c.edx);  // 005205EE mov [eax], edx
    CallAt(c, 0x0011A910, 0x005205F5);  // 005205F0 call 0x0011A910
    c.eax = R32(0x921DBCu);  // 005205F5 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 005205FA add esp, 0x18
    if (c.eax != 0) {  // 005205FF jz 0x00520606
        c.ecx = c.eax + 0x4u;  // 00520601 lea ecx, [eax+0x04]
        goto loc_00520608;  // 00520604 jmp 0x00520608
    }
    c.ecx = 0u;  // 00520606 xor ecx, ecx
loc_00520608:
    Push(c, 0x801034u);  // 00520608 push 0x801034
    Push(c, c.ecx);  // 0052060D push ecx
    c.ecx = R32(c.ecx);  // 0052060E mov ecx, [ecx]
    c.eax = c.esp;  // 00520610 mov eax, esp
    W32(c.eax, c.ecx);  // 00520612 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00520619);  // 00520614 call 0x0011E750
    c.eax = R32(0x921DBCu);  // 00520619 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 0052061E add esp, 0x08
    if (c.eax != 0) {  // 00520623 jz 0x0052062A
        c.ecx = c.eax + 0x4u;  // 00520625 lea ecx, [eax+0x04]
        goto loc_0052062C;  // 00520628 jmp 0x0052062C
    }
    c.ecx = 0u;  // 0052062A xor ecx, ecx
loc_0052062C:
    c.edx = R32(c.ecx);  // 0052062C mov edx, [ecx]
    Push(c, c.ecx);  // 0052062E push ecx
    c.eax = c.esp;  // 0052062F mov eax, esp
    Push(c, 0x5043A0u);  // 00520631 push 0x5043A0
    Push(c, 0x0u);  // 00520636 push 0x00
    Push(c, 0x0u);  // 00520638 push 0x00
    Push(c, 0x0u);  // 0052063A push 0x00
    Push(c, 0x0u);  // 0052063C push 0x00
    W32(c.eax, c.edx);  // 0052063E mov [eax], edx
    CallAt(c, 0x0011A910, 0x00520645);  // 00520640 call 0x0011A910
    c.eax = R32(0x921DBCu);  // 00520645 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 0052064A add esp, 0x18
    if (c.eax != 0) {  // 0052064F jz 0x00520656
        c.ecx = c.eax + 0x4u;  // 00520651 lea ecx, [eax+0x04]
        goto loc_00520658;  // 00520654 jmp 0x00520658
    }
    c.ecx = 0u;  // 00520656 xor ecx, ecx
loc_00520658:
    Push(c, 0x801048u);  // 00520658 push 0x801048
    Push(c, c.ecx);  // 0052065D push ecx
    c.ecx = R32(c.ecx);  // 0052065E mov ecx, [ecx]
    c.eax = c.esp;  // 00520660 mov eax, esp
    W32(c.eax, c.ecx);  // 00520662 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00520669);  // 00520664 call 0x0011E750
    c.eax = R32(0x921DBCu);  // 00520669 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 0052066E add esp, 0x08
    if (c.eax != 0) {  // 00520673 jz 0x0052067A
        c.eax = c.eax + 0x4u;  // 00520675 add eax, 0x04
        goto loc_0052067C;  // 00520678 jmp 0x0052067C
    }
    c.eax = 0u;  // 0052067A xor eax, eax
loc_0052067C:
    c.edx = R32(c.eax);  // 0052067C mov edx, [eax]
    Push(c, c.ecx);  // 0052067E push ecx
    c.ecx = c.esp;  // 0052067F mov ecx, esp
    Push(c, 0x51E910u);  // 00520681 push 0x51E910
    Push(c, 0x0u);  // 00520686 push 0x00
    Push(c, 0x0u);  // 00520688 push 0x00
    Push(c, 0x0u);  // 0052068A push 0x00
    Push(c, 0x0u);  // 0052068C push 0x00
    W32(c.ecx, c.edx);  // 0052068E mov [ecx], edx
    CallAt(c, 0x0011A910, 0x00520695);  // 00520690 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00520695 add esp, 0x18
    return Ret(c);  // 00520698 ret
}

// BroLvl_kasspass_GetCvar_HashScriptString_checkpoint (0052ADE0): calls ScrCall_GScr_GetCvar ("checkpoint"), Scr_HashScriptString, the script interface's GScr_RestorePlayerLoadout, BroLvl_kasserine_pass_Event3TankBattle, the script interface's GScr_RestorePlayerLoadout, 0x5245E0, the script interface's GScr_RestorePlayerLoadout, 0x516E30, the script interface's GScr_RestorePlayerLoadout, BroLvl_kasserine_pass_Molloy1756Event5Tanks, the script interface's GScr_RestorePlayerLoadout, 0x52A2D0, the script interface's GScr_RestorePlayerLoadout, 0x5202E0, the script interface's GScr_RestorePlayerLoadout, 0x50C1E0; in an SEH frame, its script strings released
void BroLvl_kasspass_GetCvar_HashScriptString_checkpoint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0052ADE0 push 0xFFFFFFFF
    Push(c, 0x34908Bu);  // 0052ADE2 push 0x34908B
    c.eax = R32(c.fs_base);  // 0052ADE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0052ADED push eax
    W32(c.fs_base, c.esp);  // 0052ADEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0052ADF5 sub esp, 0x08
    c.eax = R32(0x921DBCu);  // 0052ADF8 mov eax, [0x00921DBC]
    c.ecx = c.esp;  // 0052ADFD lea ecx, [esp]
    Push(c, 0x8353B8u);  // 0052AE00 push 0x8353B8
    Push(c, c.ecx);  // 0052AE05 push ecx
    W8(c.eax + 0x84Cu, uint8_t(0x0u));  // 0052AE06 mov byte ptr [eax+0x84C], 0x00
    CallAt(c, 0x0011A6B0, 0x0052AE12);  // 0052AE0D call 0x0011A6B0
    c.esp = c.esp + 0x8u;  // 0052AE12 add esp, 0x08
    c.eax = R32(c.esp);  // 0052AE15 mov eax, [esp]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x0u);  // 0052AE1A mov dword ptr [esp+0x10], 0x00
    if (ua == 0) {  // 0052AE22 jnz 0x0052AE43
        c.ecx = c.esp;  // 0052AE24 lea ecx, [esp]
        W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0052AE27 mov dword ptr [esp+0x10], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0052AE34);  // 0052AE2F call 0x0011D640
        c.ecx = R32(c.esp + 0x8u);  // 0052AE34 mov ecx, [esp+0x08]
        W32(c.fs_base, c.ecx);  // 0052AE38 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x14u;  // 0052AE3F add esp, 0x14
        return Ret(c);  // 0052AE42 ret
    }
    Push(c, c.ebx);  // 0052AE43 push ebx
    c.edx = c.esp + 0x4u;  // 0052AE44 lea edx, [esp+0x04]
    Push(c, c.edx);  // 0052AE48 push edx
    c.eax = c.esp + 0xCu;  // 0052AE49 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0052AE4D push eax
    CallAt(c, 0x0011D8B0, 0x0052AE53);  // 0052AE4E call 0x0011D8B0
    c.eax = R32(c.esp + 0x10u);  // 0052AE53 mov eax, [esp+0x10]
    c.esp = c.esp + 0x8u;  // 0052AE57 add esp, 0x08
    ua = c.eax; ub = 0x302D51u;
    SetLow8(c.ebx, 0x1u);  // 0052AE5F mov bl, 0x01
    if (ua == ub) {  // 0052AE61 jnz 0x0052AE96
        c.ecx = R32(0x921DBCu);  // 0052AE63 mov ecx, [0x00921DBC]
        W8(c.ecx + 0x260u, uint8_t((c.ebx & 0xFF)));  // 0052AE69 mov byte ptr [ecx+0x260], bl
        CallAt(c, R32(0x922324u), 0x0052AE75);  // 0052AE6F call [0x00922324]
        c.edx = R32(0x921DBCu);  // 0052AE75 mov edx, [0x00921DBC]
        W8(c.edx + 0x84Cu, uint8_t((c.ebx & 0xFF)));  // 0052AE7B mov byte ptr [edx+0x84C], bl
        CallAt(c, 0x00526840, 0x0052AE86);  // 0052AE81 call 0x00526840
        c.eax = R32(0x921DBCu);  // 0052AE86 mov eax, [0x00921DBC]
        W8(c.eax + 0x260u, uint8_t(0x0u));  // 0052AE8B mov byte ptr [eax+0x260], 0x00
        c.eax = R32(c.esp + 0x8u);  // 0052AE92 mov eax, [esp+0x08]
    }
    if (c.eax == 0x302D52u) {  // 0052AE9B jnz 0x0052AEC5
        c.ecx = R32(0x921DBCu);  // 0052AE9D mov ecx, [0x00921DBC]
        W8(c.ecx + 0x260u, uint8_t((c.ebx & 0xFF)));  // 0052AEA3 mov byte ptr [ecx+0x260], bl
        CallAt(c, R32(0x922324u), 0x0052AEAF);  // 0052AEA9 call [0x00922324]
        c.edx = R32(0x921DBCu);  // 0052AEAF mov edx, [0x00921DBC]
        W8(c.edx + 0x84Cu, uint8_t((c.ebx & 0xFF)));  // 0052AEB5 mov byte ptr [edx+0x84C], bl
        CallAt(c, 0x005245E0, 0x0052AEC0);  // 0052AEBB call 0x005245E0
        goto loc_0052AFA5;  // 0052AEC0 jmp 0x0052AFA5
    }
    if (c.eax == 0x302D53u) {  // 0052AECA jnz 0x0052AEF4
        c.ecx = R32(0x921DBCu);  // 0052AECC mov ecx, [0x00921DBC]
        W8(c.ecx + 0x260u, uint8_t((c.ebx & 0xFF)));  // 0052AED2 mov byte ptr [ecx+0x260], bl
        CallAt(c, R32(0x922324u), 0x0052AEDE);  // 0052AED8 call [0x00922324]
        c.edx = R32(0x921DBCu);  // 0052AEDE mov edx, [0x00921DBC]
        W8(c.edx + 0x84Cu, uint8_t((c.ebx & 0xFF)));  // 0052AEE4 mov byte ptr [edx+0x84C], bl
        CallAt(c, 0x00516E30, 0x0052AEEF);  // 0052AEEA call 0x00516E30
        goto loc_0052AFA5;  // 0052AEEF jmp 0x0052AFA5
    }
    if (c.eax == 0x302D54u) {  // 0052AEF9 jnz 0x0052AF23
        c.ecx = R32(0x921DBCu);  // 0052AEFB mov ecx, [0x00921DBC]
        W8(c.ecx + 0x260u, uint8_t((c.ebx & 0xFF)));  // 0052AF01 mov byte ptr [ecx+0x260], bl
        CallAt(c, R32(0x922324u), 0x0052AF0D);  // 0052AF07 call [0x00922324]
        c.edx = R32(0x921DBCu);  // 0052AF0D mov edx, [0x00921DBC]
        W8(c.edx + 0x84Cu, uint8_t((c.ebx & 0xFF)));  // 0052AF13 mov byte ptr [edx+0x84C], bl
        CallAt(c, 0x00524900, 0x0052AF1E);  // 0052AF19 call 0x00524900
        goto loc_0052AFA5;  // 0052AF1E jmp 0x0052AFA5
    }
    if (c.eax == 0x302D55u) {  // 0052AF28 jnz 0x0052AF4F
        c.ecx = R32(0x921DBCu);  // 0052AF2A mov ecx, [0x00921DBC]
        W8(c.ecx + 0x260u, uint8_t((c.ebx & 0xFF)));  // 0052AF30 mov byte ptr [ecx+0x260], bl
        CallAt(c, R32(0x922324u), 0x0052AF3C);  // 0052AF36 call [0x00922324]
        c.edx = R32(0x921DBCu);  // 0052AF3C mov edx, [0x00921DBC]
        W8(c.edx + 0x84Cu, uint8_t((c.ebx & 0xFF)));  // 0052AF42 mov byte ptr [edx+0x84C], bl
        CallAt(c, 0x0052A2D0, 0x0052AF4D);  // 0052AF48 call 0x0052A2D0
        goto loc_0052AFA5;  // 0052AF4D jmp 0x0052AFA5
    }
    if (c.eax == 0x302D56u) {  // 0052AF54 jnz 0x0052AF7B
        c.ecx = R32(0x921DBCu);  // 0052AF56 mov ecx, [0x00921DBC]
        W8(c.ecx + 0x260u, uint8_t((c.ebx & 0xFF)));  // 0052AF5C mov byte ptr [ecx+0x260], bl
        CallAt(c, R32(0x922324u), 0x0052AF68);  // 0052AF62 call [0x00922324]
        c.edx = R32(0x921DBCu);  // 0052AF68 mov edx, [0x00921DBC]
        W8(c.edx + 0x84Cu, uint8_t((c.ebx & 0xFF)));  // 0052AF6E mov byte ptr [edx+0x84C], bl
        CallAt(c, 0x005202E0, 0x0052AF79);  // 0052AF74 call 0x005202E0
        goto loc_0052AFA5;  // 0052AF79 jmp 0x0052AFA5
    }
    if (c.eax != 0x302D57u) goto loc_0052AFB1;  // 0052AF80 jnz 0x0052AFB1
    c.ecx = R32(0x921DBCu);  // 0052AF82 mov ecx, [0x00921DBC]
    W8(c.ecx + 0x260u, uint8_t((c.ebx & 0xFF)));  // 0052AF88 mov byte ptr [ecx+0x260], bl
    CallAt(c, R32(0x922324u), 0x0052AF94);  // 0052AF8E call [0x00922324]
    c.edx = R32(0x921DBCu);  // 0052AF94 mov edx, [0x00921DBC]
    W8(c.edx + 0x84Cu, uint8_t((c.ebx & 0xFF)));  // 0052AF9A mov byte ptr [edx+0x84C], bl
    CallAt(c, 0x0050C1E0, 0x0052AFA5);  // 0052AFA0 call 0x0050C1E0
loc_0052AFA5:
    c.eax = R32(0x921DBCu);  // 0052AFA5 mov eax, [0x00921DBC]
    W8(c.eax + 0x260u, uint8_t(0x0u));  // 0052AFAA mov byte ptr [eax+0x260], 0x00
loc_0052AFB1:
    c.ecx = c.esp + 0x4u;  // 0052AFB1 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0052AFB5 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0052AFC2);  // 0052AFBD call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0052AFC2 mov ecx, [esp+0x0C]
    c.ebx = Pop(c);  // 0052AFC6 pop ebx
    W32(c.fs_base, c.ecx);  // 0052AFC7 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0052AFCE add esp, 0x14
    return Ret(c);  // 0052AFD1 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004EF280) { decomp::BroLvl_kasspass_GetCvarInt_ScrString_FromIntB_r_zfar(ctx); }
DECOMP_FUNC(004F1160) { decomp::BroLvl_kasspass_EndOn_GetEntArray_ev5_sdk_target(ctx); }
DECOMP_FUNC(004F18C0) { decomp::BroLvl_kasspass_UseAnimTree_EndOn_kasspass_jeep_sniped(ctx); }
DECOMP_FUNC(004F2630) { decomp::BroLvl_kasserine_pass_HowitzerShell(ctx); }
DECOMP_FUNC(004F4E60) { decomp::BroLvl_kasspass_pass_ObjectivesMeetCommander_Wait_escort_engineers_objective_c_Wait_Wait_Wait_molloy2829(ctx); }
DECOMP_FUNC(004F5210) { decomp::BroLvl_kasspass_Wait_pass_PlayDialogWithNotify_KPA_ADDL05_HAW_Getonthat5(ctx); }
DECOMP_FUNC(004FB0E0) { decomp::BroLvl_kasserine_pass_VehicleExplode(ctx); }
DECOMP_FUNC(004FF420) { decomp::BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find(ctx); }
DECOMP_FUNC(00500220) { decomp::BroLvl_kasserine_pass_StopScriptedTargetting(ctx); }
DECOMP_FUNC(00506F1D) { decomp::BroLvl_kasspass_ScrIface_Jump9E8_ScriptKeyTable_Find_end(ctx); }
DECOMP_FUNC(0050B8D0) { decomp::BroLvl_kasspass_ScrWait_NotifyName_ScrIface_Jump9E8_reached_end_node(ctx); }
DECOMP_FUNC(0050C2B0) { decomp::BroLvl_kasserine_pass_Event1RoadGuy(ctx); }
DECOMP_FUNC(005205A0) { decomp::BroLvl_kasspass_Start_pass_SpawnKelly_Etc(ctx); }
DECOMP_FUNC(0052ADE0) { decomp::BroLvl_kasspass_GetCvar_HashScriptString_checkpoint(ctx); }
