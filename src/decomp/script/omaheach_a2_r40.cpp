// script / OMAHEACH mission section, agent 2 round 40: omaheach level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_omaha_beach_B1CeilingDust (00692770): calls the script interface's GScr_GetEntArray ("trigger_b1_dust_1"), the script interface's GScr_IsTouching, the script interface's GScr_GetEntArray ("dust_ceiling_lg", "origin_dust_3"), the script interface's GScr_PlaySound, Scr_Wait, the script interface's GScr_GetEntArray ("dust_ceiling_lg", "origin_dust_4"), the script interface's GScr_PlaySound, the script interface's GScr_GetEntArray ("dust_ceiling_lg", "origin_dust_5"), the script interface's GScr_PlaySound, the script interface's GScr_GetEntArray ("dust_ceiling_lg", "origin_dust_1"), the script interface's GScr_PlaySound, Scr_Wait, the script interface's GScr_GetEntArray ("dust_ceiling_lg", "origin_dust_2"), the script interface's GScr_PlaySound; in an SEH frame, its script strings released
void BroLvl_omaha_beach_B1CeilingDust(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00692770 push 0xFFFFFFFF
    Push(c, 0x35B6ECu);  // 00692772 push 0x35B6EC
    c.eax = R32(c.fs_base);  // 00692777 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069277D push eax
    W32(c.fs_base, c.esp);  // 0069277E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00692785 sub esp, 0x10
    Push(c, c.esi);  // 00692788 push esi
    Push(c, c.edi);  // 00692789 push edi
    Push(c, 0x815A64u);  // 0069278A push 0x815A64
    c.ecx = c.esp + 0xCu;  // 0069278F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00692798);  // 00692793 call 0x0011EB50
    Push(c, 0x0u);  // 00692798 push 0x00
    Push(c, 0x0u);  // 0069279A push 0x00
    Push(c, 0x0u);  // 0069279C push 0x00
    c.eax = c.esp + 0x14u;  // 0069279E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 006927A2 push 0xD786B4C
    Push(c, c.eax);  // 006927A7 push eax
    W32(c.esp + 0x34u, 0x0u);  // 006927A8 mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x006927B6);  // 006927B0 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006927B6 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006927B9 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006927BC lea ecx, [esp+0x08]
    c.edi = c.eax;  // 006927C0 mov edi, eax
    W32(c.esp + 0x20u, c.esi);  // 006927C2 mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x006927CB);  // 006927C6 call 0x0011D640
    c.ecx = R32(0x921F94u);  // 006927CB mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x7F8u);  // 006927D1 mov eax, [ecx+0x7F8]
    Push(c, c.edi);  // 006927D7 push edi
    Push(c, c.eax);  // 006927D8 push eax
    CallAt(c, R32(0x922530u), 0x006927DF);  // 006927D9 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 006927DF add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006927E4 jz 0x00692A31
        Push(c, c.ebx);  // 006927EA push ebx
        Push(c, 0x7F6134u);  // 006927EB push 0x7F6134
        c.ecx = c.esp + 0x14u;  // 006927F0 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x006927F9);  // 006927F4 call 0x0011EB50
        c.ebx = 0x1u;  // 006927F9 mov ebx, 0x01
        Push(c, 0x815A54u);  // 006927FE push 0x815A54
        c.ecx = c.esp + 0x10u;  // 00692803 lea ecx, [esp+0x10]
        W32(c.esp + 0x28u, c.ebx);  // 00692807 mov [esp+0x28], ebx
        CallAt(c, 0x0011EB50, 0x00692810);  // 0069280B call 0x0011EB50
        Push(c, 0x0u);  // 00692810 push 0x00
        Push(c, 0x0u);  // 00692812 push 0x00
        Push(c, 0x0u);  // 00692814 push 0x00
        c.edx = c.esp + 0x18u;  // 00692816 lea edx, [esp+0x18]
        Push(c, 0xD786B4Cu);  // 0069281A push 0xD786B4C
        Push(c, c.edx);  // 0069281F push edx
        W8(c.esp + 0x38u, uint8_t(0x2u));  // 00692820 mov byte ptr [esp+0x38], 0x02
        CallAt(c, R32(0x9221C4u), 0x0069282B);  // 00692825 call [0x009221C4]
        Push(c, 0x0u);  // 0069282B push 0x00
        Push(c, 0x0u);  // 0069282D push 0x00
        Push(c, 0x0u);  // 0069282F push 0x00
        c.ecx = c.esp + 0x30u;  // 00692831 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 00692835 push ecx
        Push(c, c.eax);  // 00692836 push eax
        CallAt(c, R32(0x9221DCu), 0x0069283D);  // 00692837 call [0x009221DC]
        c.esp = c.esp + 0x28u;  // 0069283D add esp, 0x28
        c.ecx = c.esp + 0xCu;  // 00692840 lea ecx, [esp+0x0C]
        W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00692844 mov byte ptr [esp+0x24], bl
        CallAt(c, 0x0011D640, 0x0069284D);  // 00692848 call 0x0011D640
        c.ecx = c.esp + 0x10u;  // 0069284D lea ecx, [esp+0x10]
        W32(c.esp + 0x24u, c.esi);  // 00692851 mov [esp+0x24], esi
        CallAt(c, 0x0011D640, 0x0069285A);  // 00692855 call 0x0011D640
        Push(c, 0x3DCCCCCDu);  // 0069285A push 0x3DCCCCCD
        CallAt(c, 0x0011E4F0, 0x00692864);  // 0069285F call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00692864 add esp, 0x04
        Push(c, 0x7F6134u);  // 00692867 push 0x7F6134
        c.ecx = c.esp + 0x10u;  // 0069286C lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x00692875);  // 00692870 call 0x0011EB50
        c.ebx = 0x3u;  // 00692875 mov ebx, 0x03
        Push(c, 0x815A44u);  // 0069287A push 0x815A44
        c.ecx = c.esp + 0x14u;  // 0069287F lea ecx, [esp+0x14]
        W32(c.esp + 0x28u, c.ebx);  // 00692883 mov [esp+0x28], ebx
        CallAt(c, 0x0011EB50, 0x0069288C);  // 00692887 call 0x0011EB50
        Push(c, 0x0u);  // 0069288C push 0x00
        Push(c, 0x0u);  // 0069288E push 0x00
        Push(c, 0x0u);  // 00692890 push 0x00
        c.edx = c.esp + 0x1Cu;  // 00692892 lea edx, [esp+0x1C]
        Push(c, 0xD786B4Cu);  // 00692896 push 0xD786B4C
        Push(c, c.edx);  // 0069289B push edx
        W8(c.esp + 0x38u, uint8_t(0x4u));  // 0069289C mov byte ptr [esp+0x38], 0x04
        CallAt(c, R32(0x9221C4u), 0x006928A7);  // 006928A1 call [0x009221C4]
        Push(c, 0x0u);  // 006928A7 push 0x00
        Push(c, 0x0u);  // 006928A9 push 0x00
        Push(c, 0x0u);  // 006928AB push 0x00
        c.ecx = c.esp + 0x2Cu;  // 006928AD lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 006928B1 push ecx
        Push(c, c.eax);  // 006928B2 push eax
        CallAt(c, R32(0x9221DCu), 0x006928B9);  // 006928B3 call [0x009221DC]
        c.esp = c.esp + 0x28u;  // 006928B9 add esp, 0x28
        c.ecx = c.esp + 0x10u;  // 006928BC lea ecx, [esp+0x10]
        W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 006928C0 mov byte ptr [esp+0x24], bl
        CallAt(c, 0x0011D640, 0x006928C9);  // 006928C4 call 0x0011D640
        c.ecx = c.esp + 0xCu;  // 006928C9 lea ecx, [esp+0x0C]
        W32(c.esp + 0x24u, c.esi);  // 006928CD mov [esp+0x24], esi
        CallAt(c, 0x0011D640, 0x006928D6);  // 006928D1 call 0x0011D640
        Push(c, 0x7F6134u);  // 006928D6 push 0x7F6134
        c.ecx = c.esp + 0x10u;  // 006928DB lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x006928E4);  // 006928DF call 0x0011EB50
        c.ebx = 0x5u;  // 006928E4 mov ebx, 0x05
        Push(c, 0x815A34u);  // 006928E9 push 0x815A34
        c.ecx = c.esp + 0x14u;  // 006928EE lea ecx, [esp+0x14]
        W32(c.esp + 0x28u, c.ebx);  // 006928F2 mov [esp+0x28], ebx
        CallAt(c, 0x0011EB50, 0x006928FB);  // 006928F6 call 0x0011EB50
        Push(c, 0x0u);  // 006928FB push 0x00
        W8(c.esp + 0x28u, uint8_t(0x6u));  // 006928FD mov byte ptr [esp+0x28], 0x06
        Push(c, 0x0u);  // 00692902 push 0x00
        Push(c, 0x0u);  // 00692904 push 0x00
        c.edx = c.esp + 0x1Cu;  // 00692906 lea edx, [esp+0x1C]
        Push(c, 0xD786B4Cu);  // 0069290A push 0xD786B4C
        Push(c, c.edx);  // 0069290F push edx
        CallAt(c, R32(0x9221C4u), 0x00692916);  // 00692910 call [0x009221C4]
        Push(c, 0x0u);  // 00692916 push 0x00
        Push(c, 0x0u);  // 00692918 push 0x00
        Push(c, 0x0u);  // 0069291A push 0x00
        c.ecx = c.esp + 0x2Cu;  // 0069291C lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 00692920 push ecx
        Push(c, c.eax);  // 00692921 push eax
        CallAt(c, R32(0x9221DCu), 0x00692928);  // 00692922 call [0x009221DC]
        c.esp = c.esp + 0x28u;  // 00692928 add esp, 0x28
        c.ecx = c.esp + 0x10u;  // 0069292B lea ecx, [esp+0x10]
        W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0069292F mov byte ptr [esp+0x24], bl
        CallAt(c, 0x0011D640, 0x00692938);  // 00692933 call 0x0011D640
        c.ecx = c.esp + 0xCu;  // 00692938 lea ecx, [esp+0x0C]
        W32(c.esp + 0x24u, c.esi);  // 0069293C mov [esp+0x24], esi
        CallAt(c, 0x0011D640, 0x00692945);  // 00692940 call 0x0011D640
        Push(c, 0x7F6134u);  // 00692945 push 0x7F6134
        c.ecx = c.esp + 0x10u;  // 0069294A lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x00692953);  // 0069294E call 0x0011EB50
        c.ebx = 0x7u;  // 00692953 mov ebx, 0x07
        Push(c, 0x815A24u);  // 00692958 push 0x815A24
        c.ecx = c.esp + 0x14u;  // 0069295D lea ecx, [esp+0x14]
        W32(c.esp + 0x28u, c.ebx);  // 00692961 mov [esp+0x28], ebx
        CallAt(c, 0x0011EB50, 0x0069296A);  // 00692965 call 0x0011EB50
        Push(c, 0x0u);  // 0069296A push 0x00
        Push(c, 0x0u);  // 0069296C push 0x00
        Push(c, 0x0u);  // 0069296E push 0x00
        c.edx = c.esp + 0x1Cu;  // 00692970 lea edx, [esp+0x1C]
        Push(c, 0xD786B4Cu);  // 00692974 push 0xD786B4C
        Push(c, c.edx);  // 00692979 push edx
        W8(c.esp + 0x38u, uint8_t(0x8u));  // 0069297A mov byte ptr [esp+0x38], 0x08
        CallAt(c, R32(0x9221C4u), 0x00692985);  // 0069297F call [0x009221C4]
        Push(c, 0x0u);  // 00692985 push 0x00
        Push(c, 0x0u);  // 00692987 push 0x00
        Push(c, 0x0u);  // 00692989 push 0x00
        c.ecx = c.esp + 0x2Cu;  // 0069298B lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0069298F push ecx
        Push(c, c.eax);  // 00692990 push eax
        CallAt(c, R32(0x9221DCu), 0x00692997);  // 00692991 call [0x009221DC]
        c.esp = c.esp + 0x28u;  // 00692997 add esp, 0x28
        c.ecx = c.esp + 0x10u;  // 0069299A lea ecx, [esp+0x10]
        W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0069299E mov byte ptr [esp+0x24], bl
        CallAt(c, 0x0011D640, 0x006929A7);  // 006929A2 call 0x0011D640
        c.ecx = c.esp + 0xCu;  // 006929A7 lea ecx, [esp+0x0C]
        W32(c.esp + 0x24u, c.esi);  // 006929AB mov [esp+0x24], esi
        CallAt(c, 0x0011D640, 0x006929B4);  // 006929AF call 0x0011D640
        Push(c, 0x3DCCCCCDu);  // 006929B4 push 0x3DCCCCCD
        CallAt(c, 0x0011E4F0, 0x006929BE);  // 006929B9 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006929BE add esp, 0x04
        Push(c, 0x7F6134u);  // 006929C1 push 0x7F6134
        c.ecx = c.esp + 0x1Cu;  // 006929C6 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x006929CF);  // 006929CA call 0x0011EB50
        c.ebx = 0x9u;  // 006929CF mov ebx, 0x09
        Push(c, 0x815A14u);  // 006929D4 push 0x815A14
        c.ecx = c.esp + 0x18u;  // 006929D9 lea ecx, [esp+0x18]
        W32(c.esp + 0x28u, c.ebx);  // 006929DD mov [esp+0x28], ebx
        CallAt(c, 0x0011EB50, 0x006929E6);  // 006929E1 call 0x0011EB50
        Push(c, 0x0u);  // 006929E6 push 0x00
        Push(c, 0x0u);  // 006929E8 push 0x00
        Push(c, 0x0u);  // 006929EA push 0x00
        c.edx = c.esp + 0x20u;  // 006929EC lea edx, [esp+0x20]
        Push(c, 0xD786B4Cu);  // 006929F0 push 0xD786B4C
        Push(c, c.edx);  // 006929F5 push edx
        W8(c.esp + 0x38u, uint8_t(0xAu));  // 006929F6 mov byte ptr [esp+0x38], 0x0A
        CallAt(c, R32(0x9221C4u), 0x00692A01);  // 006929FB call [0x009221C4]
        Push(c, 0x0u);  // 00692A01 push 0x00
        Push(c, 0x0u);  // 00692A03 push 0x00
        Push(c, 0x0u);  // 00692A05 push 0x00
        c.ecx = c.esp + 0x38u;  // 00692A07 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 00692A0B push ecx
        Push(c, c.eax);  // 00692A0C push eax
        CallAt(c, R32(0x9221DCu), 0x00692A13);  // 00692A0D call [0x009221DC]
        c.esp = c.esp + 0x28u;  // 00692A13 add esp, 0x28
        W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00692A16 mov byte ptr [esp+0x24], bl
        c.ecx = c.esp + 0x14u;  // 00692A1A lea ecx, [esp+0x14]
        CallAt(c, 0x0011D640, 0x00692A23);  // 00692A1E call 0x0011D640
        c.ecx = c.esp + 0x18u;  // 00692A23 lea ecx, [esp+0x18]
        W32(c.esp + 0x24u, c.esi);  // 00692A27 mov [esp+0x24], esi
        CallAt(c, 0x0011D640, 0x00692A30);  // 00692A2B call 0x0011D640
        c.ebx = Pop(c);  // 00692A30 pop ebx
    }
    c.ecx = R32(c.esp + 0x18u);  // 00692A31 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00692A35 pop edi
    c.esi = Pop(c);  // 00692A36 pop esi
    W32(c.fs_base, c.ecx);  // 00692A37 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00692A3E add esp, 0x1C
    return Ret(c);  // 00692A41 ret
}

// BroLvl_omaheach_ScrEnt_GetScriptNoteworthy_GetOrigin_script_origin (00694CC0): calls ScrCall_ScrEnt_GetScriptNoteworthy, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_PlaySound ("barricade_blow"), Scr_WaitFrames, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_DistanceSquared, Mission_StartThread13D650, the script interface's GScr_Delete, the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's GScr_Delete, Scr_WaitFrames, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_omaheach_ScrEnt_GetScriptNoteworthy_GetOrigin_script_origin(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 00694CC0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00694CC6 push 0xFFFFFFFF
    Push(c, 0x35B8F8u);  // 00694CC8 push 0x35B8F8
    Push(c, c.eax);  // 00694CCD push eax
    W32(c.fs_base, c.esp);  // 00694CCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 00694CD5 sub esp, 0x4C
    Push(c, c.ebx);  // 00694CD8 push ebx
    Push(c, c.esi);  // 00694CD9 push esi
    c.eax = c.esp + 0x8u;  // 00694CDA lea eax, [esp+0x08]
    Push(c, c.eax);  // 00694CDE push eax
    c.ecx = c.esp + 0x68u;  // 00694CDF lea ecx, [esp+0x68]
    CallAt(c, 0x0011A0D0, 0x00694CE8);  // 00694CE3 call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x8u;  // 00694CEB lea ecx, [esp+0x08]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00694CEF setnz bl
    CallAt(c, 0x0011D640, 0x00694CF7);  // 00694CF2 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00694CF9 jz 0x00694F26
        Push(c, 0x83AB88u);  // 00694CFF push 0x83AB88
        c.ecx = c.esp + 0xCu;  // 00694D04 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x00694D0D);  // 00694D08 call 0x0011EB50
        c.ebx = R32(c.esp + 0x64u);  // 00694D0D mov ebx, [esp+0x64]
        c.ecx = c.esp + 0x18u;  // 00694D11 lea ecx, [esp+0x18]
        Push(c, c.ebx);  // 00694D15 push ebx
        Push(c, c.ecx);  // 00694D16 push ecx
        W32(c.esp + 0x64u, 0x0u);  // 00694D17 mov dword ptr [esp+0x64], 0x00
        CallAt(c, R32(0x922B20u), 0x00694D25);  // 00694D1F call [0x00922B20]
        c.edx = R32(c.eax);  // 00694D25 mov edx, [eax]
        W32(c.esp + 0x14u, c.edx);  // 00694D27 mov [esp+0x14], edx
        c.ecx = R32(c.eax + 0x4u);  // 00694D2B mov ecx, [eax+0x04]
        W32(c.esp + 0x18u, c.ecx);  // 00694D2E mov [esp+0x18], ecx
        c.edx = R32(c.eax + 0x8u);  // 00694D32 mov edx, [eax+0x08]
        Push(c, 0x0u);  // 00694D35 push 0x00
        c.eax = c.esp + 0x18u;  // 00694D37 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00694D3B push eax
        c.ecx = c.esp + 0x18u;  // 00694D3C lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00694D40 push ecx
        W32(c.esp + 0x28u, c.edx);  // 00694D41 mov [esp+0x28], edx
        CallAt(c, R32(0x9222F0u), 0x00694D4B);  // 00694D45 call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 00694D4B add esp, 0x14
        c.ecx = c.esp + 0x8u;  // 00694D4E lea ecx, [esp+0x08]
        c.esi = c.eax;  // 00694D52 mov esi, eax
        W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 00694D54 mov dword ptr [esp+0x5C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00694D61);  // 00694D5C call 0x0011D640
        Push(c, 0x815D5Cu);  // 00694D61 push 0x815D5C
        c.ecx = c.esp + 0xCu;  // 00694D66 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x00694D6F);  // 00694D6A call 0x0011EB50
        Push(c, 0x0u);  // 00694D6F push 0x00
        Push(c, 0x0u);  // 00694D71 push 0x00
        Push(c, 0x8162DC8Du);  // 00694D73 push 0x8162DC8D
        c.edx = c.esp + 0x14u;  // 00694D78 lea edx, [esp+0x14]
        Push(c, c.edx);  // 00694D7C push edx
        Push(c, c.esi);  // 00694D7D push esi
        W32(c.esp + 0x70u, 0x1u);  // 00694D7E mov dword ptr [esp+0x70], 0x01
        CallAt(c, R32(0x9221DCu), 0x00694D8C);  // 00694D86 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 00694D8C add esp, 0x14
        c.ecx = c.esp + 0x8u;  // 00694D8F lea ecx, [esp+0x08]
        W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 00694D93 mov dword ptr [esp+0x5C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00694DA0);  // 00694D9B call 0x0011D640
        Push(c, 0x0u);  // 00694DA0 push 0x00
        CallAt(c, 0x0011E540, 0x00694DA7);  // 00694DA2 call 0x0011E540
        c.eax = c.esp + 0x34u;  // 00694DA7 lea eax, [esp+0x34]
        Push(c, c.esi);  // 00694DAB push esi
        Push(c, c.eax);  // 00694DAC push eax
        CallAt(c, R32(0x922B20u), 0x00694DB3);  // 00694DAD call [0x00922B20]
        c.ecx = R32(c.eax);  // 00694DB3 mov ecx, [eax]
        W32(c.esp + 0x18u, c.ecx);  // 00694DB5 mov [esp+0x18], ecx
        c.edx = R32(c.eax + 0x4u);  // 00694DB9 mov edx, [eax+0x04]
        c.ecx = R32(0x921FA8u);  // 00694DBC mov ecx, [0x00921FA8]
        W32(c.esp + 0x1Cu, c.edx);  // 00694DC2 mov [esp+0x1C], edx
        c.eax = R32(c.eax + 0x8u);  // 00694DC6 mov eax, [eax+0x08]
        Push(c, c.ecx);  // 00694DC9 push ecx
        c.edx = c.esp + 0x4Cu;  // 00694DCA lea edx, [esp+0x4C]
        Push(c, c.edx);  // 00694DCE push edx
        W32(c.esp + 0x28u, c.eax);  // 00694DCF mov [esp+0x28], eax
        CallAt(c, R32(0x922B20u), 0x00694DD9);  // 00694DD3 call [0x00922B20]
        c.ecx = R32(c.eax);  // 00694DD9 mov ecx, [eax]
        W32(c.esp + 0x2Cu, c.ecx);  // 00694DDB mov [esp+0x2C], ecx
        c.edx = R32(c.eax + 0x4u);  // 00694DDF mov edx, [eax+0x04]
        W32(c.esp + 0x30u, c.edx);  // 00694DE2 mov [esp+0x30], edx
        c.eax = R32(c.eax + 0x8u);  // 00694DE6 mov eax, [eax+0x08]
        c.ecx = c.esp + 0x20u;  // 00694DE9 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 00694DED push ecx
        c.edx = c.esp + 0x30u;  // 00694DEE lea edx, [esp+0x30]
        Push(c, c.edx);  // 00694DF2 push edx
        W32(c.esp + 0x3Cu, c.eax);  // 00694DF3 mov [esp+0x3C], eax
        CallAt(c, R32(0x92226Cu), 0x00694DFD);  // 00694DF7 call [0x0092226C]
        x87_push(c, double(F(0x815D58u)));  // 00694DFD fld [0x00815D58]
        c.esp = c.esp + 0x1Cu;  // 00694E03 add esp, 0x1C
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00694E06 fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00694E08 fstp st0
        if (da > db) {  // 00694E0A jbe 0x00694E94
            Push(c, c.ecx);  // 00694E10 push ecx
            c.ecx = c.esp;  // 00694E11 mov ecx, esp
            W32(c.esp + 0xCu, c.esp);  // 00694E13 mov [esp+0x0C], esp
            Push(c, 0x922E90u);  // 00694E17 push 0x922E90
            CallAt(c, 0x0011D5E0, 0x00694E21);  // 00694E1C call 0x0011D5E0
            Push(c, c.ecx);  // 00694E21 push ecx
            c.eax = c.esp;  // 00694E22 mov eax, esp
            W32(c.eax, 0x1u);  // 00694E24 mov dword ptr [eax], 0x01
            W32(c.esp + 0x10u, c.esp);  // 00694E2A mov [esp+0x10], esp
            Push(c, c.ecx);  // 00694E2E push ecx
            c.eax = c.esp;  // 00694E2F mov eax, esp
            W32(c.eax, 0x5u);  // 00694E31 mov dword ptr [eax], 0x05
            W32(c.esp + 0x14u, c.esp);  // 00694E37 mov [esp+0x14], esp
            Push(c, c.ecx);  // 00694E3B push ecx
            c.eax = c.esp;  // 00694E3C mov eax, esp
            W32(c.eax, 0xAu);  // 00694E3E mov dword ptr [eax], 0x0A
            W32(c.esp + 0x18u, c.esp);  // 00694E44 mov [esp+0x18], esp
            Push(c, c.ecx);  // 00694E48 push ecx
            c.eax = c.esp;  // 00694E49 mov eax, esp
            W32(c.eax, 0x28u);  // 00694E4B mov dword ptr [eax], 0x28
            W32(c.esp + 0x1Cu, c.esp);  // 00694E51 mov [esp+0x1C], esp
            Push(c, c.ecx);  // 00694E55 push ecx
            c.eax = c.esp;  // 00694E56 mov eax, esp
            W32(c.esp + 0x20u, c.esp);  // 00694E58 mov [esp+0x20], esp
            Push(c, c.ecx);  // 00694E5C push ecx
            W32(c.eax, 0x3u);  // 00694E5D mov dword ptr [eax], 0x03
            c.ecx = R32(0x921FA8u);  // 00694E63 mov ecx, [0x00921FA8]
            c.eax = c.esp;  // 00694E69 mov eax, esp
            W32(c.esp + 0x24u, c.esp);  // 00694E6B mov [esp+0x24], esp
            W32(c.eax, c.ecx);  // 00694E6F mov [eax], ecx
            CallAt(c, 0x00145000, 0x00694E76);  // 00694E71 call 0x00145000
            c.esp = c.esp + 0x1Cu;  // 00694E76 add esp, 0x1C
            Push(c, c.ebx);  // 00694E79 push ebx
            CallAt(c, R32(0x922540u), 0x00694E80);  // 00694E7A call [0x00922540]
            c.esp = c.esp + 0x4u;  // 00694E80 add esp, 0x04
            c.ecx = R32(c.esp + 0x54u);  // 00694E83 mov ecx, [esp+0x54]
            W32(c.fs_base, c.ecx);  // 00694E87 mov fs:[0x00000000], ecx
            c.esi = Pop(c);  // 00694E8E pop esi
            c.ebx = Pop(c);  // 00694E8F pop ebx
            c.esp = c.esp + 0x58u;  // 00694E90 add esp, 0x58
            return Ret(c);  // 00694E93 ret
        }
        c.edx = c.esp + 0x3Cu;  // 00694E94 lea edx, [esp+0x3C]
        Push(c, c.esi);  // 00694E98 push esi
        Push(c, c.edx);  // 00694E99 push edx
        CallAt(c, R32(0x922B20u), 0x00694EA0);  // 00694E9A call [0x00922B20]
        c.ecx = R32(c.eax);  // 00694EA0 mov ecx, [eax]
        W32(c.esp + 0x20u, c.ecx);  // 00694EA2 mov [esp+0x20], ecx
        c.edx = R32(c.eax + 0x4u);  // 00694EA6 mov edx, [eax+0x04]
        Push(c, 0x42C80000u);  // 00694EA9 push 0x42C80000
        Push(c, 0x43960000u);  // 00694EAE push 0x43960000
        W32(c.esp + 0x2Cu, c.edx);  // 00694EB3 mov [esp+0x2C], edx
        c.eax = R32(c.eax + 0x8u);  // 00694EB7 mov eax, [eax+0x08]
        c.ecx = c.esp + 0x28u;  // 00694EBA lea ecx, [esp+0x28]
        Push(c, 0x43800000u);  // 00694EBE push 0x43800000
        Push(c, c.ecx);  // 00694EC3 push ecx
        W32(c.esp + 0x38u, c.eax);  // 00694EC4 mov [esp+0x38], eax
        CallAt(c, R32(0x922428u), 0x00694ECE);  // 00694EC8 call [0x00922428]
        c.edx = c.esp + 0x60u;  // 00694ECE lea edx, [esp+0x60]
        Push(c, c.esi);  // 00694ED2 push esi
        Push(c, c.edx);  // 00694ED3 push edx
        CallAt(c, R32(0x922B20u), 0x00694EDA);  // 00694ED4 call [0x00922B20]
        c.ecx = R32(c.eax);  // 00694EDA mov ecx, [eax]
        W32(c.esp + 0x44u, c.ecx);  // 00694EDC mov [esp+0x44], ecx
        c.edx = R32(c.eax + 0x4u);  // 00694EE0 mov edx, [eax+0x04]
        Push(c, 0x44200000u);  // 00694EE3 push 0x44200000
        c.ecx = c.esp + 0x48u;  // 00694EE8 lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 00694EEC push ecx
        W32(c.esp + 0x50u, c.edx);  // 00694EED mov [esp+0x50], edx
        c.eax = R32(c.eax + 0x8u);  // 00694EF1 mov eax, [eax+0x08]
        Push(c, 0x40000000u);  // 00694EF4 push 0x40000000
        Push(c, 0x3E800000u);  // 00694EF9 push 0x3E800000
        W32(c.esp + 0x5Cu, c.eax);  // 00694EFE mov [esp+0x5C], eax
        CallAt(c, R32(0x922444u), 0x00694F08);  // 00694F02 call [0x00922444]
        c.esp = c.esp + 0x30u;  // 00694F08 add esp, 0x30
        Push(c, c.ebx);  // 00694F0B push ebx
        CallAt(c, R32(0x922540u), 0x00694F12);  // 00694F0C call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00694F12 add esp, 0x04
        c.ecx = R32(c.esp + 0x54u);  // 00694F15 mov ecx, [esp+0x54]
        W32(c.fs_base, c.ecx);  // 00694F19 mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 00694F20 pop esi
        c.ebx = Pop(c);  // 00694F21 pop ebx
        c.esp = c.esp + 0x58u;  // 00694F22 add esp, 0x58
        return Ret(c);  // 00694F25 ret
    }
    Push(c, 0x0u);  // 00694F26 push 0x00
    CallAt(c, 0x0011E540, 0x00694F2D);  // 00694F28 call 0x0011E540
    c.edx = R32(c.esp + 0x68u);  // 00694F2D mov edx, [esp+0x68]
    Push(c, c.edx);  // 00694F31 push edx
    CallAt(c, R32(0x922540u), 0x00694F38);  // 00694F32 call [0x00922540]
    c.ecx = R32(c.esp + 0x5Cu);  // 00694F38 mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x8u;  // 00694F3C add esp, 0x08
    c.esi = Pop(c);  // 00694F3F pop esi
    W32(c.fs_base, c.ecx);  // 00694F40 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00694F47 pop ebx
    c.esp = c.esp + 0x58u;  // 00694F48 add esp, 0x58
    return Ret(c);  // 00694F4B ret
}

// BroLvl_omaheach_EndOnString_GetEntArray_event3_raft_done (00696080): calls Scr_EndOnString ("event3_raft_done"), the script interface's GScr_GetEntArray ("raft_mortar2"), the script interface's GScr_GetEntArray ("raft_mortar1"), the script interface's GScr_GetEntArray ("raft"), the script interface's GScr_PlaySound ("lci_front_gun"), the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_SpawnTracer, Scr_Wait, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_SpawnTracer, Scr_Wait, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_SpawnTracer, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_omaheach_EndOnString_GetEntArray_event3_raft_done(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00696080 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00696086 push 0xFFFFFFFF
    Push(c, 0x35BA90u);  // 00696088 push 0x35BA90
    Push(c, c.eax);  // 0069608D push eax
    c.eax = R32(0x921F94u);  // 0069608E mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 00696093 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xB8u;  // 0069609A sub esp, 0xB8
    ua = c.eax;
    Push(c, c.ebx);  // 006960A2 push ebx
    Push(c, c.ebp);  // 006960A3 push ebp
    Push(c, c.esi);  // 006960A4 push esi
    Push(c, c.edi);  // 006960A5 push edi
    if (ua != 0) {  // 006960A6 jz 0x006960AD
        c.ecx = c.eax + 0x4u;  // 006960A8 lea ecx, [eax+0x04]
        goto loc_006960AF;  // 006960AB jmp 0x006960AF
    }
    c.ecx = 0u;  // 006960AD xor ecx, ecx
loc_006960AF:
    Push(c, 0x815ED0u);  // 006960AF push 0x815ED0
    Push(c, c.ecx);  // 006960B4 push ecx
    c.ecx = R32(c.ecx);  // 006960B5 mov ecx, [ecx]
    c.eax = c.esp;  // 006960B7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006960B9 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006960BD mov [eax], ecx
    CallAt(c, 0x0011D930, 0x006960C4);  // 006960BF call 0x0011D930
    c.esp = c.esp + 0x8u;  // 006960C4 add esp, 0x08
    Push(c, 0x815E98u);  // 006960C7 push 0x815E98
    c.ecx = c.esp + 0x14u;  // 006960CC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006960D5);  // 006960D0 call 0x0011EB50
    Push(c, 0x0u);  // 006960D5 push 0x00
    Push(c, 0x0u);  // 006960D7 push 0x00
    Push(c, 0x0u);  // 006960D9 push 0x00
    c.edx = c.esp + 0x1Cu;  // 006960DB lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006960DF push 0xD786B4C
    Push(c, c.edx);  // 006960E4 push edx
    W32(c.esp + 0xE4u, 0x0u);  // 006960E5 mov dword ptr [esp+0xE4], 0x00
    CallAt(c, R32(0x9221C4u), 0x006960F6);  // 006960F0 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006960F6 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006960F9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006960FC lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00696100 mov edi, eax
    W32(c.esp + 0xD0u, c.esi);  // 00696102 mov [esp+0xD0], esi
    CallAt(c, 0x0011D640, 0x0069610E);  // 00696109 call 0x0011D640
    Push(c, 0x815EA8u);  // 0069610E push 0x815EA8
    c.ecx = c.esp + 0x14u;  // 00696113 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069611C);  // 00696117 call 0x0011EB50
    Push(c, 0x0u);  // 0069611C push 0x00
    Push(c, 0x0u);  // 0069611E push 0x00
    Push(c, 0x0u);  // 00696120 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00696122 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00696126 push 0xD786B4C
    Push(c, c.eax);  // 0069612B push eax
    W32(c.esp + 0xE4u, 0x1u);  // 0069612C mov dword ptr [esp+0xE4], 0x01
    CallAt(c, R32(0x9221C4u), 0x0069613D);  // 00696137 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069613D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00696140 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 00696144 mov ebx, eax
    W32(c.esp + 0xD0u, c.esi);  // 00696146 mov [esp+0xD0], esi
    CallAt(c, 0x0011D640, 0x00696152);  // 0069614D call 0x0011D640
    Push(c, 0x815EC8u);  // 00696152 push 0x815EC8
    c.ecx = c.esp + 0x14u;  // 00696157 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00696160);  // 0069615B call 0x0011EB50
    Push(c, 0x0u);  // 00696160 push 0x00
    Push(c, 0x0u);  // 00696162 push 0x00
    Push(c, 0x0u);  // 00696164 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00696166 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0069616A push 0xD786B4C
    Push(c, c.ecx);  // 0069616F push ecx
    W32(c.esp + 0xE4u, 0x2u);  // 00696170 mov dword ptr [esp+0xE4], 0x02
    CallAt(c, R32(0x9221C4u), 0x00696181);  // 0069617B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00696181 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00696184 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 00696188 mov ebp, eax
    W32(c.esp + 0xD0u, c.esi);  // 0069618A mov [esp+0xD0], esi
    CallAt(c, 0x0011D640, 0x00696196);  // 00696191 call 0x0011D640
    c.esi = R32(c.esp + 0xD8u);  // 00696196 mov esi, [esp+0xD8]
    c.ecx = c.ecx;  // 0069619D lea ecx, [ecx]
loc_006961A0:
    Push(c, 0x815EB8u);  // 006961A0 push 0x815EB8
    c.ecx = c.esp + 0x14u;  // 006961A5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006961AE);  // 006961A9 call 0x0011EB50
    Push(c, 0x0u);  // 006961AE push 0x00
    Push(c, 0x0u);  // 006961B0 push 0x00
    Push(c, 0x0u);  // 006961B2 push 0x00
    c.edx = c.esp + 0x1Cu;  // 006961B4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006961B8 push edx
    Push(c, c.esi);  // 006961B9 push esi
    W32(c.esp + 0xE4u, 0x3u);  // 006961BA mov dword ptr [esp+0xE4], 0x03
    CallAt(c, R32(0x9221DCu), 0x006961CB);  // 006961C5 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006961CB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006961CE lea ecx, [esp+0x10]
    W32(c.esp + 0xD0u, 0xFFFFFFFFu);  // 006961D2 mov dword ptr [esp+0xD0], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006961E2);  // 006961DD call 0x0011D640
    c.eax = c.esp + 0x80u;  // 006961E2 lea eax, [esp+0x80]
    Push(c, c.edi);  // 006961E9 push edi
    Push(c, c.eax);  // 006961EA push eax
    CallAt(c, R32(0x922B20u), 0x006961F1);  // 006961EB call [0x00922B20]
    c.ecx = R32(c.eax);  // 006961F1 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006961F3 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006961F6 mov eax, [eax+0x08]
    W32(c.esp + 0x1Cu, c.ecx);  // 006961F9 mov [esp+0x1C], ecx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 006961FD movss xmm0, dword ptr [esp+0x1C]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00696203 movss [esp+0x4C], xmm0
    W32(c.esp + 0x20u, c.edx);  // 00696209 mov [esp+0x20], edx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0069620D movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00696213 movss [esp+0x50], xmm0
    W32(c.esp + 0x24u, c.eax);  // 00696219 mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0069621D movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF4u));  // 00696223 addss xmm0, [0x007E5BF4]
    c.ecx = c.esp + 0xA0u;  // 0069622B lea ecx, [esp+0xA0]
    Push(c, c.esi);  // 00696232 push esi
    Push(c, c.ecx);  // 00696233 push ecx
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00696234 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x922B20u), 0x00696240);  // 0069623A call [0x00922B20]
    c.edx = R32(c.eax);  // 00696240 mov edx, [eax]
    W32(c.esp + 0x60u, c.edx);  // 00696242 mov [esp+0x60], edx
    c.ecx = R32(c.eax + 0x4u);  // 00696246 mov ecx, [eax+0x04]
    W32(c.esp + 0x64u, c.ecx);  // 00696249 mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x8u);  // 0069624D mov edx, [eax+0x08]
    c.eax = c.esp + 0x54u;  // 00696250 lea eax, [esp+0x54]
    Push(c, c.eax);  // 00696254 push eax
    c.ecx = c.esp + 0x64u;  // 00696255 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 00696259 push ecx
    W32(c.esp + 0x70u, c.edx);  // 0069625A mov [esp+0x70], edx
    CallAt(c, R32(0x922454u), 0x00696264);  // 0069625E call [0x00922454]
    Push(c, 0x3DCCCCCDu);  // 00696264 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0069626E);  // 00696269 call 0x0011E4F0
    c.edx = c.esp + 0xCCu;  // 0069626E lea edx, [esp+0xCC]
    Push(c, c.ebx);  // 00696275 push ebx
    Push(c, c.edx);  // 00696276 push edx
    CallAt(c, R32(0x922B20u), 0x0069627D);  // 00696277 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0069627D mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0069627F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00696282 mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.ecx);  // 00696285 mov [esp+0x44], ecx
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 00696289 movss xmm0, dword ptr [esp+0x44]
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0069628F movss [esp+0x8C], xmm0
    W32(c.esp + 0x48u, c.edx);  // 00696298 mov [esp+0x48], edx
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0069629C movss xmm0, dword ptr [esp+0x48]
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 006962A2 movss [esp+0x90], xmm0
    W32(c.esp + 0x4Cu, c.eax);  // 006962AB mov [esp+0x4C], eax
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 006962AF movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF4u));  // 006962B5 addss xmm0, [0x007E5BF4]
    c.ecx = c.esp + 0xB0u;  // 006962BD lea ecx, [esp+0xB0]
    Push(c, c.esi);  // 006962C4 push esi
    Push(c, c.ecx);  // 006962C5 push ecx
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 006962C6 movss [esp+0x9C], xmm0
    CallAt(c, R32(0x922B20u), 0x006962D5);  // 006962CF call [0x00922B20]
    c.edx = R32(c.eax);  // 006962D5 mov edx, [eax]
    W32(c.esp + 0x64u, c.edx);  // 006962D7 mov [esp+0x64], edx
    c.ecx = R32(c.eax + 0x4u);  // 006962DB mov ecx, [eax+0x04]
    W32(c.esp + 0x68u, c.ecx);  // 006962DE mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x8u);  // 006962E2 mov edx, [eax+0x08]
    c.eax = c.esp + 0x94u;  // 006962E5 lea eax, [esp+0x94]
    Push(c, c.eax);  // 006962EC push eax
    c.ecx = c.esp + 0x68u;  // 006962ED lea ecx, [esp+0x68]
    W32(c.esp + 0x70u, c.edx);  // 006962F1 mov [esp+0x70], edx
    Push(c, c.ecx);  // 006962F5 push ecx
    CallAt(c, R32(0x922454u), 0x006962FC);  // 006962F6 call [0x00922454]
    Push(c, 0x3DCCCCCDu);  // 006962FC push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00696306);  // 00696301 call 0x0011E4F0
    c.edx = c.esp + 0xDCu;  // 00696306 lea edx, [esp+0xDC]
    Push(c, c.ebp);  // 0069630D push ebp
    Push(c, c.edx);  // 0069630E push edx
    CallAt(c, R32(0x922B20u), 0x00696315);  // 0069630F call [0x00922B20]
    c.ecx = R32(c.eax);  // 00696315 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00696317 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0069631A mov eax, [eax+0x08]
    W32(c.esp + 0x6Cu, c.ecx);  // 0069631D mov [esp+0x6C], ecx
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 00696321 movss xmm0, dword ptr [esp+0x6C]
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 00696327 movss [esp+0x9C], xmm0
    c.esp = c.esp + 0x40u;  // 00696330 add esp, 0x40
    W32(c.esp + 0x30u, c.edx);  // 00696333 mov [esp+0x30], edx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00696337 movss xmm0, dword ptr [esp+0x30]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0069633D movss [esp+0x60], xmm0
    W32(c.esp + 0x34u, c.eax);  // 00696343 mov [esp+0x34], eax
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00696347 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF4u));  // 0069634D addss xmm0, [0x007E5BF4]
    c.ecx = c.esp + 0xBCu;  // 00696355 lea ecx, [esp+0xBC]
    Push(c, c.esi);  // 0069635C push esi
    Push(c, c.ecx);  // 0069635D push ecx
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0069635E movss [esp+0x6C], xmm0
    CallAt(c, R32(0x922B20u), 0x0069636A);  // 00696364 call [0x00922B20]
    c.edx = R32(c.eax);  // 0069636A mov edx, [eax]
    W32(c.esp + 0x7Cu, c.edx);  // 0069636C mov [esp+0x7C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00696370 mov ecx, [eax+0x04]
    W32(c.esp + 0x80u, c.ecx);  // 00696373 mov [esp+0x80], ecx
    c.edx = R32(c.eax + 0x8u);  // 0069637A mov edx, [eax+0x08]
    c.eax = c.esp + 0x64u;  // 0069637D lea eax, [esp+0x64]
    Push(c, c.eax);  // 00696381 push eax
    c.ecx = c.esp + 0x80u;  // 00696382 lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 00696389 push ecx
    W32(c.esp + 0x8Cu, c.edx);  // 0069638A mov [esp+0x8C], edx
    CallAt(c, R32(0x922454u), 0x00696397);  // 00696391 call [0x00922454]
    Push(c, 0x3DCCCCCDu);  // 00696397 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006963A1);  // 0069639C call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 006963A1 add esp, 0x14
    goto loc_006961A0;  // 006963A4 jmp 0x006961A0
}

// BroLvl_omaha_beach_PtBoatTurret (00696C40): calls Scr_EndOnString ("death"), the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("xmodel/v_ge_sea_pt-boat_turret"), the script interface's GScr_LinkToTagWithOffset ("tag_origin"), the script interface's GScr_SetEntFlag400, the script interface's ScrEnt_GetOrigin, Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, the script interface's 0x170E0 (2 times), the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, the script interface's 0x170E0, BroScr_VectorScale; in an SEH frame, its script strings released
void BroLvl_omaha_beach_PtBoatTurret(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 00696C40 push 0xFFFFFFFF
    Push(c, 0x35BB46u);  // 00696C42 push 0x35BB46
    c.eax = R32(c.fs_base);  // 00696C47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00696C4D push eax
    W32(c.fs_base, c.esp);  // 00696C4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x6Cu;  // 00696C55 sub esp, 0x6C
    LoadSS(c, 0, R32(0x922EB8u));  // 00696C58 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(0x921F94u);  // 00696C60 mov eax, [0x00921F94]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00696C65 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00696C6B movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00696C71 movss [esp+0x14], xmm0
    c.ecx = R32(c.eax + 0x908u);  // 00696C77 mov ecx, [eax+0x908]
    ua = c.ecx;
    Push(c, c.esi);  // 00696C7F push esi
    Push(c, c.edi);  // 00696C80 push edi
    if (ua == 0) goto loc_00696F4B;  // 00696C81 jz 0x00696F4B
    c.esi = R32(c.esp + 0x84u);  // 00696C87 mov esi, [esp+0x84]
    Push(c, 0x831F60u);  // 00696C8E push 0x831F60
    Push(c, c.ecx);  // 00696C93 push ecx
    c.eax = c.esp;  // 00696C94 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00696C96 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00696C9A mov [eax], esi
    CallAt(c, 0x0011D930, 0x00696CA1);  // 00696C9C call 0x0011D930
    LoadSS(c, 0, R32(0x83EB4Cu));  // 00696CA1 movss xmm0, dword ptr [0x0083EB4C]
    c.esp = c.esp + 0x8u;  // 00696CA9 add esp, 0x08
    Push(c, 0x83AB98u);  // 00696CAC push 0x83AB98
    c.ecx = c.esp + 0x10u;  // 00696CB1 lea ecx, [esp+0x10]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00696CB5 movss [esp+0x0C], xmm0
    CallAt(c, 0x0011EB50, 0x00696CC0);  // 00696CBB call 0x0011EB50
    c.ecx = c.esp + 0x38u;  // 00696CC0 lea ecx, [esp+0x38]
    Push(c, c.esi);  // 00696CC4 push esi
    Push(c, c.ecx);  // 00696CC5 push ecx
    W32(c.esp + 0x84u, 0x0u);  // 00696CC6 mov dword ptr [esp+0x84], 0x00
    CallAt(c, R32(0x922B20u), 0x00696CD7);  // 00696CD1 call [0x00922B20]
    c.edx = R32(c.eax);  // 00696CD7 mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 00696CD9 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 00696CDD mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 00696CE0 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00696CE4 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 00696CE7 push 0x00
    c.eax = c.esp + 0x2Cu;  // 00696CE9 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00696CED push eax
    c.ecx = c.esp + 0x1Cu;  // 00696CEE lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00696CF2 push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 00696CF3 mov [esp+0x3C], edx
    CallAt(c, R32(0x9222F0u), 0x00696CFD);  // 00696CF7 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00696CFD add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00696D00 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00696D04 mov edi, eax
    W32(c.esp + 0x7Cu, 0xFFFFFFFFu);  // 00696D06 mov dword ptr [esp+0x7C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00696D13);  // 00696D0E call 0x0011D640
    Push(c, 0x815F48u);  // 00696D13 push 0x815F48
    c.ecx = c.esp + 0x10u;  // 00696D18 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00696D21);  // 00696D1C call 0x0011EB50
    Push(c, 0x0u);  // 00696D21 push 0x00
    c.edx = c.esp + 0x10u;  // 00696D23 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00696D27 push edx
    Push(c, c.edi);  // 00696D28 push edi
    W32(c.esp + 0x88u, 0x1u);  // 00696D29 mov dword ptr [esp+0x88], 0x01
    CallAt(c, R32(0x922548u), 0x00696D3A);  // 00696D34 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00696D3A add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00696D3D lea ecx, [esp+0x0C]
    W32(c.esp + 0x7Cu, 0xFFFFFFFFu);  // 00696D41 mov dword ptr [esp+0x7C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00696D4E);  // 00696D49 call 0x0011D640
    Push(c, 0x832B04u);  // 00696D4E push 0x832B04
    c.ecx = c.esp + 0x10u;  // 00696D53 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00696D5C);  // 00696D57 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EFC8u));  // 00696D5C movss xmm0, dword ptr [0x0083EFC8]
    Push(c, 0x0u);  // 00696D64 push 0x00
    c.eax = c.esp + 0x24u;  // 00696D66 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00696D6A push eax
    c.ecx = c.esp + 0x34u;  // 00696D6B lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00696D6F push ecx
    c.edx = c.esp + 0x18u;  // 00696D70 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00696D74 push edx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00696D75 movss [esp+0x30], xmm0
    c.xmm[0] = X86Xmm{};  // 00696D7B xorps xmm0, xmm0
    Push(c, c.esi);  // 00696D7E push esi
    Push(c, c.edi);  // 00696D7F push edi
    W32(c.esp + 0x94u, 0x2u);  // 00696D80 mov dword ptr [esp+0x94], 0x02
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00696D8B movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00696D91 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00696D97 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00696D9D movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00696DA3 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x9224F4u), 0x00696DAF);  // 00696DA9 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 00696DAF add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 00696DB2 lea ecx, [esp+0x0C]
    W32(c.esp + 0x7Cu, 0xFFFFFFFFu);  // 00696DB6 mov dword ptr [esp+0x7C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00696DC3);  // 00696DBE call 0x0011D640
    Push(c, c.edi);  // 00696DC3 push edi
    CallAt(c, R32(0x922568u), 0x00696DCA);  // 00696DC4 call [0x00922568]
    c.esp = c.esp + 0x4u;  // 00696DCA add esp, 0x04
    c.ecx = c.ecx;  // 00696DCD lea ecx, [ecx]
loc_00696DD0:
    c.eax = c.esp + 0x44u;  // 00696DD0 lea eax, [esp+0x44]
    Push(c, c.esi);  // 00696DD4 push esi
    Push(c, c.eax);  // 00696DD5 push eax
    CallAt(c, R32(0x922B20u), 0x00696DDC);  // 00696DD6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00696DDC mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 00696DDE mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00696DE2 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 00696DE5 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 00696DE9 mov eax, [eax+0x08]
    Push(c, 0x3F000000u);  // 00696DEC push 0x3F000000
    W32(c.esp + 0x28u, c.eax);  // 00696DF1 mov [esp+0x28], eax
    CallAt(c, 0x0011E4F0, 0x00696DFA);  // 00696DF5 call 0x0011E4F0
    c.ecx = c.esp + 0x5Cu;  // 00696DFA lea ecx, [esp+0x5C]
    Push(c, c.esi);  // 00696DFE push esi
    Push(c, c.ecx);  // 00696DFF push ecx
    CallAt(c, R32(0x922B20u), 0x00696E06);  // 00696E00 call [0x00922B20]
    c.edx = R32(c.eax);  // 00696E06 mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 00696E08 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 00696E0C mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 00696E0F mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 00696E13 mov edx, [eax+0x08]
    c.eax = c.esp + 0x40u;  // 00696E16 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00696E1A push eax
    c.ecx = c.esp + 0x2Cu;  // 00696E1B lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00696E1F push ecx
    W32(c.esp + 0x50u, c.edx);  // 00696E20 mov [esp+0x50], edx
    CallAt(c, R32(0x922268u), 0x00696E2A);  // 00696E24 call [0x00922268]
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00696E2A fadd [esp+0x24]
    Push(c, c.esi);  // 00696E2E push esi
    FstpF(c, c.esp + 0x28u);  // 00696E2F fstp [esp+0x28]
    CallAt(c, R32(0x922B38u), 0x00696E39);  // 00696E33 call [0x00922B38]
    x87_push(c, double(F(0x83EB20u)));  // 00696E39 fld [0x0083EB20]
    c.esp = c.esp + 0x20u;  // 00696E3F add esp, 0x20
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00696E42 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00696E44 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00696E46 fstp st0
    if (da > db) {  // 00696E48 jbe 0x00696E51
        c.eax = 0x1u;  // 00696E4A mov eax, 0x01
        goto loc_00696E53;  // 00696E4F jmp 0x00696E53
    }
    c.eax = 0u;  // 00696E51 xor eax, eax
loc_00696E53:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00696E53 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00696E5E lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00696DD0;  // 00696E62 jnp 0x00696DD0
    Push(c, c.esi);  // 00696E68 push esi
    CallAt(c, R32(0x922B38u), 0x00696E6F);  // 00696E69 call [0x00922B38]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00696E6F fstp st0
    c.edx = R32(c.esp + 0xCu);  // 00696E71 mov edx, [esp+0x0C]
    W32(c.esp + 0x10u, c.edx);  // 00696E75 mov [esp+0x10], edx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00696E79 movss xmm0, dword ptr [esp+0x10]
    c.esp = c.esp + 0x4u;  // 00696E7F add esp, 0x04
    if (c.xmm[0].f[0] > F(0x83EF04u)) {  // 00696E89 jbe 0x00696E92
        c.eax = 0x1u;  // 00696E8B mov eax, 0x01
        goto loc_00696E94;  // 00696E90 jmp 0x00696E94
    }
    c.eax = 0u;  // 00696E92 xor eax, eax
loc_00696E94:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00696E94 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00696E9F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00696DD0;  // 00696EA3 jnp 0x00696DD0
    c.eax = c.esp + 0x5Cu;  // 00696EA9 lea eax, [esp+0x5C]
    Push(c, c.esi);  // 00696EAD push esi
    Push(c, c.eax);  // 00696EAE push eax
    CallAt(c, R32(0x922BA0u), 0x00696EB5);  // 00696EAF call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00696EB5 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00696EB7 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x40u, c.ecx);  // 00696EBF mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 00696EC3 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 00696EC6 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 00696ECA mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 00696ECD lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00696ED1 push ecx
    c.edx = c.esp + 0x2Cu;  // 00696ED2 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00696ED6 push edx
    W32(c.esp + 0x50u, c.eax);  // 00696ED7 mov [esp+0x50], eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00696EDB movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00696EE1 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00696EE7 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922290u), 0x00696EF3);  // 00696EED call [0x00922290]
    Push(c, c.esi);  // 00696EF3 push esi
    CallAt(c, R32(0x922B38u), 0x00696EFA);  // 00696EF4 call [0x00922B38]
    c.edx = R32(c.esp + 0x34u);  // 00696EFA mov edx, [esp+0x34]
    { uint32_t ea = (uint32_t)(0x83EB88u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00696EFE fmul [0x0083EB88]
    c.esp = c.esp + 0x14u;  // 00696F04 add esp, 0x14
    FstpF(c, c.esp + 0x10u);  // 00696F07 fstp [esp+0x10]
    c.eax = R32(c.esp + 0x10u);  // 00696F0B mov eax, [esp+0x10]
    Push(c, c.eax);  // 00696F0F push eax
    c.eax = R32(c.esp + 0x28u);  // 00696F10 mov eax, [esp+0x28]
    c.esp = c.esp - 0xCu;  // 00696F14 sub esp, 0x0C
    c.ecx = c.esp;  // 00696F17 mov ecx, esp
    W32(c.ecx, c.edx);  // 00696F19 mov [ecx], edx
    c.edx = R32(c.esp + 0x38u);  // 00696F1B mov edx, [esp+0x38]
    W32(c.ecx + 0x4u, c.eax);  // 00696F1F mov [ecx+0x04], eax
    c.eax = c.esp + 0x78u;  // 00696F22 lea eax, [esp+0x78]
    Push(c, c.eax);  // 00696F26 push eax
    W32(c.ecx + 0x8u, c.edx);  // 00696F27 mov [ecx+0x08], edx
    CallAt(c, 0x00182270, 0x00696F2F);  // 00696F2A call 0x00182270
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00696F2F movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EF04u);  // 00696F35 subss xmm0, [0x0083EF04]
    c.esp = c.esp + 0x14u;  // 00696F3D add esp, 0x14
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00696F40 movss [esp+0x08], xmm0
    goto loc_00696DD0;  // 00696F46 jmp 0x00696DD0
loc_00696F4B:
    c.ecx = R32(c.esp + 0x74u);  // 00696F4B mov ecx, [esp+0x74]
    c.edi = Pop(c);  // 00696F4F pop edi
    W32(c.fs_base, c.ecx);  // 00696F50 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00696F57 pop esi
    c.esp = c.esp + 0x78u;  // 00696F58 add esp, 0x78
    return Ret(c);  // 00696F5B ret
}

// BroLvl_omaha_beach_SquadMortarNodes (00698450): calls the script interface's ScrSentient_SetFloat_18 (4 times), the script interface's GScr_GetNode ("targetname", "node_bloomfield_mortar"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "node_kelly_mortar"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "node_smith_mortar"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "node_hawkins_mortar"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, the script interface's GScr_SetGoalEntity (4 times), the script interface's ScrSentient_SetFloat_18 (4 times); sets to 1 the byte +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaha_beach_SquadMortarNodes(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00698450 push 0xFFFFFFFF
    Push(c, 0x35BD2Eu);  // 00698452 push 0x35BD2E
    c.eax = R32(c.fs_base);  // 00698457 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069845D push eax
    W32(c.fs_base, c.esp);  // 0069845E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00698465 sub esp, 0x18
    c.eax = R32(0x921F94u);  // 00698468 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x854u);  // 0069846D mov ecx, [eax+0x854]
    Push(c, c.ebx);  // 00698473 push ebx
    Push(c, c.esi);  // 00698474 push esi
    Push(c, 0x41000000u);  // 00698475 push 0x41000000
    Push(c, c.ecx);  // 0069847A push ecx
    CallAt(c, R32(0x922DF4u), 0x00698481);  // 0069847B call [0x00922DF4]
    c.edx = R32(0x921F94u);  // 00698481 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x840u);  // 00698487 mov eax, [edx+0x840]
    Push(c, 0x41000000u);  // 0069848D push 0x41000000
    Push(c, c.eax);  // 00698492 push eax
    CallAt(c, R32(0x922DF4u), 0x00698499);  // 00698493 call [0x00922DF4]
    c.ecx = R32(0x921F94u);  // 00698499 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x968u);  // 0069849F mov edx, [ecx+0x968]
    Push(c, 0x41000000u);  // 006984A5 push 0x41000000
    Push(c, c.edx);  // 006984AA push edx
    CallAt(c, R32(0x922DF4u), 0x006984B1);  // 006984AB call [0x00922DF4]
    c.eax = R32(0x921F94u);  // 006984B1 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x8A0u);  // 006984B6 mov ecx, [eax+0x8A0]
    Push(c, 0x41000000u);  // 006984BC push 0x41000000
    Push(c, c.ecx);  // 006984C1 push ecx
    CallAt(c, R32(0x922DF4u), 0x006984C8);  // 006984C2 call [0x00922DF4]
    c.esp = c.esp + 0x20u;  // 006984C8 add esp, 0x20
    Push(c, 0x82DDA8u);  // 006984CB push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006984D0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006984D9);  // 006984D4 call 0x0011EB50
    c.ebx = 0u;  // 006984D9 xor ebx, ebx
    Push(c, 0x816168u);  // 006984DB push 0x816168
    c.ecx = c.esp + 0x10u;  // 006984E0 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebx);  // 006984E4 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x006984ED);  // 006984E8 call 0x0011EB50
    Push(c, c.ebx);  // 006984ED push ebx
    Push(c, c.ebx);  // 006984EE push ebx
    c.edx = c.esp + 0x18u;  // 006984EF lea edx, [esp+0x18]
    Push(c, c.edx);  // 006984F3 push edx
    c.eax = c.esp + 0x18u;  // 006984F4 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006984F8 push eax
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 006984F9 mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221CCu), 0x00698504);  // 006984FE call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00698504 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00698507 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x8u, c.eax);  // 0069850C mov [esp+0x08], eax
    if (ua == ub) {  // 00698510 jnz 0x00698516
        W32(c.esp + 0x8u, c.ebx);  // 00698512 mov [esp+0x08], ebx
    }
    c.ecx = R32(0x921F94u);  // 00698516 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x854u);  // 0069851C mov eax, [ecx+0x854]
    c.edx = c.esp + 0x8u;  // 00698522 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00698526 push edx
    Push(c, c.eax);  // 00698527 push eax
    CallAt(c, R32(0x922688u), 0x0069852E);  // 00698528 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0069852E add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00698531 lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00698535 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0069853E);  // 00698539 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0069853E lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 00698542 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0069854B);  // 00698546 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0069854B push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 00698550 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00698559);  // 00698554 call 0x0011EB50
    Push(c, 0x816154u);  // 00698559 push 0x816154
    c.ecx = c.esp + 0x10u;  // 0069855E lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, 0x2u);  // 00698562 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011EB50, 0x0069856F);  // 0069856A call 0x0011EB50
    Push(c, c.ebx);  // 0069856F push ebx
    Push(c, c.ebx);  // 00698570 push ebx
    c.eax = c.esp + 0x10u;  // 00698571 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00698575 push eax
    c.ecx = c.esp + 0x18u;  // 00698576 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0069857A push ecx
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 0069857B mov byte ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221CCu), 0x00698586);  // 00698580 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00698586 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x10u, c.eax);  // 0069858B mov [esp+0x10], eax
    if (ua == ub) {  // 0069858F jnz 0x00698595
        W32(c.esp + 0x10u, c.ebx);  // 00698591 mov [esp+0x10], ebx
    }
    c.edx = R32(0x921F94u);  // 00698595 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x840u);  // 0069859B mov eax, [edx+0x840]
    c.ecx = c.esp + 0x10u;  // 006985A1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006985A5 push ecx
    Push(c, c.eax);  // 006985A6 push eax
    CallAt(c, R32(0x922688u), 0x006985AD);  // 006985A7 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006985AD add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 006985B0 lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 006985B4 mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D640, 0x006985BE);  // 006985B9 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 006985BE lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, c.esi);  // 006985C2 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x006985CB);  // 006985C6 call 0x0011D640
    Push(c, 0x82DDA8u);  // 006985CB push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 006985D0 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006985D9);  // 006985D4 call 0x0011EB50
    Push(c, 0x816140u);  // 006985D9 push 0x816140
    c.ecx = c.esp + 0x10u;  // 006985DE lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, 0x4u);  // 006985E2 mov dword ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011EB50, 0x006985EF);  // 006985EA call 0x0011EB50
    Push(c, c.ebx);  // 006985EF push ebx
    Push(c, c.ebx);  // 006985F0 push ebx
    c.edx = c.esp + 0x10u;  // 006985F1 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006985F5 push edx
    c.eax = c.esp + 0x18u;  // 006985F6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006985FA push eax
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 006985FB mov byte ptr [esp+0x38], 0x05
    CallAt(c, R32(0x9221CCu), 0x00698606);  // 00698600 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00698606 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x10u, c.eax);  // 0069860B mov [esp+0x10], eax
    if (ua == ub) {  // 0069860F jnz 0x00698615
        W32(c.esp + 0x10u, c.ebx);  // 00698611 mov [esp+0x10], ebx
    }
    c.ecx = R32(0x921F94u);  // 00698615 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x968u);  // 0069861B mov eax, [ecx+0x968]
    c.edx = c.esp + 0x10u;  // 00698621 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00698625 push edx
    Push(c, c.eax);  // 00698626 push eax
    CallAt(c, R32(0x922688u), 0x0069862D);  // 00698627 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0069862D add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00698630 lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t(0x4u));  // 00698634 mov byte ptr [esp+0x28], 0x04
    CallAt(c, 0x0011D640, 0x0069863E);  // 00698639 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0069863E lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, c.esi);  // 00698642 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0069864B);  // 00698646 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0069864B push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00698650 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00698659);  // 00698654 call 0x0011EB50
    Push(c, 0x81612Cu);  // 00698659 push 0x81612C
    c.ecx = c.esp + 0x1Cu;  // 0069865E lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, 0x6u);  // 00698662 mov dword ptr [esp+0x2C], 0x06
    CallAt(c, 0x0011EB50, 0x0069866F);  // 0069866A call 0x0011EB50
    Push(c, c.ebx);  // 0069866F push ebx
    Push(c, c.ebx);  // 00698670 push ebx
    c.eax = c.esp + 0x24u;  // 00698671 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00698675 push eax
    c.ecx = c.esp + 0x24u;  // 00698676 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0069867A push ecx
    W8(c.esp + 0x38u, uint8_t(0x7u));  // 0069867B mov byte ptr [esp+0x38], 0x07
    CallAt(c, R32(0x9221CCu), 0x00698686);  // 00698680 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00698686 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x14u, c.eax);  // 0069868B mov [esp+0x14], eax
    if (ua == ub) {  // 0069868F jnz 0x00698695
        W32(c.esp + 0x14u, c.ebx);  // 00698691 mov [esp+0x14], ebx
    }
    c.edx = R32(0x921F94u);  // 00698695 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8A0u);  // 0069869B mov eax, [edx+0x8A0]
    c.ecx = c.esp + 0x14u;  // 006986A1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006986A5 push ecx
    Push(c, c.eax);  // 006986A6 push eax
    CallAt(c, R32(0x922688u), 0x006986AD);  // 006986A7 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006986AD add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006986B0 lea ecx, [esp+0x18]
    W8(c.esp + 0x28u, uint8_t(0x6u));  // 006986B4 mov byte ptr [esp+0x28], 0x06
    CallAt(c, 0x0011D640, 0x006986BE);  // 006986B9 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 006986BE lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, c.esi);  // 006986C2 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x006986CB);  // 006986C6 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006986CB mov eax, [0x00921F94]
    if (c.eax != c.ebx) {  // 006986D2 jz 0x006986D7
        c.ebx = c.eax + 0x4u;  // 006986D4 lea ebx, [eax+0x04]
    }
    c.edx = R32(c.ebx);  // 006986D7 mov edx, [ebx]
    c.eax = 0x88BD964Fu;  // 006986D9 mov eax, 0x88BD964F
    Push(c, c.eax);  // 006986DE push eax
    Push(c, c.ecx);  // 006986DF push ecx
    c.eax = c.esp;  // 006986E0 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006986E2 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 006986E6 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006986ED);  // 006986E8 call 0x0011E570
    c.eax = R32(0x921FA8u);  // 006986ED mov eax, [0x00921FA8]
    c.ecx = R32(0x921F94u);  // 006986F2 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x854u);  // 006986F8 mov edx, [ecx+0x854]
    Push(c, c.eax);  // 006986FE push eax
    Push(c, c.edx);  // 006986FF push edx
    CallAt(c, R32(0x92268Cu), 0x00698706);  // 00698700 call [0x0092268C]
    c.eax = R32(0x921FA8u);  // 00698706 mov eax, [0x00921FA8]
    c.ecx = R32(0x921F94u);  // 0069870B mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x840u);  // 00698711 mov edx, [ecx+0x840]
    Push(c, c.eax);  // 00698717 push eax
    Push(c, c.edx);  // 00698718 push edx
    CallAt(c, R32(0x92268Cu), 0x0069871F);  // 00698719 call [0x0092268C]
    c.eax = R32(0x921FA8u);  // 0069871F mov eax, [0x00921FA8]
    c.ecx = R32(0x921F94u);  // 00698724 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x8A0u);  // 0069872A mov edx, [ecx+0x8A0]
    Push(c, c.eax);  // 00698730 push eax
    Push(c, c.edx);  // 00698731 push edx
    CallAt(c, R32(0x92268Cu), 0x00698738);  // 00698732 call [0x0092268C]
    c.eax = R32(0x921FA8u);  // 00698738 mov eax, [0x00921FA8]
    c.ecx = R32(0x921F94u);  // 0069873D mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x968u);  // 00698743 mov edx, [ecx+0x968]
    Push(c, c.eax);  // 00698749 push eax
    Push(c, c.edx);  // 0069874A push edx
    CallAt(c, R32(0x92268Cu), 0x00698751);  // 0069874B call [0x0092268C]
    c.eax = R32(0x921F94u);  // 00698751 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x854u);  // 00698756 mov ecx, [eax+0x854]
    Push(c, 0x42000000u);  // 0069875C push 0x42000000
    Push(c, c.ecx);  // 00698761 push ecx
    CallAt(c, R32(0x922DF4u), 0x00698768);  // 00698762 call [0x00922DF4]
    c.edx = R32(0x921F94u);  // 00698768 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x840u);  // 0069876E mov eax, [edx+0x840]
    Push(c, 0x42000000u);  // 00698774 push 0x42000000
    Push(c, c.eax);  // 00698779 push eax
    CallAt(c, R32(0x922DF4u), 0x00698780);  // 0069877A call [0x00922DF4]
    c.ecx = R32(0x921F94u);  // 00698780 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x968u);  // 00698786 mov edx, [ecx+0x968]
    Push(c, 0x42000000u);  // 0069878C push 0x42000000
    Push(c, c.edx);  // 00698791 push edx
    CallAt(c, R32(0x922DF4u), 0x00698798);  // 00698792 call [0x00922DF4]
    c.eax = R32(0x921F94u);  // 00698798 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x8A0u);  // 0069879D mov ecx, [eax+0x8A0]
    c.esp = c.esp + 0x40u;  // 006987A3 add esp, 0x40
    Push(c, 0x42000000u);  // 006987A6 push 0x42000000
    Push(c, c.ecx);  // 006987AB push ecx
    CallAt(c, R32(0x922DF4u), 0x006987B2);  // 006987AC call [0x00922DF4]
    c.ecx = R32(c.esp + 0x28u);  // 006987B2 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 006987B6 add esp, 0x08
    c.esi = Pop(c);  // 006987B9 pop esi
    W32(c.fs_base, c.ecx);  // 006987BA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006987C1 pop ebx
    c.esp = c.esp + 0x24u;  // 006987C2 add esp, 0x24
    return Ret(c);  // 006987C5 ret
}

// BroLvl_omaha_beach_First88MortarShell (00698A00): calls the script interface's GScr_GetEntArray ("origin_1st_88_plume"), the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_VectorToAngles, the script interface's GScr_GetCvarInt ("g_gravity"), the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, the script interface's GScr_GetTagOrigin ("tag_weapon_left", "script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("o_mil_mortarshell"), the script interface's GScr_RotateVelocity, the script interface's GScr_MoverMoveGravity, Scr_Wait, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_omaha_beach_First88MortarShell(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00698A00 push 0xFFFFFFFF
    Push(c, 0x35BD7Au);  // 00698A02 push 0x35BD7A
    c.eax = R32(c.fs_base);  // 00698A07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00698A0D push eax
    W32(c.fs_base, c.esp);  // 00698A0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 00698A15 sub esp, 0x5C
    Push(c, c.ebx);  // 00698A18 push ebx
    Push(c, c.esi);  // 00698A19 push esi
    Push(c, c.edi);  // 00698A1A push edi
    Push(c, 0x8159ECu);  // 00698A1B push 0x8159EC
    c.ecx = c.esp + 0x10u;  // 00698A20 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00698A29);  // 00698A24 call 0x0011EB50
    Push(c, 0x0u);  // 00698A29 push 0x00
    Push(c, 0x0u);  // 00698A2B push 0x00
    Push(c, 0x0u);  // 00698A2D push 0x00
    c.eax = c.esp + 0x18u;  // 00698A2F lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00698A33 push 0xD786B4C
    Push(c, c.eax);  // 00698A38 push eax
    W32(c.esp + 0x84u, 0x0u);  // 00698A39 mov dword ptr [esp+0x84], 0x00
    CallAt(c, R32(0x9221C4u), 0x00698A4A);  // 00698A44 call [0x009221C4]
    Push(c, c.eax);  // 00698A4A push eax
    c.ecx = c.esp + 0x5Cu;  // 00698A4B lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00698A4F push ecx
    CallAt(c, R32(0x922B20u), 0x00698A56);  // 00698A50 call [0x00922B20]
    c.edx = R32(c.eax);  // 00698A56 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00698A58 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 00698A5B mov [esp+0x48], edx
    c.edx = R32(c.eax + 0x8u);  // 00698A5F mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x48u));  // 00698A62 movss xmm2, dword ptr [esp+0x48]
    W32(c.esp + 0x4Cu, c.ecx);  // 00698A68 mov [esp+0x4C], ecx
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 00698A6C movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EC84u);  // 00698A72 subss xmm0, [0x0083EC84]
    W32(c.esp + 0x50u, c.edx);  // 00698A7A mov [esp+0x50], edx
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 00698A7E movss xmm1, dword ptr [esp+0x50]
    c.esp = c.esp + 0x1Cu;  // 00698A84 add esp, 0x1C
    c.ecx = c.esp + 0xCu;  // 00698A87 lea ecx, [esp+0x0C]
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 00698A8B movss [esp+0x14], xmm2
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00698A91 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00698A97 movss [esp+0x1C], xmm1
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 00698A9D mov dword ptr [esp+0x70], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00698AAA);  // 00698AA5 call 0x0011D640
    c.edi = R32(c.esp + 0x78u);  // 00698AAA mov edi, [esp+0x78]
    c.eax = c.esp + 0x5Cu;  // 00698AAE lea eax, [esp+0x5C]
    Push(c, c.edi);  // 00698AB2 push edi
    Push(c, c.eax);  // 00698AB3 push eax
    CallAt(c, R32(0x922B20u), 0x00698ABA);  // 00698AB4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00698ABA mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00698ABC mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00698ABF mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00698AC2 movss xmm0, dword ptr [esp+0x24]
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 00698AC8 movss xmm1, dword ptr [esp+0x20]
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 00698ACE movss xmm2, dword ptr [esp+0x1C]
    W32(c.esp + 0x34u, c.ecx);  // 00698AD4 mov [esp+0x34], ecx
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x34u);  // 00698AD8 subss xmm2, [esp+0x34]
    W32(c.esp + 0x38u, c.edx);  // 00698ADE mov [esp+0x38], edx
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x38u);  // 00698AE2 subss xmm1, [esp+0x38]
    W32(c.esp + 0x3Cu, c.eax);  // 00698AE8 mov [esp+0x3C], eax
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x3Cu);  // 00698AEC subss xmm0, [esp+0x3C]
    c.ecx = c.esp + 0x4Cu;  // 00698AF2 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00698AF6 push ecx
    c.edx = c.esp + 0x38u;  // 00698AF7 lea edx, [esp+0x38]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00698AFB movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00698B01 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 00698B09 push edx
    W32(c.esp + 0x54u, c.xmm[2].u[0]);  // 00698B0A movss [esp+0x54], xmm2
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 00698B10 movss [esp+0x58], xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00698B16 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00698B1C movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00698B22 movss [esp+0x44], xmm0
    CallAt(c, R32(0x922284u), 0x00698B2E);  // 00698B28 call [0x00922284]
    Push(c, 0x83365Cu);  // 00698B2E push 0x83365C
    CallAt(c, R32(0x9222DCu), 0x00698B39);  // 00698B33 call [0x009222DC]
    c.eax = 0u - c.eax;  // 00698B39 neg eax
    c.ebx = c.eax;  // 00698B3B mov ebx, eax
    c.eax = c.esp + 0x70u;  // 00698B3D lea eax, [esp+0x70]
    Push(c, c.edi);  // 00698B41 push edi
    Push(c, c.eax);  // 00698B42 push eax
    CallAt(c, R32(0x922B20u), 0x00698B49);  // 00698B43 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00698B49 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00698B4B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00698B4E mov eax, [eax+0x08]
    W32(c.esp + 0x50u, c.eax);  // 00698B51 mov [esp+0x50], eax
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 00698B55 movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ECDCu));  // 00698B5B addss xmm0, [0x0083ECDC]
    W32(c.esp + 0x48u, c.ecx);  // 00698B63 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 00698B67 mov [esp+0x4C], edx
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 00698B6B movss xmm1, dword ptr [esp+0x4C]
    LoadSS(c, 2, R32(c.esp + 0x48u));  // 00698B71 movss xmm2, dword ptr [esp+0x48]
    c.ecx = c.esp + 0x30u;  // 00698B77 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00698B7B push ecx
    c.edx = c.esp + 0x40u;  // 00698B7C lea edx, [esp+0x40]
    Push(c, c.edx);  // 00698B80 push edx
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 00698B81 movss [esp+0x44], xmm2
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 00698B87 movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00698B8D movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922268u), 0x00698B99);  // 00698B93 call [0x00922268]
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 00698B99 movss xmm1, dword ptr [esp+0x40]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x4Cu);  // 00698B9F subss xmm1, [esp+0x4C]
    LoadSS(c, 3, R32(c.esp + 0x3Cu));  // 00698BA5 movss xmm3, dword ptr [esp+0x3C]
    LoadSS(c, 4, R32(c.esp + 0x38u));  // 00698BAB movss xmm4, dword ptr [esp+0x38]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esp + 0x48u);  // 00698BB1 subss xmm3, [esp+0x48]
    c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.esp + 0x44u);  // 00698BB7 subss xmm4, [esp+0x44]
    FstpF(c, c.esp + 0x34u);  // 00698BBD fstp [esp+0x34]
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 00698BC1 movss xmm2, dword ptr [esp+0x34]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83F07Cu));  // 00698BC7 mulss xmm2, [0x0083F07C]
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 00698BCF movss [esp+0x34], xmm2
    c.esi = R32(c.esp + 0x34u);  // 00698BD5 mov esi, [esp+0x34]
    W32(c.esp + 0x34u, c.esi);  // 00698BD9 mov [esp+0x34], esi
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00698BDD movss xmm0, dword ptr [esp+0x34]
    W32(c.esp + 0x30u, c.esi);  // 00698BE3 mov [esp+0x30], esi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x30u));  // 00698BE7 mulss xmm0, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00698BED movss [esp+0x34], xmm0
    c.eax = R32(c.esp + 0x34u);  // 00698BF3 mov eax, [esp+0x34]
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 00698BF7 cvtsi2ss xmm0, ebx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB58u));  // 00698BFB mulss xmm0, [0x0083EB58]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00698C03 movss [esp+0x30], xmm0
    c.ecx = R32(c.esp + 0x30u);  // 00698C09 mov ecx, [esp+0x30]
    LoadSS(c, 0, R32(0x83EB20u));  // 00698C0D movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x34u, c.eax);  // 00698C15 mov [esp+0x34], eax
    LoadSS(c, 5, R32(c.esp + 0x34u));  // 00698C19 movss xmm5, dword ptr [esp+0x34]
    W32(c.esp + 0x30u, c.ecx);  // 00698C1F mov [esp+0x30], ecx
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x30u));  // 00698C23 mulss xmm5, [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 00698C29 divss xmm0, xmm2
    c.esp = c.esp + 0x24u;  // 00698C2D add esp, 0x24
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[5].f[0];  // 00698C30 subss xmm1, xmm5
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00698C34 mulss xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 00698C38 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00698C3B mulss xmm2, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 00698C3F mulss xmm0, xmm4
    Push(c, 0x831E28u);  // 00698C43 push 0x831E28
    c.ecx = c.esp + 0x14u;  // 00698C48 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00698C4C movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 00698C52 movss [esp+0x40], xmm2
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00698C58 movss [esp+0x44], xmm1
    CallAt(c, 0x0011EB50, 0x00698C63);  // 00698C5E call 0x0011EB50
    c.ebx = 0x1u;  // 00698C63 mov ebx, 0x01
    Push(c, 0x83AB98u);  // 00698C68 push 0x83AB98
    c.ecx = c.esp + 0x10u;  // 00698C6D lea ecx, [esp+0x10]
    W32(c.esp + 0x74u, c.ebx);  // 00698C71 mov [esp+0x74], ebx
    CallAt(c, 0x0011EB50, 0x00698C7A);  // 00698C75 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00698C7A movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x10u;  // 00698C82 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00698C86 push edx
    c.eax = c.esp + 0x30u;  // 00698C87 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00698C8B push eax
    Push(c, c.edi);  // 00698C8C push edi
    W8(c.esp + 0x7Cu, uint8_t(0x2u));  // 00698C8D mov byte ptr [esp+0x7C], 0x02
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00698C92 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00698C98 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00698C9E movss [esp+0x40], xmm0
    CallAt(c, R32(0x92261Cu), 0x00698CAA);  // 00698CA4 call [0x0092261C]
    c.ecx = R32(c.esp + 0x38u);  // 00698CAA mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 00698CAE mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 00698CB2 mov eax, [esp+0x40]
    W32(c.esp + 0x50u, c.ecx);  // 00698CB6 mov [esp+0x50], ecx
    Push(c, 0x0u);  // 00698CBA push 0x00
    c.ecx = c.esp + 0x54u;  // 00698CBC lea ecx, [esp+0x54]
    W32(c.esp + 0x58u, c.edx);  // 00698CC0 mov [esp+0x58], edx
    Push(c, c.ecx);  // 00698CC4 push ecx
    c.edx = c.esp + 0x20u;  // 00698CC5 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00698CC9 push edx
    W32(c.esp + 0x64u, c.eax);  // 00698CCA mov [esp+0x64], eax
    CallAt(c, R32(0x9222F0u), 0x00698CD4);  // 00698CCE call [0x009222F0]
    c.esp = c.esp + 0x18u;  // 00698CD4 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 00698CD7 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00698CDB mov edi, eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 00698CDD mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x00698CE6);  // 00698CE1 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00698CE6 lea ecx, [esp+0x10]
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 00698CEA mov dword ptr [esp+0x70], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00698CF7);  // 00698CF2 call 0x0011D640
    Push(c, 0x8161F8u);  // 00698CF7 push 0x8161F8
    c.ecx = c.esp + 0x14u;  // 00698CFC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00698D05);  // 00698D00 call 0x0011EB50
    c.eax = R32(c.esp + 0x7Cu);  // 00698D05 mov eax, [esp+0x7C]
    Push(c, c.eax);  // 00698D09 push eax
    c.ecx = c.esp + 0x14u;  // 00698D0A lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00698D0E push ecx
    Push(c, c.edi);  // 00698D0F push edi
    W32(c.esp + 0x7Cu, 0x3u);  // 00698D10 mov dword ptr [esp+0x7C], 0x03
    CallAt(c, R32(0x922548u), 0x00698D1E);  // 00698D18 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00698D1E add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00698D21 lea ecx, [esp+0x10]
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 00698D25 mov dword ptr [esp+0x70], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00698D32);  // 00698D2D call 0x0011D640
    LoadSS(c, 0, R32(0x83EC24u));  // 00698D32 movss xmm0, dword ptr [0x0083EC24]
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 00698D3A movss xmm1, dword ptr [esp+0x38]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00698D40 mulss xmm1, xmm0
    Push(c, 0x0u);  // 00698D44 push 0x00
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 00698D46 movss [esp+0x54], xmm1
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 00698D4C movss xmm1, dword ptr [esp+0x40]
    Push(c, 0x0u);  // 00698D52 push 0x00
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00698D54 mulss xmm1, xmm0
    Push(c, c.esi);  // 00698D58 push esi
    c.edx = c.esp + 0x5Cu;  // 00698D59 lea edx, [esp+0x5C]
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 00698D5D movss [esp+0x60], xmm1
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 00698D63 movss xmm1, dword ptr [esp+0x4C]
    Push(c, c.edx);  // 00698D69 push edx
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00698D6A mulss xmm1, xmm0
    Push(c, c.edi);  // 00698D6E push edi
    W32(c.esp + 0x6Cu, c.xmm[1].u[0]);  // 00698D6F movss [esp+0x6C], xmm1
    CallAt(c, R32(0x9227B8u), 0x00698D7B);  // 00698D75 call [0x009227B8]
    Push(c, c.esi);  // 00698D7B push esi
    c.eax = c.esp + 0x50u;  // 00698D7C lea eax, [esp+0x50]
    Push(c, c.eax);  // 00698D80 push eax
    Push(c, c.edi);  // 00698D81 push edi
    CallAt(c, R32(0x9227A4u), 0x00698D88);  // 00698D82 call [0x009227A4]
    Push(c, c.esi);  // 00698D88 push esi
    CallAt(c, 0x0011E4F0, 0x00698D8E);  // 00698D89 call 0x0011E4F0
    Push(c, c.edi);  // 00698D8E push edi
    CallAt(c, R32(0x922540u), 0x00698D95);  // 00698D8F call [0x00922540]
    c.ecx = R32(c.esp + 0x90u);  // 00698D95 mov ecx, [esp+0x90]
    c.esp = c.esp + 0x28u;  // 00698D9C add esp, 0x28
    c.edi = Pop(c);  // 00698D9F pop edi
    c.esi = Pop(c);  // 00698DA0 pop esi
    c.ebx = Pop(c);  // 00698DA1 pop ebx
    W32(c.fs_base, c.ecx);  // 00698DA2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x68u;  // 00698DA9 add esp, 0x68
    return Ret(c);  // 00698DAC ret
}

// BroLvl_omaha_beach_Event7KickMetalDoor (00698EC0): calls the script interface's GScr_GetEntArray, the script interface's GScr_GetNode ("targetname"), the script interface's ScrSentient_SetFloat_18, Scr_WaitFrames, the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("goal"), the script interface's GScr_PlaySoundWithNotify ("OMA_E07L04i_HAW_Wehavetog"), Scr_Wait, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTillArgs, the script interface's GScr_PlaySound ("Door_Kick_Metal"), the script interface's GScr_RotateTo, Scr_WaitTill, Scr_WaitFrames, the script interface's GScr_ConnectPaths, the script interface's Scr_QueueNotify, the script interface's GScr_SetGoalEntity (notify hashes 0xFFFFFFFF, 0x41000000, 0x3FC00000, 0x54E3B2B6, 0x3E4CCCCD, 0x113DAC43); in an SEH frame, its script strings released
void BroLvl_omaha_beach_Event7KickMetalDoor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00698EC0 push 0xFFFFFFFF
    Push(c, 0x35BDC6u);  // 00698EC2 push 0x35BDC6
    c.eax = R32(c.fs_base);  // 00698EC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00698ECD push eax
    W32(c.fs_base, c.esp);  // 00698ECE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 00698ED5 sub esp, 0x2C
    Push(c, c.ebx);  // 00698ED8 push ebx
    Push(c, c.ebp);  // 00698ED9 push ebp
    Push(c, c.esi);  // 00698EDA push esi
    Push(c, c.edi);  // 00698EDB push edi
    Push(c, 0x0u);  // 00698EDC push 0x00
    Push(c, 0x0u);  // 00698EDE push 0x00
    Push(c, 0x0u);  // 00698EE0 push 0x00
    c.eax = c.esp + 0x5Cu;  // 00698EE2 lea eax, [esp+0x5C]
    Push(c, 0xD786B4Cu);  // 00698EE6 push 0xD786B4C
    c.ebx = 0x2u;  // 00698EEB mov ebx, 0x02
    Push(c, c.eax);  // 00698EF0 push eax
    W32(c.esp + 0x58u, c.ebx);  // 00698EF1 mov [esp+0x58], ebx
    CallAt(c, R32(0x9221C4u), 0x00698EFB);  // 00698EF5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00698EFB add esp, 0x14
    Push(c, 0x82DDA8u);  // 00698EFE push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00698F03 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 00698F07 mov edi, eax
    CallAt(c, 0x0011EB50, 0x00698F0E);  // 00698F09 call 0x0011EB50
    Push(c, 0x0u);  // 00698F0E push 0x00
    Push(c, 0x0u);  // 00698F10 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00698F12 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00698F16 push ecx
    c.edx = c.esp + 0x60u;  // 00698F17 lea edx, [esp+0x60]
    Push(c, c.edx);  // 00698F1B push edx
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 00698F1C mov byte ptr [esp+0x54], 0x03
    CallAt(c, R32(0x9221CCu), 0x00698F27);  // 00698F21 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00698F27 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 00698F2D mov [esp+0x10], eax
    if (ua == ub) {  // 00698F31 jnz 0x00698F3B
        W32(c.esp + 0x10u, 0x0u);  // 00698F33 mov dword ptr [esp+0x10], 0x00
    }
    c.ecx = c.esp + 0x14u;  // 00698F3B lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00698F3F mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x00698F48);  // 00698F43 call 0x0011D640
    c.esi = R32(c.esp + 0x4Cu);  // 00698F48 mov esi, [esp+0x4C]
    c.ebp = R32(0x8CAB50u);  // 00698F4C mov ebp, [0x008CAB50]
    Push(c, 0x41000000u);  // 00698F52 push 0x41000000
    Push(c, c.esi);  // 00698F57 push esi
    CallAt(c, R32(0x922DF4u), 0x00698F5E);  // 00698F58 call [0x00922DF4]
    Push(c, 0x0u);  // 00698F5E push 0x00
    CallAt(c, 0x0011E540, 0x00698F65);  // 00698F60 call 0x0011E540
    c.eax = c.esp + 0x1Cu;  // 00698F65 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00698F69 push eax
    Push(c, c.esi);  // 00698F6A push esi
    CallAt(c, R32(0x922688u), 0x00698F71);  // 00698F6B call [0x00922688]
    c.esp = c.esp + 0x14u;  // 00698F71 add esp, 0x14
    Push(c, 0x83AD18u);  // 00698F74 push 0x83AD18
    Push(c, c.ecx);  // 00698F79 push ecx
    c.eax = c.esp;  // 00698F7A mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 00698F7C mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 00698F80 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00698F87);  // 00698F82 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00698F87 add esp, 0x08
    Push(c, 0x81624Cu);  // 00698F8A push 0x81624C
    c.ecx = c.esp + 0x50u;  // 00698F8F lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x00698F98);  // 00698F93 call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 00698F98 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x8A0u);  // 00698F9E mov eax, [ecx+0x8A0]
    Push(c, 0x0u);  // 00698FA4 push 0x00
    Push(c, 0x0u);  // 00698FA6 push 0x00
    c.edx = c.esp + 0x54u;  // 00698FA8 lea edx, [esp+0x54]
    Push(c, c.edx);  // 00698FAC push edx
    Push(c, c.eax);  // 00698FAD push eax
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 00698FAE mov byte ptr [esp+0x54], 0x04
    CallAt(c, R32(0x92220Cu), 0x00698FB9);  // 00698FB3 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00698FB9 add esp, 0x10
    c.ecx = c.esp + 0x4Cu;  // 00698FBC lea ecx, [esp+0x4C]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00698FC0 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x00698FC9);  // 00698FC4 call 0x0011D640
    Push(c, 0x3FC00000u);  // 00698FC9 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x00698FD3);  // 00698FCE call 0x0011E4F0
    c.eax = R32(c.esp + 0x14u);  // 00698FD3 mov eax, [esp+0x14]
    c.xmm[0] = X86Xmm{};  // 00698FD7 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB64u));  // 00698FDA movss xmm1, dword ptr [0x0083EB64]
    Push(c, c.eax);  // 00698FE2 push eax
    c.ecx = c.esp + 0x38u;  // 00698FE3 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00698FE7 push ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00698FE8 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00698FEE movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00698FF4 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922AB8u), 0x00699000);  // 00698FFA call [0x00922AB8]
    c.edx = R32(c.eax);  // 00699000 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 00699002 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 00699006 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 00699009 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0069900D mov edx, [eax+0x08]
    Push(c, c.ebp);  // 00699010 push ebp
    c.eax = c.esp + 0x28u;  // 00699011 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00699015 push eax
    c.ecx = c.esp + 0x38u;  // 00699016 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0069901A push ecx
    Push(c, 0x54E3B2B6u);  // 0069901B push 0x54E3B2B6
    Push(c, c.esi);  // 00699020 push esi
    W32(c.esp + 0x4Cu, c.edx);  // 00699021 mov [esp+0x4C], edx
    CallAt(c, R32(0x9224C0u), 0x0069902B);  // 00699025 call [0x009224C0]
    c.esp = c.esp + 0x1Cu;  // 0069902B add esp, 0x1C
    c.eax = c.esp;  // 0069902E mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 00699030 mov [esp+0x50], esp
    Push(c, c.ecx);  // 00699034 push ecx
    W32(c.eax, 0x0u);  // 00699035 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 0069903B mov eax, esp
    W32(c.eax, 0x0u);  // 0069903D mov dword ptr [eax], 0x00
    W32(c.esp + 0x54u, c.esp);  // 00699043 mov [esp+0x54], esp
    c.eax = 0x34280Bu;  // 00699047 mov eax, 0x34280B
    Push(c, c.eax);  // 0069904C push eax
    c.ecx = 0x54E3B2B6u;  // 0069904D mov ecx, 0x54E3B2B6
    Push(c, c.ecx);  // 00699052 push ecx
    Push(c, c.ecx);  // 00699053 push ecx
    c.eax = c.esp;  // 00699054 mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 00699056 mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 0069905A mov [eax], esi
    CallAt(c, 0x0011E650, 0x00699061);  // 0069905C call 0x0011E650
    c.esp = c.esp + 0x14u;  // 00699061 add esp, 0x14
    Push(c, 0x80B694u);  // 00699064 push 0x80B694
    c.ecx = c.esp + 0x50u;  // 00699069 lea ecx, [esp+0x50]
    CallAt(c, 0x0011EB50, 0x00699072);  // 0069906D call 0x0011EB50
    Push(c, 0x0u);  // 00699072 push 0x00
    Push(c, 0x0u);  // 00699074 push 0x00
    Push(c, 0x0u);  // 00699076 push 0x00
    c.edx = c.esp + 0x58u;  // 00699078 lea edx, [esp+0x58]
    Push(c, c.edx);  // 0069907C push edx
    Push(c, c.edi);  // 0069907D push edi
    W8(c.esp + 0x58u, uint8_t(0x5u));  // 0069907E mov byte ptr [esp+0x58], 0x05
    CallAt(c, R32(0x9221DCu), 0x00699089);  // 00699083 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00699089 add esp, 0x14
    c.ecx = c.esp + 0x4Cu;  // 0069908C lea ecx, [esp+0x4C]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00699090 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x00699099);  // 00699094 call 0x0011D640
    Push(c, 0x0u);  // 00699099 push 0x00
    Push(c, 0x0u);  // 0069909B push 0x00
    Push(c, 0x3E4CCCCDu);  // 0069909D push 0x3E4CCCCD
    c.eax = c.esp + 0x64u;  // 006990A2 lea eax, [esp+0x64]
    Push(c, c.eax);  // 006990A6 push eax
    Push(c, c.edi);  // 006990A7 push edi
    CallAt(c, R32(0x9227A8u), 0x006990AE);  // 006990A8 call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 006990AE add esp, 0x14
    c.eax = 0xAE6D9D1Du;  // 006990B1 mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 006990B6 push eax
    Push(c, c.ecx);  // 006990B7 push ecx
    c.eax = c.esp;  // 006990B8 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006990BA mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 006990BE mov [eax], edi
    CallAt(c, 0x0011E570, 0x006990C5);  // 006990C0 call 0x0011E570
    Push(c, 0x0u);  // 006990C5 push 0x00
    CallAt(c, 0x0011E540, 0x006990CC);  // 006990C7 call 0x0011E540
    Push(c, c.edi);  // 006990CC push edi
    CallAt(c, R32(0x922574u), 0x006990D3);  // 006990CD call [0x00922574]
    Push(c, 0x113DAC43u);  // 006990D3 push 0x113DAC43
    Push(c, c.esi);  // 006990D8 push esi
    CallAt(c, R32(0x9221A4u), 0x006990DF);  // 006990D9 call [0x009221A4]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x7Cu)));  // 006990DF mov al, byte ptr [esp+0x7C]
    SetLow8(c.ebx, 0x1u);  // 006990E3 mov bl, 0x01
    c.esp = c.esp + 0x18u;  // 006990E5 add esp, 0x18
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) {  // 006990EA jnz 0x00699103
        c.ecx = R32(0x921F94u);  // 006990EC mov ecx, [0x00921F94]
        c.eax = R32(c.ecx + 0x7F8u);  // 006990F2 mov eax, [ecx+0x7F8]
        Push(c, c.eax);  // 006990F8 push eax
        Push(c, c.esi);  // 006990F9 push esi
        CallAt(c, R32(0x92268Cu), 0x00699100);  // 006990FA call [0x0092268C]
        c.esp = c.esp + 0x8u;  // 00699100 add esp, 0x08
    }
    c.ecx = c.esp + 0x50u;  // 00699103 lea ecx, [esp+0x50]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 00699107 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x00699110);  // 0069910B call 0x0011D640
    c.ecx = c.esp + 0x54u;  // 00699110 lea ecx, [esp+0x54]
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 00699114 mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x0069911E);  // 00699119 call 0x0011D640
    c.ecx = c.esp + 0x68u;  // 0069911E lea ecx, [esp+0x68]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00699122 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069912F);  // 0069912A call 0x0011D640
    c.ecx = R32(c.esp + 0x3Cu);  // 0069912F mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 00699133 pop edi
    c.esi = Pop(c);  // 00699134 pop esi
    c.ebp = Pop(c);  // 00699135 pop ebp
    W32(c.fs_base, c.ecx);  // 00699136 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0069913D pop ebx
    c.esp = c.esp + 0x38u;  // 0069913E add esp, 0x38
    return Ret(c);  // 00699141 ret
}

// BroLvl_omaha_beach_WarehouseCam (0069ADE0): calls Scr_StartThread_ent_vec_f_b_PROLOGUE, Scr_Wait, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's GScr_GetEntArray ("warehouse_cam"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, Scr_StartThread_ent_vec_f_b_PROLOGUE, Scr_WaitTill, the script interface's ScrEnt_GetOrigin, the script interface's GScr_MoveTo, Scr_WaitTill, the script interface's GScr_PlayerSetInt_58c, ScrWait_NotifyName ("objective_complete_7"), the script interface's GScr_Delete (2 times); threads of BroScr_LerpPlayerAngles_2; in an SEH frame, its script strings released
void BroLvl_omaha_beach_WarehouseCam(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0069ADE0 push 0xFFFFFFFF
    Push(c, 0x35BFEEu);  // 0069ADE2 push 0x35BFEE
    c.eax = R32(c.fs_base);  // 0069ADE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069ADED push eax
    W32(c.fs_base, c.esp);  // 0069ADEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 0069ADF5 sub esp, 0x48
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0069ADF8 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ebx);  // 0069AE00 push ebx
    LoadSS(c, 1, R32(0x83EED4u));  // 0069AE01 movss xmm1, dword ptr [0x0083EED4]
    Push(c, c.esi);  // 0069AE09 push esi
    Push(c, c.edi);  // 0069AE0A push edi
    c.eax = c.esp + 0xFu;  // 0069AE0B lea eax, [esp+0x0F]
    Push(c, c.eax);  // 0069AE0F push eax
    c.ecx = c.esp + 0x14u;  // 0069AE10 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0069AE14 push ecx
    c.edx = c.esp + 0x20u;  // 0069AE15 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0069AE19 push edx
    Push(c, c.ecx);  // 0069AE1A push ecx
    c.ecx = R32(0x921FA8u);  // 0069AE1B mov ecx, [0x00921FA8]
    c.eax = c.esp;  // 0069AE21 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0069AE23 mov [esp+0x24], esp
    c.ebx = 0u;  // 0069AE27 xor ebx, ebx
    Push(c, 0x123900u);  // 0069AE29 push 0x123900
    Push(c, c.ebx);  // 0069AE2E push ebx
    Push(c, c.ebx);  // 0069AE2F push ebx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0069AE30 movss [esp+0x2C], xmm0
    c.xmm[0] = X86Xmm{};  // 0069AE36 xorps xmm0, xmm0
    Push(c, c.ebx);  // 0069AE39 push ebx
    Push(c, c.ebx);  // 0069AE3A push ebx
    W8(c.esp + 0x33u, uint8_t((c.ebx & 0xFF)));  // 0069AE3B mov byte ptr [esp+0x33], bl
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0069AE3F movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0069AE45 movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0069AE4B movss [esp+0x44], xmm0
    W32(c.eax, c.ecx);  // 0069AE51 mov [eax], ecx
    CallAt(c, 0x0045B5F0, 0x0069AE58);  // 0069AE53 call 0x0045B5F0
    Push(c, 0x40400000u);  // 0069AE58 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0069AE62);  // 0069AE5D call 0x0011E4F0
    c.esp = c.esp + 0x28u;  // 0069AE62 add esp, 0x28
    Push(c, 0x83AB88u);  // 0069AE65 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 0069AE6A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069AE73);  // 0069AE6E call 0x0011EB50
    c.edx = R32(0x921FA8u);  // 0069AE73 mov edx, [0x00921FA8]
    Push(c, c.edx);  // 0069AE79 push edx
    c.eax = c.esp + 0x28u;  // 0069AE7A lea eax, [esp+0x28]
    Push(c, c.eax);  // 0069AE7E push eax
    W32(c.esp + 0x64u, c.ebx);  // 0069AE7F mov [esp+0x64], ebx
    CallAt(c, R32(0x922B20u), 0x0069AE89);  // 0069AE83 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0069AE89 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 0069AE8B mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 0069AE8F mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0069AE92 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 0069AE96 mov eax, [eax+0x08]
    Push(c, c.ebx);  // 0069AE99 push ebx
    c.ecx = c.esp + 0x24u;  // 0069AE9A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0069AE9E push ecx
    c.edx = c.esp + 0x20u;  // 0069AE9F lea edx, [esp+0x20]
    Push(c, c.edx);  // 0069AEA3 push edx
    W32(c.esp + 0x34u, c.eax);  // 0069AEA4 mov [esp+0x34], eax
    CallAt(c, R32(0x9222F0u), 0x0069AEAE);  // 0069AEA8 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0069AEAE add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0069AEB1 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0069AEB5 mov esi, eax
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 0069AEB7 mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069AEC4);  // 0069AEBF call 0x0011D640
    c.eax = R32(0x921FA8u);  // 0069AEC4 mov eax, [0x00921FA8]
    Push(c, c.esi);  // 0069AEC9 push esi
    Push(c, c.eax);  // 0069AECA push eax
    CallAt(c, R32(0x9224FCu), 0x0069AED1);  // 0069AECB call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 0069AED1 add esp, 0x08
    Push(c, 0x8164A8u);  // 0069AED4 push 0x8164A8
    c.ecx = c.esp + 0x14u;  // 0069AED9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069AEE2);  // 0069AEDD call 0x0011EB50
    Push(c, c.ebx);  // 0069AEE2 push ebx
    Push(c, c.ebx);  // 0069AEE3 push ebx
    Push(c, c.ebx);  // 0069AEE4 push ebx
    c.ecx = c.esp + 0x1Cu;  // 0069AEE5 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0069AEE9 push 0xD786B4C
    Push(c, c.ecx);  // 0069AEEE push ecx
    W32(c.esp + 0x70u, 0x1u);  // 0069AEEF mov dword ptr [esp+0x70], 0x01
    CallAt(c, R32(0x9221C4u), 0x0069AEFD);  // 0069AEF7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069AEFD add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0069AF00 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0069AF04 mov edi, eax
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 0069AF06 mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069AF13);  // 0069AF0E call 0x0011D640
    c.edx = c.esp + 0x3Cu;  // 0069AF13 lea edx, [esp+0x3C]
    Push(c, c.edi);  // 0069AF17 push edi
    Push(c, c.edx);  // 0069AF18 push edx
    CallAt(c, R32(0x922B20u), 0x0069AF1F);  // 0069AF19 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0069AF1F mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0069AF21 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0069AF24 mov eax, [eax+0x08]
    Push(c, 0x3F000000u);  // 0069AF27 push 0x3F000000
    Push(c, 0x3F000000u);  // 0069AF2C push 0x3F000000
    W32(c.esp + 0x28u, c.ecx);  // 0069AF31 mov [esp+0x28], ecx
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 0069AF35 movss xmm2, dword ptr [esp+0x28]
    Push(c, 0x40400000u);  // 0069AF3B push 0x40400000
    c.ecx = c.esp + 0x38u;  // 0069AF40 lea ecx, [esp+0x38]
    W32(c.esp + 0x34u, c.eax);  // 0069AF44 mov [esp+0x34], eax
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0069AF48 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EEACu));  // 0069AF4E addss xmm0, [0x0083EEAC]
    Push(c, c.ecx);  // 0069AF56 push ecx
    W32(c.esp + 0x34u, c.edx);  // 0069AF57 mov [esp+0x34], edx
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 0069AF5B movss xmm1, dword ptr [esp+0x34]
    Push(c, c.esi);  // 0069AF61 push esi
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 0069AF62 movss [esp+0x40], xmm2
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0069AF68 movss [esp+0x44], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0069AF6E movss [esp+0x48], xmm0
    CallAt(c, R32(0x922794u), 0x0069AF7A);  // 0069AF74 call [0x00922794]
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0069AF7A movss xmm0, dword ptr [0x0083EC9C]
    LoadSS(c, 1, R32(0x7FEA8Cu));  // 0069AF82 movss xmm1, dword ptr [0x007FEA8C]
    c.esp = c.esp + 0x1Cu;  // 0069AF8A add esp, 0x1C
    c.edx = c.esp + 0xFu;  // 0069AF8D lea edx, [esp+0x0F]
    Push(c, c.edx);  // 0069AF91 push edx
    c.edx = R32(0x921FA8u);  // 0069AF92 mov edx, [0x00921FA8]
    c.eax = c.esp + 0x14u;  // 0069AF98 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0069AF9C push eax
    c.ecx = c.esp + 0x2Cu;  // 0069AF9D lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0069AFA1 push ecx
    Push(c, c.ecx);  // 0069AFA2 push ecx
    c.eax = c.esp;  // 0069AFA3 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0069AFA5 mov [esp+0x24], esp
    Push(c, 0x123900u);  // 0069AFA9 push 0x123900
    Push(c, c.ebx);  // 0069AFAE push ebx
    Push(c, c.ebx);  // 0069AFAF push ebx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0069AFB0 movss [esp+0x2C], xmm0
    c.xmm[0] = X86Xmm{};  // 0069AFB6 xorps xmm0, xmm0
    Push(c, c.ebx);  // 0069AFB9 push ebx
    Push(c, c.ebx);  // 0069AFBA push ebx
    W8(c.esp + 0x33u, uint8_t((c.ebx & 0xFF)));  // 0069AFBB mov byte ptr [esp+0x33], bl
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0069AFBF movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 0069AFC5 movss [esp+0x4C], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0069AFCB movss [esp+0x50], xmm0
    W32(c.eax, c.edx);  // 0069AFD1 mov [eax], edx
    CallAt(c, 0x0045B5F0, 0x0069AFD8);  // 0069AFD3 call 0x0045B5F0
    c.esp = c.esp + 0x24u;  // 0069AFD8 add esp, 0x24
    c.eax = 0x2A63B2D6u;  // 0069AFDB mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 0069AFE0 push eax
    Push(c, c.ecx);  // 0069AFE1 push ecx
    c.eax = c.esp;  // 0069AFE2 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0069AFE4 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0069AFE8 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0069AFEF);  // 0069AFEA call 0x0011E570
    c.eax = c.esp + 0x50u;  // 0069AFEF lea eax, [esp+0x50]
    Push(c, c.edi);  // 0069AFF3 push edi
    Push(c, c.eax);  // 0069AFF4 push eax
    CallAt(c, R32(0x922B20u), 0x0069AFFB);  // 0069AFF5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0069AFFB mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0069AFFD mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0069B000 mov eax, [eax+0x08]
    Push(c, 0x3F000000u);  // 0069B003 push 0x3F000000
    Push(c, 0x3F000000u);  // 0069B008 push 0x3F000000
    W32(c.esp + 0x30u, c.ecx);  // 0069B00D mov [esp+0x30], ecx
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 0069B011 movss xmm2, dword ptr [esp+0x30]
    Push(c, 0x40400000u);  // 0069B017 push 0x40400000
    c.ecx = c.esp + 0x4Cu;  // 0069B01C lea ecx, [esp+0x4C]
    W32(c.esp + 0x3Cu, c.eax);  // 0069B020 mov [esp+0x3C], eax
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 0069B024 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBB8u);  // 0069B02A subss xmm0, [0x0083EBB8]
    W32(c.esp + 0x38u, c.edx);  // 0069B032 mov [esp+0x38], edx
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 0069B036 movss xmm1, dword ptr [esp+0x38]
    Push(c, c.ecx);  // 0069B03C push ecx
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 0069B03D movss [esp+0x50], xmm2
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 0069B043 movss [esp+0x54], xmm1
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0069B049 movss [esp+0x58], xmm0
    Push(c, c.esi);  // 0069B04F push esi
    CallAt(c, R32(0x922794u), 0x0069B056);  // 0069B050 call [0x00922794]
    c.esp = c.esp + 0x24u;  // 0069B056 add esp, 0x24
    c.eax = 0x2A63B2D6u;  // 0069B059 mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 0069B05E push eax
    Push(c, c.ecx);  // 0069B05F push ecx
    c.eax = c.esp;  // 0069B060 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0069B062 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0069B066 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0069B06D);  // 0069B068 call 0x0011E570
    c.edx = R32(0x921FA8u);  // 0069B06D mov edx, [0x00921FA8]
    Push(c, c.ebx);  // 0069B073 push ebx
    Push(c, c.edx);  // 0069B074 push edx
    CallAt(c, R32(0x922844u), 0x0069B07B);  // 0069B075 call [0x00922844]
    c.eax = R32(0x921F94u);  // 0069B07B mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 0069B080 add esp, 0x10
    if (c.eax != c.ebx) {  // 0069B085 jz 0x0069B08A
        c.ebx = c.eax + 0x4u;  // 0069B087 lea ebx, [eax+0x04]
    }
    Push(c, 0x815C7Cu);  // 0069B08A push 0x815C7C
    Push(c, c.ecx);  // 0069B08F push ecx
    c.ecx = R32(c.ebx);  // 0069B090 mov ecx, [ebx]
    c.eax = c.esp;  // 0069B092 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0069B094 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0069B098 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0069B09F);  // 0069B09A call 0x0011E750
    Push(c, c.edi);  // 0069B09F push edi
    CallAt(c, R32(0x922540u), 0x0069B0A6);  // 0069B0A0 call [0x00922540]
    Push(c, c.esi);  // 0069B0A6 push esi
    CallAt(c, R32(0x922540u), 0x0069B0AD);  // 0069B0A7 call [0x00922540]
    c.ecx = R32(c.esp + 0x64u);  // 0069B0AD mov ecx, [esp+0x64]
    c.esp = c.esp + 0x10u;  // 0069B0B1 add esp, 0x10
    c.edi = Pop(c);  // 0069B0B4 pop edi
    c.esi = Pop(c);  // 0069B0B5 pop esi
    W32(c.fs_base, c.ecx);  // 0069B0B6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0069B0BD pop ebx
    c.esp = c.esp + 0x54u;  // 0069B0BE add esp, 0x54
    return Ret(c);  // 0069B0C1 ret
}

// BroLvl_omaheach_StartThread_ent_str_str_i_str_str_PROLOGUE_WaitTill_mine2_guy (006A0190): calls Scr_StartThread_ent_str_str_i_str_str_PROLOGUE ("mine2_guy"), Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE ("mine2_guy"), Scr_GetEntArray ("mine2_guy"), DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Free; threads of BroScr_SpawnerGroupManagerCall_3, BroScr_StopManagerEntsByName_3; in an SEH frame, its script strings released
void BroLvl_omaheach_StartThread_ent_str_str_i_str_str_PROLOGUE_WaitTill_mine2_guy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006A0190 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006A0196 push 0xFFFFFFFF
    Push(c, 0x35C662u);  // 006A0198 push 0x35C662
    Push(c, c.eax);  // 006A019D push eax
    c.eax = R32(0x921F94u);  // 006A019E mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006A01A3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 006A01AA sub esp, 0x2C
    Push(c, c.ebx);  // 006A01AD push ebx
    Push(c, c.ebp);  // 006A01AE push ebp
    c.ebp = 0u;  // 006A01AF xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    Push(c, c.esi);  // 006A01B3 push esi
    Push(c, c.edi);  // 006A01B4 push edi
    if (ua != ub) {  // 006A01B5 jz 0x006A01BC
        c.esi = c.eax + 0x4u;  // 006A01B7 lea esi, [eax+0x04]
        goto loc_006A01BE;  // 006A01BA jmp 0x006A01BE
    }
    c.esi = 0u;  // 006A01BC xor esi, esi
loc_006A01BE:
    Push(c, 0x816DA4u);  // 006A01BE push 0x816DA4
    c.ecx = c.esp + 0x14u;  // 006A01C3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A01CC);  // 006A01C7 call 0x0011EB50
    Push(c, 0x922E90u);  // 006A01CC push 0x922E90
    Push(c, 0x922E90u);  // 006A01D1 push 0x922E90
    Push(c, 0x922EBCu);  // 006A01D6 push 0x922EBC
    Push(c, 0x922E90u);  // 006A01DB push 0x922E90
    Push(c, c.eax);  // 006A01E0 push eax
    Push(c, c.ecx);  // 006A01E1 push ecx
    c.ecx = R32(c.esi);  // 006A01E2 mov ecx, [esi]
    c.eax = c.esp;  // 006A01E4 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006A01E6 mov [esp+0x2C], esp
    Push(c, 0x159530u);  // 006A01EA push 0x159530
    Push(c, c.ebp);  // 006A01EF push ebp
    Push(c, c.ebp);  // 006A01F0 push ebp
    Push(c, c.ebp);  // 006A01F1 push ebp
    Push(c, c.ebp);  // 006A01F2 push ebp
    W32(c.esp + 0x70u, c.ebp);  // 006A01F3 mov [esp+0x70], ebp
    W32(c.eax, c.ecx);  // 006A01F7 mov [eax], ecx
    CallAt(c, 0x0045AF50, 0x006A01FE);  // 006A01F9 call 0x0045AF50
    c.edi = c.edi | 0xFFFFFFFFu;  // 006A01FE or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x2Cu;  // 006A0201 add esp, 0x2C
    c.ecx = c.esp + 0x10u;  // 006A0204 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 006A0208 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006A0211);  // 006A020C call 0x0011D640
    c.eax = R32(0x921F94u);  // 006A0211 mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006A0218 jz 0x006A021F
        c.ecx = c.eax + 0x4u;  // 006A021A lea ecx, [eax+0x04]
        goto loc_006A0221;  // 006A021D jmp 0x006A0221
    }
    c.ecx = 0u;  // 006A021F xor ecx, ecx
loc_006A0221:
    c.edx = R32(c.ecx);  // 006A0221 mov edx, [ecx]
    c.eax = 0xB062D73Cu;  // 006A0223 mov eax, 0xB062D73C
    Push(c, c.eax);  // 006A0228 push eax
    Push(c, c.ecx);  // 006A0229 push ecx
    c.eax = c.esp;  // 006A022A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006A022C mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 006A0230 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006A0237);  // 006A0232 call 0x0011E570
    c.eax = R32(0x921F94u);  // 006A0237 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006A023C add esp, 0x08
    if (c.eax != c.ebp) {  // 006A0241 jz 0x006A0248
        c.esi = c.eax + 0x4u;  // 006A0243 lea esi, [eax+0x04]
        goto loc_006A024A;  // 006A0246 jmp 0x006A024A
    }
    c.esi = 0u;  // 006A0248 xor esi, esi
loc_006A024A:
    Push(c, 0x816DA4u);  // 006A024A push 0x816DA4
    c.ecx = c.esp + 0x14u;  // 006A024F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A0258);  // 006A0253 call 0x0011EB50
    Push(c, c.eax);  // 006A0258 push eax
    Push(c, c.ecx);  // 006A0259 push ecx
    c.ecx = R32(c.esi);  // 006A025A mov ecx, [esi]
    c.eax = c.esp;  // 006A025C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006A025E mov [esp+0x1C], esp
    Push(c, 0x13C0D0u);  // 006A0262 push 0x13C0D0
    Push(c, c.ebp);  // 006A0267 push ebp
    Push(c, c.ebp);  // 006A0268 push ebp
    Push(c, c.ebp);  // 006A0269 push ebp
    Push(c, c.ebp);  // 006A026A push ebp
    W32(c.esp + 0x60u, 0x1u);  // 006A026B mov dword ptr [esp+0x60], 0x01
    W32(c.eax, c.ecx);  // 006A0273 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006A027A);  // 006A0275 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006A027A add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 006A027D lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 006A0281 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006A028A);  // 006A0285 call 0x0011D640
    W32(c.esp + 0x18u, c.ebp);  // 006A028A mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 006A028E mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 006A0292 mov [esp+0x20], ebp
    c.ebx = 0x2u;  // 006A0296 mov ebx, 0x02
    Push(c, 0x816DA4u);  // 006A029B push 0x816DA4
    c.ecx = c.esp + 0x14u;  // 006A02A0 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.ebx);  // 006A02A4 mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x006A02AD);  // 006A02A8 call 0x0011EB50
    Push(c, c.ebp);  // 006A02AD push ebp
    c.edx = c.esp + 0x1Cu;  // 006A02AE lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006A02B2 push edx
    c.eax = 0x2D36ED4Eu;  // 006A02B3 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006A02B8 push eax
    c.eax = c.esp + 0x1Cu;  // 006A02B9 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006A02BD push eax
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 006A02BE mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011F5D0, 0x006A02C8);  // 006A02C3 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006A02C8 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006A02CB lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 006A02CF mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x006A02D8);  // 006A02D3 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 006A02D8 mov eax, [esp+0x20]
    c.ecx = 0u;  // 006A02DC xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 006A02E0 setnle cl
    if (c.ecx == c.ebp) goto loc_006A040B;  // 006A02E5 jz 0x006A040B
    c.edi = 0u;  // 006A02EB xor edi, edi
    c.esi = 0x1u;  // 006A02ED mov esi, 0x01
loc_006A02F2:
    c.ebx = c.esi - 0x1u;  // 006A02F2 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 006A02F7 jnb 0x006A0302
        c.ecx = R32(c.esp + 0x18u);  // 006A02F9 mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 006A02FD lea eax, [edi+ecx*1]
        goto loc_006A0316;  // 006A0300 jmp 0x006A0316
    }
    c.edx = c.esi + 0x3u;  // 006A0302 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006A0305 push edx
    Push(c, c.esi);  // 006A0306 push esi
    c.ecx = c.esp + 0x20u;  // 006A0307 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006A0310);  // 006A030B call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 006A0310 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 006A0314 add eax, edi
loc_006A0316:
    c.eax = R32(c.eax);  // 006A0316 mov eax, [eax]
    Push(c, c.eax);  // 006A0318 push eax
    CallAt(c, R32(0x922210u), 0x006A031F);  // 006A0319 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006A031F add esp, 0x04
    if (c.eax == 0) goto loc_006A03EE;  // 006A0324 jz 0x006A03EE
    if (c.ebx < R32(c.esp + 0x20u)) {  // 006A032E jnb 0x006A0339
        c.ecx = R32(c.esp + 0x18u);  // 006A0330 mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 006A0334 lea eax, [edi+ecx*1]
        goto loc_006A034D;  // 006A0337 jmp 0x006A034D
    }
    c.edx = c.esi + 0x3u;  // 006A0339 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006A033C push edx
    Push(c, c.esi);  // 006A033D push esi
    c.ecx = c.esp + 0x20u;  // 006A033E lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006A0347);  // 006A0342 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 006A0347 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 006A034B add eax, edi
loc_006A034D:
    c.ecx = R32(c.eax);  // 006A034D mov ecx, [eax]
    Push(c, c.ecx);  // 006A034F push ecx
    c.edx = c.esp + 0x34u;  // 006A0350 lea edx, [esp+0x34]
    Push(c, c.edx);  // 006A0354 push edx
    CallAt(c, R32(0x922B20u), 0x006A035B);  // 006A0355 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006A035B mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 006A035D mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006A0361 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 006A0364 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 006A0368 mov eax, [eax+0x08]
    W32(c.esp + 0x34u, c.eax);  // 006A036B mov [esp+0x34], eax
    c.eax = R32(c.esp + 0x28u);  // 006A036F mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 006A0373 add esp, 0x08
    if (c.ebx < c.eax) {  // 006A0378 jnb 0x006A0383
        c.ecx = R32(c.esp + 0x18u);  // 006A037A mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 006A037E lea eax, [edi+ecx*1]
        goto loc_006A0397;  // 006A0381 jmp 0x006A0397
    }
    c.edx = c.esi + 0x3u;  // 006A0383 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006A0386 push edx
    Push(c, c.esi);  // 006A0387 push esi
    c.ecx = c.esp + 0x20u;  // 006A0388 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006A0391);  // 006A038C call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 006A0391 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 006A0395 add eax, edi
loc_006A0397:
    c.ecx = R32(c.eax);  // 006A0397 mov ecx, [eax]
    Push(c, c.ecx);  // 006A0399 push ecx
    CallAt(c, R32(0x922B90u), 0x006A03A0);  // 006A039A call [0x00922B90]
    c.eax = c.eax + 0xAu;  // 006A03A0 add eax, 0x0A
    W32(c.esp + 0x14u, c.eax);  // 006A03A3 mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x24u);  // 006A03A7 mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 006A03AB add esp, 0x04
    if (c.ebx < c.eax) {  // 006A03B0 jnb 0x006A03BB
        c.edx = R32(c.esp + 0x18u);  // 006A03B2 mov edx, [esp+0x18]
        c.eax = c.edi + c.edx * 1;  // 006A03B6 lea eax, [edi+edx*1]
        goto loc_006A03D0;  // 006A03B9 jmp 0x006A03D0
    }
    c.eax = c.esi + 0x3u;  // 006A03BB lea eax, [esi+0x03]
    Push(c, c.eax);  // 006A03BE push eax
    Push(c, c.esi);  // 006A03BF push esi
    c.ecx = c.esp + 0x20u;  // 006A03C0 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006A03C9);  // 006A03C4 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 006A03C9 mov ecx, [esp+0x18]
    c.eax = c.edi + c.ecx * 1;  // 006A03CD lea eax, [edi+ecx*1]
loc_006A03D0:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 006A03D0 fild [esp+0x10]
    c.eax = R32(c.eax);  // 006A03D4 mov eax, [eax]
    c.edx = c.esp + 0x24u;  // 006A03D6 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006A03DA push edx
    FstpF(c, c.esp + 0x14u);  // 006A03DB fstp [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 006A03DF mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 006A03E3 push ecx
    Push(c, c.eax);  // 006A03E4 push eax
    CallAt(c, R32(0x922558u), 0x006A03EB);  // 006A03E5 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 006A03EB add esp, 0x0C
loc_006A03EE:
    c.eax = R32(c.esp + 0x20u);  // 006A03EE mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 006A03F2 inc esi
    c.ecx = 0u;  // 006A03F3 xor ecx, ecx
    c.edi = c.edi + 0x4u;  // 006A03F5 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006A03F8 lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 006A03FD setl cl
    if (c.ecx != c.ebp) goto loc_006A02F2;  // 006A0402 jnz 0x006A02F2
    c.edi = c.edi | 0xFFFFFFFFu;  // 006A0408 or edi, 0xFFFFFFFF
loc_006A040B:
    c.eax = R32(c.esp + 0x18u);  // 006A040B mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x44u, c.edi);  // 006A0411 mov [esp+0x44], edi
    if (ua != ub) {  // 006A0415 jz 0x006A0420
        Push(c, c.eax);  // 006A0417 push eax
        CallAt(c, 0x002F5E10, 0x006A041D);  // 006A0418 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A041D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 006A0420 mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 006A0424 pop edi
    c.esi = Pop(c);  // 006A0425 pop esi
    c.ebp = Pop(c);  // 006A0426 pop ebp
    W32(c.fs_base, c.ecx);  // 006A0427 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A042E pop ebx
    c.esp = c.esp + 0x38u;  // 006A042F add esp, 0x38
    return Ret(c);  // 006A0432 ret
}

// BroLvl_omaheach_StartThread_ent_str_str_i_str_str_PROLOGUE_WaitTill_mine2_guy_6A0670 (006A0670): calls Scr_StartThread_ent_str_str_i_str_str_PROLOGUE ("mine3_guy"), Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE ("mine3_guy"), Scr_GetEntArray ("mine3_guy"), DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Free; threads of BroScr_SpawnerGroupManagerCall_3, BroScr_StopManagerEntsByName_3; in an SEH frame, its script strings released (the same code as BroLvl_omaheach_StartThread_ent_str_str_i_str_str_PROLOGUE_WaitTill_mine2_guy, 0x006A0190, of OMAHEACH)
void BroLvl_omaheach_StartThread_ent_str_str_i_str_str_PROLOGUE_WaitTill_mine2_guy_6A0670(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006A0670 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006A0676 push 0xFFFFFFFF
    Push(c, 0x35C6B6u);  // 006A0678 push 0x35C6B6
    Push(c, c.eax);  // 006A067D push eax
    c.eax = R32(0x921F94u);  // 006A067E mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006A0683 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 006A068A sub esp, 0x2C
    Push(c, c.ebx);  // 006A068D push ebx
    Push(c, c.ebp);  // 006A068E push ebp
    c.ebp = 0u;  // 006A068F xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    Push(c, c.esi);  // 006A0693 push esi
    Push(c, c.edi);  // 006A0694 push edi
    if (ua != ub) {  // 006A0695 jz 0x006A069C
        c.esi = c.eax + 0x4u;  // 006A0697 lea esi, [eax+0x04]
        goto loc_006A069E;  // 006A069A jmp 0x006A069E
    }
    c.esi = 0u;  // 006A069C xor esi, esi
loc_006A069E:
    Push(c, 0x816E54u);  // 006A069E push 0x816E54
    c.ecx = c.esp + 0x14u;  // 006A06A3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A06AC);  // 006A06A7 call 0x0011EB50
    Push(c, 0x922E90u);  // 006A06AC push 0x922E90
    Push(c, 0x922E90u);  // 006A06B1 push 0x922E90
    Push(c, 0x922EBCu);  // 006A06B6 push 0x922EBC
    Push(c, 0x922E90u);  // 006A06BB push 0x922E90
    Push(c, c.eax);  // 006A06C0 push eax
    Push(c, c.ecx);  // 006A06C1 push ecx
    c.ecx = R32(c.esi);  // 006A06C2 mov ecx, [esi]
    c.eax = c.esp;  // 006A06C4 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006A06C6 mov [esp+0x2C], esp
    Push(c, 0x159530u);  // 006A06CA push 0x159530
    Push(c, c.ebp);  // 006A06CF push ebp
    Push(c, c.ebp);  // 006A06D0 push ebp
    Push(c, c.ebp);  // 006A06D1 push ebp
    Push(c, c.ebp);  // 006A06D2 push ebp
    W32(c.esp + 0x70u, c.ebp);  // 006A06D3 mov [esp+0x70], ebp
    W32(c.eax, c.ecx);  // 006A06D7 mov [eax], ecx
    CallAt(c, 0x0045AF50, 0x006A06DE);  // 006A06D9 call 0x0045AF50
    c.edi = c.edi | 0xFFFFFFFFu;  // 006A06DE or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x2Cu;  // 006A06E1 add esp, 0x2C
    c.ecx = c.esp + 0x10u;  // 006A06E4 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 006A06E8 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006A06F1);  // 006A06EC call 0x0011D640
    c.eax = R32(0x921F94u);  // 006A06F1 mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006A06F8 jz 0x006A06FF
        c.ecx = c.eax + 0x4u;  // 006A06FA lea ecx, [eax+0x04]
        goto loc_006A0701;  // 006A06FD jmp 0x006A0701
    }
    c.ecx = 0u;  // 006A06FF xor ecx, ecx
loc_006A0701:
    c.edx = R32(c.ecx);  // 006A0701 mov edx, [ecx]
    c.eax = 0xB062D73Cu;  // 006A0703 mov eax, 0xB062D73C
    Push(c, c.eax);  // 006A0708 push eax
    Push(c, c.ecx);  // 006A0709 push ecx
    c.eax = c.esp;  // 006A070A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006A070C mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 006A0710 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006A0717);  // 006A0712 call 0x0011E570
    c.eax = R32(0x921F94u);  // 006A0717 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006A071C add esp, 0x08
    if (c.eax != c.ebp) {  // 006A0721 jz 0x006A0728
        c.esi = c.eax + 0x4u;  // 006A0723 lea esi, [eax+0x04]
        goto loc_006A072A;  // 006A0726 jmp 0x006A072A
    }
    c.esi = 0u;  // 006A0728 xor esi, esi
loc_006A072A:
    Push(c, 0x816E54u);  // 006A072A push 0x816E54
    c.ecx = c.esp + 0x14u;  // 006A072F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A0738);  // 006A0733 call 0x0011EB50
    Push(c, c.eax);  // 006A0738 push eax
    Push(c, c.ecx);  // 006A0739 push ecx
    c.ecx = R32(c.esi);  // 006A073A mov ecx, [esi]
    c.eax = c.esp;  // 006A073C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006A073E mov [esp+0x1C], esp
    Push(c, 0x13C0D0u);  // 006A0742 push 0x13C0D0
    Push(c, c.ebp);  // 006A0747 push ebp
    Push(c, c.ebp);  // 006A0748 push ebp
    Push(c, c.ebp);  // 006A0749 push ebp
    Push(c, c.ebp);  // 006A074A push ebp
    W32(c.esp + 0x60u, 0x1u);  // 006A074B mov dword ptr [esp+0x60], 0x01
    W32(c.eax, c.ecx);  // 006A0753 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006A075A);  // 006A0755 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006A075A add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 006A075D lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 006A0761 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006A076A);  // 006A0765 call 0x0011D640
    W32(c.esp + 0x18u, c.ebp);  // 006A076A mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 006A076E mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 006A0772 mov [esp+0x20], ebp
    c.ebx = 0x2u;  // 006A0776 mov ebx, 0x02
    Push(c, 0x816E54u);  // 006A077B push 0x816E54
    c.ecx = c.esp + 0x14u;  // 006A0780 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.ebx);  // 006A0784 mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x006A078D);  // 006A0788 call 0x0011EB50
    Push(c, c.ebp);  // 006A078D push ebp
    c.edx = c.esp + 0x1Cu;  // 006A078E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006A0792 push edx
    c.eax = 0x2D36ED4Eu;  // 006A0793 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006A0798 push eax
    c.eax = c.esp + 0x1Cu;  // 006A0799 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006A079D push eax
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 006A079E mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011F5D0, 0x006A07A8);  // 006A07A3 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006A07A8 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006A07AB lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 006A07AF mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x006A07B8);  // 006A07B3 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 006A07B8 mov eax, [esp+0x20]
    c.ecx = 0u;  // 006A07BC xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 006A07C0 setnle cl
    if (c.ecx == c.ebp) goto loc_006A08EB;  // 006A07C5 jz 0x006A08EB
    c.edi = 0u;  // 006A07CB xor edi, edi
    c.esi = 0x1u;  // 006A07CD mov esi, 0x01
loc_006A07D2:
    c.ebx = c.esi - 0x1u;  // 006A07D2 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 006A07D7 jnb 0x006A07E2
        c.ecx = R32(c.esp + 0x18u);  // 006A07D9 mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 006A07DD lea eax, [edi+ecx*1]
        goto loc_006A07F6;  // 006A07E0 jmp 0x006A07F6
    }
    c.edx = c.esi + 0x3u;  // 006A07E2 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006A07E5 push edx
    Push(c, c.esi);  // 006A07E6 push esi
    c.ecx = c.esp + 0x20u;  // 006A07E7 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006A07F0);  // 006A07EB call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 006A07F0 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 006A07F4 add eax, edi
loc_006A07F6:
    c.eax = R32(c.eax);  // 006A07F6 mov eax, [eax]
    Push(c, c.eax);  // 006A07F8 push eax
    CallAt(c, R32(0x922210u), 0x006A07FF);  // 006A07F9 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006A07FF add esp, 0x04
    if (c.eax == 0) goto loc_006A08CE;  // 006A0804 jz 0x006A08CE
    if (c.ebx < R32(c.esp + 0x20u)) {  // 006A080E jnb 0x006A0819
        c.ecx = R32(c.esp + 0x18u);  // 006A0810 mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 006A0814 lea eax, [edi+ecx*1]
        goto loc_006A082D;  // 006A0817 jmp 0x006A082D
    }
    c.edx = c.esi + 0x3u;  // 006A0819 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006A081C push edx
    Push(c, c.esi);  // 006A081D push esi
    c.ecx = c.esp + 0x20u;  // 006A081E lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006A0827);  // 006A0822 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 006A0827 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 006A082B add eax, edi
loc_006A082D:
    c.ecx = R32(c.eax);  // 006A082D mov ecx, [eax]
    Push(c, c.ecx);  // 006A082F push ecx
    c.edx = c.esp + 0x34u;  // 006A0830 lea edx, [esp+0x34]
    Push(c, c.edx);  // 006A0834 push edx
    CallAt(c, R32(0x922B20u), 0x006A083B);  // 006A0835 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006A083B mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 006A083D mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006A0841 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 006A0844 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 006A0848 mov eax, [eax+0x08]
    W32(c.esp + 0x34u, c.eax);  // 006A084B mov [esp+0x34], eax
    c.eax = R32(c.esp + 0x28u);  // 006A084F mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 006A0853 add esp, 0x08
    if (c.ebx < c.eax) {  // 006A0858 jnb 0x006A0863
        c.ecx = R32(c.esp + 0x18u);  // 006A085A mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 006A085E lea eax, [edi+ecx*1]
        goto loc_006A0877;  // 006A0861 jmp 0x006A0877
    }
    c.edx = c.esi + 0x3u;  // 006A0863 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006A0866 push edx
    Push(c, c.esi);  // 006A0867 push esi
    c.ecx = c.esp + 0x20u;  // 006A0868 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006A0871);  // 006A086C call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 006A0871 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 006A0875 add eax, edi
loc_006A0877:
    c.ecx = R32(c.eax);  // 006A0877 mov ecx, [eax]
    Push(c, c.ecx);  // 006A0879 push ecx
    CallAt(c, R32(0x922B90u), 0x006A0880);  // 006A087A call [0x00922B90]
    c.eax = c.eax + 0xAu;  // 006A0880 add eax, 0x0A
    W32(c.esp + 0x14u, c.eax);  // 006A0883 mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x24u);  // 006A0887 mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 006A088B add esp, 0x04
    if (c.ebx < c.eax) {  // 006A0890 jnb 0x006A089B
        c.edx = R32(c.esp + 0x18u);  // 006A0892 mov edx, [esp+0x18]
        c.eax = c.edi + c.edx * 1;  // 006A0896 lea eax, [edi+edx*1]
        goto loc_006A08B0;  // 006A0899 jmp 0x006A08B0
    }
    c.eax = c.esi + 0x3u;  // 006A089B lea eax, [esi+0x03]
    Push(c, c.eax);  // 006A089E push eax
    Push(c, c.esi);  // 006A089F push esi
    c.ecx = c.esp + 0x20u;  // 006A08A0 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006A08A9);  // 006A08A4 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 006A08A9 mov ecx, [esp+0x18]
    c.eax = c.edi + c.ecx * 1;  // 006A08AD lea eax, [edi+ecx*1]
loc_006A08B0:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 006A08B0 fild [esp+0x10]
    c.eax = R32(c.eax);  // 006A08B4 mov eax, [eax]
    c.edx = c.esp + 0x24u;  // 006A08B6 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006A08BA push edx
    FstpF(c, c.esp + 0x14u);  // 006A08BB fstp [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 006A08BF mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 006A08C3 push ecx
    Push(c, c.eax);  // 006A08C4 push eax
    CallAt(c, R32(0x922558u), 0x006A08CB);  // 006A08C5 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 006A08CB add esp, 0x0C
loc_006A08CE:
    c.eax = R32(c.esp + 0x20u);  // 006A08CE mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 006A08D2 inc esi
    c.ecx = 0u;  // 006A08D3 xor ecx, ecx
    c.edi = c.edi + 0x4u;  // 006A08D5 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006A08D8 lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 006A08DD setl cl
    if (c.ecx != c.ebp) goto loc_006A07D2;  // 006A08E2 jnz 0x006A07D2
    c.edi = c.edi | 0xFFFFFFFFu;  // 006A08E8 or edi, 0xFFFFFFFF
loc_006A08EB:
    c.eax = R32(c.esp + 0x18u);  // 006A08EB mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x44u, c.edi);  // 006A08F1 mov [esp+0x44], edi
    if (ua != ub) {  // 006A08F5 jz 0x006A0900
        Push(c, c.eax);  // 006A08F7 push eax
        CallAt(c, 0x002F5E10, 0x006A08FD);  // 006A08F8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A08FD add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 006A0900 mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 006A0904 pop edi
    c.esi = Pop(c);  // 006A0905 pop esi
    c.ebp = Pop(c);  // 006A0906 pop ebp
    W32(c.fs_base, c.ecx);  // 006A0907 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A090E pop ebx
    c.esp = c.esp + 0x38u;  // 006A090F add esp, 0x38
    return Ret(c);  // 006A0912 ret
}

// BroLvl_omaha_beach_Event9HedgerowGun (006A3FD0): calls the script interface's GScr_GetEntArray ("hedgerow_gun"), ScrWait_NotifyName ("trigger"), ScrCall_SendGameMessageBoldCStr_GELA, the script interface's GScr_GetEntArray ("area_hedgerow_gun"), the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's GScr_IsTouching, Scr_Wait, the script interface's Scr_SendGameMessageBold ("Hint: clear area so bomb can be planted"), the script interface's Scr_SendGameMessageBold, Scr_HashName ("area_cleared"), the script interface's Scr_QueueNotify, Scr_Free (notify hashes 0xFFFFFFFF, 0x3F800000); in an SEH frame, its script strings released
void BroLvl_omaha_beach_Event9HedgerowGun(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006A3FD0 push 0xFFFFFFFF
    Push(c, 0x35CA68u);  // 006A3FD2 push 0x35CA68
    c.eax = R32(c.fs_base);  // 006A3FD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A3FDD push eax
    W32(c.fs_base, c.esp);  // 006A3FDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 006A3FE5 sub esp, 0x18
    Push(c, c.ebx);  // 006A3FE8 push ebx
    Push(c, c.ebp);  // 006A3FE9 push ebp
    Push(c, c.esi);  // 006A3FEA push esi
    Push(c, c.edi);  // 006A3FEB push edi
    Push(c, 0x817244u);  // 006A3FEC push 0x817244
    c.ecx = c.esp + 0x14u;  // 006A3FF1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A3FFA);  // 006A3FF5 call 0x0011EB50
    c.ebx = 0u;  // 006A3FFA xor ebx, ebx
    Push(c, c.ebx);  // 006A3FFC push ebx
    Push(c, c.ebx);  // 006A3FFD push ebx
    Push(c, c.ebx);  // 006A3FFE push ebx
    c.eax = c.esp + 0x1Cu;  // 006A3FFF lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006A4003 push 0xD786B4C
    Push(c, c.eax);  // 006A4008 push eax
    W32(c.esp + 0x44u, c.ebx);  // 006A4009 mov [esp+0x44], ebx
    CallAt(c, R32(0x9221C4u), 0x006A4013);  // 006A400D call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006A4013 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006A4016 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006A4019 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006A401D mov esi, eax
    W32(c.esp + 0x30u, c.edi);  // 006A401F mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x006A4028);  // 006A4023 call 0x0011D640
    Push(c, 0x83AA58u);  // 006A4028 push 0x83AA58
    Push(c, c.ecx);  // 006A402D push ecx
    c.eax = c.esp;  // 006A402E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006A4030 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 006A4034 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006A403B);  // 006A4036 call 0x0011E750
    Push(c, 0x81721Cu);  // 006A403B push 0x81721C
    CallAt(c, 0x006025B0, 0x006A4045);  // 006A4040 call 0x006025B0
    c.esp = c.esp + 0xCu;  // 006A4045 add esp, 0x0C
    Push(c, 0x817208u);  // 006A4048 push 0x817208
    c.ecx = c.esp + 0x14u;  // 006A404D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A4056);  // 006A4051 call 0x0011EB50
    Push(c, c.ebx);  // 006A4056 push ebx
    Push(c, c.ebx);  // 006A4057 push ebx
    Push(c, c.ebx);  // 006A4058 push ebx
    c.ecx = c.esp + 0x1Cu;  // 006A4059 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006A405D push 0xD786B4C
    Push(c, c.ecx);  // 006A4062 push ecx
    W32(c.esp + 0x44u, 0x1u);  // 006A4063 mov dword ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9221C4u), 0x006A4071);  // 006A406B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006A4071 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006A4074 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 006A4078 mov [esp+0x18], eax
    W32(c.esp + 0x30u, c.edi);  // 006A407C mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x006A4085);  // 006A4080 call 0x0011D640
    W32(c.esp + 0x1Cu, c.ebx);  // 006A4085 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 006A4089 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006A408D mov [esp+0x24], ebx
    Push(c, 0x83208Cu);  // 006A4091 push 0x83208C
    c.ecx = c.esp + 0x18u;  // 006A4096 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, 0x2u);  // 006A409A mov dword ptr [esp+0x34], 0x02
    CallAt(c, 0x0011EB50, 0x006A40A7);  // 006A40A2 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 006A40A7 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006A40AB push edx
    c.eax = c.esp + 0x20u;  // 006A40AC lea eax, [esp+0x20]
    Push(c, c.eax);  // 006A40B0 push eax
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 006A40B1 mov byte ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9223D0u), 0x006A40BC);  // 006A40B6 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 006A40BC add esp, 0x08
loc_006A40BF:
    c.ecx = c.esp + 0x14u;  // 006A40BF lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 006A40C3 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D640, 0x006A40CD);  // 006A40C8 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 006A40CD mov ecx, [esp+0x24]
    c.eax = 0u;  // 006A40D1 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006A40D5 setnle al
    W32(c.esp + 0x10u, c.ebx);  // 006A40D8 mov [esp+0x10], ebx
    if (c.eax == c.ebx) goto loc_006A41D5;  // 006A40DE jz 0x006A41D5
    c.edi = 0u;  // 006A40E4 xor edi, edi
    c.esi = 0x1u;  // 006A40E6 mov esi, 0x01
    goto loc_006A40F0;  // 006A40EB jmp 0x006A40F0
loc_006A40F0:
    c.ebp = c.esi - 0x1u;  // 006A40F0 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006A40F5 jnb 0x006A4100
        c.ecx = R32(c.esp + 0x1Cu);  // 006A40F7 mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 006A40FB lea eax, [edi+ecx*1]
        goto loc_006A4114;  // 006A40FE jmp 0x006A4114
    }
    c.edx = c.esi + 0x3u;  // 006A4100 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006A4103 push edx
    Push(c, c.esi);  // 006A4104 push esi
    c.ecx = c.esp + 0x24u;  // 006A4105 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006A410E);  // 006A4109 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 006A410E mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 006A4112 add eax, edi
loc_006A4114:
    c.eax = R32(c.eax);  // 006A4114 mov eax, [eax]
    Push(c, c.eax);  // 006A4116 push eax
    CallAt(c, R32(0x922210u), 0x006A411D);  // 006A4117 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006A411D add esp, 0x04
    if (c.eax == 0) goto loc_006A4160;  // 006A4122 jz 0x006A4160
    if (c.ebp < R32(c.esp + 0x24u)) {  // 006A4128 jnb 0x006A4133
        c.ecx = R32(c.esp + 0x1Cu);  // 006A412A mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 006A412E lea eax, [edi+ecx*1]
        goto loc_006A4147;  // 006A4131 jmp 0x006A4147
    }
    c.edx = c.esi + 0x3u;  // 006A4133 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006A4136 push edx
    Push(c, c.esi);  // 006A4137 push esi
    c.ecx = c.esp + 0x24u;  // 006A4138 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006A4141);  // 006A413C call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 006A4141 mov eax, [esp+0x1C]
    c.eax = c.eax + c.edi;  // 006A4145 add eax, edi
loc_006A4147:
    c.ecx = R32(c.esp + 0x18u);  // 006A4147 mov ecx, [esp+0x18]
    c.eax = R32(c.eax);  // 006A414B mov eax, [eax]
    Push(c, c.ecx);  // 006A414D push ecx
    Push(c, c.eax);  // 006A414E push eax
    CallAt(c, R32(0x922530u), 0x006A4155);  // 006A414F call [0x00922530]
    c.esp = c.esp + 0x8u;  // 006A4155 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006A4160;  // 006A415A jz 0x006A4160
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 1u);  // 006A415C inc [esp+0x10]
loc_006A4160:
    c.ecx = R32(c.esp + 0x24u);  // 006A4160 mov ecx, [esp+0x24]
    c.esi = c.esi + 1u;  // 006A4164 inc esi
    c.eax = 0u;  // 006A4165 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006A4167 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006A416A lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006A416F setl al
    if (c.eax != c.ebx) goto loc_006A40F0;  // 006A4174 jnz 0x006A40F0
    if (R32(c.esp + 0x10u) == c.ebx) goto loc_006A41D5;  // 006A417E jz 0x006A41D5
    Push(c, 0x3F800000u);  // 006A4180 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006A418A);  // 006A4185 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006A418A add esp, 0x04
    Push(c, c.ebx);  // 006A418D push ebx
    c.ecx = c.esp + 0x18u;  // 006A418E lea ecx, [esp+0x18]
    CallAt(c, 0x0011D5D0, 0x006A4197);  // 006A4192 call 0x0011D5D0
    Push(c, 0x8171E0u);  // 006A4197 push 0x8171E0
    c.ecx = c.esp + 0x18u;  // 006A419C lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t(0x4u));  // 006A41A0 mov byte ptr [esp+0x34], 0x04
    CallAt(c, 0x0011DD20, 0x006A41AA);  // 006A41A5 call 0x0011DD20
    c.eax = R32(c.esp + 0x14u);  // 006A41AA mov eax, [esp+0x14]
    if (c.eax != c.ebx) {  // 006A41B0 jz 0x006A41C4
        c.eax = c.eax + 0x6u;  // 006A41B2 add eax, 0x06
        Push(c, c.eax);  // 006A41B5 push eax
        CallAt(c, R32(0x92214Cu), 0x006A41BC);  // 006A41B6 call [0x0092214C]
        c.esp = c.esp + 0x4u;  // 006A41BC add esp, 0x04
        goto loc_006A40BF;  // 006A41BF jmp 0x006A40BF
    }
    c.eax = 0u;  // 006A41C4 xor eax, eax
    Push(c, c.eax);  // 006A41C6 push eax
    CallAt(c, R32(0x92214Cu), 0x006A41CD);  // 006A41C7 call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 006A41CD add esp, 0x04
    goto loc_006A40BF;  // 006A41D0 jmp 0x006A40BF
loc_006A41D5:
    c.eax = R32(0x921F94u);  // 006A41D5 mov eax, [0x00921F94]
    if (c.eax != c.ebx) {  // 006A41DC jz 0x006A41E3
        c.esi = c.eax + 0x4u;  // 006A41DE lea esi, [eax+0x04]
        goto loc_006A41E5;  // 006A41E1 jmp 0x006A41E5
    }
    c.esi = 0u;  // 006A41E3 xor esi, esi
loc_006A41E5:
    c.eax = c.esp + 0x18u;  // 006A41E5 lea eax, [esp+0x18]
    Push(c, 0x817180u);  // 006A41E9 push 0x817180
    Push(c, c.eax);  // 006A41EE push eax
    CallAt(c, 0x0011D890, 0x006A41F4);  // 006A41EF call 0x0011D890
    c.eax = R32(c.eax);  // 006A41F4 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006A41F6 mov ecx, [esi]
    Push(c, c.eax);  // 006A41F8 push eax
    Push(c, c.ecx);  // 006A41F9 push ecx
    CallAt(c, R32(0x9221A4u), 0x006A4200);  // 006A41FA call [0x009221A4]
    c.eax = R32(c.esp + 0x2Cu);  // 006A4200 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 006A4204 add esp, 0x10
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 006A4209 mov dword ptr [esp+0x30], 0xFFFFFFFF
    if (ua != ub) {  // 006A4211 jz 0x006A421C
        Push(c, c.eax);  // 006A4213 push eax
        CallAt(c, 0x002F5E10, 0x006A4219);  // 006A4214 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A4219 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x28u);  // 006A421C mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 006A4220 pop edi
    c.esi = Pop(c);  // 006A4221 pop esi
    c.ebp = Pop(c);  // 006A4222 pop ebp
    W32(c.fs_base, c.ecx);  // 006A4223 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A422A pop ebx
    c.esp = c.esp + 0x24u;  // 006A422B add esp, 0x24
    return Ret(c);  // 006A422E ret
}

// BroLvl_omaheach_GetEntArray_DynArray_Resize (006A93E0): calls Scr_GetEntArray, DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetOrigin, BroLvl_prologue_DynArray_At_Resize, the script interface's GScr_Delete, Scr_WaitFrames, Scr_Free; sets to 1 the byte +0x70 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaheach_GetEntArray_DynArray_Resize(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 006A93E0 push 0xFFFFFFFF
    Push(c, 0x35D116u);  // 006A93E2 push 0x35D116
    c.eax = R32(c.fs_base);  // 006A93E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A93ED push eax
    W32(c.fs_base, c.esp);  // 006A93EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x54u;  // 006A93F5 sub esp, 0x54
    Push(c, c.ebx);  // 006A93F8 push ebx
    c.ebx = 0u;  // 006A93F9 xor ebx, ebx
    W32(c.esp + 0x60u, c.ebx);  // 006A93FB mov [esp+0x60], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 006A93FF mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 006A9403 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006A9407 mov [esp+0x24], ebx
    c.ecx = R32(c.esp + 0x70u);  // 006A940B mov ecx, [esp+0x70]
    Push(c, c.ebx);  // 006A940F push ebx
    c.eax = c.esp + 0x20u;  // 006A9410 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006A9414 push eax
    Push(c, c.ecx);  // 006A9415 push ecx
    c.edx = c.esp + 0x78u;  // 006A9416 lea edx, [esp+0x78]
    Push(c, c.edx);  // 006A941A push edx
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 006A941B mov byte ptr [esp+0x70], 0x01
    CallAt(c, 0x0011F5D0, 0x006A9425);  // 006A9420 call 0x0011F5D0
    c.eax = R32(c.esp + 0x34u);  // 006A9425 mov eax, [esp+0x34]
    c.esp = c.esp + 0x10u;  // 006A9429 add esp, 0x10
    if (int32_t(c.eax) < int32_t(0x1u)) goto loc_006A9625;  // 006A942F jl 0x006A9625
    LoadSS(c, 0, R32(c.esp + 0x80u));  // 006A9435 movss xmm0, dword ptr [esp+0x80]
    c.ecx = 0u;  // 006A943E xor ecx, ecx
    Push(c, c.esi);  // 006A9440 push esi
    c.esi = 0u;  // 006A9441 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 006A9445 setnle cl
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 006A9448 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.esp + 0x88u));  // 006A944E movss xmm0, dword ptr [esp+0x88]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 006A9457 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 006A945D movss xmm0, dword ptr [esp+0x78]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006A9463 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x7Cu));  // 006A9469 movss xmm0, dword ptr [esp+0x7C]
    ua = c.ecx; ub = c.ebx;
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006A9471 movss [esp+0x1C], xmm0
    if (ua == ub) goto loc_006A9624;  // 006A9477 jz 0x006A9624
    c.ecx = R32(c.esp + 0x8u);  // 006A947D mov ecx, [esp+0x08]
    Push(c, c.ebp);  // 006A9481 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 006A9482 mov ebp, [esp+0x14]
    Push(c, c.edi);  // 006A9486 push edi
    c.edi = R32(c.esp + 0x14u);  // 006A9487 mov edi, [esp+0x14]
    W32(c.esp + 0x10u, c.ecx);  // 006A948B mov [esp+0x10], ecx
loc_006A9490:
    if (c.esi >= c.eax) {  // 006A9492 jb 0x006A94A5
        c.eax = c.esi + 0x1u;  // 006A9494 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 006A9497 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006A949A push ecx
        Push(c, c.eax);  // 006A949B push eax
        c.ecx = c.esp + 0x30u;  // 006A949C lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x006A94A5);  // 006A94A0 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x28u);  // 006A94A5 mov edx, [esp+0x28]
    c.eax = c.edx + c.esi * 4;  // 006A94A9 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 006A94AC mov eax, [eax]
    Push(c, c.eax);  // 006A94AE push eax
    c.ecx = c.esp + 0x50u;  // 006A94AF lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 006A94B3 push ecx
    CallAt(c, R32(0x922B20u), 0x006A94BA);  // 006A94B4 call [0x00922B20]
    c.edx = R32(c.eax);  // 006A94BA mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006A94BC mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 006A94BF mov [esp+0x3C], edx
    c.edx = R32(c.eax + 0x8u);  // 006A94C3 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x38u);  // 006A94C6 mov eax, [esp+0x38]
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 006A94CA movss xmm0, dword ptr [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 006A94D0 add esp, 0x08
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x38u, c.ecx);  // 006A94D5 mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 006A94D9 mov [esp+0x3C], edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006A94DD movss [esp+0x18], xmm0
    if (ua < ub) {  // 006A94E3 jnb 0x006A94EE
        c.eax = R32(c.esp + 0x28u);  // 006A94E5 mov eax, [esp+0x28]
        c.eax = c.eax + c.esi * 4;  // 006A94E9 lea eax, [eax+esi*4]
        goto loc_006A9506;  // 006A94EC jmp 0x006A9506
    }
    c.eax = c.esi + 0x1u;  // 006A94EE lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006A94F1 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006A94F4 push ecx
    Push(c, c.eax);  // 006A94F5 push eax
    c.ecx = c.esp + 0x30u;  // 006A94F6 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006A94FF);  // 006A94FA call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 006A94FF mov edx, [esp+0x28]
    c.eax = c.edx + c.esi * 4;  // 006A9503 lea eax, [edx+esi*4]
loc_006A9506:
    c.eax = R32(c.eax);  // 006A9506 mov eax, [eax]
    Push(c, c.eax);  // 006A9508 push eax
    c.ecx = c.esp + 0x5Cu;  // 006A9509 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 006A950D push ecx
    CallAt(c, R32(0x922B20u), 0x006A9514);  // 006A950E call [0x00922B20]
    c.ecx = R32(c.eax + 0x4u);  // 006A9514 mov ecx, [eax+0x04]
    c.edx = R32(c.eax);  // 006A9517 mov edx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 006A9519 mov [esp+0x4C], ecx
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 006A951D movss xmm0, dword ptr [esp+0x4C]
    c.ecx = R32(c.esp + 0x20u);  // 006A9523 mov ecx, [esp+0x20]
    W32(c.esp + 0x48u, c.edx);  // 006A9527 mov [esp+0x48], edx
    c.edx = R32(c.eax + 0x8u);  // 006A952B mov edx, [eax+0x08]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006A952E movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 006A9534 movss xmm0, dword ptr [esp+0x18]
    c.esp = c.esp + 0x8u;  // 006A953A add esp, 0x08
    W32(c.esp + 0x14u, c.ecx);  // 006A953D mov [esp+0x14], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x14u);
    W32(c.esp + 0x48u, c.edx);  // 006A9546 mov [esp+0x48], edx
    if (fa > fb) {  // 006A954A jbe 0x006A9553
        c.eax = 0x1u;  // 006A954C mov eax, 0x01
        goto loc_006A9555;  // 006A9551 jmp 0x006A9555
    }
    c.eax = 0u;  // 006A9553 xor eax, eax
loc_006A9555:
    c.xmm[0] = X86Xmm{};  // 006A9555 xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006A9558 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006A955F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006A960E;  // 006A9563 jnp 0x006A960E
    c.edx = R32(c.esp + 0x1Cu);  // 006A9569 mov edx, [esp+0x1C]
    W32(c.esp + 0x14u, c.edi);  // 006A956D mov [esp+0x14], edi
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 006A9571 movss xmm1, dword ptr [esp+0x14]
    W32(c.esp + 0x20u, c.edx);  // 006A9577 mov [esp+0x20], edx
    if (c.xmm[1].f[0] > F(c.esp + 0x20u)) {  // 006A9580 jbe 0x006A9589
        c.eax = 0x1u;  // 006A9582 mov eax, 0x01
        goto loc_006A958B;  // 006A9587 jmp 0x006A958B
    }
    c.eax = 0u;  // 006A9589 xor eax, eax
loc_006A958B:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006A958B cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006A9592 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006A960E;  // 006A9596 jnp 0x006A960E
    W32(c.esp + 0x20u, c.ecx);  // 006A9598 mov [esp+0x20], ecx
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 006A959C movss xmm1, dword ptr [esp+0x20]
    W32(c.esp + 0x14u, c.ebp);  // 006A95A2 mov [esp+0x14], ebp
    if (c.xmm[1].f[0] > F(c.esp + 0x14u)) {  // 006A95AB jbe 0x006A95B4
        c.eax = 0x1u;  // 006A95AD mov eax, 0x01
        goto loc_006A95B6;  // 006A95B2 jmp 0x006A95B6
    }
    c.eax = 0u;  // 006A95B4 xor eax, eax
loc_006A95B6:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006A95B6 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006A95BD lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006A960E;  // 006A95C1 jnp 0x006A960E
    c.eax = R32(c.esp + 0x24u);  // 006A95C3 mov eax, [esp+0x24]
    W32(c.esp + 0x20u, c.edx);  // 006A95C7 mov [esp+0x20], edx
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 006A95CB movss xmm1, dword ptr [esp+0x20]
    W32(c.esp + 0x14u, c.eax);  // 006A95D1 mov [esp+0x14], eax
    if (c.xmm[1].f[0] > F(c.esp + 0x14u)) {  // 006A95DA jbe 0x006A95E3
        c.eax = 0x1u;  // 006A95DC mov eax, 0x01
        goto loc_006A95E5;  // 006A95E1 jmp 0x006A95E5
    }
    c.eax = 0u;  // 006A95E3 xor eax, eax
loc_006A95E5:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006A95E5 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006A95EC lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006A960E;  // 006A95F0 jnp 0x006A960E
    Push(c, c.esi);  // 006A95F2 push esi
    c.ecx = c.esp + 0x2Cu;  // 006A95F3 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045CB70, 0x006A95FC);  // 006A95F7 call 0x0045CB70
    c.eax = R32(c.eax);  // 006A95FC mov eax, [eax]
    Push(c, c.eax);  // 006A95FE push eax
    CallAt(c, R32(0x922540u), 0x006A9605);  // 006A95FF call [0x00922540]
    Push(c, c.ebx);  // 006A9605 push ebx
    CallAt(c, 0x0011E540, 0x006A960B);  // 006A9606 call 0x0011E540
    c.esp = c.esp + 0x8u;  // 006A960B add esp, 0x08
loc_006A960E:
    c.eax = R32(c.esp + 0x30u);  // 006A960E mov eax, [esp+0x30]
    c.esi = c.esi + 1u;  // 006A9612 inc esi
    c.ecx = 0u;  // 006A9613 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006A9617 setl cl
    if (c.ecx != c.ebx) goto loc_006A9490;  // 006A961C jnz 0x006A9490
    c.edi = Pop(c);  // 006A9622 pop edi
    c.ebp = Pop(c);  // 006A9623 pop ebp
loc_006A9624:
    c.esi = Pop(c);  // 006A9624 pop esi
loc_006A9625:
    c.eax = R32(c.esp + 0x1Cu);  // 006A9625 mov eax, [esp+0x1C]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 006A962B mov byte ptr [esp+0x60], bl
    if (ua != ub) {  // 006A962F jz 0x006A963A
        Push(c, c.eax);  // 006A9631 push eax
        CallAt(c, 0x002F5E10, 0x006A9637);  // 006A9632 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A9637 add esp, 0x04
    }
    c.ecx = c.esp + 0x6Cu;  // 006A963A lea ecx, [esp+0x6C]
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 006A963E mov dword ptr [esp+0x60], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006A964B);  // 006A9646 call 0x0011D640
    c.ecx = R32(c.esp + 0x58u);  // 006A964B mov ecx, [esp+0x58]
    c.ebx = Pop(c);  // 006A964F pop ebx
    W32(c.fs_base, c.ecx);  // 006A9650 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x60u;  // 006A9657 add esp, 0x60
    return Ret(c);  // 006A965A ret
}

// BroLvl_omaheach_Wait_ScrWait_NotifyName_trigger (006B2A9A): calls Scr_Wait, ScrWait_NotifyName ("trigger"), ScrCall_SendGameMessageBoldCStr_LIBEATOR, DynArray_Resize, the script interface's Ent_ClearFlag400, Scr_Wait, ScrCall_SendGameMessageBoldCStr_LIBEATOR ("Gun Blown!!!"), DynArray_Resize ("artillery_generic"), the script interface's GScr_PlaySound, Scr_Wait, DynArray_Resize, the script interface's GScr_Delete, Scr_HashName ("objective_complete_7"), the script interface's Scr_QueueNotify, Scr_Wait, the script interface's GScr_GetEntArray ("tank_church"), the script interface's GScr_GetVehicleNode ("targetname", "tank_church_start"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, Scr_Free (2 times) (notify hashes 0x3D4CCCCD, 0x3F800000, 0x3F000000, 0xFFFFFFFF); sets to 1 the byte +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaheach_Wait_ScrWait_NotifyName_trigger(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ebx = c.ebx;  // 006B2A9A lea ebx, [ebx]
loc_006B2AA0:
    Push(c, 0x3D4CCCCDu);  // 006B2AA0 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x006B2AAA);  // 006B2AA5 call 0x0011E4F0
    c.ecx = R32(0x921F94u);  // 006B2AAA mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x90Cu);  // 006B2AB0 mov eax, [ecx+0x90C]
    c.esp = c.esp + 0x4u;  // 006B2AB6 add esp, 0x04
    if (int32_t(c.eax) > int32_t(c.ebx)) goto loc_006B2AA0;  // 006B2ABB jnle 0x006B2AA0
    Push(c, 0x83AA58u);  // 006B2ABD push 0x83AA58
    Push(c, c.ecx);  // 006B2AC2 push ecx
    c.eax = c.esp;  // 006B2AC3 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006B2AC5 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 006B2AC9 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006B2AD0);  // 006B2ACB call 0x0011E750
    Push(c, 0x8181F0u);  // 006B2AD0 push 0x8181F0
    CallAt(c, 0x005B45B0, 0x006B2ADA);  // 006B2AD5 call 0x005B45B0
    c.ecx = R32(c.esp + 0x34u);  // 006B2ADA mov ecx, [esp+0x34]
    c.eax = 0u;  // 006B2ADE xor eax, eax
    c.esp = c.esp + 0xCu;  // 006B2AE0 add esp, 0x0C
    c.esi = 0u;  // 006B2AE3 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006B2AE7 setnle al
    if (c.eax == c.ebx) goto loc_006B2B28;  // 006B2AEC jz 0x006B2B28
    c.edi = c.edi;  // 006B2AEE mov edi, edi
loc_006B2AF0:
    if (c.esi >= c.ecx) {  // 006B2AF2 jb 0x006B2B05
        c.eax = c.esi + 0x1u;  // 006B2AF4 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 006B2AF7 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006B2AFA push ecx
        Push(c, c.eax);  // 006B2AFB push eax
        c.ecx = c.esp + 0x28u;  // 006B2AFC lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x006B2B05);  // 006B2B00 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x20u);  // 006B2B05 mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 006B2B09 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 006B2B0C mov eax, [eax]
    Push(c, c.eax);  // 006B2B0E push eax
    CallAt(c, R32(0x922564u), 0x006B2B15);  // 006B2B0F call [0x00922564]
    c.ecx = R32(c.esp + 0x2Cu);  // 006B2B15 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 006B2B19 add esp, 0x04
    c.esi = c.esi + 1u;  // 006B2B1C inc esi
    c.eax = 0u;  // 006B2B1D xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006B2B21 setl al
    if (c.eax != c.ebx) goto loc_006B2AF0;  // 006B2B26 jnz 0x006B2AF0
loc_006B2B28:
    Push(c, 0x3F800000u);  // 006B2B28 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006B2B32);  // 006B2B2D call 0x0011E4F0
    Push(c, 0x8181E0u);  // 006B2B32 push 0x8181E0
    CallAt(c, 0x005B45B0, 0x006B2B3C);  // 006B2B37 call 0x005B45B0
    c.edx = R32(c.esp + 0x30u);  // 006B2B3C mov edx, [esp+0x30]
    c.eax = 0u;  // 006B2B40 xor eax, eax
    c.esp = c.esp + 0x8u;  // 006B2B42 add esp, 0x08
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 006B2B47 setnle al
    if (c.eax == c.ebx) goto loc_006B2C16;  // 006B2B4C jz 0x006B2C16
    c.edi = 0u;  // 006B2B52 xor edi, edi
    c.esi = 0x1u;  // 006B2B54 mov esi, 0x01
    c.esp = c.esp;  // 006B2B59 lea esp, [esp]
loc_006B2B60:
    Push(c, 0x7F50F0u);  // 006B2B60 push 0x7F50F0
    c.ecx = c.esp + 0x14u;  // 006B2B65 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B2B6E);  // 006B2B69 call 0x0011EB50
    c.eax = R32(c.esp + 0x28u);  // 006B2B6E mov eax, [esp+0x28]
    c.ebp = c.esi - 0x1u;  // 006B2B72 lea ebp, [esi-0x01]
    ua = c.ebp; ub = c.eax;
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 006B2B77 mov byte ptr [esp+0x40], 0x06
    if (ua < ub) {  // 006B2B7C jnb 0x006B2B86
        c.eax = R32(c.esp + 0x20u);  // 006B2B7E mov eax, [esp+0x20]
        c.eax = c.eax + c.edi;  // 006B2B82 add eax, edi
        goto loc_006B2B9B;  // 006B2B84 jmp 0x006B2B9B
    }
    c.ecx = c.esi + 0x3u;  // 006B2B86 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006B2B89 push ecx
    Push(c, c.esi);  // 006B2B8A push esi
    c.ecx = c.esp + 0x28u;  // 006B2B8B lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006B2B94);  // 006B2B8F call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 006B2B94 mov edx, [esp+0x20]
    c.eax = c.edi + c.edx * 1;  // 006B2B98 lea eax, [edi+edx*1]
loc_006B2B9B:
    c.eax = R32(c.eax);  // 006B2B9B mov eax, [eax]
    Push(c, c.ebx);  // 006B2B9D push ebx
    Push(c, c.ebx);  // 006B2B9E push ebx
    Push(c, c.ebx);  // 006B2B9F push ebx
    c.ecx = c.esp + 0x1Cu;  // 006B2BA0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006B2BA4 push ecx
    Push(c, c.eax);  // 006B2BA5 push eax
    CallAt(c, R32(0x9221DCu), 0x006B2BAC);  // 006B2BA6 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006B2BAC add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006B2BAF lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 006B2BB3 mov byte ptr [esp+0x40], 0x04
    CallAt(c, 0x0011D640, 0x006B2BBD);  // 006B2BB8 call 0x0011D640
    Push(c, 0x3F000000u);  // 006B2BBD push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006B2BC7);  // 006B2BC2 call 0x0011E4F0
    c.eax = R32(c.esp + 0x2Cu);  // 006B2BC7 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 006B2BCB add esp, 0x04
    if (c.ebp < c.eax) {  // 006B2BD0 jnb 0x006B2BDB
        c.edx = R32(c.esp + 0x20u);  // 006B2BD2 mov edx, [esp+0x20]
        c.eax = c.edi + c.edx * 1;  // 006B2BD6 lea eax, [edi+edx*1]
        goto loc_006B2BF0;  // 006B2BD9 jmp 0x006B2BF0
    }
    c.eax = c.esi + 0x3u;  // 006B2BDB lea eax, [esi+0x03]
    Push(c, c.eax);  // 006B2BDE push eax
    Push(c, c.esi);  // 006B2BDF push esi
    c.ecx = c.esp + 0x28u;  // 006B2BE0 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006B2BE9);  // 006B2BE4 call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 006B2BE9 mov ecx, [esp+0x20]
    c.eax = c.edi + c.ecx * 1;  // 006B2BED lea eax, [edi+ecx*1]
loc_006B2BF0:
    c.eax = R32(c.eax);  // 006B2BF0 mov eax, [eax]
    Push(c, c.eax);  // 006B2BF2 push eax
    CallAt(c, R32(0x922540u), 0x006B2BF9);  // 006B2BF3 call [0x00922540]
    c.ebp = R32(c.esp + 0x2Cu);  // 006B2BF9 mov ebp, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 006B2BFD add esp, 0x04
    c.esi = c.esi + 1u;  // 006B2C00 inc esi
    c.eax = 0u;  // 006B2C01 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006B2C03 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006B2C06 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ebp)) ? 1u : 0u);  // 006B2C0B setl al
    if (c.eax != c.ebx) goto loc_006B2B60;  // 006B2C10 jnz 0x006B2B60
loc_006B2C16:
    c.eax = R32(0x921F94u);  // 006B2C16 mov eax, [0x00921F94]
    if (c.eax != c.ebx) {  // 006B2C1D jz 0x006B2C24
        c.esi = c.eax + 0x4u;  // 006B2C1F lea esi, [eax+0x04]
        goto loc_006B2C26;  // 006B2C22 jmp 0x006B2C26
    }
    c.esi = 0u;  // 006B2C24 xor esi, esi
loc_006B2C26:
    c.eax = c.esp + 0x18u;  // 006B2C26 lea eax, [esp+0x18]
    Push(c, 0x815C7Cu);  // 006B2C2A push 0x815C7C
    Push(c, c.eax);  // 006B2C2F push eax
    CallAt(c, 0x0011D890, 0x006B2C35);  // 006B2C30 call 0x0011D890
    c.eax = R32(c.eax);  // 006B2C35 mov eax, [eax]
    c.ecx = R32(c.esi);  // 006B2C37 mov ecx, [esi]
    Push(c, c.eax);  // 006B2C39 push eax
    Push(c, c.ecx);  // 006B2C3A push ecx
    CallAt(c, R32(0x9221A4u), 0x006B2C41);  // 006B2C3B call [0x009221A4]
    Push(c, 0x3F800000u);  // 006B2C41 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006B2C4B);  // 006B2C46 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 006B2C4B add esp, 0x14
    Push(c, 0x8181D4u);  // 006B2C4E push 0x8181D4
    c.ecx = c.esp + 0x14u;  // 006B2C53 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B2C5C);  // 006B2C57 call 0x0011EB50
    Push(c, c.ebx);  // 006B2C5C push ebx
    Push(c, c.ebx);  // 006B2C5D push ebx
    Push(c, c.ebx);  // 006B2C5E push ebx
    c.ecx = c.esp + 0x1Cu;  // 006B2C5F lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006B2C63 push 0xD786B4C
    Push(c, c.ecx);  // 006B2C68 push ecx
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 006B2C69 mov byte ptr [esp+0x54], 0x07
    CallAt(c, R32(0x9221C4u), 0x006B2C74);  // 006B2C6E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B2C74 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006B2C77 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006B2C7B mov esi, eax
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 006B2C7D mov byte ptr [esp+0x40], 0x04
    CallAt(c, 0x0011D640, 0x006B2C87);  // 006B2C82 call 0x0011D640
    Push(c, 0x82DDA8u);  // 006B2C87 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 006B2C8C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006B2C95);  // 006B2C90 call 0x0011EB50
    Push(c, 0x8181C0u);  // 006B2C95 push 0x8181C0
    c.ecx = c.esp + 0x18u;  // 006B2C9A lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t(0x8u));  // 006B2C9E mov byte ptr [esp+0x44], 0x08
    CallAt(c, 0x0011EB50, 0x006B2CA8);  // 006B2CA3 call 0x0011EB50
    Push(c, c.ebx);  // 006B2CA8 push ebx
    Push(c, c.ebx);  // 006B2CA9 push ebx
    c.edx = c.esp + 0x20u;  // 006B2CAA lea edx, [esp+0x20]
    Push(c, c.edx);  // 006B2CAE push edx
    c.eax = c.esp + 0x20u;  // 006B2CAF lea eax, [esp+0x20]
    Push(c, c.eax);  // 006B2CB3 push eax
    W8(c.esp + 0x50u, uint8_t(0x9u));  // 006B2CB4 mov byte ptr [esp+0x50], 0x09
    CallAt(c, R32(0x9221D0u), 0x006B2CBF);  // 006B2CB9 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 006B2CBF add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006B2CC2 lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.eax);  // 006B2CC6 mov [esp+0x1C], eax
    W8(c.esp + 0x40u, uint8_t(0x8u));  // 006B2CCA mov byte ptr [esp+0x40], 0x08
    CallAt(c, 0x0011D640, 0x006B2CD4);  // 006B2CCF call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 006B2CD4 lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 006B2CD8 mov byte ptr [esp+0x40], 0x04
    CallAt(c, 0x0011D640, 0x006B2CE2);  // 006B2CDD call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 006B2CE2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006B2CE6 push ecx
    Push(c, c.esi);  // 006B2CE7 push esi
    CallAt(c, R32(0x92287Cu), 0x006B2CEE);  // 006B2CE8 call [0x0092287C]
    Push(c, c.esi);  // 006B2CEE push esi
    CallAt(c, R32(0x922880u), 0x006B2CF5);  // 006B2CEF call [0x00922880]
    c.eax = R32(c.esp + 0x2Cu);  // 006B2CF5 mov eax, [esp+0x2C]
    c.esp = c.esp + 0xCu;  // 006B2CF9 add esp, 0x0C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 006B2CFE mov byte ptr [esp+0x40], 0x01
    if (ua != ub) {  // 006B2D03 jz 0x006B2D0E
        Push(c, c.eax);  // 006B2D05 push eax
        CallAt(c, 0x002F5E10, 0x006B2D0B);  // 006B2D06 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B2D0B add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 006B2D0E mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 006B2D14 mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua != ub) {  // 006B2D1C jz 0x006B2D27
        Push(c, c.eax);  // 006B2D1E push eax
        CallAt(c, 0x002F5E10, 0x006B2D24);  // 006B2D1F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B2D24 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 006B2D27 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 006B2D2B pop edi
    c.esi = Pop(c);  // 006B2D2C pop esi
    c.ebp = Pop(c);  // 006B2D2D pop ebp
    W32(c.fs_base, c.ecx);  // 006B2D2E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B2D35 pop ebx
    c.esp = c.esp + 0x34u;  // 006B2D36 add esp, 0x34
    return Ret(c);  // 006B2D39 ret
}

// BroLvl_omaheach_StartThreadFunctor1_ScrIface_Jump9E8_6B4CC0 (006B4CC0): calls Scr_StartThreadFunctor1, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_SetOrigin, Scr_Wait (4 times) (the same code as BroLvl_gela_StartThreadFunctor1_ScrIface_Jump9E8, 0x005DD6A0, of GELA)
void BroLvl_omaheach_StartThreadFunctor1_ScrIface_Jump9E8_6B4CC0(X86Context& c) {
    c.esp = c.esp - 0x3Cu;  // 006B4CC0 sub esp, 0x3C
    LoadSS(c, 0, R32(0x922EACu));  // 006B4CC3 movss xmm0, dword ptr [0x00922EAC]
    Push(c, c.ebx);  // 006B4CCB push ebx
    Push(c, c.ebp);  // 006B4CCC push ebp
    Push(c, c.esi);  // 006B4CCD push esi
    c.esi = R32(c.esp + 0x4Cu);  // 006B4CCE mov esi, [esp+0x4C]
    Push(c, c.edi);  // 006B4CD2 push edi
    Push(c, c.ecx);  // 006B4CD3 push ecx
    c.eax = c.esp;  // 006B4CD4 mov eax, esp
    Push(c, 0x694380u);  // 006B4CD6 push 0x694380
    Push(c, 0x0u);  // 006B4CDB push 0x00
    Push(c, 0x0u);  // 006B4CDD push 0x00
    Push(c, 0x0u);  // 006B4CDF push 0x00
    Push(c, 0x0u);  // 006B4CE1 push 0x00
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006B4CE3 movss [esp+0x30], xmm0
    W32(c.eax, c.esi);  // 006B4CE9 mov [eax], esi
    CallAt(c, 0x0011A910, 0x006B4CF0);  // 006B4CEB call 0x0011A910
    LoadSS(c, 0, R32(0x922EB8u));  // 006B4CF0 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x18u;  // 006B4CF8 add esp, 0x18
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006B4CFB movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006B4D01 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006B4D07 movss [esp+0x30], xmm0
    c.ecx = c.ecx;  // 006B4D0D lea ecx, [ecx]
loc_006B4D10:
    LoadSS(c, 0, R32(0x83F010u));  // 006B4D10 movss xmm0, dword ptr [0x0083F010]
    c.ebx = 0u;  // 006B4D18 xor ebx, ebx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 006B4D1A movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.ebx);  // 006B4D20 mov [esp+0x10], ebx
    c.edi = 0x1u;  // 006B4D24 mov edi, 0x01
    c.esp = c.esp;  // 006B4D29 lea esp, [esp]
loc_006B4D30:
    Push(c, c.esi);  // 006B4D30 push esi
    CallAt(c, 0x0011DB20, 0x006B4D36);  // 006B4D31 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006B4D36 add esp, 0x04
    if (c.eax == 0) {  // 006B4D3B jnz 0x006B4D42
        c.eax = 0x922E94u;  // 006B4D3D mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B4D42 push 0x1CD93
    c.ecx = c.eax;  // 006B4D47 mov ecx, eax
    CallAt(c, 0x00602A40, 0x006B4D4E);  // 006B4D49 call 0x00602A40
    c.edx = R32(c.eax + 0x8u);  // 006B4D4E mov edx, [eax+0x08]
    c.ecx = c.edi - 0x1u;  // 006B4D51 lea ecx, [edi-0x01]
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_006B4E76;  // 006B4D56 jnl 0x006B4E76
    Push(c, c.esi);  // 006B4D5C push esi
    CallAt(c, 0x0011DB20, 0x006B4D62);  // 006B4D5D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006B4D62 add esp, 0x04
    if (c.eax == 0) {  // 006B4D67 jnz 0x006B4D6E
        c.eax = 0x922E94u;  // 006B4D69 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 006B4D6E push 0x1CD93
    c.ecx = c.eax;  // 006B4D73 mov ecx, eax
    CallAt(c, 0x00602A40, 0x006B4D7A);  // 006B4D75 call 0x00602A40
    c.esi = c.eax;  // 006B4D7A mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 006B4D7C mov eax, [esi+0x08]
    c.ebp = c.edi - 0x1u;  // 006B4D7F lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 006B4D84 jb 0x006B4D92
        c.edx = c.edi + 0x3u;  // 006B4D86 lea edx, [edi+0x03]
        Push(c, c.edx);  // 006B4D89 push edx
        Push(c, c.edi);  // 006B4D8A push edi
        c.ecx = c.esi;  // 006B4D8B mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x006B4D92);  // 006B4D8D call 0x0045CDE0
    }
    c.eax = R32(0x921FA8u);  // 006B4D92 mov eax, [0x00921FA8]
    c.esi = R32(c.esi);  // 006B4D97 mov esi, [esi]
    Push(c, c.eax);  // 006B4D99 push eax
    c.ecx = c.esp + 0x44u;  // 006B4D9A lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 006B4D9E push ecx
    c.esi = c.esi + c.ebx;  // 006B4D9F add esi, ebx
    CallAt(c, R32(0x922B20u), 0x006B4DA7);  // 006B4DA1 call [0x00922B20]
    c.edx = R32(c.eax);  // 006B4DA7 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 006B4DA9 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 006B4DAD mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 006B4DB0 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 006B4DB4 mov edx, [eax+0x08]
    c.eax = c.esp + 0x3Cu;  // 006B4DB7 lea eax, [esp+0x3C]
    Push(c, c.esi);  // 006B4DBB push esi
    Push(c, c.eax);  // 006B4DBC push eax
    W32(c.esp + 0x4Cu, c.edx);  // 006B4DBD mov [esp+0x4C], edx
    CallAt(c, R32(0x922268u), 0x006B4DC7);  // 006B4DC1 call [0x00922268]
    c.ecx = R32(c.esp + 0x24u);  // 006B4DC7 mov ecx, [esp+0x24]
    FstpF(c, c.esp + 0x2Cu);  // 006B4DCB fstp [esp+0x2C]
    c.ebx = R32(c.esp + 0x2Cu);  // 006B4DCF mov ebx, [esp+0x2C]
    W32(c.esp + 0x30u, c.ecx);  // 006B4DD3 mov [esp+0x30], ecx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 006B4DD7 movss xmm0, dword ptr [esp+0x30]
    c.esp = c.esp + 0x10u;  // 006B4DDD add esp, 0x10
    W32(c.esp + 0x24u, c.ebx);  // 006B4DE0 mov [esp+0x24], ebx
    if (c.xmm[0].f[0] > F(c.esp + 0x24u)) {  // 006B4DE9 jbe 0x006B4DF2
        c.eax = 0x1u;  // 006B4DEB mov eax, 0x01
        goto loc_006B4DF4;  // 006B4DF0 jmp 0x006B4DF4
    }
    c.eax = 0u;  // 006B4DF2 xor eax, eax
loc_006B4DF4:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006B4DF4 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 006B4DFF lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006B4E03 jnp 0x006B4E5F
        c.edx = R32(c.esp + 0x50u);  // 006B4E05 mov edx, [esp+0x50]
        Push(c, c.edx);  // 006B4E09 push edx
        CallAt(c, 0x0011DB20, 0x006B4E0F);  // 006B4E0A call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006B4E0F add esp, 0x04
        if (c.eax == 0) {  // 006B4E14 jnz 0x006B4E1B
            c.eax = 0x922E94u;  // 006B4E16 mov eax, 0x922E94
        }
        Push(c, 0x1CD93u);  // 006B4E1B push 0x1CD93
        c.ecx = c.eax;  // 006B4E20 mov ecx, eax
        CallAt(c, 0x00602A40, 0x006B4E27);  // 006B4E22 call 0x00602A40
        c.esi = c.eax;  // 006B4E27 mov esi, eax
        if (c.ebp >= R32(c.esi + 0x8u)) {  // 006B4E2C jb 0x006B4E3A
            c.eax = c.edi + 0x3u;  // 006B4E2E lea eax, [edi+0x03]
            Push(c, c.eax);  // 006B4E31 push eax
            Push(c, c.edi);  // 006B4E32 push edi
            c.ecx = c.esi;  // 006B4E33 mov ecx, esi
            CallAt(c, 0x0045CDE0, 0x006B4E3A);  // 006B4E35 call 0x0045CDE0
        }
        c.ecx = R32(c.esp + 0x10u);  // 006B4E3A mov ecx, [esp+0x10]
        c.eax = R32(c.esi);  // 006B4E3E mov eax, [esi]
        c.edx = R32(c.eax + c.ecx * 1 + 0x4u);  // 006B4E40 mov edx, [eax+ecx*1+0x04]
        c.eax = c.eax + c.ecx;  // 006B4E44 add eax, ecx
        c.ecx = R32(c.eax);  // 006B4E46 mov ecx, [eax]
        c.eax = R32(c.eax + 0x8u);  // 006B4E48 mov eax, [eax+0x08]
        W32(c.esp + 0x28u, c.ecx);  // 006B4E4B mov [esp+0x28], ecx
        W32(c.esp + 0x2Cu, c.edx);  // 006B4E4F mov [esp+0x2C], edx
        W32(c.esp + 0x30u, c.eax);  // 006B4E53 mov [esp+0x30], eax
        W32(c.esp + 0x14u, c.ebx);  // 006B4E57 mov [esp+0x14], ebx
        W32(c.esp + 0x18u, c.ebx);  // 006B4E5B mov [esp+0x18], ebx
    }
    c.eax = R32(c.esp + 0x10u);  // 006B4E5F mov eax, [esp+0x10]
    c.esi = R32(c.esp + 0x50u);  // 006B4E63 mov esi, [esp+0x50]
    c.edi = c.edi + 1u;  // 006B4E67 inc edi
    c.eax = c.eax + 0xCu;  // 006B4E68 add eax, 0x0C
    W32(c.esp + 0x10u, c.eax);  // 006B4E6B mov [esp+0x10], eax
    c.ebx = c.eax;  // 006B4E6F mov ebx, eax
    goto loc_006B4D30;  // 006B4E71 jmp 0x006B4D30
loc_006B4E76:
    LoadSS(c, 0, R32(0x922EB8u));  // 006B4E76 movss xmm0, dword ptr [0x00922EB8]
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 006B4E7E movss xmm1, dword ptr [esp+0x28]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006B4E87 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006B4EAF;  // 006B4E8B jp 0x006B4EAF
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 006B4E8D movss xmm1, dword ptr [esp+0x2C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006B4E96 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006B4EAF;  // 006B4E9A jp 0x006B4EAF
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 006B4E9C movss xmm1, dword ptr [esp+0x30]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006B4EA5 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_006B4F61;  // 006B4EA9 jnp 0x006B4F61
loc_006B4EAF:
    c.edx = R32(c.esp + 0x28u);  // 006B4EAF mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 006B4EB3 mov eax, [esp+0x2C]
    c.esp = c.esp - 0xCu;  // 006B4EB7 sub esp, 0x0C
    c.ecx = c.esp;  // 006B4EBA mov ecx, esp
    W32(c.ecx, c.edx);  // 006B4EBC mov [ecx], edx
    c.edx = R32(c.esp + 0x3Cu);  // 006B4EBE mov edx, [esp+0x3C]
    W32(c.ecx + 0x4u, c.eax);  // 006B4EC2 mov [ecx+0x04], eax
    Push(c, c.esi);  // 006B4EC5 push esi
    W32(c.ecx + 0x8u, c.edx);  // 006B4EC6 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x006B4ECF);  // 006B4EC9 call [0x00922B24]
    c.ecx = R32(c.esp + 0x28u);  // 006B4ECF mov ecx, [esp+0x28]
    W32(c.esp + 0x34u, c.ecx);  // 006B4ED3 mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 006B4ED7 movss xmm0, dword ptr [esp+0x34]
    c.esp = c.esp + 0x10u;  // 006B4EDD add esp, 0x10
    if (c.xmm[0].f[0] > F(0x83EFF8u)) {  // 006B4EE7 jbe 0x006B4EF0
        c.eax = 0x1u;  // 006B4EE9 mov eax, 0x01
        goto loc_006B4EF2;  // 006B4EEE jmp 0x006B4EF2
    }
    c.eax = 0u;  // 006B4EF0 xor eax, eax
loc_006B4EF2:
    c.xmm[0] = X86Xmm{};  // 006B4EF2 xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006B4EF5 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006B4EFC lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006B4F00 jnp 0x006B4F14
        Push(c, 0x40000000u);  // 006B4F02 push 0x40000000
        CallAt(c, 0x0011E4F0, 0x006B4F0C);  // 006B4F07 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006B4F0C add esp, 0x04
        goto loc_006B4D10;  // 006B4F0F jmp 0x006B4D10
    }
    W32(c.esp + 0x24u, c.ecx);  // 006B4F14 mov [esp+0x24], ecx
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 006B4F18 movss xmm1, dword ptr [esp+0x24]
    if (c.xmm[1].f[0] > F(0x83EBF4u)) {  // 006B4F25 jbe 0x006B4F2E
        c.eax = 0x1u;  // 006B4F27 mov eax, 0x01
        goto loc_006B4F30;  // 006B4F2C jmp 0x006B4F30
    }
    c.eax = 0u;  // 006B4F2E xor eax, eax
loc_006B4F30:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006B4F30 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 006B4F37 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006B4F3B jnp 0x006B4F4F
        Push(c, 0x3F800000u);  // 006B4F3D push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x006B4F47);  // 006B4F42 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006B4F47 add esp, 0x04
        goto loc_006B4D10;  // 006B4F4A jmp 0x006B4D10
    }
    Push(c, 0x3F000000u);  // 006B4F4F push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006B4F59);  // 006B4F54 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006B4F59 add esp, 0x04
    goto loc_006B4D10;  // 006B4F5C jmp 0x006B4D10
loc_006B4F61:
    Push(c, 0x40400000u);  // 006B4F61 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x006B4F6B);  // 006B4F66 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006B4F6B add esp, 0x04
    goto loc_006B4D10;  // 006B4F6E jmp 0x006B4D10
}

// BroLvl_omaheach_Client_GetButton1_Wait_Spot_Target_click (006C4C50): calls the script interface's Client_GetButton1, Scr_Wait, the script interface's GScr_IsTouching, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_PlaySound ("Spot_Target_click"), the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_ENE_03_EnemySpott"), Scr_WaitTill, the script interface's GScr_PlaySound ("MORTAR_FIRE_water"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, 0x6C3400, BroLvl_omaha_beach_FinalBunkerExplode, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_HashName ("artillery_fired"), the script interface's Scr_QueueNotify, Scr_HashName ("destroyed"), the script interface's Scr_QueueNotify (2 times), Scr_WaitFrames, BroLvl_omaheach_FinalDeathOrgTargets, the script interface's GScr_Delete (notify hashes 0xFFFFFFFF, 0x3DCCCCCD, 0xC4EE6EA9, 0x4DC7AA96, 0x44160000, 0x3FC00000, 0x3D99999A, 0x8FC7F4D3); sets to 1 the byte +0xA38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaheach_Client_GetButton1_Wait_Spot_Target_click(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006C4C50 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006C4C56 push 0xFFFFFFFF
    Push(c, 0x35EAF2u);  // 006C4C58 push 0x35EAF2
    Push(c, c.eax);  // 006C4C5D push eax
    c.eax = R32(0x921F94u);  // 006C4C5E mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006C4C63 mov fs:[0x00000000], esp
    c.eax = R32(c.eax + 0x7F8u);  // 006C4C6A mov eax, [eax+0x7F8]
    c.esp = c.esp - 0x20u;  // 006C4C70 sub esp, 0x20
    Push(c, c.esi);  // 006C4C73 push esi
    Push(c, c.edi);  // 006C4C74 push edi
    Push(c, c.eax);  // 006C4C75 push eax
    CallAt(c, R32(0x922808u), 0x006C4C7C);  // 006C4C76 call [0x00922808]
    c.esp = c.esp + 0x4u;  // 006C4C7C add esp, 0x04
    if (c.eax == 0) {  // 006C4C81 jnz 0x006C4CA1
        Push(c, 0x3DCCCCCDu);  // 006C4C83 push 0x3DCCCCCD
        CallAt(c, 0x0011E4F0, 0x006C4C8D);  // 006C4C88 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006C4C8D add esp, 0x04
        c.ecx = R32(c.esp + 0x28u);  // 006C4C90 mov ecx, [esp+0x28]
        W32(c.fs_base, c.ecx);  // 006C4C94 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 006C4C9B pop edi
        c.esi = Pop(c);  // 006C4C9C pop esi
        c.esp = c.esp + 0x2Cu;  // 006C4C9D add esp, 0x2C
        return Ret(c);  // 006C4CA0 ret
    }
    c.edi = R32(c.esp + 0x3Cu);  // 006C4CA1 mov edi, [esp+0x3C]
    Push(c, c.edi);  // 006C4CA5 push edi
    CallAt(c, R32(0x922214u), 0x006C4CAC);  // 006C4CA6 call [0x00922214]
    c.esi = R32(c.esp + 0x3Cu);  // 006C4CAC mov esi, [esp+0x3C]
    c.esp = c.esp + 0x4u;  // 006C4CB0 add esp, 0x04
    if (c.eax != 0) {  // 006C4CB5 jz 0x006C4CD6
        c.ecx = R32(0x921F94u);  // 006C4CB7 mov ecx, [0x00921F94]
        c.eax = R32(c.ecx + 0x7F8u);  // 006C4CBD mov eax, [ecx+0x7F8]
        Push(c, c.edi);  // 006C4CC3 push edi
        Push(c, c.eax);  // 006C4CC4 push eax
        CallAt(c, R32(0x922530u), 0x006C4CCB);  // 006C4CC5 call [0x00922530]
        c.esp = c.esp + 0x8u;  // 006C4CCB add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_006C4EB2;  // 006C4CD0 jz 0x006C4EB2
    }
    c.eax = R32(0x921F94u);  // 006C4CD6 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006C4CDD jz 0x006C4CE4
        c.eax = c.eax + 0x4u;  // 006C4CDF add eax, 0x04
        goto loc_006C4CE6;  // 006C4CE2 jmp 0x006C4CE6
    }
    c.eax = 0u;  // 006C4CE4 xor eax, eax
loc_006C4CE6:
    c.edi = R32(c.eax);  // 006C4CE6 mov edi, [eax]
    Push(c, 0xCu);  // 006C4CE8 push 0x0C
    CallAt(c, R32(0x922928u), 0x006C4CF0);  // 006C4CEA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C4CF0 add esp, 0x04
    if (c.eax != 0) {  // 006C4CF5 jz 0x006C4D09
        W32(c.eax, 0x7F5BA0u);  // 006C4CF7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x699820u);  // 006C4CFD mov dword ptr [eax+0x04], 0x699820
        W32(c.eax + 0x8u, c.edi);  // 006C4D04 mov [eax+0x08], edi
        goto loc_006C4D0B;  // 006C4D07 jmp 0x006C4D0B
    }
    c.eax = 0u;  // 006C4D09 xor eax, eax
loc_006C4D0B:
    Push(c, 0x0u);  // 006C4D0B push 0x00
    Push(c, c.eax);  // 006C4D0D push eax
    Push(c, c.edi);  // 006C4D0E push edi
    Push(c, 0x0u);  // 006C4D0F push 0x00
    Push(c, 0x0u);  // 006C4D11 push 0x00
    Push(c, 0x0u);  // 006C4D13 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C4D1B);  // 006C4D15 call [0x0092216C]
    c.edx = R32(0x921F94u);  // 006C4D1B mov edx, [0x00921F94]
    Push(c, c.esi);  // 006C4D21 push esi
    W8(c.edx + 0xA38u, uint8_t(0x1u));  // 006C4D22 mov byte ptr [edx+0xA38], 0x01
    CallAt(c, 0x0011DB20, 0x006C4D2E);  // 006C4D29 call 0x0011DB20
    c.edi = c.eax;  // 006C4D2E mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 006C4D30 add esp, 0x1C
    if (c.edi == 0) {  // 006C4D35 jnz 0x006C4D3C
        c.edi = 0x922E94u;  // 006C4D37 mov edi, 0x922E94
    }
    Push(c, 0xC4EE6EA9u);  // 006C4D3C push 0xC4EE6EA9
    c.ecx = c.edi;  // 006C4D41 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x006C4D48);  // 006C4D43 call 0x0011DB70
    if (c.eax == 0) {  // 006C4D4A jnz 0x006C4D5E
        c.eax = R32(0x922EC0u);  // 006C4D4C mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006C4D51 push eax
        Push(c, 0xC4EE6EA9u);  // 006C4D52 push 0xC4EE6EA9
        c.ecx = c.edi;  // 006C4D57 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x006C4D5E);  // 006C4D59 call 0x0011EA10
    }
    W32(c.eax, R32(c.eax) - 1u);  // 006C4D5E dec [eax]
    Push(c, 0x811758u);  // 006C4D60 push 0x811758
    c.ecx = c.esp + 0xCu;  // 006C4D65 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006C4D6E);  // 006C4D69 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006C4D6E mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x7F8u);  // 006C4D73 mov eax, [eax+0x7F8]
    Push(c, 0x1u);  // 006C4D79 push 0x01
    Push(c, 0x0u);  // 006C4D7B push 0x00
    Push(c, 0x0u);  // 006C4D7D push 0x00
    c.ecx = c.esp + 0x14u;  // 006C4D7F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006C4D83 push ecx
    Push(c, c.eax);  // 006C4D84 push eax
    W32(c.esp + 0x44u, 0x0u);  // 006C4D85 mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x9221DCu), 0x006C4D93);  // 006C4D8D call [0x009221DC]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006C4D93 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006C4D96 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006C4D99 lea ecx, [esp+0x08]
    W32(c.esp + 0x30u, c.edi);  // 006C4D9D mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x006C4DA6);  // 006C4DA1 call 0x0011D640
    Push(c, 0x818DCCu);  // 006C4DA6 push 0x818DCC
    c.ecx = c.esp + 0xCu;  // 006C4DAB lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006C4DB4);  // 006C4DAF call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006C4DB4 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8A0u);  // 006C4DBA mov eax, [edx+0x8A0]
    Push(c, 0x0u);  // 006C4DC0 push 0x00
    Push(c, 0x4DC7AA96u);  // 006C4DC2 push 0x4DC7AA96
    c.ecx = c.esp + 0x10u;  // 006C4DC7 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006C4DCB push ecx
    Push(c, c.eax);  // 006C4DCC push eax
    W32(c.esp + 0x40u, 0x1u);  // 006C4DCD mov dword ptr [esp+0x40], 0x01
    CallAt(c, R32(0x92220Cu), 0x006C4DDB);  // 006C4DD5 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006C4DDB add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006C4DDE lea ecx, [esp+0x08]
    W32(c.esp + 0x30u, c.edi);  // 006C4DE2 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x006C4DEB);  // 006C4DE6 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006C4DEB mov edx, [0x00921F94]
    c.eax = 0x4DC7AA96u;  // 006C4DF1 mov eax, 0x4DC7AA96
    Push(c, c.eax);  // 006C4DF6 push eax
    Push(c, c.ecx);  // 006C4DF7 push ecx
    c.ecx = R32(c.edx + 0x8A0u);  // 006C4DF8 mov ecx, [edx+0x8A0]
    c.eax = c.esp;  // 006C4DFE mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006C4E00 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 006C4E04 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006C4E0B);  // 006C4E06 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006C4E0B add esp, 0x08
    Push(c, 0x818DB8u);  // 006C4E0E push 0x818DB8
    c.ecx = c.esp + 0xCu;  // 006C4E13 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006C4E1C);  // 006C4E17 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006C4E1C mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8BCu);  // 006C4E22 mov eax, [edx+0x8BC]
    Push(c, 0x1u);  // 006C4E28 push 0x01
    Push(c, 0x0u);  // 006C4E2A push 0x00
    Push(c, 0x0u);  // 006C4E2C push 0x00
    c.ecx = c.esp + 0x14u;  // 006C4E2E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006C4E32 push ecx
    Push(c, c.eax);  // 006C4E33 push eax
    W32(c.esp + 0x44u, 0x2u);  // 006C4E34 mov dword ptr [esp+0x44], 0x02
    CallAt(c, R32(0x9221DCu), 0x006C4E42);  // 006C4E3C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006C4E42 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006C4E45 lea ecx, [esp+0x08]
    W32(c.esp + 0x30u, c.edi);  // 006C4E49 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x006C4E52);  // 006C4E4D call 0x0011D640
    c.edx = R32(0x921FA8u);  // 006C4E52 mov edx, [0x00921FA8]
    Push(c, c.edx);  // 006C4E58 push edx
    c.eax = c.esp + 0x20u;  // 006C4E59 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006C4E5D push eax
    CallAt(c, R32(0x922B20u), 0x006C4E64);  // 006C4E5E call [0x00922B20]
    c.ecx = R32(c.eax);  // 006C4E64 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 006C4E66 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 006C4E6A mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 006C4E6D mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 006C4E71 mov eax, [eax+0x08]
    Push(c, 0x44160000u);  // 006C4E74 push 0x44160000
    c.ecx = c.esp + 0x1Cu;  // 006C4E79 lea ecx, [esp+0x1C]
    W32(c.esp + 0x24u, c.eax);  // 006C4E7D mov [esp+0x24], eax
    Push(c, c.ecx);  // 006C4E81 push ecx
    Push(c, 0x3FC00000u);  // 006C4E82 push 0x3FC00000
    Push(c, 0x3D99999Au);  // 006C4E87 push 0x3D99999A
    CallAt(c, R32(0x922444u), 0x006C4E92);  // 006C4E8C call [0x00922444]
    c.esp = c.esp + 0x14u;  // 006C4E92 add esp, 0x14
    c.eax = c.esp;  // 006C4E95 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006C4E97 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 006C4E9B mov [eax], esi
    CallAt(c, 0x006C3400, 0x006C4EA2);  // 006C4E9D call 0x006C3400
    c.eax = c.esp;  // 006C4EA2 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006C4EA4 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 006C4EA8 mov [eax], esi
    CallAt(c, 0x006B05F0, 0x006C4EAF);  // 006C4EAA call 0x006B05F0
    c.esp = c.esp + 0x4u;  // 006C4EAF add esp, 0x04
loc_006C4EB2:
    Push(c, c.esi);  // 006C4EB2 push esi
    CallAt(c, 0x0011DB20, 0x006C4EB8);  // 006C4EB3 call 0x0011DB20
    c.edi = c.eax;  // 006C4EB8 mov edi, eax
    c.esp = c.esp + 0x4u;  // 006C4EBA add esp, 0x04
    if (c.edi == 0) {  // 006C4EBF jnz 0x006C4EC6
        c.edi = 0x922E94u;  // 006C4EC1 mov edi, 0x922E94
    }
    Push(c, 0xC4EE6EA9u);  // 006C4EC6 push 0xC4EE6EA9
    c.ecx = c.edi;  // 006C4ECB mov ecx, edi
    CallAt(c, 0x0011DB70, 0x006C4ED2);  // 006C4ECD call 0x0011DB70
    if (c.eax == 0) {  // 006C4ED4 jnz 0x006C4EE8
        c.eax = R32(0x922EC0u);  // 006C4ED6 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006C4EDB push eax
        Push(c, 0xC4EE6EA9u);  // 006C4EDC push 0xC4EE6EA9
        c.ecx = c.edi;  // 006C4EE1 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x006C4EE8);  // 006C4EE3 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) {  // 006C4EEB jnz 0x006C4F4C
        c.edx = c.esp + 0x8u;  // 006C4EED lea edx, [esp+0x08]
        Push(c, 0x811748u);  // 006C4EF1 push 0x811748
        Push(c, c.edx);  // 006C4EF6 push edx
        CallAt(c, 0x0011D890, 0x006C4EFC);  // 006C4EF7 call 0x0011D890
        c.eax = R32(c.eax);  // 006C4EFC mov eax, [eax]
        Push(c, c.eax);  // 006C4EFE push eax
        Push(c, c.esi);  // 006C4EFF push esi
        CallAt(c, R32(0x9221A4u), 0x006C4F06);  // 006C4F00 call [0x009221A4]
        c.ecx = c.esp + 0x1Cu;  // 006C4F06 lea ecx, [esp+0x1C]
        Push(c, 0x818DACu);  // 006C4F0A push 0x818DAC
        Push(c, c.ecx);  // 006C4F0F push ecx
        CallAt(c, 0x0011D890, 0x006C4F15);  // 006C4F10 call 0x0011D890
        c.edx = R32(c.eax);  // 006C4F15 mov edx, [eax]
        Push(c, c.edx);  // 006C4F17 push edx
        Push(c, c.esi);  // 006C4F18 push esi
        CallAt(c, R32(0x9221A4u), 0x006C4F1F);  // 006C4F19 call [0x009221A4]
        Push(c, 0x8FC7F4D3u);  // 006C4F1F push 0x8FC7F4D3
        Push(c, c.esi);  // 006C4F24 push esi
        CallAt(c, R32(0x9221A4u), 0x006C4F2B);  // 006C4F25 call [0x009221A4]
        Push(c, 0x0u);  // 006C4F2B push 0x00
        CallAt(c, 0x0011E540, 0x006C4F32);  // 006C4F2D call 0x0011E540
        c.esp = c.esp + 0x28u;  // 006C4F32 add esp, 0x28
        c.eax = c.esp;  // 006C4F35 mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 006C4F37 mov [esp+0x0C], esp
        W32(c.eax, c.esi);  // 006C4F3B mov [eax], esi
        CallAt(c, 0x006B0490, 0x006C4F42);  // 006C4F3D call 0x006B0490
        Push(c, c.esi);  // 006C4F42 push esi
        CallAt(c, R32(0x922540u), 0x006C4F49);  // 006C4F43 call [0x00922540]
        c.esp = c.esp + 0x8u;  // 006C4F49 add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x28u);  // 006C4F4C mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 006C4F50 pop edi
    W32(c.fs_base, c.ecx);  // 006C4F51 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006C4F58 pop esi
    c.esp = c.esp + 0x2Cu;  // 006C4F59 add esp, 0x2C
    return Ret(c);  // 006C4F5C ret
}

// BroLvl_omaha_beach_MortarTeam (006C8D10): calls Scr_EndOnString ("end_mortar"), HashMap_Index_PROLOGUE_4641E0 ("loader"), HashMap_Index_PROLOGUE_13, HashMap_Index_PROLOGUE_4641E0 ("spotter"), HashMap_Index_PROLOGUE_13, HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, the script interface's ScrActor_SetInt_7e8, Scr_HashName ("omaha_beach::MortarPain_1", "omaha_beach::MortarPain_2", "omaha_beach::MortarPain_3"), the script interface's GScr_SetEntVar, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_Wait, the script interface's GScr_PlaySound ("loader", "mf_mortar"), the script interface's GScr_PlaySound ("MORTAR_FIRE_Land"), Scr_WaitTill; sets to 1 the byte +0x98 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaha_beach_MortarTeam(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006C8D10 push 0xFFFFFFFF
    Push(c, 0x35ED84u);  // 006C8D12 push 0x35ED84
    c.eax = R32(c.fs_base);  // 006C8D17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006C8D1D push eax
    W32(c.fs_base, c.esp);  // 006C8D1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x6Cu;  // 006C8D25 sub esp, 0x6C
    Push(c, c.ebx);  // 006C8D28 push ebx
    Push(c, c.ebp);  // 006C8D29 push ebp
    Push(c, c.esi);  // 006C8D2A push esi
    Push(c, c.edi);  // 006C8D2B push edi
    Push(c, 0x815DB4u);  // 006C8D2C push 0x815DB4
    Push(c, c.ecx);  // 006C8D31 push ecx
    c.ecx = R32(c.esp + 0x98u);  // 006C8D32 mov ecx, [esp+0x98]
    c.eax = c.esp;  // 006C8D39 mov eax, esp
    W32(c.esp + 0x8Cu, 0x0u);  // 006C8D3B mov dword ptr [esp+0x8C], 0x00
    W32(c.esp + 0x1Cu, c.esp);  // 006C8D46 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006C8D4A mov [eax], ecx
    CallAt(c, 0x0011D930, 0x006C8D51);  // 006C8D4C call 0x0011D930
    c.edx = c.esp + 0x9Cu;  // 006C8D51 lea edx, [esp+0x9C]
    Push(c, 0x7FF37Cu);  // 006C8D58 push 0x7FF37C
    Push(c, c.edx);  // 006C8D5D push edx
    CallAt(c, 0x0011D7C0, 0x006C8D63);  // 006C8D5E call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 006C8D63 add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 006C8D68 jz 0x006C8DAB
        c.eax = c.esp + 0x14u;  // 006C8D6A lea eax, [esp+0x14]
        Push(c, c.eax);  // 006C8D6E push eax
        c.ecx = c.esp + 0x14u;  // 006C8D6F lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 006C8D73 push ecx
        c.ecx = R32(0x921F94u);  // 006C8D74 mov ecx, [0x00921F94]
        c.esi = 0xDEC11CD2u;  // 006C8D7A mov esi, 0xDEC11CD2
        c.ecx = c.ecx + 0x19Cu;  // 006C8D7F add ecx, 0x19C
        W32(c.esp + 0x1Cu, 0x351DE5u);  // 006C8D85 mov dword ptr [esp+0x1C], 0x351DE5
        W32(c.esp + 0x18u, c.esi);  // 006C8D8D mov [esp+0x18], esi
        CallAt(c, 0x004641E0, 0x006C8D96);  // 006C8D91 call 0x004641E0
        c.ecx = c.eax;  // 006C8D96 mov ecx, eax
        CallAt(c, 0x00461030, 0x006C8D9D);  // 006C8D98 call 0x00461030
        c.edi = R32(c.eax);  // 006C8D9D mov edi, [eax]
        c.edx = c.esp + 0x14u;  // 006C8D9F lea edx, [esp+0x14]
        Push(c, c.edx);  // 006C8DA3 push edx
        c.eax = c.esp + 0x14u;  // 006C8DA4 lea eax, [esp+0x14]
        Push(c, c.eax);  // 006C8DA8 push eax
        goto loc_006C8E07;  // 006C8DA9 jmp 0x006C8E07
    }
    c.ecx = c.esp + 0x94u;  // 006C8DAB lea ecx, [esp+0x94]
    Push(c, 0x836870u);  // 006C8DB2 push 0x836870
    Push(c, c.ecx);  // 006C8DB7 push ecx
    CallAt(c, 0x0011D7C0, 0x006C8DBD);  // 006C8DB8 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006C8DBD add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006C9024;  // 006C8DC2 jz 0x006C9024
    c.ecx = R32(0x921F94u);  // 006C8DC8 mov ecx, [0x00921F94]
    c.edx = c.esp + 0x14u;  // 006C8DCE lea edx, [esp+0x14]
    Push(c, c.edx);  // 006C8DD2 push edx
    c.eax = c.esp + 0x14u;  // 006C8DD3 lea eax, [esp+0x14]
    c.esi = 0x26CBDCCEu;  // 006C8DD7 mov esi, 0x26CBDCCE
    Push(c, c.eax);  // 006C8DDC push eax
    c.ecx = c.ecx + 0x19Cu;  // 006C8DDD add ecx, 0x19C
    W32(c.esp + 0x1Cu, 0x351DE5u);  // 006C8DE3 mov dword ptr [esp+0x1C], 0x351DE5
    W32(c.esp + 0x18u, c.esi);  // 006C8DEB mov [esp+0x18], esi
    CallAt(c, 0x004641E0, 0x006C8DF4);  // 006C8DEF call 0x004641E0
    c.ecx = c.eax;  // 006C8DF4 mov ecx, eax
    CallAt(c, 0x00461030, 0x006C8DFB);  // 006C8DF6 call 0x00461030
    c.edi = R32(c.eax);  // 006C8DFB mov edi, [eax]
    c.ecx = c.esp + 0x14u;  // 006C8DFD lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006C8E01 push ecx
    c.edx = c.esp + 0x14u;  // 006C8E02 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006C8E06 push edx
loc_006C8E07:
    c.ecx = R32(0x921F94u);  // 006C8E07 mov ecx, [0x00921F94]
    c.ecx = c.ecx + 0x19Cu;  // 006C8E0D add ecx, 0x19C
    W32(c.esp + 0x18u, c.esi);  // 006C8E13 mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, 0x32AA25u);  // 006C8E17 mov dword ptr [esp+0x1C], 0x32AA25
    CallAt(c, 0x004641E0, 0x006C8E24);  // 006C8E1F call 0x004641E0
    c.ecx = c.eax;  // 006C8E24 mov ecx, eax
    CallAt(c, 0x00461030, 0x006C8E2B);  // 006C8E26 call 0x00461030
    c.esi = R32(c.esp + 0x8Cu);  // 006C8E2B mov esi, [esp+0x8C]
    c.ebp = R32(c.eax);  // 006C8E32 mov ebp, [eax]
    Push(c, 0x1u);  // 006C8E34 push 0x01
    Push(c, c.esi);  // 006C8E36 push esi
    CallAt(c, R32(0x922D14u), 0x006C8E3D);  // 006C8E37 call [0x00922D14]
    c.eax = R32(c.esp + 0xA0u);  // 006C8E3D mov eax, [esp+0xA0]
    c.esp = c.esp + 0x8u;  // 006C8E44 add esp, 0x08
    if (c.eax == 0x1u) {  // 006C8E4A jnz 0x006C8E58
        Push(c, 0x816F24u);  // 006C8E4C push 0x816F24
        c.eax = c.esp + 0x18u;  // 006C8E51 lea eax, [esp+0x18]
        Push(c, c.eax);  // 006C8E55 push eax
        goto loc_006C8E7C;  // 006C8E56 jmp 0x006C8E7C
    }
    if (c.eax == 0x2u) {  // 006C8E5B jnz 0x006C8E69
        Push(c, 0x816F40u);  // 006C8E5D push 0x816F40
        c.ecx = c.esp + 0x18u;  // 006C8E62 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 006C8E66 push ecx
        goto loc_006C8E7C;  // 006C8E67 jmp 0x006C8E7C
    }
    if (c.eax != 0x3u) goto loc_006C9024;  // 006C8E6C jnz 0x006C9024
    Push(c, 0x816F5Cu);  // 006C8E72 push 0x816F5C
    c.edx = c.esp + 0x18u;  // 006C8E77 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006C8E7B push edx
loc_006C8E7C:
    CallAt(c, 0x0011D890, 0x006C8E81);  // 006C8E7C call 0x0011D890
    c.eax = R32(c.eax);  // 006C8E81 mov eax, [eax]
    Push(c, c.eax);  // 006C8E83 push eax
    Push(c, 0xCE270885u);  // 006C8E84 push 0xCE270885
    Push(c, c.esi);  // 006C8E89 push esi
    CallAt(c, R32(0x9221BCu), 0x006C8E90);  // 006C8E8A call [0x009221BC]
    c.esp = c.esp + 0x14u;  // 006C8E90 add esp, 0x14
    c.ebx = 0x54E3B2B6u;  // 006C8E93 mov ebx, 0x54E3B2B6
loc_006C8E98:
    c.eax = c.esp + 0x4Cu;  // 006C8E98 lea eax, [esp+0x4C]
    Push(c, c.esi);  // 006C8E9C push esi
    Push(c, c.eax);  // 006C8E9D push eax
    CallAt(c, R32(0x922BA0u), 0x006C8EA4);  // 006C8E9E call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006C8EA4 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 006C8EA6 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 006C8EAA mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 006C8EAD mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 006C8EB1 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x60u;  // 006C8EB4 lea ecx, [esp+0x60]
    Push(c, c.esi);  // 006C8EB8 push esi
    Push(c, c.ecx);  // 006C8EB9 push ecx
    W32(c.esp + 0x34u, c.eax);  // 006C8EBA mov [esp+0x34], eax
    CallAt(c, R32(0x922B20u), 0x006C8EC4);  // 006C8EBE call [0x00922B20]
    c.edx = R32(c.eax);  // 006C8EC4 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 006C8EC6 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 006C8ECA mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 006C8ECD mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 006C8ED1 mov edx, [eax+0x08]
    Push(c, c.edi);  // 006C8ED4 push edi
    c.eax = c.esp + 0x30u;  // 006C8ED5 lea eax, [esp+0x30]
    Push(c, c.eax);  // 006C8ED9 push eax
    c.ecx = c.esp + 0x40u;  // 006C8EDA lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006C8EDE push ecx
    Push(c, 0x54E3B2B6u);  // 006C8EDF push 0x54E3B2B6
    Push(c, c.esi);  // 006C8EE4 push esi
    W32(c.esp + 0x54u, c.edx);  // 006C8EE5 mov [esp+0x54], edx
    CallAt(c, R32(0x9224C0u), 0x006C8EEF);  // 006C8EE9 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 006C8EEF add esp, 0x24
    Push(c, c.ebx);  // 006C8EF2 push ebx
    Push(c, c.ecx);  // 006C8EF3 push ecx
    c.eax = c.esp;  // 006C8EF4 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006C8EF6 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 006C8EFA mov [eax], esi
    CallAt(c, 0x0011E570, 0x006C8F01);  // 006C8EFC call 0x0011E570
    c.edx = c.esp + 0x6Cu;  // 006C8F01 lea edx, [esp+0x6C]
    Push(c, c.esi);  // 006C8F05 push esi
    Push(c, c.edx);  // 006C8F06 push edx
    CallAt(c, R32(0x922BA0u), 0x006C8F0D);  // 006C8F07 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006C8F0D mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 006C8F0F mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 006C8F13 mov edx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 006C8F16 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 006C8F1A mov eax, [eax+0x08]
    c.ecx = c.esp + 0x80u;  // 006C8F1D lea ecx, [esp+0x80]
    Push(c, c.esi);  // 006C8F24 push esi
    Push(c, c.ecx);  // 006C8F25 push ecx
    W32(c.esp + 0x54u, c.eax);  // 006C8F26 mov [esp+0x54], eax
    CallAt(c, R32(0x922B20u), 0x006C8F30);  // 006C8F2A call [0x00922B20]
    c.edx = R32(c.eax);  // 006C8F30 mov edx, [eax]
    W32(c.esp + 0x58u, c.edx);  // 006C8F32 mov [esp+0x58], edx
    c.ecx = R32(c.eax + 0x4u);  // 006C8F36 mov ecx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.ecx);  // 006C8F39 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x8u);  // 006C8F3D mov edx, [eax+0x08]
    Push(c, c.ebp);  // 006C8F40 push ebp
    c.eax = c.esp + 0x50u;  // 006C8F41 lea eax, [esp+0x50]
    Push(c, c.eax);  // 006C8F45 push eax
    c.ecx = c.esp + 0x60u;  // 006C8F46 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 006C8F4A push ecx
    Push(c, 0x54E3B2B6u);  // 006C8F4B push 0x54E3B2B6
    Push(c, c.esi);  // 006C8F50 push esi
    W32(c.esp + 0x74u, c.edx);  // 006C8F51 mov [esp+0x74], edx
    CallAt(c, R32(0x9224C0u), 0x006C8F5B);  // 006C8F55 call [0x009224C0]
    Push(c, 0x404CCCCDu);  // 006C8F5B push 0x404CCCCD
    CallAt(c, 0x0011E4F0, 0x006C8F65);  // 006C8F60 call 0x0011E4F0
    c.edx = c.esp + 0xC4u;  // 006C8F65 lea edx, [esp+0xC4]
    Push(c, 0x7FF37Cu);  // 006C8F6C push 0x7FF37C
    Push(c, c.edx);  // 006C8F71 push edx
    CallAt(c, 0x0011D7C0, 0x006C8F77);  // 006C8F72 call 0x0011D7C0
    c.esp = c.esp + 0x38u;  // 006C8F77 add esp, 0x38
    if ((c.eax & 0xFF) != 0) {  // 006C8F7C jz 0x006C9008
        Push(c, 0x81920Cu);  // 006C8F82 push 0x81920C
        c.ecx = c.esp + 0x14u;  // 006C8F87 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x006C8F90);  // 006C8F8B call 0x0011EB50
        c.ecx = R32(c.esp + 0x90u);  // 006C8F90 mov ecx, [esp+0x90]
        Push(c, 0x0u);  // 006C8F97 push 0x00
        Push(c, 0x0u);  // 006C8F99 push 0x00
        Push(c, 0x0u);  // 006C8F9B push 0x00
        c.eax = c.esp + 0x1Cu;  // 006C8F9D lea eax, [esp+0x1C]
        Push(c, c.eax);  // 006C8FA1 push eax
        Push(c, c.ecx);  // 006C8FA2 push ecx
        W8(c.esp + 0x98u, uint8_t(0x1u));  // 006C8FA3 mov byte ptr [esp+0x98], 0x01
        CallAt(c, R32(0x9221DCu), 0x006C8FB1);  // 006C8FAB call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 006C8FB1 add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 006C8FB4 lea ecx, [esp+0x10]
        W8(c.esp + 0x84u, uint8_t(0x0u));  // 006C8FB8 mov byte ptr [esp+0x84], 0x00
        CallAt(c, 0x0011D640, 0x006C8FC5);  // 006C8FC0 call 0x0011D640
        Push(c, 0x8191F8u);  // 006C8FC5 push 0x8191F8
        c.ecx = c.esp + 0x18u;  // 006C8FCA lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x006C8FD3);  // 006C8FCE call 0x0011EB50
        c.eax = R32(c.esp + 0x90u);  // 006C8FD3 mov eax, [esp+0x90]
        Push(c, 0x0u);  // 006C8FDA push 0x00
        Push(c, 0x0u);  // 006C8FDC push 0x00
        Push(c, 0x0u);  // 006C8FDE push 0x00
        c.edx = c.esp + 0x20u;  // 006C8FE0 lea edx, [esp+0x20]
        Push(c, c.edx);  // 006C8FE4 push edx
        Push(c, c.eax);  // 006C8FE5 push eax
        W8(c.esp + 0x98u, uint8_t(0x2u));  // 006C8FE6 mov byte ptr [esp+0x98], 0x02
        CallAt(c, R32(0x9221DCu), 0x006C8FF4);  // 006C8FEE call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 006C8FF4 add esp, 0x14
        c.ecx = c.esp + 0x14u;  // 006C8FF7 lea ecx, [esp+0x14]
        W8(c.esp + 0x84u, uint8_t(0x0u));  // 006C8FFB mov byte ptr [esp+0x84], 0x00
        CallAt(c, 0x0011D640, 0x006C9008);  // 006C9003 call 0x0011D640
    }
    c.eax = 0x54E3B2B6u;  // 006C9008 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 006C900D push eax
    Push(c, c.ecx);  // 006C900E push ecx
    c.eax = c.esp;  // 006C900F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006C9011 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 006C9015 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006C901C);  // 006C9017 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006C901C add esp, 0x08
    goto loc_006C8E98;  // 006C901F jmp 0x006C8E98
loc_006C9024:
    c.ecx = c.esp + 0x94u;  // 006C9024 lea ecx, [esp+0x94]
    W32(c.esp + 0x84u, 0xFFFFFFFFu);  // 006C902B mov dword ptr [esp+0x84], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006C903B);  // 006C9036 call 0x0011D640
    c.ecx = R32(c.esp + 0x7Cu);  // 006C903B mov ecx, [esp+0x7C]
    c.edi = Pop(c);  // 006C903F pop edi
    c.esi = Pop(c);  // 006C9040 pop esi
    c.ebp = Pop(c);  // 006C9041 pop ebp
    W32(c.fs_base, c.ecx);  // 006C9042 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006C9049 pop ebx
    c.esp = c.esp + 0x78u;  // 006C904A add esp, 0x78
    return Ret(c);  // 006C904D ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00692770) { decomp::BroLvl_omaha_beach_B1CeilingDust(ctx); }
DECOMP_FUNC(00694CC0) { decomp::BroLvl_omaheach_ScrEnt_GetScriptNoteworthy_GetOrigin_script_origin(ctx); }
DECOMP_FUNC(00696080) { decomp::BroLvl_omaheach_EndOnString_GetEntArray_event3_raft_done(ctx); }
DECOMP_FUNC(00696C40) { decomp::BroLvl_omaha_beach_PtBoatTurret(ctx); }
DECOMP_FUNC(00698450) { decomp::BroLvl_omaha_beach_SquadMortarNodes(ctx); }
DECOMP_FUNC(00698A00) { decomp::BroLvl_omaha_beach_First88MortarShell(ctx); }
DECOMP_FUNC(00698EC0) { decomp::BroLvl_omaha_beach_Event7KickMetalDoor(ctx); }
DECOMP_FUNC(0069ADE0) { decomp::BroLvl_omaha_beach_WarehouseCam(ctx); }
DECOMP_FUNC(006A0190) { decomp::BroLvl_omaheach_StartThread_ent_str_str_i_str_str_PROLOGUE_WaitTill_mine2_guy(ctx); }
DECOMP_FUNC(006A0670) { decomp::BroLvl_omaheach_StartThread_ent_str_str_i_str_str_PROLOGUE_WaitTill_mine2_guy_6A0670(ctx); }
DECOMP_FUNC(006A3FD0) { decomp::BroLvl_omaha_beach_Event9HedgerowGun(ctx); }
DECOMP_FUNC(006A93E0) { decomp::BroLvl_omaheach_GetEntArray_DynArray_Resize(ctx); }
DECOMP_FUNC(006B2A9A) { decomp::BroLvl_omaheach_Wait_ScrWait_NotifyName_trigger(ctx); }
DECOMP_FUNC(006B4CC0) { decomp::BroLvl_omaheach_StartThreadFunctor1_ScrIface_Jump9E8_6B4CC0(ctx); }
DECOMP_FUNC(006C4C50) { decomp::BroLvl_omaheach_Client_GetButton1_Wait_Spot_Target_click(ctx); }
DECOMP_FUNC(006C8D10) { decomp::BroLvl_omaha_beach_MortarTeam(ctx); }
