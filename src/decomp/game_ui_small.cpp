// Small game script builtins (entities, actors, hud elements) and UI text and hud component functions (a1).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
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
// repe cmpsb: bytes compared while equal and ecx is not 0; z is 0 when the last pair was equal (kept when ecx was 0)
inline void RepeCmpsb(X86Context& c, uint32_t& z) {
    const int32_t d = c.df ? -1 : 1;
    while (c.ecx) {
        const uint8_t x = R8(c.esi), y = R8(c.edi);
        c.esi += d;
        c.edi += d;
        c.ecx--;
        z = x == y ? 0u : 1u;
        if (z) break;
    }
}
// ucomiss a, b then lahf: ah from the compare's flags (zf 0x40, pf 4, cf 1; bit 1 is always set, sf and af clear)
inline void UcomissLahf(X86Context& c, float a, float b) {
    const bool un = a != a || b != b;
    SetHigh8(c.eax, ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u));
}

// GScr_EntityPlayAnimNotify: an entity handle (index low 12 bits below 0x540, serial above, table 0x97a968) with a script argument: its anim slot (0x252bd0), the actor's state set first (0x201af0, 0x202770) when it has an actor (+0x240), the anim (or the default one from 0x24b860 when none was named), whether the notify (third argument) is 0x984af8 (0x11d820), all passed to 0x26d680
void GScr_EntityPlayAnimNotify(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00307460 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 00307461 mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 00307465 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00307467 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00307541;  // 00307471 jnl 0x00307541
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00307477 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0030747E shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00307541;  // 00307483 jnz 0x00307541
    Push(c, c.ebx);  // 00307489 push ebx
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 0030748A mov ebx, [eax*8+0x97A968]
    Push(c, c.edi);  // 00307491 push edi
    c.edi = 0u;  // 00307492 xor edi, edi
    if (c.ebx == c.edi) goto loc_0030753F;  // 00307496 jz 0x0030753F
    if (R32(c.esp + 0x20u) == c.edi) goto loc_0030753F;  // 003074A0 jz 0x0030753F
    c.eax = R32(c.esp + 0x24u);  // 003074A6 mov eax, [esp+0x24]
    c.eax = R32(c.eax);  // 003074AA mov eax, [eax]
    ua = c.eax; ub = c.edi;
    Push(c, c.ebp);  // 003074AE push ebp
    W16(c.esp + 0x16u, uint16_t((c.edi & 0xFFFF)));  // 003074AF mov word ptr [esp+0x16], di
    W16(c.esp + 0x14u, uint16_t((c.edi & 0xFFFF)));  // 003074B4 mov word ptr [esp+0x14], di
    if (ua == ub) goto loc_003074CD;  // 003074B9 jz 0x003074CD
    c.eax = uint32_t(R16(c.eax + 0x2u));  // 003074BB movzx eax, word ptr [eax+0x02]
    if (c.eax <= c.edi) goto loc_003074CD;  // 003074C1 jbe 0x003074CD
    c.ebp = R32(c.esp + 0x2Cu);  // 003074C3 mov ebp, [esp+0x2C]
    W32(c.esp + 0x14u, c.ebp);  // 003074C7 mov [esp+0x14], ebp
    goto loc_003074D1;  // 003074CB jmp 0x003074D1
loc_003074CD:
    c.ebp = R32(c.esp + 0x14u);  // 003074CD mov ebp, [esp+0x14]
loc_003074D1:
    Push(c, c.esi);  // 003074D1 push esi
    c.esi = R32(c.ebx + 0x240u);  // 003074D2 mov esi, [ebx+0x240]
    c.eax = c.ebx;  // 003074D8 mov eax, ebx
    CallAt(c, 0x00252BD0, 0x003074DF);  // 003074DA call 0x00252BD0
    ua = c.esi; ub = c.edi;
    W32(c.esp + 0x10u, c.eax);  // 003074E1 mov [esp+0x10], eax
    if (ua != ub) {  // 003074E5 jz 0x003074F6
        CallAt(c, 0x00201AF0, 0x003074EC);  // 003074E7 call 0x00201AF0
        c.edi = 0xAu;  // 003074EC mov edi, 0x0A
        CallAt(c, 0x00202770, 0x003074F6);  // 003074F1 call 0x00202770
    }
    ua = uint32_t(R16(c.esp + 0x1Au)); ub = 0x0u;
    c.esi = Pop(c);  // 003074FC pop esi
    if (ua == ub) {  // 003074FD jnz 0x0030750A
        c.eax = R32(c.esp + 0xCu);  // 003074FF mov eax, [esp+0x0C]
        CallAt(c, 0x0024B860, 0x00307508);  // 00307503 call 0x0024B860
        c.ebp = c.eax;  // 00307508 mov ebp, eax
    }
    c.ecx = R32(c.esp + 0x28u);  // 0030750A mov ecx, [esp+0x28]
    Push(c, 0x984AF8u);  // 0030750E push 0x984AF8
    Push(c, c.ecx);  // 00307513 push ecx
    CallAt(c, 0x0011D820, 0x00307519);  // 00307514 call 0x0011D820
    c.edx = R32(c.esp + 0x20u);  // 00307519 mov edx, [esp+0x20]
    c.ecx = R32(c.esp + 0x28u);  // 0030751D mov ecx, [esp+0x28]
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 00307521 neg al
    c.eax = ((c.eax & 0xFFu) != 0u) ? 0xFFFFFFFFu : 0u;  // 00307523 sbb eax, eax (the carry of 00307521 neg al)
    c.eax = 0u - c.eax;  // 00307525 neg eax
    Push(c, c.eax);  // 00307527 push eax
    c.eax = R32(c.esp + 0x30u);  // 00307528 mov eax, [esp+0x30]
    Push(c, c.edx);  // 0030752C push edx
    c.edx = R32(c.esp + 0x2Cu);  // 0030752D mov edx, [esp+0x2C]
    Push(c, c.ebp);  // 00307531 push ebp
    Push(c, c.eax);  // 00307532 push eax
    Push(c, c.ecx);  // 00307533 push ecx
    Push(c, c.edx);  // 00307534 push edx
    Push(c, c.ebx);  // 00307535 push ebx
    CallAt(c, 0x0026D680, 0x0030753B);  // 00307536 call 0x0026D680
    c.esp = c.esp + 0x24u;  // 0030753B add esp, 0x24
    c.ebp = Pop(c);  // 0030753E pop ebp
loc_0030753F:
    c.edi = Pop(c);  // 0030753F pop edi
    c.ebx = Pop(c);  // 00307540 pop ebx
loc_00307541:
    c.ecx = Pop(c);  // 00307541 pop ecx
    return Ret(c);  // 00307542 ret
}

// GScr_SetWeaponClipAmmo: an entity handle's client's ammo for a weapon: the weapon name (the string the second argument points to, from its 7th character) matched against the seven names at 0x8d23a8 (0x1f1443) or an error (0x2a93d0) when none is; the client's clip slot (+0x3f8) for it, and when that weapon has a clip (+0x5a0), the count given (0 when negative, at most the clip's size at 0x935338) stored at +0x280
void GScr_SetWeaponClipAmmo(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F72D0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F72D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F72D6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F73B7;  // 002F72E0 jnl 0x002F73B7
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F72E6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F72ED shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F73B7;  // 002F72F2 jnz 0x002F73B7
    Push(c, c.ebx);  // 002F72F8 push ebx
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 002F72F9 mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_002F73B6;  // 002F7302 jz 0x002F73B6
    c.eax = R32(c.ebx + 0x23Cu);  // 002F7308 mov eax, [ebx+0x23C]
    if (c.eax == 0) goto loc_002F73B6;  // 002F7310 jz 0x002F73B6
    Push(c, c.ebp);  // 002F7316 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 002F7317 mov ebp, [esp+0x10]
    c.eax = R32(c.ebp);  // 002F731B mov eax, [ebp]
    ua = c.eax;
    Push(c, c.esi);  // 002F7320 push esi
    Push(c, c.edi);  // 002F7321 push edi
    if (ua != 0) {  // 002F7322 jz 0x002F7329
        c.edi = c.eax + 0x6u;  // 002F7324 lea edi, [eax+0x06]
        goto loc_002F732B;  // 002F7327 jmp 0x002F732B
    }
    c.edi = 0u;  // 002F7329 xor edi, edi
loc_002F732B:
    c.esi = 0u;  // 002F732B xor esi, esi
    c.ecx = c.ecx;  // 002F732D lea ecx, [ecx]
loc_002F7330:
    c.eax = R32(c.esi * 4 + 0x8D23A8u);  // 002F7330 mov eax, [esi*4+0x8D23A8]
    Push(c, c.eax);  // 002F7337 push eax
    Push(c, c.edi);  // 002F7338 push edi
    CallAt(c, 0x001F1443, 0x002F733E);  // 002F7339 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F733E add esp, 0x08
    if (c.eax != 0) {  // 002F7343 jz 0x002F734F
        c.esi = c.esi + 1u;  // 002F7345 inc esi
        if (int32_t(c.esi) < int32_t(0x7u)) goto loc_002F7330;  // 002F7349 jl 0x002F7330
        c.edi = 0u;  // 002F734B xor edi, edi
        goto loc_002F7355;  // 002F734D jmp 0x002F7355
    }
    ua = c.esi;
    c.edi = c.esi;  // 002F7351 mov edi, esi
    if (ua != 0) goto loc_002F7371;  // 002F7353 jnz 0x002F7371
loc_002F7355:
    c.eax = R32(c.ebp);  // 002F7355 mov eax, [ebp]
    if (c.eax != 0) {  // 002F735A jz 0x002F7361
        c.eax = c.eax + 0x6u;  // 002F735C add eax, 0x06
        goto loc_002F7363;  // 002F735F jmp 0x002F7363
    }
    c.eax = 0u;  // 002F7361 xor eax, eax
loc_002F7363:
    Push(c, c.eax);  // 002F7363 push eax
    Push(c, 0x831CB0u);  // 002F7364 push 0x831CB0
    CallAt(c, 0x002A93D0, 0x002F736E);  // 002F7369 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002F736E add esp, 0x08
loc_002F7371:
    c.esi = R32(c.ebx + 0x23Cu);  // 002F7371 mov esi, [ebx+0x23C]
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi + c.edi * 1 + 0x3F8u)))));  // 002F7377 movsx eax, byte ptr [esi+edi*1+0x3F8]
    if (c.eax == 0) goto loc_002F73B3;  // 002F7381 jz 0x002F73B3
    c.ecx = R32(0x95F4D8u);  // 002F7383 mov ecx, [0x0095F4D8]
    c.edx = R32(c.ecx + c.eax * 4);  // 002F7389 mov edx, [ecx+eax*4]
    c.ecx = R32(c.edx + 0x5A0u);  // 002F738C mov ecx, [edx+0x5A0]
    if (c.ecx == 0) goto loc_002F73B3;  // 002F7394 jz 0x002F73B3
    c.eax = R32(c.esp + 0x1Cu);  // 002F7396 mov eax, [esp+0x1C]
    if (int32_t(c.eax) < 0) {  // 002F739C jnl 0x002F73A0
        c.eax = 0u;  // 002F739E xor eax, eax
    }
    c.edx = R32(c.ecx * 4 + 0x935338u);  // 002F73A0 mov edx, [ecx*4+0x935338]
    if (int32_t(c.eax) > int32_t(c.edx)) c.eax = c.edx;  // 002F73A7 cmp eax, edx / 002F73A9 cmovnle eax, edx
    W32(c.esi + c.ecx * 4 + 0x280u, c.eax);  // 002F73AC mov [esi+ecx*4+0x280], eax
loc_002F73B3:
    c.edi = Pop(c);  // 002F73B3 pop edi
    c.esi = Pop(c);  // 002F73B4 pop esi
    c.ebp = Pop(c);  // 002F73B5 pop ebp
loc_002F73B6:
    c.ebx = Pop(c);  // 002F73B6 pop ebx
loc_002F73B7:
    return Ret(c);  // 002F73B7 ret
}

// GScr_IsTargetVisibleToTeam: whether an entity handle's actor (+0x240) sees the target team in the second argument: 0x97a7e8, 0x97a674 or 0x97a764 (bits 4, 2, 1 of the sight flags, refused when the actor's +0x46 already has them; any other name an error 0x2a93d0), the visible set from 0x1fe710 when it has a target (+0x740), else from 0x2a9f90 when its node (0x14480, 0x2b9f90) is within the two distances at 0x83100c and 0x83eb6c; true when the actor's +0x244 mask (or the set itself) meets the wanted bits
void GScr_IsTargetVisibleToTeam(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FCF80 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FCF84 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FCF86 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 002FCF90 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002FD00B;  // 002FCF91 jnl 0x002FD00B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FCF93 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FCF9A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FD00B;  // 002FCF9F jnz 0x002FD00B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FCFA1 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FD00B;  // 002FCFAA jz 0x002FD00B
    c.esi = R32(c.eax + 0x240u);  // 002FCFAC mov esi, [eax+0x240]
    if (c.esi == 0) goto loc_002FD00B;  // 002FCFB4 jz 0x002FD00B
    c.eax = R32(c.esp + 0xCu);  // 002FCFB6 mov eax, [esp+0x0C]
    ua = c.eax; ub = R32(0x97A7E8u);
    W32(c.esp + 0x8u, 0x0u);  // 002FCFC0 mov dword ptr [esp+0x08], 0x00
    if (ua == ub) {  // 002FCFC8 jnz 0x002FCFDD
        c.eax = R32(c.esi + 0x4u);  // 002FCFCA mov eax, [esi+0x04]
        if ((uint32_t(R8(c.eax + 0x46u)) & 0x4u) != 0) goto loc_002FD00B;  // 002FCFD1 jnz 0x002FD00B
        W32(c.esp + 0x8u, 0x1u);  // 002FCFD3 mov dword ptr [esp+0x08], 0x01
        goto loc_002FD026;  // 002FCFDB jmp 0x002FD026
    }
    if (c.eax == R32(0x97A674u)) {  // 002FCFE3 jnz 0x002FCFFA
        c.ecx = R32(c.esi + 0x4u);  // 002FCFE5 mov ecx, [esi+0x04]
        SetLow8(c.edx, uint32_t(R8(c.ecx + 0x46u)));  // 002FCFE8 mov dl, byte ptr [ecx+0x46]
        c.eax = 0x2u;  // 002FCFEB mov eax, 0x02
        if (((c.eax & 0xFF) & (c.edx & 0xFF)) != 0) goto loc_002FD00B;  // 002FCFF2 jnz 0x002FD00B
        W32(c.esp + 0x8u, c.eax);  // 002FCFF4 mov [esp+0x08], eax
        goto loc_002FD026;  // 002FCFF8 jmp 0x002FD026
    }
    if (c.eax != R32(0x97A764u)) goto loc_002FD019;  // 002FD000 jnz 0x002FD019
    c.edx = R32(c.esi + 0x4u);  // 002FD002 mov edx, [esi+0x04]
    if ((uint32_t(R8(c.edx + 0x46u)) & 0x1u) == 0) goto loc_002FD00F;  // 002FD009 jz 0x002FD00F
loc_002FD00B:
    SetLow8(c.eax, 0u);  // 002FD00B xor al, al
    c.esi = Pop(c);  // 002FD00D pop esi
    return Ret(c);  // 002FD00E ret
loc_002FD00F:
    W32(c.esp + 0x8u, 0x4u);  // 002FD00F mov dword ptr [esp+0x08], 0x04
    goto loc_002FD026;  // 002FD017 jmp 0x002FD026
loc_002FD019:
    Push(c, 0x831DA8u);  // 002FD019 push 0x831DA8
    CallAt(c, 0x002A93D0, 0x002FD023);  // 002FD01E call 0x002A93D0
    c.esp = c.esp + 0x4u;  // 002FD023 add esp, 0x04
loc_002FD026:
    ua = uint32_t(R16(c.esi + 0x740u)); ub = 0x0u;
    Push(c, c.ebp);  // 002FD02E push ebp
    c.ebp = 0x7u;  // 002FD02F mov ebp, 0x07
    if (int16_t(ua) > int16_t(ub)) {  // 002FD034 jle 0x002FD048
        c.edx = c.esi + 0x3C0u;  // 002FD036 lea edx, [esi+0x3C0]
        CallAt(c, 0x001FE710, 0x002FD041);  // 002FD03C call 0x001FE710
        c.ebp = c.eax;  // 002FD041 mov ebp, eax
        goto loc_002FD0D8;  // 002FD043 jmp 0x002FD0D8
    }
    Push(c, c.edi);  // 002FD048 push edi
    c.edi = R32(c.esi + 0x4u);  // 002FD049 mov edi, [esi+0x04]
    c.edi = c.edi + 0x48u;  // 002FD04C add edi, 0x48
    c.eax = c.edi;  // 002FD04F mov eax, edi
    CallAt(c, 0x00014480, 0x002FD056);  // 002FD051 call 0x00014480
    if ((c.eax & 0xFF) == 0) goto loc_002FD0D7;  // 002FD058 jz 0x002FD0D7
    Push(c, c.ebx);  // 002FD05A push ebx
    c.ebx = R32(c.esi);  // 002FD05B mov ebx, [esi]
    c.eax = c.edi;  // 002FD05D mov eax, edi
    CallAt(c, 0x002B9F90, 0x002FD064);  // 002FD05F call 0x002B9F90
    LoadSS(c, 0, R32(c.eax + 0x44u));  // 002FD064 movss xmm0, dword ptr [eax+0x44]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x140u);  // 002FD069 subss xmm0, [ebx+0x140]
    c.eax = c.edi;  // 002FD071 mov eax, edi
    CallAt(c, 0x002B9F90, 0x002FD078);  // 002FD073 call 0x002B9F90
    LoadSS(c, 1, R32(c.eax + 0x48u));  // 002FD078 movss xmm1, dword ptr [eax+0x48]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebx + 0x144u);  // 002FD07D subss xmm1, [ebx+0x144]
    c.eax = c.edi;  // 002FD085 mov eax, edi
    CallAt(c, 0x002B9F90, 0x002FD08C);  // 002FD087 call 0x002B9F90
    LoadSS(c, 2, R32(c.eax + 0x4Cu));  // 002FD08C movss xmm2, dword ptr [eax+0x4C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ebx + 0x148u);  // 002FD091 subss xmm2, [ebx+0x148]
    c.xmm[3] = c.xmm[1];  // 002FD099 movaps xmm3, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];  // 002FD09C mulss xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 002FD0A0 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002FD0A3 mulss xmm1, xmm0
    LoadSS(c, 0, R32(0x83100Cu));  // 002FD0A7 movss xmm0, dword ptr [0x0083100C]
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 002FD0AF addss xmm3, xmm1
    fa = c.xmm[0].f[0]; fb = c.xmm[3].f[0];
    c.ebx = Pop(c);  // 002FD0B6 pop ebx
    if (!(fa > fb)) goto loc_002FD0D7;  // 002FD0B7 jbe 0x002FD0D7
    LoadSS(c, 1, R32(0x83EB6Cu));  // 002FD0B9 movss xmm1, dword ptr [0x0083EB6C]
    c.xmm[0] = c.xmm[2];  // 002FD0C1 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 002FD0C4 mulss xmm0, xmm2
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002FD0D7;  // 002FD0CB jbe 0x002FD0D7
    c.ecx = R32(c.esi + 0x4u);  // 002FD0CD mov ecx, [esi+0x04]
    CallAt(c, 0x002A9F90, 0x002FD0D5);  // 002FD0D0 call 0x002A9F90
    c.ebp = c.eax;  // 002FD0D5 mov ebp, eax
loc_002FD0D7:
    c.edi = Pop(c);  // 002FD0D7 pop edi
loc_002FD0D8:
    c.esi = R32(c.esi + 0x244u);  // 002FD0D8 mov esi, [esi+0x244]
    c.ecx = R32(c.esp + 0xCu);  // 002FD0DE mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 002FD0E2 mov eax, esi
    c.eax = c.eax & c.ebp;  // 002FD0E4 and eax, ebp
    if (c.eax == 0) c.eax = c.esi;  // 002FD0E6 cmovz eax, esi (zf of the and)
    c.ebp = Pop(c);  // 002FD0E9 pop ebp
    SetLow8(c.eax, ((c.ecx & c.eax) != 0) ? 1u : 0u);  // 002FD0EC setnz al
    c.esi = Pop(c);  // 002FD0EF pop esi
    return Ret(c);  // 002FD0F0 ret
}

// GScr_GetEntArrayByTeamMask: the script array (first argument) filled with the entities of class 0xc (the list at 0x97d370, count 0x97d36c) whose team bit (+0x3b4) is in the mask the name in the second argument gives (0x2f5250, string 0x832578 kept with 0x11eb50 and released with 0x11d640), at most 0x200, through 0x15a90, 0x15a10 and 0x15b50
void GScr_GetEntArrayByTeamMask(X86Context& c) {
    Push(c, c.ebp);  // 002FF680 push ebp
    c.ebp = c.esp;  // 002FF681 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 002FF683 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x814u;  // 002FF686 sub esp, 0x814
    Push(c, c.ebx);  // 002FF68C push ebx
    Push(c, c.esi);  // 002FF68D push esi
    Push(c, c.edi);  // 002FF68E push edi
    Push(c, 0x832578u);  // 002FF68F push 0x832578
    c.ecx = c.esp + 0x18u;  // 002FF694 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x002FF69D);  // 002FF698 call 0x0011EB50
    c.esi = R32(c.ebp + 0xCu);  // 002FF69D mov esi, [ebp+0x0C]
    CallAt(c, 0x002F5250, 0x002FF6A5);  // 002FF6A0 call 0x002F5250
    c.ecx = c.esp + 0x14u;  // 002FF6A5 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 002FF6A9 mov [esp+0x10], eax
    CallAt(c, 0x0011D640, 0x002FF6B2);  // 002FF6AD call 0x0011D640
    c.eax = 0u;  // 002FF6B2 xor eax, eax
    W32(c.esp + 0x18u, 0x0u);  // 002FF6B4 mov dword ptr [esp+0x18], 0x00
    c.ecx = 0x200u;  // 002FF6BC mov ecx, 0x200
    c.edi = c.esp + 0x1Cu;  // 002FF6C1 lea edi, [esp+0x1C]
    x86_rep_stos(c, kernel::g_base, 4);  // 002FF6C5 rep stosd
    c.edi = R32(0x97D36Cu);  // 002FF6C7 mov edi, [0x0097D36C]
    c.ebx = R32(c.esp + 0x18u);  // 002FF6CD mov ebx, [esp+0x18]
    c.edx = 0x97D370u;  // 002FF6D1 mov edx, 0x97D370
    c.edi = c.edi * 4 + 0x97D370u;  // 002FF6D6 lea edi, [edi*4+0x97D370]
    if (c.edi == c.edx) goto loc_002FF723;  // 002FF6DF jz 0x002FF723
loc_002FF6E1:
    c.eax = R32(c.edx);  // 002FF6E1 mov eax, [edx]
    if (c.eax == 0) goto loc_002FF71C;  // 002FF6E5 jz 0x002FF71C
    if (uint32_t(R8(c.eax)) != 0xCu) goto loc_002FF71C;  // 002FF6EA jnz 0x002FF71C
    c.ecx = R32(c.eax + 0x3B4u);  // 002FF6EC mov ecx, [eax+0x3B4]
    c.esi = 0x1u;  // 002FF6F2 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 002FF6F7 shl esi, cl
    c.ecx = R32(c.esp + 0x10u);  // 002FF6F9 mov ecx, [esp+0x10]
    if ((c.ecx & c.esi) == 0) goto loc_002FF71C;  // 002FF6FF jz 0x002FF71C
    if (int32_t(c.ebx) >= int32_t(0x200u)) goto loc_002FF71C;  // 002FF707 jnl 0x002FF71C
    c.eax = R32(c.eax + 0x224u);  // 002FF709 mov eax, [eax+0x224]
    W32(c.esp + c.ebx * 4 + 0x1Cu, c.eax);  // 002FF70F mov [esp+ebx*4+0x1C], eax
    c.ebx = R32(c.esp + 0x18u);  // 002FF713 mov ebx, [esp+0x18]
    c.ebx = c.ebx + 1u;  // 002FF717 inc ebx
    W32(c.esp + 0x18u, c.ebx);  // 002FF718 mov [esp+0x18], ebx
loc_002FF71C:
    c.edx = c.edx + 0x4u;  // 002FF71C add edx, 0x04
    if (c.edx != c.edi) goto loc_002FF6E1;  // 002FF721 jnz 0x002FF6E1
loc_002FF723:
    c.edi = R32(c.ebp + 0x8u);  // 002FF723 mov edi, [ebp+0x08]
    Push(c, 0x0u);  // 002FF726 push 0x00
    Push(c, 0x0u);  // 002FF728 push 0x00
    c.ecx = c.edi;  // 002FF72A mov ecx, edi
    CallAt(c, 0x00015A90, 0x002FF731);  // 002FF72C call 0x00015A90
    Push(c, c.ebx);  // 002FF731 push ebx
    c.ecx = c.edi;  // 002FF732 mov ecx, edi
    CallAt(c, 0x00015A10, 0x002FF739);  // 002FF734 call 0x00015A10
    c.esi = c.esp + 0x1Cu;  // 002FF739 lea esi, [esp+0x1C]
    c.ebx = c.esp + c.ebx * 4 + 0x1Cu;  // 002FF73D lea ebx, [esp+ebx*4+0x1C]
    c.ecx = c.esi;  // 002FF741 mov ecx, esi
    if (c.ecx == c.ebx) goto loc_002FF756;  // 002FF745 jz 0x002FF756
loc_002FF747:
    Push(c, c.esi);  // 002FF747 push esi
    c.ecx = c.edi;  // 002FF748 mov ecx, edi
    CallAt(c, 0x00015B50, 0x002FF74F);  // 002FF74A call 0x00015B50
    c.esi = c.esi + 0x4u;  // 002FF74F add esi, 0x04
    if (c.esi != c.ebx) goto loc_002FF747;  // 002FF754 jnz 0x002FF747
loc_002FF756:
    c.edi = Pop(c);  // 002FF756 pop edi
    c.esi = Pop(c);  // 002FF757 pop esi
    c.ebx = Pop(c);  // 002FF758 pop ebx
    c.esp = c.ebp;  // 002FF759 mov esp, ebp
    c.ebp = Pop(c);  // 002FF75B pop ebp
    return Ret(c);  // 002FF75C ret
}

// GScr_SetObjectiveState: the player's (0x24d700 of 0x97a75c) objective state: unless its +0x2a4 bit 1 is set, 0x2518a0 and the flags 0x985eb8 = 0, 0x985ebc = 1, then the string at 0x985ec0 set (0x11dd20) to the name given when it is not "objective_" (0x8324b8, 10 bytes) and 0x29d5f0 knows it, to 0x832484 when it does not, or to 0x8324a4
void GScr_SetObjectiveState(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x97A75Cu);  // 00300630 mov eax, [0x0097A75C]
    Push(c, c.esi);  // 00300635 push esi
    Push(c, c.edi);  // 00300636 push edi
    Push(c, c.eax);  // 00300637 push eax
    c.edi = 0x260u;  // 00300638 mov edi, 0x260
    c.esi = 0x97A8C0u;  // 0030063D mov esi, 0x97A8C0
    CallAt(c, 0x0024D700, 0x00300647);  // 00300642 call 0x0024D700
    if (c.eax == 0) goto loc_003006C1;  // 00300649 jz 0x003006C1
    if ((uint32_t(R8(c.eax + 0x2A4u)) & 0x1u) != 0) goto loc_003006C1;  // 00300652 jnz 0x003006C1
    CallAt(c, 0x002518A0, 0x00300659);  // 00300654 call 0x002518A0
    c.ecx = R32(c.esp + 0xCu);  // 00300659 mov ecx, [esp+0x0C]
    W32(0x985EB8u, 0x0u);  // 0030065D mov dword ptr [0x00985EB8], 0x00
    W32(0x985EBCu, 0x1u);  // 00300667 mov dword ptr [0x00985EBC], 0x01
    c.eax = R32(c.ecx);  // 00300671 mov eax, [ecx]
    if (c.eax == 0) goto loc_003006B2;  // 00300675 jz 0x003006B2
    c.eax = c.eax + 0x6u;  // 00300677 add eax, 0x06
    c.edi = 0x8324B8u;  // 0030067A mov edi, 0x8324B8
    c.esi = c.eax;  // 0030067F mov esi, eax
    c.ecx = 0xAu;  // 00300681 mov ecx, 0x0A
    c.edx = 0u;  // 00300686 xor edx, edx
    ua = c.edx;
    RepeCmpsb(c, ua);  // 00300688 repe cmpsb
    if (ua == 0) goto loc_003006B2;  // 0030068A jz 0x003006B2
    c.esi = c.eax;  // 0030068C mov esi, eax
    CallAt(c, 0x0029D5F0, 0x00300693);  // 0030068E call 0x0029D5F0
    ua = c.eax;
    c.ecx = 0x985EC0u;  // 00300695 mov ecx, 0x985EC0
    if (ua != 0) {  // 0030069A jz 0x003006A5
        Push(c, c.eax);  // 0030069C push eax
        CallAt(c, 0x0011DD20, 0x003006A2);  // 0030069D call 0x0011DD20
        c.edi = Pop(c);  // 003006A2 pop edi
        c.esi = Pop(c);  // 003006A3 pop esi
        return Ret(c);  // 003006A4 ret
    }
    Push(c, 0x832484u);  // 003006A5 push 0x832484
    CallAt(c, 0x0011DD20, 0x003006AF);  // 003006AA call 0x0011DD20
    c.edi = Pop(c);  // 003006AF pop edi
    c.esi = Pop(c);  // 003006B0 pop esi
    return Ret(c);  // 003006B1 ret
loc_003006B2:
    Push(c, 0x8324A4u);  // 003006B2 push 0x8324A4
    c.ecx = 0x985EC0u;  // 003006B7 mov ecx, 0x985EC0
    CallAt(c, 0x0011DD20, 0x003006C1);  // 003006BC call 0x0011DD20
loc_003006C1:
    c.edi = Pop(c);  // 003006C1 pop edi
    c.esi = Pop(c);  // 003006C2 pop esi
    return Ret(c);  // 003006C3 ret
}

// GScr_GetAnimTime: the float at +0x38 of the anim entry a 32-bit anim handle names (the tree at 0x95f524: high 16 bits the tree, low 16 the entry, each 0 when out of range, entries 0x38 bytes) after 0x2bfb90 loads it when its +0x24 is 0, or the constant at 0x83eb20 without one, on the x87 stack
void GScr_GetAnimTime(X86Context& c) {
    c.eax = R32(0x95F524u);  // 002FEFF0 mov eax, [0x0095F524]
    c.edx = R32(c.eax + 0x4u);  // 002FEFF5 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 002FEFF8 mov ecx, [esp+0x08]
    c.eax = R32(c.edx);  // 002FEFFC mov eax, [edx]
    c.ecx = c.ecx >> 16u;  // 002FEFFE shr ecx, 0x10
    if (c.ecx >= c.eax) {  // 002FF003 jb 0x002FF007
        c.ecx = 0u;  // 002FF005 xor ecx, ecx
    }
    c.edx = R32(c.edx + 0x4u);  // 002FF007 mov edx, [edx+0x04]
    c.eax = uint32_t(R16(c.esp + 0x8u));  // 002FF00A movzx eax, word ptr [esp+0x08]
    c.ecx = c.ecx + c.ecx * 2;  // 002FF00F lea ecx, [ecx+ecx*2]
    c.ecx = c.edx + c.ecx * 4 + 0x4u;  // 002FF012 lea ecx, [edx+ecx*4+0x04]
    if (c.eax >= R32(c.ecx)) {  // 002FF018 jb 0x002FF01C
        c.eax = 0u;  // 002FF01A xor eax, eax
    }
    c.edx = R32(c.ecx + 0x4u);  // 002FF01C mov edx, [ecx+0x04]
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x38u));  // 002FF01F imul eax, eax, 0x38
    c.eax = c.eax + c.edx;  // 002FF022 add eax, edx
    Push(c, c.edi);  // 002FF024 push edi
    c.edi = c.eax;  // 002FF025 mov edi, eax
    c.eax = R32(c.edi + 0x24u);  // 002FF027 mov eax, [edi+0x24]
    if (c.eax == 0) {  // 002FF02C jnz 0x002FF033
        CallAt(c, 0x002BFB90, 0x002FF033);  // 002FF02E call 0x002BFB90
    }
    c.edi = R32(c.edi + 0x24u);  // 002FF033 mov edi, [edi+0x24]
    if (c.edi != 0) {  // 002FF038 jz 0x002FF04B
        LoadSS(c, 0, R32(c.edi + 0x38u));  // 002FF03A movss xmm0, dword ptr [edi+0x38]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002FF03F movss [esp+0x0C], xmm0
        x87_push(c, double(F(c.esp + 0xCu)));  // 002FF045 fld [esp+0x0C]
        c.edi = Pop(c);  // 002FF049 pop edi
        return Ret(c);  // 002FF04A ret
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 002FF04B movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002FF053 movss [esp+0x0C], xmm0
    x87_push(c, double(F(c.esp + 0xCu)));  // 002FF059 fld [esp+0x0C]
    c.edi = Pop(c);  // 002FF05D pop edi
    return Ret(c);  // 002FF05E ret
}

// GScr_SetActorGoalNode: an entity handle's actor (+0x244) given the node a 16-bit node handle in the second argument names (pool 0x95f4f4 through 0x145d0): its origin (+0x44..+0x4c) as the goal (0x203550) and, with node flag 0x80 (+0x2d), its radius (+0x50, 0x1fc2b0); the cached path 0x95f704 cleared
void GScr_SetActorGoalNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002FFE40 push ebp
    c.ebp = c.esp;  // 002FFE41 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002FFE43 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 002FFE46 sub esp, 0x18
    c.ecx = R32(c.ebp + 0x8u);  // 002FFE49 mov ecx, [ebp+0x08]
    c.eax = c.ecx;  // 002FFE4C mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FFE4E and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 002FFE58 push esi
    Push(c, c.edi);  // 002FFE59 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002FFF0A;  // 002FFE5A jnl 0x002FFF0A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FFE60 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FFE67 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FFF0A;  // 002FFE6C jnz 0x002FFF0A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FFE72 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FFF0A;  // 002FFE7B jz 0x002FFF0A
    c.edi = R32(c.eax + 0x244u);  // 002FFE81 mov edi, [eax+0x244]
    if (c.edi == 0) goto loc_002FFF0A;  // 002FFE89 jz 0x002FFF0A
    c.eax = R32(c.ebp + 0xCu);  // 002FFE8B mov eax, [ebp+0x0C]
    c.eax = R32(c.eax);  // 002FFE8E mov eax, [eax]
    if (c.eax == 0) goto loc_002FFF0A;  // 002FFE92 jz 0x002FFF0A
    if (c.eax == 0xFFFFFFFFu) goto loc_002FFF0A;  // 002FFE97 jz 0x002FFF0A
    c.edx = R32(0x95F4F4u);  // 002FFE99 mov edx, [0x0095F4F4]
    W16(c.esp + 0xEu, uint16_t((c.eax & 0xFFFF)));  // 002FFE9F mov word ptr [esp+0x0E], ax
    c.eax = c.esp + 0xEu;  // 002FFEA4 lea eax, [esp+0x0E]
    CallAt(c, 0x000145D0, 0x002FFEAD);  // 002FFEA8 call 0x000145D0
    c.esi = c.eax;  // 002FFEAD mov esi, eax
    if (c.esi == 0) goto loc_002FFF0A;  // 002FFEB1 jz 0x002FFF0A
    LoadSS(c, 1, R32(c.esi + 0x4Cu));  // 002FFEB3 movss xmm1, dword ptr [esi+0x4C]
    LoadSS(c, 0, R32(c.esi + 0x44u));  // 002FFEB8 movss xmm0, dword ptr [esi+0x44]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002FFEBD movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.esi + 0x48u));  // 002FFEC3 movss xmm1, dword ptr [esi+0x48]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002FFEC8 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002FFECE movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002FFED4 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002FFEDA movaps xmm0, [esp+0x10]
    Push(c, c.edi);  // 002FFEDF push edi
    c.ecx = c.esp + 0x14u;  // 002FFEE0 lea ecx, [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002FFEE4 movaps [esp+0x14], xmm0
    CallAt(c, 0x00203550, 0x002FFEEE);  // 002FFEE9 call 0x00203550
    if ((uint32_t(R8(c.esi + 0x2Du)) & 0x80u) != 0) {  // 002FFEF2 jz 0x002FFF00
        LoadSS(c, 0, R32(c.esi + 0x50u));  // 002FFEF4 movss xmm0, dword ptr [esi+0x50]
        c.eax = c.edi;  // 002FFEF9 mov eax, edi
        CallAt(c, 0x001FC2B0, 0x002FFF00);  // 002FFEFB call 0x001FC2B0
    }
    W32(0x95F704u, 0x0u);  // 002FFF00 mov dword ptr [0x0095F704], 0x00
loc_002FFF0A:
    c.edi = Pop(c);  // 002FFF0A pop edi
    c.esi = Pop(c);  // 002FFF0B pop esi
    c.esp = c.ebp;  // 002FFF0C mov esp, ebp
    c.ebp = Pop(c);  // 002FFF0E pop ebp
    return Ret(c);  // 002FFF0F ret
}

// GScr_SetActorGoalPos: an entity handle's actor (+0x244) given the point in the second argument as its goal (0x203550); the cached path 0x95f704 cleared
void GScr_SetActorGoalPos(X86Context& c) {
    Push(c, c.ebp);  // 002FFF10 push ebp
    c.ebp = c.esp;  // 002FFF11 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002FFF13 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 002FFF16 sub esp, 0x10
    c.ecx = R32(c.ebp + 0x8u);  // 002FFF19 mov ecx, [ebp+0x08]
    c.eax = c.ecx;  // 002FFF1C mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FFF1E and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FFF92;  // 002FFF28 jnl 0x002FFF92
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FFF2A mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FFF31 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FFF92;  // 002FFF36 jnz 0x002FFF92
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FFF38 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FFF92;  // 002FFF41 jz 0x002FFF92
    c.ecx = R32(c.eax + 0x244u);  // 002FFF43 mov ecx, [eax+0x244]
    if (c.ecx == 0) goto loc_002FFF92;  // 002FFF4B jz 0x002FFF92
    c.eax = R32(c.ebp + 0xCu);  // 002FFF4D mov eax, [ebp+0x0C]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 002FFF50 movss xmm1, dword ptr [eax+0x08]
    LoadSS(c, 0, R32(c.eax));  // 002FFF55 movss xmm0, dword ptr [eax]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 002FFF59 movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 002FFF5F movss xmm1, dword ptr [eax+0x04]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002FFF64 movss [esp+0x0C], xmm0
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 002FFF6A movss [esp+0x04], xmm1
    W32(c.esp, c.xmm[0].u[0]);  // 002FFF70 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002FFF75 movaps xmm0, [esp]
    Push(c, c.ecx);  // 002FFF79 push ecx
    c.ecx = c.esp + 0x4u;  // 002FFF7A lea ecx, [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002FFF7E movaps [esp+0x04], xmm0
    CallAt(c, 0x00203550, 0x002FFF88);  // 002FFF83 call 0x00203550
    W32(0x95F704u, 0x0u);  // 002FFF88 mov dword ptr [0x0095F704], 0x00
loc_002FFF92:
    c.esp = c.ebp;  // 002FFF92 mov esp, ebp
    c.ebp = Pop(c);  // 002FFF94 pop ebp
    return Ret(c);  // 002FFF95 ret
}

// GScr_HudElemMoveOverTime: an entity handle whose class (+0x260) is one of the three hud classes (0x97a784..0x97a78c; else an error 0x2a93d0), unless its +0x2a4 bit 0x10 is set: 0x302740 called with the point in the second argument and the three arguments after it
void GScr_HudElemMoveOverTime(X86Context& c) {
    Push(c, c.ebp);  // 00302C90 push ebp
    c.ebp = c.esp;  // 00302C91 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00302C93 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00302C96 sub esp, 0x10
    c.ecx = R32(c.ebp + 0x8u);  // 00302C99 mov ecx, [ebp+0x08]
    c.eax = c.ecx;  // 00302C9C mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00302C9E and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00302D53;  // 00302CA8 jnl 0x00302D53
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00302CAE mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00302CB5 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00302D53;  // 00302CBA jnz 0x00302D53
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00302CC0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00302D53;  // 00302CC9 jz 0x00302D53
    c.ecx = R32(c.eax + 0x260u);  // 00302CCF mov ecx, [eax+0x260]
    if (c.ecx == R32(0x97A784u)) goto loc_00302CFE;  // 00302CDB jz 0x00302CFE
    if (c.ecx == R32(0x97A788u)) goto loc_00302CFE;  // 00302CE3 jz 0x00302CFE
    if (c.ecx == R32(0x97A78Cu)) goto loc_00302CFE;  // 00302CEB jz 0x00302CFE
    Push(c, 0x831E60u);  // 00302CED push 0x831E60
    CallAt(c, 0x002A93D0, 0x00302CF7);  // 00302CF2 call 0x002A93D0
    c.esp = c.esp + 0x4u;  // 00302CF7 add esp, 0x04
    c.esp = c.ebp;  // 00302CFA mov esp, ebp
    c.ebp = Pop(c);  // 00302CFC pop ebp
    return Ret(c);  // 00302CFD ret
loc_00302CFE:
    if ((uint32_t(R8(c.eax + 0x2A4u)) & 0x10u) != 0) goto loc_00302D53;  // 00302D05 jnz 0x00302D53
    c.ecx = R32(c.ebp + 0xCu);  // 00302D07 mov ecx, [ebp+0x0C]
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 00302D0A movss xmm1, dword ptr [ecx+0x08]
    LoadSS(c, 0, R32(c.ecx));  // 00302D0F movss xmm0, dword ptr [ecx]
    c.edx = R32(c.ebp + 0x14u);  // 00302D13 mov edx, [ebp+0x14]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 00302D16 movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 00302D1C movss xmm1, dword ptr [ecx+0x04]
    c.ecx = R32(c.ebp + 0x18u);  // 00302D21 mov ecx, [ebp+0x18]
    Push(c, c.ecx);  // 00302D24 push ecx
    c.ecx = R32(c.ebp + 0x10u);  // 00302D25 mov ecx, [ebp+0x10]
    Push(c, c.edx);  // 00302D28 push edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00302D29 movss [esp+0x14], xmm0
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00302D2F movss [esp+0x0C], xmm1
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00302D35 movss [esp+0x08], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00302D3B movaps xmm0, [esp+0x08]
    Push(c, c.ecx);  // 00302D40 push ecx
    c.edx = c.esp + 0xCu;  // 00302D41 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00302D45 push edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00302D46 movaps [esp+0x10], xmm0
    CallAt(c, 0x00302740, 0x00302D50);  // 00302D4B call 0x00302740
    c.esp = c.esp + 0x10u;  // 00302D50 add esp, 0x10
loc_00302D53:
    c.esp = c.ebp;  // 00302D53 mov esp, ebp
    c.ebp = Pop(c);  // 00302D55 pop ebp
    return Ret(c);  // 00302D56 ret
}

// GScr_HudElemScaleOverTime: an entity handle whose class (+0x260) is one of the three hud classes (0x97a784..0x97a78c; else an error 0x2a93d0), unless its +0x2a4 bit 0x10 is set: 0x302870 called with the point in the second argument and the three arguments after it
void GScr_HudElemScaleOverTime(X86Context& c) {
    Push(c, c.ebp);  // 00302EE0 push ebp
    c.ebp = c.esp;  // 00302EE1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00302EE3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00302EE6 sub esp, 0x10
    c.ecx = R32(c.ebp + 0x8u);  // 00302EE9 mov ecx, [ebp+0x08]
    c.eax = c.ecx;  // 00302EEC mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00302EEE and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00302FA3;  // 00302EF8 jnl 0x00302FA3
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00302EFE mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00302F05 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00302FA3;  // 00302F0A jnz 0x00302FA3
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00302F10 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00302FA3;  // 00302F19 jz 0x00302FA3
    c.ecx = R32(c.eax + 0x260u);  // 00302F1F mov ecx, [eax+0x260]
    if (c.ecx == R32(0x97A784u)) goto loc_00302F4E;  // 00302F2B jz 0x00302F4E
    if (c.ecx == R32(0x97A788u)) goto loc_00302F4E;  // 00302F33 jz 0x00302F4E
    if (c.ecx == R32(0x97A78Cu)) goto loc_00302F4E;  // 00302F3B jz 0x00302F4E
    Push(c, 0x831E60u);  // 00302F3D push 0x831E60
    CallAt(c, 0x002A93D0, 0x00302F47);  // 00302F42 call 0x002A93D0
    c.esp = c.esp + 0x4u;  // 00302F47 add esp, 0x04
    c.esp = c.ebp;  // 00302F4A mov esp, ebp
    c.ebp = Pop(c);  // 00302F4C pop ebp
    return Ret(c);  // 00302F4D ret
loc_00302F4E:
    if ((uint32_t(R8(c.eax + 0x2A4u)) & 0x10u) != 0) goto loc_00302FA3;  // 00302F55 jnz 0x00302FA3
    c.ecx = R32(c.ebp + 0xCu);  // 00302F57 mov ecx, [ebp+0x0C]
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 00302F5A movss xmm1, dword ptr [ecx+0x08]
    LoadSS(c, 0, R32(c.ecx));  // 00302F5F movss xmm0, dword ptr [ecx]
    c.edx = R32(c.ebp + 0x14u);  // 00302F63 mov edx, [ebp+0x14]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 00302F66 movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 00302F6C movss xmm1, dword ptr [ecx+0x04]
    c.ecx = R32(c.ebp + 0x18u);  // 00302F71 mov ecx, [ebp+0x18]
    Push(c, c.ecx);  // 00302F74 push ecx
    c.ecx = R32(c.ebp + 0x10u);  // 00302F75 mov ecx, [ebp+0x10]
    Push(c, c.edx);  // 00302F78 push edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00302F79 movss [esp+0x14], xmm0
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00302F7F movss [esp+0x0C], xmm1
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00302F85 movss [esp+0x08], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00302F8B movaps xmm0, [esp+0x08]
    Push(c, c.ecx);  // 00302F90 push ecx
    c.edx = c.esp + 0xCu;  // 00302F91 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00302F95 push edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00302F96 movaps [esp+0x10], xmm0
    CallAt(c, 0x00302870, 0x00302FA0);  // 00302F9B call 0x00302870
    c.esp = c.esp + 0x10u;  // 00302FA0 add esp, 0x10
loc_00302FA3:
    c.esp = c.ebp;  // 00302FA3 mov esp, ebp
    c.ebp = Pop(c);  // 00302FA5 pop ebp
    return Ret(c);  // 00302FA6 ret
}

// GScr_GetNodeTypeAt: the node nearest the point in the three arguments (0x23cc80): its entry in the current level's node table (0x95f640, 0 when out of range) and that entry's +0x2c block's +0x24 returned; for none (-1), 0x28e550 with the +0x34 of 0x95f638
void GScr_GetNodeTypeAt(X86Context& c) {
    Push(c, c.ebp);  // 002FF500 push ebp
    c.ebp = c.esp;  // 002FF501 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002FF503 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 002FF506 sub esp, 0x10
    LoadSS(c, 1, R32(c.ebp + 0x10u));  // 002FF509 movss xmm1, dword ptr [ebp+0x10]
    LoadSS(c, 0, R32(c.ebp + 0x8u));  // 002FF50E movss xmm0, dword ptr [ebp+0x08]
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 002FF513 movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(c.ebp + 0xCu));  // 002FF519 movss xmm1, dword ptr [ebp+0x0C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002FF51E movss [esp+0x0C], xmm0
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 002FF524 movss [esp+0x04], xmm1
    W32(c.esp, c.xmm[0].u[0]);  // 002FF52A movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002FF52F movaps xmm0, [esp]
    c.edx = c.esp;  // 002FF533 lea edx, [esp]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002FF536 movaps [esp], xmm0
    CallAt(c, 0x0023CC80, 0x002FF53F);  // 002FF53A call 0x0023CC80
    if (c.eax == 0xFFFFFFFFu) {  // 002FF542 jnz 0x002FF557
        c.ecx = R32(0x95F638u);  // 002FF544 mov ecx, [0x0095F638]
        c.eax = R32(c.ecx + 0x34u);  // 002FF54A mov eax, [ecx+0x34]
        Push(c, c.eax);  // 002FF54D push eax
        CallAt(c, 0x0028E550, 0x002FF553);  // 002FF54E call 0x0028E550
        c.esp = c.ebp;  // 002FF553 mov esp, ebp
        c.ebp = Pop(c);  // 002FF555 pop ebp
        return Ret(c);  // 002FF556 ret
    }
    c.ecx = R32(0x95F640u);  // 002FF557 mov ecx, [0x0095F640]
    c.edx = R32(c.ecx + 0x1CCu);  // 002FF55D mov edx, [ecx+0x1CC]
    c.ecx = R32(c.ecx + c.edx * 4 + 0x4u);  // 002FF563 mov ecx, [ecx+edx*4+0x04]
    c.edx = R32(c.ecx + 0x1Cu);  // 002FF567 mov edx, [ecx+0x1C]
    c.ecx = c.ecx + 0x1Cu;  // 002FF56A add ecx, 0x1C
    if (c.eax >= c.edx) {  // 002FF56F jb 0x002FF573
        c.eax = 0u;  // 002FF571 xor eax, eax
    }
    c.ecx = R32(c.ecx + 0x4u);  // 002FF573 mov ecx, [ecx+0x04]
    c.edx = R32(c.ecx + c.eax * 4);  // 002FF576 mov edx, [ecx+eax*4]
    c.eax = R32(c.edx + 0x2Cu);  // 002FF579 mov eax, [edx+0x2C]
    c.eax = R32(c.eax + 0x24u);  // 002FF57C mov eax, [eax+0x24]
    c.esp = c.ebp;  // 002FF57F mov esp, ebp
    c.ebp = Pop(c);  // 002FF581 pop ebp
    return Ret(c);  // 002FF582 ret
}

// UIText_GetLineHeight: a text element's height in its font (the font table 0x95f8d4 by its kind +0x18, none for kinds 7 and 8) at its scale (+0x38, +0x3c), measured by 0x65f00 on its string (+0x1c, from the 7th character), as a float on the x87 stack (2^32 added for a negative count)
void UIText_GetLineHeight(X86Context& c) {
    c.eax = R32(c.ecx + 0x1Cu);  // 00321090 mov eax, [ecx+0x1C]
    c.esp = c.esp - 0x8u;  // 00321093 sub esp, 0x08
    if (c.eax != 0) {  // 00321098 jz 0x0032109F
        c.edx = c.eax + 0x6u;  // 0032109A lea edx, [eax+0x06]
        goto loc_003210A1;  // 0032109D jmp 0x003210A1
    }
    c.edx = 0u;  // 0032109F xor edx, edx
loc_003210A1:
    c.eax = R32(c.ecx + 0x18u);  // 003210A1 mov eax, [ecx+0x18]
    if (c.eax == 0x7u) goto loc_003210B7;  // 003210A7 jz 0x003210B7
    if (c.eax == 0x8u) goto loc_003210B7;  // 003210AC jz 0x003210B7
    c.eax = R32(c.eax * 4 + 0x95F8D4u);  // 003210AE mov eax, [eax*4+0x95F8D4]
    goto loc_003210B9;  // 003210B5 jmp 0x003210B9
loc_003210B7:
    c.eax = 0u;  // 003210B7 xor eax, eax
loc_003210B9:
    Push(c, c.esi);  // 003210B9 push esi
    c.esi = R32(c.ecx + 0x3Cu);  // 003210BA mov esi, [ecx+0x3C]
    c.ecx = R32(c.ecx + 0x38u);  // 003210BD mov ecx, [ecx+0x38]
    Push(c, c.esi);  // 003210C0 push esi
    Push(c, c.ecx);  // 003210C1 push ecx
    c.ecx = c.esp + 0x10u;  // 003210C2 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 003210C6 push ecx
    c.ecx = c.esp + 0x10u;  // 003210C7 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 003210CB push ecx
    Push(c, c.edx);  // 003210CC push edx
    Push(c, c.eax);  // 003210CD push eax
    CallAt(c, 0x00065F00, 0x003210D3);  // 003210CE call 0x00065F00
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 003210D3 fild [esp+0x1C]
    c.edx = R32(c.esp + 0x1Cu);  // 003210D7 mov edx, [esp+0x1C]
    c.esp = c.esp + 0x18u;  // 003210DB add esp, 0x18
    if (int32_t(c.edx) < 0) {  // 003210E0 jnl 0x003210E8
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 003210E2 fadd [0x0083EB2C]
    }
    c.esi = Pop(c);  // 003210E8 pop esi
    c.esp = c.esp + 0x8u;  // 003210E9 add esp, 0x08
    return Ret(c);  // 003210EC ret
}

// HudCompAmmo_UpdateGrenades: the ammo component's grenade count: hidden (+0x18 = 1) unless shown (+4) and the hud is on (0x972610 bit 0x100000 clear, 0x971aa8 set) with a weapon (0x97294c); the count (0x27a240, at most 999) kept at +0x14 and, by the weapon's class name (+0x578: "frag" or "smoke" kinds at 0x82de94 and 0x82de7c), one of its two icons shown (their +0x7c method) and +0x1c set; the count printed with 0x82de78 (0x1ee901) into its text (+0x10, +0x78 method)
void HudCompAmmo_UpdateGrenades(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0032CD60 push ecx
    Push(c, c.ebp);  // 0032CD61 push ebp
    c.ebp = c.ecx;  // 0032CD62 mov ebp, ecx
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x4u)));  // 0032CD64 mov al, byte ptr [ebp+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_0032CE59;  // 0032CD69 jz 0x0032CE59
    if ((R32(0x972610u) & 0x100000u) != 0) goto loc_0032CE69;  // 0032CD79 jnz 0x0032CE69
    c.eax = R32(0x971AA8u);  // 0032CD7F mov eax, [0x00971AA8]
    if (c.eax == 0) goto loc_0032CE69;  // 0032CD86 jz 0x0032CE69
    Push(c, c.esi);  // 0032CD8C push esi
    c.esi = uint32_t(int32_t(int8_t(uint32_t(R8(0x97294Cu)))));  // 0032CD8D movsx esi, byte ptr [0x0097294C]
    if (c.esi == 0) {  // 0032CD96 jnz 0x0032CDA2
        c.esi = Pop(c);  // 0032CD98 pop esi
        W8(c.ebp + 0x18u, uint8_t(0x1u));  // 0032CD99 mov byte ptr [ebp+0x18], 0x01
        c.ebp = Pop(c);  // 0032CD9D pop ebp
        c.ecx = Pop(c);  // 0032CD9E pop ecx
        return Ret(c, 0x4);  // 0032CD9F ret 0x04
    }
    CallAt(c, 0x0027A240, 0x0032CDA7);  // 0032CDA2 call 0x0027A240
    ua = c.eax; ub = 0x3E7u;
    W32(c.ebp + 0x14u, c.eax);  // 0032CDAC mov [ebp+0x14], eax
    if (int32_t(ua) > int32_t(ub)) {  // 0032CDAF jle 0x0032CDB8
        W32(c.ebp + 0x14u, 0x3E7u);  // 0032CDB1 mov dword ptr [ebp+0x14], 0x3E7
    }
    c.eax = R32(0x95F4D8u);  // 0032CDB8 mov eax, [0x0095F4D8]
    c.eax = R32(c.eax + c.esi * 4);  // 0032CDBD mov eax, [eax+esi*4]
    c.eax = R32(c.eax + 0x578u);  // 0032CDC0 mov eax, [eax+0x578]
    Push(c, c.edi);  // 0032CDC6 push edi
    c.edi = 0x82DE94u;  // 0032CDC7 mov edi, 0x82DE94
    c.esi = c.eax;  // 0032CDCC mov esi, eax
    c.ecx = 0x13u;  // 0032CDCE mov ecx, 0x13
    c.edx = 0u;  // 0032CDD3 xor edx, edx
    ua = c.edx;
    RepeCmpsb(c, ua);  // 0032CDD5 repe cmpsb
    if (ua == 0) {  // 0032CDD7 jnz 0x0032CDF9
        c.ecx = R32(c.ebp + 0x8u);  // 0032CDD9 mov ecx, [ebp+0x08]
        c.eax = R32(c.ecx);  // 0032CDDC mov eax, [ecx]
        Push(c, 0x3F800000u);  // 0032CDDE push 0x3F800000
        CallAt(c, R32(c.eax + 0x7Cu), 0x0032CDE6);  // 0032CDE3 call [eax+0x7C]
        c.ecx = R32(c.ebp + 0xCu);  // 0032CDE6 mov ecx, [ebp+0x0C]
        c.edx = R32(c.ecx);  // 0032CDE9 mov edx, [ecx]
        Push(c, 0x0u);  // 0032CDEB push 0x00
        CallAt(c, R32(c.edx + 0x7Cu), 0x0032CDF0);  // 0032CDED call [edx+0x7C]
        W32(c.ebp + 0x1Cu, 0x0u);  // 0032CDF0 mov dword ptr [ebp+0x1C], 0x00
        goto loc_0032CE28;  // 0032CDF7 jmp 0x0032CE28
    }
    c.esi = c.eax;  // 0032CDF9 mov esi, eax
    c.edi = 0x82DE7Cu;  // 0032CDFB mov edi, 0x82DE7C
    c.ecx = 0x18u;  // 0032CE00 mov ecx, 0x18
    c.eax = 0u;  // 0032CE05 xor eax, eax
    ua = c.eax;
    RepeCmpsb(c, ua);  // 0032CE07 repe cmpsb
    if (ua != 0) goto loc_0032CE5E;  // 0032CE09 jnz 0x0032CE5E
    c.ecx = R32(c.ebp + 0x8u);  // 0032CE0B mov ecx, [ebp+0x08]
    c.edx = R32(c.ecx);  // 0032CE0E mov edx, [ecx]
    Push(c, c.eax);  // 0032CE10 push eax
    CallAt(c, R32(c.edx + 0x7Cu), 0x0032CE14);  // 0032CE11 call [edx+0x7C]
    c.ecx = R32(c.ebp + 0xCu);  // 0032CE14 mov ecx, [ebp+0x0C]
    c.eax = R32(c.ecx);  // 0032CE17 mov eax, [ecx]
    Push(c, 0x3F800000u);  // 0032CE19 push 0x3F800000
    CallAt(c, R32(c.eax + 0x7Cu), 0x0032CE21);  // 0032CE1E call [eax+0x7C]
    W32(c.ebp + 0x1Cu, 0x1u);  // 0032CE21 mov dword ptr [ebp+0x1C], 0x01
loc_0032CE28:
    c.ecx = R32(c.ebp + 0x14u);  // 0032CE28 mov ecx, [ebp+0x14]
    Push(c, c.ecx);  // 0032CE2B push ecx
    c.edx = c.esp + 0x10u;  // 0032CE2C lea edx, [esp+0x10]
    Push(c, 0x82DE78u);  // 0032CE30 push 0x82DE78
    Push(c, c.edx);  // 0032CE35 push edx
    CallAt(c, 0x001EE901, 0x0032CE3B);  // 0032CE36 call 0x001EE901
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 0032CE3B mov al, byte ptr [esp+0x18]
    c.esp = c.esp + 0xCu;  // 0032CE3F add esp, 0x0C
    if ((c.eax & 0xFF) != 0) {  // 0032CE44 jz 0x0032CE53
        c.ecx = R32(c.ebp + 0x10u);  // 0032CE46 mov ecx, [ebp+0x10]
        c.eax = R32(c.ecx);  // 0032CE49 mov eax, [ecx]
        c.edx = c.esp + 0xCu;  // 0032CE4B lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0032CE4F push edx
        CallAt(c, R32(c.eax + 0x78u), 0x0032CE53);  // 0032CE50 call [eax+0x78]
    }
    c.edi = Pop(c);  // 0032CE53 pop edi
    W8(c.ebp + 0x18u, uint8_t(0x0u));  // 0032CE54 mov byte ptr [ebp+0x18], 0x00
    c.esi = Pop(c);  // 0032CE58 pop esi
loc_0032CE59:
    c.ebp = Pop(c);  // 0032CE59 pop ebp
    c.ecx = Pop(c);  // 0032CE5A pop ecx
    return Ret(c, 0x4);  // 0032CE5B ret 0x04
loc_0032CE5E:
    c.edi = Pop(c);  // 0032CE5E pop edi
    c.esi = Pop(c);  // 0032CE5F pop esi
    W8(c.ebp + 0x18u, uint8_t(0x1u));  // 0032CE60 mov byte ptr [ebp+0x18], 0x01
    c.ebp = Pop(c);  // 0032CE64 pop ebp
    c.ecx = Pop(c);  // 0032CE65 pop ecx
    return Ret(c, 0x4);  // 0032CE66 ret 0x04
loc_0032CE69:
    W8(c.ebp + 0x18u, uint8_t(0x1u));  // 0032CE69 mov byte ptr [ebp+0x18], 0x01
    c.ebp = Pop(c);  // 0032CE6D pop ebp
    c.ecx = Pop(c);  // 0032CE6E pop ecx
    return Ret(c, 0x4);  // 0032CE6F ret 0x04
}

// HudCompCompass_SetPoints: the compass's points: a count from the value given (+0x3c) and the 4 markers' (+0xc..) shown (1.0) or hidden (0) through their +0x78 method by whether they are within the count, then the needle positions updated
void HudCompCompass_SetPoints(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 003185E0 push ecx
    Push(c, c.esi);  // 003185E1 push esi
    c.esi = c.ecx;  // 003185E2 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4u)));  // 003185E4 mov al, byte ptr [esi+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_0031871C;  // 003185E9 jz 0x0031871C
    c.eax = R32(c.esi + 0x8u);  // 003185EF mov eax, [esi+0x08]
    if (c.eax == 0) goto loc_0031871C;  // 003185F4 jz 0x0031871C
    Push(c, c.edi);  // 003185FA push edi
    Push(c, 0x82DD9Cu);  // 003185FB push 0x82DD9C
    c.ecx = c.esp + 0xCu;  // 00318600 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00318609);  // 00318604 call 0x0011EB50
    c.eax = R32(0x95F8C8u);  // 00318609 mov eax, [0x0095F8C8]
    c.edx = R32(0x95F49Cu);  // 0031860E mov edx, [0x0095F49C]
    Push(c, 0x0u);  // 00318614 push 0x00
    Push(c, 0x0u);  // 00318616 push 0x00
    Push(c, 0x0u);  // 00318618 push 0x00
    Push(c, c.eax);  // 0031861A push eax
    c.ecx = c.esp + 0x18u;  // 0031861B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0031861F push ecx
    CallAt(c, R32(c.edx + 0x84u), 0x00318626);  // 00318620 call [edx+0x84]
    c.esp = c.esp + 0x14u;  // 00318626 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00318629 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 0031862D mov edi, eax
    CallAt(c, 0x0011D640, 0x00318634);  // 0031862F call 0x0011D640
    if (c.edi == 0) goto loc_0031871B;  // 00318636 jz 0x0031871B
    c.eax = c.esp + 0x8u;  // 0031863C lea eax, [esp+0x08]
    W32(c.esp + 0x8u, c.edi);  // 00318640 mov [esp+0x08], edi
    CallAt(c, 0x00013860, 0x00318649);  // 00318644 call 0x00013860
    if (c.eax == 0) goto loc_0031871B;  // 0031864B jz 0x0031871B
    c.edx = R32(c.eax + 0x248u);  // 00318651 mov edx, [eax+0x248]
    ua = c.edx;
    W32(c.esp + 0x8u, c.edx);  // 00318659 mov [esp+0x08], edx
    if (ua == 0) goto loc_0031871B;  // 0031865D jz 0x0031871B
    c.eax = uint32_t(R8(c.eax + 0x3u));  // 00318663 movzx eax, byte ptr [eax+0x03]
    c.edi = R32(0x95F4D8u);  // 00318667 mov edi, [0x0095F4D8]
    c.eax = R32(c.edi + c.eax * 4);  // 0031866D mov eax, [edi+eax*4]
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x5DCu)));  // 00318670 cvtsi2ss xmm0, [eax+0x5DC]
    c.ecx = R32(c.esi + 0x3Cu);  // 00318678 mov ecx, [esi+0x3C]
    W32(c.esi + 0x40u, 0xFFFFFFFFu);  // 0031867B mov dword ptr [esi+0x40], 0xFFFFFFFF
    c.eax = R32(c.edx + 0x180u);  // 00318682 mov eax, [edx+0x180]
    ua = c.eax;
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 0031868A cvtsi2ss xmm1, ecx
    Push(c, c.ebp);  // 0031868E push ebp
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 0031868F divss xmm0, xmm1
    c.ebp = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00318693 cvttss2si ebp, xmm0
    if (int32_t(ua) > 0) {  // 00318697 jle 0x003186A2
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00318699 cdq
        { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ebp; if (!d) x86_trap(c, 0x31869A, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x31869A, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x31869A, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0031869A idiv ebp
        c.ecx = c.ecx - c.eax;  // 0031869C sub ecx, eax
        c.ecx = c.ecx - 1u;  // 0031869E dec ecx
        W32(c.esi + 0x40u, c.ecx);  // 0031869F mov [esi+0x40], ecx
    }
    c.eax = R32(c.esi + 0x40u);  // 003186A2 mov eax, [esi+0x40]
    if (int32_t(c.eax) < 0) goto loc_0031871A;  // 003186A7 jl 0x0031871A
    Push(c, c.ebx);  // 003186A9 push ebx
    c.edi = 0u;  // 003186AA xor edi, edi
    c.ebx = c.esi + 0xCu;  // 003186AC lea ebx, [esi+0x0C]
loc_003186B0:
    ua = c.edi; ub = R32(c.esi + 0x40u);  // 003186B0 cmp edi, [esi+0x40]
    if (int32_t(ua) > int32_t(ub)) {  // 003186B3 jle 0x003186C4
        c.ecx = R32(c.ebx);  // 003186B5 mov ecx, [ebx]
        c.edx = R32(c.ecx);  // 003186B7 mov edx, [ecx]
        Push(c, 0x3F800000u);  // 003186B9 push 0x3F800000
        CallAt(c, R32(c.edx + 0x78u), 0x003186C1);  // 003186BE call [edx+0x78]
        ua = c.edi; ub = R32(c.esi + 0x40u);  // 003186C1 cmp edi, [esi+0x40]
    }
    if (int32_t(ua) >= int32_t(ub)) goto loc_003186CF;  // 003186C4 jnl 0x003186CF
    c.ecx = R32(c.ebx);  // 003186C6 mov ecx, [ebx]
    c.eax = R32(c.ecx);  // 003186C8 mov eax, [ecx]
    Push(c, 0x0u);  // 003186CA push 0x00
    CallAt(c, R32(c.eax + 0x78u), 0x003186CF);  // 003186CC call [eax+0x78]
loc_003186CF:
    c.edi = c.edi + 1u;  // 003186CF inc edi
    c.ebx = c.ebx + 0x4u;  // 003186D0 add ebx, 0x04
    if (int32_t(c.edi) < int32_t(0x4u)) goto loc_003186B0;  // 003186D6 jl 0x003186B0
    c.eax = R32(c.esi + 0x40u);  // 003186D8 mov eax, [esi+0x40]
    c.edx = R32(c.esi + 0x3Cu);  // 003186DB mov edx, [esi+0x3C]
    c.ecx = c.eax;  // 003186DE mov ecx, eax
    c.ecx = c.ecx - c.edx;  // 003186E0 sub ecx, edx
    c.edx = R32(c.esp + 0x10u);  // 003186E2 mov edx, [esp+0x10]
    c.edi = R32(c.edx + 0x180u);  // 003186E6 mov edi, [edx+0x180]
    c.ecx = c.ecx + 1u;  // 003186EC inc ecx
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(c.ebp));  // 003186ED imul ecx, ebp
    c.ecx = c.ecx + c.edi;  // 003186F0 add ecx, edi
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 003186F2 cvtsi2ss xmm0, ecx
    c.xmm[1].f[0] = float(int32_t(c.ebp));  // 003186F6 cvtsi2ss xmm1, ebp
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 003186FA divss xmm0, xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 003186FE movss [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 00318704 mov ecx, [esp+0x10]
    W32(c.esi + 0x44u, c.xmm[0].u[0]);  // 00318708 movss [esi+0x44], xmm0
    c.eax = R32(c.esi + c.eax * 4 + 0xCu);  // 0031870D mov eax, [esi+eax*4+0x0C]
    c.edx = R32(c.eax);  // 00318711 mov edx, [eax]
    Push(c, c.ecx);  // 00318713 push ecx
    c.ecx = c.eax;  // 00318714 mov ecx, eax
    CallAt(c, R32(c.edx + 0x78u), 0x00318719);  // 00318716 call [edx+0x78]
    c.ebx = Pop(c);  // 00318719 pop ebx
loc_0031871A:
    c.ebp = Pop(c);  // 0031871A pop ebp
loc_0031871B:
    c.edi = Pop(c);  // 0031871B pop edi
loc_0031871C:
    c.esi = Pop(c);  // 0031871C pop esi
    c.ecx = Pop(c);  // 0031871D pop ecx
    return Ret(c, 0x4);  // 0031871E ret 0x04
}

// GScr_GetAnimLength: the length of an anim (the second argument's 16-bit index into the entity's tree at +0x254, built with 0x2c4a00 from 0x987a90 for an actor's tree when missing) from the anim table 0x965d00 (0x30 bytes each), 0 for no anim or the constant at 0x83eafc for a bad entity handle, on the x87 stack
void GScr_GetAnimLength(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00301860 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00301864 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00301866 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0030188B;  // 00301870 jnl 0x0030188B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00301872 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00301879 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0030188B;  // 0030187E jnz 0x0030188B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00301880 mov eax, [eax*8+0x97A968]
    if (c.eax != 0) goto loc_00301892;  // 00301889 jnz 0x00301892
loc_0030188B:
    x87_push(c, double(F(0x83EAFCu)));  // 0030188B fld [0x0083EAFC]
    return Ret(c);  // 00301891 ret
loc_00301892:
    c.ecx = uint32_t(R8(c.eax));  // 00301892 movzx ecx, byte ptr [eax]
    ua = c.ecx; ub = 0xBu;
    c.ecx = c.ecx - 0xBu;  // 00301895 sub ecx, 0x0B
    if (ua == ub) {  // 00301898 jnz 0x003018C8
        Push(c, c.esi);  // 0030189A push esi
        c.esi = R32(c.eax + 0x240u);  // 0030189B mov esi, [eax+0x240]
        c.eax = R32(c.esi);  // 003018A1 mov eax, [esi]
        c.ecx = R32(c.eax + 0x254u);  // 003018A3 mov ecx, [eax+0x254]
        if (c.ecx == 0) {  // 003018AB jnz 0x003018C5
            c.ecx = R32(0x987A90u);  // 003018AD mov ecx, [0x00987A90]
            Push(c, c.ecx);  // 003018B3 push ecx
            Push(c, c.eax);  // 003018B4 push eax
            CallAt(c, 0x002C4A00, 0x003018BA);  // 003018B5 call 0x002C4A00
            c.edx = R32(c.esi);  // 003018BA mov edx, [esi]
            c.esp = c.esp + 0x8u;  // 003018BC add esp, 0x08
            W32(c.edx + 0x254u, c.eax);  // 003018BF mov [edx+0x254], eax
        }
        c.eax = R32(c.esi);  // 003018C5 mov eax, [esi]
        c.esi = Pop(c);  // 003018C7 pop esi
    }
    c.ecx = uint32_t(R16(c.esp + 0x8u));  // 003018C8 movzx ecx, word ptr [esp+0x08]
    c.eax = R32(c.eax + 0x254u);  // 003018CD mov eax, [eax+0x254]
    SetLow16(c.eax, uint32_t(R16(c.eax + c.ecx * 2 + 0x18u)));  // 003018D3 mov ax, word ptr [eax+ecx*2+0x18]
    if ((c.eax & 0xFFFF) != 0) {  // 003018DB jz 0x003018F9
        c.eax = (c.eax & 0xFFFF);  // 003018DD movzx eax, ax
        c.ecx = c.eax + c.eax * 2;  // 003018E0 lea ecx, [eax+eax*2]
        c.ecx = c.ecx << 4u;  // 003018E3 shl ecx, 0x04
        LoadSS(c, 0, R32(c.ecx + 0x965D00u));  // 003018E6 movss xmm0, dword ptr [ecx+0x965D00]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 003018EE movss [esp+0x04], xmm0
        x87_push(c, double(F(c.esp + 0x4u)));  // 003018F4 fld [esp+0x04]
        return Ret(c);  // 003018F8 ret
    }
    c.xmm[0] = X86Xmm{};  // 003018F9 xorps xmm0, xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 003018FC movss [esp+0x04], xmm0
    x87_push(c, double(F(c.esp + 0x4u)));  // 00301902 fld [esp+0x04]
    return Ret(c);  // 00301906 ret
}

// GScr_GetActorSpeed: an entity handle's actor's speed on the x87 stack: through 0x2a1830 and 0x2974a0 of its +0x154 with its moving velocity (+0x75c, +0x760, when it has a target +0x740) or its own velocity (+0x2a0) when that is above the constant at 0x83eb20 squared, else 0; the constant at 0x83eafc for a bad handle
void GScr_GetActorSpeed(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FFD40 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FFD44 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FFD46 and eax, 0xFFF
    c.esp = c.esp - 0x8u;  // 002FFD4B sub esp, 0x08
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FFD78;  // 002FFD53 jnl 0x002FFD78
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FFD55 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FFD5C shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FFD78;  // 002FFD61 jnz 0x002FFD78
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FFD63 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FFD78;  // 002FFD6C jz 0x002FFD78
    c.eax = R32(c.eax + 0x240u);  // 002FFD6E mov eax, [eax+0x240]
    if (c.eax != 0) goto loc_002FFD82;  // 002FFD76 jnz 0x002FFD82
loc_002FFD78:
    x87_push(c, double(F(0x83EAFCu)));  // 002FFD78 fld [0x0083EAFC]
    c.esp = c.esp + 0x8u;  // 002FFD7E add esp, 0x08
    return Ret(c);  // 002FFD81 ret
loc_002FFD82:
    if (int16_t(uint32_t(R16(c.eax + 0x740u))) > int16_t(0x0u)) {  // 002FFD8A jle 0x002FFDB6
        LoadSS(c, 0, R32(c.eax + 0x75Cu));  // 002FFD8C movss xmm0, dword ptr [eax+0x75C]
        W32(c.esp, c.xmm[0].u[0]);  // 002FFD94 movss [esp], xmm0
        LoadSS(c, 0, R32(c.eax + 0x760u));  // 002FFD99 movss xmm0, dword ptr [eax+0x760]
        c.eax = R32(c.eax);  // 002FFDA1 mov eax, [eax]
        c.ecx = R32(c.eax + 0x154u);  // 002FFDA3 mov ecx, [eax+0x154]
        Push(c, c.ecx);  // 002FFDA9 push ecx
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002FFDAA movss [esp+0x08], xmm0
        c.ecx = c.esp + 0x4u;  // 002FFDB0 lea ecx, [esp+0x04]
        goto loc_002FFE03;  // 002FFDB4 jmp 0x002FFE03
    }
    LoadSS(c, 2, R32(c.eax + 0x2A0u));  // 002FFDB6 movss xmm2, dword ptr [eax+0x2A0]
    LoadSS(c, 1, R32(c.eax + 0x2A4u));  // 002FFDBE movss xmm1, dword ptr [eax+0x2A4]
    LoadSS(c, 0, R32(c.eax + 0x2A8u));  // 002FFDC6 movss xmm0, dword ptr [eax+0x2A8]
    c.ecx = c.eax + 0x2A0u;  // 002FFDCE lea ecx, [eax+0x2A0]
    c.xmm[3] = c.xmm[2];  // 002FFDD4 movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 002FFDD7 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 002FFDDB movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 002FFDDE mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 002FFDE2 movaps xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 002FFDE5 addss xmm3, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002FFDE9 mulss xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 002FFDED addss xmm3, xmm1
    if (!(c.xmm[3].f[0] > F(0x83EB20u))) goto loc_002FFE24;  // 002FFDF8 jbe 0x002FFE24
    c.edx = R32(c.eax);  // 002FFDFA mov edx, [eax]
    c.eax = R32(c.edx + 0x154u);  // 002FFDFC mov eax, [edx+0x154]
    Push(c, c.eax);  // 002FFE02 push eax
loc_002FFE03:
    CallAt(c, 0x002A1830, 0x002FFE08);  // 002FFE03 call 0x002A1830
    Push(c, c.ecx);  // 002FFE08 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 002FFE09 movss [esp], xmm0
    CallAt(c, 0x002974A0, 0x002FFE13);  // 002FFE0E call 0x002974A0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002FFE13 movss [esp+0x14], xmm0
    x87_push(c, double(F(c.esp + 0x14u)));  // 002FFE19 fld [esp+0x14]
    c.esp = c.esp + 0x8u;  // 002FFE1D add esp, 0x08
    c.esp = c.esp + 0x8u;  // 002FFE20 add esp, 0x08
    return Ret(c);  // 002FFE23 ret
loc_002FFE24:
    c.xmm[0] = X86Xmm{};  // 002FFE24 xorps xmm0, xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002FFE27 movss [esp+0x0C], xmm0
    x87_push(c, double(F(c.esp + 0xCu)));  // 002FFE2D fld [esp+0x0C]
    c.esp = c.esp + 0x8u;  // 002FFE31 add esp, 0x08
    return Ret(c);  // 002FFE34 ret
}

// UIText_GetWidth: the width of the text in edx in the font of kind eax (the font table 0x95f8d4; none for kind 7) at the scale given, measured by 0x65f00, on the x87 stack (2^32 added for a negative count); the constant at 0x83eafc for no text or kind 8
void UIText_GetWidth(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 0030F950 sub esp, 0x08
    if (c.edx == 0) goto loc_0030F99C;  // 0030F955 jz 0x0030F99C
    if (c.eax == 0x8u) goto loc_0030F99C;  // 0030F95A jz 0x0030F99C
    if (c.eax != 0x7u) {  // 0030F95F jz 0x0030F96A
        c.eax = R32(c.eax * 4 + 0x95F8D4u);  // 0030F961 mov eax, [eax*4+0x95F8D4]
        goto loc_0030F96C;  // 0030F968 jmp 0x0030F96C
    }
    c.eax = 0u;  // 0030F96A xor eax, eax
loc_0030F96C:
    c.ecx = R32(c.esp + 0xCu);  // 0030F96C mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0030F970 push ecx
    Push(c, c.ecx);  // 0030F971 push ecx
    c.ecx = c.esp + 0xCu;  // 0030F972 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0030F976 push ecx
    c.ecx = c.esp + 0xCu;  // 0030F977 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0030F97B push ecx
    Push(c, c.edx);  // 0030F97C push edx
    Push(c, c.eax);  // 0030F97D push eax
    CallAt(c, 0x00065F00, 0x0030F983);  // 0030F97E call 0x00065F00
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0030F983 fild [esp+0x18]
    c.edx = R32(c.esp + 0x18u);  // 0030F987 mov edx, [esp+0x18]
    c.esp = c.esp + 0x18u;  // 0030F98B add esp, 0x18
    if (int32_t(c.edx) >= 0) goto loc_0030F9A2;  // 0030F990 jnl 0x0030F9A2
    { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0030F992 fadd [0x0083EB2C]
    c.esp = c.esp + 0x8u;  // 0030F998 add esp, 0x08
    return Ret(c);  // 0030F99B ret
loc_0030F99C:
    x87_push(c, double(F(0x83EAFCu)));  // 0030F99C fld [0x0083EAFC]
loc_0030F9A2:
    c.esp = c.esp + 0x8u;  // 0030F9A2 add esp, 0x08
    return Ret(c);  // 0030F9A5 ret
}

// UIText_LayoutLines: a text element's lines laid out: the font's line height (0x65f00, 0x82d6e4), then each line (+0x80 array, +0x78 count) placed from the element's position by its alignment and the line widths (its own +0xd8 and +0xc8 methods)
void UIText_LayoutLines(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esi + 0x18u);  // 003202E0 mov eax, [esi+0x18]
    c.esp = c.esp - 0x20u;  // 003202E3 sub esp, 0x20
    if (c.eax == 0x7u) goto loc_003202F9;  // 003202E9 jz 0x003202F9
    if (c.eax == 0x8u) goto loc_003202F9;  // 003202EE jz 0x003202F9
    c.eax = R32(c.eax * 4 + 0x95F8D4u);  // 003202F0 mov eax, [eax*4+0x95F8D4]
    goto loc_003202FB;  // 003202F7 jmp 0x003202FB
loc_003202F9:
    c.eax = 0u;  // 003202F9 xor eax, eax
loc_003202FB:
    c.ecx = R32(c.esi + 0x3Cu);  // 003202FB mov ecx, [esi+0x3C]
    c.edx = R32(c.esi + 0x38u);  // 003202FE mov edx, [esi+0x38]
    Push(c, c.ebx);  // 00320301 push ebx
    Push(c, c.ebp);  // 00320302 push ebp
    Push(c, c.edi);  // 00320303 push edi
    Push(c, c.ecx);  // 00320304 push ecx
    Push(c, c.edx);  // 00320305 push edx
    c.ecx = c.esp + 0x20u;  // 00320306 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0032030A push ecx
    c.edx = c.esp + 0x28u;  // 0032030B lea edx, [esp+0x28]
    Push(c, c.edx);  // 0032030F push edx
    Push(c, 0x82D6E4u);  // 00320310 push 0x82D6E4
    Push(c, c.eax);  // 00320315 push eax
    CallAt(c, 0x00065F00, 0x0032031B);  // 00320316 call 0x00065F00
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0032031B fild [esp+0x30]
    c.eax = R32(c.esp + 0x30u);  // 0032031F mov eax, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 00320323 add esp, 0x18
    if (int32_t(c.eax) < 0) {  // 00320328 jnl 0x00320330
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0032032A fadd [0x0083EB2C]
    }
    c.eax = R32(c.esi + 0x78u);  // 00320330 mov eax, [esi+0x78]
    FstpF(c, c.esp + 0x14u);  // 00320333 fstp [esp+0x14]
    c.edi = 0u;  // 00320337 xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_0032046F;  // 0032033B jle 0x0032046F
    c.xmm[0] = X86Xmm{};  // 00320341 xorps xmm0, xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00320344 movss [esp+0x28], xmm0
    c.ebp = R32(c.esp + 0x28u);  // 0032034A mov ebp, [esp+0x28]
    c.ebx = 0u;  // 0032034E xor ebx, ebx
loc_00320350:
    c.ecx = R32(c.esi + 0x80u);  // 00320350 mov ecx, [esi+0x80]
    LoadSS(c, 0, R32(c.ebx + c.ecx * 1 + 0x10u));  // 00320356 movss xmm0, dword ptr [ebx+ecx*1+0x10]
    c.edx = R32(c.esi);  // 0032035C mov edx, [esi]
    Push(c, 0x10u);  // 0032035E push 0x10
    c.ecx = c.esi;  // 00320360 mov ecx, esi
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00320362 movss [esp+0x14], xmm0
    CallAt(c, R32(c.edx + 0xD8u), 0x0032036E);  // 00320368 call [edx+0xD8]
    if ((c.eax & 0xFF) != 0) {  // 00320370 jz 0x00320379
        LoadSS(c, 0, R32(c.esi + 0x2Cu));  // 00320372 movss xmm0, dword ptr [esi+0x2C]
        goto loc_003203A8;  // 00320377 jmp 0x003203A8
    }
    c.eax = R32(c.esi);  // 00320379 mov eax, [esi]
    Push(c, 0x20u);  // 0032037B push 0x20
    c.ecx = c.esi;  // 0032037D mov ecx, esi
    CallAt(c, R32(c.eax + 0xD8u), 0x00320385);  // 0032037F call [eax+0xD8]
    ua = (c.eax & 0xFF);
    LoadSS(c, 0, R32(c.esi + 0x2Cu));  // 00320387 movss xmm0, dword ptr [esi+0x2C]
    if (ua != 0) {  // 0032038C jz 0x00320396
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x10u);  // 0032038E subss xmm0, [esp+0x10]
        goto loc_003203A8;  // 00320394 jmp 0x003203A8
    }
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00320396 movss xmm1, dword ptr [esp+0x10]
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB24u);  // 0032039C mulss xmm1, [0x0083EB24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 003203A4 subss xmm0, xmm1
loc_003203A8:
    c.edx = R32(c.esi);  // 003203A8 mov edx, [esi]
    Push(c, 0x40u);  // 003203AA push 0x40
    c.ecx = c.esi;  // 003203AC mov ecx, esi
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 003203AE movss [esp+0x10], xmm0
    CallAt(c, R32(c.edx + 0xD8u), 0x003203BA);  // 003203B4 call [edx+0xD8]
    if ((c.eax & 0xFF) != 0) {  // 003203BC jz 0x003203CE
        c.xmm[0].f[0] = float(int32_t(c.edi));  // 003203BE cvtsi2ss xmm0, edi
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x6Cu);  // 003203C2 mulss xmm0, [esi+0x6C]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x30u);  // 003203C7 addss xmm0, [esi+0x30]
        goto loc_00320434;  // 003203CC jmp 0x00320434
    }
    c.eax = R32(c.esi);  // 003203CE mov eax, [esi]
    Push(c, 0x80u);  // 003203D0 push 0x80
    c.ecx = c.esi;  // 003203D5 mov ecx, esi
    CallAt(c, R32(c.eax + 0xD8u), 0x003203DD);  // 003203D7 call [eax+0xD8]
    if ((c.eax & 0xFF) != 0) {  // 003203DF jz 0x003203FF
        c.edx = R32(c.esi + 0x78u);  // 003203E1 mov edx, [esi+0x78]
        c.ecx = c.edi;  // 003203E4 mov ecx, edi
        c.ecx = c.ecx - c.edx;  // 003203E6 sub ecx, edx
        c.ecx = c.ecx + 1u;  // 003203E8 inc ecx
        c.xmm[0].f[0] = float(int32_t(c.ecx));  // 003203E9 cvtsi2ss xmm0, ecx
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x6Cu);  // 003203ED mulss xmm0, [esi+0x6C]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x30u);  // 003203F2 addss xmm0, [esi+0x30]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 003203F7 subss xmm0, [esp+0x14]
        goto loc_00320434;  // 003203FD jmp 0x00320434
    }
    LoadSS(c, 1, R32(0x83EB24u));  // 003203FF movss xmm1, dword ptr [0x0083EB24]
    c.xmm[2].f[0] = float(int32_t(R32(c.esi + 0x78u)));  // 00320407 cvtsi2ss xmm2, [esi+0x78]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0032040C mulss xmm2, xmm1
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 00320410 cvtsi2ss xmm0, edi
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00320414 addss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00320418 subss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x6Cu);  // 0032041C mulss xmm0, [esi+0x6C]
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 00320421 movss xmm2, dword ptr [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x30u);  // 00320427 addss xmm0, [esi+0x30]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0032042C mulss xmm2, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 00320430 subss xmm0, xmm2
loc_00320434:
    c.edx = R32(c.esi + 0x80u);  // 00320434 mov edx, [esi+0x80]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 0032043A movss xmm1, dword ptr [esp+0x0C]
    c.eax = c.ebx + c.edx * 1 + 0x4u;  // 00320440 lea eax, [ebx+edx*1+0x04]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 00320444 movss [esp+0x20], xmm1
    c.ecx = R32(c.esp + 0x20u);  // 0032044A mov ecx, [esp+0x20]
    W32(c.eax, c.ecx);  // 0032044E mov [eax], ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00320450 movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 00320456 mov edx, [esp+0x24]
    W32(c.eax + 0x4u, c.edx);  // 0032045A mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ebp);  // 0032045D mov [eax+0x08], ebp
    c.eax = R32(c.esi + 0x78u);  // 00320460 mov eax, [esi+0x78]
    c.edi = c.edi + 1u;  // 00320463 inc edi
    c.ebx = c.ebx + 0x20u;  // 00320464 add ebx, 0x20
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_00320350;  // 00320469 jl 0x00320350
loc_0032046F:
    c.eax = R32(c.esi + 0x18u);  // 0032046F mov eax, [esi+0x18]
    if (c.eax == 0x7u) goto loc_00320485;  // 00320475 jz 0x00320485
    if (c.eax == 0x8u) goto loc_00320485;  // 0032047A jz 0x00320485
    c.ecx = R32(c.eax * 4 + 0x95F8D4u);  // 0032047C mov ecx, [eax*4+0x95F8D4]
    goto loc_00320487;  // 00320483 jmp 0x00320487
loc_00320485:
    c.ecx = 0u;  // 00320485 xor ecx, ecx
loc_00320487:
    c.ebp = R32(c.ecx + 0x38u);  // 00320487 mov ebp, [ecx+0x38]
    c.ebx = R32(c.ecx + 0x28u);  // 0032048A mov ebx, [ecx+0x28]
    c.ecx = R32(0x95F8DCu);  // 0032048D mov ecx, [0x0095F8DC]
    c.edi = R32(c.ecx + 0x38u);  // 00320493 mov edi, [ecx+0x38]
    LoadSS(c, 1, R32(0x83EB24u));  // 00320496 movss xmm1, dword ptr [0x0083EB24]
    c.edx = R32(c.ecx + 0x28u);  // 0032049E mov edx, [ecx+0x28]
    c.eax = 0x41u;  // 003204A1 mov eax, 0x41
    c.eax = c.eax - c.ebp;  // 003204A6 sub eax, ebp
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x1Cu));  // 003204A8 imul eax, eax, 0x1C
    c.xmm[2].f[0] = float(int32_t(R32(c.eax + c.ebx * 1 + 0x14u)));  // 003204AB cvtsi2ss xmm2, [eax+ebx*1+0x14]
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + c.ebx * 1 + 0xCu)));  // 003204B1 cvtsi2ss xmm0, [eax+ebx*1+0x0C]
    c.eax = c.eax + c.ebx;  // 003204B7 add eax, ebx
    c.eax = 0x21u;  // 003204B9 mov eax, 0x21
    c.eax = c.eax - c.edi;  // 003204BE sub eax, edi
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x1Cu));  // 003204C0 imul eax, eax, 0x1C
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 003204C3 mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 003204C7 addss xmm0, xmm2
    c.xmm[2].f[0] = float(int32_t(R32(c.eax + c.edx * 1 + 0xCu)));  // 003204CB cvtsi2ss xmm2, [eax+edx*1+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x3Cu);  // 003204D1 mulss xmm0, [esi+0x3C]
    c.eax = c.eax + c.edx;  // 003204D6 add eax, edx
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 003204D8 mulss xmm2, xmm1
    c.xmm[1].f[0] = float(int32_t(R32(c.eax + 0x14u)));  // 003204DC cvtsi2ss xmm1, [eax+0x14]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];  // 003204E1 addss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esi + 0x64u);  // 003204E5 mulss xmm2, [esi+0x64]
    c.edi = Pop(c);  // 003204EA pop edi
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 003204EB subss xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(0x83EB20u);  // 003204EF addss xmm2, [0x0083EB20]
    c.ebp = Pop(c);  // 003204F7 pop ebp
    W32(c.esi + 0x70u, c.xmm[2].u[0]);  // 003204F8 movss [esi+0x70], xmm2
    c.ebx = Pop(c);  // 003204FD pop ebx
    c.esp = c.esp + 0x20u;  // 003204FE add esp, 0x20
    return Ret(c);  // 00320501 ret
}

// UIText_SetWrappedTextString: a text element's string set from the script string given (its +0x134 method, kept with 0x11dd20) and wrapped (0x32b0d0) to the element's width; the scale (+0x38, +0x3c) taken as it is and the line count updated
void UIText_SetWrappedTextString(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0032B760 mov eax, [esp+0x04]
    ua = c.eax;
    Push(c, c.esi);  // 0032B766 push esi
    c.esi = c.ecx;  // 0032B767 mov esi, ecx
    if (ua != 0) {  // 0032B769 jz 0x0032B770
        c.eax = c.eax + 0x6u;  // 0032B76B add eax, 0x06
        goto loc_0032B772;  // 0032B76E jmp 0x0032B772
    }
    c.eax = 0u;  // 0032B770 xor eax, eax
loc_0032B772:
    c.edx = R32(c.esi);  // 0032B772 mov edx, [esi]
    Push(c, c.eax);  // 0032B774 push eax
    c.ecx = c.esi;  // 0032B775 mov ecx, esi
    CallAt(c, R32(c.edx + 0x134u), 0x0032B77D);  // 0032B777 call [edx+0x134]
    Push(c, c.eax);  // 0032B77D push eax
    c.ecx = c.esp + 0xCu;  // 0032B77E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011DD20, 0x0032B787);  // 0032B782 call 0x0011DD20
    c.ecx = R32(c.esp + 0xCu);  // 0032B787 mov ecx, [esp+0x0C]
    LoadSS(c, 0, R32(c.esi + 0x38u));  // 0032B78B movss xmm0, dword ptr [esi+0x38]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0032B790 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x3Cu));  // 0032B796 movss xmm0, dword ptr [esi+0x3C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0032B79B movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0032B7A1 movss xmm0, dword ptr [esp+0x10]
    UcomissLahf(c, c.xmm[0].f[0], F(0x83EB34u));  // 0032B7A7 ucomiss xmm0, [0x0083EB34] / 0032B7AE lahf
    W32(c.esi + 0x74u, c.ecx);  // 0032B7B2 mov [esi+0x74], ecx
    if (((c.eax >> 8) & 0x44u) == 0x40u) goto loc_0032B7C3;  // 0032B7AF test ah, 0x44 / 0032B7B5 jnp 0x0032B7C3
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0032B7B7 movss [esp+0x0C], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0032B7BD movss [esp+0x0C], xmm0
loc_0032B7C3:
    c.eax = R32(c.esp + 0x8u);  // 0032B7C3 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 0032B7C9 jz 0x0032B7D8
        c.edx = uint32_t(R16(c.eax + 0x2u));  // 0032B7CB movzx edx, word ptr [eax+0x02]
        W32(c.esp + 0xCu, c.edx);  // 0032B7CF mov [esp+0x0C], edx
        c.eax = c.eax + 0x6u;  // 0032B7D3 add eax, 0x06
        goto loc_0032B7E2;  // 0032B7D6 jmp 0x0032B7E2
    }
    W32(c.esp + 0xCu, 0x0u);  // 0032B7D8 mov dword ptr [esp+0x0C], 0x00
    c.eax = 0u;  // 0032B7E0 xor eax, eax
loc_0032B7E2:
    Push(c, 0x1u);  // 0032B7E2 push 0x01
    Push(c, c.ecx);  // 0032B7E4 push ecx
    Push(c, c.eax);  // 0032B7E5 push eax
    Push(c, c.esi);  // 0032B7E6 push esi
    CallAt(c, 0x0032B0D0, 0x0032B7EC);  // 0032B7E7 call 0x0032B0D0
    c.ecx = R32(c.esi + 0x7Cu);  // 0032B7EC mov ecx, [esi+0x7C]
    c.edx = c.eax - 0x1u;  // 0032B7EF lea edx, [eax-0x01]
    if (int32_t(c.edx) < int32_t(c.ecx)) {  // 0032B7F4 jnl 0x0032B7FB
        W32(c.esi + 0x78u, c.eax);  // 0032B7F6 mov [esi+0x78], eax
        goto loc_0032B7FE;  // 0032B7F9 jmp 0x0032B7FE
    }
    W32(c.esi + 0x78u, c.ecx);  // 0032B7FB mov [esi+0x78], ecx
loc_0032B7FE:
    c.eax = R32(c.esi + 0x80u);  // 0032B7FE mov eax, [esi+0x80]
    c.eax = c.eax + 0x14u;  // 0032B804 add eax, 0x14
    c.eax = R32(c.eax);  // 0032B807 mov eax, [eax]
    if (c.eax != 0) {  // 0032B80B jz 0x0032B812
        c.eax = c.eax + 0x6u;  // 0032B80D add eax, 0x06
        goto loc_0032B814;  // 0032B810 jmp 0x0032B814
    }
    c.eax = 0u;  // 0032B812 xor eax, eax
loc_0032B814:
    Push(c, c.eax);  // 0032B814 push eax
    c.ecx = c.esi + 0x1Cu;  // 0032B815 lea ecx, [esi+0x1C]
    CallAt(c, 0x0011DD20, 0x0032B81D);  // 0032B818 call 0x0011DD20
    CallAt(c, 0x003202E0, 0x0032B822);  // 0032B81D call 0x003202E0
    c.ecx = c.esp + 0x8u;  // 0032B822 lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x0032B82B);  // 0032B826 call 0x0011D640
    c.esi = Pop(c);  // 0032B82B pop esi
    return Ret(c, 0xC);  // 0032B82C ret 0x0C
}

// Anim_SetBlendWeights: an object's blend weights: the time given (0 when it equals [0x922eac] as an unordered compare says) and the two named values 0xccee5c1 and 0xfeddbea of the object's anim info (0x11db20, 0x11db70, created with 0x11ea10 when missing), each set unless it already holds 0x1c6ce
void Anim_SetBlendWeights(X86Context& c) {
    Push(c, c.ecx);  // 001ABB70 push ecx
    c.eax = R32(c.esp + 0x10u);  // 001ABB71 mov eax, [esp+0x10]
    W32(c.esp, c.eax);  // 001ABB75 mov [esp], eax
    LoadSS(c, 0, R32(c.esp));  // 001ABB78 movss xmm0, dword ptr [esp]
    UcomissLahf(c, c.xmm[0].f[0], F(0x922EACu));  // 001ABB7D ucomiss xmm0, [0x00922EAC] / 001ABB84 lahf
    Push(c, c.esi);  // 001ABB88 push esi
    Push(c, c.edi);  // 001ABB89 push edi
    if (((c.eax >> 8) & 0x44u) != 0x40u) goto loc_001ABB95;  // 001ABB85 test ah, 0x44 / 001ABB8A jp 0x001ABB95
    c.xmm[0] = X86Xmm{};  // 001ABB8C xorps xmm0, xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 001ABB8F movss [esp+0x18], xmm0
loc_001ABB95:
    c.edi = R32(c.esp + 0x14u);  // 001ABB95 mov edi, [esp+0x14]
    Push(c, c.edi);  // 001ABB99 push edi
    CallAt(c, 0x0011DB20, 0x001ABB9F);  // 001ABB9A call 0x0011DB20
    c.esi = c.eax;  // 001ABB9F mov esi, eax
    c.esp = c.esp + 0x4u;  // 001ABBA1 add esp, 0x04
    if (c.esi == 0) {  // 001ABBA6 jnz 0x001ABBAD
        c.esi = 0x922E94u;  // 001ABBA8 mov esi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001ABBAD push 0xCCEE5C1
    c.ecx = c.esi;  // 001ABBB2 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001ABBB9);  // 001ABBB4 call 0x0011DB70
    if (c.eax == 0) {  // 001ABBBB jnz 0x001ABBCF
        c.eax = R32(0x922EB4u);  // 001ABBBD mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001ABBC2 push eax
        Push(c, 0xCCEE5C1u);  // 001ABBC3 push 0xCCEE5C1
        c.ecx = c.esi;  // 001ABBC8 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001ABBCF);  // 001ABBCA call 0x0011EA10
    }
    if (R32(c.eax) == 0x1C6CEu) goto loc_001ABC63;  // 001ABBD5 jz 0x001ABC63
    Push(c, c.edi);  // 001ABBDB push edi
    CallAt(c, 0x0011DB20, 0x001ABBE1);  // 001ABBDC call 0x0011DB20
    c.esi = c.eax;  // 001ABBE1 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001ABBE3 add esp, 0x04
    if (c.esi == 0) {  // 001ABBE8 jnz 0x001ABBEF
        c.esi = 0x922E94u;  // 001ABBEA mov esi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001ABBEF push 0xFEDDBEA
    c.ecx = c.esi;  // 001ABBF4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001ABBFB);  // 001ABBF6 call 0x0011DB70
    if (c.eax == 0) {  // 001ABBFD jnz 0x001ABC11
        c.eax = R32(0x922EC0u);  // 001ABBFF mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001ABC04 push eax
        Push(c, 0xFEDDBEAu);  // 001ABC05 push 0xFEDDBEA
        c.ecx = c.esi;  // 001ABC0A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001ABC11);  // 001ABC0C call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 001ABC11 mov esi, [eax]
    Push(c, c.edi);  // 001ABC13 push edi
    CallAt(c, R32(0x922D30u), 0x001ABC1A);  // 001ABC14 call [0x00922D30]
    c.esp = c.esp + 0x4u;  // 001ABC1A add esp, 0x04
    if (c.eax == 0x36B1A5u) {  // 001ABC22 jnz 0x001ABC28
        c.eax = 0u;  // 001ABC24 xor eax, eax
        goto loc_001ABC3E;  // 001ABC26 jmp 0x001ABC3E
    }
    Push(c, c.ecx);  // 001ABC28 push ecx
    c.eax = c.esp;  // 001ABC29 mov eax, esp
    c.ecx = c.esp + 0x18u;  // 001ABC2B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 001ABC2F push ecx
    W32(c.eax, c.edi);  // 001ABC30 mov [eax], edi
    CallAt(c, 0x001A11C0, 0x001ABC37);  // 001ABC32 call 0x001A11C0
    c.eax = R32(c.esp + 0x1Cu);  // 001ABC37 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 001ABC3B add esp, 0x08
loc_001ABC3E:
    c.edx = R32(c.esp + 0x18u);  // 001ABC3E mov edx, [esp+0x18]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001ABC42 cvtsi2ss xmm0, eax
    W32(c.esp + 0x18u, c.edx);  // 001ABC46 mov [esp+0x18], edx
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x18u);  // 001ABC4A mulss xmm0, [esp+0x18]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 001ABC50 cvttss2si eax, xmm0
    if (int32_t(c.esi) > int32_t(c.eax)) goto loc_001ABC63;  // 001ABC56 jnle 0x001ABC63
    c.eax = R32(c.esp + 0x10u);  // 001ABC58 mov eax, [esp+0x10]
    W8(c.eax, uint8_t(0x1u));  // 001ABC5C mov byte ptr [eax], 0x01
    c.edi = Pop(c);  // 001ABC5F pop edi
    c.esi = Pop(c);  // 001ABC60 pop esi
    c.ecx = Pop(c);  // 001ABC61 pop ecx
    return Ret(c);  // 001ABC62 ret
loc_001ABC63:
    c.eax = R32(c.esp + 0x10u);  // 001ABC63 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 001ABC67 pop edi
    W8(c.eax, uint8_t(0x0u));  // 001ABC68 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001ABC6B pop esi
    c.ecx = Pop(c);  // 001ABC6C pop ecx
    return Ret(c);  // 001ABC6D ret
}

// GScr_EntityGiveWeapon: an entity handle's client (+0x240) given the weapon the name in the second argument names (0x292fe0, 0x2acb00), refused for names over 99999 characters (0x441c0 with 0x832430); its slot and the weapon's fire time compared with the client's (+0x140) and the weapon's ammo set
void GScr_EntityGiveWeapon(X86Context& c) {
    float fa = 0, fb = 0;
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 00306B60 sub esp, 0x0C
    Push(c, c.esi);  // 00306B63 push esi
    c.esi = R32(c.esp + 0x18u);  // 00306B64 mov esi, [esp+0x18]
    c.eax = R32(c.esi);  // 00306B68 mov eax, [esi]
    if (c.eax == 0) goto loc_00306B8F;  // 00306B6C jz 0x00306B8F
    c.eax = c.eax + 0x6u;  // 00306B6E add eax, 0x06
    if (c.eax == 0) goto loc_00306B8F;  // 00306B71 jz 0x00306B8F
    Push(c, 0x1869Fu);  // 00306B73 push 0x1869F
    Push(c, 0x832430u);  // 00306B78 push 0x832430
    Push(c, c.eax);  // 00306B7D push eax
    CallAt(c, 0x000441C0, 0x00306B83);  // 00306B7E call 0x000441C0
    c.esp = c.esp + 0xCu;  // 00306B83 add esp, 0x0C
    if (c.eax != 0) goto loc_00306B8F;  // 00306B88 jnz 0x00306B8F
    c.esi = Pop(c);  // 00306B8A pop esi
    c.esp = c.esp + 0xCu;  // 00306B8B add esp, 0x0C
    return Ret(c);  // 00306B8E ret
loc_00306B8F:
    c.ecx = R32(c.esp + 0x14u);  // 00306B8F mov ecx, [esp+0x14]
    c.eax = c.ecx;  // 00306B93 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00306B95 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.ebx);  // 00306B9F push ebx
    if (int32_t(ua) >= int32_t(ub)) goto loc_00306BC5;  // 00306BA0 jnl 0x00306BC5
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00306BA2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00306BA9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00306BC5;  // 00306BAE jnz 0x00306BC5
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00306BB0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00306BC5;  // 00306BB9 jz 0x00306BC5
    c.ebx = R32(c.eax + 0x240u);  // 00306BBB mov ebx, [eax+0x240]
    if (c.ebx != 0) goto loc_00306BCD;  // 00306BC3 jnz 0x00306BCD
loc_00306BC5:
    c.ebx = Pop(c);  // 00306BC5 pop ebx
    c.eax = 0u;  // 00306BC6 xor eax, eax
    c.esi = Pop(c);  // 00306BC8 pop esi
    c.esp = c.esp + 0xCu;  // 00306BC9 add esp, 0x0C
    return Ret(c);  // 00306BCC ret
loc_00306BCD:
    Push(c, c.edi);  // 00306BCD push edi
    c.edi = R32(c.esi);  // 00306BCE mov edi, [esi]
    if (c.edi == 0) goto loc_00306BEE;  // 00306BD2 jz 0x00306BEE
    c.edx = c.edi + 0x6u;  // 00306BD4 lea edx, [edi+0x06]
    if (c.edx == 0) goto loc_00306BEE;  // 00306BD9 jz 0x00306BEE
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_00306BEE;  // 00306BDE jz 0x00306BEE
    CallAt(c, 0x00292FE0, 0x00306BE5);  // 00306BE0 call 0x00292FE0
    c.esi = c.eax;  // 00306BE5 mov esi, eax
    CallAt(c, 0x002ACB00, 0x00306BEC);  // 00306BE7 call 0x002ACB00
    goto loc_00306BF0;  // 00306BEC jmp 0x00306BF0
loc_00306BEE:
    SetLow8(c.eax, 0u);  // 00306BEE xor al, al
loc_00306BF0:
    c.esi = (c.eax & 0xFF);  // 00306BF0 movzx esi, al
    if (c.esi != 0) goto loc_00306C10;  // 00306BF5 jnz 0x00306C10
    if (c.edi != 0) {  // 00306BF9 jz 0x00306C00
        c.eax = c.edi + 0x6u;  // 00306BFB lea eax, [edi+0x06]
        goto loc_00306C02;  // 00306BFE jmp 0x00306C02
    }
    c.eax = 0u;  // 00306C00 xor eax, eax
loc_00306C02:
    Push(c, c.eax);  // 00306C02 push eax
    Push(c, 0x831E38u);  // 00306C03 push 0x831E38
    CallAt(c, 0x002A93D0, 0x00306C0D);  // 00306C08 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 00306C0D add esp, 0x08
loc_00306C10:
    c.eax = R32(c.esp + 0x24u);  // 00306C10 mov eax, [esp+0x24]
    if (c.eax == R32(0x97A714u)) {  // 00306C1A jnz 0x00306C23
        c.eax = 0x831E28u;  // 00306C1C mov eax, 0x831E28
        goto loc_00306C39;  // 00306C21 jmp 0x00306C39
    }
    c.edi = R32(0x97A774u);  // 00306C23 mov edi, [0x0097A774]
    c.ecx = 0u;  // 00306C29 xor ecx, ecx
    SetLow8(c.ecx, (c.eax != c.edi) ? 1u : 0u);  // 00306C2D setnz cl
    c.ecx = c.ecx - 1u;  // 00306C30 dec ecx
    c.ecx = c.ecx & 0x831E14u;  // 00306C31 and ecx, 0x831E14
    c.eax = c.ecx;  // 00306C37 mov eax, ecx
loc_00306C39:
    c.edi = R32(c.ebx);  // 00306C39 mov edi, [ebx]
    Push(c, c.eax);  // 00306C3B push eax
    Push(c, c.esi);  // 00306C3C push esi
    CallAt(c, 0x00268350, 0x00306C42);  // 00306C3D call 0x00268350
    c.xmm[0] = X86Xmm{};  // 00306C42 xorps xmm0, xmm0
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00306C45 movss xmm1, dword ptr [esp+0x30]
    c.esp = c.esp + 0x8u;  // 00306C4B add esp, 0x08
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];  // 00306C4E ucomiss xmm1, xmm0
    c.edi = c.eax;  // 00306C51 mov edi, eax
    UcomissLahf(c, fa, fb);  // 00306C53 lahf
    if (((c.eax >> 8) & 0x44u) == 0x40u) goto loc_00306D1F;  // 00306C54 test ah, 0x44 / 00306C57 jnp 0x00306D1F
    c.eax = R32(c.ebx);  // 00306C5D mov eax, [ebx]
    LoadSS(c, 1, R32(c.eax + 0x140u));  // 00306C5F movss xmm1, dword ptr [eax+0x140]
    LoadSS(c, 3, R32(c.edi + 0x140u));  // 00306C67 movss xmm3, dword ptr [edi+0x140]
    LoadSS(c, 2, R32(c.eax + 0x144u));  // 00306C6F movss xmm2, dword ptr [eax+0x144]
    LoadSS(c, 0, R32(c.eax + 0xF8u));  // 00306C77 movss xmm0, dword ptr [eax+0xF8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0xE8u);  // 00306C7F subss xmm0, [eax+0xE8]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB24u);  // 00306C87 mulss xmm0, [0x0083EB24]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x148u);  // 00306C8F addss xmm0, [eax+0x148]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 00306C97 subss xmm3, xmm1
    LoadSS(c, 1, R32(c.edi + 0x144u));  // 00306C9B movss xmm1, dword ptr [edi+0x144]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00306CA3 subss xmm1, xmm2
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00306CA7 movss [esp+0x10], xmm1
    LoadSS(c, 1, R32(c.edi + 0x148u));  // 00306CAD movss xmm1, dword ptr [edi+0x148]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00306CB5 subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(0x83EBA8u);  // 00306CB9 addss xmm1, [0x0083EBA8]
    c.esi = c.esp + 0xCu;  // 00306CC1 lea esi, [esp+0x0C]
    W32(c.esp + 0xCu, c.xmm[3].u[0]);  // 00306CC5 movss [esp+0x0C], xmm3
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00306CCB movss [esp+0x14], xmm1
    CallAt(c, 0x00297770, 0x00306CD6);  // 00306CD1 call 0x00297770
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00306CD6 movss xmm0, dword ptr [esp+0x28]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 00306CDC movss xmm1, dword ptr [esp+0x0C]
    c.eax = R32(c.edi + 0x224u);  // 00306CE2 mov eax, [edi+0x224]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00306CE8 mulss xmm1, xmm0
    W32(c.edi + 0x2Cu, c.xmm[1].u[0]);  // 00306CEC movss [edi+0x2C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00306CF1 movss xmm1, dword ptr [esp+0x10]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00306CF7 mulss xmm1, xmm0
    W32(c.edi + 0x30u, c.xmm[1].u[0]);  // 00306CFB movss [edi+0x30], xmm1
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 00306D00 movss xmm1, dword ptr [esp+0x14]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00306D06 mulss xmm1, xmm0
    W32(c.edi + 0x34u, c.xmm[1].u[0]);  // 00306D0A movss [edi+0x34], xmm1
    c.edx = R32(0x98540Cu);  // 00306D0F mov edx, [0x0098540C]
    W32(c.edi + 0x18u, c.edx);  // 00306D15 mov [edi+0x18], edx
    c.edi = Pop(c);  // 00306D18 pop edi
    c.ebx = Pop(c);  // 00306D19 pop ebx
    c.esi = Pop(c);  // 00306D1A pop esi
    c.esp = c.esp + 0xCu;  // 00306D1B add esp, 0x0C
    return Ret(c);  // 00306D1E ret
loc_00306D1F:
    W32(c.edi + 0x34u, c.xmm[0].u[0]);  // 00306D1F movss [edi+0x34], xmm0
    W32(c.edi + 0x30u, c.xmm[0].u[0]);  // 00306D24 movss [edi+0x30], xmm0
    W32(c.edi + 0x2Cu, c.xmm[0].u[0]);  // 00306D29 movss [edi+0x2C], xmm0
    c.eax = R32(0x98540Cu);  // 00306D2E mov eax, [0x0098540C]
    W32(c.edi + 0x18u, c.eax);  // 00306D33 mov [edi+0x18], eax
    c.eax = R32(c.edi + 0x224u);  // 00306D36 mov eax, [edi+0x224]
    c.edi = Pop(c);  // 00306D3C pop edi
    c.ebx = Pop(c);  // 00306D3D pop ebx
    c.esi = Pop(c);  // 00306D3E pop esi
    c.esp = c.esp + 0xCu;  // 00306D3F add esp, 0x0C
    return Ret(c);  // 00306D42 ret
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(001ABB70) { Anim_SetBlendWeights(ctx); }
DECOMP_FUNC(002F72D0) { GScr_SetWeaponClipAmmo(ctx); }
DECOMP_FUNC(002FCF80) { GScr_IsTargetVisibleToTeam(ctx); }
DECOMP_FUNC(002FEFF0) { GScr_GetAnimTime(ctx); }
DECOMP_FUNC(002FF500) { GScr_GetNodeTypeAt(ctx); }
DECOMP_FUNC(002FF680) { GScr_GetEntArrayByTeamMask(ctx); }
DECOMP_FUNC(002FFD40) { GScr_GetActorSpeed(ctx); }
DECOMP_FUNC(002FFE40) { GScr_SetActorGoalNode(ctx); }
DECOMP_FUNC(002FFF10) { GScr_SetActorGoalPos(ctx); }
DECOMP_FUNC(00300630) { GScr_SetObjectiveState(ctx); }
DECOMP_FUNC(00301860) { GScr_GetAnimLength(ctx); }
DECOMP_FUNC(00302C90) { GScr_HudElemMoveOverTime(ctx); }
DECOMP_FUNC(00302EE0) { GScr_HudElemScaleOverTime(ctx); }
DECOMP_FUNC(00306B60) { GScr_EntityGiveWeapon(ctx); }
DECOMP_FUNC(00307460) { GScr_EntityPlayAnimNotify(ctx); }
DECOMP_FUNC(0030F950) { UIText_GetWidth(ctx); }
DECOMP_FUNC(003185E0) { HudCompCompass_SetPoints(ctx); }
DECOMP_FUNC(003202E0) { UIText_LayoutLines(ctx); }
DECOMP_FUNC(00321090) { UIText_GetLineHeight(ctx); }
DECOMP_FUNC(0032B760) { UIText_SetWrappedTextString(ctx); }
DECOMP_FUNC(0032CD60) { HudCompAmmo_UpdateGrenades(ctx); }
