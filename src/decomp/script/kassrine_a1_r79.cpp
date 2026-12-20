// script / KASSRINE mission section, agent 1 round 79: kassrine level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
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

// BroLvl_kasserine_WaitLoop_531C60 (00531C60): calls Scr_Wait, BroLvl_kassrine_GetOrigin_Spawn_script_origin; the script interface's 0x922188, 0x9223A0, 0x922AB8, 0x922B20, 0x92226C, 0x922688, 0x9221A4; a loop
void BroLvl_kasserine_WaitLoop_531C60(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x30u;  // 00531C60 sub esp, 0x30
    Push(c, c.ebx);  // 00531C63 push ebx
    c.ebx = R32(c.esp + 0x44u);  // 00531C64 mov ebx, [esp+0x44]
    Push(c, c.esi);  // 00531C68 push esi
    c.esi = R32(c.esp + 0x3Cu);  // 00531C69 mov esi, [esp+0x3C]
    Push(c, c.edi);  // 00531C6D push edi
    Push(c, 0xE169C312u);  // 00531C6E push 0xE169C312
    Push(c, c.esi);  // 00531C73 push esi
    c.ebx = c.ebx + c.ebx;  // 00531C74 add ebx, ebx
    c.edi = 0u;  // 00531C76 xor edi, edi
    CallAt(c, R32(0x922188u), 0x00531C7E);  // 00531C78 call [0x00922188]
    Push(c, c.edi);  // 00531C7E push edi
    Push(c, 0x1u);  // 00531C7F push 0x01
    Push(c, 0x1u);  // 00531C81 push 0x01
    Push(c, c.esi);  // 00531C83 push esi
    CallAt(c, R32(0x9223A0u), 0x00531C8A);  // 00531C84 call [0x009223A0]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x60u)));  // 00531C8A cvtsi2ss xmm0, [esp+0x60]
    c.esp = c.esp + 0x18u;  // 00531C90 add esp, 0x18
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00531C93 movss [esp+0x4C], xmm0
    c.esp = c.esp;  // 00531C99 lea esp, [esp]
loc_00531CA0:
    c.eax = R32(c.esp + 0x44u);  // 00531CA0 mov eax, [esp+0x44]
    Push(c, c.eax);  // 00531CA4 push eax
    c.ecx = c.esp + 0x28u;  // 00531CA5 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00531CA9 push ecx
    CallAt(c, R32(0x922AB8u), 0x00531CB0);  // 00531CAA call [0x00922AB8]
    c.edx = R32(c.eax);  // 00531CB0 mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 00531CB2 mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 00531CB6 mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 00531CB9 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 00531CBD mov edx, [eax+0x08]
    c.eax = c.esp + 0x38u;  // 00531CC0 lea eax, [esp+0x38]
    Push(c, c.esi);  // 00531CC4 push esi
    Push(c, c.eax);  // 00531CC5 push eax
    W32(c.esp + 0x24u, c.edx);  // 00531CC6 mov [esp+0x24], edx
    CallAt(c, R32(0x922B20u), 0x00531CD0);  // 00531CCA call [0x00922B20]
    c.ecx = R32(c.eax);  // 00531CD0 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 00531CD2 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 00531CD6 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 00531CD9 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 00531CDD mov eax, [eax+0x08]
    c.ecx = c.esp + 0x1Cu;  // 00531CE0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00531CE4 push ecx
    c.edx = c.esp + 0x2Cu;  // 00531CE5 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00531CE9 push edx
    W32(c.esp + 0x38u, c.eax);  // 00531CEA mov [esp+0x38], eax
    CallAt(c, R32(0x92226Cu), 0x00531CF4);  // 00531CEE call [0x0092226C]
    x87_push(c, double(F(c.esp + 0x64u)));  // 00531CF4 fld [esp+0x64]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00531CF8 fxch st1
    c.esp = c.esp + 0x18u;  // 00531CFA add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00531CFD fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00531CFF fstp st0
    if (da > db) {  // 00531D01 jbe 0x00531D0A
        c.eax = 0x1u;  // 00531D03 mov eax, 0x01
        goto loc_00531D0C;  // 00531D08 jmp 0x00531D0C
    }
    c.eax = 0u;  // 00531D0A xor eax, eax
loc_00531D0C:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00531D0C cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00531D17 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00531D47;  // 00531D1B jnp 0x00531D47
    c.eax = 0u;  // 00531D1D xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ebx)) ? 1u : 0u);  // 00531D21 setl al
    if (c.eax == 0) goto loc_00531D47;  // 00531D26 jz 0x00531D47
    c.eax = c.esp + 0x44u;  // 00531D28 lea eax, [esp+0x44]
    Push(c, c.eax);  // 00531D2C push eax
    Push(c, c.esi);  // 00531D2D push esi
    CallAt(c, R32(0x922688u), 0x00531D34);  // 00531D2E call [0x00922688]
    Push(c, 0x3F000000u);  // 00531D34 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00531D3E);  // 00531D39 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00531D3E add esp, 0x0C
    c.edi = c.edi + 1u;  // 00531D41 inc edi
    goto loc_00531CA0;  // 00531D42 jmp 0x00531CA0
loc_00531D47:
    c.ecx = R32(c.esp + 0x44u);  // 00531D47 mov ecx, [esp+0x44]
    Push(c, c.ecx);  // 00531D4B push ecx
    c.edx = c.esp + 0x34u;  // 00531D4C lea edx, [esp+0x34]
    Push(c, c.edx);  // 00531D50 push edx
    CallAt(c, R32(0x922AB8u), 0x00531D57);  // 00531D51 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 00531D57 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 00531D59 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 00531D5D mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 00531D60 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 00531D64 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x2Cu;  // 00531D67 lea ecx, [esp+0x2C]
    Push(c, c.esi);  // 00531D6B push esi
    Push(c, c.ecx);  // 00531D6C push ecx
    W32(c.esp + 0x30u, c.eax);  // 00531D6D mov [esp+0x30], eax
    CallAt(c, R32(0x922B20u), 0x00531D77);  // 00531D71 call [0x00922B20]
    c.edx = R32(c.eax);  // 00531D77 mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 00531D79 mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00531D7D mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 00531D80 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x8u);  // 00531D84 mov edx, [eax+0x08]
    c.eax = c.esp + 0x28u;  // 00531D87 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00531D8B push eax
    c.ecx = c.esp + 0x20u;  // 00531D8C lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00531D90 push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 00531D91 mov [esp+0x2C], edx
    CallAt(c, R32(0x92226Cu), 0x00531D9B);  // 00531D95 call [0x0092226C]
    x87_push(c, double(F(c.esp + 0x64u)));  // 00531D9B fld [esp+0x64]
    c.esp = c.esp + 0x18u;  // 00531D9F add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00531DA2 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00531DA4 fstp st0
    if (da >= db) {  // 00531DA6 jb 0x00531DCB
        Push(c, 0x5DCE489Bu);  // 00531DA8 push 0x5DCE489B
        Push(c, c.esi);  // 00531DAD push esi
        CallAt(c, R32(0x9221A4u), 0x00531DB4);  // 00531DAE call [0x009221A4]
        Push(c, 0x0u);  // 00531DB4 push 0x00
        Push(c, 0x0u);  // 00531DB6 push 0x00
        Push(c, 0x0u);  // 00531DB8 push 0x00
        Push(c, c.esi);  // 00531DBA push esi
        CallAt(c, R32(0x9223A0u), 0x00531DC1);  // 00531DBB call [0x009223A0]
        c.esp = c.esp + 0x18u;  // 00531DC1 add esp, 0x18
        c.edi = Pop(c);  // 00531DC4 pop edi
        c.esi = Pop(c);  // 00531DC5 pop esi
        c.ebx = Pop(c);  // 00531DC6 pop ebx
        c.esp = c.esp + 0x30u;  // 00531DC7 add esp, 0x30
        return Ret(c);  // 00531DCA ret
    }
    c.edx = R32(c.esp + 0x44u);  // 00531DCB mov edx, [esp+0x44]
    Push(c, c.edx);  // 00531DCF push edx
    c.eax = c.esp + 0x34u;  // 00531DD0 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00531DD4 push eax
    CallAt(c, R32(0x922AB8u), 0x00531DDB);  // 00531DD5 call [0x00922AB8]
    c.edx = R32(c.eax);  // 00531DDB mov edx, [eax]
    Push(c, c.ecx);  // 00531DDD push ecx
    c.ecx = c.esp;  // 00531DDE mov ecx, esp
    W32(c.ecx, c.edx);  // 00531DE0 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00531DE2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00531DE5 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00531DE8 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 00531DEB push ecx
    W32(c.ecx + 0x8u, c.eax);  // 00531DEC mov [ecx+0x08], eax
    c.eax = c.esp;  // 00531DEF mov eax, esp
    W32(c.eax, c.esi);  // 00531DF1 mov [eax], esi
    CallAt(c, 0x00531AA0, 0x00531DF8);  // 00531DF3 call 0x00531AA0
    Push(c, 0x5DCE489Bu);  // 00531DF8 push 0x5DCE489B
    Push(c, c.esi);  // 00531DFD push esi
    CallAt(c, R32(0x9221A4u), 0x00531E04);  // 00531DFE call [0x009221A4]
    c.esp = c.esp + 0x18u;  // 00531E04 add esp, 0x18
    c.edi = Pop(c);  // 00531E07 pop edi
    c.esi = Pop(c);  // 00531E08 pop esi
    c.ebx = Pop(c);  // 00531E09 pop ebx
    c.esp = c.esp + 0x30u;  // 00531E0A add esp, 0x30
    return Ret(c);  // 00531E0D ret
}

// BroLvl_kasserine_MashCampDoors_WaitNotifyLoop_532A20 (00532A20): the texts door_to_mash_camp00, door_to_mash_camp01, rotatedone, right_door_from_mash_camp_to_ev05, left_door_from_mash_camp_to_ev05; calls ScrHandle_GetString2B50, ScriptString_Equals, ScriptString_Release, ScrWait_NotifyName, Scr_Wait; the script interface's 0x9227B0, 0x922574, 0x922570; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_kasserine_MashCampDoors_WaitNotifyLoop_532A20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00532A20 push 0xFFFFFFFF
    Push(c, 0x349854u);  // 00532A22 push 0x349854
    c.eax = R32(c.fs_base);  // 00532A27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00532A2D push eax
    W32(c.fs_base, c.esp);  // 00532A2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00532A35 sub esp, 0x0C
    Push(c, c.ebx);  // 00532A38 push ebx
    SetLow8(c.ebx, uint32_t(R8(0x922ED0u)));  // 00532A39 mov bl, byte ptr [0x00922ED0]
    Push(c, c.ebp);  // 00532A3F push ebp
    Push(c, c.esi);  // 00532A40 push esi
    Push(c, c.edi);  // 00532A41 push edi
    c.eax = c.esp + 0x18u;  // 00532A42 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00532A46 push eax
    c.ecx = c.esp + 0x30u;  // 00532A47 lea ecx, [esp+0x30]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 00532A4B mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x00119EF0, 0x00532A55);  // 00532A50 call 0x00119EF0
    Push(c, 0x8024F4u);  // 00532A55 push 0x8024F4
    Push(c, c.eax);  // 00532A5A push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00532A5B mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D7C0, 0x00532A68);  // 00532A63 call 0x0011D7C0
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00532A68 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00532A6B add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00532A6E lea ecx, [esp+0x18]
    W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 00532A72 mov byte ptr [esp+0x13], al
    W32(c.esp + 0x24u, c.ebp);  // 00532A76 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x00532A7F);  // 00532A7A call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 00532A7F mov al, byte ptr [esp+0x13]
    ua = (c.eax & 0xFF);
    c.esi = R32(c.esp + 0x2Cu);  // 00532A85 mov esi, [esp+0x2C]
    if (ua != 0) {  // 00532A89 jz 0x00532A92
        SetLow8(c.ebx, 0x1u);  // 00532A8B mov bl, 0x01
        goto loc_00532B88;  // 00532A8D jmp 0x00532B88
    }
    c.ecx = c.esp + 0x18u;  // 00532A92 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00532A96 push ecx
    c.ecx = c.esp + 0x30u;  // 00532A97 lea ecx, [esp+0x30]
    CallAt(c, 0x00119EF0, 0x00532AA0);  // 00532A9B call 0x00119EF0
    Push(c, 0x8024E0u);  // 00532AA0 push 0x8024E0
    Push(c, c.eax);  // 00532AA5 push eax
    W32(c.esp + 0x2Cu, 0x1u);  // 00532AA6 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D7C0, 0x00532AB3);  // 00532AAE call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00532AB3 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00532AB6 lea ecx, [esp+0x18]
    W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 00532ABA mov byte ptr [esp+0x13], al
    W32(c.esp + 0x24u, c.ebp);  // 00532ABE mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x00532AC7);  // 00532AC2 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 00532AC7 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) {  // 00532ACD jz 0x00532B07
        Push(c, 0x3E99999Au);  // 00532ACF push 0x3E99999A
        Push(c, 0x0u);  // 00532AD4 push 0x00
        Push(c, 0x3E99999Au);  // 00532AD6 push 0x3E99999A
        Push(c, 0x43340000u);  // 00532ADB push 0x43340000
        Push(c, c.esi);  // 00532AE0 push esi
        SetLow8(c.ebx, 0x1u);  // 00532AE1 mov bl, 0x01
        CallAt(c, R32(0x9227B0u), 0x00532AE9);  // 00532AE3 call [0x009227B0]
        c.esp = c.esp + 0x14u;  // 00532AE9 add esp, 0x14
        Push(c, 0x83ABC8u);  // 00532AEC push 0x83ABC8
        Push(c, c.ecx);  // 00532AF1 push ecx
        c.eax = c.esp;  // 00532AF2 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 00532AF4 mov [esp+0x34], esp
        W32(c.eax, c.esi);  // 00532AF8 mov [eax], esi
        CallAt(c, 0x0011E750, 0x00532AFF);  // 00532AFA call 0x0011E750
        c.esp = c.esp + 0x8u;  // 00532AFF add esp, 0x08
        goto loc_00532B88;  // 00532B02 jmp 0x00532B88
    }
    c.edx = c.esp + 0x18u;  // 00532B07 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00532B0B push edx
    c.ecx = c.esp + 0x30u;  // 00532B0C lea ecx, [esp+0x30]
    CallAt(c, 0x00119EF0, 0x00532B15);  // 00532B10 call 0x00119EF0
    Push(c, 0x8024BCu);  // 00532B15 push 0x8024BC
    Push(c, c.eax);  // 00532B1A push eax
    W32(c.esp + 0x2Cu, 0x2u);  // 00532B1B mov dword ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D7C0, 0x00532B28);  // 00532B23 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00532B28 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00532B2B lea ecx, [esp+0x18]
    W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 00532B2F mov byte ptr [esp+0x13], al
    W32(c.esp + 0x24u, c.ebp);  // 00532B33 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x00532B3C);  // 00532B37 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 00532B3C mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) {  // 00532B42 jnz 0x00532B86
        c.eax = c.esp + 0x18u;  // 00532B44 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00532B48 push eax
        c.ecx = c.esp + 0x30u;  // 00532B49 lea ecx, [esp+0x30]
        CallAt(c, 0x00119EF0, 0x00532B52);  // 00532B4D call 0x00119EF0
        Push(c, 0x802498u);  // 00532B52 push 0x802498
        Push(c, c.eax);  // 00532B57 push eax
        W32(c.esp + 0x2Cu, 0x3u);  // 00532B58 mov dword ptr [esp+0x2C], 0x03
        CallAt(c, 0x0011D7C0, 0x00532B65);  // 00532B60 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 00532B65 add esp, 0x08
        c.ecx = c.esp + 0x18u;  // 00532B68 lea ecx, [esp+0x18]
        W8(c.esp + 0x2Cu, uint8_t((c.eax & 0xFF)));  // 00532B6C mov byte ptr [esp+0x2C], al
        W32(c.esp + 0x24u, c.ebp);  // 00532B70 mov [esp+0x24], ebp
        CallAt(c, 0x0011D640, 0x00532B79);  // 00532B74 call 0x0011D640
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x2Cu)));  // 00532B79 mov al, byte ptr [esp+0x2C]
        if ((c.eax & 0xFF) == 0) goto loc_00532B88;  // 00532B7F jz 0x00532B88
        W8(c.esp + 0x14u, uint8_t(0x1u));  // 00532B81 mov byte ptr [esp+0x14], 0x01
    }
    SetLow8(c.ebx, 0u);  // 00532B86 xor bl, bl
loc_00532B88:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x14u)));  // 00532B88 mov al, byte ptr [esp+0x14]
    ua = (c.eax & 0xFF);
    c.edi = 0x1u;  // 00532B8E mov edi, 0x01
    if (ua == 0) goto loc_00532BA0;  // 00532B93 jz 0x00532BA0
    c.edi = c.ebp;  // 00532B95 mov edi, ebp
    goto loc_00532BA0;  // 00532B97 jmp 0x00532BA0
loc_00532BA0:
    c.ecx = R32(0x921E04u);  // 00532BA0 mov ecx, [0x00921E04]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x928u)));  // 00532BA6 mov al, byte ptr [ecx+0x928]
    ua = (c.eax & 0xFF); ub = (c.ebx & 0xFF);
    W8(c.esp + 0x2Cu, uint8_t((c.eax & 0xFF)));  // 00532BAE mov byte ptr [esp+0x2C], al
    if (ua == ub) goto loc_00532C2B;  // 00532BB2 jz 0x00532C2B
    ua = (c.eax & 0xFF);
    Push(c, 0x3E99999Au);  // 00532BB6 push 0x3E99999A
    Push(c, 0x0u);  // 00532BBB push 0x00
    Push(c, 0x3E99999Au);  // 00532BBD push 0x3E99999A
    if (ua != 0) {  // 00532BC2 jz 0x00532BEA
        c.edx = c.edi;  // 00532BC4 mov edx, edi
        c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x5Au));  // 00532BC6 imul edx, edx, 0x5A
        W32(c.esp + 0x24u, c.edx);  // 00532BC9 mov [esp+0x24], edx
        { uint32_t ea = (uint32_t)(c.esp + 0x24u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00532BCD fild [esp+0x24]
        FstpF(c, c.esp + 0x24u);  // 00532BD1 fstp [esp+0x24]
        c.eax = R32(c.esp + 0x24u);  // 00532BD5 mov eax, [esp+0x24]
        Push(c, c.eax);  // 00532BD9 push eax
        Push(c, c.esi);  // 00532BDA push esi
        CallAt(c, R32(0x9227B0u), 0x00532BE1);  // 00532BDB call [0x009227B0]
        Push(c, c.esi);  // 00532BE1 push esi
        CallAt(c, R32(0x922574u), 0x00532BE8);  // 00532BE2 call [0x00922574]
        goto loc_00532C0E;  // 00532BE8 jmp 0x00532C0E
    }
    c.ecx = c.edi;  // 00532BEA mov ecx, edi
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0xFFFFFFA6u));  // 00532BEC imul ecx, ecx, 0xFFFFFFA6
    W32(c.esp + 0x24u, c.ecx);  // 00532BEF mov [esp+0x24], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00532BF3 fild [esp+0x24]
    FstpF(c, c.esp + 0x24u);  // 00532BF7 fstp [esp+0x24]
    c.edx = R32(c.esp + 0x24u);  // 00532BFB mov edx, [esp+0x24]
    Push(c, c.edx);  // 00532BFF push edx
    Push(c, c.esi);  // 00532C00 push esi
    CallAt(c, R32(0x9227B0u), 0x00532C07);  // 00532C01 call [0x009227B0]
    Push(c, c.esi);  // 00532C07 push esi
    CallAt(c, R32(0x922570u), 0x00532C0E);  // 00532C08 call [0x00922570]
loc_00532C0E:
    c.esp = c.esp + 0x18u;  // 00532C0E add esp, 0x18
    Push(c, 0x83ABC8u);  // 00532C11 push 0x83ABC8
    Push(c, c.ecx);  // 00532C16 push ecx
    c.eax = c.esp;  // 00532C17 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00532C19 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00532C1D mov [eax], esi
    CallAt(c, 0x0011E750, 0x00532C24);  // 00532C1F call 0x0011E750
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x34u)));  // 00532C24 mov bl, byte ptr [esp+0x34]
    c.esp = c.esp + 0x8u;  // 00532C28 add esp, 0x08
loc_00532C2B:
    Push(c, 0x3E4CCCCDu);  // 00532C2B push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00532C35);  // 00532C30 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00532C35 add esp, 0x04
    goto loc_00532BA0;  // 00532C38 jmp 0x00532BA0
}

// BroLvl_kasserine_GetPanzerAndHanomag_WaitTill_536060 (00536060): a piece of BroLvl_kasserine_GetPanzerAndHanomag (+0x2A0); the texts KAS_E06L03_BLO_WeDidItThi, KAS_E06L03a_KEL_IhopeourD, KAS_E06L03b_HAW_Ithinkweg, KAS_E06L04_BLO_AwCrap, KAS_E06L05_DEN_PANZERS; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release; the script interface's 0x922188, 0x92220C, 0x9221A4; an SEH frame
void BroLvl_kasserine_GetPanzerAndHanomag_WaitTill_536060(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00536060 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00536066 push 0xFFFFFFFF
    Push(c, 0x349B8Cu);  // 00536068 push 0x349B8C
    Push(c, c.eax);  // 0053606D push eax
    c.eax = R32(0x921E04u);  // 0053606E mov eax, [0x00921E04]
    W32(c.fs_base, c.esp);  // 00536073 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0053607A sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 0053607F push esi
    if (ua != 0) {  // 00536080 jz 0x00536087
        c.eax = c.eax + 0x4u;  // 00536082 add eax, 0x04
        goto loc_00536089;  // 00536085 jmp 0x00536089
    }
    c.eax = 0u;  // 00536087 xor eax, eax
loc_00536089:
    c.eax = R32(c.eax);  // 00536089 mov eax, [eax]
    Push(c, 0xE73BBC6Fu);  // 0053608B push 0xE73BBC6F
    Push(c, c.eax);  // 00536090 push eax
    CallAt(c, R32(0x922188u), 0x00536097);  // 00536091 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00536097 add esp, 0x08
    c.eax = 0xC5FCAC19u;  // 0053609A mov eax, 0xC5FCAC19
    Push(c, c.eax);  // 0053609F push eax
    Push(c, c.ecx);  // 005360A0 push ecx
    c.ecx = R32(0x921E04u);  // 005360A1 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x860u);  // 005360A7 mov edx, [ecx+0x860]
    c.eax = c.esp;  // 005360AD mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005360AF mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 005360B3 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005360BA);  // 005360B5 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005360BA add esp, 0x08
    Push(c, 0x802964u);  // 005360BD push 0x802964
    c.ecx = c.esp + 0x8u;  // 005360C2 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005360CB);  // 005360C6 call 0x0011EB50
    c.eax = R32(0x921E04u);  // 005360CB mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x860u);  // 005360D0 mov eax, [eax+0x860]
    Push(c, 0x0u);  // 005360D6 push 0x00
    Push(c, 0x0u);  // 005360D8 push 0x00
    c.ecx = c.esp + 0xCu;  // 005360DA lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005360DE push ecx
    Push(c, c.eax);  // 005360DF push eax
    W32(c.esp + 0x24u, 0x0u);  // 005360E0 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x92220Cu), 0x005360EE);  // 005360E8 call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005360EE or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005360F1 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005360F4 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005360F8 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00536101);  // 005360FC call 0x0011D640
    c.edx = R32(0x921E04u);  // 00536101 mov edx, [0x00921E04]
    c.eax = 0x18F828CFu;  // 00536107 mov eax, 0x18F828CF
    Push(c, c.eax);  // 0053610C push eax
    Push(c, c.ecx);  // 0053610D push ecx
    c.ecx = R32(c.edx + 0x848u);  // 0053610E mov ecx, [edx+0x848]
    c.eax = c.esp;  // 00536114 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00536116 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0053611A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00536121);  // 0053611C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00536121 add esp, 0x08
    Push(c, 0x802948u);  // 00536124 push 0x802948
    c.ecx = c.esp + 0x8u;  // 00536129 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00536132);  // 0053612D call 0x0011EB50
    c.edx = R32(0x921E04u);  // 00536132 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x848u);  // 00536138 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 0053613E push 0x00
    Push(c, 0x0u);  // 00536140 push 0x00
    c.ecx = c.esp + 0xCu;  // 00536142 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00536146 push ecx
    Push(c, c.eax);  // 00536147 push eax
    W32(c.esp + 0x24u, 0x1u);  // 00536148 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x00536156);  // 00536150 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00536156 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00536159 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0053615D mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00536166);  // 00536161 call 0x0011D640
    c.edx = R32(0x921E04u);  // 00536166 mov edx, [0x00921E04]
    c.eax = 0xD826220Du;  // 0053616C mov eax, 0xD826220D
    Push(c, c.eax);  // 00536171 push eax
    Push(c, c.ecx);  // 00536172 push ecx
    c.ecx = R32(c.edx + 0x890u);  // 00536173 mov ecx, [edx+0x890]
    c.eax = c.esp;  // 00536179 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0053617B mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0053617F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00536186);  // 00536181 call 0x0011E570
    c.eax = R32(0x921E04u);  // 00536186 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0053618B add esp, 0x08
    if (c.eax != 0) {  // 00536190 jz 0x00536197
        c.eax = c.eax + 0x4u;  // 00536192 add eax, 0x04
        goto loc_00536199;  // 00536195 jmp 0x00536199
    }
    c.eax = 0u;  // 00536197 xor eax, eax
loc_00536199:
    c.eax = R32(c.eax);  // 00536199 mov eax, [eax]
    Push(c, 0x43AEDD27u);  // 0053619B push 0x43AEDD27
    Push(c, c.eax);  // 005361A0 push eax
    CallAt(c, R32(0x9221A4u), 0x005361A7);  // 005361A1 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005361A7 add esp, 0x08
    Push(c, 0x80292Cu);  // 005361AA push 0x80292C
    c.ecx = c.esp + 0x8u;  // 005361AF lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005361B8);  // 005361B3 call 0x0011EB50
    c.edx = R32(0x921E04u);  // 005361B8 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 005361BE mov eax, [edx+0x890]
    Push(c, 0x0u);  // 005361C4 push 0x00
    Push(c, 0x0u);  // 005361C6 push 0x00
    c.ecx = c.esp + 0xCu;  // 005361C8 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005361CC push ecx
    Push(c, c.eax);  // 005361CD push eax
    W32(c.esp + 0x24u, 0x2u);  // 005361CE mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x92220Cu), 0x005361DC);  // 005361D6 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005361DC add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 005361DF lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 005361E3 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005361EC);  // 005361E7 call 0x0011D640
    c.edx = R32(0x921E04u);  // 005361EC mov edx, [0x00921E04]
    c.eax = 0x59B4E0E5u;  // 005361F2 mov eax, 0x59B4E0E5
    Push(c, c.eax);  // 005361F7 push eax
    Push(c, c.ecx);  // 005361F8 push ecx
    c.ecx = R32(c.edx + 0x860u);  // 005361F9 mov ecx, [edx+0x860]
    c.eax = c.esp;  // 005361FF mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00536201 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00536205 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0053620C);  // 00536207 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0053620C add esp, 0x08
    Push(c, 0x802914u);  // 0053620F push 0x802914
    c.ecx = c.esp + 0x8u;  // 00536214 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0053621D);  // 00536218 call 0x0011EB50
    c.edx = R32(0x921E04u);  // 0053621D mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 00536223 mov eax, [edx+0x860]
    Push(c, 0x0u);  // 00536229 push 0x00
    Push(c, 0x0u);  // 0053622B push 0x00
    c.ecx = c.esp + 0xCu;  // 0053622D lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00536231 push ecx
    Push(c, c.eax);  // 00536232 push eax
    W32(c.esp + 0x24u, 0x3u);  // 00536233 mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x92220Cu), 0x00536241);  // 0053623B call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00536241 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00536244 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00536248 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00536251);  // 0053624C call 0x0011D640
    c.edx = R32(0x921E04u);  // 00536251 mov edx, [0x00921E04]
    c.eax = 0x4A512D9Cu;  // 00536257 mov eax, 0x4A512D9C
    Push(c, c.eax);  // 0053625C push eax
    Push(c, c.ecx);  // 0053625D push ecx
    c.ecx = R32(c.edx + 0x934u);  // 0053625E mov ecx, [edx+0x934]
    c.eax = c.esp;  // 00536264 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00536266 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0053626A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00536271);  // 0053626C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00536271 add esp, 0x08
    Push(c, 0x8028FCu);  // 00536274 push 0x8028FC
    c.ecx = c.esp + 0xCu;  // 00536279 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00536282);  // 0053627D call 0x0011EB50
    c.edx = R32(0x921E04u);  // 00536282 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 00536288 mov eax, [edx+0x934]
    Push(c, 0x0u);  // 0053628E push 0x00
    Push(c, 0x0u);  // 00536290 push 0x00
    c.ecx = c.esp + 0x10u;  // 00536292 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00536296 push ecx
    Push(c, c.eax);  // 00536297 push eax
    W32(c.esp + 0x24u, 0x4u);  // 00536298 mov dword ptr [esp+0x24], 0x04
    CallAt(c, R32(0x92220Cu), 0x005362A6);  // 005362A0 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005362A6 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 005362A9 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 005362AD mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x005362B6);  // 005362B1 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 005362B6 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 005362BA mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005362C1 pop esi
    c.esp = c.esp + 0x14u;  // 005362C2 add esp, 0x14
    return Ret(c);  // 005362C5 ret
}

// BroLvl_kasserine_WaitTillLoop_541B00 (00541B00): the texts ev05_first_flood_spawner; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, DynArray_Resize, DynArray_PushBack, PtrVector_Assign_PROLOGUE_45C270, FUN_0053ec40, Scr_Free; the script interface's 0x9221C4; a loop; an SEH frame
void BroLvl_kasserine_WaitTillLoop_541B00(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00541B00 push 0xFFFFFFFF
    Push(c, 0x34A6A4u);  // 00541B02 push 0x34A6A4
    c.eax = R32(c.fs_base);  // 00541B07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00541B0D push eax
    W32(c.fs_base, c.esp);  // 00541B0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00541B15 sub esp, 0x1C
    Push(c, c.ebp);  // 00541B18 push ebp
    Push(c, c.esi);  // 00541B19 push esi
    Push(c, c.edi);  // 00541B1A push edi
    Push(c, 0x8039DCu);  // 00541B1B push 0x8039DC
    c.ecx = c.esp + 0x10u;  // 00541B20 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00541B29);  // 00541B24 call 0x0011EB50
    c.ebp = 0u;  // 00541B29 xor ebp, ebp
    Push(c, c.ebp);  // 00541B2B push ebp
    Push(c, c.ebp);  // 00541B2C push ebp
    Push(c, c.ebp);  // 00541B2D push ebp
    c.eax = c.esp + 0x18u;  // 00541B2E lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00541B32 push 0xD786B4C
    Push(c, c.eax);  // 00541B37 push eax
    W32(c.esp + 0x44u, c.ebp);  // 00541B38 mov [esp+0x44], ebp
    CallAt(c, R32(0x9221C4u), 0x00541B42);  // 00541B3C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00541B42 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00541B45 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 00541B49 mov esi, eax
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00541B4B mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00541B58);  // 00541B53 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00541B58 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00541B5D push eax
    Push(c, c.ecx);  // 00541B5E push ecx
    c.eax = c.esp;  // 00541B5F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00541B61 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 00541B65 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00541B6C);  // 00541B67 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00541B6C add esp, 0x08
    W32(c.esp + 0x10u, c.ebp);  // 00541B6F mov [esp+0x10], ebp
    W32(c.esp + 0x14u, c.ebp);  // 00541B73 mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebp);  // 00541B77 mov [esp+0x18], ebp
    c.eax = R32(0x921E04u);  // 00541B7B mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x88Cu);  // 00541B80 mov ecx, [eax+0x88C]
    c.edx = 0u;  // 00541B86 xor edx, edx
    c.esi = 0u;  // 00541B88 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 00541B8C setnle dl
    W32(c.esp + 0x30u, 0x1u);  // 00541B8F mov dword ptr [esp+0x30], 0x01
    c.ecx = c.edx;  // 00541B97 mov ecx, edx
    if (c.ecx == c.ebp) goto loc_00541BE9;  // 00541B9B jz 0x00541BE9
    c.ecx = c.ecx;  // 00541B9D lea ecx, [ecx]
loc_00541BA0:
    c.edi = c.eax + 0x884u;  // 00541BA0 lea edi, [eax+0x884]
    if (c.esi < R32(c.edi + 0x8u)) {  // 00541BA9 jnb 0x00541BB2
        c.eax = R32(c.edi);  // 00541BAB mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 00541BAD lea eax, [eax+esi*4]
        goto loc_00541BC6;  // 00541BB0 jmp 0x00541BC6
    }
    c.eax = c.esi + 0x1u;  // 00541BB2 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00541BB5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00541BB8 push ecx
    Push(c, c.eax);  // 00541BB9 push eax
    c.ecx = c.edi;  // 00541BBA mov ecx, edi
    CallAt(c, 0x00015A90, 0x00541BC1);  // 00541BBC call 0x00015A90
    c.edx = R32(c.edi);  // 00541BC1 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 00541BC3 lea eax, [edx+esi*4]
loc_00541BC6:
    Push(c, c.eax);  // 00541BC6 push eax
    c.ecx = c.esp + 0x14u;  // 00541BC7 lea ecx, [esp+0x14]
    CallAt(c, 0x00015B50, 0x00541BD0);  // 00541BCB call 0x00015B50
    c.eax = R32(0x921E04u);  // 00541BD0 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x88Cu);  // 00541BD5 mov ecx, [eax+0x88C]
    c.edx = 0u;  // 00541BDB xor edx, edx
    c.esi = c.esi + 1u;  // 00541BDD inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00541BE0 setl dl
    c.ecx = c.edx;  // 00541BE3 mov ecx, edx
    if (c.ecx != c.ebp) goto loc_00541BA0;  // 00541BE7 jnz 0x00541BA0
loc_00541BE9:
    c.eax = c.eax + 0x934u;  // 00541BE9 add eax, 0x934
    Push(c, c.eax);  // 00541BEE push eax
    c.ecx = c.esp + 0x14u;  // 00541BEF lea ecx, [esp+0x14]
    CallAt(c, 0x00015B50, 0x00541BF8);  // 00541BF3 call 0x00015B50
    c.eax = R32(0x921E04u);  // 00541BF8 mov eax, [0x00921E04]
    c.eax = c.eax + 0x860u;  // 00541BFD add eax, 0x860
    Push(c, c.eax);  // 00541C02 push eax
    c.ecx = c.esp + 0x14u;  // 00541C03 lea ecx, [esp+0x14]
    CallAt(c, 0x00015B50, 0x00541C0C);  // 00541C07 call 0x00015B50
    c.eax = R32(0x921E04u);  // 00541C0C mov eax, [0x00921E04]
    if (c.eax != c.ebp) {  // 00541C13 jz 0x00541C1A
        c.esi = c.eax + 0x4u;  // 00541C15 lea esi, [eax+0x04]
        goto loc_00541C1C;  // 00541C18 jmp 0x00541C1C
    }
    c.esi = 0u;  // 00541C1A xor esi, esi
loc_00541C1C:
    LoadSS(c, 0, R32(0x8039D8u));  // 00541C1C movss xmm0, dword ptr [0x008039D8]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00541C24 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 00541C2A mov ecx, [esp+0x1C]
    LoadSS(c, 0, R32(0x8039D4u));  // 00541C2E movss xmm0, dword ptr [0x008039D4]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00541C36 movss [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 00541C3C mov edx, [esp+0x20]
    c.xmm[0] = X86Xmm{};  // 00541C40 xorps xmm0, xmm0
    c.esp = c.esp - 0xCu;  // 00541C43 sub esp, 0x0C
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00541C46 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x8039D0u));  // 00541C4C movss xmm0, dword ptr [0x008039D0]
    c.eax = c.esp;  // 00541C54 mov eax, esp
    W32(c.eax, c.ecx);  // 00541C56 mov [eax], ecx
    c.ecx = R32(c.esp + 0x30u);  // 00541C58 mov ecx, [esp+0x30]
    W32(c.eax + 0x4u, c.edx);  // 00541C5C mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00541C5F mov [eax+0x08], ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00541C62 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x8039CCu));  // 00541C68 movss xmm0, dword ptr [0x008039CC]
    c.eax = R32(c.esp + 0x28u);  // 00541C70 mov eax, [esp+0x28]
    c.esp = c.esp - 0xCu;  // 00541C74 sub esp, 0x0C
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00541C77 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83F1F4u));  // 00541C7D movss xmm0, dword ptr [0x0083F1F4]
    c.ecx = R32(c.esp + 0x38u);  // 00541C85 mov ecx, [esp+0x38]
    c.edx = c.esp;  // 00541C89 mov edx, esp
    W32(c.edx, c.eax);  // 00541C8B mov [edx], eax
    W32(c.edx + 0x4u, c.ecx);  // 00541C8D mov [edx+0x04], ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00541C90 movss [esp+0x3C], xmm0
    c.eax = R32(c.esp + 0x3Cu);  // 00541C96 mov eax, [esp+0x3C]
    LoadSS(c, 0, R32(0x8039C8u));  // 00541C9A movss xmm0, dword ptr [0x008039C8]
    W32(c.edx + 0x8u, c.eax);  // 00541CA2 mov [edx+0x08], eax
    c.esp = c.esp - 0xCu;  // 00541CA5 sub esp, 0x0C
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00541CA8 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x8039C4u));  // 00541CAE movss xmm0, dword ptr [0x008039C4]
    c.edx = R32(c.esp + 0x40u);  // 00541CB6 mov edx, [esp+0x40]
    c.ecx = c.esp;  // 00541CBA mov ecx, esp
    W32(c.ecx, c.edx);  // 00541CBC mov [ecx], edx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00541CBE movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x8039C0u));  // 00541CC4 movss xmm0, dword ptr [0x008039C0]
    c.eax = R32(c.esp + 0x44u);  // 00541CCC mov eax, [esp+0x44]
    W32(c.ecx + 0x4u, c.eax);  // 00541CD0 mov [ecx+0x04], eax
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00541CD3 movss [esp+0x48], xmm0
    c.edx = R32(c.esp + 0x48u);  // 00541CD9 mov edx, [esp+0x48]
    c.esp = c.esp - 0xCu;  // 00541CDD sub esp, 0x0C
    W32(c.ecx + 0x8u, c.edx);  // 00541CE0 mov [ecx+0x08], edx
    c.ecx = c.esp;  // 00541CE3 mov ecx, esp
    c.eax = c.esp + 0x40u;  // 00541CE5 lea eax, [esp+0x40]
    W32(c.esp + 0x3Cu, c.esp);  // 00541CE9 mov [esp+0x3C], esp
    Push(c, c.eax);  // 00541CED push eax
    W32(c.ecx, c.ebp);  // 00541CEE mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 00541CF0 mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 00541CF3 mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x00541CFB);  // 00541CF6 call 0x0045C270
    Push(c, c.ecx);  // 00541CFB push ecx
    c.ecx = R32(c.esi);  // 00541CFC mov ecx, [esi]
    c.eax = c.esp;  // 00541CFE mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00541D00 mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 00541D04 mov [eax], ecx
    CallAt(c, 0x0053EC40, 0x00541D0B);  // 00541D06 call 0x0053EC40
    c.eax = R32(c.esp + 0x44u);  // 00541D0B mov eax, [esp+0x44]
    c.esp = c.esp + 0x34u;  // 00541D0F add esp, 0x34
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00541D14 mov dword ptr [esp+0x30], 0xFFFFFFFF
    if (ua != ub) {  // 00541D1C jz 0x00541D27
        Push(c, c.eax);  // 00541D1E push eax
        CallAt(c, 0x002F5E10, 0x00541D24);  // 00541D1F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00541D24 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 00541D27 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 00541D2B pop edi
    c.esi = Pop(c);  // 00541D2C pop esi
    W32(c.fs_base, c.ecx);  // 00541D2D mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00541D34 pop ebp
    c.esp = c.esp + 0x28u;  // 00541D35 add esp, 0x28
    return Ret(c);  // 00541D38 ret
}

// BroLvl_kasserine_WaitLoop_54987D (0054987D): a piece of FUN_00549740 (+0x13D); the texts ev06_pinched_germans; calls Scr_Wait, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_WaitFrames, Scr_Free; the script interface's 0x922520, 0x922928, 0x92216C; a loop
void BroLvl_kasserine_WaitLoop_54987D(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = c.ecx;  // 0054987D lea ecx, [ecx]
loc_00549880:
    Push(c, 0x3E4CCCCDu);  // 00549880 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0054988A);  // 00549885 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0054988A mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x960u)));  // 0054988F mov cl, byte ptr [eax+0x960]
    c.esp = c.esp + 0x4u;  // 00549895 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00549880;  // 0054989A jz 0x00549880
    c.edi = 0u;  // 0054989C xor edi, edi
    W8(c.eax + 0x8E8u, uint8_t(0x0u));  // 0054989E mov byte ptr [eax+0x8E8], 0x00
    W32(c.esp + 0x14u, c.edi);  // 005498A5 mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.edi);  // 005498A9 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 005498AD mov [esp+0x1C], edi
    Push(c, 0x803CE8u);  // 005498B1 push 0x803CE8
    c.ecx = c.esp + 0x14u;  // 005498B6 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.edi);  // 005498BA mov [esp+0x2C], edi
    CallAt(c, 0x0011EB50, 0x005498C3);  // 005498BE call 0x0011EB50
    Push(c, c.edi);  // 005498C3 push edi
    c.ecx = c.esp + 0x18u;  // 005498C4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005498C8 push ecx
    c.eax = 0x2D36ED4Eu;  // 005498C9 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 005498CE push eax
    c.edx = c.esp + 0x1Cu;  // 005498CF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005498D3 push edx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 005498D4 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011F5D0, 0x005498DE);  // 005498D9 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 005498DE add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 005498E1 lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 005498E5 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x005498EF);  // 005498EA call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 005498EF mov ecx, [esp+0x1C]
    c.eax = 0u;  // 005498F3 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 005498F7 setnle al
    if (c.eax == c.edi) goto loc_005499DC;  // 005498FC jz 0x005499DC
    c.esi = 0x1u;  // 00549902 mov esi, 0x01
loc_00549907:
    c.ebx = c.esi - 0x1u;  // 00549907 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 0054990C jnb 0x00549916
        c.eax = R32(c.esp + 0x14u);  // 0054990E mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 00549912 add eax, edi
        goto loc_0054992B;  // 00549914 jmp 0x0054992B
    }
    c.ecx = c.esi + 0x3u;  // 00549916 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00549919 push ecx
    Push(c, c.esi);  // 0054991A push esi
    c.ecx = c.esp + 0x1Cu;  // 0054991B lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00549924);  // 0054991F call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00549924 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 00549928 lea eax, [edi+edx*1]
loc_0054992B:
    c.eax = R32(c.eax);  // 0054992B mov eax, [eax]
    Push(c, 0x0u);  // 0054992D push 0x00
    Push(c, c.eax);  // 0054992F push eax
    CallAt(c, R32(0x922520u), 0x00549936);  // 00549930 call [0x00922520]
    c.ebp = c.eax;  // 00549936 mov ebp, eax
    c.eax = R32(c.esp + 0x24u);  // 00549938 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0054993C add esp, 0x08
    if (c.ebx < c.eax) {  // 00549941 jnb 0x0054994B
        c.eax = R32(c.esp + 0x14u);  // 00549943 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 00549947 add eax, edi
        goto loc_00549960;  // 00549949 jmp 0x00549960
    }
    c.ecx = c.esi + 0x3u;  // 0054994B lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0054994E push ecx
    Push(c, c.esi);  // 0054994F push esi
    c.ecx = c.esp + 0x1Cu;  // 00549950 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00549959);  // 00549954 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00549959 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 0054995D lea eax, [edi+edx*1]
loc_00549960:
    W32(c.eax, c.ebp);  // 00549960 mov [eax], ebp
    if (c.ebx < R32(c.esp + 0x1Cu)) {  // 00549966 jnb 0x00549970
        c.eax = R32(c.esp + 0x14u);  // 00549968 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 0054996C add eax, edi
        goto loc_00549985;  // 0054996E jmp 0x00549985
    }
    c.ecx = c.esi + 0x3u;  // 00549970 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00549973 push ecx
    Push(c, c.esi);  // 00549974 push esi
    c.ecx = c.esp + 0x1Cu;  // 00549975 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0054997E);  // 00549979 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 0054997E mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 00549982 lea eax, [edi+edx*1]
loc_00549985:
    c.ebp = R32(c.eax);  // 00549985 mov ebp, [eax]
    Push(c, 0x10u);  // 00549987 push 0x10
    CallAt(c, R32(0x922928u), 0x0054998F);  // 00549989 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054998F add esp, 0x04
    if (c.eax != 0) {  // 00549994 jz 0x005499AB
        W32(c.eax, 0x7F4A1Cu);  // 00549996 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x539940u);  // 0054999C mov dword ptr [eax+0x04], 0x539940
        W32(c.eax + 0x8u, c.ebp);  // 005499A3 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.ebx);  // 005499A6 mov [eax+0x0C], ebx
        goto loc_005499AD;  // 005499A9 jmp 0x005499AD
    }
    c.eax = 0u;  // 005499AB xor eax, eax
loc_005499AD:
    Push(c, 0x0u);  // 005499AD push 0x00
    Push(c, c.eax);  // 005499AF push eax
    Push(c, c.ebp);  // 005499B0 push ebp
    Push(c, 0x0u);  // 005499B1 push 0x00
    Push(c, 0x0u);  // 005499B3 push 0x00
    Push(c, 0x0u);  // 005499B5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005499BD);  // 005499B7 call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 005499BD mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 005499C1 add esp, 0x18
    c.esi = c.esi + 1u;  // 005499C4 inc esi
    c.edx = 0u;  // 005499C5 xor edx, edx
    c.eax = c.esi - 0x1u;  // 005499C7 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005499CA add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005499CF setl dl
    c.eax = c.edx;  // 005499D2 mov eax, edx
    if (c.eax != 0) goto loc_00549907;  // 005499D6 jnz 0x00549907
loc_005499DC:
    Push(c, 0x0u);  // 005499DC push 0x00
    CallAt(c, 0x0011E540, 0x005499E3);  // 005499DE call 0x0011E540
    c.eax = R32(0x921E04u);  // 005499E3 mov eax, [0x00921E04]
    c.esp = c.esp + 0x4u;  // 005499E8 add esp, 0x04
    if (c.eax != 0) {  // 005499ED jz 0x005499F4
        c.eax = c.eax + 0x4u;  // 005499EF add eax, 0x04
        goto loc_005499F6;  // 005499F2 jmp 0x005499F6
    }
    c.eax = 0u;  // 005499F4 xor eax, eax
loc_005499F6:
    c.esi = R32(c.eax);  // 005499F6 mov esi, [eax]
    Push(c, 0xCu);  // 005499F8 push 0x0C
    CallAt(c, R32(0x922928u), 0x00549A00);  // 005499FA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00549A00 add esp, 0x04
    if (c.eax != 0) {  // 00549A05 jz 0x00549A19
        W32(c.eax, 0x7F5BA0u);  // 00549A07 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x544FD0u);  // 00549A0D mov dword ptr [eax+0x04], 0x544FD0
        W32(c.eax + 0x8u, c.esi);  // 00549A14 mov [eax+0x08], esi
        goto loc_00549A1B;  // 00549A17 jmp 0x00549A1B
    }
    c.eax = 0u;  // 00549A19 xor eax, eax
loc_00549A1B:
    Push(c, 0x0u);  // 00549A1B push 0x00
    Push(c, c.eax);  // 00549A1D push eax
    Push(c, c.esi);  // 00549A1E push esi
    Push(c, 0x0u);  // 00549A1F push 0x00
    Push(c, 0x0u);  // 00549A21 push 0x00
    Push(c, 0x0u);  // 00549A23 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00549A2B);  // 00549A25 call [0x0092216C]
    c.eax = R32(c.esp + 0x2Cu);  // 00549A2B mov eax, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 00549A2F add esp, 0x18
    ua = c.eax;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00549A34 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != 0) {  // 00549A3C jz 0x00549A47
        Push(c, c.eax);  // 00549A3E push eax
        CallAt(c, 0x002F5E10, 0x00549A44);  // 00549A3F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00549A44 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 00549A47 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 00549A4B pop edi
    c.esi = Pop(c);  // 00549A4C pop esi
    c.ebp = Pop(c);  // 00549A4D pop ebp
    W32(c.fs_base, c.ecx);  // 00549A4E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00549A55 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00549A56 add esp, 0x1C
    return Ret(c);  // 00549A59 ret
}

// BroLvl_kasserine_Event2OverwatchGroup_RunOn_54A4A0 (0054A4A0): a piece of BroLvl_kasserine_Event2OverwatchGroup (+0x400); the texts ev06_tank_trigger01, 4300, ev06_tank_trigger02, 4400, ev06_tank_trigger03, 4450; calls ScriptString_FromText, ScriptString_Release, BroLvl_kasserine_WaitTill_5393B0; the script interface's 0x922188, 0x922928, 0x92216C, 0x9221C4; an SEH frame
void BroLvl_kasserine_Event2OverwatchGroup_RunOn_54A4A0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0054A4A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0054A4A6 push 0xFFFFFFFF
    Push(c, 0x34ACE3u);  // 0054A4A8 push 0x34ACE3
    Push(c, c.eax);  // 0054A4AD push eax
    c.eax = R32(0x921E04u);  // 0054A4AE mov eax, [0x00921E04]
    W32(c.fs_base, c.esp);  // 0054A4B3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0054A4BA sub esp, 0x08
    W32(c.eax + 0x998u, 0xFFFFFF9Cu);  // 0054A4BD mov dword ptr [eax+0x998], 0xFFFFFF9C
    c.eax = R32(0x921E04u);  // 0054A4C7 mov eax, [0x00921E04]
    ua = c.eax;
    Push(c, c.esi);  // 0054A4CE push esi
    Push(c, c.edi);  // 0054A4CF push edi
    if (ua != 0) {  // 0054A4D0 jz 0x0054A4D7
        c.eax = c.eax + 0x4u;  // 0054A4D2 add eax, 0x04
        goto loc_0054A4D9;  // 0054A4D5 jmp 0x0054A4D9
    }
    c.eax = 0u;  // 0054A4D7 xor eax, eax
loc_0054A4D9:
    c.eax = R32(c.eax);  // 0054A4D9 mov eax, [eax]
    Push(c, 0x1D76E920u);  // 0054A4DB push 0x1D76E920
    Push(c, c.eax);  // 0054A4E0 push eax
    CallAt(c, R32(0x922188u), 0x0054A4E7);  // 0054A4E1 call [0x00922188]
    c.eax = R32(0x921E04u);  // 0054A4E7 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 0054A4EC add esp, 0x08
    if (c.eax != 0) {  // 0054A4F1 jz 0x0054A4F8
        c.eax = c.eax + 0x4u;  // 0054A4F3 add eax, 0x04
        goto loc_0054A4FA;  // 0054A4F6 jmp 0x0054A4FA
    }
    c.eax = 0u;  // 0054A4F8 xor eax, eax
loc_0054A4FA:
    c.esi = R32(c.eax);  // 0054A4FA mov esi, [eax]
    Push(c, 0xCu);  // 0054A4FC push 0x0C
    CallAt(c, R32(0x922928u), 0x0054A504);  // 0054A4FE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0054A504 add esp, 0x04
    if (c.eax != 0) {  // 0054A509 jz 0x0054A51D
        W32(c.eax, 0x7F5BA0u);  // 0054A50B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5496A0u);  // 0054A511 mov dword ptr [eax+0x04], 0x5496A0
        W32(c.eax + 0x8u, c.esi);  // 0054A518 mov [eax+0x08], esi
        goto loc_0054A51F;  // 0054A51B jmp 0x0054A51F
    }
    c.eax = 0u;  // 0054A51D xor eax, eax
loc_0054A51F:
    Push(c, 0x0u);  // 0054A51F push 0x00
    Push(c, c.eax);  // 0054A521 push eax
    Push(c, c.esi);  // 0054A522 push esi
    Push(c, 0x0u);  // 0054A523 push 0x00
    Push(c, 0x0u);  // 0054A525 push 0x00
    Push(c, 0x0u);  // 0054A527 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0054A52F);  // 0054A529 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0054A52F add esp, 0x18
    Push(c, 0x803F30u);  // 0054A532 push 0x803F30
    c.ecx = c.esp + 0xCu;  // 0054A537 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0054A540);  // 0054A53B call 0x0011EB50
    Push(c, 0x0u);  // 0054A540 push 0x00
    Push(c, 0x0u);  // 0054A542 push 0x00
    Push(c, 0x0u);  // 0054A544 push 0x00
    c.ecx = c.esp + 0x14u;  // 0054A546 lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0054A54A push 0xD786B4C
    Push(c, c.ecx);  // 0054A54F push ecx
    W32(c.esp + 0x2Cu, 0x0u);  // 0054A550 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0054A55E);  // 0054A558 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0054A55E add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0054A561 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0054A565 mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0054A567 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0054A574);  // 0054A56F call 0x0011D640
    c.eax = R32(0x921E04u);  // 0054A574 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0054A57B jz 0x0054A582
        c.edi = c.eax + 0x4u;  // 0054A57D lea edi, [eax+0x04]
        goto loc_0054A584;  // 0054A580 jmp 0x0054A584
    }
    c.edi = 0u;  // 0054A582 xor edi, edi
loc_0054A584:
    Push(c, c.ecx);  // 0054A584 push ecx
    c.ecx = c.esp;  // 0054A585 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0054A587 mov [esp+0x0C], esp
    Push(c, 0x803E74u);  // 0054A58B push 0x803E74
    CallAt(c, 0x0011EB50, 0x0054A595);  // 0054A590 call 0x0011EB50
    Push(c, c.ecx);  // 0054A595 push ecx
    c.eax = c.esp;  // 0054A596 mov eax, esp
    W32(c.eax, 0x10CCu);  // 0054A598 mov dword ptr [eax], 0x10CC
    W32(c.esp + 0x10u, c.esp);  // 0054A59E mov [esp+0x10], esp
    Push(c, c.ecx);  // 0054A5A2 push ecx
    c.eax = c.esp;  // 0054A5A3 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0054A5A5 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0054A5A9 mov [eax], esi
    c.edx = R32(c.edi);  // 0054A5AB mov edx, [edi]
    Push(c, c.ecx);  // 0054A5AD push ecx
    c.eax = c.esp;  // 0054A5AE mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0054A5B0 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0054A5B4 mov [eax], edx
    CallAt(c, 0x005393B0, 0x0054A5BB);  // 0054A5B6 call 0x005393B0
    c.esp = c.esp + 0x10u;  // 0054A5BB add esp, 0x10
    Push(c, 0x803F1Cu);  // 0054A5BE push 0x803F1C
    c.ecx = c.esp + 0xCu;  // 0054A5C3 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0054A5CC);  // 0054A5C7 call 0x0011EB50
    Push(c, 0x0u);  // 0054A5CC push 0x00
    Push(c, 0x0u);  // 0054A5CE push 0x00
    Push(c, 0x0u);  // 0054A5D0 push 0x00
    c.eax = c.esp + 0x14u;  // 0054A5D2 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0054A5D6 push 0xD786B4C
    Push(c, c.eax);  // 0054A5DB push eax
    W32(c.esp + 0x2Cu, 0x1u);  // 0054A5DC mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0054A5EA);  // 0054A5E4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0054A5EA add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0054A5ED lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0054A5F1 mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0054A5F3 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0054A600);  // 0054A5FB call 0x0011D640
    c.eax = R32(0x921E04u);  // 0054A600 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0054A607 jz 0x0054A60E
        c.edi = c.eax + 0x4u;  // 0054A609 lea edi, [eax+0x04]
        goto loc_0054A610;  // 0054A60C jmp 0x0054A610
    }
    c.edi = 0u;  // 0054A60E xor edi, edi
loc_0054A610:
    Push(c, c.ecx);  // 0054A610 push ecx
    c.ecx = c.esp;  // 0054A611 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0054A613 mov [esp+0x0C], esp
    Push(c, 0x803E64u);  // 0054A617 push 0x803E64
    CallAt(c, 0x0011EB50, 0x0054A621);  // 0054A61C call 0x0011EB50
    Push(c, c.ecx);  // 0054A621 push ecx
    c.eax = c.esp;  // 0054A622 mov eax, esp
    W32(c.eax, 0x1130u);  // 0054A624 mov dword ptr [eax], 0x1130
    W32(c.esp + 0x10u, c.esp);  // 0054A62A mov [esp+0x10], esp
    Push(c, c.ecx);  // 0054A62E push ecx
    c.eax = c.esp;  // 0054A62F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0054A631 mov [esp+0x14], esp
    Push(c, c.ecx);  // 0054A635 push ecx
    W32(c.eax, c.esi);  // 0054A636 mov [eax], esi
    c.ecx = R32(c.edi);  // 0054A638 mov ecx, [edi]
    c.eax = c.esp;  // 0054A63A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0054A63C mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0054A640 mov [eax], ecx
    CallAt(c, 0x005393B0, 0x0054A647);  // 0054A642 call 0x005393B0
    c.esp = c.esp + 0x10u;  // 0054A647 add esp, 0x10
    Push(c, 0x803F08u);  // 0054A64A push 0x803F08
    c.ecx = c.esp + 0x10u;  // 0054A64F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0054A658);  // 0054A653 call 0x0011EB50
    Push(c, 0x0u);  // 0054A658 push 0x00
    Push(c, 0x0u);  // 0054A65A push 0x00
    Push(c, 0x0u);  // 0054A65C push 0x00
    c.edx = c.esp + 0x18u;  // 0054A65E lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0054A662 push 0xD786B4C
    Push(c, c.edx);  // 0054A667 push edx
    W32(c.esp + 0x2Cu, 0x2u);  // 0054A668 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221C4u), 0x0054A676);  // 0054A670 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0054A676 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0054A679 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0054A67D mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0054A67F mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0054A68C);  // 0054A687 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0054A68C mov eax, [0x00921E04]
    if (c.eax != 0) {  // 0054A693 jz 0x0054A69A
        c.edi = c.eax + 0x4u;  // 0054A695 lea edi, [eax+0x04]
        goto loc_0054A69C;  // 0054A698 jmp 0x0054A69C
    }
    c.edi = 0u;  // 0054A69A xor edi, edi
loc_0054A69C:
    Push(c, c.ecx);  // 0054A69C push ecx
    c.ecx = c.esp;  // 0054A69D mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0054A69F mov [esp+0x0C], esp
    Push(c, 0x802A64u);  // 0054A6A3 push 0x802A64
    CallAt(c, 0x0011EB50, 0x0054A6AD);  // 0054A6A8 call 0x0011EB50
    Push(c, c.ecx);  // 0054A6AD push ecx
    c.eax = c.esp;  // 0054A6AE mov eax, esp
    W32(c.eax, 0x1162u);  // 0054A6B0 mov dword ptr [eax], 0x1162
    W32(c.esp + 0x10u, c.esp);  // 0054A6B6 mov [esp+0x10], esp
    Push(c, c.ecx);  // 0054A6BA push ecx
    c.eax = c.esp;  // 0054A6BB mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0054A6BD mov [esp+0x14], esp
    Push(c, c.ecx);  // 0054A6C1 push ecx
    W32(c.eax, c.esi);  // 0054A6C2 mov [eax], esi
    c.ecx = R32(c.edi);  // 0054A6C4 mov ecx, [edi]
    c.eax = c.esp;  // 0054A6C6 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0054A6C8 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0054A6CC mov [eax], ecx
    CallAt(c, 0x005393B0, 0x0054A6D3);  // 0054A6CE call 0x005393B0
    c.ecx = R32(c.esp + 0x20u);  // 0054A6D3 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 0054A6D7 add esp, 0x10
    c.edi = Pop(c);  // 0054A6DA pop edi
    W32(c.fs_base, c.ecx);  // 0054A6DB mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0054A6E2 pop esi
    c.esp = c.esp + 0x14u;  // 0054A6E3 add esp, 0x14
    return Ret(c);  // 0054A6E6 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00531C60) { decomp::BroLvl_kasserine_WaitLoop_531C60(ctx); }
DECOMP_FUNC(00532A20) { decomp::BroLvl_kasserine_MashCampDoors_WaitNotifyLoop_532A20(ctx); }
DECOMP_FUNC(00536060) { decomp::BroLvl_kasserine_GetPanzerAndHanomag_WaitTill_536060(ctx); }
DECOMP_FUNC(00541B00) { decomp::BroLvl_kasserine_WaitTillLoop_541B00(ctx); }
DECOMP_FUNC(0054987D) { decomp::BroLvl_kasserine_WaitLoop_54987D(ctx); }
DECOMP_FUNC(0054A4A0) { decomp::BroLvl_kasserine_Event2OverwatchGroup_RunOn_54A4A0(ctx); }
