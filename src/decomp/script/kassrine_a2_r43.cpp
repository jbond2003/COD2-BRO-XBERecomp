// script / KASSRINE mission section, agent 2 round 43: kassrine level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_kassrine_GetEntArray_EndOn_sniper_position (00534520): calls the script interface's GScr_GetEntArray ("sniper_position"), the script interface's Scr_EndOn, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's ScrEnt_GetOrigin (2 times), the script interface's GScr_PlayLoopSound ("sniper_fire"), Scr_WaitTill, the script interface's GScr_PlayLoopSound ("sniper_hit"), Scr_WaitTill, the script interface's GScr_StopSound, Scr_Wait, the script interface's GScr_StopSound, the script interface's ScrEnt_GetOrigin (2 times), the script interface's GScr_LocationalTraceSurface, the script interface's ScrEnt_GetOrigin, the script interface's GScr_DoDamage, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, the script interface's ScrEnt_GetOrigin, the script interface's Scr_RandomIntRange (2 times), the script interface's GScr_LocationalTraceSurface, the script interface's GScr_MoveTo, the script interface's GScr_PlaySound ("sniper_impact_dirt"), the script interface's Scr_RandomFloatRange, the script interface's Scr_DistanceSquared, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_kassrine_GetEntArray_EndOn_sniper_position(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 00534520 push 0xFFFFFFFF
    Push(c, 0x349A1Au);  // 00534522 push 0x349A1A
    c.eax = R32(c.fs_base);  // 00534527 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053452D push eax
    W32(c.fs_base, c.esp);  // 0053452E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x180u;  // 00534535 sub esp, 0x180
    Push(c, c.ebx);  // 0053453B push ebx
    Push(c, c.ebp);  // 0053453C push ebp
    Push(c, c.esi);  // 0053453D push esi
    Push(c, c.edi);  // 0053453E push edi
    Push(c, 0x80273Cu);  // 0053453F push 0x80273C
    c.ecx = c.esp + 0x14u;  // 00534544 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0053454D);  // 00534548 call 0x0011EB50
    Push(c, 0x0u);  // 0053454D push 0x00
    Push(c, 0x0u);  // 0053454F push 0x00
    Push(c, 0x0u);  // 00534551 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00534553 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00534557 push 0xD786B4C
    Push(c, c.eax);  // 0053455C push eax
    W32(c.esp + 0x1ACu, 0x0u);  // 0053455D mov dword ptr [esp+0x1AC], 0x00
    CallAt(c, R32(0x9221C4u), 0x0053456E);  // 00534568 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0053456E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00534571 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00534575 mov esi, eax
    W32(c.esp + 0x198u, 0xFFFFFFFFu);  // 00534577 mov dword ptr [esp+0x198], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00534587);  // 00534582 call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 00534587 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x0u);  // 0053458F push 0x00
    c.ecx = c.esp + 0x100u;  // 00534591 lea ecx, [esp+0x100]
    W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 00534598 movss [esp+0xE4], xmm0
    W32(c.esp + 0xE8u, c.xmm[0].u[0]);  // 005345A1 movss [esp+0xE8], xmm0
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 005345AA movss [esp+0xEC], xmm0
    W32(c.esp + 0xF0u, 0x0u);  // 005345B3 mov dword ptr [esp+0xF0], 0x00
    W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 005345BE movss [esp+0xF4], xmm0
    W32(c.esp + 0xF8u, c.xmm[0].u[0]);  // 005345C7 movss [esp+0xF8], xmm0
    W32(c.esp + 0xFCu, c.xmm[0].u[0]);  // 005345D0 movss [esp+0xFC], xmm0
    CallAt(c, 0x0011D5D0, 0x005345DE);  // 005345D9 call 0x0011D5D0
    LoadSS(c, 0, R32(0x922EB8u));  // 005345DE movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(0x921E04u);  // 005345E6 mov eax, [0x00921E04]
    ua = c.eax;
    c.xmm[1] = X86Xmm{};  // 005345ED xorps xmm1, xmm1
    c.ebx = 0x1u;  // 005345F0 mov ebx, 0x01
    W32(c.esp + 0x198u, c.ebx);  // 005345F5 mov [esp+0x198], ebx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 005345FC movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00534602 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00534608 movss [esp+0x30], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0053460E movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00534614 movss [esp+0x5C], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0053461A movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00534620 movss [esp+0x10], xmm1
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00534626 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0053462C movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00534632 movss [esp+0x24], xmm0
    if (ua != 0) {  // 00534638 jz 0x0053463F
        c.eax = c.eax + 0x4u;  // 0053463A add eax, 0x04
        goto loc_00534641;  // 0053463D jmp 0x00534641
    }
    c.eax = 0u;  // 0053463F xor eax, eax
loc_00534641:
    c.eax = R32(c.eax);  // 00534641 mov eax, [eax]
    Push(c, 0xF08047C6u);  // 00534643 push 0xF08047C6
    Push(c, c.eax);  // 00534648 push eax
    CallAt(c, R32(0x922188u), 0x0053464F);  // 00534649 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0053464F add esp, 0x08
    Push(c, 0x83AB88u);  // 00534652 push 0x83AB88
    c.ecx = c.esp + 0x1Cu;  // 00534657 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00534660);  // 0053465B call 0x0011EB50
    c.ecx = R32(0x921E04u);  // 00534660 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x7F8u);  // 00534666 mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 0053466C push edx
    c.eax = c.esp + 0xBCu;  // 0053466D lea eax, [esp+0xBC]
    Push(c, c.eax);  // 00534674 push eax
    W8(c.esp + 0x1A0u, uint8_t(0x2u));  // 00534675 mov byte ptr [esp+0x1A0], 0x02
    CallAt(c, R32(0x922B20u), 0x00534683);  // 0053467D call [0x00922B20]
    c.ecx = R32(c.eax);  // 00534683 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 00534685 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 00534689 mov edx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 0053468C mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 00534690 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00534693 push 0x00
    c.ecx = c.esp + 0x48u;  // 00534695 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00534699 push ecx
    c.edx = c.esp + 0x28u;  // 0053469A lea edx, [esp+0x28]
    Push(c, c.edx);  // 0053469E push edx
    W32(c.esp + 0x58u, c.eax);  // 0053469F mov [esp+0x58], eax
    CallAt(c, R32(0x9222F0u), 0x005346A9);  // 005346A3 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005346A9 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005346AC lea ecx, [esp+0x18]
    c.ebp = c.eax;  // 005346B0 mov ebp, eax
    W8(c.esp + 0x198u, uint8_t((c.ebx & 0xFF)));  // 005346B2 mov byte ptr [esp+0x198], bl
    CallAt(c, 0x0011D640, 0x005346BE);  // 005346B9 call 0x0011D640
    c.edi = c.edi;  // 005346BE mov edi, edi
loc_005346C0:
    c.eax = R32(0x921E04u);  // 005346C0 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 005346C5 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 005346CB push ecx
    c.edx = c.esp + 0x140u;  // 005346CC lea edx, [esp+0x140]
    Push(c, c.edx);  // 005346D3 push edx
    CallAt(c, R32(0x922B20u), 0x005346DA);  // 005346D4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005346DA mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005346DC mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005346DF mov eax, [eax+0x08]
    W32(c.esp + 0x9Cu, c.ecx);  // 005346E2 mov [esp+0x9C], ecx
    LoadSS(c, 2, R32(c.esp + 0x9Cu));  // 005346E9 movss xmm2, dword ptr [esp+0x9C]
    W32(c.esp + 0xA4u, c.eax);  // 005346F2 mov [esp+0xA4], eax
    LoadSS(c, 0, R32(c.esp + 0xA4u));  // 005346F9 movss xmm0, dword ptr [esp+0xA4]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBC4u));  // 00534702 addss xmm0, [0x0083EBC4]
    W32(c.esp + 0xA0u, c.edx);  // 0053470A mov [esp+0xA0], edx
    LoadSS(c, 1, R32(c.esp + 0xA0u));  // 00534711 movss xmm1, dword ptr [esp+0xA0]
    W32(c.esp + 0xB4u, c.xmm[2].u[0]);  // 0053471A movss [esp+0xB4], xmm2
    c.ecx = R32(c.esp + 0xB4u);  // 00534723 mov ecx, [esp+0xB4]
    W32(c.esp + 0xB8u, c.xmm[1].u[0]);  // 0053472A movss [esp+0xB8], xmm1
    c.edx = R32(c.esp + 0xB8u);  // 00534733 mov edx, [esp+0xB8]
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 0053473A movss [esp+0xBC], xmm0
    c.eax = R32(c.esp + 0xBCu);  // 00534743 mov eax, [esp+0xBC]
    W32(c.esp + 0x30u, c.ecx);  // 0053474A mov [esp+0x30], ecx
    c.ecx = R32(0x921E04u);  // 0053474E mov ecx, [0x00921E04]
    W32(c.esp + 0x38u, c.eax);  // 00534754 mov [esp+0x38], eax
    W32(c.esp + 0x34u, c.edx);  // 00534758 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x7F8u);  // 0053475C mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 00534762 push edx
    c.eax = c.esp + 0x190u;  // 00534763 lea eax, [esp+0x190]
    Push(c, c.eax);  // 0053476A push eax
    CallAt(c, R32(0x922B20u), 0x00534771);  // 0053476B call [0x00922B20]
    c.ecx = R32(c.eax);  // 00534771 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00534773 mov edx, [eax+0x04]
    LoadSS(c, 0, R32(0x802738u));  // 00534776 movss xmm0, dword ptr [0x00802738]
    c.eax = R32(c.eax + 0x8u);  // 0053477E mov eax, [eax+0x08]
    c.esp = c.esp + 0x10u;  // 00534781 add esp, 0x10
    W32(c.esp + 0x10Cu, c.ecx);  // 00534784 mov [esp+0x10C], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x10Cu);
    c.xmm[0] = X86Xmm{};  // 00534793 xorps xmm0, xmm0
    W32(c.esp + 0x110u, c.edx);  // 00534796 mov [esp+0x110], edx
    W32(c.esp + 0x114u, c.eax);  // 0053479D mov [esp+0x114], eax
    if (!(fa > fb)) goto loc_00534D4E;  // 005347A4 jbe 0x00534D4E
    if (!(c.xmm[0].f[0] >= F(c.esp + 0x14u))) goto loc_00534CAE;  // 005347AF jb 0x00534CAE
    Push(c, 0x80272Cu);  // 005347B5 push 0x80272C
    c.ecx = c.esp + 0x1Cu;  // 005347BA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005347C3);  // 005347BE call 0x0011EB50
    Push(c, 0x0u);  // 005347C3 push 0x00
    Push(c, c.ebx);  // 005347C5 push ebx
    Push(c, 0x25635B90u);  // 005347C6 push 0x25635B90
    c.ecx = c.esp + 0x24u;  // 005347CB lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005347CF push ecx
    Push(c, c.esi);  // 005347D0 push esi
    W8(c.esp + 0x1ACu, uint8_t(0x3u));  // 005347D1 mov byte ptr [esp+0x1AC], 0x03
    CallAt(c, R32(0x9221E4u), 0x005347DF);  // 005347D9 call [0x009221E4]
    c.edx = R32(0x921E04u);  // 005347DF mov edx, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 005347E5 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005347E8 lea ecx, [esp+0x18]
    W32(c.edx + 0x8F8u, c.eax);  // 005347EC mov [edx+0x8F8], eax
    W8(c.esp + 0x198u, uint8_t((c.ebx & 0xFF)));  // 005347F2 mov byte ptr [esp+0x198], bl
    CallAt(c, 0x0011D640, 0x005347FE);  // 005347F9 call 0x0011D640
    c.eax = 0x25635B90u;  // 005347FE mov eax, 0x25635B90
    Push(c, c.eax);  // 00534803 push eax
    Push(c, c.ecx);  // 00534804 push ecx
    c.eax = c.esp;  // 00534805 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00534807 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 0053480B mov [eax], esi
    CallAt(c, 0x0011E570, 0x00534812);  // 0053480D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00534812 add esp, 0x08
    Push(c, 0x80048Cu);  // 00534815 push 0x80048C
    c.ecx = c.esp + 0x4Cu;  // 0053481A lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x00534823);  // 0053481E call 0x0011EB50
    c.eax = R32(0x921E04u);  // 00534823 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x7F8u);  // 00534828 mov eax, [eax+0x7F8]
    Push(c, 0x0u);  // 0053482E push 0x00
    Push(c, c.ebx);  // 00534830 push ebx
    Push(c, 0x25635B90u);  // 00534831 push 0x25635B90
    c.ecx = c.esp + 0x54u;  // 00534836 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0053483A push ecx
    Push(c, c.eax);  // 0053483B push eax
    W8(c.esp + 0x1ACu, uint8_t(0x4u));  // 0053483C mov byte ptr [esp+0x1AC], 0x04
    CallAt(c, R32(0x9221E4u), 0x0053484A);  // 00534844 call [0x009221E4]
    c.edx = R32(0x921E04u);  // 0053484A mov edx, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 00534850 add esp, 0x14
    c.ecx = c.esp + 0x48u;  // 00534853 lea ecx, [esp+0x48]
    W32(c.edx + 0x964u, c.eax);  // 00534857 mov [edx+0x964], eax
    W8(c.esp + 0x198u, uint8_t((c.ebx & 0xFF)));  // 0053485D mov byte ptr [esp+0x198], bl
    CallAt(c, 0x0011D640, 0x00534869);  // 00534864 call 0x0011D640
    c.eax = 0x25635B90u;  // 00534869 mov eax, 0x25635B90
    Push(c, c.eax);  // 0053486E push eax
    Push(c, c.ecx);  // 0053486F push ecx
    c.ecx = R32(0x921E04u);  // 00534870 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x7F8u);  // 00534876 mov edx, [ecx+0x7F8]
    c.eax = c.esp;  // 0053487C mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0053487E mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 00534882 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00534889);  // 00534884 call 0x0011E570
    c.eax = R32(0x921E04u);  // 00534889 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x8F8u);  // 0053488E mov eax, [eax+0x8F8]
    Push(c, c.eax);  // 00534894 push eax
    CallAt(c, R32(0x9221ECu), 0x0053489B);  // 00534895 call [0x009221EC]
    Push(c, 0x3DCCCCCDu);  // 0053489B push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005348A5);  // 005348A0 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 005348A5 mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x964u);  // 005348AB mov eax, [ecx+0x964]
    Push(c, c.eax);  // 005348B1 push eax
    CallAt(c, R32(0x9221ECu), 0x005348B8);  // 005348B2 call [0x009221EC]
    c.edx = R32(0x921E04u);  // 005348B8 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x7F8u);  // 005348BE mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 005348C4 push eax
    c.ecx = c.esp + 0x190u;  // 005348C5 lea ecx, [esp+0x190]
    Push(c, c.ecx);  // 005348CC push ecx
    CallAt(c, R32(0x922B20u), 0x005348D3);  // 005348CD call [0x00922B20]
    c.edx = R32(c.eax);  // 005348D3 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 005348D5 mov ecx, [eax+0x04]
    W32(c.esp + 0xA4u, c.edx);  // 005348D8 mov [esp+0xA4], edx
    c.edx = R32(c.eax + 0x8u);  // 005348DF mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0xA4u));  // 005348E2 movss xmm2, dword ptr [esp+0xA4]
    W32(c.esp + 0xACu, c.edx);  // 005348EB mov [esp+0xAC], edx
    LoadSS(c, 0, R32(c.esp + 0xACu));  // 005348F2 movss xmm0, dword ptr [esp+0xAC]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBC4u));  // 005348FB addss xmm0, [0x0083EBC4]
    W32(c.esp + 0xA8u, c.ecx);  // 00534903 mov [esp+0xA8], ecx
    LoadSS(c, 1, R32(c.esp + 0xA8u));  // 0053490A movss xmm1, dword ptr [esp+0xA8]
    W32(c.esp + 0x98u, c.xmm[2].u[0]);  // 00534913 movss [esp+0x98], xmm2
    c.eax = R32(c.esp + 0x98u);  // 0053491C mov eax, [esp+0x98]
    W32(c.esp + 0x44u, c.eax);  // 00534923 mov [esp+0x44], eax
    W32(c.esp + 0x9Cu, c.xmm[1].u[0]);  // 00534927 movss [esp+0x9C], xmm1
    c.ecx = R32(c.esp + 0x9Cu);  // 00534930 mov ecx, [esp+0x9C]
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 00534937 movss [esp+0xA0], xmm0
    c.edx = R32(c.esp + 0xA0u);  // 00534940 mov edx, [esp+0xA0]
    c.eax = c.esp + 0x17Cu;  // 00534947 lea eax, [esp+0x17C]
    Push(c, c.esi);  // 0053494E push esi
    Push(c, c.eax);  // 0053494F push eax
    W32(c.esp + 0x50u, c.ecx);  // 00534950 mov [esp+0x50], ecx
    W32(c.esp + 0x54u, c.edx);  // 00534954 mov [esp+0x54], edx
    CallAt(c, R32(0x922B20u), 0x0053495E);  // 00534958 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0053495E mov ecx, [eax]
    W32(c.esp + 0x13Cu, c.ecx);  // 00534960 mov [esp+0x13C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00534967 mov edx, [eax+0x04]
    Push(c, c.esi);  // 0053496A push esi
    W32(c.esp + 0x144u, c.edx);  // 0053496B mov [esp+0x144], edx
    c.eax = R32(c.eax + 0x8u);  // 00534972 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00534975 push 0x00
    c.ecx = c.esp + 0x144u;  // 00534977 lea ecx, [esp+0x144]
    Push(c, c.ecx);  // 0053497E push ecx
    c.edx = c.esp + 0x58u;  // 0053497F lea edx, [esp+0x58]
    W32(c.esp + 0x150u, c.eax);  // 00534983 mov [esp+0x150], eax
    Push(c, c.edx);  // 0053498A push edx
    c.eax = c.esp + 0x110u;  // 0053498B lea eax, [esp+0x110]
    Push(c, c.eax);  // 00534992 push eax
    CallAt(c, R32(0x922414u), 0x00534999);  // 00534993 call [0x00922414]
    LoadSS(c, 0, R32(c.esp + 0x114u));  // 00534999 movss xmm0, dword ptr [esp+0x114]
    c.esp = c.esp + 0x38u;  // 005349A2 add esp, 0x38
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 005349AC lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00534A15;  // 005349B0 jp 0x00534A15
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 005349B2 movss xmm0, dword ptr [esp+0x10]
    if (!(c.xmm[0].f[0] >= F(0x7C6490u))) goto loc_00534A15;  // 005349BF jb 0x00534A15
    c.ecx = c.esp + 0x148u;  // 005349C1 lea ecx, [esp+0x148]
    Push(c, c.esi);  // 005349C8 push esi
    Push(c, c.ecx);  // 005349C9 push ecx
    CallAt(c, R32(0x922B20u), 0x005349D0);  // 005349CA call [0x00922B20]
    c.edx = R32(c.eax);  // 005349D0 mov edx, [eax]
    W32(c.esp + 0x138u, c.edx);  // 005349D2 mov [esp+0x138], edx
    c.ecx = R32(c.eax + 0x4u);  // 005349D9 mov ecx, [eax+0x04]
    W32(c.esp + 0x13Cu, c.ecx);  // 005349DC mov [esp+0x13C], ecx
    c.edx = R32(c.eax + 0x8u);  // 005349E3 mov edx, [eax+0x08]
    c.ecx = R32(0x921E04u);  // 005349E6 mov ecx, [0x00921E04]
    c.eax = c.esp + 0x138u;  // 005349EC lea eax, [esp+0x138]
    Push(c, c.eax);  // 005349F3 push eax
    W32(c.esp + 0x144u, c.edx);  // 005349F4 mov [esp+0x144], edx
    c.edx = R32(c.ecx + 0x7F8u);  // 005349FB mov edx, [ecx+0x7F8]
    Push(c, 0x42F00000u);  // 00534A01 push 0x42F00000
    Push(c, c.edx);  // 00534A06 push edx
    CallAt(c, R32(0x922558u), 0x00534A0D);  // 00534A07 call [0x00922558]
    c.esp = c.esp + 0x14u;  // 00534A0D add esp, 0x14
    goto loc_00534C86;  // 00534A10 jmp 0x00534C86
loc_00534A15:
    c.eax = R32(0x921E04u);  // 00534A15 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00534A1A mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 00534A20 push ecx
    c.edx = c.esp + 0x158u;  // 00534A21 lea edx, [esp+0x158]
    Push(c, c.edx);  // 00534A28 push edx
    CallAt(c, R32(0x922BA0u), 0x00534A2F);  // 00534A29 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00534A2F mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00534A31 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x12Cu, c.ecx);  // 00534A39 mov [esp+0x12C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00534A40 mov edx, [eax+0x04]
    W32(c.esp + 0x130u, c.edx);  // 00534A43 mov [esp+0x130], edx
    c.eax = R32(c.eax + 0x8u);  // 00534A4A mov eax, [eax+0x08]
    c.ecx = c.esp + 0x12Cu;  // 00534A4D lea ecx, [esp+0x12C]
    Push(c, c.ecx);  // 00534A54 push ecx
    c.edx = c.esp + 0x58u;  // 00534A55 lea edx, [esp+0x58]
    Push(c, c.edx);  // 00534A59 push edx
    W32(c.esp + 0x13Cu, c.eax);  // 00534A5A mov [esp+0x13C], eax
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00534A61 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00534A67 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00534A6D movss [esp+0x64], xmm0
    CallAt(c, R32(0x922290u), 0x00534A79);  // 00534A73 call [0x00922290]
    c.eax = R32(c.esp + 0x5Cu);  // 00534A79 mov eax, [esp+0x5C]
    c.ecx = R32(c.esp + 0x60u);  // 00534A7D mov ecx, [esp+0x60]
    c.edx = R32(c.esp + 0x64u);  // 00534A81 mov edx, [esp+0x64]
    LoadSS(c, 1, R32(0x83EF3Cu));  // 00534A85 movss xmm1, dword ptr [0x0083EF3C]
    W32(c.esp + 0x4Cu, c.eax);  // 00534A8D mov [esp+0x4C], eax
    c.eax = R32(0x921E04u);  // 00534A91 mov eax, [0x00921E04]
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 00534A96 movss xmm0, dword ptr [esp+0x4C]
    W32(c.esp + 0x50u, c.ecx);  // 00534A9C mov [esp+0x50], ecx
    c.ecx = R32(c.eax + 0x7F8u);  // 00534AA0 mov ecx, [eax+0x7F8]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00534AA6 mulss xmm0, xmm1
    W32(c.esp + 0x54u, c.edx);  // 00534AAA mov [esp+0x54], edx
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 00534AAE movss [esp+0xD4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 00534AB7 movss xmm0, dword ptr [esp+0x50]
    Push(c, c.ecx);  // 00534ABD push ecx
    c.edx = c.esp + 0x180u;  // 00534ABE lea edx, [esp+0x180]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00534AC5 mulss xmm0, xmm1
    Push(c, c.edx);  // 00534AC9 push edx
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 00534ACA movss [esp+0xE0], xmm0
    CallAt(c, R32(0x922B20u), 0x00534AD9);  // 00534AD3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00534AD9 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00534ADB mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00534ADE mov eax, [eax+0x08]
    W32(c.esp + 0xB8u, c.ecx);  // 00534AE1 mov [esp+0xB8], ecx
    LoadSS(c, 2, R32(c.esp + 0xB8u));  // 00534AE8 movss xmm2, dword ptr [esp+0xB8]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0xDCu));  // 00534AF1 addss xmm2, [esp+0xDC]
    W32(c.esp + 0xBCu, c.edx);  // 00534AFA mov [esp+0xBC], edx
    LoadSS(c, 1, R32(c.esp + 0xBCu));  // 00534B01 movss xmm1, dword ptr [esp+0xBC]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0xE0u));  // 00534B0A addss xmm1, [esp+0xE0]
    W32(c.esp + 0xC0u, c.eax);  // 00534B13 mov [esp+0xC0], eax
    LoadSS(c, 0, R32(c.esp + 0xC0u));  // 00534B1A movss xmm0, dword ptr [esp+0xC0]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7F8A14u));  // 00534B23 addss xmm0, [0x007F8A14]
    W32(c.esp + 0x88u, c.xmm[2].u[0]);  // 00534B2B movss [esp+0x88], xmm2
    c.ecx = R32(c.esp + 0x88u);  // 00534B34 mov ecx, [esp+0x88]
    W32(c.esp + 0x8Cu, c.xmm[1].u[0]);  // 00534B3B movss [esp+0x8C], xmm1
    c.edx = R32(c.esp + 0x8Cu);  // 00534B44 mov edx, [esp+0x8C]
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 00534B4B movss [esp+0x90], xmm0
    c.eax = R32(c.esp + 0x90u);  // 00534B54 mov eax, [esp+0x90]
    Push(c, 0xAu);  // 00534B5B push 0x0A
    Push(c, 0xFFFFFFF6u);  // 00534B5D push 0xFFFFFFF6
    W32(c.esp + 0x3Cu, c.ecx);  // 00534B5F mov [esp+0x3C], ecx
    W32(c.esp + 0x40u, c.edx);  // 00534B63 mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 00534B67 mov [esp+0x44], eax
    CallAt(c, R32(0x922234u), 0x00534B71);  // 00534B6B call [0x00922234]
    Push(c, 0xAu);  // 00534B71 push 0x0A
    Push(c, 0xFFFFFFF6u);  // 00534B73 push 0xFFFFFFF6
    c.edi = c.eax;  // 00534B75 mov edi, eax
    CallAt(c, R32(0x922234u), 0x00534B7D);  // 00534B77 call [0x00922234]
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 00534B7D movss xmm1, dword ptr [esp+0x48]
    LoadSS(c, 3, R32(c.esp + 0x4Cu));  // 00534B83 movss xmm3, dword ptr [esp+0x4C]
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 00534B89 cvtsi2ss xmm2, eax
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 00534B8D cvtsi2ss xmm0, edi
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x44u));  // 00534B91 addss xmm0, [esp+0x44]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00534B97 addss xmm1, xmm2
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 00534B9B movss [esp+0x8C], xmm0
    c.ecx = R32(c.esp + 0x8Cu);  // 00534BA4 mov ecx, [esp+0x8C]
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 00534BAB movss [esp+0x90], xmm1
    c.edx = R32(c.esp + 0x90u);  // 00534BB4 mov edx, [esp+0x90]
    W32(c.esp + 0x94u, c.xmm[3].u[0]);  // 00534BBB movss [esp+0x94], xmm3
    W32(c.esp + 0x44u, c.ecx);  // 00534BC4 mov [esp+0x44], ecx
    W32(c.esp + 0x48u, c.edx);  // 00534BC8 mov [esp+0x48], edx
    c.ecx = R32(0x922E84u);  // 00534BCC mov ecx, [0x00922E84]
    c.eax = R32(c.esp + 0x94u);  // 00534BD2 mov eax, [esp+0x94]
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 00534BD9 movss xmm1, dword ptr [esp+0x48]
    LoadSS(c, 2, R32(c.esp + 0x44u));  // 00534BDF movss xmm2, dword ptr [esp+0x44]
    Push(c, c.ecx);  // 00534BE5 push ecx
    Push(c, 0x0u);  // 00534BE6 push 0x00
    W32(c.esp + 0x54u, c.eax);  // 00534BE8 mov [esp+0x54], eax
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 00534BEC movss xmm0, dword ptr [esp+0x54]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x802728u);  // 00534BF2 subss xmm0, [0x00802728]
    c.edx = c.esp + 0x100u;  // 00534BFA lea edx, [esp+0x100]
    Push(c, c.edx);  // 00534C01 push edx
    c.eax = c.esp + 0x50u;  // 00534C02 lea eax, [esp+0x50]
    Push(c, c.eax);  // 00534C06 push eax
    c.ecx = c.esp + 0x114u;  // 00534C07 lea ecx, [esp+0x114]
    Push(c, c.ecx);  // 00534C0E push ecx
    W32(c.esp + 0x10Cu, c.xmm[2].u[0]);  // 00534C0F movss [esp+0x10C], xmm2
    W32(c.esp + 0x110u, c.xmm[1].u[0]);  // 00534C18 movss [esp+0x110], xmm1
    W32(c.esp + 0x114u, c.xmm[0].u[0]);  // 00534C21 movss [esp+0x114], xmm0
    CallAt(c, R32(0x922414u), 0x00534C30);  // 00534C2A call [0x00922414]
    Push(c, 0x0u);  // 00534C30 push 0x00
    Push(c, 0x0u);  // 00534C32 push 0x00
    Push(c, 0x3DCCCCCDu);  // 00534C34 push 0x3DCCCCCD
    c.edx = c.esp + 0x128u;  // 00534C39 lea edx, [esp+0x128]
    Push(c, c.edx);  // 00534C40 push edx
    Push(c, c.ebp);  // 00534C41 push ebp
    CallAt(c, R32(0x922794u), 0x00534C48);  // 00534C42 call [0x00922794]
    c.esp = c.esp + 0x50u;  // 00534C48 add esp, 0x50
    Push(c, 0x802714u);  // 00534C4B push 0x802714
    c.ecx = c.esp + 0x3Cu;  // 00534C50 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x00534C59);  // 00534C54 call 0x0011EB50
    Push(c, 0x0u);  // 00534C59 push 0x00
    Push(c, 0x0u);  // 00534C5B push 0x00
    Push(c, 0x0u);  // 00534C5D push 0x00
    c.eax = c.esp + 0x44u;  // 00534C5F lea eax, [esp+0x44]
    Push(c, c.eax);  // 00534C63 push eax
    Push(c, c.ebp);  // 00534C64 push ebp
    W8(c.esp + 0x1ACu, uint8_t(0x5u));  // 00534C65 mov byte ptr [esp+0x1AC], 0x05
    CallAt(c, R32(0x9221DCu), 0x00534C73);  // 00534C6D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00534C73 add esp, 0x14
    c.ecx = c.esp + 0x38u;  // 00534C76 lea ecx, [esp+0x38]
    W8(c.esp + 0x198u, uint8_t((c.ebx & 0xFF)));  // 00534C7A mov byte ptr [esp+0x198], bl
    CallAt(c, 0x0011D640, 0x00534C86);  // 00534C81 call 0x0011D640
loc_00534C86:
    c.xmm[0] = X86Xmm{};  // 00534C86 xorps xmm0, xmm0
    Push(c, 0x40800000u);  // 00534C89 push 0x40800000
    Push(c, 0x0u);  // 00534C8E push 0x00
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00534C90 movss [esp+0x18], xmm0
    CallAt(c, R32(0x922238u), 0x00534C9C);  // 00534C96 call [0x00922238]
    { uint32_t ea = (uint32_t)(0x83EC9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00534C9C fadd [0x0083EC9C]
    c.esp = c.esp + 0x8u;  // 00534CA2 add esp, 0x08
    FstpF(c, c.esp + 0x14u);  // 00534CA5 fstp [esp+0x14]
    goto loc_00534D54;  // 00534CA9 jmp 0x00534D54
loc_00534CAE:
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 00534CAE movss xmm1, dword ptr [esp+0x58]
    W32(c.esp + 0x100u, c.xmm[1].u[0]);  // 00534CB4 movss [esp+0x100], xmm1
    LoadSS(c, 1, R32(c.esp + 0x5Cu));  // 00534CBD movss xmm1, dword ptr [esp+0x5C]
    W32(c.esp + 0x104u, c.xmm[1].u[0]);  // 00534CC3 movss [esp+0x104], xmm1
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00534CCC movss xmm1, dword ptr [esp+0x28]
    c.ecx = c.esp + 0x100u;  // 00534CD2 lea ecx, [esp+0x100]
    Push(c, c.ecx);  // 00534CD9 push ecx
    c.edx = c.esp + 0xBCu;  // 00534CDA lea edx, [esp+0xBC]
    W32(c.esp + 0xBCu, c.xmm[1].u[0]);  // 00534CE1 movss [esp+0xBC], xmm1
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00534CEA movss xmm1, dword ptr [esp+0x30]
    Push(c, c.edx);  // 00534CF0 push edx
    W32(c.esp + 0x110u, c.xmm[0].u[0]);  // 00534CF1 movss [esp+0x110], xmm0
    W32(c.esp + 0xC4u, c.xmm[1].u[0]);  // 00534CFA movss [esp+0xC4], xmm1
    W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 00534D03 movss [esp+0xC8], xmm0
    CallAt(c, R32(0x92226Cu), 0x00534D12);  // 00534D0C call [0x0092226C]
    x87_push(c, double(F(0x802710u)));  // 00534D12 fld [0x00802710]
    c.esp = c.esp + 0x8u;  // 00534D18 add esp, 0x08
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00534D1B fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00534D1D fstp st0
    if (da > db) {  // 00534D1F jbe 0x00534D4B
        LoadSS(c, 1, R32(c.esp + 0x10u));  // 00534D21 movss xmm1, dword ptr [esp+0x10]
        LoadSS(c, 0, R32(0x83EBF8u));  // 00534D27 movss xmm0, dword ptr [0x0083EBF8]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00534D2F addss xmm1, xmm0
        W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00534D33 movss [esp+0x10], xmm1
        LoadSS(c, 1, R32(c.esp + 0x14u));  // 00534D39 movss xmm1, dword ptr [esp+0x14]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00534D3F subss xmm1, xmm0
        W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00534D43 movss [esp+0x14], xmm1
        goto loc_00534D54;  // 00534D49 jmp 0x00534D54
    }
    c.xmm[0] = X86Xmm{};  // 00534D4B xorps xmm0, xmm0
loc_00534D4E:
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00534D4E movss [esp+0x10], xmm0
loc_00534D54:
    c.eax = R32(c.esp + 0x28u);  // 00534D54 mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x2Cu);  // 00534D58 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 00534D5C mov edx, [esp+0x30]
    c.xmm[0] = X86Xmm{};  // 00534D60 xorps xmm0, xmm0
    W32(c.esp + 0x58u, c.eax);  // 00534D63 mov [esp+0x58], eax
    c.eax = R32(c.esp + 0x14u);  // 00534D67 mov eax, [esp+0x14]
    W32(c.esp + 0x34u, c.eax);  // 00534D6B mov [esp+0x34], eax
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 00534D6F movss xmm1, dword ptr [esp+0x34]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x5Cu, c.ecx);  // 00534D78 mov [esp+0x5C], ecx
    W32(c.esp + 0x60u, c.edx);  // 00534D7C mov [esp+0x60], edx
    if (fa > fb) {  // 00534D80 jbe 0x00534D86
        c.eax = c.ebx;  // 00534D82 mov eax, ebx
        goto loc_00534D88;  // 00534D84 jmp 0x00534D88
    }
    c.eax = 0u;  // 00534D86 xor eax, eax
loc_00534D88:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00534D88 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00534D8F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00534D93 jnp 0x00534DA9
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 00534D95 movss xmm0, dword ptr [esp+0x14]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBF8u);  // 00534D9B subss xmm0, [0x0083EBF8]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00534DA3 movss [esp+0x14], xmm0
    }
    Push(c, 0x3DCCCCCDu);  // 00534DA9 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00534DB3);  // 00534DAE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00534DB3 add esp, 0x04
    goto loc_005346C0;  // 00534DB6 jmp 0x005346C0
}

// BroLvl_kasserine_Ev02RoofBaddieCheckers (00540090): calls the script interface's GScr_GetEntArray ("ev02_roof_baddie_checker00"), the script interface's GScr_GetEntArray ("ev02_roof_baddie_checker01"), the script interface's Scr_EndOn, the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's GScr_IsSentient, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, the script interface's GScr_IsTouching, DynArray_Resize, the script interface's GScr_IsTouching, DynArray_Resize (4 times), the script interface's ScrActor_SetRef_12a0, the script interface's Scr_RandomIntRange, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's GScr_IsSentient, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize (2 times), the script interface's ScrActor_SetRef_12a0, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Set, Scr_WaitFrames, Scr_Wait; sets to 1 the bytes +0x54, +0x50, +0x50, +0x50, +0x2C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_Ev02RoofBaddieCheckers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00540090 push 0xFFFFFFFF
    Push(c, 0x34A544u);  // 00540092 push 0x34A544
    c.eax = R32(c.fs_base);  // 00540097 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0054009D push eax
    W32(c.fs_base, c.esp);  // 0054009E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 005400A5 sub esp, 0x38
    Push(c, c.ebx);  // 005400A8 push ebx
    Push(c, c.ebp);  // 005400A9 push ebp
    Push(c, c.esi);  // 005400AA push esi
    Push(c, c.edi);  // 005400AB push edi
    c.edi = 0u;  // 005400AC xor edi, edi
    W32(c.esp + 0x30u, c.edi);  // 005400AE mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 005400B2 mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.edi);  // 005400B6 mov [esp+0x38], edi
    c.ebp = 0u;  // 005400BA xor ebp, ebp
    W32(c.esp + 0x50u, c.edi);  // 005400BC mov [esp+0x50], edi
    W32(c.esp + 0x3Cu, c.edi);  // 005400C0 mov [esp+0x3C], edi
    W32(c.esp + 0x40u, c.edi);  // 005400C4 mov [esp+0x40], edi
    W32(c.esp + 0x44u, c.ebp);  // 005400C8 mov [esp+0x44], ebp
    Push(c, 0x803840u);  // 005400CC push 0x803840
    c.ecx = c.esp + 0x14u;  // 005400D1 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 005400D5 mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011EB50, 0x005400DF);  // 005400DA call 0x0011EB50
    Push(c, c.edi);  // 005400DF push edi
    Push(c, c.edi);  // 005400E0 push edi
    Push(c, c.edi);  // 005400E1 push edi
    c.eax = c.esp + 0x1Cu;  // 005400E2 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005400E6 push 0xD786B4C
    Push(c, c.eax);  // 005400EB push eax
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 005400EC mov byte ptr [esp+0x64], 0x02
    CallAt(c, R32(0x9221C4u), 0x005400F7);  // 005400F1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005400F7 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005400FA lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 005400FE mov [esp+0x1C], eax
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 00540102 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x0054010C);  // 00540107 call 0x0011D640
    Push(c, 0x803824u);  // 0054010C push 0x803824
    c.ecx = c.esp + 0x14u;  // 00540111 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0054011A);  // 00540115 call 0x0011EB50
    Push(c, c.edi);  // 0054011A push edi
    Push(c, c.edi);  // 0054011B push edi
    Push(c, c.edi);  // 0054011C push edi
    c.ecx = c.esp + 0x1Cu;  // 0054011D lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00540121 push 0xD786B4C
    Push(c, c.ecx);  // 00540126 push ecx
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 00540127 mov byte ptr [esp+0x64], 0x03
    CallAt(c, R32(0x9221C4u), 0x00540132);  // 0054012C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00540132 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00540135 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.eax);  // 00540139 mov [esp+0x20], eax
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 0054013D mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x00540147);  // 00540142 call 0x0011D640
    c.eax = R32(0x921E04u);  // 00540147 mov eax, [0x00921E04]
    if (c.eax != c.edi) {  // 0054014E jz 0x00540155
        c.eax = c.eax + 0x4u;  // 00540150 add eax, 0x04
        goto loc_00540157;  // 00540153 jmp 0x00540157
    }
    c.eax = 0u;  // 00540155 xor eax, eax
loc_00540157:
    c.eax = R32(c.eax);  // 00540157 mov eax, [eax]
    Push(c, 0x660E8976u);  // 00540159 push 0x660E8976
    Push(c, c.eax);  // 0054015E push eax
    CallAt(c, R32(0x922188u), 0x00540165);  // 0054015F call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00540165 add esp, 0x08
loc_00540168:
    if (c.ebp == c.edi) goto loc_0054017B;  // 0054016A jz 0x0054017B
    c.esp = c.esp;  // 0054016C lea esp, [esp]
loc_00540170:
    if (c.ebp != c.edi) {  // 00540172 jz 0x00540177
        c.ebp = c.ebp - 1u;  // 00540174 dec ebp
        if (c.ebp != 0) goto loc_00540170;  // 00540175 jnz 0x00540170
    }
    W32(c.esp + 0x44u, c.ebp);  // 00540177 mov [esp+0x44], ebp
loc_0054017B:
    Push(c, 0x83208Cu);  // 0054017B push 0x83208C
    c.ecx = c.esp + 0x18u;  // 00540180 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00540189);  // 00540184 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 00540189 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0054018D push edx
    c.eax = c.esp + 0x34u;  // 0054018E lea eax, [esp+0x34]
    Push(c, c.eax);  // 00540192 push eax
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 00540193 mov byte ptr [esp+0x58], 0x04
    CallAt(c, R32(0x9223D0u), 0x0054019E);  // 00540198 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0054019E add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005401A1 lea ecx, [esp+0x14]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 005401A5 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x005401AF);  // 005401AA call 0x0011D640
    c.eax = R32(c.esp + 0x38u);  // 005401AF mov eax, [esp+0x38]
    if (int32_t(c.eax) <= int32_t(c.edi)) goto loc_005403C2;  // 005401B5 jle 0x005403C2
    c.esi = 0x1u;  // 005401BB mov esi, 0x01
loc_005401C0:
    c.ebx = c.esi - 0x1u;  // 005401C0 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 005401C5 jnb 0x005401D0
        c.ecx = R32(c.esp + 0x30u);  // 005401C7 mov ecx, [esp+0x30]
        c.eax = c.edi + c.ecx * 1;  // 005401CB lea eax, [edi+ecx*1]
        goto loc_005401E4;  // 005401CE jmp 0x005401E4
    }
    c.edx = c.esi + 0x3u;  // 005401D0 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005401D3 push edx
    Push(c, c.esi);  // 005401D4 push esi
    c.ecx = c.esp + 0x38u;  // 005401D5 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x005401DE);  // 005401D9 call 0x00015A90
    c.eax = R32(c.esp + 0x30u);  // 005401DE mov eax, [esp+0x30]
    c.eax = c.eax + c.edi;  // 005401E2 add eax, edi
loc_005401E4:
    c.eax = R32(c.eax);  // 005401E4 mov eax, [eax]
    Push(c, c.eax);  // 005401E6 push eax
    CallAt(c, R32(0x922210u), 0x005401ED);  // 005401E7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 005401ED add esp, 0x04
    if (c.eax == 0) goto loc_005403AF;  // 005401F2 jz 0x005403AF
    if (c.ebx < R32(c.esp + 0x38u)) {  // 005401FC jnb 0x00540207
        c.ecx = R32(c.esp + 0x30u);  // 005401FE mov ecx, [esp+0x30]
        c.eax = c.edi + c.ecx * 1;  // 00540202 lea eax, [edi+ecx*1]
        goto loc_0054021B;  // 00540205 jmp 0x0054021B
    }
    c.edx = c.esi + 0x3u;  // 00540207 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0054020A push edx
    Push(c, c.esi);  // 0054020B push esi
    c.ecx = c.esp + 0x38u;  // 0054020C lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x00540215);  // 00540210 call 0x00015A90
    c.eax = R32(c.esp + 0x30u);  // 00540215 mov eax, [esp+0x30]
    c.eax = c.eax + c.edi;  // 00540219 add eax, edi
loc_0054021B:
    c.eax = R32(c.eax);  // 0054021B mov eax, [eax]
    Push(c, c.eax);  // 0054021D push eax
    CallAt(c, R32(0x922220u), 0x00540224);  // 0054021E call [0x00922220]
    c.esp = c.esp + 0x4u;  // 00540224 add esp, 0x04
    if (c.eax == 0) goto loc_005403AF;  // 00540229 jz 0x005403AF
    if (c.ebx < R32(c.esp + 0x38u)) {  // 00540233 jnb 0x0054023E
        c.ecx = R32(c.esp + 0x30u);  // 00540235 mov ecx, [esp+0x30]
        c.eax = c.edi + c.ecx * 1;  // 00540239 lea eax, [edi+ecx*1]
        goto loc_00540252;  // 0054023C jmp 0x00540252
    }
    c.edx = c.esi + 0x3u;  // 0054023E lea edx, [esi+0x03]
    Push(c, c.edx);  // 00540241 push edx
    Push(c, c.esi);  // 00540242 push esi
    c.ecx = c.esp + 0x38u;  // 00540243 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x0054024C);  // 00540247 call 0x00015A90
    c.eax = R32(c.esp + 0x30u);  // 0054024C mov eax, [esp+0x30]
    c.eax = c.eax + c.edi;  // 00540250 add eax, edi
loc_00540252:
    c.eax = R32(c.eax);  // 00540252 mov eax, [eax]
    Push(c, c.eax);  // 00540254 push eax
    CallAt(c, 0x0011DB20, 0x0054025A);  // 00540255 call 0x0011DB20
    c.ebp = c.eax;  // 0054025A mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0054025C add esp, 0x04
    if (c.ebp == 0) {  // 00540261 jnz 0x00540268
        c.ebp = 0x922E94u;  // 00540263 mov ebp, 0x922E94
    }
    Push(c, 0x9E1842ADu);  // 00540268 push 0x9E1842AD
    c.ecx = c.ebp;  // 0054026D mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00540274);  // 0054026F call 0x0011DB70
    if (c.eax == 0) {  // 00540276 jnz 0x00540293
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00540278 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.ecx & 0xFF)));  // 0054027E mov byte ptr [esp+0x18], cl
        c.edx = R32(c.esp + 0x18u);  // 00540282 mov edx, [esp+0x18]
        Push(c, c.edx);  // 00540286 push edx
        Push(c, 0x9E1842ADu);  // 00540287 push 0x9E1842AD
        c.ecx = c.ebp;  // 0054028C mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00540293);  // 0054028E call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 00540293 mov byte ptr [eax], 0x00
    if (c.ebx < R32(c.esp + 0x38u)) {  // 0054029A jnb 0x005402A4
        c.eax = R32(c.esp + 0x30u);  // 0054029C mov eax, [esp+0x30]
        c.eax = c.eax + c.edi;  // 005402A0 add eax, edi
        goto loc_005402B9;  // 005402A2 jmp 0x005402B9
    }
    c.ecx = c.esi + 0x3u;  // 005402A4 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 005402A7 push ecx
    Push(c, c.esi);  // 005402A8 push esi
    c.ecx = c.esp + 0x38u;  // 005402A9 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x005402B2);  // 005402AD call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 005402B2 mov edx, [esp+0x30]
    c.eax = c.edi + c.edx * 1;  // 005402B6 lea eax, [edi+edx*1]
loc_005402B9:
    c.ecx = R32(c.esp + 0x1Cu);  // 005402B9 mov ecx, [esp+0x1C]
    c.eax = R32(c.eax);  // 005402BD mov eax, [eax]
    Push(c, c.ecx);  // 005402BF push ecx
    Push(c, c.eax);  // 005402C0 push eax
    CallAt(c, R32(0x922530u), 0x005402C7);  // 005402C1 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 005402C7 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00540350;  // 005402CC jnz 0x00540350
    if (c.ebx < R32(c.esp + 0x38u)) {  // 005402D6 jnb 0x005402E1
        c.edx = R32(c.esp + 0x30u);  // 005402D8 mov edx, [esp+0x30]
        c.eax = c.edi + c.edx * 1;  // 005402DC lea eax, [edi+edx*1]
        goto loc_005402F6;  // 005402DF jmp 0x005402F6
    }
    c.eax = c.esi + 0x3u;  // 005402E1 lea eax, [esi+0x03]
    Push(c, c.eax);  // 005402E4 push eax
    Push(c, c.esi);  // 005402E5 push esi
    c.ecx = c.esp + 0x38u;  // 005402E6 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x005402EF);  // 005402EA call 0x00015A90
    c.ecx = R32(c.esp + 0x30u);  // 005402EF mov ecx, [esp+0x30]
    c.eax = c.edi + c.ecx * 1;  // 005402F3 lea eax, [edi+ecx*1]
loc_005402F6:
    c.edx = R32(c.esp + 0x20u);  // 005402F6 mov edx, [esp+0x20]
    c.eax = R32(c.eax);  // 005402FA mov eax, [eax]
    Push(c, c.edx);  // 005402FC push edx
    Push(c, c.eax);  // 005402FD push eax
    CallAt(c, R32(0x922530u), 0x00540304);  // 005402FE call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00540304 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00540350;  // 00540309 jnz 0x00540350
    if (c.ebx < R32(c.esp + 0x38u)) {  // 0054030F jnb 0x0054031A
        c.eax = R32(c.esp + 0x30u);  // 00540311 mov eax, [esp+0x30]
        c.ebp = c.edi + c.eax * 1;  // 00540315 lea ebp, [edi+eax*1]
        goto loc_0054032F;  // 00540318 jmp 0x0054032F
    }
    c.ecx = c.esi + 0x3u;  // 0054031A lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0054031D push ecx
    Push(c, c.esi);  // 0054031E push esi
    c.ecx = c.esp + 0x38u;  // 0054031F lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x00540328);  // 00540323 call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 00540328 mov edx, [esp+0x30]
    c.ebp = c.edi + c.edx * 1;  // 0054032C lea ebp, [edi+edx*1]
loc_0054032F:
    c.ebx = R32(c.esp + 0x44u);  // 0054032F mov ebx, [esp+0x44]
    c.eax = c.ebx + 0x4u;  // 00540333 lea eax, [ebx+0x04]
    Push(c, c.eax);  // 00540336 push eax
    c.ecx = c.ebx + 0x1u;  // 00540337 lea ecx, [ebx+0x01]
    Push(c, c.ecx);  // 0054033A push ecx
    c.ecx = c.esp + 0x44u;  // 0054033B lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x00540344);  // 0054033F call 0x00015A90
    c.edx = R32(c.ebp);  // 00540344 mov edx, [ebp]
    c.eax = R32(c.esp + 0x3Cu);  // 00540347 mov eax, [esp+0x3C]
    W32(c.eax + c.ebx * 4, c.edx);  // 0054034B mov [eax+ebx*4], edx
    goto loc_005403AB;  // 0054034E jmp 0x005403AB
loc_00540350:
    c.ebp = R32(0x921E04u);  // 00540350 mov ebp, [0x00921E04]
    c.eax = R32(c.ebp + 0x88Cu);  // 00540356 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 0054035C add ebp, 0x884
    if (int32_t(c.eax) == 0) {  // 00540364 jnbe 0x00540371
        Push(c, 0x4u);  // 00540366 push 0x04
        Push(c, 0x1u);  // 00540368 push 0x01
        c.ecx = c.ebp;  // 0054036A mov ecx, ebp
        CallAt(c, 0x00015A90, 0x00540371);  // 0054036C call 0x00015A90
    }
    ua = c.ebx; ub = R32(c.esp + 0x38u);
    c.ebp = R32(c.ebp);  // 00540375 mov ebp, [ebp]
    if (ua < ub) {  // 00540378 jnb 0x00540383
        c.ecx = R32(c.esp + 0x30u);  // 0054037A mov ecx, [esp+0x30]
        c.eax = c.edi + c.ecx * 1;  // 0054037E lea eax, [edi+ecx*1]
        goto loc_00540397;  // 00540381 jmp 0x00540397
    }
    c.edx = c.esi + 0x3u;  // 00540383 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00540386 push edx
    Push(c, c.esi);  // 00540387 push esi
    c.ecx = c.esp + 0x38u;  // 00540388 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x00540391);  // 0054038C call 0x00015A90
    c.eax = R32(c.esp + 0x30u);  // 00540391 mov eax, [esp+0x30]
    c.eax = c.eax + c.edi;  // 00540395 add eax, edi
loc_00540397:
    c.edx = R32(c.ebp);  // 00540397 mov edx, [ebp]
    Push(c, c.ecx);  // 0054039A push ecx
    c.ecx = c.esp;  // 0054039B mov ecx, esp
    W32(c.ecx, c.edx);  // 0054039D mov [ecx], edx
    c.eax = R32(c.eax);  // 0054039F mov eax, [eax]
    Push(c, c.eax);  // 005403A1 push eax
    CallAt(c, R32(0x922D74u), 0x005403A8);  // 005403A2 call [0x00922D74]
    c.esp = c.esp + 0x8u;  // 005403A8 add esp, 0x08
loc_005403AB:
    c.ebp = R32(c.esp + 0x44u);  // 005403AB mov ebp, [esp+0x44]
loc_005403AF:
    c.eax = R32(c.esp + 0x38u);  // 005403AF mov eax, [esp+0x38]
    c.esi = c.esi + 1u;  // 005403B3 inc esi
    c.ecx = c.esi - 0x1u;  // 005403B4 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005403B7 add edi, 0x04
    if (int32_t(c.ecx) < int32_t(c.eax)) goto loc_005401C0;  // 005403BC jl 0x005401C0
loc_005403C2:
    if (int32_t(c.ebp) <= int32_t(0x5u)) goto loc_005405AD;  // 005403C5 jle 0x005405AD
    c.xmm[0].f[0] = float(int32_t(c.ebp));  // 005403CB cvtsi2ss xmm0, ebp
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x7C6490u));  // 005403CF mulss xmm0, [0x007C6490]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 005403DE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 005403E2 jnp 0x005403EE
        c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 005403E4 cvttss2si edx, xmm0
        W32(c.esp + 0x10u, c.edx);  // 005403E8 mov [esp+0x10], edx
        goto loc_005403F7;  // 005403EC jmp 0x005403F7
    }
    c.eax = R32(0x922EC0u);  // 005403EE mov eax, [0x00922EC0]
    W32(c.esp + 0x10u, c.eax);  // 005403F3 mov [esp+0x10], eax
loc_005403F7:
    c.eax = R32(c.esp + 0x10u);  // 005403F7 mov eax, [esp+0x10]
    if (c.eax == 0) goto loc_005405AD;  // 005403FD jz 0x005405AD
    c.ecx = c.ebp - 0x1u;  // 00540403 lea ecx, [ebp-0x01]
    W32(c.esp + 0x24u, c.ecx);  // 00540406 mov [esp+0x24], ecx
    c.ebx = c.ebx;  // 0054040A lea ebx, [ebx]
loc_00540410:
    c.edx = R32(c.esp + 0x24u);  // 00540410 mov edx, [esp+0x24]
    Push(c, c.edx);  // 00540414 push edx
    Push(c, 0x0u);  // 00540415 push 0x00
    CallAt(c, R32(0x922234u), 0x0054041D);  // 00540417 call [0x00922234]
    c.esi = c.eax;  // 0054041D mov esi, eax
    c.esp = c.esp + 0x8u;  // 0054041F add esp, 0x08
    if (c.esi >= c.ebp) {  // 00540424 jb 0x00540437
        c.ecx = c.esi + 0x4u;  // 00540426 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00540429 push ecx
        c.edx = c.esi + 0x1u;  // 0054042A lea edx, [esi+0x01]
        Push(c, c.edx);  // 0054042D push edx
        c.ecx = c.esp + 0x44u;  // 0054042E lea ecx, [esp+0x44]
        CallAt(c, 0x00015A90, 0x00540437);  // 00540432 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x3Cu);  // 00540437 mov eax, [esp+0x3C]
    c.ebp = c.esi * 4;  // 0054043B lea ebp, [esi*4]
    c.edi = c.eax + c.ebp * 1;  // 00540442 lea edi, [eax+ebp*1]
    c.eax = R32(c.edi);  // 00540445 mov eax, [edi]
    Push(c, c.eax);  // 00540447 push eax
    CallAt(c, R32(0x922210u), 0x0054044E);  // 00540448 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0054044E add esp, 0x04
    if (c.eax == 0) goto loc_0054058F;  // 00540453 jz 0x0054058F
    if (c.esi >= R32(c.esp + 0x44u)) {  // 0054045D jb 0x00540477
        c.ecx = c.esi + 0x4u;  // 0054045F lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00540462 push ecx
        c.edx = c.esi + 0x1u;  // 00540463 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00540466 push edx
        c.ecx = c.esp + 0x44u;  // 00540467 lea ecx, [esp+0x44]
        CallAt(c, 0x00015A90, 0x00540470);  // 0054046B call 0x00015A90
        c.eax = R32(c.esp + 0x3Cu);  // 00540470 mov eax, [esp+0x3C]
        c.edi = c.eax + c.ebp * 1;  // 00540474 lea edi, [eax+ebp*1]
    }
    c.eax = R32(c.edi);  // 00540477 mov eax, [edi]
    Push(c, c.eax);  // 00540479 push eax
    CallAt(c, R32(0x922220u), 0x00540480);  // 0054047A call [0x00922220]
    c.esp = c.esp + 0x4u;  // 00540480 add esp, 0x04
    if (c.eax == 0) goto loc_0054058F;  // 00540485 jz 0x0054058F
    if (c.esi >= R32(c.esp + 0x44u)) {  // 0054048F jb 0x005404A9
        c.ecx = c.esi + 0x4u;  // 00540491 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00540494 push ecx
        c.edx = c.esi + 0x1u;  // 00540495 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00540498 push edx
        c.ecx = c.esp + 0x44u;  // 00540499 lea ecx, [esp+0x44]
        CallAt(c, 0x00015A90, 0x005404A2);  // 0054049D call 0x00015A90
        c.eax = R32(c.esp + 0x3Cu);  // 005404A2 mov eax, [esp+0x3C]
        c.edi = c.eax + c.ebp * 1;  // 005404A6 lea edi, [eax+ebp*1]
    }
    c.ecx = R32(c.edi);  // 005404A9 mov ecx, [edi]
    Push(c, c.ecx);  // 005404AB push ecx
    CallAt(c, 0x0011DB20, 0x005404B1);  // 005404AC call 0x0011DB20
    c.ebx = c.eax;  // 005404B1 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 005404B3 add esp, 0x04
    if (c.ebx == 0) {  // 005404B8 jnz 0x005404BF
        c.ebx = 0x922E94u;  // 005404BA mov ebx, 0x922E94
    }
    Push(c, 0x9E1842ADu);  // 005404BF push 0x9E1842AD
    c.ecx = c.ebx;  // 005404C4 mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x005404CB);  // 005404C6 call 0x0011DB70
    if (c.eax == 0) {  // 005404CD jnz 0x005404EA
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 005404CF mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x28u, uint8_t((c.edx & 0xFF)));  // 005404D5 mov byte ptr [esp+0x28], dl
        c.eax = R32(c.esp + 0x28u);  // 005404D9 mov eax, [esp+0x28]
        Push(c, c.eax);  // 005404DD push eax
        Push(c, 0x9E1842ADu);  // 005404DE push 0x9E1842AD
        c.ecx = c.ebx;  // 005404E3 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x005404EA);  // 005404E5 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00540593;  // 005404ED jnz 0x00540593
    c.ebx = R32(0x921E04u);  // 005404F3 mov ebx, [0x00921E04]
    c.eax = R32(c.ebx + 0x88Cu);  // 005404F9 mov eax, [ebx+0x88C]
    c.ebx = c.ebx + 0x884u;  // 005404FF add ebx, 0x884
    if (int32_t(c.eax) == 0) {  // 00540507 jnbe 0x00540514
        Push(c, 0x4u);  // 00540509 push 0x04
        Push(c, 0x1u);  // 0054050B push 0x01
        c.ecx = c.ebx;  // 0054050D mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00540514);  // 0054050F call 0x00015A90
    }
    ua = c.esi; ub = R32(c.esp + 0x44u);
    c.ebx = R32(c.ebx);  // 00540518 mov ebx, [ebx]
    if (ua >= ub) {  // 0054051A jb 0x00540534
        c.ecx = c.esi + 0x4u;  // 0054051C lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0054051F push ecx
        c.edx = c.esi + 0x1u;  // 00540520 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00540523 push edx
        c.ecx = c.esp + 0x44u;  // 00540524 lea ecx, [esp+0x44]
        CallAt(c, 0x00015A90, 0x0054052D);  // 00540528 call 0x00015A90
        c.eax = R32(c.esp + 0x3Cu);  // 0054052D mov eax, [esp+0x3C]
        c.edi = c.eax + c.ebp * 1;  // 00540531 lea edi, [eax+ebp*1]
    }
    Push(c, c.ecx);  // 00540534 push ecx
    c.ecx = R32(c.ebx);  // 00540535 mov ecx, [ebx]
    c.eax = c.esp;  // 00540537 mov eax, esp
    W32(c.eax, c.ecx);  // 00540539 mov [eax], ecx
    c.edx = R32(c.edi);  // 0054053B mov edx, [edi]
    Push(c, c.edx);  // 0054053D push edx
    CallAt(c, R32(0x922D74u), 0x00540544);  // 0054053E call [0x00922D74]
    c.eax = R32(c.esp + 0x4Cu);  // 00540544 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x8u;  // 00540548 add esp, 0x08
    if (c.esi >= c.eax) {  // 0054054D jb 0x00540565
        c.eax = c.esi + 0x4u;  // 0054054F lea eax, [esi+0x04]
        Push(c, c.eax);  // 00540552 push eax
        c.esi = c.esi + 1u;  // 00540553 inc esi
        Push(c, c.esi);  // 00540554 push esi
        c.ecx = c.esp + 0x44u;  // 00540555 lea ecx, [esp+0x44]
        CallAt(c, 0x00015A90, 0x0054055E);  // 00540559 call 0x00015A90
        c.ecx = R32(c.esp + 0x3Cu);  // 0054055E mov ecx, [esp+0x3C]
        c.edi = c.ecx + c.ebp * 1;  // 00540562 lea edi, [ecx+ebp*1]
    }
    c.edx = R32(c.edi);  // 00540565 mov edx, [edi]
    Push(c, c.edx);  // 00540567 push edx
    CallAt(c, 0x0011DB20, 0x0054056D);  // 00540568 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0054056D add esp, 0x04
    if (c.eax == 0) {  // 00540572 jnz 0x00540579
        c.eax = 0x922E94u;  // 00540574 mov eax, 0x922E94
    }
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 00540579 mov byte ptr [esp+0x2C], 0x01
    c.ecx = R32(c.esp + 0x2Cu);  // 0054057E mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00540582 push ecx
    Push(c, 0x9E1842ADu);  // 00540583 push 0x9E1842AD
    c.ecx = c.eax;  // 00540588 mov ecx, eax
    CallAt(c, 0x0011EA10, 0x0054058F);  // 0054058A call 0x0011EA10
loc_0054058F:
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) - 1u);  // 0054058F dec [esp+0x10]
loc_00540593:
    Push(c, 0x0u);  // 00540593 push 0x00
    CallAt(c, 0x0011E540, 0x0054059A);  // 00540595 call 0x0011E540
    c.eax = R32(c.esp + 0x14u);  // 0054059A mov eax, [esp+0x14]
    c.ebp = R32(c.esp + 0x48u);  // 0054059E mov ebp, [esp+0x48]
    c.esp = c.esp + 0x4u;  // 005405A2 add esp, 0x04
    if (c.eax != 0) goto loc_00540410;  // 005405A7 jnz 0x00540410
loc_005405AD:
    Push(c, 0x40C00000u);  // 005405AD push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x005405B7);  // 005405B2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005405B7 add esp, 0x04
    c.edi = 0u;  // 005405BA xor edi, edi
    goto loc_00540168;  // 005405BC jmp 0x00540168
}

// BroLvl_kasserine_Ev02SeekPlayer (005405D0): calls the script interface's ScrEnt_GetOrigin, Scr_GetNodeArray ("targetname", "ev02_seek_player_nodes"), the script interface's ScrEnt_GetOrigin, BroScr_GetClosestNodeFromArray, the script interface's ScrSentient_SetInt_30, the script interface's ScrActor_SetInt_7e8, the script interface's ScrPathNode_GetOrigin, the script interface's ScrEnt_GetOrigin, the script interface's Scr_DistanceSquared, the script interface's ScrPathNode_GetOrigin, the script interface's ScrEnt_GetOrigin, the script interface's Scr_DistanceSquared, ScrCall_ScrSentient_GetTeam, the script interface's ScrEnt_GetOrigin ("axis"), the script interface's Scr_DistanceSquared, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, the script interface's ScrEnt_GetOrigin, BroScr_GetClosestNodeFromArray, the script interface's ScrPathNode_GetOrigin, the script interface's ScrEnt_GetOrigin, the script interface's Scr_DistanceSquared, the script interface's GScr_SetGoalPosFromNode, ScrCall_ScrSentient_GetTeam, the script interface's ScrActor_SetRef_12a0 ("axis"), the script interface's ScrSentient_SetInt_30, the script interface's ScrActor_SetInt_7e8, the script interface's ScrEnt_GetOrigin (2 times), the script interface's ScrActor_SetInt_7e8, Scr_Wait, DynArray_Resize, the script interface's ScrActor_SetRef_12a0, the script interface's ScrSentient_SetInt_30, the script interface's ScrActor_SetInt_7e8, the script interface's GScr_GetNode ("targetname", "ev02_player_seek_cancelled_baddy_goto_node"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free (2 times); sets to 1 the bytes +0x154, +0x14C, +0x14C, +0x24, +0x14C, +0x30, +0x30, +0x14C of an object it holds (the level object for a notify); threads of BroLvl_kasserine_GoToNodeUntilNear; in an SEH frame, its script strings released
void BroLvl_kasserine_Ev02SeekPlayer(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 005405D0 push 0xFFFFFFFF
    Push(c, 0x34A5A6u);  // 005405D2 push 0x34A5A6
    c.eax = R32(c.fs_base);  // 005405D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005405DD push eax
    W32(c.fs_base, c.esp);  // 005405DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x134u;  // 005405E5 sub esp, 0x134
    Push(c, c.ebx);  // 005405EB push ebx
    Push(c, c.ebp);  // 005405EC push ebp
    c.ebp = 0u;  // 005405ED xor ebp, ebp
    Push(c, c.esi);  // 005405EF push esi
    Push(c, c.edi);  // 005405F0 push edi
    W32(c.esp + 0x3Cu, c.ebp);  // 005405F1 mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 005405F5 mov [esp+0x40], ebp
    W32(c.esp + 0x44u, c.ebp);  // 005405F9 mov [esp+0x44], ebp
    W32(c.esp + 0x14Cu, c.ebp);  // 005405FD mov [esp+0x14C], ebp
    W32(c.esp + 0x48u, c.ebp);  // 00540604 mov [esp+0x48], ebp
    W32(c.esp + 0x4Cu, c.ebp);  // 00540608 mov [esp+0x4C], ebp
    W32(c.esp + 0x50u, c.ebp);  // 0054060C mov [esp+0x50], ebp
    LoadSS(c, 0, R32(0x922EACu));  // 00540610 movss xmm0, dword ptr [0x00922EAC]
    c.esi = R32(c.esp + 0x154u);  // 00540618 mov esi, [esp+0x154]
    c.eax = c.esp + 0x30u;  // 0054061F lea eax, [esp+0x30]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00540623 movss [esp+0x10], xmm0
    c.xmm[0] = X86Xmm{};  // 00540629 xorps xmm0, xmm0
    Push(c, c.esi);  // 0054062C push esi
    Push(c, c.eax);  // 0054062D push eax
    W8(c.esp + 0x154u, uint8_t(0x1u));  // 0054062E mov byte ptr [esp+0x154], 0x01
    W32(c.esp + 0x28u, c.ebp);  // 00540636 mov [esp+0x28], ebp
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 0054063A mov byte ptr [esp+0x30], 0x00
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0054063F movss [esp+0x34], xmm0
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 00540645 mov byte ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x922B20u), 0x00540650);  // 0054064A call [0x00922B20]
    c.ecx = R32(c.eax);  // 00540650 mov ecx, [eax]
    W32(c.esp + 0x70u, c.ecx);  // 00540652 mov [esp+0x70], ecx
    c.edx = R32(c.eax + 0x4u);  // 00540656 mov edx, [eax+0x04]
    c.esp = c.esp + 0x8u;  // 00540659 add esp, 0x08
    W32(c.esp + 0x6Cu, c.edx);  // 0054065C mov [esp+0x6C], edx
    c.eax = R32(c.eax + 0x8u);  // 00540660 mov eax, [eax+0x08]
    Push(c, 0x82DDA8u);  // 00540663 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00540668 lea ecx, [esp+0x18]
    W32(c.esp + 0x74u, c.eax);  // 0054066C mov [esp+0x74], eax
    CallAt(c, 0x0011EB50, 0x00540675);  // 00540670 call 0x0011EB50
    SetLow8(c.ebx, 0x2u);  // 00540675 mov bl, 0x02
    Push(c, 0x80388Cu);  // 00540677 push 0x80388C
    c.ecx = c.esp + 0x1Cu;  // 0054067C lea ecx, [esp+0x1C]
    W8(c.esp + 0x150u, uint8_t((c.ebx & 0xFF)));  // 00540680 mov byte ptr [esp+0x150], bl
    CallAt(c, 0x0011EB50, 0x0054068C);  // 00540687 call 0x0011EB50
    c.ecx = c.esp + 0x3Cu;  // 0054068C lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00540690 push ecx
    c.edx = c.esp + 0x18u;  // 00540691 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00540695 push edx
    c.eax = c.esp + 0x20u;  // 00540696 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0054069A push eax
    W8(c.esp + 0x158u, uint8_t(0x3u));  // 0054069B mov byte ptr [esp+0x158], 0x03
    CallAt(c, 0x0011F1B0, 0x005406A8);  // 005406A3 call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 005406A8 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 005406AB lea ecx, [esp+0x18]
    W8(c.esp + 0x14Cu, uint8_t((c.ebx & 0xFF)));  // 005406AF mov byte ptr [esp+0x14C], bl
    CallAt(c, 0x0011D640, 0x005406BB);  // 005406B6 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 005406BB lea ecx, [esp+0x14]
    W8(c.esp + 0x14Cu, uint8_t(0x1u));  // 005406BF mov byte ptr [esp+0x14C], 0x01
    CallAt(c, 0x0011D640, 0x005406CC);  // 005406C7 call 0x0011D640
    c.ecx = R32(0x921E04u);  // 005406CC mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x7F8u);  // 005406D2 mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 005406D8 push edx
    c.eax = c.esp + 0x34u;  // 005406D9 lea eax, [esp+0x34]
    Push(c, c.eax);  // 005406DD push eax
    CallAt(c, R32(0x922B20u), 0x005406E4);  // 005406DE call [0x00922B20]
    c.esp = c.esp + 0x8u;  // 005406E4 add esp, 0x08
    c.ecx = c.esp + 0x48u;  // 005406E7 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005406EB push ecx
    c.edx = c.esp + 0x40u;  // 005406EC lea edx, [esp+0x40]
    Push(c, c.edx);  // 005406F0 push edx
    c.edx = R32(c.eax);  // 005406F1 mov edx, [eax]
    c.esp = c.esp - 0xCu;  // 005406F3 sub esp, 0x0C
    c.ecx = c.esp;  // 005406F6 mov ecx, esp
    W32(c.ecx, c.edx);  // 005406F8 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 005406FA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005406FD mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00540700 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 00540703 mov [ecx+0x08], eax
    c.ecx = c.esp + 0x30u;  // 00540706 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0054070A push ecx
    CallAt(c, 0x001A8FC0, 0x00540710);  // 0054070B call 0x001A8FC0
    c.edx = R32(c.eax);  // 00540710 mov edx, [eax]
    c.esp = c.esp + 0x18u;  // 00540712 add esp, 0x18
    W32(c.esp + 0x20u, c.edx);  // 00540715 mov [esp+0x20], edx
    c.esp = c.esp;  // 00540719 lea esp, [esp]
loc_00540720:
    c.eax = R32(0x921E04u);  // 00540720 mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x96Du)));  // 00540725 mov cl, byte ptr [eax+0x96D]
    if ((c.ecx & 0xFF) != 0) goto loc_00540C92;  // 0054072D jnz 0x00540C92
    Push(c, 0x1u);  // 00540733 push 0x01
    Push(c, c.esi);  // 00540735 push esi
    CallAt(c, R32(0x922E0Cu), 0x0054073C);  // 00540736 call [0x00922E0C]
    Push(c, 0x1u);  // 0054073C push 0x01
    Push(c, c.esi);  // 0054073E push esi
    CallAt(c, R32(0x922D14u), 0x00540745);  // 0054073F call [0x00922D14]
    c.eax = R32(c.esp + 0x30u);  // 00540745 mov eax, [esp+0x30]
    Push(c, c.eax);  // 00540749 push eax
    c.ecx = c.esp + 0xE0u;  // 0054074A lea ecx, [esp+0xE0]
    Push(c, c.ecx);  // 00540751 push ecx
    CallAt(c, R32(0x922AB8u), 0x00540758);  // 00540752 call [0x00922AB8]
    c.edx = R32(c.eax);  // 00540758 mov edx, [eax]
    W32(c.esp + 0xB0u, c.edx);  // 0054075A mov [esp+0xB0], edx
    c.ecx = R32(c.eax + 0x4u);  // 00540761 mov ecx, [eax+0x04]
    W32(c.esp + 0xB4u, c.ecx);  // 00540764 mov [esp+0xB4], ecx
    c.edx = R32(c.eax + 0x8u);  // 0054076B mov edx, [eax+0x08]
    c.eax = R32(0x921E04u);  // 0054076E mov eax, [0x00921E04]
    W32(c.esp + 0xB8u, c.edx);  // 00540773 mov [esp+0xB8], edx
    c.ecx = R32(c.eax + 0x7F8u);  // 0054077A mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 00540780 push ecx
    c.edx = c.esp + 0x100u;  // 00540781 lea edx, [esp+0x100]
    Push(c, c.edx);  // 00540788 push edx
    CallAt(c, R32(0x922B20u), 0x0054078F);  // 00540789 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0054078F mov ecx, [eax]
    W32(c.esp + 0x94u, c.ecx);  // 00540791 mov [esp+0x94], ecx
    c.edx = R32(c.eax + 0x4u);  // 00540798 mov edx, [eax+0x04]
    W32(c.esp + 0x98u, c.edx);  // 0054079B mov [esp+0x98], edx
    c.eax = R32(c.eax + 0x8u);  // 005407A2 mov eax, [eax+0x08]
    c.ecx = c.esp + 0xB8u;  // 005407A5 lea ecx, [esp+0xB8]
    Push(c, c.ecx);  // 005407AC push ecx
    c.edx = c.esp + 0x98u;  // 005407AD lea edx, [esp+0x98]
    Push(c, c.edx);  // 005407B4 push edx
    W32(c.esp + 0xA4u, c.eax);  // 005407B5 mov [esp+0xA4], eax
    CallAt(c, R32(0x92226Cu), 0x005407C2);  // 005407BC call [0x0092226C]
    c.eax = R32(c.esp + 0x48u);  // 005407C2 mov eax, [esp+0x48]
    Push(c, c.eax);  // 005407C6 push eax
    c.ecx = c.esp + 0x140u;  // 005407C7 lea ecx, [esp+0x140]
    FstpF(c, c.esp + 0x84u);  // 005407CE fstp [esp+0x84]
    Push(c, c.ecx);  // 005407D5 push ecx
    CallAt(c, R32(0x922AB8u), 0x005407DC);  // 005407D6 call [0x00922AB8]
    c.edx = R32(c.eax);  // 005407DC mov edx, [eax]
    W32(c.esp + 0xE0u, c.edx);  // 005407DE mov [esp+0xE0], edx
    c.ecx = R32(c.eax + 0x4u);  // 005407E5 mov ecx, [eax+0x04]
    W32(c.esp + 0xE4u, c.ecx);  // 005407E8 mov [esp+0xE4], ecx
    c.edx = R32(c.eax + 0x8u);  // 005407EF mov edx, [eax+0x08]
    c.eax = c.esp + 0x12Cu;  // 005407F2 lea eax, [esp+0x12C]
    Push(c, c.esi);  // 005407F9 push esi
    Push(c, c.eax);  // 005407FA push eax
    W32(c.esp + 0xF0u, c.edx);  // 005407FB mov [esp+0xF0], edx
    CallAt(c, R32(0x922B20u), 0x00540808);  // 00540802 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00540808 mov ecx, [eax]
    W32(c.esp + 0x94u, c.ecx);  // 0054080A mov [esp+0x94], ecx
    c.edx = R32(c.eax + 0x4u);  // 00540811 mov edx, [eax+0x04]
    W32(c.esp + 0x98u, c.edx);  // 00540814 mov [esp+0x98], edx
    c.eax = R32(c.eax + 0x8u);  // 0054081B mov eax, [eax+0x08]
    c.ecx = c.esp + 0xE8u;  // 0054081E lea ecx, [esp+0xE8]
    Push(c, c.ecx);  // 00540825 push ecx
    c.edx = c.esp + 0x98u;  // 00540826 lea edx, [esp+0x98]
    Push(c, c.edx);  // 0054082D push edx
    W32(c.esp + 0xA4u, c.eax);  // 0054082E mov [esp+0xA4], eax
    CallAt(c, R32(0x92226Cu), 0x0054083B);  // 00540835 call [0x0092226C]
    c.esp = c.esp + 0x40u;  // 0054083B add esp, 0x40
    c.eax = c.esp + 0x54u;  // 0054083E lea eax, [esp+0x54]
    FstpF(c, c.esp + 0x14u);  // 00540842 fstp [esp+0x14]
    Push(c, c.eax);  // 00540846 push eax
    c.ecx = c.esp + 0x158u;  // 00540847 lea ecx, [esp+0x158]
    CallAt(c, 0x0011B2D0, 0x00540853);  // 0054084E call 0x0011B2D0
    Push(c, 0x83208Cu);  // 00540853 push 0x83208C
    Push(c, c.eax);  // 00540858 push eax
    W8(c.esp + 0x154u, uint8_t(0x4u));  // 00540859 mov byte ptr [esp+0x154], 0x04
    CallAt(c, 0x0011D7C0, 0x00540866);  // 00540861 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00540866 add esp, 0x08
    c.ecx = c.esp + 0x54u;  // 00540869 lea ecx, [esp+0x54]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0054086D mov bl, al
    W8(c.esp + 0x14Cu, uint8_t(0x1u));  // 0054086F mov byte ptr [esp+0x14C], 0x01
    CallAt(c, 0x0011D640, 0x0054087C);  // 00540877 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_005408DD;  // 0054087E jz 0x005408DD
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x24u)));  // 00540880 mov al, byte ptr [esp+0x24]
    if ((c.eax & 0xFF) != 0) goto loc_00540905;  // 00540886 jnz 0x00540905
    c.ecx = c.esp + 0x12Cu;  // 00540888 lea ecx, [esp+0x12C]
    Push(c, c.esi);  // 0054088F push esi
    Push(c, c.ecx);  // 00540890 push ecx
    CallAt(c, R32(0x922B20u), 0x00540897);  // 00540891 call [0x00922B20]
    c.edx = R32(c.eax);  // 00540897 mov edx, [eax]
    W32(c.esp + 0x94u, c.edx);  // 00540899 mov [esp+0x94], edx
    c.ecx = R32(c.eax + 0x4u);  // 005408A0 mov ecx, [eax+0x04]
    W32(c.esp + 0x98u, c.ecx);  // 005408A3 mov [esp+0x98], ecx
    c.edx = R32(c.eax + 0x8u);  // 005408AA mov edx, [eax+0x08]
    c.eax = c.esp + 0x94u;  // 005408AD lea eax, [esp+0x94]
    Push(c, c.eax);  // 005408B4 push eax
    c.ecx = c.esp + 0x74u;  // 005408B5 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 005408B9 push ecx
    W32(c.esp + 0xA4u, c.edx);  // 005408BA mov [esp+0xA4], edx
    CallAt(c, R32(0x92226Cu), 0x005408C7);  // 005408C1 call [0x0092226C]
    x87_push(c, double(F(0x803888u)));  // 005408C7 fld [0x00803888]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 005408CD fxch st1
    c.esp = c.esp + 0x10u;  // 005408CF add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005408D2 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005408D4 fstp st0
    if (!(da > db)) goto loc_005408DD;  // 005408D6 jbe 0x005408DD
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 005408D8 mov byte ptr [esp+0x24], 0x01
loc_005408DD:
    c.xmm[0] = X86Xmm{};  // 005408DD xorps xmm0, xmm0
loc_005408E0:
    c.ecx = R32(c.esp + 0x58u);  // 005408E0 mov ecx, [esp+0x58]
    W32(c.esp + 0x10u, c.ecx);  // 005408E4 mov [esp+0x10], ecx
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 005408E8 movss xmm1, dword ptr [esp+0x10]
    if (!(c.xmm[1].f[0] > F(0x83EB40u))) goto loc_00540A18;  // 005408F5 jbe 0x00540A18
    c.eax = 0x1u;  // 005408FB mov eax, 0x01
    goto loc_00540A1A;  // 00540900 jmp 0x00540A1A
loc_00540905:
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00540905 movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 0054090B subss xmm0, [esp+0x14]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00540911 movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 00540917 mov ecx, [esp+0x18]
    c.xmm[0] = X86Xmm{};  // 0054091B xorps xmm0, xmm0
    W32(c.esp + 0x10u, c.ecx);  // 0054091E mov [esp+0x10], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 00540927 jbe 0x00540930
        c.eax = 0x1u;  // 00540929 mov eax, 0x01
        goto loc_00540932;  // 0054092E jmp 0x00540932
    }
    c.eax = 0u;  // 00540930 xor eax, eax
loc_00540932:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00540932 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00540939 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0054093D jnp 0x0054095B
        W32(c.esp + 0x10u, c.ecx);  // 0054093F mov [esp+0x10], ecx
        LoadSS(c, 1, R32(c.esp + 0x10u));  // 00540943 movss xmm1, dword ptr [esp+0x10]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB34u));  // 00540949 mulss xmm1, [0x0083EB34]
        W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00540951 movss [esp+0x18], xmm1
        c.ecx = R32(c.esp + 0x18u);  // 00540957 mov ecx, [esp+0x18]
    }
    LoadSS(c, 1, R32(0x83EB98u));  // 0054095B movss xmm1, dword ptr [0x0083EB98]
    W32(c.esp + 0x10u, c.ecx);  // 00540963 mov [esp+0x10], ecx
    if (c.xmm[1].f[0] > F(c.esp + 0x10u)) {  // 0054096C jbe 0x00540975
        c.eax = 0x1u;  // 0054096E mov eax, 0x01
        goto loc_00540977;  // 00540973 jmp 0x00540977
    }
    c.eax = 0u;  // 00540975 xor eax, eax
loc_00540977:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00540977 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0054097E lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_005408E0;  // 00540982 jnp 0x005408E0
    c.edx = R32(c.esp + 0x2Cu);  // 00540988 mov edx, [esp+0x2C]
    W32(c.esp + 0x10u, c.edx);  // 0054098C mov [esp+0x10], edx
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00540990 movss xmm1, dword ptr [esp+0x10]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83ECA0u));  // 00540996 addss xmm1, [0x0083ECA0]
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0054099E movss [esp+0x2C], xmm1
    c.eax = R32(c.esp + 0x2Cu);  // 005409A4 mov eax, [esp+0x2C]
    W32(c.esp + 0x10u, c.eax);  // 005409A8 mov [esp+0x10], eax
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 005409AC movss xmm1, dword ptr [esp+0x10]
    if (c.xmm[1].f[0] > F(0x83EBA8u)) {  // 005409B9 jbe 0x005409C2
        c.eax = 0x1u;  // 005409BB mov eax, 0x01
        goto loc_005409C4;  // 005409C0 jmp 0x005409C4
    }
    c.eax = 0u;  // 005409C2 xor eax, eax
loc_005409C4:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 005409C4 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 005409CB lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_005408E0;  // 005409CF jnp 0x005408E0
    Push(c, c.esi);  // 005409D5 push esi
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005409D6 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005409DC movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005409E2 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922B90u), 0x005409EE);  // 005409E8 call [0x00922B90]
    c.eax = c.eax + 0x3E8u;  // 005409EE add eax, 0x3E8
    W32(c.esp + 0x20u, c.eax);  // 005409F3 mov [esp+0x20], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 005409F7 fild [esp+0x20]
    c.edx = c.esp + 0x34u;  // 005409FB lea edx, [esp+0x34]
    Push(c, c.edx);  // 005409FF push edx
    FstpF(c, c.esp + 0x24u);  // 00540A00 fstp [esp+0x24]
    c.eax = R32(c.esp + 0x24u);  // 00540A04 mov eax, [esp+0x24]
    Push(c, c.eax);  // 00540A08 push eax
    Push(c, c.esi);  // 00540A09 push esi
    CallAt(c, R32(0x922558u), 0x00540A10);  // 00540A0A call [0x00922558]
    c.esp = c.esp + 0x10u;  // 00540A10 add esp, 0x10
    goto loc_00540D80;  // 00540A13 jmp 0x00540D80
loc_00540A18:
    c.eax = 0u;  // 00540A18 xor eax, eax
loc_00540A1A:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00540A1A cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00540A21 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00540A25 jnp 0x00540AF0
        c.edx = R32(0x921E04u);  // 00540A2B mov edx, [0x00921E04]
        c.eax = R32(c.edx + 0x7F8u);  // 00540A31 mov eax, [edx+0x7F8]
        Push(c, c.eax);  // 00540A37 push eax
        c.ecx = c.esp + 0xDCu;  // 00540A38 lea ecx, [esp+0xDC]
        Push(c, c.ecx);  // 00540A3F push ecx
        CallAt(c, R32(0x922B20u), 0x00540A46);  // 00540A40 call [0x00922B20]
        c.esp = c.esp + 0x8u;  // 00540A46 add esp, 0x08
        c.edx = c.esp + 0x48u;  // 00540A49 lea edx, [esp+0x48]
        Push(c, c.edx);  // 00540A4D push edx
        c.ecx = c.esp + 0x40u;  // 00540A4E lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 00540A52 push ecx
        c.ecx = R32(c.eax);  // 00540A53 mov ecx, [eax]
        c.esp = c.esp - 0xCu;  // 00540A55 sub esp, 0x0C
        c.edx = c.esp;  // 00540A58 mov edx, esp
        W32(c.edx, c.ecx);  // 00540A5A mov [edx], ecx
        c.ecx = R32(c.eax + 0x4u);  // 00540A5C mov ecx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 00540A5F mov eax, [eax+0x08]
        W32(c.edx + 0x4u, c.ecx);  // 00540A62 mov [edx+0x04], ecx
        c.ecx = c.esp + 0xDCu;  // 00540A65 lea ecx, [esp+0xDC]
        Push(c, c.ecx);  // 00540A6C push ecx
        W32(c.edx + 0x8u, c.eax);  // 00540A6D mov [edx+0x08], eax
        CallAt(c, 0x001A8FC0, 0x00540A75);  // 00540A70 call 0x001A8FC0
        c.eax = R32(c.eax);  // 00540A75 mov eax, [eax]
        Push(c, c.eax);  // 00540A77 push eax
        c.edx = c.esp + 0x10Cu;  // 00540A78 lea edx, [esp+0x10C]
        Push(c, c.edx);  // 00540A7F push edx
        W32(c.esp + 0x40u, c.eax);  // 00540A80 mov [esp+0x40], eax
        CallAt(c, R32(0x922AB8u), 0x00540A8A);  // 00540A84 call [0x00922AB8]
        c.ecx = R32(c.eax);  // 00540A8A mov ecx, [eax]
        W32(c.esp + 0xA0u, c.ecx);  // 00540A8C mov [esp+0xA0], ecx
        c.edx = R32(c.eax + 0x4u);  // 00540A93 mov edx, [eax+0x04]
        W32(c.esp + 0xA4u, c.edx);  // 00540A96 mov [esp+0xA4], edx
        c.eax = R32(c.eax + 0x8u);  // 00540A9D mov eax, [eax+0x08]
        c.ecx = c.esp + 0x128u;  // 00540AA0 lea ecx, [esp+0x128]
        Push(c, c.esi);  // 00540AA7 push esi
        Push(c, c.ecx);  // 00540AA8 push ecx
        W32(c.esp + 0xB0u, c.eax);  // 00540AA9 mov [esp+0xB0], eax
        CallAt(c, R32(0x922B20u), 0x00540AB6);  // 00540AB0 call [0x00922B20]
        c.edx = R32(c.eax);  // 00540AB6 mov edx, [eax]
        W32(c.esp + 0xCCu, c.edx);  // 00540AB8 mov [esp+0xCC], edx
        c.ecx = R32(c.eax + 0x4u);  // 00540ABF mov ecx, [eax+0x04]
        W32(c.esp + 0xD0u, c.ecx);  // 00540AC2 mov [esp+0xD0], ecx
        c.edx = R32(c.eax + 0x8u);  // 00540AC9 mov edx, [eax+0x08]
        c.eax = c.esp + 0xA8u;  // 00540ACC lea eax, [esp+0xA8]
        Push(c, c.eax);  // 00540AD3 push eax
        c.ecx = c.esp + 0xD0u;  // 00540AD4 lea ecx, [esp+0xD0]
        Push(c, c.ecx);  // 00540ADB push ecx
        W32(c.esp + 0xDCu, c.edx);  // 00540ADC mov [esp+0xDC], edx
        CallAt(c, R32(0x92226Cu), 0x00540AE9);  // 00540AE3 call [0x0092226C]
        FstpF(c, c.esp + 0x44u);  // 00540AE9 fstp [esp+0x44]
        c.esp = c.esp + 0x30u;  // 00540AED add esp, 0x30
    }
    c.edx = c.esp + 0x20u;  // 00540AF0 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00540AF4 push edx
    Push(c, c.esi);  // 00540AF5 push esi
    CallAt(c, R32(0x922688u), 0x00540AFC);  // 00540AF6 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00540AFC add esp, 0x08
    c.eax = c.esp + 0x1Cu;  // 00540AFF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00540B03 push eax
    c.ecx = c.esp + 0x158u;  // 00540B04 lea ecx, [esp+0x158]
    CallAt(c, 0x0011B2D0, 0x00540B10);  // 00540B0B call 0x0011B2D0
    Push(c, 0x83208Cu);  // 00540B10 push 0x83208C
    Push(c, c.eax);  // 00540B15 push eax
    W8(c.esp + 0x154u, uint8_t(0x5u));  // 00540B16 mov byte ptr [esp+0x154], 0x05
    CallAt(c, 0x0011D7C0, 0x00540B23);  // 00540B1E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00540B23 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00540B26 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00540B2A mov bl, al
    W8(c.esp + 0x14Cu, uint8_t(0x1u));  // 00540B2C mov byte ptr [esp+0x14C], 0x01
    CallAt(c, 0x0011D640, 0x00540B39);  // 00540B34 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.edi = R32(c.esp + 0x14u);  // 00540B3B mov edi, [esp+0x14]
    W32(c.esp + 0x10u, c.edi);  // 00540B3F mov [esp+0x10], edi
    if (ua == 0) goto loc_00540BA7;  // 00540B43 jz 0x00540BA7
    LoadSS(c, 0, R32(0x83EE50u));  // 00540B45 movss xmm0, dword ptr [0x0083EE50]
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 00540B52 jbe 0x00540B5B
        c.eax = 0x1u;  // 00540B54 mov eax, 0x01
        goto loc_00540B5D;  // 00540B59 jmp 0x00540B5D
    }
    c.eax = 0u;  // 00540B5B xor eax, eax
loc_00540B5D:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00540B5D cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00540B68 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00540C70;  // 00540B6C jnp 0x00540C70
    Push(c, c.ecx);  // 00540B72 push ecx
    c.ecx = R32(0x921E04u);  // 00540B73 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x7F8u);  // 00540B79 mov edx, [ecx+0x7F8]
    c.eax = c.esp;  // 00540B7F mov eax, esp
    Push(c, c.esi);  // 00540B81 push esi
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00540B82 mov byte ptr [esp+0x30], 0x01
    W32(c.eax, c.edx);  // 00540B87 mov [eax], edx
    CallAt(c, R32(0x922D74u), 0x00540B8F);  // 00540B89 call [0x00922D74]
    Push(c, c.ebp);  // 00540B8F push ebp
    Push(c, c.esi);  // 00540B90 push esi
    CallAt(c, R32(0x922E0Cu), 0x00540B97);  // 00540B91 call [0x00922E0C]
    Push(c, c.ebp);  // 00540B97 push ebp
    Push(c, c.esi);  // 00540B98 push esi
    CallAt(c, R32(0x922D14u), 0x00540B9F);  // 00540B99 call [0x00922D14]
    c.esp = c.esp + 0x18u;  // 00540B9F add esp, 0x18
    goto loc_00540C70;  // 00540BA2 jmp 0x00540C70
loc_00540BA7:
    LoadSS(c, 0, R32(0x83EB6Cu));  // 00540BA7 movss xmm0, dword ptr [0x0083EB6C]
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 00540BB4 jbe 0x00540BBD
        c.eax = 0x1u;  // 00540BB6 mov eax, 0x01
        goto loc_00540BBF;  // 00540BBB jmp 0x00540BBF
    }
    c.eax = 0u;  // 00540BBD xor eax, eax
loc_00540BBF:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00540BBF cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00540BCA lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00540C70;  // 00540BCE jnp 0x00540C70
    c.eax = c.esp + 0x120u;  // 00540BD4 lea eax, [esp+0x120]
    Push(c, c.esi);  // 00540BDB push esi
    Push(c, c.eax);  // 00540BDC push eax
    CallAt(c, R32(0x922B20u), 0x00540BE3);  // 00540BDD call [0x00922B20]
    c.ecx = R32(c.eax);  // 00540BE3 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00540BE5 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00540BE8 mov eax, [eax+0x08]
    W32(c.esp + 0xC4u, c.ecx);  // 00540BEB mov [esp+0xC4], ecx
    c.ecx = R32(0x921E04u);  // 00540BF2 mov ecx, [0x00921E04]
    W32(c.esp + 0xC8u, c.edx);  // 00540BF8 mov [esp+0xC8], edx
    c.edx = R32(c.ecx + 0x7F8u);  // 00540BFF mov edx, [ecx+0x7F8]
    W32(c.esp + 0xCCu, c.eax);  // 00540C05 mov [esp+0xCC], eax
    Push(c, c.edx);  // 00540C0C push edx
    c.eax = c.esp + 0x144u;  // 00540C0D lea eax, [esp+0x144]
    Push(c, c.eax);  // 00540C14 push eax
    CallAt(c, R32(0x922B20u), 0x00540C1B);  // 00540C15 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00540C1B mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00540C1D mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00540C20 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0xD0u));  // 00540C23 movss xmm0, dword ptr [esp+0xD0]
    W32(c.esp + 0x40u, c.ecx);  // 00540C2C mov [esp+0x40], ecx
    W32(c.esp + 0x44u, c.edx);  // 00540C30 mov [esp+0x44], edx
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x44u);  // 00540C34 subss xmm0, [esp+0x44]
    c.ecx = 0u;  // 00540C3A xor ecx, ecx
    c.esp = c.esp + 0x10u;  // 00540C3C add esp, 0x10
    W32(c.esp + 0x38u, c.eax);  // 00540C3F mov [esp+0x38], eax
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00540C43 cvttss2si eax, xmm0
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebp)) ? 1u : 0u);  // 00540C49 setl cl
    if (c.ecx != c.ebp) {  // 00540C4E jz 0x00540C52
        c.eax = 0u - c.eax;  // 00540C50 neg eax
    }
    c.ecx = 0u;  // 00540C52 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x40u)) ? 1u : 0u);  // 00540C57 setl cl
    c.eax = c.ecx;  // 00540C5A mov eax, ecx
    if (c.eax == c.ebp) goto loc_00540C70;  // 00540C5E jz 0x00540C70
    Push(c, c.ebp);  // 00540C60 push ebp
    Push(c, c.esi);  // 00540C61 push esi
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00540C62 mov byte ptr [esp+0x30], 0x01
    CallAt(c, R32(0x922D14u), 0x00540C6D);  // 00540C67 call [0x00922D14]
    c.esp = c.esp + 0x8u;  // 00540C6D add esp, 0x08
loc_00540C70:
    Push(c, 0x3E4CCCCDu);  // 00540C70 push 0x3E4CCCCD
    W32(c.esp + 0x14u, c.edi);  // 00540C75 mov [esp+0x14], edi
    CallAt(c, 0x0011E4F0, 0x00540C7E);  // 00540C79 call 0x0011E4F0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x2Cu)));  // 00540C7E mov al, byte ptr [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 00540C82 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_00540720;  // 00540C87 jz 0x00540720
    c.eax = R32(0x921E04u);  // 00540C8D mov eax, [0x00921E04]
loc_00540C92:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x96Du)));  // 00540C92 mov cl, byte ptr [eax+0x96D]
    if ((c.ecx & 0xFF) == 0) goto loc_00540D80;  // 00540C9A jz 0x00540D80
    c.edi = c.eax + 0x884u;  // 00540CA0 lea edi, [eax+0x884]
    if (R32(c.edi + 0x8u) <= c.ebp) {  // 00540CA9 jnbe 0x00540CB6
        Push(c, 0x4u);  // 00540CAB push 0x04
        Push(c, 0x1u);  // 00540CAD push 0x01
        c.ecx = c.edi;  // 00540CAF mov ecx, edi
        CallAt(c, 0x00015A90, 0x00540CB6);  // 00540CB1 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 00540CB6 mov edi, [edi]
    Push(c, c.ecx);  // 00540CB8 push ecx
    c.ecx = R32(c.edi);  // 00540CB9 mov ecx, [edi]
    c.eax = c.esp;  // 00540CBB mov eax, esp
    Push(c, c.esi);  // 00540CBD push esi
    W32(c.eax, c.ecx);  // 00540CBE mov [eax], ecx
    CallAt(c, R32(0x922D74u), 0x00540CC6);  // 00540CC0 call [0x00922D74]
    Push(c, c.ebp);  // 00540CC6 push ebp
    Push(c, c.esi);  // 00540CC7 push esi
    CallAt(c, R32(0x922E0Cu), 0x00540CCE);  // 00540CC8 call [0x00922E0C]
    Push(c, c.ebp);  // 00540CCE push ebp
    Push(c, c.esi);  // 00540CCF push esi
    CallAt(c, R32(0x922D14u), 0x00540CD6);  // 00540CD0 call [0x00922D14]
    c.esp = c.esp + 0x18u;  // 00540CD6 add esp, 0x18
    Push(c, 0x82DDA8u);  // 00540CD9 push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 00540CDE lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00540CE7);  // 00540CE2 call 0x0011EB50
    SetLow8(c.ebx, 0x6u);  // 00540CE7 mov bl, 0x06
    Push(c, 0x80385Cu);  // 00540CE9 push 0x80385C
    c.ecx = c.esp + 0x14u;  // 00540CEE lea ecx, [esp+0x14]
    W8(c.esp + 0x150u, uint8_t((c.ebx & 0xFF)));  // 00540CF2 mov byte ptr [esp+0x150], bl
    CallAt(c, 0x0011EB50, 0x00540CFE);  // 00540CF9 call 0x0011EB50
    Push(c, c.ebp);  // 00540CFE push ebp
    Push(c, c.ebp);  // 00540CFF push ebp
    c.edx = c.esp + 0x2Cu;  // 00540D00 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00540D04 push edx
    c.eax = c.esp + 0x1Cu;  // 00540D05 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00540D09 push eax
    W8(c.esp + 0x15Cu, uint8_t(0x7u));  // 00540D0A mov byte ptr [esp+0x15C], 0x07
    CallAt(c, R32(0x9221CCu), 0x00540D18);  // 00540D12 call [0x009221CC]
    c.edi = c.eax;  // 00540D18 mov edi, eax
    c.esp = c.esp + 0x10u;  // 00540D1A add esp, 0x10
    zf = c.edi == 0xFFFFFFFFu;  // 00540D1D cmp edi, 0xFFFFFFFF
    Push(c, 0x14u);  // 00540D20 push 0x14
    if (zf) c.edi = c.ebp;  // 00540D22 cmovz edi, ebp
    CallAt(c, R32(0x922928u), 0x00540D2B);  // 00540D25 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00540D2B add esp, 0x04
    if (c.eax != c.ebp) {  // 00540D30 jz 0x00540D4E
        W32(c.eax, 0x8023BCu);  // 00540D32 mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 00540D38 mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.esi);  // 00540D3F mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00540D42 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, 0x4000u);  // 00540D45 mov dword ptr [eax+0x10], 0x4000
        goto loc_00540D50;  // 00540D4C jmp 0x00540D50
    }
    c.eax = 0u;  // 00540D4E xor eax, eax
loc_00540D50:
    Push(c, c.ebp);  // 00540D50 push ebp
    Push(c, c.eax);  // 00540D51 push eax
    Push(c, c.esi);  // 00540D52 push esi
    Push(c, c.ebp);  // 00540D53 push ebp
    Push(c, c.ebp);  // 00540D54 push ebp
    Push(c, c.ebp);  // 00540D55 push ebp
    CallAt(c, R32(0x92216Cu), 0x00540D5C);  // 00540D56 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00540D5C add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00540D5F lea ecx, [esp+0x10]
    W8(c.esp + 0x14Cu, uint8_t((c.ebx & 0xFF)));  // 00540D63 mov byte ptr [esp+0x14C], bl
    CallAt(c, 0x0011D640, 0x00540D6F);  // 00540D6A call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 00540D6F lea ecx, [esp+0x24]
    W8(c.esp + 0x14Cu, uint8_t(0x1u));  // 00540D73 mov byte ptr [esp+0x14C], 0x01
    CallAt(c, 0x0011D640, 0x00540D80);  // 00540D7B call 0x0011D640
loc_00540D80:
    c.eax = R32(c.esp + 0x48u);  // 00540D80 mov eax, [esp+0x48]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x14Cu, uint8_t(0x0u));  // 00540D86 mov byte ptr [esp+0x14C], 0x00
    if (ua != ub) {  // 00540D8E jz 0x00540D99
        Push(c, c.eax);  // 00540D90 push eax
        CallAt(c, 0x002F5E10, 0x00540D96);  // 00540D91 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00540D96 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x3Cu);  // 00540D99 mov eax, [esp+0x3C]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x14Cu, 0xFFFFFFFFu);  // 00540D9F mov dword ptr [esp+0x14C], 0xFFFFFFFF
    if (ua != ub) {  // 00540DAA jz 0x00540DB5
        Push(c, c.eax);  // 00540DAC push eax
        CallAt(c, 0x002F5E10, 0x00540DB2);  // 00540DAD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00540DB2 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x144u);  // 00540DB5 mov ecx, [esp+0x144]
    c.edi = Pop(c);  // 00540DBC pop edi
    c.esi = Pop(c);  // 00540DBD pop esi
    c.ebp = Pop(c);  // 00540DBE pop ebp
    W32(c.fs_base, c.ecx);  // 00540DBF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00540DC6 pop ebx
    c.esp = c.esp + 0x140u;  // 00540DC7 add esp, 0x140
    return Ret(c);  // 00540DCD ret
}

// BroLvl_kassrine_GetEntArray_ForceSpawn_pvt_bloomfield_for_ev06 (00542BC0): calls the script interface's GScr_GetEntArray ("pvt_bloomfield_for_ev06"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's GScr_GetEntArray ("pvt_denley_for_ev06"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's Ent_Set29C (2 times), the script interface's ScrActor_SetInt_7b4, the script interface's ScrActor_SetInt_7b0, the script interface's ScrActor_SetInt_7b4, the script interface's ScrActor_SetInt_7b0, the script interface's GScr_GetEntArray ("sgt_hawkins_for_ev06"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's Ent_Set29C, the script interface's GScr_GetEntArray ("pvt_kelly_for_ev06"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's Ent_Set29C, the script interface's GScr_GetEntArray ("ev05_buddy0"), DynArray_Resize (2 times), the script interface's GScr_ForceSpawn, DynArray_Resize (2 times), ScrWait_NotifyName ("finished spawning"), DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrActor_SetInt_1308 (4 times), the script interface's ScrEnt_SetAnimname ("hawkins"), the script interface's ScrEnt_SetAnimname ("kelly"), the script interface's ScrEnt_SetAnimname ("denley"), the script interface's ScrEnt_SetAnimname ("bloomfield"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0xFFFFFFFE, 0x5BD86D7C); threads of BroScr_MagicBulletShield; in an SEH frame, its script strings released
void BroLvl_kassrine_GetEntArray_ForceSpawn_pvt_bloomfield_for_ev06(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00542BC0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00542BC6 push 0xFFFFFFFF
    Push(c, 0x34A7F0u);  // 00542BC8 push 0x34A7F0
    Push(c, c.eax);  // 00542BCD push eax
    c.eax = R32(0x921E04u);  // 00542BCE mov eax, [0x00921E04]
    W32(c.fs_base, c.esp);  // 00542BD3 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x860u);  // 00542BDA mov ecx, [eax+0x860]
    c.esp = c.esp - 0xCu;  // 00542BE0 sub esp, 0x0C
    Push(c, c.ebx);  // 00542BE3 push ebx
    Push(c, c.ebp);  // 00542BE4 push ebp
    Push(c, c.esi);  // 00542BE5 push esi
    Push(c, c.edi);  // 00542BE6 push edi
    Push(c, c.ecx);  // 00542BE7 push ecx
    CallAt(c, R32(0x922214u), 0x00542BEE);  // 00542BE8 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00542BEE add esp, 0x04
    if (c.eax == 0) {  // 00542BF3 jnz 0x00542C8C
        Push(c, 0x802A30u);  // 00542BF9 push 0x802A30
        c.ecx = c.esp + 0x14u;  // 00542BFE lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x00542C07);  // 00542C02 call 0x0011EB50
        Push(c, 0x0u);  // 00542C07 push 0x00
        Push(c, 0x0u);  // 00542C09 push 0x00
        Push(c, 0x0u);  // 00542C0B push 0x00
        c.edx = c.esp + 0x1Cu;  // 00542C0D lea edx, [esp+0x1C]
        Push(c, 0xD786B4Cu);  // 00542C11 push 0xD786B4C
        Push(c, c.edx);  // 00542C16 push edx
        W32(c.esp + 0x38u, 0x0u);  // 00542C17 mov dword ptr [esp+0x38], 0x00
        CallAt(c, R32(0x9221C4u), 0x00542C25);  // 00542C1F call [0x009221C4]
        c.ecx = R32(0x921E04u);  // 00542C25 mov ecx, [0x00921E04]
        W32(c.ecx + 0x860u, c.eax);  // 00542C2B mov [ecx+0x860], eax
        c.edi = c.edi | 0xFFFFFFFFu;  // 00542C31 or edi, 0xFFFFFFFF
        c.esp = c.esp + 0x14u;  // 00542C34 add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 00542C37 lea ecx, [esp+0x10]
        W32(c.esp + 0x24u, c.edi);  // 00542C3B mov [esp+0x24], edi
        CallAt(c, 0x0011D640, 0x00542C44);  // 00542C3F call 0x0011D640
        c.edx = R32(0x921E04u);  // 00542C44 mov edx, [0x00921E04]
        c.eax = R32(c.edx + 0x860u);  // 00542C4A mov eax, [edx+0x860]
        Push(c, 0x0u);  // 00542C50 push 0x00
        Push(c, c.eax);  // 00542C52 push eax
        CallAt(c, R32(0x922520u), 0x00542C59);  // 00542C53 call [0x00922520]
        c.ecx = R32(0x921E04u);  // 00542C59 mov ecx, [0x00921E04]
        c.esp = c.esp + 0x8u;  // 00542C5F add esp, 0x08
        W32(c.ecx + 0x860u, c.eax);  // 00542C62 mov [ecx+0x860], eax
        c.edx = R32(0x921E04u);  // 00542C68 mov edx, [0x00921E04]
        Push(c, 0x7F6000u);  // 00542C6E push 0x7F6000
        Push(c, c.ecx);  // 00542C73 push ecx
        c.ecx = R32(c.edx + 0x860u);  // 00542C74 mov ecx, [edx+0x860]
        c.eax = c.esp;  // 00542C7A mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 00542C7C mov [esp+0x18], esp
        W32(c.eax, c.ecx);  // 00542C80 mov [eax], ecx
        CallAt(c, 0x0011E750, 0x00542C87);  // 00542C82 call 0x0011E750
        c.esp = c.esp + 0x8u;  // 00542C87 add esp, 0x08
        goto loc_00542C8F;  // 00542C8A jmp 0x00542C8F
    }
    c.edi = c.edi | 0xFFFFFFFFu;  // 00542C8C or edi, 0xFFFFFFFF
loc_00542C8F:
    c.edx = R32(0x921E04u);  // 00542C8F mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 00542C95 mov eax, [edx+0x934]
    Push(c, c.eax);  // 00542C9B push eax
    CallAt(c, R32(0x922214u), 0x00542CA2);  // 00542C9C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00542CA2 add esp, 0x04
    if (c.eax == 0) {  // 00542CA7 jnz 0x00542D3A
        Push(c, 0x802A1Cu);  // 00542CAD push 0x802A1C
        c.ecx = c.esp + 0x14u;  // 00542CB2 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x00542CBB);  // 00542CB6 call 0x0011EB50
        Push(c, 0x0u);  // 00542CBB push 0x00
        Push(c, 0x0u);  // 00542CBD push 0x00
        Push(c, 0x0u);  // 00542CBF push 0x00
        c.ecx = c.esp + 0x1Cu;  // 00542CC1 lea ecx, [esp+0x1C]
        Push(c, 0xD786B4Cu);  // 00542CC5 push 0xD786B4C
        Push(c, c.ecx);  // 00542CCA push ecx
        W32(c.esp + 0x38u, 0x1u);  // 00542CCB mov dword ptr [esp+0x38], 0x01
        CallAt(c, R32(0x9221C4u), 0x00542CD9);  // 00542CD3 call [0x009221C4]
        c.edx = R32(0x921E04u);  // 00542CD9 mov edx, [0x00921E04]
        c.esp = c.esp + 0x14u;  // 00542CDF add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 00542CE2 lea ecx, [esp+0x10]
        W32(c.edx + 0x934u, c.eax);  // 00542CE6 mov [edx+0x934], eax
        W32(c.esp + 0x24u, c.edi);  // 00542CEC mov [esp+0x24], edi
        CallAt(c, 0x0011D640, 0x00542CF5);  // 00542CF0 call 0x0011D640
        c.eax = R32(0x921E04u);  // 00542CF5 mov eax, [0x00921E04]
        c.eax = R32(c.eax + 0x934u);  // 00542CFA mov eax, [eax+0x934]
        Push(c, 0x0u);  // 00542D00 push 0x00
        Push(c, c.eax);  // 00542D02 push eax
        CallAt(c, R32(0x922520u), 0x00542D09);  // 00542D03 call [0x00922520]
        c.ecx = R32(0x921E04u);  // 00542D09 mov ecx, [0x00921E04]
        c.esp = c.esp + 0x8u;  // 00542D0F add esp, 0x08
        W32(c.ecx + 0x934u, c.eax);  // 00542D12 mov [ecx+0x934], eax
        c.edx = R32(0x921E04u);  // 00542D18 mov edx, [0x00921E04]
        Push(c, 0x7F6000u);  // 00542D1E push 0x7F6000
        Push(c, c.ecx);  // 00542D23 push ecx
        c.ecx = R32(c.edx + 0x934u);  // 00542D24 mov ecx, [edx+0x934]
        c.eax = c.esp;  // 00542D2A mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 00542D2C mov [esp+0x18], esp
        W32(c.eax, c.ecx);  // 00542D30 mov [eax], ecx
        CallAt(c, 0x0011E750, 0x00542D37);  // 00542D32 call 0x0011E750
        c.esp = c.esp + 0x8u;  // 00542D37 add esp, 0x08
    }
    c.edx = R32(0x921E04u);  // 00542D3A mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 00542D40 mov eax, [edx+0x860]
    Push(c, 0x0u);  // 00542D46 push 0x00
    Push(c, c.eax);  // 00542D48 push eax
    CallAt(c, R32(0x92255Cu), 0x00542D4F);  // 00542D49 call [0x0092255C]
    c.eax = R32(0x921E04u);  // 00542D4F mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x934u);  // 00542D54 mov eax, [eax+0x934]
    Push(c, 0x0u);  // 00542D5A push 0x00
    Push(c, c.eax);  // 00542D5C push eax
    CallAt(c, R32(0x92255Cu), 0x00542D63);  // 00542D5D call [0x0092255C]
    c.ecx = R32(0x921E04u);  // 00542D63 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x860u);  // 00542D69 mov edx, [ecx+0x860]
    Push(c, 0x0u);  // 00542D6F push 0x00
    Push(c, c.edx);  // 00542D71 push edx
    CallAt(c, R32(0x922CACu), 0x00542D78);  // 00542D72 call [0x00922CAC]
    c.eax = R32(0x921E04u);  // 00542D78 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x860u);  // 00542D7D mov ecx, [eax+0x860]
    Push(c, c.edi);  // 00542D83 push edi
    Push(c, c.ecx);  // 00542D84 push ecx
    CallAt(c, R32(0x922CA4u), 0x00542D8B);  // 00542D85 call [0x00922CA4]
    c.edx = R32(0x921E04u);  // 00542D8B mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 00542D91 mov eax, [edx+0x934]
    Push(c, 0x0u);  // 00542D97 push 0x00
    Push(c, c.eax);  // 00542D99 push eax
    CallAt(c, R32(0x922CACu), 0x00542DA0);  // 00542D9A call [0x00922CAC]
    c.ecx = R32(0x921E04u);  // 00542DA0 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x934u);  // 00542DA6 mov edx, [ecx+0x934]
    Push(c, 0xFFFFFFFEu);  // 00542DAC push 0xFFFFFFFE
    Push(c, c.edx);  // 00542DAE push edx
    CallAt(c, R32(0x922CA4u), 0x00542DB5);  // 00542DAF call [0x00922CA4]
    c.esp = c.esp + 0x30u;  // 00542DB5 add esp, 0x30
    Push(c, 0x802A04u);  // 00542DB8 push 0x802A04
    c.ecx = c.esp + 0x14u;  // 00542DBD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00542DC6);  // 00542DC1 call 0x0011EB50
    Push(c, 0x0u);  // 00542DC6 push 0x00
    Push(c, 0x0u);  // 00542DC8 push 0x00
    Push(c, 0x0u);  // 00542DCA push 0x00
    c.eax = c.esp + 0x1Cu;  // 00542DCC lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00542DD0 push 0xD786B4C
    Push(c, c.eax);  // 00542DD5 push eax
    W32(c.esp + 0x38u, 0x2u);  // 00542DD6 mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221C4u), 0x00542DE4);  // 00542DDE call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 00542DE4 mov ecx, [0x00921E04]
    W32(c.ecx + 0x890u, c.eax);  // 00542DEA mov [ecx+0x890], eax
    c.esp = c.esp + 0x14u;  // 00542DF0 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00542DF3 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edi);  // 00542DF7 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x00542E00);  // 00542DFB call 0x0011D640
    c.edx = R32(0x921E04u);  // 00542E00 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 00542E06 mov eax, [edx+0x890]
    Push(c, 0x0u);  // 00542E0C push 0x00
    Push(c, c.eax);  // 00542E0E push eax
    CallAt(c, R32(0x922520u), 0x00542E15);  // 00542E0F call [0x00922520]
    c.ecx = R32(0x921E04u);  // 00542E15 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00542E1B add esp, 0x08
    W32(c.ecx + 0x890u, c.eax);  // 00542E1E mov [ecx+0x890], eax
    c.edx = R32(0x921E04u);  // 00542E24 mov edx, [0x00921E04]
    Push(c, 0x7F6000u);  // 00542E2A push 0x7F6000
    Push(c, c.ecx);  // 00542E2F push ecx
    c.ecx = R32(c.edx + 0x890u);  // 00542E30 mov ecx, [edx+0x890]
    c.eax = c.esp;  // 00542E36 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00542E38 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00542E3C mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00542E43);  // 00542E3E call 0x0011E750
    c.edx = R32(0x921E04u);  // 00542E43 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x890u);  // 00542E49 mov eax, [edx+0x890]
    Push(c, 0x0u);  // 00542E4F push 0x00
    Push(c, c.eax);  // 00542E51 push eax
    CallAt(c, R32(0x92255Cu), 0x00542E58);  // 00542E52 call [0x0092255C]
    c.esp = c.esp + 0x10u;  // 00542E58 add esp, 0x10
    Push(c, 0x8029F0u);  // 00542E5B push 0x8029F0
    c.ecx = c.esp + 0x14u;  // 00542E60 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00542E69);  // 00542E64 call 0x0011EB50
    Push(c, 0x0u);  // 00542E69 push 0x00
    Push(c, 0x0u);  // 00542E6B push 0x00
    Push(c, 0x0u);  // 00542E6D push 0x00
    W32(c.esp + 0x30u, 0x3u);  // 00542E6F mov dword ptr [esp+0x30], 0x03
    Push(c, 0xD786B4Cu);  // 00542E77 push 0xD786B4C
    c.eax = c.esp + 0x20u;  // 00542E7C lea eax, [esp+0x20]
    Push(c, c.eax);  // 00542E80 push eax
    CallAt(c, R32(0x9221C4u), 0x00542E87);  // 00542E81 call [0x009221C4]
    c.ecx = R32(0x921E04u);  // 00542E87 mov ecx, [0x00921E04]
    W32(c.ecx + 0x848u, c.eax);  // 00542E8D mov [ecx+0x848], eax
    c.esp = c.esp + 0x14u;  // 00542E93 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00542E96 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edi);  // 00542E9A mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x00542EA3);  // 00542E9E call 0x0011D640
    c.edx = R32(0x921E04u);  // 00542EA3 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x848u);  // 00542EA9 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 00542EAF push 0x00
    Push(c, c.eax);  // 00542EB1 push eax
    CallAt(c, R32(0x922520u), 0x00542EB8);  // 00542EB2 call [0x00922520]
    c.ecx = R32(0x921E04u);  // 00542EB8 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00542EBE add esp, 0x08
    W32(c.ecx + 0x848u, c.eax);  // 00542EC1 mov [ecx+0x848], eax
    c.edx = R32(0x921E04u);  // 00542EC7 mov edx, [0x00921E04]
    Push(c, 0x7F6000u);  // 00542ECD push 0x7F6000
    Push(c, c.ecx);  // 00542ED2 push ecx
    c.ecx = R32(c.edx + 0x848u);  // 00542ED3 mov ecx, [edx+0x848]
    c.eax = c.esp;  // 00542ED9 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00542EDB mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00542EDF mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00542EE6);  // 00542EE1 call 0x0011E750
    c.edx = R32(0x921E04u);  // 00542EE6 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x848u);  // 00542EEC mov eax, [edx+0x848]
    Push(c, 0x0u);  // 00542EF2 push 0x00
    Push(c, c.eax);  // 00542EF4 push eax
    CallAt(c, R32(0x92255Cu), 0x00542EFB);  // 00542EF5 call [0x0092255C]
    c.eax = R32(0x921E04u);  // 00542EFB mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x87Cu);  // 00542F00 mov ecx, [eax+0x87C]
    c.esp = c.esp + 0x10u;  // 00542F06 add esp, 0x10
    if (c.ecx != 0x5u) {  // 00542F0C jz 0x00542F1B
        if (R32(c.eax + 0x89Cu) != 0x6u) goto loc_0054316C;  // 00542F15 jnz 0x0054316C
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 00542F1B movss xmm0, dword ptr [0x0083EB20]
    c.esi = 0u;  // 00542F23 xor esi, esi
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00542F25 movss [esp+0x14], xmm0
    goto loc_00542F30;  // 00542F2B jmp 0x00542F30
loc_00542F30:
    Push(c, c.esi);  // 00542F30 push esi
    c.eax = c.esp + 0x14u;  // 00542F31 lea eax, [esp+0x14]
    Push(c, 0x803A04u);  // 00542F35 push 0x803A04
    Push(c, c.eax);  // 00542F3A push eax
    CallAt(c, 0x0011A7D0, 0x00542F40);  // 00542F3B call 0x0011A7D0
    Push(c, 0x0u);  // 00542F40 push 0x00
    Push(c, 0x0u);  // 00542F42 push 0x00
    Push(c, 0x0u);  // 00542F44 push 0x00
    Push(c, 0xD786B4Cu);  // 00542F46 push 0xD786B4C
    Push(c, c.eax);  // 00542F4B push eax
    W32(c.esp + 0x44u, 0x4u);  // 00542F4C mov dword ptr [esp+0x44], 0x04
    CallAt(c, R32(0x9221C4u), 0x00542F5A);  // 00542F54 call [0x009221C4]
    c.ebx = R32(0x921E04u);  // 00542F5A mov ebx, [0x00921E04]
    c.ebx = c.ebx + 0x884u;  // 00542F60 add ebx, 0x884
    c.ebp = c.eax;  // 00542F66 mov ebp, eax
    c.eax = R32(c.ebx + 0x8u);  // 00542F68 mov eax, [ebx+0x08]
    c.esp = c.esp + 0x20u;  // 00542F6B add esp, 0x20
    if (c.esi >= c.eax) {  // 00542F70 jb 0x00542F81
        c.ecx = c.esi + 0x4u;  // 00542F72 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00542F75 push ecx
        c.edx = c.esi + 0x1u;  // 00542F76 lea edx, [esi+0x01]
        Push(c, c.edx);  // 00542F79 push edx
        c.ecx = c.ebx;  // 00542F7A mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00542F81);  // 00542F7C call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00542F81 mov eax, [ebx]
    c.edi = c.esi * 4;  // 00542F83 lea edi, [esi*4]
    c.eax = c.eax + c.edi;  // 00542F8A add eax, edi
    c.ecx = c.esp + 0x10u;  // 00542F8C lea ecx, [esp+0x10]
    W32(c.eax, c.ebp);  // 00542F90 mov [eax], ebp
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00542F92 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00542F9F);  // 00542F9A call 0x0011D640
    c.ebx = R32(0x921E04u);  // 00542F9F mov ebx, [0x00921E04]
    c.eax = R32(c.ebx + 0x88Cu);  // 00542FA5 mov eax, [ebx+0x88C]
    c.ebx = c.ebx + 0x884u;  // 00542FAB add ebx, 0x884
    if (c.esi >= c.eax) {  // 00542FB3 jb 0x00542FC4
        c.eax = c.esi + 0x4u;  // 00542FB5 lea eax, [esi+0x04]
        Push(c, c.eax);  // 00542FB8 push eax
        c.ecx = c.esi + 0x1u;  // 00542FB9 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00542FBC push ecx
        c.ecx = c.ebx;  // 00542FBD mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00542FC4);  // 00542FBF call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00542FC4 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 00542FC6 add eax, edi
    c.eax = R32(c.eax);  // 00542FC8 mov eax, [eax]
    Push(c, 0x0u);  // 00542FCA push 0x00
    Push(c, c.eax);  // 00542FCC push eax
    CallAt(c, R32(0x922520u), 0x00542FD3);  // 00542FCD call [0x00922520]
    c.ebx = R32(0x921E04u);  // 00542FD3 mov ebx, [0x00921E04]
    c.ebx = c.ebx + 0x884u;  // 00542FD9 add ebx, 0x884
    c.ebp = c.eax;  // 00542FDF mov ebp, eax
    c.eax = R32(c.ebx + 0x8u);  // 00542FE1 mov eax, [ebx+0x08]
    c.esp = c.esp + 0x8u;  // 00542FE4 add esp, 0x08
    if (c.esi >= c.eax) {  // 00542FE9 jb 0x00542FFA
        c.edx = c.esi + 0x4u;  // 00542FEB lea edx, [esi+0x04]
        Push(c, c.edx);  // 00542FEE push edx
        c.eax = c.esi + 0x1u;  // 00542FEF lea eax, [esi+0x01]
        Push(c, c.eax);  // 00542FF2 push eax
        c.ecx = c.ebx;  // 00542FF3 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00542FFA);  // 00542FF5 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00542FFA mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 00542FFC add eax, edi
    W32(c.eax, c.ebp);  // 00542FFE mov [eax], ebp
    c.ebx = R32(0x921E04u);  // 00543000 mov ebx, [0x00921E04]
    c.eax = R32(c.ebx + 0x88Cu);  // 00543006 mov eax, [ebx+0x88C]
    c.ebx = c.ebx + 0x884u;  // 0054300C add ebx, 0x884
    if (c.esi >= c.eax) {  // 00543014 jb 0x00543025
        c.ecx = c.esi + 0x4u;  // 00543016 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00543019 push ecx
        c.edx = c.esi + 0x1u;  // 0054301A lea edx, [esi+0x01]
        Push(c, c.edx);  // 0054301D push edx
        c.ecx = c.ebx;  // 0054301E mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00543025);  // 00543020 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00543025 mov eax, [ebx]
    Push(c, 0x7F6000u);  // 00543027 push 0x7F6000
    Push(c, c.ecx);  // 0054302C push ecx
    c.eax = c.eax + c.edi;  // 0054302D add eax, edi
    c.eax = R32(c.eax);  // 0054302F mov eax, [eax]
    c.ecx = c.esp;  // 00543031 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00543033 mov [esp+0x20], esp
    W32(c.ecx, c.eax);  // 00543037 mov [ecx], eax
    CallAt(c, 0x0011E750, 0x0054303E);  // 00543039 call 0x0011E750
    c.ebx = R32(0x921E04u);  // 0054303E mov ebx, [0x00921E04]
    c.eax = R32(c.ebx + 0x88Cu);  // 00543044 mov eax, [ebx+0x88C]
    c.ebx = c.ebx + 0x884u;  // 0054304A add ebx, 0x884
    c.esp = c.esp + 0x8u;  // 00543050 add esp, 0x08
    if (c.esi >= c.eax) {  // 00543055 jb 0x00543066
        c.ecx = c.esi + 0x4u;  // 00543057 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0054305A push ecx
        c.edx = c.esi + 0x1u;  // 0054305B lea edx, [esi+0x01]
        Push(c, c.edx);  // 0054305E push edx
        c.ecx = c.ebx;  // 0054305F mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00543066);  // 00543061 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00543066 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 00543068 add eax, edi
    c.eax = R32(c.eax);  // 0054306A mov eax, [eax]
    Push(c, c.eax);  // 0054306C push eax
    CallAt(c, R32(0x922B90u), 0x00543073);  // 0054306D call [0x00922B90]
    c.ebx = R32(0x921E04u);  // 00543073 mov ebx, [0x00921E04]
    c.ebx = c.ebx + 0x884u;  // 00543079 add ebx, 0x884
    c.ebp = c.eax;  // 0054307F mov ebp, eax
    c.eax = R32(c.ebx + 0x8u);  // 00543081 mov eax, [ebx+0x08]
    c.esp = c.esp + 0x4u;  // 00543084 add esp, 0x04
    if (c.esi >= c.eax) {  // 00543089 jb 0x0054309A
        c.ecx = c.esi + 0x4u;  // 0054308B lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0054308E push ecx
        c.edx = c.esi + 0x1u;  // 0054308F lea edx, [esi+0x01]
        Push(c, c.edx);  // 00543092 push edx
        c.ecx = c.ebx;  // 00543093 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0054309A);  // 00543095 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0054309A mov eax, [ebx]
    c.ebx = R32(c.eax + c.edi * 1);  // 0054309C mov ebx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0054309F add eax, edi
    Push(c, 0x1Cu);  // 005430A1 push 0x1C
    CallAt(c, R32(0x922928u), 0x005430A9);  // 005430A3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005430A9 add esp, 0x04
    if (c.eax != 0) {  // 005430AE jz 0x005430DA
        c.ecx = R32(c.esp + 0x14u);  // 005430B0 mov ecx, [esp+0x14]
        W32(c.eax, 0x7F49F8u);  // 005430B4 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 005430BA mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.ebx);  // 005430C1 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, 0x2710u);  // 005430C4 mov dword ptr [eax+0x0C], 0x2710
        W32(c.eax + 0x10u, c.ecx);  // 005430CB mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.ebp);  // 005430CE mov [eax+0x14], ebp
        W32(c.eax + 0x18u, 0x1u);  // 005430D1 mov dword ptr [eax+0x18], 0x01
        goto loc_005430DC;  // 005430D8 jmp 0x005430DC
    }
    c.eax = 0u;  // 005430DA xor eax, eax
loc_005430DC:
    Push(c, 0x0u);  // 005430DC push 0x00
    Push(c, c.eax);  // 005430DE push eax
    Push(c, c.ebx);  // 005430DF push ebx
    Push(c, 0x0u);  // 005430E0 push 0x00
    Push(c, 0x0u);  // 005430E2 push 0x00
    Push(c, 0x0u);  // 005430E4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005430EC);  // 005430E6 call [0x0092216C]
    c.ebx = R32(0x921E04u);  // 005430EC mov ebx, [0x00921E04]
    c.eax = R32(c.ebx + 0x88Cu);  // 005430F2 mov eax, [ebx+0x88C]
    c.ebx = c.ebx + 0x884u;  // 005430F8 add ebx, 0x884
    c.esp = c.esp + 0x18u;  // 005430FE add esp, 0x18
    if (c.esi >= c.eax) {  // 00543103 jb 0x00543114
        c.edx = c.esi + 0x4u;  // 00543105 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00543108 push edx
        c.eax = c.esi + 0x1u;  // 00543109 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0054310C push eax
        c.ecx = c.ebx;  // 0054310D mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00543114);  // 0054310F call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00543114 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 00543116 add eax, edi
    c.edi = R32(c.eax);  // 00543118 mov edi, [eax]
    Push(c, 0x10u);  // 0054311A push 0x10
    CallAt(c, R32(0x922928u), 0x00543122);  // 0054311C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00543122 add esp, 0x04
    if (c.eax != 0) {  // 00543127 jz 0x0054313E
        W32(c.eax, 0x7F4A1Cu);  // 00543129 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x535AE0u);  // 0054312F mov dword ptr [eax+0x04], 0x535AE0
        W32(c.eax + 0x8u, c.edi);  // 00543136 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00543139 mov [eax+0x0C], esi
        goto loc_00543140;  // 0054313C jmp 0x00543140
    }
    c.eax = 0u;  // 0054313E xor eax, eax
loc_00543140:
    Push(c, 0x0u);  // 00543140 push 0x00
    Push(c, c.eax);  // 00543142 push eax
    Push(c, c.edi);  // 00543143 push edi
    Push(c, 0x0u);  // 00543144 push 0x00
    Push(c, 0x0u);  // 00543146 push 0x00
    Push(c, 0x0u);  // 00543148 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00543150);  // 0054314A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00543150 add esp, 0x18
    c.esi = c.esi + 1u;  // 00543153 inc esi
    c.eax = 0u;  // 00543154 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x2u)) ? 1u : 0u);  // 00543159 setl al
    if (c.eax != 0) goto loc_00542F30;  // 0054315E jnz 0x00542F30
    c.eax = R32(0x921E04u);  // 00543164 mov eax, [0x00921E04]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00543169 or edi, 0xFFFFFFFF
loc_0054316C:
    c.ecx = R32(c.eax + 0x860u);  // 0054316C mov ecx, [eax+0x860]
    Push(c, 0x0u);  // 00543172 push 0x00
    Push(c, c.ecx);  // 00543174 push ecx
    CallAt(c, R32(0x922D24u), 0x0054317B);  // 00543175 call [0x00922D24]
    c.edx = R32(0x921E04u);  // 0054317B mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 00543181 mov eax, [edx+0x934]
    Push(c, 0x0u);  // 00543187 push 0x00
    Push(c, c.eax);  // 00543189 push eax
    CallAt(c, R32(0x922D24u), 0x00543190);  // 0054318A call [0x00922D24]
    c.ecx = R32(0x921E04u);  // 00543190 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x890u);  // 00543196 mov edx, [ecx+0x890]
    Push(c, 0x0u);  // 0054319C push 0x00
    Push(c, c.edx);  // 0054319E push edx
    CallAt(c, R32(0x922D24u), 0x005431A5);  // 0054319F call [0x00922D24]
    c.eax = R32(0x921E04u);  // 005431A5 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x848u);  // 005431AA mov ecx, [eax+0x848]
    Push(c, 0x0u);  // 005431B0 push 0x00
    Push(c, c.ecx);  // 005431B2 push ecx
    CallAt(c, R32(0x922D24u), 0x005431B9);  // 005431B3 call [0x00922D24]
    c.esp = c.esp + 0x20u;  // 005431B9 add esp, 0x20
    Push(c, 0x7F96D8u);  // 005431BC push 0x7F96D8
    c.ecx = c.esp + 0x14u;  // 005431C1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005431CA);  // 005431C5 call 0x0011EB50
    c.esi = R32(0x921E04u);  // 005431CA mov esi, [0x00921E04]
    Push(c, c.ecx);  // 005431D0 push ecx
    c.edx = c.esp + 0x14u;  // 005431D1 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 005431D5 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005431D7 mov [esp+0x1C], esp
    Push(c, c.edx);  // 005431DB push edx
    W32(c.esp + 0x2Cu, 0x5u);  // 005431DC mov dword ptr [esp+0x2C], 0x05
    c.esi = c.esi + 0x890u;  // 005431E4 add esi, 0x890
    CallAt(c, 0x0011D5E0, 0x005431EF);  // 005431EA call 0x0011D5E0
    c.eax = R32(c.esi);  // 005431EF mov eax, [esi]
    Push(c, c.eax);  // 005431F1 push eax
    CallAt(c, R32(0x922C44u), 0x005431F8);  // 005431F2 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005431F8 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005431FB lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edi);  // 005431FF mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x00543208);  // 00543203 call 0x0011D640
    Push(c, 0x7F6024u);  // 00543208 push 0x7F6024
    c.ecx = c.esp + 0x14u;  // 0054320D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00543216);  // 00543211 call 0x0011EB50
    c.esi = R32(0x921E04u);  // 00543216 mov esi, [0x00921E04]
    Push(c, c.ecx);  // 0054321C push ecx
    c.edx = c.esp + 0x14u;  // 0054321D lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00543221 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00543223 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00543227 push edx
    W32(c.esp + 0x2Cu, 0x6u);  // 00543228 mov dword ptr [esp+0x2C], 0x06
    c.esi = c.esi + 0x848u;  // 00543230 add esi, 0x848
    CallAt(c, 0x0011D5E0, 0x0054323B);  // 00543236 call 0x0011D5E0
    c.eax = R32(c.esi);  // 0054323B mov eax, [esi]
    Push(c, c.eax);  // 0054323D push eax
    CallAt(c, R32(0x922C44u), 0x00543244);  // 0054323E call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00543244 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00543247 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edi);  // 0054324B mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x00543254);  // 0054324F call 0x0011D640
    Push(c, 0x7F96C0u);  // 00543254 push 0x7F96C0
    c.ecx = c.esp + 0x14u;  // 00543259 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00543262);  // 0054325D call 0x0011EB50
    c.esi = R32(0x921E04u);  // 00543262 mov esi, [0x00921E04]
    Push(c, c.ecx);  // 00543268 push ecx
    c.edx = c.esp + 0x14u;  // 00543269 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0054326D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0054326F mov [esp+0x1C], esp
    Push(c, c.edx);  // 00543273 push edx
    W32(c.esp + 0x2Cu, 0x7u);  // 00543274 mov dword ptr [esp+0x2C], 0x07
    c.esi = c.esi + 0x934u;  // 0054327C add esi, 0x934
    CallAt(c, 0x0011D5E0, 0x00543287);  // 00543282 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00543287 mov eax, [esi]
    Push(c, c.eax);  // 00543289 push eax
    CallAt(c, R32(0x922C44u), 0x00543290);  // 0054328A call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00543290 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00543293 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edi);  // 00543297 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x005432A0);  // 0054329B call 0x0011D640
    Push(c, 0x7F602Cu);  // 005432A0 push 0x7F602C
    c.ecx = c.esp + 0x18u;  // 005432A5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005432AE);  // 005432A9 call 0x0011EB50
    c.esi = R32(0x921E04u);  // 005432AE mov esi, [0x00921E04]
    Push(c, c.ecx);  // 005432B4 push ecx
    c.edx = c.esp + 0x18u;  // 005432B5 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 005432B9 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005432BB mov [esp+0x1C], esp
    Push(c, c.edx);  // 005432BF push edx
    W32(c.esp + 0x2Cu, 0x8u);  // 005432C0 mov dword ptr [esp+0x2C], 0x08
    c.esi = c.esi + 0x860u;  // 005432C8 add esi, 0x860
    CallAt(c, 0x0011D5E0, 0x005432D3);  // 005432CE call 0x0011D5E0
    c.eax = R32(c.esi);  // 005432D3 mov eax, [esi]
    Push(c, c.eax);  // 005432D5 push eax
    CallAt(c, R32(0x922C44u), 0x005432DC);  // 005432D6 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 005432DC add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005432DF lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.edi);  // 005432E3 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x005432EC);  // 005432E7 call 0x0011D640
    c.eax = R32(0x921E04u);  // 005432EC mov eax, [0x00921E04]
    if (c.eax != 0) {  // 005432F3 jz 0x005432FA
        c.eax = c.eax + 0x4u;  // 005432F5 add eax, 0x04
        goto loc_005432FC;  // 005432F8 jmp 0x005432FC
    }
    c.eax = 0u;  // 005432FA xor eax, eax
loc_005432FC:
    c.ecx = R32(c.eax);  // 005432FC mov ecx, [eax]
    Push(c, 0x5BD86D7Cu);  // 005432FE push 0x5BD86D7C
    Push(c, c.ecx);  // 00543303 push ecx
    CallAt(c, R32(0x9221A4u), 0x0054330A);  // 00543304 call [0x009221A4]
    c.ecx = R32(c.esp + 0x24u);  // 0054330A mov ecx, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0054330E add esp, 0x08
    c.edi = Pop(c);  // 00543311 pop edi
    c.esi = Pop(c);  // 00543312 pop esi
    c.ebp = Pop(c);  // 00543313 pop ebp
    W32(c.fs_base, c.ecx);  // 00543314 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0054331B pop ebx
    c.esp = c.esp + 0x18u;  // 0054331C add esp, 0x18
    return Ret(c);  // 0054331F ret
}

// BroLvl_kassrine_Delete_GetEntArray_pvt_bloomfield (005490A0): calls the script interface's GScr_Delete (2 times), the script interface's GScr_GetEntArray ("pvt_bloomfield"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's Ent_Set29C, the script interface's GScr_SetGoalEntity, the script interface's ScrActor_SetInt_7b4, the script interface's ScrActor_SetInt_7b0, the script interface's GScr_GetEntArray ("pvt_denley_for_ev05"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's Ent_Set29C, the script interface's GScr_SetGoalEntity, the script interface's ScrActor_SetInt_7b4, the script interface's ScrActor_SetInt_7b0, the script interface's GScr_GetEntArray ("ev05_buddy0"), DynArray_Resize (2 times), the script interface's GScr_ForceSpawn, DynArray_Resize (2 times), ScrWait_NotifyName ("finished spawning"), DynArray_Resize, the script interface's GScr_SetGoalEntity, DynArray_Resize, the script interface's ScrActor_SetInt_7b4, DynArray_Resize, the script interface's ScrActor_SetInt_7b0, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, Scr_HashName ("kasserine_ev05::ev05_respawn_buddies"), the script interface's GScr_SetEntVar, the script interface's ScrActor_SetInt_1308 (2 times), DynArray_Resize, the script interface's ScrActor_SetInt_1308, DynArray_Resize, the script interface's ScrActor_SetInt_1308, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0xB9CA76FB, 0x5BD86D7C); in an SEH frame, its script strings released
void BroLvl_kassrine_Delete_GetEntArray_pvt_bloomfield(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005490A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005490A6 push 0xFFFFFFFF
    Push(c, 0x34AC39u);  // 005490A8 push 0x34AC39
    Push(c, c.eax);  // 005490AD push eax
    c.eax = R32(0x921E04u);  // 005490AE mov eax, [0x00921E04]
    W32(c.fs_base, c.esp);  // 005490B3 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x890u);  // 005490BA mov ecx, [eax+0x890]
    c.esp = c.esp - 0xCu;  // 005490C0 sub esp, 0x0C
    Push(c, c.ebx);  // 005490C3 push ebx
    Push(c, c.ebp);  // 005490C4 push ebp
    Push(c, c.esi);  // 005490C5 push esi
    Push(c, c.edi);  // 005490C6 push edi
    Push(c, c.ecx);  // 005490C7 push ecx
    CallAt(c, R32(0x922214u), 0x005490CE);  // 005490C8 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 005490CE add esp, 0x04
    if (c.eax != 0) {  // 005490D3 jz 0x005490EB
        c.edx = R32(0x921E04u);  // 005490D5 mov edx, [0x00921E04]
        c.eax = R32(c.edx + 0x890u);  // 005490DB mov eax, [edx+0x890]
        Push(c, c.eax);  // 005490E1 push eax
        CallAt(c, R32(0x922540u), 0x005490E8);  // 005490E2 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 005490E8 add esp, 0x04
    }
    c.eax = R32(0x921E04u);  // 005490EB mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x848u);  // 005490F0 mov ecx, [eax+0x848]
    Push(c, c.ecx);  // 005490F6 push ecx
    CallAt(c, R32(0x922214u), 0x005490FD);  // 005490F7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 005490FD add esp, 0x04
    if (c.eax != 0) {  // 00549102 jz 0x0054911A
        c.edx = R32(0x921E04u);  // 00549104 mov edx, [0x00921E04]
        c.eax = R32(c.edx + 0x848u);  // 0054910A mov eax, [edx+0x848]
        Push(c, c.eax);  // 00549110 push eax
        CallAt(c, R32(0x922540u), 0x00549117);  // 00549111 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00549117 add esp, 0x04
    }
    c.eax = R32(0x921E04u);  // 0054911A mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x860u);  // 0054911F mov ecx, [eax+0x860]
    Push(c, c.ecx);  // 00549125 push ecx
    CallAt(c, R32(0x922214u), 0x0054912C);  // 00549126 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0054912C add esp, 0x04
    if (c.eax == 0) {  // 00549131 jnz 0x005491C9
        Push(c, 0x802BD0u);  // 00549137 push 0x802BD0
        c.ecx = c.esp + 0x14u;  // 0054913C lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x00549145);  // 00549140 call 0x0011EB50
        Push(c, 0x0u);  // 00549145 push 0x00
        Push(c, 0x0u);  // 00549147 push 0x00
        Push(c, 0x0u);  // 00549149 push 0x00
        c.edx = c.esp + 0x1Cu;  // 0054914B lea edx, [esp+0x1C]
        Push(c, 0xD786B4Cu);  // 0054914F push 0xD786B4C
        Push(c, c.edx);  // 00549154 push edx
        W32(c.esp + 0x38u, 0x0u);  // 00549155 mov dword ptr [esp+0x38], 0x00
        CallAt(c, R32(0x9221C4u), 0x00549163);  // 0054915D call [0x009221C4]
        c.ecx = R32(0x921E04u);  // 00549163 mov ecx, [0x00921E04]
        W32(c.ecx + 0x860u, c.eax);  // 00549169 mov [ecx+0x860], eax
        c.esp = c.esp + 0x14u;  // 0054916F add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 00549172 lea ecx, [esp+0x10]
        W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00549176 mov dword ptr [esp+0x24], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00549183);  // 0054917E call 0x0011D640
        c.edx = R32(0x921E04u);  // 00549183 mov edx, [0x00921E04]
        c.eax = R32(c.edx + 0x860u);  // 00549189 mov eax, [edx+0x860]
        Push(c, 0x0u);  // 0054918F push 0x00
        Push(c, c.eax);  // 00549191 push eax
        CallAt(c, R32(0x922520u), 0x00549198);  // 00549192 call [0x00922520]
        c.ecx = R32(0x921E04u);  // 00549198 mov ecx, [0x00921E04]
        c.esp = c.esp + 0x8u;  // 0054919E add esp, 0x08
        W32(c.ecx + 0x860u, c.eax);  // 005491A1 mov [ecx+0x860], eax
        c.edx = R32(0x921E04u);  // 005491A7 mov edx, [0x00921E04]
        Push(c, 0x7F6000u);  // 005491AD push 0x7F6000
        Push(c, c.ecx);  // 005491B2 push ecx
        c.ecx = R32(c.edx + 0x860u);  // 005491B3 mov ecx, [edx+0x860]
        c.eax = c.esp;  // 005491B9 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 005491BB mov [esp+0x18], esp
        W32(c.eax, c.ecx);  // 005491BF mov [eax], ecx
        CallAt(c, 0x0011E750, 0x005491C6);  // 005491C1 call 0x0011E750
        c.esp = c.esp + 0x8u;  // 005491C6 add esp, 0x08
    }
    c.edx = R32(0x921E04u);  // 005491C9 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 005491CF mov eax, [edx+0x860]
    Push(c, 0x0u);  // 005491D5 push 0x00
    Push(c, c.eax);  // 005491D7 push eax
    CallAt(c, R32(0x92255Cu), 0x005491DE);  // 005491D8 call [0x0092255C]
    c.eax = R32(0x921E04u);  // 005491DE mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 005491E3 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x860u);  // 005491E9 mov eax, [eax+0x860]
    Push(c, c.ecx);  // 005491EF push ecx
    Push(c, c.eax);  // 005491F0 push eax
    CallAt(c, R32(0x92268Cu), 0x005491F7);  // 005491F1 call [0x0092268C]
    c.eax = R32(0x921E04u);  // 005491F7 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x860u);  // 005491FC mov ecx, [eax+0x860]
    Push(c, 0x2u);  // 00549202 push 0x02
    Push(c, c.ecx);  // 00549204 push ecx
    CallAt(c, R32(0x922CACu), 0x0054920B);  // 00549205 call [0x00922CAC]
    c.edx = R32(0x921E04u);  // 0054920B mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 00549211 mov eax, [edx+0x860]
    Push(c, 0x2u);  // 00549217 push 0x02
    Push(c, c.eax);  // 00549219 push eax
    CallAt(c, R32(0x922CA4u), 0x00549220);  // 0054921A call [0x00922CA4]
    c.ecx = R32(0x921E04u);  // 00549220 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x934u);  // 00549226 mov edx, [ecx+0x934]
    Push(c, c.edx);  // 0054922C push edx
    CallAt(c, R32(0x922214u), 0x00549233);  // 0054922D call [0x00922214]
    c.esp = c.esp + 0x24u;  // 00549233 add esp, 0x24
    if (c.eax == 0) {  // 00549238 jnz 0x005492D0
        Push(c, 0x803E50u);  // 0054923E push 0x803E50
        c.ecx = c.esp + 0x14u;  // 00549243 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0054924C);  // 00549247 call 0x0011EB50
        Push(c, 0x0u);  // 0054924C push 0x00
        Push(c, 0x0u);  // 0054924E push 0x00
        Push(c, 0x0u);  // 00549250 push 0x00
        c.eax = c.esp + 0x1Cu;  // 00549252 lea eax, [esp+0x1C]
        Push(c, 0xD786B4Cu);  // 00549256 push 0xD786B4C
        Push(c, c.eax);  // 0054925B push eax
        W32(c.esp + 0x38u, 0x1u);  // 0054925C mov dword ptr [esp+0x38], 0x01
        CallAt(c, R32(0x9221C4u), 0x0054926A);  // 00549264 call [0x009221C4]
        c.ecx = R32(0x921E04u);  // 0054926A mov ecx, [0x00921E04]
        W32(c.ecx + 0x934u, c.eax);  // 00549270 mov [ecx+0x934], eax
        c.esp = c.esp + 0x14u;  // 00549276 add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 00549279 lea ecx, [esp+0x10]
        W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0054927D mov dword ptr [esp+0x24], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0054928A);  // 00549285 call 0x0011D640
        c.edx = R32(0x921E04u);  // 0054928A mov edx, [0x00921E04]
        c.eax = R32(c.edx + 0x934u);  // 00549290 mov eax, [edx+0x934]
        Push(c, 0x0u);  // 00549296 push 0x00
        Push(c, c.eax);  // 00549298 push eax
        CallAt(c, R32(0x922520u), 0x0054929F);  // 00549299 call [0x00922520]
        c.ecx = R32(0x921E04u);  // 0054929F mov ecx, [0x00921E04]
        c.esp = c.esp + 0x8u;  // 005492A5 add esp, 0x08
        W32(c.ecx + 0x934u, c.eax);  // 005492A8 mov [ecx+0x934], eax
        c.edx = R32(0x921E04u);  // 005492AE mov edx, [0x00921E04]
        Push(c, 0x7F6000u);  // 005492B4 push 0x7F6000
        Push(c, c.ecx);  // 005492B9 push ecx
        c.ecx = R32(c.edx + 0x934u);  // 005492BA mov ecx, [edx+0x934]
        c.eax = c.esp;  // 005492C0 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 005492C2 mov [esp+0x18], esp
        W32(c.eax, c.ecx);  // 005492C6 mov [eax], ecx
        CallAt(c, 0x0011E750, 0x005492CD);  // 005492C8 call 0x0011E750
        c.esp = c.esp + 0x8u;  // 005492CD add esp, 0x08
    }
    c.edx = R32(0x921E04u);  // 005492D0 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 005492D6 mov eax, [edx+0x934]
    Push(c, 0x0u);  // 005492DC push 0x00
    Push(c, c.eax);  // 005492DE push eax
    CallAt(c, R32(0x92255Cu), 0x005492E5);  // 005492DF call [0x0092255C]
    c.eax = R32(0x921E04u);  // 005492E5 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x7F8u);  // 005492EA mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x934u);  // 005492F0 mov eax, [eax+0x934]
    Push(c, c.ecx);  // 005492F6 push ecx
    Push(c, c.eax);  // 005492F7 push eax
    CallAt(c, R32(0x92268Cu), 0x005492FE);  // 005492F8 call [0x0092268C]
    c.eax = R32(0x921E04u);  // 005492FE mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x934u);  // 00549303 mov ecx, [eax+0x934]
    Push(c, 0x1u);  // 00549309 push 0x01
    Push(c, c.ecx);  // 0054930B push ecx
    CallAt(c, R32(0x922CACu), 0x00549312);  // 0054930C call [0x00922CAC]
    c.edx = R32(0x921E04u);  // 00549312 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 00549318 mov eax, [edx+0x934]
    Push(c, 0x1u);  // 0054931E push 0x01
    Push(c, c.eax);  // 00549320 push eax
    CallAt(c, R32(0x922CA4u), 0x00549327);  // 00549321 call [0x00922CA4]
    c.eax = R32(0x921E04u);  // 00549327 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x88Cu);  // 0054932C mov ecx, [eax+0x88C]
    c.eax = c.eax + 0x88Cu;  // 00549332 add eax, 0x88C
    c.esp = c.esp + 0x20u;  // 00549337 add esp, 0x20
    if (c.ecx == 0) goto loc_0054934E;  // 0054933C jz 0x0054934E
    c.edi = c.edi;  // 0054933E mov edi, edi
loc_00549340:
    c.ecx = R32(c.eax);  // 00549340 mov ecx, [eax]
    if (c.ecx != 0) {  // 00549344 jz 0x00549349
        c.ecx = c.ecx - 1u;  // 00549346 dec ecx
        W32(c.eax, c.ecx);  // 00549347 mov [eax], ecx
    }
    if (R32(c.eax) != 0x0u) goto loc_00549340;  // 0054934C jnz 0x00549340
loc_0054934E:
    c.esi = 0u;  // 0054934E xor esi, esi
loc_00549350:
    Push(c, c.esi);  // 00549350 push esi
    c.ecx = c.esp + 0x14u;  // 00549351 lea ecx, [esp+0x14]
    Push(c, 0x803A04u);  // 00549355 push 0x803A04
    Push(c, c.ecx);  // 0054935A push ecx
    CallAt(c, 0x0011A7D0, 0x00549360);  // 0054935B call 0x0011A7D0
    Push(c, 0x0u);  // 00549360 push 0x00
    Push(c, 0x0u);  // 00549362 push 0x00
    Push(c, 0x0u);  // 00549364 push 0x00
    Push(c, 0xD786B4Cu);  // 00549366 push 0xD786B4C
    Push(c, c.eax);  // 0054936B push eax
    W32(c.esp + 0x44u, 0x2u);  // 0054936C mov dword ptr [esp+0x44], 0x02
    CallAt(c, R32(0x9221C4u), 0x0054937A);  // 00549374 call [0x009221C4]
    c.ebx = R32(0x921E04u);  // 0054937A mov ebx, [0x00921E04]
    c.ebx = c.ebx + 0x884u;  // 00549380 add ebx, 0x884
    c.ebp = c.eax;  // 00549386 mov ebp, eax
    c.eax = R32(c.ebx + 0x8u);  // 00549388 mov eax, [ebx+0x08]
    c.esp = c.esp + 0x20u;  // 0054938B add esp, 0x20
    if (c.esi >= c.eax) {  // 00549390 jb 0x005493A1
        c.edx = c.esi + 0x4u;  // 00549392 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00549395 push edx
        c.eax = c.esi + 0x1u;  // 00549396 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00549399 push eax
        c.ecx = c.ebx;  // 0054939A mov ecx, ebx
        CallAt(c, 0x00015A90, 0x005493A1);  // 0054939C call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 005493A1 mov eax, [ebx]
    c.edi = c.esi * 4;  // 005493A3 lea edi, [esi*4]
    c.eax = c.eax + c.edi;  // 005493AA add eax, edi
    c.ecx = c.esp + 0x10u;  // 005493AC lea ecx, [esp+0x10]
    W32(c.eax, c.ebp);  // 005493B0 mov [eax], ebp
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 005493B2 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005493BF);  // 005493BA call 0x0011D640
    c.ebx = R32(0x921E04u);  // 005493BF mov ebx, [0x00921E04]
    c.eax = R32(c.ebx + 0x88Cu);  // 005493C5 mov eax, [ebx+0x88C]
    c.ebx = c.ebx + 0x884u;  // 005493CB add ebx, 0x884
    if (c.esi >= c.eax) {  // 005493D3 jb 0x005493E4
        c.ecx = c.esi + 0x4u;  // 005493D5 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 005493D8 push ecx
        c.edx = c.esi + 0x1u;  // 005493D9 lea edx, [esi+0x01]
        Push(c, c.edx);  // 005493DC push edx
        c.ecx = c.ebx;  // 005493DD mov ecx, ebx
        CallAt(c, 0x00015A90, 0x005493E4);  // 005493DF call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 005493E4 mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 005493E6 add eax, edi
    c.eax = R32(c.eax);  // 005493E8 mov eax, [eax]
    Push(c, 0x0u);  // 005493EA push 0x00
    Push(c, c.eax);  // 005493EC push eax
    CallAt(c, R32(0x922520u), 0x005493F3);  // 005493ED call [0x00922520]
    c.ebx = R32(0x921E04u);  // 005493F3 mov ebx, [0x00921E04]
    c.ebx = c.ebx + 0x884u;  // 005493F9 add ebx, 0x884
    c.ebp = c.eax;  // 005493FF mov ebp, eax
    c.eax = R32(c.ebx + 0x8u);  // 00549401 mov eax, [ebx+0x08]
    c.esp = c.esp + 0x8u;  // 00549404 add esp, 0x08
    if (c.esi >= c.eax) {  // 00549409 jb 0x0054941A
        c.eax = c.esi + 0x4u;  // 0054940B lea eax, [esi+0x04]
        Push(c, c.eax);  // 0054940E push eax
        c.ecx = c.esi + 0x1u;  // 0054940F lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00549412 push ecx
        c.ecx = c.ebx;  // 00549413 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0054941A);  // 00549415 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0054941A mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 0054941C add eax, edi
    W32(c.eax, c.ebp);  // 0054941E mov [eax], ebp
    c.ebx = R32(0x921E04u);  // 00549420 mov ebx, [0x00921E04]
    c.eax = R32(c.ebx + 0x88Cu);  // 00549426 mov eax, [ebx+0x88C]
    c.ebx = c.ebx + 0x884u;  // 0054942C add ebx, 0x884
    if (c.esi >= c.eax) {  // 00549434 jb 0x00549445
        c.edx = c.esi + 0x4u;  // 00549436 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00549439 push edx
        c.eax = c.esi + 0x1u;  // 0054943A lea eax, [esi+0x01]
        Push(c, c.eax);  // 0054943D push eax
        c.ecx = c.ebx;  // 0054943E mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00549445);  // 00549440 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00549445 mov eax, [ebx]
    c.edx = R32(c.eax + c.edi * 1);  // 00549447 mov edx, [eax+edi*1]
    Push(c, 0x7F6000u);  // 0054944A push 0x7F6000
    Push(c, c.ecx);  // 0054944F push ecx
    c.eax = c.eax + c.edi;  // 00549450 add eax, edi
    c.ecx = c.esp;  // 00549452 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00549454 mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 00549458 mov [ecx], edx
    CallAt(c, 0x0011E750, 0x0054945F);  // 0054945A call 0x0011E750
    c.ebx = R32(0x921E04u);  // 0054945F mov ebx, [0x00921E04]
    c.eax = R32(c.ebx + 0x88Cu);  // 00549465 mov eax, [ebx+0x88C]
    c.ebx = c.ebx + 0x884u;  // 0054946B add ebx, 0x884
    c.esp = c.esp + 0x8u;  // 00549471 add esp, 0x08
    if (c.esi >= c.eax) {  // 00549476 jb 0x00549487
        c.eax = c.esi + 0x4u;  // 00549478 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0054947B push eax
        c.ecx = c.esi + 0x1u;  // 0054947C lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0054947F push ecx
        c.ecx = c.ebx;  // 00549480 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00549487);  // 00549482 call 0x00015A90
    }
    c.edx = R32(0x921E04u);  // 00549487 mov edx, [0x00921E04]
    c.eax = R32(c.ebx);  // 0054948D mov eax, [ebx]
    c.ecx = R32(c.edx + 0x7F8u);  // 0054948F mov ecx, [edx+0x7F8]
    c.edx = R32(c.eax + c.edi * 1);  // 00549495 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 00549498 add eax, edi
    Push(c, c.ecx);  // 0054949A push ecx
    Push(c, c.edx);  // 0054949B push edx
    CallAt(c, R32(0x92268Cu), 0x005494A2);  // 0054949C call [0x0092268C]
    c.ebx = R32(0x921E04u);  // 005494A2 mov ebx, [0x00921E04]
    c.eax = R32(c.ebx + 0x88Cu);  // 005494A8 mov eax, [ebx+0x88C]
    c.ebx = c.ebx + 0x884u;  // 005494AE add ebx, 0x884
    c.esp = c.esp + 0x8u;  // 005494B4 add esp, 0x08
    if (c.esi >= c.eax) {  // 005494B9 jb 0x005494CA
        c.eax = c.esi + 0x4u;  // 005494BB lea eax, [esi+0x04]
        Push(c, c.eax);  // 005494BE push eax
        c.ecx = c.esi + 0x1u;  // 005494BF lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005494C2 push ecx
        c.ecx = c.ebx;  // 005494C3 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x005494CA);  // 005494C5 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 005494CA mov eax, [ebx]
    c.edx = R32(c.eax + c.edi * 1);  // 005494CC mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 005494CF add eax, edi
    Push(c, 0x0u);  // 005494D1 push 0x00
    Push(c, c.edx);  // 005494D3 push edx
    CallAt(c, R32(0x922CACu), 0x005494DA);  // 005494D4 call [0x00922CAC]
    c.ebx = R32(0x921E04u);  // 005494DA mov ebx, [0x00921E04]
    c.eax = R32(c.ebx + 0x88Cu);  // 005494E0 mov eax, [ebx+0x88C]
    c.ebx = c.ebx + 0x884u;  // 005494E6 add ebx, 0x884
    c.esp = c.esp + 0x8u;  // 005494EC add esp, 0x08
    ua = c.esi; ub = c.eax;
    c.ebp = c.esi - 0x2u;  // 005494F1 lea ebp, [esi-0x02]
    if (ua >= ub) {  // 005494F4 jb 0x00549505
        c.eax = c.esi + 0x4u;  // 005494F6 lea eax, [esi+0x04]
        Push(c, c.eax);  // 005494F9 push eax
        c.ecx = c.esi + 0x1u;  // 005494FA lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005494FD push ecx
        c.ecx = c.ebx;  // 005494FE mov ecx, ebx
        CallAt(c, 0x00015A90, 0x00549505);  // 00549500 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 00549505 mov eax, [ebx]
    c.edx = R32(c.eax + c.edi * 1);  // 00549507 mov edx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0054950A add eax, edi
    Push(c, c.ebp);  // 0054950C push ebp
    Push(c, c.edx);  // 0054950D push edx
    CallAt(c, R32(0x922CA4u), 0x00549514);  // 0054950E call [0x00922CA4]
    c.ebx = R32(0x921E04u);  // 00549514 mov ebx, [0x00921E04]
    c.eax = R32(c.ebx + 0x88Cu);  // 0054951A mov eax, [ebx+0x88C]
    c.ebx = c.ebx + 0x884u;  // 00549520 add ebx, 0x884
    c.esp = c.esp + 0x8u;  // 00549526 add esp, 0x08
    if (c.esi >= c.eax) {  // 0054952B jb 0x0054953C
        c.eax = c.esi + 0x4u;  // 0054952D lea eax, [esi+0x04]
        Push(c, c.eax);  // 00549530 push eax
        c.ecx = c.esi + 0x1u;  // 00549531 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 00549534 push ecx
        c.ecx = c.ebx;  // 00549535 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0054953C);  // 00549537 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0054953C mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 0054953E add eax, edi
    c.eax = R32(c.eax);  // 00549540 mov eax, [eax]
    Push(c, c.eax);  // 00549542 push eax
    CallAt(c, 0x0011DB20, 0x00549548);  // 00549543 call 0x0011DB20
    c.ebx = c.eax;  // 00549548 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 0054954A add esp, 0x04
    if (c.ebx == 0) {  // 0054954F jnz 0x00549556
        c.ebx = 0x922E94u;  // 00549551 mov ebx, 0x922E94
    }
    Push(c, 0xB9CA76FBu);  // 00549556 push 0xB9CA76FB
    c.ecx = c.ebx;  // 0054955B mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x00549562);  // 0054955D call 0x0011DB70
    if (c.eax == 0) {  // 00549564 jnz 0x00549578
        c.eax = R32(0x922EC0u);  // 00549566 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0054956B push eax
        Push(c, 0xB9CA76FBu);  // 0054956C push 0xB9CA76FB
        c.ecx = c.ebx;  // 00549571 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x00549578);  // 00549573 call 0x0011EA10
    }
    W32(c.eax, c.esi);  // 00549578 mov [eax], esi
    c.ebx = R32(0x921E04u);  // 0054957A mov ebx, [0x00921E04]
    c.eax = R32(c.ebx + 0x88Cu);  // 00549580 mov eax, [ebx+0x88C]
    c.ebx = c.ebx + 0x884u;  // 00549586 add ebx, 0x884
    if (c.esi >= c.eax) {  // 0054958E jb 0x0054959F
        c.edx = c.esi + 0x4u;  // 00549590 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00549593 push edx
        c.eax = c.esi + 0x1u;  // 00549594 lea eax, [esi+0x01]
        Push(c, c.eax);  // 00549597 push eax
        c.ecx = c.ebx;  // 00549598 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0054959F);  // 0054959A call 0x00015A90
    }
    c.ebx = R32(c.ebx);  // 0054959F mov ebx, [ebx]
    c.ecx = c.esp + 0x18u;  // 005495A1 lea ecx, [esp+0x18]
    Push(c, 0x803A14u);  // 005495A5 push 0x803A14
    Push(c, c.ecx);  // 005495AA push ecx
    c.ebx = c.ebx + c.edi;  // 005495AB add ebx, edi
    CallAt(c, 0x0011D890, 0x005495B2);  // 005495AD call 0x0011D890
    c.eax = R32(c.eax);  // 005495B2 mov eax, [eax]
    c.edx = R32(c.ebx);  // 005495B4 mov edx, [ebx]
    Push(c, c.eax);  // 005495B6 push eax
    Push(c, 0x6730AE8u);  // 005495B7 push 0x6730AE8
    Push(c, c.edx);  // 005495BC push edx
    CallAt(c, R32(0x9221BCu), 0x005495C3);  // 005495BD call [0x009221BC]
    c.esp = c.esp + 0x14u;  // 005495C3 add esp, 0x14
    c.esi = c.esi + 1u;  // 005495C6 inc esi
    if (int32_t(c.esi) < int32_t(0x2u)) goto loc_00549350;  // 005495CA jl 0x00549350
    c.eax = R32(0x921E04u);  // 005495D0 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x860u);  // 005495D5 mov ecx, [eax+0x860]
    Push(c, 0x0u);  // 005495DB push 0x00
    Push(c, c.ecx);  // 005495DD push ecx
    CallAt(c, R32(0x922D24u), 0x005495E4);  // 005495DE call [0x00922D24]
    c.edx = R32(0x921E04u);  // 005495E4 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 005495EA mov eax, [edx+0x934]
    Push(c, 0x0u);  // 005495F0 push 0x00
    Push(c, c.eax);  // 005495F2 push eax
    CallAt(c, R32(0x922D24u), 0x005495F9);  // 005495F3 call [0x00922D24]
    c.esi = R32(0x921E04u);  // 005495F9 mov esi, [0x00921E04]
    c.eax = R32(c.esi + 0x88Cu);  // 005495FF mov eax, [esi+0x88C]
    c.esi = c.esi + 0x884u;  // 00549605 add esi, 0x884
    c.esp = c.esp + 0x10u;  // 0054960B add esp, 0x10
    if (int32_t(c.eax) == 0) {  // 00549610 jnbe 0x0054961D
        Push(c, 0x4u);  // 00549612 push 0x04
        Push(c, 0x1u);  // 00549614 push 0x01
        c.ecx = c.esi;  // 00549616 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0054961D);  // 00549618 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0054961D mov esi, [esi]
    c.ecx = R32(c.esi);  // 0054961F mov ecx, [esi]
    Push(c, 0x0u);  // 00549621 push 0x00
    Push(c, c.ecx);  // 00549623 push ecx
    CallAt(c, R32(0x922D24u), 0x0054962A);  // 00549624 call [0x00922D24]
    c.esi = R32(0x921E04u);  // 0054962A mov esi, [0x00921E04]
    c.eax = R32(c.esi + 0x88Cu);  // 00549630 mov eax, [esi+0x88C]
    c.esi = c.esi + 0x884u;  // 00549636 add esi, 0x884
    c.esp = c.esp + 0x8u;  // 0054963C add esp, 0x08
    if (c.eax <= 0x1u) {  // 00549642 jnbe 0x0054964F
        Push(c, 0x5u);  // 00549644 push 0x05
        Push(c, 0x2u);  // 00549646 push 0x02
        c.ecx = c.esi;  // 00549648 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0054964F);  // 0054964A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0054964F mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 00549651 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 00549654 add eax, 0x04
    Push(c, 0x0u);  // 00549657 push 0x00
    Push(c, c.edx);  // 00549659 push edx
    CallAt(c, R32(0x922D24u), 0x00549660);  // 0054965A call [0x00922D24]
    c.eax = R32(0x921E04u);  // 00549660 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00549665 add esp, 0x08
    if (c.eax != 0) {  // 0054966A jz 0x00549671
        c.eax = c.eax + 0x4u;  // 0054966C add eax, 0x04
        goto loc_00549673;  // 0054966F jmp 0x00549673
    }
    c.eax = 0u;  // 00549671 xor eax, eax
loc_00549673:
    c.eax = R32(c.eax);  // 00549673 mov eax, [eax]
    Push(c, 0x5BD86D7Cu);  // 00549675 push 0x5BD86D7C
    Push(c, c.eax);  // 0054967A push eax
    CallAt(c, R32(0x9221A4u), 0x00549681);  // 0054967B call [0x009221A4]
    c.ecx = R32(c.esp + 0x24u);  // 00549681 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 00549685 add esp, 0x08
    c.edi = Pop(c);  // 00549688 pop edi
    c.esi = Pop(c);  // 00549689 pop esi
    c.ebp = Pop(c);  // 0054968A pop ebp
    W32(c.fs_base, c.ecx);  // 0054968B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00549692 pop ebx
    c.esp = c.esp + 0x18u;  // 00549693 add esp, 0x18
    return Ret(c);  // 00549696 ret
}

// BroLvl_kasserine_Ev04TrucksBoneOut (0054FE50): calls the script interface's GScr_SpawnVehicle ("gmctruck", "mash_truck_boning_out00", "v_gmctruck_cover"), the script interface's GScr_GetVehicleNode ("targetname", "ev04_vehicles_bone_out00"), the script interface's GScr_Vehicle_AttachPath, the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's ScrEnt_SetAnimname ("gmctruck_driver"), ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, the script interface's Scr_EntSetModel ("c_1stInfafr_Multi_2M"), the script interface's GScr_LinkToTagWithOffset ("tag_driver"), Scr_HashName ("idle"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_SpawnVehicle ("gmctruck", "mash_truck_boning_out01", "v_gmctruck_cover"), the script interface's GScr_GetVehicleNode ("targetname", "ev04_vehicles_bone_out01"), the script interface's GScr_Vehicle_AttachPath, the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's ScrEnt_SetAnimname ("gmctruck_driver"), ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120, the script interface's GScr_UseAnimTree, the script interface's Scr_EntSetModel ("c_1stInfafr_Multi_2M"), the script interface's GScr_LinkToTagWithOffset ("tag_driver"), Scr_HashName ("idle"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Vehicle_StartPath, Scr_Wait, the script interface's GScr_Vehicle_StartPath, Scr_WaitTill, the script interface's GScr_Delete (2 times), the script interface's GScr_ZoneClearField34; in an SEH frame, its script strings released
void BroLvl_kasserine_Ev04TrucksBoneOut(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0054FE50 push 0xFFFFFFFF
    Push(c, 0x34B0F0u);  // 0054FE52 push 0x34B0F0
    c.eax = R32(c.fs_base);  // 0054FE57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0054FE5D push eax
    W32(c.fs_base, c.esp);  // 0054FE5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 0054FE65 sub esp, 0x30
    Push(c, c.ebx);  // 0054FE68 push ebx
    Push(c, c.ebp);  // 0054FE69 push ebp
    Push(c, c.esi);  // 0054FE6A push esi
    Push(c, c.edi);  // 0054FE6B push edi
    Push(c, 0x7F659Cu);  // 0054FE6C push 0x7F659C
    c.ecx = c.esp + 0x20u;  // 0054FE71 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0054FE7A);  // 0054FE75 call 0x0011EB50
    Push(c, 0x804360u);  // 0054FE7A push 0x804360
    c.ecx = c.esp + 0x1Cu;  // 0054FE7F lea ecx, [esp+0x1C]
    W32(c.esp + 0x4Cu, 0x0u);  // 0054FE83 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011EB50, 0x0054FE90);  // 0054FE8B call 0x0011EB50
    SetLow8(c.ebx, 0x1u);  // 0054FE90 mov bl, 0x01
    Push(c, 0x80434Cu);  // 0054FE92 push 0x80434C
    c.ecx = c.esp + 0x18u;  // 0054FE97 lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0054FE9B mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011EB50, 0x0054FEA4);  // 0054FE9F call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0054FEA4 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EF28u));  // 0054FEA7 movss xmm1, dword ptr [0x0083EF28]
    c.eax = R32(0x921E04u);  // 0054FEAF mov eax, [0x00921E04]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0054FEB4 movss [esp+0x28], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0054FEBA movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x804348u));  // 0054FEC0 movss xmm0, dword ptr [0x00804348]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0054FEC8 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x804344u));  // 0054FECE movss xmm0, dword ptr [0x00804344]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0054FED6 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EC30u));  // 0054FEDC movss xmm0, dword ptr [0x0083EC30]
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0054FEE4 movss [esp+0x2C], xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0054FEEA movss [esp+0x3C], xmm0
    c.eax = R32(c.eax + 0x968u);  // 0054FEF0 mov eax, [eax+0x968]
    Push(c, c.eax);  // 0054FEF6 push eax
    c.ecx = c.esp + 0x2Cu;  // 0054FEF7 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0054FEFB push ecx
    c.edx = c.esp + 0x3Cu;  // 0054FEFC lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0054FF00 push edx
    c.eax = c.esp + 0x28u;  // 0054FF01 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0054FF05 push eax
    c.ecx = c.esp + 0x28u;  // 0054FF06 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0054FF0A push ecx
    c.edx = c.esp + 0x28u;  // 0054FF0B lea edx, [esp+0x28]
    Push(c, c.edx);  // 0054FF0F push edx
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 0054FF10 mov byte ptr [esp+0x60], 0x02
    CallAt(c, R32(0x9222FCu), 0x0054FF1B);  // 0054FF15 call [0x009222FC]
    c.esi = c.eax;  // 0054FF1B mov esi, eax
    c.esp = c.esp + 0x18u;  // 0054FF1D add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0054FF20 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.esi);  // 0054FF24 mov [esp+0x20], esi
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0054FF28 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0054FF31);  // 0054FF2C call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0054FF31 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 0054FF35 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x0054FF3F);  // 0054FF3A call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 0054FF3F or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x1Cu;  // 0054FF42 lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.edi);  // 0054FF46 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x0054FF4F);  // 0054FF4A call 0x0011D640
    Push(c, 0x82DDA8u);  // 0054FF4F push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0054FF54 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0054FF5D);  // 0054FF58 call 0x0011EB50
    c.ebx = 0x3u;  // 0054FF5D mov ebx, 0x03
    Push(c, 0x804328u);  // 0054FF62 push 0x804328
    c.ecx = c.esp + 0x20u;  // 0054FF67 lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.ebx);  // 0054FF6B mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x0054FF74);  // 0054FF6F call 0x0011EB50
    Push(c, 0x0u);  // 0054FF74 push 0x00
    Push(c, 0x0u);  // 0054FF76 push 0x00
    c.eax = c.esp + 0x20u;  // 0054FF78 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0054FF7C push eax
    c.ecx = c.esp + 0x28u;  // 0054FF7D lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0054FF81 push ecx
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 0054FF82 mov byte ptr [esp+0x58], 0x04
    CallAt(c, R32(0x9221D0u), 0x0054FF8D);  // 0054FF87 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0054FF8D add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0054FF90 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 0054FF94 mov [esp+0x10], eax
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0054FF98 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0054FFA1);  // 0054FF9C call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0054FFA1 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.edi);  // 0054FFA5 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x0054FFAE);  // 0054FFA9 call 0x0011D640
    c.edx = c.esp + 0x10u;  // 0054FFAE lea edx, [esp+0x10]
    Push(c, c.edx);  // 0054FFB2 push edx
    Push(c, c.esi);  // 0054FFB3 push esi
    CallAt(c, R32(0x92287Cu), 0x0054FFBA);  // 0054FFB4 call [0x0092287C]
    c.esp = c.esp + 0x8u;  // 0054FFBA add esp, 0x08
    Push(c, 0x83AB98u);  // 0054FFBD push 0x83AB98
    c.ecx = c.esp + 0x20u;  // 0054FFC2 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0054FFCB);  // 0054FFC6 call 0x0011EB50
    c.eax = c.esp + 0x28u;  // 0054FFCB lea eax, [esp+0x28]
    Push(c, c.esi);  // 0054FFCF push esi
    Push(c, c.eax);  // 0054FFD0 push eax
    W32(c.esp + 0x50u, 0x5u);  // 0054FFD1 mov dword ptr [esp+0x50], 0x05
    CallAt(c, R32(0x922B20u), 0x0054FFDF);  // 0054FFD9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0054FFDF mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0054FFE1 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0054FFE5 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 0054FFE8 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0054FFEC mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0054FFEF push 0x00
    c.ecx = c.esp + 0x40u;  // 0054FFF1 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0054FFF5 push ecx
    c.edx = c.esp + 0x2Cu;  // 0054FFF6 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0054FFFA push edx
    W32(c.esp + 0x50u, c.eax);  // 0054FFFB mov [esp+0x50], eax
    CallAt(c, R32(0x9222F0u), 0x00550005);  // 0054FFFF call [0x009222F0]
    c.ebp = c.eax;  // 00550005 mov ebp, eax
    c.esp = c.esp + 0x14u;  // 00550007 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0055000A lea ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.ebp);  // 0055000E mov [esp+0x18], ebp
    W32(c.esp + 0x48u, c.edi);  // 00550012 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x0055001B);  // 00550016 call 0x0011D640
    Push(c, 0x804318u);  // 0055001B push 0x804318
    c.ecx = c.esp + 0x20u;  // 00550020 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00550029);  // 00550024 call 0x0011EB50
    Push(c, c.ecx);  // 00550029 push ecx
    c.eax = c.esp + 0x20u;  // 0055002A lea eax, [esp+0x20]
    c.ecx = c.esp;  // 0055002E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00550030 mov [esp+0x18], esp
    Push(c, c.eax);  // 00550034 push eax
    W32(c.esp + 0x50u, 0x6u);  // 00550035 mov dword ptr [esp+0x50], 0x06
    CallAt(c, 0x0011D5E0, 0x00550042);  // 0055003D call 0x0011D5E0
    Push(c, c.ebp);  // 00550042 push ebp
    CallAt(c, R32(0x922C44u), 0x00550049);  // 00550043 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00550049 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0055004C lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.edi);  // 00550050 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x00550059);  // 00550054 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00550059 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0055005D push ecx
    c.ecx = c.esp + 0x1Cu;  // 0055005E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011A170, 0x00550067);  // 00550062 call 0x0011A170
    Push(c, c.eax);  // 00550067 push eax
    c.edx = c.esp + 0x18u;  // 00550068 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0055006C push edx
    W32(c.esp + 0x50u, 0x7u);  // 0055006D mov dword ptr [esp+0x50], 0x07
    CallAt(c, 0x0011D8B0, 0x0055007A);  // 00550075 call 0x0011D8B0
    c.ecx = R32(0x921E04u);  // 0055007A mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00550080 add esp, 0x08
    Push(c, c.eax);  // 00550083 push eax
    c.ecx = c.ecx + 0x238u;  // 00550084 add ecx, 0x238
    CallAt(c, 0x00461120, 0x0055008F);  // 0055008A call 0x00461120
    Push(c, c.eax);  // 0055008F push eax
    Push(c, c.ebp);  // 00550090 push ebp
    CallAt(c, R32(0x9225F0u), 0x00550097);  // 00550091 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 00550097 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0055009A lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.edi);  // 0055009E mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x005500A7);  // 005500A2 call 0x0011D640
    Push(c, 0x80246Cu);  // 005500A7 push 0x80246C
    c.ecx = c.esp + 0x20u;  // 005500AC lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005500B5);  // 005500B0 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 005500B5 lea eax, [esp+0x1C]
    W32(c.esp + 0x48u, 0x8u);  // 005500B9 mov dword ptr [esp+0x48], 0x08
    Push(c, c.eax);  // 005500C1 push eax
    Push(c, c.ebp);  // 005500C2 push ebp
    CallAt(c, R32(0x922674u), 0x005500C9);  // 005500C3 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 005500C9 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 005500CC lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.edi);  // 005500D0 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x005500D9);  // 005500D4 call 0x0011D640
    Push(c, 0x7F5C28u);  // 005500D9 push 0x7F5C28
    c.ecx = c.esp + 0x20u;  // 005500DE lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005500E7);  // 005500E2 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005500E7 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83F184u));  // 005500EA movss xmm1, dword ptr [0x0083F184]
    Push(c, 0x0u);  // 005500F2 push 0x00
    c.ecx = c.esp + 0x38u;  // 005500F4 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 005500F8 push ecx
    c.edx = c.esp + 0x30u;  // 005500F9 lea edx, [esp+0x30]
    Push(c, c.edx);  // 005500FD push edx
    c.eax = c.esp + 0x28u;  // 005500FE lea eax, [esp+0x28]
    Push(c, c.eax);  // 00550102 push eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00550103 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00550109 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0055010F movss [esp+0x4C], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00550115 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83F0D8u));  // 0055011B movss xmm0, dword ptr [0x0083F0D8]
    Push(c, c.esi);  // 00550123 push esi
    Push(c, c.ebp);  // 00550124 push ebp
    W32(c.esp + 0x60u, 0x9u);  // 00550125 mov dword ptr [esp+0x60], 0x09
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0055012D movss [esp+0x40], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00550133 movss [esp+0x48], xmm0
    CallAt(c, R32(0x9224F4u), 0x0055013F);  // 00550139 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 0055013F add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 00550142 lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.edi);  // 00550146 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x0055014F);  // 0055014A call 0x0011D640
    c.eax = R32(0x921E04u);  // 0055014F mov eax, [0x00921E04]
    if (c.eax != 0) {  // 00550156 jz 0x0055015D
        c.eax = c.eax + 0x4u;  // 00550158 add eax, 0x04
        goto loc_0055015F;  // 0055015B jmp 0x0055015F
    }
    c.eax = 0u;  // 0055015D xor eax, eax
loc_0055015F:
    c.esi = R32(c.eax);  // 0055015F mov esi, [eax]
    c.ecx = c.esp + 0x1Cu;  // 00550161 lea ecx, [esp+0x1C]
    Push(c, 0x804310u);  // 00550165 push 0x804310
    Push(c, c.ecx);  // 0055016A push ecx
    CallAt(c, 0x0011D890, 0x00550170);  // 0055016B call 0x0011D890
    Push(c, 0x14u);  // 00550170 push 0x14
    c.ebx = c.eax;  // 00550172 mov ebx, eax
    CallAt(c, R32(0x922928u), 0x0055017A);  // 00550174 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0055017A add esp, 0x0C
    if (c.eax != 0) {  // 0055017F jz 0x0055019B
        W32(c.eax, 0x7F4A88u);  // 00550181 mov dword ptr [eax], 0x7F4A88
        W32(c.eax + 0x4u, 0x546D40u);  // 00550187 mov dword ptr [eax+0x04], 0x546D40
        W32(c.eax + 0x8u, c.esi);  // 0055018E mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 00550191 mov [eax+0x0C], ebp
        c.edx = R32(c.ebx);  // 00550194 mov edx, [ebx]
        W32(c.eax + 0x10u, c.edx);  // 00550196 mov [eax+0x10], edx
        goto loc_0055019D;  // 00550199 jmp 0x0055019D
    }
    c.eax = 0u;  // 0055019B xor eax, eax
loc_0055019D:
    Push(c, 0x0u);  // 0055019D push 0x00
    Push(c, c.eax);  // 0055019F push eax
    Push(c, c.esi);  // 005501A0 push esi
    Push(c, 0x0u);  // 005501A1 push 0x00
    Push(c, 0x0u);  // 005501A3 push 0x00
    Push(c, 0x0u);  // 005501A5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005501AD);  // 005501A7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005501AD add esp, 0x18
    Push(c, 0x7F659Cu);  // 005501B0 push 0x7F659C
    c.ecx = c.esp + 0x18u;  // 005501B5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005501BE);  // 005501B9 call 0x0011EB50
    Push(c, 0x8042F8u);  // 005501BE push 0x8042F8
    c.ecx = c.esp + 0x1Cu;  // 005501C3 lea ecx, [esp+0x1C]
    W32(c.esp + 0x4Cu, 0xAu);  // 005501C7 mov dword ptr [esp+0x4C], 0x0A
    CallAt(c, 0x0011EB50, 0x005501D4);  // 005501CF call 0x0011EB50
    Push(c, 0x80434Cu);  // 005501D4 push 0x80434C
    c.ecx = c.esp + 0x20u;  // 005501D9 lea ecx, [esp+0x20]
    W8(c.esp + 0x4Cu, uint8_t(0xBu));  // 005501DD mov byte ptr [esp+0x4C], 0x0B
    CallAt(c, 0x0011EB50, 0x005501E7);  // 005501E2 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 005501E7 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB60u));  // 005501EA movss xmm1, dword ptr [0x0083EB60]
    c.eax = R32(0x921E04u);  // 005501F2 mov eax, [0x00921E04]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005501F7 movss [esp+0x34], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 005501FD movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x7FC6C0u));  // 00550203 movss xmm0, dword ptr [0x007FC6C0]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0055020B movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x8042F4u));  // 00550211 movss xmm0, dword ptr [0x008042F4]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00550219 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x83EC30u));  // 0055021F movss xmm0, dword ptr [0x0083EC30]
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 00550227 movss [esp+0x38], xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0055022D movss [esp+0x30], xmm0
    c.eax = R32(c.eax + 0x968u);  // 00550233 mov eax, [eax+0x968]
    Push(c, c.eax);  // 00550239 push eax
    c.ecx = c.esp + 0x38u;  // 0055023A lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0055023E push ecx
    c.edx = c.esp + 0x30u;  // 0055023F lea edx, [esp+0x30]
    Push(c, c.edx);  // 00550243 push edx
    c.eax = c.esp + 0x20u;  // 00550244 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00550248 push eax
    c.ecx = c.esp + 0x28u;  // 00550249 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0055024D push ecx
    c.edx = c.esp + 0x30u;  // 0055024E lea edx, [esp+0x30]
    Push(c, c.edx);  // 00550252 push edx
    W8(c.esp + 0x60u, uint8_t(0xCu));  // 00550253 mov byte ptr [esp+0x60], 0x0C
    CallAt(c, R32(0x9222FCu), 0x0055025E);  // 00550258 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 0055025E add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 00550261 lea ecx, [esp+0x1C]
    c.ebx = c.eax;  // 00550265 mov ebx, eax
    W8(c.esp + 0x48u, uint8_t(0xBu));  // 00550267 mov byte ptr [esp+0x48], 0x0B
    CallAt(c, 0x0011D640, 0x00550271);  // 0055026C call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00550271 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0xAu));  // 00550275 mov byte ptr [esp+0x48], 0x0A
    CallAt(c, 0x0011D640, 0x0055027F);  // 0055027A call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0055027F lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.edi);  // 00550283 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x0055028C);  // 00550287 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0055028C push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00550291 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0055029A);  // 00550295 call 0x0011EB50
    Push(c, 0x8042D8u);  // 0055029A push 0x8042D8
    c.ecx = c.esp + 0x20u;  // 0055029F lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, 0xDu);  // 005502A3 mov dword ptr [esp+0x4C], 0x0D
    CallAt(c, 0x0011EB50, 0x005502B0);  // 005502AB call 0x0011EB50
    Push(c, 0x0u);  // 005502B0 push 0x00
    Push(c, 0x0u);  // 005502B2 push 0x00
    c.eax = c.esp + 0x20u;  // 005502B4 lea eax, [esp+0x20]
    Push(c, c.eax);  // 005502B8 push eax
    c.ecx = c.esp + 0x28u;  // 005502B9 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005502BD push ecx
    W8(c.esp + 0x58u, uint8_t(0xEu));  // 005502BE mov byte ptr [esp+0x58], 0x0E
    CallAt(c, R32(0x9221D0u), 0x005502C9);  // 005502C3 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005502C9 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 005502CC lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 005502D0 mov [esp+0x10], eax
    W8(c.esp + 0x48u, uint8_t(0xDu));  // 005502D4 mov byte ptr [esp+0x48], 0x0D
    CallAt(c, 0x0011D640, 0x005502DE);  // 005502D9 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005502DE lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.edi);  // 005502E2 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x005502EB);  // 005502E6 call 0x0011D640
    c.edx = c.esp + 0x10u;  // 005502EB lea edx, [esp+0x10]
    Push(c, c.edx);  // 005502EF push edx
    Push(c, c.ebx);  // 005502F0 push ebx
    CallAt(c, R32(0x92287Cu), 0x005502F7);  // 005502F1 call [0x0092287C]
    c.esp = c.esp + 0x8u;  // 005502F7 add esp, 0x08
    Push(c, 0x83AB98u);  // 005502FA push 0x83AB98
    c.ecx = c.esp + 0x20u;  // 005502FF lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00550308);  // 00550303 call 0x0011EB50
    c.eax = c.esp + 0x28u;  // 00550308 lea eax, [esp+0x28]
    Push(c, c.ebx);  // 0055030C push ebx
    Push(c, c.eax);  // 0055030D push eax
    W32(c.esp + 0x50u, 0xFu);  // 0055030E mov dword ptr [esp+0x50], 0x0F
    CallAt(c, R32(0x922B20u), 0x0055031C);  // 00550316 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0055031C mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0055031E mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00550322 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 00550325 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 00550329 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0055032C push 0x00
    c.ecx = c.esp + 0x40u;  // 0055032E lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00550332 push ecx
    c.edx = c.esp + 0x2Cu;  // 00550333 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00550337 push edx
    W32(c.esp + 0x50u, c.eax);  // 00550338 mov [esp+0x50], eax
    CallAt(c, R32(0x9222F0u), 0x00550342);  // 0055033C call [0x009222F0]
    c.esi = c.eax;  // 00550342 mov esi, eax
    c.esp = c.esp + 0x14u;  // 00550344 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00550347 lea ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.esi);  // 0055034B mov [esp+0x18], esi
    W32(c.esp + 0x48u, c.edi);  // 0055034F mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x00550358);  // 00550353 call 0x0011D640
    Push(c, 0x804318u);  // 00550358 push 0x804318
    c.ecx = c.esp + 0x20u;  // 0055035D lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00550366);  // 00550361 call 0x0011EB50
    Push(c, c.ecx);  // 00550366 push ecx
    c.eax = c.esp + 0x20u;  // 00550367 lea eax, [esp+0x20]
    c.ecx = c.esp;  // 0055036B mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0055036D mov [esp+0x18], esp
    Push(c, c.eax);  // 00550371 push eax
    W32(c.esp + 0x50u, 0x10u);  // 00550372 mov dword ptr [esp+0x50], 0x10
    CallAt(c, 0x0011D5E0, 0x0055037F);  // 0055037A call 0x0011D5E0
    Push(c, c.esi);  // 0055037F push esi
    CallAt(c, R32(0x922C44u), 0x00550386);  // 00550380 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00550386 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00550389 lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.edi);  // 0055038D mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x00550396);  // 00550391 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00550396 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0055039A push ecx
    c.ecx = c.esp + 0x1Cu;  // 0055039B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011A170, 0x005503A4);  // 0055039F call 0x0011A170
    Push(c, c.eax);  // 005503A4 push eax
    c.edx = c.esp + 0x18u;  // 005503A5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005503A9 push edx
    W32(c.esp + 0x50u, 0x11u);  // 005503AA mov dword ptr [esp+0x50], 0x11
    CallAt(c, 0x0011D8B0, 0x005503B7);  // 005503B2 call 0x0011D8B0
    c.ecx = R32(0x921E04u);  // 005503B7 mov ecx, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 005503BD add esp, 0x08
    Push(c, c.eax);  // 005503C0 push eax
    c.ecx = c.ecx + 0x238u;  // 005503C1 add ecx, 0x238
    CallAt(c, 0x00461120, 0x005503CC);  // 005503C7 call 0x00461120
    Push(c, c.eax);  // 005503CC push eax
    Push(c, c.esi);  // 005503CD push esi
    CallAt(c, R32(0x9225F0u), 0x005503D4);  // 005503CE call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 005503D4 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 005503D7 lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.edi);  // 005503DB mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x005503E4);  // 005503DF call 0x0011D640
    Push(c, 0x80246Cu);  // 005503E4 push 0x80246C
    c.ecx = c.esp + 0x20u;  // 005503E9 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005503F2);  // 005503ED call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 005503F2 lea eax, [esp+0x1C]
    W32(c.esp + 0x48u, 0x12u);  // 005503F6 mov dword ptr [esp+0x48], 0x12
    Push(c, c.eax);  // 005503FE push eax
    Push(c, c.esi);  // 005503FF push esi
    CallAt(c, R32(0x922674u), 0x00550406);  // 00550400 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 00550406 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00550409 lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.edi);  // 0055040D mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x00550416);  // 00550411 call 0x0011D640
    Push(c, 0x7F5C28u);  // 00550416 push 0x7F5C28
    c.ecx = c.esp + 0x20u;  // 0055041B lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00550424);  // 0055041F call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00550424 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83F184u));  // 00550427 movss xmm1, dword ptr [0x0083F184]
    Push(c, 0x0u);  // 0055042F push 0x00
    c.ecx = c.esp + 0x38u;  // 00550431 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00550435 push ecx
    c.edx = c.esp + 0x30u;  // 00550436 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0055043A push edx
    c.eax = c.esp + 0x28u;  // 0055043B lea eax, [esp+0x28]
    Push(c, c.eax);  // 0055043F push eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00550440 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00550446 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0055044C movss [esp+0x4C], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00550452 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83F0D8u));  // 00550458 movss xmm0, dword ptr [0x0083F0D8]
    Push(c, c.ebx);  // 00550460 push ebx
    Push(c, c.esi);  // 00550461 push esi
    W32(c.esp + 0x60u, 0x13u);  // 00550462 mov dword ptr [esp+0x60], 0x13
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0055046A movss [esp+0x40], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00550470 movss [esp+0x48], xmm0
    CallAt(c, R32(0x9224F4u), 0x0055047C);  // 00550476 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 0055047C add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 0055047F lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.edi);  // 00550483 mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x0055048C);  // 00550487 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0055048C mov eax, [0x00921E04]
    if (c.eax != 0) {  // 00550493 jz 0x0055049A
        c.eax = c.eax + 0x4u;  // 00550495 add eax, 0x04
        goto loc_0055049C;  // 00550498 jmp 0x0055049C
    }
    c.eax = 0u;  // 0055049A xor eax, eax
loc_0055049C:
    c.edi = R32(c.eax);  // 0055049C mov edi, [eax]
    c.ecx = c.esp + 0x24u;  // 0055049E lea ecx, [esp+0x24]
    Push(c, 0x804310u);  // 005504A2 push 0x804310
    Push(c, c.ecx);  // 005504A7 push ecx
    CallAt(c, 0x0011D890, 0x005504AD);  // 005504A8 call 0x0011D890
    Push(c, 0x14u);  // 005504AD push 0x14
    W32(c.esp + 0x28u, c.eax);  // 005504AF mov [esp+0x28], eax
    CallAt(c, R32(0x922928u), 0x005504B9);  // 005504B3 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 005504B9 add esp, 0x0C
    if (c.eax != 0) {  // 005504BE jz 0x005504DE
        c.edx = R32(c.esp + 0x1Cu);  // 005504C0 mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4A88u);  // 005504C4 mov dword ptr [eax], 0x7F4A88
        W32(c.eax + 0x4u, 0x546D40u);  // 005504CA mov dword ptr [eax+0x04], 0x546D40
        W32(c.eax + 0x8u, c.edi);  // 005504D1 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 005504D4 mov [eax+0x0C], esi
        c.ecx = R32(c.edx);  // 005504D7 mov ecx, [edx]
        W32(c.eax + 0x10u, c.ecx);  // 005504D9 mov [eax+0x10], ecx
        goto loc_005504E0;  // 005504DC jmp 0x005504E0
    }
    c.eax = 0u;  // 005504DE xor eax, eax
loc_005504E0:
    Push(c, 0x0u);  // 005504E0 push 0x00
    Push(c, c.eax);  // 005504E2 push eax
    Push(c, c.edi);  // 005504E3 push edi
    Push(c, 0x0u);  // 005504E4 push 0x00
    Push(c, 0x0u);  // 005504E6 push 0x00
    Push(c, 0x0u);  // 005504E8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005504F0);  // 005504EA call [0x0092216C]
    c.edx = R32(c.esp + 0x38u);  // 005504F0 mov edx, [esp+0x38]
    Push(c, c.edx);  // 005504F4 push edx
    CallAt(c, R32(0x922880u), 0x005504FB);  // 005504F5 call [0x00922880]
    Push(c, 0x40000000u);  // 005504FB push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00550505);  // 00550500 call 0x0011E4F0
    Push(c, c.ebx);  // 00550505 push ebx
    CallAt(c, R32(0x922880u), 0x0055050C);  // 00550506 call [0x00922880]
    c.esp = c.esp + 0x24u;  // 0055050C add esp, 0x24
    c.eax = 0x485DE552u;  // 0055050F mov eax, 0x485DE552
    Push(c, c.eax);  // 00550514 push eax
    Push(c, c.ecx);  // 00550515 push ecx
    c.eax = c.esp;  // 00550516 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00550518 mov [esp+0x28], esp
    W32(c.eax, c.ebx);  // 0055051C mov [eax], ebx
    CallAt(c, 0x0011E570, 0x00550523);  // 0055051E call 0x0011E570
    Push(c, c.ebp);  // 00550523 push ebp
    CallAt(c, R32(0x922540u), 0x0055052A);  // 00550524 call [0x00922540]
    Push(c, c.esi);  // 0055052A push esi
    CallAt(c, R32(0x922540u), 0x00550531);  // 0055052B call [0x00922540]
    c.eax = R32(0x921E04u);  // 00550531 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x968u);  // 00550536 mov ecx, [eax+0x968]
    Push(c, c.ecx);  // 0055053C push ecx
    CallAt(c, R32(0x9224A8u), 0x00550543);  // 0055053D call [0x009224A8]
    c.ecx = R32(c.esp + 0x54u);  // 00550543 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x14u;  // 00550547 add esp, 0x14
    c.edi = Pop(c);  // 0055054A pop edi
    c.esi = Pop(c);  // 0055054B pop esi
    c.ebp = Pop(c);  // 0055054C pop ebp
    W32(c.fs_base, c.ecx);  // 0055054D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00550554 pop ebx
    c.esp = c.esp + 0x3Cu;  // 00550555 add esp, 0x3C
    return Ret(c);  // 00550558 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00534520) { decomp::BroLvl_kassrine_GetEntArray_EndOn_sniper_position(ctx); }
DECOMP_FUNC(00540090) { decomp::BroLvl_kasserine_Ev02RoofBaddieCheckers(ctx); }
DECOMP_FUNC(005405D0) { decomp::BroLvl_kasserine_Ev02SeekPlayer(ctx); }
DECOMP_FUNC(00542BC0) { decomp::BroLvl_kassrine_GetEntArray_ForceSpawn_pvt_bloomfield_for_ev06(ctx); }
DECOMP_FUNC(005490A0) { decomp::BroLvl_kassrine_Delete_GetEntArray_pvt_bloomfield(ctx); }
DECOMP_FUNC(0054FE50) { decomp::BroLvl_kasserine_Ev04TrucksBoneOut(ctx); }
