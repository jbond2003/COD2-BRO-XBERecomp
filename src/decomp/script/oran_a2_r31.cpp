// script / ORAN mission section, agent 2 round 31: oran level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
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

// BroLvl_oran_SpawnConvoyVehicle (00489910): calls Scr_HashScriptString ("spawned_vehicle"), the script interface's GScr_FindZone ("convoy1", "oran_Vehicles", "m3a1_troop", "v_m3a1_halftrack_troop_desert"), the script interface's GScr_SpawnVehicle, DynArray_PushBack, Scr_StartThread_ent_ORAN, the script interface's GScr_SpawnVehicle ("m3a1_troop", "m3a1_75mm", "v_m3a1_halftrack_75mm"), DynArray_PushBack, Scr_StartThread_ent_ORAN, the script interface's GScr_FindZone ("m3a1_75mm", "oran_Vehicles", "m3a1_troop_player", "v_m3a1_halftrack_troop_desert"), the script interface's GScr_SpawnVehicle, DynArray_PushBack, Scr_StartThread_ent_ORAN, the script interface's GScr_FindZone ("m3a1_troop_player", "oran_Vehicles", "m3a1_troop_oran", "v_m3a1_halftrack_troop_desert"), ScrIface_Call2FC, DynArray_PushBack, Scr_StartThread_ent_ORAN, ScrField_vehicletype ("m3a1_troop_oran"); in an SEH frame, its script strings released
void BroLvl_oran_SpawnConvoyVehicle(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 00489910 push 0xFFFFFFFF
    Push(c, 0x3413F8u);  // 00489912 push 0x3413F8
    c.eax = R32(c.fs_base);  // 00489917 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048991D push eax
    W32(c.fs_base, c.esp);  // 0048991E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00489925 sub esp, 0x24
    Push(c, c.ebx);  // 00489928 push ebx
    Push(c, c.esi);  // 00489929 push esi
    Push(c, c.edi);  // 0048992A push edi
    c.eax = R32(c.esp + 0x44u);  // 0048992B mov eax, [esp+0x44]
    ua = c.eax;
    c.ebx = 0x1u;  // 00489931 mov ebx, 0x01
    W32(c.esp + 0x38u, c.ebx);  // 00489936 mov [esp+0x38], ebx
    if (ua == 0) goto loc_00489E3B;  // 0048993A jz 0x00489E3B
    c.eax = R32(c.esp + 0x48u);  // 00489940 mov eax, [esp+0x48]
    if (c.eax == 0) {  // 00489946 jnz 0x00489956
        Push(c, 0x7FAC0Cu);  // 00489948 push 0x7FAC0C
        c.ecx = c.esp + 0x4Cu;  // 0048994D lea ecx, [esp+0x4C]
        CallAt(c, 0x0011DD20, 0x00489956);  // 00489951 call 0x0011DD20
    }
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 00489956 movss xmm1, dword ptr [esp+0x4C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0048995C movss xmm0, dword ptr [0x00922EB8]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.xmm[1] = X86Xmm{};  // 00489967 xorps xmm1, xmm1
    SetHigh8(c.eax, LahfOf(fa, fb));  // 0048996A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004899B8;  // 0048996E jp 0x004899B8
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 00489970 movss xmm2, dword ptr [esp+0x50]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 00489979 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004899B8;  // 0048997D jp 0x004899B8
    LoadSS(c, 2, R32(c.esp + 0x54u));  // 0048997F movss xmm2, dword ptr [esp+0x54]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 00489988 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_004899B8;  // 0048998C jp 0x004899B8
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0048998E movss [esp+0x24], xmm1
    c.ecx = R32(c.esp + 0x24u);  // 00489994 mov ecx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00489998 movss [esp+0x28], xmm1
    c.edx = R32(c.esp + 0x28u);  // 0048999E mov edx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 004899A2 movss [esp+0x2C], xmm1
    c.eax = R32(c.esp + 0x2Cu);  // 004899A8 mov eax, [esp+0x2C]
    W32(c.esp + 0x4Cu, c.ecx);  // 004899AC mov [esp+0x4C], ecx
    W32(c.esp + 0x50u, c.edx);  // 004899B0 mov [esp+0x50], edx
    W32(c.esp + 0x54u, c.eax);  // 004899B4 mov [esp+0x54], eax
loc_004899B8:
    LoadSS(c, 2, R32(c.esp + 0x58u));  // 004899B8 movss xmm2, dword ptr [esp+0x58]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 004899C1 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00489A0F;  // 004899C5 jp 0x00489A0F
    LoadSS(c, 2, R32(c.esp + 0x5Cu));  // 004899C7 movss xmm2, dword ptr [esp+0x5C]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 004899D0 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00489A0F;  // 004899D4 jp 0x00489A0F
    LoadSS(c, 2, R32(c.esp + 0x60u));  // 004899D6 movss xmm2, dword ptr [esp+0x60]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 004899DF lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00489A0F;  // 004899E3 jp 0x00489A0F
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 004899E5 movss [esp+0x24], xmm1
    c.ecx = R32(c.esp + 0x24u);  // 004899EB mov ecx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 004899EF movss [esp+0x28], xmm1
    c.edx = R32(c.esp + 0x28u);  // 004899F5 mov edx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 004899F9 movss [esp+0x2C], xmm1
    c.eax = R32(c.esp + 0x2Cu);  // 004899FF mov eax, [esp+0x2C]
    W32(c.esp + 0x58u, c.ecx);  // 00489A03 mov [esp+0x58], ecx
    W32(c.esp + 0x5Cu, c.edx);  // 00489A07 mov [esp+0x5C], edx
    W32(c.esp + 0x60u, c.eax);  // 00489A0B mov [esp+0x60], eax
loc_00489A0F:
    c.ecx = c.esp + 0x44u;  // 00489A0F lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00489A13 push ecx
    c.edx = c.esp + 0x14u;  // 00489A14 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00489A18 push edx
    CallAt(c, 0x0011D8B0, 0x00489A1E);  // 00489A19 call 0x0011D8B0
    c.eax = c.esp + 0x50u;  // 00489A1E lea eax, [esp+0x50]
    Push(c, 0x7FA470u);  // 00489A22 push 0x7FA470
    Push(c, c.eax);  // 00489A27 push eax
    CallAt(c, 0x0011D7C0, 0x00489A2D);  // 00489A28 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00489A2D add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 00489A32 jz 0x00489A41
        W32(c.esp + 0x10u, 0xC4823Fu);  // 00489A34 mov dword ptr [esp+0x10], 0xC4823F
        goto loc_00489C15;  // 00489A3C jmp 0x00489C15
    }
    c.eax = R32(c.esp + 0x10u);  // 00489A41 mov eax, [esp+0x10]
    if (c.eax == 0x53C4DEA5u) {  // 00489A4A jnz 0x00489B38
        Push(c, 0x7F8DA8u);  // 00489A50 push 0x7F8DA8
        c.ecx = c.esp + 0x20u;  // 00489A55 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x00489A5E);  // 00489A59 call 0x0011EB50
        Push(c, 0x7FAC00u);  // 00489A5E push 0x7FAC00
        c.ecx = c.esp + 0x1Cu;  // 00489A63 lea ecx, [esp+0x1C]
        W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 00489A67 mov byte ptr [esp+0x3C], 0x02
        CallAt(c, 0x0011EB50, 0x00489A71);  // 00489A6C call 0x0011EB50
        Push(c, 0x7FA2C4u);  // 00489A71 push 0x7FA2C4
        c.ecx = c.esp + 0x18u;  // 00489A76 lea ecx, [esp+0x18]
        W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 00489A7A mov byte ptr [esp+0x3C], 0x03
        CallAt(c, 0x0011EB50, 0x00489A84);  // 00489A7F call 0x0011EB50
        c.ecx = c.esp + 0x1Cu;  // 00489A84 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00489A88 push ecx
        W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 00489A89 mov byte ptr [esp+0x3C], 0x04
        CallAt(c, R32(0x922494u), 0x00489A94);  // 00489A8E call [0x00922494]
        Push(c, c.eax);  // 00489A94 push eax
        c.edx = c.esp + 0x60u;  // 00489A95 lea edx, [esp+0x60]
        Push(c, c.edx);  // 00489A99 push edx
        c.eax = c.esp + 0x58u;  // 00489A9A lea eax, [esp+0x58]
        Push(c, c.eax);  // 00489A9E push eax
        c.ecx = c.esp + 0x28u;  // 00489A9F lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 00489AA3 push ecx
        c.edx = c.esp + 0x5Cu;  // 00489AA4 lea edx, [esp+0x5C]
        Push(c, c.edx);  // 00489AA8 push edx
        c.eax = c.esp + 0x2Cu;  // 00489AA9 lea eax, [esp+0x2C]
        Push(c, c.eax);  // 00489AAD push eax
        CallAt(c, R32(0x9222FCu), 0x00489AB4);  // 00489AAE call [0x009222FC]
        c.esi = c.eax;  // 00489AB4 mov esi, eax
        c.esp = c.esp + 0x1Cu;  // 00489AB6 add esp, 0x1C
        c.ecx = c.esp + 0x14u;  // 00489AB9 lea ecx, [esp+0x14]
        W32(c.esp + 0xCu, c.esi);  // 00489ABD mov [esp+0x0C], esi
        W8(c.esp + 0x38u, uint8_t(0x3u));  // 00489AC1 mov byte ptr [esp+0x38], 0x03
        CallAt(c, 0x0011D640, 0x00489ACB);  // 00489AC6 call 0x0011D640
        c.ecx = c.esp + 0x18u;  // 00489ACB lea ecx, [esp+0x18]
        W8(c.esp + 0x38u, uint8_t(0x2u));  // 00489ACF mov byte ptr [esp+0x38], 0x02
        CallAt(c, 0x0011D640, 0x00489AD9);  // 00489AD4 call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 00489AD9 lea ecx, [esp+0x1C]
        W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00489ADD mov byte ptr [esp+0x38], bl
        CallAt(c, 0x0011D640, 0x00489AE6);  // 00489AE1 call 0x0011D640
        c.ecx = R32(0x921D04u);  // 00489AE6 mov ecx, [0x00921D04]
        c.edx = c.esp + 0xCu;  // 00489AEC lea edx, [esp+0x0C]
        c.ecx = c.ecx + 0x790u;  // 00489AF0 add ecx, 0x790
        Push(c, c.edx);  // 00489AF6 push edx
        CallAt(c, 0x00015B50, 0x00489AFC);  // 00489AF7 call 0x00015B50
        c.eax = R32(0x921D04u);  // 00489AFC mov eax, [0x00921D04]
        c.ecx = R32(c.eax + 0x798u);  // 00489B01 mov ecx, [eax+0x798]
        c.edx = R32(c.eax + 0x790u);  // 00489B07 mov edx, [eax+0x790]
        c.eax = c.edx + c.ecx * 4 - 0x4u;  // 00489B0D lea eax, [edx+ecx*4-0x04]
        c.ecx = R32(c.esp + 0x64u);  // 00489B11 mov ecx, [esp+0x64]
        c.edx = R32(c.eax);  // 00489B15 mov edx, [eax]
        Push(c, c.ecx);  // 00489B17 push ecx
        Push(c, c.ecx);  // 00489B18 push ecx
        c.ecx = c.esp;  // 00489B19 mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 00489B1B mov [esp+0x24], esp
        W32(c.ecx, c.edx);  // 00489B1F mov [ecx], edx
        CallAt(c, 0x00489100, 0x00489B26);  // 00489B21 call 0x00489100
        c.esp = c.esp + 0x8u;  // 00489B26 add esp, 0x08
        Push(c, 0x7FAC00u);  // 00489B29 push 0x7FAC00
        Push(c, c.ecx);  // 00489B2E push ecx
        W32(c.esp + 0x24u, c.esp);  // 00489B2F mov [esp+0x24], esp
        goto loc_00489DEF;  // 00489B33 jmp 0x00489DEF
    }
    if (c.eax == 0x67D3085u) {  // 00489B3D jnz 0x00489C0A
        Push(c, 0x7FABF4u);  // 00489B43 push 0x7FABF4
        c.ecx = c.esp + 0x1Cu;  // 00489B48 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x00489B51);  // 00489B4C call 0x0011EB50
        Push(c, 0x7FA288u);  // 00489B51 push 0x7FA288
        c.ecx = c.esp + 0x20u;  // 00489B56 lea ecx, [esp+0x20]
        W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 00489B5A mov byte ptr [esp+0x3C], 0x05
        CallAt(c, 0x0011EB50, 0x00489B64);  // 00489B5F call 0x0011EB50
        c.eax = R32(0x921D04u);  // 00489B64 mov eax, [0x00921D04]
        c.eax = R32(c.eax + 0x988u);  // 00489B69 mov eax, [eax+0x988]
        Push(c, c.eax);  // 00489B6F push eax
        c.ecx = c.esp + 0x5Cu;  // 00489B70 lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 00489B74 push ecx
        c.edx = c.esp + 0x54u;  // 00489B75 lea edx, [esp+0x54]
        Push(c, c.edx);  // 00489B79 push edx
        c.eax = c.esp + 0x24u;  // 00489B7A lea eax, [esp+0x24]
        Push(c, c.eax);  // 00489B7E push eax
        c.ecx = c.esp + 0x58u;  // 00489B7F lea ecx, [esp+0x58]
        Push(c, c.ecx);  // 00489B83 push ecx
        c.edx = c.esp + 0x30u;  // 00489B84 lea edx, [esp+0x30]
        Push(c, c.edx);  // 00489B88 push edx
        W8(c.esp + 0x50u, uint8_t(0x6u));  // 00489B89 mov byte ptr [esp+0x50], 0x06
        CallAt(c, R32(0x9222FCu), 0x00489B94);  // 00489B8E call [0x009222FC]
        c.esi = c.eax;  // 00489B94 mov esi, eax
        c.esp = c.esp + 0x18u;  // 00489B96 add esp, 0x18
        c.ecx = c.esp + 0x1Cu;  // 00489B99 lea ecx, [esp+0x1C]
        W32(c.esp + 0xCu, c.esi);  // 00489B9D mov [esp+0x0C], esi
        W8(c.esp + 0x38u, uint8_t(0x5u));  // 00489BA1 mov byte ptr [esp+0x38], 0x05
        CallAt(c, 0x0011D640, 0x00489BAB);  // 00489BA6 call 0x0011D640
        c.ecx = c.esp + 0x18u;  // 00489BAB lea ecx, [esp+0x18]
        W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00489BAF mov byte ptr [esp+0x38], bl
        CallAt(c, 0x0011D640, 0x00489BB8);  // 00489BB3 call 0x0011D640
        c.ecx = R32(0x921D04u);  // 00489BB8 mov ecx, [0x00921D04]
        c.eax = c.esp + 0xCu;  // 00489BBE lea eax, [esp+0x0C]
        c.ecx = c.ecx + 0x790u;  // 00489BC2 add ecx, 0x790
        Push(c, c.eax);  // 00489BC8 push eax
        CallAt(c, 0x00015B50, 0x00489BCE);  // 00489BC9 call 0x00015B50
        c.eax = R32(0x921D04u);  // 00489BCE mov eax, [0x00921D04]
        c.ecx = R32(c.eax + 0x798u);  // 00489BD3 mov ecx, [eax+0x798]
        c.edx = R32(c.eax + 0x790u);  // 00489BD9 mov edx, [eax+0x790]
        c.eax = c.edx + c.ecx * 4 - 0x4u;  // 00489BDF lea eax, [edx+ecx*4-0x04]
        c.ecx = R32(c.esp + 0x64u);  // 00489BE3 mov ecx, [esp+0x64]
        c.edx = R32(c.eax);  // 00489BE7 mov edx, [eax]
        Push(c, c.ecx);  // 00489BE9 push ecx
        Push(c, c.ecx);  // 00489BEA push ecx
        c.ecx = c.esp;  // 00489BEB mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 00489BED mov [esp+0x24], esp
        W32(c.ecx, c.edx);  // 00489BF1 mov [ecx], edx
        CallAt(c, 0x00489100, 0x00489BF8);  // 00489BF3 call 0x00489100
        c.esp = c.esp + 0x8u;  // 00489BF8 add esp, 0x08
        Push(c, 0x7FABF4u);  // 00489BFB push 0x7FABF4
        Push(c, c.ecx);  // 00489C00 push ecx
        W32(c.esp + 0x24u, c.esp);  // 00489C01 mov [esp+0x24], esp
        goto loc_00489DEF;  // 00489C05 jmp 0x00489DEF
    }
    if (c.eax != 0xC4823Fu) goto loc_00489CFD;  // 00489C0F jnz 0x00489CFD
loc_00489C15:
    Push(c, 0x7F8DA8u);  // 00489C15 push 0x7F8DA8
    c.ecx = c.esp + 0x18u;  // 00489C1A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00489C23);  // 00489C1E call 0x0011EB50
    Push(c, 0x7FABE0u);  // 00489C23 push 0x7FABE0
    c.ecx = c.esp + 0x1Cu;  // 00489C28 lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t(0x7u));  // 00489C2C mov byte ptr [esp+0x3C], 0x07
    CallAt(c, 0x0011EB50, 0x00489C36);  // 00489C31 call 0x0011EB50
    Push(c, 0x7FA2C4u);  // 00489C36 push 0x7FA2C4
    c.ecx = c.esp + 0x20u;  // 00489C3B lea ecx, [esp+0x20]
    W8(c.esp + 0x3Cu, uint8_t(0x8u));  // 00489C3F mov byte ptr [esp+0x3C], 0x08
    CallAt(c, 0x0011EB50, 0x00489C49);  // 00489C44 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00489C49 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00489C4D push eax
    W8(c.esp + 0x3Cu, uint8_t(0x9u));  // 00489C4E mov byte ptr [esp+0x3C], 0x09
    CallAt(c, R32(0x922494u), 0x00489C59);  // 00489C53 call [0x00922494]
    Push(c, c.eax);  // 00489C59 push eax
    c.ecx = c.esp + 0x60u;  // 00489C5A lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 00489C5E push ecx
    c.edx = c.esp + 0x58u;  // 00489C5F lea edx, [esp+0x58]
    Push(c, c.edx);  // 00489C63 push edx
    c.eax = c.esp + 0x28u;  // 00489C64 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00489C68 push eax
    c.ecx = c.esp + 0x5Cu;  // 00489C69 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00489C6D push ecx
    c.edx = c.esp + 0x34u;  // 00489C6E lea edx, [esp+0x34]
    Push(c, c.edx);  // 00489C72 push edx
    CallAt(c, R32(0x9222FCu), 0x00489C79);  // 00489C73 call [0x009222FC]
    c.esi = c.eax;  // 00489C79 mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 00489C7B add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 00489C7E lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, c.esi);  // 00489C82 mov [esp+0x0C], esi
    W8(c.esp + 0x38u, uint8_t(0x8u));  // 00489C86 mov byte ptr [esp+0x38], 0x08
    CallAt(c, 0x0011D640, 0x00489C90);  // 00489C8B call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00489C90 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x7u));  // 00489C94 mov byte ptr [esp+0x38], 0x07
    CallAt(c, 0x0011D640, 0x00489C9E);  // 00489C99 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00489C9E lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00489CA2 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00489CAB);  // 00489CA6 call 0x0011D640
    c.ecx = R32(0x921D04u);  // 00489CAB mov ecx, [0x00921D04]
    c.eax = c.esp + 0xCu;  // 00489CB1 lea eax, [esp+0x0C]
    c.ecx = c.ecx + 0x790u;  // 00489CB5 add ecx, 0x790
    Push(c, c.eax);  // 00489CBB push eax
    CallAt(c, 0x00015B50, 0x00489CC1);  // 00489CBC call 0x00015B50
    c.eax = R32(0x921D04u);  // 00489CC1 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x798u);  // 00489CC6 mov ecx, [eax+0x798]
    c.edx = R32(c.eax + 0x790u);  // 00489CCC mov edx, [eax+0x790]
    c.eax = c.edx + c.ecx * 4 - 0x4u;  // 00489CD2 lea eax, [edx+ecx*4-0x04]
    c.ecx = R32(c.esp + 0x64u);  // 00489CD6 mov ecx, [esp+0x64]
    c.edx = R32(c.eax);  // 00489CDA mov edx, [eax]
    Push(c, c.ecx);  // 00489CDC push ecx
    Push(c, c.ecx);  // 00489CDD push ecx
    c.ecx = c.esp;  // 00489CDE mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00489CE0 mov [esp+0x24], esp
    W32(c.ecx, c.edx);  // 00489CE4 mov [ecx], edx
    CallAt(c, 0x00489100, 0x00489CEB);  // 00489CE6 call 0x00489100
    c.esp = c.esp + 0x8u;  // 00489CEB add esp, 0x08
    Push(c, 0x7FABE0u);  // 00489CEE push 0x7FABE0
    Push(c, c.ecx);  // 00489CF3 push ecx
    W32(c.esp + 0x24u, c.esp);  // 00489CF4 mov [esp+0x24], esp
    goto loc_00489DEF;  // 00489CF8 jmp 0x00489DEF
loc_00489CFD:
    if (c.eax != 0x8AF544AFu) goto loc_00489E3B;  // 00489D02 jnz 0x00489E3B
    Push(c, 0x7F8DA8u);  // 00489D08 push 0x7F8DA8
    c.ecx = c.esp + 0x18u;  // 00489D0D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00489D16);  // 00489D11 call 0x0011EB50
    Push(c, 0x7FABD0u);  // 00489D16 push 0x7FABD0
    c.ecx = c.esp + 0x1Cu;  // 00489D1B lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t(0xAu));  // 00489D1F mov byte ptr [esp+0x3C], 0x0A
    CallAt(c, 0x0011EB50, 0x00489D29);  // 00489D24 call 0x0011EB50
    Push(c, 0x7FA2C4u);  // 00489D29 push 0x7FA2C4
    c.ecx = c.esp + 0x20u;  // 00489D2E lea ecx, [esp+0x20]
    W8(c.esp + 0x3Cu, uint8_t(0xBu));  // 00489D32 mov byte ptr [esp+0x3C], 0x0B
    CallAt(c, 0x0011EB50, 0x00489D3C);  // 00489D37 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00489D3C lea eax, [esp+0x14]
    Push(c, c.eax);  // 00489D40 push eax
    W8(c.esp + 0x3Cu, uint8_t(0xCu));  // 00489D41 mov byte ptr [esp+0x3C], 0x0C
    CallAt(c, R32(0x922494u), 0x00489D4C);  // 00489D46 call [0x00922494]
    Push(c, c.eax);  // 00489D4C push eax
    c.ecx = c.esp + 0x60u;  // 00489D4D lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 00489D51 push ecx
    c.edx = c.esp + 0x58u;  // 00489D52 lea edx, [esp+0x58]
    Push(c, c.edx);  // 00489D56 push edx
    c.eax = c.esp + 0x28u;  // 00489D57 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00489D5B push eax
    c.ecx = c.esp + 0x5Cu;  // 00489D5C lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00489D60 push ecx
    c.edx = c.esp + 0x34u;  // 00489D61 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00489D65 push edx
    c.eax = c.esp + 0x3Cu;  // 00489D66 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00489D6A push eax
    CallAt(c, 0x0011A360, 0x00489D70);  // 00489D6B call 0x0011A360
    c.esi = R32(c.eax);  // 00489D70 mov esi, [eax]
    c.esp = c.esp + 0x20u;  // 00489D72 add esp, 0x20
    c.ecx = c.esp + 0x1Cu;  // 00489D75 lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, c.esi);  // 00489D79 mov [esp+0x0C], esi
    W8(c.esp + 0x38u, uint8_t(0xBu));  // 00489D7D mov byte ptr [esp+0x38], 0x0B
    CallAt(c, 0x0011D640, 0x00489D87);  // 00489D82 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00489D87 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0xAu));  // 00489D8B mov byte ptr [esp+0x38], 0x0A
    CallAt(c, 0x0011D640, 0x00489D95);  // 00489D90 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00489D95 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00489D99 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00489DA2);  // 00489D9D call 0x0011D640
    c.ecx = R32(0x921D04u);  // 00489DA2 mov ecx, [0x00921D04]
    c.edx = c.esp + 0xCu;  // 00489DA8 lea edx, [esp+0x0C]
    c.ecx = c.ecx + 0x790u;  // 00489DAC add ecx, 0x790
    Push(c, c.edx);  // 00489DB2 push edx
    CallAt(c, 0x00015B50, 0x00489DB8);  // 00489DB3 call 0x00015B50
    c.eax = R32(0x921D04u);  // 00489DB8 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x798u);  // 00489DBD mov ecx, [eax+0x798]
    c.edx = R32(c.eax + 0x790u);  // 00489DC3 mov edx, [eax+0x790]
    c.eax = c.edx + c.ecx * 4 - 0x4u;  // 00489DC9 lea eax, [edx+ecx*4-0x04]
    c.ecx = R32(c.esp + 0x64u);  // 00489DCD mov ecx, [esp+0x64]
    c.edx = R32(c.eax);  // 00489DD1 mov edx, [eax]
    Push(c, c.ecx);  // 00489DD3 push ecx
    Push(c, c.ecx);  // 00489DD4 push ecx
    c.ecx = c.esp;  // 00489DD5 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00489DD7 mov [esp+0x14], esp
    W32(c.ecx, c.edx);  // 00489DDB mov [ecx], edx
    CallAt(c, 0x00489100, 0x00489DE2);  // 00489DDD call 0x00489100
    c.esp = c.esp + 0x8u;  // 00489DE2 add esp, 0x08
    Push(c, 0x7FABD0u);  // 00489DE5 push 0x7FABD0
    Push(c, c.ecx);  // 00489DEA push ecx
    W32(c.esp + 0x14u, c.esp);  // 00489DEB mov [esp+0x14], esp
loc_00489DEF:
    c.eax = c.esp;  // 00489DEF mov eax, esp
    W32(c.eax, c.esi);  // 00489DF1 mov [eax], esi
    CallAt(c, 0x0018EC80, 0x00489DF8);  // 00489DF3 call 0x0018EC80
    c.ecx = c.eax;  // 00489DF8 mov ecx, eax
    c.esp = c.esp + 0x4u;  // 00489DFA add esp, 0x04
    CallAt(c, 0x0011DD20, 0x00489E02);  // 00489DFD call 0x0011DD20
    c.edi = R32(c.esp + 0x40u);  // 00489E02 mov edi, [esp+0x40]
    c.ecx = c.esp + 0x44u;  // 00489E06 lea ecx, [esp+0x44]
    W32(c.edi, c.esi);  // 00489E0A mov [edi], esi
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00489E0C mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x00489E16);  // 00489E11 call 0x0011D640
    c.ecx = c.esp + 0x48u;  // 00489E16 lea ecx, [esp+0x48]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00489E1A mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00489E27);  // 00489E22 call 0x0011D640
    c.eax = c.edi;  // 00489E27 mov eax, edi
    c.ecx = R32(c.esp + 0x30u);  // 00489E29 mov ecx, [esp+0x30]
    W32(c.fs_base, c.ecx);  // 00489E2D mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00489E34 pop edi
    c.esi = Pop(c);  // 00489E35 pop esi
    c.ebx = Pop(c);  // 00489E36 pop ebx
    c.esp = c.esp + 0x30u;  // 00489E37 add esp, 0x30
    return Ret(c);  // 00489E3A ret
loc_00489E3B:
    c.eax = R32(0x922E84u);  // 00489E3B mov eax, [0x00922E84]
    c.esi = R32(c.esp + 0x40u);  // 00489E40 mov esi, [esp+0x40]
    c.ecx = c.esp + 0x44u;  // 00489E44 lea ecx, [esp+0x44]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00489E48 mov byte ptr [esp+0x38], 0x00
    W32(c.esi, c.eax);  // 00489E4D mov [esi], eax
    CallAt(c, 0x0011D640, 0x00489E54);  // 00489E4F call 0x0011D640
    c.ecx = c.esp + 0x48u;  // 00489E54 lea ecx, [esp+0x48]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00489E58 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00489E65);  // 00489E60 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 00489E65 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 00489E69 pop edi
    c.eax = c.esi;  // 00489E6A mov eax, esi
    c.esi = Pop(c);  // 00489E6C pop esi
    W32(c.fs_base, c.ecx);  // 00489E6D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00489E74 pop ebx
    c.esp = c.esp + 0x30u;  // 00489E75 add esp, 0x30
    return Ret(c);  // 00489E78 ret
}

// BroLvl_oran_GetTime_ReserveEntries16 (0048ADC0): calls the script interface's GScr_GetTime, BroLvl_oran_ReserveEntries16 (2 times), ScrField_003BEA65_ORAN, BroLvl_oran_ReserveEntries16, the script interface's Scr_RandomInt (2 times), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_RandomInt, BroLvl_oran_ReserveEntries16, BroLvl_oran_FindTargetByName, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, BroLvl_oran_ReserveEntries16, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_GetString, BroLvl_oran_ReserveEntries16, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, BroLvl_oran_ReserveEntries16 (2 times); in an SEH frame, its script strings released
void BroLvl_oran_GetTime_ReserveEntries16(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0048ADC0 push 0xFFFFFFFF
    Push(c, 0x341499u);  // 0048ADC2 push 0x341499
    c.eax = R32(c.fs_base);  // 0048ADC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048ADCD push eax
    W32(c.fs_base, c.esp);  // 0048ADCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x90u;  // 0048ADD5 sub esp, 0x90
    Push(c, c.ebx);  // 0048ADDB push ebx
    Push(c, c.ebp);  // 0048ADDC push ebp
    Push(c, c.esi);  // 0048ADDD push esi
    c.ebp = 0u;  // 0048ADDE xor ebp, ebp
    Push(c, c.edi);  // 0048ADE0 push edi
    W32(c.esp + 0x18u, c.ebp);  // 0048ADE1 mov [esp+0x18], ebp
    c.eax = c.esp + 0x60u;  // 0048ADE5 lea eax, [esp+0x60]
    c.ecx = 0x10u;  // 0048ADE9 mov ecx, 0x10
    c.edi = c.edi;  // 0048ADEE mov edi, edi
loc_0048ADF0:
    c.edx = R32(0x922EC0u);  // 0048ADF0 mov edx, [0x00922EC0]
    W32(c.eax, c.edx);  // 0048ADF6 mov [eax], edx
    c.eax = c.eax + 0x4u;  // 0048ADF8 add eax, 0x04
    c.ecx = c.ecx - 1u;  // 0048ADFB dec ecx
    if (c.ecx != 0) goto loc_0048ADF0;  // 0048ADFC jnz 0x0048ADF0
    c.edi = 0u;  // 0048ADFE xor edi, edi
    W32(c.esp + 0x10u, c.edi);  // 0048AE00 mov [esp+0x10], edi
    c.eax = c.esp + 0x20u;  // 0048AE04 lea eax, [esp+0x20]
    c.ecx = 0x10u;  // 0048AE08 mov ecx, 0x10
    c.ecx = c.ecx;  // 0048AE0D lea ecx, [ecx]
loc_0048AE10:
    c.edx = R32(0x922EC0u);  // 0048AE10 mov edx, [0x00922EC0]
    W32(c.eax, c.edx);  // 0048AE16 mov [eax], edx
    c.eax = c.eax + 0x4u;  // 0048AE18 add eax, 0x04
    c.ecx = c.ecx - 1u;  // 0048AE1B dec ecx
    if (c.ecx != 0) goto loc_0048AE10;  // 0048AE1C jnz 0x0048AE10
    CallAt(c, R32(0x9223C4u), 0x0048AE24);  // 0048AE1E call [0x009223C4]
    c.esi = 0u;  // 0048AE24 xor esi, esi
    W32(c.esp + 0x14u, c.eax);  // 0048AE26 mov [esp+0x14], eax
    c.ebx = 0u;  // 0048AE2A xor ebx, ebx
    c.esp = c.esp;  // 0048AE2C lea esp, [esp]
loc_0048AE30:
    c.ecx = R32(0x921D04u);  // 0048AE30 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x9A4u);  // 0048AE36 mov eax, [ecx+0x9A4]
    c.edx = 0u;  // 0048AE3C xor edx, edx
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0048AE40 setl dl
    c.eax = c.edx;  // 0048AE43 mov eax, edx
    if (c.eax == 0) goto loc_0048AF57;  // 0048AE47 jz 0x0048AF57
    c.eax = 0u;  // 0048AE4D xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(0x10u)) ? 1u : 0u);  // 0048AE52 setl al
    if (c.eax == 0) goto loc_0048AF57;  // 0048AE57 jz 0x0048AF57
    c.eax = 0u;  // 0048AE5D xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0x10u)) ? 1u : 0u);  // 0048AE62 setl al
    if (c.eax == 0) goto loc_0048AF57;  // 0048AE67 jz 0x0048AF57
    c.eax = R32(c.ecx + 0x9A4u);  // 0048AE6D mov eax, [ecx+0x9A4]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x99Cu;  // 0048AE75 lea edi, [ecx+0x99C]
    if (ua >= ub) {  // 0048AE7B jb 0x0048AE8C
        c.eax = c.esi + 0x1u;  // 0048AE7D lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0048AE80 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0048AE83 push ecx
        Push(c, c.eax);  // 0048AE84 push eax
        c.ecx = c.edi;  // 0048AE85 mov ecx, edi
        CallAt(c, 0x004B0F70, 0x0048AE8C);  // 0048AE87 call 0x004B0F70
    }
    c.eax = R32(c.edi);  // 0048AE8C mov eax, [edi]
    c.ecx = R32(c.esp + 0x14u);  // 0048AE8E mov ecx, [esp+0x14]
    c.eax = c.eax + c.ebx;  // 0048AE92 add eax, ebx
    c.eax = R32(c.eax + 0x8u);  // 0048AE94 mov eax, [eax+0x08]
    c.eax = c.eax + 0x1388u;  // 0048AE97 add eax, 0x1388
    if (int32_t(c.ecx) > int32_t(c.eax)) {  // 0048AE9E jle 0x0048AEB6
        c.edi = R32(c.esp + 0x10u);  // 0048AEA0 mov edi, [esp+0x10]
        W32(c.esp + c.ebp * 4 + 0x60u, c.esi);  // 0048AEA4 mov [esp+ebp*4+0x60], esi
        c.ebp = c.ebp + 1u;  // 0048AEA8 inc ebp
        c.esi = c.esi + 1u;  // 0048AEA9 inc esi
        W32(c.esp + 0x18u, c.ebp);  // 0048AEAA mov [esp+0x18], ebp
        c.ebx = c.ebx + 0x10u;  // 0048AEAE add ebx, 0x10
        goto loc_0048AE30;  // 0048AEB1 jmp 0x0048AE30
    }
    c.edi = R32(0x921D04u);  // 0048AEB6 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x9A4u);  // 0048AEBC mov eax, [edi+0x9A4]
    c.edi = c.edi + 0x99Cu;  // 0048AEC2 add edi, 0x99C
    if (c.esi >= c.eax) {  // 0048AECA jb 0x0048AEDB
        c.eax = c.esi + 0x1u;  // 0048AECC lea eax, [esi+0x01]
        c.edx = c.eax + 0x3u;  // 0048AECF lea edx, [eax+0x03]
        Push(c, c.edx);  // 0048AED2 push edx
        Push(c, c.eax);  // 0048AED3 push eax
        c.ecx = c.edi;  // 0048AED4 mov ecx, edi
        CallAt(c, 0x004B0F70, 0x0048AEDB);  // 0048AED6 call 0x004B0F70
    }
    c.eax = R32(c.edi);  // 0048AEDB mov eax, [edi]
    c.ecx = R32(c.esp + 0x14u);  // 0048AEDD mov ecx, [esp+0x14]
    c.eax = c.eax + c.ebx;  // 0048AEE1 add eax, ebx
    c.eax = R32(c.eax + 0x8u);  // 0048AEE3 mov eax, [eax+0x08]
    c.eax = c.eax + 0x5DCu;  // 0048AEE6 add eax, 0x5DC
    if (int32_t(c.ecx) <= int32_t(c.eax)) goto loc_0048AF4A;  // 0048AEED jle 0x0048AF4A
    Push(c, c.ecx);  // 0048AEEF push ecx
    c.ecx = R32(c.esp + 0xB8u);  // 0048AEF0 mov ecx, [esp+0xB8]
    c.eax = c.esp;  // 0048AEF7 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0048AEF9 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0048AEFD mov [eax], ecx
    CallAt(c, 0x0046FF90, 0x0048AF04);  // 0048AEFF call 0x0046FF90
    c.edi = R32(0x921D04u);  // 0048AF04 mov edi, [0x00921D04]
    c.edi = c.edi + 0x99Cu;  // 0048AF0A add edi, 0x99C
    c.ebp = c.eax;  // 0048AF10 mov ebp, eax
    c.eax = R32(c.edi + 0x8u);  // 0048AF12 mov eax, [edi+0x08]
    c.esp = c.esp + 0x4u;  // 0048AF15 add esp, 0x04
    if (c.esi >= c.eax) {  // 0048AF1A jb 0x0048AF2B
        c.eax = c.esi + 0x1u;  // 0048AF1C lea eax, [esi+0x01]
        c.edx = c.eax + 0x3u;  // 0048AF1F lea edx, [eax+0x03]
        Push(c, c.edx);  // 0048AF22 push edx
        Push(c, c.eax);  // 0048AF23 push eax
        c.ecx = c.edi;  // 0048AF24 mov ecx, edi
        CallAt(c, 0x004B0F70, 0x0048AF2B);  // 0048AF26 call 0x004B0F70
    }
    c.eax = R32(c.edi);  // 0048AF2B mov eax, [edi]
    SetLow8(c.ecx, uint32_t(R8(c.ebp)));  // 0048AF2D mov cl, byte ptr [ebp]
    c.ebp = R32(c.esp + 0x18u);  // 0048AF30 mov ebp, [esp+0x18]
    c.eax = c.eax + c.ebx;  // 0048AF34 add eax, ebx
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x4u)));  // 0048AF36 mov al, byte ptr [eax+0x04]
    if ((c.eax & 0xFF) == (c.ecx & 0xFF)) goto loc_0048AF4A;  // 0048AF3B jz 0x0048AF4A
    c.eax = R32(c.esp + 0x10u);  // 0048AF3D mov eax, [esp+0x10]
    W32(c.esp + c.eax * 4 + 0x20u, c.esi);  // 0048AF41 mov [esp+eax*4+0x20], esi
    c.eax = c.eax + 1u;  // 0048AF45 inc eax
    W32(c.esp + 0x10u, c.eax);  // 0048AF46 mov [esp+0x10], eax
loc_0048AF4A:
    c.edi = R32(c.esp + 0x10u);  // 0048AF4A mov edi, [esp+0x10]
    c.esi = c.esi + 1u;  // 0048AF4E inc esi
    c.ebx = c.ebx + 0x10u;  // 0048AF4F add ebx, 0x10
    goto loc_0048AE30;  // 0048AF52 jmp 0x0048AE30
loc_0048AF57:
    c.eax = 0u;  // 0048AF57 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 0048AF5B setnle al
    if (c.eax == 0) goto loc_0048AFC7;  // 0048AF60 jz 0x0048AFC7
    Push(c, 0x2u);  // 0048AF62 push 0x02
    CallAt(c, R32(0x92222Cu), 0x0048AF6A);  // 0048AF64 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0048AF6A add esp, 0x04
    if (c.eax == 0) goto loc_0048AFC7;  // 0048AF6F jz 0x0048AFC7
    Push(c, c.edi);  // 0048AF71 push edi
    CallAt(c, R32(0x92222Cu), 0x0048AF78);  // 0048AF72 call [0x0092222C]
    c.ecx = R32(c.esp + 0xB8u);  // 0048AF78 mov ecx, [esp+0xB8]
    c.esi = R32(c.esp + c.eax * 4 + 0x24u);  // 0048AF7F mov esi, [esp+eax*4+0x24]
    Push(c, c.ecx);  // 0048AF83 push ecx
    CallAt(c, 0x0011DB20, 0x0048AF89);  // 0048AF84 call 0x0011DB20
    c.edi = c.eax;  // 0048AF89 mov edi, eax
    c.esp = c.esp + 0x8u;  // 0048AF8B add esp, 0x08
    if (c.edi == 0) {  // 0048AF90 jnz 0x0048AF97
        c.edi = 0x922E94u;  // 0048AF92 mov edi, 0x922E94
    }
    Push(c, 0x16257847u);  // 0048AF97 push 0x16257847
    c.ecx = c.edi;  // 0048AF9C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0048AFA3);  // 0048AF9E call 0x0011DB70
    if (c.eax == 0) {  // 0048AFA5 jnz 0x0048AFC2
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0048AFA7 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.edx & 0xFF)));  // 0048AFAD mov byte ptr [esp+0x10], dl
        c.eax = R32(c.esp + 0x10u);  // 0048AFB1 mov eax, [esp+0x10]
        Push(c, c.eax);  // 0048AFB5 push eax
        Push(c, 0x16257847u);  // 0048AFB6 push 0x16257847
        c.ecx = c.edi;  // 0048AFBB mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0048AFC2);  // 0048AFBD call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 0048AFC2 mov byte ptr [eax], 0x01
    goto loc_0048AFE4;  // 0048AFC5 jmp 0x0048AFE4
loc_0048AFC7:
    c.eax = 0u;  // 0048AFC7 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) > 0) ? 1u : 0u);  // 0048AFCB setnle al
    if (c.eax == 0) goto loc_0048B25D;  // 0048AFD0 jz 0x0048B25D
    Push(c, c.ebp);  // 0048AFD6 push ebp
    CallAt(c, R32(0x92222Cu), 0x0048AFDD);  // 0048AFD7 call [0x0092222C]
    c.esi = R32(c.esp + c.eax * 4 + 0x64u);  // 0048AFDD mov esi, [esp+eax*4+0x64]
    c.esp = c.esp + 0x4u;  // 0048AFE1 add esp, 0x04
loc_0048AFE4:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xB8u)));  // 0048AFE4 mov al, byte ptr [esp+0xB8]
    c.ebx = R32(0x921D04u);  // 0048AFEB mov ebx, [0x00921D04]
    c.ebx = c.ebx + 0x99Cu;  // 0048AFF1 add ebx, 0x99C
    ua = (c.eax & 0xFF);
    c.eax = R32(c.ebx + 0x8u);  // 0048AFF9 mov eax, [ebx+0x08]
    if (ua != 0) {  // 0048AFFC jz 0x0048B073
        if (c.esi >= c.eax) {  // 0048B000 jb 0x0048B011
            c.ecx = c.esi + 0x4u;  // 0048B002 lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 0048B005 push ecx
            c.edx = c.esi + 0x1u;  // 0048B006 lea edx, [esi+0x01]
            Push(c, c.edx);  // 0048B009 push edx
            c.ecx = c.ebx;  // 0048B00A mov ecx, ebx
            CallAt(c, 0x004B0F70, 0x0048B011);  // 0048B00C call 0x004B0F70
        }
        c.eax = R32(c.ebx);  // 0048B011 mov eax, [ebx]
        c.edi = c.esi;  // 0048B013 mov edi, esi
        c.edi = c.edi << 4u;  // 0048B015 shl edi, 0x04
        c.eax = c.eax + c.edi;  // 0048B018 add eax, edi
        c.eax = R32(c.eax);  // 0048B01A mov eax, [eax]
        Push(c, c.eax);  // 0048B01C push eax
        c.ecx = c.esp + 0x20u;  // 0048B01D lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0048B021 push ecx
        CallAt(c, 0x0046B8E0, 0x0048B027);  // 0048B022 call 0x0046B8E0
        c.edx = R32(c.esp + 0xBCu);  // 0048B027 mov edx, [esp+0xBC]
        c.ebp = R32(c.eax);  // 0048B02E mov ebp, [eax]
        Push(c, c.edx);  // 0048B030 push edx
        CallAt(c, 0x0011DB20, 0x0048B036);  // 0048B031 call 0x0011DB20
        c.ebx = c.eax;  // 0048B036 mov ebx, eax
        c.esp = c.esp + 0xCu;  // 0048B038 add esp, 0x0C
        if (c.ebx == 0) {  // 0048B03D jnz 0x0048B044
            c.ebx = 0x922E94u;  // 0048B03F mov ebx, 0x922E94
        }
        Push(c, 0x16257847u);  // 0048B044 push 0x16257847
        c.ecx = c.ebx;  // 0048B049 mov ecx, ebx
        CallAt(c, 0x0011DB70, 0x0048B050);  // 0048B04B call 0x0011DB70
        if (c.eax == 0) {  // 0048B052 jnz 0x0048B06E
            SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0048B054 mov al, byte ptr [0x00922ED0]
            W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 0048B059 mov byte ptr [esp+0x10], al
            c.ecx = R32(c.esp + 0x10u);  // 0048B05D mov ecx, [esp+0x10]
            Push(c, c.ecx);  // 0048B061 push ecx
            Push(c, 0x16257847u);  // 0048B062 push 0x16257847
            c.ecx = c.ebx;  // 0048B067 mov ecx, ebx
            CallAt(c, 0x0011EA10, 0x0048B06E);  // 0048B069 call 0x0011EA10
        }
        W8(c.eax, uint8_t(0x0u));  // 0048B06E mov byte ptr [eax], 0x00
        goto loc_0048B092;  // 0048B071 jmp 0x0048B092
    }
    if (c.esi >= c.eax) {  // 0048B075 jb 0x0048B086
        c.edx = c.esi + 0x4u;  // 0048B077 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0048B07A push edx
        c.eax = c.esi + 0x1u;  // 0048B07B lea eax, [esi+0x01]
        Push(c, c.eax);  // 0048B07E push eax
        c.ecx = c.ebx;  // 0048B07F mov ecx, ebx
        CallAt(c, 0x004B0F70, 0x0048B086);  // 0048B081 call 0x004B0F70
    }
    c.eax = R32(c.ebx);  // 0048B086 mov eax, [ebx]
    c.edi = c.esi;  // 0048B088 mov edi, esi
    c.edi = c.edi << 4u;  // 0048B08A shl edi, 0x04
    c.ebp = R32(c.eax + c.edi * 1);  // 0048B08D mov ebp, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0048B090 add eax, edi
loc_0048B092:
    LoadSS(c, 0, R32(0x922EACu));  // 0048B092 movss xmm0, dword ptr [0x00922EAC]
    Push(c, 0x14u);  // 0048B09A push 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0048B09C movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x0048B0A8);  // 0048B0A2 call [0x00922928]
    c.ebx = R32(c.esp + 0xB8u);  // 0048B0A8 mov ebx, [esp+0xB8]
    c.esp = c.esp + 0x4u;  // 0048B0AF add esp, 0x04
    if (c.eax != 0) {  // 0048B0B4 jz 0x0048B0D2
        c.ecx = R32(c.esp + 0x10u);  // 0048B0B6 mov ecx, [esp+0x10]
        W32(c.eax, 0x7F8FE8u);  // 0048B0BA mov dword ptr [eax], 0x7F8FE8
        W32(c.eax + 0x4u, 0x489870u);  // 0048B0C0 mov dword ptr [eax+0x04], 0x489870
        W32(c.eax + 0x8u, c.ebx);  // 0048B0C7 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.ebp);  // 0048B0CA mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.ecx);  // 0048B0CD mov [eax+0x10], ecx
        goto loc_0048B0D4;  // 0048B0D0 jmp 0x0048B0D4
    }
    c.eax = 0u;  // 0048B0D2 xor eax, eax
loc_0048B0D4:
    Push(c, 0x0u);  // 0048B0D4 push 0x00
    Push(c, c.eax);  // 0048B0D6 push eax
    Push(c, c.ebx);  // 0048B0D7 push ebx
    Push(c, 0x0u);  // 0048B0D8 push 0x00
    Push(c, 0x0u);  // 0048B0DA push 0x00
    Push(c, 0x0u);  // 0048B0DC push 0x00
    CallAt(c, R32(0x92216Cu), 0x0048B0E4);  // 0048B0DE call [0x0092216C]
    Push(c, c.ebx);  // 0048B0E4 push ebx
    CallAt(c, 0x0011DB20, 0x0048B0EA);  // 0048B0E5 call 0x0011DB20
    c.ebx = c.eax;  // 0048B0EA mov ebx, eax
    c.esp = c.esp + 0x1Cu;  // 0048B0EC add esp, 0x1C
    if (c.ebx == 0) {  // 0048B0F1 jnz 0x0048B0F8
        c.ebx = 0x922E94u;  // 0048B0F3 mov ebx, 0x922E94
    }
    Push(c, 0x19C98AF3u);  // 0048B0F8 push 0x19C98AF3
    c.ecx = c.ebx;  // 0048B0FD mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x0048B104);  // 0048B0FF call 0x0011DB70
    if (c.eax == 0) {  // 0048B106 jnz 0x0048B123
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0048B108 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.edx & 0xFF)));  // 0048B10E mov byte ptr [esp+0x10], dl
        c.eax = R32(c.esp + 0x10u);  // 0048B112 mov eax, [esp+0x10]
        Push(c, c.eax);  // 0048B116 push eax
        Push(c, 0x19C98AF3u);  // 0048B117 push 0x19C98AF3
        c.ecx = c.ebx;  // 0048B11C mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x0048B123);  // 0048B11E call 0x0011EA10
    }
    Push(c, c.esi);  // 0048B123 push esi
    c.ecx = c.esp + 0x14u;  // 0048B124 lea ecx, [esp+0x14]
    Push(c, 0x7FAC70u);  // 0048B128 push 0x7FAC70
    Push(c, c.ecx);  // 0048B12D push ecx
    W8(c.eax, uint8_t(0x1u));  // 0048B12E mov byte ptr [eax], 0x01
    CallAt(c, 0x0011A7D0, 0x0048B136);  // 0048B131 call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 0048B136 add esp, 0x0C
    c.ebp = R32(c.esp + 0xB4u);  // 0048B139 mov ebp, [esp+0xB4]
    Push(c, c.eax);  // 0048B140 push eax
    Push(c, c.ebp);  // 0048B141 push ebp
    W32(c.esp + 0xB0u, 0x0u);  // 0048B142 mov dword ptr [esp+0xB0], 0x00
    CallAt(c, 0x0011DB20, 0x0048B152);  // 0048B14D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048B152 add esp, 0x04
    if (c.eax == 0) {  // 0048B157 jnz 0x0048B15E
        c.eax = 0x922E94u;  // 0048B159 mov eax, 0x922E94
    }
    Push(c, 0xD5C6FAD0u);  // 0048B15E push 0xD5C6FAD0
    c.ecx = c.eax;  // 0048B163 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0048B16A);  // 0048B165 call 0x00458DA0
    c.ecx = c.eax;  // 0048B16A mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048B171);  // 0048B16C call 0x0011D600
    c.ecx = c.esp + 0x10u;  // 0048B171 lea ecx, [esp+0x10]
    W32(c.esp + 0xA8u, 0xFFFFFFFFu);  // 0048B175 mov dword ptr [esp+0xA8], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0048B185);  // 0048B180 call 0x0011D640
    c.ebx = R32(0x921D04u);  // 0048B185 mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x9A4u);  // 0048B18B mov eax, [ebx+0x9A4]
    c.ebx = c.ebx + 0x99Cu;  // 0048B191 add ebx, 0x99C
    if (c.esi >= c.eax) {  // 0048B199 jb 0x0048B1AA
        c.edx = c.esi + 0x4u;  // 0048B19B lea edx, [esi+0x04]
        Push(c, c.edx);  // 0048B19E push edx
        c.eax = c.esi + 0x1u;  // 0048B19F lea eax, [esi+0x01]
        Push(c, c.eax);  // 0048B1A2 push eax
        c.ecx = c.ebx;  // 0048B1A3 mov ecx, ebx
        CallAt(c, 0x004B0F70, 0x0048B1AA);  // 0048B1A5 call 0x004B0F70
    }
    c.eax = R32(c.ebx);  // 0048B1AA mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 0048B1AC add eax, edi
    Push(c, c.ebp);  // 0048B1AE push ebp
    W32(c.eax + 0xCu, c.ebp);  // 0048B1AF mov [eax+0x0C], ebp
    CallAt(c, 0x0011DB20, 0x0048B1B7);  // 0048B1B2 call 0x0011DB20
    c.ebx = c.eax;  // 0048B1B7 mov ebx, eax
    c.esp = c.esp + 0x4u;  // 0048B1B9 add esp, 0x04
    if (c.ebx == 0) {  // 0048B1BE jnz 0x0048B1C5
        c.ebx = 0x922E94u;  // 0048B1C0 mov ebx, 0x922E94
    }
    Push(c, 0x3BEA65u);  // 0048B1C5 push 0x3BEA65
    c.ecx = c.ebx;  // 0048B1CA mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x0048B1D1);  // 0048B1CC call 0x0011DB70
    c.ebp = c.eax;  // 0048B1D1 mov ebp, eax
    if (c.ebp == 0) {  // 0048B1D5 jnz 0x0048B1F4
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0048B1D7 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.ecx & 0xFF)));  // 0048B1DD mov byte ptr [esp+0x10], cl
        c.edx = R32(c.esp + 0x10u);  // 0048B1E1 mov edx, [esp+0x10]
        Push(c, c.edx);  // 0048B1E5 push edx
        Push(c, 0x3BEA65u);  // 0048B1E6 push 0x3BEA65
        c.ecx = c.ebx;  // 0048B1EB mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x0048B1F2);  // 0048B1ED call 0x0011EA10
        c.ebp = c.eax;  // 0048B1F2 mov ebp, eax
    }
    c.ebx = R32(0x921D04u);  // 0048B1F4 mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x9A4u);  // 0048B1FA mov eax, [ebx+0x9A4]
    c.ebx = c.ebx + 0x99Cu;  // 0048B200 add ebx, 0x99C
    if (c.esi >= c.eax) {  // 0048B208 jb 0x0048B219
        c.eax = c.esi + 0x4u;  // 0048B20A lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048B20D push eax
        c.ecx = c.esi + 0x1u;  // 0048B20E lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0048B211 push ecx
        c.ecx = c.ebx;  // 0048B212 mov ecx, ebx
        CallAt(c, 0x004B0F70, 0x0048B219);  // 0048B214 call 0x004B0F70
    }
    c.eax = R32(c.ebx);  // 0048B219 mov eax, [ebx]
    SetLow8(c.edx, uint32_t(R8(c.ebp)));  // 0048B21B mov dl, byte ptr [ebp]
    c.eax = c.eax + c.edi;  // 0048B21E add eax, edi
    W8(c.eax + 0x4u, uint8_t((c.edx & 0xFF)));  // 0048B220 mov byte ptr [eax+0x04], dl
    c.ebx = R32(0x921D04u);  // 0048B223 mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x9A4u);  // 0048B229 mov eax, [ebx+0x9A4]
    c.ebx = c.ebx + 0x99Cu;  // 0048B22F add ebx, 0x99C
    if (c.esi >= c.eax) {  // 0048B237 jb 0x0048B246
        c.eax = c.esi + 0x4u;  // 0048B239 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048B23C push eax
        c.esi = c.esi + 1u;  // 0048B23D inc esi
        Push(c, c.esi);  // 0048B23E push esi
        c.ecx = c.ebx;  // 0048B23F mov ecx, ebx
        CallAt(c, 0x004B0F70, 0x0048B246);  // 0048B241 call 0x004B0F70
    }
    c.eax = R32(c.ebx);  // 0048B246 mov eax, [ebx]
    c.ecx = R32(c.esp + 0x14u);  // 0048B248 mov ecx, [esp+0x14]
    c.eax = c.eax + c.edi;  // 0048B24C add eax, edi
    W32(c.eax + 0x8u, c.ecx);  // 0048B24E mov [eax+0x08], ecx
    c.eax = R32(c.esp + 0xB0u);  // 0048B251 mov eax, [esp+0xB0]
    W8(c.eax, uint8_t(0x1u));  // 0048B258 mov byte ptr [eax], 0x01
    goto loc_0048B267;  // 0048B25B jmp 0x0048B267
loc_0048B25D:
    c.eax = R32(c.esp + 0xB0u);  // 0048B25D mov eax, [esp+0xB0]
    W8(c.eax, uint8_t(0x0u));  // 0048B264 mov byte ptr [eax], 0x00
loc_0048B267:
    c.ecx = R32(c.esp + 0xA0u);  // 0048B267 mov ecx, [esp+0xA0]
    c.edi = Pop(c);  // 0048B26E pop edi
    c.esi = Pop(c);  // 0048B26F pop esi
    c.ebp = Pop(c);  // 0048B270 pop ebp
    W32(c.fs_base, c.ecx);  // 0048B271 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048B278 pop ebx
    c.esp = c.esp + 0x9Cu;  // 0048B279 add esp, 0x9C
    return Ret(c);  // 0048B27F ret
}

// BroLvl_oran_ReserveEntries24_RandomInt (0048B6CA): calls BroLvl_oran_ReserveEntries24, the script interface's Scr_RandomInt, BroLvl_oran_ReserveEntries24, Vector24_At_ORAN, DynArray_ReserveIntNeg1_PROLOGUE, BroLvl_oran_StartThread489870_Default, ScrField_19C98AF3_ORAN, ScrField_16257847_ORAN, ScrField_E3889522_ORAN, ScrIface_Jump9E8, ScriptKeyTable_GetString, BroLvl_oran_StukaSpitFlybys, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Vector24_At_ORAN (3 times), DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, ScrField_19C98AF3_ORAN, BroLvl_prologue_DynArray_At_Resize, ScrField_C4DEF844_ORAN, Vector24_At_ORAN, BroLvl_prologue_DynArrayIntNeg1_At, BroLvl_prologue_DynArray_At_Resize, BroLvl_oran_StartThread489870_Default, BroLvl_prologue_DynArray_At_Resize, ScrField_19C98AF3_ORAN, BroLvl_prologue_DynArray_At_Resize, ScrField_16257847_ORAN, BroLvl_prologue_DynArray_At_Resize, ScrField_E3889522_ORAN, BroLvl_prologue_DynArray_At_Resize, BroLvl_oran_GetEntKeyD5C6FAD0, BroLvl_prologue_DynArray_At_Resize, BroLvl_oran_StukaSpitFlybys, Scr_StartThreadFunctor1, BroLvl_prologue_DynArray_At_Resize, Vector24_At_ORAN (2 times), Scr_Free; in an SEH frame, its script strings released
void BroLvl_oran_ReserveEntries24_RandomInt(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ebx = c.ebx;  // 0048B6CA lea ebx, [ebx]
loc_0048B6D0:
    c.eax = R32(c.ecx + 0x8ECu);  // 0048B6D0 mov eax, [ecx+0x8EC]
    ua = c.ebx; ub = c.eax;
    c.edi = c.ecx + 0x8E4u;  // 0048B6D8 lea edi, [ecx+0x8E4]
    if (ua >= ub) {  // 0048B6DE jb 0x0048B6F5
        c.eax = c.ebx + 0x1u;  // 0048B6E0 lea eax, [ebx+0x01]
        c.edx = c.eax + 0x3u;  // 0048B6E3 lea edx, [eax+0x03]
        Push(c, c.edx);  // 0048B6E6 push edx
        Push(c, c.eax);  // 0048B6E7 push eax
        c.ecx = c.edi;  // 0048B6E8 mov ecx, edi
        CallAt(c, 0x004B1AD0, 0x0048B6EF);  // 0048B6EA call 0x004B1AD0
        c.ecx = R32(0x921D04u);  // 0048B6EF mov ecx, [0x00921D04]
    }
    c.eax = R32(c.edi);  // 0048B6F5 mov eax, [edi]
    c.edx = R32(0x8C6248u);  // 0048B6F7 mov edx, [0x008C6248]
    c.edi = R32(c.esp + 0x14u);  // 0048B6FD mov edi, [esp+0x14]
    c.eax = c.eax + c.ebp;  // 0048B701 add eax, ebp
    c.eax = R32(c.eax + 0x10u);  // 0048B703 mov eax, [eax+0x10]
    c.eax = c.eax + c.edx;  // 0048B706 add eax, edx
    c.edx = 0u;  // 0048B708 xor edx, edx
    SetLow8(c.edx, (int32_t(c.edi) > int32_t(c.eax)) ? 1u : 0u);  // 0048B70C setnle dl
    c.eax = c.edx;  // 0048B70F mov eax, edx
    if (c.eax != 0) {  // 0048B713 jz 0x0048B722
        c.eax = R32(c.esp + 0x10u);  // 0048B715 mov eax, [esp+0x10]
        W32(c.esp + c.eax * 4 + 0x1Cu, c.ebx);  // 0048B719 mov [esp+eax*4+0x1C], ebx
        c.eax = c.eax + 1u;  // 0048B71D inc eax
        W32(c.esp + 0x10u, c.eax);  // 0048B71E mov [esp+0x10], eax
    }
    c.eax = R32(c.ecx + 0x8ECu);  // 0048B722 mov eax, [ecx+0x8EC]
    c.edx = 0u;  // 0048B728 xor edx, edx
    c.ebx = c.ebx + 1u;  // 0048B72A inc ebx
    c.ebp = c.ebp + 0x18u;  // 0048B72B add ebp, 0x18
    SetLow8(c.edx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 0048B730 setl dl
    c.eax = c.edx;  // 0048B733 mov eax, edx
    if (c.eax != 0) goto loc_0048B6D0;  // 0048B737 jnz 0x0048B6D0
    c.eax = R32(c.esp + 0x10u);  // 0048B739 mov eax, [esp+0x10]
    if (c.eax != 0) goto loc_0048B74C;  // 0048B73F jnz 0x0048B74C
loc_0048B741:
    c.eax = R32(c.esp + 0x74u);  // 0048B741 mov eax, [esp+0x74]
    goto loc_0048BB73;  // 0048B747 jmp 0x0048BB73
loc_0048B74C:
    Push(c, c.eax);  // 0048B74C push eax
    CallAt(c, R32(0x92222Cu), 0x0048B753);  // 0048B74D call [0x0092222C]
    c.ebx = R32(0x921D04u);  // 0048B753 mov ebx, [0x00921D04]
    c.edi = R32(c.esp + c.eax * 4 + 0x20u);  // 0048B759 mov edi, [esp+eax*4+0x20]
    c.eax = R32(c.ebx + 0x8ECu);  // 0048B75D mov eax, [ebx+0x8EC]
    c.ebx = c.ebx + 0x8E4u;  // 0048B763 add ebx, 0x8E4
    c.esp = c.esp + 0x4u;  // 0048B769 add esp, 0x04
    if (c.edi < c.eax) {  // 0048B76E jnb 0x0048B77A
        c.ecx = R32(c.ebx);  // 0048B770 mov ecx, [ebx]
        c.eax = c.edi + c.edi * 2;  // 0048B772 lea eax, [edi+edi*2]
        c.eax = c.ecx + c.eax * 8;  // 0048B775 lea eax, [ecx+eax*8]
        goto loc_0048B791;  // 0048B778 jmp 0x0048B791
    }
    c.edx = c.edi + 0x4u;  // 0048B77A lea edx, [edi+0x04]
    Push(c, c.edx);  // 0048B77D push edx
    c.eax = c.edi + 0x1u;  // 0048B77E lea eax, [edi+0x01]
    Push(c, c.eax);  // 0048B781 push eax
    c.ecx = c.ebx;  // 0048B782 mov ecx, ebx
    CallAt(c, 0x004B1AD0, 0x0048B789);  // 0048B784 call 0x004B1AD0
    c.edx = R32(c.ebx);  // 0048B789 mov edx, [ebx]
    c.ecx = c.edi + c.edi * 2;  // 0048B78B lea ecx, [edi+edi*2]
    c.eax = c.edx + c.ecx * 8;  // 0048B78E lea eax, [edx+ecx*8]
loc_0048B791:
    c.eax = R32(c.eax + 0x10u);  // 0048B791 mov eax, [eax+0x10]
    c.ecx = R32(0x8C6248u);  // 0048B794 mov ecx, [0x008C6248]
    c.ebp = R32(c.esp + 0x14u);  // 0048B79A mov ebp, [esp+0x14]
    c.eax = c.eax + c.ecx;  // 0048B79E add eax, ecx
    c.edx = 0u;  // 0048B7A0 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ebp)) ? 1u : 0u);  // 0048B7A4 setl dl
    c.eax = c.edx;  // 0048B7A7 mov eax, edx
    if (c.eax == 0) goto loc_0048B741;  // 0048B7AB jz 0x0048B741
    c.ecx = R32(0x921D04u);  // 0048B7AD mov ecx, [0x00921D04]
    Push(c, c.edi);  // 0048B7B3 push edi
    c.ecx = c.ecx + 0x8E4u;  // 0048B7B4 add ecx, 0x8E4
    CallAt(c, 0x004B1CF0, 0x0048B7BF);  // 0048B7BA call 0x004B1CF0
    c.ebx = c.eax;  // 0048B7BF mov ebx, eax
    c.eax = R32(c.ebx + 0x8u);  // 0048B7C1 mov eax, [ebx+0x08]
    if (int32_t(c.eax) == 0) {  // 0048B7C6 jnbe 0x0048B7D3
        Push(c, 0x4u);  // 0048B7C8 push 0x04
        Push(c, 0x1u);  // 0048B7CA push 0x01
        c.ecx = c.ebx;  // 0048B7CC mov ecx, ebx
        CallAt(c, 0x0045C4A0, 0x0048B7D3);  // 0048B7CE call 0x0045C4A0
    }
    c.eax = R32(c.ebx);  // 0048B7D3 mov eax, [ebx]
    c.eax = R32(c.eax);  // 0048B7D5 mov eax, [eax]
    Push(c, c.eax);  // 0048B7D7 push eax
    Push(c, c.ecx);  // 0048B7D8 push ecx
    c.eax = c.esp;  // 0048B7D9 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0048B7DB mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0048B7DF mov [eax], esi
    CallAt(c, 0x0048AD20, 0x0048B7E6);  // 0048B7E1 call 0x0048AD20
    c.esp = c.esp + 0x4u;  // 0048B7E6 add esp, 0x04
    c.eax = c.esp;  // 0048B7E9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048B7EB mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0048B7EF mov [eax], esi
    CallAt(c, 0x004702E0, 0x0048B7F6);  // 0048B7F1 call 0x004702E0
    W8(c.eax, uint8_t(0x1u));  // 0048B7F6 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 0048B7F9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048B7FB mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0048B7FF mov [eax], esi
    CallAt(c, 0x00470610, 0x0048B806);  // 0048B801 call 0x00470610
    W8(c.eax, uint8_t(0x1u));  // 0048B806 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 0048B809 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048B80B mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0048B80F mov [eax], esi
    CallAt(c, 0x00470420, 0x0048B816);  // 0048B811 call 0x00470420
    Push(c, c.edi);  // 0048B816 push edi
    c.ecx = c.esp + 0x20u;  // 0048B817 lea ecx, [esp+0x20]
    Push(c, 0x7FAC70u);  // 0048B81B push 0x7FAC70
    Push(c, c.ecx);  // 0048B820 push ecx
    W8(c.eax, uint8_t(0x1u));  // 0048B821 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011A7D0, 0x0048B829);  // 0048B824 call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048B829 add esp, 0x10
    Push(c, c.eax);  // 0048B82C push eax
    Push(c, c.esi);  // 0048B82D push esi
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 0048B82E mov byte ptr [esp+0x6C], 0x02
    CallAt(c, 0x0011DB20, 0x0048B838);  // 0048B833 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048B838 add esp, 0x04
    if (c.eax == 0) {  // 0048B83D jnz 0x0048B844
        c.eax = 0x922E94u;  // 0048B83F mov eax, 0x922E94
    }
    Push(c, 0xD5C6FAD0u);  // 0048B844 push 0xD5C6FAD0
    c.ecx = c.eax;  // 0048B849 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0048B850);  // 0048B84B call 0x00458DA0
    c.ecx = c.eax;  // 0048B850 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048B857);  // 0048B852 call 0x0011D600
    c.ecx = c.esp + 0x18u;  // 0048B857 lea ecx, [esp+0x18]
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 0048B85B mov byte ptr [esp+0x64], 0x00
    CallAt(c, 0x0011D640, 0x0048B865);  // 0048B860 call 0x0011D640
    c.edx = 0u;  // 0048B865 xor edx, edx
    SetLow8(c.edx, uint32_t(R8(0x8C6268u)));  // 0048B867 mov dl, byte ptr [0x008C6268]
    Push(c, c.edx);  // 0048B86D push edx
    Push(c, c.ecx);  // 0048B86E push ecx
    c.eax = c.esp;  // 0048B86F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0048B871 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0048B875 mov [eax], esi
    CallAt(c, 0x00471170, 0x0048B87C);  // 0048B877 call 0x00471170
    Push(c, 0xCu);  // 0048B87C push 0x0C
    CallAt(c, R32(0x922928u), 0x0048B884);  // 0048B87E call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0048B884 add esp, 0x0C
    if (c.eax != 0) {  // 0048B889 jz 0x0048B89D
        W32(c.eax, 0x7F5BA0u);  // 0048B88B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x471370u);  // 0048B891 mov dword ptr [eax+0x04], 0x471370
        W32(c.eax + 0x8u, c.esi);  // 0048B898 mov [eax+0x08], esi
        goto loc_0048B89F;  // 0048B89B jmp 0x0048B89F
    }
    c.eax = 0u;  // 0048B89D xor eax, eax
loc_0048B89F:
    Push(c, 0x0u);  // 0048B89F push 0x00
    Push(c, c.eax);  // 0048B8A1 push eax
    Push(c, c.esi);  // 0048B8A2 push esi
    Push(c, 0x0u);  // 0048B8A3 push 0x00
    Push(c, 0x0u);  // 0048B8A5 push 0x00
    Push(c, 0x0u);  // 0048B8A7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0048B8AF);  // 0048B8A9 call [0x0092216C]
    c.ecx = R32(0x921D04u);  // 0048B8AF mov ecx, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 0048B8B5 add esp, 0x18
    Push(c, c.edi);  // 0048B8B8 push edi
    c.ecx = c.ecx + 0x8E4u;  // 0048B8B9 add ecx, 0x8E4
    CallAt(c, 0x004B1CF0, 0x0048B8C4);  // 0048B8BF call 0x004B1CF0
    W32(c.eax + 0x14u, c.esi);  // 0048B8C4 mov [eax+0x14], esi
    c.ecx = R32(0x921D04u);  // 0048B8C7 mov ecx, [0x00921D04]
    Push(c, c.edi);  // 0048B8CD push edi
    c.ecx = c.ecx + 0x8E4u;  // 0048B8CE add ecx, 0x8E4
    CallAt(c, 0x004B1CF0, 0x0048B8D9);  // 0048B8D4 call 0x004B1CF0
    SetLow8(c.ecx, uint32_t(R8(0x8C6268u)));  // 0048B8D9 mov cl, byte ptr [0x008C6268]
    W8(c.eax + 0xCu, uint8_t((c.ecx & 0xFF)));  // 0048B8DF mov byte ptr [eax+0x0C], cl
    c.ecx = R32(0x921D04u);  // 0048B8E2 mov ecx, [0x00921D04]
    Push(c, c.edi);  // 0048B8E8 push edi
    c.ecx = c.ecx + 0x8E4u;  // 0048B8E9 add ecx, 0x8E4
    CallAt(c, 0x004B1CF0, 0x0048B8F4);  // 0048B8EF call 0x004B1CF0
    c.esi = R32(c.esp + 0x80u);  // 0048B8F4 mov esi, [esp+0x80]
    c.edx = R32(c.esp + 0x7Cu);  // 0048B8FB mov edx, [esp+0x7C]
    W32(c.eax + 0x10u, c.ebp);  // 0048B8FF mov [eax+0x10], ebp
    c.esi = c.esi + 1u;  // 0048B902 inc esi
    c.eax = 0u;  // 0048B903 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0048B907 setl al
    if (c.eax == 0) goto loc_0048BB5E;  // 0048B90C jz 0x0048BB5E
    c.ebx = c.esi + 0x1u;  // 0048B912 lea ebx, [esi+0x01]
loc_0048B915:
    if (c.esi < R32(c.esp + 0x7Cu)) {  // 0048B919 jnb 0x0048B924
        c.edx = R32(c.esp + 0x74u);  // 0048B91B mov edx, [esp+0x74]
        c.ebp = c.edx + c.esi * 4;  // 0048B91F lea ebp, [edx+esi*4]
        goto loc_0048B939;  // 0048B922 jmp 0x0048B939
    }
    c.eax = c.ebx + 0x3u;  // 0048B924 lea eax, [ebx+0x03]
    Push(c, c.eax);  // 0048B927 push eax
    Push(c, c.ebx);  // 0048B928 push ebx
    c.ecx = c.esp + 0x7Cu;  // 0048B929 lea ecx, [esp+0x7C]
    CallAt(c, 0x00015A90, 0x0048B932);  // 0048B92D call 0x00015A90
    c.ecx = R32(c.esp + 0x74u);  // 0048B932 mov ecx, [esp+0x74]
    c.ebp = c.ecx + c.esi * 4;  // 0048B936 lea ebp, [ecx+esi*4]
loc_0048B939:
    c.eax = c.ebp;  // 0048B939 mov eax, ebp
    c.edx = R32(c.eax);  // 0048B93B mov edx, [eax]
    Push(c, c.edx);  // 0048B93D push edx
    CallAt(c, R32(0x922214u), 0x0048B944);  // 0048B93E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0048B944 add esp, 0x04
    if (c.eax == 0) goto loc_0048B9D4;  // 0048B949 jz 0x0048B9D4
    if (c.esi >= R32(c.esp + 0x7Cu)) {  // 0048B953 jb 0x0048B96A
        c.eax = c.ebx + 0x3u;  // 0048B955 lea eax, [ebx+0x03]
        Push(c, c.eax);  // 0048B958 push eax
        Push(c, c.ebx);  // 0048B959 push ebx
        c.ecx = c.esp + 0x7Cu;  // 0048B95A lea ecx, [esp+0x7C]
        CallAt(c, 0x00015A90, 0x0048B963);  // 0048B95E call 0x00015A90
        c.ecx = R32(c.esp + 0x74u);  // 0048B963 mov ecx, [esp+0x74]
        c.ebp = c.ecx + c.esi * 4;  // 0048B967 lea ebp, [ecx+esi*4]
    }
    c.eax = c.ebp;  // 0048B96A mov eax, ebp
    c.eax = R32(c.eax);  // 0048B96C mov eax, [eax]
    Push(c, c.eax);  // 0048B96E push eax
    CallAt(c, R32(0x922210u), 0x0048B975);  // 0048B96F call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0048B975 add esp, 0x04
    if (c.eax == 0) goto loc_0048B9D4;  // 0048B97A jz 0x0048B9D4
    if (c.esi >= R32(c.esp + 0x7Cu)) {  // 0048B980 jb 0x0048B997
        c.edx = c.ebx + 0x3u;  // 0048B982 lea edx, [ebx+0x03]
        Push(c, c.edx);  // 0048B985 push edx
        Push(c, c.ebx);  // 0048B986 push ebx
        c.ecx = c.esp + 0x7Cu;  // 0048B987 lea ecx, [esp+0x7C]
        CallAt(c, 0x00015A90, 0x0048B990);  // 0048B98B call 0x00015A90
        c.eax = R32(c.esp + 0x74u);  // 0048B990 mov eax, [esp+0x74]
        c.ebp = c.eax + c.esi * 4;  // 0048B994 lea ebp, [eax+esi*4]
    }
    Push(c, c.ecx);  // 0048B997 push ecx
    c.ecx = R32(c.ebp);  // 0048B998 mov ecx, [ebp]
    c.eax = c.esp;  // 0048B99B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048B99D mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0048B9A1 mov [eax], ecx
    CallAt(c, 0x004702E0, 0x0048B9A8);  // 0048B9A3 call 0x004702E0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048B9A8 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0048B9AA add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_0048B9D4;  // 0048B9AF jnz 0x0048B9D4
    Push(c, c.esi);  // 0048B9B1 push esi
    c.ecx = c.esp + 0x78u;  // 0048B9B2 lea ecx, [esp+0x78]
    CallAt(c, 0x0045CB70, 0x0048B9BB);  // 0048B9B6 call 0x0045CB70
    c.edx = R32(c.eax);  // 0048B9BB mov edx, [eax]
    Push(c, c.ecx);  // 0048B9BD push ecx
    c.ecx = c.esp;  // 0048B9BE mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048B9C0 mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 0048B9C4 mov [ecx], edx
    CallAt(c, 0x00470660, 0x0048B9CB);  // 0048B9C6 call 0x00470660
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048B9CB mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0048B9CD add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0048B9FB;  // 0048B9D2 jz 0x0048B9FB
loc_0048B9D4:
    c.edx = R32(c.esp + 0x7Cu);  // 0048B9D4 mov edx, [esp+0x7C]
    c.esi = c.esi + 1u;  // 0048B9D8 inc esi
    c.eax = 0u;  // 0048B9D9 xor eax, eax
    c.ebx = c.ebx + 1u;  // 0048B9DB inc ebx
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0048B9DE setl al
    if (c.eax != 0) goto loc_0048B915;  // 0048B9E3 jnz 0x0048B915
    c.esi = R32(c.esp + 0x6Cu);  // 0048B9E9 mov esi, [esp+0x6C]
    c.eax = R32(c.esp + 0x74u);  // 0048B9ED mov eax, [esp+0x74]
    W8(c.esi, uint8_t(0x1u));  // 0048B9F1 mov byte ptr [esi], 0x01
    goto loc_0048BB7A;  // 0048B9F6 jmp 0x0048BB7A
loc_0048B9FB:
    c.ecx = R32(0x921D04u);  // 0048B9FB mov ecx, [0x00921D04]
    Push(c, 0x1u);  // 0048BA01 push 0x01
    Push(c, c.edi);  // 0048BA03 push edi
    c.ecx = c.ecx + 0x8E4u;  // 0048BA04 add ecx, 0x8E4
    CallAt(c, 0x004B1CF0, 0x0048BA0F);  // 0048BA0A call 0x004B1CF0
    c.ecx = c.eax;  // 0048BA0F mov ecx, eax
    CallAt(c, 0x0045CEE0, 0x0048BA16);  // 0048BA11 call 0x0045CEE0
    c.eax = R32(c.eax);  // 0048BA16 mov eax, [eax]
    Push(c, c.eax);  // 0048BA18 push eax
    Push(c, c.esi);  // 0048BA19 push esi
    c.ecx = c.esp + 0x7Cu;  // 0048BA1A lea ecx, [esp+0x7C]
    CallAt(c, 0x0045CB70, 0x0048BA23);  // 0048BA1E call 0x0045CB70
    c.edx = R32(c.eax);  // 0048BA23 mov edx, [eax]
    Push(c, c.ecx);  // 0048BA25 push ecx
    c.ecx = c.esp;  // 0048BA26 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0048BA28 mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 0048BA2C mov [ecx], edx
    CallAt(c, 0x0048AD20, 0x0048BA33);  // 0048BA2E call 0x0048AD20
    c.esp = c.esp + 0x8u;  // 0048BA33 add esp, 0x08
    Push(c, c.esi);  // 0048BA36 push esi
    c.ecx = c.esp + 0x78u;  // 0048BA37 lea ecx, [esp+0x78]
    CallAt(c, 0x0045CB70, 0x0048BA40);  // 0048BA3B call 0x0045CB70
    c.eax = R32(c.eax);  // 0048BA40 mov eax, [eax]
    Push(c, c.ecx);  // 0048BA42 push ecx
    c.ecx = c.esp;  // 0048BA43 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048BA45 mov [esp+0x1C], esp
    W32(c.ecx, c.eax);  // 0048BA49 mov [ecx], eax
    CallAt(c, 0x004702E0, 0x0048BA50);  // 0048BA4B call 0x004702E0
    c.esp = c.esp + 0x4u;  // 0048BA50 add esp, 0x04
    Push(c, c.esi);  // 0048BA53 push esi
    c.ecx = c.esp + 0x78u;  // 0048BA54 lea ecx, [esp+0x78]
    W8(c.eax, uint8_t(0x1u));  // 0048BA58 mov byte ptr [eax], 0x01
    CallAt(c, 0x0045CB70, 0x0048BA60);  // 0048BA5B call 0x0045CB70
    c.edx = R32(c.eax);  // 0048BA60 mov edx, [eax]
    Push(c, c.ecx);  // 0048BA62 push ecx
    c.ecx = c.esp;  // 0048BA63 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048BA65 mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 0048BA69 mov [ecx], edx
    CallAt(c, 0x00470610, 0x0048BA70);  // 0048BA6B call 0x00470610
    c.esp = c.esp + 0x4u;  // 0048BA70 add esp, 0x04
    Push(c, c.esi);  // 0048BA73 push esi
    c.ecx = c.esp + 0x78u;  // 0048BA74 lea ecx, [esp+0x78]
    W8(c.eax, uint8_t(0x1u));  // 0048BA78 mov byte ptr [eax], 0x01
    CallAt(c, 0x0045CB70, 0x0048BA80);  // 0048BA7B call 0x0045CB70
    c.eax = R32(c.eax);  // 0048BA80 mov eax, [eax]
    Push(c, c.ecx);  // 0048BA82 push ecx
    c.ecx = c.esp;  // 0048BA83 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048BA85 mov [esp+0x1C], esp
    W32(c.ecx, c.eax);  // 0048BA89 mov [ecx], eax
    CallAt(c, 0x00470420, 0x0048BA90);  // 0048BA8B call 0x00470420
    Push(c, c.edi);  // 0048BA90 push edi
    c.ecx = c.esp + 0x20u;  // 0048BA91 lea ecx, [esp+0x20]
    Push(c, 0x7FAC70u);  // 0048BA95 push 0x7FAC70
    Push(c, c.ecx);  // 0048BA9A push ecx
    W8(c.eax, uint8_t(0x1u));  // 0048BA9B mov byte ptr [eax], 0x01
    CallAt(c, 0x0011A7D0, 0x0048BAA3);  // 0048BA9E call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048BAA3 add esp, 0x10
    Push(c, c.eax);  // 0048BAA6 push eax
    Push(c, c.esi);  // 0048BAA7 push esi
    c.ecx = c.esp + 0x7Cu;  // 0048BAA8 lea ecx, [esp+0x7C]
    W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 0048BAAC mov byte ptr [esp+0x6C], 0x03
    CallAt(c, 0x0045CB70, 0x0048BAB6);  // 0048BAB1 call 0x0045CB70
    c.edx = R32(c.eax);  // 0048BAB6 mov edx, [eax]
    Push(c, c.ecx);  // 0048BAB8 push ecx
    c.ecx = c.esp;  // 0048BAB9 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0048BABB mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 0048BABF mov [ecx], edx
    CallAt(c, 0x0046FFE0, 0x0048BAC6);  // 0048BAC1 call 0x0046FFE0
    c.esp = c.esp + 0x4u;  // 0048BAC6 add esp, 0x04
    c.ecx = c.eax;  // 0048BAC9 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048BAD0);  // 0048BACB call 0x0011D600
    c.ecx = c.esp + 0x18u;  // 0048BAD0 lea ecx, [esp+0x18]
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 0048BAD4 mov byte ptr [esp+0x64], 0x00
    CallAt(c, 0x0011D640, 0x0048BADE);  // 0048BAD9 call 0x0011D640
    c.eax = 0u;  // 0048BADE xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x8C6268u)));  // 0048BAE0 mov al, byte ptr [0x008C6268]
    c.ecx = c.esp + 0x74u;  // 0048BAE5 lea ecx, [esp+0x74]
    Push(c, c.eax);  // 0048BAE9 push eax
    Push(c, c.esi);  // 0048BAEA push esi
    CallAt(c, 0x0045CB70, 0x0048BAF0);  // 0048BAEB call 0x0045CB70
    c.edx = R32(c.eax);  // 0048BAF0 mov edx, [eax]
    Push(c, c.ecx);  // 0048BAF2 push ecx
    c.ecx = c.esp;  // 0048BAF3 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0048BAF5 mov [esp+0x18], esp
    W32(c.ecx, c.edx);  // 0048BAF9 mov [ecx], edx
    CallAt(c, 0x00471170, 0x0048BB00);  // 0048BAFB call 0x00471170
    c.ecx = R32(c.esp + 0x78u);  // 0048BB00 mov ecx, [esp+0x78]
    c.esp = c.esp + 0x4u;  // 0048BB04 add esp, 0x04
    c.eax = c.esp;  // 0048BB07 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0048BB09 mov [esp+0x14], esp
    Push(c, 0x471370u);  // 0048BB0D push 0x471370
    Push(c, 0x0u);  // 0048BB12 push 0x00
    Push(c, 0x0u);  // 0048BB14 push 0x00
    Push(c, 0x0u);  // 0048BB16 push 0x00
    Push(c, 0x0u);  // 0048BB18 push 0x00
    W32(c.eax, c.ecx);  // 0048BB1A mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0048BB21);  // 0048BB1C call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0048BB21 add esp, 0x18
    Push(c, c.esi);  // 0048BB24 push esi
    c.ecx = c.esp + 0x78u;  // 0048BB25 lea ecx, [esp+0x78]
    CallAt(c, 0x0045CB70, 0x0048BB2E);  // 0048BB29 call 0x0045CB70
    c.ecx = R32(0x921D04u);  // 0048BB2E mov ecx, [0x00921D04]
    c.esi = R32(c.eax);  // 0048BB34 mov esi, [eax]
    Push(c, c.edi);  // 0048BB36 push edi
    c.ecx = c.ecx + 0x8E4u;  // 0048BB37 add ecx, 0x8E4
    CallAt(c, 0x004B1CF0, 0x0048BB42);  // 0048BB3D call 0x004B1CF0
    W32(c.eax + 0x14u, c.esi);  // 0048BB42 mov [eax+0x14], esi
    c.ecx = R32(0x921D04u);  // 0048BB45 mov ecx, [0x00921D04]
    Push(c, c.edi);  // 0048BB4B push edi
    c.ecx = c.ecx + 0x8E4u;  // 0048BB4C add ecx, 0x8E4
    CallAt(c, 0x004B1CF0, 0x0048BB57);  // 0048BB52 call 0x004B1CF0
    c.edx = R32(c.esp + 0x14u);  // 0048BB57 mov edx, [esp+0x14]
    W32(c.eax + 0x10u, c.edx);  // 0048BB5B mov [eax+0x10], edx
loc_0048BB5E:
    c.esi = R32(c.esp + 0x6Cu);  // 0048BB5E mov esi, [esp+0x6C]
    c.eax = R32(c.esp + 0x74u);  // 0048BB62 mov eax, [esp+0x74]
    W8(c.esi, uint8_t(0x1u));  // 0048BB66 mov byte ptr [esi], 0x01
    goto loc_0048BB7A;  // 0048BB6B jmp 0x0048BB7A
loc_0048BB73:
    c.esi = R32(c.esp + 0x6Cu);  // 0048BB73 mov esi, [esp+0x6C]
    W8(c.esi, uint8_t(0x0u));  // 0048BB77 mov byte ptr [esi], 0x00
loc_0048BB7A:
    W32(c.esp + 0x64u, 0xFFFFFFFFu);  // 0048BB7A mov dword ptr [esp+0x64], 0xFFFFFFFF
    if (c.eax != 0) {  // 0048BB82 jz 0x0048BB8D (every way in tests eax: 0048B745, 0048B9F4, 0048BB69 test eax, eax)
        Push(c, c.eax);  // 0048BB84 push eax
        CallAt(c, 0x002F5E10, 0x0048BB8A);  // 0048BB85 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0048BB8A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x5Cu);  // 0048BB8D mov ecx, [esp+0x5C]
    c.edi = Pop(c);  // 0048BB91 pop edi
    c.eax = c.esi;  // 0048BB92 mov eax, esi
    c.esi = Pop(c);  // 0048BB94 pop esi
    c.ebp = Pop(c);  // 0048BB95 pop ebp
    W32(c.fs_base, c.ecx);  // 0048BB96 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048BB9D pop ebx
    c.esp = c.esp + 0x58u;  // 0048BB9E add esp, 0x58
    return Ret(c);  // 0048BBA1 ret
}

// BroLvl_oran_RandomInt_ReserveEntries16 (0048CF68): calls the script interface's Scr_RandomInt, BroLvl_oran_ReserveEntries16 (5 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrField_16257847_ORAN, ScrField_19C98AF3_ORAN, ScrIface_Jump9E8, ScriptKeyTable_GetString, BroLvl_oran_ReserveEntries16 (4 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrField_19C98AF3_ORAN, ScrIface_Jump9E8, ScriptKeyTable_GetString, BroLvl_oran_ReserveEntries16 (3 times); in an SEH frame, its script strings released
void BroLvl_oran_RandomInt_ReserveEntries16(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 0048CF68 lea esp, [esp]
loc_0048CF70:
    c.eax = R32(c.ecx + 0x9C8u);  // 0048CF70 mov eax, [ecx+0x9C8]
    Push(c, c.eax);  // 0048CF76 push eax
    CallAt(c, R32(0x92222Cu), 0x0048CF7D);  // 0048CF77 call [0x0092222C]
    c.ecx = R32(0x921D04u);  // 0048CF7D mov ecx, [0x00921D04]
    c.esi = c.eax;  // 0048CF83 mov esi, eax
    c.eax = R32(c.ecx + 0x9C8u);  // 0048CF85 mov eax, [ecx+0x9C8]
    c.ebp = c.ecx + 0x9C0u;  // 0048CF8B lea ebp, [ecx+0x9C0]
    c.esp = c.esp + 0x4u;  // 0048CF91 add esp, 0x04
    if (c.esi >= c.eax) {  // 0048CF96 jb 0x0048CFAD
        c.eax = c.esi + 0x4u;  // 0048CF98 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048CF9B push eax
        c.ecx = c.esi + 0x1u;  // 0048CF9C lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0048CF9F push ecx
        c.ecx = c.ebp;  // 0048CFA0 mov ecx, ebp
        CallAt(c, 0x004B0F70, 0x0048CFA7);  // 0048CFA2 call 0x004B0F70
        c.ecx = R32(0x921D04u);  // 0048CFA7 mov ecx, [0x00921D04]
    }
    c.eax = R32(c.ebp);  // 0048CFAD mov eax, [ebp]
    c.edx = R32(0x8C6240u);  // 0048CFB0 mov edx, [0x008C6240]
    c.edi = c.esi;  // 0048CFB6 mov edi, esi
    c.edi = c.edi << 4u;  // 0048CFB8 shl edi, 0x04
    c.eax = c.eax + c.edi;  // 0048CFBB add eax, edi
    c.eax = R32(c.eax + 0x8u);  // 0048CFBD mov eax, [eax+0x08]
    c.eax = c.eax + c.edx;  // 0048CFC0 add eax, edx
    c.edx = 0u;  // 0048CFC2 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 0048CFC6 setl dl
    c.eax = c.edx;  // 0048CFC9 mov eax, edx
    if (c.eax == 0) {  // 0048CFCD jnz 0x0048D08E
        c.eax = R32(c.ecx + 0x9C8u);  // 0048CFD3 mov eax, [ecx+0x9C8]
        ua = c.esi; ub = c.eax;
        c.ebp = c.ecx + 0x9C0u;  // 0048CFDB lea ebp, [ecx+0x9C0]
        if (ua >= ub) {  // 0048CFE1 jb 0x0048CFF8
            c.eax = c.esi + 0x4u;  // 0048CFE3 lea eax, [esi+0x04]
            Push(c, c.eax);  // 0048CFE6 push eax
            c.ecx = c.esi + 0x1u;  // 0048CFE7 lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 0048CFEA push ecx
            c.ecx = c.ebp;  // 0048CFEB mov ecx, ebp
            CallAt(c, 0x004B0F70, 0x0048CFF2);  // 0048CFED call 0x004B0F70
            c.ecx = R32(0x921D04u);  // 0048CFF2 mov ecx, [0x00921D04]
        }
        c.eax = R32(c.ebp);  // 0048CFF8 mov eax, [ebp]
        SetLow8(c.edx, uint32_t(R8(c.esp + 0x34u)));  // 0048CFFB mov dl, byte ptr [esp+0x34]
        c.eax = c.eax + c.edi;  // 0048CFFF add eax, edi
        if (uint32_t(R8(c.eax + 0x4u)) != (c.edx & 0xFF)) {  // 0048D004 jz 0x0048D048
            c.eax = R32(c.ecx + 0x9C8u);  // 0048D006 mov eax, [ecx+0x9C8]
            ua = c.esi; ub = c.eax;
            c.ebp = c.ecx + 0x9C0u;  // 0048D00E lea ebp, [ecx+0x9C0]
            if (ua >= ub) {  // 0048D014 jb 0x0048D02B
                c.eax = c.esi + 0x4u;  // 0048D016 lea eax, [esi+0x04]
                Push(c, c.eax);  // 0048D019 push eax
                c.ecx = c.esi + 0x1u;  // 0048D01A lea ecx, [esi+0x01]
                Push(c, c.ecx);  // 0048D01D push ecx
                c.ecx = c.ebp;  // 0048D01E mov ecx, ebp
                CallAt(c, 0x004B0F70, 0x0048D025);  // 0048D020 call 0x004B0F70
                c.ecx = R32(0x921D04u);  // 0048D025 mov ecx, [0x00921D04]
            }
            c.eax = R32(c.ebp);  // 0048D02B mov eax, [ebp]
            c.edx = R32(0x8C6244u);  // 0048D02E mov edx, [0x008C6244]
            c.eax = c.eax + c.edi;  // 0048D034 add eax, edi
            c.eax = R32(c.eax + 0x8u);  // 0048D036 mov eax, [eax+0x08]
            c.eax = c.eax + c.edx;  // 0048D039 add eax, edx
            c.edx = 0u;  // 0048D03B xor edx, edx
            SetLow8(c.edx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 0048D03F setl dl
            c.eax = c.edx;  // 0048D042 mov eax, edx
            if (c.eax != 0) goto loc_0048D0BA;  // 0048D046 jnz 0x0048D0BA
        }
        c.eax = R32(c.ecx + 0x9C8u);  // 0048D048 mov eax, [ecx+0x9C8]
        ua = c.esi; ub = c.eax;
        c.ebp = c.ecx + 0x9C0u;  // 0048D050 lea ebp, [ecx+0x9C0]
        if (ua >= ub) {  // 0048D056 jb 0x0048D06D
            c.eax = c.esi + 0x4u;  // 0048D058 lea eax, [esi+0x04]
            Push(c, c.eax);  // 0048D05B push eax
            c.ecx = c.esi + 0x1u;  // 0048D05C lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 0048D05F push ecx
            c.ecx = c.ebp;  // 0048D060 mov ecx, ebp
            CallAt(c, 0x004B0F70, 0x0048D067);  // 0048D062 call 0x004B0F70
            c.ecx = R32(0x921D04u);  // 0048D067 mov ecx, [0x00921D04]
        }
        c.eax = R32(c.ebp);  // 0048D06D mov eax, [ebp]
        c.edx = R32(0x8C6248u);  // 0048D070 mov edx, [0x008C6248]
        c.eax = c.eax + c.edi;  // 0048D076 add eax, edi
        c.eax = R32(c.eax + 0x8u);  // 0048D078 mov eax, [eax+0x08]
        c.eax = c.eax + c.edx;  // 0048D07B add eax, edx
        c.edx = 0u;  // 0048D07D xor edx, edx
        SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 0048D081 setl dl
        c.eax = c.edx;  // 0048D084 mov eax, edx
        if (c.eax != 0) goto loc_0048D255;  // 0048D088 jnz 0x0048D255
    }
    c.eax = R32(c.esp + 0x10u);  // 0048D08E mov eax, [esp+0x10]
    c.eax = c.eax + 1u;  // 0048D092 inc eax
    ua = c.eax; ub = 0xAu;
    W32(c.esp + 0x10u, c.eax);  // 0048D096 mov [esp+0x10], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0048CF70;  // 0048D09A jl 0x0048CF70
    c.eax = R32(c.esp + 0x2Cu);  // 0048D0A0 mov eax, [esp+0x2C]
    W8(c.eax, uint8_t(0x0u));  // 0048D0A4 mov byte ptr [eax], 0x00
    c.ecx = R32(c.esp + 0x1Cu);  // 0048D0A7 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0048D0AB mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0048D0B2 pop edi
    c.esi = Pop(c);  // 0048D0B3 pop esi
    c.ebp = Pop(c);  // 0048D0B4 pop ebp
    c.ebx = Pop(c);  // 0048D0B5 pop ebx
    c.esp = c.esp + 0x18u;  // 0048D0B6 add esp, 0x18
    return Ret(c);  // 0048D0B9 ret
loc_0048D0BA:
    c.eax = R32(c.ecx + 0x9C8u);  // 0048D0BA mov eax, [ecx+0x9C8]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x9C0u;  // 0048D0C2 lea edi, [ecx+0x9C0]
    if (ua >= ub) {  // 0048D0C8 jb 0x0048D0D9
        c.eax = c.esi + 0x4u;  // 0048D0CA lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048D0CD push eax
        c.ecx = c.esi + 0x1u;  // 0048D0CE lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0048D0D1 push ecx
        c.ecx = c.edi;  // 0048D0D2 mov ecx, edi
        CallAt(c, 0x004B0F70, 0x0048D0D9);  // 0048D0D4 call 0x004B0F70
    }
    c.eax = R32(c.edi);  // 0048D0D9 mov eax, [edi]
    LoadSS(c, 0, R32(0x922EACu));  // 0048D0DB movss xmm0, dword ptr [0x00922EAC]
    c.ebp = c.esi;  // 0048D0E3 mov ebp, esi
    c.ebp = c.ebp << 4u;  // 0048D0E5 shl ebp, 0x04
    c.ebx = R32(c.eax + c.ebp * 1);  // 0048D0E8 mov ebx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 0048D0EB add eax, ebp
    Push(c, 0x14u);  // 0048D0ED push 0x14
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0048D0EF movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922928u), 0x0048D0FB);  // 0048D0F5 call [0x00922928]
    c.edi = R32(c.esp + 0x34u);  // 0048D0FB mov edi, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 0048D0FF add esp, 0x04
    if (c.eax != 0) {  // 0048D104 jz 0x0048D122
        c.edx = R32(c.esp + 0x18u);  // 0048D106 mov edx, [esp+0x18]
        W32(c.eax, 0x7F8FE8u);  // 0048D10A mov dword ptr [eax], 0x7F8FE8
        W32(c.eax + 0x4u, 0x489870u);  // 0048D110 mov dword ptr [eax+0x04], 0x489870
        W32(c.eax + 0x8u, c.edi);  // 0048D117 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 0048D11A mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.edx);  // 0048D11D mov [eax+0x10], edx
        goto loc_0048D124;  // 0048D120 jmp 0x0048D124
    }
    c.eax = 0u;  // 0048D122 xor eax, eax
loc_0048D124:
    Push(c, 0x0u);  // 0048D124 push 0x00
    Push(c, c.eax);  // 0048D126 push eax
    Push(c, c.edi);  // 0048D127 push edi
    Push(c, 0x0u);  // 0048D128 push 0x00
    Push(c, 0x0u);  // 0048D12A push 0x00
    Push(c, 0x0u);  // 0048D12C push 0x00
    CallAt(c, R32(0x92216Cu), 0x0048D134);  // 0048D12E call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0048D134 add esp, 0x14
    c.eax = c.esp;  // 0048D137 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048D139 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 0048D13D mov [eax], edi
    CallAt(c, 0x00470610, 0x0048D144);  // 0048D13F call 0x00470610
    W8(c.eax, uint8_t(0x1u));  // 0048D144 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 0048D147 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048D149 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 0048D14D mov [eax], edi
    CallAt(c, 0x004702E0, 0x0048D154);  // 0048D14F call 0x004702E0
    W8(c.eax, uint8_t(0x1u));  // 0048D154 mov byte ptr [eax], 0x01
    c.eax = R32(c.esp + 0x14u);  // 0048D157 mov eax, [esp+0x14]
    Push(c, c.eax);  // 0048D15B push eax
    c.ecx = c.esp + 0x20u;  // 0048D15C lea ecx, [esp+0x20]
    Push(c, 0x82C008u);  // 0048D160 push 0x82C008
    Push(c, c.ecx);  // 0048D165 push ecx
    CallAt(c, 0x0011A7D0, 0x0048D16B);  // 0048D166 call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048D16B add esp, 0x10
    Push(c, c.eax);  // 0048D16E push eax
    Push(c, c.edi);  // 0048D16F push edi
    W32(c.esp + 0x2Cu, 0x0u);  // 0048D170 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011DB20, 0x0048D17D);  // 0048D178 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048D17D add esp, 0x04
    if (c.eax == 0) {  // 0048D182 jnz 0x0048D189
        c.eax = 0x922E94u;  // 0048D184 mov eax, 0x922E94
    }
    Push(c, 0xD5C6FAD0u);  // 0048D189 push 0xD5C6FAD0
    c.ecx = c.eax;  // 0048D18E mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0048D195);  // 0048D190 call 0x00458DA0
    c.ecx = c.eax;  // 0048D195 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048D19C);  // 0048D197 call 0x0011D600
    c.ecx = c.esp + 0x18u;  // 0048D19C lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0048D1A0 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0048D1AD);  // 0048D1A8 call 0x0011D640
    c.ebx = R32(0x921D04u);  // 0048D1AD mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x9C8u);  // 0048D1B3 mov eax, [ebx+0x9C8]
    c.ebx = c.ebx + 0x9C0u;  // 0048D1B9 add ebx, 0x9C0
    if (c.esi >= c.eax) {  // 0048D1C1 jb 0x0048D1D2
        c.edx = c.esi + 0x4u;  // 0048D1C3 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0048D1C6 push edx
        c.eax = c.esi + 0x1u;  // 0048D1C7 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0048D1CA push eax
        c.ecx = c.ebx;  // 0048D1CB mov ecx, ebx
        CallAt(c, 0x004B0F70, 0x0048D1D2);  // 0048D1CD call 0x004B0F70
    }
    c.eax = R32(c.ebx);  // 0048D1D2 mov eax, [ebx]
    c.eax = c.eax + c.ebp;  // 0048D1D4 add eax, ebp
    W32(c.eax + 0xCu, c.edi);  // 0048D1D6 mov [eax+0x0C], edi
    c.edi = R32(0x921D04u);  // 0048D1D9 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x9C8u);  // 0048D1DF mov eax, [edi+0x9C8]
    c.edi = c.edi + 0x9C0u;  // 0048D1E5 add edi, 0x9C0
    if (c.esi >= c.eax) {  // 0048D1ED jb 0x0048D1FE
        c.ecx = c.esi + 0x4u;  // 0048D1EF lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0048D1F2 push ecx
        c.edx = c.esi + 0x1u;  // 0048D1F3 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0048D1F6 push edx
        c.ecx = c.edi;  // 0048D1F7 mov ecx, edi
        CallAt(c, 0x004B0F70, 0x0048D1FE);  // 0048D1F9 call 0x004B0F70
    }
    c.eax = R32(c.edi);  // 0048D1FE mov eax, [edi]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x34u)));  // 0048D200 mov cl, byte ptr [esp+0x34]
    c.eax = c.eax + c.ebp;  // 0048D204 add eax, ebp
    W8(c.eax + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0048D206 mov byte ptr [eax+0x04], cl
    c.eax = R32(c.esp + 0x14u);  // 0048D209 mov eax, [esp+0x14]
    c.edi = R32(0x921D04u);  // 0048D20D mov edi, [0x00921D04]
    c.edx = R32(0x8C6244u);  // 0048D213 mov edx, [0x008C6244]
    c.edi = c.edi + 0x9C0u;  // 0048D219 add edi, 0x9C0
    c.ebx = c.eax + c.edx * 2;  // 0048D21F lea ebx, [eax+edx*2]
    if (c.esi >= R32(c.edi + 0x8u)) {  // 0048D225 jb 0x0048D234
        c.ecx = c.esi + 0x4u;  // 0048D227 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0048D22A push ecx
        c.esi = c.esi + 1u;  // 0048D22B inc esi
        Push(c, c.esi);  // 0048D22C push esi
        c.ecx = c.edi;  // 0048D22D mov ecx, edi
        CallAt(c, 0x004B0F70, 0x0048D234);  // 0048D22F call 0x004B0F70
    }
    c.edi = R32(c.edi);  // 0048D234 mov edi, [edi]
    c.eax = R32(c.esp + 0x2Cu);  // 0048D236 mov eax, [esp+0x2C]
    c.edi = c.edi + c.ebp;  // 0048D23A add edi, ebp
    W32(c.edi + 0x8u, c.ebx);  // 0048D23C mov [edi+0x08], ebx
    W8(c.eax, uint8_t(0x1u));  // 0048D23F mov byte ptr [eax], 0x01
    c.ecx = R32(c.esp + 0x1Cu);  // 0048D242 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0048D246 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0048D24D pop edi
    c.esi = Pop(c);  // 0048D24E pop esi
    c.ebp = Pop(c);  // 0048D24F pop ebp
    c.ebx = Pop(c);  // 0048D250 pop ebx
    c.esp = c.esp + 0x18u;  // 0048D251 add esp, 0x18
    return Ret(c);  // 0048D254 ret
loc_0048D255:
    c.eax = R32(c.ecx + 0x9C8u);  // 0048D255 mov eax, [ecx+0x9C8]
    ua = c.esi; ub = c.eax;
    c.ebp = c.ecx + 0x9C0u;  // 0048D25D lea ebp, [ecx+0x9C0]
    if (ua >= ub) {  // 0048D263 jb 0x0048D274
        c.edx = c.esi + 0x4u;  // 0048D265 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0048D268 push edx
        c.eax = c.esi + 0x1u;  // 0048D269 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0048D26C push eax
        c.ecx = c.ebp;  // 0048D26D mov ecx, ebp
        CallAt(c, 0x004B0F70, 0x0048D274);  // 0048D26F call 0x004B0F70
    }
    c.eax = R32(c.ebp);  // 0048D274 mov eax, [ebp]
    LoadSS(c, 0, R32(0x922EACu));  // 0048D277 movss xmm0, dword ptr [0x00922EAC]
    c.edi = c.esi;  // 0048D27F mov edi, esi
    c.edi = c.edi << 4u;  // 0048D281 shl edi, 0x04
    c.ebx = R32(c.eax + c.edi * 1);  // 0048D284 mov ebx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0048D287 add eax, edi
    Push(c, 0x14u);  // 0048D289 push 0x14
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0048D28B movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922928u), 0x0048D297);  // 0048D291 call [0x00922928]
    c.ebp = R32(c.esp + 0x34u);  // 0048D297 mov ebp, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 0048D29B add esp, 0x04
    if (c.eax != 0) {  // 0048D2A0 jz 0x0048D2BE
        c.ecx = R32(c.esp + 0x18u);  // 0048D2A2 mov ecx, [esp+0x18]
        W32(c.eax, 0x7F8FE8u);  // 0048D2A6 mov dword ptr [eax], 0x7F8FE8
        W32(c.eax + 0x4u, 0x489870u);  // 0048D2AC mov dword ptr [eax+0x04], 0x489870
        W32(c.eax + 0x8u, c.ebp);  // 0048D2B3 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.ebx);  // 0048D2B6 mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.ecx);  // 0048D2B9 mov [eax+0x10], ecx
        goto loc_0048D2C0;  // 0048D2BC jmp 0x0048D2C0
    }
    c.eax = 0u;  // 0048D2BE xor eax, eax
loc_0048D2C0:
    Push(c, 0x0u);  // 0048D2C0 push 0x00
    Push(c, c.eax);  // 0048D2C2 push eax
    Push(c, c.ebp);  // 0048D2C3 push ebp
    Push(c, 0x0u);  // 0048D2C4 push 0x00
    Push(c, 0x0u);  // 0048D2C6 push 0x00
    Push(c, 0x0u);  // 0048D2C8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0048D2D0);  // 0048D2CA call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0048D2D0 add esp, 0x14
    c.eax = c.esp;  // 0048D2D3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048D2D5 mov [esp+0x1C], esp
    W32(c.eax, c.ebp);  // 0048D2D9 mov [eax], ebp
    CallAt(c, 0x004702E0, 0x0048D2E0);  // 0048D2DB call 0x004702E0
    c.edx = R32(c.esp + 0x14u);  // 0048D2E0 mov edx, [esp+0x14]
    Push(c, c.edx);  // 0048D2E4 push edx
    W8(c.eax, uint8_t(0x1u));  // 0048D2E5 mov byte ptr [eax], 0x01
    c.eax = c.esp + 0x18u;  // 0048D2E8 lea eax, [esp+0x18]
    Push(c, 0x82C008u);  // 0048D2EC push 0x82C008
    Push(c, c.eax);  // 0048D2F1 push eax
    CallAt(c, 0x0011A7D0, 0x0048D2F7);  // 0048D2F2 call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 0048D2F7 add esp, 0x10
    Push(c, c.eax);  // 0048D2FA push eax
    Push(c, c.ebp);  // 0048D2FB push ebp
    W32(c.esp + 0x2Cu, 0x1u);  // 0048D2FC mov dword ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011DB20, 0x0048D309);  // 0048D304 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0048D309 add esp, 0x04
    if (c.eax == 0) {  // 0048D30E jnz 0x0048D315
        c.eax = 0x922E94u;  // 0048D310 mov eax, 0x922E94
    }
    Push(c, 0xD5C6FAD0u);  // 0048D315 push 0xD5C6FAD0
    c.ecx = c.eax;  // 0048D31A mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0048D321);  // 0048D31C call 0x00458DA0
    c.ecx = c.eax;  // 0048D321 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0048D328);  // 0048D323 call 0x0011D600
    c.ecx = c.esp + 0x10u;  // 0048D328 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0048D32C mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0048D339);  // 0048D334 call 0x0011D640
    c.ebx = R32(0x921D04u);  // 0048D339 mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x9C8u);  // 0048D33F mov eax, [ebx+0x9C8]
    c.ebx = c.ebx + 0x9C0u;  // 0048D345 add ebx, 0x9C0
    if (c.esi >= c.eax) {  // 0048D34D jb 0x0048D35E
        c.ecx = c.esi + 0x4u;  // 0048D34F lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0048D352 push ecx
        c.edx = c.esi + 0x1u;  // 0048D353 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0048D356 push edx
        c.ecx = c.ebx;  // 0048D357 mov ecx, ebx
        CallAt(c, 0x004B0F70, 0x0048D35E);  // 0048D359 call 0x004B0F70
    }
    c.eax = R32(c.ebx);  // 0048D35E mov eax, [ebx]
    c.eax = c.eax + c.edi;  // 0048D360 add eax, edi
    W32(c.eax + 0xCu, c.ebp);  // 0048D362 mov [eax+0x0C], ebp
    c.ebp = R32(0x921D04u);  // 0048D365 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x9C8u);  // 0048D36B mov eax, [ebp+0x9C8]
    c.ebp = c.ebp + 0x9C0u;  // 0048D371 add ebp, 0x9C0
    if (c.esi >= c.eax) {  // 0048D379 jb 0x0048D38A
        c.eax = c.esi + 0x4u;  // 0048D37B lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048D37E push eax
        c.ecx = c.esi + 0x1u;  // 0048D37F lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0048D382 push ecx
        c.ecx = c.ebp;  // 0048D383 mov ecx, ebp
        CallAt(c, 0x004B0F70, 0x0048D38A);  // 0048D385 call 0x004B0F70
    }
    c.eax = R32(c.ebp);  // 0048D38A mov eax, [ebp]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x34u)));  // 0048D38D mov dl, byte ptr [esp+0x34]
    c.eax = c.eax + c.edi;  // 0048D391 add eax, edi
    W8(c.eax + 0x4u, uint8_t((c.edx & 0xFF)));  // 0048D393 mov byte ptr [eax+0x04], dl
    c.ebp = R32(0x921D04u);  // 0048D396 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x9C8u);  // 0048D39C mov eax, [ebp+0x9C8]
    c.ebp = c.ebp + 0x9C0u;  // 0048D3A2 add ebp, 0x9C0
    if (c.esi >= c.eax) {  // 0048D3AA jb 0x0048D3B9
        c.eax = c.esi + 0x4u;  // 0048D3AC lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048D3AF push eax
        c.esi = c.esi + 1u;  // 0048D3B0 inc esi
        Push(c, c.esi);  // 0048D3B1 push esi
        c.ecx = c.ebp;  // 0048D3B2 mov ecx, ebp
        CallAt(c, 0x004B0F70, 0x0048D3B9);  // 0048D3B4 call 0x004B0F70
    }
    c.eax = R32(c.ebp);  // 0048D3B9 mov eax, [ebp]
    c.ecx = R32(c.esp + 0x14u);  // 0048D3BC mov ecx, [esp+0x14]
    c.eax = c.eax + c.edi;  // 0048D3C0 add eax, edi
    c.edi = Pop(c);  // 0048D3C2 pop edi
    W32(c.eax + 0x8u, c.ecx);  // 0048D3C3 mov [eax+0x08], ecx
    c.eax = R32(c.esp + 0x28u);  // 0048D3C6 mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x18u);  // 0048D3CA mov ecx, [esp+0x18]
    c.esi = Pop(c);  // 0048D3CE pop esi
    c.ebp = Pop(c);  // 0048D3CF pop ebp
    W8(c.eax, uint8_t(0x1u));  // 0048D3D0 mov byte ptr [eax], 0x01
    W32(c.fs_base, c.ecx);  // 0048D3D3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048D3DA pop ebx
    c.esp = c.esp + 0x18u;  // 0048D3DB add esp, 0x18
    return Ret(c);  // 0048D3DE ret
}

// BroLvl_oran_Event4StukaTaxi (0048DB00): calls ScrCall_GScr_GetCvar ("checkpoint"), the script interface's Checkpoint_GetInt ("hangers_half"), the script interface's Checkpoint_GetInt, the script interface's Checkpoint_GetVec (2 times), the script interface's GScr_GetVehicleNode ("targetname", "event4_stuka_taxi_start"), the script interface's GScr_FindZone ("oran_Vehicles", "stuka_noturret", "vehicle_hanger2_stuka", "stuka"), ScrObj_GetVec3_AF8, ScrObj_GetVec3_AF0, the script interface's GScr_SpawnVehicle, ScrCall_ScrVehNode_GetTarget, the script interface's ScrVehNode_GetOrigin, the script interface's Scr_DistanceSquared, _ftol, ScrCall_ScrVehNode_GetTarget ("targetname"), the script interface's GScr_GetVehicleNode, ScrCall_ScrVehNode_GetTarget, the script interface's GScr_Vehicle_AttachPath, Scr_StartThread_ent_i_ORAN, the script interface's GScr_FindZone ("stuka_noturret", "vehicle_hanger2_stuka", "stuka"), the script interface's GScr_SpawnVehicle, the script interface's GScr_FindZone ("oran_Vehicles", "stuka_d"), the script interface's GScr_SetModel, the script interface's GScr_PlaySound ("Vehicle_Explode"); sets to 1 the byte +0x64 of an object it holds (the level object for a notify); threads of BroLvl_oran_Event4StukaTaxiSound; in an SEH frame, its script strings released
void BroLvl_oran_Event4StukaTaxi(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0048DB00 push 0xFFFFFFFF
    Push(c, 0x341629u);  // 0048DB02 push 0x341629
    c.eax = R32(c.fs_base);  // 0048DB07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048DB0D push eax
    W32(c.fs_base, c.esp);  // 0048DB0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 0048DB15 sub esp, 0x4C
    Push(c, c.ebx);  // 0048DB18 push ebx
    Push(c, c.ebp);  // 0048DB19 push ebp
    Push(c, c.esi);  // 0048DB1A push esi
    Push(c, c.edi);  // 0048DB1B push edi
    c.eax = c.esp + 0x24u;  // 0048DB1C lea eax, [esp+0x24]
    Push(c, 0x8353B8u);  // 0048DB20 push 0x8353B8
    Push(c, c.eax);  // 0048DB25 push eax
    CallAt(c, 0x0011A6B0, 0x0048DB2B);  // 0048DB26 call 0x0011A6B0
    Push(c, 0x7FACA4u);  // 0048DB2B push 0x7FACA4
    Push(c, c.eax);  // 0048DB30 push eax
    W32(c.esp + 0x74u, 0x0u);  // 0048DB31 mov dword ptr [esp+0x74], 0x00
    CallAt(c, 0x0011D7C0, 0x0048DB3E);  // 0048DB39 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0048DB3E add esp, 0x10
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0048DB41 mov bl, al
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 0048DB43 neg bl
    SetLow8(c.ebx, (c.ebx & 0xFF) != 0 ? 0xFFu : 0u);  // 0048DB45 sbb bl, bl (the carry of neg bl: bl was not 0)
    c.edi = c.edi | 0xFFFFFFFFu;  // 0048DB47 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x24u;  // 0048DB4A lea ecx, [esp+0x24]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 0048DB4E inc bl
    W32(c.esp + 0x64u, c.edi);  // 0048DB50 mov [esp+0x64], edi
    CallAt(c, 0x0011D640, 0x0048DB59);  // 0048DB54 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0048DFAE;  // 0048DB5B jnz 0x0048DFAE
    Push(c, 0xFB4F81EEu);  // 0048DB61 push 0xFB4F81EE
    CallAt(c, R32(0x92232Cu), 0x0048DB6C);  // 0048DB66 call [0x0092232C]
    c.esp = c.esp + 0x4u;  // 0048DB6C add esp, 0x04
    if (c.eax == 0x1u) goto loc_0048DFAE;  // 0048DB72 jz 0x0048DFAE
    Push(c, 0x5A27696Au);  // 0048DB78 push 0x5A27696A
    CallAt(c, R32(0x92232Cu), 0x0048DB83);  // 0048DB7D call [0x0092232C]
    c.ecx = c.esp + 0x3Cu;  // 0048DB83 lea ecx, [esp+0x3C]
    Push(c, 0xF3D6CDA3u);  // 0048DB87 push 0xF3D6CDA3
    Push(c, c.ecx);  // 0048DB8C push ecx
    c.esi = c.eax;  // 0048DB8D mov esi, eax
    CallAt(c, R32(0x922328u), 0x0048DB95);  // 0048DB8F call [0x00922328]
    c.edx = R32(c.eax);  // 0048DB95 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 0048DB97 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 0048DB9B mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 0048DB9E mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0048DBA2 mov edx, [eax+0x08]
    c.eax = c.esp + 0x44u;  // 0048DBA5 lea eax, [esp+0x44]
    Push(c, 0xF3D68997u);  // 0048DBA9 push 0xF3D68997
    Push(c, c.eax);  // 0048DBAE push eax
    W32(c.esp + 0x48u, c.edx);  // 0048DBAF mov [esp+0x48], edx
    CallAt(c, R32(0x922328u), 0x0048DBB9);  // 0048DBB3 call [0x00922328]
    c.ecx = R32(c.eax);  // 0048DBB9 mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 0048DBBB mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 0048DBBF mov edx, [eax+0x04]
    c.esp = c.esp + 0x14u;  // 0048DBC2 add esp, 0x14
    W32(c.esp + 0x48u, c.edx);  // 0048DBC5 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 0048DBC9 mov eax, [eax+0x08]
    Push(c, 0x82DDA8u);  // 0048DBCC push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0048DBD1 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.eax);  // 0048DBD5 mov [esp+0x50], eax
    CallAt(c, 0x0011EB50, 0x0048DBDE);  // 0048DBD9 call 0x0011EB50
    Push(c, 0x7FA5D0u);  // 0048DBDE push 0x7FA5D0
    c.ecx = c.esp + 0x18u;  // 0048DBE3 lea ecx, [esp+0x18]
    W32(c.esp + 0x68u, 0x1u);  // 0048DBE7 mov dword ptr [esp+0x68], 0x01
    CallAt(c, 0x0011EB50, 0x0048DBF4);  // 0048DBEF call 0x0011EB50
    Push(c, 0x0u);  // 0048DBF4 push 0x00
    Push(c, 0x0u);  // 0048DBF6 push 0x00
    c.ecx = c.esp + 0x18u;  // 0048DBF8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0048DBFC push ecx
    c.edx = c.esp + 0x20u;  // 0048DBFD lea edx, [esp+0x20]
    Push(c, c.edx);  // 0048DC01 push edx
    W8(c.esp + 0x74u, uint8_t(0x2u));  // 0048DC02 mov byte ptr [esp+0x74], 0x02
    CallAt(c, R32(0x9221D0u), 0x0048DC0D);  // 0048DC07 call [0x009221D0]
    c.ebx = c.eax;  // 0048DC0D mov ebx, eax
    c.esp = c.esp + 0x10u;  // 0048DC0F add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0048DC12 lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.ebx);  // 0048DC16 mov [esp+0x1C], ebx
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 0048DC1A mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011D640, 0x0048DC24);  // 0048DC1F call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0048DC24 lea ecx, [esp+0x10]
    W32(c.esp + 0x64u, c.edi);  // 0048DC28 mov [esp+0x64], edi
    CallAt(c, 0x0011D640, 0x0048DC31);  // 0048DC2C call 0x0011D640
    ua = c.esi;
    W32(c.esp + 0x18u, c.edi);  // 0048DC33 mov [esp+0x18], edi
    Push(c, 0x7F8DA8u);  // 0048DC37 push 0x7F8DA8
    if (ua == 0) goto loc_0048DE66;  // 0048DC3C jz 0x0048DE66
    c.ecx = c.esp + 0x28u;  // 0048DC42 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0048DC4B);  // 0048DC46 call 0x0011EB50
    Push(c, 0x7F8DC8u);  // 0048DC4B push 0x7F8DC8
    c.ecx = c.esp + 0x24u;  // 0048DC50 lea ecx, [esp+0x24]
    W32(c.esp + 0x68u, 0x3u);  // 0048DC54 mov dword ptr [esp+0x68], 0x03
    CallAt(c, 0x0011EB50, 0x0048DC61);  // 0048DC5C call 0x0011EB50
    Push(c, 0x7FA5B8u);  // 0048DC61 push 0x7FA5B8
    c.ecx = c.esp + 0x14u;  // 0048DC66 lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 0048DC6A mov byte ptr [esp+0x68], 0x04
    CallAt(c, 0x0011EB50, 0x0048DC74);  // 0048DC6F call 0x0011EB50
    Push(c, 0x7F4970u);  // 0048DC74 push 0x7F4970
    c.ecx = c.esp + 0x18u;  // 0048DC79 lea ecx, [esp+0x18]
    W8(c.esp + 0x68u, uint8_t(0x5u));  // 0048DC7D mov byte ptr [esp+0x68], 0x05
    CallAt(c, 0x0011EB50, 0x0048DC87);  // 0048DC82 call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 0048DC87 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0048DC8B push eax
    W8(c.esp + 0x68u, uint8_t(0x6u));  // 0048DC8C mov byte ptr [esp+0x68], 0x06
    CallAt(c, R32(0x922494u), 0x0048DC97);  // 0048DC91 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 0048DC97 add esp, 0x04
    c.ecx = c.esp + 0x38u;  // 0048DC9A lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0048DC9E push ecx
    c.ecx = c.esp + 0x20u;  // 0048DC9F lea ecx, [esp+0x20]
    c.ebp = c.eax;  // 0048DCA3 mov ebp, eax
    CallAt(c, 0x0011B240, 0x0048DCAA);  // 0048DCA5 call 0x0011B240
    c.edx = c.esp + 0x50u;  // 0048DCAA lea edx, [esp+0x50]
    Push(c, c.edx);  // 0048DCAE push edx
    c.ecx = c.esp + 0x20u;  // 0048DCAF lea ecx, [esp+0x20]
    c.esi = c.eax;  // 0048DCB3 mov esi, eax
    CallAt(c, 0x00119C50, 0x0048DCBA);  // 0048DCB5 call 0x00119C50
    Push(c, c.ebp);  // 0048DCBA push ebp
    Push(c, c.esi);  // 0048DCBB push esi
    Push(c, c.eax);  // 0048DCBC push eax
    c.eax = c.esp + 0x2Cu;  // 0048DCBD lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0048DCC1 push eax
    c.ecx = c.esp + 0x20u;  // 0048DCC2 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0048DCC6 push ecx
    c.edx = c.esp + 0x28u;  // 0048DCC7 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0048DCCB push edx
    CallAt(c, R32(0x9222FCu), 0x0048DCD2);  // 0048DCCC call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 0048DCD2 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0048DCD5 lea ecx, [esp+0x14]
    W32(c.esp + 0x1Cu, c.eax);  // 0048DCD9 mov [esp+0x1C], eax
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 0048DCDD mov byte ptr [esp+0x64], 0x05
    CallAt(c, 0x0011D640, 0x0048DCE7);  // 0048DCE2 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0048DCE7 lea ecx, [esp+0x10]
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 0048DCEB mov byte ptr [esp+0x64], 0x04
    CallAt(c, 0x0011D640, 0x0048DCF5);  // 0048DCF0 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0048DCF5 lea ecx, [esp+0x20]
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 0048DCF9 mov byte ptr [esp+0x64], 0x03
    CallAt(c, 0x0011D640, 0x0048DD03);  // 0048DCFE call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0048DD03 lea ecx, [esp+0x24]
    W32(c.esp + 0x64u, c.edi);  // 0048DD07 mov [esp+0x64], edi
    CallAt(c, 0x0011D640, 0x0048DD10);  // 0048DD0B call 0x0011D640
    c.eax = c.esp + 0x14u;  // 0048DD10 lea eax, [esp+0x14]
    c.esi = c.ebx;  // 0048DD14 mov esi, ebx
    Push(c, c.eax);  // 0048DD16 push eax
    c.ecx = c.esp + 0x14u;  // 0048DD17 lea ecx, [esp+0x14]
    c.ebp = 0x5F5E100u;  // 0048DD1B mov ebp, 0x5F5E100
    W32(c.esp + 0x14u, c.esi);  // 0048DD20 mov [esp+0x14], esi
    CallAt(c, 0x00119BE0, 0x0048DD29);  // 0048DD24 call 0x00119BE0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x14u;  // 0048DD2C lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0048DD30 setnz bl
    CallAt(c, 0x0011D640, 0x0048DD38);  // 0048DD33 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0048DE0B;  // 0048DD3A jz 0x0048DE0B
loc_0048DD40:
    c.ecx = c.esp + 0x50u;  // 0048DD40 lea ecx, [esp+0x50]
    Push(c, c.esi);  // 0048DD44 push esi
    Push(c, c.ecx);  // 0048DD45 push ecx
    CallAt(c, R32(0x922AF0u), 0x0048DD4C);  // 0048DD46 call [0x00922AF0]
    c.edx = R32(c.eax);  // 0048DD4C mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 0048DD4E mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 0048DD52 mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 0048DD55 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 0048DD59 mov edx, [eax+0x08]
    c.eax = c.esp + 0x34u;  // 0048DD5C lea eax, [esp+0x34]
    Push(c, c.eax);  // 0048DD60 push eax
    c.ecx = c.esp + 0x44u;  // 0048DD61 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0048DD65 push ecx
    W32(c.esp + 0x50u, c.edx);  // 0048DD66 mov [esp+0x50], edx
    CallAt(c, R32(0x92226Cu), 0x0048DD70);  // 0048DD6A call [0x0092226C]
    c.esp = c.esp + 0x10u;  // 0048DD70 add esp, 0x10
    CallAt(c, 0x001F0BF4, 0x0048DD78);  // 0048DD73 call 0x001F0BF4
    c.ecx = 0u;  // 0048DD78 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebp)) ? 1u : 0u);  // 0048DD7C setl cl
    if (c.ecx != 0) {  // 0048DD81 jz 0x0048DD89
        c.ebp = c.eax;  // 0048DD83 mov ebp, eax
        W32(c.esp + 0x18u, c.esi);  // 0048DD85 mov [esp+0x18], esi
    }
    Push(c, 0x82DDA8u);  // 0048DD89 push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 0048DD8E lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0048DD97);  // 0048DD92 call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 0048DD97 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0048DD9B push edx
    c.ecx = c.esp + 0x14u;  // 0048DD9C lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, 0x7u);  // 0048DDA0 mov dword ptr [esp+0x68], 0x07
    CallAt(c, 0x00119BE0, 0x0048DDAD);  // 0048DDA8 call 0x00119BE0
    Push(c, 0x0u);  // 0048DDAD push 0x00
    Push(c, 0x0u);  // 0048DDAF push 0x00
    c.ecx = c.esp + 0x2Cu;  // 0048DDB1 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0048DDB5 push ecx
    Push(c, c.eax);  // 0048DDB6 push eax
    W8(c.esp + 0x74u, uint8_t(0x8u));  // 0048DDB7 mov byte ptr [esp+0x74], 0x08
    CallAt(c, R32(0x9221D0u), 0x0048DDC2);  // 0048DDBC call [0x009221D0]
    c.esi = c.eax;  // 0048DDC2 mov esi, eax
    c.esp = c.esp + 0x10u;  // 0048DDC4 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 0048DDC7 lea ecx, [esp+0x20]
    W32(c.esp + 0x10u, c.esi);  // 0048DDCB mov [esp+0x10], esi
    W8(c.esp + 0x64u, uint8_t(0x7u));  // 0048DDCF mov byte ptr [esp+0x64], 0x07
    CallAt(c, 0x0011D640, 0x0048DDD9);  // 0048DDD4 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0048DDD9 lea ecx, [esp+0x24]
    W32(c.esp + 0x64u, c.edi);  // 0048DDDD mov [esp+0x64], edi
    CallAt(c, 0x0011D640, 0x0048DDE6);  // 0048DDE1 call 0x0011D640
    c.edx = c.esp + 0x14u;  // 0048DDE6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0048DDEA push edx
    c.ecx = c.esp + 0x14u;  // 0048DDEB lea ecx, [esp+0x14]
    CallAt(c, 0x00119BE0, 0x0048DDF4);  // 0048DDEF call 0x00119BE0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x14u;  // 0048DDF7 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0048DDFB setnz bl
    CallAt(c, 0x0011D640, 0x0048DE03);  // 0048DDFE call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0048DD40;  // 0048DE05 jnz 0x0048DD40
loc_0048DE0B:
    c.ecx = R32(c.esp + 0x1Cu);  // 0048DE0B mov ecx, [esp+0x1C]
    c.eax = c.esp + 0x18u;  // 0048DE0F lea eax, [esp+0x18]
    Push(c, c.eax);  // 0048DE13 push eax
    Push(c, c.ecx);  // 0048DE14 push ecx
    CallAt(c, R32(0x92287Cu), 0x0048DE1B);  // 0048DE15 call [0x0092287C]
    c.eax = R32(0x921D04u);  // 0048DE1B mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0048DE20 add esp, 0x08
    if (c.eax != 0) {  // 0048DE25 jz 0x0048DE2C
        c.eax = c.eax + 0x4u;  // 0048DE27 add eax, 0x04
        goto loc_0048DE2E;  // 0048DE2A jmp 0x0048DE2E
    }
    c.eax = 0u;  // 0048DE2C xor eax, eax
loc_0048DE2E:
    c.eax = R32(c.eax);  // 0048DE2E mov eax, [eax]
    c.edx = c.esp + 0x18u;  // 0048DE30 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0048DE34 push edx
    Push(c, c.ecx);  // 0048DE35 push ecx
    c.ecx = c.esp;  // 0048DE36 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0048DE38 mov [esp+0x2C], esp
    Push(c, 0x48D870u);  // 0048DE3C push 0x48D870
    Push(c, 0x0u);  // 0048DE41 push 0x00
    Push(c, 0x0u);  // 0048DE43 push 0x00
    Push(c, 0x0u);  // 0048DE45 push 0x00
    Push(c, 0x0u);  // 0048DE47 push 0x00
    W32(c.ecx, c.eax);  // 0048DE49 mov [ecx], eax
    CallAt(c, 0x004B04F0, 0x0048DE50);  // 0048DE4B call 0x004B04F0
    c.esp = c.esp + 0x1Cu;  // 0048DE50 add esp, 0x1C
    c.ecx = R32(c.esp + 0x5Cu);  // 0048DE53 mov ecx, [esp+0x5C]
    W32(c.fs_base, c.ecx);  // 0048DE57 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0048DE5E pop edi
    c.esi = Pop(c);  // 0048DE5F pop esi
    c.ebp = Pop(c);  // 0048DE60 pop ebp
    c.ebx = Pop(c);  // 0048DE61 pop ebx
    c.esp = c.esp + 0x58u;  // 0048DE62 add esp, 0x58
    return Ret(c);  // 0048DE65 ret
loc_0048DE66:
    c.ecx = c.esp + 0x18u;  // 0048DE66 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0048DE6F);  // 0048DE6A call 0x0011EB50
    Push(c, 0x7F8DC8u);  // 0048DE6F push 0x7F8DC8
    c.ecx = c.esp + 0x20u;  // 0048DE74 lea ecx, [esp+0x20]
    W32(c.esp + 0x68u, 0x9u);  // 0048DE78 mov dword ptr [esp+0x68], 0x09
    CallAt(c, 0x0011EB50, 0x0048DE85);  // 0048DE80 call 0x0011EB50
    Push(c, 0x7FA5B8u);  // 0048DE85 push 0x7FA5B8
    c.ecx = c.esp + 0x24u;  // 0048DE8A lea ecx, [esp+0x24]
    W8(c.esp + 0x68u, uint8_t(0xAu));  // 0048DE8E mov byte ptr [esp+0x68], 0x0A
    CallAt(c, 0x0011EB50, 0x0048DE98);  // 0048DE93 call 0x0011EB50
    SetLow8(c.ebx, 0xBu);  // 0048DE98 mov bl, 0x0B
    Push(c, 0x7F4970u);  // 0048DE9A push 0x7F4970
    c.ecx = c.esp + 0x28u;  // 0048DE9F lea ecx, [esp+0x28]
    W8(c.esp + 0x68u, uint8_t((c.ebx & 0xFF)));  // 0048DEA3 mov byte ptr [esp+0x68], bl
    CallAt(c, 0x0011EB50, 0x0048DEAC);  // 0048DEA7 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 0048DEAC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0048DEB0 push ecx
    W8(c.esp + 0x68u, uint8_t(0xCu));  // 0048DEB1 mov byte ptr [esp+0x68], 0x0C
    CallAt(c, R32(0x922494u), 0x0048DEBC);  // 0048DEB6 call [0x00922494]
    Push(c, c.eax);  // 0048DEBC push eax
    c.edx = c.esp + 0x4Cu;  // 0048DEBD lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0048DEC1 push edx
    c.eax = c.esp + 0x38u;  // 0048DEC2 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0048DEC6 push eax
    c.ecx = c.esp + 0x2Cu;  // 0048DEC7 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0048DECB push ecx
    c.edx = c.esp + 0x34u;  // 0048DECC lea edx, [esp+0x34]
    Push(c, c.edx);  // 0048DED0 push edx
    c.eax = c.esp + 0x3Cu;  // 0048DED1 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0048DED5 push eax
    CallAt(c, R32(0x9222FCu), 0x0048DEDC);  // 0048DED6 call [0x009222FC]
    c.esp = c.esp + 0x1Cu;  // 0048DEDC add esp, 0x1C
    c.ecx = c.esp + 0x24u;  // 0048DEDF lea ecx, [esp+0x24]
    c.esi = c.eax;  // 0048DEE3 mov esi, eax
    W8(c.esp + 0x64u, uint8_t((c.ebx & 0xFF)));  // 0048DEE5 mov byte ptr [esp+0x64], bl
    CallAt(c, 0x0011D640, 0x0048DEEE);  // 0048DEE9 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0048DEEE lea ecx, [esp+0x20]
    W8(c.esp + 0x64u, uint8_t(0xAu));  // 0048DEF2 mov byte ptr [esp+0x64], 0x0A
    CallAt(c, 0x0011D640, 0x0048DEFC);  // 0048DEF7 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0048DEFC lea ecx, [esp+0x1C]
    W8(c.esp + 0x64u, uint8_t(0x9u));  // 0048DF00 mov byte ptr [esp+0x64], 0x09
    CallAt(c, 0x0011D640, 0x0048DF0A);  // 0048DF05 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0048DF0A lea ecx, [esp+0x14]
    W32(c.esp + 0x64u, c.edi);  // 0048DF0E mov [esp+0x64], edi
    CallAt(c, 0x0011D640, 0x0048DF17);  // 0048DF12 call 0x0011D640
    Push(c, 0x7F8DA8u);  // 0048DF17 push 0x7F8DA8
    c.ecx = c.esp + 0x24u;  // 0048DF1C lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0048DF25);  // 0048DF20 call 0x0011EB50
    c.ebx = 0xDu;  // 0048DF25 mov ebx, 0x0D
    Push(c, 0x7FA5E8u);  // 0048DF2A push 0x7FA5E8
    c.ecx = c.esp + 0x28u;  // 0048DF2F lea ecx, [esp+0x28]
    W32(c.esp + 0x68u, c.ebx);  // 0048DF33 mov [esp+0x68], ebx
    CallAt(c, 0x0011EB50, 0x0048DF3C);  // 0048DF37 call 0x0011EB50
    c.ecx = c.esp + 0x20u;  // 0048DF3C lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0048DF40 push ecx
    W8(c.esp + 0x68u, uint8_t(0xEu));  // 0048DF41 mov byte ptr [esp+0x68], 0x0E
    CallAt(c, R32(0x922494u), 0x0048DF4C);  // 0048DF46 call [0x00922494]
    Push(c, c.eax);  // 0048DF4C push eax
    c.edx = c.esp + 0x2Cu;  // 0048DF4D lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0048DF51 push edx
    Push(c, c.esi);  // 0048DF52 push esi
    CallAt(c, R32(0x922548u), 0x0048DF59);  // 0048DF53 call [0x00922548]
    c.esp = c.esp + 0x10u;  // 0048DF59 add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 0048DF5C lea ecx, [esp+0x24]
    W8(c.esp + 0x64u, uint8_t((c.ebx & 0xFF)));  // 0048DF60 mov byte ptr [esp+0x64], bl
    CallAt(c, 0x0011D640, 0x0048DF69);  // 0048DF64 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0048DF69 lea ecx, [esp+0x20]
    W32(c.esp + 0x64u, c.edi);  // 0048DF6D mov [esp+0x64], edi
    CallAt(c, 0x0011D640, 0x0048DF76);  // 0048DF71 call 0x0011D640
    Push(c, 0x7F8DECu);  // 0048DF76 push 0x7F8DEC
    c.ecx = c.esp + 0x2Cu;  // 0048DF7B lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0048DF84);  // 0048DF7F call 0x0011EB50
    W32(c.esp + 0x64u, 0xFu);  // 0048DF84 mov dword ptr [esp+0x64], 0x0F
    Push(c, 0x0u);  // 0048DF8C push 0x00
    Push(c, 0x0u);  // 0048DF8E push 0x00
    Push(c, 0x0u);  // 0048DF90 push 0x00
    c.eax = c.esp + 0x34u;  // 0048DF92 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0048DF96 push eax
    Push(c, c.esi);  // 0048DF97 push esi
    CallAt(c, R32(0x9221DCu), 0x0048DF9E);  // 0048DF98 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0048DF9E add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 0048DFA1 lea ecx, [esp+0x28]
    W32(c.esp + 0x64u, c.edi);  // 0048DFA5 mov [esp+0x64], edi
    CallAt(c, 0x0011D640, 0x0048DFAE);  // 0048DFA9 call 0x0011D640
loc_0048DFAE:
    c.ecx = R32(c.esp + 0x5Cu);  // 0048DFAE mov ecx, [esp+0x5C]
    c.edi = Pop(c);  // 0048DFB2 pop edi
    c.esi = Pop(c);  // 0048DFB3 pop esi
    c.ebp = Pop(c);  // 0048DFB4 pop ebp
    W32(c.fs_base, c.ecx);  // 0048DFB5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048DFBC pop ebx
    c.esp = c.esp + 0x58u;  // 0048DFBD add esp, 0x58
    return Ret(c);  // 0048DFC0 ret
}

// BroLvl_oran_HalftrackPassenger2Anims (00498F80): calls StringMap_Index_PROLOGUE_461120 ("oran_halftrack_passenger2"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE
void BroLvl_oran_HalftrackPassenger2Anims(X86Context& c) {
    Push(c, c.ebp);  // 00498F80 push ebp
    c.ebp = c.esp;  // 00498F81 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 00498F83 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 00498F86 sub esp, 0x10
    c.ecx = R32(0x921D04u);  // 00498F89 mov ecx, [0x00921D04]
    Push(c, c.ebx);  // 00498F8F push ebx
    Push(c, c.ebp);  // 00498F90 push ebp
    Push(c, c.esi);  // 00498F91 push esi
    Push(c, c.edi);  // 00498F92 push edi
    Push(c, 0x7F8EB0u);  // 00498F93 push 0x7F8EB0
    c.eax = c.esp + 0x14u;  // 00498F98 lea eax, [esp+0x14]
    c.edi = 0xDF2344AEu;  // 00498F9C mov edi, 0xDF2344AE
    Push(c, c.eax);  // 00498FA1 push eax
    c.ecx = c.ecx + 0x238u;  // 00498FA2 add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 00498FA8 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x00498FB1);  // 00498FAC call 0x00461120
    c.ecx = c.eax;  // 00498FB1 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00498FB8);  // 00498FB3 call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 00498FB8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00498FBC push ecx
    c.ecx = R32(0x921D04u);  // 00498FBD mov ecx, [0x00921D04]
    c.ebx = 0x8AA69263u;  // 00498FC3 mov ebx, 0x8AA69263
    c.ecx = c.ecx + 0x19Cu;  // 00498FC8 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 00498FCE mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 00498FD2 mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x00498FDB);  // 00498FD6 call 0x004641E0
    c.esi = c.eax;  // 00498FDB mov esi, eax
    c.edx = c.esp + 0x18u;  // 00498FDD lea edx, [esp+0x18]
    Push(c, c.edx);  // 00498FE1 push edx
    c.eax = c.esp + 0x14u;  // 00498FE2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00498FE6 push eax
    c.ecx = c.esi;  // 00498FE7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00498FEE);  // 00498FE9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 00498FEE mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 00498FF2 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 00498FF5 xor ebp, ebp
    if (c.eax == c.ecx) {  // 00498FF9 jnz 0x00499016
        c.ecx = c.esp + 0x18u;  // 00498FFB lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00498FFF push ecx
        c.edx = c.esp + 0x14u;  // 00499000 lea edx, [esp+0x14]
        Push(c, c.edx);  // 00499004 push edx
        c.ecx = c.esi;  // 00499005 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499007 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049900B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00499014);  // 0049900F call 0x004608A0
        c.eax = R32(c.eax);  // 00499014 mov eax, [eax]
    }
    c.ecx = R32(0x8C62B0u);  // 00499016 mov ecx, [0x008C62B0]
    W32(c.eax + 0xCu, c.ecx);  // 0049901C mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049901F mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00499025 lea edx, [esp+0x18]
    c.ebx = 0x140AAA8Fu;  // 00499029 mov ebx, 0x140AAA8F
    Push(c, c.edx);  // 0049902E push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049902F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00499035 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00499039 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00499042);  // 0049903D call 0x004641E0
    c.esi = c.eax;  // 00499042 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00499044 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00499048 push eax
    c.ecx = c.esp + 0x1Cu;  // 00499049 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049904D push ecx
    c.ecx = c.esi;  // 0049904E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00499055);  // 00499050 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00499055 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049905C jnz 0x00499079
        c.edx = c.esp + 0x18u;  // 0049905E lea edx, [esp+0x18]
        Push(c, c.edx);  // 00499062 push edx
        c.eax = c.esp + 0x14u;  // 00499063 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00499067 push eax
        c.ecx = c.esi;  // 00499068 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049906A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049906E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00499077);  // 00499072 call 0x004608A0
        c.eax = R32(c.eax);  // 00499077 mov eax, [eax]
    }
    c.ecx = R32(0x8C62C8u);  // 00499079 mov ecx, [0x008C62C8]
    W32(c.eax + 0xCu, c.ecx);  // 0049907F mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00499082 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00499088 lea edx, [esp+0x18]
    c.ebx = 0x3453EC23u;  // 0049908C mov ebx, 0x3453EC23
    Push(c, c.edx);  // 00499091 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00499092 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00499098 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049909C mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004990A5);  // 004990A0 call 0x004641E0
    c.esi = c.eax;  // 004990A5 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004990A7 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004990AB push eax
    c.ecx = c.esp + 0x1Cu;  // 004990AC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004990B0 push ecx
    c.ecx = c.esi;  // 004990B1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004990B8);  // 004990B3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004990B8 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004990BF jnz 0x004990DC
        c.edx = c.esp + 0x18u;  // 004990C1 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004990C5 push edx
        c.eax = c.esp + 0x14u;  // 004990C6 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004990CA push eax
        c.ecx = c.esi;  // 004990CB mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004990CD mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004990D1 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004990DA);  // 004990D5 call 0x004608A0
        c.eax = R32(c.eax);  // 004990DA mov eax, [eax]
    }
    c.ecx = R32(0x8C62BCu);  // 004990DC mov ecx, [0x008C62BC]
    W32(c.eax + 0xCu, c.ecx);  // 004990E2 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 004990E5 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 004990EB lea edx, [esp+0x18]
    c.ebx = 0x8BD5B2F2u;  // 004990EF mov ebx, 0x8BD5B2F2
    Push(c, c.edx);  // 004990F4 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004990F5 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004990FB mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004990FF mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00499108);  // 00499103 call 0x004641E0
    c.esi = c.eax;  // 00499108 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049910A lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049910E push eax
    c.ecx = c.esp + 0x1Cu;  // 0049910F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00499113 push ecx
    c.ecx = c.esi;  // 00499114 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049911B);  // 00499116 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049911B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00499122 jnz 0x0049913F
        c.edx = c.esp + 0x18u;  // 00499124 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00499128 push edx
        c.eax = c.esp + 0x14u;  // 00499129 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049912D push eax
        c.ecx = c.esi;  // 0049912E mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499130 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00499134 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049913D);  // 00499138 call 0x004608A0
        c.eax = R32(c.eax);  // 0049913D mov eax, [eax]
    }
    c.ecx = R32(0x8C62F8u);  // 0049913F mov ecx, [0x008C62F8]
    W32(c.eax + 0xCu, c.ecx);  // 00499145 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00499148 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049914E lea edx, [esp+0x18]
    c.ebx = 0x345EAC56u;  // 00499152 mov ebx, 0x345EAC56
    Push(c, c.edx);  // 00499157 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00499158 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049915E mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00499162 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049916B);  // 00499166 call 0x004641E0
    c.esi = c.eax;  // 0049916B mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049916D lea eax, [esp+0x10]
    Push(c, c.eax);  // 00499171 push eax
    c.ecx = c.esp + 0x1Cu;  // 00499172 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00499176 push ecx
    c.ecx = c.esi;  // 00499177 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049917E);  // 00499179 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049917E mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00499185 jnz 0x004991A2
        c.edx = c.esp + 0x18u;  // 00499187 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049918B push edx
        c.eax = c.esp + 0x14u;  // 0049918C lea eax, [esp+0x14]
        Push(c, c.eax);  // 00499190 push eax
        c.ecx = c.esi;  // 00499191 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499193 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00499197 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004991A0);  // 0049919B call 0x004608A0
        c.eax = R32(c.eax);  // 004991A0 mov eax, [eax]
    }
    c.ecx = R32(0x8C6304u);  // 004991A2 mov ecx, [0x008C6304]
    W32(c.eax + 0xCu, c.ecx);  // 004991A8 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 004991AB mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 004991B1 lea edx, [esp+0x18]
    c.ebx = 0x8BA57D6Au;  // 004991B5 mov ebx, 0x8BA57D6A
    Push(c, c.edx);  // 004991BA push edx
    c.ecx = c.ecx + 0x19Cu;  // 004991BB add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004991C1 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004991C5 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004991CE);  // 004991C9 call 0x004641E0
    c.esi = c.eax;  // 004991CE mov esi, eax
    c.eax = c.esp + 0x10u;  // 004991D0 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004991D4 push eax
    c.ecx = c.esp + 0x1Cu;  // 004991D5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004991D9 push ecx
    c.ecx = c.esi;  // 004991DA mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004991E1);  // 004991DC call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004991E1 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004991E8 jnz 0x00499205
        c.edx = c.esp + 0x18u;  // 004991EA lea edx, [esp+0x18]
        Push(c, c.edx);  // 004991EE push edx
        c.eax = c.esp + 0x14u;  // 004991EF lea eax, [esp+0x14]
        Push(c, c.eax);  // 004991F3 push eax
        c.ecx = c.esi;  // 004991F4 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004991F6 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004991FA mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00499203);  // 004991FE call 0x004608A0
        c.eax = R32(c.eax);  // 00499203 mov eax, [eax]
    }
    c.ecx = R32(0x8C6310u);  // 00499205 mov ecx, [0x008C6310]
    W32(c.eax + 0xCu, c.ecx);  // 0049920B mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049920E mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00499214 lea edx, [esp+0x18]
    c.ebx = 0x95F5A760u;  // 00499218 mov ebx, 0x95F5A760
    Push(c, c.edx);  // 0049921D push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049921E add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00499224 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00499228 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00499231);  // 0049922C call 0x004641E0
    c.esi = c.eax;  // 00499231 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00499233 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00499237 push eax
    c.ecx = c.esp + 0x1Cu;  // 00499238 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049923C push ecx
    c.ecx = c.esi;  // 0049923D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00499244);  // 0049923F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00499244 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049924B jnz 0x00499268
        c.edx = c.esp + 0x18u;  // 0049924D lea edx, [esp+0x18]
        Push(c, c.edx);  // 00499251 push edx
        c.eax = c.esp + 0x14u;  // 00499252 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00499256 push eax
        c.ecx = c.esi;  // 00499257 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499259 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049925D mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00499266);  // 00499261 call 0x004608A0
        c.eax = R32(c.eax);  // 00499266 mov eax, [eax]
    }
    c.ecx = R32(0x8C631Cu);  // 00499268 mov ecx, [0x008C631C]
    W32(c.eax + 0xCu, c.ecx);  // 0049926E mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00499271 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00499277 lea edx, [esp+0x18]
    c.ebx = 0xBEB4F706u;  // 0049927B mov ebx, 0xBEB4F706
    Push(c, c.edx);  // 00499280 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00499281 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00499287 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049928B mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00499294);  // 0049928F call 0x004641E0
    c.esi = c.eax;  // 00499294 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00499296 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049929A push eax
    c.ecx = c.esp + 0x1Cu;  // 0049929B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049929F push ecx
    c.ecx = c.esi;  // 004992A0 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004992A7);  // 004992A2 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004992A7 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004992AE jnz 0x004992CB
        c.edx = c.esp + 0x18u;  // 004992B0 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004992B4 push edx
        c.eax = c.esp + 0x14u;  // 004992B5 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004992B9 push eax
        c.ecx = c.esi;  // 004992BA mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004992BC mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004992C0 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004992C9);  // 004992C4 call 0x004608A0
        c.eax = R32(c.eax);  // 004992C9 mov eax, [eax]
    }
    c.ecx = R32(0x8C6328u);  // 004992CB mov ecx, [0x008C6328]
    W32(c.eax + 0xCu, c.ecx);  // 004992D1 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 004992D4 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 004992DA lea edx, [esp+0x18]
    c.ebx = 0x8BA57D74u;  // 004992DE mov ebx, 0x8BA57D74
    Push(c, c.edx);  // 004992E3 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004992E4 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004992EA mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004992EE mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004992F7);  // 004992F2 call 0x004641E0
    c.esi = c.eax;  // 004992F7 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004992F9 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004992FD push eax
    c.ecx = c.esp + 0x1Cu;  // 004992FE lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00499302 push ecx
    c.ecx = c.esi;  // 00499303 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049930A);  // 00499305 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049930A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00499311 jnz 0x0049932E
        c.edx = c.esp + 0x18u;  // 00499313 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00499317 push edx
        c.eax = c.esp + 0x14u;  // 00499318 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049931C push eax
        c.ecx = c.esi;  // 0049931D mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049931F mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00499323 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049932C);  // 00499327 call 0x004608A0
        c.eax = R32(c.eax);  // 0049932C mov eax, [eax]
    }
    c.ecx = R32(0x8C6334u);  // 0049932E mov ecx, [0x008C6334]
    W32(c.eax + 0xCu, c.ecx);  // 00499334 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00499337 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049933D lea edx, [esp+0x18]
    c.ebx = 0x95F5DF60u;  // 00499341 mov ebx, 0x95F5DF60
    Push(c, c.edx);  // 00499346 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00499347 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049934D mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00499351 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049935A);  // 00499355 call 0x004641E0
    c.esi = c.eax;  // 0049935A mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049935C lea eax, [esp+0x10]
    Push(c, c.eax);  // 00499360 push eax
    c.ecx = c.esp + 0x1Cu;  // 00499361 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00499365 push ecx
    c.ecx = c.esi;  // 00499366 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049936D);  // 00499368 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049936D mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00499374 jnz 0x00499391
        c.edx = c.esp + 0x18u;  // 00499376 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049937A push edx
        c.eax = c.esp + 0x14u;  // 0049937B lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049937F push eax
        c.ecx = c.esi;  // 00499380 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499382 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00499386 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049938F);  // 0049938A call 0x004608A0
        c.eax = R32(c.eax);  // 0049938F mov eax, [eax]
    }
    c.ecx = R32(0x8C6340u);  // 00499391 mov ecx, [0x008C6340]
    W32(c.eax + 0xCu, c.ecx);  // 00499397 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049939A mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 004993A0 lea edx, [esp+0x18]
    c.ebx = 0xBEBBF706u;  // 004993A4 mov ebx, 0xBEBBF706
    Push(c, c.edx);  // 004993A9 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004993AA add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004993B0 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004993B4 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004993BD);  // 004993B8 call 0x004641E0
    c.esi = c.eax;  // 004993BD mov esi, eax
    c.eax = c.esp + 0x10u;  // 004993BF lea eax, [esp+0x10]
    Push(c, c.eax);  // 004993C3 push eax
    c.ecx = c.esp + 0x1Cu;  // 004993C4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004993C8 push ecx
    c.ecx = c.esi;  // 004993C9 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004993D0);  // 004993CB call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004993D0 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004993D7 jnz 0x004993F4
        c.edx = c.esp + 0x18u;  // 004993D9 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004993DD push edx
        c.eax = c.esp + 0x14u;  // 004993DE lea eax, [esp+0x14]
        Push(c, c.eax);  // 004993E2 push eax
        c.ecx = c.esi;  // 004993E3 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004993E5 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004993E9 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004993F2);  // 004993ED call 0x004608A0
        c.eax = R32(c.eax);  // 004993F2 mov eax, [eax]
    }
    c.ecx = R32(0x8C634Cu);  // 004993F4 mov ecx, [0x008C634C]
    W32(c.eax + 0xCu, c.ecx);  // 004993FA mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 004993FD mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00499403 lea edx, [esp+0x18]
    c.ebx = 0x8AF9A2F2u;  // 00499407 mov ebx, 0x8AF9A2F2
    Push(c, c.edx);  // 0049940C push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049940D add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00499413 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00499417 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00499420);  // 0049941B call 0x004641E0
    c.esi = c.eax;  // 00499420 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00499422 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00499426 push eax
    c.ecx = c.esp + 0x1Cu;  // 00499427 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049942B push ecx
    c.ecx = c.esi;  // 0049942C mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00499433);  // 0049942E call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00499433 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049943A jnz 0x00499457
        c.edx = c.esp + 0x18u;  // 0049943C lea edx, [esp+0x18]
        Push(c, c.edx);  // 00499440 push edx
        c.eax = c.esp + 0x14u;  // 00499441 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00499445 push eax
        c.ecx = c.esi;  // 00499446 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499448 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049944C mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00499455);  // 00499450 call 0x004608A0
        c.eax = R32(c.eax);  // 00499455 mov eax, [eax]
    }
    c.ecx = R32(0x8C62D4u);  // 00499457 mov ecx, [0x008C62D4]
    W32(c.eax + 0xCu, c.ecx);  // 0049945D mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00499460 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00499466 lea edx, [esp+0x18]
    c.ebx = 0xE0D0EEA0u;  // 0049946A mov ebx, 0xE0D0EEA0
    Push(c, c.edx);  // 0049946F push edx
    c.ecx = c.ecx + 0x19Cu;  // 00499470 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00499476 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049947A mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00499483);  // 0049947E call 0x004641E0
    c.esi = c.eax;  // 00499483 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00499485 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00499489 push eax
    c.ecx = c.esp + 0x1Cu;  // 0049948A lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049948E push ecx
    c.ecx = c.esi;  // 0049948F mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00499496);  // 00499491 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00499496 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049949D jnz 0x004994BA
        c.edx = c.esp + 0x18u;  // 0049949F lea edx, [esp+0x18]
        Push(c, c.edx);  // 004994A3 push edx
        c.eax = c.esp + 0x14u;  // 004994A4 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004994A8 push eax
        c.ecx = c.esi;  // 004994A9 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004994AB mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004994AF mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004994B8);  // 004994B3 call 0x004608A0
        c.eax = R32(c.eax);  // 004994B8 mov eax, [eax]
    }
    c.ecx = R32(0x8C62A4u);  // 004994BA mov ecx, [0x008C62A4]
    W32(c.eax + 0xCu, c.ecx);  // 004994C0 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 004994C3 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 004994C9 lea edx, [esp+0x18]
    c.ebx = 0x8A8B7C57u;  // 004994CD mov ebx, 0x8A8B7C57
    Push(c, c.edx);  // 004994D2 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004994D3 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004994D9 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004994DD mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004994E6);  // 004994E1 call 0x004641E0
    c.esi = c.eax;  // 004994E6 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004994E8 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004994EC push eax
    c.ecx = c.esp + 0x1Cu;  // 004994ED lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004994F1 push ecx
    c.ecx = c.esi;  // 004994F2 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004994F9);  // 004994F4 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004994F9 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00499500 jnz 0x0049951D
        c.edx = c.esp + 0x18u;  // 00499502 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00499506 push edx
        c.eax = c.esp + 0x14u;  // 00499507 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049950B push eax
        c.ecx = c.esi;  // 0049950C mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049950E mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00499512 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049951B);  // 00499516 call 0x004608A0
        c.eax = R32(c.eax);  // 0049951B mov eax, [eax]
    }
    c.ecx = R32(0x8C62E0u);  // 0049951D mov ecx, [0x008C62E0]
    W32(c.eax + 0xCu, c.ecx);  // 00499523 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00499526 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049952C lea edx, [esp+0x18]
    c.ebx = 0x8A8B7C54u;  // 00499530 mov ebx, 0x8A8B7C54
    Push(c, c.edx);  // 00499535 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00499536 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049953C mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00499540 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00499549);  // 00499544 call 0x004641E0
    c.esi = c.eax;  // 00499549 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049954B lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049954F push eax
    c.ecx = c.esp + 0x1Cu;  // 00499550 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00499554 push ecx
    c.ecx = c.esi;  // 00499555 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049955C);  // 00499557 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049955C mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00499563 jnz 0x00499591
        c.edx = c.esp + 0x18u;  // 00499565 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00499569 push edx
        c.eax = c.esp + 0x14u;  // 0049956A lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049956E push eax
        c.ecx = c.esi;  // 0049956F mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499571 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00499575 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049957E);  // 00499579 call 0x004608A0
        c.eax = R32(c.eax);  // 0049957E mov eax, [eax]
        c.ecx = R32(0x8C62ECu);  // 00499580 mov ecx, [0x008C62EC]
        W32(c.eax + 0xCu, c.ecx);  // 00499586 mov [eax+0x0C], ecx
        c.edi = Pop(c);  // 00499589 pop edi
        c.esi = Pop(c);  // 0049958A pop esi
        c.ebp = Pop(c);  // 0049958B pop ebp
        c.ebx = Pop(c);  // 0049958C pop ebx
        c.esp = c.ebp;  // 0049958D mov esp, ebp
        c.ebp = Pop(c);  // 0049958F pop ebp
        return Ret(c);  // 00499590 ret
    }
    c.edx = R32(0x8C62ECu);  // 00499591 mov edx, [0x008C62EC]
    c.edi = Pop(c);  // 00499597 pop edi
    W32(c.eax + 0xCu, c.edx);  // 00499598 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 0049959B pop esi
    c.ebp = Pop(c);  // 0049959C pop ebp
    c.ebx = Pop(c);  // 0049959D pop ebx
    c.esp = c.ebp;  // 0049959E mov esp, ebp
    c.ebp = Pop(c);  // 004995A0 pop ebp
    return Ret(c);  // 004995A1 ret
}

// BroLvl_oran_HalftrackPassenger3Anims_4995B0 (004995B0): calls StringMap_Index_PROLOGUE_461120 ("oran_halftrack_passenger3"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE (the same code as BroLvl_oran_HalftrackPassenger2Anims, 0x00498F80, of ORAN)
void BroLvl_oran_HalftrackPassenger3Anims_4995B0(X86Context& c) {
    Push(c, c.ebp);  // 004995B0 push ebp
    c.ebp = c.esp;  // 004995B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 004995B3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x10u;  // 004995B6 sub esp, 0x10
    c.ecx = R32(0x921D04u);  // 004995B9 mov ecx, [0x00921D04]
    Push(c, c.ebx);  // 004995BF push ebx
    Push(c, c.ebp);  // 004995C0 push ebp
    Push(c, c.esi);  // 004995C1 push esi
    Push(c, c.edi);  // 004995C2 push edi
    Push(c, 0x7F8E94u);  // 004995C3 push 0x7F8E94
    c.eax = c.esp + 0x14u;  // 004995C8 lea eax, [esp+0x14]
    c.edi = 0xDF2344AFu;  // 004995CC mov edi, 0xDF2344AF
    Push(c, c.eax);  // 004995D1 push eax
    c.ecx = c.ecx + 0x238u;  // 004995D2 add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 004995D8 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x004995E1);  // 004995DC call 0x00461120
    c.ecx = c.eax;  // 004995E1 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004995E8);  // 004995E3 call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 004995E8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004995EC push ecx
    c.ecx = R32(0x921D04u);  // 004995ED mov ecx, [0x00921D04]
    c.ebx = 0x8AA69263u;  // 004995F3 mov ebx, 0x8AA69263
    c.ecx = c.ecx + 0x19Cu;  // 004995F8 add ecx, 0x19C
    W32(c.esp + 0x1Cu, c.ebx);  // 004995FE mov [esp+0x1C], ebx
    W32(c.esp + 0x14u, c.edi);  // 00499602 mov [esp+0x14], edi
    CallAt(c, 0x004641E0, 0x0049960B);  // 00499606 call 0x004641E0
    c.esi = c.eax;  // 0049960B mov esi, eax
    c.edx = c.esp + 0x18u;  // 0049960D lea edx, [esp+0x18]
    Push(c, c.edx);  // 00499611 push edx
    c.eax = c.esp + 0x14u;  // 00499612 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00499616 push eax
    c.ecx = c.esi;  // 00499617 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049961E);  // 00499619 call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0049961E mov eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x8u);  // 00499622 mov ecx, [esi+0x08]
    c.ebp = 0u;  // 00499625 xor ebp, ebp
    if (c.eax == c.ecx) {  // 00499629 jnz 0x00499646
        c.ecx = c.esp + 0x18u;  // 0049962B lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0049962F push ecx
        c.edx = c.esp + 0x14u;  // 00499630 lea edx, [esp+0x14]
        Push(c, c.edx);  // 00499634 push edx
        c.ecx = c.esi;  // 00499635 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499637 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049963B mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00499644);  // 0049963F call 0x004608A0
        c.eax = R32(c.eax);  // 00499644 mov eax, [eax]
    }
    c.ecx = R32(0x8C6C88u);  // 00499646 mov ecx, [0x008C6C88]
    W32(c.eax + 0xCu, c.ecx);  // 0049964C mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049964F mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00499655 lea edx, [esp+0x18]
    c.ebx = 0x140AAA8Fu;  // 00499659 mov ebx, 0x140AAA8F
    Push(c, c.edx);  // 0049965E push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049965F add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00499665 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00499669 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00499672);  // 0049966D call 0x004641E0
    c.esi = c.eax;  // 00499672 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00499674 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00499678 push eax
    c.ecx = c.esp + 0x1Cu;  // 00499679 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049967D push ecx
    c.ecx = c.esi;  // 0049967E mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00499685);  // 00499680 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00499685 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049968C jnz 0x004996A9
        c.edx = c.esp + 0x18u;  // 0049968E lea edx, [esp+0x18]
        Push(c, c.edx);  // 00499692 push edx
        c.eax = c.esp + 0x14u;  // 00499693 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00499697 push eax
        c.ecx = c.esi;  // 00499698 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049969A mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049969E mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004996A7);  // 004996A2 call 0x004608A0
        c.eax = R32(c.eax);  // 004996A7 mov eax, [eax]
    }
    c.ecx = R32(0x8C6CA0u);  // 004996A9 mov ecx, [0x008C6CA0]
    W32(c.eax + 0xCu, c.ecx);  // 004996AF mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 004996B2 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 004996B8 lea edx, [esp+0x18]
    c.ebx = 0x3453EC23u;  // 004996BC mov ebx, 0x3453EC23
    Push(c, c.edx);  // 004996C1 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004996C2 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004996C8 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004996CC mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004996D5);  // 004996D0 call 0x004641E0
    c.esi = c.eax;  // 004996D5 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004996D7 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004996DB push eax
    c.ecx = c.esp + 0x1Cu;  // 004996DC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004996E0 push ecx
    c.ecx = c.esi;  // 004996E1 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004996E8);  // 004996E3 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004996E8 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004996EF jnz 0x0049970C
        c.edx = c.esp + 0x18u;  // 004996F1 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004996F5 push edx
        c.eax = c.esp + 0x14u;  // 004996F6 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004996FA push eax
        c.ecx = c.esi;  // 004996FB mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004996FD mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00499701 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049970A);  // 00499705 call 0x004608A0
        c.eax = R32(c.eax);  // 0049970A mov eax, [eax]
    }
    c.ecx = R32(0x8C6C94u);  // 0049970C mov ecx, [0x008C6C94]
    W32(c.eax + 0xCu, c.ecx);  // 00499712 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00499715 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049971B lea edx, [esp+0x18]
    c.ebx = 0x8BD5B2F2u;  // 0049971F mov ebx, 0x8BD5B2F2
    Push(c, c.edx);  // 00499724 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00499725 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049972B mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049972F mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00499738);  // 00499733 call 0x004641E0
    c.esi = c.eax;  // 00499738 mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049973A lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049973E push eax
    c.ecx = c.esp + 0x1Cu;  // 0049973F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00499743 push ecx
    c.ecx = c.esi;  // 00499744 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049974B);  // 00499746 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049974B mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00499752 jnz 0x0049976F
        c.edx = c.esp + 0x18u;  // 00499754 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00499758 push edx
        c.eax = c.esp + 0x14u;  // 00499759 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049975D push eax
        c.ecx = c.esi;  // 0049975E mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499760 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00499764 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049976D);  // 00499768 call 0x004608A0
        c.eax = R32(c.eax);  // 0049976D mov eax, [eax]
    }
    c.ecx = R32(0x8C6CD0u);  // 0049976F mov ecx, [0x008C6CD0]
    W32(c.eax + 0xCu, c.ecx);  // 00499775 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00499778 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049977E lea edx, [esp+0x18]
    c.ebx = 0x345EAC56u;  // 00499782 mov ebx, 0x345EAC56
    Push(c, c.edx);  // 00499787 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00499788 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049978E mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00499792 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049979B);  // 00499796 call 0x004641E0
    c.esi = c.eax;  // 0049979B mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049979D lea eax, [esp+0x10]
    Push(c, c.eax);  // 004997A1 push eax
    c.ecx = c.esp + 0x1Cu;  // 004997A2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004997A6 push ecx
    c.ecx = c.esi;  // 004997A7 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004997AE);  // 004997A9 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004997AE mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004997B5 jnz 0x004997D2
        c.edx = c.esp + 0x18u;  // 004997B7 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004997BB push edx
        c.eax = c.esp + 0x14u;  // 004997BC lea eax, [esp+0x14]
        Push(c, c.eax);  // 004997C0 push eax
        c.ecx = c.esi;  // 004997C1 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004997C3 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004997C7 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004997D0);  // 004997CB call 0x004608A0
        c.eax = R32(c.eax);  // 004997D0 mov eax, [eax]
    }
    c.ecx = R32(0x8C6CDCu);  // 004997D2 mov ecx, [0x008C6CDC]
    W32(c.eax + 0xCu, c.ecx);  // 004997D8 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 004997DB mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 004997E1 lea edx, [esp+0x18]
    c.ebx = 0x8BA57D6Au;  // 004997E5 mov ebx, 0x8BA57D6A
    Push(c, c.edx);  // 004997EA push edx
    c.ecx = c.ecx + 0x19Cu;  // 004997EB add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004997F1 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004997F5 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004997FE);  // 004997F9 call 0x004641E0
    c.esi = c.eax;  // 004997FE mov esi, eax
    c.eax = c.esp + 0x10u;  // 00499800 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00499804 push eax
    c.ecx = c.esp + 0x1Cu;  // 00499805 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00499809 push ecx
    c.ecx = c.esi;  // 0049980A mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00499811);  // 0049980C call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00499811 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00499818 jnz 0x00499835
        c.edx = c.esp + 0x18u;  // 0049981A lea edx, [esp+0x18]
        Push(c, c.edx);  // 0049981E push edx
        c.eax = c.esp + 0x14u;  // 0049981F lea eax, [esp+0x14]
        Push(c, c.eax);  // 00499823 push eax
        c.ecx = c.esi;  // 00499824 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499826 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049982A mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00499833);  // 0049982E call 0x004608A0
        c.eax = R32(c.eax);  // 00499833 mov eax, [eax]
    }
    c.ecx = R32(0x8C6CE8u);  // 00499835 mov ecx, [0x008C6CE8]
    W32(c.eax + 0xCu, c.ecx);  // 0049983B mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 0049983E mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00499844 lea edx, [esp+0x18]
    c.ebx = 0x95F5A760u;  // 00499848 mov ebx, 0x95F5A760
    Push(c, c.edx);  // 0049984D push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049984E add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00499854 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00499858 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00499861);  // 0049985C call 0x004641E0
    c.esi = c.eax;  // 00499861 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00499863 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00499867 push eax
    c.ecx = c.esp + 0x1Cu;  // 00499868 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0049986C push ecx
    c.ecx = c.esi;  // 0049986D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00499874);  // 0049986F call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00499874 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0049987B jnz 0x00499898
        c.edx = c.esp + 0x18u;  // 0049987D lea edx, [esp+0x18]
        Push(c, c.edx);  // 00499881 push edx
        c.eax = c.esp + 0x14u;  // 00499882 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00499886 push eax
        c.ecx = c.esi;  // 00499887 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499889 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 0049988D mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00499896);  // 00499891 call 0x004608A0
        c.eax = R32(c.eax);  // 00499896 mov eax, [eax]
    }
    c.ecx = R32(0x8C6CF4u);  // 00499898 mov ecx, [0x008C6CF4]
    W32(c.eax + 0xCu, c.ecx);  // 0049989E mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 004998A1 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 004998A7 lea edx, [esp+0x18]
    c.ebx = 0xBEB4F706u;  // 004998AB mov ebx, 0xBEB4F706
    Push(c, c.edx);  // 004998B0 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004998B1 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004998B7 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004998BB mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004998C4);  // 004998BF call 0x004641E0
    c.esi = c.eax;  // 004998C4 mov esi, eax
    c.eax = c.esp + 0x10u;  // 004998C6 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004998CA push eax
    c.ecx = c.esp + 0x1Cu;  // 004998CB lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004998CF push ecx
    c.ecx = c.esi;  // 004998D0 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x004998D7);  // 004998D2 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 004998D7 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004998DE jnz 0x004998FB
        c.edx = c.esp + 0x18u;  // 004998E0 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004998E4 push edx
        c.eax = c.esp + 0x14u;  // 004998E5 lea eax, [esp+0x14]
        Push(c, c.eax);  // 004998E9 push eax
        c.ecx = c.esi;  // 004998EA mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004998EC mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004998F0 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004998F9);  // 004998F4 call 0x004608A0
        c.eax = R32(c.eax);  // 004998F9 mov eax, [eax]
    }
    c.ecx = R32(0x8C6D00u);  // 004998FB mov ecx, [0x008C6D00]
    W32(c.eax + 0xCu, c.ecx);  // 00499901 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00499904 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049990A lea edx, [esp+0x18]
    c.ebx = 0x8BA57D74u;  // 0049990E mov ebx, 0x8BA57D74
    Push(c, c.edx);  // 00499913 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00499914 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049991A mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 0049991E mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00499927);  // 00499922 call 0x004641E0
    c.esi = c.eax;  // 00499927 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00499929 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0049992D push eax
    c.ecx = c.esp + 0x1Cu;  // 0049992E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00499932 push ecx
    c.ecx = c.esi;  // 00499933 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049993A);  // 00499935 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049993A mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00499941 jnz 0x0049995E
        c.edx = c.esp + 0x18u;  // 00499943 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00499947 push edx
        c.eax = c.esp + 0x14u;  // 00499948 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0049994C push eax
        c.ecx = c.esi;  // 0049994D mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 0049994F mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00499953 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x0049995C);  // 00499957 call 0x004608A0
        c.eax = R32(c.eax);  // 0049995C mov eax, [eax]
    }
    c.ecx = R32(0x8C6D0Cu);  // 0049995E mov ecx, [0x008C6D0C]
    W32(c.eax + 0xCu, c.ecx);  // 00499964 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00499967 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 0049996D lea edx, [esp+0x18]
    c.ebx = 0x95F5DF60u;  // 00499971 mov ebx, 0x95F5DF60
    Push(c, c.edx);  // 00499976 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00499977 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 0049997D mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00499981 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x0049998A);  // 00499985 call 0x004641E0
    c.esi = c.eax;  // 0049998A mov esi, eax
    c.eax = c.esp + 0x10u;  // 0049998C lea eax, [esp+0x10]
    Push(c, c.eax);  // 00499990 push eax
    c.ecx = c.esp + 0x1Cu;  // 00499991 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00499995 push ecx
    c.ecx = c.esi;  // 00499996 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049999D);  // 00499998 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 0049999D mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 004999A4 jnz 0x004999C1
        c.edx = c.esp + 0x18u;  // 004999A6 lea edx, [esp+0x18]
        Push(c, c.edx);  // 004999AA push edx
        c.eax = c.esp + 0x14u;  // 004999AB lea eax, [esp+0x14]
        Push(c, c.eax);  // 004999AF push eax
        c.ecx = c.esi;  // 004999B0 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 004999B2 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 004999B6 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x004999BF);  // 004999BA call 0x004608A0
        c.eax = R32(c.eax);  // 004999BF mov eax, [eax]
    }
    c.ecx = R32(0x8C6D18u);  // 004999C1 mov ecx, [0x008C6D18]
    W32(c.eax + 0xCu, c.ecx);  // 004999C7 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 004999CA mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 004999D0 lea edx, [esp+0x18]
    c.ebx = 0xBEBBF706u;  // 004999D4 mov ebx, 0xBEBBF706
    Push(c, c.edx);  // 004999D9 push edx
    c.ecx = c.ecx + 0x19Cu;  // 004999DA add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 004999E0 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 004999E4 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x004999ED);  // 004999E8 call 0x004641E0
    c.esi = c.eax;  // 004999ED mov esi, eax
    c.eax = c.esp + 0x10u;  // 004999EF lea eax, [esp+0x10]
    Push(c, c.eax);  // 004999F3 push eax
    c.ecx = c.esp + 0x1Cu;  // 004999F4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004999F8 push ecx
    c.ecx = c.esi;  // 004999F9 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00499A00);  // 004999FB call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00499A00 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00499A07 jnz 0x00499A24
        c.edx = c.esp + 0x18u;  // 00499A09 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00499A0D push edx
        c.eax = c.esp + 0x14u;  // 00499A0E lea eax, [esp+0x14]
        Push(c, c.eax);  // 00499A12 push eax
        c.ecx = c.esi;  // 00499A13 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499A15 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00499A19 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00499A22);  // 00499A1D call 0x004608A0
        c.eax = R32(c.eax);  // 00499A22 mov eax, [eax]
    }
    c.ecx = R32(0x8C6D24u);  // 00499A24 mov ecx, [0x008C6D24]
    W32(c.eax + 0xCu, c.ecx);  // 00499A2A mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00499A2D mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00499A33 lea edx, [esp+0x18]
    c.ebx = 0x8AF9A2F2u;  // 00499A37 mov ebx, 0x8AF9A2F2
    Push(c, c.edx);  // 00499A3C push edx
    c.ecx = c.ecx + 0x19Cu;  // 00499A3D add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00499A43 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00499A47 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00499A50);  // 00499A4B call 0x004641E0
    c.esi = c.eax;  // 00499A50 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00499A52 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00499A56 push eax
    c.ecx = c.esp + 0x1Cu;  // 00499A57 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00499A5B push ecx
    c.ecx = c.esi;  // 00499A5C mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00499A63);  // 00499A5E call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00499A63 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00499A6A jnz 0x00499A87
        c.edx = c.esp + 0x18u;  // 00499A6C lea edx, [esp+0x18]
        Push(c, c.edx);  // 00499A70 push edx
        c.eax = c.esp + 0x14u;  // 00499A71 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00499A75 push eax
        c.ecx = c.esi;  // 00499A76 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499A78 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00499A7C mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00499A85);  // 00499A80 call 0x004608A0
        c.eax = R32(c.eax);  // 00499A85 mov eax, [eax]
    }
    c.ecx = R32(0x8C6CACu);  // 00499A87 mov ecx, [0x008C6CAC]
    W32(c.eax + 0xCu, c.ecx);  // 00499A8D mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00499A90 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00499A96 lea edx, [esp+0x18]
    c.ebx = 0xE0D0EEA0u;  // 00499A9A mov ebx, 0xE0D0EEA0
    Push(c, c.edx);  // 00499A9F push edx
    c.ecx = c.ecx + 0x19Cu;  // 00499AA0 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00499AA6 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00499AAA mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00499AB3);  // 00499AAE call 0x004641E0
    c.esi = c.eax;  // 00499AB3 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00499AB5 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00499AB9 push eax
    c.ecx = c.esp + 0x1Cu;  // 00499ABA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00499ABE push ecx
    c.ecx = c.esi;  // 00499ABF mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00499AC6);  // 00499AC1 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00499AC6 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00499ACD jnz 0x00499AEA
        c.edx = c.esp + 0x18u;  // 00499ACF lea edx, [esp+0x18]
        Push(c, c.edx);  // 00499AD3 push edx
        c.eax = c.esp + 0x14u;  // 00499AD4 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00499AD8 push eax
        c.ecx = c.esi;  // 00499AD9 mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499ADB mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00499ADF mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00499AE8);  // 00499AE3 call 0x004608A0
        c.eax = R32(c.eax);  // 00499AE8 mov eax, [eax]
    }
    c.ecx = R32(0x8C6C7Cu);  // 00499AEA mov ecx, [0x008C6C7C]
    W32(c.eax + 0xCu, c.ecx);  // 00499AF0 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00499AF3 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00499AF9 lea edx, [esp+0x18]
    c.ebx = 0x8A8B7C57u;  // 00499AFD mov ebx, 0x8A8B7C57
    Push(c, c.edx);  // 00499B02 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00499B03 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00499B09 mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00499B0D mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00499B16);  // 00499B11 call 0x004641E0
    c.esi = c.eax;  // 00499B16 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00499B18 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00499B1C push eax
    c.ecx = c.esp + 0x1Cu;  // 00499B1D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00499B21 push ecx
    c.ecx = c.esi;  // 00499B22 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00499B29);  // 00499B24 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00499B29 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00499B30 jnz 0x00499B4D
        c.edx = c.esp + 0x18u;  // 00499B32 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00499B36 push edx
        c.eax = c.esp + 0x14u;  // 00499B37 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00499B3B push eax
        c.ecx = c.esi;  // 00499B3C mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499B3E mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00499B42 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00499B4B);  // 00499B46 call 0x004608A0
        c.eax = R32(c.eax);  // 00499B4B mov eax, [eax]
    }
    c.ecx = R32(0x8C6CB8u);  // 00499B4D mov ecx, [0x008C6CB8]
    W32(c.eax + 0xCu, c.ecx);  // 00499B53 mov [eax+0x0C], ecx
    c.ecx = R32(0x921D04u);  // 00499B56 mov ecx, [0x00921D04]
    c.edx = c.esp + 0x18u;  // 00499B5C lea edx, [esp+0x18]
    c.ebx = 0x8A8B7C54u;  // 00499B60 mov ebx, 0x8A8B7C54
    Push(c, c.edx);  // 00499B65 push edx
    c.ecx = c.ecx + 0x19Cu;  // 00499B66 add ecx, 0x19C
    W32(c.esp + 0x14u, c.ebx);  // 00499B6C mov [esp+0x14], ebx
    W32(c.esp + 0x1Cu, c.edi);  // 00499B70 mov [esp+0x1C], edi
    CallAt(c, 0x004641E0, 0x00499B79);  // 00499B74 call 0x004641E0
    c.esi = c.eax;  // 00499B79 mov esi, eax
    c.eax = c.esp + 0x10u;  // 00499B7B lea eax, [esp+0x10]
    Push(c, c.eax);  // 00499B7F push eax
    c.ecx = c.esp + 0x1Cu;  // 00499B80 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00499B84 push ecx
    c.ecx = c.esi;  // 00499B85 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00499B8C);  // 00499B87 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00499B8C mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00499B93 jnz 0x00499BC1
        c.edx = c.esp + 0x18u;  // 00499B95 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00499B99 push edx
        c.eax = c.esp + 0x14u;  // 00499B9A lea eax, [esp+0x14]
        Push(c, c.eax);  // 00499B9E push eax
        c.ecx = c.esi;  // 00499B9F mov ecx, esi
        W32(c.esp + 0x20u, c.ebx);  // 00499BA1 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebp);  // 00499BA5 mov [esp+0x24], ebp
        CallAt(c, 0x004608A0, 0x00499BAE);  // 00499BA9 call 0x004608A0
        c.eax = R32(c.eax);  // 00499BAE mov eax, [eax]
        c.ecx = R32(0x8C6CC4u);  // 00499BB0 mov ecx, [0x008C6CC4]
        W32(c.eax + 0xCu, c.ecx);  // 00499BB6 mov [eax+0x0C], ecx
        c.edi = Pop(c);  // 00499BB9 pop edi
        c.esi = Pop(c);  // 00499BBA pop esi
        c.ebp = Pop(c);  // 00499BBB pop ebp
        c.ebx = Pop(c);  // 00499BBC pop ebx
        c.esp = c.ebp;  // 00499BBD mov esp, ebp
        c.ebp = Pop(c);  // 00499BBF pop ebp
        return Ret(c);  // 00499BC0 ret
    }
    c.edx = R32(0x8C6CC4u);  // 00499BC1 mov edx, [0x008C6CC4]
    c.edi = Pop(c);  // 00499BC7 pop edi
    W32(c.eax + 0xCu, c.edx);  // 00499BC8 mov [eax+0x0C], edx
    c.esi = Pop(c);  // 00499BCB pop esi
    c.ebp = Pop(c);  // 00499BCC pop ebp
    c.ebx = Pop(c);  // 00499BCD pop ebx
    c.esp = c.ebp;  // 00499BCE mov esp, ebp
    c.ebp = Pop(c);  // 00499BD0 pop ebp
    return Ret(c);  // 00499BD1 ret
}

// LevelScript_oran_CallFunctionByHash (004A6860): calls Scr_StartThreadFunctor1 (2 times), Scr_StartThread_ent_ent_i_PROLOGUE, Scr_StartThreadFunctor1 (7 times), Scr_StartThread_ent_i_ent_PROLOGUE, Scr_StartThreadFunctor1 (3 times), Scr_StartThread_ent_ent_PROLOGUE, Scr_StartThreadFunctor1 (2 times); threads of Bro__treefall_callbacked__treefall, Bro__spawner_gmi__KillFriends_MissionFail_OnDamage, BroScr_SetupStackers, Bro__spawner_gmi__KillFriends_Damage_Think, Bro_oran_zones__zone_override, Bro__window_gmi__new_window_break, BroScr_WindowBreakSetup, Bro_oran__MG_kill_zone, Bro__spawner_gmi__Allies_Death, Bro_oran_planes__Crash_Wait, Bro_oran_event1__Event2_Gate_Guy, BroScr_AiSpawnInit, Bro__util__Switch_Music, BroScr_SetupSpawnerTriggers, BroScr_SetupExploders, Bro_oran_airshow__Air_Show_Commentary, Bro__spawner_gmi__KillFriends_MissionFail_OnDeath, Bro_oran_planes__Kill, BroScr_PanzerfaustAmmoBox, Bro_oran_event3__Cleanup_Window_Shooters, BroScr_MgUserGoToNode, BroScr_EmptyFunc, Bro__spawner_gmi__tanksquish, Bro_oran_event3__Block_Backward_Progression, BroScr_SetupStackers_2, Bro__spawner_gmi__friendly_wave_callback, Bro_oran_airshow__DeleteSelfAtEndNode, Bro_oran__Start_Planes, Bro__spawner_gmi__Axis_Death, Bro_oran_airshow__Enemy_Death_Monitor, Bro_oran_event3__Out_Of_Convoy_2, BroScr_GetGameSkill, BroScr_DeleteEnt
void LevelScript_oran_CallFunctionByHash(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 004A6860 mov eax, [esp+0x04]
    if (c.eax <= 0x7803136Cu) {  // 004A6869 jnbe 0x004A6B44
        if (c.eax != 0x7803136Cu) {  // 004A686F jz 0x004A6B32
            if (c.eax <= 0x38369946u) {  // 004A687A jnbe 0x004A6A01
                if (c.eax != 0x38369946u) {  // 004A6880 jz 0x004A69F4
                    if (c.eax <= 0x1AF193C6u) {  // 004A688B jnbe 0x004A694A
                        if (c.eax != 0x1AF193C6u) {  // 004A6891 jz 0x004A6929
                            if (c.eax <= 0x515C11Cu) {  // 004A689C jnbe 0x004A68E3
                                if (c.eax != 0x515C11Cu) {  // 004A689E jz 0x004A68D6
                                    if (c.eax != 0x24380Au) {  // 004A68A5 jz 0x004A68C4
                                        if (c.eax != 0x3305D88u) goto loc_004A6DEC;  // 004A68AC jnz 0x004A6DEC
                                        c.eax = c.esp + 0xCu;  // 004A68B2 lea eax, [esp+0x0C]
                                        Push(c, c.eax);  // 004A68B6 push eax
                                        Push(c, c.ecx);  // 004A68B7 push ecx
                                        c.eax = c.esp;  // 004A68B8 mov eax, esp
                                        Push(c, 0x1288E0u);  // 004A68BA push 0x1288E0
                                        goto loc_004A6DA1;  // 004A68BF jmp 0x004A6DA1
                                    }
                                    c.edx = c.esp + 0xCu;  // 004A68C4 lea edx, [esp+0x0C]
                                    Push(c, c.edx);  // 004A68C8 push edx
                                    Push(c, c.ecx);  // 004A68C9 push ecx
                                    c.eax = c.esp;  // 004A68CA mov eax, esp
                                    Push(c, 0x19B6B0u);  // 004A68CC push 0x19B6B0
                                    goto loc_004A6DA1;  // 004A68D1 jmp 0x004A6DA1
                                }
                                Push(c, c.ecx);  // 004A68D6 push ecx
                                c.eax = c.esp;  // 004A68D7 mov eax, esp
                                Push(c, 0x14F560u);  // 004A68D9 push 0x14F560
                                goto loc_004A6DF7;  // 004A68DE jmp 0x004A6DF7
                            }
                            if (c.eax != 0x6025BBFu) {  // 004A68E8 jz 0x004A691C
                                if (c.eax != 0xBC95135u) goto loc_004A6DEC;  // 004A68EF jnz 0x004A6DEC
                                c.eax = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 004A68F5 cvttss2si eax, [esp+0x14]
                                c.ecx = c.esp + 0xCu;  // 004A68FB lea ecx, [esp+0x0C]
                                Push(c, c.ecx);  // 004A68FF push ecx
                                c.edx = c.esp + 0x8u;  // 004A6900 lea edx, [esp+0x08]
                                Push(c, c.edx);  // 004A6904 push edx
                                Push(c, c.ecx);  // 004A6905 push ecx
                                c.ecx = R32(c.esp + 0x14u);  // 004A6906 mov ecx, [esp+0x14]
                                W32(c.esp + 0x10u, c.eax);  // 004A690A mov [esp+0x10], eax
                                c.eax = c.esp;  // 004A690E mov eax, esp
                                W32(c.eax, c.ecx);  // 004A6910 mov [eax], ecx
                                Push(c, 0x19B540u);  // 004A6912 push 0x19B540
                                goto loc_004A6C5A;  // 004A6917 jmp 0x004A6C5A
                            }
                            Push(c, c.ecx);  // 004A691C push ecx
                            c.eax = c.esp;  // 004A691D mov eax, esp
                            Push(c, 0x46EE10u);  // 004A691F push 0x46EE10
                            goto loc_004A6DF7;  // 004A6924 jmp 0x004A6DF7
                        }
                        Push(c, c.ecx);  // 004A6929 push ecx
                        c.ecx = R32(c.esp + 0xCu);  // 004A692A mov ecx, [esp+0x0C]
                        c.eax = c.esp;  // 004A692E mov eax, esp
                        Push(c, 0x491240u);  // 004A6930 push 0x491240
                        Push(c, 0x0u);  // 004A6935 push 0x00
                        Push(c, 0x0u);  // 004A6937 push 0x00
                        Push(c, 0x0u);  // 004A6939 push 0x00
                        Push(c, 0x0u);  // 004A693B push 0x00
                        W32(c.eax, c.ecx);  // 004A693D mov [eax], ecx
                        CallAt(c, 0x0011A910, 0x004A6944);  // 004A693F call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 004A6944 add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 004A6947 mov al, 0x01
                        return Ret(c);  // 004A6949 ret
                    }
                    if (c.eax <= 0x3628E4EBu) {  // 004A694F jnbe 0x004A69C8
                        if (c.eax != 0x3628E4EBu) {  // 004A6951 jz 0x004A6993
                            if (c.eax != 0x24D37879u) {  // 004A6958 jz 0x004A6972
                                if (c.eax != 0x308A0E60u) goto loc_004A6DEC;  // 004A695F jnz 0x004A6DEC
                                Push(c, c.ecx);  // 004A6965 push ecx
                                c.eax = c.esp;  // 004A6966 mov eax, esp
                                Push(c, 0x475010u);  // 004A6968 push 0x475010
                                goto loc_004A6DF7;  // 004A696D jmp 0x004A6DF7
                            }
                            Push(c, c.ecx);  // 004A6972 push ecx
                            c.ecx = R32(c.esp + 0xCu);  // 004A6973 mov ecx, [esp+0x0C]
                            c.eax = c.esp;  // 004A6977 mov eax, esp
                            Push(c, 0x47DC90u);  // 004A6979 push 0x47DC90
                            Push(c, 0x0u);  // 004A697E push 0x00
                            Push(c, 0x0u);  // 004A6980 push 0x00
                            Push(c, 0x0u);  // 004A6982 push 0x00
                            Push(c, 0x0u);  // 004A6984 push 0x00
                            W32(c.eax, c.ecx);  // 004A6986 mov [eax], ecx
                            CallAt(c, 0x0011A910, 0x004A698D);  // 004A6988 call 0x0011A910
                            c.esp = c.esp + 0x18u;  // 004A698D add esp, 0x18
                            SetLow8(c.eax, 0x1u);  // 004A6990 mov al, 0x01
                            return Ret(c);  // 004A6992 ret
                        }
                        c.edx = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 004A6993 cvttss2si edx, [esp+0x14]
                        c.eax = c.esp + 0x4u;  // 004A6999 lea eax, [esp+0x04]
                        Push(c, c.eax);  // 004A699D push eax
                        c.ecx = c.esp + 0x10u;  // 004A699E lea ecx, [esp+0x10]
                        Push(c, c.ecx);  // 004A69A2 push ecx
                        Push(c, c.ecx);  // 004A69A3 push ecx
                        c.eax = c.esp;  // 004A69A4 mov eax, esp
                        Push(c, 0x123C00u);  // 004A69A6 push 0x123C00
                        Push(c, 0x0u);  // 004A69AB push 0x00
                        Push(c, 0x0u);  // 004A69AD push 0x00
                        W32(c.esp + 0x1Cu, c.edx);  // 004A69AF mov [esp+0x1C], edx
                        c.edx = R32(c.esp + 0x20u);  // 004A69B3 mov edx, [esp+0x20]
                        Push(c, 0x0u);  // 004A69B7 push 0x00
                        Push(c, 0x0u);  // 004A69B9 push 0x00
                        W32(c.eax, c.edx);  // 004A69BB mov [eax], edx
                        CallAt(c, 0x0045AD90, 0x004A69C2);  // 004A69BD call 0x0045AD90
                        c.esp = c.esp + 0x20u;  // 004A69C2 add esp, 0x20
                        SetLow8(c.eax, 0x1u);  // 004A69C5 mov al, 0x01
                        return Ret(c);  // 004A69C7 ret
                    }
                    if (c.eax != 0x37332270u) goto loc_004A6DEC;  // 004A69CD jnz 0x004A6DEC
                    Push(c, c.ecx);  // 004A69D3 push ecx
                    c.ecx = R32(c.esp + 0xCu);  // 004A69D4 mov ecx, [esp+0x0C]
                    c.eax = c.esp;  // 004A69D8 mov eax, esp
                    Push(c, 0x128FF0u);  // 004A69DA push 0x128FF0
                    Push(c, 0x0u);  // 004A69DF push 0x00
                    Push(c, 0x0u);  // 004A69E1 push 0x00
                    Push(c, 0x0u);  // 004A69E3 push 0x00
                    Push(c, 0x0u);  // 004A69E5 push 0x00
                    W32(c.eax, c.ecx);  // 004A69E7 mov [eax], ecx
                    CallAt(c, 0x0011A910, 0x004A69EE);  // 004A69E9 call 0x0011A910
                    c.esp = c.esp + 0x18u;  // 004A69EE add esp, 0x18
                    SetLow8(c.eax, 0x1u);  // 004A69F1 mov al, 0x01
                    return Ret(c);  // 004A69F3 ret
                }
                Push(c, c.ecx);  // 004A69F4 push ecx
                c.eax = c.esp;  // 004A69F5 mov eax, esp
                Push(c, 0x46B740u);  // 004A69F7 push 0x46B740
                goto loc_004A6DF7;  // 004A69FC jmp 0x004A6DF7
            }
            if (c.eax <= 0x526D4537u) {  // 004A6A06 jnbe 0x004A6ABF
                if (c.eax != 0x526D4537u) {  // 004A6A0C jz 0x004A6A9E
                    if (c.eax <= 0x4A5A292Bu) {  // 004A6A17 jnbe 0x004A6A5E
                        if (c.eax != 0x4A5A292Bu) {  // 004A6A19 jz 0x004A6A51
                            if (c.eax != 0x3A523A33u) {  // 004A6A20 jz 0x004A6A3F
                                if (c.eax != 0x474A2A01u) goto loc_004A6DEC;  // 004A6A27 jnz 0x004A6DEC
                                c.eax = c.esp + 0xCu;  // 004A6A2D lea eax, [esp+0x0C]
                                Push(c, c.eax);  // 004A6A31 push eax
                                Push(c, c.ecx);  // 004A6A32 push ecx
                                c.eax = c.esp;  // 004A6A33 mov eax, esp
                                Push(c, 0x475230u);  // 004A6A35 push 0x475230
                                goto loc_004A6DA1;  // 004A6A3A jmp 0x004A6DA1
                            }
                            c.edx = c.esp + 0xCu;  // 004A6A3F lea edx, [esp+0x0C]
                            Push(c, c.edx);  // 004A6A43 push edx
                            Push(c, c.ecx);  // 004A6A44 push ecx
                            c.eax = c.esp;  // 004A6A45 mov eax, esp
                            Push(c, 0x19B440u);  // 004A6A47 push 0x19B440
                            goto loc_004A6DA1;  // 004A6A4C jmp 0x004A6DA1
                        }
                        Push(c, c.ecx);  // 004A6A51 push ecx
                        c.eax = c.esp;  // 004A6A52 mov eax, esp
                        Push(c, 0x472C30u);  // 004A6A54 push 0x472C30
                        goto loc_004A6DF7;  // 004A6A59 jmp 0x004A6DF7
                    }
                    if (c.eax != 0x4D100B0Fu) {  // 004A6A63 jz 0x004A6A91
                        if (c.eax != 0x52525B71u) goto loc_004A6DEC;  // 004A6A6A jnz 0x004A6DEC
                        Push(c, c.ecx);  // 004A6A70 push ecx
                        c.ecx = R32(c.esp + 0xCu);  // 004A6A71 mov ecx, [esp+0x0C]
                        c.eax = c.esp;  // 004A6A75 mov eax, esp
                        Push(c, 0x46CB00u);  // 004A6A77 push 0x46CB00
                        Push(c, 0x0u);  // 004A6A7C push 0x00
                        Push(c, 0x0u);  // 004A6A7E push 0x00
                        Push(c, 0x0u);  // 004A6A80 push 0x00
                        Push(c, 0x0u);  // 004A6A82 push 0x00
                        W32(c.eax, c.ecx);  // 004A6A84 mov [eax], ecx
                        CallAt(c, 0x0011A910, 0x004A6A8B);  // 004A6A86 call 0x0011A910
                        c.esp = c.esp + 0x18u;  // 004A6A8B add esp, 0x18
                        SetLow8(c.eax, 0x1u);  // 004A6A8E mov al, 0x01
                        return Ret(c);  // 004A6A90 ret
                    }
                    Push(c, c.ecx);  // 004A6A91 push ecx
                    c.eax = c.esp;  // 004A6A92 mov eax, esp
                    Push(c, 0x130B50u);  // 004A6A94 push 0x130B50
                    goto loc_004A6DF7;  // 004A6A99 jmp 0x004A6DF7
                }
                Push(c, c.ecx);  // 004A6A9E push ecx
                c.ecx = R32(c.esp + 0xCu);  // 004A6A9F mov ecx, [esp+0x0C]
                c.eax = c.esp;  // 004A6AA3 mov eax, esp
                Push(c, 0x18C190u);  // 004A6AA5 push 0x18C190
                Push(c, 0x0u);  // 004A6AAA push 0x00
                Push(c, 0x0u);  // 004A6AAC push 0x00
                Push(c, 0x0u);  // 004A6AAE push 0x00
                Push(c, 0x0u);  // 004A6AB0 push 0x00
                W32(c.eax, c.ecx);  // 004A6AB2 mov [eax], ecx
                CallAt(c, 0x0011A910, 0x004A6AB9);  // 004A6AB4 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 004A6AB9 add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 004A6ABC mov al, 0x01
                return Ret(c);  // 004A6ABE ret
            }
            if (c.eax <= 0x75B21E35u) {  // 004A6AC4 jnbe 0x004A6B06
                if (c.eax != 0x75B21E35u) {  // 004A6AC6 jz 0x004A6AF9
                    if (c.eax != 0x5A79D07Eu) {  // 004A6ACD jz 0x004A6AE7
                        if (c.eax != 0x6E3830C1u) goto loc_004A6DEC;  // 004A6AD4 jnz 0x004A6DEC
                        Push(c, c.ecx);  // 004A6ADA push ecx
                        c.eax = c.esp;  // 004A6ADB mov eax, esp
                        Push(c, 0x154990u);  // 004A6ADD push 0x154990
                        goto loc_004A6DF7;  // 004A6AE2 jmp 0x004A6DF7
                    }
                    c.eax = c.esp + 0xCu;  // 004A6AE7 lea eax, [esp+0x0C]
                    Push(c, c.eax);  // 004A6AEB push eax
                    Push(c, c.ecx);  // 004A6AEC push ecx
                    c.eax = c.esp;  // 004A6AED mov eax, esp
                    Push(c, 0x46B350u);  // 004A6AEF push 0x46B350
                    goto loc_004A6DA1;  // 004A6AF4 jmp 0x004A6DA1
                }
                Push(c, c.ecx);  // 004A6AF9 push ecx
                c.eax = c.esp;  // 004A6AFA mov eax, esp
                Push(c, 0x137D60u);  // 004A6AFC push 0x137D60
                goto loc_004A6DF7;  // 004A6B01 jmp 0x004A6DF7
            }
            if (c.eax != 0x77B98EA6u) goto loc_004A6DEC;  // 004A6B0B jnz 0x004A6DEC
            Push(c, c.ecx);  // 004A6B11 push ecx
            c.ecx = R32(c.esp + 0xCu);  // 004A6B12 mov ecx, [esp+0x0C]
            c.eax = c.esp;  // 004A6B16 mov eax, esp
            Push(c, 0x475EA0u);  // 004A6B18 push 0x475EA0
            Push(c, 0x0u);  // 004A6B1D push 0x00
            Push(c, 0x0u);  // 004A6B1F push 0x00
            Push(c, 0x0u);  // 004A6B21 push 0x00
            Push(c, 0x0u);  // 004A6B23 push 0x00
            W32(c.eax, c.ecx);  // 004A6B25 mov [eax], ecx
            CallAt(c, 0x0011A910, 0x004A6B2C);  // 004A6B27 call 0x0011A910
            c.esp = c.esp + 0x18u;  // 004A6B2C add esp, 0x18
            SetLow8(c.eax, 0x1u);  // 004A6B2F mov al, 0x01
            return Ret(c);  // 004A6B31 ret
        }
        c.edx = c.esp + 0xCu;  // 004A6B32 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 004A6B36 push edx
        Push(c, c.ecx);  // 004A6B37 push ecx
        c.eax = c.esp;  // 004A6B38 mov eax, esp
        Push(c, 0x19B760u);  // 004A6B3A push 0x19B760
        goto loc_004A6DA1;  // 004A6B3F jmp 0x004A6DA1
    }
    if (c.eax > 0xADBE0D94u) goto loc_004A6CCA;  // 004A6B49 jnbe 0x004A6CCA
    if (c.eax == 0xADBE0D94u) goto loc_004A6CB8;  // 004A6B4F jz 0x004A6CB8
    if (c.eax <= 0x9537FF97u) {  // 004A6B5A jnbe 0x004A6C1D
        if (c.eax != 0x9537FF97u) {  // 004A6B60 jz 0x004A6BFC
            if (c.eax <= 0x8184134Au) {  // 004A6B6B jnbe 0x004A6BBC
                if (c.eax != 0x8184134Au) {  // 004A6B6D jz 0x004A6BAF
                    if (c.eax != 0x7BDB8BFDu) {  // 004A6B74 jz 0x004A6B8E
                        if (c.eax != 0x7E44EC41u) goto loc_004A6DEC;  // 004A6B7B jnz 0x004A6DEC
                        Push(c, c.ecx);  // 004A6B81 push ecx
                        c.eax = c.esp;  // 004A6B82 mov eax, esp
                        Push(c, 0x481C20u);  // 004A6B84 push 0x481C20
                        goto loc_004A6DF7;  // 004A6B89 jmp 0x004A6DF7
                    }
                    Push(c, c.ecx);  // 004A6B8E push ecx
                    c.ecx = R32(c.esp + 0xCu);  // 004A6B8F mov ecx, [esp+0x0C]
                    c.eax = c.esp;  // 004A6B93 mov eax, esp
                    Push(c, 0x138BA0u);  // 004A6B95 push 0x138BA0
                    Push(c, 0x0u);  // 004A6B9A push 0x00
                    Push(c, 0x0u);  // 004A6B9C push 0x00
                    Push(c, 0x0u);  // 004A6B9E push 0x00
                    Push(c, 0x0u);  // 004A6BA0 push 0x00
                    W32(c.eax, c.ecx);  // 004A6BA2 mov [eax], ecx
                    CallAt(c, 0x0011A910, 0x004A6BA9);  // 004A6BA4 call 0x0011A910
                    c.esp = c.esp + 0x18u;  // 004A6BA9 add esp, 0x18
                    SetLow8(c.eax, 0x1u);  // 004A6BAC mov al, 0x01
                    return Ret(c);  // 004A6BAE ret
                }
                Push(c, c.ecx);  // 004A6BAF push ecx
                c.eax = c.esp;  // 004A6BB0 mov eax, esp
                Push(c, 0x4750E0u);  // 004A6BB2 push 0x4750E0
                goto loc_004A6DF7;  // 004A6BB7 jmp 0x004A6DF7
            }
            if (c.eax != 0x82A4A831u) {  // 004A6BC1 jz 0x004A6BEF
                if (c.eax != 0x87FFFF5Eu) goto loc_004A6DEC;  // 004A6BC8 jnz 0x004A6DEC
                Push(c, c.ecx);  // 004A6BCE push ecx
                c.ecx = R32(c.esp + 0xCu);  // 004A6BCF mov ecx, [esp+0x0C]
                c.eax = c.esp;  // 004A6BD3 mov eax, esp
                Push(c, 0x478440u);  // 004A6BD5 push 0x478440
                Push(c, 0x0u);  // 004A6BDA push 0x00
                Push(c, 0x0u);  // 004A6BDC push 0x00
                Push(c, 0x0u);  // 004A6BDE push 0x00
                Push(c, 0x0u);  // 004A6BE0 push 0x00
                W32(c.eax, c.ecx);  // 004A6BE2 mov [eax], ecx
                CallAt(c, 0x0011A910, 0x004A6BE9);  // 004A6BE4 call 0x0011A910
                c.esp = c.esp + 0x18u;  // 004A6BE9 add esp, 0x18
                SetLow8(c.eax, 0x1u);  // 004A6BEC mov al, 0x01
                return Ret(c);  // 004A6BEE ret
            }
            Push(c, c.ecx);  // 004A6BEF push ecx
            c.eax = c.esp;  // 004A6BF0 mov eax, esp
            Push(c, 0x1BE170u);  // 004A6BF2 push 0x1BE170
            goto loc_004A6DF7;  // 004A6BF7 jmp 0x004A6DF7
        }
        Push(c, c.ecx);  // 004A6BFC push ecx
        c.ecx = R32(c.esp + 0xCu);  // 004A6BFD mov ecx, [esp+0x0C]
        c.eax = c.esp;  // 004A6C01 mov eax, esp
        Push(c, 0x120E40u);  // 004A6C03 push 0x120E40
        Push(c, 0x0u);  // 004A6C08 push 0x00
        Push(c, 0x0u);  // 004A6C0A push 0x00
        Push(c, 0x0u);  // 004A6C0C push 0x00
        Push(c, 0x0u);  // 004A6C0E push 0x00
        W32(c.eax, c.ecx);  // 004A6C10 mov [eax], ecx
        CallAt(c, 0x0011A910, 0x004A6C17);  // 004A6C12 call 0x0011A910
        c.esp = c.esp + 0x18u;  // 004A6C17 add esp, 0x18
        SetLow8(c.eax, 0x1u);  // 004A6C1A mov al, 0x01
        return Ret(c);  // 004A6C1C ret
    }
    if (c.eax > 0x9CD39EE1u) goto loc_004A6CA0;  // 004A6C22 jnbe 0x004A6CA0
    if (c.eax == 0x9CD39EE1u) goto loc_004A6C8E;  // 004A6C24 jz 0x004A6C8E
    if (c.eax == 0x9563EBE2u) goto loc_004A6C6D;  // 004A6C2B jz 0x004A6C6D
    if (c.eax != 0x9AF90F54u) goto loc_004A6DEC;  // 004A6C32 jnz 0x004A6DEC
    c.edx = uint32_t(sse_cvtt(F(c.esp + 0x14u)));  // 004A6C38 cvttss2si edx, [esp+0x14]
    c.eax = c.esp + 0xCu;  // 004A6C3E lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004A6C42 push eax
    c.ecx = c.esp + 0x8u;  // 004A6C43 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004A6C47 push ecx
    Push(c, c.ecx);  // 004A6C48 push ecx
    W32(c.esp + 0x10u, c.edx);  // 004A6C49 mov [esp+0x10], edx
    c.edx = R32(c.esp + 0x14u);  // 004A6C4D mov edx, [esp+0x14]
    c.eax = c.esp;  // 004A6C51 mov eax, esp
    W32(c.eax, c.edx);  // 004A6C53 mov [eax], edx
    Push(c, 0x19B390u);  // 004A6C55 push 0x19B390
loc_004A6C5A:
    Push(c, 0x0u);  // 004A6C5A push 0x00
    Push(c, 0x0u);  // 004A6C5C push 0x00
    Push(c, 0x0u);  // 004A6C5E push 0x00
    Push(c, 0x0u);  // 004A6C60 push 0x00
    CallAt(c, 0x0045BBB0, 0x004A6C67);  // 004A6C62 call 0x0045BBB0
    c.esp = c.esp + 0x20u;  // 004A6C67 add esp, 0x20
    SetLow8(c.eax, 0x1u);  // 004A6C6A mov al, 0x01
    return Ret(c);  // 004A6C6C ret
loc_004A6C6D:
    Push(c, c.ecx);  // 004A6C6D push ecx
    c.ecx = R32(c.esp + 0xCu);  // 004A6C6E mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 004A6C72 mov eax, esp
    Push(c, 0x491380u);  // 004A6C74 push 0x491380
    Push(c, 0x0u);  // 004A6C79 push 0x00
    Push(c, 0x0u);  // 004A6C7B push 0x00
    Push(c, 0x0u);  // 004A6C7D push 0x00
    Push(c, 0x0u);  // 004A6C7F push 0x00
    W32(c.eax, c.ecx);  // 004A6C81 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x004A6C88);  // 004A6C83 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004A6C88 add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 004A6C8B mov al, 0x01
    return Ret(c);  // 004A6C8D ret
loc_004A6C8E:
    c.edx = c.esp + 0xCu;  // 004A6C8E lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004A6C92 push edx
    Push(c, c.ecx);  // 004A6C93 push ecx
    c.eax = c.esp;  // 004A6C94 mov eax, esp
    Push(c, 0x46B470u);  // 004A6C96 push 0x46B470
    goto loc_004A6DA1;  // 004A6C9B jmp 0x004A6DA1
loc_004A6CA0:
    if (c.eax != 0x9EECE3FEu) goto loc_004A6DEC;  // 004A6CA5 jnz 0x004A6DEC
    Push(c, c.ecx);  // 004A6CAB push ecx
    c.eax = c.esp;  // 004A6CAC mov eax, esp
    Push(c, 0x14F000u);  // 004A6CAE push 0x14F000
    goto loc_004A6DF7;  // 004A6CB3 jmp 0x004A6DF7
loc_004A6CB8:
    c.eax = c.esp + 0xCu;  // 004A6CB8 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004A6CBC push eax
    Push(c, c.ecx);  // 004A6CBD push ecx
    c.eax = c.esp;  // 004A6CBE mov eax, esp
    Push(c, 0x181CF0u);  // 004A6CC0 push 0x181CF0
    goto loc_004A6DA1;  // 004A6CC5 jmp 0x004A6DA1
loc_004A6CCA:
    if (c.eax <= 0xEFDCA4DEu) {  // 004A6CCF jnbe 0x004A6D7D
        if (c.eax != 0xEFDCA4DEu) {  // 004A6CD5 jz 0x004A6D73
            if (c.eax <= 0xC3A3968Au) {  // 004A6CE0 jnbe 0x004A6D33
                if (c.eax != 0xC3A3968Au) {  // 004A6CE2 jz 0x004A6D24
                    if (c.eax != 0xB33C7693u) {  // 004A6CE9 jz 0x004A6D03
                        if (c.eax != 0xBD47CB6Bu) goto loc_004A6DEC;  // 004A6CF0 jnz 0x004A6DEC
                        Push(c, c.ecx);  // 004A6CF6 push ecx
                        c.eax = c.esp;  // 004A6CF7 mov eax, esp
                        Push(c, 0x46BA90u);  // 004A6CF9 push 0x46BA90
                        goto loc_004A6DF7;  // 004A6CFE jmp 0x004A6DF7
                    }
                    Push(c, c.ecx);  // 004A6D03 push ecx
                    c.ecx = R32(c.esp + 0xCu);  // 004A6D04 mov ecx, [esp+0x0C]
                    c.eax = c.esp;  // 004A6D08 mov eax, esp
                    Push(c, 0x48F580u);  // 004A6D0A push 0x48F580
                    Push(c, 0x0u);  // 004A6D0F push 0x00
                    Push(c, 0x0u);  // 004A6D11 push 0x00
                    Push(c, 0x0u);  // 004A6D13 push 0x00
                    Push(c, 0x0u);  // 004A6D15 push 0x00
                    W32(c.eax, c.ecx);  // 004A6D17 mov [eax], ecx
                    CallAt(c, 0x0011A910, 0x004A6D1E);  // 004A6D19 call 0x0011A910
                    c.esp = c.esp + 0x18u;  // 004A6D1E add esp, 0x18
                    SetLow8(c.eax, 0x1u);  // 004A6D21 mov al, 0x01
                    return Ret(c);  // 004A6D23 ret
                }
                c.edx = c.esp + 0xCu;  // 004A6D24 lea edx, [esp+0x0C]
                Push(c, c.edx);  // 004A6D28 push edx
                Push(c, c.ecx);  // 004A6D29 push ecx
                c.eax = c.esp;  // 004A6D2A mov eax, esp
                Push(c, 0x18C0B0u);  // 004A6D2C push 0x18C0B0
                goto loc_004A6DA1;  // 004A6D31 jmp 0x004A6DA1
            }
            if (c.eax != 0xCABB2D73u) {  // 004A6D38 jz 0x004A6D52
                if (c.eax != 0xE82CF5E3u) goto loc_004A6DEC;  // 004A6D3F jnz 0x004A6DEC
                Push(c, c.ecx);  // 004A6D45 push ecx
                c.eax = c.esp;  // 004A6D46 mov eax, esp
                Push(c, 0x46B530u);  // 004A6D48 push 0x46B530
                goto loc_004A6DF7;  // 004A6D4D jmp 0x004A6DF7
            }
            Push(c, c.ecx);  // 004A6D52 push ecx
            c.ecx = R32(c.esp + 0xCu);  // 004A6D53 mov ecx, [esp+0x0C]
            c.eax = c.esp;  // 004A6D57 mov eax, esp
            Push(c, 0x47DDC0u);  // 004A6D59 push 0x47DDC0
            Push(c, 0x0u);  // 004A6D5E push 0x00
            Push(c, 0x0u);  // 004A6D60 push 0x00
            Push(c, 0x0u);  // 004A6D62 push 0x00
            Push(c, 0x0u);  // 004A6D64 push 0x00
            W32(c.eax, c.ecx);  // 004A6D66 mov [eax], ecx
            CallAt(c, 0x0011A910, 0x004A6D6D);  // 004A6D68 call 0x0011A910
            c.esp = c.esp + 0x18u;  // 004A6D6D add esp, 0x18
            SetLow8(c.eax, 0x1u);  // 004A6D70 mov al, 0x01
            return Ret(c);  // 004A6D72 ret
        }
        Push(c, c.ecx);  // 004A6D73 push ecx
        c.eax = c.esp;  // 004A6D74 mov eax, esp
        Push(c, 0x4A4BD0u);  // 004A6D76 push 0x4A4BD0
        goto loc_004A6DF7;  // 004A6D7B jmp 0x004A6DF7
    }
    if (c.eax > 0xFEB3A855u) goto loc_004A6DE5;  // 004A6D82 jnbe 0x004A6DE5
    if (c.eax == 0xFEB3A855u) goto loc_004A6DC4;  // 004A6D84 jz 0x004A6DC4
    if (c.eax == 0xF4EA9392u) goto loc_004A6DBA;  // 004A6D8B jz 0x004A6DBA
    if (c.eax != 0xF89A451Fu) goto loc_004A6DEC;  // 004A6D92 jnz 0x004A6DEC
    c.eax = c.esp + 0xCu;  // 004A6D94 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004A6D98 push eax
    Push(c, c.ecx);  // 004A6D99 push ecx
    c.eax = c.esp;  // 004A6D9A mov eax, esp
    Push(c, 0x478BE0u);  // 004A6D9C push 0x478BE0
loc_004A6DA1:
    c.ecx = R32(c.esp + 0x14u);  // 004A6DA1 mov ecx, [esp+0x14]
    Push(c, 0x0u);  // 004A6DA5 push 0x00
    Push(c, 0x0u);  // 004A6DA7 push 0x00
    Push(c, 0x0u);  // 004A6DA9 push 0x00
    Push(c, 0x0u);  // 004A6DAB push 0x00
    W32(c.eax, c.ecx);  // 004A6DAD mov [eax], ecx
    CallAt(c, 0x0045A6D0, 0x004A6DB4);  // 004A6DAF call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 004A6DB4 add esp, 0x1C
    SetLow8(c.eax, 0x1u);  // 004A6DB7 mov al, 0x01
    return Ret(c);  // 004A6DB9 ret
loc_004A6DBA:
    Push(c, c.ecx);  // 004A6DBA push ecx
    c.eax = c.esp;  // 004A6DBB mov eax, esp
    Push(c, 0x4799A0u);  // 004A6DBD push 0x4799A0
    goto loc_004A6DF7;  // 004A6DC2 jmp 0x004A6DF7
loc_004A6DC4:
    Push(c, c.ecx);  // 004A6DC4 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 004A6DC5 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 004A6DC9 mov eax, esp
    Push(c, 0x120B00u);  // 004A6DCB push 0x120B00
    Push(c, 0x0u);  // 004A6DD0 push 0x00
    Push(c, 0x0u);  // 004A6DD2 push 0x00
    Push(c, 0x0u);  // 004A6DD4 push 0x00
    Push(c, 0x0u);  // 004A6DD6 push 0x00
    W32(c.eax, c.ecx);  // 004A6DD8 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x004A6DDF);  // 004A6DDA call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004A6DDF add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 004A6DE2 mov al, 0x01
    return Ret(c);  // 004A6DE4 ret
loc_004A6DE5:
    if (c.eax == 0xFF04651Eu) goto loc_004A6DEF;  // 004A6DEA jz 0x004A6DEF
loc_004A6DEC:
    SetLow8(c.eax, 0u);  // 004A6DEC xor al, al
    return Ret(c);  // 004A6DEE ret
loc_004A6DEF:
    Push(c, c.ecx);  // 004A6DEF push ecx
    c.eax = c.esp;  // 004A6DF0 mov eax, esp
    Push(c, 0x122CF0u);  // 004A6DF2 push 0x122CF0
loc_004A6DF7:
    c.edx = R32(c.esp + 0x10u);  // 004A6DF7 mov edx, [esp+0x10]
    Push(c, 0x0u);  // 004A6DFB push 0x00
    Push(c, 0x0u);  // 004A6DFD push 0x00
    Push(c, 0x0u);  // 004A6DFF push 0x00
    Push(c, 0x0u);  // 004A6E01 push 0x00
    W32(c.eax, c.edx);  // 004A6E03 mov [eax], edx
    CallAt(c, 0x0011A910, 0x004A6E0A);  // 004A6E05 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004A6E0A add esp, 0x18
    SetLow8(c.eax, 0x1u);  // 004A6E0D mov al, 0x01
    return Ret(c);  // 004A6E0F ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00489910) { decomp::BroLvl_oran_SpawnConvoyVehicle(ctx); }
DECOMP_FUNC(0048ADC0) { decomp::BroLvl_oran_GetTime_ReserveEntries16(ctx); }
DECOMP_FUNC(0048B6CA) { decomp::BroLvl_oran_ReserveEntries24_RandomInt(ctx); }
DECOMP_FUNC(0048CF68) { decomp::BroLvl_oran_RandomInt_ReserveEntries16(ctx); }
DECOMP_FUNC(0048DB00) { decomp::BroLvl_oran_Event4StukaTaxi(ctx); }
DECOMP_FUNC(00498F80) { decomp::BroLvl_oran_HalftrackPassenger2Anims(ctx); }
DECOMP_FUNC(004995B0) { decomp::BroLvl_oran_HalftrackPassenger3Anims_4995B0(ctx); }
DECOMP_FUNC(004A6860) { decomp::LevelScript_oran_CallFunctionByHash(ctx); }
