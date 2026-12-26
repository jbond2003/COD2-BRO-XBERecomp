// script / TROINA mission section, agent 2 round 39: troina level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_troina_EndOn_WaitTill_event3_mg42_target (006700F0): calls the script interface's Scr_EndOn, Scr_WaitTill, Scr_Wait, the script interface's GScr_GetEntArray ("event3_mg42_target"), the script interface's GScr_LinkToTagWithOffset, Scr_WaitTill, the script interface's GScr_GetEntArray ("balcony_target_1"), the script interface's GScr_Unlink, the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x89C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_troina_EndOn_WaitTill_event3_mg42_target(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006700F0 push 0xFFFFFFFF
    Push(c, 0x359900u);  // 006700F2 push 0x359900
    c.eax = R32(c.fs_base);  // 006700F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006700FD push eax
    W32(c.fs_base, c.esp);  // 006700FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00670105 sub esp, 0x34
    LoadSS(c, 0, R32(0x922EB8u));  // 00670108 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(0x921F4Cu);  // 00670110 mov eax, [0x00921F4C]
    ua = c.eax;
    Push(c, c.esi);  // 00670117 push esi
    Push(c, c.edi);  // 00670118 push edi
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00670119 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0067011F movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00670125 movss [esp+0x20], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0067012B movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00670131 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00670137 movss [esp+0x14], xmm0
    if (ua != 0) {  // 0067013D jz 0x00670144
        c.eax = c.eax + 0x4u;  // 0067013F add eax, 0x04
        goto loc_00670146;  // 00670142 jmp 0x00670146
    }
    c.eax = 0u;  // 00670144 xor eax, eax
loc_00670146:
    c.eax = R32(c.eax);  // 00670146 mov eax, [eax]
    Push(c, 0xCE7546E0u);  // 00670148 push 0xCE7546E0
    Push(c, c.eax);  // 0067014D push eax
    CallAt(c, R32(0x922188u), 0x00670154);  // 0067014E call [0x00922188]
    c.ecx = R32(0x921F4Cu);  // 00670154 mov ecx, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0067015A add esp, 0x08
    if (c.ecx != 0) {  // 0067015F jz 0x00670166
        c.ecx = c.ecx + 0x4u;  // 00670161 add ecx, 0x04
        goto loc_00670168;  // 00670164 jmp 0x00670168
    }
    c.ecx = 0u;  // 00670166 xor ecx, ecx
loc_00670168:
    c.eax = 0xFEF5FC68u;  // 00670168 mov eax, 0xFEF5FC68
    Push(c, c.eax);  // 0067016D push eax
    Push(c, c.ecx);  // 0067016E push ecx
    c.ecx = R32(c.ecx);  // 0067016F mov ecx, [ecx]
    c.eax = c.esp;  // 00670171 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00670173 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00670177 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0067017E);  // 00670179 call 0x0011E570
    c.edx = R32(0x921F4Cu);  // 0067017E mov edx, [0x00921F4C]
    Push(c, 0x40000000u);  // 00670184 push 0x40000000
    W8(c.edx + 0x89Cu, uint8_t(0x1u));  // 00670189 mov byte ptr [edx+0x89C], 0x01
    CallAt(c, 0x0011E4F0, 0x00670195);  // 00670190 call 0x0011E4F0
    c.xmm[0] = X86Xmm{};  // 00670195 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83F09Cu));  // 00670198 movss xmm1, dword ptr [0x0083F09C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006701A0 movss [esp+0x34], xmm0
    c.ecx = R32(c.esp + 0x34u);  // 006701A6 mov ecx, [esp+0x34]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006701AA movss [esp+0x30], xmm0
    c.eax = R32(c.esp + 0x30u);  // 006701B0 mov eax, [esp+0x30]
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 006701B4 movss [esp+0x38], xmm1
    c.edx = R32(c.esp + 0x38u);  // 006701BA mov edx, [esp+0x38]
    W32(c.esp + 0x28u, c.ecx);  // 006701BE mov [esp+0x28], ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006701C2 movss [esp+0x34], xmm0
    c.ecx = R32(c.esp + 0x34u);  // 006701C8 mov ecx, [esp+0x34]
    c.esp = c.esp + 0xCu;  // 006701CC add esp, 0x0C
    W32(c.esp + 0x18u, c.eax);  // 006701CF mov [esp+0x18], eax
    W32(c.esp + 0x20u, c.edx);  // 006701D3 mov [esp+0x20], edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006701D7 movss [esp+0x24], xmm0
    c.eax = R32(c.esp + 0x24u);  // 006701DD mov eax, [esp+0x24]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006701E1 movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 006701E7 mov edx, [esp+0x2C]
    W32(c.esp + 0x10u, c.ecx);  // 006701EB mov [esp+0x10], ecx
    Push(c, 0x814240u);  // 006701EF push 0x814240
    c.ecx = c.esp + 0xCu;  // 006701F4 lea ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.eax);  // 006701F8 mov [esp+0x10], eax
    W32(c.esp + 0x18u, c.edx);  // 006701FC mov [esp+0x18], edx
    CallAt(c, 0x0011EB50, 0x00670205);  // 00670200 call 0x0011EB50
    Push(c, 0x0u);  // 00670205 push 0x00
    Push(c, 0x0u);  // 00670207 push 0x00
    Push(c, 0x0u);  // 00670209 push 0x00
    c.eax = c.esp + 0x14u;  // 0067020B lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0067020F push 0xD786B4C
    Push(c, c.eax);  // 00670214 push eax
    W32(c.esp + 0x58u, 0x0u);  // 00670215 mov dword ptr [esp+0x58], 0x00
    CallAt(c, R32(0x9221C4u), 0x00670223);  // 0067021D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00670223 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00670226 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0067022A mov esi, eax
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0067022C mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00670239);  // 00670234 call 0x0011D640
    c.ecx = R32(0x921F4Cu);  // 00670239 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x7F8u);  // 0067023F mov eax, [ecx+0x7F8]
    Push(c, 0x0u);  // 00670245 push 0x00
    c.edx = c.esp + 0x10u;  // 00670247 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0067024B push edx
    c.ecx = c.esp + 0x20u;  // 0067024C lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00670250 push ecx
    Push(c, 0x922E90u);  // 00670251 push 0x922E90
    Push(c, c.eax);  // 00670256 push eax
    Push(c, c.esi);  // 00670257 push esi
    CallAt(c, R32(0x9224F4u), 0x0067025E);  // 00670258 call [0x009224F4]
    c.eax = R32(0x921F4Cu);  // 0067025E mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00670263 add esp, 0x18
    if (c.eax != 0) {  // 00670268 jz 0x0067026F
        c.ecx = c.eax + 0x4u;  // 0067026A lea ecx, [eax+0x04]
        goto loc_00670271;  // 0067026D jmp 0x00670271
    }
    c.ecx = 0u;  // 0067026F xor ecx, ecx
loc_00670271:
    c.edx = R32(c.ecx);  // 00670271 mov edx, [ecx]
    c.eax = 0xA4ED1673u;  // 00670273 mov eax, 0xA4ED1673
    Push(c, c.eax);  // 00670278 push eax
    Push(c, c.ecx);  // 00670279 push ecx
    c.eax = c.esp;  // 0067027A mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0067027C mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 00670280 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00670287);  // 00670282 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00670287 add esp, 0x08
    Push(c, 0x81422Cu);  // 0067028A push 0x81422C
    c.ecx = c.esp + 0xCu;  // 0067028F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00670298);  // 00670293 call 0x0011EB50
    Push(c, 0x0u);  // 00670298 push 0x00
    Push(c, 0x0u);  // 0067029A push 0x00
    Push(c, 0x0u);  // 0067029C push 0x00
    c.eax = c.esp + 0x14u;  // 0067029E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 006702A2 push 0xD786B4C
    Push(c, c.eax);  // 006702A7 push eax
    W32(c.esp + 0x58u, 0x1u);  // 006702A8 mov dword ptr [esp+0x58], 0x01
    CallAt(c, R32(0x9221C4u), 0x006702B6);  // 006702B0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006702B6 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006702B9 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 006702BD mov edi, eax
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 006702BF mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006702CC);  // 006702C7 call 0x0011D640
    Push(c, c.esi);  // 006702CC push esi
    CallAt(c, R32(0x92250Cu), 0x006702D3);  // 006702CD call [0x0092250C]
    c.ecx = c.esp + 0x34u;  // 006702D3 lea ecx, [esp+0x34]
    Push(c, c.edi);  // 006702D7 push edi
    Push(c, c.ecx);  // 006702D8 push ecx
    CallAt(c, R32(0x922B20u), 0x006702DF);  // 006702D9 call [0x00922B20]
    c.edx = R32(c.eax);  // 006702DF mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 006702E1 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 006702E5 mov ecx, [eax+0x04]
    Push(c, 0x0u);  // 006702E8 push 0x00
    Push(c, 0x0u);  // 006702EA push 0x00
    W32(c.esp + 0x3Cu, c.ecx);  // 006702EC mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 006702F0 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 006702F3 push 0x00
    c.eax = c.esp + 0x3Cu;  // 006702F5 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 006702F9 push eax
    Push(c, c.esi);  // 006702FA push esi
    W32(c.esp + 0x4Cu, c.edx);  // 006702FB mov [esp+0x4C], edx
    CallAt(c, R32(0x922794u), 0x00670305);  // 006702FF call [0x00922794]
    c.ecx = R32(0x921F4Cu);  // 00670305 mov ecx, [0x00921F4C]
    W8(c.ecx + 0x89Cu, uint8_t(0x0u));  // 0067030B mov byte ptr [ecx+0x89C], 0x00
    c.edx = R32(0x921F4Cu);  // 00670312 mov edx, [0x00921F4C]
    c.esi = R32(c.edx + 0x4u);  // 00670318 mov esi, [edx+0x04]
    Push(c, 0xCu);  // 0067031B push 0x0C
    CallAt(c, R32(0x922928u), 0x00670323);  // 0067031D call [0x00922928]
    c.esp = c.esp + 0x24u;  // 00670323 add esp, 0x24
    if (c.eax != 0) {  // 00670328 jz 0x0067033C
        W32(c.eax, 0x7F5BA0u);  // 0067032A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6700F0u);  // 00670330 mov dword ptr [eax+0x04], 0x6700F0
        W32(c.eax + 0x8u, c.esi);  // 00670337 mov [eax+0x08], esi
        goto loc_0067033E;  // 0067033A jmp 0x0067033E
    }
    c.eax = 0u;  // 0067033C xor eax, eax
loc_0067033E:
    Push(c, 0x0u);  // 0067033E push 0x00
    Push(c, c.eax);  // 00670340 push eax
    Push(c, c.esi);  // 00670341 push esi
    Push(c, 0x0u);  // 00670342 push 0x00
    Push(c, 0x0u);  // 00670344 push 0x00
    Push(c, 0x0u);  // 00670346 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0067034E);  // 00670348 call [0x0092216C]
    c.ecx = R32(c.esp + 0x54u);  // 0067034E mov ecx, [esp+0x54]
    c.esp = c.esp + 0x18u;  // 00670352 add esp, 0x18
    c.edi = Pop(c);  // 00670355 pop edi
    W32(c.fs_base, c.ecx);  // 00670356 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0067035D pop esi
    c.esp = c.esp + 0x40u;  // 0067035E add esp, 0x40
    return Ret(c);  // 00670361 ret
}

// BroLvl_troina_DynArray_Resize_IsAlive (006757C8): calls DynArray_Resize, the script interface's GScr_IsAlive, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's Scr_Abs, the script interface's Scr_Length, the script interface's Scr_VectorNormalize, DynArray_Resize, BroLvl_troina_GetTagOrigin_PhysicsLaunch_Bip01_Neck, Scr_Free; in an SEH frame, its script strings released
void BroLvl_troina_DynArray_Resize_IsAlive(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 006757C8 lea esp, [esp]
loc_006757D0:
    c.ecx = R32(c.esp + 0x90u);  // 006757D0 mov ecx, [esp+0x90]
    c.eax = c.esi - 0x1u;  // 006757D7 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006757DC jb 0x006757F6
        c.eax = c.esi + 0x3u;  // 006757DE lea eax, [esi+0x03]
        Push(c, c.eax);  // 006757E1 push eax
        Push(c, c.esi);  // 006757E2 push esi
        c.ecx = c.esp + 0x90u;  // 006757E3 lea ecx, [esp+0x90]
        CallAt(c, 0x00015A90, 0x006757EF);  // 006757EA call 0x00015A90
        c.ebp = R32(c.esp + 0x88u);  // 006757EF mov ebp, [esp+0x88]
    }
    c.edi = c.ebx + c.ebp * 1;  // 006757F6 lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 006757F9 mov eax, edi
    c.eax = R32(c.eax);  // 006757FB mov eax, [eax]
    Push(c, c.eax);  // 006757FD push eax
    CallAt(c, R32(0x922210u), 0x00675804);  // 006757FE call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00675804 add esp, 0x04
    if (c.eax == 0) goto loc_00675A07;  // 00675809 jz 0x00675A07
    c.ecx = R32(c.esp + 0x84u);  // 0067580F mov ecx, [esp+0x84]
    Push(c, c.ecx);  // 00675816 push ecx
    c.edx = c.esp + 0x60u;  // 00675817 lea edx, [esp+0x60]
    Push(c, c.edx);  // 0067581B push edx
    CallAt(c, R32(0x922B20u), 0x00675822);  // 0067581C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00675822 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00675824 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00675827 mov eax, [eax+0x08]
    W32(c.esp + 0x4Cu, c.ecx);  // 0067582A mov [esp+0x4C], ecx
    c.ecx = R32(c.esp + 0x98u);  // 0067582E mov ecx, [esp+0x98]
    W32(c.esp + 0x54u, c.eax);  // 00675835 mov [esp+0x54], eax
    c.eax = c.esi - 0x1u;  // 00675839 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 0067583C add esp, 0x08
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x48u, c.edx);  // 00675841 mov [esp+0x48], edx
    if (ua >= ub) {  // 00675845 jb 0x00675862
        c.ecx = c.esi + 0x3u;  // 00675847 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0067584A push ecx
        Push(c, c.esi);  // 0067584B push esi
        c.ecx = c.esp + 0x90u;  // 0067584C lea ecx, [esp+0x90]
        CallAt(c, 0x00015A90, 0x00675858);  // 00675853 call 0x00015A90
        c.ebp = R32(c.esp + 0x88u);  // 00675858 mov ebp, [esp+0x88]
        c.edi = c.ebx + c.ebp * 1;  // 0067585F lea edi, [ebx+ebp*1]
    }
    c.eax = c.edi;  // 00675862 mov eax, edi
    c.edx = R32(c.eax);  // 00675864 mov edx, [eax]
    Push(c, c.edx);  // 00675866 push edx
    c.eax = c.esp + 0x6Cu;  // 00675867 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 0067586B push eax
    CallAt(c, R32(0x922B20u), 0x00675872);  // 0067586C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00675872 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00675874 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00675877 mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.eax);  // 0067587A mov [esp+0x48], eax
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0067587E movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x54u);  // 00675884 subss xmm0, [esp+0x54]
    W32(c.esp + 0x40u, c.ecx);  // 0067588A mov [esp+0x40], ecx
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 0067588E movss xmm2, dword ptr [esp+0x40]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x4Cu);  // 00675894 subss xmm2, [esp+0x4C]
    W32(c.esp + 0x44u, c.edx);  // 0067589A mov [esp+0x44], edx
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 0067589E movss xmm1, dword ptr [esp+0x44]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x50u);  // 006758A4 subss xmm1, [esp+0x50]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 006758AA movss [esp+0x60], xmm0
    c.eax = R32(c.esp + 0x60u);  // 006758B0 mov eax, [esp+0x60]
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 006758B4 movss [esp+0x58], xmm2
    c.ecx = R32(c.esp + 0x58u);  // 006758BA mov ecx, [esp+0x58]
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 006758BE movss [esp+0x5C], xmm1
    c.edx = R32(c.esp + 0x5Cu);  // 006758C4 mov edx, [esp+0x5C]
    Push(c, c.eax);  // 006758C8 push eax
    W32(c.esp + 0x2Cu, c.ecx);  // 006758C9 mov [esp+0x2C], ecx
    W32(c.esp + 0x30u, c.edx);  // 006758CD mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.eax);  // 006758D1 mov [esp+0x34], eax
    CallAt(c, R32(0x922260u), 0x006758DB);  // 006758D5 call [0x00922260]
    FstpF(c, c.esp + 0x34u);  // 006758DB fstp [esp+0x34]
    c.eax = c.esp + 0x2Cu;  // 006758DF lea eax, [esp+0x2C]
    Push(c, c.eax);  // 006758E3 push eax
    CallAt(c, R32(0x922270u), 0x006758EA);  // 006758E4 call [0x00922270]
    c.ecx = R32(c.esp + 0xA4u);  // 006758EA mov ecx, [esp+0xA4]
    FstpF(c, c.esp + 0xACu);  // 006758F1 fstp [esp+0xAC]
    c.edx = R32(c.esp + 0xACu);  // 006758F8 mov edx, [esp+0xAC]
    W32(c.esp + 0x20u, c.edx);  // 006758FF mov [esp+0x20], edx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00675903 movss xmm0, dword ptr [esp+0x20]
    c.esp = c.esp + 0x10u;  // 00675909 add esp, 0x10
    W32(c.esp + 0x14u, c.ecx);  // 0067590C mov [esp+0x14], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x14u)) {  // 00675915 jbe 0x0067591E
        c.eax = 0x1u;  // 00675917 mov eax, 0x01
        goto loc_00675920;  // 0067591C jmp 0x00675920
    }
    c.eax = 0u;  // 0067591E xor eax, eax
loc_00675920:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00675920 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0067592B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00675A07;  // 0067592F jp 0x00675A07
    LoadSS(c, 0, R32(0x922EB8u));  // 00675935 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x20u;  // 0067593D lea eax, [esp+0x20]
    Push(c, c.eax);  // 00675941 push eax
    c.ecx = c.esp + 0x30u;  // 00675942 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00675946 push ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00675947 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0067594D movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00675953 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922280u), 0x0067595F);  // 00675959 call [0x00922280]
    c.edx = R32(c.esp + 0x34u);  // 0067595F mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 00675963 mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x3Cu);  // 00675967 mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(c.esp + 0xA4u));  // 0067596B movss xmm0, dword ptr [esp+0xA4]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x9Cu);  // 00675974 divss xmm0, [esp+0x9C]
    LoadSS(c, 1, R32(c.esp + 0xA0u));  // 0067597D movss xmm1, dword ptr [esp+0xA0]
    W32(c.esp + 0x28u, c.edx);  // 00675986 mov [esp+0x28], edx
    c.edx = R32(c.esp + 0x20u);  // 0067598A mov edx, [esp+0x20]
    W32(c.esp + 0x2Cu, c.eax);  // 0067598E mov [esp+0x2C], eax
    W32(c.esp + 0x30u, c.ecx);  // 00675992 mov [esp+0x30], ecx
    c.ecx = R32(c.esp + 0x98u);  // 00675996 mov ecx, [esp+0x98]
    W32(c.esp + 0x1Cu, c.edx);  // 0067599D mov [esp+0x1C], edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 006759A1 mulss xmm0, [esp+0x1C]
    c.eax = c.esi - 0x1u;  // 006759A7 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 006759AA add esp, 0x08
    ua = c.eax; ub = c.ecx;
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 006759AF subss xmm1, xmm0
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 006759B3 movss [esp+0x1C], xmm1
    if (ua >= ub) {  // 006759B9 jb 0x006759D6
        c.eax = c.esi + 0x3u;  // 006759BB lea eax, [esi+0x03]
        Push(c, c.eax);  // 006759BE push eax
        Push(c, c.esi);  // 006759BF push esi
        c.ecx = c.esp + 0x90u;  // 006759C0 lea ecx, [esp+0x90]
        CallAt(c, 0x00015A90, 0x006759CC);  // 006759C7 call 0x00015A90
        c.ebp = R32(c.esp + 0x88u);  // 006759CC mov ebp, [esp+0x88]
        c.edi = c.ebx + c.ebp * 1;  // 006759D3 lea edi, [ebx+ebp*1]
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 006759D6 mov ecx, [esp+0x1C]
    c.eax = R32(c.esp + 0x20u);  // 006759DA mov eax, [esp+0x20]
    Push(c, c.ecx);  // 006759DE push ecx
    c.ecx = R32(c.esp + 0x28u);  // 006759DF mov ecx, [esp+0x28]
    c.esp = c.esp - 0xCu;  // 006759E3 sub esp, 0x0C
    c.edx = c.esp;  // 006759E6 mov edx, esp
    W32(c.edx, c.eax);  // 006759E8 mov [edx], eax
    c.eax = R32(c.esp + 0x38u);  // 006759EA mov eax, [esp+0x38]
    W32(c.edx + 0x4u, c.ecx);  // 006759EE mov [edx+0x04], ecx
    Push(c, c.ecx);  // 006759F1 push ecx
    c.ecx = R32(c.edi);  // 006759F2 mov ecx, [edi]
    W32(c.edx + 0x8u, c.eax);  // 006759F4 mov [edx+0x08], eax
    c.eax = c.esp;  // 006759F7 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006759F9 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006759FD mov [eax], ecx
    CallAt(c, 0x006694F0, 0x00675A04);  // 006759FF call 0x006694F0
    c.esp = c.esp + 0x14u;  // 00675A04 add esp, 0x14
loc_00675A07:
    c.edi = R32(c.esp + 0x90u);  // 00675A07 mov edi, [esp+0x90]
    c.esi = c.esi + 1u;  // 00675A0E inc esi
    c.eax = 0u;  // 00675A0F xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 00675A11 add ebx, 0x04
    c.edx = c.esi - 0x1u;  // 00675A14 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 00675A19 setl al
    if (c.eax != 0) goto loc_006757D0;  // 00675A1E jnz 0x006757D0
    ua = c.ebp;
    W32(c.esp + 0x7Cu, 0xFFFFFFFFu);  // 00675A26 mov dword ptr [esp+0x7C], 0xFFFFFFFF
    if (ua != 0) {  // 00675A2E jz 0x00675A39
        Push(c, c.ebp);  // 00675A30 push ebp
        CallAt(c, 0x002F5E10, 0x00675A36);  // 00675A31 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00675A36 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x74u);  // 00675A39 mov ecx, [esp+0x74]
    c.edi = Pop(c);  // 00675A3D pop edi
    c.esi = Pop(c);  // 00675A3E pop esi
    c.ebp = Pop(c);  // 00675A3F pop ebp
    W32(c.fs_base, c.ecx);  // 00675A40 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00675A47 pop ebx
    c.esp = c.esp + 0x70u;  // 00675A48 add esp, 0x70
    return Ret(c);  // 00675A4B ret
}

// BroLvl_troina_BonusAxisGrenade (00678310): calls the script interface's Scr_EndOn, Scr_WaitTill, the script interface's GScr_GetEntArray ("jl529"), the script interface's GScr_PlaySound ("grenade_dirt"), Scr_GetEntArray ("bonus_axis"), the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_SetOrigin, PtrVector_Assign_PROLOGUE_45C270, 0x675750, Scr_Free; sets to 1 the byte +0x4C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_troina_BonusAxisGrenade(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00678310 push 0xFFFFFFFF
    Push(c, 0x35A19Eu);  // 00678312 push 0x35A19E
    c.eax = R32(c.fs_base);  // 00678317 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067831D push eax
    W32(c.fs_base, c.esp);  // 0067831E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00678325 sub esp, 0x28
    Push(c, c.ebx);  // 00678328 push ebx
    c.ebx = 0u;  // 00678329 xor ebx, ebx
    Push(c, c.esi);  // 0067832B push esi
    W32(c.esp + 0x18u, c.ebx);  // 0067832C mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00678330 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 00678334 mov [esp+0x20], ebx
    c.eax = R32(0x921F4Cu);  // 00678338 mov eax, [0x00921F4C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, c.ebx);  // 0067833F mov [esp+0x38], ebx
    if (ua != ub) {  // 00678343 jz 0x0067834A
        c.eax = c.eax + 0x4u;  // 00678345 add eax, 0x04
        goto loc_0067834C;  // 00678348 jmp 0x0067834C
    }
    c.eax = 0u;  // 0067834A xor eax, eax
loc_0067834C:
    c.eax = R32(c.eax);  // 0067834C mov eax, [eax]
    Push(c, 0xE57C235Fu);  // 0067834E push 0xE57C235F
    Push(c, c.eax);  // 00678353 push eax
    CallAt(c, R32(0x922188u), 0x0067835A);  // 00678354 call [0x00922188]
    c.eax = R32(0x921F4Cu);  // 0067835A mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0067835F add esp, 0x08
    if (c.eax != c.ebx) {  // 00678364 jz 0x0067836B
        c.ecx = c.eax + 0x4u;  // 00678366 lea ecx, [eax+0x04]
        goto loc_0067836D;  // 00678369 jmp 0x0067836D
    }
    c.ecx = 0u;  // 0067836B xor ecx, ecx
loc_0067836D:
    c.eax = 0xA3829DE1u;  // 0067836D mov eax, 0xA3829DE1
    Push(c, c.eax);  // 00678372 push eax
    Push(c, c.ecx);  // 00678373 push ecx
    c.ecx = R32(c.ecx);  // 00678374 mov ecx, [ecx]
    c.eax = c.esp;  // 00678376 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00678378 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0067837C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00678383);  // 0067837E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00678383 add esp, 0x08
    Push(c, 0x814A10u);  // 00678386 push 0x814A10
    c.ecx = c.esp + 0xCu;  // 0067838B lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00678394);  // 0067838F call 0x0011EB50
    Push(c, c.ebx);  // 00678394 push ebx
    Push(c, c.ebx);  // 00678395 push ebx
    Push(c, c.ebx);  // 00678396 push ebx
    c.edx = c.esp + 0x14u;  // 00678397 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0067839B push 0xD786B4C
    Push(c, c.edx);  // 006783A0 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 006783A1 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x9221C4u), 0x006783AC);  // 006783A6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006783AC add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006783AF lea ecx, [esp+0x08]
    c.esi = c.eax;  // 006783B3 mov esi, eax
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 006783B5 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x006783BE);  // 006783B9 call 0x0011D640
    Push(c, 0x81430Cu);  // 006783BE push 0x81430C
    c.ecx = c.esp + 0xCu;  // 006783C3 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006783CC);  // 006783C7 call 0x0011EB50
    Push(c, c.ebx);  // 006783CC push ebx
    Push(c, c.ebx);  // 006783CD push ebx
    Push(c, c.ebx);  // 006783CE push ebx
    c.eax = c.esp + 0x14u;  // 006783CF lea eax, [esp+0x14]
    Push(c, c.eax);  // 006783D3 push eax
    Push(c, c.esi);  // 006783D4 push esi
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 006783D5 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x9221DCu), 0x006783E0);  // 006783DA call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006783E0 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006783E3 lea ecx, [esp+0x08]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 006783E7 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x006783F0);  // 006783EB call 0x0011D640
    Push(c, 0x814A04u);  // 006783F0 push 0x814A04
    c.ecx = c.esp + 0xCu;  // 006783F5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006783FE);  // 006783F9 call 0x0011EB50
    Push(c, c.ebx);  // 006783FE push ebx
    c.ecx = c.esp + 0x1Cu;  // 006783FF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00678403 push ecx
    c.eax = 0x2D36ED4Eu;  // 00678404 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00678409 push eax
    c.edx = c.esp + 0x14u;  // 0067840A lea edx, [esp+0x14]
    Push(c, c.edx);  // 0067840E push edx
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 0067840F mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011F5D0, 0x00678419);  // 00678414 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00678419 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0067841C lea ecx, [esp+0x08]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00678420 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00678429);  // 00678424 call 0x0011D640
    c.eax = c.esp + 0x24u;  // 00678429 lea eax, [esp+0x24]
    Push(c, c.esi);  // 0067842D push esi
    Push(c, c.eax);  // 0067842E push eax
    CallAt(c, R32(0x922B20u), 0x00678435);  // 0067842F call [0x00922B20]
    c.ecx = R32(c.eax);  // 00678435 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00678437 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0067843A mov eax, [eax+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 0067843D mov [esp+0x14], ecx
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 00678441 movss xmm2, dword ptr [esp+0x14]
    W32(c.esp + 0x18u, c.edx);  // 00678447 mov [esp+0x18], edx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0067844B movss xmm1, dword ptr [esp+0x18]
    W32(c.esp + 0x1Cu, c.eax);  // 00678451 mov [esp+0x1C], eax
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00678455 movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB68u);  // 0067845B subss xmm0, [0x0083EB68]
    Push(c, c.ecx);  // 00678463 push ecx
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 00678464 movss [esp+0x18], xmm2
    c.edx = R32(c.esp + 0x18u);  // 0067846A mov edx, [esp+0x18]
    c.ecx = c.esp;  // 0067846E mov ecx, esp
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00678470 movss [esp+0x1C], xmm1
    c.eax = R32(c.esp + 0x1Cu);  // 00678476 mov eax, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0067847A movss [esp+0x20], xmm0
    W32(c.ecx, c.edx);  // 00678480 mov [ecx], edx
    c.edx = R32(c.esp + 0x20u);  // 00678482 mov edx, [esp+0x20]
    W32(c.ecx + 0x4u, c.eax);  // 00678486 mov [ecx+0x04], eax
    Push(c, c.esi);  // 00678489 push esi
    W32(c.ecx + 0x8u, c.edx);  // 0067848A mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x00678493);  // 0067848D call [0x00922B24]
    LoadSS(c, 0, R32(0x83EB90u));  // 00678493 movss xmm0, dword ptr [0x0083EB90]
    c.esp = c.esp + 0xCu;  // 0067849B add esp, 0x0C
    c.eax = c.esp;  // 0067849E mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006784A0 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EDCCu));  // 006784A4 movss xmm0, dword ptr [0x0083EDCC]
    W32(c.esp + 0xCu, c.esp);  // 006784AC mov [esp+0x0C], esp
    Push(c, c.ecx);  // 006784B0 push ecx
    c.eax = c.esp;  // 006784B1 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006784B3 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB9Cu));  // 006784B7 movss xmm0, dword ptr [0x0083EB9C]
    W32(c.esp + 0x10u, c.esp);  // 006784BF mov [esp+0x10], esp
    Push(c, c.ecx);  // 006784C3 push ecx
    c.eax = c.esp;  // 006784C4 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006784C6 mov [esp+0x14], esp
    W32(c.eax, c.xmm[0].u[0]);  // 006784CA movss [eax], xmm0
    c.esp = c.esp - 0xCu;  // 006784CE sub esp, 0x0C
    c.ecx = c.esp;  // 006784D1 mov ecx, esp
    c.eax = c.esp + 0x30u;  // 006784D3 lea eax, [esp+0x30]
    W32(c.esp + 0x20u, c.esp);  // 006784D7 mov [esp+0x20], esp
    Push(c, c.eax);  // 006784DB push eax
    W32(c.ecx, c.ebx);  // 006784DC mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 006784DE mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 006784E1 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x006784E9);  // 006784E4 call 0x0045C270
    Push(c, c.ecx);  // 006784E9 push ecx
    c.eax = c.esp;  // 006784EA mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006784EC mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 006784F0 mov [eax], esi
    CallAt(c, 0x00675750, 0x006784F7);  // 006784F2 call 0x00675750
    c.eax = R32(c.esp + 0x34u);  // 006784F7 mov eax, [esp+0x34]
    c.esp = c.esp + 0x1Cu;  // 006784FB add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00678500 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 00678508 jz 0x00678513
        Push(c, c.eax);  // 0067850A push eax
        CallAt(c, 0x002F5E10, 0x00678510);  // 0067850B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00678510 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 00678513 mov ecx, [esp+0x30]
    c.esi = Pop(c);  // 00678517 pop esi
    W32(c.fs_base, c.ecx);  // 00678518 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0067851F pop ebx
    c.esp = c.esp + 0x34u;  // 00678520 add esp, 0x34
    return Ret(c);  // 00678523 ret
}

// BroLvl_troina_DynArray_Resize_GetOrigin (0068E918): calls DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's GScr_Unlink, DynArray_Resize, Mission_Call128430_Undef, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, Scr_Wait, DynArray_Resize, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_troina_DynArray_Resize_GetOrigin(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 0068E918 lea esp, [esp]
loc_0068E920:
    c.ebx = c.eax + 0x4F8u;  // 0068E920 lea ebx, [eax+0x4F8]
    c.eax = R32(c.ebx + 0x8u);  // 0068E926 mov eax, [ebx+0x08]
    c.ebp = c.esi - 0x1u;  // 0068E929 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 0068E92E jb 0x0068E93C
        c.eax = c.esi + 0x3u;  // 0068E930 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0068E933 push eax
        Push(c, c.esi);  // 0068E934 push esi
        c.ecx = c.ebx;  // 0068E935 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0068E93C);  // 0068E937 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0068E93C mov eax, [ebx]
    c.ecx = R32(c.eax + c.edi * 1);  // 0068E93E mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0068E941 add eax, edi
    Push(c, c.ecx);  // 0068E943 push ecx
    c.edx = c.esp + 0x48u;  // 0068E944 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0068E948 push edx
    CallAt(c, R32(0x922B20u), 0x0068E94F);  // 0068E949 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0068E94F mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0068E951 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0068E954 mov eax, [eax+0x08]
    c.ebx = R32(0x921F4Cu);  // 0068E957 mov ebx, [0x00921F4C]
    c.ebx = c.ebx + 0x4F8u;  // 0068E95D add ebx, 0x4F8
    W32(c.esp + 0x30u, c.eax);  // 0068E963 mov [esp+0x30], eax
    c.eax = R32(c.ebx + 0x8u);  // 0068E967 mov eax, [ebx+0x08]
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0068E96A movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 0068E970 subss xmm0, [esp+0x24]
    W32(c.esp + 0x28u, c.ecx);  // 0068E976 mov [esp+0x28], ecx
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 0068E97A movss xmm2, dword ptr [esp+0x28]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x1Cu);  // 0068E980 subss xmm2, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.edx);  // 0068E986 mov [esp+0x2C], edx
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0068E98A movss xmm1, dword ptr [esp+0x2C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x20u);  // 0068E990 subss xmm1, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 0068E996 add esp, 0x08
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 0068E99B movss [esp+0x2C], xmm2
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0068E9A1 movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0068E9A7 movss [esp+0x34], xmm0
    if (ua >= ub) {  // 0068E9AD jb 0x0068E9BB
        c.ecx = c.esi + 0x3u;  // 0068E9AF lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0068E9B2 push ecx
        Push(c, c.esi);  // 0068E9B3 push esi
        c.ecx = c.ebx;  // 0068E9B4 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0068E9BB);  // 0068E9B6 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0068E9BB mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 0068E9BD add eax, edi
    c.eax = R32(c.eax);  // 0068E9BF mov eax, [eax]
    Push(c, c.eax);  // 0068E9C1 push eax
    CallAt(c, R32(0x92250Cu), 0x0068E9C8);  // 0068E9C2 call [0x0092250C]
    LoadSS(c, 0, R32(0x7F6180u));  // 0068E9C8 movss xmm0, dword ptr [0x007F6180]
    c.eax = c.esp;  // 0068E9D0 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0068E9D2 movss [eax], xmm0
    c.ebx = R32(0x921F4Cu);  // 0068E9D6 mov ebx, [0x00921F4C]
    c.eax = R32(c.ebx + 0x500u);  // 0068E9DC mov eax, [ebx+0x500]
    c.ebx = c.ebx + 0x4F8u;  // 0068E9E2 add ebx, 0x4F8
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x14u, c.esp);  // 0068E9EA mov [esp+0x14], esp
    if (ua >= ub) {  // 0068E9EE jb 0x0068E9FC
        c.edx = c.esi + 0x3u;  // 0068E9F0 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0068E9F3 push edx
        Push(c, c.esi);  // 0068E9F4 push esi
        c.ecx = c.ebx;  // 0068E9F5 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0068E9FC);  // 0068E9F7 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x30u);  // 0068E9FC mov edx, [esp+0x30]
    c.eax = R32(c.ebx);  // 0068EA00 mov eax, [ebx]
    c.esp = c.esp - 0xCu;  // 0068EA02 sub esp, 0x0C
    c.ecx = c.esp;  // 0068EA05 mov ecx, esp
    W32(c.ecx, c.edx);  // 0068EA07 mov [ecx], edx
    c.edx = R32(c.esp + 0x40u);  // 0068EA09 mov edx, [esp+0x40]
    W32(c.ecx + 0x4u, c.edx);  // 0068EA0D mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x44u);  // 0068EA10 mov edx, [esp+0x44]
    Push(c, c.ecx);  // 0068EA14 push ecx
    c.eax = c.eax + c.edi;  // 0068EA15 add eax, edi
    c.eax = R32(c.eax);  // 0068EA17 mov eax, [eax]
    W32(c.ecx + 0x8u, c.edx);  // 0068EA19 mov [ecx+0x08], edx
    c.ecx = c.esp;  // 0068EA1C mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0068EA1E mov [esp+0x24], esp
    W32(c.ecx, c.eax);  // 0068EA22 mov [ecx], eax
    CallAt(c, 0x00132B40, 0x0068EA29);  // 0068EA24 call 0x00132B40
    c.eax = R32(0x921F4Cu);  // 0068EA29 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x500u);  // 0068EA2E mov ecx, [eax+0x500]
    c.esp = c.esp + 0x14u;  // 0068EA34 add esp, 0x14
    c.esi = c.esi + 1u;  // 0068EA37 inc esi
    c.ebx = 0u;  // 0068EA38 xor ebx, ebx
    c.edi = c.edi + 0x4u;  // 0068EA3A add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0068EA3D lea edx, [esi-0x01]
    SetLow8(c.ebx, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0068EA42 setl bl
    c.ecx = c.ebx;  // 0068EA45 mov ecx, ebx
    if (c.ecx != 0) goto loc_0068E920;  // 0068EA49 jnz 0x0068E920
    c.esi = R32(c.eax + 0x4u);  // 0068EA4F mov esi, [eax+0x04]
    Push(c, 0xCu);  // 0068EA52 push 0x0C
    CallAt(c, R32(0x922928u), 0x0068EA5A);  // 0068EA54 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0068EA5A add esp, 0x04
    if (c.eax != 0) {  // 0068EA5F jz 0x0068EA73
        W32(c.eax, 0x7F5BA0u);  // 0068EA61 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x68DE80u);  // 0068EA67 mov dword ptr [eax+0x04], 0x68DE80
        W32(c.eax + 0x8u, c.esi);  // 0068EA6E mov [eax+0x08], esi
        goto loc_0068EA75;  // 0068EA71 jmp 0x0068EA75
    }
    c.eax = 0u;  // 0068EA73 xor eax, eax
loc_0068EA75:
    Push(c, 0x0u);  // 0068EA75 push 0x00
    Push(c, c.eax);  // 0068EA77 push eax
    Push(c, c.esi);  // 0068EA78 push esi
    Push(c, 0x0u);  // 0068EA79 push 0x00
    Push(c, 0x0u);  // 0068EA7B push 0x00
    Push(c, 0x0u);  // 0068EA7D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0068EA85);  // 0068EA7F call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 0068EA85 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8A8u);  // 0068EA8A mov ecx, [eax+0x8A8]
    c.esp = c.esp + 0x18u;  // 0068EA90 add esp, 0x18
    if (c.ecx == 0) {  // 0068EA95 jnz 0x0068EAB1
        c.eax = R32(c.eax + 0x4u);  // 0068EA97 mov eax, [eax+0x04]
        c.ecx = 0xAA564E06u;  // 0068EA9A mov ecx, 0xAA564E06
        Push(c, c.ecx);  // 0068EA9F push ecx
        Push(c, c.ecx);  // 0068EAA0 push ecx
        c.ecx = c.esp;  // 0068EAA1 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 0068EAA3 mov [esp+0x18], esp
        W32(c.ecx, c.eax);  // 0068EAA7 mov [ecx], eax
        CallAt(c, 0x0011E570, 0x0068EAAE);  // 0068EAA9 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0068EAAE add esp, 0x08
    }
    Push(c, 0x3F400000u);  // 0068EAB1 push 0x3F400000
    CallAt(c, 0x0011E4F0, 0x0068EABB);  // 0068EAB6 call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0068EABB mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x500u);  // 0068EAC0 mov ecx, [eax+0x500]
    c.esp = c.esp + 0x4u;  // 0068EAC6 add esp, 0x04
    c.esi = 0u;  // 0068EAC9 xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_0068EB12;  // 0068EACD jle 0x0068EB12
loc_0068EAD0:
    c.edi = c.eax + 0x4F8u;  // 0068EAD0 lea edi, [eax+0x4F8]
    if (c.esi < R32(c.edi + 0x8u)) {  // 0068EAD9 jnb 0x0068EAE2
        c.ecx = R32(c.edi);  // 0068EADB mov ecx, [edi]
        c.eax = c.ecx + c.esi * 4;  // 0068EADD lea eax, [ecx+esi*4]
        goto loc_0068EAF6;  // 0068EAE0 jmp 0x0068EAF6
    }
    c.eax = c.esi + 0x1u;  // 0068EAE2 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 0068EAE5 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0068EAE8 push edx
    Push(c, c.eax);  // 0068EAE9 push eax
    c.ecx = c.edi;  // 0068EAEA mov ecx, edi
    CallAt(c, 0x00015A90, 0x0068EAF1);  // 0068EAEC call 0x00015A90
    c.eax = R32(c.edi);  // 0068EAF1 mov eax, [edi]
    c.eax = c.eax + c.esi * 4;  // 0068EAF3 lea eax, [eax+esi*4]
loc_0068EAF6:
    c.ecx = R32(c.eax);  // 0068EAF6 mov ecx, [eax]
    Push(c, c.ecx);  // 0068EAF8 push ecx
    CallAt(c, R32(0x922540u), 0x0068EAFF);  // 0068EAF9 call [0x00922540]
    c.eax = R32(0x921F4Cu);  // 0068EAFF mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x500u);  // 0068EB04 mov ecx, [eax+0x500]
    c.esp = c.esp + 0x4u;  // 0068EB0A add esp, 0x04
    c.esi = c.esi + 1u;  // 0068EB0D inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_0068EAD0;  // 0068EB10 jl 0x0068EAD0
loc_0068EB12:
    c.ecx = R32(c.esp + 0x50u);  // 0068EB12 mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 0068EB16 pop edi
    c.esi = Pop(c);  // 0068EB17 pop esi
    c.ebp = Pop(c);  // 0068EB18 pop ebp
    W32(c.fs_base, c.ecx);  // 0068EB19 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0068EB20 pop ebx
    c.esp = c.esp + 0x4Cu;  // 0068EB21 add esp, 0x4C
    return Ret(c);  // 0068EB24 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006700F0) { decomp::BroLvl_troina_EndOn_WaitTill_event3_mg42_target(ctx); }
DECOMP_FUNC(006757C8) { decomp::BroLvl_troina_DynArray_Resize_IsAlive(ctx); }
DECOMP_FUNC(00678310) { decomp::BroLvl_troina_BonusAxisGrenade(ctx); }
DECOMP_FUNC(0068E918) { decomp::BroLvl_troina_DynArray_Resize_GetOrigin(ctx); }
