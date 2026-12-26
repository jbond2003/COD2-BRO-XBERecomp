// script / LIBEATOR mission section, agent 2 round 42: libeator level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_libeator_EndOn_RandomInt_script_origin (00577B50): calls the script interface's Scr_EndOn, the script interface's Scr_RandomInt, the script interface's Scr_RandomFloatRange (3 times), the script interface's Scr_RandomInt (3 times), the script interface's ScrEnt_GetOrigin (3 times), the script interface's GScr_Spawn ("script_origin"), DynArray_Resize4_PROLOGUE, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, the script interface's Scr_RandomFloatRange, Scr_Wait, the script interface's GScr_PlaySound ("specific_flak_pushed_b"), the script interface's Scr_RandomInt, the script interface's ScrEnt_GetOrigin, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_RandomFloat, Scr_Wait; sets to 1 the byte +0xC90 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_libeator_EndOn_RandomInt_script_origin(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00577B50 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00577B56 push 0xFFFFFFFF
    Push(c, 0x34C83Du);  // 00577B58 push 0x34C83D
    Push(c, c.eax);  // 00577B5D push eax
    c.eax = R32(0x921E54u);  // 00577B5E mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 00577B63 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCCu;  // 00577B6A sub esp, 0xCC
    ua = c.eax;
    Push(c, c.ebx);  // 00577B72 push ebx
    Push(c, c.ebp);  // 00577B73 push ebp
    Push(c, c.esi);  // 00577B74 push esi
    Push(c, c.edi);  // 00577B75 push edi
    if (ua != 0) {  // 00577B76 jz 0x00577B7D
        c.eax = c.eax + 0x4u;  // 00577B78 add eax, 0x04
        goto loc_00577B7F;  // 00577B7B jmp 0x00577B7F
    }
    c.eax = 0u;  // 00577B7D xor eax, eax
loc_00577B7F:
    c.eax = R32(c.eax);  // 00577B7F mov eax, [eax]
    Push(c, 0x25C2CCF0u);  // 00577B81 push 0x25C2CCF0
    Push(c, c.eax);  // 00577B86 push eax
    CallAt(c, R32(0x922188u), 0x00577B8D);  // 00577B87 call [0x00922188]
    c.eax = R32(0x921E54u);  // 00577B8D mov eax, [0x00921E54]
    W8(c.eax + 0xC90u, uint8_t(0x1u));  // 00577B92 mov byte ptr [eax+0xC90], 0x01
    c.ecx = R32(0x921E54u);  // 00577B99 mov ecx, [0x00921E54]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xC90u)));  // 00577B9F mov al, byte ptr [ecx+0xC90]
    c.esp = c.esp + 0x8u;  // 00577BA5 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_005780CA;  // 00577BAA jz 0x005780CA
loc_00577BB0:
    Push(c, 0xAu);  // 00577BB0 push 0x0A
    CallAt(c, R32(0x92222Cu), 0x00577BB8);  // 00577BB2 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 00577BB8 add esp, 0x04
    c.eax = c.eax + 1u;  // 00577BBB inc eax
    c.ecx = 0u;  // 00577BBC xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00577BC0 setnle cl
    if (c.ecx == 0) goto loc_005780A0;  // 00577BC5 jz 0x005780A0
    W32(c.esp + 0x28u, c.eax);  // 00577BCB mov [esp+0x28], eax
loc_00577BD0:
    Push(c, 0x3F800000u);  // 00577BD0 push 0x3F800000
    Push(c, 0xBF800000u);  // 00577BD5 push 0xBF800000
    CallAt(c, R32(0x922238u), 0x00577BE0);  // 00577BDA call [0x00922238]
    Push(c, 0x3F800000u);  // 00577BE0 push 0x3F800000
    FstpF(c, c.esp + 0x38u);  // 00577BE5 fstp [esp+0x38]
    Push(c, 0xBF800000u);  // 00577BE9 push 0xBF800000
    CallAt(c, R32(0x922238u), 0x00577BF4);  // 00577BEE call [0x00922238]
    Push(c, 0xBF800000u);  // 00577BF4 push 0xBF800000
    FstpF(c, c.esp + 0x48u);  // 00577BF9 fstp [esp+0x48]
    Push(c, 0xBF800000u);  // 00577BFD push 0xBF800000
    CallAt(c, R32(0x922238u), 0x00577C08);  // 00577C02 call [0x00922238]
    FstpF(c, c.esp + 0x54u);  // 00577C08 fstp [esp+0x54]
    Push(c, 0x400u);  // 00577C0C push 0x400
    CallAt(c, R32(0x92222Cu), 0x00577C17);  // 00577C11 call [0x0092222C]
    c.esi = c.eax;  // 00577C17 mov esi, eax
    Push(c, 0x400u);  // 00577C19 push 0x400
    c.esi = c.esi + 0x400u;  // 00577C1E add esi, 0x400
    CallAt(c, R32(0x92222Cu), 0x00577C2A);  // 00577C24 call [0x0092222C]
    c.edi = c.eax;  // 00577C2A mov edi, eax
    Push(c, 0x400u);  // 00577C2C push 0x400
    c.edi = c.edi + 0x200u;  // 00577C31 add edi, 0x200
    CallAt(c, R32(0x92222Cu), 0x00577C3D);  // 00577C37 call [0x0092222C]
    c.edx = R32(c.esp + 0x50u);  // 00577C3D mov edx, [esp+0x50]
    LoadSS(c, 1, R32(0x922EACu));  // 00577C41 movss xmm1, dword ptr [0x00922EAC]
    c.ecx = c.eax;  // 00577C49 mov ecx, eax
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 00577C4B cvtsi2ss xmm0, esi
    c.esi = R32(0x922EC0u);  // 00577C4F mov esi, [0x00922EC0]
    c.esp = c.esp + 0x24u;  // 00577C55 add esp, 0x24
    c.ecx = c.ecx + 0x200u;  // 00577C58 add ecx, 0x200
    W32(c.esp + 0x10u, c.edx);  // 00577C5E mov [esp+0x10], edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 00577C62 mulss xmm0, [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00577C6B lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ebp = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00577C6F cvttss2si ebp, xmm0
    if (!EvenParity(ua & ub)) {  // 00577C73 jp 0x00577C77
        c.ebp = c.esi;  // 00577C75 mov ebp, esi
    }
    c.eax = R32(c.esp + 0x34u);  // 00577C77 mov eax, [esp+0x34]
    W32(c.esp + 0x10u, c.eax);  // 00577C7B mov [esp+0x10], eax
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 00577C7F cvtsi2ss xmm0, edi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 00577C83 mulss xmm0, [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00577C8C lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.edi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00577C90 cvttss2si edi, xmm0
    if (!EvenParity(ua & ub)) {  // 00577C94 jp 0x00577C98
        c.edi = c.esi;  // 00577C96 mov edi, esi
    }
    c.edx = R32(c.esp + 0x3Cu);  // 00577C98 mov edx, [esp+0x3C]
    W32(c.esp + 0x10u, c.edx);  // 00577C9C mov [esp+0x10], edx
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00577CA0 cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 00577CA4 mulss xmm0, [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00577CAD lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00577CB1 jnp 0x00577CB7
        c.esi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00577CB3 cvttss2si esi, xmm0
    }
    c.eax = R32(0x921E54u);  // 00577CB7 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 00577CBC mov ecx, [eax+0xA20]
    Push(c, c.ecx);  // 00577CC2 push ecx
    c.edx = c.esp + 0xC8u;  // 00577CC3 lea edx, [esp+0xC8]
    Push(c, c.edx);  // 00577CCA push edx
    CallAt(c, R32(0x922B20u), 0x00577CD1);  // 00577CCB call [0x00922B20]
    c.ecx = R32(c.eax);  // 00577CD1 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00577CD3 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00577CD6 mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.ecx);  // 00577CD9 mov [esp+0x48], ecx
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 00577CDD movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ECC8u));  // 00577CE3 addss xmm0, [0x0083ECC8]
    W32(c.esp + 0x4Cu, c.edx);  // 00577CEB mov [esp+0x4C], edx
    c.edx = R32(0x921E54u);  // 00577CEF mov edx, [0x00921E54]
    W32(c.esp + 0x50u, c.eax);  // 00577CF5 mov [esp+0x50], eax
    c.eax = R32(c.edx + 0xA20u);  // 00577CF9 mov eax, [edx+0xA20]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00577CFF cvttss2si ecx, xmm0
    c.ebp = c.ebp + c.ecx;  // 00577D03 add ebp, ecx
    Push(c, c.eax);  // 00577D05 push eax
    c.ecx = c.esp + 0xB8u;  // 00577D06 lea ecx, [esp+0xB8]
    Push(c, c.ecx);  // 00577D0D push ecx
    CallAt(c, R32(0x922B20u), 0x00577D14);  // 00577D0E call [0x00922B20]
    c.edx = R32(c.eax);  // 00577D14 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00577D16 mov ecx, [eax+0x04]
    W32(c.esp + 0x68u, c.edx);  // 00577D19 mov [esp+0x68], edx
    c.edx = R32(c.eax + 0x8u);  // 00577D1D mov edx, [eax+0x08]
    W32(c.esp + 0x6Cu, c.ecx);  // 00577D20 mov [esp+0x6C], ecx
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x6Cu)));  // 00577D24 cvttss2si eax, [esp+0x6C]
    c.edi = c.edi + c.eax;  // 00577D2A add edi, eax
    c.eax = R32(0x921E54u);  // 00577D2C mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 00577D31 mov ecx, [eax+0xA20]
    W32(c.esp + 0x70u, c.edx);  // 00577D37 mov [esp+0x70], edx
    Push(c, c.ecx);  // 00577D3B push ecx
    c.edx = c.esp + 0xA8u;  // 00577D3C lea edx, [esp+0xA8]
    Push(c, c.edx);  // 00577D43 push edx
    CallAt(c, R32(0x922B20u), 0x00577D4A);  // 00577D44 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00577D4A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00577D4C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00577D4F mov eax, [eax+0x08]
    W32(c.esp + 0x90u, c.eax);  // 00577D52 mov [esp+0x90], eax
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x90u)));  // 00577D59 cvttss2si eax, [esp+0x90]
    c.esp = c.esp + 0x18u;  // 00577D62 add esp, 0x18
    c.esi = c.esi + c.eax;  // 00577D65 add esi, eax
    W32(c.esp + 0x70u, c.ecx);  // 00577D67 mov [esp+0x70], ecx
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 00577D6B cvtsi2ss xmm0, esi
    c.xmm[1].f[0] = float(int32_t(c.edi));  // 00577D6F cvtsi2ss xmm1, edi
    c.xmm[2].f[0] = float(int32_t(c.ebp));  // 00577D73 cvtsi2ss xmm2, ebp
    Push(c, 0x83AB88u);  // 00577D77 push 0x83AB88
    c.ecx = c.esp + 0x3Cu;  // 00577D7C lea ecx, [esp+0x3C]
    W32(c.esp + 0x78u, c.edx);  // 00577D80 mov [esp+0x78], edx
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 00577D84 movss [esp+0x50], xmm2
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 00577D8A movss [esp+0x54], xmm1
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00577D90 movss [esp+0x58], xmm0
    CallAt(c, 0x0011EB50, 0x00577D9B);  // 00577D96 call 0x0011EB50
    Push(c, 0x0u);  // 00577D9B push 0x00
    c.ecx = c.esp + 0x50u;  // 00577D9D lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00577DA1 push ecx
    Push(c, c.eax);  // 00577DA2 push eax
    W32(c.esp + 0xF0u, 0x0u);  // 00577DA3 mov dword ptr [esp+0xF0], 0x00
    CallAt(c, R32(0x9222F0u), 0x00577DB4);  // 00577DAE call [0x009222F0]
    c.ebx = c.eax;  // 00577DB4 mov ebx, eax
    c.edi = c.edi | 0xFFFFFFFFu;  // 00577DB6 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 00577DB9 add esp, 0x0C
    c.ecx = c.esp + 0x38u;  // 00577DBC lea ecx, [esp+0x38]
    W32(c.esp + 0x10u, c.ebx);  // 00577DC0 mov [esp+0x10], ebx
    W32(c.esp + 0xE4u, c.edi);  // 00577DC4 mov [esp+0xE4], edi
    CallAt(c, 0x0011D640, 0x00577DD0);  // 00577DCB call 0x0011D640
    c.esi = R32(0x921E54u);  // 00577DD0 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x8F4u);  // 00577DD6 mov eax, [esi+0x8F4]
    c.esi = c.esi + 0x8ECu;  // 00577DDC add esi, 0x8EC
    if (int32_t(c.eax) == 0) {  // 00577DE4 jnbe 0x00577DF1
        Push(c, 0x4u);  // 00577DE6 push 0x04
        Push(c, 0x1u);  // 00577DE8 push 0x01
        c.ecx = c.esi;  // 00577DEA mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00577DF1);  // 00577DEC call 0x0045CAD0
    }
    c.edx = R32(0x921E68u);  // 00577DF1 mov edx, [0x00921E68]
    c.esi = R32(c.esi);  // 00577DF7 mov esi, [esi]
    c.xmm[0].f[0] = float(int32_t(R32(c.esi)));  // 00577DF9 cvtsi2ss xmm0, [esi]
    Push(c, c.edx);  // 00577DFD push edx
    c.eax = c.esp + 0xA4u;  // 00577DFE lea eax, [esp+0xA4]
    Push(c, c.eax);  // 00577E05 push eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00577E06 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922B20u), 0x00577E12);  // 00577E0C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00577E12 mov ecx, [eax]
    c.esi = R32(0x921E54u);  // 00577E14 mov esi, [0x00921E54]
    W32(c.esp + 0x6Cu, c.ecx);  // 00577E1A mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00577E1E mov edx, [eax+0x04]
    W32(c.esp + 0x70u, c.edx);  // 00577E21 mov [esp+0x70], edx
    c.eax = R32(c.eax + 0x8u);  // 00577E25 mov eax, [eax+0x08]
    c.esi = c.esi + 0xAF8u;  // 00577E28 add esi, 0xAF8
    W32(c.esp + 0x74u, c.eax);  // 00577E2E mov [esp+0x74], eax
    c.eax = R32(c.esi + 0x8u);  // 00577E32 mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 00577E35 add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 00577E3A jnbe 0x00577E47
        Push(c, 0x4u);  // 00577E3C push 0x04
        Push(c, 0x1u);  // 00577E3E push 0x01
        c.ecx = c.esi;  // 00577E40 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00577E47);  // 00577E42 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00577E47 mov esi, [esi]
    c.ecx = R32(c.esi);  // 00577E49 mov ecx, [esi]
    Push(c, c.ecx);  // 00577E4B push ecx
    c.edx = c.esp + 0xBCu;  // 00577E4C lea edx, [esp+0xBC]
    Push(c, c.edx);  // 00577E53 push edx
    CallAt(c, R32(0x922B20u), 0x00577E5A);  // 00577E54 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00577E5A mov ecx, [eax]
    W32(c.esp + 0x84u, c.ecx);  // 00577E5C mov [esp+0x84], ecx
    c.edx = R32(c.eax + 0x4u);  // 00577E63 mov edx, [eax+0x04]
    W32(c.esp + 0x88u, c.edx);  // 00577E66 mov [esp+0x88], edx
    c.eax = R32(c.eax + 0x8u);  // 00577E6D mov eax, [eax+0x08]
    c.ecx = c.esp + 0x6Cu;  // 00577E70 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 00577E74 push ecx
    c.edx = c.esp + 0x88u;  // 00577E75 lea edx, [esp+0x88]
    Push(c, c.edx);  // 00577E7C push edx
    W32(c.esp + 0x94u, c.eax);  // 00577E7D mov [esp+0x94], eax
    CallAt(c, R32(0x922268u), 0x00577E8A);  // 00577E84 call [0x00922268]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00577E8A fdiv [esp+0x40]
    c.xmm[1] = X86Xmm{};  // 00577E8E xorps xmm1, xmm1
    c.esp = c.esp + 0x10u;  // 00577E91 add esp, 0x10
    FstpF(c, c.esp + 0x14u);  // 00577E94 fstp [esp+0x14]
    c.eax = R32(c.esp + 0x14u);  // 00577E98 mov eax, [esp+0x14]
    W32(c.esp + 0x18u, c.eax);  // 00577E9C mov [esp+0x18], eax
    if (c.xmm[1].f[0] > F(c.esp + 0x18u)) {  // 00577EA5 jbe 0x00577EAE
        c.eax = 0x1u;  // 00577EA7 mov eax, 0x01
        goto loc_00577EB0;  // 00577EAC jmp 0x00577EB0
    }
    c.eax = 0u;  // 00577EAE xor eax, eax
loc_00577EB0:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00577EB0 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00577EB7 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00577EBB jnp 0x00577EC8
        c.xmm[0] = c.xmm[1];  // 00577EBD movaps xmm0, xmm1
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00577EC0 movss [esp+0x14], xmm0
        goto loc_00577ECE;  // 00577EC6 jmp 0x00577ECE
    }
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00577EC8 movss xmm0, dword ptr [esp+0x14]
loc_00577ECE:
    c.ecx = R32(c.esp + 0x14u);  // 00577ECE mov ecx, [esp+0x14]
    LoadSS(c, 3, R32(0x83EC9Cu));  // 00577ED2 movss xmm3, dword ptr [0x0083EC9C]
    W32(c.esp + 0x18u, c.ecx);  // 00577EDA mov [esp+0x18], ecx
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 00577EDE movss xmm2, dword ptr [esp+0x18]
    if (c.xmm[2].f[0] > c.xmm[3].f[0]) {  // 00577EE7 jbe 0x00577EF0
        c.eax = 0x1u;  // 00577EE9 mov eax, 0x01
        goto loc_00577EF2;  // 00577EEE jmp 0x00577EF2
    }
    c.eax = 0u;  // 00577EF0 xor eax, eax
loc_00577EF2:
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 00577EF2 cvtsi2ss xmm2, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 00577EF9 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00577EFD jnp 0x00577F02
        c.xmm[0] = c.xmm[3];  // 00577EFF movaps xmm0, xmm3
    }
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED2Cu));  // 00577F02 mulss xmm0, [0x0083ED2C]
    Push(c, 0x3DCCCCCDu);  // 00577F0A push 0x3DCCCCCD
    Push(c, 0xBDCCCCCDu);  // 00577F0F push 0xBDCCCCCD
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00577F14 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922238u), 0x00577F20);  // 00577F1A call [0x00922238]
    c.edx = R32(c.esp + 0x1Cu);  // 00577F20 mov edx, [esp+0x1C]
    LoadSS(c, 1, R32(0x83EBF8u));  // 00577F24 movss xmm1, dword ptr [0x0083EBF8]
    FstpF(c, c.esp + 0x24u);  // 00577F2C fstp [esp+0x24]
    W32(c.esp + 0x20u, c.edx);  // 00577F30 mov [esp+0x20], edx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00577F34 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 00577F3A addss xmm0, [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ED2Cu));  // 00577F40 addss xmm0, [0x0083ED2C]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00577F48 movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 00577F4E mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 00577F52 add esp, 0x08
    W32(c.esp + 0x1Cu, c.eax);  // 00577F55 mov [esp+0x1C], eax
    if (c.xmm[1].f[0] > F(c.esp + 0x1Cu)) {  // 00577F5E jbe 0x00577F67
        c.eax = 0x1u;  // 00577F60 mov eax, 0x01
        goto loc_00577F69;  // 00577F65 jmp 0x00577F69
    }
    c.eax = 0u;  // 00577F67 xor eax, eax
loc_00577F69:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00577F69 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00577F74 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00577F78 jnp 0x00577F80
        W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 00577F7A movss [esp+0x20], xmm1
    }
    c.ecx = R32(c.esp + 0x20u);  // 00577F80 mov ecx, [esp+0x20]
    Push(c, c.ecx);  // 00577F84 push ecx
    CallAt(c, 0x0011E4F0, 0x00577F8A);  // 00577F85 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00577F8A add esp, 0x04
    Push(c, 0x805B6Cu);  // 00577F8D push 0x805B6C
    c.ecx = c.esp + 0x28u;  // 00577F92 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00577F9B);  // 00577F96 call 0x0011EB50
    Push(c, 0x0u);  // 00577F9B push 0x00
    Push(c, 0x0u);  // 00577F9D push 0x00
    Push(c, 0x0u);  // 00577F9F push 0x00
    c.edx = c.esp + 0x30u;  // 00577FA1 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00577FA5 push edx
    Push(c, c.ebx);  // 00577FA6 push ebx
    W32(c.esp + 0xF8u, 0x1u);  // 00577FA7 mov dword ptr [esp+0xF8], 0x01
    CallAt(c, R32(0x9221DCu), 0x00577FB8);  // 00577FB2 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00577FB8 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 00577FBB lea ecx, [esp+0x24]
    W32(c.esp + 0xE4u, c.edi);  // 00577FBF mov [esp+0xE4], edi
    CallAt(c, 0x0011D640, 0x00577FCB);  // 00577FC6 call 0x0011D640
    Push(c, 0x4u);  // 00577FCB push 0x04
    CallAt(c, R32(0x92222Cu), 0x00577FD3);  // 00577FCD call [0x0092222C]
    c.esi = c.eax;  // 00577FD3 mov esi, eax
    c.eax = R32(0x921E54u);  // 00577FD5 mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 00577FDA add esp, 0x04
    c.esi = c.esi + 0x2u;  // 00577FDD add esi, 0x02
    if (c.eax != 0) {  // 00577FE2 jz 0x00577FE9
        c.edi = c.eax + 0x4u;  // 00577FE4 lea edi, [eax+0x04]
        goto loc_00577FEB;  // 00577FE7 jmp 0x00577FEB
    }
    c.edi = 0u;  // 00577FE9 xor edi, edi
loc_00577FEB:
    c.eax = c.esp + 0xD0u;  // 00577FEB lea eax, [esp+0xD0]
    Push(c, c.ebx);  // 00577FF2 push ebx
    Push(c, c.eax);  // 00577FF3 push eax
    CallAt(c, R32(0x922B20u), 0x00577FFA);  // 00577FF4 call [0x00922B20]
    c.ecx = R32(c.eax + 0x8u);  // 00577FFA mov ecx, [eax+0x08]
    c.ebp = R32(c.eax);  // 00577FFD mov ebp, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 00577FFF mov ebx, [eax+0x04]
    c.edi = R32(c.edi);  // 00578002 mov edi, [edi]
    Push(c, 0x1Cu);  // 00578004 push 0x1C
    W32(c.esp + 0x9Cu, c.ecx);  // 00578006 mov [esp+0x9C], ecx
    CallAt(c, R32(0x922928u), 0x00578013);  // 0057800D call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00578013 add esp, 0x0C
    if (c.eax != 0) {  // 00578018 jz 0x00578041
        c.ecx = R32(c.esp + 0x90u);  // 0057801A mov ecx, [esp+0x90]
        c.edx = c.eax + 0x10u;  // 00578021 lea edx, [eax+0x10]
        W32(c.eax, 0x80543Cu);  // 00578024 mov dword ptr [eax], 0x80543C
        W32(c.eax + 0x4u, 0x569080u);  // 0057802A mov dword ptr [eax+0x04], 0x569080
        W32(c.eax + 0x8u, c.edi);  // 00578031 mov [eax+0x08], edi
        W32(c.edx, c.ebp);  // 00578034 mov [edx], ebp
        W32(c.edx + 0x4u, c.ebx);  // 00578036 mov [edx+0x04], ebx
        W32(c.eax + 0xCu, c.esi);  // 00578039 mov [eax+0x0C], esi
        W32(c.edx + 0x8u, c.ecx);  // 0057803C mov [edx+0x08], ecx
        goto loc_00578043;  // 0057803F jmp 0x00578043
    }
    c.eax = 0u;  // 00578041 xor eax, eax
loc_00578043:
    Push(c, 0x0u);  // 00578043 push 0x00
    Push(c, c.eax);  // 00578045 push eax
    Push(c, c.edi);  // 00578046 push edi
    Push(c, 0x0u);  // 00578047 push 0x00
    Push(c, 0x0u);  // 00578049 push 0x00
    Push(c, 0x0u);  // 0057804B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00578053);  // 0057804D call [0x0092216C]
    Push(c, 0xCu);  // 00578053 push 0x0C
    CallAt(c, R32(0x922928u), 0x0057805B);  // 00578055 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0057805B add esp, 0x1C
    if (c.eax != 0) {  // 00578060 jz 0x00578078
        c.edx = R32(c.esp + 0x10u);  // 00578062 mov edx, [esp+0x10]
        W32(c.eax, 0x7F5BA0u);  // 00578066 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x569060u);  // 0057806C mov dword ptr [eax+0x04], 0x569060
        W32(c.eax + 0x8u, c.edx);  // 00578073 mov [eax+0x08], edx
        goto loc_0057807A;  // 00578076 jmp 0x0057807A
    }
    c.eax = 0u;  // 00578078 xor eax, eax
loc_0057807A:
    Push(c, 0x0u);  // 0057807A push 0x00
    Push(c, c.eax);  // 0057807C push eax
    c.eax = R32(c.esp + 0x18u);  // 0057807D mov eax, [esp+0x18]
    Push(c, c.eax);  // 00578081 push eax
    Push(c, 0x0u);  // 00578082 push 0x00
    Push(c, 0x0u);  // 00578084 push 0x00
    Push(c, 0x0u);  // 00578086 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0057808E);  // 00578088 call [0x0092216C]
    c.eax = R32(c.esp + 0x40u);  // 0057808E mov eax, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 00578092 add esp, 0x18
    c.eax = c.eax - 1u;  // 00578095 dec eax
    ua = c.eax;
    W32(c.esp + 0x28u, c.eax);  // 00578096 mov [esp+0x28], eax
    if (ua != 0) goto loc_00577BD0;  // 0057809A jnz 0x00577BD0
loc_005780A0:
    Push(c, 0x404CCCCDu);  // 005780A0 push 0x404CCCCD
    CallAt(c, R32(0x922230u), 0x005780AB);  // 005780A5 call [0x00922230]
    FstpF(c, c.esp);  // 005780AB fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005780B3);  // 005780AE call 0x0011E4F0
    c.ecx = R32(0x921E54u);  // 005780B3 mov ecx, [0x00921E54]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xC90u)));  // 005780B9 mov al, byte ptr [ecx+0xC90]
    c.esp = c.esp + 0x4u;  // 005780BF add esp, 0x04
    if ((c.eax & 0xFF) != 0) goto loc_00577BB0;  // 005780C4 jnz 0x00577BB0
loc_005780CA:
    c.ecx = R32(c.esp + 0xDCu);  // 005780CA mov ecx, [esp+0xDC]
    c.edi = Pop(c);  // 005780D1 pop edi
    c.esi = Pop(c);  // 005780D2 pop esi
    c.ebp = Pop(c);  // 005780D3 pop ebp
    W32(c.fs_base, c.ecx);  // 005780D4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005780DB pop ebx
    c.esp = c.esp + 0xD8u;  // 005780DC add esp, 0xD8
    return Ret(c);  // 005780E2 ret
}

// BroLvl_libeator_EndOn_GetAngles (00578600): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetAngles, the script interface's Scr_RandomFloat (4 times), BroLvl_liberator_SetBombPitch, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_RotateTo, Scr_WaitTill, BroLvl_liberator_SetBombPitch, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_RotateTo, Scr_WaitTill, BroLvl_liberator_SetBombPitch, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_RotateTo, Scr_WaitTill, BroLvl_liberator_SetBombPitch, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set
void BroLvl_libeator_EndOn_GetAngles(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0xB0u;  // 00578600 sub esp, 0xB0
    Push(c, c.ebx);  // 00578606 push ebx
    Push(c, c.ebp);  // 00578607 push ebp
    Push(c, c.esi);  // 00578608 push esi
    c.esi = R32(c.esp + 0xC0u);  // 00578609 mov esi, [esp+0xC0]
    Push(c, c.edi);  // 00578610 push edi
    Push(c, 0xE6F61FF2u);  // 00578611 push 0xE6F61FF2
    Push(c, c.esi);  // 00578616 push esi
    CallAt(c, R32(0x922188u), 0x0057861D);  // 00578617 call [0x00922188]
    c.eax = c.esp + 0x98u;  // 0057861D lea eax, [esp+0x98]
    Push(c, c.esi);  // 00578624 push esi
    Push(c, c.eax);  // 00578625 push eax
    CallAt(c, R32(0x922BA0u), 0x0057862C);  // 00578626 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0057862C mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0057862E mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00578631 mov eax, [eax+0x08]
    c.esp = c.esp + 0x10u;  // 00578634 add esp, 0x10
    W32(c.esp + 0x24u, c.ecx);  // 00578637 mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.edx);  // 0057863B mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 0057863F mov [esp+0x2C], eax
loc_00578643:
    Push(c, 0x41F00000u);  // 00578643 push 0x41F00000
    CallAt(c, R32(0x922230u), 0x0057864E);  // 00578648 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB5Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0057864E fadd [0x0083EB5C]
    Push(c, 0x40400000u);  // 00578654 push 0x40400000
    FstpF(c, c.esp + 0x20u);  // 00578659 fstp [esp+0x20]
    CallAt(c, R32(0x922230u), 0x00578663);  // 0057865D call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00578663 fadd [0x0083EC9C]
    Push(c, 0x3E800000u);  // 00578669 push 0x3E800000
    FstpF(c, c.esp + 0x20u);  // 0057866E fstp [esp+0x20]
    CallAt(c, R32(0x922230u), 0x00578678);  // 00578672 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00578678 fadd [0x0083EC24]
    Push(c, 0x3F800000u);  // 0057867E push 0x3F800000
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 00578683 fst [esp+0x2C]
    { uint32_t ea = (uint32_t)(0x83ED74u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00578687 fmul [0x0083ED74]
    FstpF(c, c.esp + 0x30u);  // 0057868D fstp [esp+0x30]
    CallAt(c, R32(0x922230u), 0x00578697);  // 00578691 call [0x00922230]
    c.edi = R32(c.esp + 0x2Cu);  // 00578697 mov edi, [esp+0x2C]
    x87_push(c, double(F(0x83EB24u)));  // 0057869B fld [0x0083EB24]
    c.esp = c.esp + 0x10u;  // 005786A1 add esp, 0x10
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 005786A4 fxch st1
    Push(c, c.edi);  // 005786A6 push edi
    Push(c, c.ecx);  // 005786A7 push ecx
    c.eax = c.esp;  // 005786A8 mov eax, esp
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005786AA fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005786AC fstp st0
    W32(c.eax, c.esi);  // 005786AE mov [eax], esi
    if (!(da >= db)) goto loc_00578932;  // 005786B0 jb 0x00578932
    CallAt(c, 0x0056DD30, 0x005786BB);  // 005786B6 call 0x0056DD30
    c.ebx = R32(c.esp + 0x28u);  // 005786BB mov ebx, [esp+0x28]
    LoadSS(c, 0, R32(0x83EBA8u));  // 005786BF movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = R32(c.esp + 0x20u);  // 005786C7 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x1Cu);  // 005786CB mov edx, [esp+0x1C]
    W32(c.esp + 0x18u, c.ebx);  // 005786CF mov [esp+0x18], ebx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 005786D3 movss xmm1, dword ptr [esp+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 005786D9 mulss xmm1, xmm0
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 005786DD movss [esp+0x90], xmm1
    W32(c.esp + 0x18u, c.ebx);  // 005786E6 mov [esp+0x18], ebx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 005786EA movss xmm1, dword ptr [esp+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 005786F0 mulss xmm1, xmm0
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 005786F4 movss [esp+0x48], xmm1
    W32(c.esp + 0x18u, c.edi);  // 005786FA mov [esp+0x18], edi
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 005786FE movss xmm1, dword ptr [esp+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00578704 mulss xmm1, xmm0
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 00578708 movss [esp+0x78], xmm1
    LoadSS(c, 1, R32(0x83EC5Cu));  // 0057870E movss xmm1, dword ptr [0x0083EC5C]
    W32(c.esp + 0x18u, c.ecx);  // 00578716 mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0057871A movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00578720 mulss xmm0, xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00578724 movss [esp+0x40], xmm0
    W32(c.esp + 0x18u, c.edx);  // 0057872A mov [esp+0x18], edx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0057872E movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00578734 mulss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00578738 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057873E addss xmm1, xmm0
    Push(c, c.esi);  // 00578742 push esi
    W32(c.esp + 0x88u, c.xmm[1].u[0]);  // 00578743 movss [esp+0x88], xmm1
    CallAt(c, 0x0011DB20, 0x00578751);  // 0057874C call 0x0011DB20
    c.ebp = c.eax;  // 00578751 mov ebp, eax
    c.esp = c.esp + 0xCu;  // 00578753 add esp, 0x0C
    if (c.ebp == 0) {  // 00578758 jnz 0x0057875F
        c.ebp = 0x922E94u;  // 0057875A mov ebp, 0x922E94
    }
    Push(c, 0x83353D6Bu);  // 0057875F push 0x83353D6B
    c.ecx = c.ebp;  // 00578764 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0057876B);  // 00578766 call 0x0011DB70
    if (c.eax == 0) {  // 0057876D jnz 0x00578794
        LoadSS(c, 0, R32(0x922EACu));  // 0057876F movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 00578777 movss [esp+0x84], xmm0
        c.eax = R32(c.esp + 0x84u);  // 00578780 mov eax, [esp+0x84]
        Push(c, c.eax);  // 00578787 push eax
        Push(c, 0x83353D6Bu);  // 00578788 push 0x83353D6B
        c.ecx = c.ebp;  // 0057878D mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00578794);  // 0057878F call 0x0011EA10
    }
    LoadSS(c, 0, R32(c.eax));  // 00578794 movss xmm0, dword ptr [eax]
    c.ecx = R32(c.esp + 0x88u);  // 00578798 mov ecx, [esp+0x88]
    c.edx = R32(c.esp + 0x40u);  // 0057879F mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x70u);  // 005787A3 mov eax, [esp+0x70]
    Push(c, c.ecx);  // 005787A7 push ecx
    Push(c, c.edx);  // 005787A8 push edx
    Push(c, c.eax);  // 005787A9 push eax
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 005787AA movss [esp+0xA8], xmm0
    LoadSS(c, 0, R32(c.esp + 0x88u));  // 005787B3 movss xmm0, dword ptr [esp+0x88]
    c.ecx = c.esp + 0xA8u;  // 005787BC lea ecx, [esp+0xA8]
    Push(c, c.ecx);  // 005787C3 push ecx
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 005787C4 movss [esp+0xB0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 005787CD movss xmm0, dword ptr [esp+0x48]
    Push(c, c.esi);  // 005787D3 push esi
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 005787D4 movss [esp+0xB8], xmm0
    CallAt(c, R32(0x9227A8u), 0x005787E3);  // 005787DD call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 005787E3 add esp, 0x14
    c.eax = 0xAE6D9D1Du;  // 005787E6 mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 005787EB push eax
    Push(c, c.ecx);  // 005787EC push ecx
    c.eax = c.esp;  // 005787ED mov eax, esp
    W32(c.eax, c.esi);  // 005787EF mov [eax], esi
    CallAt(c, 0x0011E570, 0x005787F6);  // 005787F1 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005787F6 add esp, 0x08
    Push(c, c.edi);  // 005787F9 push edi
    Push(c, c.ecx);  // 005787FA push ecx
    c.eax = c.esp;  // 005787FB mov eax, esp
    W32(c.eax, c.esi);  // 005787FD mov [eax], esi
    CallAt(c, 0x0056DD30, 0x00578804);  // 005787FF call 0x0056DD30
    LoadSS(c, 1, R32(0x83EBA8u));  // 00578804 movss xmm1, dword ptr [0x0083EBA8]
    c.edx = R32(c.esp + 0x20u);  // 0057880C mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 00578810 mov eax, [esp+0x1C]
    W32(c.esp + 0x18u, c.ebx);  // 00578814 mov [esp+0x18], ebx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00578818 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0057881E mulss xmm0, xmm1
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 00578822 movss [esp+0x80], xmm0
    W32(c.esp + 0x18u, c.ebx);  // 0057882B mov [esp+0x18], ebx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0057882F movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00578835 mulss xmm0, xmm1
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00578839 movss [esp+0x60], xmm0
    W32(c.esp + 0x18u, c.edi);  // 0057883F mov [esp+0x18], edi
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00578843 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00578849 mulss xmm0, xmm1
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0057884D movss [esp+0x38], xmm0
    W32(c.esp + 0x18u, c.edx);  // 00578853 mov [esp+0x18], edx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00578857 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0057885D mulss xmm0, xmm1
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00578861 movss [esp+0x58], xmm0
    W32(c.esp + 0x18u, c.eax);  // 00578867 mov [esp+0x18], eax
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0057886B movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00578871 mulss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00578875 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057887B addss xmm1, xmm0
    Push(c, c.esi);  // 0057887F push esi
    W32(c.esp + 0x98u, c.xmm[1].u[0]);  // 00578880 movss [esp+0x98], xmm1
    CallAt(c, 0x0011DB20, 0x0057888E);  // 00578889 call 0x0011DB20
    c.edi = c.eax;  // 0057888E mov edi, eax
    c.esp = c.esp + 0xCu;  // 00578890 add esp, 0x0C
    if (c.edi == 0) {  // 00578895 jnz 0x0057889C
        c.edi = 0x922E94u;  // 00578897 mov edi, 0x922E94
    }
    Push(c, 0x83353D6Bu);  // 0057889C push 0x83353D6B
    c.ecx = c.edi;  // 005788A1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005788A8);  // 005788A3 call 0x0011DB70
    if (c.eax == 0) {  // 005788AA jnz 0x005788CB
        LoadSS(c, 0, R32(0x922EACu));  // 005788AC movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005788B4 movss [esp+0x48], xmm0
        c.ecx = R32(c.esp + 0x48u);  // 005788BA mov ecx, [esp+0x48]
        Push(c, c.ecx);  // 005788BE push ecx
        Push(c, 0x83353D6Bu);  // 005788BF push 0x83353D6B
        c.ecx = c.edi;  // 005788C4 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005788CB);  // 005788C6 call 0x0011EA10
    }
    LoadSS(c, 0, R32(c.eax));  // 005788CB movss xmm0, dword ptr [eax]
    c.edx = R32(c.esp + 0x78u);  // 005788CF mov edx, [esp+0x78]
    c.eax = R32(c.esp + 0x58u);  // 005788D3 mov eax, [esp+0x58]
    c.ecx = R32(c.esp + 0x30u);  // 005788D7 mov ecx, [esp+0x30]
    Push(c, c.edx);  // 005788DB push edx
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 005788DC movss [esp+0xB8], xmm0
    LoadSS(c, 0, R32(c.esp + 0x90u));  // 005788E5 movss xmm0, dword ptr [esp+0x90]
    Push(c, c.eax);  // 005788EE push eax
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 005788EF movss [esp+0xC0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 005788F8 movss xmm0, dword ptr [esp+0x58]
    Push(c, c.ecx);  // 005788FE push ecx
    c.edx = c.esp + 0xC0u;  // 005788FF lea edx, [esp+0xC0]
    W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 00578906 movss [esp+0xC8], xmm0
    Push(c, c.edx);  // 0057890F push edx
loc_00578910:
    Push(c, c.esi);  // 00578910 push esi
    CallAt(c, R32(0x9227A8u), 0x00578917);  // 00578911 call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 00578917 add esp, 0x14
    c.eax = 0xAE6D9D1Du;  // 0057891A mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 0057891F push eax
    Push(c, c.ecx);  // 00578920 push ecx
    c.eax = c.esp;  // 00578921 mov eax, esp
    W32(c.eax, c.esi);  // 00578923 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0057892A);  // 00578925 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0057892A add esp, 0x08
    goto loc_00578643;  // 0057892D jmp 0x00578643
loc_00578932:
    CallAt(c, 0x0056DD30, 0x00578937);  // 00578932 call 0x0056DD30
    LoadSS(c, 1, R32(0x83EBA8u));  // 00578937 movss xmm1, dword ptr [0x0083EBA8]
    c.ebx = R32(c.esp + 0x28u);  // 0057893F mov ebx, [esp+0x28]
    c.eax = R32(c.esp + 0x20u);  // 00578943 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x1Cu);  // 00578947 mov ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.ebx);  // 0057894B mov [esp+0x18], ebx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0057894F movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00578955 mulss xmm0, xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00578959 movss [esp+0x3C], xmm0
    W32(c.esp + 0x18u, c.ebx);  // 0057895F mov [esp+0x18], ebx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00578963 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00578969 mulss xmm0, xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0057896D movss [esp+0x44], xmm0
    W32(c.esp + 0x18u, c.edi);  // 00578973 mov [esp+0x18], edi
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00578977 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0057897D mulss xmm0, xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00578981 movss [esp+0x4C], xmm0
    W32(c.esp + 0x18u, c.eax);  // 00578987 mov [esp+0x18], eax
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0057898B movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00578991 mulss xmm0, xmm1
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00578995 movss [esp+0x70], xmm0
    W32(c.esp + 0x18u, c.ecx);  // 0057899B mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0057899F movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 005789A5 mulss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 005789A9 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 005789AF addss xmm1, xmm0
    Push(c, c.esi);  // 005789B3 push esi
    W32(c.esp + 0x8Cu, c.xmm[1].u[0]);  // 005789B4 movss [esp+0x8C], xmm1
    CallAt(c, 0x0011DB20, 0x005789C2);  // 005789BD call 0x0011DB20
    c.ebp = c.eax;  // 005789C2 mov ebp, eax
    c.esp = c.esp + 0xCu;  // 005789C4 add esp, 0x0C
    if (c.ebp == 0) {  // 005789C9 jnz 0x005789D0
        c.ebp = 0x922E94u;  // 005789CB mov ebp, 0x922E94
    }
    Push(c, 0x83353D6Bu);  // 005789D0 push 0x83353D6B
    c.ecx = c.ebp;  // 005789D5 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x005789DC);  // 005789D7 call 0x0011DB70
    if (c.eax == 0) {  // 005789DE jnz 0x005789FF
        LoadSS(c, 0, R32(0x922EACu));  // 005789E0 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005789E8 movss [esp+0x60], xmm0
        c.edx = R32(c.esp + 0x60u);  // 005789EE mov edx, [esp+0x60]
        Push(c, c.edx);  // 005789F2 push edx
        Push(c, 0x83353D6Bu);  // 005789F3 push 0x83353D6B
        c.ecx = c.ebp;  // 005789F8 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x005789FF);  // 005789FA call 0x0011EA10
    }
    LoadSS(c, 0, R32(c.eax));  // 005789FF movss xmm0, dword ptr [eax]
    c.eax = R32(c.esp + 0x34u);  // 00578A03 mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x3Cu);  // 00578A07 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x44u);  // 00578A0B mov edx, [esp+0x44]
    Push(c, c.eax);  // 00578A0F push eax
    Push(c, c.ecx);  // 00578A10 push ecx
    Push(c, c.edx);  // 00578A11 push edx
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 00578A12 movss [esp+0xB4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 00578A1B movss xmm0, dword ptr [esp+0x8C]
    c.eax = c.esp + 0xB4u;  // 00578A24 lea eax, [esp+0xB4]
    Push(c, c.eax);  // 00578A2B push eax
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 00578A2C movss [esp+0xBC], xmm0
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 00578A35 movss xmm0, dword ptr [esp+0x78]
    Push(c, c.esi);  // 00578A3B push esi
    W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 00578A3C movss [esp+0xC4], xmm0
    CallAt(c, R32(0x9227A8u), 0x00578A4B);  // 00578A45 call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 00578A4B add esp, 0x14
    c.eax = 0xAE6D9D1Du;  // 00578A4E mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 00578A53 push eax
    Push(c, c.ecx);  // 00578A54 push ecx
    c.eax = c.esp;  // 00578A55 mov eax, esp
    W32(c.eax, c.esi);  // 00578A57 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00578A5E);  // 00578A59 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00578A5E add esp, 0x08
    Push(c, c.edi);  // 00578A61 push edi
    Push(c, c.ecx);  // 00578A62 push ecx
    c.eax = c.esp;  // 00578A63 mov eax, esp
    W32(c.eax, c.esi);  // 00578A65 mov [eax], esi
    CallAt(c, 0x0056DD30, 0x00578A6C);  // 00578A67 call 0x0056DD30
    LoadSS(c, 0, R32(0x83EBA8u));  // 00578A6C movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = R32(c.esp + 0x20u);  // 00578A74 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x1Cu);  // 00578A78 mov edx, [esp+0x1C]
    W32(c.esp + 0x18u, c.ebx);  // 00578A7C mov [esp+0x18], ebx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00578A80 movss xmm1, dword ptr [esp+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00578A86 mulss xmm1, xmm0
    W32(c.esp + 0x6Cu, c.xmm[1].u[0]);  // 00578A8A movss [esp+0x6C], xmm1
    W32(c.esp + 0x18u, c.ebx);  // 00578A90 mov [esp+0x18], ebx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00578A94 movss xmm1, dword ptr [esp+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00578A9A mulss xmm1, xmm0
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 00578A9E movss [esp+0x74], xmm1
    W32(c.esp + 0x18u, c.edi);  // 00578AA4 mov [esp+0x18], edi
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00578AA8 movss xmm1, dword ptr [esp+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00578AAE mulss xmm1, xmm0
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 00578AB2 movss [esp+0x7C], xmm1
    LoadSS(c, 1, R32(0x83EC5Cu));  // 00578AB8 movss xmm1, dword ptr [0x0083EC5C]
    W32(c.esp + 0x18u, c.ecx);  // 00578AC0 mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00578AC4 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00578ACA mulss xmm0, xmm1
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00578ACE movss [esp+0x64], xmm0
    W32(c.esp + 0x18u, c.edx);  // 00578AD4 mov [esp+0x18], edx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00578AD8 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00578ADE mulss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00578AE2 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00578AE8 addss xmm1, xmm0
    Push(c, c.esi);  // 00578AEC push esi
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 00578AED movss [esp+0x60], xmm1
    CallAt(c, 0x0011DB20, 0x00578AF8);  // 00578AF3 call 0x0011DB20
    c.edi = c.eax;  // 00578AF8 mov edi, eax
    c.esp = c.esp + 0xCu;  // 00578AFA add esp, 0x0C
    if (c.edi == 0) {  // 00578AFF jnz 0x00578B06
        c.edi = 0x922E94u;  // 00578B01 mov edi, 0x922E94
    }
    Push(c, 0x83353D6Bu);  // 00578B06 push 0x83353D6B
    c.ecx = c.edi;  // 00578B0B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00578B12);  // 00578B0D call 0x0011DB70
    if (c.eax == 0) {  // 00578B14 jnz 0x00578B35
        LoadSS(c, 0, R32(0x922EACu));  // 00578B16 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00578B1E movss [esp+0x4C], xmm0
        c.eax = R32(c.esp + 0x4Cu);  // 00578B24 mov eax, [esp+0x4C]
        Push(c, c.eax);  // 00578B28 push eax
        Push(c, 0x83353D6Bu);  // 00578B29 push 0x83353D6B
        c.ecx = c.edi;  // 00578B2E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00578B35);  // 00578B30 call 0x0011EA10
    }
    LoadSS(c, 0, R32(c.eax));  // 00578B35 movss xmm0, dword ptr [eax]
    c.ecx = R32(c.esp + 0x64u);  // 00578B39 mov ecx, [esp+0x64]
    c.edx = R32(c.esp + 0x6Cu);  // 00578B3D mov edx, [esp+0x6C]
    c.eax = R32(c.esp + 0x74u);  // 00578B41 mov eax, [esp+0x74]
    Push(c, c.ecx);  // 00578B45 push ecx
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 00578B46 movss [esp+0x94], xmm0
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 00578B4F movss xmm0, dword ptr [esp+0x58]
    Push(c, c.edx);  // 00578B55 push edx
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 00578B56 movss [esp+0x9C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 00578B5F movss xmm0, dword ptr [esp+0x64]
    Push(c, c.eax);  // 00578B65 push eax
    c.ecx = c.esp + 0x9Cu;  // 00578B66 lea ecx, [esp+0x9C]
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 00578B6D movss [esp+0xA4], xmm0
    Push(c, c.ecx);  // 00578B76 push ecx
    goto loc_00578910;  // 00578B77 jmp 0x00578910
}

// BroLvl_libeator_EndOn_GetAngles_57A1C0 (0057A1C0): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetAngles, the script interface's Scr_RandomFloat (4 times), BroLvl_liberator_SetBombPitch_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_RotateTo, Scr_WaitTill, BroLvl_liberator_SetBombPitch_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_RotateTo, Scr_WaitTill, BroLvl_liberator_SetBombPitch_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_RotateTo, Scr_WaitTill, BroLvl_liberator_SetBombPitch_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set (the same code as BroLvl_libeator_EndOn_GetAngles, 0x00578600, of LIBEATOR)
void BroLvl_libeator_EndOn_GetAngles_57A1C0(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0xB0u;  // 0057A1C0 sub esp, 0xB0
    Push(c, c.ebx);  // 0057A1C6 push ebx
    Push(c, c.ebp);  // 0057A1C7 push ebp
    Push(c, c.esi);  // 0057A1C8 push esi
    c.esi = R32(c.esp + 0xC0u);  // 0057A1C9 mov esi, [esp+0xC0]
    Push(c, c.edi);  // 0057A1D0 push edi
    Push(c, 0xE6F61FF2u);  // 0057A1D1 push 0xE6F61FF2
    Push(c, c.esi);  // 0057A1D6 push esi
    CallAt(c, R32(0x922188u), 0x0057A1DD);  // 0057A1D7 call [0x00922188]
    c.eax = c.esp + 0x98u;  // 0057A1DD lea eax, [esp+0x98]
    Push(c, c.esi);  // 0057A1E4 push esi
    Push(c, c.eax);  // 0057A1E5 push eax
    CallAt(c, R32(0x922BA0u), 0x0057A1EC);  // 0057A1E6 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0057A1EC mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0057A1EE mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0057A1F1 mov eax, [eax+0x08]
    c.esp = c.esp + 0x10u;  // 0057A1F4 add esp, 0x10
    W32(c.esp + 0x24u, c.ecx);  // 0057A1F7 mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.edx);  // 0057A1FB mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 0057A1FF mov [esp+0x2C], eax
loc_0057A203:
    Push(c, 0x41F00000u);  // 0057A203 push 0x41F00000
    CallAt(c, R32(0x922230u), 0x0057A20E);  // 0057A208 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB5Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0057A20E fadd [0x0083EB5C]
    Push(c, 0x40400000u);  // 0057A214 push 0x40400000
    FstpF(c, c.esp + 0x20u);  // 0057A219 fstp [esp+0x20]
    CallAt(c, R32(0x922230u), 0x0057A223);  // 0057A21D call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0057A223 fadd [0x0083EC9C]
    Push(c, 0x3E800000u);  // 0057A229 push 0x3E800000
    FstpF(c, c.esp + 0x20u);  // 0057A22E fstp [esp+0x20]
    CallAt(c, R32(0x922230u), 0x0057A238);  // 0057A232 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0057A238 fadd [0x0083EC24]
    Push(c, 0x3F800000u);  // 0057A23E push 0x3F800000
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 0057A243 fst [esp+0x2C]
    { uint32_t ea = (uint32_t)(0x83ED74u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0057A247 fmul [0x0083ED74]
    FstpF(c, c.esp + 0x30u);  // 0057A24D fstp [esp+0x30]
    CallAt(c, R32(0x922230u), 0x0057A257);  // 0057A251 call [0x00922230]
    c.edi = R32(c.esp + 0x2Cu);  // 0057A257 mov edi, [esp+0x2C]
    x87_push(c, double(F(0x83EB24u)));  // 0057A25B fld [0x0083EB24]
    c.esp = c.esp + 0x10u;  // 0057A261 add esp, 0x10
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0057A264 fxch st1
    Push(c, c.edi);  // 0057A266 push edi
    Push(c, c.ecx);  // 0057A267 push ecx
    c.eax = c.esp;  // 0057A268 mov eax, esp
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0057A26A fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0057A26C fstp st0
    W32(c.eax, c.esi);  // 0057A26E mov [eax], esi
    if (!(da >= db)) goto loc_0057A4F2;  // 0057A270 jb 0x0057A4F2
    CallAt(c, 0x0056E770, 0x0057A27B);  // 0057A276 call 0x0056E770
    c.ebx = R32(c.esp + 0x28u);  // 0057A27B mov ebx, [esp+0x28]
    LoadSS(c, 0, R32(0x83EBA8u));  // 0057A27F movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = R32(c.esp + 0x20u);  // 0057A287 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x1Cu);  // 0057A28B mov edx, [esp+0x1C]
    W32(c.esp + 0x18u, c.ebx);  // 0057A28F mov [esp+0x18], ebx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0057A293 movss xmm1, dword ptr [esp+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057A299 mulss xmm1, xmm0
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 0057A29D movss [esp+0x90], xmm1
    W32(c.esp + 0x18u, c.ebx);  // 0057A2A6 mov [esp+0x18], ebx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0057A2AA movss xmm1, dword ptr [esp+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057A2B0 mulss xmm1, xmm0
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0057A2B4 movss [esp+0x48], xmm1
    W32(c.esp + 0x18u, c.edi);  // 0057A2BA mov [esp+0x18], edi
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0057A2BE movss xmm1, dword ptr [esp+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057A2C4 mulss xmm1, xmm0
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 0057A2C8 movss [esp+0x78], xmm1
    LoadSS(c, 1, R32(0x83EC5Cu));  // 0057A2CE movss xmm1, dword ptr [0x0083EC5C]
    W32(c.esp + 0x18u, c.ecx);  // 0057A2D6 mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0057A2DA movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0057A2E0 mulss xmm0, xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0057A2E4 movss [esp+0x40], xmm0
    W32(c.esp + 0x18u, c.edx);  // 0057A2EA mov [esp+0x18], edx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0057A2EE movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0057A2F4 mulss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 0057A2F8 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057A2FE addss xmm1, xmm0
    Push(c, c.esi);  // 0057A302 push esi
    W32(c.esp + 0x88u, c.xmm[1].u[0]);  // 0057A303 movss [esp+0x88], xmm1
    CallAt(c, 0x0011DB20, 0x0057A311);  // 0057A30C call 0x0011DB20
    c.ebp = c.eax;  // 0057A311 mov ebp, eax
    c.esp = c.esp + 0xCu;  // 0057A313 add esp, 0x0C
    if (c.ebp == 0) {  // 0057A318 jnz 0x0057A31F
        c.ebp = 0x922E94u;  // 0057A31A mov ebp, 0x922E94
    }
    Push(c, 0x83353D6Bu);  // 0057A31F push 0x83353D6B
    c.ecx = c.ebp;  // 0057A324 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0057A32B);  // 0057A326 call 0x0011DB70
    if (c.eax == 0) {  // 0057A32D jnz 0x0057A354
        LoadSS(c, 0, R32(0x922EACu));  // 0057A32F movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0057A337 movss [esp+0x84], xmm0
        c.eax = R32(c.esp + 0x84u);  // 0057A340 mov eax, [esp+0x84]
        Push(c, c.eax);  // 0057A347 push eax
        Push(c, 0x83353D6Bu);  // 0057A348 push 0x83353D6B
        c.ecx = c.ebp;  // 0057A34D mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0057A354);  // 0057A34F call 0x0011EA10
    }
    LoadSS(c, 0, R32(c.eax));  // 0057A354 movss xmm0, dword ptr [eax]
    c.ecx = R32(c.esp + 0x88u);  // 0057A358 mov ecx, [esp+0x88]
    c.edx = R32(c.esp + 0x40u);  // 0057A35F mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x70u);  // 0057A363 mov eax, [esp+0x70]
    Push(c, c.ecx);  // 0057A367 push ecx
    Push(c, c.edx);  // 0057A368 push edx
    Push(c, c.eax);  // 0057A369 push eax
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 0057A36A movss [esp+0xA8], xmm0
    LoadSS(c, 0, R32(c.esp + 0x88u));  // 0057A373 movss xmm0, dword ptr [esp+0x88]
    c.ecx = c.esp + 0xA8u;  // 0057A37C lea ecx, [esp+0xA8]
    Push(c, c.ecx);  // 0057A383 push ecx
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 0057A384 movss [esp+0xB0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0057A38D movss xmm0, dword ptr [esp+0x48]
    Push(c, c.esi);  // 0057A393 push esi
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 0057A394 movss [esp+0xB8], xmm0
    CallAt(c, R32(0x9227A8u), 0x0057A3A3);  // 0057A39D call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 0057A3A3 add esp, 0x14
    c.eax = 0xAE6D9D1Du;  // 0057A3A6 mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 0057A3AB push eax
    Push(c, c.ecx);  // 0057A3AC push ecx
    c.eax = c.esp;  // 0057A3AD mov eax, esp
    W32(c.eax, c.esi);  // 0057A3AF mov [eax], esi
    CallAt(c, 0x0011E570, 0x0057A3B6);  // 0057A3B1 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0057A3B6 add esp, 0x08
    Push(c, c.edi);  // 0057A3B9 push edi
    Push(c, c.ecx);  // 0057A3BA push ecx
    c.eax = c.esp;  // 0057A3BB mov eax, esp
    W32(c.eax, c.esi);  // 0057A3BD mov [eax], esi
    CallAt(c, 0x0056E770, 0x0057A3C4);  // 0057A3BF call 0x0056E770
    LoadSS(c, 1, R32(0x83EBA8u));  // 0057A3C4 movss xmm1, dword ptr [0x0083EBA8]
    c.edx = R32(c.esp + 0x20u);  // 0057A3CC mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x1Cu);  // 0057A3D0 mov eax, [esp+0x1C]
    W32(c.esp + 0x18u, c.ebx);  // 0057A3D4 mov [esp+0x18], ebx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0057A3D8 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0057A3DE mulss xmm0, xmm1
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0057A3E2 movss [esp+0x80], xmm0
    W32(c.esp + 0x18u, c.ebx);  // 0057A3EB mov [esp+0x18], ebx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0057A3EF movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0057A3F5 mulss xmm0, xmm1
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0057A3F9 movss [esp+0x60], xmm0
    W32(c.esp + 0x18u, c.edi);  // 0057A3FF mov [esp+0x18], edi
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0057A403 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0057A409 mulss xmm0, xmm1
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0057A40D movss [esp+0x38], xmm0
    W32(c.esp + 0x18u, c.edx);  // 0057A413 mov [esp+0x18], edx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0057A417 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0057A41D mulss xmm0, xmm1
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0057A421 movss [esp+0x58], xmm0
    W32(c.esp + 0x18u, c.eax);  // 0057A427 mov [esp+0x18], eax
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0057A42B movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0057A431 mulss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 0057A435 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057A43B addss xmm1, xmm0
    Push(c, c.esi);  // 0057A43F push esi
    W32(c.esp + 0x98u, c.xmm[1].u[0]);  // 0057A440 movss [esp+0x98], xmm1
    CallAt(c, 0x0011DB20, 0x0057A44E);  // 0057A449 call 0x0011DB20
    c.edi = c.eax;  // 0057A44E mov edi, eax
    c.esp = c.esp + 0xCu;  // 0057A450 add esp, 0x0C
    if (c.edi == 0) {  // 0057A455 jnz 0x0057A45C
        c.edi = 0x922E94u;  // 0057A457 mov edi, 0x922E94
    }
    Push(c, 0x83353D6Bu);  // 0057A45C push 0x83353D6B
    c.ecx = c.edi;  // 0057A461 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0057A468);  // 0057A463 call 0x0011DB70
    if (c.eax == 0) {  // 0057A46A jnz 0x0057A48B
        LoadSS(c, 0, R32(0x922EACu));  // 0057A46C movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0057A474 movss [esp+0x48], xmm0
        c.ecx = R32(c.esp + 0x48u);  // 0057A47A mov ecx, [esp+0x48]
        Push(c, c.ecx);  // 0057A47E push ecx
        Push(c, 0x83353D6Bu);  // 0057A47F push 0x83353D6B
        c.ecx = c.edi;  // 0057A484 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0057A48B);  // 0057A486 call 0x0011EA10
    }
    LoadSS(c, 0, R32(c.eax));  // 0057A48B movss xmm0, dword ptr [eax]
    c.edx = R32(c.esp + 0x78u);  // 0057A48F mov edx, [esp+0x78]
    c.eax = R32(c.esp + 0x58u);  // 0057A493 mov eax, [esp+0x58]
    c.ecx = R32(c.esp + 0x30u);  // 0057A497 mov ecx, [esp+0x30]
    Push(c, c.edx);  // 0057A49B push edx
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 0057A49C movss [esp+0xB8], xmm0
    LoadSS(c, 0, R32(c.esp + 0x90u));  // 0057A4A5 movss xmm0, dword ptr [esp+0x90]
    Push(c, c.eax);  // 0057A4AE push eax
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 0057A4AF movss [esp+0xC0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0057A4B8 movss xmm0, dword ptr [esp+0x58]
    Push(c, c.ecx);  // 0057A4BE push ecx
    c.edx = c.esp + 0xC0u;  // 0057A4BF lea edx, [esp+0xC0]
    W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 0057A4C6 movss [esp+0xC8], xmm0
    Push(c, c.edx);  // 0057A4CF push edx
loc_0057A4D0:
    Push(c, c.esi);  // 0057A4D0 push esi
    CallAt(c, R32(0x9227A8u), 0x0057A4D7);  // 0057A4D1 call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 0057A4D7 add esp, 0x14
    c.eax = 0xAE6D9D1Du;  // 0057A4DA mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 0057A4DF push eax
    Push(c, c.ecx);  // 0057A4E0 push ecx
    c.eax = c.esp;  // 0057A4E1 mov eax, esp
    W32(c.eax, c.esi);  // 0057A4E3 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0057A4EA);  // 0057A4E5 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0057A4EA add esp, 0x08
    goto loc_0057A203;  // 0057A4ED jmp 0x0057A203
loc_0057A4F2:
    CallAt(c, 0x0056E770, 0x0057A4F7);  // 0057A4F2 call 0x0056E770
    LoadSS(c, 1, R32(0x83EBA8u));  // 0057A4F7 movss xmm1, dword ptr [0x0083EBA8]
    c.ebx = R32(c.esp + 0x28u);  // 0057A4FF mov ebx, [esp+0x28]
    c.eax = R32(c.esp + 0x20u);  // 0057A503 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x1Cu);  // 0057A507 mov ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.ebx);  // 0057A50B mov [esp+0x18], ebx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0057A50F movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0057A515 mulss xmm0, xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0057A519 movss [esp+0x3C], xmm0
    W32(c.esp + 0x18u, c.ebx);  // 0057A51F mov [esp+0x18], ebx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0057A523 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0057A529 mulss xmm0, xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0057A52D movss [esp+0x44], xmm0
    W32(c.esp + 0x18u, c.edi);  // 0057A533 mov [esp+0x18], edi
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0057A537 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0057A53D mulss xmm0, xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0057A541 movss [esp+0x4C], xmm0
    W32(c.esp + 0x18u, c.eax);  // 0057A547 mov [esp+0x18], eax
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0057A54B movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0057A551 mulss xmm0, xmm1
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0057A555 movss [esp+0x70], xmm0
    W32(c.esp + 0x18u, c.ecx);  // 0057A55B mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0057A55F movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0057A565 mulss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 0057A569 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057A56F addss xmm1, xmm0
    Push(c, c.esi);  // 0057A573 push esi
    W32(c.esp + 0x8Cu, c.xmm[1].u[0]);  // 0057A574 movss [esp+0x8C], xmm1
    CallAt(c, 0x0011DB20, 0x0057A582);  // 0057A57D call 0x0011DB20
    c.ebp = c.eax;  // 0057A582 mov ebp, eax
    c.esp = c.esp + 0xCu;  // 0057A584 add esp, 0x0C
    if (c.ebp == 0) {  // 0057A589 jnz 0x0057A590
        c.ebp = 0x922E94u;  // 0057A58B mov ebp, 0x922E94
    }
    Push(c, 0x83353D6Bu);  // 0057A590 push 0x83353D6B
    c.ecx = c.ebp;  // 0057A595 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0057A59C);  // 0057A597 call 0x0011DB70
    if (c.eax == 0) {  // 0057A59E jnz 0x0057A5BF
        LoadSS(c, 0, R32(0x922EACu));  // 0057A5A0 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0057A5A8 movss [esp+0x60], xmm0
        c.edx = R32(c.esp + 0x60u);  // 0057A5AE mov edx, [esp+0x60]
        Push(c, c.edx);  // 0057A5B2 push edx
        Push(c, 0x83353D6Bu);  // 0057A5B3 push 0x83353D6B
        c.ecx = c.ebp;  // 0057A5B8 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0057A5BF);  // 0057A5BA call 0x0011EA10
    }
    LoadSS(c, 0, R32(c.eax));  // 0057A5BF movss xmm0, dword ptr [eax]
    c.eax = R32(c.esp + 0x34u);  // 0057A5C3 mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x3Cu);  // 0057A5C7 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x44u);  // 0057A5CB mov edx, [esp+0x44]
    Push(c, c.eax);  // 0057A5CF push eax
    Push(c, c.ecx);  // 0057A5D0 push ecx
    Push(c, c.edx);  // 0057A5D1 push edx
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 0057A5D2 movss [esp+0xB4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 0057A5DB movss xmm0, dword ptr [esp+0x8C]
    c.eax = c.esp + 0xB4u;  // 0057A5E4 lea eax, [esp+0xB4]
    Push(c, c.eax);  // 0057A5EB push eax
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 0057A5EC movss [esp+0xBC], xmm0
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 0057A5F5 movss xmm0, dword ptr [esp+0x78]
    Push(c, c.esi);  // 0057A5FB push esi
    W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 0057A5FC movss [esp+0xC4], xmm0
    CallAt(c, R32(0x9227A8u), 0x0057A60B);  // 0057A605 call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 0057A60B add esp, 0x14
    c.eax = 0xAE6D9D1Du;  // 0057A60E mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 0057A613 push eax
    Push(c, c.ecx);  // 0057A614 push ecx
    c.eax = c.esp;  // 0057A615 mov eax, esp
    W32(c.eax, c.esi);  // 0057A617 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0057A61E);  // 0057A619 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0057A61E add esp, 0x08
    Push(c, c.edi);  // 0057A621 push edi
    Push(c, c.ecx);  // 0057A622 push ecx
    c.eax = c.esp;  // 0057A623 mov eax, esp
    W32(c.eax, c.esi);  // 0057A625 mov [eax], esi
    CallAt(c, 0x0056E770, 0x0057A62C);  // 0057A627 call 0x0056E770
    LoadSS(c, 0, R32(0x83EBA8u));  // 0057A62C movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = R32(c.esp + 0x20u);  // 0057A634 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x1Cu);  // 0057A638 mov edx, [esp+0x1C]
    W32(c.esp + 0x18u, c.ebx);  // 0057A63C mov [esp+0x18], ebx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0057A640 movss xmm1, dword ptr [esp+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057A646 mulss xmm1, xmm0
    W32(c.esp + 0x6Cu, c.xmm[1].u[0]);  // 0057A64A movss [esp+0x6C], xmm1
    W32(c.esp + 0x18u, c.ebx);  // 0057A650 mov [esp+0x18], ebx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0057A654 movss xmm1, dword ptr [esp+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057A65A mulss xmm1, xmm0
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 0057A65E movss [esp+0x74], xmm1
    W32(c.esp + 0x18u, c.edi);  // 0057A664 mov [esp+0x18], edi
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0057A668 movss xmm1, dword ptr [esp+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057A66E mulss xmm1, xmm0
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 0057A672 movss [esp+0x7C], xmm1
    LoadSS(c, 1, R32(0x83EC5Cu));  // 0057A678 movss xmm1, dword ptr [0x0083EC5C]
    W32(c.esp + 0x18u, c.ecx);  // 0057A680 mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0057A684 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0057A68A mulss xmm0, xmm1
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0057A68E movss [esp+0x64], xmm0
    W32(c.esp + 0x18u, c.edx);  // 0057A694 mov [esp+0x18], edx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0057A698 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0057A69E mulss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 0057A6A2 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057A6A8 addss xmm1, xmm0
    Push(c, c.esi);  // 0057A6AC push esi
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 0057A6AD movss [esp+0x60], xmm1
    CallAt(c, 0x0011DB20, 0x0057A6B8);  // 0057A6B3 call 0x0011DB20
    c.edi = c.eax;  // 0057A6B8 mov edi, eax
    c.esp = c.esp + 0xCu;  // 0057A6BA add esp, 0x0C
    if (c.edi == 0) {  // 0057A6BF jnz 0x0057A6C6
        c.edi = 0x922E94u;  // 0057A6C1 mov edi, 0x922E94
    }
    Push(c, 0x83353D6Bu);  // 0057A6C6 push 0x83353D6B
    c.ecx = c.edi;  // 0057A6CB mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0057A6D2);  // 0057A6CD call 0x0011DB70
    if (c.eax == 0) {  // 0057A6D4 jnz 0x0057A6F5
        LoadSS(c, 0, R32(0x922EACu));  // 0057A6D6 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0057A6DE movss [esp+0x4C], xmm0
        c.eax = R32(c.esp + 0x4Cu);  // 0057A6E4 mov eax, [esp+0x4C]
        Push(c, c.eax);  // 0057A6E8 push eax
        Push(c, 0x83353D6Bu);  // 0057A6E9 push 0x83353D6B
        c.ecx = c.edi;  // 0057A6EE mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0057A6F5);  // 0057A6F0 call 0x0011EA10
    }
    LoadSS(c, 0, R32(c.eax));  // 0057A6F5 movss xmm0, dword ptr [eax]
    c.ecx = R32(c.esp + 0x64u);  // 0057A6F9 mov ecx, [esp+0x64]
    c.edx = R32(c.esp + 0x6Cu);  // 0057A6FD mov edx, [esp+0x6C]
    c.eax = R32(c.esp + 0x74u);  // 0057A701 mov eax, [esp+0x74]
    Push(c, c.ecx);  // 0057A705 push ecx
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0057A706 movss [esp+0x94], xmm0
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0057A70F movss xmm0, dword ptr [esp+0x58]
    Push(c, c.edx);  // 0057A715 push edx
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 0057A716 movss [esp+0x9C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 0057A71F movss xmm0, dword ptr [esp+0x64]
    Push(c, c.eax);  // 0057A725 push eax
    c.ecx = c.esp + 0x9Cu;  // 0057A726 lea ecx, [esp+0x9C]
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 0057A72D movss [esp+0xA4], xmm0
    Push(c, c.ecx);  // 0057A736 push ecx
    goto loc_0057A4D0;  // 0057A737 jmp 0x0057A4D0
}

// BroLvl_libeator_GetOrigin_GetFrameTime (0057A8C9): calls the script interface's ScrEnt_GetOrigin (3 times), the script interface's GScr_GetFrameTime, the script interface's Scr_RandomFloat (2 times), the script interface's ScrEnt_SetOrigin, Scr_WaitFrames; sets to 1 the byte +0x8A4 of an object it holds (the level object for a notify)
void BroLvl_libeator_GetOrigin_GetFrameTime(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp;  // 0057A8C9 lea esp, [esp]
loc_0057A8D0:
    c.eax = R32(c.eax + 0xA20u);  // 0057A8D0 mov eax, [eax+0xA20]
    Push(c, c.eax);  // 0057A8D6 push eax
    c.ecx = c.esp + 0x50u;  // 0057A8D7 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0057A8DB push ecx
    CallAt(c, R32(0x922B20u), 0x0057A8E2);  // 0057A8DC call [0x00922B20]
    c.edx = R32(c.eax);  // 0057A8E2 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0057A8E4 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 0057A8E7 mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 0057A8EB mov edx, [eax+0x08]
    c.eax = R32(0x921E54u);  // 0057A8EE mov eax, [0x00921E54]
    c.edi = uint32_t(sse_cvtt(F(c.esp + 0x30u)));  // 0057A8F3 cvttss2si edi, [esp+0x30]
    W32(c.esp + 0x34u, c.ecx);  // 0057A8F9 mov [esp+0x34], ecx
    c.ecx = R32(c.eax + 0xA20u);  // 0057A8FD mov ecx, [eax+0xA20]
    W32(c.esp + 0x38u, c.edx);  // 0057A903 mov [esp+0x38], edx
    Push(c, c.ecx);  // 0057A907 push ecx
    c.edx = c.esp + 0x64u;  // 0057A908 lea edx, [esp+0x64]
    Push(c, c.edx);  // 0057A90C push edx
    CallAt(c, R32(0x922B20u), 0x0057A913);  // 0057A90D call [0x00922B20]
    c.ecx = R32(c.eax);  // 0057A913 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0057A915 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0057A918 mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.ecx);  // 0057A91B mov [esp+0x44], ecx
    c.ecx = R32(0x921E54u);  // 0057A91F mov ecx, [0x00921E54]
    W32(c.esp + 0x48u, c.edx);  // 0057A925 mov [esp+0x48], edx
    c.edx = R32(c.ecx + 0xA20u);  // 0057A929 mov edx, [ecx+0xA20]
    c.esi = uint32_t(sse_cvtt(F(c.esp + 0x48u)));  // 0057A92F cvttss2si esi, [esp+0x48]
    W32(c.esp + 0x4Cu, c.eax);  // 0057A935 mov [esp+0x4C], eax
    Push(c, c.edx);  // 0057A939 push edx
    c.eax = c.esp + 0x78u;  // 0057A93A lea eax, [esp+0x78]
    Push(c, c.eax);  // 0057A93E push eax
    CallAt(c, R32(0x922B20u), 0x0057A945);  // 0057A93F call [0x00922B20]
    c.ecx = R32(c.eax);  // 0057A945 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0057A947 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0057A94A mov eax, [eax+0x08]
    c.esp = c.esp + 0x18u;  // 0057A94D add esp, 0x18
    ua = c.esi; ub = 0xFFFF63C0u;
    W32(c.esp + 0x48u, c.eax);  // 0057A956 mov [esp+0x48], eax
    c.ebp = uint32_t(sse_cvtt(F(c.esp + 0x48u)));  // 0057A95A cvttss2si ebp, [esp+0x48]
    W32(c.esp + 0x40u, c.ecx);  // 0057A960 mov [esp+0x40], ecx
    W32(c.esp + 0x44u, c.edx);  // 0057A964 mov [esp+0x44], edx
    if (int32_t(ua) >= int32_t(ub)) goto loc_0057A99C;  // 0057A968 jnl 0x0057A99C
    c.ecx = R32(0x921E54u);  // 0057A96A mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xD38u);  // 0057A970 mov edx, [ecx+0xD38]
    c.xmm[0] = X86Xmm{};  // 0057A976 xorps xmm0, xmm0
    W32(c.esp + 0x14u, c.edx);  // 0057A979 mov [esp+0x14], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x14u)) {  // 0057A982 jbe 0x0057A98B
        c.eax = 0x1u;  // 0057A984 mov eax, 0x01
        goto loc_0057A98D;  // 0057A989 jmp 0x0057A98D
    }
    c.eax = 0u;  // 0057A98B xor eax, eax
loc_0057A98D:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057A98D cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057A994 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057A9E3;  // 0057A998 jnp 0x0057A9E3
    goto loc_0057A9DB;  // 0057A99A jmp 0x0057A9DB
loc_0057A99C:
    if (int32_t(c.esi) <= int32_t(0x9C40u)) goto loc_0057A9E3;  // 0057A9A2 jle 0x0057A9E3
    c.ecx = R32(0x921E54u);  // 0057A9A4 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xD38u);  // 0057A9AA mov eax, [ecx+0xD38]
    c.xmm[0] = X86Xmm{};  // 0057A9B0 xorps xmm0, xmm0
    W32(c.esp + 0x14u, c.eax);  // 0057A9B3 mov [esp+0x14], eax
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 0057A9B7 movss xmm1, dword ptr [esp+0x14]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0057A9C0 jbe 0x0057A9C9
        c.eax = 0x1u;  // 0057A9C2 mov eax, 0x01
        goto loc_0057A9CB;  // 0057A9C7 jmp 0x0057A9CB
    }
    c.eax = 0u;  // 0057A9C9 xor eax, eax
loc_0057A9CB:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057A9CB cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057A9D2 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057A9E3;  // 0057A9D6 jnp 0x0057A9E3
    c.xmm[0] = X86Xmm{};  // 0057A9D8 xorps xmm0, xmm0
loc_0057A9DB:
    W32(c.ecx + 0xD38u, c.xmm[0].u[0]);  // 0057A9DB movss [ecx+0xD38], xmm0
loc_0057A9E3:
    CallAt(c, R32(0x9223C8u), 0x0057A9E9);  // 0057A9E3 call [0x009223C8]
    { uint32_t ea = (uint32_t)(0x83EF10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0057A9E9 fmul [0x0083EF10]
    c.ecx = R32(0x921E54u);  // 0057A9EF mov ecx, [0x00921E54]
    LoadSS(c, 1, R32(c.ecx + 0xD38u));  // 0057A9F5 movss xmm1, dword ptr [ecx+0xD38]
    c.xmm[0] = X86Xmm{};  // 0057A9FD xorps xmm0, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057AA03 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    FstpF(c, c.esp + 0xCu);  // 0057AA07 fstp [esp+0x0C]
    if (!EvenParity(ua & ub)) goto loc_0057AC5C;  // 0057AA0B jnp 0x0057AC5C
    c.edx = R32(c.ecx + 0xD38u);  // 0057AA11 mov edx, [ecx+0xD38]
    W32(c.esp + 0x14u, c.edx);  // 0057AA17 mov [esp+0x14], edx
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 0057AA1B movss xmm1, dword ptr [esp+0x14]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0057AA24 jbe 0x0057AA2D
        c.eax = 0x1u;  // 0057AA26 mov eax, 0x01
        goto loc_0057AA2F;  // 0057AA2B jmp 0x0057AA2F
    }
    c.eax = 0u;  // 0057AA2D xor eax, eax
loc_0057AA2F:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057AA2F cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057AA36 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057AAB8;  // 0057AA3A jnp 0x0057AAB8
    c.eax = R32(c.ecx + 0xB70u);  // 0057AA3C mov eax, [ecx+0xB70]
    W32(c.esp + 0x14u, c.edx);  // 0057AA42 mov [esp+0x14], edx
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 0057AA46 movss xmm1, dword ptr [esp+0x14]
    W32(c.esp + 0x18u, c.eax);  // 0057AA4C mov [esp+0x18], eax
    if (c.xmm[1].f[0] > F(c.esp + 0x18u)) {  // 0057AA55 jbe 0x0057AA5E
        c.eax = 0x1u;  // 0057AA57 mov eax, 0x01
        goto loc_0057AA60;  // 0057AA5C jmp 0x0057AA60
    }
    c.eax = 0u;  // 0057AA5E xor eax, eax
loc_0057AA60:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057AA60 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057AA67 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057AAB8;  // 0057AA6B jnp 0x0057AAB8
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 0057AA6D movss xmm1, dword ptr [esp+0x0C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ecx + 0xB70u));  // 0057AA73 addss xmm1, [ecx+0xB70]
    W32(c.ecx + 0xB70u, c.xmm[1].u[0]);  // 0057AA7B movss [ecx+0xB70], xmm1
    c.ecx = R32(0x921E54u);  // 0057AA83 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xD38u);  // 0057AA89 mov edx, [ecx+0xD38]
    W32(c.esp + 0x14u, c.edx);  // 0057AA8F mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0xB70u);  // 0057AA93 mov edx, [ecx+0xB70]
    W32(c.esp + 0x18u, c.edx);  // 0057AA99 mov [esp+0x18], edx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0057AA9D movss xmm1, dword ptr [esp+0x18]
    if (!(c.xmm[1].f[0] > F(c.esp + 0x14u))) goto loc_0057AC3E;  // 0057AAA8 jbe 0x0057AC3E
    c.eax = 0x1u;  // 0057AAAE mov eax, 0x01
    goto loc_0057AC40;  // 0057AAB3 jmp 0x0057AC40
loc_0057AAB8:
    W32(c.esp + 0x18u, c.edx);  // 0057AAB8 mov [esp+0x18], edx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0057AABC movss xmm1, dword ptr [esp+0x18]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0057AAC5 jbe 0x0057AACE
        c.eax = 0x1u;  // 0057AAC7 mov eax, 0x01
        goto loc_0057AAD0;  // 0057AACC jmp 0x0057AAD0
    }
    c.eax = 0u;  // 0057AACE xor eax, eax
loc_0057AAD0:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057AAD0 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057AAD7 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057AB59;  // 0057AADB jnp 0x0057AB59
    c.eax = R32(c.ecx + 0xB70u);  // 0057AADD mov eax, [ecx+0xB70]
    W32(c.esp + 0x18u, c.eax);  // 0057AAE3 mov [esp+0x18], eax
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0057AAE7 movss xmm1, dword ptr [esp+0x18]
    W32(c.esp + 0x14u, c.edx);  // 0057AAED mov [esp+0x14], edx
    if (c.xmm[1].f[0] > F(c.esp + 0x14u)) {  // 0057AAF6 jbe 0x0057AAFF
        c.eax = 0x1u;  // 0057AAF8 mov eax, 0x01
        goto loc_0057AB01;  // 0057AAFD jmp 0x0057AB01
    }
    c.eax = 0u;  // 0057AAFF xor eax, eax
loc_0057AB01:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057AB01 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057AB08 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057AB59;  // 0057AB0C jnp 0x0057AB59
loc_0057AB0E:
    LoadSS(c, 1, R32(c.ecx + 0xB70u));  // 0057AB0E movss xmm1, dword ptr [ecx+0xB70]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xCu);  // 0057AB16 subss xmm1, [esp+0x0C]
    W32(c.ecx + 0xB70u, c.xmm[1].u[0]);  // 0057AB1C movss [ecx+0xB70], xmm1
    c.ecx = R32(0x921E54u);  // 0057AB24 mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xD38u);  // 0057AB2A mov edx, [ecx+0xD38]
    W32(c.esp + 0x18u, c.edx);  // 0057AB30 mov [esp+0x18], edx
    c.edx = R32(c.ecx + 0xB70u);  // 0057AB34 mov edx, [ecx+0xB70]
    W32(c.esp + 0x14u, c.edx);  // 0057AB3A mov [esp+0x14], edx
loc_0057AB3E:
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0057AB3E movss xmm1, dword ptr [esp+0x18]
    if (!(c.xmm[1].f[0] > F(c.esp + 0x14u))) goto loc_0057AC3E;  // 0057AB49 jbe 0x0057AC3E
    c.eax = 0x1u;  // 0057AB4F mov eax, 0x01
    goto loc_0057AC40;  // 0057AB54 jmp 0x0057AC40
loc_0057AB59:
    W32(c.esp + 0x18u, c.edx);  // 0057AB59 mov [esp+0x18], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x18u)) {  // 0057AB62 jbe 0x0057AB6B
        c.eax = 0x1u;  // 0057AB64 mov eax, 0x01
        goto loc_0057AB6D;  // 0057AB69 jmp 0x0057AB6D
    }
    c.eax = 0u;  // 0057AB6B xor eax, eax
loc_0057AB6D:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057AB6D cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057AB74 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057ABAF;  // 0057AB78 jnp 0x0057ABAF
    c.eax = R32(c.ecx + 0xB70u);  // 0057AB7A mov eax, [ecx+0xB70]
    W32(c.esp + 0x18u, c.eax);  // 0057AB80 mov [esp+0x18], eax
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0057AB84 movss xmm1, dword ptr [esp+0x18]
    W32(c.esp + 0x14u, c.edx);  // 0057AB8A mov [esp+0x14], edx
    if (c.xmm[1].f[0] > F(c.esp + 0x14u)) {  // 0057AB93 jbe 0x0057AB9C
        c.eax = 0x1u;  // 0057AB95 mov eax, 0x01
        goto loc_0057AB9E;  // 0057AB9A jmp 0x0057AB9E
    }
    c.eax = 0u;  // 0057AB9C xor eax, eax
loc_0057AB9E:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057AB9E cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057ABA5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057AB0E;  // 0057ABA9 jp 0x0057AB0E
loc_0057ABAF:
    W32(c.esp + 0x18u, c.edx);  // 0057ABAF mov [esp+0x18], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x18u)) {  // 0057ABB8 jbe 0x0057ABC1
        c.eax = 0x1u;  // 0057ABBA mov eax, 0x01
        goto loc_0057ABC3;  // 0057ABBF jmp 0x0057ABC3
    }
    c.eax = 0u;  // 0057ABC1 xor eax, eax
loc_0057ABC3:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057ABC3 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057ABCA lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057AD3B;  // 0057ABCE jnp 0x0057AD3B
    c.eax = R32(c.ecx + 0xB70u);  // 0057ABD4 mov eax, [ecx+0xB70]
    W32(c.esp + 0x18u, c.eax);  // 0057ABDA mov [esp+0x18], eax
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0057ABDE movss xmm1, dword ptr [esp+0x18]
    W32(c.esp + 0x14u, c.edx);  // 0057ABE4 mov [esp+0x14], edx
    if (c.xmm[1].f[0] > F(c.esp + 0x14u)) {  // 0057ABED jbe 0x0057ABF6
        c.eax = 0x1u;  // 0057ABEF mov eax, 0x01
        goto loc_0057ABF8;  // 0057ABF4 jmp 0x0057ABF8
    }
    c.eax = 0u;  // 0057ABF6 xor eax, eax
loc_0057ABF8:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057ABF8 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057ABFF lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057AD3B;  // 0057AC03 jnp 0x0057AD3B
    LoadSS(c, 1, R32(c.ecx + 0xB70u));  // 0057AC09 movss xmm1, dword ptr [ecx+0xB70]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0xCu));  // 0057AC11 addss xmm1, [esp+0x0C]
    W32(c.ecx + 0xB70u, c.xmm[1].u[0]);  // 0057AC17 movss [ecx+0xB70], xmm1
    c.ecx = R32(0x921E54u);  // 0057AC1F mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xD38u);  // 0057AC25 mov edx, [ecx+0xD38]
    W32(c.esp + 0x14u, c.edx);  // 0057AC2B mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0xB70u);  // 0057AC2F mov edx, [ecx+0xB70]
    W32(c.esp + 0x18u, c.edx);  // 0057AC35 mov [esp+0x18], edx
    goto loc_0057AB3E;  // 0057AC39 jmp 0x0057AB3E
loc_0057AC3E:
    c.eax = 0u;  // 0057AC3E xor eax, eax
loc_0057AC40:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057AC40 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057AC47 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057AD3B;  // 0057AC4B jnp 0x0057AD3B
    W32(c.ecx + 0xD38u, c.edx);  // 0057AC51 mov [ecx+0xD38], edx
    goto loc_0057AD35;  // 0057AC57 jmp 0x0057AD35
loc_0057AC5C:
    c.edx = R32(c.ecx + 0xB70u);  // 0057AC5C mov edx, [ecx+0xB70]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 0057AC62 movss xmm1, dword ptr [esp+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB24u));  // 0057AC68 mulss xmm1, [0x0083EB24]
    W32(c.esp + 0x18u, c.edx);  // 0057AC70 mov [esp+0x18], edx
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 0057AC74 movss xmm2, dword ptr [esp+0x18]
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 0057AC7D jbe 0x0057AC86
        c.eax = 0x1u;  // 0057AC7F mov eax, 0x01
        goto loc_0057AC88;  // 0057AC84 jmp 0x0057AC88
    }
    c.eax = 0u;  // 0057AC86 xor eax, eax
loc_0057AC88:
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 0057AC88 cvtsi2ss xmm2, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0057AC8F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0057AC93 jnp 0x0057ACC7
        LoadSS(c, 2, R32(c.ecx + 0xB70u));  // 0057AC95 movss xmm2, dword ptr [ecx+0xB70]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0057AC9D subss xmm2, xmm1
        W32(c.ecx + 0xB70u, c.xmm[2].u[0]);  // 0057ACA1 movss [ecx+0xB70], xmm2
        c.ecx = R32(0x921E54u);  // 0057ACA9 mov ecx, [0x00921E54]
        c.eax = R32(c.ecx + 0xB70u);  // 0057ACAF mov eax, [ecx+0xB70]
        W32(c.esp + 0x18u, c.eax);  // 0057ACB5 mov [esp+0x18], eax
        if (!(c.xmm[0].f[0] > F(c.esp + 0x18u))) goto loc_0057AD1E;  // 0057ACBE jbe 0x0057AD1E
        c.eax = 0x1u;  // 0057ACC0 mov eax, 0x01
        goto loc_0057AD20;  // 0057ACC5 jmp 0x0057AD20
    }
    W32(c.esp + 0x18u, c.edx);  // 0057ACC7 mov [esp+0x18], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x18u)) {  // 0057ACD0 jbe 0x0057ACD9
        c.eax = 0x1u;  // 0057ACD2 mov eax, 0x01
        goto loc_0057ACDB;  // 0057ACD7 jmp 0x0057ACDB
    }
    c.eax = 0u;  // 0057ACD9 xor eax, eax
loc_0057ACDB:
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 0057ACDB cvtsi2ss xmm2, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0057ACE2 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057AD3B;  // 0057ACE6 jnp 0x0057AD3B
    LoadSS(c, 2, R32(c.ecx + 0xB70u));  // 0057ACE8 movss xmm2, dword ptr [ecx+0xB70]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0057ACF0 addss xmm2, xmm1
    W32(c.ecx + 0xB70u, c.xmm[2].u[0]);  // 0057ACF4 movss [ecx+0xB70], xmm2
    c.ecx = R32(0x921E54u);  // 0057ACFC mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xB70u);  // 0057AD02 mov edx, [ecx+0xB70]
    W32(c.esp + 0x18u, c.edx);  // 0057AD08 mov [esp+0x18], edx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0057AD0C movss xmm1, dword ptr [esp+0x18]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0057AD1E;  // 0057AD15 jbe 0x0057AD1E
    c.eax = 0x1u;  // 0057AD17 mov eax, 0x01
    goto loc_0057AD20;  // 0057AD1C jmp 0x0057AD20
loc_0057AD1E:
    c.eax = 0u;  // 0057AD1E xor eax, eax
loc_0057AD20:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0057AD20 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0057AD27 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0057AD3B;  // 0057AD2B jnp 0x0057AD3B
    W32(c.ecx + 0xB70u, c.xmm[0].u[0]);  // 0057AD2D movss [ecx+0xB70], xmm0
loc_0057AD35:
    c.ecx = R32(0x921E54u);  // 0057AD35 mov ecx, [0x00921E54]
loc_0057AD3B:
    c.eax = uint32_t(sse_cvtt(F(c.ecx + 0xB70u)));  // 0057AD3B cvttss2si eax, [ecx+0xB70]
    Push(c, 0x3F800000u);  // 0057AD43 push 0x3F800000
    c.esi = c.esi + c.eax;  // 0057AD48 add esi, eax
    CallAt(c, R32(0x922230u), 0x0057AD50);  // 0057AD4A call [0x00922230]
    x87_push(c, double(F(0x805BE4u)));  // 0057AD50 fld [0x00805BE4]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0057AD56 fxch st1
    c.esp = c.esp + 0x4u;  // 0057AD58 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0057AD5B fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0057AD5D fstp st0
    if (da >= db) {  // 0057AD5F jb 0x0057AD85
        Push(c, 0x3F19999Au);  // 0057AD61 push 0x3F19999A
        CallAt(c, R32(0x922230u), 0x0057AD6C);  // 0057AD66 call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83EBA4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0057AD6C fadd [0x0083EBA4]
        x87_push(c, double(F(c.esp + 0x14u)));  // 0057AD72 fld [esp+0x14]
        c.esp = c.esp + 0x4u;  // 0057AD76 add esp, 0x04
        { uint32_t ea = (uint32_t)(0x83EB34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0057AD79 fmul [0x0083EB34]
        { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Mul(d, s)); x87_pop(c); }  // 0057AD7F fmulp st1, st0
        FstpF(c, c.esp + 0x10u);  // 0057AD81 fstp [esp+0x10]
    }
    c.ecx = R32(0x921E54u);  // 0057AD85 mov ecx, [0x00921E54]
    LoadSS(c, 0, R32(c.ecx + 0xB70u));  // 0057AD8B movss xmm0, dword ptr [ecx+0xB70]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0057AD9A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0057AD9E jnp 0x0057ADA8
        c.edx = uint32_t(sse_cvtt(F(c.esp + 0x10u)));  // 0057ADA0 cvttss2si edx, [esp+0x10]
        c.esi = c.esi - c.edx;  // 0057ADA6 sub esi, edx
    }
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 0057ADA8 cvtsi2ss xmm0, edi
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0057ADAC movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 0057ADB2 mov edx, [esp+0x1C]
    c.esp = c.esp - 0xCu;  // 0057ADB6 sub esp, 0x0C
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 0057ADB9 cvtsi2ss xmm0, esi
    c.eax = c.esp;  // 0057ADBD mov eax, esp
    W32(c.eax, c.edx);  // 0057ADBF mov [eax], edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0057ADC1 movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 0057ADC7 mov edx, [esp+0x2C]
    W32(c.eax + 0x4u, c.edx);  // 0057ADCB mov [eax+0x04], edx
    c.xmm[0].f[0] = float(int32_t(c.ebp));  // 0057ADCE cvtsi2ss xmm0, ebp
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0057ADD2 movss [esp+0x30], xmm0
    c.edx = R32(c.esp + 0x30u);  // 0057ADD8 mov edx, [esp+0x30]
    W32(c.eax + 0x8u, c.edx);  // 0057ADDC mov [eax+0x08], edx
    c.eax = R32(c.ecx + 0xA20u);  // 0057ADDF mov eax, [ecx+0xA20]
    Push(c, c.eax);  // 0057ADE5 push eax
    CallAt(c, R32(0x922B24u), 0x0057ADEC);  // 0057ADE6 call [0x00922B24]
    c.ecx = R32(0x921E54u);  // 0057ADEC mov ecx, [0x00921E54]
    LoadSS(c, 0, R32(c.ecx + 0xB70u));  // 0057ADF2 movss xmm0, dword ptr [ecx+0xB70]
    c.esp = c.esp + 0x10u;  // 0057ADFA add esp, 0x10
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0057AE04 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0057AE08 jp 0x0057AE13
        W8(c.ecx + 0x8A4u, uint8_t(0x1u));  // 0057AE0A mov byte ptr [ecx+0x8A4], 0x01
        goto loc_0057AE1A;  // 0057AE11 jmp 0x0057AE1A
    }
    W8(c.ecx + 0x8A4u, uint8_t(0x0u));  // 0057AE13 mov byte ptr [ecx+0x8A4], 0x00
loc_0057AE1A:
    Push(c, 0x0u);  // 0057AE1A push 0x00
    CallAt(c, 0x0011E540, 0x0057AE21);  // 0057AE1C call 0x0011E540
    c.eax = R32(0x921E54u);  // 0057AE21 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xC41u)));  // 0057AE26 mov cl, byte ptr [eax+0xC41]
    c.esp = c.esp + 0x4u;  // 0057AE2C add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_0057A8D0;  // 0057AE31 jnz 0x0057A8D0
    c.edi = Pop(c);  // 0057AE37 pop edi
    c.esi = Pop(c);  // 0057AE38 pop esi
    c.ebp = Pop(c);  // 0057AE39 pop ebp
    c.esp = c.esp + 0x64u;  // 0057AE3A add esp, 0x64
    return Ret(c);  // 0057AE3D ret
}

// BroLvl_libeator_ScrIface_Jump9E8_ScriptKeyTable_Find_mf_me109 (005886F0): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, BroLvl_liberator_FindTarget, BroLvl_liberator_CreateMe109WingTurrets, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_EndOn (3 times), ScrField_AE2893A2_LIBEATOR, the script interface's Scr_EndOn, ScrField_Default_EEAD8089, ScrField_Default_EF6522F9, ScrField_AE2893A2_IsDefined_LIBEATOR, ScrField_AE2893A2_LIBEATOR, the script interface's Turret_SetTarget, ScrField_AE2893A2_LIBEATOR, the script interface's Turret_SetTarget, the script interface's Scr_RandomFloat, the script interface's Scr_RandomInt (2 times), Scr_WaitFrames, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_PlaySound ("mf_me109"), the script interface's Scr_TurretFire (2 times), Scr_Wait, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's Scr_RandomFloat, the script interface's Scr_RandomInt (2 times), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_libeator_ScrIface_Jump9E8_ScriptKeyTable_Find_mf_me109(X86Context& c) {
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 005886F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005886F6 push 0xFFFFFFFF
    Push(c, 0x34CD17u);  // 005886F8 push 0x34CD17
    Push(c, c.eax);  // 005886FD push eax
    W32(c.fs_base, c.esp);  // 005886FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00588705 sub esp, 0x0C
    Push(c, c.ebx);  // 00588708 push ebx
    Push(c, c.ebp);  // 00588709 push ebp
    Push(c, c.esi);  // 0058870A push esi
    Push(c, c.edi);  // 0058870B push edi
    c.edi = R32(c.esp + 0x2Cu);  // 0058870C mov edi, [esp+0x2C]
    Push(c, c.edi);  // 00588710 push edi
    CallAt(c, 0x0011DB20, 0x00588716);  // 00588711 call 0x0011DB20
    c.esi = c.eax;  // 00588716 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00588718 add esp, 0x04
    if (c.esi == 0) {  // 0058871D jnz 0x00588724
        c.esi = 0x922E94u;  // 0058871F mov esi, 0x922E94
    }
    Push(c, 0xD41BEA7Eu);  // 00588724 push 0xD41BEA7E
    c.ecx = c.esi;  // 00588729 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00588730);  // 0058872B call 0x0011DB70
    if (c.eax == 0) {  // 00588732 jnz 0x00588746
        c.eax = R32(0x922EC0u);  // 00588734 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00588739 push eax
        Push(c, 0xD41BEA7Eu);  // 0058873A push 0xD41BEA7E
        c.ecx = c.esi;  // 0058873F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00588746);  // 00588741 call 0x0011EA10
    }
    if (R32(c.eax) == 0x3u) goto loc_00588A9E;  // 00588749 jz 0x00588A9E
    Push(c, c.edi);  // 0058874F push edi
    CallAt(c, 0x0011DB20, 0x00588755);  // 00588750 call 0x0011DB20
    c.esi = c.eax;  // 00588755 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00588757 add esp, 0x04
    if (c.esi == 0) {  // 0058875C jnz 0x00588763
        c.esi = 0x922E94u;  // 0058875E mov esi, 0x922E94
    }
    Push(c, 0xD41BEA7Eu);  // 00588763 push 0xD41BEA7E
    c.ecx = c.esi;  // 00588768 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0058876F);  // 0058876A call 0x0011DB70
    if (c.eax == 0) {  // 00588771 jnz 0x00588785
        c.eax = R32(0x922EC0u);  // 00588773 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00588778 push eax
        Push(c, 0xD41BEA7Eu);  // 00588779 push 0xD41BEA7E
        c.ecx = c.esi;  // 0058877E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00588785);  // 00588780 call 0x0011EA10
    }
    if (R32(c.eax) == 0x4u) goto loc_00588A9E;  // 00588788 jz 0x00588A9E
    Push(c, c.ecx);  // 0058878E push ecx
    c.eax = c.esp;  // 0058878F mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00588791 mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 00588795 mov [eax], edi
    CallAt(c, 0x00579570, 0x0058879C);  // 00588797 call 0x00579570
    c.eax = c.esp;  // 0058879C mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0058879E mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 005887A2 mov [eax], edi
    CallAt(c, 0x00570940, 0x005887A9);  // 005887A4 call 0x00570940
    c.eax = R32(0x921E54u);  // 005887A9 mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005887AE add esp, 0x04
    if (c.eax != 0) {  // 005887B3 jz 0x005887BA
        c.eax = c.eax + 0x4u;  // 005887B5 add eax, 0x04
        goto loc_005887BC;  // 005887B8 jmp 0x005887BC
    }
    c.eax = 0u;  // 005887BA xor eax, eax
loc_005887BC:
    c.esi = R32(c.eax);  // 005887BC mov esi, [eax]
    Push(c, 0x10u);  // 005887BE push 0x10
    CallAt(c, R32(0x922928u), 0x005887C6);  // 005887C0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005887C6 add esp, 0x04
    if (c.eax != 0) {  // 005887CB jz 0x005887E2
        W32(c.eax, 0x7F4A28u);  // 005887CD mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x57C8D0u);  // 005887D3 mov dword ptr [eax+0x04], 0x57C8D0
        W32(c.eax + 0x8u, c.esi);  // 005887DA mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 005887DD mov [eax+0x0C], edi
        goto loc_005887E4;  // 005887E0 jmp 0x005887E4
    }
    c.eax = 0u;  // 005887E2 xor eax, eax
loc_005887E4:
    Push(c, 0x0u);  // 005887E4 push 0x00
    Push(c, c.eax);  // 005887E6 push eax
    Push(c, c.esi);  // 005887E7 push esi
    Push(c, 0x0u);  // 005887E8 push 0x00
    Push(c, 0x0u);  // 005887EA push 0x00
    Push(c, 0x0u);  // 005887EC push 0x00
    CallAt(c, R32(0x92216Cu), 0x005887F4);  // 005887EE call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005887F4 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005887F9 add esp, 0x18
    if (c.eax != 0) {  // 005887FE jz 0x00588805
        c.eax = c.eax + 0x4u;  // 00588800 add eax, 0x04
        goto loc_00588807;  // 00588803 jmp 0x00588807
    }
    c.eax = 0u;  // 00588805 xor eax, eax
loc_00588807:
    c.esi = R32(c.eax);  // 00588807 mov esi, [eax]
    Push(c, 0x10u);  // 00588809 push 0x10
    CallAt(c, R32(0x922928u), 0x00588811);  // 0058880B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00588811 add esp, 0x04
    if (c.eax != 0) {  // 00588816 jz 0x0058882D
        W32(c.eax, 0x7F4A28u);  // 00588818 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x57C960u);  // 0058881E mov dword ptr [eax+0x04], 0x57C960
        W32(c.eax + 0x8u, c.esi);  // 00588825 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00588828 mov [eax+0x0C], edi
        goto loc_0058882F;  // 0058882B jmp 0x0058882F
    }
    c.eax = 0u;  // 0058882D xor eax, eax
loc_0058882F:
    Push(c, 0x0u);  // 0058882F push 0x00
    Push(c, c.eax);  // 00588831 push eax
    Push(c, c.esi);  // 00588832 push esi
    Push(c, 0x0u);  // 00588833 push 0x00
    Push(c, 0x0u);  // 00588835 push 0x00
    Push(c, 0x0u);  // 00588837 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0058883F);  // 00588839 call [0x0092216C]
    Push(c, 0x6730AE8u);  // 0058883F push 0x6730AE8
    Push(c, c.edi);  // 00588844 push edi
    CallAt(c, R32(0x922188u), 0x0058884B);  // 00588845 call [0x00922188]
    Push(c, 0x485DE552u);  // 0058884B push 0x485DE552
    Push(c, c.edi);  // 00588850 push edi
    CallAt(c, R32(0x922188u), 0x00588857);  // 00588851 call [0x00922188]
    Push(c, 0xB6A4530u);  // 00588857 push 0xB6A4530
    Push(c, c.edi);  // 0058885C push edi
    CallAt(c, R32(0x922188u), 0x00588863);  // 0058885D call [0x00922188]
    c.esp = c.esp + 0x2Cu;  // 00588863 add esp, 0x2C
    c.eax = c.esp;  // 00588866 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00588868 mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 0058886C mov [eax], edi
    CallAt(c, 0x0056B4D0, 0x00588873);  // 0058886E call 0x0056B4D0
    c.eax = R32(c.eax);  // 00588873 mov eax, [eax]
    Push(c, 0x6730AE8u);  // 00588875 push 0x6730AE8
    Push(c, c.eax);  // 0058887A push eax
    CallAt(c, R32(0x922188u), 0x00588881);  // 0058887B call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00588881 add esp, 0x08
    c.eax = c.esp;  // 00588884 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00588886 mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 0058888A mov [eax], edi
    CallAt(c, 0x0012ED10, 0x00588891);  // 0058888C call 0x0012ED10
    c.ebx = R32(c.eax);  // 00588891 mov ebx, [eax]
    c.eax = c.esp;  // 00588893 mov eax, esp
    W32(c.esp + 0x18u, c.ebx);  // 00588895 mov [esp+0x18], ebx
    W32(c.esp + 0x30u, c.esp);  // 00588899 mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 0058889D mov [eax], edi
    CallAt(c, 0x0012E160, 0x005888A4);  // 0058889F call 0x0012E160
    c.ebp = R32(c.eax);  // 005888A4 mov ebp, [eax]
    c.eax = c.esp;  // 005888A6 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005888A8 mov [esp+0x30], esp
    c.esi = c.esp + 0x30u;  // 005888AC lea esi, [esp+0x30]
    W32(c.esp + 0x1Cu, c.ebp);  // 005888B0 mov [esp+0x1C], ebp
    W32(c.eax, c.edi);  // 005888B4 mov [eax], edi
    CallAt(c, 0x0056B520, 0x005888BB);  // 005888B6 call 0x0056B520
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005888BB mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 005888BD add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 005888C2 jz 0x005888F9
        Push(c, c.ecx);  // 005888C4 push ecx
        c.eax = c.esp;  // 005888C5 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 005888C7 mov [esp+0x30], esp
        W32(c.eax, c.edi);  // 005888CB mov [eax], edi
        CallAt(c, 0x0056B4D0, 0x005888D2);  // 005888CD call 0x0056B4D0
        c.eax = R32(c.eax);  // 005888D2 mov eax, [eax]
        Push(c, c.eax);  // 005888D4 push eax
        Push(c, c.ebx);  // 005888D5 push ebx
        CallAt(c, R32(0x922590u), 0x005888DC);  // 005888D6 call [0x00922590]
        c.esp = c.esp + 0x8u;  // 005888DC add esp, 0x08
        c.eax = c.esp;  // 005888DF mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 005888E1 mov [esp+0x30], esp
        W32(c.eax, c.edi);  // 005888E5 mov [eax], edi
        CallAt(c, 0x0056B4D0, 0x005888EC);  // 005888E7 call 0x0056B4D0
        c.eax = R32(c.eax);  // 005888EC mov eax, [eax]
        Push(c, c.eax);  // 005888EE push eax
        Push(c, c.ebp);  // 005888EF push ebp
        CallAt(c, R32(0x922590u), 0x005888F6);  // 005888F0 call [0x00922590]
        c.esp = c.esp + 0xCu;  // 005888F6 add esp, 0x0C
    }
    c.eax = R32(0x921E54u);  // 005888F9 mov eax, [0x00921E54]
    c.edx = R32(c.eax + 0x990u);  // 005888FE mov edx, [eax+0x990]
    c.edx = c.edx + 1u;  // 00588904 inc edx
    Push(c, 0x3F800000u);  // 00588905 push 0x3F800000
    W32(c.eax + 0x990u, c.edx);  // 0058890A mov [eax+0x990], edx
    c.ebx = 0u;  // 00588910 xor ebx, ebx
    CallAt(c, R32(0x922230u), 0x00588918);  // 00588912 call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 00588918 fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0058891E fxch st1
    c.esp = c.esp + 0x4u;  // 00588920 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00588923 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00588925 fstp st0
    if (da >= db) {  // 00588927 jb 0x0058893B
        Push(c, 0x5u);  // 00588929 push 0x05
        CallAt(c, R32(0x92222Cu), 0x00588931);  // 0058892B call [0x0092222C]
        c.esi = c.eax;  // 00588931 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00588933 add esp, 0x04
        c.esi = c.esi + 0x3u;  // 00588936 add esi, 0x03
        goto loc_0058894B;  // 00588939 jmp 0x0058894B
    }
    Push(c, 0x14u);  // 0058893B push 0x14
    CallAt(c, R32(0x92222Cu), 0x00588943);  // 0058893D call [0x0092222C]
    c.esi = c.eax;  // 00588943 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00588945 add esp, 0x04
    c.esi = c.esi + 0xAu;  // 00588948 add esi, 0x0A
loc_0058894B:
    c.eax = R32(0x921E54u);  // 0058894B mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA1Cu);  // 00588950 mov ecx, [eax+0xA1C]
    c.ebp = R32(c.eax + 0x990u);  // 00588956 mov ebp, [eax+0x990]
    c.eax = 0u;  // 0058895C xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.ecx)) ? 1u : 0u);  // 00588960 setnle al
    if (c.eax == 0) goto loc_00588990;  // 00588965 jz 0x00588990
loc_00588967:
    Push(c, 0x0u);  // 00588967 push 0x00
    CallAt(c, 0x0011E540, 0x0058896E);  // 00588969 call 0x0011E540
    c.eax = R32(0x921E54u);  // 0058896E mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA1Cu);  // 00588973 mov ecx, [eax+0xA1C]
    c.ebp = R32(c.eax + 0x990u);  // 00588979 mov ebp, [eax+0x990]
    c.eax = 0u;  // 0058897F xor eax, eax
    c.esp = c.esp + 0x4u;  // 00588981 add esp, 0x04
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.ecx)) ? 1u : 0u);  // 00588986 setnle al
    if (c.eax != 0) goto loc_00588967;  // 0058898B jnz 0x00588967
    c.ecx = c.ecx;  // 0058898D lea ecx, [ecx]
loc_00588990:
    Push(c, c.edi);  // 00588990 push edi
    CallAt(c, 0x0011DB20, 0x00588996);  // 00588991 call 0x0011DB20
    c.ebp = c.eax;  // 00588996 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 00588998 add esp, 0x04
    if (c.ebp == 0) {  // 0058899D jnz 0x005889A4
        c.ebp = 0x922E94u;  // 0058899F mov ebp, 0x922E94
    }
    Push(c, 0xCAA8A9A7u);  // 005889A4 push 0xCAA8A9A7
    c.ecx = c.ebp;  // 005889A9 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x005889B0);  // 005889AB call 0x0011DB70
    if (c.eax == 0) {  // 005889B2 jnz 0x005889CE
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005889B4 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 005889B9 mov byte ptr [esp+0x10], al
        c.ecx = R32(c.esp + 0x10u);  // 005889BD mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 005889C1 push ecx
        Push(c, 0xCAA8A9A7u);  // 005889C2 push 0xCAA8A9A7
        c.ecx = c.ebp;  // 005889C7 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x005889CE);  // 005889C9 call 0x0011EA10
    }
    Push(c, 0x8061E8u);  // 005889CE push 0x8061E8
    c.ecx = c.esp + 0x30u;  // 005889D3 lea ecx, [esp+0x30]
    W8(c.eax, uint8_t(0x1u));  // 005889D7 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x005889DF);  // 005889DA call 0x0011EB50
    Push(c, 0x0u);  // 005889DF push 0x00
    Push(c, 0x0u);  // 005889E1 push 0x00
    Push(c, 0x0u);  // 005889E3 push 0x00
    c.edx = c.esp + 0x38u;  // 005889E5 lea edx, [esp+0x38]
    Push(c, c.edx);  // 005889E9 push edx
    Push(c, c.edi);  // 005889EA push edi
    W32(c.esp + 0x38u, 0x0u);  // 005889EB mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9221DCu), 0x005889F9);  // 005889F3 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005889F9 add esp, 0x14
    c.ecx = c.esp + 0x2Cu;  // 005889FC lea ecx, [esp+0x2C]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00588A00 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00588A0D);  // 00588A08 call 0x0011D640
    c.eax = R32(c.esp + 0x14u);  // 00588A0D mov eax, [esp+0x14]
    Push(c, 0x0u);  // 00588A11 push 0x00
    Push(c, c.eax);  // 00588A13 push eax
    CallAt(c, R32(0x922580u), 0x00588A1A);  // 00588A14 call [0x00922580]
    c.ecx = R32(c.esp + 0x20u);  // 00588A1A mov ecx, [esp+0x20]
    Push(c, 0x0u);  // 00588A1E push 0x00
    Push(c, c.ecx);  // 00588A20 push ecx
    CallAt(c, R32(0x922580u), 0x00588A27);  // 00588A21 call [0x00922580]
    Push(c, 0x3DE147AEu);  // 00588A27 push 0x3DE147AE
    CallAt(c, 0x0011E4F0, 0x00588A31);  // 00588A2C call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00588A31 add esp, 0x14
    c.ebx = c.ebx + 1u;  // 00588A34 inc ebx
    if (int32_t(c.ebx) <= int32_t(c.esi)) goto loc_00588990;  // 00588A37 jle 0x00588990
    Push(c, 0x3F333333u);  // 00588A3D push 0x3F333333
    c.ebx = 0u;  // 00588A42 xor ebx, ebx
    CallAt(c, R32(0x922230u), 0x00588A4A);  // 00588A44 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83ED2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00588A4A fadd [0x0083ED2C]
    FstpF(c, c.esp);  // 00588A50 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00588A58);  // 00588A53 call 0x0011E4F0
    Push(c, 0x3F800000u);  // 00588A58 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x00588A63);  // 00588A5D call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 00588A63 fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00588A69 fxch st1
    c.esp = c.esp + 0x8u;  // 00588A6B add esp, 0x08
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00588A6E fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00588A70 fstp st0
    if (da >= db) {  // 00588A72 jb 0x00588A89
        Push(c, 0x5u);  // 00588A74 push 0x05
        CallAt(c, R32(0x92222Cu), 0x00588A7C);  // 00588A76 call [0x0092222C]
        c.esi = c.eax;  // 00588A7C mov esi, eax
        c.esp = c.esp + 0x4u;  // 00588A7E add esp, 0x04
        c.esi = c.esi + 0x3u;  // 00588A81 add esi, 0x03
        goto loc_00588990;  // 00588A84 jmp 0x00588990
    }
    Push(c, 0x14u);  // 00588A89 push 0x14
    CallAt(c, R32(0x92222Cu), 0x00588A91);  // 00588A8B call [0x0092222C]
    c.esi = c.eax;  // 00588A91 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00588A93 add esp, 0x04
    c.esi = c.esi + 0xAu;  // 00588A96 add esi, 0x0A
    goto loc_00588990;  // 00588A99 jmp 0x00588990
loc_00588A9E:
    Push(c, c.edi);  // 00588A9E push edi
    CallAt(c, 0x0011DB20, 0x00588AA4);  // 00588A9F call 0x0011DB20
    c.esi = c.eax;  // 00588AA4 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00588AA6 add esp, 0x04
    if (c.esi == 0) {  // 00588AAB jnz 0x00588AB2
        c.esi = 0x922E94u;  // 00588AAD mov esi, 0x922E94
    }
    Push(c, 0xAE2893A2u);  // 00588AB2 push 0xAE2893A2
    c.ecx = c.esi;  // 00588AB7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00588ABE);  // 00588AB9 call 0x0011DB70
    if (c.eax == 0) {  // 00588AC0 jnz 0x00588ACF
        Push(c, c.eax);  // 00588AC2 push eax
        Push(c, 0xAE2893A2u);  // 00588AC3 push 0xAE2893A2
        c.ecx = c.esi;  // 00588AC8 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00588ACF);  // 00588ACA call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 00588ACF mov esi, [eax]
    Push(c, 0x10u);  // 00588AD1 push 0x10
    CallAt(c, R32(0x922928u), 0x00588AD9);  // 00588AD3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00588AD9 add esp, 0x04
    if (c.eax != 0) {  // 00588ADE jz 0x00588AF5
        W32(c.eax, 0x7F4A28u);  // 00588AE0 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x57C7B0u);  // 00588AE6 mov dword ptr [eax+0x04], 0x57C7B0
        W32(c.eax + 0x8u, c.edi);  // 00588AED mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00588AF0 mov [eax+0x0C], esi
        goto loc_00588AF7;  // 00588AF3 jmp 0x00588AF7
    }
    c.eax = 0u;  // 00588AF5 xor eax, eax
loc_00588AF7:
    Push(c, 0x0u);  // 00588AF7 push 0x00
    Push(c, c.eax);  // 00588AF9 push eax
    Push(c, c.edi);  // 00588AFA push edi
    Push(c, 0x0u);  // 00588AFB push 0x00
    Push(c, 0x0u);  // 00588AFD push 0x00
    Push(c, 0x0u);  // 00588AFF push 0x00
    CallAt(c, R32(0x92216Cu), 0x00588B07);  // 00588B01 call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 00588B07 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00588B0B add esp, 0x18
    c.edi = Pop(c);  // 00588B0E pop edi
    c.esi = Pop(c);  // 00588B0F pop esi
    c.ebp = Pop(c);  // 00588B10 pop ebp
    W32(c.fs_base, c.ecx);  // 00588B11 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00588B18 pop ebx
    c.esp = c.esp + 0x18u;  // 00588B19 add esp, 0x18
    return Ret(c);  // 00588B1C ret
}

// BroLvl_libeator_ScrIface_Jump9E8_ScriptKeyTable_Find (00592C70): calls ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, the script interface's Scr_EndOn, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Ent_Set29C, Scr_WaitTillOutputEnt_LIBEATOR_5B4DA0, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_GetMaxhealth (2 times), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrField_7827B39E_LIBEATOR, BroLvl_liberator_Fw190Attack, ScrField_hefb05f93_LIBEATOR_56B940 (2 times), ScrField_890B89DE_LIBEATOR, Scr_StartThreadFunctor1, ScrField_7827B39E_LIBEATOR, ScrField_hefb05f93_LIBEATOR_56B940 (2 times), ScrField_890B89DE_LIBEATOR, the script interface's ScrEnt_GetMaxhealth, ScrField_hefb05f93_LIBEATOR_56B940 (2 times), the script interface's Scr_RandomFloat, Scr_StartThreadFunctor1, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrField_890B89DE_LIBEATOR, ScrField_9EAB50E1_LIBEATOR (2 times), BroLvl_prologue_DynArrayString_At, the script interface's GScr_SetModel, Scr_StartThreadFunctor1; threads of BroLvl_liberator_FighterExplode
void BroLvl_libeator_ScrIface_Jump9E8_ScriptKeyTable_Find(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x10u;  // 00592C70 sub esp, 0x10
    Push(c, c.ebx);  // 00592C73 push ebx
    Push(c, c.ebp);  // 00592C74 push ebp
    Push(c, c.esi);  // 00592C75 push esi
    c.esi = R32(c.esp + 0x20u);  // 00592C76 mov esi, [esp+0x20]
    Push(c, c.edi);  // 00592C7A push edi
    Push(c, c.esi);  // 00592C7B push esi
    CallAt(c, 0x0011DB20, 0x00592C81);  // 00592C7C call 0x0011DB20
    c.edi = c.eax;  // 00592C81 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00592C83 add esp, 0x04
    if (c.edi == 0) {  // 00592C88 jnz 0x00592C8F
        c.edi = 0x922E94u;  // 00592C8A mov edi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 00592C8F push 0xA6289AC2
    c.ecx = c.edi;  // 00592C94 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00592C9B);  // 00592C96 call 0x0011DB70
    if (c.eax == 0) {  // 00592C9D jnz 0x00592CB4
        W32(c.esp + 0x24u, c.eax);  // 00592C9F mov [esp+0x24], eax
        c.eax = c.esp + 0x24u;  // 00592CA3 lea eax, [esp+0x24]
        Push(c, c.eax);  // 00592CA7 push eax
        Push(c, 0xA6289AC2u);  // 00592CA8 push 0xA6289AC2
        c.ecx = c.edi;  // 00592CAD mov ecx, edi
        CallAt(c, 0x00458E10, 0x00592CB4);  // 00592CAF call 0x00458E10
    }
    Push(c, 0x6730AE8u);  // 00592CB4 push 0x6730AE8
    Push(c, c.esi);  // 00592CB9 push esi
    CallAt(c, R32(0x922188u), 0x00592CC0);  // 00592CBA call [0x00922188]
    c.ecx = R32(0x922EC0u);  // 00592CC0 mov ecx, [0x00922EC0]
    Push(c, c.esi);  // 00592CC6 push esi
    W32(c.esp + 0x30u, c.ecx);  // 00592CC7 mov [esp+0x30], ecx
    CallAt(c, 0x0011DB20, 0x00592CD0);  // 00592CCB call 0x0011DB20
    c.edi = c.eax;  // 00592CD0 mov edi, eax
    c.esp = c.esp + 0xCu;  // 00592CD2 add esp, 0x0C
    if (c.edi == 0) {  // 00592CD7 jnz 0x00592CDE
        c.edi = 0x922E94u;  // 00592CD9 mov edi, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 00592CDE push 0x890B89DE
    c.ecx = c.edi;  // 00592CE3 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00592CEA);  // 00592CE5 call 0x0011DB70
    if (c.eax == 0) {  // 00592CEC jnz 0x00592D00
        c.eax = R32(0x922EC0u);  // 00592CEE mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00592CF3 push eax
        Push(c, 0x890B89DEu);  // 00592CF4 push 0x890B89DE
        c.ecx = c.edi;  // 00592CF9 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00592D00);  // 00592CFB call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 00592D00 mov edx, [eax]
    Push(c, 0x1u);  // 00592D02 push 0x01
    Push(c, c.esi);  // 00592D04 push esi
    W32(c.esp + 0x24u, c.edx);  // 00592D05 mov [esp+0x24], edx
    CallAt(c, R32(0x92255Cu), 0x00592D0F);  // 00592D09 call [0x0092255C]
    c.esp = c.esp + 0x8u;  // 00592D0F add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 00592D12 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00592D16 push ecx
    c.eax = 0xCE270885u;  // 00592D17 mov eax, 0xCE270885
    Push(c, c.eax);  // 00592D1C push eax
    Push(c, c.ecx);  // 00592D1D push ecx
    c.eax = c.esp;  // 00592D1E mov eax, esp
    W32(c.eax, c.esi);  // 00592D20 mov [eax], esi
    CallAt(c, 0x005B4DA0, 0x00592D27);  // 00592D22 call 0x005B4DA0
    Push(c, c.esi);  // 00592D27 push esi
    CallAt(c, 0x0011DB20, 0x00592D2D);  // 00592D28 call 0x0011DB20
    c.edi = c.eax;  // 00592D2D mov edi, eax
    c.esp = c.esp + 0x10u;  // 00592D2F add esp, 0x10
    if (c.edi == 0) {  // 00592D34 jnz 0x00592D3B
        c.edi = 0x922E94u;  // 00592D36 mov edi, 0x922E94
    }
    Push(c, 0x56615E5Cu);  // 00592D3B push 0x56615E5C
    c.ecx = c.edi;  // 00592D40 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00592D47);  // 00592D42 call 0x0011DB70
    if (c.eax == 0) {  // 00592D49 jnz 0x00592D6A
        LoadSS(c, 0, R32(0x922EACu));  // 00592D4B movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00592D53 movss [esp+0x10], xmm0
        c.edx = R32(c.esp + 0x10u);  // 00592D59 mov edx, [esp+0x10]
        Push(c, c.edx);  // 00592D5D push edx
        Push(c, 0x56615E5Cu);  // 00592D5E push 0x56615E5C
        c.ecx = c.edi;  // 00592D63 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00592D6A);  // 00592D65 call 0x0011EA10
    }
    LoadSS(c, 0, R32(c.eax));  // 00592D6A movss xmm0, dword ptr [eax]
    Push(c, c.esi);  // 00592D6E push esi
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00592D6F movss [esp+0x18], xmm0
    CallAt(c, 0x0011DB20, 0x00592D7A);  // 00592D75 call 0x0011DB20
    c.edi = c.eax;  // 00592D7A mov edi, eax
    c.esp = c.esp + 0x4u;  // 00592D7C add esp, 0x04
    if (c.edi == 0) {  // 00592D81 jnz 0x00592D88
        c.edi = 0x922E94u;  // 00592D83 mov edi, 0x922E94
    }
    Push(c, 0x56615E5Cu);  // 00592D88 push 0x56615E5C
    c.ecx = c.edi;  // 00592D8D mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00592D94);  // 00592D8F call 0x0011DB70
    if (c.eax == 0) {  // 00592D96 jnz 0x00592DB7
        LoadSS(c, 0, R32(0x922EACu));  // 00592D98 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00592DA0 movss [esp+0x10], xmm0
        c.eax = R32(c.esp + 0x10u);  // 00592DA6 mov eax, [esp+0x10]
        Push(c, c.eax);  // 00592DAA push eax
        Push(c, 0x56615E5Cu);  // 00592DAB push 0x56615E5C
        c.ecx = c.edi;  // 00592DB0 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00592DB7);  // 00592DB2 call 0x0011EA10
    }
    c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x24u)));  // 00592DB7 cvtsi2ss xmm1, [esp+0x24]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00592DBD movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00592DC3 subss xmm0, xmm1
    Push(c, c.esi);  // 00592DC7 push esi
    W32(c.eax, c.xmm[0].u[0]);  // 00592DC8 movss [eax], xmm0
    CallAt(c, R32(0x922C30u), 0x00592DD2);  // 00592DCC call [0x00922C30]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00592DD2 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ECA4u));  // 00592DD6 mulss xmm0, [0x0083ECA4]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00592DDE movss [esp+0x28], xmm0
    c.ebp = R32(c.esp + 0x28u);  // 00592DE4 mov ebp, [esp+0x28]
    Push(c, c.esi);  // 00592DE8 push esi
    W32(c.esp + 0x18u, c.ebp);  // 00592DE9 mov [esp+0x18], ebp
    CallAt(c, R32(0x922C30u), 0x00592DF3);  // 00592DED call [0x00922C30]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00592DF3 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC3Cu));  // 00592DF7 mulss xmm0, [0x0083EC3C]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00592DFF movss [esp+0x2C], xmm0
    c.ebx = R32(c.esp + 0x2Cu);  // 00592E05 mov ebx, [esp+0x2C]
    Push(c, c.esi);  // 00592E09 push esi
    W32(c.esp + 0x24u, c.ebx);  // 00592E0A mov [esp+0x24], ebx
    CallAt(c, 0x0011DB20, 0x00592E13);  // 00592E0E call 0x0011DB20
    c.edi = c.eax;  // 00592E13 mov edi, eax
    c.esp = c.esp + 0xCu;  // 00592E15 add esp, 0x0C
    if (c.edi == 0) {  // 00592E1A jnz 0x00592E21
        c.edi = 0x922E94u;  // 00592E1C mov edi, 0x922E94
    }
    Push(c, 0x56615E5Cu);  // 00592E21 push 0x56615E5C
    c.ecx = c.edi;  // 00592E26 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00592E2D);  // 00592E28 call 0x0011DB70
    if (c.eax == 0) {  // 00592E2F jnz 0x00592E50
        LoadSS(c, 0, R32(0x922EACu));  // 00592E31 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00592E39 movss [esp+0x24], xmm0
        c.ecx = R32(c.esp + 0x24u);  // 00592E3F mov ecx, [esp+0x24]
        Push(c, c.ecx);  // 00592E43 push ecx
        Push(c, 0x56615E5Cu);  // 00592E44 push 0x56615E5C
        c.ecx = c.edi;  // 00592E49 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00592E50);  // 00592E4B call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 00592E50 mov edx, [eax]
    LoadSS(c, 0, R32(0x83EB20u));  // 00592E52 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x24u, c.edx);  // 00592E5A mov [esp+0x24], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x24u)) {  // 00592E63 jbe 0x00592E6C
        c.eax = 0x1u;  // 00592E65 mov eax, 0x01
        goto loc_00592E6E;  // 00592E6A jmp 0x00592E6E
    }
    c.eax = 0u;  // 00592E6C xor eax, eax
loc_00592E6E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00592E6E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00592E79 lahf
    Push(c, c.ecx);  // 00592E7A push ecx
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.eax = c.esp;  // 00592E7E mov eax, esp
    W32(c.eax, c.esi);  // 00592E80 mov [eax], esi
    if (EvenParity(ua & ub)) {  // 00592E82 jnp 0x00592EB7
        CallAt(c, 0x0056A930, 0x00592E89);  // 00592E84 call 0x0056A930
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00592E89 mov cl, byte ptr [eax]
        c.esp = c.esp + 0x4u;  // 00592E8B add esp, 0x04
        if ((c.ecx & 0xFF) != 0) goto loc_005930FB;  // 00592E90 jnz 0x005930FB
        c.eax = R32(0x921E54u);  // 00592E96 mov eax, [0x00921E54]
        W8(c.eax + 0x8F8u, uint8_t(0x0u));  // 00592E9B mov byte ptr [eax+0x8F8], 0x00
        Push(c, c.ecx);  // 00592EA2 push ecx
        c.eax = c.esp;  // 00592EA3 mov eax, esp
        W32(c.eax, c.esi);  // 00592EA5 mov [eax], esi
        CallAt(c, 0x00590EB0, 0x00592EAC);  // 00592EA7 call 0x00590EB0
        c.esp = c.esp + 0x4u;  // 00592EAC add esp, 0x04
        c.edi = Pop(c);  // 00592EAF pop edi
        c.esi = Pop(c);  // 00592EB0 pop esi
        c.ebp = Pop(c);  // 00592EB1 pop ebp
        c.ebx = Pop(c);  // 00592EB2 pop ebx
        c.esp = c.esp + 0x10u;  // 00592EB3 add esp, 0x10
        return Ret(c);  // 00592EB6 ret
    }
    CallAt(c, 0x0056B940, 0x00592EBC);  // 00592EB7 call 0x0056B940
    c.ecx = R32(c.eax);  // 00592EBC mov ecx, [eax]
    W32(c.esp + 0x28u, c.ebp);  // 00592EBE mov [esp+0x28], ebp
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00592EC2 movss xmm0, dword ptr [esp+0x28]
    c.esp = c.esp + 0x4u;  // 00592EC8 add esp, 0x04
    W32(c.esp + 0x14u, c.ecx);  // 00592ECB mov [esp+0x14], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x14u)) {  // 00592ED4 jbe 0x00592EDD
        c.eax = 0x1u;  // 00592ED6 mov eax, 0x01
        goto loc_00592EDF;  // 00592EDB jmp 0x00592EDF
    }
    c.eax = 0u;  // 00592EDD xor eax, eax
loc_00592EDF:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00592EDF cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00592EEA lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00592F56;  // 00592EEE jnp 0x00592F56
    Push(c, c.ecx);  // 00592EF0 push ecx
    c.eax = c.esp;  // 00592EF1 mov eax, esp
    W32(c.eax, c.esi);  // 00592EF3 mov [eax], esi
    CallAt(c, 0x0056B940, 0x00592EFA);  // 00592EF5 call 0x0056B940
    LoadSS(c, 0, R32(c.eax));  // 00592EFA movss xmm0, dword ptr [eax]
    c.esp = c.esp + 0x4u;  // 00592EFE add esp, 0x04
    if (!(c.xmm[0].f[0] >= F(0x83EB20u))) goto loc_00592F56;  // 00592F08 jb 0x00592F56
    Push(c, c.ecx);  // 00592F0A push ecx
    c.eax = c.esp;  // 00592F0B mov eax, esp
    W32(c.eax, c.esi);  // 00592F0D mov [eax], esi
    CallAt(c, 0x0056BAF0, 0x00592F14);  // 00592F0F call 0x0056BAF0
    W32(c.eax, 0x2u);  // 00592F14 mov dword ptr [eax], 0x02
    c.eax = c.esp;  // 00592F1A mov eax, esp
    Push(c, 0x570460u);  // 00592F1C push 0x570460
    Push(c, 0x0u);  // 00592F21 push 0x00
    Push(c, 0x0u);  // 00592F23 push 0x00
    Push(c, 0x0u);  // 00592F25 push 0x00
    Push(c, 0x0u);  // 00592F27 push 0x00
    W32(c.eax, c.esi);  // 00592F29 mov [eax], esi
    CallAt(c, 0x0011A910, 0x00592F30);  // 00592F2B call 0x0011A910
    c.esp = c.esp + 0x14u;  // 00592F30 add esp, 0x14
    c.eax = c.esp;  // 00592F33 mov eax, esp
    W32(c.eax, c.esi);  // 00592F35 mov [eax], esi
    CallAt(c, 0x0056A930, 0x00592F3C);  // 00592F37 call 0x0056A930
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00592F3C mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00592F3E add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_005930FB;  // 00592F43 jnz 0x005930FB
    Push(c, c.ecx);  // 00592F49 push ecx
    c.eax = c.esp;  // 00592F4A mov eax, esp
    Push(c, 0x592720u);  // 00592F4C push 0x592720
    goto loc_0059303A;  // 00592F51 jmp 0x0059303A
loc_00592F56:
    Push(c, c.ecx);  // 00592F56 push ecx
    c.eax = c.esp;  // 00592F57 mov eax, esp
    W32(c.eax, c.esi);  // 00592F59 mov [eax], esi
    CallAt(c, 0x0056B940, 0x00592F60);  // 00592F5B call 0x0056B940
    c.edx = R32(c.eax);  // 00592F60 mov edx, [eax]
    W32(c.esp + 0x28u, c.ebx);  // 00592F62 mov [esp+0x28], ebx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00592F66 movss xmm0, dword ptr [esp+0x28]
    c.esp = c.esp + 0x4u;  // 00592F6C add esp, 0x04
    W32(c.esp + 0x14u, c.edx);  // 00592F6F mov [esp+0x14], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x14u)) {  // 00592F78 jbe 0x00592F81
        c.eax = 0x1u;  // 00592F7A mov eax, 0x01
        goto loc_00592F83;  // 00592F7F jmp 0x00592F83
    }
    c.eax = 0u;  // 00592F81 xor eax, eax
loc_00592F83:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00592F83 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00592F8E lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00592FBE;  // 00592F92 jnp 0x00592FBE
    Push(c, c.ecx);  // 00592F94 push ecx
    c.eax = c.esp;  // 00592F95 mov eax, esp
    W32(c.eax, c.esi);  // 00592F97 mov [eax], esi
    CallAt(c, 0x0056B940, 0x00592F9E);  // 00592F99 call 0x0056B940
    LoadSS(c, 0, R32(c.eax));  // 00592F9E movss xmm0, dword ptr [eax]
    c.esp = c.esp + 0x4u;  // 00592FA2 add esp, 0x04
    if (!(c.xmm[0].f[0] >= F(c.esp + 0x10u))) goto loc_00592FBE;  // 00592FAA jb 0x00592FBE
    Push(c, c.ecx);  // 00592FAC push ecx
    c.eax = c.esp;  // 00592FAD mov eax, esp
    W32(c.eax, c.esi);  // 00592FAF mov [eax], esi
    CallAt(c, 0x0056BAF0, 0x00592FB6);  // 00592FB1 call 0x0056BAF0
    W32(c.eax, 0x1u);  // 00592FB6 mov dword ptr [eax], 0x01
    goto loc_00593033;  // 00592FBC jmp 0x00593033
loc_00592FBE:
    Push(c, c.esi);  // 00592FBE push esi
    CallAt(c, R32(0x922C30u), 0x00592FC5);  // 00592FBF call [0x00922C30]
    c.edi = c.eax;  // 00592FC5 mov edi, eax
    c.eax = c.esp;  // 00592FC7 mov eax, esp
    W32(c.eax, c.esi);  // 00592FC9 mov [eax], esi
    CallAt(c, 0x0056B940, 0x00592FD0);  // 00592FCB call 0x0056B940
    c.eax = R32(c.eax);  // 00592FD0 mov eax, [eax]
    c.esp = c.esp + 0x4u;  // 00592FD2 add esp, 0x04
    W32(c.esp + 0x24u, c.eax);  // 00592FD5 mov [esp+0x24], eax
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 00592FD9 cvtsi2ss xmm0, edi
    if (c.xmm[0].f[0] > F(c.esp + 0x24u)) {  // 00592FE2 jbe 0x00592FEB
        c.eax = 0x1u;  // 00592FE4 mov eax, 0x01
        goto loc_00592FED;  // 00592FE9 jmp 0x00592FED
    }
    c.eax = 0u;  // 00592FEB xor eax, eax
loc_00592FED:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00592FED cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00592FF8 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0059304C;  // 00592FFC jnp 0x0059304C
    Push(c, c.ecx);  // 00592FFE push ecx
    c.eax = c.esp;  // 00592FFF mov eax, esp
    W32(c.eax, c.esi);  // 00593001 mov [eax], esi
    CallAt(c, 0x0056B940, 0x00593008);  // 00593003 call 0x0056B940
    LoadSS(c, 0, R32(c.eax));  // 00593008 movss xmm0, dword ptr [eax]
    c.esp = c.esp + 0x4u;  // 0059300C add esp, 0x04
    if (!(c.xmm[0].f[0] >= F(c.esp + 0x18u))) goto loc_0059304C;  // 00593014 jb 0x0059304C
    Push(c, 0x40000000u);  // 00593016 push 0x40000000
    CallAt(c, R32(0x922230u), 0x00593021);  // 0059301B call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 00593021 fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00593027 fxch st1
    c.esp = c.esp + 0x4u;  // 00593029 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0059302C fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0059302E fstp st0
    if (!(da > db)) goto loc_0059304C;  // 00593030 jbe 0x0059304C
    Push(c, c.ecx);  // 00593032 push ecx
loc_00593033:
    c.eax = c.esp;  // 00593033 mov eax, esp
    Push(c, 0x570460u);  // 00593035 push 0x570460
loc_0059303A:
    Push(c, 0x0u);  // 0059303A push 0x00
    Push(c, 0x0u);  // 0059303C push 0x00
    Push(c, 0x0u);  // 0059303E push 0x00
    Push(c, 0x0u);  // 00593040 push 0x00
    W32(c.eax, c.esi);  // 00593042 mov [eax], esi
    CallAt(c, 0x0011A910, 0x00593049);  // 00593044 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00593049 add esp, 0x18
loc_0059304C:
    Push(c, c.esi);  // 0059304C push esi
    CallAt(c, 0x0011DB20, 0x00593052);  // 0059304D call 0x0011DB20
    c.edi = c.eax;  // 00593052 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00593054 add esp, 0x04
    if (c.edi == 0) {  // 00593059 jnz 0x00593060
        c.edi = 0x922E94u;  // 0059305B mov edi, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 00593060 push 0x890B89DE
    c.ecx = c.edi;  // 00593065 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0059306C);  // 00593067 call 0x0011DB70
    if (c.eax == 0) {  // 0059306E jnz 0x00593082
        c.eax = R32(0x922EC0u);  // 00593070 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00593075 push eax
        Push(c, 0x890B89DEu);  // 00593076 push 0x890B89DE
        c.ecx = c.edi;  // 0059307B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00593082);  // 0059307D call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 00593082 mov ecx, [esp+0x1C]
    if (c.ecx == R32(c.eax)) goto loc_005930E1;  // 00593088 jz 0x005930E1
    Push(c, c.ecx);  // 0059308A push ecx
    c.eax = c.esp;  // 0059308B mov eax, esp
    W32(c.eax, c.esi);  // 0059308D mov [eax], esi
    CallAt(c, 0x0056BAF0, 0x00593094);  // 0059308F call 0x0056BAF0
    c.eax = R32(c.eax);  // 00593094 mov eax, [eax]
    c.esp = c.esp + 0x4u;  // 00593096 add esp, 0x04
    c.eax = c.eax - 1u;  // 00593099 dec eax
    if (c.eax != 0) {  // 0059309A jz 0x005930B0
        c.eax = c.eax - 1u;  // 0059309C dec eax
        if (c.eax != 0) goto loc_005930E1;  // 0059309D jnz 0x005930E1
        Push(c, c.ecx);  // 0059309F push ecx
        c.eax = c.esp;  // 005930A0 mov eax, esp
        W32(c.eax, c.esi);  // 005930A2 mov [eax], esi
        CallAt(c, 0x0056B770, 0x005930A9);  // 005930A4 call 0x0056B770
        c.eax = R32(c.eax);  // 005930A9 mov eax, [eax]
        c.eax = c.eax + 0x8u;  // 005930AB add eax, 0x08
        goto loc_005930BF;  // 005930AE jmp 0x005930BF
    }
    Push(c, c.ecx);  // 005930B0 push ecx
    c.eax = c.esp;  // 005930B1 mov eax, esp
    W32(c.eax, c.esi);  // 005930B3 mov [eax], esi
    CallAt(c, 0x0056B770, 0x005930BA);  // 005930B5 call 0x0056B770
    c.eax = R32(c.eax);  // 005930BA mov eax, [eax]
    c.eax = c.eax + 0x4u;  // 005930BC add eax, 0x04
loc_005930BF:
    c.ecx = R32(0x921E54u);  // 005930BF mov ecx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005930C5 add esp, 0x04
    c.ecx = c.ecx + 0xD28u;  // 005930C8 add ecx, 0xD28
    Push(c, c.eax);  // 005930CE push eax
    CallAt(c, 0x0045CDB0, 0x005930D4);  // 005930CF call 0x0045CDB0
    Push(c, 0x0u);  // 005930D4 push 0x00
    Push(c, c.eax);  // 005930D6 push eax
    Push(c, c.esi);  // 005930D7 push esi
    CallAt(c, R32(0x922548u), 0x005930DE);  // 005930D8 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005930DE add esp, 0x0C
loc_005930E1:
    Push(c, c.ecx);  // 005930E1 push ecx
    c.eax = c.esp;  // 005930E2 mov eax, esp
    Push(c, 0x592C70u);  // 005930E4 push 0x592C70
    Push(c, 0x0u);  // 005930E9 push 0x00
    Push(c, 0x0u);  // 005930EB push 0x00
    Push(c, 0x0u);  // 005930ED push 0x00
    Push(c, 0x0u);  // 005930EF push 0x00
    W32(c.eax, c.esi);  // 005930F1 mov [eax], esi
    CallAt(c, 0x0011A910, 0x005930F8);  // 005930F3 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005930F8 add esp, 0x18
loc_005930FB:
    c.edi = Pop(c);  // 005930FB pop edi
    c.esi = Pop(c);  // 005930FC pop esi
    c.ebp = Pop(c);  // 005930FD pop ebp
    c.ebx = Pop(c);  // 005930FE pop ebx
    c.esp = c.esp + 0x10u;  // 005930FF add esp, 0x10
    return Ret(c);  // 00593102 ret
}

// BroLvl_liberator_GetShips (0059A930): calls ScrCall_ScrEnt_GetTargetname, the script interface's Scr_QueueNotify ("zerstorer"), DynArray_Resize4_PROLOGUE, the script interface's Level_AddListEntry, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrCall_ScrEnt_GetTargetname, the script interface's Scr_QueueNotify ("tanker2"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrField_D8D2AA25_LIBEATOR, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_FreeSound, ScrField_06ED1732_IsDefined_LIBEATOR, ScrField_06ED1732_LIBEATOR, the script interface's GScr_FreeSound, DynArray_Resize4_PROLOGUE, the script interface's Level_AddListEntry, ScrCall_ScrEnt_GetTargetname, the script interface's ScrIface_Alloc ("zerstorer"), the script interface's Scr_CreateThread, Scr_Wait, the script interface's Scr_QueueNotify (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x25C2CCF0, 0xD8D2AA25, 0x40800000, 0x1455B627, 0x14D429BB); sets to 1 the byte +0xB88 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_liberator_GetShips(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0059A930 push 0xFFFFFFFF
    Push(c, 0x34CFC1u);  // 0059A932 push 0x34CFC1
    c.eax = R32(c.fs_base);  // 0059A937 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0059A93D push eax
    W32(c.fs_base, c.esp);  // 0059A93E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0059A945 sub esp, 0x0C
    Push(c, c.ebx);  // 0059A948 push ebx
    Push(c, c.esi);  // 0059A949 push esi
    Push(c, c.edi);  // 0059A94A push edi
    c.eax = c.esp + 0x14u;  // 0059A94B lea eax, [esp+0x14]
    c.edi = 0u;  // 0059A94F xor edi, edi
    Push(c, c.eax);  // 0059A951 push eax
    c.ecx = c.esp + 0x2Cu;  // 0059A952 lea ecx, [esp+0x2C]
    W32(c.esp + 0x14u, c.edi);  // 0059A956 mov [esp+0x14], edi
    CallAt(c, 0x00119EF0, 0x0059A95F);  // 0059A95A call 0x00119EF0
    Push(c, 0x805628u);  // 0059A95F push 0x805628
    Push(c, c.eax);  // 0059A964 push eax
    W32(c.esp + 0x28u, c.edi);  // 0059A965 mov [esp+0x28], edi
    CallAt(c, 0x0011D7C0, 0x0059A96E);  // 0059A969 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0059A96E add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0059A971 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0059A975 mov bl, al
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0059A977 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0059A984);  // 0059A97F call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0059AA74;  // 0059A986 jz 0x0059AA74
    c.eax = R32(0x921E54u);  // 0059A98C mov eax, [0x00921E54]
    if (c.eax != c.edi) {  // 0059A993 jz 0x0059A99A
        c.eax = c.eax + 0x4u;  // 0059A995 add eax, 0x04
        goto loc_0059A99C;  // 0059A998 jmp 0x0059A99C
    }
    c.eax = 0u;  // 0059A99A xor eax, eax
loc_0059A99C:
    c.eax = R32(c.eax);  // 0059A99C mov eax, [eax]
    Push(c, 0x25C2CCF0u);  // 0059A99E push 0x25C2CCF0
    Push(c, c.eax);  // 0059A9A3 push eax
    CallAt(c, R32(0x9221A4u), 0x0059A9AA);  // 0059A9A4 call [0x009221A4]
    c.esi = R32(0x921E54u);  // 0059A9AA mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x90Cu);  // 0059A9B0 mov eax, [esi+0x90C]
    c.esi = c.esi + 0x904u;  // 0059A9B6 add esi, 0x904
    c.esp = c.esp + 0x8u;  // 0059A9BC add esp, 0x08
    if (c.eax <= c.edi) {  // 0059A9C1 jnbe 0x0059A9CE
        Push(c, 0x4u);  // 0059A9C3 push 0x04
        Push(c, 0x1u);  // 0059A9C5 push 0x01
        c.ecx = c.esi;  // 0059A9C7 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0059A9CE);  // 0059A9C9 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 0059A9CE mov esi, [esi]
    c.esi = R32(c.esi);  // 0059A9D0 mov esi, [esi]
    Push(c, c.esi);  // 0059A9D2 push esi
    CallAt(c, R32(0x922374u), 0x0059A9D9);  // 0059A9D3 call [0x00922374]
    c.eax = R32(0x921E54u);  // 0059A9D9 mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 0059A9DE add esp, 0x04
    if (c.eax != c.edi) {  // 0059A9E3 jz 0x0059A9EA
        c.eax = c.eax + 0x4u;  // 0059A9E5 add eax, 0x04
        goto loc_0059A9EC;  // 0059A9E8 jmp 0x0059A9EC
    }
    c.eax = 0u;  // 0059A9EA xor eax, eax
loc_0059A9EC:
    c.esi = R32(c.eax);  // 0059A9EC mov esi, [eax]
    Push(c, 0xCu);  // 0059A9EE push 0x0C
    CallAt(c, R32(0x922928u), 0x0059A9F6);  // 0059A9F0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059A9F6 add esp, 0x04
    if (c.eax != c.edi) {  // 0059A9FB jz 0x0059AA0F
        W32(c.eax, 0x7F5BA0u);  // 0059A9FD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x598DD0u);  // 0059AA03 mov dword ptr [eax+0x04], 0x598DD0
        W32(c.eax + 0x8u, c.esi);  // 0059AA0A mov [eax+0x08], esi
        goto loc_0059AA11;  // 0059AA0D jmp 0x0059AA11
    }
    c.eax = 0u;  // 0059AA0F xor eax, eax
loc_0059AA11:
    Push(c, c.edi);  // 0059AA11 push edi
    Push(c, c.eax);  // 0059AA12 push eax
    Push(c, c.esi);  // 0059AA13 push esi
    Push(c, c.edi);  // 0059AA14 push edi
    Push(c, c.edi);  // 0059AA15 push edi
    Push(c, c.edi);  // 0059AA16 push edi
    CallAt(c, R32(0x92216Cu), 0x0059AA1D);  // 0059AA17 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 0059AA1D mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 0059AA22 add esp, 0x18
    if (c.eax != c.edi) {  // 0059AA27 jz 0x0059AA2E
        c.eax = c.eax + 0x4u;  // 0059AA29 add eax, 0x04
        goto loc_0059AA30;  // 0059AA2C jmp 0x0059AA30
    }
    c.eax = 0u;  // 0059AA2E xor eax, eax
loc_0059AA30:
    c.esi = R32(c.eax);  // 0059AA30 mov esi, [eax]
    Push(c, 0xCu);  // 0059AA32 push 0x0C
    CallAt(c, R32(0x922928u), 0x0059AA3A);  // 0059AA34 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059AA3A add esp, 0x04
    if (c.eax != c.edi) {  // 0059AA3F jz 0x0059AA53
        W32(c.eax, 0x7F5BA0u);  // 0059AA41 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x568FF0u);  // 0059AA47 mov dword ptr [eax+0x04], 0x568FF0
        W32(c.eax + 0x8u, c.esi);  // 0059AA4E mov [eax+0x08], esi
        goto loc_0059AA55;  // 0059AA51 jmp 0x0059AA55
    }
    c.eax = 0u;  // 0059AA53 xor eax, eax
loc_0059AA55:
    Push(c, c.edi);  // 0059AA55 push edi
    Push(c, c.eax);  // 0059AA56 push eax
    Push(c, c.esi);  // 0059AA57 push esi
    Push(c, c.edi);  // 0059AA58 push edi
    Push(c, c.edi);  // 0059AA59 push edi
    Push(c, c.edi);  // 0059AA5A push edi
    CallAt(c, R32(0x92216Cu), 0x0059AA61);  // 0059AA5B call [0x0092216C]
    c.ecx = R32(0x921E54u);  // 0059AA61 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 0059AA67 add esp, 0x18
    W32(c.ecx + 0xDC4u, 0x1u);  // 0059AA6A mov dword ptr [ecx+0xDC4], 0x01
loc_0059AA74:
    c.edx = c.esp + 0x14u;  // 0059AA74 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0059AA78 push edx
    c.ecx = c.esp + 0x2Cu;  // 0059AA79 lea ecx, [esp+0x2C]
    CallAt(c, 0x00119EF0, 0x0059AA82);  // 0059AA7D call 0x00119EF0
    Push(c, 0x805670u);  // 0059AA82 push 0x805670
    Push(c, c.eax);  // 0059AA87 push eax
    W32(c.esp + 0x28u, 0x1u);  // 0059AA88 mov dword ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D7C0, 0x0059AA95);  // 0059AA90 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0059AA95 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0059AA98 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0059AA9C mov bl, al
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0059AA9E mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0059AAAB);  // 0059AAA6 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0059AAD0;  // 0059AAAD jz 0x0059AAD0
    c.eax = R32(0x921E54u);  // 0059AAAF mov eax, [0x00921E54]
    if (c.eax != c.edi) {  // 0059AAB6 jz 0x0059AABD
        c.eax = c.eax + 0x4u;  // 0059AAB8 add eax, 0x04
        goto loc_0059AABF;  // 0059AABB jmp 0x0059AABF
    }
    c.eax = 0u;  // 0059AABD xor eax, eax
loc_0059AABF:
    c.eax = R32(c.eax);  // 0059AABF mov eax, [eax]
    Push(c, 0x3FFB4B1u);  // 0059AAC1 push 0x3FFB4B1
    Push(c, c.eax);  // 0059AAC6 push eax
    CallAt(c, R32(0x9221A4u), 0x0059AACD);  // 0059AAC7 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0059AACD add esp, 0x08
loc_0059AAD0:
    c.edi = R32(c.esp + 0x28u);  // 0059AAD0 mov edi, [esp+0x28]
    Push(c, c.edi);  // 0059AAD4 push edi
    CallAt(c, 0x0011DB20, 0x0059AADA);  // 0059AAD5 call 0x0011DB20
    c.esi = c.eax;  // 0059AADA mov esi, eax
    c.esp = c.esp + 0x4u;  // 0059AADC add esp, 0x04
    if (c.esi == 0) {  // 0059AAE1 jnz 0x0059AAE8
        c.esi = 0x922E94u;  // 0059AAE3 mov esi, 0x922E94
    }
    Push(c, 0xD8D2AA25u);  // 0059AAE8 push 0xD8D2AA25
    c.ecx = c.esi;  // 0059AAED mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0059AAF4);  // 0059AAEF call 0x0011DB70
    if (c.eax == 0) {  // 0059AAF6 jnz 0x0059AB12
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0059AAF8 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 0059AAFD mov byte ptr [esp+0x14], al
        c.ecx = R32(c.esp + 0x14u);  // 0059AB01 mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 0059AB05 push ecx
        Push(c, 0xD8D2AA25u);  // 0059AB06 push 0xD8D2AA25
        c.ecx = c.esi;  // 0059AB0B mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0059AB12);  // 0059AB0D call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_0059AD3D;  // 0059AB15 jnz 0x0059AD3D
    Push(c, c.ecx);  // 0059AB1B push ecx
    c.eax = c.esp;  // 0059AB1C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0059AB1E mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0059AB22 mov [eax], edi
    CallAt(c, 0x0056B7B0, 0x0059AB29);  // 0059AB24 call 0x0056B7B0
    Push(c, c.edi);  // 0059AB29 push edi
    W8(c.eax, uint8_t(0x1u));  // 0059AB2A mov byte ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x0059AB32);  // 0059AB2D call 0x0011DB20
    c.esi = c.eax;  // 0059AB32 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0059AB34 add esp, 0x08
    if (c.esi == 0) {  // 0059AB39 jnz 0x0059AB40
        c.esi = 0x922E94u;  // 0059AB3B mov esi, 0x922E94
    }
    Push(c, 0x3768B8u);  // 0059AB40 push 0x3768B8
    c.ecx = c.esi;  // 0059AB45 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0059AB4C);  // 0059AB47 call 0x0011DB70
    if (c.eax == 0) {  // 0059AB4E jnz 0x0059AB62
        c.eax = R32(0x922EC0u);  // 0059AB50 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0059AB55 push eax
        Push(c, 0x3768B8u);  // 0059AB56 push 0x3768B8
        c.ecx = c.esi;  // 0059AB5B mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0059AB62);  // 0059AB5D call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0059AB62 mov eax, [eax]
    Push(c, c.eax);  // 0059AB64 push eax
    CallAt(c, R32(0x9221F4u), 0x0059AB6B);  // 0059AB65 call [0x009221F4]
    c.eax = c.esp;  // 0059AB6B mov eax, esp
    c.esi = c.esp + 0x13u;  // 0059AB6D lea esi, [esp+0x13]
    W32(c.esp + 0x18u, c.esp);  // 0059AB71 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0059AB75 mov [eax], edi
    CallAt(c, 0x0056AAB0, 0x0059AB7C);  // 0059AB77 call 0x0056AAB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0059AB7C mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0059AB7E add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 0059AB83 jz 0x0059AB9F
        Push(c, c.ecx);  // 0059AB85 push ecx
        c.eax = c.esp;  // 0059AB86 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0059AB88 mov [esp+0x18], esp
        W32(c.eax, c.edi);  // 0059AB8C mov [eax], edi
        CallAt(c, 0x0056AA70, 0x0059AB93);  // 0059AB8E call 0x0056AA70
        c.eax = R32(c.eax);  // 0059AB93 mov eax, [eax]
        Push(c, c.eax);  // 0059AB95 push eax
        CallAt(c, R32(0x9221F4u), 0x0059AB9C);  // 0059AB96 call [0x009221F4]
        c.esp = c.esp + 0x8u;  // 0059AB9C add esp, 0x08
    }
    c.esi = R32(0x921E54u);  // 0059AB9F mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x90Cu);  // 0059ABA5 mov eax, [esi+0x90C]
    c.esi = c.esi + 0x904u;  // 0059ABAB add esi, 0x904
    if (c.eax <= 0x1u) {  // 0059ABB4 jnbe 0x0059ABC1
        Push(c, 0x5u);  // 0059ABB6 push 0x05
        Push(c, 0x2u);  // 0059ABB8 push 0x02
        c.ecx = c.esi;  // 0059ABBA mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0059ABC1);  // 0059ABBC call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 0059ABC1 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 0059ABC3 add eax, 0x04
    c.eax = R32(c.eax);  // 0059ABC6 mov eax, [eax]
    Push(c, c.eax);  // 0059ABC8 push eax
    CallAt(c, R32(0x922374u), 0x0059ABCF);  // 0059ABC9 call [0x00922374]
    c.eax = R32(0x921E54u);  // 0059ABCF mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xB2Cu);  // 0059ABD4 mov ecx, [eax+0xB2C]
    c.esp = c.esp + 0x4u;  // 0059ABDA add esp, 0x04
    c.ecx = c.ecx + 1u;  // 0059ABDD inc ecx
    W32(c.eax + 0xB2Cu, c.ecx);  // 0059ABDE mov [eax+0xB2C], ecx
    c.edx = R32(0x921E54u);  // 0059ABE4 mov edx, [0x00921E54]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0xB88u)));  // 0059ABEA mov al, byte ptr [edx+0xB88]
    if ((c.eax & 0xFF) != 0) goto loc_0059AC28;  // 0059ABF2 jnz 0x0059AC28
    c.eax = c.esp + 0x14u;  // 0059ABF4 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0059ABF8 push eax
    c.ecx = c.esp + 0x2Cu;  // 0059ABF9 lea ecx, [esp+0x2C]
    CallAt(c, 0x00119EF0, 0x0059AC02);  // 0059ABFD call 0x00119EF0
    Push(c, 0x805628u);  // 0059AC02 push 0x805628
    Push(c, c.eax);  // 0059AC07 push eax
    W32(c.esp + 0x28u, 0x2u);  // 0059AC08 mov dword ptr [esp+0x28], 0x02
    W32(c.esp + 0x18u, 0x1u);  // 0059AC10 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D7C0, 0x0059AC1D);  // 0059AC18 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0059AC1D add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0059AC28;  // 0059AC22 jnz 0x0059AC28
    SetLow8(c.ebx, 0x1u);  // 0059AC24 mov bl, 0x01
    goto loc_0059AC2A;  // 0059AC26 jmp 0x0059AC2A
loc_0059AC28:
    SetLow8(c.ebx, 0u);  // 0059AC28 xor bl, bl
loc_0059AC2A:
    ua = uint32_t(R8(c.esp + 0x10u)); ub = 0x1u;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0059AC2F mov dword ptr [esp+0x20], 0xFFFFFFFF
    if ((ua & ub) != 0) {  // 0059AC37 jz 0x0059AC42
        c.ecx = c.esp + 0x14u;  // 0059AC39 lea ecx, [esp+0x14]
        CallAt(c, 0x0011D640, 0x0059AC42);  // 0059AC3D call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_0059AC9B;  // 0059AC44 jz 0x0059AC9B
    c.eax = R32(0x921E54u);  // 0059AC46 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0059AC4D jz 0x0059AC54
        c.eax = c.eax + 0x4u;  // 0059AC4F add eax, 0x04
        goto loc_0059AC56;  // 0059AC52 jmp 0x0059AC56
    }
    c.eax = 0u;  // 0059AC54 xor eax, eax
loc_0059AC56:
    c.esi = R32(c.eax);  // 0059AC56 mov esi, [eax]
    Push(c, 0xCu);  // 0059AC58 push 0x0C
    CallAt(c, R32(0x922928u), 0x0059AC60);  // 0059AC5A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059AC60 add esp, 0x04
    if (c.eax != 0) {  // 0059AC65 jz 0x0059AC79
        W32(c.eax, 0x7F5BA0u);  // 0059AC67 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x598E20u);  // 0059AC6D mov dword ptr [eax+0x04], 0x598E20
        W32(c.eax + 0x8u, c.esi);  // 0059AC74 mov [eax+0x08], esi
        goto loc_0059AC7B;  // 0059AC77 jmp 0x0059AC7B
    }
    c.eax = 0u;  // 0059AC79 xor eax, eax
loc_0059AC7B:
    Push(c, 0x0u);  // 0059AC7B push 0x00
    Push(c, c.eax);  // 0059AC7D push eax
    Push(c, c.esi);  // 0059AC7E push esi
    Push(c, 0x0u);  // 0059AC7F push 0x00
    Push(c, 0x0u);  // 0059AC81 push 0x00
    Push(c, 0x0u);  // 0059AC83 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0059AC8B);  // 0059AC85 call [0x0092216C]
    c.ecx = R32(0x921E54u);  // 0059AC8B mov ecx, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 0059AC91 add esp, 0x18
    W8(c.ecx + 0xB88u, uint8_t(0x1u));  // 0059AC94 mov byte ptr [ecx+0xB88], 0x01
loc_0059AC9B:
    c.eax = R32(0x921E54u);  // 0059AC9B mov eax, [0x00921E54]
    W32(c.eax + 0xDD4u, R32(c.eax + 0xDD4u) + 1u);  // 0059ACA0 inc [eax+0xDD4]
    c.edx = R32(0x921E54u);  // 0059ACA6 mov edx, [0x00921E54]
    if (int32_t(R32(c.edx + 0xDD4u)) <= int32_t(0x2u)) goto loc_0059ACE3;  // 0059ACB3 jle 0x0059ACE3
    Push(c, 0x40800000u);  // 0059ACB5 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x0059ACBF);  // 0059ACBA call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 0059ACBF mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 0059ACC4 add esp, 0x04
    if (c.eax != 0) {  // 0059ACC9 jz 0x0059ACD0
        c.eax = c.eax + 0x4u;  // 0059ACCB add eax, 0x04
        goto loc_0059ACD2;  // 0059ACCE jmp 0x0059ACD2
    }
    c.eax = 0u;  // 0059ACD0 xor eax, eax
loc_0059ACD2:
    c.eax = R32(c.eax);  // 0059ACD2 mov eax, [eax]
    Push(c, 0x1455B627u);  // 0059ACD4 push 0x1455B627
    Push(c, c.eax);  // 0059ACD9 push eax
    CallAt(c, R32(0x9221A4u), 0x0059ACE0);  // 0059ACDA call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0059ACE0 add esp, 0x08
loc_0059ACE3:
    Push(c, 0x14D429BBu);  // 0059ACE3 push 0x14D429BB
    Push(c, c.edi);  // 0059ACE8 push edi
    CallAt(c, R32(0x9221A4u), 0x0059ACEF);  // 0059ACE9 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 0059ACEF mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 0059ACF4 add esp, 0x08
    if (c.eax != 0) {  // 0059ACF9 jz 0x0059AD00
        c.eax = c.eax + 0x4u;  // 0059ACFB add eax, 0x04
        goto loc_0059AD02;  // 0059ACFE jmp 0x0059AD02
    }
    c.eax = 0u;  // 0059AD00 xor eax, eax
loc_0059AD02:
    c.esi = R32(c.eax);  // 0059AD02 mov esi, [eax]
    Push(c, 0x10u);  // 0059AD04 push 0x10
    CallAt(c, R32(0x922928u), 0x0059AD0C);  // 0059AD06 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059AD0C add esp, 0x04
    if (c.eax != 0) {  // 0059AD11 jz 0x0059AD28
        W32(c.eax, 0x7F4A28u);  // 0059AD13 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x5831C0u);  // 0059AD19 mov dword ptr [eax+0x04], 0x5831C0
        W32(c.eax + 0x8u, c.esi);  // 0059AD20 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0059AD23 mov [eax+0x0C], edi
        goto loc_0059AD2A;  // 0059AD26 jmp 0x0059AD2A
    }
    c.eax = 0u;  // 0059AD28 xor eax, eax
loc_0059AD2A:
    Push(c, 0x0u);  // 0059AD2A push 0x00
    Push(c, c.eax);  // 0059AD2C push eax
    Push(c, c.esi);  // 0059AD2D push esi
    Push(c, 0x0u);  // 0059AD2E push 0x00
    Push(c, 0x0u);  // 0059AD30 push 0x00
    Push(c, 0x0u);  // 0059AD32 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0059AD3A);  // 0059AD34 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0059AD3A add esp, 0x18
loc_0059AD3D:
    c.ecx = R32(c.esp + 0x18u);  // 0059AD3D mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 0059AD41 pop edi
    c.esi = Pop(c);  // 0059AD42 pop esi
    W32(c.fs_base, c.ecx);  // 0059AD43 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0059AD4A pop ebx
    c.esp = c.esp + 0x18u;  // 0059AD4B add esp, 0x18
    return Ret(c);  // 0059AD4E ret
}

// BroLvl_libeator_EndOn_ScrIface_Jump9E8 (0059D0E0): calls the script interface's Scr_EndOn, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Ent_Set29C, BroLvl_prologue_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40, BroLvl_liberator_Wait_599C60, the script interface's GScr_HudSetTextByHash, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_GetMaxhealth (2 times), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrField_hefb05f93_LIBEATOR_56B940 (2 times), ScrField_890B89DE_LIBEATOR, Scr_StartThreadFunctor1, ScrField_hefb05f93_LIBEATOR_56B940 (2 times), ScrField_890B89DE_LIBEATOR, the script interface's ScrEnt_GetMaxhealth, ScrField_hefb05f93_LIBEATOR_56B940 (2 times), the script interface's Scr_RandomFloat, Scr_StartThreadFunctor1 (2 times)
void BroLvl_libeator_EndOn_ScrIface_Jump9E8(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0xCu;  // 0059D0E0 sub esp, 0x0C
    Push(c, c.ebx);  // 0059D0E3 push ebx
    Push(c, c.ebp);  // 0059D0E4 push ebp
    Push(c, c.esi);  // 0059D0E5 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 0059D0E6 mov esi, [esp+0x1C]
    Push(c, c.edi);  // 0059D0EA push edi
    Push(c, 0x6730AE8u);  // 0059D0EB push 0x6730AE8
    Push(c, c.esi);  // 0059D0F0 push esi
    CallAt(c, R32(0x922188u), 0x0059D0F7);  // 0059D0F1 call [0x00922188]
    c.eax = R32(0x922EC0u);  // 0059D0F7 mov eax, [0x00922EC0]
    Push(c, c.esi);  // 0059D0FC push esi
    W32(c.esp + 0x1Cu, c.eax);  // 0059D0FD mov [esp+0x1C], eax
    CallAt(c, 0x0011DB20, 0x0059D106);  // 0059D101 call 0x0011DB20
    c.edi = c.eax;  // 0059D106 mov edi, eax
    c.esp = c.esp + 0xCu;  // 0059D108 add esp, 0x0C
    if (c.edi == 0) {  // 0059D10D jnz 0x0059D114
        c.edi = 0x922E94u;  // 0059D10F mov edi, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 0059D114 push 0x890B89DE
    c.ecx = c.edi;  // 0059D119 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0059D120);  // 0059D11B call 0x0011DB70
    if (c.eax == 0) {  // 0059D122 jnz 0x0059D136
        c.eax = R32(0x922EC0u);  // 0059D124 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0059D129 push eax
        Push(c, 0x890B89DEu);  // 0059D12A push 0x890B89DE
        c.ecx = c.edi;  // 0059D12F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0059D136);  // 0059D131 call 0x0011EA10
    }
    Push(c, c.esi);  // 0059D136 push esi
    CallAt(c, 0x0011DB20, 0x0059D13C);  // 0059D137 call 0x0011DB20
    c.edi = c.eax;  // 0059D13C mov edi, eax
    c.esp = c.esp + 0x4u;  // 0059D13E add esp, 0x04
    if (c.edi == 0) {  // 0059D143 jnz 0x0059D14A
        c.edi = 0x922E94u;  // 0059D145 mov edi, 0x922E94
    }
    Push(c, 0x7827B39Eu);  // 0059D14A push 0x7827B39E
    c.ecx = c.edi;  // 0059D14F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0059D156);  // 0059D151 call 0x0011DB70
    if (c.eax == 0) {  // 0059D158 jnz 0x0059D175
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0059D15A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x20u, uint8_t((c.ecx & 0xFF)));  // 0059D160 mov byte ptr [esp+0x20], cl
        c.edx = R32(c.esp + 0x20u);  // 0059D164 mov edx, [esp+0x20]
        Push(c, c.edx);  // 0059D168 push edx
        Push(c, 0x7827B39Eu);  // 0059D169 push 0x7827B39E
        c.ecx = c.edi;  // 0059D16E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0059D175);  // 0059D170 call 0x0011EA10
    }
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0059D175 mov al, byte ptr [eax]
    if ((c.eax & 0xFF) != 0) {  // 0059D179 jz 0x0059D17F
        Push(c, 0x0u);  // 0059D17B push 0x00
        goto loc_0059D181;  // 0059D17D jmp 0x0059D181
    }
    Push(c, 0x1u);  // 0059D17F push 0x01
loc_0059D181:
    Push(c, c.esi);  // 0059D181 push esi
    CallAt(c, R32(0x92255Cu), 0x0059D188);  // 0059D182 call [0x0092255C]
    c.esp = c.esp + 0x8u;  // 0059D188 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0059D18B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0059D18F push ecx
    c.edx = c.esp + 0x14u;  // 0059D190 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0059D194 push edx
    c.eax = 0xCE270885u;  // 0059D195 mov eax, 0xCE270885
    Push(c, c.eax);  // 0059D19A push eax
    Push(c, c.ecx);  // 0059D19B push ecx
    c.eax = c.esp;  // 0059D19C mov eax, esp
    W32(c.esp + 0x30u, 0x0u);  // 0059D19E mov dword ptr [esp+0x30], 0x00
    W32(c.eax, c.esi);  // 0059D1A6 mov [eax], esi
    CallAt(c, 0x0045CF40, 0x0059D1AD);  // 0059D1A8 call 0x0045CF40
    c.eax = R32(c.esp + 0x30u);  // 0059D1AD mov eax, [esp+0x30]
    c.ecx = R32(0x921E68u);  // 0059D1B1 mov ecx, [0x00921E68]
    c.esp = c.esp + 0x10u;  // 0059D1B7 add esp, 0x10
    if (c.eax != c.ecx) goto loc_0059D1E8;  // 0059D1BC jnz 0x0059D1E8
    c.eax = R32(0x921E54u);  // 0059D1BE mov eax, [0x00921E54]
    if (c.eax != 0) {  // 0059D1C5 jz 0x0059D1CC
        c.eax = c.eax + 0x4u;  // 0059D1C7 add eax, 0x04
        goto loc_0059D1CE;  // 0059D1CA jmp 0x0059D1CE
    }
    c.eax = 0u;  // 0059D1CC xor eax, eax
loc_0059D1CE:
    c.edx = R32(c.eax);  // 0059D1CE mov edx, [eax]
    Push(c, c.ecx);  // 0059D1D0 push ecx
    c.ecx = c.esp;  // 0059D1D1 mov ecx, esp
    W32(c.ecx, c.edx);  // 0059D1D3 mov [ecx], edx
    CallAt(c, 0x00599C60, 0x0059D1DA);  // 0059D1D5 call 0x00599C60
    Push(c, 0xC9E9B00Au);  // 0059D1DA push 0xC9E9B00A
    CallAt(c, R32(0x922364u), 0x0059D1E5);  // 0059D1DF call [0x00922364]
    c.esp = c.esp + 0x8u;  // 0059D1E5 add esp, 0x08
loc_0059D1E8:
    Push(c, c.esi);  // 0059D1E8 push esi
    CallAt(c, 0x0011DB20, 0x0059D1EE);  // 0059D1E9 call 0x0011DB20
    c.edi = c.eax;  // 0059D1EE mov edi, eax
    c.esp = c.esp + 0x4u;  // 0059D1F0 add esp, 0x04
    if (c.edi == 0) {  // 0059D1F5 jnz 0x0059D1FC
        c.edi = 0x922E94u;  // 0059D1F7 mov edi, 0x922E94
    }
    Push(c, 0x56615E5Cu);  // 0059D1FC push 0x56615E5C
    c.ecx = c.edi;  // 0059D201 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0059D208);  // 0059D203 call 0x0011DB70
    if (c.eax == 0) {  // 0059D20A jnz 0x0059D22B
        LoadSS(c, 0, R32(0x922EACu));  // 0059D20C movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0059D214 movss [esp+0x20], xmm0
        c.eax = R32(c.esp + 0x20u);  // 0059D21A mov eax, [esp+0x20]
        Push(c, c.eax);  // 0059D21E push eax
        Push(c, 0x56615E5Cu);  // 0059D21F push 0x56615E5C
        c.ecx = c.edi;  // 0059D224 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0059D22B);  // 0059D226 call 0x0011EA10
    }
    LoadSS(c, 0, R32(c.eax));  // 0059D22B movss xmm0, dword ptr [eax]
    Push(c, c.esi);  // 0059D22F push esi
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0059D230 movss [esp+0x18], xmm0
    CallAt(c, 0x0011DB20, 0x0059D23B);  // 0059D236 call 0x0011DB20
    c.edi = c.eax;  // 0059D23B mov edi, eax
    c.esp = c.esp + 0x4u;  // 0059D23D add esp, 0x04
    if (c.edi == 0) {  // 0059D242 jnz 0x0059D249
        c.edi = 0x922E94u;  // 0059D244 mov edi, 0x922E94
    }
    Push(c, 0x56615E5Cu);  // 0059D249 push 0x56615E5C
    c.ecx = c.edi;  // 0059D24E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0059D255);  // 0059D250 call 0x0011DB70
    if (c.eax == 0) {  // 0059D257 jnz 0x0059D278
        LoadSS(c, 0, R32(0x922EACu));  // 0059D259 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0059D261 movss [esp+0x20], xmm0
        c.ecx = R32(c.esp + 0x20u);  // 0059D267 mov ecx, [esp+0x20]
        Push(c, c.ecx);  // 0059D26B push ecx
        Push(c, 0x56615E5Cu);  // 0059D26C push 0x56615E5C
        c.ecx = c.edi;  // 0059D271 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0059D278);  // 0059D273 call 0x0011EA10
    }
    c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x10u)));  // 0059D278 cvtsi2ss xmm1, [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0059D27E movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0059D284 subss xmm0, xmm1
    Push(c, c.esi);  // 0059D288 push esi
    W32(c.eax, c.xmm[0].u[0]);  // 0059D289 movss [eax], xmm0
    CallAt(c, R32(0x922C30u), 0x0059D293);  // 0059D28D call [0x00922C30]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0059D293 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ECA4u));  // 0059D297 mulss xmm0, [0x0083ECA4]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0059D29F movss [esp+0x24], xmm0
    c.ebx = R32(c.esp + 0x24u);  // 0059D2A5 mov ebx, [esp+0x24]
    Push(c, c.esi);  // 0059D2A9 push esi
    W32(c.esp + 0x18u, c.ebx);  // 0059D2AA mov [esp+0x18], ebx
    CallAt(c, R32(0x922C30u), 0x0059D2B4);  // 0059D2AE call [0x00922C30]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0059D2B4 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC3Cu));  // 0059D2B8 mulss xmm0, [0x0083EC3C]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0059D2C0 movss [esp+0x28], xmm0
    c.ebp = R32(c.esp + 0x28u);  // 0059D2C6 mov ebp, [esp+0x28]
    Push(c, c.esi);  // 0059D2CA push esi
    W32(c.esp + 0x24u, c.ebp);  // 0059D2CB mov [esp+0x24], ebp
    CallAt(c, 0x0011DB20, 0x0059D2D4);  // 0059D2CF call 0x0011DB20
    c.edi = c.eax;  // 0059D2D4 mov edi, eax
    c.esp = c.esp + 0xCu;  // 0059D2D6 add esp, 0x0C
    if (c.edi == 0) {  // 0059D2DB jnz 0x0059D2E2
        c.edi = 0x922E94u;  // 0059D2DD mov edi, 0x922E94
    }
    Push(c, 0x56615E5Cu);  // 0059D2E2 push 0x56615E5C
    c.ecx = c.edi;  // 0059D2E7 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0059D2EE);  // 0059D2E9 call 0x0011DB70
    if (c.eax == 0) {  // 0059D2F0 jnz 0x0059D311
        LoadSS(c, 0, R32(0x922EACu));  // 0059D2F2 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0059D2FA movss [esp+0x20], xmm0
        c.edx = R32(c.esp + 0x20u);  // 0059D300 mov edx, [esp+0x20]
        Push(c, c.edx);  // 0059D304 push edx
        Push(c, 0x56615E5Cu);  // 0059D305 push 0x56615E5C
        c.ecx = c.edi;  // 0059D30A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0059D311);  // 0059D30C call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0059D311 mov eax, [eax]
    LoadSS(c, 0, R32(0x83EB20u));  // 0059D313 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x20u, c.eax);  // 0059D31B mov [esp+0x20], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x20u)) {  // 0059D324 jbe 0x0059D32D
        c.eax = 0x1u;  // 0059D326 mov eax, 0x01
        goto loc_0059D32F;  // 0059D32B jmp 0x0059D32F
    }
    c.eax = 0u;  // 0059D32D xor eax, eax
loc_0059D32F:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0059D32F cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0059D33A lahf
    Push(c, c.ecx);  // 0059D33B push ecx
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.eax = c.esp;  // 0059D33F mov eax, esp
    W32(c.eax, c.esi);  // 0059D341 mov [eax], esi
    if (EvenParity(ua & ub)) {  // 0059D343 jnp 0x0059D34F
        Push(c, 0x572540u);  // 0059D345 push 0x572540
        goto loc_0059D4D7;  // 0059D34A jmp 0x0059D4D7
    }
    CallAt(c, 0x0056B940, 0x0059D354);  // 0059D34F call 0x0056B940
    c.ecx = R32(c.eax);  // 0059D354 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ebx);  // 0059D356 mov [esp+0x24], ebx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0059D35A movss xmm0, dword ptr [esp+0x24]
    c.esp = c.esp + 0x4u;  // 0059D360 add esp, 0x04
    W32(c.esp + 0x14u, c.ecx);  // 0059D363 mov [esp+0x14], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x14u)) {  // 0059D36C jbe 0x0059D375
        c.eax = 0x1u;  // 0059D36E mov eax, 0x01
        goto loc_0059D377;  // 0059D373 jmp 0x0059D377
    }
    c.eax = 0u;  // 0059D375 xor eax, eax
loc_0059D377:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0059D377 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0059D382 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0059D3D7;  // 0059D386 jnp 0x0059D3D7
    Push(c, c.ecx);  // 0059D388 push ecx
    c.eax = c.esp;  // 0059D389 mov eax, esp
    W32(c.eax, c.esi);  // 0059D38B mov [eax], esi
    CallAt(c, 0x0056B940, 0x0059D392);  // 0059D38D call 0x0056B940
    LoadSS(c, 0, R32(c.eax));  // 0059D392 movss xmm0, dword ptr [eax]
    c.esp = c.esp + 0x4u;  // 0059D396 add esp, 0x04
    if (!(c.xmm[0].f[0] >= F(0x83EB20u))) goto loc_0059D3D7;  // 0059D3A0 jb 0x0059D3D7
    Push(c, c.ecx);  // 0059D3A2 push ecx
    c.eax = c.esp;  // 0059D3A3 mov eax, esp
    W32(c.eax, c.esi);  // 0059D3A5 mov [eax], esi
    CallAt(c, 0x0056BAF0, 0x0059D3AC);  // 0059D3A7 call 0x0056BAF0
    W32(c.eax, 0x2u);  // 0059D3AC mov dword ptr [eax], 0x02
    c.eax = c.esp;  // 0059D3B2 mov eax, esp
    Push(c, 0x572390u);  // 0059D3B4 push 0x572390
    Push(c, 0x0u);  // 0059D3B9 push 0x00
    Push(c, 0x0u);  // 0059D3BB push 0x00
    Push(c, 0x0u);  // 0059D3BD push 0x00
    Push(c, 0x0u);  // 0059D3BF push 0x00
    W32(c.eax, c.esi);  // 0059D3C1 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0059D3C8);  // 0059D3C3 call 0x0011A910
    c.esp = c.esp + 0x14u;  // 0059D3C8 add esp, 0x14
    c.eax = c.esp;  // 0059D3CB mov eax, esp
    Push(c, 0x588B20u);  // 0059D3CD push 0x588B20
    goto loc_0059D4BB;  // 0059D3D2 jmp 0x0059D4BB
loc_0059D3D7:
    Push(c, c.ecx);  // 0059D3D7 push ecx
    c.eax = c.esp;  // 0059D3D8 mov eax, esp
    W32(c.eax, c.esi);  // 0059D3DA mov [eax], esi
    CallAt(c, 0x0056B940, 0x0059D3E1);  // 0059D3DC call 0x0056B940
    c.edx = R32(c.eax);  // 0059D3E1 mov edx, [eax]
    W32(c.esp + 0x24u, c.ebp);  // 0059D3E3 mov [esp+0x24], ebp
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0059D3E7 movss xmm0, dword ptr [esp+0x24]
    c.esp = c.esp + 0x4u;  // 0059D3ED add esp, 0x04
    W32(c.esp + 0x14u, c.edx);  // 0059D3F0 mov [esp+0x14], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x14u)) {  // 0059D3F9 jbe 0x0059D402
        c.eax = 0x1u;  // 0059D3FB mov eax, 0x01
        goto loc_0059D404;  // 0059D400 jmp 0x0059D404
    }
    c.eax = 0u;  // 0059D402 xor eax, eax
loc_0059D404:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0059D404 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0059D40F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0059D43F;  // 0059D413 jnp 0x0059D43F
    Push(c, c.ecx);  // 0059D415 push ecx
    c.eax = c.esp;  // 0059D416 mov eax, esp
    W32(c.eax, c.esi);  // 0059D418 mov [eax], esi
    CallAt(c, 0x0056B940, 0x0059D41F);  // 0059D41A call 0x0056B940
    LoadSS(c, 0, R32(c.eax));  // 0059D41F movss xmm0, dword ptr [eax]
    c.esp = c.esp + 0x4u;  // 0059D423 add esp, 0x04
    if (!(c.xmm[0].f[0] >= F(c.esp + 0x10u))) goto loc_0059D43F;  // 0059D42B jb 0x0059D43F
    Push(c, c.ecx);  // 0059D42D push ecx
    c.eax = c.esp;  // 0059D42E mov eax, esp
    W32(c.eax, c.esi);  // 0059D430 mov [eax], esi
    CallAt(c, 0x0056BAF0, 0x0059D437);  // 0059D432 call 0x0056BAF0
    W32(c.eax, 0x1u);  // 0059D437 mov dword ptr [eax], 0x01
    goto loc_0059D4B4;  // 0059D43D jmp 0x0059D4B4
loc_0059D43F:
    Push(c, c.esi);  // 0059D43F push esi
    CallAt(c, R32(0x922C30u), 0x0059D446);  // 0059D440 call [0x00922C30]
    c.edi = c.eax;  // 0059D446 mov edi, eax
    c.eax = c.esp;  // 0059D448 mov eax, esp
    W32(c.eax, c.esi);  // 0059D44A mov [eax], esi
    CallAt(c, 0x0056B940, 0x0059D451);  // 0059D44C call 0x0056B940
    c.eax = R32(c.eax);  // 0059D451 mov eax, [eax]
    c.esp = c.esp + 0x4u;  // 0059D453 add esp, 0x04
    W32(c.esp + 0x20u, c.eax);  // 0059D456 mov [esp+0x20], eax
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 0059D45A cvtsi2ss xmm0, edi
    if (c.xmm[0].f[0] > F(c.esp + 0x20u)) {  // 0059D463 jbe 0x0059D46C
        c.eax = 0x1u;  // 0059D465 mov eax, 0x01
        goto loc_0059D46E;  // 0059D46A jmp 0x0059D46E
    }
    c.eax = 0u;  // 0059D46C xor eax, eax
loc_0059D46E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0059D46E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0059D479 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0059D4CD;  // 0059D47D jnp 0x0059D4CD
    Push(c, c.ecx);  // 0059D47F push ecx
    c.eax = c.esp;  // 0059D480 mov eax, esp
    W32(c.eax, c.esi);  // 0059D482 mov [eax], esi
    CallAt(c, 0x0056B940, 0x0059D489);  // 0059D484 call 0x0056B940
    LoadSS(c, 0, R32(c.eax));  // 0059D489 movss xmm0, dword ptr [eax]
    c.esp = c.esp + 0x4u;  // 0059D48D add esp, 0x04
    if (!(c.xmm[0].f[0] >= F(c.esp + 0x18u))) goto loc_0059D4CD;  // 0059D495 jb 0x0059D4CD
    Push(c, 0x40000000u);  // 0059D497 push 0x40000000
    CallAt(c, R32(0x922230u), 0x0059D4A2);  // 0059D49C call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 0059D4A2 fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0059D4A8 fxch st1
    c.esp = c.esp + 0x4u;  // 0059D4AA add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0059D4AD fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0059D4AF fstp st0
    if (!(da > db)) goto loc_0059D4CD;  // 0059D4B1 jbe 0x0059D4CD
    Push(c, c.ecx);  // 0059D4B3 push ecx
loc_0059D4B4:
    c.eax = c.esp;  // 0059D4B4 mov eax, esp
    Push(c, 0x572390u);  // 0059D4B6 push 0x572390
loc_0059D4BB:
    Push(c, 0x0u);  // 0059D4BB push 0x00
    Push(c, 0x0u);  // 0059D4BD push 0x00
    Push(c, 0x0u);  // 0059D4BF push 0x00
    Push(c, 0x0u);  // 0059D4C1 push 0x00
    W32(c.eax, c.esi);  // 0059D4C3 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0059D4CA);  // 0059D4C5 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0059D4CA add esp, 0x18
loc_0059D4CD:
    Push(c, c.ecx);  // 0059D4CD push ecx
    c.eax = c.esp;  // 0059D4CE mov eax, esp
    W32(c.eax, c.esi);  // 0059D4D0 mov [eax], esi
    Push(c, 0x59D0E0u);  // 0059D4D2 push 0x59D0E0
loc_0059D4D7:
    Push(c, 0x0u);  // 0059D4D7 push 0x00
    Push(c, 0x0u);  // 0059D4D9 push 0x00
    Push(c, 0x0u);  // 0059D4DB push 0x00
    Push(c, 0x0u);  // 0059D4DD push 0x00
    CallAt(c, 0x0011A910, 0x0059D4E4);  // 0059D4DF call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0059D4E4 add esp, 0x18
    c.edi = Pop(c);  // 0059D4E7 pop edi
    c.esi = Pop(c);  // 0059D4E8 pop esi
    c.ebp = Pop(c);  // 0059D4E9 pop ebp
    c.ebx = Pop(c);  // 0059D4EA pop ebx
    c.esp = c.esp + 0xCu;  // 0059D4EB add esp, 0x0C
    return Ret(c);  // 0059D4EE ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00577B50) { decomp::BroLvl_libeator_EndOn_RandomInt_script_origin(ctx); }
DECOMP_FUNC(00578600) { decomp::BroLvl_libeator_EndOn_GetAngles(ctx); }
DECOMP_FUNC(0057A1C0) { decomp::BroLvl_libeator_EndOn_GetAngles_57A1C0(ctx); }
DECOMP_FUNC(0057A8C9) { decomp::BroLvl_libeator_GetOrigin_GetFrameTime(ctx); }
DECOMP_FUNC(005886F0) { decomp::BroLvl_libeator_ScrIface_Jump9E8_ScriptKeyTable_Find_mf_me109(ctx); }
DECOMP_FUNC(00592C70) { decomp::BroLvl_libeator_ScrIface_Jump9E8_ScriptKeyTable_Find(ctx); }
DECOMP_FUNC(0059A930) { decomp::BroLvl_liberator_GetShips(ctx); }
DECOMP_FUNC(0059D0E0) { decomp::BroLvl_libeator_EndOn_ScrIface_Jump9E8(ctx); }
