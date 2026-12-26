// script / BUCHHOLZ mission section, agent 2 round 29: buchholz level script functions that do not reach a script wait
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

// BroLvl_buchholz_StartFromSkiptoCvar (007601B0): calls ScrCall_GScr_GetCvar ("skipto"), the script interface's GScr_SetCvar ("skipto"), ScrCall_GScr_GetCvar ("artist"), the script interface's GScr_SetCvar ("artist"); in an SEH frame, its script strings released
void BroLvl_buchholz_StartFromSkiptoCvar(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 007601B0 push 0xFFFFFFFF
    Push(c, 0x3679A2u);  // 007601B2 push 0x3679A2
    c.eax = R32(c.fs_base);  // 007601B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007601BD push eax
    W32(c.fs_base, c.esp);  // 007601BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007601C5 sub esp, 0x08
    Push(c, c.ebx);  // 007601C8 push ebx
    c.eax = c.esp + 0x4u;  // 007601C9 lea eax, [esp+0x04]
    Push(c, 0x7F4CCCu);  // 007601CD push 0x7F4CCC
    Push(c, c.eax);  // 007601D2 push eax
    CallAt(c, 0x0011A6B0, 0x007601D8);  // 007601D3 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 007601D8 push 0x82DFEB
    Push(c, c.eax);  // 007601DD push eax
    W32(c.esp + 0x24u, 0x0u);  // 007601DE mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D7C0, 0x007601EB);  // 007601E6 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 007601EB add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 007601EE lea ecx, [esp+0x04]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 007601F2 mov bl, al
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 007601F4 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00760201);  // 007601FC call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00760203 jz 0x00760218
        Push(c, 0x82E098u);  // 00760205 push 0x82E098
        Push(c, 0x7F4CCCu);  // 0076020A push 0x7F4CCC
        CallAt(c, R32(0x9222E4u), 0x00760215);  // 0076020F call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 00760215 add esp, 0x08
    }
    c.ecx = c.esp + 0x8u;  // 00760218 lea ecx, [esp+0x08]
    Push(c, 0x7F4CC4u);  // 0076021C push 0x7F4CC4
    Push(c, c.ecx);  // 00760221 push ecx
    CallAt(c, 0x0011A6B0, 0x00760227);  // 00760222 call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 00760227 push 0x82DFEB
    Push(c, c.eax);  // 0076022C push eax
    W32(c.esp + 0x24u, 0x1u);  // 0076022D mov dword ptr [esp+0x24], 0x01
    CallAt(c, 0x0011D7C0, 0x0076023A);  // 00760235 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0076023A add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0076023D lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00760241 mov bl, al
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00760243 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00760250);  // 0076024B call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 00760252 pop ebx
    if (ua != 0) {  // 00760253 jz 0x00760268
        Push(c, 0x82E098u);  // 00760255 push 0x82E098
        Push(c, 0x7F4CC4u);  // 0076025A push 0x7F4CC4
        CallAt(c, R32(0x9222E4u), 0x00760265);  // 0076025F call [0x009222E4]
        c.esp = c.esp + 0x8u;  // 00760265 add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x8u);  // 00760268 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0076026C mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00760273 add esp, 0x14
    return Ret(c);  // 00760276 ret
}

// BroLvl_buchholz_SetObjectiveDone (00760280): calls the script interface's Scr_SetObjectiveState ("done"); in an SEH frame, its script strings released
void BroLvl_buchholz_SetObjectiveDone(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00760280 push 0xFFFFFFFF
    Push(c, 0x3679B4u);  // 00760282 push 0x3679B4
    c.eax = R32(c.fs_base);  // 00760287 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076028D push eax
    W32(c.fs_base, c.esp);  // 0076028E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00760295 push ecx
    Push(c, 0x83AE34u);  // 00760296 push 0x83AE34
    c.ecx = c.esp + 0x4u;  // 0076029B lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x007602A4);  // 0076029F call 0x0011EB50
    c.ecx = R32(c.esp + 0x14u);  // 007602A4 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 007602A8 lea eax, [esp]
    Push(c, c.eax);  // 007602AB push eax
    Push(c, c.ecx);  // 007602AC push ecx
    W32(c.esp + 0x14u, 0x0u);  // 007602AD mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x9222BCu), 0x007602BB);  // 007602B5 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 007602BB add esp, 0x08
    c.ecx = c.esp;  // 007602BE lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 007602C1 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007602CE);  // 007602C9 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 007602CE mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 007602D2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 007602D9 add esp, 0x10
    return Ret(c);  // 007602DC ret
}

// BroLvl_buchholz_PtrArray_RemoveValue (00760770): calls PtrArray_RemoveValue
void BroLvl_buchholz_PtrArray_RemoveValue(X86Context& c) {
    Push(c, c.ecx);  // 00760770 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 00760771 mov ecx, [esp+0x08]
    c.eax = c.esp;  // 00760775 mov eax, esp
    W32(c.eax, c.ecx);  // 00760777 mov [eax], ecx
    c.edx = R32(0x922078u);  // 00760779 mov edx, [0x00922078]
    c.edx = c.edx + 0x91Cu;  // 0076077F add edx, 0x91C
    Push(c, c.edx);  // 00760785 push edx
    CallAt(c, 0x0019BA60, 0x0076078B);  // 00760786 call 0x0019BA60
    c.esp = c.esp + 0x8u;  // 0076078B add esp, 0x08
    return Ret(c);  // 0076078E ret
}

// BroLvl_buchholz_EntSet29C (00760A70): calls the script interface's Ent_Set29C
void BroLvl_buchholz_EntSet29C(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00760A70 mov eax, [esp+0x04]
    Push(c, 0x0u);  // 00760A74 push 0x00
    Push(c, c.eax);  // 00760A76 push eax
    CallAt(c, R32(0x92255Cu), 0x00760A7D);  // 00760A77 call [0x0092255C]
    c.esp = c.esp + 0x8u;  // 00760A7D add esp, 0x08
    return Ret(c);  // 00760A80 ret
}

// BroLvl_buchholz_ReadLevelWord922078 (00760A90): calls ; sets to 1 the byte +0x934 of an object it holds (the level object for a notify)
void BroLvl_buchholz_ReadLevelWord922078(X86Context& c) {
    c.eax = R32(0x922078u);  // 00760A90 mov eax, [0x00922078]
    W8(c.eax + 0x934u, uint8_t(0x1u));  // 00760A95 mov byte ptr [eax+0x934], 0x01
    c.eax = R32(c.esp + 0x4u);  // 00760A9C mov eax, [esp+0x04]
    W32(c.eax, 0x0u);  // 00760AA0 mov dword ptr [eax], 0x00
    return Ret(c);  // 00760AA6 ret
}

// BroLvl_buchholz_KeyCE29C482Origin (00760AB0): calls ScrField_hce29c482, the script interface's ScrEnt_GetOrigin, the script interface's GameApi_SetPersistentVector, the script interface's ScrEnt_GetAngles, the script interface's GameApi_SetPersistentVector, ScrField_hce29c482, the script interface's ScrEnt_GetOrigin, the script interface's GameApi_SetPersistentVector, the script interface's ScrEnt_GetAngles, the script interface's GameApi_SetPersistentVector, ScrField_hce29c482, ScrCall_ScrEnt_GetOrigin, the script interface's GameApi_SetPersistentVector, ScrCall_ScrEnt_GetAngles, the script interface's GameApi_SetPersistentVector, ScrField_hce29c482, ScrCall_ScrEnt_GetOrigin, the script interface's GameApi_SetPersistentVector, ScrCall_ScrEnt_GetAngles, the script interface's GameApi_SetPersistentVector, ScrField_hce29c482, ScrCall_ScrEnt_GetOrigin, the script interface's GameApi_SetPersistentVector, ScrCall_ScrEnt_GetAngles, the script interface's GameApi_SetPersistentVector, ScrField_hce29c482, ScrCall_ScrEnt_GetOrigin, the script interface's GameApi_SetPersistentVector, ScrCall_ScrEnt_GetAngles, the script interface's GameApi_SetPersistentVector, ScrField_hce29c482, ScrCall_ScrEnt_GetOrigin, the script interface's GameApi_SetPersistentVector, ScrCall_ScrEnt_GetAngles, the script interface's GameApi_SetPersistentVector, ScrField_hce29c482, ScrCall_ScrEnt_GetOrigin, the script interface's GameApi_SetPersistentVector, ScrCall_ScrEnt_GetAngles, the script interface's GameApi_SetPersistentVector, ScrField_hce29c482, ScrCall_ScrEnt_GetOrigin, the script interface's GameApi_SetPersistentVector, ScrCall_ScrEnt_GetAngles, the script interface's GameApi_SetPersistentVector, ScrField_hce29c482, ScrCall_ScrEnt_GetOrigin, the script interface's GameApi_SetPersistentVector, ScrCall_ScrEnt_GetAngles, the script interface's GameApi_SetPersistentVector
void BroLvl_buchholz_KeyCE29C482Origin(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 00760AB0 sub esp, 0x18
    Push(c, c.esi);  // 00760AB3 push esi
    c.esi = R32(c.esp + 0x20u);  // 00760AB4 mov esi, [esp+0x20]
    Push(c, c.ecx);  // 00760AB8 push ecx
    c.eax = c.esp;  // 00760AB9 mov eax, esp
    W32(c.eax, c.esi);  // 00760ABB mov [eax], esi
    CallAt(c, 0x0018F890, 0x00760AC2);  // 00760ABD call 0x0018F890
    c.ecx = R32(c.eax);  // 00760AC2 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00760AC4 add esp, 0x04
    if (c.ecx == 0) {  // 00760AC9 jnz 0x00760B33
        c.eax = c.esp + 0x10u;  // 00760ACB lea eax, [esp+0x10]
        Push(c, c.esi);  // 00760ACF push esi
        Push(c, c.eax);  // 00760AD0 push eax
        CallAt(c, R32(0x922B20u), 0x00760AD7);  // 00760AD1 call [0x00922B20]
        c.ecx = R32(c.eax);  // 00760AD7 mov ecx, [eax]
        W32(c.esp + 0xCu, c.ecx);  // 00760AD9 mov [esp+0x0C], ecx
        c.edx = R32(c.eax + 0x4u);  // 00760ADD mov edx, [eax+0x04]
        c.ecx = c.esp + 0xCu;  // 00760AE0 lea ecx, [esp+0x0C]
        W32(c.esp + 0x10u, c.edx);  // 00760AE4 mov [esp+0x10], edx
        c.eax = R32(c.eax + 0x8u);  // 00760AE8 mov eax, [eax+0x08]
        Push(c, c.ecx);  // 00760AEB push ecx
        Push(c, 0x774CE78Au);  // 00760AEC push 0x774CE78A
        W32(c.esp + 0x1Cu, c.eax);  // 00760AF1 mov [esp+0x1C], eax
        CallAt(c, R32(0x922334u), 0x00760AFB);  // 00760AF5 call [0x00922334]
        c.edx = c.esp + 0x20u;  // 00760AFB lea edx, [esp+0x20]
        Push(c, c.esi);  // 00760AFF push esi
        Push(c, c.edx);  // 00760B00 push edx
        CallAt(c, R32(0x922BA0u), 0x00760B07);  // 00760B01 call [0x00922BA0]
        c.ecx = R32(c.eax);  // 00760B07 mov ecx, [eax]
        W32(c.esp + 0x1Cu, c.ecx);  // 00760B09 mov [esp+0x1C], ecx
        c.edx = R32(c.eax + 0x4u);  // 00760B0D mov edx, [eax+0x04]
        c.ecx = c.esp + 0x1Cu;  // 00760B10 lea ecx, [esp+0x1C]
        W32(c.esp + 0x20u, c.edx);  // 00760B14 mov [esp+0x20], edx
        c.eax = R32(c.eax + 0x8u);  // 00760B18 mov eax, [eax+0x08]
        Push(c, c.ecx);  // 00760B1B push ecx
        Push(c, 0x774CA3BEu);  // 00760B1C push 0x774CA3BE
        W32(c.esp + 0x2Cu, c.eax);  // 00760B21 mov [esp+0x2C], eax
        CallAt(c, R32(0x922334u), 0x00760B2B);  // 00760B25 call [0x00922334]
        c.esp = c.esp + 0x20u;  // 00760B2B add esp, 0x20
        c.esi = Pop(c);  // 00760B2E pop esi
        c.esp = c.esp + 0x18u;  // 00760B2F add esp, 0x18
        return Ret(c);  // 00760B32 ret
    }
    Push(c, c.ecx);  // 00760B33 push ecx
    c.eax = c.esp;  // 00760B34 mov eax, esp
    W32(c.eax, c.esi);  // 00760B36 mov [eax], esi
    CallAt(c, 0x0018F890, 0x00760B3D);  // 00760B38 call 0x0018F890
    c.ecx = R32(c.eax);  // 00760B3D mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00760B3F add esp, 0x04
    if (c.ecx == 0x1u) {  // 00760B45 jnz 0x00760BAF
        c.edx = c.esp + 0x10u;  // 00760B47 lea edx, [esp+0x10]
        Push(c, c.esi);  // 00760B4B push esi
        Push(c, c.edx);  // 00760B4C push edx
        CallAt(c, R32(0x922B20u), 0x00760B53);  // 00760B4D call [0x00922B20]
        c.ecx = R32(c.eax);  // 00760B53 mov ecx, [eax]
        W32(c.esp + 0xCu, c.ecx);  // 00760B55 mov [esp+0x0C], ecx
        c.edx = R32(c.eax + 0x4u);  // 00760B59 mov edx, [eax+0x04]
        c.ecx = c.esp + 0xCu;  // 00760B5C lea ecx, [esp+0x0C]
        W32(c.esp + 0x10u, c.edx);  // 00760B60 mov [esp+0x10], edx
        c.eax = R32(c.eax + 0x8u);  // 00760B64 mov eax, [eax+0x08]
        Push(c, c.ecx);  // 00760B67 push ecx
        Push(c, 0x47731EEu);  // 00760B68 push 0x47731EE
        W32(c.esp + 0x1Cu, c.eax);  // 00760B6D mov [esp+0x1C], eax
        CallAt(c, R32(0x922334u), 0x00760B77);  // 00760B71 call [0x00922334]
        c.edx = c.esp + 0x20u;  // 00760B77 lea edx, [esp+0x20]
        Push(c, c.esi);  // 00760B7B push esi
        Push(c, c.edx);  // 00760B7C push edx
        CallAt(c, R32(0x922BA0u), 0x00760B83);  // 00760B7D call [0x00922BA0]
        c.ecx = R32(c.eax);  // 00760B83 mov ecx, [eax]
        W32(c.esp + 0x1Cu, c.ecx);  // 00760B85 mov [esp+0x1C], ecx
        c.edx = R32(c.eax + 0x4u);  // 00760B89 mov edx, [eax+0x04]
        c.ecx = c.esp + 0x1Cu;  // 00760B8C lea ecx, [esp+0x1C]
        W32(c.esp + 0x20u, c.edx);  // 00760B90 mov [esp+0x20], edx
        c.eax = R32(c.eax + 0x8u);  // 00760B94 mov eax, [eax+0x08]
        Push(c, c.ecx);  // 00760B97 push ecx
        Push(c, 0x47775DAu);  // 00760B98 push 0x47775DA
        W32(c.esp + 0x2Cu, c.eax);  // 00760B9D mov [esp+0x2C], eax
        CallAt(c, R32(0x922334u), 0x00760BA7);  // 00760BA1 call [0x00922334]
        c.esp = c.esp + 0x20u;  // 00760BA7 add esp, 0x20
        c.esi = Pop(c);  // 00760BAA pop esi
        c.esp = c.esp + 0x18u;  // 00760BAB add esp, 0x18
        return Ret(c);  // 00760BAE ret
    }
    Push(c, c.ecx);  // 00760BAF push ecx
    c.eax = c.esp;  // 00760BB0 mov eax, esp
    W32(c.eax, c.esi);  // 00760BB2 mov [eax], esi
    CallAt(c, 0x0018F890, 0x00760BB9);  // 00760BB4 call 0x0018F890
    c.ecx = R32(c.eax);  // 00760BB9 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00760BBB add esp, 0x04
    if (c.ecx == 0x2u) {  // 00760BC1 jnz 0x00760C02
        c.edx = c.esp + 0x10u;  // 00760BC3 lea edx, [esp+0x10]
        Push(c, c.edx);  // 00760BC7 push edx
        c.ecx = c.esp + 0x24u;  // 00760BC8 lea ecx, [esp+0x24]
        CallAt(c, 0x00119DA0, 0x00760BD1);  // 00760BCC call 0x00119DA0
        Push(c, c.eax);  // 00760BD1 push eax
        Push(c, 0xA3546C96u);  // 00760BD2 push 0xA3546C96
        CallAt(c, R32(0x922334u), 0x00760BDD);  // 00760BD7 call [0x00922334]
        c.esp = c.esp + 0x8u;  // 00760BDD add esp, 0x08
        c.eax = c.esp + 0x4u;  // 00760BE0 lea eax, [esp+0x04]
        Push(c, c.eax);  // 00760BE4 push eax
        c.ecx = c.esp + 0x24u;  // 00760BE5 lea ecx, [esp+0x24]
        CallAt(c, 0x00119FF0, 0x00760BEE);  // 00760BE9 call 0x00119FF0
        Push(c, c.eax);  // 00760BEE push eax
        Push(c, 0xA35428A2u);  // 00760BEF push 0xA35428A2
        CallAt(c, R32(0x922334u), 0x00760BFA);  // 00760BF4 call [0x00922334]
        c.esp = c.esp + 0x8u;  // 00760BFA add esp, 0x08
        c.esi = Pop(c);  // 00760BFD pop esi
        c.esp = c.esp + 0x18u;  // 00760BFE add esp, 0x18
        return Ret(c);  // 00760C01 ret
    }
    Push(c, c.ecx);  // 00760C02 push ecx
    c.eax = c.esp;  // 00760C03 mov eax, esp
    W32(c.eax, c.esi);  // 00760C05 mov [eax], esi
    CallAt(c, 0x0018F890, 0x00760C0C);  // 00760C07 call 0x0018F890
    c.ecx = R32(c.eax);  // 00760C0C mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00760C0E add esp, 0x04
    if (c.ecx == 0x3u) {  // 00760C14 jnz 0x00760C55
        c.ecx = c.esp + 0x10u;  // 00760C16 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00760C1A push ecx
        c.ecx = c.esp + 0x24u;  // 00760C1B lea ecx, [esp+0x24]
        CallAt(c, 0x00119DA0, 0x00760C24);  // 00760C1F call 0x00119DA0
        Push(c, c.eax);  // 00760C24 push eax
        Push(c, 0xB361B17Bu);  // 00760C25 push 0xB361B17B
        CallAt(c, R32(0x922334u), 0x00760C30);  // 00760C2A call [0x00922334]
        c.esp = c.esp + 0x8u;  // 00760C30 add esp, 0x08
        c.edx = c.esp + 0x4u;  // 00760C33 lea edx, [esp+0x04]
        Push(c, c.edx);  // 00760C37 push edx
        c.ecx = c.esp + 0x24u;  // 00760C38 lea ecx, [esp+0x24]
        CallAt(c, 0x00119FF0, 0x00760C41);  // 00760C3C call 0x00119FF0
        Push(c, c.eax);  // 00760C41 push eax
        Push(c, 0xB361F54Fu);  // 00760C42 push 0xB361F54F
        CallAt(c, R32(0x922334u), 0x00760C4D);  // 00760C47 call [0x00922334]
        c.esp = c.esp + 0x8u;  // 00760C4D add esp, 0x08
        c.esi = Pop(c);  // 00760C50 pop esi
        c.esp = c.esp + 0x18u;  // 00760C51 add esp, 0x18
        return Ret(c);  // 00760C54 ret
    }
    Push(c, c.ecx);  // 00760C55 push ecx
    c.eax = c.esp;  // 00760C56 mov eax, esp
    W32(c.eax, c.esi);  // 00760C58 mov [eax], esi
    CallAt(c, 0x0018F890, 0x00760C5F);  // 00760C5A call 0x0018F890
    c.ecx = R32(c.eax);  // 00760C5F mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00760C61 add esp, 0x04
    if (c.ecx == 0x4u) {  // 00760C67 jnz 0x00760CA8
        c.eax = c.esp + 0x10u;  // 00760C69 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00760C6D push eax
        c.ecx = c.esp + 0x24u;  // 00760C6E lea ecx, [esp+0x24]
        CallAt(c, 0x00119DA0, 0x00760C77);  // 00760C72 call 0x00119DA0
        Push(c, c.eax);  // 00760C77 push eax
        Push(c, 0x44731EEu);  // 00760C78 push 0x44731EE
        CallAt(c, R32(0x922334u), 0x00760C83);  // 00760C7D call [0x00922334]
        c.esp = c.esp + 0x8u;  // 00760C83 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00760C86 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 00760C8A push ecx
        c.ecx = c.esp + 0x24u;  // 00760C8B lea ecx, [esp+0x24]
        CallAt(c, 0x00119FF0, 0x00760C94);  // 00760C8F call 0x00119FF0
        Push(c, c.eax);  // 00760C94 push eax
        Push(c, 0x44775DAu);  // 00760C95 push 0x44775DA
        CallAt(c, R32(0x922334u), 0x00760CA0);  // 00760C9A call [0x00922334]
        c.esp = c.esp + 0x8u;  // 00760CA0 add esp, 0x08
        c.esi = Pop(c);  // 00760CA3 pop esi
        c.esp = c.esp + 0x18u;  // 00760CA4 add esp, 0x18
        return Ret(c);  // 00760CA7 ret
    }
    Push(c, c.ecx);  // 00760CA8 push ecx
    c.eax = c.esp;  // 00760CA9 mov eax, esp
    W32(c.eax, c.esi);  // 00760CAB mov [eax], esi
    CallAt(c, 0x0018F890, 0x00760CB2);  // 00760CAD call 0x0018F890
    c.ecx = R32(c.eax);  // 00760CB2 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00760CB4 add esp, 0x04
    if (c.ecx == 0x5u) {  // 00760CBA jnz 0x00760CFB
        c.edx = c.esp + 0x10u;  // 00760CBC lea edx, [esp+0x10]
        Push(c, c.edx);  // 00760CC0 push edx
        c.ecx = c.esp + 0x24u;  // 00760CC1 lea ecx, [esp+0x24]
        CallAt(c, 0x00119DA0, 0x00760CCA);  // 00760CC5 call 0x00119DA0
        Push(c, c.eax);  // 00760CCA push eax
        Push(c, 0x45731EEu);  // 00760CCB push 0x45731EE
        CallAt(c, R32(0x922334u), 0x00760CD6);  // 00760CD0 call [0x00922334]
        c.esp = c.esp + 0x8u;  // 00760CD6 add esp, 0x08
        c.eax = c.esp + 0x4u;  // 00760CD9 lea eax, [esp+0x04]
        Push(c, c.eax);  // 00760CDD push eax
        c.ecx = c.esp + 0x24u;  // 00760CDE lea ecx, [esp+0x24]
        CallAt(c, 0x00119FF0, 0x00760CE7);  // 00760CE2 call 0x00119FF0
        Push(c, c.eax);  // 00760CE7 push eax
        Push(c, 0x45775DAu);  // 00760CE8 push 0x45775DA
        CallAt(c, R32(0x922334u), 0x00760CF3);  // 00760CED call [0x00922334]
        c.esp = c.esp + 0x8u;  // 00760CF3 add esp, 0x08
        c.esi = Pop(c);  // 00760CF6 pop esi
        c.esp = c.esp + 0x18u;  // 00760CF7 add esp, 0x18
        return Ret(c);  // 00760CFA ret
    }
    Push(c, c.ecx);  // 00760CFB push ecx
    c.eax = c.esp;  // 00760CFC mov eax, esp
    W32(c.eax, c.esi);  // 00760CFE mov [eax], esi
    CallAt(c, 0x0018F890, 0x00760D05);  // 00760D00 call 0x0018F890
    c.ecx = R32(c.eax);  // 00760D05 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00760D07 add esp, 0x04
    if (c.ecx == 0x6u) {  // 00760D0D jnz 0x00760D4E
        c.ecx = c.esp + 0x10u;  // 00760D0F lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00760D13 push ecx
        c.ecx = c.esp + 0x24u;  // 00760D14 lea ecx, [esp+0x24]
        CallAt(c, 0x00119DA0, 0x00760D1D);  // 00760D18 call 0x00119DA0
        Push(c, c.eax);  // 00760D1D push eax
        Push(c, 0x42731EEu);  // 00760D1E push 0x42731EE
        CallAt(c, R32(0x922334u), 0x00760D29);  // 00760D23 call [0x00922334]
        c.esp = c.esp + 0x8u;  // 00760D29 add esp, 0x08
        c.edx = c.esp + 0x4u;  // 00760D2C lea edx, [esp+0x04]
        Push(c, c.edx);  // 00760D30 push edx
        c.ecx = c.esp + 0x24u;  // 00760D31 lea ecx, [esp+0x24]
        CallAt(c, 0x00119FF0, 0x00760D3A);  // 00760D35 call 0x00119FF0
        Push(c, c.eax);  // 00760D3A push eax
        Push(c, 0x42775DAu);  // 00760D3B push 0x42775DA
        CallAt(c, R32(0x922334u), 0x00760D46);  // 00760D40 call [0x00922334]
        c.esp = c.esp + 0x8u;  // 00760D46 add esp, 0x08
        c.esi = Pop(c);  // 00760D49 pop esi
        c.esp = c.esp + 0x18u;  // 00760D4A add esp, 0x18
        return Ret(c);  // 00760D4D ret
    }
    Push(c, c.ecx);  // 00760D4E push ecx
    c.eax = c.esp;  // 00760D4F mov eax, esp
    W32(c.eax, c.esi);  // 00760D51 mov [eax], esi
    CallAt(c, 0x0018F890, 0x00760D58);  // 00760D53 call 0x0018F890
    c.ecx = R32(c.eax);  // 00760D58 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00760D5A add esp, 0x04
    if (c.ecx == 0x7u) {  // 00760D60 jnz 0x00760DA1
        c.eax = c.esp + 0x10u;  // 00760D62 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00760D66 push eax
        c.ecx = c.esp + 0x24u;  // 00760D67 lea ecx, [esp+0x24]
        CallAt(c, 0x00119DA0, 0x00760D70);  // 00760D6B call 0x00119DA0
        Push(c, c.eax);  // 00760D70 push eax
        Push(c, 0xB351B17Bu);  // 00760D71 push 0xB351B17B
        CallAt(c, R32(0x922334u), 0x00760D7C);  // 00760D76 call [0x00922334]
        c.esp = c.esp + 0x8u;  // 00760D7C add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00760D7F lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 00760D83 push ecx
        c.ecx = c.esp + 0x24u;  // 00760D84 lea ecx, [esp+0x24]
        CallAt(c, 0x00119FF0, 0x00760D8D);  // 00760D88 call 0x00119FF0
        Push(c, c.eax);  // 00760D8D push eax
        Push(c, 0xB351F54Fu);  // 00760D8E push 0xB351F54F
        CallAt(c, R32(0x922334u), 0x00760D99);  // 00760D93 call [0x00922334]
        c.esp = c.esp + 0x8u;  // 00760D99 add esp, 0x08
        c.esi = Pop(c);  // 00760D9C pop esi
        c.esp = c.esp + 0x18u;  // 00760D9D add esp, 0x18
        return Ret(c);  // 00760DA0 ret
    }
    Push(c, c.ecx);  // 00760DA1 push ecx
    c.eax = c.esp;  // 00760DA2 mov eax, esp
    W32(c.eax, c.esi);  // 00760DA4 mov [eax], esi
    CallAt(c, 0x0018F890, 0x00760DAB);  // 00760DA6 call 0x0018F890
    c.ecx = R32(c.eax);  // 00760DAB mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00760DAD add esp, 0x04
    if (c.ecx == 0x8u) {  // 00760DB3 jnz 0x00760DF4
        c.edx = c.esp + 0x10u;  // 00760DB5 lea edx, [esp+0x10]
        Push(c, c.edx);  // 00760DB9 push edx
        c.ecx = c.esp + 0x24u;  // 00760DBA lea ecx, [esp+0x24]
        CallAt(c, 0x00119DA0, 0x00760DC3);  // 00760DBE call 0x00119DA0
        Push(c, c.eax);  // 00760DC3 push eax
        Push(c, 0x43731EEu);  // 00760DC4 push 0x43731EE
        CallAt(c, R32(0x922334u), 0x00760DCF);  // 00760DC9 call [0x00922334]
        c.esp = c.esp + 0x8u;  // 00760DCF add esp, 0x08
        c.eax = c.esp + 0x4u;  // 00760DD2 lea eax, [esp+0x04]
        Push(c, c.eax);  // 00760DD6 push eax
        c.ecx = c.esp + 0x24u;  // 00760DD7 lea ecx, [esp+0x24]
        CallAt(c, 0x00119FF0, 0x00760DE0);  // 00760DDB call 0x00119FF0
        Push(c, c.eax);  // 00760DE0 push eax
        Push(c, 0x43775DAu);  // 00760DE1 push 0x43775DA
        CallAt(c, R32(0x922334u), 0x00760DEC);  // 00760DE6 call [0x00922334]
        c.esp = c.esp + 0x8u;  // 00760DEC add esp, 0x08
        c.esi = Pop(c);  // 00760DEF pop esi
        c.esp = c.esp + 0x18u;  // 00760DF0 add esp, 0x18
        return Ret(c);  // 00760DF3 ret
    }
    Push(c, c.ecx);  // 00760DF4 push ecx
    c.eax = c.esp;  // 00760DF5 mov eax, esp
    W32(c.eax, c.esi);  // 00760DF7 mov [eax], esi
    CallAt(c, 0x0018F890, 0x00760DFE);  // 00760DF9 call 0x0018F890
    c.ecx = R32(c.eax);  // 00760DFE mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00760E00 add esp, 0x04
    if (c.ecx == 0x9u) {  // 00760E06 jnz 0x00760E42
        c.ecx = c.esp + 0x10u;  // 00760E08 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00760E0C push ecx
        c.ecx = c.esp + 0x24u;  // 00760E0D lea ecx, [esp+0x24]
        CallAt(c, 0x00119DA0, 0x00760E16);  // 00760E11 call 0x00119DA0
        Push(c, c.eax);  // 00760E16 push eax
        Push(c, 0x40731EEu);  // 00760E17 push 0x40731EE
        CallAt(c, R32(0x922334u), 0x00760E22);  // 00760E1C call [0x00922334]
        c.esp = c.esp + 0x8u;  // 00760E22 add esp, 0x08
        c.edx = c.esp + 0x4u;  // 00760E25 lea edx, [esp+0x04]
        Push(c, c.edx);  // 00760E29 push edx
        c.ecx = c.esp + 0x24u;  // 00760E2A lea ecx, [esp+0x24]
        CallAt(c, 0x00119FF0, 0x00760E33);  // 00760E2E call 0x00119FF0
        Push(c, c.eax);  // 00760E33 push eax
        Push(c, 0x40775DAu);  // 00760E34 push 0x40775DA
        CallAt(c, R32(0x922334u), 0x00760E3F);  // 00760E39 call [0x00922334]
        c.esp = c.esp + 0x8u;  // 00760E3F add esp, 0x08
    }
    c.esi = Pop(c);  // 00760E42 pop esi
    c.esp = c.esp + 0x18u;  // 00760E43 add esp, 0x18
    return Ret(c);  // 00760E46 ret
}

// BroLvl_buchholz_NotifyABBC237F_Flag90D (00760ED0): calls the script interface's Scr_QueueNotify (notify hash 0xABBC237F); sets to 1 the byte +0x90D of an object it holds (the level object for a notify)
void BroLvl_buchholz_NotifyABBC237F_Flag90D(X86Context& c) {
    c.eax = R32(0x922078u);  // 00760ED0 mov eax, [0x00922078]
    W8(c.eax + 0x90Du, uint8_t(0x1u));  // 00760ED5 mov byte ptr [eax+0x90D], 0x01
    c.ecx = R32(0x922078u);  // 00760EDC mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x4u);  // 00760EE2 mov edx, [ecx+0x04]
    Push(c, 0xABBC237Fu);  // 00760EE5 push 0xABBC237F
    Push(c, c.edx);  // 00760EEA push edx
    CallAt(c, R32(0x9221A4u), 0x00760EF1);  // 00760EEB call [0x009221A4]
    c.eax = R32(c.esp + 0xCu);  // 00760EF1 mov eax, [esp+0x0C]
    c.esp = c.esp + 0x8u;  // 00760EF5 add esp, 0x08
    W32(c.eax, 0x0u);  // 00760EF8 mov dword ptr [eax], 0x00
    return Ret(c);  // 00760EFE ret
}

// BroLvl_buchholz_NotifyB3860EC8_Flag90F (00760F00): calls the script interface's Scr_QueueNotify (notify hash 0xB3860EC8); sets to 1 the byte +0x90F of an object it holds (the level object for a notify)
void BroLvl_buchholz_NotifyB3860EC8_Flag90F(X86Context& c) {
    c.eax = R32(0x922078u);  // 00760F00 mov eax, [0x00922078]
    W8(c.eax + 0x90Fu, uint8_t(0x1u));  // 00760F05 mov byte ptr [eax+0x90F], 0x01
    c.ecx = R32(0x922078u);  // 00760F0C mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x4u);  // 00760F12 mov edx, [ecx+0x04]
    Push(c, 0xB3860EC8u);  // 00760F15 push 0xB3860EC8
    Push(c, c.edx);  // 00760F1A push edx
    CallAt(c, R32(0x9221A4u), 0x00760F21);  // 00760F1B call [0x009221A4]
    c.eax = R32(c.esp + 0xCu);  // 00760F21 mov eax, [esp+0x0C]
    c.esp = c.esp + 0x8u;  // 00760F25 add esp, 0x08
    W32(c.eax, 0x0u);  // 00760F28 mov dword ptr [eax], 0x00
    return Ret(c);  // 00760F2E ret
}

// BroLvl_buchholz_NotifyF3860EC9_Flag911 (00760F30): calls the script interface's Scr_QueueNotify (notify hash 0xF3860EC9); sets to 1 the byte +0x911 of an object it holds (the level object for a notify)
void BroLvl_buchholz_NotifyF3860EC9_Flag911(X86Context& c) {
    c.eax = R32(0x922078u);  // 00760F30 mov eax, [0x00922078]
    W8(c.eax + 0x911u, uint8_t(0x1u));  // 00760F35 mov byte ptr [eax+0x911], 0x01
    c.ecx = R32(0x922078u);  // 00760F3C mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x4u);  // 00760F42 mov edx, [ecx+0x04]
    Push(c, 0xF3860EC9u);  // 00760F45 push 0xF3860EC9
    Push(c, c.edx);  // 00760F4A push edx
    CallAt(c, R32(0x9221A4u), 0x00760F51);  // 00760F4B call [0x009221A4]
    c.eax = R32(c.esp + 0xCu);  // 00760F51 mov eax, [esp+0x0C]
    c.esp = c.esp + 0x8u;  // 00760F55 add esp, 0x08
    W32(c.eax, 0x0u);  // 00760F58 mov dword ptr [eax], 0x00
    return Ret(c);  // 00760F5E ret
}

// BroLvl_buchholz_Notify73860EC9_Flag913 (00760F60): calls the script interface's Scr_QueueNotify (notify hash 0x73860EC9); sets to 1 the byte +0x913 of an object it holds (the level object for a notify)
void BroLvl_buchholz_Notify73860EC9_Flag913(X86Context& c) {
    c.eax = R32(0x922078u);  // 00760F60 mov eax, [0x00922078]
    W8(c.eax + 0x913u, uint8_t(0x1u));  // 00760F65 mov byte ptr [eax+0x913], 0x01
    c.ecx = R32(0x922078u);  // 00760F6C mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x4u);  // 00760F72 mov edx, [ecx+0x04]
    Push(c, 0x73860EC9u);  // 00760F75 push 0x73860EC9
    Push(c, c.edx);  // 00760F7A push edx
    CallAt(c, R32(0x9221A4u), 0x00760F81);  // 00760F7B call [0x009221A4]
    c.eax = R32(c.esp + 0xCu);  // 00760F81 mov eax, [esp+0x0C]
    c.esp = c.esp + 0x8u;  // 00760F85 add esp, 0x08
    W32(c.eax, 0x0u);  // 00760F88 mov dword ptr [eax], 0x00
    return Ret(c);  // 00760F8E ret
}

// BroLvl_buchholz_ActorSetRef12a0 (00760F90): calls the script interface's ScrActor_SetRef_12a0
void BroLvl_buchholz_ActorSetRef12a0(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 00760F90 mov edx, [esp+0x04]
    Push(c, c.ecx);  // 00760F94 push ecx
    c.ecx = R32(0x92208Cu);  // 00760F95 mov ecx, [0x0092208C]
    c.eax = c.esp;  // 00760F9B mov eax, esp
    Push(c, c.edx);  // 00760F9D push edx
    W32(c.eax, c.ecx);  // 00760F9E mov [eax], ecx
    CallAt(c, R32(0x922D74u), 0x00760FA6);  // 00760FA0 call [0x00922D74]
    c.esp = c.esp + 0x8u;  // 00760FA6 add esp, 0x08
    return Ret(c);  // 00760FA9 ret
}

// BroLvl_buchholz_KeyCE29C482OriginB (007610C0): calls ScrField_hce29c482, the script interface's ScrEnt_GetOrigin, the script interface's GameApi_SetPersistentVector, the script interface's ScrEnt_GetAngles, the script interface's GameApi_SetPersistentVector, ScrField_hce29c482, the script interface's ScrEnt_GetOrigin, the script interface's GameApi_SetPersistentVector, the script interface's ScrEnt_GetAngles, the script interface's GameApi_SetPersistentVector, ScrField_hce29c482, ScrCall_ScrEnt_GetOrigin, the script interface's GameApi_SetPersistentVector, ScrCall_ScrEnt_GetAngles, the script interface's GameApi_SetPersistentVector, ScrField_hce29c482, ScrCall_ScrEnt_GetOrigin, the script interface's GameApi_SetPersistentVector, ScrCall_ScrEnt_GetAngles, the script interface's GameApi_SetPersistentVector
void BroLvl_buchholz_KeyCE29C482OriginB(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 007610C0 sub esp, 0x18
    Push(c, c.esi);  // 007610C3 push esi
    c.esi = R32(c.esp + 0x20u);  // 007610C4 mov esi, [esp+0x20]
    Push(c, c.ecx);  // 007610C8 push ecx
    c.eax = c.esp;  // 007610C9 mov eax, esp
    W32(c.eax, c.esi);  // 007610CB mov [eax], esi
    CallAt(c, 0x0018F890, 0x007610D2);  // 007610CD call 0x0018F890
    c.ecx = R32(c.eax);  // 007610D2 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 007610D4 add esp, 0x04
    if (c.ecx == 0x1u) {  // 007610DA jnz 0x00761144
        c.eax = c.esp + 0x10u;  // 007610DC lea eax, [esp+0x10]
        Push(c, c.esi);  // 007610E0 push esi
        Push(c, c.eax);  // 007610E1 push eax
        CallAt(c, R32(0x922B20u), 0x007610E8);  // 007610E2 call [0x00922B20]
        c.ecx = R32(c.eax);  // 007610E8 mov ecx, [eax]
        W32(c.esp + 0xCu, c.ecx);  // 007610EA mov [esp+0x0C], ecx
        c.edx = R32(c.eax + 0x4u);  // 007610EE mov edx, [eax+0x04]
        c.ecx = c.esp + 0xCu;  // 007610F1 lea ecx, [esp+0x0C]
        W32(c.esp + 0x10u, c.edx);  // 007610F5 mov [esp+0x10], edx
        c.eax = R32(c.eax + 0x8u);  // 007610F9 mov eax, [eax+0x08]
        Push(c, c.ecx);  // 007610FC push ecx
        Push(c, 0x6545E59u);  // 007610FD push 0x6545E59
        W32(c.esp + 0x1Cu, c.eax);  // 00761102 mov [esp+0x1C], eax
        CallAt(c, R32(0x922334u), 0x0076110C);  // 00761106 call [0x00922334]
        c.edx = c.esp + 0x20u;  // 0076110C lea edx, [esp+0x20]
        Push(c, c.esi);  // 00761110 push esi
        Push(c, c.edx);  // 00761111 push edx
        CallAt(c, R32(0x922BA0u), 0x00761118);  // 00761112 call [0x00922BA0]
        c.ecx = R32(c.eax);  // 00761118 mov ecx, [eax]
        W32(c.esp + 0x1Cu, c.ecx);  // 0076111A mov [esp+0x1C], ecx
        c.edx = R32(c.eax + 0x4u);  // 0076111E mov edx, [eax+0x04]
        c.ecx = c.esp + 0x1Cu;  // 00761121 lea ecx, [esp+0x1C]
        W32(c.esp + 0x20u, c.edx);  // 00761125 mov [esp+0x20], edx
        c.eax = R32(c.eax + 0x8u);  // 00761129 mov eax, [eax+0x08]
        Push(c, c.ecx);  // 0076112C push ecx
        Push(c, 0x6541A6Du);  // 0076112D push 0x6541A6D
        W32(c.esp + 0x2Cu, c.eax);  // 00761132 mov [esp+0x2C], eax
        CallAt(c, R32(0x922334u), 0x0076113C);  // 00761136 call [0x00922334]
        c.esp = c.esp + 0x20u;  // 0076113C add esp, 0x20
        c.esi = Pop(c);  // 0076113F pop esi
        c.esp = c.esp + 0x18u;  // 00761140 add esp, 0x18
        return Ret(c);  // 00761143 ret
    }
    Push(c, c.ecx);  // 00761144 push ecx
    c.eax = c.esp;  // 00761145 mov eax, esp
    W32(c.eax, c.esi);  // 00761147 mov [eax], esi
    CallAt(c, 0x0018F890, 0x0076114E);  // 00761149 call 0x0018F890
    c.ecx = R32(c.eax);  // 0076114E mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00761150 add esp, 0x04
    if (c.ecx == 0x2u) {  // 00761156 jnz 0x007611C0
        c.edx = c.esp + 0x10u;  // 00761158 lea edx, [esp+0x10]
        Push(c, c.esi);  // 0076115C push esi
        Push(c, c.edx);  // 0076115D push edx
        CallAt(c, R32(0x922B20u), 0x00761164);  // 0076115E call [0x00922B20]
        c.ecx = R32(c.eax);  // 00761164 mov ecx, [eax]
        W32(c.esp + 0xCu, c.ecx);  // 00761166 mov [esp+0x0C], ecx
        c.edx = R32(c.eax + 0x4u);  // 0076116A mov edx, [eax+0x04]
        c.ecx = c.esp + 0xCu;  // 0076116D lea ecx, [esp+0x0C]
        W32(c.esp + 0x10u, c.edx);  // 00761171 mov [esp+0x10], edx
        c.eax = R32(c.eax + 0x8u);  // 00761175 mov eax, [eax+0x08]
        Push(c, c.ecx);  // 00761178 push ecx
        Push(c, 0x6645E59u);  // 00761179 push 0x6645E59
        W32(c.esp + 0x1Cu, c.eax);  // 0076117E mov [esp+0x1C], eax
        CallAt(c, R32(0x922334u), 0x00761188);  // 00761182 call [0x00922334]
        c.edx = c.esp + 0x20u;  // 00761188 lea edx, [esp+0x20]
        Push(c, c.esi);  // 0076118C push esi
        Push(c, c.edx);  // 0076118D push edx
        CallAt(c, R32(0x922BA0u), 0x00761194);  // 0076118E call [0x00922BA0]
        c.ecx = R32(c.eax);  // 00761194 mov ecx, [eax]
        W32(c.esp + 0x1Cu, c.ecx);  // 00761196 mov [esp+0x1C], ecx
        c.edx = R32(c.eax + 0x4u);  // 0076119A mov edx, [eax+0x04]
        c.ecx = c.esp + 0x1Cu;  // 0076119D lea ecx, [esp+0x1C]
        W32(c.esp + 0x20u, c.edx);  // 007611A1 mov [esp+0x20], edx
        c.eax = R32(c.eax + 0x8u);  // 007611A5 mov eax, [eax+0x08]
        Push(c, c.ecx);  // 007611A8 push ecx
        Push(c, 0x6641A6Du);  // 007611A9 push 0x6641A6D
        W32(c.esp + 0x2Cu, c.eax);  // 007611AE mov [esp+0x2C], eax
        CallAt(c, R32(0x922334u), 0x007611B8);  // 007611B2 call [0x00922334]
        c.esp = c.esp + 0x20u;  // 007611B8 add esp, 0x20
        c.esi = Pop(c);  // 007611BB pop esi
        c.esp = c.esp + 0x18u;  // 007611BC add esp, 0x18
        return Ret(c);  // 007611BF ret
    }
    Push(c, c.ecx);  // 007611C0 push ecx
    c.eax = c.esp;  // 007611C1 mov eax, esp
    W32(c.eax, c.esi);  // 007611C3 mov [eax], esi
    CallAt(c, 0x0018F890, 0x007611CA);  // 007611C5 call 0x0018F890
    c.ecx = R32(c.eax);  // 007611CA mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 007611CC add esp, 0x04
    if (c.ecx == 0x3u) {  // 007611D2 jnz 0x00761213
        c.edx = c.esp + 0x10u;  // 007611D4 lea edx, [esp+0x10]
        Push(c, c.edx);  // 007611D8 push edx
        c.ecx = c.esp + 0x24u;  // 007611D9 lea ecx, [esp+0x24]
        CallAt(c, 0x00119DA0, 0x007611E2);  // 007611DD call 0x00119DA0
        Push(c, c.eax);  // 007611E2 push eax
        Push(c, 0x6745E59u);  // 007611E3 push 0x6745E59
        CallAt(c, R32(0x922334u), 0x007611EE);  // 007611E8 call [0x00922334]
        c.esp = c.esp + 0x8u;  // 007611EE add esp, 0x08
        c.eax = c.esp + 0x4u;  // 007611F1 lea eax, [esp+0x04]
        Push(c, c.eax);  // 007611F5 push eax
        c.ecx = c.esp + 0x24u;  // 007611F6 lea ecx, [esp+0x24]
        CallAt(c, 0x00119FF0, 0x007611FF);  // 007611FA call 0x00119FF0
        Push(c, c.eax);  // 007611FF push eax
        Push(c, 0x6741A6Du);  // 00761200 push 0x6741A6D
        CallAt(c, R32(0x922334u), 0x0076120B);  // 00761205 call [0x00922334]
        c.esp = c.esp + 0x8u;  // 0076120B add esp, 0x08
        c.esi = Pop(c);  // 0076120E pop esi
        c.esp = c.esp + 0x18u;  // 0076120F add esp, 0x18
        return Ret(c);  // 00761212 ret
    }
    Push(c, c.ecx);  // 00761213 push ecx
    c.eax = c.esp;  // 00761214 mov eax, esp
    W32(c.eax, c.esi);  // 00761216 mov [eax], esi
    CallAt(c, 0x0018F890, 0x0076121D);  // 00761218 call 0x0018F890
    c.ecx = R32(c.eax);  // 0076121D mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0076121F add esp, 0x04
    if (c.ecx == 0x4u) {  // 00761225 jnz 0x00761261
        c.ecx = c.esp + 0x10u;  // 00761227 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0076122B push ecx
        c.ecx = c.esp + 0x24u;  // 0076122C lea ecx, [esp+0x24]
        CallAt(c, 0x00119DA0, 0x00761235);  // 00761230 call 0x00119DA0
        Push(c, c.eax);  // 00761235 push eax
        Push(c, 0x6045E59u);  // 00761236 push 0x6045E59
        CallAt(c, R32(0x922334u), 0x00761241);  // 0076123B call [0x00922334]
        c.esp = c.esp + 0x8u;  // 00761241 add esp, 0x08
        c.edx = c.esp + 0x4u;  // 00761244 lea edx, [esp+0x04]
        Push(c, c.edx);  // 00761248 push edx
        c.ecx = c.esp + 0x24u;  // 00761249 lea ecx, [esp+0x24]
        CallAt(c, 0x00119FF0, 0x00761252);  // 0076124D call 0x00119FF0
        Push(c, c.eax);  // 00761252 push eax
        Push(c, 0x6041A6Du);  // 00761253 push 0x6041A6D
        CallAt(c, R32(0x922334u), 0x0076125E);  // 00761258 call [0x00922334]
        c.esp = c.esp + 0x8u;  // 0076125E add esp, 0x08
    }
    c.esi = Pop(c);  // 00761261 pop esi
    c.esp = c.esp + 0x18u;  // 00761262 add esp, 0x18
    return Ret(c);  // 00761265 ret
}

// BroLvl_buchholz_Notify6651B4F0_Flag8A4 (00761270): calls the script interface's Scr_QueueNotify (notify hash 0x6651B4F0); sets to 1 the byte +0x8A4 of an object it holds (the level object for a notify)
void BroLvl_buchholz_Notify6651B4F0_Flag8A4(X86Context& c) {
    c.eax = R32(0x922078u);  // 00761270 mov eax, [0x00922078]
    W8(c.eax + 0x8A4u, uint8_t(0x1u));  // 00761275 mov byte ptr [eax+0x8A4], 0x01
    c.ecx = R32(0x922078u);  // 0076127C mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x4u);  // 00761282 mov edx, [ecx+0x04]
    Push(c, 0x6651B4F0u);  // 00761285 push 0x6651B4F0
    Push(c, c.edx);  // 0076128A push edx
    CallAt(c, R32(0x9221A4u), 0x00761291);  // 0076128B call [0x009221A4]
    c.eax = R32(c.esp + 0xCu);  // 00761291 mov eax, [esp+0x0C]
    c.esp = c.esp + 0x8u;  // 00761295 add esp, 0x08
    W32(c.eax, 0x0u);  // 00761298 mov dword ptr [eax], 0x00
    return Ret(c);  // 0076129E ret
}

// BroLvl_buchholz_Notify6051B4F0_Flag8A5 (007612A0): calls the script interface's Scr_QueueNotify (notify hash 0x6051B4F0); sets to 1 the byte +0x8A5 of an object it holds (the level object for a notify)
void BroLvl_buchholz_Notify6051B4F0_Flag8A5(X86Context& c) {
    c.eax = R32(0x922078u);  // 007612A0 mov eax, [0x00922078]
    W8(c.eax + 0x8A5u, uint8_t(0x1u));  // 007612A5 mov byte ptr [eax+0x8A5], 0x01
    c.ecx = R32(0x922078u);  // 007612AC mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x4u);  // 007612B2 mov edx, [ecx+0x04]
    Push(c, 0x6051B4F0u);  // 007612B5 push 0x6051B4F0
    Push(c, c.edx);  // 007612BA push edx
    CallAt(c, R32(0x9221A4u), 0x007612C1);  // 007612BB call [0x009221A4]
    c.eax = R32(c.esp + 0xCu);  // 007612C1 mov eax, [esp+0x0C]
    c.esp = c.esp + 0x8u;  // 007612C5 add esp, 0x08
    W32(c.eax, 0x0u);  // 007612C8 mov dword ptr [eax], 0x00
    return Ret(c);  // 007612CE ret
}

// BroLvl_buchholz_SetSentientInt30Float18 (007612D0): calls the script interface's ScrSentient_SetInt_30, the script interface's ScrSentient_SetFloat_18, the script interface's Actor_SetAllowedStances
void BroLvl_buchholz_SetSentientInt30Float18(X86Context& c) {
    Push(c, c.esi);  // 007612D0 push esi
    c.esi = R32(c.esp + 0x8u);  // 007612D1 mov esi, [esp+0x08]
    Push(c, 0x1u);  // 007612D5 push 0x01
    Push(c, c.esi);  // 007612D7 push esi
    CallAt(c, R32(0x922E0Cu), 0x007612DE);  // 007612D8 call [0x00922E0C]
    Push(c, 0x41200000u);  // 007612DE push 0x41200000
    Push(c, c.esi);  // 007612E3 push esi
    CallAt(c, R32(0x922DF4u), 0x007612EA);  // 007612E4 call [0x00922DF4]
    Push(c, 0x70B89A4u);  // 007612EA push 0x70B89A4
    Push(c, 0x70B89A4u);  // 007612EF push 0x70B89A4
    Push(c, 0x70B89A4u);  // 007612F4 push 0x70B89A4
    Push(c, c.esi);  // 007612F9 push esi
    CallAt(c, R32(0x922710u), 0x00761300);  // 007612FA call [0x00922710]
    c.esp = c.esp + 0x20u;  // 00761300 add esp, 0x20
    c.esi = Pop(c);  // 00761303 pop esi
    return Ret(c);  // 00761304 ret
}

// BroLvl_buchholz_Actor_SetAllowedStances (00761340): calls the script interface's Actor_SetAllowedStances
void BroLvl_buchholz_Actor_SetAllowedStances(X86Context& c) {
    c.ecx = R32(0x922078u);  // 00761340 mov ecx, [0x00922078]
    c.eax = R32(c.esp + 0x4u);  // 00761346 mov eax, [esp+0x04]
    if (c.eax != R32(c.ecx + 0x8D0u)) {  // 00761350 jz 0x0076135A
        if (c.eax != R32(c.ecx + 0x868u)) goto loc_00761373;  // 00761358 jnz 0x00761373
    }
    Push(c, 0xC1165808u);  // 0076135A push 0xC1165808
    Push(c, 0xC1165808u);  // 0076135F push 0xC1165808
    Push(c, 0xC1165808u);  // 00761364 push 0xC1165808
    Push(c, c.eax);  // 00761369 push eax
    CallAt(c, R32(0x922710u), 0x00761370);  // 0076136A call [0x00922710]
    c.esp = c.esp + 0x10u;  // 00761370 add esp, 0x10
loc_00761373:
    return Ret(c);  // 00761373 ret
}

// BroLvl_buchholz_NiceWorkDialog (00761380): calls the script interface's GScr_PlaySoundWithNotify ("BUC_E08L01_TAN_NiceWorkSe"); in an SEH frame, its script strings released
void BroLvl_buchholz_NiceWorkDialog(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00761380 push 0xFFFFFFFF
    Push(c, 0x367A94u);  // 00761382 push 0x367A94
    c.eax = R32(c.fs_base);  // 00761387 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076138D push eax
    W32(c.fs_base, c.esp);  // 0076138E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00761395 push ecx
    Push(c, 0x82070Cu);  // 00761396 push 0x82070C
    c.ecx = c.esp + 0x4u;  // 0076139B lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x007613A4);  // 0076139F call 0x0011EB50
    c.ecx = R32(0x92208Cu);  // 007613A4 mov ecx, [0x0092208C]
    Push(c, 0x0u);  // 007613AA push 0x00
    Push(c, 0xF7458E42u);  // 007613AC push 0xF7458E42
    c.eax = c.esp + 0x8u;  // 007613B1 lea eax, [esp+0x08]
    Push(c, c.eax);  // 007613B5 push eax
    Push(c, c.ecx);  // 007613B6 push ecx
    W32(c.esp + 0x1Cu, 0x0u);  // 007613B7 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x92220Cu), 0x007613C5);  // 007613BF call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 007613C5 add esp, 0x10
    c.ecx = c.esp;  // 007613C8 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 007613CB mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007613D8);  // 007613D3 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 007613D8 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 007613DC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 007613E3 add esp, 0x10
    return Ret(c);  // 007613E6 ret
}

// BroLvl_buchholz_SpawnOriginForward (00761740): calls the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's GScr_PlaySound ("snow_light_lo"); in an SEH frame, its script strings released
void BroLvl_buchholz_SpawnOriginForward(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00761740 push 0xFFFFFFFF
    Push(c, 0x367AD0u);  // 00761742 push 0x367AD0
    c.eax = R32(c.fs_base);  // 00761747 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076174D push eax
    W32(c.fs_base, c.esp);  // 0076174E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 00761755 sub esp, 0x40
    c.eax = R32(0x92208Cu);  // 00761758 mov eax, [0x0092208C]
    Push(c, c.esi);  // 0076175D push esi
    Push(c, c.eax);  // 0076175E push eax
    c.ecx = c.esp + 0x30u;  // 0076175F lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00761763 push ecx
    CallAt(c, R32(0x922BA0u), 0x0076176A);  // 00761764 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0076176A mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0076176C movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x28u, c.edx);  // 00761774 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 00761778 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 0076177B mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0076177F mov edx, [eax+0x08]
    c.eax = c.esp + 0x28u;  // 00761782 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00761786 push eax
    c.ecx = c.esp + 0x20u;  // 00761787 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0076178B push ecx
    W32(c.esp + 0x38u, c.edx);  // 0076178C mov [esp+0x38], edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00761790 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00761796 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0076179C movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922290u), 0x007617A8);  // 007617A2 call [0x00922290]
    c.ecx = R32(c.esp + 0x2Cu);  // 007617A8 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x24u);  // 007617AC mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 007617B0 mov eax, [esp+0x28]
    c.esp = c.esp + 0x10u;  // 007617B4 add esp, 0x10
    W32(c.esp + 0x28u, c.ecx);  // 007617B7 mov [esp+0x28], ecx
    Push(c, 0x83AB88u);  // 007617BB push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 007617C0 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.edx);  // 007617C4 mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.eax);  // 007617C8 mov [esp+0x28], eax
    CallAt(c, 0x0011EB50, 0x007617D1);  // 007617CC call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB3Cu));  // 007617D1 movss xmm0, dword ptr [0x0083EB3C]
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 007617D9 movss xmm1, dword ptr [esp+0x28]
    c.edx = R32(0x92208Cu);  // 007617DF mov edx, [0x0092208C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 007617E5 mulss xmm1, xmm0
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 007617E9 movss [esp+0x0C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 007617EF movss xmm1, dword ptr [esp+0x24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 007617F5 mulss xmm1, xmm0
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 007617F9 movss [esp+0x10], xmm1
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 007617FF movss xmm1, dword ptr [esp+0x20]
    Push(c, c.edx);  // 00761805 push edx
    c.eax = c.esp + 0x3Cu;  // 00761806 lea eax, [esp+0x3C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0076180A mulss xmm1, xmm0
    Push(c, c.eax);  // 0076180E push eax
    W32(c.esp + 0x54u, 0x0u);  // 0076180F mov dword ptr [esp+0x54], 0x00
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 00761817 movss [esp+0x34], xmm1
    CallAt(c, R32(0x922B20u), 0x00761823);  // 0076181D call [0x00922B20]
    c.ecx = R32(c.eax);  // 00761823 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00761825 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00761828 mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 0076182B mov [esp+0x28], ecx
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 0076182F movss xmm2, dword ptr [esp+0x28]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x34u));  // 00761835 addss xmm2, [esp+0x34]
    W32(c.esp + 0x2Cu, c.edx);  // 0076183B mov [esp+0x2C], edx
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0076183F movss xmm1, dword ptr [esp+0x2C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x18u));  // 00761845 addss xmm1, [esp+0x18]
    Push(c, 0x0u);  // 0076184B push 0x00
    c.ecx = c.esp + 0x20u;  // 0076184D lea ecx, [esp+0x20]
    W32(c.esp + 0x34u, c.eax);  // 00761851 mov [esp+0x34], eax
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00761855 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 0076185B addss xmm0, [esp+0x18]
    Push(c, c.ecx);  // 00761861 push ecx
    c.edx = c.esp + 0x14u;  // 00761862 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00761866 push edx
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 00761867 movss [esp+0x28], xmm2
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0076186D movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00761873 movss [esp+0x30], xmm0
    CallAt(c, R32(0x9222F0u), 0x0076187F);  // 00761879 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0076187F add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00761882 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00761886 mov esi, eax
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 00761888 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00761895);  // 00761890 call 0x0011D640
    c.eax = R32(0x92208Cu);  // 00761895 mov eax, [0x0092208C]
    Push(c, c.eax);  // 0076189A push eax
    Push(c, c.esi);  // 0076189B push esi
    CallAt(c, R32(0x9224FCu), 0x007618A2);  // 0076189C call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 007618A2 add esp, 0x08
    Push(c, 0x820728u);  // 007618A5 push 0x820728
    c.ecx = c.esp + 0xCu;  // 007618AA lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007618B3);  // 007618AE call 0x0011EB50
    Push(c, 0x0u);  // 007618B3 push 0x00
    Push(c, 0x0u);  // 007618B5 push 0x00
    Push(c, 0x0u);  // 007618B7 push 0x00
    c.ecx = c.esp + 0x14u;  // 007618B9 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 007618BD push ecx
    Push(c, c.esi);  // 007618BE push esi
    W32(c.esp + 0x60u, 0x1u);  // 007618BF mov dword ptr [esp+0x60], 0x01
    CallAt(c, R32(0x9221DCu), 0x007618CD);  // 007618C7 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007618CD add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 007618D0 lea ecx, [esp+0x08]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 007618D4 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007618E1);  // 007618DC call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 007618E1 mov ecx, [esp+0x44]
    c.esi = Pop(c);  // 007618E5 pop esi
    W32(c.fs_base, c.ecx);  // 007618E6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x4Cu;  // 007618ED add esp, 0x4C
    return Ret(c);  // 007618F0 ret
}

// BroLvl_buchholz_GetEntArray (00761B90): calls the script interface's GScr_GetEntArray; in an SEH frame, its script strings released
void BroLvl_buchholz_GetEntArray(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00761B90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00761B96 push 0xFFFFFFFF
    Push(c, 0x367B06u);  // 00761B98 push 0x367B06
    Push(c, c.eax);  // 00761B9D push eax
    W32(c.fs_base, c.esp);  // 00761B9E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00761BA5 push esi
    c.eax = R32(c.esp + 0x1Cu);  // 00761BA6 mov eax, [esp+0x1C]
    Push(c, 0x0u);  // 00761BAA push 0x00
    Push(c, 0x0u);  // 00761BAC push 0x00
    Push(c, 0x0u);  // 00761BAE push 0x00
    Push(c, c.eax);  // 00761BB0 push eax
    c.ecx = c.esp + 0x28u;  // 00761BB1 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00761BB5 push ecx
    W32(c.esp + 0x20u, 0x0u);  // 00761BB6 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9221C4u), 0x00761BC4);  // 00761BBE call [0x009221C4]
    c.esi = R32(c.esp + 0x28u);  // 00761BC4 mov esi, [esp+0x28]
    c.esp = c.esp + 0x14u;  // 00761BC8 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00761BCB lea ecx, [esp+0x18]
    W32(c.esi, c.eax);  // 00761BCF mov [esi], eax
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00761BD1 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00761BDE);  // 00761BD9 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00761BDE mov ecx, [esp+0x04]
    c.eax = c.esi;  // 00761BE2 mov eax, esi
    W32(c.fs_base, c.ecx);  // 00761BE4 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00761BEB pop esi
    c.esp = c.esp + 0xCu;  // 00761BEC add esp, 0x0C
    return Ret(c);  // 00761BEF ret
}

// BroLvl_buchholz_GetNode (00761BF0): calls the script interface's GScr_GetNode; in an SEH frame, its script strings released
void BroLvl_buchholz_GetNode(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00761BF0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00761BF6 push 0xFFFFFFFF
    Push(c, 0x367B20u);  // 00761BF8 push 0x367B20
    Push(c, c.eax);  // 00761BFD push eax
    W32(c.fs_base, c.esp);  // 00761BFE mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00761C05 push esi
    Push(c, 0x0u);  // 00761C06 push 0x00
    Push(c, 0x0u);  // 00761C08 push 0x00
    c.eax = c.esp + 0x24u;  // 00761C0A lea eax, [esp+0x24]
    Push(c, c.eax);  // 00761C0E push eax
    c.ecx = c.esp + 0x24u;  // 00761C0F lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00761C13 push ecx
    W32(c.esp + 0x1Cu, 0x1u);  // 00761C14 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, R32(0x9221CCu), 0x00761C22);  // 00761C1C call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00761C22 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 00761C28 jnz 0x00761C2C
        c.eax = 0u;  // 00761C2A xor eax, eax
    }
    c.esi = R32(c.esp + 0x14u);  // 00761C2C mov esi, [esp+0x14]
    c.ecx = c.esp + 0x18u;  // 00761C30 lea ecx, [esp+0x18]
    W32(c.esi, c.eax);  // 00761C34 mov [esi], eax
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 00761C36 mov byte ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D640, 0x00761C40);  // 00761C3B call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00761C40 lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00761C44 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00761C51);  // 00761C4C call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00761C51 mov ecx, [esp+0x04]
    c.eax = c.esi;  // 00761C55 mov eax, esi
    W32(c.fs_base, c.ecx);  // 00761C57 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00761C5E pop esi
    c.esp = c.esp + 0xCu;  // 00761C5F add esp, 0x0C
    return Ret(c);  // 00761C62 ret
}

// BroLvl_buchholz_GetVehicleNodeByTargetname (00761C70): calls the script interface's GScr_GetVehicleNode ("targetname"); sets to 1 the byte +0x20 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_GetVehicleNodeByTargetname(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00761C70 push 0xFFFFFFFF
    Push(c, 0x367B3Au);  // 00761C72 push 0x367B3A
    c.eax = R32(c.fs_base);  // 00761C77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00761C7D push eax
    W32(c.fs_base, c.esp);  // 00761C7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00761C85 push ecx
    Push(c, c.esi);  // 00761C86 push esi
    Push(c, 0x82DDA8u);  // 00761C87 push 0x82DDA8
    c.ecx = c.esp + 0x8u;  // 00761C8C lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0x0u);  // 00761C90 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011EB50, 0x00761C9D);  // 00761C98 call 0x0011EB50
    Push(c, 0x0u);  // 00761C9D push 0x00
    Push(c, 0x0u);  // 00761C9F push 0x00
    c.eax = c.esp + 0xCu;  // 00761CA1 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00761CA5 push eax
    c.ecx = c.esp + 0x28u;  // 00761CA6 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00761CAA push ecx
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00761CAB mov byte ptr [esp+0x20], 0x01
    CallAt(c, R32(0x9221D0u), 0x00761CB6);  // 00761CB0 call [0x009221D0]
    c.esi = R32(c.esp + 0x28u);  // 00761CB6 mov esi, [esp+0x28]
    c.esp = c.esp + 0x10u;  // 00761CBA add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00761CBD lea ecx, [esp+0x04]
    W32(c.esi, c.eax);  // 00761CC1 mov [esi], eax
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 00761CC3 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x00761CCD);  // 00761CC8 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00761CCD lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00761CD1 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00761CDE);  // 00761CD9 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00761CDE mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00761CE2 mov eax, esi
    c.esi = Pop(c);  // 00761CE4 pop esi
    W32(c.fs_base, c.ecx);  // 00761CE5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00761CEC add esp, 0x10
    return Ret(c);  // 00761CEF ret
}

// BroLvl_buchholz_GetVehicleNode (00761CF0): calls the script interface's GScr_GetVehicleNode; in an SEH frame, its script strings released
void BroLvl_buchholz_GetVehicleNode(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00761CF0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00761CF6 push 0xFFFFFFFF
    Push(c, 0x367B54u);  // 00761CF8 push 0x367B54
    Push(c, c.eax);  // 00761CFD push eax
    W32(c.fs_base, c.esp);  // 00761CFE mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00761D05 push esi
    Push(c, 0x0u);  // 00761D06 push 0x00
    Push(c, 0x0u);  // 00761D08 push 0x00
    c.eax = c.esp + 0x24u;  // 00761D0A lea eax, [esp+0x24]
    Push(c, c.eax);  // 00761D0E push eax
    c.ecx = c.esp + 0x24u;  // 00761D0F lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00761D13 push ecx
    W32(c.esp + 0x1Cu, 0x1u);  // 00761D14 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, R32(0x9221D0u), 0x00761D22);  // 00761D1C call [0x009221D0]
    c.esi = R32(c.esp + 0x24u);  // 00761D22 mov esi, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 00761D26 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00761D29 lea ecx, [esp+0x18]
    W32(c.esi, c.eax);  // 00761D2D mov [esi], eax
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 00761D2F mov byte ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D640, 0x00761D39);  // 00761D34 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00761D39 lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00761D3D mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00761D4A);  // 00761D45 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00761D4A mov ecx, [esp+0x04]
    c.eax = c.esi;  // 00761D4E mov eax, esi
    W32(c.fs_base, c.ecx);  // 00761D50 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00761D57 pop esi
    c.esp = c.esp + 0xCu;  // 00761D58 add esp, 0x0C
    return Ret(c);  // 00761D5B ret
}

// BroLvl_buchholz_SetEntFlag4000000 (00761D60): calls the script interface's GScr_SetEntFlag4000000 (5 times)
void BroLvl_buchholz_SetEntFlag4000000(X86Context& c) {
    c.eax = R32(0x922078u);  // 00761D60 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x870u);  // 00761D65 mov ecx, [eax+0x870]
    Push(c, c.ecx);  // 00761D6B push ecx
    CallAt(c, R32(0x922A40u), 0x00761D72);  // 00761D6C call [0x00922A40]
    c.edx = R32(0x922078u);  // 00761D72 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x874u);  // 00761D78 mov eax, [edx+0x874]
    Push(c, c.eax);  // 00761D7E push eax
    CallAt(c, R32(0x922A40u), 0x00761D85);  // 00761D7F call [0x00922A40]
    c.ecx = R32(0x922078u);  // 00761D85 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x8D0u);  // 00761D8B mov edx, [ecx+0x8D0]
    Push(c, c.edx);  // 00761D91 push edx
    CallAt(c, R32(0x922A40u), 0x00761D98);  // 00761D92 call [0x00922A40]
    c.eax = R32(0x922078u);  // 00761D98 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x930u);  // 00761D9D mov ecx, [eax+0x930]
    Push(c, c.ecx);  // 00761DA3 push ecx
    CallAt(c, R32(0x922A40u), 0x00761DAA);  // 00761DA4 call [0x00922A40]
    c.edx = R32(0x922078u);  // 00761DAA mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x868u);  // 00761DB0 mov eax, [edx+0x868]
    Push(c, c.eax);  // 00761DB6 push eax
    CallAt(c, R32(0x922A40u), 0x00761DBD);  // 00761DB7 call [0x00922A40]
    c.esp = c.esp + 0x14u;  // 00761DBD add esp, 0x14
    return Ret(c);  // 00761DC0 ret
}

// BroLvl_buchholz_DirectionBetween (00762650): calls the script interface's ScrEnt_GetOrigin, the script interface's Scr_VectorNormalize, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward
void BroLvl_buchholz_DirectionBetween(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x94u;  // 00762650 sub esp, 0x94
    Push(c, c.esi);  // 00762656 push esi
    c.esi = R32(c.esp + 0xA0u);  // 00762657 mov esi, [esp+0xA0]
    c.eax = c.esp + 0x44u;  // 0076265E lea eax, [esp+0x44]
    Push(c, c.esi);  // 00762662 push esi
    Push(c, c.eax);  // 00762663 push eax
    CallAt(c, R32(0x922B20u), 0x0076266A);  // 00762664 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0076266A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0076266C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0076266F mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0xACu));  // 00762672 movss xmm0, dword ptr [esp+0xAC]
    W32(c.esp + 0x18u, c.ecx);  // 0076267B mov [esp+0x18], ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x18u);  // 0076267F subss xmm0, [esp+0x18]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00762685 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.esp + 0xB0u));  // 0076268B movss xmm0, dword ptr [esp+0xB0]
    W32(c.esp + 0x1Cu, c.edx);  // 00762694 mov [esp+0x1C], edx
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x1Cu);  // 00762698 subss xmm0, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0076269E movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.esp + 0xB4u));  // 007626A4 movss xmm0, dword ptr [esp+0xB4]
    c.ecx = c.esp + 0x28u;  // 007626AD lea ecx, [esp+0x28]
    W32(c.esp + 0x20u, c.eax);  // 007626B1 mov [esp+0x20], eax
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);  // 007626B5 subss xmm0, [esp+0x20]
    Push(c, c.ecx);  // 007626BB push ecx
    c.edx = c.esp + 0x10u;  // 007626BC lea edx, [esp+0x10]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 007626C0 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 007626C6 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 007626CE push edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 007626CF movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 007626D5 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 007626DB movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922280u), 0x007626E7);  // 007626E1 call [0x00922280]
    c.eax = R32(c.esp + 0x14u);  // 007626E7 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x18u);  // 007626EB mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 007626EF mov edx, [esp+0x1C]
    W32(c.esp + 0x30u, c.eax);  // 007626F3 mov [esp+0x30], eax
    c.eax = R32(c.esp + 0xC0u);  // 007626F7 mov eax, [esp+0xC0]
    W32(c.esp + 0x2Cu, c.eax);  // 007626FE mov [esp+0x2C], eax
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00762702 movss xmm0, dword ptr [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 00762708 add esp, 0x10
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00762712 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x24u, c.ecx);  // 00762716 mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.edx);  // 0076271A mov [esp+0x28], edx
    if (!EvenParity(ua & ub)) {  // 0076271E jp 0x00762731
        LoadSS(c, 0, R32(0x83ED28u));  // 00762720 movss xmm0, dword ptr [0x0083ED28]
        W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 00762728 movss [esp+0xB0], xmm0
    }
    c.ecx = c.esp + 0x74u;  // 00762731 lea ecx, [esp+0x74]
    Push(c, c.esi);  // 00762735 push esi
    Push(c, c.ecx);  // 00762736 push ecx
    CallAt(c, R32(0x922BA0u), 0x0076273D);  // 00762737 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0076273D mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0076273F movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x70u, c.edx);  // 00762747 mov [esp+0x70], edx
    c.ecx = R32(c.eax + 0x4u);  // 0076274B mov ecx, [eax+0x04]
    W32(c.esp + 0x74u, c.ecx);  // 0076274E mov [esp+0x74], ecx
    c.edx = R32(c.eax + 0x8u);  // 00762752 mov edx, [eax+0x08]
    c.eax = c.esp + 0x70u;  // 00762755 lea eax, [esp+0x70]
    Push(c, c.eax);  // 00762759 push eax
    c.ecx = c.esp + 0x10u;  // 0076275A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0076275E push ecx
    W32(c.esp + 0x80u, c.edx);  // 0076275F mov [esp+0x80], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00762766 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0076276C movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00762772 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922290u), 0x0076277E);  // 00762778 call [0x00922290]
    c.edx = R32(c.esp + 0x14u);  // 0076277E mov edx, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 00762782 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00762786 mov ecx, [esp+0x1C]
    W32(c.esp + 0x54u, c.edx);  // 0076278A mov [esp+0x54], edx
    c.edx = c.esp + 0x90u;  // 0076278E lea edx, [esp+0x90]
    Push(c, c.esi);  // 00762795 push esi
    Push(c, c.edx);  // 00762796 push edx
    W32(c.esp + 0x60u, c.eax);  // 00762797 mov [esp+0x60], eax
    W32(c.esp + 0x64u, c.ecx);  // 0076279B mov [esp+0x64], ecx
    CallAt(c, R32(0x922BA0u), 0x007627A5);  // 0076279F call [0x00922BA0]
    c.ecx = R32(c.eax);  // 007627A5 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 007627A7 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x68u, c.ecx);  // 007627AF mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x4u);  // 007627B3 mov edx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.edx);  // 007627B6 mov [esp+0x6C], edx
    c.eax = R32(c.eax + 0x8u);  // 007627BA mov eax, [eax+0x08]
    c.ecx = c.esp + 0x68u;  // 007627BD lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 007627C1 push ecx
    c.edx = c.esp + 0x54u;  // 007627C2 lea edx, [esp+0x54]
    Push(c, c.edx);  // 007627C6 push edx
    W32(c.esp + 0x78u, c.eax);  // 007627C7 mov [esp+0x78], eax
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 007627CB movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 007627D1 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 007627D7 movss [esp+0x60], xmm0
    CallAt(c, R32(0x922290u), 0x007627E3);  // 007627DD call [0x00922290]
    c.eax = R32(c.esp + 0x58u);  // 007627E3 mov eax, [esp+0x58]
    c.ecx = R32(c.esp + 0x5Cu);  // 007627E7 mov ecx, [esp+0x5C]
    c.edx = R32(c.esp + 0x60u);  // 007627EB mov edx, [esp+0x60]
    W32(c.esp + 0x7Cu, c.eax);  // 007627EF mov [esp+0x7C], eax
    c.eax = c.esp + 0xACu;  // 007627F3 lea eax, [esp+0xAC]
    Push(c, c.esi);  // 007627FA push esi
    Push(c, c.eax);  // 007627FB push eax
    W32(c.esp + 0x88u, c.ecx);  // 007627FC mov [esp+0x88], ecx
    W32(c.esp + 0x8Cu, c.edx);  // 00762803 mov [esp+0x8C], edx
    CallAt(c, R32(0x922BA0u), 0x00762810);  // 0076280A call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00762810 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00762812 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x54u, c.ecx);  // 0076281A mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 0076281E mov edx, [eax+0x04]
    W32(c.esp + 0x58u, c.edx);  // 00762821 mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 00762825 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x54u;  // 00762828 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0076282C push ecx
    c.edx = c.esp + 0x3Cu;  // 0076282D lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00762831 push edx
    W32(c.esp + 0x64u, c.eax);  // 00762832 mov [esp+0x64], eax
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00762836 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0076283C movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00762842 movss [esp+0x48], xmm0
    CallAt(c, R32(0x922290u), 0x0076284E);  // 00762848 call [0x00922290]
    c.eax = R32(c.esp + 0x40u);  // 0076284E mov eax, [esp+0x40]
    c.edx = R32(c.esp + 0x48u);  // 00762852 mov edx, [esp+0x48]
    c.ecx = R32(c.esp + 0x44u);  // 00762856 mov ecx, [esp+0x44]
    LoadSS(c, 1, R32(c.esp + 0x90u));  // 0076285A movss xmm1, dword ptr [esp+0x90]
    W32(c.esp + 0x5Cu, c.eax);  // 00762863 mov [esp+0x5C], eax
    c.eax = R32(c.esp + 0xE0u);  // 00762867 mov eax, [esp+0xE0]
    W32(c.esp + 0x64u, c.edx);  // 0076286E mov [esp+0x64], edx
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 00762872 movss xmm0, dword ptr [esp+0x64]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x58u));  // 00762878 mulss xmm0, [esp+0x58]
    c.esp = c.esp + 0x30u;  // 0076287E add esp, 0x30
    W32(c.esp + 0x30u, c.ecx);  // 00762881 mov [esp+0x30], ecx
    W32(c.esp + 0x1Cu, c.eax);  // 00762885 mov [esp+0x1C], eax
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x24u));  // 00762889 mulss xmm1, [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0076288F addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 00762893 movss xmm1, dword ptr [esp+0x44]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x20u));  // 00762899 mulss xmm1, [esp+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0076289F addss xmm0, xmm1
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x1Cu);
    c.esi = Pop(c);  // 007628A8 pop esi
    if (fa > fb) {  // 007628A9 jbe 0x007628B2
        c.eax = 0x1u;  // 007628AB mov eax, 0x01
        goto loc_007628B4;  // 007628B0 jmp 0x007628B4
    }
    c.eax = 0u;  // 007628B2 xor eax, eax
loc_007628B4:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 007628B4 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 007628BF lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.eax = R32(c.esp + 0x98u);  // 007628C3 mov eax, [esp+0x98]
    if (EvenParity(ua & ub)) {  // 007628CA jnp 0x007628D7
        SetLow8(c.ecx, 0x1u);  // 007628CC mov cl, 0x01
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 007628CE mov byte ptr [eax], cl
        c.esp = c.esp + 0x94u;  // 007628D0 add esp, 0x94
        return Ret(c);  // 007628D6 ret
    }
    SetLow8(c.ecx, 0u);  // 007628D7 xor cl, cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 007628D9 mov byte ptr [eax], cl
    c.esp = c.esp + 0x94u;  // 007628DB add esp, 0x94
    return Ret(c);  // 007628E1 ret
}

// BroLvl_buchholz_DamageByHealth (007628F0): calls the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage
void BroLvl_buchholz_DamageByHealth(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 007628F0 sub esp, 0x10
    LoadSS(c, 0, R32(0x922EB8u));  // 007628F3 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(0x92208Cu);  // 007628FB mov eax, [0x0092208C]
    Push(c, c.eax);  // 00762900 push eax
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00762901 movss [esp+0x08], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00762907 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0076290D movss [esp+0x10], xmm0
    CallAt(c, R32(0x922B90u), 0x00762919);  // 00762913 call [0x00922B90]
    c.eax = c.eax << 1u;  // 00762919 shl eax, 0x01
    W32(c.esp + 0x4u, c.eax);  // 0076291B mov [esp+0x04], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0076291F fild [esp+0x04]
    c.eax = R32(0x92208Cu);  // 00762923 mov eax, [0x0092208C]
    c.ecx = c.esp + 0x8u;  // 00762928 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0076292C push ecx
    FstpF(c, c.esp + 0x8u);  // 0076292D fstp [esp+0x08]
    c.edx = R32(c.esp + 0x8u);  // 00762931 mov edx, [esp+0x08]
    Push(c, c.edx);  // 00762935 push edx
    Push(c, c.eax);  // 00762936 push eax
    CallAt(c, R32(0x922558u), 0x0076293D);  // 00762937 call [0x00922558]
    c.esp = c.esp + 0x20u;  // 0076293D add esp, 0x20
    return Ret(c);  // 00762940 ret
}

// BroLvl_buchholz_HudFadeAlpha (00762B10): calls the script interface's ScrHudElem_SetAlpha, the script interface's GScr_HudFadeOverTime, the script interface's ScrHudElem_SetAlpha, the script interface's GScr_HudDestroy
void BroLvl_buchholz_HudFadeAlpha(X86Context& c) {
    c.eax = R32(0x922078u);  // 00762B10 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x2E0u);  // 00762B15 mov ecx, [eax+0x2E0]
    Push(c, 0xFFu);  // 00762B1B push 0xFF
    Push(c, c.ecx);  // 00762B20 push ecx
    CallAt(c, R32(0x922A78u), 0x00762B27);  // 00762B21 call [0x00922A78]
    c.edx = R32(0x922078u);  // 00762B27 mov edx, [0x00922078]
    c.edx = c.edx + 0x2E0u;  // 00762B2D add edx, 0x2E0
    Push(c, 0x40200000u);  // 00762B33 push 0x40200000
    Push(c, c.edx);  // 00762B38 push edx
    CallAt(c, R32(0x92290Cu), 0x00762B3F);  // 00762B39 call [0x0092290C]
    c.eax = R32(0x922078u);  // 00762B3F mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x2E0u);  // 00762B44 mov ecx, [eax+0x2E0]
    Push(c, 0x0u);  // 00762B4A push 0x00
    Push(c, c.ecx);  // 00762B4C push ecx
    CallAt(c, R32(0x922A78u), 0x00762B53);  // 00762B4D call [0x00922A78]
    c.edx = R32(0x922078u);  // 00762B53 mov edx, [0x00922078]
    c.edx = c.edx + 0x2E0u;  // 00762B59 add edx, 0x2E0
    Push(c, c.edx);  // 00762B5F push edx
    CallAt(c, R32(0x92291Cu), 0x00762B66);  // 00762B60 call [0x0092291C]
    c.esp = c.esp + 0x1Cu;  // 00762B66 add esp, 0x1C
    return Ret(c);  // 00762B69 ret
}

// LevelScript_buchholz_AnimHandles_buchholz_building (00763240): no calls: works on its arguments and the words they point to
void LevelScript_buchholz_AnimHandles_buchholz_building(X86Context& c) {
    c.ecx = c.ecx + 0x703822C7u;  // 00763240 add ecx, 0x703822C7
    if (c.ecx > 0x3u) goto loc_007632BE;  // 00763249 jnbe 0x007632BE
    switch (R32(c.ecx * 4 + 0x7632C4u)) {  // 0076324B jmp [ecx*4+0x7632C4]
    case 0x763252u: goto loc_00763252;
    case 0x76326Du: goto loc_0076326D;
    case 0x763288u: goto loc_00763288;
    case 0x7632A3u: goto loc_007632A3;
    default: return Jump(c, R32(c.ecx * 4 + 0x7632C4u));
    }
loc_00763252:
    if (c.eax != 0) {  // 00763254 jz 0x00763264
        c.ecx = R32(0x8CC8A8u);  // 00763256 mov ecx, [0x008CC8A8]
        W32(c.eax, c.ecx);  // 0076325C mov [eax], ecx
        c.eax = R32(0x8CC8A8u);  // 0076325E mov eax, [0x008CC8A8]
        return Ret(c);  // 00763263 ret
    }
    W32(0x8CC8A8u, c.edx);  // 00763264 mov [0x008CC8A8], edx
    c.eax = c.edx;  // 0076326A mov eax, edx
    return Ret(c);  // 0076326C ret
loc_0076326D:
    if (c.eax != 0) {  // 0076326F jz 0x0076327F
        c.edx = R32(0x8CC8B4u);  // 00763271 mov edx, [0x008CC8B4]
        W32(c.eax, c.edx);  // 00763277 mov [eax], edx
        c.eax = R32(0x8CC8B4u);  // 00763279 mov eax, [0x008CC8B4]
        return Ret(c);  // 0076327E ret
    }
    W32(0x8CC8B4u, c.edx);  // 0076327F mov [0x008CC8B4], edx
    c.eax = c.edx;  // 00763285 mov eax, edx
    return Ret(c);  // 00763287 ret
loc_00763288:
    if (c.eax != 0) {  // 0076328A jz 0x0076329A
        c.ecx = R32(0x8CC8C0u);  // 0076328C mov ecx, [0x008CC8C0]
        W32(c.eax, c.ecx);  // 00763292 mov [eax], ecx
        c.eax = R32(0x8CC8C0u);  // 00763294 mov eax, [0x008CC8C0]
        return Ret(c);  // 00763299 ret
    }
    W32(0x8CC8C0u, c.edx);  // 0076329A mov [0x008CC8C0], edx
    c.eax = c.edx;  // 007632A0 mov eax, edx
    return Ret(c);  // 007632A2 ret
loc_007632A3:
    if (c.eax != 0) {  // 007632A5 jz 0x007632B5
        c.edx = R32(0x8CC8CCu);  // 007632A7 mov edx, [0x008CC8CC]
        W32(c.eax, c.edx);  // 007632AD mov [eax], edx
        c.eax = R32(0x8CC8CCu);  // 007632AF mov eax, [0x008CC8CC]
        return Ret(c);  // 007632B4 ret
    }
    W32(0x8CC8CCu, c.edx);  // 007632B5 mov [0x008CC8CC], edx
    c.eax = c.edx;  // 007632BB mov eax, edx
    return Ret(c);  // 007632BD ret
loc_007632BE:
    c.eax = 0u;  // 007632BE xor eax, eax
    return Ret(c);  // 007632C0 ret
}

// LevelScript_buchholz_AnimHandle_GetSet (00763310): calls BroScr_AnimHandle_GetSet, a tail jump to LevelScript_buchholz_AnimHandles_mons1_flak88, a tail jump to LevelScript_buchholz_AnimHandles_generic_human, a tail jump to LevelScript_buchholz_AnimHandles_buchholz_building
void LevelScript_buchholz_AnimHandle_GetSet(X86Context& c) {
    Push(c, c.ebx);  // 00763310 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00763311 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 00763315 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00763316 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 0076331A push esi
    c.esi = R32(c.esp + 0x1Cu);  // 0076331B mov esi, [esp+0x1C]
    Push(c, c.edi);  // 0076331F push edi
    c.edi = R32(c.esp + 0x1Cu);  // 00763320 mov edi, [esp+0x1C]
    Push(c, c.esi);  // 00763324 push esi
    Push(c, c.edi);  // 00763325 push edi
    Push(c, c.ebx);  // 00763326 push ebx
    Push(c, c.ebp);  // 00763327 push ebp
    CallAt(c, 0x00124AB0, 0x0076332D);  // 00763328 call 0x00124AB0
    c.esp = c.esp + 0x10u;  // 0076332D add esp, 0x10
    if (c.eax != 0) {  // 00763332 jz 0x0076333E
        c.edi = Pop(c);  // 00763334 pop edi
        c.esi = Pop(c);  // 00763335 pop esi
        c.ebp = Pop(c);  // 00763336 pop ebp
        c.eax = 0x1u;  // 00763337 mov eax, 0x01
        c.ebx = Pop(c);  // 0076333C pop ebx
        return Ret(c);  // 0076333D ret
    }
    if (c.ebp != 0x22AD05BCu) {  // 00763344 jz 0x0076337B
        if (c.ebp != 0x3B8FE918u) {  // 0076334C jz 0x0076336C
            if (c.ebp != 0x3DC099A7u) {  // 00763354 jz 0x0076335D
                c.edi = Pop(c);  // 00763356 pop edi
                c.esi = Pop(c);  // 00763357 pop esi
                c.ebp = Pop(c);  // 00763358 pop ebp
                c.eax = 0u;  // 00763359 xor eax, eax
                c.ebx = Pop(c);  // 0076335B pop ebx
                return Ret(c);  // 0076335C ret
            }
            c.eax = c.edi;  // 0076335D mov eax, edi
            c.edi = Pop(c);  // 0076335F pop edi
            c.edx = c.esi;  // 00763360 mov edx, esi
            c.esi = Pop(c);  // 00763362 pop esi
            c.ebp = Pop(c);  // 00763363 pop ebp
            c.ecx = c.ebx;  // 00763364 mov ecx, ebx
            c.ebx = Pop(c);  // 00763366 pop ebx
            return Jump(c, 0x007632E0);  // 00763367 jmp 0x007632E0
        }
        c.eax = c.edi;  // 0076336C mov eax, edi
        c.edi = Pop(c);  // 0076336E pop edi
        c.edx = c.esi;  // 0076336F mov edx, esi
        c.esi = Pop(c);  // 00763371 pop esi
        c.ebp = Pop(c);  // 00763372 pop ebp
        c.ecx = c.ebx;  // 00763373 mov ecx, ebx
        c.ebx = Pop(c);  // 00763375 pop ebx
        return Jump(c, 0x007630C0);  // 00763376 jmp 0x007630C0
    }
    c.eax = c.edi;  // 0076337B mov eax, edi
    c.edi = Pop(c);  // 0076337D pop edi
    c.edx = c.esi;  // 0076337E mov edx, esi
    c.esi = Pop(c);  // 00763380 pop esi
    c.ebp = Pop(c);  // 00763381 pop ebp
    c.ecx = c.ebx;  // 00763382 mov ecx, ebx
    c.ebx = Pop(c);  // 00763384 pop ebx
    return Jump(c, 0x00763240);  // 00763385 jmp 0x00763240
}

// LevelScript_buchholz_AnimHandle_Lookup (00763390): calls BroScr_AnimHandle_Lookup, LevelScript_buchholz_AnimHandles_mons1_flak88, LevelScript_buchholz_AnimHandles_generic_human, LevelScript_buchholz_AnimHandles_buchholz_building
void LevelScript_buchholz_AnimHandle_Lookup(X86Context& c) {
    Push(c, c.ecx);  // 00763390 push ecx
    Push(c, c.esi);  // 00763391 push esi
    c.esi = R32(c.esp + 0xCu);  // 00763392 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 00763396 push edi
    c.edi = R32(c.esp + 0x14u);  // 00763397 mov edi, [esp+0x14]
    Push(c, c.edi);  // 0076339B push edi
    Push(c, c.esi);  // 0076339C push esi
    CallAt(c, 0x00124BE0, 0x007633A2);  // 0076339D call 0x00124BE0
    c.esp = c.esp + 0x8u;  // 007633A2 add esp, 0x08
    if (c.eax == 0) {  // 007633A7 jnz 0x007633F4
        if (c.esi != 0x22AD05BCu) {  // 007633AF jz 0x007633E7
            if (c.esi != 0x3B8FE918u) {  // 007633B7 jz 0x007633D6
                if (c.esi != 0x3DC099A7u) {  // 007633BF jz 0x007633C5
                    c.edi = Pop(c);  // 007633C1 pop edi
                    c.esi = Pop(c);  // 007633C2 pop esi
                    c.ecx = Pop(c);  // 007633C3 pop ecx
                    return Ret(c);  // 007633C4 ret
                }
                c.edx = 0u;  // 007633C5 xor edx, edx
                c.eax = c.esp + 0x8u;  // 007633C7 lea eax, [esp+0x08]
                c.ecx = c.edi;  // 007633CB mov ecx, edi
                CallAt(c, 0x007632E0, 0x007633D2);  // 007633CD call 0x007632E0
                c.edi = Pop(c);  // 007633D2 pop edi
                c.esi = Pop(c);  // 007633D3 pop esi
                c.ecx = Pop(c);  // 007633D4 pop ecx
                return Ret(c);  // 007633D5 ret
            }
            c.edx = 0u;  // 007633D6 xor edx, edx
            c.eax = c.esp + 0x8u;  // 007633D8 lea eax, [esp+0x08]
            c.ecx = c.edi;  // 007633DC mov ecx, edi
            CallAt(c, 0x007630C0, 0x007633E3);  // 007633DE call 0x007630C0
            c.edi = Pop(c);  // 007633E3 pop edi
            c.esi = Pop(c);  // 007633E4 pop esi
            c.ecx = Pop(c);  // 007633E5 pop ecx
            return Ret(c);  // 007633E6 ret
        }
        c.edx = 0u;  // 007633E7 xor edx, edx
        c.eax = c.esp + 0x8u;  // 007633E9 lea eax, [esp+0x08]
        c.ecx = c.edi;  // 007633ED mov ecx, edi
        CallAt(c, 0x00763240, 0x007633F4);  // 007633EF call 0x00763240
    }
    c.edi = Pop(c);  // 007633F4 pop edi
    c.esi = Pop(c);  // 007633F5 pop esi
    c.ecx = Pop(c);  // 007633F6 pop ecx
    return Ret(c);  // 007633F7 ret
}

// BroLvl_buchholz_DeathDialogCheck (007640B0): calls ScrField_death_dialog_IsDefined_BUCHHOLZ, ScrIface_Jump9E8, ScriptKeyTable_GetString, the script interface's GScr_PlaySoundWithNotify
void BroLvl_buchholz_DeathDialogCheck(X86Context& c) {
    Push(c, c.esi);  // 007640B0 push esi
    Push(c, c.edi);  // 007640B1 push edi
    c.edi = R32(c.esp + 0xCu);  // 007640B2 mov edi, [esp+0x0C]
    Push(c, c.ecx);  // 007640B6 push ecx
    c.eax = c.esp;  // 007640B7 mov eax, esp
    c.esi = c.esp + 0x10u;  // 007640B9 lea esi, [esp+0x10]
    W32(c.eax, c.edi);  // 007640BD mov [eax], edi
    CallAt(c, 0x00763CB0, 0x007640C4);  // 007640BF call 0x00763CB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007640C4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 007640C6 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 007640CB jz 0x00764102
        Push(c, c.edi);  // 007640CD push edi
        CallAt(c, 0x0011DB20, 0x007640D3);  // 007640CE call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 007640D3 add esp, 0x04
        if (c.eax == 0) {  // 007640D8 jnz 0x007640DF
            c.eax = 0x922E94u;  // 007640DA mov eax, 0x922E94
        }
        Push(c, 0x3D396AD0u);  // 007640DF push 0x3D396AD0
        c.ecx = c.eax;  // 007640E4 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x007640EB);  // 007640E6 call 0x00458DA0
        Push(c, 0x0u);  // 007640EB push 0x00
        Push(c, 0xF7458E42u);  // 007640ED push 0xF7458E42
        Push(c, c.eax);  // 007640F2 push eax
        c.eax = R32(0x92208Cu);  // 007640F3 mov eax, [0x0092208C]
        Push(c, c.eax);  // 007640F8 push eax
        CallAt(c, R32(0x92220Cu), 0x007640FF);  // 007640F9 call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 007640FF add esp, 0x10
    }
    c.edi = Pop(c);  // 00764102 pop edi
    c.esi = Pop(c);  // 00764103 pop esi
    return Ret(c);  // 00764104 ret
}

// BroLvl_buchholz_KickDoor (007644C0): calls the script interface's Scr_EndOn, ScrCall_ScrPathNode_GetTarget, ScrCall_ScrPathNode_GetTarget ("targetname"), the script interface's GScr_GetNode, ScrObj_GetString_AB0 (2 times), ScrField_4C202FDE_BUCHHOLZ ("kick_door"); sets to 1 the byte +0x2C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_KickDoor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 007644C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 007644C6 push 0xFFFFFFFF
    Push(c, 0x367C74u);  // 007644C8 push 0x367C74
    Push(c, c.eax);  // 007644CD push eax
    W32(c.fs_base, c.esp);  // 007644CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 007644D5 sub esp, 0x0C
    Push(c, c.ebx);  // 007644D8 push ebx
    Push(c, c.ebp);  // 007644D9 push ebp
    c.ebp = R32(c.esp + 0x28u);  // 007644DA mov ebp, [esp+0x28]
    Push(c, 0x6730AE8u);  // 007644DE push 0x6730AE8
    Push(c, c.ebp);  // 007644E3 push ebp
    CallAt(c, R32(0x922188u), 0x007644EA);  // 007644E4 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 007644EA add esp, 0x08
    c.eax = c.esp + 0x28u;  // 007644ED lea eax, [esp+0x28]
    Push(c, c.eax);  // 007644F1 push eax
    c.ecx = c.esp + 0x30u;  // 007644F2 lea ecx, [esp+0x30]
    CallAt(c, 0x00119A80, 0x007644FB);  // 007644F6 call 0x00119A80
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x28u;  // 007644FE lea ecx, [esp+0x28]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00764502 setnz bl
    CallAt(c, 0x0011D640, 0x0076450A);  // 00764505 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_007645EE;  // 0076450C jz 0x007645EE
    Push(c, 0x82DDA8u);  // 00764512 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 00764517 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00764520);  // 0076451B call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 00764520 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00764524 push ecx
    c.ecx = c.esp + 0x30u;  // 00764525 lea ecx, [esp+0x30]
    W32(c.esp + 0x20u, 0x0u);  // 00764529 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x00119A80, 0x00764536);  // 00764531 call 0x00119A80
    Push(c, 0x0u);  // 00764536 push 0x00
    Push(c, 0x0u);  // 00764538 push 0x00
    c.edx = c.esp + 0x10u;  // 0076453A lea edx, [esp+0x10]
    Push(c, c.edx);  // 0076453E push edx
    Push(c, c.eax);  // 0076453F push eax
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 00764540 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221CCu), 0x0076454B);  // 00764545 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0076454B add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x28u, c.eax);  // 00764551 mov [esp+0x28], eax
    if (ua == ub) {  // 00764555 jnz 0x0076455F
        W32(c.esp + 0x28u, 0x0u);  // 00764557 mov dword ptr [esp+0x28], 0x00
    }
    c.ecx = c.esp + 0xCu;  // 0076455F lea ecx, [esp+0x0C]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 00764563 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x0076456D);  // 00764568 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0076456D lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00764571 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076457E);  // 00764579 call 0x0011D640
    c.eax = c.esp + 0xCu;  // 0076457E lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00764582 push eax
    c.ecx = c.esp + 0x2Cu;  // 00764583 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011B9A0, 0x0076458C);  // 00764587 call 0x0011B9A0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0xCu;  // 0076458F lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00764593 setnz bl
    CallAt(c, 0x0011D640, 0x0076459B);  // 00764596 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_007645EE;  // 0076459D jz 0x007645EE
    c.ecx = c.esp + 0x10u;  // 0076459F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007645A3 push ecx
    c.ecx = c.esp + 0x2Cu;  // 007645A4 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011B9A0, 0x007645AD);  // 007645A8 call 0x0011B9A0
    Push(c, 0x81BE24u);  // 007645AD push 0x81BE24
    Push(c, c.eax);  // 007645B2 push eax
    W32(c.esp + 0x24u, 0x2u);  // 007645B3 mov dword ptr [esp+0x24], 0x02
    CallAt(c, 0x0011D7C0, 0x007645C0);  // 007645BB call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 007645C0 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 007645C3 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 007645C7 mov bl, al
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 007645C9 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007645D6);  // 007645D1 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_007645EE;  // 007645D8 jz 0x007645EE
    Push(c, c.ecx);  // 007645DA push ecx
    c.eax = c.esp;  // 007645DB mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 007645DD mov [esp+0x2C], esp
    W32(c.eax, c.ebp);  // 007645E1 mov [eax], ebp
    CallAt(c, 0x007635E0, 0x007645E8);  // 007645E3 call 0x007635E0
    c.esp = c.esp + 0x4u;  // 007645E8 add esp, 0x04
    W8(c.eax, uint8_t(0x1u));  // 007645EB mov byte ptr [eax], 0x01
loc_007645EE:
    c.ecx = R32(c.esp + 0x14u);  // 007645EE mov ecx, [esp+0x14]
    c.ebp = Pop(c);  // 007645F2 pop ebp
    W32(c.fs_base, c.ecx);  // 007645F3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007645FA pop ebx
    c.esp = c.esp + 0x18u;  // 007645FB add esp, 0x18
    return Ret(c);  // 007645FE ret
}

// BroLvl_buchholz_SetSpeedAndThreadEntEnt (00764770): calls the script interface's GScr_Vehicle_SetSpeed, Scr_BeginThread_ent_ent_b_BUCHHOLZ; sets to 1 the byte +0x30 of an object it holds (the level object for a notify)
void BroLvl_buchholz_SetSpeedAndThreadEntEnt(X86Context& c) {
    Push(c, c.ecx);  // 00764770 push ecx
    { uint32_t ea = (uint32_t)(0x8CC80Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00764771 fild [0x008CC80C]
    Push(c, c.esi);  // 00764777 push esi
    c.esi = R32(c.esp + 0xCu);  // 00764778 mov esi, [esp+0x0C]
    FstpF(c, c.esp + 0x4u);  // 0076477C fstp [esp+0x04]
    c.eax = R32(c.esp + 0x4u);  // 00764780 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00764784 push eax
    Push(c, 0x0u);  // 00764785 push 0x00
    Push(c, c.esi);  // 00764787 push esi
    CallAt(c, R32(0x922890u), 0x0076478E);  // 00764788 call [0x00922890]
    c.esp = c.esp + 0xCu;  // 0076478E add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00764791 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00764795 push ecx
    c.edx = c.esp + 0x14u;  // 00764796 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0076479A push edx
    Push(c, c.ecx);  // 0076479B push ecx
    c.eax = c.esp;  // 0076479C mov eax, esp
    W32(c.eax, c.esi);  // 0076479E mov [eax], esi
    Push(c, 0x7683E0u);  // 007647A0 push 0x7683E0
    c.eax = 0x9B315A18u;  // 007647A5 mov eax, 0x9B315A18
    Push(c, c.eax);  // 007647AA push eax
    Push(c, c.ecx);  // 007647AB push ecx
    c.eax = c.esp;  // 007647AC mov eax, esp
    Push(c, 0x0u);  // 007647AE push 0x00
    Push(c, 0x0u);  // 007647B0 push 0x00
    Push(c, 0x0u);  // 007647B2 push 0x00
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 007647B4 mov byte ptr [esp+0x30], 0x01
    W32(c.eax, c.esi);  // 007647B9 mov [eax], esi
    CallAt(c, 0x0078A9E0, 0x007647C0);  // 007647BB call 0x0078A9E0
    c.esp = c.esp + 0x24u;  // 007647C0 add esp, 0x24
    c.esi = Pop(c);  // 007647C3 pop esi
    c.ecx = Pop(c);  // 007647C4 pop ecx
    return Ret(c);  // 007647C5 ret
}

// BroLvl_buchholz_SetSpeedAndThreadEnt (007647D0): calls the script interface's GScr_Vehicle_SetSpeed, Scr_BeginThread_ent_b_PROLOGUE; sets to 1 the byte +0x2C of an object it holds (the level object for a notify)
void BroLvl_buchholz_SetSpeedAndThreadEnt(X86Context& c) {
    Push(c, c.ecx);  // 007647D0 push ecx
    { uint32_t ea = (uint32_t)(0x8CC80Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 007647D1 fild [0x008CC80C]
    Push(c, c.esi);  // 007647D7 push esi
    c.esi = R32(c.esp + 0xCu);  // 007647D8 mov esi, [esp+0x0C]
    FstpF(c, c.esp + 0x4u);  // 007647DC fstp [esp+0x04]
    c.eax = R32(c.esp + 0x4u);  // 007647E0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 007647E4 push eax
    Push(c, 0x0u);  // 007647E5 push 0x00
    Push(c, c.esi);  // 007647E7 push esi
    CallAt(c, R32(0x922890u), 0x007647EE);  // 007647E8 call [0x00922890]
    c.esp = c.esp + 0xCu;  // 007647EE add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 007647F1 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 007647F5 push ecx
    Push(c, c.ecx);  // 007647F6 push ecx
    c.eax = c.esp;  // 007647F7 mov eax, esp
    W32(c.eax, c.esi);  // 007647F9 mov [eax], esi
    Push(c, 0x7685C0u);  // 007647FB push 0x7685C0
    c.eax = 0x9B315A18u;  // 00764800 mov eax, 0x9B315A18
    Push(c, c.eax);  // 00764805 push eax
    Push(c, c.ecx);  // 00764806 push ecx
    c.eax = c.esp;  // 00764807 mov eax, esp
    Push(c, 0x0u);  // 00764809 push 0x00
    Push(c, 0x0u);  // 0076480B push 0x00
    Push(c, 0x0u);  // 0076480D push 0x00
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0076480F mov byte ptr [esp+0x2C], 0x01
    W32(c.eax, c.esi);  // 00764814 mov [eax], esi
    CallAt(c, 0x0045ACB0, 0x0076481B);  // 00764816 call 0x0045ACB0
    c.esp = c.esp + 0x20u;  // 0076481B add esp, 0x20
    c.esi = Pop(c);  // 0076481E pop esi
    c.ecx = Pop(c);  // 0076481F pop ecx
    return Ret(c);  // 00764820 ret
}

// BroLvl_buchholz_StartEntFloatThread (00764830): calls Scr_StartThread_ent_f_f_PROLOGUE; threads of BroScr_TurretStutterCall
void BroLvl_buchholz_StartEntFloatThread(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00764830 sub esp, 0x08
    c.edx = R32(0x922078u);  // 00764833 mov edx, [0x00922078]
    LoadSS(c, 0, R32(0x83EAF4u));  // 00764839 movss xmm0, dword ptr [0x0083EAF4]
    c.eax = c.esp;  // 00764841 lea eax, [esp]
    Push(c, c.eax);  // 00764844 push eax
    c.ecx = c.esp + 0x8u;  // 00764845 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00764849 push ecx
    Push(c, c.ecx);  // 0076484A push ecx
    c.ecx = R32(c.edx + 0x878u);  // 0076484B mov ecx, [edx+0x878]
    c.eax = c.esp;  // 00764851 mov eax, esp
    Push(c, 0x13F550u);  // 00764853 push 0x13F550
    Push(c, 0x0u);  // 00764858 push 0x00
    Push(c, 0x0u);  // 0076485A push 0x00
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0076485C movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 00764862 movss xmm0, dword ptr [0x0083EB24]
    Push(c, 0x0u);  // 0076486A push 0x00
    Push(c, 0x0u);  // 0076486C push 0x00
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0076486E movss [esp+0x24], xmm0
    W32(c.eax, c.ecx);  // 00764874 mov [eax], ecx
    CallAt(c, 0x0045A8C0, 0x0076487B);  // 00764876 call 0x0045A8C0
    c.esp = c.esp + 0x28u;  // 0076487B add esp, 0x28
    return Ret(c);  // 0076487E ret
}

// BroLvl_buchholz_EndOnSetSpeed (007649F0): calls the script interface's Scr_EndOn, the script interface's GScr_Vehicle_SetSpeed, Scr_BeginThread_ent_ent_b_BUCHHOLZ; sets to 1 the byte +0x2C of an object it holds (the level object for a notify)
void BroLvl_buchholz_EndOnSetSpeed(X86Context& c) {
    Push(c, c.esi);  // 007649F0 push esi
    c.esi = R32(c.esp + 0x8u);  // 007649F1 mov esi, [esp+0x08]
    Push(c, 0xB1280D1Fu);  // 007649F5 push 0xB1280D1F
    Push(c, c.esi);  // 007649FA push esi
    CallAt(c, R32(0x922188u), 0x00764A01);  // 007649FB call [0x00922188]
    { uint32_t ea = (uint32_t)(0x8CC824u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00764A01 fild [0x008CC824]
    FstpF(c, c.esp + 0x10u);  // 00764A07 fstp [esp+0x10]
    c.eax = R32(c.esp + 0x10u);  // 00764A0B mov eax, [esp+0x10]
    Push(c, c.eax);  // 00764A0F push eax
    Push(c, 0x0u);  // 00764A10 push 0x00
    Push(c, c.esi);  // 00764A12 push esi
    CallAt(c, R32(0x922890u), 0x00764A19);  // 00764A13 call [0x00922890]
    c.esp = c.esp + 0x14u;  // 00764A19 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00764A1C lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00764A20 push ecx
    c.edx = c.esp + 0x10u;  // 00764A21 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00764A25 push edx
    Push(c, c.ecx);  // 00764A26 push ecx
    c.eax = c.esp;  // 00764A27 mov eax, esp
    W32(c.eax, c.esi);  // 00764A29 mov [eax], esi
    Push(c, 0x769810u);  // 00764A2B push 0x769810
    c.eax = 0x9B315A18u;  // 00764A30 mov eax, 0x9B315A18
    Push(c, c.eax);  // 00764A35 push eax
    Push(c, c.ecx);  // 00764A36 push ecx
    c.eax = c.esp;  // 00764A37 mov eax, esp
    Push(c, 0x0u);  // 00764A39 push 0x00
    Push(c, 0x0u);  // 00764A3B push 0x00
    Push(c, 0x0u);  // 00764A3D push 0x00
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 00764A3F mov byte ptr [esp+0x2C], 0x01
    W32(c.eax, c.esi);  // 00764A44 mov [eax], esi
    CallAt(c, 0x0078A9E0, 0x00764A4B);  // 00764A46 call 0x0078A9E0
    c.esp = c.esp + 0x24u;  // 00764A4B add esp, 0x24
    c.esi = Pop(c);  // 00764A4E pop esi
    return Ret(c);  // 00764A4F ret
}

// BroLvl_buchholz_NotifyA79D83C5 (00764A50): calls the script interface's Scr_QueueNotify, the script interface's GScr_Vehicle_ClearTurretTarget, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set (notify hashes 0xA79D83C5, 0xD4D42A1D)
void BroLvl_buchholz_NotifyA79D83C5(X86Context& c) {
    Push(c, c.esi);  // 00764A50 push esi
    c.esi = R32(c.esp + 0x8u);  // 00764A51 mov esi, [esp+0x08]
    Push(c, 0xA79D83C5u);  // 00764A55 push 0xA79D83C5
    Push(c, c.esi);  // 00764A5A push esi
    CallAt(c, R32(0x9221A4u), 0x00764A61);  // 00764A5B call [0x009221A4]
    Push(c, c.esi);  // 00764A61 push esi
    CallAt(c, R32(0x9228D0u), 0x00764A68);  // 00764A62 call [0x009228D0]
    Push(c, c.esi);  // 00764A68 push esi
    CallAt(c, 0x0011DB20, 0x00764A6E);  // 00764A69 call 0x0011DB20
    c.esi = c.eax;  // 00764A6E mov esi, eax
    c.esp = c.esp + 0x10u;  // 00764A70 add esp, 0x10
    if (c.esi == 0) {  // 00764A75 jnz 0x00764A7C
        c.esi = 0x922E94u;  // 00764A77 mov esi, 0x922E94
    }
    Push(c, 0xD4D42A1Du);  // 00764A7C push 0xD4D42A1D
    c.ecx = c.esi;  // 00764A81 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00764A88);  // 00764A83 call 0x0011DB70
    if (c.eax == 0) {  // 00764A8A jnz 0x00764AA6
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00764A8C mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x8u, uint8_t((c.eax & 0xFF)));  // 00764A91 mov byte ptr [esp+0x08], al
        c.ecx = R32(c.esp + 0x8u);  // 00764A95 mov ecx, [esp+0x08]
        Push(c, c.ecx);  // 00764A99 push ecx
        Push(c, 0xD4D42A1Du);  // 00764A9A push 0xD4D42A1D
        c.ecx = c.esi;  // 00764A9F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00764AA6);  // 00764AA1 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 00764AA6 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00764AA9 pop esi
    return Ret(c);  // 00764AAA ret
}

// BroLvl_buchholz_GetEntArrayFirst (00764E40): calls BroLvl_buchholz_GetEntArray; in an SEH frame, its script strings released
void BroLvl_buchholz_GetEntArrayFirst(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00764E40 push 0xFFFFFFFF
    Push(c, 0x367CD4u);  // 00764E42 push 0x367CD4
    c.eax = R32(c.fs_base);  // 00764E47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00764E4D push eax
    W32(c.fs_base, c.esp);  // 00764E4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00764E55 push ecx
    Push(c, c.esi);  // 00764E56 push esi
    c.eax = 0xD786B4Cu;  // 00764E57 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00764E5C push eax
    Push(c, c.ecx);  // 00764E5D push ecx
    c.eax = c.esp + 0x24u;  // 00764E5E lea eax, [esp+0x24]
    c.ecx = c.esp;  // 00764E62 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00764E64 mov [esp+0x0C], esp
    Push(c, c.eax);  // 00764E68 push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 00764E69 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D5E0, 0x00764E76);  // 00764E71 call 0x0011D5E0
    c.esi = R32(c.esp + 0x20u);  // 00764E76 mov esi, [esp+0x20]
    Push(c, c.esi);  // 00764E7A push esi
    CallAt(c, 0x00761B90, 0x00764E80);  // 00764E7B call 0x00761B90
    c.esp = c.esp + 0xCu;  // 00764E80 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 00764E83 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00764E87 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00764E94);  // 00764E8F call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00764E94 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00764E98 mov eax, esi
    W32(c.fs_base, c.ecx);  // 00764E9A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00764EA1 pop esi
    c.esp = c.esp + 0x10u;  // 00764EA2 add esp, 0x10
    return Ret(c);  // 00764EA5 ret
}

// BroLvl_buchholz_GetNodeByTargetname (00764EB0): calls 0x761BF0 ("targetname"); sets to 1 the byte +0x20 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_GetNodeByTargetname(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00764EB0 push 0xFFFFFFFF
    Push(c, 0x367CEEu);  // 00764EB2 push 0x367CEE
    c.eax = R32(c.fs_base);  // 00764EB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00764EBD push eax
    W32(c.fs_base, c.esp);  // 00764EBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00764EC5 sub esp, 0x08
    Push(c, c.esi);  // 00764EC8 push esi
    Push(c, c.ecx);  // 00764EC9 push ecx
    c.ecx = c.esp;  // 00764ECA mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00764ECC mov [esp+0x08], esp
    Push(c, 0x82DDA8u);  // 00764ED0 push 0x82DDA8
    W32(c.esp + 0x1Cu, 0x0u);  // 00764ED5 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x00764EE2);  // 00764EDD call 0x0011EB50
    Push(c, c.ecx);  // 00764EE2 push ecx
    c.eax = c.esp + 0x28u;  // 00764EE3 lea eax, [esp+0x28]
    c.ecx = c.esp;  // 00764EE7 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00764EE9 mov [esp+0x10], esp
    Push(c, c.eax);  // 00764EED push eax
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00764EEE mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D5E0, 0x00764EF8);  // 00764EF3 call 0x0011D5E0
    c.esi = R32(c.esp + 0x24u);  // 00764EF8 mov esi, [esp+0x24]
    Push(c, c.esi);  // 00764EFC push esi
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 00764EFD mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x00761BF0, 0x00764F07);  // 00764F02 call 0x00761BF0
    c.esp = c.esp + 0xCu;  // 00764F07 add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 00764F0A lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00764F0E mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00764F1B);  // 00764F16 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00764F1B mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 00764F1F mov eax, esi
    W32(c.fs_base, c.ecx);  // 00764F21 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00764F28 pop esi
    c.esp = c.esp + 0x14u;  // 00764F29 add esp, 0x14
    return Ret(c);  // 00764F2C ret
}

// BroLvl_buchholz_EndOnGetOrigin (00764F30): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetOrigin, 0x761E70, the script interface's ScrEnt_SetOrigin
void BroLvl_buchholz_EndOnGetOrigin(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 00764F30 sub esp, 0x18
    Push(c, c.esi);  // 00764F33 push esi
    c.esi = R32(c.esp + 0x20u);  // 00764F34 mov esi, [esp+0x20]
    Push(c, 0x6730AE8u);  // 00764F38 push 0x6730AE8
    Push(c, c.esi);  // 00764F3D push esi
    CallAt(c, R32(0x922188u), 0x00764F44);  // 00764F3E call [0x00922188]
    c.eax = c.esp + 0x18u;  // 00764F44 lea eax, [esp+0x18]
    Push(c, c.esi);  // 00764F48 push esi
    Push(c, c.eax);  // 00764F49 push eax
    CallAt(c, R32(0x922B20u), 0x00764F50);  // 00764F4A call [0x00922B20]
    c.edx = R32(c.eax);  // 00764F50 mov edx, [eax]
    c.esp = c.esp + 0x4u;  // 00764F52 add esp, 0x04
    c.ecx = c.esp;  // 00764F55 mov ecx, esp
    W32(c.ecx, c.edx);  // 00764F57 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00764F59 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00764F5C mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00764F5F mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 00764F62 mov [ecx+0x08], eax
    c.ecx = c.esp + 0x10u;  // 00764F65 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00764F69 push ecx
    CallAt(c, 0x00761E70, 0x00764F6F);  // 00764F6A call 0x00761E70
    c.eax = R32(c.esp + 0x14u);  // 00764F6F mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x18u);  // 00764F73 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 00764F77 add esp, 0x04
    c.edx = c.esp;  // 00764F7A mov edx, esp
    W32(c.edx, c.eax);  // 00764F7C mov [edx], eax
    c.eax = R32(c.esp + 0x18u);  // 00764F7E mov eax, [esp+0x18]
    W32(c.edx + 0x4u, c.ecx);  // 00764F82 mov [edx+0x04], ecx
    Push(c, c.esi);  // 00764F85 push esi
    W32(c.edx + 0x8u, c.eax);  // 00764F86 mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x00764F8F);  // 00764F89 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 00764F8F add esp, 0x10
    c.esi = Pop(c);  // 00764F92 pop esi
    c.esp = c.esp + 0x18u;  // 00764F93 add esp, 0x18
    return Ret(c);  // 00764F96 ret
}

// BroLvl_buchholz_StartEntFloatBoolThreadA (007650D0): calls Scr_StartThread_ent_f_b_KASSRINE (2 times); sets to 1 the bytes +0x23, +0x28 of an object it holds (the level object for a notify)
void BroLvl_buchholz_StartEntFloatBoolThreadA(X86Context& c) {
    Push(c, c.ecx);  // 007650D0 push ecx
    c.edx = R32(c.esp + 0x8u);  // 007650D1 mov edx, [esp+0x08]
    c.eax = c.esp + 0x3u;  // 007650D5 lea eax, [esp+0x03]
    Push(c, c.eax);  // 007650D9 push eax
    c.ecx = c.esp + 0x14u;  // 007650DA lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 007650DE push ecx
    Push(c, c.ecx);  // 007650DF push ecx
    c.eax = c.esp;  // 007650E0 mov eax, esp
    Push(c, 0x762050u);  // 007650E2 push 0x762050
    Push(c, 0x0u);  // 007650E7 push 0x00
    Push(c, 0x0u);  // 007650E9 push 0x00
    Push(c, 0x0u);  // 007650EB push 0x00
    Push(c, 0x0u);  // 007650ED push 0x00
    W8(c.esp + 0x23u, uint8_t(0x1u));  // 007650EF mov byte ptr [esp+0x23], 0x01
    W32(c.eax, c.edx);  // 007650F4 mov [eax], edx
    CallAt(c, 0x00565340, 0x007650FB);  // 007650F6 call 0x00565340
    c.edx = R32(c.esp + 0x2Cu);  // 007650FB mov edx, [esp+0x2C]
    c.esp = c.esp + 0x20u;  // 007650FF add esp, 0x20
    c.eax = c.esp + 0x8u;  // 00765102 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00765106 push eax
    c.ecx = c.esp + 0x18u;  // 00765107 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0076510B push ecx
    Push(c, c.ecx);  // 0076510C push ecx
    c.eax = c.esp;  // 0076510D mov eax, esp
    Push(c, 0x762140u);  // 0076510F push 0x762140
    Push(c, 0x0u);  // 00765114 push 0x00
    Push(c, 0x0u);  // 00765116 push 0x00
    Push(c, 0x0u);  // 00765118 push 0x00
    Push(c, 0x0u);  // 0076511A push 0x00
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0076511C mov byte ptr [esp+0x28], 0x01
    W32(c.eax, c.edx);  // 00765121 mov [eax], edx
    CallAt(c, 0x00565340, 0x00765128);  // 00765123 call 0x00565340
    c.esp = c.esp + 0x24u;  // 00765128 add esp, 0x24
    return Ret(c);  // 0076512B ret
}

// BroLvl_buchholz_StartEntFloatBoolThreadB (00765130): calls Scr_StartThread_ent_f_b_KASSRINE (2 times)
void BroLvl_buchholz_StartEntFloatBoolThreadB(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 00765130 mov edx, [esp+0x04]
    c.eax = c.esp + 0x14u;  // 00765134 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00765138 push eax
    c.ecx = c.esp + 0x10u;  // 00765139 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0076513D push ecx
    Push(c, c.ecx);  // 0076513E push ecx
    c.eax = c.esp;  // 0076513F mov eax, esp
    Push(c, 0x762050u);  // 00765141 push 0x762050
    Push(c, 0x0u);  // 00765146 push 0x00
    Push(c, 0x0u);  // 00765148 push 0x00
    Push(c, 0x0u);  // 0076514A push 0x00
    Push(c, 0x0u);  // 0076514C push 0x00
    W32(c.eax, c.edx);  // 0076514E mov [eax], edx
    CallAt(c, 0x00565340, 0x00765155);  // 00765150 call 0x00565340
    c.edx = R32(c.esp + 0x28u);  // 00765155 mov edx, [esp+0x28]
    c.esp = c.esp + 0x20u;  // 00765159 add esp, 0x20
    c.eax = c.esp + 0x14u;  // 0076515C lea eax, [esp+0x14]
    Push(c, c.eax);  // 00765160 push eax
    c.ecx = c.esp + 0x14u;  // 00765161 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00765165 push ecx
    Push(c, c.ecx);  // 00765166 push ecx
    c.eax = c.esp;  // 00765167 mov eax, esp
    Push(c, 0x762140u);  // 00765169 push 0x762140
    Push(c, 0x0u);  // 0076516E push 0x00
    Push(c, 0x0u);  // 00765170 push 0x00
    Push(c, 0x0u);  // 00765172 push 0x00
    Push(c, 0x0u);  // 00765174 push 0x00
    W32(c.eax, c.edx);  // 00765176 mov [eax], edx
    CallAt(c, 0x00565340, 0x0076517D);  // 00765178 call 0x00565340
    c.esp = c.esp + 0x20u;  // 0076517D add esp, 0x20
    return Ret(c);  // 00765180 ret
}

// BroLvl_buchholz_StartEntFloatBoolThreadC (00765190): calls Scr_StartThread_ent_f_b_KASSRINE (2 times); sets to 1 the bytes +0x23, +0x28 of an object it holds (the level object for a notify)
void BroLvl_buchholz_StartEntFloatBoolThreadC(X86Context& c) {
    Push(c, c.ecx);  // 00765190 push ecx
    c.eax = c.esp + 0x3u;  // 00765191 lea eax, [esp+0x03]
    Push(c, c.eax);  // 00765195 push eax
    Push(c, 0x922EBCu);  // 00765196 push 0x922EBC
    Push(c, c.ecx);  // 0076519B push ecx
    c.ecx = R32(c.esp + 0x14u);  // 0076519C mov ecx, [esp+0x14]
    c.eax = c.esp;  // 007651A0 mov eax, esp
    Push(c, 0x762050u);  // 007651A2 push 0x762050
    Push(c, 0x0u);  // 007651A7 push 0x00
    Push(c, 0x0u);  // 007651A9 push 0x00
    Push(c, 0x0u);  // 007651AB push 0x00
    Push(c, 0x0u);  // 007651AD push 0x00
    W8(c.esp + 0x23u, uint8_t(0x1u));  // 007651AF mov byte ptr [esp+0x23], 0x01
    W32(c.eax, c.ecx);  // 007651B4 mov [eax], ecx
    CallAt(c, 0x00565340, 0x007651BB);  // 007651B6 call 0x00565340
    c.esp = c.esp + 0x20u;  // 007651BB add esp, 0x20
    c.edx = c.esp + 0x8u;  // 007651BE lea edx, [esp+0x08]
    Push(c, c.edx);  // 007651C2 push edx
    Push(c, 0x922EBCu);  // 007651C3 push 0x922EBC
    Push(c, c.ecx);  // 007651C8 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 007651C9 mov ecx, [esp+0x18]
    c.eax = c.esp;  // 007651CD mov eax, esp
    Push(c, 0x762140u);  // 007651CF push 0x762140
    Push(c, 0x0u);  // 007651D4 push 0x00
    Push(c, 0x0u);  // 007651D6 push 0x00
    Push(c, 0x0u);  // 007651D8 push 0x00
    Push(c, 0x0u);  // 007651DA push 0x00
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 007651DC mov byte ptr [esp+0x28], 0x01
    W32(c.eax, c.ecx);  // 007651E1 mov [eax], ecx
    CallAt(c, 0x00565340, 0x007651E8);  // 007651E3 call 0x00565340
    c.esp = c.esp + 0x24u;  // 007651E8 add esp, 0x24
    return Ret(c);  // 007651EB ret
}

// BroLvl_buchholz_StartEntFloatBoolThreadD (007651F0): calls Scr_StartThread_ent_f_b_KASSRINE (2 times)
void BroLvl_buchholz_StartEntFloatBoolThreadD(X86Context& c) {
    c.eax = c.esp + 0xCu;  // 007651F0 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 007651F4 push eax
    Push(c, 0x922EBCu);  // 007651F5 push 0x922EBC
    Push(c, c.ecx);  // 007651FA push ecx
    c.ecx = R32(c.esp + 0x10u);  // 007651FB mov ecx, [esp+0x10]
    c.eax = c.esp;  // 007651FF mov eax, esp
    Push(c, 0x762050u);  // 00765201 push 0x762050
    Push(c, 0x0u);  // 00765206 push 0x00
    Push(c, 0x0u);  // 00765208 push 0x00
    Push(c, 0x0u);  // 0076520A push 0x00
    Push(c, 0x0u);  // 0076520C push 0x00
    W32(c.eax, c.ecx);  // 0076520E mov [eax], ecx
    CallAt(c, 0x00565340, 0x00765215);  // 00765210 call 0x00565340
    c.esp = c.esp + 0x20u;  // 00765215 add esp, 0x20
    c.edx = c.esp + 0xCu;  // 00765218 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0076521C push edx
    Push(c, 0x922EBCu);  // 0076521D push 0x922EBC
    Push(c, c.ecx);  // 00765222 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 00765223 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 00765227 mov eax, esp
    Push(c, 0x762140u);  // 00765229 push 0x762140
    Push(c, 0x0u);  // 0076522E push 0x00
    Push(c, 0x0u);  // 00765230 push 0x00
    Push(c, 0x0u);  // 00765232 push 0x00
    Push(c, 0x0u);  // 00765234 push 0x00
    W32(c.eax, c.ecx);  // 00765236 mov [eax], ecx
    CallAt(c, 0x00565340, 0x0076523D);  // 00765238 call 0x00565340
    c.esp = c.esp + 0x20u;  // 0076523D add esp, 0x20
    return Ret(c);  // 00765240 ret
}

// BroLvl_buchholz_DirectionFromOrigin (007652D0): calls the script interface's ScrEnt_GetOrigin, 0x762650
void BroLvl_buchholz_DirectionFromOrigin(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 007652D0 mov eax, [esp+0x0C]
    c.esp = c.esp - 0xCu;  // 007652D4 sub esp, 0x0C
    Push(c, c.esi);  // 007652D7 push esi
    Push(c, c.eax);  // 007652D8 push eax
    c.ecx = c.esp + 0x8u;  // 007652D9 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 007652DD push ecx
    CallAt(c, R32(0x922B20u), 0x007652E4);  // 007652DE call [0x00922B20]
    c.edx = R32(c.esp + 0x28u);  // 007652E4 mov edx, [esp+0x28]
    c.esi = R32(c.esp + 0x1Cu);  // 007652E8 mov esi, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 007652EC add esp, 0x08
    Push(c, c.edx);  // 007652EF push edx
    c.edx = R32(c.eax);  // 007652F0 mov edx, [eax]
    c.esp = c.esp - 0xCu;  // 007652F2 sub esp, 0x0C
    c.ecx = c.esp;  // 007652F5 mov ecx, esp
    W32(c.ecx, c.edx);  // 007652F7 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 007652F9 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 007652FC mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 007652FF mov [ecx+0x04], edx
    Push(c, c.ecx);  // 00765302 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 00765303 mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x2Cu);  // 00765306 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 0076530A mov eax, esp
    Push(c, c.esi);  // 0076530C push esi
    W32(c.eax, c.ecx);  // 0076530D mov [eax], ecx
    CallAt(c, 0x00762650, 0x00765314);  // 0076530F call 0x00762650
    c.esp = c.esp + 0x18u;  // 00765314 add esp, 0x18
    c.eax = c.esi;  // 00765317 mov eax, esi
    c.esi = Pop(c);  // 00765319 pop esi
    c.esp = c.esp + 0xCu;  // 0076531A add esp, 0x0C
    return Ret(c);  // 0076531D ret
}

// BroLvl_buchholz_SpawnScriptOrigin (00765510): calls the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x10 of an object it holds (the level object for a notify); threads of BroScr_LetterboxFadeOn; in an SEH frame, its script strings released
void BroLvl_buchholz_SpawnScriptOrigin(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00765510 push 0xFFFFFFFF
    Push(c, 0x367D12u);  // 00765512 push 0x367D12
    c.eax = R32(c.fs_base);  // 00765517 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076551D push eax
    W32(c.fs_base, c.esp);  // 0076551E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00765525 sub esp, 0x1C
    Push(c, c.esi);  // 00765528 push esi
    Push(c, 0x83AB88u);  // 00765529 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 0076552E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00765537);  // 00765532 call 0x0011EB50
    c.eax = R32(0x92208Cu);  // 00765537 mov eax, [0x0092208C]
    Push(c, c.eax);  // 0076553C push eax
    c.ecx = c.esp + 0x18u;  // 0076553D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00765541 push ecx
    W32(c.esp + 0x30u, 0x0u);  // 00765542 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x922B20u), 0x00765550);  // 0076554A call [0x00922B20]
    c.edx = R32(c.eax);  // 00765550 mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 00765552 mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 00765556 mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 00765559 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 0076555D mov edx, [eax+0x08]
    Push(c, 0x0u);  // 00765560 push 0x00
    c.eax = c.esp + 0x14u;  // 00765562 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00765566 push eax
    c.ecx = c.esp + 0x14u;  // 00765567 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0076556B push ecx
    W32(c.esp + 0x24u, c.edx);  // 0076556C mov [esp+0x24], edx
    CallAt(c, R32(0x9222F0u), 0x00765576);  // 00765570 call [0x009222F0]
    c.edx = R32(0x922078u);  // 00765576 mov edx, [0x00922078]
    c.esp = c.esp + 0x14u;  // 0076557C add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0076557F lea ecx, [esp+0x04]
    W32(c.edx + 0x92Cu, c.eax);  // 00765583 mov [edx+0x92C], eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00765589 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00765596);  // 00765591 call 0x0011D640
    c.eax = R32(0x922078u);  // 00765596 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x92Cu);  // 0076559B mov ecx, [eax+0x92C]
    c.edx = R32(0x92208Cu);  // 007655A1 mov edx, [0x0092208C]
    Push(c, c.ecx);  // 007655A7 push ecx
    Push(c, c.edx);  // 007655A8 push edx
    CallAt(c, R32(0x9224FCu), 0x007655AF);  // 007655A9 call [0x009224FC]
    c.eax = R32(0x922078u);  // 007655AF mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 007655B4 add esp, 0x08
    if (c.eax != 0) {  // 007655B9 jz 0x007655C0
        c.eax = c.eax + 0x4u;  // 007655BB add eax, 0x04
        goto loc_007655C2;  // 007655BE jmp 0x007655C2
    }
    c.eax = 0u;  // 007655C0 xor eax, eax
loc_007655C2:
    c.esi = R32(c.eax);  // 007655C2 mov esi, [eax]
    Push(c, 0x14u);  // 007655C4 push 0x14
    CallAt(c, R32(0x922928u), 0x007655CC);  // 007655C6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007655CC add esp, 0x04
    if (c.eax != 0) {  // 007655D1 jz 0x007655F0
        c.ecx = R32(c.esp + 0x34u);  // 007655D3 mov ecx, [esp+0x34]
        W32(c.eax, 0x7F4BE4u);  // 007655D7 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 007655DD mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 007655E4 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 007655E7 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 007655EA mov byte ptr [eax+0x10], 0x01
        goto loc_007655F2;  // 007655EE jmp 0x007655F2
    }
    c.eax = 0u;  // 007655F0 xor eax, eax
loc_007655F2:
    Push(c, 0x0u);  // 007655F2 push 0x00
    Push(c, c.eax);  // 007655F4 push eax
    Push(c, c.esi);  // 007655F5 push esi
    Push(c, 0x0u);  // 007655F6 push 0x00
    Push(c, 0x0u);  // 007655F8 push 0x00
    Push(c, 0x0u);  // 007655FA push 0x00
    CallAt(c, R32(0x92216Cu), 0x00765602);  // 007655FC call [0x0092216C]
    c.ecx = R32(c.esp + 0x38u);  // 00765602 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 00765606 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00765609 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00765610 pop esi
    c.esp = c.esp + 0x28u;  // 00765611 add esp, 0x28
    return Ret(c);  // 00765614 ret
}

// BroLvl_buchholz_GarbageEnts (00765F90): calls Scr_GetEntArray ("garbage"), DynArray_Resize, the script interface's GScr_Delete, Scr_Free; sets to 1 the byte +0x2C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_GarbageEnts(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00765F90 push 0xFFFFFFFF
    Push(c, 0x367E72u);  // 00765F92 push 0x367E72
    c.eax = R32(c.fs_base);  // 00765F97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00765F9D push eax
    W32(c.fs_base, c.esp);  // 00765F9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00765FA5 sub esp, 0x10
    Push(c, c.ebx);  // 00765FA8 push ebx
    c.ebx = 0u;  // 00765FA9 xor ebx, ebx
    W32(c.esp + 0x8u, c.ebx);  // 00765FAB mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 00765FAF mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00765FB3 mov [esp+0x10], ebx
    Push(c, 0x7F8AD4u);  // 00765FB7 push 0x7F8AD4
    c.ecx = c.esp + 0x8u;  // 00765FBC lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, c.ebx);  // 00765FC0 mov [esp+0x20], ebx
    CallAt(c, 0x0011EB50, 0x00765FC9);  // 00765FC4 call 0x0011EB50
    Push(c, c.ebx);  // 00765FC9 push ebx
    c.ecx = c.esp + 0xCu;  // 00765FCA lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00765FCE push ecx
    c.eax = 0xD786B4Cu;  // 00765FCF mov eax, 0xD786B4C
    Push(c, c.eax);  // 00765FD4 push eax
    c.edx = c.esp + 0x10u;  // 00765FD5 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00765FD9 push edx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 00765FDA mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011F5D0, 0x00765FE4);  // 00765FDF call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00765FE4 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00765FE7 lea ecx, [esp+0x04]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 00765FEB mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x00765FF4);  // 00765FEF call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00765FF4 mov ecx, [esp+0x10]
    if (int32_t(c.ecx) <= int32_t(c.ebx)) goto loc_00766052;  // 00765FFA jle 0x00766052
    c.eax = 0u;  // 00765FFC xor eax, eax
    Push(c, c.esi);  // 00765FFE push esi
    c.esi = 0u;  // 00765FFF xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00766003 setnle al
    if (c.eax == c.ebx) goto loc_00766051;  // 00766008 jz 0x00766051
    c.ebx = c.ebx;  // 0076600A lea ebx, [ebx]
loc_00766010:
    if (c.esi < c.ecx) {  // 00766012 jnb 0x0076601D
        c.eax = R32(c.esp + 0xCu);  // 00766014 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 00766018 lea eax, [eax+esi*4]
        goto loc_00766035;  // 0076601B jmp 0x00766035
    }
    c.eax = c.esi + 0x1u;  // 0076601D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00766020 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00766023 push ecx
    Push(c, c.eax);  // 00766024 push eax
    c.ecx = c.esp + 0x14u;  // 00766025 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x0076602E);  // 00766029 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 0076602E mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 00766032 lea eax, [edx+esi*4]
loc_00766035:
    c.eax = R32(c.eax);  // 00766035 mov eax, [eax]
    Push(c, c.eax);  // 00766037 push eax
    CallAt(c, R32(0x922540u), 0x0076603E);  // 00766038 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 0076603E mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 00766042 add esp, 0x04
    c.esi = c.esi + 1u;  // 00766045 inc esi
    c.eax = 0u;  // 00766046 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0076604A setl al
    if (c.eax != c.ebx) goto loc_00766010;  // 0076604F jnz 0x00766010
loc_00766051:
    c.esi = Pop(c);  // 00766051 pop esi
loc_00766052:
    c.eax = R32(c.esp + 0x8u);  // 00766052 mov eax, [esp+0x08]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00766058 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 00766060 pop ebx
    if (ua != ub) {  // 00766061 jz 0x0076606C
        Push(c, c.eax);  // 00766063 push eax
        CallAt(c, 0x002F5E10, 0x00766069);  // 00766064 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00766069 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0076606C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00766070 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00766077 add esp, 0x1C
    return Ret(c);  // 0076607A ret
}

// BroLvl_buchholz_SetSightFlagsLoop (007669E0): calls DynArray_Resize, the script interface's Ent_SetSightFlags, DynArray_Resize, the script interface's ScrSentient_SetFloat_18, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, 0x764EB0, the script interface's GScr_SetGoalNode; in an SEH frame, its script strings released
void BroLvl_buchholz_SetSightFlagsLoop(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007669E0 push 0xFFFFFFFF
    Push(c, 0x367EE8u);  // 007669E2 push 0x367EE8
    c.eax = R32(c.fs_base);  // 007669E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007669ED push eax
    W32(c.fs_base, c.esp);  // 007669EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 007669F5 push ecx
    Push(c, c.ebx);  // 007669F6 push ebx
    Push(c, c.ebp);  // 007669F7 push ebp
    Push(c, c.esi);  // 007669F8 push esi
    Push(c, c.edi);  // 007669F9 push edi
    c.edi = R32(0x922078u);  // 007669FA mov edi, [0x00922078]
    c.eax = R32(c.edi + 0x924u);  // 00766A00 mov eax, [edi+0x924]
    c.ebx = 0u;  // 00766A06 xor ebx, ebx
    c.ecx = 0u;  // 00766A08 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00766A0C setnle cl
    W32(c.esp + 0x1Cu, c.ebx);  // 00766A0F mov [esp+0x1C], ebx
    c.eax = c.ecx;  // 00766A13 mov eax, ecx
    if (c.eax == c.ebx) goto loc_00766B50;  // 00766A17 jz 0x00766B50
    c.esi = 0x1u;  // 00766A1D mov esi, 0x01
    goto loc_00766A30;  // 00766A22 jmp 0x00766A30
loc_00766A30:
    c.eax = R32(c.edi + 0x924u);  // 00766A30 mov eax, [edi+0x924]
    c.edi = c.edi + 0x91Cu;  // 00766A36 add edi, 0x91C
    c.ebp = c.esi - 0x1u;  // 00766A3C lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 00766A41 jb 0x00766A4F
        c.edx = c.esi + 0x3u;  // 00766A43 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00766A46 push edx
        Push(c, c.esi);  // 00766A47 push esi
        c.ecx = c.edi;  // 00766A48 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00766A4F);  // 00766A4A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00766A4F mov eax, [edi]
    Push(c, 0x0u);  // 00766A51 push 0x00
    c.eax = c.eax + c.ebx;  // 00766A53 add eax, ebx
    c.eax = R32(c.eax);  // 00766A55 mov eax, [eax]
    Push(c, 0x1u);  // 00766A57 push 0x01
    Push(c, 0x1u);  // 00766A59 push 0x01
    Push(c, c.eax);  // 00766A5B push eax
    CallAt(c, R32(0x9223A0u), 0x00766A62);  // 00766A5C call [0x009223A0]
    c.edi = R32(0x922078u);  // 00766A62 mov edi, [0x00922078]
    c.eax = R32(c.edi + 0x924u);  // 00766A68 mov eax, [edi+0x924]
    c.edi = c.edi + 0x91Cu;  // 00766A6E add edi, 0x91C
    c.esp = c.esp + 0x10u;  // 00766A74 add esp, 0x10
    if (c.ebp >= c.eax) {  // 00766A79 jb 0x00766A87
        c.eax = c.esi + 0x3u;  // 00766A7B lea eax, [esi+0x03]
        Push(c, c.eax);  // 00766A7E push eax
        Push(c, c.esi);  // 00766A7F push esi
        c.ecx = c.edi;  // 00766A80 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00766A87);  // 00766A82 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00766A87 mov eax, [edi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00766A89 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00766A8C add eax, ebx
    Push(c, 0x3F800000u);  // 00766A8E push 0x3F800000
    Push(c, c.ecx);  // 00766A93 push ecx
    CallAt(c, R32(0x922DF4u), 0x00766A9A);  // 00766A94 call [0x00922DF4]
    c.edi = R32(0x922078u);  // 00766A9A mov edi, [0x00922078]
    c.eax = R32(c.edi + 0x924u);  // 00766AA0 mov eax, [edi+0x924]
    c.edi = c.edi + 0x91Cu;  // 00766AA6 add edi, 0x91C
    c.esp = c.esp + 0x8u;  // 00766AAC add esp, 0x08
    if (c.ebp >= c.eax) {  // 00766AB1 jb 0x00766ABF
        c.edx = c.esi + 0x3u;  // 00766AB3 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00766AB6 push edx
        Push(c, c.esi);  // 00766AB7 push esi
        c.ecx = c.edi;  // 00766AB8 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00766ABF);  // 00766ABA call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00766ABF mov eax, [edi]
    c.edi = R32(0x922078u);  // 00766AC1 mov edi, [0x00922078]
    c.ebp = R32(c.eax + c.ebx * 1);  // 00766AC7 mov ebp, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x924u);  // 00766ACA mov ecx, [edi+0x924]
    c.eax = c.eax + c.ebx;  // 00766AD0 add eax, ebx
    c.edi = c.edi + 0x91Cu;  // 00766AD2 add edi, 0x91C
    c.eax = c.esi - 0x1u;  // 00766AD8 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00766ADD jb 0x00766AEB
        c.eax = c.esi + 0x3u;  // 00766ADF lea eax, [esi+0x03]
        Push(c, c.eax);  // 00766AE2 push eax
        Push(c, c.esi);  // 00766AE3 push esi
        c.ecx = c.edi;  // 00766AE4 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00766AEB);  // 00766AE6 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00766AEB mov eax, [edi]
    c.edi = R32(c.eax + c.ebx * 1);  // 00766AED mov edi, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00766AF0 add eax, ebx
    Push(c, 0xCu);  // 00766AF2 push 0x0C
    CallAt(c, R32(0x922928u), 0x00766AFA);  // 00766AF4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00766AFA add esp, 0x04
    if (c.eax != 0) {  // 00766AFF jz 0x00766B13
        W32(c.eax, 0x7F5BA0u);  // 00766B01 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7606F0u);  // 00766B07 mov dword ptr [eax+0x04], 0x7606F0
        W32(c.eax + 0x8u, c.ebp);  // 00766B0E mov [eax+0x08], ebp
        goto loc_00766B15;  // 00766B11 jmp 0x00766B15
    }
    c.eax = 0u;  // 00766B13 xor eax, eax
loc_00766B15:
    Push(c, c.eax);  // 00766B15 push eax
    Push(c, 0x32304Cu);  // 00766B16 push 0x32304C
    Push(c, c.edi);  // 00766B1B push edi
    Push(c, c.ebp);  // 00766B1C push ebp
    Push(c, 0x0u);  // 00766B1D push 0x00
    Push(c, 0x0u);  // 00766B1F push 0x00
    Push(c, 0x0u);  // 00766B21 push 0x00
    CallAt(c, R32(0x922170u), 0x00766B29);  // 00766B23 call [0x00922170]
    c.edi = R32(0x922078u);  // 00766B29 mov edi, [0x00922078]
    c.eax = R32(c.edi + 0x924u);  // 00766B2F mov eax, [edi+0x924]
    c.esp = c.esp + 0x1Cu;  // 00766B35 add esp, 0x1C
    c.esi = c.esi + 1u;  // 00766B38 inc esi
    c.edx = 0u;  // 00766B39 xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 00766B3B add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 00766B3E lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 00766B43 setl dl
    c.eax = c.edx;  // 00766B46 mov eax, edx
    if (c.eax != 0) goto loc_00766A30;  // 00766B4A jnz 0x00766A30
loc_00766B50:
    Push(c, c.ecx);  // 00766B50 push ecx
    c.eax = c.esp + 0x28u;  // 00766B51 lea eax, [esp+0x28]
    c.ecx = c.esp;  // 00766B55 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00766B57 mov [esp+0x14], esp
    Push(c, c.eax);  // 00766B5B push eax
    CallAt(c, 0x0011D5E0, 0x00766B61);  // 00766B5C call 0x0011D5E0
    c.ecx = c.esp + 0x14u;  // 00766B61 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00766B65 push ecx
    CallAt(c, 0x00764EB0, 0x00766B6B);  // 00766B66 call 0x00764EB0
    c.edx = R32(0x92208Cu);  // 00766B6B mov edx, [0x0092208C]
    Push(c, c.eax);  // 00766B71 push eax
    Push(c, c.edx);  // 00766B72 push edx
    CallAt(c, R32(0x922618u), 0x00766B79);  // 00766B73 call [0x00922618]
    c.esp = c.esp + 0x10u;  // 00766B79 add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 00766B7C lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00766B80 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00766B8D);  // 00766B88 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00766B8D mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 00766B91 pop edi
    c.esi = Pop(c);  // 00766B92 pop esi
    c.ebp = Pop(c);  // 00766B93 pop ebp
    W32(c.fs_base, c.ecx);  // 00766B94 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00766B9B pop ebx
    c.esp = c.esp + 0x10u;  // 00766B9C add esp, 0x10
    return Ret(c);  // 00766B9F ret
}

// BroLvl_buchholz_SetSightFlagsLoopTail (00766A24): calls DynArray_Resize, the script interface's Ent_SetSightFlags, DynArray_Resize, the script interface's ScrSentient_SetFloat_18, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, 0x764EB0, the script interface's GScr_SetGoalNode; in an SEH frame, its script strings released
void BroLvl_buchholz_SetSightFlagsLoopTail(X86Context& c) {
    c.esp = c.esp;  // 00766A24 lea esp, [esp]
    goto loc_00766A30;  // 00766A2B jmp 0x00766A30
loc_00766A30:
    c.eax = R32(c.edi + 0x924u);  // 00766A30 mov eax, [edi+0x924]
    c.edi = c.edi + 0x91Cu;  // 00766A36 add edi, 0x91C
    c.ebp = c.esi - 0x1u;  // 00766A3C lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 00766A41 jb 0x00766A4F
        c.edx = c.esi + 0x3u;  // 00766A43 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00766A46 push edx
        Push(c, c.esi);  // 00766A47 push esi
        c.ecx = c.edi;  // 00766A48 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00766A4F);  // 00766A4A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00766A4F mov eax, [edi]
    Push(c, 0x0u);  // 00766A51 push 0x00
    c.eax = c.eax + c.ebx;  // 00766A53 add eax, ebx
    c.eax = R32(c.eax);  // 00766A55 mov eax, [eax]
    Push(c, 0x1u);  // 00766A57 push 0x01
    Push(c, 0x1u);  // 00766A59 push 0x01
    Push(c, c.eax);  // 00766A5B push eax
    CallAt(c, R32(0x9223A0u), 0x00766A62);  // 00766A5C call [0x009223A0]
    c.edi = R32(0x922078u);  // 00766A62 mov edi, [0x00922078]
    c.eax = R32(c.edi + 0x924u);  // 00766A68 mov eax, [edi+0x924]
    c.edi = c.edi + 0x91Cu;  // 00766A6E add edi, 0x91C
    c.esp = c.esp + 0x10u;  // 00766A74 add esp, 0x10
    if (c.ebp >= c.eax) {  // 00766A79 jb 0x00766A87
        c.eax = c.esi + 0x3u;  // 00766A7B lea eax, [esi+0x03]
        Push(c, c.eax);  // 00766A7E push eax
        Push(c, c.esi);  // 00766A7F push esi
        c.ecx = c.edi;  // 00766A80 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00766A87);  // 00766A82 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00766A87 mov eax, [edi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00766A89 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00766A8C add eax, ebx
    Push(c, 0x3F800000u);  // 00766A8E push 0x3F800000
    Push(c, c.ecx);  // 00766A93 push ecx
    CallAt(c, R32(0x922DF4u), 0x00766A9A);  // 00766A94 call [0x00922DF4]
    c.edi = R32(0x922078u);  // 00766A9A mov edi, [0x00922078]
    c.eax = R32(c.edi + 0x924u);  // 00766AA0 mov eax, [edi+0x924]
    c.edi = c.edi + 0x91Cu;  // 00766AA6 add edi, 0x91C
    c.esp = c.esp + 0x8u;  // 00766AAC add esp, 0x08
    if (c.ebp >= c.eax) {  // 00766AB1 jb 0x00766ABF
        c.edx = c.esi + 0x3u;  // 00766AB3 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00766AB6 push edx
        Push(c, c.esi);  // 00766AB7 push esi
        c.ecx = c.edi;  // 00766AB8 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00766ABF);  // 00766ABA call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00766ABF mov eax, [edi]
    c.edi = R32(0x922078u);  // 00766AC1 mov edi, [0x00922078]
    c.ebp = R32(c.eax + c.ebx * 1);  // 00766AC7 mov ebp, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x924u);  // 00766ACA mov ecx, [edi+0x924]
    c.eax = c.eax + c.ebx;  // 00766AD0 add eax, ebx
    c.edi = c.edi + 0x91Cu;  // 00766AD2 add edi, 0x91C
    c.eax = c.esi - 0x1u;  // 00766AD8 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00766ADD jb 0x00766AEB
        c.eax = c.esi + 0x3u;  // 00766ADF lea eax, [esi+0x03]
        Push(c, c.eax);  // 00766AE2 push eax
        Push(c, c.esi);  // 00766AE3 push esi
        c.ecx = c.edi;  // 00766AE4 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00766AEB);  // 00766AE6 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00766AEB mov eax, [edi]
    c.edi = R32(c.eax + c.ebx * 1);  // 00766AED mov edi, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00766AF0 add eax, ebx
    Push(c, 0xCu);  // 00766AF2 push 0x0C
    CallAt(c, R32(0x922928u), 0x00766AFA);  // 00766AF4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00766AFA add esp, 0x04
    if (c.eax != 0) {  // 00766AFF jz 0x00766B13
        W32(c.eax, 0x7F5BA0u);  // 00766B01 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7606F0u);  // 00766B07 mov dword ptr [eax+0x04], 0x7606F0
        W32(c.eax + 0x8u, c.ebp);  // 00766B0E mov [eax+0x08], ebp
        goto loc_00766B15;  // 00766B11 jmp 0x00766B15
    }
    c.eax = 0u;  // 00766B13 xor eax, eax
loc_00766B15:
    Push(c, c.eax);  // 00766B15 push eax
    Push(c, 0x32304Cu);  // 00766B16 push 0x32304C
    Push(c, c.edi);  // 00766B1B push edi
    Push(c, c.ebp);  // 00766B1C push ebp
    Push(c, 0x0u);  // 00766B1D push 0x00
    Push(c, 0x0u);  // 00766B1F push 0x00
    Push(c, 0x0u);  // 00766B21 push 0x00
    CallAt(c, R32(0x922170u), 0x00766B29);  // 00766B23 call [0x00922170]
    c.edi = R32(0x922078u);  // 00766B29 mov edi, [0x00922078]
    c.eax = R32(c.edi + 0x924u);  // 00766B2F mov eax, [edi+0x924]
    c.esp = c.esp + 0x1Cu;  // 00766B35 add esp, 0x1C
    c.esi = c.esi + 1u;  // 00766B38 inc esi
    c.edx = 0u;  // 00766B39 xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 00766B3B add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 00766B3E lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 00766B43 setl dl
    c.eax = c.edx;  // 00766B46 mov eax, edx
    if (c.eax != 0) goto loc_00766A30;  // 00766B4A jnz 0x00766A30
    Push(c, c.ecx);  // 00766B50 push ecx
    c.eax = c.esp + 0x28u;  // 00766B51 lea eax, [esp+0x28]
    c.ecx = c.esp;  // 00766B55 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00766B57 mov [esp+0x14], esp
    Push(c, c.eax);  // 00766B5B push eax
    CallAt(c, 0x0011D5E0, 0x00766B61);  // 00766B5C call 0x0011D5E0
    c.ecx = c.esp + 0x14u;  // 00766B61 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00766B65 push ecx
    CallAt(c, 0x00764EB0, 0x00766B6B);  // 00766B66 call 0x00764EB0
    c.edx = R32(0x92208Cu);  // 00766B6B mov edx, [0x0092208C]
    Push(c, c.eax);  // 00766B71 push eax
    Push(c, c.edx);  // 00766B72 push edx
    CallAt(c, R32(0x922618u), 0x00766B79);  // 00766B73 call [0x00922618]
    c.esp = c.esp + 0x10u;  // 00766B79 add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 00766B7C lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00766B80 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00766B8D);  // 00766B88 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00766B8D mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 00766B91 pop edi
    c.esi = Pop(c);  // 00766B92 pop esi
    c.ebp = Pop(c);  // 00766B93 pop ebp
    W32(c.fs_base, c.ecx);  // 00766B94 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00766B9B pop ebx
    c.esp = c.esp + 0x10u;  // 00766B9C add esp, 0x10
    return Ret(c);  // 00766B9F ret
}

// BroLvl_buchholz_SetSightFlagsLoopTailB (00766A2D): calls DynArray_Resize, the script interface's Ent_SetSightFlags, DynArray_Resize, the script interface's ScrSentient_SetFloat_18, DynArray_Resize (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, 0x764EB0, the script interface's GScr_SetGoalNode; in an SEH frame, its script strings released
void BroLvl_buchholz_SetSightFlagsLoopTailB(X86Context& c) {
    c.ecx = c.ecx;  // 00766A2D lea ecx, [ecx]
loc_00766A30:
    c.eax = R32(c.edi + 0x924u);  // 00766A30 mov eax, [edi+0x924]
    c.edi = c.edi + 0x91Cu;  // 00766A36 add edi, 0x91C
    c.ebp = c.esi - 0x1u;  // 00766A3C lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 00766A41 jb 0x00766A4F
        c.edx = c.esi + 0x3u;  // 00766A43 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00766A46 push edx
        Push(c, c.esi);  // 00766A47 push esi
        c.ecx = c.edi;  // 00766A48 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00766A4F);  // 00766A4A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00766A4F mov eax, [edi]
    Push(c, 0x0u);  // 00766A51 push 0x00
    c.eax = c.eax + c.ebx;  // 00766A53 add eax, ebx
    c.eax = R32(c.eax);  // 00766A55 mov eax, [eax]
    Push(c, 0x1u);  // 00766A57 push 0x01
    Push(c, 0x1u);  // 00766A59 push 0x01
    Push(c, c.eax);  // 00766A5B push eax
    CallAt(c, R32(0x9223A0u), 0x00766A62);  // 00766A5C call [0x009223A0]
    c.edi = R32(0x922078u);  // 00766A62 mov edi, [0x00922078]
    c.eax = R32(c.edi + 0x924u);  // 00766A68 mov eax, [edi+0x924]
    c.edi = c.edi + 0x91Cu;  // 00766A6E add edi, 0x91C
    c.esp = c.esp + 0x10u;  // 00766A74 add esp, 0x10
    if (c.ebp >= c.eax) {  // 00766A79 jb 0x00766A87
        c.eax = c.esi + 0x3u;  // 00766A7B lea eax, [esi+0x03]
        Push(c, c.eax);  // 00766A7E push eax
        Push(c, c.esi);  // 00766A7F push esi
        c.ecx = c.edi;  // 00766A80 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00766A87);  // 00766A82 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00766A87 mov eax, [edi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00766A89 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00766A8C add eax, ebx
    Push(c, 0x3F800000u);  // 00766A8E push 0x3F800000
    Push(c, c.ecx);  // 00766A93 push ecx
    CallAt(c, R32(0x922DF4u), 0x00766A9A);  // 00766A94 call [0x00922DF4]
    c.edi = R32(0x922078u);  // 00766A9A mov edi, [0x00922078]
    c.eax = R32(c.edi + 0x924u);  // 00766AA0 mov eax, [edi+0x924]
    c.edi = c.edi + 0x91Cu;  // 00766AA6 add edi, 0x91C
    c.esp = c.esp + 0x8u;  // 00766AAC add esp, 0x08
    if (c.ebp >= c.eax) {  // 00766AB1 jb 0x00766ABF
        c.edx = c.esi + 0x3u;  // 00766AB3 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00766AB6 push edx
        Push(c, c.esi);  // 00766AB7 push esi
        c.ecx = c.edi;  // 00766AB8 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00766ABF);  // 00766ABA call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00766ABF mov eax, [edi]
    c.edi = R32(0x922078u);  // 00766AC1 mov edi, [0x00922078]
    c.ebp = R32(c.eax + c.ebx * 1);  // 00766AC7 mov ebp, [eax+ebx*1]
    c.ecx = R32(c.edi + 0x924u);  // 00766ACA mov ecx, [edi+0x924]
    c.eax = c.eax + c.ebx;  // 00766AD0 add eax, ebx
    c.edi = c.edi + 0x91Cu;  // 00766AD2 add edi, 0x91C
    c.eax = c.esi - 0x1u;  // 00766AD8 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00766ADD jb 0x00766AEB
        c.eax = c.esi + 0x3u;  // 00766ADF lea eax, [esi+0x03]
        Push(c, c.eax);  // 00766AE2 push eax
        Push(c, c.esi);  // 00766AE3 push esi
        c.ecx = c.edi;  // 00766AE4 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00766AEB);  // 00766AE6 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00766AEB mov eax, [edi]
    c.edi = R32(c.eax + c.ebx * 1);  // 00766AED mov edi, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00766AF0 add eax, ebx
    Push(c, 0xCu);  // 00766AF2 push 0x0C
    CallAt(c, R32(0x922928u), 0x00766AFA);  // 00766AF4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00766AFA add esp, 0x04
    if (c.eax != 0) {  // 00766AFF jz 0x00766B13
        W32(c.eax, 0x7F5BA0u);  // 00766B01 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7606F0u);  // 00766B07 mov dword ptr [eax+0x04], 0x7606F0
        W32(c.eax + 0x8u, c.ebp);  // 00766B0E mov [eax+0x08], ebp
        goto loc_00766B15;  // 00766B11 jmp 0x00766B15
    }
    c.eax = 0u;  // 00766B13 xor eax, eax
loc_00766B15:
    Push(c, c.eax);  // 00766B15 push eax
    Push(c, 0x32304Cu);  // 00766B16 push 0x32304C
    Push(c, c.edi);  // 00766B1B push edi
    Push(c, c.ebp);  // 00766B1C push ebp
    Push(c, 0x0u);  // 00766B1D push 0x00
    Push(c, 0x0u);  // 00766B1F push 0x00
    Push(c, 0x0u);  // 00766B21 push 0x00
    CallAt(c, R32(0x922170u), 0x00766B29);  // 00766B23 call [0x00922170]
    c.edi = R32(0x922078u);  // 00766B29 mov edi, [0x00922078]
    c.eax = R32(c.edi + 0x924u);  // 00766B2F mov eax, [edi+0x924]
    c.esp = c.esp + 0x1Cu;  // 00766B35 add esp, 0x1C
    c.esi = c.esi + 1u;  // 00766B38 inc esi
    c.edx = 0u;  // 00766B39 xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 00766B3B add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 00766B3E lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 00766B43 setl dl
    c.eax = c.edx;  // 00766B46 mov eax, edx
    if (c.eax != 0) goto loc_00766A30;  // 00766B4A jnz 0x00766A30
    Push(c, c.ecx);  // 00766B50 push ecx
    c.eax = c.esp + 0x28u;  // 00766B51 lea eax, [esp+0x28]
    c.ecx = c.esp;  // 00766B55 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00766B57 mov [esp+0x14], esp
    Push(c, c.eax);  // 00766B5B push eax
    CallAt(c, 0x0011D5E0, 0x00766B61);  // 00766B5C call 0x0011D5E0
    c.ecx = c.esp + 0x14u;  // 00766B61 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00766B65 push ecx
    CallAt(c, 0x00764EB0, 0x00766B6B);  // 00766B66 call 0x00764EB0
    c.edx = R32(0x92208Cu);  // 00766B6B mov edx, [0x0092208C]
    Push(c, c.eax);  // 00766B71 push eax
    Push(c, c.edx);  // 00766B72 push edx
    CallAt(c, R32(0x922618u), 0x00766B79);  // 00766B73 call [0x00922618]
    c.esp = c.esp + 0x10u;  // 00766B79 add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 00766B7C lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00766B80 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00766B8D);  // 00766B88 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00766B8D mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 00766B91 pop edi
    c.esi = Pop(c);  // 00766B92 pop esi
    c.ebp = Pop(c);  // 00766B93 pop ebp
    W32(c.fs_base, c.ecx);  // 00766B94 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00766B9B pop ebx
    c.esp = c.esp + 0x10u;  // 00766B9C add esp, 0x10
    return Ret(c);  // 00766B9F ret
}

// BroLvl_buchholz_SetSightFlagsAndFloat18 (00766BA0): calls the script interface's Ent_SetSightFlags, the script interface's ScrSentient_SetFloat_18, ScrThread_StartFunctor170, the script interface's GScr_SetGoalPosFromNode
void BroLvl_buchholz_SetSightFlagsAndFloat18(X86Context& c) {
    Push(c, c.esi);  // 00766BA0 push esi
    c.esi = R32(c.esp + 0x8u);  // 00766BA1 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 00766BA5 push 0x00
    Push(c, 0x1u);  // 00766BA7 push 0x01
    Push(c, 0x1u);  // 00766BA9 push 0x01
    Push(c, c.esi);  // 00766BAB push esi
    CallAt(c, R32(0x9223A0u), 0x00766BB2);  // 00766BAC call [0x009223A0]
    Push(c, 0x3F800000u);  // 00766BB2 push 0x3F800000
    Push(c, c.esi);  // 00766BB7 push esi
    CallAt(c, R32(0x922DF4u), 0x00766BBE);  // 00766BB8 call [0x00922DF4]
    c.esp = c.esp + 0x14u;  // 00766BBE add esp, 0x14
    c.eax = c.esp;  // 00766BC1 mov eax, esp
    W32(c.eax, c.esi);  // 00766BC3 mov [eax], esi
    Push(c, 0x7606F0u);  // 00766BC5 push 0x7606F0
    c.eax = 0x32304Cu;  // 00766BCA mov eax, 0x32304C
    Push(c, c.eax);  // 00766BCF push eax
    Push(c, c.ecx);  // 00766BD0 push ecx
    c.eax = c.esp;  // 00766BD1 mov eax, esp
    Push(c, 0x0u);  // 00766BD3 push 0x00
    Push(c, 0x0u);  // 00766BD5 push 0x00
    Push(c, 0x0u);  // 00766BD7 push 0x00
    W32(c.eax, c.esi);  // 00766BD9 mov [eax], esi
    CallAt(c, 0x0011A960, 0x00766BE0);  // 00766BDB call 0x0011A960
    c.eax = c.esp + 0x28u;  // 00766BE0 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00766BE4 push eax
    Push(c, c.esi);  // 00766BE5 push esi
    CallAt(c, R32(0x922688u), 0x00766BEC);  // 00766BE6 call [0x00922688]
    c.esp = c.esp + 0x24u;  // 00766BEC add esp, 0x24
    c.esi = Pop(c);  // 00766BEF pop esi
    return Ret(c);  // 00766BF0 ret
}

// BroLvl_buchholz_ResetIntArray (00766D20): calls Scr_Free (2 times), DynArray_ReserveInt0_PROLOGUE, the script interface's ScrPathNode_GetOrigin, the script interface's Scr_DistanceSquared, DynArray_ReserveInt0_PROLOGUE (2 times), the script interface's ScrPathNode_GetOrigin, the script interface's Scr_DistanceSquared, DynArray_ReserveInt0_PROLOGUE, Scr_Free; in an SEH frame, its script strings released
void BroLvl_buchholz_ResetIntArray(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00766D20 push 0xFFFFFFFF
    Push(c, 0x367F0Cu);  // 00766D22 push 0x367F0C
    c.eax = R32(c.fs_base);  // 00766D27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00766D2D push eax
    W32(c.fs_base, c.esp);  // 00766D2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 00766D35 sub esp, 0x2C
    Push(c, c.esi);  // 00766D38 push esi
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 00766D39 movss xmm1, dword ptr [esp+0x44]
    LoadSS(c, 0, R32(0x922EB8u));  // 00766D3F movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00766D4A lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x38u, 0x0u);  // 00766D4E mov dword ptr [esp+0x38], 0x00
    if (EvenParity(ua & ub)) goto loc_00766DB0;  // 00766D56 jp 0x00766DB0
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 00766D58 movss xmm1, dword ptr [esp+0x48]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00766D61 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00766DB0;  // 00766D65 jp 0x00766DB0
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 00766D67 movss xmm1, dword ptr [esp+0x4C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00766D70 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00766DB0;  // 00766D74 jp 0x00766DB0
    c.eax = R32(0x922EA0u);  // 00766D76 mov eax, [0x00922EA0]
    c.esi = R32(c.esp + 0x40u);  // 00766D7B mov esi, [esp+0x40]
    W32(c.esi, c.eax);  // 00766D7F mov [esi], eax
    c.eax = R32(c.esp + 0x50u);  // 00766D81 mov eax, [esp+0x50]
    ua = c.eax;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00766D87 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua == 0) goto loc_00766F83;  // 00766D8F jz 0x00766F83
    Push(c, c.eax);  // 00766D95 push eax
    CallAt(c, 0x002F5E10, 0x00766D9B);  // 00766D96 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00766D9B add esp, 0x04
    c.eax = c.esi;  // 00766D9E mov eax, esi
    c.esi = Pop(c);  // 00766DA0 pop esi
    c.ecx = R32(c.esp + 0x2Cu);  // 00766DA1 mov ecx, [esp+0x2C]
    W32(c.fs_base, c.ecx);  // 00766DA5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x38u;  // 00766DAC add esp, 0x38
    return Ret(c);  // 00766DAF ret
loc_00766DB0:
    c.eax = R32(c.esp + 0x54u);  // 00766DB0 mov eax, [esp+0x54]
    if (c.eax == 0) {  // 00766DB6 jnz 0x00766DF3
        c.eax = R32(c.esp + 0x50u);  // 00766DB8 mov eax, [esp+0x50]
        ua = c.eax;
        c.esi = R32(c.esp + 0x40u);  // 00766DBE mov esi, [esp+0x40]
        c.ecx = R32(0x922EA0u);  // 00766DC2 mov ecx, [0x00922EA0]
        W32(c.esi, c.ecx);  // 00766DC8 mov [esi], ecx
        W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00766DCA mov dword ptr [esp+0x38], 0xFFFFFFFF
        if (ua == 0) goto loc_00766F83;  // 00766DD2 jz 0x00766F83
        Push(c, c.eax);  // 00766DD8 push eax
        CallAt(c, 0x002F5E10, 0x00766DDE);  // 00766DD9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00766DDE add esp, 0x04
        c.eax = c.esi;  // 00766DE1 mov eax, esi
        c.esi = Pop(c);  // 00766DE3 pop esi
        c.ecx = R32(c.esp + 0x2Cu);  // 00766DE4 mov ecx, [esp+0x2C]
        W32(c.fs_base, c.ecx);  // 00766DE8 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x38u;  // 00766DEF add esp, 0x38
        return Ret(c);  // 00766DF2 ret
    }
    c.eax = R32(c.esp + 0x58u);  // 00766DF3 mov eax, [esp+0x58]
    if (int32_t(c.eax) == 0) {  // 00766DF9 jnbe 0x00766E08
        Push(c, 0x4u);  // 00766DFB push 0x04
        Push(c, 0x1u);  // 00766DFD push 0x01
        c.ecx = c.esp + 0x58u;  // 00766DFF lea ecx, [esp+0x58]
        CallAt(c, 0x0045D480, 0x00766E08);  // 00766E03 call 0x0045D480
    }
    Push(c, c.ebp);  // 00766E08 push ebp
    c.ebp = R32(c.esp + 0x54u);  // 00766E09 mov ebp, [esp+0x54]
    c.edx = R32(c.ebp);  // 00766E0D mov edx, [ebp]
    Push(c, c.edx);  // 00766E10 push edx
    c.eax = c.esp + 0x2Cu;  // 00766E11 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00766E15 push eax
    CallAt(c, R32(0x922AB8u), 0x00766E1C);  // 00766E16 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 00766E1C mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 00766E1E mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00766E22 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 00766E25 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 00766E29 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x24u;  // 00766E2C lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00766E30 push ecx
    c.edx = c.esp + 0x54u;  // 00766E31 lea edx, [esp+0x54]
    Push(c, c.edx);  // 00766E35 push edx
    W32(c.esp + 0x34u, c.eax);  // 00766E36 mov [esp+0x34], eax
    CallAt(c, R32(0x92226Cu), 0x00766E40);  // 00766E3A call [0x0092226C]
    c.eax = R32(c.esp + 0x6Cu);  // 00766E40 mov eax, [esp+0x6C]
    c.esp = c.esp + 0x10u;  // 00766E44 add esp, 0x10
    ua = c.eax;
    FstpF(c, c.esp + 0xCu);  // 00766E49 fstp [esp+0x0C]
    if (int32_t(ua) == 0) {  // 00766E4D jnbe 0x00766E60
        Push(c, 0x4u);  // 00766E4F push 0x04
        Push(c, 0x1u);  // 00766E51 push 0x01
        c.ecx = c.esp + 0x5Cu;  // 00766E53 lea ecx, [esp+0x5C]
        CallAt(c, 0x0045D480, 0x00766E5C);  // 00766E57 call 0x0045D480
        c.ebp = R32(c.esp + 0x54u);  // 00766E5C mov ebp, [esp+0x54]
    }
    c.eax = R32(c.ebp);  // 00766E60 mov eax, [ebp]
    c.edx = R32(c.esp + 0x5Cu);  // 00766E63 mov edx, [esp+0x5C]
    W32(c.esp + 0x10u, c.eax);  // 00766E67 mov [esp+0x10], eax
    c.eax = 0u;  // 00766E6B xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(0x1u)) ? 1u : 0u);  // 00766E70 setnle al
    if (c.eax == 0) goto loc_00766F63;  // 00766E75 jz 0x00766F63
    Push(c, c.ebx);  // 00766E7B push ebx
    Push(c, c.edi);  // 00766E7C push edi
    c.ebx = 0x4u;  // 00766E7D mov ebx, 0x04
    c.esi = 0x2u;  // 00766E82 mov esi, 0x02
loc_00766E87:
    c.ecx = R32(c.esp + 0x64u);  // 00766E87 mov ecx, [esp+0x64]
    c.eax = c.esi - 0x1u;  // 00766E8B lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00766E90 jb 0x00766EA4
        c.ecx = c.esi + 0x3u;  // 00766E92 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00766E95 push ecx
        Push(c, c.esi);  // 00766E96 push esi
        c.ecx = c.esp + 0x64u;  // 00766E97 lea ecx, [esp+0x64]
        CallAt(c, 0x0045D480, 0x00766EA0);  // 00766E9B call 0x0045D480
        c.ebp = R32(c.esp + 0x5Cu);  // 00766EA0 mov ebp, [esp+0x5C]
    }
    c.edi = c.ebx + c.ebp * 1;  // 00766EA4 lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 00766EA7 mov eax, edi
    c.edx = R32(c.eax);  // 00766EA9 mov edx, [eax]
    Push(c, c.edx);  // 00766EAB push edx
    c.eax = c.esp + 0x34u;  // 00766EAC lea eax, [esp+0x34]
    Push(c, c.eax);  // 00766EB0 push eax
    CallAt(c, R32(0x922AB8u), 0x00766EB7);  // 00766EB1 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 00766EB7 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 00766EB9 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00766EBD mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 00766EC0 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 00766EC4 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x2Cu;  // 00766EC7 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00766ECB push ecx
    c.edx = c.esp + 0x5Cu;  // 00766ECC lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00766ED0 push edx
    W32(c.esp + 0x3Cu, c.eax);  // 00766ED1 mov [esp+0x3C], eax
    CallAt(c, R32(0x92226Cu), 0x00766EDB);  // 00766ED5 call [0x0092226C]
    c.eax = R32(c.esp + 0x24u);  // 00766EDB mov eax, [esp+0x24]
    FstpF(c, c.esp + 0x20u);  // 00766EDF fstp [esp+0x20]
    c.ecx = R32(c.esp + 0x20u);  // 00766EE3 mov ecx, [esp+0x20]
    W32(c.esp + 0x2Cu, c.eax);  // 00766EE7 mov [esp+0x2C], eax
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00766EEB movss xmm0, dword ptr [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 00766EF1 add esp, 0x10
    W32(c.esp + 0x20u, c.ecx);  // 00766EF4 mov [esp+0x20], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x20u)) {  // 00766EFD jbe 0x00766F06
        c.eax = 0x1u;  // 00766EFF mov eax, 0x01
        goto loc_00766F08;  // 00766F04 jmp 0x00766F08
    }
    c.eax = 0u;  // 00766F06 xor eax, eax
loc_00766F08:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00766F08 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00766F13 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00766F17 jnp 0x00766F47
        c.ecx = R32(c.esp + 0x64u);  // 00766F19 mov ecx, [esp+0x64]
        c.eax = c.esi - 0x1u;  // 00766F1D lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 00766F22 jb 0x00766F39
            c.edx = c.esi + 0x3u;  // 00766F24 lea edx, [esi+0x03]
            Push(c, c.edx);  // 00766F27 push edx
            Push(c, c.esi);  // 00766F28 push esi
            c.ecx = c.esp + 0x64u;  // 00766F29 lea ecx, [esp+0x64]
            CallAt(c, 0x0045D480, 0x00766F32);  // 00766F2D call 0x0045D480
            c.ebp = R32(c.esp + 0x5Cu);  // 00766F32 mov ebp, [esp+0x5C]
            c.edi = c.ebx + c.ebp * 1;  // 00766F36 lea edi, [ebx+ebp*1]
        }
        c.eax = R32(c.edi);  // 00766F39 mov eax, [edi]
        c.ecx = R32(c.esp + 0x10u);  // 00766F3B mov ecx, [esp+0x10]
        W32(c.esp + 0x18u, c.eax);  // 00766F3F mov [esp+0x18], eax
        W32(c.esp + 0x14u, c.ecx);  // 00766F43 mov [esp+0x14], ecx
    }
    c.edi = R32(c.esp + 0x64u);  // 00766F47 mov edi, [esp+0x64]
    c.esi = c.esi + 1u;  // 00766F4B inc esi
    c.eax = 0u;  // 00766F4C xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 00766F4E add ebx, 0x04
    c.edx = c.esi - 0x1u;  // 00766F51 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 00766F56 setl al
    if (c.eax != 0) goto loc_00766E87;  // 00766F5B jnz 0x00766E87
    c.edi = Pop(c);  // 00766F61 pop edi
    c.ebx = Pop(c);  // 00766F62 pop ebx
loc_00766F63:
    ua = c.ebp;
    c.esi = R32(c.esp + 0x44u);  // 00766F65 mov esi, [esp+0x44]
    c.eax = R32(c.esp + 0x10u);  // 00766F69 mov eax, [esp+0x10]
    W32(c.esi, c.eax);  // 00766F6D mov [esi], eax
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 00766F6F mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != 0) {  // 00766F77 jz 0x00766F82
        Push(c, c.ebp);  // 00766F79 push ebp
        CallAt(c, 0x002F5E10, 0x00766F7F);  // 00766F7A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00766F7F add esp, 0x04
    }
    c.ebp = Pop(c);  // 00766F82 pop ebp
loc_00766F83:
    c.ecx = R32(c.esp + 0x30u);  // 00766F83 mov ecx, [esp+0x30]
    c.eax = c.esi;  // 00766F87 mov eax, esi
    c.esi = Pop(c);  // 00766F89 pop esi
    W32(c.fs_base, c.ecx);  // 00766F8A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x38u;  // 00766F91 add esp, 0x38
    return Ret(c);  // 00766F94 ret
}

// BroLvl_buchholz_PushAndSetSightFlags (00767270): calls DynArray_PushBack, the script interface's Ent_SetSightFlags, ScrThread_StartFunctor170, the script interface's GScr_SetGoalEntity
void BroLvl_buchholz_PushAndSetSightFlags(X86Context& c) {
    c.ecx = R32(0x922078u);  // 00767270 mov ecx, [0x00922078]
    Push(c, c.esi);  // 00767276 push esi
    c.eax = c.esp + 0xCu;  // 00767277 lea eax, [esp+0x0C]
    c.ecx = c.ecx + 0x91Cu;  // 0076727B add ecx, 0x91C
    Push(c, c.eax);  // 00767281 push eax
    CallAt(c, 0x00015B50, 0x00767287);  // 00767282 call 0x00015B50
    c.ecx = R32(0x922078u);  // 00767287 mov ecx, [0x00922078]
    c.esi = R32(c.esp + 0xCu);  // 0076728D mov esi, [esp+0x0C]
    Push(c, 0x0u);  // 00767291 push 0x00
    W32(c.ecx + 0x930u, c.esi);  // 00767293 mov [ecx+0x930], esi
    c.edx = R32(0x922078u);  // 00767299 mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x930u);  // 0076729F mov eax, [edx+0x930]
    Push(c, 0x1u);  // 007672A5 push 0x01
    Push(c, 0x1u);  // 007672A7 push 0x01
    Push(c, c.eax);  // 007672A9 push eax
    CallAt(c, R32(0x9223A0u), 0x007672B0);  // 007672AA call [0x009223A0]
    c.ecx = R32(0x922078u);  // 007672B0 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x930u);  // 007672B6 mov edx, [ecx+0x930]
    c.esp = c.esp + 0xCu;  // 007672BC add esp, 0x0C
    c.eax = c.esp;  // 007672BF mov eax, esp
    W32(c.eax, c.edx);  // 007672C1 mov [eax], edx
    Push(c, 0x7606F0u);  // 007672C3 push 0x7606F0
    c.eax = 0x32304Cu;  // 007672C8 mov eax, 0x32304C
    Push(c, c.eax);  // 007672CD push eax
    Push(c, c.ecx);  // 007672CE push ecx
    c.ecx = R32(0x922078u);  // 007672CF mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x930u);  // 007672D5 mov edx, [ecx+0x930]
    c.eax = c.esp;  // 007672DB mov eax, esp
    Push(c, 0x0u);  // 007672DD push 0x00
    Push(c, 0x0u);  // 007672DF push 0x00
    Push(c, 0x0u);  // 007672E1 push 0x00
    W32(c.eax, c.edx);  // 007672E3 mov [eax], edx
    CallAt(c, 0x0011A960, 0x007672EA);  // 007672E5 call 0x0011A960
    c.eax = R32(0x92208Cu);  // 007672EA mov eax, [0x0092208C]
    Push(c, c.eax);  // 007672EF push eax
    Push(c, c.esi);  // 007672F0 push esi
    CallAt(c, R32(0x92268Cu), 0x007672F7);  // 007672F1 call [0x0092268C]
    c.esp = c.esp + 0x24u;  // 007672F7 add esp, 0x24
    c.esi = Pop(c);  // 007672FA pop esi
    return Ret(c);  // 007672FB ret
}

// BroLvl_buchholz_SentientsInArray (00767300): calls the script interface's GScr_IsSentient, DynArray_Resize, the script interface's GScr_SetGoalEntity
void BroLvl_buchholz_SentientsInArray(X86Context& c) {
    Push(c, c.ebx);  // 00767300 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00767301 mov ebx, [esp+0x08]
    Push(c, c.ebx);  // 00767305 push ebx
    CallAt(c, R32(0x922220u), 0x0076730C);  // 00767306 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 0076730C add esp, 0x04
    if (c.eax == 0) goto loc_00767375;  // 00767311 jz 0x00767375
    c.eax = R32(0x922078u);  // 00767313 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 00767318 mov ecx, [eax+0x924]
    Push(c, c.esi);  // 0076731E push esi
    c.esi = 0u;  // 0076731F xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_00767374;  // 00767323 jle 0x00767374
    Push(c, c.edi);  // 00767325 push edi
    goto loc_00767330;  // 00767326 jmp 0x00767330
loc_00767330:
    c.edi = c.eax + 0x91Cu;  // 00767330 lea edi, [eax+0x91C]
    if (c.esi < R32(c.edi + 0x8u)) {  // 00767339 jnb 0x00767342
        c.eax = R32(c.edi);  // 0076733B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 0076733D lea eax, [eax+esi*4]
        goto loc_00767356;  // 00767340 jmp 0x00767356
    }
    c.eax = c.esi + 0x1u;  // 00767342 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00767345 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00767348 push ecx
    Push(c, c.eax);  // 00767349 push eax
    c.ecx = c.edi;  // 0076734A mov ecx, edi
    CallAt(c, 0x00015A90, 0x00767351);  // 0076734C call 0x00015A90
    c.edx = R32(c.edi);  // 00767351 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 00767353 lea eax, [edx+esi*4]
loc_00767356:
    c.eax = R32(c.eax);  // 00767356 mov eax, [eax]
    Push(c, c.ebx);  // 00767358 push ebx
    Push(c, c.eax);  // 00767359 push eax
    CallAt(c, R32(0x92268Cu), 0x00767360);  // 0076735A call [0x0092268C]
    c.eax = R32(0x922078u);  // 00767360 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 00767365 mov ecx, [eax+0x924]
    c.esp = c.esp + 0x8u;  // 0076736B add esp, 0x08
    c.esi = c.esi + 1u;  // 0076736E inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_00767330;  // 00767371 jl 0x00767330
    c.edi = Pop(c);  // 00767373 pop edi
loc_00767374:
    c.esi = Pop(c);  // 00767374 pop esi
loc_00767375:
    c.ebx = Pop(c);  // 00767375 pop ebx
    return Ret(c);  // 00767376 ret
}

// BroLvl_buchholz_SetGoalEntityLoopTail (00767328): calls DynArray_Resize, the script interface's GScr_SetGoalEntity
void BroLvl_buchholz_SetGoalEntityLoopTail(X86Context& c) {
    c.esp = c.esp;  // 00767328 lea esp, [esp]
loc_00767330:
    c.edi = c.eax + 0x91Cu;  // 00767330 lea edi, [eax+0x91C]
    if (c.esi < R32(c.edi + 0x8u)) {  // 00767339 jnb 0x00767342
        c.eax = R32(c.edi);  // 0076733B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 0076733D lea eax, [eax+esi*4]
        goto loc_00767356;  // 00767340 jmp 0x00767356
    }
    c.eax = c.esi + 0x1u;  // 00767342 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00767345 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00767348 push ecx
    Push(c, c.eax);  // 00767349 push eax
    c.ecx = c.edi;  // 0076734A mov ecx, edi
    CallAt(c, 0x00015A90, 0x00767351);  // 0076734C call 0x00015A90
    c.edx = R32(c.edi);  // 00767351 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 00767353 lea eax, [edx+esi*4]
loc_00767356:
    c.eax = R32(c.eax);  // 00767356 mov eax, [eax]
    Push(c, c.ebx);  // 00767358 push ebx
    Push(c, c.eax);  // 00767359 push eax
    CallAt(c, R32(0x92268Cu), 0x00767360);  // 0076735A call [0x0092268C]
    c.eax = R32(0x922078u);  // 00767360 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 00767365 mov ecx, [eax+0x924]
    c.esp = c.esp + 0x8u;  // 0076736B add esp, 0x08
    c.esi = c.esi + 1u;  // 0076736E inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_00767330;  // 00767371 jl 0x00767330
    c.edi = Pop(c);  // 00767373 pop edi
    c.esi = Pop(c);  // 00767374 pop esi
    c.ebx = Pop(c);  // 00767375 pop ebx
    return Ret(c);  // 00767376 ret
}

// BroLvl_buchholz_SetSightFlagsLoopB (00767380): calls DynArray_Resize, the script interface's Ent_SetSightFlags, the script interface's ScrSentient_SetFloat_18, ScrThread_StartFunctor170, the script interface's GScr_SetGoalPosFromNode
void BroLvl_buchholz_SetSightFlagsLoopB(X86Context& c) {
    Push(c, c.ecx);  // 00767380 push ecx
    c.eax = R32(0x922078u);  // 00767381 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 00767386 mov ecx, [eax+0x924]
    Push(c, c.ebx);  // 0076738C push ebx
    Push(c, c.ebp);  // 0076738D push ebp
    Push(c, c.esi);  // 0076738E push esi
    c.edx = 0u;  // 0076738F xor edx, edx
    Push(c, c.edi);  // 00767391 push edi
    c.edi = 0u;  // 00767392 xor edi, edi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 00767396 setnle dl
    c.ecx = c.edx;  // 00767399 mov ecx, edx
    if (c.ecx == 0) goto loc_00767435;  // 0076739D jz 0x00767435
    c.ebx = R32(c.esp + 0x1Cu);  // 007673A3 mov ebx, [esp+0x1C]
    c.ebp = 0x32304Cu;  // 007673A7 mov ebp, 0x32304C
    c.esp = c.esp;  // 007673AC lea esp, [esp]
loc_007673B0:
    c.esi = c.eax + 0x91Cu;  // 007673B0 lea esi, [eax+0x91C]
    if (c.edi < R32(c.esi + 0x8u)) {  // 007673B9 jnb 0x007673C2
        c.eax = R32(c.esi);  // 007673BB mov eax, [esi]
        c.eax = c.eax + c.edi * 4;  // 007673BD lea eax, [eax+edi*4]
        goto loc_007673D6;  // 007673C0 jmp 0x007673D6
    }
    c.eax = c.edi + 0x1u;  // 007673C2 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 007673C5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 007673C8 push ecx
    Push(c, c.eax);  // 007673C9 push eax
    c.ecx = c.esi;  // 007673CA mov ecx, esi
    CallAt(c, 0x00015A90, 0x007673D1);  // 007673CC call 0x00015A90
    c.edx = R32(c.esi);  // 007673D1 mov edx, [esi]
    c.eax = c.edx + c.edi * 4;  // 007673D3 lea eax, [edx+edi*4]
loc_007673D6:
    c.esi = R32(c.eax);  // 007673D6 mov esi, [eax]
    Push(c, 0x0u);  // 007673D8 push 0x00
    Push(c, 0x1u);  // 007673DA push 0x01
    Push(c, 0x1u);  // 007673DC push 0x01
    Push(c, c.esi);  // 007673DE push esi
    W32(c.esp + 0x20u, c.ebx);  // 007673DF mov [esp+0x20], ebx
    CallAt(c, R32(0x9223A0u), 0x007673E9);  // 007673E3 call [0x009223A0]
    Push(c, 0x3F800000u);  // 007673E9 push 0x3F800000
    Push(c, c.esi);  // 007673EE push esi
    CallAt(c, R32(0x922DF4u), 0x007673F5);  // 007673EF call [0x00922DF4]
    c.esp = c.esp + 0x14u;  // 007673F5 add esp, 0x14
    c.eax = c.esp;  // 007673F8 mov eax, esp
    Push(c, 0x7606F0u);  // 007673FA push 0x7606F0
    Push(c, c.ebp);  // 007673FF push ebp
    Push(c, c.ecx);  // 00767400 push ecx
    W32(c.eax, c.esi);  // 00767401 mov [eax], esi
    c.eax = c.esp;  // 00767403 mov eax, esp
    Push(c, 0x0u);  // 00767405 push 0x00
    Push(c, 0x0u);  // 00767407 push 0x00
    Push(c, 0x0u);  // 00767409 push 0x00
    W32(c.eax, c.esi);  // 0076740B mov [eax], esi
    CallAt(c, 0x0011A960, 0x00767412);  // 0076740D call 0x0011A960
    c.eax = c.esp + 0x2Cu;  // 00767412 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00767416 push eax
    Push(c, c.esi);  // 00767417 push esi
    CallAt(c, R32(0x922688u), 0x0076741E);  // 00767418 call [0x00922688]
    c.eax = R32(0x922078u);  // 0076741E mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 00767423 mov ecx, [eax+0x924]
    c.esp = c.esp + 0x24u;  // 00767429 add esp, 0x24
    c.edi = c.edi + 1u;  // 0076742C inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_007673B0;  // 0076742F jl 0x007673B0
loc_00767435:
    c.edi = Pop(c);  // 00767435 pop edi
    c.esi = Pop(c);  // 00767436 pop esi
    c.ebp = Pop(c);  // 00767437 pop ebp
    c.ebx = Pop(c);  // 00767438 pop ebx
    c.ecx = Pop(c);  // 00767439 pop ecx
    return Ret(c);  // 0076743A ret
}

// BroLvl_buchholz_FollowTankAiSettings (00767440): calls DynArray_Resize ("walkdist"), the script interface's ScrActor_SetFloat_7a4, DynArray_Resize ("grenadeawareness"), the script interface's ScrActor_SetFloat_130c; in an SEH frame, its script strings released
void BroLvl_buchholz_FollowTankAiSettings(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00767440 push 0xFFFFFFFF
    Push(c, 0x367F40u);  // 00767442 push 0x367F40
    c.eax = R32(c.fs_base);  // 00767447 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076744D push eax
    W32(c.fs_base, c.esp);  // 0076744E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00767455 sub esp, 0x08
    Push(c, c.ebx);  // 00767458 push ebx
    c.eax = R32(0x922078u);  // 00767459 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x924u);  // 0076745E mov eax, [eax+0x924]
    c.ebx = 0u;  // 00767464 xor ebx, ebx
    c.ecx = 0u;  // 00767466 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0076746A setnle cl
    W32(c.esp + 0x14u, c.ebx);  // 0076746D mov [esp+0x14], ebx
    c.eax = c.ecx;  // 00767471 mov eax, ecx
    if (c.eax == c.ebx) goto loc_0076756B;  // 00767475 jz 0x0076756B
    Push(c, c.ebp);  // 0076747B push ebp
    c.ebp = R32(c.esp + 0x28u);  // 0076747C mov ebp, [esp+0x28]
    Push(c, c.esi);  // 00767480 push esi
    Push(c, c.edi);  // 00767481 push edi
    c.esi = 0x1u;  // 00767482 mov esi, 0x01
    goto loc_00767490;  // 00767487 jmp 0x00767490
loc_00767490:
    c.edx = c.esp + 0x2Cu;  // 00767490 lea edx, [esp+0x2C]
    Push(c, 0x820894u);  // 00767494 push 0x820894
    Push(c, c.edx);  // 00767499 push edx
    CallAt(c, 0x0011D7C0, 0x0076749F);  // 0076749A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0076749F add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 007674A4 jz 0x007674EA
        c.edi = R32(0x922078u);  // 007674A6 mov edi, [0x00922078]
        c.ecx = R32(c.edi + 0x924u);  // 007674AC mov ecx, [edi+0x924]
        c.edi = c.edi + 0x91Cu;  // 007674B2 add edi, 0x91C
        c.eax = c.esi - 0x1u;  // 007674B8 lea eax, [esi-0x01]
        ua = c.eax; ub = c.ecx;
        c.xmm[0].f[0] = float(int32_t(c.ebp));  // 007674BD cvtsi2ss xmm0, ebp
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 007674C1 movss [esp+0x10], xmm0
        if (ua >= ub) {  // 007674C7 jb 0x007674D5
            c.ecx = c.esi + 0x3u;  // 007674C9 lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 007674CC push ecx
            Push(c, c.esi);  // 007674CD push esi
            c.ecx = c.edi;  // 007674CE mov ecx, edi
            CallAt(c, 0x00015A90, 0x007674D5);  // 007674D0 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 007674D5 mov eax, [edi]
        c.edx = R32(c.esp + 0x10u);  // 007674D7 mov edx, [esp+0x10]
        c.eax = c.eax + c.ebx;  // 007674DB add eax, ebx
        c.eax = R32(c.eax);  // 007674DD mov eax, [eax]
        Push(c, c.edx);  // 007674DF push edx
        Push(c, c.eax);  // 007674E0 push eax
        CallAt(c, R32(0x922CFCu), 0x007674E7);  // 007674E1 call [0x00922CFC]
        c.esp = c.esp + 0x8u;  // 007674E7 add esp, 0x08
    }
    c.ecx = c.esp + 0x2Cu;  // 007674EA lea ecx, [esp+0x2C]
    Push(c, 0x820880u);  // 007674EE push 0x820880
    Push(c, c.ecx);  // 007674F3 push ecx
    CallAt(c, 0x0011D7C0, 0x007674F9);  // 007674F4 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 007674F9 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 007674FE jz 0x00767545
        c.edi = R32(0x922078u);  // 00767500 mov edi, [0x00922078]
        c.eax = R32(c.edi + 0x924u);  // 00767506 mov eax, [edi+0x924]
        c.edi = c.edi + 0x91Cu;  // 0076750C add edi, 0x91C
        c.edx = c.esi - 0x1u;  // 00767512 lea edx, [esi-0x01]
        ua = c.edx; ub = c.eax;
        c.xmm[0].f[0] = float(int32_t(c.ebp));  // 00767517 cvtsi2ss xmm0, ebp
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0076751B movss [esp+0x14], xmm0
        if (ua >= ub) {  // 00767521 jb 0x0076752F
            c.eax = c.esi + 0x3u;  // 00767523 lea eax, [esi+0x03]
            Push(c, c.eax);  // 00767526 push eax
            Push(c, c.esi);  // 00767527 push esi
            c.ecx = c.edi;  // 00767528 mov ecx, edi
            CallAt(c, 0x00015A90, 0x0076752F);  // 0076752A call 0x00015A90
        }
        c.eax = R32(c.edi);  // 0076752F mov eax, [edi]
        c.ecx = R32(c.esp + 0x14u);  // 00767531 mov ecx, [esp+0x14]
        c.edx = R32(c.eax + c.ebx * 1);  // 00767535 mov edx, [eax+ebx*1]
        c.eax = c.eax + c.ebx;  // 00767538 add eax, ebx
        Push(c, c.ecx);  // 0076753A push ecx
        Push(c, c.edx);  // 0076753B push edx
        CallAt(c, R32(0x922D54u), 0x00767542);  // 0076753C call [0x00922D54]
        c.esp = c.esp + 0x8u;  // 00767542 add esp, 0x08
    }
    c.eax = R32(0x922078u);  // 00767545 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x924u);  // 0076754A mov eax, [eax+0x924]
    c.esi = c.esi + 1u;  // 00767550 inc esi
    c.edx = 0u;  // 00767551 xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 00767553 add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 00767556 lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0076755B setl dl
    c.eax = c.edx;  // 0076755E mov eax, edx
    if (c.eax != 0) goto loc_00767490;  // 00767562 jnz 0x00767490
    c.edi = Pop(c);  // 00767568 pop edi
    c.esi = Pop(c);  // 00767569 pop esi
    c.ebp = Pop(c);  // 0076756A pop ebp
loc_0076756B:
    c.ecx = c.esp + 0x20u;  // 0076756B lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0076756F mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076757C);  // 00767577 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0076757C mov ecx, [esp+0x0C]
    c.ebx = Pop(c);  // 00767580 pop ebx
    W32(c.fs_base, c.ecx);  // 00767581 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00767588 add esp, 0x14
    return Ret(c);  // 0076758B ret
}

// BroLvl_buchholz_WalkDistLoopTail (00767489): calls DynArray_Resize ("walkdist"), the script interface's ScrActor_SetFloat_7a4, DynArray_Resize ("grenadeawareness"), the script interface's ScrActor_SetFloat_130c; in an SEH frame, its script strings released
void BroLvl_buchholz_WalkDistLoopTail(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 00767489 lea esp, [esp]
loc_00767490:
    c.edx = c.esp + 0x2Cu;  // 00767490 lea edx, [esp+0x2C]
    Push(c, 0x820894u);  // 00767494 push 0x820894
    Push(c, c.edx);  // 00767499 push edx
    CallAt(c, 0x0011D7C0, 0x0076749F);  // 0076749A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0076749F add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 007674A4 jz 0x007674EA
        c.edi = R32(0x922078u);  // 007674A6 mov edi, [0x00922078]
        c.ecx = R32(c.edi + 0x924u);  // 007674AC mov ecx, [edi+0x924]
        c.edi = c.edi + 0x91Cu;  // 007674B2 add edi, 0x91C
        c.eax = c.esi - 0x1u;  // 007674B8 lea eax, [esi-0x01]
        ua = c.eax; ub = c.ecx;
        c.xmm[0].f[0] = float(int32_t(c.ebp));  // 007674BD cvtsi2ss xmm0, ebp
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 007674C1 movss [esp+0x10], xmm0
        if (ua >= ub) {  // 007674C7 jb 0x007674D5
            c.ecx = c.esi + 0x3u;  // 007674C9 lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 007674CC push ecx
            Push(c, c.esi);  // 007674CD push esi
            c.ecx = c.edi;  // 007674CE mov ecx, edi
            CallAt(c, 0x00015A90, 0x007674D5);  // 007674D0 call 0x00015A90
        }
        c.eax = R32(c.edi);  // 007674D5 mov eax, [edi]
        c.edx = R32(c.esp + 0x10u);  // 007674D7 mov edx, [esp+0x10]
        c.eax = c.eax + c.ebx;  // 007674DB add eax, ebx
        c.eax = R32(c.eax);  // 007674DD mov eax, [eax]
        Push(c, c.edx);  // 007674DF push edx
        Push(c, c.eax);  // 007674E0 push eax
        CallAt(c, R32(0x922CFCu), 0x007674E7);  // 007674E1 call [0x00922CFC]
        c.esp = c.esp + 0x8u;  // 007674E7 add esp, 0x08
    }
    c.ecx = c.esp + 0x2Cu;  // 007674EA lea ecx, [esp+0x2C]
    Push(c, 0x820880u);  // 007674EE push 0x820880
    Push(c, c.ecx);  // 007674F3 push ecx
    CallAt(c, 0x0011D7C0, 0x007674F9);  // 007674F4 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 007674F9 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 007674FE jz 0x00767545
        c.edi = R32(0x922078u);  // 00767500 mov edi, [0x00922078]
        c.eax = R32(c.edi + 0x924u);  // 00767506 mov eax, [edi+0x924]
        c.edi = c.edi + 0x91Cu;  // 0076750C add edi, 0x91C
        c.edx = c.esi - 0x1u;  // 00767512 lea edx, [esi-0x01]
        ua = c.edx; ub = c.eax;
        c.xmm[0].f[0] = float(int32_t(c.ebp));  // 00767517 cvtsi2ss xmm0, ebp
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0076751B movss [esp+0x14], xmm0
        if (ua >= ub) {  // 00767521 jb 0x0076752F
            c.eax = c.esi + 0x3u;  // 00767523 lea eax, [esi+0x03]
            Push(c, c.eax);  // 00767526 push eax
            Push(c, c.esi);  // 00767527 push esi
            c.ecx = c.edi;  // 00767528 mov ecx, edi
            CallAt(c, 0x00015A90, 0x0076752F);  // 0076752A call 0x00015A90
        }
        c.eax = R32(c.edi);  // 0076752F mov eax, [edi]
        c.ecx = R32(c.esp + 0x14u);  // 00767531 mov ecx, [esp+0x14]
        c.edx = R32(c.eax + c.ebx * 1);  // 00767535 mov edx, [eax+ebx*1]
        c.eax = c.eax + c.ebx;  // 00767538 add eax, ebx
        Push(c, c.ecx);  // 0076753A push ecx
        Push(c, c.edx);  // 0076753B push edx
        CallAt(c, R32(0x922D54u), 0x00767542);  // 0076753C call [0x00922D54]
        c.esp = c.esp + 0x8u;  // 00767542 add esp, 0x08
    }
    c.eax = R32(0x922078u);  // 00767545 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x924u);  // 0076754A mov eax, [eax+0x924]
    c.esi = c.esi + 1u;  // 00767550 inc esi
    c.edx = 0u;  // 00767551 xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 00767553 add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 00767556 lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0076755B setl dl
    c.eax = c.edx;  // 0076755E mov eax, edx
    if (c.eax != 0) goto loc_00767490;  // 00767562 jnz 0x00767490
    c.edi = Pop(c);  // 00767568 pop edi
    c.esi = Pop(c);  // 00767569 pop esi
    c.ebp = Pop(c);  // 0076756A pop ebp
    c.ecx = c.esp + 0x20u;  // 0076756B lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0076756F mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076757C);  // 00767577 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0076757C mov ecx, [esp+0x0C]
    c.ebx = Pop(c);  // 00767580 pop ebx
    W32(c.fs_base, c.ecx);  // 00767581 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00767588 add esp, 0x14
    return Ret(c);  // 0076758B ret
}

// BroLvl_buchholz_KellyToIgcNode (00767E00): calls 0x764EB0 ("ev1_igc_node_kelly"), the script interface's GScr_SetGoalPosFromNode, 0x764EB0 ("ev1_igc_node_bloomfield"), the script interface's GScr_SetGoalPosFromNode, 0x764EB0 ("ev1_igc_node_delaney"), the script interface's GScr_SetGoalPosFromNode, 0x764EB0 ("ev1_igc_node_smith"), the script interface's GScr_SetGoalPosFromNode, 0x764EB0 ("ev1_igc_node_soldier1"), the script interface's GScr_SetGoalPosFromNode
void BroLvl_buchholz_KellyToIgcNode(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00767E00 sub esp, 0x08
    Push(c, c.ecx);  // 00767E03 push ecx
    c.ecx = c.esp;  // 00767E04 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00767E06 mov [esp+0x04], esp
    Push(c, 0x8208FCu);  // 00767E0A push 0x8208FC
    CallAt(c, 0x0011EB50, 0x00767E14);  // 00767E0F call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 00767E14 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00767E18 push eax
    CallAt(c, 0x00764EB0, 0x00767E1E);  // 00767E19 call 0x00764EB0
    c.edx = R32(0x922078u);  // 00767E1E mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x868u);  // 00767E24 mov eax, [edx+0x868]
    c.ecx = c.esp + 0x8u;  // 00767E2A lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00767E2E push ecx
    Push(c, c.eax);  // 00767E2F push eax
    CallAt(c, R32(0x922688u), 0x00767E36);  // 00767E30 call [0x00922688]
    c.esp = c.esp + 0xCu;  // 00767E36 add esp, 0x0C
    c.ecx = c.esp;  // 00767E39 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00767E3B mov [esp+0x08], esp
    Push(c, 0x8208E4u);  // 00767E3F push 0x8208E4
    CallAt(c, 0x0011EB50, 0x00767E49);  // 00767E44 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 00767E49 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00767E4D push ecx
    CallAt(c, 0x00764EB0, 0x00767E53);  // 00767E4E call 0x00764EB0
    c.edx = R32(c.eax);  // 00767E53 mov edx, [eax]
    c.ecx = R32(0x922078u);  // 00767E55 mov ecx, [0x00922078]
    c.eax = c.esp + 0x8u;  // 00767E5B lea eax, [esp+0x08]
    W32(c.esp + 0x8u, c.edx);  // 00767E5F mov [esp+0x08], edx
    c.edx = R32(c.ecx + 0x874u);  // 00767E63 mov edx, [ecx+0x874]
    Push(c, c.eax);  // 00767E69 push eax
    Push(c, c.edx);  // 00767E6A push edx
    CallAt(c, R32(0x922688u), 0x00767E71);  // 00767E6B call [0x00922688]
    c.esp = c.esp + 0xCu;  // 00767E71 add esp, 0x0C
    c.ecx = c.esp;  // 00767E74 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00767E76 mov [esp+0x08], esp
    Push(c, 0x8208CCu);  // 00767E7A push 0x8208CC
    CallAt(c, 0x0011EB50, 0x00767E84);  // 00767E7F call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00767E84 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00767E88 push eax
    CallAt(c, 0x00764EB0, 0x00767E8E);  // 00767E89 call 0x00764EB0
    c.ecx = R32(c.eax);  // 00767E8E mov ecx, [eax]
    c.eax = R32(0x922078u);  // 00767E90 mov eax, [0x00922078]
    c.edx = c.esp + 0x8u;  // 00767E95 lea edx, [esp+0x08]
    W32(c.esp + 0x8u, c.ecx);  // 00767E99 mov [esp+0x08], ecx
    c.ecx = R32(c.eax + 0x870u);  // 00767E9D mov ecx, [eax+0x870]
    Push(c, c.edx);  // 00767EA3 push edx
    Push(c, c.ecx);  // 00767EA4 push ecx
    CallAt(c, R32(0x922688u), 0x00767EAB);  // 00767EA5 call [0x00922688]
    c.esp = c.esp + 0xCu;  // 00767EAB add esp, 0x0C
    c.ecx = c.esp;  // 00767EAE mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00767EB0 mov [esp+0x08], esp
    Push(c, 0x8208B8u);  // 00767EB4 push 0x8208B8
    CallAt(c, 0x0011EB50, 0x00767EBE);  // 00767EB9 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 00767EBE lea edx, [esp+0x08]
    Push(c, c.edx);  // 00767EC2 push edx
    CallAt(c, 0x00764EB0, 0x00767EC8);  // 00767EC3 call 0x00764EB0
    c.eax = R32(c.eax);  // 00767EC8 mov eax, [eax]
    c.edx = R32(0x922078u);  // 00767ECA mov edx, [0x00922078]
    c.ecx = c.esp + 0x8u;  // 00767ED0 lea ecx, [esp+0x08]
    W32(c.esp + 0x8u, c.eax);  // 00767ED4 mov [esp+0x08], eax
    c.eax = R32(c.edx + 0x8D0u);  // 00767ED8 mov eax, [edx+0x8D0]
    Push(c, c.ecx);  // 00767EDE push ecx
    Push(c, c.eax);  // 00767EDF push eax
    CallAt(c, R32(0x922688u), 0x00767EE6);  // 00767EE0 call [0x00922688]
    c.esp = c.esp + 0xCu;  // 00767EE6 add esp, 0x0C
    c.ecx = c.esp;  // 00767EE9 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00767EEB mov [esp+0x08], esp
    Push(c, 0x8208A0u);  // 00767EEF push 0x8208A0
    CallAt(c, 0x0011EB50, 0x00767EF9);  // 00767EF4 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 00767EF9 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00767EFD push ecx
    CallAt(c, 0x00764EB0, 0x00767F03);  // 00767EFE call 0x00764EB0
    c.edx = R32(c.eax);  // 00767F03 mov edx, [eax]
    c.ecx = R32(0x922078u);  // 00767F05 mov ecx, [0x00922078]
    c.eax = c.esp + 0x8u;  // 00767F0B lea eax, [esp+0x08]
    W32(c.esp + 0x8u, c.edx);  // 00767F0F mov [esp+0x08], edx
    c.edx = R32(c.ecx + 0x930u);  // 00767F13 mov edx, [ecx+0x930]
    Push(c, c.eax);  // 00767F19 push eax
    Push(c, c.edx);  // 00767F1A push edx
    CallAt(c, R32(0x922688u), 0x00767F21);  // 00767F1B call [0x00922688]
    c.esp = c.esp + 0x18u;  // 00767F21 add esp, 0x18
    return Ret(c);  // 00767F24 ret
}

// BroLvl_buchholz_SentientsSetSightFlags (007688A0): calls 0x767300, 0x7669E0; in an SEH frame, its script strings released
void BroLvl_buchholz_SentientsSetSightFlags(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007688A0 push 0xFFFFFFFF
    Push(c, 0x368060u);  // 007688A2 push 0x368060
    c.eax = R32(c.fs_base);  // 007688A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007688AD push eax
    W32(c.fs_base, c.esp);  // 007688AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 007688B5 push ecx
    Push(c, c.ecx);  // 007688B6 push ecx
    c.ecx = R32(0x92208Cu);  // 007688B7 mov ecx, [0x0092208C]
    c.eax = c.esp;  // 007688BD mov eax, esp
    W32(c.esp + 0x10u, 0x0u);  // 007688BF mov dword ptr [esp+0x10], 0x00
    W32(c.esp + 0x4u, c.esp);  // 007688C7 mov [esp+0x04], esp
    W32(c.eax, c.ecx);  // 007688CB mov [eax], ecx
    CallAt(c, 0x00767300, 0x007688D2);  // 007688CD call 0x00767300
    c.edx = c.esp + 0x1Cu;  // 007688D2 lea edx, [esp+0x1C]
    c.ecx = c.esp;  // 007688D6 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 007688D8 mov [esp+0x04], esp
    Push(c, c.edx);  // 007688DC push edx
    CallAt(c, 0x0011D5E0, 0x007688E2);  // 007688DD call 0x0011D5E0
    CallAt(c, 0x007669E0, 0x007688E7);  // 007688E2 call 0x007669E0
    c.esp = c.esp + 0x4u;  // 007688E7 add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 007688EA lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 007688EE mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007688FB);  // 007688F6 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 007688FB mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 007688FF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00768906 add esp, 0x10
    return Ret(c);  // 00768909 ret
}

// BroLvl_buchholz_SwapSherman2bModels (00768B90): calls BroLvl_buchholz_GetEntArrayCall_1 ("sherman2b"), the script interface's Ent_SwapModels
void BroLvl_buchholz_SwapSherman2bModels(X86Context& c) {
    Push(c, c.ecx);  // 00768B90 push ecx
    Push(c, c.ecx);  // 00768B91 push ecx
    c.ecx = c.esp;  // 00768B92 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00768B94 mov [esp+0x04], esp
    Push(c, 0x820A10u);  // 00768B98 push 0x820A10
    CallAt(c, 0x0011EB50, 0x00768BA2);  // 00768B9D call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 00768BA2 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00768BA6 push eax
    CallAt(c, 0x00764E40, 0x00768BAC);  // 00768BA7 call 0x00764E40
    c.ecx = R32(c.eax);  // 00768BAC mov ecx, [eax]
    c.edx = R32(0x922078u);  // 00768BAE mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x878u);  // 00768BB4 mov eax, [edx+0x878]
    Push(c, c.ecx);  // 00768BBA push ecx
    Push(c, c.eax);  // 00768BBB push eax
    CallAt(c, R32(0x9223B0u), 0x00768BC2);  // 00768BBC call [0x009223B0]
    c.esp = c.esp + 0x14u;  // 00768BC2 add esp, 0x14
    return Ret(c);  // 00768BC5 ret
}

// BroLvl_buchholz_NotifyBarnChain1 (00769140): calls the script interface's Scr_QueueNotify, 0x7669E0 ("ev3_barn_chain1")
void BroLvl_buchholz_NotifyBarnChain1(X86Context& c) {
    Push(c, c.ecx);  // 00769140 push ecx
    c.eax = R32(0x922078u);  // 00769141 mov eax, [0x00922078]
    if (c.eax != 0) {  // 00769148 jz 0x0076914F
        c.eax = c.eax + 0x4u;  // 0076914A add eax, 0x04
        goto loc_00769151;  // 0076914D jmp 0x00769151
    }
    c.eax = 0u;  // 0076914F xor eax, eax
loc_00769151:
    c.eax = R32(c.eax);  // 00769151 mov eax, [eax]
    Push(c, 0x4675ADu);  // 00769153 push 0x4675AD
    Push(c, c.eax);  // 00769158 push eax
    CallAt(c, R32(0x9221A4u), 0x0076915F);  // 00769159 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 0076915F add esp, 0x04
    c.ecx = c.esp;  // 00769162 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00769164 mov [esp+0x04], esp
    Push(c, 0x820ABCu);  // 00769168 push 0x820ABC
    CallAt(c, 0x0011EB50, 0x00769172);  // 0076916D call 0x0011EB50
    CallAt(c, 0x007669E0, 0x00769177);  // 00769172 call 0x007669E0
    c.esp = c.esp + 0x8u;  // 00769177 add esp, 0x08
    return Ret(c);  // 0076917A ret
}

// BroLvl_buchholz_NotifySpawnFinalWave (00769350): calls BroLvl_buchholz_GetEntArrayCall_1 ("ev4_spawn_final_wave"), the script interface's Scr_QueueNotify (notify hash 0xE2A210CF)
void BroLvl_buchholz_NotifySpawnFinalWave(X86Context& c) {
    Push(c, c.ecx);  // 00769350 push ecx
    Push(c, c.ecx);  // 00769351 push ecx
    c.ecx = c.esp;  // 00769352 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00769354 mov [esp+0x04], esp
    Push(c, 0x820AF0u);  // 00769358 push 0x820AF0
    CallAt(c, 0x0011EB50, 0x00769362);  // 0076935D call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 00769362 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00769366 push eax
    CallAt(c, 0x00764E40, 0x0076936C);  // 00769367 call 0x00764E40
    c.ecx = R32(c.esp + 0x8u);  // 0076936C mov ecx, [esp+0x08]
    Push(c, 0xE2A210CFu);  // 00769370 push 0xE2A210CF
    Push(c, c.ecx);  // 00769375 push ecx
    CallAt(c, R32(0x9221A4u), 0x0076937C);  // 00769376 call [0x009221A4]
    c.eax = R32(c.esp + 0x18u);  // 0076937C mov eax, [esp+0x18]
    W32(c.eax, 0x0u);  // 00769380 mov dword ptr [eax], 0x00
    c.esp = c.esp + 0x14u;  // 00769386 add esp, 0x14
    return Ret(c);  // 00769389 ret
}

// BroLvl_buchholz_OpenBarnDoorsForTank (00769390): calls BroLvl_buchholz_GetEntArrayCall_1 ("ev5_barn_door1_right"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_GetEntArrayCall_1 ("ev5_barn_door1_left"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_GetEntArrayCall_1 ("ev6_igc_player_lookat"), the script interface's GScr_PlaySound; in an SEH frame, its script strings released
void BroLvl_buchholz_OpenBarnDoorsForTank(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00769390 push 0xFFFFFFFF
    Push(c, 0x3680DAu);  // 00769392 push 0x3680DA
    c.eax = R32(c.fs_base);  // 00769397 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076939D push eax
    W32(c.fs_base, c.esp);  // 0076939E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 007693A5 sub esp, 0x10
    LoadSS(c, 0, R32(0x7F6198u));  // 007693A8 movss xmm0, dword ptr [0x007F6198]
    Push(c, c.ecx);  // 007693B0 push ecx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 007693B1 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 007693B7 movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp;  // 007693BF mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 007693C1 mov [esp+0x04], esp
    Push(c, 0x820B48u);  // 007693C5 push 0x820B48
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 007693CA movss [esp+0x0C], xmm0
    CallAt(c, 0x0011EB50, 0x007693D5);  // 007693D0 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 007693D5 lea eax, [esp+0x04]
    Push(c, c.eax);  // 007693D9 push eax
    CallAt(c, 0x00764E40, 0x007693DF);  // 007693DA call 0x00764E40
    Push(c, 0x1Cu);  // 007693DF push 0x1C
    CallAt(c, R32(0x922928u), 0x007693E7);  // 007693E1 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 007693E7 add esp, 0x0C
    if (c.eax != 0) {  // 007693EC jz 0x0076941C
        c.edx = R32(c.esp + 0x4u);  // 007693EE mov edx, [esp+0x04]
        W32(c.eax, 0x820560u);  // 007693F2 mov dword ptr [eax], 0x820560
        W32(c.eax + 0x4u, 0x764FA0u);  // 007693F8 mov dword ptr [eax+0x04], 0x764FA0
        c.ecx = R32(c.esp);  // 007693FF mov ecx, [esp]
        W32(c.eax + 0x8u, c.ecx);  // 00769402 mov [eax+0x08], ecx
        c.ecx = R32(c.esp + 0x8u);  // 00769405 mov ecx, [esp+0x08]
        W32(c.eax + 0xCu, 0xFFFFFFFFu);  // 00769409 mov dword ptr [eax+0x0C], 0xFFFFFFFF
        W32(c.eax + 0x10u, c.edx);  // 00769410 mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ecx);  // 00769413 mov [eax+0x14], ecx
        W8(c.eax + 0x18u, uint8_t(0x0u));  // 00769416 mov byte ptr [eax+0x18], 0x00
        goto loc_0076941E;  // 0076941A jmp 0x0076941E
    }
    c.eax = 0u;  // 0076941C xor eax, eax
loc_0076941E:
    c.edx = R32(c.esp);  // 0076941E mov edx, [esp]
    Push(c, 0x0u);  // 00769421 push 0x00
    Push(c, c.eax);  // 00769423 push eax
    Push(c, c.edx);  // 00769424 push edx
    Push(c, 0x0u);  // 00769425 push 0x00
    Push(c, 0x0u);  // 00769427 push 0x00
    Push(c, 0x0u);  // 00769429 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00769431);  // 0076942B call [0x0092216C]
    LoadSS(c, 0, R32(0x83EF3Cu));  // 00769431 movss xmm0, dword ptr [0x0083EF3C]
    c.esp = c.esp + 0x14u;  // 00769439 add esp, 0x14
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0076943C movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 00769442 movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp;  // 0076944A mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0076944C mov [esp+0x04], esp
    Push(c, 0x820B34u);  // 00769450 push 0x820B34
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00769455 movss [esp+0x10], xmm0
    CallAt(c, 0x0011EB50, 0x00769460);  // 0076945B call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 00769460 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00769464 push eax
    CallAt(c, 0x00764E40, 0x0076946A);  // 00769465 call 0x00764E40
    Push(c, 0x1Cu);  // 0076946A push 0x1C
    CallAt(c, R32(0x922928u), 0x00769472);  // 0076946C call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00769472 add esp, 0x0C
    if (c.eax != 0) {  // 00769477 jz 0x007694A7
        c.edx = R32(c.esp + 0x8u);  // 00769479 mov edx, [esp+0x08]
        W32(c.eax, 0x820560u);  // 0076947D mov dword ptr [eax], 0x820560
        W32(c.eax + 0x4u, 0x764FA0u);  // 00769483 mov dword ptr [eax+0x04], 0x764FA0
        c.ecx = R32(c.esp);  // 0076948A mov ecx, [esp]
        W32(c.eax + 0x8u, c.ecx);  // 0076948D mov [eax+0x08], ecx
        c.ecx = R32(c.esp + 0x4u);  // 00769490 mov ecx, [esp+0x04]
        W32(c.eax + 0xCu, 0x1u);  // 00769494 mov dword ptr [eax+0x0C], 0x01
        W32(c.eax + 0x10u, c.edx);  // 0076949B mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ecx);  // 0076949E mov [eax+0x14], ecx
        W8(c.eax + 0x18u, uint8_t(0x0u));  // 007694A1 mov byte ptr [eax+0x18], 0x00
        goto loc_007694A9;  // 007694A5 jmp 0x007694A9
    }
    c.eax = 0u;  // 007694A7 xor eax, eax
loc_007694A9:
    c.edx = R32(c.esp);  // 007694A9 mov edx, [esp]
    Push(c, 0x0u);  // 007694AC push 0x00
    Push(c, c.eax);  // 007694AE push eax
    Push(c, c.edx);  // 007694AF push edx
    Push(c, 0x0u);  // 007694B0 push 0x00
    Push(c, 0x0u);  // 007694B2 push 0x00
    Push(c, 0x0u);  // 007694B4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007694BC);  // 007694B6 call [0x0092216C]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x38u)));  // 007694BC mov al, byte ptr [esp+0x38]
    c.esp = c.esp + 0x18u;  // 007694C0 add esp, 0x18
    if ((c.eax & 0xFF) != 0) {  // 007694C5 jz 0x00769520
        Push(c, 0x820B20u);  // 007694C7 push 0x820B20
        c.ecx = c.esp + 0x24u;  // 007694CC lea ecx, [esp+0x24]
        CallAt(c, 0x0011EB50, 0x007694D5);  // 007694D0 call 0x0011EB50
        Push(c, c.ecx);  // 007694D5 push ecx
        c.ecx = c.esp;  // 007694D6 mov ecx, esp
        W32(c.esp + 0xCu, c.esp);  // 007694D8 mov [esp+0x0C], esp
        Push(c, 0x820B08u);  // 007694DC push 0x820B08
        W32(c.esp + 0x20u, 0x0u);  // 007694E1 mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x0011EB50, 0x007694EE);  // 007694E9 call 0x0011EB50
        c.eax = c.esp + 0x10u;  // 007694EE lea eax, [esp+0x10]
        Push(c, c.eax);  // 007694F2 push eax
        CallAt(c, 0x00764E40, 0x007694F8);  // 007694F3 call 0x00764E40
        c.eax = R32(c.eax);  // 007694F8 mov eax, [eax]
        Push(c, 0x0u);  // 007694FA push 0x00
        Push(c, 0x0u);  // 007694FC push 0x00
        Push(c, 0x0u);  // 007694FE push 0x00
        c.ecx = c.esp + 0x34u;  // 00769500 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 00769504 push ecx
        Push(c, c.eax);  // 00769505 push eax
        CallAt(c, R32(0x9221DCu), 0x0076950C);  // 00769506 call [0x009221DC]
        c.esp = c.esp + 0x1Cu;  // 0076950C add esp, 0x1C
        c.ecx = c.esp + 0x20u;  // 0076950F lea ecx, [esp+0x20]
        W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00769513 mov dword ptr [esp+0x18], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00769520);  // 0076951B call 0x0011D640
    }
    c.ecx = R32(c.esp + 0x10u);  // 00769520 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00769524 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0076952B add esp, 0x1C
    return Ret(c);  // 0076952E ret
}

// BroLvl_buchholz_Ev5BarnDoor2RightThread (007696E0): calls BroLvl_buchholz_GetEntArrayCall_1 ("ev5_barn_door2_right"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_buchholz_GetEntArrayCall_1 ("ev5_barn_door2_left"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread
void BroLvl_buchholz_Ev5BarnDoor2RightThread(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 007696E0 sub esp, 0x0C
    LoadSS(c, 0, R32(0x7F6198u));  // 007696E3 movss xmm0, dword ptr [0x007F6198]
    Push(c, c.ebx);  // 007696EB push ebx
    Push(c, c.ecx);  // 007696EC push ecx
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 007696ED movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 007696F3 movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp;  // 007696FB mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007696FD mov [esp+0x08], esp
    Push(c, 0x820BB4u);  // 00769701 push 0x820BB4
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00769706 movss [esp+0x10], xmm0
    CallAt(c, 0x0011EB50, 0x00769711);  // 0076970C call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00769711 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00769715 push eax
    CallAt(c, 0x00764E40, 0x0076971B);  // 00769716 call 0x00764E40
    Push(c, 0x1Cu);  // 0076971B push 0x1C
    CallAt(c, R32(0x922928u), 0x00769723);  // 0076971D call [0x00922928]
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x20u)));  // 00769723 mov bl, byte ptr [esp+0x20]
    c.esp = c.esp + 0xCu;  // 00769727 add esp, 0x0C
    if (c.eax != 0) {  // 0076972C jz 0x0076975C
        c.edx = R32(c.esp + 0x8u);  // 0076972E mov edx, [esp+0x08]
        W32(c.eax, 0x820560u);  // 00769732 mov dword ptr [eax], 0x820560
        W32(c.eax + 0x4u, 0x764FA0u);  // 00769738 mov dword ptr [eax+0x04], 0x764FA0
        c.ecx = R32(c.esp + 0x4u);  // 0076973F mov ecx, [esp+0x04]
        W32(c.eax + 0x8u, c.ecx);  // 00769743 mov [eax+0x08], ecx
        c.ecx = R32(c.esp + 0xCu);  // 00769746 mov ecx, [esp+0x0C]
        W32(c.eax + 0xCu, 0xFFFFFFFFu);  // 0076974A mov dword ptr [eax+0x0C], 0xFFFFFFFF
        W32(c.eax + 0x10u, c.edx);  // 00769751 mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ecx);  // 00769754 mov [eax+0x14], ecx
        W8(c.eax + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00769757 mov byte ptr [eax+0x18], bl
        goto loc_0076975E;  // 0076975A jmp 0x0076975E
    }
    c.eax = 0u;  // 0076975C xor eax, eax
loc_0076975E:
    c.edx = R32(c.esp + 0x4u);  // 0076975E mov edx, [esp+0x04]
    Push(c, 0x0u);  // 00769762 push 0x00
    Push(c, c.eax);  // 00769764 push eax
    Push(c, c.edx);  // 00769765 push edx
    Push(c, 0x0u);  // 00769766 push 0x00
    Push(c, 0x0u);  // 00769768 push 0x00
    Push(c, 0x0u);  // 0076976A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00769772);  // 0076976C call [0x0092216C]
    LoadSS(c, 0, R32(0x7F6198u));  // 00769772 movss xmm0, dword ptr [0x007F6198]
    c.esp = c.esp + 0x14u;  // 0076977A add esp, 0x14
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0076977D movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 00769783 movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp;  // 0076978B mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0076978D mov [esp+0x08], esp
    Push(c, 0x820BA0u);  // 00769791 push 0x820BA0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00769796 movss [esp+0x14], xmm0
    CallAt(c, 0x0011EB50, 0x007697A1);  // 0076979C call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 007697A1 lea eax, [esp+0x08]
    Push(c, c.eax);  // 007697A5 push eax
    CallAt(c, 0x00764E40, 0x007697AB);  // 007697A6 call 0x00764E40
    Push(c, 0x1Cu);  // 007697AB push 0x1C
    CallAt(c, R32(0x922928u), 0x007697B3);  // 007697AD call [0x00922928]
    c.esp = c.esp + 0xCu;  // 007697B3 add esp, 0x0C
    if (c.eax != 0) {  // 007697B8 jz 0x007697E8
        c.edx = R32(c.esp + 0xCu);  // 007697BA mov edx, [esp+0x0C]
        W32(c.eax, 0x820560u);  // 007697BE mov dword ptr [eax], 0x820560
        W32(c.eax + 0x4u, 0x764FA0u);  // 007697C4 mov dword ptr [eax+0x04], 0x764FA0
        c.ecx = R32(c.esp + 0x4u);  // 007697CB mov ecx, [esp+0x04]
        W32(c.eax + 0x8u, c.ecx);  // 007697CF mov [eax+0x08], ecx
        c.ecx = R32(c.esp + 0x8u);  // 007697D2 mov ecx, [esp+0x08]
        W32(c.eax + 0xCu, 0x1u);  // 007697D6 mov dword ptr [eax+0x0C], 0x01
        W32(c.eax + 0x10u, c.edx);  // 007697DD mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ecx);  // 007697E0 mov [eax+0x14], ecx
        W8(c.eax + 0x18u, uint8_t((c.ebx & 0xFF)));  // 007697E3 mov byte ptr [eax+0x18], bl
        goto loc_007697EA;  // 007697E6 jmp 0x007697EA
    }
    c.eax = 0u;  // 007697E8 xor eax, eax
loc_007697EA:
    c.edx = R32(c.esp + 0x4u);  // 007697EA mov edx, [esp+0x04]
    Push(c, 0x0u);  // 007697EE push 0x00
    Push(c, c.eax);  // 007697F0 push eax
    Push(c, c.edx);  // 007697F1 push edx
    Push(c, 0x0u);  // 007697F2 push 0x00
    Push(c, 0x0u);  // 007697F4 push 0x00
    Push(c, 0x0u);  // 007697F6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007697FE);  // 007697F8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007697FE add esp, 0x18
    c.ebx = Pop(c);  // 00769801 pop ebx
    c.esp = c.esp + 0xCu;  // 00769802 add esp, 0x0C
    return Ret(c);  // 00769805 ret
}

// BroLvl_buchholz_EndOnHasWeapon (00769A80): calls the script interface's Scr_EndOn, ScrField_hasweapon, BroScr_PutGunInHand, the script interface's ScrActor_SetFloat_82c, the script interface's ScrActor_SetInt_7e8, the script interface's ScrSentient_SetInt_30, the script interface's ScrEnt_SetHealth, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_GetString, the script interface's GScr_Unlink, ScrCall_ScrEnt_GetTarget, ScrCall_ScrEnt_GetTarget ("targetname"), the script interface's GScr_GetNode, 0x766BA0, BroScr_IsValidHandle, BroScr_GetNodeRadius, the script interface's ScrSentient_SetFloat_18 (3 times), the script interface's ScrEnt_GetOrigin, the script interface's GScr_SetGoalPos; sets to 1 the byte +0x44 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_EndOnHasWeapon(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00769A80 push 0xFFFFFFFF
    Push(c, 0x36810Eu);  // 00769A82 push 0x36810E
    c.eax = R32(c.fs_base);  // 00769A87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00769A8D push eax
    W32(c.fs_base, c.esp);  // 00769A8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00769A95 sub esp, 0x20
    Push(c, c.ebx);  // 00769A98 push ebx
    Push(c, c.esi);  // 00769A99 push esi
    c.esi = R32(c.esp + 0x38u);  // 00769A9A mov esi, [esp+0x38]
    Push(c, c.edi);  // 00769A9E push edi
    Push(c, 0x6730AE8u);  // 00769A9F push 0x6730AE8
    Push(c, c.esi);  // 00769AA4 push esi
    CallAt(c, R32(0x922188u), 0x00769AAB);  // 00769AA5 call [0x00922188]
    c.esp = c.esp + 0x4u;  // 00769AAB add esp, 0x04
    c.eax = c.esp;  // 00769AAE mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00769AB0 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 00769AB4 mov [eax], esi
    CallAt(c, 0x001951F0, 0x00769ABB);  // 00769AB6 call 0x001951F0
    W32(c.eax, 0x1u);  // 00769ABB mov dword ptr [eax], 0x01
    c.esp = c.esp + 0x4u;  // 00769AC1 add esp, 0x04
    c.eax = 0x7151174u;  // 00769AC4 mov eax, 0x7151174
    Push(c, c.eax);  // 00769AC9 push eax
    Push(c, c.ecx);  // 00769ACA push ecx
    c.eax = c.esp;  // 00769ACB mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00769ACD mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00769AD1 mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x00769AD8);  // 00769AD3 call 0x001AD3F0
    Push(c, 0x495BBA00u);  // 00769AD8 push 0x495BBA00
    Push(c, c.esi);  // 00769ADD push esi
    CallAt(c, R32(0x922C8Cu), 0x00769AE4);  // 00769ADE call [0x00922C8C]
    Push(c, 0x0u);  // 00769AE4 push 0x00
    Push(c, c.esi);  // 00769AE6 push esi
    CallAt(c, R32(0x922D14u), 0x00769AED);  // 00769AE7 call [0x00922D14]
    Push(c, 0x0u);  // 00769AED push 0x00
    Push(c, c.esi);  // 00769AEF push esi
    CallAt(c, R32(0x922E0Cu), 0x00769AF6);  // 00769AF0 call [0x00922E0C]
    Push(c, 0x19u);  // 00769AF6 push 0x19
    Push(c, c.esi);  // 00769AF8 push esi
    CallAt(c, R32(0x922B94u), 0x00769AFF);  // 00769AF9 call [0x00922B94]
    Push(c, c.esi);  // 00769AFF push esi
    CallAt(c, 0x0011DB20, 0x00769B05);  // 00769B00 call 0x0011DB20
    c.edi = c.eax;  // 00769B05 mov edi, eax
    c.esp = c.esp + 0x2Cu;  // 00769B07 add esp, 0x2C
    if (c.edi == 0) {  // 00769B0C jnz 0x00769B13
        c.edi = 0x922E94u;  // 00769B0E mov edi, 0x922E94
    }
    Push(c, 0x32BC4Bu);  // 00769B13 push 0x32BC4B
    c.ecx = c.edi;  // 00769B18 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00769B1F);  // 00769B1A call 0x0011DB70
    if (c.eax == 0) {  // 00769B21 jnz 0x00769B30
        Push(c, c.eax);  // 00769B23 push eax
        Push(c, 0x32BC4Bu);  // 00769B24 push 0x32BC4B
        c.ecx = c.edi;  // 00769B29 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00769B30);  // 00769B2B call 0x0011EA10
    }
    c.ecx = R32(0x922E84u);  // 00769B30 mov ecx, [0x00922E84]
    Push(c, 0x922E90u);  // 00769B36 push 0x922E90
    Push(c, c.esi);  // 00769B3B push esi
    W32(c.eax, c.ecx);  // 00769B3C mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x00769B43);  // 00769B3E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00769B43 add esp, 0x04
    if (c.eax == 0) {  // 00769B48 jnz 0x00769B4F
        c.eax = 0x922E94u;  // 00769B4A mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 00769B4F push 0x1B231515
    c.ecx = c.eax;  // 00769B54 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00769B5B);  // 00769B56 call 0x00458DA0
    c.ecx = c.eax;  // 00769B5B mov ecx, eax
    CallAt(c, 0x0011D600, 0x00769B62);  // 00769B5D call 0x0011D600
    Push(c, c.esi);  // 00769B62 push esi
    CallAt(c, R32(0x92250Cu), 0x00769B69);  // 00769B63 call [0x0092250C]
    c.esp = c.esp + 0x4u;  // 00769B69 add esp, 0x04
    c.edx = c.esp + 0xCu;  // 00769B6C lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00769B70 push edx
    c.ecx = c.esp + 0x40u;  // 00769B71 lea ecx, [esp+0x40]
    CallAt(c, 0x00119E50, 0x00769B7A);  // 00769B75 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0xCu;  // 00769B7D lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00769B81 setnz bl
    CallAt(c, 0x0011D640, 0x00769B89);  // 00769B84 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00769B8B jz 0x00769C74
        Push(c, 0x82DDA8u);  // 00769B91 push 0x82DDA8
        c.ecx = c.esp + 0x10u;  // 00769B96 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x00769B9F);  // 00769B9A call 0x0011EB50
        c.eax = c.esp + 0x10u;  // 00769B9F lea eax, [esp+0x10]
        Push(c, c.eax);  // 00769BA3 push eax
        c.ecx = c.esp + 0x40u;  // 00769BA4 lea ecx, [esp+0x40]
        W32(c.esp + 0x38u, 0x0u);  // 00769BA8 mov dword ptr [esp+0x38], 0x00
        CallAt(c, 0x00119E50, 0x00769BB5);  // 00769BB0 call 0x00119E50
        Push(c, 0x0u);  // 00769BB5 push 0x00
        Push(c, 0x0u);  // 00769BB7 push 0x00
        c.ecx = c.esp + 0x14u;  // 00769BB9 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00769BBD push ecx
        Push(c, c.eax);  // 00769BBE push eax
        W8(c.esp + 0x44u, uint8_t(0x1u));  // 00769BBF mov byte ptr [esp+0x44], 0x01
        CallAt(c, R32(0x9221CCu), 0x00769BCA);  // 00769BC4 call [0x009221CC]
        c.edi = c.eax;  // 00769BCA mov edi, eax
        c.esp = c.esp + 0x10u;  // 00769BCC add esp, 0x10
        if (c.edi == 0xFFFFFFFFu) {  // 00769BD2 jnz 0x00769BD6
            c.edi = 0u;  // 00769BD4 xor edi, edi
        }
        c.ecx = c.esp + 0x10u;  // 00769BD6 lea ecx, [esp+0x10]
        W8(c.esp + 0x34u, uint8_t(0x0u));  // 00769BDA mov byte ptr [esp+0x34], 0x00
        CallAt(c, 0x0011D640, 0x00769BE4);  // 00769BDF call 0x0011D640
        c.ecx = c.esp + 0xCu;  // 00769BE4 lea ecx, [esp+0x0C]
        W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00769BE8 mov dword ptr [esp+0x34], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00769BF5);  // 00769BF0 call 0x0011D640
        if (c.edi == 0) goto loc_00769CAF;  // 00769BF7 jz 0x00769CAF
        if (c.edi == 0xFFFFFFFFu) goto loc_00769CAF;  // 00769C00 jz 0x00769CAF
        Push(c, c.edi);  // 00769C06 push edi
        Push(c, c.ecx);  // 00769C07 push ecx
        c.eax = c.esp;  // 00769C08 mov eax, esp
        W32(c.esp + 0x44u, c.esp);  // 00769C0A mov [esp+0x44], esp
        W32(c.eax, c.esi);  // 00769C0E mov [eax], esi
        CallAt(c, 0x00766BA0, 0x00769C15);  // 00769C10 call 0x00766BA0
        c.edx = c.esp + 0x44u;  // 00769C15 lea edx, [esp+0x44]
        Push(c, c.edi);  // 00769C19 push edi
        Push(c, c.edx);  // 00769C1A push edx
        CallAt(c, 0x0018B200, 0x00769C20);  // 00769C1B call 0x0018B200
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00769C20 mov cl, byte ptr [eax]
        c.esp = c.esp + 0x10u;  // 00769C22 add esp, 0x10
        if ((c.ecx & 0xFF) != 0) {  // 00769C27 jz 0x00769C53
            c.eax = c.esp + 0x3Cu;  // 00769C29 lea eax, [esp+0x3C]
            Push(c, c.edi);  // 00769C2D push edi
            Push(c, c.eax);  // 00769C2E push eax
            CallAt(c, 0x0018B1E0, 0x00769C34);  // 00769C2F call 0x0018B1E0
            c.ecx = R32(c.eax);  // 00769C34 mov ecx, [eax]
            Push(c, c.ecx);  // 00769C36 push ecx
            Push(c, c.esi);  // 00769C37 push esi
            CallAt(c, R32(0x922DF4u), 0x00769C3E);  // 00769C38 call [0x00922DF4]
            c.esp = c.esp + 0x10u;  // 00769C3E add esp, 0x10
            c.ecx = R32(c.esp + 0x2Cu);  // 00769C41 mov ecx, [esp+0x2C]
            W32(c.fs_base, c.ecx);  // 00769C45 mov fs:[0x00000000], ecx
            c.edi = Pop(c);  // 00769C4C pop edi
            c.esi = Pop(c);  // 00769C4D pop esi
            c.ebx = Pop(c);  // 00769C4E pop ebx
            c.esp = c.esp + 0x2Cu;  // 00769C4F add esp, 0x2C
            return Ret(c);  // 00769C52 ret
        }
        Push(c, 0x43000000u);  // 00769C53 push 0x43000000
        Push(c, c.esi);  // 00769C58 push esi
        CallAt(c, R32(0x922DF4u), 0x00769C5F);  // 00769C59 call [0x00922DF4]
        c.esp = c.esp + 0x8u;  // 00769C5F add esp, 0x08
        c.ecx = R32(c.esp + 0x2Cu);  // 00769C62 mov ecx, [esp+0x2C]
        W32(c.fs_base, c.ecx);  // 00769C66 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 00769C6D pop edi
        c.esi = Pop(c);  // 00769C6E pop esi
        c.ebx = Pop(c);  // 00769C6F pop ebx
        c.esp = c.esp + 0x2Cu;  // 00769C70 add esp, 0x2C
        return Ret(c);  // 00769C73 ret
    }
    Push(c, 0x43800000u);  // 00769C74 push 0x43800000
    Push(c, c.esi);  // 00769C79 push esi
    CallAt(c, R32(0x922DF4u), 0x00769C80);  // 00769C7A call [0x00922DF4]
    c.edx = c.esp + 0x28u;  // 00769C80 lea edx, [esp+0x28]
    Push(c, c.esi);  // 00769C84 push esi
    Push(c, c.edx);  // 00769C85 push edx
    CallAt(c, R32(0x922B20u), 0x00769C8C);  // 00769C86 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00769C8C mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 00769C8E mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00769C92 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x24u;  // 00769C95 lea ecx, [esp+0x24]
    W32(c.esp + 0x28u, c.edx);  // 00769C99 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 00769C9D mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00769CA0 push ecx
    Push(c, c.esi);  // 00769CA1 push esi
    W32(c.esp + 0x34u, c.eax);  // 00769CA2 mov [esp+0x34], eax
    CallAt(c, R32(0x922684u), 0x00769CAC);  // 00769CA6 call [0x00922684]
    c.esp = c.esp + 0x18u;  // 00769CAC add esp, 0x18
loc_00769CAF:
    c.ecx = R32(c.esp + 0x2Cu);  // 00769CAF mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 00769CB3 pop edi
    c.esi = Pop(c);  // 00769CB4 pop esi
    W32(c.fs_base, c.ecx);  // 00769CB5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00769CBC pop ebx
    c.esp = c.esp + 0x2Cu;  // 00769CBD add esp, 0x2C
    return Ret(c);  // 00769CC0 ret
}

// BroLvl_buchholz_RandomHealth (0076A000): calls the script interface's Scr_RandomInt, the script interface's ScrEnt_SetHealth, Scr_StartThreadFunctor1; threads of BroScr_VehicleHealthThink
void BroLvl_buchholz_RandomHealth(X86Context& c) {
    Push(c, c.esi);  // 0076A000 push esi
    Push(c, 0x7D0u);  // 0076A001 push 0x7D0
    CallAt(c, R32(0x92222Cu), 0x0076A00C);  // 0076A006 call [0x0092222C]
    c.esi = R32(c.esp + 0xCu);  // 0076A00C mov esi, [esp+0x0C]
    c.eax = c.eax + 0x1F4u;  // 0076A010 add eax, 0x1F4
    Push(c, c.eax);  // 0076A015 push eax
    Push(c, c.esi);  // 0076A016 push esi
    CallAt(c, R32(0x922B94u), 0x0076A01D);  // 0076A017 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 0076A01D add esp, 0x08
    c.eax = c.esp;  // 0076A020 mov eax, esp
    Push(c, 0x14D0A0u);  // 0076A022 push 0x14D0A0
    Push(c, 0x0u);  // 0076A027 push 0x00
    Push(c, 0x0u);  // 0076A029 push 0x00
    Push(c, 0x0u);  // 0076A02B push 0x00
    Push(c, 0x0u);  // 0076A02D push 0x00
    W32(c.eax, c.esi);  // 0076A02F mov [eax], esi
    CallAt(c, 0x0011A910, 0x0076A036);  // 0076A031 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0076A036 add esp, 0x18
    c.esi = Pop(c);  // 0076A039 pop esi
    return Ret(c);  // 0076A03A ret
}

// Scr_StartThread_ent_BUCHHOLZ (0076A350): calls the script interface's GScr_GetDifficulty, Scr_HashScriptString, the script interface's ScrEnt_SetHealth, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroScr_VehicleHealthThink; in an SEH frame, its script strings released
void Scr_StartThread_ent_BUCHHOLZ(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0076A350 push 0xFFFFFFFF
    Push(c, 0x368176u);  // 0076A352 push 0x368176
    c.eax = R32(c.fs_base);  // 0076A357 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076A35D push eax
    W32(c.fs_base, c.esp);  // 0076A35E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0076A365 sub esp, 0x08
    Push(c, c.esi);  // 0076A368 push esi
    Push(c, 0x0u);  // 0076A369 push 0x00
    c.ecx = c.esp + 0x8u;  // 0076A36B lea ecx, [esp+0x08]
    CallAt(c, 0x0011D5D0, 0x0076A374);  // 0076A36F call 0x0011D5D0
    c.eax = c.esp + 0x4u;  // 0076A374 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0076A378 push eax
    W32(c.esp + 0x18u, 0x0u);  // 0076A379 mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x9223CCu), 0x0076A387);  // 0076A381 call [0x009223CC]
    c.ecx = c.esp + 0x8u;  // 0076A387 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0076A38B push ecx
    c.edx = c.esp + 0x10u;  // 0076A38C lea edx, [esp+0x10]
    Push(c, c.edx);  // 0076A390 push edx
    c.esi = 0xA410u;  // 0076A391 mov esi, 0xA410
    CallAt(c, 0x0011D8B0, 0x0076A39B);  // 0076A396 call 0x0011D8B0
    c.eax = R32(c.esp + 0x14u);  // 0076A39B mov eax, [esp+0x14]
    c.esp = c.esp + 0xCu;  // 0076A39F add esp, 0x0C
    if (c.eax == 0x330A19u) {  // 0076A3A7 jnz 0x0076A3B0
        c.esi = 0x9C40u;  // 0076A3A9 mov esi, 0x9C40
        goto loc_0076A3E6;  // 0076A3AE jmp 0x0076A3E6
    }
    if (c.eax == 0xDC63AACDu) {  // 0076A3B5 jnz 0x0076A3BE
        c.esi = 0x7530u;  // 0076A3B7 mov esi, 0x7530
        goto loc_0076A3E6;  // 0076A3BC jmp 0x0076A3E6
    }
    if (c.eax == 0x358A24u) {  // 0076A3C3 jnz 0x0076A3CC
        c.esi = 0x61A8u;  // 0076A3C5 mov esi, 0x61A8
        goto loc_0076A3E6;  // 0076A3CA jmp 0x0076A3E6
    }
    if (c.eax == 0xCB5u) {  // 0076A3D1 jnz 0x0076A3DA
        c.esi = 0x2710u;  // 0076A3D3 mov esi, 0x2710
        goto loc_0076A3E6;  // 0076A3D8 jmp 0x0076A3E6
    }
    if (c.eax != 0x3229D0u) goto loc_0076A3E6;  // 0076A3DF jnz 0x0076A3E6
    c.esi = 0xEA60u;  // 0076A3E1 mov esi, 0xEA60
loc_0076A3E6:
    Push(c, c.esi);  // 0076A3E6 push esi
    c.esi = R32(c.esp + 0x20u);  // 0076A3E7 mov esi, [esp+0x20]
    Push(c, c.esi);  // 0076A3EB push esi
    CallAt(c, R32(0x922B94u), 0x0076A3F2);  // 0076A3EC call [0x00922B94]
    Push(c, 0xCu);  // 0076A3F2 push 0x0C
    CallAt(c, R32(0x922928u), 0x0076A3FA);  // 0076A3F4 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0076A3FA add esp, 0x0C
    if (c.eax != 0) {  // 0076A3FF jz 0x0076A413
        W32(c.eax, 0x7F5BA0u);  // 0076A401 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x14D0A0u);  // 0076A407 mov dword ptr [eax+0x04], 0x14D0A0
        W32(c.eax + 0x8u, c.esi);  // 0076A40E mov [eax+0x08], esi
        goto loc_0076A415;  // 0076A411 jmp 0x0076A415
    }
    c.eax = 0u;  // 0076A413 xor eax, eax
loc_0076A415:
    Push(c, 0x0u);  // 0076A415 push 0x00
    Push(c, c.eax);  // 0076A417 push eax
    Push(c, c.esi);  // 0076A418 push esi
    Push(c, 0x0u);  // 0076A419 push 0x00
    Push(c, 0x0u);  // 0076A41B push 0x00
    Push(c, 0x0u);  // 0076A41D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0076A425);  // 0076A41F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0076A425 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 0076A428 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0076A42C mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076A439);  // 0076A434 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0076A439 mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 0076A43D pop esi
    W32(c.fs_base, c.ecx);  // 0076A43E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0076A445 add esp, 0x14
    return Ret(c);  // 0076A448 ret
}

// BroLvl_buchholz_Key4CED49F6Check (0076A620): calls ScrField_h4ced49f6_IsDefined, ScrField_Slot_4CED49F6 (2 times), DynArray_Resize, ScrField_Slot_4CED49F6, DynArray_Resize, ScrField_Slot_4CED49F6, DynArray_Resize
void BroLvl_buchholz_Key4CED49F6Check(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 0076A620 sub esp, 0x08
    Push(c, c.ebx);  // 0076A623 push ebx
    Push(c, c.ebp);  // 0076A624 push ebp
    Push(c, c.esi);  // 0076A625 push esi
    Push(c, c.edi);  // 0076A626 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 0076A627 mov edi, [esp+0x1C]
    Push(c, c.ecx);  // 0076A62B push ecx
    c.eax = c.esp;  // 0076A62C mov eax, esp
    W32(c.eax, c.edi);  // 0076A62E mov [eax], edi
    c.eax = c.esp + 0x17u;  // 0076A630 lea eax, [esp+0x17]
    Push(c, c.eax);  // 0076A634 push eax
    CallAt(c, 0x00146B30, 0x0076A63A);  // 0076A635 call 0x00146B30
    c.esp = c.esp + 0x8u;  // 0076A63A add esp, 0x08
    c.esi = 0u;  // 0076A63D xor esi, esi
    c.ebp = 0x2u;  // 0076A63F mov ebp, 0x02
loc_0076A644:
    Push(c, c.ecx);  // 0076A644 push ecx
    c.eax = c.esp;  // 0076A645 mov eax, esp
    W32(c.eax, c.edi);  // 0076A647 mov [eax], edi
    CallAt(c, 0x00146B00, 0x0076A64E);  // 0076A649 call 0x00146B00
    c.eax = R32(c.eax + 0x8u);  // 0076A64E mov eax, [eax+0x08]
    c.esp = c.esp + 0x4u;  // 0076A651 add esp, 0x04
    c.eax = c.eax - 1u;  // 0076A654 dec eax
    c.ecx = 0u;  // 0076A655 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0076A659 setl cl
    c.eax = c.ecx;  // 0076A65C mov eax, ecx
    Push(c, c.ecx);  // 0076A65E push ecx
    ua = c.eax;
    c.eax = c.esp;  // 0076A661 mov eax, esp
    W32(c.eax, c.edi);  // 0076A663 mov [eax], edi
    if (ua != 0) {  // 0076A665 jz 0x0076A6D8
        CallAt(c, 0x00146B00, 0x0076A66C);  // 0076A667 call 0x00146B00
        c.ebx = c.eax;  // 0076A66C mov ebx, eax
        c.ecx = R32(c.ebx + 0x8u);  // 0076A66E mov ecx, [ebx+0x08]
        c.eax = c.ebp - 0x1u;  // 0076A671 lea eax, [ebp-0x01]
        c.esp = c.esp + 0x4u;  // 0076A674 add esp, 0x04
        if (c.eax >= c.ecx) {  // 0076A679 jb 0x0076A687
            c.ecx = c.ebp + 0x3u;  // 0076A67B lea ecx, [ebp+0x03]
            Push(c, c.ecx);  // 0076A67E push ecx
            Push(c, c.ebp);  // 0076A67F push ebp
            c.ecx = c.ebx;  // 0076A680 mov ecx, ebx
            CallAt(c, 0x00015A90, 0x0076A687);  // 0076A682 call 0x00015A90
        }
        c.edx = R32(c.ebx);  // 0076A687 mov edx, [ebx]
        c.edi = c.esi * 4;  // 0076A689 lea edi, [esi*4]
        c.eax = c.edx + c.edi * 1 + 0x4u;  // 0076A690 lea eax, [edx+edi*1+0x04]
        Push(c, c.ecx);  // 0076A694 push ecx
        c.ecx = R32(c.esp + 0x20u);  // 0076A695 mov ecx, [esp+0x20]
        W32(c.esp + 0x18u, c.eax);  // 0076A699 mov [esp+0x18], eax
        c.eax = c.esp;  // 0076A69D mov eax, esp
        W32(c.eax, c.ecx);  // 0076A69F mov [eax], ecx
        CallAt(c, 0x00146B00, 0x0076A6A6);  // 0076A6A1 call 0x00146B00
        c.ebx = c.eax;  // 0076A6A6 mov ebx, eax
        c.eax = R32(c.ebx + 0x8u);  // 0076A6A8 mov eax, [ebx+0x08]
        c.esp = c.esp + 0x4u;  // 0076A6AB add esp, 0x04
        if (c.esi >= c.eax) {  // 0076A6B0 jb 0x0076A6C1
            c.edx = c.ebp + 0x2u;  // 0076A6B2 lea edx, [ebp+0x02]
            Push(c, c.edx);  // 0076A6B5 push edx
            c.eax = c.ebp - 0x1u;  // 0076A6B6 lea eax, [ebp-0x01]
            Push(c, c.eax);  // 0076A6B9 push eax
            c.ecx = c.ebx;  // 0076A6BA mov ecx, ebx
            CallAt(c, 0x00015A90, 0x0076A6C1);  // 0076A6BC call 0x00015A90
        }
        c.eax = R32(c.ebx);  // 0076A6C1 mov eax, [ebx]
        c.ecx = R32(c.esp + 0x14u);  // 0076A6C3 mov ecx, [esp+0x14]
        c.edx = R32(c.ecx);  // 0076A6C7 mov edx, [ecx]
        c.eax = c.eax + c.edi;  // 0076A6C9 add eax, edi
        c.edi = R32(c.esp + 0x1Cu);  // 0076A6CB mov edi, [esp+0x1C]
        c.esi = c.esi + 1u;  // 0076A6CF inc esi
        W32(c.eax, c.edx);  // 0076A6D0 mov [eax], edx
        c.ebp = c.ebp + 1u;  // 0076A6D2 inc ebp
        goto loc_0076A644;  // 0076A6D3 jmp 0x0076A644
    }
    CallAt(c, 0x00146B00, 0x0076A6DD);  // 0076A6D8 call 0x00146B00
    c.edi = c.eax;  // 0076A6DD mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 0076A6DF mov eax, [edi+0x08]
    c.esp = c.esp + 0x4u;  // 0076A6E2 add esp, 0x04
    if (c.esi < c.eax) {  // 0076A6E7 jnb 0x0076A6FE
        c.eax = R32(c.edi);  // 0076A6E9 mov eax, [edi]
        c.ecx = R32(0x922E84u);  // 0076A6EB mov ecx, [0x00922E84]
        c.eax = c.eax + c.esi * 4;  // 0076A6F1 lea eax, [eax+esi*4]
        W32(c.eax, c.ecx);  // 0076A6F4 mov [eax], ecx
        c.edi = Pop(c);  // 0076A6F6 pop edi
        c.esi = Pop(c);  // 0076A6F7 pop esi
        c.ebp = Pop(c);  // 0076A6F8 pop ebp
        c.ebx = Pop(c);  // 0076A6F9 pop ebx
        c.esp = c.esp + 0x8u;  // 0076A6FA add esp, 0x08
        return Ret(c);  // 0076A6FD ret
    }
    c.edx = c.esi + 0x4u;  // 0076A6FE lea edx, [esi+0x04]
    Push(c, c.edx);  // 0076A701 push edx
    c.eax = c.esi + 0x1u;  // 0076A702 lea eax, [esi+0x01]
    Push(c, c.eax);  // 0076A705 push eax
    c.ecx = c.edi;  // 0076A706 mov ecx, edi
    CallAt(c, 0x00015A90, 0x0076A70D);  // 0076A708 call 0x00015A90
    c.ecx = R32(c.edi);  // 0076A70D mov ecx, [edi]
    c.edx = R32(0x922E84u);  // 0076A70F mov edx, [0x00922E84]
    c.edi = Pop(c);  // 0076A715 pop edi
    c.eax = c.ecx + c.esi * 4;  // 0076A716 lea eax, [ecx+esi*4]
    c.esi = Pop(c);  // 0076A719 pop esi
    c.ebp = Pop(c);  // 0076A71A pop ebp
    W32(c.eax, c.edx);  // 0076A71B mov [eax], edx
    c.ebx = Pop(c);  // 0076A71D pop ebx
    c.esp = c.esp + 0x8u;  // 0076A71E add esp, 0x08
    return Ret(c);  // 0076A721 ret
}

// BroLvl_buchholz_ValidEntsLoop (0076A730): calls DynArray_Resize (3 times)
void BroLvl_buchholz_ValidEntsLoop(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0076A730 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0076A731 mov ebx, [esp+0x0C]
    Push(c, c.esi);  // 0076A735 push esi
    c.esi = R32(c.esp + 0xCu);  // 0076A736 mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0x4u);  // 0076A73A mov eax, [esi+0x04]
    ua = c.eax;
    Push(c, c.edi);  // 0076A73F push edi
    if (ua == 0) goto loc_0076A776;  // 0076A740 jz 0x0076A776
    c.eax = R32(c.esi + 0x8u);  // 0076A742 mov eax, [esi+0x08]
    c.edi = 0u;  // 0076A745 xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_0076A776;  // 0076A749 jle 0x0076A776
loc_0076A74D:
    if (c.edi >= c.eax) goto loc_0076A756;  // 0076A74B cmp edi, eax (also the cmp at 0076A772 on the way back); 0076A74D jnb 0x0076A756
    c.eax = R32(c.esi);  // 0076A74F mov eax, [esi]
    c.eax = c.eax + c.edi * 4;  // 0076A751 lea eax, [eax+edi*4]
    goto loc_0076A76A;  // 0076A754 jmp 0x0076A76A
loc_0076A756:
    c.eax = c.edi + 0x1u;  // 0076A756 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 0076A759 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0076A75C push ecx
    Push(c, c.eax);  // 0076A75D push eax
    c.ecx = c.esi;  // 0076A75E mov ecx, esi
    CallAt(c, 0x00015A90, 0x0076A765);  // 0076A760 call 0x00015A90
    c.edx = R32(c.esi);  // 0076A765 mov edx, [esi]
    c.eax = c.edx + c.edi * 4;  // 0076A767 lea eax, [edx+edi*4]
loc_0076A76A:
    if (R32(c.eax) == c.ebx) goto loc_0076A7BB;  // 0076A76C jz 0x0076A7BB
    c.eax = R32(c.esi + 0x8u);  // 0076A76E mov eax, [esi+0x08]
    c.edi = c.edi + 1u;  // 0076A771 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_0076A74D;  // 0076A774 jl 0x0076A74D
loc_0076A776:
    c.edi = R32(c.esi + 0x8u);  // 0076A776 mov edi, [esi+0x08]
    if (c.edi != 0x1u) goto loc_0076A7A0;  // 0076A77C jnz 0x0076A7A0
    if (int32_t(c.edi) == 0) {  // 0076A780 jnbe 0x0076A78C
        Push(c, 0x4u);  // 0076A782 push 0x04
        Push(c, c.edi);  // 0076A784 push edi
        c.ecx = c.esi;  // 0076A785 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0076A78C);  // 0076A787 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0076A78C mov eax, [esi]
    c.eax = R32(c.eax);  // 0076A78E mov eax, [eax]
    Push(c, c.eax);  // 0076A790 push eax
    CallAt(c, R32(0x922214u), 0x0076A797);  // 0076A791 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0076A797 add esp, 0x04
    if (c.eax != 0) goto loc_0076A7A0;  // 0076A79C jnz 0x0076A7A0
    c.edi = 0u;  // 0076A79E xor edi, edi
loc_0076A7A0:
    if (c.edi >= R32(c.esi + 0x8u)) {  // 0076A7A3 jb 0x0076A7B4
        c.edx = c.edi + 0x4u;  // 0076A7A5 lea edx, [edi+0x04]
        Push(c, c.edx);  // 0076A7A8 push edx
        c.eax = c.edi + 0x1u;  // 0076A7A9 lea eax, [edi+0x01]
        Push(c, c.eax);  // 0076A7AC push eax
        c.ecx = c.esi;  // 0076A7AD mov ecx, esi
        CallAt(c, 0x00015A90, 0x0076A7B4);  // 0076A7AF call 0x00015A90
    }
    c.ecx = R32(c.esi);  // 0076A7B4 mov ecx, [esi]
    c.eax = c.ecx + c.edi * 4;  // 0076A7B6 lea eax, [ecx+edi*4]
    W32(c.eax, c.ebx);  // 0076A7B9 mov [eax], ebx
loc_0076A7BB:
    c.edi = Pop(c);  // 0076A7BB pop edi
    c.esi = Pop(c);  // 0076A7BC pop esi
    c.ebx = Pop(c);  // 0076A7BD pop ebx
    return Ret(c);  // 0076A7BE ret
}

// BroLvl_buchholz_ValidEntsFree (0076A7C0): calls DynArray_Resize (6 times), Scr_Free; in an SEH frame, its script strings released
void BroLvl_buchholz_ValidEntsFree(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0076A7C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0076A7C6 push 0xFFFFFFFF
    Push(c, 0x3681AAu);  // 0076A7C8 push 0x3681AA
    Push(c, c.eax);  // 0076A7CD push eax
    W32(c.fs_base, c.esp);  // 0076A7CE mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 0076A7D5 push ebx
    Push(c, c.ebp);  // 0076A7D6 push ebp
    Push(c, c.esi);  // 0076A7D7 push esi
    Push(c, c.edi);  // 0076A7D8 push edi
    c.ebx = R32(c.esp + 0x20u);  // 0076A7D9 mov ebx, [esp+0x20]
    c.eax = R32(c.ebx + 0x8u);  // 0076A7DD mov eax, [ebx+0x08]
    c.edi = 0u;  // 0076A7E0 xor edi, edi
    c.ecx = 0u;  // 0076A7E2 xor ecx, ecx
    ua = c.eax; ub = 0x1u;
    W32(c.esp + 0x18u, 0x0u);  // 0076A7E7 mov dword ptr [esp+0x18], 0x00
    if (int32_t(ua) <= int32_t(ub)) goto loc_0076A88E;  // 0076A7EF jle 0x0076A88E
    c.esi = 0u;  // 0076A7F5 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0076A7F9 setnle cl
    if (c.ecx == 0) goto loc_0076A856;  // 0076A7FE jz 0x0076A856
loc_0076A800:
    if (c.esi == 0) goto loc_0076A847;  // 0076A802 jz 0x0076A847
    if (c.esi < c.eax) {  // 0076A806 jnb 0x0076A80F
        c.eax = R32(c.ebx);  // 0076A808 mov eax, [ebx]
        c.ebp = c.eax + c.esi * 4;  // 0076A80A lea ebp, [eax+esi*4]
        goto loc_0076A823;  // 0076A80D jmp 0x0076A823
    }
    c.eax = c.esi + 0x1u;  // 0076A80F lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0076A812 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0076A815 push ecx
    Push(c, c.eax);  // 0076A816 push eax
    c.ecx = c.ebx;  // 0076A817 mov ecx, ebx
    CallAt(c, 0x00015A90, 0x0076A81E);  // 0076A819 call 0x00015A90
    c.edx = R32(c.ebx);  // 0076A81E mov edx, [ebx]
    c.ebp = c.edx + c.esi * 4;  // 0076A820 lea ebp, [edx+esi*4]
loc_0076A823:
    if (c.edi >= R32(c.esp + 0x30u)) {  // 0076A827 jb 0x0076A83A
        c.ecx = c.edi + 0x4u;  // 0076A829 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 0076A82C push ecx
        c.edx = c.edi + 0x1u;  // 0076A82D lea edx, [edi+0x01]
        Push(c, c.edx);  // 0076A830 push edx
        c.ecx = c.esp + 0x30u;  // 0076A831 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0076A83A);  // 0076A835 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x28u);  // 0076A83A mov eax, [esp+0x28]
    c.ecx = R32(c.ebp);  // 0076A83E mov ecx, [ebp]
    c.eax = c.eax + c.edi * 4;  // 0076A841 lea eax, [eax+edi*4]
    W32(c.eax, c.ecx);  // 0076A844 mov [eax], ecx
    c.edi = c.edi + 1u;  // 0076A846 inc edi
loc_0076A847:
    c.eax = R32(c.ebx + 0x8u);  // 0076A847 mov eax, [ebx+0x08]
    c.esi = c.esi + 1u;  // 0076A84A inc esi
    c.ecx = 0u;  // 0076A84B xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0076A84F setl cl
    if (c.ecx != 0) goto loc_0076A800;  // 0076A854 jnz 0x0076A800
loc_0076A856:
    c.eax = R32(c.ebx + 0x8u);  // 0076A856 mov eax, [ebx+0x08]
    if (int32_t(c.eax) == 0) {  // 0076A85B jnbe 0x0076A868
        Push(c, 0x4u);  // 0076A85D push 0x04
        Push(c, 0x1u);  // 0076A85F push 0x01
        c.ecx = c.ebx;  // 0076A861 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0076A868);  // 0076A863 call 0x00015A90
    }
    ua = c.edi; ub = R32(c.esp + 0x30u);
    c.ebx = R32(c.ebx);  // 0076A86C mov ebx, [ebx]
    if (ua >= ub) {  // 0076A86E jb 0x0076A881
        c.eax = c.edi + 0x4u;  // 0076A870 lea eax, [edi+0x04]
        Push(c, c.eax);  // 0076A873 push eax
        c.ecx = c.edi + 0x1u;  // 0076A874 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 0076A877 push ecx
        c.ecx = c.esp + 0x30u;  // 0076A878 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0076A881);  // 0076A87C call 0x00015A90
    }
    c.edx = R32(c.esp + 0x28u);  // 0076A881 mov edx, [esp+0x28]
    c.eax = R32(c.ebx);  // 0076A885 mov eax, [ebx]
    c.edi = c.edx + c.edi * 4;  // 0076A887 lea edi, [edx+edi*4]
    W32(c.edi, c.eax);  // 0076A88A mov [edi], eax
    goto loc_0076A8FB;  // 0076A88C jmp 0x0076A8FB
loc_0076A88E:
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0076A890 setnle cl
    if (c.ecx == 0) goto loc_0076A8FB;  // 0076A895 jz 0x0076A8FB
    c.ebp = 0u;  // 0076A897 xor ebp, ebp
    c.esi = 0x1u;  // 0076A899 mov esi, 0x01
    c.edi = c.edi;  // 0076A89E mov edi, edi
loc_0076A8A0:
    c.ecx = c.esi - 0x1u;  // 0076A8A0 lea ecx, [esi-0x01]
    if (c.ecx >= c.eax) {  // 0076A8A5 jb 0x0076A8B3
        c.ecx = c.esi + 0x3u;  // 0076A8A7 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0076A8AA push ecx
        Push(c, c.esi);  // 0076A8AB push esi
        c.ecx = c.ebx;  // 0076A8AC mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0076A8B3);  // 0076A8AE call 0x00015A90
    }
    c.edi = R32(c.ebx);  // 0076A8B3 mov edi, [ebx]
    c.ecx = R32(c.esp + 0x30u);  // 0076A8B5 mov ecx, [esp+0x30]
    c.eax = c.esi - 0x1u;  // 0076A8B9 lea eax, [esi-0x01]
    c.edi = c.edi + c.ebp;  // 0076A8BC add edi, ebp
    if (c.eax < c.ecx) {  // 0076A8C0 jnb 0x0076A8CB
        c.edx = R32(c.esp + 0x28u);  // 0076A8C2 mov edx, [esp+0x28]
        c.eax = c.edx + c.ebp * 1;  // 0076A8C6 lea eax, [edx+ebp*1]
        goto loc_0076A8E0;  // 0076A8C9 jmp 0x0076A8E0
    }
    c.eax = c.esi + 0x3u;  // 0076A8CB lea eax, [esi+0x03]
    Push(c, c.eax);  // 0076A8CE push eax
    Push(c, c.esi);  // 0076A8CF push esi
    c.ecx = c.esp + 0x30u;  // 0076A8D0 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0076A8D9);  // 0076A8D4 call 0x00015A90
    c.ecx = R32(c.esp + 0x28u);  // 0076A8D9 mov ecx, [esp+0x28]
    c.eax = c.ecx + c.ebp * 1;  // 0076A8DD lea eax, [ecx+ebp*1]
loc_0076A8E0:
    c.edx = R32(c.edi);  // 0076A8E0 mov edx, [edi]
    c.esi = c.esi + 1u;  // 0076A8E2 inc esi
    W32(c.eax, c.edx);  // 0076A8E3 mov [eax], edx
    c.eax = R32(c.ebx + 0x8u);  // 0076A8E5 mov eax, [ebx+0x08]
    c.edx = 0u;  // 0076A8E8 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 0076A8EA lea ecx, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 0076A8ED add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0076A8F2 setl dl
    c.ecx = c.edx;  // 0076A8F5 mov ecx, edx
    if (c.ecx != 0) goto loc_0076A8A0;  // 0076A8F9 jnz 0x0076A8A0
loc_0076A8FB:
    c.eax = R32(c.esp + 0x28u);  // 0076A8FB mov eax, [esp+0x28]
    ua = c.eax;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0076A901 mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 0076A909 jz 0x0076A914
        Push(c, c.eax);  // 0076A90B push eax
        CallAt(c, 0x002F5E10, 0x0076A911);  // 0076A90C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0076A911 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0076A914 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0076A918 pop edi
    c.esi = Pop(c);  // 0076A919 pop esi
    c.ebp = Pop(c);  // 0076A91A pop ebp
    W32(c.fs_base, c.ecx);  // 0076A91B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0076A922 pop ebx
    c.esp = c.esp + 0xCu;  // 0076A923 add esp, 0x0C
    return Ret(c);  // 0076A926 ret
}

// BroLvl_buchholz_AllowedStancesLoopA (0076A930): calls DynArray_Resize, the script interface's Actor_SetAllowedStances
void BroLvl_buchholz_AllowedStancesLoopA(X86Context& c) {
    c.eax = R32(0x922078u);  // 0076A930 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 0076A935 mov ecx, [eax+0x924]
    Push(c, c.esi);  // 0076A93B push esi
    c.esi = 0u;  // 0076A93C xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_0076A997;  // 0076A940 jle 0x0076A997
    Push(c, c.ebx);  // 0076A942 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0076A943 mov ebx, [esp+0x0C]
    Push(c, c.edi);  // 0076A947 push edi
    goto loc_0076A950;  // 0076A948 jmp 0x0076A950
loc_0076A950:
    c.edi = c.eax + 0x91Cu;  // 0076A950 lea edi, [eax+0x91C]
    if (c.esi < R32(c.edi + 0x8u)) {  // 0076A959 jnb 0x0076A962
        c.eax = R32(c.edi);  // 0076A95B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 0076A95D lea eax, [eax+esi*4]
        goto loc_0076A976;  // 0076A960 jmp 0x0076A976
    }
    c.eax = c.esi + 0x1u;  // 0076A962 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0076A965 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0076A968 push ecx
    Push(c, c.eax);  // 0076A969 push eax
    c.ecx = c.edi;  // 0076A96A mov ecx, edi
    CallAt(c, 0x00015A90, 0x0076A971);  // 0076A96C call 0x00015A90
    c.edx = R32(c.edi);  // 0076A971 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 0076A973 lea eax, [edx+esi*4]
loc_0076A976:
    c.eax = R32(c.eax);  // 0076A976 mov eax, [eax]
    Push(c, c.ebx);  // 0076A978 push ebx
    Push(c, c.ebx);  // 0076A979 push ebx
    Push(c, c.ebx);  // 0076A97A push ebx
    Push(c, c.eax);  // 0076A97B push eax
    CallAt(c, R32(0x922710u), 0x0076A982);  // 0076A97C call [0x00922710]
    c.eax = R32(0x922078u);  // 0076A982 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 0076A987 mov ecx, [eax+0x924]
    c.esp = c.esp + 0x10u;  // 0076A98D add esp, 0x10
    c.esi = c.esi + 1u;  // 0076A990 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_0076A950;  // 0076A993 jl 0x0076A950
    c.edi = Pop(c);  // 0076A995 pop edi
    c.ebx = Pop(c);  // 0076A996 pop ebx
loc_0076A997:
    c.esi = Pop(c);  // 0076A997 pop esi
    return Ret(c);  // 0076A998 ret
}

// BroLvl_buchholz_AllowedStancesLoopATail (0076A94A): calls DynArray_Resize, the script interface's Actor_SetAllowedStances
void BroLvl_buchholz_AllowedStancesLoopATail(X86Context& c) {
    c.ebx = c.ebx;  // 0076A94A lea ebx, [ebx]
loc_0076A950:
    c.edi = c.eax + 0x91Cu;  // 0076A950 lea edi, [eax+0x91C]
    if (c.esi < R32(c.edi + 0x8u)) {  // 0076A959 jnb 0x0076A962
        c.eax = R32(c.edi);  // 0076A95B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 0076A95D lea eax, [eax+esi*4]
        goto loc_0076A976;  // 0076A960 jmp 0x0076A976
    }
    c.eax = c.esi + 0x1u;  // 0076A962 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0076A965 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0076A968 push ecx
    Push(c, c.eax);  // 0076A969 push eax
    c.ecx = c.edi;  // 0076A96A mov ecx, edi
    CallAt(c, 0x00015A90, 0x0076A971);  // 0076A96C call 0x00015A90
    c.edx = R32(c.edi);  // 0076A971 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 0076A973 lea eax, [edx+esi*4]
loc_0076A976:
    c.eax = R32(c.eax);  // 0076A976 mov eax, [eax]
    Push(c, c.ebx);  // 0076A978 push ebx
    Push(c, c.ebx);  // 0076A979 push ebx
    Push(c, c.ebx);  // 0076A97A push ebx
    Push(c, c.eax);  // 0076A97B push eax
    CallAt(c, R32(0x922710u), 0x0076A982);  // 0076A97C call [0x00922710]
    c.eax = R32(0x922078u);  // 0076A982 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 0076A987 mov ecx, [eax+0x924]
    c.esp = c.esp + 0x10u;  // 0076A98D add esp, 0x10
    c.esi = c.esi + 1u;  // 0076A990 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_0076A950;  // 0076A993 jl 0x0076A950
    c.edi = Pop(c);  // 0076A995 pop edi
    c.ebx = Pop(c);  // 0076A996 pop ebx
    c.esi = Pop(c);  // 0076A997 pop esi
    return Ret(c);  // 0076A998 ret
}

// BroLvl_buchholz_AllowedStancesLoopB (0076A9A0): calls DynArray_Resize, the script interface's Actor_SetAllowedStances
void BroLvl_buchholz_AllowedStancesLoopB(X86Context& c) {
    c.eax = R32(0x922078u);  // 0076A9A0 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 0076A9A5 mov ecx, [eax+0x924]
    Push(c, c.esi);  // 0076A9AB push esi
    c.esi = 0u;  // 0076A9AC xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_0076AA08;  // 0076A9B0 jle 0x0076AA08
    Push(c, c.ebx);  // 0076A9B2 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 0076A9B3 mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 0076A9B7 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 0076A9B8 mov ebp, [esp+0x10]
    Push(c, c.edi);  // 0076A9BC push edi
    c.ecx = c.ecx;  // 0076A9BD lea ecx, [ecx]
loc_0076A9C0:
    c.edi = c.eax + 0x91Cu;  // 0076A9C0 lea edi, [eax+0x91C]
    if (c.esi < R32(c.edi + 0x8u)) {  // 0076A9C9 jnb 0x0076A9D2
        c.eax = R32(c.edi);  // 0076A9CB mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 0076A9CD lea eax, [eax+esi*4]
        goto loc_0076A9E6;  // 0076A9D0 jmp 0x0076A9E6
    }
    c.eax = c.esi + 0x1u;  // 0076A9D2 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0076A9D5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0076A9D8 push ecx
    Push(c, c.eax);  // 0076A9D9 push eax
    c.ecx = c.edi;  // 0076A9DA mov ecx, edi
    CallAt(c, 0x00015A90, 0x0076A9E1);  // 0076A9DC call 0x00015A90
    c.edx = R32(c.edi);  // 0076A9E1 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 0076A9E3 lea eax, [edx+esi*4]
loc_0076A9E6:
    c.eax = R32(c.eax);  // 0076A9E6 mov eax, [eax]
    Push(c, c.ebx);  // 0076A9E8 push ebx
    Push(c, c.ebx);  // 0076A9E9 push ebx
    Push(c, c.ebp);  // 0076A9EA push ebp
    Push(c, c.eax);  // 0076A9EB push eax
    CallAt(c, R32(0x922710u), 0x0076A9F2);  // 0076A9EC call [0x00922710]
    c.eax = R32(0x922078u);  // 0076A9F2 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 0076A9F7 mov ecx, [eax+0x924]
    c.esp = c.esp + 0x10u;  // 0076A9FD add esp, 0x10
    c.esi = c.esi + 1u;  // 0076AA00 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_0076A9C0;  // 0076AA03 jl 0x0076A9C0
    c.edi = Pop(c);  // 0076AA05 pop edi
    c.ebp = Pop(c);  // 0076AA06 pop ebp
    c.ebx = Pop(c);  // 0076AA07 pop ebx
loc_0076AA08:
    c.esi = Pop(c);  // 0076AA08 pop esi
    return Ret(c);  // 0076AA09 ret
}

// BroLvl_buchholz_AllowedStancesLoopC (0076AA10): calls DynArray_Resize, the script interface's Actor_SetAllowedStances
void BroLvl_buchholz_AllowedStancesLoopC(X86Context& c) {
    c.eax = R32(0x922078u);  // 0076AA10 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 0076AA15 mov ecx, [eax+0x924]
    Push(c, c.esi);  // 0076AA1B push esi
    c.esi = 0u;  // 0076AA1C xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_0076AA7C;  // 0076AA20 jle 0x0076AA7C
    Push(c, c.ebx);  // 0076AA22 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0076AA23 mov ebx, [esp+0x14]
    Push(c, c.ebp);  // 0076AA27 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0076AA28 mov ebp, [esp+0x14]
    Push(c, c.edi);  // 0076AA2C push edi
    c.ecx = c.ecx;  // 0076AA2D lea ecx, [ecx]
loc_0076AA30:
    c.edi = c.eax + 0x91Cu;  // 0076AA30 lea edi, [eax+0x91C]
    if (c.esi < R32(c.edi + 0x8u)) {  // 0076AA39 jnb 0x0076AA42
        c.eax = R32(c.edi);  // 0076AA3B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 0076AA3D lea eax, [eax+esi*4]
        goto loc_0076AA56;  // 0076AA40 jmp 0x0076AA56
    }
    c.eax = c.esi + 0x1u;  // 0076AA42 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0076AA45 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0076AA48 push ecx
    Push(c, c.eax);  // 0076AA49 push eax
    c.ecx = c.edi;  // 0076AA4A mov ecx, edi
    CallAt(c, 0x00015A90, 0x0076AA51);  // 0076AA4C call 0x00015A90
    c.edx = R32(c.edi);  // 0076AA51 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 0076AA53 lea eax, [edx+esi*4]
loc_0076AA56:
    c.ecx = R32(c.esp + 0x14u);  // 0076AA56 mov ecx, [esp+0x14]
    c.edx = R32(c.eax);  // 0076AA5A mov edx, [eax]
    Push(c, c.ebx);  // 0076AA5C push ebx
    Push(c, c.ebp);  // 0076AA5D push ebp
    Push(c, c.ecx);  // 0076AA5E push ecx
    Push(c, c.edx);  // 0076AA5F push edx
    CallAt(c, R32(0x922710u), 0x0076AA66);  // 0076AA60 call [0x00922710]
    c.eax = R32(0x922078u);  // 0076AA66 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 0076AA6B mov ecx, [eax+0x924]
    c.esp = c.esp + 0x10u;  // 0076AA71 add esp, 0x10
    c.esi = c.esi + 1u;  // 0076AA74 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_0076AA30;  // 0076AA77 jl 0x0076AA30
    c.edi = Pop(c);  // 0076AA79 pop edi
    c.ebp = Pop(c);  // 0076AA7A pop ebp
    c.ebx = Pop(c);  // 0076AA7B pop ebx
loc_0076AA7C:
    c.esi = Pop(c);  // 0076AA7C pop esi
    return Ret(c);  // 0076AA7D ret
}

// BroLvl_buchholz_AllowedStancesLoopD (0076AA80): calls DynArray_Resize, the script interface's Actor_SetAllowedStances, Scr_Free; in an SEH frame, its script strings released
void BroLvl_buchholz_AllowedStancesLoopD(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0076AA80 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0076AA86 push 0xFFFFFFFF
    Push(c, 0x3681BCu);  // 0076AA88 push 0x3681BC
    Push(c, c.eax);  // 0076AA8D push eax
    W32(c.fs_base, c.esp);  // 0076AA8E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 0076AA95 push ebx
    Push(c, c.ebp);  // 0076AA96 push ebp
    Push(c, c.esi);  // 0076AA97 push esi
    Push(c, c.edi);  // 0076AA98 push edi
    c.ebx = R32(c.esp + 0x28u);  // 0076AA99 mov ebx, [esp+0x28]
    c.ebp = R32(c.esp + 0x20u);  // 0076AA9D mov ebp, [esp+0x20]
    c.esi = 0u;  // 0076AAA1 xor esi, esi
    c.eax = 0u;  // 0076AAA3 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(c.esi)) ? 1u : 0u);  // 0076AAA7 setnle al
    W32(c.esp + 0x18u, c.esi);  // 0076AAAA mov [esp+0x18], esi
    if (c.eax == c.esi) goto loc_0076AAF0;  // 0076AAB0 jz 0x0076AAF0
    c.edi = R32(c.esp + 0x2Cu);  // 0076AAB2 mov edi, [esp+0x2C]
loc_0076AAB6:
    if (c.esi >= c.ebx) {  // 0076AAB8 jb 0x0076AAD3
        c.eax = c.esi + 0x1u;  // 0076AABA lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0076AABD lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0076AAC0 push ecx
        Push(c, c.eax);  // 0076AAC1 push eax
        c.ecx = c.esp + 0x28u;  // 0076AAC2 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x0076AACB);  // 0076AAC6 call 0x00015A90
        c.ebp = R32(c.esp + 0x20u);  // 0076AACB mov ebp, [esp+0x20]
        c.ebx = R32(c.esp + 0x28u);  // 0076AACF mov ebx, [esp+0x28]
    }
    c.eax = R32(c.ebp + c.esi * 4);  // 0076AAD3 mov eax, [ebp+esi*4]
    Push(c, c.edi);  // 0076AAD7 push edi
    Push(c, c.edi);  // 0076AAD8 push edi
    Push(c, c.edi);  // 0076AAD9 push edi
    Push(c, c.eax);  // 0076AADA push eax
    CallAt(c, R32(0x922710u), 0x0076AAE1);  // 0076AADB call [0x00922710]
    c.esp = c.esp + 0x10u;  // 0076AAE1 add esp, 0x10
    c.esi = c.esi + 1u;  // 0076AAE4 inc esi
    c.eax = 0u;  // 0076AAE5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebx)) ? 1u : 0u);  // 0076AAE9 setl al
    if (c.eax != 0) goto loc_0076AAB6;  // 0076AAEE jnz 0x0076AAB6
loc_0076AAF0:
    ua = c.ebp;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0076AAF2 mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 0076AAFA jz 0x0076AB05
        Push(c, c.ebp);  // 0076AAFC push ebp
        CallAt(c, 0x002F5E10, 0x0076AB02);  // 0076AAFD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0076AB02 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0076AB05 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0076AB09 pop edi
    c.esi = Pop(c);  // 0076AB0A pop esi
    c.ebp = Pop(c);  // 0076AB0B pop ebp
    W32(c.fs_base, c.ecx);  // 0076AB0C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0076AB13 pop ebx
    c.esp = c.esp + 0xCu;  // 0076AB14 add esp, 0x0C
    return Ret(c);  // 0076AB17 ret
}

// BroLvl_buchholz_AllowedStancesLoopE (0076AB20): calls DynArray_Resize, the script interface's Actor_SetAllowedStances, Scr_Free; in an SEH frame, its script strings released
void BroLvl_buchholz_AllowedStancesLoopE(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0076AB20 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0076AB26 push 0xFFFFFFFF
    Push(c, 0x3681CEu);  // 0076AB28 push 0x3681CE
    Push(c, c.eax);  // 0076AB2D push eax
    W32(c.fs_base, c.esp);  // 0076AB2E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 0076AB35 push ebx
    Push(c, c.ebp);  // 0076AB36 push ebp
    Push(c, c.esi);  // 0076AB37 push esi
    Push(c, c.edi);  // 0076AB38 push edi
    c.ebx = R32(c.esp + 0x28u);  // 0076AB39 mov ebx, [esp+0x28]
    c.ebp = R32(c.esp + 0x20u);  // 0076AB3D mov ebp, [esp+0x20]
    c.esi = 0u;  // 0076AB41 xor esi, esi
    c.eax = 0u;  // 0076AB43 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(c.esi)) ? 1u : 0u);  // 0076AB47 setnle al
    W32(c.esp + 0x18u, c.esi);  // 0076AB4A mov [esp+0x18], esi
    if (c.eax == c.esi) goto loc_0076AB94;  // 0076AB50 jz 0x0076AB94
    c.edi = R32(c.esp + 0x30u);  // 0076AB52 mov edi, [esp+0x30]
loc_0076AB56:
    if (c.esi >= c.ebx) {  // 0076AB58 jb 0x0076AB73
        c.eax = c.esi + 0x1u;  // 0076AB5A lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0076AB5D lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0076AB60 push ecx
        Push(c, c.eax);  // 0076AB61 push eax
        c.ecx = c.esp + 0x28u;  // 0076AB62 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x0076AB6B);  // 0076AB66 call 0x00015A90
        c.ebp = R32(c.esp + 0x20u);  // 0076AB6B mov ebp, [esp+0x20]
        c.ebx = R32(c.esp + 0x28u);  // 0076AB6F mov ebx, [esp+0x28]
    }
    c.edx = R32(c.esp + 0x2Cu);  // 0076AB73 mov edx, [esp+0x2C]
    c.eax = R32(c.ebp + c.esi * 4);  // 0076AB77 mov eax, [ebp+esi*4]
    Push(c, c.edi);  // 0076AB7B push edi
    Push(c, c.edi);  // 0076AB7C push edi
    Push(c, c.edx);  // 0076AB7D push edx
    Push(c, c.eax);  // 0076AB7E push eax
    CallAt(c, R32(0x922710u), 0x0076AB85);  // 0076AB7F call [0x00922710]
    c.esp = c.esp + 0x10u;  // 0076AB85 add esp, 0x10
    c.esi = c.esi + 1u;  // 0076AB88 inc esi
    c.eax = 0u;  // 0076AB89 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebx)) ? 1u : 0u);  // 0076AB8D setl al
    if (c.eax != 0) goto loc_0076AB56;  // 0076AB92 jnz 0x0076AB56
loc_0076AB94:
    ua = c.ebp;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0076AB96 mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 0076AB9E jz 0x0076ABA9
        Push(c, c.ebp);  // 0076ABA0 push ebp
        CallAt(c, 0x002F5E10, 0x0076ABA6);  // 0076ABA1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0076ABA6 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0076ABA9 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0076ABAD pop edi
    c.esi = Pop(c);  // 0076ABAE pop esi
    c.ebp = Pop(c);  // 0076ABAF pop ebp
    W32(c.fs_base, c.ecx);  // 0076ABB0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0076ABB7 pop ebx
    c.esp = c.esp + 0xCu;  // 0076ABB8 add esp, 0x0C
    return Ret(c);  // 0076ABBB ret
}

// BroLvl_buchholz_AllowedStancesLoopF (0076ABC0): calls DynArray_Resize, the script interface's Actor_SetAllowedStances, Scr_Free; in an SEH frame, its script strings released
void BroLvl_buchholz_AllowedStancesLoopF(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0076ABC0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0076ABC6 push 0xFFFFFFFF
    Push(c, 0x3681E0u);  // 0076ABC8 push 0x3681E0
    Push(c, c.eax);  // 0076ABCD push eax
    W32(c.fs_base, c.esp);  // 0076ABCE mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 0076ABD5 push ebx
    Push(c, c.ebp);  // 0076ABD6 push ebp
    Push(c, c.esi);  // 0076ABD7 push esi
    Push(c, c.edi);  // 0076ABD8 push edi
    c.edi = R32(c.esp + 0x28u);  // 0076ABD9 mov edi, [esp+0x28]
    c.ebx = R32(c.esp + 0x20u);  // 0076ABDD mov ebx, [esp+0x20]
    c.esi = 0u;  // 0076ABE1 xor esi, esi
    c.eax = 0u;  // 0076ABE3 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.esi)) ? 1u : 0u);  // 0076ABE7 setnle al
    W32(c.esp + 0x18u, c.esi);  // 0076ABEA mov [esp+0x18], esi
    if (c.eax == c.esi) goto loc_0076AC37;  // 0076ABF0 jz 0x0076AC37
    c.ebp = R32(c.esp + 0x34u);  // 0076ABF2 mov ebp, [esp+0x34]
loc_0076ABF6:
    if (c.esi >= c.edi) {  // 0076ABF8 jb 0x0076AC13
        c.eax = c.esi + 0x1u;  // 0076ABFA lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0076ABFD lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0076AC00 push ecx
        Push(c, c.eax);  // 0076AC01 push eax
        c.ecx = c.esp + 0x28u;  // 0076AC02 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x0076AC0B);  // 0076AC06 call 0x00015A90
        c.ebx = R32(c.esp + 0x20u);  // 0076AC0B mov ebx, [esp+0x20]
        c.edi = R32(c.esp + 0x28u);  // 0076AC0F mov edi, [esp+0x28]
    }
    c.edx = R32(c.esp + 0x30u);  // 0076AC13 mov edx, [esp+0x30]
    c.ecx = R32(c.esp + 0x2Cu);  // 0076AC17 mov ecx, [esp+0x2C]
    c.eax = R32(c.ebx + c.esi * 4);  // 0076AC1B mov eax, [ebx+esi*4]
    Push(c, c.ebp);  // 0076AC1E push ebp
    Push(c, c.edx);  // 0076AC1F push edx
    Push(c, c.ecx);  // 0076AC20 push ecx
    Push(c, c.eax);  // 0076AC21 push eax
    CallAt(c, R32(0x922710u), 0x0076AC28);  // 0076AC22 call [0x00922710]
    c.esp = c.esp + 0x10u;  // 0076AC28 add esp, 0x10
    c.esi = c.esi + 1u;  // 0076AC2B inc esi
    c.eax = 0u;  // 0076AC2C xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 0076AC30 setl al
    if (c.eax != 0) goto loc_0076ABF6;  // 0076AC35 jnz 0x0076ABF6
loc_0076AC37:
    ua = c.ebx;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0076AC39 mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 0076AC41 jz 0x0076AC4C
        Push(c, c.ebx);  // 0076AC43 push ebx
        CallAt(c, 0x002F5E10, 0x0076AC49);  // 0076AC44 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0076AC49 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0076AC4C mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0076AC50 pop edi
    c.esi = Pop(c);  // 0076AC51 pop esi
    c.ebp = Pop(c);  // 0076AC52 pop ebp
    W32(c.fs_base, c.ecx);  // 0076AC53 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0076AC5A pop ebx
    c.esp = c.esp + 0xCu;  // 0076AC5B add esp, 0x0C
    return Ret(c);  // 0076AC5E ret
}

// BroLvl_buchholz_NotifyLoop (0076AC60): calls DynArray_Resize, the script interface's Scr_QueueNotify, Scr_Free (notify hash 0xFFFFFFFF); in an SEH frame, its script strings released
void BroLvl_buchholz_NotifyLoop(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0076AC60 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0076AC66 push 0xFFFFFFFF
    Push(c, 0x3681F2u);  // 0076AC68 push 0x3681F2
    Push(c, c.eax);  // 0076AC6D push eax
    W32(c.fs_base, c.esp);  // 0076AC6E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 0076AC75 push ebx
    Push(c, c.ebp);  // 0076AC76 push ebp
    Push(c, c.esi);  // 0076AC77 push esi
    Push(c, c.edi);  // 0076AC78 push edi
    c.edi = R32(c.esp + 0x28u);  // 0076AC79 mov edi, [esp+0x28]
    c.ebx = R32(c.esp + 0x20u);  // 0076AC7D mov ebx, [esp+0x20]
    c.esi = 0u;  // 0076AC81 xor esi, esi
    c.eax = 0u;  // 0076AC83 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.esi)) ? 1u : 0u);  // 0076AC87 setnle al
    W32(c.esp + 0x18u, c.esi);  // 0076AC8A mov [esp+0x18], esi
    if (c.eax == c.esi) goto loc_0076ACCD;  // 0076AC90 jz 0x0076ACCD
    c.ebp = R32(c.esp + 0x2Cu);  // 0076AC92 mov ebp, [esp+0x2C]
loc_0076AC96:
    if (c.esi >= c.edi) {  // 0076AC98 jb 0x0076ACB3
        c.eax = c.esi + 0x1u;  // 0076AC9A lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0076AC9D lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0076ACA0 push ecx
        Push(c, c.eax);  // 0076ACA1 push eax
        c.ecx = c.esp + 0x28u;  // 0076ACA2 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x0076ACAB);  // 0076ACA6 call 0x00015A90
        c.ebx = R32(c.esp + 0x20u);  // 0076ACAB mov ebx, [esp+0x20]
        c.edi = R32(c.esp + 0x28u);  // 0076ACAF mov edi, [esp+0x28]
    }
    c.eax = R32(c.ebx + c.esi * 4);  // 0076ACB3 mov eax, [ebx+esi*4]
    Push(c, c.ebp);  // 0076ACB6 push ebp
    Push(c, c.eax);  // 0076ACB7 push eax
    CallAt(c, R32(0x9221A4u), 0x0076ACBE);  // 0076ACB8 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0076ACBE add esp, 0x08
    c.esi = c.esi + 1u;  // 0076ACC1 inc esi
    c.eax = 0u;  // 0076ACC2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 0076ACC6 setl al
    if (c.eax != 0) goto loc_0076AC96;  // 0076ACCB jnz 0x0076AC96
loc_0076ACCD:
    ua = c.ebx;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0076ACCF mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 0076ACD7 jz 0x0076ACE2
        Push(c, c.ebx);  // 0076ACD9 push ebx
        CallAt(c, 0x002F5E10, 0x0076ACDF);  // 0076ACDA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0076ACDF add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0076ACE2 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0076ACE6 pop edi
    c.esi = Pop(c);  // 0076ACE7 pop esi
    c.ebp = Pop(c);  // 0076ACE8 pop ebp
    W32(c.fs_base, c.ecx);  // 0076ACE9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0076ACF0 pop ebx
    c.esp = c.esp + 0xCu;  // 0076ACF1 add esp, 0x0C
    return Ret(c);  // 0076ACF4 ret
}

// BroLvl_buchholz_AxisLoop (0076AD00): calls the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Free; sets to 1 the byte +0x30 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_AxisLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0076AD00 push 0xFFFFFFFF
    Push(c, 0x36820Cu);  // 0076AD02 push 0x36820C
    c.eax = R32(c.fs_base);  // 0076AD07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076AD0D push eax
    W32(c.fs_base, c.esp);  // 0076AD0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0076AD15 sub esp, 0x1C
    Push(c, c.edi);  // 0076AD18 push edi
    c.edi = 0u;  // 0076AD19 xor edi, edi
    W32(c.esp + 0x8u, c.edi);  // 0076AD1B mov [esp+0x08], edi
    W32(c.esp + 0xCu, c.edi);  // 0076AD1F mov [esp+0x0C], edi
    W32(c.esp + 0x10u, c.edi);  // 0076AD23 mov [esp+0x10], edi
    Push(c, 0x83208Cu);  // 0076AD27 push 0x83208C
    c.ecx = c.esp + 0x8u;  // 0076AD2C lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, c.edi);  // 0076AD30 mov [esp+0x2C], edi
    CallAt(c, 0x0011EB50, 0x0076AD39);  // 0076AD34 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 0076AD39 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0076AD3D push eax
    c.ecx = c.esp + 0xCu;  // 0076AD3E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0076AD42 push ecx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0076AD43 mov byte ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9223D0u), 0x0076AD4E);  // 0076AD48 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0076AD4E add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 0076AD51 lea ecx, [esp+0x04]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 0076AD55 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x0076AD5F);  // 0076AD5A call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0076AD5F mov ecx, [esp+0x10]
    c.eax = 0u;  // 0076AD63 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0076AD67 setnle al
    if (c.eax == c.edi) goto loc_0076AE37;  // 0076AD6C jz 0x0076AE37
    Push(c, c.ebx);  // 0076AD72 push ebx
    Push(c, c.ebp);  // 0076AD73 push ebp
    Push(c, c.esi);  // 0076AD74 push esi
    c.esi = 0x1u;  // 0076AD75 mov esi, 0x01
    c.ebx = c.ebx;  // 0076AD7A lea ebx, [ebx]
loc_0076AD80:
    LoadSS(c, 0, R32(0x922EB8u));  // 0076AD80 movss xmm0, dword ptr [0x00922EB8]
    c.ebx = c.esi - 0x1u;  // 0076AD88 lea ebx, [esi-0x01]
    ua = c.ebx; ub = c.ecx;
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0076AD8D movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0076AD93 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0076AD99 movss [esp+0x28], xmm0
    if (ua < ub) {  // 0076AD9F jnb 0x0076ADAA
        c.edx = R32(c.esp + 0x14u);  // 0076ADA1 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 0076ADA5 lea eax, [edi+edx*1]
        goto loc_0076ADBF;  // 0076ADA8 jmp 0x0076ADBF
    }
    c.eax = c.esi + 0x3u;  // 0076ADAA lea eax, [esi+0x03]
    Push(c, c.eax);  // 0076ADAD push eax
    Push(c, c.esi);  // 0076ADAE push esi
    c.ecx = c.esp + 0x1Cu;  // 0076ADAF lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0076ADB8);  // 0076ADB3 call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 0076ADB8 mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 0076ADBC lea eax, [edi+ecx*1]
loc_0076ADBF:
    c.edx = R32(c.eax);  // 0076ADBF mov edx, [eax]
    Push(c, c.edx);  // 0076ADC1 push edx
    CallAt(c, R32(0x922B90u), 0x0076ADC8);  // 0076ADC2 call [0x00922B90]
    c.ebp = c.eax;  // 0076ADC8 mov ebp, eax
    c.eax = R32(c.esp + 0x20u);  // 0076ADCA mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0076ADCE add esp, 0x04
    if (c.ebx < c.eax) {  // 0076ADD3 jnb 0x0076ADDD
        c.eax = R32(c.esp + 0x14u);  // 0076ADD5 mov eax, [esp+0x14]
        c.eax = c.eax + c.edi;  // 0076ADD9 add eax, edi
        goto loc_0076ADF2;  // 0076ADDB jmp 0x0076ADF2
    }
    c.ecx = c.esi + 0x3u;  // 0076ADDD lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0076ADE0 push ecx
    Push(c, c.esi);  // 0076ADE1 push esi
    c.ecx = c.esp + 0x1Cu;  // 0076ADE2 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x0076ADEB);  // 0076ADE6 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 0076ADEB mov edx, [esp+0x14]
    c.eax = c.edi + c.edx * 1;  // 0076ADEF lea eax, [edi+edx*1]
loc_0076ADF2:
    c.eax = R32(c.eax);  // 0076ADF2 mov eax, [eax]
    c.ecx = c.ebp + c.ebp * 1;  // 0076ADF4 lea ecx, [ebp+ebp*1]
    W32(c.esp + 0x10u, c.ecx);  // 0076ADF8 mov [esp+0x10], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0076ADFC fild [esp+0x10]
    c.edx = c.esp + 0x20u;  // 0076AE00 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0076AE04 push edx
    FstpF(c, c.esp + 0x14u);  // 0076AE05 fstp [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 0076AE09 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 0076AE0D push ecx
    Push(c, c.eax);  // 0076AE0E push eax
    CallAt(c, R32(0x922558u), 0x0076AE15);  // 0076AE0F call [0x00922558]
    c.ecx = R32(c.esp + 0x28u);  // 0076AE15 mov ecx, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 0076AE19 add esp, 0x0C
    c.esi = c.esi + 1u;  // 0076AE1C inc esi
    c.eax = 0u;  // 0076AE1D xor eax, eax
    c.edi = c.edi + 0x4u;  // 0076AE1F add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0076AE22 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0076AE27 setl al
    if (c.eax != 0) goto loc_0076AD80;  // 0076AE2C jnz 0x0076AD80
    c.esi = Pop(c);  // 0076AE32 pop esi
    c.ebp = Pop(c);  // 0076AE33 pop ebp
    c.edi = 0u;  // 0076AE34 xor edi, edi
    c.ebx = Pop(c);  // 0076AE36 pop ebx
loc_0076AE37:
    c.eax = R32(c.esp + 0x8u);  // 0076AE37 mov eax, [esp+0x08]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0076AE3D mov dword ptr [esp+0x28], 0xFFFFFFFF
    c.edi = Pop(c);  // 0076AE45 pop edi
    if (ua != ub) {  // 0076AE46 jz 0x0076AE51
        Push(c, c.eax);  // 0076AE48 push eax
        CallAt(c, 0x002F5E10, 0x0076AE4E);  // 0076AE49 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0076AE4E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0076AE51 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0076AE55 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0076AE5C add esp, 0x28
    return Ret(c);  // 0076AE5F ret
}

// BroLvl_buchholz_SetFloat18Loop (0076AE60): calls DynArray_Resize, the script interface's ScrSentient_SetFloat_18, Scr_Free; in an SEH frame, its script strings released
void BroLvl_buchholz_SetFloat18Loop(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0076AE60 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0076AE66 push 0xFFFFFFFF
    Push(c, 0x36821Eu);  // 0076AE68 push 0x36821E
    Push(c, c.eax);  // 0076AE6D push eax
    W32(c.fs_base, c.esp);  // 0076AE6E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 0076AE75 push ebx
    Push(c, c.ebp);  // 0076AE76 push ebp
    Push(c, c.esi);  // 0076AE77 push esi
    Push(c, c.edi);  // 0076AE78 push edi
    c.edi = R32(c.esp + 0x28u);  // 0076AE79 mov edi, [esp+0x28]
    c.ebx = R32(c.esp + 0x20u);  // 0076AE7D mov ebx, [esp+0x20]
    c.esi = 0u;  // 0076AE81 xor esi, esi
    c.eax = 0u;  // 0076AE83 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.esi)) ? 1u : 0u);  // 0076AE87 setnle al
    W32(c.esp + 0x18u, c.esi);  // 0076AE8A mov [esp+0x18], esi
    if (c.eax == c.esi) goto loc_0076AECD;  // 0076AE90 jz 0x0076AECD
    c.ebp = R32(c.esp + 0x2Cu);  // 0076AE92 mov ebp, [esp+0x2C]
loc_0076AE96:
    if (c.esi >= c.edi) {  // 0076AE98 jb 0x0076AEB3
        c.eax = c.esi + 0x1u;  // 0076AE9A lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0076AE9D lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0076AEA0 push ecx
        Push(c, c.eax);  // 0076AEA1 push eax
        c.ecx = c.esp + 0x28u;  // 0076AEA2 lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x0076AEAB);  // 0076AEA6 call 0x00015A90
        c.ebx = R32(c.esp + 0x20u);  // 0076AEAB mov ebx, [esp+0x20]
        c.edi = R32(c.esp + 0x28u);  // 0076AEAF mov edi, [esp+0x28]
    }
    c.edx = R32(c.ebx + c.esi * 4);  // 0076AEB3 mov edx, [ebx+esi*4]
    Push(c, c.ebp);  // 0076AEB6 push ebp
    Push(c, c.edx);  // 0076AEB7 push edx
    CallAt(c, R32(0x922DF4u), 0x0076AEBE);  // 0076AEB8 call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 0076AEBE add esp, 0x08
    c.esi = c.esi + 1u;  // 0076AEC1 inc esi
    c.eax = 0u;  // 0076AEC2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 0076AEC6 setl al
    if (c.eax != 0) goto loc_0076AE96;  // 0076AECB jnz 0x0076AE96
loc_0076AECD:
    ua = c.ebx;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0076AECF mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 0076AED7 jz 0x0076AEE2
        Push(c, c.ebx);  // 0076AED9 push ebx
        CallAt(c, 0x002F5E10, 0x0076AEDF);  // 0076AEDA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0076AEDF add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0076AEE2 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0076AEE6 pop edi
    c.esi = Pop(c);  // 0076AEE7 pop esi
    c.ebp = Pop(c);  // 0076AEE8 pop ebp
    W32(c.fs_base, c.ecx);  // 0076AEE9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0076AEF0 pop ebx
    c.esp = c.esp + 0xCu;  // 0076AEF1 add esp, 0x0C
    return Ret(c);  // 0076AEF4 ret
}

// Scr_StartThread_ent_ent_i_i_b_BUCHHOLZ (0076B120): calls BroLvl_buchholz_GetEntArrayCall_1 (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x18 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void Scr_StartThread_ent_ent_i_i_b_BUCHHOLZ(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0076B120 push 0xFFFFFFFF
    Push(c, 0x368252u);  // 0076B122 push 0x368252
    c.eax = R32(c.fs_base);  // 0076B127 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076B12D push eax
    W32(c.fs_base, c.esp);  // 0076B12E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0076B135 sub esp, 0x0C
    Push(c, c.esi);  // 0076B138 push esi
    Push(c, c.ecx);  // 0076B139 push ecx
    c.eax = c.esp + 0x28u;  // 0076B13A lea eax, [esp+0x28]
    c.ecx = c.esp;  // 0076B13E mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0076B140 mov [esp+0x08], esp
    Push(c, c.eax);  // 0076B144 push eax
    W32(c.esp + 0x20u, 0x1u);  // 0076B145 mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D5E0, 0x0076B152);  // 0076B14D call 0x0011D5E0
    c.ecx = c.esp + 0xCu;  // 0076B152 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0076B156 push ecx
    CallAt(c, 0x00764E40, 0x0076B15C);  // 0076B157 call 0x00764E40
    c.esp = c.esp + 0x4u;  // 0076B15C add esp, 0x04
    c.edx = c.esp + 0x24u;  // 0076B15F lea edx, [esp+0x24]
    c.ecx = c.esp;  // 0076B163 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0076B165 mov [esp+0x10], esp
    Push(c, c.edx);  // 0076B169 push edx
    c.esi = c.eax;  // 0076B16A mov esi, eax
    CallAt(c, 0x0011D5E0, 0x0076B171);  // 0076B16C call 0x0011D5E0
    c.eax = c.esp + 0x8u;  // 0076B171 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0076B175 push eax
    CallAt(c, 0x00764E40, 0x0076B17B);  // 0076B176 call 0x00764E40
    Push(c, 0x1Cu);  // 0076B17B push 0x1C
    CallAt(c, R32(0x922928u), 0x0076B183);  // 0076B17D call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0076B183 add esp, 0x0C
    if (c.eax != 0) {  // 0076B188 jz 0x0076B1B7
        W32(c.eax, 0x8205CCu);  // 0076B18A mov dword ptr [eax], 0x8205CC
        W32(c.eax + 0x4u, 0x765130u);  // 0076B190 mov dword ptr [eax+0x04], 0x765130
        c.ecx = R32(c.esp + 0x4u);  // 0076B197 mov ecx, [esp+0x04]
        W32(c.eax + 0x8u, c.ecx);  // 0076B19B mov [eax+0x08], ecx
        c.edx = R32(c.esi);  // 0076B19E mov edx, [esi]
        c.ecx = R32(c.esp + 0x28u);  // 0076B1A0 mov ecx, [esp+0x28]
        W32(c.eax + 0xCu, c.edx);  // 0076B1A4 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x2Cu);  // 0076B1A7 mov edx, [esp+0x2C]
        W32(c.eax + 0x10u, c.ecx);  // 0076B1AB mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.edx);  // 0076B1AE mov [eax+0x14], edx
        W8(c.eax + 0x18u, uint8_t(0x1u));  // 0076B1B1 mov byte ptr [eax+0x18], 0x01
        goto loc_0076B1B9;  // 0076B1B5 jmp 0x0076B1B9
    }
    c.eax = 0u;  // 0076B1B7 xor eax, eax
loc_0076B1B9:
    Push(c, 0x0u);  // 0076B1B9 push 0x00
    Push(c, c.eax);  // 0076B1BB push eax
    c.eax = R32(c.esp + 0xCu);  // 0076B1BC mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0076B1C0 push eax
    Push(c, 0x0u);  // 0076B1C1 push 0x00
    Push(c, 0x0u);  // 0076B1C3 push 0x00
    Push(c, 0x0u);  // 0076B1C5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0076B1CD);  // 0076B1C7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0076B1CD add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 0076B1D0 lea ecx, [esp+0x20]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0076B1D4 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x0076B1DE);  // 0076B1D9 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0076B1DE lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0076B1E2 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076B1EF);  // 0076B1EA call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0076B1EF mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0076B1F3 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0076B1FA pop esi
    c.esp = c.esp + 0x18u;  // 0076B1FB add esp, 0x18
    return Ret(c);  // 0076B1FE ret
}

// Scr_StartThread_ent_ent_i_i_b_BUCHHOLZ_2 (0076B200): calls BroLvl_buchholz_GetEntArrayCall_1 (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Scr_StartThread_ent_ent_i_i_b_BUCHHOLZ_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0076B200 push 0xFFFFFFFF
    Push(c, 0x36826Cu);  // 0076B202 push 0x36826C
    c.eax = R32(c.fs_base);  // 0076B207 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076B20D push eax
    W32(c.fs_base, c.esp);  // 0076B20E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0076B215 sub esp, 0x0C
    Push(c, c.esi);  // 0076B218 push esi
    Push(c, c.ecx);  // 0076B219 push ecx
    c.eax = c.esp + 0x28u;  // 0076B21A lea eax, [esp+0x28]
    c.ecx = c.esp;  // 0076B21E mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0076B220 mov [esp+0x08], esp
    Push(c, c.eax);  // 0076B224 push eax
    W32(c.esp + 0x20u, 0x1u);  // 0076B225 mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D5E0, 0x0076B232);  // 0076B22D call 0x0011D5E0
    c.ecx = c.esp + 0xCu;  // 0076B232 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0076B236 push ecx
    CallAt(c, 0x00764E40, 0x0076B23C);  // 0076B237 call 0x00764E40
    c.esp = c.esp + 0x4u;  // 0076B23C add esp, 0x04
    c.edx = c.esp + 0x24u;  // 0076B23F lea edx, [esp+0x24]
    c.ecx = c.esp;  // 0076B243 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0076B245 mov [esp+0x10], esp
    Push(c, c.edx);  // 0076B249 push edx
    c.esi = c.eax;  // 0076B24A mov esi, eax
    CallAt(c, 0x0011D5E0, 0x0076B251);  // 0076B24C call 0x0011D5E0
    c.eax = c.esp + 0x8u;  // 0076B251 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0076B255 push eax
    CallAt(c, 0x00764E40, 0x0076B25B);  // 0076B256 call 0x00764E40
    Push(c, 0x1Cu);  // 0076B25B push 0x1C
    CallAt(c, R32(0x922928u), 0x0076B263);  // 0076B25D call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0076B263 add esp, 0x0C
    if (c.eax != 0) {  // 0076B268 jz 0x0076B29A
        W32(c.eax, 0x8205CCu);  // 0076B26A mov dword ptr [eax], 0x8205CC
        W32(c.eax + 0x4u, 0x765130u);  // 0076B270 mov dword ptr [eax+0x04], 0x765130
        c.ecx = R32(c.esp + 0x4u);  // 0076B277 mov ecx, [esp+0x04]
        W32(c.eax + 0x8u, c.ecx);  // 0076B27B mov [eax+0x08], ecx
        c.edx = R32(c.esi);  // 0076B27E mov edx, [esi]
        c.ecx = R32(c.esp + 0x28u);  // 0076B280 mov ecx, [esp+0x28]
        W32(c.eax + 0xCu, c.edx);  // 0076B284 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x2Cu);  // 0076B287 mov edx, [esp+0x2C]
        W32(c.eax + 0x10u, c.ecx);  // 0076B28B mov [eax+0x10], ecx
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x30u)));  // 0076B28E mov cl, byte ptr [esp+0x30]
        W32(c.eax + 0x14u, c.edx);  // 0076B292 mov [eax+0x14], edx
        W8(c.eax + 0x18u, uint8_t((c.ecx & 0xFF)));  // 0076B295 mov byte ptr [eax+0x18], cl
        goto loc_0076B29C;  // 0076B298 jmp 0x0076B29C
    }
    c.eax = 0u;  // 0076B29A xor eax, eax
loc_0076B29C:
    c.edx = R32(c.esp + 0x4u);  // 0076B29C mov edx, [esp+0x04]
    Push(c, 0x0u);  // 0076B2A0 push 0x00
    Push(c, c.eax);  // 0076B2A2 push eax
    Push(c, c.edx);  // 0076B2A3 push edx
    Push(c, 0x0u);  // 0076B2A4 push 0x00
    Push(c, 0x0u);  // 0076B2A6 push 0x00
    Push(c, 0x0u);  // 0076B2A8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0076B2B0);  // 0076B2AA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0076B2B0 add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 0076B2B3 lea ecx, [esp+0x20]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0076B2B7 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x0076B2C1);  // 0076B2BC call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0076B2C1 lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0076B2C5 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076B2D2);  // 0076B2CD call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0076B2D2 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0076B2D6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0076B2DD pop esi
    c.esp = c.esp + 0x18u;  // 0076B2DE add esp, 0x18
    return Ret(c);  // 0076B2E1 ret
}

// Scr_StartThread_ent_ent_i_i_b_BUCHHOLZ_3 (0076B2F0): calls BroLvl_buchholz_GetEntArrayCall_1 (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x18 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void Scr_StartThread_ent_ent_i_i_b_BUCHHOLZ_3(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0076B2F0 push 0xFFFFFFFF
    Push(c, 0x368286u);  // 0076B2F2 push 0x368286
    c.eax = R32(c.fs_base);  // 0076B2F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076B2FD push eax
    W32(c.fs_base, c.esp);  // 0076B2FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0076B305 sub esp, 0x0C
    Push(c, c.esi);  // 0076B308 push esi
    Push(c, c.ecx);  // 0076B309 push ecx
    c.eax = c.esp + 0x28u;  // 0076B30A lea eax, [esp+0x28]
    c.ecx = c.esp;  // 0076B30E mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0076B310 mov [esp+0x08], esp
    Push(c, c.eax);  // 0076B314 push eax
    W32(c.esp + 0x20u, 0x1u);  // 0076B315 mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D5E0, 0x0076B322);  // 0076B31D call 0x0011D5E0
    c.ecx = c.esp + 0xCu;  // 0076B322 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0076B326 push ecx
    CallAt(c, 0x00764E40, 0x0076B32C);  // 0076B327 call 0x00764E40
    c.esp = c.esp + 0x4u;  // 0076B32C add esp, 0x04
    c.edx = c.esp + 0x24u;  // 0076B32F lea edx, [esp+0x24]
    c.ecx = c.esp;  // 0076B333 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0076B335 mov [esp+0x10], esp
    Push(c, c.edx);  // 0076B339 push edx
    c.esi = c.eax;  // 0076B33A mov esi, eax
    CallAt(c, 0x0011D5E0, 0x0076B341);  // 0076B33C call 0x0011D5E0
    c.eax = c.esp + 0x8u;  // 0076B341 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0076B345 push eax
    CallAt(c, 0x00764E40, 0x0076B34B);  // 0076B346 call 0x00764E40
    Push(c, 0x1Cu);  // 0076B34B push 0x1C
    CallAt(c, R32(0x922928u), 0x0076B353);  // 0076B34D call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0076B353 add esp, 0x0C
    if (c.eax != 0) {  // 0076B358 jz 0x0076B38B
        W32(c.eax, 0x8205CCu);  // 0076B35A mov dword ptr [eax], 0x8205CC
        W32(c.eax + 0x4u, 0x765130u);  // 0076B360 mov dword ptr [eax+0x04], 0x765130
        c.ecx = R32(c.esp + 0x4u);  // 0076B367 mov ecx, [esp+0x04]
        W32(c.eax + 0x8u, c.ecx);  // 0076B36B mov [eax+0x08], ecx
        c.edx = R32(c.esi);  // 0076B36E mov edx, [esi]
        W32(c.eax + 0xCu, c.edx);  // 0076B370 mov [eax+0x0C], edx
        c.ecx = R32(0x922EBCu);  // 0076B373 mov ecx, [0x00922EBC]
        W32(c.eax + 0x10u, c.ecx);  // 0076B379 mov [eax+0x10], ecx
        c.edx = R32(0x922EBCu);  // 0076B37C mov edx, [0x00922EBC]
        W32(c.eax + 0x14u, c.edx);  // 0076B382 mov [eax+0x14], edx
        W8(c.eax + 0x18u, uint8_t(0x1u));  // 0076B385 mov byte ptr [eax+0x18], 0x01
        goto loc_0076B38D;  // 0076B389 jmp 0x0076B38D
    }
    c.eax = 0u;  // 0076B38B xor eax, eax
loc_0076B38D:
    Push(c, 0x0u);  // 0076B38D push 0x00
    Push(c, c.eax);  // 0076B38F push eax
    c.eax = R32(c.esp + 0xCu);  // 0076B390 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0076B394 push eax
    Push(c, 0x0u);  // 0076B395 push 0x00
    Push(c, 0x0u);  // 0076B397 push 0x00
    Push(c, 0x0u);  // 0076B399 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0076B3A1);  // 0076B39B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0076B3A1 add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 0076B3A4 lea ecx, [esp+0x20]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0076B3A8 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x0076B3B2);  // 0076B3AD call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0076B3B2 lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0076B3B6 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076B3C3);  // 0076B3BE call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0076B3C3 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0076B3C7 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0076B3CE pop esi
    c.esp = c.esp + 0x18u;  // 0076B3CF add esp, 0x18
    return Ret(c);  // 0076B3D2 ret
}

// Scr_StartThread_ent_ent_i_i_b_BUCHHOLZ_4 (0076B3E0): calls BroLvl_buchholz_GetEntArrayCall_1 (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void Scr_StartThread_ent_ent_i_i_b_BUCHHOLZ_4(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0076B3E0 push 0xFFFFFFFF
    Push(c, 0x3682A0u);  // 0076B3E2 push 0x3682A0
    c.eax = R32(c.fs_base);  // 0076B3E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076B3ED push eax
    W32(c.fs_base, c.esp);  // 0076B3EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0076B3F5 sub esp, 0x0C
    Push(c, c.esi);  // 0076B3F8 push esi
    Push(c, c.ecx);  // 0076B3F9 push ecx
    c.eax = c.esp + 0x28u;  // 0076B3FA lea eax, [esp+0x28]
    c.ecx = c.esp;  // 0076B3FE mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0076B400 mov [esp+0x08], esp
    Push(c, c.eax);  // 0076B404 push eax
    W32(c.esp + 0x20u, 0x1u);  // 0076B405 mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D5E0, 0x0076B412);  // 0076B40D call 0x0011D5E0
    c.ecx = c.esp + 0xCu;  // 0076B412 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0076B416 push ecx
    CallAt(c, 0x00764E40, 0x0076B41C);  // 0076B417 call 0x00764E40
    c.esp = c.esp + 0x4u;  // 0076B41C add esp, 0x04
    c.edx = c.esp + 0x24u;  // 0076B41F lea edx, [esp+0x24]
    c.ecx = c.esp;  // 0076B423 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0076B425 mov [esp+0x10], esp
    Push(c, c.edx);  // 0076B429 push edx
    c.esi = c.eax;  // 0076B42A mov esi, eax
    CallAt(c, 0x0011D5E0, 0x0076B431);  // 0076B42C call 0x0011D5E0
    c.eax = c.esp + 0x8u;  // 0076B431 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0076B435 push eax
    CallAt(c, 0x00764E40, 0x0076B43B);  // 0076B436 call 0x00764E40
    Push(c, 0x1Cu);  // 0076B43B push 0x1C
    CallAt(c, R32(0x922928u), 0x0076B443);  // 0076B43D call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0076B443 add esp, 0x0C
    if (c.eax != 0) {  // 0076B448 jz 0x0076B47E
        W32(c.eax, 0x8205CCu);  // 0076B44A mov dword ptr [eax], 0x8205CC
        W32(c.eax + 0x4u, 0x765130u);  // 0076B450 mov dword ptr [eax+0x04], 0x765130
        c.ecx = R32(c.esp + 0x4u);  // 0076B457 mov ecx, [esp+0x04]
        W32(c.eax + 0x8u, c.ecx);  // 0076B45B mov [eax+0x08], ecx
        c.edx = R32(c.esi);  // 0076B45E mov edx, [esi]
        W32(c.eax + 0xCu, c.edx);  // 0076B460 mov [eax+0x0C], edx
        c.ecx = R32(0x922EBCu);  // 0076B463 mov ecx, [0x00922EBC]
        W32(c.eax + 0x10u, c.ecx);  // 0076B469 mov [eax+0x10], ecx
        c.edx = R32(0x922EBCu);  // 0076B46C mov edx, [0x00922EBC]
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x28u)));  // 0076B472 mov cl, byte ptr [esp+0x28]
        W32(c.eax + 0x14u, c.edx);  // 0076B476 mov [eax+0x14], edx
        W8(c.eax + 0x18u, uint8_t((c.ecx & 0xFF)));  // 0076B479 mov byte ptr [eax+0x18], cl
        goto loc_0076B480;  // 0076B47C jmp 0x0076B480
    }
    c.eax = 0u;  // 0076B47E xor eax, eax
loc_0076B480:
    c.edx = R32(c.esp + 0x4u);  // 0076B480 mov edx, [esp+0x04]
    Push(c, 0x0u);  // 0076B484 push 0x00
    Push(c, c.eax);  // 0076B486 push eax
    Push(c, c.edx);  // 0076B487 push edx
    Push(c, 0x0u);  // 0076B488 push 0x00
    Push(c, 0x0u);  // 0076B48A push 0x00
    Push(c, 0x0u);  // 0076B48C push 0x00
    CallAt(c, R32(0x92216Cu), 0x0076B494);  // 0076B48E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0076B494 add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 0076B497 lea ecx, [esp+0x20]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0076B49B mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x0076B4A5);  // 0076B4A0 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0076B4A5 lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0076B4A9 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076B4B6);  // 0076B4B1 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0076B4B6 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0076B4BA mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0076B4C1 pop esi
    c.esp = c.esp + 0x18u;  // 0076B4C2 add esp, 0x18
    return Ret(c);  // 0076B4C5 ret
}

// BroLvl_buchholz_OriginsLoop (0076B4D0): calls DynArray_Resize, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, DynArray_Resize
void BroLvl_buchholz_OriginsLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x44u;  // 0076B4D0 sub esp, 0x44
    LoadSS(c, 0, R32(0x801FA8u));  // 0076B4D3 movss xmm0, dword ptr [0x00801FA8]
    Push(c, c.esi);  // 0076B4DB push esi
    c.esi = R32(0x922078u);  // 0076B4DC mov esi, [0x00922078]
    c.eax = R32(c.esi + 0x924u);  // 0076B4E2 mov eax, [esi+0x924]
    c.ecx = 0u;  // 0076B4E8 xor ecx, ecx
    ua = c.eax;
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0076B4EC movss [esp+0x04], xmm0
    W32(c.esp + 0x8u, c.ecx);  // 0076B4F2 mov [esp+0x08], ecx
    if (int32_t(ua) <= 0) goto loc_0076B61D;  // 0076B4F6 jle 0x0076B61D
    Push(c, c.ebx);  // 0076B4FC push ebx
    Push(c, c.ebp);  // 0076B4FD push ebp
    Push(c, c.edi);  // 0076B4FE push edi
    c.ebx = 0u;  // 0076B4FF xor ebx, ebx
    c.edi = 0x1u;  // 0076B501 mov edi, 0x01
    goto loc_0076B510;  // 0076B506 jmp 0x0076B510
loc_0076B510:
    c.eax = R32(c.esi + 0x924u);  // 0076B510 mov eax, [esi+0x924]
    c.esi = c.esi + 0x91Cu;  // 0076B516 add esi, 0x91C
    c.ebp = c.edi - 0x1u;  // 0076B51C lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 0076B521 jb 0x0076B52F
        c.eax = c.edi + 0x3u;  // 0076B523 lea eax, [edi+0x03]
        Push(c, c.eax);  // 0076B526 push eax
        Push(c, c.edi);  // 0076B527 push edi
        c.ecx = c.esi;  // 0076B528 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0076B52F);  // 0076B52A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0076B52F mov eax, [esi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0076B531 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0076B534 add eax, ebx
    Push(c, c.ecx);  // 0076B536 push ecx
    c.edx = c.esp + 0x40u;  // 0076B537 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0076B53B push edx
    CallAt(c, R32(0x922B20u), 0x0076B542);  // 0076B53C call [0x00922B20]
    c.ecx = R32(c.eax);  // 0076B542 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0076B544 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0076B548 mov edx, [eax+0x04]
    c.ecx = R32(0x92208Cu);  // 0076B54B mov ecx, [0x0092208C]
    W32(c.esp + 0x30u, c.edx);  // 0076B551 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 0076B555 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0076B558 push ecx
    c.edx = c.esp + 0x54u;  // 0076B559 lea edx, [esp+0x54]
    Push(c, c.edx);  // 0076B55D push edx
    W32(c.esp + 0x3Cu, c.eax);  // 0076B55E mov [esp+0x3C], eax
    CallAt(c, R32(0x922B20u), 0x0076B568);  // 0076B562 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0076B568 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 0076B56A mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 0076B56E mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 0076B571 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 0076B575 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x34u;  // 0076B578 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0076B57C push ecx
    c.edx = c.esp + 0x44u;  // 0076B57D lea edx, [esp+0x44]
    Push(c, c.edx);  // 0076B581 push edx
    W32(c.esp + 0x50u, c.eax);  // 0076B582 mov [esp+0x50], eax
    CallAt(c, R32(0x922268u), 0x0076B58C);  // 0076B586 call [0x00922268]
    c.eax = R32(c.esp + 0x28u);  // 0076B58C mov eax, [esp+0x28]
    FstpF(c, c.esp + 0x30u);  // 0076B590 fstp [esp+0x30]
    c.ecx = R32(c.esp + 0x30u);  // 0076B594 mov ecx, [esp+0x30]
    W32(c.esp + 0x34u, c.eax);  // 0076B598 mov [esp+0x34], eax
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0076B59C movss xmm0, dword ptr [esp+0x34]
    c.esp = c.esp + 0x18u;  // 0076B5A2 add esp, 0x18
    W32(c.esp + 0x20u, c.ecx);  // 0076B5A5 mov [esp+0x20], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x20u)) {  // 0076B5AE jbe 0x0076B5B7
        c.eax = 0x1u;  // 0076B5B0 mov eax, 0x01
        goto loc_0076B5B9;  // 0076B5B5 jmp 0x0076B5B9
    }
    c.eax = 0u;  // 0076B5B7 xor eax, eax
loc_0076B5B9:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0076B5B9 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0076B5C4 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0076B5C8 jnp 0x0076B5FB
        c.esi = R32(0x922078u);  // 0076B5CA mov esi, [0x00922078]
        c.eax = R32(c.esi + 0x924u);  // 0076B5D0 mov eax, [esi+0x924]
        c.esi = c.esi + 0x91Cu;  // 0076B5D6 add esi, 0x91C
        ua = c.ebp; ub = c.eax;
        W32(c.esp + 0x10u, c.ecx);  // 0076B5DE mov [esp+0x10], ecx
        if (ua >= ub) {  // 0076B5E2 jb 0x0076B5F0
            c.ecx = c.edi + 0x3u;  // 0076B5E4 lea ecx, [edi+0x03]
            Push(c, c.ecx);  // 0076B5E7 push ecx
            Push(c, c.edi);  // 0076B5E8 push edi
            c.ecx = c.esi;  // 0076B5E9 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0076B5F0);  // 0076B5EB call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0076B5F0 mov eax, [esi]
        c.edx = R32(c.eax + c.ebx * 1);  // 0076B5F2 mov edx, [eax+ebx*1]
        c.eax = c.eax + c.ebx;  // 0076B5F5 add eax, ebx
        W32(c.esp + 0x14u, c.edx);  // 0076B5F7 mov [esp+0x14], edx
    }
    c.esi = R32(0x922078u);  // 0076B5FB mov esi, [0x00922078]
    c.ecx = R32(c.esi + 0x924u);  // 0076B601 mov ecx, [esi+0x924]
    c.edi = c.edi + 1u;  // 0076B607 inc edi
    c.eax = c.edi - 0x1u;  // 0076B608 lea eax, [edi-0x01]
    c.ebx = c.ebx + 0x4u;  // 0076B60B add ebx, 0x04
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_0076B510;  // 0076B610 jl 0x0076B510
    c.ecx = R32(c.esp + 0x14u);  // 0076B616 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 0076B61A pop edi
    c.ebp = Pop(c);  // 0076B61B pop ebp
    c.ebx = Pop(c);  // 0076B61C pop ebx
loc_0076B61D:
    c.eax = R32(c.esp + 0x4Cu);  // 0076B61D mov eax, [esp+0x4C]
    W32(c.eax, c.ecx);  // 0076B621 mov [eax], ecx
    c.esi = Pop(c);  // 0076B623 pop esi
    c.esp = c.esp + 0x44u;  // 0076B624 add esp, 0x44
    return Ret(c);  // 0076B627 ret
}

// BroLvl_buchholz_OriginsLoopTail (0076B508): calls DynArray_Resize, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, DynArray_Resize
void BroLvl_buchholz_OriginsLoopTail(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 0076B508 lea esp, [esp]
loc_0076B510:
    c.eax = R32(c.esi + 0x924u);  // 0076B510 mov eax, [esi+0x924]
    c.esi = c.esi + 0x91Cu;  // 0076B516 add esi, 0x91C
    c.ebp = c.edi - 0x1u;  // 0076B51C lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 0076B521 jb 0x0076B52F
        c.eax = c.edi + 0x3u;  // 0076B523 lea eax, [edi+0x03]
        Push(c, c.eax);  // 0076B526 push eax
        Push(c, c.edi);  // 0076B527 push edi
        c.ecx = c.esi;  // 0076B528 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0076B52F);  // 0076B52A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0076B52F mov eax, [esi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0076B531 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0076B534 add eax, ebx
    Push(c, c.ecx);  // 0076B536 push ecx
    c.edx = c.esp + 0x40u;  // 0076B537 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0076B53B push edx
    CallAt(c, R32(0x922B20u), 0x0076B542);  // 0076B53C call [0x00922B20]
    c.ecx = R32(c.eax);  // 0076B542 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0076B544 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0076B548 mov edx, [eax+0x04]
    c.ecx = R32(0x92208Cu);  // 0076B54B mov ecx, [0x0092208C]
    W32(c.esp + 0x30u, c.edx);  // 0076B551 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 0076B555 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0076B558 push ecx
    c.edx = c.esp + 0x54u;  // 0076B559 lea edx, [esp+0x54]
    Push(c, c.edx);  // 0076B55D push edx
    W32(c.esp + 0x3Cu, c.eax);  // 0076B55E mov [esp+0x3C], eax
    CallAt(c, R32(0x922B20u), 0x0076B568);  // 0076B562 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0076B568 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 0076B56A mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 0076B56E mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 0076B571 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 0076B575 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x34u;  // 0076B578 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0076B57C push ecx
    c.edx = c.esp + 0x44u;  // 0076B57D lea edx, [esp+0x44]
    Push(c, c.edx);  // 0076B581 push edx
    W32(c.esp + 0x50u, c.eax);  // 0076B582 mov [esp+0x50], eax
    CallAt(c, R32(0x922268u), 0x0076B58C);  // 0076B586 call [0x00922268]
    c.eax = R32(c.esp + 0x28u);  // 0076B58C mov eax, [esp+0x28]
    FstpF(c, c.esp + 0x30u);  // 0076B590 fstp [esp+0x30]
    c.ecx = R32(c.esp + 0x30u);  // 0076B594 mov ecx, [esp+0x30]
    W32(c.esp + 0x34u, c.eax);  // 0076B598 mov [esp+0x34], eax
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0076B59C movss xmm0, dword ptr [esp+0x34]
    c.esp = c.esp + 0x18u;  // 0076B5A2 add esp, 0x18
    W32(c.esp + 0x20u, c.ecx);  // 0076B5A5 mov [esp+0x20], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x20u)) {  // 0076B5AE jbe 0x0076B5B7
        c.eax = 0x1u;  // 0076B5B0 mov eax, 0x01
        goto loc_0076B5B9;  // 0076B5B5 jmp 0x0076B5B9
    }
    c.eax = 0u;  // 0076B5B7 xor eax, eax
loc_0076B5B9:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0076B5B9 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0076B5C4 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0076B5C8 jnp 0x0076B5FB
        c.esi = R32(0x922078u);  // 0076B5CA mov esi, [0x00922078]
        c.eax = R32(c.esi + 0x924u);  // 0076B5D0 mov eax, [esi+0x924]
        c.esi = c.esi + 0x91Cu;  // 0076B5D6 add esi, 0x91C
        ua = c.ebp; ub = c.eax;
        W32(c.esp + 0x10u, c.ecx);  // 0076B5DE mov [esp+0x10], ecx
        if (ua >= ub) {  // 0076B5E2 jb 0x0076B5F0
            c.ecx = c.edi + 0x3u;  // 0076B5E4 lea ecx, [edi+0x03]
            Push(c, c.ecx);  // 0076B5E7 push ecx
            Push(c, c.edi);  // 0076B5E8 push edi
            c.ecx = c.esi;  // 0076B5E9 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0076B5F0);  // 0076B5EB call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0076B5F0 mov eax, [esi]
        c.edx = R32(c.eax + c.ebx * 1);  // 0076B5F2 mov edx, [eax+ebx*1]
        c.eax = c.eax + c.ebx;  // 0076B5F5 add eax, ebx
        W32(c.esp + 0x14u, c.edx);  // 0076B5F7 mov [esp+0x14], edx
    }
    c.esi = R32(0x922078u);  // 0076B5FB mov esi, [0x00922078]
    c.ecx = R32(c.esi + 0x924u);  // 0076B601 mov ecx, [esi+0x924]
    c.edi = c.edi + 1u;  // 0076B607 inc edi
    c.eax = c.edi - 0x1u;  // 0076B608 lea eax, [edi-0x01]
    c.ebx = c.ebx + 0x4u;  // 0076B60B add ebx, 0x04
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_0076B510;  // 0076B610 jl 0x0076B510
    c.ecx = R32(c.esp + 0x14u);  // 0076B616 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 0076B61A pop edi
    c.ebp = Pop(c);  // 0076B61B pop ebp
    c.ebx = Pop(c);  // 0076B61C pop ebx
    c.eax = R32(c.esp + 0x4Cu);  // 0076B61D mov eax, [esp+0x4C]
    W32(c.eax, c.ecx);  // 0076B621 mov [eax], ecx
    c.esi = Pop(c);  // 0076B623 pop esi
    c.esp = c.esp + 0x44u;  // 0076B624 add esp, 0x44
    return Ret(c);  // 0076B627 ret
}

// BroLvl_buchholz_PrintScriptMessage (0076B630): calls BroLvl_buchholz_PrintScriptMessage; sets to 1 the byte +0x24 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_PrintScriptMessage(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0076B630 push 0xFFFFFFFF
    Push(c, 0x3682C2u);  // 0076B632 push 0x3682C2
    c.eax = R32(c.fs_base);  // 0076B637 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076B63D push eax
    W32(c.fs_base, c.esp);  // 0076B63E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0076B645 sub esp, 0x08
    c.eax = R32(0x922EC0u);  // 0076B648 mov eax, [0x00922EC0]
    LoadSS(c, 0, R32(0x922EACu));  // 0076B64D movss xmm0, dword ptr [0x00922EAC]
    Push(c, c.eax);  // 0076B655 push eax
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0076B656 movss [esp+0x04], xmm0
    c.ecx = R32(c.esp + 0x4u);  // 0076B65C mov ecx, [esp+0x04]
    Push(c, c.ecx);  // 0076B660 push ecx
    Push(c, c.ecx);  // 0076B661 push ecx
    c.edx = c.esp + 0x2Cu;  // 0076B662 lea edx, [esp+0x2C]
    c.ecx = c.esp;  // 0076B666 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0076B668 mov [esp+0x0C], esp
    Push(c, c.edx);  // 0076B66C push edx
    W32(c.esp + 0x20u, 0x1u);  // 0076B66D mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D5E0, 0x0076B67A);  // 0076B675 call 0x0011D5E0
    Push(c, c.ecx);  // 0076B67A push ecx
    c.eax = c.esp + 0x2Cu;  // 0076B67B lea eax, [esp+0x2C]
    c.ecx = c.esp;  // 0076B67F mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0076B681 mov [esp+0x14], esp
    Push(c, c.eax);  // 0076B685 push eax
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 0076B686 mov byte ptr [esp+0x24], 0x02
    CallAt(c, 0x0011D5E0, 0x0076B690);  // 0076B68B call 0x0011D5E0
    Push(c, c.ecx);  // 0076B690 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 0076B691 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 0076B695 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0076B697 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0076B69B mov [eax], ecx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 0076B69D mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x00765790, 0x0076B6A7);  // 0076B6A2 call 0x00765790
    c.esp = c.esp + 0x14u;  // 0076B6A7 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0076B6AA lea ecx, [esp+0x1C]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0076B6AE mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0076B6B8);  // 0076B6B3 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0076B6B8 lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0076B6BC mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076B6C9);  // 0076B6C4 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0076B6C9 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0076B6CD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0076B6D4 add esp, 0x14
    return Ret(c);  // 0076B6D7 ret
}

// BroLvl_buchholz_PrintScriptMessageB (0076B6E0): calls BroLvl_buchholz_PrintScriptMessage; sets to 1 the byte +0x20 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_PrintScriptMessageB(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0076B6E0 push 0xFFFFFFFF
    Push(c, 0x3682E4u);  // 0076B6E2 push 0x3682E4
    c.eax = R32(c.fs_base);  // 0076B6E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076B6ED push eax
    W32(c.fs_base, c.esp);  // 0076B6EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0076B6F5 push ecx
    c.eax = R32(0x922EC0u);  // 0076B6F6 mov eax, [0x00922EC0]
    c.ecx = R32(c.esp + 0x20u);  // 0076B6FB mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0076B6FF push eax
    Push(c, c.ecx);  // 0076B700 push ecx
    Push(c, c.ecx);  // 0076B701 push ecx
    c.edx = c.esp + 0x28u;  // 0076B702 lea edx, [esp+0x28]
    c.ecx = c.esp;  // 0076B706 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0076B708 mov [esp+0x2C], esp
    Push(c, c.edx);  // 0076B70C push edx
    W32(c.esp + 0x1Cu, 0x1u);  // 0076B70D mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x0076B71A);  // 0076B715 call 0x0011D5E0
    Push(c, c.ecx);  // 0076B71A push ecx
    c.eax = c.esp + 0x28u;  // 0076B71B lea eax, [esp+0x28]
    c.ecx = c.esp;  // 0076B71F mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0076B721 mov [esp+0x10], esp
    Push(c, c.eax);  // 0076B725 push eax
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 0076B726 mov byte ptr [esp+0x20], 0x02
    CallAt(c, 0x0011D5E0, 0x0076B730);  // 0076B72B call 0x0011D5E0
    Push(c, c.ecx);  // 0076B730 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 0076B731 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 0076B735 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0076B737 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0076B73B mov [eax], ecx
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0076B73D mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x00765790, 0x0076B747);  // 0076B742 call 0x00765790
    c.esp = c.esp + 0x14u;  // 0076B747 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0076B74A lea ecx, [esp+0x18]
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 0076B74E mov byte ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D640, 0x0076B758);  // 0076B753 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0076B758 lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0076B75C mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076B769);  // 0076B764 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0076B769 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0076B76D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0076B774 add esp, 0x10
    return Ret(c);  // 0076B777 ret
}

// BroLvl_buchholz_GetSpawnedEnts (0076B780): calls Scr_GetEntArray ("_spawned"), PtrVector_Assign_PROLOGUE_45C270, Scr_Free; sets to 1 the byte +0x24 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_GetSpawnedEnts(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0076B780 push 0xFFFFFFFF
    Push(c, 0x36831Fu);  // 0076B782 push 0x36831F
    c.eax = R32(c.fs_base);  // 0076B787 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076B78D push eax
    W32(c.fs_base, c.esp);  // 0076B78E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0076B795 sub esp, 0x14
    Push(c, c.ebx);  // 0076B798 push ebx
    c.ebx = 0u;  // 0076B799 xor ebx, ebx
    Push(c, c.esi);  // 0076B79B push esi
    W32(c.esp + 0xCu, c.ebx);  // 0076B79C mov [esp+0x0C], ebx
    W32(c.esp + 0x24u, 0x1u);  // 0076B7A0 mov dword ptr [esp+0x24], 0x01
    W32(c.esp + 0x10u, c.ebx);  // 0076B7A8 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0076B7AC mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 0076B7B0 mov [esp+0x18], ebx
    Push(c, 0x814268u);  // 0076B7B4 push 0x814268
    c.eax = c.esp + 0x34u;  // 0076B7B9 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0076B7BD push eax
    c.ecx = c.esp + 0x10u;  // 0076B7BE lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0076B7C2 push ecx
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 0076B7C3 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011EEC0, 0x0076B7CD);  // 0076B7C8 call 0x0011EEC0
    Push(c, c.ebx);  // 0076B7CD push ebx
    c.edx = c.esp + 0x20u;  // 0076B7CE lea edx, [esp+0x20]
    Push(c, c.edx);  // 0076B7D2 push edx
    c.ecx = 0x2D36ED4Eu;  // 0076B7D3 mov ecx, 0x2D36ED4E
    Push(c, c.ecx);  // 0076B7D8 push ecx
    Push(c, c.eax);  // 0076B7D9 push eax
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 0076B7DA mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011F5D0, 0x0076B7E4);  // 0076B7DF call 0x0011F5D0
    c.esp = c.esp + 0x1Cu;  // 0076B7E4 add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 0076B7E7 lea ecx, [esp+0x08]
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 0076B7EB mov byte ptr [esp+0x24], 0x02
    CallAt(c, 0x0011D640, 0x0076B7F5);  // 0076B7F0 call 0x0011D640
    c.esi = R32(c.esp + 0x2Cu);  // 0076B7F5 mov esi, [esp+0x2C]
    c.eax = c.esp + 0x10u;  // 0076B7F9 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0076B7FD push eax
    c.ecx = c.esi;  // 0076B7FE mov ecx, esi
    W32(c.esi, c.ebx);  // 0076B800 mov [esi], ebx
    W32(c.esi + 0x4u, c.ebx);  // 0076B802 mov [esi+0x04], ebx
    W32(c.esi + 0x8u, c.ebx);  // 0076B805 mov [esi+0x08], ebx
    CallAt(c, 0x0045C270, 0x0076B80D);  // 0076B808 call 0x0045C270
    c.eax = R32(c.esp + 0x10u);  // 0076B80D mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0xCu, 0x1u);  // 0076B813 mov dword ptr [esp+0x0C], 0x01
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 0076B81B mov byte ptr [esp+0x24], 0x01
    if (ua != ub) {  // 0076B820 jz 0x0076B82B
        Push(c, c.eax);  // 0076B822 push eax
        CallAt(c, 0x002F5E10, 0x0076B828);  // 0076B823 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0076B828 add esp, 0x04
    }
    c.ecx = c.esp + 0x30u;  // 0076B82B lea ecx, [esp+0x30]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0076B82F mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x0076B838);  // 0076B833 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 0076B838 mov ecx, [esp+0x1C]
    c.eax = c.esi;  // 0076B83C mov eax, esi
    c.esi = Pop(c);  // 0076B83E pop esi
    c.ebx = Pop(c);  // 0076B83F pop ebx
    W32(c.fs_base, c.ecx);  // 0076B840 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 0076B847 add esp, 0x20
    return Ret(c);  // 0076B84A ret
}

// BroLvl_buchholz_RandomSpawnedEnt (0076B850): calls BroLvl_buchholz_GetSpawnedEnts, the script interface's Scr_RandomIntRange, DynArray_Resize, Scr_Free; sets to 1 the byte +0x2C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_RandomSpawnedEnt(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0076B850 push 0xFFFFFFFF
    Push(c, 0x368339u);  // 0076B852 push 0x368339
    c.eax = R32(c.fs_base);  // 0076B857 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076B85D push eax
    W32(c.fs_base, c.esp);  // 0076B85E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0076B865 sub esp, 0x10
    Push(c, c.esi);  // 0076B868 push esi
    Push(c, c.ecx);  // 0076B869 push ecx
    c.eax = c.esp + 0x2Cu;  // 0076B86A lea eax, [esp+0x2C]
    c.ecx = c.esp;  // 0076B86E mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0076B870 mov [esp+0x08], esp
    Push(c, c.eax);  // 0076B874 push eax
    W32(c.esp + 0x24u, 0x0u);  // 0076B875 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x0076B882);  // 0076B87D call 0x0011D5E0
    c.ecx = c.esp + 0xCu;  // 0076B882 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0076B886 push ecx
    CallAt(c, 0x0076B780, 0x0076B88C);  // 0076B887 call 0x0076B780
    c.edx = R32(c.esp + 0x18u);  // 0076B88C mov edx, [esp+0x18]
    c.edx = c.edx - 1u;  // 0076B890 dec edx
    Push(c, c.edx);  // 0076B891 push edx
    Push(c, 0x0u);  // 0076B892 push 0x00
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0076B894 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x922234u), 0x0076B89F);  // 0076B899 call [0x00922234]
    c.esi = c.eax;  // 0076B89F mov esi, eax
    c.eax = R32(c.esp + 0x20u);  // 0076B8A1 mov eax, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 0076B8A5 add esp, 0x10
    if (c.esi >= c.eax) {  // 0076B8AA jb 0x0076B8BD
        c.eax = c.esi + 0x4u;  // 0076B8AC lea eax, [esi+0x04]
        Push(c, c.eax);  // 0076B8AF push eax
        c.ecx = c.esi + 0x1u;  // 0076B8B0 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0076B8B3 push ecx
        c.ecx = c.esp + 0x10u;  // 0076B8B4 lea ecx, [esp+0x10]
        CallAt(c, 0x00015A90, 0x0076B8BD);  // 0076B8B8 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x8u);  // 0076B8BD mov eax, [esp+0x08]
    ua = c.eax;
    c.edx = R32(c.eax + c.esi * 4);  // 0076B8C3 mov edx, [eax+esi*4]
    c.ecx = c.eax + c.esi * 4;  // 0076B8C6 lea ecx, [eax+esi*4]
    c.esi = R32(c.esp + 0x24u);  // 0076B8C9 mov esi, [esp+0x24]
    W32(c.esi, c.edx);  // 0076B8CD mov [esi], edx
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 0076B8CF mov byte ptr [esp+0x1C], 0x00
    if (ua != 0) {  // 0076B8D4 jz 0x0076B8DF
        Push(c, c.eax);  // 0076B8D6 push eax
        CallAt(c, 0x002F5E10, 0x0076B8DC);  // 0076B8D7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0076B8DC add esp, 0x04
    }
    c.ecx = c.esp + 0x28u;  // 0076B8DF lea ecx, [esp+0x28]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0076B8E3 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076B8F0);  // 0076B8EB call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0076B8F0 mov ecx, [esp+0x14]
    c.eax = c.esi;  // 0076B8F4 mov eax, esi
    W32(c.fs_base, c.ecx);  // 0076B8F6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0076B8FD pop esi
    c.esp = c.esp + 0x1Cu;  // 0076B8FE add esp, 0x1C
    return Ret(c);  // 0076B901 ret
}

// BroLvl_buchholz_NodeSetSightFlags (0076B910): calls 0x764EB0, 0x766BA0; in an SEH frame, its script strings released
void BroLvl_buchholz_NodeSetSightFlags(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0076B910 push 0xFFFFFFFF
    Push(c, 0x36834Bu);  // 0076B912 push 0x36834B
    c.eax = R32(c.fs_base);  // 0076B917 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076B91D push eax
    W32(c.fs_base, c.esp);  // 0076B91E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0076B925 sub esp, 0x08
    Push(c, c.ecx);  // 0076B928 push ecx
    c.eax = c.esp + 0x20u;  // 0076B929 lea eax, [esp+0x20]
    c.ecx = c.esp;  // 0076B92D mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0076B92F mov [esp+0x04], esp
    Push(c, c.eax);  // 0076B933 push eax
    W32(c.esp + 0x18u, 0x0u);  // 0076B934 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x0076B941);  // 0076B93C call 0x0011D5E0
    c.ecx = c.esp + 0x4u;  // 0076B941 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 0076B945 push ecx
    CallAt(c, 0x00764EB0, 0x0076B94B);  // 0076B946 call 0x00764EB0
    c.edx = R32(c.eax);  // 0076B94B mov edx, [eax]
    c.esp = c.esp + 0x8u;  // 0076B94D add esp, 0x08
    Push(c, c.edx);  // 0076B950 push edx
    Push(c, c.ecx);  // 0076B951 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0076B952 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 0076B956 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0076B958 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0076B95C mov [eax], ecx
    CallAt(c, 0x00766BA0, 0x0076B963);  // 0076B95E call 0x00766BA0
    c.esp = c.esp + 0x8u;  // 0076B963 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0076B966 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0076B96A mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076B977);  // 0076B972 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0076B977 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0076B97B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0076B982 add esp, 0x14
    return Ret(c);  // 0076B985 ret
}

// BroLvl_buchholz_Ev11FinalPanzerGuys (0076BDB0): calls BroLvl_buchholz_GetSpawnedEnts ("ev11_final_panzer_guys"), DynArray_Resize (2 times), ScrCall_ScrEnt_GetTargetname, BroLvl_buchholz_GetEntArrayCall_1 ("_target"), DynArray_Resize, the script interface's ScrEnt_GetOrigin (2 times), DynArray_Resize ("Bip01 Neck"), Scr_StartThread_ent_vec_f_str_PROLOGUE, Scr_Free; sets to 1 the bytes +0x84, +0x74 of an object it holds (the level object for a notify); threads of BroScr_DeathPhysicsLaunch_2FromTag; in an SEH frame, its script strings released
void BroLvl_buchholz_Ev11FinalPanzerGuys(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0076BDB0 push 0xFFFFFFFF
    Push(c, 0x3683C3u);  // 0076BDB2 push 0x3683C3
    c.eax = R32(c.fs_base);  // 0076BDB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076BDBD push eax
    W32(c.fs_base, c.esp);  // 0076BDBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 0076BDC5 sub esp, 0x5C
    Push(c, c.ebx);  // 0076BDC8 push ebx
    Push(c, c.ebp);  // 0076BDC9 push ebp
    Push(c, c.esi);  // 0076BDCA push esi
    Push(c, c.edi);  // 0076BDCB push edi
    Push(c, c.ecx);  // 0076BDCC push ecx
    c.ecx = c.esp;  // 0076BDCD mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0076BDCF mov [esp+0x1C], esp
    Push(c, 0x820BFCu);  // 0076BDD3 push 0x820BFC
    CallAt(c, 0x0011EB50, 0x0076BDDD);  // 0076BDD8 call 0x0011EB50
    c.eax = c.esp + 0x28u;  // 0076BDDD lea eax, [esp+0x28]
    Push(c, c.eax);  // 0076BDE1 push eax
    CallAt(c, 0x0076B780, 0x0076BDE7);  // 0076BDE2 call 0x0076B780
    c.esp = c.esp + 0x8u;  // 0076BDE7 add esp, 0x08
    c.ecx = R32(c.esp + 0x2Cu);  // 0076BDEA mov ecx, [esp+0x2C]
    c.eax = 0u;  // 0076BDEE xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 0076BDF2 setnle al
    W32(c.esp + 0x74u, 0x0u);  // 0076BDF5 mov dword ptr [esp+0x74], 0x00
    if (c.eax == 0) goto loc_0076BFFC;  // 0076BDFF jz 0x0076BFFC
    c.edi = 0u;  // 0076BE05 xor edi, edi
    c.esi = 0x1u;  // 0076BE07 mov esi, 0x01
    c.esp = c.esp;  // 0076BE0C lea esp, [esp]
loc_0076BE10:
    c.ebx = c.esi - 0x1u;  // 0076BE10 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 0076BE15 jnb 0x0076BE20
        c.ecx = R32(c.esp + 0x24u);  // 0076BE17 mov ecx, [esp+0x24]
        c.eax = c.edi + c.ecx * 1;  // 0076BE1B lea eax, [edi+ecx*1]
        goto loc_0076BE34;  // 0076BE1E jmp 0x0076BE34
    }
    c.edx = c.esi + 0x3u;  // 0076BE20 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0076BE23 push edx
    Push(c, c.esi);  // 0076BE24 push esi
    c.ecx = c.esp + 0x2Cu;  // 0076BE25 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0076BE2E);  // 0076BE29 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 0076BE2E mov eax, [esp+0x24]
    c.eax = c.eax + c.edi;  // 0076BE32 add eax, edi
loc_0076BE34:
    c.ecx = R32(c.eax);  // 0076BE34 mov ecx, [eax]
    Push(c, c.ecx);  // 0076BE36 push ecx
    CallAt(c, R32(0x922214u), 0x0076BE3D);  // 0076BE37 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0076BE3D add esp, 0x04
    if (c.eax == 0) goto loc_0076BFE2;  // 0076BE42 jz 0x0076BFE2
    if (c.ebx < R32(c.esp + 0x2Cu)) {  // 0076BE4C jnb 0x0076BE57
        c.edx = R32(c.esp + 0x24u);  // 0076BE4E mov edx, [esp+0x24]
        c.ecx = c.edi + c.edx * 1;  // 0076BE52 lea ecx, [edi+edx*1]
        goto loc_0076BE6B;  // 0076BE55 jmp 0x0076BE6B
    }
    c.eax = c.esi + 0x3u;  // 0076BE57 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0076BE5A push eax
    Push(c, c.esi);  // 0076BE5B push esi
    c.ecx = c.esp + 0x2Cu;  // 0076BE5C lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0076BE65);  // 0076BE60 call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 0076BE65 mov ecx, [esp+0x24]
    c.ecx = c.ecx + c.edi;  // 0076BE69 add ecx, edi
loc_0076BE6B:
    c.edx = c.esp + 0x10u;  // 0076BE6B lea edx, [esp+0x10]
    Push(c, c.edx);  // 0076BE6F push edx
    CallAt(c, 0x00119EF0, 0x0076BE75);  // 0076BE70 call 0x00119EF0
    Push(c, c.ecx);  // 0076BE75 push ecx
    c.eax = c.esp;  // 0076BE76 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0076BE78 mov [esp+0x24], esp
    Push(c, 0x820BF4u);  // 0076BE7C push 0x820BF4
    c.ecx = c.esp + 0x18u;  // 0076BE81 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0076BE85 push ecx
    Push(c, c.eax);  // 0076BE86 push eax
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 0076BE87 mov byte ptr [esp+0x84], 0x01
    CallAt(c, 0x0011EEC0, 0x0076BE94);  // 0076BE8F call 0x0011EEC0
    c.edx = c.esp + 0x24u;  // 0076BE94 lea edx, [esp+0x24]
    c.esp = c.esp + 0xCu;  // 0076BE98 add esp, 0x0C
    Push(c, c.edx);  // 0076BE9B push edx
    CallAt(c, 0x00764E40, 0x0076BEA1);  // 0076BE9C call 0x00764E40
    c.ebp = R32(c.esp + 0x1Cu);  // 0076BEA1 mov ebp, [esp+0x1C]
    Push(c, c.ebp);  // 0076BEA5 push ebp
    CallAt(c, R32(0x922214u), 0x0076BEAC);  // 0076BEA6 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0076BEAC add esp, 0x0C
    if (c.eax == 0) goto loc_0076BFD4;  // 0076BEB1 jz 0x0076BFD4
    if (c.ebx < R32(c.esp + 0x2Cu)) {  // 0076BEBB jnb 0x0076BEC5
        c.eax = R32(c.esp + 0x24u);  // 0076BEBD mov eax, [esp+0x24]
        c.eax = c.eax + c.edi;  // 0076BEC1 add eax, edi
        goto loc_0076BEDA;  // 0076BEC3 jmp 0x0076BEDA
    }
    c.ecx = c.esi + 0x3u;  // 0076BEC5 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0076BEC8 push ecx
    Push(c, c.esi);  // 0076BEC9 push esi
    c.ecx = c.esp + 0x2Cu;  // 0076BECA lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0076BED3);  // 0076BECE call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 0076BED3 mov edx, [esp+0x24]
    c.eax = c.edi + c.edx * 1;  // 0076BED7 lea eax, [edi+edx*1]
loc_0076BEDA:
    c.eax = R32(c.eax);  // 0076BEDA mov eax, [eax]
    Push(c, c.eax);  // 0076BEDC push eax
    c.ecx = c.esp + 0x58u;  // 0076BEDD lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0076BEE1 push ecx
    CallAt(c, R32(0x922B20u), 0x0076BEE8);  // 0076BEE2 call [0x00922B20]
    c.edx = R32(c.eax);  // 0076BEE8 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0076BEEA mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 0076BEED mov [esp+0x44], edx
    c.edx = R32(c.eax + 0x8u);  // 0076BEF1 mov edx, [eax+0x08]
    c.eax = c.esp + 0x68u;  // 0076BEF4 lea eax, [esp+0x68]
    Push(c, c.ebp);  // 0076BEF8 push ebp
    Push(c, c.eax);  // 0076BEF9 push eax
    W32(c.esp + 0x50u, c.ecx);  // 0076BEFA mov [esp+0x50], ecx
    W32(c.esp + 0x54u, c.edx);  // 0076BEFE mov [esp+0x54], edx
    CallAt(c, R32(0x922B20u), 0x0076BF08);  // 0076BF02 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0076BF08 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0076BF0A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0076BF0D mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.ecx);  // 0076BF10 mov [esp+0x40], ecx
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 0076BF14 movss xmm2, dword ptr [esp+0x40]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x4Cu);  // 0076BF1A subss xmm2, [esp+0x4C]
    c.esp = c.esp + 0x10u;  // 0076BF20 add esp, 0x10
    W32(c.esp + 0x34u, c.edx);  // 0076BF23 mov [esp+0x34], edx
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 0076BF27 movss xmm1, dword ptr [esp+0x34]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x40u);  // 0076BF2D subss xmm1, [esp+0x40]
    W32(c.esp + 0x38u, c.eax);  // 0076BF33 mov [esp+0x38], eax
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 0076BF37 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x44u);  // 0076BF3D subss xmm0, [esp+0x44]
    Push(c, 0x7F645Cu);  // 0076BF43 push 0x7F645C
    c.ecx = c.esp + 0x20u;  // 0076BF48 lea ecx, [esp+0x20]
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 0076BF4C movss [esp+0x4C], xmm2
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 0076BF52 movss [esp+0x50], xmm1
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0076BF58 movss [esp+0x54], xmm0
    CallAt(c, 0x0011EB50, 0x0076BF63);  // 0076BF5E call 0x0011EB50
    c.ebp = c.eax;  // 0076BF63 mov ebp, eax
    ua = c.ebx; ub = R32(c.esp + 0x2Cu);
    LoadSS(c, 0, R32(0x83EB9Cu));  // 0076BF69 movss xmm0, dword ptr [0x0083EB9C]
    W8(c.esp + 0x74u, uint8_t(0x2u));  // 0076BF71 mov byte ptr [esp+0x74], 0x02
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0076BF76 movss [esp+0x18], xmm0
    if (ua < ub) {  // 0076BF7C jnb 0x0076BF87
        c.ecx = R32(c.esp + 0x24u);  // 0076BF7E mov ecx, [esp+0x24]
        c.eax = c.edi + c.ecx * 1;  // 0076BF82 lea eax, [edi+ecx*1]
        goto loc_0076BF9B;  // 0076BF85 jmp 0x0076BF9B
    }
    c.edx = c.esi + 0x3u;  // 0076BF87 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0076BF8A push edx
    Push(c, c.esi);  // 0076BF8B push esi
    c.ecx = c.esp + 0x2Cu;  // 0076BF8C lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0076BF95);  // 0076BF90 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 0076BF95 mov eax, [esp+0x24]
    c.eax = c.eax + c.edi;  // 0076BF99 add eax, edi
loc_0076BF9B:
    c.eax = R32(c.eax);  // 0076BF9B mov eax, [eax]
    Push(c, c.ebp);  // 0076BF9D push ebp
    c.ecx = c.esp + 0x1Cu;  // 0076BF9E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0076BFA2 push ecx
    c.edx = c.esp + 0x50u;  // 0076BFA3 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0076BFA7 push edx
    Push(c, c.ecx);  // 0076BFA8 push ecx
    c.ecx = c.esp;  // 0076BFA9 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0076BFAB mov [esp+0x30], esp
    Push(c, 0x132BB0u);  // 0076BFAF push 0x132BB0
    Push(c, 0x0u);  // 0076BFB4 push 0x00
    Push(c, 0x0u);  // 0076BFB6 push 0x00
    Push(c, 0x0u);  // 0076BFB8 push 0x00
    Push(c, 0x0u);  // 0076BFBA push 0x00
    W32(c.ecx, c.eax);  // 0076BFBC mov [ecx], eax
    CallAt(c, 0x0045B220, 0x0076BFC3);  // 0076BFBE call 0x0045B220
    c.esp = c.esp + 0x24u;  // 0076BFC3 add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 0076BFC6 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0x1u));  // 0076BFCA mov byte ptr [esp+0x74], 0x01
    CallAt(c, 0x0011D640, 0x0076BFD4);  // 0076BFCF call 0x0011D640
loc_0076BFD4:
    c.ecx = c.esp + 0x10u;  // 0076BFD4 lea ecx, [esp+0x10]
    W8(c.esp + 0x74u, uint8_t(0x0u));  // 0076BFD8 mov byte ptr [esp+0x74], 0x00
    CallAt(c, 0x0011D640, 0x0076BFE2);  // 0076BFDD call 0x0011D640
loc_0076BFE2:
    c.ecx = R32(c.esp + 0x2Cu);  // 0076BFE2 mov ecx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 0076BFE6 inc esi
    c.eax = 0u;  // 0076BFE7 xor eax, eax
    c.edi = c.edi + 0x4u;  // 0076BFE9 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0076BFEC lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0076BFF1 setl al
    if (c.eax != 0) goto loc_0076BE10;  // 0076BFF6 jnz 0x0076BE10
loc_0076BFFC:
    c.eax = R32(c.esp + 0x24u);  // 0076BFFC mov eax, [esp+0x24]
    ua = c.eax;
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 0076C002 mov dword ptr [esp+0x74], 0xFFFFFFFF
    if (ua != 0) {  // 0076C00A jz 0x0076C015
        Push(c, c.eax);  // 0076C00C push eax
        CallAt(c, 0x002F5E10, 0x0076C012);  // 0076C00D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0076C012 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x6Cu);  // 0076C015 mov ecx, [esp+0x6C]
    c.edi = Pop(c);  // 0076C019 pop edi
    c.esi = Pop(c);  // 0076C01A pop esi
    c.ebp = Pop(c);  // 0076C01B pop ebp
    W32(c.fs_base, c.ecx);  // 0076C01C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0076C023 pop ebx
    c.esp = c.esp + 0x68u;  // 0076C024 add esp, 0x68
    return Ret(c);  // 0076C027 ret
}

// BroLvl_buchholz_KeyTableFlagCheck (0076CC90): calls ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_StartThreadFunctor1 (2 times); threads of BroLvl_buchholz_Ev4TankPushCars
void BroLvl_buchholz_KeyTableFlagCheck(X86Context& c) {
    c.eax = R32(0x922078u);  // 0076CC90 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x878u);  // 0076CC95 mov eax, [eax+0x878]
    Push(c, c.esi);  // 0076CC9B push esi
    Push(c, c.eax);  // 0076CC9C push eax
    CallAt(c, 0x0011DB20, 0x0076CCA2);  // 0076CC9D call 0x0011DB20
    c.esi = c.eax;  // 0076CCA2 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0076CCA4 add esp, 0x04
    if (c.esi == 0) {  // 0076CCA9 jnz 0x0076CCB0
        c.esi = 0x922E94u;  // 0076CCAB mov esi, 0x922E94
    }
    Push(c, 0xAA24D8BAu);  // 0076CCB0 push 0xAA24D8BA
    c.ecx = c.esi;  // 0076CCB5 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0076CCBC);  // 0076CCB7 call 0x0011DB70
    if (c.eax == 0) {  // 0076CCBE jnz 0x0076CCD2
        c.eax = R32(0x922EC0u);  // 0076CCC0 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0076CCC5 push eax
        Push(c, 0xAA24D8BAu);  // 0076CCC6 push 0xAA24D8BA
        c.ecx = c.esi;  // 0076CCCB mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0076CCD2);  // 0076CCCD call 0x0011EA10
    }
    W32(c.eax, 0x5u);  // 0076CCD2 mov dword ptr [eax], 0x05
    c.eax = R32(0x922078u);  // 0076CCD8 mov eax, [0x00922078]
    if (c.eax != 0) {  // 0076CCDF jz 0x0076CCE6
        c.ecx = c.eax + 0x4u;  // 0076CCE1 lea ecx, [eax+0x04]
        goto loc_0076CCE8;  // 0076CCE4 jmp 0x0076CCE8
    }
    c.ecx = 0u;  // 0076CCE6 xor ecx, ecx
loc_0076CCE8:
    Push(c, c.ecx);  // 0076CCE8 push ecx
    c.ecx = R32(c.ecx);  // 0076CCE9 mov ecx, [ecx]
    c.eax = c.esp;  // 0076CCEB mov eax, esp
    Push(c, 0x76C770u);  // 0076CCED push 0x76C770
    Push(c, 0x0u);  // 0076CCF2 push 0x00
    Push(c, 0x0u);  // 0076CCF4 push 0x00
    Push(c, 0x0u);  // 0076CCF6 push 0x00
    Push(c, 0x0u);  // 0076CCF8 push 0x00
    W32(c.eax, c.ecx);  // 0076CCFA mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0076CD01);  // 0076CCFC call 0x0011A910
    c.eax = R32(0x922078u);  // 0076CD01 mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 0076CD06 add esp, 0x18
    if (c.eax != 0) {  // 0076CD0B jz 0x0076CD12
        c.eax = c.eax + 0x4u;  // 0076CD0D add eax, 0x04
        goto loc_0076CD14;  // 0076CD10 jmp 0x0076CD14
    }
    c.eax = 0u;  // 0076CD12 xor eax, eax
loc_0076CD14:
    c.edx = R32(c.eax);  // 0076CD14 mov edx, [eax]
    Push(c, c.ecx);  // 0076CD16 push ecx
    c.ecx = c.esp;  // 0076CD17 mov ecx, esp
    Push(c, 0x769290u);  // 0076CD19 push 0x769290
    Push(c, 0x0u);  // 0076CD1E push 0x00
    Push(c, 0x0u);  // 0076CD20 push 0x00
    Push(c, 0x0u);  // 0076CD22 push 0x00
    Push(c, 0x0u);  // 0076CD24 push 0x00
    W32(c.ecx, c.edx);  // 0076CD26 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0076CD2D);  // 0076CD28 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0076CD2D add esp, 0x18
    c.esi = Pop(c);  // 0076CD30 pop esi
    return Ret(c);  // 0076CD31 ret
}

// BroLvl_buchholz_OpenBarnDoorsForTankB (0076CD40): calls BroLvl_buchholz_OpenBarnDoorsForTank
void BroLvl_buchholz_OpenBarnDoorsForTankB(X86Context& c) {
    Push(c, c.ecx);  // 0076CD40 push ecx
    c.eax = c.esp;  // 0076CD41 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 0076CD43 mov byte ptr [eax], 0x01
    CallAt(c, 0x00769390, 0x0076CD4B);  // 0076CD46 call 0x00769390
    c.ecx = Pop(c);  // 0076CD4B pop ecx
    return Ret(c);  // 0076CD4C ret
}

// BroLvl_buchholz_Ev5BarnShutterLeftThread (0076CD50): calls Scr_StartThread_ent_ent_i_i_b_BUCHHOLZ ("ev5_barn_shutter_left", "ev5_barn_shutter_right"); in an SEH frame, its script strings released
void BroLvl_buchholz_Ev5BarnShutterLeftThread(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0076CD50 push 0xFFFFFFFF
    Push(c, 0x36844Du);  // 0076CD52 push 0x36844D
    c.eax = R32(c.fs_base);  // 0076CD57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076CD5D push eax
    W32(c.fs_base, c.esp);  // 0076CD5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0076CD65 sub esp, 0x08
    Push(c, c.ecx);  // 0076CD68 push ecx
    c.eax = c.esp;  // 0076CD69 mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 0076CD6B mov [esp+0x04], esp
    Push(c, c.ecx);  // 0076CD6F push ecx
    W32(c.eax, 0x91u);  // 0076CD70 mov dword ptr [eax], 0x91
    W32(c.esp + 0x8u, c.esp);  // 0076CD76 mov [esp+0x08], esp
    c.eax = c.esp;  // 0076CD7A mov eax, esp
    Push(c, c.ecx);  // 0076CD7C push ecx
    c.ecx = c.esp;  // 0076CD7D mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0076CD7F mov [esp+0x0C], esp
    Push(c, 0x820D00u);  // 0076CD83 push 0x820D00
    W32(c.eax, 0xAFu);  // 0076CD88 mov dword ptr [eax], 0xAF
    CallAt(c, 0x0011EB50, 0x0076CD93);  // 0076CD8E call 0x0011EB50
    Push(c, c.ecx);  // 0076CD93 push ecx
    c.ecx = c.esp;  // 0076CD94 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0076CD96 mov [esp+0x14], esp
    Push(c, 0x820CE8u);  // 0076CD9A push 0x820CE8
    W32(c.esp + 0x24u, 0x0u);  // 0076CD9F mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x0076CDAC);  // 0076CDA7 call 0x0011EB50
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0076CDAC mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0076B120, 0x0076CDB9);  // 0076CDB4 call 0x0076B120
    c.ecx = R32(c.esp + 0x18u);  // 0076CDB9 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 0076CDBD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x24u;  // 0076CDC4 add esp, 0x24
    return Ret(c);  // 0076CDC7 ret
}

// BroLvl_buchholz_Key4CED49F6CheckB (0076D140): calls ScrField_h4ced49f6_IsDefined, ScrField_Slot_4CED49F6, DynArray_Resize, ScrField_Slot_4CED49F6, PtrVector_Assign_PROLOGUE_45C270, ScrField_Slot_4CED49F6, DynArray_Resize, ScrField_Slot_4CED49F6, 0x76A7C0; in an SEH frame, its script strings released
void BroLvl_buchholz_Key4CED49F6CheckB(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0076D140 push 0xFFFFFFFF
    Push(c, 0x368471u);  // 0076D142 push 0x368471
    c.eax = R32(c.fs_base);  // 0076D147 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076D14D push eax
    W32(c.fs_base, c.esp);  // 0076D14E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0076D155 sub esp, 0x08
    Push(c, c.esi);  // 0076D158 push esi
    Push(c, c.edi);  // 0076D159 push edi
    c.edi = R32(c.esp + 0x24u);  // 0076D15A mov edi, [esp+0x24]
    Push(c, c.ecx);  // 0076D15E push ecx
    c.eax = c.esp;  // 0076D15F mov eax, esp
    W32(c.eax, c.edi);  // 0076D161 mov [eax], edi
    c.eax = c.esp + 0x28u;  // 0076D163 lea eax, [esp+0x28]
    W32(c.esp + 0xCu, c.esp);  // 0076D167 mov [esp+0x0C], esp
    Push(c, c.eax);  // 0076D16B push eax
    CallAt(c, 0x00146B30, 0x0076D171);  // 0076D16C call 0x00146B30
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0076D171 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0076D173 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0076D27B;  // 0076D178 jz 0x0076D27B
    c.ecx = R32(0x922078u);  // 0076D17E mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x6ECu);  // 0076D184 mov edx, [ecx+0x6EC]
    Push(c, c.edx);  // 0076D18A push edx
    CallAt(c, R32(0x922214u), 0x0076D191);  // 0076D18B call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0076D191 add esp, 0x04
    if (c.eax == 0) goto loc_0076D263;  // 0076D196 jz 0x0076D263
    Push(c, c.ecx);  // 0076D19C push ecx
    c.eax = c.esp;  // 0076D19D mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0076D19F mov [esp+0x0C], esp
    W32(c.eax, c.edi);  // 0076D1A3 mov [eax], edi
    CallAt(c, 0x00146B00, 0x0076D1AA);  // 0076D1A5 call 0x00146B00
    c.esi = c.eax;  // 0076D1AA mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0076D1AC mov eax, [esi+0x08]
    c.esp = c.esp + 0x4u;  // 0076D1AF add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 0076D1B4 jnbe 0x0076D1C1
        Push(c, 0x4u);  // 0076D1B6 push 0x04
        Push(c, 0x1u);  // 0076D1B8 push 0x01
        c.ecx = c.esi;  // 0076D1BA mov ecx, esi
        CallAt(c, 0x00015A90, 0x0076D1C1);  // 0076D1BC call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0076D1C1 mov esi, [esi]
    c.eax = R32(0x922078u);  // 0076D1C3 mov eax, [0x00922078]
    c.esi = R32(c.esi);  // 0076D1C8 mov esi, [esi]
    if (c.esi != R32(c.eax + 0x6ECu)) goto loc_0076D263;  // 0076D1D0 jnz 0x0076D263
    Push(c, c.ecx);  // 0076D1D6 push ecx
    c.eax = c.esp;  // 0076D1D7 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0076D1D9 mov [esp+0x0C], esp
    W32(c.eax, c.edi);  // 0076D1DD mov [eax], edi
    CallAt(c, 0x00146B00, 0x0076D1E4);  // 0076D1DF call 0x00146B00
    c.esp = c.esp - 0x8u;  // 0076D1E4 sub esp, 0x08
    c.ecx = c.esp;  // 0076D1E7 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0076D1E9 mov [esp+0x14], esp
    Push(c, c.eax);  // 0076D1ED push eax
    W32(c.ecx, 0x0u);  // 0076D1EE mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 0076D1F4 mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 0076D1FB mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x0076D207);  // 0076D202 call 0x0045C270
    Push(c, c.ecx);  // 0076D207 push ecx
    c.eax = c.esp;  // 0076D208 mov eax, esp
    W32(c.esp + 0x28u, 0x0u);  // 0076D20A mov dword ptr [esp+0x28], 0x00
    W32(c.esp + 0x1Cu, c.esp);  // 0076D212 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 0076D216 mov [eax], edi
    CallAt(c, 0x00146B00, 0x0076D21D);  // 0076D218 call 0x00146B00
    c.esi = c.eax;  // 0076D21D mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0076D21F mov eax, [esi+0x08]
    c.esp = c.esp + 0x4u;  // 0076D222 add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 0076D227 jnbe 0x0076D234
        Push(c, 0x4u);  // 0076D229 push 0x04
        Push(c, 0x1u);  // 0076D22B push 0x01
        c.ecx = c.esi;  // 0076D22D mov ecx, esi
        CallAt(c, 0x00015A90, 0x0076D234);  // 0076D22F call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0076D234 mov esi, [esi]
    Push(c, c.ecx);  // 0076D236 push ecx
    c.ecx = R32(c.esi);  // 0076D237 mov ecx, [esi]
    c.eax = c.esp;  // 0076D239 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0076D23B mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0076D23F push ecx
    W32(c.eax, c.ecx);  // 0076D240 mov [eax], ecx
    c.eax = c.esp;  // 0076D242 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0076D244 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 0076D248 mov [eax], edi
    CallAt(c, 0x00146B00, 0x0076D24F);  // 0076D24A call 0x00146B00
    c.esp = c.esp + 0x4u;  // 0076D24F add esp, 0x04
    Push(c, c.eax);  // 0076D252 push eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0076D253 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0076A7C0, 0x0076D260);  // 0076D25B call 0x0076A7C0
    c.esp = c.esp + 0x14u;  // 0076D260 add esp, 0x14
loc_0076D263:
    c.eax = R32(c.esp + 0x20u);  // 0076D263 mov eax, [esp+0x20]
    W8(c.eax, uint8_t(0x1u));  // 0076D267 mov byte ptr [eax], 0x01
    c.ecx = R32(c.esp + 0x10u);  // 0076D26A mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0076D26E mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0076D275 pop edi
    c.esi = Pop(c);  // 0076D276 pop esi
    c.esp = c.esp + 0x14u;  // 0076D277 add esp, 0x14
    return Ret(c);  // 0076D27A ret
loc_0076D27B:
    c.eax = R32(c.esp + 0x20u);  // 0076D27B mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x10u);  // 0076D27F mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0076D283 pop edi
    W8(c.eax, uint8_t(0x0u));  // 0076D284 mov byte ptr [eax], 0x00
    W32(c.fs_base, c.ecx);  // 0076D287 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0076D28E pop esi
    c.esp = c.esp + 0x14u;  // 0076D28F add esp, 0x14
    return Ret(c);  // 0076D292 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(007601B0) { decomp::BroLvl_buchholz_StartFromSkiptoCvar(ctx); }
DECOMP_FUNC(00760280) { decomp::BroLvl_buchholz_SetObjectiveDone(ctx); }
DECOMP_FUNC(00760770) { decomp::BroLvl_buchholz_PtrArray_RemoveValue(ctx); }
DECOMP_FUNC(00760A70) { decomp::BroLvl_buchholz_EntSet29C(ctx); }
DECOMP_FUNC(00760A90) { decomp::BroLvl_buchholz_ReadLevelWord922078(ctx); }
DECOMP_FUNC(00760AB0) { decomp::BroLvl_buchholz_KeyCE29C482Origin(ctx); }
DECOMP_FUNC(00760ED0) { decomp::BroLvl_buchholz_NotifyABBC237F_Flag90D(ctx); }
DECOMP_FUNC(00760F00) { decomp::BroLvl_buchholz_NotifyB3860EC8_Flag90F(ctx); }
DECOMP_FUNC(00760F30) { decomp::BroLvl_buchholz_NotifyF3860EC9_Flag911(ctx); }
DECOMP_FUNC(00760F60) { decomp::BroLvl_buchholz_Notify73860EC9_Flag913(ctx); }
DECOMP_FUNC(00760F90) { decomp::BroLvl_buchholz_ActorSetRef12a0(ctx); }
DECOMP_FUNC(007610C0) { decomp::BroLvl_buchholz_KeyCE29C482OriginB(ctx); }
DECOMP_FUNC(00761270) { decomp::BroLvl_buchholz_Notify6651B4F0_Flag8A4(ctx); }
DECOMP_FUNC(007612A0) { decomp::BroLvl_buchholz_Notify6051B4F0_Flag8A5(ctx); }
DECOMP_FUNC(007612D0) { decomp::BroLvl_buchholz_SetSentientInt30Float18(ctx); }
DECOMP_FUNC(00761340) { decomp::BroLvl_buchholz_Actor_SetAllowedStances(ctx); }
DECOMP_FUNC(00761380) { decomp::BroLvl_buchholz_NiceWorkDialog(ctx); }
DECOMP_FUNC(00761740) { decomp::BroLvl_buchholz_SpawnOriginForward(ctx); }
DECOMP_FUNC(00761B90) { decomp::BroLvl_buchholz_GetEntArray(ctx); }
DECOMP_FUNC(00761BF0) { decomp::BroLvl_buchholz_GetNode(ctx); }
DECOMP_FUNC(00761C70) { decomp::BroLvl_buchholz_GetVehicleNodeByTargetname(ctx); }
DECOMP_FUNC(00761CF0) { decomp::BroLvl_buchholz_GetVehicleNode(ctx); }
DECOMP_FUNC(00761D60) { decomp::BroLvl_buchholz_SetEntFlag4000000(ctx); }
DECOMP_FUNC(00762650) { decomp::BroLvl_buchholz_DirectionBetween(ctx); }
DECOMP_FUNC(007628F0) { decomp::BroLvl_buchholz_DamageByHealth(ctx); }
DECOMP_FUNC(00762B10) { decomp::BroLvl_buchholz_HudFadeAlpha(ctx); }
DECOMP_FUNC(00763240) { decomp::LevelScript_buchholz_AnimHandles_buchholz_building(ctx); }
DECOMP_FUNC(00763310) { decomp::LevelScript_buchholz_AnimHandle_GetSet(ctx); }
DECOMP_FUNC(00763390) { decomp::LevelScript_buchholz_AnimHandle_Lookup(ctx); }
DECOMP_FUNC(007640B0) { decomp::BroLvl_buchholz_DeathDialogCheck(ctx); }
DECOMP_FUNC(007644C0) { decomp::BroLvl_buchholz_KickDoor(ctx); }
DECOMP_FUNC(00764770) { decomp::BroLvl_buchholz_SetSpeedAndThreadEntEnt(ctx); }
DECOMP_FUNC(007647D0) { decomp::BroLvl_buchholz_SetSpeedAndThreadEnt(ctx); }
DECOMP_FUNC(00764830) { decomp::BroLvl_buchholz_StartEntFloatThread(ctx); }
DECOMP_FUNC(007649F0) { decomp::BroLvl_buchholz_EndOnSetSpeed(ctx); }
DECOMP_FUNC(00764A50) { decomp::BroLvl_buchholz_NotifyA79D83C5(ctx); }
DECOMP_FUNC(00764E40) { decomp::BroLvl_buchholz_GetEntArrayFirst(ctx); }
DECOMP_FUNC(00764EB0) { decomp::BroLvl_buchholz_GetNodeByTargetname(ctx); }
DECOMP_FUNC(00764F30) { decomp::BroLvl_buchholz_EndOnGetOrigin(ctx); }
DECOMP_FUNC(007650D0) { decomp::BroLvl_buchholz_StartEntFloatBoolThreadA(ctx); }
DECOMP_FUNC(00765130) { decomp::BroLvl_buchholz_StartEntFloatBoolThreadB(ctx); }
DECOMP_FUNC(00765190) { decomp::BroLvl_buchholz_StartEntFloatBoolThreadC(ctx); }
DECOMP_FUNC(007651F0) { decomp::BroLvl_buchholz_StartEntFloatBoolThreadD(ctx); }
DECOMP_FUNC(007652D0) { decomp::BroLvl_buchholz_DirectionFromOrigin(ctx); }
DECOMP_FUNC(00765510) { decomp::BroLvl_buchholz_SpawnScriptOrigin(ctx); }
DECOMP_FUNC(00765F90) { decomp::BroLvl_buchholz_GarbageEnts(ctx); }
DECOMP_FUNC(007669E0) { decomp::BroLvl_buchholz_SetSightFlagsLoop(ctx); }
DECOMP_FUNC(00766A24) { decomp::BroLvl_buchholz_SetSightFlagsLoopTail(ctx); }
DECOMP_FUNC(00766A2D) { decomp::BroLvl_buchholz_SetSightFlagsLoopTailB(ctx); }
DECOMP_FUNC(00766BA0) { decomp::BroLvl_buchholz_SetSightFlagsAndFloat18(ctx); }
DECOMP_FUNC(00766D20) { decomp::BroLvl_buchholz_ResetIntArray(ctx); }
DECOMP_FUNC(00767270) { decomp::BroLvl_buchholz_PushAndSetSightFlags(ctx); }
DECOMP_FUNC(00767300) { decomp::BroLvl_buchholz_SentientsInArray(ctx); }
DECOMP_FUNC(00767328) { decomp::BroLvl_buchholz_SetGoalEntityLoopTail(ctx); }
DECOMP_FUNC(00767380) { decomp::BroLvl_buchholz_SetSightFlagsLoopB(ctx); }
DECOMP_FUNC(00767440) { decomp::BroLvl_buchholz_FollowTankAiSettings(ctx); }
DECOMP_FUNC(00767489) { decomp::BroLvl_buchholz_WalkDistLoopTail(ctx); }
DECOMP_FUNC(00767E00) { decomp::BroLvl_buchholz_KellyToIgcNode(ctx); }
DECOMP_FUNC(007688A0) { decomp::BroLvl_buchholz_SentientsSetSightFlags(ctx); }
DECOMP_FUNC(00768B90) { decomp::BroLvl_buchholz_SwapSherman2bModels(ctx); }
DECOMP_FUNC(00769140) { decomp::BroLvl_buchholz_NotifyBarnChain1(ctx); }
DECOMP_FUNC(00769350) { decomp::BroLvl_buchholz_NotifySpawnFinalWave(ctx); }
DECOMP_FUNC(00769390) { decomp::BroLvl_buchholz_OpenBarnDoorsForTank(ctx); }
DECOMP_FUNC(007696E0) { decomp::BroLvl_buchholz_Ev5BarnDoor2RightThread(ctx); }
DECOMP_FUNC(00769A80) { decomp::BroLvl_buchholz_EndOnHasWeapon(ctx); }
DECOMP_FUNC(0076A000) { decomp::BroLvl_buchholz_RandomHealth(ctx); }
DECOMP_FUNC(0076A350) { decomp::Scr_StartThread_ent_BUCHHOLZ(ctx); }
DECOMP_FUNC(0076A620) { decomp::BroLvl_buchholz_Key4CED49F6Check(ctx); }
DECOMP_FUNC(0076A730) { decomp::BroLvl_buchholz_ValidEntsLoop(ctx); }
DECOMP_FUNC(0076A7C0) { decomp::BroLvl_buchholz_ValidEntsFree(ctx); }
DECOMP_FUNC(0076A930) { decomp::BroLvl_buchholz_AllowedStancesLoopA(ctx); }
DECOMP_FUNC(0076A94A) { decomp::BroLvl_buchholz_AllowedStancesLoopATail(ctx); }
DECOMP_FUNC(0076A9A0) { decomp::BroLvl_buchholz_AllowedStancesLoopB(ctx); }
DECOMP_FUNC(0076AA10) { decomp::BroLvl_buchholz_AllowedStancesLoopC(ctx); }
DECOMP_FUNC(0076AA80) { decomp::BroLvl_buchholz_AllowedStancesLoopD(ctx); }
DECOMP_FUNC(0076AB20) { decomp::BroLvl_buchholz_AllowedStancesLoopE(ctx); }
DECOMP_FUNC(0076ABC0) { decomp::BroLvl_buchholz_AllowedStancesLoopF(ctx); }
DECOMP_FUNC(0076AC60) { decomp::BroLvl_buchholz_NotifyLoop(ctx); }
DECOMP_FUNC(0076AD00) { decomp::BroLvl_buchholz_AxisLoop(ctx); }
DECOMP_FUNC(0076AE60) { decomp::BroLvl_buchholz_SetFloat18Loop(ctx); }
DECOMP_FUNC(0076B120) { decomp::Scr_StartThread_ent_ent_i_i_b_BUCHHOLZ(ctx); }
DECOMP_FUNC(0076B200) { decomp::Scr_StartThread_ent_ent_i_i_b_BUCHHOLZ_2(ctx); }
DECOMP_FUNC(0076B2F0) { decomp::Scr_StartThread_ent_ent_i_i_b_BUCHHOLZ_3(ctx); }
DECOMP_FUNC(0076B3E0) { decomp::Scr_StartThread_ent_ent_i_i_b_BUCHHOLZ_4(ctx); }
DECOMP_FUNC(0076B4D0) { decomp::BroLvl_buchholz_OriginsLoop(ctx); }
DECOMP_FUNC(0076B508) { decomp::BroLvl_buchholz_OriginsLoopTail(ctx); }
DECOMP_FUNC(0076B630) { decomp::BroLvl_buchholz_PrintScriptMessage(ctx); }
DECOMP_FUNC(0076B6E0) { decomp::BroLvl_buchholz_PrintScriptMessageB(ctx); }
DECOMP_FUNC(0076B780) { decomp::BroLvl_buchholz_GetSpawnedEnts(ctx); }
DECOMP_FUNC(0076B850) { decomp::BroLvl_buchholz_RandomSpawnedEnt(ctx); }
DECOMP_FUNC(0076B910) { decomp::BroLvl_buchholz_NodeSetSightFlags(ctx); }
DECOMP_FUNC(0076BDB0) { decomp::BroLvl_buchholz_Ev11FinalPanzerGuys(ctx); }
DECOMP_FUNC(0076CC90) { decomp::BroLvl_buchholz_KeyTableFlagCheck(ctx); }
DECOMP_FUNC(0076CD40) { decomp::BroLvl_buchholz_OpenBarnDoorsForTankB(ctx); }
DECOMP_FUNC(0076CD50) { decomp::BroLvl_buchholz_Ev5BarnShutterLeftThread(ctx); }
DECOMP_FUNC(0076D140) { decomp::BroLvl_buchholz_Key4CED49F6CheckB(ctx); }
