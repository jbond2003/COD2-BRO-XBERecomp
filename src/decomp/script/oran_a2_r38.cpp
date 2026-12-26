// script / ORAN mission section, agent 2 round 38: oran level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_oran_GetOrigin_WaitFrames_script_origin (004671E0): calls the script interface's ScrEnt_GetOrigin (2 times), Scr_WaitFrames, the script interface's ScrEnt_GetOrigin (2 times), the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_PlaySound ("Vehicle_Explode"), Scr_Wait, the script interface's GScr_Delete (2 times); in an SEH frame, its script strings released
void BroLvl_oran_GetOrigin_WaitFrames_script_origin(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 004671E0 push 0xFFFFFFFF
    Push(c, 0x33F2FCu);  // 004671E2 push 0x33F2FC
    c.eax = R32(c.fs_base);  // 004671E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004671ED push eax
    W32(c.fs_base, c.esp);  // 004671EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 004671F5 sub esp, 0x38
    Push(c, c.esi);  // 004671F8 push esi
    c.esi = R32(c.esp + 0x4Cu);  // 004671F9 mov esi, [esp+0x4C]
    Push(c, c.edi);  // 004671FD push edi
    c.eax = c.esp + 0x28u;  // 004671FE lea eax, [esp+0x28]
    Push(c, c.esi);  // 00467202 push esi
    Push(c, c.eax);  // 00467203 push eax
    CallAt(c, R32(0x922B20u), 0x0046720A);  // 00467204 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0046720A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0046720C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0046720F mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 00467212 mov [esp+0x24], ecx
    c.ecx = R32(0x921D04u);  // 00467216 mov ecx, [0x00921D04]
    W32(c.esp + 0x28u, c.edx);  // 0046721C mov [esp+0x28], edx
    c.edx = R32(c.ecx + 0x7F8u);  // 00467220 mov edx, [ecx+0x7F8]
    W32(c.esp + 0x2Cu, c.eax);  // 00467226 mov [esp+0x2C], eax
    Push(c, c.edx);  // 0046722A push edx
    c.eax = c.esp + 0x40u;  // 0046722B lea eax, [esp+0x40]
    Push(c, c.eax);  // 0046722F push eax
    CallAt(c, R32(0x922B20u), 0x00467236);  // 00467230 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00467236 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00467238 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0046723B mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.eax);  // 0046723E mov [esp+0x28], eax
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00467242 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EEACu);  // 00467248 subss xmm0, [0x0083EEAC]
    c.esp = c.esp + 0x10u;  // 00467250 add esp, 0x10
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x24u);
    W32(c.esp + 0x10u, c.ecx);  // 00467258 mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.edx);  // 0046725C mov [esp+0x14], edx
    if (fa > fb) goto loc_004672CC;  // 00467260 jnbe 0x004672CC
loc_00467262:
    Push(c, 0x0u);  // 00467262 push 0x00
    CallAt(c, 0x0011E540, 0x00467269);  // 00467264 call 0x0011E540
    c.ecx = c.esp + 0x2Cu;  // 00467269 lea ecx, [esp+0x2C]
    Push(c, c.esi);  // 0046726D push esi
    Push(c, c.ecx);  // 0046726E push ecx
    CallAt(c, R32(0x922B20u), 0x00467275);  // 0046726F call [0x00922B20]
    c.edx = R32(c.eax);  // 00467275 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00467277 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 0046727A mov [esp+0x28], edx
    c.edx = R32(c.eax + 0x8u);  // 0046727E mov edx, [eax+0x08]
    c.eax = R32(0x921D04u);  // 00467281 mov eax, [0x00921D04]
    W32(c.esp + 0x2Cu, c.ecx);  // 00467286 mov [esp+0x2C], ecx
    c.ecx = R32(c.eax + 0x7F8u);  // 0046728A mov ecx, [eax+0x7F8]
    W32(c.esp + 0x30u, c.edx);  // 00467290 mov [esp+0x30], edx
    Push(c, c.ecx);  // 00467294 push ecx
    c.edx = c.esp + 0x44u;  // 00467295 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00467299 push edx
    CallAt(c, R32(0x922B20u), 0x004672A0);  // 0046729A call [0x00922B20]
    c.ecx = R32(c.eax);  // 004672A0 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004672A2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004672A5 mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.eax);  // 004672A8 mov [esp+0x2C], eax
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 004672AC movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EEACu);  // 004672B2 subss xmm0, [0x0083EEAC]
    c.esp = c.esp + 0x14u;  // 004672BA add esp, 0x14
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x24u);
    W32(c.esp + 0x10u, c.ecx);  // 004672C2 mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.edx);  // 004672C6 mov [esp+0x14], edx
    if (!(fa > fb)) goto loc_00467262;  // 004672CA jbe 0x00467262
loc_004672CC:
    Push(c, 0x83AB88u);  // 004672CC push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 004672D1 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004672DA);  // 004672D5 call 0x0011EB50
    c.ecx = c.esp + 0x34u;  // 004672DA lea ecx, [esp+0x34]
    Push(c, c.esi);  // 004672DE push esi
    Push(c, c.ecx);  // 004672DF push ecx
    W32(c.esp + 0x50u, 0x0u);  // 004672E0 mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x922B20u), 0x004672EE);  // 004672E8 call [0x00922B20]
    c.edx = R32(c.eax);  // 004672EE mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 004672F0 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 004672F4 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 004672F7 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 004672FB mov edx, [eax+0x08]
    Push(c, 0x0u);  // 004672FE push 0x00
    c.eax = c.esp + 0x28u;  // 00467300 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00467304 push eax
    c.ecx = c.esp + 0x18u;  // 00467305 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00467309 push ecx
    W32(c.esp + 0x38u, c.edx);  // 0046730A mov [esp+0x38], edx
    CallAt(c, R32(0x9222F0u), 0x00467314);  // 0046730E call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00467314 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00467317 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 0046731B mov edi, eax
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 0046731D mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046732A);  // 00467325 call 0x0011D640
    Push(c, 0x7F8DECu);  // 0046732A push 0x7F8DEC
    c.ecx = c.esp + 0x10u;  // 0046732F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00467338);  // 00467333 call 0x0011EB50
    Push(c, 0x0u);  // 00467338 push 0x00
    Push(c, 0x0u);  // 0046733A push 0x00
    Push(c, 0x0u);  // 0046733C push 0x00
    c.edx = c.esp + 0x18u;  // 0046733E lea edx, [esp+0x18]
    Push(c, c.edx);  // 00467342 push edx
    Push(c, c.edi);  // 00467343 push edi
    W32(c.esp + 0x5Cu, 0x1u);  // 00467344 mov dword ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221DCu), 0x00467352);  // 0046734C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00467352 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00467355 lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00467359 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00467366);  // 00467361 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00467366 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00467370);  // 0046736B call 0x0011E4F0
    Push(c, c.esi);  // 00467370 push esi
    CallAt(c, R32(0x922540u), 0x00467377);  // 00467371 call [0x00922540]
    Push(c, c.edi);  // 00467377 push edi
    CallAt(c, R32(0x922540u), 0x0046737E);  // 00467378 call [0x00922540]
    c.ecx = R32(c.esp + 0x4Cu);  // 0046737E mov ecx, [esp+0x4C]
    c.esp = c.esp + 0xCu;  // 00467382 add esp, 0x0C
    c.edi = Pop(c);  // 00467385 pop edi
    c.esi = Pop(c);  // 00467386 pop esi
    W32(c.fs_base, c.ecx);  // 00467387 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x44u;  // 0046738E add esp, 0x44
    return Ret(c);  // 00467391 ret
}

// BroLvl_oran_EndOn_Vehicle_ClearTurretTarget (0046C200): calls the script interface's Scr_EndOn (2 times), the script interface's GScr_Vehicle_ClearTurretTarget, the script interface's GScr_Vehicle_SetTurretTargetEnt, Scr_WaitTill, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_Vehicle_FireWeapon, the script interface's Scr_QueueNotify, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, the script interface's GScr_Vehicle_PushFromPoint, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's Scr_QueueNotify (notify hashes 0x7FF9EBA9, 0x3F800000, 0xAB7804BA, 0x6CA860CF)
void BroLvl_oran_EndOn_Vehicle_ClearTurretTarget(X86Context& c) {
    c.esp = c.esp - 0x30u;  // 0046C200 sub esp, 0x30
    Push(c, c.esi);  // 0046C203 push esi
    c.esi = R32(c.esp + 0x38u);  // 0046C204 mov esi, [esp+0x38]
    Push(c, c.edi);  // 0046C208 push edi
    Push(c, 0x7FF9EBA9u);  // 0046C209 push 0x7FF9EBA9
    Push(c, c.esi);  // 0046C20E push esi
    CallAt(c, R32(0x922188u), 0x0046C215);  // 0046C20F call [0x00922188]
    Push(c, 0x6730AE8u);  // 0046C215 push 0x6730AE8
    Push(c, c.esi);  // 0046C21A push esi
    CallAt(c, R32(0x922188u), 0x0046C221);  // 0046C21B call [0x00922188]
    Push(c, c.esi);  // 0046C221 push esi
    CallAt(c, R32(0x9228D0u), 0x0046C228);  // 0046C222 call [0x009228D0]
    c.ecx = R32(c.esp + 0x54u);  // 0046C228 mov ecx, [esp+0x54]
    c.xmm[0] = X86Xmm{};  // 0046C22C xorps xmm0, xmm0
    c.eax = c.esp + 0x28u;  // 0046C22F lea eax, [esp+0x28]
    Push(c, c.eax);  // 0046C233 push eax
    Push(c, c.ecx);  // 0046C234 push ecx
    Push(c, c.esi);  // 0046C235 push esi
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0046C236 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0046C23C movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0046C242 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x9228CCu), 0x0046C24E);  // 0046C248 call [0x009228CC]
    c.esp = c.esp + 0x20u;  // 0046C24E add esp, 0x20
    c.eax = 0x3D70A110u;  // 0046C251 mov eax, 0x3D70A110
    Push(c, c.eax);  // 0046C256 push eax
    Push(c, c.ecx);  // 0046C257 push ecx
    c.eax = c.esp;  // 0046C258 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0046C25A mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 0046C25E mov [eax], esi
    CallAt(c, 0x0011E570, 0x0046C265);  // 0046C260 call 0x0011E570
    Push(c, 0x3F800000u);  // 0046C265 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x0046C270);  // 0046C26A call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0046C270 fadd [0x0083EC24]
    c.esp = c.esp + 0x8u;  // 0046C276 add esp, 0x08
    FstpF(c, c.esp);  // 0046C279 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0046C281);  // 0046C27C call 0x0011E4F0
    Push(c, c.esi);  // 0046C281 push esi
    CallAt(c, R32(0x9228D4u), 0x0046C288);  // 0046C282 call [0x009228D4]
    Push(c, 0xAB7804BAu);  // 0046C288 push 0xAB7804BA
    Push(c, c.esi);  // 0046C28D push esi
    CallAt(c, R32(0x9221A4u), 0x0046C294);  // 0046C28E call [0x009221A4]
    LoadSS(c, 0, R32(0x922EB8u));  // 0046C294 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x3Cu;  // 0046C29C lea edx, [esp+0x3C]
    Push(c, c.esi);  // 0046C2A0 push esi
    Push(c, c.edx);  // 0046C2A1 push edx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0046C2A2 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0046C2A8 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0046C2AE movss [esp+0x28], xmm0
    CallAt(c, R32(0x922BA0u), 0x0046C2BA);  // 0046C2B4 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0046C2BA mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0046C2BC movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x38u, c.ecx);  // 0046C2C4 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0046C2C8 mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 0046C2CB mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0046C2CF mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 0046C2D2 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0046C2D6 push ecx
    c.edx = c.esp + 0x30u;  // 0046C2D7 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0046C2DB push edx
    W32(c.esp + 0x48u, c.eax);  // 0046C2DC mov [esp+0x48], eax
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0046C2E0 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0046C2E6 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0046C2EC movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922290u), 0x0046C2F8);  // 0046C2F2 call [0x00922290]
    c.eax = R32(c.esp + 0x34u);  // 0046C2F8 mov eax, [esp+0x34]
    LoadSS(c, 0, R32(0x83EB90u));  // 0046C2FC movss xmm0, dword ptr [0x0083EB90]
    c.ecx = R32(c.esp + 0x38u);  // 0046C304 mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 0046C308 mov edx, [esp+0x3C]
    W32(c.esp + 0x28u, c.eax);  // 0046C30C mov [esp+0x28], eax
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 0046C310 movss xmm1, dword ptr [esp+0x28]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0046C316 mulss xmm1, xmm0
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0046C31A movss [esp+0x34], xmm1
    c.eax = R32(c.esp + 0x34u);  // 0046C320 mov eax, [esp+0x34]
    W32(c.esp + 0x2Cu, c.ecx);  // 0046C324 mov [esp+0x2C], ecx
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0046C328 movss xmm1, dword ptr [esp+0x2C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0046C32E mulss xmm1, xmm0
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 0046C332 movss [esp+0x38], xmm1
    W32(c.esp + 0x30u, c.edx);  // 0046C338 mov [esp+0x30], edx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 0046C33C movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0046C342 mulss xmm1, xmm0
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 0046C346 movss [esp+0x3C], xmm1
    c.ecx = R32(c.esp + 0x38u);  // 0046C34C mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 0046C350 mov edx, [esp+0x3C]
    Push(c, 0x0u);  // 0046C354 push 0x00
    Push(c, 0x0u);  // 0046C356 push 0x00
    W32(c.esp + 0x30u, c.eax);  // 0046C358 mov [esp+0x30], eax
    Push(c, 0x3F800000u);  // 0046C35C push 0x3F800000
    c.eax = c.esp + 0x34u;  // 0046C361 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0046C365 push eax
    Push(c, c.esi);  // 0046C366 push esi
    W32(c.esp + 0x40u, c.ecx);  // 0046C367 mov [esp+0x40], ecx
    W32(c.esp + 0x44u, c.edx);  // 0046C36B mov [esp+0x44], edx
    CallAt(c, R32(0x922898u), 0x0046C375);  // 0046C36F call [0x00922898]
    c.edi = R32(c.esp + 0x78u);  // 0046C375 mov edi, [esp+0x78]
    LoadSS(c, 0, R32(0x922EACu));  // 0046C379 movss xmm0, dword ptr [0x00922EAC]
    c.esp = c.esp + 0x34u;  // 0046C381 add esp, 0x34
    W32(c.esp + 0x3Cu, c.edi);  // 0046C384 mov [esp+0x3C], edi
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 0046C388 movss xmm1, dword ptr [esp+0x3C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0046C391 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0046C3CC;  // 0046C395 jnp 0x0046C3CC
    c.ecx = R32(c.esp + 0x48u);  // 0046C397 mov ecx, [esp+0x48]
    W32(c.esp + 0x3Cu, c.ecx);  // 0046C39B mov [esp+0x3C], ecx
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 0046C39F movss xmm1, dword ptr [esp+0x3C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0046C3A8 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0046C3CC;  // 0046C3AC jnp 0x0046C3CC
    Push(c, c.ecx);  // 0046C3AE push ecx
    CallAt(c, R32(0x922230u), 0x0046C3B5);  // 0046C3AF call [0x00922230]
    W32(c.esp + 0x40u, c.edi);  // 0046C3B5 mov [esp+0x40], edi
    x87_push(c, double(F(c.esp + 0x40u)));  // 0046C3B9 fld [esp+0x40]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 0046C3BD fadd st0, st1
    FstpF(c, c.esp);  // 0046C3BF fstp [esp]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0046C3C2 fstp st0
    CallAt(c, 0x0011E4F0, 0x0046C3C9);  // 0046C3C4 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0046C3C9 add esp, 0x04
loc_0046C3CC:
    Push(c, 0x6CA860CFu);  // 0046C3CC push 0x6CA860CF
    Push(c, c.esi);  // 0046C3D1 push esi
    CallAt(c, R32(0x9221A4u), 0x0046C3D8);  // 0046C3D2 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0046C3D8 add esp, 0x08
    c.edi = Pop(c);  // 0046C3DB pop edi
    c.esi = Pop(c);  // 0046C3DC pop esi
    c.esp = c.esp + 0x30u;  // 0046C3DD add esp, 0x30
    return Ret(c);  // 0046C3E0 ret
}

// BroLvl_oran_GetEntArray_ScrEnt_GetTarget_trigger_event3_table_knockov (0046D3E0): calls the script interface's GScr_GetEntArray ("trigger_event3_table_knockover"), ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, Scr_WaitTill, the script interface's Ent_RotateRoll (2 times), Scr_WaitTill, the script interface's GScr_PlaySound ("table_Impact"), the script interface's GScr_DisconnectPaths; in an SEH frame, its script strings released
void BroLvl_oran_GetEntArray_ScrEnt_GetTarget_trigger_event3_table_knockov(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046D3E0 push 0xFFFFFFFF
    Push(c, 0x33F783u);  // 0046D3E2 push 0x33F783
    c.eax = R32(c.fs_base);  // 0046D3E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046D3ED push eax
    W32(c.fs_base, c.esp);  // 0046D3EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0046D3F5 sub esp, 0x0C
    Push(c, c.ebx);  // 0046D3F8 push ebx
    Push(c, c.ebp);  // 0046D3F9 push ebp
    Push(c, c.esi);  // 0046D3FA push esi
    Push(c, c.edi);  // 0046D3FB push edi
    Push(c, 0x7F92E8u);  // 0046D3FC push 0x7F92E8
    c.ecx = c.esp + 0x14u;  // 0046D401 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0046D40A);  // 0046D405 call 0x0011EB50
    Push(c, 0x0u);  // 0046D40A push 0x00
    Push(c, 0x0u);  // 0046D40C push 0x00
    Push(c, 0x0u);  // 0046D40E push 0x00
    c.eax = c.esp + 0x1Cu;  // 0046D410 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0046D414 push 0xD786B4C
    Push(c, c.eax);  // 0046D419 push eax
    W32(c.esp + 0x38u, 0x0u);  // 0046D41A mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9221C4u), 0x0046D428);  // 0046D422 call [0x009221C4]
    c.ebx = c.eax;  // 0046D428 mov ebx, eax
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0046D42A or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0046D42D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0046D430 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.ebx);  // 0046D434 mov [esp+0x18], ebx
    W32(c.esp + 0x24u, c.ebp);  // 0046D438 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x0046D441);  // 0046D43C call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0046D441 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0046D445 push ecx
    c.ecx = c.esp + 0x1Cu;  // 0046D446 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119E50, 0x0046D44F);  // 0046D44A call 0x00119E50
    Push(c, 0x0u);  // 0046D44F push 0x00
    Push(c, 0x0u);  // 0046D451 push 0x00
    Push(c, 0x0u);  // 0046D453 push 0x00
    Push(c, 0xD786B4Cu);  // 0046D455 push 0xD786B4C
    Push(c, c.eax);  // 0046D45A push eax
    W32(c.esp + 0x38u, 0x1u);  // 0046D45B mov dword ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221C4u), 0x0046D469);  // 0046D463 call [0x009221C4]
    c.edi = c.eax;  // 0046D469 mov edi, eax
    c.esp = c.esp + 0x14u;  // 0046D46B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0046D46E lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.edi);  // 0046D472 mov [esp+0x18], edi
    W32(c.esp + 0x24u, c.ebp);  // 0046D476 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x0046D47F);  // 0046D47A call 0x0011D640
    c.edx = c.esp + 0x10u;  // 0046D47F lea edx, [esp+0x10]
    Push(c, c.edx);  // 0046D483 push edx
    c.ecx = c.esp + 0x1Cu;  // 0046D484 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119E50, 0x0046D48D);  // 0046D488 call 0x00119E50
    Push(c, 0x0u);  // 0046D48D push 0x00
    Push(c, 0x0u);  // 0046D48F push 0x00
    Push(c, 0x0u);  // 0046D491 push 0x00
    Push(c, 0xD786B4Cu);  // 0046D493 push 0xD786B4C
    Push(c, c.eax);  // 0046D498 push eax
    W32(c.esp + 0x38u, 0x2u);  // 0046D499 mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221C4u), 0x0046D4A7);  // 0046D4A1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0046D4A7 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0046D4AA lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0046D4AE mov esi, eax
    W32(c.esp + 0x24u, c.ebp);  // 0046D4B0 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x0046D4B9);  // 0046D4B4 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0046D4B9 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0046D4BE push eax
    Push(c, c.ecx);  // 0046D4BF push ecx
    c.eax = c.esp;  // 0046D4C0 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0046D4C2 mov [esp+0x20], esp
    W32(c.eax, c.ebx);  // 0046D4C6 mov [eax], ebx
    CallAt(c, 0x0011E570, 0x0046D4CD);  // 0046D4C8 call 0x0011E570
    Push(c, 0x0u);  // 0046D4CD push 0x00
    Push(c, 0x3F000000u);  // 0046D4CF push 0x3F000000
    Push(c, 0x3F000000u);  // 0046D4D4 push 0x3F000000
    Push(c, 0x423C0000u);  // 0046D4D9 push 0x423C0000
    Push(c, c.edi);  // 0046D4DE push edi
    CallAt(c, R32(0x9227B4u), 0x0046D4E5);  // 0046D4DF call [0x009227B4]
    Push(c, 0x0u);  // 0046D4E5 push 0x00
    Push(c, 0x3F000000u);  // 0046D4E7 push 0x3F000000
    Push(c, 0x3F000000u);  // 0046D4EC push 0x3F000000
    Push(c, 0x423C0000u);  // 0046D4F1 push 0x423C0000
    Push(c, c.esi);  // 0046D4F6 push esi
    CallAt(c, R32(0x9227B4u), 0x0046D4FD);  // 0046D4F7 call [0x009227B4]
    c.esp = c.esp + 0x30u;  // 0046D4FD add esp, 0x30
    c.eax = 0xAE6D9D1Du;  // 0046D500 mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 0046D505 push eax
    Push(c, c.ecx);  // 0046D506 push ecx
    c.eax = c.esp;  // 0046D507 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0046D509 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0046D50D mov [eax], esi
    CallAt(c, 0x0011E570, 0x0046D514);  // 0046D50F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0046D514 add esp, 0x08
    Push(c, 0x7F92D8u);  // 0046D517 push 0x7F92D8
    c.ecx = c.esp + 0x18u;  // 0046D51C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0046D525);  // 0046D520 call 0x0011EB50
    Push(c, 0x0u);  // 0046D525 push 0x00
    Push(c, 0x0u);  // 0046D527 push 0x00
    Push(c, 0x0u);  // 0046D529 push 0x00
    c.eax = c.esp + 0x20u;  // 0046D52B lea eax, [esp+0x20]
    Push(c, c.eax);  // 0046D52F push eax
    Push(c, c.edi);  // 0046D530 push edi
    W32(c.esp + 0x38u, 0x3u);  // 0046D531 mov dword ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221DCu), 0x0046D53F);  // 0046D539 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0046D53F add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0046D542 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.ebp);  // 0046D546 mov [esp+0x24], ebp
    CallAt(c, 0x0011D640, 0x0046D54F);  // 0046D54A call 0x0011D640
    Push(c, c.esi);  // 0046D54F push esi
    CallAt(c, R32(0x922570u), 0x0046D556);  // 0046D550 call [0x00922570]
    c.ecx = R32(c.esp + 0x20u);  // 0046D556 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0046D55A add esp, 0x04
    c.edi = Pop(c);  // 0046D55D pop edi
    c.esi = Pop(c);  // 0046D55E pop esi
    c.ebp = Pop(c);  // 0046D55F pop ebp
    W32(c.fs_base, c.ecx);  // 0046D560 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0046D567 pop ebx
    c.esp = c.esp + 0x18u;  // 0046D568 add esp, 0x18
    return Ret(c);  // 0046D56B ret
}

// BroLvl_oran_EndOn_FindLevelVehicleByTargetname_flakvierling (00470BE0): calls the script interface's Scr_EndOn, BroScr_FindLevelVehicleByTargetname ("flakvierling_"), the script interface's GScr_GetEntArray ("flak_gunner_"), ScrField_SetString_46861906 ("event6_friendly_fighters"), BroScr_SetFlakManned, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetGroupname ("flakvierling_guy_"), Scr_Wait, ScrWait_NotifyName ("finished spawning"), the script interface's ScrActor_SetInt_7e8, Mission_Call1580A0_Undef, BroScr_WaitTillNotify08D272E5, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_oran_EndOn_FindLevelVehicleByTargetname_flakvierling(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00470BE0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00470BE6 push 0xFFFFFFFF
    Push(c, 0x33FC3Bu);  // 00470BE8 push 0x33FC3B
    Push(c, c.eax);  // 00470BED push eax
    c.eax = R32(0x921D04u);  // 00470BEE mov eax, [0x00921D04]
    W32(c.fs_base, c.esp);  // 00470BF3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00470BFA sub esp, 0x0C
    ua = c.eax;
    Push(c, c.ebx);  // 00470BFF push ebx
    Push(c, c.ebp);  // 00470C00 push ebp
    Push(c, c.esi);  // 00470C01 push esi
    Push(c, c.edi);  // 00470C02 push edi
    if (ua != 0) {  // 00470C03 jz 0x00470C0A
        c.eax = c.eax + 0x4u;  // 00470C05 add eax, 0x04
        goto loc_00470C0C;  // 00470C08 jmp 0x00470C0C
    }
    c.eax = 0u;  // 00470C0A xor eax, eax
loc_00470C0C:
    c.eax = R32(c.eax);  // 00470C0C mov eax, [eax]
    Push(c, 0xB12702B8u);  // 00470C0E push 0xB12702B8
    Push(c, c.eax);  // 00470C13 push eax
    CallAt(c, R32(0x922188u), 0x00470C1A);  // 00470C14 call [0x00922188]
    c.edi = R32(c.esp + 0x38u);  // 00470C1A mov edi, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 00470C1E add esp, 0x04
    c.eax = c.esp;  // 00470C21 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00470C23 mov [esp+0x18], esp
    Push(c, c.edi);  // 00470C27 push edi
    Push(c, 0x7F9730u);  // 00470C28 push 0x7F9730
    Push(c, c.eax);  // 00470C2D push eax
    CallAt(c, 0x0011A7D0, 0x00470C33);  // 00470C2E call 0x0011A7D0
    c.ecx = c.esp + 0x20u;  // 00470C33 lea ecx, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 00470C37 add esp, 0x0C
    Push(c, c.ecx);  // 00470C3A push ecx
    CallAt(c, 0x001366B0, 0x00470C40);  // 00470C3B call 0x001366B0
    Push(c, c.edi);  // 00470C40 push edi
    c.edx = c.esp + 0x20u;  // 00470C41 lea edx, [esp+0x20]
    Push(c, 0x7F9720u);  // 00470C45 push 0x7F9720
    Push(c, c.edx);  // 00470C4A push edx
    CallAt(c, 0x0011A7D0, 0x00470C50);  // 00470C4B call 0x0011A7D0
    Push(c, 0x0u);  // 00470C50 push 0x00
    Push(c, 0x0u);  // 00470C52 push 0x00
    Push(c, 0x0u);  // 00470C54 push 0x00
    Push(c, 0xD786B4Cu);  // 00470C56 push 0xD786B4C
    Push(c, c.eax);  // 00470C5B push eax
    W32(c.esp + 0x4Cu, 0x0u);  // 00470C5C mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00470C6A);  // 00470C64 call [0x009221C4]
    c.esp = c.esp + 0x28u;  // 00470C6A add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 00470C6D lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 00470C71 mov ebp, eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00470C73 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00470C80);  // 00470C7B call 0x0011D640
    Push(c, c.ecx);  // 00470C80 push ecx
    c.ecx = c.esp;  // 00470C81 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00470C83 mov [esp+0x18], esp
    Push(c, 0x7F9704u);  // 00470C87 push 0x7F9704
    CallAt(c, 0x0011EB50, 0x00470C91);  // 00470C8C call 0x0011EB50
    Push(c, c.ecx);  // 00470C91 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 00470C92 mov ecx, [esp+0x18]
    c.eax = c.esp;  // 00470C96 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00470C98 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00470C9C mov [eax], ecx
    CallAt(c, 0x0012F990, 0x00470CA3);  // 00470C9E call 0x0012F990
    c.esp = c.esp + 0x4u;  // 00470CA3 add esp, 0x04
    c.eax = c.esp;  // 00470CA6 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00470CA8 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00470CAC push ecx
    c.ebx = 0x1u;  // 00470CAD mov ebx, 0x01
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 00470CB2 mov byte ptr [eax], bl
    c.edx = R32(c.esp + 0x18u);  // 00470CB4 mov edx, [esp+0x18]
    c.eax = c.esp;  // 00470CB8 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00470CBA mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00470CBE mov [eax], edx
    CallAt(c, 0x0015AA80, 0x00470CC5);  // 00470CC0 call 0x0015AA80
    c.esp = c.esp + 0x8u;  // 00470CC5 add esp, 0x08
    goto loc_00470CD0;  // 00470CC8 jmp 0x00470CD0
loc_00470CD0:
    c.esi = R32(0x922E84u);  // 00470CD0 mov esi, [0x00922E84]
    Push(c, c.esi);  // 00470CD6 push esi
    CallAt(c, R32(0x922214u), 0x00470CDD);  // 00470CD7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00470CDD add esp, 0x04
    if (c.eax != 0) goto loc_00470D45;  // 00470CE2 jnz 0x00470D45
loc_00470CE4:
    Push(c, 0x0u);  // 00470CE4 push 0x00
    Push(c, c.ebp);  // 00470CE6 push ebp
    CallAt(c, R32(0x922520u), 0x00470CED);  // 00470CE7 call [0x00922520]
    Push(c, c.edi);  // 00470CED push edi
    c.esi = c.eax;  // 00470CEE mov esi, eax
    c.eax = c.esp + 0x24u;  // 00470CF0 lea eax, [esp+0x24]
    Push(c, 0x7F96F0u);  // 00470CF4 push 0x7F96F0
    Push(c, c.eax);  // 00470CF9 push eax
    CallAt(c, 0x0011A7D0, 0x00470CFF);  // 00470CFA call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 00470CFF add esp, 0x10
    c.ecx = c.esp;  // 00470D02 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00470D04 mov [esp+0x18], esp
    Push(c, c.eax);  // 00470D08 push eax
    W32(c.esp + 0x2Cu, c.ebx);  // 00470D09 mov [esp+0x2C], ebx
    CallAt(c, 0x0011D5E0, 0x00470D12);  // 00470D0D call 0x0011D5E0
    Push(c, c.esi);  // 00470D12 push esi
    CallAt(c, R32(0x922C1Cu), 0x00470D19);  // 00470D13 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00470D19 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00470D1C lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00470D20 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00470D2D);  // 00470D28 call 0x0011D640
    Push(c, 0x3D4CCCCDu);  // 00470D2D push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x00470D37);  // 00470D32 call 0x0011E4F0
    Push(c, c.esi);  // 00470D37 push esi
    CallAt(c, R32(0x922214u), 0x00470D3E);  // 00470D38 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 00470D3E add esp, 0x08
    if (c.eax == 0) goto loc_00470CE4;  // 00470D43 jz 0x00470CE4
loc_00470D45:
    Push(c, c.esi);  // 00470D45 push esi
    CallAt(c, R32(0x922214u), 0x00470D4C);  // 00470D46 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00470D4C add esp, 0x04
    if (c.eax != 0) {  // 00470D51 jz 0x00470DA2
        Push(c, 0x7F6000u);  // 00470D53 push 0x7F6000
        Push(c, c.ecx);  // 00470D58 push ecx
        c.eax = c.esp;  // 00470D59 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 00470D5B mov [esp+0x1C], esp
        W32(c.eax, c.esi);  // 00470D5F mov [eax], esi
        CallAt(c, 0x0011E750, 0x00470D66);  // 00470D61 call 0x0011E750
        Push(c, c.ebx);  // 00470D66 push ebx
        Push(c, c.esi);  // 00470D67 push esi
        CallAt(c, R32(0x922D14u), 0x00470D6E);  // 00470D68 call [0x00922D14]
        c.esp = c.esp + 0xCu;  // 00470D6E add esp, 0x0C
        c.eax = c.esp;  // 00470D71 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 00470D73 mov [esp+0x18], esp
        Push(c, c.ecx);  // 00470D77 push ecx
        W32(c.eax, c.esi);  // 00470D78 mov [eax], esi
        c.ecx = R32(c.esp + 0x18u);  // 00470D7A mov ecx, [esp+0x18]
        c.eax = c.esp;  // 00470D7E mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 00470D80 mov [esp+0x1C], esp
        W32(c.eax, c.ecx);  // 00470D84 mov [eax], ecx
        CallAt(c, 0x00159DE0, 0x00470D8B);  // 00470D86 call 0x00159DE0
        c.edx = R32(c.esp + 0x18u);  // 00470D8B mov edx, [esp+0x18]
        c.esp = c.esp + 0x4u;  // 00470D8F add esp, 0x04
        c.eax = c.esp;  // 00470D92 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 00470D94 mov [esp+0x18], esp
        W32(c.eax, c.edx);  // 00470D98 mov [eax], edx
        CallAt(c, 0x00120630, 0x00470D9F);  // 00470D9A call 0x00120630
        c.esp = c.esp + 0x4u;  // 00470D9F add esp, 0x04
    }
    Push(c, 0x3D4CCCCDu);  // 00470DA2 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x00470DAC);  // 00470DA7 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00470DAC add esp, 0x04
    goto loc_00470CD0;  // 00470DAF jmp 0x00470CD0
}

// BroLvl_oran_GetEntArray_DynArray_Resize (004745D0): calls Scr_GetEntArray, DynArray_Resize, the script interface's GScr_IsSentient, DynArray_Resize, the script interface's GScr_IsAI, Scr_WaitFrames, DynArray_Resize, the script interface's GScr_Delete, Scr_WaitFrames, Scr_Free; sets to 1 the byte +0x20 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_GetEntArray_DynArray_Resize(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004745D0 push 0xFFFFFFFF
    Push(c, 0x34002Cu);  // 004745D2 push 0x34002C
    c.eax = R32(c.fs_base);  // 004745D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004745DD push eax
    W32(c.fs_base, c.esp);  // 004745DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004745E5 sub esp, 0x10
    Push(c, c.ebx);  // 004745E8 push ebx
    Push(c, c.esi);  // 004745E9 push esi
    c.ebx = 0u;  // 004745EA xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 004745EC mov [esp+0x20], ebx
    W32(c.esp + 0xCu, c.ebx);  // 004745F0 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 004745F4 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 004745F8 mov [esp+0x14], ebx
    ua = R32(c.esp + 0x2Cu); ub = c.ebx;
    c.ecx = c.esp + 0xCu;  // 00474600 lea ecx, [esp+0x0C]
    Push(c, c.ebx);  // 00474604 push ebx
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 00474605 mov byte ptr [esp+0x24], 0x02
    Push(c, c.ecx);  // 0047460A push ecx
    if (ua != ub) {  // 0047460B jz 0x00474618
        c.eax = 0xD786B4Cu;  // 0047460D mov eax, 0xD786B4C
        c.edx = c.esp + 0x34u;  // 00474612 lea edx, [esp+0x34]
        goto loc_00474621;  // 00474616 jmp 0x00474621
    }
    c.eax = 0x2D36ED4Eu;  // 00474618 mov eax, 0x2D36ED4E
    c.edx = c.esp + 0x38u;  // 0047461D lea edx, [esp+0x38]
loc_00474621:
    Push(c, c.eax);  // 00474621 push eax
    Push(c, c.edx);  // 00474622 push edx
    CallAt(c, 0x0011F5D0, 0x00474628);  // 00474623 call 0x0011F5D0
    c.eax = R32(c.esp + 0x24u);  // 00474628 mov eax, [esp+0x24]
    c.esi = 0x1u;  // 0047462C mov esi, 0x01
    c.esp = c.esp + 0x10u;  // 00474631 add esp, 0x10
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_0047473D;  // 00474636 jl 0x0047473D
    Push(c, c.ebx);  // 0047463C push ebx
    c.ecx = c.esp + 0xCu;  // 0047463D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D5D0, 0x00474646);  // 00474641 call 0x0011D5D0
    c.ecx = R32(c.esp + 0x14u);  // 00474646 mov ecx, [esp+0x14]
    c.eax = 0u;  // 0047464A xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0047464E setnle al
    W8(c.esp + 0x20u, uint8_t(0x3u));  // 00474651 mov byte ptr [esp+0x20], 0x03
    if (c.eax == c.ebx) goto loc_0047472F;  // 00474658 jz 0x0047472F
    Push(c, c.ebp);  // 0047465E push ebp
    Push(c, c.edi);  // 0047465F push edi
    c.edi = 0u;  // 00474660 xor edi, edi
loc_00474662:
    if (uint32_t(R8(c.esp + 0x3Cu)) != (c.ebx & 0xFF)) goto loc_004746CF;  // 00474666 jnz 0x004746CF
    c.ebp = c.esi - 0x1u;  // 00474668 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 0047466D jnb 0x00474677
        c.eax = R32(c.esp + 0x14u);  // 0047466F mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 00474673 add eax, edi
        goto loc_0047468C;  // 00474675 jmp 0x0047468C
    }
    c.ecx = c.esi + 0x3u;  // 00474677 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0047467A push ecx
    Push(c, c.esi);  // 0047467B push esi
    c.ecx = c.esp + 0x1Cu;  // 0047467C lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00474685);  // 00474680 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 00474685 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 00474689 lea eax, [edi+edx*1]
loc_0047468C:
    c.eax = R32(c.eax);  // 0047468C mov eax, [eax]
    Push(c, c.eax);  // 0047468E push eax
    CallAt(c, R32(0x922220u), 0x00474695);  // 0047468F call [0x00922220]
    c.esp = c.esp + 0x4u;  // 00474695 add esp, 0x04
    if (c.eax != 0) goto loc_00474713;  // 0047469A jnz 0x00474713
    if (c.ebp < R32(c.esp + 0x1Cu)) {  // 004746A0 jnb 0x004746AA
        c.eax = R32(c.esp + 0x14u);  // 004746A2 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 004746A6 add eax, edi
        goto loc_004746BF;  // 004746A8 jmp 0x004746BF
    }
    c.ecx = c.esi + 0x3u;  // 004746AA lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004746AD push ecx
    Push(c, c.esi);  // 004746AE push esi
    c.ecx = c.esp + 0x1Cu;  // 004746AF lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x004746B8);  // 004746B3 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 004746B8 mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 004746BC lea eax, [edi+edx*1]
loc_004746BF:
    c.eax = R32(c.eax);  // 004746BF mov eax, [eax]
    Push(c, c.eax);  // 004746C1 push eax
    CallAt(c, R32(0x92221Cu), 0x004746C8);  // 004746C2 call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 004746C8 add esp, 0x04
    if (c.eax != 0) goto loc_00474713;  // 004746CD jnz 0x00474713
loc_004746CF:
    Push(c, 0x2u);  // 004746CF push 0x02
    CallAt(c, 0x0011E540, 0x004746D6);  // 004746D1 call 0x0011E540
    c.ecx = R32(c.esp + 0x20u);  // 004746D6 mov ecx, [esp+0x20]
    c.eax = c.esi - 0x1u;  // 004746DA lea eax, [esi-0x01]
    c.esp = c.esp + 0x4u;  // 004746DD add esp, 0x04
    if (c.eax < c.ecx) {  // 004746E2 jnb 0x004746ED
        c.ecx = R32(c.esp + 0x14u);  // 004746E4 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 004746E8 lea eax, [edi+ecx*1]
        goto loc_00474701;  // 004746EB jmp 0x00474701
    }
    c.edx = c.esi + 0x3u;  // 004746ED lea edx, [esi+0x03]
    Push(c, c.edx);  // 004746F0 push edx
    Push(c, c.esi);  // 004746F1 push esi
    c.ecx = c.esp + 0x1Cu;  // 004746F2 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x004746FB);  // 004746F6 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 004746FB mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 004746FF add eax, edi
loc_00474701:
    c.eax = R32(c.eax);  // 00474701 mov eax, [eax]
    Push(c, c.eax);  // 00474703 push eax
    CallAt(c, R32(0x922540u), 0x0047470A);  // 00474704 call [0x00922540]
    Push(c, c.ebx);  // 0047470A push ebx
    CallAt(c, 0x0011E540, 0x00474710);  // 0047470B call 0x0011E540
    c.esp = c.esp + 0x8u;  // 00474710 add esp, 0x08
loc_00474713:
    c.ecx = R32(c.esp + 0x1Cu);  // 00474713 mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 00474717 inc esi
    c.eax = 0u;  // 00474718 xor eax, eax
    c.edi = c.edi + 0x4u;  // 0047471A add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0047471D lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00474722 setl al
    if (c.eax != c.ebx) goto loc_00474662;  // 00474727 jnz 0x00474662
    c.edi = Pop(c);  // 0047472D pop edi
    c.ebp = Pop(c);  // 0047472E pop ebp
loc_0047472F:
    c.ecx = c.esp + 0x8u;  // 0047472F lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 00474733 mov byte ptr [esp+0x20], 0x02
    CallAt(c, 0x0011D640, 0x0047473D);  // 00474738 call 0x0011D640
loc_0047473D:
    c.eax = R32(c.esp + 0xCu);  // 0047473D mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00474743 mov byte ptr [esp+0x20], 0x01
    if (ua != ub) {  // 00474748 jz 0x00474753
        Push(c, c.eax);  // 0047474A push eax
        CallAt(c, 0x002F5E10, 0x00474750);  // 0047474B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00474750 add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 00474753 lea ecx, [esp+0x2C]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 00474757 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x00474760);  // 0047475B call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 00474760 lea ecx, [esp+0x30]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00474764 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00474771);  // 0047476C call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00474771 mov ecx, [esp+0x18]
    c.esi = Pop(c);  // 00474775 pop esi
    c.ebx = Pop(c);  // 00474776 pop ebx
    W32(c.fs_base, c.ecx);  // 00474777 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0047477E add esp, 0x1C
    return Ret(c);  // 00474781 ret
}

// BroLvl_oran_FireAtFakeTarget (00476890): calls the script interface's Scr_EndOn (2 times), the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's ScrEnt_SetTargetname ("fireatvecs_target"), the script interface's ScrEnt_SetScriptNoteworthy ("fake_target"), DynArray_Shuffle12, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_SetOrigin, 0x46C200; sets to 1 the byte +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_FireAtFakeTarget(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00476890 push 0xFFFFFFFF
    Push(c, 0x34026Au);  // 00476892 push 0x34026A
    c.eax = R32(c.fs_base);  // 00476897 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047689D push eax
    W32(c.fs_base, c.esp);  // 0047689E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 004768A5 sub esp, 0x20
    Push(c, c.ebx);  // 004768A8 push ebx
    Push(c, c.ebp);  // 004768A9 push ebp
    Push(c, c.esi);  // 004768AA push esi
    Push(c, c.edi);  // 004768AB push edi
    c.ebx = R32(c.esp + 0x40u);  // 004768AC mov ebx, [esp+0x40]
    Push(c, 0x4C0A2EB4u);  // 004768B0 push 0x4C0A2EB4
    Push(c, c.ebx);  // 004768B5 push ebx
    W32(c.esp + 0x40u, 0x0u);  // 004768B6 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x922188u), 0x004768C4);  // 004768BE call [0x00922188]
    Push(c, 0x6730AE8u);  // 004768C4 push 0x6730AE8
    Push(c, c.ebx);  // 004768C9 push ebx
    CallAt(c, R32(0x922188u), 0x004768D0);  // 004768CA call [0x00922188]
    c.esi = R32(c.esp + 0x5Cu);  // 004768D0 mov esi, [esp+0x5C]
    c.esp = c.esp + 0x10u;  // 004768D4 add esp, 0x10
    Push(c, 0x83AB88u);  // 004768D7 push 0x83AB88
    c.ecx = c.esp + 0x44u;  // 004768DC lea ecx, [esp+0x44]
    W32(c.esp + 0x14u, c.esi);  // 004768E0 mov [esp+0x14], esi
    CallAt(c, 0x0011EB50, 0x004768E9);  // 004768E4 call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 004768E9 lea eax, [esp+0x24]
    Push(c, c.ebx);  // 004768ED push ebx
    Push(c, c.eax);  // 004768EE push eax
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 004768EF mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x922B20u), 0x004768FA);  // 004768F4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004768FA mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 004768FC mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 00476900 mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 00476903 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 00476907 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0047690A push 0x00
    c.ecx = c.esp + 0x24u;  // 0047690C lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00476910 push ecx
    c.edx = c.esp + 0x50u;  // 00476911 lea edx, [esp+0x50]
    Push(c, c.edx);  // 00476915 push edx
    W32(c.esp + 0x34u, c.eax);  // 00476916 mov [esp+0x34], eax
    CallAt(c, R32(0x9222F0u), 0x00476920);  // 0047691A call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00476920 add esp, 0x14
    c.ecx = c.esp + 0x40u;  // 00476923 lea ecx, [esp+0x40]
    c.edi = c.eax;  // 00476927 mov edi, eax
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00476929 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00476933);  // 0047692E call 0x0011D640
    Push(c, 0x7F9C2Cu);  // 00476933 push 0x7F9C2C
    c.ecx = c.esp + 0x44u;  // 00476938 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x00476941);  // 0047693C call 0x0011EB50
    Push(c, c.ecx);  // 00476941 push ecx
    c.eax = c.esp + 0x44u;  // 00476942 lea eax, [esp+0x44]
    c.ecx = c.esp;  // 00476946 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00476948 mov [esp+0x18], esp
    Push(c, c.eax);  // 0047694C push eax
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 0047694D mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0011D5E0, 0x00476957);  // 00476952 call 0x0011D5E0
    Push(c, c.edi);  // 00476957 push edi
    CallAt(c, R32(0x922B54u), 0x0047695E);  // 00476958 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0047695E add esp, 0x08
    c.ecx = c.esp + 0x40u;  // 00476961 lea ecx, [esp+0x40]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00476965 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x0047696F);  // 0047696A call 0x0011D640
    Push(c, 0x7F7958u);  // 0047696F push 0x7F7958
    c.ecx = c.esp + 0x44u;  // 00476974 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x0047697D);  // 00476978 call 0x0011EB50
    Push(c, c.ecx);  // 0047697D push ecx
    c.edx = c.esp + 0x44u;  // 0047697E lea edx, [esp+0x44]
    c.ecx = c.esp;  // 00476982 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00476984 mov [esp+0x18], esp
    Push(c, c.edx);  // 00476988 push edx
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 00476989 mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011D5E0, 0x00476993);  // 0047698E call 0x0011D5E0
    Push(c, c.edi);  // 00476993 push edi
    CallAt(c, R32(0x922C2Cu), 0x0047699A);  // 00476994 call [0x00922C2C]
    c.esp = c.esp + 0x8u;  // 0047699A add esp, 0x08
    c.ecx = c.esp + 0x40u;  // 0047699D lea ecx, [esp+0x40]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 004769A1 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x004769AB);  // 004769A6 call 0x0011D640
    c.eax = 0u;  // 004769AB xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > 0) ? 1u : 0u);  // 004769AF setnle al
    W32(c.esp + 0x40u, c.eax);  // 004769B2 mov [esp+0x40], eax
loc_004769B6:
    c.ecx = c.esp + 0x44u;  // 004769B6 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 004769BA push ecx
    CallAt(c, 0x001A97C0, 0x004769C0);  // 004769BB call 0x001A97C0
    c.eax = R32(c.esp + 0x44u);  // 004769C0 mov eax, [esp+0x44]
    c.esp = c.esp + 0x4u;  // 004769C4 add esp, 0x04
    c.esi = 0u;  // 004769C7 xor esi, esi
    if (c.eax == 0) goto loc_004769B6;  // 004769CB jz 0x004769B6
    c.ebp = 0u;  // 004769CD xor ebp, ebp
loc_004769D0:
    if (c.esi >= R32(c.esp + 0x4Cu)) {  // 004769D4 jb 0x004769E7
        c.eax = c.esi + 0x1u;  // 004769D6 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 004769D9 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 004769DC push ecx
        Push(c, c.eax);  // 004769DD push eax
        c.ecx = c.esp + 0x4Cu;  // 004769DE lea ecx, [esp+0x4C]
        CallAt(c, 0x0045CDE0, 0x004769E7);  // 004769E2 call 0x0045CDE0
    }
    c.edx = R32(c.esp + 0x44u);  // 004769E7 mov edx, [esp+0x44]
    c.eax = c.edx + c.ebp * 1;  // 004769EB lea eax, [edx+ebp*1]
    c.edx = R32(c.eax);  // 004769EE mov edx, [eax]
    c.esp = c.esp - 0xCu;  // 004769F0 sub esp, 0x0C
    c.ecx = c.esp;  // 004769F3 mov ecx, esp
    W32(c.ecx, c.edx);  // 004769F5 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 004769F7 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004769FA mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 004769FD mov [ecx+0x04], edx
    Push(c, c.edi);  // 00476A00 push edi
    W32(c.ecx + 0x8u, c.eax);  // 00476A01 mov [ecx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x00476A0A);  // 00476A04 call [0x00922B24]
    c.ecx = R32(c.esp + 0x64u);  // 00476A0A mov ecx, [esp+0x64]
    c.edx = R32(c.esp + 0x60u);  // 00476A0E mov edx, [esp+0x60]
    c.esp = c.esp + 0x10u;  // 00476A12 add esp, 0x10
    Push(c, c.ecx);  // 00476A15 push ecx
    Push(c, c.edx);  // 00476A16 push edx
    Push(c, c.ecx);  // 00476A17 push ecx
    c.eax = c.esp;  // 00476A18 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00476A1A mov [esp+0x20], esp
    Push(c, c.ecx);  // 00476A1E push ecx
    W32(c.eax, c.edi);  // 00476A1F mov [eax], edi
    c.eax = c.esp;  // 00476A21 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00476A23 mov [esp+0x24], esp
    W32(c.eax, c.ebx);  // 00476A27 mov [eax], ebx
    CallAt(c, 0x0046C200, 0x00476A2E);  // 00476A29 call 0x0046C200
    c.eax = R32(c.esp + 0x20u);  // 00476A2E mov eax, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 00476A32 add esp, 0x10
    c.esi = c.esi + 1u;  // 00476A35 inc esi
    c.ebp = c.ebp + 0xCu;  // 00476A36 add ebp, 0x0C
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_004769D0;  // 00476A3B jl 0x004769D0
    goto loc_004769B6;  // 00476A3D jmp 0x004769B6
}

// BroLvl_oran_RandomInt_DynArray_ReserveString_PROLOGUE (0047773D): calls the script interface's Scr_RandomInt, DynArray_ReserveString_PROLOGUE, the script interface's GScr_GetTagOrigin, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's Scr_RandomInt, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, Scr_Free; in an SEH frame, its script strings released
void BroLvl_oran_RandomInt_DynArray_ReserveString_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0047773D lea ecx, [ecx]
loc_00477740:
    c.edx = R32(c.esp + 0x1Cu);  // 00477740 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 00477744 push edx
    CallAt(c, R32(0x92222Cu), 0x0047774B);  // 00477745 call [0x0092222C]
    c.esi = c.eax;  // 0047774B mov esi, eax
    c.eax = R32(c.esp + 0x20u);  // 0047774D mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 00477751 add esp, 0x04
    if (c.esi >= c.eax) {  // 00477756 jb 0x0047776D
        c.eax = c.esi + 0x4u;  // 00477758 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0047775B push eax
        c.ecx = c.esi + 0x1u;  // 0047775C lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0047775F push ecx
        c.ecx = c.esp + 0x1Cu;  // 00477760 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00477769);  // 00477764 call 0x0045C2E0
        c.edi = R32(c.esp + 0x14u);  // 00477769 mov edi, [esp+0x14]
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 0047776D movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.edi + c.esi * 4;  // 00477775 lea eax, [edi+esi*4]
    Push(c, c.eax);  // 00477778 push eax
    c.edx = c.esp + 0x24u;  // 00477779 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0047777D push edx
    Push(c, c.ebx);  // 0047777E push ebx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0047777F movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00477785 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0047778B movss [esp+0x34], xmm0
    CallAt(c, R32(0x92261Cu), 0x00477797);  // 00477791 call [0x0092261C]
    Push(c, 0x18u);  // 00477797 push 0x18
    CallAt(c, R32(0x922928u), 0x0047779F);  // 00477799 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 0047779F add esp, 0x10
    if (c.eax != 0) {  // 004777A4 jz 0x004777CF
        c.edx = R32(c.esp + 0x20u);  // 004777A6 mov edx, [esp+0x20]
        c.ecx = c.eax + 0xCu;  // 004777AA lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 004777AD mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x46D090u);  // 004777B3 mov dword ptr [eax+0x04], 0x46D090
        W32(c.eax + 0x8u, c.ebx);  // 004777BA mov [eax+0x08], ebx
        W32(c.ecx, c.edx);  // 004777BD mov [ecx], edx
        c.edx = R32(c.esp + 0x24u);  // 004777BF mov edx, [esp+0x24]
        W32(c.ecx + 0x4u, c.edx);  // 004777C3 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x28u);  // 004777C6 mov edx, [esp+0x28]
        W32(c.ecx + 0x8u, c.edx);  // 004777CA mov [ecx+0x08], edx
        goto loc_004777D1;  // 004777CD jmp 0x004777D1
    }
    c.eax = 0u;  // 004777CF xor eax, eax
loc_004777D1:
    Push(c, 0x0u);  // 004777D1 push 0x00
    Push(c, c.eax);  // 004777D3 push eax
    Push(c, c.ebx);  // 004777D4 push ebx
    Push(c, 0x0u);  // 004777D5 push 0x00
    Push(c, 0x0u);  // 004777D7 push 0x00
    Push(c, 0x0u);  // 004777D9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004777E1);  // 004777DB call [0x0092216C]
    Push(c, 0x3E800000u);  // 004777E1 push 0x3E800000
    CallAt(c, R32(0x922230u), 0x004777EC);  // 004777E6 call [0x00922230]
    FstpF(c, c.esp + 0x18u);  // 004777EC fstp [esp+0x18]
    c.esp = c.esp + 0x18u;  // 004777F0 add esp, 0x18
    CallAt(c, 0x0011E4F0, 0x004777F8);  // 004777F3 call 0x0011E4F0
    Push(c, 0x5u);  // 004777F8 push 0x05
    c.ebp = c.ebp + 1u;  // 004777FA inc ebp
    CallAt(c, R32(0x92222Cu), 0x00477801);  // 004777FB call [0x0092222C]
    c.eax = c.eax + 0x3u;  // 00477801 add eax, 0x03
    c.ecx = 0u;  // 00477804 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 00477806 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.ebp) < int32_t(c.eax)) ? 1u : 0u);  // 0047780B setl cl
    c.eax = c.ecx;  // 0047780E mov eax, ecx
    if (c.eax != 0) goto loc_00477740;  // 00477812 jnz 0x00477740
    c.ebp = 0u;  // 00477818 xor ebp, ebp
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4Cu)));  // 0047781A mov al, byte ptr [esp+0x4C]
    if ((c.eax & 0xFF) != 0) {  // 00477820 jz 0x0047786C
        c.edx = c.esp + 0x2Cu;  // 00477822 lea edx, [esp+0x2C]
        Push(c, c.ebx);  // 00477826 push ebx
        Push(c, c.edx);  // 00477827 push edx
        CallAt(c, R32(0x922B20u), 0x0047782E);  // 00477828 call [0x00922B20]
        c.ecx = R32(c.eax);  // 0047782E mov ecx, [eax]
        W32(c.esp + 0x28u, c.ecx);  // 00477830 mov [esp+0x28], ecx
        c.edx = R32(c.eax + 0x4u);  // 00477834 mov edx, [eax+0x04]
        W32(c.esp + 0x2Cu, c.edx);  // 00477837 mov [esp+0x2C], edx
        c.eax = R32(c.eax + 0x8u);  // 0047783B mov eax, [eax+0x08]
        Push(c, c.ebx);  // 0047783E push ebx
        W32(c.esp + 0x34u, c.eax);  // 0047783F mov [esp+0x34], eax
        CallAt(c, R32(0x922B90u), 0x00477849);  // 00477843 call [0x00922B90]
        c.eax = c.eax + 0x32u;  // 00477849 add eax, 0x32
        W32(c.esp + 0x54u, c.eax);  // 0047784C mov [esp+0x54], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x54u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00477850 fild [esp+0x54]
        c.ecx = c.esp + 0x2Cu;  // 00477854 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 00477858 push ecx
        FstpF(c, c.esp + 0x58u);  // 00477859 fstp [esp+0x58]
        c.edx = R32(c.esp + 0x58u);  // 0047785D mov edx, [esp+0x58]
        Push(c, c.edx);  // 00477861 push edx
        Push(c, c.ebx);  // 00477862 push ebx
        CallAt(c, R32(0x922558u), 0x00477869);  // 00477863 call [0x00922558]
        c.esp = c.esp + 0x18u;  // 00477869 add esp, 0x18
    }
    ua = c.edi; ub = c.ebp;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0047786E mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua == ub) goto loc_0047789C;  // 00477876 jz 0x0047789C
    c.eax = R32(c.esp + 0x1Cu);  // 00477878 mov eax, [esp+0x1C]
    c.ebx = c.edi + c.eax * 4;  // 0047787C lea ebx, [edi+eax*4]
    ua = c.edi; ub = c.ebx;
    c.esi = c.edi;  // 00477881 mov esi, edi
    if (ua == ub) goto loc_00477893;  // 00477883 jz 0x00477893
loc_00477885:
    c.ecx = c.esi;  // 00477885 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0047788C);  // 00477887 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 0047788C add esi, 0x04
    if (c.esi != c.ebx) goto loc_00477885;  // 00477891 jnz 0x00477885
loc_00477893:
    Push(c, c.edi);  // 00477893 push edi
    CallAt(c, 0x002F5E10, 0x00477899);  // 00477894 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00477899 add esp, 0x04
loc_0047789C:
    c.ecx = R32(c.esp + 0x38u);  // 0047789C mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 004778A0 pop edi
    c.esi = Pop(c);  // 004778A1 pop esi
    c.ebp = Pop(c);  // 004778A2 pop ebp
    W32(c.fs_base, c.ecx);  // 004778A3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004778AA pop ebx
    c.esp = c.esp + 0x34u;  // 004778AB add esp, 0x34
    return Ret(c);  // 004778AE ret
}

// BroLvl_oran_EndOn_ScrIface_Alloc_oran_Vehicles (00480B90): calls the script interface's Scr_EndOn, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_FindZone ("oran_Vehicles", "stuka_d"), the script interface's GScr_SetModel, the script interface's GScr_PlaySound ("Vehicle_Explode"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x2C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_EndOn_ScrIface_Alloc_oran_Vehicles(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00480B90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00480B96 push 0xFFFFFFFF
    Push(c, 0x340BC6u);  // 00480B98 push 0x340BC6
    Push(c, c.eax);  // 00480B9D push eax
    W32(c.fs_base, c.esp);  // 00480B9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00480BA5 sub esp, 0x1C
    Push(c, c.esi);  // 00480BA8 push esi
    c.esi = R32(c.esp + 0x30u);  // 00480BA9 mov esi, [esp+0x30]
    Push(c, 0x485DE552u);  // 00480BAD push 0x485DE552
    Push(c, c.esi);  // 00480BB2 push esi
    CallAt(c, R32(0x922188u), 0x00480BB9);  // 00480BB3 call [0x00922188]
    Push(c, 0xCu);  // 00480BB9 push 0x0C
    CallAt(c, R32(0x922928u), 0x00480BC1);  // 00480BBB call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00480BC1 add esp, 0x0C
    if (c.eax != 0) {  // 00480BC6 jz 0x00480BDA
        W32(c.eax, 0x7F5BA0u);  // 00480BC8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4788F0u);  // 00480BCE mov dword ptr [eax+0x04], 0x4788F0
        W32(c.eax + 0x8u, c.esi);  // 00480BD5 mov [eax+0x08], esi
        goto loc_00480BDC;  // 00480BD8 jmp 0x00480BDC
    }
    c.eax = 0u;  // 00480BDA xor eax, eax
loc_00480BDC:
    Push(c, 0x0u);  // 00480BDC push 0x00
    Push(c, c.eax);  // 00480BDE push eax
    Push(c, c.esi);  // 00480BDF push esi
    Push(c, 0x0u);  // 00480BE0 push 0x00
    Push(c, 0x0u);  // 00480BE2 push 0x00
    Push(c, 0x0u);  // 00480BE4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00480BEC);  // 00480BE6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00480BEC add esp, 0x18
    c.eax = 0x6730AE8u;  // 00480BEF mov eax, 0x6730AE8
    Push(c, c.eax);  // 00480BF4 push eax
    Push(c, c.ecx);  // 00480BF5 push ecx
    c.eax = c.esp;  // 00480BF6 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00480BF8 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 00480BFC mov [eax], esi
    CallAt(c, 0x0011E570, 0x00480C03);  // 00480BFE call 0x0011E570
    c.eax = R32(0x921D04u);  // 00480C03 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 00480C08 add esp, 0x08
    Push(c, 0x7F8DA8u);  // 00480C0B push 0x7F8DA8
    c.ecx = c.esp + 0x8u;  // 00480C10 lea ecx, [esp+0x08]
    W8(c.eax + 0x984u, uint8_t(0x0u));  // 00480C14 mov byte ptr [eax+0x984], 0x00
    CallAt(c, 0x0011EB50, 0x00480C20);  // 00480C1B call 0x0011EB50
    Push(c, 0x7FA5E8u);  // 00480C20 push 0x7FA5E8
    c.ecx = c.esp + 0x34u;  // 00480C25 lea ecx, [esp+0x34]
    W32(c.esp + 0x2Cu, 0x0u);  // 00480C29 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011EB50, 0x00480C36);  // 00480C31 call 0x0011EB50
    c.ecx = c.esp + 0x4u;  // 00480C36 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00480C3A push ecx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 00480C3B mov byte ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x922494u), 0x00480C46);  // 00480C40 call [0x00922494]
    Push(c, c.eax);  // 00480C46 push eax
    c.edx = c.esp + 0x38u;  // 00480C47 lea edx, [esp+0x38]
    Push(c, c.edx);  // 00480C4B push edx
    Push(c, c.esi);  // 00480C4C push esi
    CallAt(c, R32(0x922548u), 0x00480C53);  // 00480C4D call [0x00922548]
    c.esp = c.esp + 0x10u;  // 00480C53 add esp, 0x10
    c.ecx = c.esp + 0x30u;  // 00480C56 lea ecx, [esp+0x30]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 00480C5A mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x00480C64);  // 00480C5F call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 00480C64 lea ecx, [esp+0x04]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00480C68 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00480C75);  // 00480C70 call 0x0011D640
    Push(c, 0x7F8DECu);  // 00480C75 push 0x7F8DEC
    c.ecx = c.esp + 0x34u;  // 00480C7A lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x00480C83);  // 00480C7E call 0x0011EB50
    Push(c, 0x0u);  // 00480C83 push 0x00
    Push(c, 0x0u);  // 00480C85 push 0x00
    Push(c, 0x0u);  // 00480C87 push 0x00
    c.eax = c.esp + 0x3Cu;  // 00480C89 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00480C8D push eax
    Push(c, c.esi);  // 00480C8E push esi
    W32(c.esp + 0x3Cu, 0x2u);  // 00480C8F mov dword ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x9221DCu), 0x00480C9D);  // 00480C97 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00480C9D add esp, 0x14
    c.ecx = c.esp + 0x30u;  // 00480CA0 lea ecx, [esp+0x30]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00480CA4 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00480CB1);  // 00480CAC call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00480CB1 lea ecx, [esp+0x14]
    Push(c, c.esi);  // 00480CB5 push esi
    Push(c, c.ecx);  // 00480CB6 push ecx
    CallAt(c, R32(0x922B20u), 0x00480CBD);  // 00480CB7 call [0x00922B20]
    c.edx = R32(c.eax);  // 00480CBD mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 00480CBF mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 00480CC3 mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 00480CC6 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 00480CCA mov edx, [eax+0x08]
    Push(c, 0x47435000u);  // 00480CCD push 0x47435000
    c.eax = c.esp + 0x14u;  // 00480CD2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00480CD6 push eax
    Push(c, 0x40400000u);  // 00480CD7 push 0x40400000
    Push(c, 0x3E800000u);  // 00480CDC push 0x3E800000
    W32(c.esp + 0x28u, c.edx);  // 00480CE1 mov [esp+0x28], edx
    CallAt(c, R32(0x922444u), 0x00480CEB);  // 00480CE5 call [0x00922444]
    c.ecx = c.esp + 0x2Cu;  // 00480CEB lea ecx, [esp+0x2C]
    Push(c, c.esi);  // 00480CEF push esi
    Push(c, c.ecx);  // 00480CF0 push ecx
    CallAt(c, R32(0x922B20u), 0x00480CF7);  // 00480CF1 call [0x00922B20]
    c.edx = R32(c.eax);  // 00480CF7 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 00480CF9 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 00480CFD mov ecx, [eax+0x04]
    Push(c, 0x42C80000u);  // 00480D00 push 0x42C80000
    W32(c.esp + 0x30u, c.ecx);  // 00480D05 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 00480D09 mov edx, [eax+0x08]
    Push(c, 0x43480000u);  // 00480D0C push 0x43480000
    c.eax = c.esp + 0x30u;  // 00480D11 lea eax, [esp+0x30]
    Push(c, 0x43750000u);  // 00480D15 push 0x43750000
    Push(c, c.eax);  // 00480D1A push eax
    W32(c.esp + 0x40u, c.edx);  // 00480D1B mov [esp+0x40], edx
    CallAt(c, R32(0x922428u), 0x00480D25);  // 00480D1F call [0x00922428]
    Push(c, 0xCu);  // 00480D25 push 0x0C
    CallAt(c, R32(0x922928u), 0x00480D2D);  // 00480D27 call [0x00922928]
    c.esp = c.esp + 0x34u;  // 00480D2D add esp, 0x34
    if (c.eax != 0) {  // 00480D32 jz 0x00480D46
        W32(c.eax, 0x7F5BA0u);  // 00480D34 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x46D640u);  // 00480D3A mov dword ptr [eax+0x04], 0x46D640
        W32(c.eax + 0x8u, c.esi);  // 00480D41 mov [eax+0x08], esi
        goto loc_00480D48;  // 00480D44 jmp 0x00480D48
    }
    c.eax = 0u;  // 00480D46 xor eax, eax
loc_00480D48:
    Push(c, 0x0u);  // 00480D48 push 0x00
    Push(c, c.eax);  // 00480D4A push eax
    Push(c, c.esi);  // 00480D4B push esi
    Push(c, 0x0u);  // 00480D4C push 0x00
    Push(c, 0x0u);  // 00480D4E push 0x00
    Push(c, 0x0u);  // 00480D50 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00480D58);  // 00480D52 call [0x0092216C]
    c.ecx = R32(c.esp + 0x38u);  // 00480D58 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 00480D5C add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00480D5F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00480D66 pop esi
    c.esp = c.esp + 0x28u;  // 00480D67 add esp, 0x28
    return Ret(c);  // 00480D6A ret
}

// Bro_oran_planes__Kill (00481C20): calls Scr_HashName ("oran_planes::Kill"), the script interface's GScr_GetEntVar, ScrField_553B0140_IsDefined_ORAN, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_FreeSound, the script interface's Scr_RandomInt, the script interface's GScr_PlaySound ("fire_trail_stuka_l2"), the script interface's GScr_PlaySound ("plane_hit"), the script interface's GScr_PlaySound ("Vehicle_Explode"), Scr_WaitTill, BroLvl_oran_StukaBreakApart, Scr_WaitFrames, the script interface's GScr_Delete; in an SEH frame, its script strings released
void Bro_oran_planes__Kill(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00481C20 push 0xFFFFFFFF
    Push(c, 0x340CA2u);  // 00481C22 push 0x340CA2
    c.eax = R32(c.fs_base);  // 00481C27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00481C2D push eax
    W32(c.fs_base, c.esp);  // 00481C2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00481C35 sub esp, 0x08
    Push(c, c.esi);  // 00481C38 push esi
    Push(c, c.edi);  // 00481C39 push edi
    c.eax = c.esp + 0xCu;  // 00481C3A lea eax, [esp+0x0C]
    Push(c, 0x7FA6D8u);  // 00481C3E push 0x7FA6D8
    Push(c, c.eax);  // 00481C43 push eax
    CallAt(c, 0x0011D890, 0x00481C49);  // 00481C44 call 0x0011D890
    c.eax = R32(c.eax);  // 00481C49 mov eax, [eax]
    c.edi = R32(c.esp + 0x28u);  // 00481C4B mov edi, [esp+0x28]
    Push(c, c.eax);  // 00481C4F push eax
    Push(c, 0x6730AE8u);  // 00481C50 push 0x6730AE8
    Push(c, c.edi);  // 00481C55 push edi
    CallAt(c, R32(0x9221C0u), 0x00481C5C);  // 00481C56 call [0x009221C0]
    c.esp = c.esp + 0x10u;  // 00481C5C add esp, 0x10
    c.eax = c.esp;  // 00481C5F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00481C61 mov [esp+0x24], esp
    c.esi = c.esp + 0x24u;  // 00481C65 lea esi, [esp+0x24]
    W32(c.eax, c.edi);  // 00481C69 mov [eax], edi
    CallAt(c, 0x00470500, 0x00481C70);  // 00481C6B call 0x00470500
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00481C70 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00481C72 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 00481C77 jz 0x00481CBB
        Push(c, c.edi);  // 00481C79 push edi
        CallAt(c, 0x0011DB20, 0x00481C7F);  // 00481C7A call 0x0011DB20
        c.esi = c.eax;  // 00481C7F mov esi, eax
        c.esp = c.esp + 0x4u;  // 00481C81 add esp, 0x04
        if (c.esi == 0) {  // 00481C86 jnz 0x00481C8D
            c.esi = 0x922E94u;  // 00481C88 mov esi, 0x922E94
        }
        Push(c, 0x553B0140u);  // 00481C8D push 0x553B0140
        c.ecx = c.esi;  // 00481C92 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00481C99);  // 00481C94 call 0x0011DB70
        if (c.eax == 0) {  // 00481C9B jnz 0x00481CAF
            c.eax = R32(0x922EC0u);  // 00481C9D mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00481CA2 push eax
            Push(c, 0x553B0140u);  // 00481CA3 push 0x553B0140
            c.ecx = c.esi;  // 00481CA8 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00481CAF);  // 00481CAA call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00481CAF mov eax, [eax]
        Push(c, c.eax);  // 00481CB1 push eax
        CallAt(c, R32(0x9221F4u), 0x00481CB8);  // 00481CB2 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 00481CB8 add esp, 0x04
    }
    Push(c, 0x3u);  // 00481CBB push 0x03
    CallAt(c, R32(0x92222Cu), 0x00481CC3);  // 00481CBD call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 00481CC3 add esp, 0x04
    if (c.eax == 0) {  // 00481CC8 jnz 0x00481D8F
        Push(c, 0x7F8DD8u);  // 00481CCE push 0x7F8DD8
        c.ecx = c.esp + 0x24u;  // 00481CD3 lea ecx, [esp+0x24]
        CallAt(c, 0x0011EB50, 0x00481CDC);  // 00481CD7 call 0x0011EB50
        Push(c, 0x0u);  // 00481CDC push 0x00
        Push(c, 0x0u);  // 00481CDE push 0x00
        Push(c, 0x0u);  // 00481CE0 push 0x00
        c.ecx = c.esp + 0x2Cu;  // 00481CE2 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 00481CE6 push ecx
        Push(c, c.edi);  // 00481CE7 push edi
        W32(c.esp + 0x2Cu, 0x0u);  // 00481CE8 mov dword ptr [esp+0x2C], 0x00
        CallAt(c, R32(0x9221DCu), 0x00481CF6);  // 00481CF0 call [0x009221DC]
        c.esi = c.esi | 0xFFFFFFFFu;  // 00481CF6 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x14u;  // 00481CF9 add esp, 0x14
        c.ecx = c.esp + 0x20u;  // 00481CFC lea ecx, [esp+0x20]
        W32(c.esp + 0x18u, c.esi);  // 00481D00 mov [esp+0x18], esi
        CallAt(c, 0x0011D640, 0x00481D09);  // 00481D04 call 0x0011D640
        Push(c, 0x7FA2F8u);  // 00481D09 push 0x7FA2F8
        c.ecx = c.esp + 0x24u;  // 00481D0E lea ecx, [esp+0x24]
        CallAt(c, 0x0011EB50, 0x00481D17);  // 00481D12 call 0x0011EB50
        Push(c, 0x0u);  // 00481D17 push 0x00
        Push(c, 0x0u);  // 00481D19 push 0x00
        Push(c, 0x0u);  // 00481D1B push 0x00
        c.edx = c.esp + 0x2Cu;  // 00481D1D lea edx, [esp+0x2C]
        Push(c, c.edx);  // 00481D21 push edx
        Push(c, c.edi);  // 00481D22 push edi
        W32(c.esp + 0x2Cu, 0x1u);  // 00481D23 mov dword ptr [esp+0x2C], 0x01
        CallAt(c, R32(0x9221DCu), 0x00481D31);  // 00481D2B call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 00481D31 add esp, 0x14
        c.ecx = c.esp + 0x20u;  // 00481D34 lea ecx, [esp+0x20]
        W32(c.esp + 0x18u, c.esi);  // 00481D38 mov [esp+0x18], esi
        CallAt(c, 0x0011D640, 0x00481D41);  // 00481D3C call 0x0011D640
        Push(c, 0x7F8DECu);  // 00481D41 push 0x7F8DEC
        c.ecx = c.esp + 0xCu;  // 00481D46 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x00481D4F);  // 00481D4A call 0x0011EB50
        Push(c, 0x0u);  // 00481D4F push 0x00
        Push(c, 0x0u);  // 00481D51 push 0x00
        Push(c, 0x0u);  // 00481D53 push 0x00
        c.eax = c.esp + 0x14u;  // 00481D55 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00481D59 push eax
        Push(c, c.edi);  // 00481D5A push edi
        W32(c.esp + 0x2Cu, 0x2u);  // 00481D5B mov dword ptr [esp+0x2C], 0x02
        CallAt(c, R32(0x9221DCu), 0x00481D69);  // 00481D63 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 00481D69 add esp, 0x14
        c.ecx = c.esp + 0x8u;  // 00481D6C lea ecx, [esp+0x08]
        W32(c.esp + 0x18u, c.esi);  // 00481D70 mov [esp+0x18], esi
        CallAt(c, 0x0011D640, 0x00481D79);  // 00481D74 call 0x0011D640
        c.eax = 0x710AFFEFu;  // 00481D79 mov eax, 0x710AFFEF
        Push(c, c.eax);  // 00481D7E push eax
        Push(c, c.ecx);  // 00481D7F push ecx
        c.eax = c.esp;  // 00481D80 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 00481D82 mov [esp+0x28], esp
        W32(c.eax, c.edi);  // 00481D86 mov [eax], edi
        CallAt(c, 0x0011E570, 0x00481D8D);  // 00481D88 call 0x0011E570
        goto loc_00481DA4;  // 00481D8D jmp 0x00481DA4
    }
    Push(c, c.ecx);  // 00481D8F push ecx
    c.eax = c.esp;  // 00481D90 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00481D92 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 00481D96 mov [eax], edi
    CallAt(c, 0x0047B610, 0x00481D9D);  // 00481D98 call 0x0047B610
    Push(c, 0x0u);  // 00481D9D push 0x00
    CallAt(c, 0x0011E540, 0x00481DA4);  // 00481D9F call 0x0011E540
loc_00481DA4:
    Push(c, c.edi);  // 00481DA4 push edi
    CallAt(c, R32(0x922540u), 0x00481DAB);  // 00481DA5 call [0x00922540]
    c.ecx = R32(c.esp + 0x1Cu);  // 00481DAB mov ecx, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 00481DAF add esp, 0x0C
    c.edi = Pop(c);  // 00481DB2 pop edi
    W32(c.fs_base, c.ecx);  // 00481DB3 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00481DBA pop esi
    c.esp = c.esp + 0x14u;  // 00481DBB add esp, 0x14
    return Ret(c);  // 00481DBE ret
}

// BroLvl_oran_ScrEnt_GetTargetname_HashScriptString (004910B0): calls ScrCall_ScrEnt_GetTargetname, Scr_HashScriptString, PtrMap_Index_ORAN (2 times), the script interface's Ent_RotateYaw, Scr_WaitTill, the script interface's GScr_DisconnectPaths, PtrMap_Index_ORAN (2 times), ScrField_h6067ece3_IsDefined, ScrField_h6067ece3, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_oran_ScrEnt_GetTargetname_HashScriptString(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004910B0 push 0xFFFFFFFF
    Push(c, 0x341901u);  // 004910B2 push 0x341901
    c.eax = R32(c.fs_base);  // 004910B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004910BD push eax
    W32(c.fs_base, c.esp);  // 004910BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004910C5 sub esp, 0x08
    Push(c, c.ebx);  // 004910C8 push ebx
    Push(c, c.esi);  // 004910C9 push esi
    Push(c, c.edi);  // 004910CA push edi
    c.eax = c.esp + 0x10u;  // 004910CB lea eax, [esp+0x10]
    Push(c, c.eax);  // 004910CF push eax
    c.ecx = c.esp + 0x28u;  // 004910D0 lea ecx, [esp+0x28]
    CallAt(c, 0x00119EF0, 0x004910D9);  // 004910D4 call 0x00119EF0
    Push(c, c.eax);  // 004910D9 push eax
    c.ecx = c.esp + 0x10u;  // 004910DA lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004910DE push ecx
    W32(c.esp + 0x24u, 0x0u);  // 004910DF mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D8B0, 0x004910EC);  // 004910E7 call 0x0011D8B0
    c.esp = c.esp + 0x8u;  // 004910EC add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004910EF lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004910F3 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00491100);  // 004910FB call 0x0011D640
    c.ecx = R32(0x921D04u);  // 00491100 mov ecx, [0x00921D04]
    c.edx = c.esp + 0xCu;  // 00491106 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0049110A push edx
    c.ecx = c.ecx + 0x860u;  // 0049110B add ecx, 0x860
    CallAt(c, 0x004B2B20, 0x00491116);  // 00491111 call 0x004B2B20
    ua = uint32_t(R8(c.eax)); ub = 0x0u;
    c.esi = R32(c.esp + 0x24u);  // 00491119 mov esi, [esp+0x24]
    if (ua != ub) {  // 0049111D jz 0x004911B2
        c.ecx = R32(0x921D04u);  // 00491123 mov ecx, [0x00921D04]
        c.eax = c.esp + 0xCu;  // 00491129 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0049112D push eax
        c.ecx = c.ecx + 0x860u;  // 0049112E add ecx, 0x860
        CallAt(c, 0x004B2B20, 0x00491139);  // 00491134 call 0x004B2B20
        x87_push(c, double(F(c.eax + 0x4u)));  // 00491139 fld [eax+0x04]
        c.eax = c.eax + 0x4u;  // 0049113C add eax, 0x04
        { ST(c, 0) = -ST(c, 0); }  // 0049113F fchs
        Push(c, 0x0u);  // 00491141 push 0x00
        Push(c, 0x0u);  // 00491143 push 0x00
        FstpF(c, c.esp + 0x2Cu);  // 00491145 fstp [esp+0x2C]
        c.ecx = R32(c.esp + 0x2Cu);  // 00491149 mov ecx, [esp+0x2C]
        Push(c, 0x3C23D70Au);  // 0049114D push 0x3C23D70A
        Push(c, c.ecx);  // 00491152 push ecx
        Push(c, c.esi);  // 00491153 push esi
        CallAt(c, R32(0x9227B0u), 0x0049115A);  // 00491154 call [0x009227B0]
        c.esp = c.esp + 0x14u;  // 0049115A add esp, 0x14
        c.eax = 0xAE6D9D1Du;  // 0049115D mov eax, 0xAE6D9D1D
        Push(c, c.eax);  // 00491162 push eax
        Push(c, c.ecx);  // 00491163 push ecx
        c.eax = c.esp;  // 00491164 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 00491166 mov [esp+0x2C], esp
        W32(c.eax, c.esi);  // 0049116A mov [eax], esi
        CallAt(c, 0x0011E570, 0x00491171);  // 0049116C call 0x0011E570
        Push(c, c.esi);  // 00491171 push esi
        CallAt(c, R32(0x922570u), 0x00491178);  // 00491172 call [0x00922570]
        c.ecx = R32(0x921D04u);  // 00491178 mov ecx, [0x00921D04]
        c.esp = c.esp + 0xCu;  // 0049117E add esp, 0x0C
        c.edx = c.esp + 0xCu;  // 00491181 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 00491185 push edx
        c.ecx = c.ecx + 0x860u;  // 00491186 add ecx, 0x860
        CallAt(c, 0x004B2B20, 0x00491191);  // 0049118C call 0x004B2B20
        W8(c.eax, uint8_t(0x0u));  // 00491191 mov byte ptr [eax], 0x00
        c.ecx = R32(0x921D04u);  // 00491194 mov ecx, [0x00921D04]
        c.eax = c.esp + 0xCu;  // 0049119A lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0049119E push eax
        c.ecx = c.ecx + 0x860u;  // 0049119F add ecx, 0x860
        CallAt(c, 0x004B2B20, 0x004911AA);  // 004911A5 call 0x004B2B20
        c.xmm[0] = X86Xmm{};  // 004911AA xorps xmm0, xmm0
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 004911AD movss [eax+0x04], xmm0
    }
    Push(c, c.ecx);  // 004911B2 push ecx
    W32(c.esp + 0x28u, c.esp);  // 004911B3 mov [esp+0x28], esp
    c.eax = c.esp;  // 004911B7 mov eax, esp
    c.ecx = c.esp + 0x28u;  // 004911B9 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004911BD push ecx
    W32(c.eax, c.esi);  // 004911BE mov [eax], esi
    CallAt(c, 0x00191190, 0x004911C5);  // 004911C0 call 0x00191190
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004911C5 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 004911C7 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0049122C;  // 004911CC jz 0x0049122C
    c.ebx = R32(0x921D04u);  // 004911CE mov ebx, [0x00921D04]
    if (c.ebx != 0) {  // 004911D6 jz 0x004911DD
        c.ebx = c.ebx + 0x4u;  // 004911D8 add ebx, 0x04
        goto loc_004911DF;  // 004911DB jmp 0x004911DF
    }
    c.ebx = 0u;  // 004911DD xor ebx, ebx
loc_004911DF:
    Push(c, c.ecx);  // 004911DF push ecx
    c.eax = c.esp;  // 004911E0 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004911E2 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 004911E6 mov [eax], esi
    CallAt(c, 0x00191150, 0x004911ED);  // 004911E8 call 0x00191150
    c.esi = R32(c.ebx);  // 004911ED mov esi, [ebx]
    Push(c, 0x10u);  // 004911EF push 0x10
    c.edi = c.eax;  // 004911F1 mov edi, eax
    CallAt(c, R32(0x922928u), 0x004911F9);  // 004911F3 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 004911F9 add esp, 0x08
    if (c.eax != 0) {  // 004911FE jz 0x00491217
        W32(c.eax, 0x7F4A1Cu);  // 00491200 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x472D90u);  // 00491206 mov dword ptr [eax+0x04], 0x472D90
        W32(c.eax + 0x8u, c.esi);  // 0049120D mov [eax+0x08], esi
        c.edx = R32(c.edi);  // 00491210 mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 00491212 mov [eax+0x0C], edx
        goto loc_00491219;  // 00491215 jmp 0x00491219
    }
    c.eax = 0u;  // 00491217 xor eax, eax
loc_00491219:
    Push(c, 0x0u);  // 00491219 push 0x00
    Push(c, c.eax);  // 0049121B push eax
    Push(c, c.esi);  // 0049121C push esi
    Push(c, 0x0u);  // 0049121D push 0x00
    Push(c, 0x0u);  // 0049121F push 0x00
    Push(c, 0x0u);  // 00491221 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00491229);  // 00491223 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00491229 add esp, 0x18
loc_0049122C:
    c.ecx = R32(c.esp + 0x14u);  // 0049122C mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 00491230 pop edi
    c.esi = Pop(c);  // 00491231 pop esi
    W32(c.fs_base, c.ecx);  // 00491232 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00491239 pop ebx
    c.esp = c.esp + 0x14u;  // 0049123A add esp, 0x14
    return Ret(c);  // 0049123D ret
}

// BroLvl_oran_Hangar1UpperDoor (00492EB0): calls the script interface's GScr_GetEntArray ("door_hanger1_upper", "targetname", "node_door_hanger1_upper"), the script interface's GScr_GetNode, DynArray_Resize, BroLvl_oran_SoldierOpenDoor, the script interface's GScr_GetNode ("targetname", "node_event4_hanger2_moveup_0_0"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode; sets to 1 the bytes +0x34, +0x30 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_Hangar1UpperDoor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00492EB0 push 0xFFFFFFFF
    Push(c, 0x341B73u);  // 00492EB2 push 0x341B73
    c.eax = R32(c.fs_base);  // 00492EB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00492EBD push eax
    W32(c.fs_base, c.esp);  // 00492EBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00492EC5 sub esp, 0x18
    Push(c, c.ebx);  // 00492EC8 push ebx
    Push(c, c.ebp);  // 00492EC9 push ebp
    Push(c, c.esi);  // 00492ECA push esi
    Push(c, c.edi);  // 00492ECB push edi
    Push(c, 0x7FB174u);  // 00492ECC push 0x7FB174
    c.ecx = c.esp + 0x1Cu;  // 00492ED1 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00492EDA);  // 00492ED5 call 0x0011EB50
    Push(c, 0x82DDA8u);  // 00492EDA push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00492EDF lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, 0x0u);  // 00492EE3 mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011EB50, 0x00492EF0);  // 00492EEB call 0x0011EB50
    Push(c, 0x7FB15Cu);  // 00492EF0 push 0x7FB15C
    c.ecx = c.esp + 0x14u;  // 00492EF5 lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00492EF9 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011EB50, 0x00492F03);  // 00492EFE call 0x0011EB50
    LoadSS(c, 0, R32(0x83EFC8u));  // 00492F03 movss xmm0, dword ptr [0x0083EFC8]
    Push(c, 0x0u);  // 00492F0B push 0x00
    Push(c, 0x0u);  // 00492F0D push 0x00
    Push(c, 0x0u);  // 00492F0F push 0x00
    c.eax = c.esp + 0x24u;  // 00492F11 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00492F15 push 0xD786B4C
    Push(c, c.eax);  // 00492F1A push eax
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 00492F1B mov byte ptr [esp+0x44], 0x02
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00492F20 movss [esp+0x38], xmm0
    CallAt(c, R32(0x9221C4u), 0x00492F2C);  // 00492F26 call [0x009221C4]
    c.xmm[0] = X86Xmm{};  // 00492F2C xorps xmm0, xmm0
    c.ebx = R32(0x922E84u);  // 00492F2F mov ebx, [0x00922E84]
    Push(c, 0x0u);  // 00492F35 push 0x00
    Push(c, 0x0u);  // 00492F37 push 0x00
    c.ecx = c.esp + 0x30u;  // 00492F39 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00492F3D push ecx
    c.edx = c.esp + 0x30u;  // 00492F3E lea edx, [esp+0x30]
    Push(c, c.edx);  // 00492F42 push edx
    c.ebp = c.eax;  // 00492F43 mov ebp, eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00492F45 movss [esp+0x44], xmm0
    CallAt(c, R32(0x9221CCu), 0x00492F51);  // 00492F4B call [0x009221CC]
    c.esi = c.eax;  // 00492F51 mov esi, eax
    c.esp = c.esp + 0x24u;  // 00492F53 add esp, 0x24
    if (c.esi == 0xFFFFFFFFu) {  // 00492F59 jnz 0x00492F5D
        c.esi = 0u;  // 00492F5B xor esi, esi
    }
    c.edi = R32(0x921D04u);  // 00492F5D mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x8D0u);  // 00492F63 mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 00492F69 add edi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 00492F71 jnbe 0x00492F7E
        Push(c, 0x4u);  // 00492F73 push 0x04
        Push(c, 0x1u);  // 00492F75 push 0x01
        c.ecx = c.edi;  // 00492F77 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00492F7E);  // 00492F79 call 0x00015A90
    }
    c.ecx = R32(0x922EB4u);  // 00492F7E mov ecx, [0x00922EB4]
    c.edx = R32(c.esp + 0x24u);  // 00492F84 mov edx, [esp+0x24]
    c.eax = R32(c.edi);  // 00492F88 mov eax, [edi]
    c.eax = R32(c.eax);  // 00492F8A mov eax, [eax]
    Push(c, c.ecx);  // 00492F8C push ecx
    Push(c, c.edx);  // 00492F8D push edx
    Push(c, c.ecx);  // 00492F8E push ecx
    c.ecx = c.esp;  // 00492F8F mov ecx, esp
    W32(c.ecx, c.ebp);  // 00492F91 mov [ecx], ebp
    c.ecx = R32(c.esp + 0x2Cu);  // 00492F93 mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00492F97 push ecx
    Push(c, c.ecx);  // 00492F98 push ecx
    c.ecx = c.esp;  // 00492F99 mov ecx, esp
    Push(c, c.esi);  // 00492F9B push esi
    W32(c.ecx, c.ebx);  // 00492F9C mov [ecx], ebx
    Push(c, c.ecx);  // 00492F9E push ecx
    c.ecx = c.esp;  // 00492F9F mov ecx, esp
    W32(c.ecx, c.eax);  // 00492FA1 mov [ecx], eax
    CallAt(c, 0x004906C0, 0x00492FA8);  // 00492FA3 call 0x004906C0
    c.esp = c.esp + 0x1Cu;  // 00492FA8 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00492FAB lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00492FAF mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x00492FB9);  // 00492FB4 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00492FB9 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 00492FBD mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x00492FC7);  // 00492FC2 call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 00492FC7 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x18u;  // 00492FCA lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edi);  // 00492FCE mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x00492FD7);  // 00492FD2 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00492FD7 push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 00492FDC lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00492FE5);  // 00492FE0 call 0x0011EB50
    c.ebx = 0x3u;  // 00492FE5 mov ebx, 0x03
    Push(c, 0x7FB13Cu);  // 00492FEA push 0x7FB13C
    c.ecx = c.esp + 0x24u;  // 00492FEF lea ecx, [esp+0x24]
    W32(c.esp + 0x34u, c.ebx);  // 00492FF3 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x00492FFC);  // 00492FF7 call 0x0011EB50
    Push(c, 0x0u);  // 00492FFC push 0x00
    Push(c, 0x0u);  // 00492FFE push 0x00
    c.edx = c.esp + 0x2Cu;  // 00493000 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00493004 push edx
    c.eax = c.esp + 0x2Cu;  // 00493005 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00493009 push eax
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 0049300A mov byte ptr [esp+0x40], 0x04
    CallAt(c, R32(0x9221CCu), 0x00493015);  // 0049300F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00493015 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x1Cu, c.eax);  // 0049301A mov [esp+0x1C], eax
    if (ua == ub) {  // 0049301E jnz 0x00493028
        W32(c.esp + 0x1Cu, 0x0u);  // 00493020 mov dword ptr [esp+0x1C], 0x00
    }
    c.esi = R32(0x921D04u);  // 00493028 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 0049302E mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00493034 add esi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 0049303C jnbe 0x00493049
        Push(c, 0x4u);  // 0049303E push 0x04
        Push(c, 0x1u);  // 00493040 push 0x01
        c.ecx = c.esi;  // 00493042 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00493049);  // 00493044 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00493049 mov esi, [esi]
    c.esi = R32(c.esi);  // 0049304B mov esi, [esi]
    c.ecx = c.esp + 0x1Cu;  // 0049304D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00493051 push ecx
    Push(c, c.esi);  // 00493052 push esi
    CallAt(c, R32(0x922688u), 0x00493059);  // 00493053 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00493059 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0049305C lea ecx, [esp+0x20]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00493060 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x00493069);  // 00493064 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 00493069 lea ecx, [esp+0x24]
    W32(c.esp + 0x30u, c.edi);  // 0049306D mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x00493076);  // 00493071 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 00493076 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 0049307A pop edi
    c.esi = Pop(c);  // 0049307B pop esi
    c.ebp = Pop(c);  // 0049307C pop ebp
    W32(c.fs_base, c.ecx);  // 0049307D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00493084 pop ebx
    c.esp = c.esp + 0x24u;  // 00493085 add esp, 0x24
    return Ret(c);  // 00493088 ret
}

// BroLvl_oran_UnloadPassenger_2 (0049F4C0): calls ScrCall_ScrEnt_GetAnimname (2 times), ScrField_Slot_55576ED6, the script interface's ScrEnt_SetAnimname ("passenger"), ScrField_Slot_D91E5C5B ("tag_passenger"), ScrField_Slot_E2A39A33, DynArray_PushBack, ScrField_Slot_D91E5C5B, the script interface's GScr_LinkToTagWithOffset, Scr_CallThread_ent_hash_ORAN_4B09E0; in an SEH frame, its script strings released
void BroLvl_oran_UnloadPassenger_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0049F4C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0049F4C6 push 0xFFFFFFFF
    Push(c, 0x342085u);  // 0049F4C8 push 0x342085
    Push(c, c.eax);  // 0049F4CD push eax
    W32(c.fs_base, c.esp);  // 0049F4CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 0049F4D5 sub esp, 0x20
    Push(c, c.ebx);  // 0049F4D8 push ebx
    Push(c, c.esi);  // 0049F4D9 push esi
    Push(c, c.edi);  // 0049F4DA push edi
    c.eax = c.esp + 0xCu;  // 0049F4DB lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0049F4DF push eax
    c.ecx = c.esp + 0x44u;  // 0049F4E0 lea ecx, [esp+0x44]
    CallAt(c, 0x0011A170, 0x0049F4E9);  // 0049F4E4 call 0x0011A170
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0xCu;  // 0049F4EC lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0049F4F0 setnz bl
    CallAt(c, 0x0011D640, 0x0049F4F8);  // 0049F4F3 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.esi = R32(c.esp + 0x40u);  // 0049F4FA mov esi, [esp+0x40]
    if (ua != 0) {  // 0049F4FE jz 0x0049F540
        c.ecx = c.esp + 0xCu;  // 0049F500 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0049F504 push ecx
        c.ecx = c.esp + 0x44u;  // 0049F505 lea ecx, [esp+0x44]
        CallAt(c, 0x0011A170, 0x0049F50E);  // 0049F509 call 0x0011A170
        Push(c, c.eax);  // 0049F50E push eax
        Push(c, c.ecx);  // 0049F50F push ecx
        c.eax = c.esp;  // 0049F510 mov eax, esp
        W32(c.esp + 0x3Cu, 0x0u);  // 0049F512 mov dword ptr [esp+0x3C], 0x00
        W32(c.esp + 0x18u, c.esp);  // 0049F51A mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 0049F51E mov [eax], esi
        CallAt(c, 0x00129610, 0x0049F525);  // 0049F520 call 0x00129610
        c.esp = c.esp + 0x4u;  // 0049F525 add esp, 0x04
        c.ecx = c.eax;  // 0049F528 mov ecx, eax
        CallAt(c, 0x0011D600, 0x0049F52F);  // 0049F52A call 0x0011D600
        c.ecx = c.esp + 0xCu;  // 0049F52F lea ecx, [esp+0x0C]
        W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0049F533 mov dword ptr [esp+0x34], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0049F540);  // 0049F53B call 0x0011D640
    }
    c.edi = R32(c.esp + 0x44u);  // 0049F540 mov edi, [esp+0x44]
    Push(c, c.edi);  // 0049F544 push edi
    c.edx = c.esp + 0x10u;  // 0049F545 lea edx, [esp+0x10]
    Push(c, 0x7FB8B4u);  // 0049F549 push 0x7FB8B4
    Push(c, c.edx);  // 0049F54E push edx
    CallAt(c, 0x0011A7D0, 0x0049F554);  // 0049F54F call 0x0011A7D0
    c.esp = c.esp + 0x8u;  // 0049F554 add esp, 0x08
    c.ecx = c.esp;  // 0049F557 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0049F559 mov [esp+0x14], esp
    Push(c, c.eax);  // 0049F55D push eax
    W32(c.esp + 0x3Cu, 0x1u);  // 0049F55E mov dword ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D5E0, 0x0049F56B);  // 0049F566 call 0x0011D5E0
    Push(c, c.esi);  // 0049F56B push esi
    CallAt(c, R32(0x922C44u), 0x0049F572);  // 0049F56C call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0049F572 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0049F575 lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0049F579 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049F586);  // 0049F581 call 0x0011D640
    Push(c, c.edi);  // 0049F586 push edi
    c.eax = c.esp + 0x10u;  // 0049F587 lea eax, [esp+0x10]
    Push(c, 0x7F5C18u);  // 0049F58B push 0x7F5C18
    Push(c, c.eax);  // 0049F590 push eax
    CallAt(c, 0x0011A7D0, 0x0049F596);  // 0049F591 call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 0049F596 add esp, 0x0C
    Push(c, c.eax);  // 0049F599 push eax
    Push(c, c.ecx);  // 0049F59A push ecx
    c.eax = c.esp;  // 0049F59B mov eax, esp
    W32(c.esp + 0x3Cu, 0x2u);  // 0049F59D mov dword ptr [esp+0x3C], 0x02
    W32(c.esp + 0x18u, c.esp);  // 0049F5A5 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0049F5A9 mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049F5B0);  // 0049F5AB call 0x0012CBB0
    c.esp = c.esp + 0x4u;  // 0049F5B0 add esp, 0x04
    c.ecx = c.eax;  // 0049F5B3 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0049F5BA);  // 0049F5B5 call 0x0011D600
    c.ecx = c.esp + 0xCu;  // 0049F5BA lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0049F5BE mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049F5CB);  // 0049F5C6 call 0x0011D640
    c.edi = R32(c.esp + 0x3Cu);  // 0049F5CB mov edi, [esp+0x3C]
    c.ecx = c.esp + 0x40u;  // 0049F5CF lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0049F5D3 push ecx
    Push(c, c.ecx);  // 0049F5D4 push ecx
    c.eax = c.esp;  // 0049F5D5 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0049F5D7 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 0049F5DB mov [eax], edi
    CallAt(c, 0x00146C40, 0x0049F5E2);  // 0049F5DD call 0x00146C40
    c.esp = c.esp + 0x4u;  // 0049F5E2 add esp, 0x04
    c.ecx = c.eax;  // 0049F5E5 mov ecx, eax
    CallAt(c, 0x00015B50, 0x0049F5EC);  // 0049F5E7 call 0x00015B50
    c.xmm[0] = X86Xmm{};  // 0049F5EC xorps xmm0, xmm0
    Push(c, c.ecx);  // 0049F5EF push ecx
    c.eax = c.esp;  // 0049F5F0 mov eax, esp
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0049F5F2 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0049F5F8 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0049F5FE movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0049F604 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0049F60A movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0049F610 movss [esp+0x2C], xmm0
    W32(c.esp + 0x40u, c.esp);  // 0049F616 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 0049F61A mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x0049F621);  // 0049F61C call 0x0012CBB0
    Push(c, 0x0u);  // 0049F621 push 0x00
    c.edx = c.esp + 0x1Cu;  // 0049F623 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0049F627 push edx
    c.ecx = c.esp + 0x2Cu;  // 0049F628 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0049F62C push ecx
    Push(c, c.eax);  // 0049F62D push eax
    Push(c, c.edi);  // 0049F62E push edi
    Push(c, c.esi);  // 0049F62F push esi
    CallAt(c, R32(0x9224F4u), 0x0049F636);  // 0049F630 call [0x009224F4]
    c.esp = c.esp + 0x1Cu;  // 0049F636 add esp, 0x1C
    c.edx = c.esp + 0x40u;  // 0049F639 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0049F63D push edx
    Push(c, c.ecx);  // 0049F63E push ecx
    c.eax = c.esp;  // 0049F63F mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0049F641 mov [esp+0x44], esp
    Push(c, 0x49DA00u);  // 0049F645 push 0x49DA00
    Push(c, 0x0u);  // 0049F64A push 0x00
    W32(c.eax, c.edi);  // 0049F64C mov [eax], edi
    Push(c, 0x0u);  // 0049F64E push 0x00
    Push(c, 0x0u);  // 0049F650 push 0x00
    Push(c, 0x0u);  // 0049F652 push 0x00
    CallAt(c, 0x004B09E0, 0x0049F659);  // 0049F654 call 0x004B09E0
    c.ecx = R32(c.esp + 0x48u);  // 0049F659 mov ecx, [esp+0x48]
    c.esp = c.esp + 0x1Cu;  // 0049F65D add esp, 0x1C
    c.edi = Pop(c);  // 0049F660 pop edi
    c.esi = Pop(c);  // 0049F661 pop esi
    W32(c.fs_base, c.ecx);  // 0049F662 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0049F669 pop ebx
    c.esp = c.esp + 0x2Cu;  // 0049F66A add esp, 0x2C
    return Ret(c);  // 0049F66D ret
}

// BroLvl_oran_Event4HalftrackDrop (004A4F10): calls Scr_WaitTill, BroLvl_oran_Call_474FA0 ("ORA_E04L18_HAW_GetOutOfTh"), the script interface's Scr_QueueNotify (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, Scr_GetEntArray ("event4_halftrack_drop"), DynArray_Resize, BroLvl_oran_BrushShieldTouchB, Scr_Free (notify hashes 0xFFFFFFFF, 0xD379F522, 0x49719C50, 0x40400000); sets to 1 the byte +0x30 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_Event4HalftrackDrop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004A4F10 push 0xFFFFFFFF
    Push(c, 0x34268Bu);  // 004A4F12 push 0x34268B
    c.eax = R32(c.fs_base);  // 004A4F17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004A4F1D push eax
    W32(c.fs_base, c.esp);  // 004A4F1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004A4F25 sub esp, 0x10
    Push(c, c.ebx);  // 004A4F28 push ebx
    Push(c, c.esi);  // 004A4F29 push esi
    c.esi = R32(c.esp + 0x28u);  // 004A4F2A mov esi, [esp+0x28]
    c.eax = 0x485DE552u;  // 004A4F2E mov eax, 0x485DE552
    Push(c, c.eax);  // 004A4F33 push eax
    Push(c, c.ecx);  // 004A4F34 push ecx
    c.eax = c.esp;  // 004A4F35 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004A4F37 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 004A4F3B mov [eax], esi
    CallAt(c, 0x0011E570, 0x004A4F42);  // 004A4F3D call 0x0011E570
    c.esp = c.esp + 0x4u;  // 004A4F42 add esp, 0x04
    c.ecx = c.esp;  // 004A4F45 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 004A4F47 mov [esp+0x0C], esp
    Push(c, 0x7FC3C4u);  // 004A4F4B push 0x7FC3C4
    CallAt(c, 0x0011EB50, 0x004A4F55);  // 004A4F50 call 0x0011EB50
    Push(c, c.ecx);  // 004A4F55 push ecx
    c.ecx = R32(0x921D04u);  // 004A4F56 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x85Cu);  // 004A4F5C mov edx, [ecx+0x85C]
    c.eax = c.esp;  // 004A4F62 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004A4F64 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 004A4F68 mov [eax], edx
    CallAt(c, 0x00474FA0, 0x004A4F6F);  // 004A4F6A call 0x00474FA0
    Push(c, 0xD379F522u);  // 004A4F6F push 0xD379F522
    Push(c, c.esi);  // 004A4F74 push esi
    CallAt(c, R32(0x9221A4u), 0x004A4F7B);  // 004A4F75 call [0x009221A4]
    c.eax = R32(0x921D04u);  // 004A4F7B mov eax, [0x00921D04]
    c.ebx = 0u;  // 004A4F80 xor ebx, ebx
    c.esp = c.esp + 0x10u;  // 004A4F82 add esp, 0x10
    if (c.eax != c.ebx) {  // 004A4F87 jz 0x004A4F8E
        c.eax = c.eax + 0x4u;  // 004A4F89 add eax, 0x04
        goto loc_004A4F90;  // 004A4F8C jmp 0x004A4F90
    }
    c.eax = 0u;  // 004A4F8E xor eax, eax
loc_004A4F90:
    c.eax = R32(c.eax);  // 004A4F90 mov eax, [eax]
    Push(c, 0x49719C50u);  // 004A4F92 push 0x49719C50
    Push(c, c.eax);  // 004A4F97 push eax
    CallAt(c, R32(0x9221A4u), 0x004A4F9E);  // 004A4F98 call [0x009221A4]
    Push(c, 0xCu);  // 004A4F9E push 0x0C
    CallAt(c, R32(0x922928u), 0x004A4FA6);  // 004A4FA0 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 004A4FA6 add esp, 0x0C
    if (c.eax != c.ebx) {  // 004A4FAB jz 0x004A4FBF
        W32(c.eax, 0x7F5BA0u);  // 004A4FAD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4A3050u);  // 004A4FB3 mov dword ptr [eax+0x04], 0x4A3050
        W32(c.eax + 0x8u, c.esi);  // 004A4FBA mov [eax+0x08], esi
        goto loc_004A4FC1;  // 004A4FBD jmp 0x004A4FC1
    }
    c.eax = 0u;  // 004A4FBF xor eax, eax
loc_004A4FC1:
    Push(c, c.ebx);  // 004A4FC1 push ebx
    Push(c, c.eax);  // 004A4FC2 push eax
    Push(c, c.esi);  // 004A4FC3 push esi
    Push(c, c.ebx);  // 004A4FC4 push ebx
    Push(c, c.ebx);  // 004A4FC5 push ebx
    Push(c, c.ebx);  // 004A4FC6 push ebx
    CallAt(c, R32(0x92216Cu), 0x004A4FCD);  // 004A4FC7 call [0x0092216C]
    Push(c, 0x40400000u);  // 004A4FCD push 0x40400000
    CallAt(c, 0x0011E4F0, 0x004A4FD7);  // 004A4FD2 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 004A4FD7 add esp, 0x1C
    W32(c.esp + 0xCu, c.ebx);  // 004A4FDA mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 004A4FDE mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 004A4FE2 mov [esp+0x14], ebx
    Push(c, 0x7FC3ACu);  // 004A4FE6 push 0x7FC3AC
    c.ecx = c.esp + 0x2Cu;  // 004A4FEB lea ecx, [esp+0x2C]
    W32(c.esp + 0x24u, c.ebx);  // 004A4FEF mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x004A4FF8);  // 004A4FF3 call 0x0011EB50
    Push(c, c.ebx);  // 004A4FF8 push ebx
    c.ecx = c.esp + 0x10u;  // 004A4FF9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004A4FFD push ecx
    c.eax = 0xD786B4Cu;  // 004A4FFE mov eax, 0xD786B4C
    Push(c, c.eax);  // 004A5003 push eax
    c.edx = c.esp + 0x34u;  // 004A5004 lea edx, [esp+0x34]
    Push(c, c.edx);  // 004A5008 push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 004A5009 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x004A5013);  // 004A500E call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004A5013 add esp, 0x10
    c.ecx = c.esp + 0x28u;  // 004A5016 lea ecx, [esp+0x28]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004A501A mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004A5023);  // 004A501E call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004A5023 mov ecx, [esp+0x14]
    c.eax = 0u;  // 004A5027 xor eax, eax
    c.esi = 0u;  // 004A5029 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004A502D setnle al
    if (c.eax == c.ebx) goto loc_004A507C;  // 004A5032 jz 0x004A507C
loc_004A5034:
    if (c.esi < c.ecx) {  // 004A5036 jnb 0x004A5041
        c.eax = R32(c.esp + 0xCu);  // 004A5038 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004A503C lea eax, [eax+esi*4]
        goto loc_004A5059;  // 004A503F jmp 0x004A5059
    }
    c.eax = c.esi + 0x1u;  // 004A5041 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004A5044 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004A5047 push ecx
    Push(c, c.eax);  // 004A5048 push eax
    c.ecx = c.esp + 0x14u;  // 004A5049 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004A5052);  // 004A504D call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004A5052 mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004A5056 lea eax, [edx+esi*4]
loc_004A5059:
    c.eax = R32(c.eax);  // 004A5059 mov eax, [eax]
    Push(c, c.ecx);  // 004A505B push ecx
    c.ecx = c.esp;  // 004A505C mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 004A505E mov [esp+0x0C], esp
    W32(c.ecx, c.eax);  // 004A5062 mov [ecx], eax
    CallAt(c, 0x0046B610, 0x004A5069);  // 004A5064 call 0x0046B610
    c.ecx = R32(c.esp + 0x18u);  // 004A5069 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004A506D add esp, 0x04
    c.esi = c.esi + 1u;  // 004A5070 inc esi
    c.eax = 0u;  // 004A5071 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004A5075 setl al
    if (c.eax != c.ebx) goto loc_004A5034;  // 004A507A jnz 0x004A5034
loc_004A507C:
    c.eax = R32(c.esp + 0xCu);  // 004A507C mov eax, [esp+0x0C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004A5082 mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != ub) {  // 004A508A jz 0x004A5095
        Push(c, c.eax);  // 004A508C push eax
        CallAt(c, 0x002F5E10, 0x004A5092);  // 004A508D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004A5092 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 004A5095 mov ecx, [esp+0x18]
    c.esi = Pop(c);  // 004A5099 pop esi
    W32(c.fs_base, c.ecx);  // 004A509A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004A50A1 pop ebx
    c.esp = c.esp + 0x1Cu;  // 004A50A2 add esp, 0x1C
    return Ret(c);  // 004A50A5 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004671E0) { decomp::BroLvl_oran_GetOrigin_WaitFrames_script_origin(ctx); }
DECOMP_FUNC(0046C200) { decomp::BroLvl_oran_EndOn_Vehicle_ClearTurretTarget(ctx); }
DECOMP_FUNC(0046D3E0) { decomp::BroLvl_oran_GetEntArray_ScrEnt_GetTarget_trigger_event3_table_knockov(ctx); }
DECOMP_FUNC(00470BE0) { decomp::BroLvl_oran_EndOn_FindLevelVehicleByTargetname_flakvierling(ctx); }
DECOMP_FUNC(004745D0) { decomp::BroLvl_oran_GetEntArray_DynArray_Resize(ctx); }
DECOMP_FUNC(00476890) { decomp::BroLvl_oran_FireAtFakeTarget(ctx); }
DECOMP_FUNC(0047773D) { decomp::BroLvl_oran_RandomInt_DynArray_ReserveString_PROLOGUE(ctx); }
DECOMP_FUNC(00480B90) { decomp::BroLvl_oran_EndOn_ScrIface_Alloc_oran_Vehicles(ctx); }
DECOMP_FUNC(00481C20) { decomp::Bro_oran_planes__Kill(ctx); }
DECOMP_FUNC(004910B0) { decomp::BroLvl_oran_ScrEnt_GetTargetname_HashScriptString(ctx); }
DECOMP_FUNC(00492EB0) { decomp::BroLvl_oran_Hangar1UpperDoor(ctx); }
DECOMP_FUNC(0049F4C0) { decomp::BroLvl_oran_UnloadPassenger_2(ctx); }
DECOMP_FUNC(004A4F10) { decomp::BroLvl_oran_Event4HalftrackDrop(ctx); }
