// script / PIANLUPO mission section, agent 1 round 80: pianlupo level script functions (one per code shape; the functions of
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

// BroLvl_piano_lupo_Ev4Walkers_WaitNotifyLoop_60BE20 (0060BE20): the texts walker1, targetname, ev4_walkgoal_1a, goal, ev4_walkgoal_1b, walker2, ev4_walkgoal_2a, ev4_walkgoal_2b; calls ScriptString_Equals, ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName; the script interface's 0x922188, 0x922DF4, 0x9221CC, 0x922688; a loop; an SEH frame
void BroLvl_piano_lupo_Ev4Walkers_WaitNotifyLoop_60BE20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0060BE20 push 0xFFFFFFFF
    Push(c, 0x35397Au);  // 0060BE22 push 0x35397A
    c.eax = R32(c.fs_base);  // 0060BE27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0060BE2D push eax
    W32(c.fs_base, c.esp);  // 0060BE2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0060BE35 sub esp, 0x18
    Push(c, c.ebx);  // 0060BE38 push ebx
    Push(c, c.esi);  // 0060BE39 push esi
    c.esi = R32(c.esp + 0x30u);  // 0060BE3A mov esi, [esp+0x30]
    Push(c, 0x6730AE8u);  // 0060BE3E push 0x6730AE8
    c.ebx = 0u;  // 0060BE43 xor ebx, ebx
    Push(c, c.esi);  // 0060BE45 push esi
    W32(c.esp + 0x30u, c.ebx);  // 0060BE46 mov [esp+0x30], ebx
    CallAt(c, R32(0x922188u), 0x0060BE50);  // 0060BE4A call [0x00922188]
    c.eax = R32(0x921F04u);  // 0060BE50 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0060BE55 add esp, 0x08
    if (c.eax != c.ebx) {  // 0060BE5A jz 0x0060BE61
        c.eax = c.eax + 0x4u;  // 0060BE5C add eax, 0x04
        goto loc_0060BE63;  // 0060BE5F jmp 0x0060BE63
    }
    c.eax = 0u;  // 0060BE61 xor eax, eax
loc_0060BE63:
    c.eax = R32(c.eax);  // 0060BE63 mov eax, [eax]
    Push(c, 0x1917D5F0u);  // 0060BE65 push 0x1917D5F0
    Push(c, c.eax);  // 0060BE6A push eax
    CallAt(c, R32(0x922188u), 0x0060BE71);  // 0060BE6B call [0x00922188]
    c.eax = R32(0x921F04u);  // 0060BE71 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0060BE76 add esp, 0x08
    if (c.eax != c.ebx) {  // 0060BE7B jz 0x0060BE82
        c.eax = c.eax + 0x4u;  // 0060BE7D add eax, 0x04
        goto loc_0060BE84;  // 0060BE80 jmp 0x0060BE84
    }
    c.eax = 0u;  // 0060BE82 xor eax, eax
loc_0060BE84:
    c.eax = R32(c.eax);  // 0060BE84 mov eax, [eax]
    Push(c, 0xCE166F92u);  // 0060BE86 push 0xCE166F92
    Push(c, c.eax);  // 0060BE8B push eax
    CallAt(c, R32(0x922188u), 0x0060BE92);  // 0060BE8C call [0x00922188]
    Push(c, 0x40800000u);  // 0060BE92 push 0x40800000
    Push(c, c.esi);  // 0060BE97 push esi
    CallAt(c, R32(0x922DF4u), 0x0060BE9E);  // 0060BE98 call [0x00922DF4]
    c.eax = c.esp + 0x44u;  // 0060BE9E lea eax, [esp+0x44]
    Push(c, 0x80E788u);  // 0060BEA2 push 0x80E788
    Push(c, c.eax);  // 0060BEA7 push eax
    CallAt(c, 0x0011D7C0, 0x0060BEAD);  // 0060BEA8 call 0x0011D7C0
    c.esp = c.esp + 0x18u;  // 0060BEAD add esp, 0x18
    if ((c.eax & 0xFF) == 0) goto loc_0060BFD5;  // 0060BEB2 jz 0x0060BFD5
    goto loc_0060BEC0;  // 0060BEB8 jmp 0x0060BEC0
loc_0060BEC0:
    Push(c, 0x82DDA8u);  // 0060BEC0 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0060BEC5 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0060BECE);  // 0060BEC9 call 0x0011EB50
    Push(c, 0x80E778u);  // 0060BECE push 0x80E778
    c.ecx = c.esp + 0xCu;  // 0060BED3 lea ecx, [esp+0x0C]
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0060BED7 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011EB50, 0x0060BEE1);  // 0060BEDC call 0x0011EB50
    Push(c, c.ebx);  // 0060BEE1 push ebx
    Push(c, c.ebx);  // 0060BEE2 push ebx
    c.ecx = c.esp + 0x14u;  // 0060BEE3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0060BEE7 push ecx
    c.edx = c.esp + 0x14u;  // 0060BEE8 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0060BEEC push edx
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 0060BEED mov byte ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221CCu), 0x0060BEF8);  // 0060BEF2 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0060BEF8 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x30u, c.eax);  // 0060BEFE mov [esp+0x30], eax
    if (ua == ub) {  // 0060BF02 jnz 0x0060BF08
        W32(c.esp + 0x30u, c.ebx);  // 0060BF04 mov [esp+0x30], ebx
    }
    c.eax = c.esp + 0x30u;  // 0060BF08 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0060BF0C push eax
    Push(c, c.esi);  // 0060BF0D push esi
    CallAt(c, R32(0x922688u), 0x0060BF14);  // 0060BF0E call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0060BF14 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0060BF17 lea ecx, [esp+0x08]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0060BF1B mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D640, 0x0060BF25);  // 0060BF20 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0060BF25 lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0060BF29 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0060BF32);  // 0060BF2D call 0x0011D640
    Push(c, 0x83AD18u);  // 0060BF32 push 0x83AD18
    Push(c, c.ecx);  // 0060BF37 push ecx
    c.eax = c.esp;  // 0060BF38 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0060BF3A mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0060BF3E mov [eax], esi
    CallAt(c, 0x0011E750, 0x0060BF45);  // 0060BF40 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0060BF45 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0060BF48 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0060BF4D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0060BF56);  // 0060BF51 call 0x0011EB50
    Push(c, 0x80E768u);  // 0060BF56 push 0x80E768
    c.ecx = c.esp + 0x18u;  // 0060BF5B lea ecx, [esp+0x18]
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 0060BF5F mov byte ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011EB50, 0x0060BF69);  // 0060BF64 call 0x0011EB50
    Push(c, c.ebx);  // 0060BF69 push ebx
    Push(c, c.ebx);  // 0060BF6A push ebx
    c.ecx = c.esp + 0x20u;  // 0060BF6B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0060BF6F push ecx
    c.edx = c.esp + 0x20u;  // 0060BF70 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0060BF74 push edx
    W8(c.esp + 0x38u, uint8_t(0x4u));  // 0060BF75 mov byte ptr [esp+0x38], 0x04
    CallAt(c, R32(0x9221CCu), 0x0060BF80);  // 0060BF7A call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0060BF80 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 0060BF86 mov [esp+0x10], eax
    if (ua == ub) {  // 0060BF8A jnz 0x0060BF90
        W32(c.esp + 0x10u, c.ebx);  // 0060BF8C mov [esp+0x10], ebx
    }
    c.eax = c.esp + 0x10u;  // 0060BF90 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0060BF94 push eax
    Push(c, c.esi);  // 0060BF95 push esi
    CallAt(c, R32(0x922688u), 0x0060BF9C);  // 0060BF96 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0060BF9C add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0060BF9F lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x3u));  // 0060BFA3 mov byte ptr [esp+0x28], 0x03
    CallAt(c, 0x0011D640, 0x0060BFAD);  // 0060BFA8 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0060BFAD lea ecx, [esp+0x18]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0060BFB1 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0060BFBA);  // 0060BFB5 call 0x0011D640
    Push(c, 0x83AD18u);  // 0060BFBA push 0x83AD18
    Push(c, c.ecx);  // 0060BFBF push ecx
    c.eax = c.esp;  // 0060BFC0 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0060BFC2 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0060BFC6 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0060BFCD);  // 0060BFC8 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0060BFCD add esp, 0x08
    goto loc_0060BEC0;  // 0060BFD0 jmp 0x0060BEC0
loc_0060BFD5:
    c.ecx = c.esp + 0x34u;  // 0060BFD5 lea ecx, [esp+0x34]
    Push(c, 0x80E760u);  // 0060BFD9 push 0x80E760
    Push(c, c.ecx);  // 0060BFDE push ecx
    CallAt(c, 0x0011D7C0, 0x0060BFE4);  // 0060BFDF call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0060BFE4 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0060C105;  // 0060BFE9 jz 0x0060C105
loc_0060BFF0:
    Push(c, 0x82DDA8u);  // 0060BFF0 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0060BFF5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0060BFFE);  // 0060BFF9 call 0x0011EB50
    Push(c, 0x80E750u);  // 0060BFFE push 0x80E750
    c.ecx = c.esp + 0x1Cu;  // 0060C003 lea ecx, [esp+0x1C]
    W8(c.esp + 0x2Cu, uint8_t(0x5u));  // 0060C007 mov byte ptr [esp+0x2C], 0x05
    CallAt(c, 0x0011EB50, 0x0060C011);  // 0060C00C call 0x0011EB50
    Push(c, c.ebx);  // 0060C011 push ebx
    Push(c, c.ebx);  // 0060C012 push ebx
    c.edx = c.esp + 0x1Cu;  // 0060C013 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0060C017 push edx
    c.eax = c.esp + 0x24u;  // 0060C018 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0060C01C push eax
    W8(c.esp + 0x38u, uint8_t(0x6u));  // 0060C01D mov byte ptr [esp+0x38], 0x06
    CallAt(c, R32(0x9221CCu), 0x0060C028);  // 0060C022 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0060C028 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x30u, c.eax);  // 0060C02E mov [esp+0x30], eax
    if (ua == ub) {  // 0060C032 jnz 0x0060C038
        W32(c.esp + 0x30u, c.ebx);  // 0060C034 mov [esp+0x30], ebx
    }
    c.ecx = c.esp + 0x30u;  // 0060C038 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0060C03C push ecx
    Push(c, c.esi);  // 0060C03D push esi
    CallAt(c, R32(0x922688u), 0x0060C044);  // 0060C03E call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0060C044 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0060C047 lea ecx, [esp+0x18]
    W8(c.esp + 0x28u, uint8_t(0x5u));  // 0060C04B mov byte ptr [esp+0x28], 0x05
    CallAt(c, 0x0011D640, 0x0060C055);  // 0060C050 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0060C055 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0060C059 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0060C062);  // 0060C05D call 0x0011D640
    Push(c, 0x83AD18u);  // 0060C062 push 0x83AD18
    Push(c, c.ecx);  // 0060C067 push ecx
    c.eax = c.esp;  // 0060C068 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0060C06A mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0060C06E mov [eax], esi
    CallAt(c, 0x0011E750, 0x0060C075);  // 0060C070 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0060C075 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0060C078 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0060C07D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0060C086);  // 0060C081 call 0x0011EB50
    Push(c, 0x80E740u);  // 0060C086 push 0x80E740
    c.ecx = c.esp + 0x10u;  // 0060C08B lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x7u));  // 0060C08F mov byte ptr [esp+0x2C], 0x07
    CallAt(c, 0x0011EB50, 0x0060C099);  // 0060C094 call 0x0011EB50
    Push(c, c.ebx);  // 0060C099 push ebx
    Push(c, c.ebx);  // 0060C09A push ebx
    c.edx = c.esp + 0x10u;  // 0060C09B lea edx, [esp+0x10]
    Push(c, c.edx);  // 0060C09F push edx
    c.eax = c.esp + 0x18u;  // 0060C0A0 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0060C0A4 push eax
    W8(c.esp + 0x38u, uint8_t(0x8u));  // 0060C0A5 mov byte ptr [esp+0x38], 0x08
    CallAt(c, R32(0x9221CCu), 0x0060C0B0);  // 0060C0AA call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0060C0B0 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 0060C0B6 mov [esp+0x10], eax
    if (ua == ub) {  // 0060C0BA jnz 0x0060C0C0
        W32(c.esp + 0x10u, c.ebx);  // 0060C0BC mov [esp+0x10], ebx
    }
    c.ecx = c.esp + 0x10u;  // 0060C0C0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0060C0C4 push ecx
    Push(c, c.esi);  // 0060C0C5 push esi
    CallAt(c, R32(0x922688u), 0x0060C0CC);  // 0060C0C6 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0060C0CC add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0060C0CF lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t(0x7u));  // 0060C0D3 mov byte ptr [esp+0x28], 0x07
    CallAt(c, 0x0011D640, 0x0060C0DD);  // 0060C0D8 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0060C0DD lea ecx, [esp+0x08]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0060C0E1 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0060C0EA);  // 0060C0E5 call 0x0011D640
    Push(c, 0x83AD18u);  // 0060C0EA push 0x83AD18
    Push(c, c.ecx);  // 0060C0EF push ecx
    c.eax = c.esp;  // 0060C0F0 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0060C0F2 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0060C0F6 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0060C0FD);  // 0060C0F8 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0060C0FD add esp, 0x08
    goto loc_0060BFF0;  // 0060C100 jmp 0x0060BFF0
loc_0060C105:
    c.ecx = c.esp + 0x34u;  // 0060C105 lea ecx, [esp+0x34]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0060C109 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0060C116);  // 0060C111 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0060C116 mov ecx, [esp+0x20]
    c.esi = Pop(c);  // 0060C11A pop esi
    W32(c.fs_base, c.ecx);  // 0060C11B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0060C122 pop ebx
    c.esp = c.esp + 0x24u;  // 0060C123 add esp, 0x24
    return Ret(c);  // 0060C126 ret
}

// BroLvl_piano_lupo_Event6bTalk_WaitTill_614330 (00614330): the texts ev6b_talk, player past 6b, PIA_E06L14_DEN_NowThatsAW, PIA_E06L15_MAN_WeDontStan, PIA_E06L16_DEN_NotStandin, 135; calls ScriptString_FromText, Scr_WaitTill, ScriptString_Release, Scr_EndOnString, Scr_Wait, BroScr_GetFriendlyChainNode; the script interface's 0x9221C4, 0x922928, 0x92216C, 0x92220C, 0x922618; an SEH frame
void BroLvl_piano_lupo_Event6bTalk_WaitTill_614330(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00614330 push 0xFFFFFFFF
    Push(c, 0x354198u);  // 00614332 push 0x354198
    c.eax = R32(c.fs_base);  // 00614337 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061433D push eax
    W32(c.fs_base, c.esp);  // 0061433E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00614345 sub esp, 0x0C
    Push(c, c.ebx);  // 00614348 push ebx
    Push(c, c.esi);  // 00614349 push esi
    Push(c, c.edi);  // 0061434A push edi
    Push(c, 0x80F2ECu);  // 0061434B push 0x80F2EC
    c.ecx = c.esp + 0x10u;  // 00614350 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00614359);  // 00614354 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 00614359 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0061435E push eax
    Push(c, c.ecx);  // 0061435F push ecx
    W32(c.esp + 0x18u, c.esp);  // 00614360 mov [esp+0x18], esp
    c.esi = c.esp;  // 00614364 mov esi, esp
    Push(c, 0x0u);  // 00614366 push 0x00
    Push(c, 0x0u);  // 00614368 push 0x00
    Push(c, 0x0u);  // 0061436A push 0x00
    c.eax = c.esp + 0x20u;  // 0061436C lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00614370 push 0xD786B4C
    Push(c, c.eax);  // 00614375 push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 00614376 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00614384);  // 0061437E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00614384 add esp, 0x14
    W32(c.esi, c.eax);  // 00614387 mov [esi], eax
    CallAt(c, 0x0011E570, 0x0061438E);  // 00614389 call 0x0011E570
    c.edi = c.edi | 0xFFFFFFFFu;  // 0061438E or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00614391 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00614394 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.edi);  // 00614398 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x006143A1);  // 0061439C call 0x0011D640
    c.eax = R32(0x921F04u);  // 006143A1 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 006143A8 jz 0x006143AF
        c.eax = c.eax + 0x4u;  // 006143AA add eax, 0x04
        goto loc_006143B1;  // 006143AD jmp 0x006143B1
    }
    c.eax = 0u;  // 006143AF xor eax, eax
loc_006143B1:
    c.esi = R32(c.eax);  // 006143B1 mov esi, [eax]
    Push(c, 0xCu);  // 006143B3 push 0x0C
    CallAt(c, R32(0x922928u), 0x006143BB);  // 006143B5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006143BB add esp, 0x04
    if (c.eax != 0) {  // 006143C0 jz 0x006143D4
        W32(c.eax, 0x7F5BA0u);  // 006143C2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x604130u);  // 006143C8 mov dword ptr [eax+0x04], 0x604130
        W32(c.eax + 0x8u, c.esi);  // 006143CF mov [eax+0x08], esi
        goto loc_006143D6;  // 006143D2 jmp 0x006143D6
    }
    c.eax = 0u;  // 006143D4 xor eax, eax
loc_006143D6:
    Push(c, 0x0u);  // 006143D6 push 0x00
    Push(c, c.eax);  // 006143D8 push eax
    Push(c, c.esi);  // 006143D9 push esi
    Push(c, 0x0u);  // 006143DA push 0x00
    Push(c, 0x0u);  // 006143DC push 0x00
    Push(c, 0x0u);  // 006143DE push 0x00
    CallAt(c, R32(0x92216Cu), 0x006143E6);  // 006143E0 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006143E6 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006143EB add esp, 0x18
    if (c.eax != 0) {  // 006143F0 jz 0x006143F7
        c.ecx = c.eax + 0x4u;  // 006143F2 lea ecx, [eax+0x04]
        goto loc_006143F9;  // 006143F5 jmp 0x006143F9
    }
    c.ecx = 0u;  // 006143F7 xor ecx, ecx
loc_006143F9:
    Push(c, 0x80E1F4u);  // 006143F9 push 0x80E1F4
    Push(c, c.ecx);  // 006143FE push ecx
    c.ecx = R32(c.ecx);  // 006143FF mov ecx, [ecx]
    c.eax = c.esp;  // 00614401 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00614403 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00614407 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x0061440E);  // 00614409 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 0061440E add esp, 0x08
    Push(c, 0x80F2D0u);  // 00614411 push 0x80F2D0
    c.ecx = c.esp + 0x10u;  // 00614416 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0061441F);  // 0061441A call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0061441F mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 00614425 mov eax, [edx+0x960]
    Push(c, 0x0u);  // 0061442B push 0x00
    Push(c, 0x87C3B29Fu);  // 0061442D push 0x87C3B29F
    c.ecx = c.esp + 0x14u;  // 00614432 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00614436 push ecx
    Push(c, c.eax);  // 00614437 push eax
    W32(c.esp + 0x30u, 0x1u);  // 00614438 mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x92220Cu), 0x00614446);  // 00614440 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00614446 add esp, 0x10
    ua = c.eax; ub = c.edi;
    c.ecx = c.esp + 0xCu;  // 0061444B lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0061444F setnz bl
    W32(c.esp + 0x20u, c.edi);  // 00614452 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x0061445B);  // 00614456 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0061445D jz 0x00614482
        c.edx = R32(0x921F04u);  // 0061445F mov edx, [0x00921F04]
        c.eax = 0x87C3B29Fu;  // 00614465 mov eax, 0x87C3B29F
        Push(c, c.eax);  // 0061446A push eax
        Push(c, c.ecx);  // 0061446B push ecx
        c.ecx = R32(c.edx + 0x960u);  // 0061446C mov ecx, [edx+0x960]
        c.eax = c.esp;  // 00614472 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 00614474 mov [esp+0x18], esp
        W32(c.eax, c.ecx);  // 00614478 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0061447F);  // 0061447A call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0061447F add esp, 0x08
    }
    Push(c, 0x80F2B4u);  // 00614482 push 0x80F2B4
    c.ecx = c.esp + 0x10u;  // 00614487 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00614490);  // 0061448B call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00614490 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 00614496 mov eax, [edx+0x95C]
    Push(c, 0x0u);  // 0061449C push 0x00
    Push(c, 0x87C3B29Fu);  // 0061449E push 0x87C3B29F
    c.ecx = c.esp + 0x14u;  // 006144A3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006144A7 push ecx
    Push(c, c.eax);  // 006144A8 push eax
    W32(c.esp + 0x30u, 0x2u);  // 006144A9 mov dword ptr [esp+0x30], 0x02
    CallAt(c, R32(0x92220Cu), 0x006144B7);  // 006144B1 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006144B7 add esp, 0x10
    ua = c.eax; ub = c.edi;
    c.ecx = c.esp + 0xCu;  // 006144BC lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006144C0 setnz bl
    W32(c.esp + 0x20u, c.edi);  // 006144C3 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x006144CC);  // 006144C7 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006144CE jz 0x006144F3
        c.edx = R32(0x921F04u);  // 006144D0 mov edx, [0x00921F04]
        c.eax = 0x87C3B29Fu;  // 006144D6 mov eax, 0x87C3B29F
        Push(c, c.eax);  // 006144DB push eax
        Push(c, c.ecx);  // 006144DC push ecx
        c.ecx = R32(c.edx + 0x95Cu);  // 006144DD mov ecx, [edx+0x95C]
        c.eax = c.esp;  // 006144E3 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 006144E5 mov [esp+0x18], esp
        W32(c.eax, c.ecx);  // 006144E9 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x006144F0);  // 006144EB call 0x0011E570
        c.esp = c.esp + 0x8u;  // 006144F0 add esp, 0x08
    }
    Push(c, 0x80F298u);  // 006144F3 push 0x80F298
    c.ecx = c.esp + 0x10u;  // 006144F8 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00614501);  // 006144FC call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00614501 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 00614507 mov eax, [edx+0x960]
    Push(c, 0x0u);  // 0061450D push 0x00
    Push(c, 0x87C3B29Fu);  // 0061450F push 0x87C3B29F
    c.ecx = c.esp + 0x14u;  // 00614514 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00614518 push ecx
    Push(c, c.eax);  // 00614519 push eax
    W32(c.esp + 0x30u, 0x3u);  // 0061451A mov dword ptr [esp+0x30], 0x03
    CallAt(c, R32(0x92220Cu), 0x00614528);  // 00614522 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00614528 add esp, 0x10
    ua = c.eax; ub = c.edi;
    c.ecx = c.esp + 0xCu;  // 0061452D lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00614531 setnz bl
    W32(c.esp + 0x20u, c.edi);  // 00614534 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x0061453D);  // 00614538 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0061453F jz 0x00614564
        c.edx = R32(0x921F04u);  // 00614541 mov edx, [0x00921F04]
        c.eax = 0x87C3B29Fu;  // 00614547 mov eax, 0x87C3B29F
        Push(c, c.eax);  // 0061454C push eax
        Push(c, c.ecx);  // 0061454D push ecx
        c.ecx = R32(c.edx + 0x960u);  // 0061454E mov ecx, [edx+0x960]
        c.eax = c.esp;  // 00614554 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 00614556 mov [esp+0x18], esp
        W32(c.eax, c.ecx);  // 0061455A mov [eax], ecx
        CallAt(c, 0x0011E570, 0x00614561);  // 0061455C call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00614561 add esp, 0x08
    }
    Push(c, 0x40000000u);  // 00614564 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0061456E);  // 00614569 call 0x0011E4F0
    c.ecx = c.esp;  // 0061456E mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00614570 mov [esp+0x14], esp
    Push(c, 0x80F294u);  // 00614574 push 0x80F294
    CallAt(c, 0x0011EB50, 0x0061457E);  // 00614579 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 0061457E lea edx, [esp+0x18]
    Push(c, c.edx);  // 00614582 push edx
    CallAt(c, 0x001AA3B0, 0x00614588);  // 00614583 call 0x001AA3B0
    Push(c, c.eax);  // 00614588 push eax
    c.eax = R32(0x921F04u);  // 00614589 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0061458E mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 00614594 push ecx
    CallAt(c, R32(0x922618u), 0x0061459B);  // 00614595 call [0x00922618]
    c.ecx = R32(c.esp + 0x28u);  // 0061459B mov ecx, [esp+0x28]
    c.esp = c.esp + 0x10u;  // 0061459F add esp, 0x10
    c.edi = Pop(c);  // 006145A2 pop edi
    c.esi = Pop(c);  // 006145A3 pop esi
    W32(c.fs_base, c.ecx);  // 006145A4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006145AB pop ebx
    c.esp = c.esp + 0x18u;  // 006145AC add esp, 0x18
    return Ret(c);  // 006145AF ret
}

// BroLvl_piano_lupo_Ev8HawkinsHit_WaitLoop_6168F0 (006168F0): a piece of BroLvl_piano_lupo_Ev8HawkinsHit (+0x540); the texts PanzerIV, v_tiger_italy, ev8_bunker1, ev8_bunker2, ev8_bunker3; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x922188, 0x9228C0, 0x9222FC, 0x92287C, 0x922B94, 0x922880, 0x922928, 0x92216C, 0x9221C4, 0x922234, 0x92222C, 0x9228CC, 0x9228D4; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_Ev8HawkinsHit_WaitLoop_6168F0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006168F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006168F6 push 0xFFFFFFFF
    Push(c, 0x3544AAu);  // 006168F8 push 0x3544AA
    Push(c, c.eax);  // 006168FD push eax
    c.eax = R32(0x921F04u);  // 006168FE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 00616903 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 0061690A sub esp, 0x38
    ua = c.eax;
    Push(c, c.ebx);  // 0061690F push ebx
    Push(c, c.ebp);  // 00616910 push ebp
    Push(c, c.esi);  // 00616911 push esi
    Push(c, c.edi);  // 00616912 push edi
    if (ua != 0) {  // 00616913 jz 0x0061691A
        c.eax = c.eax + 0x4u;  // 00616915 add eax, 0x04
        goto loc_0061691C;  // 00616918 jmp 0x0061691C
    }
    c.eax = 0u;  // 0061691A xor eax, eax
loc_0061691C:
    c.eax = R32(c.eax);  // 0061691C mov eax, [eax]
    Push(c, 0xCE166F92u);  // 0061691E push 0xCE166F92
    Push(c, c.eax);  // 00616923 push eax
    CallAt(c, R32(0x922188u), 0x0061692A);  // 00616924 call [0x00922188]
    c.eax = R32(c.esp + 0x60u);  // 0061692A mov eax, [esp+0x60]
    Push(c, 0x1u);  // 0061692E push 0x01
    Push(c, c.eax);  // 00616930 push eax
    CallAt(c, R32(0x9228C0u), 0x00616937);  // 00616931 call [0x009228C0]
    c.esp = c.esp + 0x10u;  // 00616937 add esp, 0x10
    Push(c, 0x7F6638u);  // 0061693A push 0x7F6638
    c.ecx = c.esp + 0x1Cu;  // 0061693F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00616948);  // 00616943 call 0x0011EB50
    Push(c, 0x7F6638u);  // 00616948 push 0x7F6638
    c.ecx = c.esp + 0x18u;  // 0061694D lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, 0x0u);  // 00616951 mov dword ptr [esp+0x54], 0x00
    CallAt(c, 0x0011EB50, 0x0061695E);  // 00616959 call 0x0011EB50
    Push(c, 0x80F6D4u);  // 0061695E push 0x80F6D4
    c.ecx = c.esp + 0x14u;  // 00616963 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 00616967 mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011EB50, 0x00616971);  // 0061696C call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00616971 xorps xmm0, xmm0
    c.ecx = R32(0x921F04u);  // 00616974 mov ecx, [0x00921F04]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0061697A movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00616980 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00616986 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0061698C movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00616992 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00616998 movss [esp+0x38], xmm0
    c.eax = R32(c.ecx + 0x844u);  // 0061699E mov eax, [ecx+0x844]
    Push(c, c.eax);  // 006169A4 push eax
    c.edx = c.esp + 0x28u;  // 006169A5 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006169A9 push edx
    c.eax = c.esp + 0x38u;  // 006169AA lea eax, [esp+0x38]
    Push(c, c.eax);  // 006169AE push eax
    c.ecx = c.esp + 0x24u;  // 006169AF lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006169B3 push ecx
    c.edx = c.esp + 0x24u;  // 006169B4 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006169B8 push edx
    c.eax = c.esp + 0x24u;  // 006169B9 lea eax, [esp+0x24]
    Push(c, c.eax);  // 006169BD push eax
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 006169BE mov byte ptr [esp+0x68], 0x02
    CallAt(c, R32(0x9222FCu), 0x006169C9);  // 006169C3 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 006169C9 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006169CC lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 006169D0 mov ebp, eax
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 006169D2 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x006169DC);  // 006169D7 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006169DC lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 006169E0 mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D640, 0x006169EA);  // 006169E5 call 0x0011D640
    c.esi = c.esi | 0xFFFFFFFFu;  // 006169EA or esi, 0xFFFFFFFF
    c.ecx = c.esp + 0x18u;  // 006169ED lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.esi);  // 006169F1 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x006169FA);  // 006169F5 call 0x0011D640
    c.ecx = c.esp + 0x5Cu;  // 006169FA lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 006169FE push ecx
    Push(c, c.ebp);  // 006169FF push ebp
    CallAt(c, R32(0x92287Cu), 0x00616A06);  // 00616A00 call [0x0092287C]
    Push(c, 0x2710u);  // 00616A06 push 0x2710
    Push(c, c.ebp);  // 00616A0B push ebp
    CallAt(c, R32(0x922B94u), 0x00616A12);  // 00616A0C call [0x00922B94]
    Push(c, c.ebp);  // 00616A12 push ebp
    CallAt(c, R32(0x922880u), 0x00616A19);  // 00616A13 call [0x00922880]
    Push(c, 0xCu);  // 00616A19 push 0x0C
    CallAt(c, R32(0x922928u), 0x00616A21);  // 00616A1B call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00616A21 add esp, 0x18
    if (c.eax != 0) {  // 00616A26 jz 0x00616A3A
        W32(c.eax, 0x7F5BA0u);  // 00616A28 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6057C0u);  // 00616A2E mov dword ptr [eax+0x04], 0x6057C0
        W32(c.eax + 0x8u, c.ebp);  // 00616A35 mov [eax+0x08], ebp
        goto loc_00616A3C;  // 00616A38 jmp 0x00616A3C
    }
    c.eax = 0u;  // 00616A3A xor eax, eax
loc_00616A3C:
    Push(c, 0x0u);  // 00616A3C push 0x00
    Push(c, c.eax);  // 00616A3E push eax
    Push(c, c.ebp);  // 00616A3F push ebp
    Push(c, 0x0u);  // 00616A40 push 0x00
    Push(c, 0x0u);  // 00616A42 push 0x00
    Push(c, 0x0u);  // 00616A44 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00616A4C);  // 00616A46 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00616A4C add esp, 0x18
    Push(c, 0x80E63Cu);  // 00616A4F push 0x80E63C
    c.ecx = c.esp + 0x1Cu;  // 00616A54 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00616A5D);  // 00616A58 call 0x0011EB50
    Push(c, 0x0u);  // 00616A5D push 0x00
    Push(c, 0x0u);  // 00616A5F push 0x00
    Push(c, 0x0u);  // 00616A61 push 0x00
    c.edx = c.esp + 0x24u;  // 00616A63 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00616A67 push 0xD786B4C
    Push(c, c.edx);  // 00616A6C push edx
    W32(c.esp + 0x64u, 0x3u);  // 00616A6D mov dword ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221C4u), 0x00616A7B);  // 00616A75 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00616A7B add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00616A7E lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 00616A82 mov [esp+0x14], eax
    W32(c.esp + 0x50u, c.esi);  // 00616A86 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00616A8F);  // 00616A8A call 0x0011D640
    Push(c, 0x80E60Cu);  // 00616A8F push 0x80E60C
    c.ecx = c.esp + 0x1Cu;  // 00616A94 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00616A9D);  // 00616A98 call 0x0011EB50
    Push(c, 0x0u);  // 00616A9D push 0x00
    Push(c, 0x0u);  // 00616A9F push 0x00
    Push(c, 0x0u);  // 00616AA1 push 0x00
    c.eax = c.esp + 0x24u;  // 00616AA3 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00616AA7 push 0xD786B4C
    Push(c, c.eax);  // 00616AAC push eax
    W32(c.esp + 0x64u, 0x4u);  // 00616AAD mov dword ptr [esp+0x64], 0x04
    CallAt(c, R32(0x9221C4u), 0x00616ABB);  // 00616AB5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00616ABB add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00616ABE lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 00616AC2 mov [esp+0x10], eax
    W32(c.esp + 0x50u, c.esi);  // 00616AC6 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00616ACF);  // 00616ACA call 0x0011D640
    Push(c, 0x80E600u);  // 00616ACF push 0x80E600
    c.ecx = c.esp + 0x1Cu;  // 00616AD4 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00616ADD);  // 00616AD8 call 0x0011EB50
    Push(c, 0x0u);  // 00616ADD push 0x00
    Push(c, 0x0u);  // 00616ADF push 0x00
    Push(c, 0x0u);  // 00616AE1 push 0x00
    c.ecx = c.esp + 0x24u;  // 00616AE3 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00616AE7 push 0xD786B4C
    Push(c, c.ecx);  // 00616AEC push ecx
    W32(c.esp + 0x64u, 0x5u);  // 00616AED mov dword ptr [esp+0x64], 0x05
    CallAt(c, R32(0x9221C4u), 0x00616AFB);  // 00616AF5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00616AFB add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00616AFE lea ecx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.eax);  // 00616B02 mov [esp+0x1C], eax
    W32(c.esp + 0x50u, c.esi);  // 00616B06 mov [esp+0x50], esi
    CallAt(c, 0x0011D640, 0x00616B0F);  // 00616B0A call 0x0011D640
loc_00616B10:
    Push(c, 0x100u);  // 00616B10 push 0x100
    Push(c, 0x40u);  // 00616B15 push 0x40
    CallAt(c, R32(0x922234u), 0x00616B1D);  // 00616B17 call [0x00922234]
    Push(c, 0x100u);  // 00616B1D push 0x100
    Push(c, 0x40u);  // 00616B22 push 0x40
    W32(c.esp + 0x28u, c.eax);  // 00616B24 mov [esp+0x28], eax
    CallAt(c, R32(0x922234u), 0x00616B2E);  // 00616B28 call [0x00922234]
    Push(c, 0x100u);  // 00616B2E push 0x100
    Push(c, 0x80u);  // 00616B33 push 0x80
    W32(c.esp + 0x38u, c.eax);  // 00616B38 mov [esp+0x38], eax
    CallAt(c, R32(0x922234u), 0x00616B42);  // 00616B3C call [0x00922234]
    Push(c, 0x6u);  // 00616B42 push 0x06
    c.ebx = c.eax;  // 00616B44 mov ebx, eax
    CallAt(c, R32(0x92222Cu), 0x00616B4C);  // 00616B46 call [0x0092222C]
    Push(c, 0x6u);  // 00616B4C push 0x06
    Push(c, 0x3u);  // 00616B4E push 0x03
    c.esi = c.eax;  // 00616B50 mov esi, eax
    c.edi = 0u;  // 00616B52 xor edi, edi
    CallAt(c, R32(0x922234u), 0x00616B5A);  // 00616B54 call [0x00922234]
    c.esp = c.esp + 0x20u;  // 00616B5A add esp, 0x20
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00616B5D cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00616B61 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x00616B6B);  // 00616B66 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00616B6B add esp, 0x04
    if (c.esi == 0) {  // 00616B70 jnz 0x00616B78
        c.edi = R32(c.esp + 0x14u);  // 00616B72 mov edi, [esp+0x14]
        goto loc_00616BAF;  // 00616B76 jmp 0x00616BAF
    }
    if (c.esi != 0x1u) {  // 00616B7B jz 0x00616BAB
        if (c.esi == 0x2u) {  // 00616B80 jnz 0x00616B88
            c.edi = R32(c.esp + 0x1Cu);  // 00616B82 mov edi, [esp+0x1C]
            goto loc_00616BAF;  // 00616B86 jmp 0x00616BAF
        }
        if (c.esi == 0x3u) {  // 00616B8B jnz 0x00616B9B
            c.edx = R32(0x921F04u);  // 00616B8D mov edx, [0x00921F04]
            c.edi = R32(c.edx + 0x7F8u);  // 00616B93 mov edi, [edx+0x7F8]
            goto loc_00616BAF;  // 00616B99 jmp 0x00616BAF
        }
        if (c.esi == 0x4u) {  // 00616B9E jnz 0x00616BA6
            c.edi = R32(c.esp + 0x14u);  // 00616BA0 mov edi, [esp+0x14]
            goto loc_00616BAF;  // 00616BA4 jmp 0x00616BAF
        }
        if (c.esi != 0x5u) goto loc_00616BAF;  // 00616BA9 jnz 0x00616BAF
    }
    c.edi = R32(c.esp + 0x10u);  // 00616BAB mov edi, [esp+0x10]
loc_00616BAF:
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x18u)));  // 00616BAF cvtsi2ss xmm0, [esp+0x18]
    c.eax = c.esp + 0x3Cu;  // 00616BB5 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00616BB9 push eax
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00616BBA movss [esp+0x40], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x24u)));  // 00616BC0 cvtsi2ss xmm0, [esp+0x24]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00616BC6 movss [esp+0x44], xmm0
    c.ebx = 0u - c.ebx;  // 00616BCC neg ebx
    Push(c, c.edi);  // 00616BCE push edi
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 00616BCF cvtsi2ss xmm0, ebx
    Push(c, c.ebp);  // 00616BD3 push ebp
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00616BD4 movss [esp+0x50], xmm0
    CallAt(c, R32(0x9228CCu), 0x00616BE0);  // 00616BDA call [0x009228CC]
    Push(c, 0x40000000u);  // 00616BE0 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00616BEA);  // 00616BE5 call 0x0011E4F0
    Push(c, c.ebp);  // 00616BEA push ebp
    CallAt(c, R32(0x9228D4u), 0x00616BF1);  // 00616BEB call [0x009228D4]
    c.esp = c.esp + 0x14u;  // 00616BF1 add esp, 0x14
    goto loc_00616B10;  // 00616BF4 jmp 0x00616B10
}

// BroLvl_piano_lupo_Event3Wave5_WaitNotify_61E880 (0061E880): the texts death, ev3_wave5a, ev3_wave5b, ev3_wave5c, ev3_wave5d, ev3_wave5e, finished spawning; calls ScrWait_NotifyName, ScrHandle_GetString2C28, ScriptString_Equals, ScriptString_Release, ScriptString_FromText, Scr_CallImport221C4, Scr_Wait, ScriptString_Copy; the script interface's 0x9221C4, 0x922234, 0x922520, 0x922214, 0x922DF4, 0x922D0C, 0x922D24, 0x922C2C, 0x922928, 0x92216C; an SEH frame
void BroLvl_piano_lupo_Event3Wave5_WaitNotify_61E880(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0061E880 push 0xFFFFFFFF
    Push(c, 0x354C0Cu);  // 0061E882 push 0x354C0C
    c.eax = R32(c.fs_base);  // 0061E887 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061E88D push eax
    W32(c.fs_base, c.esp);  // 0061E88E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0061E895 sub esp, 0x08
    Push(c, c.ebx);  // 0061E898 push ebx
    Push(c, c.esi);  // 0061E899 push esi
    Push(c, c.edi);  // 0061E89A push edi
    Push(c, 0x831F60u);  // 0061E89B push 0x831F60
    Push(c, c.ecx);  // 0061E8A0 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 0061E8A1 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 0061E8A5 mov eax, esp
    c.esi = 0u;  // 0061E8A7 xor esi, esi
    W32(c.esp + 0x14u, c.esp);  // 0061E8A9 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0061E8AD mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0061E8B4);  // 0061E8AF call 0x0011E750
    c.eax = R32(0x921F04u);  // 0061E8B4 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x974u);  // 0061E8B9 mov ecx, [eax+0x974]
    c.esp = c.esp + 0x8u;  // 0061E8BF add esp, 0x08
    c.ecx = c.ecx + 1u;  // 0061E8C2 inc ecx
    c.edx = c.esp + 0xCu;  // 0061E8C3 lea edx, [esp+0x0C]
    W32(c.eax + 0x974u, c.ecx);  // 0061E8C7 mov [eax+0x974], ecx
    Push(c, c.edx);  // 0061E8CD push edx
    c.ecx = c.esp + 0x28u;  // 0061E8CE lea ecx, [esp+0x28]
    CallAt(c, 0x0011A0D0, 0x0061E8D7);  // 0061E8D2 call 0x0011A0D0
    Push(c, 0x416FCCu);  // 0061E8D7 push 0x416FCC
    Push(c, c.eax);  // 0061E8DC push eax
    W32(c.esp + 0x24u, c.esi);  // 0061E8DD mov [esp+0x24], esi
    CallAt(c, 0x0011D7C0, 0x0061E8E6);  // 0061E8E1 call 0x0011D7C0
    c.edi = c.edi | 0xFFFFFFFFu;  // 0061E8E6 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0061E8E9 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0061E8EC lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0061E8F0 mov bl, al
    W32(c.esp + 0x1Cu, c.edi);  // 0061E8F2 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0061E8FB);  // 0061E8F6 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = c.esp + 0xCu;  // 0061E8FD lea ecx, [esp+0x0C]
    if (ua != 0) {  // 0061E901 jz 0x0061E91A
        Push(c, 0x81023Cu);  // 0061E903 push 0x81023C
        CallAt(c, 0x0011EB50, 0x0061E90D);  // 0061E908 call 0x0011EB50
        W32(c.esp + 0x1Cu, 0x1u);  // 0061E90D mov dword ptr [esp+0x1C], 0x01
        goto loc_0061EA3D;  // 0061E915 jmp 0x0061EA3D
    }
    Push(c, c.ecx);  // 0061E91A push ecx
    c.ecx = c.esp + 0x28u;  // 0061E91B lea ecx, [esp+0x28]
    CallAt(c, 0x0011A0D0, 0x0061E924);  // 0061E91F call 0x0011A0D0
    Push(c, 0x416FC8u);  // 0061E924 push 0x416FC8
    Push(c, c.eax);  // 0061E929 push eax
    W32(c.esp + 0x24u, 0x2u);  // 0061E92A mov dword ptr [esp+0x24], 0x02
    CallAt(c, 0x0011D7C0, 0x0061E937);  // 0061E932 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0061E937 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0061E93A lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0061E93E mov bl, al
    W32(c.esp + 0x1Cu, c.edi);  // 0061E940 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0061E949);  // 0061E944 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0061E94B jz 0x0061E983
        Push(c, 0x810230u);  // 0061E94D push 0x810230
        c.ecx = c.esp + 0x10u;  // 0061E952 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0061E95B);  // 0061E956 call 0x0011EB50
        Push(c, 0x0u);  // 0061E95B push 0x00
        Push(c, 0x0u);  // 0061E95D push 0x00
        Push(c, 0x0u);  // 0061E95F push 0x00
        c.edx = c.esp + 0x18u;  // 0061E961 lea edx, [esp+0x18]
        Push(c, 0x93C97595u);  // 0061E965 push 0x93C97595
        Push(c, c.edx);  // 0061E96A push edx
        W32(c.esp + 0x30u, 0x3u);  // 0061E96B mov dword ptr [esp+0x30], 0x03
        CallAt(c, R32(0x9221C4u), 0x0061E979);  // 0061E973 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 0061E979 add esp, 0x14
        c.esi = c.eax;  // 0061E97C mov esi, eax
        goto loc_0061EABF;  // 0061E97E jmp 0x0061EABF
    }
    c.eax = c.esp + 0xCu;  // 0061E983 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0061E987 push eax
    c.ecx = c.esp + 0x28u;  // 0061E988 lea ecx, [esp+0x28]
    CallAt(c, 0x0011A0D0, 0x0061E991);  // 0061E98C call 0x0011A0D0
    Push(c, 0x416FC4u);  // 0061E991 push 0x416FC4
    Push(c, c.eax);  // 0061E996 push eax
    W32(c.esp + 0x24u, 0x4u);  // 0061E997 mov dword ptr [esp+0x24], 0x04
    CallAt(c, 0x0011D7C0, 0x0061E9A4);  // 0061E99F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0061E9A4 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0061E9A7 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0061E9AB mov bl, al
    W32(c.esp + 0x1Cu, c.edi);  // 0061E9AD mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0061E9B6);  // 0061E9B1 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0061E9B8 jz 0x0061E9F0
        Push(c, 0x810224u);  // 0061E9BA push 0x810224
        c.ecx = c.esp + 0x10u;  // 0061E9BF lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0061E9C8);  // 0061E9C3 call 0x0011EB50
        Push(c, 0x0u);  // 0061E9C8 push 0x00
        Push(c, 0x0u);  // 0061E9CA push 0x00
        Push(c, 0x0u);  // 0061E9CC push 0x00
        c.ecx = c.esp + 0x18u;  // 0061E9CE lea ecx, [esp+0x18]
        Push(c, 0x93C97595u);  // 0061E9D2 push 0x93C97595
        Push(c, c.ecx);  // 0061E9D7 push ecx
        W32(c.esp + 0x30u, 0x5u);  // 0061E9D8 mov dword ptr [esp+0x30], 0x05
        CallAt(c, R32(0x9221C4u), 0x0061E9E6);  // 0061E9E0 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 0061E9E6 add esp, 0x14
        c.esi = c.eax;  // 0061E9E9 mov esi, eax
        goto loc_0061EABF;  // 0061E9EB jmp 0x0061EABF
    }
    c.edx = c.esp + 0xCu;  // 0061E9F0 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0061E9F4 push edx
    c.ecx = c.esp + 0x28u;  // 0061E9F5 lea ecx, [esp+0x28]
    CallAt(c, 0x0011A0D0, 0x0061E9FE);  // 0061E9F9 call 0x0011A0D0
    Push(c, 0x810220u);  // 0061E9FE push 0x810220
    Push(c, c.eax);  // 0061EA03 push eax
    W32(c.esp + 0x24u, 0x6u);  // 0061EA04 mov dword ptr [esp+0x24], 0x06
    CallAt(c, 0x0011D7C0, 0x0061EA11);  // 0061EA0C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0061EA11 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0061EA14 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0061EA18 mov bl, al
    W32(c.esp + 0x1Cu, c.edi);  // 0061EA1A mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0061EA23);  // 0061EA1E call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = c.esp + 0xCu;  // 0061EA25 lea ecx, [esp+0x0C]
    if (ua == 0) goto loc_0061EA5A;  // 0061EA29 jz 0x0061EA5A
    Push(c, 0x810214u);  // 0061EA2B push 0x810214
    CallAt(c, 0x0011EB50, 0x0061EA35);  // 0061EA30 call 0x0011EB50
    W32(c.esp + 0x1Cu, 0x7u);  // 0061EA35 mov dword ptr [esp+0x1C], 0x07
loc_0061EA3D:
    Push(c, 0x0u);  // 0061EA3D push 0x00
    Push(c, 0x0u);  // 0061EA3F push 0x00
    Push(c, 0x0u);  // 0061EA41 push 0x00
    c.eax = c.esp + 0x18u;  // 0061EA43 lea eax, [esp+0x18]
    Push(c, 0x93C97595u);  // 0061EA47 push 0x93C97595
    Push(c, c.eax);  // 0061EA4C push eax
    CallAt(c, R32(0x9221C4u), 0x0061EA53);  // 0061EA4D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0061EA53 add esp, 0x14
    c.esi = c.eax;  // 0061EA56 mov esi, eax
    goto loc_0061EABF;  // 0061EA58 jmp 0x0061EABF
loc_0061EA5A:
    Push(c, c.ecx);  // 0061EA5A push ecx
    c.ecx = c.esp + 0x28u;  // 0061EA5B lea ecx, [esp+0x28]
    CallAt(c, 0x0011A0D0, 0x0061EA64);  // 0061EA5F call 0x0011A0D0
    Push(c, 0x810210u);  // 0061EA64 push 0x810210
    Push(c, c.eax);  // 0061EA69 push eax
    W32(c.esp + 0x24u, 0x8u);  // 0061EA6A mov dword ptr [esp+0x24], 0x08
    CallAt(c, 0x0011D7C0, 0x0061EA77);  // 0061EA72 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0061EA77 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0061EA7A lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0061EA7E mov bl, al
    W32(c.esp + 0x1Cu, c.edi);  // 0061EA80 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0061EA89);  // 0061EA84 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0061EACC;  // 0061EA8B jz 0x0061EACC
    Push(c, 0x810204u);  // 0061EA8D push 0x810204
    c.ecx = c.esp + 0x10u;  // 0061EA92 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0061EA9B);  // 0061EA96 call 0x0011EB50
    Push(c, 0x0u);  // 0061EA9B push 0x00
    c.eax = 0x93C97595u;  // 0061EA9D mov eax, 0x93C97595
    Push(c, c.eax);  // 0061EAA2 push eax
    c.edx = c.esp + 0x14u;  // 0061EAA3 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0061EAA7 push edx
    c.eax = c.esp + 0x1Cu;  // 0061EAA8 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0061EAAC push eax
    W32(c.esp + 0x2Cu, 0x9u);  // 0061EAAD mov dword ptr [esp+0x2C], 0x09
    CallAt(c, 0x0011A2E0, 0x0061EABA);  // 0061EAB5 call 0x0011A2E0
    c.esi = R32(c.eax);  // 0061EABA mov esi, [eax]
    c.esp = c.esp + 0x10u;  // 0061EABC add esp, 0x10
loc_0061EABF:
    c.ecx = c.esp + 0xCu;  // 0061EABF lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.edi);  // 0061EAC3 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0061EACC);  // 0061EAC7 call 0x0011D640
loc_0061EACC:
    Push(c, 0x6u);  // 0061EACC push 0x06
    Push(c, 0x3u);  // 0061EACE push 0x03
    CallAt(c, R32(0x922234u), 0x0061EAD6);  // 0061EAD0 call [0x00922234]
    c.esp = c.esp + 0x4u;  // 0061EAD6 add esp, 0x04
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0061EAD9 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0061EADD movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0061EAE7);  // 0061EAE2 call 0x0011E4F0
    Push(c, 0x0u);  // 0061EAE7 push 0x00
    Push(c, c.esi);  // 0061EAE9 push esi
    CallAt(c, R32(0x922520u), 0x0061EAF0);  // 0061EAEA call [0x00922520]
    c.esi = c.eax;  // 0061EAF0 mov esi, eax
    Push(c, c.esi);  // 0061EAF2 push esi
    CallAt(c, R32(0x922214u), 0x0061EAF9);  // 0061EAF3 call [0x00922214]
    c.esp = c.esp + 0x10u;  // 0061EAF9 add esp, 0x10
    if (c.eax == 0) goto loc_0061EBAB;  // 0061EAFE jz 0x0061EBAB
    Push(c, 0x7F6000u);  // 0061EB04 push 0x7F6000
    Push(c, c.ecx);  // 0061EB09 push ecx
    c.eax = c.esp;  // 0061EB0A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0061EB0C mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0061EB10 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0061EB17);  // 0061EB12 call 0x0011E750
    Push(c, 0x41000000u);  // 0061EB17 push 0x41000000
    Push(c, c.esi);  // 0061EB1C push esi
    CallAt(c, R32(0x922DF4u), 0x0061EB23);  // 0061EB1D call [0x00922DF4]
    Push(c, 0x47C35000u);  // 0061EB23 push 0x47C35000
    Push(c, c.esi);  // 0061EB28 push esi
    CallAt(c, R32(0x922D0Cu), 0x0061EB2F);  // 0061EB29 call [0x00922D0C]
    Push(c, 0x0u);  // 0061EB2F push 0x00
    Push(c, c.esi);  // 0061EB31 push esi
    CallAt(c, R32(0x922D24u), 0x0061EB38);  // 0061EB32 call [0x00922D24]
    c.esp = c.esp + 0x20u;  // 0061EB38 add esp, 0x20
    c.ecx = c.esp + 0xCu;  // 0061EB3B lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0061EB3F push ecx
    c.ecx = c.esp + 0x28u;  // 0061EB40 lea ecx, [esp+0x28]
    CallAt(c, 0x0011A0D0, 0x0061EB49);  // 0061EB44 call 0x0011A0D0
    Push(c, c.ecx);  // 0061EB49 push ecx
    c.ecx = c.esp;  // 0061EB4A mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0061EB4C mov [esp+0x28], esp
    Push(c, c.eax);  // 0061EB50 push eax
    W32(c.esp + 0x24u, 0xAu);  // 0061EB51 mov dword ptr [esp+0x24], 0x0A
    CallAt(c, 0x0011D5E0, 0x0061EB5E);  // 0061EB59 call 0x0011D5E0
    Push(c, c.esi);  // 0061EB5E push esi
    CallAt(c, R32(0x922C2Cu), 0x0061EB65);  // 0061EB5F call [0x00922C2C]
    c.esp = c.esp + 0x8u;  // 0061EB65 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0061EB68 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.edi);  // 0061EB6C mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0061EB75);  // 0061EB70 call 0x0011D640
    Push(c, 0xCu);  // 0061EB75 push 0x0C
    CallAt(c, R32(0x922928u), 0x0061EB7D);  // 0061EB77 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0061EB7D add esp, 0x04
    if (c.eax != 0) {  // 0061EB82 jz 0x0061EB96
        W32(c.eax, 0x7F5BA0u);  // 0061EB84 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61E880u);  // 0061EB8A mov dword ptr [eax+0x04], 0x61E880
        W32(c.eax + 0x8u, c.esi);  // 0061EB91 mov [eax+0x08], esi
        goto loc_0061EB98;  // 0061EB94 jmp 0x0061EB98
    }
    c.eax = 0u;  // 0061EB96 xor eax, eax
loc_0061EB98:
    Push(c, 0x0u);  // 0061EB98 push 0x00
    Push(c, c.eax);  // 0061EB9A push eax
    Push(c, c.esi);  // 0061EB9B push esi
    Push(c, 0x0u);  // 0061EB9C push 0x00
    Push(c, 0x0u);  // 0061EB9E push 0x00
    Push(c, 0x0u);  // 0061EBA0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0061EBA8);  // 0061EBA2 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0061EBA8 add esp, 0x18
loc_0061EBAB:
    c.ecx = R32(c.esp + 0x14u);  // 0061EBAB mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 0061EBAF pop edi
    c.esi = Pop(c);  // 0061EBB0 pop esi
    W32(c.fs_base, c.ecx);  // 0061EBB1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0061EBB8 pop ebx
    c.esp = c.esp + 0x14u;  // 0061EBB9 add esp, 0x14
    return Ret(c);  // 0061EBBC ret
}

// BroLvl_piano_lupo_Ev4BridgeSpawners_WaitNotifyLoop_62A130 (0062A130): the texts ev4_bridge_spawners, finished spawning; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, ScrWait_NotifyName, ScrHandle_GetString2C28, Scr_StartThread_ent_str_PROLOGUE, Scr_Free; the script interface's 0x922928, 0x92216C, 0x922520, 0x922DF4, 0x922D0C, 0x922D24, 0x922D14, 0x922E0C; a loop; an SEH frame
void BroLvl_piano_lupo_Ev4BridgeSpawners_WaitNotifyLoop_62A130(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0062A130 push 0xFFFFFFFF
    Push(c, 0x3557D5u);  // 0062A132 push 0x3557D5
    c.eax = R32(c.fs_base);  // 0062A137 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062A13D push eax
    W32(c.fs_base, c.esp);  // 0062A13E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0062A145 sub esp, 0x14
    Push(c, c.ebx);  // 0062A148 push ebx
    Push(c, c.ebp);  // 0062A149 push ebp
    c.ebp = 0u;  // 0062A14A xor ebp, ebp
    Push(c, c.esi);  // 0062A14C push esi
    Push(c, c.edi);  // 0062A14D push edi
    W32(c.esp + 0x18u, c.ebp);  // 0062A14E mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 0062A152 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 0062A156 mov [esp+0x20], ebp
    c.eax = R32(0x921F04u);  // 0062A15A mov eax, [0x00921F04]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x2Cu, c.ebp);  // 0062A161 mov [esp+0x2C], ebp
    if (ua != ub) {  // 0062A165 jz 0x0062A16C
        c.eax = c.eax + 0x4u;  // 0062A167 add eax, 0x04
        goto loc_0062A16E;  // 0062A16A jmp 0x0062A16E
    }
    c.eax = 0u;  // 0062A16C xor eax, eax
loc_0062A16E:
    c.esi = R32(c.eax);  // 0062A16E mov esi, [eax]
    Push(c, 0xCu);  // 0062A170 push 0x0C
    CallAt(c, R32(0x922928u), 0x0062A178);  // 0062A172 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0062A178 add esp, 0x04
    if (c.eax != c.ebp) {  // 0062A17D jz 0x0062A191
        W32(c.eax, 0x7F5BA0u);  // 0062A17F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x611B70u);  // 0062A185 mov dword ptr [eax+0x04], 0x611B70
        W32(c.eax + 0x8u, c.esi);  // 0062A18C mov [eax+0x08], esi
        goto loc_0062A193;  // 0062A18F jmp 0x0062A193
    }
    c.eax = 0u;  // 0062A191 xor eax, eax
loc_0062A193:
    Push(c, c.ebp);  // 0062A193 push ebp
    Push(c, c.eax);  // 0062A194 push eax
    Push(c, c.esi);  // 0062A195 push esi
    Push(c, c.ebp);  // 0062A196 push ebp
    Push(c, c.ebp);  // 0062A197 push ebp
    Push(c, c.ebp);  // 0062A198 push ebp
    CallAt(c, R32(0x92216Cu), 0x0062A19F);  // 0062A199 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0062A19F mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0062A1A4 add esp, 0x18
    if (c.eax != c.ebp) {  // 0062A1A9 jz 0x0062A1B0
        c.eax = c.eax + 0x4u;  // 0062A1AB add eax, 0x04
        goto loc_0062A1B2;  // 0062A1AE jmp 0x0062A1B2
    }
    c.eax = 0u;  // 0062A1B0 xor eax, eax
loc_0062A1B2:
    c.esi = R32(c.eax);  // 0062A1B2 mov esi, [eax]
    Push(c, 0xCu);  // 0062A1B4 push 0x0C
    CallAt(c, R32(0x922928u), 0x0062A1BC);  // 0062A1B6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0062A1BC add esp, 0x04
    if (c.eax != c.ebp) {  // 0062A1C1 jz 0x0062A1D5
        W32(c.eax, 0x7F5BA0u);  // 0062A1C3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60C8D0u);  // 0062A1C9 mov dword ptr [eax+0x04], 0x60C8D0
        W32(c.eax + 0x8u, c.esi);  // 0062A1D0 mov [eax+0x08], esi
        goto loc_0062A1D7;  // 0062A1D3 jmp 0x0062A1D7
    }
    c.eax = 0u;  // 0062A1D5 xor eax, eax
loc_0062A1D7:
    Push(c, c.ebp);  // 0062A1D7 push ebp
    Push(c, c.eax);  // 0062A1D8 push eax
    Push(c, c.esi);  // 0062A1D9 push esi
    Push(c, c.ebp);  // 0062A1DA push ebp
    Push(c, c.ebp);  // 0062A1DB push ebp
    Push(c, c.ebp);  // 0062A1DC push ebp
    CallAt(c, R32(0x92216Cu), 0x0062A1E3);  // 0062A1DD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0062A1E3 add esp, 0x18
    Push(c, 0x810C60u);  // 0062A1E6 push 0x810C60
    c.ecx = c.esp + 0x14u;  // 0062A1EB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0062A1F4);  // 0062A1EF call 0x0011EB50
    Push(c, c.ebp);  // 0062A1F4 push ebp
    c.ecx = c.esp + 0x1Cu;  // 0062A1F5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0062A1F9 push ecx
    c.eax = 0xD786B4Cu;  // 0062A1FA mov eax, 0xD786B4C
    Push(c, c.eax);  // 0062A1FF push eax
    c.edx = c.esp + 0x1Cu;  // 0062A200 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0062A204 push edx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0062A205 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011F5D0, 0x0062A20F);  // 0062A20A call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0062A20F add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0062A212 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 0062A216 mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x0062A220);  // 0062A21B call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0062A220 mov ecx, [esp+0x20]
    c.eax = 0u;  // 0062A224 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0062A228 setnle al
    if (c.eax == c.ebp) goto loc_0062A333;  // 0062A22D jz 0x0062A333
    c.edi = 0x1u;  // 0062A233 mov edi, 0x01
loc_0062A238:
    c.ebx = c.edi - 0x1u;  // 0062A238 lea ebx, [edi-0x01]
    if (c.ebx < c.ecx) {  // 0062A23D jnb 0x0062A247
        c.eax = R32(c.esp + 0x18u);  // 0062A23F mov eax, [esp+0x18]
        c.eax = c.eax + c.ebp;  // 0062A243 add eax, ebp
        goto loc_0062A25C;  // 0062A245 jmp 0x0062A25C
    }
    c.ecx = c.edi + 0x3u;  // 0062A247 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0062A24A push ecx
    Push(c, c.edi);  // 0062A24B push edi
    c.ecx = c.esp + 0x20u;  // 0062A24C lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0062A255);  // 0062A250 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0062A255 mov edx, [esp+0x18]
    c.eax = c.edx + c.ebp * 1;  // 0062A259 lea eax, [edx+ebp*1]
loc_0062A25C:
    c.eax = R32(c.eax);  // 0062A25C mov eax, [eax]
    Push(c, 0x0u);  // 0062A25E push 0x00
    Push(c, c.eax);  // 0062A260 push eax
    CallAt(c, R32(0x922520u), 0x0062A267);  // 0062A261 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0062A267 add esp, 0x08
    Push(c, 0x7F6000u);  // 0062A26A push 0x7F6000
    Push(c, c.ecx);  // 0062A26F push ecx
    c.esi = c.eax;  // 0062A270 mov esi, eax
    c.eax = c.esp;  // 0062A272 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0062A274 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0062A278 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0062A27F);  // 0062A27A call 0x0011E750
    Push(c, 0x41000000u);  // 0062A27F push 0x41000000
    Push(c, c.esi);  // 0062A284 push esi
    CallAt(c, R32(0x922DF4u), 0x0062A28B);  // 0062A285 call [0x00922DF4]
    Push(c, 0x47C35000u);  // 0062A28B push 0x47C35000
    Push(c, c.esi);  // 0062A290 push esi
    CallAt(c, R32(0x922D0Cu), 0x0062A297);  // 0062A291 call [0x00922D0C]
    Push(c, 0x0u);  // 0062A297 push 0x00
    Push(c, c.esi);  // 0062A299 push esi
    CallAt(c, R32(0x922D24u), 0x0062A2A0);  // 0062A29A call [0x00922D24]
    Push(c, 0x1u);  // 0062A2A0 push 0x01
    Push(c, c.esi);  // 0062A2A2 push esi
    CallAt(c, R32(0x922D14u), 0x0062A2A9);  // 0062A2A3 call [0x00922D14]
    Push(c, 0x1u);  // 0062A2A9 push 0x01
    Push(c, c.esi);  // 0062A2AB push esi
    CallAt(c, R32(0x922E0Cu), 0x0062A2B2);  // 0062A2AC call [0x00922E0C]
    c.eax = R32(c.esp + 0x50u);  // 0062A2B2 mov eax, [esp+0x50]
    c.esp = c.esp + 0x30u;  // 0062A2B6 add esp, 0x30
    if (c.ebx < c.eax) {  // 0062A2BB jnb 0x0062A2C6
        c.eax = R32(c.esp + 0x18u);  // 0062A2BD mov eax, [esp+0x18]
        c.ecx = c.eax + c.ebp * 1;  // 0062A2C1 lea ecx, [eax+ebp*1]
        goto loc_0062A2DB;  // 0062A2C4 jmp 0x0062A2DB
    }
    c.ecx = c.edi + 0x3u;  // 0062A2C6 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0062A2C9 push ecx
    Push(c, c.edi);  // 0062A2CA push edi
    c.ecx = c.esp + 0x20u;  // 0062A2CB lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0062A2D4);  // 0062A2CF call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0062A2D4 mov edx, [esp+0x18]
    c.ecx = c.edx + c.ebp * 1;  // 0062A2D8 lea ecx, [edx+ebp*1]
loc_0062A2DB:
    c.eax = c.esp + 0x10u;  // 0062A2DB lea eax, [esp+0x10]
    Push(c, c.eax);  // 0062A2DF push eax
    CallAt(c, 0x0011A0D0, 0x0062A2E5);  // 0062A2E0 call 0x0011A0D0
    Push(c, c.eax);  // 0062A2E5 push eax
    Push(c, c.ecx);  // 0062A2E6 push ecx
    c.eax = c.esp;  // 0062A2E7 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0062A2E9 mov [esp+0x1C], esp
    Push(c, 0x61ED10u);  // 0062A2ED push 0x61ED10
    Push(c, 0x0u);  // 0062A2F2 push 0x00
    Push(c, 0x0u);  // 0062A2F4 push 0x00
    Push(c, 0x0u);  // 0062A2F6 push 0x00
    Push(c, 0x0u);  // 0062A2F8 push 0x00
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 0062A2FA mov byte ptr [esp+0x48], 0x02
    W32(c.eax, c.esi);  // 0062A2FF mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x0062A306);  // 0062A301 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0062A306 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 0062A309 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 0062A30D mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x0062A317);  // 0062A312 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0062A317 mov ecx, [esp+0x20]
    c.edi = c.edi + 1u;  // 0062A31B inc edi
    c.eax = 0u;  // 0062A31C xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0062A31E add ebp, 0x04
    c.edx = c.edi - 0x1u;  // 0062A321 lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0062A326 setl al
    if (c.eax != 0) goto loc_0062A238;  // 0062A32B jnz 0x0062A238
    c.ebp = 0u;  // 0062A331 xor ebp, ebp
loc_0062A333:
    c.eax = R32(c.esp + 0x18u);  // 0062A333 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0062A339 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != ub) {  // 0062A341 jz 0x0062A34C
        Push(c, c.eax);  // 0062A343 push eax
        CallAt(c, 0x002F5E10, 0x0062A349);  // 0062A344 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0062A349 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 0062A34C mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 0062A350 pop edi
    c.esi = Pop(c);  // 0062A351 pop esi
    c.ebp = Pop(c);  // 0062A352 pop ebp
    W32(c.fs_base, c.ecx);  // 0062A353 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0062A35A pop ebx
    c.esp = c.esp + 0x20u;  // 0062A35B add esp, 0x20
    return Ret(c);  // 0062A35E ret
}

// BroLvl_piano_lupo_WaitTillLoop_62EE70 (0062EE70): a piece of FUN_0062ed40 (+0x130); the texts Tag_Crew_, Tag_Weapon_Right, Howitzer105_shell, Tag_Weapon_Left, Hwtzer105_shell_spent; calls DynArray_ReserveInt0_PROLOGUE, ScrString_AppendInt, ScriptString_Release, ScriptString_FromText, Scr_WaitTill; the script interface's 0x922188, 0x92261C, 0x922620, 0x9224D0, 0x9224C0; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_WaitTillLoop_62EE70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0062EE70 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0062EE76 push 0xFFFFFFFF
    Push(c, 0x355C8Du);  // 0062EE78 push 0x355C8D
    Push(c, c.eax);  // 0062EE7D push eax
    c.eax = R32(0x921F04u);  // 0062EE7E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0062EE83 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 0062EE8A sub esp, 0x30
    Push(c, c.ebx);  // 0062EE8D push ebx
    Push(c, c.ebp);  // 0062EE8E push ebp
    c.ebx = 0u;  // 0062EE8F xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 0062EE93 push esi
    Push(c, c.edi);  // 0062EE94 push edi
    if (ua != ub) {  // 0062EE95 jz 0x0062EE9C
        c.eax = c.eax + 0x4u;  // 0062EE97 add eax, 0x04
        goto loc_0062EE9E;  // 0062EE9A jmp 0x0062EE9E
    }
    c.eax = 0u;  // 0062EE9C xor eax, eax
loc_0062EE9E:
    c.eax = R32(c.eax);  // 0062EE9E mov eax, [eax]
    Push(c, 0xB2C71186u);  // 0062EEA0 push 0xB2C71186
    Push(c, c.eax);  // 0062EEA5 push eax
    CallAt(c, R32(0x922188u), 0x0062EEAC);  // 0062EEA6 call [0x00922188]
    c.edi = R32(c.esp + 0x58u);  // 0062EEAC mov edi, [esp+0x58]
    Push(c, 0xB660FB48u);  // 0062EEB0 push 0xB660FB48
    Push(c, c.edi);  // 0062EEB5 push edi
    CallAt(c, R32(0x922188u), 0x0062EEBC);  // 0062EEB6 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 0062EEBC add esp, 0x10
    W32(c.esp + 0x10u, c.ebx);  // 0062EEBF mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0062EEC3 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 0062EEC7 mov [esp+0x18], ebx
    Push(c, 0x5u);  // 0062EECB push 0x05
    Push(c, 0x2u);  // 0062EECD push 0x02
    c.ecx = c.esp + 0x18u;  // 0062EECF lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.ebx);  // 0062EED3 mov [esp+0x50], ebx
    CallAt(c, 0x0045D480, 0x0062EEDC);  // 0062EED7 call 0x0045D480
    c.ecx = R32(0x8C9DE8u);  // 0062EEDC mov ecx, [0x008C9DE8]
    c.eax = R32(c.esp + 0x10u);  // 0062EEE2 mov eax, [esp+0x10]
    W32(c.eax + 0x4u, c.ecx);  // 0062EEE6 mov [eax+0x04], ecx
    if (R32(c.esp + 0x18u) <= 0x2u) {  // 0062EEEE jnbe 0x0062EF01
        Push(c, 0x6u);  // 0062EEF0 push 0x06
        Push(c, 0x3u);  // 0062EEF2 push 0x03
        c.ecx = c.esp + 0x18u;  // 0062EEF4 lea ecx, [esp+0x18]
        CallAt(c, 0x0045D480, 0x0062EEFD);  // 0062EEF8 call 0x0045D480
        c.eax = R32(c.esp + 0x10u);  // 0062EEFD mov eax, [esp+0x10]
    }
    ua = R32(c.esp + 0x18u); ub = 0x3u;
    c.edx = R32(0x8C9DF4u);  // 0062EF06 mov edx, [0x008C9DF4]
    W32(c.eax + 0x8u, c.edx);  // 0062EF0C mov [eax+0x08], edx
    if (ua <= ub) {  // 0062EF0F jnbe 0x0062EF22
        Push(c, 0x7u);  // 0062EF11 push 0x07
        Push(c, 0x4u);  // 0062EF13 push 0x04
        c.ecx = c.esp + 0x18u;  // 0062EF15 lea ecx, [esp+0x18]
        CallAt(c, 0x0045D480, 0x0062EF1E);  // 0062EF19 call 0x0045D480
        c.eax = R32(c.esp + 0x10u);  // 0062EF1E mov eax, [esp+0x10]
    }
    c.ecx = R32(0x8C9E00u);  // 0062EF22 mov ecx, [0x008C9E00]
    c.esi = R32(c.esp + 0x58u);  // 0062EF28 mov esi, [esp+0x58]
    W32(c.eax + 0xCu, c.ecx);  // 0062EF2C mov [eax+0x0C], ecx
    if (c.esi < R32(c.esp + 0x18u)) {  // 0062EF33 jnb 0x0062EF3A
        c.eax = c.eax + c.esi * 4;  // 0062EF35 lea eax, [eax+esi*4]
        goto loc_0062EF52;  // 0062EF38 jmp 0x0062EF52
    }
    c.edx = c.esi + 0x4u;  // 0062EF3A lea edx, [esi+0x04]
    Push(c, c.edx);  // 0062EF3D push edx
    c.eax = c.esi + 0x1u;  // 0062EF3E lea eax, [esi+0x01]
    Push(c, c.eax);  // 0062EF41 push eax
    c.ecx = c.esp + 0x18u;  // 0062EF42 lea ecx, [esp+0x18]
    CallAt(c, 0x0045D480, 0x0062EF4B);  // 0062EF46 call 0x0045D480
    c.ecx = R32(c.esp + 0x10u);  // 0062EF4B mov ecx, [esp+0x10]
    c.eax = c.ecx + c.esi * 4;  // 0062EF4F lea eax, [ecx+esi*4]
loc_0062EF52:
    c.ebp = R32(c.eax);  // 0062EF52 mov ebp, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0062EF54 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 0062EF5C push esi
    c.edx = c.esp + 0x54u;  // 0062EF5D lea edx, [esp+0x54]
    Push(c, 0x801498u);  // 0062EF61 push 0x801498
    Push(c, c.edx);  // 0062EF66 push edx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0062EF67 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0062EF6D movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0062EF73 movss [esp+0x48], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0062EF79 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0062EF7F movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0062EF85 movss [esp+0x3C], xmm0
    CallAt(c, 0x0011A7D0, 0x0062EF90);  // 0062EF8B call 0x0011A7D0
    LoadSS(c, 0, R32(0x922EB8u));  // 0062EF90 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0062EF98 push eax
    c.eax = c.esp + 0x2Cu;  // 0062EF99 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0062EF9D push eax
    Push(c, c.edi);  // 0062EF9E push edi
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 0062EF9F mov byte ptr [esp+0x60], 0x01
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0062EFA4 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0062EFAA movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0062EFB0 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x92261Cu), 0x0062EFBC);  // 0062EFB6 call [0x0092261C]
    c.ecx = R32(c.esp + 0x34u);  // 0062EFBC mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 0062EFC0 mov edx, [esp+0x38]
    c.eax = R32(c.esp + 0x3Cu);  // 0062EFC4 mov eax, [esp+0x3C]
    W32(c.esp + 0x4Cu, c.ecx);  // 0062EFC8 mov [esp+0x4C], ecx
    c.esp = c.esp + 0x18u;  // 0062EFCC add esp, 0x18
    c.ecx = c.esp + 0x50u;  // 0062EFCF lea ecx, [esp+0x50]
    W32(c.esp + 0x38u, c.edx);  // 0062EFD3 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 0062EFD7 mov [esp+0x3C], eax
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0062EFDB mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0062EFE4);  // 0062EFDF call 0x0011D640
    Push(c, c.esi);  // 0062EFE4 push esi
    c.ecx = c.esp + 0x54u;  // 0062EFE5 lea ecx, [esp+0x54]
    Push(c, 0x801498u);  // 0062EFE9 push 0x801498
    Push(c, c.ecx);  // 0062EFEE push ecx
    CallAt(c, 0x0011A7D0, 0x0062EFF4);  // 0062EFEF call 0x0011A7D0
    LoadSS(c, 0, R32(0x922EB8u));  // 0062EFF4 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0062EFFC push eax
    c.edx = c.esp + 0x2Cu;  // 0062EFFD lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0062F001 push edx
    Push(c, c.edi);  // 0062F002 push edi
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 0062F003 mov byte ptr [esp+0x60], 0x02
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0062F008 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0062F00E movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0062F014 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922620u), 0x0062F020);  // 0062F01A call [0x00922620]
    c.ecx = R32(c.esp + 0x38u);  // 0062F020 mov ecx, [esp+0x38]
    c.eax = R32(c.esp + 0x34u);  // 0062F024 mov eax, [esp+0x34]
    c.edx = R32(c.esp + 0x3Cu);  // 0062F028 mov edx, [esp+0x3C]
    W32(c.esp + 0x44u, c.ecx);  // 0062F02C mov [esp+0x44], ecx
    c.esp = c.esp + 0x18u;  // 0062F030 add esp, 0x18
    c.ecx = c.esp + 0x50u;  // 0062F033 lea ecx, [esp+0x50]
    W32(c.esp + 0x28u, c.eax);  // 0062F037 mov [esp+0x28], eax
    W32(c.esp + 0x30u, c.edx);  // 0062F03B mov [esp+0x30], edx
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0062F03F mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0062F048);  // 0062F043 call 0x0011D640
    ua = c.esi; ub = 0x1u;
    c.esi = R32(c.esp + 0x54u);  // 0062F04B mov esi, [esp+0x54]
    if (ua == ub) {  // 0062F04F jnz 0x0062F117
        Push(c, 0x8000B4u);  // 0062F055 push 0x8000B4
        c.ecx = c.esp + 0x5Cu;  // 0062F05A lea ecx, [esp+0x5C]
        CallAt(c, 0x0011EB50, 0x0062F063);  // 0062F05E call 0x0011EB50
        Push(c, 0x8000A0u);  // 0062F063 push 0x8000A0
        c.ecx = c.esp + 0x54u;  // 0062F068 lea ecx, [esp+0x54]
        W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 0062F06C mov byte ptr [esp+0x4C], 0x03
        CallAt(c, 0x0011EB50, 0x0062F076);  // 0062F071 call 0x0011EB50
        c.eax = R32(0x921F04u);  // 0062F076 mov eax, [0x00921F04]
        c.eax = R32(c.eax + 0x844u);  // 0062F07B mov eax, [eax+0x844]
        Push(c, c.eax);  // 0062F081 push eax
        c.ecx = c.esp + 0x5Cu;  // 0062F082 lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 0062F086 push ecx
        c.edx = c.esp + 0x58u;  // 0062F087 lea edx, [esp+0x58]
        Push(c, c.edx);  // 0062F08B push edx
        Push(c, c.esi);  // 0062F08C push esi
        W8(c.esp + 0x58u, uint8_t(0x4u));  // 0062F08D mov byte ptr [esp+0x58], 0x04
        CallAt(c, R32(0x9224D0u), 0x0062F098);  // 0062F092 call [0x009224D0]
        c.esp = c.esp + 0x10u;  // 0062F098 add esp, 0x10
        c.ecx = c.esp + 0x50u;  // 0062F09B lea ecx, [esp+0x50]
        W8(c.esp + 0x48u, uint8_t(0x3u));  // 0062F09F mov byte ptr [esp+0x48], 0x03
        CallAt(c, 0x0011D640, 0x0062F0A9);  // 0062F0A4 call 0x0011D640
        c.ecx = c.esp + 0x58u;  // 0062F0A9 lea ecx, [esp+0x58]
        W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0062F0AD mov byte ptr [esp+0x48], bl
        CallAt(c, 0x0011D640, 0x0062F0B6);  // 0062F0B1 call 0x0011D640
        Push(c, 0x8110C0u);  // 0062F0B6 push 0x8110C0
        c.ecx = c.esp + 0x5Cu;  // 0062F0BB lea ecx, [esp+0x5C]
        CallAt(c, 0x0011EB50, 0x0062F0C4);  // 0062F0BF call 0x0011EB50
        Push(c, 0x8110A8u);  // 0062F0C4 push 0x8110A8
        c.ecx = c.esp + 0x54u;  // 0062F0C9 lea ecx, [esp+0x54]
        W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 0062F0CD mov byte ptr [esp+0x4C], 0x05
        CallAt(c, 0x0011EB50, 0x0062F0D7);  // 0062F0D2 call 0x0011EB50
        c.eax = R32(0x921F04u);  // 0062F0D7 mov eax, [0x00921F04]
        c.eax = R32(c.eax + 0x844u);  // 0062F0DC mov eax, [eax+0x844]
        Push(c, c.eax);  // 0062F0E2 push eax
        c.ecx = c.esp + 0x5Cu;  // 0062F0E3 lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 0062F0E7 push ecx
        c.edx = c.esp + 0x58u;  // 0062F0E8 lea edx, [esp+0x58]
        Push(c, c.edx);  // 0062F0EC push edx
        Push(c, c.esi);  // 0062F0ED push esi
        W8(c.esp + 0x58u, uint8_t(0x6u));  // 0062F0EE mov byte ptr [esp+0x58], 0x06
        CallAt(c, R32(0x9224D0u), 0x0062F0F9);  // 0062F0F3 call [0x009224D0]
        c.esp = c.esp + 0x10u;  // 0062F0F9 add esp, 0x10
        c.ecx = c.esp + 0x50u;  // 0062F0FC lea ecx, [esp+0x50]
        W8(c.esp + 0x48u, uint8_t(0x5u));  // 0062F100 mov byte ptr [esp+0x48], 0x05
        CallAt(c, 0x0011D640, 0x0062F10A);  // 0062F105 call 0x0011D640
        c.ecx = c.esp + 0x58u;  // 0062F10A lea ecx, [esp+0x58]
        W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0062F10E mov byte ptr [esp+0x48], bl
        CallAt(c, 0x0011D640, 0x0062F117);  // 0062F112 call 0x0011D640
    }
    c.ebx = 0x9D0BE85Eu;  // 0062F117 mov ebx, 0x9D0BE85E
    // 0062F11C lea esp, [esp] (filler)
loc_0062F120:
    Push(c, c.ebx);  // 0062F120 push ebx
    Push(c, c.ecx);  // 0062F121 push ecx
    c.eax = c.esp;  // 0062F122 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 0062F124 mov [esp+0x58], esp
    W32(c.eax, c.edi);  // 0062F128 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0062F12F);  // 0062F12A call 0x0011E570
    Push(c, c.ebp);  // 0062F12F push ebp
    c.eax = c.esp + 0x34u;  // 0062F130 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0062F134 push eax
    c.ecx = c.esp + 0x44u;  // 0062F135 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0062F139 push ecx
    Push(c, 0x54E3B2B6u);  // 0062F13A push 0x54E3B2B6
    Push(c, c.esi);  // 0062F13F push esi
    CallAt(c, R32(0x9224C0u), 0x0062F146);  // 0062F140 call [0x009224C0]
    c.esp = c.esp + 0x1Cu;  // 0062F146 add esp, 0x1C
    c.eax = 0x54E3B2B6u;  // 0062F149 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0062F14E push eax
    Push(c, c.ecx);  // 0062F14F push ecx
    c.eax = c.esp;  // 0062F150 mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 0062F152 mov [esp+0x58], esp
    W32(c.eax, c.edi);  // 0062F156 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0062F15D);  // 0062F158 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0062F15D add esp, 0x08
    goto loc_0062F120;  // 0062F160 jmp 0x0062F120
}

// BroLvl_piano_lupo_WaitLoop_62F170 (0062F170): calls BroLvl_pianlupo_EntFlag8ECBBB75, ScrField_8ECBBB75_PIANLUPO, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, BroLvl_pianlupo_KeyTable_GetArrayOrAdd, CRT_ftol2, DynArray_ReserveString_PROLOGUE, Scr_StartThread_ent_i_PROLOGUE, Scr_Wait, Scr_WaitTill; the script interface's 0x922188, 0x922B20, 0x922268, 0x9221DC; a loop
void BroLvl_piano_lupo_WaitLoop_62F170(X86Context& c) {
    c.esp = c.esp - 0x50u;  // 0062F170 sub esp, 0x50
    Push(c, c.ebx);  // 0062F173 push ebx
    c.ebx = R32(c.esp + 0x58u);  // 0062F174 mov ebx, [esp+0x58]
    Push(c, c.esi);  // 0062F178 push esi
    Push(c, c.edi);  // 0062F179 push edi
    Push(c, 0x6730AE8u);  // 0062F17A push 0x6730AE8
    Push(c, c.ebx);  // 0062F17F push ebx
    CallAt(c, R32(0x922188u), 0x0062F186);  // 0062F180 call [0x00922188]
    c.esp = c.esp + 0x4u;  // 0062F186 add esp, 0x04
    c.eax = c.esp;  // 0062F189 mov eax, esp
    c.esi = c.esp + 0x64u;  // 0062F18B lea esi, [esp+0x64]
    W32(c.eax, c.ebx);  // 0062F18F mov [eax], ebx
    CallAt(c, 0x00612640, 0x0062F196);  // 0062F191 call 0x00612640
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0062F196 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0062F198 add esp, 0x04
    if ((c.eax & 0xFF) != 0) goto loc_0062F1B0;  // 0062F19D jnz 0x0062F1B0
    Push(c, c.ecx);  // 0062F19F push ecx
    c.eax = c.esp;  // 0062F1A0 mov eax, esp
    W32(c.eax, c.ebx);  // 0062F1A2 mov [eax], ebx
    CallAt(c, 0x006125F0, 0x0062F1A9);  // 0062F1A4 call 0x006125F0
    W8(c.eax, uint8_t(0x0u));  // 0062F1A9 mov byte ptr [eax], 0x00
loc_0062F1AC:
    c.esp = c.esp + 0x4u;  // 0062F1AC add esp, 0x04
loc_0062F1B0:
    Push(c, c.ebx);  // 0062F1B0 push ebx
    CallAt(c, 0x0011DB20, 0x0062F1B6);  // 0062F1B1 call 0x0011DB20
    c.esi = c.eax;  // 0062F1B6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0062F1B8 add esp, 0x04
    if (c.esi == 0) {  // 0062F1BD jnz 0x0062F1C4
        c.esi = 0x922E94u;  // 0062F1BF mov esi, 0x922E94
    }
    Push(c, 0x8ECBBB75u);  // 0062F1C4 push 0x8ECBBB75
    c.ecx = c.esi;  // 0062F1C9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0062F1D0);  // 0062F1CB call 0x0011DB70
    if (c.eax == 0) {  // 0062F1D2 jnz 0x0062F1EE
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0062F1D4 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x60u, uint8_t((c.eax & 0xFF)));  // 0062F1D9 mov byte ptr [esp+0x60], al
        c.ecx = R32(c.esp + 0x60u);  // 0062F1DD mov ecx, [esp+0x60]
        Push(c, c.ecx);  // 0062F1E1 push ecx
        Push(c, 0x8ECBBB75u);  // 0062F1E2 push 0x8ECBBB75
        c.ecx = c.esi;  // 0062F1E7 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0062F1EE);  // 0062F1E9 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_0062F422;  // 0062F1F1 jnz 0x0062F422
    c.edx = R32(0x921F18u);  // 0062F1F7 mov edx, [0x00921F18]
    Push(c, c.edx);  // 0062F1FD push edx
    c.eax = c.esp + 0x48u;  // 0062F1FE lea eax, [esp+0x48]
    Push(c, c.eax);  // 0062F202 push eax
    CallAt(c, R32(0x922B20u), 0x0062F209);  // 0062F203 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0062F209 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 0062F20B mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 0062F20F mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0062F212 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0062F216 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x58u;  // 0062F219 lea ecx, [esp+0x58]
    Push(c, c.ebx);  // 0062F21D push ebx
    Push(c, c.ecx);  // 0062F21E push ecx
    W32(c.esp + 0x44u, c.eax);  // 0062F21F mov [esp+0x44], eax
    CallAt(c, R32(0x922B20u), 0x0062F229);  // 0062F223 call [0x00922B20]
    c.edx = R32(c.eax);  // 0062F229 mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 0062F22B mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 0062F22F mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 0062F232 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0062F236 mov edx, [eax+0x08]
    c.eax = c.esp + 0x3Cu;  // 0062F239 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0062F23D push eax
    c.ecx = c.esp + 0x4Cu;  // 0062F23E lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0062F242 push ecx
    W32(c.esp + 0x58u, c.edx);  // 0062F243 mov [esp+0x58], edx
    CallAt(c, R32(0x922268u), 0x0062F24D);  // 0062F247 call [0x00922268]
    FstpF(c, c.esp + 0x28u);  // 0062F24D fstp [esp+0x28]
    Push(c, c.ebx);  // 0062F251 push ebx
    CallAt(c, 0x0011DB20, 0x0062F257);  // 0062F252 call 0x0011DB20
    c.esi = c.eax;  // 0062F257 mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 0062F259 add esp, 0x1C
    if (c.esi == 0) {  // 0062F25E jnz 0x0062F265
        c.esi = 0x922E94u;  // 0062F260 mov esi, 0x922E94
    }
    Push(c, 0x703296F4u);  // 0062F265 push 0x703296F4
    c.ecx = c.esi;  // 0062F26A mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0062F271);  // 0062F26C call 0x0011DB70
    if (c.eax == 0) {  // 0062F273 jnz 0x0062F294
        LoadSS(c, 0, R32(0x922EACu));  // 0062F275 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0062F27D movss [esp+0x0C], xmm0
        c.edx = R32(c.esp + 0xCu);  // 0062F283 mov edx, [esp+0x0C]
        Push(c, c.edx);  // 0062F287 push edx
        Push(c, 0x703296F4u);  // 0062F288 push 0x703296F4
        c.ecx = c.esi;  // 0062F28D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0062F294);  // 0062F28F call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0062F294 mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 0062F296 mov ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 0062F29A mov [esp+0x14], eax
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0062F29E movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x18u, c.ecx);  // 0062F2A4 mov [esp+0x18], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x18u)) {  // 0062F2AD jbe 0x0062F2B6
        c.eax = 0x1u;  // 0062F2AF mov eax, 0x01
        goto loc_0062F2B8;  // 0062F2B4 jmp 0x0062F2B8
    }
    c.eax = 0u;  // 0062F2B6 xor eax, eax
loc_0062F2B8:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0062F2B8 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0062F2C3 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0062F2C7 jnp 0x0062F413
        Push(c, c.ebx);  // 0062F2CD push ebx
        CallAt(c, 0x0011DB20, 0x0062F2D3);  // 0062F2CE call 0x0011DB20
        c.esi = c.eax;  // 0062F2D3 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0062F2D5 add esp, 0x04
        if (c.esi == 0) {  // 0062F2DA jnz 0x0062F2E1
            c.esi = 0x922E94u;  // 0062F2DC mov esi, 0x922E94
        }
        Push(c, 0x8ECBBB75u);  // 0062F2E1 push 0x8ECBBB75
        c.ecx = c.esi;  // 0062F2E6 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0062F2ED);  // 0062F2E8 call 0x0011DB70
        if (c.eax == 0) {  // 0062F2EF jnz 0x0062F30C
            SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0062F2F1 mov dl, byte ptr [0x00922ED0]
            W8(c.esp + 0x1Cu, uint8_t((c.edx & 0xFF)));  // 0062F2F7 mov byte ptr [esp+0x1C], dl
            c.eax = R32(c.esp + 0x1Cu);  // 0062F2FB mov eax, [esp+0x1C]
            Push(c, c.eax);  // 0062F2FF push eax
            Push(c, 0x8ECBBB75u);  // 0062F300 push 0x8ECBBB75
            c.ecx = c.esi;  // 0062F305 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0062F30C);  // 0062F307 call 0x0011EA10
        }
        Push(c, c.ebx);  // 0062F30C push ebx
        W8(c.eax, uint8_t(0x0u));  // 0062F30D mov byte ptr [eax], 0x00
        CallAt(c, 0x0011DB20, 0x0062F315);  // 0062F310 call 0x0011DB20
        c.esi = c.eax;  // 0062F315 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0062F317 add esp, 0x04
        if (c.esi == 0) {  // 0062F31C jnz 0x0062F323
            c.esi = 0x922E94u;  // 0062F31E mov esi, 0x922E94
        }
        Push(c, 0x77C745B5u);  // 0062F323 push 0x77C745B5
        c.ecx = c.esi;  // 0062F328 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0062F32F);  // 0062F32A call 0x0011DB70
        if (c.eax == 0) {  // 0062F331 jnz 0x0062F352
            LoadSS(c, 0, R32(0x922EACu));  // 0062F333 movss xmm0, dword ptr [0x00922EAC]
            W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0062F33B movss [esp+0x20], xmm0
            c.ecx = R32(c.esp + 0x20u);  // 0062F341 mov ecx, [esp+0x20]
            Push(c, c.ecx);  // 0062F345 push ecx
            Push(c, 0x77C745B5u);  // 0062F346 push 0x77C745B5
            c.ecx = c.esi;  // 0062F34B mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0062F352);  // 0062F34D call 0x0011EA10
        }
        LoadSS(c, 0, R32(c.eax));  // 0062F352 movss xmm0, dword ptr [eax]
        Push(c, c.ebx);  // 0062F356 push ebx
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0062F357 movss [esp+0x28], xmm0
        CallAt(c, 0x0011DB20, 0x0062F362);  // 0062F35D call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0062F362 add esp, 0x04
        if (c.eax == 0) {  // 0062F367 jnz 0x0062F36E
            c.eax = 0x922E94u;  // 0062F369 mov eax, 0x922E94
        }
        Push(c, 0xB910AEBAu);  // 0062F36E push 0xB910AEBA
        c.ecx = c.eax;  // 0062F373 mov ecx, eax
        CallAt(c, 0x00660960, 0x0062F37A);  // 0062F375 call 0x00660960
        x87_push(c, double(F(c.esp + 0x24u)));  // 0062F37A fld [esp+0x24]
        c.edi = c.eax;  // 0062F37E mov edi, eax
        CallAt(c, 0x001F0BF4, 0x0062F385);  // 0062F380 call 0x001F0BF4
        c.esi = c.eax;  // 0062F385 mov esi, eax
        if (c.esi >= R32(c.edi + 0x8u)) {  // 0062F38A jb 0x0062F39B
            c.eax = c.esi + 0x4u;  // 0062F38C lea eax, [esi+0x04]
            Push(c, c.eax);  // 0062F38F push eax
            c.ecx = c.esi + 0x1u;  // 0062F390 lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 0062F393 push ecx
            c.ecx = c.edi;  // 0062F394 mov ecx, edi
            CallAt(c, 0x0045C2E0, 0x0062F39B);  // 0062F396 call 0x0045C2E0
        }
        c.edx = R32(c.edi);  // 0062F39B mov edx, [edi]
        Push(c, 0x0u);  // 0062F39D push 0x00
        Push(c, 0x0u);  // 0062F39F push 0x00
        c.esi = c.edx + c.esi * 4;  // 0062F3A1 lea esi, [edx+esi*4]
        Push(c, 0x0u);  // 0062F3A4 push 0x00
        Push(c, c.esi);  // 0062F3A6 push esi
        Push(c, c.ebx);  // 0062F3A7 push ebx
        CallAt(c, R32(0x9221DCu), 0x0062F3AE);  // 0062F3A8 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 0062F3AE add esp, 0x14
        W32(c.esp + 0x18u, c.eax);  // 0062F3B1 mov [esp+0x18], eax
        c.eax = c.esp + 0x18u;  // 0062F3B5 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0062F3B9 push eax
        Push(c, c.ecx);  // 0062F3BA push ecx
        c.eax = c.esp;  // 0062F3BB mov eax, esp
        Push(c, 0x607BE0u);  // 0062F3BD push 0x607BE0
        Push(c, 0x0u);  // 0062F3C2 push 0x00
        Push(c, 0x0u);  // 0062F3C4 push 0x00
        Push(c, 0x0u);  // 0062F3C6 push 0x00
        Push(c, 0x0u);  // 0062F3C8 push 0x00
        W32(c.eax, c.ebx);  // 0062F3CA mov [eax], ebx
        CallAt(c, 0x0045A680, 0x0062F3D1);  // 0062F3CC call 0x0045A680
        Push(c, c.ebx);  // 0062F3D1 push ebx
        CallAt(c, 0x0011DB20, 0x0062F3D7);  // 0062F3D2 call 0x0011DB20
        c.esi = c.eax;  // 0062F3D7 mov esi, eax
        c.esp = c.esp + 0x20u;  // 0062F3D9 add esp, 0x20
        if (c.esi == 0) {  // 0062F3DE jnz 0x0062F3E5
            c.esi = 0x922E94u;  // 0062F3E0 mov esi, 0x922E94
        }
        Push(c, 0x8ECBBB75u);  // 0062F3E5 push 0x8ECBBB75
        c.ecx = c.esi;  // 0062F3EA mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0062F3F1);  // 0062F3EC call 0x0011DB70
        if (c.eax == 0) {  // 0062F3F3 jnz 0x0062F410
            SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0062F3F5 mov cl, byte ptr [0x00922ED0]
            W8(c.esp + 0x28u, uint8_t((c.ecx & 0xFF)));  // 0062F3FB mov byte ptr [esp+0x28], cl
            c.edx = R32(c.esp + 0x28u);  // 0062F3FF mov edx, [esp+0x28]
            Push(c, c.edx);  // 0062F403 push edx
            Push(c, 0x8ECBBB75u);  // 0062F404 push 0x8ECBBB75
            c.ecx = c.esi;  // 0062F409 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0062F410);  // 0062F40B call 0x0011EA10
        }
        W8(c.eax, uint8_t(0x1u));  // 0062F410 mov byte ptr [eax], 0x01
    }
    Push(c, 0x3E800000u);  // 0062F413 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0062F41D);  // 0062F418 call 0x0011E4F0
    goto loc_0062F1AC;  // 0062F41D jmp 0x0062F1AC
loc_0062F422:
    c.eax = 0x9A73C1C0u;  // 0062F422 mov eax, 0x9A73C1C0
    Push(c, c.eax);  // 0062F427 push eax
    Push(c, c.ecx);  // 0062F428 push ecx
    c.eax = c.esp;  // 0062F429 mov eax, esp
    W32(c.eax, c.ebx);  // 0062F42B mov [eax], ebx
    CallAt(c, 0x0011E570, 0x0062F432);  // 0062F42D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0062F432 add esp, 0x08
    c.edi = Pop(c);  // 0062F435 pop edi
    c.esi = Pop(c);  // 0062F436 pop esi
    c.ebx = Pop(c);  // 0062F437 pop ebx
    c.esp = c.esp + 0x50u;  // 0062F438 add esp, 0x50
    return Ret(c);  // 0062F43B ret
}

// BroLvl_piano_lupo__event8_init_WaitLoop_637A90 (00637A90): a piece of Bro_piano_lupo__event8_init (+0xCA0); the texts Spot_Target_click, binoc_artillery_done, done, done_firing, artillery_fired; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_Wait, ScriptString_FromText, ScriptString_Release, ScrField_003B40C4_PIANLUPO, Scr_HashName, ScrField_028E36D6_PIANLUPO, ScrWait_NotifyName, BroLvl_pianlupo_FinalDeathOrgTargets; the script interface's 0x922808, 0x922214, 0x922530, 0x922928, 0x92216C, 0x9221DC, 0x9221A4, 0x9222BC, 0x922540; a loop; an SEH frame
void BroLvl_piano_lupo__event8_init_WaitLoop_637A90(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00637A90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00637A96 push 0xFFFFFFFF
    Push(c, 0x35645Fu);  // 00637A98 push 0x35645F
    Push(c, c.eax);  // 00637A9D push eax
    W32(c.fs_base, c.esp);  // 00637A9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00637AA5 sub esp, 0x08
    Push(c, c.esi);  // 00637AA8 push esi
    Push(c, c.edi);  // 00637AA9 push edi
    c.edi = R32(c.esp + 0x20u);  // 00637AAA mov edi, [esp+0x20]
    Push(c, c.edi);  // 00637AAE push edi
    CallAt(c, 0x0011DB20, 0x00637AB4);  // 00637AAF call 0x0011DB20
    c.esi = c.eax;  // 00637AB4 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00637AB6 add esp, 0x04
    if (c.esi == 0) {  // 00637ABB jnz 0x00637AC2
        c.esi = 0x922E94u;  // 00637ABD mov esi, 0x922E94
    }
    Push(c, 0x3B40C4u);  // 00637AC2 push 0x3B40C4
    c.ecx = c.esi;  // 00637AC7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00637ACE);  // 00637AC9 call 0x0011DB70
    if (c.eax == 0) {  // 00637AD0 jnz 0x00637AE4
        c.eax = R32(0x922EC0u);  // 00637AD2 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00637AD7 push eax
        Push(c, 0x3B40C4u);  // 00637AD8 push 0x3B40C4
        c.ecx = c.esi;  // 00637ADD mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00637AE4);  // 00637ADF call 0x0011EA10
    }
    if (R32(c.eax) == 0x1u) {  // 00637AE7 jnz 0x00637B07
        Push(c, 0x3F000000u);  // 00637AE9 push 0x3F000000
        CallAt(c, 0x0011E4F0, 0x00637AF3);  // 00637AEE call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00637AF3 add esp, 0x04
        c.ecx = R32(c.esp + 0x10u);  // 00637AF6 mov ecx, [esp+0x10]
        W32(c.fs_base, c.ecx);  // 00637AFA mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 00637B01 pop edi
        c.esi = Pop(c);  // 00637B02 pop esi
        c.esp = c.esp + 0x14u;  // 00637B03 add esp, 0x14
        return Ret(c);  // 00637B06 ret
    }
    c.eax = R32(0x921F04u);  // 00637B07 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x7F8u);  // 00637B0C mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 00637B12 push eax
    CallAt(c, R32(0x922808u), 0x00637B19);  // 00637B13 call [0x00922808]
    c.esp = c.esp + 0x4u;  // 00637B19 add esp, 0x04
    if (c.eax == 0) {  // 00637B1E jnz 0x00637B3E
        Push(c, 0x3DCCCCCDu);  // 00637B20 push 0x3DCCCCCD
        CallAt(c, 0x0011E4F0, 0x00637B2A);  // 00637B25 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00637B2A add esp, 0x04
        c.ecx = R32(c.esp + 0x10u);  // 00637B2D mov ecx, [esp+0x10]
        W32(c.fs_base, c.ecx);  // 00637B31 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 00637B38 pop edi
        c.esi = Pop(c);  // 00637B39 pop esi
        c.esp = c.esp + 0x14u;  // 00637B3A add esp, 0x14
        return Ret(c);  // 00637B3D ret
    }
    c.esi = R32(c.esp + 0x24u);  // 00637B3E mov esi, [esp+0x24]
    Push(c, c.esi);  // 00637B42 push esi
    CallAt(c, R32(0x922214u), 0x00637B49);  // 00637B43 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00637B49 add esp, 0x04
    if (c.eax != 0) {  // 00637B4E jz 0x00637B6F
        c.ecx = R32(0x921F04u);  // 00637B50 mov ecx, [0x00921F04]
        c.eax = R32(c.ecx + 0x7F8u);  // 00637B56 mov eax, [ecx+0x7F8]
        Push(c, c.esi);  // 00637B5C push esi
        Push(c, c.eax);  // 00637B5D push eax
        CallAt(c, R32(0x922530u), 0x00637B64);  // 00637B5E call [0x00922530]
        c.esp = c.esp + 0x8u;  // 00637B64 add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_00637CE4;  // 00637B69 jz 0x00637CE4
    }
    c.eax = R32(0x921F04u);  // 00637B6F mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00637B76 jz 0x00637B7D
        c.eax = c.eax + 0x4u;  // 00637B78 add eax, 0x04
        goto loc_00637B7F;  // 00637B7B jmp 0x00637B7F
    }
    c.eax = 0u;  // 00637B7D xor eax, eax
loc_00637B7F:
    c.esi = R32(c.eax);  // 00637B7F mov esi, [eax]
    Push(c, 0xCu);  // 00637B81 push 0x0C
    CallAt(c, R32(0x922928u), 0x00637B89);  // 00637B83 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00637B89 add esp, 0x04
    if (c.eax != 0) {  // 00637B8E jz 0x00637BA2
        W32(c.eax, 0x7F5BA0u);  // 00637B90 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x612000u);  // 00637B96 mov dword ptr [eax+0x04], 0x612000
        W32(c.eax + 0x8u, c.esi);  // 00637B9D mov [eax+0x08], esi
        goto loc_00637BA4;  // 00637BA0 jmp 0x00637BA4
    }
    c.eax = 0u;  // 00637BA2 xor eax, eax
loc_00637BA4:
    Push(c, 0x0u);  // 00637BA4 push 0x00
    Push(c, c.eax);  // 00637BA6 push eax
    Push(c, c.esi);  // 00637BA7 push esi
    Push(c, 0x0u);  // 00637BA8 push 0x00
    Push(c, 0x0u);  // 00637BAA push 0x00
    Push(c, 0x0u);  // 00637BAC push 0x00
    CallAt(c, R32(0x92216Cu), 0x00637BB4);  // 00637BAE call [0x0092216C]
    c.edx = R32(0x921F04u);  // 00637BB4 mov edx, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00637BBA add esp, 0x18
    Push(c, 0x811758u);  // 00637BBD push 0x811758
    c.ecx = c.esp + 0x24u;  // 00637BC2 lea ecx, [esp+0x24]
    W32(c.edx + 0x870u, 0x1u);  // 00637BC6 mov dword ptr [edx+0x870], 0x01
    CallAt(c, 0x0011EB50, 0x00637BD5);  // 00637BD0 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00637BD5 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x7F8u);  // 00637BDA mov eax, [eax+0x7F8]
    Push(c, 0x1u);  // 00637BE0 push 0x01
    Push(c, 0x0u);  // 00637BE2 push 0x00
    Push(c, 0x0u);  // 00637BE4 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 00637BE6 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00637BEA push ecx
    Push(c, c.eax);  // 00637BEB push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00637BEC mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221DCu), 0x00637BFA);  // 00637BF4 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00637BFA add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 00637BFD lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00637C01 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00637C0E);  // 00637C09 call 0x0011D640
    Push(c, c.ecx);  // 00637C0E push ecx
    c.eax = c.esp;  // 00637C0F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00637C11 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 00637C15 mov [eax], edi
    CallAt(c, 0x00612310, 0x00637C1C);  // 00637C17 call 0x00612310
    W32(c.eax, 0x1u);  // 00637C1C mov dword ptr [eax], 0x01
    c.eax = R32(0x921F04u);  // 00637C22 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x9B4u);  // 00637C27 mov ecx, [eax+0x9B4]
    c.ecx = c.ecx - 1u;  // 00637C2D dec ecx
    Push(c, 0xCu);  // 00637C2E push 0x0C
    W32(c.eax + 0x9B4u, c.ecx);  // 00637C30 mov [eax+0x9B4], ecx
    CallAt(c, R32(0x922928u), 0x00637C3C);  // 00637C36 call [0x00922928]
    c.esi = 0u;  // 00637C3C xor esi, esi
    c.esp = c.esp + 0x8u;  // 00637C3E add esp, 0x08
    if (c.eax != c.esi) {  // 00637C43 jz 0x00637C57
        W32(c.eax, 0x7F5BA0u);  // 00637C45 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x633C30u);  // 00637C4B mov dword ptr [eax+0x04], 0x633C30
        W32(c.eax + 0x8u, c.edi);  // 00637C52 mov [eax+0x08], edi
        goto loc_00637C59;  // 00637C55 jmp 0x00637C59
    }
    c.eax = 0u;  // 00637C57 xor eax, eax
loc_00637C59:
    Push(c, c.esi);  // 00637C59 push esi
    Push(c, c.eax);  // 00637C5A push eax
    Push(c, c.edi);  // 00637C5B push edi
    Push(c, c.esi);  // 00637C5C push esi
    Push(c, c.esi);  // 00637C5D push esi
    Push(c, c.esi);  // 00637C5E push esi
    CallAt(c, R32(0x92216Cu), 0x00637C65);  // 00637C5F call [0x0092216C]
    c.edx = R32(0x921F04u);  // 00637C65 mov edx, [0x00921F04]
    W32(c.edx + 0x870u, c.esi);  // 00637C6B mov [edx+0x870], esi
    c.eax = R32(0x921F04u);  // 00637C71 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00637C76 add esp, 0x18
    if (c.eax != c.esi) {  // 00637C7B jz 0x00637C80
        c.esi = c.eax + 0x4u;  // 00637C7D lea esi, [eax+0x04]
    }
    c.eax = c.esp + 0x20u;  // 00637C80 lea eax, [esp+0x20]
    Push(c, 0x80E378u);  // 00637C84 push 0x80E378
    Push(c, c.eax);  // 00637C89 push eax
    CallAt(c, 0x0011D890, 0x00637C8F);  // 00637C8A call 0x0011D890
    c.eax = R32(c.eax);  // 00637C8F mov eax, [eax]
    c.ecx = R32(c.esi);  // 00637C91 mov ecx, [esi]
    Push(c, c.eax);  // 00637C93 push eax
    Push(c, c.ecx);  // 00637C94 push ecx
    CallAt(c, R32(0x9221A4u), 0x00637C9B);  // 00637C95 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00637C9B add esp, 0x10
    Push(c, 0x83AE34u);  // 00637C9E push 0x83AE34
    c.ecx = c.esp + 0x24u;  // 00637CA3 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00637CAC);  // 00637CA7 call 0x0011EB50
    Push(c, c.ecx);  // 00637CAC push ecx
    c.eax = c.esp;  // 00637CAD mov eax, esp
    W32(c.esp + 0x1Cu, 0x1u);  // 00637CAF mov dword ptr [esp+0x1C], 0x01
    W32(c.esp + 0xCu, c.esp);  // 00637CB7 mov [esp+0x0C], esp
    W32(c.eax, c.edi);  // 00637CBB mov [eax], edi
    CallAt(c, 0x00612920, 0x00637CC2);  // 00637CBD call 0x00612920
    c.eax = R32(c.eax);  // 00637CC2 mov eax, [eax]
    c.ecx = c.esp + 0x24u;  // 00637CC4 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00637CC8 push ecx
    Push(c, c.eax);  // 00637CC9 push eax
    CallAt(c, R32(0x9222BCu), 0x00637CD0);  // 00637CCA call [0x009222BC]
    c.esp = c.esp + 0xCu;  // 00637CD0 add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 00637CD3 lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00637CD7 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00637CE4);  // 00637CDF call 0x0011D640
loc_00637CE4:
    c.ecx = R32(0x921F04u);  // 00637CE4 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x9B4u);  // 00637CEA mov eax, [ecx+0x9B4]
    c.edx = 0u;  // 00637CF0 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00637CF4 setnle dl
    c.eax = c.edx;  // 00637CF7 mov eax, edx
    if (c.eax == 0) goto loc_00637D26;  // 00637CFB jz 0x00637D26
    // 00637CFD lea ecx, [ecx] (filler)
loc_00637D00:
    Push(c, 0x3F000000u);  // 00637D00 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00637D0A);  // 00637D05 call 0x0011E4F0
    c.ecx = R32(0x921F04u);  // 00637D0A mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x9B4u);  // 00637D10 mov eax, [ecx+0x9B4]
    c.edx = 0u;  // 00637D16 xor edx, edx
    c.esp = c.esp + 0x4u;  // 00637D18 add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00637D1D setnle dl
    c.eax = c.edx;  // 00637D20 mov eax, edx
    if (c.eax != 0) goto loc_00637D00;  // 00637D24 jnz 0x00637D00
loc_00637D26:
    c.eax = R32(c.ecx + 0x9B4u);  // 00637D26 mov eax, [ecx+0x9B4]
    if (c.eax == 0) {  // 00637D2E jnz 0x00637D80
        Push(c, 0x8115CCu);  // 00637D30 push 0x8115CC
        Push(c, c.ecx);  // 00637D35 push ecx
        c.eax = c.esp;  // 00637D36 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 00637D38 mov [esp+0x28], esp
        W32(c.eax, c.edi);  // 00637D3C mov [eax], edi
        CallAt(c, 0x0011E750, 0x00637D43);  // 00637D3E call 0x0011E750
        c.eax = c.esp + 0x14u;  // 00637D43 lea eax, [esp+0x14]
        Push(c, 0x811748u);  // 00637D47 push 0x811748
        Push(c, c.eax);  // 00637D4C push eax
        CallAt(c, 0x0011D890, 0x00637D52);  // 00637D4D call 0x0011D890
        c.ecx = R32(c.eax);  // 00637D52 mov ecx, [eax]
        Push(c, c.ecx);  // 00637D54 push ecx
        Push(c, c.edi);  // 00637D55 push edi
        CallAt(c, R32(0x9221A4u), 0x00637D5C);  // 00637D56 call [0x009221A4]
        c.esp = c.esp + 0x14u;  // 00637D5C add esp, 0x14
        c.eax = c.esp;  // 00637D5F mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 00637D61 mov [esp+0x24], esp
        W32(c.eax, c.edi);  // 00637D65 mov [eax], edi
        CallAt(c, 0x006261B0, 0x00637D6C);  // 00637D67 call 0x006261B0
        Push(c, 0x3F800000u);  // 00637D6C push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x00637D76);  // 00637D71 call 0x0011E4F0
        Push(c, c.edi);  // 00637D76 push edi
        CallAt(c, R32(0x922540u), 0x00637D7D);  // 00637D77 call [0x00922540]
        c.esp = c.esp + 0xCu;  // 00637D7D add esp, 0x0C
    }
    c.ecx = R32(c.esp + 0x10u);  // 00637D80 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 00637D84 pop edi
    W32(c.fs_base, c.ecx);  // 00637D85 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00637D8C pop esi
    c.esp = c.esp + 0x14u;  // 00637D8D add esp, 0x14
    return Ret(c);  // 00637D90 ret
}

// BroLvl_piano_lupo_Ev3SkiptoVehicles_Wait_63B710 (0063B710): the texts aa_truck, ev3_truck_skipto, start_jeep, ev3_jeep_skipto, jeep, script_model, v_m3a1_halftrack_qd50_door; calls ScriptString_FromText, ScriptString_Copy, BroLvl_piano_lupo_VehicleEventThread, Scr_Wait, ScriptString_Release; the script interface's 0x922568, 0x9228B8, 0x922B20, 0x9222F0, 0x922BA0, 0x922BA4, 0x922548; an SEH frame
void BroLvl_piano_lupo_Ev3SkiptoVehicles_Wait_63B710(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0063B710 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0063B716 push 0xFFFFFFFF
    Push(c, 0x35696Bu);  // 0063B718 push 0x35696B
    Push(c, c.eax);  // 0063B71D push eax
    c.eax = R32(0x921F04u);  // 0063B71E mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0063B723 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 0063B72A sub esp, 0x30
    ua = c.eax;
    Push(c, c.esi);  // 0063B72F push esi
    Push(c, c.edi);  // 0063B730 push edi
    if (ua != 0) {  // 0063B731 jz 0x0063B738
        c.esi = c.eax + 0x4u;  // 0063B733 lea esi, [eax+0x04]
        goto loc_0063B73A;  // 0063B736 jmp 0x0063B73A
    }
    c.esi = 0u;  // 0063B738 xor esi, esi
loc_0063B73A:
    Push(c, c.ecx);  // 0063B73A push ecx
    W32(c.esp + 0xCu, c.esp);  // 0063B73B mov [esp+0x0C], esp
    c.eax = c.esp;  // 0063B73F mov eax, esp
    Push(c, c.ecx);  // 0063B741 push ecx
    c.ecx = c.esp;  // 0063B742 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0063B744 mov [esp+0x10], esp
    Push(c, 0x811ABCu);  // 0063B748 push 0x811ABC
    W32(c.eax, 0x1u);  // 0063B74D mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0063B758);  // 0063B753 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063B758 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063B75D mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063B763 push eax
    Push(c, c.ecx);  // 0063B764 push ecx
    Push(c, c.ecx);  // 0063B765 push ecx
    c.ecx = c.esp;  // 0063B766 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0063B768 mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 0063B76C push 0x922E90
    W32(c.esp + 0x58u, 0x0u);  // 0063B771 mov dword ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D5E0, 0x0063B77E);  // 0063B779 call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0063B77E mov edx, [0x00922EA4]
    c.eax = 0x493E0u;  // 0063B784 mov eax, 0x493E0
    Push(c, c.eax);  // 0063B789 push eax
    Push(c, c.edx);  // 0063B78A push edx
    Push(c, c.ecx);  // 0063B78B push ecx
    c.ecx = c.esp;  // 0063B78C mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0063B78E mov [esp+0x34], esp
    Push(c, 0x811B60u);  // 0063B792 push 0x811B60
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 0063B797 mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011EB50, 0x0063B7A1);  // 0063B79C call 0x0011EB50
    Push(c, c.ecx);  // 0063B7A1 push ecx
    c.ecx = c.esp;  // 0063B7A2 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0063B7A4 mov [esp+0x3C], esp
    Push(c, 0x811ABCu);  // 0063B7A8 push 0x811ABC
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 0063B7AD mov byte ptr [esp+0x68], 0x02
    CallAt(c, 0x0011EB50, 0x0063B7B7);  // 0063B7B2 call 0x0011EB50
    Push(c, c.ecx);  // 0063B7B7 push ecx
    c.ecx = R32(c.esi);  // 0063B7B8 mov ecx, [esi]
    c.eax = c.esp;  // 0063B7BA mov eax, esp
    c.edx = c.esp + 0x44u;  // 0063B7BC lea edx, [esp+0x44]
    W32(c.esp + 0x40u, c.esp);  // 0063B7C0 mov [esp+0x40], esp
    c.edi = c.edi | 0xFFFFFFFFu;  // 0063B7C4 or edi, 0xFFFFFFFF
    Push(c, c.edx);  // 0063B7C7 push edx
    W32(c.eax, c.ecx);  // 0063B7C8 mov [eax], ecx
    W32(c.esp + 0x6Cu, c.edi);  // 0063B7CA mov [esp+0x6C], edi
    CallAt(c, 0x006397F0, 0x0063B7D3);  // 0063B7CE call 0x006397F0
    c.eax = R32(c.eax);  // 0063B7D3 mov eax, [eax]
    c.ecx = R32(0x921F04u);  // 0063B7D5 mov ecx, [0x00921F04]
    W32(c.ecx + 0x990u, c.eax);  // 0063B7DB mov [ecx+0x990], eax
    c.esi = R32(0x921F04u);  // 0063B7E1 mov esi, [0x00921F04]
    c.esp = c.esp + 0x28u;  // 0063B7E7 add esp, 0x28
    W32(c.esp + 0x20u, c.esp);  // 0063B7EA mov [esp+0x20], esp
    c.eax = c.esp;  // 0063B7EE mov eax, esp
    Push(c, c.ecx);  // 0063B7F0 push ecx
    c.ecx = c.esp;  // 0063B7F1 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0063B7F3 mov [esp+0x24], esp
    Push(c, 0x811B54u);  // 0063B7F7 push 0x811B54
    c.esi = c.esi + 0x4u;  // 0063B7FC add esi, 0x04
    W32(c.eax, 0x1u);  // 0063B7FF mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0063B80A);  // 0063B805 call 0x0011EB50
    c.edx = R32(0x922EA4u);  // 0063B80A mov edx, [0x00922EA4]
    c.eax = R32(0x922EBCu);  // 0063B810 mov eax, [0x00922EBC]
    Push(c, c.edx);  // 0063B815 push edx
    Push(c, c.eax);  // 0063B816 push eax
    Push(c, c.ecx);  // 0063B817 push ecx
    c.ecx = c.esp;  // 0063B818 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0063B81A mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 0063B81E push 0x922E90
    W32(c.esp + 0x58u, 0x3u);  // 0063B823 mov dword ptr [esp+0x58], 0x03
    CallAt(c, 0x0011D5E0, 0x0063B830);  // 0063B82B call 0x0011D5E0
    c.ecx = R32(0x922EA4u);  // 0063B830 mov ecx, [0x00922EA4]
    c.eax = 0x7530u;  // 0063B836 mov eax, 0x7530
    Push(c, c.eax);  // 0063B83B push eax
    Push(c, c.ecx);  // 0063B83C push ecx
    Push(c, c.ecx);  // 0063B83D push ecx
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 0063B83E mov byte ptr [esp+0x60], 0x04
    c.ecx = c.esp;  // 0063B843 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0063B845 mov [esp+0x34], esp
    Push(c, 0x811B44u);  // 0063B849 push 0x811B44
    CallAt(c, 0x0011EB50, 0x0063B853);  // 0063B84E call 0x0011EB50
    Push(c, c.ecx);  // 0063B853 push ecx
    c.ecx = c.esp;  // 0063B854 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0063B856 mov [esp+0x34], esp
    Push(c, 0x7F82A4u);  // 0063B85A push 0x7F82A4
    W8(c.esp + 0x68u, uint8_t(0x5u));  // 0063B85F mov byte ptr [esp+0x68], 0x05
    CallAt(c, 0x0011EB50, 0x0063B869);  // 0063B864 call 0x0011EB50
    c.edx = R32(c.esi);  // 0063B869 mov edx, [esi]
    Push(c, c.ecx);  // 0063B86B push ecx
    c.eax = c.esp;  // 0063B86C mov eax, esp
    W32(c.eax, c.edx);  // 0063B86E mov [eax], edx
    c.eax = c.esp + 0x30u;  // 0063B870 lea eax, [esp+0x30]
    W32(c.esp + 0x44u, c.esp);  // 0063B874 mov [esp+0x44], esp
    Push(c, c.eax);  // 0063B878 push eax
    W32(c.esp + 0x6Cu, c.edi);  // 0063B879 mov [esp+0x6C], edi
    CallAt(c, 0x006397F0, 0x0063B882);  // 0063B87D call 0x006397F0
    c.ecx = R32(c.eax);  // 0063B882 mov ecx, [eax]
    c.edx = R32(0x921F04u);  // 0063B884 mov edx, [0x00921F04]
    Push(c, 0x3F000000u);  // 0063B88A push 0x3F000000
    W32(c.edx + 0x948u, c.ecx);  // 0063B88F mov [edx+0x948], ecx
    CallAt(c, 0x0011E4F0, 0x0063B89A);  // 0063B895 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0063B89A mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x990u);  // 0063B89F mov eax, [eax+0x990]
    Push(c, c.eax);  // 0063B8A5 push eax
    CallAt(c, R32(0x922568u), 0x0063B8AC);  // 0063B8A6 call [0x00922568]
    c.ecx = R32(0x921F04u);  // 0063B8AC mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x990u);  // 0063B8B2 mov eax, [ecx+0x990]
    Push(c, c.eax);  // 0063B8B8 push eax
    CallAt(c, R32(0x9228B8u), 0x0063B8BF);  // 0063B8B9 call [0x009228B8]
    c.esp = c.esp + 0x38u;  // 0063B8BF add esp, 0x38
    Push(c, 0x83AB98u);  // 0063B8C2 push 0x83AB98
    c.ecx = c.esp + 0xCu;  // 0063B8C7 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0063B8D0);  // 0063B8CB call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0063B8D0 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x990u);  // 0063B8D6 mov eax, [edx+0x990]
    Push(c, c.eax);  // 0063B8DC push eax
    c.ecx = c.esp + 0x30u;  // 0063B8DD lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0063B8E1 push ecx
    W32(c.esp + 0x48u, 0x6u);  // 0063B8E2 mov dword ptr [esp+0x48], 0x06
    CallAt(c, R32(0x922B20u), 0x0063B8F0);  // 0063B8EA call [0x00922B20]
    c.edx = R32(c.eax);  // 0063B8F0 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 0063B8F2 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 0063B8F6 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 0063B8F9 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0063B8FD mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0063B900 push 0x00
    c.eax = c.esp + 0x2Cu;  // 0063B902 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0063B906 push eax
    c.ecx = c.esp + 0x18u;  // 0063B907 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0063B90B push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 0063B90C mov [esp+0x3C], edx
    CallAt(c, R32(0x9222F0u), 0x0063B916);  // 0063B910 call [0x009222F0]
    c.edx = R32(0x921F04u);  // 0063B916 mov edx, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 0063B91C add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0063B91F lea ecx, [esp+0x08]
    W32(c.edx + 0x988u, c.eax);  // 0063B923 mov [edx+0x988], eax
    W32(c.esp + 0x40u, c.edi);  // 0063B929 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x0063B932);  // 0063B92D call 0x0011D640
    c.eax = R32(0x921F04u);  // 0063B932 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x990u);  // 0063B937 mov ecx, [eax+0x990]
    Push(c, c.ecx);  // 0063B93D push ecx
    c.edx = c.esp + 0x30u;  // 0063B93E lea edx, [esp+0x30]
    Push(c, c.edx);  // 0063B942 push edx
    CallAt(c, R32(0x922BA0u), 0x0063B949);  // 0063B943 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0063B949 mov edx, [eax]
    Push(c, c.ecx);  // 0063B94B push ecx
    c.ecx = c.esp;  // 0063B94C mov ecx, esp
    W32(c.ecx, c.edx);  // 0063B94E mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0063B950 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0063B953 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0063B956 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 0063B959 mov [ecx+0x08], eax
    c.ecx = R32(0x921F04u);  // 0063B95C mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x988u);  // 0063B962 mov edx, [ecx+0x988]
    Push(c, c.edx);  // 0063B968 push edx
    CallAt(c, R32(0x922BA4u), 0x0063B96F);  // 0063B969 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0063B96F add esp, 0x10
    Push(c, 0x810840u);  // 0063B972 push 0x810840
    c.ecx = c.esp + 0x10u;  // 0063B977 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0063B980);  // 0063B97B call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0063B980 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x844u);  // 0063B985 mov ecx, [eax+0x844]
    c.eax = R32(c.eax + 0x988u);  // 0063B98B mov eax, [eax+0x988]
    Push(c, c.ecx);  // 0063B991 push ecx
    c.ecx = c.esp + 0x10u;  // 0063B992 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0063B996 push ecx
    Push(c, c.eax);  // 0063B997 push eax
    W32(c.esp + 0x4Cu, 0x7u);  // 0063B998 mov dword ptr [esp+0x4C], 0x07
    CallAt(c, R32(0x922548u), 0x0063B9A6);  // 0063B9A0 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0063B9A6 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0063B9A9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.edi);  // 0063B9AD mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x0063B9B6);  // 0063B9B1 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 0063B9B6 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 0063B9BA pop edi
    W32(c.fs_base, c.ecx);  // 0063B9BB mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0063B9C2 pop esi
    c.esp = c.esp + 0x3Cu;  // 0063B9C3 add esp, 0x3C
    return Ret(c);  // 0063B9C6 ret
}

// BroLvl_piano_lupo__event5_falling_ruins_Wait_63D4A0 (0063D4A0): a piece of Bro_piano_lupo__event5_falling_ruins (+0x7C0); the texts hanomag_bridge, ev5_bridge_vehicle, hanomag, PIA_ADDL01_DEN_HalftrackO, SQD_BLO_INA_01_FindCover, SQD_HAW_SPD_03_GetDown, piano_lupo_zone11a, ev6_start_trig, trigger; calls ScriptString_FromText, ScriptString_Copy, BroLvl_piano_lupo_VehicleEventThread, Scr_Wait, ScriptString_Release, Scr_WaitOnObject, ScrWait_NotifyName; the script interface's 0x9228B0, 0x922928, 0x92216C, 0x92220C, 0x922494, 0x9221C4, 0x922540; an SEH frame
void BroLvl_piano_lupo__event5_falling_ruins_Wait_63D4A0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0063D4A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0063D4A6 push 0xFFFFFFFF
    Push(c, 0x356CABu);  // 0063D4A8 push 0x356CAB
    Push(c, c.eax);  // 0063D4AD push eax
    c.eax = R32(0x921F04u);  // 0063D4AE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0063D4B3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0063D4BA sub esp, 0x14
    ua = c.eax;
    Push(c, c.ebx);  // 0063D4BF push ebx
    Push(c, c.esi);  // 0063D4C0 push esi
    Push(c, c.edi);  // 0063D4C1 push edi
    if (ua != 0) {  // 0063D4C2 jz 0x0063D4C9
        c.esi = c.eax + 0x4u;  // 0063D4C4 lea esi, [eax+0x04]
        goto loc_0063D4CB;  // 0063D4C7 jmp 0x0063D4CB
    }
    c.esi = 0u;  // 0063D4C9 xor esi, esi
loc_0063D4CB:
    Push(c, c.ecx);  // 0063D4CB push ecx
    W32(c.esp + 0x10u, c.esp);  // 0063D4CC mov [esp+0x10], esp
    c.eax = c.esp;  // 0063D4D0 mov eax, esp
    Push(c, c.ecx);  // 0063D4D2 push ecx
    c.ecx = c.esp;  // 0063D4D3 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0063D4D5 mov [esp+0x14], esp
    Push(c, 0x8107DCu);  // 0063D4D9 push 0x8107DC
    W32(c.eax, 0x4u);  // 0063D4DE mov dword ptr [eax], 0x04
    CallAt(c, 0x0011EB50, 0x0063D4E9);  // 0063D4E4 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 0063D4E9 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 0063D4EE mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 0063D4F4 push eax
    Push(c, c.ecx);  // 0063D4F5 push ecx
    Push(c, c.ecx);  // 0063D4F6 push ecx
    c.ecx = c.esp;  // 0063D4F7 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0063D4F9 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0063D4FD push 0x922E90
    W32(c.esp + 0x40u, 0x0u);  // 0063D502 mov dword ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D5E0, 0x0063D50F);  // 0063D50A call 0x0011D5E0
    c.xmm[0] = X86Xmm{};  // 0063D50F xorps xmm0, xmm0
    Push(c, c.ecx);  // 0063D512 push ecx
    c.eax = c.esp;  // 0063D513 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0063D515 mov [esp+0x30], esp
    Push(c, c.ecx);  // 0063D519 push ecx
    W32(c.eax, 0x3E8u);  // 0063D51A mov dword ptr [eax], 0x3E8
    W32(c.esp + 0x34u, c.esp);  // 0063D520 mov [esp+0x34], esp
    c.eax = c.esp;  // 0063D524 mov eax, esp
    Push(c, c.ecx);  // 0063D526 push ecx
    c.ecx = c.esp;  // 0063D527 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0063D529 mov [esp+0x38], esp
    Push(c, 0x811DE4u);  // 0063D52D push 0x811DE4
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0063D532 mov byte ptr [esp+0x4C], 0x01
    W32(c.eax, c.xmm[0].u[0]);  // 0063D537 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0063D540);  // 0063D53B call 0x0011EB50
    Push(c, c.ecx);  // 0063D540 push ecx
    c.ecx = c.esp;  // 0063D541 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0063D543 mov [esp+0x40], esp
    Push(c, 0x811A30u);  // 0063D547 push 0x811A30
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 0063D54C mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011EB50, 0x0063D556);  // 0063D551 call 0x0011EB50
    c.edx = R32(c.esi);  // 0063D556 mov edx, [esi]
    Push(c, c.ecx);  // 0063D558 push ecx
    c.eax = c.esp;  // 0063D559 mov eax, esp
    W32(c.eax, c.edx);  // 0063D55B mov [eax], edx
    c.eax = c.esp + 0x34u;  // 0063D55D lea eax, [esp+0x34]
    W32(c.esp + 0x44u, c.esp);  // 0063D561 mov [esp+0x44], esp
    c.edi = c.edi | 0xFFFFFFFFu;  // 0063D565 or edi, 0xFFFFFFFF
    Push(c, c.eax);  // 0063D568 push eax
    W32(c.esp + 0x54u, c.edi);  // 0063D569 mov [esp+0x54], edi
    CallAt(c, 0x006397F0, 0x0063D572);  // 0063D56D call 0x006397F0
    c.esi = R32(c.esp + 0x38u);  // 0063D572 mov esi, [esp+0x38]
    Push(c, c.esi);  // 0063D576 push esi
    CallAt(c, R32(0x9228B0u), 0x0063D57D);  // 0063D577 call [0x009228B0]
    Push(c, 0xCu);  // 0063D57D push 0x0C
    CallAt(c, R32(0x922928u), 0x0063D585);  // 0063D57F call [0x00922928]
    c.esp = c.esp + 0x34u;  // 0063D585 add esp, 0x34
    if (c.eax != 0) {  // 0063D58A jz 0x0063D59E
        W32(c.eax, 0x7F5BA0u);  // 0063D58C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60EFE0u);  // 0063D592 mov dword ptr [eax+0x04], 0x60EFE0
        W32(c.eax + 0x8u, c.esi);  // 0063D599 mov [eax+0x08], esi
        goto loc_0063D5A0;  // 0063D59C jmp 0x0063D5A0
    }
    c.eax = 0u;  // 0063D59E xor eax, eax
loc_0063D5A0:
    Push(c, 0x0u);  // 0063D5A0 push 0x00
    Push(c, c.eax);  // 0063D5A2 push eax
    Push(c, c.esi);  // 0063D5A3 push esi
    Push(c, 0x0u);  // 0063D5A4 push 0x00
    Push(c, 0x0u);  // 0063D5A6 push 0x00
    Push(c, 0x0u);  // 0063D5A8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063D5B0);  // 0063D5AA call [0x0092216C]
    Push(c, 0x40400000u);  // 0063D5B0 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0063D5BA);  // 0063D5B5 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0063D5BA add esp, 0x1C
    Push(c, 0x811DC8u);  // 0063D5BD push 0x811DC8
    c.ecx = c.esp + 0x10u;  // 0063D5C2 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0063D5CB);  // 0063D5C6 call 0x0011EB50
    c.ecx = R32(0x921F04u);  // 0063D5CB mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x960u);  // 0063D5D1 mov eax, [ecx+0x960]
    Push(c, 0x0u);  // 0063D5D7 push 0x00
    Push(c, 0x0u);  // 0063D5D9 push 0x00
    c.edx = c.esp + 0x14u;  // 0063D5DB lea edx, [esp+0x14]
    Push(c, c.edx);  // 0063D5DF push edx
    Push(c, c.eax);  // 0063D5E0 push eax
    W32(c.esp + 0x38u, 0x3u);  // 0063D5E1 mov dword ptr [esp+0x38], 0x03
    CallAt(c, R32(0x92220Cu), 0x0063D5EF);  // 0063D5E9 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0063D5EF add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0063D5F2 lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.edi);  // 0063D5F6 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0063D5FF);  // 0063D5FA call 0x0011D640
    Push(c, 0x40000000u);  // 0063D5FF push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0063D609);  // 0063D604 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0063D609 add esp, 0x04
    Push(c, 0x7F5980u);  // 0063D60C push 0x7F5980
    c.ecx = c.esp + 0x10u;  // 0063D611 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0063D61A);  // 0063D615 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0063D61A mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x854u);  // 0063D61F mov eax, [eax+0x854]
    Push(c, 0x0u);  // 0063D625 push 0x00
    Push(c, 0x0u);  // 0063D627 push 0x00
    c.ecx = c.esp + 0x14u;  // 0063D629 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0063D62D push ecx
    Push(c, c.eax);  // 0063D62E push eax
    W32(c.esp + 0x38u, 0x4u);  // 0063D62F mov dword ptr [esp+0x38], 0x04
    CallAt(c, R32(0x92220Cu), 0x0063D63D);  // 0063D637 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0063D63D add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0063D640 lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.edi);  // 0063D644 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0063D64D);  // 0063D648 call 0x0011D640
    Push(c, 0x3F800000u);  // 0063D64D push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0063D657);  // 0063D652 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0063D657 add esp, 0x04
    Push(c, 0x811DB0u);  // 0063D65A push 0x811DB0
    c.ecx = c.esp + 0x10u;  // 0063D65F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0063D668);  // 0063D663 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0063D668 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0063D66E mov eax, [edx+0x854]
    Push(c, 0x0u);  // 0063D674 push 0x00
    Push(c, 0x0u);  // 0063D676 push 0x00
    c.ecx = c.esp + 0x14u;  // 0063D678 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0063D67C push ecx
    Push(c, c.eax);  // 0063D67D push eax
    W32(c.esp + 0x38u, 0x5u);  // 0063D67E mov dword ptr [esp+0x38], 0x05
    CallAt(c, R32(0x92220Cu), 0x0063D68C);  // 0063D686 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0063D68C add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0063D68F lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.edi);  // 0063D693 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0063D69C);  // 0063D697 call 0x0011D640
    Push(c, 0x811D9Cu);  // 0063D69C push 0x811D9C
    c.ecx = c.esp + 0x10u;  // 0063D6A1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0063D6AA);  // 0063D6A5 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 0063D6AA lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0063D6AE push edx
    W32(c.esp + 0x2Cu, 0x6u);  // 0063D6AF mov dword ptr [esp+0x2C], 0x06
    CallAt(c, R32(0x922494u), 0x0063D6BD);  // 0063D6B7 call [0x00922494]
    Push(c, c.eax);  // 0063D6BD push eax
    CallAt(c, 0x0011E780, 0x0063D6C3);  // 0063D6BE call 0x0011E780
    c.esp = c.esp + 0x8u;  // 0063D6C3 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0063D6C6 lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.edi);  // 0063D6CA mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0063D6D3);  // 0063D6CE call 0x0011D640
    Push(c, 0x811D8Cu);  // 0063D6D3 push 0x811D8C
    c.ecx = c.esp + 0x14u;  // 0063D6D8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0063D6E1);  // 0063D6DC call 0x0011EB50
    Push(c, 0x83AA58u);  // 0063D6E1 push 0x83AA58
    Push(c, c.ecx);  // 0063D6E6 push ecx
    W32(c.esp + 0x24u, c.esp);  // 0063D6E7 mov [esp+0x24], esp
    c.ebx = c.esp;  // 0063D6EB mov ebx, esp
    Push(c, 0x0u);  // 0063D6ED push 0x00
    Push(c, 0x0u);  // 0063D6EF push 0x00
    Push(c, 0x0u);  // 0063D6F1 push 0x00
    c.eax = c.esp + 0x24u;  // 0063D6F3 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0063D6F7 push 0xD786B4C
    Push(c, c.eax);  // 0063D6FC push eax
    W32(c.esp + 0x44u, 0x7u);  // 0063D6FD mov dword ptr [esp+0x44], 0x07
    CallAt(c, R32(0x9221C4u), 0x0063D70B);  // 0063D705 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0063D70B add esp, 0x14
    W32(c.ebx, c.eax);  // 0063D70E mov [ebx], eax
    CallAt(c, 0x0011E750, 0x0063D715);  // 0063D710 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0063D715 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0063D718 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 0063D71C mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0063D725);  // 0063D720 call 0x0011D640
    Push(c, c.esi);  // 0063D725 push esi
    CallAt(c, R32(0x922540u), 0x0063D72C);  // 0063D726 call [0x00922540]
    c.ecx = R32(c.esp + 0x24u);  // 0063D72C mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 0063D730 add esp, 0x04
    c.edi = Pop(c);  // 0063D733 pop edi
    c.esi = Pop(c);  // 0063D734 pop esi
    W32(c.fs_base, c.ecx);  // 0063D735 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0063D73C pop ebx
    c.esp = c.esp + 0x20u;  // 0063D73D add esp, 0x20
    return Ret(c);  // 0063D740 ret
}

// BroLvl_piano_lupo_Ev8Bunkers_WaitLoop_6512B0 (006512B0): a piece of BroLvl_piano_lupo_Ev8Bunkers (+0x2560); the texts jeep crash; calls Scr_EndOnString, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_13, Scr_Wait, Scr_AddThreadImport, Scr_WaitTill; the script interface's 0x9221A0, 0x92219C, 0x92222C, 0x9228A4, 0x9225E4; a loop; no return of its own (runs on or jumps on)
void BroLvl_piano_lupo_Ev8Bunkers_WaitLoop_6512B0(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    c.eax = R32(0x921F04u);  // 006512B0 mov eax, [0x00921F04]
    c.esp = c.esp - 0x2Cu;  // 006512B5 sub esp, 0x2C
    ua = c.eax;
    Push(c, c.ebx);  // 006512BA push ebx
    Push(c, c.ebp);  // 006512BB push ebp
    Push(c, c.esi);  // 006512BC push esi
    Push(c, c.edi);  // 006512BD push edi
    if (ua != 0) {  // 006512BE jz 0x006512C5
        c.ecx = c.eax + 0x4u;  // 006512C0 lea ecx, [eax+0x04]
        goto loc_006512C7;  // 006512C3 jmp 0x006512C7
    }
    c.ecx = 0u;  // 006512C5 xor ecx, ecx
loc_006512C7:
    Push(c, 0x812CA0u);  // 006512C7 push 0x812CA0
    Push(c, c.ecx);  // 006512CC push ecx
    c.ecx = R32(c.ecx);  // 006512CD mov ecx, [ecx]
    c.eax = c.esp;  // 006512CF mov eax, esp
    W32(c.eax, c.ecx);  // 006512D1 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x006512D8);  // 006512D3 call 0x0011D930
    c.esi = R32(c.esp + 0x48u);  // 006512D8 mov esi, [esp+0x48]
    Push(c, c.esi);  // 006512DC push esi
    CallAt(c, 0x0011DB20, 0x006512E2);  // 006512DD call 0x0011DB20
    c.edi = c.eax;  // 006512E2 mov edi, eax
    c.esp = c.esp + 0xCu;  // 006512E4 add esp, 0x0C
    if (c.edi == 0) {  // 006512E9 jnz 0x006512F0
        c.edi = 0x922E94u;  // 006512EB mov edi, 0x922E94
    }
    Push(c, 0x4FCF92F3u);  // 006512F0 push 0x4FCF92F3
    c.ecx = c.edi;  // 006512F5 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x006512FC);  // 006512F7 call 0x0011DB70
    if (c.eax == 0) {  // 006512FE jnz 0x0065130D
        Push(c, c.eax);  // 00651300 push eax
        Push(c, 0x4FCF92F3u);  // 00651301 push 0x4FCF92F3
        c.ecx = c.edi;  // 00651306 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0065130D);  // 00651308 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0065130D mov eax, [eax]
    Push(c, c.eax);  // 0065130F push eax
    CallAt(c, R32(0x9221A0u), 0x00651316);  // 00651310 call [0x009221A0]
    Push(c, c.esi);  // 00651316 push esi
    CallAt(c, 0x0011DB20, 0x0065131C);  // 00651317 call 0x0011DB20
    c.edi = c.eax;  // 0065131C mov edi, eax
    c.esp = c.esp + 0x8u;  // 0065131E add esp, 0x08
    if (c.edi == 0) {  // 00651323 jnz 0x0065132A
        c.edi = 0x922E94u;  // 00651325 mov edi, 0x922E94
    }
    Push(c, 0xB8B83CDCu);  // 0065132A push 0xB8B83CDC
    c.ecx = c.edi;  // 0065132F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00651336);  // 00651331 call 0x0011DB70
    if (c.eax == 0) {  // 00651338 jnz 0x00651347
        Push(c, c.eax);  // 0065133A push eax
        Push(c, 0xB8B83CDCu);  // 0065133B push 0xB8B83CDC
        c.ecx = c.edi;  // 00651340 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00651347);  // 00651342 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00651347 mov eax, [eax]
    Push(c, c.eax);  // 00651349 push eax
    CallAt(c, R32(0x9221A0u), 0x00651350);  // 0065134A call [0x009221A0]
    Push(c, c.esi);  // 00651350 push esi
    CallAt(c, 0x0011DB20, 0x00651356);  // 00651351 call 0x0011DB20
    c.edi = c.eax;  // 00651356 mov edi, eax
    c.esp = c.esp + 0x8u;  // 00651358 add esp, 0x08
    if (c.edi == 0) {  // 0065135D jnz 0x00651364
        c.edi = 0x922E94u;  // 0065135F mov edi, 0x922E94
    }
    Push(c, 0x4FCF92F3u);  // 00651364 push 0x4FCF92F3
    c.ecx = c.edi;  // 00651369 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00651370);  // 0065136B call 0x0011DB70
    c.ebx = c.eax;  // 00651370 mov ebx, eax
    if (c.ebx == 0) {  // 00651374 jnz 0x00651385
        Push(c, c.eax);  // 00651376 push eax
        Push(c, 0x4FCF92F3u);  // 00651377 push 0x4FCF92F3
        c.ecx = c.edi;  // 0065137C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00651383);  // 0065137E call 0x0011EA10
        c.ebx = c.eax;  // 00651383 mov ebx, eax
    }
    CallAt(c, R32(0x92219Cu), 0x0065138B);  // 00651385 call [0x0092219C]
    Push(c, c.esi);  // 0065138B push esi
    W32(c.ebx, c.eax);  // 0065138C mov [ebx], eax
    CallAt(c, 0x0011DB20, 0x00651393);  // 0065138E call 0x0011DB20
    c.edi = c.eax;  // 00651393 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00651395 add esp, 0x04
    if (c.edi == 0) {  // 0065139A jnz 0x006513A1
        c.edi = 0x922E94u;  // 0065139C mov edi, 0x922E94
    }
    Push(c, 0xB8B83CDCu);  // 006513A1 push 0xB8B83CDC
    c.ecx = c.edi;  // 006513A6 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x006513AD);  // 006513A8 call 0x0011DB70
    c.ebx = c.eax;  // 006513AD mov ebx, eax
    if (c.ebx == 0) {  // 006513B1 jnz 0x006513C2
        Push(c, c.eax);  // 006513B3 push eax
        Push(c, 0xB8B83CDCu);  // 006513B4 push 0xB8B83CDC
        c.ecx = c.edi;  // 006513B9 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x006513C0);  // 006513BB call 0x0011EA10
        c.ebx = c.eax;  // 006513C0 mov ebx, eax
    }
    CallAt(c, R32(0x92219Cu), 0x006513C8);  // 006513C2 call [0x0092219C]
    W32(c.ebx, c.eax);  // 006513C8 mov [ebx], eax
    c.ebx = 0x555537BDu;  // 006513CA mov ebx, 0x555537BD
    c.ebp = 0x3498D0u;  // 006513CF mov ebp, 0x3498D0
loc_006513D4:
    Push(c, 0x3u);  // 006513D4 push 0x03
    CallAt(c, R32(0x92222Cu), 0x006513DC);  // 006513D6 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 006513DC add esp, 0x04
    ua = c.eax;
    Push(c, c.esi);  // 006513E1 push esi
    if (ua == 0) {  // 006513E2 jnz 0x0065146A
        CallAt(c, R32(0x9228A4u), 0x006513EE);  // 006513E8 call [0x009228A4]
        x87_push(c, double(F(0x83EB98u)));  // 006513EE fld [0x0083EB98]
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 006513F4 fxch st1
        c.esp = c.esp + 0x4u;  // 006513F6 add esp, 0x04
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006513F9 fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006513FB fstp st0
        if (!(da > db)) goto loc_0065155B;  // 006513FD jbe 0x0065155B
        c.ecx = R32(0x921F04u);  // 00651403 mov ecx, [0x00921F04]
        c.edx = c.esp + 0x14u;  // 00651409 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0065140D push edx
        c.ecx = c.ecx + 0x19Cu;  // 0065140E add ecx, 0x19C
        W32(c.esp + 0x1Cu, c.ebx);  // 00651414 mov [esp+0x1C], ebx
        W32(c.esp + 0x18u, c.ebp);  // 00651418 mov [esp+0x18], ebp
        CallAt(c, 0x004641E0, 0x00651421);  // 0065141C call 0x004641E0
        c.edi = c.eax;  // 00651421 mov edi, eax
        c.eax = c.esp + 0x18u;  // 00651423 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00651427 push eax
        c.ecx = c.esp + 0x44u;  // 00651428 lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 0065142C push ecx
        c.ecx = c.edi;  // 0065142D mov ecx, edi
        CallAt(c, 0x0045E6D0, 0x00651434);  // 0065142F call 0x0045E6D0
        c.ecx = R32(c.edi + 0x8u);  // 00651434 mov ecx, [edi+0x08]
        c.eax = R32(c.esp + 0x40u);  // 00651437 mov eax, [esp+0x40]
        if (c.eax == c.ecx) {  // 0065143D jnz 0x00651462
            c.edx = c.esp + 0x1Cu;  // 0065143F lea edx, [esp+0x1C]
            Push(c, c.edx);  // 00651443 push edx
            c.eax = c.esp + 0x30u;  // 00651444 lea eax, [esp+0x30]
            Push(c, c.eax);  // 00651448 push eax
            c.ecx = c.edi;  // 00651449 mov ecx, edi
            W32(c.esp + 0x24u, c.ebx);  // 0065144B mov [esp+0x24], ebx
            W32(c.esp + 0x28u, 0x0u);  // 0065144F mov dword ptr [esp+0x28], 0x00
            CallAt(c, 0x004608A0, 0x0065145C);  // 00651457 call 0x004608A0
            c.eax = R32(c.eax);  // 0065145C mov eax, [eax]
            W32(c.esp + 0x40u, c.eax);  // 0065145E mov [esp+0x40], eax
        }
        c.eax = R32(c.eax + 0xCu);  // 00651462 mov eax, [eax+0x0C]
        goto loc_00651531;  // 00651465 jmp 0x00651531
    }
    if (c.eax == 0x1u) {  // 0065146D jnz 0x006514EE
        CallAt(c, R32(0x9228A4u), 0x00651475);  // 0065146F call [0x009228A4]
        x87_push(c, double(F(0x83EB98u)));  // 00651475 fld [0x0083EB98]
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0065147B fxch st1
        c.esp = c.esp + 0x4u;  // 0065147D add esp, 0x04
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00651480 fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00651482 fstp st0
        if (!(da > db)) goto loc_0065155B;  // 00651484 jbe 0x0065155B
        c.ecx = R32(0x921F04u);  // 0065148A mov ecx, [0x00921F04]
        c.edx = c.esp + 0x18u;  // 00651490 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00651494 push edx
        c.ecx = c.ecx + 0x19Cu;  // 00651495 add ecx, 0x19C
        W32(c.esp + 0x18u, c.ebx);  // 0065149B mov [esp+0x18], ebx
        W32(c.esp + 0x1Cu, c.ebp);  // 0065149F mov [esp+0x1C], ebp
        CallAt(c, 0x004641E0, 0x006514A8);  // 006514A3 call 0x004641E0
        c.edi = c.eax;  // 006514A8 mov edi, eax
        c.eax = c.esp + 0x14u;  // 006514AA lea eax, [esp+0x14]
        Push(c, c.eax);  // 006514AE push eax
        c.ecx = c.esp + 0x14u;  // 006514AF lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 006514B3 push ecx
        c.ecx = c.edi;  // 006514B4 mov ecx, edi
        CallAt(c, 0x0045E6D0, 0x006514BB);  // 006514B6 call 0x0045E6D0
        c.ecx = R32(c.edi + 0x8u);  // 006514BB mov ecx, [edi+0x08]
        c.eax = R32(c.esp + 0x10u);  // 006514BE mov eax, [esp+0x10]
        if (c.eax == c.ecx) {  // 006514C4 jnz 0x006514E9
            c.edx = c.esp + 0x24u;  // 006514C6 lea edx, [esp+0x24]
            Push(c, c.edx);  // 006514CA push edx
            c.eax = c.esp + 0x38u;  // 006514CB lea eax, [esp+0x38]
            Push(c, c.eax);  // 006514CF push eax
            c.ecx = c.edi;  // 006514D0 mov ecx, edi
            W32(c.esp + 0x2Cu, c.ebx);  // 006514D2 mov [esp+0x2C], ebx
            W32(c.esp + 0x30u, 0x0u);  // 006514D6 mov dword ptr [esp+0x30], 0x00
            CallAt(c, 0x004608A0, 0x006514E3);  // 006514DE call 0x004608A0
            c.eax = R32(c.eax);  // 006514E3 mov eax, [eax]
            W32(c.esp + 0x10u, c.eax);  // 006514E5 mov [esp+0x10], eax
        }
        c.eax = R32(c.eax + 0xCu);  // 006514E9 mov eax, [eax+0x0C]
        goto loc_00651531;  // 006514EC jmp 0x00651531
    }
    CallAt(c, R32(0x9228A4u), 0x006514F4);  // 006514EE call [0x009228A4]
    x87_push(c, double(F(0x83EB98u)));  // 006514F4 fld [0x0083EB98]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 006514FA fxch st1
    c.esp = c.esp + 0x4u;  // 006514FC add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006514FF fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00651501 fstp st0
    if (!(da > db)) goto loc_0065155B;  // 00651503 jbe 0x0065155B
    c.ecx = R32(0x921F04u);  // 00651505 mov ecx, [0x00921F04]
    c.edx = c.esp + 0x18u;  // 0065150B lea edx, [esp+0x18]
    c.eax = c.esp + 0x14u;  // 0065150F lea eax, [esp+0x14]
    Push(c, c.edx);  // 00651513 push edx
    Push(c, c.eax);  // 00651514 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00651515 add ecx, 0x19C
    W32(c.esp + 0x20u, c.ebx);  // 0065151B mov [esp+0x20], ebx
    W32(c.esp + 0x1Cu, c.ebp);  // 0065151F mov [esp+0x1C], ebp
    CallAt(c, 0x004641E0, 0x00651528);  // 00651523 call 0x004641E0
    c.ecx = c.eax;  // 00651528 mov ecx, eax
    CallAt(c, 0x00461030, 0x0065152F);  // 0065152A call 0x00461030
    c.eax = R32(c.eax);  // 0065152F mov eax, [eax]
loc_00651531:
    c.ecx = R32(0x8C9DACu);  // 00651531 mov ecx, [0x008C9DAC]
    Push(c, 0x1u);  // 00651537 push 0x01
    Push(c, 0x3F800000u);  // 00651539 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 0065153E push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 00651543 push 0x3F800000
    Push(c, c.ecx);  // 00651548 push ecx
    Push(c, c.eax);  // 00651549 push eax
    Push(c, 0xA5C3D894u);  // 0065154A push 0xA5C3D894
    Push(c, c.esi);  // 0065154F push esi
    CallAt(c, R32(0x9225E4u), 0x00651556);  // 00651550 call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 00651556 add esp, 0x20
    goto loc_0065157E;  // 00651559 jmp 0x0065157E
loc_0065155B:
    Push(c, 0x3E4CCCCDu);  // 0065155B push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00651565);  // 00651560 call 0x0011E4F0
    c.eax = c.esp;  // 00651565 mov eax, esp
    Push(c, 0x6512B0u);  // 00651567 push 0x6512B0
    Push(c, 0x0u);  // 0065156C push 0x00
    Push(c, 0x0u);  // 0065156E push 0x00
    Push(c, 0x0u);  // 00651570 push 0x00
    Push(c, 0x0u);  // 00651572 push 0x00
    W32(c.eax, c.esi);  // 00651574 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0065157B);  // 00651576 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0065157B add esp, 0x18
loc_0065157E:
    c.eax = 0xA5C3D894u;  // 0065157E mov eax, 0xA5C3D894
    Push(c, c.eax);  // 00651583 push eax
    Push(c, c.ecx);  // 00651584 push ecx
    c.eax = c.esp;  // 00651585 mov eax, esp
    W32(c.eax, c.esi);  // 00651587 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0065158E);  // 00651589 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0065158E add esp, 0x08
    goto loc_006513D4;  // 00651591 jmp 0x006513D4
}

// BroLvl_piano_lupo_WaitTill_6536B0 (006536B0): a piece of FUN_006532e0 (+0x3D0); the texts intro_truck1, ev1_truck1, gmc_truck, script_model, c_1stInfsic_01, driver, tag_driver; calls ScriptString_FromText, ScriptString_Copy, BroLvl_piano_lupo_VehicleEventThread, ScriptString_Release, ScrHandle_GetString2C40, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, Scr_WaitTill; the script interface's 0x922B20, 0x9222F0, 0x922BA0, 0x922BA4, 0x922674, 0x922C44, 0x9225F0, 0x9224F4, 0x922928, 0x92216C, 0x922540; an SEH frame
void BroLvl_piano_lupo_WaitTill_6536B0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006536B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006536B6 push 0xFFFFFFFF
    Push(c, 0x357E94u);  // 006536B8 push 0x357E94
    Push(c, c.eax);  // 006536BD push eax
    c.eax = R32(0x921F04u);  // 006536BE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 006536C3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 006536CA sub esp, 0x28
    ua = c.eax;
    Push(c, c.ebx);  // 006536CF push ebx
    Push(c, c.esi);  // 006536D0 push esi
    Push(c, c.edi);  // 006536D1 push edi
    if (ua != 0) {  // 006536D2 jz 0x006536D9
        c.esi = c.eax + 0x4u;  // 006536D4 lea esi, [eax+0x04]
        goto loc_006536DB;  // 006536D7 jmp 0x006536DB
    }
    c.esi = 0u;  // 006536D9 xor esi, esi
loc_006536DB:
    Push(c, c.ecx);  // 006536DB push ecx
    W32(c.esp + 0x14u, c.esp);  // 006536DC mov [esp+0x14], esp
    c.eax = c.esp;  // 006536E0 mov eax, esp
    Push(c, c.ecx);  // 006536E2 push ecx
    c.ecx = c.esp;  // 006536E3 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006536E5 mov [esp+0x18], esp
    Push(c, 0x810790u);  // 006536E9 push 0x810790
    W32(c.eax, 0x1u);  // 006536EE mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x006536F9);  // 006536F4 call 0x0011EB50
    c.eax = R32(0x922EA4u);  // 006536F9 mov eax, [0x00922EA4]
    c.ecx = R32(0x922EBCu);  // 006536FE mov ecx, [0x00922EBC]
    Push(c, c.eax);  // 00653704 push eax
    Push(c, c.ecx);  // 00653705 push ecx
    Push(c, c.ecx);  // 00653706 push ecx
    c.ecx = c.esp;  // 00653707 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00653709 mov [esp+0x20], esp
    Push(c, 0x922E90u);  // 0065370D push 0x922E90
    W32(c.esp + 0x54u, 0x0u);  // 00653712 mov dword ptr [esp+0x54], 0x00
    CallAt(c, 0x0011D5E0, 0x0065371F);  // 0065371A call 0x0011D5E0
    c.edx = R32(0x922EA4u);  // 0065371F mov edx, [0x00922EA4]
    c.eax = 0x493E0u;  // 00653725 mov eax, 0x493E0
    Push(c, c.eax);  // 0065372A push eax
    Push(c, c.edx);  // 0065372B push edx
    Push(c, c.ecx);  // 0065372C push ecx
    c.ecx = c.esp;  // 0065372D mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0065372F mov [esp+0x34], esp
    Push(c, 0x812CACu);  // 00653733 push 0x812CAC
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 00653738 mov byte ptr [esp+0x60], 0x01
    CallAt(c, 0x0011EB50, 0x00653742);  // 0065373D call 0x0011EB50
    Push(c, c.ecx);  // 00653742 push ecx
    c.ecx = c.esp;  // 00653743 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00653745 mov [esp+0x3C], esp
    Push(c, 0x811A98u);  // 00653749 push 0x811A98
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 0065374E mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0011EB50, 0x00653758);  // 00653753 call 0x0011EB50
    Push(c, c.ecx);  // 00653758 push ecx
    c.ecx = R32(c.esi);  // 00653759 mov ecx, [esi]
    c.eax = c.esp;  // 0065375B mov eax, esp
    c.edx = c.esp + 0x38u;  // 0065375D lea edx, [esp+0x38]
    W32(c.esp + 0x40u, c.esp);  // 00653761 mov [esp+0x40], esp
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00653765 or ebx, 0xFFFFFFFF
    Push(c, c.edx);  // 00653768 push edx
    W32(c.eax, c.ecx);  // 00653769 mov [eax], ecx
    W32(c.esp + 0x68u, c.ebx);  // 0065376B mov [esp+0x68], ebx
    CallAt(c, 0x006397F0, 0x00653774);  // 0065376F call 0x006397F0
    c.esp = c.esp + 0x2Cu;  // 00653774 add esp, 0x2C
    Push(c, 0x83AB98u);  // 00653777 push 0x83AB98
    c.ecx = c.esp + 0x10u;  // 0065377C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00653785);  // 00653780 call 0x0011EB50
    c.edi = R32(c.esp + 0x10u);  // 00653785 mov edi, [esp+0x10]
    c.eax = c.esp + 0x28u;  // 00653789 lea eax, [esp+0x28]
    Push(c, c.edi);  // 0065378D push edi
    Push(c, c.eax);  // 0065378E push eax
    W32(c.esp + 0x44u, 0x3u);  // 0065378F mov dword ptr [esp+0x44], 0x03
    CallAt(c, R32(0x922B20u), 0x0065379D);  // 00653797 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0065379D mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0065379F mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 006537A3 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 006537A6 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 006537AA mov eax, [eax+0x08]
    Push(c, 0x0u);  // 006537AD push 0x00
    c.ecx = c.esp + 0x28u;  // 006537AF lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006537B3 push ecx
    c.edx = c.esp + 0x1Cu;  // 006537B4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006537B8 push edx
    W32(c.esp + 0x38u, c.eax);  // 006537B9 mov [esp+0x38], eax
    CallAt(c, R32(0x9222F0u), 0x006537C3);  // 006537BD call [0x009222F0]
    c.esi = c.eax;  // 006537C3 mov esi, eax
    c.esp = c.esp + 0x14u;  // 006537C5 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006537C8 lea ecx, [esp+0x0C]
    W32(c.esp + 0x10u, c.esi);  // 006537CC mov [esp+0x10], esi
    W32(c.esp + 0x3Cu, c.ebx);  // 006537D0 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x006537D9);  // 006537D4 call 0x0011D640
    c.eax = c.esp + 0x28u;  // 006537D9 lea eax, [esp+0x28]
    Push(c, c.edi);  // 006537DD push edi
    Push(c, c.eax);  // 006537DE push eax
    CallAt(c, R32(0x922BA0u), 0x006537E5);  // 006537DF call [0x00922BA0]
    c.edx = R32(c.eax);  // 006537E5 mov edx, [eax]
    Push(c, c.ecx);  // 006537E7 push ecx
    c.ecx = c.esp;  // 006537E8 mov ecx, esp
    W32(c.ecx, c.edx);  // 006537EA mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 006537EC mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006537EF mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 006537F2 mov [ecx+0x04], edx
    Push(c, c.esi);  // 006537F5 push esi
    W32(c.ecx + 0x8u, c.eax);  // 006537F6 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x006537FF);  // 006537F9 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 006537FF add esp, 0x10
    Push(c, 0x80CFF4u);  // 00653802 push 0x80CFF4
    c.ecx = c.esp + 0x10u;  // 00653807 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00653810);  // 0065380B call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 00653810 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00653814 push ecx
    Push(c, c.esi);  // 00653815 push esi
    W32(c.esp + 0x44u, 0x4u);  // 00653816 mov dword ptr [esp+0x44], 0x04
    CallAt(c, R32(0x922674u), 0x00653824);  // 0065381E call [0x00922674]
    c.esp = c.esp + 0x8u;  // 00653824 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00653827 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.ebx);  // 0065382B mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x00653834);  // 0065382F call 0x0011D640
    Push(c, 0x7FC068u);  // 00653834 push 0x7FC068
    c.ecx = c.esp + 0x10u;  // 00653839 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00653842);  // 0065383D call 0x0011EB50
    Push(c, c.ecx);  // 00653842 push ecx
    c.edx = c.esp + 0x10u;  // 00653843 lea edx, [esp+0x10]
    c.ecx = c.esp;  // 00653847 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00653849 mov [esp+0x1C], esp
    Push(c, c.edx);  // 0065384D push edx
    W32(c.esp + 0x44u, 0x5u);  // 0065384E mov dword ptr [esp+0x44], 0x05
    CallAt(c, 0x0011D5E0, 0x0065385B);  // 00653856 call 0x0011D5E0
    Push(c, c.esi);  // 0065385B push esi
    CallAt(c, R32(0x922C44u), 0x00653862);  // 0065385C call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00653862 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00653865 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.ebx);  // 00653869 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x00653872);  // 0065386D call 0x0011D640
    c.eax = c.esp + 0xCu;  // 00653872 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00653876 push eax
    c.ecx = c.esp + 0x14u;  // 00653877 lea ecx, [esp+0x14]
    CallAt(c, 0x0011A170, 0x00653880);  // 0065387B call 0x0011A170
    Push(c, c.eax);  // 00653880 push eax
    c.ecx = c.esp + 0x1Cu;  // 00653881 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00653885 push ecx
    W32(c.esp + 0x44u, 0x6u);  // 00653886 mov dword ptr [esp+0x44], 0x06
    CallAt(c, 0x0011D8B0, 0x00653893);  // 0065388E call 0x0011D8B0
    c.ecx = R32(0x921F04u);  // 00653893 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00653899 add esp, 0x08
    Push(c, c.eax);  // 0065389C push eax
    c.ecx = c.ecx + 0x238u;  // 0065389D add ecx, 0x238
    CallAt(c, 0x00461120, 0x006538A8);  // 006538A3 call 0x00461120
    Push(c, c.eax);  // 006538A8 push eax
    Push(c, c.esi);  // 006538A9 push esi
    CallAt(c, R32(0x9225F0u), 0x006538B0);  // 006538AA call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006538B0 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 006538B3 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.ebx);  // 006538B7 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x006538C0);  // 006538BB call 0x0011D640
    Push(c, 0x7F5C28u);  // 006538C0 push 0x7F5C28
    c.ecx = c.esp + 0x10u;  // 006538C5 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006538CE);  // 006538C9 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006538CE xorps xmm0, xmm0
    Push(c, 0x0u);  // 006538D1 push 0x00
    c.edx = c.esp + 0x20u;  // 006538D3 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006538D7 push edx
    c.eax = c.esp + 0x30u;  // 006538D8 lea eax, [esp+0x30]
    W32(c.esp + 0x44u, 0x7u);  // 006538DC mov dword ptr [esp+0x44], 0x07
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006538E4 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006538EA movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006538F0 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006538F6 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006538FC movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00653902 movss [esp+0x38], xmm0
    Push(c, c.eax);  // 00653908 push eax
    c.ecx = c.esp + 0x18u;  // 00653909 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0065390D push ecx
    Push(c, c.edi);  // 0065390E push edi
    Push(c, c.esi);  // 0065390F push esi
    CallAt(c, R32(0x9224F4u), 0x00653916);  // 00653910 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 00653916 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 00653919 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.ebx);  // 0065391D mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x00653926);  // 00653921 call 0x0011D640
    Push(c, 0x10u);  // 00653926 push 0x10
    CallAt(c, R32(0x922928u), 0x0065392E);  // 00653928 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065392E add esp, 0x04
    if (c.eax != 0) {  // 00653933 jz 0x0065394A
        W32(c.eax, 0x7F4A28u);  // 00653935 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x64C310u);  // 0065393B mov dword ptr [eax+0x04], 0x64C310
        W32(c.eax + 0x8u, c.esi);  // 00653942 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00653945 mov [eax+0x0C], edi
        goto loc_0065394C;  // 00653948 jmp 0x0065394C
    }
    c.eax = 0u;  // 0065394A xor eax, eax
loc_0065394C:
    Push(c, 0x0u);  // 0065394C push 0x00
    Push(c, c.eax);  // 0065394E push eax
    Push(c, c.esi);  // 0065394F push esi
    Push(c, 0x0u);  // 00653950 push 0x00
    Push(c, 0x0u);  // 00653952 push 0x00
    Push(c, 0x0u);  // 00653954 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065395C);  // 00653956 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0065395C add esp, 0x18
    c.eax = 0xB5AF25D3u;  // 0065395F mov eax, 0xB5AF25D3
    Push(c, c.eax);  // 00653964 push eax
    Push(c, c.ecx);  // 00653965 push ecx
    c.eax = c.esp;  // 00653966 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00653968 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 0065396C mov [eax], edi
    CallAt(c, 0x0011E570, 0x00653973);  // 0065396E call 0x0011E570
    Push(c, c.esi);  // 00653973 push esi
    CallAt(c, R32(0x922540u), 0x0065397A);  // 00653974 call [0x00922540]
    Push(c, c.edi);  // 0065397A push edi
    CallAt(c, R32(0x922540u), 0x00653981);  // 0065397B call [0x00922540]
    c.ecx = R32(c.esp + 0x44u);  // 00653981 mov ecx, [esp+0x44]
    c.esp = c.esp + 0x10u;  // 00653985 add esp, 0x10
    c.edi = Pop(c);  // 00653988 pop edi
    c.esi = Pop(c);  // 00653989 pop esi
    W32(c.fs_base, c.ecx);  // 0065398A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00653991 pop ebx
    c.esp = c.esp + 0x34u;  // 00653992 add esp, 0x34
    return Ret(c);  // 00653995 ret
}

// BroLvl_piano_lupo_Event8BunkerMgPods_WaitFrames_6564D0 (006564D0): the texts BG_PIANO_EXT_3, 10000, r_zfar and those after them; an SEH frame
void BroLvl_piano_lupo_Event8BunkerMgPods_WaitFrames_6564D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006564D0 push 0xFFFFFFFF
    Push(c, 0x3581C6u);  // 006564D2 push 0x3581C6
    c.eax = R32(c.fs_base);  // 006564D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006564DD push eax
    W32(c.fs_base, c.esp);  // 006564DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x54u;  // 006564E5 sub esp, 0x54
    c.eax = R32(0x921F04u);  // 006564E8 mov eax, [0x00921F04]
    Push(c, c.ebx);  // 006564ED push ebx
    Push(c, c.ebp);  // 006564EE push ebp
    Push(c, c.esi);  // 006564EF push esi
    Push(c, c.edi);  // 006564F0 push edi
    Push(c, 0x80F378u);  // 006564F1 push 0x80F378
    c.ecx = c.esp + 0x14u;  // 006564F6 lea ecx, [esp+0x14]
    W8(c.eax + 0x260u, uint8_t(0x1u));  // 006564FA mov byte ptr [eax+0x260], 0x01
    CallAt(c, 0x0011EB50, 0x00656506);  // 00656501 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 00656506 lea ecx, [esp+0x10]
    c.ebx = 0u;  // 0065650A xor ebx, ebx
    Push(c, c.ecx);  // 0065650C push ecx
    W32(c.esp + 0x70u, c.ebx);  // 0065650D mov [esp+0x70], ebx
    CallAt(c, 0x00182650, 0x00656516);  // 00656511 call 0x00182650
    c.edi = c.edi | 0xFFFFFFFFu;  // 00656516 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 00656519 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 0065651C lea ecx, [esp+0x10]
    W32(c.esp + 0x6Cu, c.edi);  // 00656520 mov [esp+0x6C], edi
    CallAt(c, 0x0011D640, 0x00656529);  // 00656524 call 0x0011D640
    c.edx = R32(0x921F04u);  // 00656529 mov edx, [0x00921F04]
    W8(c.edx + 0x8F0u, uint8_t((c.ebx & 0xFF)));  // 0065652F mov byte ptr [edx+0x8F0], bl
    c.eax = R32(0x921F04u);  // 00656535 mov eax, [0x00921F04]
    W32(c.eax + 0x864u, 0x8u);  // 0065653A mov dword ptr [eax+0x864], 0x08
    c.ecx = R32(0x921F04u);  // 00656544 mov ecx, [0x00921F04]
    W32(c.ecx + 0x938u, c.ebx);  // 0065654A mov [ecx+0x938], ebx
    c.edx = R32(0x921F04u);  // 00656550 mov edx, [0x00921F04]
    W32(c.edx + 0x85Cu, c.ebx);  // 00656556 mov [edx+0x85C], ebx
    c.eax = R32(0x921F04u);  // 0065655C mov eax, [0x00921F04]
    Push(c, 0x839704u);  // 00656561 push 0x839704
    Push(c, 0x83C34Cu);  // 00656566 push 0x83C34C
    W32(c.eax + 0x91Cu, c.ebx);  // 0065656B mov [eax+0x91C], ebx
    CallAt(c, R32(0x9222E4u), 0x00656577);  // 00656571 call [0x009222E4]
    c.eax = R32(0x921F04u);  // 00656577 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0065657C add esp, 0x08
    if (c.eax != c.ebx) {  // 00656581 jz 0x00656588
        c.eax = c.eax + 0x4u;  // 00656583 add eax, 0x04
        goto loc_0065658A;  // 00656586 jmp 0x0065658A
    }
    c.eax = 0u;  // 00656588 xor eax, eax
loc_0065658A:
    LoadSS(c, 0, R32(0x83EB20u));  // 0065658A movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 00656592 mov esi, [eax]
    Push(c, 0x14u);  // 00656594 push 0x14
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00656596 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922928u), 0x006565A2);  // 0065659C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006565A2 add esp, 0x04
    if (c.eax != c.ebx) {  // 006565A7 jz 0x006565C6
        c.ecx = R32(c.esp + 0x14u);  // 006565A9 mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4BE4u);  // 006565AD mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 006565B3 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 006565BA mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 006565BD mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 006565C0 mov byte ptr [eax+0x10], 0x00
        goto loc_006565C8;  // 006565C4 jmp 0x006565C8
    }
    c.eax = 0u;  // 006565C6 xor eax, eax
loc_006565C8:
    Push(c, c.ebx);  // 006565C8 push ebx
    Push(c, c.eax);  // 006565C9 push eax
    Push(c, c.esi);  // 006565CA push esi
    Push(c, c.ebx);  // 006565CB push ebx
    Push(c, c.ebx);  // 006565CC push ebx
    Push(c, c.ebx);  // 006565CD push ebx
    CallAt(c, R32(0x92216Cu), 0x006565D4);  // 006565CE call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006565D4 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006565D9 add esp, 0x18
    if (c.eax != c.ebx) {  // 006565DE jz 0x006565E5
        c.eax = c.eax + 0x4u;  // 006565E0 add eax, 0x04
        goto loc_006565E7;  // 006565E3 jmp 0x006565E7
    }
    c.eax = 0u;  // 006565E5 xor eax, eax
loc_006565E7:
    c.eax = R32(c.eax);  // 006565E7 mov eax, [eax]
    Push(c, 0x1955BF52u);  // 006565E9 push 0x1955BF52
    Push(c, c.eax);  // 006565EE push eax
    CallAt(c, R32(0x9221A4u), 0x006565F5);  // 006565EF call [0x009221A4]
    Push(c, c.ebx);  // 006565F5 push ebx
    CallAt(c, 0x0011E540, 0x006565FB);  // 006565F6 call 0x0011E540
    c.eax = R32(0x921F04u);  // 006565FB mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00656600 add esp, 0x0C
    if (c.eax != c.ebx) {  // 00656605 jz 0x0065660C
        c.eax = c.eax + 0x4u;  // 00656607 add eax, 0x04
        goto loc_0065660E;  // 0065660A jmp 0x0065660E
    }
    c.eax = 0u;  // 0065660C xor eax, eax
loc_0065660E:
    c.eax = R32(c.eax);  // 0065660E mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00656610 push 0xD52CC6B7
    Push(c, c.eax);  // 00656615 push eax
    CallAt(c, R32(0x9221A4u), 0x0065661C);  // 00656616 call [0x009221A4]
    Push(c, c.ebx);  // 0065661C push ebx
    CallAt(c, 0x0011E540, 0x00656622);  // 0065661D call 0x0011E540
    c.eax = R32(0x921F04u);  // 00656622 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00656627 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0065662C jz 0x00656633
        c.eax = c.eax + 0x4u;  // 0065662E add eax, 0x04
        goto loc_00656635;  // 00656631 jmp 0x00656635
    }
    c.eax = 0u;  // 00656633 xor eax, eax
loc_00656635:
    c.eax = R32(c.eax);  // 00656635 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00656637 push 0xD52CC6B7
    Push(c, c.eax);  // 0065663C push eax
    CallAt(c, R32(0x9221A4u), 0x00656643);  // 0065663D call [0x009221A4]
    Push(c, c.ebx);  // 00656643 push ebx
    CallAt(c, 0x0011E540, 0x00656649);  // 00656644 call 0x0011E540
    c.eax = R32(0x921F04u);  // 00656649 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0065664E add esp, 0x0C
    if (c.eax != c.ebx) {  // 00656653 jz 0x0065665A
        c.eax = c.eax + 0x4u;  // 00656655 add eax, 0x04
        goto loc_0065665C;  // 00656658 jmp 0x0065665C
    }
    c.eax = 0u;  // 0065665A xor eax, eax
loc_0065665C:
    c.eax = R32(c.eax);  // 0065665C mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0065665E push 0xD52CC6B7
    Push(c, c.eax);  // 00656663 push eax
    CallAt(c, R32(0x9221A4u), 0x0065666A);  // 00656664 call [0x009221A4]
    Push(c, c.ebx);  // 0065666A push ebx
    CallAt(c, 0x0011E540, 0x00656670);  // 0065666B call 0x0011E540
    c.eax = R32(0x921F04u);  // 00656670 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00656675 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0065667A jz 0x00656681
        c.eax = c.eax + 0x4u;  // 0065667C add eax, 0x04
        goto loc_00656683;  // 0065667F jmp 0x00656683
    }
    c.eax = 0u;  // 00656681 xor eax, eax
loc_00656683:
    c.eax = R32(c.eax);  // 00656683 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00656685 push 0xD52CC6B7
    Push(c, c.eax);  // 0065668A push eax
    CallAt(c, R32(0x9221A4u), 0x00656691);  // 0065668B call [0x009221A4]
    Push(c, c.ebx);  // 00656691 push ebx
    CallAt(c, 0x0011E540, 0x00656697);  // 00656692 call 0x0011E540
    c.eax = R32(0x921F04u);  // 00656697 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0065669C add esp, 0x0C
    if (c.eax != c.ebx) {  // 006566A1 jz 0x006566A8
        c.eax = c.eax + 0x4u;  // 006566A3 add eax, 0x04
        goto loc_006566AA;  // 006566A6 jmp 0x006566AA
    }
    c.eax = 0u;  // 006566A8 xor eax, eax
loc_006566AA:
    c.eax = R32(c.eax);  // 006566AA mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 006566AC push 0x5DC0477D
    Push(c, c.eax);  // 006566B1 push eax
    CallAt(c, R32(0x9221A4u), 0x006566B8);  // 006566B2 call [0x009221A4]
    Push(c, c.ebx);  // 006566B8 push ebx
    CallAt(c, 0x0011E540, 0x006566BE);  // 006566B9 call 0x0011E540
    c.eax = R32(0x921F04u);  // 006566BE mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 006566C3 add esp, 0x0C
    if (c.eax != c.ebx) {  // 006566C8 jz 0x006566CF
        c.eax = c.eax + 0x4u;  // 006566CA add eax, 0x04
        goto loc_006566D1;  // 006566CD jmp 0x006566D1
    }
    c.eax = 0u;  // 006566CF xor eax, eax
loc_006566D1:
    c.eax = R32(c.eax);  // 006566D1 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 006566D3 push 0xD52CC6B7
    Push(c, c.eax);  // 006566D8 push eax
    CallAt(c, R32(0x9221A4u), 0x006566DF);  // 006566D9 call [0x009221A4]
    Push(c, c.ebx);  // 006566DF push ebx
    CallAt(c, 0x0011E540, 0x006566E5);  // 006566E0 call 0x0011E540
    c.eax = R32(0x921F04u);  // 006566E5 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 006566EA add esp, 0x0C
    if (c.eax != c.ebx) {  // 006566EF jz 0x006566F6
        c.eax = c.eax + 0x4u;  // 006566F1 add eax, 0x04
        goto loc_006566F8;  // 006566F4 jmp 0x006566F8
    }
    c.eax = 0u;  // 006566F6 xor eax, eax
loc_006566F8:
    c.eax = R32(c.eax);  // 006566F8 mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 006566FA push 0x5DC0477D
    Push(c, c.eax);  // 006566FF push eax
    CallAt(c, R32(0x9221A4u), 0x00656706);  // 00656700 call [0x009221A4]
    Push(c, c.ebx);  // 00656706 push ebx
    CallAt(c, 0x0011E540, 0x0065670C);  // 00656707 call 0x0011E540
    c.eax = R32(0x921F04u);  // 0065670C mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00656711 add esp, 0x0C
    if (c.eax != c.ebx) {  // 00656716 jz 0x0065671D
        c.eax = c.eax + 0x4u;  // 00656718 add eax, 0x04
        goto loc_0065671F;  // 0065671B jmp 0x0065671F
    }
    c.eax = 0u;  // 0065671D xor eax, eax
loc_0065671F:
    c.eax = R32(c.eax);  // 0065671F mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00656721 push 0xD52CC6B7
    Push(c, c.eax);  // 00656726 push eax
    CallAt(c, R32(0x9221A4u), 0x0065672D);  // 00656727 call [0x009221A4]
    Push(c, c.ebx);  // 0065672D push ebx
    CallAt(c, 0x0011E540, 0x00656733);  // 0065672E call 0x0011E540
    c.eax = R32(0x921F04u);  // 00656733 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00656738 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0065673D jz 0x00656744
        c.eax = c.eax + 0x4u;  // 0065673F add eax, 0x04
        goto loc_00656746;  // 00656742 jmp 0x00656746
    }
    c.eax = 0u;  // 00656744 xor eax, eax
loc_00656746:
    c.eax = R32(c.eax);  // 00656746 mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 00656748 push 0x5DC0477D
    Push(c, c.eax);  // 0065674D push eax
    CallAt(c, R32(0x9221A4u), 0x00656754);  // 0065674E call [0x009221A4]
    Push(c, c.ebx);  // 00656754 push ebx
    CallAt(c, 0x0011E540, 0x0065675A);  // 00656755 call 0x0011E540
    c.eax = R32(0x921F04u);  // 0065675A mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 0065675F add esp, 0x0C
    if (c.eax != c.ebx) {  // 00656764 jz 0x0065676B
        c.eax = c.eax + 0x4u;  // 00656766 add eax, 0x04
        goto loc_0065676D;  // 00656769 jmp 0x0065676D
    }
    c.eax = 0u;  // 0065676B xor eax, eax
loc_0065676D:
    c.eax = R32(c.eax);  // 0065676D mov eax, [eax]
    Push(c, 0xFC720CDEu);  // 0065676F push 0xFC720CDE
    Push(c, c.eax);  // 00656774 push eax
    CallAt(c, R32(0x9221A4u), 0x0065677B);  // 00656775 call [0x009221A4]
    Push(c, c.ebx);  // 0065677B push ebx
    CallAt(c, 0x0011E540, 0x00656781);  // 0065677C call 0x0011E540
    c.eax = R32(0x921F04u);  // 00656781 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00656786 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0065678B jz 0x00656792
        c.eax = c.eax + 0x4u;  // 0065678D add eax, 0x04
        goto loc_00656794;  // 00656790 jmp 0x00656794
    }
    c.eax = 0u;  // 00656792 xor eax, eax
loc_00656794:
    c.eax = R32(c.eax);  // 00656794 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00656796 push 0xD52CC6B7
    Push(c, c.eax);  // 0065679B push eax
    CallAt(c, R32(0x9221A4u), 0x006567A2);  // 0065679C call [0x009221A4]
    Push(c, c.ebx);  // 006567A2 push ebx
    CallAt(c, 0x0011E540, 0x006567A8);  // 006567A3 call 0x0011E540
    c.eax = R32(0x921F04u);  // 006567A8 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 006567AD add esp, 0x0C
    if (c.eax != c.ebx) {  // 006567B2 jz 0x006567B9
        c.eax = c.eax + 0x4u;  // 006567B4 add eax, 0x04
        goto loc_006567BB;  // 006567B7 jmp 0x006567BB
    }
    c.eax = 0u;  // 006567B9 xor eax, eax
loc_006567BB:
    c.eax = R32(c.eax);  // 006567BB mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 006567BD push 0x5DC0477D
    Push(c, c.eax);  // 006567C2 push eax
    CallAt(c, R32(0x9221A4u), 0x006567C9);  // 006567C3 call [0x009221A4]
    Push(c, c.ebx);  // 006567C9 push ebx
    CallAt(c, 0x0011E540, 0x006567CF);  // 006567CA call 0x0011E540
    c.eax = R32(0x921F04u);  // 006567CF mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 006567D4 add esp, 0x0C
    if (c.eax != c.ebx) {  // 006567D9 jz 0x006567E0
        c.eax = c.eax + 0x4u;  // 006567DB add eax, 0x04
        goto loc_006567E2;  // 006567DE jmp 0x006567E2
    }
    c.eax = 0u;  // 006567E0 xor eax, eax
loc_006567E2:
    c.eax = R32(c.eax);  // 006567E2 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 006567E4 push 0xD52CC6B7
    Push(c, c.eax);  // 006567E9 push eax
    CallAt(c, R32(0x9221A4u), 0x006567F0);  // 006567EA call [0x009221A4]
    Push(c, c.ebx);  // 006567F0 push ebx
    CallAt(c, 0x0011E540, 0x006567F6);  // 006567F1 call 0x0011E540
    c.eax = R32(0x921F04u);  // 006567F6 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 006567FB add esp, 0x0C
    if (c.eax != c.ebx) {  // 00656800 jz 0x00656807
        c.eax = c.eax + 0x4u;  // 00656802 add eax, 0x04
        goto loc_00656809;  // 00656805 jmp 0x00656809
    }
    c.eax = 0u;  // 00656807 xor eax, eax
loc_00656809:
    c.eax = R32(c.eax);  // 00656809 mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 0065680B push 0x5DC0477D
    Push(c, c.eax);  // 00656810 push eax
    CallAt(c, R32(0x9221A4u), 0x00656817);  // 00656811 call [0x009221A4]
    Push(c, c.ebx);  // 00656817 push ebx
    CallAt(c, 0x0011E540, 0x0065681D);  // 00656818 call 0x0011E540
    c.eax = R32(0x921F04u);  // 0065681D mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00656822 add esp, 0x0C
    if (c.eax != c.ebx) {  // 00656827 jz 0x0065682E
        c.eax = c.eax + 0x4u;  // 00656829 add eax, 0x04
        goto loc_00656830;  // 0065682C jmp 0x00656830
    }
    c.eax = 0u;  // 0065682E xor eax, eax
loc_00656830:
    c.eax = R32(c.eax);  // 00656830 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00656832 push 0xD52CC6B7
    Push(c, c.eax);  // 00656837 push eax
    CallAt(c, R32(0x9221A4u), 0x0065683E);  // 00656838 call [0x009221A4]
    Push(c, c.ebx);  // 0065683E push ebx
    CallAt(c, 0x0011E540, 0x00656844);  // 0065683F call 0x0011E540
    c.eax = R32(0x921F04u);  // 00656844 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00656849 add esp, 0x0C
    if (c.eax != c.ebx) {  // 0065684E jz 0x00656855
        c.eax = c.eax + 0x4u;  // 00656850 add eax, 0x04
        goto loc_00656857;  // 00656853 jmp 0x00656857
    }
    c.eax = 0u;  // 00656855 xor eax, eax
loc_00656857:
    c.eax = R32(c.eax);  // 00656857 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00656859 push 0xD52CC6B7
    Push(c, c.eax);  // 0065685E push eax
    CallAt(c, R32(0x9221A4u), 0x00656865);  // 0065685F call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00656865 add esp, 0x08
    Push(c, 0x812DF0u);  // 00656868 push 0x812DF0
    c.ecx = c.esp + 0x14u;  // 0065686D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00656876);  // 00656871 call 0x0011EB50
    Push(c, c.ebx);  // 00656876 push ebx
    Push(c, c.ebx);  // 00656877 push ebx
    Push(c, c.ebx);  // 00656878 push ebx
    c.edx = c.esp + 0x1Cu;  // 00656879 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0065687D push 0xD786B4C
    Push(c, c.edx);  // 00656882 push edx
    W32(c.esp + 0x80u, 0x1u);  // 00656883 mov dword ptr [esp+0x80], 0x01
    CallAt(c, R32(0x9221C4u), 0x00656894);  // 0065688E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00656894 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00656897 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0065689B mov esi, eax
    W32(c.esp + 0x6Cu, c.edi);  // 0065689D mov [esp+0x6C], edi
    CallAt(c, 0x0011D640, 0x006568A6);  // 006568A1 call 0x0011D640
    c.eax = R32(0x921F04u);  // 006568A6 mov eax, [0x00921F04]
    if (c.eax != c.ebx) {  // 006568AD jz 0x006568B4
        c.eax = c.eax + 0x4u;  // 006568AF add eax, 0x04
        goto loc_006568B6;  // 006568B2 jmp 0x006568B6
    }
    c.eax = 0u;  // 006568B4 xor eax, eax
loc_006568B6:
    c.eax = R32(c.eax);  // 006568B6 mov eax, [eax]
    Push(c, 0x930FA551u);  // 006568B8 push 0x930FA551
    Push(c, c.eax);  // 006568BD push eax
    CallAt(c, R32(0x9221A4u), 0x006568C4);  // 006568BE call [0x009221A4]
    Push(c, 0x0u);  // 006568C4 push 0x00
    CallAt(c, 0x0011E540, 0x006568CB);  // 006568C6 call 0x0011E540
    Push(c, 0x0u);  // 006568CB push 0x00
    CallAt(c, 0x0011E540, 0x006568D2);  // 006568CD call 0x0011E540
    c.eax = c.esp + 0x44u;  // 006568D2 lea eax, [esp+0x44]
    Push(c, c.esi);  // 006568D6 push esi
    Push(c, c.eax);  // 006568D7 push eax
    CallAt(c, R32(0x922B20u), 0x006568DE);  // 006568D8 call [0x00922B20]
    c.ecx = R32(c.eax + 0x8u);  // 006568DE mov ecx, [eax+0x08]
    c.edx = R32(0x921F04u);  // 006568E1 mov edx, [0x00921F04]
    c.ebp = R32(c.eax);  // 006568E7 mov ebp, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 006568E9 mov ebx, [eax+0x04]
    c.esi = R32(c.edx + 0x7F8u);  // 006568EC mov esi, [edx+0x7F8]
    Push(c, 0x18u);  // 006568F2 push 0x18
    W32(c.esp + 0x64u, c.ecx);  // 006568F4 mov [esp+0x64], ecx
    CallAt(c, R32(0x922928u), 0x006568FE);  // 006568F8 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 006568FE add esp, 0x1C
    if (c.eax != 0) {  // 00656903 jz 0x00656928
        c.edx = R32(c.esp + 0x48u);  // 00656905 mov edx, [esp+0x48]
        c.ecx = c.eax + 0xCu;  // 00656909 lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 0065690C mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x606710u);  // 00656912 mov dword ptr [eax+0x04], 0x606710
        W32(c.eax + 0x8u, c.esi);  // 00656919 mov [eax+0x08], esi
        W32(c.ecx, c.ebp);  // 0065691C mov [ecx], ebp
        W32(c.ecx + 0x4u, c.ebx);  // 0065691E mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.edx);  // 00656921 mov [ecx+0x08], edx
        c.ebp = 0u;  // 00656924 xor ebp, ebp
        goto loc_0065692C;  // 00656926 jmp 0x0065692C
    }
    c.ebp = 0u;  // 00656928 xor ebp, ebp
    c.eax = 0u;  // 0065692A xor eax, eax
loc_0065692C:
    Push(c, c.ebp);  // 0065692C push ebp
    Push(c, c.eax);  // 0065692D push eax
    Push(c, c.esi);  // 0065692E push esi
    Push(c, c.ebp);  // 0065692F push ebp
    Push(c, c.ebp);  // 00656930 push ebp
    Push(c, c.ebp);  // 00656931 push ebp
    CallAt(c, R32(0x92216Cu), 0x00656938);  // 00656932 call [0x0092216C]
    c.ecx = R32(0x921F04u);  // 00656938 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0065693E add esp, 0x18
    if (c.ecx != c.ebp) {  // 00656943 jz 0x0065694A
        c.ecx = c.ecx + 0x4u;  // 00656945 add ecx, 0x04
        goto loc_0065694C;  // 00656948 jmp 0x0065694C
    }
    c.ecx = 0u;  // 0065694A xor ecx, ecx
loc_0065694C:
    c.eax = 0x15A0EF0u;  // 0065694C mov eax, 0x15A0EF0
    Push(c, c.eax);  // 00656951 push eax
    Push(c, c.ecx);  // 00656952 push ecx
    c.ecx = R32(c.ecx);  // 00656953 mov ecx, [ecx]
    c.eax = c.esp;  // 00656955 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00656957 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0065695B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00656962);  // 0065695D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00656962 add esp, 0x08
    Push(c, 0x80E034u);  // 00656965 push 0x80E034
    c.ecx = c.esp + 0x14u;  // 0065696A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00656973);  // 0065696E call 0x0011EB50
    Push(c, c.ebp);  // 00656973 push ebp
    Push(c, c.ebp);  // 00656974 push ebp
    Push(c, c.ebp);  // 00656975 push ebp
    c.edx = c.esp + 0x1Cu;  // 00656976 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0065697A push 0xD786B4C
    Push(c, c.edx);  // 0065697F push edx
    W32(c.esp + 0x80u, 0x2u);  // 00656980 mov dword ptr [esp+0x80], 0x02
    CallAt(c, R32(0x9221C4u), 0x00656991);  // 0065698B call [0x009221C4]
    Push(c, c.eax);  // 00656991 push eax
    CallAt(c, R32(0x922540u), 0x00656998);  // 00656992 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00656998 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0065699B lea ecx, [esp+0x10]
    W32(c.esp + 0x6Cu, c.edi);  // 0065699F mov [esp+0x6C], edi
    CallAt(c, 0x0011D640, 0x006569A8);  // 006569A3 call 0x0011D640
    Push(c, 0x80DFC0u);  // 006569A8 push 0x80DFC0
    c.ecx = c.esp + 0x14u;  // 006569AD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006569B6);  // 006569B1 call 0x0011EB50
    Push(c, c.ebp);  // 006569B6 push ebp
    Push(c, c.ebp);  // 006569B7 push ebp
    Push(c, c.ebp);  // 006569B8 push ebp
    c.eax = c.esp + 0x1Cu;  // 006569B9 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006569BD push 0xD786B4C
    Push(c, c.eax);  // 006569C2 push eax
    W32(c.esp + 0x80u, 0x3u);  // 006569C3 mov dword ptr [esp+0x80], 0x03
    CallAt(c, R32(0x9221C4u), 0x006569D4);  // 006569CE call [0x009221C4]
    Push(c, c.eax);  // 006569D4 push eax
    CallAt(c, R32(0x922540u), 0x006569DB);  // 006569D5 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 006569DB add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006569DE lea ecx, [esp+0x10]
    W32(c.esp + 0x6Cu, c.edi);  // 006569E2 mov [esp+0x6C], edi
    CallAt(c, 0x0011D640, 0x006569EB);  // 006569E6 call 0x0011D640
    Push(c, 0x80DF4Cu);  // 006569EB push 0x80DF4C
    c.ecx = c.esp + 0x14u;  // 006569F0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006569F9);  // 006569F4 call 0x0011EB50
    Push(c, c.ebp);  // 006569F9 push ebp
    Push(c, c.ebp);  // 006569FA push ebp
    Push(c, c.ebp);  // 006569FB push ebp
    c.ecx = c.esp + 0x1Cu;  // 006569FC lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00656A00 push 0xD786B4C
    c.ebx = 0x4u;  // 00656A05 mov ebx, 0x04
    Push(c, c.ecx);  // 00656A0A push ecx
    W32(c.esp + 0x80u, c.ebx);  // 00656A0B mov [esp+0x80], ebx
    CallAt(c, R32(0x9221C4u), 0x00656A18);  // 00656A12 call [0x009221C4]
    Push(c, c.eax);  // 00656A18 push eax
    CallAt(c, R32(0x922540u), 0x00656A1F);  // 00656A19 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00656A1F add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00656A22 lea ecx, [esp+0x10]
    W32(c.esp + 0x6Cu, c.edi);  // 00656A26 mov [esp+0x6C], edi
    CallAt(c, 0x0011D640, 0x00656A2F);  // 00656A2A call 0x0011D640
    Push(c, 0x80E05Cu);  // 00656A2F push 0x80E05C
    c.ecx = c.esp + 0x14u;  // 00656A34 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00656A3D);  // 00656A38 call 0x0011EB50
    Push(c, c.ebp);  // 00656A3D push ebp
    Push(c, c.ebp);  // 00656A3E push ebp
    Push(c, c.ebp);  // 00656A3F push ebp
    c.edx = c.esp + 0x1Cu;  // 00656A40 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00656A44 push 0xD786B4C
    Push(c, c.edx);  // 00656A49 push edx
    W32(c.esp + 0x80u, 0x5u);  // 00656A4A mov dword ptr [esp+0x80], 0x05
    CallAt(c, R32(0x9221C4u), 0x00656A5B);  // 00656A55 call [0x009221C4]
    Push(c, c.eax);  // 00656A5B push eax
    CallAt(c, R32(0x922568u), 0x00656A62);  // 00656A5C call [0x00922568]
    c.esp = c.esp + 0x18u;  // 00656A62 add esp, 0x18
    W32(c.esp + 0x6Cu, c.edi);  // 00656A65 mov [esp+0x6C], edi
    c.ecx = c.esp + 0x10u;  // 00656A69 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x00656A72);  // 00656A6D call 0x0011D640
    Push(c, 0x80DFE8u);  // 00656A72 push 0x80DFE8
    c.ecx = c.esp + 0x14u;  // 00656A77 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00656A80);  // 00656A7B call 0x0011EB50
    Push(c, c.ebp);  // 00656A80 push ebp
    Push(c, c.ebp);  // 00656A81 push ebp
    Push(c, c.ebp);  // 00656A82 push ebp
    c.eax = c.esp + 0x1Cu;  // 00656A83 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00656A87 push 0xD786B4C
    Push(c, c.eax);  // 00656A8C push eax
    W32(c.esp + 0x80u, 0x6u);  // 00656A8D mov dword ptr [esp+0x80], 0x06
    CallAt(c, R32(0x9221C4u), 0x00656A9E);  // 00656A98 call [0x009221C4]
    Push(c, c.eax);  // 00656A9E push eax
    CallAt(c, R32(0x922568u), 0x00656AA5);  // 00656A9F call [0x00922568]
    c.esp = c.esp + 0x18u;  // 00656AA5 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00656AA8 lea ecx, [esp+0x10]
    W32(c.esp + 0x6Cu, c.edi);  // 00656AAC mov [esp+0x6C], edi
    CallAt(c, 0x0011D640, 0x00656AB5);  // 00656AB0 call 0x0011D640
    Push(c, 0x80DF74u);  // 00656AB5 push 0x80DF74
    c.ecx = c.esp + 0x14u;  // 00656ABA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00656AC3);  // 00656ABE call 0x0011EB50
    Push(c, c.ebp);  // 00656AC3 push ebp
    Push(c, c.ebp);  // 00656AC4 push ebp
    Push(c, c.ebp);  // 00656AC5 push ebp
    c.ecx = c.esp + 0x1Cu;  // 00656AC6 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00656ACA push 0xD786B4C
    Push(c, c.ecx);  // 00656ACF push ecx
    W32(c.esp + 0x80u, 0x7u);  // 00656AD0 mov dword ptr [esp+0x80], 0x07
    CallAt(c, R32(0x9221C4u), 0x00656AE1);  // 00656ADB call [0x009221C4]
    Push(c, c.eax);  // 00656AE1 push eax
    CallAt(c, R32(0x922568u), 0x00656AE8);  // 00656AE2 call [0x00922568]
    c.esp = c.esp + 0x18u;  // 00656AE8 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00656AEB lea ecx, [esp+0x10]
    W32(c.esp + 0x6Cu, c.edi);  // 00656AEF mov [esp+0x6C], edi
    CallAt(c, 0x0011D640, 0x00656AF8);  // 00656AF3 call 0x0011D640
    Push(c, 0x80E05Cu);  // 00656AF8 push 0x80E05C
    c.ecx = c.esp + 0x14u;  // 00656AFD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00656B06);  // 00656B01 call 0x0011EB50
    Push(c, c.ebp);  // 00656B06 push ebp
    Push(c, c.ebp);  // 00656B07 push ebp
    Push(c, c.ebp);  // 00656B08 push ebp
    c.edx = c.esp + 0x1Cu;  // 00656B09 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00656B0D push 0xD786B4C
    Push(c, c.edx);  // 00656B12 push edx
    W32(c.esp + 0x80u, 0x8u);  // 00656B13 mov dword ptr [esp+0x80], 0x08
    CallAt(c, R32(0x9221C4u), 0x00656B24);  // 00656B1E call [0x009221C4]
    Push(c, c.eax);  // 00656B24 push eax
    CallAt(c, R32(0x9225A0u), 0x00656B2B);  // 00656B25 call [0x009225A0]
    c.esp = c.esp + 0x18u;  // 00656B2B add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00656B2E lea ecx, [esp+0x10]
    W32(c.esp + 0x6Cu, c.edi);  // 00656B32 mov [esp+0x6C], edi
    CallAt(c, 0x0011D640, 0x00656B3B);  // 00656B36 call 0x0011D640
    Push(c, 0x80DFE8u);  // 00656B3B push 0x80DFE8
    c.ecx = c.esp + 0x14u;  // 00656B40 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00656B49);  // 00656B44 call 0x0011EB50
    Push(c, c.ebp);  // 00656B49 push ebp
    Push(c, c.ebp);  // 00656B4A push ebp
    Push(c, c.ebp);  // 00656B4B push ebp
    c.eax = c.esp + 0x1Cu;  // 00656B4C lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00656B50 push 0xD786B4C
    Push(c, c.eax);  // 00656B55 push eax
    W32(c.esp + 0x80u, 0x9u);  // 00656B56 mov dword ptr [esp+0x80], 0x09
    CallAt(c, R32(0x9221C4u), 0x00656B67);  // 00656B61 call [0x009221C4]
    Push(c, c.eax);  // 00656B67 push eax
    CallAt(c, R32(0x9225A0u), 0x00656B6E);  // 00656B68 call [0x009225A0]
    c.esp = c.esp + 0x18u;  // 00656B6E add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00656B71 lea ecx, [esp+0x10]
    W32(c.esp + 0x6Cu, c.edi);  // 00656B75 mov [esp+0x6C], edi
    CallAt(c, 0x0011D640, 0x00656B7E);  // 00656B79 call 0x0011D640
    Push(c, 0x80DF74u);  // 00656B7E push 0x80DF74
    c.ecx = c.esp + 0x14u;  // 00656B83 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00656B8C);  // 00656B87 call 0x0011EB50
    Push(c, c.ebp);  // 00656B8C push ebp
    Push(c, c.ebp);  // 00656B8D push ebp
    W32(c.esp + 0x74u, 0xAu);  // 00656B8E mov dword ptr [esp+0x74], 0x0A
    Push(c, c.ebp);  // 00656B96 push ebp
    c.ecx = c.esp + 0x1Cu;  // 00656B97 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00656B9B push 0xD786B4C
    Push(c, c.ecx);  // 00656BA0 push ecx
    CallAt(c, R32(0x9221C4u), 0x00656BA7);  // 00656BA1 call [0x009221C4]
    Push(c, c.eax);  // 00656BA7 push eax
    CallAt(c, R32(0x9225A0u), 0x00656BAE);  // 00656BA8 call [0x009225A0]
    c.esp = c.esp + 0x18u;  // 00656BAE add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00656BB1 lea ecx, [esp+0x10]
    W32(c.esp + 0x6Cu, c.edi);  // 00656BB5 mov [esp+0x6C], edi
    CallAt(c, 0x0011D640, 0x00656BBE);  // 00656BB9 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00656BBE mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 00656BC5 jz 0x00656BCB
        c.eax = c.eax + c.ebx;  // 00656BC7 add eax, ebx
        goto loc_00656BCD;  // 00656BC9 jmp 0x00656BCD
    }
    c.eax = 0u;  // 00656BCB xor eax, eax
loc_00656BCD:
    c.esi = R32(c.eax);  // 00656BCD mov esi, [eax]
    Push(c, 0xCu);  // 00656BCF push 0x0C
    CallAt(c, R32(0x922928u), 0x00656BD7);  // 00656BD1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00656BD7 add esp, 0x04
    if (c.eax != c.ebp) {  // 00656BDC jz 0x00656BF0
        W32(c.eax, 0x7F5BA0u);  // 00656BDE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x621920u);  // 00656BE4 mov dword ptr [eax+0x04], 0x621920
        W32(c.eax + 0x8u, c.esi);  // 00656BEB mov [eax+0x08], esi
        goto loc_00656BF2;  // 00656BEE jmp 0x00656BF2
    }
    c.eax = 0u;  // 00656BF0 xor eax, eax
loc_00656BF2:
    Push(c, c.ebp);  // 00656BF2 push ebp
    Push(c, c.eax);  // 00656BF3 push eax
    Push(c, c.esi);  // 00656BF4 push esi
    Push(c, c.ebp);  // 00656BF5 push ebp
    Push(c, c.ebp);  // 00656BF6 push ebp
    Push(c, c.ebp);  // 00656BF7 push ebp
    CallAt(c, R32(0x92216Cu), 0x00656BFE);  // 00656BF8 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00656BFE mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00656C03 add esp, 0x18
    if (c.eax != c.ebp) {  // 00656C08 jz 0x00656C0F
        c.eax = c.eax + 0x4u;  // 00656C0A add eax, 0x04
        goto loc_00656C11;  // 00656C0D jmp 0x00656C11
    }
    c.eax = 0u;  // 00656C0F xor eax, eax
loc_00656C11:
    c.esi = R32(c.eax);  // 00656C11 mov esi, [eax]
    Push(c, 0xCu);  // 00656C13 push 0x0C
    CallAt(c, R32(0x922928u), 0x00656C1B);  // 00656C15 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00656C1B add esp, 0x04
    if (c.eax != c.ebp) {  // 00656C20 jz 0x00656C34
        W32(c.eax, 0x7F5BA0u);  // 00656C22 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x63C210u);  // 00656C28 mov dword ptr [eax+0x04], 0x63C210
        W32(c.eax + 0x8u, c.esi);  // 00656C2F mov [eax+0x08], esi
        goto loc_00656C36;  // 00656C32 jmp 0x00656C36
    }
    c.eax = 0u;  // 00656C34 xor eax, eax
loc_00656C36:
    Push(c, c.ebp);  // 00656C36 push ebp
    Push(c, c.eax);  // 00656C37 push eax
    Push(c, c.esi);  // 00656C38 push esi
    Push(c, c.ebp);  // 00656C39 push ebp
    Push(c, c.ebp);  // 00656C3A push ebp
    Push(c, c.ebp);  // 00656C3B push ebp
    CallAt(c, R32(0x92216Cu), 0x00656C42);  // 00656C3C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00656C42 add esp, 0x18
    Push(c, 0x812E30u);  // 00656C45 push 0x812E30
    c.ecx = c.esp + 0x14u;  // 00656C4A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00656C53);  // 00656C4E call 0x0011EB50
    Push(c, c.ebp);  // 00656C53 push ebp
    Push(c, c.ebp);  // 00656C54 push ebp
    Push(c, c.ebp);  // 00656C55 push ebp
    c.edx = c.esp + 0x1Cu;  // 00656C56 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00656C5A push 0xD786B4C
    Push(c, c.edx);  // 00656C5F push edx
    W32(c.esp + 0x80u, 0xBu);  // 00656C60 mov dword ptr [esp+0x80], 0x0B
    CallAt(c, R32(0x9221C4u), 0x00656C71);  // 00656C6B call [0x009221C4]
    c.esi = c.eax;  // 00656C71 mov esi, eax
    c.eax = c.esp + 0x28u;  // 00656C73 lea eax, [esp+0x28]
    Push(c, 0x812E10u);  // 00656C77 push 0x812E10
    Push(c, c.eax);  // 00656C7C push eax
    CallAt(c, 0x0011D890, 0x00656C82);  // 00656C7D call 0x0011D890
    c.eax = R32(c.eax);  // 00656C82 mov eax, [eax]
    Push(c, c.eax);  // 00656C84 push eax
    Push(c, 0xE2A210CFu);  // 00656C85 push 0xE2A210CF
    Push(c, c.esi);  // 00656C8A push esi
    CallAt(c, R32(0x9221C0u), 0x00656C91);  // 00656C8B call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 00656C91 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 00656C94 lea ecx, [esp+0x10]
    W32(c.esp + 0x6Cu, c.edi);  // 00656C98 mov [esp+0x6C], edi
    CallAt(c, 0x0011D640, 0x00656CA1);  // 00656C9C call 0x0011D640
    Push(c, 0x80E648u);  // 00656CA1 push 0x80E648
    c.ecx = c.esp + 0x14u;  // 00656CA6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00656CAF);  // 00656CAA call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 00656CAF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00656CB3 push ecx
    W32(c.esp + 0x70u, 0xCu);  // 00656CB4 mov dword ptr [esp+0x70], 0x0C
    CallAt(c, R32(0x922494u), 0x00656CC2);  // 00656CBC call [0x00922494]
    c.esp = c.esp + 0x4u;  // 00656CC2 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 00656CC5 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00656CC9 mov esi, eax
    W32(c.esp + 0x6Cu, c.edi);  // 00656CCB mov [esp+0x6C], edi
    CallAt(c, 0x0011D640, 0x00656CD4);  // 00656CCF call 0x0011D640
    Push(c, c.esi);  // 00656CD4 push esi
    CallAt(c, 0x0011E780, 0x00656CDA);  // 00656CD5 call 0x0011E780
    c.eax = c.esp;  // 00656CDA mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00656CDC mov [esp+0x18], esp
    W32(c.eax, 0x7u);  // 00656CE0 mov dword ptr [eax], 0x07
    CallAt(c, 0x00627AB0, 0x00656CEB);  // 00656CE6 call 0x00627AB0
    c.edx = R32(0x921F04u);  // 00656CEB mov edx, [0x00921F04]
    W32(c.edx + 0x9ACu, c.ebx);  // 00656CF1 mov [edx+0x9AC], ebx
    c.eax = R32(0x921F04u);  // 00656CF7 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00656CFC add esp, 0x04
    if (c.eax != c.ebp) {  // 00656D01 jz 0x00656D08
        c.eax = c.eax + 0x4u;  // 00656D03 add eax, 0x04
        goto loc_00656D0A;  // 00656D06 jmp 0x00656D0A
    }
    c.eax = 0u;  // 00656D08 xor eax, eax
loc_00656D0A:
    c.esi = R32(c.eax);  // 00656D0A mov esi, [eax]
    Push(c, 0xCu);  // 00656D0C push 0x0C
    CallAt(c, R32(0x922928u), 0x00656D14);  // 00656D0E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00656D14 add esp, 0x04
    if (c.eax != c.ebp) {  // 00656D19 jz 0x00656D2D
        W32(c.eax, 0x7F5BA0u);  // 00656D1B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60A5E0u);  // 00656D21 mov dword ptr [eax+0x04], 0x60A5E0
        W32(c.eax + 0x8u, c.esi);  // 00656D28 mov [eax+0x08], esi
        goto loc_00656D2F;  // 00656D2B jmp 0x00656D2F
    }
    c.eax = 0u;  // 00656D2D xor eax, eax
loc_00656D2F:
    Push(c, c.ebp);  // 00656D2F push ebp
    Push(c, c.eax);  // 00656D30 push eax
    Push(c, c.esi);  // 00656D31 push esi
    Push(c, c.ebp);  // 00656D32 push ebp
    Push(c, c.ebp);  // 00656D33 push ebp
    Push(c, c.ebp);  // 00656D34 push ebp
    CallAt(c, R32(0x92216Cu), 0x00656D3B);  // 00656D35 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00656D3B mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00656D40 add esp, 0x18
    if (c.eax != c.ebp) {  // 00656D45 jz 0x00656D4C
        c.eax = c.eax + 0x4u;  // 00656D47 add eax, 0x04
        goto loc_00656D4E;  // 00656D4A jmp 0x00656D4E
    }
    c.eax = 0u;  // 00656D4C xor eax, eax
loc_00656D4E:
    c.esi = R32(c.eax);  // 00656D4E mov esi, [eax]
    Push(c, 0xCu);  // 00656D50 push 0x0C
    CallAt(c, R32(0x922928u), 0x00656D58);  // 00656D52 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00656D58 add esp, 0x04
    if (c.eax != c.ebp) {  // 00656D5D jz 0x00656D71
        W32(c.eax, 0x7F5BA0u);  // 00656D5F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x62E140u);  // 00656D65 mov dword ptr [eax+0x04], 0x62E140
        W32(c.eax + 0x8u, c.esi);  // 00656D6C mov [eax+0x08], esi
        goto loc_00656D73;  // 00656D6F jmp 0x00656D73
    }
    c.eax = 0u;  // 00656D71 xor eax, eax
loc_00656D73:
    Push(c, c.ebp);  // 00656D73 push ebp
    Push(c, c.eax);  // 00656D74 push eax
    Push(c, c.esi);  // 00656D75 push esi
    Push(c, c.ebp);  // 00656D76 push ebp
    Push(c, c.ebp);  // 00656D77 push ebp
    Push(c, c.ebp);  // 00656D78 push ebp
    CallAt(c, R32(0x92216Cu), 0x00656D7F);  // 00656D79 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00656D7F mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00656D84 add esp, 0x18
    if (c.eax != c.ebp) {  // 00656D89 jz 0x00656D90
        c.ecx = c.eax + 0x4u;  // 00656D8B lea ecx, [eax+0x04]
        goto loc_00656D92;  // 00656D8E jmp 0x00656D92
    }
    c.ecx = 0u;  // 00656D90 xor ecx, ecx
loc_00656D92:
    Push(c, c.ecx);  // 00656D92 push ecx
    c.ecx = R32(c.ecx);  // 00656D93 mov ecx, [ecx]
    c.eax = c.esp;  // 00656D95 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00656D97 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00656D9B mov [eax], ecx
    CallAt(c, 0x00612FA0, 0x00656DA2);  // 00656D9D call 0x00612FA0
    c.eax = R32(0x921F04u);  // 00656DA2 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00656DA7 add esp, 0x04
    if (c.eax != c.ebp) {  // 00656DAC jz 0x00656DB3
        c.eax = c.eax + 0x4u;  // 00656DAE add eax, 0x04
        goto loc_00656DB5;  // 00656DB1 jmp 0x00656DB5
    }
    c.eax = 0u;  // 00656DB3 xor eax, eax
loc_00656DB5:
    c.esi = R32(c.eax);  // 00656DB5 mov esi, [eax]
    Push(c, 0xCu);  // 00656DB7 push 0x0C
    CallAt(c, R32(0x922928u), 0x00656DBF);  // 00656DB9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00656DBF add esp, 0x04
    if (c.eax != c.ebp) {  // 00656DC4 jz 0x00656DD8
        W32(c.eax, 0x7F5BA0u);  // 00656DC6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x605D20u);  // 00656DCC mov dword ptr [eax+0x04], 0x605D20
        W32(c.eax + 0x8u, c.esi);  // 00656DD3 mov [eax+0x08], esi
        goto loc_00656DDA;  // 00656DD6 jmp 0x00656DDA
    }
    c.eax = 0u;  // 00656DD8 xor eax, eax
loc_00656DDA:
    Push(c, c.ebp);  // 00656DDA push ebp
    Push(c, c.eax);  // 00656DDB push eax
    Push(c, c.esi);  // 00656DDC push esi
    Push(c, c.ebp);  // 00656DDD push ebp
    Push(c, c.ebp);  // 00656DDE push ebp
    Push(c, c.ebp);  // 00656DDF push ebp
    CallAt(c, R32(0x92216Cu), 0x00656DE6);  // 00656DE0 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00656DE6 add esp, 0x18
    Push(c, 0x80E2A0u);  // 00656DE9 push 0x80E2A0
    c.ecx = c.esp + 0x14u;  // 00656DEE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00656DF7);  // 00656DF2 call 0x0011EB50
    Push(c, c.ebp);  // 00656DF7 push ebp
    Push(c, c.ebp);  // 00656DF8 push ebp
    Push(c, c.ebp);  // 00656DF9 push ebp
    c.edx = c.esp + 0x1Cu;  // 00656DFA lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00656DFE push 0xD786B4C
    Push(c, c.edx);  // 00656E03 push edx
    W32(c.esp + 0x80u, 0xDu);  // 00656E04 mov dword ptr [esp+0x80], 0x0D
    CallAt(c, R32(0x9221C4u), 0x00656E15);  // 00656E0F call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 00656E15 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00656E1B mov ecx, [ecx+0x7F8]
    Push(c, c.ecx);  // 00656E21 push ecx
    Push(c, c.eax);  // 00656E22 push eax
    CallAt(c, R32(0x92252Cu), 0x00656E29);  // 00656E23 call [0x0092252C]
    c.esp = c.esp + 0x1Cu;  // 00656E29 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00656E2C lea ecx, [esp+0x10]
    W32(c.esp + 0x6Cu, c.edi);  // 00656E30 mov [esp+0x6C], edi
    CallAt(c, 0x0011D640, 0x00656E39);  // 00656E34 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00656E39 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00656E43);  // 00656E3E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00656E43 add esp, 0x04
    Push(c, 0x80E27Cu);  // 00656E46 push 0x80E27C
    c.ecx = c.esp + 0x14u;  // 00656E4B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00656E54);  // 00656E4F call 0x0011EB50
    Push(c, c.ebp);  // 00656E54 push ebp
    Push(c, c.ebp);  // 00656E55 push ebp
    Push(c, c.ebp);  // 00656E56 push ebp
    c.edx = c.esp + 0x1Cu;  // 00656E57 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00656E5B push 0xD786B4C
    Push(c, c.edx);  // 00656E60 push edx
    W32(c.esp + 0x80u, 0xEu);  // 00656E61 mov dword ptr [esp+0x80], 0x0E
    CallAt(c, R32(0x9221C4u), 0x00656E72);  // 00656E6C call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 00656E72 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00656E78 mov ecx, [ecx+0x7F8]
    Push(c, c.ecx);  // 00656E7E push ecx
    Push(c, c.eax);  // 00656E7F push eax
    CallAt(c, R32(0x92252Cu), 0x00656E86);  // 00656E80 call [0x0092252C]
    c.esp = c.esp + 0x1Cu;  // 00656E86 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00656E89 lea ecx, [esp+0x10]
    W32(c.esp + 0x6Cu, c.edi);  // 00656E8D mov [esp+0x6C], edi
    CallAt(c, 0x0011D640, 0x00656E96);  // 00656E91 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00656E96 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00656EA0);  // 00656E9B call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00656EA0 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00656EA5 add esp, 0x04
    if (c.eax != c.ebp) {  // 00656EAA jz 0x00656EB1
        c.esi = c.eax + 0x4u;  // 00656EAC lea esi, [eax+0x04]
        goto loc_00656EB3;  // 00656EAF jmp 0x00656EB3
    }
    c.esi = 0u;  // 00656EB1 xor esi, esi
loc_00656EB3:
    c.edx = c.esp + 0x14u;  // 00656EB3 lea edx, [esp+0x14]
    Push(c, 0x80E258u);  // 00656EB7 push 0x80E258
    Push(c, c.edx);  // 00656EBC push edx
    CallAt(c, 0x0011D890, 0x00656EC2);  // 00656EBD call 0x0011D890
    c.eax = R32(c.eax);  // 00656EC2 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00656EC4 mov ecx, [esi]
    Push(c, c.eax);  // 00656EC6 push eax
    Push(c, c.ecx);  // 00656EC7 push ecx
    CallAt(c, R32(0x9221A4u), 0x00656ECE);  // 00656EC8 call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 00656ECE push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00656ED8);  // 00656ED3 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00656ED8 mov eax, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 00656EDD add esp, 0x14
    if (c.eax != c.ebp) {  // 00656EE2 jz 0x00656EE9
        c.esi = c.eax + 0x4u;  // 00656EE4 lea esi, [eax+0x04]
        goto loc_00656EEB;  // 00656EE7 jmp 0x00656EEB
    }
    c.esi = 0u;  // 00656EE9 xor esi, esi
loc_00656EEB:
    c.eax = c.esp + 0x14u;  // 00656EEB lea eax, [esp+0x14]
    Push(c, 0x80E234u);  // 00656EEF push 0x80E234
    Push(c, c.eax);  // 00656EF4 push eax
    CallAt(c, 0x0011D890, 0x00656EFA);  // 00656EF5 call 0x0011D890
    c.eax = R32(c.eax);  // 00656EFA mov eax, [eax]
    c.ecx = R32(c.esi);  // 00656EFC mov ecx, [esi]
    Push(c, c.eax);  // 00656EFE push eax
    Push(c, c.ecx);  // 00656EFF push ecx
    CallAt(c, R32(0x9221A4u), 0x00656F06);  // 00656F00 call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 00656F06 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00656F10);  // 00656F0B call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00656F10 add esp, 0x14
    Push(c, 0x80E214u);  // 00656F13 push 0x80E214
    c.ecx = c.esp + 0x14u;  // 00656F18 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00656F21);  // 00656F1C call 0x0011EB50
    Push(c, c.ebp);  // 00656F21 push ebp
    Push(c, c.ebp);  // 00656F22 push ebp
    Push(c, c.ebp);  // 00656F23 push ebp
    c.ecx = c.esp + 0x1Cu;  // 00656F24 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00656F28 push 0xD786B4C
    Push(c, c.ecx);  // 00656F2D push ecx
    W32(c.esp + 0x80u, 0xFu);  // 00656F2E mov dword ptr [esp+0x80], 0x0F
    CallAt(c, R32(0x9221C4u), 0x00656F3F);  // 00656F39 call [0x009221C4]
    c.edx = R32(0x921F04u);  // 00656F3F mov edx, [0x00921F04]
    c.ecx = R32(c.edx + 0x7F8u);  // 00656F45 mov ecx, [edx+0x7F8]
    Push(c, c.ecx);  // 00656F4B push ecx
    Push(c, c.eax);  // 00656F4C push eax
    CallAt(c, R32(0x92252Cu), 0x00656F53);  // 00656F4D call [0x0092252C]
    c.esp = c.esp + 0x1Cu;  // 00656F53 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00656F56 lea ecx, [esp+0x10]
    W32(c.esp + 0x6Cu, c.edi);  // 00656F5A mov [esp+0x6C], edi
    CallAt(c, 0x0011D640, 0x00656F63);  // 00656F5E call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00656F63 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00656F6D);  // 00656F68 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00656F6D mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00656F72 add esp, 0x04
    if (c.eax != c.ebp) {  // 00656F77 jz 0x00656F7E
        c.esi = c.eax + 0x4u;  // 00656F79 lea esi, [eax+0x04]
        goto loc_00656F80;  // 00656F7C jmp 0x00656F80
    }
    c.esi = 0u;  // 00656F7E xor esi, esi
loc_00656F80:
    c.eax = c.esp + 0x14u;  // 00656F80 lea eax, [esp+0x14]
    Push(c, 0x80E1E0u);  // 00656F84 push 0x80E1E0
    Push(c, c.eax);  // 00656F89 push eax
    CallAt(c, 0x0011D890, 0x00656F8F);  // 00656F8A call 0x0011D890
    c.eax = R32(c.eax);  // 00656F8F mov eax, [eax]
    c.ecx = R32(c.esi);  // 00656F91 mov ecx, [esi]
    Push(c, c.eax);  // 00656F93 push eax
    Push(c, c.ecx);  // 00656F94 push ecx
    CallAt(c, R32(0x9221A4u), 0x00656F9B);  // 00656F95 call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 00656F9B push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00656FA5);  // 00656FA0 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00656FA5 mov eax, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 00656FAA add esp, 0x14
    if (c.eax != c.ebp) {  // 00656FAF jz 0x00656FB6
        c.esi = c.eax + 0x4u;  // 00656FB1 lea esi, [eax+0x04]
        goto loc_00656FB8;  // 00656FB4 jmp 0x00656FB8
    }
    c.esi = 0u;  // 00656FB6 xor esi, esi
loc_00656FB8:
    c.ecx = c.esp + 0x14u;  // 00656FB8 lea ecx, [esp+0x14]
    Push(c, 0x80E1BCu);  // 00656FBC push 0x80E1BC
    Push(c, c.ecx);  // 00656FC1 push ecx
    CallAt(c, 0x0011D890, 0x00656FC7);  // 00656FC2 call 0x0011D890
    c.eax = R32(c.eax);  // 00656FC7 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00656FC9 mov ecx, [esi]
    Push(c, c.eax);  // 00656FCB push eax
    Push(c, c.ecx);  // 00656FCC push ecx
    CallAt(c, R32(0x9221A4u), 0x00656FD3);  // 00656FCD call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 00656FD3 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00656FDD);  // 00656FD8 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00656FDD add esp, 0x14
    Push(c, 0x80E19Cu);  // 00656FE0 push 0x80E19C
    c.ecx = c.esp + 0x14u;  // 00656FE5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00656FEE);  // 00656FE9 call 0x0011EB50
    Push(c, c.ebp);  // 00656FEE push ebp
    Push(c, c.ebp);  // 00656FEF push ebp
    Push(c, c.ebp);  // 00656FF0 push ebp
    c.edx = c.esp + 0x1Cu;  // 00656FF1 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00656FF5 push 0xD786B4C
    Push(c, c.edx);  // 00656FFA push edx
    W32(c.esp + 0x80u, 0x10u);  // 00656FFB mov dword ptr [esp+0x80], 0x10
    CallAt(c, R32(0x9221C4u), 0x0065700C);  // 00657006 call [0x009221C4]
    c.ecx = R32(0x921F04u);  // 0065700C mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00657012 mov ecx, [ecx+0x7F8]
    Push(c, c.ecx);  // 00657018 push ecx
    Push(c, c.eax);  // 00657019 push eax
    CallAt(c, R32(0x92252Cu), 0x00657020);  // 0065701A call [0x0092252C]
    c.esp = c.esp + 0x1Cu;  // 00657020 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00657023 lea ecx, [esp+0x10]
    W32(c.esp + 0x6Cu, c.edi);  // 00657027 mov [esp+0x6C], edi
    CallAt(c, 0x0011D640, 0x00657030);  // 0065702B call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00657030 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0065703A);  // 00657035 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0065703A mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 0065703F add esp, 0x04
    if (c.eax != c.ebp) {  // 00657044 jz 0x0065704B
        c.esi = c.eax + 0x4u;  // 00657046 lea esi, [eax+0x04]
        goto loc_0065704D;  // 00657049 jmp 0x0065704D
    }
    c.esi = 0u;  // 0065704B xor esi, esi
loc_0065704D:
    c.edx = c.esp + 0x14u;  // 0065704D lea edx, [esp+0x14]
    Push(c, 0x80E158u);  // 00657051 push 0x80E158
    Push(c, c.edx);  // 00657056 push edx
    CallAt(c, 0x0011D890, 0x0065705C);  // 00657057 call 0x0011D890
    c.eax = R32(c.eax);  // 0065705C mov eax, [eax]
    c.ecx = R32(c.esi);  // 0065705E mov ecx, [esi]
    Push(c, c.eax);  // 00657060 push eax
    Push(c, c.ecx);  // 00657061 push ecx
    CallAt(c, R32(0x9221A4u), 0x00657068);  // 00657062 call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 00657068 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00657072);  // 0065706D call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00657072 mov eax, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 00657077 add esp, 0x14
    if (c.eax != c.ebp) {  // 0065707C jz 0x00657083
        c.esi = c.eax + 0x4u;  // 0065707E lea esi, [eax+0x04]
        goto loc_00657085;  // 00657081 jmp 0x00657085
    }
    c.esi = 0u;  // 00657083 xor esi, esi
loc_00657085:
    c.eax = c.esp + 0x14u;  // 00657085 lea eax, [esp+0x14]
    Push(c, 0x80E12Cu);  // 00657089 push 0x80E12C
    Push(c, c.eax);  // 0065708E push eax
    CallAt(c, 0x0011D890, 0x00657094);  // 0065708F call 0x0011D890
    c.eax = R32(c.eax);  // 00657094 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00657096 mov ecx, [esi]
    Push(c, c.eax);  // 00657098 push eax
    Push(c, c.ecx);  // 00657099 push ecx
    CallAt(c, R32(0x9221A4u), 0x006570A0);  // 0065709A call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 006570A0 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006570AA);  // 006570A5 call 0x0011E4F0
    c.esi = R32(0x921F04u);  // 006570AA mov esi, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 006570B0 add esp, 0x14
    if (c.esi != c.ebp) {  // 006570B5 jz 0x006570BC
        c.esi = c.esi + 0x4u;  // 006570B7 add esi, 0x04
        goto loc_006570BE;  // 006570BA jmp 0x006570BE
    }
    c.esi = 0u;  // 006570BC xor esi, esi
loc_006570BE:
    c.ecx = c.esp + 0x14u;  // 006570BE lea ecx, [esp+0x14]
    Push(c, 0x80E100u);  // 006570C2 push 0x80E100
    Push(c, c.ecx);  // 006570C7 push ecx
    CallAt(c, 0x0011D890, 0x006570CD);  // 006570C8 call 0x0011D890
    c.eax = R32(c.eax);  // 006570CD mov eax, [eax]
    c.ecx = R32(c.esi);  // 006570CF mov ecx, [esi]
    Push(c, c.eax);  // 006570D1 push eax
    Push(c, c.ecx);  // 006570D2 push ecx
    CallAt(c, R32(0x9221A4u), 0x006570D9);  // 006570D3 call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 006570D9 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006570E3);  // 006570DE call 0x0011E4F0
    c.edx = R32(0x921F04u);  // 006570E3 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 006570E9 mov eax, [edx+0x880]
    Push(c, c.eax);  // 006570EF push eax
    CallAt(c, R32(0x92250Cu), 0x006570F6);  // 006570F0 call [0x0092250C]
    c.esp = c.esp + 0x18u;  // 006570F6 add esp, 0x18
    Push(c, 0x812DD4u);  // 006570F9 push 0x812DD4
    c.ecx = c.esp + 0x14u;  // 006570FE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00657107);  // 00657102 call 0x0011EB50
    Push(c, c.ebp);  // 00657107 push ebp
    Push(c, c.ebp);  // 00657108 push ebp
    Push(c, c.ebp);  // 00657109 push ebp
    c.eax = c.esp + 0x1Cu;  // 0065710A lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0065710E push 0xD786B4C
    Push(c, c.eax);  // 00657113 push eax
    W32(c.esp + 0x80u, 0x11u);  // 00657114 mov dword ptr [esp+0x80], 0x11
    CallAt(c, R32(0x9221C4u), 0x00657125);  // 0065711F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00657125 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00657128 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0065712C mov esi, eax
    W32(c.esp + 0x6Cu, c.edi);  // 0065712E mov [esp+0x6C], edi
    CallAt(c, 0x0011D640, 0x00657137);  // 00657132 call 0x0011D640
    c.ecx = c.esp + 0x4Cu;  // 00657137 lea ecx, [esp+0x4C]
    Push(c, c.esi);  // 0065713B push esi
    Push(c, c.ecx);  // 0065713C push ecx
    CallAt(c, R32(0x922BA0u), 0x00657143);  // 0065713D call [0x00922BA0]
    c.edx = R32(c.eax);  // 00657143 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 00657145 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00657149 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 0065714C mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 00657150 mov edx, [eax+0x08]
    c.eax = c.esp + 0x60u;  // 00657153 lea eax, [esp+0x60]
    Push(c, c.esi);  // 00657157 push esi
    Push(c, c.eax);  // 00657158 push eax
    W32(c.esp + 0x4Cu, c.edx);  // 00657159 mov [esp+0x4C], edx
    CallAt(c, R32(0x922B20u), 0x00657163);  // 0065715D call [0x00922B20]
    c.ecx = R32(c.eax);  // 00657163 mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 00657165 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 00657169 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 0065716C mov ecx, [0x00921F04]
    W32(c.esp + 0x54u, c.edx);  // 00657172 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 00657176 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 00657179 push 0x01
    W32(c.esp + 0x5Cu, c.eax);  // 0065717B mov [esp+0x5C], eax
    c.eax = R32(c.ecx + 0x880u);  // 0065717F mov eax, [ecx+0x880]
    c.edx = c.esp + 0x48u;  // 00657185 lea edx, [esp+0x48]
    Push(c, c.edx);  // 00657189 push edx
    c.ecx = c.esp + 0x58u;  // 0065718A lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0065718E push ecx
    Push(c, c.eax);  // 0065718F push eax
    CallAt(c, R32(0x9226F8u), 0x00657196);  // 00657190 call [0x009226F8]
    c.edx = R32(0x921F04u);  // 00657196 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0065719C mov eax, [edx+0x854]
    Push(c, c.eax);  // 006571A2 push eax
    CallAt(c, R32(0x92250Cu), 0x006571A9);  // 006571A3 call [0x0092250C]
    c.esp = c.esp + 0x24u;  // 006571A9 add esp, 0x24
    Push(c, 0x812DB8u);  // 006571AC push 0x812DB8
    c.ecx = c.esp + 0x14u;  // 006571B1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006571BA);  // 006571B5 call 0x0011EB50
    Push(c, c.ebp);  // 006571BA push ebp
    Push(c, c.ebp);  // 006571BB push ebp
    Push(c, c.ebp);  // 006571BC push ebp
    c.eax = c.esp + 0x1Cu;  // 006571BD lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006571C1 push 0xD786B4C
    Push(c, c.eax);  // 006571C6 push eax
    W32(c.esp + 0x80u, 0x12u);  // 006571C7 mov dword ptr [esp+0x80], 0x12
    CallAt(c, R32(0x9221C4u), 0x006571D8);  // 006571D2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006571D8 add esp, 0x14
    c.esi = c.eax;  // 006571DB mov esi, eax
    c.ecx = c.esp + 0x10u;  // 006571DD lea ecx, [esp+0x10]
    W32(c.esp + 0x6Cu, c.edi);  // 006571E1 mov [esp+0x6C], edi
    CallAt(c, 0x0011D640, 0x006571EA);  // 006571E5 call 0x0011D640
    c.ecx = c.esp + 0x58u;  // 006571EA lea ecx, [esp+0x58]
    Push(c, c.esi);  // 006571EE push esi
    Push(c, c.ecx);  // 006571EF push ecx
    CallAt(c, R32(0x922BA0u), 0x006571F6);  // 006571F0 call [0x00922BA0]
    c.edx = R32(c.eax);  // 006571F6 mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 006571F8 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 006571FC mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 006571FF mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00657203 mov edx, [eax+0x08]
    c.eax = c.esp + 0x54u;  // 00657206 lea eax, [esp+0x54]
    Push(c, c.esi);  // 0065720A push esi
    Push(c, c.eax);  // 0065720B push eax
    W32(c.esp + 0x58u, c.edx);  // 0065720C mov [esp+0x58], edx
    CallAt(c, R32(0x922B20u), 0x00657216);  // 00657210 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00657216 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 00657218 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 0065721C mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 0065721F mov ecx, [0x00921F04]
    W32(c.esp + 0x48u, c.edx);  // 00657225 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 00657229 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 0065722C push 0x01
    W32(c.esp + 0x50u, c.eax);  // 0065722E mov [esp+0x50], eax
    c.eax = R32(c.ecx + 0x854u);  // 00657232 mov eax, [ecx+0x854]
    c.edx = c.esp + 0x54u;  // 00657238 lea edx, [esp+0x54]
    Push(c, c.edx);  // 0065723C push edx
    c.ecx = c.esp + 0x4Cu;  // 0065723D lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00657241 push ecx
    Push(c, c.eax);  // 00657242 push eax
    CallAt(c, R32(0x9226F8u), 0x00657249);  // 00657243 call [0x009226F8]
    c.edx = R32(0x921F04u);  // 00657249 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 0065724F mov eax, [edx+0x960]
    Push(c, c.eax);  // 00657255 push eax
    CallAt(c, R32(0x92250Cu), 0x0065725C);  // 00657256 call [0x0092250C]
    c.esp = c.esp + 0x24u;  // 0065725C add esp, 0x24
    Push(c, 0x812D9Cu);  // 0065725F push 0x812D9C
    c.ecx = c.esp + 0x14u;  // 00657264 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065726D);  // 00657268 call 0x0011EB50
    Push(c, c.ebp);  // 0065726D push ebp
    Push(c, c.ebp);  // 0065726E push ebp
    Push(c, c.ebp);  // 0065726F push ebp
    c.eax = c.esp + 0x1Cu;  // 00657270 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00657274 push 0xD786B4C
    Push(c, c.eax);  // 00657279 push eax
    W32(c.esp + 0x80u, 0x13u);  // 0065727A mov dword ptr [esp+0x80], 0x13
    CallAt(c, R32(0x9221C4u), 0x0065728B);  // 00657285 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0065728B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0065728E lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00657292 mov esi, eax
    W32(c.esp + 0x6Cu, c.edi);  // 00657294 mov [esp+0x6C], edi
    CallAt(c, 0x0011D640, 0x0065729D);  // 00657298 call 0x0011D640
    c.ecx = c.esp + 0x58u;  // 0065729D lea ecx, [esp+0x58]
    Push(c, c.esi);  // 006572A1 push esi
    Push(c, c.ecx);  // 006572A2 push ecx
    CallAt(c, R32(0x922BA0u), 0x006572A9);  // 006572A3 call [0x00922BA0]
    c.edx = R32(c.eax);  // 006572A9 mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 006572AB mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 006572AF mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 006572B2 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 006572B6 mov edx, [eax+0x08]
    c.eax = c.esp + 0x54u;  // 006572B9 lea eax, [esp+0x54]
    Push(c, c.esi);  // 006572BD push esi
    Push(c, c.eax);  // 006572BE push eax
    W32(c.esp + 0x58u, c.edx);  // 006572BF mov [esp+0x58], edx
    CallAt(c, R32(0x922B20u), 0x006572C9);  // 006572C3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006572C9 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 006572CB mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 006572CF mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 006572D2 mov ecx, [0x00921F04]
    W32(c.esp + 0x48u, c.edx);  // 006572D8 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 006572DC mov eax, [eax+0x08]
    Push(c, 0x1u);  // 006572DF push 0x01
    W32(c.esp + 0x50u, c.eax);  // 006572E1 mov [esp+0x50], eax
    c.eax = R32(c.ecx + 0x960u);  // 006572E5 mov eax, [ecx+0x960]
    c.edx = c.esp + 0x54u;  // 006572EB lea edx, [esp+0x54]
    Push(c, c.edx);  // 006572EF push edx
    c.ecx = c.esp + 0x4Cu;  // 006572F0 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 006572F4 push ecx
    Push(c, c.eax);  // 006572F5 push eax
    CallAt(c, R32(0x9226F8u), 0x006572FC);  // 006572F6 call [0x009226F8]
    c.edx = R32(0x921F04u);  // 006572FC mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 00657302 mov eax, [edx+0x95C]
    Push(c, c.eax);  // 00657308 push eax
    CallAt(c, R32(0x92250Cu), 0x0065730F);  // 00657309 call [0x0092250C]
    c.esp = c.esp + 0x24u;  // 0065730F add esp, 0x24
    Push(c, 0x812D80u);  // 00657312 push 0x812D80
    c.ecx = c.esp + 0x14u;  // 00657317 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00657320);  // 0065731B call 0x0011EB50
    Push(c, c.ebp);  // 00657320 push ebp
    Push(c, c.ebp);  // 00657321 push ebp
    Push(c, c.ebp);  // 00657322 push ebp
    c.eax = c.esp + 0x1Cu;  // 00657323 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00657327 push 0xD786B4C
    Push(c, c.eax);  // 0065732C push eax
    W32(c.esp + 0x80u, 0x14u);  // 0065732D mov dword ptr [esp+0x80], 0x14
    CallAt(c, R32(0x9221C4u), 0x0065733E);  // 00657338 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0065733E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00657341 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00657345 mov esi, eax
    W32(c.esp + 0x6Cu, c.edi);  // 00657347 mov [esp+0x6C], edi
    CallAt(c, 0x0011D640, 0x00657350);  // 0065734B call 0x0011D640
    c.ecx = c.esp + 0x58u;  // 00657350 lea ecx, [esp+0x58]
    Push(c, c.esi);  // 00657354 push esi
    Push(c, c.ecx);  // 00657355 push ecx
    CallAt(c, R32(0x922BA0u), 0x0065735C);  // 00657356 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0065735C mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 0065735E mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 00657362 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 00657365 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00657369 mov edx, [eax+0x08]
    c.eax = c.esp + 0x54u;  // 0065736C lea eax, [esp+0x54]
    Push(c, c.esi);  // 00657370 push esi
    Push(c, c.eax);  // 00657371 push eax
    W32(c.esp + 0x58u, c.edx);  // 00657372 mov [esp+0x58], edx
    CallAt(c, R32(0x922B20u), 0x0065737C);  // 00657376 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0065737C mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 0065737E mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 00657382 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 00657385 mov ecx, [0x00921F04]
    W32(c.esp + 0x48u, c.edx);  // 0065738B mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 0065738F mov eax, [eax+0x08]
    Push(c, 0x1u);  // 00657392 push 0x01
    W32(c.esp + 0x50u, c.eax);  // 00657394 mov [esp+0x50], eax
    c.eax = R32(c.ecx + 0x95Cu);  // 00657398 mov eax, [ecx+0x95C]
    c.edx = c.esp + 0x54u;  // 0065739E lea edx, [esp+0x54]
    Push(c, c.edx);  // 006573A2 push edx
    c.ecx = c.esp + 0x4Cu;  // 006573A3 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 006573A7 push ecx
    Push(c, c.eax);  // 006573A8 push eax
    CallAt(c, R32(0x9226F8u), 0x006573AF);  // 006573A9 call [0x009226F8]
    c.edx = R32(0x921F04u);  // 006573AF mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x8B8u);  // 006573B5 mov eax, [edx+0x8B8]
    Push(c, c.eax);  // 006573BB push eax
    CallAt(c, R32(0x92250Cu), 0x006573C2);  // 006573BC call [0x0092250C]
    c.esp = c.esp + 0x24u;  // 006573C2 add esp, 0x24
    Push(c, 0x812D64u);  // 006573C5 push 0x812D64
    c.ecx = c.esp + 0x14u;  // 006573CA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006573D3);  // 006573CE call 0x0011EB50
    Push(c, c.ebp);  // 006573D3 push ebp
    Push(c, c.ebp);  // 006573D4 push ebp
    Push(c, c.ebp);  // 006573D5 push ebp
    c.eax = c.esp + 0x1Cu;  // 006573D6 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006573DA push 0xD786B4C
    Push(c, c.eax);  // 006573DF push eax
    W32(c.esp + 0x80u, 0x15u);  // 006573E0 mov dword ptr [esp+0x80], 0x15
    CallAt(c, R32(0x9221C4u), 0x006573F1);  // 006573EB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006573F1 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006573F4 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006573F8 mov esi, eax
    W32(c.esp + 0x6Cu, c.edi);  // 006573FA mov [esp+0x6C], edi
    CallAt(c, 0x0011D640, 0x00657403);  // 006573FE call 0x0011D640
    c.ecx = c.esp + 0x58u;  // 00657403 lea ecx, [esp+0x58]
    Push(c, c.esi);  // 00657407 push esi
    Push(c, c.ecx);  // 00657408 push ecx
    CallAt(c, R32(0x922BA0u), 0x0065740F);  // 00657409 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0065740F mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 00657411 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 00657415 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 00657418 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0065741C mov edx, [eax+0x08]
    c.eax = c.esp + 0x54u;  // 0065741F lea eax, [esp+0x54]
    Push(c, c.esi);  // 00657423 push esi
    Push(c, c.eax);  // 00657424 push eax
    W32(c.esp + 0x58u, c.edx);  // 00657425 mov [esp+0x58], edx
    CallAt(c, R32(0x922B20u), 0x0065742F);  // 00657429 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0065742F mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 00657431 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 00657435 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 00657438 mov ecx, [0x00921F04]
    W32(c.esp + 0x48u, c.edx);  // 0065743E mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 00657442 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 00657445 push 0x01
    W32(c.esp + 0x50u, c.eax);  // 00657447 mov [esp+0x50], eax
    c.eax = R32(c.ecx + 0x8B8u);  // 0065744B mov eax, [ecx+0x8B8]
    c.edx = c.esp + 0x54u;  // 00657451 lea edx, [esp+0x54]
    Push(c, c.edx);  // 00657455 push edx
    c.ecx = c.esp + 0x4Cu;  // 00657456 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0065745A push ecx
    Push(c, c.eax);  // 0065745B push eax
    CallAt(c, R32(0x9226F8u), 0x00657462);  // 0065745C call [0x009226F8]
    c.esp = c.esp + 0x20u;  // 00657462 add esp, 0x20
    Push(c, 0x8129E0u);  // 00657465 push 0x8129E0
    c.ecx = c.esp + 0x14u;  // 0065746A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00657473);  // 0065746E call 0x0011EB50
    Push(c, c.ebp);  // 00657473 push ebp
    Push(c, c.ebp);  // 00657474 push ebp
    Push(c, c.ebp);  // 00657475 push ebp
    c.edx = c.esp + 0x1Cu;  // 00657476 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0065747A push 0xD786B4C
    Push(c, c.edx);  // 0065747F push edx
    W32(c.esp + 0x80u, 0x16u);  // 00657480 mov dword ptr [esp+0x80], 0x16
    CallAt(c, R32(0x9221C4u), 0x00657491);  // 0065748B call [0x009221C4]
    Push(c, c.eax);  // 00657491 push eax
    CallAt(c, R32(0x922570u), 0x00657498);  // 00657492 call [0x00922570]
    c.esp = c.esp + 0x18u;  // 00657498 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0065749B lea ecx, [esp+0x10]
    W32(c.esp + 0x6Cu, c.edi);  // 0065749F mov [esp+0x6C], edi
    CallAt(c, 0x0011D640, 0x006574A8);  // 006574A3 call 0x0011D640
    Push(c, 0x812ACCu);  // 006574A8 push 0x812ACC
    c.ecx = c.esp + 0x14u;  // 006574AD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006574B6);  // 006574B1 call 0x0011EB50
    Push(c, c.ebp);  // 006574B6 push ebp
    Push(c, c.ebp);  // 006574B7 push ebp
    Push(c, c.ebp);  // 006574B8 push ebp
    c.eax = c.esp + 0x1Cu;  // 006574B9 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006574BD push 0xD786B4C
    Push(c, c.eax);  // 006574C2 push eax
    W32(c.esp + 0x80u, 0x17u);  // 006574C3 mov dword ptr [esp+0x80], 0x17
    CallAt(c, R32(0x9221C4u), 0x006574D4);  // 006574CE call [0x009221C4]
    Push(c, c.eax);  // 006574D4 push eax
    CallAt(c, R32(0x922540u), 0x006574DB);  // 006574D5 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 006574DB add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 006574DE lea ecx, [esp+0x10]
    W32(c.esp + 0x6Cu, c.edi);  // 006574E2 mov [esp+0x6C], edi
    CallAt(c, 0x0011D640, 0x006574EB);  // 006574E6 call 0x0011D640
    Push(c, 0x8129E0u);  // 006574EB push 0x8129E0
    c.ecx = c.esp + 0x14u;  // 006574F0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006574F9);  // 006574F4 call 0x0011EB50
    Push(c, c.ebp);  // 006574F9 push ebp
    Push(c, c.ebp);  // 006574FA push ebp
    Push(c, c.ebp);  // 006574FB push ebp
    c.ecx = c.esp + 0x1Cu;  // 006574FC lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00657500 push 0xD786B4C
    Push(c, c.ecx);  // 00657505 push ecx
    W32(c.esp + 0x80u, 0x18u);  // 00657506 mov dword ptr [esp+0x80], 0x18
    CallAt(c, R32(0x9221C4u), 0x00657517);  // 00657511 call [0x009221C4]
    Push(c, 0x3DCCCCCDu);  // 00657517 push 0x3DCCCCCD
    Push(c, 0x3DCCCCCDu);  // 0065751C push 0x3DCCCCCD
    Push(c, 0x3F000000u);  // 00657521 push 0x3F000000
    Push(c, 0xC2B40000u);  // 00657526 push 0xC2B40000
    Push(c, c.eax);  // 0065752B push eax
    CallAt(c, R32(0x9227B0u), 0x00657532);  // 0065752C call [0x009227B0]
    c.esp = c.esp + 0x28u;  // 00657532 add esp, 0x28
    W32(c.esp + 0x6Cu, c.edi);  // 00657535 mov [esp+0x6C], edi
    c.ecx = c.esp + 0x10u;  // 00657539 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x00657542);  // 0065753D call 0x0011D640
    Push(c, 0x8129E0u);  // 00657542 push 0x8129E0
    c.ecx = c.esp + 0x14u;  // 00657547 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00657550);  // 0065754B call 0x0011EB50
    Push(c, c.ebp);  // 00657550 push ebp
    Push(c, c.ebp);  // 00657551 push ebp
    Push(c, c.ebp);  // 00657552 push ebp
    c.edx = c.esp + 0x1Cu;  // 00657553 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00657557 push 0xD786B4C
    Push(c, c.edx);  // 0065755C push edx
    W32(c.esp + 0x80u, 0x19u);  // 0065755D mov dword ptr [esp+0x80], 0x19
    CallAt(c, R32(0x9221C4u), 0x0065756E);  // 00657568 call [0x009221C4]
    Push(c, c.eax);  // 0065756E push eax
    CallAt(c, R32(0x922574u), 0x00657575);  // 0065756F call [0x00922574]
    c.esp = c.esp + 0x18u;  // 00657575 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00657578 lea ecx, [esp+0x10]
    W32(c.esp + 0x6Cu, c.edi);  // 0065757C mov [esp+0x6C], edi
    CallAt(c, 0x0011D640, 0x00657585);  // 00657580 call 0x0011D640
    W32(c.esp + 0x28u, c.ebp);  // 00657585 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 00657589 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 0065758D mov [esp+0x30], ebp
    Push(c, 0x81153Cu);  // 00657591 push 0x81153C
    c.ecx = c.esp + 0x14u;  // 00657596 lea ecx, [esp+0x14]
    W32(c.esp + 0x70u, 0x1Au);  // 0065759A mov dword ptr [esp+0x70], 0x1A
    CallAt(c, 0x0011EB50, 0x006575A7);  // 006575A2 call 0x0011EB50
    Push(c, c.ebp);  // 006575A7 push ebp
    c.ecx = c.esp + 0x2Cu;  // 006575A8 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006575AC push ecx
    c.eax = 0xD786B4Cu;  // 006575AD mov eax, 0xD786B4C
    Push(c, c.eax);  // 006575B2 push eax
    c.edx = c.esp + 0x1Cu;  // 006575B3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006575B7 push edx
    W8(c.esp + 0x7Cu, uint8_t(0x1Bu));  // 006575B8 mov byte ptr [esp+0x7C], 0x1B
    CallAt(c, 0x0011F5D0, 0x006575C2);  // 006575BD call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006575C2 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006575C5 lea ecx, [esp+0x10]
    W8(c.esp + 0x6Cu, uint8_t(0x1Au));  // 006575C9 mov byte ptr [esp+0x6C], 0x1A
    CallAt(c, 0x0011D640, 0x006575D3);  // 006575CE call 0x0011D640
    c.eax = R32(0x921F04u);  // 006575D3 mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 006575DA jz 0x006575E1
        c.eax = c.eax + 0x4u;  // 006575DC add eax, 0x04
        goto loc_006575E3;  // 006575DF jmp 0x006575E3
    }
    c.eax = 0u;  // 006575E1 xor eax, eax
loc_006575E3:
    c.ecx = c.esp + 0x18u;  // 006575E3 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006575E7 push ecx
    c.edx = c.esp + 0x18u;  // 006575E8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006575EC push edx
    c.edx = R32(c.eax);  // 006575ED mov edx, [eax]
    c.ecx = c.esp + 0x30u;  // 006575EF lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006575F3 push ecx
    Push(c, c.ecx);  // 006575F4 push ecx
    c.ecx = c.esp;  // 006575F5 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 006575F7 mov [esp+0x20], esp
    Push(c, 0x170A90u);  // 006575FB push 0x170A90
    Push(c, c.ebp);  // 00657600 push ebp
    Push(c, c.ebp);  // 00657601 push ebp
    Push(c, c.ebp);  // 00657602 push ebp
    Push(c, c.ebp);  // 00657603 push ebp
    W32(c.esp + 0x3Cu, 0x5ADF6764u);  // 00657604 mov dword ptr [esp+0x3C], 0x5ADF6764
    W32(c.esp + 0x38u, 0xEC0FCFFBu);  // 0065760C mov dword ptr [esp+0x38], 0xEC0FCFFB
    W32(c.ecx, c.edx);  // 00657614 mov [ecx], edx
    CallAt(c, 0x0045DEF0, 0x0065761B);  // 00657616 call 0x0045DEF0
    c.eax = R32(0x921F04u);  // 0065761B mov eax, [0x00921F04]
    c.esp = c.esp + 0x24u;  // 00657620 add esp, 0x24
    if (c.eax != c.ebp) {  // 00657625 jz 0x0065762C
        c.eax = c.eax + 0x4u;  // 00657627 add eax, 0x04
        goto loc_0065762E;  // 0065762A jmp 0x0065762E
    }
    c.eax = 0u;  // 0065762C xor eax, eax
loc_0065762E:
    c.esi = R32(c.eax);  // 0065762E mov esi, [eax]
    Push(c, 0xCu);  // 00657630 push 0x0C
    CallAt(c, R32(0x922928u), 0x00657638);  // 00657632 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00657638 add esp, 0x04
    if (c.eax != c.ebp) {  // 0065763D jz 0x00657651
        W32(c.eax, 0x7F5BA0u);  // 0065763F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x622E20u);  // 00657645 mov dword ptr [eax+0x04], 0x622E20
        W32(c.eax + 0x8u, c.esi);  // 0065764C mov [eax+0x08], esi
        goto loc_00657653;  // 0065764F jmp 0x00657653
    }
    c.eax = 0u;  // 00657651 xor eax, eax
loc_00657653:
    Push(c, c.ebp);  // 00657653 push ebp
    Push(c, c.eax);  // 00657654 push eax
    Push(c, c.esi);  // 00657655 push esi
    Push(c, c.ebp);  // 00657656 push ebp
    Push(c, c.ebp);  // 00657657 push ebp
    Push(c, c.ebp);  // 00657658 push ebp
    CallAt(c, R32(0x92216Cu), 0x0065765F);  // 00657659 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0065765F mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00657664 add esp, 0x18
    if (c.eax != c.ebp) {  // 00657669 jz 0x00657670
        c.eax = c.eax + 0x4u;  // 0065766B add eax, 0x04
        goto loc_00657672;  // 0065766E jmp 0x00657672
    }
    c.eax = 0u;  // 00657670 xor eax, eax
loc_00657672:
    c.esi = R32(c.eax);  // 00657672 mov esi, [eax]
    Push(c, 0xCu);  // 00657674 push 0x0C
    CallAt(c, R32(0x922928u), 0x0065767C);  // 00657676 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065767C add esp, 0x04
    if (c.eax != c.ebp) {  // 00657681 jz 0x00657695
        W32(c.eax, 0x7F5BA0u);  // 00657683 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x64A9A0u);  // 00657689 mov dword ptr [eax+0x04], 0x64A9A0
        W32(c.eax + 0x8u, c.esi);  // 00657690 mov [eax+0x08], esi
        goto loc_00657697;  // 00657693 jmp 0x00657697
    }
    c.eax = 0u;  // 00657695 xor eax, eax
loc_00657697:
    Push(c, c.ebp);  // 00657697 push ebp
    Push(c, c.eax);  // 00657698 push eax
    Push(c, c.esi);  // 00657699 push esi
    Push(c, c.ebp);  // 0065769A push ebp
    Push(c, c.ebp);  // 0065769B push ebp
    Push(c, c.ebp);  // 0065769C push ebp
    CallAt(c, R32(0x92216Cu), 0x006576A3);  // 0065769D call [0x0092216C]
    c.eax = R32(0x921F04u);  // 006576A3 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 006576A8 add esp, 0x18
    if (c.eax != c.ebp) {  // 006576AD jz 0x006576B4
        c.eax = c.eax + 0x4u;  // 006576AF add eax, 0x04
        goto loc_006576B6;  // 006576B2 jmp 0x006576B6
    }
    c.eax = 0u;  // 006576B4 xor eax, eax
loc_006576B6:
    c.esi = R32(c.eax);  // 006576B6 mov esi, [eax]
    Push(c, 0xCu);  // 006576B8 push 0x0C
    CallAt(c, R32(0x922928u), 0x006576C0);  // 006576BA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006576C0 add esp, 0x04
    if (c.eax != c.ebp) {  // 006576C5 jz 0x006576D9
        W32(c.eax, 0x7F5BA0u);  // 006576C7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6163B0u);  // 006576CD mov dword ptr [eax+0x04], 0x6163B0
        W32(c.eax + 0x8u, c.esi);  // 006576D4 mov [eax+0x08], esi
        goto loc_006576DB;  // 006576D7 jmp 0x006576DB
    }
    c.eax = 0u;  // 006576D9 xor eax, eax
loc_006576DB:
    Push(c, c.ebp);  // 006576DB push ebp
    Push(c, c.eax);  // 006576DC push eax
    Push(c, c.esi);  // 006576DD push esi
    Push(c, c.ebp);  // 006576DE push ebp
    Push(c, c.ebp);  // 006576DF push ebp
    Push(c, c.ebp);  // 006576E0 push ebp
    CallAt(c, R32(0x92216Cu), 0x006576E7);  // 006576E1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006576E7 add esp, 0x18
    Push(c, 0x82DDA8u);  // 006576EA push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 006576EF lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006576F8);  // 006576F3 call 0x0011EB50
    SetLow8(c.ebx, 0x1Cu);  // 006576F8 mov bl, 0x1C
    Push(c, 0x80E118u);  // 006576FA push 0x80E118
    c.ecx = c.esp + 0x18u;  // 006576FF lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 00657703 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011EB50, 0x0065770C);  // 00657707 call 0x0011EB50
    Push(c, c.ebp);  // 0065770C push ebp
    Push(c, c.ebp);  // 0065770D push ebp
    c.eax = c.esp + 0x20u;  // 0065770E lea eax, [esp+0x20]
    Push(c, c.eax);  // 00657712 push eax
    c.ecx = c.esp + 0x20u;  // 00657713 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00657717 push ecx
    W8(c.esp + 0x7Cu, uint8_t(0x1Du));  // 00657718 mov byte ptr [esp+0x7C], 0x1D
    CallAt(c, R32(0x9221CCu), 0x00657723);  // 0065771D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00657723 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x10u, c.eax);  // 00657728 mov [esp+0x10], eax
    if (ua == ub) {  // 0065772C jnz 0x00657732
        W32(c.esp + 0x10u, c.ebp);  // 0065772E mov [esp+0x10], ebp
    }
    c.edx = R32(0x921F04u);  // 00657732 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 00657738 mov eax, [edx+0x854]
    c.ecx = c.esp + 0x10u;  // 0065773E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00657742 push ecx
    Push(c, c.eax);  // 00657743 push eax
    CallAt(c, R32(0x922688u), 0x0065774A);  // 00657744 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0065774A add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0065774D lea ecx, [esp+0x14]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 00657751 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x0065775A);  // 00657755 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0065775A lea ecx, [esp+0x18]
    W8(c.esp + 0x6Cu, uint8_t(0x1Au));  // 0065775E mov byte ptr [esp+0x6C], 0x1A
    CallAt(c, 0x0011D640, 0x00657768);  // 00657763 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00657768 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0065776D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00657776);  // 00657771 call 0x0011EB50
    SetLow8(c.ebx, 0x1Eu);  // 00657776 mov bl, 0x1E
    Push(c, 0x812A5Cu);  // 00657778 push 0x812A5C
    c.ecx = c.esp + 0x18u;  // 0065777D lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 00657781 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011EB50, 0x0065778A);  // 00657785 call 0x0011EB50
    Push(c, c.ebp);  // 0065778A push ebp
    Push(c, c.ebp);  // 0065778B push ebp
    c.edx = c.esp + 0x18u;  // 0065778C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00657790 push edx
    c.eax = c.esp + 0x20u;  // 00657791 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00657795 push eax
    W8(c.esp + 0x7Cu, uint8_t(0x1Fu));  // 00657796 mov byte ptr [esp+0x7C], 0x1F
    CallAt(c, R32(0x9221CCu), 0x006577A1);  // 0065779B call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006577A1 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 006577A6 mov [esp+0x18], eax
    if (ua == ub) {  // 006577AA jnz 0x006577B0
        W32(c.esp + 0x18u, c.ebp);  // 006577AC mov [esp+0x18], ebp
    }
    c.ecx = R32(0x921F04u);  // 006577B0 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x960u);  // 006577B6 mov eax, [ecx+0x960]
    c.edx = c.esp + 0x18u;  // 006577BC lea edx, [esp+0x18]
    Push(c, c.edx);  // 006577C0 push edx
    Push(c, c.eax);  // 006577C1 push eax
    CallAt(c, R32(0x922688u), 0x006577C8);  // 006577C2 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006577C8 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 006577CB lea ecx, [esp+0x14]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 006577CF mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x006577D8);  // 006577D3 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006577D8 lea ecx, [esp+0x10]
    W8(c.esp + 0x6Cu, uint8_t(0x1Au));  // 006577DC mov byte ptr [esp+0x6C], 0x1A
    CallAt(c, 0x0011D640, 0x006577E6);  // 006577E1 call 0x0011D640
    Push(c, 0x82DDA8u);  // 006577E6 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006577EB lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006577F4);  // 006577EF call 0x0011EB50
    SetLow8(c.ebx, 0x20u);  // 006577F4 mov bl, 0x20
    Push(c, 0x80E0ECu);  // 006577F6 push 0x80E0EC
    c.ecx = c.esp + 0x1Cu;  // 006577FB lea ecx, [esp+0x1C]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 006577FF mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011EB50, 0x00657808);  // 00657803 call 0x0011EB50
    Push(c, 0x0u);  // 00657808 push 0x00
    Push(c, 0x0u);  // 0065780A push 0x00
    c.eax = c.esp + 0x1Cu;  // 0065780C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00657810 push eax
    c.ecx = c.esp + 0x24u;  // 00657811 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00657815 push ecx
    W8(c.esp + 0x7Cu, uint8_t(0x21u));  // 00657816 mov byte ptr [esp+0x7C], 0x21
    CallAt(c, R32(0x9221CCu), 0x00657821);  // 0065781B call [0x009221CC]
    c.ebp = c.eax;  // 00657821 mov ebp, eax
    c.esp = c.esp + 0x10u;  // 00657823 add esp, 0x10
    if (c.ebp == c.edi) {  // 00657828 jnz 0x0065782C
        c.ebp = 0u;  // 0065782A xor ebp, ebp
    }
    c.ecx = c.esp + 0x18u;  // 0065782C lea ecx, [esp+0x18]
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 00657830 mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011D640, 0x00657839);  // 00657834 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00657839 lea ecx, [esp+0x14]
    W8(c.esp + 0x6Cu, uint8_t(0x1Au));  // 0065783D mov byte ptr [esp+0x6C], 0x1A
    CallAt(c, 0x0011D640, 0x00657847);  // 00657842 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00657847 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0065784E jz 0x00657855
        c.eax = c.eax + 0x4u;  // 00657850 add eax, 0x04
        goto loc_00657857;  // 00657853 jmp 0x00657857
    }
    c.eax = 0u;  // 00657855 xor eax, eax
loc_00657857:
    c.esi = R32(c.eax);  // 00657857 mov esi, [eax]
    Push(c, 0x10u);  // 00657859 push 0x10
    CallAt(c, R32(0x922928u), 0x00657861);  // 0065785B call [0x00922928]
    c.ebx = 0u;  // 00657861 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 00657863 add esp, 0x04
    if (c.eax != c.ebx) {  // 00657868 jz 0x0065787F
        W32(c.eax, 0x7F4AACu);  // 0065786A mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x64EC40u);  // 00657870 mov dword ptr [eax+0x04], 0x64EC40
        W32(c.eax + 0x8u, c.esi);  // 00657877 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 0065787A mov [eax+0x0C], ebp
        goto loc_00657881;  // 0065787D jmp 0x00657881
    }
    c.eax = 0u;  // 0065787F xor eax, eax
loc_00657881:
    Push(c, c.ebx);  // 00657881 push ebx
    Push(c, c.eax);  // 00657882 push eax
    Push(c, c.esi);  // 00657883 push esi
    Push(c, c.ebx);  // 00657884 push ebx
    Push(c, c.ebx);  // 00657885 push ebx
    Push(c, c.ebx);  // 00657886 push ebx
    CallAt(c, R32(0x92216Cu), 0x0065788D);  // 00657887 call [0x0092216C]
    c.edx = R32(0x921F04u);  // 0065788D mov edx, [0x00921F04]
    W8(c.edx + 0x260u, uint8_t(0x0u));  // 00657893 mov byte ptr [edx+0x260], 0x00
    c.esp = c.esp + 0x18u;  // 0065789A add esp, 0x18
    W32(c.esp + 0x1Cu, c.ebx);  // 0065789D mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 006578A1 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006578A5 mov [esp+0x24], ebx
    Push(c, 0x810720u);  // 006578A9 push 0x810720
    c.ecx = c.esp + 0x1Cu;  // 006578AE lea ecx, [esp+0x1C]
    W8(c.esp + 0x70u, uint8_t(0x22u));  // 006578B2 mov byte ptr [esp+0x70], 0x22
    CallAt(c, 0x0011EB50, 0x006578BC);  // 006578B7 call 0x0011EB50
    Push(c, c.ebx);  // 006578BC push ebx
    c.ecx = c.esp + 0x20u;  // 006578BD lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006578C1 push ecx
    c.eax = 0xD786B4Cu;  // 006578C2 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006578C7 push eax
    c.edx = c.esp + 0x24u;  // 006578C8 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006578CC push edx
    W8(c.esp + 0x7Cu, uint8_t(0x23u));  // 006578CD mov byte ptr [esp+0x7C], 0x23
    CallAt(c, 0x0011F5D0, 0x006578D7);  // 006578D2 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006578D7 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 006578DA lea ecx, [esp+0x18]
    W8(c.esp + 0x6Cu, uint8_t(0x22u));  // 006578DE mov byte ptr [esp+0x6C], 0x22
    CallAt(c, 0x0011D640, 0x006578E8);  // 006578E3 call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 006578E8 mov eax, [esp+0x24]
    c.ecx = 0u;  // 006578EC xor ecx, ecx
    c.esi = 0u;  // 006578EE xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 006578F2 setnle cl
    if (c.ecx == c.ebx) goto loc_00657941;  // 006578F7 jz 0x00657941
    // 006578F9 lea esp, [esp] (filler)
loc_00657900:
    if (c.esi < c.eax) {  // 00657902 jnb 0x0065790D
        c.eax = R32(c.esp + 0x1Cu);  // 00657904 mov eax, [esp+0x1C]
        c.eax = c.eax + c.esi * 4;  // 00657908 lea eax, [eax+esi*4]
        goto loc_00657925;  // 0065790B jmp 0x00657925
    }
    c.eax = c.esi + 0x1u;  // 0065790D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00657910 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00657913 push ecx
    Push(c, c.eax);  // 00657914 push eax
    c.ecx = c.esp + 0x24u;  // 00657915 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0065791E);  // 00657919 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 0065791E mov edx, [esp+0x1C]
    c.eax = c.edx + c.esi * 4;  // 00657922 lea eax, [edx+esi*4]
loc_00657925:
    c.eax = R32(c.eax);  // 00657925 mov eax, [eax]
    Push(c, c.eax);  // 00657927 push eax
    CallAt(c, R32(0x922540u), 0x0065792E);  // 00657928 call [0x00922540]
    c.eax = R32(c.esp + 0x28u);  // 0065792E mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 00657932 add esp, 0x04
    c.esi = c.esi + 1u;  // 00657935 inc esi
    c.ecx = 0u;  // 00657936 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0065793A setl cl
    if (c.ecx != c.ebx) goto loc_00657900;  // 0065793F jnz 0x00657900
loc_00657941:
    Push(c, 0x8106D4u);  // 00657941 push 0x8106D4
    c.ecx = c.esp + 0x1Cu;  // 00657946 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0065794F);  // 0065794A call 0x0011EB50
    Push(c, c.ebx);  // 0065794F push ebx
    c.ecx = c.esp + 0x20u;  // 00657950 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00657954 push ecx
    c.eax = 0xD786B4Cu;  // 00657955 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0065795A push eax
    c.edx = c.esp + 0x24u;  // 0065795B lea edx, [esp+0x24]
    Push(c, c.edx);  // 0065795F push edx
    W8(c.esp + 0x7Cu, uint8_t(0x24u));  // 00657960 mov byte ptr [esp+0x7C], 0x24
    CallAt(c, 0x0011F5D0, 0x0065796A);  // 00657965 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0065796A add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0065796D lea ecx, [esp+0x18]
    W8(c.esp + 0x6Cu, uint8_t(0x22u));  // 00657971 mov byte ptr [esp+0x6C], 0x22
    CallAt(c, 0x0011D640, 0x0065797B);  // 00657976 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 0065797B mov ecx, [esp+0x24]
    c.eax = 0u;  // 0065797F xor eax, eax
    c.esi = 0u;  // 00657981 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00657985 setnle al
    if (c.eax == c.ebx) goto loc_006579D1;  // 0065798A jz 0x006579D1
    // 0065798C lea esp, [esp] (filler)
loc_00657990:
    if (c.esi < c.ecx) {  // 00657992 jnb 0x0065799D
        c.eax = R32(c.esp + 0x1Cu);  // 00657994 mov eax, [esp+0x1C]
        c.eax = c.eax + c.esi * 4;  // 00657998 lea eax, [eax+esi*4]
        goto loc_006579B5;  // 0065799B jmp 0x006579B5
    }
    c.eax = c.esi + 0x1u;  // 0065799D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006579A0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006579A3 push ecx
    Push(c, c.eax);  // 006579A4 push eax
    c.ecx = c.esp + 0x24u;  // 006579A5 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006579AE);  // 006579A9 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 006579AE mov edx, [esp+0x1C]
    c.eax = c.edx + c.esi * 4;  // 006579B2 lea eax, [edx+esi*4]
loc_006579B5:
    c.eax = R32(c.eax);  // 006579B5 mov eax, [eax]
    Push(c, c.eax);  // 006579B7 push eax
    CallAt(c, R32(0x922540u), 0x006579BE);  // 006579B8 call [0x00922540]
    c.ecx = R32(c.esp + 0x28u);  // 006579BE mov ecx, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 006579C2 add esp, 0x04
    c.esi = c.esi + 1u;  // 006579C5 inc esi
    c.eax = 0u;  // 006579C6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006579CA setl al
    if (c.eax != c.ebx) goto loc_00657990;  // 006579CF jnz 0x00657990
loc_006579D1:
    Push(c, 0x8106A8u);  // 006579D1 push 0x8106A8
    c.ecx = c.esp + 0x1Cu;  // 006579D6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006579DF);  // 006579DA call 0x0011EB50
    Push(c, c.ebx);  // 006579DF push ebx
    c.ecx = c.esp + 0x20u;  // 006579E0 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006579E4 push ecx
    c.eax = 0xD786B4Cu;  // 006579E5 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006579EA push eax
    c.edx = c.esp + 0x24u;  // 006579EB lea edx, [esp+0x24]
    Push(c, c.edx);  // 006579EF push edx
    W8(c.esp + 0x7Cu, uint8_t(0x25u));  // 006579F0 mov byte ptr [esp+0x7C], 0x25
    CallAt(c, 0x0011F5D0, 0x006579FA);  // 006579F5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006579FA add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 006579FD lea ecx, [esp+0x18]
    W8(c.esp + 0x6Cu, uint8_t(0x22u));  // 00657A01 mov byte ptr [esp+0x6C], 0x22
    CallAt(c, 0x0011D640, 0x00657A0B);  // 00657A06 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 00657A0B mov ecx, [esp+0x24]
    c.eax = 0u;  // 00657A0F xor eax, eax
    c.esi = 0u;  // 00657A11 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00657A15 setnle al
    if (c.eax == c.ebx) goto loc_00657A61;  // 00657A1A jz 0x00657A61
    // 00657A1C lea esp, [esp] (filler)
loc_00657A20:
    if (c.esi < c.ecx) {  // 00657A22 jnb 0x00657A2D
        c.eax = R32(c.esp + 0x1Cu);  // 00657A24 mov eax, [esp+0x1C]
        c.eax = c.eax + c.esi * 4;  // 00657A28 lea eax, [eax+esi*4]
        goto loc_00657A45;  // 00657A2B jmp 0x00657A45
    }
    c.eax = c.esi + 0x1u;  // 00657A2D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00657A30 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00657A33 push ecx
    Push(c, c.eax);  // 00657A34 push eax
    c.ecx = c.esp + 0x24u;  // 00657A35 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00657A3E);  // 00657A39 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 00657A3E mov edx, [esp+0x1C]
    c.eax = c.edx + c.esi * 4;  // 00657A42 lea eax, [edx+esi*4]
loc_00657A45:
    c.eax = R32(c.eax);  // 00657A45 mov eax, [eax]
    Push(c, c.eax);  // 00657A47 push eax
    CallAt(c, R32(0x922540u), 0x00657A4E);  // 00657A48 call [0x00922540]
    c.ecx = R32(c.esp + 0x28u);  // 00657A4E mov ecx, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 00657A52 add esp, 0x04
    c.esi = c.esi + 1u;  // 00657A55 inc esi
    c.eax = 0u;  // 00657A56 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00657A5A setl al
    if (c.eax != c.ebx) goto loc_00657A20;  // 00657A5F jnz 0x00657A20
loc_00657A61:
    Push(c, 0x81065Cu);  // 00657A61 push 0x81065C
    c.ecx = c.esp + 0x1Cu;  // 00657A66 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00657A6F);  // 00657A6A call 0x0011EB50
    Push(c, c.ebx);  // 00657A6F push ebx
    c.ecx = c.esp + 0x20u;  // 00657A70 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00657A74 push ecx
    c.eax = 0xD786B4Cu;  // 00657A75 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00657A7A push eax
    c.edx = c.esp + 0x24u;  // 00657A7B lea edx, [esp+0x24]
    Push(c, c.edx);  // 00657A7F push edx
    W8(c.esp + 0x7Cu, uint8_t(0x26u));  // 00657A80 mov byte ptr [esp+0x7C], 0x26
    CallAt(c, 0x0011F5D0, 0x00657A8A);  // 00657A85 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00657A8A add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00657A8D lea ecx, [esp+0x18]
    W8(c.esp + 0x6Cu, uint8_t(0x22u));  // 00657A91 mov byte ptr [esp+0x6C], 0x22
    CallAt(c, 0x0011D640, 0x00657A9B);  // 00657A96 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 00657A9B mov ecx, [esp+0x24]
    c.eax = 0u;  // 00657A9F xor eax, eax
    c.esi = 0u;  // 00657AA1 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00657AA5 setnle al
    if (c.eax == c.ebx) goto loc_00657AF1;  // 00657AAA jz 0x00657AF1
    // 00657AAC lea esp, [esp] (filler)
loc_00657AB0:
    if (c.esi < c.ecx) {  // 00657AB2 jnb 0x00657ABD
        c.eax = R32(c.esp + 0x1Cu);  // 00657AB4 mov eax, [esp+0x1C]
        c.eax = c.eax + c.esi * 4;  // 00657AB8 lea eax, [eax+esi*4]
        goto loc_00657AD5;  // 00657ABB jmp 0x00657AD5
    }
    c.eax = c.esi + 0x1u;  // 00657ABD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00657AC0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00657AC3 push ecx
    Push(c, c.eax);  // 00657AC4 push eax
    c.ecx = c.esp + 0x24u;  // 00657AC5 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00657ACE);  // 00657AC9 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 00657ACE mov edx, [esp+0x1C]
    c.eax = c.edx + c.esi * 4;  // 00657AD2 lea eax, [edx+esi*4]
loc_00657AD5:
    c.eax = R32(c.eax);  // 00657AD5 mov eax, [eax]
    Push(c, c.eax);  // 00657AD7 push eax
    CallAt(c, R32(0x922540u), 0x00657ADE);  // 00657AD8 call [0x00922540]
    c.ecx = R32(c.esp + 0x28u);  // 00657ADE mov ecx, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 00657AE2 add esp, 0x04
    c.esi = c.esi + 1u;  // 00657AE5 inc esi
    c.eax = 0u;  // 00657AE6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00657AEA setl al
    if (c.eax != c.ebx) goto loc_00657AB0;  // 00657AEF jnz 0x00657AB0
loc_00657AF1:
    Push(c, 0x810630u);  // 00657AF1 push 0x810630
    c.ecx = c.esp + 0x1Cu;  // 00657AF6 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00657AFF);  // 00657AFA call 0x0011EB50
    Push(c, c.ebx);  // 00657AFF push ebx
    c.ecx = c.esp + 0x20u;  // 00657B00 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00657B04 push ecx
    c.eax = 0xD786B4Cu;  // 00657B05 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00657B0A push eax
    c.edx = c.esp + 0x24u;  // 00657B0B lea edx, [esp+0x24]
    Push(c, c.edx);  // 00657B0F push edx
    W8(c.esp + 0x7Cu, uint8_t(0x27u));  // 00657B10 mov byte ptr [esp+0x7C], 0x27
    CallAt(c, 0x0011F5D0, 0x00657B1A);  // 00657B15 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00657B1A add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00657B1D lea ecx, [esp+0x18]
    W8(c.esp + 0x6Cu, uint8_t(0x22u));  // 00657B21 mov byte ptr [esp+0x6C], 0x22
    CallAt(c, 0x0011D640, 0x00657B2B);  // 00657B26 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 00657B2B mov ecx, [esp+0x24]
    c.eax = 0u;  // 00657B2F xor eax, eax
    c.esi = 0u;  // 00657B31 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00657B35 setnle al
    if (c.eax == c.ebx) goto loc_00657B81;  // 00657B3A jz 0x00657B81
    // 00657B3C lea esp, [esp] (filler)
loc_00657B40:
    if (c.esi < c.ecx) {  // 00657B42 jnb 0x00657B4D
        c.eax = R32(c.esp + 0x1Cu);  // 00657B44 mov eax, [esp+0x1C]
        c.eax = c.eax + c.esi * 4;  // 00657B48 lea eax, [eax+esi*4]
        goto loc_00657B65;  // 00657B4B jmp 0x00657B65
    }
    c.eax = c.esi + 0x1u;  // 00657B4D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00657B50 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00657B53 push ecx
    Push(c, c.eax);  // 00657B54 push eax
    c.ecx = c.esp + 0x24u;  // 00657B55 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00657B5E);  // 00657B59 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 00657B5E mov edx, [esp+0x1C]
    c.eax = c.edx + c.esi * 4;  // 00657B62 lea eax, [edx+esi*4]
loc_00657B65:
    c.eax = R32(c.eax);  // 00657B65 mov eax, [eax]
    Push(c, c.eax);  // 00657B67 push eax
    CallAt(c, R32(0x922540u), 0x00657B6E);  // 00657B68 call [0x00922540]
    c.ecx = R32(c.esp + 0x28u);  // 00657B6E mov ecx, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 00657B72 add esp, 0x04
    c.esi = c.esi + 1u;  // 00657B75 inc esi
    c.eax = 0u;  // 00657B76 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00657B7A setl al
    if (c.eax != c.ebx) goto loc_00657B40;  // 00657B7F jnz 0x00657B40
loc_00657B81:
    Push(c, 0x81061Cu);  // 00657B81 push 0x81061C
    c.ecx = c.esp + 0x1Cu;  // 00657B86 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00657B8F);  // 00657B8A call 0x0011EB50
    Push(c, c.ebx);  // 00657B8F push ebx
    c.ecx = c.esp + 0x20u;  // 00657B90 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00657B94 push ecx
    c.eax = 0xD786B4Cu;  // 00657B95 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00657B9A push eax
    c.edx = c.esp + 0x24u;  // 00657B9B lea edx, [esp+0x24]
    Push(c, c.edx);  // 00657B9F push edx
    W8(c.esp + 0x7Cu, uint8_t(0x28u));  // 00657BA0 mov byte ptr [esp+0x7C], 0x28
    CallAt(c, 0x0011F5D0, 0x00657BAA);  // 00657BA5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00657BAA add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00657BAD lea ecx, [esp+0x18]
    W8(c.esp + 0x6Cu, uint8_t(0x22u));  // 00657BB1 mov byte ptr [esp+0x6C], 0x22
    CallAt(c, 0x0011D640, 0x00657BBB);  // 00657BB6 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 00657BBB mov ecx, [esp+0x24]
    c.eax = 0u;  // 00657BBF xor eax, eax
    c.esi = 0u;  // 00657BC1 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00657BC5 setnle al
    if (c.eax == c.ebx) goto loc_00657C11;  // 00657BCA jz 0x00657C11
    // 00657BCC lea esp, [esp] (filler)
loc_00657BD0:
    if (c.esi < c.ecx) {  // 00657BD2 jnb 0x00657BDD
        c.eax = R32(c.esp + 0x1Cu);  // 00657BD4 mov eax, [esp+0x1C]
        c.eax = c.eax + c.esi * 4;  // 00657BD8 lea eax, [eax+esi*4]
        goto loc_00657BF5;  // 00657BDB jmp 0x00657BF5
    }
    c.eax = c.esi + 0x1u;  // 00657BDD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00657BE0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00657BE3 push ecx
    Push(c, c.eax);  // 00657BE4 push eax
    c.ecx = c.esp + 0x24u;  // 00657BE5 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00657BEE);  // 00657BE9 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 00657BEE mov edx, [esp+0x1C]
    c.eax = c.edx + c.esi * 4;  // 00657BF2 lea eax, [edx+esi*4]
loc_00657BF5:
    c.eax = R32(c.eax);  // 00657BF5 mov eax, [eax]
    Push(c, c.eax);  // 00657BF7 push eax
    CallAt(c, R32(0x922540u), 0x00657BFE);  // 00657BF8 call [0x00922540]
    c.ecx = R32(c.esp + 0x28u);  // 00657BFE mov ecx, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 00657C02 add esp, 0x04
    c.esi = c.esi + 1u;  // 00657C05 inc esi
    c.eax = 0u;  // 00657C06 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00657C0A setl al
    if (c.eax != c.ebx) goto loc_00657BD0;  // 00657C0F jnz 0x00657BD0
loc_00657C11:
    c.eax = R32(c.esp + 0x1Cu);  // 00657C11 mov eax, [esp+0x1C]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x6Cu, uint8_t(0x1Au));  // 00657C17 mov byte ptr [esp+0x6C], 0x1A
    if (ua != ub) {  // 00657C1C jz 0x00657C27
        Push(c, c.eax);  // 00657C1E push eax
        CallAt(c, 0x002F5E10, 0x00657C24);  // 00657C1F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00657C24 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x28u);  // 00657C27 mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x6Cu, c.edi);  // 00657C2D mov [esp+0x6C], edi
    if (ua != ub) {  // 00657C31 jz 0x00657C3C
        Push(c, c.eax);  // 00657C33 push eax
        CallAt(c, 0x002F5E10, 0x00657C39);  // 00657C34 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00657C39 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x64u);  // 00657C3C mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 00657C40 pop edi
    c.esi = Pop(c);  // 00657C41 pop esi
    c.ebp = Pop(c);  // 00657C42 pop ebp
    W32(c.fs_base, c.ecx);  // 00657C43 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00657C4A pop ebx
    c.esp = c.esp + 0x60u;  // 00657C4B add esp, 0x60
    return Ret(c);  // 00657C4E ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0060BE20) { decomp::BroLvl_piano_lupo_Ev4Walkers_WaitNotifyLoop_60BE20(ctx); }
DECOMP_FUNC(00614330) { decomp::BroLvl_piano_lupo_Event6bTalk_WaitTill_614330(ctx); }
DECOMP_FUNC(006168F0) { decomp::BroLvl_piano_lupo_Ev8HawkinsHit_WaitLoop_6168F0(ctx); }
DECOMP_FUNC(0061E880) { decomp::BroLvl_piano_lupo_Event3Wave5_WaitNotify_61E880(ctx); }
DECOMP_FUNC(0062A130) { decomp::BroLvl_piano_lupo_Ev4BridgeSpawners_WaitNotifyLoop_62A130(ctx); }
DECOMP_FUNC(0062EE70) { decomp::BroLvl_piano_lupo_WaitTillLoop_62EE70(ctx); }
DECOMP_FUNC(0062F170) { decomp::BroLvl_piano_lupo_WaitLoop_62F170(ctx); }
DECOMP_FUNC(00637A90) { decomp::BroLvl_piano_lupo__event8_init_WaitLoop_637A90(ctx); }
DECOMP_FUNC(0063B710) { decomp::BroLvl_piano_lupo_Ev3SkiptoVehicles_Wait_63B710(ctx); }
DECOMP_FUNC(0063D4A0) { decomp::BroLvl_piano_lupo__event5_falling_ruins_Wait_63D4A0(ctx); }
DECOMP_FUNC(006512B0) { decomp::BroLvl_piano_lupo_Ev8Bunkers_WaitLoop_6512B0(ctx); }
DECOMP_FUNC(006536B0) { decomp::BroLvl_piano_lupo_WaitTill_6536B0(ctx); }
DECOMP_FUNC(006564D0) { decomp::BroLvl_piano_lupo_Event8BunkerMgPods_WaitFrames_6564D0(ctx); }
