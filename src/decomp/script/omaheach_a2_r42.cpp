// script / OMAHEACH mission section, agent 2 round 42: omaheach level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_omaha_beach_TankDozer (0069DC70): calls BroScr_PlayLevelMusic, Scr_GetEntArray ("mine2_barrier"), DynArray_Resize, the script interface's GScr_Delete, Scr_GetEntArray ("mine3_barrier"), DynArray_Resize, the script interface's GScr_Delete, Scr_GetEntArray ("temp_barrier"), DynArray_Resize, the script interface's GScr_Delete, the script interface's GScr_FindZone ("omaha_beach_zone06"), Scr_WaitOnObject, the script interface's GScr_SpawnVehicle ("ShermanTank", "tank_dozer", "v_sherman_bulldozer"), the script interface's GScr_GetVehicleNode ("targetname", "dozer_die"), the script interface's GScr_Vehicle_AttachPath, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, the script interface's GScr_PlaySound ("vehicle_explode"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; sets to 1 the byte +0x54 of an object it holds (the level object for a notify); threads of BroLvl_omaha_beach_TankKiller; in an SEH frame, its script strings released
void BroLvl_omaha_beach_TankDozer(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0069DC70 push 0xFFFFFFFF
    Push(c, 0x35C42Au);  // 0069DC72 push 0x35C42A
    c.eax = R32(c.fs_base);  // 0069DC77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069DC7D push eax
    W32(c.fs_base, c.esp);  // 0069DC7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0069DC85 sub esp, 0x34
    Push(c, c.esi);  // 0069DC88 push esi
    Push(c, c.edi);  // 0069DC89 push edi
    Push(c, c.ecx);  // 0069DC8A push ecx
    c.ecx = c.esp;  // 0069DC8B mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0069DC8D mov [esp+0x18], esp
    Push(c, 0x815C4Cu);  // 0069DC91 push 0x815C4C
    CallAt(c, 0x0011EB50, 0x0069DC9B);  // 0069DC96 call 0x0011EB50
    CallAt(c, 0x00182670, 0x0069DCA0);  // 0069DC9B call 0x00182670
    c.edi = 0u;  // 0069DCA0 xor edi, edi
    c.esp = c.esp + 0x4u;  // 0069DCA2 add esp, 0x04
    W32(c.esp + 0x18u, c.edi);  // 0069DCA5 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 0069DCA9 mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 0069DCAD mov [esp+0x20], edi
    Push(c, 0x816B20u);  // 0069DCB1 push 0x816B20
    c.ecx = c.esp + 0xCu;  // 0069DCB6 lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, c.edi);  // 0069DCBA mov [esp+0x48], edi
    CallAt(c, 0x0011EB50, 0x0069DCC3);  // 0069DCBE call 0x0011EB50
    Push(c, c.edi);  // 0069DCC3 push edi
    c.ecx = c.esp + 0x1Cu;  // 0069DCC4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0069DCC8 push ecx
    c.eax = 0xD786B4Cu;  // 0069DCC9 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0069DCCE push eax
    c.edx = c.esp + 0x14u;  // 0069DCCF lea edx, [esp+0x14]
    Push(c, c.edx);  // 0069DCD3 push edx
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 0069DCD4 mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011F5D0, 0x0069DCDE);  // 0069DCD9 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0069DCDE add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0069DCE1 lea ecx, [esp+0x08]
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 0069DCE5 mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x0069DCEF);  // 0069DCEA call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0069DCEF mov ecx, [esp+0x20]
    c.eax = 0u;  // 0069DCF3 xor eax, eax
    c.esi = 0u;  // 0069DCF5 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0069DCF9 setnle al
    if (c.eax == c.edi) goto loc_0069DD41;  // 0069DCFE jz 0x0069DD41
loc_0069DD00:
    if (c.esi < c.ecx) {  // 0069DD02 jnb 0x0069DD0D
        c.eax = R32(c.esp + 0x18u);  // 0069DD04 mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 0069DD08 lea eax, [eax+esi*4]
        goto loc_0069DD25;  // 0069DD0B jmp 0x0069DD25
    }
    c.eax = c.esi + 0x1u;  // 0069DD0D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0069DD10 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0069DD13 push ecx
    Push(c, c.eax);  // 0069DD14 push eax
    c.ecx = c.esp + 0x20u;  // 0069DD15 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0069DD1E);  // 0069DD19 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0069DD1E mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 0069DD22 lea eax, [edx+esi*4]
loc_0069DD25:
    c.eax = R32(c.eax);  // 0069DD25 mov eax, [eax]
    Push(c, c.eax);  // 0069DD27 push eax
    CallAt(c, R32(0x922540u), 0x0069DD2E);  // 0069DD28 call [0x00922540]
    c.ecx = R32(c.esp + 0x24u);  // 0069DD2E mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 0069DD32 add esp, 0x04
    c.esi = c.esi + 1u;  // 0069DD35 inc esi
    c.eax = 0u;  // 0069DD36 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0069DD3A setl al
    if (c.eax != c.edi) goto loc_0069DD00;  // 0069DD3F jnz 0x0069DD00
loc_0069DD41:
    Push(c, 0x816B10u);  // 0069DD41 push 0x816B10
    c.ecx = c.esp + 0xCu;  // 0069DD46 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0069DD4F);  // 0069DD4A call 0x0011EB50
    Push(c, c.edi);  // 0069DD4F push edi
    c.ecx = c.esp + 0x1Cu;  // 0069DD50 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0069DD54 push ecx
    c.eax = 0xD786B4Cu;  // 0069DD55 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0069DD5A push eax
    c.edx = c.esp + 0x14u;  // 0069DD5B lea edx, [esp+0x14]
    Push(c, c.edx);  // 0069DD5F push edx
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 0069DD60 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011F5D0, 0x0069DD6A);  // 0069DD65 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0069DD6A add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0069DD6D lea ecx, [esp+0x08]
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 0069DD71 mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x0069DD7B);  // 0069DD76 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0069DD7B mov ecx, [esp+0x20]
    c.eax = 0u;  // 0069DD7F xor eax, eax
    c.esi = 0u;  // 0069DD81 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0069DD85 setnle al
    if (c.eax == c.edi) goto loc_0069DDD1;  // 0069DD8A jz 0x0069DDD1
    c.esp = c.esp;  // 0069DD8C lea esp, [esp]
loc_0069DD90:
    if (c.esi < c.ecx) {  // 0069DD92 jnb 0x0069DD9D
        c.eax = R32(c.esp + 0x18u);  // 0069DD94 mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 0069DD98 lea eax, [eax+esi*4]
        goto loc_0069DDB5;  // 0069DD9B jmp 0x0069DDB5
    }
    c.eax = c.esi + 0x1u;  // 0069DD9D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0069DDA0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0069DDA3 push ecx
    Push(c, c.eax);  // 0069DDA4 push eax
    c.ecx = c.esp + 0x20u;  // 0069DDA5 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0069DDAE);  // 0069DDA9 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0069DDAE mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 0069DDB2 lea eax, [edx+esi*4]
loc_0069DDB5:
    c.eax = R32(c.eax);  // 0069DDB5 mov eax, [eax]
    Push(c, c.eax);  // 0069DDB7 push eax
    CallAt(c, R32(0x922540u), 0x0069DDBE);  // 0069DDB8 call [0x00922540]
    c.ecx = R32(c.esp + 0x24u);  // 0069DDBE mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 0069DDC2 add esp, 0x04
    c.esi = c.esi + 1u;  // 0069DDC5 inc esi
    c.eax = 0u;  // 0069DDC6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0069DDCA setl al
    if (c.eax != c.edi) goto loc_0069DD90;  // 0069DDCF jnz 0x0069DD90
loc_0069DDD1:
    Push(c, 0x816B00u);  // 0069DDD1 push 0x816B00
    c.ecx = c.esp + 0xCu;  // 0069DDD6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0069DDDF);  // 0069DDDA call 0x0011EB50
    Push(c, c.edi);  // 0069DDDF push edi
    c.ecx = c.esp + 0x1Cu;  // 0069DDE0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0069DDE4 push ecx
    c.eax = 0xD786B4Cu;  // 0069DDE5 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0069DDEA push eax
    c.edx = c.esp + 0x14u;  // 0069DDEB lea edx, [esp+0x14]
    Push(c, c.edx);  // 0069DDEF push edx
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 0069DDF0 mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011F5D0, 0x0069DDFA);  // 0069DDF5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0069DDFA add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0069DDFD lea ecx, [esp+0x08]
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 0069DE01 mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x0069DE0B);  // 0069DE06 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0069DE0B mov ecx, [esp+0x20]
    c.eax = 0u;  // 0069DE0F xor eax, eax
    c.esi = 0u;  // 0069DE11 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0069DE15 setnle al
    if (c.eax == c.edi) goto loc_0069DE61;  // 0069DE1A jz 0x0069DE61
    c.esp = c.esp;  // 0069DE1C lea esp, [esp]
loc_0069DE20:
    if (c.esi < c.ecx) {  // 0069DE22 jnb 0x0069DE2D
        c.eax = R32(c.esp + 0x18u);  // 0069DE24 mov eax, [esp+0x18]
        c.eax = c.eax + c.esi * 4;  // 0069DE28 lea eax, [eax+esi*4]
        goto loc_0069DE45;  // 0069DE2B jmp 0x0069DE45
    }
    c.eax = c.esi + 0x1u;  // 0069DE2D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0069DE30 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0069DE33 push ecx
    Push(c, c.eax);  // 0069DE34 push eax
    c.ecx = c.esp + 0x20u;  // 0069DE35 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0069DE3E);  // 0069DE39 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0069DE3E mov edx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 0069DE42 lea eax, [edx+esi*4]
loc_0069DE45:
    c.eax = R32(c.eax);  // 0069DE45 mov eax, [eax]
    Push(c, c.eax);  // 0069DE47 push eax
    CallAt(c, R32(0x922540u), 0x0069DE4E);  // 0069DE48 call [0x00922540]
    c.ecx = R32(c.esp + 0x24u);  // 0069DE4E mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 0069DE52 add esp, 0x04
    c.esi = c.esi + 1u;  // 0069DE55 inc esi
    c.eax = 0u;  // 0069DE56 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0069DE5A setl al
    if (c.eax != c.edi) goto loc_0069DE20;  // 0069DE5F jnz 0x0069DE20
loc_0069DE61:
    Push(c, 0x816AECu);  // 0069DE61 push 0x816AEC
    c.ecx = c.esp + 0xCu;  // 0069DE66 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0069DE6F);  // 0069DE6A call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0069DE6F lea eax, [esp+0x08]
    Push(c, c.eax);  // 0069DE73 push eax
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 0069DE74 mov byte ptr [esp+0x48], 0x04
    CallAt(c, R32(0x922494u), 0x0069DE7F);  // 0069DE79 call [0x00922494]
    c.ecx = R32(0x921F94u);  // 0069DE7F mov ecx, [0x00921F94]
    W32(c.ecx + 0x8C0u, c.eax);  // 0069DE85 mov [ecx+0x8C0], eax
    c.esp = c.esp + 0x4u;  // 0069DE8B add esp, 0x04
    c.ecx = c.esp + 0x8u;  // 0069DE8E lea ecx, [esp+0x08]
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 0069DE92 mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x0069DE9C);  // 0069DE97 call 0x0011D640
    c.edx = R32(0x921F94u);  // 0069DE9C mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8C0u);  // 0069DEA2 mov eax, [edx+0x8C0]
    Push(c, c.eax);  // 0069DEA8 push eax
    CallAt(c, 0x0011E780, 0x0069DEAE);  // 0069DEA9 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 0069DEAE add esp, 0x04
    Push(c, 0x7F7930u);  // 0069DEB1 push 0x7F7930
    c.ecx = c.esp + 0x14u;  // 0069DEB6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069DEBF);  // 0069DEBA call 0x0011EB50
    Push(c, 0x816AE0u);  // 0069DEBF push 0x816AE0
    c.ecx = c.esp + 0x10u;  // 0069DEC4 lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t(0x5u));  // 0069DEC8 mov byte ptr [esp+0x48], 0x05
    CallAt(c, 0x0011EB50, 0x0069DED2);  // 0069DECD call 0x0011EB50
    Push(c, 0x816ACCu);  // 0069DED2 push 0x816ACC
    c.ecx = c.esp + 0xCu;  // 0069DED7 lea ecx, [esp+0x0C]
    W8(c.esp + 0x48u, uint8_t(0x6u));  // 0069DEDB mov byte ptr [esp+0x48], 0x06
    CallAt(c, 0x0011EB50, 0x0069DEE5);  // 0069DEE0 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0069DEE5 xorps xmm0, xmm0
    c.ecx = R32(0x921F94u);  // 0069DEE8 mov ecx, [0x00921F94]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0069DEEE movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0069DEF4 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0069DEFA movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0069DF00 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0069DF06 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0069DF0C movss [esp+0x38], xmm0
    c.eax = R32(c.ecx + 0x8C0u);  // 0069DF12 mov eax, [ecx+0x8C0]
    Push(c, c.eax);  // 0069DF18 push eax
    c.edx = c.esp + 0x28u;  // 0069DF19 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0069DF1D push edx
    c.eax = c.esp + 0x38u;  // 0069DF1E lea eax, [esp+0x38]
    Push(c, c.eax);  // 0069DF22 push eax
    c.ecx = c.esp + 0x1Cu;  // 0069DF23 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0069DF27 push ecx
    c.edx = c.esp + 0x1Cu;  // 0069DF28 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0069DF2C push edx
    c.eax = c.esp + 0x1Cu;  // 0069DF2D lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0069DF31 push eax
    W8(c.esp + 0x5Cu, uint8_t(0x7u));  // 0069DF32 mov byte ptr [esp+0x5C], 0x07
    CallAt(c, R32(0x9222FCu), 0x0069DF3D);  // 0069DF37 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 0069DF3D add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0069DF40 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0069DF44 mov esi, eax
    W8(c.esp + 0x44u, uint8_t(0x6u));  // 0069DF46 mov byte ptr [esp+0x44], 0x06
    CallAt(c, 0x0011D640, 0x0069DF50);  // 0069DF4B call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0069DF50 lea ecx, [esp+0x0C]
    W8(c.esp + 0x44u, uint8_t(0x5u));  // 0069DF54 mov byte ptr [esp+0x44], 0x05
    CallAt(c, 0x0011D640, 0x0069DF5E);  // 0069DF59 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0069DF5E lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 0069DF62 mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x0069DF6C);  // 0069DF67 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0069DF6C push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0069DF71 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069DF7A);  // 0069DF75 call 0x0011EB50
    Push(c, 0x816380u);  // 0069DF7A push 0x816380
    c.ecx = c.esp + 0x14u;  // 0069DF7F lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x8u));  // 0069DF83 mov byte ptr [esp+0x48], 0x08
    CallAt(c, 0x0011EB50, 0x0069DF8D);  // 0069DF88 call 0x0011EB50
    Push(c, c.edi);  // 0069DF8D push edi
    Push(c, c.edi);  // 0069DF8E push edi
    c.ecx = c.esp + 0x14u;  // 0069DF8F lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t(0x9u));  // 0069DF93 mov byte ptr [esp+0x4C], 0x09
    Push(c, c.ecx);  // 0069DF98 push ecx
    c.edx = c.esp + 0x1Cu;  // 0069DF99 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0069DF9D push edx
    CallAt(c, R32(0x9221D0u), 0x0069DFA4);  // 0069DF9E call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0069DFA4 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0069DFA7 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 0069DFAB mov [esp+0x14], eax
    W8(c.esp + 0x44u, uint8_t(0x8u));  // 0069DFAF mov byte ptr [esp+0x44], 0x08
    CallAt(c, 0x0011D640, 0x0069DFB9);  // 0069DFB4 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0069DFB9 lea ecx, [esp+0x0C]
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 0069DFBD mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x0069DFC7);  // 0069DFC2 call 0x0011D640
    c.eax = c.esp + 0x14u;  // 0069DFC7 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0069DFCB push eax
    Push(c, c.esi);  // 0069DFCC push esi
    CallAt(c, R32(0x92287Cu), 0x0069DFD3);  // 0069DFCD call [0x0092287C]
    c.ecx = c.esp + 0x2Cu;  // 0069DFD3 lea ecx, [esp+0x2C]
    Push(c, c.esi);  // 0069DFD7 push esi
    Push(c, c.ecx);  // 0069DFD8 push ecx
    CallAt(c, R32(0x922B20u), 0x0069DFDF);  // 0069DFD9 call [0x00922B20]
    c.edx = R32(c.eax);  // 0069DFDF mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 0069DFE1 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 0069DFE5 mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 0069DFE8 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 0069DFEC mov edx, [eax+0x08]
    Push(c, c.esi);  // 0069DFEF push esi
    W32(c.esp + 0x4Cu, c.edx);  // 0069DFF0 mov [esp+0x4C], edx
    CallAt(c, R32(0x922B90u), 0x0069DFFA);  // 0069DFF4 call [0x00922B90]
    W32(c.esp + 0x24u, c.eax);  // 0069DFFA mov [esp+0x24], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0069DFFE fild [esp+0x24]
    c.eax = c.esp + 0x44u;  // 0069E002 lea eax, [esp+0x44]
    Push(c, c.eax);  // 0069E006 push eax
    FstpF(c, c.esp + 0x28u);  // 0069E007 fstp [esp+0x28]
    c.ecx = R32(c.esp + 0x28u);  // 0069E00B mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 0069E00F push ecx
    Push(c, c.esi);  // 0069E010 push esi
    CallAt(c, R32(0x922558u), 0x0069E017);  // 0069E011 call [0x00922558]
    c.esp = c.esp + 0x20u;  // 0069E017 add esp, 0x20
    Push(c, 0x7F4E40u);  // 0069E01A push 0x7F4E40
    c.ecx = c.esp + 0x14u;  // 0069E01F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069E028);  // 0069E023 call 0x0011EB50
    Push(c, c.edi);  // 0069E028 push edi
    Push(c, c.edi);  // 0069E029 push edi
    Push(c, c.edi);  // 0069E02A push edi
    c.edx = c.esp + 0x1Cu;  // 0069E02B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0069E02F push edx
    Push(c, c.esi);  // 0069E030 push esi
    W8(c.esp + 0x58u, uint8_t(0xAu));  // 0069E031 mov byte ptr [esp+0x58], 0x0A
    CallAt(c, R32(0x9221DCu), 0x0069E03C);  // 0069E036 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0069E03C add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0069E03F lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 0069E043 mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x0069E04D);  // 0069E048 call 0x0011D640
    c.eax = R32(0x921F94u);  // 0069E04D mov eax, [0x00921F94]
    if (c.eax != c.edi) {  // 0069E054 jz 0x0069E05B
        c.eax = c.eax + 0x4u;  // 0069E056 add eax, 0x04
        goto loc_0069E05D;  // 0069E059 jmp 0x0069E05D
    }
    c.eax = 0u;  // 0069E05B xor eax, eax
loc_0069E05D:
    c.esi = R32(c.eax);  // 0069E05D mov esi, [eax]
    Push(c, 0xCu);  // 0069E05F push 0x0C
    CallAt(c, R32(0x922928u), 0x0069E067);  // 0069E061 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0069E067 add esp, 0x04
    if (c.eax != c.edi) {  // 0069E06C jz 0x0069E080
        W32(c.eax, 0x7F5BA0u);  // 0069E06E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x69A430u);  // 0069E074 mov dword ptr [eax+0x04], 0x69A430
        W32(c.eax + 0x8u, c.esi);  // 0069E07B mov [eax+0x08], esi
        goto loc_0069E082;  // 0069E07E jmp 0x0069E082
    }
    c.eax = 0u;  // 0069E080 xor eax, eax
loc_0069E082:
    Push(c, c.edi);  // 0069E082 push edi
    Push(c, c.eax);  // 0069E083 push eax
    Push(c, c.esi);  // 0069E084 push esi
    Push(c, c.edi);  // 0069E085 push edi
    Push(c, c.edi);  // 0069E086 push edi
    Push(c, c.edi);  // 0069E087 push edi
    CallAt(c, R32(0x92216Cu), 0x0069E08E);  // 0069E088 call [0x0092216C]
    c.eax = R32(c.esp + 0x30u);  // 0069E08E mov eax, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 0069E092 add esp, 0x18
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0069E097 mov dword ptr [esp+0x44], 0xFFFFFFFF
    if (ua != ub) {  // 0069E09F jz 0x0069E0AA
        Push(c, c.eax);  // 0069E0A1 push eax
        CallAt(c, 0x002F5E10, 0x0069E0A7);  // 0069E0A2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0069E0A7 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 0069E0AA mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 0069E0AE pop edi
    W32(c.fs_base, c.ecx);  // 0069E0AF mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0069E0B6 pop esi
    c.esp = c.esp + 0x40u;  // 0069E0B7 add esp, 0x40
    return Ret(c);  // 0069E0BA ret
}

// BroLvl_omaha_beach_BoatLanding (006A8720): calls the script interface's GScr_GetEntArray ("player_boat"), the script interface's GScr_Delete, Scr_GetEntArray ("lci"), DynArray_Resize, the script interface's GScr_Delete, Scr_GetEntArray ("higgin"), DynArray_Resize, the script interface's GScr_Delete, Scr_GetEntArray ("higgins_drone"), DynArray_Resize, the script interface's GScr_Delete, BroLvl_omaheach_AxisDamageAll, Scr_HashName ("stop_mortars"), the script interface's Scr_QueueNotify, Scr_HashName ("cleanup_done"), the script interface's Scr_QueueNotify, the script interface's Sound_UnloadBankByName ("omaha_water"), Scr_WaitTill, the script interface's Sound_LoadBankByName ("omaha_land"), Scr_WaitTill, Scr_Free (3 times) (notify hash 0xFFFFFFFF); sets to 1 the bytes +0x40, +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaha_beach_BoatLanding(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006A8720 push 0xFFFFFFFF
    Push(c, 0x35D01Eu);  // 006A8722 push 0x35D01E
    c.eax = R32(c.fs_base);  // 006A8727 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A872D push eax
    W32(c.fs_base, c.esp);  // 006A872E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 006A8735 sub esp, 0x2C
    Push(c, c.ebx);  // 006A8738 push ebx
    Push(c, c.esi);  // 006A8739 push esi
    Push(c, c.edi);  // 006A873A push edi
    Push(c, 0x817604u);  // 006A873B push 0x817604
    c.ecx = c.esp + 0x10u;  // 006A8740 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006A8749);  // 006A8744 call 0x0011EB50
    c.edi = 0u;  // 006A8749 xor edi, edi
    Push(c, c.edi);  // 006A874B push edi
    Push(c, c.edi);  // 006A874C push edi
    Push(c, c.edi);  // 006A874D push edi
    c.eax = c.esp + 0x18u;  // 006A874E lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006A8752 push 0xD786B4C
    Push(c, c.eax);  // 006A8757 push eax
    W32(c.esp + 0x54u, c.edi);  // 006A8758 mov [esp+0x54], edi
    CallAt(c, R32(0x9221C4u), 0x006A8762);  // 006A875C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006A8762 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006A8765 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 006A8769 mov esi, eax
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 006A876B mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006A8778);  // 006A8773 call 0x0011D640
    Push(c, c.esi);  // 006A8778 push esi
    CallAt(c, R32(0x922540u), 0x006A877F);  // 006A8779 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006A877F add esp, 0x04
    W32(c.esp + 0x2Cu, c.edi);  // 006A8782 mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 006A8786 mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 006A878A mov [esp+0x34], edi
    Push(c, 0x817600u);  // 006A878E push 0x817600
    c.ecx = c.esp + 0x10u;  // 006A8793 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, 0x1u);  // 006A8797 mov dword ptr [esp+0x44], 0x01
    CallAt(c, 0x0011EB50, 0x006A87A4);  // 006A879F call 0x0011EB50
    Push(c, c.edi);  // 006A87A4 push edi
    c.ecx = c.esp + 0x30u;  // 006A87A5 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006A87A9 push ecx
    c.eax = 0xD786B4Cu;  // 006A87AA mov eax, 0xD786B4C
    Push(c, c.eax);  // 006A87AF push eax
    c.edx = c.esp + 0x18u;  // 006A87B0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006A87B4 push edx
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 006A87B5 mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011F5D0, 0x006A87BF);  // 006A87BA call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006A87BF add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006A87C2 lea ecx, [esp+0x0C]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 006A87C6 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x006A87D0);  // 006A87CB call 0x0011D640
    c.eax = R32(c.esp + 0x34u);  // 006A87D0 mov eax, [esp+0x34]
    c.ecx = 0u;  // 006A87D4 xor ecx, ecx
    c.esi = 0u;  // 006A87D6 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 006A87DA setnle cl
    if (c.ecx == c.edi) goto loc_006A8822;  // 006A87DF jz 0x006A8822
loc_006A87E1:
    if (c.esi < c.eax) {  // 006A87E3 jnb 0x006A87EE
        c.eax = R32(c.esp + 0x2Cu);  // 006A87E5 mov eax, [esp+0x2C]
        c.eax = c.eax + c.esi * 4;  // 006A87E9 lea eax, [eax+esi*4]
        goto loc_006A8806;  // 006A87EC jmp 0x006A8806
    }
    c.eax = c.esi + 0x1u;  // 006A87EE lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006A87F1 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006A87F4 push ecx
    Push(c, c.eax);  // 006A87F5 push eax
    c.ecx = c.esp + 0x34u;  // 006A87F6 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x006A87FF);  // 006A87FA call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 006A87FF mov edx, [esp+0x2C]
    c.eax = c.edx + c.esi * 4;  // 006A8803 lea eax, [edx+esi*4]
loc_006A8806:
    c.eax = R32(c.eax);  // 006A8806 mov eax, [eax]
    Push(c, c.eax);  // 006A8808 push eax
    CallAt(c, R32(0x922540u), 0x006A880F);  // 006A8809 call [0x00922540]
    c.eax = R32(c.esp + 0x38u);  // 006A880F mov eax, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 006A8813 add esp, 0x04
    c.esi = c.esi + 1u;  // 006A8816 inc esi
    c.ecx = 0u;  // 006A8817 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006A881B setl cl
    if (c.ecx != c.edi) goto loc_006A87E1;  // 006A8820 jnz 0x006A87E1
loc_006A8822:
    W32(c.esp + 0x20u, c.edi);  // 006A8822 mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 006A8826 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 006A882A mov [esp+0x28], edi
    Push(c, 0x8175B0u);  // 006A882E push 0x8175B0
    c.ecx = c.esp + 0x10u;  // 006A8833 lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 006A8837 mov byte ptr [esp+0x44], 0x03
    CallAt(c, 0x0011EB50, 0x006A8841);  // 006A883C call 0x0011EB50
    Push(c, c.edi);  // 006A8841 push edi
    c.ecx = c.esp + 0x24u;  // 006A8842 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006A8846 push ecx
    c.eax = 0xD786B4Cu;  // 006A8847 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006A884C push eax
    c.edx = c.esp + 0x18u;  // 006A884D lea edx, [esp+0x18]
    Push(c, c.edx);  // 006A8851 push edx
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 006A8852 mov byte ptr [esp+0x50], 0x04
    CallAt(c, 0x0011F5D0, 0x006A885C);  // 006A8857 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006A885C add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006A885F lea ecx, [esp+0x0C]
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 006A8863 mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011D640, 0x006A886D);  // 006A8868 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 006A886D mov ecx, [esp+0x28]
    c.eax = 0u;  // 006A8871 xor eax, eax
    c.esi = 0u;  // 006A8873 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 006A8877 setnle al
    if (c.eax == c.edi) goto loc_006A88C1;  // 006A887C jz 0x006A88C1
    c.edi = c.edi;  // 006A887E mov edi, edi
loc_006A8880:
    if (c.esi < c.ecx) {  // 006A8882 jnb 0x006A888D
        c.eax = R32(c.esp + 0x20u);  // 006A8884 mov eax, [esp+0x20]
        c.eax = c.eax + c.esi * 4;  // 006A8888 lea eax, [eax+esi*4]
        goto loc_006A88A5;  // 006A888B jmp 0x006A88A5
    }
    c.eax = c.esi + 0x1u;  // 006A888D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006A8890 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006A8893 push ecx
    Push(c, c.eax);  // 006A8894 push eax
    c.ecx = c.esp + 0x28u;  // 006A8895 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006A889E);  // 006A8899 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 006A889E mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 006A88A2 lea eax, [edx+esi*4]
loc_006A88A5:
    c.eax = R32(c.eax);  // 006A88A5 mov eax, [eax]
    Push(c, c.eax);  // 006A88A7 push eax
    CallAt(c, R32(0x922540u), 0x006A88AE);  // 006A88A8 call [0x00922540]
    c.ecx = R32(c.esp + 0x2Cu);  // 006A88AE mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 006A88B2 add esp, 0x04
    c.esi = c.esi + 1u;  // 006A88B5 inc esi
    c.eax = 0u;  // 006A88B6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006A88BA setl al
    if (c.eax != c.edi) goto loc_006A8880;  // 006A88BF jnz 0x006A8880
loc_006A88C1:
    W32(c.esp + 0x14u, c.edi);  // 006A88C1 mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.edi);  // 006A88C5 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 006A88C9 mov [esp+0x1C], edi
    SetLow8(c.ebx, 0x5u);  // 006A88CD mov bl, 0x05
    Push(c, 0x8175F0u);  // 006A88CF push 0x8175F0
    c.ecx = c.esp + 0x10u;  // 006A88D4 lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 006A88D8 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011EB50, 0x006A88E1);  // 006A88DC call 0x0011EB50
    Push(c, c.edi);  // 006A88E1 push edi
    c.ecx = c.esp + 0x18u;  // 006A88E2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006A88E6 push ecx
    c.eax = 0xD786B4Cu;  // 006A88E7 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006A88EC push eax
    c.edx = c.esp + 0x18u;  // 006A88ED lea edx, [esp+0x18]
    Push(c, c.edx);  // 006A88F1 push edx
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 006A88F2 mov byte ptr [esp+0x50], 0x06
    CallAt(c, 0x0011F5D0, 0x006A88FC);  // 006A88F7 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006A88FC add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006A88FF lea ecx, [esp+0x0C]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006A8903 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006A890C);  // 006A8907 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 006A890C mov ecx, [esp+0x1C]
    c.eax = 0u;  // 006A8910 xor eax, eax
    c.esi = 0u;  // 006A8912 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 006A8916 setnle al
    if (c.eax == c.edi) goto loc_006A8961;  // 006A891B jz 0x006A8961
    c.ecx = c.ecx;  // 006A891D lea ecx, [ecx]
loc_006A8920:
    if (c.esi < c.ecx) {  // 006A8922 jnb 0x006A892D
        c.eax = R32(c.esp + 0x14u);  // 006A8924 mov eax, [esp+0x14]
        c.eax = c.eax + c.esi * 4;  // 006A8928 lea eax, [eax+esi*4]
        goto loc_006A8945;  // 006A892B jmp 0x006A8945
    }
    c.eax = c.esi + 0x1u;  // 006A892D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006A8930 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006A8933 push ecx
    Push(c, c.eax);  // 006A8934 push eax
    c.ecx = c.esp + 0x1Cu;  // 006A8935 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006A893E);  // 006A8939 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 006A893E mov edx, [esp+0x14]
    c.eax = c.edx + c.esi * 4;  // 006A8942 lea eax, [edx+esi*4]
loc_006A8945:
    c.eax = R32(c.eax);  // 006A8945 mov eax, [eax]
    Push(c, c.eax);  // 006A8947 push eax
    CallAt(c, R32(0x922540u), 0x006A894E);  // 006A8948 call [0x00922540]
    c.ecx = R32(c.esp + 0x20u);  // 006A894E mov ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 006A8952 add esp, 0x04
    c.esi = c.esi + 1u;  // 006A8955 inc esi
    c.eax = 0u;  // 006A8956 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006A895A setl al
    if (c.eax != c.edi) goto loc_006A8920;  // 006A895F jnz 0x006A8920
loc_006A8961:
    c.eax = R32(0x921F94u);  // 006A8961 mov eax, [0x00921F94]
    if (c.eax != c.edi) {  // 006A8968 jz 0x006A896F
        c.ecx = c.eax + 0x4u;  // 006A896A lea ecx, [eax+0x04]
        goto loc_006A8971;  // 006A896D jmp 0x006A8971
    }
    c.ecx = 0u;  // 006A896F xor ecx, ecx
loc_006A8971:
    Push(c, c.ecx);  // 006A8971 push ecx
    c.ecx = R32(c.ecx);  // 006A8972 mov ecx, [ecx]
    c.eax = c.esp;  // 006A8974 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006A8976 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006A897A mov [eax], ecx
    CallAt(c, 0x006A2870, 0x006A8981);  // 006A897C call 0x006A2870
    c.eax = R32(0x921F94u);  // 006A8981 mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006A8986 add esp, 0x04
    if (c.eax != c.edi) {  // 006A898B jz 0x006A8992
        c.esi = c.eax + 0x4u;  // 006A898D lea esi, [eax+0x04]
        goto loc_006A8994;  // 006A8990 jmp 0x006A8994
    }
    c.esi = 0u;  // 006A8992 xor esi, esi
loc_006A8994:
    c.edx = c.esp + 0x10u;  // 006A8994 lea edx, [esp+0x10]
    Push(c, 0x8175E0u);  // 006A8998 push 0x8175E0
    Push(c, c.edx);  // 006A899D push edx
    CallAt(c, 0x0011D890, 0x006A89A3);  // 006A899E call 0x0011D890
    c.eax = R32(c.eax);  // 006A89A3 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006A89A5 mov ecx, [esi]
    Push(c, c.eax);  // 006A89A7 push eax
    Push(c, c.ecx);  // 006A89A8 push ecx
    CallAt(c, R32(0x9221A4u), 0x006A89AF);  // 006A89A9 call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006A89AF mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006A89B4 add esp, 0x10
    if (c.eax != c.edi) {  // 006A89B9 jz 0x006A89C0
        c.esi = c.eax + 0x4u;  // 006A89BB lea esi, [eax+0x04]
        goto loc_006A89C2;  // 006A89BE jmp 0x006A89C2
    }
    c.esi = 0u;  // 006A89C0 xor esi, esi
loc_006A89C2:
    c.eax = c.esp + 0x10u;  // 006A89C2 lea eax, [esp+0x10]
    Push(c, 0x8175D0u);  // 006A89C6 push 0x8175D0
    Push(c, c.eax);  // 006A89CB push eax
    CallAt(c, 0x0011D890, 0x006A89D1);  // 006A89CC call 0x0011D890
    c.eax = R32(c.eax);  // 006A89D1 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006A89D3 mov ecx, [esi]
    Push(c, c.eax);  // 006A89D5 push eax
    Push(c, c.ecx);  // 006A89D6 push ecx
    CallAt(c, R32(0x9221A4u), 0x006A89DD);  // 006A89D7 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 006A89DD add esp, 0x10
    Push(c, 0x8175C4u);  // 006A89E0 push 0x8175C4
    c.ecx = c.esp + 0x10u;  // 006A89E5 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006A89EE);  // 006A89E9 call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 006A89EE lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006A89F2 push ecx
    W8(c.esp + 0x44u, uint8_t(0x7u));  // 006A89F3 mov byte ptr [esp+0x44], 0x07
    CallAt(c, R32(0x92231Cu), 0x006A89FE);  // 006A89F8 call [0x0092231C]
    c.esp = c.esp + 0x4u;  // 006A89FE add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 006A8A01 lea ecx, [esp+0x0C]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006A8A05 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006A8A0E);  // 006A8A09 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006A8A0E mov eax, [0x00921F94]
    if (c.eax != c.edi) {  // 006A8A15 jz 0x006A8A1C
        c.ecx = c.eax + 0x4u;  // 006A8A17 lea ecx, [eax+0x04]
        goto loc_006A8A1E;  // 006A8A1A jmp 0x006A8A1E
    }
    c.ecx = 0u;  // 006A8A1C xor ecx, ecx
loc_006A8A1E:
    c.edx = R32(c.ecx);  // 006A8A1E mov edx, [ecx]
    c.eax = 0x64C42077u;  // 006A8A20 mov eax, 0x64C42077
    Push(c, c.eax);  // 006A8A25 push eax
    Push(c, c.ecx);  // 006A8A26 push ecx
    c.eax = c.esp;  // 006A8A27 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006A8A29 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 006A8A2D mov [eax], edx
    CallAt(c, 0x0011E570, 0x006A8A34);  // 006A8A2F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006A8A34 add esp, 0x08
    Push(c, 0x8175B8u);  // 006A8A37 push 0x8175B8
    c.ecx = c.esp + 0x14u;  // 006A8A3C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A8A45);  // 006A8A40 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 006A8A45 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006A8A49 push eax
    W8(c.esp + 0x44u, uint8_t(0x8u));  // 006A8A4A mov byte ptr [esp+0x44], 0x08
    CallAt(c, R32(0x922318u), 0x006A8A55);  // 006A8A4F call [0x00922318]
    c.esp = c.esp + 0x4u;  // 006A8A55 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 006A8A58 lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006A8A5C mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006A8A65);  // 006A8A60 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006A8A65 mov eax, [0x00921F94]
    if (c.eax != c.edi) {  // 006A8A6C jz 0x006A8A73
        c.ecx = c.eax + 0x4u;  // 006A8A6E lea ecx, [eax+0x04]
        goto loc_006A8A75;  // 006A8A71 jmp 0x006A8A75
    }
    c.ecx = 0u;  // 006A8A73 xor ecx, ecx
loc_006A8A75:
    c.eax = 0x1ECF9D8Bu;  // 006A8A75 mov eax, 0x1ECF9D8B
    Push(c, c.eax);  // 006A8A7A push eax
    Push(c, c.ecx);  // 006A8A7B push ecx
    c.ecx = R32(c.ecx);  // 006A8A7C mov ecx, [ecx]
    c.eax = c.esp;  // 006A8A7E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006A8A80 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006A8A84 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006A8A8B);  // 006A8A86 call 0x0011E570
    c.eax = R32(c.esp + 0x1Cu);  // 006A8A8B mov eax, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 006A8A8F add esp, 0x08
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 006A8A94 mov byte ptr [esp+0x40], 0x03
    if (ua != ub) {  // 006A8A99 jz 0x006A8AA4
        Push(c, c.eax);  // 006A8A9B push eax
        CallAt(c, 0x002F5E10, 0x006A8AA1);  // 006A8A9C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A8AA1 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 006A8AA4 mov eax, [esp+0x20]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 006A8AAA mov byte ptr [esp+0x40], 0x01
    if (ua != ub) {  // 006A8AAF jz 0x006A8ABA
        Push(c, c.eax);  // 006A8AB1 push eax
        CallAt(c, 0x002F5E10, 0x006A8AB7);  // 006A8AB2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A8AB7 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 006A8ABA mov eax, [esp+0x2C]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 006A8AC0 mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua != ub) {  // 006A8AC8 jz 0x006A8AD3
        Push(c, c.eax);  // 006A8ACA push eax
        CallAt(c, 0x002F5E10, 0x006A8AD0);  // 006A8ACB call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A8AD0 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 006A8AD3 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 006A8AD7 pop edi
    c.esi = Pop(c);  // 006A8AD8 pop esi
    W32(c.fs_base, c.ecx);  // 006A8AD9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A8AE0 pop ebx
    c.esp = c.esp + 0x38u;  // 006A8AE1 add esp, 0x38
    return Ret(c);  // 006A8AE4 ret
}

// BroLvl_omaha_beach_DepotScene (006AA170): calls the script interface's GScr_GetEntArray ("depot_anim6"), the script interface's GScr_GetEntArray ("depot_anim7"), the script interface's GScr_PlaySoundWithNotify ("OMA_E07L04p_HAW_NiceworkC"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("origin_depot_audio"), the script interface's GScr_PlayLoopSound ("OMA_Depot_door"), Scr_WaitTillTimeout, the script interface's GScr_StopSound, the script interface's GScr_MoveTo (2 times), the script interface's GScr_ConnectPaths (2 times), Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO ("level_completed", "building_5_squad_2"), the script interface's GScr_GetNode ("targetname", "node_hawkins_arena"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "node_kelly_arena"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "node_smith_arena"), the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("OMA_E07L04t_HAW_Thefueldr"); threads of BroLvl_omaha_beach_DepotOuterDoors, BroScr_SquadManagerSpawnSquad; in an SEH frame, its script strings released
void BroLvl_omaha_beach_DepotScene(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006AA170 push 0xFFFFFFFF
    Push(c, 0x35D276u);  // 006AA172 push 0x35D276
    c.eax = R32(c.fs_base);  // 006AA177 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006AA17D push eax
    W32(c.fs_base, c.esp);  // 006AA17E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 006AA185 sub esp, 0x24
    Push(c, c.ebx);  // 006AA188 push ebx
    Push(c, c.ebp);  // 006AA189 push ebp
    Push(c, c.esi);  // 006AA18A push esi
    Push(c, c.edi);  // 006AA18B push edi
    Push(c, 0x8177D8u);  // 006AA18C push 0x8177D8
    c.ecx = c.esp + 0x14u;  // 006AA191 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AA19A);  // 006AA195 call 0x0011EB50
    Push(c, 0x0u);  // 006AA19A push 0x00
    Push(c, 0x0u);  // 006AA19C push 0x00
    Push(c, 0x0u);  // 006AA19E push 0x00
    c.eax = c.esp + 0x1Cu;  // 006AA1A0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006AA1A4 push 0xD786B4C
    Push(c, c.eax);  // 006AA1A9 push eax
    W32(c.esp + 0x50u, 0x0u);  // 006AA1AA mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x9221C4u), 0x006AA1B8);  // 006AA1B2 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006AA1B8 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006AA1BB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006AA1BE lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 006AA1C2 mov ebp, eax
    W32(c.esp + 0x3Cu, c.edi);  // 006AA1C4 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x006AA1CD);  // 006AA1C8 call 0x0011D640
    Push(c, 0x8177CCu);  // 006AA1CD push 0x8177CC
    c.ecx = c.esp + 0x14u;  // 006AA1D2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AA1DB);  // 006AA1D6 call 0x0011EB50
    Push(c, 0x0u);  // 006AA1DB push 0x00
    Push(c, 0x0u);  // 006AA1DD push 0x00
    Push(c, 0x0u);  // 006AA1DF push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006AA1E1 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006AA1E5 push 0xD786B4C
    Push(c, c.ecx);  // 006AA1EA push ecx
    W32(c.esp + 0x50u, 0x1u);  // 006AA1EB mov dword ptr [esp+0x50], 0x01
    CallAt(c, R32(0x9221C4u), 0x006AA1F9);  // 006AA1F3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006AA1F9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006AA1FC lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 006AA200 mov [esp+0x14], eax
    W32(c.esp + 0x3Cu, c.edi);  // 006AA204 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x006AA20D);  // 006AA208 call 0x0011D640
    Push(c, 0x8177B0u);  // 006AA20D push 0x8177B0
    c.ecx = c.esp + 0x14u;  // 006AA212 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AA21B);  // 006AA216 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006AA21B mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8A0u);  // 006AA221 mov eax, [edx+0x8A0]
    Push(c, 0x0u);  // 006AA227 push 0x00
    Push(c, 0x0u);  // 006AA229 push 0x00
    c.ecx = c.esp + 0x18u;  // 006AA22B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006AA22F push ecx
    Push(c, c.eax);  // 006AA230 push eax
    W32(c.esp + 0x4Cu, 0x2u);  // 006AA231 mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x92220Cu), 0x006AA23F);  // 006AA239 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006AA23F add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006AA242 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.edi);  // 006AA246 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x006AA24F);  // 006AA24A call 0x0011D640
    Push(c, 0xCu);  // 006AA24F push 0x0C
    CallAt(c, R32(0x922928u), 0x006AA257);  // 006AA251 call [0x00922928]
    c.esi = R32(c.esp + 0x48u);  // 006AA257 mov esi, [esp+0x48]
    c.esp = c.esp + 0x4u;  // 006AA25B add esp, 0x04
    if (c.eax != 0) {  // 006AA260 jz 0x006AA274
        W32(c.eax, 0x7F5BA0u);  // 006AA262 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x69C150u);  // 006AA268 mov dword ptr [eax+0x04], 0x69C150
        W32(c.eax + 0x8u, c.esi);  // 006AA26F mov [eax+0x08], esi
        goto loc_006AA276;  // 006AA272 jmp 0x006AA276
    }
    c.eax = 0u;  // 006AA274 xor eax, eax
loc_006AA276:
    Push(c, 0x0u);  // 006AA276 push 0x00
    Push(c, c.eax);  // 006AA278 push eax
    Push(c, c.esi);  // 006AA279 push esi
    Push(c, 0x0u);  // 006AA27A push 0x00
    Push(c, 0x0u);  // 006AA27C push 0x00
    Push(c, 0x0u);  // 006AA27E push 0x00
    CallAt(c, R32(0x92216Cu), 0x006AA286);  // 006AA280 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006AA286 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006AA28B add esp, 0x18
    if (c.eax != 0) {  // 006AA290 jz 0x006AA297
        c.ecx = c.eax + 0x4u;  // 006AA292 lea ecx, [eax+0x04]
        goto loc_006AA299;  // 006AA295 jmp 0x006AA299
    }
    c.ecx = 0u;  // 006AA297 xor ecx, ecx
loc_006AA299:
    c.edx = R32(c.ecx);  // 006AA299 mov edx, [ecx]
    c.eax = 0xFB8308CAu;  // 006AA29B mov eax, 0xFB8308CA
    Push(c, c.eax);  // 006AA2A0 push eax
    Push(c, c.ecx);  // 006AA2A1 push ecx
    c.eax = c.esp;  // 006AA2A2 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 006AA2A4 mov [esp+0x4C], esp
    W32(c.eax, c.edx);  // 006AA2A8 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006AA2AF);  // 006AA2AA call 0x0011E570
    Push(c, 0x3FC00000u);  // 006AA2AF push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x006AA2B9);  // 006AA2B4 call 0x0011E4F0
    Push(c, 0xCu);  // 006AA2B9 push 0x0C
    CallAt(c, R32(0x922928u), 0x006AA2C1);  // 006AA2BB call [0x00922928]
    c.esp = c.esp + 0x10u;  // 006AA2C1 add esp, 0x10
    if (c.eax != 0) {  // 006AA2C6 jz 0x006AA2DA
        W32(c.eax, 0x7F5BA0u);  // 006AA2C8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x69C0F0u);  // 006AA2CE mov dword ptr [eax+0x04], 0x69C0F0
        W32(c.eax + 0x8u, c.esi);  // 006AA2D5 mov [eax+0x08], esi
        goto loc_006AA2DC;  // 006AA2D8 jmp 0x006AA2DC
    }
    c.eax = 0u;  // 006AA2DA xor eax, eax
loc_006AA2DC:
    Push(c, 0x0u);  // 006AA2DC push 0x00
    Push(c, c.eax);  // 006AA2DE push eax
    Push(c, c.esi);  // 006AA2DF push esi
    Push(c, 0x0u);  // 006AA2E0 push 0x00
    Push(c, 0x0u);  // 006AA2E2 push 0x00
    Push(c, 0x0u);  // 006AA2E4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006AA2EC);  // 006AA2E6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006AA2EC add esp, 0x18
    Push(c, 0x81779Cu);  // 006AA2EF push 0x81779C
    c.ecx = c.esp + 0x48u;  // 006AA2F4 lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x006AA2FD);  // 006AA2F8 call 0x0011EB50
    Push(c, 0x0u);  // 006AA2FD push 0x00
    Push(c, 0x0u);  // 006AA2FF push 0x00
    Push(c, 0x0u);  // 006AA301 push 0x00
    c.eax = c.esp + 0x50u;  // 006AA303 lea eax, [esp+0x50]
    Push(c, 0xD786B4Cu);  // 006AA307 push 0xD786B4C
    Push(c, c.eax);  // 006AA30C push eax
    W32(c.esp + 0x50u, 0x3u);  // 006AA30D mov dword ptr [esp+0x50], 0x03
    CallAt(c, R32(0x9221C4u), 0x006AA31B);  // 006AA315 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006AA31B add esp, 0x14
    c.ecx = c.esp + 0x44u;  // 006AA31E lea ecx, [esp+0x44]
    c.esi = c.eax;  // 006AA322 mov esi, eax
    W32(c.esp + 0x3Cu, c.edi);  // 006AA324 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x006AA32D);  // 006AA328 call 0x0011D640
    Push(c, 0x81778Cu);  // 006AA32D push 0x81778C
    c.ecx = c.esp + 0x48u;  // 006AA332 lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x006AA33B);  // 006AA336 call 0x0011EB50
    Push(c, 0x1u);  // 006AA33B push 0x01
    Push(c, 0x0u);  // 006AA33D push 0x00
    Push(c, 0xED36F6D2u);  // 006AA33F push 0xED36F6D2
    c.ecx = c.esp + 0x50u;  // 006AA344 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 006AA348 push ecx
    Push(c, c.esi);  // 006AA349 push esi
    W32(c.esp + 0x50u, 0x4u);  // 006AA34A mov dword ptr [esp+0x50], 0x04
    CallAt(c, R32(0x9221E4u), 0x006AA358);  // 006AA352 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 006AA358 add esp, 0x14
    c.ecx = c.esp + 0x44u;  // 006AA35B lea ecx, [esp+0x44]
    c.ebx = c.eax;  // 006AA35F mov ebx, eax
    W32(c.esp + 0x3Cu, c.edi);  // 006AA361 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x006AA36A);  // 006AA365 call 0x0011D640
    c.eax = 0xED36F6D2u;  // 006AA36A mov eax, 0xED36F6D2
    Push(c, 0x3F800000u);  // 006AA36F push 0x3F800000
    Push(c, c.eax);  // 006AA374 push eax
    Push(c, c.ecx);  // 006AA375 push ecx
    c.eax = c.esp;  // 006AA376 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 006AA378 mov [esp+0x50], esp
    W32(c.eax, c.esi);  // 006AA37C mov [eax], esi
    CallAt(c, 0x0011E5E0, 0x006AA383);  // 006AA37E call 0x0011E5E0
    Push(c, c.ebx);  // 006AA383 push ebx
    CallAt(c, R32(0x9221ECu), 0x006AA38A);  // 006AA384 call [0x009221EC]
    LoadSS(c, 0, R32(0x817788u));  // 006AA38A movss xmm0, dword ptr [0x00817788]
    Push(c, 0x3F000000u);  // 006AA392 push 0x3F000000
    Push(c, 0x3F000000u);  // 006AA397 push 0x3F000000
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006AA39C movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x817784u));  // 006AA3A2 movss xmm0, dword ptr [0x00817784]
    Push(c, 0x40C00000u);  // 006AA3AA push 0x40C00000
    c.edx = c.esp + 0x44u;  // 006AA3AF lea edx, [esp+0x44]
    Push(c, c.edx);  // 006AA3B3 push edx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006AA3B4 movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x83EB8Cu));  // 006AA3BA movss xmm0, dword ptr [0x0083EB8C]
    Push(c, c.ebp);  // 006AA3C2 push ebp
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006AA3C3 movss [esp+0x54], xmm0
    CallAt(c, R32(0x922794u), 0x006AA3CF);  // 006AA3C9 call [0x00922794]
    LoadSS(c, 0, R32(0x817788u));  // 006AA3CF movss xmm0, dword ptr [0x00817788]
    c.esi = R32(c.esp + 0x38u);  // 006AA3D7 mov esi, [esp+0x38]
    Push(c, 0x3F000000u);  // 006AA3DB push 0x3F000000
    Push(c, 0x3F000000u);  // 006AA3E0 push 0x3F000000
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006AA3E5 movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(0x817780u));  // 006AA3EB movss xmm0, dword ptr [0x00817780]
    Push(c, 0x40C00000u);  // 006AA3F3 push 0x40C00000
    c.eax = c.esp + 0x58u;  // 006AA3F8 lea eax, [esp+0x58]
    Push(c, c.eax);  // 006AA3FC push eax
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 006AA3FD movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(0x83EB8Cu));  // 006AA403 movss xmm0, dword ptr [0x0083EB8C]
    Push(c, c.esi);  // 006AA40B push esi
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 006AA40C movss [esp+0x68], xmm0
    CallAt(c, R32(0x922794u), 0x006AA418);  // 006AA412 call [0x00922794]
    Push(c, c.ebp);  // 006AA418 push ebp
    CallAt(c, R32(0x922574u), 0x006AA41F);  // 006AA419 call [0x00922574]
    Push(c, c.esi);  // 006AA41F push esi
    CallAt(c, R32(0x922574u), 0x006AA426);  // 006AA420 call [0x00922574]
    c.eax = R32(0x921F94u);  // 006AA426 mov eax, [0x00921F94]
    c.esp = c.esp + 0x40u;  // 006AA42B add esp, 0x40
    if (c.eax != 0) {  // 006AA430 jz 0x006AA437
        c.ebp = c.eax + 0x4u;  // 006AA432 lea ebp, [eax+0x04]
        goto loc_006AA439;  // 006AA435 jmp 0x006AA439
    }
    c.ebp = 0u;  // 006AA437 xor ebp, ebp
loc_006AA439:
    Push(c, 0x817770u);  // 006AA439 push 0x817770
    c.ecx = c.esp + 0x24u;  // 006AA43E lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006AA447);  // 006AA442 call 0x0011EB50
    c.esi = c.eax;  // 006AA447 mov esi, eax
    c.ebx = 0x5u;  // 006AA449 mov ebx, 0x05
    Push(c, 0x81775Cu);  // 006AA44E push 0x81775C
    c.ecx = c.esp + 0x20u;  // 006AA453 lea ecx, [esp+0x20]
    W32(c.esp + 0x40u, c.ebx);  // 006AA457 mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x006AA460);  // 006AA45B call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 006AA460 mov ecx, [0x00921F94]
    LoadSS(c, 0, R32(0x7BD0C8u));  // 006AA466 movss xmm0, dword ptr [0x007BD0C8]
    c.ecx = c.ecx + 0x9B8u;  // 006AA46E add ecx, 0x9B8
    Push(c, c.ecx);  // 006AA474 push ecx
    c.edx = c.esp + 0x48u;  // 006AA475 lea edx, [esp+0x48]
    Push(c, c.edx);  // 006AA479 push edx
    Push(c, c.esi);  // 006AA47A push esi
    c.ecx = c.esp + 0x20u;  // 006AA47B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006AA47F push ecx
    c.edx = c.esp + 0x20u;  // 006AA480 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006AA484 push edx
    Push(c, c.eax);  // 006AA485 push eax
    Push(c, c.ecx);  // 006AA486 push ecx
    c.ecx = R32(c.ebp);  // 006AA487 mov ecx, [ebp]
    c.eax = c.esp;  // 006AA48A mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006AA48C mov [esp+0x40], esp
    Push(c, 0x14C5A0u);  // 006AA490 push 0x14C5A0
    c.esi = 0u;  // 006AA495 xor esi, esi
    Push(c, c.esi);  // 006AA497 push esi
    Push(c, c.esi);  // 006AA498 push esi
    Push(c, c.esi);  // 006AA499 push esi
    Push(c, c.esi);  // 006AA49A push esi
    W8(c.esp + 0x6Cu, uint8_t(0x6u));  // 006AA49B mov byte ptr [esp+0x6C], 0x06
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 006AA4A0 movss [esp+0x74], xmm0
    W32(c.esp + 0x44u, 0x4u);  // 006AA4A6 mov dword ptr [esp+0x44], 0x04
    W32(c.esp + 0x40u, 0x2u);  // 006AA4AE mov dword ptr [esp+0x40], 0x02
    W32(c.eax, c.ecx);  // 006AA4B6 mov [eax], ecx
    CallAt(c, 0x00660320, 0x006AA4BD);  // 006AA4B8 call 0x00660320
    c.esp = c.esp + 0x30u;  // 006AA4BD add esp, 0x30
    c.ecx = c.esp + 0x1Cu;  // 006AA4C0 lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006AA4C4 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006AA4CD);  // 006AA4C8 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 006AA4CD lea ecx, [esp+0x20]
    W32(c.esp + 0x3Cu, c.edi);  // 006AA4D1 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x006AA4DA);  // 006AA4D5 call 0x0011D640
    Push(c, 0x82DDA8u);  // 006AA4DA push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006AA4DF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006AA4E8);  // 006AA4E3 call 0x0011EB50
    c.ebx = 0x7u;  // 006AA4E8 mov ebx, 0x07
    Push(c, 0x817748u);  // 006AA4ED push 0x817748
    c.ecx = c.esp + 0x14u;  // 006AA4F2 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.ebx);  // 006AA4F6 mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x006AA4FF);  // 006AA4FA call 0x0011EB50
    Push(c, c.esi);  // 006AA4FF push esi
    Push(c, c.esi);  // 006AA500 push esi
    c.edx = c.esp + 0x1Cu;  // 006AA501 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006AA505 push edx
    c.eax = c.esp + 0x1Cu;  // 006AA506 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006AA50A push eax
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 006AA50B mov byte ptr [esp+0x4C], 0x08
    CallAt(c, R32(0x9221CCu), 0x006AA516);  // 006AA510 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006AA516 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x44u, c.eax);  // 006AA51B mov [esp+0x44], eax
    if (ua == ub) {  // 006AA51F jnz 0x006AA525
        W32(c.esp + 0x44u, c.esi);  // 006AA521 mov [esp+0x44], esi
    }
    c.ecx = R32(0x921F94u);  // 006AA525 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x968u);  // 006AA52B mov eax, [ecx+0x968]
    c.edx = c.esp + 0x44u;  // 006AA531 lea edx, [esp+0x44]
    Push(c, c.edx);  // 006AA535 push edx
    Push(c, c.eax);  // 006AA536 push eax
    CallAt(c, R32(0x922688u), 0x006AA53D);  // 006AA537 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006AA53D add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006AA540 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006AA544 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006AA54D);  // 006AA548 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006AA54D lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.edi);  // 006AA551 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x006AA55A);  // 006AA555 call 0x0011D640
    Push(c, 0x82DDA8u);  // 006AA55A push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006AA55F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AA568);  // 006AA563 call 0x0011EB50
    c.ebx = 0x9u;  // 006AA568 mov ebx, 0x09
    Push(c, 0x817734u);  // 006AA56D push 0x817734
    c.ecx = c.esp + 0x18u;  // 006AA572 lea ecx, [esp+0x18]
    W32(c.esp + 0x40u, c.ebx);  // 006AA576 mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x006AA57F);  // 006AA57A call 0x0011EB50
    Push(c, c.esi);  // 006AA57F push esi
    Push(c, c.esi);  // 006AA580 push esi
    c.eax = c.esp + 0x18u;  // 006AA581 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006AA585 push eax
    c.ecx = c.esp + 0x20u;  // 006AA586 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006AA58A push ecx
    W8(c.esp + 0x4Cu, uint8_t(0xAu));  // 006AA58B mov byte ptr [esp+0x4C], 0x0A
    CallAt(c, R32(0x9221CCu), 0x006AA596);  // 006AA590 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006AA596 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x44u, c.eax);  // 006AA59B mov [esp+0x44], eax
    if (ua == ub) {  // 006AA59F jnz 0x006AA5A5
        W32(c.esp + 0x44u, c.esi);  // 006AA5A1 mov [esp+0x44], esi
    }
    c.edx = R32(0x921F94u);  // 006AA5A5 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x840u);  // 006AA5AB mov eax, [edx+0x840]
    c.ecx = c.esp + 0x44u;  // 006AA5B1 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 006AA5B5 push ecx
    Push(c, c.eax);  // 006AA5B6 push eax
    CallAt(c, R32(0x922688u), 0x006AA5BD);  // 006AA5B7 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006AA5BD add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006AA5C0 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006AA5C4 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006AA5CD);  // 006AA5C8 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006AA5CD lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.edi);  // 006AA5D1 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x006AA5DA);  // 006AA5D5 call 0x0011D640
    Push(c, 0x82DDA8u);  // 006AA5DA push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006AA5DF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006AA5E8);  // 006AA5E3 call 0x0011EB50
    c.ebx = 0xBu;  // 006AA5E8 mov ebx, 0x0B
    Push(c, 0x817720u);  // 006AA5ED push 0x817720
    c.ecx = c.esp + 0x18u;  // 006AA5F2 lea ecx, [esp+0x18]
    W32(c.esp + 0x40u, c.ebx);  // 006AA5F6 mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x006AA5FF);  // 006AA5FA call 0x0011EB50
    Push(c, c.esi);  // 006AA5FF push esi
    Push(c, c.esi);  // 006AA600 push esi
    c.edx = c.esp + 0x18u;  // 006AA601 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006AA605 push edx
    c.eax = c.esp + 0x20u;  // 006AA606 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006AA60A push eax
    W8(c.esp + 0x4Cu, uint8_t(0xCu));  // 006AA60B mov byte ptr [esp+0x4C], 0x0C
    CallAt(c, R32(0x9221CCu), 0x006AA616);  // 006AA610 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006AA616 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x44u, c.eax);  // 006AA61B mov [esp+0x44], eax
    if (ua == ub) {  // 006AA61F jnz 0x006AA625
        W32(c.esp + 0x44u, c.esi);  // 006AA621 mov [esp+0x44], esi
    }
    c.ecx = R32(0x921F94u);  // 006AA625 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x8A0u);  // 006AA62B mov eax, [ecx+0x8A0]
    c.edx = c.esp + 0x44u;  // 006AA631 lea edx, [esp+0x44]
    Push(c, c.edx);  // 006AA635 push edx
    Push(c, c.eax);  // 006AA636 push eax
    CallAt(c, R32(0x922688u), 0x006AA63D);  // 006AA637 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006AA63D add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006AA640 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006AA644 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006AA64D);  // 006AA648 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006AA64D lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.edi);  // 006AA651 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x006AA65A);  // 006AA655 call 0x0011D640
    Push(c, 0x40000000u);  // 006AA65A push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006AA664);  // 006AA65F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006AA664 add esp, 0x04
    Push(c, 0x817704u);  // 006AA667 push 0x817704
    c.ecx = c.esp + 0x1Cu;  // 006AA66C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006AA675);  // 006AA670 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006AA675 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x8A0u);  // 006AA67A mov eax, [eax+0x8A0]
    Push(c, c.esi);  // 006AA680 push esi
    Push(c, c.esi);  // 006AA681 push esi
    c.ecx = c.esp + 0x20u;  // 006AA682 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006AA686 push ecx
    Push(c, c.eax);  // 006AA687 push eax
    W32(c.esp + 0x4Cu, 0xDu);  // 006AA688 mov dword ptr [esp+0x4C], 0x0D
    CallAt(c, R32(0x92220Cu), 0x006AA696);  // 006AA690 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006AA696 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 006AA699 lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.edi);  // 006AA69D mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x006AA6A6);  // 006AA6A1 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 006AA6A6 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 006AA6AA pop edi
    c.esi = Pop(c);  // 006AA6AB pop esi
    c.ebp = Pop(c);  // 006AA6AC pop ebp
    W32(c.fs_base, c.ecx);  // 006AA6AD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006AA6B4 pop ebx
    c.esp = c.esp + 0x30u;  // 006AA6B5 add esp, 0x30
    return Ret(c);  // 006AA6B8 ret
}

// BroLvl_omaha_beach_First88MortarThrow (006ADEF0): calls the script interface's GScr_GetEntArray ("explosion_88_0"), the script interface's GScr_GetEntArray ("first_88"), the script interface's GScr_FindZone ("omaha_beach_zone10"), the script interface's ScrEnt_GetOrigin ("o_mil_mortarshell", "tag_weapon_left"), the script interface's GScr_AnimScriptedNoNotify, BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0, the script interface's GScr_DetachEx ("attach"), the script interface's GScr_GetEntArray ("mortar_to_throw"), the script interface's GScr_Delete, the script interface's ScrIface_Alloc, the script interface's GScr_Attach ("detach"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySound ("end", "rocket_generic"), Scr_Wait, the script interface's GScr_PlaySound ("vehicle_explode"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, the script interface's GScr_SetModel ("flak88_d1"), Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_omaha_beach_First88MortarShell; in an SEH frame, its script strings released
void BroLvl_omaha_beach_First88MortarThrow(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006ADEF0 push 0xFFFFFFFF
    Push(c, 0x35D70Eu);  // 006ADEF2 push 0x35D70E
    c.eax = R32(c.fs_base);  // 006ADEF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006ADEFD push eax
    W32(c.fs_base, c.esp);  // 006ADEFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 006ADF05 sub esp, 0x3C
    Push(c, c.ebx);  // 006ADF08 push ebx
    Push(c, c.ebp);  // 006ADF09 push ebp
    Push(c, c.esi);  // 006ADF0A push esi
    Push(c, c.edi);  // 006ADF0B push edi
    Push(c, 0x817BA0u);  // 006ADF0C push 0x817BA0
    c.ecx = c.esp + 0x20u;  // 006ADF11 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006ADF1A);  // 006ADF15 call 0x0011EB50
    Push(c, 0x0u);  // 006ADF1A push 0x00
    Push(c, 0x0u);  // 006ADF1C push 0x00
    Push(c, 0x0u);  // 006ADF1E push 0x00
    c.eax = c.esp + 0x28u;  // 006ADF20 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 006ADF24 push 0xD786B4C
    Push(c, c.eax);  // 006ADF29 push eax
    W32(c.esp + 0x68u, 0x0u);  // 006ADF2A mov dword ptr [esp+0x68], 0x00
    CallAt(c, R32(0x9221C4u), 0x006ADF38);  // 006ADF32 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006ADF38 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006ADF3B add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 006ADF3E lea ecx, [esp+0x1C]
    c.ebx = c.eax;  // 006ADF42 mov ebx, eax
    W32(c.esp + 0x54u, c.esi);  // 006ADF44 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x006ADF4D);  // 006ADF48 call 0x0011D640
    Push(c, 0x817B94u);  // 006ADF4D push 0x817B94
    c.ecx = c.esp + 0x20u;  // 006ADF52 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006ADF5B);  // 006ADF56 call 0x0011EB50
    Push(c, 0x0u);  // 006ADF5B push 0x00
    Push(c, 0x0u);  // 006ADF5D push 0x00
    Push(c, 0x0u);  // 006ADF5F push 0x00
    c.ecx = c.esp + 0x28u;  // 006ADF61 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 006ADF65 push 0xD786B4C
    Push(c, c.ecx);  // 006ADF6A push ecx
    W32(c.esp + 0x68u, 0x1u);  // 006ADF6B mov dword ptr [esp+0x68], 0x01
    CallAt(c, R32(0x9221C4u), 0x006ADF79);  // 006ADF73 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006ADF79 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 006ADF7C lea ecx, [esp+0x1C]
    W32(c.esp + 0x20u, c.eax);  // 006ADF80 mov [esp+0x20], eax
    W32(c.esp + 0x54u, c.esi);  // 006ADF84 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x006ADF8D);  // 006ADF88 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 006ADF8D xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x7FEA8Cu));  // 006ADF90 movss xmm1, dword ptr [0x007FEA8C]
    Push(c, 0x0u);  // 006ADF98 push 0x00
    c.ecx = c.esp + 0x14u;  // 006ADF9A lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006ADF9E movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 006ADFA4 movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006ADFAA movss [esp+0x34], xmm0
    CallAt(c, 0x0011D5D0, 0x006ADFB5);  // 006ADFB0 call 0x0011D5D0
    Push(c, 0x8164CCu);  // 006ADFB5 push 0x8164CC
    c.ecx = c.esp + 0x20u;  // 006ADFBA lea ecx, [esp+0x20]
    W32(c.esp + 0x58u, 0x2u);  // 006ADFBE mov dword ptr [esp+0x58], 0x02
    CallAt(c, 0x0011EB50, 0x006ADFCB);  // 006ADFC6 call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 006ADFCB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006ADFCF push edx
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 006ADFD0 mov byte ptr [esp+0x58], 0x03
    CallAt(c, R32(0x922494u), 0x006ADFDB);  // 006ADFD5 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 006ADFDB add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 006ADFDE lea ecx, [esp+0x1C]
    c.edi = c.eax;  // 006ADFE2 mov edi, eax
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006ADFE4 mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x006ADFEE);  // 006ADFE9 call 0x0011D640
    Push(c, 0x8161F8u);  // 006ADFEE push 0x8161F8
    c.ecx = c.esp + 0x1Cu;  // 006ADFF3 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006ADFFC);  // 006ADFF7 call 0x0011EB50
    Push(c, 0x831E28u);  // 006ADFFC push 0x831E28
    c.ecx = c.esp + 0x18u;  // 006AE001 lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 006AE005 mov byte ptr [esp+0x58], 0x04
    CallAt(c, 0x0011EB50, 0x006AE00F);  // 006AE00A call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006AE00F mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x854u);  // 006AE014 mov ecx, [eax+0x854]
    Push(c, c.ecx);  // 006AE01A push ecx
    c.edx = c.esp + 0x44u;  // 006AE01B lea edx, [esp+0x44]
    Push(c, c.edx);  // 006AE01F push edx
    W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 006AE020 mov byte ptr [esp+0x5C], 0x05
    CallAt(c, R32(0x922B20u), 0x006AE02B);  // 006AE025 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006AE02B mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 006AE02D mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006AE031 mov edx, [eax+0x04]
    c.ecx = R32(0x921F94u);  // 006AE034 mov ecx, [0x00921F94]
    W32(c.esp + 0x40u, c.edx);  // 006AE03A mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 006AE03E mov eax, [eax+0x08]
    c.edx = R32(0x8CAB80u);  // 006AE041 mov edx, [0x008CAB80]
    Push(c, c.edx);  // 006AE047 push edx
    W32(c.esp + 0x48u, c.eax);  // 006AE048 mov [esp+0x48], eax
    c.eax = R32(c.ecx + 0x854u);  // 006AE04C mov eax, [ecx+0x854]
    c.ecx = c.esp + 0x34u;  // 006AE052 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006AE056 push ecx
    c.edx = c.esp + 0x44u;  // 006AE057 lea edx, [esp+0x44]
    Push(c, c.edx);  // 006AE05B push edx
    Push(c, 0x3DF3E40u);  // 006AE05C push 0x3DF3E40
    Push(c, c.eax);  // 006AE061 push eax
    CallAt(c, R32(0x9224C0u), 0x006AE068);  // 006AE062 call [0x009224C0]
    c.esp = c.esp + 0x1Cu;  // 006AE068 add esp, 0x1C
    c.ebp = 0x3DF3E40u;  // 006AE06B mov ebp, 0x3DF3E40
loc_006AE070:
    c.eax = c.esp + 0x10u;  // 006AE070 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006AE074 push eax
    Push(c, c.ebp);  // 006AE075 push ebp
    Push(c, c.ecx);  // 006AE076 push ecx
    c.ecx = R32(0x921F94u);  // 006AE077 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x854u);  // 006AE07D mov edx, [ecx+0x854]
    c.eax = c.esp;  // 006AE083 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006AE085 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 006AE089 mov [eax], edx
    CallAt(c, 0x004B14F0, 0x006AE090);  // 006AE08B call 0x004B14F0
    c.eax = R32(c.esp + 0x1Cu);  // 006AE090 mov eax, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 006AE094 add esp, 0x0C
    if (c.eax == 0) goto loc_006AE070;  // 006AE099 jz 0x006AE070
    c.eax = c.esp + 0x10u;  // 006AE09B lea eax, [esp+0x10]
    Push(c, 0x800B14u);  // 006AE09F push 0x800B14
    Push(c, c.eax);  // 006AE0A4 push eax
    CallAt(c, 0x0011D7C0, 0x006AE0AA);  // 006AE0A5 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006AE0AA add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006AE14E;  // 006AE0AF jz 0x006AE14E
    c.ecx = R32(0x921F94u);  // 006AE0B5 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x854u);  // 006AE0BB mov eax, [ecx+0x854]
    Push(c, c.edi);  // 006AE0C1 push edi
    c.edx = c.esp + 0x18u;  // 006AE0C2 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006AE0C6 push edx
    c.ecx = c.esp + 0x20u;  // 006AE0C7 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006AE0CB push ecx
    Push(c, c.eax);  // 006AE0CC push eax
    CallAt(c, R32(0x9224D0u), 0x006AE0D3);  // 006AE0CD call [0x009224D0]
    c.esp = c.esp + 0x10u;  // 006AE0D3 add esp, 0x10
    Push(c, 0x817B84u);  // 006AE0D6 push 0x817B84
    c.ecx = c.esp + 0x20u;  // 006AE0DB lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006AE0E4);  // 006AE0DF call 0x0011EB50
    Push(c, 0x0u);  // 006AE0E4 push 0x00
    Push(c, 0x0u);  // 006AE0E6 push 0x00
    Push(c, 0x0u);  // 006AE0E8 push 0x00
    c.edx = c.esp + 0x28u;  // 006AE0EA lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 006AE0EE push 0xD786B4C
    Push(c, c.edx);  // 006AE0F3 push edx
    W8(c.esp + 0x68u, uint8_t(0x6u));  // 006AE0F4 mov byte ptr [esp+0x68], 0x06
    CallAt(c, R32(0x9221C4u), 0x006AE0FF);  // 006AE0F9 call [0x009221C4]
    Push(c, c.eax);  // 006AE0FF push eax
    CallAt(c, R32(0x922540u), 0x006AE106);  // 006AE100 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 006AE106 add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 006AE109 lea ecx, [esp+0x1C]
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 006AE10D mov byte ptr [esp+0x54], 0x05
    CallAt(c, 0x0011D640, 0x006AE117);  // 006AE112 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006AE117 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006AE11E jz 0x006AE125
        c.eax = c.eax + 0x4u;  // 006AE120 add eax, 0x04
        goto loc_006AE127;  // 006AE123 jmp 0x006AE127
    }
    c.eax = 0u;  // 006AE125 xor eax, eax
loc_006AE127:
    c.esi = R32(c.eax);  // 006AE127 mov esi, [eax]
    Push(c, 0xCu);  // 006AE129 push 0x0C
    CallAt(c, R32(0x922928u), 0x006AE131);  // 006AE12B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006AE131 add esp, 0x04
    if (c.eax == 0) goto loc_006AE1BC;  // 006AE136 jz 0x006AE1BC
    W32(c.eax, 0x7F5BA0u);  // 006AE13C mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x692630u);  // 006AE142 mov dword ptr [eax+0x04], 0x692630
    W32(c.eax + 0x8u, c.esi);  // 006AE149 mov [eax+0x08], esi
    goto loc_006AE1BE;  // 006AE14C jmp 0x006AE1BE
loc_006AE14E:
    c.eax = R32(c.esp + 0x10u);  // 006AE14E mov eax, [esp+0x10]
    if (c.eax == 0) goto loc_006AE070;  // 006AE154 jz 0x006AE070
    c.eax = c.esp + 0x10u;  // 006AE15A lea eax, [esp+0x10]
    Push(c, 0x800B1Cu);  // 006AE15E push 0x800B1C
    Push(c, c.eax);  // 006AE163 push eax
    CallAt(c, 0x0011D7C0, 0x006AE169);  // 006AE164 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006AE169 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006AE1D6;  // 006AE16E jz 0x006AE1D6
    c.eax = R32(0x921F94u);  // 006AE170 mov eax, [0x00921F94]
    c.ecx = c.esp + 0x14u;  // 006AE175 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006AE179 push ecx
    c.ecx = R32(c.eax + 0x854u);  // 006AE17A mov ecx, [eax+0x854]
    c.edx = c.esp + 0x1Cu;  // 006AE180 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006AE184 push edx
    Push(c, c.ecx);  // 006AE185 push ecx
    CallAt(c, R32(0x9224D8u), 0x006AE18C);  // 006AE186 call [0x009224D8]
    c.edx = R32(0x921F94u);  // 006AE18C mov edx, [0x00921F94]
    c.esi = R32(c.edx + 0x854u);  // 006AE192 mov esi, [edx+0x854]
    Push(c, 0x10u);  // 006AE198 push 0x10
    CallAt(c, R32(0x922928u), 0x006AE1A0);  // 006AE19A call [0x00922928]
    c.esp = c.esp + 0x10u;  // 006AE1A0 add esp, 0x10
    if (c.eax == 0) goto loc_006AE1BC;  // 006AE1A5 jz 0x006AE1BC
    W32(c.eax, 0x808BF4u);  // 006AE1A7 mov dword ptr [eax], 0x808BF4
    W32(c.eax + 0x4u, 0x698A00u);  // 006AE1AD mov dword ptr [eax+0x04], 0x698A00
    W32(c.eax + 0x8u, c.esi);  // 006AE1B4 mov [eax+0x08], esi
    W32(c.eax + 0xCu, c.edi);  // 006AE1B7 mov [eax+0x0C], edi
    goto loc_006AE1BE;  // 006AE1BA jmp 0x006AE1BE
loc_006AE1BC:
    c.eax = 0u;  // 006AE1BC xor eax, eax
loc_006AE1BE:
    Push(c, 0x0u);  // 006AE1BE push 0x00
    Push(c, c.eax);  // 006AE1C0 push eax
    Push(c, c.esi);  // 006AE1C1 push esi
    Push(c, 0x0u);  // 006AE1C2 push 0x00
    Push(c, 0x0u);  // 006AE1C4 push 0x00
    Push(c, 0x0u);  // 006AE1C6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006AE1CE);  // 006AE1C8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006AE1CE add esp, 0x18
    goto loc_006AE070;  // 006AE1D1 jmp 0x006AE070
loc_006AE1D6:
    c.eax = R32(c.esp + 0x10u);  // 006AE1D6 mov eax, [esp+0x10]
    if (c.eax == 0) goto loc_006AE070;  // 006AE1DC jz 0x006AE070
    c.eax = c.esp + 0x10u;  // 006AE1E2 lea eax, [esp+0x10]
    Push(c, 0x832B28u);  // 006AE1E6 push 0x832B28
    Push(c, c.eax);  // 006AE1EB push eax
    CallAt(c, 0x0011D7C0, 0x006AE1F1);  // 006AE1EC call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006AE1F1 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006AE070;  // 006AE1F6 jz 0x006AE070
    Push(c, 0x815DC0u);  // 006AE1FC push 0x815DC0
    c.ecx = c.esp + 0x20u;  // 006AE201 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006AE20A);  // 006AE205 call 0x0011EB50
    Push(c, 0x0u);  // 006AE20A push 0x00
    Push(c, 0x0u);  // 006AE20C push 0x00
    Push(c, 0x0u);  // 006AE20E push 0x00
    c.ecx = c.esp + 0x28u;  // 006AE210 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006AE214 push ecx
    Push(c, c.ebx);  // 006AE215 push ebx
    W8(c.esp + 0x68u, uint8_t(0x7u));  // 006AE216 mov byte ptr [esp+0x68], 0x07
    CallAt(c, R32(0x9221DCu), 0x006AE221);  // 006AE21B call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006AE221 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 006AE224 lea ecx, [esp+0x1C]
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 006AE228 mov byte ptr [esp+0x54], 0x05
    CallAt(c, 0x0011D640, 0x006AE232);  // 006AE22D call 0x0011D640
    Push(c, 0x3ECCCCCDu);  // 006AE232 push 0x3ECCCCCD
    CallAt(c, 0x0011E4F0, 0x006AE23C);  // 006AE237 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006AE23C add esp, 0x04
    Push(c, 0x7F4E40u);  // 006AE23F push 0x7F4E40
    c.ecx = c.esp + 0x20u;  // 006AE244 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006AE24D);  // 006AE248 call 0x0011EB50
    Push(c, 0x0u);  // 006AE24D push 0x00
    Push(c, 0x0u);  // 006AE24F push 0x00
    Push(c, 0x0u);  // 006AE251 push 0x00
    c.edx = c.esp + 0x28u;  // 006AE253 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006AE257 push edx
    Push(c, c.ebx);  // 006AE258 push ebx
    W8(c.esp + 0x68u, uint8_t(0x8u));  // 006AE259 mov byte ptr [esp+0x68], 0x08
    CallAt(c, R32(0x9221DCu), 0x006AE264);  // 006AE25E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006AE264 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 006AE267 lea ecx, [esp+0x1C]
    c.ebp = c.eax;  // 006AE26B mov ebp, eax
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 006AE26D mov byte ptr [esp+0x54], 0x05
    CallAt(c, 0x0011D640, 0x006AE277);  // 006AE272 call 0x0011D640
    c.eax = c.esp + 0x40u;  // 006AE277 lea eax, [esp+0x40]
    Push(c, c.ebx);  // 006AE27B push ebx
    Push(c, c.eax);  // 006AE27C push eax
    CallAt(c, R32(0x922B20u), 0x006AE283);  // 006AE27D call [0x00922B20]
    c.ecx = R32(c.eax);  // 006AE283 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 006AE285 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006AE289 mov edx, [eax+0x04]
    Push(c, 0x450CA000u);  // 006AE28C push 0x450CA000
    c.ecx = c.esp + 0x40u;  // 006AE291 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006AE295 push ecx
    W32(c.esp + 0x48u, c.edx);  // 006AE296 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 006AE29A mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 006AE29D push 0x40000000
    Push(c, 0x3E851EB8u);  // 006AE2A2 push 0x3E851EB8
    W32(c.esp + 0x54u, c.eax);  // 006AE2A7 mov [esp+0x54], eax
    CallAt(c, R32(0x922444u), 0x006AE2B1);  // 006AE2AB call [0x00922444]
    c.edx = c.esp + 0x58u;  // 006AE2B1 lea edx, [esp+0x58]
    Push(c, c.ebx);  // 006AE2B5 push ebx
    Push(c, c.edx);  // 006AE2B6 push edx
    CallAt(c, R32(0x922B20u), 0x006AE2BD);  // 006AE2B7 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006AE2BD mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 006AE2BF mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 006AE2C3 mov edx, [eax+0x04]
    Push(c, 0x42C80000u);  // 006AE2C6 push 0x42C80000
    Push(c, 0x43FA0000u);  // 006AE2CB push 0x43FA0000
    W32(c.esp + 0x60u, c.edx);  // 006AE2D0 mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 006AE2D4 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x5Cu;  // 006AE2D7 lea ecx, [esp+0x5C]
    Push(c, 0x43A00000u);  // 006AE2DB push 0x43A00000
    Push(c, c.ecx);  // 006AE2E0 push ecx
    W32(c.esp + 0x6Cu, c.eax);  // 006AE2E1 mov [esp+0x6C], eax
    CallAt(c, R32(0x922428u), 0x006AE2EB);  // 006AE2E5 call [0x00922428]
    c.esp = c.esp + 0x30u;  // 006AE2EB add esp, 0x30
    Push(c, 0x7FDE28u);  // 006AE2EE push 0x7FDE28
    c.ecx = c.esp + 0x20u;  // 006AE2F3 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006AE2FC);  // 006AE2F7 call 0x0011EB50
    c.eax = R32(c.esp + 0x20u);  // 006AE2FC mov eax, [esp+0x20]
    Push(c, c.edi);  // 006AE300 push edi
    c.edx = c.esp + 0x20u;  // 006AE301 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006AE305 push edx
    Push(c, c.eax);  // 006AE306 push eax
    W8(c.esp + 0x60u, uint8_t(0x9u));  // 006AE307 mov byte ptr [esp+0x60], 0x09
    CallAt(c, R32(0x922548u), 0x006AE312);  // 006AE30C call [0x00922548]
    c.esp = c.esp + 0xCu;  // 006AE312 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 006AE315 lea ecx, [esp+0x1C]
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 006AE319 mov byte ptr [esp+0x54], 0x05
    CallAt(c, 0x0011D640, 0x006AE323);  // 006AE31E call 0x0011D640
    Push(c, 0x3F000000u);  // 006AE323 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006AE32D);  // 006AE328 call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 006AE32D mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006AE332 add esp, 0x04
    if (c.eax != 0) {  // 006AE337 jz 0x006AE33E
        c.eax = c.eax + 0x4u;  // 006AE339 add eax, 0x04
        goto loc_006AE340;  // 006AE33C jmp 0x006AE340
    }
    c.eax = 0u;  // 006AE33E xor eax, eax
loc_006AE340:
    c.esi = R32(c.eax);  // 006AE340 mov esi, [eax]
    Push(c, 0x10u);  // 006AE342 push 0x10
    CallAt(c, R32(0x922928u), 0x006AE34A);  // 006AE344 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006AE34A add esp, 0x04
    if (c.eax != 0) {  // 006AE34F jz 0x006AE366
        W32(c.eax, 0x7F4A1Cu);  // 006AE351 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x6926B0u);  // 006AE357 mov dword ptr [eax+0x04], 0x6926B0
        W32(c.eax + 0x8u, c.esi);  // 006AE35E mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 006AE361 mov [eax+0x0C], ebp
        goto loc_006AE368;  // 006AE364 jmp 0x006AE368
    }
    c.eax = 0u;  // 006AE366 xor eax, eax
loc_006AE368:
    Push(c, 0x0u);  // 006AE368 push 0x00
    Push(c, c.eax);  // 006AE36A push eax
    Push(c, c.esi);  // 006AE36B push esi
    Push(c, 0x0u);  // 006AE36C push 0x00
    Push(c, 0x0u);  // 006AE36E push 0x00
    Push(c, 0x0u);  // 006AE370 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006AE378);  // 006AE372 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006AE378 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 006AE37B lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 006AE37F mov byte ptr [esp+0x54], 0x04
    CallAt(c, 0x0011D640, 0x006AE389);  // 006AE384 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006AE389 lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 006AE38D mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x006AE397);  // 006AE392 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006AE397 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 006AE39B mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006AE3A8);  // 006AE3A3 call 0x0011D640
    c.ecx = R32(c.esp + 0x4Cu);  // 006AE3A8 mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 006AE3AC pop edi
    c.esi = Pop(c);  // 006AE3AD pop esi
    c.ebp = Pop(c);  // 006AE3AE pop ebp
    W32(c.fs_base, c.ecx);  // 006AE3AF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006AE3B6 pop ebx
    c.esp = c.esp + 0x48u;  // 006AE3B7 add esp, 0x48
    return Ret(c);  // 006AE3BA ret
}

// BroLvl_omaha_beach_AntiTankGun (006B2920): calls the script interface's GScr_GetEntArray ("anti_tank_start"), ScrWait_NotifyName ("trigger"), Scr_GetEntArray ("anti_tank_guards"), BroScr_ArrayThread, the script interface's GScr_GetEntArray ("near_antitank_gun"), Scr_GetEntArray ("anti_tank_gun"), Scr_Wait, ScrWait_NotifyName ("trigger"), ScrCall_SendGameMessageBoldCStr_LIBEATOR, DynArray_Resize, the script interface's Ent_ClearFlag400, Scr_Wait, ScrCall_SendGameMessageBoldCStr_LIBEATOR ("Gun Blown!!!"), DynArray_Resize ("artillery_generic"), the script interface's GScr_PlaySound, Scr_Wait, DynArray_Resize, the script interface's GScr_Delete, Scr_HashName ("objective_complete_7"), the script interface's Scr_QueueNotify, Scr_Wait, the script interface's GScr_GetEntArray ("tank_church"), the script interface's GScr_GetVehicleNode ("targetname", "tank_church_start"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, Scr_Free (2 times) (notify hashes 0xFFFFFFFF, 0x3D4CCCCD, 0x3F800000, 0x3F000000); sets to 1 the bytes +0x40, +0x40, +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaha_beach_AntiTankGun(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006B2920 push 0xFFFFFFFF
    Push(c, 0x35DBD1u);  // 006B2922 push 0x35DBD1
    c.eax = R32(c.fs_base);  // 006B2927 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B292D push eax
    W32(c.fs_base, c.esp);  // 006B292E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 006B2935 sub esp, 0x28
    Push(c, c.ebx);  // 006B2938 push ebx
    Push(c, c.ebp);  // 006B2939 push ebp
    Push(c, c.esi);  // 006B293A push esi
    Push(c, c.edi);  // 006B293B push edi
    Push(c, 0x818238u);  // 006B293C push 0x818238
    c.ecx = c.esp + 0x14u;  // 006B2941 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B294A);  // 006B2945 call 0x0011EB50
    c.ebx = 0u;  // 006B294A xor ebx, ebx
    Push(c, c.ebx);  // 006B294C push ebx
    Push(c, c.ebx);  // 006B294D push ebx
    Push(c, c.ebx);  // 006B294E push ebx
    c.eax = c.esp + 0x1Cu;  // 006B294F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006B2953 push 0xD786B4C
    Push(c, c.eax);  // 006B2958 push eax
    W32(c.esp + 0x54u, c.ebx);  // 006B2959 mov [esp+0x54], ebx
    CallAt(c, R32(0x9221C4u), 0x006B2963);  // 006B295D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B2963 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006B2966 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006B296A mov esi, eax
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 006B296C mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006B2979);  // 006B2974 call 0x0011D640
    Push(c, 0x83AA58u);  // 006B2979 push 0x83AA58
    Push(c, c.ecx);  // 006B297E push ecx
    c.eax = c.esp;  // 006B297F mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006B2981 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 006B2985 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006B298C);  // 006B2987 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006B298C add esp, 0x08
    W32(c.esp + 0x2Cu, c.ebx);  // 006B298F mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 006B2993 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 006B2997 mov [esp+0x34], ebx
    Push(c, 0x818224u);  // 006B299B push 0x818224
    c.ecx = c.esp + 0x14u;  // 006B29A0 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, 0x1u);  // 006B29A4 mov dword ptr [esp+0x44], 0x01
    CallAt(c, 0x0011EB50, 0x006B29B1);  // 006B29AC call 0x0011EB50
    Push(c, c.ebx);  // 006B29B1 push ebx
    c.ecx = c.esp + 0x30u;  // 006B29B2 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006B29B6 push ecx
    c.eax = 0xD786B4Cu;  // 006B29B7 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B29BC push eax
    c.edx = c.esp + 0x1Cu;  // 006B29BD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006B29C1 push edx
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 006B29C2 mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011F5D0, 0x006B29CC);  // 006B29C7 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B29CC add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006B29CF lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 006B29D3 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x006B29DD);  // 006B29D8 call 0x0011D640
    c.ecx = R32(0x921F94u);  // 006B29DD mov ecx, [0x00921F94]
    c.eax = R32(c.esp + 0x34u);  // 006B29E3 mov eax, [esp+0x34]
    Push(c, c.ecx);  // 006B29E7 push ecx
    W32(c.ecx + 0x90Cu, c.eax);  // 006B29E8 mov [ecx+0x90C], eax
    c.eax = c.esp;  // 006B29EE mov eax, esp
    c.edx = c.esp + 0x30u;  // 006B29F0 lea edx, [esp+0x30]
    W32(c.esp + 0x1Cu, c.esp);  // 006B29F4 mov [esp+0x1C], esp
    Push(c, c.edx);  // 006B29F8 push edx
    W32(c.eax, 0x6A2F20u);  // 006B29F9 mov dword ptr [eax], 0x6A2F20
    CallAt(c, 0x001A75D0, 0x006B2A04);  // 006B29FF call 0x001A75D0
    c.esp = c.esp + 0x8u;  // 006B2A04 add esp, 0x08
    Push(c, 0x818210u);  // 006B2A07 push 0x818210
    c.ecx = c.esp + 0x14u;  // 006B2A0C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B2A15);  // 006B2A10 call 0x0011EB50
    Push(c, c.ebx);  // 006B2A15 push ebx
    Push(c, c.ebx);  // 006B2A16 push ebx
    Push(c, c.ebx);  // 006B2A17 push ebx
    c.eax = c.esp + 0x1Cu;  // 006B2A18 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006B2A1C push 0xD786B4C
    Push(c, c.eax);  // 006B2A21 push eax
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 006B2A22 mov byte ptr [esp+0x54], 0x03
    CallAt(c, R32(0x9221C4u), 0x006B2A2D);  // 006B2A27 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B2A2D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006B2A30 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006B2A34 mov esi, eax
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 006B2A36 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x006B2A40);  // 006B2A3B call 0x0011D640
    W32(c.esp + 0x20u, c.ebx);  // 006B2A40 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006B2A44 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 006B2A48 mov [esp+0x28], ebx
    Push(c, 0x818200u);  // 006B2A4C push 0x818200
    c.ecx = c.esp + 0x14u;  // 006B2A51 lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 006B2A55 mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011EB50, 0x006B2A5F);  // 006B2A5A call 0x0011EB50
    Push(c, c.ebx);  // 006B2A5F push ebx
    c.ecx = c.esp + 0x24u;  // 006B2A60 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006B2A64 push ecx
    c.eax = 0xD786B4Cu;  // 006B2A65 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B2A6A push eax
    c.edx = c.esp + 0x1Cu;  // 006B2A6B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006B2A6F push edx
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 006B2A70 mov byte ptr [esp+0x50], 0x05
    CallAt(c, 0x0011F5D0, 0x006B2A7A);  // 006B2A75 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B2A7A add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006B2A7D lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 006B2A81 mov byte ptr [esp+0x40], 0x04
    CallAt(c, 0x0011D640, 0x006B2A8B);  // 006B2A86 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B2A8B mov eax, [0x00921F94]
    if (int32_t(R32(c.eax + 0x90Cu)) <= int32_t(c.ebx)) goto loc_006B2ABD;  // 006B2A96 jle 0x006B2ABD
    goto loc_006B2AA0;  // 006B2A98 jmp 0x006B2AA0
loc_006B2AA0:
    Push(c, 0x3D4CCCCDu);  // 006B2AA0 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x006B2AAA);  // 006B2AA5 call 0x0011E4F0
    c.ecx = R32(0x921F94u);  // 006B2AAA mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x90Cu);  // 006B2AB0 mov eax, [ecx+0x90C]
    c.esp = c.esp + 0x4u;  // 006B2AB6 add esp, 0x04
    if (int32_t(c.eax) > int32_t(c.ebx)) goto loc_006B2AA0;  // 006B2ABB jnle 0x006B2AA0
loc_006B2ABD:
    Push(c, 0x83AA58u);  // 006B2ABD push 0x83AA58
    Push(c, c.ecx);  // 006B2AC2 push ecx
    c.eax = c.esp;  // 006B2AC3 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006B2AC5 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 006B2AC9 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006B2AD0);  // 006B2ACB call 0x0011E750
    Push(c, 0x8181F0u);  // 006B2AD0 push 0x8181F0
    CallAt(c, 0x005B45B0, 0x006B2ADA);  // 006B2AD5 call 0x005B45B0
    c.ecx = R32(c.esp + 0x34u);  // 006B2ADA mov ecx, [esp+0x34]
    c.eax = 0u;  // 006B2ADE xor eax, eax
    c.esp = c.esp + 0xCu;  // 006B2AE0 add esp, 0x0C
    c.esi = 0u;  // 006B2AE3 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006B2AE7 setnle al
    if (c.eax == c.ebx) goto loc_006B2B28;  // 006B2AEC jz 0x006B2B28
    c.edi = c.edi;  // 006B2AEE mov edi, edi
loc_006B2AF0:
    if (c.esi >= c.ecx) {  // 006B2AF2 jb 0x006B2B05
        c.eax = c.esi + 0x1u;  // 006B2AF4 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 006B2AF7 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006B2AFA push ecx
        Push(c, c.eax);  // 006B2AFB push eax
        c.ecx = c.esp + 0x28u;  // 006B2AFC lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x006B2B05);  // 006B2B00 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x20u);  // 006B2B05 mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 006B2B09 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 006B2B0C mov eax, [eax]
    Push(c, c.eax);  // 006B2B0E push eax
    CallAt(c, R32(0x922564u), 0x006B2B15);  // 006B2B0F call [0x00922564]
    c.ecx = R32(c.esp + 0x2Cu);  // 006B2B15 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 006B2B19 add esp, 0x04
    c.esi = c.esi + 1u;  // 006B2B1C inc esi
    c.eax = 0u;  // 006B2B1D xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006B2B21 setl al
    if (c.eax != c.ebx) goto loc_006B2AF0;  // 006B2B26 jnz 0x006B2AF0
loc_006B2B28:
    Push(c, 0x3F800000u);  // 006B2B28 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006B2B32);  // 006B2B2D call 0x0011E4F0
    Push(c, 0x8181E0u);  // 006B2B32 push 0x8181E0
    CallAt(c, 0x005B45B0, 0x006B2B3C);  // 006B2B37 call 0x005B45B0
    c.edx = R32(c.esp + 0x30u);  // 006B2B3C mov edx, [esp+0x30]
    c.eax = 0u;  // 006B2B40 xor eax, eax
    c.esp = c.esp + 0x8u;  // 006B2B42 add esp, 0x08
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 006B2B47 setnle al
    if (c.eax == c.ebx) goto loc_006B2C16;  // 006B2B4C jz 0x006B2C16
    c.edi = 0u;  // 006B2B52 xor edi, edi
    c.esi = 0x1u;  // 006B2B54 mov esi, 0x01
    c.esp = c.esp;  // 006B2B59 lea esp, [esp]
loc_006B2B60:
    Push(c, 0x7F50F0u);  // 006B2B60 push 0x7F50F0
    c.ecx = c.esp + 0x14u;  // 006B2B65 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B2B6E);  // 006B2B69 call 0x0011EB50
    c.eax = R32(c.esp + 0x28u);  // 006B2B6E mov eax, [esp+0x28]
    c.ebp = c.esi - 0x1u;  // 006B2B72 lea ebp, [esi-0x01]
    ua = c.ebp; ub = c.eax;
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 006B2B77 mov byte ptr [esp+0x40], 0x06
    if (ua < ub) {  // 006B2B7C jnb 0x006B2B86
        c.eax = R32(c.esp + 0x20u);  // 006B2B7E mov eax, [esp+0x20]
        c.eax = c.eax + c.edi;  // 006B2B82 add eax, edi
        goto loc_006B2B9B;  // 006B2B84 jmp 0x006B2B9B
    }
    c.ecx = c.esi + 0x3u;  // 006B2B86 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006B2B89 push ecx
    Push(c, c.esi);  // 006B2B8A push esi
    c.ecx = c.esp + 0x28u;  // 006B2B8B lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006B2B94);  // 006B2B8F call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 006B2B94 mov edx, [esp+0x20]
    c.eax = c.edi + c.edx * 1;  // 006B2B98 lea eax, [edi+edx*1]
loc_006B2B9B:
    c.eax = R32(c.eax);  // 006B2B9B mov eax, [eax]
    Push(c, c.ebx);  // 006B2B9D push ebx
    Push(c, c.ebx);  // 006B2B9E push ebx
    Push(c, c.ebx);  // 006B2B9F push ebx
    c.ecx = c.esp + 0x1Cu;  // 006B2BA0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006B2BA4 push ecx
    Push(c, c.eax);  // 006B2BA5 push eax
    CallAt(c, R32(0x9221DCu), 0x006B2BAC);  // 006B2BA6 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006B2BAC add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006B2BAF lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 006B2BB3 mov byte ptr [esp+0x40], 0x04
    CallAt(c, 0x0011D640, 0x006B2BBD);  // 006B2BB8 call 0x0011D640
    Push(c, 0x3F000000u);  // 006B2BBD push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006B2BC7);  // 006B2BC2 call 0x0011E4F0
    c.eax = R32(c.esp + 0x2Cu);  // 006B2BC7 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 006B2BCB add esp, 0x04
    if (c.ebp < c.eax) {  // 006B2BD0 jnb 0x006B2BDB
        c.edx = R32(c.esp + 0x20u);  // 006B2BD2 mov edx, [esp+0x20]
        c.eax = c.edi + c.edx * 1;  // 006B2BD6 lea eax, [edi+edx*1]
        goto loc_006B2BF0;  // 006B2BD9 jmp 0x006B2BF0
    }
    c.eax = c.esi + 0x3u;  // 006B2BDB lea eax, [esi+0x03]
    Push(c, c.eax);  // 006B2BDE push eax
    Push(c, c.esi);  // 006B2BDF push esi
    c.ecx = c.esp + 0x28u;  // 006B2BE0 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006B2BE9);  // 006B2BE4 call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 006B2BE9 mov ecx, [esp+0x20]
    c.eax = c.edi + c.ecx * 1;  // 006B2BED lea eax, [edi+ecx*1]
loc_006B2BF0:
    c.eax = R32(c.eax);  // 006B2BF0 mov eax, [eax]
    Push(c, c.eax);  // 006B2BF2 push eax
    CallAt(c, R32(0x922540u), 0x006B2BF9);  // 006B2BF3 call [0x00922540]
    c.ebp = R32(c.esp + 0x2Cu);  // 006B2BF9 mov ebp, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 006B2BFD add esp, 0x04
    c.esi = c.esi + 1u;  // 006B2C00 inc esi
    c.eax = 0u;  // 006B2C01 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006B2C03 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006B2C06 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ebp)) ? 1u : 0u);  // 006B2C0B setl al
    if (c.eax != c.ebx) goto loc_006B2B60;  // 006B2C10 jnz 0x006B2B60
loc_006B2C16:
    c.eax = R32(0x921F94u);  // 006B2C16 mov eax, [0x00921F94]
    if (c.eax != c.ebx) {  // 006B2C1D jz 0x006B2C24
        c.esi = c.eax + 0x4u;  // 006B2C1F lea esi, [eax+0x04]
        goto loc_006B2C26;  // 006B2C22 jmp 0x006B2C26
    }
    c.esi = 0u;  // 006B2C24 xor esi, esi
loc_006B2C26:
    c.eax = c.esp + 0x18u;  // 006B2C26 lea eax, [esp+0x18]
    Push(c, 0x815C7Cu);  // 006B2C2A push 0x815C7C
    Push(c, c.eax);  // 006B2C2F push eax
    CallAt(c, 0x0011D890, 0x006B2C35);  // 006B2C30 call 0x0011D890
    c.eax = R32(c.eax);  // 006B2C35 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006B2C37 mov ecx, [esi]
    Push(c, c.eax);  // 006B2C39 push eax
    Push(c, c.ecx);  // 006B2C3A push ecx
    CallAt(c, R32(0x9221A4u), 0x006B2C41);  // 006B2C3B call [0x009221A4]
    Push(c, 0x3F800000u);  // 006B2C41 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006B2C4B);  // 006B2C46 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 006B2C4B add esp, 0x14
    Push(c, 0x8181D4u);  // 006B2C4E push 0x8181D4
    c.ecx = c.esp + 0x14u;  // 006B2C53 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B2C5C);  // 006B2C57 call 0x0011EB50
    Push(c, c.ebx);  // 006B2C5C push ebx
    Push(c, c.ebx);  // 006B2C5D push ebx
    Push(c, c.ebx);  // 006B2C5E push ebx
    c.ecx = c.esp + 0x1Cu;  // 006B2C5F lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006B2C63 push 0xD786B4C
    Push(c, c.ecx);  // 006B2C68 push ecx
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 006B2C69 mov byte ptr [esp+0x54], 0x07
    CallAt(c, R32(0x9221C4u), 0x006B2C74);  // 006B2C6E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B2C74 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006B2C77 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006B2C7B mov esi, eax
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 006B2C7D mov byte ptr [esp+0x40], 0x04
    CallAt(c, 0x0011D640, 0x006B2C87);  // 006B2C82 call 0x0011D640
    Push(c, 0x82DDA8u);  // 006B2C87 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 006B2C8C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006B2C95);  // 006B2C90 call 0x0011EB50
    Push(c, 0x8181C0u);  // 006B2C95 push 0x8181C0
    c.ecx = c.esp + 0x18u;  // 006B2C9A lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t(0x8u));  // 006B2C9E mov byte ptr [esp+0x44], 0x08
    CallAt(c, 0x0011EB50, 0x006B2CA8);  // 006B2CA3 call 0x0011EB50
    Push(c, c.ebx);  // 006B2CA8 push ebx
    Push(c, c.ebx);  // 006B2CA9 push ebx
    c.edx = c.esp + 0x20u;  // 006B2CAA lea edx, [esp+0x20]
    Push(c, c.edx);  // 006B2CAE push edx
    c.eax = c.esp + 0x20u;  // 006B2CAF lea eax, [esp+0x20]
    Push(c, c.eax);  // 006B2CB3 push eax
    W8(c.esp + 0x50u, uint8_t(0x9u));  // 006B2CB4 mov byte ptr [esp+0x50], 0x09
    CallAt(c, R32(0x9221D0u), 0x006B2CBF);  // 006B2CB9 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 006B2CBF add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006B2CC2 lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.eax);  // 006B2CC6 mov [esp+0x1C], eax
    W8(c.esp + 0x40u, uint8_t(0x8u));  // 006B2CCA mov byte ptr [esp+0x40], 0x08
    CallAt(c, 0x0011D640, 0x006B2CD4);  // 006B2CCF call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006B2CD4 lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 006B2CD8 mov byte ptr [esp+0x40], 0x04
    CallAt(c, 0x0011D640, 0x006B2CE2);  // 006B2CDD call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 006B2CE2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006B2CE6 push ecx
    Push(c, c.esi);  // 006B2CE7 push esi
    CallAt(c, R32(0x92287Cu), 0x006B2CEE);  // 006B2CE8 call [0x0092287C]
    Push(c, c.esi);  // 006B2CEE push esi
    CallAt(c, R32(0x922880u), 0x006B2CF5);  // 006B2CEF call [0x00922880]
    c.eax = R32(c.esp + 0x2Cu);  // 006B2CF5 mov eax, [esp+0x2C]
    c.esp = c.esp + 0xCu;  // 006B2CF9 add esp, 0x0C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 006B2CFE mov byte ptr [esp+0x40], 0x01
    if (ua != ub) {  // 006B2D03 jz 0x006B2D0E
        Push(c, c.eax);  // 006B2D05 push eax
        CallAt(c, 0x002F5E10, 0x006B2D0B);  // 006B2D06 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B2D0B add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 006B2D0E mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 006B2D14 mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua != ub) {  // 006B2D1C jz 0x006B2D27
        Push(c, c.eax);  // 006B2D1E push eax
        CallAt(c, 0x002F5E10, 0x006B2D24);  // 006B2D1F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B2D24 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 006B2D27 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 006B2D2B pop edi
    c.esi = Pop(c);  // 006B2D2C pop esi
    c.ebp = Pop(c);  // 006B2D2D pop ebp
    W32(c.fs_base, c.ecx);  // 006B2D2E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B2D35 pop ebx
    c.esp = c.esp + 0x34u;  // 006B2D36 add esp, 0x34
    return Ret(c);  // 006B2D39 ret
}

// BroLvl_omaheach_WaitTill_Objective_SetOrigin_squad_guy (006B6970): calls Scr_WaitTill, the script interface's Objective_SetOrigin, the script interface's GScr_GetEntArray ("squad_guy"), the script interface's GScr_ForceSpawn, Scr_WaitFrames, the script interface's ScrActor_SetString_ec ("Pvt. Gascoine"), ScrField_hed6f4ccc, the script interface's ScrEnt_SetGroupname ("friendly_wave"), the script interface's GScr_SetGoalEntity, ScrCall_SendGameMessageBoldCStr_LIBEATOR ("Find Cover!"), the script interface's GScr_PlaySoundWithNotify ("SQD_SMI_SPD_10_TakeCover"), BroLvl_omaha_beach_BeachShrimpL, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "cover_mine1"), the script interface's GScr_SetGoalNode, ScrWait_NotifyName ("mine1_start"), the script interface's GScr_GetNode ("targetname", "cover_mine2"), the script interface's GScr_SetGoalNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "cover_mine3"), the script interface's GScr_SetGoalNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_omaheach_WaitTill_Objective_SetOrigin_squad_guy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006B6970 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006B6976 push 0xFFFFFFFF
    Push(c, 0x35E0B7u);  // 006B6978 push 0x35E0B7
    Push(c, c.eax);  // 006B697D push eax
    c.eax = R32(0x921F94u);  // 006B697E mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006B6983 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 006B698A sub esp, 0x18
    ua = c.eax;
    Push(c, c.ebx);  // 006B698F push ebx
    Push(c, c.esi);  // 006B6990 push esi
    Push(c, c.edi);  // 006B6991 push edi
    if (ua != 0) {  // 006B6992 jz 0x006B6999
        c.ecx = c.eax + 0x4u;  // 006B6994 lea ecx, [eax+0x04]
        goto loc_006B699B;  // 006B6997 jmp 0x006B699B
    }
    c.ecx = 0u;  // 006B6999 xor ecx, ecx
loc_006B699B:
    c.eax = 0x6515945Eu;  // 006B699B mov eax, 0x6515945E
    Push(c, c.eax);  // 006B69A0 push eax
    Push(c, c.ecx);  // 006B69A1 push ecx
    c.ecx = R32(c.ecx);  // 006B69A2 mov ecx, [ecx]
    c.eax = c.esp;  // 006B69A4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006B69A6 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006B69AA mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006B69B1);  // 006B69AC call 0x0011E570
    LoadSS(c, 0, R32(0x818684u));  // 006B69B1 movss xmm0, dword ptr [0x00818684]
    c.edx = R32(0x921F94u);  // 006B69B9 mov edx, [0x00921F94]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006B69BF movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x818680u));  // 006B69C5 movss xmm0, dword ptr [0x00818680]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006B69CD movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x7F8990u));  // 006B69D3 movss xmm0, dword ptr [0x007F8990]
    c.ecx = c.esp + 0x20u;  // 006B69DB lea ecx, [esp+0x20]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006B69DF movss [esp+0x28], xmm0
    c.eax = R32(c.edx + 0x850u);  // 006B69E5 mov eax, [edx+0x850]
    Push(c, c.ecx);  // 006B69EB push ecx
    Push(c, c.eax);  // 006B69EC push eax
    CallAt(c, R32(0x9222CCu), 0x006B69F3);  // 006B69ED call [0x009222CC]
    c.esp = c.esp + 0x10u;  // 006B69F3 add esp, 0x10
    Push(c, 0x818674u);  // 006B69F6 push 0x818674
    c.ecx = c.esp + 0x14u;  // 006B69FB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B6A04);  // 006B69FF call 0x0011EB50
    Push(c, 0x0u);  // 006B6A04 push 0x00
    Push(c, 0x0u);  // 006B6A06 push 0x00
    Push(c, 0x0u);  // 006B6A08 push 0x00
    c.edx = c.esp + 0x1Cu;  // 006B6A0A lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006B6A0E push 0xD786B4C
    Push(c, c.edx);  // 006B6A13 push edx
    W32(c.esp + 0x40u, 0x0u);  // 006B6A14 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9221C4u), 0x006B6A22);  // 006B6A1C call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006B6A22 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006B6A25 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006B6A28 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006B6A2C mov esi, eax
    W32(c.esp + 0x2Cu, c.edi);  // 006B6A2E mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006B6A37);  // 006B6A32 call 0x0011D640
    Push(c, 0x0u);  // 006B6A37 push 0x00
    Push(c, c.esi);  // 006B6A39 push esi
    CallAt(c, R32(0x922520u), 0x006B6A40);  // 006B6A3A call [0x00922520]
    Push(c, 0x0u);  // 006B6A40 push 0x00
    c.esi = c.eax;  // 006B6A42 mov esi, eax
    CallAt(c, 0x0011E540, 0x006B6A49);  // 006B6A44 call 0x0011E540
    c.esp = c.esp + 0xCu;  // 006B6A49 add esp, 0x0C
    Push(c, 0x818664u);  // 006B6A4C push 0x818664
    c.ecx = c.esp + 0x14u;  // 006B6A51 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B6A5A);  // 006B6A55 call 0x0011EB50
    Push(c, c.ecx);  // 006B6A5A push ecx
    c.eax = c.esp + 0x14u;  // 006B6A5B lea eax, [esp+0x14]
    c.ecx = c.esp;  // 006B6A5F mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006B6A61 mov [esp+0x18], esp
    Push(c, c.eax);  // 006B6A65 push eax
    W32(c.esp + 0x34u, 0x1u);  // 006B6A66 mov dword ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D5E0, 0x006B6A73);  // 006B6A6E call 0x0011D5E0
    Push(c, c.esi);  // 006B6A73 push esi
    CallAt(c, R32(0x922D2Cu), 0x006B6A7A);  // 006B6A74 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 006B6A7A add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006B6A7D lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.edi);  // 006B6A81 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006B6A8A);  // 006B6A85 call 0x0011D640
    Push(c, c.ecx);  // 006B6A8A push ecx
    c.eax = c.esp;  // 006B6A8B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006B6A8D mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 006B6A91 mov [eax], esi
    CallAt(c, 0x001929D0, 0x006B6A98);  // 006B6A93 call 0x001929D0
    c.esp = c.esp + 0x4u;  // 006B6A98 add esp, 0x04
    Push(c, 0x81351Cu);  // 006B6A9B push 0x81351C
    c.ecx = c.esp + 0x14u;  // 006B6AA0 lea ecx, [esp+0x14]
    W8(c.eax, uint8_t(0x1u));  // 006B6AA4 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x006B6AAC);  // 006B6AA7 call 0x0011EB50
    Push(c, c.ecx);  // 006B6AAC push ecx
    c.edx = c.esp + 0x14u;  // 006B6AAD lea edx, [esp+0x14]
    c.ecx = c.esp;  // 006B6AB1 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006B6AB3 mov [esp+0x18], esp
    Push(c, c.edx);  // 006B6AB7 push edx
    W32(c.esp + 0x34u, 0x2u);  // 006B6AB8 mov dword ptr [esp+0x34], 0x02
    CallAt(c, 0x0011D5E0, 0x006B6AC5);  // 006B6AC0 call 0x0011D5E0
    Push(c, c.esi);  // 006B6AC5 push esi
    CallAt(c, R32(0x922C1Cu), 0x006B6ACC);  // 006B6AC6 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 006B6ACC add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006B6ACF lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.edi);  // 006B6AD3 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006B6ADC);  // 006B6AD7 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B6ADC mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x7F8u);  // 006B6AE1 mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 006B6AE7 push eax
    Push(c, c.esi);  // 006B6AE8 push esi
    CallAt(c, R32(0x92268Cu), 0x006B6AEF);  // 006B6AE9 call [0x0092268C]
    Push(c, 0x818658u);  // 006B6AEF push 0x818658
    CallAt(c, 0x005B45B0, 0x006B6AF9);  // 006B6AF4 call 0x005B45B0
    c.esp = c.esp + 0xCu;  // 006B6AF9 add esp, 0x0C
    Push(c, 0x81863Cu);  // 006B6AFC push 0x81863C
    c.ecx = c.esp + 0x14u;  // 006B6B01 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B6B0A);  // 006B6B05 call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 006B6B0A mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x968u);  // 006B6B10 mov eax, [ecx+0x968]
    Push(c, 0x0u);  // 006B6B16 push 0x00
    Push(c, 0x0u);  // 006B6B18 push 0x00
    c.edx = c.esp + 0x18u;  // 006B6B1A lea edx, [esp+0x18]
    Push(c, c.edx);  // 006B6B1E push edx
    Push(c, c.eax);  // 006B6B1F push eax
    W32(c.esp + 0x3Cu, 0x3u);  // 006B6B20 mov dword ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x92220Cu), 0x006B6B2E);  // 006B6B28 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006B6B2E add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006B6B31 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.edi);  // 006B6B35 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006B6B3E);  // 006B6B39 call 0x0011D640
    c.ecx = R32(0x921F94u);  // 006B6B3E mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x844u);  // 006B6B44 mov eax, [ecx+0x844]
    if (int32_t(c.eax) > int32_t(0x2u)) goto loc_006B6BA2;  // 006B6B4D jnle 0x006B6BA2
    CallAt(c, 0x00699FD0, 0x006B6B54);  // 006B6B4F call 0x00699FD0
    c.eax = R32(0x921F94u);  // 006B6B54 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006B6B5B jz 0x006B6B62
        c.eax = c.eax + 0x4u;  // 006B6B5D add eax, 0x04
        goto loc_006B6B64;  // 006B6B60 jmp 0x006B6B64
    }
    c.eax = 0u;  // 006B6B62 xor eax, eax
loc_006B6B64:
    c.esi = R32(c.eax);  // 006B6B64 mov esi, [eax]
    Push(c, 0xCu);  // 006B6B66 push 0x0C
    CallAt(c, R32(0x922928u), 0x006B6B6E);  // 006B6B68 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B6B6E add esp, 0x04
    if (c.eax != 0) {  // 006B6B73 jz 0x006B6B87
        W32(c.eax, 0x7F5BA0u);  // 006B6B75 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B5C30u);  // 006B6B7B mov dword ptr [eax+0x04], 0x6B5C30
        W32(c.eax + 0x8u, c.esi);  // 006B6B82 mov [eax+0x08], esi
        goto loc_006B6B89;  // 006B6B85 jmp 0x006B6B89
    }
    c.eax = 0u;  // 006B6B87 xor eax, eax
loc_006B6B89:
    Push(c, 0x0u);  // 006B6B89 push 0x00
    Push(c, c.eax);  // 006B6B8B push eax
    Push(c, c.esi);  // 006B6B8C push esi
    Push(c, 0x0u);  // 006B6B8D push 0x00
    Push(c, 0x0u);  // 006B6B8F push 0x00
    Push(c, 0x0u);  // 006B6B91 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006B6B99);  // 006B6B93 call [0x0092216C]
    c.ecx = R32(0x921F94u);  // 006B6B99 mov ecx, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006B6B9F add esp, 0x18
loc_006B6BA2:
    if (c.ecx != 0) {  // 006B6BA4 jz 0x006B6BAB
        c.ecx = c.ecx + 0x4u;  // 006B6BA6 add ecx, 0x04
        goto loc_006B6BAD;  // 006B6BA9 jmp 0x006B6BAD
    }
    c.ecx = 0u;  // 006B6BAB xor ecx, ecx
loc_006B6BAD:
    c.eax = 0xD0838AD7u;  // 006B6BAD mov eax, 0xD0838AD7
    Push(c, c.eax);  // 006B6BB2 push eax
    Push(c, c.ecx);  // 006B6BB3 push ecx
    c.ecx = R32(c.ecx);  // 006B6BB4 mov ecx, [ecx]
    c.eax = c.esp;  // 006B6BB6 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006B6BB8 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006B6BBC mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006B6BC3);  // 006B6BBE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006B6BC3 add esp, 0x08
    Push(c, 0x82DDA8u);  // 006B6BC6 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006B6BCB lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B6BD4);  // 006B6BCF call 0x0011EB50
    c.ebx = 0x4u;  // 006B6BD4 mov ebx, 0x04
    Push(c, 0x818630u);  // 006B6BD9 push 0x818630
    c.ecx = c.esp + 0x14u;  // 006B6BDE lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.ebx);  // 006B6BE2 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x006B6BEB);  // 006B6BE6 call 0x0011EB50
    Push(c, 0x0u);  // 006B6BEB push 0x00
    Push(c, 0x0u);  // 006B6BED push 0x00
    c.edx = c.esp + 0x1Cu;  // 006B6BEF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006B6BF3 push edx
    c.eax = c.esp + 0x1Cu;  // 006B6BF4 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006B6BF8 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 006B6BF9 mov byte ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x9221CCu), 0x006B6C04);  // 006B6BFE call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006B6C04 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0xCu, c.eax);  // 006B6C09 mov [esp+0x0C], eax
    if (ua == ub) {  // 006B6C0D jnz 0x006B6C17
        W32(c.esp + 0xCu, 0x0u);  // 006B6C0F mov dword ptr [esp+0x0C], 0x00
    }
    c.ecx = c.esp + 0x10u;  // 006B6C17 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006B6C1B mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006B6C24);  // 006B6C1F call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006B6C24 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.edi);  // 006B6C28 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006B6C31);  // 006B6C2C call 0x0011D640
    c.ecx = R32(0x921F94u);  // 006B6C31 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x7F8u);  // 006B6C37 mov eax, [ecx+0x7F8]
    c.edx = c.esp + 0xCu;  // 006B6C3D lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006B6C41 push edx
    Push(c, c.eax);  // 006B6C42 push eax
    CallAt(c, R32(0x922618u), 0x006B6C49);  // 006B6C43 call [0x00922618]
    c.eax = R32(0x921F94u);  // 006B6C49 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B6C4E add esp, 0x08
    if (c.eax != 0) {  // 006B6C53 jz 0x006B6C5A
        c.ecx = c.eax + 0x4u;  // 006B6C55 lea ecx, [eax+0x04]
        goto loc_006B6C5C;  // 006B6C58 jmp 0x006B6C5C
    }
    c.ecx = 0u;  // 006B6C5A xor ecx, ecx
loc_006B6C5C:
    Push(c, 0x815D6Cu);  // 006B6C5C push 0x815D6C
    Push(c, c.ecx);  // 006B6C61 push ecx
    c.ecx = R32(c.ecx);  // 006B6C62 mov ecx, [ecx]
    c.eax = c.esp;  // 006B6C64 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006B6C66 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006B6C6A mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006B6C71);  // 006B6C6C call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006B6C71 add esp, 0x08
    Push(c, 0x82DDA8u);  // 006B6C74 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006B6C79 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B6C82);  // 006B6C7D call 0x0011EB50
    c.ebx = 0x6u;  // 006B6C82 mov ebx, 0x06
    Push(c, 0x818624u);  // 006B6C87 push 0x818624
    c.ecx = c.esp + 0x18u;  // 006B6C8C lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 006B6C90 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x006B6C99);  // 006B6C94 call 0x0011EB50
    Push(c, 0x0u);  // 006B6C99 push 0x00
    Push(c, 0x0u);  // 006B6C9B push 0x00
    c.edx = c.esp + 0x18u;  // 006B6C9D lea edx, [esp+0x18]
    Push(c, c.edx);  // 006B6CA1 push edx
    c.eax = c.esp + 0x20u;  // 006B6CA2 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006B6CA6 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x7u));  // 006B6CA7 mov byte ptr [esp+0x3C], 0x07
    CallAt(c, R32(0x9221CCu), 0x006B6CB2);  // 006B6CAC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006B6CB2 add esp, 0x10
    if (c.eax == c.edi) {  // 006B6CB7 jnz 0x006B6CBB
        c.eax = 0u;  // 006B6CB9 xor eax, eax
    }
    c.ecx = c.esp + 0x14u;  // 006B6CBB lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, c.eax);  // 006B6CBF mov [esp+0x0C], eax
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006B6CC3 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006B6CCC);  // 006B6CC7 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006B6CCC lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.edi);  // 006B6CD0 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006B6CD9);  // 006B6CD4 call 0x0011D640
    c.ecx = R32(0x921F94u);  // 006B6CD9 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x7F8u);  // 006B6CDF mov eax, [ecx+0x7F8]
    c.edx = c.esp + 0xCu;  // 006B6CE5 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006B6CE9 push edx
    Push(c, c.eax);  // 006B6CEA push eax
    CallAt(c, R32(0x922618u), 0x006B6CF1);  // 006B6CEB call [0x00922618]
    c.eax = R32(0x921F94u);  // 006B6CF1 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B6CF6 add esp, 0x08
    if (c.eax != 0) {  // 006B6CFB jz 0x006B6D02
        c.eax = c.eax + 0x4u;  // 006B6CFD add eax, 0x04
        goto loc_006B6D04;  // 006B6D00 jmp 0x006B6D04
    }
    c.eax = 0u;  // 006B6D02 xor eax, eax
loc_006B6D04:
    c.esi = R32(c.eax);  // 006B6D04 mov esi, [eax]
    Push(c, 0xCu);  // 006B6D06 push 0x0C
    CallAt(c, R32(0x922928u), 0x006B6D0E);  // 006B6D08 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B6D0E add esp, 0x04
    if (c.eax != 0) {  // 006B6D13 jz 0x006B6D27
        W32(c.eax, 0x7F5BA0u);  // 006B6D15 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6A0190u);  // 006B6D1B mov dword ptr [eax+0x04], 0x6A0190
        W32(c.eax + 0x8u, c.esi);  // 006B6D22 mov [eax+0x08], esi
        goto loc_006B6D29;  // 006B6D25 jmp 0x006B6D29
    }
    c.eax = 0u;  // 006B6D27 xor eax, eax
loc_006B6D29:
    Push(c, 0x0u);  // 006B6D29 push 0x00
    Push(c, c.eax);  // 006B6D2B push eax
    Push(c, c.esi);  // 006B6D2C push esi
    Push(c, 0x0u);  // 006B6D2D push 0x00
    Push(c, 0x0u);  // 006B6D2F push 0x00
    Push(c, 0x0u);  // 006B6D31 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006B6D39);  // 006B6D33 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006B6D39 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006B6D3E add esp, 0x18
    if (c.eax != 0) {  // 006B6D43 jz 0x006B6D4A
        c.ecx = c.eax + 0x4u;  // 006B6D45 lea ecx, [eax+0x04]
        goto loc_006B6D4C;  // 006B6D48 jmp 0x006B6D4C
    }
    c.ecx = 0u;  // 006B6D4A xor ecx, ecx
loc_006B6D4C:
    c.eax = 0x3C3A3032u;  // 006B6D4C mov eax, 0x3C3A3032
    Push(c, c.eax);  // 006B6D51 push eax
    Push(c, c.ecx);  // 006B6D52 push ecx
    c.ecx = R32(c.ecx);  // 006B6D53 mov ecx, [ecx]
    c.eax = c.esp;  // 006B6D55 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006B6D57 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006B6D5B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006B6D62);  // 006B6D5D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006B6D62 add esp, 0x08
    Push(c, 0x82DDA8u);  // 006B6D65 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006B6D6A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B6D73);  // 006B6D6E call 0x0011EB50
    c.ebx = 0x8u;  // 006B6D73 mov ebx, 0x08
    Push(c, 0x818618u);  // 006B6D78 push 0x818618
    c.ecx = c.esp + 0x18u;  // 006B6D7D lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 006B6D81 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x006B6D8A);  // 006B6D85 call 0x0011EB50
    Push(c, 0x0u);  // 006B6D8A push 0x00
    Push(c, 0x0u);  // 006B6D8C push 0x00
    c.edx = c.esp + 0x18u;  // 006B6D8E lea edx, [esp+0x18]
    Push(c, c.edx);  // 006B6D92 push edx
    c.eax = c.esp + 0x20u;  // 006B6D93 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006B6D97 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x9u));  // 006B6D98 mov byte ptr [esp+0x3C], 0x09
    CallAt(c, R32(0x9221CCu), 0x006B6DA3);  // 006B6D9D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006B6DA3 add esp, 0x10
    if (c.eax == c.edi) {  // 006B6DA8 jnz 0x006B6DAC
        c.eax = 0u;  // 006B6DAA xor eax, eax
    }
    c.ecx = c.esp + 0x14u;  // 006B6DAC lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, c.eax);  // 006B6DB0 mov [esp+0x0C], eax
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 006B6DB4 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x006B6DBD);  // 006B6DB8 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006B6DBD lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.edi);  // 006B6DC1 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x006B6DCA);  // 006B6DC5 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006B6DCA mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x7F8u);  // 006B6DD0 mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0xCu;  // 006B6DD6 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006B6DDA push ecx
    Push(c, c.eax);  // 006B6DDB push eax
    CallAt(c, R32(0x922618u), 0x006B6DE2);  // 006B6DDC call [0x00922618]
    c.eax = R32(0x921F94u);  // 006B6DE2 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B6DE7 add esp, 0x08
    if (c.eax != 0) {  // 006B6DEC jz 0x006B6DF3
        c.eax = c.eax + 0x4u;  // 006B6DEE add eax, 0x04
        goto loc_006B6DF5;  // 006B6DF1 jmp 0x006B6DF5
    }
    c.eax = 0u;  // 006B6DF3 xor eax, eax
loc_006B6DF5:
    c.esi = R32(c.eax);  // 006B6DF5 mov esi, [eax]
    Push(c, 0xCu);  // 006B6DF7 push 0x0C
    CallAt(c, R32(0x922928u), 0x006B6DFF);  // 006B6DF9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B6DFF add esp, 0x04
    if (c.eax != 0) {  // 006B6E04 jz 0x006B6E18
        W32(c.eax, 0x7F5BA0u);  // 006B6E06 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6A0670u);  // 006B6E0C mov dword ptr [eax+0x04], 0x6A0670
        W32(c.eax + 0x8u, c.esi);  // 006B6E13 mov [eax+0x08], esi
        goto loc_006B6E1A;  // 006B6E16 jmp 0x006B6E1A
    }
    c.eax = 0u;  // 006B6E18 xor eax, eax
loc_006B6E1A:
    Push(c, 0x0u);  // 006B6E1A push 0x00
    Push(c, c.eax);  // 006B6E1C push eax
    Push(c, c.esi);  // 006B6E1D push esi
    Push(c, 0x0u);  // 006B6E1E push 0x00
    Push(c, 0x0u);  // 006B6E20 push 0x00
    Push(c, 0x0u);  // 006B6E22 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006B6E2A);  // 006B6E24 call [0x0092216C]
    c.ecx = R32(c.esp + 0x3Cu);  // 006B6E2A mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 006B6E2E add esp, 0x18
    c.edi = Pop(c);  // 006B6E31 pop edi
    c.esi = Pop(c);  // 006B6E32 pop esi
    W32(c.fs_base, c.ecx);  // 006B6E33 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B6E3A pop ebx
    c.esp = c.esp + 0x24u;  // 006B6E3B add esp, 0x24
    return Ret(c);  // 006B6E3E ret
}

// BroLvl_omaheach_Start_beach_Building5Panzers_Etc (006B77E0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("trigger_building_5"), Scr_WaitTill, the script interface's Scr_QueueNotify, Scr_HashName ("level_completed"), the script interface's Scr_QueueNotify (2 times), BroLvl_omaha_beach_DepotExplosionAnims, BroLvl_omaha_beach_SetupWehrmachtActors, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlayLoopSound, Scr_WaitTill, the script interface's GScr_PlayLoopSound, Scr_WaitTill, the script interface's GScr_GetEntArray ("depot_igc_redshirt"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrEnt_SetAnimname ("redshirt"), the script interface's G_CreateCodNote ("OhaEvt8"), Scr_WaitTill, the script interface's GScr_MusicPlay, the script interface's G_StartCodNote, the script interface's GScr_StopSound (2 times), the script interface's Ent_UseBy, the script interface's Ent_SetFlag100000, the script interface's GScr_GetEntArray ("origin_end"), the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, ScrWait_NotifyName ("fadeout"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Level_EndMission ("mons1") (notify hashes 0xFFFFFFFF, 0x194DF63D, 0x17B2C8E3, 0x40000000, 0x25635B90, 0x9479EDCB, 0x43EFF708, 0x3F000000, 0x40400000); sets to 1 the byte +0x10 of an object it holds (the level object for a notify); threads of BroLvl_omaha_beach_Building5Panzers, BroScr_LetterboxFadeOn; in an SEH frame, its script strings released
void BroLvl_omaheach_Start_beach_Building5Panzers_Etc(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006B77E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006B77E6 push 0xFFFFFFFF
    Push(c, 0x35E1C5u);  // 006B77E8 push 0x35E1C5
    Push(c, c.eax);  // 006B77ED push eax
    W32(c.fs_base, c.esp);  // 006B77EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 006B77F5 sub esp, 0x20
    Push(c, c.ebx);  // 006B77F8 push ebx
    Push(c, c.ebp);  // 006B77F9 push ebp
    Push(c, c.esi);  // 006B77FA push esi
    Push(c, c.edi);  // 006B77FB push edi
    Push(c, 0xCu);  // 006B77FC push 0x0C
    CallAt(c, R32(0x922928u), 0x006B7804);  // 006B77FE call [0x00922928]
    c.ecx = R32(c.esp + 0x44u);  // 006B7804 mov ecx, [esp+0x44]
    c.esp = c.esp + 0x4u;  // 006B7808 add esp, 0x04
    if (c.eax != 0) {  // 006B780D jz 0x006B7821
        W32(c.eax, 0x7F5BA0u);  // 006B780F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B4240u);  // 006B7815 mov dword ptr [eax+0x04], 0x6B4240
        W32(c.eax + 0x8u, c.ecx);  // 006B781C mov [eax+0x08], ecx
        goto loc_006B7823;  // 006B781F jmp 0x006B7823
    }
    c.eax = 0u;  // 006B7821 xor eax, eax
loc_006B7823:
    Push(c, 0x0u);  // 006B7823 push 0x00
    Push(c, c.eax);  // 006B7825 push eax
    Push(c, c.ecx);  // 006B7826 push ecx
    Push(c, 0x0u);  // 006B7827 push 0x00
    Push(c, 0x0u);  // 006B7829 push 0x00
    Push(c, 0x0u);  // 006B782B push 0x00
    CallAt(c, R32(0x92216Cu), 0x006B7833);  // 006B782D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006B7833 add esp, 0x18
    Push(c, 0x815FF4u);  // 006B7836 push 0x815FF4
    c.ecx = c.esp + 0x44u;  // 006B783B lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x006B7844);  // 006B783F call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 006B7844 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006B7849 push eax
    Push(c, c.ecx);  // 006B784A push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 006B784B mov [esp+0x1C], esp
    c.esi = c.esp;  // 006B784F mov esi, esp
    Push(c, 0x0u);  // 006B7851 push 0x00
    Push(c, 0x0u);  // 006B7853 push 0x00
    Push(c, 0x0u);  // 006B7855 push 0x00
    c.eax = c.esp + 0x54u;  // 006B7857 lea eax, [esp+0x54]
    Push(c, 0xD786B4Cu);  // 006B785B push 0xD786B4C
    Push(c, c.eax);  // 006B7860 push eax
    W32(c.esp + 0x54u, 0x0u);  // 006B7861 mov dword ptr [esp+0x54], 0x00
    CallAt(c, R32(0x9221C4u), 0x006B786F);  // 006B7869 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B786F add esp, 0x14
    W32(c.esi, c.eax);  // 006B7872 mov [esi], eax
    CallAt(c, 0x0011E570, 0x006B7879);  // 006B7874 call 0x0011E570
    c.edi = c.edi | 0xFFFFFFFFu;  // 006B7879 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 006B787C add esp, 0x08
    c.ecx = c.esp + 0x40u;  // 006B787F lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.edi);  // 006B7883 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x006B788C);  // 006B7887 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B788C mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006B7893 jz 0x006B789A
        c.eax = c.eax + 0x4u;  // 006B7895 add eax, 0x04
        goto loc_006B789C;  // 006B7898 jmp 0x006B789C
    }
    c.eax = 0u;  // 006B789A xor eax, eax
loc_006B789C:
    c.eax = R32(c.eax);  // 006B789C mov eax, [eax]
    Push(c, 0x194DF63Du);  // 006B789E push 0x194DF63D
    Push(c, c.eax);  // 006B78A3 push eax
    CallAt(c, R32(0x9221A4u), 0x006B78AA);  // 006B78A4 call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006B78AA mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B78AF add esp, 0x08
    if (c.eax != 0) {  // 006B78B4 jz 0x006B78BB
        c.esi = c.eax + 0x4u;  // 006B78B6 lea esi, [eax+0x04]
        goto loc_006B78BD;  // 006B78B9 jmp 0x006B78BD
    }
    c.esi = 0u;  // 006B78BB xor esi, esi
loc_006B78BD:
    c.ecx = c.esp + 0x40u;  // 006B78BD lea ecx, [esp+0x40]
    Push(c, 0x817770u);  // 006B78C1 push 0x817770
    Push(c, c.ecx);  // 006B78C6 push ecx
    CallAt(c, 0x0011D890, 0x006B78CC);  // 006B78C7 call 0x0011D890
    c.eax = R32(c.eax);  // 006B78CC mov eax, [eax]
    c.ecx = R32(c.esi);  // 006B78CE mov ecx, [esi]
    Push(c, c.eax);  // 006B78D0 push eax
    Push(c, c.ecx);  // 006B78D1 push ecx
    CallAt(c, R32(0x9221A4u), 0x006B78D8);  // 006B78D2 call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006B78D8 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B78DD add esp, 0x10
    if (c.eax != 0) {  // 006B78E2 jz 0x006B78E9
        c.eax = c.eax + 0x4u;  // 006B78E4 add eax, 0x04
        goto loc_006B78EB;  // 006B78E7 jmp 0x006B78EB
    }
    c.eax = 0u;  // 006B78E9 xor eax, eax
loc_006B78EB:
    c.eax = R32(c.eax);  // 006B78EB mov eax, [eax]
    Push(c, 0x17B2C8E3u);  // 006B78ED push 0x17B2C8E3
    Push(c, c.eax);  // 006B78F2 push eax
    CallAt(c, R32(0x9221A4u), 0x006B78F9);  // 006B78F3 call [0x009221A4]
    CallAt(c, 0x006AC4C0, 0x006B78FE);  // 006B78F9 call 0x006AC4C0
    CallAt(c, 0x006AAAA0, 0x006B7903);  // 006B78FE call 0x006AAAA0
    Push(c, 0x40000000u);  // 006B7903 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006B790D);  // 006B7908 call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 006B790D mov eax, [0x00921F94]
    c.esp = c.esp + 0xCu;  // 006B7912 add esp, 0x0C
    if (c.eax != 0) {  // 006B7917 jz 0x006B791E
        c.eax = c.eax + 0x4u;  // 006B7919 add eax, 0x04
        goto loc_006B7920;  // 006B791C jmp 0x006B7920
    }
    c.eax = 0u;  // 006B791E xor eax, eax
loc_006B7920:
    LoadSS(c, 0, R32(0x83EBA8u));  // 006B7920 movss xmm0, dword ptr [0x0083EBA8]
    c.esi = R32(c.eax);  // 006B7928 mov esi, [eax]
    Push(c, 0x14u);  // 006B792A push 0x14
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006B792C movss [esp+0x44], xmm0
    CallAt(c, R32(0x922928u), 0x006B7938);  // 006B7932 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B7938 add esp, 0x04
    if (c.eax != 0) {  // 006B793D jz 0x006B795C
        c.edx = R32(c.esp + 0x40u);  // 006B793F mov edx, [esp+0x40]
        W32(c.eax, 0x7F4BE4u);  // 006B7943 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 006B7949 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 006B7950 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 006B7953 mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 006B7956 mov byte ptr [eax+0x10], 0x01
        goto loc_006B795E;  // 006B795A jmp 0x006B795E
    }
    c.eax = 0u;  // 006B795C xor eax, eax
loc_006B795E:
    Push(c, 0x0u);  // 006B795E push 0x00
    Push(c, c.eax);  // 006B7960 push eax
    Push(c, c.esi);  // 006B7961 push esi
    Push(c, 0x0u);  // 006B7962 push 0x00
    Push(c, 0x0u);  // 006B7964 push 0x00
    Push(c, 0x0u);  // 006B7966 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006B796E);  // 006B7968 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006B796E add esp, 0x18
    Push(c, 0x818734u);  // 006B7971 push 0x818734
    c.ecx = c.esp + 0x44u;  // 006B7976 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x006B797F);  // 006B797A call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006B797F mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x8A0u);  // 006B7984 mov eax, [eax+0x8A0]
    Push(c, 0x0u);  // 006B798A push 0x00
    Push(c, 0x0u);  // 006B798C push 0x00
    Push(c, 0x25635B90u);  // 006B798E push 0x25635B90
    c.ecx = c.esp + 0x4Cu;  // 006B7993 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 006B7997 push ecx
    Push(c, c.eax);  // 006B7998 push eax
    W32(c.esp + 0x4Cu, 0x1u);  // 006B7999 mov dword ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x9221E4u), 0x006B79A7);  // 006B79A1 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 006B79A7 add esp, 0x14
    c.ecx = c.esp + 0x40u;  // 006B79AA lea ecx, [esp+0x40]
    c.ebp = c.eax;  // 006B79AE mov ebp, eax
    W32(c.esp + 0x38u, c.edi);  // 006B79B0 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x006B79B9);  // 006B79B4 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006B79B9 mov edx, [0x00921F94]
    c.eax = 0x25635B90u;  // 006B79BF mov eax, 0x25635B90
    Push(c, c.eax);  // 006B79C4 push eax
    Push(c, c.ecx);  // 006B79C5 push ecx
    c.ecx = R32(c.edx + 0x8A0u);  // 006B79C6 mov ecx, [edx+0x8A0]
    c.eax = c.esp;  // 006B79CC mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006B79CE mov [esp+0x48], esp
    W32(c.eax, c.ecx);  // 006B79D2 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006B79D9);  // 006B79D4 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006B79D9 add esp, 0x08
    Push(c, 0x818728u);  // 006B79DC push 0x818728
    c.ecx = c.esp + 0x44u;  // 006B79E1 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x006B79EA);  // 006B79E5 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006B79EA mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x854u);  // 006B79F0 mov eax, [edx+0x854]
    Push(c, 0x0u);  // 006B79F6 push 0x00
    Push(c, 0x0u);  // 006B79F8 push 0x00
    Push(c, 0x25635B90u);  // 006B79FA push 0x25635B90
    c.ecx = c.esp + 0x4Cu;  // 006B79FF lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 006B7A03 push ecx
    Push(c, c.eax);  // 006B7A04 push eax
    W32(c.esp + 0x4Cu, 0x2u);  // 006B7A05 mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x9221E4u), 0x006B7A13);  // 006B7A0D call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 006B7A13 add esp, 0x14
    c.ecx = c.esp + 0x40u;  // 006B7A16 lea ecx, [esp+0x40]
    c.ebx = c.eax;  // 006B7A1A mov ebx, eax
    W32(c.esp + 0x38u, c.edi);  // 006B7A1C mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x006B7A25);  // 006B7A20 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006B7A25 mov edx, [0x00921F94]
    c.eax = 0x25635B90u;  // 006B7A2B mov eax, 0x25635B90
    Push(c, c.eax);  // 006B7A30 push eax
    Push(c, c.ecx);  // 006B7A31 push ecx
    c.ecx = R32(c.edx + 0x854u);  // 006B7A32 mov ecx, [edx+0x854]
    c.eax = c.esp;  // 006B7A38 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006B7A3A mov [esp+0x48], esp
    W32(c.eax, c.ecx);  // 006B7A3E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006B7A45);  // 006B7A40 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006B7A45 add esp, 0x08
    Push(c, 0x818714u);  // 006B7A48 push 0x818714
    c.ecx = c.esp + 0x44u;  // 006B7A4D lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x006B7A56);  // 006B7A51 call 0x0011EB50
    Push(c, 0x0u);  // 006B7A56 push 0x00
    Push(c, 0x0u);  // 006B7A58 push 0x00
    Push(c, 0x0u);  // 006B7A5A push 0x00
    c.edx = c.esp + 0x4Cu;  // 006B7A5C lea edx, [esp+0x4C]
    Push(c, 0xD786B4Cu);  // 006B7A60 push 0xD786B4C
    Push(c, c.edx);  // 006B7A65 push edx
    W32(c.esp + 0x4Cu, 0x3u);  // 006B7A66 mov dword ptr [esp+0x4C], 0x03
    CallAt(c, R32(0x9221C4u), 0x006B7A74);  // 006B7A6E call [0x009221C4]
    Push(c, 0x0u);  // 006B7A74 push 0x00
    Push(c, c.eax);  // 006B7A76 push eax
    CallAt(c, R32(0x922520u), 0x006B7A7D);  // 006B7A77 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 006B7A7D add esp, 0x1C
    c.ecx = c.esp + 0x40u;  // 006B7A80 lea ecx, [esp+0x40]
    c.esi = c.eax;  // 006B7A84 mov esi, eax
    W32(c.esp + 0x38u, c.edi);  // 006B7A86 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x006B7A8F);  // 006B7A8A call 0x0011D640
    Push(c, 0x7F6000u);  // 006B7A8F push 0x7F6000
    Push(c, c.ecx);  // 006B7A94 push ecx
    c.eax = c.esp;  // 006B7A95 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006B7A97 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 006B7A9B mov [eax], esi
    CallAt(c, 0x0011E750, 0x006B7AA2);  // 006B7A9D call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006B7AA2 add esp, 0x08
    Push(c, 0x80C900u);  // 006B7AA5 push 0x80C900
    c.ecx = c.esp + 0x44u;  // 006B7AAA lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x006B7AB3);  // 006B7AAE call 0x0011EB50
    Push(c, c.ecx);  // 006B7AB3 push ecx
    c.eax = c.esp + 0x44u;  // 006B7AB4 lea eax, [esp+0x44]
    c.ecx = c.esp;  // 006B7AB8 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006B7ABA mov [esp+0x18], esp
    Push(c, c.eax);  // 006B7ABE push eax
    W32(c.esp + 0x40u, 0x4u);  // 006B7ABF mov dword ptr [esp+0x40], 0x04
    CallAt(c, 0x0011D5E0, 0x006B7ACC);  // 006B7AC7 call 0x0011D5E0
    Push(c, c.esi);  // 006B7ACC push esi
    CallAt(c, R32(0x922C44u), 0x006B7AD3);  // 006B7ACD call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006B7AD3 add esp, 0x08
    c.ecx = c.esp + 0x40u;  // 006B7AD6 lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.edi);  // 006B7ADA mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x006B7AE3);  // 006B7ADE call 0x0011D640
    Push(c, 0x81870Cu);  // 006B7AE3 push 0x81870C
    c.ecx = c.esp + 0x44u;  // 006B7AE8 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x006B7AF1);  // 006B7AEC call 0x0011EB50
    c.eax = R32(c.esp + 0x40u);  // 006B7AF1 mov eax, [esp+0x40]
    ua = c.eax;
    W32(c.esp + 0x38u, 0x5u);  // 006B7AF7 mov dword ptr [esp+0x38], 0x05
    if (ua != 0) {  // 006B7AFF jz 0x006B7B06
        c.eax = c.eax + 0x6u;  // 006B7B01 add eax, 0x06
        goto loc_006B7B08;  // 006B7B04 jmp 0x006B7B08
    }
    c.eax = 0u;  // 006B7B06 xor eax, eax
loc_006B7B08:
    Push(c, 0x1u);  // 006B7B08 push 0x01
    Push(c, 0x0u);  // 006B7B0A push 0x00
    Push(c, 0x0u);  // 006B7B0C push 0x00
    Push(c, 0x9479EDCBu);  // 006B7B0E push 0x9479EDCB
    Push(c, c.eax);  // 006B7B13 push eax
    CallAt(c, R32(0x922A30u), 0x006B7B1A);  // 006B7B14 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 006B7B1A add esp, 0x14
    c.ecx = c.esp + 0x40u;  // 006B7B1D lea ecx, [esp+0x40]
    c.esi = c.eax;  // 006B7B21 mov esi, eax
    W32(c.esp + 0x38u, c.edi);  // 006B7B23 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x006B7B2C);  // 006B7B27 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B7B2C mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006B7B33 jz 0x006B7B3A
        c.ecx = c.eax + 0x4u;  // 006B7B35 lea ecx, [eax+0x04]
        goto loc_006B7B3C;  // 006B7B38 jmp 0x006B7B3C
    }
    c.ecx = 0u;  // 006B7B3A xor ecx, ecx
loc_006B7B3C:
    c.eax = 0x9479EDCBu;  // 006B7B3C mov eax, 0x9479EDCB
    Push(c, c.eax);  // 006B7B41 push eax
    Push(c, c.ecx);  // 006B7B42 push ecx
    c.ecx = R32(c.ecx);  // 006B7B43 mov ecx, [ecx]
    c.eax = c.esp;  // 006B7B45 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006B7B47 mov [esp+0x48], esp
    W32(c.eax, c.ecx);  // 006B7B4B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006B7B52);  // 006B7B4D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006B7B52 add esp, 0x08
    Push(c, 0x8186FCu);  // 006B7B55 push 0x8186FC
    c.ecx = c.esp + 0x44u;  // 006B7B5A lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x006B7B63);  // 006B7B5E call 0x0011EB50
    c.edx = c.esp + 0x40u;  // 006B7B63 lea edx, [esp+0x40]
    Push(c, c.edx);  // 006B7B67 push edx
    W32(c.esp + 0x3Cu, 0x6u);  // 006B7B68 mov dword ptr [esp+0x3C], 0x06
    CallAt(c, R32(0x922308u), 0x006B7B76);  // 006B7B70 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 006B7B76 add esp, 0x04
    c.ecx = c.esp + 0x40u;  // 006B7B79 lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.edi);  // 006B7B7D mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x006B7B86);  // 006B7B81 call 0x0011D640
    Push(c, 0x0u);  // 006B7B86 push 0x00
    Push(c, 0x43EFF708u);  // 006B7B88 push 0x43EFF708
    Push(c, c.esi);  // 006B7B8D push esi
    CallAt(c, R32(0x922A34u), 0x006B7B94);  // 006B7B8E call [0x00922A34]
    Push(c, c.ebp);  // 006B7B94 push ebp
    CallAt(c, R32(0x9221ECu), 0x006B7B9B);  // 006B7B95 call [0x009221EC]
    Push(c, c.ebx);  // 006B7B9B push ebx
    CallAt(c, R32(0x9221ECu), 0x006B7BA2);  // 006B7B9C call [0x009221EC]
    c.eax = R32(0x921F94u);  // 006B7BA2 mov eax, [0x00921F94]
    c.ecx = R32(0x921FA8u);  // 006B7BA7 mov ecx, [0x00921FA8]
    c.eax = R32(c.eax + 0x9B0u);  // 006B7BAD mov eax, [eax+0x9B0]
    Push(c, c.ecx);  // 006B7BB3 push ecx
    Push(c, c.eax);  // 006B7BB4 push eax
    CallAt(c, R32(0x92252Cu), 0x006B7BBB);  // 006B7BB5 call [0x0092252C]
    c.edx = R32(0x921FA8u);  // 006B7BBB mov edx, [0x00921FA8]
    Push(c, 0x0u);  // 006B7BC1 push 0x00
    Push(c, c.edx);  // 006B7BC3 push edx
    CallAt(c, R32(0x92281Cu), 0x006B7BCA);  // 006B7BC4 call [0x0092281C]
    c.esp = c.esp + 0x24u;  // 006B7BCA add esp, 0x24
    Push(c, 0x8186F0u);  // 006B7BCD push 0x8186F0
    c.ecx = c.esp + 0x44u;  // 006B7BD2 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x006B7BDB);  // 006B7BD6 call 0x0011EB50
    Push(c, 0x0u);  // 006B7BDB push 0x00
    Push(c, 0x0u);  // 006B7BDD push 0x00
    Push(c, 0x0u);  // 006B7BDF push 0x00
    c.eax = c.esp + 0x4Cu;  // 006B7BE1 lea eax, [esp+0x4C]
    Push(c, 0xD786B4Cu);  // 006B7BE5 push 0xD786B4C
    Push(c, c.eax);  // 006B7BEA push eax
    W32(c.esp + 0x4Cu, 0x7u);  // 006B7BEB mov dword ptr [esp+0x4C], 0x07
    CallAt(c, R32(0x9221C4u), 0x006B7BF9);  // 006B7BF3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B7BF9 add esp, 0x14
    c.ecx = c.esp + 0x40u;  // 006B7BFC lea ecx, [esp+0x40]
    c.ebx = c.eax;  // 006B7C00 mov ebx, eax
    W32(c.esp + 0x38u, c.edi);  // 006B7C02 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x006B7C0B);  // 006B7C06 call 0x0011D640
    Push(c, 0x83AB88u);  // 006B7C0B push 0x83AB88
    c.ecx = c.esp + 0x44u;  // 006B7C10 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x006B7C19);  // 006B7C14 call 0x0011EB50
    c.ecx = R32(0x921FA8u);  // 006B7C19 mov ecx, [0x00921FA8]
    Push(c, c.ecx);  // 006B7C1F push ecx
    c.edx = c.esp + 0x28u;  // 006B7C20 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006B7C24 push edx
    W32(c.esp + 0x40u, 0x8u);  // 006B7C25 mov dword ptr [esp+0x40], 0x08
    CallAt(c, R32(0x922B20u), 0x006B7C33);  // 006B7C2D call [0x00922B20]
    c.ecx = R32(c.eax);  // 006B7C33 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 006B7C35 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 006B7C39 mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 006B7C3C mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 006B7C40 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 006B7C43 push 0x00
    c.ecx = c.esp + 0x24u;  // 006B7C45 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006B7C49 push ecx
    c.edx = c.esp + 0x50u;  // 006B7C4A lea edx, [esp+0x50]
    Push(c, c.edx);  // 006B7C4E push edx
    W32(c.esp + 0x34u, c.eax);  // 006B7C4F mov [esp+0x34], eax
    CallAt(c, R32(0x9222F0u), 0x006B7C59);  // 006B7C53 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006B7C59 add esp, 0x14
    c.esi = c.eax;  // 006B7C5C mov esi, eax
    c.ecx = c.esp + 0x40u;  // 006B7C5E lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, c.edi);  // 006B7C62 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x006B7C6B);  // 006B7C66 call 0x0011D640
    c.eax = R32(0x921FA8u);  // 006B7C6B mov eax, [0x00921FA8]
    Push(c, c.esi);  // 006B7C70 push esi
    Push(c, c.eax);  // 006B7C71 push eax
    CallAt(c, R32(0x9224FCu), 0x006B7C78);  // 006B7C72 call [0x009224FC]
    c.ecx = c.esp + 0x2Cu;  // 006B7C78 lea ecx, [esp+0x2C]
    Push(c, c.ebx);  // 006B7C7C push ebx
    Push(c, c.ecx);  // 006B7C7D push ecx
    CallAt(c, R32(0x922B20u), 0x006B7C84);  // 006B7C7E call [0x00922B20]
    c.edx = R32(c.eax);  // 006B7C84 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 006B7C86 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 006B7C8A mov ecx, [eax+0x04]
    Push(c, 0x3F000000u);  // 006B7C8D push 0x3F000000
    Push(c, 0x3F000000u);  // 006B7C92 push 0x3F000000
    W32(c.esp + 0x34u, c.ecx);  // 006B7C97 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 006B7C9B mov edx, [eax+0x08]
    Push(c, 0x40400000u);  // 006B7C9E push 0x40400000
    c.eax = c.esp + 0x34u;  // 006B7CA3 lea eax, [esp+0x34]
    Push(c, c.eax);  // 006B7CA7 push eax
    Push(c, c.esi);  // 006B7CA8 push esi
    W32(c.esp + 0x44u, c.edx);  // 006B7CA9 mov [esp+0x44], edx
    CallAt(c, R32(0x922794u), 0x006B7CB3);  // 006B7CAD call [0x00922794]
    c.esp = c.esp + 0x24u;  // 006B7CB3 add esp, 0x24
    Push(c, 0x8186E8u);  // 006B7CB6 push 0x8186E8
    Push(c, c.ecx);  // 006B7CBB push ecx
    c.ecx = R32(0x921F94u);  // 006B7CBC mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x8A0u);  // 006B7CC2 mov edx, [ecx+0x8A0]
    c.eax = c.esp;  // 006B7CC8 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006B7CCA mov [esp+0x48], esp
    W32(c.eax, c.edx);  // 006B7CCE mov [eax], edx
    CallAt(c, 0x0011E750, 0x006B7CD5);  // 006B7CD0 call 0x0011E750
    c.eax = R32(0x921F94u);  // 006B7CD5 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B7CDA add esp, 0x08
    if (c.eax != 0) {  // 006B7CDF jz 0x006B7CE6
        c.eax = c.eax + 0x4u;  // 006B7CE1 add eax, 0x04
        goto loc_006B7CE8;  // 006B7CE4 jmp 0x006B7CE8
    }
    c.eax = 0u;  // 006B7CE6 xor eax, eax
loc_006B7CE8:
    c.esi = R32(c.eax);  // 006B7CE8 mov esi, [eax]
    Push(c, 0xCu);  // 006B7CEA push 0x0C
    CallAt(c, R32(0x922928u), 0x006B7CF2);  // 006B7CEC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B7CF2 add esp, 0x04
    if (c.eax != 0) {  // 006B7CF7 jz 0x006B7D0B
        W32(c.eax, 0x7F5BA0u);  // 006B7CF9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6963B0u);  // 006B7CFF mov dword ptr [eax+0x04], 0x6963B0
        W32(c.eax + 0x8u, c.esi);  // 006B7D06 mov [eax+0x08], esi
        goto loc_006B7D0D;  // 006B7D09 jmp 0x006B7D0D
    }
    c.eax = 0u;  // 006B7D0B xor eax, eax
loc_006B7D0D:
    Push(c, 0x0u);  // 006B7D0D push 0x00
    Push(c, c.eax);  // 006B7D0F push eax
    Push(c, c.esi);  // 006B7D10 push esi
    Push(c, 0x0u);  // 006B7D11 push 0x00
    Push(c, 0x0u);  // 006B7D13 push 0x00
    Push(c, 0x0u);  // 006B7D15 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006B7D1D);  // 006B7D17 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006B7D1D add esp, 0x18
    Push(c, 0x82BCB8u);  // 006B7D20 push 0x82BCB8
    c.ecx = c.esp + 0x14u;  // 006B7D25 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B7D2E);  // 006B7D29 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 006B7D2E lea eax, [esp+0x10]
    Push(c, c.eax);  // 006B7D32 push eax
    W32(c.esp + 0x3Cu, 0x9u);  // 006B7D33 mov dword ptr [esp+0x3C], 0x09
    CallAt(c, R32(0x922434u), 0x006B7D41);  // 006B7D3B call [0x00922434]
    c.esp = c.esp + 0x4u;  // 006B7D41 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 006B7D44 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.edi);  // 006B7D48 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x006B7D51);  // 006B7D4C call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 006B7D51 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 006B7D55 pop edi
    c.esi = Pop(c);  // 006B7D56 pop esi
    c.ebp = Pop(c);  // 006B7D57 pop ebp
    W32(c.fs_base, c.ecx);  // 006B7D58 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B7D5F pop ebx
    c.esp = c.esp + 0x2Cu;  // 006B7D60 add esp, 0x2C
    return Ret(c);  // 006B7D63 ret
}

// BroLvl_omaha_beach_Building3 (006B9D00): calls the script interface's GScr_GetEntArray ("trigger_building_3"), Scr_WaitTill, BroLvl_omaha_beach_BunkerExplosions, the script interface's Scr_QueueNotify (3 times), DynArray_Resize4_PROLOGUE, BroLvl_omaheach_Call2FE3B0ByName, the script interface's Scr_SetObjectiveState ("done"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO ("building_4_squad_done", "building_4_squad_1"), Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO ("building_4_squad_done", "building_4_squad_2"), the script interface's Scr_RandomInt, the script interface's GScr_PlaySoundWithNotify ("SQD_SMI_CHA_02_NiceShotMa"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("OMA_E07L04r_SMI_Morekraut"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (2 times), the script interface's Scr_QueueNotify (2 times), Scr_StartThreadFunctor1, the script interface's Scr_RandomFloat, Scr_Wait, Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO ("level_completed", "end_road_squad"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x1822C7FE, 0x4CD6F645, 0xA06FB168, 0x40000000, 0xFB8308CA, 0x17B2C8E0); threads of BroScr_SquadManagerSpawnSquad, BroLvl_omaha_beach_DepotScene; in an SEH frame, its script strings released
void BroLvl_omaha_beach_Building3(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006B9D00 push 0xFFFFFFFF
    Push(c, 0x35E416u);  // 006B9D02 push 0x35E416
    c.eax = R32(c.fs_base);  // 006B9D07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B9D0D push eax
    W32(c.fs_base, c.esp);  // 006B9D0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 006B9D15 sub esp, 0x1C
    Push(c, c.ebx);  // 006B9D18 push ebx
    Push(c, c.ebp);  // 006B9D19 push ebp
    Push(c, c.esi);  // 006B9D1A push esi
    Push(c, c.edi);  // 006B9D1B push edi
    Push(c, 0x818850u);  // 006B9D1C push 0x818850
    c.ecx = c.esp + 0x14u;  // 006B9D21 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B9D2A);  // 006B9D25 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 006B9D2A mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006B9D2F push eax
    Push(c, c.ecx);  // 006B9D30 push ecx
    c.edi = 0u;  // 006B9D31 xor edi, edi
    W32(c.esp + 0x24u, c.esp);  // 006B9D33 mov [esp+0x24], esp
    c.esi = c.esp;  // 006B9D37 mov esi, esp
    Push(c, c.edi);  // 006B9D39 push edi
    Push(c, c.edi);  // 006B9D3A push edi
    Push(c, c.edi);  // 006B9D3B push edi
    c.eax = c.esp + 0x24u;  // 006B9D3C lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 006B9D40 push 0xD786B4C
    Push(c, c.eax);  // 006B9D45 push eax
    W32(c.esp + 0x50u, c.edi);  // 006B9D46 mov [esp+0x50], edi
    CallAt(c, R32(0x9221C4u), 0x006B9D50);  // 006B9D4A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B9D50 add esp, 0x14
    W32(c.esi, c.eax);  // 006B9D53 mov [esi], eax
    CallAt(c, 0x0011E570, 0x006B9D5A);  // 006B9D55 call 0x0011E570
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 006B9D5A or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 006B9D5D add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006B9D60 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.ebp);  // 006B9D64 mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x006B9D6D);  // 006B9D68 call 0x0011D640
    CallAt(c, 0x006AB6E0, 0x006B9D72);  // 006B9D6D call 0x006AB6E0
    c.eax = R32(0x921F94u);  // 006B9D72 mov eax, [0x00921F94]
    if (c.eax != c.edi) {  // 006B9D79 jz 0x006B9D80
        c.eax = c.eax + 0x4u;  // 006B9D7B add eax, 0x04
        goto loc_006B9D82;  // 006B9D7E jmp 0x006B9D82
    }
    c.eax = 0u;  // 006B9D80 xor eax, eax
loc_006B9D82:
    c.eax = R32(c.eax);  // 006B9D82 mov eax, [eax]
    Push(c, 0x1822C7FEu);  // 006B9D84 push 0x1822C7FE
    Push(c, c.eax);  // 006B9D89 push eax
    CallAt(c, R32(0x9221A4u), 0x006B9D90);  // 006B9D8A call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006B9D90 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B9D95 add esp, 0x08
    if (c.eax != c.edi) {  // 006B9D9A jz 0x006B9DA1
        c.eax = c.eax + 0x4u;  // 006B9D9C add eax, 0x04
        goto loc_006B9DA3;  // 006B9D9F jmp 0x006B9DA3
    }
    c.eax = 0u;  // 006B9DA1 xor eax, eax
loc_006B9DA3:
    c.eax = R32(c.eax);  // 006B9DA3 mov eax, [eax]
    Push(c, 0x4CD6F645u);  // 006B9DA5 push 0x4CD6F645
    Push(c, c.eax);  // 006B9DAA push eax
    CallAt(c, R32(0x9221A4u), 0x006B9DB1);  // 006B9DAB call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006B9DB1 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B9DB6 add esp, 0x08
    if (c.eax != c.edi) {  // 006B9DBB jz 0x006B9DC2
        c.eax = c.eax + 0x4u;  // 006B9DBD add eax, 0x04
        goto loc_006B9DC4;  // 006B9DC0 jmp 0x006B9DC4
    }
    c.eax = 0u;  // 006B9DC2 xor eax, eax
loc_006B9DC4:
    c.eax = R32(c.eax);  // 006B9DC4 mov eax, [eax]
    Push(c, 0xA06FB168u);  // 006B9DC6 push 0xA06FB168
    Push(c, c.eax);  // 006B9DCB push eax
    CallAt(c, R32(0x9221A4u), 0x006B9DD2);  // 006B9DCC call [0x009221A4]
    c.esi = R32(0x921F94u);  // 006B9DD2 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA10u);  // 006B9DD8 mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 006B9DDE add esi, 0xA08
    c.esp = c.esp + 0x8u;  // 006B9DE4 add esp, 0x08
    if (c.eax <= 0x2u) {  // 006B9DEA jnbe 0x006B9DF7
        Push(c, 0x6u);  // 006B9DEC push 0x06
        Push(c, 0x3u);  // 006B9DEE push 0x03
        c.ecx = c.esi;  // 006B9DF0 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006B9DF7);  // 006B9DF2 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 006B9DF7 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 006B9DF9 add eax, 0x08
    c.ebx = 0x1u;  // 006B9DFC mov ebx, 0x01
    W32(c.eax, c.ebx);  // 006B9E01 mov [eax], ebx
    c.eax = R32(0x921F94u);  // 006B9E03 mov eax, [0x00921F94]
    W32(c.eax + 0xA80u, R32(c.eax + 0xA80u) - 1u);  // 006B9E08 dec [eax+0xA80]
    CallAt(c, 0x00697700, 0x006B9E13);  // 006B9E0E call 0x00697700
    Push(c, 0x83AE34u);  // 006B9E13 push 0x83AE34
    c.ecx = c.esp + 0x14u;  // 006B9E18 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B9E21);  // 006B9E1C call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 006B9E21 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x850u);  // 006B9E27 mov eax, [ecx+0x850]
    c.edx = c.esp + 0x10u;  // 006B9E2D lea edx, [esp+0x10]
    c.eax = c.eax + 0x3u;  // 006B9E31 add eax, 0x03
    Push(c, c.edx);  // 006B9E34 push edx
    Push(c, c.eax);  // 006B9E35 push eax
    W32(c.esp + 0x3Cu, c.ebx);  // 006B9E36 mov [esp+0x3C], ebx
    CallAt(c, R32(0x9222BCu), 0x006B9E40);  // 006B9E3A call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006B9E40 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006B9E43 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.ebp);  // 006B9E47 mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x006B9E50);  // 006B9E4B call 0x0011D640
    Push(c, 0xCu);  // 006B9E50 push 0x0C
    CallAt(c, R32(0x922928u), 0x006B9E58);  // 006B9E52 call [0x00922928]
    c.esi = R32(c.esp + 0x40u);  // 006B9E58 mov esi, [esp+0x40]
    c.esp = c.esp + 0x4u;  // 006B9E5C add esp, 0x04
    if (c.eax != c.edi) {  // 006B9E61 jz 0x006B9E75
        W32(c.eax, 0x7F5BA0u);  // 006B9E63 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6AA0C0u);  // 006B9E69 mov dword ptr [eax+0x04], 0x6AA0C0
        W32(c.eax + 0x8u, c.esi);  // 006B9E70 mov [eax+0x08], esi
        goto loc_006B9E77;  // 006B9E73 jmp 0x006B9E77
    }
    c.eax = 0u;  // 006B9E75 xor eax, eax
loc_006B9E77:
    Push(c, c.edi);  // 006B9E77 push edi
    Push(c, c.eax);  // 006B9E78 push eax
    Push(c, c.esi);  // 006B9E79 push esi
    Push(c, c.edi);  // 006B9E7A push edi
    Push(c, c.edi);  // 006B9E7B push edi
    Push(c, c.edi);  // 006B9E7C push edi
    CallAt(c, R32(0x92216Cu), 0x006B9E83);  // 006B9E7D call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006B9E83 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0xA80u);  // 006B9E88 mov ecx, [eax+0xA80]
    c.esp = c.esp + 0x18u;  // 006B9E8E add esp, 0x18
    if (c.ecx != 0x3u) goto loc_006BA093;  // 006B9E94 jnz 0x006BA093
    Push(c, 0x818810u);  // 006B9E9A push 0x818810
    c.ecx = c.esp + 0x20u;  // 006B9E9F lea ecx, [esp+0x20]
    c.esi = c.eax + 0x4u;  // 006B9EA3 lea esi, [eax+0x04]
    CallAt(c, 0x0011EB50, 0x006B9EAB);  // 006B9EA6 call 0x0011EB50
    c.edi = c.eax;  // 006B9EAB mov edi, eax
    Push(c, 0x8187FCu);  // 006B9EAD push 0x8187FC
    c.ecx = c.esp + 0x1Cu;  // 006B9EB2 lea ecx, [esp+0x1C]
    W32(c.esp + 0x38u, 0x2u);  // 006B9EB6 mov dword ptr [esp+0x38], 0x02
    CallAt(c, 0x0011EB50, 0x006B9EC3);  // 006B9EBE call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 006B9EC3 mov ecx, [0x00921F94]
    LoadSS(c, 0, R32(0x83EB58u));  // 006B9EC9 movss xmm0, dword ptr [0x0083EB58]
    c.ecx = c.ecx + 0x9B8u;  // 006B9ED1 add ecx, 0x9B8
    Push(c, c.ecx);  // 006B9ED7 push ecx
    c.edx = c.esp + 0x40u;  // 006B9ED8 lea edx, [esp+0x40]
    Push(c, c.edx);  // 006B9EDC push edx
    Push(c, c.edi);  // 006B9EDD push edi
    c.ecx = c.esp + 0x1Cu;  // 006B9EDE lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006B9EE2 push ecx
    c.edx = c.esp + 0x24u;  // 006B9EE3 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006B9EE7 push edx
    Push(c, c.eax);  // 006B9EE8 push eax
    Push(c, c.ecx);  // 006B9EE9 push ecx
    c.ecx = R32(c.esi);  // 006B9EEA mov ecx, [esi]
    c.eax = c.esp;  // 006B9EEC mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006B9EEE mov [esp+0x44], esp
    Push(c, 0x14C5A0u);  // 006B9EF2 push 0x14C5A0
    Push(c, 0x0u);  // 006B9EF7 push 0x00
    Push(c, 0x0u);  // 006B9EF9 push 0x00
    Push(c, 0x0u);  // 006B9EFB push 0x00
    Push(c, 0x0u);  // 006B9EFD push 0x00
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 006B9EFF mov byte ptr [esp+0x64], 0x03
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 006B9F04 movss [esp+0x6C], xmm0
    W32(c.esp + 0x40u, c.ebx);  // 006B9F0A mov [esp+0x40], ebx
    W32(c.esp + 0x44u, c.ebx);  // 006B9F0E mov [esp+0x44], ebx
    W32(c.eax, c.ecx);  // 006B9F12 mov [eax], ecx
    CallAt(c, 0x00660320, 0x006B9F19);  // 006B9F14 call 0x00660320
    c.esp = c.esp + 0x30u;  // 006B9F19 add esp, 0x30
    c.ecx = c.esp + 0x18u;  // 006B9F1C lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 006B9F20 mov byte ptr [esp+0x34], 0x02
    CallAt(c, 0x0011D640, 0x006B9F2A);  // 006B9F25 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 006B9F2A lea ecx, [esp+0x1C]
    W32(c.esp + 0x34u, c.ebp);  // 006B9F2E mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x006B9F37);  // 006B9F32 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B9F37 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006B9F3E jz 0x006B9F45
        c.edi = c.eax + 0x4u;  // 006B9F40 lea edi, [eax+0x04]
        goto loc_006B9F47;  // 006B9F43 jmp 0x006B9F47
    }
    c.edi = 0u;  // 006B9F45 xor edi, edi
loc_006B9F47:
    Push(c, 0x818810u);  // 006B9F47 push 0x818810
    c.ecx = c.esp + 0x14u;  // 006B9F4C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B9F55);  // 006B9F50 call 0x0011EB50
    c.esi = c.eax;  // 006B9F55 mov esi, eax
    Push(c, 0x816118u);  // 006B9F57 push 0x816118
    c.ecx = c.esp + 0x18u;  // 006B9F5C lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, 0x4u);  // 006B9F60 mov dword ptr [esp+0x38], 0x04
    CallAt(c, 0x0011EB50, 0x006B9F6D);  // 006B9F68 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006B9F6D mov edx, [0x00921F94]
    LoadSS(c, 0, R32(0x83EB58u));  // 006B9F73 movss xmm0, dword ptr [0x0083EB58]
    c.edx = c.edx + 0xA5Cu;  // 006B9F7B add edx, 0xA5C
    Push(c, c.edx);  // 006B9F81 push edx
    c.ecx = c.esp + 0x40u;  // 006B9F82 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006B9F86 push ecx
    Push(c, c.esi);  // 006B9F87 push esi
    c.edx = c.esp + 0x28u;  // 006B9F88 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006B9F8C push edx
    c.edx = R32(c.edi);  // 006B9F8D mov edx, [edi]
    c.ecx = c.esp + 0x28u;  // 006B9F8F lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006B9F93 push ecx
    Push(c, c.eax);  // 006B9F94 push eax
    Push(c, c.ecx);  // 006B9F95 push ecx
    c.eax = c.esp;  // 006B9F96 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006B9F98 mov [esp+0x44], esp
    Push(c, 0x14C5A0u);  // 006B9F9C push 0x14C5A0
    Push(c, 0x0u);  // 006B9FA1 push 0x00
    Push(c, 0x0u);  // 006B9FA3 push 0x00
    Push(c, 0x0u);  // 006B9FA5 push 0x00
    Push(c, 0x0u);  // 006B9FA7 push 0x00
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 006B9FA9 mov byte ptr [esp+0x64], 0x05
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 006B9FAE movss [esp+0x6C], xmm0
    W32(c.esp + 0x4Cu, c.ebx);  // 006B9FB4 mov [esp+0x4C], ebx
    W32(c.esp + 0x48u, c.ebx);  // 006B9FB8 mov [esp+0x48], ebx
    W32(c.eax, c.edx);  // 006B9FBC mov [eax], edx
    CallAt(c, 0x00660320, 0x006B9FC3);  // 006B9FBE call 0x00660320
    c.esp = c.esp + 0x30u;  // 006B9FC3 add esp, 0x30
    c.ecx = c.esp + 0x14u;  // 006B9FC6 lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x4u));  // 006B9FCA mov byte ptr [esp+0x34], 0x04
    CallAt(c, 0x0011D640, 0x006B9FD4);  // 006B9FCF call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006B9FD4 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.ebp);  // 006B9FD8 mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x006B9FE1);  // 006B9FDC call 0x0011D640
    Push(c, 0x2u);  // 006B9FE1 push 0x02
    CallAt(c, R32(0x92222Cu), 0x006B9FE9);  // 006B9FE3 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 006B9FE9 add esp, 0x04
    if (c.eax == c.ebx) {  // 006B9FEE jnz 0x006BA031
        Push(c, 0x8187E0u);  // 006B9FF0 push 0x8187E0
        c.ecx = c.esp + 0x40u;  // 006B9FF5 lea ecx, [esp+0x40]
        CallAt(c, 0x0011EB50, 0x006B9FFE);  // 006B9FF9 call 0x0011EB50
        c.eax = R32(0x921F94u);  // 006B9FFE mov eax, [0x00921F94]
        c.eax = R32(c.eax + 0x968u);  // 006BA003 mov eax, [eax+0x968]
        Push(c, 0x0u);  // 006BA009 push 0x00
        Push(c, 0x0u);  // 006BA00B push 0x00
        c.ecx = c.esp + 0x44u;  // 006BA00D lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 006BA011 push ecx
        Push(c, c.eax);  // 006BA012 push eax
        W32(c.esp + 0x44u, 0x6u);  // 006BA013 mov dword ptr [esp+0x44], 0x06
        CallAt(c, R32(0x92220Cu), 0x006BA021);  // 006BA01B call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 006BA021 add esp, 0x10
        c.ecx = c.esp + 0x3Cu;  // 006BA024 lea ecx, [esp+0x3C]
        W32(c.esp + 0x34u, c.ebp);  // 006BA028 mov [esp+0x34], ebp
        CallAt(c, 0x0011D640, 0x006BA031);  // 006BA02C call 0x0011D640
    }
    Push(c, 0x40000000u);  // 006BA031 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006BA03B);  // 006BA036 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006BA03B add esp, 0x04
    Push(c, 0x816EA0u);  // 006BA03E push 0x816EA0
    c.ecx = c.esp + 0x40u;  // 006BA043 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x006BA04C);  // 006BA047 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006BA04C mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x968u);  // 006BA052 mov eax, [edx+0x968]
    Push(c, 0x0u);  // 006BA058 push 0x00
    Push(c, 0x0u);  // 006BA05A push 0x00
    c.ecx = c.esp + 0x44u;  // 006BA05C lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 006BA060 push ecx
    Push(c, c.eax);  // 006BA061 push eax
    W32(c.esp + 0x44u, 0x7u);  // 006BA062 mov dword ptr [esp+0x44], 0x07
    CallAt(c, R32(0x92220Cu), 0x006BA070);  // 006BA06A call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006BA070 add esp, 0x10
    c.ecx = c.esp + 0x3Cu;  // 006BA073 lea ecx, [esp+0x3C]
    W32(c.esp + 0x34u, c.ebp);  // 006BA077 mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x006BA080);  // 006BA07B call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 006BA080 mov ecx, [esp+0x2C]
    W32(c.fs_base, c.ecx);  // 006BA084 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 006BA08B pop edi
    c.esi = Pop(c);  // 006BA08C pop esi
    c.ebp = Pop(c);  // 006BA08D pop ebp
    c.ebx = Pop(c);  // 006BA08E pop ebx
    c.esp = c.esp + 0x28u;  // 006BA08F add esp, 0x28
    return Ret(c);  // 006BA092 ret
loc_006BA093:
    if (c.ecx == c.ebx) {  // 006BA095 jnz 0x006BA0FC
        Push(c, 0xCu);  // 006BA097 push 0x0C
        CallAt(c, R32(0x922928u), 0x006BA09F);  // 006BA099 call [0x00922928]
        c.esp = c.esp + 0x4u;  // 006BA09F add esp, 0x04
        if (c.eax != c.edi) {  // 006BA0A4 jz 0x006BA0D8
            Push(c, c.edi);  // 006BA0A6 push edi
            Push(c, c.eax);  // 006BA0A7 push eax
            Push(c, c.esi);  // 006BA0A8 push esi
            Push(c, c.edi);  // 006BA0A9 push edi
            Push(c, c.edi);  // 006BA0AA push edi
            W32(c.eax, 0x7F5BA0u);  // 006BA0AB mov dword ptr [eax], 0x7F5BA0
            W32(c.eax + 0x4u, 0x6AA170u);  // 006BA0B1 mov dword ptr [eax+0x04], 0x6AA170
            Push(c, c.edi);  // 006BA0B8 push edi
            W32(c.eax + 0x8u, c.esi);  // 006BA0B9 mov [eax+0x08], esi
            CallAt(c, R32(0x92216Cu), 0x006BA0C2);  // 006BA0BC call [0x0092216C]
            c.esp = c.esp + 0x18u;  // 006BA0C2 add esp, 0x18
            c.ecx = R32(c.esp + 0x2Cu);  // 006BA0C5 mov ecx, [esp+0x2C]
            W32(c.fs_base, c.ecx);  // 006BA0C9 mov fs:[0x00000000], ecx
            c.edi = Pop(c);  // 006BA0D0 pop edi
            c.esi = Pop(c);  // 006BA0D1 pop esi
            c.ebp = Pop(c);  // 006BA0D2 pop ebp
            c.ebx = Pop(c);  // 006BA0D3 pop ebx
            c.esp = c.esp + 0x28u;  // 006BA0D4 add esp, 0x28
            return Ret(c);  // 006BA0D7 ret
        }
        Push(c, c.edi);  // 006BA0D8 push edi
        c.eax = 0u;  // 006BA0D9 xor eax, eax
        Push(c, c.eax);  // 006BA0DB push eax
        Push(c, c.esi);  // 006BA0DC push esi
        Push(c, c.edi);  // 006BA0DD push edi
        Push(c, c.edi);  // 006BA0DE push edi
        Push(c, c.edi);  // 006BA0DF push edi
        CallAt(c, R32(0x92216Cu), 0x006BA0E6);  // 006BA0E0 call [0x0092216C]
        c.esp = c.esp + 0x18u;  // 006BA0E6 add esp, 0x18
        c.ecx = R32(c.esp + 0x2Cu);  // 006BA0E9 mov ecx, [esp+0x2C]
        W32(c.fs_base, c.ecx);  // 006BA0ED mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 006BA0F4 pop edi
        c.esi = Pop(c);  // 006BA0F5 pop esi
        c.ebp = Pop(c);  // 006BA0F6 pop ebp
        c.ebx = Pop(c);  // 006BA0F7 pop ebx
        c.esp = c.esp + 0x28u;  // 006BA0F8 add esp, 0x28
        return Ret(c);  // 006BA0FB ret
    }
    if (int32_t(c.ecx) > int32_t(c.edi)) goto loc_006BA23E;  // 006BA0FE jnle 0x006BA23E
    c.eax = R32(c.eax + 0x4u);  // 006BA104 mov eax, [eax+0x04]
    Push(c, 0xFB8308CAu);  // 006BA107 push 0xFB8308CA
    Push(c, c.eax);  // 006BA10C push eax
    CallAt(c, R32(0x9221A4u), 0x006BA113);  // 006BA10D call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006BA113 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006BA118 add esp, 0x08
    if (c.eax != c.edi) {  // 006BA11D jz 0x006BA124
        c.eax = c.eax + 0x4u;  // 006BA11F add eax, 0x04
        goto loc_006BA126;  // 006BA122 jmp 0x006BA126
    }
    c.eax = 0u;  // 006BA124 xor eax, eax
loc_006BA126:
    c.eax = R32(c.eax);  // 006BA126 mov eax, [eax]
    Push(c, 0x17B2C8E0u);  // 006BA128 push 0x17B2C8E0
    Push(c, c.eax);  // 006BA12D push eax
    CallAt(c, R32(0x9221A4u), 0x006BA134);  // 006BA12E call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 006BA134 add esp, 0x04
    c.eax = c.esp;  // 006BA137 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006BA139 mov [esp+0x40], esp
    Push(c, 0x6B77E0u);  // 006BA13D push 0x6B77E0
    Push(c, c.edi);  // 006BA142 push edi
    Push(c, c.edi);  // 006BA143 push edi
    Push(c, c.edi);  // 006BA144 push edi
    Push(c, c.edi);  // 006BA145 push edi
    W32(c.eax, c.esi);  // 006BA146 mov [eax], esi
    CallAt(c, 0x0011A910, 0x006BA14D);  // 006BA148 call 0x0011A910
    Push(c, 0x40000000u);  // 006BA14D push 0x40000000
    CallAt(c, R32(0x922230u), 0x006BA158);  // 006BA152 call [0x00922230]
    FstpF(c, c.esp + 0x18u);  // 006BA158 fstp [esp+0x18]
    c.esp = c.esp + 0x18u;  // 006BA15C add esp, 0x18
    CallAt(c, 0x0011E4F0, 0x006BA164);  // 006BA15F call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 006BA164 mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006BA169 add esp, 0x04
    if (c.eax != c.edi) {  // 006BA16E jz 0x006BA173
        c.edi = c.eax + 0x4u;  // 006BA170 lea edi, [eax+0x04]
    }
    Push(c, 0x817770u);  // 006BA173 push 0x817770
    c.ecx = c.esp + 0x28u;  // 006BA178 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006BA181);  // 006BA17C call 0x0011EB50
    c.esi = c.eax;  // 006BA181 mov esi, eax
    Push(c, 0x8187B4u);  // 006BA183 push 0x8187B4
    c.ecx = c.esp + 0x24u;  // 006BA188 lea ecx, [esp+0x24]
    W32(c.esp + 0x38u, 0x8u);  // 006BA18C mov dword ptr [esp+0x38], 0x08
    CallAt(c, 0x0011EB50, 0x006BA199);  // 006BA194 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006BA199 mov edx, [0x00921F94]
    LoadSS(c, 0, R32(0x83EB58u));  // 006BA19F movss xmm0, dword ptr [0x0083EB58]
    c.edx = c.edx + 0x9B8u;  // 006BA1A7 add edx, 0x9B8
    Push(c, c.edx);  // 006BA1AD push edx
    c.ecx = c.esp + 0x40u;  // 006BA1AE lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006BA1B2 push ecx
    Push(c, c.esi);  // 006BA1B3 push esi
    c.edx = c.esp + 0x28u;  // 006BA1B4 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006BA1B8 push edx
    c.edx = R32(c.edi);  // 006BA1B9 mov edx, [edi]
    c.ecx = c.esp + 0x28u;  // 006BA1BB lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006BA1BF push ecx
    Push(c, c.eax);  // 006BA1C0 push eax
    Push(c, c.ecx);  // 006BA1C1 push ecx
    c.eax = c.esp;  // 006BA1C2 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006BA1C4 mov [esp+0x44], esp
    Push(c, 0x14C5A0u);  // 006BA1C8 push 0x14C5A0
    Push(c, 0x0u);  // 006BA1CD push 0x00
    Push(c, 0x0u);  // 006BA1CF push 0x00
    Push(c, 0x0u);  // 006BA1D1 push 0x00
    Push(c, 0x0u);  // 006BA1D3 push 0x00
    W8(c.esp + 0x64u, uint8_t(0x9u));  // 006BA1D5 mov byte ptr [esp+0x64], 0x09
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 006BA1DA movss [esp+0x6C], xmm0
    W32(c.esp + 0x4Cu, 0x2u);  // 006BA1E0 mov dword ptr [esp+0x4C], 0x02
    W32(c.esp + 0x48u, c.ebx);  // 006BA1E8 mov [esp+0x48], ebx
    W32(c.eax, c.edx);  // 006BA1EC mov [eax], edx
    CallAt(c, 0x00660320, 0x006BA1F3);  // 006BA1EE call 0x00660320
    c.esp = c.esp + 0x30u;  // 006BA1F3 add esp, 0x30
    c.ecx = c.esp + 0x20u;  // 006BA1F6 lea ecx, [esp+0x20]
    W8(c.esp + 0x34u, uint8_t(0x8u));  // 006BA1FA mov byte ptr [esp+0x34], 0x08
    CallAt(c, 0x0011D640, 0x006BA204);  // 006BA1FF call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 006BA204 lea ecx, [esp+0x24]
    W32(c.esp + 0x34u, c.ebp);  // 006BA208 mov [esp+0x34], ebp
    CallAt(c, 0x0011D640, 0x006BA211);  // 006BA20C call 0x0011D640
    c.eax = R32(0x921F94u);  // 006BA211 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006BA218 jz 0x006BA21F
        c.eax = c.eax + 0x4u;  // 006BA21A add eax, 0x04
        goto loc_006BA221;  // 006BA21D jmp 0x006BA221
    }
    c.eax = 0u;  // 006BA21F xor eax, eax
loc_006BA221:
    c.eax = R32(c.eax);  // 006BA221 mov eax, [eax]
    Push(c, 0xA06FB168u);  // 006BA223 push 0xA06FB168
    Push(c, c.eax);  // 006BA228 push eax
    CallAt(c, R32(0x9221A4u), 0x006BA22F);  // 006BA229 call [0x009221A4]
    c.ecx = R32(0x921F94u);  // 006BA22F mov ecx, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006BA235 add esp, 0x08
    W8(c.ecx + 0x974u, uint8_t((c.ebx & 0xFF)));  // 006BA238 mov byte ptr [ecx+0x974], bl
loc_006BA23E:
    c.ecx = R32(c.esp + 0x2Cu);  // 006BA23E mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 006BA242 pop edi
    c.esi = Pop(c);  // 006BA243 pop esi
    c.ebp = Pop(c);  // 006BA244 pop ebp
    W32(c.fs_base, c.ecx);  // 006BA245 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006BA24C pop ebx
    c.esp = c.esp + 0x28u;  // 006BA24D add esp, 0x28
    return Ret(c);  // 006BA250 ret
}

// BroLvl_omaha_beach_Building4 (006BA260): calls the script interface's GScr_GetEntArray ("trigger_building_4"), Scr_WaitTill, BroLvl_omaha_beach_Bunker2Explosions, the script interface's Scr_QueueNotify (2 times), DynArray_Resize4_PROLOGUE, BroLvl_omaheach_Call2FE3B0ByName, the script interface's Scr_SetObjectiveState ("done"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize4_PROLOGUE, the script interface's GScr_GetEntArray ("building_3_panzer_dude"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_SIT_12_Panzerschr"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_RandomFloat, Scr_Wait, Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO ("level_completed", "end_road_squad"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x1852C7FE, 0x4F56F645, 0xFB8308CA, 0x17B2C8E0, 0x40000000, 0xA06FB168); sets to 1 the byte +0x974 of an object it holds (the level object for a notify); threads of BroLvl_omaha_beach_DepotScene, BroScr_SquadManagerSpawnSquad; in an SEH frame, its script strings released
void BroLvl_omaha_beach_Building4(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006BA260 push 0xFFFFFFFF
    Push(c, 0x35E450u);  // 006BA262 push 0x35E450
    c.eax = R32(c.fs_base);  // 006BA267 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006BA26D push eax
    W32(c.fs_base, c.esp);  // 006BA26E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006BA275 sub esp, 0x14
    Push(c, c.ebp);  // 006BA278 push ebp
    Push(c, c.esi);  // 006BA279 push esi
    Push(c, c.edi);  // 006BA27A push edi
    Push(c, 0x818864u);  // 006BA27B push 0x818864
    c.ecx = c.esp + 0x10u;  // 006BA280 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006BA289);  // 006BA284 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 006BA289 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006BA28E push eax
    Push(c, c.ecx);  // 006BA28F push ecx
    W32(c.esp + 0x18u, c.esp);  // 006BA290 mov [esp+0x18], esp
    c.esi = c.esp;  // 006BA294 mov esi, esp
    Push(c, 0x0u);  // 006BA296 push 0x00
    Push(c, 0x0u);  // 006BA298 push 0x00
    Push(c, 0x0u);  // 006BA29A push 0x00
    c.eax = c.esp + 0x20u;  // 006BA29C lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006BA2A0 push 0xD786B4C
    Push(c, c.eax);  // 006BA2A5 push eax
    W32(c.esp + 0x44u, 0x0u);  // 006BA2A6 mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x9221C4u), 0x006BA2B4);  // 006BA2AE call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006BA2B4 add esp, 0x14
    W32(c.esi, c.eax);  // 006BA2B7 mov [esi], eax
    CallAt(c, 0x0011E570, 0x006BA2BE);  // 006BA2B9 call 0x0011E570
    c.edi = c.edi | 0xFFFFFFFFu;  // 006BA2BE or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 006BA2C1 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 006BA2C4 lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.edi);  // 006BA2C8 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x006BA2D1);  // 006BA2CC call 0x0011D640
    CallAt(c, 0x006ABC90, 0x006BA2D6);  // 006BA2D1 call 0x006ABC90
    c.eax = R32(0x921F94u);  // 006BA2D6 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006BA2DD jz 0x006BA2E4
        c.eax = c.eax + 0x4u;  // 006BA2DF add eax, 0x04
        goto loc_006BA2E6;  // 006BA2E2 jmp 0x006BA2E6
    }
    c.eax = 0u;  // 006BA2E4 xor eax, eax
loc_006BA2E6:
    c.eax = R32(c.eax);  // 006BA2E6 mov eax, [eax]
    Push(c, 0x1852C7FEu);  // 006BA2E8 push 0x1852C7FE
    Push(c, c.eax);  // 006BA2ED push eax
    CallAt(c, R32(0x9221A4u), 0x006BA2F4);  // 006BA2EE call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006BA2F4 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006BA2F9 add esp, 0x08
    if (c.eax != 0) {  // 006BA2FE jz 0x006BA305
        c.eax = c.eax + 0x4u;  // 006BA300 add eax, 0x04
        goto loc_006BA307;  // 006BA303 jmp 0x006BA307
    }
    c.eax = 0u;  // 006BA305 xor eax, eax
loc_006BA307:
    c.eax = R32(c.eax);  // 006BA307 mov eax, [eax]
    Push(c, 0x4F56F645u);  // 006BA309 push 0x4F56F645
    Push(c, c.eax);  // 006BA30E push eax
    CallAt(c, R32(0x9221A4u), 0x006BA315);  // 006BA30F call [0x009221A4]
    c.esi = R32(0x921F94u);  // 006BA315 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA10u);  // 006BA31B mov eax, [esi+0xA10]
    c.esi = c.esi + 0xA08u;  // 006BA321 add esi, 0xA08
    c.esp = c.esp + 0x8u;  // 006BA327 add esp, 0x08
    if (c.eax <= 0x3u) {  // 006BA32D jnbe 0x006BA33A
        Push(c, 0x7u);  // 006BA32F push 0x07
        Push(c, 0x4u);  // 006BA331 push 0x04
        c.ecx = c.esi;  // 006BA333 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006BA33A);  // 006BA335 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 006BA33A mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 006BA33C add eax, 0x0C
    W32(c.eax, 0x1u);  // 006BA33F mov dword ptr [eax], 0x01
    c.eax = R32(0x921F94u);  // 006BA345 mov eax, [0x00921F94]
    W32(c.eax + 0xA80u, R32(c.eax + 0xA80u) - 1u);  // 006BA34A dec [eax+0xA80]
    CallAt(c, 0x00697700, 0x006BA355);  // 006BA350 call 0x00697700
    Push(c, 0x83AE34u);  // 006BA355 push 0x83AE34
    c.ecx = c.esp + 0x10u;  // 006BA35A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006BA363);  // 006BA35E call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 006BA363 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x850u);  // 006BA369 mov eax, [ecx+0x850]
    c.edx = c.esp + 0xCu;  // 006BA36F lea edx, [esp+0x0C]
    c.eax = c.eax + 0x4u;  // 006BA373 add eax, 0x04
    Push(c, c.edx);  // 006BA376 push edx
    Push(c, c.eax);  // 006BA377 push eax
    W32(c.esp + 0x30u, 0x1u);  // 006BA378 mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9222BCu), 0x006BA386);  // 006BA380 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006BA386 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 006BA389 lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.edi);  // 006BA38D mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x006BA396);  // 006BA391 call 0x0011D640
    Push(c, 0xCu);  // 006BA396 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BA39E);  // 006BA398 call [0x00922928]
    c.edi = R32(c.esp + 0x34u);  // 006BA39E mov edi, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 006BA3A2 add esp, 0x04
    if (c.eax != 0) {  // 006BA3A7 jz 0x006BA3BB
        W32(c.eax, 0x7F5BA0u);  // 006BA3A9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6AA0C0u);  // 006BA3AF mov dword ptr [eax+0x04], 0x6AA0C0
        W32(c.eax + 0x8u, c.edi);  // 006BA3B6 mov [eax+0x08], edi
        goto loc_006BA3BD;  // 006BA3B9 jmp 0x006BA3BD
    }
    c.eax = 0u;  // 006BA3BB xor eax, eax
loc_006BA3BD:
    Push(c, 0x0u);  // 006BA3BD push 0x00
    Push(c, c.eax);  // 006BA3BF push eax
    Push(c, c.edi);  // 006BA3C0 push edi
    Push(c, 0x0u);  // 006BA3C1 push 0x00
    Push(c, 0x0u);  // 006BA3C3 push 0x00
    Push(c, 0x0u);  // 006BA3C5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BA3CD);  // 006BA3C7 call [0x0092216C]
    c.ecx = R32(0x921F94u);  // 006BA3CD mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0xA80u);  // 006BA3D3 mov eax, [ecx+0xA80]
    c.ebp = 0x2u;  // 006BA3D9 mov ebp, 0x02
    c.esp = c.esp + 0x18u;  // 006BA3DE add esp, 0x18
    if (c.eax != c.ebp) goto loc_006BA4CD;  // 006BA3E3 jnz 0x006BA4CD
    c.eax = R32(c.ecx + 0xA10u);  // 006BA3E9 mov eax, [ecx+0xA10]
    ua = c.eax; ub = c.ebp;
    c.esi = c.ecx + 0xA08u;  // 006BA3F1 lea esi, [ecx+0xA08]
    if (ua <= ub) {  // 006BA3F7 jnbe 0x006BA40A
        Push(c, 0x6u);  // 006BA3F9 push 0x06
        Push(c, 0x3u);  // 006BA3FB push 0x03
        c.ecx = c.esi;  // 006BA3FD mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006BA404);  // 006BA3FF call 0x0045CAD0
        c.ecx = R32(0x921F94u);  // 006BA404 mov ecx, [0x00921F94]
    }
    c.eax = R32(c.esi);  // 006BA40A mov eax, [esi]
    c.edx = R32(c.eax + 0x8u);  // 006BA40C mov edx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 006BA40F add eax, 0x08
    if (c.edx != 0) goto loc_006BA4CD;  // 006BA414 jnz 0x006BA4CD
    Push(c, 0x8178ACu);  // 006BA41A push 0x8178AC
    c.ecx = c.esp + 0x34u;  // 006BA41F lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x006BA428);  // 006BA423 call 0x0011EB50
    Push(c, 0x0u);  // 006BA428 push 0x00
    Push(c, 0x0u);  // 006BA42A push 0x00
    Push(c, 0x0u);  // 006BA42C push 0x00
    c.eax = c.esp + 0x3Cu;  // 006BA42E lea eax, [esp+0x3C]
    Push(c, 0xD786B4Cu);  // 006BA432 push 0xD786B4C
    Push(c, c.eax);  // 006BA437 push eax
    W32(c.esp + 0x3Cu, c.ebp);  // 006BA438 mov [esp+0x3C], ebp
    CallAt(c, R32(0x9221C4u), 0x006BA442);  // 006BA43C call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006BA442 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006BA445 add esp, 0x14
    c.ecx = c.esp + 0x30u;  // 006BA448 lea ecx, [esp+0x30]
    c.esi = c.eax;  // 006BA44C mov esi, eax
    W32(c.esp + 0x28u, c.edi);  // 006BA44E mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x006BA457);  // 006BA452 call 0x0011D640
    Push(c, 0x0u);  // 006BA457 push 0x00
    Push(c, c.esi);  // 006BA459 push esi
    CallAt(c, R32(0x922520u), 0x006BA460);  // 006BA45A call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006BA460 add esp, 0x08
    Push(c, 0x7F6000u);  // 006BA463 push 0x7F6000
    Push(c, c.ecx);  // 006BA468 push ecx
    c.ecx = c.esp;  // 006BA469 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 006BA46B mov [esp+0x38], esp
    W32(c.ecx, c.eax);  // 006BA46F mov [ecx], eax
    CallAt(c, 0x0011E750, 0x006BA476);  // 006BA471 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006BA476 add esp, 0x08
    Push(c, 0x8187C4u);  // 006BA479 push 0x8187C4
    c.ecx = c.esp + 0x34u;  // 006BA47E lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x006BA487);  // 006BA482 call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 006BA487 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x8A0u);  // 006BA48D mov eax, [ecx+0x8A0]
    Push(c, 0x0u);  // 006BA493 push 0x00
    Push(c, 0x0u);  // 006BA495 push 0x00
    c.edx = c.esp + 0x38u;  // 006BA497 lea edx, [esp+0x38]
    Push(c, c.edx);  // 006BA49B push edx
    Push(c, c.eax);  // 006BA49C push eax
    W32(c.esp + 0x38u, 0x3u);  // 006BA49D mov dword ptr [esp+0x38], 0x03
    CallAt(c, R32(0x92220Cu), 0x006BA4AB);  // 006BA4A5 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006BA4AB add esp, 0x10
    c.ecx = c.esp + 0x30u;  // 006BA4AE lea ecx, [esp+0x30]
    W32(c.esp + 0x28u, c.edi);  // 006BA4B2 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x006BA4BB);  // 006BA4B6 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 006BA4BB mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 006BA4BF mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 006BA4C6 pop edi
    c.esi = Pop(c);  // 006BA4C7 pop esi
    c.ebp = Pop(c);  // 006BA4C8 pop ebp
    c.esp = c.esp + 0x20u;  // 006BA4C9 add esp, 0x20
    return Ret(c);  // 006BA4CC ret
loc_006BA4CD:
    c.eax = R32(c.ecx + 0xA80u);  // 006BA4CD mov eax, [ecx+0xA80]
    if (c.eax != 0x1u) goto loc_006BA520;  // 006BA4D6 jnz 0x006BA520
    Push(c, 0xCu);  // 006BA4D8 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BA4E0);  // 006BA4DA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BA4E0 add esp, 0x04
    if (c.eax != 0) {  // 006BA4E5 jz 0x006BA4F9
        W32(c.eax, 0x7F5BA0u);  // 006BA4E7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6AA170u);  // 006BA4ED mov dword ptr [eax+0x04], 0x6AA170
        W32(c.eax + 0x8u, c.edi);  // 006BA4F4 mov [eax+0x08], edi
        goto loc_006BA4FB;  // 006BA4F7 jmp 0x006BA4FB
    }
    c.eax = 0u;  // 006BA4F9 xor eax, eax
loc_006BA4FB:
    Push(c, 0x0u);  // 006BA4FB push 0x00
    Push(c, c.eax);  // 006BA4FD push eax
    Push(c, c.edi);  // 006BA4FE push edi
    Push(c, 0x0u);  // 006BA4FF push 0x00
    Push(c, 0x0u);  // 006BA501 push 0x00
    Push(c, 0x0u);  // 006BA503 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BA50B);  // 006BA505 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006BA50B add esp, 0x18
    c.ecx = R32(c.esp + 0x20u);  // 006BA50E mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 006BA512 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 006BA519 pop edi
    c.esi = Pop(c);  // 006BA51A pop esi
    c.ebp = Pop(c);  // 006BA51B pop ebp
    c.esp = c.esp + 0x20u;  // 006BA51C add esp, 0x20
    return Ret(c);  // 006BA51F ret
loc_006BA520:
    if (int32_t(c.eax) > 0) goto loc_006BA684;  // 006BA522 jnle 0x006BA684
    c.ecx = R32(c.ecx + 0x4u);  // 006BA528 mov ecx, [ecx+0x04]
    Push(c, 0xFB8308CAu);  // 006BA52B push 0xFB8308CA
    Push(c, c.ecx);  // 006BA530 push ecx
    CallAt(c, R32(0x9221A4u), 0x006BA537);  // 006BA531 call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006BA537 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006BA53C add esp, 0x08
    if (c.eax != 0) {  // 006BA541 jz 0x006BA548
        c.eax = c.eax + 0x4u;  // 006BA543 add eax, 0x04
        goto loc_006BA54A;  // 006BA546 jmp 0x006BA54A
    }
    c.eax = 0u;  // 006BA548 xor eax, eax
loc_006BA54A:
    c.eax = R32(c.eax);  // 006BA54A mov eax, [eax]
    Push(c, 0x17B2C8E0u);  // 006BA54C push 0x17B2C8E0
    Push(c, c.eax);  // 006BA551 push eax
    CallAt(c, R32(0x9221A4u), 0x006BA558);  // 006BA552 call [0x009221A4]
    Push(c, 0xCu);  // 006BA558 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BA560);  // 006BA55A call [0x00922928]
    c.esp = c.esp + 0xCu;  // 006BA560 add esp, 0x0C
    if (c.eax != 0) {  // 006BA565 jz 0x006BA579
        W32(c.eax, 0x7F5BA0u);  // 006BA567 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B77E0u);  // 006BA56D mov dword ptr [eax+0x04], 0x6B77E0
        W32(c.eax + 0x8u, c.edi);  // 006BA574 mov [eax+0x08], edi
        goto loc_006BA57B;  // 006BA577 jmp 0x006BA57B
    }
    c.eax = 0u;  // 006BA579 xor eax, eax
loc_006BA57B:
    Push(c, 0x0u);  // 006BA57B push 0x00
    Push(c, c.eax);  // 006BA57D push eax
    Push(c, c.edi);  // 006BA57E push edi
    Push(c, 0x0u);  // 006BA57F push 0x00
    Push(c, 0x0u);  // 006BA581 push 0x00
    Push(c, 0x0u);  // 006BA583 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BA58B);  // 006BA585 call [0x0092216C]
    Push(c, 0x40000000u);  // 006BA58B push 0x40000000
    CallAt(c, R32(0x922230u), 0x006BA596);  // 006BA590 call [0x00922230]
    FstpF(c, c.esp + 0x18u);  // 006BA596 fstp [esp+0x18]
    c.esp = c.esp + 0x18u;  // 006BA59A add esp, 0x18
    CallAt(c, 0x0011E4F0, 0x006BA5A2);  // 006BA59D call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 006BA5A2 mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006BA5A7 add esp, 0x04
    if (c.eax != 0) {  // 006BA5AC jz 0x006BA5B3
        c.edi = c.eax + 0x4u;  // 006BA5AE lea edi, [eax+0x04]
        goto loc_006BA5B5;  // 006BA5B1 jmp 0x006BA5B5
    }
    c.edi = 0u;  // 006BA5B3 xor edi, edi
loc_006BA5B5:
    Push(c, 0x817770u);  // 006BA5B5 push 0x817770
    c.ecx = c.esp + 0x1Cu;  // 006BA5BA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006BA5C3);  // 006BA5BE call 0x0011EB50
    c.esi = c.eax;  // 006BA5C3 mov esi, eax
    Push(c, 0x8187B4u);  // 006BA5C5 push 0x8187B4
    c.ecx = c.esp + 0x18u;  // 006BA5CA lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, 0x4u);  // 006BA5CE mov dword ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011EB50, 0x006BA5DB);  // 006BA5D6 call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 006BA5DB mov ecx, [0x00921F94]
    LoadSS(c, 0, R32(0x83EB58u));  // 006BA5E1 movss xmm0, dword ptr [0x0083EB58]
    c.ecx = c.ecx + 0x9B8u;  // 006BA5E9 add ecx, 0x9B8
    Push(c, c.ecx);  // 006BA5EF push ecx
    c.edx = c.esp + 0x34u;  // 006BA5F0 lea edx, [esp+0x34]
    Push(c, c.edx);  // 006BA5F4 push edx
    Push(c, c.esi);  // 006BA5F5 push esi
    c.ecx = c.esp + 0x18u;  // 006BA5F6 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006BA5FA push ecx
    c.edx = c.esp + 0x20u;  // 006BA5FB lea edx, [esp+0x20]
    Push(c, c.edx);  // 006BA5FF push edx
    Push(c, c.eax);  // 006BA600 push eax
    Push(c, c.ecx);  // 006BA601 push ecx
    c.ecx = R32(c.edi);  // 006BA602 mov ecx, [edi]
    c.eax = c.esp;  // 006BA604 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006BA606 mov [esp+0x38], esp
    Push(c, 0x14C5A0u);  // 006BA60A push 0x14C5A0
    Push(c, 0x0u);  // 006BA60F push 0x00
    Push(c, 0x0u);  // 006BA611 push 0x00
    Push(c, 0x0u);  // 006BA613 push 0x00
    Push(c, 0x0u);  // 006BA615 push 0x00
    W8(c.esp + 0x58u, uint8_t(0x5u));  // 006BA617 mov byte ptr [esp+0x58], 0x05
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 006BA61C movss [esp+0x60], xmm0
    W32(c.esp + 0x3Cu, c.ebp);  // 006BA622 mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, 0x1u);  // 006BA626 mov dword ptr [esp+0x40], 0x01
    W32(c.eax, c.ecx);  // 006BA62E mov [eax], ecx
    CallAt(c, 0x00660320, 0x006BA635);  // 006BA630 call 0x00660320
    c.esp = c.esp + 0x30u;  // 006BA635 add esp, 0x30
    c.ecx = c.esp + 0x14u;  // 006BA638 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x4u));  // 006BA63C mov byte ptr [esp+0x28], 0x04
    CallAt(c, 0x0011D640, 0x006BA646);  // 006BA641 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006BA646 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 006BA64A mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006BA657);  // 006BA652 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006BA657 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006BA65E jz 0x006BA665
        c.eax = c.eax + 0x4u;  // 006BA660 add eax, 0x04
        goto loc_006BA667;  // 006BA663 jmp 0x006BA667
    }
    c.eax = 0u;  // 006BA665 xor eax, eax
loc_006BA667:
    c.edx = R32(c.eax);  // 006BA667 mov edx, [eax]
    Push(c, 0xA06FB168u);  // 006BA669 push 0xA06FB168
    Push(c, c.edx);  // 006BA66E push edx
    CallAt(c, R32(0x9221A4u), 0x006BA675);  // 006BA66F call [0x009221A4]
    c.eax = R32(0x921F94u);  // 006BA675 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006BA67A add esp, 0x08
    W8(c.eax + 0x974u, uint8_t(0x1u));  // 006BA67D mov byte ptr [eax+0x974], 0x01
loc_006BA684:
    c.ecx = R32(c.esp + 0x20u);  // 006BA684 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 006BA688 pop edi
    c.esi = Pop(c);  // 006BA689 pop esi
    W32(c.fs_base, c.ecx);  // 006BA68A mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 006BA691 pop ebp
    c.esp = c.esp + 0x20u;  // 006BA692 add esp, 0x20
    return Ret(c);  // 006BA695 ret
}

// BroLvl_omaheach_EndOnString_HashMap_Find_PROLOGUE (006C1BB0): calls Scr_EndOnString, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's Scr_RandomFloatRange, _ftol, Scr_Wait, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_DistanceSquared, BroLvl_omaha_beach_RunOn_6C0980, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's Scr_RandomFloatRange, _ftol, Scr_Wait, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's Scr_RandomFloatRange, _ftol, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_omaheach_EndOnString_HashMap_Find_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006C1BB0 push 0xFFFFFFFF
    Push(c, 0x35E883u);  // 006C1BB2 push 0x35E883
    c.eax = R32(c.fs_base);  // 006C1BB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006C1BBD push eax
    W32(c.fs_base, c.esp);  // 006C1BBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xB0u;  // 006C1BC5 sub esp, 0xB0
    Push(c, c.ebx);  // 006C1BCB push ebx
    Push(c, c.ebp);  // 006C1BCC push ebp
    Push(c, c.esi);  // 006C1BCD push esi
    Push(c, c.edi);  // 006C1BCE push edi
    LoadSS(c, 0, R32(0x922EACu));  // 006C1BCF movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(c.esp + 0xDCu);  // 006C1BD7 mov ecx, [esp+0xDC]
    ua = c.ecx;
    W32(c.esp + 0xC8u, 0x0u);  // 006C1BE0 mov dword ptr [esp+0xC8], 0x00
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006C1BEB movss [esp+0x44], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006C1BF1 movss [esp+0x2C], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006C1BF7 movss [esp+0x34], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006C1BFD movss [esp+0x30], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006C1C03 movss [esp+0x40], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006C1C09 movss [esp+0x48], xmm0
    if (ua == 0) goto loc_006C1C3C;  // 006C1C0F jz 0x006C1C3C
    c.eax = R32(0x921F94u);  // 006C1C11 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006C1C18 jz 0x006C1C1F
        c.eax = c.eax + 0x4u;  // 006C1C1A add eax, 0x04
        goto loc_006C1C21;  // 006C1C1D jmp 0x006C1C21
    }
    c.eax = 0u;  // 006C1C1F xor eax, eax
loc_006C1C21:
    c.eax = R32(c.eax);  // 006C1C21 mov eax, [eax]
    c.ecx = c.ecx + 0x6u;  // 006C1C23 add ecx, 0x06
    Push(c, c.ecx);  // 006C1C26 push ecx
    Push(c, c.ecx);  // 006C1C27 push ecx
    c.ecx = c.esp;  // 006C1C28 mov ecx, esp
    W32(c.ecx, c.eax);  // 006C1C2A mov [ecx], eax
    CallAt(c, 0x0011D930, 0x006C1C31);  // 006C1C2C call 0x0011D930
    LoadSS(c, 0, R32(0x922EACu));  // 006C1C31 movss xmm0, dword ptr [0x00922EAC]
    c.esp = c.esp + 0x8u;  // 006C1C39 add esp, 0x08
loc_006C1C3C:
    c.eax = R32(c.esp + 0xD4u);  // 006C1C3C mov eax, [esp+0xD4]
    W32(c.esp + 0x10u, c.eax);  // 006C1C43 mov [esp+0x10], eax
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 006C1C47 movss xmm1, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006C1C50 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006C1C54 jp 0x006C1C67
        LoadSS(c, 1, R32(0x83F11Cu));  // 006C1C56 movss xmm1, dword ptr [0x0083F11C]
        W32(c.esp + 0xD4u, c.xmm[1].u[0]);  // 006C1C5E movss [esp+0xD4], xmm1
    }
    c.ebp = R32(c.esp + 0xD8u);  // 006C1C67 mov ebp, [esp+0xD8]
    W32(c.esp + 0x10u, c.ebp);  // 006C1C6E mov [esp+0x10], ebp
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 006C1C72 movss xmm1, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006C1C7B lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006C1C7F jp 0x006C1C99
        LoadSS(c, 0, R32(0x7F7BF8u));  // 006C1C81 movss xmm0, dword ptr [0x007F7BF8]
        W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 006C1C89 movss [esp+0xD8], xmm0
        c.ebp = R32(c.esp + 0xD8u);  // 006C1C92 mov ebp, [esp+0xD8]
    }
    c.esi = R32(0x921F94u);  // 006C1C99 mov esi, [0x00921F94]
    c.ecx = c.esp + 0xE0u;  // 006C1C9F lea ecx, [esp+0xE0]
    Push(c, c.ecx);  // 006C1CA6 push ecx
    c.edx = c.esp + 0x14u;  // 006C1CA7 lea edx, [esp+0x14]
    c.esi = c.esi + 0x938u;  // 006C1CAB add esi, 0x938
    Push(c, c.edx);  // 006C1CB1 push edx
    c.ecx = c.esi;  // 006C1CB2 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x006C1CB9);  // 006C1CB4 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006C1CB9 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 006C1CBC mov eax, [esp+0x10]
    ua = c.eax; ub = c.ecx;
    c.edi = R32(c.esp + 0xE0u);  // 006C1CC2 mov edi, [esp+0xE0]
    if (ua == ub) {  // 006C1CC9 jnz 0x006C1CEB
        c.eax = R32(0x922EC0u);  // 006C1CCB mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x1Cu;  // 006C1CD0 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 006C1CD4 push ecx
        c.edx = c.esp + 0x54u;  // 006C1CD5 lea edx, [esp+0x54]
        Push(c, c.edx);  // 006C1CD9 push edx
        c.ecx = c.esi;  // 006C1CDA mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 006C1CDC mov [esp+0x24], edi
        W32(c.esp + 0x28u, c.eax);  // 006C1CE0 mov [esp+0x28], eax
        CallAt(c, 0x004608A0, 0x006C1CE9);  // 006C1CE4 call 0x004608A0
        c.eax = R32(c.eax);  // 006C1CE9 mov eax, [eax]
    }
    c.ebx = R32(c.eax + 0xCu);  // 006C1CEB mov ebx, [eax+0x0C]
    c.esi = R32(0x921F94u);  // 006C1CEE mov esi, [0x00921F94]
    c.eax = c.esp + 0xE0u;  // 006C1CF4 lea eax, [esp+0xE0]
    Push(c, c.eax);  // 006C1CFB push eax
    c.ecx = c.esp + 0x14u;  // 006C1CFC lea ecx, [esp+0x14]
    c.esi = c.esi + 0x8DCu;  // 006C1D00 add esi, 0x8DC
    Push(c, c.ecx);  // 006C1D06 push ecx
    c.ecx = c.esi;  // 006C1D07 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x006C1D0E);  // 006C1D09 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006C1D0E mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 006C1D11 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 006C1D17 jnz 0x006C1D3A
        c.edx = R32(0x922EC0u);  // 006C1D19 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x1Cu;  // 006C1D1F lea eax, [esp+0x1C]
        Push(c, c.eax);  // 006C1D23 push eax
        c.ecx = c.esp + 0x5Cu;  // 006C1D24 lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 006C1D28 push ecx
        c.ecx = c.esi;  // 006C1D29 mov ecx, esi
        W32(c.esp + 0x24u, c.edi);  // 006C1D2B mov [esp+0x24], edi
        W32(c.esp + 0x28u, c.edx);  // 006C1D2F mov [esp+0x28], edx
        CallAt(c, 0x004608A0, 0x006C1D38);  // 006C1D33 call 0x004608A0
        c.eax = R32(c.eax);  // 006C1D38 mov eax, [eax]
    }
    c.eax = R32(c.eax + 0xCu);  // 006C1D3A mov eax, [eax+0x0C]
    c.esp = c.esp - 0x8u;  // 006C1D3D sub esp, 0x08
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 006C1D40 cvtsi2ss xmm0, ebx
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 006C1D44 movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006C1D4A cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 006C1D4E movss [esp], xmm0
    CallAt(c, R32(0x922238u), 0x006C1D59);  // 006C1D53 call [0x00922238]
    CallAt(c, 0x001F0BF4, 0x006C1D5E);  // 006C1D59 call 0x001F0BF4
    c.esp = c.esp + 0x4u;  // 006C1D5E add esp, 0x04
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006C1D61 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 006C1D65 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x006C1D6F);  // 006C1D6A call 0x0011E4F0
    c.eax = R32(c.esp + 0xD8u);  // 006C1D6F mov eax, [esp+0xD8]
    W32(c.esp + 0x14u, c.eax);  // 006C1D76 mov [esp+0x14], eax
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 006C1D7A movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x18u, c.eax);  // 006C1D80 mov [esp+0x18], eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 006C1D84 mulss xmm0, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006C1D8A movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 006C1D90 mov edx, [esp+0x1C]
    W32(c.esp + 0x14u, c.ebp);  // 006C1D94 mov [esp+0x14], ebp
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 006C1D98 movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x18u, c.ebp);  // 006C1D9E mov [esp+0x18], ebp
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 006C1DA2 mulss xmm0, [esp+0x18]
    c.ebp = R32(c.esp + 0xD4u);  // 006C1DA8 mov ebp, [esp+0xD4]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006C1DAF movss [esp+0x50], xmm0
    W32(c.esp + 0x40u, c.edx);  // 006C1DB5 mov [esp+0x40], edx
loc_006C1DB9:
    c.esp = c.esp + 0x4u;  // 006C1DB9 add esp, 0x04
    c.eax = c.esp + 0xA8u;  // 006C1DBC lea eax, [esp+0xA8]
    Push(c, c.ebp);  // 006C1DC3 push ebp
    Push(c, c.eax);  // 006C1DC4 push eax
    CallAt(c, R32(0x922B20u), 0x006C1DCB);  // 006C1DC5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006C1DCB mov ecx, [eax]
    W32(c.esp + 0x84u, c.ecx);  // 006C1DCD mov [esp+0x84], ecx
    c.edx = R32(c.eax + 0x4u);  // 006C1DD4 mov edx, [eax+0x04]
    c.ecx = R32(0x921F94u);  // 006C1DD7 mov ecx, [0x00921F94]
    W32(c.esp + 0x88u, c.edx);  // 006C1DDD mov [esp+0x88], edx
    c.eax = R32(c.eax + 0x8u);  // 006C1DE4 mov eax, [eax+0x08]
    W32(c.esp + 0x8Cu, c.eax);  // 006C1DE7 mov [esp+0x8C], eax
    c.edx = R32(c.ecx + 0x7F8u);  // 006C1DEE mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 006C1DF4 push edx
    c.eax = c.esp + 0xC0u;  // 006C1DF5 lea eax, [esp+0xC0]
    Push(c, c.eax);  // 006C1DFC push eax
    CallAt(c, R32(0x922B20u), 0x006C1E03);  // 006C1DFD call [0x00922B20]
    c.ecx = R32(c.eax);  // 006C1E03 mov ecx, [eax]
    W32(c.esp + 0x80u, c.ecx);  // 006C1E05 mov [esp+0x80], ecx
    c.edx = R32(c.eax + 0x4u);  // 006C1E0C mov edx, [eax+0x04]
    W32(c.esp + 0x84u, c.edx);  // 006C1E0F mov [esp+0x84], edx
    c.eax = R32(c.eax + 0x8u);  // 006C1E16 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x8Cu;  // 006C1E19 lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 006C1E20 push ecx
    c.edx = c.esp + 0x84u;  // 006C1E21 lea edx, [esp+0x84]
    Push(c, c.edx);  // 006C1E28 push edx
    W32(c.esp + 0x90u, c.eax);  // 006C1E29 mov [esp+0x90], eax
    CallAt(c, R32(0x92226Cu), 0x006C1E36);  // 006C1E30 call [0x0092226C]
    FstpF(c, c.esp + 0x50u);  // 006C1E36 fstp [esp+0x50]
    c.ecx = R32(c.esp + 0x50u);  // 006C1E3A mov ecx, [esp+0x50]
    W32(c.esp + 0x3Cu, c.ecx);  // 006C1E3E mov [esp+0x3C], ecx
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 006C1E42 movss xmm0, dword ptr [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 006C1E48 add esp, 0x18
    if (c.xmm[0].f[0] > F(c.esp + 0x3Cu)) {  // 006C1E50 jbe 0x006C1E59
        c.eax = 0x1u;  // 006C1E52 mov eax, 0x01
        goto loc_006C1E5B;  // 006C1E57 jmp 0x006C1E5B
    }
    c.eax = 0u;  // 006C1E59 xor eax, eax
loc_006C1E5B:
    c.xmm[1] = X86Xmm{};  // 006C1E5B xorps xmm1, xmm1
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006C1E5E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 006C1E65 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006C1FB0;  // 006C1E69 jnp 0x006C1FB0
    c.eax = R32(c.esp + 0x4Cu);  // 006C1E6F mov eax, [esp+0x4C]
    W32(c.esp + 0x24u, c.eax);  // 006C1E73 mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 006C1E77 movss xmm0, dword ptr [esp+0x24]
    W32(c.esp + 0x1Cu, c.ecx);  // 006C1E7D mov [esp+0x1C], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x1Cu)) {  // 006C1E86 jbe 0x006C1E8F
        c.eax = 0x1u;  // 006C1E88 mov eax, 0x01
        goto loc_006C1E91;  // 006C1E8D jmp 0x006C1E91
    }
    c.eax = 0u;  // 006C1E8F xor eax, eax
loc_006C1E91:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006C1E91 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 006C1E98 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006C1FB0;  // 006C1E9C jnp 0x006C1FB0
    c.ecx = R32(c.esp + 0x48u);  // 006C1EA2 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x40u);  // 006C1EA6 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x30u);  // 006C1EAA mov eax, [esp+0x30]
    Push(c, c.edi);  // 006C1EAE push edi
    Push(c, c.ecx);  // 006C1EAF push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 006C1EB0 mov ecx, [esp+0x3C]
    Push(c, c.edx);  // 006C1EB4 push edx
    c.edx = R32(c.esp + 0x38u);  // 006C1EB5 mov edx, [esp+0x38]
    Push(c, c.eax);  // 006C1EB9 push eax
    c.eax = R32(c.esp + 0x54u);  // 006C1EBA mov eax, [esp+0x54]
    Push(c, c.ecx);  // 006C1EBE push ecx
    Push(c, c.edx);  // 006C1EBF push edx
    Push(c, c.eax);  // 006C1EC0 push eax
    Push(c, c.ecx);  // 006C1EC1 push ecx
    c.eax = c.esp;  // 006C1EC2 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006C1EC4 mov [esp+0x3C], esp
    W32(c.eax, c.ebp);  // 006C1EC8 mov [eax], ebp
    CallAt(c, 0x006C0980, 0x006C1ECF);  // 006C1ECA call 0x006C0980
    c.esi = R32(0x921F94u);  // 006C1ECF mov esi, [0x00921F94]
    c.esp = c.esp + 0x20u;  // 006C1ED5 add esp, 0x20
    c.ecx = c.esp + 0xE0u;  // 006C1ED8 lea ecx, [esp+0xE0]
    Push(c, c.ecx);  // 006C1EDF push ecx
    c.edx = c.esp + 0x2Cu;  // 006C1EE0 lea edx, [esp+0x2C]
    c.esi = c.esi + 0x938u;  // 006C1EE4 add esi, 0x938
    Push(c, c.edx);  // 006C1EEA push edx
    c.ecx = c.esi;  // 006C1EEB mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x006C1EF2);  // 006C1EED call 0x0045E6D0
    c.eax = R32(c.esp + 0x28u);  // 006C1EF2 mov eax, [esp+0x28]
    if (c.eax == R32(c.esi + 0x8u)) {  // 006C1EF9 jnz 0x006C1F22
        c.eax = R32(0x922EC0u);  // 006C1EFB mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x68u;  // 006C1F00 lea ecx, [esp+0x68]
        Push(c, c.ecx);  // 006C1F04 push ecx
        c.edx = c.esp + 0x9Cu;  // 006C1F05 lea edx, [esp+0x9C]
        Push(c, c.edx);  // 006C1F0C push edx
        c.ecx = c.esi;  // 006C1F0D mov ecx, esi
        W32(c.esp + 0x70u, c.edi);  // 006C1F0F mov [esp+0x70], edi
        W32(c.esp + 0x74u, c.eax);  // 006C1F13 mov [esp+0x74], eax
        CallAt(c, 0x004608A0, 0x006C1F1C);  // 006C1F17 call 0x004608A0
        c.eax = R32(c.eax);  // 006C1F1C mov eax, [eax]
        W32(c.esp + 0x28u, c.eax);  // 006C1F1E mov [esp+0x28], eax
    }
    c.ebx = R32(c.eax + 0xCu);  // 006C1F22 mov ebx, [eax+0x0C]
    c.esi = R32(0x921F94u);  // 006C1F25 mov esi, [0x00921F94]
    c.eax = c.esp + 0xE0u;  // 006C1F2B lea eax, [esp+0xE0]
    Push(c, c.eax);  // 006C1F32 push eax
    c.ecx = c.esp + 0x1Cu;  // 006C1F33 lea ecx, [esp+0x1C]
    c.esi = c.esi + 0x8DCu;  // 006C1F37 add esi, 0x8DC
    Push(c, c.ecx);  // 006C1F3D push ecx
    c.ecx = c.esi;  // 006C1F3E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x006C1F45);  // 006C1F40 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 006C1F45 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 006C1F4C jnz 0x006C1F76
        c.edx = R32(0x922EC0u);  // 006C1F4E mov edx, [0x00922EC0]
        c.eax = c.esp + 0x60u;  // 006C1F54 lea eax, [esp+0x60]
        Push(c, c.eax);  // 006C1F58 push eax
        c.ecx = c.esp + 0xA4u;  // 006C1F59 lea ecx, [esp+0xA4]
        Push(c, c.ecx);  // 006C1F60 push ecx
        c.ecx = c.esi;  // 006C1F61 mov ecx, esi
        W32(c.esp + 0x68u, c.edi);  // 006C1F63 mov [esp+0x68], edi
        W32(c.esp + 0x6Cu, c.edx);  // 006C1F67 mov [esp+0x6C], edx
        CallAt(c, 0x004608A0, 0x006C1F70);  // 006C1F6B call 0x004608A0
        c.eax = R32(c.eax);  // 006C1F70 mov eax, [eax]
        W32(c.esp + 0x18u, c.eax);  // 006C1F72 mov [esp+0x18], eax
    }
    c.eax = R32(c.eax + 0xCu);  // 006C1F76 mov eax, [eax+0x0C]
    c.esp = c.esp - 0x8u;  // 006C1F79 sub esp, 0x08
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 006C1F7C cvtsi2ss xmm0, ebx
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 006C1F80 movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006C1F86 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 006C1F8A movss [esp], xmm0
    CallAt(c, R32(0x922238u), 0x006C1F95);  // 006C1F8F call [0x00922238]
    CallAt(c, 0x001F0BF4, 0x006C1F9A);  // 006C1F95 call 0x001F0BF4
    c.esp = c.esp + 0x4u;  // 006C1F9A add esp, 0x04
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006C1F9D cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 006C1FA1 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x006C1FAB);  // 006C1FA6 call 0x0011E4F0
    goto loc_006C1DB9;  // 006C1FAB jmp 0x006C1DB9
loc_006C1FB0:
    c.esi = R32(0x921F94u);  // 006C1FB0 mov esi, [0x00921F94]
    c.edx = c.esp + 0xE0u;  // 006C1FB6 lea edx, [esp+0xE0]
    Push(c, c.edx);  // 006C1FBD push edx
    c.eax = c.esp + 0x18u;  // 006C1FBE lea eax, [esp+0x18]
    c.esi = c.esi + 0x938u;  // 006C1FC2 add esi, 0x938
    Push(c, c.eax);  // 006C1FC8 push eax
    c.ecx = c.esi;  // 006C1FC9 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x006C1FD0);  // 006C1FCB call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 006C1FD0 mov eax, [esp+0x14]
    if (c.eax == R32(c.esi + 0x8u)) {  // 006C1FD7 jnz 0x006C2001
        c.ecx = R32(0x922EC0u);  // 006C1FD9 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x58u;  // 006C1FDF lea edx, [esp+0x58]
        Push(c, c.edx);  // 006C1FE3 push edx
        c.eax = c.esp + 0x94u;  // 006C1FE4 lea eax, [esp+0x94]
        W32(c.esp + 0x60u, c.ecx);  // 006C1FEB mov [esp+0x60], ecx
        Push(c, c.eax);  // 006C1FEF push eax
        c.ecx = c.esi;  // 006C1FF0 mov ecx, esi
        W32(c.esp + 0x60u, c.edi);  // 006C1FF2 mov [esp+0x60], edi
        CallAt(c, 0x004608A0, 0x006C1FFB);  // 006C1FF6 call 0x004608A0
        c.eax = R32(c.eax);  // 006C1FFB mov eax, [eax]
        W32(c.esp + 0x14u, c.eax);  // 006C1FFD mov [esp+0x14], eax
    }
    c.esi = R32(0x921F94u);  // 006C2001 mov esi, [0x00921F94]
    c.ebx = R32(c.eax + 0xCu);  // 006C2007 mov ebx, [eax+0x0C]
    c.ecx = c.esp + 0xE0u;  // 006C200A lea ecx, [esp+0xE0]
    Push(c, c.ecx);  // 006C2011 push ecx
    c.edx = c.esp + 0x14u;  // 006C2012 lea edx, [esp+0x14]
    c.esi = c.esi + 0x8DCu;  // 006C2016 add esi, 0x8DC
    Push(c, c.edx);  // 006C201C push edx
    c.ecx = c.esi;  // 006C201D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x006C2024);  // 006C201F call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 006C2024 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 006C202B jnz 0x006C2054
        c.eax = R32(0x922EC0u);  // 006C202D mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x50u;  // 006C2032 lea ecx, [esp+0x50]
        Push(c, c.ecx);  // 006C2036 push ecx
        c.edx = c.esp + 0x8Cu;  // 006C2037 lea edx, [esp+0x8C]
        Push(c, c.edx);  // 006C203E push edx
        c.ecx = c.esi;  // 006C203F mov ecx, esi
        W32(c.esp + 0x58u, c.edi);  // 006C2041 mov [esp+0x58], edi
        W32(c.esp + 0x5Cu, c.eax);  // 006C2045 mov [esp+0x5C], eax
        CallAt(c, 0x004608A0, 0x006C204E);  // 006C2049 call 0x004608A0
        c.eax = R32(c.eax);  // 006C204E mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 006C2050 mov [esp+0x10], eax
    }
    c.eax = R32(c.eax + 0xCu);  // 006C2054 mov eax, [eax+0x0C]
    c.esp = c.esp - 0x8u;  // 006C2057 sub esp, 0x08
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 006C205A cvtsi2ss xmm0, ebx
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 006C205E movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006C2064 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 006C2068 movss [esp], xmm0
    CallAt(c, R32(0x922238u), 0x006C2073);  // 006C206D call [0x00922238]
    CallAt(c, 0x001F0BF4, 0x006C2078);  // 006C2073 call 0x001F0BF4
    c.esp = c.esp + 0x4u;  // 006C2078 add esp, 0x04
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006C207B cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 006C207F movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x006C2089);  // 006C2084 call 0x0011E4F0
    goto loc_006C1DB9;  // 006C2089 jmp 0x006C1DB9
}

// BroLvl_omaha_beach_EngineerStart (006CBB60): calls the script interface's GScr_GetEntArray ("engineer_start"), ScrWait_NotifyName ("trigger"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_GetEntArray ("cave_guy"), BroScr_ArrayThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, Scr_GetEntArray ("mine2_barrier"), DynArray_Resize ("barricade_blow"), the script interface's GScr_PlaySound, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrWait_NotifyName ("mine3_finished"), Scr_GetEntArray ("mine3_barrier"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroScr_PlayLevelMusic, Scr_Free (2 times); sets to 1 the bytes +0x38, +0x34, +0x34, +0x34, +0x34, +0x34 of an object it holds (the level object for a notify); threads of BroLvl_omaha_beach_SpawnEngineers; in an SEH frame, its script strings released
void BroLvl_omaha_beach_EngineerStart(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006CBB60 push 0xFFFFFFFF
    Push(c, 0x35EFB8u);  // 006CBB62 push 0x35EFB8
    c.eax = R32(c.fs_base);  // 006CBB67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006CBB6D push eax
    W32(c.fs_base, c.esp);  // 006CBB6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 006CBB75 sub esp, 0x1C
    Push(c, c.ebx);  // 006CBB78 push ebx
    Push(c, c.ebp);  // 006CBB79 push ebp
    c.ebx = 0u;  // 006CBB7A xor ebx, ebx
    Push(c, c.esi);  // 006CBB7C push esi
    Push(c, c.edi);  // 006CBB7D push edi
    W32(c.esp + 0x20u, c.ebx);  // 006CBB7E mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006CBB82 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 006CBB86 mov [esp+0x28], ebx
    W32(c.esp + 0x34u, c.ebx);  // 006CBB8A mov [esp+0x34], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006CBB8E mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 006CBB92 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 006CBB96 mov [esp+0x1C], ebx
    Push(c, 0x816C28u);  // 006CBB9A push 0x816C28
    c.ecx = c.esp + 0x14u;  // 006CBB9F lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 006CBBA3 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011EB50, 0x006CBBAD);  // 006CBBA8 call 0x0011EB50
    Push(c, c.ebx);  // 006CBBAD push ebx
    Push(c, c.ebx);  // 006CBBAE push ebx
    Push(c, c.ebx);  // 006CBBAF push ebx
    c.eax = c.esp + 0x1Cu;  // 006CBBB0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006CBBB4 push 0xD786B4C
    Push(c, c.eax);  // 006CBBB9 push eax
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 006CBBBA mov byte ptr [esp+0x48], 0x02
    CallAt(c, R32(0x9221C4u), 0x006CBBC5);  // 006CBBBF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006CBBC5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006CBBC8 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006CBBCC mov esi, eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 006CBBCE mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x006CBBD8);  // 006CBBD3 call 0x0011D640
    Push(c, 0x83AA58u);  // 006CBBD8 push 0x83AA58
    Push(c, c.ecx);  // 006CBBDD push ecx
    c.eax = c.esp;  // 006CBBDE mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006CBBE0 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 006CBBE4 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006CBBEB);  // 006CBBE6 call 0x0011E750
    c.eax = R32(0x921F94u);  // 006CBBEB mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006CBBF0 add esp, 0x08
    if (c.eax != c.ebx) {  // 006CBBF5 jz 0x006CBBFC
        c.eax = c.eax + 0x4u;  // 006CBBF7 add eax, 0x04
        goto loc_006CBBFE;  // 006CBBFA jmp 0x006CBBFE
    }
    c.eax = 0u;  // 006CBBFC xor eax, eax
loc_006CBBFE:
    c.esi = R32(c.eax);  // 006CBBFE mov esi, [eax]
    Push(c, 0xCu);  // 006CBC00 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CBC08);  // 006CBC02 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CBC08 add esp, 0x04
    if (c.eax != c.ebx) {  // 006CBC0D jz 0x006CBC21
        W32(c.eax, 0x7F5BA0u);  // 006CBC0F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B0D00u);  // 006CBC15 mov dword ptr [eax+0x04], 0x6B0D00
        W32(c.eax + 0x8u, c.esi);  // 006CBC1C mov [eax+0x08], esi
        goto loc_006CBC23;  // 006CBC1F jmp 0x006CBC23
    }
    c.eax = 0u;  // 006CBC21 xor eax, eax
loc_006CBC23:
    Push(c, c.ebx);  // 006CBC23 push ebx
    Push(c, c.eax);  // 006CBC24 push eax
    Push(c, c.esi);  // 006CBC25 push esi
    Push(c, c.ebx);  // 006CBC26 push ebx
    Push(c, c.ebx);  // 006CBC27 push ebx
    Push(c, c.ebx);  // 006CBC28 push ebx
    CallAt(c, R32(0x92216Cu), 0x006CBC2F);  // 006CBC29 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006CBC2F add esp, 0x18
    Push(c, 0x819604u);  // 006CBC32 push 0x819604
    c.ecx = c.esp + 0x14u;  // 006CBC37 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CBC40);  // 006CBC3B call 0x0011EB50
    Push(c, c.ebx);  // 006CBC40 push ebx
    c.ecx = c.esp + 0x24u;  // 006CBC41 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006CBC45 push ecx
    c.eax = 0xD786B4Cu;  // 006CBC46 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006CBC4B push eax
    c.edx = c.esp + 0x1Cu;  // 006CBC4C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006CBC50 push edx
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 006CBC51 mov byte ptr [esp+0x44], 0x03
    CallAt(c, 0x0011F5D0, 0x006CBC5B);  // 006CBC56 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006CBC5B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006CBC5E lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 006CBC62 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x006CBC6C);  // 006CBC67 call 0x0011D640
    c.ecx = R32(0x921F94u);  // 006CBC6C mov ecx, [0x00921F94]
    c.eax = R32(c.esp + 0x28u);  // 006CBC72 mov eax, [esp+0x28]
    Push(c, c.ecx);  // 006CBC76 push ecx
    W32(c.ecx + 0x89Cu, c.eax);  // 006CBC77 mov [ecx+0x89C], eax
    c.eax = c.esp;  // 006CBC7D mov eax, esp
    c.edx = c.esp + 0x24u;  // 006CBC7F lea edx, [esp+0x24]
    W32(c.esp + 0x14u, c.esp);  // 006CBC83 mov [esp+0x14], esp
    Push(c, c.edx);  // 006CBC87 push edx
    W32(c.eax, 0x694F50u);  // 006CBC88 mov dword ptr [eax], 0x694F50
    CallAt(c, 0x001A75D0, 0x006CBC93);  // 006CBC8E call 0x001A75D0
    c.eax = R32(0x921F94u);  // 006CBC93 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006CBC98 add esp, 0x08
    if (c.eax != c.ebx) {  // 006CBC9D jz 0x006CBCA4
        c.eax = c.eax + 0x4u;  // 006CBC9F add eax, 0x04
        goto loc_006CBCA6;  // 006CBCA2 jmp 0x006CBCA6
    }
    c.eax = 0u;  // 006CBCA4 xor eax, eax
loc_006CBCA6:
    c.esi = R32(c.eax);  // 006CBCA6 mov esi, [eax]
    Push(c, 0xCu);  // 006CBCA8 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CBCB0);  // 006CBCAA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CBCB0 add esp, 0x04
    if (c.eax != c.ebx) {  // 006CBCB5 jz 0x006CBCC9
        W32(c.eax, 0x7F5BA0u);  // 006CBCB7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6CA350u);  // 006CBCBD mov dword ptr [eax+0x04], 0x6CA350
        W32(c.eax + 0x8u, c.esi);  // 006CBCC4 mov [eax+0x08], esi
        goto loc_006CBCCB;  // 006CBCC7 jmp 0x006CBCCB
    }
    c.eax = 0u;  // 006CBCC9 xor eax, eax
loc_006CBCCB:
    Push(c, c.ebx);  // 006CBCCB push ebx
    Push(c, c.eax);  // 006CBCCC push eax
    Push(c, c.esi);  // 006CBCCD push esi
    Push(c, c.ebx);  // 006CBCCE push ebx
    Push(c, c.ebx);  // 006CBCCF push ebx
    Push(c, c.ebx);  // 006CBCD0 push ebx
    CallAt(c, R32(0x92216Cu), 0x006CBCD7);  // 006CBCD1 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CBCD7 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CBCDC add esp, 0x18
    if (c.eax != c.ebx) {  // 006CBCE1 jz 0x006CBCE8
        c.ecx = c.eax + 0x4u;  // 006CBCE3 lea ecx, [eax+0x04]
        goto loc_006CBCEA;  // 006CBCE6 jmp 0x006CBCEA
    }
    c.ecx = 0u;  // 006CBCE8 xor ecx, ecx
loc_006CBCEA:
    c.eax = 0x3C3A3032u;  // 006CBCEA mov eax, 0x3C3A3032
    Push(c, c.eax);  // 006CBCEF push eax
    Push(c, c.ecx);  // 006CBCF0 push ecx
    c.ecx = R32(c.ecx);  // 006CBCF1 mov ecx, [ecx]
    c.eax = c.esp;  // 006CBCF3 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006CBCF5 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006CBCF9 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006CBD00);  // 006CBCFB call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006CBD00 add esp, 0x08
    Push(c, 0x816B20u);  // 006CBD03 push 0x816B20
    c.ecx = c.esp + 0x14u;  // 006CBD08 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CBD11);  // 006CBD0C call 0x0011EB50
    Push(c, c.ebx);  // 006CBD11 push ebx
    c.edx = c.esp + 0x18u;  // 006CBD12 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006CBD16 push edx
    c.eax = 0xD786B4Cu;  // 006CBD17 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006CBD1C push eax
    c.eax = c.esp + 0x1Cu;  // 006CBD1D lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006CBD21 push eax
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 006CBD22 mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011F5D0, 0x006CBD2C);  // 006CBD27 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006CBD2C add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006CBD2F lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 006CBD33 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x006CBD3D);  // 006CBD38 call 0x0011D640
    Push(c, 0x815D5Cu);  // 006CBD3D push 0x815D5C
    c.ecx = c.esp + 0x14u;  // 006CBD42 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CBD4B);  // 006CBD46 call 0x0011EB50
    ua = R32(c.esp + 0x1Cu); ub = c.ebx;
    W8(c.esp + 0x34u, uint8_t(0x5u));  // 006CBD4F mov byte ptr [esp+0x34], 0x05
    if (ua <= ub) {  // 006CBD54 jnbe 0x006CBD63
        Push(c, 0x4u);  // 006CBD56 push 0x04
        Push(c, 0x1u);  // 006CBD58 push 0x01
        c.ecx = c.esp + 0x1Cu;  // 006CBD5A lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x006CBD63);  // 006CBD5E call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x14u);  // 006CBD63 mov ecx, [esp+0x14]
    c.eax = R32(c.ecx);  // 006CBD67 mov eax, [ecx]
    Push(c, c.ebx);  // 006CBD69 push ebx
    Push(c, c.ebx);  // 006CBD6A push ebx
    Push(c, c.ebx);  // 006CBD6B push ebx
    c.edx = c.esp + 0x1Cu;  // 006CBD6C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006CBD70 push edx
    Push(c, c.eax);  // 006CBD71 push eax
    CallAt(c, R32(0x9221DCu), 0x006CBD78);  // 006CBD72 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006CBD78 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006CBD7B lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 006CBD7F mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x006CBD89);  // 006CBD84 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 006CBD89 mov ecx, [esp+0x1C]
    c.eax = 0u;  // 006CBD8D xor eax, eax
    c.esi = 0u;  // 006CBD8F xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006CBD93 setnle al
    c.ebp = 0x694CC0u;  // 006CBD96 mov ebp, 0x694CC0
    if (c.eax == c.ebx) goto loc_006CBE05;  // 006CBD9D jz 0x006CBE05
loc_006CBDA0:
    if (c.esi < c.ecx) {  // 006CBDA2 jnb 0x006CBDAD
        c.eax = R32(c.esp + 0x14u);  // 006CBDA4 mov eax, [esp+0x14]
        c.eax = c.eax + c.esi * 4;  // 006CBDA8 lea eax, [eax+esi*4]
        goto loc_006CBDC5;  // 006CBDAB jmp 0x006CBDC5
    }
    c.eax = c.esi + 0x1u;  // 006CBDAD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006CBDB0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006CBDB3 push ecx
    Push(c, c.eax);  // 006CBDB4 push eax
    c.ecx = c.esp + 0x1Cu;  // 006CBDB5 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006CBDBE);  // 006CBDB9 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 006CBDBE mov edx, [esp+0x14]
    c.eax = c.edx + c.esi * 4;  // 006CBDC2 lea eax, [edx+esi*4]
loc_006CBDC5:
    c.edi = R32(c.eax);  // 006CBDC5 mov edi, [eax]
    Push(c, 0xCu);  // 006CBDC7 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CBDCF);  // 006CBDC9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CBDCF add esp, 0x04
    if (c.eax != c.ebx) {  // 006CBDD4 jz 0x006CBDE4
        W32(c.eax, 0x7F5BA0u);  // 006CBDD6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 006CBDDC mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 006CBDDF mov [eax+0x08], edi
        goto loc_006CBDE6;  // 006CBDE2 jmp 0x006CBDE6
    }
    c.eax = 0u;  // 006CBDE4 xor eax, eax
loc_006CBDE6:
    Push(c, c.ebx);  // 006CBDE6 push ebx
    Push(c, c.eax);  // 006CBDE7 push eax
    Push(c, c.edi);  // 006CBDE8 push edi
    Push(c, c.ebx);  // 006CBDE9 push ebx
    Push(c, c.ebx);  // 006CBDEA push ebx
    Push(c, c.ebx);  // 006CBDEB push ebx
    CallAt(c, R32(0x92216Cu), 0x006CBDF2);  // 006CBDEC call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 006CBDF2 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 006CBDF6 add esp, 0x18
    c.esi = c.esi + 1u;  // 006CBDF9 inc esi
    c.eax = 0u;  // 006CBDFA xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006CBDFE setl al
    if (c.eax != c.ebx) goto loc_006CBDA0;  // 006CBE03 jnz 0x006CBDA0
loc_006CBE05:
    c.eax = R32(0x921F94u);  // 006CBE05 mov eax, [0x00921F94]
    if (c.eax != c.ebx) {  // 006CBE0C jz 0x006CBE13
        c.ecx = c.eax + 0x4u;  // 006CBE0E lea ecx, [eax+0x04]
        goto loc_006CBE15;  // 006CBE11 jmp 0x006CBE15
    }
    c.ecx = 0u;  // 006CBE13 xor ecx, ecx
loc_006CBE15:
    Push(c, 0x8190E8u);  // 006CBE15 push 0x8190E8
    Push(c, c.ecx);  // 006CBE1A push ecx
    c.ecx = R32(c.ecx);  // 006CBE1B mov ecx, [ecx]
    c.eax = c.esp;  // 006CBE1D mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006CBE1F mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006CBE23 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006CBE2A);  // 006CBE25 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006CBE2A add esp, 0x08
    Push(c, 0x816B10u);  // 006CBE2D push 0x816B10
    c.ecx = c.esp + 0x14u;  // 006CBE32 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CBE3B);  // 006CBE36 call 0x0011EB50
    Push(c, c.ebx);  // 006CBE3B push ebx
    c.edx = c.esp + 0x18u;  // 006CBE3C lea edx, [esp+0x18]
    Push(c, c.edx);  // 006CBE40 push edx
    c.eax = 0xD786B4Cu;  // 006CBE41 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006CBE46 push eax
    c.eax = c.esp + 0x1Cu;  // 006CBE47 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006CBE4B push eax
    W8(c.esp + 0x44u, uint8_t(0x6u));  // 006CBE4C mov byte ptr [esp+0x44], 0x06
    CallAt(c, 0x0011F5D0, 0x006CBE56);  // 006CBE51 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006CBE56 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006CBE59 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 006CBE5D mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x006CBE67);  // 006CBE62 call 0x0011D640
    c.eax = R32(c.esp + 0x1Cu);  // 006CBE67 mov eax, [esp+0x1C]
    c.ecx = 0u;  // 006CBE6B xor ecx, ecx
    c.esi = 0u;  // 006CBE6D xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 006CBE71 setnle cl
    if (c.ecx == c.ebx) goto loc_006CBEDD;  // 006CBE76 jz 0x006CBEDD
loc_006CBE78:
    if (c.esi < c.eax) {  // 006CBE7A jnb 0x006CBE85
        c.ecx = R32(c.esp + 0x14u);  // 006CBE7C mov ecx, [esp+0x14]
        c.eax = c.ecx + c.esi * 4;  // 006CBE80 lea eax, [ecx+esi*4]
        goto loc_006CBE9D;  // 006CBE83 jmp 0x006CBE9D
    }
    c.eax = c.esi + 0x1u;  // 006CBE85 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 006CBE88 lea edx, [eax+0x03]
    Push(c, c.edx);  // 006CBE8B push edx
    Push(c, c.eax);  // 006CBE8C push eax
    c.ecx = c.esp + 0x1Cu;  // 006CBE8D lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006CBE96);  // 006CBE91 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 006CBE96 mov eax, [esp+0x14]
    c.eax = c.eax + c.esi * 4;  // 006CBE9A lea eax, [eax+esi*4]
loc_006CBE9D:
    c.edi = R32(c.eax);  // 006CBE9D mov edi, [eax]
    Push(c, 0xCu);  // 006CBE9F push 0x0C
    CallAt(c, R32(0x922928u), 0x006CBEA7);  // 006CBEA1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CBEA7 add esp, 0x04
    if (c.eax != c.ebx) {  // 006CBEAC jz 0x006CBEBC
        W32(c.eax, 0x7F5BA0u);  // 006CBEAE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 006CBEB4 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 006CBEB7 mov [eax+0x08], edi
        goto loc_006CBEBE;  // 006CBEBA jmp 0x006CBEBE
    }
    c.eax = 0u;  // 006CBEBC xor eax, eax
loc_006CBEBE:
    Push(c, c.ebx);  // 006CBEBE push ebx
    Push(c, c.eax);  // 006CBEBF push eax
    Push(c, c.edi);  // 006CBEC0 push edi
    Push(c, c.ebx);  // 006CBEC1 push ebx
    Push(c, c.ebx);  // 006CBEC2 push ebx
    Push(c, c.ebx);  // 006CBEC3 push ebx
    CallAt(c, R32(0x92216Cu), 0x006CBECA);  // 006CBEC4 call [0x0092216C]
    c.eax = R32(c.esp + 0x34u);  // 006CBECA mov eax, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 006CBECE add esp, 0x18
    c.esi = c.esi + 1u;  // 006CBED1 inc esi
    c.ecx = 0u;  // 006CBED2 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006CBED6 setl cl
    if (c.ecx != c.ebx) goto loc_006CBE78;  // 006CBEDB jnz 0x006CBE78
loc_006CBEDD:
    Push(c, c.ecx);  // 006CBEDD push ecx
    c.ecx = c.esp;  // 006CBEDE mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006CBEE0 mov [esp+0x14], esp
    Push(c, 0x815C4Cu);  // 006CBEE4 push 0x815C4C
    CallAt(c, 0x0011EB50, 0x006CBEEE);  // 006CBEE9 call 0x0011EB50
    CallAt(c, 0x00182670, 0x006CBEF3);  // 006CBEEE call 0x00182670
    c.eax = R32(c.esp + 0x18u);  // 006CBEF3 mov eax, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 006CBEF7 add esp, 0x04
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 006CBEFC mov byte ptr [esp+0x34], bl
    if (ua != ub) {  // 006CBF00 jz 0x006CBF0B
        Push(c, c.eax);  // 006CBF02 push eax
        CallAt(c, 0x002F5E10, 0x006CBF08);  // 006CBF03 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006CBF08 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 006CBF0B mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 006CBF11 mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != ub) {  // 006CBF19 jz 0x006CBF24
        Push(c, c.eax);  // 006CBF1B push eax
        CallAt(c, 0x002F5E10, 0x006CBF21);  // 006CBF1C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006CBF21 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 006CBF24 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 006CBF28 pop edi
    c.esi = Pop(c);  // 006CBF29 pop esi
    c.ebp = Pop(c);  // 006CBF2A pop ebp
    W32(c.fs_base, c.ecx);  // 006CBF2B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006CBF32 pop ebx
    c.esp = c.esp + 0x28u;  // 006CBF33 add esp, 0x28
    return Ret(c);  // 006CBF36 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0069DC70) { decomp::BroLvl_omaha_beach_TankDozer(ctx); }
DECOMP_FUNC(006A8720) { decomp::BroLvl_omaha_beach_BoatLanding(ctx); }
DECOMP_FUNC(006AA170) { decomp::BroLvl_omaha_beach_DepotScene(ctx); }
DECOMP_FUNC(006ADEF0) { decomp::BroLvl_omaha_beach_First88MortarThrow(ctx); }
DECOMP_FUNC(006B2920) { decomp::BroLvl_omaha_beach_AntiTankGun(ctx); }
DECOMP_FUNC(006B6970) { decomp::BroLvl_omaheach_WaitTill_Objective_SetOrigin_squad_guy(ctx); }
DECOMP_FUNC(006B77E0) { decomp::BroLvl_omaheach_Start_beach_Building5Panzers_Etc(ctx); }
DECOMP_FUNC(006B9D00) { decomp::BroLvl_omaha_beach_Building3(ctx); }
DECOMP_FUNC(006BA260) { decomp::BroLvl_omaha_beach_Building4(ctx); }
DECOMP_FUNC(006C1BB0) { decomp::BroLvl_omaheach_EndOnString_HashMap_Find_PROLOGUE(ctx); }
DECOMP_FUNC(006CBB60) { decomp::BroLvl_omaha_beach_EngineerStart(ctx); }
