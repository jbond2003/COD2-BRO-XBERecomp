// script / KASSPASS mission section, agent 1 round 69: kasspass level script functions (one per code shape; the functions of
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

// BroLvl_kasserine_pass_Event3TigerBattleGoals (00500340): the texts targetname, e3_tiger_battle_allied_goals, allies; calls ScriptString_FromText, ScriptString_Release, ScrArray_AppendEntityList, DynArray_Resize, CRT_ftol2, DynArray_ReserveInt0_PROLOGUE, Scr_StartThread_ent_b_u_ORAN, Scr_Free; the script interface's 0x9221CC, 0x922AB8, 0x9223D0, 0x922210, 0x922B20, 0x92226C, 0x92222C, 0x922D08, 0x922D20, 0x922D0C, 0x922D24, 0x922688, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_kasserine_pass_Event3TigerBattleGoals(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00500340 push 0xFFFFFFFF
    Push(c, 0x34712Cu);  // 00500342 push 0x34712C
    c.eax = R32(c.fs_base);  // 00500347 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050034D push eax
    W32(c.fs_base, c.esp);  // 0050034E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x54u;  // 00500355 sub esp, 0x54
    Push(c, c.ebx);  // 00500358 push ebx
    Push(c, c.ebp);  // 00500359 push ebp
    Push(c, c.esi);  // 0050035A push esi
    Push(c, c.edi);  // 0050035B push edi
    LoadSS(c, 0, R32(0x7F71FCu));  // 0050035C movss xmm0, dword ptr [0x007F71FC]
    c.ebp = 0u;  // 00500364 xor ebp, ebp
    W32(c.esp + 0x6Cu, c.ebp);  // 00500366 mov [esp+0x6C], ebp
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0050036A movss [esp+0x1C], xmm0
    W32(c.esp + 0x28u, c.ebp);  // 00500370 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 00500374 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 00500378 mov [esp+0x30], ebp
    Push(c, 0x82DDA8u);  // 0050037C push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00500381 lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 00500385 mov byte ptr [esp+0x70], 0x01
    CallAt(c, 0x0011EB50, 0x0050038F);  // 0050038A call 0x0011EB50
    Push(c, c.ebp);  // 0050038F push ebp
    Push(c, c.ebp);  // 00500390 push ebp
    c.eax = c.esp + 0x1Cu;  // 00500391 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00500395 push eax
    c.ecx = c.esp + 0x84u;  // 00500396 lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 0050039D push ecx
    W8(c.esp + 0x7Cu, uint8_t(0x2u));  // 0050039E mov byte ptr [esp+0x7C], 0x02
    CallAt(c, R32(0x9221CCu), 0x005003A9);  // 005003A3 call [0x009221CC]
    c.esi = c.eax;  // 005003A9 mov esi, eax
    c.esp = c.esp + 0x10u;  // 005003AB add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005003B1 lea ecx, [esp+0x14]
    if (c.esi == 0xFFFFFFFFu) c.esi = c.ebp;  // 005003B5 cmovz esi, ebp (flags of 005003AE cmp esi, 0xFFFFFFFF)
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 005003B8 mov byte ptr [esp+0x6C], 0x01
    CallAt(c, 0x0011D640, 0x005003C2);  // 005003BD call 0x0011D640
    W32(c.esp + 0x34u, c.ebp);  // 005003C2 mov [esp+0x34], ebp
    W32(c.esp + 0x38u, c.ebp);  // 005003C6 mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 005003CA mov [esp+0x3C], ebp
    c.edx = c.esp + 0x4Cu;  // 005003CE lea edx, [esp+0x4C]
    Push(c, c.esi);  // 005003D2 push esi
    SetLow8(c.ebx, 0x3u);  // 005003D3 mov bl, 0x03
    Push(c, c.edx);  // 005003D5 push edx
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 005003D6 mov byte ptr [esp+0x74], bl
    CallAt(c, R32(0x922AB8u), 0x005003E0);  // 005003DA call [0x00922AB8]
    c.ecx = R32(c.eax);  // 005003E0 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 005003E2 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 005003E6 mov edx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 005003E9 add esp, 0x08
    W32(c.esp + 0x44u, c.edx);  // 005003EC mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 005003F0 mov eax, [eax+0x08]
    Push(c, 0x82DDA8u);  // 005003F3 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 005003F8 lea ecx, [esp+0x1C]
    W32(c.esp + 0x4Cu, c.eax);  // 005003FC mov [esp+0x4C], eax
    CallAt(c, 0x0011EB50, 0x00500405);  // 00500400 call 0x0011EB50
    Push(c, 0x800BD4u);  // 00500405 push 0x800BD4
    c.ecx = c.esp + 0x18u;  // 0050040A lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x4u));  // 0050040E mov byte ptr [esp+0x70], 0x04
    CallAt(c, 0x0011EB50, 0x00500418);  // 00500413 call 0x0011EB50
    c.ecx = c.esp + 0x34u;  // 00500418 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0050041C push ecx
    c.edx = c.esp + 0x1Cu;  // 0050041D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00500421 push edx
    c.eax = c.esp + 0x1Cu;  // 00500422 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00500426 push eax
    W8(c.esp + 0x78u, uint8_t(0x5u));  // 00500427 mov byte ptr [esp+0x78], 0x05
    CallAt(c, 0x0011F1B0, 0x00500431);  // 0050042C call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 00500431 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00500434 lea ecx, [esp+0x14]
    W8(c.esp + 0x6Cu, uint8_t(0x4u));  // 00500438 mov byte ptr [esp+0x6C], 0x04
    CallAt(c, 0x0011D640, 0x00500442);  // 0050043D call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00500442 lea ecx, [esp+0x18]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 00500446 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x0050044F);  // 0050044A call 0x0011D640
    Push(c, 0x832084u);  // 0050044F push 0x832084
    c.ecx = c.esp + 0x1Cu;  // 00500454 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0050045D);  // 00500458 call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 0050045D lea ecx, [esp+0x18]
    W8(c.esp + 0x6Cu, uint8_t(0x6u));  // 00500461 mov byte ptr [esp+0x6C], 0x06
    Push(c, c.ecx);  // 00500466 push ecx
    c.edx = c.esp + 0x2Cu;  // 00500467 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0050046B push edx
    CallAt(c, R32(0x9223D0u), 0x00500472);  // 0050046C call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00500472 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00500475 lea ecx, [esp+0x18]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 00500479 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x00500482);  // 0050047D call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 00500482 mov ecx, [esp+0x30]
    c.eax = 0u;  // 00500486 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0050048A setnle al
    if (c.eax == c.ebp) goto loc_005007F8;  // 0050048F jz 0x005007F8
    c.edi = 0u;  // 00500495 xor edi, edi
    c.esi = 0x1u;  // 00500497 mov esi, 0x01
    c.esp = c.esp;  // 0050049C lea esp, [esp]
loc_005004A0:
    c.ebx = c.esi - 0x1u;  // 005004A0 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 005004A5 jnb 0x005004AF
        c.eax = R32(c.esp + 0x28u);  // 005004A7 mov eax, [esp+0x28]
        c.eax = c.eax + c.edi;  // 005004AB add eax, edi
        goto loc_005004C4;  // 005004AD jmp 0x005004C4
    }
    c.ecx = c.esi + 0x3u;  // 005004AF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005004B2 push ecx
    Push(c, c.esi);  // 005004B3 push esi
    c.ecx = c.esp + 0x30u;  // 005004B4 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x005004BD);  // 005004B8 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 005004BD mov edx, [esp+0x28]
    c.eax = c.edi + c.edx * 1;  // 005004C1 lea eax, [edi+edx*1]
loc_005004C4:
    c.eax = R32(c.eax);  // 005004C4 mov eax, [eax]
    Push(c, c.eax);  // 005004C6 push eax
    CallAt(c, R32(0x922210u), 0x005004CD);  // 005004C7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005004CD add esp, 0x04
    if (c.eax == 0) goto loc_005007DC;  // 005004D2 jz 0x005007DC
    if (c.ebx < R32(c.esp + 0x30u)) {  // 005004DC jnb 0x005004E6
        c.eax = R32(c.esp + 0x28u);  // 005004DE mov eax, [esp+0x28]
        c.eax = c.eax + c.edi;  // 005004E2 add eax, edi
        goto loc_005004FB;  // 005004E4 jmp 0x005004FB
    }
    c.ecx = c.esi + 0x3u;  // 005004E6 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005004E9 push ecx
    Push(c, c.esi);  // 005004EA push esi
    c.ecx = c.esp + 0x30u;  // 005004EB lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x005004F4);  // 005004EF call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 005004F4 mov edx, [esp+0x28]
    c.eax = c.edi + c.edx * 1;  // 005004F8 lea eax, [edi+edx*1]
loc_005004FB:
    c.eax = R32(c.eax);  // 005004FB mov eax, [eax]
    Push(c, c.eax);  // 005004FD push eax
    c.ecx = c.esp + 0x5Cu;  // 005004FE lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00500502 push ecx
    CallAt(c, R32(0x922B20u), 0x00500509);  // 00500503 call [0x00922B20]
    c.edx = R32(c.eax);  // 00500509 mov edx, [eax]
    W32(c.esp + 0x54u, c.edx);  // 0050050B mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 0050050F mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 00500512 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 00500516 mov edx, [eax+0x08]
    c.eax = c.esp + 0x48u;  // 00500519 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0050051D push eax
    c.ecx = c.esp + 0x58u;  // 0050051E lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00500522 push ecx
    W32(c.esp + 0x64u, c.edx);  // 00500523 mov [esp+0x64], edx
    CallAt(c, R32(0x92226Cu), 0x0050052D);  // 00500527 call [0x0092226C]
    c.edx = R32(c.esp + 0x2Cu);  // 0050052D mov edx, [esp+0x2C]
    FstpF(c, c.esp + 0x28u);  // 00500531 fstp [esp+0x28]
    c.eax = R32(c.esp + 0x28u);  // 00500535 mov eax, [esp+0x28]
    W32(c.esp + 0x24u, c.edx);  // 00500539 mov [esp+0x24], edx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0050053D movss xmm0, dword ptr [esp+0x24]
    c.esp = c.esp + 0x10u;  // 00500543 add esp, 0x10
    W32(c.esp + 0x20u, c.eax);  // 00500546 mov [esp+0x20], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x20u)) {  // 0050054F jbe 0x00500558
        c.eax = 0x1u;  // 00500551 mov eax, 0x01
        goto loc_0050055A;  // 00500556 jmp 0x0050055A
    }
    c.eax = 0u;  // 00500558 xor eax, eax
loc_0050055A:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0050055A cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00500565 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_005007DC;  // 00500569 jnp 0x005007DC
    c.ecx = R32(c.esp + 0x3Cu);  // 0050056F mov ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00500573 push ecx
    CallAt(c, R32(0x92222Cu), 0x0050057A);  // 00500574 call [0x0092222C]
    c.ebp = c.eax;  // 0050057A mov ebp, eax
    c.eax = R32(c.esp + 0x34u);  // 0050057C mov eax, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 00500580 add esp, 0x04
    if (c.ebx < c.eax) {  // 00500585 jnb 0x00500590
        c.edx = R32(c.esp + 0x28u);  // 00500587 mov edx, [esp+0x28]
        c.eax = c.edi + c.edx * 1;  // 0050058B lea eax, [edi+edx*1]
        goto loc_005005A5;  // 0050058E jmp 0x005005A5
    }
    c.eax = c.esi + 0x3u;  // 00500590 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00500593 push eax
    Push(c, c.esi);  // 00500594 push esi
    c.ecx = c.esp + 0x30u;  // 00500595 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0050059E);  // 00500599 call 0x00015A90
    c.ecx = R32(c.esp + 0x28u);  // 0050059E mov ecx, [esp+0x28]
    c.eax = c.edi + c.ecx * 1;  // 005005A2 lea eax, [edi+ecx*1]
loc_005005A5:
    c.edx = R32(c.eax);  // 005005A5 mov edx, [eax]
    Push(c, c.edx);  // 005005A7 push edx
    CallAt(c, R32(0x922D08u), 0x005005AE);  // 005005A8 call [0x00922D08]
    c.esp = c.esp + 0x4u;  // 005005AE add esp, 0x04
    CallAt(c, 0x001F0BF4, 0x005005B6);  // 005005B1 call 0x001F0BF4
    W32(c.esp + 0x20u, c.eax);  // 005005B6 mov [esp+0x20], eax
    if (c.ebx < R32(c.esp + 0x30u)) {  // 005005BE jnb 0x005005C8
        c.eax = R32(c.esp + 0x28u);  // 005005C0 mov eax, [esp+0x28]
        c.eax = c.eax + c.edi;  // 005005C4 add eax, edi
        goto loc_005005DD;  // 005005C6 jmp 0x005005DD
    }
    c.ecx = c.esi + 0x3u;  // 005005C8 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005005CB push ecx
    Push(c, c.esi);  // 005005CC push esi
    c.ecx = c.esp + 0x30u;  // 005005CD lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x005005D6);  // 005005D1 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 005005D6 mov edx, [esp+0x28]
    c.eax = c.edi + c.edx * 1;  // 005005DA lea eax, [edi+edx*1]
loc_005005DD:
    c.eax = R32(c.eax);  // 005005DD mov eax, [eax]
    Push(c, c.eax);  // 005005DF push eax
    CallAt(c, R32(0x922D20u), 0x005005E6);  // 005005E0 call [0x00922D20]
    c.ecx = R32(c.esp + 0x34u);  // 005005E6 mov ecx, [esp+0x34]
    c.ebx = c.eax;  // 005005EA mov ebx, eax
    c.eax = c.esi - 0x1u;  // 005005EC lea eax, [esi-0x01]
    c.esp = c.esp + 0x4u;  // 005005EF add esp, 0x04
    if (c.eax < c.ecx) {  // 005005F4 jnb 0x005005FF
        c.ecx = R32(c.esp + 0x28u);  // 005005F6 mov ecx, [esp+0x28]
        c.eax = c.edi + c.ecx * 1;  // 005005FA lea eax, [edi+ecx*1]
        goto loc_00500613;  // 005005FD jmp 0x00500613
    }
    c.edx = c.esi + 0x3u;  // 005005FF lea edx, [esi+0x03]
    Push(c, c.edx);  // 00500602 push edx
    Push(c, c.esi);  // 00500603 push esi
    c.ecx = c.esp + 0x30u;  // 00500604 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0050060D);  // 00500608 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 0050060D mov eax, [esp+0x28]
    c.eax = c.eax + c.edi;  // 00500611 add eax, edi
loc_00500613:
    c.ecx = R32(c.eax);  // 00500613 mov ecx, [eax]
    Push(c, 0x47C35000u);  // 00500615 push 0x47C35000
    Push(c, c.ecx);  // 0050061A push ecx
    CallAt(c, R32(0x922D0Cu), 0x00500621);  // 0050061B call [0x00922D0C]
    c.ecx = R32(c.esp + 0x38u);  // 00500621 mov ecx, [esp+0x38]
    c.eax = c.esi - 0x1u;  // 00500625 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 00500628 add esp, 0x08
    if (c.eax < c.ecx) {  // 0050062D jnb 0x00500638
        c.edx = R32(c.esp + 0x28u);  // 0050062F mov edx, [esp+0x28]
        c.eax = c.edi + c.edx * 1;  // 00500633 lea eax, [edi+edx*1]
        goto loc_0050064D;  // 00500636 jmp 0x0050064D
    }
    c.eax = c.esi + 0x3u;  // 00500638 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0050063B push eax
    Push(c, c.esi);  // 0050063C push esi
    c.ecx = c.esp + 0x30u;  // 0050063D lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00500646);  // 00500641 call 0x00015A90
    c.ecx = R32(c.esp + 0x28u);  // 00500646 mov ecx, [esp+0x28]
    c.eax = c.edi + c.ecx * 1;  // 0050064A lea eax, [edi+ecx*1]
loc_0050064D:
    c.edx = R32(c.eax);  // 0050064D mov edx, [eax]
    Push(c, 0x0u);  // 0050064F push 0x00
    Push(c, c.edx);  // 00500651 push edx
    CallAt(c, R32(0x922D24u), 0x00500658);  // 00500652 call [0x00922D24]
    c.eax = R32(c.esp + 0x44u);  // 00500658 mov eax, [esp+0x44]
    c.esp = c.esp + 0x8u;  // 0050065C add esp, 0x08
    if (c.ebp >= c.eax) {  // 00500661 jb 0x00500674
        c.ecx = c.ebp + 0x4u;  // 00500663 lea ecx, [ebp+0x04]
        Push(c, c.ecx);  // 00500666 push ecx
        c.edx = c.ebp + 0x1u;  // 00500667 lea edx, [ebp+0x01]
        Push(c, c.edx);  // 0050066A push edx
        c.ecx = c.esp + 0x3Cu;  // 0050066B lea ecx, [esp+0x3C]
        CallAt(c, 0x0045D480, 0x00500674);  // 0050066F call 0x0045D480
    }
    c.eax = R32(c.esp + 0x34u);  // 00500674 mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x30u);  // 00500678 mov ecx, [esp+0x30]
    c.ebp = c.eax + c.ebp * 4;  // 0050067C lea ebp, [eax+ebp*4]
    c.eax = c.esi - 0x1u;  // 0050067F lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 00500684 jnb 0x0050068F
        c.ecx = R32(c.esp + 0x28u);  // 00500686 mov ecx, [esp+0x28]
        c.eax = c.edi + c.ecx * 1;  // 0050068A lea eax, [edi+ecx*1]
        goto loc_005006A3;  // 0050068D jmp 0x005006A3
    }
    c.edx = c.esi + 0x3u;  // 0050068F lea edx, [esi+0x03]
    Push(c, c.edx);  // 00500692 push edx
    Push(c, c.esi);  // 00500693 push esi
    c.ecx = c.esp + 0x30u;  // 00500694 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0050069D);  // 00500698 call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 0050069D mov eax, [esp+0x28]
    c.eax = c.eax + c.edi;  // 005006A1 add eax, edi
loc_005006A3:
    c.eax = R32(c.eax);  // 005006A3 mov eax, [eax]
    Push(c, c.ebp);  // 005006A5 push ebp
    Push(c, c.eax);  // 005006A6 push eax
    CallAt(c, R32(0x922688u), 0x005006AD);  // 005006A7 call [0x00922688]
    c.ecx = R32(c.esp + 0x38u);  // 005006AD mov ecx, [esp+0x38]
    c.eax = c.esi - 0x1u;  // 005006B1 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 005006B4 add esp, 0x08
    if (c.eax < c.ecx) {  // 005006B9 jnb 0x005006C4
        c.ecx = R32(c.esp + 0x28u);  // 005006BB mov ecx, [esp+0x28]
        c.eax = c.edi + c.ecx * 1;  // 005006BF lea eax, [edi+ecx*1]
        goto loc_005006D8;  // 005006C2 jmp 0x005006D8
    }
    c.edx = c.esi + 0x3u;  // 005006C4 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005006C7 push edx
    Push(c, c.esi);  // 005006C8 push esi
    c.ecx = c.esp + 0x30u;  // 005006C9 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x005006D2);  // 005006CD call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 005006D2 mov eax, [esp+0x28]
    c.eax = c.eax + c.edi;  // 005006D6 add eax, edi
loc_005006D8:
    c.ebp = R32(c.eax);  // 005006D8 mov ebp, [eax]
    Push(c, 0x14u);  // 005006DA push 0x14
    CallAt(c, R32(0x922928u), 0x005006E2);  // 005006DC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005006E2 add esp, 0x04
    if (c.eax != 0) {  // 005006E7 jz 0x00500705
        c.ecx = R32(c.esp + 0x20u);  // 005006E9 mov ecx, [esp+0x20]
        W32(c.eax, 0x7FFB9Cu);  // 005006ED mov dword ptr [eax], 0x7FFB9C
        W32(c.eax + 0x4u, 0x4F07E0u);  // 005006F3 mov dword ptr [eax+0x04], 0x4F07E0
        W32(c.eax + 0x8u, c.ebp);  // 005006FA mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.ecx);  // 005006FD mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.ebx);  // 00500700 mov [eax+0x10], ebx
        goto loc_00500707;  // 00500703 jmp 0x00500707
    }
    c.eax = 0u;  // 00500705 xor eax, eax
loc_00500707:
    Push(c, 0x0u);  // 00500707 push 0x00
    Push(c, c.eax);  // 00500709 push eax
    Push(c, c.ebp);  // 0050070A push ebp
    Push(c, 0x0u);  // 0050070B push 0x00
    Push(c, 0x0u);  // 0050070D push 0x00
    Push(c, 0x0u);  // 0050070F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00500717);  // 00500711 call [0x0092216C]
    c.eax = R32(c.esp + 0x48u);  // 00500717 mov eax, [esp+0x48]
    c.ebx = c.esi - 0x1u;  // 0050071B lea ebx, [esi-0x01]
    c.esp = c.esp + 0x18u;  // 0050071E add esp, 0x18
    if (c.ebx < c.eax) {  // 00500723 jnb 0x0050072E
        c.edx = R32(c.esp + 0x28u);  // 00500725 mov edx, [esp+0x28]
        c.eax = c.edi + c.edx * 1;  // 00500729 lea eax, [edi+edx*1]
        goto loc_00500743;  // 0050072C jmp 0x00500743
    }
    c.eax = c.esi + 0x3u;  // 0050072E lea eax, [esi+0x03]
    Push(c, c.eax);  // 00500731 push eax
    Push(c, c.esi);  // 00500732 push esi
    c.ecx = c.esp + 0x30u;  // 00500733 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0050073C);  // 00500737 call 0x00015A90
    c.ecx = R32(c.esp + 0x28u);  // 0050073C mov ecx, [esp+0x28]
    c.eax = c.edi + c.ecx * 1;  // 00500740 lea eax, [edi+ecx*1]
loc_00500743:
    c.edx = R32(0x921DBCu);  // 00500743 mov edx, [0x00921DBC]
    c.ecx = R32(c.eax);  // 00500749 mov ecx, [eax]
    if (c.ecx == R32(c.edx + 0x974u)) goto loc_005007DA;  // 00500751 jz 0x005007DA
    if (c.ebx >= R32(c.esp + 0x30u)) {  // 0050075B jb 0x00500772
        c.eax = c.esi + 0x3u;  // 0050075D lea eax, [esi+0x03]
        Push(c, c.eax);  // 00500760 push eax
        Push(c, c.esi);  // 00500761 push esi
        c.ecx = c.esp + 0x30u;  // 00500762 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0050076B);  // 00500766 call 0x00015A90
        c.ecx = R32(c.esp + 0x28u);  // 0050076B mov ecx, [esp+0x28]
        c.eax = c.edi + c.ecx * 1;  // 0050076F lea eax, [edi+ecx*1]
    }
    c.edx = R32(0x921DBCu);  // 00500772 mov edx, [0x00921DBC]
    c.ecx = R32(c.eax);  // 00500778 mov ecx, [eax]
    if (c.ecx == R32(c.edx + 0x880u)) goto loc_005007DA;  // 00500780 jz 0x005007DA
    ua = c.ebx; ub = R32(c.esp + 0x30u);
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00500786 movss xmm0, dword ptr [0x0083EC9C]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0050078E movss [esp+0x24], xmm0
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 00500794 mov byte ptr [esp+0x13], 0x01
    if (ua >= ub) {  // 00500799 jb 0x005007B0
        c.eax = c.esi + 0x3u;  // 0050079B lea eax, [esi+0x03]
        Push(c, c.eax);  // 0050079E push eax
        Push(c, c.esi);  // 0050079F push esi
        c.ecx = c.esp + 0x30u;  // 005007A0 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x005007A9);  // 005007A4 call 0x00015A90
        c.ecx = R32(c.esp + 0x28u);  // 005007A9 mov ecx, [esp+0x28]
        c.eax = c.edi + c.ecx * 1;  // 005007AD lea eax, [edi+ecx*1]
    }
    c.edx = c.esp + 0x24u;  // 005007B0 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005007B4 push edx
    c.edx = R32(c.eax);  // 005007B5 mov edx, [eax]
    c.ecx = c.esp + 0x17u;  // 005007B7 lea ecx, [esp+0x17]
    Push(c, c.ecx);  // 005007BB push ecx
    Push(c, c.ecx);  // 005007BC push ecx
    c.ecx = c.esp;  // 005007BD mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005007BF mov [esp+0x2C], esp
    Push(c, 0x4F4250u);  // 005007C3 push 0x4F4250
    Push(c, 0x0u);  // 005007C8 push 0x00
    Push(c, 0x0u);  // 005007CA push 0x00
    Push(c, 0x0u);  // 005007CC push 0x00
    Push(c, 0x0u);  // 005007CE push 0x00
    W32(c.ecx, c.edx);  // 005007D0 mov [ecx], edx
    CallAt(c, 0x004B0B70, 0x005007D7);  // 005007D2 call 0x004B0B70
    c.esp = c.esp + 0x20u;  // 005007D7 add esp, 0x20
loc_005007DA:
    c.ebp = 0u;  // 005007DA xor ebp, ebp
loc_005007DC:
    c.ecx = R32(c.esp + 0x30u);  // 005007DC mov ecx, [esp+0x30]
    c.esi = c.esi + 1u;  // 005007E0 inc esi
    c.edx = 0u;  // 005007E1 xor edx, edx
    c.eax = c.esi - 0x1u;  // 005007E3 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005007E6 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005007EB setl dl
    c.eax = c.edx;  // 005007EE mov eax, edx
    if (c.eax != c.ebp) goto loc_005004A0;  // 005007F2 jnz 0x005004A0
loc_005007F8:
    c.eax = R32(c.esp + 0x34u);  // 005007F8 mov eax, [esp+0x34]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 005007FE mov byte ptr [esp+0x6C], 0x01
    if (ua != ub) {  // 00500803 jz 0x0050080E
        Push(c, c.eax);  // 00500805 push eax
        CallAt(c, 0x002F5E10, 0x0050080B);  // 00500806 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0050080B add esp, 0x04
    }
    c.eax = R32(c.esp + 0x28u);  // 0050080E mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 00500814 mov byte ptr [esp+0x6C], 0x00
    if (ua != ub) {  // 00500819 jz 0x00500824
        Push(c, c.eax);  // 0050081B push eax
        CallAt(c, 0x002F5E10, 0x00500821);  // 0050081C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00500821 add esp, 0x04
    }
    c.ecx = c.esp + 0x78u;  // 00500824 lea ecx, [esp+0x78]
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 00500828 mov dword ptr [esp+0x6C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00500835);  // 00500830 call 0x0011D640
    c.ecx = R32(c.esp + 0x64u);  // 00500835 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 00500839 pop edi
    c.esi = Pop(c);  // 0050083A pop esi
    c.ebp = Pop(c);  // 0050083B pop ebp
    W32(c.fs_base, c.ecx);  // 0050083C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00500843 pop ebx
    c.esp = c.esp + 0x60u;  // 00500844 add esp, 0x60
    return Ret(c);  // 00500847 ret
}

// BroLvl_kasserine_pass_AxisSpawnThread (0050A2E0): the texts axis; calls ScrHandle_GetString2C28, ScriptString_Release, ScrHandle_GetString2B48, ScrField_h0c4d3fa0_IsDefined, ScrField_h0c4d3fa0, ScriptString_FromText, DynArray_Resize, ScrVec_Call22B20, BroLvl_prologue_DynArray_At_Resize, Scr_StartThread_ent_vec_f_KASSPASS, Scr_AddThreadImport, Scr_Free; the script interface's 0x9229DC, 0x9221C4, 0x922214, 0x922B20, 0x92221C, 0x92226C, 0x9223D0, 0x922210, 0x92222C; a loop; an SEH frame
void BroLvl_kasserine_pass_AxisSpawnThread(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0050A2E0 push 0xFFFFFFFF
    Push(c, 0x347A43u);  // 0050A2E2 push 0x347A43
    c.eax = R32(c.fs_base);  // 0050A2E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050A2ED push eax
    W32(c.fs_base, c.esp);  // 0050A2EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 0050A2F5 sub esp, 0x60
    Push(c, c.ebx);  // 0050A2F8 push ebx
    Push(c, c.ebp);  // 0050A2F9 push ebp
    Push(c, c.esi);  // 0050A2FA push esi
    Push(c, c.edi);  // 0050A2FB push edi
    c.edi = 0u;  // 0050A2FC xor edi, edi
    W32(c.esp + 0x28u, c.edi);  // 0050A2FE mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 0050A302 mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 0050A306 mov [esp+0x30], edi
    LoadSS(c, 0, R32(0x83EE84u));  // 0050A30A movss xmm0, dword ptr [0x0083EE84]
    c.eax = c.esp + 0x20u;  // 0050A312 lea eax, [esp+0x20]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0050A316 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0050A31C movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0050A324 push eax
    c.ecx = c.esp + 0x84u;  // 0050A325 lea ecx, [esp+0x84]
    W32(c.esp + 0x7Cu, c.edi);  // 0050A32C mov [esp+0x7C], edi
    W32(c.esp + 0x1Cu, c.edi);  // 0050A330 mov [esp+0x1C], edi
    c.esi = 0u;  // 0050A334 xor esi, esi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0050A336 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0050A33C movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0050A342 movss [esp+0x40], xmm0
    CallAt(c, 0x0011A0D0, 0x0050A34D);  // 0050A348 call 0x0011A0D0
    ua = R32(c.eax); ub = c.edi;
    c.ecx = c.esp + 0x20u;  // 0050A34F lea ecx, [esp+0x20]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0050A353 setnz bl
    CallAt(c, 0x0011D640, 0x0050A35B);  // 0050A356 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0050A3A0;  // 0050A35D jz 0x0050A3A0
    c.ecx = c.esp + 0x20u;  // 0050A35F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0050A363 push ecx
    c.ecx = c.esp + 0x84u;  // 0050A364 lea ecx, [esp+0x84]
    CallAt(c, 0x0011A0D0, 0x0050A370);  // 0050A36B call 0x0011A0D0
    c.eax = R32(c.eax);  // 0050A370 mov eax, [eax]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 0050A374 mov byte ptr [esp+0x78], 0x01
    if (ua != ub) {  // 0050A379 jz 0x0050A380
        c.eax = c.eax + 0x6u;  // 0050A37B add eax, 0x06
        goto loc_0050A382;  // 0050A37E jmp 0x0050A382
    }
    c.eax = 0u;  // 0050A380 xor eax, eax
loc_0050A382:
    Push(c, c.eax);  // 0050A382 push eax
    CallAt(c, R32(0x9229DCu), 0x0050A389);  // 0050A383 call [0x009229DC]
    FstpF(c, c.esp + 0x20u);  // 0050A389 fstp [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0050A38D add esp, 0x04
    c.ecx = c.esp + 0x20u;  // 0050A390 lea ecx, [esp+0x20]
    W8(c.esp + 0x78u, uint8_t(0x0u));  // 0050A394 mov byte ptr [esp+0x78], 0x00
    CallAt(c, 0x0011D640, 0x0050A39E);  // 0050A399 call 0x0011D640
    goto loc_0050A3AE;  // 0050A39E jmp 0x0050A3AE
loc_0050A3A0:
    LoadSS(c, 0, R32(0x83ED4Cu));  // 0050A3A0 movss xmm0, dword ptr [0x0083ED4C]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0050A3A8 movss [esp+0x1C], xmm0
loc_0050A3AE:
    c.eax = R32(c.esp + 0x1Cu);  // 0050A3AE mov eax, [esp+0x1C]
    W32(c.esp + 0x20u, c.eax);  // 0050A3B2 mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0050A3B6 movss xmm0, dword ptr [esp+0x20]
    c.edx = c.esp + 0x24u;  // 0050A3BC lea edx, [esp+0x24]
    W32(c.esp + 0x24u, c.eax);  // 0050A3C0 mov [esp+0x24], eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 0050A3C4 mulss xmm0, [esp+0x24]
    Push(c, c.edx);  // 0050A3CA push edx
    c.ecx = c.esp + 0x84u;  // 0050A3CB lea ecx, [esp+0x84]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0050A3D2 movss [esp+0x20], xmm0
    CallAt(c, 0x00119E50, 0x0050A3DD);  // 0050A3D8 call 0x00119E50
    ua = R32(c.eax); ub = c.edi;
    c.ecx = c.esp + 0x24u;  // 0050A3DF lea ecx, [esp+0x24]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0050A3E3 setnz bl
    CallAt(c, 0x0011D640, 0x0050A3EB);  // 0050A3E6 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0050A3ED jz 0x0050A42A
        c.eax = c.esp + 0x24u;  // 0050A3EF lea eax, [esp+0x24]
        Push(c, c.eax);  // 0050A3F3 push eax
        c.ecx = c.esp + 0x84u;  // 0050A3F4 lea ecx, [esp+0x84]
        CallAt(c, 0x00119E50, 0x0050A400);  // 0050A3FB call 0x00119E50
        Push(c, c.edi);  // 0050A400 push edi
        Push(c, c.edi);  // 0050A401 push edi
        Push(c, c.edi);  // 0050A402 push edi
        Push(c, 0xD786B4Cu);  // 0050A403 push 0xD786B4C
        Push(c, c.eax);  // 0050A408 push eax
        W8(c.esp + 0x8Cu, uint8_t(0x2u));  // 0050A409 mov byte ptr [esp+0x8C], 0x02
        CallAt(c, R32(0x9221C4u), 0x0050A417);  // 0050A411 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 0050A417 add esp, 0x14
        c.ecx = c.esp + 0x24u;  // 0050A41A lea ecx, [esp+0x24]
        c.esi = c.eax;  // 0050A41E mov esi, eax
        W8(c.esp + 0x78u, uint8_t(0x0u));  // 0050A420 mov byte ptr [esp+0x78], 0x00
        CallAt(c, 0x0011D640, 0x0050A42A);  // 0050A425 call 0x0011D640
    }
    Push(c, c.esi);  // 0050A42A push esi
    CallAt(c, R32(0x922214u), 0x0050A431);  // 0050A42B call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0050A431 add esp, 0x04
    ua = c.eax;
    c.ecx = c.esp + 0x4Cu;  // 0050A436 lea ecx, [esp+0x4C]
    if (ua != 0) {  // 0050A43A jz 0x0050A43F
        Push(c, c.esi);  // 0050A43C push esi
        goto loc_0050A445;  // 0050A43D jmp 0x0050A445
    }
    c.eax = R32(0x921DD0u);  // 0050A43F mov eax, [0x00921DD0]
    Push(c, c.eax);  // 0050A444 push eax
loc_0050A445:
    Push(c, c.ecx);  // 0050A445 push ecx
    CallAt(c, R32(0x922B20u), 0x0050A44C);  // 0050A446 call [0x00922B20]
    c.edx = R32(c.eax);  // 0050A44C mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 0050A44E mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0050A452 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 0050A455 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 0050A459 mov edx, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0050A45C add esp, 0x08
    Push(c, c.esi);  // 0050A45F push esi
    W32(c.esp + 0x40u, c.edx);  // 0050A460 mov [esp+0x40], edx
    CallAt(c, R32(0x92221Cu), 0x0050A46A);  // 0050A464 call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 0050A46A add esp, 0x04
    if (c.eax != 0) {  // 0050A46F jz 0x0050A4D5
        c.eax = c.esp + 0x58u;  // 0050A471 lea eax, [esp+0x58]
        Push(c, c.esi);  // 0050A475 push esi
        Push(c, c.eax);  // 0050A476 push eax
        c.ebx = c.esi;  // 0050A477 mov ebx, esi
        CallAt(c, R32(0x922B20u), 0x0050A47F);  // 0050A479 call [0x00922B20]
        c.ecx = R32(c.eax);  // 0050A47F mov ecx, [eax]
        W32(c.esp + 0x48u, c.ecx);  // 0050A481 mov [esp+0x48], ecx
        c.edx = R32(c.eax + 0x4u);  // 0050A485 mov edx, [eax+0x04]
        c.ecx = R32(0x921DD0u);  // 0050A488 mov ecx, [0x00921DD0]
        W32(c.esp + 0x4Cu, c.edx);  // 0050A48E mov [esp+0x4C], edx
        c.eax = R32(c.eax + 0x8u);  // 0050A492 mov eax, [eax+0x08]
        Push(c, c.ecx);  // 0050A495 push ecx
        c.edx = c.esp + 0x70u;  // 0050A496 lea edx, [esp+0x70]
        Push(c, c.edx);  // 0050A49A push edx
        W32(c.esp + 0x58u, c.eax);  // 0050A49B mov [esp+0x58], eax
        CallAt(c, R32(0x922B20u), 0x0050A4A5);  // 0050A49F call [0x00922B20]
        c.ecx = R32(c.eax);  // 0050A4A5 mov ecx, [eax]
        W32(c.esp + 0x5Cu, c.ecx);  // 0050A4A7 mov [esp+0x5C], ecx
        c.edx = R32(c.eax + 0x4u);  // 0050A4AB mov edx, [eax+0x04]
        W32(c.esp + 0x60u, c.edx);  // 0050A4AE mov [esp+0x60], edx
        c.eax = R32(c.eax + 0x8u);  // 0050A4B2 mov eax, [eax+0x08]
        c.ecx = c.esp + 0x50u;  // 0050A4B5 lea ecx, [esp+0x50]
        Push(c, c.ecx);  // 0050A4B9 push ecx
        c.edx = c.esp + 0x60u;  // 0050A4BA lea edx, [esp+0x60]
        Push(c, c.edx);  // 0050A4BE push edx
        W32(c.esp + 0x6Cu, c.eax);  // 0050A4BF mov [esp+0x6C], eax
        CallAt(c, R32(0x92226Cu), 0x0050A4C9);  // 0050A4C3 call [0x0092226C]
        FstpF(c, c.esp + 0x2Cu);  // 0050A4C9 fstp [esp+0x2C]
        c.esp = c.esp + 0x18u;  // 0050A4CD add esp, 0x18
        goto loc_0050A579;  // 0050A4D0 jmp 0x0050A579
    }
    Push(c, c.ecx);  // 0050A4D5 push ecx
    c.eax = c.esp;  // 0050A4D6 mov eax, esp
    W32(c.eax, c.esi);  // 0050A4D8 mov [eax], esi
    c.eax = c.esp + 0x17u;  // 0050A4DA lea eax, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 0050A4DE mov [esp+0x28], esp
    Push(c, c.eax);  // 0050A4E2 push eax
    CallAt(c, 0x00190AD0, 0x0050A4E8);  // 0050A4E3 call 0x00190AD0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0050A4E8 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0050A4EA add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0050A5A4;  // 0050A4EF jz 0x0050A5A4
    Push(c, c.ecx);  // 0050A4F5 push ecx
    c.eax = c.esp;  // 0050A4F6 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0050A4F8 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0050A4FC mov [eax], esi
    CallAt(c, 0x00190AA0, 0x0050A503);  // 0050A4FE call 0x00190AA0
    Push(c, c.edi);  // 0050A503 push edi
    Push(c, c.edi);  // 0050A504 push edi
    Push(c, c.edi);  // 0050A505 push edi
    Push(c, 0xD786B4Cu);  // 0050A506 push 0xD786B4C
    Push(c, c.eax);  // 0050A50B push eax
    CallAt(c, R32(0x9221C4u), 0x0050A512);  // 0050A50C call [0x009221C4]
    Push(c, c.eax);  // 0050A512 push eax
    c.ecx = c.esp + 0x80u;  // 0050A513 lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 0050A51A push ecx
    W32(c.esp + 0x38u, c.eax);  // 0050A51B mov [esp+0x38], eax
    CallAt(c, R32(0x922B20u), 0x0050A525);  // 0050A51F call [0x00922B20]
    c.edx = R32(c.eax);  // 0050A525 mov edx, [eax]
    W32(c.esp + 0x6Cu, c.edx);  // 0050A527 mov [esp+0x6C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0050A52B mov ecx, [eax+0x04]
    W32(c.esp + 0x70u, c.ecx);  // 0050A52E mov [esp+0x70], ecx
    c.edx = R32(c.eax + 0x8u);  // 0050A532 mov edx, [eax+0x08]
    c.eax = R32(0x921DD0u);  // 0050A535 mov eax, [0x00921DD0]
    Push(c, c.eax);  // 0050A53A push eax
    c.ecx = c.esp + 0x7Cu;  // 0050A53B lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 0050A53F push ecx
    W32(c.esp + 0x7Cu, c.edx);  // 0050A540 mov [esp+0x7C], edx
    CallAt(c, R32(0x922B20u), 0x0050A54A);  // 0050A544 call [0x00922B20]
    c.edx = R32(c.eax);  // 0050A54A mov edx, [eax]
    W32(c.esp + 0x68u, c.edx);  // 0050A54C mov [esp+0x68], edx
    c.ecx = R32(c.eax + 0x4u);  // 0050A550 mov ecx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.ecx);  // 0050A553 mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0050A557 mov edx, [eax+0x08]
    c.eax = c.esp + 0x74u;  // 0050A55A lea eax, [esp+0x74]
    Push(c, c.eax);  // 0050A55E push eax
    c.ecx = c.esp + 0x6Cu;  // 0050A55F lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 0050A563 push ecx
    W32(c.esp + 0x78u, c.edx);  // 0050A564 mov [esp+0x78], edx
    CallAt(c, R32(0x92226Cu), 0x0050A56E);  // 0050A568 call [0x0092226C]
    FstpF(c, c.esp + 0x44u);  // 0050A56E fstp [esp+0x44]
    c.esp = c.esp + 0x30u;  // 0050A572 add esp, 0x30
loc_0050A575:
    c.ebx = R32(c.esp + 0x18u);  // 0050A575 mov ebx, [esp+0x18]
loc_0050A579:
    c.ebp = R32(c.esp + 0x14u);  // 0050A579 mov ebp, [esp+0x14]
loc_0050A57D:
    c.eax = R32(c.esp + 0x1Cu);  // 0050A57D mov eax, [esp+0x1C]
    W32(c.esp + 0x24u, c.eax);  // 0050A581 mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0050A585 movss xmm0, dword ptr [esp+0x24]
    W32(c.esp + 0x20u, c.ebp);  // 0050A58B mov [esp+0x20], ebp
    if (!(c.xmm[0].f[0] > F(c.esp + 0x20u))) goto loc_0050A70F;  // 0050A594 jbe 0x0050A70F
    c.eax = 0x1u;  // 0050A59A mov eax, 0x01
    goto loc_0050A711;  // 0050A59F jmp 0x0050A711
loc_0050A5A4:
    Push(c, 0x83208Cu);  // 0050A5A4 push 0x83208C
    c.ecx = c.esp + 0x24u;  // 0050A5A9 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0050A5B2);  // 0050A5AD call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 0050A5B2 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0050A5B6 push edx
    c.eax = c.esp + 0x2Cu;  // 0050A5B7 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0050A5BB push eax
    W8(c.esp + 0x80u, uint8_t(0x3u));  // 0050A5BC mov byte ptr [esp+0x80], 0x03
    CallAt(c, R32(0x9223D0u), 0x0050A5CA);  // 0050A5C4 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0050A5CA add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0050A5CD lea ecx, [esp+0x20]
    W8(c.esp + 0x78u, uint8_t(0x0u));  // 0050A5D1 mov byte ptr [esp+0x78], 0x00
    CallAt(c, 0x0011D640, 0x0050A5DB);  // 0050A5D6 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 0050A5DB mov ecx, [esp+0x30]
    c.eax = 0u;  // 0050A5DF xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0050A5E3 setnle al
    if (c.eax == c.edi) goto loc_0050A575;  // 0050A5E8 jz 0x0050A575
    c.ebp = R32(c.esp + 0x14u);  // 0050A5EA mov ebp, [esp+0x14]
    c.esi = 0x1u;  // 0050A5EE mov esi, 0x01
loc_0050A5F3:
    c.ebx = c.esi - 0x1u;  // 0050A5F3 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 0050A5F8 jnb 0x0050A603
        c.ecx = R32(c.esp + 0x28u);  // 0050A5FA mov ecx, [esp+0x28]
        c.eax = c.edi + c.ecx * 1;  // 0050A5FE lea eax, [edi+ecx*1]
        goto loc_0050A617;  // 0050A601 jmp 0x0050A617
    }
    c.edx = c.esi + 0x3u;  // 0050A603 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0050A606 push edx
    Push(c, c.esi);  // 0050A607 push esi
    c.ecx = c.esp + 0x30u;  // 0050A608 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0050A611);  // 0050A60C call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 0050A611 mov eax, [esp+0x28]
    c.eax = c.eax + c.edi;  // 0050A615 add eax, edi
loc_0050A617:
    c.ecx = R32(c.eax);  // 0050A617 mov ecx, [eax]
    Push(c, c.ecx);  // 0050A619 push ecx
    CallAt(c, R32(0x922214u), 0x0050A620);  // 0050A61A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0050A620 add esp, 0x04
    if (c.eax == 0) goto loc_0050A6E8;  // 0050A625 jz 0x0050A6E8
    if (c.ebx < R32(c.esp + 0x30u)) {  // 0050A62F jnb 0x0050A63A
        c.edx = R32(c.esp + 0x28u);  // 0050A631 mov edx, [esp+0x28]
        c.eax = c.edi + c.edx * 1;  // 0050A635 lea eax, [edi+edx*1]
        goto loc_0050A64F;  // 0050A638 jmp 0x0050A64F
    }
    c.eax = c.esi + 0x3u;  // 0050A63A lea eax, [esi+0x03]
    Push(c, c.eax);  // 0050A63D push eax
    Push(c, c.esi);  // 0050A63E push esi
    c.ecx = c.esp + 0x30u;  // 0050A63F lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0050A648);  // 0050A643 call 0x00015A90
    c.ecx = R32(c.esp + 0x28u);  // 0050A648 mov ecx, [esp+0x28]
    c.eax = c.edi + c.ecx * 1;  // 0050A64C lea eax, [edi+ecx*1]
loc_0050A64F:
    c.eax = R32(c.eax);  // 0050A64F mov eax, [eax]
    Push(c, c.eax);  // 0050A651 push eax
    CallAt(c, R32(0x922210u), 0x0050A658);  // 0050A652 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0050A658 add esp, 0x04
    if (c.eax == 0) goto loc_0050A6E8;  // 0050A65D jz 0x0050A6E8
    if (c.ebx < R32(c.esp + 0x30u)) {  // 0050A667 jnb 0x0050A672
        c.edx = R32(c.esp + 0x28u);  // 0050A669 mov edx, [esp+0x28]
        c.ecx = c.edi + c.edx * 1;  // 0050A66D lea ecx, [edi+edx*1]
        goto loc_0050A686;  // 0050A670 jmp 0x0050A686
    }
    c.eax = c.esi + 0x3u;  // 0050A672 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0050A675 push eax
    Push(c, c.esi);  // 0050A676 push esi
    c.ecx = c.esp + 0x30u;  // 0050A677 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0050A680);  // 0050A67B call 0x00015A90
    c.ecx = R32(c.esp + 0x28u);  // 0050A680 mov ecx, [esp+0x28]
    c.ecx = c.ecx + c.edi;  // 0050A684 add ecx, edi
loc_0050A686:
    c.edx = c.esp + 0x64u;  // 0050A686 lea edx, [esp+0x64]
    Push(c, c.edx);  // 0050A68A push edx
    CallAt(c, 0x00119DA0, 0x0050A690);  // 0050A68B call 0x00119DA0
    c.ecx = c.esp + 0x34u;  // 0050A690 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0050A694 push ecx
    Push(c, c.eax);  // 0050A695 push eax
    CallAt(c, R32(0x92226Cu), 0x0050A69C);  // 0050A696 call [0x0092226C]
    FstpF(c, c.esp + 0x2Cu);  // 0050A69C fstp [esp+0x2C]
    c.ecx = R32(c.esp + 0x2Cu);  // 0050A6A0 mov ecx, [esp+0x2C]
    W32(c.esp + 0x28u, c.ebp);  // 0050A6A4 mov [esp+0x28], ebp
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0050A6A8 movss xmm0, dword ptr [esp+0x28]
    c.esp = c.esp + 0x8u;  // 0050A6AE add esp, 0x08
    W32(c.esp + 0x14u, c.ecx);  // 0050A6B1 mov [esp+0x14], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x14u)) {  // 0050A6BA jbe 0x0050A6C3
        c.eax = 0x1u;  // 0050A6BC mov eax, 0x01
        goto loc_0050A6C5;  // 0050A6C1 jmp 0x0050A6C5
    }
    c.eax = 0u;  // 0050A6C3 xor eax, eax
loc_0050A6C5:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0050A6C5 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0050A6D0 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0050A6E8;  // 0050A6D4 jnp 0x0050A6E8
    c.ebp = c.ecx;  // 0050A6D6 mov ebp, ecx
    Push(c, c.ebx);  // 0050A6D8 push ebx
    c.ecx = c.esp + 0x2Cu;  // 0050A6D9 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045CB70, 0x0050A6E2);  // 0050A6DD call 0x0045CB70
    c.edx = R32(c.eax);  // 0050A6E2 mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 0050A6E4 mov [esp+0x18], edx
loc_0050A6E8:
    c.ecx = R32(c.esp + 0x30u);  // 0050A6E8 mov ecx, [esp+0x30]
    c.esi = c.esi + 1u;  // 0050A6EC inc esi
    c.edx = 0u;  // 0050A6ED xor edx, edx
    c.eax = c.esi - 0x1u;  // 0050A6EF lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0050A6F2 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 0050A6F7 setl dl
    c.eax = c.edx;  // 0050A6FA mov eax, edx
    if (c.eax != 0) goto loc_0050A5F3;  // 0050A6FE jnz 0x0050A5F3
    c.ebx = R32(c.esp + 0x18u);  // 0050A704 mov ebx, [esp+0x18]
    c.edi = 0u;  // 0050A708 xor edi, edi
    goto loc_0050A57D;  // 0050A70A jmp 0x0050A57D
loc_0050A70F:
    c.eax = 0u;  // 0050A70F xor eax, eax
loc_0050A711:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0050A711 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0050A71C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0050A80A;  // 0050A720 jnp 0x0050A80A
    Push(c, c.ebx);  // 0050A726 push ebx
    CallAt(c, R32(0x922214u), 0x0050A72D);  // 0050A727 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0050A72D add esp, 0x04
    if (c.eax == 0) goto loc_0050A80A;  // 0050A732 jz 0x0050A80A
    Push(c, c.ebx);  // 0050A738 push ebx
    CallAt(c, R32(0x922210u), 0x0050A73F);  // 0050A739 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0050A73F add esp, 0x04
    if (c.eax == 0) goto loc_0050A80A;  // 0050A744 jz 0x0050A80A
    c.ecx = R32(0x921DD0u);  // 0050A74A mov ecx, [0x00921DD0]
    LoadSS(c, 0, R32(0x7BD0C8u));  // 0050A750 movss xmm0, dword ptr [0x007BD0C8]
    Push(c, c.ecx);  // 0050A758 push ecx
    c.edx = c.esp + 0x68u;  // 0050A759 lea edx, [esp+0x68]
    Push(c, c.edx);  // 0050A75D push edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0050A75E movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922B20u), 0x0050A76A);  // 0050A764 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0050A76A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0050A76C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0050A76F mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0050A772 add esp, 0x08
    W32(c.esp + 0x40u, c.ecx);  // 0050A775 mov [esp+0x40], ecx
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 0050A779 movss xmm2, dword ptr [esp+0x40]
    c.ecx = c.esp + 0x24u;  // 0050A77F lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0050A783 push ecx
    W32(c.esp + 0x48u, c.edx);  // 0050A784 mov [esp+0x48], edx
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 0050A788 movss xmm1, dword ptr [esp+0x48]
    c.edx = c.esp + 0x50u;  // 0050A78E lea edx, [esp+0x50]
    Push(c, c.edx);  // 0050A792 push edx
    Push(c, c.ecx);  // 0050A793 push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 0050A794 mov [esp+0x2C], esp
    W32(c.esp + 0x54u, c.eax);  // 0050A798 mov [esp+0x54], eax
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 0050A79C movss xmm0, dword ptr [esp+0x54]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EEACu);  // 0050A7A2 subss xmm0, [0x0083EEAC]
    c.eax = c.esp;  // 0050A7AA mov eax, esp
    Push(c, 0x141840u);  // 0050A7AC push 0x141840
    Push(c, c.edi);  // 0050A7B1 push edi
    Push(c, c.edi);  // 0050A7B2 push edi
    Push(c, c.edi);  // 0050A7B3 push edi
    Push(c, c.edi);  // 0050A7B4 push edi
    W32(c.esp + 0x6Cu, c.xmm[2].u[0]);  // 0050A7B5 movss [esp+0x6C], xmm2
    W32(c.esp + 0x70u, c.xmm[1].u[0]);  // 0050A7BB movss [esp+0x70], xmm1
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0050A7C1 movss [esp+0x74], xmm0
    W32(c.eax, c.ebx);  // 0050A7C7 mov [eax], ebx
    CallAt(c, 0x0052D160, 0x0050A7CE);  // 0050A7C9 call 0x0052D160
    Push(c, 0x64u);  // 0050A7CE push 0x64
    CallAt(c, R32(0x92222Cu), 0x0050A7D6);  // 0050A7D0 call [0x0092222C]
    c.esp = c.esp + 0x24u;  // 0050A7D6 add esp, 0x24
    if (int32_t(c.eax) > int32_t(0x50u)) goto loc_0050A80A;  // 0050A7DC jnle 0x0050A80A
    c.eax = R32(0x921DBCu);  // 0050A7DE mov eax, [0x00921DBC]
    if (c.eax != c.edi) {  // 0050A7E5 jz 0x0050A7EC
        c.eax = c.eax + 0x4u;  // 0050A7E7 add eax, 0x04
        goto loc_0050A7EE;  // 0050A7EA jmp 0x0050A7EE
    }
    c.eax = 0u;  // 0050A7EC xor eax, eax
loc_0050A7EE:
    c.eax = R32(c.eax);  // 0050A7EE mov eax, [eax]
    Push(c, c.ecx);  // 0050A7F0 push ecx
    c.ecx = c.esp;  // 0050A7F1 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0050A7F3 mov [esp+0x28], esp
    Push(c, 0x506630u);  // 0050A7F7 push 0x506630
    Push(c, c.edi);  // 0050A7FC push edi
    Push(c, c.edi);  // 0050A7FD push edi
    Push(c, c.edi);  // 0050A7FE push edi
    Push(c, c.edi);  // 0050A7FF push edi
    W32(c.ecx, c.eax);  // 0050A800 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0050A807);  // 0050A802 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0050A807 add esp, 0x18
loc_0050A80A:
    c.eax = R32(c.esp + 0x28u);  // 0050A80A mov eax, [esp+0x28]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x78u, 0xFFFFFFFFu);  // 0050A810 mov dword ptr [esp+0x78], 0xFFFFFFFF
    if (ua != ub) {  // 0050A818 jz 0x0050A823
        Push(c, c.eax);  // 0050A81A push eax
        CallAt(c, 0x002F5E10, 0x0050A820);  // 0050A81B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0050A820 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x70u);  // 0050A823 mov ecx, [esp+0x70]
    c.edi = Pop(c);  // 0050A827 pop edi
    c.esi = Pop(c);  // 0050A828 pop esi
    c.ebp = Pop(c);  // 0050A829 pop ebp
    W32(c.fs_base, c.ecx);  // 0050A82A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0050A831 pop ebx
    c.esp = c.esp + 0x6Cu;  // 0050A832 add esp, 0x6C
    return Ret(c);  // 0050A835 ret
}

// BroLvl_kasserine_pass_SetupConvoyStuartDrones (005180E0): the texts passenger0, convoy_stuart_drones, worldmodel_m1, G_TOMP_World; calls ScrString_AppendInt, Scr_HashScriptString, ScriptString_Release, HashMap_Index_PROLOGUE_4642B0, StringMap_Index_PROLOGUE_461230, ScriptString_Assign, StringMap_Index_PROLOGUE_461120, ScriptString_SetText, ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE; a loop; an SEH frame
void BroLvl_kasserine_pass_SetupConvoyStuartDrones(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005180E0 push 0xFFFFFFFF
    Push(c, 0x348578u);  // 005180E2 push 0x348578
    c.eax = R32(c.fs_base);  // 005180E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005180ED push eax
    W32(c.fs_base, c.esp);  // 005180EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005180F5 sub esp, 0x20
    Push(c, c.ebx);  // 005180F8 push ebx
    Push(c, c.ebp);  // 005180F9 push ebp
    Push(c, c.esi);  // 005180FA push esi
    Push(c, c.edi);  // 005180FB push edi
    c.ebp = 0u;  // 005180FC xor ebp, ebp
    c.ebx = 0x1u;  // 005180FE mov ebx, 0x01
    W32(c.esp + 0x38u, c.ebp);  // 00518103 mov [esp+0x38], ebp
    c.esi = c.ebx;  // 00518107 mov esi, ebx
    W32(c.esp + 0x18u, c.ebp);  // 00518109 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebx);  // 0051810D mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebp);  // 00518111 mov [esp+0x20], ebp
    W32(c.esp + 0x28u, c.ebx);  // 00518115 mov [esp+0x28], ebx
    c.esp = c.esp;  // 00518119 lea esp, [esp]
loc_00518120:
    Push(c, c.esi);  // 00518120 push esi
    c.eax = c.esp + 0x18u;  // 00518121 lea eax, [esp+0x18]
    Push(c, 0x801880u);  // 00518125 push 0x801880
    Push(c, c.eax);  // 0051812A push eax
    CallAt(c, 0x0011A7D0, 0x00518130);  // 0051812B call 0x0011A7D0
    Push(c, c.eax);  // 00518130 push eax
    c.ecx = c.esp + 0x20u;  // 00518131 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00518135 push ecx
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 00518136 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D8B0, 0x0051813F);  // 0051813A call 0x0011D8B0
    c.esp = c.esp + 0x14u;  // 0051813F add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00518142 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00518146 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00518150);  // 0051814B call 0x0011D640
    c.edx = c.esp + 0x40u;  // 00518150 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00518154 push edx
    c.eax = c.esp + 0x1Cu;  // 00518155 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00518159 push eax
    c.ecx = c.esp + 0x18u;  // 0051815A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0051815E push ecx
    c.ecx = R32(0x921DBCu);  // 0051815F mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x814u;  // 00518165 add ecx, 0x814
    CallAt(c, 0x004642B0, 0x00518170);  // 0051816B call 0x004642B0
    c.ecx = c.eax;  // 00518170 mov ecx, eax
    CallAt(c, 0x00461230, 0x00518177);  // 00518172 call 0x00461230
    c.ecx = c.eax;  // 00518177 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0051817E);  // 00518179 call 0x0011D600
    c.edx = c.esp + 0x40u;  // 0051817E lea edx, [esp+0x40]
    Push(c, c.edx);  // 00518182 push edx
    c.eax = c.esp + 0x20u;  // 00518183 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00518187 push eax
    c.ecx = c.esp + 0x18u;  // 00518188 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0051818C push ecx
    c.ecx = R32(0x921DBCu);  // 0051818D mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x814u;  // 00518193 add ecx, 0x814
    CallAt(c, 0x004642B0, 0x0051819E);  // 00518199 call 0x004642B0
    c.ecx = c.eax;  // 0051819E mov ecx, eax
    CallAt(c, 0x00461230, 0x005181A5);  // 005181A0 call 0x00461230
    c.ecx = c.eax;  // 005181A5 mov ecx, eax
    CallAt(c, 0x0011D600, 0x005181AC);  // 005181A7 call 0x0011D600
    c.ecx = R32(0x921DBCu);  // 005181AC mov ecx, [0x00921DBC]
    Push(c, 0x7FFACCu);  // 005181B2 push 0x7FFACC
    c.edx = c.esp + 0x14u;  // 005181B7 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005181BB push edx
    c.ecx = c.ecx + 0x238u;  // 005181BC add ecx, 0x238
    CallAt(c, 0x00461120, 0x005181C7);  // 005181C2 call 0x00461120
    c.ecx = c.eax;  // 005181C7 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005181CE);  // 005181C9 call 0x0011DD20
    Push(c, 0x7F8584u);  // 005181CE push 0x7F8584
    c.eax = c.esp + 0x24u;  // 005181D3 lea eax, [esp+0x24]
    Push(c, c.eax);  // 005181D7 push eax
    c.ecx = c.esp + 0x18u;  // 005181D8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005181DC push ecx
    c.ecx = R32(0x921DBCu);  // 005181DD mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x274u;  // 005181E3 add ecx, 0x274
    CallAt(c, 0x004642B0, 0x005181EE);  // 005181E9 call 0x004642B0
    c.ecx = c.eax;  // 005181EE mov ecx, eax
    CallAt(c, 0x00461230, 0x005181F5);  // 005181F0 call 0x00461230
    c.ecx = c.eax;  // 005181F5 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005181FC);  // 005181F7 call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 005181FC mov ecx, [0x00921DBC]
    Push(c, 0x801B9Cu);  // 00518202 push 0x801B9C
    c.edx = c.esp + 0x2Cu;  // 00518207 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0051820B push edx
    c.eax = c.esp + 0x18u;  // 0051820C lea eax, [esp+0x18]
    Push(c, c.eax);  // 00518210 push eax
    c.ecx = c.ecx + 0x274u;  // 00518211 add ecx, 0x274
    CallAt(c, 0x004642B0, 0x0051821C);  // 00518217 call 0x004642B0
    c.ecx = c.eax;  // 0051821C mov ecx, eax
    CallAt(c, 0x00461230, 0x00518223);  // 0051821E call 0x00461230
    c.ecx = c.eax;  // 00518223 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051822A);  // 00518225 call 0x0011DD20
    c.esi = c.esi + 1u;  // 0051822A inc esi
    if (int32_t(c.esi) <= int32_t(0x7u)) goto loc_00518120;  // 0051822E jle 0x00518120
    c.ecx = R32(0x921DBCu);  // 00518234 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x4u);  // 0051823A mov edx, [ecx+0x04]
    Push(c, c.edx);  // 0051823D push edx
    CallAt(c, 0x0011DB20, 0x00518243);  // 0051823E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00518243 add esp, 0x04
    if (c.eax == c.ebp) {  // 00518248 jnz 0x0051824F
        c.eax = 0x922E94u;  // 0051824A mov eax, 0x922E94
    }
    c.edi = 0x843114F5u;  // 0051824F mov edi, 0x843114F5
    Push(c, 0x4FCDC42Eu);  // 00518254 push 0x4FCDC42E
    c.ecx = c.eax;  // 00518259 mov ecx, eax
    W32(c.esp + 0x2Cu, c.edi);  // 0051825B mov [esp+0x2C], edi
    CallAt(c, 0x004E9B30, 0x00518264);  // 0051825F call 0x004E9B30
    c.esi = c.eax;  // 00518264 mov esi, eax
    c.eax = c.esp + 0x28u;  // 00518266 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0051826A push eax
    c.ecx = c.esp + 0x24u;  // 0051826B lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0051826F push ecx
    c.ecx = c.esi;  // 00518270 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00518277);  // 00518272 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00518277 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x20u);  // 0051827A mov eax, [esp+0x20]
    if (c.eax == c.ecx) {  // 00518280 jnz 0x0051829D
        c.edx = c.esp + 0x28u;  // 00518282 lea edx, [esp+0x28]
        Push(c, c.edx);  // 00518286 push edx
        c.eax = c.esp + 0x24u;  // 00518287 lea eax, [esp+0x24]
        Push(c, c.eax);  // 0051828B push eax
        c.ecx = c.esi;  // 0051828C mov ecx, esi
        W32(c.esp + 0x30u, c.edi);  // 0051828E mov [esp+0x30], edi
        W32(c.esp + 0x34u, c.ebp);  // 00518292 mov [esp+0x34], ebp
        CallAt(c, 0x004608A0, 0x0051829B);  // 00518296 call 0x004608A0
        c.eax = R32(c.eax);  // 0051829B mov eax, [eax]
    }
    c.ecx = R32(0x8C8294u);  // 0051829D mov ecx, [0x008C8294]
    W32(c.eax + 0xCu, c.ecx);  // 005182A3 mov [eax+0x0C], ecx
    c.edx = R32(0x921DBCu);  // 005182A6 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x4u);  // 005182AC mov eax, [edx+0x04]
    Push(c, c.eax);  // 005182AF push eax
    CallAt(c, 0x0011DB20, 0x005182B5);  // 005182B0 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005182B5 add esp, 0x04
    if (c.eax == c.ebp) {  // 005182BA jnz 0x005182C1
        c.eax = 0x922E94u;  // 005182BC mov eax, 0x922E94
    }
    c.edi = 0x843114F3u;  // 005182C1 mov edi, 0x843114F3
    Push(c, 0x4FCDC42Eu);  // 005182C6 push 0x4FCDC42E
    c.ecx = c.eax;  // 005182CB mov ecx, eax
    W32(c.esp + 0x2Cu, c.edi);  // 005182CD mov [esp+0x2C], edi
    CallAt(c, 0x004E9B30, 0x005182D6);  // 005182D1 call 0x004E9B30
    c.ecx = c.esp + 0x28u;  // 005182D6 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005182DA push ecx
    c.esi = c.eax;  // 005182DB mov esi, eax
    c.edx = c.esp + 0x24u;  // 005182DD lea edx, [esp+0x24]
    Push(c, c.edx);  // 005182E1 push edx
    c.ecx = c.esi;  // 005182E2 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005182E9);  // 005182E4 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005182E9 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x20u);  // 005182EC mov eax, [esp+0x20]
    if (c.eax == c.ecx) {  // 005182F2 jnz 0x0051830F
        c.eax = c.esp + 0x28u;  // 005182F4 lea eax, [esp+0x28]
        Push(c, c.eax);  // 005182F8 push eax
        c.ecx = c.esp + 0x24u;  // 005182F9 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 005182FD push ecx
        c.ecx = c.esi;  // 005182FE mov ecx, esi
        W32(c.esp + 0x30u, c.edi);  // 00518300 mov [esp+0x30], edi
        W32(c.esp + 0x34u, c.ebp);  // 00518304 mov [esp+0x34], ebp
        CallAt(c, 0x004608A0, 0x0051830D);  // 00518308 call 0x004608A0
        c.eax = R32(c.eax);  // 0051830D mov eax, [eax]
    }
    c.edx = R32(0x8C82A0u);  // 0051830F mov edx, [0x008C82A0]
    W32(c.eax + 0xCu, c.edx);  // 00518315 mov [eax+0x0C], edx
    c.eax = R32(0x921DBCu);  // 00518318 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x4u);  // 0051831D mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 00518320 push ecx
    CallAt(c, 0x0011DB20, 0x00518326);  // 00518321 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00518326 add esp, 0x04
    if (c.eax == c.ebp) {  // 0051832B jnz 0x00518332
        c.eax = 0x922E94u;  // 0051832D mov eax, 0x922E94
    }
    c.edi = 0x843114F1u;  // 00518332 mov edi, 0x843114F1
    Push(c, 0x4FCDC42Eu);  // 00518337 push 0x4FCDC42E
    c.ecx = c.eax;  // 0051833C mov ecx, eax
    W32(c.esp + 0x2Cu, c.edi);  // 0051833E mov [esp+0x2C], edi
    CallAt(c, 0x004E9B30, 0x00518347);  // 00518342 call 0x004E9B30
    c.esi = c.eax;  // 00518347 mov esi, eax
    c.edx = c.esp + 0x28u;  // 00518349 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0051834D push edx
    c.eax = c.esp + 0x24u;  // 0051834E lea eax, [esp+0x24]
    Push(c, c.eax);  // 00518352 push eax
    c.ecx = c.esi;  // 00518353 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051835A);  // 00518355 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0051835A mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x20u);  // 0051835D mov eax, [esp+0x20]
    if (c.eax == c.ecx) {  // 00518363 jnz 0x00518380
        c.ecx = c.esp + 0x28u;  // 00518365 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 00518369 push ecx
        c.edx = c.esp + 0x24u;  // 0051836A lea edx, [esp+0x24]
        Push(c, c.edx);  // 0051836E push edx
        c.ecx = c.esi;  // 0051836F mov ecx, esi
        W32(c.esp + 0x30u, c.edi);  // 00518371 mov [esp+0x30], edi
        W32(c.esp + 0x34u, c.ebp);  // 00518375 mov [esp+0x34], ebp
        CallAt(c, 0x004608A0, 0x0051837E);  // 00518379 call 0x004608A0
        c.eax = R32(c.eax);  // 0051837E mov eax, [eax]
    }
    c.ecx = R32(0x8C82ACu);  // 00518380 mov ecx, [0x008C82AC]
    W32(c.eax + 0xCu, c.ecx);  // 00518386 mov [eax+0x0C], ecx
    c.edx = R32(0x921DBCu);  // 00518389 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x4u);  // 0051838F mov eax, [edx+0x04]
    Push(c, c.eax);  // 00518392 push eax
    CallAt(c, 0x0011DB20, 0x00518398);  // 00518393 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00518398 add esp, 0x04
    if (c.eax == c.ebp) {  // 0051839D jnz 0x005183A4
        c.eax = 0x922E94u;  // 0051839F mov eax, 0x922E94
    }
    c.edi = 0x843114FFu;  // 005183A4 mov edi, 0x843114FF
    Push(c, 0x4FCDC42Eu);  // 005183A9 push 0x4FCDC42E
    c.ecx = c.eax;  // 005183AE mov ecx, eax
    W32(c.esp + 0x2Cu, c.edi);  // 005183B0 mov [esp+0x2C], edi
    CallAt(c, 0x004E9B30, 0x005183B9);  // 005183B4 call 0x004E9B30
    c.ecx = c.esp + 0x28u;  // 005183B9 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005183BD push ecx
    c.esi = c.eax;  // 005183BE mov esi, eax
    c.edx = c.esp + 0x24u;  // 005183C0 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005183C4 push edx
    c.ecx = c.esi;  // 005183C5 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005183CC);  // 005183C7 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005183CC mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x20u);  // 005183CF mov eax, [esp+0x20]
    if (c.eax == c.ecx) {  // 005183D5 jnz 0x005183F2
        c.eax = c.esp + 0x28u;  // 005183D7 lea eax, [esp+0x28]
        Push(c, c.eax);  // 005183DB push eax
        c.ecx = c.esp + 0x24u;  // 005183DC lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 005183E0 push ecx
        c.ecx = c.esi;  // 005183E1 mov ecx, esi
        W32(c.esp + 0x30u, c.edi);  // 005183E3 mov [esp+0x30], edi
        W32(c.esp + 0x34u, c.ebp);  // 005183E7 mov [esp+0x34], ebp
        CallAt(c, 0x004608A0, 0x005183F0);  // 005183EB call 0x004608A0
        c.eax = R32(c.eax);  // 005183F0 mov eax, [eax]
    }
    c.edx = R32(0x8C82B8u);  // 005183F2 mov edx, [0x008C82B8]
    W32(c.eax + 0xCu, c.edx);  // 005183F8 mov [eax+0x0C], edx
    c.eax = R32(0x921DBCu);  // 005183FB mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x4u);  // 00518400 mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 00518403 push ecx
    CallAt(c, 0x0011DB20, 0x00518409);  // 00518404 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00518409 add esp, 0x04
    if (c.eax == c.ebp) {  // 0051840E jnz 0x00518415
        c.eax = 0x922E94u;  // 00518410 mov eax, 0x922E94
    }
    c.edi = 0x843114FDu;  // 00518415 mov edi, 0x843114FD
    Push(c, 0x4FCDC42Eu);  // 0051841A push 0x4FCDC42E
    c.ecx = c.eax;  // 0051841F mov ecx, eax
    W32(c.esp + 0x2Cu, c.edi);  // 00518421 mov [esp+0x2C], edi
    CallAt(c, 0x004E9B30, 0x0051842A);  // 00518425 call 0x004E9B30
    c.esi = c.eax;  // 0051842A mov esi, eax
    c.edx = c.esp + 0x28u;  // 0051842C lea edx, [esp+0x28]
    Push(c, c.edx);  // 00518430 push edx
    c.eax = c.esp + 0x24u;  // 00518431 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00518435 push eax
    c.ecx = c.esi;  // 00518436 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051843D);  // 00518438 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0051843D mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x20u);  // 00518440 mov eax, [esp+0x20]
    if (c.eax == c.ecx) {  // 00518446 jnz 0x00518463
        c.ecx = c.esp + 0x28u;  // 00518448 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0051844C push ecx
        c.edx = c.esp + 0x24u;  // 0051844D lea edx, [esp+0x24]
        Push(c, c.edx);  // 00518451 push edx
        c.ecx = c.esi;  // 00518452 mov ecx, esi
        W32(c.esp + 0x30u, c.edi);  // 00518454 mov [esp+0x30], edi
        W32(c.esp + 0x34u, c.ebp);  // 00518458 mov [esp+0x34], ebp
        CallAt(c, 0x004608A0, 0x00518461);  // 0051845C call 0x004608A0
        c.eax = R32(c.eax);  // 00518461 mov eax, [eax]
    }
    c.ecx = R32(0x8C82C4u);  // 00518463 mov ecx, [0x008C82C4]
    W32(c.eax + 0xCu, c.ecx);  // 00518469 mov [eax+0x0C], ecx
    c.edx = R32(0x921DBCu);  // 0051846C mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x4u);  // 00518472 mov eax, [edx+0x04]
    Push(c, c.eax);  // 00518475 push eax
    CallAt(c, 0x0011DB20, 0x0051847B);  // 00518476 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0051847B add esp, 0x04
    if (c.eax == c.ebp) {  // 00518480 jnz 0x00518487
        c.eax = 0x922E94u;  // 00518482 mov eax, 0x922E94
    }
    c.edi = 0x843114FBu;  // 00518487 mov edi, 0x843114FB
    Push(c, 0x4FCDC42Eu);  // 0051848C push 0x4FCDC42E
    c.ecx = c.eax;  // 00518491 mov ecx, eax
    W32(c.esp + 0x2Cu, c.edi);  // 00518493 mov [esp+0x2C], edi
    CallAt(c, 0x004E9B30, 0x0051849C);  // 00518497 call 0x004E9B30
    c.ecx = c.esp + 0x28u;  // 0051849C lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005184A0 push ecx
    c.esi = c.eax;  // 005184A1 mov esi, eax
    c.edx = c.esp + 0x24u;  // 005184A3 lea edx, [esp+0x24]
    Push(c, c.edx);  // 005184A7 push edx
    c.ecx = c.esi;  // 005184A8 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x005184AF);  // 005184AA call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 005184AF mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x20u);  // 005184B2 mov eax, [esp+0x20]
    if (c.eax == c.ecx) {  // 005184B8 jnz 0x005184D5
        c.eax = c.esp + 0x28u;  // 005184BA lea eax, [esp+0x28]
        Push(c, c.eax);  // 005184BE push eax
        c.ecx = c.esp + 0x24u;  // 005184BF lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 005184C3 push ecx
        c.ecx = c.esi;  // 005184C4 mov ecx, esi
        W32(c.esp + 0x30u, c.edi);  // 005184C6 mov [esp+0x30], edi
        W32(c.esp + 0x34u, c.ebp);  // 005184CA mov [esp+0x34], ebp
        CallAt(c, 0x004608A0, 0x005184D3);  // 005184CE call 0x004608A0
        c.eax = R32(c.eax);  // 005184D3 mov eax, [eax]
    }
    c.edx = R32(0x8C82D0u);  // 005184D5 mov edx, [0x008C82D0]
    W32(c.eax + 0xCu, c.edx);  // 005184DB mov [eax+0x0C], edx
    c.eax = R32(0x921DBCu);  // 005184DE mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x4u);  // 005184E3 mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 005184E6 push ecx
    CallAt(c, 0x0011DB20, 0x005184EC);  // 005184E7 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005184EC add esp, 0x04
    if (c.eax == c.ebp) {  // 005184F1 jnz 0x005184F8
        c.eax = 0x922E94u;  // 005184F3 mov eax, 0x922E94
    }
    c.edi = 0x843114F9u;  // 005184F8 mov edi, 0x843114F9
    Push(c, 0x4FCDC42Eu);  // 005184FD push 0x4FCDC42E
    c.ecx = c.eax;  // 00518502 mov ecx, eax
    W32(c.esp + 0x2Cu, c.edi);  // 00518504 mov [esp+0x2C], edi
    CallAt(c, 0x004E9B30, 0x0051850D);  // 00518508 call 0x004E9B30
    c.esi = c.eax;  // 0051850D mov esi, eax
    c.edx = c.esp + 0x28u;  // 0051850F lea edx, [esp+0x28]
    Push(c, c.edx);  // 00518513 push edx
    c.eax = c.esp + 0x24u;  // 00518514 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00518518 push eax
    c.ecx = c.esi;  // 00518519 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00518520);  // 0051851B call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 00518520 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x20u);  // 00518523 mov eax, [esp+0x20]
    if (c.eax == c.ecx) {  // 00518529 jnz 0x00518546
        c.ecx = c.esp + 0x28u;  // 0051852B lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0051852F push ecx
        c.edx = c.esp + 0x24u;  // 00518530 lea edx, [esp+0x24]
        Push(c, c.edx);  // 00518534 push edx
        c.ecx = c.esi;  // 00518535 mov ecx, esi
        W32(c.esp + 0x30u, c.edi);  // 00518537 mov [esp+0x30], edi
        W32(c.esp + 0x34u, c.ebp);  // 0051853B mov [esp+0x34], ebp
        CallAt(c, 0x004608A0, 0x00518544);  // 0051853F call 0x004608A0
        c.eax = R32(c.eax);  // 00518544 mov eax, [eax]
    }
    c.ecx = R32(0x8C8288u);  // 00518546 mov ecx, [0x008C8288]
    W32(c.eax + 0xCu, c.ecx);  // 0051854C mov [eax+0x0C], ecx
    c.ecx = c.esp + 0x40u;  // 0051854F lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00518553 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00518560);  // 0051855B call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 00518560 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 00518564 pop edi
    c.esi = Pop(c);  // 00518565 pop esi
    c.ebp = Pop(c);  // 00518566 pop ebp
    c.ebx = Pop(c);  // 00518567 pop ebx
    W32(c.fs_base, c.ecx);  // 00518568 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x2Cu;  // 0051856F add esp, 0x2C
    return Ret(c);  // 00518572 ret
}

// BroLvl_kasserine_pass_InitLevelHashTable (0051A830): fills the level object's hash map (hash to value); calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE
void BroLvl_kasserine_pass_InitLevelHashTable(X86Context& c) {
    Push(c, c.ebp);  // 0051A830 push ebp
    c.ebp = c.esp;  // 0051A831 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0051A833 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 0051A836 sub esp, 0x10
    c.ecx = R32(0x921DBCu);  // 0051A839 mov ecx, [0x00921DBC]
    Push(c, c.ebx);  // 0051A83F push ebx
    Push(c, c.ebp);  // 0051A840 push ebp
    Push(c, c.esi);  // 0051A841 push esi
    Push(c, c.edi);  // 0051A842 push edi
    c.eax = c.esp + 0x10u;  // 0051A843 lea eax, [esp+0x10]
    c.ebx = 0x555537BDu;  // 0051A847 mov ebx, 0x555537BD
    c.edi = 0x69EB9ABAu;  // 0051A84C mov edi, 0x69EB9ABA
    Push(c, c.eax);  // 0051A851 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051A852 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 0051A858 mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 0051A85C mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x0051A865);  // 0051A860 call 0x004641E0
    c.ecx = c.esp + 0x18u;  // 0051A865 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0051A869 push ecx
    c.esi = c.eax;  // 0051A86A mov esi, eax
    c.edx = c.esp + 0x14u;  // 0051A86C lea edx, [esp+0x14]
    Push(c, c.edx);  // 0051A870 push edx
    c.ecx = c.esi;  // 0051A871 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051A878);  // 0051A873 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0051A878 mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 0051A87C mov ecx, [esi+0x08]
    c.ebp = 0u;  // 0051A87F xor ebp, ebp
    if (c.eax == c.ecx) {  // 0051A883 jnz 0x0051A8A0
        c.eax = c.esp + 0x18u;  // 0051A885 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051A889 push eax
        c.ecx = c.esp + 0x14u;  // 0051A88A lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051A88E push ecx
        c.ecx = c.esi;  // 0051A88F mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0051A891 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0051A895 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0051A89E);  // 0051A899 call 0x004608A0
        c.eax = R32(c.eax);  // 0051A89E mov eax, [eax]
    }
    c.edx = R32(0x8C83F0u);  // 0051A8A0 mov edx, [0x008C83F0]
    W32(c.eax + 0xCu, c.edx);  // 0051A8A6 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051A8A9 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051A8AF lea eax, [esp+0x18]
    c.ebx = 0x555537BEu;  // 0051A8B3 mov ebx, 0x555537BE
    Push(c, c.eax);  // 0051A8B8 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051A8B9 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0051A8BF mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0051A8C3 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051A8CC);  // 0051A8C7 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051A8CC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051A8D0 push ecx
    c.esi = c.eax;  // 0051A8D1 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051A8D3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051A8D7 push edx
    c.ecx = c.esi;  // 0051A8D8 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051A8DF);  // 0051A8DA call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051A8DF mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051A8E6 jnz 0x0051A903
        c.eax = c.esp + 0x18u;  // 0051A8E8 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051A8EC push eax
        c.ecx = c.esp + 0x14u;  // 0051A8ED lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051A8F1 push ecx
        c.ecx = c.esi;  // 0051A8F2 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0051A8F4 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0051A8F8 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0051A901);  // 0051A8FC call 0x004608A0
        c.eax = R32(c.eax);  // 0051A901 mov eax, [eax]
    }
    c.edx = R32(0x8C83FCu);  // 0051A903 mov edx, [0x008C83FC]
    W32(c.eax + 0xCu, c.edx);  // 0051A909 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051A90C mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051A912 lea eax, [esp+0x18]
    c.ebx = 0x555537BFu;  // 0051A916 mov ebx, 0x555537BF
    Push(c, c.eax);  // 0051A91B push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051A91C add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0051A922 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0051A926 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051A92F);  // 0051A92A call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051A92F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051A933 push ecx
    c.esi = c.eax;  // 0051A934 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051A936 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051A93A push edx
    c.ecx = c.esi;  // 0051A93B mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051A942);  // 0051A93D call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051A942 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051A949 jnz 0x0051A966
        c.eax = c.esp + 0x18u;  // 0051A94B lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051A94F push eax
        c.ecx = c.esp + 0x14u;  // 0051A950 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051A954 push ecx
        c.ecx = c.esi;  // 0051A955 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0051A957 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0051A95B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0051A964);  // 0051A95F call 0x004608A0
        c.eax = R32(c.eax);  // 0051A964 mov eax, [eax]
    }
    c.edx = R32(0x8C83FCu);  // 0051A966 mov edx, [0x008C83FC]
    W32(c.eax + 0xCu, c.edx);  // 0051A96C mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051A96F mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051A975 lea eax, [esp+0x18]
    c.ebx = 0x6CE9B0BCu;  // 0051A979 mov ebx, 0x6CE9B0BC
    Push(c, c.eax);  // 0051A97E push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051A97F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0051A985 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0051A989 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051A992);  // 0051A98D call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051A992 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051A996 push ecx
    c.esi = c.eax;  // 0051A997 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051A999 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051A99D push edx
    c.ecx = c.esi;  // 0051A99E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051A9A5);  // 0051A9A0 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051A9A5 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051A9AC jnz 0x0051A9C9
        c.eax = c.esp + 0x18u;  // 0051A9AE lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051A9B2 push eax
        c.ecx = c.esp + 0x14u;  // 0051A9B3 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051A9B7 push ecx
        c.ecx = c.esi;  // 0051A9B8 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0051A9BA mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0051A9BE mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0051A9C7);  // 0051A9C2 call 0x004608A0
        c.eax = R32(c.eax);  // 0051A9C7 mov eax, [eax]
    }
    c.edx = R32(0x8C8408u);  // 0051A9C9 mov edx, [0x008C8408]
    W32(c.eax + 0xCu, c.edx);  // 0051A9CF mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051A9D2 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051A9D8 lea eax, [esp+0x18]
    c.ebx = 0x77B45ACu;  // 0051A9DC mov ebx, 0x77B45AC
    Push(c, c.eax);  // 0051A9E1 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051A9E2 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0051A9E8 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0051A9EC mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051A9F5);  // 0051A9F0 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051A9F5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051A9F9 push ecx
    c.esi = c.eax;  // 0051A9FA mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051A9FC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051AA00 push edx
    c.ecx = c.esi;  // 0051AA01 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051AA08);  // 0051AA03 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051AA08 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051AA0F jnz 0x0051AA2C
        c.eax = c.esp + 0x18u;  // 0051AA11 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051AA15 push eax
        c.ecx = c.esp + 0x14u;  // 0051AA16 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051AA1A push ecx
        c.ecx = c.esi;  // 0051AA1B mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0051AA1D mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0051AA21 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0051AA2A);  // 0051AA25 call 0x004608A0
        c.eax = R32(c.eax);  // 0051AA2A mov eax, [eax]
    }
    c.edx = R32(0x8C8414u);  // 0051AA2C mov edx, [0x008C8414]
    W32(c.eax + 0xCu, c.edx);  // 0051AA32 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051AA35 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051AA3B lea eax, [esp+0x18]
    c.ebx = 0xED16BD53u;  // 0051AA3F mov ebx, 0xED16BD53
    Push(c, c.eax);  // 0051AA44 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051AA45 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0051AA4B mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0051AA4F mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051AA58);  // 0051AA53 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051AA58 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051AA5C push ecx
    c.esi = c.eax;  // 0051AA5D mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051AA5F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051AA63 push edx
    c.ecx = c.esi;  // 0051AA64 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051AA6B);  // 0051AA66 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051AA6B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051AA72 jnz 0x0051AA8F
        c.eax = c.esp + 0x18u;  // 0051AA74 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051AA78 push eax
        c.ecx = c.esp + 0x14u;  // 0051AA79 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051AA7D push ecx
        c.ecx = c.esi;  // 0051AA7E mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0051AA80 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0051AA84 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0051AA8D);  // 0051AA88 call 0x004608A0
        c.eax = R32(c.eax);  // 0051AA8D mov eax, [eax]
    }
    c.edx = R32(0x8C8420u);  // 0051AA8F mov edx, [0x008C8420]
    W32(c.eax + 0xCu, c.edx);  // 0051AA95 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051AA98 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051AA9E lea eax, [esp+0x18]
    c.ebx = 0xA2D7B169u;  // 0051AAA2 mov ebx, 0xA2D7B169
    Push(c, c.eax);  // 0051AAA7 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051AAA8 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0051AAAE mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0051AAB2 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051AABB);  // 0051AAB6 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051AABB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051AABF push ecx
    c.esi = c.eax;  // 0051AAC0 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051AAC2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051AAC6 push edx
    c.ecx = c.esi;  // 0051AAC7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051AACE);  // 0051AAC9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051AACE mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051AAD5 jnz 0x0051AAF2
        c.eax = c.esp + 0x18u;  // 0051AAD7 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051AADB push eax
        c.ecx = c.esp + 0x14u;  // 0051AADC lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051AAE0 push ecx
        c.ecx = c.esi;  // 0051AAE1 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0051AAE3 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0051AAE7 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0051AAF0);  // 0051AAEB call 0x004608A0
        c.eax = R32(c.eax);  // 0051AAF0 mov eax, [eax]
    }
    c.edx = R32(0x8C842Cu);  // 0051AAF2 mov edx, [0x008C842C]
    W32(c.eax + 0xCu, c.edx);  // 0051AAF8 mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051AAFB mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051AB01 lea eax, [esp+0x18]
    c.ebx = 0x77B45B2u;  // 0051AB05 mov ebx, 0x77B45B2
    Push(c, c.eax);  // 0051AB0A push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051AB0B add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0051AB11 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0051AB15 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051AB1E);  // 0051AB19 call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051AB1E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051AB22 push ecx
    c.esi = c.eax;  // 0051AB23 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051AB25 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051AB29 push edx
    c.ecx = c.esi;  // 0051AB2A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051AB31);  // 0051AB2C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051AB31 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051AB38 jnz 0x0051AB55
        c.eax = c.esp + 0x18u;  // 0051AB3A lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051AB3E push eax
        c.ecx = c.esp + 0x14u;  // 0051AB3F lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051AB43 push ecx
        c.ecx = c.esi;  // 0051AB44 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0051AB46 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0051AB4A mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0051AB53);  // 0051AB4E call 0x004608A0
        c.eax = R32(c.eax);  // 0051AB53 mov eax, [eax]
    }
    c.edx = R32(0x8C8438u);  // 0051AB55 mov edx, [0x008C8438]
    W32(c.eax + 0xCu, c.edx);  // 0051AB5B mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051AB5E mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051AB64 lea eax, [esp+0x18]
    c.ebx = 0xED16C553u;  // 0051AB68 mov ebx, 0xED16C553
    Push(c, c.eax);  // 0051AB6D push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051AB6E add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0051AB74 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0051AB78 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051AB81);  // 0051AB7C call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051AB81 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051AB85 push ecx
    c.esi = c.eax;  // 0051AB86 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051AB88 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051AB8C push edx
    c.ecx = c.esi;  // 0051AB8D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051AB94);  // 0051AB8F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051AB94 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051AB9B jnz 0x0051ABB8
        c.eax = c.esp + 0x18u;  // 0051AB9D lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051ABA1 push eax
        c.ecx = c.esp + 0x14u;  // 0051ABA2 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051ABA6 push ecx
        c.ecx = c.esi;  // 0051ABA7 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0051ABA9 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0051ABAD mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0051ABB6);  // 0051ABB1 call 0x004608A0
        c.eax = R32(c.eax);  // 0051ABB6 mov eax, [eax]
    }
    c.edx = R32(0x8C8444u);  // 0051ABB8 mov edx, [0x008C8444]
    W32(c.eax + 0xCu, c.edx);  // 0051ABBE mov [eax+0x0C], edx
    c.ecx = R32(0x921DBCu);  // 0051ABC1 mov ecx, [0x00921DBC]
    c.eax = c.esp + 0x18u;  // 0051ABC7 lea eax, [esp+0x18]
    c.ebx = 0xA2D8B169u;  // 0051ABCB mov ebx, 0xA2D8B169
    Push(c, c.eax);  // 0051ABD0 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0051ABD1 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0051ABD7 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0051ABDB mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0051ABE4);  // 0051ABDF call 0x004641E0
    c.ecx = c.esp + 0x10u;  // 0051ABE4 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0051ABE8 push ecx
    c.esi = c.eax;  // 0051ABE9 mov esi, eax
    c.edx = c.esp + 0x1Cu;  // 0051ABEB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0051ABEF push edx
    c.ecx = c.esi;  // 0051ABF0 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051ABF7);  // 0051ABF2 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0051ABF7 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051ABFE jnz 0x0051AC2C
        c.eax = c.esp + 0x18u;  // 0051AC00 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0051AC04 push eax
        c.ecx = c.esp + 0x14u;  // 0051AC05 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0051AC09 push ecx
        c.ecx = c.esi;  // 0051AC0A mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0051AC0C mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0051AC10 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0051AC19);  // 0051AC14 call 0x004608A0
        c.eax = R32(c.eax);  // 0051AC19 mov eax, [eax]
        c.edx = R32(0x8C8450u);  // 0051AC1B mov edx, [0x008C8450]
        W32(c.eax + 0xCu, c.edx);  // 0051AC21 mov [eax+0x0C], edx
        c.edi = Pop(c);  // 0051AC24 pop edi
        c.esi = Pop(c);  // 0051AC25 pop esi
        c.ebp = Pop(c);  // 0051AC26 pop ebp
        c.ebx = Pop(c);  // 0051AC27 pop ebx
        c.esp = c.ebp;  // 0051AC28 mov esp, ebp
        c.ebp = Pop(c);  // 0051AC2A pop ebp
        return Ret(c);  // 0051AC2B ret
    }
    c.ecx = R32(0x8C8450u);  // 0051AC2C mov ecx, [0x008C8450]
    c.edi = Pop(c);  // 0051AC32 pop edi
    W32(c.eax + 0xCu, c.ecx);  // 0051AC33 mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 0051AC36 pop esi
    c.ebp = Pop(c);  // 0051AC37 pop ebp
    c.ebx = Pop(c);  // 0051AC38 pop ebx
    c.esp = c.ebp;  // 0051AC39 mov esp, ebp
    c.ebp = Pop(c);  // 0051AC3B pop ebp
    return Ret(c);  // 0051AC3C ret
}

// BroLvl_kasserine_pass_SetupStuartDrones (0051AC40): the texts passenger0, c_1stinfafr_lod1_multi_4, kasspass_stuart_drones, worldmodel_m1, G_TOMP_World; calls ScrString_AppendInt, Scr_HashScriptString, ScriptString_Release, HashMap_Index_PROLOGUE_4642B0, StringMap_Index_PROLOGUE_461230, ScriptString_SetText, StringMap_Index_PROLOGUE_461120, ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE; a loop; an SEH frame
void BroLvl_kasserine_pass_SetupStuartDrones(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0051AC40 push 0xFFFFFFFF
    Push(c, 0x34859Cu);  // 0051AC42 push 0x34859C
    c.eax = R32(c.fs_base);  // 0051AC47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0051AC4D push eax
    W32(c.fs_base, c.esp);  // 0051AC4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0051AC55 sub esp, 0x24
    Push(c, c.ebx);  // 0051AC58 push ebx
    Push(c, c.esi);  // 0051AC59 push esi
    c.ebx = 0u;  // 0051AC5A xor ebx, ebx
    c.esi = 0x1u;  // 0051AC5C mov esi, 0x01
    Push(c, c.edi);  // 0051AC61 push edi
    W32(c.esp + 0x14u, c.ebx);  // 0051AC62 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.esi);  // 0051AC66 mov [esp+0x18], esi
    W32(c.esp + 0x20u, c.ebx);  // 0051AC6A mov [esp+0x20], ebx
    W32(c.esp + 0x28u, c.esi);  // 0051AC6E mov [esp+0x28], esi
    c.edi = c.edi | 0xFFFFFFFFu;  // 0051AC72 or edi, 0xFFFFFFFF
loc_0051AC75:
    Push(c, c.esi);  // 0051AC75 push esi
    c.eax = c.esp + 0x14u;  // 0051AC76 lea eax, [esp+0x14]
    Push(c, 0x801880u);  // 0051AC7A push 0x801880
    Push(c, c.eax);  // 0051AC7F push eax
    CallAt(c, 0x0011A7D0, 0x0051AC85);  // 0051AC80 call 0x0011A7D0
    Push(c, c.eax);  // 0051AC85 push eax
    c.ecx = c.esp + 0x1Cu;  // 0051AC86 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0051AC8A push ecx
    W32(c.esp + 0x4Cu, c.ebx);  // 0051AC8B mov [esp+0x4C], ebx
    CallAt(c, 0x0011D8B0, 0x0051AC94);  // 0051AC8F call 0x0011D8B0
    c.esp = c.esp + 0x14u;  // 0051AC94 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0051AC97 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.edi);  // 0051AC9B mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0051ACA4);  // 0051AC9F call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 0051ACA4 mov ecx, [0x00921DBC]
    Push(c, 0x801BACu);  // 0051ACAA push 0x801BAC
    c.edx = c.esp + 0x18u;  // 0051ACAF lea edx, [esp+0x18]
    Push(c, c.edx);  // 0051ACB3 push edx
    c.eax = c.esp + 0x14u;  // 0051ACB4 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0051ACB8 push eax
    c.ecx = c.ecx + 0x814u;  // 0051ACB9 add ecx, 0x814
    CallAt(c, 0x004642B0, 0x0051ACC4);  // 0051ACBF call 0x004642B0
    c.ecx = c.eax;  // 0051ACC4 mov ecx, eax
    CallAt(c, 0x00461230, 0x0051ACCB);  // 0051ACC6 call 0x00461230
    c.ecx = c.eax;  // 0051ACCB mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051ACD2);  // 0051ACCD call 0x0011DD20
    Push(c, 0x801BACu);  // 0051ACD2 push 0x801BAC
    c.ecx = c.esp + 0x1Cu;  // 0051ACD7 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0051ACDB push ecx
    c.ecx = R32(0x921DBCu);  // 0051ACDC mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x14u;  // 0051ACE2 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0051ACE6 push edx
    c.ecx = c.ecx + 0x814u;  // 0051ACE7 add ecx, 0x814
    CallAt(c, 0x004642B0, 0x0051ACF2);  // 0051ACED call 0x004642B0
    c.ecx = c.eax;  // 0051ACF2 mov ecx, eax
    CallAt(c, 0x00461230, 0x0051ACF9);  // 0051ACF4 call 0x00461230
    c.ecx = c.eax;  // 0051ACF9 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051AD00);  // 0051ACFB call 0x0011DD20
    c.ecx = R32(0x921DBCu);  // 0051AD00 mov ecx, [0x00921DBC]
    Push(c, 0x7FFA70u);  // 0051AD06 push 0x7FFA70
    c.eax = c.esp + 0x10u;  // 0051AD0B lea eax, [esp+0x10]
    Push(c, c.eax);  // 0051AD0F push eax
    c.ecx = c.ecx + 0x238u;  // 0051AD10 add ecx, 0x238
    CallAt(c, 0x00461120, 0x0051AD1B);  // 0051AD16 call 0x00461120
    c.ecx = c.eax;  // 0051AD1B mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051AD22);  // 0051AD1D call 0x0011DD20
    Push(c, 0x7F8584u);  // 0051AD22 push 0x7F8584
    c.ecx = c.esp + 0x24u;  // 0051AD27 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0051AD2B push ecx
    c.ecx = R32(0x921DBCu);  // 0051AD2C mov ecx, [0x00921DBC]
    c.edx = c.esp + 0x14u;  // 0051AD32 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0051AD36 push edx
    c.ecx = c.ecx + 0x274u;  // 0051AD37 add ecx, 0x274
    CallAt(c, 0x004642B0, 0x0051AD42);  // 0051AD3D call 0x004642B0
    c.ecx = c.eax;  // 0051AD42 mov ecx, eax
    CallAt(c, 0x00461230, 0x0051AD49);  // 0051AD44 call 0x00461230
    c.ecx = c.eax;  // 0051AD49 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051AD50);  // 0051AD4B call 0x0011DD20
    Push(c, 0x801B9Cu);  // 0051AD50 push 0x801B9C
    c.eax = c.esp + 0x2Cu;  // 0051AD55 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0051AD59 push eax
    c.ecx = c.esp + 0x14u;  // 0051AD5A lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0051AD5E push ecx
    c.ecx = R32(0x921DBCu);  // 0051AD5F mov ecx, [0x00921DBC]
    c.ecx = c.ecx + 0x274u;  // 0051AD65 add ecx, 0x274
    CallAt(c, 0x004642B0, 0x0051AD70);  // 0051AD6B call 0x004642B0
    c.ecx = c.eax;  // 0051AD70 mov ecx, eax
    CallAt(c, 0x00461230, 0x0051AD77);  // 0051AD72 call 0x00461230
    c.ecx = c.eax;  // 0051AD77 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0051AD7E);  // 0051AD79 call 0x0011DD20
    c.esi = c.esi + 1u;  // 0051AD7E inc esi
    if (int32_t(c.esi) <= int32_t(0x6u)) goto loc_0051AC75;  // 0051AD82 jle 0x0051AC75
    c.edx = R32(0x921DBCu);  // 0051AD88 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x4u);  // 0051AD8E mov eax, [edx+0x04]
    Push(c, c.eax);  // 0051AD91 push eax
    CallAt(c, 0x0011DB20, 0x0051AD97);  // 0051AD92 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0051AD97 add esp, 0x04
    if (c.eax == c.ebx) {  // 0051AD9C jnz 0x0051ADA3
        c.eax = 0x922E94u;  // 0051AD9E mov eax, 0x922E94
    }
    c.edi = 0x843114F5u;  // 0051ADA3 mov edi, 0x843114F5
    Push(c, 0x4FCDC42Eu);  // 0051ADA8 push 0x4FCDC42E
    c.ecx = c.eax;  // 0051ADAD mov ecx, eax
    W32(c.esp + 0x2Cu, c.edi);  // 0051ADAF mov [esp+0x2C], edi
    CallAt(c, 0x004E9B30, 0x0051ADB8);  // 0051ADB3 call 0x004E9B30
    c.ecx = c.esp + 0x28u;  // 0051ADB8 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0051ADBC push ecx
    c.esi = c.eax;  // 0051ADBD mov esi, eax
    c.edx = c.esp + 0x24u;  // 0051ADBF lea edx, [esp+0x24]
    Push(c, c.edx);  // 0051ADC3 push edx
    c.ecx = c.esi;  // 0051ADC4 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051ADCB);  // 0051ADC6 call 0x0045E6D0
    c.eax = R32(c.esp + 0x20u);  // 0051ADCB mov eax, [esp+0x20]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051ADD2 jnz 0x0051ADEF
        c.eax = c.esp + 0x28u;  // 0051ADD4 lea eax, [esp+0x28]
        Push(c, c.eax);  // 0051ADD8 push eax
        c.ecx = c.esp + 0x24u;  // 0051ADD9 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0051ADDD push ecx
        c.ecx = c.esi;  // 0051ADDE mov ecx, esi
        W32(c.esp + 0x30u, c.edi);  // 0051ADE0 mov [esp+0x30], edi
        W32(c.esp + 0x34u, c.ebx);  // 0051ADE4 mov [esp+0x34], ebx
        CallAt(c, 0x004608A0, 0x0051ADED);  // 0051ADE8 call 0x004608A0
        c.eax = R32(c.eax);  // 0051ADED mov eax, [eax]
    }
    c.edx = R32(0x8C8228u);  // 0051ADEF mov edx, [0x008C8228]
    W32(c.eax + 0xCu, c.edx);  // 0051ADF5 mov [eax+0x0C], edx
    c.eax = R32(0x921DBCu);  // 0051ADF8 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x4u);  // 0051ADFD mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 0051AE00 push ecx
    CallAt(c, 0x0011DB20, 0x0051AE06);  // 0051AE01 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0051AE06 add esp, 0x04
    if (c.eax == c.ebx) {  // 0051AE0B jnz 0x0051AE12
        c.eax = 0x922E94u;  // 0051AE0D mov eax, 0x922E94
    }
    c.edi = 0x843114F3u;  // 0051AE12 mov edi, 0x843114F3
    Push(c, 0x4FCDC42Eu);  // 0051AE17 push 0x4FCDC42E
    c.ecx = c.eax;  // 0051AE1C mov ecx, eax
    W32(c.esp + 0x2Cu, c.edi);  // 0051AE1E mov [esp+0x2C], edi
    CallAt(c, 0x004E9B30, 0x0051AE27);  // 0051AE22 call 0x004E9B30
    c.esi = c.eax;  // 0051AE27 mov esi, eax
    c.edx = c.esp + 0x28u;  // 0051AE29 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0051AE2D push edx
    c.eax = c.esp + 0x24u;  // 0051AE2E lea eax, [esp+0x24]
    Push(c, c.eax);  // 0051AE32 push eax
    c.ecx = c.esi;  // 0051AE33 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051AE3A);  // 0051AE35 call 0x0045E6D0
    c.eax = R32(c.esp + 0x20u);  // 0051AE3A mov eax, [esp+0x20]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051AE41 jnz 0x0051AE5E
        c.ecx = c.esp + 0x28u;  // 0051AE43 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0051AE47 push ecx
        c.edx = c.esp + 0x24u;  // 0051AE48 lea edx, [esp+0x24]
        Push(c, c.edx);  // 0051AE4C push edx
        c.ecx = c.esi;  // 0051AE4D mov ecx, esi
        W32(c.esp + 0x30u, c.edi);  // 0051AE4F mov [esp+0x30], edi
        W32(c.esp + 0x34u, c.ebx);  // 0051AE53 mov [esp+0x34], ebx
        CallAt(c, 0x004608A0, 0x0051AE5C);  // 0051AE57 call 0x004608A0
        c.eax = R32(c.eax);  // 0051AE5C mov eax, [eax]
    }
    c.ecx = R32(0x8C8234u);  // 0051AE5E mov ecx, [0x008C8234]
    W32(c.eax + 0xCu, c.ecx);  // 0051AE64 mov [eax+0x0C], ecx
    c.edx = R32(0x921DBCu);  // 0051AE67 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x4u);  // 0051AE6D mov eax, [edx+0x04]
    Push(c, c.eax);  // 0051AE70 push eax
    CallAt(c, 0x0011DB20, 0x0051AE76);  // 0051AE71 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0051AE76 add esp, 0x04
    if (c.eax == c.ebx) {  // 0051AE7B jnz 0x0051AE82
        c.eax = 0x922E94u;  // 0051AE7D mov eax, 0x922E94
    }
    c.edi = 0x843114F1u;  // 0051AE82 mov edi, 0x843114F1
    Push(c, 0x4FCDC42Eu);  // 0051AE87 push 0x4FCDC42E
    c.ecx = c.eax;  // 0051AE8C mov ecx, eax
    W32(c.esp + 0x2Cu, c.edi);  // 0051AE8E mov [esp+0x2C], edi
    CallAt(c, 0x004E9B30, 0x0051AE97);  // 0051AE92 call 0x004E9B30
    c.ecx = c.esp + 0x28u;  // 0051AE97 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0051AE9B push ecx
    c.esi = c.eax;  // 0051AE9C mov esi, eax
    c.edx = c.esp + 0x24u;  // 0051AE9E lea edx, [esp+0x24]
    Push(c, c.edx);  // 0051AEA2 push edx
    c.ecx = c.esi;  // 0051AEA3 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051AEAA);  // 0051AEA5 call 0x0045E6D0
    c.eax = R32(c.esp + 0x20u);  // 0051AEAA mov eax, [esp+0x20]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051AEB1 jnz 0x0051AECE
        c.eax = c.esp + 0x28u;  // 0051AEB3 lea eax, [esp+0x28]
        Push(c, c.eax);  // 0051AEB7 push eax
        c.ecx = c.esp + 0x24u;  // 0051AEB8 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0051AEBC push ecx
        c.ecx = c.esi;  // 0051AEBD mov ecx, esi
        W32(c.esp + 0x30u, c.edi);  // 0051AEBF mov [esp+0x30], edi
        W32(c.esp + 0x34u, c.ebx);  // 0051AEC3 mov [esp+0x34], ebx
        CallAt(c, 0x004608A0, 0x0051AECC);  // 0051AEC7 call 0x004608A0
        c.eax = R32(c.eax);  // 0051AECC mov eax, [eax]
    }
    c.edx = R32(0x8C8240u);  // 0051AECE mov edx, [0x008C8240]
    W32(c.eax + 0xCu, c.edx);  // 0051AED4 mov [eax+0x0C], edx
    c.eax = R32(0x921DBCu);  // 0051AED7 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x4u);  // 0051AEDC mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 0051AEDF push ecx
    CallAt(c, 0x0011DB20, 0x0051AEE5);  // 0051AEE0 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0051AEE5 add esp, 0x04
    if (c.eax == c.ebx) {  // 0051AEEA jnz 0x0051AEF1
        c.eax = 0x922E94u;  // 0051AEEC mov eax, 0x922E94
    }
    c.edi = 0x843114FFu;  // 0051AEF1 mov edi, 0x843114FF
    Push(c, 0x4FCDC42Eu);  // 0051AEF6 push 0x4FCDC42E
    c.ecx = c.eax;  // 0051AEFB mov ecx, eax
    W32(c.esp + 0x2Cu, c.edi);  // 0051AEFD mov [esp+0x2C], edi
    CallAt(c, 0x004E9B30, 0x0051AF06);  // 0051AF01 call 0x004E9B30
    c.esi = c.eax;  // 0051AF06 mov esi, eax
    c.edx = c.esp + 0x28u;  // 0051AF08 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0051AF0C push edx
    c.eax = c.esp + 0x24u;  // 0051AF0D lea eax, [esp+0x24]
    Push(c, c.eax);  // 0051AF11 push eax
    c.ecx = c.esi;  // 0051AF12 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051AF19);  // 0051AF14 call 0x0045E6D0
    c.eax = R32(c.esp + 0x20u);  // 0051AF19 mov eax, [esp+0x20]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051AF20 jnz 0x0051AF3D
        c.ecx = c.esp + 0x28u;  // 0051AF22 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0051AF26 push ecx
        c.edx = c.esp + 0x24u;  // 0051AF27 lea edx, [esp+0x24]
        Push(c, c.edx);  // 0051AF2B push edx
        c.ecx = c.esi;  // 0051AF2C mov ecx, esi
        W32(c.esp + 0x30u, c.edi);  // 0051AF2E mov [esp+0x30], edi
        W32(c.esp + 0x34u, c.ebx);  // 0051AF32 mov [esp+0x34], ebx
        CallAt(c, 0x004608A0, 0x0051AF3B);  // 0051AF36 call 0x004608A0
        c.eax = R32(c.eax);  // 0051AF3B mov eax, [eax]
    }
    c.ecx = R32(0x8C824Cu);  // 0051AF3D mov ecx, [0x008C824C]
    W32(c.eax + 0xCu, c.ecx);  // 0051AF43 mov [eax+0x0C], ecx
    c.edx = R32(0x921DBCu);  // 0051AF46 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x4u);  // 0051AF4C mov eax, [edx+0x04]
    Push(c, c.eax);  // 0051AF4F push eax
    CallAt(c, 0x0011DB20, 0x0051AF55);  // 0051AF50 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0051AF55 add esp, 0x04
    if (c.eax == c.ebx) {  // 0051AF5A jnz 0x0051AF61
        c.eax = 0x922E94u;  // 0051AF5C mov eax, 0x922E94
    }
    c.edi = 0x843114FDu;  // 0051AF61 mov edi, 0x843114FD
    Push(c, 0x4FCDC42Eu);  // 0051AF66 push 0x4FCDC42E
    c.ecx = c.eax;  // 0051AF6B mov ecx, eax
    W32(c.esp + 0x2Cu, c.edi);  // 0051AF6D mov [esp+0x2C], edi
    CallAt(c, 0x004E9B30, 0x0051AF76);  // 0051AF71 call 0x004E9B30
    c.ecx = c.esp + 0x28u;  // 0051AF76 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0051AF7A push ecx
    c.esi = c.eax;  // 0051AF7B mov esi, eax
    c.edx = c.esp + 0x24u;  // 0051AF7D lea edx, [esp+0x24]
    Push(c, c.edx);  // 0051AF81 push edx
    c.ecx = c.esi;  // 0051AF82 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051AF89);  // 0051AF84 call 0x0045E6D0
    c.eax = R32(c.esp + 0x20u);  // 0051AF89 mov eax, [esp+0x20]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051AF90 jnz 0x0051AFAD
        c.eax = c.esp + 0x28u;  // 0051AF92 lea eax, [esp+0x28]
        Push(c, c.eax);  // 0051AF96 push eax
        c.ecx = c.esp + 0x24u;  // 0051AF97 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0051AF9B push ecx
        c.ecx = c.esi;  // 0051AF9C mov ecx, esi
        W32(c.esp + 0x30u, c.edi);  // 0051AF9E mov [esp+0x30], edi
        W32(c.esp + 0x34u, c.ebx);  // 0051AFA2 mov [esp+0x34], ebx
        CallAt(c, 0x004608A0, 0x0051AFAB);  // 0051AFA6 call 0x004608A0
        c.eax = R32(c.eax);  // 0051AFAB mov eax, [eax]
    }
    c.edx = R32(0x8C8258u);  // 0051AFAD mov edx, [0x008C8258]
    W32(c.eax + 0xCu, c.edx);  // 0051AFB3 mov [eax+0x0C], edx
    c.eax = R32(0x921DBCu);  // 0051AFB6 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x4u);  // 0051AFBB mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 0051AFBE push ecx
    CallAt(c, 0x0011DB20, 0x0051AFC4);  // 0051AFBF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0051AFC4 add esp, 0x04
    if (c.eax == c.ebx) {  // 0051AFC9 jnz 0x0051AFD0
        c.eax = 0x922E94u;  // 0051AFCB mov eax, 0x922E94
    }
    c.edi = 0x843114FBu;  // 0051AFD0 mov edi, 0x843114FB
    Push(c, 0x4FCDC42Eu);  // 0051AFD5 push 0x4FCDC42E
    c.ecx = c.eax;  // 0051AFDA mov ecx, eax
    W32(c.esp + 0x2Cu, c.edi);  // 0051AFDC mov [esp+0x2C], edi
    CallAt(c, 0x004E9B30, 0x0051AFE5);  // 0051AFE0 call 0x004E9B30
    c.esi = c.eax;  // 0051AFE5 mov esi, eax
    c.edx = c.esp + 0x28u;  // 0051AFE7 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0051AFEB push edx
    c.eax = c.esp + 0x24u;  // 0051AFEC lea eax, [esp+0x24]
    Push(c, c.eax);  // 0051AFF0 push eax
    c.ecx = c.esi;  // 0051AFF1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0051AFF8);  // 0051AFF3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x20u);  // 0051AFF8 mov eax, [esp+0x20]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0051AFFF jnz 0x0051B037
        c.ecx = c.esp + 0x28u;  // 0051B001 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0051B005 push ecx
        c.edx = c.esp + 0x1Cu;  // 0051B006 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 0051B00A push edx
        c.ecx = c.esi;  // 0051B00B mov ecx, esi
        W32(c.esp + 0x30u, c.edi);  // 0051B00D mov [esp+0x30], edi
        W32(c.esp + 0x34u, c.ebx);  // 0051B011 mov [esp+0x34], ebx
        CallAt(c, 0x004608A0, 0x0051B01A);  // 0051B015 call 0x004608A0
        c.eax = R32(c.eax);  // 0051B01A mov eax, [eax]
        c.ecx = R32(0x8C8264u);  // 0051B01C mov ecx, [0x008C8264]
        c.edi = Pop(c);  // 0051B022 pop edi
        c.esi = Pop(c);  // 0051B023 pop esi
        W32(c.eax + 0xCu, c.ecx);  // 0051B024 mov [eax+0x0C], ecx
        c.ebx = Pop(c);  // 0051B027 pop ebx
        c.ecx = R32(c.esp + 0x24u);  // 0051B028 mov ecx, [esp+0x24]
        W32(c.fs_base, c.ecx);  // 0051B02C mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x30u;  // 0051B033 add esp, 0x30
        return Ret(c);  // 0051B036 ret
    }
    c.edx = R32(0x8C8264u);  // 0051B037 mov edx, [0x008C8264]
    c.ecx = R32(c.esp + 0x30u);  // 0051B03D mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 0051B041 pop edi
    c.esi = Pop(c);  // 0051B042 pop esi
    W32(c.eax + 0xCu, c.edx);  // 0051B043 mov [eax+0x0C], edx
    c.ebx = Pop(c);  // 0051B046 pop ebx
    W32(c.fs_base, c.ecx);  // 0051B047 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x30u;  // 0051B04E add esp, 0x30
    return Ret(c);  // 0051B051 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00500340) { decomp::BroLvl_kasserine_pass_Event3TigerBattleGoals(ctx); }
DECOMP_FUNC(0050A2E0) { decomp::BroLvl_kasserine_pass_AxisSpawnThread(ctx); }
DECOMP_FUNC(005180E0) { decomp::BroLvl_kasserine_pass_SetupConvoyStuartDrones(ctx); }
DECOMP_FUNC(0051A830) { decomp::BroLvl_kasserine_pass_InitLevelHashTable(ctx); }
DECOMP_FUNC(0051AC40) { decomp::BroLvl_kasserine_pass_SetupStuartDrones(ctx); }
