// script / OMAHEACH mission section, agent 2 round 32: omaheach level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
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

// BroLvl_omaheach_ScrIface_Jump9E8_ScriptKeyTable_Find (006B837D): calls ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, the script interface's Scr_VectorToAngles, the script interface's Scr_AnglesToForward, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, DynArray_Reserve12_PROLOGUE, Vec3_SetScaled, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, DynArray_Reserve12_PROLOGUE, ScrCall_ScrEnt_GetTarget (2 times), the script interface's GScr_GetEntArray, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_omaheach_ScrIface_Jump9E8_ScriptKeyTable_Find(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    goto loc_006B837D;
loc_006B8311:
    c.edi = R32(c.esp + 0x158u);  // 006B8311 mov edi, [esp+0x158]
    Push(c, c.edi);  // 006B8318 push edi
    CallAt(c, 0x0011DB20, 0x006B831E);  // 006B8319 call 0x0011DB20
    c.esi = c.eax;  // 006B831E mov esi, eax
    c.esp = c.esp + 0x4u;  // 006B8320 add esp, 0x04
    if (c.esi == c.ebx) {  // 006B8325 jnz 0x006B832C
        c.esi = 0x922E94u;  // 006B8327 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B832C push 0x1CD93
    c.ecx = c.esi;  // 006B8331 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B8338);  // 006B8333 call 0x0011DB70
    if (c.eax != c.ebx) goto loc_006B8380;  // 006B833A jnz 0x006B8380
    W32(c.esp + 0xCCu, c.ebx);  // 006B833C mov [esp+0xCC], ebx
    W32(c.esp + 0xD0u, c.ebx);  // 006B8343 mov [esp+0xD0], ebx
    W32(c.esp + 0xD4u, c.ebx);  // 006B834A mov [esp+0xD4], ebx
    c.eax = c.esp + 0xCCu;  // 006B8351 lea eax, [esp+0xCC]
    Push(c, c.eax);  // 006B8358 push eax
    Push(c, 0x1CD93u);  // 006B8359 push 0x1CD93
    c.ecx = c.esi;  // 006B835E mov ecx, esi
    W32(c.esp + 0x158u, 0x1u);  // 006B8360 mov dword ptr [esp+0x158], 0x01
    CallAt(c, 0x006029C0, 0x006B8370);  // 006B836B call 0x006029C0
    W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B8370 mov dword ptr [esp+0x150], 0xFFFFFFFF
    goto loc_006B8380;  // 006B837B jmp 0x006B8380
loc_006B837D:
    c.ecx = c.ecx;  // 006B837D lea ecx, [ecx]
loc_006B8380:
    c.eax = R32(c.eax);  // 006B8380 mov eax, [eax]
    c.ebp = R32(c.eax + 0x8u);  // 006B8382 mov ebp, [eax+0x08]
    Push(c, c.edi);  // 006B8385 push edi
    CallAt(c, 0x0011DB20, 0x006B838B);  // 006B8386 call 0x0011DB20
    c.esi = c.eax;  // 006B838B mov esi, eax
    c.esp = c.esp + 0x4u;  // 006B838D add esp, 0x04
    if (c.esi == c.ebx) {  // 006B8392 jnz 0x006B8399
        c.esi = 0x922E94u;  // 006B8394 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B8399 push 0x1CD93
    c.ecx = c.esi;  // 006B839E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B83A5);  // 006B83A0 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B83A7 jnz 0x006B83E8
        W32(c.esp + 0xE4u, c.ebx);  // 006B83A9 mov [esp+0xE4], ebx
        W32(c.esp + 0xE8u, c.ebx);  // 006B83B0 mov [esp+0xE8], ebx
        W32(c.esp + 0xECu, c.ebx);  // 006B83B7 mov [esp+0xEC], ebx
        c.ecx = c.esp + 0xE4u;  // 006B83BE lea ecx, [esp+0xE4]
        Push(c, c.ecx);  // 006B83C5 push ecx
        Push(c, 0x1CD93u);  // 006B83C6 push 0x1CD93
        c.ecx = c.esi;  // 006B83CB mov ecx, esi
        W32(c.esp + 0x158u, 0x2u);  // 006B83CD mov dword ptr [esp+0x158], 0x02
        CallAt(c, 0x006029C0, 0x006B83DD);  // 006B83D8 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B83DD mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.edi = R32(c.eax);  // 006B83E8 mov edi, [eax]
    c.eax = R32(c.edi + 0x8u);  // 006B83EA mov eax, [edi+0x08]
    c.esi = c.ebp - 0x1u;  // 006B83ED lea esi, [ebp-0x01]
    if (c.esi < c.eax) {  // 006B83F2 jnb 0x006B83FE
        c.eax = R32(c.edi);  // 006B83F4 mov eax, [edi]
        c.edx = c.esi + c.esi * 2;  // 006B83F6 lea edx, [esi+esi*2]
        c.esi = c.eax + c.edx * 4;  // 006B83F9 lea esi, [eax+edx*4]
        goto loc_006B8415;  // 006B83FC jmp 0x006B8415
    }
    c.ecx = c.esi + 0x4u;  // 006B83FE lea ecx, [esi+0x04]
    Push(c, c.ecx);  // 006B8401 push ecx
    c.edx = c.esi + 0x1u;  // 006B8402 lea edx, [esi+0x01]
    Push(c, c.edx);  // 006B8405 push edx
    c.ecx = c.edi;  // 006B8406 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x006B840D);  // 006B8408 call 0x0045CDE0
    c.ecx = R32(c.edi);  // 006B840D mov ecx, [edi]
    c.eax = c.esi + c.esi * 2;  // 006B840F lea eax, [esi+esi*2]
    c.esi = c.ecx + c.eax * 4;  // 006B8412 lea esi, [ecx+eax*4]
loc_006B8415:
    c.edx = R32(c.esp + 0x18u);  // 006B8415 mov edx, [esp+0x18]
    Push(c, c.edx);  // 006B8419 push edx
    c.eax = c.esp + 0x11Cu;  // 006B841A lea eax, [esp+0x11C]
    Push(c, c.eax);  // 006B8421 push eax
    CallAt(c, R32(0x922B20u), 0x006B8428);  // 006B8422 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006B8428 mov ecx, [eax]
    W32(c.esp + 0x110u, c.ecx);  // 006B842A mov [esp+0x110], ecx
    c.edx = R32(c.eax + 0x4u);  // 006B8431 mov edx, [eax+0x04]
    W32(c.esp + 0x114u, c.edx);  // 006B8434 mov [esp+0x114], edx
    c.eax = R32(c.eax + 0x8u);  // 006B843B mov eax, [eax+0x08]
    c.ecx = c.esp + 0x110u;  // 006B843E lea ecx, [esp+0x110]
    Push(c, c.esi);  // 006B8445 push esi
    Push(c, c.ecx);  // 006B8446 push ecx
    W32(c.esp + 0x120u, c.eax);  // 006B8447 mov [esp+0x120], eax
    CallAt(c, R32(0x922268u), 0x006B8454);  // 006B844E call [0x00922268]
    c.edx = R32(c.esp + 0x168u);  // 006B8454 mov edx, [esp+0x168]
    FstpF(c, c.esp + 0x48u);  // 006B845B fstp [esp+0x48]
    Push(c, c.edx);  // 006B845F push edx
    CallAt(c, 0x0011DB20, 0x006B8465);  // 006B8460 call 0x0011DB20
    c.esi = c.eax;  // 006B8465 mov esi, eax
    c.esp = c.esp + 0x14u;  // 006B8467 add esp, 0x14
    if (c.esi == c.ebx) {  // 006B846C jnz 0x006B8473
        c.esi = 0x922E94u;  // 006B846E mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B8473 push 0x1CD93
    c.ecx = c.esi;  // 006B8478 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B847F);  // 006B847A call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B8481 jnz 0x006B84C2
        W32(c.esp + 0xC0u, c.ebx);  // 006B8483 mov [esp+0xC0], ebx
        W32(c.esp + 0xC4u, c.ebx);  // 006B848A mov [esp+0xC4], ebx
        W32(c.esp + 0xC8u, c.ebx);  // 006B8491 mov [esp+0xC8], ebx
        c.eax = c.esp + 0xC0u;  // 006B8498 lea eax, [esp+0xC0]
        Push(c, c.eax);  // 006B849F push eax
        Push(c, 0x1CD93u);  // 006B84A0 push 0x1CD93
        c.ecx = c.esi;  // 006B84A5 mov ecx, esi
        W32(c.esp + 0x158u, 0x3u);  // 006B84A7 mov dword ptr [esp+0x158], 0x03
        CallAt(c, 0x006029C0, 0x006B84B7);  // 006B84B2 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B84B7 mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.ecx = R32(c.esp + 0x158u);  // 006B84C2 mov ecx, [esp+0x158]
    c.eax = R32(c.eax);  // 006B84C9 mov eax, [eax]
    c.ebp = R32(c.eax + 0x8u);  // 006B84CB mov ebp, [eax+0x08]
    Push(c, c.ecx);  // 006B84CE push ecx
    CallAt(c, 0x0011DB20, 0x006B84D4);  // 006B84CF call 0x0011DB20
    c.esi = c.eax;  // 006B84D4 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006B84D6 add esp, 0x04
    if (c.esi == c.ebx) {  // 006B84DB jnz 0x006B84E2
        c.esi = 0x922E94u;  // 006B84DD mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B84E2 push 0x1CD93
    c.ecx = c.esi;  // 006B84E7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B84EE);  // 006B84E9 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B84F0 jnz 0x006B8531
        W32(c.esp + 0x9Cu, c.ebx);  // 006B84F2 mov [esp+0x9C], ebx
        W32(c.esp + 0xA0u, c.ebx);  // 006B84F9 mov [esp+0xA0], ebx
        W32(c.esp + 0xA4u, c.ebx);  // 006B8500 mov [esp+0xA4], ebx
        c.edx = c.esp + 0x9Cu;  // 006B8507 lea edx, [esp+0x9C]
        Push(c, c.edx);  // 006B850E push edx
        Push(c, 0x1CD93u);  // 006B850F push 0x1CD93
        c.ecx = c.esi;  // 006B8514 mov ecx, esi
        W32(c.esp + 0x158u, 0x4u);  // 006B8516 mov dword ptr [esp+0x158], 0x04
        CallAt(c, 0x006029C0, 0x006B8526);  // 006B8521 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B8526 mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.edi = R32(c.eax);  // 006B8531 mov edi, [eax]
    c.eax = R32(c.edi + 0x8u);  // 006B8533 mov eax, [edi+0x08]
    c.esi = c.ebp - 0x1u;  // 006B8536 lea esi, [ebp-0x01]
    if (c.esi < c.eax) {  // 006B853B jnb 0x006B8547
        c.ecx = R32(c.edi);  // 006B853D mov ecx, [edi]
        c.eax = c.esi + c.esi * 2;  // 006B853F lea eax, [esi+esi*2]
        c.eax = c.ecx + c.eax * 4;  // 006B8542 lea eax, [ecx+eax*4]
        goto loc_006B855E;  // 006B8545 jmp 0x006B855E
    }
    c.edx = c.esi + 0x4u;  // 006B8547 lea edx, [esi+0x04]
    Push(c, c.edx);  // 006B854A push edx
    c.eax = c.esi + 0x1u;  // 006B854B lea eax, [esi+0x01]
    Push(c, c.eax);  // 006B854E push eax
    c.ecx = c.edi;  // 006B854F mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x006B8556);  // 006B8551 call 0x0045CDE0
    c.edx = R32(c.edi);  // 006B8556 mov edx, [edi]
    c.ecx = c.esi + c.esi * 2;  // 006B8558 lea ecx, [esi+esi*2]
    c.eax = c.edx + c.ecx * 4;  // 006B855B lea eax, [edx+ecx*4]
loc_006B855E:
    c.ecx = R32(c.eax);  // 006B855E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006B8560 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006B8563 mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 006B8566 mov [esp+0x2C], ecx
    c.ecx = R32(c.esp + 0x38u);  // 006B856A mov ecx, [esp+0x38]
    W32(c.esp + 0x14u, c.ecx);  // 006B856E mov [esp+0x14], ecx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 006B8572 movss xmm0, dword ptr [esp+0x14]
    fa = c.xmm[0].f[0]; fb = F(0x83EBB8u);
    W32(c.esp + 0x30u, c.edx);  // 006B857F mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.eax);  // 006B8583 mov [esp+0x34], eax
    if (fa > fb) {  // 006B8587 jbe 0x006B8590
        c.eax = 0x1u;  // 006B8589 mov eax, 0x01
        goto loc_006B8592;  // 006B858E jmp 0x006B8592
    }
    c.eax = 0u;  // 006B8590 xor eax, eax
loc_006B8592:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006B8592 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006B859D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006B89CD;  // 006B85A1 jnp 0x006B89CD
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006B85A7 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F028u));  // 006B85AD mulss xmm0, [0x0083F028]
    c.ecx = R32(0x922EC0u);  // 006B85B5 mov ecx, [0x00922EC0]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 006B85BB cvttss2si eax, xmm0
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006B85C1 cvtsi2ss xmm0, eax
    if (ua == ub) {  // 006B85C5 jnz 0x006B85CF
        LoadSS(c, 0, R32(0x922EACu));  // 006B85C7 movss xmm0, dword ptr [0x00922EAC]
    }
    c.edx = R32(c.esp + 0x18u);  // 006B85CF mov edx, [esp+0x18]
    Push(c, c.edx);  // 006B85D3 push edx
    c.eax = c.esp + 0x134u;  // 006B85D4 lea eax, [esp+0x134]
    Push(c, c.eax);  // 006B85DB push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006B85DC movss [esp+0x24], xmm0
    CallAt(c, R32(0x922B20u), 0x006B85E8);  // 006B85E2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006B85E8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006B85EA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006B85ED mov eax, [eax+0x08]
    W32(c.esp + 0x84u, c.ecx);  // 006B85F0 mov [esp+0x84], ecx
    LoadSS(c, 2, R32(c.esp + 0x84u));  // 006B85F7 movss xmm2, dword ptr [esp+0x84]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x34u);  // 006B8600 subss xmm2, [esp+0x34]
    W32(c.esp + 0x88u, c.edx);  // 006B8606 mov [esp+0x88], edx
    LoadSS(c, 1, R32(c.esp + 0x88u));  // 006B860D movss xmm1, dword ptr [esp+0x88]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x38u);  // 006B8616 subss xmm1, [esp+0x38]
    W32(c.esp + 0x8Cu, c.eax);  // 006B861C mov [esp+0x8C], eax
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 006B8623 movss xmm0, dword ptr [esp+0x8C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x3Cu);  // 006B862C subss xmm0, [esp+0x3C]
    c.ecx = c.esp + 0xE0u;  // 006B8632 lea ecx, [esp+0xE0]
    Push(c, c.ecx);  // 006B8639 push ecx
    c.edx = c.esp + 0x48u;  // 006B863A lea edx, [esp+0x48]
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 006B863E movss [esp+0xEC], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006B8647 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 006B864F push edx
    W32(c.esp + 0xE8u, c.xmm[2].u[0]);  // 006B8650 movss [esp+0xE8], xmm2
    W32(c.esp + 0xECu, c.xmm[1].u[0]);  // 006B8659 movss [esp+0xEC], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006B8662 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 006B8668 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006B866E movss [esp+0x54], xmm0
    CallAt(c, R32(0x922284u), 0x006B867A);  // 006B8674 call [0x00922284]
    c.eax = R32(c.esp + 0x4Cu);  // 006B867A mov eax, [esp+0x4C]
    c.ecx = R32(c.esp + 0x50u);  // 006B867E mov ecx, [esp+0x50]
    LoadSS(c, 0, R32(0x922EB8u));  // 006B8682 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x54u);  // 006B868A mov edx, [esp+0x54]
    W32(c.esp + 0x30u, c.eax);  // 006B868E mov [esp+0x30], eax
    c.eax = c.esp + 0x30u;  // 006B8692 lea eax, [esp+0x30]
    W32(c.esp + 0x34u, c.ecx);  // 006B8696 mov [esp+0x34], ecx
    Push(c, c.eax);  // 006B869A push eax
    c.ecx = c.esp + 0x5Cu;  // 006B869B lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 006B869F push ecx
    W32(c.esp + 0x40u, c.edx);  // 006B86A0 mov [esp+0x40], edx
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 006B86A4 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 006B86AA movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 006B86B0 movss [esp+0x68], xmm0
    CallAt(c, R32(0x922290u), 0x006B86BC);  // 006B86B6 call [0x00922290]
    c.edx = R32(c.esp + 0x60u);  // 006B86BC mov edx, [esp+0x60]
    c.eax = R32(c.esp + 0x64u);  // 006B86C0 mov eax, [esp+0x64]
    c.ecx = R32(c.esp + 0x68u);  // 006B86C4 mov ecx, [esp+0x68]
    W32(c.esp + 0x38u, c.edx);  // 006B86C8 mov [esp+0x38], edx
    c.edx = R32(c.esp + 0x34u);  // 006B86CC mov edx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 006B86D0 add esp, 0x18
    W32(c.esp + 0x24u, c.eax);  // 006B86D3 mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.ecx);  // 006B86D7 mov [esp+0x28], ecx
    W32(c.esp + 0x14u, c.ebx);  // 006B86DB mov [esp+0x14], ebx
    W32(c.esp + 0x78u, c.edx);  // 006B86DF mov [esp+0x78], edx
    goto loc_006B86F0;  // 006B86E3 jmp 0x006B86F0
loc_006B86F0:
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x14u)));  // 006B86F0 cvtsi2ss xmm0, [esp+0x14]
    LoadSS(c, 1, R32(c.esp + 0x78u));  // 006B86F6 movss xmm1, dword ptr [esp+0x78]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 006B86FF jbe 0x006B8708
        c.eax = 0x1u;  // 006B8701 mov eax, 0x01
        goto loc_006B870A;  // 006B8706 jmp 0x006B870A
    }
    c.eax = 0u;  // 006B8708 xor eax, eax
loc_006B870A:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006B870A cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006B8715 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006B89CD;  // 006B8719 jnp 0x006B89CD
    c.eax = R32(c.esp + 0x158u);  // 006B871F mov eax, [esp+0x158]
    Push(c, c.eax);  // 006B8726 push eax
    CallAt(c, 0x0011DB20, 0x006B872C);  // 006B8727 call 0x0011DB20
    c.esi = c.eax;  // 006B872C mov esi, eax
    c.esp = c.esp + 0x4u;  // 006B872E add esp, 0x04
    if (c.esi == c.ebx) {  // 006B8733 jnz 0x006B873A
        c.esi = 0x922E94u;  // 006B8735 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B873A push 0x1CD93
    c.ecx = c.esi;  // 006B873F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B8746);  // 006B8741 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B8748 jnz 0x006B8790
        W32(c.esp + 0xFCu, c.ebx);  // 006B874A mov [esp+0xFC], ebx
        W32(c.esp + 0x100u, c.ebx);  // 006B8751 mov [esp+0x100], ebx
        W32(c.esp + 0x104u, c.ebx);  // 006B8758 mov [esp+0x104], ebx
        c.ecx = c.esp + 0xFCu;  // 006B875F lea ecx, [esp+0xFC]
        Push(c, c.ecx);  // 006B8766 push ecx
        Push(c, 0x1CD93u);  // 006B8767 push 0x1CD93
        c.ecx = c.esi;  // 006B876C mov ecx, esi
        W32(c.esp + 0x158u, 0x5u);  // 006B876E mov dword ptr [esp+0x158], 0x05
        CallAt(c, 0x006029C0, 0x006B877E);  // 006B8779 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B877E mov dword ptr [esp+0x150], 0xFFFFFFFF
        c.esp = c.esp;  // 006B8789 lea esp, [esp]
    }
    c.edx = R32(c.esp + 0x158u);  // 006B8790 mov edx, [esp+0x158]
    c.eax = R32(c.eax);  // 006B8797 mov eax, [eax]
    c.ebp = R32(c.eax + 0x8u);  // 006B8799 mov ebp, [eax+0x08]
    Push(c, c.edx);  // 006B879C push edx
    CallAt(c, 0x0011DB20, 0x006B87A2);  // 006B879D call 0x0011DB20
    c.esi = c.eax;  // 006B87A2 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006B87A4 add esp, 0x04
    if (c.esi == c.ebx) {  // 006B87A9 jnz 0x006B87B0
        c.esi = 0x922E94u;  // 006B87AB mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B87B0 push 0x1CD93
    c.ecx = c.esi;  // 006B87B5 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B87BC);  // 006B87B7 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B87BE jnz 0x006B8800
        W32(c.esp + 0xF0u, c.ebx);  // 006B87C0 mov [esp+0xF0], ebx
        W32(c.esp + 0xF4u, c.ebx);  // 006B87C7 mov [esp+0xF4], ebx
        W32(c.esp + 0xF8u, c.ebx);  // 006B87CE mov [esp+0xF8], ebx
        c.eax = c.esp + 0xF0u;  // 006B87D5 lea eax, [esp+0xF0]
        Push(c, c.eax);  // 006B87DC push eax
        Push(c, 0x1CD93u);  // 006B87DD push 0x1CD93
        c.ecx = c.esi;  // 006B87E2 mov ecx, esi
        W32(c.esp + 0x158u, 0x6u);  // 006B87E4 mov dword ptr [esp+0x158], 0x06
        CallAt(c, 0x006029C0, 0x006B87F4);  // 006B87EF call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B87F4 mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.edi = R32(c.eax);  // 006B8800 mov edi, [eax]
    c.eax = R32(c.edi + 0x8u);  // 006B8802 mov eax, [edi+0x08]
    c.esi = c.ebp - 0x1u;  // 006B8805 lea esi, [ebp-0x01]
    if (c.esi < c.eax) {  // 006B880A jnb 0x006B8816
        c.edx = R32(c.edi);  // 006B880C mov edx, [edi]
        c.ecx = c.esi + c.esi * 2;  // 006B880E lea ecx, [esi+esi*2]
        c.eax = c.edx + c.ecx * 4;  // 006B8811 lea eax, [edx+ecx*4]
        goto loc_006B882D;  // 006B8814 jmp 0x006B882D
    }
    c.eax = c.esi + 0x4u;  // 006B8816 lea eax, [esi+0x04]
    Push(c, c.eax);  // 006B8819 push eax
    c.ecx = c.esi + 0x1u;  // 006B881A lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 006B881D push ecx
    c.ecx = c.edi;  // 006B881E mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x006B8825);  // 006B8820 call 0x0045CDE0
    c.eax = R32(c.edi);  // 006B8825 mov eax, [edi]
    c.edx = c.esi + c.esi * 2;  // 006B8827 lea edx, [esi+esi*2]
    c.eax = c.eax + c.edx * 4;  // 006B882A lea eax, [eax+edx*4]
loc_006B882D:
    c.ecx = R32(c.eax);  // 006B882D mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006B882F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006B8832 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x83EBB8u));  // 006B8835 movss xmm0, dword ptr [0x0083EBB8]
    Push(c, c.ecx);  // 006B883D push ecx
    W32(c.esp + 0x38u, c.eax);  // 006B883E mov [esp+0x38], eax
    c.eax = c.esp;  // 006B8842 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 006B8844 movss [eax], xmm0
    c.eax = R32(c.esp + 0x28u);  // 006B8848 mov eax, [esp+0x28]
    W32(c.esp + 0x30u, c.ecx);  // 006B884C mov [esp+0x30], ecx
    W32(c.esp + 0x118u, c.esp);  // 006B8850 mov [esp+0x118], esp
    W32(c.esp + 0x34u, c.edx);  // 006B8857 mov [esp+0x34], edx
    c.edx = R32(c.esp + 0x24u);  // 006B885B mov edx, [esp+0x24]
    c.esp = c.esp - 0xCu;  // 006B885F sub esp, 0x0C
    c.ecx = c.esp;  // 006B8862 mov ecx, esp
    W32(c.ecx, c.edx);  // 006B8864 mov [ecx], edx
    c.edx = R32(c.esp + 0x38u);  // 006B8866 mov edx, [esp+0x38]
    W32(c.ecx + 0x4u, c.eax);  // 006B886A mov [ecx+0x04], eax
    c.eax = c.esp + 0x134u;  // 006B886D lea eax, [esp+0x134]
    Push(c, c.eax);  // 006B8874 push eax
    W32(c.ecx + 0x8u, c.edx);  // 006B8875 mov [ecx+0x08], edx
    CallAt(c, 0x00182090, 0x006B887D);  // 006B8878 call 0x00182090
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 006B887D movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 006B8882 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.eax));  // 006B8887 movss xmm2, dword ptr [eax]
    c.ebp = R32(c.esp + 0x16Cu);  // 006B888B mov ebp, [esp+0x16C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x48u));  // 006B8892 addss xmm0, [esp+0x48]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x44u));  // 006B8898 addss xmm1, [esp+0x44]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x40u));  // 006B889E addss xmm2, [esp+0x40]
    Push(c, c.ebp);  // 006B88A4 push ebp
    W32(c.esp + 0x78u, c.xmm[2].u[0]);  // 006B88A5 movss [esp+0x78], xmm2
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 006B88AB movss [esp+0x7C], xmm1
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 006B88B1 movss [esp+0x80], xmm0
    CallAt(c, 0x0011DB20, 0x006B88BF);  // 006B88BA call 0x0011DB20
    c.esi = c.eax;  // 006B88BF mov esi, eax
    c.esp = c.esp + 0x18u;  // 006B88C1 add esp, 0x18
    if (c.esi == c.ebx) {  // 006B88C6 jnz 0x006B88CD
        c.esi = 0x922E94u;  // 006B88C8 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B88CD push 0x1CD93
    c.ecx = c.esi;  // 006B88D2 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B88D9);  // 006B88D4 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B88DB jnz 0x006B8920
        W32(c.esp + 0xA8u, c.ebx);  // 006B88DD mov [esp+0xA8], ebx
        W32(c.esp + 0xACu, c.ebx);  // 006B88E4 mov [esp+0xAC], ebx
        W32(c.esp + 0xB0u, c.ebx);  // 006B88EB mov [esp+0xB0], ebx
        c.ecx = c.esp + 0xA8u;  // 006B88F2 lea ecx, [esp+0xA8]
        Push(c, c.ecx);  // 006B88F9 push ecx
        Push(c, 0x1CD93u);  // 006B88FA push 0x1CD93
        c.ecx = c.esi;  // 006B88FF mov ecx, esi
        W32(c.esp + 0x158u, 0x7u);  // 006B8901 mov dword ptr [esp+0x158], 0x07
        CallAt(c, 0x006029C0, 0x006B8911);  // 006B890C call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B8911 mov dword ptr [esp+0x150], 0xFFFFFFFF
        c.esp = c.esp;  // 006B891C lea esp, [esp]
    }
    c.eax = R32(c.eax);  // 006B8920 mov eax, [eax]
    c.edi = R32(c.eax + 0x8u);  // 006B8922 mov edi, [eax+0x08]
    Push(c, c.ebp);  // 006B8925 push ebp
    CallAt(c, 0x0011DB20, 0x006B892B);  // 006B8926 call 0x0011DB20
    c.esi = c.eax;  // 006B892B mov esi, eax
    c.esp = c.esp + 0x4u;  // 006B892D add esp, 0x04
    if (c.esi == c.ebx) {  // 006B8932 jnz 0x006B8939
        c.esi = 0x922E94u;  // 006B8934 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B8939 push 0x1CD93
    c.ecx = c.esi;  // 006B893E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B8945);  // 006B8940 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B8947 jnz 0x006B8988
        W32(c.esp + 0xB4u, c.ebx);  // 006B8949 mov [esp+0xB4], ebx
        W32(c.esp + 0xB8u, c.ebx);  // 006B8950 mov [esp+0xB8], ebx
        W32(c.esp + 0xBCu, c.ebx);  // 006B8957 mov [esp+0xBC], ebx
        c.edx = c.esp + 0xB4u;  // 006B895E lea edx, [esp+0xB4]
        Push(c, c.edx);  // 006B8965 push edx
        Push(c, 0x1CD93u);  // 006B8966 push 0x1CD93
        c.ecx = c.esi;  // 006B896B mov ecx, esi
        W32(c.esp + 0x158u, 0x8u);  // 006B896D mov dword ptr [esp+0x158], 0x08
        CallAt(c, 0x006029C0, 0x006B897D);  // 006B8978 call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B897D mov dword ptr [esp+0x150], 0xFFFFFFFF
    }
    c.esi = R32(c.eax);  // 006B8988 mov esi, [eax]
    if (c.edi < R32(c.esi + 0x8u)) {  // 006B898D jnb 0x006B8999
        c.ecx = R32(c.esi);  // 006B898F mov ecx, [esi]
        c.eax = c.edi + c.edi * 2;  // 006B8991 lea eax, [edi+edi*2]
        c.eax = c.ecx + c.eax * 4;  // 006B8994 lea eax, [ecx+eax*4]
        goto loc_006B89B0;  // 006B8997 jmp 0x006B89B0
    }
    c.edx = c.edi + 0x4u;  // 006B8999 lea edx, [edi+0x04]
    Push(c, c.edx);  // 006B899C push edx
    c.eax = c.edi + 0x1u;  // 006B899D lea eax, [edi+0x01]
    Push(c, c.eax);  // 006B89A0 push eax
    c.ecx = c.esi;  // 006B89A1 mov ecx, esi
    CallAt(c, 0x0045CDE0, 0x006B89A8);  // 006B89A3 call 0x0045CDE0
    c.edx = R32(c.esi);  // 006B89A8 mov edx, [esi]
    c.ecx = c.edi + c.edi * 2;  // 006B89AA lea ecx, [edi+edi*2]
    c.eax = c.edx + c.ecx * 4;  // 006B89AD lea eax, [edx+ecx*4]
loc_006B89B0:
    c.ecx = R32(c.esp + 0x60u);  // 006B89B0 mov ecx, [esp+0x60]
    c.edx = R32(c.esp + 0x64u);  // 006B89B4 mov edx, [esp+0x64]
    W32(c.eax, c.ecx);  // 006B89B8 mov [eax], ecx
    c.ecx = R32(c.esp + 0x68u);  // 006B89BA mov ecx, [esp+0x68]
    W32(c.eax + 0x4u, c.edx);  // 006B89BE mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 006B89C1 mov [eax+0x08], ecx
    W32(c.esp + 0x14u, R32(c.esp + 0x14u) + 1u);  // 006B89C4 inc [esp+0x14]
    goto loc_006B86F0;  // 006B89C8 jmp 0x006B86F0
loc_006B89CD:
    c.edx = R32(c.esp + 0x18u);  // 006B89CD mov edx, [esp+0x18]
    Push(c, c.edx);  // 006B89D1 push edx
    c.eax = c.esp + 0x140u;  // 006B89D2 lea eax, [esp+0x140]
    Push(c, c.eax);  // 006B89D9 push eax
    CallAt(c, R32(0x922B20u), 0x006B89E0);  // 006B89DA call [0x00922B20]
    c.ecx = R32(c.eax);  // 006B89E0 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006B89E2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006B89E5 mov eax, [eax+0x08]
    c.ebp = R32(c.esp + 0x160u);  // 006B89E8 mov ebp, [esp+0x160]
    Push(c, c.ebp);  // 006B89EF push ebp
    W32(c.esp + 0x60u, c.ecx);  // 006B89F0 mov [esp+0x60], ecx
    W32(c.esp + 0x64u, c.edx);  // 006B89F4 mov [esp+0x64], edx
    W32(c.esp + 0x68u, c.eax);  // 006B89F8 mov [esp+0x68], eax
    CallAt(c, 0x0011DB20, 0x006B8A01);  // 006B89FC call 0x0011DB20
    c.esi = c.eax;  // 006B8A01 mov esi, eax
    c.esp = c.esp + 0xCu;  // 006B8A03 add esp, 0x0C
    if (c.esi == c.ebx) {  // 006B8A08 jnz 0x006B8A0F
        c.esi = 0x922E94u;  // 006B8A0A mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B8A0F push 0x1CD93
    c.ecx = c.esi;  // 006B8A14 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B8A1B);  // 006B8A16 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B8A1D jnz 0x006B8A60
        W32(c.esp + 0x90u, c.ebx);  // 006B8A1F mov [esp+0x90], ebx
        W32(c.esp + 0x94u, c.ebx);  // 006B8A26 mov [esp+0x94], ebx
        W32(c.esp + 0x98u, c.ebx);  // 006B8A2D mov [esp+0x98], ebx
        c.ecx = c.esp + 0x90u;  // 006B8A34 lea ecx, [esp+0x90]
        Push(c, c.ecx);  // 006B8A3B push ecx
        Push(c, 0x1CD93u);  // 006B8A3C push 0x1CD93
        c.ecx = c.esi;  // 006B8A41 mov ecx, esi
        W32(c.esp + 0x158u, 0x9u);  // 006B8A43 mov dword ptr [esp+0x158], 0x09
        CallAt(c, 0x006029C0, 0x006B8A53);  // 006B8A4E call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B8A53 mov dword ptr [esp+0x150], 0xFFFFFFFF
        c.edi = c.edi;  // 006B8A5E mov edi, edi
    }
    c.eax = R32(c.eax);  // 006B8A60 mov eax, [eax]
    c.edi = R32(c.eax + 0x8u);  // 006B8A62 mov edi, [eax+0x08]
    Push(c, c.ebp);  // 006B8A65 push ebp
    CallAt(c, 0x0011DB20, 0x006B8A6B);  // 006B8A66 call 0x0011DB20
    c.esi = c.eax;  // 006B8A6B mov esi, eax
    c.esp = c.esp + 0x4u;  // 006B8A6D add esp, 0x04
    if (c.esi == c.ebx) {  // 006B8A72 jnz 0x006B8A79
        c.esi = 0x922E94u;  // 006B8A74 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B8A79 push 0x1CD93
    c.ecx = c.esi;  // 006B8A7E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006B8A85);  // 006B8A80 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006B8A87 jnz 0x006B8AC0
        W32(c.esp + 0x6Cu, c.ebx);  // 006B8A89 mov [esp+0x6C], ebx
        W32(c.esp + 0x70u, c.ebx);  // 006B8A8D mov [esp+0x70], ebx
        W32(c.esp + 0x74u, c.ebx);  // 006B8A91 mov [esp+0x74], ebx
        c.edx = c.esp + 0x6Cu;  // 006B8A95 lea edx, [esp+0x6C]
        Push(c, c.edx);  // 006B8A99 push edx
        Push(c, 0x1CD93u);  // 006B8A9A push 0x1CD93
        c.ecx = c.esi;  // 006B8A9F mov ecx, esi
        W32(c.esp + 0x158u, 0xAu);  // 006B8AA1 mov dword ptr [esp+0x158], 0x0A
        CallAt(c, 0x006029C0, 0x006B8AB1);  // 006B8AAC call 0x006029C0
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B8AB1 mov dword ptr [esp+0x150], 0xFFFFFFFF
        c.esp = c.esp;  // 006B8ABC lea esp, [esp]
    }
    c.esi = R32(c.eax);  // 006B8AC0 mov esi, [eax]
    if (c.edi < R32(c.esi + 0x8u)) {  // 006B8AC5 jnb 0x006B8AD1
        c.ecx = R32(c.esi);  // 006B8AC7 mov ecx, [esi]
        c.eax = c.edi + c.edi * 2;  // 006B8AC9 lea eax, [edi+edi*2]
        c.eax = c.ecx + c.eax * 4;  // 006B8ACC lea eax, [ecx+eax*4]
        goto loc_006B8AE8;  // 006B8ACF jmp 0x006B8AE8
    }
    c.edx = c.edi + 0x4u;  // 006B8AD1 lea edx, [edi+0x04]
    Push(c, c.edx);  // 006B8AD4 push edx
    c.eax = c.edi + 0x1u;  // 006B8AD5 lea eax, [edi+0x01]
    Push(c, c.eax);  // 006B8AD8 push eax
    c.ecx = c.esi;  // 006B8AD9 mov ecx, esi
    CallAt(c, 0x0045CDE0, 0x006B8AE0);  // 006B8ADB call 0x0045CDE0
    c.edx = R32(c.esi);  // 006B8AE0 mov edx, [esi]
    c.ecx = c.edi + c.edi * 2;  // 006B8AE2 lea ecx, [edi+edi*2]
    c.eax = c.edx + c.ecx * 4;  // 006B8AE5 lea eax, [edx+ecx*4]
loc_006B8AE8:
    c.ecx = R32(c.esp + 0x54u);  // 006B8AE8 mov ecx, [esp+0x54]
    c.edx = R32(c.esp + 0x58u);  // 006B8AEC mov edx, [esp+0x58]
    W32(c.eax, c.ecx);  // 006B8AF0 mov [eax], ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 006B8AF2 mov ecx, [esp+0x5C]
    W32(c.eax + 0x4u, c.edx);  // 006B8AF6 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x18u);  // 006B8AF9 mov edx, [esp+0x18]
    W32(c.eax + 0x8u, c.ecx);  // 006B8AFD mov [eax+0x08], ecx
    c.eax = c.esp + 0x88u;  // 006B8B00 lea eax, [esp+0x88]
    Push(c, c.eax);  // 006B8B07 push eax
    c.ecx = c.esp + 0x18u;  // 006B8B08 lea ecx, [esp+0x18]
    W32(c.esp + 0x18u, c.edx);  // 006B8B0C mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.ebx);  // 006B8B10 mov [esp+0x1C], ebx
    CallAt(c, 0x00119E50, 0x006B8B19);  // 006B8B14 call 0x00119E50
    ua = R32(c.eax); ub = c.ebx;
    c.ecx = c.esp + 0x88u;  // 006B8B1B lea ecx, [esp+0x88]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 006B8B22 setnz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x006B8B2C);  // 006B8B27 call 0x0011D640
    if (uint32_t(R8(c.esp + 0x13u)) != (c.ebx & 0xFF)) {  // 006B8B30 jz 0x006B8B7B
        c.ecx = c.esp + 0x8Cu;  // 006B8B32 lea ecx, [esp+0x8C]
        Push(c, c.ecx);  // 006B8B39 push ecx
        c.ecx = c.esp + 0x18u;  // 006B8B3A lea ecx, [esp+0x18]
        CallAt(c, 0x00119E50, 0x006B8B43);  // 006B8B3E call 0x00119E50
        Push(c, c.ebx);  // 006B8B43 push ebx
        Push(c, c.ebx);  // 006B8B44 push ebx
        Push(c, c.ebx);  // 006B8B45 push ebx
        Push(c, 0xD786B4Cu);  // 006B8B46 push 0xD786B4C
        Push(c, c.eax);  // 006B8B4B push eax
        W32(c.esp + 0x164u, 0xBu);  // 006B8B4C mov dword ptr [esp+0x164], 0x0B
        CallAt(c, R32(0x9221C4u), 0x006B8B5D);  // 006B8B57 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 006B8B5D add esp, 0x14
        c.ecx = c.esp + 0x8Cu;  // 006B8B60 lea ecx, [esp+0x8C]
        W32(c.esp + 0x18u, c.eax);  // 006B8B67 mov [esp+0x18], eax
        W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 006B8B6B mov dword ptr [esp+0x150], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x006B8B7B);  // 006B8B76 call 0x0011D640
    }
    c.edx = R32(c.esp + 0x18u);  // 006B8B7B mov edx, [esp+0x18]
    Push(c, c.edx);  // 006B8B7F push edx
    CallAt(c, R32(0x922214u), 0x006B8B86);  // 006B8B80 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006B8B86 add esp, 0x04
    if (c.eax != 0) goto loc_006B8311;  // 006B8B8B jnz 0x006B8311
    Push(c, 0xCu);  // 006B8B91 push 0x0C
    CallAt(c, R32(0x922928u), 0x006B8B99);  // 006B8B93 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B8B99 add esp, 0x04
    if (c.eax != c.ebx) {  // 006B8B9E jz 0x006B8BB9
        c.ecx = R32(c.esp + 0x158u);  // 006B8BA0 mov ecx, [esp+0x158]
        W32(c.eax, 0x7F5BA0u);  // 006B8BA7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B4CC0u);  // 006B8BAD mov dword ptr [eax+0x04], 0x6B4CC0
        W32(c.eax + 0x8u, c.ecx);  // 006B8BB4 mov [eax+0x08], ecx
        goto loc_006B8BBB;  // 006B8BB7 jmp 0x006B8BBB
    }
    c.eax = 0u;  // 006B8BB9 xor eax, eax
loc_006B8BBB:
    c.edx = R32(c.esp + 0x158u);  // 006B8BBB mov edx, [esp+0x158]
    Push(c, c.ebx);  // 006B8BC2 push ebx
    Push(c, c.eax);  // 006B8BC3 push eax
    Push(c, c.edx);  // 006B8BC4 push edx
    Push(c, c.ebx);  // 006B8BC5 push ebx
    Push(c, c.ebx);  // 006B8BC6 push ebx
    Push(c, c.ebx);  // 006B8BC7 push ebx
    CallAt(c, R32(0x92216Cu), 0x006B8BCE);  // 006B8BC8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006B8BCE add esp, 0x18
    c.ecx = R32(c.esp + 0x148u);  // 006B8BD1 mov ecx, [esp+0x148]
    c.edi = Pop(c);  // 006B8BD8 pop edi
    c.esi = Pop(c);  // 006B8BD9 pop esi
    c.ebp = Pop(c);  // 006B8BDA pop ebp
    W32(c.fs_base, c.ecx);  // 006B8BDB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B8BE2 pop ebx
    c.esp = c.esp + 0x144u;  // 006B8BE3 add esp, 0x144
    return Ret(c);  // 006B8BE9 ret
}

// BroLvl_omaha_beach_DebugMortars (006BDFB0): calls ScrCall_ScrEnt_GetTarget (2 times), the script interface's GScr_GetEntArray, ScrField_he5d3774f_IsDefined, ScrField_he5d3774f, StringMap_Index_PROLOGUE_461120, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_VectorToAngles, the script interface's Scr_AnglesToForward, ScrCall_GScr_GetCvar ("debug_mortars"), Scr_StartThread_ent_arrent_vec_i_OMAHEACH ("Boom!"), the script interface's Ent_PlaySoundWithNotify, ScrCall_GScr_GetCvar ("debug_mortars"), Scr_StartThread_ent_arrent_vec_i_OMAHEACH ("Boom!"), the script interface's GScr_PlaySound, Scr_StartThread_ent_arrent_vec_i_OMAHEACH ("No FX!"), BroLvl_omaheach_EntFlagCCB4D8AB, ScrField_CCB4D8AB_OMAHEACH, ScrField_CD188953_IsDefined_OMAHEACH, ScrIface_Jump9E8, ScriptKeyTable_GetArray, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_Delete, ScrIface_Jump9E8, ScriptKeyTable_Find, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Ent_ClearFlag400, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Earthquake; sets to 1 the byte +0x84 of an object it holds (the level object for a notify); threads of BroScr_StukaStartNearbyDrones; in an SEH frame, its script strings released
void BroLvl_omaha_beach_DebugMortars(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 006BDFB0 push 0xFFFFFFFF
    Push(c, 0x35E7F1u);  // 006BDFB2 push 0x35E7F1
    c.eax = R32(c.fs_base);  // 006BDFB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006BDFBD push eax
    W32(c.fs_base, c.esp);  // 006BDFBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 006BDFC5 sub esp, 0x58
    c.eax = R32(0x921F94u);  // 006BDFC8 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x848u);  // 006BDFCD mov ecx, [eax+0x848]
    LoadSS(c, 0, R32(0x818BA4u));  // 006BDFD3 movss xmm0, dword ptr [0x00818BA4]
    Push(c, c.ebx);  // 006BDFDB push ebx
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 006BDFDC movss [esp+0x7C], xmm0
    LoadSS(c, 0, R32(0x922EACu));  // 006BDFE2 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x8u, c.ecx);  // 006BDFEA mov [esp+0x08], ecx
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 006BDFEE movss xmm1, dword ptr [esp+0x08]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    Push(c, c.ebp);  // 006BDFF7 push ebp
    SetHigh8(c.eax, LahfOf(fa, fb));  // 006BDFF8 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, c.esi);  // 006BDFFC push esi
    Push(c, c.edi);  // 006BDFFD push edi
    if (EvenParity(ua & ub)) goto loc_006BE02B;  // 006BDFFE jp 0x006BE02B
    c.edx = R32(c.esp + 0x88u);  // 006BE000 mov edx, [esp+0x88]
    W32(c.esp + 0x14u, c.edx);  // 006BE007 mov [esp+0x14], edx
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 006BE00B movss xmm1, dword ptr [esp+0x14]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006BE014 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006BE02B;  // 006BE018 jp 0x006BE02B
    LoadSS(c, 1, R32(0x83EDC8u));  // 006BE01A movss xmm1, dword ptr [0x0083EDC8]
    W32(c.esp + 0x88u, c.xmm[1].u[0]);  // 006BE022 movss [esp+0x88], xmm1
loc_006BE02B:
    c.eax = R32(c.esp + 0x8Cu);  // 006BE02B mov eax, [esp+0x8C]
    W32(c.esp + 0x14u, c.eax);  // 006BE032 mov [esp+0x14], eax
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 006BE036 movss xmm1, dword ptr [esp+0x14]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006BE03F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006BE043 jp 0x006BE056
        LoadSS(c, 1, R32(0x83EB58u));  // 006BE045 movss xmm1, dword ptr [0x0083EB58]
        W32(c.esp + 0x8Cu, c.xmm[1].u[0]);  // 006BE04D movss [esp+0x8C], xmm1
    }
    c.ecx = R32(c.esp + 0x90u);  // 006BE056 mov ecx, [esp+0x90]
    W32(c.esp + 0x14u, c.ecx);  // 006BE05D mov [esp+0x14], ecx
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 006BE061 movss xmm1, dword ptr [esp+0x14]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006BE06A lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006BE06E jp 0x006BE081
        LoadSS(c, 0, R32(0x83EDB0u));  // 006BE070 movss xmm0, dword ptr [0x0083EDB0]
        W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 006BE078 movss [esp+0x90], xmm0
    }
    c.ebp = 0u;  // 006BE081 xor ebp, ebp
    Push(c, c.ebp);  // 006BE083 push ebp
    c.ecx = c.esp + 0x18u;  // 006BE084 lea ecx, [esp+0x18]
    c.esi = 0u;  // 006BE088 xor esi, esi
    CallAt(c, 0x0011D5D0, 0x006BE08F);  // 006BE08A call 0x0011D5D0
    c.edx = c.esp + 0x18u;  // 006BE08F lea edx, [esp+0x18]
    Push(c, c.edx);  // 006BE093 push edx
    c.ecx = c.esp + 0x7Cu;  // 006BE094 lea ecx, [esp+0x7C]
    W32(c.esp + 0x74u, c.ebp);  // 006BE098 mov [esp+0x74], ebp
    CallAt(c, 0x00119E50, 0x006BE0A1);  // 006BE09C call 0x00119E50
    ua = R32(c.eax); ub = c.ebp;
    c.ecx = c.esp + 0x18u;  // 006BE0A3 lea ecx, [esp+0x18]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006BE0A7 setnz bl
    CallAt(c, 0x0011D640, 0x006BE0AF);  // 006BE0AA call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006BE0B1 jz 0x006BE0EB
        c.eax = c.esp + 0x18u;  // 006BE0B3 lea eax, [esp+0x18]
        Push(c, c.eax);  // 006BE0B7 push eax
        c.ecx = c.esp + 0x7Cu;  // 006BE0B8 lea ecx, [esp+0x7C]
        CallAt(c, 0x00119E50, 0x006BE0C1);  // 006BE0BC call 0x00119E50
        Push(c, c.ebp);  // 006BE0C1 push ebp
        Push(c, c.ebp);  // 006BE0C2 push ebp
        Push(c, c.ebp);  // 006BE0C3 push ebp
        Push(c, 0xD786B4Cu);  // 006BE0C4 push 0xD786B4C
        Push(c, c.eax);  // 006BE0C9 push eax
        W8(c.esp + 0x84u, uint8_t(0x1u));  // 006BE0CA mov byte ptr [esp+0x84], 0x01
        CallAt(c, R32(0x9221C4u), 0x006BE0D8);  // 006BE0D2 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 006BE0D8 add esp, 0x14
        c.ecx = c.esp + 0x18u;  // 006BE0DB lea ecx, [esp+0x18]
        c.esi = c.eax;  // 006BE0DF mov esi, eax
        W8(c.esp + 0x70u, uint8_t(0x0u));  // 006BE0E1 mov byte ptr [esp+0x70], 0x00
        CallAt(c, 0x0011D640, 0x006BE0EB);  // 006BE0E6 call 0x0011D640
    }
    c.edi = R32(c.esp + 0x78u);  // 006BE0EB mov edi, [esp+0x78]
    Push(c, c.ecx);  // 006BE0EF push ecx
    c.eax = c.esp;  // 006BE0F0 mov eax, esp
    c.ecx = c.esp + 0x17u;  // 006BE0F2 lea ecx, [esp+0x17]
    W32(c.esp + 0x1Cu, c.esp);  // 006BE0F6 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 006BE0FA push ecx
    W32(c.eax, c.edi);  // 006BE0FB mov [eax], edi
    CallAt(c, 0x001917A0, 0x006BE102);  // 006BE0FD call 0x001917A0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006BE102 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 006BE104 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 006BE109 jz 0x006BE11E
        Push(c, c.ecx);  // 006BE10B push ecx
        c.eax = c.esp;  // 006BE10C mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 006BE10E mov [esp+0x1C], esp
        W32(c.eax, c.edi);  // 006BE112 mov [eax], edi
        CallAt(c, 0x00191770, 0x006BE119);  // 006BE114 call 0x00191770
        c.esp = c.esp + 0x4u;  // 006BE119 add esp, 0x04
        goto loc_006BE15C;  // 006BE11C jmp 0x006BE15C
    }
    c.edx = R32(c.esp + 0x94u);  // 006BE11E mov edx, [esp+0x94]
    if (c.edx != R32(0x922EB4u)) {  // 006BE12B jz 0x006BE148
        c.ecx = R32(0x921F94u);  // 006BE12D mov ecx, [0x00921F94]
        c.eax = c.esp + 0x94u;  // 006BE133 lea eax, [esp+0x94]
        Push(c, c.eax);  // 006BE13A push eax
        c.ecx = c.ecx + 0x984u;  // 006BE13B add ecx, 0x984
        CallAt(c, 0x00461120, 0x006BE146);  // 006BE141 call 0x00461120
        goto loc_006BE15C;  // 006BE146 jmp 0x006BE15C
    }
    c.eax = R32(0x921F94u);  // 006BE148 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x6E8u);  // 006BE14D mov ecx, [eax+0x6E8]
    c.eax = c.eax + 0x6E8u;  // 006BE153 add eax, 0x6E8
    if (c.ecx == c.ebp) goto loc_006BE166;  // 006BE15A jz 0x006BE166
loc_006BE15C:
    c.ecx = c.esp + 0x14u;  // 006BE15C lea ecx, [esp+0x14]
    Push(c, c.eax);  // 006BE160 push eax
    CallAt(c, 0x0011D600, 0x006BE166);  // 006BE161 call 0x0011D600
loc_006BE166:
    if (R32(c.esp + 0x14u) == c.ebp) goto loc_006BE40F;  // 006BE16A jz 0x006BE40F
    Push(c, c.esi);  // 006BE170 push esi
    CallAt(c, R32(0x922214u), 0x006BE177);  // 006BE171 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006BE177 add esp, 0x04
    if (c.eax == 0) goto loc_006BE349;  // 006BE17C jz 0x006BE349
    c.ecx = c.esp + 0x50u;  // 006BE182 lea ecx, [esp+0x50]
    Push(c, c.edi);  // 006BE186 push edi
    Push(c, c.ecx);  // 006BE187 push ecx
    CallAt(c, R32(0x922B20u), 0x006BE18E);  // 006BE188 call [0x00922B20]
    c.edx = R32(c.eax);  // 006BE18E mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006BE190 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 006BE193 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 006BE197 mov edx, [eax+0x08]
    c.eax = c.esp + 0x64u;  // 006BE19A lea eax, [esp+0x64]
    Push(c, c.esi);  // 006BE19E push esi
    Push(c, c.eax);  // 006BE19F push eax
    W32(c.esp + 0x40u, c.ecx);  // 006BE1A0 mov [esp+0x40], ecx
    W32(c.esp + 0x44u, c.edx);  // 006BE1A4 mov [esp+0x44], edx
    CallAt(c, R32(0x922B20u), 0x006BE1AE);  // 006BE1A8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006BE1AE mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006BE1B0 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006BE1B3 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 006BE1B6 mov [esp+0x30], ecx
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 006BE1BA movss xmm2, dword ptr [esp+0x30]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x3Cu);  // 006BE1C0 subss xmm2, [esp+0x3C]
    W32(c.esp + 0x34u, c.edx);  // 006BE1C6 mov [esp+0x34], edx
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 006BE1CA movss xmm1, dword ptr [esp+0x34]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x40u);  // 006BE1D0 subss xmm1, [esp+0x40]
    W32(c.esp + 0x38u, c.eax);  // 006BE1D6 mov [esp+0x38], eax
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006BE1DA movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x44u);  // 006BE1E0 subss xmm0, [esp+0x44]
    c.ecx = c.esp + 0x48u;  // 006BE1E6 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006BE1EA push ecx
    c.edx = c.esp + 0x34u;  // 006BE1EB lea edx, [esp+0x34]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006BE1EF movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006BE1F5 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 006BE1FD push edx
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 006BE1FE movss [esp+0x50], xmm2
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 006BE204 movss [esp+0x54], xmm1
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006BE20A movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006BE210 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006BE216 movss [esp+0x40], xmm0
    CallAt(c, R32(0x922284u), 0x006BE222);  // 006BE21C call [0x00922284]
    c.eax = R32(c.esp + 0x38u);  // 006BE222 mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x3Cu);  // 006BE226 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 006BE22A mov edx, [esp+0x40]
    LoadSS(c, 0, R32(0x922EB8u));  // 006BE22E movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x5Cu, c.eax);  // 006BE236 mov [esp+0x5C], eax
    c.eax = c.esp + 0x5Cu;  // 006BE23A lea eax, [esp+0x5C]
    W32(c.esp + 0x60u, c.ecx);  // 006BE23E mov [esp+0x60], ecx
    Push(c, c.eax);  // 006BE242 push eax
    c.ecx = c.esp + 0x3Cu;  // 006BE243 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 006BE247 push ecx
    W32(c.esp + 0x6Cu, c.edx);  // 006BE248 mov [esp+0x6C], edx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006BE24C movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006BE252 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006BE258 movss [esp+0x48], xmm0
    CallAt(c, R32(0x922290u), 0x006BE264);  // 006BE25E call [0x00922290]
    c.edx = c.esp + 0x38u;  // 006BE264 lea edx, [esp+0x38]
    Push(c, 0x818B94u);  // 006BE268 push 0x818B94
    Push(c, c.edx);  // 006BE26D push edx
    CallAt(c, 0x0011A6B0, 0x006BE273);  // 006BE26E call 0x0011A6B0
    Push(c, 0x1u);  // 006BE273 push 0x01
    Push(c, c.eax);  // 006BE275 push eax
    W8(c.esp + 0xA0u, uint8_t(0x2u));  // 006BE276 mov byte ptr [esp+0xA0], 0x02
    CallAt(c, 0x00119A20, 0x006BE283);  // 006BE27E call 0x00119A20
    c.esp = c.esp + 0x30u;  // 006BE283 add esp, 0x30
    c.ecx = c.esp + 0x18u;  // 006BE286 lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006BE28A mov bl, al
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 006BE28C mov byte ptr [esp+0x70], 0x00
    CallAt(c, 0x0011D640, 0x006BE296);  // 006BE291 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006BE316;  // 006BE298 jz 0x006BE316
    c.esi = R32(0x921F94u);  // 006BE29A mov esi, [0x00921F94]
    if (c.esi != c.ebp) {  // 006BE2A2 jz 0x006BE2A9
        c.esi = c.esi + 0x4u;  // 006BE2A4 add esi, 0x04
        goto loc_006BE2AB;  // 006BE2A7 jmp 0x006BE2AB
    }
    c.esi = 0u;  // 006BE2A9 xor esi, esi
loc_006BE2AB:
    Push(c, 0x818B8Cu);  // 006BE2AB push 0x818B8C
    c.ecx = c.esp + 0x1Cu;  // 006BE2B0 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006BE2B9);  // 006BE2B4 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 006BE2B9 movss xmm0, dword ptr [0x0083EB20]
    c.ecx = c.esp + 0x38u;  // 006BE2C1 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006BE2C5 push ecx
    Push(c, c.eax);  // 006BE2C6 push eax
    c.edx = c.esp + 0x84u;  // 006BE2C7 lea edx, [esp+0x84]
    Push(c, c.edx);  // 006BE2CE push edx
    Push(c, c.ecx);  // 006BE2CF push ecx
    c.ecx = R32(c.esi);  // 006BE2D0 mov ecx, [esi]
    c.eax = c.esp;  // 006BE2D2 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006BE2D4 mov [esp+0x2C], esp
    Push(c, 0x699900u);  // 006BE2D8 push 0x699900
    Push(c, c.ebp);  // 006BE2DD push ebp
    Push(c, c.ebp);  // 006BE2DE push ebp
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006BE2DF movss [esp+0x54], xmm0
    c.xmm[0] = X86Xmm{};  // 006BE2E5 xorps xmm0, xmm0
    Push(c, c.ebp);  // 006BE2E8 push ebp
    Push(c, c.ebp);  // 006BE2E9 push ebp
    W8(c.esp + 0x94u, uint8_t(0x3u));  // 006BE2EA mov byte ptr [esp+0x94], 0x03
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 006BE2F2 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 006BE2F8 movss [esp+0x64], xmm0
    W32(c.eax, c.ecx);  // 006BE2FE mov [eax], ecx
    CallAt(c, 0x006D1370, 0x006BE305);  // 006BE300 call 0x006D1370
    c.esp = c.esp + 0x24u;  // 006BE305 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 006BE308 lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 006BE30C mov byte ptr [esp+0x70], 0x00
    CallAt(c, 0x0011D640, 0x006BE316);  // 006BE311 call 0x0011D640
loc_006BE316:
    c.edx = R32(c.esp + 0x20u);  // 006BE316 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x24u);  // 006BE31A mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 006BE31E mov ecx, [esp+0x28]
    Push(c, c.ebp);  // 006BE322 push ebp
    W32(c.esp + 0x3Cu, c.edx);  // 006BE323 mov [esp+0x3C], edx
    Push(c, c.ebp);  // 006BE327 push ebp
    c.edx = c.esp + 0x40u;  // 006BE328 lea edx, [esp+0x40]
    W32(c.esp + 0x44u, c.eax);  // 006BE32C mov [esp+0x44], eax
    Push(c, c.edx);  // 006BE330 push edx
    c.eax = c.esp + 0x20u;  // 006BE331 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006BE335 push eax
    Push(c, c.edi);  // 006BE336 push edi
    W32(c.esp + 0x54u, c.ecx);  // 006BE337 mov [esp+0x54], ecx
    CallAt(c, R32(0x9221E0u), 0x006BE341);  // 006BE33B call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 006BE341 add esp, 0x14
    goto loc_006BE48B;  // 006BE344 jmp 0x006BE48B
loc_006BE349:
    c.ecx = c.esp + 0x18u;  // 006BE349 lea ecx, [esp+0x18]
    Push(c, 0x818B94u);  // 006BE34D push 0x818B94
    Push(c, c.ecx);  // 006BE352 push ecx
    CallAt(c, 0x0011A6B0, 0x006BE358);  // 006BE353 call 0x0011A6B0
    Push(c, 0x1u);  // 006BE358 push 0x01
    Push(c, c.eax);  // 006BE35A push eax
    W8(c.esp + 0x80u, uint8_t(0x4u));  // 006BE35B mov byte ptr [esp+0x80], 0x04
    CallAt(c, 0x00119A20, 0x006BE368);  // 006BE363 call 0x00119A20
    c.esp = c.esp + 0x10u;  // 006BE368 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 006BE36B lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006BE36F mov bl, al
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 006BE371 mov byte ptr [esp+0x70], 0x00
    CallAt(c, 0x0011D640, 0x006BE37B);  // 006BE376 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006BE3FB;  // 006BE37D jz 0x006BE3FB
    c.esi = R32(0x921F94u);  // 006BE37F mov esi, [0x00921F94]
    if (c.esi != c.ebp) {  // 006BE387 jz 0x006BE38E
        c.esi = c.esi + 0x4u;  // 006BE389 add esi, 0x04
        goto loc_006BE390;  // 006BE38C jmp 0x006BE390
    }
    c.esi = 0u;  // 006BE38E xor esi, esi
loc_006BE390:
    Push(c, 0x818B8Cu);  // 006BE390 push 0x818B8C
    c.ecx = c.esp + 0x1Cu;  // 006BE395 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006BE39E);  // 006BE399 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 006BE39E movss xmm0, dword ptr [0x0083EB20]
    c.edx = c.esp + 0x44u;  // 006BE3A6 lea edx, [esp+0x44]
    Push(c, c.edx);  // 006BE3AA push edx
    Push(c, c.eax);  // 006BE3AB push eax
    c.eax = c.esp + 0x84u;  // 006BE3AC lea eax, [esp+0x84]
    Push(c, c.eax);  // 006BE3B3 push eax
    Push(c, c.ecx);  // 006BE3B4 push ecx
    c.ecx = R32(c.esi);  // 006BE3B5 mov ecx, [esi]
    c.eax = c.esp;  // 006BE3B7 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006BE3B9 mov [esp+0x2C], esp
    Push(c, 0x699900u);  // 006BE3BD push 0x699900
    Push(c, c.ebp);  // 006BE3C2 push ebp
    Push(c, c.ebp);  // 006BE3C3 push ebp
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 006BE3C4 movss [esp+0x60], xmm0
    c.xmm[0] = X86Xmm{};  // 006BE3CA xorps xmm0, xmm0
    Push(c, c.ebp);  // 006BE3CD push ebp
    Push(c, c.ebp);  // 006BE3CE push ebp
    W8(c.esp + 0x94u, uint8_t(0x5u));  // 006BE3CF mov byte ptr [esp+0x94], 0x05
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 006BE3D7 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 006BE3DD movss [esp+0x70], xmm0
    W32(c.eax, c.ecx);  // 006BE3E3 mov [eax], ecx
    CallAt(c, 0x006D1370, 0x006BE3EA);  // 006BE3E5 call 0x006D1370
    c.esp = c.esp + 0x24u;  // 006BE3EA add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 006BE3ED lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 006BE3F1 mov byte ptr [esp+0x70], 0x00
    CallAt(c, 0x0011D640, 0x006BE3FB);  // 006BE3F6 call 0x0011D640
loc_006BE3FB:
    Push(c, c.ebp);  // 006BE3FB push ebp
    Push(c, c.ebp);  // 006BE3FC push ebp
    Push(c, c.ebp);  // 006BE3FD push ebp
    c.edx = c.esp + 0x20u;  // 006BE3FE lea edx, [esp+0x20]
    Push(c, c.edx);  // 006BE402 push edx
    Push(c, c.edi);  // 006BE403 push edi
    CallAt(c, R32(0x9221DCu), 0x006BE40A);  // 006BE404 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006BE40A add esp, 0x14
    goto loc_006BE48B;  // 006BE40D jmp 0x006BE48B
loc_006BE40F:
    c.esi = R32(0x921F94u);  // 006BE40F mov esi, [0x00921F94]
    if (c.esi != c.ebp) {  // 006BE417 jz 0x006BE41E
        c.esi = c.esi + 0x4u;  // 006BE419 add esi, 0x04
        goto loc_006BE420;  // 006BE41C jmp 0x006BE420
    }
    c.esi = 0u;  // 006BE41E xor esi, esi
loc_006BE420:
    Push(c, 0x818B84u);  // 006BE420 push 0x818B84
    c.ecx = c.esp + 0x1Cu;  // 006BE425 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006BE42E);  // 006BE429 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 006BE42E movss xmm0, dword ptr [0x0083EB20]
    c.ecx = c.esp + 0x44u;  // 006BE436 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 006BE43A push ecx
    Push(c, c.eax);  // 006BE43B push eax
    c.edx = c.esp + 0x84u;  // 006BE43C lea edx, [esp+0x84]
    Push(c, c.edx);  // 006BE443 push edx
    Push(c, c.ecx);  // 006BE444 push ecx
    c.ecx = R32(c.esi);  // 006BE445 mov ecx, [esi]
    c.eax = c.esp;  // 006BE447 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006BE449 mov [esp+0x2C], esp
    Push(c, 0x699900u);  // 006BE44D push 0x699900
    Push(c, c.ebp);  // 006BE452 push ebp
    Push(c, c.ebp);  // 006BE453 push ebp
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 006BE454 movss [esp+0x60], xmm0
    c.xmm[0] = X86Xmm{};  // 006BE45A xorps xmm0, xmm0
    Push(c, c.ebp);  // 006BE45D push ebp
    Push(c, c.ebp);  // 006BE45E push ebp
    W8(c.esp + 0x94u, uint8_t(0x6u));  // 006BE45F mov byte ptr [esp+0x94], 0x06
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 006BE467 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 006BE46D movss [esp+0x70], xmm0
    W32(c.eax, c.ecx);  // 006BE473 mov [eax], ecx
    CallAt(c, 0x006D1370, 0x006BE47A);  // 006BE475 call 0x006D1370
    c.esp = c.esp + 0x24u;  // 006BE47A add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 006BE47D lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 006BE481 mov byte ptr [esp+0x70], 0x00
    CallAt(c, 0x0011D640, 0x006BE48B);  // 006BE486 call 0x0011D640
loc_006BE48B:
    Push(c, c.ecx);  // 006BE48B push ecx
    c.eax = c.esp;  // 006BE48C mov eax, esp
    c.esi = c.esp + 0x17u;  // 006BE48E lea esi, [esp+0x17]
    W32(c.esp + 0x20u, c.esp);  // 006BE492 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 006BE496 mov [eax], edi
    CallAt(c, 0x00699CD0, 0x006BE49D);  // 006BE498 call 0x00699CD0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 006BE49D mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 006BE49F add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_006BE5CB;  // 006BE4A4 jz 0x006BE5CB
    Push(c, c.ecx);  // 006BE4AA push ecx
    c.eax = c.esp;  // 006BE4AB mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006BE4AD mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 006BE4B1 mov [eax], edi
    CallAt(c, 0x00699C80, 0x006BE4B8);  // 006BE4B3 call 0x00699C80
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006BE4B8 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 006BE4BA add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_006BE5CB;  // 006BE4BF jz 0x006BE5CB
    Push(c, c.ecx);  // 006BE4C5 push ecx
    c.eax = c.esp;  // 006BE4C6 mov eax, esp
    c.esi = c.esp + 0x17u;  // 006BE4C8 lea esi, [esp+0x17]
    W32(c.esp + 0x20u, c.esp);  // 006BE4CC mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 006BE4D0 mov [eax], edi
    CallAt(c, 0x006B4C50, 0x006BE4D7);  // 006BE4D2 call 0x006B4C50
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006BE4D7 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 006BE4D9 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_006BE5CB;  // 006BE4DE jz 0x006BE5CB
    c.edi = 0x1u;  // 006BE4E4 mov edi, 0x01
    c.esp = c.esp;  // 006BE4E9 lea esp, [esp]
loc_006BE4F0:
    c.edx = R32(c.esp + 0x78u);  // 006BE4F0 mov edx, [esp+0x78]
    Push(c, c.edx);  // 006BE4F4 push edx
    CallAt(c, 0x0011DB20, 0x006BE4FA);  // 006BE4F5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006BE4FA add esp, 0x04
    if (c.eax == 0) {  // 006BE4FF jnz 0x006BE506
        c.eax = 0x922E94u;  // 006BE501 mov eax, 0x922E94
    }
    Push(c, 0xCD188953u);  // 006BE506 push 0xCD188953
    c.ecx = c.eax;  // 006BE50B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006BE512);  // 006BE50D call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 006BE512 mov eax, [eax+0x08]
    c.edx = 0u;  // 006BE515 xor edx, edx
    c.ecx = c.edi - 0x1u;  // 006BE517 lea ecx, [edi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 006BE51C setl dl
    c.eax = c.edx;  // 006BE51F mov eax, edx
    if (c.eax != 0) {  // 006BE523 jz 0x006BE5C7
        c.eax = R32(c.esp + 0x78u);  // 006BE529 mov eax, [esp+0x78]
        Push(c, c.eax);  // 006BE52D push eax
        CallAt(c, 0x0011DB20, 0x006BE533);  // 006BE52E call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006BE533 add esp, 0x04
        if (c.eax == 0) {  // 006BE538 jnz 0x006BE53F
            c.eax = 0x922E94u;  // 006BE53A mov eax, 0x922E94
        }
        Push(c, 0xCD188953u);  // 006BE53F push 0xCD188953
        c.ecx = c.eax;  // 006BE544 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x006BE54B);  // 006BE546 call 0x0045CD50
        c.esi = c.eax;  // 006BE54B mov esi, eax
        c.eax = R32(c.esi + 0x8u);  // 006BE54D mov eax, [esi+0x08]
        c.ebx = c.edi - 0x1u;  // 006BE550 lea ebx, [edi-0x01]
        if (c.ebx >= c.eax) {  // 006BE555 jb 0x006BE563
            c.ecx = c.edi + 0x3u;  // 006BE557 lea ecx, [edi+0x03]
            Push(c, c.ecx);  // 006BE55A push ecx
            Push(c, c.edi);  // 006BE55B push edi
            c.ecx = c.esi;  // 006BE55C mov ecx, esi
            CallAt(c, 0x00015A90, 0x006BE563);  // 006BE55E call 0x00015A90
        }
        c.eax = R32(c.esi);  // 006BE563 mov eax, [esi]
        c.edx = R32(c.eax + c.ebp * 1);  // 006BE565 mov edx, [eax+ebp*1]
        c.eax = c.eax + c.ebp;  // 006BE568 add eax, ebp
        Push(c, c.edx);  // 006BE56A push edx
        CallAt(c, R32(0x922214u), 0x006BE571);  // 006BE56B call [0x00922214]
        c.esp = c.esp + 0x4u;  // 006BE571 add esp, 0x04
        if (c.eax != 0) {  // 006BE576 jz 0x006BE5BE
            c.eax = R32(c.esp + 0x78u);  // 006BE578 mov eax, [esp+0x78]
            Push(c, c.eax);  // 006BE57C push eax
            CallAt(c, 0x0011DB20, 0x006BE582);  // 006BE57D call 0x0011DB20
            c.esp = c.esp + 0x4u;  // 006BE582 add esp, 0x04
            if (c.eax == 0) {  // 006BE587 jnz 0x006BE58E
                c.eax = 0x922E94u;  // 006BE589 mov eax, 0x922E94
            }
            Push(c, 0xCD188953u);  // 006BE58E push 0xCD188953
            c.ecx = c.eax;  // 006BE593 mov ecx, eax
            CallAt(c, 0x0045CD50, 0x006BE59A);  // 006BE595 call 0x0045CD50
            c.esi = c.eax;  // 006BE59A mov esi, eax
            if (c.ebx >= R32(c.esi + 0x8u)) {  // 006BE59F jb 0x006BE5AD
                c.ecx = c.edi + 0x3u;  // 006BE5A1 lea ecx, [edi+0x03]
                Push(c, c.ecx);  // 006BE5A4 push ecx
                Push(c, c.edi);  // 006BE5A5 push edi
                c.ecx = c.esi;  // 006BE5A6 mov ecx, esi
                CallAt(c, 0x00015A90, 0x006BE5AD);  // 006BE5A8 call 0x00015A90
            }
            c.eax = R32(c.esi);  // 006BE5AD mov eax, [esi]
            c.edx = R32(c.eax + c.ebp * 1);  // 006BE5AF mov edx, [eax+ebp*1]
            c.eax = c.eax + c.ebp;  // 006BE5B2 add eax, ebp
            Push(c, c.edx);  // 006BE5B4 push edx
            CallAt(c, R32(0x922540u), 0x006BE5BB);  // 006BE5B5 call [0x00922540]
            c.esp = c.esp + 0x4u;  // 006BE5BB add esp, 0x04
        }
        c.edi = c.edi + 1u;  // 006BE5BE inc edi
        c.ebp = c.ebp + 0x4u;  // 006BE5BF add ebp, 0x04
        goto loc_006BE4F0;  // 006BE5C2 jmp 0x006BE4F0
    }
    c.edi = R32(c.esp + 0x78u);  // 006BE5C7 mov edi, [esp+0x78]
loc_006BE5CB:
    Push(c, c.edi);  // 006BE5CB push edi
    CallAt(c, R32(0x922214u), 0x006BE5D2);  // 006BE5CC call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006BE5D2 add esp, 0x04
    if (c.eax == 0) goto loc_006BE654;  // 006BE5D7 jz 0x006BE654
    Push(c, c.edi);  // 006BE5D9 push edi
    CallAt(c, 0x0011DB20, 0x006BE5DF);  // 006BE5DA call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006BE5DF add esp, 0x04
    if (c.eax == 0) goto loc_006BE654;  // 006BE5E4 jz 0x006BE654
    Push(c, 0x6E84457Du);  // 006BE5E6 push 0x6E84457D
    c.ecx = c.eax;  // 006BE5EB mov ecx, eax
    CallAt(c, 0x0011DB70, 0x006BE5F2);  // 006BE5ED call 0x0011DB70
    if (c.eax != 0) {  // 006BE5F4 jz 0x006BE5FA
        c.eax = R32(c.eax);  // 006BE5F6 mov eax, [eax]
        goto loc_006BE5FC;  // 006BE5F8 jmp 0x006BE5FC
    }
    c.eax = 0u;  // 006BE5FA xor eax, eax
loc_006BE5FC:
    Push(c, c.eax);  // 006BE5FC push eax
    CallAt(c, R32(0x922214u), 0x006BE603);  // 006BE5FD call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006BE603 add esp, 0x04
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 006BE608 setnz al
    c.eax = (c.eax & 0xFF);  // 006BE60B movzx eax, al
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 006BE610 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_006BE654;  // 006BE615 jz 0x006BE654
    Push(c, c.edi);  // 006BE617 push edi
    CallAt(c, 0x0011DB20, 0x006BE61D);  // 006BE618 call 0x0011DB20
    c.esi = c.eax;  // 006BE61D mov esi, eax
    c.esp = c.esp + 0x4u;  // 006BE61F add esp, 0x04
    if (c.esi == 0) {  // 006BE624 jnz 0x006BE62B
        c.esi = 0x922E94u;  // 006BE626 mov esi, 0x922E94
    }
    Push(c, 0x6E84457Du);  // 006BE62B push 0x6E84457D
    c.ecx = c.esi;  // 006BE630 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006BE637);  // 006BE632 call 0x0011DB70
    if (c.eax == 0) {  // 006BE639 jnz 0x006BE648
        Push(c, c.eax);  // 006BE63B push eax
        Push(c, 0x6E84457Du);  // 006BE63C push 0x6E84457D
        c.ecx = c.esi;  // 006BE641 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006BE648);  // 006BE643 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 006BE648 mov eax, [eax]
    Push(c, c.eax);  // 006BE64A push eax
    CallAt(c, R32(0x922564u), 0x006BE651);  // 006BE64B call [0x00922564]
    c.esp = c.esp + 0x4u;  // 006BE651 add esp, 0x04
loc_006BE654:
    Push(c, 0xCu);  // 006BE654 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BE65C);  // 006BE656 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BE65C add esp, 0x04
    if (c.eax != 0) {  // 006BE661 jz 0x006BE675
        W32(c.eax, 0x7F5BA0u);  // 006BE663 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x16C9D0u);  // 006BE669 mov dword ptr [eax+0x04], 0x16C9D0
        W32(c.eax + 0x8u, c.edi);  // 006BE670 mov [eax+0x08], edi
        goto loc_006BE677;  // 006BE673 jmp 0x006BE677
    }
    c.eax = 0u;  // 006BE675 xor eax, eax
loc_006BE677:
    Push(c, 0x0u);  // 006BE677 push 0x00
    Push(c, c.eax);  // 006BE679 push eax
    Push(c, c.edi);  // 006BE67A push edi
    Push(c, 0x0u);  // 006BE67B push 0x00
    Push(c, 0x0u);  // 006BE67D push 0x00
    Push(c, 0x0u);  // 006BE67F push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BE687);  // 006BE681 call [0x0092216C]
    c.ecx = R32(c.esp + 0xA8u);  // 006BE687 mov ecx, [esp+0xA8]
    c.eax = R32(c.esp + 0xA4u);  // 006BE68E mov eax, [esp+0xA4]
    Push(c, c.ecx);  // 006BE695 push ecx
    c.ecx = R32(c.esp + 0xA4u);  // 006BE696 mov ecx, [esp+0xA4]
    c.edx = c.esp + 0x98u;  // 006BE69D lea edx, [esp+0x98]
    Push(c, c.edx);  // 006BE6A4 push edx
    Push(c, c.eax);  // 006BE6A5 push eax
    Push(c, c.ecx);  // 006BE6A6 push ecx
    CallAt(c, R32(0x922444u), 0x006BE6AD);  // 006BE6A7 call [0x00922444]
    c.esp = c.esp + 0x28u;  // 006BE6AD add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 006BE6B0 lea ecx, [esp+0x14]
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 006BE6B4 mov dword ptr [esp+0x70], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006BE6C1);  // 006BE6BC call 0x0011D640
    c.ecx = R32(c.esp + 0x68u);  // 006BE6C1 mov ecx, [esp+0x68]
    c.edi = Pop(c);  // 006BE6C5 pop edi
    c.esi = Pop(c);  // 006BE6C6 pop esi
    c.ebp = Pop(c);  // 006BE6C7 pop ebp
    W32(c.fs_base, c.ecx);  // 006BE6C8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006BE6CF pop ebx
    c.esp = c.esp + 0x64u;  // 006BE6D0 add esp, 0x64
    return Ret(c);  // 006BE6D3 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006B837D) { decomp::BroLvl_omaheach_ScrIface_Jump9E8_ScriptKeyTable_Find(ctx); }
DECOMP_FUNC(006BDFB0) { decomp::BroLvl_omaha_beach_DebugMortars(ctx); }
