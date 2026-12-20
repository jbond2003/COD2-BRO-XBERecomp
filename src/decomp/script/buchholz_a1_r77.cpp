// script / BUCHHOLZ mission section, agent 1 round 77: buchholz level script functions (one per code shape; the functions of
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

// BroLvl_buchholz_SetCharacterModels_WaitFrames_760540 (00760540): the texts buchholz_Characters, c_delaneur2_lod2, c_schmiteur3_lod2, c_kellyeur2_lod2, c_brookeur2_lod2, buchholz_Cutscene; calls ScriptString_FromText, ScriptString_Release, Scr_WaitFrames; the script interface's 0x922494, 0x922548, 0x9224A4; an SEH frame
void BroLvl_buchholz_SetCharacterModels_WaitFrames_760540(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00760540 push 0xFFFFFFFF
    Push(c, 0x367A32u);  // 00760542 push 0x367A32
    c.eax = R32(c.fs_base);  // 00760547 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076054D push eax
    W32(c.fs_base, c.esp);  // 0076054E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00760555 sub esp, 0x08
    Push(c, c.esi);  // 00760558 push esi
    Push(c, c.edi);  // 00760559 push edi
    Push(c, 0x8206A8u);  // 0076055A push 0x8206A8
    c.ecx = c.esp + 0xCu;  // 0076055F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00760568);  // 00760563 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00760568 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0076056C push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 0076056D mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x922494u), 0x0076057B);  // 00760575 call [0x00922494]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0076057B or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 0076057E add esp, 0x04
    c.ecx = c.esp + 0x8u;  // 00760581 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00760585 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 00760587 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00760590);  // 0076058B call 0x0011D640
    Push(c, 0x820694u);  // 00760590 push 0x820694
    c.ecx = c.esp + 0xCu;  // 00760595 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0076059E);  // 00760599 call 0x0011EB50
    c.ecx = R32(0x922078u);  // 0076059E mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x870u);  // 007605A4 mov eax, [ecx+0x870]
    Push(c, c.esi);  // 007605AA push esi
    c.edx = c.esp + 0xCu;  // 007605AB lea edx, [esp+0x0C]
    Push(c, c.edx);  // 007605AF push edx
    Push(c, c.eax);  // 007605B0 push eax
    W32(c.esp + 0x24u, 0x1u);  // 007605B1 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x922548u), 0x007605BF);  // 007605B9 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 007605BF add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 007605C2 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 007605C6 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x007605CF);  // 007605CA call 0x0011D640
    Push(c, 0x820680u);  // 007605CF push 0x820680
    c.ecx = c.esp + 0xCu;  // 007605D4 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007605DD);  // 007605D8 call 0x0011EB50
    c.eax = R32(0x922078u);  // 007605DD mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x8D0u);  // 007605E2 mov eax, [eax+0x8D0]
    Push(c, c.esi);  // 007605E8 push esi
    c.ecx = c.esp + 0xCu;  // 007605E9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 007605ED push ecx
    Push(c, c.eax);  // 007605EE push eax
    W32(c.esp + 0x24u, 0x2u);  // 007605EF mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x922548u), 0x007605FD);  // 007605F7 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 007605FD add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00760600 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 00760604 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0076060D);  // 00760608 call 0x0011D640
    Push(c, 0x82066Cu);  // 0076060D push 0x82066C
    c.ecx = c.esp + 0xCu;  // 00760612 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0076061B);  // 00760616 call 0x0011EB50
    c.edx = R32(0x922078u);  // 0076061B mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x868u);  // 00760621 mov eax, [edx+0x868]
    Push(c, c.esi);  // 00760627 push esi
    c.ecx = c.esp + 0xCu;  // 00760628 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0076062C push ecx
    Push(c, c.eax);  // 0076062D push eax
    W32(c.esp + 0x24u, 0x3u);  // 0076062E mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x922548u), 0x0076063C);  // 00760636 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0076063C add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 0076063F lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 00760643 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0076064C);  // 00760647 call 0x0011D640
    Push(c, 0x820658u);  // 0076064C push 0x820658
    c.ecx = c.esp + 0xCu;  // 00760651 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0076065A);  // 00760655 call 0x0011EB50
    c.edx = R32(0x922078u);  // 0076065A mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x874u);  // 00760660 mov eax, [edx+0x874]
    Push(c, c.esi);  // 00760666 push esi
    c.ecx = c.esp + 0xCu;  // 00760667 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0076066B push ecx
    Push(c, c.eax);  // 0076066C push eax
    W32(c.esp + 0x24u, 0x4u);  // 0076066D mov dword ptr [esp+0x24], 0x04
    CallAt(c, R32(0x922548u), 0x0076067B);  // 00760675 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0076067B add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 0076067E lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 00760682 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0076068B);  // 00760686 call 0x0011D640
    Push(c, 0x0u);  // 0076068B push 0x00
    CallAt(c, 0x0011E540, 0x00760692);  // 0076068D call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00760692 add esp, 0x04
    Push(c, 0x820644u);  // 00760695 push 0x820644
    c.ecx = c.esp + 0x10u;  // 0076069A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007606A3);  // 0076069E call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 007606A3 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 007606A7 push edx
    W32(c.esp + 0x1Cu, 0x5u);  // 007606A8 mov dword ptr [esp+0x1C], 0x05
    CallAt(c, R32(0x922494u), 0x007606B6);  // 007606B0 call [0x00922494]
    Push(c, 0xBF800000u);  // 007606B6 push 0xBF800000
    Push(c, c.eax);  // 007606BB push eax
    CallAt(c, R32(0x9224A4u), 0x007606C2);  // 007606BC call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 007606C2 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 007606C5 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.edi);  // 007606C9 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x007606D2);  // 007606CD call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 007606D2 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 007606D6 pop edi
    c.esi = Pop(c);  // 007606D7 pop esi
    W32(c.fs_base, c.ecx);  // 007606D8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 007606DF add esp, 0x14
    return Ret(c);  // 007606E2 ret
}

// BroLvl_buchholz_WaitNotify_764FA0 (00764FA0): the texts Door_Kick_wood, rotatedone; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName; the script interface's 0x922214, 0x922574, 0x9227B0, 0x922234, 0x9221DC, 0x9221A4; an SEH frame
void BroLvl_buchholz_WaitNotify_764FA0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00764FA0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00764FA6 push 0xFFFFFFFF
    Push(c, 0x367D00u);  // 00764FA8 push 0x367D00
    Push(c, c.eax);  // 00764FAD push eax
    W32(c.fs_base, c.esp);  // 00764FAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00764FB5 sub esp, 0x08
    Push(c, c.esi);  // 00764FB8 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 00764FB9 mov esi, [esp+0x1C]
    Push(c, c.esi);  // 00764FBD push esi
    CallAt(c, R32(0x922214u), 0x00764FC4);  // 00764FBE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00764FC4 add esp, 0x04
    if (c.eax == 0) goto loc_007650B7;  // 00764FC9 jz 0x007650B7
    Push(c, c.esi);  // 00764FCF push esi
    CallAt(c, R32(0x922574u), 0x00764FD6);  // 00764FD0 call [0x00922574]
    c.ecx = R32(c.esp + 0x2Cu);  // 00764FD6 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 00764FDA add esp, 0x04
    W32(c.esp + 0x4u, c.ecx);  // 00764FDD mov [esp+0x04], ecx
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 00764FE1 movss xmm0, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00764FEE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00764FF2 jnp 0x0076501E
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00764FF4 fild [esp+0x20]
        c.eax = R32(c.esp + 0x24u);  // 00764FF8 mov eax, [esp+0x24]
        W32(c.esp + 0x8u, c.ecx);  // 00764FFC mov [esp+0x08], ecx
        Push(c, 0x0u);  // 00765000 push 0x00
        { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00765002 fmul [esp+0x0C]
        Push(c, 0x0u);  // 00765006 push 0x00
        Push(c, c.eax);  // 00765008 push eax
        FstpF(c, c.esp + 0x14u);  // 00765009 fstp [esp+0x14]
        c.ecx = R32(c.esp + 0x14u);  // 0076500D mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 00765011 push ecx
        Push(c, c.esi);  // 00765012 push esi
        CallAt(c, R32(0x9227B0u), 0x00765019);  // 00765013 call [0x009227B0]
        c.esp = c.esp + 0x14u;  // 00765019 add esp, 0x14
        goto loc_00765051;  // 0076501C jmp 0x00765051
    }
    Push(c, 0x78u);  // 0076501E push 0x78
    Push(c, 0x5Au);  // 00765020 push 0x5A
    CallAt(c, R32(0x922234u), 0x00765028);  // 00765022 call [0x00922234]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esp + 0x28u)));  // 00765028 imul eax, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 0076502D mov edx, [esp+0x2C]
    W32(c.esp + 0x10u, c.eax);  // 00765031 mov [esp+0x10], eax
    Push(c, 0x0u);  // 00765035 push 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00765037 fild [esp+0x14]
    Push(c, 0x0u);  // 0076503B push 0x00
    Push(c, c.edx);  // 0076503D push edx
    FstpF(c, c.esp + 0x1Cu);  // 0076503E fstp [esp+0x1C]
    c.eax = R32(c.esp + 0x1Cu);  // 00765042 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 00765046 push eax
    Push(c, c.esi);  // 00765047 push esi
    CallAt(c, R32(0x9227B0u), 0x0076504E);  // 00765048 call [0x009227B0]
    c.esp = c.esp + 0x1Cu;  // 0076504E add esp, 0x1C
loc_00765051:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x2Cu)));  // 00765051 mov al, byte ptr [esp+0x2C]
    if ((c.eax & 0xFF) != 0) {  // 00765057 jz 0x00765095
        Push(c, 0x7F62BCu);  // 00765059 push 0x7F62BC
        c.ecx = c.esp + 0x8u;  // 0076505E lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00765067);  // 00765062 call 0x0011EB50
        Push(c, 0x0u);  // 00765067 push 0x00
        Push(c, 0x0u);  // 00765069 push 0x00
        Push(c, 0x0u);  // 0076506B push 0x00
        c.ecx = c.esp + 0x10u;  // 0076506D lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00765071 push ecx
        Push(c, c.esi);  // 00765072 push esi
        W32(c.esp + 0x28u, 0x0u);  // 00765073 mov dword ptr [esp+0x28], 0x00
        CallAt(c, R32(0x9221DCu), 0x00765081);  // 0076507B call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 00765081 add esp, 0x14
        c.ecx = c.esp + 0x4u;  // 00765084 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00765088 mov dword ptr [esp+0x14], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00765095);  // 00765090 call 0x0011D640
    }
    Push(c, 0x83ABC8u);  // 00765095 push 0x83ABC8
    Push(c, c.ecx);  // 0076509A push ecx
    c.eax = c.esp;  // 0076509B mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0076509D mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 007650A1 mov [eax], esi
    CallAt(c, 0x0011E750, 0x007650A8);  // 007650A3 call 0x0011E750
    Push(c, 0xE3C64F9Bu);  // 007650A8 push 0xE3C64F9B
    Push(c, c.esi);  // 007650AD push esi
    CallAt(c, R32(0x9221A4u), 0x007650B4);  // 007650AE call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 007650B4 add esp, 0x10
loc_007650B7:
    c.ecx = R32(c.esp + 0xCu);  // 007650B7 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 007650BB mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007650C2 pop esi
    c.esp = c.esp + 0x14u;  // 007650C3 add esp, 0x14
    return Ret(c);  // 007650C6 ret
}

// BroLvl_buchholz_WaitLoop_767590 (00767590): calls ScrThread_StartFunctor170, Scr_Wait; the script interface's 0x922188, 0x922B20, 0x922268, 0x922890, 0x922570; a loop
void BroLvl_buchholz_WaitLoop_767590(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x30u;  // 00767590 sub esp, 0x30
    Push(c, c.esi);  // 00767593 push esi
    c.esi = R32(c.esp + 0x38u);  // 00767594 mov esi, [esp+0x38]
    Push(c, c.ecx);  // 00767598 push ecx
    c.eax = c.esp;  // 00767599 mov eax, esp
    W32(c.eax, c.esi);  // 0076759B mov [eax], esi
    Push(c, 0x7640B0u);  // 0076759D push 0x7640B0
    c.eax = 0x6730AE8u;  // 007675A2 mov eax, 0x6730AE8
    Push(c, c.eax);  // 007675A7 push eax
    Push(c, c.ecx);  // 007675A8 push ecx
    c.eax = c.esp;  // 007675A9 mov eax, esp
    Push(c, 0x0u);  // 007675AB push 0x00
    Push(c, 0x0u);  // 007675AD push 0x00
    Push(c, 0x0u);  // 007675AF push 0x00
    W32(c.eax, c.esi);  // 007675B1 mov [eax], esi
    CallAt(c, 0x0011A960, 0x007675B8);  // 007675B3 call 0x0011A960
    Push(c, 0x6730AE8u);  // 007675B8 push 0x6730AE8
    Push(c, c.esi);  // 007675BD push esi
    CallAt(c, R32(0x922188u), 0x007675C4);  // 007675BE call [0x00922188]
    c.eax = c.esp + 0x40u;  // 007675C4 lea eax, [esp+0x40]
    Push(c, c.esi);  // 007675C8 push esi
    Push(c, c.eax);  // 007675C9 push eax
    CallAt(c, R32(0x922B20u), 0x007675D0);  // 007675CA call [0x00922B20]
    c.ecx = R32(c.eax);  // 007675D0 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 007675D2 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 007675D6 mov edx, [eax+0x04]
    c.ecx = R32(0x922078u);  // 007675D9 mov ecx, [0x00922078]
    W32(c.esp + 0x34u, c.edx);  // 007675DF mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 007675E3 mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.eax);  // 007675E6 mov [esp+0x38], eax
    c.edx = R32(c.ecx + 0x6ECu);  // 007675EA mov edx, [ecx+0x6EC]
    Push(c, c.edx);  // 007675F0 push edx
    c.eax = c.esp + 0x58u;  // 007675F1 lea eax, [esp+0x58]
    Push(c, c.eax);  // 007675F5 push eax
    CallAt(c, R32(0x922B20u), 0x007675FC);  // 007675F6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 007675FC mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 007675FE mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 00767602 mov edx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 00767605 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 00767609 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 0076760C lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00767610 push ecx
    c.edx = c.esp + 0x48u;  // 00767611 lea edx, [esp+0x48]
    Push(c, c.edx);  // 00767615 push edx
    W32(c.esp + 0x54u, c.eax);  // 00767616 mov [esp+0x54], eax
    CallAt(c, R32(0x922268u), 0x00767620);  // 0076761A call [0x00922268]
    x87_push(c, double(F(0x83ECC8u)));  // 00767620 fld [0x0083ECC8]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00767626 fxch st1
    c.esp = c.esp + 0x3Cu;  // 00767628 add esp, 0x3C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0076762B fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0076762D fstp st0
    if (!(da > db)) goto loc_007676A8;  // 0076762F jbe 0x007676A8
loc_00767631:
    Push(c, 0x3F000000u);  // 00767631 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0076763B);  // 00767636 call 0x0011E4F0
    c.eax = c.esp + 0x20u;  // 0076763B lea eax, [esp+0x20]
    Push(c, c.esi);  // 0076763F push esi
    Push(c, c.eax);  // 00767640 push eax
    CallAt(c, R32(0x922B20u), 0x00767647);  // 00767641 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00767647 mov ecx, [eax]
    W32(c.esp + 0x10u, c.ecx);  // 00767649 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x4u);  // 0076764D mov edx, [eax+0x04]
    c.ecx = R32(0x922078u);  // 00767650 mov ecx, [0x00922078]
    W32(c.esp + 0x14u, c.edx);  // 00767656 mov [esp+0x14], edx
    c.eax = R32(c.eax + 0x8u);  // 0076765A mov eax, [eax+0x08]
    W32(c.esp + 0x18u, c.eax);  // 0076765D mov [esp+0x18], eax
    c.edx = R32(c.ecx + 0x6ECu);  // 00767661 mov edx, [ecx+0x6EC]
    Push(c, c.edx);  // 00767667 push edx
    c.eax = c.esp + 0x38u;  // 00767668 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0076766C push eax
    CallAt(c, R32(0x922B20u), 0x00767673);  // 0076766D call [0x00922B20]
    c.ecx = R32(c.eax);  // 00767673 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 00767675 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00767679 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 0076767C mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 00767680 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x18u;  // 00767683 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00767687 push ecx
    c.edx = c.esp + 0x28u;  // 00767688 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0076768C push edx
    W32(c.esp + 0x34u, c.eax);  // 0076768D mov [esp+0x34], eax
    CallAt(c, R32(0x922268u), 0x00767697);  // 00767691 call [0x00922268]
    x87_push(c, double(F(0x83ECC8u)));  // 00767697 fld [0x0083ECC8]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0076769D fxch st1
    c.esp = c.esp + 0x1Cu;  // 0076769F add esp, 0x1C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 007676A2 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 007676A4 fstp st0
    if (da > db) goto loc_00767631;  // 007676A6 jnbe 0x00767631
loc_007676A8:
    Push(c, 0x40400000u);  // 007676A8 push 0x40400000
    Push(c, 0x0u);  // 007676AD push 0x00
    Push(c, c.esi);  // 007676AF push esi
    CallAt(c, R32(0x922890u), 0x007676B6);  // 007676B0 call [0x00922890]
    Push(c, c.esi);  // 007676B6 push esi
    CallAt(c, R32(0x922570u), 0x007676BD);  // 007676B7 call [0x00922570]
    c.esp = c.esp + 0x10u;  // 007676BD add esp, 0x10
    c.esi = Pop(c);  // 007676C0 pop esi
    c.esp = c.esp + 0x30u;  // 007676C1 add esp, 0x30
    return Ret(c);  // 007676C4 ret
}

// BroLvl_buchholz_RunOn_76CDD0 (0076CDD0): the texts ev5_gas_man_cover; calls Scr_WaitTillArgs, ScriptString_FromText, BroLvl_buchholz_GetNodeByTargetname, BroLvl_buchholz_SetSightFlagsAndFloat18; the script interface's 0x9221A4, 0x922928, 0x92216C, 0x92250C, 0x922540, 0x922E0C, 0x922D14, 0x922DF4
void BroLvl_buchholz_RunOn_76CDD0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x922078u);  // 0076CDD0 mov eax, [0x00922078]
    W8(c.eax + 0x908u, uint8_t(0x0u));  // 0076CDD5 mov byte ptr [eax+0x908], 0x00
    c.eax = R32(0x922078u);  // 0076CDDC mov eax, [0x00922078]
    c.esp = c.esp - 0x8u;  // 0076CDE1 sub esp, 0x08
    ua = c.eax;
    Push(c, c.esi);  // 0076CDE6 push esi
    if (ua != 0) {  // 0076CDE7 jz 0x0076CDEE
        c.eax = c.eax + 0x4u;  // 0076CDE9 add eax, 0x04
        goto loc_0076CDF0;  // 0076CDEC jmp 0x0076CDF0
    }
    c.eax = 0u;  // 0076CDEE xor eax, eax
loc_0076CDF0:
    c.eax = R32(c.eax);  // 0076CDF0 mov eax, [eax]
    Push(c, 0x57535F7Du);  // 0076CDF2 push 0x57535F7D
    Push(c, c.eax);  // 0076CDF7 push eax
    CallAt(c, R32(0x9221A4u), 0x0076CDFE);  // 0076CDF8 call [0x009221A4]
    c.eax = R32(0x922078u);  // 0076CDFE mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 0076CE03 add esp, 0x08
    if (c.eax != 0) {  // 0076CE08 jz 0x0076CE0F
        c.eax = c.eax + 0x4u;  // 0076CE0A add eax, 0x04
        goto loc_0076CE11;  // 0076CE0D jmp 0x0076CE11
    }
    c.eax = 0u;  // 0076CE0F xor eax, eax
loc_0076CE11:
    c.esi = R32(c.eax);  // 0076CE11 mov esi, [eax]
    Push(c, 0xCu);  // 0076CE13 push 0x0C
    CallAt(c, R32(0x922928u), 0x0076CE1B);  // 0076CE15 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0076CE1B add esp, 0x04
    if (c.eax != 0) {  // 0076CE20 jz 0x0076CE34
        W32(c.eax, 0x7F5BA0u);  // 0076CE22 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x769530u);  // 0076CE28 mov dword ptr [eax+0x04], 0x769530
        W32(c.eax + 0x8u, c.esi);  // 0076CE2F mov [eax+0x08], esi
        goto loc_0076CE36;  // 0076CE32 jmp 0x0076CE36
    }
    c.eax = 0u;  // 0076CE34 xor eax, eax
loc_0076CE36:
    Push(c, 0x0u);  // 0076CE36 push 0x00
    Push(c, c.eax);  // 0076CE38 push eax
    Push(c, c.esi);  // 0076CE39 push esi
    Push(c, 0x0u);  // 0076CE3A push 0x00
    Push(c, 0x0u);  // 0076CE3C push 0x00
    Push(c, 0x0u);  // 0076CE3E push 0x00
    CallAt(c, R32(0x92216Cu), 0x0076CE46);  // 0076CE40 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0076CE46 add esp, 0x14
    c.eax = c.esp;  // 0076CE49 mov eax, esp
    W32(c.eax, 0x0u);  // 0076CE4B mov dword ptr [eax], 0x00
    W32(c.esp + 0x8u, c.esp);  // 0076CE51 mov [esp+0x08], esp
    Push(c, c.ecx);  // 0076CE55 push ecx
    c.eax = c.esp;  // 0076CE56 mov eax, esp
    W32(c.eax, 0x0u);  // 0076CE58 mov dword ptr [eax], 0x00
    W32(c.esp + 0xCu, c.esp);  // 0076CE5E mov [esp+0x0C], esp
    c.eax = 0x9A6E33FEu;  // 0076CE62 mov eax, 0x9A6E33FE
    Push(c, c.eax);  // 0076CE67 push eax
    c.ecx = 0xCE00786Eu;  // 0076CE68 mov ecx, 0xCE00786E
    Push(c, c.ecx);  // 0076CE6D push ecx
    Push(c, c.ecx);  // 0076CE6E push ecx
    c.ecx = R32(0x922078u);  // 0076CE6F mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x900u);  // 0076CE75 mov edx, [ecx+0x900]
    c.eax = c.esp;  // 0076CE7B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0076CE7D mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0076CE81 mov [eax], edx
    CallAt(c, 0x0011E650, 0x0076CE88);  // 0076CE83 call 0x0011E650
    c.eax = R32(0x922078u);  // 0076CE88 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x904u);  // 0076CE8D mov eax, [eax+0x904]
    Push(c, c.eax);  // 0076CE93 push eax
    CallAt(c, R32(0x92250Cu), 0x0076CE9A);  // 0076CE94 call [0x0092250C]
    c.ecx = R32(0x922078u);  // 0076CE9A mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x904u);  // 0076CEA0 mov eax, [ecx+0x904]
    Push(c, c.eax);  // 0076CEA6 push eax
    CallAt(c, R32(0x922540u), 0x0076CEAD);  // 0076CEA7 call [0x00922540]
    c.edx = R32(0x922078u);  // 0076CEAD mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x900u);  // 0076CEB3 mov eax, [edx+0x900]
    Push(c, 0x0u);  // 0076CEB9 push 0x00
    Push(c, c.eax);  // 0076CEBB push eax
    CallAt(c, R32(0x922E0Cu), 0x0076CEC2);  // 0076CEBC call [0x00922E0C]
    c.ecx = R32(0x922078u);  // 0076CEC2 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x900u);  // 0076CEC8 mov edx, [ecx+0x900]
    Push(c, 0x0u);  // 0076CECE push 0x00
    Push(c, c.edx);  // 0076CED0 push edx
    CallAt(c, R32(0x922D14u), 0x0076CED7);  // 0076CED1 call [0x00922D14]
    c.eax = R32(0x922078u);  // 0076CED7 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x900u);  // 0076CEDC mov ecx, [eax+0x900]
    Push(c, 0x41200000u);  // 0076CEE2 push 0x41200000
    Push(c, c.ecx);  // 0076CEE7 push ecx
    CallAt(c, R32(0x922DF4u), 0x0076CEEE);  // 0076CEE8 call [0x00922DF4]
    c.esp = c.esp + 0x30u;  // 0076CEEE add esp, 0x30
    c.ecx = c.esp;  // 0076CEF1 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0076CEF3 mov [esp+0x08], esp
    Push(c, 0x820D18u);  // 0076CEF7 push 0x820D18
    CallAt(c, 0x0011EB50, 0x0076CF01);  // 0076CEFC call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 0076CF01 lea edx, [esp+0x08]
    Push(c, c.edx);  // 0076CF05 push edx
    CallAt(c, 0x00764EB0, 0x0076CF0B);  // 0076CF06 call 0x00764EB0
    c.eax = R32(c.eax);  // 0076CF0B mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 0076CF0D add esp, 0x08
    Push(c, c.eax);  // 0076CF10 push eax
    Push(c, c.ecx);  // 0076CF11 push ecx
    c.ecx = R32(0x922078u);  // 0076CF12 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x900u);  // 0076CF18 mov edx, [ecx+0x900]
    c.eax = c.esp;  // 0076CF1E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0076CF20 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 0076CF24 mov [eax], edx
    CallAt(c, 0x00766BA0, 0x0076CF2B);  // 0076CF26 call 0x00766BA0
    c.esp = c.esp + 0x8u;  // 0076CF2B add esp, 0x08
    c.esi = Pop(c);  // 0076CF2E pop esi
    c.esp = c.esp + 0x8u;  // 0076CF2F add esp, 0x08
    return Ret(c);  // 0076CF32 ret
}

// BroLvl_buchholz_BroScr_PanzerIVSetup_BUCHHOLZ_RunOn_76CFC0 (0076CFC0): the texts panzerIV; calls ScriptString_FromText, ScriptString_Release, BroLvl_buchholz_PanzerIVDeath; the script interface's 0x9225F0, 0x92222C, 0x922B94, 0x922928, 0x92216C; an SEH frame
void BroLvl_buchholz_BroScr_PanzerIVSetup_BUCHHOLZ_RunOn_76CFC0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0076CFC0 push 0xFFFFFFFF
    Push(c, 0x36845Fu);  // 0076CFC2 push 0x36845F
    c.eax = R32(c.fs_base);  // 0076CFC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076CFCD push eax
    W32(c.fs_base, c.esp);  // 0076CFCE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0076CFD5 push ecx
    Push(c, c.esi);  // 0076CFD6 push esi
    Push(c, 0x7F499Cu);  // 0076CFD7 push 0x7F499C
    c.ecx = c.esp + 0x8u;  // 0076CFDC lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0076CFE5);  // 0076CFE0 call 0x0011EB50
    c.esi = R32(c.esp + 0x18u);  // 0076CFE5 mov esi, [esp+0x18]
    c.eax = c.esp + 0x4u;  // 0076CFE9 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0076CFED push eax
    Push(c, c.esi);  // 0076CFEE push esi
    W32(c.esp + 0x18u, 0x0u);  // 0076CFEF mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x9225F0u), 0x0076CFFD);  // 0076CFF7 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0076CFFD add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 0076D000 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0076D004 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076D011);  // 0076D00C call 0x0011D640
    Push(c, 0x7D0u);  // 0076D011 push 0x7D0
    CallAt(c, R32(0x92222Cu), 0x0076D01C);  // 0076D016 call [0x0092222C]
    c.eax = c.eax + 0x1F4u;  // 0076D01C add eax, 0x1F4
    Push(c, c.eax);  // 0076D021 push eax
    Push(c, c.esi);  // 0076D022 push esi
    CallAt(c, R32(0x922B94u), 0x0076D029);  // 0076D023 call [0x00922B94]
    Push(c, 0xCu);  // 0076D029 push 0x0C
    CallAt(c, R32(0x922928u), 0x0076D031);  // 0076D02B call [0x00922928]
    c.esp = c.esp + 0x10u;  // 0076D031 add esp, 0x10
    if (c.eax != 0) {  // 0076D036 jz 0x0076D04A
        W32(c.eax, 0x7F5BA0u);  // 0076D038 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x14D0A0u);  // 0076D03E mov dword ptr [eax+0x04], 0x14D0A0
        W32(c.eax + 0x8u, c.esi);  // 0076D045 mov [eax+0x08], esi
        goto loc_0076D04C;  // 0076D048 jmp 0x0076D04C
    }
    c.eax = 0u;  // 0076D04A xor eax, eax
loc_0076D04C:
    Push(c, 0x0u);  // 0076D04C push 0x00
    Push(c, c.eax);  // 0076D04E push eax
    Push(c, c.esi);  // 0076D04F push esi
    Push(c, 0x0u);  // 0076D050 push 0x00
    Push(c, 0x0u);  // 0076D052 push 0x00
    Push(c, 0x0u);  // 0076D054 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0076D05C);  // 0076D056 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0076D05C add esp, 0x14
    c.eax = c.esp;  // 0076D05F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0076D061 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0076D065 mov [eax], esi
    CallAt(c, 0x0076A040, 0x0076D06C);  // 0076D067 call 0x0076A040
    Push(c, 0xCu);  // 0076D06C push 0x0C
    CallAt(c, R32(0x922928u), 0x0076D074);  // 0076D06E call [0x00922928]
    c.esp = c.esp + 0x8u;  // 0076D074 add esp, 0x08
    if (c.eax != 0) {  // 0076D079 jz 0x0076D08D
        W32(c.eax, 0x7F5BA0u);  // 0076D07B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x764DE0u);  // 0076D081 mov dword ptr [eax+0x04], 0x764DE0
        W32(c.eax + 0x8u, c.esi);  // 0076D088 mov [eax+0x08], esi
        goto loc_0076D08F;  // 0076D08B jmp 0x0076D08F
    }
    c.eax = 0u;  // 0076D08D xor eax, eax
loc_0076D08F:
    Push(c, 0x0u);  // 0076D08F push 0x00
    Push(c, c.eax);  // 0076D091 push eax
    Push(c, c.esi);  // 0076D092 push esi
    Push(c, 0x0u);  // 0076D093 push 0x00
    Push(c, 0x0u);  // 0076D095 push 0x00
    Push(c, 0x0u);  // 0076D097 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0076D09F);  // 0076D099 call [0x0092216C]
    Push(c, 0x10u);  // 0076D09F push 0x10
    CallAt(c, R32(0x922928u), 0x0076D0A7);  // 0076D0A1 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0076D0A7 add esp, 0x1C
    if (c.eax != 0) {  // 0076D0AC jz 0x0076D0C7
        W32(c.eax, 0x7F4A1Cu);  // 0076D0AE mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x134A90u);  // 0076D0B4 mov dword ptr [eax+0x04], 0x134A90
        W32(c.eax + 0x8u, c.esi);  // 0076D0BB mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1u);  // 0076D0BE mov dword ptr [eax+0x0C], 0x01
        goto loc_0076D0C9;  // 0076D0C5 jmp 0x0076D0C9
    }
    c.eax = 0u;  // 0076D0C7 xor eax, eax
loc_0076D0C9:
    Push(c, 0x0u);  // 0076D0C9 push 0x00
    Push(c, c.eax);  // 0076D0CB push eax
    Push(c, c.esi);  // 0076D0CC push esi
    Push(c, 0x0u);  // 0076D0CD push 0x00
    Push(c, 0x0u);  // 0076D0CF push 0x00
    Push(c, 0x0u);  // 0076D0D1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0076D0D9);  // 0076D0D3 call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 0076D0D9 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 0076D0DD add esp, 0x18
    W32(c.fs_base, c.ecx);  // 0076D0E0 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0076D0E7 pop esi
    c.esp = c.esp + 0x10u;  // 0076D0E8 add esp, 0x10
    return Ret(c);  // 0076D0EB ret
}

// BroLvl_buchholz_WaitLoop_76ED60 (0076ED60): calls Scr_AddThreadImport, Scr_Wait, ScrField_5E241A2A_IsDefined_BUCHHOLZ, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, BroLvl_buchholz_EndOnHasWeapon, ScriptKeyTable_Find, KeyTable_Set; a loop
void BroLvl_buchholz_WaitLoop_76ED60(X86Context& c) {
    Push(c, c.ebx);  // 0076ED60 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0076ED61 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 0076ED65 push esi
    Push(c, c.edi);  // 0076ED66 push edi
    Push(c, c.ecx);  // 0076ED67 push ecx
    c.eax = c.esp;  // 0076ED68 mov eax, esp
    Push(c, 0x764A50u);  // 0076ED6A push 0x764A50
    Push(c, 0x0u);  // 0076ED6F push 0x00
    Push(c, 0x0u);  // 0076ED71 push 0x00
    Push(c, 0x0u);  // 0076ED73 push 0x00
    Push(c, 0x0u);  // 0076ED75 push 0x00
    W32(c.eax, c.ebx);  // 0076ED77 mov [eax], ebx
    CallAt(c, 0x0011A910, 0x0076ED7E);  // 0076ED79 call 0x0011A910
    Push(c, 0x3DCCCCCDu);  // 0076ED7E push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0076ED88);  // 0076ED83 call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 0076ED88 add esp, 0x18
    c.eax = c.esp;  // 0076ED8B mov eax, esp
    c.esi = c.esp + 0x14u;  // 0076ED8D lea esi, [esp+0x14]
    W32(c.eax, c.ebx);  // 0076ED91 mov [eax], ebx
    CallAt(c, 0x0076DB80, 0x0076ED98);  // 0076ED93 call 0x0076DB80
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0076ED98 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0076ED9A add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_0076EE1C;  // 0076ED9F jz 0x0076EE1C
    c.esi = 0u;  // 0076EDA1 xor esi, esi
loc_0076EDA3:
    Push(c, c.ebx);  // 0076EDA3 push ebx
    CallAt(c, 0x0011DB20, 0x0076EDA9);  // 0076EDA4 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0076EDA9 add esp, 0x04
    if (c.eax == 0) {  // 0076EDAE jnz 0x0076EDB5
        c.eax = 0x922E94u;  // 0076EDB0 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 0076EDB5 push 0x5E241A2A
    c.ecx = c.eax;  // 0076EDBA mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0076EDC1);  // 0076EDBC call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 0076EDC1 mov eax, [eax+0x08]
    c.ecx = 0u;  // 0076EDC4 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0076EDC8 setl cl
    c.eax = c.ecx;  // 0076EDCB mov eax, ecx
    if (c.eax == 0) goto loc_0076EE1C;  // 0076EDCF jz 0x0076EE1C
    Push(c, c.ebx);  // 0076EDD1 push ebx
    CallAt(c, 0x0011DB20, 0x0076EDD7);  // 0076EDD2 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0076EDD7 add esp, 0x04
    if (c.eax == 0) {  // 0076EDDC jnz 0x0076EDE3
        c.eax = 0x922E94u;  // 0076EDDE mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 0076EDE3 push 0x5E241A2A
    c.ecx = c.eax;  // 0076EDE8 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0076EDEF);  // 0076EDEA call 0x0045CD50
    c.edi = c.eax;  // 0076EDEF mov edi, eax
    if (c.esi >= R32(c.edi + 0x8u)) {  // 0076EDF4 jb 0x0076EE05
        c.eax = c.esi + 0x1u;  // 0076EDF6 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0076EDF9 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0076EDFC push ecx
        Push(c, c.eax);  // 0076EDFD push eax
        c.ecx = c.edi;  // 0076EDFE mov ecx, edi
        CallAt(c, 0x00015A90, 0x0076EE05);  // 0076EE00 call 0x00015A90
    }
    c.edx = R32(c.edi);  // 0076EE05 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 0076EE07 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 0076EE0A mov eax, [eax]
    Push(c, c.ecx);  // 0076EE0C push ecx
    c.ecx = c.esp;  // 0076EE0D mov ecx, esp
    W32(c.ecx, c.eax);  // 0076EE0F mov [ecx], eax
    CallAt(c, 0x00769A80, 0x0076EE16);  // 0076EE11 call 0x00769A80
    c.esp = c.esp + 0x4u;  // 0076EE16 add esp, 0x04
    c.esi = c.esi + 1u;  // 0076EE19 inc esi
    goto loc_0076EDA3;  // 0076EE1A jmp 0x0076EDA3
loc_0076EE1C:
    Push(c, c.ebx);  // 0076EE1C push ebx
    CallAt(c, 0x0011DB20, 0x0076EE22);  // 0076EE1D call 0x0011DB20
    c.esi = c.eax;  // 0076EE22 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0076EE24 add esp, 0x04
    if (c.esi == 0) {  // 0076EE29 jnz 0x0076EE30
        c.esi = 0x922E94u;  // 0076EE2B mov esi, 0x922E94
    }
    Push(c, 0xDC26B4C4u);  // 0076EE30 push 0xDC26B4C4
    c.ecx = c.esi;  // 0076EE35 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0076EE3C);  // 0076EE37 call 0x0011DB70
    if (c.eax == 0) {  // 0076EE3E jnz 0x0076EE5B
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0076EE40 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.ecx & 0xFF)));  // 0076EE46 mov byte ptr [esp+0x10], cl
        c.edx = R32(c.esp + 0x10u);  // 0076EE4A mov edx, [esp+0x10]
        Push(c, c.edx);  // 0076EE4E push edx
        Push(c, 0xDC26B4C4u);  // 0076EE4F push 0xDC26B4C4
        c.ecx = c.esi;  // 0076EE54 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0076EE5B);  // 0076EE56 call 0x0011EA10
    }
    c.edi = Pop(c);  // 0076EE5B pop edi
    c.esi = Pop(c);  // 0076EE5C pop esi
    W8(c.eax, uint8_t(0x0u));  // 0076EE5D mov byte ptr [eax], 0x00
    c.ebx = Pop(c);  // 0076EE60 pop ebx
    return Ret(c);  // 0076EE61 ret
}

// BroLvl_buchholz_Wait_774C30 (00774C30): the texts player_tank; calls ScriptString_FromText, BroLvl_buchholz_GetEntArrayFirst, Scr_StartThread_ent_BUCHHOLZ, BroLvl_buchholz_Ev5BarnDoor2RightThread, BroLvl_buchholz_AddObjective, Scr_Wait; the script interface's 0x922928, 0x92216C, 0x92252C, 0x9228B8, 0x922360
void BroLvl_buchholz_Wait_774C30(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00774C30 sub esp, 0x10
    Push(c, c.esi);  // 00774C33 push esi
    Push(c, c.ecx);  // 00774C34 push ecx
    c.ecx = c.esp;  // 00774C35 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00774C37 mov [esp+0x08], esp
    Push(c, 0x82DD9Cu);  // 00774C3B push 0x82DD9C
    CallAt(c, 0x0011EB50, 0x00774C45);  // 00774C40 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00774C45 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00774C49 push eax
    CallAt(c, 0x00764E40, 0x00774C4F);  // 00774C4A call 0x00764E40
    c.esi = R32(c.esp + 0xCu);  // 00774C4F mov esi, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00774C53 add esp, 0x04
    c.eax = c.esp;  // 00774C56 mov eax, esp
    W32(c.eax, c.esi);  // 00774C58 mov [eax], esi
    CallAt(c, 0x0076A350, 0x00774C5F);  // 00774C5A call 0x0076A350
    Push(c, 0xCu);  // 00774C5F push 0x0C
    CallAt(c, R32(0x922928u), 0x00774C67);  // 00774C61 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 00774C67 add esp, 0x08
    if (c.eax != 0) {  // 00774C6C jz 0x00774C80
        W32(c.eax, 0x7F5BA0u);  // 00774C6E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x76A450u);  // 00774C74 mov dword ptr [eax+0x04], 0x76A450
        W32(c.eax + 0x8u, c.esi);  // 00774C7B mov [eax+0x08], esi
        goto loc_00774C82;  // 00774C7E jmp 0x00774C82
    }
    c.eax = 0u;  // 00774C80 xor eax, eax
loc_00774C82:
    Push(c, 0x0u);  // 00774C82 push 0x00
    Push(c, c.eax);  // 00774C84 push eax
    Push(c, c.esi);  // 00774C85 push esi
    Push(c, 0x0u);  // 00774C86 push 0x00
    Push(c, 0x0u);  // 00774C88 push 0x00
    Push(c, 0x0u);  // 00774C8A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00774C92);  // 00774C8C call [0x0092216C]
    Push(c, 0xCu);  // 00774C92 push 0x0C
    CallAt(c, R32(0x922928u), 0x00774C9A);  // 00774C94 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00774C9A add esp, 0x1C
    if (c.eax != 0) {  // 00774C9F jz 0x00774CB3
        W32(c.eax, 0x7F5BA0u);  // 00774CA1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x761B30u);  // 00774CA7 mov dword ptr [eax+0x04], 0x761B30
        W32(c.eax + 0x8u, c.esi);  // 00774CAE mov [eax+0x08], esi
        goto loc_00774CB5;  // 00774CB1 jmp 0x00774CB5
    }
    c.eax = 0u;  // 00774CB3 xor eax, eax
loc_00774CB5:
    Push(c, 0x0u);  // 00774CB5 push 0x00
    Push(c, c.eax);  // 00774CB7 push eax
    Push(c, c.esi);  // 00774CB8 push esi
    Push(c, 0x0u);  // 00774CB9 push 0x00
    Push(c, 0x0u);  // 00774CBB push 0x00
    Push(c, 0x0u);  // 00774CBD push 0x00
    CallAt(c, R32(0x92216Cu), 0x00774CC5);  // 00774CBF call [0x0092216C]
    c.ecx = R32(0x92208Cu);  // 00774CC5 mov ecx, [0x0092208C]
    Push(c, c.ecx);  // 00774CCB push ecx
    Push(c, c.esi);  // 00774CCC push esi
    CallAt(c, R32(0x92252Cu), 0x00774CD3);  // 00774CCD call [0x0092252C]
    c.edx = R32(0x922078u);  // 00774CD3 mov edx, [0x00922078]
    W32(c.edx + 0x6ECu, c.esi);  // 00774CD9 mov [edx+0x6EC], esi
    c.eax = R32(0x922078u);  // 00774CDF mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x6ECu);  // 00774CE4 mov eax, [eax+0x6EC]
    Push(c, c.eax);  // 00774CEA push eax
    CallAt(c, R32(0x9228B8u), 0x00774CF1);  // 00774CEB call [0x009228B8]
    c.esp = c.esp + 0x20u;  // 00774CF1 add esp, 0x20
    c.eax = c.esp;  // 00774CF4 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00774CF6 mov byte ptr [eax], 0x01
    CallAt(c, 0x007696E0, 0x00774CFE);  // 00774CF9 call 0x007696E0
    LoadSS(c, 0, R32(0x7D17B4u));  // 00774CFE movss xmm0, dword ptr [0x007D17B4]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00774D06 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x82101Cu));  // 00774D0C movss xmm0, dword ptr [0x0082101C]
    c.edx = R32(c.esp + 0xCu);  // 00774D14 mov edx, [esp+0x0C]
    c.esp = c.esp - 0x8u;  // 00774D18 sub esp, 0x08
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00774D1B movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 00774D21 mov eax, [esp+0x18]
    c.xmm[0] = X86Xmm{};  // 00774D25 xorps xmm0, xmm0
    c.ecx = c.esp;  // 00774D28 mov ecx, esp
    W32(c.ecx, c.edx);  // 00774D2A mov [ecx], edx
    W32(c.ecx + 0x4u, c.eax);  // 00774D2C mov [ecx+0x04], eax
    Push(c, c.ecx);  // 00774D2F push ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00774D30 movss [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 00774D36 mov edx, [esp+0x20]
    c.eax = c.esp;  // 00774D3A mov eax, esp
    W32(c.ecx + 0x8u, c.edx);  // 00774D3C mov [ecx+0x08], edx
    W32(c.esp + 0x14u, c.esp);  // 00774D3F mov [esp+0x14], esp
    W32(c.eax, 0x8u);  // 00774D43 mov dword ptr [eax], 0x08
    CallAt(c, 0x007748B0, 0x00774D4E);  // 00774D49 call 0x007748B0
    Push(c, 0x3E800000u);  // 00774D4E push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00774D58);  // 00774D53 call 0x0011E4F0
    Push(c, 0x3u);  // 00774D58 push 0x03
    CallAt(c, R32(0x922360u), 0x00774D60);  // 00774D5A call [0x00922360]
    c.esp = c.esp + 0x18u;  // 00774D60 add esp, 0x18
    c.esi = Pop(c);  // 00774D63 pop esi
    c.esp = c.esp + 0x10u;  // 00774D64 add esp, 0x10
    return Ret(c);  // 00774D67 ret
}

// BroLvl_buchholz_WaitLoop_775280 (00775280): calls DynArray_Resize, PtrArray_RemoveValue, BroLvl_buchholz_AssignStringArray, Scr_Wait, Scr_Free; the script interface's 0x922234, 0x922210; a loop; an SEH frame
void BroLvl_buchholz_WaitLoop_775280(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00775280 push 0xFFFFFFFF
    Push(c, 0x368A13u);  // 00775282 push 0x368A13
    c.eax = R32(c.fs_base);  // 00775287 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077528D push eax
    W32(c.fs_base, c.esp);  // 0077528E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00775295 push ecx
    Push(c, c.ebx);  // 00775296 push ebx
    Push(c, c.ebp);  // 00775297 push ebp
    Push(c, c.esi);  // 00775298 push esi
    Push(c, c.edi);  // 00775299 push edi
    c.eax = R32(c.esp + 0x2Cu);  // 0077529A mov eax, [esp+0x2C]
    c.edi = 0u;  // 0077529E xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x1Cu, c.edi);  // 007752A2 mov [esp+0x1C], edi
    if (ua == ub) goto loc_0077538F;  // 007752A6 jz 0x0077538F
    c.ebx = R32(c.esp + 0x34u);  // 007752AC mov ebx, [esp+0x34]
    c.eax = 0u;  // 007752B0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(c.edi)) ? 1u : 0u);  // 007752B4 setnle al
    if (c.eax == c.edi) goto loc_0077538F;  // 007752B9 jz 0x0077538F
    c.ebp = R32(c.esp + 0x38u);  // 007752BF mov ebp, [esp+0x38]
loc_007752C3:
    c.eax = R32(c.esp + 0x2Cu);  // 007752C3 mov eax, [esp+0x2C]
    c.eax = c.eax - 1u;  // 007752C7 dec eax
    Push(c, c.eax);  // 007752C8 push eax
    Push(c, 0x0u);  // 007752C9 push 0x00
    CallAt(c, R32(0x922234u), 0x007752D1);  // 007752CB call [0x00922234]
    c.esi = c.eax;  // 007752D1 mov esi, eax
    c.eax = R32(c.esp + 0x34u);  // 007752D3 mov eax, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 007752D7 add esp, 0x08
    if (c.esi >= c.eax) {  // 007752DC jb 0x007752EF
        c.edx = c.esi + 0x4u;  // 007752DE lea edx, [esi+0x04]
        Push(c, c.edx);  // 007752E1 push edx
        c.eax = c.esi + 0x1u;  // 007752E2 lea eax, [esi+0x01]
        Push(c, c.eax);  // 007752E5 push eax
        c.ecx = c.esp + 0x2Cu;  // 007752E6 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x007752EF);  // 007752EA call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x24u);  // 007752EF mov ecx, [esp+0x24]
    c.eax = c.ecx + c.esi * 4;  // 007752F3 lea eax, [ecx+esi*4]
    c.esi = R32(c.eax);  // 007752F6 mov esi, [eax]
    Push(c, c.esi);  // 007752F8 push esi
    CallAt(c, R32(0x922210u), 0x007752FF);  // 007752F9 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 007752FF add esp, 0x04
    if (c.eax != 0) goto loc_00775363;  // 00775304 jnz 0x00775363
loc_00775306:
    Push(c, c.ecx);  // 00775306 push ecx
    c.eax = c.esp;  // 00775307 mov eax, esp
    c.edx = c.esp + 0x28u;  // 00775309 lea edx, [esp+0x28]
    W32(c.esp + 0x14u, c.esp);  // 0077530D mov [esp+0x14], esp
    Push(c, c.edx);  // 00775311 push edx
    W32(c.eax, c.esi);  // 00775312 mov [eax], esi
    CallAt(c, 0x0019BA60, 0x00775319);  // 00775314 call 0x0019BA60
    c.eax = R32(c.esp + 0x34u);  // 00775319 mov eax, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 0077531D add esp, 0x08
    if (c.eax == 0) goto loc_0077538F;  // 00775322 jz 0x0077538F
    c.eax = c.eax - 1u;  // 00775324 dec eax
    Push(c, c.eax);  // 00775325 push eax
    Push(c, 0x0u);  // 00775326 push 0x00
    CallAt(c, R32(0x922234u), 0x0077532E);  // 00775328 call [0x00922234]
    c.esi = c.eax;  // 0077532E mov esi, eax
    c.eax = R32(c.esp + 0x34u);  // 00775330 mov eax, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 00775334 add esp, 0x08
    if (c.esi >= c.eax) {  // 00775339 jb 0x0077534C
        c.ecx = c.esi + 0x4u;  // 0077533B lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0077533E push ecx
        c.edx = c.esi + 0x1u;  // 0077533F lea edx, [esi+0x01]
        Push(c, c.edx);  // 00775342 push edx
        c.ecx = c.esp + 0x2Cu;  // 00775343 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x0077534C);  // 00775347 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x24u);  // 0077534C mov eax, [esp+0x24]
    c.eax = c.eax + c.esi * 4;  // 00775350 lea eax, [eax+esi*4]
    c.esi = R32(c.eax);  // 00775353 mov esi, [eax]
    Push(c, c.esi);  // 00775355 push esi
    CallAt(c, R32(0x922210u), 0x0077535C);  // 00775356 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0077535C add esp, 0x04
    if (c.eax == 0) goto loc_00775306;  // 00775361 jz 0x00775306
loc_00775363:
    c.ecx = R32(c.esp + 0x30u);  // 00775363 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 00775367 push ecx
    Push(c, c.ecx);  // 00775368 push ecx
    c.eax = c.esp;  // 00775369 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0077536B mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0077536F mov [eax], esi
    CallAt(c, 0x00775110, 0x00775376);  // 00775371 call 0x00775110
    Push(c, c.ebp);  // 00775376 push ebp
    CallAt(c, 0x0011E4F0, 0x0077537C);  // 00775377 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0077537C add esp, 0x0C
    c.edi = c.edi + 1u;  // 0077537F inc edi
    c.eax = 0u;  // 00775380 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ebx)) ? 1u : 0u);  // 00775384 setl al
    if (c.eax != 0) goto loc_007752C3;  // 00775389 jnz 0x007752C3
loc_0077538F:
    c.eax = R32(c.esp + 0x24u);  // 0077538F mov eax, [esp+0x24]
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00775395 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    if (ua != 0) {  // 0077539D jz 0x007753A8
        Push(c, c.eax);  // 0077539F push eax
        CallAt(c, 0x002F5E10, 0x007753A5);  // 007753A0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007753A5 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x14u);  // 007753A8 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 007753AC pop edi
    c.esi = Pop(c);  // 007753AD pop esi
    c.ebp = Pop(c);  // 007753AE pop ebp
    W32(c.fs_base, c.ecx);  // 007753AF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007753B6 pop ebx
    c.esp = c.esp + 0x10u;  // 007753B7 add esp, 0x10
    return Ret(c);  // 007753BA ret
}

// BroLvl_buchholz_WaitLoop_778710 (00778710): calls ScrField_65E5EDA6_IsDefined_BUCHHOLZ, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_Wait, BroLvl_buchholz_AssignStringArray; the script interface's 0x922188, 0x922B20, 0x922268, 0x9221A4; a loop
void BroLvl_buchholz_WaitLoop_778710(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x30u;  // 00778710 sub esp, 0x30
    Push(c, c.ebx);  // 00778713 push ebx
    Push(c, c.esi);  // 00778714 push esi
    Push(c, c.edi);  // 00778715 push edi
    c.edi = R32(c.esp + 0x40u);  // 00778716 mov edi, [esp+0x40]
    Push(c, 0x6730AE8u);  // 0077871A push 0x6730AE8
    Push(c, c.edi);  // 0077871F push edi
    CallAt(c, R32(0x922188u), 0x00778726);  // 00778720 call [0x00922188]
    Push(c, 0xEDC6DDD3u);  // 00778726 push 0xEDC6DDD3
    Push(c, c.edi);  // 0077872B push edi
    CallAt(c, R32(0x922188u), 0x00778732);  // 0077872C call [0x00922188]
    c.esp = c.esp + 0xCu;  // 00778732 add esp, 0x0C
    c.eax = c.esp;  // 00778735 mov eax, esp
    c.esi = c.esp + 0x44u;  // 00778737 lea esi, [esp+0x44]
    c.ebx = 0x4B0u;  // 0077873B mov ebx, 0x4B0
    W32(c.eax, c.edi);  // 00778740 mov [eax], edi
    CallAt(c, 0x007639C0, 0x00778747);  // 00778742 call 0x007639C0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00778747 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00778749 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 0077874E jz 0x00778788
        Push(c, c.edi);  // 00778750 push edi
        CallAt(c, 0x0011DB20, 0x00778756);  // 00778751 call 0x0011DB20
        c.esi = c.eax;  // 00778756 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00778758 add esp, 0x04
        if (c.esi == 0) {  // 0077875D jnz 0x00778764
            c.esi = 0x922E94u;  // 0077875F mov esi, 0x922E94
        }
        Push(c, 0x65E5EDA6u);  // 00778764 push 0x65E5EDA6
        c.ecx = c.esi;  // 00778769 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00778770);  // 0077876B call 0x0011DB70
        if (c.eax == 0) {  // 00778772 jnz 0x00778786
            c.eax = R32(0x922EC0u);  // 00778774 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00778779 push eax
            Push(c, 0x65E5EDA6u);  // 0077877A push 0x65E5EDA6
            c.ecx = c.esi;  // 0077877F mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00778786);  // 00778781 call 0x0011EA10
        }
        c.ebx = R32(c.eax);  // 00778786 mov ebx, [eax]
    }
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 00778788 cvtsi2ss xmm0, ebx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0077878C movss [esp+0x40], xmm0
loc_00778792:
    c.eax = R32(0x922078u);  // 00778792 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x6ECu);  // 00778797 mov ecx, [eax+0x6EC]
    Push(c, c.ecx);  // 0077879D push ecx
    c.edx = c.esp + 0x28u;  // 0077879E lea edx, [esp+0x28]
    Push(c, c.edx);  // 007787A2 push edx
    CallAt(c, R32(0x922B20u), 0x007787A9);  // 007787A3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 007787A9 mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 007787AB mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 007787AF mov edx, [eax+0x04]
    W32(c.esp + 0x18u, c.edx);  // 007787B2 mov [esp+0x18], edx
    c.eax = R32(c.eax + 0x8u);  // 007787B6 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 007787B9 lea ecx, [esp+0x38]
    Push(c, c.edi);  // 007787BD push edi
    Push(c, c.ecx);  // 007787BE push ecx
    W32(c.esp + 0x24u, c.eax);  // 007787BF mov [esp+0x24], eax
    CallAt(c, R32(0x922B20u), 0x007787C9);  // 007787C3 call [0x00922B20]
    c.edx = R32(c.eax);  // 007787C9 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 007787CB mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 007787CF mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 007787D2 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 007787D6 mov edx, [eax+0x08]
    c.eax = c.esp + 0x1Cu;  // 007787D9 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 007787DD push eax
    c.ecx = c.esp + 0x2Cu;  // 007787DE lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 007787E2 push ecx
    W32(c.esp + 0x38u, c.edx);  // 007787E3 mov [esp+0x38], edx
    CallAt(c, R32(0x922268u), 0x007787ED);  // 007787E7 call [0x00922268]
    x87_push(c, double(F(c.esp + 0x58u)));  // 007787ED fld [esp+0x58]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 007787F1 fxch st1
    c.esp = c.esp + 0x18u;  // 007787F3 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 007787F6 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 007787F8 fstp st0
    if (da > db) {  // 007787FA jbe 0x00778803
        c.eax = 0x1u;  // 007787FC mov eax, 0x01
        goto loc_00778805;  // 00778801 jmp 0x00778805
    }
    c.eax = 0u;  // 00778803 xor eax, eax
loc_00778805:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00778805 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00778810 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00778814 jnp 0x00778828
        Push(c, 0x3E800000u);  // 00778816 push 0x3E800000
        CallAt(c, 0x0011E4F0, 0x00778820);  // 0077881B call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00778820 add esp, 0x04
        goto loc_00778792;  // 00778823 jmp 0x00778792
    }
    Push(c, 0xEDC6DDD3u);  // 00778828 push 0xEDC6DDD3
    Push(c, c.edi);  // 0077882D push edi
    CallAt(c, R32(0x9221A4u), 0x00778834);  // 0077882E call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00778834 add esp, 0x08
    c.eax = 0xB310618u;  // 00778837 mov eax, 0xB310618
    Push(c, c.eax);  // 0077883C push eax
    Push(c, c.ecx);  // 0077883D push ecx
    c.eax = c.esp;  // 0077883E mov eax, esp
    W32(c.eax, c.edi);  // 00778840 mov [eax], edi
    CallAt(c, 0x00775110, 0x00778847);  // 00778842 call 0x00775110
    c.esp = c.esp + 0x8u;  // 00778847 add esp, 0x08
    c.edi = Pop(c);  // 0077884A pop edi
    c.esi = Pop(c);  // 0077884B pop esi
    c.ebx = Pop(c);  // 0077884C pop ebx
    c.esp = c.esp + 0x30u;  // 0077884D add esp, 0x30
    return Ret(c);  // 00778850 ret
}

// BroLvl_buchholz_WaitTillLoop_77A680 (0077A680): the texts _targets; calls ScrHandle_GetString2B50, ScriptString_ConcatText, BroLvl_buchholz_CopyEntArrayByName, ScriptString_Release, DynArray_Resize, Scr_WaitTill; the script interface's 0x922188, 0x922234, 0x922928, 0x92216C; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_buchholz_WaitTillLoop_77A680(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0077A680 push 0xFFFFFFFF
    Push(c, 0x368C88u);  // 0077A682 push 0x368C88
    c.eax = R32(c.fs_base);  // 0077A687 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077A68D push eax
    W32(c.fs_base, c.esp);  // 0077A68E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0077A695 sub esp, 0x10
    Push(c, c.ebp);  // 0077A698 push ebp
    c.ebp = R32(c.esp + 0x24u);  // 0077A699 mov ebp, [esp+0x24]
    Push(c, c.esi);  // 0077A69D push esi
    Push(c, c.edi);  // 0077A69E push edi
    Push(c, 0x6730AE8u);  // 0077A69F push 0x6730AE8
    Push(c, c.ebp);  // 0077A6A4 push ebp
    CallAt(c, R32(0x922188u), 0x0077A6AB);  // 0077A6A5 call [0x00922188]
    Push(c, 0x8C08B122u);  // 0077A6AB push 0x8C08B122
    Push(c, c.ebp);  // 0077A6B0 push ebp
    CallAt(c, R32(0x922188u), 0x0077A6B7);  // 0077A6B1 call [0x00922188]
    c.esp = c.esp + 0x10u;  // 0077A6B7 add esp, 0x10
    c.eax = c.esp + 0xCu;  // 0077A6BA lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0077A6BE push eax
    c.ecx = c.esp + 0x30u;  // 0077A6BF lea ecx, [esp+0x30]
    CallAt(c, 0x00119EF0, 0x0077A6C8);  // 0077A6C3 call 0x00119EF0
    Push(c, c.ecx);  // 0077A6C8 push ecx
    c.ecx = c.esp;  // 0077A6C9 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0077A6CB mov [esp+0x30], esp
    Push(c, 0x7F7A7Cu);  // 0077A6CF push 0x7F7A7C
    Push(c, c.eax);  // 0077A6D4 push eax
    Push(c, c.ecx);  // 0077A6D5 push ecx
    W32(c.esp + 0x34u, 0x0u);  // 0077A6D6 mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011EEC0, 0x0077A6E3);  // 0077A6DE call 0x0011EEC0
    c.edx = c.esp + 0x20u;  // 0077A6E3 lea edx, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 0077A6E7 add esp, 0x0C
    Push(c, c.edx);  // 0077A6EA push edx
    CallAt(c, 0x0076F8C0, 0x0077A6F0);  // 0077A6EB call 0x0076F8C0
    c.esp = c.esp + 0x8u;  // 0077A6F0 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0077A6F3 lea ecx, [esp+0x0C]
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 0077A6F7 mov byte ptr [esp+0x24], 0x02
    CallAt(c, 0x0011D640, 0x0077A701);  // 0077A6FC call 0x0011D640
loc_0077A701:
    c.eax = R32(c.esp + 0x18u);  // 0077A701 mov eax, [esp+0x18]
    c.eax = c.eax - 1u;  // 0077A705 dec eax
    Push(c, c.eax);  // 0077A706 push eax
    Push(c, 0x0u);  // 0077A707 push 0x00
    CallAt(c, R32(0x922234u), 0x0077A70F);  // 0077A709 call [0x00922234]
    c.esi = c.eax;  // 0077A70F mov esi, eax
    c.eax = R32(c.esp + 0x20u);  // 0077A711 mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 0077A715 add esp, 0x08
    if (c.esi >= c.eax) {  // 0077A71A jb 0x0077A72D
        c.edx = c.esi + 0x4u;  // 0077A71C lea edx, [esi+0x04]
        Push(c, c.edx);  // 0077A71F push edx
        c.eax = c.esi + 0x1u;  // 0077A720 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0077A723 push eax
        c.ecx = c.esp + 0x18u;  // 0077A724 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x0077A72D);  // 0077A728 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x10u);  // 0077A72D mov ecx, [esp+0x10]
    c.edi = R32(0x922EB4u);  // 0077A731 mov edi, [0x00922EB4]
    c.eax = c.ecx + c.esi * 4;  // 0077A737 lea eax, [ecx+esi*4]
    c.esi = R32(c.eax);  // 0077A73A mov esi, [eax]
    Push(c, 0x18u);  // 0077A73C push 0x18
    CallAt(c, R32(0x922928u), 0x0077A744);  // 0077A73E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0077A744 add esp, 0x04
    if (c.eax != 0) {  // 0077A749 jz 0x0077A767
        W32(c.eax, 0x82059Cu);  // 0077A74B mov dword ptr [eax], 0x82059C
        W32(c.eax + 0x4u, 0x77A330u);  // 0077A751 mov dword ptr [eax+0x04], 0x77A330
        W32(c.eax + 0x8u, c.ebp);  // 0077A758 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.esi);  // 0077A75B mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.edi);  // 0077A75E mov [eax+0x10], edi
        W8(c.eax + 0x14u, uint8_t(0x0u));  // 0077A761 mov byte ptr [eax+0x14], 0x00
        goto loc_0077A769;  // 0077A765 jmp 0x0077A769
    }
    c.eax = 0u;  // 0077A767 xor eax, eax
loc_0077A769:
    Push(c, 0x0u);  // 0077A769 push 0x00
    Push(c, c.eax);  // 0077A76B push eax
    Push(c, c.ebp);  // 0077A76C push ebp
    Push(c, 0x0u);  // 0077A76D push 0x00
    Push(c, 0x0u);  // 0077A76F push 0x00
    Push(c, 0x0u);  // 0077A771 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0077A779);  // 0077A773 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0077A779 add esp, 0x18
    c.eax = 0x2F89DFA3u;  // 0077A77C mov eax, 0x2F89DFA3
    Push(c, c.eax);  // 0077A781 push eax
    Push(c, c.ecx);  // 0077A782 push ecx
    c.eax = c.esp;  // 0077A783 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0077A785 mov [esp+0x34], esp
    W32(c.eax, c.ebp);  // 0077A789 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x0077A790);  // 0077A78B call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0077A790 add esp, 0x08
    goto loc_0077A701;  // 0077A793 jmp 0x0077A701
}

// BroLvl_buchholz_Ev3BarnAttackersLine_Wait_77F0C0 (0077F0C0): the texts ev3_barn_attackers, BUC_ADDL03_SMI_Werepinne; calls ScriptString_FromText, BroLvl_buchholz_HashString, BroLvl_buchholz_SpawnPathFollowers, Scr_Free, Scr_Wait, ScriptString_Release; the script interface's 0x92220C, 0x922928, 0x92216C; an SEH frame
void BroLvl_buchholz_Ev3BarnAttackersLine_Wait_77F0C0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0077F0C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0077F0C6 push 0xFFFFFFFF
    Push(c, 0x368F10u);  // 0077F0C8 push 0x368F10
    Push(c, c.eax);  // 0077F0CD push eax
    c.eax = R32(0x922078u);  // 0077F0CE mov eax, [0x00922078]
    W32(c.fs_base, c.esp);  // 0077F0D3 mov fs:[0x00000000], esp
    c.eax = R32(c.eax + 0x960u);  // 0077F0DA mov eax, [eax+0x960]
    c.ecx = 0u;  // 0077F0E0 xor ecx, ecx
    c.esp = c.esp - 0x10u;  // 0077F0E2 sub esp, 0x10
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x4u)) ? 1u : 0u);  // 0077F0E8 setl cl
    Push(c, c.esi);  // 0077F0EB push esi
    c.eax = c.ecx;  // 0077F0EC mov eax, ecx
    if (c.eax == 0) goto loc_0077F236;  // 0077F0F0 jz 0x0077F236
    Push(c, 0x7786B0u);  // 0077F0F6 push 0x7786B0
    c.eax = 0xF909E6E7u;  // 0077F0FB mov eax, 0xF909E6E7
    Push(c, c.eax);  // 0077F100 push eax
    Push(c, c.ecx);  // 0077F101 push ecx
    c.ecx = c.esp;  // 0077F102 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0077F104 mov [esp+0x10], esp
    Push(c, 0x821678u);  // 0077F108 push 0x821678
    CallAt(c, 0x0011EB50, 0x0077F112);  // 0077F10D call 0x0011EB50
    CallAt(c, 0x0077D1F0, 0x0077F117);  // 0077F112 call 0x0077D1F0
    c.esp = c.esp + 0xCu;  // 0077F117 add esp, 0x0C
    Push(c, 0x77E260u);  // 0077F11A push 0x77E260
    c.eax = 0xB9E1265Cu;  // 0077F11F mov eax, 0xB9E1265C
    Push(c, c.eax);  // 0077F124 push eax
    Push(c, c.ecx);  // 0077F125 push ecx
    c.ecx = c.esp;  // 0077F126 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0077F128 mov [esp+0x10], esp
    Push(c, 0x821678u);  // 0077F12C push 0x821678
    CallAt(c, 0x0011EB50, 0x0077F136);  // 0077F131 call 0x0011EB50
    CallAt(c, 0x0077D260, 0x0077F13B);  // 0077F136 call 0x0077D260
    LoadSS(c, 0, R32(0x83EB64u));  // 0077F13B movss xmm0, dword ptr [0x0083EB64]
    c.esp = c.esp + 0x8u;  // 0077F143 add esp, 0x08
    c.eax = c.esp;  // 0077F146 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0077F148 mov [esp+0x08], esp
    Push(c, c.ecx);  // 0077F14C push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0077F14D movss [eax], xmm0
    W32(c.esp + 0xCu, c.esp);  // 0077F151 mov [esp+0x0C], esp
    c.eax = c.esp;  // 0077F155 mov eax, esp
    Push(c, c.ecx);  // 0077F157 push ecx
    c.ecx = c.esp;  // 0077F158 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0077F15A mov [esp+0x10], esp
    Push(c, 0x821678u);  // 0077F15E push 0x821678
    W32(c.eax, 0x38u);  // 0077F163 mov dword ptr [eax], 0x38
    CallAt(c, 0x0011EB50, 0x0077F16E);  // 0077F169 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0077F16E lea edx, [esp+0x14]
    Push(c, c.edx);  // 0077F172 push edx
    CallAt(c, 0x0077E8F0, 0x0077F178);  // 0077F173 call 0x0077E8F0
    c.eax = R32(c.esp + 0x18u);  // 0077F178 mov eax, [esp+0x18]
    c.esp = c.esp + 0x10u;  // 0077F17C add esp, 0x10
    if (c.eax != 0) {  // 0077F181 jz 0x0077F18C
        Push(c, c.eax);  // 0077F183 push eax
        CallAt(c, 0x002F5E10, 0x0077F189);  // 0077F184 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077F189 add esp, 0x04
    }
    Push(c, 0x41200000u);  // 0077F18C push 0x41200000
    CallAt(c, 0x0011E4F0, 0x0077F196);  // 0077F191 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0077F196 add esp, 0x04
    Push(c, 0x821794u);  // 0077F199 push 0x821794
    c.ecx = c.esp + 0x8u;  // 0077F19E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0077F1A7);  // 0077F1A2 call 0x0011EB50
    c.eax = R32(0x922078u);  // 0077F1A7 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x8D0u);  // 0077F1AC mov eax, [eax+0x8D0]
    Push(c, 0x0u);  // 0077F1B2 push 0x00
    Push(c, 0xF7458E42u);  // 0077F1B4 push 0xF7458E42
    c.ecx = c.esp + 0xCu;  // 0077F1B9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0077F1BD push ecx
    Push(c, c.eax);  // 0077F1BE push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 0077F1BF mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x92220Cu), 0x0077F1CD);  // 0077F1C7 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0077F1CD add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0077F1D0 lea ecx, [esp+0x04]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0077F1D4 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077F1E1);  // 0077F1DC call 0x0011D640
    Push(c, 0x42700000u);  // 0077F1E1 push 0x42700000
    CallAt(c, 0x0011E4F0, 0x0077F1EB);  // 0077F1E6 call 0x0011E4F0
    c.eax = R32(0x922078u);  // 0077F1EB mov eax, [0x00922078]
    c.esp = c.esp + 0x4u;  // 0077F1F0 add esp, 0x04
    if (c.eax != 0) {  // 0077F1F5 jz 0x0077F1FC
        c.eax = c.eax + 0x4u;  // 0077F1F7 add eax, 0x04
        goto loc_0077F1FE;  // 0077F1FA jmp 0x0077F1FE
    }
    c.eax = 0u;  // 0077F1FC xor eax, eax
loc_0077F1FE:
    c.esi = R32(c.eax);  // 0077F1FE mov esi, [eax]
    Push(c, 0xCu);  // 0077F200 push 0x0C
    CallAt(c, R32(0x922928u), 0x0077F208);  // 0077F202 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0077F208 add esp, 0x04
    if (c.eax != 0) {  // 0077F20D jz 0x0077F221
        W32(c.eax, 0x7F5BA0u);  // 0077F20F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x760120u);  // 0077F215 mov dword ptr [eax+0x04], 0x760120
        W32(c.eax + 0x8u, c.esi);  // 0077F21C mov [eax+0x08], esi
        goto loc_0077F223;  // 0077F21F jmp 0x0077F223
    }
    c.eax = 0u;  // 0077F221 xor eax, eax
loc_0077F223:
    Push(c, 0x0u);  // 0077F223 push 0x00
    Push(c, c.eax);  // 0077F225 push eax
    Push(c, c.esi);  // 0077F226 push esi
    Push(c, 0x0u);  // 0077F227 push 0x00
    Push(c, 0x0u);  // 0077F229 push 0x00
    Push(c, 0x0u);  // 0077F22B push 0x00
    CallAt(c, R32(0x92216Cu), 0x0077F233);  // 0077F22D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0077F233 add esp, 0x18
loc_0077F236:
    c.ecx = R32(c.esp + 0x14u);  // 0077F236 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 0077F23A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0077F241 pop esi
    c.esp = c.esp + 0x1Cu;  // 0077F242 add esp, 0x1C
    return Ret(c);  // 0077F245 ret
}

// BroLvl_buchholz_RunOnLoop_780400 (00780400): the texts ev3_mortar_team; calls ScriptString_FromText, BroLvl_buchholz_HashString, BroLvl_buchholz_SpawnPathFollowersCall_1, DynArray_Resize, Scr_Free; the script interface's 0x922DF4, 0x922710; a loop; an SEH frame
void BroLvl_buchholz_RunOnLoop_780400(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00780400 push 0xFFFFFFFF
    Push(c, 0x368FDDu);  // 00780402 push 0x368FDD
    c.eax = R32(c.fs_base);  // 00780407 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078040D push eax
    W32(c.fs_base, c.esp);  // 0078040E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00780415 sub esp, 0x10
    Push(c, c.ebx);  // 00780418 push ebx
    Push(c, c.esi);  // 00780419 push esi
    Push(c, c.edi);  // 0078041A push edi
    Push(c, 0x768A00u);  // 0078041B push 0x768A00
    c.eax = 0xB9E1265Cu;  // 00780420 mov eax, 0xB9E1265C
    Push(c, c.eax);  // 00780425 push eax
    Push(c, c.ecx);  // 00780426 push ecx
    c.ecx = c.esp;  // 00780427 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00780429 mov [esp+0x18], esp
    Push(c, 0x820C14u);  // 0078042D push 0x820C14
    CallAt(c, 0x0011EB50, 0x00780437);  // 00780432 call 0x0011EB50
    CallAt(c, 0x0077D260, 0x0078043C);  // 00780437 call 0x0077D260
    c.esp = c.esp + 0x8u;  // 0078043C add esp, 0x08
    W32(c.esp + 0x10u, c.esp);  // 0078043F mov [esp+0x10], esp
    c.eax = c.esp;  // 00780443 mov eax, esp
    Push(c, c.ecx);  // 00780445 push ecx
    c.ecx = c.esp;  // 00780446 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00780448 mov [esp+0x14], esp
    Push(c, 0x820C14u);  // 0078044C push 0x820C14
    W32(c.eax, 0x28u);  // 00780451 mov dword ptr [eax], 0x28
    CallAt(c, 0x0011EB50, 0x0078045C);  // 00780457 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 0078045C lea eax, [esp+0x18]
    Push(c, c.eax);  // 00780460 push eax
    CallAt(c, 0x0077F700, 0x00780466);  // 00780461 call 0x0077F700
    c.esp = c.esp + 0xCu;  // 00780466 add esp, 0x0C
    c.ecx = R32(c.esp + 0x18u);  // 00780469 mov ecx, [esp+0x18]
    c.eax = 0u;  // 0078046D xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 00780471 setnle al
    W32(c.esp + 0x24u, 0x0u);  // 00780474 mov dword ptr [esp+0x24], 0x00
    if (c.eax == 0) goto loc_00780520;  // 0078047E jz 0x00780520
    c.edi = 0u;  // 00780484 xor edi, edi
    c.esi = 0x1u;  // 00780486 mov esi, 0x01
    goto loc_00780490;  // 0078048B jmp 0x00780490
loc_00780490:
    c.ebx = c.esi - 0x1u;  // 00780490 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 00780495 jnb 0x007804A0
        c.ecx = R32(c.esp + 0x10u);  // 00780497 mov ecx, [esp+0x10]
        c.eax = c.edi + c.ecx * 1;  // 0078049B lea eax, [edi+ecx*1]
        goto loc_007804B4;  // 0078049E jmp 0x007804B4
    }
    c.edx = c.esi + 0x3u;  // 007804A0 lea edx, [esi+0x03]
    Push(c, c.edx);  // 007804A3 push edx
    Push(c, c.esi);  // 007804A4 push esi
    c.ecx = c.esp + 0x18u;  // 007804A5 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x007804AE);  // 007804A9 call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 007804AE mov eax, [esp+0x10]
    c.eax = c.eax + c.edi;  // 007804B2 add eax, edi
loc_007804B4:
    c.ecx = R32(c.eax);  // 007804B4 mov ecx, [eax]
    Push(c, 0x41200000u);  // 007804B6 push 0x41200000
    Push(c, c.ecx);  // 007804BB push ecx
    CallAt(c, R32(0x922DF4u), 0x007804C2);  // 007804BC call [0x00922DF4]
    c.eax = R32(c.esp + 0x20u);  // 007804C2 mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 007804C6 add esp, 0x08
    if (c.ebx < c.eax) {  // 007804CB jnb 0x007804D6
        c.edx = R32(c.esp + 0x10u);  // 007804CD mov edx, [esp+0x10]
        c.eax = c.edi + c.edx * 1;  // 007804D1 lea eax, [edi+edx*1]
        goto loc_007804EB;  // 007804D4 jmp 0x007804EB
    }
    c.eax = c.esi + 0x3u;  // 007804D6 lea eax, [esi+0x03]
    Push(c, c.eax);  // 007804D9 push eax
    Push(c, c.esi);  // 007804DA push esi
    c.ecx = c.esp + 0x18u;  // 007804DB lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x007804E4);  // 007804DF call 0x00015A90
    c.ecx = R32(c.esp + 0x10u);  // 007804E4 mov ecx, [esp+0x10]
    c.eax = c.edi + c.ecx * 1;  // 007804E8 lea eax, [edi+ecx*1]
loc_007804EB:
    c.eax = R32(c.eax);  // 007804EB mov eax, [eax]
    Push(c, 0xC1165808u);  // 007804ED push 0xC1165808
    Push(c, 0xC1165808u);  // 007804F2 push 0xC1165808
    Push(c, 0xC1165808u);  // 007804F7 push 0xC1165808
    Push(c, c.eax);  // 007804FC push eax
    CallAt(c, R32(0x922710u), 0x00780503);  // 007804FD call [0x00922710]
    c.ecx = R32(c.esp + 0x28u);  // 00780503 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x10u;  // 00780507 add esp, 0x10
    c.esi = c.esi + 1u;  // 0078050A inc esi
    c.eax = 0u;  // 0078050B xor eax, eax
    c.edi = c.edi + 0x4u;  // 0078050D add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00780510 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00780515 setl al
    if (c.eax != 0) goto loc_00780490;  // 0078051A jnz 0x00780490
loc_00780520:
    c.eax = R32(c.esp + 0x10u);  // 00780520 mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00780526 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua != 0) {  // 0078052E jz 0x00780539
        Push(c, c.eax);  // 00780530 push eax
        CallAt(c, 0x002F5E10, 0x00780536);  // 00780531 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00780536 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 00780539 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 0078053D pop edi
    c.esi = Pop(c);  // 0078053E pop esi
    W32(c.fs_base, c.ecx);  // 0078053F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00780546 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00780547 add esp, 0x1C
    return Ret(c);  // 0078054A ret
}

// BroLvl_buchholz_WaitTill_782540 (00782540): a piece of FUN_00781c60 (+0x8E0); the texts ev4_mg42nest1, ev4_mg42_guy1, ev4_chain2; calls ScriptString_FromText, Scr_StartThread_ent_str_f_f_TUNISIA_4E95F0, ScriptString_Release, BroLvl_buchholz_SetSightFlagsLoop, BroLvl_buchholz_OriginsLoop, BroLvl_buchholz_AssignStringArray, Scr_WaitTill, BroLvl_buchholz_HashMapAssignString, Scr_Wait; the script interface's 0x9221A4; an SEH frame
void BroLvl_buchholz_WaitTill_782540(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00782540 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00782546 push 0xFFFFFFFF
    Push(c, 0x369187u);  // 00782548 push 0x369187
    Push(c, c.eax);  // 0078254D push eax
    c.eax = R32(0x922078u);  // 0078254E mov eax, [0x00922078]
    W32(c.fs_base, c.esp);  // 00782553 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0078255A sub esp, 0x10
    ua = c.eax;
    Push(c, c.esi);  // 0078255F push esi
    Push(c, c.edi);  // 00782560 push edi
    if (ua != 0) {  // 00782561 jz 0x00782568
        c.edi = c.eax + 0x4u;  // 00782563 lea edi, [eax+0x04]
        goto loc_0078256A;  // 00782566 jmp 0x0078256A
    }
    c.edi = 0u;  // 00782568 xor edi, edi
loc_0078256A:
    Push(c, 0x821B7Cu);  // 0078256A push 0x821B7C
    c.ecx = c.esp + 0x14u;  // 0078256F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00782578);  // 00782573 call 0x0011EB50
    c.esi = c.eax;  // 00782578 mov esi, eax
    Push(c, 0x821B6Cu);  // 0078257A push 0x821B6C
    c.ecx = c.esp + 0x10u;  // 0078257F lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, 0x0u);  // 00782583 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x00782590);  // 0078258B call 0x0011EB50
    c.edx = R32(c.edi);  // 00782590 mov edx, [edi]
    LoadSS(c, 0, R32(0x83EB98u));  // 00782592 movss xmm0, dword ptr [0x0083EB98]
    c.ecx = c.esp + 0x8u;  // 0078259A lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0078259E push ecx
    Push(c, c.esi);  // 0078259F push esi
    Push(c, c.eax);  // 007825A0 push eax
    Push(c, c.ecx);  // 007825A1 push ecx
    c.eax = c.esp;  // 007825A2 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 007825A4 mov [esp+0x24], esp
    Push(c, 0x780D60u);  // 007825A8 push 0x780D60
    Push(c, 0x0u);  // 007825AD push 0x00
    Push(c, 0x0u);  // 007825AF push 0x00
    Push(c, 0x0u);  // 007825B1 push 0x00
    Push(c, 0x0u);  // 007825B3 push 0x00
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 007825B5 mov byte ptr [esp+0x44], 0x01
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007825BA movss [esp+0x2C], xmm0
    W32(c.eax, c.edx);  // 007825C0 mov [eax], edx
    CallAt(c, 0x004E95F0, 0x007825C7);  // 007825C2 call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 007825C7 add esp, 0x24
    c.ecx = c.esp + 0xCu;  // 007825CA lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 007825CE mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x007825D8);  // 007825D3 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 007825D8 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 007825DC mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007825E9);  // 007825E4 call 0x0011D640
    Push(c, c.ecx);  // 007825E9 push ecx
    c.ecx = c.esp;  // 007825EA mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007825EC mov [esp+0x18], esp
    Push(c, 0x821B60u);  // 007825F0 push 0x821B60
    CallAt(c, 0x0011EB50, 0x007825FA);  // 007825F5 call 0x0011EB50
    CallAt(c, 0x007669E0, 0x007825FF);  // 007825FA call 0x007669E0
    c.esp = c.esp + 0x4u;  // 007825FF add esp, 0x04
    c.eax = 0x7ECD05EEu;  // 00782602 mov eax, 0x7ECD05EE
    Push(c, c.eax);  // 00782607 push eax
    Push(c, c.ecx);  // 00782608 push ecx
    Push(c, c.esp);  // 00782609 push esp
    CallAt(c, 0x0076B4D0, 0x0078260F);  // 0078260A call 0x0076B4D0
    c.esp = c.esp + 0x4u;  // 0078260F add esp, 0x04
    CallAt(c, 0x00775110, 0x00782617);  // 00782612 call 0x00775110
    c.eax = R32(0x922078u);  // 00782617 mov eax, [0x00922078]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8A6u)));  // 0078261C mov cl, byte ptr [eax+0x8A6]
    c.esp = c.esp + 0x8u;  // 00782622 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_0078266C;  // 00782627 jnz 0x0078266C
    c.eax = R32(c.eax + 0x4u);  // 00782629 mov eax, [eax+0x04]
    c.ecx = 0x7F0521E6u;  // 0078262C mov ecx, 0x7F0521E6
    Push(c, c.ecx);  // 00782631 push ecx
    Push(c, c.ecx);  // 00782632 push ecx
    c.ecx = c.esp;  // 00782633 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00782635 mov [esp+0x1C], esp
    W32(c.ecx, c.eax);  // 00782639 mov [ecx], eax
    CallAt(c, 0x0011E570, 0x00782640);  // 0078263B call 0x0011E570
    c.eax = R32(0x922078u);  // 00782640 mov eax, [0x00922078]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8A4u)));  // 00782645 mov cl, byte ptr [eax+0x8A4]
    c.esp = c.esp + 0x8u;  // 0078264B add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_0078266C;  // 00782650 jnz 0x0078266C
    c.edx = R32(c.eax + 0x4u);  // 00782652 mov edx, [eax+0x04]
    c.ecx = 0x6651B4F0u;  // 00782655 mov ecx, 0x6651B4F0
    Push(c, c.ecx);  // 0078265A push ecx
    Push(c, c.ecx);  // 0078265B push ecx
    c.ecx = c.esp;  // 0078265C mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0078265E mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 00782662 mov [ecx], edx
    CallAt(c, 0x0011E570, 0x00782669);  // 00782664 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00782669 add esp, 0x08
loc_0078266C:
    c.eax = 0xE3C75D90u;  // 0078266C mov eax, 0xE3C75D90
    c.ecx = 0x1C593687u;  // 00782671 mov ecx, 0x1C593687
    Push(c, c.eax);  // 00782676 push eax
    Push(c, c.ecx);  // 00782677 push ecx
    CallAt(c, 0x0077CB10, 0x0078267D);  // 00782678 call 0x0077CB10
    Push(c, 0x3FC00000u);  // 0078267D push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x00782687);  // 00782682 call 0x0011E4F0
    c.eax = R32(0x922078u);  // 00782687 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x878u);  // 0078268C mov ecx, [eax+0x878]
    Push(c, 0x80FD56D5u);  // 00782692 push 0x80FD56D5
    Push(c, c.ecx);  // 00782697 push ecx
    CallAt(c, R32(0x9221A4u), 0x0078269E);  // 00782698 call [0x009221A4]
    c.ecx = R32(c.esp + 0x2Cu);  // 0078269E mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x14u;  // 007826A2 add esp, 0x14
    c.edi = Pop(c);  // 007826A5 pop edi
    W32(c.fs_base, c.ecx);  // 007826A6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007826AD pop esi
    c.esp = c.esp + 0x1Cu;  // 007826AE add esp, 0x1C
    return Ret(c);  // 007826B1 ret
}

// BroLvl_buchholz_WaitTillLoop_762F80 (00762F80): a piece of FUN_006df850 (+0x30); calls Scr_WaitTill, Scr_Wait; the script interface's 0x922188, 0x9221DC, 0x922238; a loop; an SEH frame; no return of its own (runs on or jumps on) (the same code as BroLvl_mons1_WaitTillLoop_6DF880, 0x006DF880, of MONS1)
void BroLvl_buchholz_WaitTillLoop_762F80(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.fs_base);  // 00762F80 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00762F86 push 0xFFFFFFFF
    Push(c, 0x367C28u);  // 00762F88 push 0x367C28
    Push(c, c.eax);  // 00762F8D push eax
    W32(c.fs_base, c.esp);  // 00762F8E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 00762F95 push ebx
    Push(c, c.ebp);  // 00762F96 push ebp
    Push(c, c.esi);  // 00762F97 push esi
    Push(c, c.edi);  // 00762F98 push edi
    c.eax = R32(0x922078u);  // 00762F99 mov eax, [0x00922078]
    ua = c.eax;
    W32(c.esp + 0x18u, 0x0u);  // 00762FA0 mov dword ptr [esp+0x18], 0x00
    if (ua != 0) {  // 00762FA8 jz 0x00762FAF
        c.eax = c.eax + 0x4u;  // 00762FAA add eax, 0x04
        goto loc_00762FB1;  // 00762FAD jmp 0x00762FB1
    }
    c.eax = 0u;  // 00762FAF xor eax, eax
loc_00762FB1:
    c.ecx = R32(c.esp + 0x28u);  // 00762FB1 mov ecx, [esp+0x28]
    c.eax = R32(c.eax);  // 00762FB5 mov eax, [eax]
    Push(c, c.ecx);  // 00762FB7 push ecx
    Push(c, c.eax);  // 00762FB8 push eax
    CallAt(c, R32(0x922188u), 0x00762FBF);  // 00762FB9 call [0x00922188]
    c.ebp = R32(c.esp + 0x34u);  // 00762FBF mov ebp, [esp+0x34]
    LoadSS(c, 2, R32(0x922EACu));  // 00762FC3 movss xmm2, dword ptr [0x00922EAC]
    c.esp = c.esp + 0x8u;  // 00762FCB add esp, 0x08
    W32(c.esp + 0x28u, c.ebp);  // 00762FCE mov [esp+0x28], ebp
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00762FD2 movss xmm0, dword ptr [esp+0x28]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    c.xmm[0] = X86Xmm{};  // 00762FDB xorps xmm0, xmm0
    SetHigh8(c.eax, LahfOf(fa, fb));  // 00762FDE lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00763005;  // 00762FE2 jnp 0x00763005
    W32(c.esp + 0x28u, c.ebp);  // 00762FE4 mov [esp+0x28], ebp
    if (c.xmm[0].f[0] > F(c.esp + 0x28u)) {  // 00762FED jbe 0x00762FF6
        c.eax = 0x1u;  // 00762FEF mov eax, 0x01
        goto loc_00762FF8;  // 00762FF4 jmp 0x00762FF8
    }
    c.eax = 0u;  // 00762FF6 xor eax, eax
loc_00762FF8:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00762FF8 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00762FFF lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00763017;  // 00763003 jnp 0x00763017
loc_00763005:
    LoadSS(c, 1, R32(0x83EBA8u));  // 00763005 movss xmm1, dword ptr [0x0083EBA8]
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0076300D movss [esp+0x2C], xmm1
    c.ebp = R32(c.esp + 0x2Cu);  // 00763013 mov ebp, [esp+0x2C]
loc_00763017:
    c.ebx = R32(c.esp + 0x30u);  // 00763017 mov ebx, [esp+0x30]
    W32(c.esp + 0x2Cu, c.ebx);  // 0076301B mov [esp+0x2C], ebx
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0076301F movss xmm1, dword ptr [esp+0x2C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 00763028 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0076304F;  // 0076302C jnp 0x0076304F
    W32(c.esp + 0x2Cu, c.ebx);  // 0076302E mov [esp+0x2C], ebx
    if (c.xmm[0].f[0] > F(c.esp + 0x2Cu)) {  // 00763037 jbe 0x00763040
        c.eax = 0x1u;  // 00763039 mov eax, 0x01
        goto loc_00763042;  // 0076303E jmp 0x00763042
    }
    c.eax = 0u;  // 00763040 xor eax, eax
loc_00763042:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00763042 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00763049 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00763061;  // 0076304D jnp 0x00763061
loc_0076304F:
    LoadSS(c, 0, R32(0x83ECE8u));  // 0076304F movss xmm0, dword ptr [0x0083ECE8]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00763057 movss [esp+0x30], xmm0
    c.ebx = R32(c.esp + 0x30u);  // 0076305D mov ebx, [esp+0x30]
loc_00763061:
    c.esi = R32(c.esp + 0x20u);  // 00763061 mov esi, [esp+0x20]
    c.edi = 0xCBB3B1A5u;  // 00763065 mov edi, 0xCBB3B1A5
    c.ebx = c.ebx;  // 0076306A lea ebx, [ebx]
loc_00763070:
    Push(c, 0x0u);  // 00763070 push 0x00
    Push(c, 0x0u);  // 00763072 push 0x00
    Push(c, 0xCBB3B1A5u);  // 00763074 push 0xCBB3B1A5
    c.edx = c.esp + 0x30u;  // 00763079 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0076307D push edx
    Push(c, c.esi);  // 0076307E push esi
    CallAt(c, R32(0x9221DCu), 0x00763085);  // 0076307F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00763085 add esp, 0x14
    Push(c, c.edi);  // 00763088 push edi
    Push(c, c.ecx);  // 00763089 push ecx
    c.eax = c.esp;  // 0076308A mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0076308C mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 00763090 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00763097);  // 00763092 call 0x0011E570
    Push(c, c.ebx);  // 00763097 push ebx
    Push(c, c.ebp);  // 00763098 push ebp
    CallAt(c, R32(0x922238u), 0x0076309F);  // 00763099 call [0x00922238]
    FstpF(c, c.esp + 0x3Cu);  // 0076309F fstp [esp+0x3C]
    c.eax = R32(c.esp + 0x3Cu);  // 007630A3 mov eax, [esp+0x3C]
    Push(c, c.eax);  // 007630A7 push eax
    CallAt(c, 0x0011E4F0, 0x007630AD);  // 007630A8 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 007630AD add esp, 0x14
    goto loc_00763070;  // 007630B0 jmp 0x00763070
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00760540) { decomp::BroLvl_buchholz_SetCharacterModels_WaitFrames_760540(ctx); }
DECOMP_FUNC(00764FA0) { decomp::BroLvl_buchholz_WaitNotify_764FA0(ctx); }
DECOMP_FUNC(00767590) { decomp::BroLvl_buchholz_WaitLoop_767590(ctx); }
DECOMP_FUNC(0076CDD0) { decomp::BroLvl_buchholz_RunOn_76CDD0(ctx); }
DECOMP_FUNC(0076CFC0) { decomp::BroLvl_buchholz_BroScr_PanzerIVSetup_BUCHHOLZ_RunOn_76CFC0(ctx); }
DECOMP_FUNC(0076ED60) { decomp::BroLvl_buchholz_WaitLoop_76ED60(ctx); }
DECOMP_FUNC(00774C30) { decomp::BroLvl_buchholz_Wait_774C30(ctx); }
DECOMP_FUNC(00775280) { decomp::BroLvl_buchholz_WaitLoop_775280(ctx); }
DECOMP_FUNC(00778710) { decomp::BroLvl_buchholz_WaitLoop_778710(ctx); }
DECOMP_FUNC(0077A680) { decomp::BroLvl_buchholz_WaitTillLoop_77A680(ctx); }
DECOMP_FUNC(0077F0C0) { decomp::BroLvl_buchholz_Ev3BarnAttackersLine_Wait_77F0C0(ctx); }
DECOMP_FUNC(00780400) { decomp::BroLvl_buchholz_RunOnLoop_780400(ctx); }
DECOMP_FUNC(00782540) { decomp::BroLvl_buchholz_WaitTill_782540(ctx); }
DECOMP_FUNC(00762F80) { decomp::BroLvl_buchholz_WaitTillLoop_762F80(ctx); }
