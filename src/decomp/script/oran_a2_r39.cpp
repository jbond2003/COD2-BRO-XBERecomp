// script / ORAN mission section, agent 2 round 39: oran level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_oran_SpitfireLanding (004714D0): calls the script interface's GScr_GetEntArray ("fakeplane"), the script interface's G_CreateCodNote ("spitfire_land"), Scr_WaitTill, the script interface's GScr_GetEntArray ("event6_landingsound", "event7_landingsound"), Scr_StartThread_ent_str_f_PROLOGUE ("Oran_Spit_Land"), the script interface's G_StartCodNote, Scr_WaitTill, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x7F0C2474, 0x2C152A7A, 0x279AD1FB); in an SEH frame, its script strings released
void BroLvl_oran_SpitfireLanding(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004714D0 push 0xFFFFFFFF
    Push(c, 0x33FD11u);  // 004714D2 push 0x33FD11
    c.eax = R32(c.fs_base);  // 004714D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004714DD push eax
    W32(c.fs_base, c.esp);  // 004714DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004714E5 sub esp, 0x0C
    Push(c, c.esi);  // 004714E8 push esi
    Push(c, c.edi);  // 004714E9 push edi
    Push(c, 0x7F9164u);  // 004714EA push 0x7F9164
    c.ecx = c.esp + 0xCu;  // 004714EF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004714F8);  // 004714F3 call 0x0011EB50
    Push(c, 0x0u);  // 004714F8 push 0x00
    Push(c, 0x0u);  // 004714FA push 0x00
    Push(c, 0x0u);  // 004714FC push 0x00
    c.eax = c.esp + 0x14u;  // 004714FE lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00471502 push 0xD786B4C
    Push(c, c.eax);  // 00471507 push eax
    W32(c.esp + 0x30u, 0x0u);  // 00471508 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x00471516);  // 00471510 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00471516 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00471519 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0047151C lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.edi);  // 00471520 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x00471529);  // 00471524 call 0x0011D640
    Push(c, 0x7F97BCu);  // 00471529 push 0x7F97BC
    c.ecx = c.esp + 0xCu;  // 0047152E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00471537);  // 00471532 call 0x0011EB50
    c.eax = R32(c.esp + 0x8u);  // 00471537 mov eax, [esp+0x08]
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0x1u);  // 0047153D mov dword ptr [esp+0x1C], 0x01
    if (ua != 0) {  // 00471545 jz 0x0047154C
        c.eax = c.eax + 0x6u;  // 00471547 add eax, 0x06
        goto loc_0047154E;  // 0047154A jmp 0x0047154E
    }
    c.eax = 0u;  // 0047154C xor eax, eax
loc_0047154E:
    Push(c, 0x0u);  // 0047154E push 0x00
    Push(c, 0x0u);  // 00471550 push 0x00
    Push(c, 0x0u);  // 00471552 push 0x00
    Push(c, 0x7F0C2474u);  // 00471554 push 0x7F0C2474
    Push(c, c.eax);  // 00471559 push eax
    CallAt(c, R32(0x922A30u), 0x00471560);  // 0047155A call [0x00922A30]
    c.ecx = R32(0x921D04u);  // 00471560 mov ecx, [0x00921D04]
    W32(c.ecx + 0x8D4u, c.eax);  // 00471566 mov [ecx+0x8D4], eax
    c.esp = c.esp + 0x14u;  // 0047156C add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0047156F lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.edi);  // 00471573 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0047157C);  // 00471577 call 0x0011D640
    c.eax = R32(0x921D04u);  // 0047157C mov eax, [0x00921D04]
    if (c.eax != 0) {  // 00471583 jz 0x0047158A
        c.ecx = c.eax + 0x4u;  // 00471585 lea ecx, [eax+0x04]
        goto loc_0047158C;  // 00471588 jmp 0x0047158C
    }
    c.ecx = 0u;  // 0047158A xor ecx, ecx
loc_0047158C:
    c.edx = R32(c.ecx);  // 0047158C mov edx, [ecx]
    c.eax = 0x7F0C2474u;  // 0047158E mov eax, 0x7F0C2474
    Push(c, c.eax);  // 00471593 push eax
    Push(c, c.ecx);  // 00471594 push ecx
    c.eax = c.esp;  // 00471595 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00471597 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 0047159B mov [eax], edx
    CallAt(c, 0x0011E570, 0x004715A2);  // 0047159D call 0x0011E570
    c.eax = R32(0x921D04u);  // 004715A2 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8BCu);  // 004715A7 mov ecx, [eax+0x8BC]
    c.esp = c.esp + 0x8u;  // 004715AD add esp, 0x08
    ua = c.ecx; ub = 0x6u;
    c.ecx = c.esp + 0x8u;  // 004715B3 lea ecx, [esp+0x08]
    if (ua == ub) {  // 004715B7 jnz 0x004715DD
        Push(c, 0x7F97A8u);  // 004715B9 push 0x7F97A8
        CallAt(c, 0x0011EB50, 0x004715C3);  // 004715BE call 0x0011EB50
        Push(c, 0x0u);  // 004715C3 push 0x00
        Push(c, 0x0u);  // 004715C5 push 0x00
        Push(c, 0x0u);  // 004715C7 push 0x00
        Push(c, 0xD786B4Cu);  // 004715C9 push 0xD786B4C
        c.ecx = c.esp + 0x18u;  // 004715CE lea ecx, [esp+0x18]
        W32(c.esp + 0x2Cu, 0x2u);  // 004715D2 mov dword ptr [esp+0x2C], 0x02
        Push(c, c.ecx);  // 004715DA push ecx
        goto loc_004715FF;  // 004715DB jmp 0x004715FF
    }
    Push(c, 0x7F9794u);  // 004715DD push 0x7F9794
    CallAt(c, 0x0011EB50, 0x004715E7);  // 004715E2 call 0x0011EB50
    Push(c, 0x0u);  // 004715E7 push 0x00
    Push(c, 0x0u);  // 004715E9 push 0x00
    Push(c, 0x0u);  // 004715EB push 0x00
    Push(c, 0xD786B4Cu);  // 004715ED push 0xD786B4C
    c.edx = c.esp + 0x18u;  // 004715F2 lea edx, [esp+0x18]
    W32(c.esp + 0x2Cu, 0x3u);  // 004715F6 mov dword ptr [esp+0x2C], 0x03
    Push(c, c.edx);  // 004715FE push edx
loc_004715FF:
    CallAt(c, R32(0x9221C4u), 0x00471605);  // 004715FF call [0x009221C4]
    c.ecx = c.esp + 0x1Cu;  // 00471605 lea ecx, [esp+0x1C]
    c.esp = c.esp + 0x14u;  // 00471609 add esp, 0x14
    W32(c.esp + 0x1Cu, c.edi);  // 0047160C mov [esp+0x1C], edi
    c.esi = c.eax;  // 00471610 mov esi, eax
    CallAt(c, 0x0011D640, 0x00471617);  // 00471612 call 0x0011D640
    Push(c, 0x7F9784u);  // 00471617 push 0x7F9784
    c.ecx = c.esp + 0x10u;  // 0047161C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00471625);  // 00471620 call 0x0011EB50
    LoadSS(c, 0, R32(0x7F9780u));  // 00471625 movss xmm0, dword ptr [0x007F9780]
    c.ecx = c.esp + 0x8u;  // 0047162D lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00471631 push ecx
    Push(c, c.eax);  // 00471632 push eax
    Push(c, c.ecx);  // 00471633 push ecx
    c.eax = c.esp;  // 00471634 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00471636 mov [esp+0x1C], esp
    Push(c, 0x46BFC0u);  // 0047163A push 0x46BFC0
    Push(c, 0x0u);  // 0047163F push 0x00
    Push(c, 0x0u);  // 00471641 push 0x00
    Push(c, 0x0u);  // 00471643 push 0x00
    Push(c, 0x0u);  // 00471645 push 0x00
    W32(c.esp + 0x3Cu, 0x4u);  // 00471647 mov dword ptr [esp+0x3C], 0x04
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0047164F movss [esp+0x28], xmm0
    W32(c.eax, c.esi);  // 00471655 mov [eax], esi
    CallAt(c, 0x0045AC20, 0x0047165C);  // 00471657 call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 0047165C add esp, 0x20
    c.ecx = c.esp + 0xCu;  // 0047165F lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.edi);  // 00471663 mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x0047166C);  // 00471667 call 0x0011D640
    c.edx = R32(0x921D04u);  // 0047166C mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x8D4u);  // 00471672 mov eax, [edx+0x8D4]
    Push(c, 0x0u);  // 00471678 push 0x00
    Push(c, 0x2C152A7Au);  // 0047167A push 0x2C152A7A
    Push(c, c.eax);  // 0047167F push eax
    CallAt(c, R32(0x922A34u), 0x00471686);  // 00471680 call [0x00922A34]
    c.eax = R32(0x921D04u);  // 00471686 mov eax, [0x00921D04]
    c.esp = c.esp + 0xCu;  // 0047168B add esp, 0x0C
    if (c.eax != 0) {  // 00471690 jz 0x00471697
        c.ecx = c.eax + 0x4u;  // 00471692 lea ecx, [eax+0x04]
        goto loc_00471699;  // 00471695 jmp 0x00471699
    }
    c.ecx = 0u;  // 00471697 xor ecx, ecx
loc_00471699:
    c.eax = 0x2C152A7Au;  // 00471699 mov eax, 0x2C152A7A
    Push(c, c.eax);  // 0047169E push eax
    Push(c, c.ecx);  // 0047169F push ecx
    c.ecx = R32(c.ecx);  // 004716A0 mov ecx, [ecx]
    c.eax = c.esp;  // 004716A2 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004716A4 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 004716A8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004716AF);  // 004716AA call 0x0011E570
    c.eax = R32(0x921D04u);  // 004716AF mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004716B4 add esp, 0x08
    if (c.eax != 0) {  // 004716B9 jz 0x004716C0
        c.eax = c.eax + 0x4u;  // 004716BB add eax, 0x04
        goto loc_004716C2;  // 004716BE jmp 0x004716C2
    }
    c.eax = 0u;  // 004716C0 xor eax, eax
loc_004716C2:
    c.edx = R32(c.eax);  // 004716C2 mov edx, [eax]
    Push(c, 0x279AD1FBu);  // 004716C4 push 0x279AD1FB
    Push(c, c.edx);  // 004716C9 push edx
    CallAt(c, R32(0x9221A4u), 0x004716D0);  // 004716CA call [0x009221A4]
    c.ecx = R32(c.esp + 0x1Cu);  // 004716D0 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 004716D4 add esp, 0x08
    c.edi = Pop(c);  // 004716D7 pop edi
    W32(c.fs_base, c.ecx);  // 004716D8 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004716DF pop esi
    c.esp = c.esp + 0x18u;  // 004716E0 add esp, 0x18
    return Ret(c);  // 004716E3 ret
}

// BroLvl_oran_EndOn_GetEntArray_flak_gunner_guy (00473E50): calls the script interface's Scr_EndOn, Scr_GetEntArray ("flak_gunner_guy_"), DynArray_Resize (2 times), the script interface's GScr_IsAlive, the script interface's Scr_RandomInt, the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetGroupname ("flakvierling_guy_"), Scr_WaitFrames, ScrWait_NotifyName ("finished spawning"), Scr_Wait (2 times); sets to 1 the byte +0x4C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_EndOn_GetEntArray_flak_gunner_guy(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00473E50 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00473E56 push 0xFFFFFFFF
    Push(c, 0x33FF8Eu);  // 00473E58 push 0x33FF8E
    Push(c, c.eax);  // 00473E5D push eax
    c.eax = R32(0x921D04u);  // 00473E5E mov eax, [0x00921D04]
    W32(c.fs_base, c.esp);  // 00473E63 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00473E6A sub esp, 0x18
    Push(c, c.ebx);  // 00473E6D push ebx
    Push(c, c.ebp);  // 00473E6E push ebp
    Push(c, c.esi);  // 00473E6F push esi
    Push(c, c.edi);  // 00473E70 push edi
    c.edi = 0u;  // 00473E71 xor edi, edi
    if (c.eax != c.edi) {  // 00473E75 jz 0x00473E7C
        c.eax = c.eax + 0x4u;  // 00473E77 add eax, 0x04
        goto loc_00473E7E;  // 00473E7A jmp 0x00473E7E
    }
    c.eax = 0u;  // 00473E7C xor eax, eax
loc_00473E7E:
    c.eax = R32(c.eax);  // 00473E7E mov eax, [eax]
    Push(c, 0xB12702B8u);  // 00473E80 push 0xB12702B8
    Push(c, c.eax);  // 00473E85 push eax
    CallAt(c, R32(0x922188u), 0x00473E8C);  // 00473E86 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00473E8C add esp, 0x08
    W32(c.esp + 0x1Cu, c.edi);  // 00473E8F mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 00473E93 mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 00473E97 mov [esp+0x24], edi
    c.ebx = R32(c.esp + 0x40u);  // 00473E9B mov ebx, [esp+0x40]
    W32(c.esp + 0x30u, c.edi);  // 00473E9F mov [esp+0x30], edi
loc_00473EA3:
    Push(c, c.ebx);  // 00473EA3 push ebx
    c.eax = c.esp + 0x18u;  // 00473EA4 lea eax, [esp+0x18]
    Push(c, 0x7F9AC0u);  // 00473EA8 push 0x7F9AC0
    c.esi = 0u;  // 00473EAD xor esi, esi
    Push(c, c.eax);  // 00473EAF push eax
    W32(c.esp + 0x1Cu, c.esi);  // 00473EB0 mov [esp+0x1C], esi
    CallAt(c, 0x0011A7D0, 0x00473EB9);  // 00473EB4 call 0x0011A7D0
    Push(c, c.edi);  // 00473EB9 push edi
    c.ecx = c.esp + 0x2Cu;  // 00473EBA lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00473EBE push ecx
    c.ecx = 0xD786B4Cu;  // 00473EBF mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 00473EC4 push ecx
    Push(c, c.eax);  // 00473EC5 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 00473EC6 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011F5D0, 0x00473ED0);  // 00473ECB call 0x0011F5D0
    c.esp = c.esp + 0x1Cu;  // 00473ED0 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 00473ED3 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 00473ED7 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x00473EE1);  // 00473EDC call 0x0011D640
    c.eax = R32(c.esp + 0x24u);  // 00473EE1 mov eax, [esp+0x24]
    c.ecx = 0u;  // 00473EE5 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 00473EE9 setnle cl
    if (c.ecx == c.edi) goto loc_00473F8E;  // 00473EEE jz 0x00473F8E
    c.esi = 0x1u;  // 00473EF4 mov esi, 0x01
    c.esp = c.esp;  // 00473EF9 lea esp, [esp]
loc_00473F00:
    c.ebp = c.esi - 0x1u;  // 00473F00 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 00473F05 jnb 0x00473F10
        c.edx = R32(c.esp + 0x1Cu);  // 00473F07 mov edx, [esp+0x1C]
        c.eax = c.edi + c.edx * 1;  // 00473F0B lea eax, [edi+edx*1]
        goto loc_00473F25;  // 00473F0E jmp 0x00473F25
    }
    c.eax = c.esi + 0x3u;  // 00473F10 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00473F13 push eax
    Push(c, c.esi);  // 00473F14 push esi
    c.ecx = c.esp + 0x24u;  // 00473F15 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00473F1E);  // 00473F19 call 0x00015A90
    c.ecx = R32(c.esp + 0x1Cu);  // 00473F1E mov ecx, [esp+0x1C]
    c.eax = c.edi + c.ecx * 1;  // 00473F22 lea eax, [edi+ecx*1]
loc_00473F25:
    c.edx = R32(c.eax);  // 00473F25 mov edx, [eax]
    Push(c, c.edx);  // 00473F27 push edx
    CallAt(c, R32(0x922214u), 0x00473F2E);  // 00473F28 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00473F2E add esp, 0x04
    if (c.eax == 0) goto loc_00473F6C;  // 00473F33 jz 0x00473F6C
    if (c.ebp < R32(c.esp + 0x24u)) {  // 00473F39 jnb 0x00473F43
        c.eax = R32(c.esp + 0x1Cu);  // 00473F3B mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 00473F3F add eax, edi
        goto loc_00473F58;  // 00473F41 jmp 0x00473F58
    }
    c.ecx = c.esi + 0x3u;  // 00473F43 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00473F46 push ecx
    Push(c, c.esi);  // 00473F47 push esi
    c.ecx = c.esp + 0x24u;  // 00473F48 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00473F51);  // 00473F4C call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 00473F51 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 00473F55 lea eax, [edi+edx*1]
loc_00473F58:
    c.eax = R32(c.eax);  // 00473F58 mov eax, [eax]
    Push(c, c.eax);  // 00473F5A push eax
    CallAt(c, R32(0x922210u), 0x00473F61);  // 00473F5B call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00473F61 add esp, 0x04
    if (c.eax == 0) goto loc_00473F6C;  // 00473F66 jz 0x00473F6C
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 1u);  // 00473F68 inc [esp+0x10]
loc_00473F6C:
    c.eax = R32(c.esp + 0x24u);  // 00473F6C mov eax, [esp+0x24]
    c.esi = c.esi + 1u;  // 00473F70 inc esi
    c.edx = 0u;  // 00473F71 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 00473F73 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00473F76 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 00473F7B setl dl
    c.ecx = c.edx;  // 00473F7E mov ecx, edx
    if (c.ecx != 0) goto loc_00473F00;  // 00473F82 jnz 0x00473F00
    c.esi = R32(c.esp + 0x10u);  // 00473F88 mov esi, [esp+0x10]
    c.edi = 0u;  // 00473F8C xor edi, edi
loc_00473F8E:
    Push(c, 0x2u);  // 00473F8E push 0x02
    CallAt(c, R32(0x92222Cu), 0x00473F96);  // 00473F90 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 00473F96 add esp, 0x04
    ua = c.eax;
    c.eax = 0x4u;  // 00473F9B mov eax, 0x04
    if (ua == 0) {  // 00473FA0 jnz 0x00473FA7
        c.eax = 0x3u;  // 00473FA2 mov eax, 0x03
    }
    c.eax = c.eax - c.esi;  // 00473FA7 sub eax, esi
    c.ecx = 0u;  // 00473FA9 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 00473FAD setnle cl
    if (c.ecx == c.edi) goto loc_0047406A;  // 00473FB2 jz 0x0047406A
    c.ebp = c.eax;  // 00473FB8 mov ebp, eax
    c.ebx = c.ebx;  // 00473FBA lea ebx, [ebx]
loc_00473FC0:
    c.esi = R32(0x922E84u);  // 00473FC0 mov esi, [0x00922E84]
    Push(c, c.esi);  // 00473FC6 push esi
    CallAt(c, R32(0x922214u), 0x00473FCD);  // 00473FC7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00473FCD add esp, 0x04
    if (c.eax != 0) goto loc_00474032;  // 00473FD2 jnz 0x00474032
loc_00473FD4:
    c.eax = R32(c.esp + 0x3Cu);  // 00473FD4 mov eax, [esp+0x3C]
    Push(c, c.edi);  // 00473FD8 push edi
    Push(c, c.eax);  // 00473FD9 push eax
    CallAt(c, R32(0x922520u), 0x00473FE0);  // 00473FDA call [0x00922520]
    Push(c, c.ebx);  // 00473FE0 push ebx
    c.ecx = c.esp + 0x24u;  // 00473FE1 lea ecx, [esp+0x24]
    Push(c, 0x7F96F0u);  // 00473FE5 push 0x7F96F0
    Push(c, c.ecx);  // 00473FEA push ecx
    c.esi = c.eax;  // 00473FEB mov esi, eax
    CallAt(c, 0x0011A7D0, 0x00473FF2);  // 00473FED call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 00473FF2 add esp, 0x10
    c.ecx = c.esp;  // 00473FF5 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00473FF7 mov [esp+0x14], esp
    Push(c, c.eax);  // 00473FFB push eax
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 00473FFC mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D5E0, 0x00474006);  // 00474001 call 0x0011D5E0
    Push(c, c.esi);  // 00474006 push esi
    CallAt(c, R32(0x922C1Cu), 0x0047400D);  // 00474007 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 0047400D add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00474010 lea ecx, [esp+0x18]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 00474014 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x0047401E);  // 00474019 call 0x0011D640
    Push(c, c.edi);  // 0047401E push edi
    CallAt(c, 0x0011E540, 0x00474024);  // 0047401F call 0x0011E540
    Push(c, c.esi);  // 00474024 push esi
    CallAt(c, R32(0x922214u), 0x0047402B);  // 00474025 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 0047402B add esp, 0x08
    if (c.eax == 0) goto loc_00473FD4;  // 00474030 jz 0x00473FD4
loc_00474032:
    Push(c, c.esi);  // 00474032 push esi
    CallAt(c, R32(0x922214u), 0x00474039);  // 00474033 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00474039 add esp, 0x04
    if (c.eax != 0) {  // 0047403E jz 0x00474056
        Push(c, 0x7F6000u);  // 00474040 push 0x7F6000
        Push(c, c.ecx);  // 00474045 push ecx
        c.eax = c.esp;  // 00474046 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 00474048 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 0047404C mov [eax], esi
        CallAt(c, 0x0011E750, 0x00474053);  // 0047404E call 0x0011E750
        c.esp = c.esp + 0x8u;  // 00474053 add esp, 0x08
    }
    Push(c, 0x3F400000u);  // 00474056 push 0x3F400000
    CallAt(c, 0x0011E4F0, 0x00474060);  // 0047405B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00474060 add esp, 0x04
    c.ebp = c.ebp - 1u;  // 00474063 dec ebp
    if (c.ebp != 0) goto loc_00473FC0;  // 00474064 jnz 0x00473FC0
loc_0047406A:
    Push(c, 0x41D00000u);  // 0047406A push 0x41D00000
    CallAt(c, 0x0011E4F0, 0x00474074);  // 0047406F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00474074 add esp, 0x04
    goto loc_00473EA3;  // 00474077 jmp 0x00473EA3
}

// BroLvl_oran_Wait_DynArray_Resize_oran_printnames_476040 (00476040): calls Scr_Wait, DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, the script interface's 0x170E0, DynArray_Resize, the script interface's Scr_QueueNotify, DynArray_Resize, the script interface's GScr_Delete, ScrCall_GScr_GetCvar ("oran_printnames"), DynArray_Resize, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_Free (notify hashes 0xFFFFFFFF, 0x3F800000, 0x710AFFEF, 0x90F77CDF); sets to 1 the bytes +0x14, +0x34 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_Wait_DynArray_Resize_oran_printnames_476040(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 00476040 push 0xFFFFFFFF
    Push(c, 0x3401CCu);  // 00476042 push 0x3401CC
    c.eax = R32(c.fs_base);  // 00476047 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047604D push eax
    W32(c.fs_base, c.esp);  // 0047604E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00476055 sub esp, 0x0C
    Push(c, c.ebp);  // 00476058 push ebp
    c.ebp = R32(c.esp + 0x24u);  // 00476059 mov ebp, [esp+0x24]
    Push(c, c.ebx);  // 0047605D push ebx
    Push(c, c.esi);  // 0047605E push esi
    W32(c.esp + 0x20u, 0x0u);  // 0047605F mov dword ptr [esp+0x20], 0x00
    Push(c, c.edi);  // 00476067 push edi
    goto loc_00476070;  // 00476068 jmp 0x00476070
loc_00476070:
    Push(c, 0x3F800000u);  // 00476070 push 0x3F800000
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 00476075 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011E4F0, 0x0047607F);  // 0047607A call 0x0011E4F0
    c.edx = R32(c.esp + 0x3Cu);  // 0047607F mov edx, [esp+0x3C]
    c.eax = 0u;  // 00476083 xor eax, eax
    c.esp = c.esp + 0x4u;  // 00476085 add esp, 0x04
    c.ebx = 0u;  // 00476088 xor ebx, ebx
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 0047608C setnle al
    if (c.eax == 0) goto loc_00476207;  // 00476091 jz 0x00476207
    c.edi = 0x1u;  // 00476097 mov edi, 0x01
    c.esp = c.esp;  // 0047609C lea esp, [esp]
loc_004760A0:
    if (c.ebx >= R32(c.esp + 0x38u)) {  // 004760A4 jb 0x004760B8
        c.eax = c.edi + 0x3u;  // 004760A6 lea eax, [edi+0x03]
        Push(c, c.eax);  // 004760A9 push eax
        Push(c, c.edi);  // 004760AA push edi
        c.ecx = c.esp + 0x38u;  // 004760AB lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x004760B4);  // 004760AF call 0x00015A90
        c.ebp = R32(c.esp + 0x30u);  // 004760B4 mov ebp, [esp+0x30]
    }
    c.esi = c.ebp + c.ebx * 4;  // 004760B8 lea esi, [ebp+ebx*4]
    c.eax = c.esi;  // 004760BC mov eax, esi
    c.ecx = R32(c.eax);  // 004760BE mov ecx, [eax]
    Push(c, c.ecx);  // 004760C0 push ecx
    CallAt(c, R32(0x922214u), 0x004760C7);  // 004760C1 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004760C7 add esp, 0x04
    if (c.eax == 0) goto loc_004761E7;  // 004760CC jz 0x004761E7
    if (c.ebx >= R32(c.esp + 0x38u)) {  // 004760D6 jb 0x004760EE
        c.edx = c.edi + 0x3u;  // 004760D8 lea edx, [edi+0x03]
        Push(c, c.edx);  // 004760DB push edx
        Push(c, c.edi);  // 004760DC push edi
        c.ecx = c.esp + 0x38u;  // 004760DD lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x004760E6);  // 004760E1 call 0x00015A90
        c.ebp = R32(c.esp + 0x30u);  // 004760E6 mov ebp, [esp+0x30]
        c.esi = c.ebp + c.ebx * 4;  // 004760EA lea esi, [ebp+ebx*4]
    }
    c.eax = c.esi;  // 004760EE mov eax, esi
    c.eax = R32(c.eax);  // 004760F0 mov eax, [eax]
    Push(c, c.eax);  // 004760F2 push eax
    CallAt(c, R32(0x922210u), 0x004760F9);  // 004760F3 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004760F9 add esp, 0x04
    if (c.eax == 0) goto loc_004761E7;  // 004760FE jz 0x004761E7
    ua = c.ebx; ub = R32(c.esp + 0x38u);
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 00476108 mov byte ptr [esp+0x14], 0x01
    if (ua >= ub) {  // 0047610D jb 0x00476125
        c.eax = c.edi + 0x3u;  // 0047610F lea eax, [edi+0x03]
        Push(c, c.eax);  // 00476112 push eax
        Push(c, c.edi);  // 00476113 push edi
        c.ecx = c.esp + 0x38u;  // 00476114 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x0047611D);  // 00476118 call 0x00015A90
        c.ebp = R32(c.esp + 0x30u);  // 0047611D mov ebp, [esp+0x30]
        c.esi = c.ebp + c.ebx * 4;  // 00476121 lea esi, [ebp+ebx*4]
    }
    c.ecx = R32(c.esi);  // 00476125 mov ecx, [esi]
    Push(c, c.ecx);  // 00476127 push ecx
    CallAt(c, R32(0x922B38u), 0x0047612E);  // 00476128 call [0x00922B38]
    x87_push(c, double(F(0x83EB24u)));  // 0047612E fld [0x0083EB24]
    c.esp = c.esp + 0x4u;  // 00476134 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00476137 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00476139 fstp st0
    if (da > db) {  // 0047613B jbe 0x00476144
        c.eax = 0x1u;  // 0047613D mov eax, 0x01
        goto loc_00476146;  // 00476142 jmp 0x00476146
    }
    c.eax = 0u;  // 00476144 xor eax, eax
loc_00476146:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00476146 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00476151 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00476155 jnp 0x004761AB
        if (R32(c.esp + 0x38u) <= 0x1u) {  // 0047615C jnbe 0x0047616F
            Push(c, 0x5u);  // 0047615E push 0x05
            Push(c, 0x2u);  // 00476160 push 0x02
            c.ecx = c.esp + 0x38u;  // 00476162 lea ecx, [esp+0x38]
            CallAt(c, 0x00015A90, 0x0047616B);  // 00476166 call 0x00015A90
            c.ebp = R32(c.esp + 0x30u);  // 0047616B mov ebp, [esp+0x30]
        }
        c.eax = R32(c.ebp + 0x4u);  // 0047616F mov eax, [ebp+0x04]
        Push(c, 0x710AFFEFu);  // 00476172 push 0x710AFFEF
        Push(c, c.eax);  // 00476177 push eax
        CallAt(c, R32(0x9221A4u), 0x0047617E);  // 00476178 call [0x009221A4]
        c.eax = R32(c.esp + 0x40u);  // 0047617E mov eax, [esp+0x40]
        c.esp = c.esp + 0x8u;  // 00476182 add esp, 0x08
        if (c.ebx >= c.eax) {  // 00476187 jb 0x0047619B
            c.edx = c.edi + 0x3u;  // 00476189 lea edx, [edi+0x03]
            Push(c, c.edx);  // 0047618C push edx
            Push(c, c.edi);  // 0047618D push edi
            c.ecx = c.esp + 0x38u;  // 0047618E lea ecx, [esp+0x38]
            CallAt(c, 0x00015A90, 0x00476197);  // 00476192 call 0x00015A90
            c.ebp = R32(c.esp + 0x30u);  // 00476197 mov ebp, [esp+0x30]
        }
        c.eax = c.ebp + c.ebx * 4;  // 0047619B lea eax, [ebp+ebx*4]
        c.eax = R32(c.eax);  // 0047619F mov eax, [eax]
        Push(c, c.eax);  // 004761A1 push eax
        CallAt(c, R32(0x922540u), 0x004761A8);  // 004761A2 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004761A8 add esp, 0x04
    }
    c.eax = c.esp + 0x18u;  // 004761AB lea eax, [esp+0x18]
    Push(c, 0x7F9BC8u);  // 004761AF push 0x7F9BC8
    Push(c, c.eax);  // 004761B4 push eax
    CallAt(c, 0x0011A6B0, 0x004761BA);  // 004761B5 call 0x0011A6B0
    Push(c, 0x82E058u);  // 004761BA push 0x82E058
    Push(c, c.eax);  // 004761BF push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 004761C0 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D7C0, 0x004761CA);  // 004761C5 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 004761CA add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 004761CD lea ecx, [esp+0x18]
    W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 004761D1 mov byte ptr [esp+0x13], al
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 004761D5 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x004761DF);  // 004761DA call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 004761DF mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) goto loc_00476218;  // 004761E5 jnz 0x00476218
loc_004761E7:
    c.edx = R32(c.esp + 0x38u);  // 004761E7 mov edx, [esp+0x38]
    c.ebx = c.ebx + 1u;  // 004761EB inc ebx
    c.eax = 0u;  // 004761EC xor eax, eax
    c.edi = c.edi + 1u;  // 004761EE inc edi
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(c.edx)) ? 1u : 0u);  // 004761F1 setl al
    if (c.eax != 0) goto loc_004760A0;  // 004761F6 jnz 0x004760A0
    if (uint32_t(R8(c.esp + 0x14u)) == 0x1u) goto loc_00476070;  // 00476201 jz 0x00476070
loc_00476207:
    c.eax = R32(0x921D04u);  // 00476207 mov eax, [0x00921D04]
    ua = c.eax;
    c.edi = Pop(c);  // 0047620E pop edi
    c.esi = Pop(c);  // 0047620F pop esi
    c.ebx = Pop(c);  // 00476210 pop ebx
    if (ua == 0) goto loc_0047623C;  // 00476211 jz 0x0047623C
    c.eax = c.eax + 0x4u;  // 00476213 add eax, 0x04
    goto loc_0047623E;  // 00476216 jmp 0x0047623E
loc_00476218:
    if (c.ebx < R32(c.esp + 0x38u)) goto loc_00476230;  // 0047621C jb 0x00476230
    c.ecx = c.ebx + 0x4u;  // 0047621E lea ecx, [ebx+0x04]
    Push(c, c.ecx);  // 00476221 push ecx
    c.ebx = c.ebx + 1u;  // 00476222 inc ebx
    Push(c, c.ebx);  // 00476223 push ebx
    c.ecx = c.esp + 0x38u;  // 00476224 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x0047622D);  // 00476228 call 0x00015A90
    c.ecx = c.ecx;  // 0047622D lea ecx, [ecx]
loc_00476230:
    Push(c, 0x0u);  // 00476230 push 0x00
    CallAt(c, 0x0011E540, 0x00476237);  // 00476232 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00476237 add esp, 0x04
    goto loc_00476230;  // 0047623A jmp 0x00476230
loc_0047623C:
    c.eax = 0u;  // 0047623C xor eax, eax
loc_0047623E:
    c.eax = R32(c.eax);  // 0047623E mov eax, [eax]
    Push(c, 0x90F77CDFu);  // 00476240 push 0x90F77CDF
    Push(c, c.eax);  // 00476245 push eax
    CallAt(c, R32(0x9221A4u), 0x0047624C);  // 00476246 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0047624C add esp, 0x08
    ua = c.ebp;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00476251 mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 00476259 jz 0x00476264
        Push(c, c.ebp);  // 0047625B push ebp
        CallAt(c, 0x002F5E10, 0x00476261);  // 0047625C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00476261 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 00476264 mov ecx, [esp+0x10]
    c.ebp = Pop(c);  // 00476268 pop ebp
    W32(c.fs_base, c.ecx);  // 00476269 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00476270 add esp, 0x18
    return Ret(c);  // 00476273 ret
}

// BroLvl_oran_Wait_DynArray_Resize_oran_printnames (0047606A): calls Scr_Wait, DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, the script interface's 0x170E0, DynArray_Resize, the script interface's Scr_QueueNotify, DynArray_Resize, the script interface's GScr_Delete, ScrCall_GScr_GetCvar ("oran_printnames"), DynArray_Resize, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_Free (notify hashes 0x3F800000, 0x710AFFEF, 0x90F77CDF, 0xFFFFFFFF); sets to 1 the bytes +0x14, +0x34 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_Wait_DynArray_Resize_oran_printnames(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.ebx = c.ebx;  // 0047606A lea ebx, [ebx]
loc_00476070:
    Push(c, 0x3F800000u);  // 00476070 push 0x3F800000
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 00476075 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011E4F0, 0x0047607F);  // 0047607A call 0x0011E4F0
    c.edx = R32(c.esp + 0x3Cu);  // 0047607F mov edx, [esp+0x3C]
    c.eax = 0u;  // 00476083 xor eax, eax
    c.esp = c.esp + 0x4u;  // 00476085 add esp, 0x04
    c.ebx = 0u;  // 00476088 xor ebx, ebx
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 0047608C setnle al
    if (c.eax == 0) goto loc_00476207;  // 00476091 jz 0x00476207
    c.edi = 0x1u;  // 00476097 mov edi, 0x01
    c.esp = c.esp;  // 0047609C lea esp, [esp]
loc_004760A0:
    if (c.ebx >= R32(c.esp + 0x38u)) {  // 004760A4 jb 0x004760B8
        c.eax = c.edi + 0x3u;  // 004760A6 lea eax, [edi+0x03]
        Push(c, c.eax);  // 004760A9 push eax
        Push(c, c.edi);  // 004760AA push edi
        c.ecx = c.esp + 0x38u;  // 004760AB lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x004760B4);  // 004760AF call 0x00015A90
        c.ebp = R32(c.esp + 0x30u);  // 004760B4 mov ebp, [esp+0x30]
    }
    c.esi = c.ebp + c.ebx * 4;  // 004760B8 lea esi, [ebp+ebx*4]
    c.eax = c.esi;  // 004760BC mov eax, esi
    c.ecx = R32(c.eax);  // 004760BE mov ecx, [eax]
    Push(c, c.ecx);  // 004760C0 push ecx
    CallAt(c, R32(0x922214u), 0x004760C7);  // 004760C1 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004760C7 add esp, 0x04
    if (c.eax == 0) goto loc_004761E7;  // 004760CC jz 0x004761E7
    if (c.ebx >= R32(c.esp + 0x38u)) {  // 004760D6 jb 0x004760EE
        c.edx = c.edi + 0x3u;  // 004760D8 lea edx, [edi+0x03]
        Push(c, c.edx);  // 004760DB push edx
        Push(c, c.edi);  // 004760DC push edi
        c.ecx = c.esp + 0x38u;  // 004760DD lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x004760E6);  // 004760E1 call 0x00015A90
        c.ebp = R32(c.esp + 0x30u);  // 004760E6 mov ebp, [esp+0x30]
        c.esi = c.ebp + c.ebx * 4;  // 004760EA lea esi, [ebp+ebx*4]
    }
    c.eax = c.esi;  // 004760EE mov eax, esi
    c.eax = R32(c.eax);  // 004760F0 mov eax, [eax]
    Push(c, c.eax);  // 004760F2 push eax
    CallAt(c, R32(0x922210u), 0x004760F9);  // 004760F3 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004760F9 add esp, 0x04
    if (c.eax == 0) goto loc_004761E7;  // 004760FE jz 0x004761E7
    ua = c.ebx; ub = R32(c.esp + 0x38u);
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 00476108 mov byte ptr [esp+0x14], 0x01
    if (ua >= ub) {  // 0047610D jb 0x00476125
        c.eax = c.edi + 0x3u;  // 0047610F lea eax, [edi+0x03]
        Push(c, c.eax);  // 00476112 push eax
        Push(c, c.edi);  // 00476113 push edi
        c.ecx = c.esp + 0x38u;  // 00476114 lea ecx, [esp+0x38]
        CallAt(c, 0x00015A90, 0x0047611D);  // 00476118 call 0x00015A90
        c.ebp = R32(c.esp + 0x30u);  // 0047611D mov ebp, [esp+0x30]
        c.esi = c.ebp + c.ebx * 4;  // 00476121 lea esi, [ebp+ebx*4]
    }
    c.ecx = R32(c.esi);  // 00476125 mov ecx, [esi]
    Push(c, c.ecx);  // 00476127 push ecx
    CallAt(c, R32(0x922B38u), 0x0047612E);  // 00476128 call [0x00922B38]
    x87_push(c, double(F(0x83EB24u)));  // 0047612E fld [0x0083EB24]
    c.esp = c.esp + 0x4u;  // 00476134 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00476137 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00476139 fstp st0
    if (da > db) {  // 0047613B jbe 0x00476144
        c.eax = 0x1u;  // 0047613D mov eax, 0x01
        goto loc_00476146;  // 00476142 jmp 0x00476146
    }
    c.eax = 0u;  // 00476144 xor eax, eax
loc_00476146:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00476146 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00476151 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00476155 jnp 0x004761AB
        if (R32(c.esp + 0x38u) <= 0x1u) {  // 0047615C jnbe 0x0047616F
            Push(c, 0x5u);  // 0047615E push 0x05
            Push(c, 0x2u);  // 00476160 push 0x02
            c.ecx = c.esp + 0x38u;  // 00476162 lea ecx, [esp+0x38]
            CallAt(c, 0x00015A90, 0x0047616B);  // 00476166 call 0x00015A90
            c.ebp = R32(c.esp + 0x30u);  // 0047616B mov ebp, [esp+0x30]
        }
        c.eax = R32(c.ebp + 0x4u);  // 0047616F mov eax, [ebp+0x04]
        Push(c, 0x710AFFEFu);  // 00476172 push 0x710AFFEF
        Push(c, c.eax);  // 00476177 push eax
        CallAt(c, R32(0x9221A4u), 0x0047617E);  // 00476178 call [0x009221A4]
        c.eax = R32(c.esp + 0x40u);  // 0047617E mov eax, [esp+0x40]
        c.esp = c.esp + 0x8u;  // 00476182 add esp, 0x08
        if (c.ebx >= c.eax) {  // 00476187 jb 0x0047619B
            c.edx = c.edi + 0x3u;  // 00476189 lea edx, [edi+0x03]
            Push(c, c.edx);  // 0047618C push edx
            Push(c, c.edi);  // 0047618D push edi
            c.ecx = c.esp + 0x38u;  // 0047618E lea ecx, [esp+0x38]
            CallAt(c, 0x00015A90, 0x00476197);  // 00476192 call 0x00015A90
            c.ebp = R32(c.esp + 0x30u);  // 00476197 mov ebp, [esp+0x30]
        }
        c.eax = c.ebp + c.ebx * 4;  // 0047619B lea eax, [ebp+ebx*4]
        c.eax = R32(c.eax);  // 0047619F mov eax, [eax]
        Push(c, c.eax);  // 004761A1 push eax
        CallAt(c, R32(0x922540u), 0x004761A8);  // 004761A2 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004761A8 add esp, 0x04
    }
    c.eax = c.esp + 0x18u;  // 004761AB lea eax, [esp+0x18]
    Push(c, 0x7F9BC8u);  // 004761AF push 0x7F9BC8
    Push(c, c.eax);  // 004761B4 push eax
    CallAt(c, 0x0011A6B0, 0x004761BA);  // 004761B5 call 0x0011A6B0
    Push(c, 0x82E058u);  // 004761BA push 0x82E058
    Push(c, c.eax);  // 004761BF push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 004761C0 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D7C0, 0x004761CA);  // 004761C5 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 004761CA add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 004761CD lea ecx, [esp+0x18]
    W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 004761D1 mov byte ptr [esp+0x13], al
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 004761D5 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D640, 0x004761DF);  // 004761DA call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 004761DF mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) goto loc_00476218;  // 004761E5 jnz 0x00476218
loc_004761E7:
    c.edx = R32(c.esp + 0x38u);  // 004761E7 mov edx, [esp+0x38]
    c.ebx = c.ebx + 1u;  // 004761EB inc ebx
    c.eax = 0u;  // 004761EC xor eax, eax
    c.edi = c.edi + 1u;  // 004761EE inc edi
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(c.edx)) ? 1u : 0u);  // 004761F1 setl al
    if (c.eax != 0) goto loc_004760A0;  // 004761F6 jnz 0x004760A0
    if (uint32_t(R8(c.esp + 0x14u)) == 0x1u) goto loc_00476070;  // 00476201 jz 0x00476070
loc_00476207:
    c.eax = R32(0x921D04u);  // 00476207 mov eax, [0x00921D04]
    ua = c.eax;
    c.edi = Pop(c);  // 0047620E pop edi
    c.esi = Pop(c);  // 0047620F pop esi
    c.ebx = Pop(c);  // 00476210 pop ebx
    if (ua == 0) goto loc_0047623C;  // 00476211 jz 0x0047623C
    c.eax = c.eax + 0x4u;  // 00476213 add eax, 0x04
    goto loc_0047623E;  // 00476216 jmp 0x0047623E
loc_00476218:
    if (c.ebx < R32(c.esp + 0x38u)) goto loc_00476230;  // 0047621C jb 0x00476230
    c.ecx = c.ebx + 0x4u;  // 0047621E lea ecx, [ebx+0x04]
    Push(c, c.ecx);  // 00476221 push ecx
    c.ebx = c.ebx + 1u;  // 00476222 inc ebx
    Push(c, c.ebx);  // 00476223 push ebx
    c.ecx = c.esp + 0x38u;  // 00476224 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x0047622D);  // 00476228 call 0x00015A90
    c.ecx = c.ecx;  // 0047622D lea ecx, [ecx]
loc_00476230:
    Push(c, 0x0u);  // 00476230 push 0x00
    CallAt(c, 0x0011E540, 0x00476237);  // 00476232 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00476237 add esp, 0x04
    goto loc_00476230;  // 0047623A jmp 0x00476230
loc_0047623C:
    c.eax = 0u;  // 0047623C xor eax, eax
loc_0047623E:
    c.eax = R32(c.eax);  // 0047623E mov eax, [eax]
    Push(c, 0x90F77CDFu);  // 00476240 push 0x90F77CDF
    Push(c, c.eax);  // 00476245 push eax
    CallAt(c, R32(0x9221A4u), 0x0047624C);  // 00476246 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0047624C add esp, 0x08
    ua = c.ebp;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00476251 mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 00476259 jz 0x00476264
        Push(c, c.ebp);  // 0047625B push ebp
        CallAt(c, 0x002F5E10, 0x00476261);  // 0047625C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00476261 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 00476264 mov ecx, [esp+0x10]
    c.ebp = Pop(c);  // 00476268 pop ebp
    W32(c.fs_base, c.ecx);  // 00476269 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00476270 add esp, 0x18
    return Ret(c);  // 00476273 ret
}

// BroLvl_oran_SetCharacterModels (00476620): calls the script interface's GScr_FindZone ("oran_Characters"), DynArray_Resize ("c_hawkafr1"), the script interface's GScr_SetModel, DynArray_Resize ("c_brookafr1"), the script interface's GScr_SetModel, DynArray_Resize ("c_kellyafr1"), the script interface's GScr_SetModel, DynArray_Resize ("c_vicafr1"), the script interface's GScr_SetModel, the script interface's GScr_SetModel ("c_1stInfafr_Multi_4"), the script interface's GScr_SetRefEntByte_ee, Scr_WaitFrames, the script interface's GScr_FindZone ("oran_Cutscene"), the script interface's GameApi_SetFloat34AndBump; in an SEH frame, its script strings released
void BroLvl_oran_SetCharacterModels(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00476620 push 0xFFFFFFFF
    Push(c, 0x340240u);  // 00476622 push 0x340240
    c.eax = R32(c.fs_base);  // 00476627 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047662D push eax
    W32(c.fs_base, c.esp);  // 0047662E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00476635 sub esp, 0x08
    Push(c, c.ebx);  // 00476638 push ebx
    Push(c, c.esi);  // 00476639 push esi
    Push(c, c.edi);  // 0047663A push edi
    Push(c, 0x7F9C1Cu);  // 0047663B push 0x7F9C1C
    c.ecx = c.esp + 0x10u;  // 00476640 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00476649);  // 00476644 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 00476649 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0047664D push eax
    W32(c.esp + 0x20u, 0x0u);  // 0047664E mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x922494u), 0x0047665C);  // 00476656 call [0x00922494]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0047665C or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 0047665F add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 00476662 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 00476666 mov esi, eax
    W32(c.esp + 0x1Cu, c.ebx);  // 00476668 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x00476671);  // 0047666C call 0x0011D640
    Push(c, 0x7F9C10u);  // 00476671 push 0x7F9C10
    c.ecx = c.esp + 0x10u;  // 00476676 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0047667F);  // 0047667A call 0x0011EB50
    c.edi = R32(0x921D04u);  // 0047667F mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x8D0u);  // 00476685 mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 0047668B add edi, 0x8C8
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0x1u);  // 00476693 mov dword ptr [esp+0x1C], 0x01
    if (int32_t(ua) == 0) {  // 0047669B jnbe 0x004766A8
        Push(c, 0x4u);  // 0047669D push 0x04
        Push(c, 0x1u);  // 0047669F push 0x01
        c.ecx = c.edi;  // 004766A1 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004766A8);  // 004766A3 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 004766A8 mov edi, [edi]
    c.eax = R32(c.edi);  // 004766AA mov eax, [edi]
    Push(c, c.esi);  // 004766AC push esi
    c.ecx = c.esp + 0x10u;  // 004766AD lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004766B1 push ecx
    Push(c, c.eax);  // 004766B2 push eax
    CallAt(c, R32(0x922548u), 0x004766B9);  // 004766B3 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004766B9 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 004766BC lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.ebx);  // 004766C0 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x004766C9);  // 004766C4 call 0x0011D640
    Push(c, 0x7F9C04u);  // 004766C9 push 0x7F9C04
    c.ecx = c.esp + 0x10u;  // 004766CE lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004766D7);  // 004766D2 call 0x0011EB50
    c.edi = R32(0x921D04u);  // 004766D7 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x8D0u);  // 004766DD mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 004766E3 add edi, 0x8C8
    ua = c.eax; ub = 0x1u;
    W32(c.esp + 0x1Cu, 0x2u);  // 004766EC mov dword ptr [esp+0x1C], 0x02
    if (ua <= ub) {  // 004766F4 jnbe 0x00476701
        Push(c, 0x5u);  // 004766F6 push 0x05
        Push(c, 0x2u);  // 004766F8 push 0x02
        c.ecx = c.edi;  // 004766FA mov ecx, edi
        CallAt(c, 0x00015A90, 0x00476701);  // 004766FC call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00476701 mov eax, [edi]
    c.eax = c.eax + 0x4u;  // 00476703 add eax, 0x04
    c.eax = R32(c.eax);  // 00476706 mov eax, [eax]
    Push(c, c.esi);  // 00476708 push esi
    c.edx = c.esp + 0x10u;  // 00476709 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0047670D push edx
    Push(c, c.eax);  // 0047670E push eax
    CallAt(c, R32(0x922548u), 0x00476715);  // 0047670F call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00476715 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00476718 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.ebx);  // 0047671C mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x00476725);  // 00476720 call 0x0011D640
    Push(c, 0x7F9BF8u);  // 00476725 push 0x7F9BF8
    c.ecx = c.esp + 0x10u;  // 0047672A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00476733);  // 0047672E call 0x0011EB50
    c.edi = R32(0x921D04u);  // 00476733 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x8D0u);  // 00476739 mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 0047673F add edi, 0x8C8
    ua = c.eax; ub = 0x2u;
    W32(c.esp + 0x1Cu, 0x3u);  // 00476748 mov dword ptr [esp+0x1C], 0x03
    if (ua <= ub) {  // 00476750 jnbe 0x0047675D
        Push(c, 0x6u);  // 00476752 push 0x06
        Push(c, 0x3u);  // 00476754 push 0x03
        c.ecx = c.edi;  // 00476756 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0047675D);  // 00476758 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 0047675D mov edi, [edi]
    Push(c, c.esi);  // 0047675F push esi
    c.eax = c.esp + 0x10u;  // 00476760 lea eax, [esp+0x10]
    c.edi = c.edi + 0x8u;  // 00476764 add edi, 0x08
    c.edi = R32(c.edi);  // 00476767 mov edi, [edi]
    Push(c, c.eax);  // 00476769 push eax
    Push(c, c.edi);  // 0047676A push edi
    CallAt(c, R32(0x922548u), 0x00476771);  // 0047676B call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00476771 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00476774 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.ebx);  // 00476778 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x00476781);  // 0047677C call 0x0011D640
    Push(c, 0x7F9BECu);  // 00476781 push 0x7F9BEC
    c.ecx = c.esp + 0x10u;  // 00476786 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0047678F);  // 0047678A call 0x0011EB50
    c.edi = R32(0x921D04u);  // 0047678F mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x8D0u);  // 00476795 mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 0047679B add edi, 0x8C8
    ua = c.eax; ub = 0x3u;
    W32(c.esp + 0x1Cu, 0x4u);  // 004767A4 mov dword ptr [esp+0x1C], 0x04
    if (ua <= ub) {  // 004767AC jnbe 0x004767B9
        Push(c, 0x7u);  // 004767AE push 0x07
        Push(c, 0x4u);  // 004767B0 push 0x04
        c.ecx = c.edi;  // 004767B2 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004767B9);  // 004767B4 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004767B9 mov eax, [edi]
    c.eax = c.eax + 0xCu;  // 004767BB add eax, 0x0C
    c.eax = R32(c.eax);  // 004767BE mov eax, [eax]
    Push(c, c.esi);  // 004767C0 push esi
    c.ecx = c.esp + 0x10u;  // 004767C1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004767C5 push ecx
    Push(c, c.eax);  // 004767C6 push eax
    CallAt(c, R32(0x922548u), 0x004767CD);  // 004767C7 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004767CD add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 004767D0 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.ebx);  // 004767D4 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x004767DD);  // 004767D8 call 0x0011D640
    Push(c, 0x7F9BD8u);  // 004767DD push 0x7F9BD8
    c.ecx = c.esp + 0x10u;  // 004767E2 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004767EB);  // 004767E6 call 0x0011EB50
    c.edx = R32(0x921D04u);  // 004767EB mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x9BCu);  // 004767F1 mov eax, [edx+0x9BC]
    Push(c, c.esi);  // 004767F7 push esi
    c.ecx = c.esp + 0x10u;  // 004767F8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004767FC push ecx
    Push(c, c.eax);  // 004767FD push eax
    W32(c.esp + 0x28u, 0x5u);  // 004767FE mov dword ptr [esp+0x28], 0x05
    CallAt(c, R32(0x922548u), 0x0047680C);  // 00476806 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0047680C add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0047680F lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.ebx);  // 00476813 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x0047681C);  // 00476817 call 0x0011D640
    c.edx = R32(0x921D04u);  // 0047681C mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x9BCu);  // 00476822 mov eax, [edx+0x9BC]
    Push(c, 0x4u);  // 00476828 push 0x04
    Push(c, c.eax);  // 0047682A push eax
    CallAt(c, R32(0x92254Cu), 0x00476831);  // 0047682B call [0x0092254C]
    Push(c, 0x0u);  // 00476831 push 0x00
    CallAt(c, 0x0011E540, 0x00476838);  // 00476833 call 0x0011E540
    c.esp = c.esp + 0xCu;  // 00476838 add esp, 0x0C
    Push(c, 0x7F9000u);  // 0047683B push 0x7F9000
    c.ecx = c.esp + 0x14u;  // 00476840 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00476849);  // 00476844 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 00476849 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0047684D push eax
    W32(c.esp + 0x20u, 0x6u);  // 0047684E mov dword ptr [esp+0x20], 0x06
    CallAt(c, R32(0x922494u), 0x0047685C);  // 00476856 call [0x00922494]
    Push(c, 0xBF800000u);  // 0047685C push 0xBF800000
    Push(c, c.eax);  // 00476861 push eax
    CallAt(c, R32(0x9224A4u), 0x00476868);  // 00476862 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 00476868 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0047686B lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.ebx);  // 0047686F mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x00476878);  // 00476873 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00476878 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 0047687C pop edi
    c.esi = Pop(c);  // 0047687D pop esi
    c.ebx = Pop(c);  // 0047687E pop ebx
    W32(c.fs_base, c.ecx);  // 0047687F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00476886 add esp, 0x14
    return Ret(c);  // 00476889 ret
}

// BroLvl_oran_DynArray_Resize_SetInt_1308_event3_window_shooters (00477BC9): calls DynArray_Resize, the script interface's ScrActor_SetInt_1308, Scr_GetEntArray ("event3_window_shooters"), DynArray_Resize, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), DynArray_Resize ("targetname"), ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetNode, the script interface's GScr_SetGoalPosFromNode, Scr_Free; in an SEH frame, its script strings released
void BroLvl_oran_DynArray_Resize_SetInt_1308_event3_window_shooters(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 00477BC9 lea esp, [esp]
loc_00477BD0:
    c.edi = c.eax + 0x8C8u;  // 00477BD0 lea edi, [eax+0x8C8]
    if (c.esi < R32(c.edi + 0x8u)) {  // 00477BD9 jnb 0x00477BE2
        c.eax = R32(c.edi);  // 00477BDB mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 00477BDD lea eax, [eax+esi*4]
        goto loc_00477BF6;  // 00477BE0 jmp 0x00477BF6
    }
    c.eax = c.esi + 0x1u;  // 00477BE2 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00477BE5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00477BE8 push ecx
    Push(c, c.eax);  // 00477BE9 push eax
    c.ecx = c.edi;  // 00477BEA mov ecx, edi
    CallAt(c, 0x00015A90, 0x00477BF1);  // 00477BEC call 0x00015A90
    c.edx = R32(c.edi);  // 00477BF1 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 00477BF3 lea eax, [edx+esi*4]
loc_00477BF6:
    c.eax = R32(c.eax);  // 00477BF6 mov eax, [eax]
    Push(c, 0x2u);  // 00477BF8 push 0x02
    Push(c, c.eax);  // 00477BFA push eax
    CallAt(c, R32(0x922D24u), 0x00477C01);  // 00477BFB call [0x00922D24]
    c.eax = R32(0x921D04u);  // 00477C01 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8D0u);  // 00477C06 mov ecx, [eax+0x8D0]
    c.esp = c.esp + 0x8u;  // 00477C0C add esp, 0x08
    c.edx = 0u;  // 00477C0F xor edx, edx
    c.esi = c.esi + 1u;  // 00477C11 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00477C14 setl dl
    c.ecx = c.edx;  // 00477C17 mov ecx, edx
    if (c.ecx != c.ebp) goto loc_00477BD0;  // 00477C1B jnz 0x00477BD0
    W32(c.esp + 0x24u, c.ebp);  // 00477C1D mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 00477C21 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 00477C25 mov [esp+0x2C], ebp
    Push(c, 0x7F9DACu);  // 00477C29 push 0x7F9DAC
    c.ecx = c.esp + 0x18u;  // 00477C2E lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, 0x3u);  // 00477C32 mov dword ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011EB50, 0x00477C3F);  // 00477C3A call 0x0011EB50
    Push(c, c.ebp);  // 00477C3F push ebp
    c.ecx = c.esp + 0x28u;  // 00477C40 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00477C44 push ecx
    c.eax = 0xD786B4Cu;  // 00477C45 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00477C4A push eax
    c.edx = c.esp + 0x20u;  // 00477C4B lea edx, [esp+0x20]
    Push(c, c.edx);  // 00477C4F push edx
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 00477C50 mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011F5D0, 0x00477C5A);  // 00477C55 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00477C5A add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00477C5D lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 00477C61 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x00477C6B);  // 00477C66 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 00477C6B mov ecx, [esp+0x2C]
    c.eax = 0u;  // 00477C6F xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 00477C73 setnle al
    if (c.eax == c.ebp) goto loc_00477D83;  // 00477C78 jz 0x00477D83
    c.esi = 0x1u;  // 00477C7E mov esi, 0x01
loc_00477C83:
    c.ebx = c.esi - 0x1u;  // 00477C83 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 00477C88 jnb 0x00477C92
        c.eax = R32(c.esp + 0x24u);  // 00477C8A mov eax, [esp+0x24]
        c.eax = c.eax + c.ebp;  // 00477C8E add eax, ebp
        goto loc_00477CA7;  // 00477C90 jmp 0x00477CA7
    }
    c.ecx = c.esi + 0x3u;  // 00477C92 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00477C95 push ecx
    Push(c, c.esi);  // 00477C96 push esi
    c.ecx = c.esp + 0x2Cu;  // 00477C97 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00477CA0);  // 00477C9B call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 00477CA0 mov edx, [esp+0x24]
    c.eax = c.edx + c.ebp * 1;  // 00477CA4 lea eax, [edx+ebp*1]
loc_00477CA7:
    c.eax = R32(c.eax);  // 00477CA7 mov eax, [eax]
    Push(c, 0x0u);  // 00477CA9 push 0x00
    Push(c, c.eax);  // 00477CAB push eax
    CallAt(c, R32(0x922520u), 0x00477CB2);  // 00477CAC call [0x00922520]
    c.esp = c.esp + 0x8u;  // 00477CB2 add esp, 0x08
    Push(c, 0x7F6000u);  // 00477CB5 push 0x7F6000
    Push(c, c.ecx);  // 00477CBA push ecx
    c.edi = c.eax;  // 00477CBB mov edi, eax
    c.eax = c.esp;  // 00477CBD mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00477CBF mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 00477CC3 mov [eax], edi
    CallAt(c, 0x0011E750, 0x00477CCA);  // 00477CC5 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00477CCA add esp, 0x08
    Push(c, 0x82DDA8u);  // 00477CCD push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00477CD2 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00477CDB);  // 00477CD6 call 0x0011EB50
    ua = c.ebx; ub = R32(c.esp + 0x2Cu);
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 00477CDF mov byte ptr [esp+0x38], 0x05
    if (ua < ub) {  // 00477CE4 jnb 0x00477CEF
        c.eax = R32(c.esp + 0x24u);  // 00477CE6 mov eax, [esp+0x24]
        c.ecx = c.eax + c.ebp * 1;  // 00477CEA lea ecx, [eax+ebp*1]
        goto loc_00477D04;  // 00477CED jmp 0x00477D04
    }
    c.ecx = c.esi + 0x3u;  // 00477CEF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00477CF2 push ecx
    Push(c, c.esi);  // 00477CF3 push esi
    c.ecx = c.esp + 0x2Cu;  // 00477CF4 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00477CFD);  // 00477CF8 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 00477CFD mov edx, [esp+0x24]
    c.ecx = c.edx + c.ebp * 1;  // 00477D01 lea ecx, [edx+ebp*1]
loc_00477D04:
    c.eax = c.esp + 0x20u;  // 00477D04 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00477D08 push eax
    CallAt(c, 0x00119E50, 0x00477D0E);  // 00477D09 call 0x00119E50
    Push(c, 0x0u);  // 00477D0E push 0x00
    Push(c, 0x0u);  // 00477D10 push 0x00
    c.ecx = c.esp + 0x24u;  // 00477D12 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00477D16 push ecx
    Push(c, c.eax);  // 00477D17 push eax
    W8(c.esp + 0x48u, uint8_t(0x6u));  // 00477D18 mov byte ptr [esp+0x48], 0x06
    CallAt(c, R32(0x9221CCu), 0x00477D23);  // 00477D1D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00477D23 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 00477D29 mov [esp+0x18], eax
    if (ua == ub) {  // 00477D2D jnz 0x00477D37
        W32(c.esp + 0x18u, 0x0u);  // 00477D2F mov dword ptr [esp+0x18], 0x00
    }
    c.edx = c.esp + 0x18u;  // 00477D37 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00477D3B push edx
    Push(c, c.edi);  // 00477D3C push edi
    CallAt(c, R32(0x922688u), 0x00477D43);  // 00477D3D call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00477D43 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 00477D46 lea ecx, [esp+0x20]
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 00477D4A mov byte ptr [esp+0x38], 0x05
    CallAt(c, 0x0011D640, 0x00477D54);  // 00477D4F call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00477D54 lea ecx, [esp+0x1C]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 00477D58 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x00477D62);  // 00477D5D call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 00477D62 mov ecx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 00477D66 inc esi
    c.edx = 0u;  // 00477D67 xor edx, edx
    c.eax = c.esi - 0x1u;  // 00477D69 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 00477D6C add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00477D71 setl dl
    c.eax = c.edx;  // 00477D74 mov eax, edx
    if (c.eax != 0) goto loc_00477C83;  // 00477D78 jnz 0x00477C83
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00477D7E or ebx, 0xFFFFFFFF
    c.ebp = 0u;  // 00477D81 xor ebp, ebp
loc_00477D83:
    c.eax = R32(c.esp + 0x24u);  // 00477D83 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x38u, c.ebx);  // 00477D89 mov [esp+0x38], ebx
    if (ua != ub) {  // 00477D8D jz 0x00477D98
        Push(c, c.eax);  // 00477D8F push eax
        CallAt(c, 0x002F5E10, 0x00477D95);  // 00477D90 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00477D95 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 00477D98 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 00477D9C pop edi
    c.esi = Pop(c);  // 00477D9D pop esi
    c.ebp = Pop(c);  // 00477D9E pop ebp
    W32(c.fs_base, c.ecx);  // 00477D9F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00477DA6 pop ebx
    c.esp = c.esp + 0x2Cu;  // 00477DA7 add esp, 0x2C
    return Ret(c);  // 00477DAA ret
}

// BroLvl_oran_Slot_E2A39A33_DynArray_Resize (0047B180): calls ScrField_Slot_E2A39A33 (2 times), DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_GetString, ScrField_Slot_E2A39A33 (2 times), DynArray_Resize, the script interface's Scr_QueueNotify, Scr_WaitFrames, ScrField_Slot_E2A39A33, DynArray_Resize, the script interface's GScr_Delete, ScrField_Slot_E2A39A33, PtrArray_EraseAt_ORAN (notify hashes 0xFFFFFFFF, 0xD91E5C5B, 0x78DBE561); in an SEH frame, its script strings released
void BroLvl_oran_Slot_E2A39A33_DynArray_Resize(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0047B180 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0047B186 push 0xFFFFFFFF
    Push(c, 0x3406F2u);  // 0047B188 push 0x3406F2
    Push(c, c.eax);  // 0047B18D push eax
    W32(c.fs_base, c.esp);  // 0047B18E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 0047B195 push ebx
    Push(c, c.ebp);  // 0047B196 push ebp
    Push(c, c.esi);  // 0047B197 push esi
    Push(c, c.edi);  // 0047B198 push edi
    c.ebx = R32(c.esp + 0x20u);  // 0047B199 mov ebx, [esp+0x20]
    W32(c.esp + 0x18u, 0x0u);  // 0047B19D mov dword ptr [esp+0x18], 0x00
    c.esi = 0u;  // 0047B1A5 xor esi, esi
loc_0047B1A7:
    Push(c, c.ecx);  // 0047B1A7 push ecx
    c.eax = c.esp;  // 0047B1A8 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0047B1AA mov [esp+0x24], esp
    W32(c.eax, c.ebx);  // 0047B1AE mov [eax], ebx
    CallAt(c, 0x00146C40, 0x0047B1B5);  // 0047B1B0 call 0x00146C40
    c.eax = R32(c.eax + 0x8u);  // 0047B1B5 mov eax, [eax+0x08]
    c.ecx = 0u;  // 0047B1B8 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0047B1BA add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0047B1BF setl cl
    c.eax = c.ecx;  // 0047B1C2 mov eax, ecx
    if (c.eax == 0) goto loc_0047B235;  // 0047B1C6 jz 0x0047B235
    c.edx = c.esp + 0x24u;  // 0047B1C8 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0047B1CC push edx
    Push(c, c.ecx);  // 0047B1CD push ecx
    c.eax = c.esp;  // 0047B1CE mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0047B1D0 mov [esp+0x28], esp
    W32(c.eax, c.ebx);  // 0047B1D4 mov [eax], ebx
    CallAt(c, 0x00146C40, 0x0047B1DB);  // 0047B1D6 call 0x00146C40
    c.edi = c.eax;  // 0047B1DB mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 0047B1DD mov eax, [edi+0x08]
    c.esp = c.esp + 0x4u;  // 0047B1E0 add esp, 0x04
    if (c.esi < c.eax) {  // 0047B1E5 jnb 0x0047B1EE
        c.eax = R32(c.edi);  // 0047B1E7 mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 0047B1E9 lea eax, [eax+esi*4]
        goto loc_0047B202;  // 0047B1EC jmp 0x0047B202
    }
    c.eax = c.esi + 0x1u;  // 0047B1EE lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0047B1F1 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0047B1F4 push ecx
    Push(c, c.eax);  // 0047B1F5 push eax
    c.ecx = c.edi;  // 0047B1F6 mov ecx, edi
    CallAt(c, 0x00015A90, 0x0047B1FD);  // 0047B1F8 call 0x00015A90
    c.edx = R32(c.edi);  // 0047B1FD mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 0047B1FF lea eax, [edx+esi*4]
loc_0047B202:
    c.eax = R32(c.eax);  // 0047B202 mov eax, [eax]
    Push(c, c.eax);  // 0047B204 push eax
    CallAt(c, 0x0011DB20, 0x0047B20A);  // 0047B205 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0047B20A add esp, 0x04
    if (c.eax == 0) {  // 0047B20F jnz 0x0047B216
        c.eax = 0x922E94u;  // 0047B211 mov eax, 0x922E94
    }
    Push(c, 0xD91E5C5Bu);  // 0047B216 push 0xD91E5C5B
    c.ecx = c.eax;  // 0047B21B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0047B222);  // 0047B21D call 0x00458DA0
    Push(c, c.eax);  // 0047B222 push eax
    CallAt(c, 0x0011D820, 0x0047B228);  // 0047B223 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 0047B228 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0047B235;  // 0047B22D jnz 0x0047B235
    c.esi = c.esi + 1u;  // 0047B22F inc esi
    goto loc_0047B1A7;  // 0047B230 jmp 0x0047B1A7
loc_0047B235:
    Push(c, c.ecx);  // 0047B235 push ecx
    c.eax = c.esp;  // 0047B236 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0047B238 mov [esp+0x24], esp
    W32(c.eax, c.ebx);  // 0047B23C mov [eax], ebx
    CallAt(c, 0x00146C40, 0x0047B243);  // 0047B23E call 0x00146C40
    c.ecx = R32(c.eax + 0x8u);  // 0047B243 mov ecx, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 0047B246 add esp, 0x04
    if (c.esi == c.ecx) goto loc_0047B320;  // 0047B24B jz 0x0047B320
    if (c.esi == R32(0x922EC0u)) goto loc_0047B320;  // 0047B257 jz 0x0047B320
    if (c.esi == 0) goto loc_0047B320;  // 0047B25F jz 0x0047B320
    Push(c, c.ecx);  // 0047B265 push ecx
    c.eax = c.esp;  // 0047B266 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0047B268 mov [esp+0x24], esp
    W32(c.eax, c.ebx);  // 0047B26C mov [eax], ebx
    CallAt(c, 0x00146C40, 0x0047B273);  // 0047B26E call 0x00146C40
    c.edi = c.eax;  // 0047B273 mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 0047B275 mov eax, [edi+0x08]
    c.esp = c.esp + 0x4u;  // 0047B278 add esp, 0x04
    if (c.esi >= c.eax) {  // 0047B27D jb 0x0047B28E
        c.ecx = c.esi + 0x4u;  // 0047B27F lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0047B282 push ecx
        c.edx = c.esi + 0x1u;  // 0047B283 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0047B286 push edx
        c.ecx = c.edi;  // 0047B287 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0047B28E);  // 0047B289 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0047B28E mov eax, [edi]
    c.ebp = c.esi * 4;  // 0047B290 lea ebp, [esi*4]
    c.eax = c.eax + c.ebp;  // 0047B297 add eax, ebp
    c.eax = R32(c.eax);  // 0047B299 mov eax, [eax]
    Push(c, 0x78DBE561u);  // 0047B29B push 0x78DBE561
    Push(c, c.eax);  // 0047B2A0 push eax
    CallAt(c, R32(0x9221A4u), 0x0047B2A7);  // 0047B2A1 call [0x009221A4]
    Push(c, 0x0u);  // 0047B2A7 push 0x00
    CallAt(c, 0x0011E540, 0x0047B2AE);  // 0047B2A9 call 0x0011E540
    c.esp = c.esp + 0x8u;  // 0047B2AE add esp, 0x08
    c.eax = c.esp;  // 0047B2B1 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0047B2B3 mov [esp+0x24], esp
    W32(c.eax, c.ebx);  // 0047B2B7 mov [eax], ebx
    CallAt(c, 0x00146C40, 0x0047B2BE);  // 0047B2B9 call 0x00146C40
    c.edi = c.eax;  // 0047B2BE mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 0047B2C0 mov eax, [edi+0x08]
    c.esp = c.esp + 0x4u;  // 0047B2C3 add esp, 0x04
    if (c.esi >= c.eax) {  // 0047B2C8 jb 0x0047B2D9
        c.eax = c.esi + 0x4u;  // 0047B2CA lea eax, [esi+0x04]
        Push(c, c.eax);  // 0047B2CD push eax
        c.ecx = c.esi + 0x1u;  // 0047B2CE lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0047B2D1 push ecx
        c.ecx = c.edi;  // 0047B2D2 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0047B2D9);  // 0047B2D4 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0047B2D9 mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 0047B2DB add eax, ebp
    c.eax = R32(c.eax);  // 0047B2DD mov eax, [eax]
    Push(c, c.eax);  // 0047B2DF push eax
    CallAt(c, R32(0x922540u), 0x0047B2E6);  // 0047B2E0 call [0x00922540]
    c.eax = c.esp;  // 0047B2E6 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0047B2E8 mov [esp+0x24], esp
    W32(c.eax, c.ebx);  // 0047B2EC mov [eax], ebx
    CallAt(c, 0x00146C40, 0x0047B2F3);  // 0047B2EE call 0x00146C40
    c.edi = R32(c.eax + 0x8u);  // 0047B2F3 mov edi, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 0047B2F6 add esp, 0x04
    if (c.esi >= c.edi) goto loc_0047B320;  // 0047B2FB jnb 0x0047B320
    c.edx = R32(c.eax);  // 0047B2FD mov edx, [eax]
    c.edi = c.edx + c.edi * 4;  // 0047B2FF lea edi, [edx+edi*4]
    if (c.edx == c.edi) goto loc_0047B320;  // 0047B304 jz 0x0047B320
loc_0047B306:
    if (c.esi != 0) {  // 0047B308 jz 0x0047B314
        c.edx = c.edx + 0x4u;  // 0047B30A add edx, 0x04
        c.esi = c.esi - 1u;  // 0047B30D dec esi
        if (c.edx != c.edi) goto loc_0047B306;  // 0047B310 jnz 0x0047B306
        goto loc_0047B320;  // 0047B312 jmp 0x0047B320
    }
    if (c.edx == c.edi) goto loc_0047B320;  // 0047B316 jz 0x0047B320
    Push(c, c.edx);  // 0047B318 push edx
    c.ecx = c.eax;  // 0047B319 mov ecx, eax
    CallAt(c, 0x004AFB70, 0x0047B320);  // 0047B31B call 0x004AFB70
loc_0047B320:
    c.ecx = c.esp + 0x24u;  // 0047B320 lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0047B324 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047B331);  // 0047B32C call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0047B331 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0047B335 pop edi
    c.esi = Pop(c);  // 0047B336 pop esi
    c.ebp = Pop(c);  // 0047B337 pop ebp
    W32(c.fs_base, c.ecx);  // 0047B338 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0047B33F pop ebx
    c.esp = c.esp + 0xCu;  // 0047B340 add esp, 0x0C
    return Ret(c);  // 0047B343 ret
}

// BroLvl_oran_Default_DBCF23C0_AxisSafeSpots (0048196D): calls ScrField_Default_DBCF23C0, BroLvl_oran_AxisSafeSpots, the script interface's GScr_IsAlive, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_DistanceSquared, BroLvl_oran_FacePoint, ScrField_Default_DBCF23C0, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Vehicle_SetTurretTargetEnt, Scr_Wait, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_Wait, a tail jump to 0x481943
void BroLvl_oran_Default_DBCF23C0_AxisSafeSpots(X86Context& c) {
    double da = 0, db = 0;
    goto loc_0048196D;
loc_00481943:
    Push(c, c.ecx);  // 00481943 push ecx
    c.eax = c.esp;  // 00481944 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00481946 mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 0048194A mov [eax], ebp
    CallAt(c, 0x0012D210, 0x00481951);  // 0048194C call 0x0012D210
    W8(c.eax, uint8_t(0x0u));  // 00481951 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 00481954 mov eax, esp
    W32(c.eax, c.ebp);  // 00481956 mov [eax], ebp
    c.eax = c.esp + 0x28u;  // 00481958 lea eax, [esp+0x28]
    W32(c.esp + 0x18u, c.esp);  // 0048195C mov [esp+0x18], esp
    Push(c, c.eax);  // 00481960 push eax
    CallAt(c, 0x0047A8E0, 0x00481966);  // 00481961 call 0x0047A8E0
    c.edi = R32(c.eax);  // 00481966 mov edi, [eax]
    c.esp = c.esp + 0x8u;  // 00481968 add esp, 0x08
    goto loc_00481970;  // 0048196B jmp 0x00481970
loc_0048196D:
    c.ecx = c.ecx;  // 0048196D lea ecx, [ecx]
loc_00481970:
    Push(c, c.edi);  // 00481970 push edi
    CallAt(c, R32(0x922214u), 0x00481977);  // 00481971 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00481977 add esp, 0x04
    if (c.eax == 0) goto loc_00481AE6;  // 0048197C jz 0x00481AE6
    Push(c, c.edi);  // 00481982 push edi
    CallAt(c, R32(0x922210u), 0x00481989);  // 00481983 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00481989 add esp, 0x04
    if (c.eax == 0) goto loc_00481AE6;  // 0048198E jz 0x00481AE6
    c.eax = R32(0x8C627Cu);  // 00481994 mov eax, [0x008C627C]
    W32(c.esp + 0x10u, c.eax);  // 00481999 mov [esp+0x10], eax
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0048199D movss xmm0, dword ptr [esp+0x10]
    c.ecx = c.esp + 0x4Cu;  // 004819A3 lea ecx, [esp+0x4C]
    W32(c.esp + 0x14u, c.eax);  // 004819A7 mov [esp+0x14], eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 004819AB mulss xmm0, [esp+0x14]
    Push(c, c.edi);  // 004819B1 push edi
    Push(c, c.ecx);  // 004819B2 push ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004819B3 movss [esp+0x20], xmm0
    CallAt(c, R32(0x922B20u), 0x004819BF);  // 004819B9 call [0x00922B20]
    c.edx = R32(c.eax);  // 004819BF mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 004819C1 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 004819C5 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 004819C8 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 004819CC mov edx, [eax+0x08]
    c.eax = c.esp + 0x60u;  // 004819CF lea eax, [esp+0x60]
    Push(c, c.ebp);  // 004819D3 push ebp
    Push(c, c.eax);  // 004819D4 push eax
    W32(c.esp + 0x40u, c.edx);  // 004819D5 mov [esp+0x40], edx
    CallAt(c, R32(0x922B20u), 0x004819DF);  // 004819D9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004819DF mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 004819E1 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 004819E5 mov edx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 004819E8 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 004819EC mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 004819EF lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004819F3 push ecx
    c.edx = c.esp + 0x48u;  // 004819F4 lea edx, [esp+0x48]
    Push(c, c.edx);  // 004819F8 push edx
    W32(c.esp + 0x54u, c.eax);  // 004819F9 mov [esp+0x54], eax
    CallAt(c, R32(0x92226Cu), 0x00481A03);  // 004819FD call [0x0092226C]
    c.eax = R32(c.esp + 0x30u);  // 00481A03 mov eax, [esp+0x30]
    W32(c.esp + 0x2Cu, c.eax);  // 00481A07 mov [esp+0x2C], eax
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 00481A0B fld [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 00481A0F add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00481A12 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00481A14 fstp st0
    if (da > db) {  // 00481A16 jbe 0x00481A1F
        c.eax = 0x1u;  // 00481A18 mov eax, 0x01
        goto loc_00481A21;  // 00481A1D jmp 0x00481A21
    }
    c.eax = 0u;  // 00481A1F xor eax, eax
loc_00481A21:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00481A21 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00481A2C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00481AE6;  // 00481A30 jnp 0x00481AE6
    Push(c, c.ecx);  // 00481A36 push ecx
    c.eax = c.esp;  // 00481A37 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00481A39 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00481A3D push ecx
    W32(c.eax, c.edi);  // 00481A3E mov [eax], edi
    c.eax = c.esp;  // 00481A40 mov eax, esp
    c.ecx = c.esp + 0x17u;  // 00481A42 lea ecx, [esp+0x17]
    W32(c.esp + 0x1Cu, c.esp);  // 00481A46 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00481A4A push ecx
    W32(c.eax, c.ebp);  // 00481A4B mov [eax], ebp
    CallAt(c, 0x00466C40, 0x00481A52);  // 00481A4D call 0x00466C40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00481A52 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00481A54 add esp, 0x0C
    if ((c.ecx & 0xFF) != 0) goto loc_00481AE6;  // 00481A59 jnz 0x00481AE6
    Push(c, c.ecx);  // 00481A5F push ecx
    c.eax = c.esp;  // 00481A60 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00481A62 mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 00481A66 mov [eax], ebp
    CallAt(c, 0x0012D210, 0x00481A6D);  // 00481A68 call 0x0012D210
    Push(c, c.edi);  // 00481A6D push edi
    W8(c.eax, uint8_t(0x1u));  // 00481A6E mov byte ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x00481A76);  // 00481A71 call 0x0011DB20
    c.esi = c.eax;  // 00481A76 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00481A78 add esp, 0x08
    if (c.esi == 0) {  // 00481A7D jnz 0x00481A84
        c.esi = 0x922E94u;  // 00481A7F mov esi, 0x922E94
    }
    Push(c, 0xA3E9607Cu);  // 00481A84 push 0xA3E9607C
    c.ecx = c.esi;  // 00481A89 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00481A90);  // 00481A8B call 0x0011DB70
    if (c.eax == 0) {  // 00481A92 jnz 0x00481AAF
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00481A94 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x1Cu, uint8_t((c.edx & 0xFF)));  // 00481A9A mov byte ptr [esp+0x1C], dl
        c.eax = R32(c.esp + 0x1Cu);  // 00481A9E mov eax, [esp+0x1C]
        Push(c, c.eax);  // 00481AA2 push eax
        Push(c, 0xA3E9607Cu);  // 00481AA3 push 0xA3E9607C
        c.ecx = c.esi;  // 00481AA8 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00481AAF);  // 00481AAA call 0x0011EA10
    }
    c.xmm[0] = X86Xmm{};  // 00481AAF xorps xmm0, xmm0
    c.ecx = c.esp + 0x40u;  // 00481AB2 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00481AB6 push ecx
    Push(c, c.edi);  // 00481AB7 push edi
    Push(c, c.ebp);  // 00481AB8 push ebp
    W8(c.eax, uint8_t(0x1u));  // 00481AB9 mov byte ptr [eax], 0x01
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00481ABC movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00481AC2 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00481AC8 movss [esp+0x54], xmm0
    CallAt(c, R32(0x9228CCu), 0x00481AD4);  // 00481ACE call [0x009228CC]
    Push(c, 0x3D4CCCCDu);  // 00481AD4 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x00481ADE);  // 00481AD9 call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 00481ADE add esp, 0x10
    goto loc_00481970;  // 00481AE1 jmp 0x00481970
loc_00481AE6:
    Push(c, c.edi);  // 00481AE6 push edi
    CallAt(c, R32(0x922214u), 0x00481AED);  // 00481AE7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00481AED add esp, 0x04
    if (c.eax != 0) {  // 00481AF2 jz 0x00481B36
        Push(c, c.edi);  // 00481AF4 push edi
        CallAt(c, 0x0011DB20, 0x00481AFA);  // 00481AF5 call 0x0011DB20
        c.esi = c.eax;  // 00481AFA mov esi, eax
        c.esp = c.esp + 0x4u;  // 00481AFC add esp, 0x04
        if (c.esi == 0) {  // 00481B01 jnz 0x00481B08
            c.esi = 0x922E94u;  // 00481B03 mov esi, 0x922E94
        }
        Push(c, 0xA3E9607Cu);  // 00481B08 push 0xA3E9607C
        c.ecx = c.esi;  // 00481B0D mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00481B14);  // 00481B0F call 0x0011DB70
        if (c.eax == 0) {  // 00481B16 jnz 0x00481B33
            SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00481B18 mov dl, byte ptr [0x00922ED0]
            W8(c.esp + 0x20u, uint8_t((c.edx & 0xFF)));  // 00481B1E mov byte ptr [esp+0x20], dl
            c.eax = R32(c.esp + 0x20u);  // 00481B22 mov eax, [esp+0x20]
            Push(c, c.eax);  // 00481B26 push eax
            Push(c, 0xA3E9607Cu);  // 00481B27 push 0xA3E9607C
            c.ecx = c.esi;  // 00481B2C mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00481B33);  // 00481B2E call 0x0011EA10
        }
        W8(c.eax, uint8_t(0x0u));  // 00481B33 mov byte ptr [eax], 0x00
    }
    Push(c, 0x3D4CCCCDu);  // 00481B36 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x00481B40);  // 00481B3B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00481B40 add esp, 0x04
    goto loc_00481943;  // 00481B43 jmp 0x00481943
}

// BroLvl_oran_DisconnectPaths_ScrEnt_GetTargetname (004835F0): calls the script interface's GScr_DisconnectPaths, ScrCall_ScrEnt_GetTargetname (2 times), Scr_HashScriptString, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_oran_Event1Axis, the script interface's Scr_QueueNotify, the script interface's GScr_DisconnectPaths (notify hashes 0xFFFFFFFF, 0x2D302553); threads of BroLvl_oran_SquadExitSpots; in an SEH frame, its script strings released
void BroLvl_oran_DisconnectPaths_ScrEnt_GetTargetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004835F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004835F6 push 0xFFFFFFFF
    Push(c, 0x340EA8u);  // 004835F8 push 0x340EA8
    Push(c, c.eax);  // 004835FD push eax
    W32(c.fs_base, c.esp);  // 004835FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00483605 sub esp, 0x08
    Push(c, c.ebx);  // 00483608 push ebx
    Push(c, c.esi);  // 00483609 push esi
    c.esi = R32(c.esp + 0x20u);  // 0048360A mov esi, [esp+0x20]
    Push(c, c.edi);  // 0048360E push edi
    Push(c, c.esi);  // 0048360F push esi
    CallAt(c, R32(0x922570u), 0x00483616);  // 00483610 call [0x00922570]
    c.esp = c.esp + 0x4u;  // 00483616 add esp, 0x04
    c.eax = c.esp + 0xCu;  // 00483619 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0048361D push eax
    c.ecx = c.esp + 0x28u;  // 0048361E lea ecx, [esp+0x28]
    CallAt(c, 0x00119EF0, 0x00483627);  // 00483622 call 0x00119EF0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0xCu;  // 0048362A lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0048362E setnz bl
    CallAt(c, 0x0011D640, 0x00483636);  // 00483631 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004837A1;  // 00483638 jz 0x004837A1
    c.ecx = c.esp + 0xCu;  // 0048363E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00483642 push ecx
    c.ecx = c.esp + 0x28u;  // 00483643 lea ecx, [esp+0x28]
    CallAt(c, 0x00119EF0, 0x0048364C);  // 00483647 call 0x00119EF0
    Push(c, c.eax);  // 0048364C push eax
    c.edx = c.esp + 0x14u;  // 0048364D lea edx, [esp+0x14]
    Push(c, c.edx);  // 00483651 push edx
    W32(c.esp + 0x24u, 0x2u);  // 00483652 mov dword ptr [esp+0x24], 0x02
    CallAt(c, 0x0011D8B0, 0x0048365F);  // 0048365A call 0x0011D8B0
    c.edi = R32(c.eax);  // 0048365F mov edi, [eax]
    c.esp = c.esp + 0x8u;  // 00483661 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00483664 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00483668 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00483675);  // 00483670 call 0x0011D640
    if (c.edi != 0x18DAB309u) goto loc_0048378A;  // 0048367B jnz 0x0048378A
    Push(c, 0xCu);  // 00483681 push 0x0C
    CallAt(c, R32(0x922928u), 0x00483689);  // 00483683 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00483689 add esp, 0x04
    if (c.eax != 0) {  // 0048368E jz 0x004836A2
        W32(c.eax, 0x7F5BA0u);  // 00483690 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x46CD00u);  // 00483696 mov dword ptr [eax+0x04], 0x46CD00
        W32(c.eax + 0x8u, c.esi);  // 0048369D mov [eax+0x08], esi
        goto loc_004836A4;  // 004836A0 jmp 0x004836A4
    }
    c.eax = 0u;  // 004836A2 xor eax, eax
loc_004836A4:
    Push(c, 0x0u);  // 004836A4 push 0x00
    Push(c, c.eax);  // 004836A6 push eax
    Push(c, c.esi);  // 004836A7 push esi
    Push(c, 0x0u);  // 004836A8 push 0x00
    Push(c, 0x0u);  // 004836AA push 0x00
    Push(c, 0x0u);  // 004836AC push 0x00
    CallAt(c, R32(0x92216Cu), 0x004836B4);  // 004836AE call [0x0092216C]
    Push(c, 0xCu);  // 004836B4 push 0x0C
    CallAt(c, R32(0x922928u), 0x004836BC);  // 004836B6 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 004836BC add esp, 0x1C
    if (c.eax != 0) {  // 004836C1 jz 0x004836D5
        W32(c.eax, 0x7F5BA0u);  // 004836C3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x481B50u);  // 004836C9 mov dword ptr [eax+0x04], 0x481B50
        W32(c.eax + 0x8u, c.esi);  // 004836D0 mov [eax+0x08], esi
        goto loc_004836D7;  // 004836D3 jmp 0x004836D7
    }
    c.eax = 0u;  // 004836D5 xor eax, eax
loc_004836D7:
    Push(c, 0x0u);  // 004836D7 push 0x00
    Push(c, c.eax);  // 004836D9 push eax
    Push(c, c.esi);  // 004836DA push esi
    Push(c, 0x0u);  // 004836DB push 0x00
    Push(c, 0x0u);  // 004836DD push 0x00
    Push(c, 0x0u);  // 004836DF push 0x00
    CallAt(c, R32(0x92216Cu), 0x004836E7);  // 004836E1 call [0x0092216C]
    Push(c, 0xCu);  // 004836E7 push 0x0C
    CallAt(c, R32(0x922928u), 0x004836EF);  // 004836E9 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 004836EF add esp, 0x1C
    if (c.eax != 0) {  // 004836F4 jz 0x00483708
        W32(c.eax, 0x7F5BA0u);  // 004836F6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x47F820u);  // 004836FC mov dword ptr [eax+0x04], 0x47F820
        W32(c.eax + 0x8u, c.esi);  // 00483703 mov [eax+0x08], esi
        goto loc_0048370A;  // 00483706 jmp 0x0048370A
    }
    c.eax = 0u;  // 00483708 xor eax, eax
loc_0048370A:
    Push(c, 0x0u);  // 0048370A push 0x00
    Push(c, c.eax);  // 0048370C push eax
    Push(c, c.esi);  // 0048370D push esi
    Push(c, 0x0u);  // 0048370E push 0x00
    Push(c, 0x0u);  // 00483710 push 0x00
    Push(c, 0x0u);  // 00483712 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0048371A);  // 00483714 call [0x0092216C]
    c.eax = R32(0x921D04u);  // 0048371A mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 0048371F add esp, 0x18
    if (c.eax != 0) {  // 00483724 jz 0x0048372B
        c.eax = c.eax + 0x4u;  // 00483726 add eax, 0x04
        goto loc_0048372D;  // 00483729 jmp 0x0048372D
    }
    c.eax = 0u;  // 0048372B xor eax, eax
loc_0048372D:
    c.edi = R32(c.eax);  // 0048372D mov edi, [eax]
    Push(c, 0xCu);  // 0048372F push 0x0C
    CallAt(c, R32(0x922928u), 0x00483737);  // 00483731 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00483737 add esp, 0x04
    if (c.eax != 0) {  // 0048373C jz 0x00483750
        W32(c.eax, 0x7F5BA0u);  // 0048373E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x472030u);  // 00483744 mov dword ptr [eax+0x04], 0x472030
        W32(c.eax + 0x8u, c.edi);  // 0048374B mov [eax+0x08], edi
        goto loc_00483752;  // 0048374E jmp 0x00483752
    }
    c.eax = 0u;  // 00483750 xor eax, eax
loc_00483752:
    Push(c, 0x0u);  // 00483752 push 0x00
    Push(c, c.eax);  // 00483754 push eax
    Push(c, c.edi);  // 00483755 push edi
    Push(c, 0x0u);  // 00483756 push 0x00
    Push(c, 0x0u);  // 00483758 push 0x00
    Push(c, 0x0u);  // 0048375A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00483762);  // 0048375C call [0x0092216C]
    c.eax = R32(0x921D04u);  // 00483762 mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 00483767 add esp, 0x18
    if (c.eax != 0) {  // 0048376C jz 0x00483773
        c.eax = c.eax + 0x4u;  // 0048376E add eax, 0x04
        goto loc_00483775;  // 00483771 jmp 0x00483775
    }
    c.eax = 0u;  // 00483773 xor eax, eax
loc_00483775:
    c.eax = R32(c.eax);  // 00483775 mov eax, [eax]
    Push(c, c.ecx);  // 00483777 push ecx
    c.ecx = c.esp;  // 00483778 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0048377A mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 0048377E mov [ecx], eax
    CallAt(c, 0x0047DED0, 0x00483785);  // 00483780 call 0x0047DED0
    c.esp = c.esp + 0x4u;  // 00483785 add esp, 0x04
    goto loc_004837A1;  // 00483788 jmp 0x004837A1
loc_0048378A:
    if (c.edi != 0x18DAB30Au) goto loc_004837A1;  // 00483790 jnz 0x004837A1
    Push(c, 0x2D302553u);  // 00483792 push 0x2D302553
    Push(c, c.esi);  // 00483797 push esi
    CallAt(c, R32(0x9221A4u), 0x0048379E);  // 00483798 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0048379E add esp, 0x08
loc_004837A1:
    Push(c, c.esi);  // 004837A1 push esi
    CallAt(c, R32(0x922570u), 0x004837A8);  // 004837A2 call [0x00922570]
    c.ecx = R32(c.esp + 0x18u);  // 004837A8 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004837AC add esp, 0x04
    c.edi = Pop(c);  // 004837AF pop edi
    c.esi = Pop(c);  // 004837B0 pop esi
    W32(c.fs_base, c.ecx);  // 004837B1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004837B8 pop ebx
    c.esp = c.esp + 0x14u;  // 004837B9 add esp, 0x14
    return Ret(c);  // 004837BC ret
}

// BroLvl_oran_OutroNodes (00494F70): calls the script interface's Scr_EndOn, ScrCall_ScrEnt_GetAnimname ("outro_"), the script interface's GScr_GetNode ("targetname"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, Scr_Wait, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; sets to 1 the byte +0x88 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_OutroNodes(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00494F70 push ebp
    c.ebp = c.esp;  // 00494F71 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 00494F73 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 00494F76 push 0xFFFFFFFF
    Push(c, 0x341DB5u);  // 00494F78 push 0x341DB5
    c.eax = R32(c.fs_base);  // 00494F7D mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00494F83 push eax
    W32(c.fs_base, c.esp);  // 00494F84 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x68u;  // 00494F8B sub esp, 0x68
    c.eax = R32(0x921D04u);  // 00494F8E mov eax, [0x00921D04]
    Push(c, c.ebx);  // 00494F93 push ebx
    Push(c, c.esi);  // 00494F94 push esi
    c.esi = 0u;  // 00494F95 xor esi, esi
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 00494F99 push edi
    if (ua != ub) {  // 00494F9A jz 0x00494FA1
        c.eax = c.eax + 0x4u;  // 00494F9C add eax, 0x04
        goto loc_00494FA3;  // 00494F9F jmp 0x00494FA3
    }
    c.eax = 0u;  // 00494FA1 xor eax, eax
loc_00494FA3:
    c.eax = R32(c.eax);  // 00494FA3 mov eax, [eax]
    Push(c, 0xB909BCA2u);  // 00494FA5 push 0xB909BCA2
    Push(c, c.eax);  // 00494FAA push eax
    CallAt(c, R32(0x922188u), 0x00494FB1);  // 00494FAB call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00494FB1 add esp, 0x08
    Push(c, 0x7FB5FCu);  // 00494FB4 push 0x7FB5FC
    c.ecx = c.esp + 0x14u;  // 00494FB9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00494FC2);  // 00494FBD call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 00494FC2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00494FC6 push eax
    c.ecx = c.ebp + 0x8u;  // 00494FC7 lea ecx, [ebp+0x08]
    W32(c.esp + 0x80u, c.esi);  // 00494FCA mov [esp+0x80], esi
    CallAt(c, 0x0011A170, 0x00494FD6);  // 00494FD1 call 0x0011A170
    Push(c, c.eax);  // 00494FD6 push eax
    c.ecx = c.esp + 0x14u;  // 00494FD7 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00494FDB push ecx
    c.edx = c.esp + 0x24u;  // 00494FDC lea edx, [esp+0x24]
    Push(c, c.edx);  // 00494FE0 push edx
    W8(c.esp + 0x88u, uint8_t(0x1u));  // 00494FE1 mov byte ptr [esp+0x88], 0x01
    CallAt(c, 0x0011E340, 0x00494FEE);  // 00494FE9 call 0x0011E340
    c.esp = c.esp + 0xCu;  // 00494FEE add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 00494FF1 lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t(0x4u));  // 00494FF5 mov byte ptr [esp+0x7C], 0x04
    CallAt(c, 0x0011D640, 0x00494FFF);  // 00494FFA call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00494FFF lea ecx, [esp+0x10]
    W8(c.esp + 0x7Cu, uint8_t(0x3u));  // 00495003 mov byte ptr [esp+0x7C], 0x03
    CallAt(c, 0x0011D640, 0x0049500D);  // 00495008 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0049500D push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00495012 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0049501B);  // 00495016 call 0x0011EB50
    Push(c, c.esi);  // 0049501B push esi
    Push(c, c.esi);  // 0049501C push esi
    c.eax = c.esp + 0x1Cu;  // 0049501D lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00495021 push eax
    c.ecx = c.esp + 0x28u;  // 00495022 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00495026 push ecx
    W8(c.esp + 0x8Cu, uint8_t(0x5u));  // 00495027 mov byte ptr [esp+0x8C], 0x05
    CallAt(c, R32(0x9221CCu), 0x00495035);  // 0049502F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00495035 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0xCu, c.eax);  // 0049503B mov [esp+0x0C], eax
    if (ua == ub) {  // 0049503F jnz 0x00495045
        W32(c.esp + 0xCu, c.esi);  // 00495041 mov [esp+0x0C], esi
    }
    c.ecx = c.esp + 0x14u;  // 00495045 lea ecx, [esp+0x14]
    W8(c.esp + 0x7Cu, uint8_t(0x3u));  // 00495049 mov byte ptr [esp+0x7C], 0x03
    CallAt(c, 0x0011D640, 0x00495053);  // 0049504E call 0x0011D640
    c.edi = R32(c.ebp + 0x8u);  // 00495053 mov edi, [ebp+0x08]
    c.edx = c.esp + 0xCu;  // 00495056 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0049505A push edx
    Push(c, c.edi);  // 0049505B push edi
    CallAt(c, R32(0x922688u), 0x00495062);  // 0049505C call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00495062 add esp, 0x08
    c.eax = 0x32304Cu;  // 00495065 mov eax, 0x32304C
    Push(c, c.eax);  // 0049506A push eax
    Push(c, c.ecx);  // 0049506B push ecx
    c.eax = c.esp;  // 0049506C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0049506E mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 00495072 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00495079);  // 00495074 call 0x0011E570
    Push(c, 0x3E800000u);  // 00495079 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00495083);  // 0049507E call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00495083 add esp, 0x0C
    W32(c.esp + 0x20u, 0x5BCA272Cu);  // 00495086 mov dword ptr [esp+0x20], 0x5BCA272C
    c.ebx = 0x54E3B2B6u;  // 0049508E mov ebx, 0x54E3B2B6
loc_00495093:
    c.eax = c.esp + 0x24u;  // 00495093 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00495097 push eax
    c.ecx = c.ebp + 0x8u;  // 00495098 lea ecx, [ebp+0x08]
    CallAt(c, 0x0011A170, 0x004950A0);  // 0049509B call 0x0011A170
    Push(c, c.eax);  // 004950A0 push eax
    c.ecx = c.esp + 0x2Cu;  // 004950A1 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004950A5 push ecx
    W8(c.esp + 0x84u, uint8_t(0x6u));  // 004950A6 mov byte ptr [esp+0x84], 0x06
    CallAt(c, 0x0011D8B0, 0x004950B3);  // 004950AE call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 004950B3 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004950B9 add esp, 0x08
    Push(c, c.eax);  // 004950BC push eax
    c.ecx = c.ecx + 0x19Cu;  // 004950BD add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004950C8);  // 004950C3 call 0x004641E0
    c.esi = c.eax;  // 004950C8 mov esi, eax
    c.edx = c.esp + 0x20u;  // 004950CA lea edx, [esp+0x20]
    Push(c, c.edx);  // 004950CE push edx
    c.eax = c.esp + 0x18u;  // 004950CF lea eax, [esp+0x18]
    Push(c, c.eax);  // 004950D3 push eax
    c.ecx = c.esi;  // 004950D4 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004950DB);  // 004950D6 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 004950DB mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 004950DE mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 004950E4 jnz 0x0049510D
        c.ecx = c.esp + 0x30u;  // 004950E6 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 004950EA push ecx
        c.edx = c.esp + 0x3Cu;  // 004950EB lea edx, [esp+0x3C]
        Push(c, c.edx);  // 004950EF push edx
        c.ecx = c.esi;  // 004950F0 mov ecx, esi
        W32(c.esp + 0x38u, 0x5BCA272Cu);  // 004950F2 mov dword ptr [esp+0x38], 0x5BCA272C
        W32(c.esp + 0x3Cu, 0x0u);  // 004950FA mov dword ptr [esp+0x3C], 0x00
        CallAt(c, 0x004608A0, 0x00495107);  // 00495102 call 0x004608A0
        c.eax = R32(c.eax);  // 00495107 mov eax, [eax]
        W32(c.esp + 0x14u, c.eax);  // 00495109 mov [esp+0x14], eax
    }
    c.esi = R32(c.eax + 0xCu);  // 0049510D mov esi, [eax+0x0C]
    c.eax = R32(c.esp + 0xCu);  // 00495110 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 00495114 push eax
    c.ecx = c.esp + 0x5Cu;  // 00495115 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00495119 push ecx
    CallAt(c, R32(0x922AC0u), 0x00495120);  // 0049511A call [0x00922AC0]
    c.edx = R32(c.eax);  // 00495120 mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 00495122 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 00495126 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 00495129 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0049512D mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x14u);  // 00495130 mov eax, [esp+0x14]
    Push(c, c.eax);  // 00495134 push eax
    c.ecx = c.esp + 0x70u;  // 00495135 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 00495139 push ecx
    W32(c.esp + 0x58u, c.edx);  // 0049513A mov [esp+0x58], edx
    CallAt(c, R32(0x922AB8u), 0x00495144);  // 0049513E call [0x00922AB8]
    c.edx = R32(c.eax);  // 00495144 mov edx, [eax]
    W32(c.esp + 0x5Cu, c.edx);  // 00495146 mov [esp+0x5C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0049514A mov ecx, [eax+0x04]
    W32(c.esp + 0x60u, c.ecx);  // 0049514D mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x8u);  // 00495151 mov edx, [eax+0x08]
    Push(c, c.esi);  // 00495154 push esi
    c.eax = c.esp + 0x54u;  // 00495155 lea eax, [esp+0x54]
    Push(c, c.eax);  // 00495159 push eax
    c.ecx = c.esp + 0x64u;  // 0049515A lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 0049515E push ecx
    Push(c, 0x54E3B2B6u);  // 0049515F push 0x54E3B2B6
    Push(c, c.edi);  // 00495164 push edi
    W32(c.esp + 0x78u, c.edx);  // 00495165 mov [esp+0x78], edx
    CallAt(c, R32(0x9224C0u), 0x0049516F);  // 00495169 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0049516F add esp, 0x24
    c.ecx = c.esp + 0x24u;  // 00495172 lea ecx, [esp+0x24]
    W8(c.esp + 0x7Cu, uint8_t(0x3u));  // 00495176 mov byte ptr [esp+0x7C], 0x03
    CallAt(c, 0x0011D640, 0x00495180);  // 0049517B call 0x0011D640
    Push(c, c.ebx);  // 00495180 push ebx
    Push(c, c.ecx);  // 00495181 push ecx
    c.eax = c.esp;  // 00495182 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00495184 mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 00495188 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0049518F);  // 0049518A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0049518F add esp, 0x08
    goto loc_00495093;  // 00495192 jmp 0x00495093
}

// BroLvl_oran_GetNode_DynArray_Resize_targetname (004A2045): calls the script interface's GScr_GetNode ("targetname", "node_event4_hanger2_moveup_4_"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("trigger_hanger2_plane_buzz"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_oran_DeleteHangarEntities; threads of BroLvl_oran_Event4PlaneBuzz, BroLvl_oran_Event4PlaneBuzzSpawn; in an SEH frame, its script strings released
void BroLvl_oran_GetNode_DynArray_Resize_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 004A2045 lea esp, [esp]
    c.esp = c.esp;  // 004A204C lea esp, [esp]
loc_004A2050:
    Push(c, 0x82DDA8u);  // 004A2050 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004A2055 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004A205E);  // 004A2059 call 0x0011EB50
    Push(c, c.esi);  // 004A205E push esi
    c.edx = c.esp + 0x14u;  // 004A205F lea edx, [esp+0x14]
    Push(c, 0x7FACE0u);  // 004A2063 push 0x7FACE0
    Push(c, c.edx);  // 004A2068 push edx
    W8(c.esp + 0x48u, uint8_t(0x18u));  // 004A2069 mov byte ptr [esp+0x48], 0x18
    CallAt(c, 0x0011A7D0, 0x004A2073);  // 004A206E call 0x0011A7D0
    Push(c, c.ebx);  // 004A2073 push ebx
    Push(c, c.ebx);  // 004A2074 push ebx
    c.ecx = c.esp + 0x28u;  // 004A2075 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004A2079 push ecx
    Push(c, c.eax);  // 004A207A push eax
    W8(c.esp + 0x58u, uint8_t(0x19u));  // 004A207B mov byte ptr [esp+0x58], 0x19
    CallAt(c, R32(0x9221CCu), 0x004A2086);  // 004A2080 call [0x009221CC]
    c.esp = c.esp + 0x1Cu;  // 004A2086 add esp, 0x1C
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 004A208C mov [esp+0x18], eax
    if (ua == ub) {  // 004A2090 jnz 0x004A2096
        W32(c.esp + 0x18u, c.ebx);  // 004A2092 mov [esp+0x18], ebx
    }
    c.edi = R32(0x921D04u);  // 004A2096 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x8D0u);  // 004A209C mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 004A20A2 add edi, 0x8C8
    if (c.esi >= c.eax) {  // 004A20AA jb 0x004A20BB
        c.edx = c.esi + 0x4u;  // 004A20AC lea edx, [esi+0x04]
        Push(c, c.edx);  // 004A20AF push edx
        c.eax = c.esi + 0x1u;  // 004A20B0 lea eax, [esi+0x01]
        Push(c, c.eax);  // 004A20B3 push eax
        c.ecx = c.edi;  // 004A20B4 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004A20BB);  // 004A20B6 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004A20BB mov eax, [edi]
    c.ebp = c.esi * 4;  // 004A20BD lea ebp, [esi*4]
    c.eax = c.eax + c.ebp;  // 004A20C4 add eax, ebp
    c.eax = R32(c.eax);  // 004A20C6 mov eax, [eax]
    c.ecx = c.esp + 0x18u;  // 004A20C8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004A20CC push ecx
    Push(c, c.eax);  // 004A20CD push eax
    CallAt(c, R32(0x922688u), 0x004A20D4);  // 004A20CE call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A20D4 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A20D7 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0x18u));  // 004A20DB mov byte ptr [esp+0x3C], 0x18
    CallAt(c, 0x0011D640, 0x004A20E5);  // 004A20E0 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004A20E5 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A20E9 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004A20F2);  // 004A20ED call 0x0011D640
    c.edi = R32(0x921D04u);  // 004A20F2 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x8D0u);  // 004A20F8 mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 004A20FE add edi, 0x8C8
    if (c.esi >= c.eax) {  // 004A2106 jb 0x004A2117
        c.edx = c.esi + 0x4u;  // 004A2108 lea edx, [esi+0x04]
        Push(c, c.edx);  // 004A210B push edx
        c.eax = c.esi + 0x1u;  // 004A210C lea eax, [esi+0x01]
        Push(c, c.eax);  // 004A210F push eax
        c.ecx = c.edi;  // 004A2110 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004A2117);  // 004A2112 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004A2117 mov eax, [edi]
    c.edi = R32(c.eax + c.ebp * 1);  // 004A2119 mov edi, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 004A211C add eax, ebp
    Push(c, 0xCu);  // 004A211E push 0x0C
    CallAt(c, R32(0x922928u), 0x004A2126);  // 004A2120 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A2126 add esp, 0x04
    if (c.eax != c.ebx) {  // 004A212B jz 0x004A213F
        W32(c.eax, 0x7F5BA0u);  // 004A212D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x49C690u);  // 004A2133 mov dword ptr [eax+0x04], 0x49C690
        W32(c.eax + 0x8u, c.edi);  // 004A213A mov [eax+0x08], edi
        goto loc_004A2141;  // 004A213D jmp 0x004A2141
    }
    c.eax = 0u;  // 004A213F xor eax, eax
loc_004A2141:
    Push(c, c.ebx);  // 004A2141 push ebx
    Push(c, c.eax);  // 004A2142 push eax
    Push(c, c.edi);  // 004A2143 push edi
    Push(c, c.ebx);  // 004A2144 push ebx
    Push(c, c.ebx);  // 004A2145 push ebx
    Push(c, c.ebx);  // 004A2146 push ebx
    CallAt(c, R32(0x92216Cu), 0x004A214D);  // 004A2147 call [0x0092216C]
    c.ecx = R32(0x921D04u);  // 004A214D mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x8D0u);  // 004A2153 mov eax, [ecx+0x8D0]
    c.esp = c.esp + 0x18u;  // 004A2159 add esp, 0x18
    c.edx = 0u;  // 004A215C xor edx, edx
    c.esi = c.esi + 1u;  // 004A215E inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 004A2161 setl dl
    c.eax = c.edx;  // 004A2164 mov eax, edx
    if (c.eax != c.ebx) goto loc_004A2050;  // 004A2168 jnz 0x004A2050
    Push(c, 0x7FBDD8u);  // 004A216E push 0x7FBDD8
    c.ecx = c.esp + 0x1Cu;  // 004A2173 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A217C);  // 004A2177 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004A217C mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004A2181 push eax
    Push(c, c.ecx);  // 004A2182 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 004A2183 mov [esp+0x1C], esp
    c.esi = c.esp;  // 004A2187 mov esi, esp
    Push(c, c.ebx);  // 004A2189 push ebx
    Push(c, c.ebx);  // 004A218A push ebx
    Push(c, c.ebx);  // 004A218B push ebx
    c.eax = c.esp + 0x2Cu;  // 004A218C lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004A2190 push 0xD786B4C
    Push(c, c.eax);  // 004A2195 push eax
    W8(c.esp + 0x58u, uint8_t(0x1Au));  // 004A2196 mov byte ptr [esp+0x58], 0x1A
    CallAt(c, R32(0x9221C4u), 0x004A21A1);  // 004A219B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004A21A1 add esp, 0x14
    W32(c.esi, c.eax);  // 004A21A4 mov [esi], eax
    CallAt(c, 0x0011E570, 0x004A21AB);  // 004A21A6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004A21AB add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004A21AE lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A21B2 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004A21BB);  // 004A21B6 call 0x0011D640
    c.eax = R32(0x921D04u);  // 004A21BB mov eax, [0x00921D04]
    if (c.eax != c.ebx) {  // 004A21C2 jz 0x004A21C9
        c.eax = c.eax + 0x4u;  // 004A21C4 add eax, 0x04
        goto loc_004A21CB;  // 004A21C7 jmp 0x004A21CB
    }
    c.eax = 0u;  // 004A21C9 xor eax, eax
loc_004A21CB:
    c.esi = R32(c.eax);  // 004A21CB mov esi, [eax]
    Push(c, 0xCu);  // 004A21CD push 0x0C
    CallAt(c, R32(0x922928u), 0x004A21D5);  // 004A21CF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A21D5 add esp, 0x04
    if (c.eax != c.ebx) {  // 004A21DA jz 0x004A21EE
        W32(c.eax, 0x7F5BA0u);  // 004A21DC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x490000u);  // 004A21E2 mov dword ptr [eax+0x04], 0x490000
        W32(c.eax + 0x8u, c.esi);  // 004A21E9 mov [eax+0x08], esi
        goto loc_004A21F0;  // 004A21EC jmp 0x004A21F0
    }
    c.eax = 0u;  // 004A21EE xor eax, eax
loc_004A21F0:
    Push(c, c.ebx);  // 004A21F0 push ebx
    Push(c, c.eax);  // 004A21F1 push eax
    Push(c, c.esi);  // 004A21F2 push esi
    Push(c, c.ebx);  // 004A21F3 push ebx
    Push(c, c.ebx);  // 004A21F4 push ebx
    Push(c, c.ebx);  // 004A21F5 push ebx
    CallAt(c, R32(0x92216Cu), 0x004A21FC);  // 004A21F6 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 004A21FC add esp, 0x14
    c.eax = c.esp;  // 004A21FF mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A2201 mov [esp+0x1C], esp
    W32(c.eax, 0x1u);  // 004A2205 mov dword ptr [eax], 0x01
    CallAt(c, 0x00479410, 0x004A2210);  // 004A220B call 0x00479410
    c.ecx = R32(c.esp + 0x38u);  // 004A2210 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 004A2214 add esp, 0x04
    c.edi = Pop(c);  // 004A2217 pop edi
    c.esi = Pop(c);  // 004A2218 pop esi
    c.ebp = Pop(c);  // 004A2219 pop ebp
    W32(c.fs_base, c.ecx);  // 004A221A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004A2221 pop ebx
    c.esp = c.esp + 0x30u;  // 004A2222 add esp, 0x30
    return Ret(c);  // 004A2225 ret
}

// BroLvl_oran_EndOn_ScrIface_Alloc (004A2230): calls the script interface's Scr_EndOn (3 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrActor_SetInt_7e8; in an SEH frame, its script strings released
void BroLvl_oran_EndOn_ScrIface_Alloc(X86Context& c) {
    Push(c, c.ebp);  // 004A2230 push ebp
    c.ebp = c.esp;  // 004A2231 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 004A2233 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 004A2236 push 0xFFFFFFFF
    Push(c, 0x34237Du);  // 004A2238 push 0x34237D
    c.eax = R32(c.fs_base);  // 004A223D mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004A2243 push eax
    W32(c.fs_base, c.esp);  // 004A2244 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 004A224B sub esp, 0x58
    Push(c, c.ebx);  // 004A224E push ebx
    Push(c, c.esi);  // 004A224F push esi
    c.esi = R32(c.ebp + 0x8u);  // 004A2250 mov esi, [ebp+0x08]
    Push(c, c.edi);  // 004A2253 push edi
    Push(c, 0x6730AE8u);  // 004A2254 push 0x6730AE8
    Push(c, c.esi);  // 004A2259 push esi
    CallAt(c, R32(0x922188u), 0x004A2260);  // 004A225A call [0x00922188]
    Push(c, 0xCE270885u);  // 004A2260 push 0xCE270885
    Push(c, c.esi);  // 004A2265 push esi
    CallAt(c, R32(0x922188u), 0x004A226C);  // 004A2266 call [0x00922188]
    c.eax = R32(0x921D04u);  // 004A226C mov eax, [0x00921D04]
    c.esp = c.esp + 0x10u;  // 004A2271 add esp, 0x10
    if (c.eax != 0) {  // 004A2276 jz 0x004A227D
        c.eax = c.eax + 0x4u;  // 004A2278 add eax, 0x04
        goto loc_004A227F;  // 004A227B jmp 0x004A227F
    }
    c.eax = 0u;  // 004A227D xor eax, eax
loc_004A227F:
    c.eax = R32(c.eax);  // 004A227F mov eax, [eax]
    Push(c, 0xA338A980u);  // 004A2281 push 0xA338A980
    Push(c, c.eax);  // 004A2286 push eax
    CallAt(c, R32(0x922188u), 0x004A228D);  // 004A2287 call [0x00922188]
    Push(c, 0xCu);  // 004A228D push 0x0C
    CallAt(c, R32(0x922928u), 0x004A2295);  // 004A228F call [0x00922928]
    c.esp = c.esp + 0xCu;  // 004A2295 add esp, 0x0C
    if (c.eax != 0) {  // 004A229A jz 0x004A22AE
        W32(c.eax, 0x7F5BA0u);  // 004A229C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x466540u);  // 004A22A2 mov dword ptr [eax+0x04], 0x466540
        W32(c.eax + 0x8u, c.esi);  // 004A22A9 mov [eax+0x08], esi
        goto loc_004A22B0;  // 004A22AC jmp 0x004A22B0
    }
    c.eax = 0u;  // 004A22AE xor eax, eax
loc_004A22B0:
    Push(c, 0x0u);  // 004A22B0 push 0x00
    Push(c, c.eax);  // 004A22B2 push eax
    Push(c, c.esi);  // 004A22B3 push esi
    Push(c, 0x0u);  // 004A22B4 push 0x00
    Push(c, 0x0u);  // 004A22B6 push 0x00
    Push(c, 0x0u);  // 004A22B8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A22C0);  // 004A22BA call [0x0092216C]
    Push(c, 0xCu);  // 004A22C0 push 0x0C
    CallAt(c, R32(0x922928u), 0x004A22C8);  // 004A22C2 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 004A22C8 add esp, 0x1C
    if (c.eax != 0) {  // 004A22CD jz 0x004A22E1
        W32(c.eax, 0x7F5BA0u);  // 004A22CF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x46E7E0u);  // 004A22D5 mov dword ptr [eax+0x04], 0x46E7E0
        W32(c.eax + 0x8u, c.esi);  // 004A22DC mov [eax+0x08], esi
        goto loc_004A22E3;  // 004A22DF jmp 0x004A22E3
    }
    c.eax = 0u;  // 004A22E1 xor eax, eax
loc_004A22E3:
    Push(c, 0x0u);  // 004A22E3 push 0x00
    Push(c, c.eax);  // 004A22E5 push eax
    Push(c, c.esi);  // 004A22E6 push esi
    Push(c, 0x0u);  // 004A22E7 push 0x00
    Push(c, 0x0u);  // 004A22E9 push 0x00
    Push(c, 0x0u);  // 004A22EB push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A22F3);  // 004A22ED call [0x0092216C]
    Push(c, 0xCu);  // 004A22F3 push 0x0C
    CallAt(c, R32(0x922928u), 0x004A22FB);  // 004A22F5 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 004A22FB add esp, 0x1C
    if (c.eax != 0) {  // 004A2300 jz 0x004A2314
        W32(c.eax, 0x7F5BA0u);  // 004A2302 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x49D0F0u);  // 004A2308 mov dword ptr [eax+0x04], 0x49D0F0
        W32(c.eax + 0x8u, c.esi);  // 004A230F mov [eax+0x08], esi
        goto loc_004A2316;  // 004A2312 jmp 0x004A2316
    }
    c.eax = 0u;  // 004A2314 xor eax, eax
loc_004A2316:
    Push(c, 0x0u);  // 004A2316 push 0x00
    Push(c, c.eax);  // 004A2318 push eax
    Push(c, c.esi);  // 004A2319 push esi
    Push(c, 0x0u);  // 004A231A push 0x00
    Push(c, 0x0u);  // 004A231C push 0x00
    Push(c, 0x0u);  // 004A231E push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A2326);  // 004A2320 call [0x0092216C]
    c.eax = R32(0x921D04u);  // 004A2326 mov eax, [0x00921D04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x854u)));  // 004A232B mov cl, byte ptr [eax+0x854]
    c.esp = c.esp + 0x18u;  // 004A2331 add esp, 0x18
    if ((c.ecx & 0xFF) != 0) goto loc_004A245D;  // 004A2336 jnz 0x004A245D
    W32(c.esp + 0x10u, 0x351DE5u);  // 004A233C mov dword ptr [esp+0x10], 0x351DE5
    c.ebx = 0x54E3B2B6u;  // 004A2344 mov ebx, 0x54E3B2B6
    c.esp = c.esp;  // 004A2349 lea esp, [esp]
loc_004A2350:
    c.ecx = c.esp + 0x14u;  // 004A2350 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004A2354 push ecx
    c.ecx = c.ebp + 0x8u;  // 004A2355 lea ecx, [ebp+0x08]
    CallAt(c, 0x0011A170, 0x004A235D);  // 004A2358 call 0x0011A170
    Push(c, c.eax);  // 004A235D push eax
    c.edx = c.esp + 0x1Cu;  // 004A235E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004A2362 push edx
    W32(c.esp + 0x74u, 0x0u);  // 004A2363 mov dword ptr [esp+0x74], 0x00
    CallAt(c, 0x0011D8B0, 0x004A2370);  // 004A236B call 0x0011D8B0
    c.ecx = R32(0x921D04u);  // 004A2370 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004A2376 add esp, 0x08
    Push(c, c.eax);  // 004A2379 push eax
    c.ecx = c.ecx + 0x19Cu;  // 004A237A add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x004A2385);  // 004A2380 call 0x004641E0
    c.edi = c.eax;  // 004A2385 mov edi, eax
    c.eax = c.esp + 0x10u;  // 004A2387 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004A238B push eax
    c.ecx = c.esp + 0x10u;  // 004A238C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004A2390 push ecx
    c.ecx = c.edi;  // 004A2391 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x004A2398);  // 004A2393 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 004A2398 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 004A239B mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 004A23A1 jnz 0x004A23CA
        c.edx = c.esp + 0x20u;  // 004A23A3 lea edx, [esp+0x20]
        Push(c, c.edx);  // 004A23A7 push edx
        c.eax = c.esp + 0x2Cu;  // 004A23A8 lea eax, [esp+0x2C]
        Push(c, c.eax);  // 004A23AC push eax
        c.ecx = c.edi;  // 004A23AD mov ecx, edi
        W32(c.esp + 0x28u, 0x351DE5u);  // 004A23AF mov dword ptr [esp+0x28], 0x351DE5
        W32(c.esp + 0x2Cu, 0x0u);  // 004A23B7 mov dword ptr [esp+0x2C], 0x00
        CallAt(c, 0x004608A0, 0x004A23C4);  // 004A23BF call 0x004608A0
        c.eax = R32(c.eax);  // 004A23C4 mov eax, [eax]
        W32(c.esp + 0xCu, c.eax);  // 004A23C6 mov [esp+0x0C], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 004A23CA mov edi, [eax+0x0C]
    c.ecx = c.esp + 0x48u;  // 004A23CD lea ecx, [esp+0x48]
    Push(c, c.esi);  // 004A23D1 push esi
    Push(c, c.ecx);  // 004A23D2 push ecx
    CallAt(c, R32(0x922BA0u), 0x004A23D9);  // 004A23D3 call [0x00922BA0]
    c.edx = R32(c.eax);  // 004A23D9 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 004A23DB mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 004A23DF mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 004A23E2 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004A23E6 mov edx, [eax+0x08]
    c.eax = c.esp + 0x5Cu;  // 004A23E9 lea eax, [esp+0x5C]
    Push(c, c.esi);  // 004A23ED push esi
    Push(c, c.eax);  // 004A23EE push eax
    W32(c.esp + 0x48u, c.edx);  // 004A23EF mov [esp+0x48], edx
    CallAt(c, R32(0x922B20u), 0x004A23F9);  // 004A23F3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004A23F9 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 004A23FB mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004A23FF mov edx, [eax+0x04]
    Push(c, c.edi);  // 004A2402 push edi
    W32(c.esp + 0x54u, c.edx);  // 004A2403 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 004A2407 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x44u;  // 004A240A lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 004A240E push ecx
    c.edx = c.esp + 0x54u;  // 004A240F lea edx, [esp+0x54]
    Push(c, c.edx);  // 004A2413 push edx
    Push(c, 0x54E3B2B6u);  // 004A2414 push 0x54E3B2B6
    Push(c, c.esi);  // 004A2419 push esi
    W32(c.esp + 0x68u, c.eax);  // 004A241A mov [esp+0x68], eax
    CallAt(c, R32(0x9224C0u), 0x004A2424);  // 004A241E call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 004A2424 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 004A2427 lea ecx, [esp+0x14]
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 004A242B mov dword ptr [esp+0x6C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004A2438);  // 004A2433 call 0x0011D640
    Push(c, c.ebx);  // 004A2438 push ebx
    Push(c, c.ecx);  // 004A2439 push ecx
    c.eax = c.esp;  // 004A243A mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004A243C mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004A2440 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004A2447);  // 004A2442 call 0x0011E570
    c.eax = R32(0x921D04u);  // 004A2447 mov eax, [0x00921D04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x854u)));  // 004A244C mov cl, byte ptr [eax+0x854]
    c.esp = c.esp + 0x8u;  // 004A2452 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_004A2350;  // 004A2457 jz 0x004A2350
loc_004A245D:
    Push(c, 0x0u);  // 004A245D push 0x00
    Push(c, c.esi);  // 004A245F push esi
    CallAt(c, R32(0x922D14u), 0x004A2466);  // 004A2460 call [0x00922D14]
    c.ecx = R32(c.esp + 0x6Cu);  // 004A2466 mov ecx, [esp+0x6C]
    c.esp = c.esp + 0x8u;  // 004A246A add esp, 0x08
    c.edi = Pop(c);  // 004A246D pop edi
    c.esi = Pop(c);  // 004A246E pop esi
    W32(c.fs_base, c.ecx);  // 004A246F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004A2476 pop ebx
    c.esp = c.ebp;  // 004A2477 mov esp, ebp
    c.ebp = Pop(c);  // 004A2479 pop ebp
    return Ret(c);  // 004A247A ret
}

// BroLvl_oran_AttachConvoyPassengers (004A2E10): calls ScrCall_ScrEnt_GetAnimname (2 times), ScrField_Slot_55576ED6, ScrField_Slot_D91E5C5B ("tag_passenger1"), ScrField_Slot_D91E5C5B ("passenger1", "tag_passenger2"), ScrField_Slot_D91E5C5B ("passenger2", "tag_passenger3"), the script interface's ScrEnt_SetAnimname ("passenger3"), ScrField_Slot_D91E5C5B ("tag_passenger4"), ScrObj_SetString_C44 ("passenger4"), ScrField_Slot_D91E5C5B ("tag_passenger5"), ScrObj_SetString_C44 ("passenger5"), Scr_CallThread_ent_hash_ORAN_4B09E0; in an SEH frame, its script strings released
void BroLvl_oran_AttachConvoyPassengers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004A2E10 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004A2E16 push 0xFFFFFFFF
    Push(c, 0x342491u);  // 004A2E18 push 0x342491
    Push(c, c.eax);  // 004A2E1D push eax
    W32(c.fs_base, c.esp);  // 004A2E1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004A2E25 sub esp, 0x0C
    Push(c, c.ebx);  // 004A2E28 push ebx
    Push(c, c.esi);  // 004A2E29 push esi
    Push(c, c.edi);  // 004A2E2A push edi
    c.eax = c.esp + 0xCu;  // 004A2E2B lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004A2E2F push eax
    c.ecx = c.esp + 0x30u;  // 004A2E30 lea ecx, [esp+0x30]
    CallAt(c, 0x0011A170, 0x004A2E39);  // 004A2E34 call 0x0011A170
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0xCu;  // 004A2E3C lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 004A2E40 setnz bl
    CallAt(c, 0x0011D640, 0x004A2E48);  // 004A2E43 call 0x0011D640
    c.esi = R32(c.esp + 0x2Cu);  // 004A2E48 mov esi, [esp+0x2C]
    c.edi = c.edi | 0xFFFFFFFFu;  // 004A2E4C or edi, 0xFFFFFFFF
    if ((c.ebx & 0xFF) != 0) {  // 004A2E51 jz 0x004A2E8F
        c.ecx = c.esp + 0xCu;  // 004A2E53 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 004A2E57 push ecx
        c.ecx = c.esp + 0x30u;  // 004A2E58 lea ecx, [esp+0x30]
        CallAt(c, 0x0011A170, 0x004A2E61);  // 004A2E5C call 0x0011A170
        Push(c, c.eax);  // 004A2E61 push eax
        Push(c, c.ecx);  // 004A2E62 push ecx
        c.eax = c.esp;  // 004A2E63 mov eax, esp
        W32(c.esp + 0x28u, 0x0u);  // 004A2E65 mov dword ptr [esp+0x28], 0x00
        W32(c.esp + 0x1Cu, c.esp);  // 004A2E6D mov [esp+0x1C], esp
        W32(c.eax, c.esi);  // 004A2E71 mov [eax], esi
        CallAt(c, 0x00129610, 0x004A2E78);  // 004A2E73 call 0x00129610
        c.esp = c.esp + 0x4u;  // 004A2E78 add esp, 0x04
        c.ecx = c.eax;  // 004A2E7B mov ecx, eax
        CallAt(c, 0x0011D600, 0x004A2E82);  // 004A2E7D call 0x0011D600
        c.ecx = c.esp + 0xCu;  // 004A2E82 lea ecx, [esp+0x0C]
        W32(c.esp + 0x20u, c.edi);  // 004A2E86 mov [esp+0x20], edi
        CallAt(c, 0x0011D640, 0x004A2E8F);  // 004A2E8A call 0x0011D640
    }
    Push(c, 0x7FC0BCu);  // 004A2E8F push 0x7FC0BC
    Push(c, c.ecx);  // 004A2E94 push ecx
    c.eax = c.esp;  // 004A2E95 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A2E97 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004A2E9B mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x004A2EA2);  // 004A2E9D call 0x0012CBB0
    c.esp = c.esp + 0x4u;  // 004A2EA2 add esp, 0x04
    Push(c, c.eax);  // 004A2EA5 push eax
    CallAt(c, 0x0011D7C0, 0x004A2EAB);  // 004A2EA6 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004A2EAB add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 004A2EB0 jz 0x004A2ECD
        Push(c, 0x7FC0B0u);  // 004A2EB2 push 0x7FC0B0
        c.ecx = c.esp + 0x10u;  // 004A2EB7 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004A2EC0);  // 004A2EBB call 0x0011EB50
        W32(c.esp + 0x20u, 0x1u);  // 004A2EC0 mov dword ptr [esp+0x20], 0x01
        goto loc_004A2F4D;  // 004A2EC8 jmp 0x004A2F4D
    }
    Push(c, 0x7F5C08u);  // 004A2ECD push 0x7F5C08
    Push(c, c.ecx);  // 004A2ED2 push ecx
    c.eax = c.esp;  // 004A2ED3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A2ED5 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004A2ED9 mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x004A2EE0);  // 004A2EDB call 0x0012CBB0
    c.esp = c.esp + 0x4u;  // 004A2EE0 add esp, 0x04
    Push(c, c.eax);  // 004A2EE3 push eax
    CallAt(c, 0x0011D7C0, 0x004A2EE9);  // 004A2EE4 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004A2EE9 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 004A2EEE jz 0x004A2F14
        Push(c, 0x7FC0A4u);  // 004A2EF0 push 0x7FC0A4
        c.ecx = c.esp + 0x10u;  // 004A2EF5 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004A2EFE);  // 004A2EF9 call 0x0011EB50
        Push(c, c.ecx);  // 004A2EFE push ecx
        c.eax = c.esp + 0x10u;  // 004A2EFF lea eax, [esp+0x10]
        c.ecx = c.esp;  // 004A2F03 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 004A2F05 mov [esp+0x18], esp
        W32(c.esp + 0x24u, 0x2u);  // 004A2F09 mov dword ptr [esp+0x24], 0x02
        Push(c, c.eax);  // 004A2F11 push eax
        goto loc_004A2F59;  // 004A2F12 jmp 0x004A2F59
    }
    Push(c, 0x7FC094u);  // 004A2F14 push 0x7FC094
    Push(c, c.ecx);  // 004A2F19 push ecx
    c.eax = c.esp;  // 004A2F1A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A2F1C mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004A2F20 mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x004A2F27);  // 004A2F22 call 0x0012CBB0
    c.esp = c.esp + 0x4u;  // 004A2F27 add esp, 0x04
    Push(c, c.eax);  // 004A2F2A push eax
    CallAt(c, 0x0011D7C0, 0x004A2F30);  // 004A2F2B call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004A2F30 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004A2F71;  // 004A2F35 jz 0x004A2F71
    Push(c, 0x7FC088u);  // 004A2F37 push 0x7FC088
    c.ecx = c.esp + 0x10u;  // 004A2F3C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004A2F45);  // 004A2F40 call 0x0011EB50
    W32(c.esp + 0x20u, 0x3u);  // 004A2F45 mov dword ptr [esp+0x20], 0x03
loc_004A2F4D:
    Push(c, c.ecx);  // 004A2F4D push ecx
    c.edx = c.esp + 0x10u;  // 004A2F4E lea edx, [esp+0x10]
    c.ecx = c.esp;  // 004A2F52 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004A2F54 mov [esp+0x18], esp
    Push(c, c.edx);  // 004A2F58 push edx
loc_004A2F59:
    CallAt(c, 0x0011D5E0, 0x004A2F5E);  // 004A2F59 call 0x0011D5E0
    Push(c, c.esi);  // 004A2F5E push esi
    CallAt(c, R32(0x922C44u), 0x004A2F65);  // 004A2F5F call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 004A2F65 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 004A2F68 lea ecx, [esp+0x0C]
    goto loc_004A3009;  // 004A2F6C jmp 0x004A3009
loc_004A2F71:
    Push(c, 0x7F5BF8u);  // 004A2F71 push 0x7F5BF8
    Push(c, c.ecx);  // 004A2F76 push ecx
    c.eax = c.esp;  // 004A2F77 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A2F79 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004A2F7D mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x004A2F84);  // 004A2F7F call 0x0012CBB0
    c.esp = c.esp + 0x4u;  // 004A2F84 add esp, 0x04
    Push(c, c.eax);  // 004A2F87 push eax
    CallAt(c, 0x0011D7C0, 0x004A2F8D);  // 004A2F88 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004A2F8D add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 004A2F92 jz 0x004A2FBE
        Push(c, 0x7FC07Cu);  // 004A2F94 push 0x7FC07C
        c.ecx = c.esp + 0x10u;  // 004A2F99 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004A2FA2);  // 004A2F9D call 0x0011EB50
        c.eax = c.esp + 0xCu;  // 004A2FA2 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 004A2FA6 push eax
        c.ecx = c.esp + 0x30u;  // 004A2FA7 lea ecx, [esp+0x30]
        W32(c.esp + 0x24u, 0x4u);  // 004A2FAB mov dword ptr [esp+0x24], 0x04
        CallAt(c, 0x0011A140, 0x004A2FB8);  // 004A2FB3 call 0x0011A140
        c.ecx = c.esp + 0xCu;  // 004A2FB8 lea ecx, [esp+0x0C]
        goto loc_004A3009;  // 004A2FBC jmp 0x004A3009
    }
    Push(c, 0x7F5BE8u);  // 004A2FBE push 0x7F5BE8
    Push(c, c.ecx);  // 004A2FC3 push ecx
    c.eax = c.esp;  // 004A2FC4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A2FC6 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004A2FCA mov [eax], esi
    CallAt(c, 0x0012CBB0, 0x004A2FD1);  // 004A2FCC call 0x0012CBB0
    c.esp = c.esp + 0x4u;  // 004A2FD1 add esp, 0x04
    Push(c, c.eax);  // 004A2FD4 push eax
    CallAt(c, 0x0011D7C0, 0x004A2FDA);  // 004A2FD5 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004A2FDA add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_004A3012;  // 004A2FDF jz 0x004A3012
    Push(c, 0x7FC070u);  // 004A2FE1 push 0x7FC070
    c.ecx = c.esp + 0x14u;  // 004A2FE6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A2FEF);  // 004A2FEA call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 004A2FEF lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004A2FF3 push ecx
    c.ecx = c.esp + 0x30u;  // 004A2FF4 lea ecx, [esp+0x30]
    W32(c.esp + 0x24u, 0x5u);  // 004A2FF8 mov dword ptr [esp+0x24], 0x05
    CallAt(c, 0x0011A140, 0x004A3005);  // 004A3000 call 0x0011A140
    c.ecx = c.esp + 0x10u;  // 004A3005 lea ecx, [esp+0x10]
loc_004A3009:
    W32(c.esp + 0x20u, c.edi);  // 004A3009 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x004A3012);  // 004A300D call 0x0011D640
loc_004A3012:
    c.edx = c.esp + 0x2Cu;  // 004A3012 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004A3016 push edx
    Push(c, c.ecx);  // 004A3017 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 004A3018 mov ecx, [esp+0x30]
    c.eax = c.esp;  // 004A301C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A301E mov [esp+0x1C], esp
    Push(c, 0x49DA00u);  // 004A3022 push 0x49DA00
    Push(c, 0x0u);  // 004A3027 push 0x00
    Push(c, 0x0u);  // 004A3029 push 0x00
    Push(c, 0x0u);  // 004A302B push 0x00
    Push(c, 0x0u);  // 004A302D push 0x00
    W32(c.eax, c.ecx);  // 004A302F mov [eax], ecx
    CallAt(c, 0x004B09E0, 0x004A3036);  // 004A3031 call 0x004B09E0
    c.ecx = R32(c.esp + 0x34u);  // 004A3036 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x1Cu;  // 004A303A add esp, 0x1C
    c.edi = Pop(c);  // 004A303D pop edi
    c.esi = Pop(c);  // 004A303E pop esi
    W32(c.fs_base, c.ecx);  // 004A303F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004A3046 pop ebx
    c.esp = c.esp + 0x18u;  // 004A3047 add esp, 0x18
    return Ret(c);  // 004A304A ret
}

// BroLvl_oran_GetOrigin_Spawn_script_model (004A65E7): calls the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, ScrCall_ScrEnt_GetTargetname, the script interface's ScrEnt_SetTargetname ("passenger"), the script interface's Scr_EntSetModel ("c_1stInfafr_Multi_4"), ScrField_drone_gun ("worldmodel_m1"), ScrField_drone_gun ("tag_weapon_right"), the script interface's GScr_DetachEx, BroLvl_oran_RunOn_4A5ED0 ("passenger"); in an SEH frame, its script strings released
void BroLvl_oran_GetOrigin_Spawn_script_model(X86Context& c) {
    c.esp = c.esp;  // 004A65E7 lea esp, [esp]
    c.edi = c.edi;  // 004A65EE mov edi, edi
loc_004A65F0:
    Push(c, 0x83AB98u);  // 004A65F0 push 0x83AB98
    c.ecx = c.esp + 0x5Cu;  // 004A65F5 lea ecx, [esp+0x5C]
    CallAt(c, 0x0011EB50, 0x004A65FE);  // 004A65F9 call 0x0011EB50
    c.ecx = c.esp + 0x38u;  // 004A65FE lea ecx, [esp+0x38]
    Push(c, c.ebp);  // 004A6602 push ebp
    Push(c, c.ecx);  // 004A6603 push ecx
    W32(c.esp + 0x54u, 0x13u);  // 004A6604 mov dword ptr [esp+0x54], 0x13
    CallAt(c, R32(0x922B20u), 0x004A6612);  // 004A660C call [0x00922B20]
    c.edx = R32(c.eax);  // 004A6612 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 004A6614 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 004A6618 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 004A661B mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 004A661F mov edx, [eax+0x08]
    Push(c, 0x0u);  // 004A6622 push 0x00
    c.eax = c.esp + 0x38u;  // 004A6624 lea eax, [esp+0x38]
    Push(c, c.eax);  // 004A6628 push eax
    c.ecx = c.esp + 0x68u;  // 004A6629 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 004A662D push ecx
    W32(c.esp + 0x48u, c.edx);  // 004A662E mov [esp+0x48], edx
    CallAt(c, R32(0x9222F0u), 0x004A6638);  // 004A6632 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 004A6638 add esp, 0x14
    c.ecx = c.esp + 0x58u;  // 004A663B lea ecx, [esp+0x58]
    c.esi = c.eax;  // 004A663F mov esi, eax
    W32(c.esp + 0x4Cu, c.edi);  // 004A6641 mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x004A664A);  // 004A6645 call 0x0011D640
    c.edx = c.esp + 0x18u;  // 004A664A lea edx, [esp+0x18]
    Push(c, c.edx);  // 004A664E push edx
    c.ecx = c.esp + 0x58u;  // 004A664F lea ecx, [esp+0x58]
    CallAt(c, 0x00119EF0, 0x004A6658);  // 004A6653 call 0x00119EF0
    W32(c.esp + 0x28u, c.eax);  // 004A6658 mov [esp+0x28], eax
    Push(c, c.ebx);  // 004A665C push ebx
    c.eax = c.esp + 0x20u;  // 004A665D lea eax, [esp+0x20]
    Push(c, 0x7FB8B4u);  // 004A6661 push 0x7FB8B4
    Push(c, c.eax);  // 004A6666 push eax
    W32(c.esp + 0x58u, 0x14u);  // 004A6667 mov dword ptr [esp+0x58], 0x14
    CallAt(c, 0x0011A7D0, 0x004A6674);  // 004A666F call 0x0011A7D0
    Push(c, 0x82B1B8u);  // 004A6674 push 0x82B1B8
    Push(c, c.eax);  // 004A6679 push eax
    c.ecx = c.esp + 0x34u;  // 004A667A lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004A667E push ecx
    W8(c.esp + 0x64u, uint8_t(0x15u));  // 004A667F mov byte ptr [esp+0x64], 0x15
    CallAt(c, 0x0011EEC0, 0x004A6689);  // 004A6684 call 0x0011EEC0
    c.edx = R32(c.esp + 0x40u);  // 004A6689 mov edx, [esp+0x40]
    Push(c, c.edx);  // 004A668D push edx
    Push(c, c.eax);  // 004A668E push eax
    c.eax = c.esp + 0x44u;  // 004A668F lea eax, [esp+0x44]
    Push(c, c.eax);  // 004A6693 push eax
    W8(c.esp + 0x70u, uint8_t(0x16u));  // 004A6694 mov byte ptr [esp+0x70], 0x16
    CallAt(c, 0x0011E340, 0x004A669E);  // 004A6699 call 0x0011E340
    c.esp = c.esp + 0x20u;  // 004A669E add esp, 0x20
    c.ecx = c.esp;  // 004A66A1 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004A66A3 mov [esp+0x2C], esp
    Push(c, c.eax);  // 004A66A7 push eax
    W8(c.esp + 0x54u, uint8_t(0x17u));  // 004A66A8 mov byte ptr [esp+0x54], 0x17
    CallAt(c, 0x0011D5E0, 0x004A66B2);  // 004A66AD call 0x0011D5E0
    Push(c, c.esi);  // 004A66B2 push esi
    CallAt(c, R32(0x922B54u), 0x004A66B9);  // 004A66B3 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004A66B9 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 004A66BC lea ecx, [esp+0x24]
    W8(c.esp + 0x4Cu, uint8_t(0x16u));  // 004A66C0 mov byte ptr [esp+0x4C], 0x16
    CallAt(c, 0x0011D640, 0x004A66CA);  // 004A66C5 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 004A66CA lea ecx, [esp+0x20]
    W8(c.esp + 0x4Cu, uint8_t(0x15u));  // 004A66CE mov byte ptr [esp+0x4C], 0x15
    CallAt(c, 0x0011D640, 0x004A66D8);  // 004A66D3 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004A66D8 lea ecx, [esp+0x1C]
    W8(c.esp + 0x4Cu, uint8_t(0x14u));  // 004A66DC mov byte ptr [esp+0x4C], 0x14
    CallAt(c, 0x0011D640, 0x004A66E6);  // 004A66E1 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A66E6 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.edi);  // 004A66EA mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x004A66F3);  // 004A66EE call 0x0011D640
    Push(c, 0x7F9BD8u);  // 004A66F3 push 0x7F9BD8
    c.ecx = c.esp + 0x60u;  // 004A66F8 lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x004A6701);  // 004A66FC call 0x0011EB50
    W32(c.esp + 0x4Cu, 0x18u);  // 004A6701 mov dword ptr [esp+0x4C], 0x18
    c.ecx = c.esp + 0x5Cu;  // 004A6709 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 004A670D push ecx
    Push(c, c.esi);  // 004A670E push esi
    CallAt(c, R32(0x922674u), 0x004A6715);  // 004A670F call [0x00922674]
    c.esp = c.esp + 0x8u;  // 004A6715 add esp, 0x08
    c.ecx = c.esp + 0x5Cu;  // 004A6718 lea ecx, [esp+0x5C]
    W32(c.esp + 0x4Cu, c.edi);  // 004A671C mov [esp+0x4C], edi
    CallAt(c, 0x0011D640, 0x004A6725);  // 004A6720 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x64u)));  // 004A6725 mov al, byte ptr [esp+0x64]
    if ((c.eax & 0xFF) != 0) {  // 004A672B jz 0x004A678D
        Push(c, 0x7F8584u);  // 004A672D push 0x7F8584
        Push(c, c.ecx);  // 004A6732 push ecx
        c.eax = c.esp;  // 004A6733 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 004A6735 mov [esp+0x30], esp
        W32(c.eax, c.esi);  // 004A6739 mov [eax], esi
        CallAt(c, 0x0012B660, 0x004A6740);  // 004A673B call 0x0012B660
        c.esp = c.esp + 0x4u;  // 004A6740 add esp, 0x04
        c.ecx = c.eax;  // 004A6743 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x004A674A);  // 004A6745 call 0x0011DD20
        Push(c, 0x831E14u);  // 004A674A push 0x831E14
        c.ecx = c.esp + 0x18u;  // 004A674F lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x004A6758);  // 004A6753 call 0x0011EB50
        Push(c, c.ecx);  // 004A6758 push ecx
        c.eax = c.esp;  // 004A6759 mov eax, esp
        W32(c.esp + 0x50u, 0x19u);  // 004A675B mov dword ptr [esp+0x50], 0x19
        W32(c.esp + 0x2Cu, c.esp);  // 004A6763 mov [esp+0x2C], esp
        W32(c.eax, c.esi);  // 004A6767 mov [eax], esi
        CallAt(c, 0x0012B660, 0x004A676E);  // 004A6769 call 0x0012B660
        Push(c, 0x0u);  // 004A676E push 0x00
        c.edx = c.esp + 0x1Cu;  // 004A6770 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 004A6774 push edx
        Push(c, c.eax);  // 004A6775 push eax
        Push(c, c.esi);  // 004A6776 push esi
        CallAt(c, R32(0x9224D0u), 0x004A677D);  // 004A6777 call [0x009224D0]
        c.esp = c.esp + 0x14u;  // 004A677D add esp, 0x14
        c.ecx = c.esp + 0x14u;  // 004A6780 lea ecx, [esp+0x14]
        W32(c.esp + 0x4Cu, c.edi);  // 004A6784 mov [esp+0x4C], edi
        CallAt(c, 0x0011D640, 0x004A678D);  // 004A6788 call 0x0011D640
    }
    c.ebx = c.ebx + 1u;  // 004A678D inc ebx
    Push(c, c.ebx);  // 004A678E push ebx
    Push(c, c.ecx);  // 004A678F push ecx
    c.ecx = c.esp;  // 004A6790 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 004A6792 mov [esp+0x30], esp
    Push(c, 0x7FB8B4u);  // 004A6796 push 0x7FB8B4
    CallAt(c, 0x0011EB50, 0x004A67A0);  // 004A679B call 0x0011EB50
    Push(c, c.ecx);  // 004A67A0 push ecx
    c.eax = c.esp;  // 004A67A1 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004A67A3 mov [esp+0x34], esp
    W8(c.eax, uint8_t(0x0u));  // 004A67A7 mov byte ptr [eax], 0x00
    Push(c, c.ecx);  // 004A67AA push ecx
    c.eax = c.esp;  // 004A67AB mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 004A67AD mov [esp+0x38], esp
    Push(c, c.ecx);  // 004A67B1 push ecx
    W32(c.eax, c.esi);  // 004A67B2 mov [eax], esi
    c.eax = c.esp;  // 004A67B4 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 004A67B6 mov [esp+0x3C], esp
    W32(c.eax, c.ebp);  // 004A67BA mov [eax], ebp
    CallAt(c, 0x004A5ED0, 0x004A67C1);  // 004A67BC call 0x004A5ED0
    c.eax = R32(c.esp + 0x74u);  // 004A67C1 mov eax, [esp+0x74]
    c.esp = c.esp + 0x14u;  // 004A67C5 add esp, 0x14
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_004A65F0;  // 004A67CA jl 0x004A65F0
    c.ecx = R32(c.esp + 0x44u);  // 004A67D0 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 004A67D4 pop edi
    c.esi = Pop(c);  // 004A67D5 pop esi
    c.ebp = Pop(c);  // 004A67D6 pop ebp
    W32(c.fs_base, c.ecx);  // 004A67D7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004A67DE pop ebx
    c.esp = c.esp + 0x40u;  // 004A67DF add esp, 0x40
    return Ret(c);  // 004A67E2 ret
}

// BroLvl_oran_Convoy1Gunner (004A9BB0): calls BroLvl_oran_FindVehicleByTargetname ("convoy1"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's ScrEnt_SetTargetname ("newton"), the script interface's ScrEnt_SetAnimname ("newton"), the script interface's Scr_EntSetModel ("c_1stInfafr_Multi_4"), the script interface's GScr_SetRefEntByte_ee, BroLvl_oran_AttachVehicleDrones_4A5DF0 ("gunner"), the script interface's GScr_FindZone ("oran_Cutscene", "c_1stInfafr_Lod1_Multi_4"), the script interface's GScr_SetModel, the script interface's GScr_SetRefEntByte_ee; in an SEH frame, its script strings released
void BroLvl_oran_Convoy1Gunner(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004A9BB0 push 0xFFFFFFFF
    Push(c, 0x342AF9u);  // 004A9BB2 push 0x342AF9
    c.eax = R32(c.fs_base);  // 004A9BB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004A9BBD push eax
    W32(c.fs_base, c.esp);  // 004A9BBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 004A9BC5 sub esp, 0x28
    Push(c, c.ebx);  // 004A9BC8 push ebx
    Push(c, c.esi);  // 004A9BC9 push esi
    Push(c, c.edi);  // 004A9BCA push edi
    Push(c, c.ecx);  // 004A9BCB push ecx
    c.ecx = c.esp;  // 004A9BCC mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A9BCE mov [esp+0x1C], esp
    Push(c, 0x7FA470u);  // 004A9BD2 push 0x7FA470
    CallAt(c, 0x0011EB50, 0x004A9BDC);  // 004A9BD7 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 004A9BDC lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004A9BE0 push eax
    CallAt(c, 0x0047CCC0, 0x004A9BE6);  // 004A9BE1 call 0x0047CCC0
    c.esp = c.esp + 0x8u;  // 004A9BE6 add esp, 0x08
    Push(c, 0x83AB98u);  // 004A9BE9 push 0x83AB98
    c.ecx = c.esp + 0x10u;  // 004A9BEE lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004A9BF7);  // 004A9BF2 call 0x0011EB50
    c.edi = R32(c.esp + 0x18u);  // 004A9BF7 mov edi, [esp+0x18]
    c.ecx = c.esp + 0x28u;  // 004A9BFB lea ecx, [esp+0x28]
    Push(c, c.edi);  // 004A9BFF push edi
    Push(c, c.ecx);  // 004A9C00 push ecx
    W32(c.esp + 0x44u, 0x0u);  // 004A9C01 mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x922B20u), 0x004A9C0F);  // 004A9C09 call [0x00922B20]
    c.edx = R32(c.eax);  // 004A9C0F mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 004A9C11 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 004A9C15 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 004A9C18 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 004A9C1C mov edx, [eax+0x08]
    Push(c, 0x0u);  // 004A9C1F push 0x00
    c.eax = c.esp + 0x28u;  // 004A9C21 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004A9C25 push eax
    c.ecx = c.esp + 0x1Cu;  // 004A9C26 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004A9C2A push ecx
    W32(c.esp + 0x38u, c.edx);  // 004A9C2B mov [esp+0x38], edx
    CallAt(c, R32(0x9222F0u), 0x004A9C35);  // 004A9C2F call [0x009222F0]
    c.edx = R32(0x921D04u);  // 004A9C35 mov edx, [0x00921D04]
    c.esi = c.esi | 0xFFFFFFFFu;  // 004A9C3B or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004A9C3E add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004A9C41 lea ecx, [esp+0x0C]
    W32(c.edx + 0x9BCu, c.eax);  // 004A9C45 mov [edx+0x9BC], eax
    W32(c.esp + 0x3Cu, c.esi);  // 004A9C4B mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x004A9C54);  // 004A9C4F call 0x0011D640
    Push(c, 0x7FC048u);  // 004A9C54 push 0x7FC048
    c.ecx = c.esp + 0x10u;  // 004A9C59 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004A9C62);  // 004A9C5D call 0x0011EB50
    c.ebx = R32(0x921D04u);  // 004A9C62 mov ebx, [0x00921D04]
    Push(c, c.ecx);  // 004A9C68 push ecx
    c.eax = c.esp + 0x10u;  // 004A9C69 lea eax, [esp+0x10]
    c.ecx = c.esp;  // 004A9C6D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A9C6F mov [esp+0x1C], esp
    Push(c, c.eax);  // 004A9C73 push eax
    W32(c.esp + 0x44u, 0x1u);  // 004A9C74 mov dword ptr [esp+0x44], 0x01
    c.ebx = c.ebx + 0x9BCu;  // 004A9C7C add ebx, 0x9BC
    CallAt(c, 0x0011D5E0, 0x004A9C87);  // 004A9C82 call 0x0011D5E0
    c.ecx = R32(c.ebx);  // 004A9C87 mov ecx, [ebx]
    Push(c, c.ecx);  // 004A9C89 push ecx
    CallAt(c, R32(0x922B54u), 0x004A9C90);  // 004A9C8A call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004A9C90 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 004A9C93 lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.esi);  // 004A9C97 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x004A9CA0);  // 004A9C9B call 0x0011D640
    Push(c, 0x7FC048u);  // 004A9CA0 push 0x7FC048
    c.ecx = c.esp + 0x10u;  // 004A9CA5 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004A9CAE);  // 004A9CA9 call 0x0011EB50
    c.ebx = R32(0x921D04u);  // 004A9CAE mov ebx, [0x00921D04]
    Push(c, c.ecx);  // 004A9CB4 push ecx
    c.edx = c.esp + 0x10u;  // 004A9CB5 lea edx, [esp+0x10]
    c.ecx = c.esp;  // 004A9CB9 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A9CBB mov [esp+0x1C], esp
    Push(c, c.edx);  // 004A9CBF push edx
    W32(c.esp + 0x44u, 0x2u);  // 004A9CC0 mov dword ptr [esp+0x44], 0x02
    c.ebx = c.ebx + 0x9BCu;  // 004A9CC8 add ebx, 0x9BC
    CallAt(c, 0x0011D5E0, 0x004A9CD3);  // 004A9CCE call 0x0011D5E0
    c.eax = R32(c.ebx);  // 004A9CD3 mov eax, [ebx]
    Push(c, c.eax);  // 004A9CD5 push eax
    CallAt(c, R32(0x922C44u), 0x004A9CDC);  // 004A9CD6 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 004A9CDC add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 004A9CDF lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.esi);  // 004A9CE3 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x004A9CEC);  // 004A9CE7 call 0x0011D640
    Push(c, 0x7F9BD8u);  // 004A9CEC push 0x7F9BD8
    c.ecx = c.esp + 0x10u;  // 004A9CF1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004A9CFA);  // 004A9CF5 call 0x0011EB50
    c.ecx = R32(0x921D04u);  // 004A9CFA mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x9BCu);  // 004A9D00 mov eax, [ecx+0x9BC]
    c.edx = c.esp + 0xCu;  // 004A9D06 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004A9D0A push edx
    Push(c, c.eax);  // 004A9D0B push eax
    W32(c.esp + 0x44u, 0x3u);  // 004A9D0C mov dword ptr [esp+0x44], 0x03
    CallAt(c, R32(0x922674u), 0x004A9D1A);  // 004A9D14 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 004A9D1A add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 004A9D1D lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.esi);  // 004A9D21 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x004A9D2A);  // 004A9D25 call 0x0011D640
    c.eax = R32(0x921D04u);  // 004A9D2A mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x9BCu);  // 004A9D2F mov eax, [eax+0x9BC]
    c.ebx = 0x4u;  // 004A9D35 mov ebx, 0x04
    Push(c, c.ebx);  // 004A9D3A push ebx
    Push(c, c.eax);  // 004A9D3B push eax
    CallAt(c, R32(0x92254Cu), 0x004A9D42);  // 004A9D3C call [0x0092254C]
    c.esp = c.esp + 0x4u;  // 004A9D42 add esp, 0x04
    c.ecx = c.esp;  // 004A9D45 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A9D47 mov [esp+0x1C], esp
    Push(c, 0x7FC050u);  // 004A9D4B push 0x7FC050
    CallAt(c, 0x0011EB50, 0x004A9D55);  // 004A9D50 call 0x0011EB50
    Push(c, c.ecx);  // 004A9D55 push ecx
    c.eax = c.esp;  // 004A9D56 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 004A9D58 mov byte ptr [eax], 0x01
    W32(c.esp + 0x20u, c.esp);  // 004A9D5B mov [esp+0x20], esp
    Push(c, c.ecx);  // 004A9D5F push ecx
    c.ecx = R32(0x921D04u);  // 004A9D60 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x9BCu);  // 004A9D66 mov edx, [ecx+0x9BC]
    c.eax = c.esp;  // 004A9D6C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004A9D6E mov [esp+0x24], esp
    Push(c, c.ecx);  // 004A9D72 push ecx
    W32(c.eax, c.edx);  // 004A9D73 mov [eax], edx
    c.eax = c.esp;  // 004A9D75 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004A9D77 mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 004A9D7B mov [eax], edi
    CallAt(c, 0x004A5DF0, 0x004A9D82);  // 004A9D7D call 0x004A5DF0
    c.esp = c.esp + 0x10u;  // 004A9D82 add esp, 0x10
    Push(c, 0x7F9000u);  // 004A9D85 push 0x7F9000
    c.ecx = c.esp + 0x18u;  // 004A9D8A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004A9D93);  // 004A9D8E call 0x0011EB50
    Push(c, 0x7FC7C8u);  // 004A9D93 push 0x7FC7C8
    c.ecx = c.esp + 0x14u;  // 004A9D98 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.ebx);  // 004A9D9C mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x004A9DA5);  // 004A9DA0 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 004A9DA5 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004A9DA9 push eax
    W8(c.esp + 0x40u, uint8_t(0x5u));  // 004A9DAA mov byte ptr [esp+0x40], 0x05
    CallAt(c, R32(0x922494u), 0x004A9DB5);  // 004A9DAF call [0x00922494]
    c.ecx = R32(0x921D04u);  // 004A9DB5 mov ecx, [0x00921D04]
    c.ecx = R32(c.ecx + 0x9BCu);  // 004A9DBB mov ecx, [ecx+0x9BC]
    Push(c, c.eax);  // 004A9DC1 push eax
    c.edx = c.esp + 0x18u;  // 004A9DC2 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004A9DC6 push edx
    Push(c, c.ecx);  // 004A9DC7 push ecx
    CallAt(c, R32(0x922548u), 0x004A9DCE);  // 004A9DC8 call [0x00922548]
    c.esp = c.esp + 0x10u;  // 004A9DCE add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004A9DD1 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A9DD5 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004A9DDE);  // 004A9DD9 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004A9DDE lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.esi);  // 004A9DE2 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x004A9DEB);  // 004A9DE6 call 0x0011D640
    c.eax = R32(0x921D04u);  // 004A9DEB mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x9BCu);  // 004A9DF0 mov ecx, [eax+0x9BC]
    Push(c, c.ebx);  // 004A9DF6 push ebx
    Push(c, c.ecx);  // 004A9DF7 push ecx
    CallAt(c, R32(0x92254Cu), 0x004A9DFE);  // 004A9DF8 call [0x0092254C]
    c.ecx = R32(c.esp + 0x3Cu);  // 004A9DFE mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 004A9E02 add esp, 0x08
    c.edi = Pop(c);  // 004A9E05 pop edi
    c.esi = Pop(c);  // 004A9E06 pop esi
    W32(c.fs_base, c.ecx);  // 004A9E07 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004A9E0E pop ebx
    c.esp = c.esp + 0x34u;  // 004A9E0F add esp, 0x34
    return Ret(c);  // 004A9E12 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004714D0) { decomp::BroLvl_oran_SpitfireLanding(ctx); }
DECOMP_FUNC(00473E50) { decomp::BroLvl_oran_EndOn_GetEntArray_flak_gunner_guy(ctx); }
DECOMP_FUNC(00476040) { decomp::BroLvl_oran_Wait_DynArray_Resize_oran_printnames_476040(ctx); }
DECOMP_FUNC(0047606A) { decomp::BroLvl_oran_Wait_DynArray_Resize_oran_printnames(ctx); }
DECOMP_FUNC(00476620) { decomp::BroLvl_oran_SetCharacterModels(ctx); }
DECOMP_FUNC(00477BC9) { decomp::BroLvl_oran_DynArray_Resize_SetInt_1308_event3_window_shooters(ctx); }
DECOMP_FUNC(0047B180) { decomp::BroLvl_oran_Slot_E2A39A33_DynArray_Resize(ctx); }
DECOMP_FUNC(0048196D) { decomp::BroLvl_oran_Default_DBCF23C0_AxisSafeSpots(ctx); }
DECOMP_FUNC(004835F0) { decomp::BroLvl_oran_DisconnectPaths_ScrEnt_GetTargetname(ctx); }
DECOMP_FUNC(00494F70) { decomp::BroLvl_oran_OutroNodes(ctx); }
DECOMP_FUNC(004A2045) { decomp::BroLvl_oran_GetNode_DynArray_Resize_targetname(ctx); }
DECOMP_FUNC(004A2230) { decomp::BroLvl_oran_EndOn_ScrIface_Alloc(ctx); }
DECOMP_FUNC(004A2E10) { decomp::BroLvl_oran_AttachConvoyPassengers(ctx); }
DECOMP_FUNC(004A65E7) { decomp::BroLvl_oran_GetOrigin_Spawn_script_model(ctx); }
DECOMP_FUNC(004A9BB0) { decomp::BroLvl_oran_Convoy1Gunner(ctx); }
