// script / PIANLUPO mission section, agent 2 round 40: pianlupo level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_pianlupo_GetCvarInt_Wait_hummer (0060A1B0): calls the script interface's GScr_GetCvarInt ("hummer"), Scr_Wait, the script interface's GScr_GetCvarInt ("hummer"), the script interface's GScr_GetVehicleNode ("targetname", "ev8_df_end1"), the script interface's GScr_GetVehicleNode ("targetname", "ev8_dogfighters_start"), the script interface's GScr_SpawnVehicle ("Stuka", "Stuka", "stuka_flying"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's GScr_Vehicle_SetWaitNode, Scr_WaitTill, the script interface's GScr_GetVehicleNode ("targetname", "ev8_dogfighters_loop"), the script interface's GScr_GetVehicleNode ("targetname", "ev8_df_end1"), the script interface's Vehicle_AttachPath; sets to 1 the byte +0x60 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_GetCvarInt_Wait_hummer(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0060A1B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0060A1B6 push 0xFFFFFFFF
    Push(c, 0x35376Cu);  // 0060A1B8 push 0x35376C
    Push(c, c.eax);  // 0060A1BD push eax
    W32(c.fs_base, c.esp);  // 0060A1BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 0060A1C5 sub esp, 0x3C
    Push(c, c.ebx);  // 0060A1C8 push ebx
    Push(c, c.esi);  // 0060A1C9 push esi
    Push(c, c.edi);  // 0060A1CA push edi
    Push(c, 0x80E5C8u);  // 0060A1CB push 0x80E5C8
    CallAt(c, R32(0x9222DCu), 0x0060A1D6);  // 0060A1D0 call [0x009222DC]
    c.esp = c.esp + 0x4u;  // 0060A1D6 add esp, 0x04
    if (c.eax == 0x1u) goto loc_0060A1FD;  // 0060A1DC jz 0x0060A1FD
    c.edi = c.edi;  // 0060A1DE mov edi, edi
loc_0060A1E0:
    Push(c, 0x3F800000u);  // 0060A1E0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0060A1EA);  // 0060A1E5 call 0x0011E4F0
    Push(c, 0x80E5C8u);  // 0060A1EA push 0x80E5C8
    CallAt(c, R32(0x9222DCu), 0x0060A1F5);  // 0060A1EF call [0x009222DC]
    c.esp = c.esp + 0x8u;  // 0060A1F5 add esp, 0x08
    if (c.eax != 0x1u) goto loc_0060A1E0;  // 0060A1FB jnz 0x0060A1E0
loc_0060A1FD:
    Push(c, 0x82DDA8u);  // 0060A1FD push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0060A202 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060A20B);  // 0060A206 call 0x0011EB50
    Push(c, 0x80E5BCu);  // 0060A20B push 0x80E5BC
    c.ecx = c.esp + 0x10u;  // 0060A210 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, 0x0u);  // 0060A214 mov dword ptr [esp+0x54], 0x00
    CallAt(c, 0x0011EB50, 0x0060A221);  // 0060A21C call 0x0011EB50
    Push(c, 0x0u);  // 0060A221 push 0x00
    Push(c, 0x0u);  // 0060A223 push 0x00
    c.eax = c.esp + 0x18u;  // 0060A225 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0060A229 push eax
    c.ecx = c.esp + 0x18u;  // 0060A22A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0060A22E push ecx
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 0060A22F mov byte ptr [esp+0x60], 0x01
    CallAt(c, R32(0x9221D0u), 0x0060A23A);  // 0060A234 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0060A23A add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0060A23D lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.eax);  // 0060A241 mov [esp+0x24], eax
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 0060A245 mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D640, 0x0060A24F);  // 0060A24A call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 0060A24F or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 0060A252 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.edi);  // 0060A256 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0060A25F);  // 0060A25A call 0x0011D640
    Push(c, 0x82DDA8u);  // 0060A25F push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0060A264 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0060A26D);  // 0060A268 call 0x0011EB50
    c.ebx = 0x2u;  // 0060A26D mov ebx, 0x02
    Push(c, 0x80E5A4u);  // 0060A272 push 0x80E5A4
    c.ecx = c.esp + 0x14u;  // 0060A277 lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, c.ebx);  // 0060A27B mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x0060A284);  // 0060A27F call 0x0011EB50
    Push(c, 0x0u);  // 0060A284 push 0x00
    Push(c, 0x0u);  // 0060A286 push 0x00
    c.edx = c.esp + 0x14u;  // 0060A288 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0060A28C push edx
    c.eax = c.esp + 0x1Cu;  // 0060A28D lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0060A291 push eax
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 0060A292 mov byte ptr [esp+0x60], 0x03
    CallAt(c, R32(0x9221D0u), 0x0060A29D);  // 0060A297 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0060A29D add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0060A2A0 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.eax);  // 0060A2A4 mov [esp+0x20], eax
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 0060A2A8 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x0060A2B1);  // 0060A2AC call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0060A2B1 lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, c.edi);  // 0060A2B5 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0060A2BE);  // 0060A2B9 call 0x0011D640
    Push(c, 0x7F60D0u);  // 0060A2BE push 0x7F60D0
    c.ecx = c.esp + 0x18u;  // 0060A2C3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0060A2CC);  // 0060A2C7 call 0x0011EB50
    Push(c, 0x7F60D0u);  // 0060A2CC push 0x7F60D0
    c.ecx = c.esp + 0x10u;  // 0060A2D1 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, 0x4u);  // 0060A2D5 mov dword ptr [esp+0x54], 0x04
    CallAt(c, 0x0011EB50, 0x0060A2E2);  // 0060A2DD call 0x0011EB50
    SetLow8(c.ebx, 0x5u);  // 0060A2E2 mov bl, 0x05
    Push(c, 0x7F8DB8u);  // 0060A2E4 push 0x7F8DB8
    c.ecx = c.esp + 0x14u;  // 0060A2E9 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0060A2ED mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011EB50, 0x0060A2F6);  // 0060A2F1 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0060A2F6 xorps xmm0, xmm0
    c.ecx = R32(0x921F04u);  // 0060A2F9 mov ecx, [0x00921F04]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0060A2FF movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0060A305 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0060A30B movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0060A311 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0060A317 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0060A31D movss [esp+0x44], xmm0
    c.eax = R32(c.ecx + 0x844u);  // 0060A323 mov eax, [ecx+0x844]
    Push(c, c.eax);  // 0060A329 push eax
    c.edx = c.esp + 0x34u;  // 0060A32A lea edx, [esp+0x34]
    W8(c.esp + 0x54u, uint8_t(0x6u));  // 0060A32E mov byte ptr [esp+0x54], 0x06
    Push(c, c.edx);  // 0060A333 push edx
    c.eax = c.esp + 0x44u;  // 0060A334 lea eax, [esp+0x44]
    Push(c, c.eax);  // 0060A338 push eax
    c.ecx = c.esp + 0x20u;  // 0060A339 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0060A33D push ecx
    c.edx = c.esp + 0x1Cu;  // 0060A33E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0060A342 push edx
    c.eax = c.esp + 0x24u;  // 0060A343 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0060A347 push eax
    CallAt(c, R32(0x9222FCu), 0x0060A34E);  // 0060A348 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 0060A34E add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0060A351 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0060A355 mov esi, eax
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 0060A357 mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x0060A360);  // 0060A35B call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0060A360 lea ecx, [esp+0x0C]
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 0060A364 mov byte ptr [esp+0x50], 0x04
    CallAt(c, 0x0011D640, 0x0060A36E);  // 0060A369 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0060A36E lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.edi);  // 0060A372 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0060A37B);  // 0060A376 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0060A37B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0060A37F push ecx
    Push(c, c.esi);  // 0060A380 push esi
    CallAt(c, R32(0x92287Cu), 0x0060A387);  // 0060A381 call [0x0092287C]
    Push(c, c.esi);  // 0060A387 push esi
    CallAt(c, R32(0x922880u), 0x0060A38E);  // 0060A388 call [0x00922880]
    c.edx = c.esp + 0x30u;  // 0060A38E lea edx, [esp+0x30]
    Push(c, c.edx);  // 0060A392 push edx
    Push(c, c.esi);  // 0060A393 push esi
    CallAt(c, R32(0x922888u), 0x0060A39A);  // 0060A394 call [0x00922888]
    c.esp = c.esp + 0x14u;  // 0060A39A add esp, 0x14
    c.eax = 0x1EAC1477u;  // 0060A39D mov eax, 0x1EAC1477
    Push(c, c.eax);  // 0060A3A2 push eax
    Push(c, c.ecx);  // 0060A3A3 push ecx
    c.eax = c.esp;  // 0060A3A4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0060A3A6 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0060A3AA mov [eax], esi
    CallAt(c, 0x0011E570, 0x0060A3B1);  // 0060A3AC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0060A3B1 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0060A3B4 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0060A3B9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0060A3C2);  // 0060A3BD call 0x0011EB50
    c.ebx = 0x7u;  // 0060A3C2 mov ebx, 0x07
    Push(c, 0x80E58Cu);  // 0060A3C7 push 0x80E58C
    c.ecx = c.esp + 0x18u;  // 0060A3CC lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, c.ebx);  // 0060A3D0 mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x0060A3D9);  // 0060A3D4 call 0x0011EB50
    Push(c, 0x0u);  // 0060A3D9 push 0x00
    Push(c, 0x0u);  // 0060A3DB push 0x00
    c.eax = c.esp + 0x18u;  // 0060A3DD lea eax, [esp+0x18]
    Push(c, c.eax);  // 0060A3E1 push eax
    c.ecx = c.esp + 0x20u;  // 0060A3E2 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0060A3E6 push ecx
    W8(c.esp + 0x60u, uint8_t(0x8u));  // 0060A3E7 mov byte ptr [esp+0x60], 0x08
    CallAt(c, R32(0x9221D0u), 0x0060A3F2);  // 0060A3EC call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0060A3F2 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0060A3F5 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.eax);  // 0060A3F9 mov [esp+0x28], eax
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 0060A3FD mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x0060A406);  // 0060A401 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0060A406 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.edi);  // 0060A40A mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0060A413);  // 0060A40E call 0x0011D640
    Push(c, 0x82DDA8u);  // 0060A413 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0060A418 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0060A421);  // 0060A41C call 0x0011EB50
    c.ebx = 0x9u;  // 0060A421 mov ebx, 0x09
    Push(c, 0x80E5BCu);  // 0060A426 push 0x80E5BC
    c.ecx = c.esp + 0x1Cu;  // 0060A42B lea ecx, [esp+0x1C]
    W32(c.esp + 0x54u, c.ebx);  // 0060A42F mov [esp+0x54], ebx
    CallAt(c, 0x0011EB50, 0x0060A438);  // 0060A433 call 0x0011EB50
    Push(c, 0x0u);  // 0060A438 push 0x00
    Push(c, 0x0u);  // 0060A43A push 0x00
    c.edx = c.esp + 0x24u;  // 0060A43C lea edx, [esp+0x24]
    Push(c, c.edx);  // 0060A440 push edx
    c.eax = c.esp + 0x24u;  // 0060A441 lea eax, [esp+0x24]
    W8(c.esp + 0x5Cu, uint8_t(0xAu));  // 0060A445 mov byte ptr [esp+0x5C], 0x0A
    Push(c, c.eax);  // 0060A44A push eax
    CallAt(c, R32(0x9221D0u), 0x0060A451);  // 0060A44B call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0060A451 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0060A454 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.eax);  // 0060A458 mov [esp+0x2C], eax
    W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 0060A45C mov byte ptr [esp+0x50], bl
    CallAt(c, 0x0011D640, 0x0060A465);  // 0060A460 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0060A465 lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, c.edi);  // 0060A469 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0060A472);  // 0060A46D call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 0060A472 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0060A476 push ecx
    c.edx = c.esp + 0x30u;  // 0060A477 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0060A47B push edx
    Push(c, c.esi);  // 0060A47C push esi
    CallAt(c, R32(0x922884u), 0x0060A483);  // 0060A47D call [0x00922884]
    c.ecx = R32(c.esp + 0x54u);  // 0060A483 mov ecx, [esp+0x54]
    c.esp = c.esp + 0xCu;  // 0060A487 add esp, 0x0C
    c.edi = Pop(c);  // 0060A48A pop edi
    c.esi = Pop(c);  // 0060A48B pop esi
    W32(c.fs_base, c.ecx);  // 0060A48C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0060A493 pop ebx
    c.esp = c.esp + 0x48u;  // 0060A494 add esp, 0x48
    return Ret(c);  // 0060A497 ret
}

// BroLvl_pianlupo_ObjectiveCurrent_GetOrigin_ev5a_waypoint_skipto (00611800): calls the script interface's GScr_ObjectiveCurrent, the script interface's ScrEnt_GetOrigin, the script interface's Objective_SetOrigin, ScrField_radius_IsDefined, ScrField_radius (2 times), ScrCall_ScrEnt_GetTargetname (2 times), ScrCall_ScrEnt_GetTargetname ("ev5a_waypoint_skipto"), ScrCall_ScrEnt_GetTargetname, ScrCall_ScrEnt_GetTargetname ("ev5a_waypoint"), the script interface's ScrEnt_GetOrigin ("ev5a_waypoint_skipto_b"), the script interface's ScrEnt_GetOrigin, the script interface's Scr_DistanceSquared, Scr_Wait, ScrCall_ScrEnt_GetTarget (2 times), the script interface's GScr_GetEntArray; in an SEH frame, its script strings released
void BroLvl_pianlupo_ObjectiveCurrent_GetOrigin_ev5a_waypoint_skipto(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 00611800 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00611806 push 0xFFFFFFFF
    Push(c, 0x353F92u);  // 00611808 push 0x353F92
    Push(c, c.eax);  // 0061180D push eax
    W32(c.fs_base, c.esp);  // 0061180E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x70u;  // 00611815 sub esp, 0x70
    Push(c, c.ebx);  // 00611818 push ebx
    Push(c, c.ebp);  // 00611819 push ebp
    Push(c, c.esi);  // 0061181A push esi
    Push(c, c.edi);  // 0061181B push edi
    Push(c, 0x1u);  // 0061181C push 0x01
    CallAt(c, R32(0x9222D0u), 0x00611824);  // 0061181E call [0x009222D0]
    c.esi = R32(c.esp + 0x98u);  // 00611824 mov esi, [esp+0x98]
    Push(c, c.esi);  // 0061182B push esi
    CallAt(c, R32(0x922214u), 0x00611832);  // 0061182C call [0x00922214]
    c.esp = c.esp + 0x8u;  // 00611832 add esp, 0x08
    if (c.eax == 0) goto loc_00611B50;  // 00611837 jz 0x00611B50
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0061183D or ebp, 0xFFFFFFFF
loc_00611840:
    c.eax = c.esp + 0x5Cu;  // 00611840 lea eax, [esp+0x5C]
    Push(c, c.esi);  // 00611844 push esi
    Push(c, c.eax);  // 00611845 push eax
    CallAt(c, R32(0x922B20u), 0x0061184C);  // 00611846 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0061184C mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 0061184E mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 00611852 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 00611855 mov [esp+0x44], edx
    c.edx = R32(c.esp + 0xA0u);  // 00611859 mov edx, [esp+0xA0]
    c.eax = R32(c.eax + 0x8u);  // 00611860 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 00611863 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00611867 push ecx
    Push(c, c.edx);  // 00611868 push edx
    W32(c.esp + 0x50u, c.eax);  // 00611869 mov [esp+0x50], eax
    CallAt(c, R32(0x9222CCu), 0x00611873);  // 0061186D call [0x009222CC]
    c.esp = c.esp + 0xCu;  // 00611873 add esp, 0x0C
    c.eax = c.esp;  // 00611876 mov eax, esp
    W32(c.eax, c.esi);  // 00611878 mov [eax], esi
    c.eax = c.esp + 0x17u;  // 0061187A lea eax, [esp+0x17]
    W32(c.esp + 0x30u, c.esp);  // 0061187E mov [esp+0x30], esp
    Push(c, c.eax);  // 00611882 push eax
    CallAt(c, 0x00192D30, 0x00611888);  // 00611883 call 0x00192D30
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00611888 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0061188A add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 0061188F jz 0x00611951
        Push(c, c.ecx);  // 00611895 push ecx
        c.eax = c.esp;  // 00611896 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 00611898 mov [esp+0x30], esp
        W32(c.eax, c.esi);  // 0061189C mov [eax], esi
        CallAt(c, 0x00192CF0, 0x006118A3);  // 0061189E call 0x00192CF0
        c.edi = c.eax;  // 006118A3 mov edi, eax
        c.eax = c.esp;  // 006118A5 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 006118A7 mov [esp+0x30], esp
        W32(c.eax, c.esi);  // 006118AB mov [eax], esi
        CallAt(c, 0x00192CF0, 0x006118B2);  // 006118AD call 0x00192CF0
        c.edi = R32(c.edi);  // 006118B2 mov edi, [edi]
        c.eax = R32(c.eax);  // 006118B4 mov eax, [eax]
        c.ecx = R32(0x922EC0u);  // 006118B6 mov ecx, [0x00922EC0]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.edi));  // 006118BC imul eax, edi
        c.esp = c.esp + 0x4u;  // 006118BF add esp, 0x04
        ua = c.eax; ub = c.ecx;
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 006118C4 cvtsi2ss xmm0, eax
        if (ua == ub) {  // 006118C8 jnz 0x006118D2
            LoadSS(c, 0, R32(0x922EACu));  // 006118CA movss xmm0, dword ptr [0x00922EAC]
        }
        c.ecx = c.esp + 0x18u;  // 006118D2 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 006118D6 push ecx
        c.ecx = c.esp + 0x98u;  // 006118D7 lea ecx, [esp+0x98]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006118DE movss [esp+0x18], xmm0
        CallAt(c, 0x00119EF0, 0x006118E9);  // 006118E4 call 0x00119EF0
        ua = R32(c.eax); ub = 0x0u;
        c.ecx = c.esp + 0x18u;  // 006118EC lea ecx, [esp+0x18]
        SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006118F0 setnz bl
        CallAt(c, 0x0011D640, 0x006118F8);  // 006118F3 call 0x0011D640
        if ((c.ebx & 0xFF) == 0) goto loc_00611A23;  // 006118FA jz 0x00611A23
        c.edx = c.esp + 0x1Cu;  // 00611900 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 00611904 push edx
        c.ecx = c.esp + 0x98u;  // 00611905 lea ecx, [esp+0x98]
        CallAt(c, 0x00119EF0, 0x00611911);  // 0061190C call 0x00119EF0
        Push(c, 0x80EFC0u);  // 00611911 push 0x80EFC0
        Push(c, c.eax);  // 00611916 push eax
        W32(c.esp + 0x90u, 0x0u);  // 00611917 mov dword ptr [esp+0x90], 0x00
        CallAt(c, 0x0011D7C0, 0x00611927);  // 00611922 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 00611927 add esp, 0x08
        c.ecx = c.esp + 0x1Cu;  // 0061192A lea ecx, [esp+0x1C]
        SetLow8(c.ebx, (c.eax & 0xFF));  // 0061192E mov bl, al
        W32(c.esp + 0x88u, c.ebp);  // 00611930 mov [esp+0x88], ebp
        CallAt(c, 0x0011D640, 0x0061193C);  // 00611937 call 0x0011D640
        if ((c.ebx & 0xFF) == 0) goto loc_00611A23;  // 0061193E jz 0x00611A23
        LoadSS(c, 0, R32(0x83F29Cu));  // 00611944 movss xmm0, dword ptr [0x0083F29C]
        goto loc_00611A1D;  // 0061194C jmp 0x00611A1D
    }
    LoadSS(c, 0, R32(0x83EB40u));  // 00611951 movss xmm0, dword ptr [0x0083EB40]
    c.eax = c.esp + 0x20u;  // 00611959 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0061195D push eax
    c.ecx = c.esp + 0x98u;  // 0061195E lea ecx, [esp+0x98]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00611965 movss [esp+0x18], xmm0
    CallAt(c, 0x00119EF0, 0x00611970);  // 0061196B call 0x00119EF0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x20u;  // 00611973 lea ecx, [esp+0x20]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00611977 setnz bl
    CallAt(c, 0x0011D640, 0x0061197F);  // 0061197A call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00611A23;  // 00611981 jz 0x00611A23
    c.ecx = c.esp + 0x24u;  // 00611987 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0061198B push ecx
    c.ecx = c.esp + 0x98u;  // 0061198C lea ecx, [esp+0x98]
    CallAt(c, 0x00119EF0, 0x00611998);  // 00611993 call 0x00119EF0
    Push(c, 0x80EFB0u);  // 00611998 push 0x80EFB0
    Push(c, c.eax);  // 0061199D push eax
    W32(c.esp + 0x90u, 0x1u);  // 0061199E mov dword ptr [esp+0x90], 0x01
    CallAt(c, 0x0011D7C0, 0x006119AE);  // 006119A9 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006119AE add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 006119B1 lea ecx, [esp+0x24]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006119B5 mov bl, al
    W32(c.esp + 0x88u, c.ebp);  // 006119B7 mov [esp+0x88], ebp
    CallAt(c, 0x0011D640, 0x006119C3);  // 006119BE call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006119C5 jz 0x006119D5
        LoadSS(c, 0, R32(0x83F29Cu));  // 006119C7 movss xmm0, dword ptr [0x0083F29C]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006119CF movss [esp+0x14], xmm0
    }
    c.edx = c.esp + 0x28u;  // 006119D5 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006119D9 push edx
    c.ecx = c.esp + 0x98u;  // 006119DA lea ecx, [esp+0x98]
    CallAt(c, 0x00119EF0, 0x006119E6);  // 006119E1 call 0x00119EF0
    Push(c, 0x80EF98u);  // 006119E6 push 0x80EF98
    Push(c, c.eax);  // 006119EB push eax
    W32(c.esp + 0x90u, 0x2u);  // 006119EC mov dword ptr [esp+0x90], 0x02
    CallAt(c, 0x0011D7C0, 0x006119FC);  // 006119F7 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006119FC add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 006119FF lea ecx, [esp+0x28]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00611A03 mov bl, al
    W32(c.esp + 0x88u, c.ebp);  // 00611A05 mov [esp+0x88], ebp
    CallAt(c, 0x0011D640, 0x00611A11);  // 00611A0C call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00611A23;  // 00611A13 jz 0x00611A23
    LoadSS(c, 0, R32(0x80EF94u));  // 00611A15 movss xmm0, dword ptr [0x0080EF94]
loc_00611A1D:
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00611A1D movss [esp+0x14], xmm0
loc_00611A23:
    c.eax = R32(c.esp + 0x14u);  // 00611A23 mov eax, [esp+0x14]
    W32(c.esp + 0x2Cu, c.eax);  // 00611A27 mov [esp+0x2C], eax
    goto loc_00611A30;  // 00611A2B jmp 0x00611A30
loc_00611A30:
    c.ecx = R32(0x921F18u);  // 00611A30 mov ecx, [0x00921F18]
    Push(c, c.ecx);  // 00611A36 push ecx
    c.edx = c.esp + 0x6Cu;  // 00611A37 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 00611A3B push edx
    CallAt(c, R32(0x922B20u), 0x00611A42);  // 00611A3C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00611A42 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 00611A44 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00611A48 mov edx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 00611A4B mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 00611A4F mov eax, [eax+0x08]
    c.ecx = c.esp + 0x7Cu;  // 00611A52 lea ecx, [esp+0x7C]
    Push(c, c.esi);  // 00611A56 push esi
    Push(c, c.ecx);  // 00611A57 push ecx
    W32(c.esp + 0x5Cu, c.eax);  // 00611A58 mov [esp+0x5C], eax
    CallAt(c, R32(0x922B20u), 0x00611A62);  // 00611A5C call [0x00922B20]
    c.edx = R32(c.eax);  // 00611A62 mov edx, [eax]
    W32(c.esp + 0x60u, c.edx);  // 00611A64 mov [esp+0x60], edx
    c.ecx = R32(c.eax + 0x4u);  // 00611A68 mov ecx, [eax+0x04]
    W32(c.esp + 0x64u, c.ecx);  // 00611A6B mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x8u);  // 00611A6F mov edx, [eax+0x08]
    c.eax = c.esp + 0x54u;  // 00611A72 lea eax, [esp+0x54]
    Push(c, c.eax);  // 00611A76 push eax
    c.ecx = c.esp + 0x64u;  // 00611A77 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 00611A7B push ecx
    W32(c.esp + 0x70u, c.edx);  // 00611A7C mov [esp+0x70], edx
    CallAt(c, R32(0x92226Cu), 0x00611A86);  // 00611A80 call [0x0092226C]
    x87_push(c, double(F(c.esp + 0x44u)));  // 00611A86 fld [esp+0x44]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00611A8A fxch st1
    c.esp = c.esp + 0x18u;  // 00611A8C add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00611A8F fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00611A91 fstp st0
    if (da > db) {  // 00611A93 jbe 0x00611A9C
        c.eax = 0x1u;  // 00611A95 mov eax, 0x01
        goto loc_00611A9E;  // 00611A9A jmp 0x00611A9E
    }
    c.eax = 0u;  // 00611A9C xor eax, eax
loc_00611A9E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00611A9E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00611AA9 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00611AAD jnp 0x00611AC1
        Push(c, 0x3F000000u);  // 00611AAF push 0x3F000000
        CallAt(c, 0x0011E4F0, 0x00611AB9);  // 00611AB4 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00611AB9 add esp, 0x04
        goto loc_00611A30;  // 00611ABC jmp 0x00611A30
    }
    c.edx = c.esp + 0x30u;  // 00611AC1 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00611AC5 push edx
    c.ecx = c.esp + 0x98u;  // 00611AC6 lea ecx, [esp+0x98]
    CallAt(c, 0x00119E50, 0x00611AD2);  // 00611ACD call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x30u;  // 00611AD5 lea ecx, [esp+0x30]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00611AD9 setnz bl
    CallAt(c, 0x0011D640, 0x00611AE1);  // 00611ADC call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00611AE3 jz 0x00611B31
        c.eax = c.esp + 0x34u;  // 00611AE5 lea eax, [esp+0x34]
        Push(c, c.eax);  // 00611AE9 push eax
        c.ecx = c.esp + 0x98u;  // 00611AEA lea ecx, [esp+0x98]
        CallAt(c, 0x00119E50, 0x00611AF6);  // 00611AF1 call 0x00119E50
        Push(c, 0x0u);  // 00611AF6 push 0x00
        Push(c, 0x0u);  // 00611AF8 push 0x00
        Push(c, 0x0u);  // 00611AFA push 0x00
        Push(c, 0xD786B4Cu);  // 00611AFC push 0xD786B4C
        Push(c, c.eax);  // 00611B01 push eax
        W32(c.esp + 0x9Cu, 0x3u);  // 00611B02 mov dword ptr [esp+0x9C], 0x03
        CallAt(c, R32(0x9221C4u), 0x00611B13);  // 00611B0D call [0x009221C4]
        c.esi = c.eax;  // 00611B13 mov esi, eax
        c.esp = c.esp + 0x14u;  // 00611B15 add esp, 0x14
        c.ecx = c.esp + 0x34u;  // 00611B18 lea ecx, [esp+0x34]
        W32(c.esp + 0x94u, c.esi);  // 00611B1C mov [esp+0x94], esi
        W32(c.esp + 0x88u, c.ebp);  // 00611B23 mov [esp+0x88], ebp
        CallAt(c, 0x0011D640, 0x00611B2F);  // 00611B2A call 0x0011D640
        goto loc_00611B3E;  // 00611B2F jmp 0x00611B3E
    }
    c.esi = R32(0x922E84u);  // 00611B31 mov esi, [0x00922E84]
    W32(c.esp + 0x94u, c.esi);  // 00611B37 mov [esp+0x94], esi
loc_00611B3E:
    Push(c, c.esi);  // 00611B3E push esi
    CallAt(c, R32(0x922214u), 0x00611B45);  // 00611B3F call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00611B45 add esp, 0x04
    if (c.eax != 0) goto loc_00611840;  // 00611B4A jnz 0x00611840
loc_00611B50:
    c.ecx = R32(c.esp + 0x80u);  // 00611B50 mov ecx, [esp+0x80]
    c.edi = Pop(c);  // 00611B57 pop edi
    c.esi = Pop(c);  // 00611B58 pop esi
    c.ebp = Pop(c);  // 00611B59 pop ebp
    W32(c.fs_base, c.ecx);  // 00611B5A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00611B61 pop ebx
    c.esp = c.esp + 0x7Cu;  // 00611B62 add esp, 0x7C
    return Ret(c);  // 00611B65 ret
}

// BroLvl_pianlupo_GetOrigin_Objective_SetOrigin_ev5a_waypoint_skipto (00611A2D): calls the script interface's ScrEnt_GetOrigin, the script interface's Objective_SetOrigin, ScrField_radius_IsDefined, ScrField_radius (2 times), ScrCall_ScrEnt_GetTargetname (2 times), a tail jump to 0x611A1D ("ev5a_waypoint_skipto"), ScrCall_ScrEnt_GetTargetname (2 times), ScrCall_ScrEnt_GetTargetname ("ev5a_waypoint"), the script interface's ScrEnt_GetOrigin ("ev5a_waypoint_skipto_b"), the script interface's ScrEnt_GetOrigin, the script interface's Scr_DistanceSquared, Scr_Wait, ScrCall_ScrEnt_GetTarget (2 times), the script interface's GScr_GetEntArray; in an SEH frame, its script strings released
void BroLvl_pianlupo_GetOrigin_Objective_SetOrigin_ev5a_waypoint_skipto(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    goto loc_00611A2D;
loc_00611840:
    c.eax = c.esp + 0x5Cu;  // 00611840 lea eax, [esp+0x5C]
    Push(c, c.esi);  // 00611844 push esi
    Push(c, c.eax);  // 00611845 push eax
    CallAt(c, R32(0x922B20u), 0x0061184C);  // 00611846 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0061184C mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 0061184E mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 00611852 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 00611855 mov [esp+0x44], edx
    c.edx = R32(c.esp + 0xA0u);  // 00611859 mov edx, [esp+0xA0]
    c.eax = R32(c.eax + 0x8u);  // 00611860 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 00611863 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00611867 push ecx
    Push(c, c.edx);  // 00611868 push edx
    W32(c.esp + 0x50u, c.eax);  // 00611869 mov [esp+0x50], eax
    CallAt(c, R32(0x9222CCu), 0x00611873);  // 0061186D call [0x009222CC]
    c.esp = c.esp + 0xCu;  // 00611873 add esp, 0x0C
    c.eax = c.esp;  // 00611876 mov eax, esp
    W32(c.eax, c.esi);  // 00611878 mov [eax], esi
    c.eax = c.esp + 0x17u;  // 0061187A lea eax, [esp+0x17]
    W32(c.esp + 0x30u, c.esp);  // 0061187E mov [esp+0x30], esp
    Push(c, c.eax);  // 00611882 push eax
    CallAt(c, 0x00192D30, 0x00611888);  // 00611883 call 0x00192D30
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00611888 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0061188A add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 0061188F jz 0x00611951
        Push(c, c.ecx);  // 00611895 push ecx
        c.eax = c.esp;  // 00611896 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 00611898 mov [esp+0x30], esp
        W32(c.eax, c.esi);  // 0061189C mov [eax], esi
        CallAt(c, 0x00192CF0, 0x006118A3);  // 0061189E call 0x00192CF0
        c.edi = c.eax;  // 006118A3 mov edi, eax
        c.eax = c.esp;  // 006118A5 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 006118A7 mov [esp+0x30], esp
        W32(c.eax, c.esi);  // 006118AB mov [eax], esi
        CallAt(c, 0x00192CF0, 0x006118B2);  // 006118AD call 0x00192CF0
        c.edi = R32(c.edi);  // 006118B2 mov edi, [edi]
        c.eax = R32(c.eax);  // 006118B4 mov eax, [eax]
        c.ecx = R32(0x922EC0u);  // 006118B6 mov ecx, [0x00922EC0]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.edi));  // 006118BC imul eax, edi
        c.esp = c.esp + 0x4u;  // 006118BF add esp, 0x04
        ua = c.eax; ub = c.ecx;
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 006118C4 cvtsi2ss xmm0, eax
        if (ua == ub) {  // 006118C8 jnz 0x006118D2
            LoadSS(c, 0, R32(0x922EACu));  // 006118CA movss xmm0, dword ptr [0x00922EAC]
        }
        c.ecx = c.esp + 0x18u;  // 006118D2 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 006118D6 push ecx
        c.ecx = c.esp + 0x98u;  // 006118D7 lea ecx, [esp+0x98]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006118DE movss [esp+0x18], xmm0
        CallAt(c, 0x00119EF0, 0x006118E9);  // 006118E4 call 0x00119EF0
        ua = R32(c.eax); ub = 0x0u;
        c.ecx = c.esp + 0x18u;  // 006118EC lea ecx, [esp+0x18]
        SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006118F0 setnz bl
        CallAt(c, 0x0011D640, 0x006118F8);  // 006118F3 call 0x0011D640
        if ((c.ebx & 0xFF) == 0) goto loc_00611A23;  // 006118FA jz 0x00611A23
        c.edx = c.esp + 0x1Cu;  // 00611900 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 00611904 push edx
        c.ecx = c.esp + 0x98u;  // 00611905 lea ecx, [esp+0x98]
        CallAt(c, 0x00119EF0, 0x00611911);  // 0061190C call 0x00119EF0
        Push(c, 0x80EFC0u);  // 00611911 push 0x80EFC0
        Push(c, c.eax);  // 00611916 push eax
        W32(c.esp + 0x90u, 0x0u);  // 00611917 mov dword ptr [esp+0x90], 0x00
        CallAt(c, 0x0011D7C0, 0x00611927);  // 00611922 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 00611927 add esp, 0x08
        c.ecx = c.esp + 0x1Cu;  // 0061192A lea ecx, [esp+0x1C]
        SetLow8(c.ebx, (c.eax & 0xFF));  // 0061192E mov bl, al
        W32(c.esp + 0x88u, c.ebp);  // 00611930 mov [esp+0x88], ebp
        CallAt(c, 0x0011D640, 0x0061193C);  // 00611937 call 0x0011D640
        if ((c.ebx & 0xFF) == 0) goto loc_00611A23;  // 0061193E jz 0x00611A23
        LoadSS(c, 0, R32(0x83F29Cu));  // 00611944 movss xmm0, dword ptr [0x0083F29C]
        goto loc_00611A1D;  // 0061194C jmp 0x00611A1D
    }
    LoadSS(c, 0, R32(0x83EB40u));  // 00611951 movss xmm0, dword ptr [0x0083EB40]
    c.eax = c.esp + 0x20u;  // 00611959 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0061195D push eax
    c.ecx = c.esp + 0x98u;  // 0061195E lea ecx, [esp+0x98]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00611965 movss [esp+0x18], xmm0
    CallAt(c, 0x00119EF0, 0x00611970);  // 0061196B call 0x00119EF0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x20u;  // 00611973 lea ecx, [esp+0x20]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00611977 setnz bl
    CallAt(c, 0x0011D640, 0x0061197F);  // 0061197A call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00611A23;  // 00611981 jz 0x00611A23
    c.ecx = c.esp + 0x24u;  // 00611987 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0061198B push ecx
    c.ecx = c.esp + 0x98u;  // 0061198C lea ecx, [esp+0x98]
    CallAt(c, 0x00119EF0, 0x00611998);  // 00611993 call 0x00119EF0
    Push(c, 0x80EFB0u);  // 00611998 push 0x80EFB0
    Push(c, c.eax);  // 0061199D push eax
    W32(c.esp + 0x90u, 0x1u);  // 0061199E mov dword ptr [esp+0x90], 0x01
    CallAt(c, 0x0011D7C0, 0x006119AE);  // 006119A9 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006119AE add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 006119B1 lea ecx, [esp+0x24]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006119B5 mov bl, al
    W32(c.esp + 0x88u, c.ebp);  // 006119B7 mov [esp+0x88], ebp
    CallAt(c, 0x0011D640, 0x006119C3);  // 006119BE call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006119C5 jz 0x006119D5
        LoadSS(c, 0, R32(0x83F29Cu));  // 006119C7 movss xmm0, dword ptr [0x0083F29C]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006119CF movss [esp+0x14], xmm0
    }
    c.edx = c.esp + 0x28u;  // 006119D5 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006119D9 push edx
    c.ecx = c.esp + 0x98u;  // 006119DA lea ecx, [esp+0x98]
    CallAt(c, 0x00119EF0, 0x006119E6);  // 006119E1 call 0x00119EF0
    Push(c, 0x80EF98u);  // 006119E6 push 0x80EF98
    Push(c, c.eax);  // 006119EB push eax
    W32(c.esp + 0x90u, 0x2u);  // 006119EC mov dword ptr [esp+0x90], 0x02
    CallAt(c, 0x0011D7C0, 0x006119FC);  // 006119F7 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006119FC add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 006119FF lea ecx, [esp+0x28]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00611A03 mov bl, al
    W32(c.esp + 0x88u, c.ebp);  // 00611A05 mov [esp+0x88], ebp
    CallAt(c, 0x0011D640, 0x00611A11);  // 00611A0C call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00611A23;  // 00611A13 jz 0x00611A23
    LoadSS(c, 0, R32(0x80EF94u));  // 00611A15 movss xmm0, dword ptr [0x0080EF94]
loc_00611A1D:
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00611A1D movss [esp+0x14], xmm0
loc_00611A23:
    c.eax = R32(c.esp + 0x14u);  // 00611A23 mov eax, [esp+0x14]
    W32(c.esp + 0x2Cu, c.eax);  // 00611A27 mov [esp+0x2C], eax
    goto loc_00611A30;  // 00611A2B jmp 0x00611A30
loc_00611A2D:
    c.ecx = c.ecx;  // 00611A2D lea ecx, [ecx]
loc_00611A30:
    c.ecx = R32(0x921F18u);  // 00611A30 mov ecx, [0x00921F18]
    Push(c, c.ecx);  // 00611A36 push ecx
    c.edx = c.esp + 0x6Cu;  // 00611A37 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 00611A3B push edx
    CallAt(c, R32(0x922B20u), 0x00611A42);  // 00611A3C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00611A42 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 00611A44 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00611A48 mov edx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 00611A4B mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 00611A4F mov eax, [eax+0x08]
    c.ecx = c.esp + 0x7Cu;  // 00611A52 lea ecx, [esp+0x7C]
    Push(c, c.esi);  // 00611A56 push esi
    Push(c, c.ecx);  // 00611A57 push ecx
    W32(c.esp + 0x5Cu, c.eax);  // 00611A58 mov [esp+0x5C], eax
    CallAt(c, R32(0x922B20u), 0x00611A62);  // 00611A5C call [0x00922B20]
    c.edx = R32(c.eax);  // 00611A62 mov edx, [eax]
    W32(c.esp + 0x60u, c.edx);  // 00611A64 mov [esp+0x60], edx
    c.ecx = R32(c.eax + 0x4u);  // 00611A68 mov ecx, [eax+0x04]
    W32(c.esp + 0x64u, c.ecx);  // 00611A6B mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x8u);  // 00611A6F mov edx, [eax+0x08]
    c.eax = c.esp + 0x54u;  // 00611A72 lea eax, [esp+0x54]
    Push(c, c.eax);  // 00611A76 push eax
    c.ecx = c.esp + 0x64u;  // 00611A77 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 00611A7B push ecx
    W32(c.esp + 0x70u, c.edx);  // 00611A7C mov [esp+0x70], edx
    CallAt(c, R32(0x92226Cu), 0x00611A86);  // 00611A80 call [0x0092226C]
    x87_push(c, double(F(c.esp + 0x44u)));  // 00611A86 fld [esp+0x44]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00611A8A fxch st1
    c.esp = c.esp + 0x18u;  // 00611A8C add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00611A8F fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00611A91 fstp st0
    if (da > db) {  // 00611A93 jbe 0x00611A9C
        c.eax = 0x1u;  // 00611A95 mov eax, 0x01
        goto loc_00611A9E;  // 00611A9A jmp 0x00611A9E
    }
    c.eax = 0u;  // 00611A9C xor eax, eax
loc_00611A9E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00611A9E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00611AA9 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00611AAD jnp 0x00611AC1
        Push(c, 0x3F000000u);  // 00611AAF push 0x3F000000
        CallAt(c, 0x0011E4F0, 0x00611AB9);  // 00611AB4 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00611AB9 add esp, 0x04
        goto loc_00611A30;  // 00611ABC jmp 0x00611A30
    }
    c.edx = c.esp + 0x30u;  // 00611AC1 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00611AC5 push edx
    c.ecx = c.esp + 0x98u;  // 00611AC6 lea ecx, [esp+0x98]
    CallAt(c, 0x00119E50, 0x00611AD2);  // 00611ACD call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x30u;  // 00611AD5 lea ecx, [esp+0x30]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00611AD9 setnz bl
    CallAt(c, 0x0011D640, 0x00611AE1);  // 00611ADC call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00611AE3 jz 0x00611B31
        c.eax = c.esp + 0x34u;  // 00611AE5 lea eax, [esp+0x34]
        Push(c, c.eax);  // 00611AE9 push eax
        c.ecx = c.esp + 0x98u;  // 00611AEA lea ecx, [esp+0x98]
        CallAt(c, 0x00119E50, 0x00611AF6);  // 00611AF1 call 0x00119E50
        Push(c, 0x0u);  // 00611AF6 push 0x00
        Push(c, 0x0u);  // 00611AF8 push 0x00
        Push(c, 0x0u);  // 00611AFA push 0x00
        Push(c, 0xD786B4Cu);  // 00611AFC push 0xD786B4C
        Push(c, c.eax);  // 00611B01 push eax
        W32(c.esp + 0x9Cu, 0x3u);  // 00611B02 mov dword ptr [esp+0x9C], 0x03
        CallAt(c, R32(0x9221C4u), 0x00611B13);  // 00611B0D call [0x009221C4]
        c.esi = c.eax;  // 00611B13 mov esi, eax
        c.esp = c.esp + 0x14u;  // 00611B15 add esp, 0x14
        c.ecx = c.esp + 0x34u;  // 00611B18 lea ecx, [esp+0x34]
        W32(c.esp + 0x94u, c.esi);  // 00611B1C mov [esp+0x94], esi
        W32(c.esp + 0x88u, c.ebp);  // 00611B23 mov [esp+0x88], ebp
        CallAt(c, 0x0011D640, 0x00611B2F);  // 00611B2A call 0x0011D640
        goto loc_00611B3E;  // 00611B2F jmp 0x00611B3E
    }
    c.esi = R32(0x922E84u);  // 00611B31 mov esi, [0x00922E84]
    W32(c.esp + 0x94u, c.esi);  // 00611B37 mov [esp+0x94], esi
loc_00611B3E:
    Push(c, c.esi);  // 00611B3E push esi
    CallAt(c, R32(0x922214u), 0x00611B45);  // 00611B3F call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00611B45 add esp, 0x04
    if (c.eax != 0) goto loc_00611840;  // 00611B4A jnz 0x00611840
    c.ecx = R32(c.esp + 0x80u);  // 00611B50 mov ecx, [esp+0x80]
    c.edi = Pop(c);  // 00611B57 pop edi
    c.esi = Pop(c);  // 00611B58 pop esi
    c.ebp = Pop(c);  // 00611B59 pop ebp
    W32(c.fs_base, c.ecx);  // 00611B5A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00611B61 pop ebx
    c.esp = c.esp + 0x7Cu;  // 00611B62 add esp, 0x7C
    return Ret(c);  // 00611B65 ret
}

// BroLvl_pianlupo_script_delay_min_script_delay_max_start_619420 (00619420): calls ScrField_script_delay_min, ScrField_script_delay_max, ScrField_script_burst_min, ScrField_script_burst_max, the script interface's GScr_GetTime ("start"), the script interface's GScr_IsAlive, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Turret_GetFlag1, the script interface's GScr_GetTime, the script interface's ScrIface_Alloc ("fire", "fire"), the script interface's Scr_CreateThread, the script interface's Scr_RandomFloat, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's Scr_RandomFloat, the script interface's GScr_GetTime, the script interface's GScr_GetTime ("aim", "aim"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_IsAlive; threads of BroScr_Mg42ShootLoop_2, BroScr_TurretStateChangeWait; in an SEH frame, its script strings released (the same code as BroLvl_gela_script_delay_min_script_delay_max_start, 0x005C4300, of GELA)
void BroLvl_pianlupo_script_delay_min_script_delay_max_start_619420(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00619420 push 0xFFFFFFFF
    Push(c, 0x354788u);  // 00619422 push 0x354788
    c.eax = R32(c.fs_base);  // 00619427 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061942D push eax
    W32(c.fs_base, c.esp);  // 0061942E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00619435 sub esp, 0x20
    Push(c, c.ebx);  // 00619438 push ebx
    Push(c, c.ebp);  // 00619439 push ebp
    Push(c, c.esi);  // 0061943A push esi
    c.esi = R32(c.esp + 0x3Cu);  // 0061943B mov esi, [esp+0x3C]
    Push(c, c.edi);  // 0061943F push edi
    Push(c, c.ecx);  // 00619440 push ecx
    c.eax = c.esp;  // 00619441 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00619443 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 00619447 mov [eax], esi
    CallAt(c, 0x001904F0, 0x0061944E);  // 00619449 call 0x001904F0
    c.ebp = R32(c.eax);  // 0061944E mov ebp, [eax]
    c.eax = c.esp;  // 00619450 mov eax, esp
    W32(c.esp + 0x14u, c.ebp);  // 00619452 mov [esp+0x14], ebp
    W32(c.esp + 0x30u, c.esp);  // 00619456 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 0061945A mov [eax], esi
    CallAt(c, 0x0018FB10, 0x00619461);  // 0061945C call 0x0018FB10
    LoadSS(c, 0, R32(c.eax));  // 00619461 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 00619465 subss xmm0, [esp+0x14]
    c.eax = c.esp;  // 0061946B mov eax, esp
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0061946D movss [esp+0x28], xmm0
    W32(c.esp + 0x30u, c.esp);  // 00619473 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 00619477 mov [eax], esi
    CallAt(c, 0x00194630, 0x0061947E);  // 00619479 call 0x00194630
    c.eax = R32(c.eax);  // 0061947E mov eax, [eax]
    W32(c.esp + 0x14u, c.eax);  // 00619480 mov [esp+0x14], eax
    c.eax = c.esp;  // 00619484 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00619486 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 0061948A mov [eax], esi
    CallAt(c, 0x00193310, 0x00619491);  // 0061948C call 0x00193310
    LoadSS(c, 0, R32(c.eax));  // 00619491 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 00619495 subss xmm0, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 0061949B add esp, 0x04
    Push(c, 0x82C0E0u);  // 0061949E push 0x82C0E0
    c.ecx = c.esp + 0x44u;  // 006194A3 lea ecx, [esp+0x44]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006194A7 movss [esp+0x1C], xmm0
    CallAt(c, 0x0011EB50, 0x006194B2);  // 006194AD call 0x0011EB50
    W32(c.esp + 0x38u, 0x0u);  // 006194B2 mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9223C4u), 0x006194C0);  // 006194BA call [0x009223C4]
    c.ecx = R32(c.esp + 0x44u);  // 006194C0 mov ecx, [esp+0x44]
    Push(c, c.ecx);  // 006194C4 push ecx
    c.ebx = c.eax;  // 006194C5 mov ebx, eax
    CallAt(c, R32(0x922210u), 0x006194CD);  // 006194C7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006194CD add esp, 0x04
    if (c.eax == 0) goto loc_006196EC;  // 006194D2 jz 0x006196EC
loc_006194D8:
    Push(c, c.esi);  // 006194D8 push esi
    CallAt(c, 0x0011DB20, 0x006194DE);  // 006194D9 call 0x0011DB20
    c.edi = c.eax;  // 006194DE mov edi, eax
    c.esp = c.esp + 0x4u;  // 006194E0 add esp, 0x04
    if (c.edi == 0) {  // 006194E5 jnz 0x006194EC
        c.edi = 0x922E94u;  // 006194E7 mov edi, 0x922E94
    }
    Push(c, 0x33227998u);  // 006194EC push 0x33227998
    c.ecx = c.edi;  // 006194F1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x006194F8);  // 006194F3 call 0x0011DB70
    if (c.eax == 0) {  // 006194FA jnz 0x00619517
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 006194FC mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.edx & 0xFF)));  // 00619502 mov byte ptr [esp+0x14], dl
        c.eax = R32(c.esp + 0x14u);  // 00619506 mov eax, [esp+0x14]
        Push(c, c.eax);  // 0061950A push eax
        Push(c, 0x33227998u);  // 0061950B push 0x33227998
        c.ecx = c.edi;  // 00619510 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00619517);  // 00619512 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_006196D6;  // 0061951A jnz 0x006196D6
    Push(c, c.esi);  // 00619520 push esi
    CallAt(c, R32(0x922614u), 0x00619527);  // 00619521 call [0x00922614]
    c.esp = c.esp + 0x4u;  // 00619527 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_00619642;  // 0061952C jz 0x00619642
    CallAt(c, R32(0x9223C4u), 0x00619538);  // 00619532 call [0x009223C4]
    if (int32_t(c.ebx) > int32_t(c.eax)) goto loc_00619642;  // 0061953A jnle 0x00619642
    c.ecx = c.esp + 0x40u;  // 00619540 lea ecx, [esp+0x40]
    Push(c, 0x82C09Cu);  // 00619544 push 0x82C09C
    Push(c, c.ecx);  // 00619549 push ecx
    CallAt(c, 0x0011D7C0, 0x0061954F);  // 0061954A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0061954F add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0061959A;  // 00619554 jnz 0x0061959A
    Push(c, 0x82C09Cu);  // 00619556 push 0x82C09C
    c.ecx = c.esp + 0x44u;  // 0061955B lea ecx, [esp+0x44]
    CallAt(c, 0x0011DD20, 0x00619564);  // 0061955F call 0x0011DD20
    Push(c, 0xCu);  // 00619564 push 0x0C
    CallAt(c, R32(0x922928u), 0x0061956C);  // 00619566 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0061956C add esp, 0x04
    if (c.eax != 0) {  // 00619571 jz 0x00619585
        W32(c.eax, 0x7F5BA0u);  // 00619573 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1818C0u);  // 00619579 mov dword ptr [eax+0x04], 0x1818C0
        W32(c.eax + 0x8u, c.esi);  // 00619580 mov [eax+0x08], esi
        goto loc_00619587;  // 00619583 jmp 0x00619587
    }
    c.eax = 0u;  // 00619585 xor eax, eax
loc_00619587:
    Push(c, 0x0u);  // 00619587 push 0x00
    Push(c, c.eax);  // 00619589 push eax
    Push(c, c.esi);  // 0061958A push esi
    Push(c, 0x0u);  // 0061958B push 0x00
    Push(c, 0x0u);  // 0061958D push 0x00
    Push(c, 0x0u);  // 0061958F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00619597);  // 00619591 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00619597 add esp, 0x18
loc_0061959A:
    c.edx = R32(c.esp + 0x18u);  // 0061959A mov edx, [esp+0x18]
    Push(c, c.edx);  // 0061959E push edx
    CallAt(c, R32(0x922230u), 0x006195A5);  // 0061959F call [0x00922230]
    c.eax = R32(c.esp + 0x14u);  // 006195A5 mov eax, [esp+0x14]
    W32(c.esp + 0x20u, c.eax);  // 006195A9 mov [esp+0x20], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006195AD fadd [esp+0x20]
    Push(c, 0x10u);  // 006195B1 push 0x10
    FstpF(c, c.esp + 0x28u);  // 006195B3 fstp [esp+0x28]
    CallAt(c, R32(0x922928u), 0x006195BD);  // 006195B7 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 006195BD add esp, 0x08
    if (c.eax != 0) {  // 006195C2 jz 0x006195DD
        c.ecx = R32(c.esp + 0x20u);  // 006195C4 mov ecx, [esp+0x20]
        W32(c.eax, 0x7F4A70u);  // 006195C8 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x181960u);  // 006195CE mov dword ptr [eax+0x04], 0x181960
        W32(c.eax + 0x8u, c.esi);  // 006195D5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 006195D8 mov [eax+0x0C], ecx
        goto loc_006195DF;  // 006195DB jmp 0x006195DF
    }
    c.eax = 0u;  // 006195DD xor eax, eax
loc_006195DF:
    Push(c, 0x0u);  // 006195DF push 0x00
    Push(c, c.eax);  // 006195E1 push eax
    Push(c, c.esi);  // 006195E2 push esi
    Push(c, 0x0u);  // 006195E3 push 0x00
    Push(c, 0x0u);  // 006195E5 push 0x00
    Push(c, 0x0u);  // 006195E7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006195EF);  // 006195E9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006195EF add esp, 0x18
    c.eax = 0xEB04625Eu;  // 006195F2 mov eax, 0xEB04625E
    Push(c, c.eax);  // 006195F7 push eax
    Push(c, c.ecx);  // 006195F8 push ecx
    c.eax = c.esp;  // 006195F9 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006195FB mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 006195FF mov [eax], esi
    CallAt(c, 0x0011E570, 0x00619606);  // 00619601 call 0x0011E570
    c.edx = R32(c.esp + 0x2Cu);  // 00619606 mov edx, [esp+0x2C]
    Push(c, c.edx);  // 0061960A push edx
    CallAt(c, R32(0x922230u), 0x00619611);  // 0061960B call [0x00922230]
    FstpF(c, c.esp + 0x28u);  // 00619611 fstp [esp+0x28]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00619615 movss xmm0, dword ptr [esp+0x28]
    W32(c.esp + 0x34u, c.ebp);  // 0061961B mov [esp+0x34], ebp
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 0061961F addss xmm0, [esp+0x34]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 00619625 mulss xmm0, [0x0083EB9C]
    c.esp = c.esp + 0xCu;  // 0061962D add esp, 0x0C
    c.edi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00619630 cvttss2si edi, xmm0
    CallAt(c, R32(0x9223C4u), 0x0061963A);  // 00619634 call [0x009223C4]
    c.ebx = c.eax + c.edi * 1;  // 0061963A lea ebx, [eax+edi*1]
    goto loc_006196D6;  // 0061963D jmp 0x006196D6
loc_00619642:
    c.eax = c.esp + 0x40u;  // 00619642 lea eax, [esp+0x40]
    Push(c, 0x802DA0u);  // 00619646 push 0x802DA0
    Push(c, c.eax);  // 0061964B push eax
    CallAt(c, 0x0011D7C0, 0x00619651);  // 0061964C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00619651 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 00619656 jnz 0x00619666
        Push(c, 0x802DA0u);  // 00619658 push 0x802DA0
        c.ecx = c.esp + 0x44u;  // 0061965D lea ecx, [esp+0x44]
        CallAt(c, 0x0011DD20, 0x00619666);  // 00619661 call 0x0011DD20
    }
    CallAt(c, R32(0x9223C4u), 0x0061966C);  // 00619666 call [0x009223C4]
    c.ecx = c.ebx;  // 0061966C mov ecx, ebx
    c.ecx = c.ecx - c.eax;  // 0061966E sub ecx, eax
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00619670 cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 00619674 mulss xmm0, [0x0083EB4C]
    Push(c, 0x10u);  // 0061967C push 0x10
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0061967E movss [esp+0x30], xmm0
    CallAt(c, R32(0x922928u), 0x0061968A);  // 00619684 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0061968A add esp, 0x04
    if (c.eax != 0) {  // 0061968F jz 0x006196AA
        c.ecx = R32(c.esp + 0x2Cu);  // 00619691 mov ecx, [esp+0x2C]
        W32(c.eax, 0x7F4A70u);  // 00619695 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x181960u);  // 0061969B mov dword ptr [eax+0x04], 0x181960
        W32(c.eax + 0x8u, c.esi);  // 006196A2 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 006196A5 mov [eax+0x0C], ecx
        goto loc_006196AC;  // 006196A8 jmp 0x006196AC
    }
    c.eax = 0u;  // 006196AA xor eax, eax
loc_006196AC:
    Push(c, 0x0u);  // 006196AC push 0x00
    Push(c, c.eax);  // 006196AE push eax
    Push(c, c.esi);  // 006196AF push esi
    Push(c, 0x0u);  // 006196B0 push 0x00
    Push(c, 0x0u);  // 006196B2 push 0x00
    Push(c, 0x0u);  // 006196B4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006196BC);  // 006196B6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006196BC add esp, 0x18
    c.eax = 0xEB04625Eu;  // 006196BF mov eax, 0xEB04625E
    Push(c, c.eax);  // 006196C4 push eax
    Push(c, c.ecx);  // 006196C5 push ecx
    c.eax = c.esp;  // 006196C6 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006196C8 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 006196CC mov [eax], esi
    CallAt(c, 0x0011E570, 0x006196D3);  // 006196CE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006196D3 add esp, 0x08
loc_006196D6:
    c.edx = R32(c.esp + 0x44u);  // 006196D6 mov edx, [esp+0x44]
    Push(c, c.edx);  // 006196DA push edx
    CallAt(c, R32(0x922210u), 0x006196E1);  // 006196DB call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006196E1 add esp, 0x04
    if (c.eax != 0) goto loc_006194D8;  // 006196E6 jnz 0x006194D8
loc_006196EC:
    c.ecx = c.esp + 0x40u;  // 006196EC lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 006196F0 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006196FD);  // 006196F8 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 006196FD mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 00619701 pop edi
    c.esi = Pop(c);  // 00619702 pop esi
    c.ebp = Pop(c);  // 00619703 pop ebp
    W32(c.fs_base, c.ecx);  // 00619704 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0061970B pop ebx
    c.esp = c.esp + 0x2Cu;  // 0061970C add esp, 0x2C
    return Ret(c);  // 0061970F ret
}

// BroLvl_pianlupo_GetOrigin_Distance_water (0061A430): calls the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, Scr_Wait, ScrCall_ScrEnt_GetScriptNoteworthy (2 times), ScrCall_ScrEnt_GetScriptNoteworthy ("water"), ScrCall_ScrEnt_GetScriptNoteworthy ("kubel"), Scr_StartThread_ent_f_f_f_f_f_f_hash_PROLOGUE ("end_tanks"); threads of BroScr_ShellIncomingThenImpact; in an SEH frame, its script strings released
void BroLvl_pianlupo_GetOrigin_Distance_water(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0061A430 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0061A436 push 0xFFFFFFFF
    Push(c, 0x3548F0u);  // 0061A438 push 0x3548F0
    Push(c, c.eax);  // 0061A43D push eax
    W32(c.fs_base, c.esp);  // 0061A43E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 0061A445 sub esp, 0x50
    Push(c, c.ebx);  // 0061A448 push ebx
    Push(c, c.esi);  // 0061A449 push esi
    Push(c, c.edi);  // 0061A44A push edi
    c.edi = R32(c.esp + 0x74u);  // 0061A44B mov edi, [esp+0x74]
    Push(c, c.edi);  // 0061A44F push edi
    CallAt(c, R32(0x922214u), 0x0061A456);  // 0061A450 call [0x00922214]
    c.esi = R32(c.esp + 0x74u);  // 0061A456 mov esi, [esp+0x74]
    c.esp = c.esp + 0x4u;  // 0061A45A add esp, 0x04
    if (c.eax != 0) {  // 0061A45F jz 0x0061A4F2
        c.eax = c.esp + 0x44u;  // 0061A465 lea eax, [esp+0x44]
        Push(c, c.edi);  // 0061A469 push edi
        Push(c, c.eax);  // 0061A46A push eax
        CallAt(c, R32(0x922B20u), 0x0061A471);  // 0061A46B call [0x00922B20]
        c.ecx = R32(c.eax);  // 0061A471 mov ecx, [eax]
        W32(c.esp + 0x34u, c.ecx);  // 0061A473 mov [esp+0x34], ecx
        c.edx = R32(c.eax + 0x4u);  // 0061A477 mov edx, [eax+0x04]
        W32(c.esp + 0x38u, c.edx);  // 0061A47A mov [esp+0x38], edx
        c.eax = R32(c.eax + 0x8u);  // 0061A47E mov eax, [eax+0x08]
        c.ecx = c.esp + 0x58u;  // 0061A481 lea ecx, [esp+0x58]
        Push(c, c.esi);  // 0061A485 push esi
        Push(c, c.ecx);  // 0061A486 push ecx
        W32(c.esp + 0x44u, c.eax);  // 0061A487 mov [esp+0x44], eax
        CallAt(c, R32(0x922B20u), 0x0061A491);  // 0061A48B call [0x00922B20]
        c.edx = R32(c.eax);  // 0061A491 mov edx, [eax]
        W32(c.esp + 0x48u, c.edx);  // 0061A493 mov [esp+0x48], edx
        c.ecx = R32(c.eax + 0x4u);  // 0061A497 mov ecx, [eax+0x04]
        W32(c.esp + 0x4Cu, c.ecx);  // 0061A49A mov [esp+0x4C], ecx
        c.edx = R32(c.eax + 0x8u);  // 0061A49E mov edx, [eax+0x08]
        c.eax = c.esp + 0x3Cu;  // 0061A4A1 lea eax, [esp+0x3C]
        Push(c, c.eax);  // 0061A4A5 push eax
        c.ecx = c.esp + 0x4Cu;  // 0061A4A6 lea ecx, [esp+0x4C]
        Push(c, c.ecx);  // 0061A4AA push ecx
        W32(c.esp + 0x58u, c.edx);  // 0061A4AB mov [esp+0x58], edx
        CallAt(c, R32(0x922268u), 0x0061A4B5);  // 0061A4AF call [0x00922268]
        FstpF(c, c.esp + 0x24u);  // 0061A4B5 fstp [esp+0x24]
        LoadSS(c, 0, R32(c.esp + 0x24u));  // 0061A4B9 movss xmm0, dword ptr [esp+0x24]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED50u));  // 0061A4BF mulss xmm0, [0x0083ED50]
        c.esp = c.esp + 0x18u;  // 0061A4C7 add esp, 0x18
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0061A4D1 lahf
        ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0061A4D5 cvttss2si eax, xmm0
        if (!EvenParity(ua & ub)) {  // 0061A4D9 jp 0x0061A4E0
            c.eax = R32(0x922EC0u);  // 0061A4DB mov eax, [0x00922EC0]
        }
        Push(c, c.ecx);  // 0061A4E0 push ecx
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0061A4E1 cvtsi2ss xmm0, eax
        W32(c.esp, c.xmm[0].u[0]);  // 0061A4E5 movss [esp], xmm0
        CallAt(c, 0x0011E4F0, 0x0061A4EF);  // 0061A4EA call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0061A4EF add esp, 0x04
    }
    c.edx = c.esp + 0xCu;  // 0061A4F2 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0061A4F6 push edx
    c.ecx = c.esp + 0x74u;  // 0061A4F7 lea ecx, [esp+0x74]
    CallAt(c, 0x0011A0D0, 0x0061A500);  // 0061A4FB call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0xCu;  // 0061A503 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0061A507 setnz bl
    CallAt(c, 0x0011D640, 0x0061A50F);  // 0061A50A call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0061A67A;  // 0061A511 jz 0x0061A67A
    c.eax = c.esp + 0xCu;  // 0061A517 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0061A51B push eax
    c.ecx = c.esp + 0x74u;  // 0061A51C lea ecx, [esp+0x74]
    CallAt(c, 0x0011A0D0, 0x0061A525);  // 0061A520 call 0x0011A0D0
    Push(c, 0x833FB8u);  // 0061A525 push 0x833FB8
    Push(c, c.eax);  // 0061A52A push eax
    W32(c.esp + 0x6Cu, 0x0u);  // 0061A52B mov dword ptr [esp+0x6C], 0x00
    CallAt(c, 0x0011D7C0, 0x0061A538);  // 0061A533 call 0x0011D7C0
    c.edi = c.edi | 0xFFFFFFFFu;  // 0061A538 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0061A53B add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0061A53E lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0061A542 mov bl, al
    W32(c.esp + 0x64u, c.edi);  // 0061A544 mov [esp+0x64], edi
    CallAt(c, 0x0011D640, 0x0061A54D);  // 0061A548 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0061A54F jz 0x0061A5CD
        LoadSS(c, 1, R32(0x83EB20u));  // 0061A551 movss xmm1, dword ptr [0x0083EB20]
        LoadSS(c, 0, R32(0x83ED04u));  // 0061A559 movss xmm0, dword ptr [0x0083ED04]
        c.ecx = c.esp + 0xCu;  // 0061A561 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0061A565 push ecx
        c.edx = c.esp + 0x14u;  // 0061A566 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0061A56A push edx
        c.eax = c.esp + 0x1Cu;  // 0061A56B lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0061A56F push eax
        c.ecx = c.esp + 0x24u;  // 0061A570 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0061A574 push ecx
        W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0061A575 movss [esp+0x24], xmm1
        LoadSS(c, 1, R32(0x83EC44u));  // 0061A57B movss xmm1, dword ptr [0x0083EC44]
        c.edx = c.esp + 0x2Cu;  // 0061A583 lea edx, [esp+0x2C]
        W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0061A587 movss [esp+0x28], xmm1
        LoadSS(c, 1, R32(0x80FA3Cu));  // 0061A58D movss xmm1, dword ptr [0x0080FA3C]
        Push(c, c.edx);  // 0061A595 push edx
        c.eax = c.esp + 0x34u;  // 0061A596 lea eax, [esp+0x34]
        W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0061A59A movss [esp+0x30], xmm1
        LoadSS(c, 1, R32(0x83EBECu));  // 0061A5A0 movss xmm1, dword ptr [0x0083EBEC]
        Push(c, c.eax);  // 0061A5A8 push eax
        c.ecx = c.esp + 0x3Cu;  // 0061A5A9 lea ecx, [esp+0x3C]
        W32(c.esp + 0x24u, 0x8C7CA2FFu);  // 0061A5AD mov dword ptr [esp+0x24], 0x8C7CA2FF
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0061A5B5 movss [esp+0x28], xmm0
        W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 0061A5BB movss [esp+0x38], xmm1
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0061A5C1 movss [esp+0x3C], xmm0
        Push(c, c.ecx);  // 0061A5C7 push ecx
        goto loc_0061A6F1;  // 0061A5C8 jmp 0x0061A6F1
    }
    c.edx = c.esp + 0x24u;  // 0061A5CD lea edx, [esp+0x24]
    Push(c, c.edx);  // 0061A5D1 push edx
    c.ecx = c.esp + 0x74u;  // 0061A5D2 lea ecx, [esp+0x74]
    CallAt(c, 0x0011A0D0, 0x0061A5DB);  // 0061A5D6 call 0x0011A0D0
    Push(c, 0x80E738u);  // 0061A5DB push 0x80E738
    Push(c, c.eax);  // 0061A5E0 push eax
    W32(c.esp + 0x6Cu, 0x1u);  // 0061A5E1 mov dword ptr [esp+0x6C], 0x01
    CallAt(c, 0x0011D7C0, 0x0061A5EE);  // 0061A5E9 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0061A5EE add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 0061A5F1 lea ecx, [esp+0x24]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0061A5F5 mov bl, al
    W32(c.esp + 0x64u, c.edi);  // 0061A5F7 mov [esp+0x64], edi
    CallAt(c, 0x0011D640, 0x0061A600);  // 0061A5FB call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0061A67A;  // 0061A602 jnz 0x0061A67A
    c.ecx = c.esp + 0x24u;  // 0061A604 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0061A608 push ecx
    c.ecx = c.esp + 0x74u;  // 0061A609 lea ecx, [esp+0x74]
    CallAt(c, 0x0011A0D0, 0x0061A612);  // 0061A60D call 0x0011A0D0
    Push(c, 0x80FA30u);  // 0061A612 push 0x80FA30
    Push(c, c.eax);  // 0061A617 push eax
    W32(c.esp + 0x6Cu, 0x2u);  // 0061A618 mov dword ptr [esp+0x6C], 0x02
    CallAt(c, 0x0011D7C0, 0x0061A625);  // 0061A620 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0061A625 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 0061A628 lea ecx, [esp+0x24]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0061A62C mov bl, al
    W32(c.esp + 0x64u, c.edi);  // 0061A62E mov [esp+0x64], edi
    CallAt(c, 0x0011D640, 0x0061A637);  // 0061A632 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0061A70F;  // 0061A639 jz 0x0061A70F
    LoadSS(c, 1, R32(0x83EC44u));  // 0061A63F movss xmm1, dword ptr [0x0083EC44]
    c.edx = c.esp + 0x24u;  // 0061A647 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0061A64B push edx
    c.eax = c.esp + 0x24u;  // 0061A64C lea eax, [esp+0x24]
    Push(c, c.eax);  // 0061A650 push eax
    c.ecx = c.esp + 0x24u;  // 0061A651 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0061A655 push ecx
    c.edx = c.esp + 0x24u;  // 0061A656 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0061A65A push edx
    c.eax = c.esp + 0x24u;  // 0061A65B lea eax, [esp+0x24]
    Push(c, c.eax);  // 0061A65F push eax
    c.ecx = c.esp + 0x24u;  // 0061A660 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0061A664 push ecx
    c.edx = c.esp + 0x24u;  // 0061A665 lea edx, [esp+0x24]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0061A669 movss [esp+0x34], xmm1
    LoadSS(c, 1, R32(0x83EBF8u));  // 0061A66F movss xmm1, dword ptr [0x0083EBF8]
    Push(c, c.edx);  // 0061A677 push edx
    goto loc_0061A6B3;  // 0061A678 jmp 0x0061A6B3
loc_0061A67A:
    LoadSS(c, 1, R32(0x83EB20u));  // 0061A67A movss xmm1, dword ptr [0x0083EB20]
    c.eax = c.esp + 0x24u;  // 0061A682 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0061A686 push eax
    c.ecx = c.esp + 0x24u;  // 0061A687 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0061A68B push ecx
    c.edx = c.esp + 0x24u;  // 0061A68C lea edx, [esp+0x24]
    Push(c, c.edx);  // 0061A690 push edx
    c.eax = c.esp + 0x24u;  // 0061A691 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0061A695 push eax
    c.ecx = c.esp + 0x24u;  // 0061A696 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0061A69A push ecx
    c.edx = c.esp + 0x24u;  // 0061A69B lea edx, [esp+0x24]
    c.eax = c.esp + 0x20u;  // 0061A69F lea eax, [esp+0x20]
    Push(c, c.edx);  // 0061A6A3 push edx
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0061A6A4 movss [esp+0x34], xmm1
    LoadSS(c, 1, R32(0x83EC44u));  // 0061A6AA movss xmm1, dword ptr [0x0083EC44]
    Push(c, c.eax);  // 0061A6B2 push eax
loc_0061A6B3:
    LoadSS(c, 0, R32(0x83ED04u));  // 0061A6B3 movss xmm0, dword ptr [0x0083ED04]
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0061A6BB movss [esp+0x34], xmm1
    LoadSS(c, 1, R32(0x80FA3Cu));  // 0061A6C1 movss xmm1, dword ptr [0x0080FA3C]
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0061A6C9 movss [esp+0x30], xmm1
    LoadSS(c, 1, R32(0x83EBECu));  // 0061A6CF movss xmm1, dword ptr [0x0083EBEC]
    W32(c.esp + 0x40u, 0x6C6A45C5u);  // 0061A6D7 mov dword ptr [esp+0x40], 0x6C6A45C5
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0061A6DF movss [esp+0x3C], xmm0
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0061A6E5 movss [esp+0x2C], xmm1
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0061A6EB movss [esp+0x28], xmm0
loc_0061A6F1:
    Push(c, c.ecx);  // 0061A6F1 push ecx
    c.eax = c.esp;  // 0061A6F2 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0061A6F4 mov [esp+0x48], esp
    Push(c, 0x1705A0u);  // 0061A6F8 push 0x1705A0
    Push(c, 0x0u);  // 0061A6FD push 0x00
    Push(c, 0x0u);  // 0061A6FF push 0x00
    Push(c, 0x0u);  // 0061A701 push 0x00
    Push(c, 0x0u);  // 0061A703 push 0x00
    W32(c.eax, c.esi);  // 0061A705 mov [eax], esi
    CallAt(c, 0x0045AE40, 0x0061A70C);  // 0061A707 call 0x0045AE40
    c.esp = c.esp + 0x34u;  // 0061A70C add esp, 0x34
loc_0061A70F:
    c.ecx = R32(c.esp + 0x5Cu);  // 0061A70F mov ecx, [esp+0x5C]
    c.edi = Pop(c);  // 0061A713 pop edi
    c.esi = Pop(c);  // 0061A714 pop esi
    W32(c.fs_base, c.ecx);  // 0061A715 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0061A71C pop ebx
    c.esp = c.esp + 0x5Cu;  // 0061A71D add esp, 0x5C
    return Ret(c);  // 0061A720 ret
}

// BroLvl_pianlupo_ScrIface_Alloc_CreateThread_exit_jeep3 (0061CC10): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Unlink, Scr_WaitFrames, the script interface's GScr_GetEntArray ("exit_jeep3"), the script interface's GScr_SetFogDistances, the script interface's GScr_SetFogColor, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, Scr_WaitFrames, the script interface's GScr_GetNode ("targetname", "exit_jeep4_node"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetEntArray ("ev3_start_trig"), Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "ev3_denly_inbetween"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetEntArray ("ev3_denley_move"), Scr_WaitTill, the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_SetAnimname ("denley"); sets to 1 the byte +0x50 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_ScrIface_Alloc_CreateThread_exit_jeep3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0061CC10 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0061CC16 push 0xFFFFFFFF
    Push(c, 0x354AF2u);  // 0061CC18 push 0x354AF2
    Push(c, c.eax);  // 0061CC1D push eax
    c.eax = R32(0x921F04u);  // 0061CC1E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0061CC23 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x83Cu);  // 0061CC2A mov ecx, [eax+0x83C]
    c.esp = c.esp - 0x40u;  // 0061CC30 sub esp, 0x40
    Push(c, c.esi);  // 0061CC33 push esi
    c.ecx = c.ecx & 0xFFFFFFFEu;  // 0061CC34 and ecx, 0xFFFFFFFE
    W32(c.eax + 0x83Cu, c.ecx);  // 0061CC37 mov [eax+0x83C], ecx
    c.eax = R32(0x921F04u);  // 0061CC3D mov eax, [0x00921F04]
    c.esi = R32(c.eax + 0x960u);  // 0061CC42 mov esi, [eax+0x960]
    Push(c, c.edi);  // 0061CC48 push edi
    Push(c, 0xCu);  // 0061CC49 push 0x0C
    CallAt(c, R32(0x922928u), 0x0061CC51);  // 0061CC4B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0061CC51 add esp, 0x04
    if (c.eax != 0) {  // 0061CC56 jz 0x0061CC6A
        W32(c.eax, 0x7F5BA0u);  // 0061CC58 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6070B0u);  // 0061CC5E mov dword ptr [eax+0x04], 0x6070B0
        W32(c.eax + 0x8u, c.esi);  // 0061CC65 mov [eax+0x08], esi
        goto loc_0061CC6C;  // 0061CC68 jmp 0x0061CC6C
    }
    c.eax = 0u;  // 0061CC6A xor eax, eax
loc_0061CC6C:
    Push(c, 0x0u);  // 0061CC6C push 0x00
    Push(c, c.eax);  // 0061CC6E push eax
    Push(c, c.esi);  // 0061CC6F push esi
    Push(c, 0x0u);  // 0061CC70 push 0x00
    Push(c, 0x0u);  // 0061CC72 push 0x00
    Push(c, 0x0u);  // 0061CC74 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0061CC7C);  // 0061CC76 call [0x0092216C]
    c.ecx = R32(0x921F04u);  // 0061CC7C mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x960u);  // 0061CC82 mov eax, [ecx+0x960]
    Push(c, c.eax);  // 0061CC88 push eax
    CallAt(c, R32(0x92250Cu), 0x0061CC8F);  // 0061CC89 call [0x0092250C]
    Push(c, 0x0u);  // 0061CC8F push 0x00
    CallAt(c, 0x0011E540, 0x0061CC96);  // 0061CC91 call 0x0011E540
    c.esp = c.esp + 0x20u;  // 0061CC96 add esp, 0x20
    Push(c, 0x810180u);  // 0061CC99 push 0x810180
    c.ecx = c.esp + 0xCu;  // 0061CC9E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0061CCA7);  // 0061CCA2 call 0x0011EB50
    Push(c, 0x0u);  // 0061CCA7 push 0x00
    Push(c, 0x0u);  // 0061CCA9 push 0x00
    Push(c, 0x0u);  // 0061CCAB push 0x00
    c.edx = c.esp + 0x14u;  // 0061CCAD lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0061CCB1 push 0xD786B4C
    Push(c, c.edx);  // 0061CCB6 push edx
    W32(c.esp + 0x64u, 0x0u);  // 0061CCB7 mov dword ptr [esp+0x64], 0x00
    CallAt(c, R32(0x9221C4u), 0x0061CCC5);  // 0061CCBF call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0061CCC5 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0061CCC8 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0061CCCB lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0061CCCF mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 0061CCD1 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0061CCDA);  // 0061CCD5 call 0x0011D640
    Push(c, 0x45FA0000u);  // 0061CCDA push 0x45FA0000
    Push(c, 0x44160000u);  // 0061CCDF push 0x44160000
    CallAt(c, R32(0x922A08u), 0x0061CCEA);  // 0061CCE4 call [0x00922A08]
    Push(c, 0x3F178D50u);  // 0061CCEA push 0x3F178D50
    Push(c, 0x3F05A1CBu);  // 0061CCEF push 0x3F05A1CB
    Push(c, 0x3EEF1AA0u);  // 0061CCF4 push 0x3EEF1AA0
    CallAt(c, R32(0x922A10u), 0x0061CCFF);  // 0061CCF9 call [0x00922A10]
    c.eax = c.esp + 0x44u;  // 0061CCFF lea eax, [esp+0x44]
    Push(c, c.esi);  // 0061CD03 push esi
    Push(c, c.eax);  // 0061CD04 push eax
    CallAt(c, R32(0x922BA0u), 0x0061CD0B);  // 0061CD05 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0061CD0B mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 0061CD0D mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 0061CD11 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0061CD14 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0061CD18 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x58u;  // 0061CD1B lea ecx, [esp+0x58]
    Push(c, c.esi);  // 0061CD1F push esi
    Push(c, c.ecx);  // 0061CD20 push ecx
    W32(c.esp + 0x44u, c.eax);  // 0061CD21 mov [esp+0x44], eax
    CallAt(c, R32(0x922B20u), 0x0061CD2B);  // 0061CD25 call [0x00922B20]
    c.edx = R32(c.eax);  // 0061CD2B mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 0061CD2D mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 0061CD31 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 0061CD34 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0061CD38 mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 0061CD3B mov eax, [0x00921F04]
    Push(c, 0x1u);  // 0061CD40 push 0x01
    W32(c.esp + 0x54u, c.edx);  // 0061CD42 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x960u);  // 0061CD46 mov eax, [eax+0x960]
    c.ecx = c.esp + 0x40u;  // 0061CD4C lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0061CD50 push ecx
    c.edx = c.esp + 0x50u;  // 0061CD51 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0061CD55 push edx
    Push(c, c.eax);  // 0061CD56 push eax
    CallAt(c, R32(0x9226F8u), 0x0061CD5D);  // 0061CD57 call [0x009226F8]
    Push(c, 0x0u);  // 0061CD5D push 0x00
    CallAt(c, 0x0011E540, 0x0061CD64);  // 0061CD5F call 0x0011E540
    c.esp = c.esp + 0x38u;  // 0061CD64 add esp, 0x38
    Push(c, 0x82DDA8u);  // 0061CD67 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0061CD6C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061CD75);  // 0061CD70 call 0x0011EB50
    Push(c, 0x810170u);  // 0061CD75 push 0x810170
    c.ecx = c.esp + 0x10u;  // 0061CD7A lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, 0x1u);  // 0061CD7E mov dword ptr [esp+0x54], 0x01
    CallAt(c, 0x0011EB50, 0x0061CD8B);  // 0061CD86 call 0x0011EB50
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 0061CD8B mov byte ptr [esp+0x50], 0x02
    Push(c, 0x0u);  // 0061CD90 push 0x00
    Push(c, 0x0u);  // 0061CD92 push 0x00
    c.eax = c.esp + 0x18u;  // 0061CD94 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0061CD98 push eax
    c.ecx = c.esp + 0x18u;  // 0061CD99 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0061CD9D push ecx
    CallAt(c, R32(0x9221CCu), 0x0061CDA4);  // 0061CD9E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0061CDA4 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x8u, c.eax);  // 0061CDA9 mov [esp+0x08], eax
    if (ua == ub) {  // 0061CDAD jnz 0x0061CDB7
        W32(c.esp + 0x8u, 0x0u);  // 0061CDAF mov dword ptr [esp+0x08], 0x00
    }
    c.edx = R32(0x921F04u);  // 0061CDB7 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 0061CDBD mov eax, [edx+0x960]
    c.ecx = c.esp + 0x8u;  // 0061CDC3 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0061CDC7 push ecx
    Push(c, c.eax);  // 0061CDC8 push eax
    CallAt(c, R32(0x922688u), 0x0061CDCF);  // 0061CDC9 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0061CDCF add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0061CDD2 lea ecx, [esp+0x0C]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 0061CDD6 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x0061CDE0);  // 0061CDDB call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0061CDE0 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.edi);  // 0061CDE4 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0061CDED);  // 0061CDE8 call 0x0011D640
    Push(c, 0x810160u);  // 0061CDED push 0x810160
    c.ecx = c.esp + 0x14u;  // 0061CDF2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061CDFB);  // 0061CDF6 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 0061CDFB mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0061CE00 push eax
    Push(c, c.ecx);  // 0061CE01 push ecx
    W32(c.esp + 0x14u, c.esp);  // 0061CE02 mov [esp+0x14], esp
    c.esi = c.esp;  // 0061CE06 mov esi, esp
    Push(c, 0x0u);  // 0061CE08 push 0x00
    Push(c, 0x0u);  // 0061CE0A push 0x00
    Push(c, 0x0u);  // 0061CE0C push 0x00
    c.edx = c.esp + 0x24u;  // 0061CE0E lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0061CE12 push 0xD786B4C
    Push(c, c.edx);  // 0061CE17 push edx
    W32(c.esp + 0x6Cu, 0x3u);  // 0061CE18 mov dword ptr [esp+0x6C], 0x03
    CallAt(c, R32(0x9221C4u), 0x0061CE26);  // 0061CE20 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0061CE26 add esp, 0x14
    W32(c.esi, c.eax);  // 0061CE29 mov [esi], eax
    CallAt(c, 0x0011E570, 0x0061CE30);  // 0061CE2B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0061CE30 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0061CE33 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.edi);  // 0061CE37 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0061CE40);  // 0061CE3B call 0x0011D640
    Push(c, 0x82DDA8u);  // 0061CE40 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0061CE45 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0061CE4E);  // 0061CE49 call 0x0011EB50
    Push(c, 0x81014Cu);  // 0061CE4E push 0x81014C
    c.ecx = c.esp + 0x10u;  // 0061CE53 lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, 0x4u);  // 0061CE57 mov dword ptr [esp+0x54], 0x04
    CallAt(c, 0x0011EB50, 0x0061CE64);  // 0061CE5F call 0x0011EB50
    Push(c, 0x0u);  // 0061CE64 push 0x00
    Push(c, 0x0u);  // 0061CE66 push 0x00
    c.eax = c.esp + 0x10u;  // 0061CE68 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0061CE6C push eax
    c.ecx = c.esp + 0x18u;  // 0061CE6D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0061CE71 push ecx
    W8(c.esp + 0x60u, uint8_t(0x5u));  // 0061CE72 mov byte ptr [esp+0x60], 0x05
    CallAt(c, R32(0x9221CCu), 0x0061CE7D);  // 0061CE77 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0061CE7D add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x10u, c.eax);  // 0061CE82 mov [esp+0x10], eax
    if (ua == ub) {  // 0061CE86 jnz 0x0061CE90
        W32(c.esp + 0x10u, 0x0u);  // 0061CE88 mov dword ptr [esp+0x10], 0x00
    }
    c.edx = R32(0x921F04u);  // 0061CE90 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 0061CE96 mov eax, [edx+0x960]
    c.ecx = c.esp + 0x10u;  // 0061CE9C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0061CEA0 push ecx
    Push(c, c.eax);  // 0061CEA1 push eax
    CallAt(c, R32(0x922688u), 0x0061CEA8);  // 0061CEA2 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0061CEA8 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0061CEAB lea ecx, [esp+0x0C]
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 0061CEAF mov byte ptr [esp+0x50], 0x04
    CallAt(c, 0x0011D640, 0x0061CEB9);  // 0061CEB4 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0061CEB9 lea ecx, [esp+0x08]
    W32(c.esp + 0x50u, c.edi);  // 0061CEBD mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0061CEC6);  // 0061CEC1 call 0x0011D640
    Push(c, 0x81013Cu);  // 0061CEC6 push 0x81013C
    c.ecx = c.esp + 0x14u;  // 0061CECB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0061CED4);  // 0061CECF call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 0061CED4 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0061CED9 push eax
    Push(c, c.ecx);  // 0061CEDA push ecx
    W32(c.esp + 0x14u, c.esp);  // 0061CEDB mov [esp+0x14], esp
    c.esi = c.esp;  // 0061CEDF mov esi, esp
    Push(c, 0x0u);  // 0061CEE1 push 0x00
    Push(c, 0x0u);  // 0061CEE3 push 0x00
    Push(c, 0x0u);  // 0061CEE5 push 0x00
    c.edx = c.esp + 0x24u;  // 0061CEE7 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0061CEEB push 0xD786B4C
    Push(c, c.edx);  // 0061CEF0 push edx
    W32(c.esp + 0x6Cu, 0x6u);  // 0061CEF1 mov dword ptr [esp+0x6C], 0x06
    CallAt(c, R32(0x9221C4u), 0x0061CEFF);  // 0061CEF9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0061CEFF add esp, 0x14
    W32(c.esi, c.eax);  // 0061CF02 mov [esi], eax
    CallAt(c, 0x0011E570, 0x0061CF09);  // 0061CF04 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0061CF09 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0061CF0C lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.edi);  // 0061CF10 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0061CF19);  // 0061CF14 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0061CF19 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0061CF1E mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x960u);  // 0061CF24 mov eax, [eax+0x960]
    Push(c, c.ecx);  // 0061CF2A push ecx
    Push(c, c.eax);  // 0061CF2B push eax
    CallAt(c, R32(0x92268Cu), 0x0061CF32);  // 0061CF2C call [0x0092268C]
    c.esp = c.esp + 0x8u;  // 0061CF32 add esp, 0x08
    Push(c, 0x7F96C0u);  // 0061CF35 push 0x7F96C0
    c.ecx = c.esp + 0x18u;  // 0061CF3A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0061CF43);  // 0061CF3E call 0x0011EB50
    c.esi = R32(0x921F04u);  // 0061CF43 mov esi, [0x00921F04]
    Push(c, c.ecx);  // 0061CF49 push ecx
    c.eax = c.esp + 0x18u;  // 0061CF4A lea eax, [esp+0x18]
    c.ecx = c.esp;  // 0061CF4E mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0061CF50 mov [esp+0x14], esp
    Push(c, c.eax);  // 0061CF54 push eax
    W32(c.esp + 0x58u, 0x7u);  // 0061CF55 mov dword ptr [esp+0x58], 0x07
    c.esi = c.esi + 0x960u;  // 0061CF5D add esi, 0x960
    CallAt(c, 0x0011D5E0, 0x0061CF68);  // 0061CF63 call 0x0011D5E0
    c.ecx = R32(c.esi);  // 0061CF68 mov ecx, [esi]
    Push(c, c.ecx);  // 0061CF6A push ecx
    CallAt(c, R32(0x922C44u), 0x0061CF71);  // 0061CF6B call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0061CF71 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0061CF74 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.edi);  // 0061CF78 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0061CF81);  // 0061CF7C call 0x0011D640
    c.ecx = R32(c.esp + 0x48u);  // 0061CF81 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 0061CF85 pop edi
    W32(c.fs_base, c.ecx);  // 0061CF86 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0061CF8D pop esi
    c.esp = c.esp + 0x4Cu;  // 0061CF8E add esp, 0x4C
    return Ret(c);  // 0061CF91 ret
}

// BroLvl_pianlupo_Event5Mangin (00621050): calls the script interface's GScr_GetEntArray ("ev5_mangin_org"), BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0, the script interface's ScrEnt_GetAngles ("Trigger_Mangin"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, the script interface's GScr_PlaySoundWithNotify ("PIA_E05L25_MAN_ManginSir"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("PIA_E05L26_HAW_LetsGetYou"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("PIA_E05L30_MED_Illstayher"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("PIA_E06L01_HAW_LetsGoMove"), Scr_WaitTill, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x54E3B2B6, 0xD43E19BD, 0x47ABDDB2); sets to 1 the byte +0x70 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_Event5Mangin(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00621050 push 0xFFFFFFFF
    Push(c, 0x354E82u);  // 00621052 push 0x354E82
    c.eax = R32(c.fs_base);  // 00621057 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062105D push eax
    W32(c.fs_base, c.esp);  // 0062105E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 00621065 sub esp, 0x44
    Push(c, c.ebx);  // 00621068 push ebx
    Push(c, c.ebp);  // 00621069 push ebp
    Push(c, c.esi);  // 0062106A push esi
    Push(c, c.edi);  // 0062106B push edi
    Push(c, 0x0u);  // 0062106C push 0x00
    c.ecx = c.esp + 0x14u;  // 0062106E lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x00621077);  // 00621072 call 0x0011D5D0
    Push(c, 0x81055Cu);  // 00621077 push 0x81055C
    c.ecx = c.esp + 0x18u;  // 0062107C lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, 0x0u);  // 00621080 mov dword ptr [esp+0x60], 0x00
    CallAt(c, 0x0011EB50, 0x0062108D);  // 00621088 call 0x0011EB50
    Push(c, 0x0u);  // 0062108D push 0x00
    Push(c, 0x0u);  // 0062108F push 0x00
    Push(c, 0x0u);  // 00621091 push 0x00
    c.eax = c.esp + 0x20u;  // 00621093 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00621097 push 0xD786B4C
    Push(c, c.eax);  // 0062109C push eax
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 0062109D mov byte ptr [esp+0x70], 0x01
    CallAt(c, R32(0x9221C4u), 0x006210A8);  // 006210A2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006210A8 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006210AB lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006210AF mov esi, eax
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 006210B1 mov byte ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011D640, 0x006210BB);  // 006210B6 call 0x0011D640
    c.edi = R32(c.esp + 0x64u);  // 006210BB mov edi, [esp+0x64]
    c.ebp = 0x54E3B2B6u;  // 006210BF mov ebp, 0x54E3B2B6
loc_006210C4:
    c.ecx = c.esp + 0x10u;  // 006210C4 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006210C8 push ecx
    Push(c, c.ebp);  // 006210C9 push ebp
    Push(c, c.ecx);  // 006210CA push ecx
    c.eax = c.esp;  // 006210CB mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006210CD mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 006210D1 mov [eax], edi
    CallAt(c, 0x004B14F0, 0x006210D8);  // 006210D3 call 0x004B14F0
    c.eax = R32(c.esp + 0x1Cu);  // 006210D8 mov eax, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 006210DC add esp, 0x0C
    if (c.eax == 0) goto loc_006210C4;  // 006210E1 jz 0x006210C4
    c.edx = c.esp + 0x10u;  // 006210E3 lea edx, [esp+0x10]
    Push(c, 0x81054Cu);  // 006210E7 push 0x81054C
    Push(c, c.edx);  // 006210EC push edx
    CallAt(c, 0x0011D7C0, 0x006210F2);  // 006210ED call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006210F2 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006210C4;  // 006210F7 jz 0x006210C4
    c.eax = c.esp + 0x3Cu;  // 006210F9 lea eax, [esp+0x3C]
    Push(c, c.esi);  // 006210FD push esi
    Push(c, c.eax);  // 006210FE push eax
    CallAt(c, R32(0x922BA0u), 0x00621105);  // 006210FF call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00621105 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 00621107 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0062110B mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 0062110E mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 00621112 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x50u;  // 00621115 lea ecx, [esp+0x50]
    Push(c, c.esi);  // 00621119 push esi
    Push(c, c.ecx);  // 0062111A push ecx
    W32(c.esp + 0x3Cu, c.eax);  // 0062111B mov [esp+0x3C], eax
    CallAt(c, R32(0x922B20u), 0x00621125);  // 0062111F call [0x00922B20]
    c.edx = R32(c.eax);  // 00621125 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 00621127 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 0062112B mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 0062112E mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 00621132 mov edx, [eax+0x08]
    c.ecx = R32(0x8C9FB0u);  // 00621135 mov ecx, [0x008C9FB0]
    c.eax = R32(0x921F04u);  // 0062113B mov eax, [0x00921F04]
    Push(c, c.ecx);  // 00621140 push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 00621141 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x95Cu);  // 00621145 mov eax, [eax+0x95C]
    c.edx = c.esp + 0x38u;  // 0062114B lea edx, [esp+0x38]
    Push(c, c.edx);  // 0062114F push edx
    c.ecx = c.esp + 0x48u;  // 00621150 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00621154 push ecx
    Push(c, 0x54E3B2B6u);  // 00621155 push 0x54E3B2B6
    Push(c, c.eax);  // 0062115A push eax
    CallAt(c, R32(0x9224C0u), 0x00621161);  // 0062115B call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00621161 add esp, 0x24
    Push(c, 0x810530u);  // 00621164 push 0x810530
    c.ecx = c.esp + 0x68u;  // 00621169 lea ecx, [esp+0x68]
    CallAt(c, 0x0011EB50, 0x00621172);  // 0062116D call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00621172 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 00621178 mov eax, [edx+0x95C]
    Push(c, 0x0u);  // 0062117E push 0x00
    Push(c, 0xD43E19BDu);  // 00621180 push 0xD43E19BD
    c.ecx = c.esp + 0x6Cu;  // 00621185 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 00621189 push ecx
    Push(c, c.eax);  // 0062118A push eax
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 0062118B mov byte ptr [esp+0x6C], 0x02
    CallAt(c, R32(0x92220Cu), 0x00621196);  // 00621190 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00621196 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.ecx = c.esp + 0x64u;  // 0062119C lea ecx, [esp+0x64]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006211A0 setnz bl
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 006211A3 mov byte ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011D640, 0x006211AD);  // 006211A8 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006211AF jz 0x006211D4
        c.edx = R32(0x921F04u);  // 006211B1 mov edx, [0x00921F04]
        c.eax = 0xD43E19BDu;  // 006211B7 mov eax, 0xD43E19BD
        Push(c, c.eax);  // 006211BC push eax
        Push(c, c.ecx);  // 006211BD push ecx
        c.ecx = R32(c.edx + 0x95Cu);  // 006211BE mov ecx, [edx+0x95C]
        c.eax = c.esp;  // 006211C4 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 006211C6 mov [esp+0x28], esp
        W32(c.eax, c.ecx);  // 006211CA mov [eax], ecx
        CallAt(c, 0x0011E570, 0x006211D1);  // 006211CC call 0x0011E570
        c.esp = c.esp + 0x8u;  // 006211D1 add esp, 0x08
    }
    Push(c, 0x810514u);  // 006211D4 push 0x810514
    c.ecx = c.esp + 0x18u;  // 006211D9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006211E2);  // 006211DD call 0x0011EB50
    c.edx = R32(0x921F04u);  // 006211E2 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 006211E8 mov eax, [edx+0x880]
    Push(c, 0x0u);  // 006211EE push 0x00
    Push(c, 0xD43E19BDu);  // 006211F0 push 0xD43E19BD
    c.ecx = c.esp + 0x1Cu;  // 006211F5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006211F9 push ecx
    Push(c, c.eax);  // 006211FA push eax
    W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 006211FB mov byte ptr [esp+0x6C], 0x03
    CallAt(c, R32(0x92220Cu), 0x00621206);  // 00621200 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00621206 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.ecx = c.esp + 0x14u;  // 0062120C lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00621210 setnz bl
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 00621213 mov byte ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011D640, 0x0062121D);  // 00621218 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0062121F jz 0x00621244
        c.edx = R32(0x921F04u);  // 00621221 mov edx, [0x00921F04]
        c.eax = 0xD43E19BDu;  // 00621227 mov eax, 0xD43E19BD
        Push(c, c.eax);  // 0062122C push eax
        Push(c, c.ecx);  // 0062122D push ecx
        c.ecx = R32(c.edx + 0x880u);  // 0062122E mov ecx, [edx+0x880]
        c.eax = c.esp;  // 00621234 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 00621236 mov [esp+0x28], esp
        W32(c.eax, c.ecx);  // 0062123A mov [eax], ecx
        CallAt(c, 0x0011E570, 0x00621241);  // 0062123C call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00621241 add esp, 0x08
    }
    Push(c, 0x8104F8u);  // 00621244 push 0x8104F8
    c.ecx = c.esp + 0x1Cu;  // 00621249 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00621252);  // 0062124D call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00621252 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x958u);  // 00621258 mov eax, [edx+0x958]
    Push(c, 0x0u);  // 0062125E push 0x00
    Push(c, 0xD43E19BDu);  // 00621260 push 0xD43E19BD
    c.ecx = c.esp + 0x20u;  // 00621265 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00621269 push ecx
    Push(c, c.eax);  // 0062126A push eax
    W8(c.esp + 0x6Cu, uint8_t(0x4u));  // 0062126B mov byte ptr [esp+0x6C], 0x04
    CallAt(c, R32(0x92220Cu), 0x00621276);  // 00621270 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00621276 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.ecx = c.esp + 0x18u;  // 0062127C lea ecx, [esp+0x18]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00621280 setnz bl
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 00621283 mov byte ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011D640, 0x0062128D);  // 00621288 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0062128F jz 0x006212B4
        c.edx = R32(0x921F04u);  // 00621291 mov edx, [0x00921F04]
        c.eax = 0xD43E19BDu;  // 00621297 mov eax, 0xD43E19BD
        Push(c, c.eax);  // 0062129C push eax
        Push(c, c.ecx);  // 0062129D push ecx
        c.ecx = R32(c.edx + 0x958u);  // 0062129E mov ecx, [edx+0x958]
        c.eax = c.esp;  // 006212A4 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 006212A6 mov [esp+0x28], esp
        W32(c.eax, c.ecx);  // 006212AA mov [eax], ecx
        CallAt(c, 0x0011E570, 0x006212B1);  // 006212AC call 0x0011E570
        c.esp = c.esp + 0x8u;  // 006212B1 add esp, 0x08
    }
    Push(c, 0x8104DCu);  // 006212B4 push 0x8104DC
    c.ecx = c.esp + 0x20u;  // 006212B9 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006212C2);  // 006212BD call 0x0011EB50
    c.edx = R32(0x921F04u);  // 006212C2 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 006212C8 mov eax, [edx+0x880]
    Push(c, 0x0u);  // 006212CE push 0x00
    Push(c, 0xD43E19BDu);  // 006212D0 push 0xD43E19BD
    c.ecx = c.esp + 0x24u;  // 006212D5 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006212D9 push ecx
    Push(c, c.eax);  // 006212DA push eax
    W8(c.esp + 0x6Cu, uint8_t(0x5u));  // 006212DB mov byte ptr [esp+0x6C], 0x05
    CallAt(c, R32(0x92220Cu), 0x006212E6);  // 006212E0 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006212E6 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.ecx = c.esp + 0x1Cu;  // 006212EC lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006212F0 setnz bl
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 006212F3 mov byte ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011D640, 0x006212FD);  // 006212F8 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006212FF jz 0x00621324
        c.edx = R32(0x921F04u);  // 00621301 mov edx, [0x00921F04]
        c.eax = 0xD43E19BDu;  // 00621307 mov eax, 0xD43E19BD
        Push(c, c.eax);  // 0062130C push eax
        Push(c, c.ecx);  // 0062130D push ecx
        c.ecx = R32(c.edx + 0x880u);  // 0062130E mov ecx, [edx+0x880]
        c.eax = c.esp;  // 00621314 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 00621316 mov [esp+0x28], esp
        W32(c.eax, c.ecx);  // 0062131A mov [eax], ecx
        CallAt(c, 0x0011E570, 0x00621321);  // 0062131C call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00621321 add esp, 0x08
    }
    c.eax = R32(0x921F04u);  // 00621324 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0062132B jz 0x00621332
        c.eax = c.eax + 0x4u;  // 0062132D add eax, 0x04
        goto loc_00621334;  // 00621330 jmp 0x00621334
    }
    c.eax = 0u;  // 00621332 xor eax, eax
loc_00621334:
    c.edx = R32(c.eax);  // 00621334 mov edx, [eax]
    Push(c, 0x47ABDDB2u);  // 00621336 push 0x47ABDDB2
    Push(c, c.edx);  // 0062133B push edx
    CallAt(c, R32(0x9221A4u), 0x00621342);  // 0062133C call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00621342 add esp, 0x08
    goto loc_006210C4;  // 00621345 jmp 0x006210C4
}

// BroLvl_pianlupo_ShootingDrones (00624E90): calls the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, DynArray_PushBack, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's Scr_EntSetModel ("c_1stInfsic_01"), the script interface's GScr_DetachEx ("tag_weapon_right", "worldmodel_m1"), the script interface's GScr_UseAnimTree ("piano_lupo_shooting_drones"), the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, ScrWait_NotifyName ("movedone"), the script interface's ScrEnt_GetOrigin, BroLvl_pianlupo_LocationalTraceSurface, the script interface's GScr_MoveTo, ScrWait_NotifyName ("movedone"), the script interface's GScr_Unlink, the script interface's GScr_Delete, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_pianlupo_ShootingDrones(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00624E90 push 0xFFFFFFFF
    Push(c, 0x3551D6u);  // 00624E92 push 0x3551D6
    c.eax = R32(c.fs_base);  // 00624E97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00624E9D push eax
    W32(c.fs_base, c.esp);  // 00624E9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 00624EA5 sub esp, 0x2C
    Push(c, c.ebp);  // 00624EA8 push ebp
    Push(c, c.esi);  // 00624EA9 push esi
    Push(c, c.edi);  // 00624EAA push edi
    Push(c, 0x83AB98u);  // 00624EAB push 0x83AB98
    c.ecx = c.esp + 0x10u;  // 00624EB0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00624EB9);  // 00624EB4 call 0x0011EB50
    c.edi = R32(c.esp + 0x48u);  // 00624EB9 mov edi, [esp+0x48]
    c.eax = c.esp + 0x2Cu;  // 00624EBD lea eax, [esp+0x2C]
    Push(c, c.edi);  // 00624EC1 push edi
    Push(c, c.eax);  // 00624EC2 push eax
    W32(c.esp + 0x48u, 0x0u);  // 00624EC3 mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x922B20u), 0x00624ED1);  // 00624ECB call [0x00922B20]
    c.ecx = R32(c.eax);  // 00624ED1 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 00624ED3 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00624ED7 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 00624EDA mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 00624EDE mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00624EE1 push 0x00
    c.ecx = c.esp + 0x20u;  // 00624EE3 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00624EE7 push ecx
    c.edx = c.esp + 0x1Cu;  // 00624EE8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00624EEC push edx
    W32(c.esp + 0x30u, c.eax);  // 00624EED mov [esp+0x30], eax
    CallAt(c, R32(0x9222F0u), 0x00624EF7);  // 00624EF1 call [0x009222F0]
    c.esi = c.eax;  // 00624EF7 mov esi, eax
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00624EF9 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00624EFC add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00624EFF lea ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.esi);  // 00624F03 mov [esp+0x10], esi
    W32(c.esp + 0x40u, c.ebp);  // 00624F07 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x00624F10);  // 00624F0B call 0x0011D640
    c.ecx = R32(0x921F04u);  // 00624F10 mov ecx, [0x00921F04]
    c.eax = c.esp + 0x10u;  // 00624F16 lea eax, [esp+0x10]
    c.ecx = c.ecx + 0x968u;  // 00624F1A add ecx, 0x968
    Push(c, c.eax);  // 00624F20 push eax
    CallAt(c, 0x00015B50, 0x00624F26);  // 00624F21 call 0x00015B50
    c.ecx = c.esp + 0x2Cu;  // 00624F26 lea ecx, [esp+0x2C]
    Push(c, c.edi);  // 00624F2A push edi
    Push(c, c.ecx);  // 00624F2B push ecx
    CallAt(c, R32(0x922BA0u), 0x00624F32);  // 00624F2C call [0x00922BA0]
    Push(c, c.ecx);  // 00624F32 push ecx
    c.ecx = R32(c.eax);  // 00624F33 mov ecx, [eax]
    c.edx = c.esp;  // 00624F35 mov edx, esp
    W32(c.edx, c.ecx);  // 00624F37 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00624F39 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00624F3C mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 00624F3F mov [edx+0x04], ecx
    Push(c, c.esi);  // 00624F42 push esi
    W32(c.edx + 0x8u, c.eax);  // 00624F43 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x00624F4C);  // 00624F46 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 00624F4C add esp, 0x10
    Push(c, 0x80CFF4u);  // 00624F4F push 0x80CFF4
    c.ecx = c.esp + 0x10u;  // 00624F54 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00624F5D);  // 00624F58 call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 00624F5D lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00624F61 push ecx
    Push(c, c.esi);  // 00624F62 push esi
    W32(c.esp + 0x48u, 0x1u);  // 00624F63 mov dword ptr [esp+0x48], 0x01
    CallAt(c, R32(0x922674u), 0x00624F71);  // 00624F6B call [0x00922674]
    c.esp = c.esp + 0x8u;  // 00624F71 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00624F74 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.ebp);  // 00624F78 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x00624F81);  // 00624F7C call 0x0011D640
    Push(c, 0x831E14u);  // 00624F81 push 0x831E14
    c.ecx = c.esp + 0x14u;  // 00624F86 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00624F8F);  // 00624F8A call 0x0011EB50
    Push(c, 0x7F8584u);  // 00624F8F push 0x7F8584
    c.ecx = c.esp + 0x10u;  // 00624F94 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, 0x2u);  // 00624F98 mov dword ptr [esp+0x44], 0x02
    CallAt(c, 0x0011EB50, 0x00624FA5);  // 00624FA0 call 0x0011EB50
    Push(c, 0x0u);  // 00624FA5 push 0x00
    c.edx = c.esp + 0x14u;  // 00624FA7 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00624FAB push edx
    c.eax = c.esp + 0x14u;  // 00624FAC lea eax, [esp+0x14]
    Push(c, c.eax);  // 00624FB0 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 00624FB1 mov byte ptr [esp+0x4C], 0x03
    Push(c, c.esi);  // 00624FB6 push esi
    CallAt(c, R32(0x9224D0u), 0x00624FBD);  // 00624FB7 call [0x009224D0]
    c.esp = c.esp + 0x10u;  // 00624FBD add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00624FC0 lea ecx, [esp+0x0C]
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 00624FC4 mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0011D640, 0x00624FCE);  // 00624FC9 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00624FCE lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 00624FD2 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x00624FDB);  // 00624FD6 call 0x0011D640
    Push(c, 0x80E454u);  // 00624FDB push 0x80E454
    c.ecx = c.esp + 0x14u;  // 00624FE0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00624FE9);  // 00624FE4 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 00624FE9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00624FED push ecx
    Push(c, c.esi);  // 00624FEE push esi
    W32(c.esp + 0x48u, 0x4u);  // 00624FEF mov dword ptr [esp+0x48], 0x04
    CallAt(c, R32(0x9225F0u), 0x00624FFD);  // 00624FF7 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 00624FFD add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00625000 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 00625004 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x0062500D);  // 00625008 call 0x0011D640
    Push(c, 0x83AB88u);  // 0062500D push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00625012 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0062501B);  // 00625016 call 0x0011EB50
    c.edx = c.esp + 0x2Cu;  // 0062501B lea edx, [esp+0x2C]
    Push(c, c.esi);  // 0062501F push esi
    Push(c, c.edx);  // 00625020 push edx
    W32(c.esp + 0x48u, 0x5u);  // 00625021 mov dword ptr [esp+0x48], 0x05
    CallAt(c, R32(0x922B20u), 0x0062502F);  // 00625029 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0062502F mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 00625031 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00625035 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 00625038 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 0062503C mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0062503F push 0x00
    c.ecx = c.esp + 0x20u;  // 00625041 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00625045 push ecx
    c.edx = c.esp + 0x20u;  // 00625046 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0062504A push edx
    W32(c.esp + 0x30u, c.eax);  // 0062504B mov [esp+0x30], eax
    CallAt(c, R32(0x9222F0u), 0x00625055);  // 0062504F call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00625055 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00625058 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0062505C mov edi, eax
    W32(c.esp + 0x40u, c.ebp);  // 0062505E mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x00625067);  // 00625062 call 0x0011D640
    Push(c, c.edi);  // 00625067 push edi
    Push(c, c.esi);  // 00625068 push esi
    CallAt(c, R32(0x9224FCu), 0x0062506F);  // 00625069 call [0x009224FC]
    c.eax = c.esp + 0x34u;  // 0062506F lea eax, [esp+0x34]
    Push(c, c.esi);  // 00625073 push esi
    Push(c, c.eax);  // 00625074 push eax
    CallAt(c, R32(0x922B20u), 0x0062507B);  // 00625075 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0062507B mov ecx, [eax]
    Push(c, 0x0u);  // 0062507D push 0x00
    W32(c.esp + 0x28u, c.ecx);  // 0062507F mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 00625083 mov edx, [eax+0x04]
    Push(c, 0x0u);  // 00625086 push 0x00
    Push(c, 0x3F000000u);  // 00625088 push 0x3F000000
    c.ecx = c.esp + 0x30u;  // 0062508D lea ecx, [esp+0x30]
    W32(c.esp + 0x34u, c.edx);  // 00625091 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 00625095 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00625098 push ecx
    Push(c, c.edi);  // 00625099 push edi
    W32(c.esp + 0x40u, c.eax);  // 0062509A mov [esp+0x40], eax
    CallAt(c, R32(0x922794u), 0x006250A4);  // 0062509E call [0x00922794]
    c.esp = c.esp + 0x24u;  // 006250A4 add esp, 0x24
    Push(c, 0x83AC7Cu);  // 006250A7 push 0x83AC7C
    Push(c, c.ecx);  // 006250AC push ecx
    c.eax = c.esp;  // 006250AD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006250AF mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 006250B3 mov [eax], edi
    CallAt(c, 0x0011E750, 0x006250BA);  // 006250B5 call 0x0011E750
    c.edx = c.esp + 0x34u;  // 006250BA lea edx, [esp+0x34]
    Push(c, c.edi);  // 006250BE push edi
    Push(c, c.edx);  // 006250BF push edx
    CallAt(c, R32(0x922B20u), 0x006250C6);  // 006250C0 call [0x00922B20]
    c.edx = R32(c.eax);  // 006250C6 mov edx, [eax]
    c.esp = c.esp + 0x4u;  // 006250C8 add esp, 0x04
    c.ecx = c.esp;  // 006250CB mov ecx, esp
    W32(c.ecx, c.edx);  // 006250CD mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 006250CF mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006250D2 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 006250D5 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 006250D8 mov [ecx+0x08], eax
    c.ecx = c.esp + 0x2Cu;  // 006250DB lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006250DF push ecx
    CallAt(c, 0x00611670, 0x006250E5);  // 006250E0 call 0x00611670
    Push(c, 0x0u);  // 006250E5 push 0x00
    Push(c, 0x0u);  // 006250E7 push 0x00
    Push(c, 0x3F000000u);  // 006250E9 push 0x3F000000
    c.edx = c.esp + 0x3Cu;  // 006250EE lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006250F2 push edx
    Push(c, c.edi);  // 006250F3 push edi
    CallAt(c, R32(0x922794u), 0x006250FA);  // 006250F4 call [0x00922794]
    c.esp = c.esp + 0x24u;  // 006250FA add esp, 0x24
    Push(c, 0x83AC7Cu);  // 006250FD push 0x83AC7C
    Push(c, c.ecx);  // 00625102 push ecx
    c.eax = c.esp;  // 00625103 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00625105 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 00625109 mov [eax], edi
    CallAt(c, 0x0011E750, 0x00625110);  // 0062510B call 0x0011E750
    Push(c, c.esi);  // 00625110 push esi
    CallAt(c, R32(0x92250Cu), 0x00625117);  // 00625111 call [0x0092250C]
    Push(c, c.edi);  // 00625117 push edi
    CallAt(c, R32(0x922540u), 0x0062511E);  // 00625118 call [0x00922540]
    Push(c, 0xCu);  // 0062511E push 0x0C
    CallAt(c, R32(0x922928u), 0x00625126);  // 00625120 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 00625126 add esp, 0x14
    if (c.eax != 0) {  // 0062512B jz 0x0062513F
        W32(c.eax, 0x7F5BA0u);  // 0062512D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x607330u);  // 00625133 mov dword ptr [eax+0x04], 0x607330
        W32(c.eax + 0x8u, c.esi);  // 0062513A mov [eax+0x08], esi
        goto loc_00625141;  // 0062513D jmp 0x00625141
    }
    c.eax = 0u;  // 0062513F xor eax, eax
loc_00625141:
    Push(c, 0x0u);  // 00625141 push 0x00
    Push(c, c.eax);  // 00625143 push eax
    Push(c, c.esi);  // 00625144 push esi
    Push(c, 0x0u);  // 00625145 push 0x00
    Push(c, 0x0u);  // 00625147 push 0x00
    Push(c, 0x0u);  // 00625149 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00625151);  // 0062514B call [0x0092216C]
    Push(c, 0xCu);  // 00625151 push 0x0C
    CallAt(c, R32(0x922928u), 0x00625159);  // 00625153 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00625159 add esp, 0x1C
    if (c.eax != 0) {  // 0062515E jz 0x00625172
        W32(c.eax, 0x7F5BA0u);  // 00625160 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x618DD0u);  // 00625166 mov dword ptr [eax+0x04], 0x618DD0
        W32(c.eax + 0x8u, c.esi);  // 0062516D mov [eax+0x08], esi
        goto loc_00625174;  // 00625170 jmp 0x00625174
    }
    c.eax = 0u;  // 00625172 xor eax, eax
loc_00625174:
    Push(c, 0x0u);  // 00625174 push 0x00
    Push(c, c.eax);  // 00625176 push eax
    Push(c, c.esi);  // 00625177 push esi
    Push(c, 0x0u);  // 00625178 push 0x00
    Push(c, 0x0u);  // 0062517A push 0x00
    Push(c, 0x0u);  // 0062517C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00625184);  // 0062517E call [0x0092216C]
    c.ecx = R32(c.esp + 0x50u);  // 00625184 mov ecx, [esp+0x50]
    c.esp = c.esp + 0x18u;  // 00625188 add esp, 0x18
    c.edi = Pop(c);  // 0062518B pop edi
    c.esi = Pop(c);  // 0062518C pop esi
    W32(c.fs_base, c.ecx);  // 0062518D mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00625194 pop ebp
    c.esp = c.esp + 0x38u;  // 00625195 add esp, 0x38
    return Ret(c);  // 00625198 ret
}

// Bro_pianlupo__event5_entry_spawn (0062A4B0): calls the script interface's GScr_GetEntArray ("ev5_ruins_entry_trig"), Scr_HashName ("piano_lupo::event5_entry_spawn"), the script interface's GScr_GetEntVar, the script interface's GScr_PlaySoundWithNotify ("SQD_DEN_ENE_02_EnemySight"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_GetEntArray ("ev5_ruins_entry"), DynArray_Resize, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_7e4, the script interface's GScr_GetEntArray ("ev5_ruins_entry_trig"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free (notify hashes 0xFFFFFFFF, 0xE2A210CF, 0xDFC7F884, 0x40800000, 0x461C4000); in an SEH frame, its script strings released
void Bro_pianlupo__event5_entry_spawn(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0062A4B0 push 0xFFFFFFFF
    Push(c, 0x355821u);  // 0062A4B2 push 0x355821
    c.eax = R32(c.fs_base);  // 0062A4B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062A4BD push eax
    W32(c.fs_base, c.esp);  // 0062A4BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0062A4C5 sub esp, 0x18
    Push(c, c.ebp);  // 0062A4C8 push ebp
    Push(c, c.esi);  // 0062A4C9 push esi
    Push(c, c.edi);  // 0062A4CA push edi
    Push(c, 0x810CCCu);  // 0062A4CB push 0x810CCC
    c.ecx = c.esp + 0x10u;  // 0062A4D0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0062A4D9);  // 0062A4D4 call 0x0011EB50
    c.ebp = 0u;  // 0062A4D9 xor ebp, ebp
    Push(c, c.ebp);  // 0062A4DB push ebp
    Push(c, c.ebp);  // 0062A4DC push ebp
    Push(c, c.ebp);  // 0062A4DD push ebp
    c.eax = c.esp + 0x18u;  // 0062A4DE lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0062A4E2 push 0xD786B4C
    Push(c, c.eax);  // 0062A4E7 push eax
    W32(c.esp + 0x40u, c.ebp);  // 0062A4E8 mov [esp+0x40], ebp
    CallAt(c, R32(0x9221C4u), 0x0062A4F2);  // 0062A4EC call [0x009221C4]
    c.ecx = c.esp + 0x28u;  // 0062A4F2 lea ecx, [esp+0x28]
    Push(c, 0x810CACu);  // 0062A4F6 push 0x810CAC
    Push(c, c.ecx);  // 0062A4FB push ecx
    c.esi = c.eax;  // 0062A4FC mov esi, eax
    CallAt(c, 0x0011D890, 0x0062A503);  // 0062A4FE call 0x0011D890
    c.eax = R32(c.eax);  // 0062A503 mov eax, [eax]
    Push(c, c.eax);  // 0062A505 push eax
    Push(c, 0xE2A210CFu);  // 0062A506 push 0xE2A210CF
    Push(c, c.esi);  // 0062A50B push esi
    CallAt(c, R32(0x9221C0u), 0x0062A512);  // 0062A50C call [0x009221C0]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0062A512 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x28u;  // 0062A515 add esp, 0x28
    c.ecx = c.esp + 0xCu;  // 0062A518 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 0062A51C mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0062A525);  // 0062A520 call 0x0011D640
    Push(c, 0x810C90u);  // 0062A525 push 0x810C90
    c.ecx = c.esp + 0x10u;  // 0062A52A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0062A533);  // 0062A52E call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0062A533 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 0062A539 mov eax, [edx+0x960]
    Push(c, c.ebp);  // 0062A53F push ebp
    Push(c, c.ebp);  // 0062A540 push ebp
    c.ecx = c.esp + 0x14u;  // 0062A541 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0062A545 push ecx
    Push(c, c.eax);  // 0062A546 push eax
    W32(c.esp + 0x3Cu, 0x1u);  // 0062A547 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x92220Cu), 0x0062A555);  // 0062A54F call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0062A555 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0062A558 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.esi);  // 0062A55C mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x0062A565);  // 0062A560 call 0x0011D640
    W32(c.esp + 0x18u, c.ebp);  // 0062A565 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 0062A569 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 0062A56D mov [esp+0x20], ebp
    c.eax = R32(0x921F04u);  // 0062A571 mov eax, [0x00921F04]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x2Cu, 0x2u);  // 0062A578 mov dword ptr [esp+0x2C], 0x02
    if (ua != ub) {  // 0062A580 jz 0x0062A587
        c.eax = c.eax + 0x4u;  // 0062A582 add eax, 0x04
        goto loc_0062A589;  // 0062A585 jmp 0x0062A589
    }
    c.eax = 0u;  // 0062A587 xor eax, eax
loc_0062A589:
    c.eax = R32(c.eax);  // 0062A589 mov eax, [eax]
    Push(c, 0xDFC7F884u);  // 0062A58B push 0xDFC7F884
    Push(c, c.eax);  // 0062A590 push eax
    CallAt(c, R32(0x9221A4u), 0x0062A597);  // 0062A591 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0062A597 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0062A59C add esp, 0x08
    if (c.eax != c.ebp) {  // 0062A5A1 jz 0x0062A5A8
        c.eax = c.eax + 0x4u;  // 0062A5A3 add eax, 0x04
        goto loc_0062A5AA;  // 0062A5A6 jmp 0x0062A5AA
    }
    c.eax = 0u;  // 0062A5A8 xor eax, eax
loc_0062A5AA:
    c.esi = R32(c.eax);  // 0062A5AA mov esi, [eax]
    Push(c, 0xCu);  // 0062A5AC push 0x0C
    CallAt(c, R32(0x922928u), 0x0062A5B4);  // 0062A5AE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0062A5B4 add esp, 0x04
    if (c.eax != c.ebp) {  // 0062A5B9 jz 0x0062A5CD
        W32(c.eax, 0x7F5BA0u);  // 0062A5BB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60E4B0u);  // 0062A5C1 mov dword ptr [eax+0x04], 0x60E4B0
        W32(c.eax + 0x8u, c.esi);  // 0062A5C8 mov [eax+0x08], esi
        goto loc_0062A5CF;  // 0062A5CB jmp 0x0062A5CF
    }
    c.eax = 0u;  // 0062A5CD xor eax, eax
loc_0062A5CF:
    Push(c, c.ebp);  // 0062A5CF push ebp
    Push(c, c.eax);  // 0062A5D0 push eax
    Push(c, c.esi);  // 0062A5D1 push esi
    Push(c, c.ebp);  // 0062A5D2 push ebp
    Push(c, c.ebp);  // 0062A5D3 push ebp
    Push(c, c.ebp);  // 0062A5D4 push ebp
    CallAt(c, R32(0x92216Cu), 0x0062A5DB);  // 0062A5D5 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0062A5DB mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0062A5E0 add esp, 0x18
    if (c.eax != c.ebp) {  // 0062A5E5 jz 0x0062A5EC
        c.eax = c.eax + 0x4u;  // 0062A5E7 add eax, 0x04
        goto loc_0062A5EE;  // 0062A5EA jmp 0x0062A5EE
    }
    c.eax = 0u;  // 0062A5EC xor eax, eax
loc_0062A5EE:
    c.esi = R32(c.eax);  // 0062A5EE mov esi, [eax]
    Push(c, 0xCu);  // 0062A5F0 push 0x0C
    CallAt(c, R32(0x922928u), 0x0062A5F8);  // 0062A5F2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0062A5F8 add esp, 0x04
    if (c.eax != c.ebp) {  // 0062A5FD jz 0x0062A611
        W32(c.eax, 0x7F5BA0u);  // 0062A5FF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61FF80u);  // 0062A605 mov dword ptr [eax+0x04], 0x61FF80
        W32(c.eax + 0x8u, c.esi);  // 0062A60C mov [eax+0x08], esi
        goto loc_0062A613;  // 0062A60F jmp 0x0062A613
    }
    c.eax = 0u;  // 0062A611 xor eax, eax
loc_0062A613:
    Push(c, c.ebp);  // 0062A613 push ebp
    Push(c, c.eax);  // 0062A614 push eax
    Push(c, c.esi);  // 0062A615 push esi
    Push(c, c.ebp);  // 0062A616 push ebp
    Push(c, c.ebp);  // 0062A617 push ebp
    Push(c, c.ebp);  // 0062A618 push ebp
    CallAt(c, R32(0x92216Cu), 0x0062A61F);  // 0062A619 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0062A61F add esp, 0x18
    Push(c, 0x810C80u);  // 0062A622 push 0x810C80
    c.ecx = c.esp + 0x10u;  // 0062A627 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0062A630);  // 0062A62B call 0x0011EB50
    Push(c, c.ebp);  // 0062A630 push ebp
    c.edx = c.esp + 0x1Cu;  // 0062A631 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0062A635 push edx
    c.eax = 0xD786B4Cu;  // 0062A636 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0062A63B push eax
    c.eax = c.esp + 0x18u;  // 0062A63C lea eax, [esp+0x18]
    Push(c, c.eax);  // 0062A640 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 0062A641 mov byte ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011F5D0, 0x0062A64B);  // 0062A646 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0062A64B add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0062A64E lea ecx, [esp+0x0C]
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 0062A652 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D640, 0x0062A65C);  // 0062A657 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0062A65C mov ecx, [esp+0x20]
    c.eax = 0u;  // 0062A660 xor eax, eax
    c.edi = 0u;  // 0062A662 xor edi, edi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0062A666 setnle al
    if (c.eax == c.ebp) goto loc_0062A6E2;  // 0062A66B jz 0x0062A6E2
    c.ecx = c.ecx;  // 0062A66D lea ecx, [ecx]
loc_0062A670:
    if (c.edi < c.ecx) {  // 0062A672 jnb 0x0062A67D
        c.ecx = R32(c.esp + 0x18u);  // 0062A674 mov ecx, [esp+0x18]
        c.eax = c.ecx + c.edi * 4;  // 0062A678 lea eax, [ecx+edi*4]
        goto loc_0062A695;  // 0062A67B jmp 0x0062A695
    }
    c.eax = c.edi + 0x1u;  // 0062A67D lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 0062A680 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0062A683 push edx
    Push(c, c.eax);  // 0062A684 push eax
    c.ecx = c.esp + 0x20u;  // 0062A685 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0062A68E);  // 0062A689 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0062A68E mov eax, [esp+0x18]
    c.eax = c.eax + c.edi * 4;  // 0062A692 lea eax, [eax+edi*4]
loc_0062A695:
    c.eax = R32(c.eax);  // 0062A695 mov eax, [eax]
    Push(c, c.ebp);  // 0062A697 push ebp
    Push(c, c.eax);  // 0062A698 push eax
    CallAt(c, R32(0x922520u), 0x0062A69F);  // 0062A699 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0062A69F add esp, 0x08
    Push(c, 0x7F6000u);  // 0062A6A2 push 0x7F6000
    Push(c, c.ecx);  // 0062A6A7 push ecx
    c.esi = c.eax;  // 0062A6A8 mov esi, eax
    c.eax = c.esp;  // 0062A6AA mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0062A6AC mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0062A6B0 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0062A6B7);  // 0062A6B2 call 0x0011E750
    Push(c, 0x40800000u);  // 0062A6B7 push 0x40800000
    Push(c, c.esi);  // 0062A6BC push esi
    CallAt(c, R32(0x922DF4u), 0x0062A6C3);  // 0062A6BD call [0x00922DF4]
    Push(c, 0x461C4000u);  // 0062A6C3 push 0x461C4000
    Push(c, c.esi);  // 0062A6C8 push esi
    CallAt(c, R32(0x922D0Cu), 0x0062A6CF);  // 0062A6C9 call [0x00922D0C]
    c.ecx = R32(c.esp + 0x38u);  // 0062A6CF mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 0062A6D3 add esp, 0x18
    c.edi = c.edi + 1u;  // 0062A6D6 inc edi
    c.eax = 0u;  // 0062A6D7 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ecx)) ? 1u : 0u);  // 0062A6DB setl al
    if (c.eax != c.ebp) goto loc_0062A670;  // 0062A6E0 jnz 0x0062A670
loc_0062A6E2:
    Push(c, 0x810CCCu);  // 0062A6E2 push 0x810CCC
    c.ecx = c.esp + 0x14u;  // 0062A6E7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0062A6F0);  // 0062A6EB call 0x0011EB50
    Push(c, c.ebp);  // 0062A6F0 push ebp
    Push(c, c.ebp);  // 0062A6F1 push ebp
    Push(c, c.ebp);  // 0062A6F2 push ebp
    c.ecx = c.esp + 0x1Cu;  // 0062A6F3 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0062A6F7 push 0xD786B4C
    Push(c, c.ecx);  // 0062A6FC push ecx
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 0062A6FD mov byte ptr [esp+0x40], 0x04
    CallAt(c, R32(0x9221C4u), 0x0062A708);  // 0062A702 call [0x009221C4]
    Push(c, 0xCu);  // 0062A708 push 0x0C
    c.esi = c.eax;  // 0062A70A mov esi, eax
    CallAt(c, R32(0x922928u), 0x0062A712);  // 0062A70C call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0062A712 add esp, 0x18
    if (c.eax != c.ebp) {  // 0062A717 jz 0x0062A72B
        W32(c.eax, 0x7F5BA0u);  // 0062A719 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 0062A71F mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 0062A726 mov [eax+0x08], esi
        goto loc_0062A72D;  // 0062A729 jmp 0x0062A72D
    }
    c.eax = 0u;  // 0062A72B xor eax, eax
loc_0062A72D:
    Push(c, c.ebp);  // 0062A72D push ebp
    Push(c, c.eax);  // 0062A72E push eax
    Push(c, c.esi);  // 0062A72F push esi
    Push(c, c.ebp);  // 0062A730 push ebp
    Push(c, c.ebp);  // 0062A731 push ebp
    Push(c, c.ebp);  // 0062A732 push ebp
    CallAt(c, R32(0x92216Cu), 0x0062A739);  // 0062A733 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0062A739 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0062A73C lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 0062A740 mov byte ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D640, 0x0062A74A);  // 0062A745 call 0x0011D640
    c.eax = R32(c.esp + 0x18u);  // 0062A74A mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0062A750 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != ub) {  // 0062A758 jz 0x0062A763
        Push(c, c.eax);  // 0062A75A push eax
        CallAt(c, 0x002F5E10, 0x0062A760);  // 0062A75B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0062A760 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 0062A763 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 0062A767 pop edi
    c.esi = Pop(c);  // 0062A768 pop esi
    W32(c.fs_base, c.ecx);  // 0062A769 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0062A770 pop ebp
    c.esp = c.esp + 0x24u;  // 0062A771 add esp, 0x24
    return Ret(c);  // 0062A774 ret
}

// BroLvl_pianlupo_Event5RoadDrones1 (0062FCB0): calls the script interface's GScr_GetEntArray ("ev5_road_drones1"), Scr_HashName ("piano_lupo::event5_road_drones1"), the script interface's GScr_GetEntVar, Scr_GetEntArray ("ev2_running_drones1", "event5_hill_drones"), Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, Scr_StartThread_ent_str_PROLOGUE, Scr_Wait, the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("ev5_road_drones1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free (notify hashes 0xFFFFFFFF, 0xE2A210CF, 0x42820000, 0x41200000, 0x8D6E0F41); threads of BroScr_DronePathsStartAllCall_6, BroScr_NotifyEntsByTargetname; in an SEH frame, its script strings released
void BroLvl_pianlupo_Event5RoadDrones1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0062FCB0 push 0xFFFFFFFF
    Push(c, 0x355DC5u);  // 0062FCB2 push 0x355DC5
    c.eax = R32(c.fs_base);  // 0062FCB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062FCBD push eax
    W32(c.fs_base, c.esp);  // 0062FCBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0062FCC5 sub esp, 0x28
    Push(c, c.ebx);  // 0062FCC8 push ebx
    Push(c, c.esi);  // 0062FCC9 push esi
    Push(c, c.edi);  // 0062FCCA push edi
    Push(c, 0x811118u);  // 0062FCCB push 0x811118
    c.ecx = c.esp + 0x18u;  // 0062FCD0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0062FCD9);  // 0062FCD4 call 0x0011EB50
    c.edi = 0u;  // 0062FCD9 xor edi, edi
    Push(c, c.edi);  // 0062FCDB push edi
    Push(c, c.edi);  // 0062FCDC push edi
    Push(c, c.edi);  // 0062FCDD push edi
    c.eax = c.esp + 0x20u;  // 0062FCDE lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0062FCE2 push 0xD786B4C
    Push(c, c.eax);  // 0062FCE7 push eax
    W32(c.esp + 0x50u, c.edi);  // 0062FCE8 mov [esp+0x50], edi
    CallAt(c, R32(0x9221C4u), 0x0062FCF2);  // 0062FCEC call [0x009221C4]
    c.ecx = c.esp + 0x34u;  // 0062FCF2 lea ecx, [esp+0x34]
    Push(c, 0x8110F8u);  // 0062FCF6 push 0x8110F8
    Push(c, c.ecx);  // 0062FCFB push ecx
    c.esi = c.eax;  // 0062FCFC mov esi, eax
    CallAt(c, 0x0011D890, 0x0062FD03);  // 0062FCFE call 0x0011D890
    c.eax = R32(c.eax);  // 0062FD03 mov eax, [eax]
    Push(c, c.eax);  // 0062FD05 push eax
    Push(c, 0xE2A210CFu);  // 0062FD06 push 0xE2A210CF
    Push(c, c.esi);  // 0062FD0B push esi
    CallAt(c, R32(0x9221C0u), 0x0062FD12);  // 0062FD0C call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 0062FD12 add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 0062FD15 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0062FD19 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062FD26);  // 0062FD21 call 0x0011D640
    W32(c.esp + 0x28u, c.edi);  // 0062FD26 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 0062FD2A mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 0062FD2E mov [esp+0x30], edi
    c.ebx = 0x1u;  // 0062FD32 mov ebx, 0x01
    Push(c, 0x8110E4u);  // 0062FD37 push 0x8110E4
    c.ecx = c.esp + 0x14u;  // 0062FD3C lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.ebx);  // 0062FD40 mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x0062FD49);  // 0062FD44 call 0x0011EB50
    Push(c, 0x8110D0u);  // 0062FD49 push 0x8110D0
    c.ecx = c.esp + 0x20u;  // 0062FD4E lea ecx, [esp+0x20]
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 0062FD52 mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0011EB50, 0x0062FD5C);  // 0062FD57 call 0x0011EB50
    Push(c, c.edi);  // 0062FD5C push edi
    c.edx = c.esp + 0x2Cu;  // 0062FD5D lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0062FD61 push edx
    c.eax = 0xD786B4Cu;  // 0062FD62 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0062FD67 push eax
    c.eax = c.esp + 0x1Cu;  // 0062FD68 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0062FD6C push eax
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 0062FD6D mov byte ptr [esp+0x4C], 0x03
    CallAt(c, 0x0011F5D0, 0x0062FD77);  // 0062FD72 call 0x0011F5D0
    c.eax = R32(0x921F04u);  // 0062FD77 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0062FD7C add esp, 0x10
    if (c.eax != c.edi) {  // 0062FD81 jz 0x0062FD88
        c.ecx = c.eax + 0x4u;  // 0062FD83 lea ecx, [eax+0x04]
        goto loc_0062FD8A;  // 0062FD86 jmp 0x0062FD8A
    }
    c.ecx = 0u;  // 0062FD88 xor ecx, ecx
loc_0062FD8A:
    LoadSS(c, 0, R32(0x83ECD0u));  // 0062FD8A movss xmm0, dword ptr [0x0083ECD0]
    c.edx = c.esp + 0xFu;  // 0062FD92 lea edx, [esp+0x0F]
    Push(c, c.edx);  // 0062FD96 push edx
    c.eax = c.esp + 0x1Cu;  // 0062FD97 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0062FD9B push eax
    c.edx = c.esp + 0x1Cu;  // 0062FD9C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0062FDA0 push edx
    c.eax = c.esp + 0x2Cu;  // 0062FDA1 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0062FDA5 push eax
    c.edx = c.esp + 0x2Cu;  // 0062FDA6 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0062FDAA push edx
    c.eax = c.esp + 0x3Cu;  // 0062FDAB lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0062FDAF push eax
    Push(c, c.ecx);  // 0062FDB0 push ecx
    c.ecx = R32(c.ecx);  // 0062FDB1 mov ecx, [ecx]
    c.eax = c.esp;  // 0062FDB3 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0062FDB5 mov [esp+0x40], esp
    Push(c, 0x173710u);  // 0062FDB9 push 0x173710
    Push(c, c.edi);  // 0062FDBE push edi
    Push(c, c.edi);  // 0062FDBF push edi
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0062FDC0 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x7BD0C8u));  // 0062FDC6 movss xmm0, dword ptr [0x007BD0C8]
    Push(c, c.edi);  // 0062FDCE push edi
    Push(c, c.edi);  // 0062FDCF push edi
    W8(c.esp + 0x3Fu, uint8_t((c.ebx & 0xFF)));  // 0062FDD0 mov byte ptr [esp+0x3F], bl
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0062FDD4 movss [esp+0x44], xmm0
    W32(c.esp + 0x50u, c.edi);  // 0062FDDA mov [esp+0x50], edi
    W32(c.eax, c.ecx);  // 0062FDDE mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x0062FDE5);  // 0062FDE0 call 0x0045DDC0
    c.eax = R32(0x921F04u);  // 0062FDE5 mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 0062FDEA add esp, 0x30
    if (c.eax != c.edi) {  // 0062FDEF jz 0x0062FDF6
        c.eax = c.eax + 0x4u;  // 0062FDF1 add eax, 0x04
        goto loc_0062FDF8;  // 0062FDF4 jmp 0x0062FDF8
    }
    c.eax = 0u;  // 0062FDF6 xor eax, eax
loc_0062FDF8:
    c.esi = R32(c.eax);  // 0062FDF8 mov esi, [eax]
    Push(c, 0x10u);  // 0062FDFA push 0x10
    CallAt(c, R32(0x922928u), 0x0062FE02);  // 0062FDFC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0062FE02 add esp, 0x04
    if (c.eax != c.edi) {  // 0062FE07 jz 0x0062FE1E
        W32(c.eax, 0x7F4A1Cu);  // 0062FE09 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x61BED0u);  // 0062FE0F mov dword ptr [eax+0x04], 0x61BED0
        W32(c.eax + 0x8u, c.esi);  // 0062FE16 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 0062FE19 mov [eax+0x0C], ebx
        goto loc_0062FE20;  // 0062FE1C jmp 0x0062FE20
    }
    c.eax = 0u;  // 0062FE1E xor eax, eax
loc_0062FE20:
    Push(c, c.edi);  // 0062FE20 push edi
    Push(c, c.eax);  // 0062FE21 push eax
    Push(c, c.esi);  // 0062FE22 push esi
    Push(c, c.edi);  // 0062FE23 push edi
    Push(c, c.edi);  // 0062FE24 push edi
    Push(c, c.edi);  // 0062FE25 push edi
    CallAt(c, R32(0x92216Cu), 0x0062FE2C);  // 0062FE26 call [0x0092216C]
    Push(c, 0x42820000u);  // 0062FE2C push 0x42820000
    CallAt(c, 0x0011E4F0, 0x0062FE36);  // 0062FE31 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0062FE36 mov eax, [0x00921F04]
    c.esp = c.esp + 0x1Cu;  // 0062FE3B add esp, 0x1C
    if (c.eax != c.edi) {  // 0062FE40 jz 0x0062FE47
        c.ecx = c.eax + 0x4u;  // 0062FE42 lea ecx, [eax+0x04]
        goto loc_0062FE49;  // 0062FE45 jmp 0x0062FE49
    }
    c.ecx = 0u;  // 0062FE47 xor ecx, ecx
loc_0062FE49:
    c.edx = c.esp + 0x10u;  // 0062FE49 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0062FE4D push edx
    Push(c, c.ecx);  // 0062FE4E push ecx
    c.ecx = R32(c.ecx);  // 0062FE4F mov ecx, [ecx]
    c.eax = c.esp;  // 0062FE51 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0062FE53 mov [esp+0x2C], esp
    Push(c, 0x135ED0u);  // 0062FE57 push 0x135ED0
    Push(c, c.edi);  // 0062FE5C push edi
    Push(c, c.edi);  // 0062FE5D push edi
    Push(c, c.edi);  // 0062FE5E push edi
    Push(c, c.edi);  // 0062FE5F push edi
    W32(c.eax, c.ecx);  // 0062FE60 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0062FE67);  // 0062FE62 call 0x0045A7C0
    Push(c, 0x41200000u);  // 0062FE67 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x0062FE71);  // 0062FE6C call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0062FE71 mov eax, [0x00921F04]
    c.esp = c.esp + 0x20u;  // 0062FE76 add esp, 0x20
    if (c.eax != c.edi) {  // 0062FE7B jz 0x0062FE82
        c.eax = c.eax + 0x4u;  // 0062FE7D add eax, 0x04
        goto loc_0062FE84;  // 0062FE80 jmp 0x0062FE84
    }
    c.eax = 0u;  // 0062FE82 xor eax, eax
loc_0062FE84:
    c.eax = R32(c.eax);  // 0062FE84 mov eax, [eax]
    Push(c, 0x8D6E0F41u);  // 0062FE86 push 0x8D6E0F41
    Push(c, c.eax);  // 0062FE8B push eax
    CallAt(c, R32(0x9221A4u), 0x0062FE92);  // 0062FE8C call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0062FE92 add esp, 0x08
    Push(c, 0x811118u);  // 0062FE95 push 0x811118
    c.ecx = c.esp + 0x1Cu;  // 0062FE9A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0062FEA3);  // 0062FE9E call 0x0011EB50
    Push(c, c.edi);  // 0062FEA3 push edi
    Push(c, c.edi);  // 0062FEA4 push edi
    Push(c, c.edi);  // 0062FEA5 push edi
    c.edx = c.esp + 0x24u;  // 0062FEA6 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0062FEAA push 0xD786B4C
    Push(c, c.edx);  // 0062FEAF push edx
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 0062FEB0 mov byte ptr [esp+0x50], 0x04
    CallAt(c, R32(0x9221C4u), 0x0062FEBB);  // 0062FEB5 call [0x009221C4]
    Push(c, 0xCu);  // 0062FEBB push 0x0C
    c.esi = c.eax;  // 0062FEBD mov esi, eax
    CallAt(c, R32(0x922928u), 0x0062FEC5);  // 0062FEBF call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0062FEC5 add esp, 0x18
    if (c.eax != c.edi) {  // 0062FECA jz 0x0062FEDE
        W32(c.eax, 0x7F5BA0u);  // 0062FECC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 0062FED2 mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 0062FED9 mov [eax+0x08], esi
        goto loc_0062FEE0;  // 0062FEDC jmp 0x0062FEE0
    }
    c.eax = 0u;  // 0062FEDE xor eax, eax
loc_0062FEE0:
    Push(c, c.edi);  // 0062FEE0 push edi
    Push(c, c.eax);  // 0062FEE1 push eax
    Push(c, c.esi);  // 0062FEE2 push esi
    Push(c, c.edi);  // 0062FEE3 push edi
    Push(c, c.edi);  // 0062FEE4 push edi
    Push(c, c.edi);  // 0062FEE5 push edi
    CallAt(c, R32(0x92216Cu), 0x0062FEEC);  // 0062FEE6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0062FEEC add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 0062FEEF lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 0062FEF3 mov byte ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011D640, 0x0062FEFD);  // 0062FEF8 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0062FEFD lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 0062FF01 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011D640, 0x0062FF0B);  // 0062FF06 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0062FF0B lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0062FF0F mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x0062FF18);  // 0062FF13 call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 0062FF18 mov eax, [esp+0x28]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0062FF1E mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != ub) {  // 0062FF26 jz 0x0062FF31
        Push(c, c.eax);  // 0062FF28 push eax
        CallAt(c, 0x002F5E10, 0x0062FF2E);  // 0062FF29 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0062FF2E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 0062FF31 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 0062FF35 pop edi
    c.esi = Pop(c);  // 0062FF36 pop esi
    W32(c.fs_base, c.ecx);  // 0062FF37 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062FF3E pop ebx
    c.esp = c.esp + 0x34u;  // 0062FF3F add esp, 0x34
    return Ret(c);  // 0062FF42 ret
}

// BroLvl_pianlupo_Event5RoadDrones2 (0062FF50): calls the script interface's GScr_GetEntArray ("ev5_road_drones2"), Scr_HashName ("piano_lupo::event5_road_drones2"), the script interface's GScr_GetEntVar, Scr_GetEntArray ("ev2_running_drones2", "event5_hill_drones"), Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, Scr_StartThread_ent_str_PROLOGUE, Scr_Wait, the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("ev5_road_drones2"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev5_road_drones2"), the script interface's GScr_Delete, Scr_Free (notify hashes 0xFFFFFFFF, 0xE2A210CF, 0x42A00000, 0x41200000, 0x8D6E0F41); sets to 1 the bytes +0x3B, +0x38 of an object it holds (the level object for a notify); threads of BroScr_DronePathsStartAllCall_6, BroScr_NotifyEntsByTargetname; in an SEH frame, its script strings released
void BroLvl_pianlupo_Event5RoadDrones2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0062FF50 push 0xFFFFFFFF
    Push(c, 0x355DFFu);  // 0062FF52 push 0x355DFF
    c.eax = R32(c.fs_base);  // 0062FF57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062FF5D push eax
    W32(c.fs_base, c.esp);  // 0062FF5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0062FF65 sub esp, 0x28
    Push(c, c.esi);  // 0062FF68 push esi
    Push(c, c.edi);  // 0062FF69 push edi
    Push(c, 0x811160u);  // 0062FF6A push 0x811160
    c.ecx = c.esp + 0x14u;  // 0062FF6F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0062FF78);  // 0062FF73 call 0x0011EB50
    c.edi = 0u;  // 0062FF78 xor edi, edi
    Push(c, c.edi);  // 0062FF7A push edi
    Push(c, c.edi);  // 0062FF7B push edi
    Push(c, c.edi);  // 0062FF7C push edi
    c.eax = c.esp + 0x1Cu;  // 0062FF7D lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0062FF81 push 0xD786B4C
    Push(c, c.eax);  // 0062FF86 push eax
    W32(c.esp + 0x4Cu, c.edi);  // 0062FF87 mov [esp+0x4C], edi
    CallAt(c, R32(0x9221C4u), 0x0062FF91);  // 0062FF8B call [0x009221C4]
    c.ecx = c.esp + 0x30u;  // 0062FF91 lea ecx, [esp+0x30]
    Push(c, 0x811140u);  // 0062FF95 push 0x811140
    Push(c, c.ecx);  // 0062FF9A push ecx
    c.esi = c.eax;  // 0062FF9B mov esi, eax
    CallAt(c, 0x0011D890, 0x0062FFA2);  // 0062FF9D call 0x0011D890
    c.eax = R32(c.eax);  // 0062FFA2 mov eax, [eax]
    Push(c, c.eax);  // 0062FFA4 push eax
    Push(c, 0xE2A210CFu);  // 0062FFA5 push 0xE2A210CF
    Push(c, c.esi);  // 0062FFAA push esi
    CallAt(c, R32(0x9221C0u), 0x0062FFB1);  // 0062FFAB call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 0062FFB1 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 0062FFB4 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0062FFB8 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0062FFC5);  // 0062FFC0 call 0x0011D640
    W32(c.esp + 0x24u, c.edi);  // 0062FFC5 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 0062FFC9 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 0062FFCD mov [esp+0x2C], edi
    Push(c, 0x81112Cu);  // 0062FFD1 push 0x81112C
    c.ecx = c.esp + 0x10u;  // 0062FFD6 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, 0x1u);  // 0062FFDA mov dword ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011EB50, 0x0062FFE7);  // 0062FFE2 call 0x0011EB50
    Push(c, 0x8110D0u);  // 0062FFE7 push 0x8110D0
    c.ecx = c.esp + 0x1Cu;  // 0062FFEC lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 0062FFF0 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011EB50, 0x0062FFFA);  // 0062FFF5 call 0x0011EB50
    Push(c, c.edi);  // 0062FFFA push edi
    c.edx = c.esp + 0x28u;  // 0062FFFB lea edx, [esp+0x28]
    Push(c, c.edx);  // 0062FFFF push edx
    c.eax = 0xD786B4Cu;  // 00630000 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00630005 push eax
    c.eax = c.esp + 0x18u;  // 00630006 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0063000A push eax
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 0063000B mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011F5D0, 0x00630015);  // 00630010 call 0x0011F5D0
    c.eax = R32(0x921F04u);  // 00630015 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0063001A add esp, 0x10
    if (c.eax != c.edi) {  // 0063001F jz 0x00630026
        c.ecx = c.eax + 0x4u;  // 00630021 lea ecx, [eax+0x04]
        goto loc_00630028;  // 00630024 jmp 0x00630028
    }
    c.ecx = 0u;  // 00630026 xor ecx, ecx
loc_00630028:
    LoadSS(c, 0, R32(0x7BD0C8u));  // 00630028 movss xmm0, dword ptr [0x007BD0C8]
    c.edx = c.esp + 0xBu;  // 00630030 lea edx, [esp+0x0B]
    Push(c, c.edx);  // 00630034 push edx
    c.eax = c.esp + 0x18u;  // 00630035 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00630039 push eax
    c.edx = c.esp + 0x18u;  // 0063003A lea edx, [esp+0x18]
    Push(c, c.edx);  // 0063003E push edx
    c.eax = c.esp + 0x28u;  // 0063003F lea eax, [esp+0x28]
    Push(c, c.eax);  // 00630043 push eax
    c.edx = c.esp + 0x28u;  // 00630044 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00630048 push edx
    c.eax = c.esp + 0x38u;  // 00630049 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0063004D push eax
    Push(c, c.ecx);  // 0063004E push ecx
    c.ecx = R32(c.ecx);  // 0063004F mov ecx, [ecx]
    c.eax = c.esp;  // 00630051 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00630053 mov [esp+0x3C], esp
    Push(c, 0x173710u);  // 00630057 push 0x173710
    Push(c, c.edi);  // 0063005C push edi
    Push(c, c.edi);  // 0063005D push edi
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0063005E movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 00630064 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, c.edi);  // 0063006C push edi
    Push(c, c.edi);  // 0063006D push edi
    W8(c.esp + 0x3Bu, uint8_t(0x1u));  // 0063006E mov byte ptr [esp+0x3B], 0x01
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00630073 movss [esp+0x40], xmm0
    W32(c.esp + 0x4Cu, c.edi);  // 00630079 mov [esp+0x4C], edi
    W32(c.eax, c.ecx);  // 0063007D mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00630084);  // 0063007F call 0x0045DDC0
    c.eax = R32(0x921F04u);  // 00630084 mov eax, [0x00921F04]
    c.esp = c.esp + 0x30u;  // 00630089 add esp, 0x30
    if (c.eax != c.edi) {  // 0063008E jz 0x00630095
        c.eax = c.eax + 0x4u;  // 00630090 add eax, 0x04
        goto loc_00630097;  // 00630093 jmp 0x00630097
    }
    c.eax = 0u;  // 00630095 xor eax, eax
loc_00630097:
    c.esi = R32(c.eax);  // 00630097 mov esi, [eax]
    Push(c, 0x10u);  // 00630099 push 0x10
    CallAt(c, R32(0x922928u), 0x006300A1);  // 0063009B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006300A1 add esp, 0x04
    if (c.eax != c.edi) {  // 006300A6 jz 0x006300C1
        W32(c.eax, 0x7F4A1Cu);  // 006300A8 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x61BED0u);  // 006300AE mov dword ptr [eax+0x04], 0x61BED0
        W32(c.eax + 0x8u, c.esi);  // 006300B5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x2u);  // 006300B8 mov dword ptr [eax+0x0C], 0x02
        goto loc_006300C3;  // 006300BF jmp 0x006300C3
    }
    c.eax = 0u;  // 006300C1 xor eax, eax
loc_006300C3:
    Push(c, c.edi);  // 006300C3 push edi
    Push(c, c.eax);  // 006300C4 push eax
    Push(c, c.esi);  // 006300C5 push esi
    Push(c, c.edi);  // 006300C6 push edi
    Push(c, c.edi);  // 006300C7 push edi
    Push(c, c.edi);  // 006300C8 push edi
    CallAt(c, R32(0x92216Cu), 0x006300CF);  // 006300C9 call [0x0092216C]
    Push(c, 0x42A00000u);  // 006300CF push 0x42A00000
    CallAt(c, 0x0011E4F0, 0x006300D9);  // 006300D4 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 006300D9 mov eax, [0x00921F04]
    c.esp = c.esp + 0x1Cu;  // 006300DE add esp, 0x1C
    if (c.eax != c.edi) {  // 006300E3 jz 0x006300EA
        c.ecx = c.eax + 0x4u;  // 006300E5 lea ecx, [eax+0x04]
        goto loc_006300EC;  // 006300E8 jmp 0x006300EC
    }
    c.ecx = 0u;  // 006300EA xor ecx, ecx
loc_006300EC:
    c.edx = c.esp + 0xCu;  // 006300EC lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006300F0 push edx
    Push(c, c.ecx);  // 006300F1 push ecx
    c.ecx = R32(c.ecx);  // 006300F2 mov ecx, [ecx]
    c.eax = c.esp;  // 006300F4 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006300F6 mov [esp+0x28], esp
    Push(c, 0x135ED0u);  // 006300FA push 0x135ED0
    Push(c, c.edi);  // 006300FF push edi
    Push(c, c.edi);  // 00630100 push edi
    Push(c, c.edi);  // 00630101 push edi
    Push(c, c.edi);  // 00630102 push edi
    W32(c.eax, c.ecx);  // 00630103 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0063010A);  // 00630105 call 0x0045A7C0
    Push(c, 0x41200000u);  // 0063010A push 0x41200000
    CallAt(c, 0x0011E4F0, 0x00630114);  // 0063010F call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00630114 mov eax, [0x00921F04]
    c.esp = c.esp + 0x20u;  // 00630119 add esp, 0x20
    if (c.eax != c.edi) {  // 0063011E jz 0x00630125
        c.eax = c.eax + 0x4u;  // 00630120 add eax, 0x04
        goto loc_00630127;  // 00630123 jmp 0x00630127
    }
    c.eax = 0u;  // 00630125 xor eax, eax
loc_00630127:
    c.eax = R32(c.eax);  // 00630127 mov eax, [eax]
    Push(c, 0x8D6E0F41u);  // 00630129 push 0x8D6E0F41
    Push(c, c.eax);  // 0063012E push eax
    CallAt(c, R32(0x9221A4u), 0x00630135);  // 0063012F call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00630135 add esp, 0x08
    Push(c, 0x811160u);  // 00630138 push 0x811160
    c.ecx = c.esp + 0x14u;  // 0063013D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00630146);  // 00630141 call 0x0011EB50
    Push(c, c.edi);  // 00630146 push edi
    Push(c, c.edi);  // 00630147 push edi
    Push(c, c.edi);  // 00630148 push edi
    c.edx = c.esp + 0x1Cu;  // 00630149 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063014D push 0xD786B4C
    Push(c, c.edx);  // 00630152 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 00630153 mov byte ptr [esp+0x4C], 0x04
    CallAt(c, R32(0x9221C4u), 0x0063015E);  // 00630158 call [0x009221C4]
    Push(c, 0xCu);  // 0063015E push 0x0C
    c.esi = c.eax;  // 00630160 mov esi, eax
    CallAt(c, R32(0x922928u), 0x00630168);  // 00630162 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00630168 add esp, 0x18
    if (c.eax != c.edi) {  // 0063016D jz 0x00630181
        W32(c.eax, 0x7F5BA0u);  // 0063016F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 00630175 mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 0063017C mov [eax+0x08], esi
        goto loc_00630183;  // 0063017F jmp 0x00630183
    }
    c.eax = 0u;  // 00630181 xor eax, eax
loc_00630183:
    Push(c, c.edi);  // 00630183 push edi
    Push(c, c.eax);  // 00630184 push eax
    Push(c, c.esi);  // 00630185 push esi
    Push(c, c.edi);  // 00630186 push edi
    Push(c, c.edi);  // 00630187 push edi
    Push(c, c.edi);  // 00630188 push edi
    CallAt(c, R32(0x92216Cu), 0x0063018F);  // 00630189 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0063018F add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00630192 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 00630196 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x006301A0);  // 0063019B call 0x0011D640
    Push(c, 0x811160u);  // 006301A0 push 0x811160
    c.ecx = c.esp + 0x18u;  // 006301A5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006301AE);  // 006301A9 call 0x0011EB50
    Push(c, c.edi);  // 006301AE push edi
    Push(c, c.edi);  // 006301AF push edi
    Push(c, c.edi);  // 006301B0 push edi
    c.eax = c.esp + 0x20u;  // 006301B1 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006301B5 push 0xD786B4C
    Push(c, c.eax);  // 006301BA push eax
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 006301BB mov byte ptr [esp+0x4C], 0x05
    CallAt(c, R32(0x9221C4u), 0x006301C6);  // 006301C0 call [0x009221C4]
    Push(c, c.eax);  // 006301C6 push eax
    CallAt(c, R32(0x922540u), 0x006301CD);  // 006301C7 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 006301CD add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 006301D0 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 006301D4 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x006301DE);  // 006301D9 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006301DE lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 006301E2 mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D640, 0x006301EC);  // 006301E7 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 006301EC lea ecx, [esp+0x0C]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 006301F0 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x006301FA);  // 006301F5 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 006301FA mov eax, [esp+0x24]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00630200 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 00630208 jz 0x00630213
        Push(c, c.eax);  // 0063020A push eax
        CallAt(c, 0x002F5E10, 0x00630210);  // 0063020B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00630210 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 00630213 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 00630217 pop edi
    W32(c.fs_base, c.ecx);  // 00630218 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0063021F pop esi
    c.esp = c.esp + 0x34u;  // 00630220 add esp, 0x34
    return Ret(c);  // 00630223 ret
}

// BroLvl_pianlupo_Event5DroneSpawn (006360E0): calls the script interface's GScr_GetEntArray ("ev5_drone_spawn"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySoundWithNotify ("PIA_E05L02_BLO_LookAtAllT"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_GetEntArray ("ev5_hilldrones1", "event5_hill_drones"), Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE, the script interface's GScr_GetEntArray ("ev5_stop_drones"), Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE, Scr_Free; sets to 1 the byte +0x3B of an object it holds (the level object for a notify); threads of BroLvl_piano_lupo_Event5HillDrones, BroLvl_piano_lupo_Event5HillDrones2, BroScr_DronePathsStartAllCall_6, BroScr_NotifyEntsByTargetname; in an SEH frame, its script strings released
void BroLvl_pianlupo_Event5DroneSpawn(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006360E0 push 0xFFFFFFFF
    Push(c, 0x35633Du);  // 006360E2 push 0x35633D
    c.eax = R32(c.fs_base);  // 006360E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006360ED push eax
    W32(c.fs_base, c.esp);  // 006360EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 006360F5 sub esp, 0x28
    Push(c, c.esi);  // 006360F8 push esi
    Push(c, c.edi);  // 006360F9 push edi
    Push(c, 0x811614u);  // 006360FA push 0x811614
    c.ecx = c.esp + 0x14u;  // 006360FF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00636108);  // 00636103 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 00636108 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0063610D push eax
    Push(c, c.ecx);  // 0063610E push ecx
    c.edi = 0u;  // 0063610F xor edi, edi
    W32(c.esp + 0x24u, c.esp);  // 00636111 mov [esp+0x24], esp
    c.esi = c.esp;  // 00636115 mov esi, esp
    Push(c, c.edi);  // 00636117 push edi
    Push(c, c.edi);  // 00636118 push edi
    Push(c, c.edi);  // 00636119 push edi
    c.eax = c.esp + 0x24u;  // 0063611A lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0063611E push 0xD786B4C
    Push(c, c.eax);  // 00636123 push eax
    W32(c.esp + 0x54u, c.edi);  // 00636124 mov [esp+0x54], edi
    CallAt(c, R32(0x9221C4u), 0x0063612E);  // 00636128 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063612E add esp, 0x14
    W32(c.esi, c.eax);  // 00636131 mov [esi], eax
    CallAt(c, 0x0011E570, 0x00636138);  // 00636133 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00636138 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0063613B lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0063613F mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0063614C);  // 00636147 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0063614C mov eax, [0x00921F04]
    if (c.eax != c.edi) {  // 00636153 jz 0x0063615A
        c.eax = c.eax + 0x4u;  // 00636155 add eax, 0x04
        goto loc_0063615C;  // 00636158 jmp 0x0063615C
    }
    c.eax = 0u;  // 0063615A xor eax, eax
loc_0063615C:
    c.esi = R32(c.eax);  // 0063615C mov esi, [eax]
    Push(c, 0xCu);  // 0063615E push 0x0C
    CallAt(c, R32(0x922928u), 0x00636166);  // 00636160 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00636166 add esp, 0x04
    if (c.eax != c.edi) {  // 0063616B jz 0x0063617F
        W32(c.eax, 0x7F5BA0u);  // 0063616D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61F700u);  // 00636173 mov dword ptr [eax+0x04], 0x61F700
        W32(c.eax + 0x8u, c.esi);  // 0063617A mov [eax+0x08], esi
        goto loc_00636181;  // 0063617D jmp 0x00636181
    }
    c.eax = 0u;  // 0063617F xor eax, eax
loc_00636181:
    Push(c, c.edi);  // 00636181 push edi
    Push(c, c.eax);  // 00636182 push eax
    Push(c, c.esi);  // 00636183 push esi
    Push(c, c.edi);  // 00636184 push edi
    Push(c, c.edi);  // 00636185 push edi
    Push(c, c.edi);  // 00636186 push edi
    CallAt(c, R32(0x92216Cu), 0x0063618D);  // 00636187 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0063618D add esp, 0x18
    Push(c, 0x8115F8u);  // 00636190 push 0x8115F8
    c.ecx = c.esp + 0x14u;  // 00636195 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063619E);  // 00636199 call 0x0011EB50
    c.ecx = R32(0x921F04u);  // 0063619E mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x854u);  // 006361A4 mov eax, [ecx+0x854]
    Push(c, c.edi);  // 006361AA push edi
    Push(c, c.edi);  // 006361AB push edi
    c.edx = c.esp + 0x18u;  // 006361AC lea edx, [esp+0x18]
    Push(c, c.edx);  // 006361B0 push edx
    Push(c, c.eax);  // 006361B1 push eax
    W32(c.esp + 0x48u, 0x1u);  // 006361B2 mov dword ptr [esp+0x48], 0x01
    CallAt(c, R32(0x92220Cu), 0x006361C0);  // 006361BA call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006361C0 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006361C3 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 006361C7 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006361D4);  // 006361CF call 0x0011D640
    c.eax = R32(0x921F04u);  // 006361D4 mov eax, [0x00921F04]
    if (c.eax != c.edi) {  // 006361DB jz 0x006361E2
        c.eax = c.eax + 0x4u;  // 006361DD add eax, 0x04
        goto loc_006361E4;  // 006361E0 jmp 0x006361E4
    }
    c.eax = 0u;  // 006361E2 xor eax, eax
loc_006361E4:
    c.esi = R32(c.eax);  // 006361E4 mov esi, [eax]
    Push(c, 0xCu);  // 006361E6 push 0x0C
    CallAt(c, R32(0x922928u), 0x006361EE);  // 006361E8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006361EE add esp, 0x04
    if (c.eax != c.edi) {  // 006361F3 jz 0x00636207
        W32(c.eax, 0x7F5BA0u);  // 006361F5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x631A50u);  // 006361FB mov dword ptr [eax+0x04], 0x631A50
        W32(c.eax + 0x8u, c.esi);  // 00636202 mov [eax+0x08], esi
        goto loc_00636209;  // 00636205 jmp 0x00636209
    }
    c.eax = 0u;  // 00636207 xor eax, eax
loc_00636209:
    Push(c, c.edi);  // 00636209 push edi
    Push(c, c.eax);  // 0063620A push eax
    Push(c, c.esi);  // 0063620B push esi
    Push(c, c.edi);  // 0063620C push edi
    Push(c, c.edi);  // 0063620D push edi
    Push(c, c.edi);  // 0063620E push edi
    CallAt(c, R32(0x92216Cu), 0x00636215);  // 0063620F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00636215 add esp, 0x18
    W32(c.esp + 0x24u, c.edi);  // 00636218 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 0063621C mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 00636220 mov [esp+0x2C], edi
    Push(c, 0x810358u);  // 00636224 push 0x810358
    c.ecx = c.esp + 0x10u;  // 00636229 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, 0x2u);  // 0063622D mov dword ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011EB50, 0x0063623A);  // 00636235 call 0x0011EB50
    Push(c, 0x8110D0u);  // 0063623A push 0x8110D0
    c.ecx = c.esp + 0x1Cu;  // 0063623F lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 00636243 mov byte ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011EB50, 0x0063624D);  // 00636248 call 0x0011EB50
    Push(c, c.edi);  // 0063624D push edi
    c.ecx = c.esp + 0x28u;  // 0063624E lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00636252 push ecx
    c.eax = 0xD786B4Cu;  // 00636253 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00636258 push eax
    c.edx = c.esp + 0x18u;  // 00636259 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0063625D push edx
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 0063625E mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011F5D0, 0x00636268);  // 00636263 call 0x0011F5D0
    c.eax = R32(0x921F04u);  // 00636268 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0063626D add esp, 0x10
    if (c.eax != c.edi) {  // 00636272 jz 0x00636279
        c.ecx = c.eax + 0x4u;  // 00636274 lea ecx, [eax+0x04]
        goto loc_0063627B;  // 00636277 jmp 0x0063627B
    }
    c.ecx = 0u;  // 00636279 xor ecx, ecx
loc_0063627B:
    LoadSS(c, 0, R32(0x83EC78u));  // 0063627B movss xmm0, dword ptr [0x0083EC78]
    c.eax = c.esp + 0xBu;  // 00636283 lea eax, [esp+0x0B]
    Push(c, c.eax);  // 00636287 push eax
    c.edx = c.esp + 0x18u;  // 00636288 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0063628C push edx
    c.eax = c.esp + 0x18u;  // 0063628D lea eax, [esp+0x18]
    Push(c, c.eax);  // 00636291 push eax
    c.edx = c.esp + 0x28u;  // 00636292 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00636296 push edx
    c.eax = c.esp + 0x28u;  // 00636297 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0063629B push eax
    c.edx = c.esp + 0x38u;  // 0063629C lea edx, [esp+0x38]
    Push(c, c.edx);  // 006362A0 push edx
    Push(c, c.ecx);  // 006362A1 push ecx
    c.ecx = R32(c.ecx);  // 006362A2 mov ecx, [ecx]
    c.eax = c.esp;  // 006362A4 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006362A6 mov [esp+0x3C], esp
    Push(c, 0x173710u);  // 006362AA push 0x173710
    Push(c, c.edi);  // 006362AF push edi
    Push(c, c.edi);  // 006362B0 push edi
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006362B1 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83F1F8u));  // 006362B7 movss xmm0, dword ptr [0x0083F1F8]
    Push(c, c.edi);  // 006362BF push edi
    Push(c, c.edi);  // 006362C0 push edi
    W8(c.esp + 0x3Bu, uint8_t(0x1u));  // 006362C1 mov byte ptr [esp+0x3B], 0x01
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006362C6 movss [esp+0x40], xmm0
    W32(c.esp + 0x4Cu, c.edi);  // 006362CC mov [esp+0x4C], edi
    W32(c.eax, c.ecx);  // 006362D0 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x006362D7);  // 006362D2 call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 006362D7 add esp, 0x30
    Push(c, 0x81139Cu);  // 006362DA push 0x81139C
    c.ecx = c.esp + 0x18u;  // 006362DF lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006362E8);  // 006362E3 call 0x0011EB50
    Push(c, c.edi);  // 006362E8 push edi
    Push(c, c.edi);  // 006362E9 push edi
    Push(c, c.edi);  // 006362EA push edi
    c.edx = c.esp + 0x20u;  // 006362EB lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006362EF push 0xD786B4C
    Push(c, c.edx);  // 006362F4 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 006362F5 mov byte ptr [esp+0x4C], 0x05
    CallAt(c, R32(0x9221C4u), 0x00636300);  // 006362FA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00636300 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00636303 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00636307 mov esi, eax
    W8(c.esp + 0x38u, uint8_t(0x4u));  // 00636309 mov byte ptr [esp+0x38], 0x04
    CallAt(c, 0x0011D640, 0x00636313);  // 0063630E call 0x0011D640
    c.eax = 0xE2A210CFu;  // 00636313 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00636318 push eax
    Push(c, c.ecx);  // 00636319 push ecx
    c.eax = c.esp;  // 0063631A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0063631C mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 00636320 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00636327);  // 00636322 call 0x0011E570
    c.eax = R32(0x921F04u);  // 00636327 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0063632C add esp, 0x08
    if (c.eax != c.edi) {  // 00636331 jz 0x00636338
        c.ecx = c.eax + 0x4u;  // 00636333 lea ecx, [eax+0x04]
        goto loc_0063633A;  // 00636336 jmp 0x0063633A
    }
    c.ecx = 0u;  // 00636338 xor ecx, ecx
loc_0063633A:
    c.eax = c.esp + 0xCu;  // 0063633A lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0063633E push eax
    Push(c, c.ecx);  // 0063633F push ecx
    c.ecx = R32(c.ecx);  // 00636340 mov ecx, [ecx]
    c.eax = c.esp;  // 00636342 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00636344 mov [esp+0x28], esp
    Push(c, 0x135ED0u);  // 00636348 push 0x135ED0
    Push(c, c.edi);  // 0063634D push edi
    Push(c, c.edi);  // 0063634E push edi
    Push(c, c.edi);  // 0063634F push edi
    Push(c, c.edi);  // 00636350 push edi
    W32(c.eax, c.ecx);  // 00636351 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x00636358);  // 00636353 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00636358 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 0063635B lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 0063635F mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x00636369);  // 00636364 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00636369 lea ecx, [esp+0x0C]
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 0063636D mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D640, 0x00636377);  // 00636372 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 00636377 mov eax, [esp+0x24]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0063637D mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 00636385 jz 0x00636390
        Push(c, c.eax);  // 00636387 push eax
        CallAt(c, 0x002F5E10, 0x0063638D);  // 00636388 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0063638D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 00636390 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 00636394 pop edi
    W32(c.fs_base, c.ecx);  // 00636395 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0063639C pop esi
    c.esp = c.esp + 0x34u;  // 0063639D add esp, 0x34
    return Ret(c);  // 006363A0 ret
}

// BroLvl_pianlupo_lupo_VehicleEventThread_SetTargetname_ev6_tank (0063E250): calls BroLvl_piano_lupo_VehicleEventThread ("ev6_tank", "ev6_bunker_tank", "m13"), the script interface's ScrEnt_SetTargetname ("get_crunk"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev6_start_battle", "trigger"), ScrWait_NotifyName, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x9F61AE4B); sets to 1 the byte +0x44 of an object it holds (the level object for a notify); threads of BroLvl_piano_lupo_Ev6BazookaMan; in an SEH frame, its script strings released
void BroLvl_pianlupo_lupo_VehicleEventThread_SetTargetname_ev6_tank(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0063E250 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0063E256 push 0xFFFFFFFF
    Push(c, 0x356E4Fu);  // 0063E258 push 0x356E4F
    Push(c, c.eax);  // 0063E25D push eax
    c.eax = R32(0x921F04u);  // 0063E25E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0063E263 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0063E26A sub esp, 0x10
    ua = c.eax;
    Push(c, c.esi);  // 0063E26F push esi
    Push(c, c.edi);  // 0063E270 push edi
    if (ua != 0) {  // 0063E271 jz 0x0063E278
        c.esi = c.eax + 0x4u;  // 0063E273 lea esi, [eax+0x04]
        goto loc_0063E27A;  // 0063E276 jmp 0x0063E27A
    }
    c.esi = 0u;  // 0063E278 xor esi, esi
loc_0063E27A:
    Push(c, c.ecx);  // 0063E27A push ecx
    W32(c.esp + 0x10u, c.esp);  // 0063E27B mov [esp+0x10], esp
    c.eax = c.esp;  // 0063E27F mov eax, esp
    Push(c, c.ecx);  // 0063E281 push ecx
    c.ecx = c.esp;  // 0063E282 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0063E284 mov [esp+0x14], esp
    Push(c, 0x8107A0u);  // 0063E288 push 0x8107A0
    W32(c.eax, 0x6u);  // 0063E28D mov dword ptr [eax], 0x06
    CallAt(c, 0x0011EB50, 0x0063E298);  // 0063E293 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063E298 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063E29D mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063E2A3 push eax
    Push(c, c.ecx);  // 0063E2A4 push ecx
    Push(c, c.ecx);  // 0063E2A5 push ecx
    c.ecx = c.esp;  // 0063E2A6 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0063E2A8 mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 0063E2AC push 0x922E90
    W32(c.esp + 0x38u, 0x0u);  // 0063E2B1 mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D5E0, 0x0063E2BE);  // 0063E2B9 call 0x0011D5E0
    c.xmm[0] = X86Xmm{};  // 0063E2BE xorps xmm0, xmm0
    Push(c, c.ecx);  // 0063E2C1 push ecx
    c.eax = c.esp;  // 0063E2C2 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0063E2C4 mov [esp+0x28], esp
    Push(c, c.ecx);  // 0063E2C8 push ecx
    W32(c.eax, 0x3E8u);  // 0063E2C9 mov dword ptr [eax], 0x3E8
    W32(c.esp + 0x2Cu, c.esp);  // 0063E2CF mov [esp+0x2C], esp
    c.eax = c.esp;  // 0063E2D3 mov eax, esp
    Push(c, c.ecx);  // 0063E2D5 push ecx
    c.ecx = c.esp;  // 0063E2D6 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0063E2D8 mov [esp+0x30], esp
    Push(c, 0x811E34u);  // 0063E2DC push 0x811E34
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0063E2E1 mov byte ptr [esp+0x44], 0x01
    W32(c.eax, c.xmm[0].u[0]);  // 0063E2E6 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0063E2EF);  // 0063E2EA call 0x0011EB50
    Push(c, c.ecx);  // 0063E2EF push ecx
    c.ecx = c.esp;  // 0063E2F0 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0063E2F2 mov [esp+0x38], esp
    Push(c, 0x80E9E8u);  // 0063E2F6 push 0x80E9E8
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 0063E2FB mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011EB50, 0x0063E305);  // 0063E300 call 0x0011EB50
    c.edx = R32(c.esi);  // 0063E305 mov edx, [esi]
    Push(c, c.ecx);  // 0063E307 push ecx
    c.eax = c.esp;  // 0063E308 mov eax, esp
    W32(c.eax, c.edx);  // 0063E30A mov [eax], edx
    c.eax = c.esp + 0x34u;  // 0063E30C lea eax, [esp+0x34]
    W32(c.esp + 0x3Cu, c.esp);  // 0063E310 mov [esp+0x3C], esp
    Push(c, c.eax);  // 0063E314 push eax
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 0063E315 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x006397F0, 0x0063E322);  // 0063E31D call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 0063E322 add esp, 0x2C
    Push(c, 0x80EF30u);  // 0063E325 push 0x80EF30
    c.ecx = c.esp + 0xCu;  // 0063E32A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0063E333);  // 0063E32E call 0x0011EB50
    Push(c, c.ecx);  // 0063E333 push ecx
    c.edx = c.esp + 0xCu;  // 0063E334 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 0063E338 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0063E33A mov [esp+0x18], esp
    Push(c, c.edx);  // 0063E33E push edx
    W32(c.esp + 0x28u, 0x3u);  // 0063E33F mov dword ptr [esp+0x28], 0x03
    CallAt(c, 0x0011D5E0, 0x0063E34C);  // 0063E347 call 0x0011D5E0
    c.edi = R32(c.esp + 0x10u);  // 0063E34C mov edi, [esp+0x10]
    Push(c, c.edi);  // 0063E350 push edi
    CallAt(c, R32(0x922B54u), 0x0063E357);  // 0063E351 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0063E357 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0063E35A lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0063E35E mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0063E36B);  // 0063E366 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0063E36B mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063E372 jz 0x0063E379
        c.eax = c.eax + 0x4u;  // 0063E374 add eax, 0x04
        goto loc_0063E37B;  // 0063E377 jmp 0x0063E37B
    }
    c.eax = 0u;  // 0063E379 xor eax, eax
loc_0063E37B:
    c.esi = R32(c.eax);  // 0063E37B mov esi, [eax]
    Push(c, 0xCu);  // 0063E37D push 0x0C
    CallAt(c, R32(0x922928u), 0x0063E385);  // 0063E37F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0063E385 add esp, 0x04
    if (c.eax != 0) {  // 0063E38A jz 0x0063E39E
        W32(c.eax, 0x7F5BA0u);  // 0063E38C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x610D20u);  // 0063E392 mov dword ptr [eax+0x04], 0x610D20
        W32(c.eax + 0x8u, c.esi);  // 0063E399 mov [eax+0x08], esi
        goto loc_0063E3A0;  // 0063E39C jmp 0x0063E3A0
    }
    c.eax = 0u;  // 0063E39E xor eax, eax
loc_0063E3A0:
    Push(c, 0x0u);  // 0063E3A0 push 0x00
    Push(c, c.eax);  // 0063E3A2 push eax
    Push(c, c.esi);  // 0063E3A3 push esi
    Push(c, 0x0u);  // 0063E3A4 push 0x00
    Push(c, 0x0u);  // 0063E3A6 push 0x00
    Push(c, 0x0u);  // 0063E3A8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063E3B0);  // 0063E3AA call [0x0092216C]
    Push(c, 0xCu);  // 0063E3B0 push 0x0C
    CallAt(c, R32(0x922928u), 0x0063E3B8);  // 0063E3B2 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0063E3B8 add esp, 0x1C
    if (c.eax != 0) {  // 0063E3BD jz 0x0063E3D1
        W32(c.eax, 0x7F5BA0u);  // 0063E3BF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x611130u);  // 0063E3C5 mov dword ptr [eax+0x04], 0x611130
        W32(c.eax + 0x8u, c.edi);  // 0063E3CC mov [eax+0x08], edi
        goto loc_0063E3D3;  // 0063E3CF jmp 0x0063E3D3
    }
    c.eax = 0u;  // 0063E3D1 xor eax, eax
loc_0063E3D3:
    Push(c, 0x0u);  // 0063E3D3 push 0x00
    Push(c, c.eax);  // 0063E3D5 push eax
    Push(c, c.edi);  // 0063E3D6 push edi
    Push(c, 0x0u);  // 0063E3D7 push 0x00
    Push(c, 0x0u);  // 0063E3D9 push 0x00
    Push(c, 0x0u);  // 0063E3DB push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063E3E3);  // 0063E3DD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0063E3E3 add esp, 0x18
    Push(c, 0x810E98u);  // 0063E3E6 push 0x810E98
    c.ecx = c.esp + 0xCu;  // 0063E3EB lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0063E3F4);  // 0063E3EF call 0x0011EB50
    Push(c, 0x83AA58u);  // 0063E3F4 push 0x83AA58
    Push(c, c.ecx);  // 0063E3F9 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0063E3FA mov [esp+0x1C], esp
    c.esi = c.esp;  // 0063E3FE mov esi, esp
    Push(c, 0x0u);  // 0063E400 push 0x00
    Push(c, 0x0u);  // 0063E402 push 0x00
    Push(c, 0x0u);  // 0063E404 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0063E406 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0063E40A push 0xD786B4C
    Push(c, c.eax);  // 0063E40F push eax
    W32(c.esp + 0x3Cu, 0x4u);  // 0063E410 mov dword ptr [esp+0x3C], 0x04
    CallAt(c, R32(0x9221C4u), 0x0063E41E);  // 0063E418 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063E41E add esp, 0x14
    W32(c.esi, c.eax);  // 0063E421 mov [esi], eax
    CallAt(c, 0x0011E750, 0x0063E428);  // 0063E423 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0063E428 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0063E42B lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0063E42F mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0063E43C);  // 0063E437 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0063E43C mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0063E443 jz 0x0063E44A
        c.eax = c.eax + 0x4u;  // 0063E445 add eax, 0x04
        goto loc_0063E44C;  // 0063E448 jmp 0x0063E44C
    }
    c.eax = 0u;  // 0063E44A xor eax, eax
loc_0063E44C:
    c.esi = R32(c.eax);  // 0063E44C mov esi, [eax]
    Push(c, 0xCu);  // 0063E44E push 0x0C
    CallAt(c, R32(0x922928u), 0x0063E456);  // 0063E450 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0063E456 add esp, 0x04
    if (c.eax != 0) {  // 0063E45B jz 0x0063E46F
        W32(c.eax, 0x7F5BA0u);  // 0063E45D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x610010u);  // 0063E463 mov dword ptr [eax+0x04], 0x610010
        W32(c.eax + 0x8u, c.esi);  // 0063E46A mov [eax+0x08], esi
        goto loc_0063E471;  // 0063E46D jmp 0x0063E471
    }
    c.eax = 0u;  // 0063E46F xor eax, eax
loc_0063E471:
    Push(c, 0x0u);  // 0063E471 push 0x00
    Push(c, c.eax);  // 0063E473 push eax
    Push(c, c.esi);  // 0063E474 push esi
    Push(c, 0x0u);  // 0063E475 push 0x00
    Push(c, 0x0u);  // 0063E477 push 0x00
    Push(c, 0x0u);  // 0063E479 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063E481);  // 0063E47B call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0063E481 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0063E486 add esp, 0x18
    if (c.eax != 0) {  // 0063E48B jz 0x0063E492
        c.eax = c.eax + 0x4u;  // 0063E48D add eax, 0x04
        goto loc_0063E494;  // 0063E490 jmp 0x0063E494
    }
    c.eax = 0u;  // 0063E492 xor eax, eax
loc_0063E494:
    c.ecx = R32(c.eax);  // 0063E494 mov ecx, [eax]
    Push(c, 0x9F61AE4Bu);  // 0063E496 push 0x9F61AE4B
    Push(c, c.ecx);  // 0063E49B push ecx
    CallAt(c, R32(0x9221A4u), 0x0063E4A2);  // 0063E49C call [0x009221A4]
    c.ecx = R32(c.esp + 0x20u);  // 0063E4A2 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 0063E4A6 add esp, 0x08
    c.edi = Pop(c);  // 0063E4A9 pop edi
    W32(c.fs_base, c.ecx);  // 0063E4AA mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0063E4B1 pop esi
    c.esp = c.esp + 0x1Cu;  // 0063E4B2 add esp, 0x1C
    return Ret(c);  // 0063E4B5 ret
}

// BroLvl_pianlupo_StartThreadFunctor1_ScrIface_Jump9E8_6436D0 (006436D0): calls Scr_StartThreadFunctor1, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_SetOrigin, Scr_Wait (4 times) (the same code as BroLvl_gela_StartThreadFunctor1_ScrIface_Jump9E8, 0x005DD6A0, of GELA)
void BroLvl_pianlupo_StartThreadFunctor1_ScrIface_Jump9E8_6436D0(X86Context& c) {
    c.esp = c.esp - 0x3Cu;  // 006436D0 sub esp, 0x3C
    LoadSS(c, 0, R32(0x922EACu));  // 006436D3 movss xmm0, dword ptr [0x00922EAC]
    Push(c, c.ebx);  // 006436DB push ebx
    Push(c, c.ebp);  // 006436DC push ebp
    Push(c, c.esi);  // 006436DD push esi
    c.esi = R32(c.esp + 0x4Cu);  // 006436DE mov esi, [esp+0x4C]
    Push(c, c.edi);  // 006436E2 push edi
    Push(c, c.ecx);  // 006436E3 push ecx
    c.eax = c.esp;  // 006436E4 mov eax, esp
    Push(c, 0x642AE0u);  // 006436E6 push 0x642AE0
    Push(c, 0x0u);  // 006436EB push 0x00
    Push(c, 0x0u);  // 006436ED push 0x00
    Push(c, 0x0u);  // 006436EF push 0x00
    Push(c, 0x0u);  // 006436F1 push 0x00
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006436F3 movss [esp+0x30], xmm0
    W32(c.eax, c.esi);  // 006436F9 mov [eax], esi
    CallAt(c, 0x0011A910, 0x00643700);  // 006436FB call 0x0011A910
    LoadSS(c, 0, R32(0x922EB8u));  // 00643700 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x18u;  // 00643708 add esp, 0x18
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0064370B movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00643711 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00643717 movss [esp+0x30], xmm0
    c.ecx = c.ecx;  // 0064371D lea ecx, [ecx]
loc_00643720:
    LoadSS(c, 0, R32(0x83F010u));  // 00643720 movss xmm0, dword ptr [0x0083F010]
    c.ebx = 0u;  // 00643728 xor ebx, ebx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0064372A movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.ebx);  // 00643730 mov [esp+0x10], ebx
    c.edi = 0x1u;  // 00643734 mov edi, 0x01
    c.esp = c.esp;  // 00643739 lea esp, [esp]
loc_00643740:
    Push(c, c.esi);  // 00643740 push esi
    CallAt(c, 0x0011DB20, 0x00643746);  // 00643741 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00643746 add esp, 0x04
    if (c.eax == 0) {  // 0064374B jnz 0x00643752
        c.eax = 0x922E94u;  // 0064374D mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 00643752 push 0x1CD93
    c.ecx = c.eax;  // 00643757 mov ecx, eax
    CallAt(c, 0x00602A40, 0x0064375E);  // 00643759 call 0x00602A40
    c.edx = R32(c.eax + 0x8u);  // 0064375E mov edx, [eax+0x08]
    c.ecx = c.edi - 0x1u;  // 00643761 lea ecx, [edi-0x01]
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_00643886;  // 00643766 jnl 0x00643886
    Push(c, c.esi);  // 0064376C push esi
    CallAt(c, 0x0011DB20, 0x00643772);  // 0064376D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00643772 add esp, 0x04
    if (c.eax == 0) {  // 00643777 jnz 0x0064377E
        c.eax = 0x922E94u;  // 00643779 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 0064377E push 0x1CD93
    c.ecx = c.eax;  // 00643783 mov ecx, eax
    CallAt(c, 0x00602A40, 0x0064378A);  // 00643785 call 0x00602A40
    c.esi = c.eax;  // 0064378A mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0064378C mov eax, [esi+0x08]
    c.ebp = c.edi - 0x1u;  // 0064378F lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 00643794 jb 0x006437A2
        c.edx = c.edi + 0x3u;  // 00643796 lea edx, [edi+0x03]
        Push(c, c.edx);  // 00643799 push edx
        Push(c, c.edi);  // 0064379A push edi
        c.ecx = c.esi;  // 0064379B mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x006437A2);  // 0064379D call 0x0045CDE0
    }
    c.eax = R32(0x921F18u);  // 006437A2 mov eax, [0x00921F18]
    c.esi = R32(c.esi);  // 006437A7 mov esi, [esi]
    Push(c, c.eax);  // 006437A9 push eax
    c.ecx = c.esp + 0x44u;  // 006437AA lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 006437AE push ecx
    c.esi = c.esi + c.ebx;  // 006437AF add esi, ebx
    CallAt(c, R32(0x922B20u), 0x006437B7);  // 006437B1 call [0x00922B20]
    c.edx = R32(c.eax);  // 006437B7 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 006437B9 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 006437BD mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 006437C0 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 006437C4 mov edx, [eax+0x08]
    c.eax = c.esp + 0x3Cu;  // 006437C7 lea eax, [esp+0x3C]
    Push(c, c.esi);  // 006437CB push esi
    Push(c, c.eax);  // 006437CC push eax
    W32(c.esp + 0x4Cu, c.edx);  // 006437CD mov [esp+0x4C], edx
    CallAt(c, R32(0x922268u), 0x006437D7);  // 006437D1 call [0x00922268]
    c.ecx = R32(c.esp + 0x24u);  // 006437D7 mov ecx, [esp+0x24]
    FstpF(c, c.esp + 0x2Cu);  // 006437DB fstp [esp+0x2C]
    c.ebx = R32(c.esp + 0x2Cu);  // 006437DF mov ebx, [esp+0x2C]
    W32(c.esp + 0x30u, c.ecx);  // 006437E3 mov [esp+0x30], ecx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 006437E7 movss xmm0, dword ptr [esp+0x30]
    c.esp = c.esp + 0x10u;  // 006437ED add esp, 0x10
    W32(c.esp + 0x24u, c.ebx);  // 006437F0 mov [esp+0x24], ebx
    if (c.xmm[0].f[0] > F(c.esp + 0x24u)) {  // 006437F9 jbe 0x00643802
        c.eax = 0x1u;  // 006437FB mov eax, 0x01
        goto loc_00643804;  // 00643800 jmp 0x00643804
    }
    c.eax = 0u;  // 00643802 xor eax, eax
loc_00643804:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00643804 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0064380F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00643813 jnp 0x0064386F
        c.edx = R32(c.esp + 0x50u);  // 00643815 mov edx, [esp+0x50]
        Push(c, c.edx);  // 00643819 push edx
        CallAt(c, 0x0011DB20, 0x0064381F);  // 0064381A call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0064381F add esp, 0x04
        if (c.eax == 0) {  // 00643824 jnz 0x0064382B
            c.eax = 0x922E94u;  // 00643826 mov eax, 0x922E94
        }
        Push(c, 0x1CD93u);  // 0064382B push 0x1CD93
        c.ecx = c.eax;  // 00643830 mov ecx, eax
        CallAt(c, 0x00602A40, 0x00643837);  // 00643832 call 0x00602A40
        c.esi = c.eax;  // 00643837 mov esi, eax
        if (c.ebp >= R32(c.esi + 0x8u)) {  // 0064383C jb 0x0064384A
            c.eax = c.edi + 0x3u;  // 0064383E lea eax, [edi+0x03]
            Push(c, c.eax);  // 00643841 push eax
            Push(c, c.edi);  // 00643842 push edi
            c.ecx = c.esi;  // 00643843 mov ecx, esi
            CallAt(c, 0x0045CDE0, 0x0064384A);  // 00643845 call 0x0045CDE0
        }
        c.ecx = R32(c.esp + 0x10u);  // 0064384A mov ecx, [esp+0x10]
        c.eax = R32(c.esi);  // 0064384E mov eax, [esi]
        c.edx = R32(c.eax + c.ecx * 1 + 0x4u);  // 00643850 mov edx, [eax+ecx*1+0x04]
        c.eax = c.eax + c.ecx;  // 00643854 add eax, ecx
        c.ecx = R32(c.eax);  // 00643856 mov ecx, [eax]
        c.eax = R32(c.eax + 0x8u);  // 00643858 mov eax, [eax+0x08]
        W32(c.esp + 0x28u, c.ecx);  // 0064385B mov [esp+0x28], ecx
        W32(c.esp + 0x2Cu, c.edx);  // 0064385F mov [esp+0x2C], edx
        W32(c.esp + 0x30u, c.eax);  // 00643863 mov [esp+0x30], eax
        W32(c.esp + 0x14u, c.ebx);  // 00643867 mov [esp+0x14], ebx
        W32(c.esp + 0x18u, c.ebx);  // 0064386B mov [esp+0x18], ebx
    }
    c.eax = R32(c.esp + 0x10u);  // 0064386F mov eax, [esp+0x10]
    c.esi = R32(c.esp + 0x50u);  // 00643873 mov esi, [esp+0x50]
    c.edi = c.edi + 1u;  // 00643877 inc edi
    c.eax = c.eax + 0xCu;  // 00643878 add eax, 0x0C
    W32(c.esp + 0x10u, c.eax);  // 0064387B mov [esp+0x10], eax
    c.ebx = c.eax;  // 0064387F mov ebx, eax
    goto loc_00643740;  // 00643881 jmp 0x00643740
loc_00643886:
    LoadSS(c, 0, R32(0x922EB8u));  // 00643886 movss xmm0, dword ptr [0x00922EB8]
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 0064388E movss xmm1, dword ptr [esp+0x28]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00643897 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006438BF;  // 0064389B jp 0x006438BF
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0064389D movss xmm1, dword ptr [esp+0x2C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006438A6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006438BF;  // 006438AA jp 0x006438BF
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 006438AC movss xmm1, dword ptr [esp+0x30]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006438B5 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00643971;  // 006438B9 jnp 0x00643971
loc_006438BF:
    c.edx = R32(c.esp + 0x28u);  // 006438BF mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 006438C3 mov eax, [esp+0x2C]
    c.esp = c.esp - 0xCu;  // 006438C7 sub esp, 0x0C
    c.ecx = c.esp;  // 006438CA mov ecx, esp
    W32(c.ecx, c.edx);  // 006438CC mov [ecx], edx
    c.edx = R32(c.esp + 0x3Cu);  // 006438CE mov edx, [esp+0x3C]
    W32(c.ecx + 0x4u, c.eax);  // 006438D2 mov [ecx+0x04], eax
    Push(c, c.esi);  // 006438D5 push esi
    W32(c.ecx + 0x8u, c.edx);  // 006438D6 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x006438DF);  // 006438D9 call [0x00922B24]
    c.ecx = R32(c.esp + 0x28u);  // 006438DF mov ecx, [esp+0x28]
    W32(c.esp + 0x34u, c.ecx);  // 006438E3 mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 006438E7 movss xmm0, dword ptr [esp+0x34]
    c.esp = c.esp + 0x10u;  // 006438ED add esp, 0x10
    if (c.xmm[0].f[0] > F(0x83EFF8u)) {  // 006438F7 jbe 0x00643900
        c.eax = 0x1u;  // 006438F9 mov eax, 0x01
        goto loc_00643902;  // 006438FE jmp 0x00643902
    }
    c.eax = 0u;  // 00643900 xor eax, eax
loc_00643902:
    c.xmm[0] = X86Xmm{};  // 00643902 xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00643905 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0064390C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00643910 jnp 0x00643924
        Push(c, 0x40000000u);  // 00643912 push 0x40000000
        CallAt(c, 0x0011E4F0, 0x0064391C);  // 00643917 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0064391C add esp, 0x04
        goto loc_00643720;  // 0064391F jmp 0x00643720
    }
    W32(c.esp + 0x24u, c.ecx);  // 00643924 mov [esp+0x24], ecx
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 00643928 movss xmm1, dword ptr [esp+0x24]
    if (c.xmm[1].f[0] > F(0x83EBF4u)) {  // 00643935 jbe 0x0064393E
        c.eax = 0x1u;  // 00643937 mov eax, 0x01
        goto loc_00643940;  // 0064393C jmp 0x00643940
    }
    c.eax = 0u;  // 0064393E xor eax, eax
loc_00643940:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00643940 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00643947 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0064394B jnp 0x0064395F
        Push(c, 0x3F800000u);  // 0064394D push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x00643957);  // 00643952 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00643957 add esp, 0x04
        goto loc_00643720;  // 0064395A jmp 0x00643720
    }
    Push(c, 0x3F000000u);  // 0064395F push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00643969);  // 00643964 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00643969 add esp, 0x04
    goto loc_00643720;  // 0064396C jmp 0x00643720
loc_00643971:
    Push(c, 0x40400000u);  // 00643971 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0064397B);  // 00643976 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0064397B add esp, 0x04
    goto loc_00643720;  // 0064397E jmp 0x00643720
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0060A1B0) { decomp::BroLvl_pianlupo_GetCvarInt_Wait_hummer(ctx); }
DECOMP_FUNC(00611800) { decomp::BroLvl_pianlupo_ObjectiveCurrent_GetOrigin_ev5a_waypoint_skipto(ctx); }
DECOMP_FUNC(00611A2D) { decomp::BroLvl_pianlupo_GetOrigin_Objective_SetOrigin_ev5a_waypoint_skipto(ctx); }
DECOMP_FUNC(00619420) { decomp::BroLvl_pianlupo_script_delay_min_script_delay_max_start_619420(ctx); }
DECOMP_FUNC(0061A430) { decomp::BroLvl_pianlupo_GetOrigin_Distance_water(ctx); }
DECOMP_FUNC(0061CC10) { decomp::BroLvl_pianlupo_ScrIface_Alloc_CreateThread_exit_jeep3(ctx); }
DECOMP_FUNC(00621050) { decomp::BroLvl_pianlupo_Event5Mangin(ctx); }
DECOMP_FUNC(00624E90) { decomp::BroLvl_pianlupo_ShootingDrones(ctx); }
DECOMP_FUNC(0062A4B0) { decomp::Bro_pianlupo__event5_entry_spawn(ctx); }
DECOMP_FUNC(0062FCB0) { decomp::BroLvl_pianlupo_Event5RoadDrones1(ctx); }
DECOMP_FUNC(0062FF50) { decomp::BroLvl_pianlupo_Event5RoadDrones2(ctx); }
DECOMP_FUNC(006360E0) { decomp::BroLvl_pianlupo_Event5DroneSpawn(ctx); }
DECOMP_FUNC(0063E250) { decomp::BroLvl_pianlupo_lupo_VehicleEventThread_SetTargetname_ev6_tank(ctx); }
DECOMP_FUNC(006436D0) { decomp::BroLvl_pianlupo_StartThreadFunctor1_ScrIface_Jump9E8_6436D0(ctx); }
