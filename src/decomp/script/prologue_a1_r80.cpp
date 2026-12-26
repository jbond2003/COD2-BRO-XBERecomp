// script / PROLOGUE mission section, agent 1 round 80: prologue level script functions (one per code shape; the functions of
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

// BroLvl_prologue_RunOnLoop_421180 (00421180): calls ScriptString_Copy, ScriptString_Release, BroScr_StartAnimFaceWait, Scr_WaitTillArgs; the script interface's 0x922214, 0x922BA0, 0x922B20, 0x9224C0; a loop; an SEH frame
void BroLvl_prologue_RunOnLoop_421180(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00421180 push 0xFFFFFFFF
    Push(c, 0x33B5F2u);  // 00421182 push 0x33B5F2
    c.eax = R32(c.fs_base);  // 00421187 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042118D push eax
    W32(c.fs_base, c.esp);  // 0042118E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x64u;  // 00421195 sub esp, 0x64
    Push(c, c.ebx);  // 00421198 push ebx
    c.eax = c.esp + 0x4Cu;  // 00421199 lea eax, [esp+0x4C]
    Push(c, c.esi);  // 0042119D push esi
    Push(c, c.eax);  // 0042119E push eax
    CallAt(c, R32(c.esp + 0x84u), 0x004211A6);  // 0042119F call [esp+0x84]
    c.esp = c.esp + 0x4u;  // 004211A6 add esp, 0x04
    c.esi = c.eax;  // 004211A9 mov esi, eax
    c.ecx = R32(c.esi);  // 004211AB mov ecx, [esi]
    W32(c.esp + 0x34u, c.ecx);  // 004211AD mov [esp+0x34], ecx
    c.edx = R32(c.esi + 0x4u);  // 004211B1 mov edx, [esi+0x04]
    c.ecx = c.esi + 0xCu;  // 004211B4 lea ecx, [esi+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 004211B7 mov [esp+0x38], edx
    c.eax = R32(c.esi + 0x8u);  // 004211BB mov eax, [esi+0x08]
    Push(c, c.ecx);  // 004211BE push ecx
    c.ecx = c.esp + 0x44u;  // 004211BF lea ecx, [esp+0x44]
    W32(c.esp + 0x78u, 0x0u);  // 004211C3 mov dword ptr [esp+0x78], 0x00
    W32(c.esp + 0x40u, c.eax);  // 004211CB mov [esp+0x40], eax
    CallAt(c, 0x0011D5E0, 0x004211D4);  // 004211CF call 0x0011D5E0
    c.esi = c.esi + 0x10u;  // 004211D4 add esi, 0x10
    c.edx = R32(c.esi);  // 004211D7 mov edx, [esi]
    W32(c.esp + 0x44u, c.edx);  // 004211D9 mov [esp+0x44], edx
    c.eax = R32(c.esi + 0x4u);  // 004211DD mov eax, [esi+0x04]
    W32(c.esp + 0x48u, c.eax);  // 004211E0 mov [esp+0x48], eax
    c.ecx = R32(c.esi + 0x8u);  // 004211E4 mov ecx, [esi+0x08]
    W32(c.esp + 0x4Cu, c.ecx);  // 004211E7 mov [esp+0x4C], ecx
    c.ecx = c.esp + 0x5Cu;  // 004211EB lea ecx, [esp+0x5C]
    W8(c.esp + 0x74u, uint8_t(0x2u));  // 004211EF mov byte ptr [esp+0x74], 0x02
    CallAt(c, 0x0011D640, 0x004211F9);  // 004211F4 call 0x0011D640
    c.edx = R32(c.esp + 0x34u);  // 004211F9 mov edx, [esp+0x34]
    Push(c, c.edx);  // 004211FD push edx
    CallAt(c, R32(0x922214u), 0x00421204);  // 004211FE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00421204 add esp, 0x04
    if (c.eax == 0) goto loc_00421413;  // 00421209 jz 0x00421413
    c.edx = R32(c.esp + 0x38u);  // 0042120F mov edx, [esp+0x38]
    ua = c.edx;
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00421215 mov al, byte ptr [0x00922ED0]
    W8(c.esp + 0x80u, uint8_t((c.eax & 0xFF)));  // 0042121A mov byte ptr [esp+0x80], al
    SetLow8(c.ecx, 0x1u);  // 00421221 mov cl, 0x01
    if (ua != 0) {  // 00421223 jz 0x0042122C
        W8(c.esp + 0x80u, uint8_t((c.ecx & 0xFF)));  // 00421225 mov byte ptr [esp+0x80], cl
    }
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0042122C mov bl, al
    W8(c.esp + 0x8u, uint8_t((c.eax & 0xFF)));  // 0042122E mov byte ptr [esp+0x08], al
    c.eax = R32(c.esp + 0x3Cu);  // 00421232 mov eax, [esp+0x3C]
    if (c.eax != 0) {  // 00421238 jz 0x0042123C
        SetLow8(c.ebx, (c.ecx & 0xFF));  // 0042123A mov bl, cl
    }
    c.eax = R32(c.esp + 0x40u);  // 0042123C mov eax, [esp+0x40]
    if (c.eax != 0) {  // 00421242 jz 0x00421248
        W8(c.esp + 0x8u, uint8_t((c.ecx & 0xFF)));  // 00421244 mov byte ptr [esp+0x08], cl
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 00421248 movss xmm0, dword ptr [0x00922EB8]
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 00421250 movss xmm1, dword ptr [esp+0x44]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00421259 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0042125D movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00421263 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00421269 movss [esp+0x18], xmm0
    if (EvenParity(ua & ub)) goto loc_0042128F;  // 0042126F jp 0x0042128F
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 00421271 movss xmm1, dword ptr [esp+0x48]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0042127A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0042128F;  // 0042127E jp 0x0042128F
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 00421280 movss xmm1, dword ptr [esp+0x4C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00421289 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004212A5;  // 0042128D jnp 0x004212A5
loc_0042128F:
    c.eax = R32(c.esp + 0x44u);  // 0042128F mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00421293 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 00421297 mov edx, [esp+0x4C]
    W32(c.esp + 0x10u, c.eax);  // 0042129B mov [esp+0x10], eax
    W32(c.esp + 0x14u, c.ecx);  // 0042129F mov [esp+0x14], ecx
    goto loc_004212D0;  // 004212A3 jmp 0x004212D0
loc_004212A5:
    c.eax = R32(c.esp + 0x34u);  // 004212A5 mov eax, [esp+0x34]
    Push(c, c.eax);  // 004212A9 push eax
    c.ecx = c.esp + 0x2Cu;  // 004212AA lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004212AE push ecx
    CallAt(c, R32(0x922BA0u), 0x004212B5);  // 004212AF call [0x00922BA0]
    c.edx = R32(c.eax);  // 004212B5 mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 004212B7 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x18u, c.edx);  // 004212BF mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 004212C3 mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 004212C6 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004212CA mov edx, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 004212CD add esp, 0x08
loc_004212D0:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x84u)));  // 004212D0 mov al, byte ptr [esp+0x84]
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x7Cu);  // 004212D9 mov eax, [esp+0x7C]
    W32(c.esp + 0x18u, c.edx);  // 004212DD mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004212E1 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004212E7 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004212ED movss [esp+0x24], xmm0
    c.ecx = c.esp + 0x28u;  // 004212F3 lea ecx, [esp+0x28]
    if (ua != 0) {  // 004212F7 jz 0x004212FD
        c.eax = R32(c.esp + 0x34u);  // 004212F9 mov eax, [esp+0x34]
    }
    Push(c, c.eax);  // 004212FD push eax
    Push(c, c.ecx);  // 004212FE push ecx
    CallAt(c, R32(0x922B20u), 0x00421305);  // 004212FF call [0x00922B20]
    c.edx = R32(c.eax);  // 00421305 mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 00421307 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 0042130B mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 0042130E mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 00421312 mov edx, [eax+0x08]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x88u)));  // 00421315 mov al, byte ptr [esp+0x88]
    c.esp = c.esp + 0x8u;  // 0042131C add esp, 0x08
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x24u, c.edx);  // 00421321 mov [esp+0x24], edx
    if (ua != 0) {  // 00421325 jz 0x00421349
        c.eax = R32(c.esp + 0x38u);  // 00421327 mov eax, [esp+0x38]
        Push(c, c.eax);  // 0042132B push eax
        c.eax = R32(c.esp + 0x38u);  // 0042132C mov eax, [esp+0x38]
        c.ecx = c.esp + 0x14u;  // 00421330 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00421334 push ecx
        c.edx = c.esp + 0x24u;  // 00421335 lea edx, [esp+0x24]
        Push(c, c.edx);  // 00421339 push edx
        Push(c, 0xCE00786Eu);  // 0042133A push 0xCE00786E
        Push(c, c.eax);  // 0042133F push eax
        CallAt(c, R32(0x9224C0u), 0x00421346);  // 00421340 call [0x009224C0]
        c.esp = c.esp + 0x14u;  // 00421346 add esp, 0x14
    }
    if ((c.ebx & 0xFF) != 0) goto loc_00421435;  // 0042134B jnz 0x00421435
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8u)));  // 00421351 mov al, byte ptr [esp+0x08]
    if ((c.eax & 0xFF) == 0) goto loc_004213C4;  // 00421357 jz 0x004213C4
    c.eax = R32(0x922EA4u);  // 00421359 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 0042135E push eax
    Push(c, c.ecx);  // 0042135F push ecx
    c.ecx = c.esp;  // 00421360 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00421362 mov [esp+0x14], esp
    Push(c, 0x922E90u);  // 00421366 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00421370);  // 0042136B call 0x0011D5E0
    LoadSS(c, 0, R32(0x83EB20u));  // 00421370 movss xmm0, dword ptr [0x0083EB20]
    c.eax = 0x56CAF2EBu;  // 00421378 mov eax, 0x56CAF2EB
    Push(c, c.eax);  // 0042137D push eax
    Push(c, c.ecx);  // 0042137E push ecx
    W32(c.esp + 0x18u, c.esp);  // 0042137F mov [esp+0x18], esp
    c.eax = c.esp;  // 00421383 mov eax, esp
    Push(c, c.ecx);  // 00421385 push ecx
    c.edx = c.esp + 0x54u;  // 00421386 lea edx, [esp+0x54]
    c.ecx = c.esp;  // 0042138A mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0042138C mov [esp+0x1C], esp
    Push(c, c.edx);  // 00421390 push edx
    W8(c.esp + 0x8Cu, uint8_t(0x4u));  // 00421391 mov byte ptr [esp+0x8C], 0x04
    W32(c.eax, c.xmm[0].u[0]);  // 00421399 movss [eax], xmm0
    CallAt(c, 0x0011D5E0, 0x004213A2);  // 0042139D call 0x0011D5E0
    c.eax = R32(c.esp + 0x50u);  // 004213A2 mov eax, [esp+0x50]
    Push(c, c.eax);  // 004213A6 push eax
    Push(c, c.ecx);  // 004213A7 push ecx
    c.ecx = R32(c.esp + 0x50u);  // 004213A8 mov ecx, [esp+0x50]
    c.eax = c.esp;  // 004213AC mov eax, esp
    W32(c.eax, c.ecx);  // 004213AE mov [eax], ecx
loc_004213B0:
    W8(c.esp + 0x90u, uint8_t(0x2u));  // 004213B0 mov byte ptr [esp+0x90], 0x02
    W32(c.esp + 0x28u, c.esp);  // 004213B8 mov [esp+0x28], esp
    CallAt(c, 0x001C7600, 0x004213C1);  // 004213BC call 0x001C7600
    c.esp = c.esp + 0x1Cu;  // 004213C1 add esp, 0x1C
loc_004213C4:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x80u)));  // 004213C4 mov al, byte ptr [esp+0x80]
    if ((c.eax & 0xFF) == 0) goto loc_00421413;  // 004213CD jz 0x00421413
    Push(c, c.ecx);  // 004213CF push ecx
    c.eax = c.esp;  // 004213D0 mov eax, esp
    W32(c.esp + 0x84u, c.esp);  // 004213D2 mov [esp+0x84], esp
    Push(c, c.ecx);  // 004213D9 push ecx
    W32(c.eax, 0x0u);  // 004213DA mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 004213E0 mov eax, esp
    W32(c.eax, 0x0u);  // 004213E2 mov dword ptr [eax], 0x00
    c.edx = R32(c.esp + 0x3Cu);  // 004213E8 mov edx, [esp+0x3C]
    W32(c.esp + 0x88u, c.esp);  // 004213EC mov [esp+0x88], esp
    c.eax = 0x199A4u;  // 004213F3 mov eax, 0x199A4
    Push(c, c.eax);  // 004213F8 push eax
    c.ecx = 0xCE00786Eu;  // 004213F9 mov ecx, 0xCE00786E
    Push(c, c.ecx);  // 004213FE push ecx
    Push(c, c.ecx);  // 004213FF push ecx
    c.eax = c.esp;  // 00421400 mov eax, esp
    W32(c.esp + 0x94u, c.esp);  // 00421402 mov [esp+0x94], esp
    W32(c.eax, c.edx);  // 00421409 mov [eax], edx
    CallAt(c, 0x0011E650, 0x00421410);  // 0042140B call 0x0011E650
    c.esp = c.esp + 0x14u;  // 00421410 add esp, 0x14
loc_00421413:
    c.ecx = c.esp + 0x40u;  // 00421413 lea ecx, [esp+0x40]
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 00421417 mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00421424);  // 0042141F call 0x0011D640
    c.ecx = R32(c.esp + 0x6Cu);  // 00421424 mov ecx, [esp+0x6C]
    c.esi = Pop(c);  // 00421428 pop esi
    W32(c.fs_base, c.ecx);  // 00421429 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00421430 pop ebx
    c.esp = c.esp + 0x70u;  // 00421431 add esp, 0x70
    return Ret(c);  // 00421434 ret
loc_00421435:
    c.ecx = R32(0x922EA4u);  // 00421435 mov ecx, [0x00922EA4]
    Push(c, c.ecx);  // 0042143B push ecx
    Push(c, c.ecx);  // 0042143C push ecx
    c.ecx = c.esp;  // 0042143D mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0042143F mov [esp+0x10], esp
    Push(c, 0x922E90u);  // 00421443 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0042144D);  // 00421448 call 0x0011D5E0
    c.edx = R32(0x922EB4u);  // 0042144D mov edx, [0x00922EB4]
    LoadSS(c, 0, R32(0x83EB20u));  // 00421453 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.edx);  // 0042145B push edx
    Push(c, c.ecx);  // 0042145C push ecx
    c.eax = c.esp;  // 0042145D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0042145F mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00421463 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 00421464 movss [eax], xmm0
    c.eax = c.esp + 0x54u;  // 00421468 lea eax, [esp+0x54]
    c.ecx = c.esp;  // 0042146C mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0042146E mov [esp+0x20], esp
    Push(c, c.eax);  // 00421472 push eax
    W8(c.esp + 0x8Cu, uint8_t(0x3u));  // 00421473 mov byte ptr [esp+0x8C], 0x03
    CallAt(c, 0x0011D5E0, 0x00421480);  // 0042147B call 0x0011D5E0
    c.ecx = R32(c.esp + 0x50u);  // 00421480 mov ecx, [esp+0x50]
    c.edx = R32(c.esp + 0x48u);  // 00421484 mov edx, [esp+0x48]
    Push(c, c.ecx);  // 00421488 push ecx
    Push(c, c.ecx);  // 00421489 push ecx
    c.eax = c.esp;  // 0042148A mov eax, esp
    W32(c.eax, c.edx);  // 0042148C mov [eax], edx
    goto loc_004213B0;  // 0042148E jmp 0x004213B0
}

// BroLvl_prologue_FlakVierlingFire_WaitLoop_42605A (0042605A): a piece of BroLvl_prologue_FlakVierlingFire (+0x79A); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_Wait; the script interface's 0x92222C, 0x922BA0, 0x922290, 0x922B20, 0x922B24, 0x9224FC, 0x9228CC, 0x922230, 0x92250C, 0x9223C4, 0x922540; a loop
void BroLvl_prologue_FlakVierlingFire_WaitLoop_42605A(X86Context& c) {
    c.ebx = c.ebx;  // 0042605A lea ebx, [ebx]
loc_00426060:
    Push(c, 0x400u);  // 00426060 push 0x400
    CallAt(c, R32(0x92222Cu), 0x0042606B);  // 00426065 call [0x0092222C]
    c.eax = c.eax + 0x200u;  // 0042606B add eax, 0x200
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00426070 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 00426074 mulss xmm0, [esp+0x14]
    Push(c, 0xB4u);  // 0042607A push 0xB4
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0042607F movss [esp+0x1C], xmm0
    CallAt(c, R32(0x92222Cu), 0x0042608B);  // 00426085 call [0x0092222C]
    c.eax = c.eax + 0x5Au;  // 0042608B add eax, 0x5A
    c.edx = c.esp + 0x8Cu;  // 0042608E lea edx, [esp+0x8C]
    Push(c, c.ebx);  // 00426095 push ebx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00426096 cvtsi2ss xmm0, eax
    Push(c, c.edx);  // 0042609A push edx
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0042609B movss [esp+0x8C], xmm0
    CallAt(c, R32(0x922BA0u), 0x004260AA);  // 004260A4 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 004260AA mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004260AC mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004260AF mov eax, [eax+0x08]
    W32(c.esp + 0x64u, c.ecx);  // 004260B2 mov [esp+0x64], ecx
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 004260B6 movss xmm0, dword ptr [esp+0x64]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 004260BC movss [esp+0x7C], xmm0
    W32(c.esp + 0x68u, c.edx);  // 004260C2 mov [esp+0x68], edx
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 004260C6 movss xmm0, dword ptr [esp+0x68]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x8Cu));  // 004260CC addss xmm0, [esp+0x8C]
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 004260D5 movss [esp+0x80], xmm0
    c.ecx = c.esp + 0x7Cu;  // 004260DE lea ecx, [esp+0x7C]
    W32(c.esp + 0x6Cu, c.eax);  // 004260E2 mov [esp+0x6C], eax
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 004260E6 movss xmm0, dword ptr [esp+0x6C]
    Push(c, c.ecx);  // 004260EC push ecx
    c.edx = c.esp + 0x44u;  // 004260ED lea edx, [esp+0x44]
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 004260F1 movss [esp+0x88], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 004260FA movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 00426102 push edx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00426103 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00426109 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0042610F movss [esp+0x50], xmm0
    CallAt(c, R32(0x922290u), 0x0042611B);  // 00426115 call [0x00922290]
    c.eax = R32(c.esp + 0x48u);  // 0042611B mov eax, [esp+0x48]
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0042611F movss xmm0, dword ptr [esp+0x2C]
    c.ecx = R32(c.esp + 0x4Cu);  // 00426125 mov ecx, [esp+0x4C]
    c.edx = R32(c.esp + 0x50u);  // 00426129 mov edx, [esp+0x50]
    W32(c.esp + 0x78u, c.eax);  // 0042612D mov [esp+0x78], eax
    LoadSS(c, 1, R32(c.esp + 0x78u));  // 00426131 movss xmm1, dword ptr [esp+0x78]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00426137 mulss xmm1, xmm0
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 0042613B movss [esp+0x54], xmm1
    W32(c.esp + 0x7Cu, c.ecx);  // 00426141 mov [esp+0x7C], ecx
    LoadSS(c, 1, R32(c.esp + 0x7Cu));  // 00426145 movss xmm1, dword ptr [esp+0x7C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0042614B mulss xmm1, xmm0
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 0042614F movss [esp+0x58], xmm1
    W32(c.esp + 0x80u, c.edx);  // 00426155 mov [esp+0x80], edx
    LoadSS(c, 1, R32(c.esp + 0x80u));  // 0042615C movss xmm1, dword ptr [esp+0x80]
    c.eax = c.esp + 0xA8u;  // 00426165 lea eax, [esp+0xA8]
    Push(c, c.ebx);  // 0042616C push ebx
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0042616D mulss xmm1, xmm0
    Push(c, c.eax);  // 00426171 push eax
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 00426172 movss [esp+0x64], xmm1
    CallAt(c, R32(0x922B20u), 0x0042617E);  // 00426178 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0042617E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00426180 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00426183 mov eax, [eax+0x08]
    W32(c.esp + 0x68u, c.ecx);  // 00426186 mov [esp+0x68], ecx
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 0042618A movss xmm0, dword ptr [esp+0x68]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x5Cu));  // 00426190 addss xmm0, [esp+0x5C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00426196 movss [esp+0x38], xmm0
    W32(c.esp + 0x6Cu, c.edx);  // 0042619C mov [esp+0x6C], edx
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 004261A0 movss xmm0, dword ptr [esp+0x6C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x60u));  // 004261A6 addss xmm0, [esp+0x60]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004261AC movss [esp+0x3C], xmm0
    W32(c.esp + 0x70u, c.eax);  // 004261B2 mov [esp+0x70], eax
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 004261B6 movss xmm0, dword ptr [esp+0x70]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x64u));  // 004261BC addss xmm0, [esp+0x64]
    Push(c, c.edi);  // 004261C2 push edi
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004261C3 movss [esp+0x44], xmm0
    CallAt(c, 0x0011DB20, 0x004261CE);  // 004261C9 call 0x0011DB20
    c.esi = c.eax;  // 004261CE mov esi, eax
    c.esp = c.esp + 0x24u;  // 004261D0 add esp, 0x24
    if (c.esi == 0) {  // 004261D5 jnz 0x004261DC
        c.esi = 0x922E94u;  // 004261D7 mov esi, 0x922E94
    }
    Push(c, 0x726AFFBu);  // 004261DC push 0x726AFFB
    c.ecx = c.esi;  // 004261E1 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004261E8);  // 004261E3 call 0x0011DB70
    if (c.eax == 0) {  // 004261EA jnz 0x004261F9
        Push(c, c.eax);  // 004261EC push eax
        Push(c, 0x726AFFBu);  // 004261ED push 0x726AFFB
        c.ecx = c.esi;  // 004261F2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004261F9);  // 004261F4 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x18u);  // 004261F9 mov edx, [esp+0x18]
    c.eax = R32(c.eax);  // 004261FD mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 004261FF sub esp, 0x0C
    c.ecx = c.esp;  // 00426202 mov ecx, esp
    W32(c.ecx, c.edx);  // 00426204 mov [ecx], edx
    c.edx = R32(c.esp + 0x28u);  // 00426206 mov edx, [esp+0x28]
    W32(c.ecx + 0x4u, c.edx);  // 0042620A mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x2Cu);  // 0042620D mov edx, [esp+0x2C]
    Push(c, c.eax);  // 00426211 push eax
    W32(c.ecx + 0x8u, c.edx);  // 00426212 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0042621B);  // 00426215 call [0x00922B24]
    Push(c, c.edi);  // 0042621B push edi
    CallAt(c, 0x0011DB20, 0x00426221);  // 0042621C call 0x0011DB20
    c.esi = c.eax;  // 00426221 mov esi, eax
    c.esp = c.esp + 0x14u;  // 00426223 add esp, 0x14
    if (c.esi == 0) {  // 00426228 jnz 0x0042622F
        c.esi = 0x922E94u;  // 0042622A mov esi, 0x922E94
    }
    Push(c, 0x726AFFBu);  // 0042622F push 0x726AFFB
    c.ecx = c.esi;  // 00426234 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0042623B);  // 00426236 call 0x0011DB70
    if (c.eax == 0) {  // 0042623D jnz 0x0042624C
        Push(c, c.eax);  // 0042623F push eax
        Push(c, 0x726AFFBu);  // 00426240 push 0x726AFFB
        c.ecx = c.esi;  // 00426245 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0042624C);  // 00426247 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 0042624C mov ecx, [eax]
    Push(c, c.ebx);  // 0042624E push ebx
    Push(c, c.ecx);  // 0042624F push ecx
    CallAt(c, R32(0x9224FCu), 0x00426256);  // 00426250 call [0x009224FC]
    c.xmm[0] = X86Xmm{};  // 00426256 xorps xmm0, xmm0
    Push(c, c.edi);  // 00426259 push edi
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0042625A movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00426260 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00426266 movss [esp+0x38], xmm0
    CallAt(c, 0x0011DB20, 0x00426271);  // 0042626C call 0x0011DB20
    c.esi = c.eax;  // 00426271 mov esi, eax
    c.esp = c.esp + 0xCu;  // 00426273 add esp, 0x0C
    if (c.esi == 0) {  // 00426278 jnz 0x0042627F
        c.esi = 0x922E94u;  // 0042627A mov esi, 0x922E94
    }
    Push(c, 0x726AFFBu);  // 0042627F push 0x726AFFB
    c.ecx = c.esi;  // 00426284 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0042628B);  // 00426286 call 0x0011DB70
    if (c.eax == 0) {  // 0042628D jnz 0x0042629C
        Push(c, c.eax);  // 0042628F push eax
        Push(c, 0x726AFFBu);  // 00426290 push 0x726AFFB
        c.ecx = c.esi;  // 00426295 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0042629C);  // 00426297 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0042629C mov eax, [eax]
    c.edx = c.esp + 0x24u;  // 0042629E lea edx, [esp+0x24]
    Push(c, c.edx);  // 004262A2 push edx
    Push(c, c.eax);  // 004262A3 push eax
    Push(c, c.edi);  // 004262A4 push edi
    CallAt(c, R32(0x9228CCu), 0x004262AB);  // 004262A5 call [0x009228CC]
    Push(c, 0x3ECCCCCDu);  // 004262AB push 0x3ECCCCCD
    CallAt(c, R32(0x922230u), 0x004262B6);  // 004262B0 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004262B6 fadd [0x0083EBF8]
    c.esp = c.esp + 0xCu;  // 004262BC add esp, 0x0C
    FstpF(c, c.esp);  // 004262BF fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004262C7);  // 004262C2 call 0x0011E4F0
    Push(c, c.edi);  // 004262C7 push edi
    CallAt(c, 0x0011DB20, 0x004262CD);  // 004262C8 call 0x0011DB20
    c.esi = c.eax;  // 004262CD mov esi, eax
    c.esp = c.esp + 0x8u;  // 004262CF add esp, 0x08
    if (c.esi == 0) {  // 004262D4 jnz 0x004262DB
        c.esi = 0x922E94u;  // 004262D6 mov esi, 0x922E94
    }
    Push(c, 0x726AFFBu);  // 004262DB push 0x726AFFB
    c.ecx = c.esi;  // 004262E0 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004262E7);  // 004262E2 call 0x0011DB70
    if (c.eax == 0) {  // 004262E9 jnz 0x004262F8
        Push(c, c.eax);  // 004262EB push eax
        Push(c, 0x726AFFBu);  // 004262EC push 0x726AFFB
        c.ecx = c.esi;  // 004262F1 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004262F8);  // 004262F3 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 004262F8 mov ecx, [eax]
    Push(c, c.ecx);  // 004262FA push ecx
    CallAt(c, R32(0x92250Cu), 0x00426301);  // 004262FB call [0x0092250C]
    c.esp = c.esp + 0x4u;  // 00426301 add esp, 0x04
    CallAt(c, R32(0x9223C4u), 0x0042630A);  // 00426304 call [0x009223C4]
    if (int32_t(c.eax) < int32_t(c.ebp)) goto loc_00426060;  // 0042630C jl 0x00426060
    Push(c, c.edi);  // 00426312 push edi
    CallAt(c, 0x0011DB20, 0x00426318);  // 00426313 call 0x0011DB20
    c.esi = c.eax;  // 00426318 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0042631A add esp, 0x04
    if (c.esi == 0) {  // 0042631F jnz 0x00426326
        c.esi = 0x922E94u;  // 00426321 mov esi, 0x922E94
    }
    Push(c, 0x726AFFBu);  // 00426326 push 0x726AFFB
    c.ecx = c.esi;  // 0042632B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00426332);  // 0042632D call 0x0011DB70
    if (c.eax == 0) {  // 00426334 jnz 0x00426343
        Push(c, c.eax);  // 00426336 push eax
        Push(c, 0x726AFFBu);  // 00426337 push 0x726AFFB
        c.ecx = c.esi;  // 0042633C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00426343);  // 0042633E call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 00426343 mov edx, [eax]
    Push(c, c.edx);  // 00426345 push edx
    CallAt(c, R32(0x922540u), 0x0042634C);  // 00426346 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0042634C add esp, 0x04
    goto loc_0042638A;  // 0042634F jmp 0x0042638A
loc_0042638A:
    Push(c, c.edi);  // 0042638A push edi
    CallAt(c, 0x0011DB20, 0x00426390);  // 0042638B call 0x0011DB20
    c.esi = c.eax;  // 00426390 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00426392 add esp, 0x04
    if (c.esi == 0) {  // 00426397 jnz 0x0042639E
        c.esi = 0x922E94u;  // 00426399 mov esi, 0x922E94
    }
    Push(c, 0xF1FEA246u);  // 0042639E push 0xF1FEA246
    c.ecx = c.esi;  // 004263A3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004263AA);  // 004263A5 call 0x0011DB70
    if (c.eax == 0) {  // 004263AC jnz 0x004263C8
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004263AE mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 004263B3 mov byte ptr [esp+0x14], al
        c.ecx = R32(c.esp + 0x14u);  // 004263B7 mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 004263BB push ecx
        Push(c, 0xF1FEA246u);  // 004263BC push 0xF1FEA246
        c.ecx = c.esi;  // 004263C1 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004263C8);  // 004263C3 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x9Cu);  // 004263C8 mov ecx, [esp+0x9C]
    c.edi = Pop(c);  // 004263CF pop edi
    c.esi = Pop(c);  // 004263D0 pop esi
    c.ebp = Pop(c);  // 004263D1 pop ebp
    W8(c.eax, uint8_t(0x0u));  // 004263D2 mov byte ptr [eax], 0x00
    W32(c.fs_base, c.ecx);  // 004263D5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004263DC pop ebx
    c.esp = c.esp + 0x98u;  // 004263DD add esp, 0x98
    return Ret(c);  // 004263E3 ret
}

// BroLvl_prologue_WaitLoop_426BD0 (00426BD0): calls ScrField_script_radius, Scr_Wait, ScriptString_Release; the script interface's 0x9221C4, 0x922530, 0x92280C, 0x922928, 0x92216C, 0x922808; a loop; an SEH frame
void BroLvl_prologue_WaitLoop_426BD0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00426BD0 push 0xFFFFFFFF
    Push(c, 0x33B83Fu);  // 00426BD2 push 0x33B83F
    c.eax = R32(c.fs_base);  // 00426BD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00426BDD push eax
    W32(c.fs_base, c.esp);  // 00426BDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00426BE5 sub esp, 0x10
    Push(c, c.ebx);  // 00426BE8 push ebx
    Push(c, c.ebp);  // 00426BE9 push ebp
    Push(c, c.esi);  // 00426BEA push esi
    Push(c, c.edi);  // 00426BEB push edi
    c.esi = 0u;  // 00426BEC xor esi, esi
    Push(c, c.esi);  // 00426BEE push esi
    Push(c, c.esi);  // 00426BEF push esi
    Push(c, c.esi);  // 00426BF0 push esi
    c.eax = c.esp + 0x50u;  // 00426BF1 lea eax, [esp+0x50]
    Push(c, 0xD786B4Cu);  // 00426BF5 push 0xD786B4C
    Push(c, c.eax);  // 00426BFA push eax
    W32(c.esp + 0x3Cu, c.esi);  // 00426BFB mov [esp+0x3C], esi
    c.ebx = 0u;  // 00426BFF xor ebx, ebx
    c.ebp = 0u;  // 00426C01 xor ebp, ebp
    W32(c.esp + 0x24u, c.esi);  // 00426C03 mov [esp+0x24], esi
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 00426C07 mov byte ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00426C12);  // 00426C0C call [0x009221C4]
    c.esp = c.esp + 0x10u;  // 00426C12 add esp, 0x10
    c.edi = c.eax;  // 00426C15 mov edi, eax
    c.eax = c.esp;  // 00426C17 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00426C19 mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 00426C1D mov [eax], edi
    CallAt(c, 0x00190450, 0x00426C24);  // 00426C1F call 0x00190450
    c.esp = c.esp + 0x4u;  // 00426C24 add esp, 0x04
loc_00426C27:
    W32(c.eax, c.esi);  // 00426C27 mov [eax], esi
    W32(c.esp + 0x14u, c.esi);  // 00426C29 mov [esp+0x14], esi
    c.ecx = c.ecx;  // 00426C2D lea ecx, [ecx]
loc_00426C30:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 00426C30 mov al, byte ptr [esp+0x18]
    if ((c.eax & 0xFF) != 0) {  // 00426C36 jz 0x00426C45
        Push(c, 0x3F000000u);  // 00426C38 push 0x3F000000
        CallAt(c, 0x0011E4F0, 0x00426C42);  // 00426C3D call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00426C42 add esp, 0x04
    }
    Push(c, 0x3DCCCCCDu);  // 00426C45 push 0x3DCCCCCD
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 00426C4A mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011E4F0, 0x00426C54);  // 00426C4F call 0x0011E4F0
    c.ecx = R32(0x921CD0u);  // 00426C54 mov ecx, [0x00921CD0]
    Push(c, c.edi);  // 00426C5A push edi
    Push(c, c.ecx);  // 00426C5B push ecx
    CallAt(c, R32(0x922530u), 0x00426C62);  // 00426C5C call [0x00922530]
    c.esp = c.esp + 0xCu;  // 00426C62 add esp, 0x0C
    if ((c.eax & 0xFF) == 0) goto loc_00426E5C;  // 00426C67 jz 0x00426E5C
    c.edx = R32(c.esp + 0x38u);  // 00426C6D mov edx, [esp+0x38]
    c.eax = 0u;  // 00426C71 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(c.edx)) ? 1u : 0u);  // 00426C75 setnle al
    if (c.eax != c.esi) {  // 00426C7A jz 0x00426C97
        Push(c, c.ecx);  // 00426C7C push ecx
        c.eax = c.esp;  // 00426C7D mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 00426C7F mov [esp+0x14], esp
        W32(c.eax, c.edi);  // 00426C83 mov [eax], edi
        CallAt(c, 0x00190450, 0x00426C8A);  // 00426C85 call 0x00190450
        c.esp = c.esp + 0x4u;  // 00426C8A add esp, 0x04
        c.ebx = 0u;  // 00426C8D xor ebx, ebx
        W32(c.eax, c.esi);  // 00426C8F mov [eax], esi
        c.ebp = 0u;  // 00426C91 xor ebp, ebp
        W32(c.esp + 0x10u, c.esi);  // 00426C93 mov [esp+0x10], esi
    }
    c.edx = R32(c.esp + 0x3Cu);  // 00426C97 mov edx, [esp+0x3C]
    c.eax = 0u;  // 00426C9B xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.edx)) ? 1u : 0u);  // 00426C9F setnle al
    if (c.eax != c.esi) {  // 00426CA4 jz 0x00426CC1
        Push(c, c.ecx);  // 00426CA6 push ecx
        c.eax = c.esp;  // 00426CA7 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 00426CA9 mov [esp+0x14], esp
        W32(c.eax, c.edi);  // 00426CAD mov [eax], edi
        CallAt(c, 0x00190450, 0x00426CB4);  // 00426CAF call 0x00190450
        c.esp = c.esp + 0x4u;  // 00426CB4 add esp, 0x04
        c.ebx = 0u;  // 00426CB7 xor ebx, ebx
        W32(c.eax, c.esi);  // 00426CB9 mov [eax], esi
        c.ebp = 0u;  // 00426CBB xor ebp, ebp
        W32(c.esp + 0x10u, c.esi);  // 00426CBD mov [esp+0x10], esi
    }
    c.edx = R32(c.esp + 0x40u);  // 00426CC1 mov edx, [esp+0x40]
    c.ecx = R32(c.esp + 0x10u);  // 00426CC5 mov ecx, [esp+0x10]
    c.eax = 0u;  // 00426CC9 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edx)) ? 1u : 0u);  // 00426CCD setnle al
    if (c.eax != c.esi) {  // 00426CD2 jz 0x00426CEF
        Push(c, c.ecx);  // 00426CD4 push ecx
        c.eax = c.esp;  // 00426CD5 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 00426CD7 mov [esp+0x14], esp
        W32(c.eax, c.edi);  // 00426CDB mov [eax], edi
        CallAt(c, 0x00190450, 0x00426CE2);  // 00426CDD call 0x00190450
        c.esp = c.esp + 0x4u;  // 00426CE2 add esp, 0x04
        c.ebx = 0u;  // 00426CE5 xor ebx, ebx
        W32(c.eax, c.esi);  // 00426CE7 mov [eax], esi
        c.ebp = 0u;  // 00426CE9 xor ebp, ebp
        W32(c.esp + 0x10u, c.esi);  // 00426CEB mov [esp+0x10], esi
    }
    c.eax = R32(0x921CD0u);  // 00426CEF mov eax, [0x00921CD0]
    Push(c, c.eax);  // 00426CF4 push eax
    CallAt(c, R32(0x92280Cu), 0x00426CFB);  // 00426CF5 call [0x0092280C]
    c.esp = c.esp + 0x4u;  // 00426CFB add esp, 0x04
    if (c.eax == 0) goto loc_00426DBB;  // 00426D00 jz 0x00426DBB
    ua = c.ebp; ub = R32(c.esp + 0x3Cu);
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 00426D0A mov byte ptr [esp+0x18], 0x01
    W32(c.esp + 0x14u, c.esi);  // 00426D0F mov [esp+0x14], esi
    if (ua == ub) goto loc_00426D5D;  // 00426D13 jz 0x00426D5D
    c.eax = R32(c.esp + 0x38u);  // 00426D15 mov eax, [esp+0x38]
    c.ebx = c.ebx + 1u;  // 00426D19 inc ebx
    if (c.ebx != c.eax) goto loc_00426C30;  // 00426D1C jnz 0x00426C30
    Push(c, c.ecx);  // 00426D22 push ecx
    c.eax = c.esp;  // 00426D23 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00426D25 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 00426D29 mov [eax], edi
    CallAt(c, 0x00190450, 0x00426D30);  // 00426D2B call 0x00190450
    W32(c.eax, 0x1u);  // 00426D30 mov dword ptr [eax], 0x01
    goto loc_00426D8E;  // 00426D36 jmp 0x00426D8E
loc_00426D38:
    c.eax = 0u;  // 00426D38 xor eax, eax
loc_00426D3A:
    c.esi = R32(c.eax);  // 00426D3A mov esi, [eax]
    Push(c, 0xCu);  // 00426D3C push 0x0C
    CallAt(c, R32(0x922928u), 0x00426D44);  // 00426D3E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00426D44 add esp, 0x04
    if (c.eax == 0) goto loc_00426D9F;  // 00426D49 jz 0x00426D9F
    W32(c.eax, 0x7F5BA0u);  // 00426D4B mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x420D00u);  // 00426D51 mov dword ptr [eax+0x04], 0x420D00
    W32(c.eax + 0x8u, c.esi);  // 00426D58 mov [eax+0x08], esi
    goto loc_00426DA1;  // 00426D5B jmp 0x00426DA1
loc_00426D5D:
    c.eax = R32(c.esp + 0x10u);  // 00426D5D mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x40u);  // 00426D61 mov ecx, [esp+0x40]
    c.eax = c.eax + 1u;  // 00426D65 inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 00426D68 mov [esp+0x10], eax
    if (ua != ub) goto loc_00426C30;  // 00426D6C jnz 0x00426C30
    Push(c, c.ecx);  // 00426D72 push ecx
    c.eax = c.esp;  // 00426D73 mov eax, esp
    W32(c.esp + 0x18u, 0xFFFFFFECu);  // 00426D75 mov dword ptr [esp+0x18], 0xFFFFFFEC
    W32(c.esp + 0x20u, c.esp);  // 00426D7D mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 00426D81 mov [eax], edi
    CallAt(c, 0x00190450, 0x00426D88);  // 00426D83 call 0x00190450
    W32(c.eax, 0x3u);  // 00426D88 mov dword ptr [eax], 0x03
loc_00426D8E:
    c.eax = R32(0x921CBCu);  // 00426D8E mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 00426D93 add esp, 0x04
    if (c.eax == c.esi) goto loc_00426D38;  // 00426D98 jz 0x00426D38
    c.eax = c.eax + 0x4u;  // 00426D9A add eax, 0x04
    goto loc_00426D3A;  // 00426D9D jmp 0x00426D3A
loc_00426D9F:
    c.eax = 0u;  // 00426D9F xor eax, eax
loc_00426DA1:
    Push(c, 0x0u);  // 00426DA1 push 0x00
    Push(c, c.eax);  // 00426DA3 push eax
    Push(c, c.esi);  // 00426DA4 push esi
    Push(c, 0x0u);  // 00426DA5 push 0x00
    Push(c, 0x0u);  // 00426DA7 push 0x00
    Push(c, 0x0u);  // 00426DA9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00426DB1);  // 00426DAB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00426DB1 add esp, 0x18
    c.esi = 0u;  // 00426DB4 xor esi, esi
    goto loc_00426C30;  // 00426DB6 jmp 0x00426C30
loc_00426DBB:
    c.ecx = R32(0x921CD0u);  // 00426DBB mov ecx, [0x00921CD0]
    Push(c, c.ecx);  // 00426DC1 push ecx
    CallAt(c, R32(0x922808u), 0x00426DC8);  // 00426DC2 call [0x00922808]
    c.esp = c.esp + 0x4u;  // 00426DC8 add esp, 0x04
    if (c.eax == 0) goto loc_00426E01;  // 00426DCD jz 0x00426E01
    if (c.ebx != R32(c.esp + 0x38u)) goto loc_00426E01;  // 00426DD3 jnz 0x00426E01
    c.eax = R32(c.esp + 0x3Cu);  // 00426DD5 mov eax, [esp+0x3C]
    c.ebp = c.ebp + 1u;  // 00426DD9 inc ebp
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x14u, c.esi);  // 00426DDC mov [esp+0x14], esi
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 00426DE0 mov byte ptr [esp+0x18], 0x01
    if (ua != ub) goto loc_00426C30;  // 00426DE5 jnz 0x00426C30
    Push(c, c.ecx);  // 00426DEB push ecx
    c.eax = c.esp;  // 00426DEC mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00426DEE mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 00426DF2 mov [eax], edi
    CallAt(c, 0x00190450, 0x00426DF9);  // 00426DF4 call 0x00190450
    W32(c.eax, 0x2u);  // 00426DF9 mov dword ptr [eax], 0x02
    goto loc_00426D8E;  // 00426DFF jmp 0x00426D8E
loc_00426E01:
    c.ecx = R32(c.esp + 0x14u);  // 00426E01 mov ecx, [esp+0x14]
    c.eax = 0u;  // 00426E05 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.esi)) ? 1u : 0u);  // 00426E09 setl al
    if (c.eax != c.esi) {  // 00426E0E jz 0x00426E1A
        c.ecx = c.ecx + 1u;  // 00426E10 inc ecx
        W32(c.esp + 0x14u, c.ecx);  // 00426E11 mov [esp+0x14], ecx
        goto loc_00426C30;  // 00426E15 jmp 0x00426C30
    }
    if (c.ebx != R32(c.esp + 0x38u)) goto loc_00426E30;  // 00426E1E jnz 0x00426E30
    if (c.ebp != R32(c.esp + 0x3Cu)) goto loc_00426E30;  // 00426E24 jnz 0x00426E30
    c.edx = R32(c.esp + 0x40u);  // 00426E26 mov edx, [esp+0x40]
    if (R32(c.esp + 0x10u) == c.edx) goto loc_00426E65;  // 00426E2E jz 0x00426E65
loc_00426E30:
    c.ecx = c.ecx + 1u;  // 00426E30 inc ecx
    ua = c.ecx; ub = 0x14u;
    W32(c.esp + 0x14u, c.ecx);  // 00426E34 mov [esp+0x14], ecx
    if (int32_t(ua) <= int32_t(ub)) goto loc_00426C30;  // 00426E38 jle 0x00426C30
    Push(c, c.ecx);  // 00426E3E push ecx
    c.eax = c.esp;  // 00426E3F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00426E41 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 00426E45 mov [eax], edi
    CallAt(c, 0x00190450, 0x00426E4C);  // 00426E47 call 0x00190450
    c.esp = c.esp + 0x4u;  // 00426E4C add esp, 0x04
    c.ebx = 0u;  // 00426E4F xor ebx, ebx
    c.ebp = 0u;  // 00426E51 xor ebp, ebp
    W32(c.esp + 0x10u, c.esi);  // 00426E53 mov [esp+0x10], esi
    goto loc_00426C27;  // 00426E57 jmp 0x00426C27
loc_00426E5C:
    c.esi = R32(c.esp + 0x30u);  // 00426E5C mov esi, [esp+0x30]
    W8(c.esi, uint8_t(0x0u));  // 00426E60 mov byte ptr [esi], 0x00
    goto loc_00426E6C;  // 00426E63 jmp 0x00426E6C
loc_00426E65:
    c.esi = R32(c.esp + 0x30u);  // 00426E65 mov esi, [esp+0x30]
    W8(c.esi, uint8_t(0x1u));  // 00426E69 mov byte ptr [esi], 0x01
loc_00426E6C:
    c.ecx = c.esp + 0x44u;  // 00426E6C lea ecx, [esp+0x44]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00426E70 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00426E7D);  // 00426E78 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 00426E7D mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 00426E81 pop edi
    c.eax = c.esi;  // 00426E82 mov eax, esi
    c.esi = Pop(c);  // 00426E84 pop esi
    c.ebp = Pop(c);  // 00426E85 pop ebp
    W32(c.fs_base, c.ecx);  // 00426E86 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00426E8D pop ebx
    c.esp = c.esp + 0x1Cu;  // 00426E8E add esp, 0x1C
    return Ret(c);  // 00426E91 ret
}

// BroLvl_prologue_MapGuys_RunOn_429940 (00429940): the texts map_guy1, map_guy2; calls ScriptString_FromText, DynArray_Resize, ScriptString_Release, ScrField_hasweapon, BroScr_PutGunInHand, ScriptString_Copy, BroScr_AnimLoopAtEnt, Scr_Free; the script interface's 0x9221C4, 0x922C44; an SEH frame
void BroLvl_prologue_MapGuys_RunOn_429940(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00429940 push 0xFFFFFFFF
    Push(c, 0x33BAB0u);  // 00429942 push 0x33BAB0
    c.eax = R32(c.fs_base);  // 00429947 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042994D push eax
    W32(c.fs_base, c.esp);  // 0042994E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00429955 sub esp, 0x14
    Push(c, c.ebx);  // 00429958 push ebx
    c.ebx = 0u;  // 00429959 xor ebx, ebx
    Push(c, c.esi);  // 0042995B push esi
    W32(c.esp + 0x10u, c.ebx);  // 0042995C mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00429960 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00429964 mov [esp+0x18], ebx
    Push(c, 0x7F4E94u);  // 00429968 push 0x7F4E94
    c.ecx = c.esp + 0xCu;  // 0042996D lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.ebx);  // 00429971 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x0042997A);  // 00429975 call 0x0011EB50
    Push(c, c.ebx);  // 0042997A push ebx
    Push(c, c.ebx);  // 0042997B push ebx
    Push(c, c.ebx);  // 0042997C push ebx
    c.eax = c.esp + 0x14u;  // 0042997D lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00429981 push 0xD786B4C
    Push(c, c.eax);  // 00429986 push eax
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00429987 mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221C4u), 0x00429992);  // 0042998C call [0x009221C4]
    c.esi = c.eax;  // 00429992 mov esi, eax
    c.eax = R32(c.esp + 0x2Cu);  // 00429994 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x14u;  // 00429998 add esp, 0x14
    if (c.eax <= c.ebx) {  // 0042999D jnbe 0x004299AC
        Push(c, 0x4u);  // 0042999F push 0x04
        Push(c, 0x1u);  // 004299A1 push 0x01
        c.ecx = c.esp + 0x18u;  // 004299A3 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x004299AC);  // 004299A7 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x10u);  // 004299AC mov ecx, [esp+0x10]
    W32(c.ecx, c.esi);  // 004299B0 mov [ecx], esi
    c.ecx = c.esp + 0x8u;  // 004299B2 lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 004299B6 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x004299BF);  // 004299BA call 0x0011D640
    if (R32(c.esp + 0x18u) <= c.ebx) {  // 004299C3 jnbe 0x004299D2
        Push(c, 0x4u);  // 004299C5 push 0x04
        Push(c, 0x1u);  // 004299C7 push 0x01
        c.ecx = c.esp + 0x18u;  // 004299C9 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x004299D2);  // 004299CD call 0x00015A90
    }
    c.edx = R32(c.esp + 0x10u);  // 004299D2 mov edx, [esp+0x10]
    Push(c, c.ecx);  // 004299D6 push ecx
    c.ecx = R32(c.edx);  // 004299D7 mov ecx, [edx]
    c.eax = c.esp;  // 004299D9 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004299DB mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004299DF mov [eax], ecx
    CallAt(c, 0x001951F0, 0x004299E6);  // 004299E1 call 0x001951F0
    W32(c.eax, c.ebx);  // 004299E6 mov [eax], ebx
    c.eax = R32(c.esp + 0x1Cu);  // 004299E8 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 004299EC add esp, 0x04
    ua = c.eax; ub = c.ebx;
    c.esi = 0x36B1A5u;  // 004299F1 mov esi, 0x36B1A5
    if (ua <= ub) {  // 004299F6 jnbe 0x00429A05
        Push(c, 0x4u);  // 004299F8 push 0x04
        Push(c, 0x1u);  // 004299FA push 0x01
        c.ecx = c.esp + 0x18u;  // 004299FC lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x00429A05);  // 00429A00 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x10u);  // 00429A05 mov edx, [esp+0x10]
    Push(c, c.esi);  // 00429A09 push esi
    Push(c, c.ecx);  // 00429A0A push ecx
    c.ecx = R32(c.edx);  // 00429A0B mov ecx, [edx]
    c.eax = c.esp;  // 00429A0D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00429A0F mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00429A13 mov [eax], ecx
    CallAt(c, 0x001AD3F0, 0x00429A1A);  // 00429A15 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 00429A1A add esp, 0x08
    Push(c, 0x7F4E94u);  // 00429A1D push 0x7F4E94
    c.ecx = c.esp + 0xCu;  // 00429A22 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00429A2B);  // 00429A26 call 0x0011EB50
    ua = R32(c.esp + 0x18u); ub = c.ebx;
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 00429A2F mov byte ptr [esp+0x24], 0x02
    if (ua <= ub) {  // 00429A34 jnbe 0x00429A43
        Push(c, 0x4u);  // 00429A36 push 0x04
        Push(c, 0x1u);  // 00429A38 push 0x01
        c.ecx = c.esp + 0x18u;  // 00429A3A lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x00429A43);  // 00429A3E call 0x00015A90
    }
    c.esi = R32(c.esp + 0x10u);  // 00429A43 mov esi, [esp+0x10]
    Push(c, c.ecx);  // 00429A47 push ecx
    c.edx = c.esp + 0xCu;  // 00429A48 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 00429A4C mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00429A4E mov [esp+0x10], esp
    Push(c, c.edx);  // 00429A52 push edx
    CallAt(c, 0x0011D5E0, 0x00429A58);  // 00429A53 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00429A58 mov eax, [esi]
    Push(c, c.eax);  // 00429A5A push eax
    CallAt(c, R32(0x922C44u), 0x00429A61);  // 00429A5B call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00429A61 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00429A64 lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00429A68 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x00429A71);  // 00429A6C call 0x0011D640
    Push(c, 0x7F4E88u);  // 00429A71 push 0x7F4E88
    c.ecx = c.esp + 0xCu;  // 00429A76 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00429A7F);  // 00429A7A call 0x0011EB50
    Push(c, c.ebx);  // 00429A7F push ebx
    Push(c, c.ebx);  // 00429A80 push ebx
    Push(c, c.ebx);  // 00429A81 push ebx
    c.ecx = c.esp + 0x14u;  // 00429A82 lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00429A86 push 0xD786B4C
    Push(c, c.ecx);  // 00429A8B push ecx
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 00429A8C mov byte ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221C4u), 0x00429A97);  // 00429A91 call [0x009221C4]
    c.esi = c.eax;  // 00429A97 mov esi, eax
    c.eax = R32(c.esp + 0x2Cu);  // 00429A99 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x14u;  // 00429A9D add esp, 0x14
    if (c.eax <= 0x1u) {  // 00429AA3 jnbe 0x00429AB2
        Push(c, 0x5u);  // 00429AA5 push 0x05
        Push(c, 0x2u);  // 00429AA7 push 0x02
        c.ecx = c.esp + 0x18u;  // 00429AA9 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x00429AB2);  // 00429AAD call 0x00015A90
    }
    c.eax = R32(c.esp + 0x10u);  // 00429AB2 mov eax, [esp+0x10]
    c.eax = c.eax + 0x4u;  // 00429AB6 add eax, 0x04
    c.ecx = c.esp + 0x8u;  // 00429AB9 lea ecx, [esp+0x08]
    W32(c.eax, c.esi);  // 00429ABD mov [eax], esi
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00429ABF mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x00429AC8);  // 00429AC3 call 0x0011D640
    if (R32(c.esp + 0x18u) <= 0x1u) {  // 00429ACD jnbe 0x00429ADC
        Push(c, 0x5u);  // 00429ACF push 0x05
        Push(c, 0x2u);  // 00429AD1 push 0x02
        c.ecx = c.esp + 0x18u;  // 00429AD3 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x00429ADC);  // 00429AD7 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x10u);  // 00429ADC mov ecx, [esp+0x10]
    c.edx = R32(c.ecx + 0x4u);  // 00429AE0 mov edx, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 00429AE3 add ecx, 0x04
    Push(c, c.ecx);  // 00429AE6 push ecx
    c.eax = c.esp;  // 00429AE7 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00429AE9 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 00429AED mov [eax], edx
    CallAt(c, 0x001951F0, 0x00429AF4);  // 00429AEF call 0x001951F0
    W32(c.eax, c.ebx);  // 00429AF4 mov [eax], ebx
    c.eax = R32(c.esp + 0x1Cu);  // 00429AF6 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00429AFA add esp, 0x04
    ua = c.eax; ub = 0x1u;
    c.esi = 0x36B1A5u;  // 00429B00 mov esi, 0x36B1A5
    if (ua <= ub) {  // 00429B05 jnbe 0x00429B14
        Push(c, 0x5u);  // 00429B07 push 0x05
        Push(c, 0x2u);  // 00429B09 push 0x02
        c.ecx = c.esp + 0x18u;  // 00429B0B lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x00429B14);  // 00429B0F call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x10u);  // 00429B14 mov ecx, [esp+0x10]
    c.ecx = c.ecx + 0x4u;  // 00429B18 add ecx, 0x04
    Push(c, c.esi);  // 00429B1B push esi
    Push(c, c.ecx);  // 00429B1C push ecx
    c.ecx = R32(c.ecx);  // 00429B1D mov ecx, [ecx]
    c.eax = c.esp;  // 00429B1F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00429B21 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00429B25 mov [eax], ecx
    CallAt(c, 0x001AD3F0, 0x00429B2C);  // 00429B27 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 00429B2C add esp, 0x08
    Push(c, 0x7F4E88u);  // 00429B2F push 0x7F4E88
    c.ecx = c.esp + 0xCu;  // 00429B34 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00429B3D);  // 00429B38 call 0x0011EB50
    ua = R32(c.esp + 0x18u); ub = 0x1u;
    W8(c.esp + 0x24u, uint8_t(0x4u));  // 00429B42 mov byte ptr [esp+0x24], 0x04
    if (ua <= ub) {  // 00429B47 jnbe 0x00429B56
        Push(c, 0x5u);  // 00429B49 push 0x05
        Push(c, 0x2u);  // 00429B4B push 0x02
        c.ecx = c.esp + 0x18u;  // 00429B4D lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x00429B56);  // 00429B51 call 0x00015A90
    }
    c.esi = R32(c.esp + 0x10u);  // 00429B56 mov esi, [esp+0x10]
    Push(c, c.ecx);  // 00429B5A push ecx
    c.edx = c.esp + 0xCu;  // 00429B5B lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 00429B5F mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00429B61 mov [esp+0x10], esp
    Push(c, c.edx);  // 00429B65 push edx
    c.esi = c.esi + 0x4u;  // 00429B66 add esi, 0x04
    CallAt(c, 0x0011D5E0, 0x00429B6E);  // 00429B69 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00429B6E mov eax, [esi]
    Push(c, c.eax);  // 00429B70 push eax
    CallAt(c, R32(0x922C44u), 0x00429B77);  // 00429B71 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00429B77 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00429B7A lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00429B7E mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x00429B87);  // 00429B82 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00429B87 mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00429B8E jz 0x00429B95
        c.esi = c.eax + 0x4u;  // 00429B90 lea esi, [eax+0x04]
        goto loc_00429B97;  // 00429B93 jmp 0x00429B97
    }
    c.esi = 0u;  // 00429B95 xor esi, esi
loc_00429B97:
    c.edx = R32(0x922E84u);  // 00429B97 mov edx, [0x00922E84]
    W8(c.esp + 0xCu, uint8_t(0x1u));  // 00429B9D mov byte ptr [esp+0x0C], 0x01
    c.ecx = R32(c.esp + 0xCu);  // 00429BA2 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00429BA6 push ecx
    Push(c, c.ecx);  // 00429BA7 push ecx
    c.eax = c.esp;  // 00429BA8 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00429BAA mov [esp+0x14], esp
    Push(c, c.ecx);  // 00429BAE push ecx
    W32(c.eax, c.edx);  // 00429BAF mov [eax], edx
    c.ecx = R32(0x922E84u);  // 00429BB1 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00429BB7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00429BB9 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00429BBD mov [eax], ecx
    c.eax = 0xAE700724u;  // 00429BBF mov eax, 0xAE700724
    Push(c, c.eax);  // 00429BC4 push eax
    Push(c, c.ecx);  // 00429BC5 push ecx
    c.ecx = c.esp;  // 00429BC6 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00429BC8 mov [esp+0x20], esp
    Push(c, 0x922E90u);  // 00429BCC push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00429BD6);  // 00429BD1 call 0x0011D5E0
    c.eax = 0x846E3BD9u;  // 00429BD6 mov eax, 0x846E3BD9
    Push(c, c.eax);  // 00429BDB push eax
    c.edx = c.esp + 0x28u;  // 00429BDC lea edx, [esp+0x28]
    Push(c, c.edx);  // 00429BE0 push edx
    Push(c, c.esi);  // 00429BE1 push esi
    CallAt(c, 0x00178080, 0x00429BE7);  // 00429BE2 call 0x00178080
    c.eax = R32(c.esp + 0x30u);  // 00429BE7 mov eax, [esp+0x30]
    c.esp = c.esp + 0x20u;  // 00429BEB add esp, 0x20
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00429BF0 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != ub) {  // 00429BF8 jz 0x00429C03
        Push(c, c.eax);  // 00429BFA push eax
        CallAt(c, 0x002F5E10, 0x00429C00);  // 00429BFB call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00429C00 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 00429C03 mov ecx, [esp+0x1C]
    c.esi = Pop(c);  // 00429C07 pop esi
    W32(c.fs_base, c.ecx);  // 00429C08 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00429C0F pop ebx
    c.esp = c.esp + 0x20u;  // 00429C10 add esp, 0x20
    return Ret(c);  // 00429C13 ret
}

// BroLvl_prologue_CeilingDust_WaitTillLoop_42BEF0 (0042BEF0): the texts script_origin, dust_ceiling_lg; calls DynArray_Reserve12_PROLOGUE, ScriptString_FromText, DynArray_Resize, ScriptString_Release, Scr_WaitTill, Scr_Free; the script interface's 0x9222F0, 0x9221DC, 0x922540; a loop; an SEH frame
void BroLvl_prologue_CeilingDust_WaitTillLoop_42BEF0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0042BEF0 push 0xFFFFFFFF
    Push(c, 0x33BD15u);  // 0042BEF2 push 0x33BD15
    c.eax = R32(c.fs_base);  // 0042BEF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042BEFD push eax
    W32(c.fs_base, c.esp);  // 0042BEFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0042BF05 sub esp, 0x34
    Push(c, c.ebx);  // 0042BF08 push ebx
    Push(c, c.ebp);  // 0042BF09 push ebp
    Push(c, c.esi);  // 0042BF0A push esi
    Push(c, c.edi);  // 0042BF0B push edi
    c.edi = 0u;  // 0042BF0C xor edi, edi
    W32(c.esp + 0x20u, c.edi);  // 0042BF0E mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 0042BF12 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 0042BF16 mov [esp+0x28], edi
    W32(c.esp + 0x4Cu, c.edi);  // 0042BF1A mov [esp+0x4C], edi
    W32(c.esp + 0x2Cu, c.edi);  // 0042BF1E mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 0042BF22 mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 0042BF26 mov [esp+0x34], edi
    LoadSS(c, 0, R32(0x7F6230u));  // 0042BF2A movss xmm0, dword ptr [0x007F6230]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0042BF32 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F4E00u));  // 0042BF38 movss xmm0, dword ptr [0x007F4E00]
    Push(c, 0x4u);  // 0042BF40 push 0x04
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0042BF42 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83F238u));  // 0042BF48 movss xmm0, dword ptr [0x0083F238]
    c.esi = 0x1u;  // 0042BF50 mov esi, 0x01
    Push(c, c.esi);  // 0042BF55 push esi
    c.ecx = c.esp + 0x34u;  // 0042BF56 lea ecx, [esp+0x34]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 0042BF5A mov byte ptr [esp+0x54], 0x01
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0042BF5F movss [esp+0x48], xmm0
    CallAt(c, 0x0045CDE0, 0x0042BF6A);  // 0042BF65 call 0x0045CDE0
    c.ecx = R32(c.esp + 0x2Cu);  // 0042BF6A mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x38u);  // 0042BF6E mov edx, [esp+0x38]
    LoadSS(c, 0, R32(0x7F622Cu));  // 0042BF72 movss xmm0, dword ptr [0x007F622C]
    c.eax = c.ecx;  // 0042BF7A mov eax, ecx
    W32(c.eax, c.edx);  // 0042BF7C mov [eax], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0042BF7E mov edx, [esp+0x3C]
    W32(c.eax + 0x4u, c.edx);  // 0042BF82 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x40u);  // 0042BF85 mov edx, [esp+0x40]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0042BF89 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83F084u));  // 0042BF8F movss xmm0, dword ptr [0x0083F084]
    W32(c.eax + 0x8u, c.edx);  // 0042BF97 mov [eax+0x08], edx
    ua = R32(c.esp + 0x34u); ub = c.esi;
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0042BF9E movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83F1F4u));  // 0042BFA4 movss xmm0, dword ptr [0x0083F1F4]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0042BFAC movss [esp+0x40], xmm0
    if (ua > ub) {  // 0042BFB2 jbe 0x0042BFB9
        c.eax = c.ecx + 0xCu;  // 0042BFB4 lea eax, [ecx+0x0C]
        goto loc_0042BFD1;  // 0042BFB7 jmp 0x0042BFD1
    }
    Push(c, 0x5u);  // 0042BFB9 push 0x05
    Push(c, 0x2u);  // 0042BFBB push 0x02
    c.ecx = c.esp + 0x34u;  // 0042BFBD lea ecx, [esp+0x34]
    CallAt(c, 0x0045CDE0, 0x0042BFC6);  // 0042BFC1 call 0x0045CDE0
    c.eax = R32(c.esp + 0x2Cu);  // 0042BFC6 mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x2Cu);  // 0042BFCA mov ecx, [esp+0x2C]
    c.eax = c.eax + 0xCu;  // 0042BFCE add eax, 0x0C
loc_0042BFD1:
    c.edx = R32(c.esp + 0x38u);  // 0042BFD1 mov edx, [esp+0x38]
    LoadSS(c, 0, R32(0x7F6228u));  // 0042BFD5 movss xmm0, dword ptr [0x007F6228]
    W32(c.eax, c.edx);  // 0042BFDD mov [eax], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0042BFDF mov edx, [esp+0x3C]
    W32(c.eax + 0x4u, c.edx);  // 0042BFE3 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x40u);  // 0042BFE6 mov edx, [esp+0x40]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0042BFEA movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7F6224u));  // 0042BFF0 movss xmm0, dword ptr [0x007F6224]
    W32(c.eax + 0x8u, c.edx);  // 0042BFF8 mov [eax+0x08], edx
    ua = R32(c.esp + 0x34u); ub = 0x2u;
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0042C000 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83F0D8u));  // 0042C006 movss xmm0, dword ptr [0x0083F0D8]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0042C00E movss [esp+0x40], xmm0
    if (ua > ub) {  // 0042C014 jbe 0x0042C01B
        c.eax = c.ecx + 0x18u;  // 0042C016 lea eax, [ecx+0x18]
        goto loc_0042C02F;  // 0042C019 jmp 0x0042C02F
    }
    Push(c, 0x6u);  // 0042C01B push 0x06
    Push(c, 0x3u);  // 0042C01D push 0x03
    c.ecx = c.esp + 0x34u;  // 0042C01F lea ecx, [esp+0x34]
    CallAt(c, 0x0045CDE0, 0x0042C028);  // 0042C023 call 0x0045CDE0
    c.eax = R32(c.esp + 0x2Cu);  // 0042C028 mov eax, [esp+0x2C]
    c.eax = c.eax + 0x18u;  // 0042C02C add eax, 0x18
loc_0042C02F:
    c.ecx = R32(c.esp + 0x38u);  // 0042C02F mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 0042C033 mov edx, [esp+0x3C]
    W32(c.eax, c.ecx);  // 0042C037 mov [eax], ecx
    c.ecx = R32(c.esp + 0x40u);  // 0042C039 mov ecx, [esp+0x40]
    W32(c.eax + 0x4u, c.edx);  // 0042C03D mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 0042C040 mov [eax+0x08], ecx
    c.ebp = 0u;  // 0042C043 xor ebp, ebp
    W32(c.esp + 0x10u, c.edi);  // 0042C045 mov [esp+0x10], edi
    goto loc_0042C050;  // 0042C049 jmp 0x0042C050
loc_0042C04B:
    c.edi = R32(c.esp + 0x10u);  // 0042C04B mov edi, [esp+0x10]
loc_0042C050:
    Push(c, 0x83AB88u);  // 0042C050 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 0042C055 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0042C05E);  // 0042C059 call 0x0011EB50
    c.eax = R32(c.esp + 0x34u);  // 0042C05E mov eax, [esp+0x34]
    c.ebx = c.esi - 0x1u;  // 0042C062 lea ebx, [esi-0x01]
    ua = c.ebx; ub = c.eax;
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 0042C067 mov byte ptr [esp+0x4C], 0x02
    if (ua < ub) {  // 0042C06C jnb 0x0042C077
        c.edx = R32(c.esp + 0x2Cu);  // 0042C06E mov edx, [esp+0x2C]
        c.eax = c.edi + c.edx * 1;  // 0042C072 lea eax, [edi+edx*1]
        goto loc_0042C08C;  // 0042C075 jmp 0x0042C08C
    }
    c.eax = c.esi + 0x3u;  // 0042C077 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0042C07A push eax
    Push(c, c.esi);  // 0042C07B push esi
    c.ecx = c.esp + 0x34u;  // 0042C07C lea ecx, [esp+0x34]
    CallAt(c, 0x0045CDE0, 0x0042C085);  // 0042C080 call 0x0045CDE0
    c.ecx = R32(c.esp + 0x2Cu);  // 0042C085 mov ecx, [esp+0x2C]
    c.eax = c.edi + c.ecx * 1;  // 0042C089 lea eax, [edi+ecx*1]
loc_0042C08C:
    Push(c, 0x0u);  // 0042C08C push 0x00
    Push(c, c.eax);  // 0042C08E push eax
    c.edx = c.esp + 0x1Cu;  // 0042C08F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0042C093 push edx
    CallAt(c, R32(0x9222F0u), 0x0042C09A);  // 0042C094 call [0x009222F0]
    W32(c.esp + 0x28u, c.eax);  // 0042C09A mov [esp+0x28], eax
    c.eax = R32(c.esp + 0x34u);  // 0042C09E mov eax, [esp+0x34]
    c.esp = c.esp + 0xCu;  // 0042C0A2 add esp, 0x0C
    if (c.ebx < c.eax) {  // 0042C0A7 jnb 0x0042C0B2
        c.eax = R32(c.esp + 0x20u);  // 0042C0A9 mov eax, [esp+0x20]
        c.edi = c.eax + c.ebp * 1;  // 0042C0AD lea edi, [eax+ebp*1]
        goto loc_0042C0C7;  // 0042C0B0 jmp 0x0042C0C7
    }
    c.ecx = c.esi + 0x3u;  // 0042C0B2 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0042C0B5 push ecx
    Push(c, c.esi);  // 0042C0B6 push esi
    c.ecx = c.esp + 0x28u;  // 0042C0B7 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0042C0C0);  // 0042C0BB call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 0042C0C0 mov edx, [esp+0x20]
    c.edi = c.edx + c.ebp * 1;  // 0042C0C4 lea edi, [edx+ebp*1]
loc_0042C0C7:
    c.ecx = R32(c.esp + 0x1Cu);  // 0042C0C7 mov ecx, [esp+0x1C]
    c.eax = c.edi;  // 0042C0CB mov eax, edi
    W32(c.eax, c.ecx);  // 0042C0CD mov [eax], ecx
    c.ecx = c.esp + 0x14u;  // 0042C0CF lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0042C0D3 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x0042C0DD);  // 0042C0D8 call 0x0011D640
    Push(c, 0x7F6134u);  // 0042C0DD push 0x7F6134
    c.ecx = c.esp + 0x1Cu;  // 0042C0E2 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0042C0EB);  // 0042C0E6 call 0x0011EB50
    ua = c.ebx; ub = R32(c.esp + 0x28u);
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 0042C0EF mov byte ptr [esp+0x4C], 0x03
    if (ua < ub) {  // 0042C0F4 jnb 0x0042C0FA
        c.eax = c.edi;  // 0042C0F6 mov eax, edi
        goto loc_0042C10E;  // 0042C0F8 jmp 0x0042C10E
    }
    c.edx = c.esi + 0x3u;  // 0042C0FA lea edx, [esi+0x03]
    Push(c, c.edx);  // 0042C0FD push edx
    Push(c, c.esi);  // 0042C0FE push esi
    c.ecx = c.esp + 0x28u;  // 0042C0FF lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0042C108);  // 0042C103 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 0042C108 mov eax, [esp+0x20]
    c.eax = c.eax + c.ebp;  // 0042C10C add eax, ebp
loc_0042C10E:
    c.eax = R32(c.eax);  // 0042C10E mov eax, [eax]
    Push(c, 0x0u);  // 0042C110 push 0x00
    Push(c, 0x0u);  // 0042C112 push 0x00
    Push(c, 0x75C3B1BCu);  // 0042C114 push 0x75C3B1BC
    c.ecx = c.esp + 0x24u;  // 0042C119 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0042C11D push ecx
    Push(c, c.eax);  // 0042C11E push eax
    CallAt(c, R32(0x9221DCu), 0x0042C125);  // 0042C11F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0042C125 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0042C128 lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0042C12C mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x0042C136);  // 0042C131 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0042C136 mov ecx, [esp+0x10]
    c.ecx = c.ecx + 0xCu;  // 0042C13A add ecx, 0x0C
    c.esi = c.esi + 1u;  // 0042C13D inc esi
    c.eax = 0u;  // 0042C13E xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0042C140 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 0042C143 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(0x3u)) ? 1u : 0u);  // 0042C149 setl al
    W32(c.esp + 0x10u, c.ecx);  // 0042C14C mov [esp+0x10], ecx
    if (c.eax != 0) goto loc_0042C04B;  // 0042C152 jnz 0x0042C04B
    ua = R32(c.esp + 0x28u); ub = 0x2u;
    c.esi = 0x75C3B1BCu;  // 0042C15D mov esi, 0x75C3B1BC
    if (ua > ub) {  // 0042C162 jbe 0x0042C16D
        c.edi = R32(c.esp + 0x20u);  // 0042C164 mov edi, [esp+0x20]
        c.eax = c.edi + 0x8u;  // 0042C168 lea eax, [edi+0x08]
        goto loc_0042C185;  // 0042C16B jmp 0x0042C185
    }
    Push(c, 0x6u);  // 0042C16D push 0x06
    Push(c, 0x3u);  // 0042C16F push 0x03
    c.ecx = c.esp + 0x28u;  // 0042C171 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0042C17A);  // 0042C175 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 0042C17A mov eax, [esp+0x20]
    c.edi = R32(c.esp + 0x20u);  // 0042C17E mov edi, [esp+0x20]
    c.eax = c.eax + 0x8u;  // 0042C182 add eax, 0x08
loc_0042C185:
    c.eax = R32(c.eax);  // 0042C185 mov eax, [eax]
    Push(c, c.esi);  // 0042C187 push esi
    Push(c, c.ecx);  // 0042C188 push ecx
    c.ecx = c.esp;  // 0042C189 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0042C18B mov [esp+0x24], esp
    W32(c.ecx, c.eax);  // 0042C18F mov [ecx], eax
    CallAt(c, 0x0011E570, 0x0042C196);  // 0042C191 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0042C196 add esp, 0x08
    c.esi = 0u;  // 0042C199 xor esi, esi
    goto loc_0042C1A0;  // 0042C19B jmp 0x0042C1A0
loc_0042C1A0:
    if (c.esi < R32(c.esp + 0x28u)) {  // 0042C1A4 jnb 0x0042C1AB
        c.eax = c.edi + c.esi * 4;  // 0042C1A6 lea eax, [edi+esi*4]
        goto loc_0042C1C5;  // 0042C1A9 jmp 0x0042C1C5
    }
    c.eax = c.esi + 0x1u;  // 0042C1AB lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0042C1AE lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0042C1B1 push ecx
    Push(c, c.eax);  // 0042C1B2 push eax
    c.ecx = c.esp + 0x28u;  // 0042C1B3 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0042C1BC);  // 0042C1B7 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 0042C1BC mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 0042C1C0 lea eax, [edx+esi*4]
    c.edi = c.edx;  // 0042C1C3 mov edi, edx
loc_0042C1C5:
    c.eax = R32(c.eax);  // 0042C1C5 mov eax, [eax]
    Push(c, c.eax);  // 0042C1C7 push eax
    CallAt(c, R32(0x922540u), 0x0042C1CE);  // 0042C1C8 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0042C1CE add esp, 0x04
    c.esi = c.esi + 1u;  // 0042C1D1 inc esi
    c.eax = 0u;  // 0042C1D2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x3u)) ? 1u : 0u);  // 0042C1D7 setl al
    if (c.eax != 0) goto loc_0042C1A0;  // 0042C1DC jnz 0x0042C1A0
    W8(c.esp + 0x4Cu, uint8_t((c.eax & 0xFF)));  // 0042C1DE mov byte ptr [esp+0x4C], al
    c.eax = R32(c.esp + 0x2Cu);  // 0042C1E2 mov eax, [esp+0x2C]
    if (c.eax != 0) {  // 0042C1E8 jz 0x0042C1F3
        Push(c, c.eax);  // 0042C1EA push eax
        CallAt(c, 0x002F5E10, 0x0042C1F0);  // 0042C1EB call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0042C1F0 add esp, 0x04
    }
    ua = c.edi;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 0042C1F5 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua != 0) {  // 0042C1FD jz 0x0042C208
        Push(c, c.edi);  // 0042C1FF push edi
        CallAt(c, 0x002F5E10, 0x0042C205);  // 0042C200 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0042C205 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 0042C208 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 0042C20C pop edi
    c.esi = Pop(c);  // 0042C20D pop esi
    c.ebp = Pop(c);  // 0042C20E pop ebp
    W32(c.fs_base, c.ecx);  // 0042C20F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0042C216 pop ebx
    c.esp = c.esp + 0x40u;  // 0042C217 add esp, 0x40
    return Ret(c);  // 0042C21A ret
}

// BroLvl_prologue_Man1bAnim_WaitTill_42DA60 (0042DA60): the texts play anim man1b, PRO_E04L07_BLO_AwChristFA; calls Scr_HashScriptString, Scr_HashName, Mission_WaitForMessage, ScriptString_Copy, BroScr_HandleNoteTracks, ScriptString_Release, Scr_WaitTill, ScriptString_FromText, Scr_StartThread_ent_str_f_PROLOGUE, Scr_WaitFrames; the script interface's 0x92261C, 0x922620, 0x922B20, 0x922BA0, 0x9224C0, 0x922928, 0x92216C, 0x9221A4, 0x922540; an SEH frame
void BroLvl_prologue_Man1bAnim_WaitTill_42DA60(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0042DA60 push 0xFFFFFFFF
    Push(c, 0x33BE50u);  // 0042DA62 push 0x33BE50
    c.eax = R32(c.fs_base);  // 0042DA67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042DA6D push eax
    W32(c.fs_base, c.esp);  // 0042DA6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0042DA75 sub esp, 0x34
    Push(c, c.ebp);  // 0042DA78 push ebp
    Push(c, c.esi);  // 0042DA79 push esi
    Push(c, c.edi);  // 0042DA7A push edi
    c.eax = c.esp + 0x58u;  // 0042DA7B lea eax, [esp+0x58]
    Push(c, c.eax);  // 0042DA7F push eax
    c.ecx = c.esp + 0x10u;  // 0042DA80 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0042DA84 push ecx
    W32(c.esp + 0x50u, 0x0u);  // 0042DA85 mov dword ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D8B0, 0x0042DA92);  // 0042DA8D call 0x0011D8B0
    LoadSS(c, 0, R32(0x922EB8u));  // 0042DA92 movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x5Cu);  // 0042DA9A mov esi, [esp+0x5C]
    c.edx = c.esp + 0x60u;  // 0042DA9E lea edx, [esp+0x60]
    Push(c, c.edx);  // 0042DAA2 push edx
    c.eax = c.esp + 0x28u;  // 0042DAA3 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0042DAA7 push eax
    Push(c, c.esi);  // 0042DAA8 push esi
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0042DAA9 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0042DAAF movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0042DAB5 movss [esp+0x38], xmm0
    CallAt(c, R32(0x92261Cu), 0x0042DAC1);  // 0042DABB call [0x0092261C]
    c.ecx = R32(c.esp + 0x30u);  // 0042DAC1 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 0042DAC5 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 0042DAC9 mov eax, [esp+0x38]
    LoadSS(c, 0, R32(0x922EB8u));  // 0042DACD movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x48u, c.ecx);  // 0042DAD5 mov [esp+0x48], ecx
    c.ecx = c.esp + 0x6Cu;  // 0042DAD9 lea ecx, [esp+0x6C]
    W32(c.esp + 0x4Cu, c.edx);  // 0042DADD mov [esp+0x4C], edx
    Push(c, c.ecx);  // 0042DAE1 push ecx
    c.edx = c.esp + 0x34u;  // 0042DAE2 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0042DAE6 push edx
    Push(c, c.esi);  // 0042DAE7 push esi
    W32(c.esp + 0x5Cu, c.eax);  // 0042DAE8 mov [esp+0x5C], eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0042DAEC movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0042DAF2 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0042DAF8 movss [esp+0x44], xmm0
    CallAt(c, R32(0x922620u), 0x0042DB04);  // 0042DAFE call [0x00922620]
    c.eax = R32(c.esp + 0x3Cu);  // 0042DB04 mov eax, [esp+0x3C]
    c.ecx = R32(c.esp + 0x40u);  // 0042DB08 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 0042DB0C mov edx, [esp+0x44]
    c.esi = R32(c.esp + 0x70u);  // 0042DB10 mov esi, [esp+0x70]
    W32(c.esp + 0x48u, c.eax);  // 0042DB14 mov [esp+0x48], eax
    c.eax = R32(c.esp + 0x2Cu);  // 0042DB18 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x20u;  // 0042DB1C add esp, 0x20
    ua = c.eax; ub = 0x8337C4A6u;
    W32(c.esp + 0x2Cu, c.ecx);  // 0042DB24 mov [esp+0x2C], ecx
    W32(c.esp + 0x30u, c.edx);  // 0042DB28 mov [esp+0x30], edx
    if (ua == ub) {  // 0042DB2C jnz 0x0042DBF7
        c.edi = R32(0x8C5A28u);  // 0042DB32 mov edi, [0x008C5A28]
        c.eax = c.esp + 0x14u;  // 0042DB38 lea eax, [esp+0x14]
        Push(c, 0x7F63A0u);  // 0042DB3C push 0x7F63A0
        Push(c, c.eax);  // 0042DB41 push eax
        c.ebp = 0xCE00786Eu;  // 0042DB42 mov ebp, 0xCE00786E
        CallAt(c, 0x0011D890, 0x0042DB4C);  // 0042DB47 call 0x0011D890
        c.ecx = R32(c.eax);  // 0042DB4C mov ecx, [eax]
        c.esp = c.esp + 0x8u;  // 0042DB4E add esp, 0x08
        Push(c, c.ecx);  // 0042DB51 push ecx
        Push(c, c.ebp);  // 0042DB52 push ebp
        Push(c, c.ecx);  // 0042DB53 push ecx
        c.eax = c.esp;  // 0042DB54 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0042DB56 mov [esp+0x1C], esp
        W32(c.eax, c.esi);  // 0042DB5A mov [eax], esi
        CallAt(c, 0x00135630, 0x0042DB61);  // 0042DB5C call 0x00135630
        c.edx = c.esp + 0x28u;  // 0042DB61 lea edx, [esp+0x28]
        Push(c, c.esi);  // 0042DB65 push esi
        Push(c, c.edx);  // 0042DB66 push edx
        CallAt(c, R32(0x922B20u), 0x0042DB6D);  // 0042DB67 call [0x00922B20]
        c.ecx = R32(c.eax);  // 0042DB6D mov ecx, [eax]
        W32(c.esp + 0x48u, c.ecx);  // 0042DB6F mov [esp+0x48], ecx
        c.edx = R32(c.eax + 0x4u);  // 0042DB73 mov edx, [eax+0x04]
        W32(c.esp + 0x4Cu, c.edx);  // 0042DB76 mov [esp+0x4C], edx
        c.eax = R32(c.eax + 0x8u);  // 0042DB7A mov eax, [eax+0x08]
        c.ecx = c.esp + 0x30u;  // 0042DB7D lea ecx, [esp+0x30]
        Push(c, c.esi);  // 0042DB81 push esi
        Push(c, c.ecx);  // 0042DB82 push ecx
        W32(c.esp + 0x58u, c.eax);  // 0042DB83 mov [esp+0x58], eax
        CallAt(c, R32(0x922BA0u), 0x0042DB8D);  // 0042DB87 call [0x00922BA0]
        c.edx = R32(c.eax);  // 0042DB8D mov edx, [eax]
        W32(c.esp + 0x44u, c.edx);  // 0042DB8F mov [esp+0x44], edx
        c.ecx = R32(c.eax + 0x4u);  // 0042DB93 mov ecx, [eax+0x04]
        W32(c.esp + 0x48u, c.ecx);  // 0042DB96 mov [esp+0x48], ecx
        c.edx = R32(c.eax + 0x8u);  // 0042DB9A mov edx, [eax+0x08]
        Push(c, c.edi);  // 0042DB9D push edi
        c.eax = c.esp + 0x48u;  // 0042DB9E lea eax, [esp+0x48]
        Push(c, c.eax);  // 0042DBA2 push eax
        c.ecx = c.esp + 0x58u;  // 0042DBA3 lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 0042DBA7 push ecx
        Push(c, 0x4C094A57u);  // 0042DBA8 push 0x4C094A57
        Push(c, c.esi);  // 0042DBAD push esi
        W32(c.esp + 0x60u, c.edx);  // 0042DBAE mov [esp+0x60], edx
        CallAt(c, R32(0x9224C0u), 0x0042DBB8);  // 0042DBB2 call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 0042DBB8 add esp, 0x2C
        c.ecx = c.esp;  // 0042DBBB mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 0042DBBD mov [esp+0x18], esp
        Push(c, 0x922E90u);  // 0042DBC1 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x0042DBCB);  // 0042DBC6 call 0x0011D5E0
        Push(c, 0x0u);  // 0042DBCB push 0x00
        c.eax = 0x4C094A57u;  // 0042DBCD mov eax, 0x4C094A57
        Push(c, c.eax);  // 0042DBD2 push eax
        Push(c, c.ecx);  // 0042DBD3 push ecx
        c.eax = c.esp;  // 0042DBD4 mov eax, esp
        c.edx = c.esp + 0x20u;  // 0042DBD6 lea edx, [esp+0x20]
        W32(c.esp + 0x24u, c.esp);  // 0042DBDA mov [esp+0x24], esp
        Push(c, c.edx);  // 0042DBDE push edx
        W32(c.eax, c.esi);  // 0042DBDF mov [eax], esi
        CallAt(c, 0x001ADA20, 0x0042DBE6);  // 0042DBE1 call 0x001ADA20
        c.esp = c.esp + 0x14u;  // 0042DBE6 add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 0042DBE9 lea ecx, [esp+0x10]
        CallAt(c, 0x0011D640, 0x0042DBF2);  // 0042DBED call 0x0011D640
        goto loc_0042DD01;  // 0042DBF2 jmp 0x0042DD01
    }
    if (c.eax != 0x8337C4A5u) goto loc_0042DC5F;  // 0042DBFC jnz 0x0042DC5F
    c.eax = R32(0x921CBCu);  // 0042DBFE mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0042DC05 jz 0x0042DC0C
        c.eax = c.eax + 0x4u;  // 0042DC07 add eax, 0x04
        goto loc_0042DC0E;  // 0042DC0A jmp 0x0042DC0E
    }
    c.eax = 0u;  // 0042DC0C xor eax, eax
loc_0042DC0E:
    c.edi = R32(c.eax);  // 0042DC0E mov edi, [eax]
    Push(c, 0xCu);  // 0042DC10 push 0x0C
    CallAt(c, R32(0x922928u), 0x0042DC18);  // 0042DC12 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0042DC18 add esp, 0x04
    if (c.eax != 0) {  // 0042DC1D jz 0x0042DC31
        W32(c.eax, 0x7F5BA0u);  // 0042DC1F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x41E060u);  // 0042DC25 mov dword ptr [eax+0x04], 0x41E060
        W32(c.eax + 0x8u, c.edi);  // 0042DC2C mov [eax+0x08], edi
        goto loc_0042DC33;  // 0042DC2F jmp 0x0042DC33
    }
    c.eax = 0u;  // 0042DC31 xor eax, eax
loc_0042DC33:
    Push(c, 0x0u);  // 0042DC33 push 0x00
    Push(c, c.eax);  // 0042DC35 push eax
    Push(c, c.edi);  // 0042DC36 push edi
    Push(c, 0x0u);  // 0042DC37 push 0x00
    Push(c, 0x0u);  // 0042DC39 push 0x00
    Push(c, 0x0u);  // 0042DC3B push 0x00
    CallAt(c, R32(0x92216Cu), 0x0042DC43);  // 0042DC3D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0042DC43 add esp, 0x18
    c.eax = 0x199A4u;  // 0042DC46 mov eax, 0x199A4
    Push(c, c.eax);  // 0042DC4B push eax
    Push(c, c.ecx);  // 0042DC4C push ecx
    c.eax = c.esp;  // 0042DC4D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0042DC4F mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0042DC53 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0042DC5A);  // 0042DC55 call 0x0011E570
    goto loc_0042DCFE;  // 0042DC5A jmp 0x0042DCFE
loc_0042DC5F:
    if (c.eax != 0x8337C4A4u) goto loc_0042DD01;  // 0042DC64 jnz 0x0042DD01
    Push(c, 0x7F6384u);  // 0042DC6A push 0x7F6384
    c.ecx = c.esp + 0x18u;  // 0042DC6F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0042DC78);  // 0042DC73 call 0x0011EB50
    c.edx = R32(0x921CBCu);  // 0042DC78 mov edx, [0x00921CBC]
    LoadSS(c, 0, R32(0x7F6380u));  // 0042DC7E movss xmm0, dword ptr [0x007F6380]
    c.ecx = c.esp + 0x10u;  // 0042DC86 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0042DC8A push ecx
    Push(c, c.eax);  // 0042DC8B push eax
    Push(c, c.ecx);  // 0042DC8C push ecx
    c.ecx = R32(c.edx + 0x848u);  // 0042DC8D mov ecx, [edx+0x848]
    c.eax = c.esp;  // 0042DC93 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0042DC95 mov [esp+0x24], esp
    Push(c, 0x41FE40u);  // 0042DC99 push 0x41FE40
    Push(c, 0x0u);  // 0042DC9E push 0x00
    Push(c, 0x0u);  // 0042DCA0 push 0x00
    Push(c, 0x0u);  // 0042DCA2 push 0x00
    Push(c, 0x0u);  // 0042DCA4 push 0x00
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 0042DCA6 mov byte ptr [esp+0x68], 0x01
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0042DCAB movss [esp+0x30], xmm0
    W32(c.eax, c.ecx);  // 0042DCB1 mov [eax], ecx
    CallAt(c, 0x0045AC20, 0x0042DCB8);  // 0042DCB3 call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 0042DCB8 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 0042DCBB lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 0042DCBF mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x0042DCC9);  // 0042DCC4 call 0x0011D640
    c.eax = 0x199A4u;  // 0042DCC9 mov eax, 0x199A4
    Push(c, c.eax);  // 0042DCCE push eax
    Push(c, c.ecx);  // 0042DCCF push ecx
    c.eax = c.esp;  // 0042DCD0 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0042DCD2 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0042DCD6 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0042DCDD);  // 0042DCD8 call 0x0011E570
    c.eax = R32(0x921CBCu);  // 0042DCDD mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0042DCE2 add esp, 0x08
    if (c.eax != 0) {  // 0042DCE7 jz 0x0042DCEE
        c.eax = c.eax + 0x4u;  // 0042DCE9 add eax, 0x04
        goto loc_0042DCF0;  // 0042DCEC jmp 0x0042DCF0
    }
    c.eax = 0u;  // 0042DCEE xor eax, eax
loc_0042DCF0:
    c.eax = R32(c.eax);  // 0042DCF0 mov eax, [eax]
    Push(c, 0xE0E566AFu);  // 0042DCF2 push 0xE0E566AF
    Push(c, c.eax);  // 0042DCF7 push eax
    CallAt(c, R32(0x9221A4u), 0x0042DCFE);  // 0042DCF8 call [0x009221A4]
loc_0042DCFE:
    c.esp = c.esp + 0x8u;  // 0042DCFE add esp, 0x08
loc_0042DD01:
    Push(c, 0x0u);  // 0042DD01 push 0x00
    CallAt(c, 0x0011E540, 0x0042DD08);  // 0042DD03 call 0x0011E540
    Push(c, c.esi);  // 0042DD08 push esi
    CallAt(c, R32(0x922540u), 0x0042DD0F);  // 0042DD09 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0042DD0F add esp, 0x08
    c.ecx = c.esp + 0x58u;  // 0042DD12 lea ecx, [esp+0x58]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 0042DD16 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0042DD23);  // 0042DD1E call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 0042DD23 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 0042DD27 pop edi
    c.esi = Pop(c);  // 0042DD28 pop esi
    W32(c.fs_base, c.ecx);  // 0042DD29 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0042DD30 pop ebp
    c.esp = c.esp + 0x40u;  // 0042DD31 add esp, 0x40
    return Ret(c);  // 0042DD34 ret
}

// BroLvl_prologue_WaitFramesLoop_42F940 (0042F940): calls DynArray_Resize, Scr_WaitFrames; the script interface's 0x922B20, 0x922BA0, 0x9226F8; a loop
void BroLvl_prologue_WaitFramesLoop_42F940(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x68u;  // 0042F940 sub esp, 0x68
    LoadSS(c, 0, R32(c.esp + 0x88u));  // 0042F943 movss xmm0, dword ptr [esp+0x88]
    c.eax = R32(0x921CBCu);  // 0042F94C mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x888u);  // 0042F951 mov ecx, [eax+0x888]
    ua = c.ecx;
    W32(c.esp, c.xmm[0].u[0]);  // 0042F959 movss [esp], xmm0
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 0042F95E movss xmm0, dword ptr [esp+0x8C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0042F967 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x7Cu));  // 0042F96D movss xmm0, dword ptr [esp+0x7C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0042F973 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x80u));  // 0042F979 movss xmm0, dword ptr [esp+0x80]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0042F982 movss [esp+0x1C], xmm0
    if (int32_t(ua) <= 0) goto loc_0042FBBE;  // 0042F988 jle 0x0042FBBE
    c.ecx = R32(c.esp);  // 0042F98E mov ecx, [esp]
    Push(c, c.ebx);  // 0042F991 push ebx
    Push(c, c.ebp);  // 0042F992 push ebp
    Push(c, c.esi);  // 0042F993 push esi
    Push(c, c.edi);  // 0042F994 push edi
    W32(c.esp + 0x14u, c.ecx);  // 0042F995 mov [esp+0x14], ecx
    c.ebx = 0u;  // 0042F999 xor ebx, ebx
    c.edi = 0x1u;  // 0042F99B mov edi, 0x01
loc_0042F9A0:
    c.esi = c.eax + 0x880u;  // 0042F9A0 lea esi, [eax+0x880]
    c.eax = R32(c.esi + 0x8u);  // 0042F9A6 mov eax, [esi+0x08]
    c.ebp = c.edi - 0x1u;  // 0042F9A9 lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 0042F9AE jb 0x0042F9BC
        c.edx = c.edi + 0x3u;  // 0042F9B0 lea edx, [edi+0x03]
        Push(c, c.edx);  // 0042F9B3 push edx
        Push(c, c.edi);  // 0042F9B4 push edi
        c.ecx = c.esi;  // 0042F9B5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0042F9BC);  // 0042F9B7 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0042F9BC mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 0042F9BE add eax, ebx
    c.eax = R32(c.eax);  // 0042F9C0 mov eax, [eax]
    Push(c, c.eax);  // 0042F9C2 push eax
    c.ecx = c.esp + 0x58u;  // 0042F9C3 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0042F9C7 push ecx
    CallAt(c, R32(0x922B20u), 0x0042F9CE);  // 0042F9C8 call [0x00922B20]
    c.edx = R32(c.eax);  // 0042F9CE mov edx, [eax]
    c.esi = R32(0x921CBCu);  // 0042F9D0 mov esi, [0x00921CBC]
    c.ecx = R32(c.eax + 0x4u);  // 0042F9D6 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0042F9D9 mov [esp+0x38], edx
    c.edx = R32(c.eax + 0x8u);  // 0042F9DD mov edx, [eax+0x08]
    c.eax = R32(c.esi + 0x888u);  // 0042F9E0 mov eax, [esi+0x888]
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 0042F9E6 movss xmm0, dword ptr [esp+0x38]
    c.esi = c.esi + 0x880u;  // 0042F9EC add esi, 0x880
    c.esp = c.esp + 0x8u;  // 0042F9F2 add esp, 0x08
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x34u, c.ecx);  // 0042F9F7 mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 0042F9FB mov [esp+0x38], edx
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0042F9FF movss [esp+0x10], xmm0
    if (ua >= ub) {  // 0042FA05 jb 0x0042FA13
        c.eax = c.edi + 0x3u;  // 0042FA07 lea eax, [edi+0x03]
        Push(c, c.eax);  // 0042FA0A push eax
        Push(c, c.edi);  // 0042FA0B push edi
        c.ecx = c.esi;  // 0042FA0C mov ecx, esi
        CallAt(c, 0x00015A90, 0x0042FA13);  // 0042FA0E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0042FA13 mov eax, [esi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0042FA15 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0042FA18 add eax, ebx
    Push(c, c.ecx);  // 0042FA1A push ecx
    c.edx = c.esp + 0x64u;  // 0042FA1B lea edx, [esp+0x64]
    Push(c, c.edx);  // 0042FA1F push edx
    CallAt(c, R32(0x922B20u), 0x0042FA26);  // 0042FA20 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0042FA26 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0042FA28 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0042FA2B mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.ecx);  // 0042FA2E mov [esp+0x44], ecx
    c.ecx = R32(c.esp + 0x18u);  // 0042FA32 mov ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.edx);  // 0042FA36 mov [esp+0x48], edx
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0042FA3A movss xmm0, dword ptr [esp+0x48]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0042FA40 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0042FA46 movss xmm0, dword ptr [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 0042FA4C add esp, 0x08
    W32(c.esp + 0x18u, c.ecx);  // 0042FA4F mov [esp+0x18], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x18u);
    W32(c.esp + 0x44u, c.eax);  // 0042FA58 mov [esp+0x44], eax
    if (fa > fb) {  // 0042FA5C jbe 0x0042FA65
        c.eax = 0x1u;  // 0042FA5E mov eax, 0x01
        goto loc_0042FA67;  // 0042FA63 jmp 0x0042FA67
    }
    c.eax = 0u;  // 0042FA65 xor eax, eax
loc_0042FA67:
    c.xmm[0] = X86Xmm{};  // 0042FA67 xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0042FA6A cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0042FA71 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0042FB10;  // 0042FA75 jnp 0x0042FB10
    c.edx = R32(c.esp + 0x1Cu);  // 0042FA7B mov edx, [esp+0x1C]
    W32(c.esp + 0x18u, c.edx);  // 0042FA7F mov [esp+0x18], edx
    c.edx = R32(c.esp + 0x20u);  // 0042FA83 mov edx, [esp+0x20]
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0042FA87 movss xmm1, dword ptr [esp+0x18]
    W32(c.esp + 0x24u, c.edx);  // 0042FA8D mov [esp+0x24], edx
    if (c.xmm[1].f[0] > F(c.esp + 0x24u)) {  // 0042FA96 jbe 0x0042FA9F
        c.eax = 0x1u;  // 0042FA98 mov eax, 0x01
        goto loc_0042FAA1;  // 0042FA9D jmp 0x0042FAA1
    }
    c.eax = 0u;  // 0042FA9F xor eax, eax
loc_0042FAA1:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0042FAA1 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0042FAA8 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0042FB10;  // 0042FAAC jnp 0x0042FB10
    c.eax = R32(c.esp + 0x28u);  // 0042FAAE mov eax, [esp+0x28]
    W32(c.esp + 0x24u, c.ecx);  // 0042FAB2 mov [esp+0x24], ecx
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 0042FAB6 movss xmm1, dword ptr [esp+0x24]
    W32(c.esp + 0x18u, c.eax);  // 0042FABC mov [esp+0x18], eax
    if (c.xmm[1].f[0] > F(c.esp + 0x18u)) {  // 0042FAC5 jbe 0x0042FACE
        c.eax = 0x1u;  // 0042FAC7 mov eax, 0x01
        goto loc_0042FAD0;  // 0042FACC jmp 0x0042FAD0
    }
    c.eax = 0u;  // 0042FACE xor eax, eax
loc_0042FAD0:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0042FAD0 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0042FAD7 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0042FB10;  // 0042FADB jnp 0x0042FB10
    c.ecx = R32(c.esp + 0x2Cu);  // 0042FADD mov ecx, [esp+0x2C]
    W32(c.esp + 0x24u, c.edx);  // 0042FAE1 mov [esp+0x24], edx
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 0042FAE5 movss xmm1, dword ptr [esp+0x24]
    W32(c.esp + 0x18u, c.ecx);  // 0042FAEB mov [esp+0x18], ecx
    if (c.xmm[1].f[0] > F(c.esp + 0x18u)) {  // 0042FAF4 jbe 0x0042FAFD
        c.eax = 0x1u;  // 0042FAF6 mov eax, 0x01
        goto loc_0042FAFF;  // 0042FAFB jmp 0x0042FAFF
    }
    c.eax = 0u;  // 0042FAFD xor eax, eax
loc_0042FAFF:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0042FAFF cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0042FB06 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0042FBA0;  // 0042FB0A jp 0x0042FBA0
loc_0042FB10:
    c.esi = R32(0x921CBCu);  // 0042FB10 mov esi, [0x00921CBC]
    c.eax = R32(c.esi + 0x888u);  // 0042FB16 mov eax, [esi+0x888]
    c.esi = c.esi + 0x880u;  // 0042FB1C add esi, 0x880
    if (c.ebp >= c.eax) {  // 0042FB24 jb 0x0042FB32
        c.edx = c.edi + 0x3u;  // 0042FB26 lea edx, [edi+0x03]
        Push(c, c.edx);  // 0042FB29 push edx
        Push(c, c.edi);  // 0042FB2A push edi
        c.ecx = c.esi;  // 0042FB2B mov ecx, esi
        CallAt(c, 0x00015A90, 0x0042FB32);  // 0042FB2D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0042FB32 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 0042FB34 add eax, ebx
    c.eax = R32(c.eax);  // 0042FB36 mov eax, [eax]
    Push(c, c.eax);  // 0042FB38 push eax
    c.ecx = c.esp + 0x70u;  // 0042FB39 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 0042FB3D push ecx
    CallAt(c, R32(0x922BA0u), 0x0042FB44);  // 0042FB3E call [0x00922BA0]
    c.edx = R32(c.eax);  // 0042FB44 mov edx, [eax]
    c.esi = R32(0x921CBCu);  // 0042FB46 mov esi, [0x00921CBC]
    W32(c.esp + 0x50u, c.edx);  // 0042FB4C mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 0042FB50 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 0042FB53 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 0042FB57 mov edx, [eax+0x08]
    c.esi = c.esi + 0x880u;  // 0042FB5A add esi, 0x880
    W32(c.esp + 0x58u, c.edx);  // 0042FB60 mov [esp+0x58], edx
    c.eax = R32(c.esi + 0x8u);  // 0042FB64 mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 0042FB67 add esp, 0x08
    if (c.ebp >= c.eax) {  // 0042FB6C jb 0x0042FB7A
        c.eax = c.edi + 0x3u;  // 0042FB6E lea eax, [edi+0x03]
        Push(c, c.eax);  // 0042FB71 push eax
        Push(c, c.edi);  // 0042FB72 push edi
        c.ecx = c.esi;  // 0042FB73 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0042FB7A);  // 0042FB75 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0042FB7A mov eax, [esi]
    Push(c, 0x1u);  // 0042FB7C push 0x01
    c.ecx = c.esp + 0x4Cu;  // 0042FB7E lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0042FB82 push ecx
    c.eax = c.eax + c.ebx;  // 0042FB83 add eax, ebx
    c.eax = R32(c.eax);  // 0042FB85 mov eax, [eax]
    c.edx = c.esp + 0x88u;  // 0042FB87 lea edx, [esp+0x88]
    Push(c, c.edx);  // 0042FB8E push edx
    Push(c, c.eax);  // 0042FB8F push eax
    CallAt(c, R32(0x9226F8u), 0x0042FB96);  // 0042FB90 call [0x009226F8]
    Push(c, 0x0u);  // 0042FB96 push 0x00
    CallAt(c, 0x0011E540, 0x0042FB9D);  // 0042FB98 call 0x0011E540
    c.esp = c.esp + 0x14u;  // 0042FB9D add esp, 0x14
loc_0042FBA0:
    c.eax = R32(0x921CBCu);  // 0042FBA0 mov eax, [0x00921CBC]
    c.edx = R32(c.eax + 0x888u);  // 0042FBA5 mov edx, [eax+0x888]
    c.edi = c.edi + 1u;  // 0042FBAB inc edi
    c.ecx = c.edi - 0x1u;  // 0042FBAC lea ecx, [edi-0x01]
    c.ebx = c.ebx + 0x4u;  // 0042FBAF add ebx, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_0042F9A0;  // 0042FBB4 jl 0x0042F9A0
    c.edi = Pop(c);  // 0042FBBA pop edi
    c.esi = Pop(c);  // 0042FBBB pop esi
    c.ebp = Pop(c);  // 0042FBBC pop ebp
    c.ebx = Pop(c);  // 0042FBBD pop ebx
loc_0042FBBE:
    c.esp = c.esp + 0x68u;  // 0042FBBE add esp, 0x68
    return Ret(c);  // 0042FBC1 ret
}

// BroLvl_prologue_WaitLoop_431840 (00431840): the texts stuka_turret_left, stuka_turret_right; calls ScriptString_FromText, ScriptString_Release, DynArray_ResizeInt_PROLOGUE, Scr_StartThread_ent_vec_hash_b_PROLOGUE, Scr_Wait; the script interface's 0x922188, 0x9221DC; a loop; an SEH frame
void BroLvl_prologue_WaitLoop_431840(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00431840 push 0xFFFFFFFF
    Push(c, 0x33C1E4u);  // 00431842 push 0x33C1E4
    c.eax = R32(c.fs_base);  // 00431847 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0043184D push eax
    W32(c.fs_base, c.esp);  // 0043184E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00431855 sub esp, 0x18
    c.eax = R32(c.esp + 0x28u);  // 00431858 mov eax, [esp+0x28]
    Push(c, c.ebx);  // 0043185C push ebx
    Push(c, c.ebp);  // 0043185D push ebp
    Push(c, c.esi);  // 0043185E push esi
    Push(c, c.edi);  // 0043185F push edi
    Push(c, 0x6730AE8u);  // 00431860 push 0x6730AE8
    Push(c, c.eax);  // 00431865 push eax
    CallAt(c, R32(0x922188u), 0x0043186C);  // 00431866 call [0x00922188]
    c.ecx = R32(c.esp + 0x44u);  // 0043186C mov ecx, [esp+0x44]
    c.ecx = R32(c.ecx + 0x8u);  // 00431870 mov ecx, [ecx+0x08]
    c.edx = R32(c.esp + 0x48u);  // 00431873 mov edx, [esp+0x48]
    c.edx = R32(c.edx + 0x8u);  // 00431877 mov edx, [edx+0x08]
    c.eax = 0u;  // 0043187A xor eax, eax
    c.esp = c.esp + 0x8u;  // 0043187C add esp, 0x08
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edx)) ? 1u : 0u);  // 00431881 setnle al
    W32(c.esp + 0x1Cu, c.ecx);  // 00431884 mov [esp+0x1C], ecx
    W32(c.esp + 0x20u, c.edx);  // 00431888 mov [esp+0x20], edx
    W32(c.esp + 0x10u, c.ecx);  // 0043188C mov [esp+0x10], ecx
    if (c.eax == 0) {  // 00431892 jnz 0x00431898
        W32(c.esp + 0x10u, c.edx);  // 00431894 mov [esp+0x10], edx
    }
    c.edi = R32(c.esp + 0x10u);  // 00431898 mov edi, [esp+0x10]
    c.eax = 0u;  // 0043189C xor eax, eax
    c.esi = 0u;  // 0043189E xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 004318A2 setnle al
    if (c.eax == 0) goto loc_00431AAE;  // 004318A7 jz 0x00431AAE
    c.ebp = R32(c.esp + 0x48u);  // 004318AD mov ebp, [esp+0x48]
    c.ebx = 0u;  // 004318B1 xor ebx, ebx
    goto loc_004318C0;  // 004318B3 jmp 0x004318C0
loc_004318B5:
    c.ecx = R32(c.esp + 0x1Cu);  // 004318B5 mov ecx, [esp+0x1C]
    c.esp = c.esp;  // 004318B9 lea esp, [esp]
loc_004318C0:
    c.xmm[0] = X86Xmm{};  // 004318C0 xorps xmm0, xmm0
    c.eax = 0u;  // 004318C3 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004318C7 setl al
    c.edi = 0u;  // 004318CA xor edi, edi
    if (c.eax == c.edi) goto loc_004319A7;  // 004318CE jz 0x004319A7
    c.eax = R32(c.esp + 0x3Cu);  // 004318D4 mov eax, [esp+0x3C]
    c.ecx = R32(c.eax);  // 004318D8 mov ecx, [eax]
    LoadSS(c, 1, R32(c.ecx + c.ebx * 1));  // 004318DA movss xmm1, dword ptr [ecx+ebx*1]
    c.ecx = c.ecx + c.ebx;  // 004318DF add ecx, ebx
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004318E4 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0043190A;  // 004318E8 jp 0x0043190A
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 004318EA movss xmm1, dword ptr [ecx+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004318F2 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0043190A;  // 004318F6 jp 0x0043190A
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 004318F8 movss xmm1, dword ptr [ecx+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00431900 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004319A7;  // 00431904 jnp 0x004319A7
loc_0043190A:
    Push(c, 0x7F6558u);  // 0043190A push 0x7F6558
    c.ecx = c.esp + 0x18u;  // 0043190F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00431918);  // 00431913 call 0x0011EB50
    c.edx = R32(c.esp + 0x38u);  // 00431918 mov edx, [esp+0x38]
    Push(c, c.edi);  // 0043191C push edi
    Push(c, c.edi);  // 0043191D push edi
    Push(c, c.edi);  // 0043191E push edi
    c.ecx = c.esp + 0x20u;  // 0043191F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00431923 push ecx
    Push(c, c.edx);  // 00431924 push edx
    W32(c.esp + 0x44u, c.edi);  // 00431925 mov [esp+0x44], edi
    CallAt(c, R32(0x9221DCu), 0x0043192F);  // 00431929 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0043192F add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00431932 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00431936 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00431943);  // 0043193E call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00431943 mov eax, [0x00921CBC]
    if (c.eax != c.edi) {  // 0043194A jz 0x0043194F
        c.edi = c.eax + 0x4u;  // 0043194C lea edi, [eax+0x04]
    }
    c.ecx = R32(c.esp + 0x44u);  // 0043194F mov ecx, [esp+0x44]
    if (c.esi < R32(c.ecx + 0x8u)) {  // 00431956 jnb 0x0043195F
        c.eax = R32(c.ecx);  // 00431958 mov eax, [ecx]
        c.eax = c.eax + c.esi * 4;  // 0043195A lea eax, [eax+esi*4]
        goto loc_00431975;  // 0043195D jmp 0x00431975
    }
    c.eax = c.esi + 0x1u;  // 0043195F lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00431962 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00431965 push edx
    Push(c, c.eax);  // 00431966 push eax
    CallAt(c, 0x0045C620, 0x0043196C);  // 00431967 call 0x0045C620
    c.eax = R32(c.esp + 0x44u);  // 0043196C mov eax, [esp+0x44]
    c.ecx = R32(c.eax);  // 00431970 mov ecx, [eax]
    c.eax = c.ecx + c.esi * 4;  // 00431972 lea eax, [ecx+esi*4]
loc_00431975:
    c.edx = c.esp + 0x4Cu;  // 00431975 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00431979 push edx
    c.edx = R32(c.edi);  // 0043197A mov edx, [edi]
    Push(c, c.eax);  // 0043197C push eax
    c.eax = R32(c.esp + 0x44u);  // 0043197D mov eax, [esp+0x44]
    c.ecx = R32(c.eax);  // 00431981 mov ecx, [eax]
    c.ecx = c.ecx + c.ebx;  // 00431983 add ecx, ebx
    Push(c, c.ecx);  // 00431985 push ecx
    Push(c, c.ecx);  // 00431986 push ecx
    c.eax = c.esp;  // 00431987 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00431989 mov [esp+0x34], esp
    Push(c, 0x4219E0u);  // 0043198D push 0x4219E0
    Push(c, 0x0u);  // 00431992 push 0x00
    Push(c, 0x0u);  // 00431994 push 0x00
    Push(c, 0x0u);  // 00431996 push 0x00
    Push(c, 0x0u);  // 00431998 push 0x00
    W32(c.eax, c.edx);  // 0043199A mov [eax], edx
    CallAt(c, 0x0045BAC0, 0x004319A1);  // 0043199C call 0x0045BAC0
    c.xmm[0] = X86Xmm{};  // 004319A1 xorps xmm0, xmm0
    c.esp = c.esp + 0x24u;  // 004319A4 add esp, 0x24
loc_004319A7:
    c.edx = R32(c.esp + 0x20u);  // 004319A7 mov edx, [esp+0x20]
    c.eax = 0u;  // 004319AB xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 004319AF setl al
    if (c.eax == 0) goto loc_00431A91;  // 004319B4 jz 0x00431A91
    c.eax = R32(c.esp + 0x40u);  // 004319BA mov eax, [esp+0x40]
    c.ecx = R32(c.eax);  // 004319BE mov ecx, [eax]
    LoadSS(c, 1, R32(c.ecx + c.ebx * 1));  // 004319C0 movss xmm1, dword ptr [ecx+ebx*1]
    c.ecx = c.ecx + c.ebx;  // 004319C5 add ecx, ebx
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004319CA lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004319F0;  // 004319CE jp 0x004319F0
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 004319D0 movss xmm1, dword ptr [ecx+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004319D8 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004319F0;  // 004319DC jp 0x004319F0
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 004319DE movss xmm1, dword ptr [ecx+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004319E6 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00431A91;  // 004319EA jnp 0x00431A91
loc_004319F0:
    Push(c, 0x7F6544u);  // 004319F0 push 0x7F6544
    c.ecx = c.esp + 0x1Cu;  // 004319F5 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004319FE);  // 004319F9 call 0x0011EB50
    c.edx = R32(c.esp + 0x38u);  // 004319FE mov edx, [esp+0x38]
    Push(c, 0x0u);  // 00431A02 push 0x00
    Push(c, 0x0u);  // 00431A04 push 0x00
    Push(c, 0x0u);  // 00431A06 push 0x00
    c.ecx = c.esp + 0x24u;  // 00431A08 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00431A0C push ecx
    Push(c, c.edx);  // 00431A0D push edx
    W32(c.esp + 0x44u, 0x1u);  // 00431A0E mov dword ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9221DCu), 0x00431A1C);  // 00431A16 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00431A1C add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00431A1F lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00431A23 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00431A30);  // 00431A2B call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00431A30 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 00431A37 jz 0x00431A3E
        c.edi = c.eax + 0x4u;  // 00431A39 lea edi, [eax+0x04]
        goto loc_00431A40;  // 00431A3C jmp 0x00431A40
    }
    c.edi = 0u;  // 00431A3E xor edi, edi
loc_00431A40:
    if (c.esi < R32(c.ebp + 0x8u)) {  // 00431A43 jnb 0x00431A4D
        c.eax = R32(c.ebp);  // 00431A45 mov eax, [ebp]
        c.eax = c.eax + c.esi * 4;  // 00431A48 lea eax, [eax+esi*4]
        goto loc_00431A62;  // 00431A4B jmp 0x00431A62
    }
    c.eax = c.esi + 0x1u;  // 00431A4D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00431A50 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00431A53 push ecx
    Push(c, c.eax);  // 00431A54 push eax
    c.ecx = c.ebp;  // 00431A55 mov ecx, ebp
    CallAt(c, 0x0045C620, 0x00431A5C);  // 00431A57 call 0x0045C620
    c.edx = R32(c.ebp);  // 00431A5C mov edx, [ebp]
    c.eax = c.edx + c.esi * 4;  // 00431A5F lea eax, [edx+esi*4]
loc_00431A62:
    c.edx = R32(c.esp + 0x40u);  // 00431A62 mov edx, [esp+0x40]
    c.ecx = c.esp + 0x4Cu;  // 00431A66 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00431A6A push ecx
    Push(c, c.eax);  // 00431A6B push eax
    c.eax = R32(c.edx);  // 00431A6C mov eax, [edx]
    c.eax = c.eax + c.ebx;  // 00431A6E add eax, ebx
    Push(c, c.eax);  // 00431A70 push eax
    Push(c, c.ecx);  // 00431A71 push ecx
    c.ecx = R32(c.edi);  // 00431A72 mov ecx, [edi]
    c.eax = c.esp;  // 00431A74 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00431A76 mov [esp+0x34], esp
    Push(c, 0x4219E0u);  // 00431A7A push 0x4219E0
    Push(c, 0x0u);  // 00431A7F push 0x00
    Push(c, 0x0u);  // 00431A81 push 0x00
    Push(c, 0x0u);  // 00431A83 push 0x00
    Push(c, 0x0u);  // 00431A85 push 0x00
    W32(c.eax, c.ecx);  // 00431A87 mov [eax], ecx
    CallAt(c, 0x0045BAC0, 0x00431A8E);  // 00431A89 call 0x0045BAC0
    c.esp = c.esp + 0x24u;  // 00431A8E add esp, 0x24
loc_00431A91:
    Push(c, 0x3DCCCCCDu);  // 00431A91 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00431A9B);  // 00431A96 call 0x0011E4F0
    c.eax = R32(c.esp + 0x14u);  // 00431A9B mov eax, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 00431A9F add esp, 0x04
    c.esi = c.esi + 1u;  // 00431AA2 inc esi
    c.ebx = c.ebx + 0xCu;  // 00431AA3 add ebx, 0x0C
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_004318B5;  // 00431AA8 jl 0x004318B5
loc_00431AAE:
    c.ecx = R32(c.esp + 0x28u);  // 00431AAE mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 00431AB2 pop edi
    c.esi = Pop(c);  // 00431AB3 pop esi
    c.ebp = Pop(c);  // 00431AB4 pop ebp
    W32(c.fs_base, c.ecx);  // 00431AB5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00431ABC pop ebx
    c.esp = c.esp + 0x24u;  // 00431ABD add esp, 0x24
    return Ret(c);  // 00431AC0 ret
}

// BroLvl_prologue_FlickitRagdollTest_WaitLoop_438140 (00438140): the texts flickit, Bip01 Pelvis, Bip01 Spine, Bip01 Spine1, Bip01 Spine2, Bip01 Neck, Bip01 Head, TAG_WEAPON_LEFT, TAG_WEAPON_RIGHT, Bip01 L Foot, Bip01 R Foot; calls DynArray_ReserveString_PROLOGUE, ScriptString_SetText, ScrValue_GetString22D8, ScrString_FromInt, ScriptString_EqualsString, ScriptString_Release, BroLvl_prologue_CheckAxisAgainstPlayer, ScriptString_Copy, Mission_Call128430_EntPos, Scr_Wait; the script interface's 0x9222E4, 0x922214, 0x922BA0, 0x92222C; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_prologue_FlickitRagdollTest_WaitLoop_438140(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00438140 push 0xFFFFFFFF
    Push(c, 0x33C843u);  // 00438142 push 0x33C843
    c.eax = R32(c.fs_base);  // 00438147 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0043814D push eax
    W32(c.fs_base, c.esp);  // 0043814E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 00438155 sub esp, 0x44
    Push(c, c.ebx);  // 00438158 push ebx
    Push(c, c.esi);  // 00438159 push esi
    Push(c, c.edi);  // 0043815A push edi
    Push(c, 0x82E098u);  // 0043815B push 0x82E098
    Push(c, 0x7F6AB4u);  // 00438160 push 0x7F6AB4
    CallAt(c, R32(0x9222E4u), 0x0043816B);  // 00438165 call [0x009222E4]
    c.edi = 0u;  // 0043816B xor edi, edi
    c.esp = c.esp + 0x8u;  // 0043816D add esp, 0x08
    W32(c.esp + 0x20u, c.edi);  // 00438170 mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 00438174 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 00438178 mov [esp+0x28], edi
    Push(c, 0xDu);  // 0043817C push 0x0D
    Push(c, 0xAu);  // 0043817E push 0x0A
    c.ecx = c.esp + 0x28u;  // 00438180 lea ecx, [esp+0x28]
    W32(c.esp + 0x60u, c.edi);  // 00438184 mov [esp+0x60], edi
    CallAt(c, 0x0045C2E0, 0x0043818D);  // 00438188 call 0x0045C2E0
    c.esi = R32(c.esp + 0x20u);  // 0043818D mov esi, [esp+0x20]
    c.ecx = c.esi + 0x24u;  // 00438191 lea ecx, [esi+0x24]
    Push(c, 0x832A30u);  // 00438194 push 0x832A30
    CallAt(c, 0x0011DD20, 0x0043819E);  // 00438199 call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0x8u) {  // 004381A3 jnbe 0x004381B6
        Push(c, 0xCu);  // 004381A5 push 0x0C
        Push(c, 0x9u);  // 004381A7 push 0x09
        c.ecx = c.esp + 0x28u;  // 004381A9 lea ecx, [esp+0x28]
        CallAt(c, 0x0045C2E0, 0x004381B2);  // 004381AD call 0x0045C2E0
        c.esi = R32(c.esp + 0x20u);  // 004381B2 mov esi, [esp+0x20]
    }
    c.ecx = c.esi + 0x20u;  // 004381B6 lea ecx, [esi+0x20]
    Push(c, 0x7F6478u);  // 004381B9 push 0x7F6478
    CallAt(c, 0x0011DD20, 0x004381C3);  // 004381BE call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0x7u) {  // 004381C8 jnbe 0x004381DB
        Push(c, 0xBu);  // 004381CA push 0x0B
        Push(c, 0x8u);  // 004381CC push 0x08
        c.ecx = c.esp + 0x28u;  // 004381CE lea ecx, [esp+0x28]
        CallAt(c, 0x0045C2E0, 0x004381D7);  // 004381D2 call 0x0045C2E0
        c.esi = R32(c.esp + 0x20u);  // 004381D7 mov esi, [esp+0x20]
    }
    c.ecx = c.esi + 0x1Cu;  // 004381DB lea ecx, [esi+0x1C]
    Push(c, 0x7F6214u);  // 004381DE push 0x7F6214
    CallAt(c, 0x0011DD20, 0x004381E8);  // 004381E3 call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0x6u) {  // 004381ED jnbe 0x00438200
        Push(c, 0xAu);  // 004381EF push 0x0A
        Push(c, 0x7u);  // 004381F1 push 0x07
        c.ecx = c.esp + 0x28u;  // 004381F3 lea ecx, [esp+0x28]
        CallAt(c, 0x0045C2E0, 0x004381FC);  // 004381F7 call 0x0045C2E0
        c.esi = R32(c.esp + 0x20u);  // 004381FC mov esi, [esp+0x20]
    }
    c.ecx = c.esi + 0x18u;  // 00438200 lea ecx, [esi+0x18]
    Push(c, 0x7F6468u);  // 00438203 push 0x7F6468
    CallAt(c, 0x0011DD20, 0x0043820D);  // 00438208 call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0x5u) {  // 00438212 jnbe 0x00438225
        Push(c, 0x9u);  // 00438214 push 0x09
        Push(c, 0x6u);  // 00438216 push 0x06
        c.ecx = c.esp + 0x28u;  // 00438218 lea ecx, [esp+0x28]
        CallAt(c, 0x0045C2E0, 0x00438221);  // 0043821C call 0x0045C2E0
        c.esi = R32(c.esp + 0x20u);  // 00438221 mov esi, [esp+0x20]
    }
    c.ecx = c.esi + 0x14u;  // 00438225 lea ecx, [esi+0x14]
    Push(c, 0x7F645Cu);  // 00438228 push 0x7F645C
    CallAt(c, 0x0011DD20, 0x00438232);  // 0043822D call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0x4u) {  // 00438237 jnbe 0x0043824A
        Push(c, 0x8u);  // 00438239 push 0x08
        Push(c, 0x5u);  // 0043823B push 0x05
        c.ecx = c.esp + 0x28u;  // 0043823D lea ecx, [esp+0x28]
        CallAt(c, 0x0045C2E0, 0x00438246);  // 00438241 call 0x0045C2E0
        c.esi = R32(c.esp + 0x20u);  // 00438246 mov esi, [esp+0x20]
    }
    c.ecx = c.esi + 0x10u;  // 0043824A lea ecx, [esi+0x10]
    Push(c, 0x83C714u);  // 0043824D push 0x83C714
    CallAt(c, 0x0011DD20, 0x00438257);  // 00438252 call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0x3u) {  // 0043825C jnbe 0x0043826F
        Push(c, 0x7u);  // 0043825E push 0x07
        Push(c, 0x4u);  // 00438260 push 0x04
        c.ecx = c.esp + 0x28u;  // 00438262 lea ecx, [esp+0x28]
        CallAt(c, 0x0045C2E0, 0x0043826B);  // 00438266 call 0x0045C2E0
        c.esi = R32(c.esp + 0x20u);  // 0043826B mov esi, [esp+0x20]
    }
    c.ecx = c.esi + 0xCu;  // 0043826F lea ecx, [esi+0x0C]
    Push(c, 0x7F644Cu);  // 00438272 push 0x7F644C
    CallAt(c, 0x0011DD20, 0x0043827C);  // 00438277 call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0x2u) {  // 00438281 jnbe 0x00438294
        Push(c, 0x6u);  // 00438283 push 0x06
        Push(c, 0x3u);  // 00438285 push 0x03
        c.ecx = c.esp + 0x28u;  // 00438287 lea ecx, [esp+0x28]
        CallAt(c, 0x0045C2E0, 0x00438290);  // 0043828B call 0x0045C2E0
        c.esi = R32(c.esp + 0x20u);  // 00438290 mov esi, [esp+0x20]
    }
    c.ecx = c.esi + 0x8u;  // 00438294 lea ecx, [esi+0x08]
    Push(c, 0x7F6438u);  // 00438297 push 0x7F6438
    CallAt(c, 0x0011DD20, 0x004382A1);  // 0043829C call 0x0011DD20
    if (R32(c.esp + 0x28u) <= 0x1u) {  // 004382A6 jnbe 0x004382B9
        Push(c, 0x5u);  // 004382A8 push 0x05
        Push(c, 0x2u);  // 004382AA push 0x02
        c.ecx = c.esp + 0x28u;  // 004382AC lea ecx, [esp+0x28]
        CallAt(c, 0x0045C2E0, 0x004382B5);  // 004382B0 call 0x0045C2E0
        c.esi = R32(c.esp + 0x20u);  // 004382B5 mov esi, [esp+0x20]
    }
    c.ecx = c.esi + 0x4u;  // 004382B9 lea ecx, [esi+0x04]
    Push(c, 0x83C65Cu);  // 004382BC push 0x83C65C
    CallAt(c, 0x0011DD20, 0x004382C6);  // 004382C1 call 0x0011DD20
    if (R32(c.esp + 0x28u) <= c.edi) {  // 004382CA jnbe 0x004382DD
        Push(c, 0x4u);  // 004382CC push 0x04
        Push(c, 0x1u);  // 004382CE push 0x01
        c.ecx = c.esp + 0x28u;  // 004382D0 lea ecx, [esp+0x28]
        CallAt(c, 0x0045C2E0, 0x004382D9);  // 004382D4 call 0x0045C2E0
        c.esi = R32(c.esp + 0x20u);  // 004382D9 mov esi, [esp+0x20]
    }
    Push(c, 0x83C64Cu);  // 004382DD push 0x83C64C
    c.ecx = c.esi;  // 004382E2 mov ecx, esi
    CallAt(c, 0x0011DD20, 0x004382E9);  // 004382E4 call 0x0011DD20
    c.esp = c.esp;  // 004382E9 lea esp, [esp]
loc_004382F0:
    c.eax = c.esp + 0x10u;  // 004382F0 lea eax, [esp+0x10]
    Push(c, 0x7F6AB4u);  // 004382F4 push 0x7F6AB4
    Push(c, c.eax);  // 004382F9 push eax
    CallAt(c, 0x0011A6B0, 0x004382FF);  // 004382FA call 0x0011A6B0
    c.esp = c.esp + 0x8u;  // 004382FF add esp, 0x08
    c.edi = c.eax;  // 00438302 mov edi, eax
    Push(c, 0x1u);  // 00438304 push 0x01
    c.ecx = c.esp + 0x10u;  // 00438306 lea ecx, [esp+0x10]
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 0043830A mov byte ptr [esp+0x5C], 0x01
    CallAt(c, 0x0011DED0, 0x00438314);  // 0043830F call 0x0011DED0
    Push(c, c.eax);  // 00438314 push eax
    Push(c, c.edi);  // 00438315 push edi
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 00438316 mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x0011D820, 0x00438320);  // 0043831B call 0x0011D820
    c.esp = c.esp + 0x8u;  // 00438320 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00438323 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00438327 mov bl, al
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 00438329 mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0011D640, 0x00438333);  // 0043832E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00438333 lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 00438337 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x00438341);  // 0043833C call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00438343 jz 0x00438437
        Push(c, 0x82E098u);  // 00438349 push 0x82E098
        Push(c, 0x7F6AB4u);  // 0043834E push 0x7F6AB4
        CallAt(c, R32(0x9222E4u), 0x00438359);  // 00438353 call [0x009222E4]
        c.ecx = c.esp + 0x20u;  // 00438359 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0043835D push ecx
        CallAt(c, 0x00431230, 0x00438363);  // 0043835E call 0x00431230
        c.ebx = R32(c.eax);  // 00438363 mov ebx, [eax]
        Push(c, c.ebx);  // 00438365 push ebx
        CallAt(c, R32(0x922214u), 0x0043836C);  // 00438366 call [0x00922214]
        c.esp = c.esp + 0x10u;  // 0043836C add esp, 0x10
        if (c.eax == 0) goto loc_004382F0;  // 00438371 jz 0x004382F0
        c.edx = R32(0x921CD0u);  // 00438377 mov edx, [0x00921CD0]
        Push(c, c.edx);  // 0043837D push edx
        c.eax = c.esp + 0x48u;  // 0043837E lea eax, [esp+0x48]
        Push(c, c.eax);  // 00438382 push eax
        CallAt(c, R32(0x922BA0u), 0x00438389);  // 00438383 call [0x00922BA0]
        c.edx = R32(c.eax + 0x4u);  // 00438389 mov edx, [eax+0x04]
        LoadSS(c, 0, R32(0x83EF1Cu));  // 0043838C movss xmm0, dword ptr [0x0083EF1C]
        c.ecx = R32(c.eax);  // 00438394 mov ecx, [eax]
        c.eax = R32(c.eax + 0x8u);  // 00438396 mov eax, [eax+0x08]
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00438399 movss [esp+0x34], xmm0
        W32(c.esp + 0x44u, c.edx);  // 0043839F mov [esp+0x44], edx
        LoadSS(c, 0, R32(c.esp + 0x44u));  // 004383A3 movss xmm0, dword ptr [esp+0x44]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004383A9 movss [esp+0x38], xmm0
        c.xmm[0] = X86Xmm{};  // 004383AF xorps xmm0, xmm0
        Push(c, 0xAu);  // 004383B2 push 0x0A
        W32(c.esp + 0x44u, c.ecx);  // 004383B4 mov [esp+0x44], ecx
        W32(c.esp + 0x4Cu, c.eax);  // 004383B8 mov [esp+0x4C], eax
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004383BC movss [esp+0x40], xmm0
        CallAt(c, R32(0x92222Cu), 0x004383C8);  // 004383C2 call [0x0092222C]
        c.edi = c.eax;  // 004383C8 mov edi, eax
        c.eax = R32(c.esp + 0x34u);  // 004383CA mov eax, [esp+0x34]
        c.esp = c.esp + 0xCu;  // 004383CE add esp, 0x0C
        if (c.edi >= c.eax) {  // 004383D3 jb 0x004383EA
            c.ecx = c.edi + 0x4u;  // 004383D5 lea ecx, [edi+0x04]
            Push(c, c.ecx);  // 004383D8 push ecx
            c.edx = c.edi + 0x1u;  // 004383D9 lea edx, [edi+0x01]
            Push(c, c.edx);  // 004383DC push edx
            c.ecx = c.esp + 0x28u;  // 004383DD lea ecx, [esp+0x28]
            CallAt(c, 0x0045C2E0, 0x004383E6);  // 004383E1 call 0x0045C2E0
            c.esi = R32(c.esp + 0x20u);  // 004383E6 mov esi, [esp+0x20]
        }
        Push(c, c.ecx);  // 004383EA push ecx
        c.edi = c.esi + c.edi * 4;  // 004383EB lea edi, [esi+edi*4]
        c.ecx = c.esp;  // 004383EE mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 004383F0 mov [esp+0x20], esp
        Push(c, c.edi);  // 004383F4 push edi
        CallAt(c, 0x0011D5E0, 0x004383FA);  // 004383F5 call 0x0011D5E0
        LoadSS(c, 0, R32(0x83EBECu));  // 004383FA movss xmm0, dword ptr [0x0083EBEC]
        c.edx = R32(c.esp + 0x30u);  // 00438402 mov edx, [esp+0x30]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00438406 movss [esp+0x18], xmm0
        c.eax = R32(c.esp + 0x18u);  // 0043840C mov eax, [esp+0x18]
        Push(c, c.eax);  // 00438410 push eax
        c.eax = R32(c.esp + 0x38u);  // 00438411 mov eax, [esp+0x38]
        c.esp = c.esp - 0xCu;  // 00438415 sub esp, 0x0C
        c.ecx = c.esp;  // 00438418 mov ecx, esp
        W32(c.ecx, c.edx);  // 0043841A mov [ecx], edx
        c.edx = R32(c.esp + 0x48u);  // 0043841C mov edx, [esp+0x48]
        W32(c.ecx + 0x4u, c.eax);  // 00438420 mov [ecx+0x04], eax
        Push(c, c.ecx);  // 00438423 push ecx
        c.eax = c.esp;  // 00438424 mov eax, esp
        W32(c.ecx + 0x8u, c.edx);  // 00438426 mov [ecx+0x08], edx
        W32(c.esp + 0x34u, c.esp);  // 00438429 mov [esp+0x34], esp
        W32(c.eax, c.ebx);  // 0043842D mov [eax], ebx
        CallAt(c, 0x00132BB0, 0x00438434);  // 0043842F call 0x00132BB0
        c.esp = c.esp + 0x18u;  // 00438434 add esp, 0x18
    }
    Push(c, 0x3DCCCCCDu);  // 00438437 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00438441);  // 0043843C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00438441 add esp, 0x04
    goto loc_004382F0;  // 00438444 jmp 0x004382F0
}

// BroLvl_prologue_JeepPassengerDrones_RunOn_43EAA0 (0043EAA0): a piece of BroLvl_prologue_JeepPassengerDrones (+0x1090); the texts event2_first_battle, event2_allies_group1, event2_drones1, event2_axis_group1, event2_allies_group1_ai, event2_axis_group1_ai, event2_inside_building; calls ScriptString_FromText, BroLvl_prologue_SpawnGroup, Scr_GetArgIntPair, Mission_Call13BE00_Level, ScriptString_Copy, BroLvl_prologue_SpawnGroup_437A90; the script interface's 0x9221A4; an SEH frame
void BroLvl_prologue_JeepPassengerDrones_RunOn_43EAA0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0043EAA0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0043EAA6 push 0xFFFFFFFF
    Push(c, 0x33C971u);  // 0043EAA8 push 0x33C971
    Push(c, c.eax);  // 0043EAAD push eax
    c.eax = R32(0x921CBCu);  // 0043EAAE mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 0043EAB3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0043EABA sub esp, 0x08
    ua = c.eax;
    Push(c, c.ebx);  // 0043EABF push ebx
    Push(c, c.esi);  // 0043EAC0 push esi
    Push(c, c.edi);  // 0043EAC1 push edi
    if (ua != 0) {  // 0043EAC2 jz 0x0043EAC9
        c.esi = c.eax + 0x4u;  // 0043EAC4 lea esi, [eax+0x04]
        goto loc_0043EACB;  // 0043EAC7 jmp 0x0043EACB
    }
    c.esi = 0u;  // 0043EAC9 xor esi, esi
loc_0043EACB:
    c.ebx = 0x1u;  // 0043EACB mov ebx, 0x01
    W8(c.esp + 0xCu, uint8_t((c.ebx & 0xFF)));  // 0043EAD0 mov byte ptr [esp+0x0C], bl
    c.eax = R32(c.esp + 0xCu);  // 0043EAD4 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0043EAD8 push eax
    Push(c, c.ecx);  // 0043EAD9 push ecx
    c.ecx = c.esp;  // 0043EADA mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0043EADC mov [esp+0x14], esp
    Push(c, 0x7F75ECu);  // 0043EAE0 push 0x7F75EC
    CallAt(c, 0x0011EB50, 0x0043EAEA);  // 0043EAE5 call 0x0011EB50
    Push(c, c.ecx);  // 0043EAEA push ecx
    c.ecx = R32(c.esi);  // 0043EAEB mov ecx, [esi]
    c.eax = c.esp;  // 0043EAED mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0043EAEF mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0043EAF3 mov [eax], ecx
    CallAt(c, 0x00437B20, 0x0043EAFA);  // 0043EAF5 call 0x00437B20
    c.eax = R32(0x921CBCu);  // 0043EAFA mov eax, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 0043EAFF add esp, 0x0C
    if (c.eax != 0) {  // 0043EB04 jz 0x0043EB0B
        c.esi = c.eax + 0x4u;  // 0043EB06 lea esi, [eax+0x04]
        goto loc_0043EB0D;  // 0043EB09 jmp 0x0043EB0D
    }
    c.esi = 0u;  // 0043EB0B xor esi, esi
loc_0043EB0D:
    W8(c.esp + 0xCu, uint8_t((c.ebx & 0xFF)));  // 0043EB0D mov byte ptr [esp+0x0C], bl
    c.edx = R32(c.esp + 0xCu);  // 0043EB11 mov edx, [esp+0x0C]
    Push(c, c.edx);  // 0043EB15 push edx
    Push(c, c.ecx);  // 0043EB16 push ecx
    c.ecx = c.esp;  // 0043EB17 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0043EB19 mov [esp+0x14], esp
    Push(c, 0x7F61D8u);  // 0043EB1D push 0x7F61D8
    CallAt(c, 0x0011EB50, 0x0043EB27);  // 0043EB22 call 0x0011EB50
    Push(c, c.ecx);  // 0043EB27 push ecx
    c.ecx = R32(c.esi);  // 0043EB28 mov ecx, [esi]
    c.eax = c.esp;  // 0043EB2A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0043EB2C mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0043EB30 mov [eax], ecx
    CallAt(c, 0x00437B20, 0x0043EB37);  // 0043EB32 call 0x00437B20
    c.eax = R32(0x921CBCu);  // 0043EB37 mov eax, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 0043EB3C add esp, 0x0C
    if (c.eax != 0) {  // 0043EB41 jz 0x0043EB48
        c.eax = c.eax + 0x4u;  // 0043EB43 add eax, 0x04
        goto loc_0043EB4A;  // 0043EB46 jmp 0x0043EB4A
    }
    c.eax = 0u;  // 0043EB48 xor eax, eax
loc_0043EB4A:
    c.eax = R32(c.eax);  // 0043EB4A mov eax, [eax]
    Push(c, 0xED13F6F0u);  // 0043EB4C push 0xED13F6F0
    Push(c, c.eax);  // 0043EB51 push eax
    CallAt(c, R32(0x9221A4u), 0x0043EB58);  // 0043EB52 call [0x009221A4]
    c.eax = R32(0x921CBCu);  // 0043EB58 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043EB5D add esp, 0x08
    if (c.eax != 0) {  // 0043EB62 jz 0x0043EB69
        c.esi = c.eax + 0x4u;  // 0043EB64 lea esi, [eax+0x04]
        goto loc_0043EB6B;  // 0043EB67 jmp 0x0043EB6B
    }
    c.esi = 0u;  // 0043EB69 xor esi, esi
loc_0043EB6B:
    Push(c, c.ecx);  // 0043EB6B push ecx
    c.ecx = c.esp;  // 0043EB6C mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0043EB6E mov [esp+0x10], esp
    Push(c, 0x7F75DCu);  // 0043EB72 push 0x7F75DC
    CallAt(c, 0x0011EB50, 0x0043EB7C);  // 0043EB77 call 0x0011EB50
    c.edx = R32(c.esi);  // 0043EB7C mov edx, [esi]
    Push(c, c.ecx);  // 0043EB7E push ecx
    c.eax = c.esp;  // 0043EB7F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0043EB81 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0043EB85 mov [eax], edx
    CallAt(c, 0x0013DDF0, 0x0043EB8C);  // 0043EB87 call 0x0013DDF0
    c.esp = c.esp + 0x4u;  // 0043EB8C add esp, 0x04
    c.ecx = c.esp;  // 0043EB8F mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0043EB91 mov [esp+0x10], esp
    Push(c, 0x7F5CBCu);  // 0043EB95 push 0x7F5CBC
    CallAt(c, 0x0011EB50, 0x0043EB9F);  // 0043EB9A call 0x0011EB50
    CallAt(c, 0x0013BFC0, 0x0043EBA4);  // 0043EB9F call 0x0013BFC0
    c.ecx = c.esp;  // 0043EBA4 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0043EBA6 mov [esp+0x10], esp
    Push(c, 0x7F61D8u);  // 0043EBAA push 0x7F61D8
    CallAt(c, 0x0011EB50, 0x0043EBB4);  // 0043EBAF call 0x0011EB50
    CallAt(c, 0x0013BFC0, 0x0043EBB9);  // 0043EBB4 call 0x0013BFC0
    c.eax = R32(0x921CBCu);  // 0043EBB9 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x4u;  // 0043EBBE add esp, 0x04
    if (c.eax != 0) {  // 0043EBC3 jz 0x0043EBCA
        c.esi = c.eax + 0x4u;  // 0043EBC5 lea esi, [eax+0x04]
        goto loc_0043EBCC;  // 0043EBC8 jmp 0x0043EBCC
    }
    c.esi = 0u;  // 0043EBCA xor esi, esi
loc_0043EBCC:
    W8(c.esp + 0xCu, uint8_t((c.ebx & 0xFF)));  // 0043EBCC mov byte ptr [esp+0x0C], bl
    c.eax = R32(c.esp + 0xCu);  // 0043EBD0 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0043EBD4 push eax
    Push(c, c.ecx);  // 0043EBD5 push ecx
    c.ecx = c.esp;  // 0043EBD6 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0043EBD8 mov [esp+0x14], esp
    Push(c, 0x7F61D8u);  // 0043EBDC push 0x7F61D8
    CallAt(c, 0x0011EB50, 0x0043EBE6);  // 0043EBE1 call 0x0011EB50
    Push(c, c.ecx);  // 0043EBE6 push ecx
    c.ecx = c.esp;  // 0043EBE7 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0043EBE9 mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 0043EBED push 0x922E90
    W32(c.esp + 0x2Cu, 0x0u);  // 0043EBF2 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D5E0, 0x0043EBFF);  // 0043EBFA call 0x0011D5E0
    Push(c, c.ecx);  // 0043EBFF push ecx
    c.ecx = R32(c.esi);  // 0043EC00 mov ecx, [esi]
    c.eax = c.esp;  // 0043EC02 mov eax, esp
    c.edi = c.edi | 0xFFFFFFFFu;  // 0043EC04 or edi, 0xFFFFFFFF
    W32(c.esp + 0x20u, c.esp);  // 0043EC07 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0043EC0B mov [eax], ecx
    W32(c.esp + 0x2Cu, c.edi);  // 0043EC0D mov [esp+0x2C], edi
    CallAt(c, 0x0042FD40, 0x0043EC16);  // 0043EC11 call 0x0042FD40
    c.eax = R32(0x921CBCu);  // 0043EC16 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x10u;  // 0043EC1B add esp, 0x10
    if (c.eax != 0) {  // 0043EC20 jz 0x0043EC27
        c.esi = c.eax + 0x4u;  // 0043EC22 lea esi, [eax+0x04]
        goto loc_0043EC29;  // 0043EC25 jmp 0x0043EC29
    }
    c.esi = 0u;  // 0043EC27 xor esi, esi
loc_0043EC29:
    W8(c.esp + 0xCu, uint8_t((c.ebx & 0xFF)));  // 0043EC29 mov byte ptr [esp+0x0C], bl
    c.edx = R32(c.esp + 0xCu);  // 0043EC2D mov edx, [esp+0x0C]
    Push(c, c.edx);  // 0043EC31 push edx
    Push(c, c.ecx);  // 0043EC32 push ecx
    c.ecx = c.esp;  // 0043EC33 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0043EC35 mov [esp+0x18], esp
    Push(c, 0x7F5CBCu);  // 0043EC39 push 0x7F5CBC
    CallAt(c, 0x0011EB50, 0x0043EC43);  // 0043EC3E call 0x0011EB50
    Push(c, c.ecx);  // 0043EC43 push ecx
    c.ecx = c.esp;  // 0043EC44 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0043EC46 mov [esp+0x18], esp
    Push(c, 0x922E90u);  // 0043EC4A push 0x922E90
    W32(c.esp + 0x2Cu, c.ebx);  // 0043EC4F mov [esp+0x2C], ebx
    CallAt(c, 0x0011D5E0, 0x0043EC58);  // 0043EC53 call 0x0011D5E0
    Push(c, c.ecx);  // 0043EC58 push ecx
    c.ecx = R32(c.esi);  // 0043EC59 mov ecx, [esi]
    c.eax = c.esp;  // 0043EC5B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0043EC5D mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0043EC61 mov [eax], ecx
    W32(c.esp + 0x2Cu, c.edi);  // 0043EC63 mov [esp+0x2C], edi
    CallAt(c, 0x0042FD40, 0x0043EC6C);  // 0043EC67 call 0x0042FD40
    c.eax = R32(0x921CBCu);  // 0043EC6C mov eax, [0x00921CBC]
    c.esp = c.esp + 0x10u;  // 0043EC71 add esp, 0x10
    if (c.eax != 0) {  // 0043EC76 jz 0x0043EC7D
        c.esi = c.eax + 0x4u;  // 0043EC78 lea esi, [eax+0x04]
        goto loc_0043EC7F;  // 0043EC7B jmp 0x0043EC7F
    }
    c.esi = 0u;  // 0043EC7D xor esi, esi
loc_0043EC7F:
    W8(c.esp + 0xCu, uint8_t((c.ebx & 0xFF)));  // 0043EC7F mov byte ptr [esp+0x0C], bl
    c.edx = R32(c.esp + 0xCu);  // 0043EC83 mov edx, [esp+0x0C]
    Push(c, c.edx);  // 0043EC87 push edx
    Push(c, c.ecx);  // 0043EC88 push ecx
    c.ecx = c.esp;  // 0043EC89 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0043EC8B mov [esp+0x18], esp
    Push(c, 0x7F75C4u);  // 0043EC8F push 0x7F75C4
    CallAt(c, 0x0011EB50, 0x0043EC99);  // 0043EC94 call 0x0011EB50
    Push(c, c.ecx);  // 0043EC99 push ecx
    c.ecx = c.esp;  // 0043EC9A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0043EC9C mov [esp+0x18], esp
    Push(c, 0x922E90u);  // 0043ECA0 push 0x922E90
    W32(c.esp + 0x2Cu, 0x2u);  // 0043ECA5 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011D5E0, 0x0043ECB2);  // 0043ECAD call 0x0011D5E0
    Push(c, c.ecx);  // 0043ECB2 push ecx
    c.ecx = R32(c.esi);  // 0043ECB3 mov ecx, [esi]
    c.eax = c.esp;  // 0043ECB5 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0043ECB7 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0043ECBB mov [eax], ecx
    W32(c.esp + 0x2Cu, c.edi);  // 0043ECBD mov [esp+0x2C], edi
    CallAt(c, 0x0042FD40, 0x0043ECC6);  // 0043ECC1 call 0x0042FD40
    c.eax = R32(0x921CBCu);  // 0043ECC6 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x10u;  // 0043ECCB add esp, 0x10
    if (c.eax != 0) {  // 0043ECD0 jz 0x0043ECD7
        c.esi = c.eax + 0x4u;  // 0043ECD2 lea esi, [eax+0x04]
        goto loc_0043ECD9;  // 0043ECD5 jmp 0x0043ECD9
    }
    c.esi = 0u;  // 0043ECD7 xor esi, esi
loc_0043ECD9:
    W8(c.esp + 0xCu, uint8_t((c.ebx & 0xFF)));  // 0043ECD9 mov byte ptr [esp+0x0C], bl
    c.edx = R32(c.esp + 0xCu);  // 0043ECDD mov edx, [esp+0x0C]
    Push(c, c.edx);  // 0043ECE1 push edx
    Push(c, c.ecx);  // 0043ECE2 push ecx
    c.ecx = c.esp;  // 0043ECE3 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0043ECE5 mov [esp+0x18], esp
    Push(c, 0x7F75ACu);  // 0043ECE9 push 0x7F75AC
    CallAt(c, 0x0011EB50, 0x0043ECF3);  // 0043ECEE call 0x0011EB50
    Push(c, c.ecx);  // 0043ECF3 push ecx
    c.ecx = c.esp;  // 0043ECF4 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0043ECF6 mov [esp+0x18], esp
    Push(c, 0x922E90u);  // 0043ECFA push 0x922E90
    W32(c.esp + 0x2Cu, 0x3u);  // 0043ECFF mov dword ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011D5E0, 0x0043ED0C);  // 0043ED07 call 0x0011D5E0
    Push(c, c.ecx);  // 0043ED0C push ecx
    c.ecx = R32(c.esi);  // 0043ED0D mov ecx, [esi]
    c.eax = c.esp;  // 0043ED0F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0043ED11 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0043ED15 mov [eax], ecx
    W32(c.esp + 0x2Cu, c.edi);  // 0043ED17 mov [esp+0x2C], edi
    CallAt(c, 0x0042FD40, 0x0043ED20);  // 0043ED1B call 0x0042FD40
    c.eax = R32(0x921CBCu);  // 0043ED20 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x10u;  // 0043ED25 add esp, 0x10
    if (c.eax != 0) {  // 0043ED2A jz 0x0043ED31
        c.esi = c.eax + 0x4u;  // 0043ED2C lea esi, [eax+0x04]
        goto loc_0043ED33;  // 0043ED2F jmp 0x0043ED33
    }
    c.esi = 0u;  // 0043ED31 xor esi, esi
loc_0043ED33:
    Push(c, c.ecx);  // 0043ED33 push ecx
    c.ecx = c.esp;  // 0043ED34 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0043ED36 mov [esp+0x14], esp
    Push(c, 0x7F5E7Cu);  // 0043ED3A push 0x7F5E7C
    CallAt(c, 0x0011EB50, 0x0043ED44);  // 0043ED3F call 0x0011EB50
    c.edx = R32(c.esi);  // 0043ED44 mov edx, [esi]
    Push(c, c.ecx);  // 0043ED46 push ecx
    c.eax = c.esp;  // 0043ED47 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0043ED49 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0043ED4D mov [eax], edx
    CallAt(c, 0x00437A90, 0x0043ED54);  // 0043ED4F call 0x00437A90
    c.ecx = R32(c.esp + 0x1Cu);  // 0043ED54 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 0043ED58 add esp, 0x08
    c.edi = Pop(c);  // 0043ED5B pop edi
    c.esi = Pop(c);  // 0043ED5C pop esi
    W32(c.fs_base, c.ecx);  // 0043ED5D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0043ED64 pop ebx
    c.esp = c.esp + 0x14u;  // 0043ED65 add esp, 0x14
    return Ret(c);  // 0043ED68 ret
}

// BroLvl_prologue_Event1Jeep1Mount_RunOn_442200 (00442200): a piece of BroLvl_prologue_Event1Jeep1Mount (+0x270); the texts event3_sheman1_path1, event3_sherman1, event3_sherman1_targets, event3_sheman2_path2, event3_sherman2; calls ScriptString_Copy, ScriptString_FromText, BroLvl_prologue_SpawnVehicleDrone, ScriptString_Release, Scr_GetArgStrings, PtrVector_Assign_PROLOGUE_45C270, BroLvl_prologue_AddToKeyArray, Scr_Free; the script interface's 0x922B54, 0x922928, 0x92216C; an SEH frame
void BroLvl_prologue_Event1Jeep1Mount_RunOn_442200(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00442200 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00442206 push 0xFFFFFFFF
    Push(c, 0x33CB01u);  // 00442208 push 0x33CB01
    Push(c, c.eax);  // 0044220D push eax
    c.eax = R32(0x921CBCu);  // 0044220E mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 00442213 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 0044221A sub esp, 0x20
    Push(c, c.ebx);  // 0044221D push ebx
    c.ebx = 0u;  // 0044221E xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 00442222 push esi
    if (ua != ub) {  // 00442223 jz 0x0044222A
        c.esi = c.eax + 0x4u;  // 00442225 lea esi, [eax+0x04]
        goto loc_0044222C;  // 00442228 jmp 0x0044222C
    }
    c.esi = 0u;  // 0044222A xor esi, esi
loc_0044222C:
    c.edx = R32(0x922EA4u);  // 0044222C mov edx, [0x00922EA4]
    W8(c.esp + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00442232 mov byte ptr [esp+0x0C], bl
    c.eax = R32(c.esp + 0xCu);  // 00442236 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0044223A push eax
    W8(c.esp + 0x10u, uint8_t((c.ebx & 0xFF)));  // 0044223B mov byte ptr [esp+0x10], bl
    c.ecx = R32(c.esp + 0x10u);  // 0044223F mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 00442243 push ecx
    Push(c, c.edx);  // 00442244 push edx
    Push(c, c.ecx);  // 00442245 push ecx
    c.ecx = c.esp;  // 00442246 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00442248 mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 0044224C push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00442256);  // 00442251 call 0x0011D5E0
    Push(c, c.ecx);  // 00442256 push ecx
    c.eax = c.esp;  // 00442257 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00442259 mov [esp+0x2C], esp
    W32(c.eax, 0xFFFFFFFFu);  // 0044225D mov dword ptr [eax], 0xFFFFFFFF
    c.eax = R32(0x922EA4u);  // 00442263 mov eax, [0x00922EA4]
    Push(c, c.eax);  // 00442268 push eax
    Push(c, c.ecx);  // 00442269 push ecx
    c.ecx = c.esp;  // 0044226A mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0044226C mov [esp+0x34], esp
    Push(c, 0x7F77CCu);  // 00442270 push 0x7F77CC
    W32(c.esp + 0x50u, c.ebx);  // 00442275 mov [esp+0x50], ebx
    CallAt(c, 0x0011EB50, 0x0044227E);  // 00442279 call 0x0011EB50
    c.eax = 0x1668B852u;  // 0044227E mov eax, 0x1668B852
    Push(c, c.eax);  // 00442283 push eax
    Push(c, c.ecx);  // 00442284 push ecx
    c.ecx = R32(c.esi);  // 00442285 mov ecx, [esi]
    c.eax = c.esp;  // 00442287 mov eax, esp
    c.edx = c.esp + 0x2Cu;  // 00442289 lea edx, [esp+0x2C]
    W32(c.esp + 0x3Cu, c.esp);  // 0044228D mov [esp+0x3C], esp
    Push(c, c.edx);  // 00442291 push edx
    W32(c.eax, c.ecx);  // 00442292 mov [eax], ecx
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 00442294 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0044E120, 0x004422A1);  // 0044229C call 0x0044E120
    c.esp = c.esp + 0x28u;  // 004422A1 add esp, 0x28
    Push(c, 0x7F51E8u);  // 004422A4 push 0x7F51E8
    c.ecx = c.esp + 0x10u;  // 004422A9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004422B2);  // 004422AD call 0x0011EB50
    Push(c, c.ecx);  // 004422B2 push ecx
    c.eax = c.esp + 0x10u;  // 004422B3 lea eax, [esp+0x10]
    c.ecx = c.esp;  // 004422B7 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004422B9 mov [esp+0x1C], esp
    Push(c, c.eax);  // 004422BD push eax
    W32(c.esp + 0x38u, 0x1u);  // 004422BE mov dword ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D5E0, 0x004422CB);  // 004422C6 call 0x0011D5E0
    c.ecx = R32(c.esp + 0xCu);  // 004422CB mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004422CF push ecx
    CallAt(c, R32(0x922B54u), 0x004422D6);  // 004422D0 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004422D6 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 004422D9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 004422DD mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004422EA);  // 004422E5 call 0x0011D640
    W32(c.esp + 0x1Cu, c.ebx);  // 004422EA mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 004422EE mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 004422F2 mov [esp+0x24], ebx
    Push(c, 0x7F77B4u);  // 004422F6 push 0x7F77B4
    c.ecx = c.esp + 0x10u;  // 004422FB lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, 0x2u);  // 004422FF mov dword ptr [esp+0x34], 0x02
    CallAt(c, 0x0011EB50, 0x0044230C);  // 00442307 call 0x0011EB50
    Push(c, c.ebx);  // 0044230C push ebx
    c.edx = c.esp + 0x20u;  // 0044230D lea edx, [esp+0x20]
    Push(c, c.edx);  // 00442311 push edx
    c.eax = 0xD786B4Cu;  // 00442312 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00442317 push eax
    c.eax = c.esp + 0x18u;  // 00442318 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0044231C push eax
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 0044231D mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011F5D0, 0x00442327);  // 00442322 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00442327 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0044232A lea ecx, [esp+0x0C]
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 0044232E mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D640, 0x00442338);  // 00442333 call 0x0011D640
    c.esp = c.esp - 0xCu;  // 00442338 sub esp, 0x0C
    W32(c.esp + 0x24u, c.esp);  // 0044233B mov [esp+0x24], esp
    c.ecx = c.esp;  // 0044233F mov ecx, esp
    c.edx = c.esp + 0x28u;  // 00442341 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00442345 push edx
    W32(c.ecx, c.ebx);  // 00442346 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00442348 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0044234B mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00442353);  // 0044234E call 0x0045C270
    Push(c, c.ecx);  // 00442353 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 00442354 mov ecx, [esp+0x18]
    c.eax = c.esp;  // 00442358 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0044235A mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0044235E mov [eax], ecx
    CallAt(c, 0x0043FBD0, 0x00442365);  // 00442360 call 0x0043FBD0
    LoadSS(c, 0, R32(0x7F4D98u));  // 00442365 movss xmm0, dword ptr [0x007F4D98]
    c.esi = R32(c.esp + 0x18u);  // 0044236D mov esi, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00442371 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EEF8u));  // 00442377 movss xmm0, dword ptr [0x0083EEF8]
    Push(c, 0x14u);  // 0044237F push 0x14
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00442381 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922928u), 0x0044238D);  // 00442387 call [0x00922928]
    c.esp = c.esp + 0x14u;  // 0044238D add esp, 0x14
    if (c.eax != c.ebx) {  // 00442392 jz 0x004423B4
        c.edx = R32(c.esp + 0x10u);  // 00442394 mov edx, [esp+0x10]
        c.ecx = R32(c.esp + 0xCu);  // 00442398 mov ecx, [esp+0x0C]
        W32(c.eax, 0x7F4A64u);  // 0044239C mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x43D4F0u);  // 004423A2 mov dword ptr [eax+0x04], 0x43D4F0
        W32(c.eax + 0x8u, c.esi);  // 004423A9 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 004423AC mov [eax+0x0C], edx
        W32(c.eax + 0x10u, c.ecx);  // 004423AF mov [eax+0x10], ecx
        goto loc_004423B6;  // 004423B2 jmp 0x004423B6
    }
    c.eax = 0u;  // 004423B4 xor eax, eax
loc_004423B6:
    Push(c, c.ebx);  // 004423B6 push ebx
    Push(c, c.eax);  // 004423B7 push eax
    Push(c, c.esi);  // 004423B8 push esi
    Push(c, c.ebx);  // 004423B9 push ebx
    Push(c, c.ebx);  // 004423BA push ebx
    Push(c, c.ebx);  // 004423BB push ebx
    CallAt(c, R32(0x92216Cu), 0x004423C2);  // 004423BC call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 004423C2 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 004423C7 add esp, 0x18
    if (c.eax != c.ebx) {  // 004423CC jz 0x004423D3
        c.esi = c.eax + 0x4u;  // 004423CE lea esi, [eax+0x04]
        goto loc_004423D5;  // 004423D1 jmp 0x004423D5
    }
    c.esi = 0u;  // 004423D3 xor esi, esi
loc_004423D5:
    c.ecx = R32(0x922EA4u);  // 004423D5 mov ecx, [0x00922EA4]
    W8(c.esp + 0x10u, uint8_t((c.ebx & 0xFF)));  // 004423DB mov byte ptr [esp+0x10], bl
    c.edx = R32(c.esp + 0x10u);  // 004423DF mov edx, [esp+0x10]
    Push(c, c.edx);  // 004423E3 push edx
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));  // 004423E4 mov byte ptr [esp+0x14], bl
    c.eax = R32(c.esp + 0x14u);  // 004423E8 mov eax, [esp+0x14]
    Push(c, c.eax);  // 004423EC push eax
    Push(c, c.ecx);  // 004423ED push ecx
    Push(c, c.ecx);  // 004423EE push ecx
    c.ecx = c.esp;  // 004423EF mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004423F1 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 004423F5 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x004423FF);  // 004423FA call 0x0011D5E0
    Push(c, c.ecx);  // 004423FF push ecx
    c.eax = c.esp;  // 00442400 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00442402 mov [esp+0x24], esp
    W32(c.eax, 0xFFFFFFFFu);  // 00442406 mov dword ptr [eax], 0xFFFFFFFF
    c.edx = R32(0x922EA4u);  // 0044240C mov edx, [0x00922EA4]
    Push(c, c.edx);  // 00442412 push edx
    Push(c, c.ecx);  // 00442413 push ecx
    c.ecx = c.esp;  // 00442414 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00442416 mov [esp+0x2C], esp
    Push(c, 0x7F779Cu);  // 0044241A push 0x7F779C
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 0044241F mov byte ptr [esp+0x50], 0x04
    CallAt(c, 0x0011EB50, 0x00442429);  // 00442424 call 0x0011EB50
    c.eax = 0x1668B852u;  // 00442429 mov eax, 0x1668B852
    Push(c, c.eax);  // 0044242E push eax
    Push(c, c.ecx);  // 0044242F push ecx
    c.ecx = R32(c.esi);  // 00442430 mov ecx, [esi]
    c.eax = c.esp;  // 00442432 mov eax, esp
    c.edx = c.esp + 0x38u;  // 00442434 lea edx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.esp);  // 00442438 mov [esp+0x3C], esp
    Push(c, c.edx);  // 0044243C push edx
    W32(c.eax, c.ecx);  // 0044243D mov [eax], ecx
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 0044243F mov byte ptr [esp+0x58], 0x02
    CallAt(c, 0x0044E120, 0x00442449);  // 00442444 call 0x0044E120
    c.esp = c.esp + 0x28u;  // 00442449 add esp, 0x28
    Push(c, 0x7F778Cu);  // 0044244C push 0x7F778C
    c.ecx = c.esp + 0x14u;  // 00442451 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0044245A);  // 00442455 call 0x0011EB50
    Push(c, c.ecx);  // 0044245A push ecx
    c.eax = c.esp + 0x14u;  // 0044245B lea eax, [esp+0x14]
    c.ecx = c.esp;  // 0044245F mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00442461 mov [esp+0x1C], esp
    Push(c, c.eax);  // 00442465 push eax
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 00442466 mov byte ptr [esp+0x38], 0x05
    CallAt(c, 0x0011D5E0, 0x00442470);  // 0044246B call 0x0011D5E0
    c.ecx = R32(c.esp + 0x18u);  // 00442470 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 00442474 push ecx
    CallAt(c, R32(0x922B54u), 0x0044247B);  // 00442475 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0044247B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0044247E lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 00442482 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D640, 0x0044248C);  // 00442487 call 0x0011D640
    c.eax = R32(c.esp + 0x1Cu);  // 0044248C mov eax, [esp+0x1C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00442492 mov dword ptr [esp+0x30], 0xFFFFFFFF
    if (ua != ub) {  // 0044249A jz 0x004424A5
        Push(c, c.eax);  // 0044249C push eax
        CallAt(c, 0x002F5E10, 0x004424A2);  // 0044249D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004424A2 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 004424A5 mov ecx, [esp+0x28]
    c.esi = Pop(c);  // 004424A9 pop esi
    W32(c.fs_base, c.ecx);  // 004424AA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004424B1 pop ebx
    c.esp = c.esp + 0x2Cu;  // 004424B2 add esp, 0x2C
    return Ret(c);  // 004424B5 ret
}

// BroLvl_prologue_DistantFlakFx_Wait_448C40 (00448C40): a piece of BroLvl_prologue_DistantFlakFx (+0x3C0); the texts event6_axis_group1, PRO_E06LAA_ALL_Heretheyco, PRO_E06LAB_BLO_Lookouther, targetname, event6_allen_spot; calls BroLvl_prologue_FriendlyChainThink, ScriptString_FromText, Scr_StartThread_ent_str_PROLOGUE, ScriptString_Release, Scr_StartThread_ent_str_f_PROLOGUE, Scr_Wait, BroLvl_prologue_WaitTillLoop_41A270, Scr_WaitTill, BroLvl_prologue_Md1044Scene; the script interface's 0x922DF4, 0x9221CC, 0x922688, 0x922928, 0x92216C; an SEH frame
void BroLvl_prologue_DistantFlakFx_Wait_448C40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00448C40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00448C46 push 0xFFFFFFFF
    Push(c, 0x33D054u);  // 00448C48 push 0x33D054
    Push(c, c.eax);  // 00448C4D push eax
    c.eax = R32(0x921CBCu);  // 00448C4E mov eax, [0x00921CBC]
    W32(c.fs_base, c.esp);  // 00448C53 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00448C5A sub esp, 0x10
    ua = c.eax;
    Push(c, c.esi);  // 00448C5F push esi
    if (ua != 0) {  // 00448C60 jz 0x00448C67
        c.ecx = c.eax + 0x4u;  // 00448C62 lea ecx, [eax+0x04]
        goto loc_00448C69;  // 00448C65 jmp 0x00448C69
    }
    c.ecx = 0u;  // 00448C67 xor ecx, ecx
loc_00448C69:
    LoadSS(c, 0, R32(0x83EF10u));  // 00448C69 movss xmm0, dword ptr [0x0083EF10]
    Push(c, c.ecx);  // 00448C71 push ecx
    W32(c.esp + 0x10u, c.esp);  // 00448C72 mov [esp+0x10], esp
    c.eax = c.esp;  // 00448C76 mov eax, esp
    Push(c, c.ecx);  // 00448C78 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 00448C79 movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 00448C7D mov ecx, [ecx]
    c.eax = c.esp;  // 00448C7F mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00448C81 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00448C85 mov [eax], ecx
    CallAt(c, 0x0041BE80, 0x00448C8C);  // 00448C87 call 0x0041BE80
    c.eax = R32(0x921CBCu);  // 00448C8C mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00448C91 add esp, 0x08
    if (c.eax != 0) {  // 00448C96 jz 0x00448C9D
        c.esi = c.eax + 0x4u;  // 00448C98 lea esi, [eax+0x04]
        goto loc_00448C9F;  // 00448C9B jmp 0x00448C9F
    }
    c.esi = 0u;  // 00448C9D xor esi, esi
loc_00448C9F:
    Push(c, 0x7F6A80u);  // 00448C9F push 0x7F6A80
    c.ecx = c.esp + 0xCu;  // 00448CA4 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00448CAD);  // 00448CA8 call 0x0011EB50
    c.edx = R32(c.esi);  // 00448CAD mov edx, [esi]
    Push(c, c.eax);  // 00448CAF push eax
    Push(c, c.ecx);  // 00448CB0 push ecx
    c.eax = c.esp;  // 00448CB1 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00448CB3 mov [esp+0x0C], esp
    Push(c, 0x1592D0u);  // 00448CB7 push 0x1592D0
    Push(c, 0x0u);  // 00448CBC push 0x00
    Push(c, 0x0u);  // 00448CBE push 0x00
    Push(c, 0x0u);  // 00448CC0 push 0x00
    Push(c, 0x0u);  // 00448CC2 push 0x00
    W32(c.esp + 0x38u, 0x0u);  // 00448CC4 mov dword ptr [esp+0x38], 0x00
    W32(c.eax, c.edx);  // 00448CCC mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x00448CD3);  // 00448CCE call 0x0045A7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 00448CD3 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x1Cu;  // 00448CD6 add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 00448CD9 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 00448CDD mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00448CE6);  // 00448CE1 call 0x0011D640
    Push(c, 0x7F7E8Cu);  // 00448CE6 push 0x7F7E8C
    c.ecx = c.esp + 0x8u;  // 00448CEB lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00448CF4);  // 00448CEF call 0x0011EB50
    c.edx = R32(0x921CBCu);  // 00448CF4 mov edx, [0x00921CBC]
    LoadSS(c, 0, R32(0x83EB20u));  // 00448CFA movss xmm0, dword ptr [0x0083EB20]
    c.ecx = c.esp + 0x8u;  // 00448D02 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00448D06 push ecx
    Push(c, c.eax);  // 00448D07 push eax
    Push(c, c.ecx);  // 00448D08 push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 00448D09 mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 00448D0F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00448D11 mov [esp+0x1C], esp
    Push(c, 0x41FE40u);  // 00448D15 push 0x41FE40
    Push(c, 0x0u);  // 00448D1A push 0x00
    Push(c, 0x0u);  // 00448D1C push 0x00
    Push(c, 0x0u);  // 00448D1E push 0x00
    Push(c, 0x0u);  // 00448D20 push 0x00
    W32(c.esp + 0x3Cu, 0x1u);  // 00448D22 mov dword ptr [esp+0x3C], 0x01
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00448D2A movss [esp+0x28], xmm0
    W32(c.eax, c.ecx);  // 00448D30 mov [eax], ecx
    CallAt(c, 0x0045AC20, 0x00448D37);  // 00448D32 call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 00448D37 add esp, 0x20
    c.ecx = c.esp + 0x4u;  // 00448D3A lea ecx, [esp+0x04]
    W32(c.esp + 0x1Cu, c.esi);  // 00448D3E mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00448D47);  // 00448D42 call 0x0011D640
    Push(c, 0x7F7E70u);  // 00448D47 push 0x7F7E70
    c.ecx = c.esp + 0x8u;  // 00448D4C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00448D55);  // 00448D50 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00448D55 movss xmm0, dword ptr [0x0083EC9C]
    c.edx = c.esp + 0x8u;  // 00448D5D lea edx, [esp+0x08]
    Push(c, c.edx);  // 00448D61 push edx
    Push(c, c.eax);  // 00448D62 push eax
    Push(c, c.ecx);  // 00448D63 push ecx
    c.ecx = R32(0x921CBCu);  // 00448D64 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x848u);  // 00448D6A mov edx, [ecx+0x848]
    c.eax = c.esp;  // 00448D70 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00448D72 mov [esp+0x1C], esp
    Push(c, 0x41FE40u);  // 00448D76 push 0x41FE40
    Push(c, 0x0u);  // 00448D7B push 0x00
    Push(c, 0x0u);  // 00448D7D push 0x00
    Push(c, 0x0u);  // 00448D7F push 0x00
    Push(c, 0x0u);  // 00448D81 push 0x00
    W32(c.esp + 0x3Cu, 0x2u);  // 00448D83 mov dword ptr [esp+0x3C], 0x02
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00448D8B movss [esp+0x28], xmm0
    W32(c.eax, c.edx);  // 00448D91 mov [eax], edx
    CallAt(c, 0x0045AC20, 0x00448D98);  // 00448D93 call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 00448D98 add esp, 0x20
    c.ecx = c.esp + 0x4u;  // 00448D9B lea ecx, [esp+0x04]
    W32(c.esp + 0x1Cu, c.esi);  // 00448D9F mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00448DA8);  // 00448DA3 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00448DA8 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x85Cu);  // 00448DAD mov ecx, [eax+0x85C]
    Push(c, 0x40800000u);  // 00448DB3 push 0x40800000
    Push(c, c.ecx);  // 00448DB8 push ecx
    CallAt(c, R32(0x922DF4u), 0x00448DBF);  // 00448DB9 call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 00448DBF add esp, 0x08
    Push(c, 0x82DDA8u);  // 00448DC2 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 00448DC7 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00448DD0);  // 00448DCB call 0x0011EB50
    Push(c, 0x7F7E5Cu);  // 00448DD0 push 0x7F7E5C
    c.ecx = c.esp + 0x8u;  // 00448DD5 lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, 0x3u);  // 00448DD9 mov dword ptr [esp+0x20], 0x03
    CallAt(c, 0x0011EB50, 0x00448DE6);  // 00448DE1 call 0x0011EB50
    Push(c, 0x0u);  // 00448DE6 push 0x00
    Push(c, 0x0u);  // 00448DE8 push 0x00
    c.edx = c.esp + 0x10u;  // 00448DEA lea edx, [esp+0x10]
    Push(c, c.edx);  // 00448DEE push edx
    c.eax = c.esp + 0x10u;  // 00448DEF lea eax, [esp+0x10]
    Push(c, c.eax);  // 00448DF3 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x4u));  // 00448DF4 mov byte ptr [esp+0x2C], 0x04
    CallAt(c, R32(0x9221CCu), 0x00448DFF);  // 00448DF9 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00448DFF add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0xCu, c.eax);  // 00448E04 mov [esp+0x0C], eax
    if (ua == ub) {  // 00448E08 jnz 0x00448E12
        W32(c.esp + 0xCu, 0x0u);  // 00448E0A mov dword ptr [esp+0x0C], 0x00
    }
    c.ecx = c.esp + 0x4u;  // 00448E12 lea ecx, [esp+0x04]
    W8(c.esp + 0x1Cu, uint8_t(0x3u));  // 00448E16 mov byte ptr [esp+0x1C], 0x03
    CallAt(c, 0x0011D640, 0x00448E20);  // 00448E1B call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 00448E20 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 00448E24 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00448E2D);  // 00448E28 call 0x0011D640
    c.ecx = R32(0x921CBCu);  // 00448E2D mov ecx, [0x00921CBC]
    c.eax = R32(c.ecx + 0x85Cu);  // 00448E33 mov eax, [ecx+0x85C]
    c.edx = c.esp + 0xCu;  // 00448E39 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00448E3D push edx
    Push(c, c.eax);  // 00448E3E push eax
    CallAt(c, R32(0x922688u), 0x00448E45);  // 00448E3F call [0x00922688]
    Push(c, 0x41200000u);  // 00448E45 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x00448E4F);  // 00448E4A call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 00448E4F mov eax, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 00448E54 add esp, 0x0C
    if (c.eax != 0) {  // 00448E59 jz 0x00448E60
        c.ecx = c.eax + 0x4u;  // 00448E5B lea ecx, [eax+0x04]
        goto loc_00448E62;  // 00448E5E jmp 0x00448E62
    }
    c.ecx = 0u;  // 00448E60 xor ecx, ecx
loc_00448E62:
    Push(c, c.ecx);  // 00448E62 push ecx
    c.eax = c.esp;  // 00448E63 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00448E65 mov [esp+0x14], esp
    Push(c, c.ecx);  // 00448E69 push ecx
    W32(c.eax, 0x5u);  // 00448E6A mov dword ptr [eax], 0x05
    c.ecx = R32(c.ecx);  // 00448E70 mov ecx, [ecx]
    c.eax = c.esp;  // 00448E72 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00448E74 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00448E78 mov [eax], ecx
    CallAt(c, 0x0041A270, 0x00448E7F);  // 00448E7A call 0x0041A270
    c.eax = R32(0x921CBCu);  // 00448E7F mov eax, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 00448E84 add esp, 0x08
    if (c.eax != 0) {  // 00448E89 jz 0x00448E90
        c.eax = c.eax + 0x4u;  // 00448E8B add eax, 0x04
        goto loc_00448E92;  // 00448E8E jmp 0x00448E92
    }
    c.eax = 0u;  // 00448E90 xor eax, eax
loc_00448E92:
    c.esi = R32(c.eax);  // 00448E92 mov esi, [eax]
    Push(c, 0xCu);  // 00448E94 push 0x0C
    CallAt(c, R32(0x922928u), 0x00448E9C);  // 00448E96 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00448E9C add esp, 0x04
    if (c.eax != 0) {  // 00448EA1 jz 0x00448EB5
        W32(c.eax, 0x7F5BA0u);  // 00448EA3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4482A0u);  // 00448EA9 mov dword ptr [eax+0x04], 0x4482A0
        W32(c.eax + 0x8u, c.esi);  // 00448EB0 mov [eax+0x08], esi
        goto loc_00448EB7;  // 00448EB3 jmp 0x00448EB7
    }
    c.eax = 0u;  // 00448EB5 xor eax, eax
loc_00448EB7:
    Push(c, 0x0u);  // 00448EB7 push 0x00
    Push(c, c.eax);  // 00448EB9 push eax
    Push(c, c.esi);  // 00448EBA push esi
    Push(c, 0x0u);  // 00448EBB push 0x00
    Push(c, 0x0u);  // 00448EBD push 0x00
    Push(c, 0x0u);  // 00448EBF push 0x00
    CallAt(c, R32(0x92216Cu), 0x00448EC7);  // 00448EC1 call [0x0092216C]
    c.eax = R32(0x921CBCu);  // 00448EC7 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x18u;  // 00448ECC add esp, 0x18
    if (c.eax != 0) {  // 00448ED1 jz 0x00448ED8
        c.ecx = c.eax + 0x4u;  // 00448ED3 lea ecx, [eax+0x04]
        goto loc_00448EDA;  // 00448ED6 jmp 0x00448EDA
    }
    c.ecx = 0u;  // 00448ED8 xor ecx, ecx
loc_00448EDA:
    c.edx = R32(c.ecx);  // 00448EDA mov edx, [ecx]
    c.eax = 0x71189E6u;  // 00448EDC mov eax, 0x71189E6
    Push(c, c.eax);  // 00448EE1 push eax
    Push(c, c.ecx);  // 00448EE2 push ecx
    c.eax = c.esp;  // 00448EE3 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00448EE5 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00448EE9 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00448EF0);  // 00448EEB call 0x0011E570
    Push(c, 0x40A00000u);  // 00448EF0 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00448EFA);  // 00448EF5 call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 00448EFA mov eax, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 00448EFF add esp, 0x0C
    if (c.eax != 0) {  // 00448F04 jz 0x00448F0B
        c.eax = c.eax + 0x4u;  // 00448F06 add eax, 0x04
        goto loc_00448F0D;  // 00448F09 jmp 0x00448F0D
    }
    c.eax = 0u;  // 00448F0B xor eax, eax
loc_00448F0D:
    c.eax = R32(c.eax);  // 00448F0D mov eax, [eax]
    Push(c, c.ecx);  // 00448F0F push ecx
    c.ecx = c.esp;  // 00448F10 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00448F12 mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 00448F16 mov [ecx], eax
    CallAt(c, 0x0043F490, 0x00448F1D);  // 00448F18 call 0x0043F490
    c.ecx = R32(c.esp + 0x18u);  // 00448F1D mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 00448F21 add esp, 0x04
    W32(c.fs_base, c.ecx);  // 00448F24 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00448F2B pop esi
    c.esp = c.esp + 0x1Cu;  // 00448F2C add esp, 0x1C
    return Ret(c);  // 00448F2F ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00421180) { decomp::BroLvl_prologue_RunOnLoop_421180(ctx); }
DECOMP_FUNC(0042605A) { decomp::BroLvl_prologue_FlakVierlingFire_WaitLoop_42605A(ctx); }
DECOMP_FUNC(00426BD0) { decomp::BroLvl_prologue_WaitLoop_426BD0(ctx); }
DECOMP_FUNC(00429940) { decomp::BroLvl_prologue_MapGuys_RunOn_429940(ctx); }
DECOMP_FUNC(0042BEF0) { decomp::BroLvl_prologue_CeilingDust_WaitTillLoop_42BEF0(ctx); }
DECOMP_FUNC(0042DA60) { decomp::BroLvl_prologue_Man1bAnim_WaitTill_42DA60(ctx); }
DECOMP_FUNC(0042F940) { decomp::BroLvl_prologue_WaitFramesLoop_42F940(ctx); }
DECOMP_FUNC(00431840) { decomp::BroLvl_prologue_WaitLoop_431840(ctx); }
DECOMP_FUNC(00438140) { decomp::BroLvl_prologue_FlickitRagdollTest_WaitLoop_438140(ctx); }
DECOMP_FUNC(0043EAA0) { decomp::BroLvl_prologue_JeepPassengerDrones_RunOn_43EAA0(ctx); }
DECOMP_FUNC(00442200) { decomp::BroLvl_prologue_Event1Jeep1Mount_RunOn_442200(ctx); }
DECOMP_FUNC(00448C40) { decomp::BroLvl_prologue_DistantFlakFx_Wait_448C40(ctx); }
